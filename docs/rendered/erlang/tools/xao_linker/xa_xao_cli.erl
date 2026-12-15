% [Alien pure view (erlang) | 66 fns, 0 structs | 38 effectful]
% effects: sys-exec=23
-module(alien_mod).
-export([xal_parse_cli/2, xalj_hex_nibble/1, xalj_json_esc_char/1, xalj_cont_at_p/5, xalj_utf8_len/3, xalj_json_esc_loop/5, xal_json_esc_loop/4, xal_json_str/1, xal_json_bool/1, xal_print_build_json/1, xal_print_build_text/1, xal_st_name_escape/0, xal_st_hex_ok_p/1, xal_st_cache_checks_1/0, xal_st_cache_dir_checks/1, xal_st_refused_dir_check/1, xal_st_alias_expect_hit/7, xal_st_alias_expect_ok/6, xal_st_cli_alias_reject/8, xal_st_cache_alias_checks/1, xal_st_mk_entries/3, xal_st_cache_entry_checks/1, xal_st_moved_plan_check/1, xal_st_bad_comp_script/0, xal_st_unsigned_p/1, xal_st_compiler_output_check/1, xal_st_cache_checks/0, xal_st_a64_xao6_and_parse/0, xal_st_a64_link_and_relocs/0, xal_st_a64_veneer_and_guards/0, xal_st_a64_fwd_veneer_and_guards/0, xal_st_init_freeze_top_order/0, xal_st_check_btbl_elf/6, xal_st_btbl_short_clo_guards/1, xal_st_btbl_and_xao7/0, xal_st_reloc_slice_bias/0, xal_st_btbl_framing/0, xal_st_xao7_hostile_decode/0, xal_st_a64_tests/0, xal_st_xif_write_units/4, xal_st_xif_backends/7, xal_st_xif_build_on/7, xal_st_xif_build/5, xal_st_which_in/2, xal_st_which_local/1, xal_st_which/1, xal_st_find_qemu/0, xal_st_xif_resolution/1, xal_st_xif_t9c_cross_unit/1, xal_st_xif_adt_bases/2, xal_st_r16_malformed/0, xal_st_r18_alias_chain_loop/4, xal_st_r18_alias_chain/2, xal_st_r16_xao_checks/2, xal_run_self_test_all/1]).

%% Options vec (16 slots):
%% 0:manifest 1:out-elf 2:compiler 3:cache-dir 4:workers 5:bss-size 6:json 7:self-test 8:target 9:tc-mode 10:verify-ir
%% 11:fp-contract ("", "off" or "fast") 12:o2 (bool) 13:acr-mode ("", "acr" or "acr-coop")
%% 14:a64-lse ("", "on" or "off") 15:a64-dotprod ("", "on" or "off")
%% Encode raw string bytes as lowercase hex for collision-free embedding in build-mode cache keys.
% local
% -spec xal_hex_encode_loop(string(), integer(), integer(), xal_strlist()) -> string().
xal_hex_encode_loop(S, I, N, Acc) ->
    case (I >= N) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            B = al_at(S, I),
            xal_hex_encode_loop(
                S,
                al_wrap((I + 1)),
                N,
                [xalj_hex_nibble((B band 15)) | al_cons(xalj_hex_nibble(((B bsr 4) band 15)), Acc)]
            )
    end.

%% True when `s` contains any ASCII control byte (< 32 or DEL) unsafe in `--debug-prefix-map`.
% local
% -spec xal_dbg_ctrl_p(string(), integer(), integer()) -> boolean().
xal_dbg_ctrl_p(S, I, N) ->
    case (I >= N) of
        true -> nil;
        false -> case ((al_at(S, I) < 32) orelse (al_at(S, I) =:= 127)) of
            true -> true;
            false -> xal_dbg_ctrl_p(S, al_wrap((I + 1)), N)
        end
    end.

%% Replace or set the leading typecheck prefix (before the first `+`) in slot 9 of `opts`.
% local
% -spec xal_tc_set_prefix(string(), string()) -> string().
xal_tc_set_prefix(Cur, Pfx) ->
    P = string_find(Cur, "+", 0),
    case (P < 0) of
        true -> Pfx;
        false -> (Pfx ++ al_sub(Cur, P, al_len(Cur)))
    end.

%% Return the leading typecheck prefix (before the first `+`) in slot 9 of `opts`.
% local
% -spec xal_tc_get_prefix(string()) -> string().
xal_tc_get_prefix(Cur) ->
    P = string_find(Cur, "+", 0),
    case (P < 0) of
        true -> Cur;
        false -> al_sub(Cur, 0, P)
    end.

%% Construct the default CLI options vector expected by xal-parse-cli (slot 4 = 0 selects auto-scaled workers).
% local
% -spec xal_default_cli_opts() -> list().
xal_default_cli_opts() ->
    al_vec(["", "", "", "", 0, 180224, nil, nil, "x86_64-linux", "", nil, "", nil, "", "", ""]).

%% Parse alien-link CLI flags, validating target, worker count (0..64), BSS size, optimization, ACR, debug, and typecheck mode.
% -spec xal_parse_cli(xal_strlist(), list()) -> any().
xal_parse_cli(Args, Opts) ->
    case (al_len(Opts) < 11) of
        true -> {values, nil, "Internal error: xal-parse-cli requires an 11-slot options vector"};
        false -> case (Args =:= nil orelse Args =:= []) of
            true -> Tcm = al_at(Opts, 9),
            Tgt = al_at(Opts, 8),
            case ((string_find(Tcm, "+dmap:", 0) >= 0) andalso (string_find(Tcm, "+dbg", 0) < 0)) of
                true -> {values, nil, "CLI error: --debug-prefix-map requires -g"};
                false -> case ((not (al_vec_get_or(Opts, 13, "") =:= "")) andalso
                    (not ((Tgt =:= "x86_64-linux") orelse (Tgt =:= "aarch64-linux")))) of
                    true -> {values, nil, ("CLI error: --acr / --acr-coop is not supported on --target " ++ Tgt ++ " in alien-link")};
                    false -> {values, Opts, nil}
                end
            end;
            false -> Flag = al_car(Args),
            Rem = al_cdr(Args),
            case ((Flag =:= "--help") orelse (Flag =:= "-h")) of
                true -> {values, help, nil};
                false -> case (Flag =:= "--self-test") of
                    true -> xal_parse_cli(Rem, al_put(Opts, 7, true));
                    false -> case (Flag =:= "--json") of
                        true -> xal_parse_cli(Rem, al_put(Opts, 6, true));
                        false -> case (Flag =:= "--verify-ir") of
                            true -> xal_parse_cli(Rem, al_put(Opts, 10, true));
                            false -> case ((Flag =:= "-O2") orelse (Flag =:= "--O2")) of
                                true -> case (al_len(Opts) < 14) of
                                    true -> {values, nil, "Internal error: -O2 requires a 14-slot options vector"};
                                    false -> case (al_at(Opts, 13) =:= "acr-coop") of
                                        true -> {values, nil, "CLI error: --acr-coop cannot be combined with -O2"};
                                        false -> xal_parse_cli(Rem, al_put(Opts, 12, true))
                                    end
                                end;
                                false -> case (Flag =:= "--acr") of
                                    true -> case (al_len(Opts) < 14) of
                                        true -> {values, nil, "Internal error: --acr requires a 14-slot options vector"};
                                        false -> case (al_at(Opts, 13) =:= "acr-coop") of
                                            true -> {values, nil, "CLI error: --acr cannot be combined with --acr-coop"};
                                            false -> xal_parse_cli(Rem, al_put(Opts, 13, "acr"))
                                        end
                                    end;
                                    false -> case (Flag =:= "--acr-coop") of
                                        true -> case (al_len(Opts) < 14) of
                                            true -> {values, nil, "Internal error: --acr-coop requires a 14-slot options vector"};
                                            false -> case (al_at(Opts, 13) =:= "acr") of
                                                true -> {values, nil, "CLI error: --acr-coop cannot be combined with --acr"};
                                                false -> case al_truthy(al_at(Opts, 12)) of
                                                    true -> {values, nil, "CLI error: --acr-coop cannot be combined with -O2"};
                                                    false -> xal_parse_cli(Rem, al_put(Opts, 13, "acr-coop"))
                                                end
                                            end
                                        end;
                                        false -> case ((Flag =:= "--fp-contract=fast") orelse (Flag =:= "--fp-contract=off")) of
                                            true -> case (al_len(Opts) < 12) of
                                                true -> {values, nil, "Internal error: --fp-contract requires a 12-slot options vector"};
                                                false -> xal_parse_cli(Rem, al_put(Opts, 11, al_sub(Flag, 14, al_len(Flag))))
                                            end;
                                            false -> case ((Flag =:= "--a64-lse") orelse (Flag =:= "--no-a64-lse")) of
                                                true -> case (al_len(Opts) < 15) of
                                                    true -> {values, nil, "Internal error: --a64-lse requires a 15-slot options vector"};
                                                    false ->
                                                        xal_parse_cli(
                                                            Rem,
                                                            al_put(Opts, 14, case (Flag =:= "--a64-lse") of
                                                                true -> "on";
                                                                false -> "off"
                                                            end)
                                                        )
                                                end;
                                                false -> case ((Flag =:= "--a64-dotprod") orelse (Flag =:= "--no-a64-dotprod")) of
                                                    true -> case (al_len(Opts) < 16) of
                                                        true -> {values, nil, "Internal error: --a64-dotprod requires a 16-slot options vector"};
                                                        false ->
                                                            xal_parse_cli(
                                                                Rem,
                                                                al_put(Opts, 15, case (Flag =:= "--a64-dotprod") of
                                                                    true -> "on";
                                                                    false -> "off"
                                                                end)
                                                            )
                                                    end;
                                                    false -> case (Flag =:= "--strict-types") of
                                                        true -> case (xal_tc_get_prefix(al_at(Opts, 9)) =:= "notc") of
                                                            true -> {values, nil, "CLI error: --strict-types cannot be combined with --no-typecheck"};
                                                            false -> xal_parse_cli(Rem, al_put(Opts, 9, xal_tc_set_prefix(al_at(Opts, 9), "strict")))
                                                        end;
                                                        false -> case (Flag =:= "--no-typecheck") of
                                                            true -> case (xal_tc_get_prefix(al_at(Opts, 9)) =:= "strict") of
                                                                true -> {values, nil, "CLI error: --strict-types cannot be combined with --no-typecheck"};
                                                                false -> xal_parse_cli(Rem, al_put(Opts, 9, xal_tc_set_prefix(al_at(Opts, 9), "notc")))
                                                            end;
                                                            false -> case ((Flag =:= "-g") orelse (Flag =:= "--debug-info")) of
                                                                true -> Cur = al_at(Opts, 9),
                                                                xal_parse_cli(
                                                                    Rem,
                                                                    al_put(Opts, 9, case (string_find(Cur, "+dbg", 0) >= 0) of
                                                                        true -> Cur;
                                                                        false -> (Cur ++ "+dbg")
                                                                    end)
                                                                );
                                                                false -> case (Flag =:= "--debug-prefix-map") of
                                                                    true -> case (Rem =:= nil orelse Rem =:= []) of
                                                                        true -> {values, nil, "Missing value for --debug-prefix-map"};
                                                                        false ->
                                                                            V = al_car(Rem),
                                                                            case (string_find(V, "=", 0) =< 0) of
                                                                                true -> {values, nil, ("Invalid --debug-prefix-map (expected OLD=NEW with non-empty OLD): " ++ V)};
                                                                                false -> case al_truthy(xal_dbg_ctrl_p(V, 0, al_len(V))) of
                                                                                    true -> {values, nil, "Invalid --debug-prefix-map (control characters are not allowed)"};
                                                                                    false -> xal_parse_cli(
                                                                                        al_cdr(Rem),
                                                                                        al_put(Opts, 9, (al_at(Opts, 9) ++ "+dmap:" ++ xal_hex_encode_loop(V, 0, al_len(V), nil)))
                                                                                    )
                                                                                end
                                                                            end
                                                                    end;
                                                                    false -> case (Flag =:= "--manifest") of
                                                                        true -> case (Rem =:= nil orelse Rem =:= []) of
                                                                            true -> {values, nil, "Missing value for --manifest"};
                                                                            false -> xal_parse_cli(al_cdr(Rem), al_put(Opts, 0, al_car(Rem)))
                                                                        end;
                                                                        false -> case ((Flag =:= "--out-elf") orelse (Flag =:= "--out")) of
                                                                            true -> case (Rem =:= nil orelse Rem =:= []) of
                                                                                true -> {values, nil, ("Missing value for " ++ Flag)};
                                                                                false -> xal_parse_cli(al_cdr(Rem), al_put(Opts, 1, al_car(Rem)))
                                                                            end;
                                                                            false -> case (Flag =:= "--compiler") of
                                                                                true -> case (Rem =:= nil orelse Rem =:= []) of
                                                                                    true -> {values, nil, "Missing value for --compiler"};
                                                                                    false -> xal_parse_cli(al_cdr(Rem), al_put(Opts, 2, al_car(Rem)))
                                                                                end;
                                                                                false -> case (Flag =:= "--cache-dir") of
                                                                                    true -> case (Rem =:= nil orelse Rem =:= []) of
                                                                                        true -> {values, nil, "Missing value for --cache-dir"};
                                                                                        false -> xal_parse_cli(al_cdr(Rem), al_put(Opts, 3, al_car(Rem)))
                                                                                    end;
                                                                                    false -> case (Flag =:= "--target") of
                                                                                        true -> case (Rem =:= nil orelse Rem =:= []) of
                                                                                            true -> {values, nil, "Missing value for --target"};
                                                                                            false ->
                                                                                                Ntgt = xal_norm_target(al_car(Rem)),
                                                                                                case al_truthy(Ntgt) of
                                                                                                    true -> xal_parse_cli(al_cdr(Rem), al_put(Opts, 8, Ntgt));
                                                                                                    false -> {values, nil, ("Invalid --target (expected x86_64-linux, aarch64-linux, aarch64-apple-darwin, aarch64-apple-ios, aarch64-apple-ios-sim, or x86_64-pc-windows-msvc): " ++ al_car(Rem))}
                                                                                                end
                                                                                        end;
                                                                                        false -> case (Flag =:= "--workers") of
                                                                                            true -> case (Rem =:= nil orelse Rem =:= []) of
                                                                                                true -> {values, nil, "Missing value for --workers"};
                                                                                                false ->
                                                                                                    {values, W, Ok} = xal_parse_uint_slice(al_car(Rem), 0, al_len(al_car(Rem))),
                                                                                                    case (al_truthy(Ok) andalso (W >= 0) andalso (W =< 64)) of
                                                                                                        true -> xal_parse_cli(al_cdr(Rem), al_put(Opts, 4, W));
                                                                                                        false -> {values, nil, ("Invalid --workers (must be 0..64): " ++ al_car(Rem))}
                                                                                                    end
                                                                                            end;
                                                                                            false -> case (Flag =:= "--bss-size") of
                                                                                                true -> case (Rem =:= nil orelse Rem =:= []) of
                                                                                                    true -> {values, nil, "Missing value for --bss-size"};
                                                                                                    false ->
                                                                                                        {values, B, Ok_1} = xal_parse_uint_slice(al_car(Rem), 0, al_len(al_car(Rem))),
                                                                                                        case (al_truthy(Ok_1) andalso (B >= 0) andalso (B =< 268435456)) of
                                                                                                            true -> xal_parse_cli(al_cdr(Rem), al_put(Opts, 5, B));
                                                                                                            false -> {values, nil, ("Invalid --bss-size (must be 0..268435456): " ++ al_car(Rem))}
                                                                                                        end
                                                                                                end;
                                                                                                false -> {values, nil, ("Unknown argument: " ++ Flag)}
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

%% Encode a 4-bit nibble (0..15) as a lowercase hexadecimal ASCII byte for JSON escaping.
% -spec xalj_hex_nibble(integer()) -> string().
xalj_hex_nibble(V) ->
    case (V < 10) of
        true -> bytes_byte(al_wrap((48 + V)));
        false -> bytes_byte(al_wrap((87 + V)))
    end.

%% Escape a special or invalid byte into its JSON string escape sequence.
% -spec xalj_json_esc_char(integer()) -> string().
xalj_json_esc_char(Cc) ->
    case (Cc =:= 92) of
        true -> "\\\\";
        false -> case (Cc =:= 34) of
            true -> "\\\"";
            false -> case (Cc =:= 10) of
                true -> "\\n";
                false -> case (Cc =:= 13) of
                    true -> "\\r";
                    false -> case (Cc =:= 9) of
                        true -> "\\t";
                        false -> ("\\u00" ++ xalj_hex_nibble(((Cc bsr 4) band 15)) ++ xalj_hex_nibble((Cc band 15)))
                    end
                end
            end
        end
    end.

%% Check whether byte i is in bounds and within the UTF-8 continuation range [lo, hi].
% -spec xalj_cont_at_p(string(), integer(), integer(), integer(), integer()) -> boolean().
xalj_cont_at_p(S, I, N, Lo, Hi) ->
    ((I < N) andalso (al_at(S, I) >= Lo) andalso (al_at(S, I) =< Hi)).

%% Length (2..4) of the strictly valid UTF-8 sequence starting at i whose lead
%% byte is >= 128, or 0 when the bytes there are not valid UTF-8 (overlong,
%% surrogate, > U+10FFFF, truncated, lone continuation).
% -spec xalj_utf8_len(string(), integer(), integer()) -> integer().
xalj_utf8_len(S, I, N) ->
    C = al_at(S, I),
    case ((C >= 194) andalso (C =< 223)) of
        true -> case al_truthy(xalj_cont_at_p(S, al_wrap((I + 1)), N, 128, 191)) of
            true -> 2;
            false -> 0
        end;
        false -> case (C =:= 224) of
            true -> case (al_truthy(xalj_cont_at_p(S, al_wrap((I + 1)), N, 160, 191)) andalso
                al_truthy(xalj_cont_at_p(S, al_wrap((I + 2)), N, 128, 191))) of
                true -> 3;
                false -> 0
            end;
            false -> case (C =:= 237) of
                true -> case (al_truthy(xalj_cont_at_p(S, al_wrap((I + 1)), N, 128, 159)) andalso
                    al_truthy(xalj_cont_at_p(S, al_wrap((I + 2)), N, 128, 191))) of
                    true -> 3;
                    false -> 0
                end;
                false -> case ((C >= 225) andalso (C =< 239)) of
                    true -> case (al_truthy(xalj_cont_at_p(S, al_wrap((I + 1)), N, 128, 191)) andalso
                        al_truthy(xalj_cont_at_p(S, al_wrap((I + 2)), N, 128, 191))) of
                        true -> 3;
                        false -> 0
                    end;
                    false -> case (C =:= 240) of
                        true -> case (al_truthy(xalj_cont_at_p(S, al_wrap((I + 1)), N, 144, 191)) andalso
                            al_truthy(xalj_cont_at_p(S, al_wrap((I + 2)), N, 128, 191)) andalso
                            al_truthy(xalj_cont_at_p(S, al_wrap((I + 3)), N, 128, 191))) of
                            true -> 4;
                            false -> 0
                        end;
                        false -> case (C =:= 244) of
                            true -> case (al_truthy(xalj_cont_at_p(S, al_wrap((I + 1)), N, 128, 143)) andalso
                                al_truthy(xalj_cont_at_p(S, al_wrap((I + 2)), N, 128, 191)) andalso
                                al_truthy(xalj_cont_at_p(S, al_wrap((I + 3)), N, 128, 191))) of
                                true -> 4;
                                false -> 0
                            end;
                            false -> case ((C >= 241) andalso (C =< 243)) of
                                true -> case (al_truthy(xalj_cont_at_p(S, al_wrap((I + 1)), N, 128, 191)) andalso
                                    al_truthy(xalj_cont_at_p(S, al_wrap((I + 2)), N, 128, 191)) andalso
                                    al_truthy(xalj_cont_at_p(S, al_wrap((I + 3)), N, 128, 191))) of
                                    true -> 4;
                                    false -> 0
                                end;
                                false -> 0
                            end
                        end
                    end
                end
            end
        end
    end.

%% Valid UTF-8 passes through unchanged; every byte of an invalid sequence
%% becomes \u00XX; quote, backslash and controls are escaped.
% -spec xalj_json_esc_loop(string(), integer(), integer(), integer(), xal_strlist()) -> string().
xalj_json_esc_loop(S, I, N, Seg, Acc) ->
    case (I >= N) of
        true ->
            Acc2 = case (I > Seg) of
                true -> al_cons(al_sub(S, Seg, I), Acc);
                false -> Acc
            end,
            bytes_concat(lists:reverse(Acc2));
        false ->
            Cc = al_at(S, I),
            case (Cc < 128) of
                true ->
                    case ((Cc =:= 34) orelse (Cc =:= 92) orelse (Cc < 32)) of
                        true ->
                            Acc2_1 = case (I > Seg) of
                                true -> al_cons(al_sub(S, Seg, I), Acc);
                                false -> Acc
                            end,
                            xalj_json_esc_loop(
                                S,
                                al_wrap((I + 1)),
                                N,
                                al_wrap((I + 1)),
                                al_cons(xalj_json_esc_char(Cc), Acc2_1)
                            );
                        false -> xalj_json_esc_loop(S, al_wrap((I + 1)), N, Seg, Acc)
                    end;
                false ->
                    Ul = xalj_utf8_len(S, I, N),
                    case (Ul > 0) of
                        true -> xalj_json_esc_loop(S, al_wrap((I + Ul)), N, Seg, Acc);
                        false ->
                            Acc2_2 = case (I > Seg) of
                                true -> al_cons(al_sub(S, Seg, I), Acc);
                                false -> Acc
                            end,
                            xalj_json_esc_loop(
                                S,
                                al_wrap((I + 1)),
                                N,
                                al_wrap((I + 1)),
                                al_cons(xalj_json_esc_char(Cc), Acc2_2)
                            )
                    end
            end
    end.

%% Wrapper delegating JSON string escaping to the UTF-8-aware xalj-json-esc-loop.
% -spec xal_json_esc_loop(string(), integer(), integer(), xal_strlist()) -> string().
xal_json_esc_loop(S, I, N, Acc) ->
    xalj_json_esc_loop(S, I, N, I, Acc).

%% Format a string as a double-quoted JSON string literal.
% -spec xal_json_str(string()) -> string().
xal_json_str(S) ->
    bytes_concat(["\"", xal_json_esc_loop(S, 0, al_len(S), nil), "\""]).

%% Format a Lisp boolean as JSON 'true' or 'false'.
% -spec xal_json_bool(boolean()) -> string().
xal_json_bool(B) ->
    case al_truthy(B) of
        true -> "true";
        false -> "false"
    end.

%% True when `tgt` uses the archive/object-cache build summary schema (Darwin, iOS, iOS-Sim, Win64).
% local
% -spec xal_ext_summary_target_p(string()) -> boolean().
xal_ext_summary_target_p(Tgt) ->
    ((Tgt =:= "aarch64-apple-darwin") orelse
        (Tgt =:= "aarch64-apple-ios") orelse
        (Tgt =:= "aarch64-apple-ios-sim") orelse
        (Tgt =:= "x86_64-pc-windows-msvc")).

%% Print pretty-printed JSON build statistics (object/archive for Apple/Win64, whole-program -g ELF, or XAO ELF for Linux).
% !caps: !io
% -spec xal_print_build_json(list()) -> any().
xal_print_build_json(St) ->
    Tgt = al_vec_get_or(St, 25, ""),
    case (Tgt =:= "linux-dbg-elf") of
        true -> print(
            bytes_concat(
                [
                    "{\n",
                    "  \"target\": ",
                    xal_json_str(al_vec_get_or(St, 26, "")),
                    ",\n",
                    "  \"cache_mode\": \"whole_program_dbg_elf\",\n",
                    "  \"out_elf\": ",
                    xal_json_str(al_at(St, 0)),
                    ",\n",
                    "  \"manifest\": ",
                    xal_json_str(al_at(St, 1)),
                    ",\n",
                    "  \"compiler\": ",
                    xal_json_str(al_at(St, 2)),
                    ",\n",
                    "  \"cache_dir\": ",
                    xal_json_str(al_at(St, 3)),
                    ",\n",
                    "  \"total_modules\": ",
                    al_str(al_at(St, 4)),
                    ",\n",
                    "  \"elf_hit\": ",
                    xal_json_bool(al_at(St, 11)),
                    ",\n",
                    "  \"hits\": ",
                    al_str(al_at(St, 7)),
                    ",\n",
                    "  \"misses\": ",
                    al_str(al_at(St, 8)),
                    ",\n",
                    "  \"scan_ms\": ",
                    xal_fmt_ms10(al_at(St, 13)),
                    ",\n",
                    "  \"compile_ms\": ",
                    xal_fmt_ms10(al_at(St, 14)),
                    ",\n",
                    "  \"link_ms\": ",
                    xal_fmt_ms10(al_at(St, 16)),
                    ",\n",
                    "  \"total_ms\": ",
                    xal_fmt_ms10(al_at(St, 17)),
                    ",\n",
                    "  \"elf_bytes\": ",
                    al_str(al_at(St, 18)),
                    "\n",
                    "}"
                ]
            )
        );
        false -> case al_truthy(xal_ext_summary_target_p(Tgt)) of
            true -> print(
                bytes_concat(
                    [
                        "{\n",
                        "  \"target\": ",
                        xal_json_str(Tgt),
                        ",\n",
                        "  \"out_path\": ",
                        xal_json_str(al_at(St, 0)),
                        ",\n",
                        "  \"manifest\": ",
                        xal_json_str(al_at(St, 1)),
                        ",\n",
                        "  \"compiler\": ",
                        xal_json_str(al_at(St, 2)),
                        ",\n",
                        "  \"cache_dir\": ",
                        xal_json_str(al_at(St, 3)),
                        ",\n",
                        "  \"total_modules\": ",
                        al_str(al_at(St, 4)),
                        ",\n",
                        "  \"mod_parse_hits\": ",
                        al_str(al_at(St, 7)),
                        ",\n",
                        "  \"mod_parse_misses\": ",
                        al_str(al_at(St, 8)),
                        ",\n",
                        "  \"obj_hit\": ",
                        xal_json_bool(al_at(St, 11)),
                        ",\n",
                        "  \"scan_ms\": ",
                        xal_fmt_ms10(al_at(St, 13)),
                        ",\n",
                        "  \"compile_ms\": ",
                        xal_fmt_ms10(al_at(St, 14)),
                        ",\n",
                        "  \"link_ms\": ",
                        xal_fmt_ms10(al_at(St, 16)),
                        ",\n",
                        "  \"total_ms\": ",
                        xal_fmt_ms10(al_at(St, 17)),
                        ",\n",
                        "  \"out_bytes\": ",
                        al_str(al_at(St, 18)),
                        ",\n",
                        "  \"obj_bytes\": ",
                        al_str(al_at(St, 19)),
                        ",\n",
                        "  \"link_plan\": ",
                        xal_json_str(al_vec_get_or(St, 26, "")),
                        "\n",
                        "}"
                    ]
                )
            );
            false -> print(
                bytes_concat(
                    [
                        "{\n",
                        "  \"out_elf\": ",
                        xal_json_str(al_at(St, 0)),
                        ",\n",
                        "  \"manifest\": ",
                        xal_json_str(al_at(St, 1)),
                        ",\n",
                        "  \"compiler\": ",
                        xal_json_str(al_at(St, 2)),
                        ",\n",
                        "  \"cache_dir\": ",
                        xal_json_str(al_at(St, 3)),
                        ",\n",
                        "  \"total_objects\": ",
                        al_str(al_at(St, 4)),
                        ",\n",
                        "  \"user_objects\": ",
                        al_str(al_at(St, 5)),
                        ",\n",
                        "  \"include_stdlib\": ",
                        xal_json_bool(al_at(St, 6)),
                        ",\n",
                        "  \"hits\": ",
                        al_str(al_at(St, 7)),
                        ",\n",
                        "  \"misses\": ",
                        al_str(al_at(St, 8)),
                        ",\n",
                        "  \"user_hits\": ",
                        al_str(al_at(St, 9)),
                        ",\n",
                        "  \"user_misses\": ",
                        al_str(al_at(St, 10)),
                        ",\n",
                        "  \"rt_hit\": ",
                        xal_json_bool(al_at(St, 11)),
                        ",\n",
                        "  \"stdlib_hit\": ",
                        xal_json_bool(al_at(St, 12)),
                        ",\n",
                        "  \"scan_ms\": ",
                        xal_fmt_ms10(al_at(St, 13)),
                        ",\n",
                        "  \"compile_ms\": ",
                        xal_fmt_ms10(al_at(St, 14)),
                        ",\n",
                        "  \"load_ms\": ",
                        xal_fmt_ms10(al_at(St, 15)),
                        ",\n",
                        "  \"link_ms\": ",
                        xal_fmt_ms10(al_at(St, 16)),
                        ",\n",
                        "  \"total_ms\": ",
                        xal_fmt_ms10(al_at(St, 17)),
                        ",\n",
                        "  \"elf_bytes\": ",
                        al_str(al_at(St, 18)),
                        ",\n",
                        "  \"code_bytes\": ",
                        al_str(al_at(St, 19)),
                        ",\n",
                        "  \"data_bytes\": ",
                        al_str(al_at(St, 20)),
                        ",\n",
                        "  \"symbols\": ",
                        al_str(al_at(St, 21)),
                        ",\n",
                        "  \"exports\": ",
                        al_str(al_at(St, 22)),
                        ",\n",
                        "  \"rel32\": ",
                        al_str(al_at(St, 23)),
                        ",\n",
                        "  \"rel64\": ",
                        al_str(al_at(St, 24)),
                        "\n",
                        "}"
                    ]
                )
            )
        end
    end.

%% Print a concise single-line human-readable build summary with size, cache hits, and stage timings.
% !caps: !io
% -spec xal_print_build_text(list()) -> any().
xal_print_build_text(St) ->
    Tgt = al_vec_get_or(St, 25, ""),
    case (Tgt =:= "linux-dbg-elf") of
        true -> print(
            bytes_concat(
                [
                    "Built ",
                    al_at(St, 0),
                    " (",
                    al_str(al_at(St, 18)),
                    " B, ",
                    al_str(al_at(St, 4)),
                    " modules, whole-program -g ELF cache ",
                    case al_truthy(al_at(St, 11)) of
                        true -> "hit";
                        false -> "miss"
                    end,
                    ") in ",
                    xal_fmt_ms10(al_at(St, 17)),
                    " ms (scan=",
                    xal_fmt_ms10(al_at(St, 13)),
                    ", compile=",
                    xal_fmt_ms10(al_at(St, 14)),
                    ", link=",
                    xal_fmt_ms10(al_at(St, 16)),
                    ")"
                ]
            )
        );
        false -> case al_truthy(xal_ext_summary_target_p(Tgt)) of
            true -> print(
                bytes_concat(
                    [
                        "Built ",
                        al_at(St, 0),
                        " (",
                        al_str(al_at(St, 18)),
                        " B, ",
                        al_str(al_at(St, 4)),
                        " modules, parse cache ",
                        al_str(al_at(St, 7)),
                        "/",
                        al_str(al_at(St, 4)),
                        " hits, obj=",
                        case al_truthy(al_at(St, 11)) of
                            true -> "hit";
                            false -> "miss"
                        end,
                        ") in ",
                        xal_fmt_ms10(al_at(St, 17)),
                        " ms (scan=",
                        xal_fmt_ms10(al_at(St, 13)),
                        ", compile=",
                        xal_fmt_ms10(al_at(St, 14)),
                        ", link=",
                        xal_fmt_ms10(al_at(St, 16)),
                        ")"
                    ]
                )
            );
            false -> print(
                bytes_concat(
                    [
                        "Built ",
                        al_at(St, 0),
                        " (",
                        al_str(al_at(St, 18)),
                        " B, ",
                        al_str(al_at(St, 5)),
                        " engines, cache ",
                        al_str(al_at(St, 7)),
                        "/",
                        al_str(al_at(St, 4)),
                        " hits) in ",
                        xal_fmt_ms10(al_at(St, 17)),
                        " ms (scan=",
                        xal_fmt_ms10(al_at(St, 13)),
                        ", compile=",
                        xal_fmt_ms10(al_at(St, 14)),
                        ", load=",
                        xal_fmt_ms10(al_at(St, 15)),
                        ", link=",
                        xal_fmt_ms10(al_at(St, 16)),
                        ")"
                    ]
                )
            )
        end
    end.

%% Self-test verifying XAO1 symbol escaping/unescaping (including empty \e and special bytes) across XAO7 round-trips.
xal_st_name_escape() ->
    Txt = ("XAO1 o_esc_\nINIT NONE\nTEXT_LEN 1\nTEXT_HEX c3\nTEXT_DEF xfn:a\\sb\\tc\\nd\\r\\\\e;\"|#:,é% 0\n" ++ "GDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 8\nCDATA_HEX 0000000000000000\nEXPORT a\\sb xclo:a\\sb @cdata+0 1\nEXPORT \\e xclo: @cdata+0 1\nEND\n"),
    {values, O1, E1} = xal_parse_xao1(Txt),
    case al_truthy(E1) of
        true -> ("name-escape parse: " ++ E1);
        false ->
            Defs = al_at(O1, 7),
            {values, Q1, D1} = xal_decode_xao2(xal_encode_xao2(O1)),
            case al_truthy(D1) of
                true -> ("name-escape XAO7 round trip: " ++ D1);
                false ->
                    S1 = xal_serialize_xao1(Q1),
                    case (string_find(S1, "TEXT_DEF xfn:a\\sb\\tc\\nd\\r\\\\e", 0) < 0) of
                        true -> "name-escape: serializer did not re-escape names";
                        false -> case (string_find(S1, "EXPORT \\e xclo: ", 0) < 0) of
                            true -> "name-escape: empty name not re-escaped";
                            false -> {values, O2, E2} = xal_parse_xao1(S1),
                            case (al_truthy(E2) orelse (not (al_at(O2, 7) =:= Defs))) of
                                true -> "name-escape: serialize/parse round trip differs";
                                false ->
                                    {values, _O3, E3} = xal_parse_xao1("XAO1 o_bad_\nTEXT_DEF xfn:a\\q 0\nEND\n"),
                                    case (E3 =:= nil orelse E3 =:= []) of
                                        true -> "name-escape: malformed escape accepted";
                                        false -> nil
                                    end
                            end
                        end
                    end
            end
    end.

%% Cache identity self-tests: SHA-256 keys, key sensitivity, old-format caches ignored, stale temp reaping
%% Check that a string is a 64-character lowercase hexadecimal SHA-256 digest.
% -spec xal_st_hex_ok_p(string()) -> boolean().
xal_st_hex_ok_p(H) ->
    ((al_len(H) =:= 64) andalso (H =:= string:lowercase(H))).

%% Self-test verifying SHA-256 content keys, manifest key sensitivity, length-prefixed multi-hashing, scanner-version sig invalidation, and bumped cache filenames.
xal_st_cache_checks_1() ->
    SrcA = "(def f () 1)",
    Ha = xal_hash16(SrcA),
    Fa = [al_vec([0, "m/a.aln", 12, 7, Ha])],
    Fb = [al_vec([0, "m/a.aln", 12, 7, xal_hash16("(def f () 2)")])],
    K1 = xal_manifest_key("ck", Fa),
    K2 = xal_manifest_key("ck", Fb),
    K3 = xal_manifest_key("ck2", Fa),
    Eh = xal_sig_entry_hash(Ha),
    SumCur = xal_scan_summary(SrcA, 12, 7, Ha),
    SumStale = al_vec([
        12,
        7,
        Ha,
        al_at(SumCur, 3),
        al_at(SumCur, 4),
        al_at(SumCur, 5),
        al_at(SumCur, 6),
        al_at(SumCur, 7),
        al_at(SumCur, 8),
        al_at(SumCur, 9),
        al_at(SumCur, 10)
    ]),
    BStale = xal_enc_sig_entries(["m/a.aln"], al_put(#{}, "m/a.aln", SumStale), [bytes_u32(1), "XSG8"]),
    MStale = xal_dec_sig_entries(BStale, 8, al_len(BStale), 1, #{}),
    BCur = xal_enc_sig_entries(["m/a.aln"], al_put(#{}, "m/a.aln", SumCur), [bytes_u32(1), "XSG8"]),
    MCur = xal_dec_sig_entries(BCur, 8, al_len(BCur), 1, #{}),
    PStale = xal_prep_sources(["m/a.aln"], Fa, MStale, nil, nil, #{}, nil),
    PCur = xal_prep_sources(["m/a.aln"], Fa, MCur, nil, nil, #{}, nil),
    case (not ((xal_hash16("abc") =:= "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad") andalso
        (xal_sha256_hex("") =:= "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855") andalso
        (xal_hash8("abc") =:= "ba7816bf"))) of
        true -> "cache self-test: unexpected SHA-256 hex encoding";
        false -> case (not (al_truthy(xal_valid_plan_path_p("/cache/object.xao2", "/cache")) andalso
            al_truthy(xal_valid_plan_path_p("/cache/.object", "/cache/")) andalso
            al_truthy(xal_valid_plan_path_p("nested/object.xao2", ".")) andalso
            (not al_truthy(xal_valid_plan_path_p("/cache2/object.xao2", "/cache"))) andalso
            (not al_truthy(xal_valid_plan_path_p("/cache/nested/object.xao2", "/cache"))) andalso
            (not al_truthy(xal_valid_plan_path_p("/cache/..", "/cache/"))) andalso
            (not al_truthy(xal_valid_plan_path_p("/cache/", "/cache"))) andalso
            (not al_truthy(xal_valid_plan_path_p("/object.xao2", "."))) andalso
            (not al_truthy(xal_valid_plan_path_p("nested//object.xao2", "."))) andalso
            (not al_truthy(xal_valid_plan_path_p("nested/", "."))) andalso
            (not al_truthy(xal_valid_plan_path_p(("object" ++ bytes_byte(0)), "."))))) of
            true -> "cache self-test: plan path validation mismatch";
            false -> case (not al_truthy(xal_st_hex_ok_p(K1))) of
                true -> "cache self-test: manifest key is not a 256-bit hex digest";
                false -> case (K1 =:= K2) of
                    true -> "cache self-test: manifest key unchanged after a one-byte source change";
                    false -> case (K1 =:= K3) of
                        true -> "cache self-test: manifest key ignores the compiler key";
                        false -> case (xal_hash16("(def f () 1)") =:= xal_hash16("(def f () 2)")) of
                            true -> "cache self-test: source hash ignores a one-byte change";
                            false -> case (xal_hash16_multi(["ab", "c"]) =:= xal_hash16_multi(["a", "bc"])) of
                                true -> "cache self-test: multi-key encoding is ambiguous";
                                false -> case ((not al_truthy(xal_st_hex_ok_p(Eh))) orelse (Eh =:= Ha)) of
                                    true -> "cache self-test: sig entry hash did not mix scanner version";
                                    false -> case ((not (al_len(al_at(PStale, 2)) =:= 0)) orelse (not (xal_list_len(al_at(PStale, 3)) =:= 1))) of
                                        true -> "cache self-test: stale pre-versioning XSG8 entry was not invalidated";
                                        false -> case ((not (al_len(al_at(PCur, 2)) =:= 1)) orelse (not al_null(al_at(PCur, 3)))) of
                                            true -> "cache self-test: current-version XSG8 entry did not hit";
                                            false -> case (xal_plan_file_name() =:= "_plan_v1.bin") of
                                                true -> "cache self-test: plan cache format not bumped";
                                                false -> case (xal_sig_file_name() =:= "_sigs_v5.bin") of
                                                    true -> "cache self-test: sig cache format not bumped";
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
            end
        end
    end.

%% Self-test verifying private cache dir validation, stale .tmp_ reaping, legacy-format cleanup, and preservation of user files.
% !caps: (!fs !exec !try)
% -spec xal_st_cache_dir_checks(string()) -> any().
xal_st_cache_dir_checks(Td) ->
    OldT = xal_path_join(Td, ".tmp_mall_123.aln"),
    NewT = xal_path_join(Td, ".tmp_mall_456.aln"),
    Keep = xal_path_join(Td, "keep_x.xao2"),
    Oldp = xal_path_join(Td, "_plan_v1.bin"),
    Olds = xal_path_join(Td, "_sigs_v5.bin"),
    Oldo = xal_path_join(Td, "mod_0123456789abcdef.xao2"),
    Newo = xal_path_join(Td, ("mod_" ++ xal_hash16("k") ++ ".xao2")),
    W6 = al_try(fun() -> bytes_write_file("x", Oldo, 384) end),
    Look = xal_path_join(Td, "notes_0123456789abcdef.xao2"),
    Look2 = xal_path_join(Td, "_sigs_v3.bin"),
    Orph = xal_path_join(Td, "xif_0123456789abcdef.xif.mac"),
    Wl = al_try(fun() -> bytes_write_file("user", Look, 384) end),
    Wl2 = al_try(fun() -> bytes_write_file("user", Look2, 384) end),
    Wm = al_try(fun() -> bytes_write_file("m", Orph, 384) end),
    Wm1 = al_try(fun() -> bytes_write_file("m", (Oldp ++ ".mac"), 384) end),
    Wm2 = al_try(fun() -> bytes_write_file("m", (Olds ++ ".mac"), 384) end),
    Wm3 = al_try(fun() -> bytes_write_file("m", (Oldo ++ ".mac"), 384) end),
    W7 = al_try(fun() -> bytes_write_file("x", Newo, 384) end),
    Mk = xal_path_join(Td, ".alien-cache-marker"),
    W8 = al_try(fun() -> bytes_write_file("marker", Mk, 384) end),
    W1 = al_try(fun() -> bytes_write_file("x", OldT, 384) end),
    W2 = al_try(fun() -> bytes_write_file("x", NewT, 384) end),
    W3 = al_try(fun() -> bytes_write_file("x", Keep, 384) end),
    W4 = al_try(fun() -> bytes_write_file("XPL1garbage-garbage-garbage-garbage", Oldp, 384) end),
    W5 = al_try(fun() -> bytes_write_file("XSG6garbage", Olds, 384) end),
    _T = sys_exec(["/usr/bin/touch", "-d", "3 hours ago", OldT, Keep], ""),
    case (not ((al_at(W1, 0) =:= ok) andalso
        (al_at(W2, 0) =:= ok) andalso
        (al_at(W3, 0) =:= ok) andalso
        (al_at(W4, 0) =:= ok) andalso
        (al_at(W5, 0) =:= ok) andalso
        (al_at(W6, 0) =:= ok) andalso
        (al_at(W7, 0) =:= ok) andalso
        (al_at(W8, 0) =:= ok) andalso
        (al_at(Wl, 0) =:= ok) andalso
        (al_at(Wl2, 0) =:= ok) andalso
        (al_at(Wm, 0) =:= ok) andalso
        (al_at(Wm1, 0) =:= ok) andalso
        (al_at(Wm2, 0) =:= ok) andalso
        (al_at(Wm3, 0) =:= ok))) of
        true -> "cache self-test: cannot create fixtures";
        false -> case al_null(xal_prepare_cache_dir(Td)) of
            true -> "cache self-test: private cache dir rejected";
            false -> case al_truthy(sys_stat(OldT)) of
                true -> "cache self-test: stale .tmp_ file was not reaped";
                false -> case al_null(sys_stat(NewT)) of
                    true -> "cache self-test: fresh .tmp_ file was reaped";
                    false -> case al_null(sys_stat(Keep)) of
                        true -> "cache self-test: non-temp cache file was reaped";
                        false -> case al_truthy(sys_stat(Oldp)) of
                            true -> "cache self-test: old-format plan file was not removed";
                            false -> case al_truthy(sys_stat(Olds)) of
                                true -> "cache self-test: old-format sig file was not removed";
                                false -> case al_truthy(sys_stat(Oldo)) of
                                    true -> "cache self-test: old-format 16-hex object was not removed";
                                    false -> case al_truthy(sys_stat((Oldp ++ ".mac"))) of
                                        true -> "cache self-test: old-format plan sidecar was left behind";
                                        false -> case al_truthy(sys_stat((Olds ++ ".mac"))) of
                                            true -> "cache self-test: old-format sig sidecar was left behind";
                                            false -> case al_truthy(sys_stat((Oldo ++ ".mac"))) of
                                                true -> "cache self-test: old-format object sidecar was left behind";
                                                false -> case al_truthy(sys_stat(Orph)) of
                                                    true -> "cache self-test: orphan old-format sidecar was not removed";
                                                    false -> case al_null(sys_stat(Look)) of
                                                        true -> "cache self-test: look-alike user .xao2 without sidecar was deleted";
                                                        false -> case al_null(sys_stat(Look2)) of
                                                            true -> "cache self-test: look-alike user _sigs_v3.bin without sidecar was deleted";
                                                            false -> case al_null(sys_stat(Newo)) of
                                                                true -> "cache self-test: current-format 64-hex object was removed";
                                                                false -> case al_null(sys_stat(Mk)) of
                                                                    true -> "cache self-test: Makefile .alien-cache-marker was removed";
                                                                    false -> Key = "0123456789abcdef0123456789abcdef0123456789abcdef",
                                                                    Sg = al_try(fun() -> xal_load_sig_cache(Key, xal_path_join(Td, xal_sig_file_name())) end),
                                                                    Pl = al_try(fun() -> xal_try_load_plan(Key, xal_path_join(Td, xal_plan_file_name()), xal_hash16("m"), Td) end),
                                                                    case (not ((al_at(Sg, 0) =:= ok) andalso (xal_list_len(maps:keys(al_at(Sg, 1))) =:= 0))) of
                                                                        true -> "cache self-test: old-format sig cache was not ignored";
                                                                        false -> case (not (al_at(Pl, 0) =:= ok)) of
                                                                            true -> "cache self-test: old-format plan cache was not ignored";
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
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% A refused (group-writable or symlinked/traversal) cache dir must be left untouched: no reaping or subdir creation.
% !caps: (!io !fs !exec !try)
% -spec xal_st_refused_dir_check(string()) -> any().
xal_st_refused_dir_check(Td) ->
    Bad = xal_path_join(Td, "refused"),
    T1 = xal_path_join(Bad, ".tmp_old_1.aln"),
    O1 = xal_path_join(Bad, "_plan_v1.bin"),
    Victim = xal_path_join(Td, "refused_sym_victim"),
    Exsub = xal_path_join(Victim, "existing_sub"),
    Reald = xal_path_join(Td, "refused_real_dir"),
    Symc = xal_path_join(Td, "refused_sym_cache"),
    Dang = xal_path_join(Td, "refused_dang_sym"),
    _M = sys_exec(["/bin/mkdir", "-m", "770", Bad], ""),
    _Mv = sys_exec(["/bin/mkdir", "-m", "700", Victim], ""),
    _Me = sys_exec(["/bin/mkdir", "-m", "700", Exsub], ""),
    _Mr = sys_exec(["/bin/mkdir", "-m", "700", Reald], ""),
    _Ln = sys_exec(["/bin/ln", "-s", "--", Victim, Symc], ""),
    _Lnd = sys_exec(["/bin/ln", "-s", "--", xal_path_join(Victim, "nonexistent"), Dang], ""),
    W1 = al_try(fun() -> bytes_write_file("x", T1, 384) end),
    W2 = al_try(fun() -> bytes_write_file("x", O1, 384) end),
    _T = sys_exec(["/usr/bin/touch", "-d", "3 hours ago", T1], ""),
    _C = sys_exec(["/bin/chmod", "770", Bad], ""),
    Exe = al_car(sys_argv()),
    Comp = xal_path_join(Td, "refused_sym_fake_comp"),
    Src = xal_path_join(Td, "refused_sym_u.aln"),
    Man = xal_path_join(Td, "refused_sym_m.manifest"),
    Wc = al_try(fun() -> bytes_write_file("fake", Comp, 448) end),
    Ws = al_try(fun() -> bytes_write_file("(def main () 0)\n", Src, 384) end),
    Wm = al_try(fun() -> bytes_write_file((Src ++ "\n"), Man, 384) end),
    OutEx = xal_path_join(Td, "refused_sym_out.elf"),
    RCwd = sys_exec(
        [
            "/bin/sh",
            "-c",
            "CDPATH=; cd -- \"$1\" && shift && exec -- \"$@\"",
            "_",
            Symc,
            Exe,
            "--manifest",
            Man,
            "--out-elf",
            OutEx,
            "--compiler",
            Comp,
            "--cache-dir",
            "rel_sub"
        ],
        ""
    ),
    RCwdEx = sys_exec(
        [
            "/bin/sh",
            "-c",
            "CDPATH=; cd -- \"$1\" && shift && exec -- \"$@\"",
            "_",
            Symc,
            Exe,
            "--manifest",
            Man,
            "--out-elf",
            OutEx,
            "--compiler",
            Comp,
            "--cache-dir",
            "existing_sub"
        ],
        ""
    ),
    PfSym = begin
        {values, St, _D, _K, _S, _Si} = xal_preflight_build(xal_path_join(Symc, "existing_sub"), OutEx),
        St
    end,
    PfDot = begin
        {values, St_1, _D_1, _K_1, _S_1, _Si_1} = xal_preflight_build(xal_path_join(Td, "refused_real_dir/../refused_sym_cache/existing_sub"), OutEx),
        St_1
    end,
    case (not ((al_at(W1, 0) =:= ok) andalso
        (al_at(W2, 0) =:= ok) andalso
        (al_at(Wc, 0) =:= ok) andalso
        (al_at(Ws, 0) =:= ok) andalso
        (al_at(Wm, 0) =:= ok))) of
        true -> "refused-dir self-test: cannot create fixtures";
        false -> case al_truthy(xal_prepare_cache_dir(Bad)) of
            true -> "refused-dir self-test: group-writable cache dir was accepted";
            false -> case al_null(sys_stat(T1)) of
                true -> "refused-dir self-test: stale .tmp_ file deleted in a refused dir";
                false -> case al_null(sys_stat(O1)) of
                    true -> "refused-dir self-test: old-format file deleted in a refused dir";
                    false -> case al_truthy(xal_prepare_cache_dir(Symc)) of
                        true -> "refused-dir self-test: direct symlink cache dir was accepted";
                        false -> case al_truthy(xal_prepare_cache_dir(xal_path_join(Symc, "sub"))) of
                            true -> "refused-dir self-test: child of symlink cache dir was accepted";
                            false -> case al_truthy(xal_prepare_cache_dir(xal_path_join(Td, "refused_ghost/../refused_sym_cache/sub"))) of
                                true -> "refused-dir self-test: ghost/../sym_cache/sub traversal was accepted";
                                false -> case al_truthy(xal_prepare_cache_dir(xal_path_join(Td, "refused_ghost/../refused_sym_cache/.."))) of
                                    true -> "refused-dir self-test: ghost/../sym_cache/.. traversal was accepted";
                                    false -> case al_truthy(xal_prepare_cache_dir(xal_path_join(Td, "refused_ghost/../refused_dang_sym/.."))) of
                                        true -> "refused-dir self-test: ghost/../dang_sym/.. dangling symlink traversal was accepted";
                                        false -> case al_truthy(xal_prepare_cache_dir(xal_path_join(Td, "refused_ghost/../refused_dang_sym/../sub"))) of
                                            true -> "refused-dir self-test: ghost/../dang_sym/../sub dangling symlink traversal was accepted";
                                            false -> case (not (PfSym =:= 'bad-cache')) of
                                                true -> "refused-dir self-test: xal-preflight-build accepted existing 0700 dir under symlink parent";
                                                false -> case (not (PfDot =:= 'bad-cache')) of
                                                    true -> "refused-dir self-test: xal-preflight-build accepted real_dir/../sym_cache/existing_sub";
                                                    false -> case (al_car(RCwd) =:= 0) of
                                                        true -> "refused-dir self-test: relative --cache-dir in symlinked CWD was accepted";
                                                        false -> case (al_car(RCwdEx) =:= 0) of
                                                            true -> "refused-dir self-test: relative existing --cache-dir in symlinked CWD was accepted";
                                                            false -> case al_truthy(sys_stat(xal_path_join(Victim, "sub"))) of
                                                                true -> "refused-dir self-test: sub dir created inside symlink target";
                                                                false -> case al_truthy(sys_stat(xal_path_join(Victim, "rel_sub"))) of
                                                                    true -> "refused-dir self-test: rel_sub created inside symlink target via CWD";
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
                            end
                        end
                    end
                end
            end
        end
    end.

%% Self-test assertion requiring xal-output-cache-alias to reject an aliased output path with the expected diagnostic.
% !caps: (!fs-ro !exec !try)
% -spec xal_st_alias_expect_hit(string(), string(), any(), any(), any(), any(), string()) -> any().
xal_st_alias_expect_hit(Label, Out, Cdir, Kfile, Pfile, Sdir, WantSub) ->
    {values, Hit, Err} = xal_output_cache_alias(Out, Cdir, Kfile, Pfile, Sdir),
    case al_truthy(Err) of
        true -> ("cache-alias self-test (" ++ Label ++ "): unexpected check error: " ++ Err);
        false -> case (Hit =:= nil orelse Hit =:= []) of
            true -> ("cache-alias self-test (" ++ Label ++ "): aliased output was accepted: " ++ Out);
            false -> case (string_find(Hit, WantSub, 0) < 0) of
                true -> ("cache-alias self-test (" ++ Label ++ "): expected '" ++ WantSub ++ "' in: " ++ Hit);
                false -> nil
            end
        end
    end.

%% Self-test assertion requiring xal-output-cache-alias to accept a valid non-aliasing output path.
% !caps: (!fs-ro !exec !try)
% -spec xal_st_alias_expect_ok(string(), string(), any(), any(), any(), any()) -> any().
xal_st_alias_expect_ok(Label, Out, Cdir, Kfile, Pfile, Sdir) ->
    {values, Hit, Err} = xal_output_cache_alias(Out, Cdir, Kfile, Pfile, Sdir),
    case al_truthy(Err) of
        true -> ("cache-alias self-test (" ++ Label ++ "): unexpected check error: " ++ Err);
        false -> case al_truthy(Hit) of
            true -> ("cache-alias self-test (" ++ Label ++ "): valid output rejected: " ++ Hit);
            false -> nil
        end
    end.

%% End-to-end CLI self-test asserting that alien-link rejects an aliased --out-elf before writing or staging.
% !caps: !exec
% -spec xal_st_cli_alias_reject(string(), string(), any(), string(), string(), string(), string(), string()) -> any().
xal_st_cli_alias_reject(Label, Exe, Kf, Man, Comp, Cdir, Out, WantSub) ->
    Cmd = case al_truthy(Kf) of
        true ->
            [
                "/usr/bin/env",
                ("ALIEN_XAO_KEY_FILE=" ++ Kf),
                Exe,
                "--manifest",
                Man,
                "--out-elf",
                Out,
                "--compiler",
                Comp,
                "--cache-dir",
                Cdir
            ];
        false -> [Exe, "--manifest", Man, "--out-elf", Out, "--compiler", Comp, "--cache-dir", Cdir]
    end,
    R = sys_exec(Cmd, ""),
    Comb = (al_car(al_cdr(R)) ++ al_nth(2, R)),
    case (al_car(R) =:= 0) of
        true -> ("cache-alias CLI (" ++ Label ++ "): accepted aliased --out-elf " ++ Out);
        false -> case (string_find(Comb, WantSub, 0) < 0) of
            true -> ("cache-alias CLI (" ++ Label ++ "): expected '" ++ WantSub ++ "', got: " ++ xal_tail_str(Comb, 200));
            false -> nil
        end
    end.

%% Comprehensive self-test covering cache-dir, key-file, plan-file, staging-dir, symlink, and input aliasing guards.
% !caps: (!io !fs !exec !actors !try)
% -spec xal_st_cache_alias_checks(string()) -> any().
xal_st_cache_alias_checks(Td) ->
    Exe = al_car(sys_argv()),
    Cdir = xal_path_join(Td, "acache"),
    Cdir2 = xal_path_join(Td, "acache2"),
    CdirSym = xal_path_join(Td, "acache_sym"),
    Kdir = xal_path_join(Td, "akeys"),
    Kfile = xal_path_join(Kdir, "cache.key"),
    Sdir = xal_path_join(Td, ".alien-xao.fake"),
    Fhome = xal_path_join(Td, "fhome"),
    Defkey = xal_path_join(Fhome, ".config/alien/xao-cache.key"),
    Comp = xal_path_join(Td, "fake_comp"),
    Src = xal_path_join(Td, "u.aln"),
    Man = xal_path_join(Td, "m.manifest"),
    Plan = xal_path_join(Cdir, xal_plan_file_name()),
    SymCdir = xal_path_join(Td, "sym_cache"),
    SymPlan = xal_path_join(Td, "sym_plan"),
    SymNew = xal_path_join(Td, "sym_new"),
    SymKey = xal_path_join(Td, "sym_key"),
    SymIn = xal_path_join(Td, "sym_in"),
    SymDangIn = xal_path_join(Td, "sym_dang_in"),
    SymDir = xal_path_join(Td, "sym_dir"),
    OutInCache = xal_path_join(CdirSym, "out_link"),
    Setup = sys_exec(
        [
            "/bin/sh",
            "-c",
            ("set -eu; umask 077; " ++ "mkdir -m 700 -- \"$1\" \"$2\" \"$3\" \"$4\" \"$5\" \"$6\"; " ++ "printf '0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef' > \"$7\"; chmod 600 -- \"$7\"; " ++ "ln -s -- \"$1\" \"$8\"; " ++ "ln -s -- \"$1/_plan_v2.bin\" \"$9\"; " ++ "ln -s -- \"$1/nonexistent.xao2\" \"${10}\"; " ++ "ln -s -- \"$7\" \"${11}\"; " ++ "ln -s -- \"${12}\" \"${13}\"; " ++ "ln -s -- \"${14}/not_yet.aln\" \"${15}\"; " ++ "ln -s -- \"${14}\" \"${16}\"; " ++ "ln -s -- \"${14}/safe_out\" \"${17}\""),
            "_",
            Cdir,
            Cdir2,
            CdirSym,
            Kdir,
            Sdir,
            Fhome,
            Kfile,
            SymCdir,
            SymPlan,
            SymNew,
            SymKey,
            Src,
            SymIn,
            Td,
            SymDangIn,
            SymDir,
            OutInCache
        ],
        ""
    ),
    Wc = al_try(fun() -> bytes_write_file("fake-compiler-bytes", Comp, 448) end),
    Ws = al_try(fun() -> bytes_write_file("(def xa-cli-main () 0)\n", Src, 384) end),
    Wm = al_try(fun() -> bytes_write_file((Src ++ "\n"), Man, 384) end),
    case (not ((al_car(Setup) =:= 0) andalso
        (al_at(Wc, 0) =:= ok) andalso
        (al_at(Ws, 0) =:= ok) andalso
        (al_at(Wm, 0) =:= ok))) of
        true -> "cache-alias self-test: cannot create fixtures";
        false ->
            case xal_st_alias_expect_hit("cache-dir", Cdir, Cdir, Kfile, Plan, Sdir, "cache directory") of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case xal_st_alias_expect_hit(
                        "cache-dir-slash",
                        (Cdir ++ "/"),
                        Cdir,
                        Kfile,
                        Plan,
                        Sdir,
                        "cache directory"
                    ) of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            case xal_st_alias_expect_hit(
                                "cache-dir-dot",
                                xal_path_join(Cdir, "."),
                                Cdir,
                                Kfile,
                                Plan,
                                Sdir,
                                "cache directory"
                            ) of
                                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                _ ->
                                    case xal_st_alias_expect_hit(
                                        "cache-dir-dotdot",
                                        xal_path_join(Cdir, ".."),
                                        Cdir,
                                        Kfile,
                                        Plan,
                                        Sdir,
                                        "cache directory"
                                    ) of
                                        AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                        _ ->
                                            case xal_st_alias_expect_hit(
                                                "cache-dir-sub-dotdot2",
                                                xal_path_join(Cdir, "sub/../.."),
                                                Cdir,
                                                Kfile,
                                                Plan,
                                                Sdir,
                                                "cache directory"
                                            ) of
                                                AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                                _ ->
                                                    case xal_st_alias_expect_hit("cache-dir-sym", SymCdir, Cdir, Kfile, Plan, Sdir, "cache directory") of
                                                        AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                        _ ->
                                                            case xal_st_alias_expect_hit("key-file", Kfile, Cdir, Kfile, Plan, Sdir, "cache key file") of
                                                                AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                                                                _ ->
                                                                    case xal_st_alias_expect_hit("key-sym", SymKey, Cdir, Kfile, Plan, Sdir, "cache key file") of
                                                                        AlOr_8 when AlOr_8 =/= nil, AlOr_8 =/= false -> AlOr_8;
                                                                        _ ->
                                                                            case xal_st_alias_expect_hit("plan-missing", Plan, Cdir, Kfile, Plan, Sdir, "plan file") of
                                                                                AlOr_9 when AlOr_9 =/= nil, AlOr_9 =/= false -> AlOr_9;
                                                                                _ ->
                                                                                    case xal_st_alias_expect_hit("plan-dangling-sym", SymPlan, Cdir, Kfile, Plan, Sdir, "plan file") of
                                                                                        AlOr_10 when AlOr_10 =/= nil, AlOr_10 =/= false -> AlOr_10;
                                                                                        _ ->
                                                                                            case xal_st_alias_expect_hit(
                                                                                                "cache-new-file",
                                                                                                xal_path_join(Cdir, "new.elf"),
                                                                                                Cdir,
                                                                                                Kfile,
                                                                                                Plan,
                                                                                                Sdir,
                                                                                                "cache directory"
                                                                                            ) of
                                                                                                AlOr_11 when AlOr_11 =/= nil, AlOr_11 =/= false -> AlOr_11;
                                                                                                _ ->
                                                                                                    case xal_st_alias_expect_hit(
                                                                                                        "cache-new-sub",
                                                                                                        xal_path_join(Cdir, "sub/new.elf"),
                                                                                                        Cdir,
                                                                                                        Kfile,
                                                                                                        Plan,
                                                                                                        Sdir,
                                                                                                        "cache directory"
                                                                                                    ) of
                                                                                                        AlOr_12 when AlOr_12 =/= nil, AlOr_12 =/= false -> AlOr_12;
                                                                                                        _ ->
                                                                                                            case xal_st_alias_expect_hit(
                                                                                                                "cache-sym-new",
                                                                                                                xal_path_join(SymCdir, "new.elf"),
                                                                                                                Cdir,
                                                                                                                Kfile,
                                                                                                                Plan,
                                                                                                                Sdir,
                                                                                                                "cache directory"
                                                                                                            ) of
                                                                                                                AlOr_13 when AlOr_13 =/= nil, AlOr_13 =/= false -> AlOr_13;
                                                                                                                _ ->
                                                                                                                    case xal_st_alias_expect_hit("cache-dangling-sym", SymNew, Cdir, Kfile, Plan, Sdir, "cache directory") of
                                                                                                                        AlOr_14 when AlOr_14 =/= nil, AlOr_14 =/= false -> AlOr_14;
                                                                                                                        _ ->
                                                                                                                            case xal_st_alias_expect_hit(
                                                                                                                                "cache-sym-pointing-out",
                                                                                                                                OutInCache,
                                                                                                                                CdirSym,
                                                                                                                                Kfile,
                                                                                                                                "",
                                                                                                                                Sdir,
                                                                                                                                "cache directory"
                                                                                                                            ) of
                                                                                                                                AlOr_15 when AlOr_15 =/= nil, AlOr_15 =/= false -> AlOr_15;
                                                                                                                                _ ->
                                                                                                                                    case xal_st_alias_expect_hit(
                                                                                                                                        "cache-sym-pointing-out-slash",
                                                                                                                                        (OutInCache ++ "/"),
                                                                                                                                        CdirSym,
                                                                                                                                        Kfile,
                                                                                                                                        "",
                                                                                                                                        Sdir,
                                                                                                                                        "cache directory"
                                                                                                                                    ) of
                                                                                                                                        AlOr_16 when AlOr_16 =/= nil, AlOr_16 =/= false -> AlOr_16;
                                                                                                                                        _ ->
                                                                                                                                            case xal_st_alias_expect_hit("stage-dir", Sdir, Cdir, Kfile, Plan, Sdir, "staging directory") of
                                                                                                                                                AlOr_17 when AlOr_17 =/= nil, AlOr_17 =/= false -> AlOr_17;
                                                                                                                                                _ ->
                                                                                                                                                    case xal_st_alias_expect_hit(
                                                                                                                                                        "stage-file",
                                                                                                                                                        xal_path_join(Sdir, "compiler"),
                                                                                                                                                        Cdir,
                                                                                                                                                        Kfile,
                                                                                                                                                        Plan,
                                                                                                                                                        Sdir,
                                                                                                                                                        "staging directory"
                                                                                                                                                    ) of
                                                                                                                                                        AlOr_18 when AlOr_18 =/= nil, AlOr_18 =/= false -> AlOr_18;
                                                                                                                                                        _ ->
                                                                                                                                                            case xal_st_alias_expect_hit(
                                                                                                                                                                "stage-new",
                                                                                                                                                                xal_path_join(Sdir, "new.elf"),
                                                                                                                                                                Cdir,
                                                                                                                                                                Kfile,
                                                                                                                                                                Plan,
                                                                                                                                                                Sdir,
                                                                                                                                                                "staging directory"
                                                                                                                                                            ) of
                                                                                                                                                                AlOr_19 when AlOr_19 =/= nil, AlOr_19 =/= false -> AlOr_19;
                                                                                                                                                                _ ->
                                                                                                                                                                    case xal_st_alias_expect_ok("normal-new", xal_path_join(Td, "normal.elf"), Cdir, Kfile, Plan, Sdir) of
                                                                                                                                                                        AlOr_20 when AlOr_20 =/= nil, AlOr_20 =/= false -> AlOr_20;
                                                                                                                                                                        _ ->
                                                                                                                                                                            case xal_st_alias_expect_ok(
                                                                                                                                                                                "sibling-prefix",
                                                                                                                                                                                xal_path_join(Cdir2, "sibling.elf"),
                                                                                                                                                                                Cdir,
                                                                                                                                                                                Kfile,
                                                                                                                                                                                Plan,
                                                                                                                                                                                Sdir
                                                                                                                                                                            ) of
                                                                                                                                                                                AlOr_21 when AlOr_21 =/= nil, AlOr_21 =/= false -> AlOr_21;
                                                                                                                                                                                _ ->
                                                                                                                                                                                    case xal_st_alias_expect_ok(
                                                                                                                                                                                        "new-parent-dir",
                                                                                                                                                                                        xal_path_join(Td, "fresh_out/normal.elf"),
                                                                                                                                                                                        Cdir,
                                                                                                                                                                                        Kfile,
                                                                                                                                                                                        Plan,
                                                                                                                                                                                        Sdir
                                                                                                                                                                                    ) of
                                                                                                                                                                                        AlOr_22 when AlOr_22 =/= nil, AlOr_22 =/= false -> AlOr_22;
                                                                                                                                                                                        _ ->
                                                                                                                                                                                            case xal_binds(
                                                                                                                                                                                                ((a1(e1))(xal_output_input_alias(SymIn, [Comp, Man, Src])))((a2(e2))(xal_output_input_alias(SymDangIn, [xal_path_join(Td, "not_yet.aln")])), (a3(e3))(xal_output_input_alias(xal_path_join(SymDir, "u.aln"), [Comp, Man, Src])), (a4(e4))(xal_output_input_alias(xal_path_join(Td, "brand_new.elf"), [Comp, Man, Src]))),
                                                                                                                                                                                                case (al_truthy(e1) orelse (not (a1 =:= Src))) of
                                                                                                                                                                                                    true -> "cache-alias self-test: symlink to input was not caught";
                                                                                                                                                                                                    false -> case (al_truthy(e2) orelse (a2 =:= nil orelse a2 =:= [])) of
                                                                                                                                                                                                        true -> "cache-alias self-test: dangling symlink to non-existent input was not caught";
                                                                                                                                                                                                        false -> case (al_truthy(e3) orelse (not (a3 =:= Src))) of
                                                                                                                                                                                                            true -> "cache-alias self-test: symlinked-dir path to input was not caught";
                                                                                                                                                                                                            false -> case (al_truthy(e4) orelse al_truthy(a4)) of
                                                                                                                                                                                                                true -> "cache-alias self-test: non-existent non-aliasing output falsely flagged";
                                                                                                                                                                                                                false -> nil
                                                                                                                                                                                                            end
                                                                                                                                                                                                        end
                                                                                                                                                                                                    end
                                                                                                                                                                                                end
                                                                                                                                                                                            ) of
                                                                                                                                                                                                AlOr_23 when AlOr_23 =/= nil, AlOr_23 =/= false -> AlOr_23;
                                                                                                                                                                                                _ ->
                                                                                                                                                                                                    case begin
                                                                                                                                                                                                        LfPath = xal_path_join(Td, "line\nbreak.aln"),
                                                                                                                                                                                                        {values, Alias, Err} = xal_output_input_alias(LfPath, [Comp, LfPath, Src]),
                                                                                                                                                                                                        case (al_truthy(Err) orelse (not (Alias =:= LfPath))) of
                                                                                                                                                                                                            true -> "cache-alias self-test: input with a newline was not caught";
                                                                                                                                                                                                            false -> nil
                                                                                                                                                                                                        end
                                                                                                                                                                                                    end of
                                                                                                                                                                                                        AlOr_24 when AlOr_24 =/= nil, AlOr_24 =/= false -> AlOr_24;
                                                                                                                                                                                                        _ ->
                                                                                                                                                                                                            case begin
                                                                                                                                                                                                                FakeComp = al_vec([Comp, "ck", Comp, "0123456789abcdef0123456789abcdef", "x86_64-linux", Kfile, Sdir]),
                                                                                                                                                                                                                case al_truthy(xal_st_lacks_p(
                                                                                                                                                                                                                    xal_err_of(xal_build_manifest_private(Man, Plan, FakeComp, Cdir, al_cons(1, 65536))),
                                                                                                                                                                                                                    "plan file"
                                                                                                                                                                                                                )) of
                                                                                                                                                                                                                    true -> "cache-alias private: plan file not rejected";
                                                                                                                                                                                                                    false -> case al_truthy(xal_st_lacks_p(
                                                                                                                                                                                                                        xal_err_of(xal_build_manifest_private(Man, SymPlan, FakeComp, Cdir, al_cons(1, 65536))),
                                                                                                                                                                                                                        "plan file"
                                                                                                                                                                                                                    )) of
                                                                                                                                                                                                                        true -> "cache-alias private: dangling plan symlink not rejected";
                                                                                                                                                                                                                        false -> case al_truthy(xal_st_lacks_p(
                                                                                                                                                                                                                            xal_err_of(xal_build_manifest_private(Man, Kfile, FakeComp, Cdir, al_cons(1, 65536))),
                                                                                                                                                                                                                            "key file"
                                                                                                                                                                                                                        )) of
                                                                                                                                                                                                                            true -> "cache-alias private: key file not rejected";
                                                                                                                                                                                                                            false -> case al_truthy(xal_st_lacks_p(
                                                                                                                                                                                                                                xal_err_of(xal_build_manifest_private(Man, xal_path_join(Sdir, "new.elf"), FakeComp, Cdir, al_cons(1, 65536))),
                                                                                                                                                                                                                                "staging directory"
                                                                                                                                                                                                                            )) of
                                                                                                                                                                                                                                true -> "cache-alias private: staging path not rejected";
                                                                                                                                                                                                                                false -> nil
                                                                                                                                                                                                                            end
                                                                                                                                                                                                                        end
                                                                                                                                                                                                                    end
                                                                                                                                                                                                                end
                                                                                                                                                                                                            end of
                                                                                                                                                                                                                AlOr_25 when AlOr_25 =/= nil, AlOr_25 =/= false -> AlOr_25;
                                                                                                                                                                                                                _ ->
                                                                                                                                                                                                                    case xal_st_cli_alias_reject("cli-cdir", Exe, Kfile, Man, Comp, Cdir, Cdir, "XAO output aliases") of
                                                                                                                                                                                                                        AlOr_26 when AlOr_26 =/= nil, AlOr_26 =/= false -> AlOr_26;
                                                                                                                                                                                                                        _ ->
                                                                                                                                                                                                                            case xal_st_cli_alias_reject("cli-key", Exe, Kfile, Man, Comp, Cdir, Kfile, "cache key file") of
                                                                                                                                                                                                                                AlOr_27 when AlOr_27 =/= nil, AlOr_27 =/= false -> AlOr_27;
                                                                                                                                                                                                                                _ ->
                                                                                                                                                                                                                                    case xal_st_cli_alias_reject("cli-sym-key", Exe, Kfile, Man, Comp, Cdir, SymKey, "cache key file") of
                                                                                                                                                                                                                                        AlOr_28 when AlOr_28 =/= nil, AlOr_28 =/= false -> AlOr_28;
                                                                                                                                                                                                                                        _ ->
                                                                                                                                                                                                                                            case xal_st_cli_alias_reject("cli-plan", Exe, Kfile, Man, Comp, Cdir, Plan, "plan file") of
                                                                                                                                                                                                                                                AlOr_29 when AlOr_29 =/= nil, AlOr_29 =/= false -> AlOr_29;
                                                                                                                                                                                                                                                _ ->
                                                                                                                                                                                                                                                    case xal_st_cli_alias_reject("cli-sym-plan", Exe, Kfile, Man, Comp, Cdir, SymPlan, "plan file") of
                                                                                                                                                                                                                                                        AlOr_30 when AlOr_30 =/= nil, AlOr_30 =/= false -> AlOr_30;
                                                                                                                                                                                                                                                        _ ->
                                                                                                                                                                                                                                                            case xal_st_cli_alias_reject("cli-sym-new", Exe, Kfile, Man, Comp, Cdir, SymNew, "cache directory") of
                                                                                                                                                                                                                                                                AlOr_31 when AlOr_31 =/= nil, AlOr_31 =/= false -> AlOr_31;
                                                                                                                                                                                                                                                                _ ->
                                                                                                                                                                                                                                                                    case xal_st_cli_alias_reject(
                                                                                                                                                                                                                                                                        "cli-sub-in-cache",
                                                                                                                                                                                                                                                                        Exe,
                                                                                                                                                                                                                                                                        Kfile,
                                                                                                                                                                                                                                                                        Man,
                                                                                                                                                                                                                                                                        Comp,
                                                                                                                                                                                                                                                                        Cdir,
                                                                                                                                                                                                                                                                        xal_path_join(Cdir, "sub/evil"),
                                                                                                                                                                                                                                                                        "cache directory"
                                                                                                                                                                                                                                                                    ) of
                                                                                                                                                                                                                                                                        AlOr_32 when AlOr_32 =/= nil, AlOr_32 =/= false -> AlOr_32;
                                                                                                                                                                                                                                                                        _ ->
                                                                                                                                                                                                                                                                            case case al_truthy(sys_stat(xal_path_join(Cdir, "sub"))) of
                                                                                                                                                                                                                                                                                true -> "cache-alias CLI: staging created subdirectory inside cache-dir before rejecting --out-elf";
                                                                                                                                                                                                                                                                                false -> nil
                                                                                                                                                                                                                                                                            end of
                                                                                                                                                                                                                                                                                AlOr_33 when AlOr_33 =/= nil, AlOr_33 =/= false -> AlOr_33;
                                                                                                                                                                                                                                                                                _ ->
                                                                                                                                                                                                                                                                                    begin
                                                                                                                                                                                                                                                                                        Rd = sys_exec(
                                                                                                                                                                                                                                                                                            [
                                                                                                                                                                                                                                                                                                "/usr/bin/env",
                                                                                                                                                                                                                                                                                                "-u",
                                                                                                                                                                                                                                                                                                "ALIEN_XAO_KEY_FILE",
                                                                                                                                                                                                                                                                                                "-u",
                                                                                                                                                                                                                                                                                                "XDG_CONFIG_HOME",
                                                                                                                                                                                                                                                                                                ("HOME=" ++ Fhome),
                                                                                                                                                                                                                                                                                                Exe,
                                                                                                                                                                                                                                                                                                "--manifest",
                                                                                                                                                                                                                                                                                                Man,
                                                                                                                                                                                                                                                                                                "--out-elf",
                                                                                                                                                                                                                                                                                                Defkey,
                                                                                                                                                                                                                                                                                                "--compiler",
                                                                                                                                                                                                                                                                                                Comp,
                                                                                                                                                                                                                                                                                                "--cache-dir",
                                                                                                                                                                                                                                                                                                Cdir
                                                                                                                                                                                                                                                                                            ],
                                                                                                                                                                                                                                                                                            ""
                                                                                                                                                                                                                                                                                        ),
                                                                                                                                                                                                                                                                                        Comb = (al_car(al_cdr(Rd)) ++ al_nth(2, Rd)),
                                                                                                                                                                                                                                                                                        case (al_car(Rd) =:= 0) of
                                                                                                                                                                                                                                                                                            true -> "cache-alias CLI (default-key): accepted default key file as --out-elf";
                                                                                                                                                                                                                                                                                            false -> case (string_find(Comb, "cache key file", 0) < 0) of
                                                                                                                                                                                                                                                                                                true -> ("cache-alias CLI (default-key): expected 'cache key file', got: " ++ xal_tail_str(Comb, 200));
                                                                                                                                                                                                                                                                                                false -> case (not (read_file(Kfile) =:= "0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef")) of
                                                                                                                                                                                                                                                                                                    true -> "cache-alias CLI: key file content was modified";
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

%% Create n regular cache-entry fixtures `e<k>.bin` (mode 0600) in dir.
% !caps: (!fs !try)
% -spec xal_st_mk_entries(string(), integer(), integer()) -> any().
xal_st_mk_entries(Dir, K, N) ->
    case (K > N) of
        true -> true;
        false ->
            W = al_try(fun() -> bytes_write_file("x", xal_path_join(Dir, ("e" ++ al_str(K) ++ ".bin")), 384) end),
            case (al_at(W, 0) =:= ok) of
                true -> xal_st_mk_entries(Dir, al_wrap((K + 1)), N);
                false -> nil
            end
    end.

%% The single-pass cache-entry check (stat lines split once instead of popped one by one) must still vet every entry:
%% a private dir of 150 files passes, and one group-writable or hard-linked entry near the end fails it.
% !caps: (!fs !exec !try)
% -spec xal_st_cache_entry_checks(string()) -> any().
xal_st_cache_entry_checks(Td) ->
    Dir = xal_path_join(Td, "entries"),
    _Mk = sys_mkdir(Dir),
    _Ch = sys_exec(["/bin/chmod", "700", Dir], ""),
    Ok = xal_st_mk_entries(Dir, 1, 150),
    E149 = xal_path_join(Dir, "e149.bin"),
    case (not al_truthy(Ok)) of
        true -> "cache entry self-test: cannot create fixtures";
        false -> case al_null(xal_prepare_cache_dir(Dir)) of
            true -> "cache entry self-test: 150 private entries rejected";
            false -> _G = sys_exec(["/bin/chmod", "660", E149], ""),
            RGw = xal_prepare_cache_dir(Dir),
            _R = sys_exec(["/bin/chmod", "600", E149], ""),
            _L = sys_exec(["/bin/ln", "--", E149, xal_path_join(Dir, "zz-hard.bin")], ""),
            RHl = xal_prepare_cache_dir(Dir),
            case (not (RGw =:= nil orelse RGw =:= [])) of
                true -> "cache entry self-test: group-writable entry accepted";
                false -> case (not (RHl =:= nil orelse RHl =:= [])) of
                    true -> "cache entry self-test: hard-linked entry accepted";
                    false -> nil
                end
            end
        end
    end.

%% Verify an authenticated _plan_v2.bin saved under another cache directory (e.g. after moving a cache dir) misses cleanly
%% instead of raising an uncaught LispError, while keeping its foreign path untouched.
% !caps: (!io !fs !try)
% -spec xal_st_moved_plan_check(string()) -> any().
xal_st_moved_plan_check(Td) ->
    D1 = xal_path_join(Td, "plan_src"),
    D2 = xal_path_join(Td, "plan_dst"),
    Key = "0123456789abcdef0123456789abcdef0123456789abcdef",
    Mkey = xal_hash16("moved-plan-manifest"),
    Obj1 = xal_path_join(D1, ("u_" ++ xal_hash16("u") ++ ".xao2")),
    Pl2 = xal_path_join(D2, xal_plan_file_name()),
    sys_mkdir(D1),
    sys_mkdir(D2),
    xal_atomic_write_auth(Key, "stub", Obj1, 384, "obj"),
    xal_save_plan(Key, Pl2, Mkey, true, [Obj1]),
    R = al_try(fun() -> xal_try_load_plan(Key, Pl2, Mkey, D2) end),
    case (not (al_at(R, 0) =:= ok)) of
        true -> ("moved-plan self-test: raised error instead of cache miss: " ++ al_str(al_at(R, 1)));
        false -> case (not al_null(al_at(R, 1))) of
            true -> "moved-plan self-test: accepted plan referencing a foreign cache directory";
            false -> nil
        end
    end.

%% Return a fake compiler script that exits 0 after writing malformed XAO7, XIF1, macro-expansion, or prelude output to --out.
% -spec xal_st_bad_comp_script() -> string().
xal_st_bad_comp_script() ->
    ("#!/bin/sh\nout=; prev=\nfor a in \"$@\"; do [ \"$prev\" = --out ] && out=$a; prev=$a; done\n" ++ "case \" $* \" in\n" ++ "  *\" xa-xao-iface \"*) printf 'XIF1\\nZ bogus\\n' > \"$out\";;\n" ++ "  *\" xa-xao-expand-unit\"*) printf '(def main () (* 2' > \"$out\";;\n" ++ "  *\" xa-xao-macro-prelude-srcs \"*) printf '(defmacro m (x)' > \"$out\";;\n" ++ "  *) printf XAO7 > \"$out\" && head -c 88 /dev/zero >> \"$out\";;\n" ++ "esac\nexit 0\n").

%% Test that path p and its HMAC sidecar are both absent (nothing was signed into the cache).
% !caps: !fs-ro
% -spec xal_st_unsigned_p(string()) -> boolean().
xal_st_unsigned_p(P) ->
    (al_null(sys_stat(P)) andalso al_null(sys_stat(xal_mac_path(P)))).

%% A compiler that exits 0 but emits malformed XAO7, XIF1, macro-expansion, or prelude output must fail the job
%% without HMAC-signing it into the cache, where every later build would load it as a hit and fail.
% !caps: (!io !fs !exec !try)
% -spec xal_st_compiler_output_check(string()) -> any().
xal_st_compiler_output_check(Td) ->
    Comp = xal_path_join(Td, "bad_out_comp.sh"),
    Wc = al_try(fun() -> bytes_write_file(xal_st_bad_comp_script(), Comp, 448) end),
    Key = "st-key",
    Src = xal_path_join(Td, "bad_out_u.aln"),
    SrcTxt = "(def main () 0)\n",
    Ws = al_try(fun() -> bytes_write_file(SrcTxt, Src, 384) end),
    Obj = xal_path_join(Td, ("u_" ++ xal_hash16("bad-xao7") ++ ".xao2")),
    Rx = al_try(fun() -> xal_compile_one_xao_nt(
        [Comp, "--call", "xa-compile-xao-air-x64"],
        Obj,
        "bad (bad.aln)",
        Td,
        "u0",
        Key,
        "1"
    ) end),
    Xif = xal_path_join(Td, "xif_bad.xif"),
    Ri = al_try(fun() -> xal_exec_iface_job_nt(
        al_vec([iface, Comp, Src, nil, al_vec([Td, 0, xal_hash16(SrcTxt), Src]), Xif, 0, Key]),
        "2"
    ) end),
    Pre = xal_path_join(Td, "xmp_bad.xmp"),
    PreTxt = "(defmacro twice (x) (list (quote *) 2 x))\n",
    Wp = xal_atomic_write_auth(Key, PreTxt, Pre, 384, "xmp"),
    Ck = "st-comp-key",
    Xme = xal_path_join(Td, "xme_bad.xme"),
    Rm = al_try(fun() -> xal_exec_mexp_job_nt(
        al_vec([
            mexp,
            Comp,
            Src,
            Pre,
            al_vec([
                Td,
                0,
                xal_hash16(SrcTxt),
                xal_sha256_hex(SrcTxt),
                xal_sha256_multi_hex([Ck, "xmac2", PreTxt]),
                Ck
            ]),
            Xme,
            0,
            Key
        ]),
        "3"
    ) end),
    Rp = begin
        {values, Ptxt, Perr} = xal_extract_macro_prelude([SrcTxt], Comp, Td, "4"),
        al_vec([Ptxt, Perr])
    end,
    case (not ((al_at(Wc, 0) =:= ok) andalso (al_at(Ws, 0) =:= ok) andalso al_truthy(Wp))) of
        true -> "compiler-output self-test: cannot create fixtures";
        false -> case ((al_at(Rx, 0) =:= ok) andalso al_null(al_at(Rx, 1))) of
            true -> "compiler-output self-test: malformed compiler XAO7 was accepted into the cache";
            false -> case ((al_at(Rx, 0) =:= err) andalso (string_find(al_str(al_at(Rx, 1)), "Malformed XAO7", 0) < 0)) of
                true -> ("compiler-output self-test: unexpected XAO7 error: " ++ al_str(al_at(Rx, 1)));
                false -> case (not ((al_at(Ri, 0) =:= ok) andalso
                    is_list(al_at(Ri, 1)) andalso
                    (string_find(al_at(Ri, 1), "malformed interface", 0) >= 0))) of
                    true -> ("compiler-output self-test: malformed XIF1 interface was not rejected: " ++ al_str(al_at(Ri, 1)));
                    false -> case (not ((al_at(Rm, 0) =:= ok) andalso
                        is_list(al_at(Rm, 1)) andalso
                        (string_find(al_at(Rm, 1), "malformed macro expansion", 0) >= 0))) of
                        true -> ("compiler-output self-test: truncated macro expansion was not rejected: " ++ al_str(al_at(Rm, 1)));
                        false -> case (not (al_null(al_at(Rp, 0)) andalso
                            is_list(al_at(Rp, 1)) andalso
                            (string_find(al_at(Rp, 1), "malformed manifest macro prelude", 0) >= 0))) of
                            true -> "compiler-output self-test: truncated macro prelude was not rejected";
                            false -> case (not (al_truthy(xal_st_unsigned_p(Obj)) andalso
                                al_truthy(xal_st_unsigned_p(Xif)) andalso
                                al_truthy(xal_st_unsigned_p(Xme)))) of
                                true -> "compiler-output self-test: malformed compiler output left a signed cache artifact";
                                false -> nil
                            end
                        end
                    end
                end
            end
        end
    end.

%% Orchestrate all cache identity, directory reaping, refused-dir, and output-aliasing self-tests in a temp directory.
% !caps: (!io !fs !exec !actors !try)
xal_st_cache_checks() ->
    case xal_st_cache_checks_1() of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            begin
                {values, Td, TdErr} = xal_mktemp_dir("xa_xao_cachetest"),
                case al_truthy(TdErr) of
                    true -> TdErr;
                    false ->
                        E2 = case xal_st_cache_dir_checks(Td) of
                            AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                            _ ->
                                case xal_st_cache_entry_checks(Td) of
                                    AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                    _ ->
                                        case xal_st_moved_plan_check(Td) of
                                            AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                            _ ->
                                                case xal_st_compiler_output_check(Td) of
                                                    AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                                    _ ->
                                                        case xal_st_refused_dir_check(Td) of
                                                            AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                            _ ->
                                                                xal_st_cache_alias_checks(Td)
                                                        end
                                                end
                                        end
                                end
                        end,
                        xal_rm_temp_dir(Td),
                        E2
                end
            end
    end.

%% Self-test verifying AArch64 XAO1/XAO7 round-trips, arch flag bit 4, and rejection of malformed/duplicate ARCH and OOB defs.
xal_st_a64_xao6_and_parse() ->
    RtTxt = bytes_concat(
        [
            "XAO1 _runtime\nARCH aarch64\nINIT NONE\n",
            "TEXT_LEN 24\n",
            "TEXT_HEX 000000940000001401000090210000910000000000000000\n",
            "TEXT_DEF _start 0\n",
            "TEXT_REL_A64_CALL26 0 xa_init_program\n",
            "TEXT_REL_A64_JUMP26 4 obj2_fn\n",
            "TEXT_REL_A64_ADR21 8 rt_cval\n",
            "TEXT_REL_A64_ABS64 16 obj2_cval\n",
            "GDATA_LEN 0\nGDATA_HEX \n",
            "CDATA_LEN 8\nCDATA_HEX 7b00000000000000\n",
            "CDATA_DEF rt_cval 0\nEND\n"
        ]
    ),
    {values, O1, E1} = xal_parse_xao1(RtTxt),
    case al_truthy(E1) of
        true -> ("a64 XAO1 parse failed: " ++ E1);
        false ->
            Enc = xal_encode_xao2(O1),
            {values, O2, E2} = xal_decode_xao2(Enc),
            case al_truthy(E2) of
                true -> ("a64 XAO7 decode failed: " ++ E2);
                false -> case ((xal_read_u32_at(Enc, 4) band 16) =:= 0) of
                    true -> "a64 XAO7 flags bit 4 (16) not set";
                    false -> case (not ((al_len(O2) =:= 27) andalso al_truthy(al_at(O2, 22)))) of
                        true -> "a64 XAO7 decode did not set slot 22 = t";
                        false -> Ser = xal_serialize_xao1(O2),
                        case (string_find(Ser, "ARCH aarch64\n", 0) < 0) of
                            true -> "a64 XAO1 serializer missing ARCH aarch64";
                            false -> case ((string_find(Ser, "TEXT_REL_A64_CALL26 0 ", 0) < 0) orelse
                                (string_find(Ser, "TEXT_REL_A64_JUMP26 4 ", 0) < 0) orelse
                                (string_find(Ser, "TEXT_REL_A64_ADR21 8 ", 0) < 0) orelse
                                (string_find(Ser, "TEXT_REL_A64_ABS64 16 ", 0) < 0)) of
                                true -> "a64 XAO1 serializer missing TEXT_REL_A64_* lines";
                                false -> case al_null(xal_err_of(xal_parse_xao1("XAO1 o_bad_\nARCH sparc64\nTEXT_LEN 4\nTEXT_HEX 1f2003d5\nEND\n"))) of
                                    true -> "unknown ARCH was not rejected";
                                    false -> case al_null(xal_err_of(xal_parse_xao1("XAO1 o_bad_\nARCH aarch64\nTEXT_LEN 4\nTEXT_HEX 1f2003d5\nTEXT_REL_A64_CALL26 2 foo\nEND\n"))) of
                                        true -> "unaligned TEXT_REL_A64_CALL26 was not rejected";
                                        false -> case al_null(xal_err_of(xal_parse_xao1("XAO1 o_bad_\nARCH aarch64\nTEXT_LEN 3\nTEXT_HEX 010203\nEND\n"))) of
                                            true -> "non-4B-aligned AArch64 .text was not rejected";
                                            false -> case al_truthy(xal_st_lacks_p(
                                                xal_err_of(xal_parse_xao1("XAO1 o_dup_\nARCH aarch64\nARCH aarch64\nTEXT_LEN 4\nTEXT_HEX 1f2003d5\nEND\n")),
                                                "Duplicate ARCH directive in XAO1"
                                            )) of
                                                true -> "duplicate ARCH directive was not rejected";
                                                false -> case al_truthy(xal_st_lacks_p(
                                                    xal_err_of(xal_parse_xao1("XAO1 o_dup2_\nARCH aarch64\nARCH x86_64\nTEXT_LEN 4\nTEXT_HEX 1f2003d5\nEND\n")),
                                                    "Duplicate ARCH directive in XAO1"
                                                )) of
                                                    true -> "conflicting ARCH directive was not rejected";
                                                    false -> case al_null(xal_err_of(xal_parse_xao1("XAO1 o_bad_\nINIT NONE\nTEXT_LEN 4\nTEXT_HEX c3909090\nTEXT_DEF o_bad_fn 10000\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nEND\n"))) of
                                                        true -> "out-of-bounds private TEXT_DEF was not rejected";
                                                        false -> case al_null(xal_err_of(xal_parse_xao1("XAO1 o_bad_\nINIT NONE\nTEXT_LEN 1\nTEXT_HEX c3\nGDATA_LEN 0\nGDATA_HEX \nGDATA_DEF o_bad_g 4096\nCDATA_LEN 0\nCDATA_HEX \nEND\n"))) of
                                                            true -> "out-of-bounds private GDATA_DEF was not rejected";
                                                            false -> case al_null(xal_err_of(xal_parse_xao1("XAO1 o_bad_\nINIT NONE\nTEXT_LEN 1\nTEXT_HEX c3\nGDATA_LEN 0\nGDATA_HEX \nGDATA_DEF o_bad_g 0\nCDATA_LEN 0\nCDATA_HEX \nEND\n"))) of
                                                                true -> "zero-length section GDATA_DEF was not rejected";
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
                        end
                    end
                end
            end
    end.

%% Self-test linking synthetic AArch64 objects and asserting EM_AARCH64 headers, 64 KiB alignment, and exact CALL26/JUMP26/ADR21/ABS64 encodings.
% !caps: (!fs !exec !actors !try)
xal_st_a64_link_and_relocs() ->
    RtTxt = bytes_concat(
        [
            "XAO1 _runtime\nARCH aarch64\nINIT NONE\n",
            "TEXT_LEN 24\n",
            "TEXT_HEX 000000940000001401000090210000910000000000000000\n",
            "TEXT_DEF _start 0\n",
            "TEXT_REL_A64_CALL26 0 xa_init_program\n",
            "TEXT_REL_A64_JUMP26 4 obj2_fn\n",
            "TEXT_REL_A64_ADR21 8 rt_cval\n",
            "TEXT_REL_A64_ABS64 16 obj2_cval\n",
            "GDATA_LEN 0\nGDATA_HEX \n",
            "CDATA_LEN 8\nCDATA_HEX 7b00000000000000\n",
            "CDATA_DEF rt_cval 0\nEND\n"
        ]
    ),
    O2Txt = bytes_concat(
        [
            "XAO1 o_a64_\nARCH aarch64\nINIT init_a64\n",
            "TEXT_LEN 20\n",
            "TEXT_HEX c0035fd60200009042000091c0035fd61f2003d5\n",
            "TEXT_DEF init_a64 0\n",
            "TEXT_DEF obj2_fn 4\n",
            "TEXT_REL_A64_ADR21 4 o_a64_local_c\n",
            "GDATA_LEN 0\nGDATA_HEX \n",
            "CDATA_LEN 16\nCDATA_HEX 4d000000000000000000000000000000\n",
            "CDATA_DEF obj2_cval 0\n",
            "CDATA_DEF o_a64_local_c 8\n",
            "CDATA_REL64 8 obj2_fn\nEND\n"
        ]
    ),
    {values, P1, E1} = xal_parse_xao1(RtTxt),
    {values, P2, E2} = xal_parse_xao1(O2Txt),
    case (al_truthy(E1) orelse al_truthy(E2)) of
        true -> ("a64 link parse failed: " ++ case E1 of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> E2 end);
        false ->
            {values, Q1, D1} = xal_decode_xao2(xal_encode_xao2(P1)),
            {values, Q2, D2} = xal_decode_xao2(xal_encode_xao2(P2)),
            case (al_truthy(D1) orelse al_truthy(D2)) of
                true -> ("a64 link XAO7 failed: " ++ case D1 of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> D2 end);
                false ->
                    {values, Td, TdErr} = xal_mktemp_dir("xa_a64_linktest"),
                    case al_truthy(TdErr) of
                        true -> TdErr;
                        false ->
                            ElfPath = xal_path_join(Td, "a64_test.elf"),
                            {values, _Stats, Lerr} = xal_link_xao_objects([Q1, Q2], ElfPath, 65536, 2),
                            case al_truthy(Lerr) of
                                true ->
                                    xal_rm_temp_dir(Td),
                                    ("a64 link failed: " ++ Lerr);
                                false ->
                                    Elf = read_file(ElfPath),
                                    xal_rm_temp_dir(Td),
                                    Emach = ((xal_read_u32_at(Elf, 16) bsr 16) band 65535),
                                    P1Align = xal_read_u64_at(Elf, al_wrap((64 + 48))),
                                    P2Off = xal_read_u64_at(Elf, al_wrap((120 + 8))),
                                    P2Va = xal_read_u64_at(Elf, al_wrap((120 + 16))),
                                    P2Align = xal_read_u64_at(Elf, al_wrap((120 + 48))),
                                    WBl = xal_read_u32_at(Elf, 192),
                                    WB = xal_read_u32_at(Elf, 196),
                                    WAdrp = xal_read_u32_at(Elf, 200),
                                    WAdd = xal_read_u32_at(Elf, 204),
                                    VAbs64 = xal_read_u64_at(Elf, 208),
                                    WPad1 = xal_read_u32_at(Elf, 216),
                                    WLocAdrp = xal_read_u32_at(Elf, 228),
                                    WLocAdd = xal_read_u32_at(Elf, 232),
                                    WPad2 = xal_read_u32_at(Elf, 244),
                                    WInit0 = xal_read_u32_at(Elf, 256),
                                    WInit1 = xal_read_u32_at(Elf, 260),
                                    WInit2 = xal_read_u32_at(Elf, 264),
                                    WInit3 = xal_read_u32_at(Elf, 268),
                                    WInitBl = xal_read_u32_at(Elf, 272),
                                    WInit4 = xal_read_u32_at(Elf, 276),
                                    WInit5 = xal_read_u32_at(Elf, 280),
                                    WInit6 = xal_read_u32_at(Elf, 284),
                                    VCrel64 = xal_read_u64_at(Elf, 65552),
                                    case (not (Emach =:= 183)) of
                                        true -> ("a64 ELF64 e_machine expected 183, got " ++ al_str(Emach));
                                        false -> case (not ((P1Align =:= 65536) andalso
                                            (P2Align =:= 65536) andalso
                                            (P2Off =:= 65536) andalso
                                            (P2Va =:= 4259840))) of
                                            true -> "a64 ELF64 64KiB p_align/dataoff mismatch";
                                            false -> case (not ((WPad1 =:= 3573751839) andalso (WPad2 =:= 3573751839))) of
                                                true -> "a64 inter-object NOP padding mismatch";
                                                false -> case (not (WBl =:= 2483027984)) of
                                                    true -> ("a64 CALL26 mismatch: " ++ al_str(WBl));
                                                    false -> case (not (WB =:= 335544328)) of
                                                        true -> ("a64 JUMP26 mismatch: " ++ al_str(WB));
                                                        false -> case (not ((WAdrp =:= 2415919233) andalso (WAdd =:= 2432696353))) of
                                                            true -> "a64 external ADR21 mismatch";
                                                            false -> case (not (VAbs64 =:= 4259848)) of
                                                                true -> ("a64 ABS64 mismatch: " ++ al_str(VAbs64));
                                                                false -> case (not ((WLocAdrp =:= 2415919234) andalso (WLocAdd =:= 2432712770))) of
                                                                    true -> "a64 local ADR21 mismatch";
                                                                    false -> case (not ((WInit0 =:= 2847898621) andalso
                                                                        (WInit1 =:= 2432697341) andalso
                                                                        (WInit2 =:= 3506455551) andalso
                                                                        (WInit3 =:= 2835382271) andalso
                                                                        (WInitBl =:= 2550136820) andalso
                                                                        (WInit4 =:= 2432697279) andalso
                                                                        (WInit5 =:= 2831252477) andalso
                                                                        (WInit6 =:= 3596551104))) of
                                                                        true -> "a64 xa_init_program stub mismatch";
                                                                        false -> case (not (VCrel64 =:= 4194532)) of
                                                                            true -> "a64 CDATA_REL64 mismatch";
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
                                    end
                            end
                    end
            end
    end.

%% Self-test verifying mixed-arch link rejection, AArch64 x16 veneer deduplication/encoding, and x86-64/aarch64 cache isolation.
% !caps: (!fs !exec !actors !try)
xal_st_a64_veneer_and_guards() ->
    RtB = bytes_concat([bytes_u32(2483027968), bytes_u32(335544320), bytes_u32(2483027968), bytes_u32(3596551104)]),
    QRt = xal_build_obj_arch(
        "_runtime",
        nil,
        true,
        RtB,
        [al_cons("_start", 0)],
        [
            al_cons(0, "target_far"),
            al_cons((al_wrap((1 bsl 29)) bor 4), "target_far"),
            al_cons(8, "target_near")
        ],
        "",
        nil,
        "",
        nil,
        "",
        nil,
        nil,
        nil,
        true
    ),
    O2B = xal_repeat_chunk(bytes_u32(3596551104), 20, nil),
    QO2 = xal_build_obj_arch(
        "o_ven_",
        nil,
        nil,
        O2B,
        [al_cons("target_near", 0), al_cons("target_far", 64)],
        nil,
        "",
        nil,
        "",
        nil,
        "",
        nil,
        nil,
        nil,
        true
    ),
    QX64 = xal_build_obj(
        "_runtime",
        nil,
        true,
        xal_bytes_of([195]),
        [al_cons("_start", 0)],
        nil,
        "",
        nil,
        "",
        nil,
        "",
        nil,
        nil,
        nil
    ),
    {values, _Ms, Merr} = xal_link_xao_objects([QX64, QO2], "/dev/null", 0, 1),
    case (not (Merr =:= "Cannot link mixed x86-64 and aarch64 objects")) of
        true -> ("a64 mixed-arch guard mismatch: " ++ case Merr of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> "nil" end);
        false ->
            {values, Td, TdErr} = xal_mktemp_dir("xa_a64_veneer"),
            case al_truthy(TdErr) of
                true -> TdErr;
                false ->
                    ElfPath = xal_path_join(Td, "a64_ven.elf"),
                    {values, _St, Verr} = xal_link_xao_objects_with_thresh([QRt, QO2], ElfPath, 65536, 1, 64),
                    case al_truthy(Verr) of
                        true ->
                            xal_rm_temp_dir(Td),
                            ("a64 veneer link failed: " ++ Verr);
                        false ->
                            Elf = read_file(ElfPath),
                            xal_rm_temp_dir(Td),
                            Tva = 4194592,
                            WFarBl = xal_read_u32_at(Elf, 192),
                            WFarB = xal_read_u32_at(Elf, 196),
                            WNearBl = xal_read_u32_at(Elf, 200),
                            V0 = xal_read_u32_at(Elf, 208),
                            V1 = xal_read_u32_at(Elf, 212),
                            V2 = xal_read_u32_at(Elf, 216),
                            V3 = xal_read_u32_at(Elf, 220),
                            ExpV0 = (3531603984 bor al_wrap(((Tva band 65535) bsl 5))),
                            ExpV1 = (4070572048 bor al_wrap((((Tva bsr 16) band 65535) bsl 5))),
                            ExpV2 = (4072669200 bor al_wrap((((Tva bsr 32) band 65535) bsl 5))),
                            ExpV3 = 3592356352,
                            KX64 = xal_compiler_cache_key("x86_64-linux", "same"),
                            KA64 = xal_compiler_cache_key("aarch64-linux", "same"),
                            FakeFs = [al_vec([0, "a.aln", 1, 0, xal_hash16("x")])],
                            {values, CliA64, CliErr1} = xal_parse_cli(["--target", "arm64-linux"], xal_default_cli_opts()),
                            {values, CliA64b, CliErr1b} = xal_parse_cli(["--target", "aarch64"], xal_default_cli_opts()),
                            case (not (WFarBl =:= 2483027972)) of
                                true -> ("a64 veneer bl mismatch: " ++ al_str(WFarBl));
                                false -> case (not (WFarB =:= 335544323)) of
                                    true -> ("a64 veneer b mismatch: " ++ al_str(WFarB));
                                    false -> case (not (WNearBl =:= 2483027974)) of
                                        true -> ("a64 near direct bl mismatch: " ++ al_str(WNearBl));
                                        false -> case (not ((V0 =:= ExpV0) andalso (V1 =:= ExpV1) andalso (V2 =:= ExpV2) andalso (V3 =:= ExpV3))) of
                                            true -> "a64 x16 veneer instruction words mismatch";
                                            false -> case (not (xal_read_u64_at(Elf, al_wrap((64 + 32))) =:= 348)) of
                                                true -> "a64 veneer island codeend / deduplication mismatch";
                                                false -> case (KX64 =:= KA64) of
                                                    true -> "cache key collided between x86_64-linux and aarch64-linux";
                                                    false -> case (xal_plan_file_name_for("x86_64-linux") =:= xal_plan_file_name_for("aarch64-linux")) of
                                                        true -> "plan file name collided across targets";
                                                        false -> case (xal_sig_file_name_for("x86_64-linux") =:= xal_sig_file_name_for("aarch64-linux")) of
                                                            true -> "sig file name collided across targets";
                                                            false -> case (xal_manifest_key(KX64, FakeFs) =:= xal_manifest_key(KA64, FakeFs)) of
                                                                true -> "manifest key collided across targets";
                                                                false -> case (al_truthy(CliErr1) orelse (not (al_at(CliA64, 8) =:= "aarch64-linux"))) of
                                                                    true -> "alien-link --target arm64-linux normalization failed";
                                                                    false -> case (al_truthy(CliErr1b) orelse (not (al_at(CliA64b, 8) =:= "aarch64-linux"))) of
                                                                        true -> "alien-link --target aarch64 normalization failed";
                                                                        false -> case al_null(xal_err_of(xal_parse_cli(["--target", "riscv64-linux"], xal_default_cli_opts()))) of
                                                                            true -> "alien-link invalid --target was not rejected";
                                                                            false -> case al_null(xal_err_of(xal_parse_cli(["--backend", "elf"], xal_default_cli_opts()))) of
                                                                                true -> "alien-link --backend was not rejected";
                                                                                false -> case al_null(xal_err_of(xal_parse_cli(["--target", "x86_64-linux-air"], xal_default_cli_opts()))) of
                                                                                    true -> "alien-link --target x86_64-linux-air was not rejected";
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
                                            end
                                        end
                                    end
                                end
                            end
                    end
            end
    end.

%% Self-test verifying forward AArch64 veneer island placement and rejection of invalid ADR21 templates or rd=31.
% !caps: (!fs !exec !actors !try)
xal_st_a64_fwd_veneer_and_guards() ->
    Thresh = 128,
    F0B = bytes_concat([bytes_u32(2483027968), bytes_u32(3596551104), bytes_u32(3573751839), bytes_u32(3573751839)]),
    QF0 = xal_build_obj_arch(
        "_runtime",
        nil,
        true,
        F0B,
        [al_cons("_start", 0)],
        [al_cons(0, "target_in_obj2")],
        "",
        nil,
        "",
        nil,
        "",
        nil,
        nil,
        nil,
        true
    ),
    F1B = xal_repeat_chunk(bytes_u32(3596551104), 40, nil),
    QF1 = xal_build_obj_arch("o_mid_", nil, nil, F1B, nil, nil, "", nil, "", nil, "", nil, nil, nil, true),
    F2B = xal_repeat_chunk(bytes_u32(3596551104), 4, nil),
    QF2 = xal_build_obj_arch(
        "o_end_",
        nil,
        nil,
        F2B,
        [al_cons("target_in_obj2", 0)],
        nil,
        "",
        nil,
        "",
        nil,
        "",
        nil,
        nil,
        nil,
        true
    ),
    {values, Td, TdErr} = xal_mktemp_dir("xa_a64_fwdven"),
    case al_truthy(TdErr) of
        true -> TdErr;
        false ->
            ElfPath = xal_path_join(Td, "a64_fwd.elf"),
            {values, _St, Ferr} = xal_link_xao_objects_with_thresh([QF0, QF1, QF2], ElfPath, 65536, 1, Thresh),
            case al_truthy(Ferr) of
                true ->
                    xal_rm_temp_dir(Td),
                    ("a64 forward veneer link failed: " ++ Ferr);
                false ->
                    Elf = read_file(ElfPath),
                    xal_rm_temp_dir(Td),
                    Pc = 4194496,
                    VeneerVa = 4194512,
                    Obj1Va = 4194528,
                    Tva = 4194688,
                    InitEndVa = 4194748,
                    WBl = xal_read_u32_at(Elf, 192),
                    V0 = xal_read_u32_at(Elf, 208),
                    V1 = xal_read_u32_at(Elf, 212),
                    V2 = xal_read_u32_at(Elf, 216),
                    V3 = xal_read_u32_at(Elf, 220),
                    ExpV0 = (3531603984 bor al_wrap(((Tva band 65535) bsl 5))),
                    ExpV1 = (4070572048 bor al_wrap((((Tva bsr 16) band 65535) bsl 5))),
                    ExpV2 = (4072669200 bor al_wrap((((Tva bsr 32) band 65535) bsl 5))),
                    ExpV3 = 3592356352,
                    BadNopTxt = bytes_concat(
                        [
                            "XAO1 _runtime\nARCH aarch64\nINIT NONE\n",
                            "TEXT_LEN 8\nTEXT_HEX 1f2003d51f2003d5\n",
                            "TEXT_DEF _start 0\nTEXT_REL_A64_ADR21 0 rt_c\n",
                            "GDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 8\nCDATA_HEX 0100000000000000\n",
                            "CDATA_DEF rt_c 0\nEND\n"
                        ]
                    ),
                    BadXzrTxt = bytes_concat(
                        [
                            "XAO1 _runtime\nARCH aarch64\nINIT NONE\n",
                            "TEXT_LEN 8\nTEXT_HEX 1f000090ff030091\n",
                            "TEXT_DEF _start 0\nTEXT_REL_A64_ADR21 0 rt_c\n",
                            "GDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 8\nCDATA_HEX 0100000000000000\n",
                            "CDATA_DEF rt_c 0\nEND\n"
                        ]
                    ),
                    RtagBad = al_try(fun() -> xal_a64_rel_tag(4) end),
                    {values, Onop, _E1} = xal_parse_xao1(BadNopTxt),
                    {values, Oxzr, _E2} = xal_parse_xao1(BadXzrTxt),
                    case ((al_wrap((Tva - Pc)) < Thresh) orelse (al_wrap((InitEndVa - Pc)) =< Thresh)) of
                        true -> "a64 forward veneer test geometry invalid";
                        false -> case ((VeneerVa >= Obj1Va) orelse (al_wrap((VeneerVa - Pc)) >= Thresh)) of
                            true -> "a64 forward veneer placement invalid";
                            false -> case (not (WBl =:= 2483027972)) of
                                true -> ("a64 forward veneer bl mismatch: " ++ al_str(WBl));
                                false -> case (not ((V0 =:= ExpV0) andalso (V1 =:= ExpV1) andalso (V2 =:= ExpV2) andalso (V3 =:= ExpV3))) of
                                    true -> "a64 forward veneer x16 words mismatch";
                                    false -> case al_truthy(xal_st_lacks_p(
                                        xal_err_of(xal_link_xao_objects([Onop], "/dev/null", 65536, 1)),
                                        "invalid AArch64 ADR21 template or rd=31"
                                    )) of
                                        true -> "a64 ADR21 NOP;NOP template was not rejected";
                                        false -> case al_truthy(xal_st_lacks_p(
                                            xal_err_of(xal_link_xao_objects([Oxzr], "/dev/null", 65536, 1)),
                                            "invalid AArch64 ADR21 template or rd=31"
                                        )) of
                                            true -> "a64 ADR21 rd=31 (XZR/SP) was not rejected";
                                            false -> case (not ((xal_norm_target("arm64-linux") =:= "aarch64-linux") andalso
                                                (xal_norm_target("aarch64") =:= "aarch64-linux") andalso
                                                (xal_norm_target("arm64") =:= "aarch64-linux") andalso
                                                (xal_norm_target("x86-64-linux") =:= "x86_64-linux") andalso
                                                (xal_norm_target("aarch64-apple-darwin") =:= "aarch64-apple-darwin") andalso
                                                (xal_norm_target("arm64-darwin") =:= "aarch64-apple-darwin") andalso
                                                (xal_norm_target("macos-arm64") =:= "aarch64-apple-darwin") andalso
                                                (not (xal_compiler_cache_key("aarch64-apple-darwin", "same") =:= xal_compiler_cache_key("aarch64-linux", "same"))) andalso
                                                (not (xal_compiler_cache_key("aarch64-apple-darwin", "same") =:= xal_compiler_cache_key("x86_64-linux", "same"))) andalso
                                                al_null(xal_norm_target("riscv64-linux")))) of
                                                true -> "xal-norm-target failed";
                                                false -> case (not (al_at(RtagBad, 0) =:= err)) of
                                                    true -> "xal-a64-rel-tag accepted invalid kind 4";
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

%% Self-test verifying xa_init_* -> rt_freeze_const_globals -> xa_top_* startup ordering on x86-64 and AArch64.
xal_st_init_freeze_top_order() ->
    XRt = xal_build_obj(
        "_runtime",
        nil,
        true,
        xal_bytes_of([195, 195]),
        [al_cons("_start", 0), al_cons("rt_freeze_const_globals", 1)],
        nil,
        "",
        nil,
        "",
        nil,
        "",
        nil,
        nil,
        nil
    ),
    XU1 = xal_build_obj(
        "u1",
        "xa_init_u1",
        nil,
        xal_bytes_of([195]),
        [al_cons("xa_init_u1", 0)],
        nil,
        "",
        nil,
        "",
        nil,
        "",
        nil,
        nil,
        nil
    ),
    XU2 = xal_build_obj(
        "u2",
        "xa_init_u2",
        nil,
        xal_bytes_of([195, 195]),
        [al_cons("xa_init_u2", 0), al_cons("xa_top_u2", 1)],
        nil,
        "",
        nil,
        "",
        nil,
        "",
        nil,
        nil,
        nil
    ),
    XU3 = xal_build_obj(
        "u3",
        "xa_init_u3",
        nil,
        xal_bytes_of([195, 195]),
        [al_cons("xa_init_u3", 0), al_cons("xa_top_u3", 1)],
        nil,
        "",
        nil,
        "",
        nil,
        "",
        nil,
        nil,
        nil
    ),
    ARet = bytes_u32(3596551104),
    ARet2 = bytes_concat([ARet, ARet]),
    ARt = xal_build_obj_arch(
        "_runtime",
        nil,
        true,
        ARet2,
        [al_cons("_start", 0), al_cons("rt_freeze_const_globals", 4)],
        nil,
        "",
        nil,
        "",
        nil,
        "",
        nil,
        nil,
        nil,
        true
    ),
    AU1 = xal_build_obj_arch(
        "u1",
        "xa_init_u1",
        nil,
        ARet,
        [al_cons("xa_init_u1", 0)],
        nil,
        "",
        nil,
        "",
        nil,
        "",
        nil,
        nil,
        nil,
        true
    ),
    AU2 = xal_build_obj_arch(
        "u2",
        "xa_init_u2",
        nil,
        ARet2,
        [al_cons("xa_init_u2", 0), al_cons("xa_top_u2", 4)],
        nil,
        "",
        nil,
        "",
        nil,
        "",
        nil,
        nil,
        nil,
        true
    ),
    AU3 = xal_build_obj_arch(
        "u3",
        "xa_init_u3",
        nil,
        ARet2,
        [al_cons("xa_init_u3", 0), al_cons("xa_top_u3", 4)],
        nil,
        "",
        nil,
        "",
        nil,
        "",
        nil,
        nil,
        nil,
        true
    ),
    ExpFull = ["xa_init_u1", "xa_init_u2", "xa_init_u3", "rt_freeze_const_globals", "xa_top_u2", "xa_top_u3"],
    ExpNotop = ["xa_init_u1"],
    ExpNofreeze = ["xa_init_u2", "xa_top_u2"],
    Tx1 = xal_p1_layout_text(xal_idx_list([XRt, XU1, XU2, XU3], 0, nil), nil, 134217728),
    Tx2 = xal_p1_layout_text(xal_idx_list([XRt, XU1], 0, nil), nil, 134217728),
    Tx3 = xal_p1_layout_text(xal_idx_list([XU2], 0, nil), nil, 134217728),
    Ta1 = xal_p1_layout_text(xal_idx_list([ARt, AU1, AU2, AU3], 0, nil), true, 134217728),
    Ta2 = xal_p1_layout_text(xal_idx_list([ARt, AU1], 0, nil), true, 134217728),
    Ta3 = xal_p1_layout_text(xal_idx_list([AU2], 0, nil), true, 134217728),
    case (al_truthy(al_at(Tx1, 12)) orelse (not (al_at(Tx1, 1) =:= ExpFull))) of
        true -> "x64 init/freeze/top ordering mismatch";
        false -> case (al_truthy(al_at(Tx2, 12)) orelse (not (al_at(Tx2, 1) =:= ExpNotop))) of
            true -> "x64 no-top init list mismatch";
            false -> case (al_truthy(al_at(Tx3, 12)) orelse (not (al_at(Tx3, 1) =:= ExpNofreeze))) of
                true -> "x64 no-freeze init/top list mismatch";
                false -> case (al_truthy(al_at(Ta1, 12)) orelse (not (al_at(Ta1, 1) =:= ExpFull))) of
                    true -> "a64 init/freeze/top ordering mismatch";
                    false -> case (al_truthy(al_at(Ta2, 12)) orelse (not (al_at(Ta2, 1) =:= ExpNotop))) of
                        true -> "a64 no-top init list mismatch";
                        false -> case (al_truthy(al_at(Ta3, 12)) orelse (not (al_at(Ta3, 1) =:= ExpNofreeze))) of
                            true -> "a64 no-freeze init/top list mismatch";
                            false -> nil
                        end
                    end
                end
            end
        end
    end.

%% Verify a linked ELF64's xa_exports_table + BTBL + barrier layout at file offset exp-off for one architecture.
% -spec xal_st_check_btbl_elf(string(), integer(), integer(), integer(), integer(), string()) -> any().
xal_st_check_btbl_elf(Elf, ExpOff, Cva, RtVa, ObjBarVa, Tag) ->
    E0Cstr = xal_read_u64_at(Elf, ExpOff),
    E0Clo = xal_read_u64_at(Elf, al_wrap((ExpOff + 8))),
    E0Ar = xal_read_u64_at(Elf, al_wrap((ExpOff + 16))),
    T0Q0 = xal_read_u64_at(Elf, al_wrap((ExpOff + 24))),
    T0Q1 = xal_read_u64_at(Elf, al_wrap((ExpOff + 32))),
    T0Q2 = xal_read_u64_at(Elf, al_wrap((ExpOff + 40))),
    B0Q0 = xal_read_u64_at(Elf, al_wrap((ExpOff + 48))),
    B0Q1 = xal_read_u64_at(Elf, al_wrap((ExpOff + 56))),
    B0Q2 = xal_read_u64_at(Elf, al_wrap((ExpOff + 64))),
    B1Cstr = xal_read_u64_at(Elf, al_wrap((ExpOff + 72))),
    B1Clo = xal_read_u64_at(Elf, al_wrap((ExpOff + 80))),
    B2Cstr = xal_read_u64_at(Elf, al_wrap((ExpOff + 96))),
    B2Clo = xal_read_u64_at(Elf, al_wrap((ExpOff + 104))),
    B3Cstr = xal_read_u64_at(Elf, al_wrap((ExpOff + 120))),
    B3Clo = xal_read_u64_at(Elf, al_wrap((ExpOff + 128))),
    B4Q0 = xal_read_u64_at(Elf, al_wrap((ExpOff + 144))),
    B4Q1 = xal_read_u64_at(Elf, al_wrap((ExpOff + 152))),
    B4Q2 = xal_read_u64_at(Elf, al_wrap((ExpOff + 160))),
    EndQ0 = xal_read_u64_at(Elf, al_wrap((ExpOff + 168))),
    EndQ1 = xal_read_u64_at(Elf, al_wrap((ExpOff + 176))),
    EndQ2 = xal_read_u64_at(Elf, al_wrap((ExpOff + 184))),
    case (not ((E0Cstr =:= al_wrap((Cva + 72))) andalso (E0Clo =:= Cva) andalso (E0Ar =:= 1))) of
        true -> (Tag ++ ": public export entry mismatch");
        false -> case (not ((T0Q0 =:= 0) andalso (T0Q1 =:= 1112817986) andalso (T0Q2 =:= 0))) of
            true -> (Tag ++ ": BTBL sentinel terminator mismatch");
            false -> case (not ((B0Q0 =:= 1) andalso (B0Q1 =:= 0) andalso (B0Q2 =:= RtVa))) of
                true -> (Tag ++ ": runtime barrier entry mismatch");
                false -> case (not ((B1Cstr =:= al_wrap((Cva + 72))) andalso (B1Clo =:= Cva))) of
                    true -> (Tag ++ ": BTBL public entry mismatch");
                    false -> case (not ((B2Cstr =:= al_wrap((Cva + 80))) andalso (B2Clo =:= al_wrap((Cva + 24))))) of
                        true -> (Tag ++ ": BTBL private def- entry mismatch");
                        false -> case (not ((B3Cstr =:= al_wrap((Cva + 80))) andalso (B3Clo =:= al_wrap((Cva + 48))))) of
                            true -> (Tag ++ ": BTBL lifted-lambda entry mismatch");
                            false -> case (not ((B4Q0 =:= 1) andalso (B4Q1 =:= 0) andalso (B4Q2 =:= ObjBarVa))) of
                                true -> (Tag ++ ": object non-user barrier entry mismatch");
                                false -> case (not ((EndQ0 =:= 0) andalso (EndQ1 =:= 0) andalso (EndQ2 =:= 0))) of
                                    true -> (Tag ++ ": BTBL trailing zero terminator mismatch");
                                    false -> nil
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Verify M1/M2 short-closure (< 16B) guards across XAO1 parse, lazy xclo:* link, binary XAO7 EXPORT, and valid slow BTBL.
% !caps: (!fs !exec !actors !try)
% -spec xal_st_btbl_short_clo_guards(list()) -> any().
xal_st_btbl_short_clo_guards(Rx1) ->
    {values, _S1, Es1} = xal_parse_xao1("XAO1 o_l_\nINIT NONE\nTEXT_LEN 4\nTEXT_HEX c3c3c3c3\nTEXT_DEF xfn:f 0\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 8\nCDATA_HEX 6600000000000000\nCDATA_DEF xclo:f 0\nCDATA_DEF o_l_xen_1 0\nEXPORT f xclo:f o_l_xen_1 0\nEND\n"),
    {values, _S2, Es2} = xal_parse_xao1("XAO1 o_l_\nINIT NONE\nTEXT_LEN 4\nTEXT_HEX c3c3c3c3\nTEXT_DEF xfn:f 0\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 8\nCDATA_HEX 6600000000000000\nCDATA_DEF xclo:f 0\nCDATA_DEF o_l_xen_1 0\nBTBL xclo:f o_l_xen_1\nEND\n"),
    {values, _S3, Es3} = xal_parse_xao1("XAO1 o_g_\nINIT NONE\nTEXT_LEN 4\nTEXT_HEX c3c3c3c3\nTEXT_DEF xfn:g 0\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 8\nCDATA_HEX 6700000000000000\nCDATA_DEF glob_clo 0\nCDATA_DEF glob_str 0\nBTBL glob_clo glob_str\nEND\n"),
    {values, OaShort, EoaS} = xal_parse_xao1("XAO1 o_a_\nINIT NONE\nTEXT_LEN 4\nTEXT_HEX c3c3c3c3\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 8\nCDATA_HEX 0000000000000000\nCDATA_DEF xclo:short_f 0\nEND\n"),
    {values, ObShort, EobS} = xal_parse_xao1("XAO1 o_b_\nINIT NONE\nTEXT_LEN 4\nTEXT_HEX c3c3c3c3\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 8\nCDATA_HEX 6600000000000000\nCDATA_DEF o_b_xen_1 0\nBTBL xclo:short_f o_b_xen_1\nEND\n"),
    {values, OaOk, EoaOk} = xal_parse_xao1("XAO1 o_a_\nINIT NONE\nTEXT_LEN 4\nTEXT_HEX c3c3c3c3\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 24\nCDATA_HEX 000000000000000000000000000000000000000000000000\nCDATA_DEF xclo:ext_f 0\nEND\n"),
    {values, ObOk, EobOk} = xal_parse_xao1("XAO1 o_b_\nINIT NONE\nTEXT_LEN 4\nTEXT_HEX c3c3c3c3\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 8\nCDATA_HEX 6600000000000000\nCDATA_DEF o_b_xen_1 0\nBTBL xclo:ext_f o_b_xen_1\nEND\n"),
    case (Es1 =:= nil orelse Es1 =:= []) of
        true -> "short local EXPORT closure (< 16B) was not rejected at parse time";
        false -> case (Es2 =:= nil orelse Es2 =:= []) of
            true -> "short local BTBL xclo closure (< 16B) was not rejected at parse time";
            false -> case (Es3 =:= nil orelse Es3 =:= []) of
                true -> "short local BTBL global closure (< 16B) was not rejected at parse time";
                false -> case (al_truthy(EoaS) orelse al_truthy(EobS) orelse al_truthy(EoaOk) orelse al_truthy(EobOk)) of
                    true -> ("cross-object BTBL fixture parse failed: " ++ case EoaS of
    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
    _ ->
        case EobS of
            AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
            _ ->
                case EoaOk of AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3; _ -> EobOk end
        end
end);
                    false -> XshortRes = al_try(fun() -> xal_link_xao_objects([Rx1, OaShort, ObShort], "/dev/null", 65536, 1) end),
                    BadExpBin = bytes_concat([bytes_u32(1), "f", bytes_u32(16), bytes_u32(0), bytes_u32(0)]),
                    OkBtBin = bytes_concat([bytes_u32(0), bytes_u32(0)]),
                    ObBinBase = al_put(al_put(al_put(xal_build_obj_full(
    "o_x_",
    nil,
    nil,
    xal_bytes_of([195]),
    nil,
    nil,
    "",
    nil,
    "",
    nil,
    xal_zeros(24),
    nil,
    nil,
    nil,
    nil,
    nil,
    nil
), 14, BadExpBin), 23, OkBtBin), 24, 1),
                    BinExpRes = al_try(fun() -> xal_link_xao_objects([Rx1, ObBinBase], "/dev/null", 65536, 1) end),
                    case (not (al_at(XshortRes, 0) =:= err)) of
                        true -> "cross-object 8B lazy xclo:* BTBL target was not rejected at link time";
                        false -> case (not (al_at(BinExpRes, 0) =:= err)) of
                            true -> "binary XAO7 8B local EXPORT closure alongside BTBL was not rejected at link time";
                            false -> {values, Td, TdErr} = xal_mktemp_dir("xa_btbl_slow"),
                            case al_truthy(TdErr) of
                                true -> TdErr;
                                false ->
                                    ElfP = xal_path_join(Td, "slow_bt.elf"),
                                    {values, _St, SlErr} = xal_link_xao_objects([Rx1, OaOk, ObOk], ElfP, 65536, 1),
                                    xal_rm_temp_dir(Td),
                                    case al_truthy(SlErr) of
                                        true -> ("valid cross-object lazy xclo:* BTBL slow link failed: " ++ SlErr);
                                        false -> nil
                                    end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Self-test verifying XAO7 BTBL + USER_TEXT_END round-trips, stale XAO6 rejection, and x86-64/AArch64 ELF64 BTBL layouts.
% !caps: (!fs !exec !actors !try)
xal_st_btbl_and_xao7() ->
    CdataHex = xal_hex_encode(bytes_concat([xal_zeros(72), "pub", xal_zeros(5), "prv", xal_zeros(5)])),
    RtX64Txt = "XAO1 _runtime\nINIT NONE\nTEXT_LEN 1\nTEXT_HEX c3\nTEXT_DEF _start 0\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nUSER_TEXT_END 0\nEND\n",
    OX64Txt = bytes_concat(
        [
            "XAO1 o_bt_\nINIT init_bt\nTEXT_LEN 16\nTEXT_HEX c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3\n",
            "TEXT_DEF xfn:pub 0\nTEXT_DEF o_bt_xfn:prv 4\nTEXT_DEF o_bt_xlam_0 8\nTEXT_DEF init_bt 12\n",
            "GDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 88\nCDATA_HEX ",
            CdataHex,
            "\n",
            "CDATA_DEF xclo:pub 0\nCDATA_DEF o_bt_xclo:prv 24\nCDATA_DEF o_bt_xclo_lam_f2_0 48\n",
            "CDATA_DEF o_bt_xen_1 72\nCDATA_DEF o_bt_xen_2 80\n",
            "EXPORT pub xclo:pub o_bt_xen_1 1\n",
            "BTBL xclo:pub o_bt_xen_1\nBTBL o_bt_xclo:prv o_bt_xen_2\nBTBL o_bt_xclo_lam_f2_0 o_bt_xen_2\n",
            "USER_TEXT_END 12\nEND\n"
        ]
    ),
    RtA64Txt = "XAO1 _runtime\nARCH aarch64\nINIT NONE\nTEXT_LEN 4\nTEXT_HEX c0035fd6\nTEXT_DEF _start 0\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nUSER_TEXT_END 0\nEND\n",
    OA64Txt = bytes_concat(
        [
            "XAO1 o_bt_\nARCH aarch64\nINIT init_bt\nTEXT_LEN 16\nTEXT_HEX c0035fd6c0035fd6c0035fd6c0035fd6\n",
            "TEXT_DEF xfn:pub 0\nTEXT_DEF o_bt_xfn:prv 4\nTEXT_DEF o_bt_xfn_lam_0 8\nTEXT_DEF init_bt 12\n",
            "GDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 88\nCDATA_HEX ",
            CdataHex,
            "\n",
            "CDATA_DEF xclo:pub 0\nCDATA_DEF o_bt_xclo:prv 24\nCDATA_DEF o_bt_xclo_lam_f2_0 48\n",
            "CDATA_DEF o_bt_xen_1 72\nCDATA_DEF o_bt_xen_2 80\n",
            "EXPORT pub xclo:pub o_bt_xen_1 1\n",
            "BTBL xclo:pub o_bt_xen_1\nBTBL o_bt_xclo:prv o_bt_xen_2\nBTBL o_bt_xclo_lam_f2_0 o_bt_xen_2\n",
            "USER_TEXT_END 12\nEND\n"
        ]
    ),
    StaleXao6 = bytes_concat(["XAO6", xal_zeros(88)]),
    DecStale = al_try(fun() -> xal_decode_xao2(StaleXao6) end),
    TruncBt = bytes_concat(["XAO7", xal_zeros(80), bytes_u32(4), bytes_u32(4294967295), bytes_u32(0)]),
    DecTruncBt = al_try(fun() -> xal_decode_xao2(TruncBt) end),
    case (not (al_at(DecStale, 0) =:= err)) of
        true -> "stale XAO6 magic was not rejected by XAO7 decoder";
        false -> case (not (al_at(DecTruncBt, 0) =:= err)) of
            true -> "truncated XAO7 btbl section was not rejected by decoder";
            false -> case al_null(xal_err_of(xal_parse_xao1("XAO1 o_b_\nTEXT_LEN 4\nTEXT_HEX c3c3c3c3\nUSER_TEXT_END 1\nUSER_TEXT_END 2\nEND\n"))) of
                true -> "duplicate USER_TEXT_END was not rejected";
                false -> case al_null(xal_err_of(xal_parse_xao1("XAO1 o_b_\nTEXT_LEN 4\nTEXT_HEX c3c3c3c3\nUSER_TEXT_END 8\nEND\n"))) of
                    true -> "out-of-bounds USER_TEXT_END was not rejected";
                    false -> case al_null(xal_err_of(xal_parse_xao1("XAO1 o_b_\nARCH aarch64\nTEXT_LEN 4\nTEXT_HEX c0035fd6\nUSER_TEXT_END 2\nEND\n"))) of
                        true -> "unaligned AArch64 USER_TEXT_END was not rejected";
                        false -> case al_null(xal_err_of(xal_parse_xao1("XAO1 o_b_\nTEXT_LEN 1\nTEXT_HEX c3\nCDATA_LEN 8\nCDATA_HEX 0000000000000000\nBTBL @cdata+999 @cdata+0\nEND\n"))) of
                            true -> "out-of-bounds BTBL @cdata offset was not rejected";
                            false -> case al_truthy(xal_st_lacks_p(
                                xal_err_of(xal_parse_xao1("XAO1 o_b_\nTEXT_LEN 1\nTEXT_HEX c3\nCDATA_LEN 8\nCDATA_HEX 0000000000000000\nEXPORT f @cdata+4 @cdata+0 0\nEND\n")),
                                "EXPORT @cdata offset out of range"
                            )) of
                                true -> "out-of-bounds EXPORT @cdata offset was not rejected";
                                false -> xal_binds(
                                    ((rx1(er1))(xal_parse_xao1(RtX64Txt)))((ox1(eo1))(xal_parse_xao1(OX64Txt)), (ra1(era1))(xal_parse_xao1(RtA64Txt)), (oa1(eoa1))(xal_parse_xao1(OA64Txt))),
                                    case (al_truthy(er1) orelse al_truthy(eo1) orelse al_truthy(era1) orelse al_truthy(eoa1)) of
                                        true ->
                                            ("btbl XAO1 parse failed: " ++ case er1 of
                                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                        _ ->
                                            case eo1 of
                                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                                _ ->
                                                    case era1 of AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3; _ -> eoa1 end
                                            end
                                    end);
                                        false ->
                                            Gerr = xal_st_btbl_short_clo_guards(rx1),
                                            case al_truthy(Gerr) of
                                                true -> Gerr;
                                                false ->
                                                    Ex1 = xal_encode_xao2(ox1),
                                                    Ea1 = xal_encode_xao2(oa1),
                                                    {values, Dx1, Edx1} = xal_decode_xao2(Ex1),
                                                    {values, Da1, Eda1} = xal_decode_xao2(Ea1),
                                                    case (al_truthy(Edx1) orelse al_truthy(Eda1)) of
                                                        true -> ("btbl XAO7 decode failed: " ++ case Edx1 of AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4; _ -> Eda1 end);
                                                        false -> case ((not al_truthy(string_eq_at(Ex1, 0, "XAO7"))) orelse
                                                            (not al_truthy(string_eq_at(Ea1, 0, "XAO7")))) of
                                                            true -> "XAO7 magic missing from encoded object";
                                                            false -> case ((not (al_len(Dx1) =:= 27)) orelse
                                                                (not (al_at(Dx1, 24) =:= 12)) orelse
                                                                (al_len(al_at(Dx1, 23)) =:= 0)) of
                                                                true -> "x86-64 XAO7 BTBL/USER_TEXT_END decode mismatch";
                                                                false -> case ((not (al_len(Da1) =:= 27)) orelse
                                                                    (not (al_at(Da1, 24) =:= 12)) orelse
                                                                    (al_len(al_at(Da1, 23)) =:= 0)) of
                                                                    true -> "a64 XAO7 BTBL/USER_TEXT_END decode mismatch";
                                                                    false -> Sx1 = xal_serialize_xao1(Dx1),
                                                                    Sa1 = xal_serialize_xao1(Da1),
                                                                    case ((string_find(Sx1, "BTBL @cdata+24 @cdata+80\n", 0) < 0) orelse
                                                                        (string_find(Sx1, "USER_TEXT_END 12\n", 0) < 0) orelse
                                                                        (string_find(Sa1, "BTBL @cdata+48 @cdata+80\n", 0) < 0) orelse
                                                                        (string_find(Sa1, "USER_TEXT_END 12\n", 0) < 0)) of
                                                                        true -> "XAO1 serializer missing BTBL or USER_TEXT_END lines";
                                                                        false ->
                                                                            xal_binds(
                                                                                ((rx2('_er2'))(xal_parse_xao1(xal_serialize_xao1(rx1))))((ox2(eo2))(xal_parse_xao1(Sx1)), (ra2('_era2'))(xal_parse_xao1(xal_serialize_xao1(ra1))), (oa2(eoa2))(xal_parse_xao1(Sa1))),
                                                                                case (al_truthy(eo2) orelse al_truthy(eoa2)) of
                                                                                    true -> ("btbl XAO1 round-trip parse failed: " ++ case eo2 of AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5; _ -> eoa2 end);
                                                                                    false ->
                                                                                        {values, Td, TdErr} = xal_mktemp_dir("xa_btbl_test"),
                                                                                        case al_truthy(TdErr) of
                                                                                            true -> TdErr;
                                                                                            false ->
                                                                                                ElfX64 = xal_path_join(Td, "bt_x64.elf"),
                                                                                                ElfA64 = xal_path_join(Td, "bt_a64.elf"),
                                                                                                {values, _S1, L1} = xal_link_xao_objects([rx2, ox2], ElfX64, 65536, 1),
                                                                                                {values, _S2, L2} = xal_link_xao_objects([ra2, oa2], ElfA64, 65536, 1),
                                                                                                case (al_truthy(L1) orelse al_truthy(L2)) of
                                                                                                    true ->
                                                                                                        xal_rm_temp_dir(Td),
                                                                                                        ("btbl link failed: " ++ case L1 of AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6; _ -> L2 end);
                                                                                                    false ->
                                                                                                        Bx = read_file(ElfX64),
                                                                                                        Ba = read_file(ElfA64),
                                                                                                        xal_rm_temp_dir(Td),
                                                                                                        Cx = xal_st_check_btbl_elf(Bx, 4184, 4198400, 4194496, 4194572, "x86-64 btbl"),
                                                                                                        case al_truthy(Cx) of
                                                                                                            true -> Cx;
                                                                                                            false -> xal_st_check_btbl_elf(Ba, 65624, 4259840, 4194496, 4194540, "a64 btbl")
                                                                                                        end
                                                                                                end
                                                                                        end
                                                                                end
                                                                            )
                                                                    end
                                                                end
                                                            end
                                                        end
                                                    end
                                            end
                                    end
                                )
                            end
                        end
                    end
                end
            end
        end
    end.

%% A nonzero .text slice bias must not change branch PCs or local target bases on either architecture.
xal_st_reloc_slice_bias() ->
    Tb = xal_zeros(16),
    Base = 4194304,
    Bvas = al_vec([Base, 0, 0, 0]),
    Vas = bytes_u64(al_wrap((Base + 32))),
    Tr = bytes_concat([bytes_u32(0), bytes_u32(0), bytes_u32(8), bytes_u32(2147483648)]),
    X64 = xal_patch_job_text(Tb, Tr, 0, 16, 0, Bvas, Vas, nil, "bias"),
    A64Cfg = al_vec([nil, 134217728]),
    A64 = xal_patch_job_text(Tb, Tr, 0, 16, 0, Bvas, Vas, A64Cfg, "bias"),
    Xb = xal_patch_job_text(al_sub(Tb, 8, 16), al_sub(Tr, 8, 16), 0, 8, 8, Bvas, Vas, nil, "bias"),
    Ab = xal_patch_job_text(al_sub(Tb, 8, 16), al_sub(Tr, 8, 16), 0, 8, 8, Bvas, Vas, A64Cfg, "bias"),
    Xo = xal_patch_job_text(al_sub(Tb, 8, 16), al_sub(Tr, 0, 8), 0, 8, 8, Bvas, Vas, nil, "bias"),
    Ao = xal_patch_job_text(al_sub(Tb, 8, 16), al_sub(Tr, 0, 8), 0, 8, 8, Bvas, Vas, A64Cfg, "bias"),
    case (al_truthy(al_at(X64, 1)) orelse
        al_truthy(al_at(A64, 1)) orelse
        al_truthy(al_at(Xb, 1)) orelse
        al_truthy(al_at(Ab, 1))) of
        true -> "Relocation slice patch failed";
        false -> case (not (al_at(Xb, 0) =:= al_sub(al_at(X64, 0), 8, 16))) of
            true -> "x86-64 relocation slice changed PC displacement";
            false -> case (not (al_at(Ab, 0) =:= al_sub(al_at(A64, 0), 8, 16))) of
                true -> "AArch64 relocation slice changed PC displacement";
                false -> case (not (al_truthy(al_at(Xo, 1)) andalso al_truthy(al_at(Ao, 1)))) of
                    true -> "Relocation before the slice was not rejected";
                    false -> nil
                end
            end
        end
    end.

%% Check local BTBL boundary offsets and both orders of mixed local/external fields.
xal_st_btbl_framing() ->
    Clo = bytes_u32(0),
    Name = bytes_u32(15),
    Ext = (bytes_u32(4294967295) ++ bytes_u32(1) ++ "n"),
    Local = (Clo ++ Name),
    ExtFirst = (Ext ++ Name ++ Local),
    ExtLast = (Local ++ Clo ++ Ext),
    case (not al_truthy(xal_validate_btbl_bin(Local, 0, 8, 16))) of
        true -> "Local BTBL boundary offsets were rejected";
        false -> case (al_truthy(xal_validate_btbl_bin(Local, 0, 8, 15)) orelse
            al_truthy(xal_validate_btbl_bin((Clo ++ bytes_u32(16)), 0, 8, 16)) orelse
            al_truthy(xal_validate_btbl_bin(Local, 0, 7, 16))) of
            true -> "Invalid local BTBL framing or offset was accepted";
            false -> case (not (al_truthy(xal_validate_btbl_bin(ExtFirst, 0, al_len(ExtFirst), 16)) andalso
                al_truthy(xal_validate_btbl_bin(ExtLast, 0, al_len(ExtLast), 16)))) of
                true -> "Mixed local/external BTBL framing was rejected";
                false -> case al_truthy(xal_validate_btbl_bin(ExtLast, 0, al_wrap((al_len(ExtLast) - 1)), 16)) of
                    true -> "Truncated external BTBL field was accepted";
                    false -> nil
                end
            end
        end
    end.

%% Build a synthetic Mach-O 64-bit object with `n` external symbols in reverse name order plus one trailing duplicate.
% local
% -spec xal_st_make_macho_syms(integer(), integer(), integer(), xal_strlist(), xal_strlist()) -> list().
xal_st_make_macho_syms(K, N, StOff, NlistAcc, StrAcc) ->
    case (K >= N) of
        true ->
            Dup = bytes_concat([bytes_u32(1), bytes_byte(15), bytes_byte(1), xal_bytes_of([0, 0]), xal_zeros(8)]),
            Nlists = bytes_concat(lists:reverse(al_cons(Dup, NlistAcc))),
            Strtab = bytes_concat(al_cons(bytes_byte(0), lists:reverse(StrAcc))),
            al_vec([Nlists, Strtab]);
        false ->
            Nm = ("_s" ++ al_str(al_wrap((N - K)))),
            Rec = bytes_concat([bytes_u32(StOff), bytes_byte(15), bytes_byte(1), xal_bytes_of([0, 0]), xal_zeros(8)]),
            xal_st_make_macho_syms(
                al_wrap((K + 1)),
                N,
                al_wrap((StOff + al_wrap((al_len(Nm) + 1)))),
                al_cons(Rec, NlistAcc),
                al_cons((Nm ++ bytes_byte(0)), StrAcc)
            )
    end.

%% Verify XAO7 decode rejects hostile exports/relocs, Mach-O symtab sorts O(N log N) within strsize, and COFF rejects offset < 4.
% !caps: !try
% -spec xal_st_xao7_hostile_decode() -> any().
xal_st_xao7_hostile_decode() ->
    Base = xal_build_obj_full(
        "o_h_",
        nil,
        nil,
        xal_bytes_of([195, 195, 195, 195]),
        nil,
        nil,
        "",
        nil,
        "",
        nil,
        xal_zeros(16),
        nil,
        nil,
        nil,
        nil,
        nil,
        nil
    ),
    BadExpTrunc = xal_encode_xao2(al_put(Base, 14, "abc")),
    BadExpClo = xal_encode_xao2(al_put(Base, 14, bytes_concat([bytes_u32(1), "f", bytes_u32(8), bytes_u32(0), bytes_u32(0)]))),
    BadExpCstr = xal_encode_xao2(al_put(Base, 14, bytes_concat([bytes_u32(1), "f", bytes_u32(0), bytes_u32(12), bytes_u32(0)]))),
    BadRelLoc = xal_encode_xao2(al_put(Base, 11, (bytes_u32(0) ++ bytes_u32(2684354559)))),
    BadRelExt = xal_encode_xao2(al_put(Base, 11, (bytes_u32(0) ++ bytes_u32(9)))),
    BadCrelOff = xal_encode_xao2(al_put(Base, 12, (bytes_u32(12) ++ bytes_u32(2147483648)))),
    Ms = xal_st_make_macho_syms(0, 512, 1, nil, nil),
    Nlists = al_at(Ms, 0),
    Strtab = al_at(Ms, 1),
    Symoff = 56,
    Stroff = al_wrap((Symoff + al_len(Nlists))),
    Lc = bytes_concat(
        [
            bytes_u32(2),
            bytes_u32(24),
            bytes_u32(Symoff),
            bytes_u32(513),
            bytes_u32(Stroff),
            bytes_u32(al_len(Strtab))
        ]
    ),
    Mh = bytes_concat(
        [
            bytes_u32(4277009103),
            bytes_u32(16777228),
            bytes_u32(0),
            bytes_u32(1),
            bytes_u32(1),
            bytes_u32(24),
            bytes_u32(0),
            bytes_u32(0)
        ]
    ),
    Mobj = bytes_concat([Mh, Lc, Nlists, Strtab, "TRAILING_GARBAGE"]),
    Msyms = xal_macho_ext_syms(Mobj),
    Cstr = (bytes_u32(16) ++ "_ok_long_sym"),
    CsymBad = bytes_concat([bytes_u32(0), bytes_u32(2), bytes_u32(0), xal_bytes_of([1, 0, 0, 0, 2, 0])]),
    CsymOk = bytes_concat([bytes_u32(0), bytes_u32(4), bytes_u32(0), xal_bytes_of([1, 0, 0, 0, 2, 0])]),
    Cobj = bytes_concat(
        [
            xal_bytes_of([100, 134, 1, 0]),
            xal_zeros(4),
            bytes_u32(20),
            bytes_u32(2),
            xal_zeros(4),
            CsymBad,
            CsymOk,
            Cstr,
            "JUNK"
        ]
    ),
    Csyms = xal_coff_ext_syms_loop(Cobj, 20, 2, 56, 72, 0, nil),
    BadXao7Oob = bytes_concat(
        [
            "XAO7",
            xal_zeros(4),
            bytes_u32(1),
            xal_zeros(44),
            bytes_u32(16),
            xal_zeros(28),
            bytes_u32(4294967295)
        ]
    ),
    BadXao8Oob = bytes_concat(
        [
            "XAO8",
            xal_zeros(4),
            bytes_u32(1),
            xal_zeros(44),
            bytes_u32(16),
            xal_zeros(36),
            bytes_u32(4294967295)
        ]
    ),
    X7Err = begin
        {values, _O, E} = xal_decode_xao2_safe(BadXao7Oob),
        E
    end,
    X8Err = begin
        {values, _O_1, E_1} = xal_decode_xao2_safe(BadXao8Oob),
        E_1
    end,
    MbRec = bytes_concat([bytes_u32(1), bytes_byte(15), bytes_byte(1), xal_bytes_of([0, 0]), xal_zeros(8)]),
    MbNlists = xal_repeat_chunk(MbRec, 512, nil),
    MbStr = (bytes_byte(0) ++ xal_repeat_chunk("AAAAAAAA", 256, nil)),
    MbLc = bytes_concat(
        [
            bytes_u32(2),
            bytes_u32(24),
            bytes_u32(56),
            bytes_u32(512),
            bytes_u32(al_wrap((56 + al_len(MbNlists)))),
            bytes_u32(al_len(MbStr))
        ]
    ),
    MbSyms = xal_macho_ext_syms(bytes_concat([Mh, MbLc, MbNlists, MbStr])),
    CbRec = bytes_concat([bytes_u32(0), bytes_u32(4), bytes_u32(0), xal_bytes_of([1, 0, 0, 0, 2, 0])]),
    CbSymsBin = xal_repeat_chunk(CbRec, 512, nil),
    CbStr = (bytes_u32(2052) ++ xal_repeat_chunk("BBBBBBBB", 256, nil)),
    CbObj = bytes_concat(
        [
            xal_bytes_of([100, 134, 1, 0]),
            xal_zeros(4),
            bytes_u32(20),
            bytes_u32(512),
            xal_zeros(4),
            CbSymsBin,
            CbStr
        ]
    ),
    CbSyms = xal_coff_ext_syms_loop(CbObj, 20, 512, al_wrap((20 + al_len(CbSymsBin))), al_len(CbObj), 0, nil),
    MoNlists = xal_st_make_macho_overlap_nlists(1, 257, nil),
    MoLc = bytes_concat(
        [
            bytes_u32(2),
            bytes_u32(24),
            bytes_u32(56),
            bytes_u32(256),
            bytes_u32(al_wrap((56 + al_len(MoNlists)))),
            bytes_u32(al_len(MbStr))
        ]
    ),
    MoSyms = xal_macho_ext_syms(bytes_concat([Mh, MoLc, MoNlists, MbStr])),
    case al_null(begin
        {values, _O_2, E_2} = xal_decode_xao2_safe(BadExpTrunc),
        E_2
    end) of
        true -> "Hostile truncated XAO7 exports accepted";
        false -> case al_null(begin
            {values, _O_3, E_3} = xal_decode_xao2_safe(BadExpClo),
            E_3
        end) of
            true -> "Hostile OOB XAO7 export closure accepted";
            false -> case al_null(begin
                {values, _O_4, E_4} = xal_decode_xao2_safe(BadExpCstr),
                E_4
            end) of
                true -> "Hostile OOB XAO7 export cstring accepted";
                false -> case al_null(begin
                    {values, _O_5, E_5} = xal_decode_xao2_safe(BadRelLoc),
                    E_5
                end) of
                    true -> "Hostile OOB XAO7 local reloc target accepted";
                    false -> case al_null(begin
                        {values, _O_6, E_6} = xal_decode_xao2_safe(BadRelExt),
                        E_6
                    end) of
                        true -> "Hostile OOB XAO7 ext reloc index accepted";
                        false -> case al_null(begin
                            {values, _O_7, E_7} = xal_decode_xao2_safe(BadCrelOff),
                            E_7
                        end) of
                            true -> "Hostile OOB XAO7 crel patch site accepted";
                            false -> case (not (is_list(X7Err) andalso (string_find(X7Err, "payload length mismatch", 0) >= 0))) of
                                true -> ("Hostile XAO7 OOB rel_syms gave wrong error: " ++ al_str(X7Err));
                                false -> case (not (is_list(X8Err) andalso (string_find(X8Err, "payload length mismatch", 0) >= 0))) of
                                    true -> ("Hostile XAO8 OOB rel_syms gave wrong error: " ++ al_str(X8Err));
                                    false -> case (not ((xal_list_len(MbSyms) =:= 1) andalso (al_len(al_car(MbSyms)) =:= 2048))) of
                                        true -> "Mach-O duplicate strx symtab bomb did not deduplicate to 1 symbol";
                                        false -> case (not ((xal_list_len(CbSyms) =:= 1) andalso (al_len(al_car(CbSyms)) =:= 2048))) of
                                            true -> "COFF duplicate strtab-offset symtab bomb did not deduplicate to 1 symbol";
                                            false -> case (xal_list_len(MoSyms) > 48) of
                                                true -> "Mach-O overlapping-suffix symtab bomb exceeded O(N) byte cap";
                                                false -> case (not (xal_list_len(Msyms) =:= 512)) of
                                                    true -> "Mach-O ext sym sort/dedup count mismatch";
                                                    false -> case (not (al_car(Msyms) =:= "_s1")) of
                                                        true -> "Mach-O ext sym sort order mismatch";
                                                        false -> case (not (Csyms =:= ["_ok_long_sym"])) of
                                                            true -> "COFF ext-syms failed strtab boundary/header-offset check";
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
                    end
                end
            end
        end
    end.

%% Build Mach-O nlist_64 records with distinct strx offsets k..lim-1 for overlapping-suffix OOM-cap testing.
% local
% -spec xal_st_make_macho_overlap_nlists(integer(), integer(), xal_strlist()) -> string().
xal_st_make_macho_overlap_nlists(K, Lim, Acc) ->
    case (K >= Lim) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            Rec = bytes_concat([bytes_u32(K), bytes_byte(15), bytes_byte(1), xal_bytes_of([0, 0]), xal_zeros(8)]),
            xal_st_make_macho_overlap_nlists(al_wrap((K + 1)), Lim, al_cons(Rec, Acc))
    end.

%% Run all AArch64, init-freeze-top, and XAO7/BTBL linker self-test suites in sequence.
% !caps: (!fs !exec !actors !try)
xal_st_a64_tests() ->
    case xal_st_reloc_slice_bias() of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xal_st_btbl_framing() of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case xal_st_xao7_hostile_decode() of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case xal_st_init_freeze_top_order() of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    case xal_st_a64_xao6_and_parse() of
                                        AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                        _ ->
                                            case xal_st_a64_link_and_relocs() of
                                                AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                _ ->
                                                    case xal_st_a64_veneer_and_guards() of
                                                        AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                                                        _ ->
                                                            case xal_st_a64_fwd_veneer_and_guards() of
                                                                AlOr_8 when AlOr_8 =/= nil, AlOr_8 =/= false -> AlOr_8;
                                                                _ ->
                                                                    xal_st_btbl_and_xao7()
                                                            end
                                                    end
                                            end
                                    end
                            end
                    end
            end
    end.

%% Write fixture units and return a manifest in source order.
% !caps: (!io !fs)
% -spec xal_st_xif_write_units(string(), xal_strlist(), integer(), xal_strlist()) -> xal_strlist().
xal_st_xif_write_units(Td, Sources, I, Paths) ->
    case (Sources =:= nil orelse Sources =:= []) of
        true -> lists:reverse(Paths);
        false ->
            Path = xal_path_join(Td, ("unit-" ++ al_str(I) ++ ".aln")),
            _W = bytes_write_file(al_car(Sources), Path, 384),
            xal_st_xif_write_units(Td, al_cdr(Sources), al_wrap((I + 1)), al_cons((Path ++ "\n"), Paths))
    end.

%% Run one manifest through each target and check the value `main` prints or the specific build error. An
%% aarch64-linux binary runs under `qemu`; with `qemu` "" it is only built (the caller reports the run as [SKIP]).
% !caps: (!io !fs !exec !actors !try)
% -spec xal_st_xif_backends(string(), string(), string(), xal_strlist(), string(), boolean(), string()) -> any().
xal_st_xif_backends(Td, Comp, Man, Targets, Want, Bad, Qemu) ->
    case (Targets =:= nil orelse Targets =:= []) of
        true -> nil;
        false ->
            Target = al_car(Targets),
            A64 = (Target =:= "aarch64-linux"),
            Out = xal_path_join(Td, (Target ++ ".elf")),
            Cache = xal_path_join(Td, ("cache-" ++ Target)),
            {values, _Stats, Err} = xal_build_manifest_target(Man, Out, Comp, Cache, al_cons(0, 180224), Target),
            Problem = case al_truthy(Bad) of
                true -> case (al_truthy(Err) andalso (string_find(Err, Want, 0) >= 0)) of
                    true -> nil;
                    false -> ("expected " ++ Want ++ ", got " ++ case Err of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> "success" end)
                end;
                false -> case al_truthy(Err) of
                    true -> Err;
                    false -> case (al_truthy(A64) andalso (Qemu =:= "")) of
                        true -> nil;
                        false -> R = sys_exec(
                            case al_truthy(A64) of
                                true -> [Qemu, Out, "--call", "main"];
                                false -> [Out, "--call", "main"]
                            end,
                            ""
                        ),
                        case ((al_car(R) =:= 0) andalso (al_car(al_cdr(R)) =:= (Want ++ "\n"))) of
                            true -> nil;
                            false -> ("expected " ++ Want ++ ", got " ++ al_car(al_cdr(R)) ++ al_nth(2, R))
                        end
                    end
                end
            end,
            case al_truthy(Problem) of
                true -> (Target ++ ": " ++ Problem);
                false -> xal_st_xif_backends(Td, Comp, Man, al_cdr(Targets), Want, Bad, Qemu)
            end
    end.

%% Exercise the real XIF1/XAO7 stages in an isolated manifest and cache on `targets` (AArch64 runs under `qemu`).
% !caps: (!io !fs !exec !actors !try)
% -spec xal_st_xif_build_on(string(), string(), xal_strlist(), string(), boolean(), xal_strlist(), string()) -> any().
xal_st_xif_build_on(Comp, Label, Sources, Want, Bad, Targets, Qemu) ->
    {values, Td, TempErr} = xal_mktemp_dir("xa_xif_test"),
    case al_truthy(TempErr) of
        true -> TempErr;
        false ->
            Man = xal_path_join(Td, "test.manifest"),
            Paths = xal_st_xif_write_units(Td, Sources, 0, nil),
            _W = bytes_write_file(bytes_concat(Paths), Man, 384),
            Problem = xal_st_xif_backends(Td, Comp, Man, Targets, Want, Bad, Qemu),
            xal_rm_temp_dir(Td),
            case al_truthy(Problem) of
                true -> (Label ++ ": " ++ Problem);
                false -> nil
            end
    end.

%% Exercise the real XIF1/XAO7 stages in an isolated manifest and cache on x86-64 AIR.
% !caps: (!io !fs !exec !actors !try)
% -spec xal_st_xif_build(string(), string(), xal_strlist(), string(), boolean()) -> any().
xal_st_xif_build(Comp, Label, Sources, Want, Bad) ->
    xal_st_xif_build_on(Comp, Label, Sources, Want, Bad, ["x86_64-linux"], "").

%% First executable regular file `nm` in `dirs` (the system bin dirs `sys-exec` resolves bare names in), or "".
% !caps: (!fs-ro !try)
% -spec xal_st_which_in(string(), xal_strlist()) -> string().
xal_st_which_in(Nm, Dirs) ->
    case (Dirs =:= nil orelse Dirs =:= []) of
        true -> "";
        false ->
            P = (al_car(Dirs) ++ "/" ++ Nm),
            St = xal_stat_quiet(P),
            case (al_truthy(xal_reg_stat_p(St)) andalso (not ((al_nth(2, St) band 73) =:= 0))) of
                true -> P;
                false -> xal_st_which_in(Nm, al_cdr(Dirs))
            end
    end.

%% Probe `$HOME/.local/bin/<nm>` for an optional tool only when it and that directory are owned by the user and not
%% group- (unless the user's own group) or world-writable; "" otherwise.
% !caps: !exec
% -spec xal_st_which_local(string()) -> string().
xal_st_which_local(Nm) ->
    ShCmd = "chk() { [ -O \"$1\" ] || return 1; m=$(ls -ldL -- \"$1\" 2>/dev/null) || return 1; case \"$m\" in ????????w*) return 1;; ?????w*) set -- \"$1\" $m; g=$(id -gn 2>/dev/null) || return 1; [ \"$5\" = \"$g\" ] || return 1;; esac; return 0; }; case \"$1\" in ''|.|*/*|*..*) exit 1;; esac; nl='\n'; case \"$HOME\" in /*) case \"$HOME\" in */..|*/../*|*\"$nl\"*) ;; *) p=\"$HOME/.local/bin/$1\"; if [ -f \"$p\" ] && [ -x \"$p\" ] && chk \"$HOME/.local/bin\" && chk \"$p\"; then printf '%s' \"$p\"; exit 0; fi ;; esac ;; esac",
    Ex = sys_exec(["/bin/sh", "-c", ShCmd, "_", Nm], ""),
    case (al_car(Ex) =:= 0) of
        true -> al_car(al_cdr(Ex));
        false -> ""
    end.

%% Absolute path of optional tool `nm` in the system bin dirs, else a safe `$HOME/.local/bin` entry; "" when absent.
% !caps: (!fs-ro !exec !try)
% -spec xal_st_which(string()) -> string().
xal_st_which(Nm) ->
    P = xal_st_which_in(Nm, ["/usr/bin", "/bin", "/usr/local/bin"]),
    case (P =:= "") of
        true -> xal_st_which_local(Nm);
        false -> P
    end.

%% Locate qemu-aarch64 (else qemu-aarch64-static) to run the AArch64 XIF self-test binaries; "" when absent.
% !caps: (!fs-ro !exec !try)
% -spec xal_st_find_qemu() -> string().
xal_st_find_qemu() ->
    Q = xal_st_which("qemu-aarch64"),
    case (Q =:= "") of
        true -> xal_st_which("qemu-aarch64-static");
        false -> Q
    end.

%% Cover provisional fields, late Wave-2 activation, reserved twin defs/structs/ADTs/macros, and module flattening.
% !caps: (!io !fs !exec !actors !try)
% -spec xal_st_xif_resolution(string()) -> any().
xal_st_xif_resolution(Comp) ->
    case xal_st_xif_build(
        Comp,
        "cross-unit fields",
        [
            "(type (Id a) a) (struct (Box a) (val a)) (data (Opt a) None (Some (val a)))",
            "(struct Pt (x (Id f64))) (struct Hold (b (Box i64))) (data Wrap (W (x (Opt i64))) Empty)\n         (def mk () (list (pt-x (make-pt 1.5)) (box-val (hold-b (make-hold (make-box 42))))))\n         (def wrap () -> Wrap (W (Some 24)))",
            "(def main () (list (mk) (match (wrap) ((W (Some n)) n) (_ 0))))"
        ],
        "((1.5 42) 24)",
        nil
    ) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xal_st_xif_build(
                Comp,
                "undefined generic field",
                ["(struct Hold (b (Missing i64)))", "(def main () 42)"],
                "unknown parameterized type missing",
                true
            ) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case xal_st_xif_build(
                        Comp,
                        "wrong sibling type arity",
                        ["(struct (Box a) (val a))", "(struct Hold (b (Box i64 str))) (def main () 42)"],
                        "Type box expects 1 type argument, got 2",
                        true
                    ) of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case xal_st_xif_build(
                                Comp,
                                "caller-owned Wave-2 alias",
                                [
                                    "(def get-k ((m MyMap)) -> i64 (map-get-or m \"k\" 0))",
                                    "(type MyMap (map str i64)) (def dyn-list () -> any (list 42))\n         (def take-str ((s str)) -> i64 (string-length s))\n         (def main () -> i64\n           (let ((xs (dyn-list)) (n (get-k (map \"k\" 7))))\n             (+ n (if (and (pairp xs) (stringp (car xs))) (take-str (car xs)) 0))))"
                                ],
                                "7",
                                nil
                            ) of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    case xal_st_xif_build(
                                        Comp,
                                        "reserved parser twin",
                                        ["(def xa-std-parse-lisp-try (s) nil)", "(def main () 42)"],
                                        "Reserved internal name: xa-std-parse-lisp-try",
                                        true
                                    ) of
                                        AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                        _ ->
                                            case xal_st_xif_build(
                                                Comp,
                                                "reserved parser twin via data",
                                                [
                                                    "(data Fake (xa-std-parse-lisp-try (x any)))",
                                                    "(def main () !try (xa-std-parse-lisp-try \"(+ 1 2)\"))"
                                                ],
                                                "Reserved internal name: xa-std-parse-lisp-try",
                                                true
                                            ) of
                                                AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                _ ->
                                                    case xal_st_xif_build(
                                                        Comp,
                                                        "reserved pvec len via data",
                                                        ["(data Fake (xa-pvec-len (x any)))", "(def main () (xa-pvec-len (pvec-empty)))"],
                                                        "Reserved internal name: xa-pvec-len",
                                                        true
                                                    ) of
                                                        AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                                                        _ ->
                                                            case xal_st_xif_build(
                                                                Comp,
                                                                "reserved pvec pred via struct",
                                                                ["(struct xa-pvec-ok (v i64))", "(def main () (xa-pvec-ok-p (pvec-empty)))"],
                                                                "Reserved internal name: xa-pvec-ok-p",
                                                                true
                                                            ) of
                                                                AlOr_8 when AlOr_8 =/= nil, AlOr_8 =/= false -> AlOr_8;
                                                                _ ->
                                                                    case xal_st_xif_build(
                                                                        Comp,
                                                                        "reserved pvec acc via struct",
                                                                        ["(struct xa-pvec (len i64) (ref i64))", "(def main () (xa-pvec-len (pvec-empty)))"],
                                                                        "Reserved internal name: xa-pvec-len",
                                                                        true
                                                                    ) of
                                                                        AlOr_9 when AlOr_9 =/= nil, AlOr_9 =/= false -> AlOr_9;
                                                                        _ ->
                                                                            case xal_st_xif_build(
                                                                                Comp,
                                                                                "reserved parser acc via struct",
                                                                                ["(struct xa-std-parse-lisp (try i64))", "(def main () (xa-std-parse-lisp-try \"(+ 1 2)\"))"],
                                                                                "Reserved internal name: xa-std-parse-lisp-try",
                                                                                true
                                                                            ) of
                                                                                AlOr_10 when AlOr_10 =/= nil, AlOr_10 =/= false -> AlOr_10;
                                                                                _ ->
                                                                                    case xal_st_xif_build(
                                                                                        Comp,
                                                                                        "reserved pvec len via defmacro",
                                                                                        ["(defmacro xa-pvec-len (x) 999)", "(def main () (xa-pvec-len (pvec-empty)))"],
                                                                                        "reserved name",
                                                                                        true
                                                                                    ) of
                                                                                        AlOr_11 when AlOr_11 =/= nil, AlOr_11 =/= false -> AlOr_11;
                                                                                        _ ->
                                                                                            case xal_st_xif_build(
                                                                                                Comp,
                                                                                                "cross-unit macro with mixed-case head",
                                                                                                ["(DeFmAcRo inc1 (x) `(+ ,x 1))", "(def main () (inc1 41))"],
                                                                                                "42",
                                                                                                nil
                                                                                            ) of
                                                                                                AlOr_12 when AlOr_12 =/= nil, AlOr_12 =/= false -> AlOr_12;
                                                                                                _ ->
                                                                                                    case xal_st_xif_build(
                                                                                                        Comp,
                                                                                                        "cross-unit macro with escaped head",
                                                                                                        ["(|def\\macro| inc1 (x) `(+ ,x 1))", "(def main () (inc1 41))"],
                                                                                                        "42",
                                                                                                        nil
                                                                                                    ) of
                                                                                                        AlOr_13 when AlOr_13 =/= nil, AlOr_13 =/= false -> AlOr_13;
                                                                                                        _ ->
                                                                                                            case xal_st_xif_build(
                                                                                                                Comp,
                                                                                                                "module field and macro prelude",
                                                                                                                [
                                                                                                                    "(type Real f64)",
                                                                                                                    "(module gm (export Wrap make-wrap wrap-x) (struct Wrap (x Real)))",
                                                                                                                    "(defmacro real-value () 3.5) (def main () (gm/wrap-x (gm/make-wrap (real-value))))"
                                                                                                                ],
                                                                                                                "3.5",
                                                                                                                nil
                                                                                                            ) of
                                                                                                                AlOr_14 when AlOr_14 =/= nil, AlOr_14 =/= false -> AlOr_14;
                                                                                                                _ ->
                                                                                                                    case xal_st_xif_build(
                                                                                                                        Comp,
                                                                                                                        "module field with outer type and sibling import",
                                                                                                                        [
                                                                                                                            "(type Real f64)",
                                                                                                                            "(module a (export wrap-real) (def wrap-real () 99))\n         (module b (export Wrap make-wrap wrap-x call-a) (import a) (struct Wrap (x Real)) (def call-a () (wrap-real)))",
                                                                                                                            "(def main () (list (b/wrap-x (b/make-wrap 2.5)) (b/call-a)))"
                                                                                                                        ],
                                                                                                                        "(2.5 99)",
                                                                                                                        nil
                                                                                                                    ) of
                                                                                                                        AlOr_15 when AlOr_15 =/= nil, AlOr_15 =/= false -> AlOr_15;
                                                                                                                        _ ->
                                                                                                                            case xal_st_xif_build(
                                                                                                                                Comp,
                                                                                                                                "genuine 2-field module import collision still rejected",
                                                                                                                                [
                                                                                                                                    "(module a (export wrap-real) (def wrap-real () 99))\n         (module b (export Wrap make-wrap wrap-x call-a) (import a) (struct Wrap (x real)) (def call-a () (wrap-real)))",
                                                                                                                                    "(def main () (list (b/wrap-x (b/make-wrap 2.5 1)) (b/call-a)))"
                                                                                                                                ],
                                                                                                                                "conflicts with local definition in b",
                                                                                                                                true
                                                                                                                            ) of
                                                                                                                                AlOr_16 when AlOr_16 =/= nil, AlOr_16 =/= false -> AlOr_16;
                                                                                                                                _ ->
                                                                                                                                    case xal_st_xif_build(
                                                                                                                                        Comp,
                                                                                                                                        "cross-unit effect-poly direct effectful fn arg",
                                                                                                                                        [
                                                                                                                                            "(module mh (export apply1) (def (apply1 !e) ((f (fn (i64) i64 !e)) (x i64)) -> i64 !e (funcall f x)))",
                                                                                                                                            "(module mio (export bump-io) (def bump-io ((x i64)) -> i64 !io (if nil (print x) nil) (+ x 1)))",
                                                                                                                                            "(def main () -> i64 !io (mh/apply1 mio/bump-io 41))"
                                                                                                                                        ],
                                                                                                                                        "42",
                                                                                                                                        nil
                                                                                                                                    ) of
                                                                                                                                        AlOr_17 when AlOr_17 =/= nil, AlOr_17 =/= false -> AlOr_17;
                                                                                                                                        _ ->
                                                                                                                                            case xal_st_xif_build(
                                                                                                                                                Comp,
                                                                                                                                                "cross-unit effect-poly missing caller cap rejected",
                                                                                                                                                [
                                                                                                                                                    "(module mh (export apply1) (def (apply1 !e) ((f (fn (i64) i64 !e)) (x i64)) -> i64 !e (funcall f x)))",
                                                                                                                                                    "(module mio (export bump-io) (def bump-io ((x i64)) -> i64 !io (if nil (print x) nil) (+ x 1)))",
                                                                                                                                                    "(def main () -> i64 (mh/apply1 mio/bump-io 41))"
                                                                                                                                                ],
                                                                                                                                                "requires !io",
                                                                                                                                                true
                                                                                                                                            ) of
                                                                                                                                                AlOr_18 when AlOr_18 =/= nil, AlOr_18 =/= false -> AlOr_18;
                                                                                                                                                _ ->
                                                                                                                                                    case xal_st_xif_build(
                                                                                                                                                        Comp,
                                                                                                                                                        "untyped cross-unit multiple values",
                                                                                                                                                        [
                                                                                                                                                            "(def two () (values 1 2)) (def three (x) (if (> x 0) (values x (+ x 1) (+ x 2)) (values 0 0 0)))\n         (def spin-a (n) (if (= n 0) 'done (spin-b (- n 1))))",
                                                                                                                                                            "(def fwd () (two)) (def spin-b (n) (spin-a n))",
                                                                                                                                                            "(def main () (list (bind (x y) (two) (list x y)) (bind (x y) (fwd) (list x y)) (bind (a b c) (three 5) (list a b c))\n           (spin-a 1000000)))"
                                                                                                                                                        ],
                                                                                                                                                        "((1 2) (1 2) (5 6 7) done)",
                                                                                                                                                        nil
                                                                                                                                                    ) of
                                                                                                                                                        AlOr_19 when AlOr_19 =/= nil, AlOr_19 =/= false -> AlOr_19;
                                                                                                                                                        _ ->
                                                                                                                                                            case xal_st_xif_build(
                                                                                                                                                                Comp,
                                                                                                                                                                "cross-unit &rest packing (bare and typed, direct and apply)",
                                                                                                                                                                [
                                                                                                                                                                    "(def g (a &rest xs) (list a xs))\n         (def u1-sum ((a i64) &rest (xs (list i64))) -> i64 (+ a (len xs)))",
                                                                                                                                                                    "(def fwd (q) (g q 20 30))",
                                                                                                                                                                    "(def main () (list (g 10 20) (u1-sum 10 1 2 3) (fwd 10) (apply g 10 (list 1 2)) (g 10)))"
                                                                                                                                                                ],
                                                                                                                                                                "((10 (20)) 13 (10 (20 30)) (10 (1 2)) (10 nil))",
                                                                                                                                                                nil
                                                                                                                                                            ) of
                                                                                                                                                                AlOr_20 when AlOr_20 =/= nil, AlOr_20 =/= false -> AlOr_20;
                                                                                                                                                                _ ->
                                                                                                                                                                    case xal_st_xif_build(
                                                                                                                                                                        Comp,
                                                                                                                                                                        "private defmacro with cross-unit module import",
                                                                                                                                                                        [
                                                                                                                                                                            "(module m1 (export f) (def f () -> i64 42))",
                                                                                                                                                                            "(module m2 (export g) (import m1 :as m1) (defmacro id (x) x) (def g () -> i64 (id (m1/f))))",
                                                                                                                                                                            "(import m2 :as m2) (def main () -> i64 (m2/g))"
                                                                                                                                                                        ],
                                                                                                                                                                        "42",
                                                                                                                                                                        nil
                                                                                                                                                                    ) of
                                                                                                                                                                        AlOr_21 when AlOr_21 =/= nil, AlOr_21 =/= false -> AlOr_21;
                                                                                                                                                                        _ ->
                                                                                                                                                                            case xal_st_xif_build(
                                                                                                                                                                                Comp,
                                                                                                                                                                                "private defmacro with unqualified cross-unit import",
                                                                                                                                                                                [
                                                                                                                                                                                    "(module m1 (export f) (def f () -> i64 40))",
                                                                                                                                                                                    "(module m2 (export g) (import m1) (defmacro add2 (x) `(+ ,x 2)) (def g () -> i64 (add2 (f))))",
                                                                                                                                                                                    "(import m2 :as m2) (def main () -> i64 (m2/g))"
                                                                                                                                                                                ],
                                                                                                                                                                                "42",
                                                                                                                                                                                nil
                                                                                                                                                                            ) of
                                                                                                                                                                                AlOr_22 when AlOr_22 =/= nil, AlOr_22 =/= false -> AlOr_22;
                                                                                                                                                                                _ ->
                                                                                                                                                                                    case xal_st_xif_build(
                                                                                                                                                                                        Comp,
                                                                                                                                                                                        "private defmacro calling imported sibling pure helper",
                                                                                                                                                                                        [
                                                                                                                                                                                            "(module mh (export mk) (def- bump ((n i64)) -> i64 (+ n 2)) (def mk ((n i64)) -> i64 (bump n)))",
                                                                                                                                                                                            "(module m2 (export g) (import mh :as h) (def- w ((n i64)) -> i64 (h/mk n)) (defmacro gen () (w 40)) (def g () -> i64 (gen)))",
                                                                                                                                                                                            "(import m2 :as m2) (def main () -> i64 (m2/g))"
                                                                                                                                                                                        ],
                                                                                                                                                                                        "42",
                                                                                                                                                                                        nil
                                                                                                                                                                                    ) of
                                                                                                                                                                                        AlOr_23 when AlOr_23 =/= nil, AlOr_23 =/= false -> AlOr_23;
                                                                                                                                                                                        _ ->
                                                                                                                                                                                            xal_st_xif_build(
                                                                                                                                                                                                Comp,
                                                                                                                                                                                                "chained private-macro helper called by needed sibling private macro",
                                                                                                                                                                                                [
                                                                                                                                                                                                    "(module ma (export mk) (defmacro twice (x) `(* 2 ,x)) (def mk ((n i64)) -> i64 (twice n)))",
                                                                                                                                                                                                    "(module mb (export g em) (import ma :as a) (defmacro gen () (a/mk 21)) (defmacro em () 0) (def g () -> i64 (gen)))",
                                                                                                                                                                                                    "(import mb :as b) (def main () -> i64 (+ (b/em) (b/g)))"
                                                                                                                                                                                                ],
                                                                                                                                                                                                "42",
                                                                                                                                                                                                nil
                                                                                                                                                                                            )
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

%% Wave-T9C across real units: a unit declaring `(trait ...)` and `(impl ...)` publishes `__xa_trait_meta` and
%% `__xa_impl_meta` in its XIF1 interface, so a sibling that declares neither resolves trait-method calls and
%% constrained generics against it and links and runs; whole-program impl coherence rejects one `(trait, type)` or
%% one `(trait, constructor)` blanket impl provided by two units, while two types stay legal.
% !caps: (!io !fs !exec !actors !try)
% -spec xal_st_xif_t9c_cross_unit(string()) -> any().
xal_st_xif_t9c_cross_unit(Comp) ->
    TraitU = "(trait (Ord a) (cmp ((x a) (y a)) -> i64))\n",
    ImplI64 = "(impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 (- x y)))\n",
    BimplL = "(impl ((a Ord)) (Ord (list a)) (def cmp ((x (list a)) (y (list a))) -> i64 (- (len x) (len y))))\n",
    ImplStr = "(impl (Ord str) (def cmp ((x str) (y str)) -> i64 (- (len x) (len y))))\n",
    case xal_st_xif_build(
        Comp,
        "cross-unit trait call and constrained generic",
        [
            (TraitU ++ ImplI64),
            ("(def (mx (a Ord)) ((x a) (y a)) -> a (if (> (cmp x y) 0) x y))\n" ++ "(def main () -> (list i64) (list (cmp 9 2) (mx 3 8)))\n")
        ],
        "(7 8)",
        nil
    ) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xal_st_xif_build(
                Comp,
                "cross-unit effect-polymorphic constrained generic",
                [
                    (TraitU ++ ImplI64),
                    ("(def (mx (a Ord) !e) ((x a) (y a)) -> a !e (if (> (cmp x y) 0) x y))\n" ++ "(def main () -> i64 (mx 7 3))\n")
                ],
                "7",
                nil
            ) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case xal_st_xif_build(
                        Comp,
                        "one trait implemented for two types across units",
                        [TraitU, ImplI64, ImplStr, "(def main () -> (list i64) (list (cmp 9 2) (cmp \"abc\" \"d\")))\n"],
                        "(7 2)",
                        nil
                    ) of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case xal_st_xif_build(
                                Comp,
                                "duplicate cross-unit impl rejected",
                                [
                                    TraitU,
                                    "(impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 111))\n",
                                    "(impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 999))\n",
                                    "(def main () -> i64 (cmp 1 2))\n"
                                ],
                                "duplicate impl of trait",
                                true
                            ) of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    xal_st_xif_build(
                                        Comp,
                                        "duplicate cross-unit blanket impl rejected",
                                        [
                                            (TraitU ++ ImplI64 ++ BimplL ++ "(def h1 () -> i64 (cmp (list 1) (list 2)))\n"),
                                            (BimplL ++ "(def main () -> i64 (+ (h1) (cmp (list 3) (list 4))))\n")
                                        ],
                                        "duplicate impl of trait",
                                        true
                                    )
                            end
                    end
            end
    end.

%% Whole-program ADT tag bases across units on x86-64 AIR and aarch64-linux (run under `qemu`, built only when ""):
%% taa/tguh share hash slot 23117, tab/tgui slot 23118 and tac slot 23119, so later units' isolated bases are pinned to
%% the whole-program ones and sibling metas must carry the pinned bases when a pinned unit is refined or compiled.
% !caps: (!io !fs !exec !actors !try)
% -spec xal_st_xif_adt_bases(string(), string()) -> any().
xal_st_xif_adt_bases(Comp, Qemu) ->
    Tgts = ["x86_64-linux", "aarch64-linux"],
    case xal_st_xif_build_on(
        Comp,
        "whole-program ADT tag bases across colliding units",
        [
            "(data Taa (A1) (A2 (x i64)))",
            "(data Tguh (G1) (G2 (y i64))) (def mk-g2 (n) (G2 n)) (def tg (v) (match v ((G1) 'g1) ((G2 y) (list 'g2 y)) (_ 'other)))",
            "(def ta (v) (match v ((A1) 'a1) ((A2 x) (list 'a2 x)) (_ 'other))) (data Tab (B1) (B2 (z i64)))",
            "(def main () (list (A2 1) (mk-g2 2) (B2 3) (ta (mk-g2 4)) (tg (A2 5)) (tg (B2 6)) (taa-p (mk-g2 7)) (tab-p (B2 8))))"
        ],
        "(#(1480489 1) #(1480553 2) #(1480617 3) other other other nil t)",
        nil,
        Tgts,
        Qemu
    ) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xal_st_xif_build_on(
                Comp,
                "pinned ADT field naming a sibling isolated at its pinned base",
                [
                    "(data Taa (A1) (A2 (x i64)))",
                    "(data Tguh (G1) (G2 (b Tab))) (def tg (v) (match v ((G1) 'g1) ((G2 b) (list 'g2 (tab-p b))) (_ 'other)))",
                    "(data Tab (B1) (B2 (z i64)))",
                    "(def main () (list (A2 1) (G2 (B2 2)) (B2 3) (tg (G2 (B1))) (tg (B2 4)) (taa-p (G1)) (tguh-p (B1)) (tab-p (G2 (B1)))\n             (match (G2 (B2 5)) ((G2 (B2 z)) z) (_ 0))))"
                ],
                "(#(1480489 1) #(1480553 #(1480617 2)) #(1480617 3) (g2 t) other nil nil nil 5)",
                nil,
                Tgts,
                Qemu
            ) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case xal_st_xif_build_on(
                        Comp,
                        "pinned ADT field naming a generic sibling",
                        [
                            "(data Taa (A1) (A2 (x i64)))",
                            "(data Tguh (G1) (G2 (b (Tab i64)))) (def tg ((v Tguh)) (match v ((G1) 'g1) ((G2 (B2 z)) (list 'g2 z)) ((G2 b) (list 'g2b (tab-p b)))))",
                            "(data (Tab a) (B1) (B2 (z a)))",
                            "(def main () (list (G2 (B2 2)) (B2 3) (tg (G2 (B2 4))) (tg (G2 (B1))) (tg (G1)) (tab-p (G1)) (tguh-p (B1)) (taa-p (G1))))"
                        ],
                        "(#(1480553 #(1480617 2)) #(1480617 3) (g2 4) (g2b t) g1 nil nil nil)",
                        nil,
                        Tgts,
                        Qemu
                    ) of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case xal_st_xif_build_on(
                                Comp,
                                "pinned ADT fields naming two siblings isolated at one base",
                                [
                                    "(data Taa (A1) (A2 (x i64)))",
                                    "(data Tguh (G1) (G2 (y i64)))",
                                    "(data Tab (B1 (a Taa) (g Tguh)) (B2)) (def tb (v) (match v ((B1 a g) (list (taa-p a) (tguh-p g) (tguh-p a))) ((B2) 'b2) (_ 'other)))",
                                    "(def main () (list (A2 1) (G2 2) (B1 (A1) (G2 3)) (tb (B1 (A2 4) (G1))) (tb (G2 5)) (tb (B2)) (taa-p (G1)) (tguh-p (A1))\n             (match (B1 (A2 6) (G2 7)) ((B1 (A2 x) (G2 y)) (list x y)) (_ 0))))"
                                ],
                                "(#(1480489 1) #(1480553 2) #(1480616 #(1480488) #(1480553 3)) (t t nil) other b2 nil nil (6 7))",
                                nil,
                                Tgts,
                                Qemu
                            ) of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    xal_st_xif_build_on(
                                        Comp,
                                        "mutual and chained colliding ADTs across units",
                                        [
                                            "(data Taa (A1) (A2 (i Tgui)))",
                                            "(data Tguh (G1) (G2 (b Tab))) (def tg (v) (match v ((G1) 'g1) ((G2 b) (list 'g2 (tab-p b))) (_ 'other)))",
                                            "(data Tab (B1) (B2 (g Tguh)) (B3 (c Tac)))\n           (def tb (v) (match v ((B1) 'b1) ((B2 g) (list 'b2 (tguh-p g))) ((B3 c) (list 'b3 (tac-p c))) (_ 'other)))",
                                            "(data Tac (C1 (a Taa)) (C2))",
                                            "(data Tgui (I1) (I2 (c Tac))) (def ti (v) (match v ((I1) 'i1) ((I2 c) (list 'i2 (tac-p c))) (_ 'other)))",
                                            "(def main () (list (A2 (I2 (C2))) (G2 (B2 (G1))) (B3 (C1 (A1))) (I1) (tg (B1)) (tg (G2 (B3 (C2)))) (tb (G2 (B1)))\n             (tb (B2 (G1))) (tb (B3 (C2))) (ti (C2)) (ti (I2 (C1 (A1)))) (taa-p (I1)) (tab-p (G1)) (tac-p (I1)) (tgui-p (B1))\n             (match (A2 (I2 (C1 (A2 (I1))))) ((A2 (I2 (C1 (A2 (I1))))) 'deep) (_ 'flat))))"
                                        ],
                                        "(#(1480489 #(1480745 #(1480681))) #(1480553 #(1480617 #(1480552))) #(1480618 #(1480680 #(1480488))) #(1480744) other (g2 t) other (b2 t) (b3 t) other (i2 t) nil nil nil nil deep)",
                                        nil,
                                        Tgts,
                                        Qemu
                                    )
                            end
                    end
            end
    end.

%% Reject -0 on unsigned CLI flags (--workers, --bss-size) and fail closed without blocking on FIFO/ELOOP/dir manifests and sources.
% local
% !caps: (!fs !exec !try)
% -spec xal_st_hostile_cli_io() -> string() | nil.
xal_st_hostile_cli_io() ->
    Ew0 = xal_err_of(xal_parse_cli(["--workers", "-0"], xal_default_cli_opts())),
    Eb0 = xal_err_of(xal_parse_cli(["--bss-size", "-0"], xal_default_cli_opts())),
    case ((Ew0 =:= nil orelse Ew0 =:= []) orelse (Eb0 =:= nil orelse Eb0 =:= [])) of
        true -> "CLI accepted -0 for --workers or --bss-size";
        false ->
            {values, Td, Terr} = xal_mktemp_dir("xa_hostile_io"),
            case al_truthy(Terr) of
                true -> Terr;
                false ->
                    Fifo = xal_path_join(Td, "p.fifo"),
                    Eloop = xal_path_join(Td, "loop"),
                    Subd = xal_path_join(Td, "subd"),
                    ManF = xal_path_join(Td, "fifo_entry.manifest"),
                    ManD = xal_path_join(Td, "dir_entry.manifest"),
                    _Mk = sys_exec(["mkfifo", Fifo], ""),
                    _Ln = sys_exec(["ln", "-s", Eloop, Eloop], ""),
                    _Md = sys_mkdir(Subd),
                    _Wf = bytes_write_file((Fifo ++ "\n"), ManF, 384),
                    _Wd = bytes_write_file((Subd ++ "\n"), ManD, 384),
                    RFifoIn = xal_read_input(Fifo),
                    RFifoReg = xal_read_regular(Fifo),
                    REloopIn = xal_read_input(Eloop),
                    EMf = xal_err_of(xal_read_manifest(Fifo)),
                    EMe = xal_err_of(xal_read_manifest(Eloop)),
                    EMd = xal_err_of(xal_read_manifest(Subd)),
                    EEf = xal_err_of(xal_read_manifest(ManF)),
                    EEd = xal_err_of(xal_read_manifest(ManD)),
                    xal_rm_temp_dir(Td),
                    case ((RFifoIn =:= nil orelse RFifoIn =:= []) andalso
                        (RFifoReg =:= nil orelse RFifoReg =:= []) andalso
                        (REloopIn =:= nil orelse REloopIn =:= []) andalso
                        al_truthy(EMf) andalso
                        al_truthy(EMe) andalso
                        al_truthy(EMd) andalso
                        al_truthy(EEf) andalso
                        al_truthy(EEd)) of
                        true -> nil;
                        false -> "FIFO/ELOOP/dir hostile manifest or source read unexpectedly succeeded"
                    end
            end
    end.

%% Reject malformed/wraparound XAO1 directives, invalid XAO7 headers, malformed XIF1 meta/sig/trigger lines, and non-converging refinement.
% !caps: (!io !fs !exec !actors !try)
xal_st_r16_malformed() ->
    E1 = xal_err_of(xal_parse_xao1("XAO1 o1_\nTEXT_LEN 4\nTEXT_HEX 90909090\nTEXT_REL32 -1 foo\nEND\n")),
    E2 = xal_err_of(xal_parse_xao1("XAO1 o1_\nTEXT_LEN 4\nTEXT_HEX 90909090\nTEXT_REL32 4294967296 foo\nEND\n")),
    E3 = xal_err_of(xal_parse_xao1("XAO1 o1_\nTEXT_LEN 4\nTEXT_HEX 90909090\nTEXT_REL32 -4294967296 foo\nEND\n")),
    E4 = xal_err_of(xal_parse_xao1("XAO1 o1_\nTEXT_LEN 4\nTEXT_HEX 90909090\nTEXT_REL32 2 foo\nEND\n")),
    E5 = xal_err_of(xal_parse_xao1("XAO1 o1_\nCDATA_LEN 8\nCDATA_HEX 0000000000000000\nCDATA_REL64 4294967296 foo\nEND\n")),
    E6 = xal_err_of(xal_parse_xao1("XAO1 o1_\nXAO1 o2_\nEND\n")),
    E7 = xal_err_of(xal_parse_xao1("XAO1 o1_\nARCH aarch64\nTEXT_LEN 8\nTEXT_HEX 1f2003d51f2003d5\nTEXT_REL_A64_ABS64 1 foo\nEND\n")),
    E8 = xal_err_of(xal_parse_xao1("XAO1 o1_\nCDATA_LEN 32\nCDATA_HEX 0000000000000000000000000000000000000000000000000000000000000000\nEXPORT f @cdata+0 @cdata+16 -1\nEND\n")),
    E9 = xal_err_of(xal_parse_xao1("XAO1 o1_\nARCH aarch64\nTEXT_LEN 8\nTEXT_HEX 0100009021000091\nTEXT_REL_A64_ADR21 4 foo\nEND\n")),
    Ex1 = xal_err_of(xal_decode_xao2_safe(("XAO7" ++ xal_zeros(88)))),
    Ex2 = xal_err_of(xal_decode_xao2_safe(bytes_concat(["XAO7", bytes_u32(32), bytes_u32(3), xal_zeros(80), "o1_"]))),
    Ex3 = xal_err_of(xal_decode_xao2_safe(bytes_concat(["XAO7", bytes_u32(16), bytes_u32(3), bytes_u32(0), bytes_u32(5), xal_zeros(72), "o1_12345"]))),
    Ei1 = xal_err_of(xal_xif_parse("XIF1\nM (__xa_struct_meta)\n")),
    Ei2 = xal_err_of(xal_xif_parse("XIF1\nM (__xa_data_meta)\n")),
    Ei3 = xal_err_of(xal_xif_parse("XIF1\nM (__xa_mod_meta \"m\" (123) () () ())\n")),
    Ei4 = xal_err_of(xal_xif_parse("XIF1\nS f 1 (def f (x . y) nil)\n")),
    Ei5 = xal_err_of(xal_xif_parse("XIF1\nS f 99 (def f (x) nil)\n")),
    Ei6 = xal_err_of(xal_xif_parse("XIF1\nT a\nT b\n")),
    Ei7 = xal_err_of(xal_xif_parse("XIF1\nM (__xa_data_base \"m0/s\")\n")),
    Ei8 = xal_err_of(xal_xif_parse("XIF1\nM (__xa_data_base \"m0/s\" 1001)\n")),
    Ei9 = xal_err_of(xal_xif_parse("XIF1\nM (__xa_data_base \"\" 1000)\n")),
    Efp = xal_err_of(xal_xif_refine_fp(4, 4, #{}, #{}, al_vec([]), nil, nil, nil, nil, nil, "", "", "", "", nil, #{}, 1)),
    case (al_truthy(E1) andalso
        al_truthy(E2) andalso
        al_truthy(E3) andalso
        al_truthy(E4) andalso
        al_truthy(E5) andalso
        al_truthy(E6) andalso
        al_truthy(E7) andalso
        al_truthy(E8) andalso
        al_truthy(E9) andalso
        al_truthy(Ex1) andalso
        al_truthy(Ex2) andalso
        al_truthy(Ex3) andalso
        al_truthy(Ei1) andalso
        al_truthy(Ei2) andalso
        al_truthy(Ei3) andalso
        al_truthy(Ei4) andalso
        al_truthy(Ei5) andalso
        al_truthy(Ei6) andalso
        al_truthy(Ei7) andalso
        al_truthy(Ei8) andalso
        al_truthy(Ei9) andalso
        al_truthy(Efp) andalso
        (string_find(Efp, "did not converge", 0) >= 0)) of
        true -> xal_st_hostile_cli_io();
        false -> "malformed XAO1/XAO7/XIF1/refine-cap check unexpectedly succeeded"
    end.

%% Build the `m0..m<hops-1>` module-alias chain units followed by `mw` (`(struct W (x T<hops-1>))`) and `main-src`.
% -spec xal_st_r18_alias_chain_loop(integer(), integer(), string(), xal_strlist()) -> xal_strlist().
xal_st_r18_alias_chain_loop(I, Hops, MainSrc, Acc) ->
    case (I >= Hops) of
        true ->
            LastI = al_str(al_wrap((Hops - 1))),
            Mw = bytes_concat(["(module mw (export W make-w w-x w-p) (import m", LastI, ") (struct W (x T", LastI, ")))"]),
            lists:reverse([MainSrc | al_cons(Mw, Acc)]);
        false ->
            Si = al_str(I),
            U = case (I =:= 0) of
                true -> "(module m0 (export T0) (type T0 f64))";
                false ->
                    Sp = al_str(al_wrap((I - 1))),
                    bytes_concat(["(module m", Si, " (export T", Si, ") (import m", Sp, ") (type T", Si, " T", Sp, "))"])
            end,
            xal_st_r18_alias_chain_loop(al_wrap((I + 1)), Hops, MainSrc, al_cons(U, Acc))
    end.

%% Construct a multi-unit manifest with a `hops`-long cross-unit module alias chain feeding `(struct W (x T<hops-1>))`.
% -spec xal_st_r18_alias_chain(integer(), string()) -> xal_strlist().
xal_st_r18_alias_chain(Hops, MainSrc) ->
    xal_st_r18_alias_chain_loop(0, Hops, MainSrc, nil).

%% Round-16/18 cross-unit XAO/XIF1 self-tests on x86-64 AIR and aarch64-linux: cross-unit module imports (diamond, cyclic,
%% 3/9/12-hop alias chains, ADT match, defmacro), duplicate module rejection, module privacy + opaque types + colliding
%% private ADT tag-base allocation, and concrete effect-annotated fn params + funcall/apply eta-wrapping.
% !caps: (!io !fs !exec !actors !try)
% -spec xal_st_r16_xao_checks(string(), string()) -> any().
xal_st_r16_xao_checks(Comp, Qemu) ->
    Tgts = ["x86_64-linux", "aarch64-linux"],
    PrivU0 = "(module m0 (export leak leak2) (data Secret S1 S2) (def leak () -> any (S2)) (def leak2 () -> any (S1))) (import m0) (def get-leak () (leak)) (def get-leak2 () (leak2))",
    PrivU0Ar = "(module m0 (export leak leak2) (data Secret (S1 (a i64) (b i64)) (S2 (c i64))) (def leak () -> any (S2 99)) (def leak2 () -> any (S1 1 2))) (import m0) (def get-leak () (leak)) (def get-leak2 () (leak2))",
    NireU1 = "(data Nire Red Green)",
    ClsU2 = "(def classify (c) (match c (Red 'red) (Green 'green) (_ 'other))) (def main () (list (classify (get-leak)) (classify (get-leak2)) (green-p (get-leak)) (nire-p (get-leak))))",
    case xal_st_r16_malformed() of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xal_st_xif_build_on(
                Comp,
                "r16 diamond cross-unit module import + raw-f64 struct",
                [
                    "(module base (export Real Pt make-pt pt-x pt-y pt-p) (type Real f64) (struct Pt (x Real) (y Real)))",
                    "(module left (export add-x) (import base) (def add-x ((p Pt) (dx Real)) -> Real (f64+ (pt-x p) dx)))",
                    "(module right (export add-y) (import base) (def add-y ((p Pt) (dy Real)) -> Real (f64+ (pt-y p) dy)))",
                    "(import base) (import left) (import right)\n           (def main () (let ((p (make-pt 1.5 2.5)) (fake (vec '__struct_base/pt 1.5 2.5)))\n             (list (pt-p p) (pt-p fake) (add-x p 10.0) (add-y p 20.0) (match p ((Pt a b) (f64+ a b)) (_ -1.0)))))"
                ],
                "(t nil 11.5 22.5 4.0)",
                nil,
                Tgts,
                Qemu
            ) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case xal_st_xif_build_on(
                        Comp,
                        "r16 cyclic cross-unit module imports",
                        [
                            "(module m0 (export even-p) (import m1) (def even-p ((n i64)) -> bool (if (= n 0) t (odd-p (- n 1)))))",
                            "(module m1 (export odd-p) (import m0) (def odd-p ((n i64)) -> bool (if (= n 0) nil (even-p (- n 1)))))",
                            "(import m0) (def main () (list (even-p 10) (even-p 11)))"
                        ],
                        "(t nil)",
                        nil,
                        Tgts,
                        Qemu
                    ) of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case xal_st_xif_build_on(
                                Comp,
                                "r16 3-hop module alias chain + 1-field raw-f64 struct",
                                [
                                    "(module u0 (export Real) (type Real f64))",
                                    "(module m1 (export MyR) (import u0) (type MyR Real))",
                                    "(module m2 (export Wrap make-wrap wrap-x wrap-p) (import m1) (struct Wrap (x MyR)))",
                                    "(import m2) (def main () (let ((w (make-wrap 3.5)) (fake (vec '__struct_m2/wrap 3.5))) (list (wrap-p w) (wrap-p fake) (wrap-x w))))"
                                ],
                                "(t nil 3.5)",
                                nil,
                                Tgts,
                                Qemu
                            ) of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    case xal_st_xif_build_on(
                                        Comp,
                                        "r18 9-hop module alias chain + 1-field raw-f64 struct",
                                        xal_st_r18_alias_chain(
                                            9,
                                            "(import mw) (def main () (let ((w (make-w 3.5)) (fake (vec '__struct_mw/w 3.5))) (list (w-p w) (w-p fake) (w-x w))))"
                                        ),
                                        "(t nil 3.5)",
                                        nil,
                                        Tgts,
                                        Qemu
                                    ) of
                                        AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                        _ ->
                                            case xal_st_xif_build_on(
                                                Comp,
                                                "r18 9-hop module alias chain rejects wrong 2-arg ctor call",
                                                xal_st_r18_alias_chain(9, "(import mw) (def main () (make-w 3.5 9.25))"),
                                                "expects 1",
                                                true,
                                                Tgts,
                                                Qemu
                                            ) of
                                                AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                _ ->
                                                    case xal_st_xif_build_on(
                                                        Comp,
                                                        "r18 9-hop module alias chain rejects wrong 2-field struct pattern",
                                                        xal_st_r18_alias_chain(
                                                            9,
                                                            "(import mw) (def main () (match (make-w 3.5) ((W a b) (list a b)) (_ nil)))"
                                                        ),
                                                        "match: wrong arity for struct",
                                                        true,
                                                        Tgts,
                                                        Qemu
                                                    ) of
                                                        AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                                                        _ ->
                                                            case xal_st_xif_build_on(
                                                                Comp,
                                                                "r18 12-hop module alias chain + 1-field raw-f64 struct",
                                                                xal_st_r18_alias_chain(
                                                                    12,
                                                                    "(import mw) (def main () (let ((w (make-w 3.5)) (fake (vec '__struct_mw/w 3.5))) (list (w-p w) (w-p fake) (w-x w))))"
                                                                ),
                                                                "(t nil 3.5)",
                                                                nil,
                                                                Tgts,
                                                                Qemu
                                                            ) of
                                                                AlOr_8 when AlOr_8 =/= nil, AlOr_8 =/= false -> AlOr_8;
                                                                _ ->
                                                                    case xal_st_xif_build_on(
                                                                        Comp,
                                                                        "r16 cross-unit imported ADT + defmacro",
                                                                        [
                                                                            "(module m0 (export Color Red Green Blue add2) (data Color Red Green Blue) (defmacro add2 (x) `(+ ,x 2)))",
                                                                            "(import m0 :as c) (def main () (list (c/add2 40) (match (c/Red) (c/Red 1) (c/Green 2) (c/Blue 3))))"
                                                                        ],
                                                                        "(42 1)",
                                                                        nil,
                                                                        Tgts,
                                                                        Qemu
                                                                    ) of
                                                                        AlOr_9 when AlOr_9 =/= nil, AlOr_9 =/= false -> AlOr_9;
                                                                        _ ->
                                                                            case xal_st_xif_build_on(
                                                                                Comp,
                                                                                "r16 duplicate module across units rejected",
                                                                                [
                                                                                    "(module m (export f) (def f () 1))",
                                                                                    "(module m (export g) (def g () 2))",
                                                                                    "(def main () (+ (m/f) (m/g)))"
                                                                                ],
                                                                                "duplicate module m",
                                                                                true,
                                                                                Tgts,
                                                                                Qemu
                                                                            ) of
                                                                                AlOr_10 when AlOr_10 =/= nil, AlOr_10 =/= false -> AlOr_10;
                                                                                _ ->
                                                                                    case xal_st_xif_build_on(
                                                                                        Comp,
                                                                                        "r16 module private struct ctor/accessor blocked",
                                                                                        [
                                                                                            "(module m0 (export pub-fn) (struct Secret (x i64)) (def pub-fn () (secret-x (make-secret 42))))",
                                                                                            "(def main () (m0/secret-x (m0/make-secret 99)))"
                                                                                        ],
                                                                                        "Unbound variable",
                                                                                        true,
                                                                                        Tgts,
                                                                                        Qemu
                                                                                    ) of
                                                                                        AlOr_11 when AlOr_11 =/= nil, AlOr_11 =/= false -> AlOr_11;
                                                                                        _ ->
                                                                                            case xal_st_xif_build_on(
                                                                                                Comp,
                                                                                                "r16 module private opaque struct pass-through ok",
                                                                                                [
                                                                                                    "(module m0 (export mk-op read-op) (struct Secret (x i64)) (def mk-op ((n i64)) -> Secret (make-secret n)) (def read-op ((s Secret)) -> i64 (secret-x s)))",
                                                                                                    "(import m0) (def main () (read-op (mk-op 42)))"
                                                                                                ],
                                                                                                "42",
                                                                                                nil,
                                                                                                Tgts,
                                                                                                Qemu
                                                                                            ) of
                                                                                                AlOr_12 when AlOr_12 =/= nil, AlOr_12 =/= false -> AlOr_12;
                                                                                                _ ->
                                                                                                    case xal_st_xif_build_on(
                                                                                                        Comp,
                                                                                                        "r16 module private opaque struct external match blocked",
                                                                                                        [
                                                                                                            "(module m0 (export mk-op read-op) (struct Secret (x i64)) (def mk-op ((n i64)) -> Secret (make-secret n)) (def read-op ((s Secret)) -> i64 (secret-x s)))",
                                                                                                            "(def main () (match (m0/mk-op 42) ((m0/Secret x) x) (_ -1)))"
                                                                                                        ],
                                                                                                        "unknown pattern head",
                                                                                                        true,
                                                                                                        Tgts,
                                                                                                        Qemu
                                                                                                    ) of
                                                                                                        AlOr_13 when AlOr_13 =/= nil, AlOr_13 =/= false -> AlOr_13;
                                                                                                        _ ->
                                                                                                            case xal_st_xif_build_on(
                                                                                                                Comp,
                                                                                                                "r18 colliding private module ADT vs public ADT (private first, hash 46197)",
                                                                                                                [PrivU0, NireU1, ClsU2],
                                                                                                                "(other other nil nil)",
                                                                                                                nil,
                                                                                                                Tgts,
                                                                                                                Qemu
                                                                                                            ) of
                                                                                                                AlOr_14 when AlOr_14 =/= nil, AlOr_14 =/= false -> AlOr_14;
                                                                                                                _ ->
                                                                                                                    case xal_st_xif_build_on(
                                                                                                                        Comp,
                                                                                                                        "r18 colliding private module ADT vs public ADT (public first, private pinned)",
                                                                                                                        [NireU1, PrivU0, ClsU2],
                                                                                                                        "(other other nil nil)",
                                                                                                                        nil,
                                                                                                                        Tgts,
                                                                                                                        Qemu
                                                                                                                    ) of
                                                                                                                        AlOr_15 when AlOr_15 =/= nil, AlOr_15 =/= false -> AlOr_15;
                                                                                                                        _ ->
                                                                                                                            case xal_st_xif_build_on(
                                                                                                                                Comp,
                                                                                                                                "r18 colliding private module ADT vs public ADT (differing variant arities)",
                                                                                                                                [PrivU0Ar, NireU1, ClsU2],
                                                                                                                                "(other other nil nil)",
                                                                                                                                nil,
                                                                                                                                Tgts,
                                                                                                                                Qemu
                                                                                                                            ) of
                                                                                                                                AlOr_16 when AlOr_16 =/= nil, AlOr_16 =/= false -> AlOr_16;
                                                                                                                                _ ->
                                                                                                                                    xal_st_xif_build_on(
                                                                                                                                        Comp,
                                                                                                                                        "r16 concrete effect fn param + alias + funcall/apply",
                                                                                                                                        [
                                                                                                                                            "(type IoFn (fn (i64) i64 !io))",
                                                                                                                                            "(def run-io ((f IoFn) (x i64)) -> i64 !io (funcall f x))\n           (def (apply1 !e) ((f (fn (i64) i64 !e)) (x i64)) -> i64 !e (funcall f x))",
                                                                                                                                            "(def bump-io ((x i64)) -> i64 !io (if nil (print x) nil) (+ x 1))",
                                                                                                                                            "(def main () -> (list i64) !io (list (run-io bump-io 41) (funcall apply1 bump-io 41) (apply apply1 bump-io (list 41)) (funcall run-io bump-io 41)))"
                                                                                                                                        ],
                                                                                                                                        "(42 42 42 42)",
                                                                                                                                        nil,
                                                                                                                                        Tgts,
                                                                                                                                        Qemu
                                                                                                                                    )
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

%% Exercise real linker argv and require a fresh compile or cache hit in exactly the requested verification mode.
% local
% !caps: !exec
% -spec xal_st_verify_ir_modes(xal_strlist(), list(boolean()), list(integer())) -> string() | nil.
xal_st_verify_ir_modes(Argv, Modes, Misses) ->
    case (Modes =:= nil orelse Modes =:= []) of
        true -> nil;
        false ->
            Verified = al_car(Modes),
            R = sys_exec(
                case al_truthy(Verified) of
                    true -> (Argv ++ ["--verify-ir"]);
                    false -> Argv
                end,
                ""
            ),
            Want = ("\"user_misses\": " ++ al_str(al_car(Misses)) ++ ","),
            case ((al_car(R) =:= 0) andalso (string_find(al_car(al_cdr(R)), Want, 0) >= 0)) of
                true -> xal_st_verify_ir_modes(Argv, al_cdr(Modes), al_cdr(Misses));
                false -> ("XAO --verify-ir cache mode=" ++ al_str(Verified) ++ ": expected " ++ Want ++ "\n" ++ al_car(al_cdr(R)) ++ al_nth(2, R))
            end
    end.

%% Check cold and warm cache isolation, including a first-class function from another unit, on both ISAs.
% local
% !caps: (!io !fs !exec !try)
% -spec xal_st_verify_ir(string()) -> string() | nil.
xal_st_verify_ir(Comp) ->
    {values, Td, Err} = xal_mktemp_dir("xa_verify_ir"),
    case al_truthy(Err) of
        true -> Err;
        false ->
            Man = xal_path_join(Td, "test.manifest"),
            Paths = xal_st_xif_write_units(
                Td,
                [
                    ("(def bump ((x i64)) -> i64 (+ x 1)) (def through (f) f)" ++ "(def read-len ((v (&vec i64))) -> i64 !io (print (len v)) (len v))"),
                    ("(def main () (let ((f (through bump))) (funcall f 41)))" ++ "(def borrow-demo () -> i64 !io (let (((v (!vec i64)) (vec 1 2 3))) (read-len v)))")
                ],
                0,
                nil
            ),
            _W = bytes_write_file(bytes_concat(Paths), Man, 384),
            Argv = [
                al_car(sys_argv()),
                "--manifest",
                Man,
                "--compiler",
                Comp,
                "--json",
                "--out-elf",
                xal_path_join(Td, "out.elf"),
                "--cache-dir",
                xal_path_join(Td, "cache")
            ],
            Modes = [nil, true, true, nil],
            Misses = [2, 2, 0, 0],
            Problem = case xal_st_verify_ir_modes(Argv, Modes, Misses) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xal_st_verify_ir_modes((Argv ++ ["--target", "aarch64-linux"]), Modes, Misses)
            end,
            xal_rm_temp_dir(Td),
            Problem
    end.

%% Run reader parity, XAO1 escaping, cache/alias security, AArch64, and end-to-end ELF64 linker self-tests.
% !caps: (!io !fs !exec !actors !try)
% -spec xal_run_self_test_all(string()) -> any().
xal_run_self_test_all(Comp) ->
    Rerr = case xal_st_reader_parity() of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xal_st_name_escape() of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case xal_st_cache_checks() of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case xal_st_a64_tests() of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    case xal_st_dbg_parity() of
                                        AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                        _ ->
                                            case xal_st_cgroup_workers() of
                                                AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                _ ->
                                                    case xal_st_comp_err_order() of
                                                        AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                                                        _ ->
                                                            xal_st_cli_hardening()
                                                    end
                                            end
                                    end
                            end
                    end
            end
    end,
    case al_null(xal_rc_corpus_path()) of
        true -> print("[SKIP] reader-corpus: tests/reader_corpus.aln not found (run from the repo root)");
        false -> nil
    end,
    print(
        (case (Rerr =:= nil orelse Rerr =:= []) of
            true -> "[PASS] ";
            false -> "[FAIL] "
        end ++ "linker reader parity (|...| strings comments vs compiler reader) + XAO1 name escaping + cache identity/reaping + AArch64 XAO7/BTBL/relocs/veneers" ++ case (Rerr =:= nil orelse Rerr =:= []) of
            true -> "";
            false -> (": " ++ Rerr)
        end)
    ),
    Ierr = case al_truthy(Rerr) of
        true -> Rerr;
        false -> case ((not (Comp =:= "")) andalso al_null(xal_stat_quiet(Comp))) of
            true -> ("Compiler not found: " ++ Comp);
            false -> case ((not (Comp =:= "")) orelse al_truthy(xal_stat_quiet("build/alien-compiler"))) of
                true -> C = case (Comp =:= "") of
                    true -> "build/alien-compiler";
                    false -> Comp
                end,
                Err = case xal_st_verify_ir(C) of
                    AlOr_8 when AlOr_8 =/= nil, AlOr_8 =/= false -> AlOr_8;
                    _ ->
                        case xal_st_xif_resolution(C) of
                            AlOr_9 when AlOr_9 =/= nil, AlOr_9 =/= false -> AlOr_9;
                            _ ->
                                xal_st_xif_t9c_cross_unit(C)
                        end
                end,
                case al_truthy(Err) of
                    true -> Err;
                    false ->
                        _P = print("[PASS] Verified XAO cache isolation (both targets); XIF field resolution, aliases, names, cross-unit values and traits (x86-64 AIR)"),
                        Qemu = xal_st_find_qemu(),
                        Aerr = xal_st_xif_adt_bases(C, Qemu),
                        case al_truthy(Aerr) of
                            true -> Aerr;
                            false ->
                                _P2 = case (Qemu =:= "") of
                                    true ->
                                        print("[PASS] XIF whole-program ADT tag bases across colliding, mutual and chained units (x86-64 AIR run, aarch64-linux built)"),
                                        print("[SKIP] XIF whole-program ADT tag bases (aarch64-linux run): qemu-aarch64 not found");
                                    false -> print("[PASS] XIF whole-program ADT tag bases across colliding, mutual and chained units (x86-64 AIR + aarch64-linux)")
                                end,
                                R16err = case xal_st_r16_xao_checks(C, Qemu) of
                                    AlOr_10 when AlOr_10 =/= nil, AlOr_10 =/= false -> AlOr_10;
                                    _ ->
                                        case xal_st_xif_t14_cross_unit(C, Qemu) of
                                            AlOr_11 when AlOr_11 =/= nil, AlOr_11 =/= false -> AlOr_11;
                                            _ ->
                                                xal_st_t18c_xif(C)
                                        end
                                end,
                                case al_truthy(R16err) of
                                    true -> R16err;
                                    false -> case (Qemu =:= "") of
                                        true -> print("[PASS] XIF/XAO cross-unit imports, module privacy, concrete effect HOFs, Wave-T14 cross-unit constrained generics and malformed input checks (x86-64 AIR run, aarch64-linux built)"),
                                        print("[SKIP] XIF/XAO cross-unit imports/privacy/effects/T14 templates (aarch64-linux run): qemu-aarch64 not found"),
                                        nil;
                                        false -> print("[PASS] XIF/XAO cross-unit imports, module privacy, concrete effect HOFs, Wave-T14 cross-unit constrained generics and malformed input checks (x86-64 AIR + aarch64-linux)"),
                                        nil
                                    end
                                end
                        end
                end;
                false -> print("[SKIP] XIF integration: build/alien-compiler not found; pass --compiler"),
                nil
            end
        end
    end,
    case al_truthy(Ierr) of
        true -> {values, nil, Ierr};
        false -> xal_run_self_test()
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

al_vec_get_or({al_vec, L}, I, D) when is_integer(I) ->
    Len = length(L),
    K = case I < 0 of true -> Len + I; false -> I end,
    case K >= 0 andalso K < Len of
        true -> lists:nth(K + 1, L);
        false -> D
    end;
al_vec_get_or(_, _, _) -> erlang:error(badarg).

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

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

