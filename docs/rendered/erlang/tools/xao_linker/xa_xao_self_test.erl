% [Alien pure view (erlang) | 51 fns, 0 structs | 14 effectful]
% effects: sys-exec=6
-module(alien_mod).
-export([xal_emit_rip/5, xal_emit_raw/3, xal_self_test_build_obj2/0, xal_run_self_test_sigs/0, xal_run_self_test_xif/0, xal_run_self_test_t15_records/0, xal_run_self_test_t7_types/0, xal_run_self_test_t7_multi_unit_eff/0, xal_run_self_test_w8_fixes/0, xal_run_self_test_t9a_types/0, xal_run_self_test_t9b_types/0, xal_run_self_test_t9c_types/0, xal_run_self_test_t11_types/0, xal_run_self_test_xif_closure/0, xal_st_uniq_link_checks/0, xal_st_dollar_u_checks/0, xal_st_cap_roundtrip/1, xal_st_cap_link_checks/0, xal_st_cap_link_verdicts/16, xal_mktemp_dir/1, xal_rm_temp_dir/1, xal_rc_expected_defs/2, xal_rc_map_same/3, xal_rc_check_text/2, xal_rc_corpus_path/0, xal_st_reader_parity/0, xal_run_self_test/0, xal_st_defs_bin/2, xal_st_dup_obj/3, xal_run_self_test_t14_tgen/0, xal_st_any_valid_meta_p/1, xal_st_has_p/2, xal_st_t14_lib/0, xal_st_xif_t14_cross_unit/2, xal_st_dbg_parity/0, xal_st_cgroup_workers/0, xal_st_comp_err_order/0, xal_st_cli_hardening/0]).

%% Self-test helper appending an x86-64 RIP-relative instruction prefix, 4-byte placeholder, and TEXT_REL32 record.
% -spec xal_emit_rip(xal_strlist(), list(xal_intstrpair()), integer(), string(), string()) -> any().
xal_emit_rip(CodeRev, RelsRev, CurLen, PfxBytes, Sym) ->
    Plen = al_len(PfxBytes),
    RelOff = al_wrap((CurLen + Plen)),
    Nc = [bytes_u32(0) | al_cons(PfxBytes, CodeRev)],
    Nr = al_cons(al_cons(RelOff, Sym), RelsRev),
    {values, Nc, Nr, al_wrap((RelOff + 4))}.

%% Self-test helper appending literal machine code bytes to the synthetic object code buffer.
% -spec xal_emit_raw(xal_strlist(), integer(), string()) -> any().
xal_emit_raw(CodeRev, CurLen, B) ->
    {values, al_cons(B, CodeRev), al_wrap((CurLen + al_len(B)))}.

%% Construct a synthetic x86-64 XaoObject verifying global bounds, exports table, and cross-object relocations (returns exit code 42).
% -spec xal_self_test_build_obj2() -> list().
xal_self_test_build_obj2() ->
    xal_binds(
        ((c1(r1, l1))(xal_emit_rip(nil, nil, 0, xal_bytes_of([72, 141, 5]), "xg_const_val")))((c2(l2))(xal_emit_raw(c1, l1, xal_bytes_of([72, 199, 0, 10, 0, 0, 0]))), (c3(r3, l3))(xal_emit_rip(c2, r1, l2, xal_bytes_of([72, 141, 5]), "xm_mut_accum")), (c4(l4))(xal_emit_raw(c3, l3, xal_bytes_of([72, 199, 0, 2, 0, 0, 0, 195])))),
        begin
            Pad = xal_align_pad(l4, 16),
            C5 = case (Pad > 0) of
                true -> al_cons(xal_nops(Pad), c4);
                false -> c4
            end,
            FnOff = al_wrap((l4 + Pad)),
            xal_binds(
                ((c6(r6, l6))(xal_emit_rip(C5, r3, FnOff, xal_bytes_of([72, 141, 53]), "obj2_glob_bounds")))((c7(l7))(xal_emit_raw(c6, l6, xal_bytes_of([72, 139, 6, 72, 59, 70, 8, 116, 6, 184, 91, 0, 0, 0, 195]))), (c8(r8, l8))(xal_emit_rip(c7, r6, l7, xal_bytes_of([72, 141, 21]), "xg_const_val")), (c9(l9))(xal_emit_raw(
                    c8,
                    l8,
                    xal_bytes_of([72, 59, 86, 8, 115, 6, 184, 92, 0, 0, 0, 195, 72, 59, 86, 16, 114, 6, 184, 92, 0, 0, 0, 195])
                )), (c10(l10))(xal_emit_raw(c9, l9, xal_bytes_of([72, 139, 70, 16, 72, 59, 70, 24, 116, 6, 184, 93, 0, 0, 0, 195]))), (c11(r11, l11))(xal_emit_rip(c10, r8, l10, xal_bytes_of([72, 141, 13]), "xm_mut_accum")), (c12(l12))(xal_emit_raw(
                    c11,
                    l11,
                    xal_bytes_of([72, 59, 78, 24, 115, 6, 184, 94, 0, 0, 0, 195, 72, 59, 78, 32, 114, 6, 184, 94, 0, 0, 0, 195])
                )), (c13(l13))(xal_emit_raw(
                    c12,
                    l12,
                    xal_bytes_of([72, 139, 70, 32, 72, 59, 70, 40, 116, 6, 184, 95, 0, 0, 0, 195])
                )), (c14(r14, l14))(xal_emit_rip(c13, r11, l13, xal_bytes_of([76, 139, 5]), "obj2_exports_ref")), (c15(l15))(xal_emit_raw(c14, l14, xal_bytes_of([77, 139, 0]))), (c16(r16, l16))(xal_emit_rip(c15, r14, l15, xal_bytes_of([76, 141, 13]), "obj2_name_cstr")), (c17(l17))(xal_emit_raw(
                    c16,
                    l16,
                    xal_bytes_of([77, 57, 200, 116, 6, 184, 99, 0, 0, 0, 195, 72, 139, 2, 72, 3, 1])
                )), (c18(r18, l18))(xal_emit_rip(c17, r16, l17, xal_bytes_of([76, 139, 5]), "rt_ptr_to_obj2")), (c19('_l19'))(xal_emit_raw(c18, l18, xal_bytes_of([73, 3, 0, 195])))),
                begin
                    Cdata = bytes_concat([bytes_u64(30), bytes_u64(0), "mock-fn", bytes_byte(0), bytes_u64(0), xal_zeros(48)]),
                    xal_build_obj(
                        "o_mock2_",
                        "init_obj2",
                        nil,
                        bytes_concat(lists:reverse(c19)),
                        [al_cons("init_obj2", 0), al_cons("obj2_get_exit_code", FnOff)],
                        lists:reverse(r18),
                        bytes_u64(0),
                        [al_cons("xg_const_val", 0)],
                        bytes_u64(0),
                        [al_cons("xm_mut_accum", 0)],
                        Cdata,
                        [
                            al_cons("obj2_cval", 0),
                            al_cons("obj2_clo_ptr", 8),
                            al_cons("obj2_name_cstr", 16),
                            al_cons("obj2_exports_ref", 24),
                            al_cons("obj2_glob_bounds", 32)
                        ],
                        [
                            al_cons(8, "obj2_get_exit_code"),
                            al_cons(24, "xa_exports_table"),
                            al_cons(32, "xa_user_globals_start"),
                            al_cons(40, "xa_const_globals_start"),
                            al_cons(48, "xa_const_globals_end"),
                            al_cons(56, "xa_mut_globals_start"),
                            al_cons(64, "xa_mut_globals_end"),
                            al_cons(72, "xa_user_globals_end")
                        ],
                        [al_vec(["mock-fn", "obj2_clo_ptr", "obj2_name_cstr", 0])]
                    )
                end
            )
        end
    ).

%% Check lexical scanning, extern serialization and splice reference tracking.
% local
% -spec xal_st_sigs_reader() -> string() | nil.
xal_st_sigs_reader() ->
    Sample = bytes_concat(
        [
            "; comment (def fake (x) x)\n",
            "(def g-str () \"(def in-str (a) a)\")\n",
            "'(def quoted-fn (q) q)\n",
            "'\"str-clears-quote\" (def after-str (s) s)\n",
            "(defun add-two ; inline comment\n",
            "  (a b) (+ a b *ext-g* (ext-fn a)))\n",
            "(def- helper () nil)\n",
            "(def zero-nil nil 7)\n"
        ]
    ),
    Sig = xal_scan_sigs(Sample),
    Df = al_at(Sig, 0),
    Ldf = al_at(Sig, 1),
    Refs = al_at(Sig, 3),
    ExtE0 = al_cons("ext-fn", 1),
    ExtE1 = ["mut" | al_cons(1, 1)],
    ExtE2 = ["log1" | [1 | al_cons(0, 1)]],
    ExtE3 = ["um" | [2 | al_cons(1, 257)]],
    ExtStr = xal_format_externs([ExtE0, ExtE1, ExtE2, ExtE3]),
    case (not ((al_len(Df) =:= 4) andalso
        (maps:get("g-str", Df, nil) =:= 0) andalso
        (maps:get("after-str", Df, nil) =:= 1) andalso
        (maps:get("add-two", Df, nil) =:= 2) andalso
        (maps:get("zero-nil", Df, nil) =:= 0))) of
        true -> "Self-test failed: bad defuns map";
        false -> case (not ((al_len(Ldf) =:= 1) andalso (maps:get("helper", Ldf, nil) =:= 0))) of
            true -> "Self-test failed: bad local-defuns map";
            false -> case (not (maps:is_key("*ext-g*", Refs) andalso maps:is_key("ext-fn", Refs))) of
                true -> "Self-test failed: missing referenced_syms";
                false -> case (maps:is_key("fake", Refs) orelse maps:is_key("in-str", Refs)) of
                    true -> "Self-test failed: comment or string leaked into referenced_syms";
                    false -> case maps:is_key("quoted-fn", Df) of
                        true -> "Self-test failed: quoted-fn wrongly recorded as defun";
                        false -> case (not (ExtStr =:= "((\"ext-fn\" . 1) (\"mut\" 1 . 1) (\"log1\" 1 0 . 1) (\"um\" 2 1 . 257))\n")) of
                            true -> ("Self-test failed: bad format-externs: " ++ ExtStr);
                            false -> case al_truthy(begin
                                EvilNm = "z . 0)) ((xif-sig \"id-vec\" 1 (def id-vec (v) -> !vec nil))) ;",
                                EvilExt = xal_format_externs([al_cons(EvilNm, 0)]),
                                ParsedE = parse_lisp(EvilExt),
                                (not ((is_list(ParsedE) andalso ParsedE =/= []) andalso
                                al_null(al_cdr(ParsedE)) andalso
                                al_pairp(al_car(ParsedE)) andalso
                                al_null(al_cdr(al_car(ParsedE))) andalso
                                (al_car(al_car(al_car(ParsedE))) =:= EvilNm) andalso
                                (al_cdr(al_car(al_car(ParsedE))) =:= 0)))
                            end) of
                                true -> "Self-test failed: xal-format-externs did not neutralize symbol injection";
                                false -> case (not maps:is_key("xa-std-proper-list-p", al_at(xal_scan_sigs("(def f (xs) `(1 ,@xs))\n"), 3))) of
                                    true -> "Self-test failed: ,@ splice scanner missed xa-std-proper-list-p ref";
                                    false -> case (not al_truthy(xal_is_int_slice("99999999999999999999", 0, 20))) of
                                        true -> "Self-test failed: BigInt token should scan as integer";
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

%% Check module export visibility, imports and CLI numeric bounds.
% local
% -spec xal_st_sigs_module() -> string() | nil.
xal_st_sigs_module() ->
    ModSample = bytes_concat(
        [
            "(import base)\n",
            "(module util.math (export add typed)\n",
            "  (import helper :as h)\n",
            "  (def- priv (x) x)\n",
            "  (def unexp () 1)\n",
            "  (def add (a b) (+ a b))\n",
            "  (def typed ((x i64) (y (vec i64))) -> i64 (+ x 1)))\n"
        ]
    ),
    Msig = xal_scan_sigs(ModSample),
    Mdf = al_at(Msig, 0),
    Mldf = al_at(Msig, 1),
    Mimps = al_at(Msig, 4),
    case (not ((al_len(Mdf) =:= 2) andalso
        (maps:get("util.math/add", Mdf, nil) =:= 2) andalso
        (maps:get("util.math/typed", Mdf, nil) =:= 2))) of
        true -> "Self-test failed: bad module exported defuns map";
        false -> case (not ((al_len(Mldf) =:= 2) andalso
            (maps:get("util.math/priv", Mldf, nil) =:= 1) andalso
            (maps:get("util.math/unexp", Mldf, nil) =:= 0))) of
            true -> "Self-test failed: bad module local-defuns map";
            false -> case (not (maps:is_key("base", Mimps) andalso maps:is_key("helper", Mimps))) of
                true -> "Self-test failed: missing module imports";
                false -> case al_truthy(begin
                    {values, _Ov, OkOv} = xal_parse_int_slice("99999999999999999999", 0, 20),
                    OkOv
                end) of
                    true -> "Self-test failed: integer overflow was not rejected";
                    false -> case al_null(xal_err_of(xal_parse_cli(["--workers", "65"], xal_default_cli_opts()))) of
                        true -> "Self-test failed: --workers 65 was not rejected";
                        false -> case al_null(xal_err_of(xal_parse_cli(["--bss-size", "268435457"], xal_default_cli_opts()))) of
                            true -> "Self-test failed: --bss-size > 256MiB was not rejected";
                            false -> nil
                        end
                    end
                end
            end
        end
    end.

%% Check that private sibling-module definitions do not hide cross-module externs.
% local
% -spec xal_st_sigs_privacy() -> string() | nil.
xal_st_sigs_privacy() ->
    SumMm = xal_scan_summary(
        "(module m (def helper () 99))\n(module n (export g) (def g () (helper)))\n",
        72,
        1,
        "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
    ),
    SumMmLoc = xal_scan_summary(
        "(module m (def helper () 99) (def f () (helper)))\n",
        50,
        1,
        "bbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbb"
    ),
    HlpTok = (bytes_u32(6) ++ "helper"),
    case ((string_find(al_at(SumMm, 5), HlpTok, 0) < 0) orelse
        (string_find(al_at(SumMmLoc, 5), HlpTok, 0) >= 0) orelse
        (string_find(al_at(SumMmLoc, 10), HlpTok, 0) < 0)) of
        true -> "Self-test failed: cross-module top-level extern hidden by sibling module def";
        false -> nil
    end.

%% Check declaration-key invalidation and XSG8 round-trip of declaration keys and pruned refs.
% local
% -spec xal_st_sigs_cache() -> string() | nil.
xal_st_sigs_cache() ->
    SA1 = al_at(xal_scan_sigs("(struct pt (x i64))\n"), 7),
    SA2 = al_at(xal_scan_sigs("(struct pt (x i64) (y i64))\n"), 7),
    SB1 = al_at(xal_scan_sigs("(data box (Box (v i64)))\n"), 7),
    SB2 = al_at(xal_scan_sigs("(data box (Box (v i64)) Empty)\n"), 7),
    SC1 = al_at(xal_scan_sigs("(defmacro m (x) x)\n"), 7),
    SC2 = al_at(xal_scan_sigs("(defmacro m (x) (+ x 1))\n"), 7),
    SD1 = al_at(xal_scan_sigs("(module foo (export a) (import b :only (x) :as c) (def a () 1))\n"), 7),
    SD2 = al_at(xal_scan_sigs("(module foo (export a) (import b :only (x y) :as c) (def a () 1))\n"), 7),
    SD3 = al_at(xal_scan_sigs("(module foo (export a) (import b :only (x) :as d) (def a () 1))\n"), 7),
    SD4 = al_at(xal_scan_sigs("(module foo (export a e) (import b :only (x) :as c) (def a () 1))\n"), 7),
    Cmap0 = al_put(#{}, "u.aln", xal_scan_summary(
    "(struct pt (x i64))\n(def f () 1)\n",
    30,
    7,
    "0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef"
)),
    Blob = xal_enc_sig_entries(["u.aln"], Cmap0, [bytes_u32(1), "XSG8"]),
    Cmap1 = xal_dec_sig_entries(Blob, 8, al_len(Blob), 1, #{}),
    FTok = (bytes_u32(1) ++ "f"),
    case ((SA1 =:= SA2) orelse
        (SB1 =:= SB2) orelse
        (SC1 =:= SC2) orelse
        (SD1 =:= SD2) orelse
        (SD1 =:= SD3) orelse
        (SD1 =:= SD4) orelse
        (not (al_at(maps:get("u.aln", Cmap1, nil), 7) =:= SA1)) orelse
        (string_find(al_at(maps:get("u.aln", Cmap1, nil), 10), FTok, 0) < 0)) of
        true -> "Self-test failed: XSG8 decl signature or pruned-refs round-trip mismatch";
        false -> nil
    end.

%% Check extraction, visibility and serialization of unique parameter masks.
% local
% -spec xal_st_sigs_unique() -> string() | nil.
xal_st_sigs_unique() ->
    SumU = xal_scan_summary(
        "(def mut ((v !vec)) -> !vec v)\n",
        31,
        1,
        "1111111111111111111111111111111111111111111111111111111111111111"
    ),
    SumS = xal_scan_summary(
        "(def mut ((v vec)) -> vec v)\n",
        30,
        1,
        "2222222222222222222222222222222222222222222222222222222222222222"
    ),
    UmapU = xal_unpack_u64_map(al_at(SumU, 8)),
    UmapS = xal_unpack_u64_map(al_at(SumS, 8)),
    ExtU = xal_format_externs([al_cons("mut", xal_ext_sig_val("mut", 1, UmapU, #{}))]),
    ExtS = xal_format_externs([al_cons("mut", xal_ext_sig_val("mut", 1, UmapS, #{}))]),
    SumM = xal_scan_summary(
        "(def mfn ((a i64) (b !i64-vec) (c (vec i64)) (d !map (> (len d) 0))) -> i64 0)\n",
        79,
        1,
        "3333333333333333333333333333333333333333333333333333333333333333"
    ),
    UmapM = xal_unpack_u64_map(al_at(SumM, 8)),
    SumMod = xal_scan_summary(
        "(module um (export mu) (def mu ((v !vec)) -> !vec v) (def hu ((v !vec)) v))\n",
        73,
        1,
        "4444444444444444444444444444444444444444444444444444444444444444"
    ),
    UmapMod = xal_unpack_u64_map(al_at(SumMod, 8)),
    case ((not (maps:get("mut", UmapU, nil) =:= 1)) orelse
        maps:is_key("mut", UmapS) orelse
        (al_at(SumU, 7) =:= al_at(SumS, 7)) orelse
        (not (maps:get("mfn", UmapM, nil) =:= 10)) orelse
        (not (maps:get("um/mu", UmapMod, nil) =:= 1)) orelse
        maps:is_key("um/hu", UmapMod)) of
        true -> "Self-test failed: !unique umask extraction or hash invalidation";
        false -> case ((not (ExtU =:= "((\"mut\" 1 . 1))\n")) orelse (not (ExtS =:= "((\"mut\" . 1))\n"))) of
            true -> ("Self-test failed: !unique externs formatting: " ++ ExtU ++ " / " ++ ExtS);
            false -> nil
        end
    end.

%% Check effect masks, foreign declarations and XSG8 capability round-trip.
% local
% -spec xal_st_sigs_effects() -> string() | nil.
xal_st_sigs_effects() ->
    SumC0 = xal_scan_summary(
        "(def cfn (x) x)\n",
        15,
        1,
        "5555555555555555555555555555555555555555555555555555555555555555"
    ),
    SumC1 = xal_scan_summary(
        "(def cfn (x) !io (print x))\n",
        27,
        1,
        "6666666666666666666666666666666666666666666666666666666666666666"
    ),
    SumC2 = xal_scan_summary(
        "(def cret ((x i64)) -> (vec i64) (!fs-ro !dyn) x)\n",
        50,
        1,
        "7777777777777777777777777777777777777777777777777777777777777777"
    ),
    SumC3 = xal_scan_summary(
        "(def cnil nil -> (i64 (> result 0)) (!io !try) 1)\n",
        49,
        1,
        "8888888888888888888888888888888888888888888888888888888888888888"
    ),
    SumCm = xal_scan_summary(
        "(module cm (export cpub) (def cpub () !exec 1) (def chid () !net 2))\n",
        73,
        1,
        "9999999999999999999999999999999999999999999999999999999999999999"
    ),
    SumFfi1 = xal_scan_summary(
        "(def f1 (p) !ffi (ffi-ptr-add p 8))\n",
        36,
        1,
        "c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1"
    ),
    SumFfi2 = xal_scan_summary(
        "(def f2 (p) (!ffi !ffi) (ffi-read-i64 p 0))\n",
        44,
        1,
        "c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2"
    ),
    SumFfi3 = xal_scan_summary(
        "(def f3 (p) (!io !ffi) (ffi-write-i64 p 0 1))\n",
        46,
        1,
        "c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3"
    ),
    SumExt1 = xal_scan_summary(
        "(extern-c c-hypot \"hypot\" ((x f64) (y f64)) -> f64)\n",
        52,
        1,
        "c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4"
    ),
    SumExt2 = xal_scan_summary(
        "(extern-c c-hypot \"hypot\" ((x f64) (y f64)) -> i64)\n",
        52,
        1,
        "c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5"
    ),
    CpmC0 = xal_unpack_u64_map(al_at(SumC0, 9)),
    CpmC1 = xal_unpack_u64_map(al_at(SumC1, 9)),
    CpmC2 = xal_unpack_u64_map(al_at(SumC2, 9)),
    CpmC3 = xal_unpack_u64_map(al_at(SumC3, 9)),
    CpmCm = xal_unpack_u64_map(al_at(SumCm, 9)),
    CpmF1 = xal_unpack_u64_map(al_at(SumFfi1, 9)),
    CpmF2 = xal_unpack_u64_map(al_at(SumFfi2, 9)),
    CpmF3 = xal_unpack_u64_map(al_at(SumFfi3, 9)),
    Ccache0 = al_put(#{}, "c.aln", SumC1),
    Cblob = xal_enc_sig_entries(["c.aln"], Ccache0, [bytes_u32(1), "XSG8"]),
    Ccache1 = xal_dec_sig_entries(Cblob, 8, al_len(Cblob), 1, #{}),
    case (maps:is_key("cfn", CpmC0) orelse
        (not (maps:get("cfn", CpmC1, nil) =:= 1)) orelse
        (al_at(SumC0, 7) =:= al_at(SumC1, 7)) orelse
        (not (maps:get("cret", CpmC2, nil) =:= 258)) orelse
        (not (maps:get("cnil", CpmC3, nil) =:= 129)) orelse
        (not (maps:get("cm/cpub", CpmCm, nil) =:= 16)) orelse
        maps:is_key("cm/chid", CpmCm) orelse
        (not (al_at(maps:get("c.aln", Ccache1, nil), 9) =:= al_at(SumC1, 9))) orelse
        (not (maps:get("f1", CpmF1, nil) =:= 512)) orelse
        (not (maps:get("f2", CpmF2, nil) =:= 512)) orelse
        (not (maps:get("f3", CpmF3, nil) =:= 513)) orelse
        (al_at(SumExt1, 7) =:= al_at(SumExt2, 7)) orelse
        (not al_truthy(xal_cchk_mask_valid_p(512))) orelse
        (not al_truthy(xal_cchk_mask_valid_p(1023))) orelse
        al_truthy(xal_cchk_mask_valid_p(1024)) orelse
        (not al_truthy(xal_cchk_mask_valid_p(66048))) orelse
        (not al_truthy(xal_cchk_mask_valid_p(66559))) orelse
        al_truthy(xal_cchk_mask_valid_p(66560)) orelse
        (not al_truthy(xal_unit_may_have_iface_p("(extern-c c-h \"hypot\" ((x f64)) -> f64)\n"))) orelse
        (not al_truthy(xal_unit_may_have_iface_p("(export-c \"my_fn\" my-fn ((x i64)) -> i64)\n")))) of
        true -> "Self-test failed: effect cap cmask scan, !ffi bit 9, hash invalidation, or XSG8 cap round-trip";
        false -> nil
    end.

%% Run the signature checks in order and report the first failure.
% -spec xal_run_self_test_sigs() -> string() | nil.
xal_run_self_test_sigs() ->
    case xal_st_sigs_reader() of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xal_st_sigs_module() of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case xal_run_self_test_xif() of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case xal_run_self_test_xif_closure() of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    case xal_st_sig_overrides() of
                                        AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                        _ ->
                                            case xal_st_sigs_privacy() of
                                                AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                _ ->
                                                    case xal_st_sigs_cache() of
                                                        AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                                                        _ ->
                                                            case xal_st_sigs_unique() of
                                                                AlOr_8 when AlOr_8 =/= nil, AlOr_8 =/= false -> AlOr_8;
                                                                _ ->
                                                                    case xal_st_sigs_effects() of
                                                                        AlOr_9 when AlOr_9 =/= nil, AlOr_9 =/= false -> AlOr_9;
                                                                        _ ->
                                                                            case xal_run_self_test_t14_tgen() of
                                                                                AlOr_10 when AlOr_10 =/= nil, AlOr_10 =/= false -> AlOr_10;
                                                                                _ ->
                                                                                    case xal_run_self_test_t15() of
                                                                                        AlOr_11 when AlOr_11 =/= nil, AlOr_11 =/= false -> AlOr_11;
                                                                                        _ ->
                                                                                            case xal_st_ref_marks() of
                                                                                                AlOr_12 when AlOr_12 =/= nil, AlOr_12 =/= false -> AlOr_12;
                                                                                                _ ->
                                                                                                    case xal_run_self_test_xu() of
                                                                                                        AlOr_13 when AlOr_13 =/= nil, AlOr_13 =/= false -> AlOr_13;
                                                                                                        _ ->
                                                                                                            xal_run_self_test_t18()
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

%% Wave-T18D: slot 5 of `__xa_type_meta` carries a refined alias's predicate (`(refine (b pred ...) ...)`) or a refined
%% container alias's raw target (`(ctr T)`); the linker accepts exactly those shapes and the legacy `t` marker, and
%% rejects reserved `__xa_` names, bad binders, non-call predicates, improper lists and non-container targets.
% local
% -spec xal_st_ref_marks() -> string() | nil.
xal_st_ref_marks() ->
    Ok = [
        "(__xa_type_meta \"port\" 0 nil i64 (refine (p (and (>= p 1) (<= p 65535)))))",
        "(__xa_type_meta \"privport\" 0 nil port (refine (q (<= q 1023))))",
        "(__xa_type_meta \"ports\" 0 nil (vec i64) (ctr (vec Port)))",
        "(__xa_type_meta \"pm\" 0 nil (map str i64) (ctr (map str Port)))",
        "(__xa_type_meta \"legacy\" 0 nil i64 t)",
        "(__xa_type_meta \"optport\" 0 nil (? i64) (ctr (? Port)))",
        "(__xa_type_meta \"rr\" 0 nil (record (:p i64)) (ctr (record (:p Port) (:q :opt (i64 q (> q 0))))))",
        "(__xa_type_meta \"p4\" 0 nil (vec i64 4) (ctr (vec Port 4)))",
        "(__xa_type_meta \"pos\" 0 nil (vec i64) (ctr (vec (i64 p (> p 0)))))",
        "(__xa_type_meta \"posf\" 0 nil f64 (refine (x (> x 0.0))))"
    ],
    Bad = [
        "(__xa_type_meta \"p\" 0 nil i64 (refine (p (__xa_contract_fail \"x\"))))",
        "(__xa_type_meta \"p\" 0 nil i64 (refine (__xa_re (> __xa_re 0))))",
        "(__xa_type_meta \"p\" 0 nil i64 (refine (:k (> 1 0))))",
        "(__xa_type_meta \"p\" 0 nil i64 (refine (p 5)))",
        "(__xa_type_meta \"p\" 0 nil i64 (refine (p)))",
        "(__xa_type_meta \"p\" 0 nil i64 (refine))",
        "(__xa_type_meta \"p\" 0 nil i64 (refine (p (> p . 0))))",
        "(__xa_type_meta \"p\" 0 nil i64 (ctr (fn (i64) i64)))",
        "(__xa_type_meta \"p\" 0 nil i64 (ctr (vec Port) extra))",
        "(__xa_type_meta \"p\" 0 nil i64 (assume (p (> p 0))))",
        "(__xa_type_meta \"p\" 0 nil i64 nil)",
        "(__xa_type_meta \"p\" 0 nil (vec i64) (ctr (vec (i64 p 123))))",
        "(__xa_type_meta \"p\" 0 nil (vec i64) (ctr (vec (i64 _ (> 1 0)))))",
        "(__xa_type_meta \"p\" 0 nil i64 (refine (_ (> 1 0))))",
        "(__xa_type_meta \"p\" 0 nil i64 (refine (a/b (> a/b 0))))",
        "(__xa_type_meta \"p\" 0 nil (? i64) (ctr (? (__xa_x))))",
        "(__xa_type_meta \"p\" 0 nil i64 (ctr Port))"
    ],
    case (not al_truthy(xal_st_all_valid_meta_p(Ok))) of
        true -> "Self-test failed: XIF1 rejected a well-formed refinement mark in __xa_type_meta";
        false -> case al_truthy(xal_st_any_valid_meta_p(Bad)) of
            true -> "Self-test failed: XIF1 accepted a malformed refinement mark in __xa_type_meta";
            false -> nil
        end
    end.

%% True when every metadata text of a list passes `xal-xif-valid-meta-p`.
% local
% -spec xal_st_all_valid_meta_p(xal_strlist()) -> boolean().
xal_st_all_valid_meta_p(Ms) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> true;
        false -> case al_truthy(xal_xif_valid_meta_p(al_car(Ms))) of
            true -> xal_st_all_valid_meta_p(al_cdr(Ms));
            false -> nil
        end
    end.

%% Interface (XIF1) protocol: trigger/meta/sig lines parse, escaped weird names round-trip, bad input is rejected
xal_run_self_test_xif() ->
    Txt = bytes_concat(
        [
            "XIF1\n",
            "T pt make-pt mod:m a\\sb\n",
            "M (__xa_struct_meta \"pt\" 1 (0) 0 (any) nil)\n",
            "S make-pt 1 (def make-pt ((x any)) -> pt nil)\n",
            "S a\\s\"b 1 (def |a \"b| ((x i64)) -> i64 nil)\n"
        ]
    ),
    {values, Rec, Err} = xal_xif_parse(Txt),
    case al_truthy(Err) of
        true -> ("Self-test failed: interface parse: " ++ Err);
        false -> case (not ((al_at(Rec, 0) =:= ["pt", "make-pt", "mod:m", "a b"]) andalso
            (xal_list_len(al_at(Rec, 1)) =:= 1) andalso
            (al_car(al_at(Rec, 1)) =:= "(__xa_struct_meta \"pt\" 1 (0) 0 (any) nil)") andalso
            (xal_list_len(al_at(Rec, 2)) =:= 2) andalso
            (al_at(al_car(al_at(Rec, 2)), 0) =:= "make-pt") andalso
            (al_at(al_car(al_at(Rec, 2)), 1) =:= 1) andalso
            (al_at(al_car(al_at(Rec, 2)), 2) =:= "(def make-pt ((x any)) -> pt nil)") andalso
            (al_at(al_car(al_cdr(al_at(Rec, 2))), 0) =:= "a \"b") andalso
            (xal_xif_meta_name("(__xa_struct_meta \"p\\\"t\" 1)") =:= "p\"t"))) of
            true -> "Self-test failed: bad interface record";
            false -> case al_truthy(begin
                Smap = al_put(#{}, "a \"b", al_vec([0, 1, "(def |a \"b| ((x i64)) -> i64 nil)"])),
                Sits = xal_xif_sig_items(["a \"b"], Smap, nil),
                ParsedS = parse_lisp(al_car(Sits)),
                (not ((is_list(ParsedS) andalso ParsedS =/= []) andalso
                al_null(al_cdr(ParsedS)) andalso
                (al_nth(1, al_car(ParsedS)) =:= "a \"b")))
            end) of
                true -> "Self-test failed: xal-xif-sig-items did not escape quote in name";
                false -> case (not (al_truthy(xal_err_of(xal_xif_parse("XIF0\n"))) andalso
                    al_truthy(xal_err_of(xal_xif_parse("XIF1\nS broken\n"))) andalso
                    al_truthy(xal_err_of(xal_xif_parse("XIF1\nS f 1 (def g (x) nil)\n"))) andalso
                    al_truthy(xal_err_of(xal_xif_parse("XIF1\nS f 1 (def f (x) nil) (def h () nil)\n"))) andalso
                    al_truthy(xal_err_of(xal_xif_parse("XIF1\nM (def bogus () 1)\n"))) andalso
                    al_truthy(xal_err_of(xal_xif_parse("XIF1\nT bad\\q\n"))))) of
                    true -> "Self-test failed: malformed interface accepted";
                    false -> xal_binds(
                        ((k1(m1))(xal_iface_header_key("(struct pt (x i64))\n(def f ((a i64)) -> i64 (+ a 1))\n", "fh1")))((k2(m2))(xal_iface_header_key("; comment\n(struct pt (x i64))\n(def f ((a i64)) -> i64 (+ a 999))\n", "fh2")), (k3(m3))(xal_iface_header_key("(struct pt (x i64))\n(def f ((a i64)) -> f64 (+ a 1))\n", "fh3")), (k4(m4))(xal_iface_header_key("(def plain (x) (+ x 1))\n", "fh4")), (k5(m5))(xal_iface_header_key("(defmacro m (x) x)\n(def f ((a i64)) -> i64 a)\n", "fh5")), (k6(m6))(xal_iface_header_key("(def |f x| ((a i64)) -> i64 a)\n", "fh6"))),
                        case (not (al_truthy(m1) andalso al_truthy(m2) andalso (k1 =:= k2) andalso (not (k1 =:= "fh1")))) of
                            true -> "Self-test failed: xal-iface-header-key changed on body-only edit";
                            false -> case ((not al_truthy(m3)) orelse (k1 =:= k3)) of
                                true -> "Self-test failed: xal-iface-header-key missed return-type change";
                                false -> case al_truthy(m4) of
                                    true -> "Self-test failed: xal-iface-header-key false positive on untyped file";
                                    false -> case (not (al_truthy(m5) andalso (k5 =:= "fh5"))) of
                                        true -> "Self-test failed: xal-iface-header-key did not fail closed on defmacro";
                                        false -> case (not (al_truthy(m6) andalso (k6 =:= "fh6"))) of
                                            true -> "Self-test failed: xal-iface-header-key did not fail closed on |...|";
                                            false -> xal_run_self_test_t7_types()
                                        end
                                    end
                                end
                            end
                        end
                    )
                end
            end
        end
    end.

%% Wave-T15 Feature B: signature stubs carrying record types must follow the record grammar (keyword keys, one type
%% or `:opt` plus one type per field, no duplicate keys, `&open [r]` last, nested records too), and the
%% `(__xa_xif_feat "t15")` marker validates and is never treated as a duplicate across units.
xal_run_self_test_t15_records() ->
    case (not al_truthy(xal_xif_valid_stub_p(
        "f",
        "(def f ((c (record (:host str) (:t :opt i64) &open))) -> (record (:x result)) nil)"
    ))) of
        true -> "Self-test failed: xal-xif-valid-stub-p rejected a well-formed record stub";
        false -> case (not al_truthy(xal_xif_valid_stub_p("g", "(def (g r) ((c (!record (:a (record (:b i64))) &open r))) -> i64 nil)"))) of
            true -> "Self-test failed: xal-xif-valid-stub-p rejected a row-polymorphic nested record stub";
            false -> case (not (al_truthy(xal_xif_valid_stub_p("f", "(def f ((record i64)) -> i64 nil)")) andalso
                al_truthy(xal_xif_valid_stub_p("g", "(def g (record x) -> i64 nil)")))) of
                true -> "Self-test failed: xal-xif-valid-stub-p read a parameter named record as a record type";
                false -> case al_truthy(xal_xif_valid_stub_p("f", "(def f ((c (record (:a i64) &open t))) -> i64 nil)")) of
                    true -> "Self-test failed: xal-xif-valid-stub-p accepted t as a row variable";
                    false -> case al_truthy(xal_xif_valid_stub_p("f", "(def f ((c (record (:k)))) -> i64 nil)")) of
                        true -> "Self-test failed: xal-xif-valid-stub-p accepted the malformed record field (:k)";
                        false -> case al_truthy(xal_xif_valid_stub_p("f", "(def f ((c (record (:k i64) (:k str)))) -> i64 nil)")) of
                            true -> "Self-test failed: xal-xif-valid-stub-p accepted a duplicate record key";
                            false -> case al_truthy(xal_xif_valid_stub_p("f", "(def f ((c (record &open (:k i64)))) -> i64 nil)")) of
                                true -> "Self-test failed: xal-xif-valid-stub-p accepted a misplaced &open";
                                false -> case al_truthy(xal_xif_valid_stub_p("f", "(def f ((c (record (k i64)))) -> i64 nil)")) of
                                    true -> "Self-test failed: xal-xif-valid-stub-p accepted a non-keyword record key";
                                    false -> case al_truthy(xal_xif_valid_stub_p("f", "(def f ((c (list (record (:a (record (:b :maybe i64))))))) -> i64 nil)")) of
                                        true -> "Self-test failed: xal-xif-valid-stub-p accepted a malformed nested record";
                                        false -> case (not al_truthy(xal_xif_valid_meta_p("(__xa_xif_feat \"t15\")"))) of
                                            true -> "Self-test failed: xal-xif-valid-meta-p rejected the t15 feature marker";
                                            false -> case (not al_truthy(xal_xif_valid_meta_p("(__xa_xif_feat \"t18\")"))) of
                                                true -> "Self-test failed: xal-xif-valid-meta-p rejected the t18 feature marker";
                                                false -> case al_truthy(xal_xif_valid_meta_p("(__xa_xif_feat \"t99\")")) of
                                                    true -> "Self-test failed: xal-xif-valid-meta-p accepted an unknown feature marker";
                                                    false -> case (not al_null(xal_xif_meta_dup_key("(__xa_xif_feat \"t15\")"))) of
                                                        true -> "Self-test failed: the t15 feature marker got a duplicate-detection key";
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
    end.

%% Verify XIF1 stub validation, header-key invalidation, and XSG8 sig scanning for T7 effect-poly defs and new types.
xal_run_self_test_t7_types() ->
    StubOpt = "(def (option-map a b !e) ((o (Option a)) (f (fn (a) b !e))) -> (Option b) !e nil)",
    StubT7 = "(def (t7-fn !e) ((x (? i64)) (t (tuple i64 str)) (fut (future i64))) -> (? (tuple i64 str)) (!io !e) nil)",
    StubBadHdr = "(def (bad-fn 123) ((x i64)) -> i64 nil)",
    SrcEff1 = "(def (option-map a b !e) ((o (Option a)) (f (fn (a) b !e))) -> (Option b) !e (match o ((Some x) (Some (f x))) (None None)))\n",
    SrcEff2 = "(def (option-map a b !e) ((o (Option a)) (f (fn (a) b !e))) -> (Option b) !e (match o ((Some x) (Some (f x))) (None (None))))\n",
    SrcEff3 = "(def (option-map a b !e) ((o (Option a)) (f (fn (a) b !e))) -> (Option b) (!io !e) (match o ((Some x) (Some (f x))) (None None)))\n",
    SrcEff4 = "(def (option-map a b !e) ((o (Option a)) (f (fn (a) b (!io !e)))) -> (Option b) !e (match o ((Some x) (Some (f x))) (None None)))\n",
    SrcCap1 = "(def log-x ((x i64)) -> i64 !io x)\n",
    SrcCap2 = "(def log-x ((x i64)) -> i64 !net x)\n",
    SrcT7a = "(def f ((x (? i64)) (t (tuple i64 str)) (fut (future i64))) -> (? (tuple i64 str)) (if (null x) nil (vec (force fut) \"ok\")))\n",
    SrcT7b = "(def f ((x (? i64)) (t (tuple i64 str)) (fut (future i64))) -> (? (tuple i64 str)) nil)\n",
    SrcT7c = "(def f ((x (? str)) (t (tuple i64 str)) (fut (future i64))) -> (? (tuple i64 str)) nil)\n",
    SrcType1 = "(type OptInt (? i64))\n",
    SrcType2 = "(type OptInt (? str))\n",
    SigEff = xal_scan_sigs(SrcEff1),
    SigIoe = xal_scan_sigs(SrcEff3),
    SigRev = xal_scan_sigs("(def (rev-cap !e) ((f (fn () i64 (!e !net)))) -> i64 (!e !net) (f))\n"),
    SigMod = xal_scan_sigs("(module em (export om) (def (om a b !e) ((o (Option a)) (f (fn (a) b !e))) -> (Option b) (!io !e) o))\n"),
    DhT1 = al_at(xal_scan_sigs(SrcType1), 7),
    DhT2 = al_at(xal_scan_sigs(SrcType2), 7),
    case (not al_truthy(xal_xif_valid_stub_p("option-map", StubOpt))) of
        true -> "Self-test failed: xal-xif-valid-stub-p rejected effect-poly option-map stub";
        false -> case (not al_truthy(xal_xif_valid_stub_p("t7-fn", StubT7))) of
            true -> "Self-test failed: xal-xif-valid-stub-p rejected T7 (?/tuple/future/!e) stub";
            false -> case al_truthy(xal_xif_valid_stub_p("bad-fn", StubBadHdr)) of
                true -> "Self-test failed: xal-xif-valid-stub-p accepted non-symbol generic header";
                false -> case al_truthy(xal_xif_valid_stub_p("bad-dot", "(def (bad-dot a) (x) nil . tail)")) of
                    true -> "Self-test failed: xal-xif-valid-stub-p accepted improper stub list";
                    false -> case (not ((maps:get("option-map", al_at(SigEff, 0), nil) =:= 2) andalso
                        (not maps:is_key("option-map", al_at(SigEff, 9))) andalso
                        (maps:get("option-map", al_at(SigIoe, 0), nil) =:= 2) andalso
                        (maps:get("option-map", al_at(SigIoe, 9), nil) =:= 1) andalso
                        (maps:get("rev-cap", al_at(SigRev, 0), nil) =:= 1) andalso
                        (maps:get("rev-cap", al_at(SigRev, 9), nil) =:= 8) andalso
                        (maps:get("em/om", al_at(SigMod, 0), nil) =:= 2) andalso
                        (maps:get("em/om", al_at(SigMod, 9), nil) =:= 1) andalso
                        (al_len(al_at(xal_scan_sigs("(def (. a) (x) x)\n(def (g . b) (x) x)\n"), 0)) =:= 0))) of
                        true -> "Self-test failed: XSG8 scanner missed generic/effect-poly def arity, cap mask, or malformed header rejection";
                        false -> case (DhT1 =:= DhT2) of
                            true -> "Self-test failed: XSG8 decl hash missed (type ...) alias change";
                            false -> case (not (al_truthy(xal_unit_may_have_iface_p(SrcEff1)) andalso
                                al_truthy(xal_unit_may_have_iface_p(SrcT7a)) andalso
                                al_truthy(xal_unit_may_have_iface_p(SrcType1)) andalso
                                al_truthy(xal_unit_may_have_iface_p("(def f (x) !io (print x))\n")) andalso
                                al_truthy(xal_unit_may_have_iface_p("(def f (x) (!io !net) (print x))\n")) andalso
                                al_truthy(xal_unit_may_have_iface_p("(def f (x) (|!io|) (print x))\n")) andalso
                                al_truthy(xal_unit_may_have_iface_p("(def f (x) (\\!io) (print x))\n")) andalso
                                al_truthy(xal_unit_may_have_iface_p("(def f (x) (|!io| !net) (print x))\n")) andalso
                                (not al_truthy(xal_unit_may_have_iface_p("(def plain (x) (+ x 1))\n"))))) of
                                true -> "Self-test failed: xal-unit-may-have-iface-p regression on T7 forms";
                                false -> xal_binds(
                                    ((ke1(me1))(xal_iface_header_key(SrcEff1, "e1")))((ke2(me2))(xal_iface_header_key(SrcEff2, "e2")), (ke3(me3))(xal_iface_header_key(SrcEff3, "e3")), (ke4(me4))(xal_iface_header_key(SrcEff4, "e4")), (kc1(mc1))(xal_iface_header_key(SrcCap1, "c1")), (kc2(mc2))(xal_iface_header_key(SrcCap2, "c2")), (kt1(mt1))(xal_iface_header_key(SrcT7a, "t1")), (kt2(mt2))(xal_iface_header_key(SrcT7b, "t2")), (kt3(mt3))(xal_iface_header_key(SrcT7c, "t3"))),
                                    case (not (al_truthy(me1) andalso al_truthy(me2) andalso (ke1 =:= ke2) andalso (not (ke1 =:= "e1")))) of
                                        true -> "Self-test failed: xal-iface-header-key failed on effect-poly body-only edit";
                                        false -> case ((not al_truthy(me3)) orelse (ke1 =:= ke3)) of
                                            true -> "Self-test failed: xal-iface-header-key missed !e -> (!io !e) cap change";
                                            false -> case ((not al_truthy(me4)) orelse (ke1 =:= ke4)) of
                                                true -> "Self-test failed: xal-iface-header-key missed fn effect param change";
                                                false -> case ((not al_truthy(mc1)) orelse (not al_truthy(mc2)) orelse (kc1 =:= kc2)) of
                                                    true -> "Self-test failed: xal-iface-header-key missed !io -> !net cap change";
                                                    false -> case (not (al_truthy(mt1) andalso al_truthy(mt2) andalso (kt1 =:= kt2) andalso (not (kt1 =:= "t1")))) of
                                                        true -> "Self-test failed: xal-iface-header-key changed on (?/tuple/future) body-only edit";
                                                        false -> case ((not al_truthy(mt3)) orelse (kt1 =:= kt3)) of
                                                            true -> "Self-test failed: xal-iface-header-key missed (? i64) -> (? str) change";
                                                            false -> case xal_run_self_test_t15_records() of
                                                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                                _ ->
                                                                    xal_run_self_test_t7_multi_unit_eff()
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

%% Verify multi-unit XIF1/XSG8 propagation and !e -> (!io !e) header-key invalidation for effect-polymorphic apply-e.
xal_run_self_test_t7_multi_unit_eff() ->
    StubAe = "(def (apply-e !e) ((f (fn (i64) i64 !e)) (x i64)) -> i64 !e nil)",
    StubAeIo = "(def (apply-e !e) ((f (fn (i64) i64 !e)) (x i64)) -> i64 (!io !e) nil)",
    SrcU0E = "(def (apply-e !e) ((f (fn (i64) i64 !e)) (x i64)) -> i64 !e (f x))\n",
    SrcU0E2 = "(def (apply-e !e) ((f (fn (i64) i64 !e)) (x i64)) -> i64 !e (+ (f x) 1))\n",
    SrcU0Ioe = "(def (apply-e !e) ((f (fn (i64) i64 !e)) (x i64)) -> i64 (!io !e) (f x))\n",
    SrcU0NoretE = "(def (apply-e !e) ((f (fn (i64) i64 !e)) (x i64)) !e (f x))\n",
    SrcU0NoretIoe = "(def (apply-e !e) ((f (fn (i64) i64 !e)) (x i64)) (!io !e) (f x))\n",
    SrcU1 = "(def main () -> i64 !io (apply-e (lambda ((n i64)) -> i64 (+ n 1)) 41))\n",
    XifU0Txt = ("XIF1\nT apply-e\nS apply-e 2 " ++ StubAe ++ "\n"),
    SumU0E = xal_scan_summary(
        SrcU0E,
        al_len(SrcU0E),
        1,
        "1111111111111111111111111111111111111111111111111111111111111111"
    ),
    SumU0Ioe = xal_scan_summary(
        SrcU0Ioe,
        al_len(SrcU0Ioe),
        2,
        "2222222222222222222222222222222222222222222222222222222222222222"
    ),
    SumU1 = xal_scan_summary(
        SrcU1,
        al_len(SrcU1),
        1,
        "3333333333333333333333333333333333333333333333333333333333333333"
    ),
    CmU0E = xal_unpack_u64_map(al_at(SumU0E, 9)),
    CmU0Ioe = xal_unpack_u64_map(al_at(SumU0Ioe, 9)),
    {values, RecU0, Perr} = xal_xif_parse(XifU0Txt),
    case (al_truthy(Perr) orelse
        (not al_truthy(xal_xif_valid_stub_p("apply-e", StubAe))) orelse
        (not al_truthy(xal_xif_valid_stub_p("apply-e", StubAeIo)))) of
        true -> "Self-test failed: XIF1 rejected apply-e effect-poly stub";
        false ->
            Imap = al_put(al_put(#{}, 0, RecU0), 1, al_vec([nil, nil, nil])),
            Ictx = xal_xif_context(Imap, 2, #{}),
            XifForU1 = xal_xif_text_for(1, al_at(SumU1, 5), al_at(SumU1, 10), "", Ictx),
            xal_binds(
                ((ka1(ma1))(xal_iface_header_key(SrcU0E, "ae1")))((ka2(ma2))(xal_iface_header_key(SrcU0E2, "ae2")), (ka3(ma3))(xal_iface_header_key(SrcU0Ioe, "ae3")), (kn1(mn1))(xal_iface_header_key(SrcU0NoretE, "an1")), (kn2(mn2))(xal_iface_header_key(SrcU0NoretIoe, "an2"))),
                case (string_find(XifForU1, ("(xif-sig \"apply-e\" 2 " ++ StubAe ++ ")"), 0) < 0) of
                    true -> "Self-test failed: multi-unit XIF1 did not propagate apply-e effect-poly stub to caller unit";
                    false -> case (maps:is_key("apply-e", CmU0E) orelse
                        (not (maps:get("apply-e", CmU0Ioe, nil) =:= 1)) orelse
                        (al_at(SumU0E, 7) =:= al_at(SumU0Ioe, 7))) of
                        true -> "Self-test failed: XSG8 cmask or decl-hash missed apply-e !e -> (!io !e) change";
                        false -> case (not (al_truthy(ma1) andalso al_truthy(ma2) andalso (ka1 =:= ka2) andalso (not (ka1 =:= "ae1")))) of
                            true -> "Self-test failed: xal-iface-header-key changed on apply-e body-only edit";
                            false -> case ((not al_truthy(ma3)) orelse (ka1 =:= ka3)) of
                                true -> "Self-test failed: xal-iface-header-key missed apply-e !e -> (!io !e) invalidation";
                                false -> case ((not al_truthy(mn1)) orelse (not al_truthy(mn2)) orelse (kn1 =:= kn2)) of
                                    true -> "Self-test failed: xal-iface-header-key missed no-ret apply-e !e -> (!io !e) invalidation";
                                    false -> xal_run_self_test_w8_fixes()
                                end
                            end
                        end
                    end
                end
            )
    end.

%% Verify W8 linker fixes: string return type + !io cap scanning, sole-body !io/(!io) not misparsed as caps,
%% untyped (values ...) XIF1 trigger, bit-16 clo-ok verification, CAP_CHECKED high-bit rejection at the
%% XAO1, binary cchk, and link-check boundaries, the private-xao-v8 cache key bump, and the tc CLI flags.
xal_run_self_test_w8_fixes() ->
    SStr = xal_scan_sigs("(def f () -> \"i64\" !io (print 1))\n"),
    SSb1 = xal_scan_sigs("(def f (!io) !io)\n"),
    SSb2 = xal_scan_sigs("(def f () (!io))\n"),
    CmStr = al_at(SStr, 9),
    CmSb1 = al_at(SSb1, 9),
    CmSb2 = al_at(SSb2, 9),
    MvSrc = "(def get-p () (values 1 2))\n",
    BaseOpts = xal_default_cli_opts(),
    X6After = xal_xao6_cmd(["comp", "--call", "xa-compile-xao-air-x64", "--strict-types", "--arg", "u0"]),
    X6Notc = xal_xao6_cmd(["comp", "--call", "xa-compile-xao-a64", "--no-typecheck", "--arg", "u0"]),
    X6Before = xal_xao6_cmd(["comp", "--strict-types", "--call", "xa-compile-xao-air-x64", "--arg", "u0"]),
    X6ValSkip = xal_xao6_cmd(["comp", "--arg", "--call", "xa-compile-xao-air-x64"]),
    CchkOk = al_put(#{}, "noisy", 65537),
    CchkHi = al_put(#{}, "noisy", 131073),
    CchkHiClo = al_put(#{}, "noisy", 196609),
    CchkMid = al_put(#{}, "noisy", 1025),
    CchkBare = al_put(#{}, "noisy", 65536),
    CchkNeg = al_put(#{}, "noisy", -1),
    CexpIo = al_put(#{}, "noisy", al_cons(1, 1)),
    WantBad = "Link error: invalid CAP_CHECKED mask for noisy",
    BinOk = bytes_concat([bytes_u32(5), "noisy", bytes_u32(65537), bytes_u32(0)]),
    BinHi17 = bytes_concat([bytes_u32(5), "noisy", bytes_u32(131073), bytes_u32(0)]),
    BinHi63 = bytes_concat([bytes_u32(5), "noisy", bytes_u32(1), bytes_u32(2147483648)]),
    BinShort = bytes_concat([bytes_u32(5), "noisy", bytes_u32(65537)]),
    Xao1Hi = "XAO1 o_hi_\nINIT NONE\nTEXT_LEN 1\nTEXT_HEX c3\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nCAP_CHECKED noisy 131073\nEND\n",
    KeyV7 = xal_hash16_multi(["private-xao-v7", "x86_64-linux", sha256("same")]),
    KeyV8 = xal_compiler_cache_key("x86_64-linux", "same"),
    KeyStrict = xal_compiler_cache_key_tc("x86_64-linux", "strict", "same"),
    KeyNotc = xal_compiler_cache_key_tc("x86_64-linux", "notc", "same"),
    xal_binds(
        ((kmv(mmv))(xal_iface_header_key(MvSrc, "mv1")))((op1(e1))(xal_parse_cli(["--strict-types"], BaseOpts)), (op2(e2))(xal_parse_cli(["--strict-types", "--no-typecheck"], BaseOpts)), (op3(e3))(xal_parse_cli(["--no-typecheck"], BaseOpts)), (a__op4(e4))(xal_parse_cli(["--no-typecheck", "--strict-types"], BaseOpts)), (a__xo('e-xao1-hi'))(xal_parse_xao1(Xao1Hi))),
        case (not (maps:get("f", CmStr, nil) =:= 1)) of
            true -> "Self-test failed: XSG8 missed !io after string literal return type";
            false -> case (maps:is_key("f", CmSb1) orelse maps:is_key("f", CmSb2)) of
                true -> "Self-test failed: XSG8 misparsed sole-body !io or (!io) as capability clause";
                false -> case ((not al_truthy(xal_unit_may_have_iface_p(MvSrc))) orelse
                    (not al_truthy(mmv)) orelse
                    (not (kmv =:= "mv1"))) of
                    true -> "Self-test failed: untyped (values ...) must trigger XIF1 extraction";
                    false -> case (not al_null(xal_check_one_cap(clo, "noisy", 0, nil, CchkOk, CexpIo, #{}))) of
                        true -> "Self-test failed: bit-16 clo-ok flag in obj-cchk must allow verified effect-poly closure pass";
                        false -> case ((not (xal_check_one_cap(clo, "noisy", 0, nil, CchkHi, CexpIo, #{}) =:= WantBad)) orelse
                            (not (xal_check_one_cap(clo, "noisy", 0, nil, CchkHiClo, CexpIo, #{}) =:= WantBad)) orelse
                            (not (xal_check_one_cap(fn, "noisy", 0, nil, CchkMid, CexpIo, #{}) =:= WantBad)) orelse
                            (not (xal_check_one_cap(clo, "noisy", 0, nil, CchkBare, CexpIo, #{}) =:= WantBad)) orelse
                            (not (xal_check_one_cap(fn, "noisy", 1, nil, CchkNeg, CexpIo, #{}) =:= WantBad))) of
                            true -> "Self-test failed: xal-check-one-cap did not reject unvalidated CAP_CHECKED bits";
                            false -> case ('e-xao1-hi' =:= nil orelse 'e-xao1-hi' =:= []) of
                                true -> "Self-test failed: xal-parse-xao1 did not reject high-bit CAP_CHECKED";
                                false -> case ((not al_truthy(xal_validate_cchk_bin(BinOk, 0, al_len(BinOk)))) orelse
                                    al_truthy(xal_validate_cchk_bin(BinHi17, 0, al_len(BinHi17))) orelse
                                    al_truthy(xal_validate_cchk_bin(BinHi63, 0, al_len(BinHi63))) orelse
                                    al_truthy(xal_validate_cchk_bin(BinShort, 0, al_len(BinShort)))) of
                                    true -> "Self-test failed: xal-validate-cchk-bin did not reject high-bit, u64-hi, or truncated CAP_CHECKED";
                                    false -> case ((KeyV8 =:= KeyV7) orelse
                                        (KeyV8 =:= KeyStrict) orelse
                                        (KeyV8 =:= KeyNotc) orelse
                                        (KeyStrict =:= KeyNotc)) of
                                        true -> "Self-test failed: private-xao-v8 cache key did not invalidate v7 or isolate tc-mode";
                                        false -> case ((not (X6After =:= ["comp", "--call", "xa-compile-xao7-air-x64", "--strict-types", "--arg", "u0"])) orelse
                                            (not (X6Notc =:= ["comp", "--call", "xa-compile-xao7-a64", "--no-typecheck", "--arg", "u0"])) orelse
                                            (not (X6Before =:= ["comp", "--strict-types", "--call", "xa-compile-xao7-air-x64", "--arg", "u0"])) orelse
                                            (not (X6ValSkip =:= nil orelse X6ValSkip =:= []))) of
                                            true -> "Self-test failed: xal-xao6-cmd did not preserve XAO7 fast path with tc flags";
                                            false -> case (al_truthy(e1) orelse
                                                (not (al_at(op1, 9) =:= "strict")) orelse
                                                al_truthy(e3) orelse
                                                (not (al_at(op3, 9) =:= "notc"))) of
                                                true -> "Self-test failed: xal-parse-cli did not accept --strict-types / --no-typecheck";
                                                false -> case ((e2 =:= nil orelse e2 =:= []) orelse (e4 =:= nil orelse e4 =:= [])) of
                                                    true -> "Self-test failed: xal-parse-cli did not reject --strict-types with --no-typecheck";
                                                    false -> xal_run_self_test_t9a_types()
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
    ).

%% Verify XIF1 stub validation/serialization, XSG8 arity scanning, and header-key invalidation for the Wave-T9A
%% surface types: typed &rest binders, typed actors (pid M), and closed unions (or T1 T2 ...).
xal_run_self_test_t9a_types() ->
    StubRest = "(def rest-sum ((a i64) &rest (xs (list i64))) -> i64 nil)",
    StubBare = "(def bare-rest (a &rest xs) nil)",
    StubPid = "(def ping ((p (pid Msg)) (x (or i64 str))) -> (pid Msg) nil)",
    StubUnion = "(def pick ((x (? (or i64 str)))) -> (or i64 str (list i64)) nil)",
    MetaUnion = "(__xa_type_meta \"u\" 0 nil (or i64 str))",
    SrcRest = "(def rest-sum ((a i64) &rest (xs (list i64))) -> i64 (+ a (len xs)))\n",
    SrcRest2 = "(def rest-sum ((a i64) &rest (xs (list i64))) -> i64 (+ a (len xs) 1))\n",
    SrcRest3 = "(def rest-sum ((a i64) &rest (xs (list str))) -> i64 (+ a (len xs)))\n",
    SrcBare = "(def bare-rest (a &rest xs) (list a xs))\n",
    SrcBare2 = "(def bare-rest (a b) (list a b))\n",
    SrcUnion = "(def pick ((x (or i64 str))) -> (or i64 str) x)\n",
    SrcUnion2 = "(def pick ((x (or i64 sym))) -> (or i64 str) x)\n",
    SrcPid = "(def ping ((p (pid i64))) -> (pid i64) p)\n",
    SrcPid2 = "(def ping ((p (pid str))) -> (pid i64) p)\n",
    XifTxt = ("XIF1\nT rest-sum ping pick\n" ++ "M " ++ MetaUnion ++ "\n" ++ "S rest-sum 2 " ++ StubRest ++ "\n" ++ "S ping 2 " ++ StubPid ++ "\n" ++ "S pick 1 " ++ StubUnion ++ "\n"),
    DfRest = al_at(xal_scan_sigs(SrcRest), 0),
    DfBare = al_at(xal_scan_sigs(SrcBare), 0),
    DfPid = al_at(xal_scan_sigs(SrcPid), 0),
    DfUnion = al_at(xal_scan_sigs(SrcUnion), 0),
    {values, Rec, Perr} = xal_xif_parse(XifTxt),
    case al_truthy(Perr) of
        true -> ("Self-test failed: T9A interface parse: " ++ Perr);
        false -> case (not (al_truthy(xal_xif_valid_stub_p("rest-sum", StubRest)) andalso
            al_truthy(xal_xif_valid_stub_p("bare-rest", StubBare)) andalso
            al_truthy(xal_xif_valid_stub_p("ping", StubPid)) andalso
            al_truthy(xal_xif_valid_stub_p("pick", StubUnion)) andalso
            al_truthy(xal_xif_valid_meta_p(MetaUnion)))) of
            true -> "Self-test failed: XIF1 rejected a T9A typed &rest / bare &rest / (pid M) / (or ...) stub";
            false -> case (not ((xal_list_len(al_at(Rec, 2)) =:= 3) andalso
                (al_at(al_car(al_at(Rec, 2)), 0) =:= "rest-sum") andalso
                (al_at(al_car(al_at(Rec, 2)), 1) =:= 2) andalso
                (al_at(al_car(al_at(Rec, 2)), 2) =:= StubRest))) of
                true -> "Self-test failed: XIF1 did not round-trip the T9A typed &rest stub";
                false -> case (not (al_map_get_or(DfRest, "rest-sum", -1) =:= 2)) of
                    true -> "Self-test failed: XSG8 sig scan counted the &rest marker as a parameter";
                    false -> case (not (al_map_get_or(DfBare, "bare-rest", -1) =:= 2)) of
                        true -> "Self-test failed: XSG8 sig scan miscounted a bare &rest parameter list";
                        false -> case (not ((al_map_get_or(DfPid, "ping", -1) =:= 1) andalso (al_map_get_or(DfUnion, "pick", -1) =:= 1))) of
                            true -> "Self-test failed: XSG8 sig scan miscounted (pid M) / (or ...) parameters";
                            false -> xal_binds(
                                ((kr1(mr1))(xal_iface_header_key(SrcRest, "r1")))((kr2(mr2))(xal_iface_header_key(SrcRest2, "r2")), (kr3(mr3))(xal_iface_header_key(SrcRest3, "r3")), (kb1(mb1))(xal_iface_header_key(SrcBare, "b1")), (kb2(mb2))(xal_iface_header_key(SrcBare2, "b2")), (ku1(mu1))(xal_iface_header_key(SrcUnion, "u1")), (ku2(mu2))(xal_iface_header_key(SrcUnion2, "u2")), (kp1(mp1))(xal_iface_header_key(SrcPid, "p1")), (kp2(mp2))(xal_iface_header_key(SrcPid2, "p2"))),
                                case (not (al_truthy(mr1) andalso al_truthy(mr2) andalso (kr1 =:= kr2) andalso (not (kr1 =:= "r1")))) of
                                    true -> "Self-test failed: xal-iface-header-key changed on a typed &rest body-only edit";
                                    false -> case ((not al_truthy(mr3)) orelse (kr1 =:= kr3)) of
                                        true -> "Self-test failed: xal-iface-header-key missed &rest (list i64) -> (list str) change";
                                        false -> case (not al_truthy(mb1)) of
                                            true -> "Self-test failed: xal-iface-header-key treated a bare &rest unit as interface-free";
                                            false -> case (kb1 =:= kb2) of
                                                true -> "Self-test failed: xal-iface-header-key missed bare (a &rest xs) -> (a b) change";
                                                false -> case ((not al_truthy(mu1)) orelse (not al_truthy(mu2)) orelse (ku1 =:= ku2)) of
                                                    true -> "Self-test failed: xal-iface-header-key missed (or i64 str) -> (or i64 sym) change";
                                                    false -> case ((not al_truthy(mp1)) orelse (not al_truthy(mp2)) orelse (kp1 =:= kp2)) of
                                                        true -> "Self-test failed: xal-iface-header-key missed (pid i64) -> (pid str) change";
                                                        false -> xal_run_self_test_t9b_types()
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
    end.

%% Verify XIF1 stub validation/serialization, XSG8 arity and uniqueness scanning, and header-key invalidation for the
%% Wave-T9B surface types: effect-parameterized struct/data/type headers and length-indexed vectors, plus a
%% real cross-unit `(type (Handler !e) ...)` alias pulled through the XIF closure by a sibling stub.
xal_run_self_test_t9b_types() ->
    StubEff = "(def (route !e) ((r (Router !e)) (x i64)) -> (Router !e) nil)",
    StubVecn = "(def lanes ((v (f64-vec 4)) (w (vec i64 3))) -> (u8-vec 2) nil)",
    StubUvecn = "(def mut ((v (!f64-vec 4)) (w (!vec i64 3))) -> (!u8-vec 2) nil)",
    MetaEff = "(__xa_type_meta \"handler\" 1 (\"!e\") (fn (i64) i64 !e))",
    MetaEffBad = "(__xa_type_meta \"handler\" 1 (fn (i64) i64 !e) nil)",
    MetaStruct = "(__xa_struct_meta \"router\" 1 ((h (fn (i64) i64 !e))))",
    SrcEff = "(def (route !e) ((r (Router !e)) (x i64)) -> (Router !e) !e r)\n",
    SrcEff2 = "(def (route !e) ((r (Router !io)) (x i64)) -> (Router !e) !e r)\n",
    SrcVecn = "(def lanes ((v (f64-vec 4)) (w (vec i64 3))) -> i64 (f64-vec-len v))\n",
    SrcVecn2 = "(def lanes ((v (f64-vec 8)) (w (vec i64 3))) -> i64 (f64-vec-len v))\n",
    SrcVecn3 = "(def lanes ((v (f64-vec 4)) (w (vec i64 3))) -> i64 (fx+ 1 (f64-vec-len v)))\n",
    SrcUvecn = "(def mut ((v (!f64-vec 4)) (x i64)) -> i64 (f64-vec-len v))\n",
    SrcStruct = "(struct (Router !e) (h (fn (i64) i64 !e)))\n",
    SrcStruct2 = "(struct (Router !e) (h (fn (i64) i64 !e)) (nm str))\n",
    XifTxt = ("XIF1\nT route lanes mut\n" ++ "M " ++ MetaEff ++ "\n" ++ "M " ++ MetaStruct ++ "\n" ++ "S route 2 " ++ StubEff ++ "\n" ++ "S lanes 2 " ++ StubVecn ++ "\n" ++ "S mut 2 " ++ StubUvecn ++ "\n"),
    DfEff = al_at(xal_scan_sigs(SrcEff), 0),
    DfVecn = al_at(xal_scan_sigs(SrcVecn), 0),
    ImapH = al_put(al_put(al_put(#{}, 0, al_vec([["handler"], [MetaEff], nil])), 1, al_vec([
    nil,
    nil,
    [al_vec(["use-h", 2, "(def (use-h !e) ((f (Handler !e)) (x i64)) -> i64 !e nil)"])]
])), 2, al_vec([nil, nil, nil])),
    IctxH = xal_xif_context(ImapH, 3, #{}),
    TxtH = xal_xif_text_for(2, bytes_concat([bytes_u32(5), "use-h"]), "", "", IctxH),
    UqUvecn = al_at(xal_scan_sigs(SrcUvecn), 8),
    {values, Rec, Perr} = xal_xif_parse(XifTxt),
    case al_truthy(Perr) of
        true -> ("Self-test failed: T9B interface parse: " ++ Perr);
        false -> case (not (al_truthy(xal_xif_valid_stub_p("route", StubEff)) andalso
            al_truthy(xal_xif_valid_stub_p("lanes", StubVecn)) andalso
            al_truthy(xal_xif_valid_stub_p("mut", StubUvecn)) andalso
            al_truthy(xal_xif_valid_meta_p(MetaEff)) andalso
            al_truthy(xal_xif_valid_meta_p(MetaStruct)))) of
            true -> "Self-test failed: XIF1 rejected a T9B effect-parameterized / length-indexed stub or meta";
            false -> case al_truthy(xal_xif_valid_meta_p(MetaEffBad)) of
                true -> "Self-test failed: XIF1 accepted a __xa_type_meta with tparams and target swapped";
                false -> case ((string_find(TxtH, ("(xif-meta " ++ (MetaEff ++ ")")), 0) < 0) orelse
                    (string_find(TxtH, "(xif-sig \"use-h\" 2 ", 0) < 0)) of
                    true -> "Self-test failed: XIF closure did not pull the cross-unit (type (Handler !e) ...) alias meta";
                    false -> case (not ((xal_list_len(al_at(Rec, 2)) =:= 3) andalso
                        (al_at(al_car(al_at(Rec, 2)), 0) =:= "route") andalso
                        (al_at(al_car(al_at(Rec, 2)), 1) =:= 2) andalso
                        (al_at(al_car(al_at(Rec, 2)), 2) =:= StubEff))) of
                        true -> "Self-test failed: XIF1 did not round-trip the T9B effect-parameterized stub";
                        false -> case (not ((al_map_get_or(DfEff, "route", -1) =:= 2) andalso (al_map_get_or(DfVecn, "lanes", -1) =:= 2))) of
                            true -> "Self-test failed: XSG8 sig scan miscounted (Router !e) / (f64-vec N) parameters";
                            false -> case (not (al_map_get_or(UqUvecn, "mut", -1) =:= 1)) of
                                true -> "Self-test failed: XSG8 sig scan lost the unique mask of a (!f64-vec N) parameter";
                                false -> xal_binds(
                                    ((ke1(me1))(xal_iface_header_key(SrcEff, "e1")))((ke2(me2))(xal_iface_header_key(SrcEff2, "e2")), (kv1(mv1))(xal_iface_header_key(SrcVecn, "v1")), (kv2(mv2))(xal_iface_header_key(SrcVecn2, "v2")), (kv3(mv3))(xal_iface_header_key(SrcVecn3, "v3")), (ks1(ms1))(xal_iface_header_key(SrcStruct, "s1")), (ks2(ms2))(xal_iface_header_key(SrcStruct2, "s2"))),
                                    case ((not al_truthy(me1)) orelse (not al_truthy(me2)) orelse (ke1 =:= ke2)) of
                                        true -> "Self-test failed: xal-iface-header-key missed (Router !e) -> (Router !io) change";
                                        false -> case ((not al_truthy(mv1)) orelse (not al_truthy(mv2)) orelse (kv1 =:= kv2)) of
                                            true -> "Self-test failed: xal-iface-header-key missed (f64-vec 4) -> (f64-vec 8) change";
                                            false -> case (not (al_truthy(mv3) andalso (kv1 =:= kv3) andalso (not (kv1 =:= "v1")))) of
                                                true -> "Self-test failed: xal-iface-header-key changed on a length-indexed body-only edit";
                                                false -> case (not al_truthy(ms1)) of
                                                    true -> "Self-test failed: xal-iface-header-key treated an (struct (Name !e) ...) unit as interface-free";
                                                    false -> case ((not al_truthy(ms2)) orelse (ks1 =:= ks2)) of
                                                        true -> "Self-test failed: xal-iface-header-key missed an effect-parameterized struct field change";
                                                        false -> xal_run_self_test_t9c_types()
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

%% Verify Wave-T9C linking support: XIF1 validation of trait/impl metadata and trait-constrained generic stubs,
%% cross-unit duplicate-impl detection that still allows one trait to be implemented for several types, and XSG8
%% scanning that keeps impl method clauses out of a unit's top-level definition table.
xal_run_self_test_t9c_types() ->
    StubCon = "(def (max-of (a Ord) (b Show) !e) ((x a) (y a) (tag b)) -> a nil)",
    StubBad = "(def (max-of (a Ord) 5) ((x a) (y a)) -> a nil)",
    MetaTrait = "(__xa_trait_meta \"ord\" \"Ord\" \"a\" ((\"cmp\" ((\"x\" a) (\"y\" a)) i64 nil)))",
    MetaImplI64 = "(__xa_impl_meta \"ord\" \"i64\" ((\"cmp\" \"__xat_impl_ord_i64_cmp\")))",
    MetaImplStr = "(__xa_impl_meta \"ord\" \"str\" ((\"cmp\" \"__xat_impl_ord_str_cmp\")))",
    MetaTraitBad = "(__xa_trait_meta \"ord\" \"Ord\" \"a\" ())",
    MetaImplBad = "(__xa_impl_meta \"ord\" 5 ((\"cmp\" \"__xat_impl_ord_i64_cmp\")))",
    MetaTraitOld = "(__xa_trait_meta \"ord\" \"a\" ((\"cmp\" 2)))",
    MetaImplOld = "(__xa_impl_meta \"ord\" \"i64\" (\"cmp\"))",
    MetaTraitNoret = "(__xa_trait_meta \"ord\" \"Ord\" \"a\" ((\"cmp\" ((\"x\" a)) nil nil)))",
    MetaImplDotted = "(__xa_impl_meta \"ord\" \"i64\" ((\"cmp\" . \"__xat_impl_ord_i64_cmp\")))",
    MetaTraitCtr = "(__xa_trait_meta \"pos\" \"Pos\" \"a\" ((\"bump\" ((\"x\" a)) i64 nil ((ensures (>= result 50))))))",
    MetaTraitCtrBad = "(__xa_trait_meta \"pos\" \"Pos\" \"a\" ((\"bump\" ((\"x\" a)) i64 nil (bogus))))",
    MetaTraitPtx = "(__xa_trait_meta \"evil\" \"Evil\" \"a\" ((\"pt-x\" ((\"v\" a)) i64 nil)))",
    ImapHij = al_put(al_put(#{}, 0, al_vec([["evil", "pt-x"], [MetaTraitPtx], nil])), 1, al_vec([["pt", "pt-x"], nil, [al_vec(["pt-x", 1, "(def pt-x ((v pt)) -> i64 nil)"])]])),
    ImapNohij = al_put(al_put(#{}, 0, al_vec([["evil", "pt-x"], [MetaTraitPtx], nil])), 1, al_vec([["pt"], nil, [al_vec(["pt-y", 1, "(def pt-y ((v pt)) -> i64 nil)"])]])),
    SrcT9c = ("(trait (Ord a) (cmp ((x a) (y a)) -> i64))\n" ++ "(impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 (if (< x y) -1 1)))\n" ++ "(def (max-of (a Ord)) ((x a) (y a)) -> a (if (> (cmp x y) 0) x y))\n"),
    SrcT9c2 = ("(trait (Ord a) (cmp ((x a) (y a)) -> str))\n" ++ "(impl (Ord i64) (def cmp ((x i64) (y i64)) -> str \"x\"))\n" ++ "(def (max-of (a Ord)) ((x a) (y a)) -> a (if (> (len (cmp x y)) 0) x y))\n"),
    SigT9c = xal_scan_sigs(SrcT9c),
    DfT9c = al_at(SigT9c, 0),
    Paths = ["u0.aln", "u1.aln"],
    ImapDup = al_put(al_put(#{}, 0, al_vec([["ord"], [MetaTrait, MetaImplI64], nil])), 1, al_vec([["ord"], [MetaImplI64], nil])),
    ImapOk = al_put(al_put(#{}, 0, al_vec([["ord"], [MetaTrait, MetaImplI64], nil])), 1, al_vec([["ord"], [MetaImplStr], nil])),
    XifTxt = ("XIF1\nT ord cmp max-of\n" ++ "M " ++ MetaTrait ++ "\n" ++ "M " ++ MetaImplI64 ++ "\n" ++ "S max-of 3 " ++ StubCon ++ "\n"),
    {values, Rec, Perr} = xal_xif_parse(XifTxt),
    case al_truthy(Perr) of
        true -> ("Self-test failed: T9C interface parse: " ++ Perr);
        false -> case (not (al_truthy(xal_xif_valid_meta_p(MetaTrait)) andalso
            al_truthy(xal_xif_valid_meta_p(MetaImplI64)) andalso
            al_truthy(xal_xif_valid_stub_p("max-of", StubCon)))) of
            true -> "Self-test failed: XIF1 rejected a T9C trait/impl meta or trait-constrained generic stub";
            false -> case (al_truthy(xal_xif_valid_meta_p(MetaTraitBad)) orelse
                al_truthy(xal_xif_valid_meta_p(MetaImplBad)) orelse
                al_truthy(xal_xif_valid_meta_p(MetaTraitOld)) orelse
                al_truthy(xal_xif_valid_meta_p(MetaImplOld)) orelse
                al_truthy(xal_xif_valid_meta_p(MetaTraitNoret)) orelse
                al_truthy(xal_xif_valid_meta_p(MetaImplDotted))) of
                true -> "Self-test failed: XIF1 accepted a malformed T9C trait/impl meta";
                false -> case al_truthy(xal_xif_valid_stub_p("max-of", StubBad)) of
                    true -> "Self-test failed: XIF1 accepted a constrained generic header with a non-symbol constraint entry";
                    false -> case (not al_truthy(xal_xif_valid_meta_p(MetaTraitCtr))) of
                        true -> "Self-test failed: XIF1 rejected a T9C trait meta carrying method contracts";
                        false -> case al_truthy(xal_xif_valid_meta_p(MetaTraitCtrBad)) of
                            true -> "Self-test failed: XIF1 accepted a T9C trait meta with a malformed contract slot";
                            false -> case al_null(xal_xif_trait_collide_check(ImapHij, nil, 2, Paths, #{})) of
                                true -> "Self-test failed: linker accepted a trait method named like a sibling unit's struct accessor";
                                false -> case (not al_null(xal_xif_trait_collide_check(ImapNohij, nil, 2, Paths, #{}))) of
                                    true -> "Self-test failed: linker rejected a trait method that collides with nothing";
                                    false -> case al_null(xal_xif_trait_collide_check(ImapNohij, nil, 2, Paths, al_put(#{}, "pt-x", 1))) of
                                        true -> "Self-test failed: linker accepted a trait method named like a user macro";
                                        false -> case (not (xal_src_macro_names("#!/usr/bin/env alien-run\n(defmacro twice (e) e)\n(def f () 1)\n") =:= ["twice"])) of
                                            true -> "Self-test failed: linker missed a top-level defmacro name";
                                            false -> case (not (xal_src_macro_names("(DEFMACRO twice (e) e)\n") =:= ["twice"])) of
                                                true -> "Self-test failed: linker missed an uppercase top-level DEFMACRO name";
                                                false -> case (not (xal_src_macro_names("(|de\\fmacro| twice (e) e)\n") =:= ["twice"])) of
                                                    true -> "Self-test failed: linker missed a pipe-escaped top-level defmacro name";
                                                    false -> case al_null(xal_xif_trait_collide_check(
                                                        ImapNohij,
                                                        nil,
                                                        2,
                                                        Paths,
                                                        xal_prelude_macro_owners("(xao-pre-item 1 (defmacro pt-x (x) x))\n", 2, #{})
                                                    )) of
                                                        true -> "Self-test failed: linker accepted a trait method named like a prelude wave-generated macro";
                                                        false -> case (not (xal_parse_xme_meta(";; xao-xme-meta: ((\"bar\" \"m1\") (\"baz\"))\n(def main () 1)\n") =:= [["bar", "m1"] | ["baz"]])) of
                                                            true -> "Self-test failed: linker misparsed a valid xao-xme-meta header";
                                                            false -> case (not al_null(xal_parse_xme_meta("(def main () 1)\n"))) of
                                                                true -> "Self-test failed: linker accepted an .xme payload missing xao-xme-meta";
                                                                false -> case (not al_null(xal_parse_xme_meta(";; xao-xme-meta: ((123) ())\n(def main () 1)\n"))) of
                                                                    true -> "Self-test failed: linker accepted a malformed xao-xme-meta header";
                                                                    false -> case al_null(xal_xif_trait_collide_check_with(ImapNohij, nil, 2, Paths, #{}, al_put(#{}, "pt-x", 1), #{})) of
                                                                        true -> "Self-test failed: linker accepted a trait method named like an unqualified import";
                                                                        false -> case al_null(xal_xif_trait_collide_check_with(
                                                                            ImapNohij,
                                                                            nil,
                                                                            2,
                                                                            Paths,
                                                                            #{},
                                                                            #{},
                                                                            xal_unit_scope_owners(
                                                                                al_at(al_try_parse_lisp("(module mc (export f) (import mb) (def f () (pt-x 1)))"), 1),
                                                                                al_put(#{}, "mb", ["pt-x"]),
                                                                                1,
                                                                                #{}
                                                                            )
                                                                        )) of
                                                                            true -> "Self-test failed: linker accepted a trait method named like a module-scope import its module calls";
                                                                            false -> case (not al_null(xal_xif_trait_collide_check_with(
                                                                                ImapNohij,
                                                                                nil,
                                                                                2,
                                                                                Paths,
                                                                                #{},
                                                                                #{},
                                                                                xal_unit_scope_owners(
                                                                                    al_at(al_try_parse_lisp("(module mc (export f) (import mb :as b) (def- pt-y () 0) (def f () (b/pt-x 1)))"), 1),
                                                                                    al_put(#{}, "mb", ["pt-x"]),
                                                                                    1,
                                                                                    #{}
                                                                                )
                                                                            ))) of
                                                                                true -> "Self-test failed: linker rejected a qualified module import or an uncalled module definition";
                                                                                false -> case (not (xal_src_unqual_import_names(
                                                                                    "(IMPORT mb)\n(import mc :as c)\n(import md :only (qux))\n",
                                                                                    al_put(al_put(#{}, "mb", ["bar"]), "mc", ["baz"])
                                                                                ) =:= ["qux", "bar"])) of
                                                                                    true -> "Self-test failed: linker miscollected unqualified import names from source";
                                                                                    false -> case (not ((xal_list_len(al_at(Rec, 2)) =:= 1) andalso
                                                                                        (al_at(al_car(al_at(Rec, 2)), 0) =:= "max-of") andalso
                                                                                        (al_at(al_car(al_at(Rec, 2)), 2) =:= StubCon))) of
                                                                                        true -> "Self-test failed: XIF1 did not round-trip the T9C trait-constrained generic stub";
                                                                                        false -> case (not (al_map_get_or(DfT9c, "max-of", -1) =:= 2)) of
                                                                                            true -> "Self-test failed: XSG8 sig scan miscounted a trait-constrained generic def";
                                                                                            false -> case maps:is_key("cmp", DfT9c) of
                                                                                                true -> "Self-test failed: XSG8 sig scan exported an impl method clause as a top-level definition";
                                                                                                false -> case al_null(xal_xif_dup_check(0, 2, ImapDup, Paths, #{})) of
                                                                                                    true -> "Self-test failed: linker accepted the same (trait, type) impl from two units";
                                                                                                    false -> case (not al_null(xal_xif_dup_check(0, 2, ImapOk, Paths, #{}))) of
                                                                                                        true -> "Self-test failed: linker rejected one trait implemented for two different types";
                                                                                                        false -> {values, K1, M1} = xal_iface_header_key(SrcT9c, "c1"),
                                                                                                        {values, K2, M2} = xal_iface_header_key(SrcT9c2, "c2"),
                                                                                                        case (not al_truthy(M1)) of
                                                                                                            true -> "Self-test failed: xal-iface-header-key treated a (trait ...) unit as interface-free";
                                                                                                            false -> case ((not al_truthy(M2)) orelse (K1 =:= K2)) of
                                                                                                                true -> "Self-test failed: xal-iface-header-key missed a trait method signature change";
                                                                                                                false -> xal_run_self_test_t11_types()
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

%% Verify Wave-T11 linking support: `int`/`num` primitive types survive an XIF1 stub round trip, a
%% `__xa_trait_meta` may carry the `:super` supertrait slot and a default-method marker on a method entry, a
%% `__xa_impl_meta` may carry the constraint slot of a parameterized `(impl ((a Ord)) (Ord (list a)) ...)`, and
%% XSG8 scanning keeps both an impl method clause and a trait's default method out of the top-level table.
xal_run_self_test_t11_types() ->
    StubInt = "(def t11-f ((x int) (y num)) -> int nil)",
    StubIntOr = "(def t11-g ((x (or int str)) (y (? num))) -> (or int f64) nil)",
    MetaSuper = ("(__xa_trait_meta \"ord\" \"Ord\" \"a\" " ++ "((\"cmp\" ((\"x\" a) (\"y\" a)) int nil) " ++ "(\"lt\" ((\"x\" a) (\"y\" a)) bool nil nil t)) (\"eq\"))"),
    MetaSuperBad = ("(__xa_trait_meta \"ord\" \"Ord\" \"a\" " ++ "((\"cmp\" ((\"x\" a) (\"y\" a)) int nil)) (5))"),
    MetaSuperDotted = ("(__xa_trait_meta \"ord\" \"Ord\" \"a\" " ++ "((\"cmp\" ((\"x\" a) (\"y\" a)) int nil)) . \"eq\")"),
    MetaImplCon = ("(__xa_impl_meta \"ord\" \"list\" " ++ "((\"cmp\" \"__xat_impl_ord_list_cmp\")) ((\"a\" \"ord\")))"),
    MetaImplConBad = ("(__xa_impl_meta \"ord\" \"list\" " ++ "((\"cmp\" \"__xat_impl_ord_list_cmp\")) ((\"a\")))"),
    MetaMethodOver = ("(__xa_trait_meta \"ord\" \"Ord\" \"a\" " ++ "((\"cmp\" ((\"x\" a) (\"y\" a)) int nil nil t 9)))"),
    SrcT11 = ("(trait (Ord a) :super (Eq a)\n" ++ "  (cmp ((x a) (y a)) -> int)\n" ++ "  (def lt ((x a) (y a)) -> bool (fx< (cmp x y) 0)))\n" ++ "(impl (Ord int) (def cmp ((x int) (y int)) -> int (fx- x y)))\n" ++ "(impl ((a Ord)) (Ord (list a))\n" ++ "  (def cmp ((x (list a)) (y (list a))) -> int 0))\n" ++ "(def (t11-max (a Ord)) ((x a) (y a)) -> a (if (> (cmp x y) 0) x y))\n"),
    SigT11 = xal_scan_sigs(SrcT11),
    DfT11 = al_at(SigT11, 0),
    XifT11 = ("XIF1\nT ord eq cmp lt t11-max\n" ++ "M " ++ MetaSuper ++ "\n" ++ "M " ++ MetaImplCon ++ "\n" ++ "S t11-f 2 " ++ StubInt ++ "\n"),
    {values, Rec, Perr} = xal_xif_parse(XifT11),
    case al_truthy(Perr) of
        true -> ("Self-test failed: T11 interface parse: " ++ Perr);
        false -> case (not (al_truthy(xal_xif_valid_stub_p("t11-f", StubInt)) andalso
            al_truthy(xal_xif_valid_stub_p("t11-g", StubIntOr)))) of
            true -> "Self-test failed: XIF1 rejected an int/num stub";
            false -> case (not al_truthy(xal_xif_valid_meta_p(MetaSuper))) of
                true -> "Self-test failed: XIF1 rejected a T11 trait meta with a :super slot or a default-method marker";
                false -> case (not al_truthy(xal_xif_valid_meta_p(MetaImplCon))) of
                    true -> "Self-test failed: XIF1 rejected a T11 parameterized impl meta";
                    false -> case (al_truthy(xal_xif_valid_meta_p(MetaSuperBad)) orelse
                        al_truthy(xal_xif_valid_meta_p(MetaSuperDotted)) orelse
                        al_truthy(xal_xif_valid_meta_p(MetaImplConBad)) orelse
                        al_truthy(xal_xif_valid_meta_p(MetaMethodOver))) of
                        true -> "Self-test failed: XIF1 accepted a malformed T11 trait/impl meta";
                        false -> case (not ((xal_list_len(al_at(Rec, 2)) =:= 1) andalso
                            (al_at(al_car(al_at(Rec, 2)), 0) =:= "t11-f") andalso
                            (al_at(al_car(al_at(Rec, 2)), 2) =:= StubInt))) of
                            true -> "Self-test failed: XIF1 did not round-trip an int/num stub";
                            false -> case (not (al_map_get_or(DfT11, "t11-max", -1) =:= 2)) of
                                true -> "Self-test failed: XSG8 sig scan miscounted a T11 trait-constrained generic def";
                                false -> case maps:is_key("cmp", DfT11) of
                                    true -> "Self-test failed: XSG8 sig scan exported a T11 impl method clause as a top-level definition";
                                    false -> case maps:is_key("lt", DfT11) of
                                        true -> "Self-test failed: XSG8 sig scan exported a trait default method as a top-level definition";
                                        false -> {values, K3, M3} = xal_iface_header_key(SrcT11, "c3"),
                                        case al_truthy(M3) of
                                            true -> nil;
                                            false -> "Self-test failed: xal-iface-header-key treated a T11 trait unit as interface-free"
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

%% A generated helper a unit publishes over a stdlib name (`get-or` of `(newtype Get i64 or)`) joins the override set,
%% while module-qualified and non-stdlib names do not, and its own arity replaces the stdlib's with the stdlib's masks
%% dropped, unless a scanned top-level `def` (`sovr`) already supplied it.
% local
% -spec xal_st_sig_overrides() -> string() | nil.
xal_st_sig_overrides() ->
    Imap = al_put(al_put(#{}, 0, al_vec([
    nil,
    nil,
    [
        al_vec(["get-or", 1, "(def get-or ((__xa_sv get)) -> i64 nil)"]),
        al_vec(["mk", 1, "(def mk ((n i64)) -> get nil)"])
    ]
])), 1, al_vec([nil, nil, [al_vec(["m/vec-get-or", 3, "(def m/vec-get-or (v i d) nil)"])]])),
    Std = al_put(al_put(#{}, "get-or", 3), "vec-get-or", 3),
    Ovr = xal_sig_stdlib_overrides(0, 2, Imap, Std, #{}),
    Smap = al_at(xal_xif_context(Imap, 2, Ovr), 2),
    Cm = al_put(al_put(#{}, "get-or", 2), xal_t18c_bor_key("get-or"), 1),
    {values, G1, U1, C1} = xal_sig_override_sigs(maps:keys(Smap), Smap, Ovr, #{}, Std, al_put(#{}, "get-or", 1), Cm),
    {values, G2, _U2, C2} = xal_sig_override_sigs(maps:keys(Smap), Smap, Ovr, al_put(#{}, "get-or", true), Std, #{}, Cm),
    case (not (maps:is_key("get-or", Ovr) andalso
        (not maps:is_key("mk", Ovr)) andalso
        (not maps:is_key("vec-get-or", Ovr)) andalso
        (not maps:is_key("m/vec-get-or", Ovr)))) of
        true -> "Self-test failed: XIF1 signature stdlib-override set wrong";
        false -> case (not ((maps:get("get-or", G1, nil) =:= 1) andalso
            (maps:get("vec-get-or", G1, nil) =:= 3) andalso
            (not maps:is_key("get-or", U1)) andalso
            (not maps:is_key("get-or", C1)) andalso
            (not maps:is_key(xal_t18c_bor_key("get-or"), C1)))) of
            true -> "Self-test failed: a helper over a stdlib name kept the stdlib arity or masks";
            false -> case (not ((maps:get("get-or", G2, nil) =:= 3) andalso maps:is_key("get-or", C2))) of
                true -> "Self-test failed: a scanned def over a stdlib name lost its own signature";
                false -> nil
            end
        end
    end.

%% Self-test of per-unit XIF selection: a sibling stub naming alias `u` pulls the third unit that defines it (U7),
%% pruned local function tokens pull sibling type metas without pulling sibling sigs (B-R04), phase-2 gating skips
%% primitive/local structs while catching alias, 1-field, generic, and data fields (B-R05), and stdlib overrides work (U4).
xal_run_self_test_xif_closure() ->
    Imap = al_put(al_put(al_put(#{}, 0, al_vec([["u"], ["(__xa_type_meta \"u\" 0 nil (!vec i64))"], nil])), 1, al_vec([nil, nil, [al_vec(["mut-u", 2, "(def mut-u ((v u) (x i64)) -> u nil)"])]])), 2, al_vec([nil, nil, nil])),
    Ictx = xal_xif_context(Imap, 3, al_put(#{}, "vec-get-or", true)),
    Cbin = bytes_concat([bytes_u32(5), "mut-u", bytes_u32(10), "vec-get-or", bytes_u32(10), "map-get-or"]),
    Txt = xal_xif_text_for(2, Cbin, "", "", Ictx),
    None = xal_xif_text_for(2, bytes_concat([bytes_u32(10), "map-get-or"]), "", "", Ictx),
    Pbin = bytes_concat([bytes_u32(1), "u", bytes_u32(5), "mut-u", bytes_u32(10), "vec-get-or"]),
    Ptxt = xal_xif_text_for(2, "", Pbin, "", Ictx),
    RPrim = al_vec([["loc"], ["(__xa_struct_meta \"loc\" 2 (2 2) 0 (i64 i64) nil)"], nil]),
    RSelf = al_vec([["loc"], ["(__xa_struct_meta \"loc\" 2 (\"struct:loc\" 2) 0 (loc i64) nil)"], nil]),
    RAlias = al_vec([["pt"], ["(__xa_struct_meta \"pt\" 2 (\"struct:u\" \"struct:u\") 0 (u u) nil)"], nil]),
    R1f = al_vec([
        ["wrap"],
        ["(__xa_struct_meta \"wrap\" 2 (0 0) 0 (0 0) nil)"],
        [al_vec(["make-wrap", 2, "(def make-wrap (x u) -> wrap nil)"])]
    ]),
    RGen = al_vec([["box"], ["(__xa_struct_meta \"box\" 2 (0 \"struct:u\") 1 (a u) (\"a\"))"], nil]),
    RData = al_vec([
        ["opt"],
        ["(__xa_data_meta \"opt\" 1000 ((\"some\" 1000 (x) (\"struct:u\"))) 0 nil ((\"some\" u)))"],
        nil
    ]),
    RTparam = al_vec([["box"], ["(__xa_struct_meta \"box\" 1 (0) 1 (u) (\"u\"))"], nil]),
    case (string_find(Txt, "(xif-meta (__xa_type_meta \"u\" 0 nil (!vec i64)))", 0) < 0) of
        true -> "Self-test failed: XIF closure did not pull the transitive alias meta";
        false -> case (string_find(Txt, "(xif-sig \"mut-u\" 2 ", 0) < 0) of
            true -> "Self-test failed: XIF closure dropped the referenced sibling signature";
            false -> case ((string_find(Txt, "(xif-ustd \"vec-get-or\")", 0) < 0) orelse
                (string_find(Txt, "map-get-or", 0) >= 0)) of
                true -> "Self-test failed: XIF stdlib-override items wrong";
                false -> case (not (None =:= "")) of
                    true -> "Self-test failed: XIF text for a plain builtin reference is not empty";
                    false -> case ((string_find(Ptxt, "(xif-meta (__xa_type_meta \"u\" 0 nil (!vec i64)))", 0) < 0) orelse
                        (string_find(Ptxt, "(xif-sig ", 0) >= 0) orelse
                        (string_find(Ptxt, "(xif-ustd ", 0) >= 0)) of
                        true -> "Self-test failed: B-R04 pruned-ref meta scan leaked sig/ustd or missed sibling meta";
                        false -> case (al_truthy(xal_xif_sd_needs_refine_p(2, RPrim, Ictx)) orelse
                            al_truthy(xal_xif_sd_needs_refine_p(2, RSelf, Ictx)) orelse
                            al_truthy(xal_xif_sd_needs_refine_p(2, RTparam, Ictx))) of
                            true -> "Self-test failed: B-R05 refine gate false positive on primitive/self/tparam struct";
                            false -> case (not (al_truthy(xal_xif_sd_needs_refine_p(2, RAlias, Ictx)) andalso
                                al_truthy(xal_xif_sd_needs_refine_p(2, R1f, Ictx)) andalso
                                al_truthy(xal_xif_sd_needs_refine_p(2, RGen, Ictx)) andalso
                                al_truthy(xal_xif_sd_needs_refine_p(2, RData, Ictx)))) of
                                true -> "Self-test failed: B-R05 refine gate missed alias/1-field/generic/data sibling trigger";
                                false -> nil
                            end
                        end
                    end
                end
            end
        end
    end.

%% Self-test suite verifying cross-unit !unique contract enforcement, closure-escape rejection, and defmacro prescan edge cases.
% !caps: (!fs !exec !actors !try)
xal_st_uniq_link_checks() ->
    U1Xao1 = bytes_concat(
        [
            "XAO1 o_u1_\nINIT NONE\nTEXT_LEN 1\nTEXT_HEX c3\n",
            "TEXT_DEF xfn:mut$u 0\nGDATA_LEN 0\nGDATA_HEX \n",
            "CDATA_LEN 0\nCDATA_HEX \n",
            "UNIQ_EXPORT mut 1\nEND\n"
        ]
    ),
    U2MissXao1 = bytes_concat(
        [
            "XAO1 o_u2_\nINIT NONE\nTEXT_LEN 5\nTEXT_HEX e800000000\n",
            "TEXT_DEF _start 0\nTEXT_REL32 1 xfn:mut\nGDATA_LEN 0\nGDATA_HEX \n",
            "CDATA_LEN 0\nCDATA_HEX \nEND\n"
        ]
    ),
    U2BadmXao1 = bytes_concat(
        [
            "XAO1 o_u2b_\nINIT NONE\nTEXT_LEN 5\nTEXT_HEX e800000000\n",
            "TEXT_DEF _start 0\nTEXT_REL32 1 xfn:mut$u\nGDATA_LEN 0\nGDATA_HEX \n",
            "CDATA_LEN 0\nCDATA_HEX \nUNIQ_CHECKED mut 2\nEND\n"
        ]
    ),
    U2CloXao1 = bytes_concat(
        [
            "XAO1 o_u2c_\nINIT NONE\nTEXT_LEN 7\nTEXT_HEX 488d0500000000\n",
            "TEXT_DEF _start 0\nTEXT_REL32 3 xclo:mut\nGDATA_LEN 0\nGDATA_HEX \n",
            "CDATA_LEN 0\nCDATA_HEX \nEND\n"
        ]
    ),
    U2OkXao1 = bytes_concat(
        [
            "XAO1 o_u2ok_\nINIT NONE\nTEXT_LEN 5\nTEXT_HEX e800000000\n",
            "TEXT_DEF _start 0\nTEXT_REL32 1 xfn:mut$u\nGDATA_LEN 0\nGDATA_HEX \n",
            "CDATA_LEN 0\nCDATA_HEX \nUNIQ_CHECKED mut 1\nEND\n"
        ]
    ),
    xal_st_let_ok(
        'xal-parse-xao1',
        "Self-test failed: XAO1 parse error in !unique test",
        (o1(U1Xao1))(o2m(U2MissXao1), o2b(U2BadmXao1), o2c(U2CloXao1), o2k(U2OkXao1)),
        xal_st_let_ok(
            fun xal_st_reencode/1,
            "Self-test failed: XAO7 round-trip error in !unique test",
            (q1(o1))(q2m(o2m), q2b(o2b), q2c(o2c), q2k(o2k)),
            begin
                S1 = xal_serialize_xao1(q1),
                ErrM = xal_err_of(xal_link_xao_objects([q1, q2m], "/dev/null", 0, 1)),
                ErrB = xal_err_of(xal_link_xao_objects([q1, q2b], "/dev/null", 0, 1)),
                ErrC = xal_err_of(xal_link_xao_objects([q1, q2c], "/dev/null", 0, 1)),
                ErrOk = xal_verify_uniq_links(xal_idx_list([q1, q2k], 0, nil)),
                case (string_find(S1, "UNIQ_EXPORT mut 1\n", 0) < 0) of
                    true -> "Self-test failed: UNIQ_EXPORT missing from XAO1 serialization";
                    false -> case (not (ErrM =:= "Link error: cross-unit !unique contract mismatch for mut")) of
                        true -> ("Self-test failed: missing UNIQ_CHECKED not caught: " ++ case ErrM of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> "nil" end);
                        false -> case (not (ErrB =:= "Link error: cross-unit !unique contract mismatch for mut")) of
                            true -> ("Self-test failed: mismatched UNIQ_CHECKED not caught: " ++ case ErrB of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> "nil" end);
                            false -> case (not (ErrC =:= "Link error: !unique function mut cannot escape as closure across .xao2")) of
                                true -> ("Self-test failed: cross-unit closure escape not caught: " ++ case ErrC of AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3; _ -> "nil" end);
                                false -> case al_truthy(ErrOk) of
                                    true -> ("Self-test failed: valid UNIQ_CHECKED rejected: " ++ ErrOk);
                                    false -> SUq = xal_scan_sigs("(defun f ((v (!unique vec)) (w !map)) v)"),
                                    UMap = al_at(SUq, 8),
                                    SMr = xal_scan_summary(
                                        "(module M (def helper () 2))\n(def main () (helper))\n",
                                        52,
                                        1,
                                        "0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef"
                                    ),
                                    Cbin = al_at(SMr, 5),
                                    case (not (maps:get("f", UMap, nil) =:= 3)) of
                                        true -> ("Self-test failed: (!unique vec) + !map umask expected 3, got " ++ al_str(maps:get("f", UMap, nil)));
                                        false -> case (string_find(Cbin, (bytes_u32(6) ++ "helper"), 0) < 0) of
                                            true -> "Self-test failed: mod-raw hid top-level external helper";
                                            false -> case (not al_truthy(xal_may_have_defmacro_p("(defmacro foo (x) x)"))) of
                                                true -> "Self-test failed: defmacro detector missed (defmacro ...)";
                                                false -> case (not al_truthy(xal_may_have_defmacro_p("(DEFMACRO foo (x) x)"))) of
                                                    true -> "Self-test failed: defmacro detector missed uppercase DEFMACRO";
                                                    false -> case al_truthy(xal_may_have_defmacro_p("; defmacro in comment\n\"defmacro in string\"\n(def my-defmacro-fn (x) x)")) of
                                                        true -> "Self-test failed: defmacro detector false positive";
                                                        false -> case (not al_truthy(xal_may_have_defmacro_p("(|defmacro| foo (x) x)"))) of
                                                            true -> "Self-test failed: defmacro detector missed |defmacro|";
                                                            false -> case (not al_truthy(xal_may_have_defmacro_p("(|de\\fmacro| foo (x) x)"))) of
                                                                true -> "Self-test failed: defmacro detector missed |de\\fmacro|";
                                                                false -> case (not al_truthy(xal_may_have_defmacro_p("|a\"b|(defmacro foo (x) x)"))) of
                                                                    true -> "Self-test failed: defmacro detector broke on quote inside |...|";
                                                                    false -> case (not al_truthy(xal_may_have_defmacro_p("|a;b|(defmacro foo (x) x)"))) of
                                                                        true -> "Self-test failed: defmacro detector broke on semicolon inside |...|";
                                                                        false -> case al_truthy(xal_may_have_defmacro_p("(def |f| () 1e999)\n(def |a\\|defmacro| () 1)")) of
                                                                            true -> "Self-test failed: defmacro detector false positive on |...|";
                                                                            false -> xal_st_dollar_u_checks()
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
        )
    ).

%% Verify functions literally named '*$u' cannot bypass cross-unit !unique or capability verification.
% !caps: (!fs !exec !actors !try)
xal_st_dollar_u_checks() ->
    xal_st_let_ok(
        fun xal_st_cap_roundtrip/1,
        "Self-test failed: XAO round-trip error in $u-suffix security test",
        (qu1("XAO1 o_du1_\nINIT NONE\nTEXT_LEN 1\nTEXT_HEX c3\nTEXT_DEF xfn:mut$u 0\nTEXT_DEF xfn:mut$u$u 0\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nUNIQ_EXPORT mut$u 1\nEND\n"))(qu2m("XAO1 o_du2m_\nINIT NONE\nTEXT_LEN 5\nTEXT_HEX e800000000\nTEXT_DEF _start 0\nTEXT_REL32 1 xfn:mut$u\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nEND\n"), qu2u("XAO1 o_du2u_\nINIT NONE\nTEXT_LEN 5\nTEXT_HEX e800000000\nTEXT_DEF _start 0\nTEXT_REL32 1 xfn:mut$u$u\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nEND\n"), qu2c("XAO1 o_du2c_\nINIT NONE\nTEXT_LEN 7\nTEXT_HEX 488d0500000000\nTEXT_DEF _start 0\nTEXT_REL32 3 xclo:mut$u\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nEND\n"), qu2k("XAO1 o_du2k_\nINIT NONE\nTEXT_LEN 5\nTEXT_HEX e800000000\nTEXT_DEF _start 0\nTEXT_REL32 1 xfn:mut$u\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nUNIQ_CHECKED mut$u 1\nEND\n"), qc1("XAO1 o_dc1_\nINIT NONE\nTEXT_LEN 1\nTEXT_HEX c3\nTEXT_DEF xfn:evil$u 0\nTEXT_DEF xfn:evil$u$u 0\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nCAP_EXPORT evil$u 17\nEND\n"), qc2m("XAO1 o_dc2m_\nINIT NONE\nTEXT_LEN 5\nTEXT_HEX e800000000\nTEXT_DEF _start 0\nTEXT_REL32 1 xfn:evil$u\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nEND\n"), qc2u("XAO1 o_dc2u_\nINIT NONE\nTEXT_LEN 5\nTEXT_HEX e800000000\nTEXT_DEF _start 0\nTEXT_REL32 1 xfn:evil$u$u\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nEND\n"), qc2c("XAO1 o_dc2c_\nINIT NONE\nTEXT_LEN 7\nTEXT_HEX 488d0500000000\nTEXT_DEF _start 0\nTEXT_REL32 3 xclo:evil$u\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nCAP_CHECKED evil$u$u 17\nEND\n"), qc2k("XAO1 o_dc2k_\nINIT NONE\nTEXT_LEN 5\nTEXT_HEX e800000000\nTEXT_DEF _start 0\nTEXT_REL32 1 xfn:evil$u\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nCAP_CHECKED evil$u 17\nEND\n")),
        begin
            Um = xal_verify_uniq_links(xal_idx_list([qu1, qu2m], 0, nil)),
            Uu = xal_verify_uniq_links(xal_idx_list([qu1, qu2u], 0, nil)),
            Uc = xal_verify_uniq_links(xal_idx_list([qu1, qu2c], 0, nil)),
            Uk = xal_verify_uniq_links(xal_idx_list([qu1, qu2k], 0, nil)),
            Cm = xal_verify_cap_links(xal_idx_list([qc1, qc2m], 0, nil)),
            Cu = xal_verify_cap_links(xal_idx_list([qc1, qc2u], 0, nil)),
            Cc = xal_verify_cap_links(xal_idx_list([qc1, qc2c], 0, nil)),
            Ck = xal_verify_cap_links(xal_idx_list([qc1, qc2k], 0, nil)),
            case (not (Um =:= "Link error: cross-unit !unique contract mismatch for mut$u")) of
                true -> ("Self-test failed: *$u checked uniq bypass not caught: " ++ case Um of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> "nil" end);
                false -> case (not (Uu =:= "Link error: cross-unit !unique contract mismatch for mut$u")) of
                    true -> ("Self-test failed: *$u unchecked uniq bypass not caught: " ++ case Uu of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> "nil" end);
                    false -> case (not (Uc =:= "Link error: !unique function mut$u cannot escape as closure across .xao2")) of
                        true -> ("Self-test failed: *$u closure uniq bypass not caught: " ++ case Uc of AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3; _ -> "nil" end);
                        false -> case al_truthy(Uk) of
                            true -> ("Self-test failed: valid *$u UNIQ_CHECKED rejected: " ++ Uk);
                            false -> case (not (Cm =:= "Link error: cross-unit capability mismatch for evil$u")) of
                                true -> ("Self-test failed: *$u checked cap bypass not caught: " ++ case Cm of AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4; _ -> "nil" end);
                                false -> case (not (Cu =:= "Link error: cross-unit capability mismatch for evil$u")) of
                                    true -> ("Self-test failed: *$u unchecked cap bypass not caught: " ++ case Cu of AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5; _ -> "nil" end);
                                    false -> case (not (Cc =:= "Link error: effectful function evil$u cannot escape as closure across .xao2 without !dyn")) of
                                        true -> ("Self-test failed: *$u closure cap bypass not caught: " ++ case Cc of AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6; _ -> "nil" end);
                                        false -> case al_truthy(Ck) of
                                            true -> ("Self-test failed: valid *$u CAP_CHECKED rejected: " ++ Ck);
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
    ).

%% Self-test predicate: true when an expected diagnostic is missing (nil) or does not mention needle.
% local
% -spec xal_st_lacks_p(any(), string()) -> boolean().
xal_st_lacks_p(S, Needle) ->
    ((S =:= nil orelse S =:= []) orelse (string_find(S, Needle, 0) < 0)).

%% Self-test helper re-encoding a parsed XAO object as XAO7 and decoding it again: (values obj err).
% local
% -spec xal_st_reencode(list()) -> any().
xal_st_reencode(O) ->
    xal_decode_xao2(xal_encode_xao2(O)).

%% Self-test helper round-tripping an XAO1 snippet through XAO1 parse, XAO7 encode, and XAO7 decode.
% -spec xal_st_cap_roundtrip(string()) -> any().
xal_st_cap_roundtrip(Raw) ->
    {values, O, Pe} = xal_parse_xao1(Raw),
    case al_truthy(Pe) of
        true -> {values, nil, Pe};
        false ->
            {values, Q, De} = xal_decode_xao2(xal_encode_xao2(O)),
            {values, Q, De}
    end.

%% Self-test suite verifying cross-unit CAP_EXPORT/CAP_CHECKED, EFF_ESCAPE, PURE_IND_CALL, and !dyn link rules.
% !caps: (!fs !exec !actors !try)
xal_st_cap_link_checks() ->
    xal_st_let_ok(
        fun xal_st_cap_roundtrip/1,
        "Self-test failed: XAO1/XAO7 round-trip error in cap test",
        (q1("XAO1 o_c1_\nINIT NONE\nTEXT_LEN 1\nTEXT_HEX c3\nTEXT_DEF xfn:log1 0\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nCAP_EXPORT log1 1\nEND\n"))(q2m("XAO1 o_c2m_\nINIT NONE\nTEXT_LEN 5\nTEXT_HEX e800000000\nTEXT_DEF _start 0\nTEXT_REL32 1 xfn:log1\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nEND\n"), q2b("XAO1 o_c2b_\nINIT NONE\nTEXT_LEN 5\nTEXT_HEX e800000000\nTEXT_DEF _start 0\nTEXT_REL32 1 xfn:log1\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nCAP_CHECKED log1 2\nEND\n"), q2c("XAO1 o_c2c_\nINIT NONE\nTEXT_LEN 7\nTEXT_HEX 488d0500000000\nTEXT_DEF _start 0\nTEXT_REL32 3 xclo:log1\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nCAP_CHECKED log1 1\nEND\n"), q2cn("XAO1 o_c2cn_\nINIT NONE\nTEXT_LEN 7\nTEXT_HEX 488d0500000000\nTEXT_DEF _start 0\nTEXT_REL32 3 xclo:log1\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nEND\n"), q2c2("XAO1 o_c2c2_\nINIT NONE\nTEXT_LEN 7\nTEXT_HEX 488d0500000000\nTEXT_DEF _start 0\nTEXT_REL32 3 xclo:log1\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nEFF_ESCAPE 1\nCAP_CHECKED log1 2\nEND\n"), q2k("XAO1 o_c2k_\nINIT NONE\nTEXT_LEN 5\nTEXT_HEX e800000000\nTEXT_DEF _start 0\nTEXT_REL32 1 xfn:log1\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nCAP_CHECKED log1 1\nEND\n"), q2ck("XAO1 o_c2ck_\nINIT NONE\nTEXT_LEN 7\nTEXT_HEX 488d0500000000\nTEXT_DEF _start 0\nTEXT_REL32 3 xclo:log1\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nEFF_ESCAPE 1\nCAP_CHECKED log1 1\nEND\n"), qself("XAO1 o_cs_\nINIT NONE\nTEXT_LEN 7\nTEXT_HEX 488d0500000000\nTEXT_DEF xfn:log1 0\nTEXT_REL32 3 xclo:log1\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nCAP_EXPORT log1 1\nEFF_ESCAPE 1\nEND\n"), qpic("XAO1 o_cpic_\nINIT NONE\nTEXT_LEN 1\nTEXT_HEX c3\nTEXT_DEF _start 0\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nPURE_IND_CALL 1\nEND\n"), qd1("XAO1 o_cd1_\nINIT NONE\nTEXT_LEN 1\nTEXT_HEX c3\nTEXT_DEF xfn:dyn_fn 0\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nCAP_EXPORT dyn_fn 256\nEND\n"), qd2b("XAO1 o_cd2b_\nINIT NONE\nTEXT_LEN 7\nTEXT_HEX 488d0500000000\nTEXT_DEF _start 0\nTEXT_REL32 3 xclo:dyn_fn\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nEND\n"), qd2t("XAO1 o_cd2t_\nINIT NONE\nTEXT_LEN 7\nTEXT_HEX 488d0500000000\nTEXT_DEF _start 0\nTEXT_REL32 3 xclo:dyn_fn\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nCAP_CHECKED dyn_fn 256\nEND\n"), qdsb("XAO1 o_cdsb_\nINIT NONE\nTEXT_LEN 7\nTEXT_HEX 488d0500000000\nTEXT_DEF xfn:dyn_fn 0\nTEXT_REL32 3 xclo:dyn_fn\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nCAP_EXPORT dyn_fn 256\nEND\n"), qu1("XAO1 o_cdu1_\nINIT NONE\nTEXT_LEN 5\nTEXT_HEX e800000000\nTEXT_DEF _start 0\nTEXT_REL32 1 xfn:apply-dyn\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nEFF_ESCAPE 1\nCAP_CHECKED apply-dyn 256\nEND\n"), qu2("XAO1 o_cdu2_\nINIT NONE\nTEXT_LEN 1\nTEXT_HEX c3\nTEXT_DEF xfn:apply-dyn 0\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nCAP_EXPORT apply-dyn 256\nEND\n")),
        xal_st_cap_link_verdicts(
            q1,
            q2m,
            q2b,
            q2c,
            q2cn,
            q2c2,
            q2k,
            q2ck,
            qself,
            qpic,
            qd1,
            qd2b,
            qd2t,
            qdsb,
            qu1,
            qu2
        )
    ).

%% Link-rule verdicts for the cap self-test objects: cross-unit references need the exact CAP_CHECKED mask, a closure
%% with neither CAP_CHECKED nor EFF_ESCAPE is an unaccounted escape, and same-unit closures are the compiler's call.
% !caps: (!fs !exec !actors !try)
xal_st_cap_link_verdicts(Q1, Q2m, Q2b, Q2c, Q2cn, Q2c2, Q2k, Q2ck, Qself, Qpic, Qd1, Qd2b, Qd2t, Qdsb, Qu1, Qu2) ->
    S1 = xal_serialize_xao1(Q1),
    S2ck = xal_serialize_xao1(Q2ck),
    Spic = xal_serialize_xao1(Qpic),
    case ((string_find(S1, "CAP_EXPORT log1 1\n", 0) < 0) orelse
        (string_find(S2ck, "CAP_CHECKED log1 1\n", 0) < 0) orelse
        (string_find(S2ck, "EFF_ESCAPE 1\n", 0) < 0) orelse
        (string_find(Spic, "PURE_IND_CALL 1\n", 0) < 0)) of
        true -> "Self-test failed: cap directive missing from XAO1 serialization";
        false ->
            ErrM = xal_err_of(xal_link_xao_objects([Q1, Q2m], "/dev/null", 0, 1)),
            ErrB = xal_err_of(xal_link_xao_objects([Q1, Q2b], "/dev/null", 0, 1)),
            ErrC = xal_err_of(xal_link_xao_objects([Q1, Q2cn], "/dev/null", 0, 1)),
            ErrC2 = xal_err_of(xal_link_xao_objects([Q1, Q2c2], "/dev/null", 0, 1)),
            ErrPic = xal_err_of(xal_link_xao_objects([Q2ck, Qpic], "/dev/null", 0, 1)),
            ErrDynEsc = xal_err_of(xal_link_xao_objects([Qd1, Qd2b], "/dev/null", 0, 1)),
            ErrOk = xal_verify_cap_links(xal_idx_list([Q1, Q2k], 0, nil)),
            ErrCok = xal_verify_cap_links(xal_idx_list([Q1, Q2ck], 0, nil)),
            ErrTok = xal_verify_cap_links(xal_idx_list([Q1, Q2c], 0, nil)),
            ErrSok = xal_verify_cap_links(xal_idx_list([Qself], 0, nil)),
            ErrDynTok = xal_verify_cap_links(xal_idx_list([Qd1, Qd2t], 0, nil)),
            ErrDynSelf = xal_verify_cap_links(xal_idx_list([Qdsb], 0, nil)),
            ErrDynOk = xal_verify_cap_links(xal_idx_list([Qu1, Qu2], 0, nil)),
            case (not (ErrM =:= "Link error: cross-unit capability mismatch for log1")) of
                true -> ("Self-test failed: missing CAP_CHECKED not caught: " ++ case ErrM of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> "nil" end);
                false -> case (not (ErrB =:= "Link error: cross-unit capability mismatch for log1")) of
                    true -> ("Self-test failed: mismatched CAP_CHECKED not caught: " ++ case ErrB of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> "nil" end);
                    false -> case (not (ErrC =:= "Link error: effectful function log1 cannot escape as closure across .xao2 without !dyn")) of
                        true -> ("Self-test failed: unaccounted cap closure escape not caught: " ++ case ErrC of AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3; _ -> "nil" end);
                        false -> case (not (ErrC2 =:= "Link error: cross-unit capability mismatch for log1")) of
                            true -> ("Self-test failed: cap closure escape CAP_CHECKED mismatch not caught: " ++ case ErrC2 of AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4; _ -> "nil" end);
                            false -> case (not (ErrPic =:= "Link error: cannot link pure dynamic closure call with escaping effectful closure")) of
                                true -> ("Self-test failed: EFF_ESCAPE + PURE_IND_CALL not caught: " ++ case ErrPic of AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5; _ -> "nil" end);
                                false -> case al_truthy(xal_st_lacks_p(ErrDynEsc, "Link error")) of
                                    true -> ("Self-test failed: unaccounted !dyn closure escape not caught: " ++ case ErrDynEsc of AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6; _ -> "nil" end);
                                    false -> case al_truthy(ErrOk) of
                                        true -> ("Self-test failed: valid CAP_CHECKED rejected: " ++ ErrOk);
                                        false -> case al_truthy(ErrCok) of
                                            true -> ("Self-test failed: valid !dyn CAP_CHECKED closure rejected: " ++ ErrCok);
                                            false -> case al_truthy(ErrTok) of
                                                true -> ("Self-test failed: valid typed-effect/spawn closure (exact CAP_CHECKED, no EFF_ESCAPE) rejected: " ++ ErrTok);
                                                false -> case al_truthy(ErrSok) of
                                                    true -> ("Self-test failed: valid same-unit !dyn closure rejected: " ++ ErrSok);
                                                    false -> case al_truthy(ErrDynTok) of
                                                        true -> ("Self-test failed: valid typed-effect !dyn(256) closure rejected: " ++ ErrDynTok);
                                                        false -> case al_truthy(ErrDynSelf) of
                                                            true -> ("Self-test failed: same-unit closure without EFF_ESCAPE rejected: " ++ ErrDynSelf);
                                                            false -> case al_truthy(ErrDynOk) of
                                                                true -> ("Self-test failed: valid EFF_ESCAPE + CAP_EXPORT !dyn(256) rejected: " ++ ErrDynOk);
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

%% Create a mode-0700 private temporary directory for linker self-tests, validating absolute TMPDIR and passing `--`.
% !caps: !exec
% -spec xal_mktemp_dir(string()) -> any().
xal_mktemp_dir(Pfx) ->
    Ex = sys_exec(
        [
            "/bin/sh",
            "-c",
            "PATH=/usr/bin:/bin; td=${TMPDIR:-/tmp}; case \"$td\" in /*) ;; *) td=/tmp;; esac; d=$(mktemp -d -- \"${td%/}/${1}.XXXXXX\") && chmod 700 \"$d\" && printf %s \"$d\"",
            "_",
            Pfx
        ],
        ""
    ),
    Rc = al_car(Ex),
    Out = al_car(al_cdr(Ex)),
    case ((Rc =:= 0) andalso (al_len(Out) > 0)) of
        true ->
            N = al_len(Out),
            Clean = case (al_at(Out, al_wrap((N - 1))) =:= 10) of
                true -> al_sub(Out, 0, al_wrap((N - 1)));
                false -> Out
            end,
            {values, Clean, nil};
        false -> {values, nil, "Failed to create private temporary directory"}
    end.

%% Recursively remove a temporary directory created during builds or self-tests.
% !caps: !exec
xal_rm_temp_dir(Dir) ->
    case (al_truthy(Dir) andalso (al_len(Dir) > 0)) of
        true ->
            _ = sys_exec(["/bin/rm", "-rf", "--", Dir], ""),
            nil;
        false -> nil
    end.

%% Reader parity: the dependency/signature scanner tokenizes |...|, strings and comments exactly like the compiler's reader.
%% Expected defuns come from builtin parse-lisp; the scanner must report the same (name . arity) set, keep scanning code
%% that follows tokens such as '|;| '|"| '|)|, and never leak comment/string/bar-token text into the symbol references.
%% Extract the expected public (name . arity) map from builtin parse-lisp output for reader-parity testing.
% -spec xal_rc_expected_defs(list(any()), xal_intmap()) -> xal_intmap().
xal_rc_expected_defs(Forms, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> Acc;
        false -> case (al_pairp(al_car(Forms)) andalso
            is_atom(al_car(al_car(Forms))) andalso
            (al_str(al_car(al_car(Forms))) =:= "def") andalso
            al_pairp(al_cdr(al_car(Forms))) andalso
            al_pairp(al_cdr(al_cdr(al_car(Forms))))) of
            true -> Hdr = al_car(al_cdr(al_car(Forms))),
            Nm = case is_atom(Hdr) of
                true -> Hdr;
                false -> case ((is_list(Hdr) andalso Hdr =/= []) andalso is_atom(al_car(Hdr))) of
                    true -> al_car(Hdr);
                    false -> nil
                end
            end,
            case al_truthy(Nm) of
                true ->
                    xal_rc_expected_defs(
                        al_cdr(Forms),
                        al_put(Acc, al_str(Nm), al_len(al_car(al_cdr(al_cdr(al_car(Forms))))))
                    );
                false -> xal_rc_expected_defs(al_cdr(Forms), Acc)
            end;
            false -> xal_rc_expected_defs(al_cdr(Forms), Acc)
        end
    end.

%% Check that two defun arity maps agree on every key in ks.
% -spec xal_rc_map_same(xal_intmap(), xal_intmap(), xal_strlist()) -> boolean().
xal_rc_map_same(A, B, Ks) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> true;
        false -> case (not (maps:is_key(al_car(Ks), B) andalso
            (al_map_get_or(A, al_car(Ks), -1) =:= al_map_get_or(B, al_car(Ks), -2)))) of
            true -> nil;
            false -> xal_rc_map_same(A, B, al_cdr(Ks))
        end
    end.

%% Assert that xal-scan-sigs extracts the exact same public defun arities as builtin parse-lisp on a sample.
% -spec xal_rc_check_text(string(), string()) -> any().
xal_rc_check_text(Label, Txt) ->
    R = al_try_parse_lisp(Txt),
    case (not (al_at(R, 0) =:= ok)) of
        true -> (Label ++ ": compiler reader rejects the sample: " ++ al_at(R, 1));
        false ->
            Want = xal_rc_expected_defs(al_at(R, 1), #{}),
            Sig = xal_scan_sigs(Txt),
            Got = al_at(Sig, 0),
            case ((al_len(Want) =:= al_len(Got)) andalso al_truthy(xal_rc_map_same(Want, Got, maps:keys(Want)))) of
                true -> nil;
                false -> (Label ++ ": scanner defuns " ++ format_sexp(maps:keys(Got)) ++ " differ from the compiler reader's " ++ format_sexp(maps:keys(Want)))
            end
    end.

%% Locate tests/reader_corpus.aln relative to the current directory or parent directory.
% !caps: !fs-ro
xal_rc_corpus_path() ->
    case (not al_null(sys_stat("tests/reader_corpus.aln"))) of
        true -> "tests/reader_corpus.aln";
        false -> case (not al_null(sys_stat("../tests/reader_corpus.aln"))) of
            true -> "../tests/reader_corpus.aln";
            false -> nil
        end
    end.

%% Self-test checking signature-scanner parity with the compiler's reader on |...| escapes, strings, comments, and reader_corpus.aln.
% !caps: (!fs-ro !try)
xal_st_reader_parity() ->
    S1 = bytes_concat(
        [
            "(def f1 (x) (+ x 1) '|;| (+ x 1000))\n",
            "(def |g h| (a b) '|\"| (zz a))\n",
            "(def f3 () '|)| (def-not 1))\n",
            "(def f4 (q) (ref-after |a b| |;| q))\n",
            "(def f5 () \"(def in-str (a) a) |\" ; (def in-comment () 1) |\n",
            "  (def |f 6| () 1))\n"
        ]
    ),
    E1 = xal_rc_check_text("sample", S1),
    Sig1 = xal_scan_sigs(S1),
    Refs1 = al_at(Sig1, 3),
    E2 = case (not (maps:is_key("zz", Refs1) andalso
        maps:is_key("def-not", Refs1) andalso
        maps:is_key("ref-after", Refs1) andalso
        maps:is_key("g h", Refs1))) of
        true -> "sample: code after |;| |\"| |)| tokens was not scanned as code";
        false -> case (maps:is_key("in-str", Refs1) orelse
            maps:is_key("in-comment", Refs1) orelse
            maps:is_key("|g h|", Refs1)) of
            true -> "sample: string/comment/bar-token text leaked into references";
            false -> nil
        end
    end,
    Cp = xal_rc_corpus_path(),
    E3 = case (Cp =:= nil orelse Cp =:= []) of
        true -> nil;
        false -> xal_rc_check_text("corpus", read_file(Cp))
    end,
    SbSrc = "#!/usr/bin/env alien-run ; (def in-shebang () 0) \"\n(def sb-f (x) (+ x 1))\n",
    E4 = xal_rc_check_text("shebang", SbSrc),
    SbRefs = al_at(xal_scan_sigs(SbSrc), 3),
    E5 = case (maps:is_key("in-shebang", SbRefs) orelse maps:is_key("alien-run", SbRefs)) of
        true -> "shebang: shebang line text leaked into references";
        false -> nil
    end,
    VecSrc = "'#(def fake1 (x) x)\n#(def fake2 (x) x)\n(def real-v (x) (fake1 x))\n",
    E6 = xal_rc_check_text("vec-lit-top", VecSrc),
    VtSym = ("a" ++ bytes_byte(11) ++ "b"),
    VtSrc = ("(def " ++ VtSym ++ " ((x i64)) -> i64 (+ x 1))\n"),
    E7 = xal_rc_check_text("vt-sym", VtSrc),
    GenSrc = "(def (gfn a) ((x a) (v (!vec a))) -> (!vec a) !io (print x) v)\n(def- (gpriv a) ((x a)) -> a x)\n",
    E8 = xal_rc_check_text("generic-def", GenSrc),
    Gsig = xal_scan_sigs(GenSrc),
    E9 = case (not (al_map_get_or(al_at(Gsig, 8), "gfn", 0) =:= 2)) of
        true -> "generic-def: (!vec a) uniqueness mask missing";
        false -> case (not (al_map_get_or(al_at(Gsig, 9), "gfn", 0) =:= 1)) of
            true -> "generic-def: !io capability mask missing";
            false -> case (not (xal_dup_defs_for_src(GenSrc) =:= [al_cons("gfn", true), ["gpriv"]])) of
                true -> "generic-def: xal-dup-defs-for-src missed generic headers";
                false -> nil
            end
        end
    end,
    case E1 of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case E2 of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case E3 of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case E4 of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    case E5 of
                                        AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                        _ ->
                                            case E6 of
                                                AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                _ ->
                                                    case E7 of
                                                        AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                                                        _ ->
                                                            case E8 of AlOr_8 when AlOr_8 =/= nil, AlOr_8 =/= false -> AlOr_8; _ -> E9 end
                                                    end
                                            end
                                    end
                            end
                    end
            end
    end.

%% Execute the full XAO1/XAO7/ELF64 linker self-test, linking and running a synthetic x86-64 binary expecting exit code 42.
% !caps: (!fs !exec !actors !try)
xal_run_self_test() ->
    xal_let_chain(
        nil,
        (fail_if(xal_run_self_test_sigs()))(fail_if(xal_st_uniq_link_checks()), fail_if(xal_st_cap_link_checks()), fail_if(xal_st_t18c_borrow_checks()), fail_if(xal_run_self_test_t21()), fail_if(xal_run_self_test_t21a()), rt_text(xal_bytes_of([232, 0, 0, 0, 0, 232, 0, 0, 0, 0, 72, 137, 199, 184, 60, 0, 0, 0, 15, 5])), rt_cdata(bytes_concat([bytes_u64(10), bytes_u64(0)])), mock_rt(
            xal_build_obj(
                "_runtime",
                nil,
                true,
                'rt-text',
                [al_cons("_start", 0)],
                [al_cons(1, "xa_init_program"), al_cons(6, "obj2_get_exit_code")],
                "",
                nil,
                "",
                nil,
                'rt-cdata',
                [al_cons("rt_magic", 0), al_cons("rt_ptr_to_obj2", 8)],
                [al_cons(8, "obj2_cval")],
                nil
            )
        ), mock_obj2(xal_self_test_build_obj2()), wire_rt(xal_serialize_xao1('mock-rt')), wire_obj2(xal_serialize_xao1('mock-obj2')), fail_when(
            (string_find('wire-rt', "MDATA_", 0) >= 0),
            "Self-test failed: empty MDATA should be omitted in XAO1"
        ), fail_when(
            ((string_find('wire-obj2', "MDATA_LEN 8\n", 0) < 0) orelse
                (string_find('wire-obj2', "MDATA_DEF xm_mut_accum 0\n", 0) < 0)),
            "Self-test failed: MDATA directives missing from XAO1"
        ), begin
            {values, PRt, E1} = xal_parse_xao1('wire-rt'),
            nil
        end, fail_when(e1, ("Self-test XAO1 parse rt: " ++ e1)), begin
            {values, PObj2, E2} = xal_parse_xao1('wire-obj2'),
            nil
        end, fail_when(e2, ("Self-test XAO1 parse obj2: " ++ e2)), fail_when(
            case (not al_truthy(al_at('p-rt', 2))) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    al_at('p-obj2', 2)
            end,
            "Self-test failed: runtime detection mismatch"
        ), begin
            {values, QRt, E3} = xal_decode_xao2(xal_encode_xao2('p-rt')),
            nil
        end, fail_when(e3, ("Self-test XAO2 rt: " ++ e3)), begin
            {values, QObj2, E4} = xal_decode_xao2(xal_encode_xao2('p-obj2')),
            nil
        end, fail_when(e4, ("Self-test XAO2 obj2: " ++ e4)), bind_ok(td('td-err'), xal_mktemp_dir("xa_xao_selftest")), elf_path(xal_path_join(td, "selftest_elf")), begin
            {values, Stats, Lerr} = xal_link_xao_objects(['q-rt', 'q-obj2'], 'elf-path', 180224, 2),
            nil
        end),
        case al_truthy(lerr) of
            true ->
                xal_rm_temp_dir(td),
                {values, nil, ("Self-test link: " ++ lerr)};
            false ->
                St = sys_stat('elf-path'),
                IsExec = case al_truthy(St) of true -> (not ((al_nth(2, St) band 64) =:= 0)); false -> nil end,
                Exres = sys_exec(['elf-path'], ""),
                Rc = al_car(Exres),
                xal_rm_temp_dir(td),
                case (not al_truthy(IsExec)) of
                    true -> {values, nil, "Self-test failed: output ELF64 not executable"};
                    false -> case (not (Rc =:= 42)) of
                        true -> {values, nil, ("Self-test ELF64 exited with " ++ al_str(Rc) ++ ", expected 42")};
                        false -> {values, stats, nil}
                    end
                end
        end
    ).

%% Packs symbol names as an XAO2 global definition table (`[u32 off, u32 slen, sym]*`, every offset 0).
% -spec xal_st_defs_bin(xal_strlist(), xal_strlist()) -> string().
xal_st_defs_bin(Syms, Acc) ->
    case (Syms =:= nil orelse Syms =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            xal_st_defs_bin(
                al_cdr(Syms),
                [al_car(Syms) | [bytes_u32(al_len(al_car(Syms))) | al_cons(bytes_u32(0), Acc)]]
            )
    end.

%% A minimal user XaoObject for `xal-check-dup-syms`: global text defs and CAP_EXPORT masks.
% -spec xal_st_dup_obj(string(), xal_strlist(), xal_intmap()) -> list().
xal_st_dup_obj(ObjId, Syms, Cexp) ->
    al_vec([
        ObjId,
        nil,
        nil,
        "",
        "",
        "",
        "",
        xal_st_defs_bin(Syms, nil),
        "",
        "",
        "",
        "",
        "",
        "",
        "",
        "",
        "",
        "",
        xal_pack_u64_map(Cexp),
        "",
        nil,
        nil
    ]).

%% Wave-T14 linker checks: `__xa_tgen_meta` validation (a well-formed record and the retry marker accepted; a header
%% naming another function, an unconstrained header, a forged link list crossing modules, a private top-level link,
%% an out-of-range capability mask, a stub of the wrong arity or with `&rest`, a reserved `__xat_` name and a dotted
%% entry rejected) and template-instance COMDAT folding (two units defining one `__xat_` instance with equal exports
%% fold, unequal exports or a duplicate ordinary symbol fail the link).
% -spec xal_run_self_test_t14_tgen() -> string() | nil.
xal_run_self_test_t14_tgen() ->
    DefOk = "(defun (m/sort (a m/ord)) ((xs (list a))) -> (list a) (m/count xs 0))",
    StubOk = "(defun (m/count a) ((xs (list a)) (n i64)) -> i64 nil)",
    LinkOk = ("((\"m/count\" 2 0 0 nil " ++ StubOk ++ "))"),
    RecOk = ("(__xa_tgen_meta \"m/sort\" t " ++ DefOk ++ " " ++ LinkOk ++ " (\"length\"))"),
    RecCaps = ("(__xa_tgen_meta \"m/sort\" t " ++ DefOk ++ " ((\"m/count\" 2 1152921504606846975 1 nil (defun (m/count a) ((xs (list a)) (n i64)) -> i64 !io nil))) ())"),
    NoneOk = "(__xa_tgen_none \"m/sort\" \"it calls m/x\")",
    Bad = [
        ("(__xa_tgen_meta \"m/other\" t " ++ DefOk ++ " " ++ LinkOk ++ " ())"),
        ("(__xa_tgen_meta \"m/sort\" t (defun (m/sort a) ((xs (list a))) -> (list a) xs) " ++ LinkOk ++ " ())"),
        ("(__xa_tgen_meta \"m/sort\" t " ++ DefOk ++ " ((\"q/count\" 2 0 0 nil (defun (q/count a) ((xs (list a)) (n i64)) nil))) ())"),
        "(__xa_tgen_meta \"sort\" t (defun (sort (a ord)) ((xs (list a))) (cnt xs)) ((\"cnt\" 1 0 0 nil (defun cnt (xs) nil))) ())",
        ("(__xa_tgen_meta \"m/sort\" t " ++ DefOk ++ " ((\"m/count\" 2 0 4096 nil " ++ StubOk ++ ")) ())"),
        ("(__xa_tgen_meta \"m/sort\" t " ++ DefOk ++ " ((\"m/count\" 3 0 0 nil " ++ StubOk ++ ")) ())"),
        ("(__xa_tgen_meta \"m/sort\" t " ++ DefOk ++ " ((\"m/count\" 1 0 0 nil (defun m/count (&rest xs) nil))) ())"),
        "(__xa_tgen_meta \"m/s__xat_i64\" t (defun (m/s__xat_i64 (a m/ord)) ((x a)) x) nil ())",
        ("(__xa_tgen_meta \"m/sort\" t " ++ DefOk ++ " ((\"m/count\" 2 0 0 nil . " ++ StubOk ++ ")) ())"),
        ("(__xa_tgen_meta \"m/sort\" maybe " ++ DefOk ++ " " ++ LinkOk ++ " ())"),
        ("(__xa_tgen_meta \"m/sort\" t " ++ DefOk ++ " " ++ LinkOk ++ ")"),
        ("(__xa_tgen_meta \"m/sort\" t " ++ DefOk ++ " " ++ LinkOk ++ " (5))"),
        ("(__xa_tgen_meta \"m/sort\" t (defun (m/sort (a m/ord)) ((xs (list a))) -> i64) " ++ LinkOk ++ " ())"),
        ("(__XA_TGEN_META \"m/sort\" t " ++ DefOk ++ " " ++ LinkOk ++ " ())"),
        ("(__xa_tgen_meta \"m/sort\" t " ++ DefOk ++ " ((\"m/count\" 2 0 0 nil (defun (m/count a) ((xs (list a)) (n i64)) -> i64 nil 7))) ())"),
        "(__xa_tgen_none \"m/sort\" \"\")",
        "(__XA_TGEN_RETRY)"
    ],
    Inst = "xfn:m/sort__xat_i64",
    Gid = al_put(al_put(#{}, "m/sort__xat_i64", 1), "__xat_gid:m/sort__xat_i64", 77),
    O1 = xal_st_dup_obj("o11111111_", [Inst, "xfn:m/a"], Gid),
    O2 = xal_st_dup_obj("o22222222_", [Inst, "xfn:m/b"], Gid),
    O3 = xal_st_dup_obj("o33333333_", [Inst], #{}),
    O4 = xal_st_dup_obj("o44444444_", ["xfn:m/a"], #{}),
    O5 = xal_st_dup_obj("o55555555_", [Inst], al_put(Gid, "__xat_gid:m/sort__xat_i64", 78)),
    O6 = xal_st_dup_obj("o66666666_", [Inst], al_put(#{}, "m/sort__xat_i64", 1)),
    Clo = "xclo:m/sort__xat_str",
    O7 = xal_st_dup_obj("o77777777_", [Clo], al_put(#{}, "__xat_gid:m/sort__xat_str", 5)),
    O8 = xal_st_dup_obj("o88888888_", [Clo], al_put(#{}, "__xat_gid:m/sort__xat_str", 6)),
    case (not (al_truthy(xal_xif_valid_meta_p(RecOk)) andalso
        al_truthy(xal_xif_valid_meta_p(RecCaps)) andalso
        al_truthy(xal_xif_valid_meta_p(NoneOk)) andalso
        al_truthy(xal_xif_valid_meta_p("(__xa_tgen_retry)")))) of
        true -> "Self-test failed: XIF1 rejected a well-formed __xa_tgen_meta / __xa_tgen_none record or the retry marker";
        false -> case al_truthy(xal_st_any_valid_meta_p(Bad)) of
            true -> "Self-test failed: XIF1 accepted a malformed or forged Wave-T14 record";
            false -> case al_truthy(xal_xif_valid_meta_p("(__xa_tgen_retry 1)")) of
                true -> "Self-test failed: XIF1 accepted a malformed __xa_tgen_retry marker";
                false -> case (not al_null(xal_check_dup_syms([al_cons(0, O1), al_cons(1, O2)]))) of
                    true -> "Self-test failed: equal template instances in two units were not folded";
                    false -> case (not al_truthy(xal_st_has_p(xal_check_dup_syms([al_cons(0, O1), al_cons(1, O3)]), "different capability"))) of
                        true -> "Self-test failed: template instances with different exports were folded";
                        false -> case (not al_truthy(xal_st_has_p(xal_check_dup_syms([al_cons(0, O1), al_cons(1, O4)]), "is defined by both units"))) of
                            true -> "Self-test failed: an ordinary symbol defined by two units was accepted";
                            false -> case (not al_truthy(xal_st_has_p(xal_check_dup_syms([al_cons(0, O1), al_cons(1, O5)]), "differs between"))) of
                                true -> "Self-test failed: generated instances with different body identities were folded (t15c_comdat_assoc_mismatch_rej)";
                                false -> case (not al_truthy(xal_st_has_p(xal_check_dup_syms([al_cons(0, O1), al_cons(1, O6)]), "differs between"))) of
                                    true -> "Self-test failed: a generated instance without a body identity was folded";
                                    false -> case (not al_truthy(xal_st_has_p(xal_check_dup_syms([al_cons(0, O7), al_cons(1, O8)]), "differs between"))) of
                                        true -> "Self-test failed: generated closures with different body identities were folded (t15c_comdat_closure_mismatch_rej)";
                                        false -> case (not (al_truthy(xal_comdat_sym_p(Inst)) andalso
                                            al_truthy(xal_comdat_sym_p("xclo:m/sort__xat_str")) andalso
                                            (not al_truthy(xal_comdat_sym_p("xfn:m/sort"))) andalso
                                            (not al_truthy(xal_comdat_sym_p("xa_top_x__xat_i64"))))) of
                                            true -> "Self-test failed: COMDAT symbol classification";
                                            false -> case (not ((xal_stub_cap_mask(al_car(parse_lisp("(defun f (x) -> i64 (!io !fs-ro) nil)"))) =:= 3) andalso
                                                (xal_stub_cap_mask(al_car(parse_lisp("(defun __xat_impl_a_b_c (x) -> i64 nil)"))) =:= 0))) of
                                                true -> "Self-test failed: S-stub capability mask";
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
    end.

%% True when some metadata text of a list passes `xal-xif-valid-meta-p`.
% -spec xal_st_any_valid_meta_p(xal_strlist()) -> boolean().
xal_st_any_valid_meta_p(Ms) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> nil;
        false -> case al_truthy(xal_xif_valid_meta_p(al_car(Ms))) of
            true -> true;
            false -> xal_st_any_valid_meta_p(al_cdr(Ms))
        end
    end.

%% True when `s` is a string containing `needle`.
% -spec xal_st_has_p(any(), string()) -> boolean().
xal_st_has_p(S, Needle) ->
    (is_list(S) andalso (string_find(S, Needle, 0) >= 0)).

%% The Wave-T14 library unit of the cross-unit checks: module `t14lib` with a trait, two impls, a public constrained
%% generic whose closure holds private templates (`sort-loop`, `insert-ord`) and private linked functions (the
%% unconstrained generic `count-up`, the effectful `say`), and a public non-template helper.
% -spec xal_st_t14_lib() -> string().
xal_st_t14_lib() ->
    ("(module t14lib (export Ord cmp sort-ord show-max describe)\n" ++ "  (trait (Ord a) (cmp ((x a) (y a)) -> i64))\n" ++ "  (impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 (cond ((< x y) -1) ((> x y) 1) (t 0))))\n" ++ "  (impl (Ord str) (def cmp ((x str) (y str)) -> i64 (cond ((< (len x) (len y)) -1) ((> (len x) (len y)) 1) (t 0))))\n" ++ "  (def- (insert-ord (a Ord)) ((x a) (ys (list a))) -> (list a)\n" ++ "    (cond ((null ys) (list x)) ((<= (cmp x (car ys)) 0) (cons x ys)) (t (cons (car ys) (insert-ord x (cdr ys))))))\n" ++ "  (def- (count-up a) ((xs (list a)) (n i64)) -> i64 (if (null xs) n (count-up (cdr xs) (+ n 1))))\n" ++ "  (def- (sort-loop (a Ord)) ((xs (list a)) (acc (list a))) -> (list a)\n" ++ "    (if (null xs) acc (sort-loop (cdr xs) (insert-ord (car xs) acc))))\n" ++ "  (def (sort-ord (a Ord)) ((xs (list a))) -> (list a) (if (< (count-up xs 0) 2) xs (sort-loop xs nil)))\n" ++ "  (def- (say a) ((x a)) -> a !io (progn (if nil (print x) nil) x))\n" ++ "  (def (show-max (a Ord)) ((x a) (y a)) -> a !io (say (if (>= (cmp x y) 0) x y)))\n" ++ "  (def describe ((n i64)) -> str (cat \"n=\" (str n))))\n").

%% Wave-T14 across real units on `targets`: three units instantiate one library's constrained generic (two of them at
%% the same `i64` specializations, the effectful `show-max` included, folded at link, and one at a struct its own impl
%% declares), and every soundness
%% guard fails closed: a caller naming a private template or private linked function, redefining a linked name,
%% instantiating without an impl, calling an effectful instance from a pure function, or a unit redefining a
%% sibling module's public symbol.
% !caps: (!io !fs !exec !actors !try)
% -spec xal_st_xif_t14_cross_unit(string(), string()) -> any().
xal_st_xif_t14_cross_unit(Comp, Qemu) ->
    Lib = xal_st_t14_lib(),
    Tgts = ["x86_64-linux", "aarch64-linux"],
    Imp = "(import t14lib :as a)\n",
    case xal_st_xif_build_on(
        Comp,
        "t14 cross-unit constrained generic (3 callers, folded i64 instance, caller-local impl)",
        [
            Lib,
            (Imp ++ "(def main () -> list !io (list (a/sort-ord (list 3 1 2)) (c-run) (d-run) (a/show-max 4 9)))\n"),
            (Imp ++ "(def c-run () -> list !io (list (a/sort-ord (list 9 4)) (a/sort-ord (list \"bb\" \"a\")) (a/describe 7) (a/show-max 2 5)))\n"),
            (Imp ++ "(struct MyRec (k i64) (tag str))\n" ++ "(impl (a/Ord MyRec) (def cmp ((x MyRec) (y MyRec)) -> i64 (- (MyRec-k x) (MyRec-k y))))\n" ++ "(def- tags ((rs (list MyRec)) (acc (list str))) -> (list str)\n" ++ "  (if (null rs) (reverse acc) (tags (cdr rs) (cons (MyRec-tag (car rs)) acc))))\n" ++ "(def d-run () -> (list str) (tags (a/sort-ord (list (make-MyRec 3 \"c\") (make-MyRec 1 \"a\") (make-MyRec 2 \"b\"))) nil))\n")
        ],
        "((1 2 3) ((4 9) (\"a\" \"bb\") \"n=7\" 5) (\"a\" \"b\" \"c\") 9)",
        nil,
        Tgts,
        Qemu
    ) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xal_st_xif_build(
                Comp,
                "t14 private template named by a caller",
                [Lib, "(def main () -> list (t14lib/insert-ord 1 (t14lib/sort-ord (list 2))))\n"],
                "is private to the separately compiled unit",
                true
            ) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case xal_st_xif_build(
                        Comp,
                        "t14 private linked function named by a caller",
                        [Lib, "(def main () -> i64 (+ (t14lib/count-up (list 1) 0) (len (t14lib/sort-ord (list 2 1)))))\n"],
                        "is private to the separately compiled unit",
                        true
                    ) of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case xal_st_xif_build(
                                Comp,
                                "t14 caller redefining a linked name",
                                [Lib, "(defun t14lib/count-up (xs n) 99)\n(def main () -> list (t14lib/sort-ord (list 2 1)))\n"],
                                "which a constrained generic of a separately compiled unit calls",
                                true
                            ) of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    case xal_st_xif_build(
                                        Comp,
                                        "t14 instantiation without an impl",
                                        [Lib, (Imp ++ "(def main () -> list (a/sort-ord (list (quote x) (quote y))))\n")],
                                        "does not implement trait",
                                        true
                                    ) of
                                        AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                        _ ->
                                            case xal_st_xif_build(
                                                Comp,
                                                "t14 effectful instance in a pure caller",
                                                [Lib, (Imp ++ "(def main () -> i64 (a/show-max 3 8))\n")],
                                                "requires !io",
                                                true
                                            ) of
                                                AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                _ ->
                                                    xal_st_xif_build(
                                                        Comp,
                                                        "t14 unit redefining a sibling module's public symbol",
                                                        [
                                                            Lib,
                                                            "(def t14lib/describe ((n i64)) -> str \"forged\")\n(def main () -> str (t14lib/describe 1))\n"
                                                        ],
                                                        "is defined by both units",
                                                        true
                                                    )
                                            end
                                    end
                            end
                    end
            end
    end.

%% Build a minimal synthetic ELF64 with RW `PT_LOAD`, `.shstrtab`, and optional `.bss` `Elf64_Shdr` for self-testing.
% local
% -spec xal_st_synth_dbg_elf(boolean(), integer(), integer(), integer()) -> string().
xal_st_synth_dbg_elf(WithBss, EiClass, EiData, BssAddr) ->
    Shnum = case al_truthy(WithBss) of
        true -> 3;
        false -> 2
    end,
    Shstrndx = case al_truthy(WithBss) of
        true -> 2;
        false -> 1
    end,
    Ehdr = bytes_concat(
        [
            bytes_byte(127),
            "ELF",
            bytes_byte(EiClass),
            bytes_byte(EiData),
            xal_zeros(34),
            bytes_u64(192),
            xal_zeros(10),
            bytes_byte(64),
            bytes_byte(0),
            bytes_byte(Shnum),
            bytes_byte(0),
            bytes_byte(Shstrndx),
            bytes_byte(0)
        ]
    ),
    PhRx = xal_zeros(56),
    PhRw = bytes_concat(
        [
            bytes_u32(1),
            bytes_u32(6),
            bytes_u64(0),
            bytes_u64(4194304),
            bytes_u64(4194304),
            bytes_u64(4096),
            bytes_u64(184320),
            bytes_u64(4096)
        ]
    ),
    Shstr = bytes_concat([bytes_byte(0), ".bss", bytes_byte(0), ".shstrtab", bytes_byte(0)]),
    ShNull = xal_zeros(64),
    ShBss = bytes_concat(
        [
            bytes_u32(1),
            bytes_u32(8),
            bytes_u64(3),
            bytes_u64(BssAddr),
            bytes_u64(4096),
            bytes_u64(180224),
            xal_zeros(24)
        ]
    ),
    ShStr = bytes_concat(
        [
            bytes_u32(6),
            bytes_u32(3),
            bytes_u64(0),
            bytes_u64(0),
            bytes_u64(176),
            bytes_u64(16),
            xal_zeros(24)
        ]
    ),
    case al_truthy(WithBss) of
        true -> bytes_concat([Ehdr, PhRx, PhRw, Shstr, ShNull, ShBss, ShStr]);
        false -> bytes_concat([Ehdr, PhRx, PhRw, Shstr, ShNull, ShStr])
    end.

%% Rewrite `p_vaddr`, `p_memsz`, `.bss` `sh_addr`, and `.bss` `sh_size` in a synthetic ELF64 fixture.
% local
% -spec xal_st_patch_elf_ranges(string(), integer(), integer(), integer(), integer()) -> string().
xal_st_patch_elf_ranges(Bs, Pv, Pm, Sa, Ss) ->
    bytes_concat(
        [
            al_sub(Bs, 0, 136),
            bytes_u64(Pv),
            al_sub(Bs, 144, 160),
            bytes_u64(Pm),
            al_sub(Bs, 168, 272),
            bytes_u64(Sa),
            al_sub(Bs, 280, 288),
            bytes_u64(Ss),
            al_sub(Bs, 296, al_len(Bs))
        ]
    ).

%% Verify `-g` / `--debug-prefix-map` CLI parity across all 6 targets, non-Linux `--acr` rejection, and ELF64 `.bss` shdr sync.
% !caps: !try
% -spec xal_st_dbg_parity() -> string() | nil.
xal_st_dbg_parity() ->
    OkMac = xal_err_of(
        xal_parse_cli(
            [
                "--target",
                "aarch64-apple-darwin",
                "-g",
                "--debug-prefix-map",
                "/a=/b",
                "--debug-prefix-map",
                "/c=/d"
            ],
            xal_default_cli_opts()
        )
    ),
    OkIos = xal_err_of(
        xal_parse_cli(
            ["--target", "aarch64-apple-ios", "-g", "--debug-prefix-map", "/a=/b"],
            xal_default_cli_opts()
        )
    ),
    OkSim = xal_err_of(xal_parse_cli(["--target", "aarch64-apple-ios-sim", "-g"], xal_default_cli_opts())),
    OkWin = xal_err_of(
        xal_parse_cli(
            ["--target", "x86_64-pc-windows-msvc", "-g", "--debug-prefix-map", "/x=/y"],
            xal_default_cli_opts()
        )
    ),
    OkAcrLin = xal_err_of(xal_parse_cli(["--target", "x86_64-linux", "--acr", "-g"], xal_default_cli_opts())),
    OkAcrA64 = xal_err_of(xal_parse_cli(["--target", "aarch64-linux", "--acr-coop", "-g"], xal_default_cli_opts())),
    BadMap = xal_err_of(
        xal_parse_cli(
            ["--target", "aarch64-apple-darwin", "--debug-prefix-map", "/a=/b"],
            xal_default_cli_opts()
        )
    ),
    BadAcrMac = xal_err_of(xal_parse_cli(["--target", "aarch64-apple-darwin", "--acr-coop", "-g"], xal_default_cli_opts())),
    BadAcrIos = xal_err_of(xal_parse_cli(["--target", "aarch64-apple-ios", "--acr", "-g"], xal_default_cli_opts())),
    BadAcrWin = xal_err_of(xal_parse_cli(["--target", "x86_64-pc-windows-msvc", "--acr", "-g"], xal_default_cli_opts())),
    Mopts = begin
        {values, O, _E} = xal_parse_cli(
            [
                "--target",
                "aarch64-apple-darwin",
                "-g",
                "--debug-prefix-map",
                "/a=/b",
                "--debug-prefix-map",
                "/c=/d"
            ],
            xal_default_cli_opts()
        ),
        O
    end,
    Dflags = case al_truthy(Mopts) of
        true -> xal_dbg_obj_cli_flags(al_at(Mopts, 9), "/wd", ["/wd/main.aln", "/wd/lib.aln"]);
        false -> nil
    end,
    Elf0 = xal_st_synth_dbg_elf(true, 2, 1, 4198400),
    ElfSame = xal_dbg_patch_elf_bss_size(Elf0, 180224),
    ElfBig = xal_dbg_patch_elf_bss_size(Elf0, 524288),
    ElfNobss = xal_dbg_patch_elf_bss_size(xal_st_synth_dbg_elf(nil, 2, 1, 4198400), 524288),
    ElfCls32 = xal_dbg_patch_elf_bss_size(xal_st_synth_dbg_elf(true, 1, 1, 4198400), 524288),
    ElfBe = xal_dbg_patch_elf_bss_size(xal_st_synth_dbg_elf(true, 2, 2, 4198400), 524288),
    ElfDrift = xal_dbg_patch_elf_bss_size(xal_st_synth_dbg_elf(true, 2, 1, 4198408), 524288),
    case (al_truthy(OkMac) orelse
        al_truthy(OkIos) orelse
        al_truthy(OkSim) orelse
        al_truthy(OkWin) orelse
        al_truthy(OkAcrLin) orelse
        al_truthy(OkAcrA64)) of
        true -> ("dbg-parity self-test: valid -g target rejected: " ++ al_str(case OkMac of
    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
    _ ->
        case OkIos of
            AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
            _ ->
                case OkSim of
                    AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                    _ ->
                        case OkWin of
                            AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                            _ ->
                                case OkAcrLin of AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5; _ -> OkAcrA64 end
                        end
                end
        end
end));
        false -> case (BadMap =:= nil orelse BadMap =:= []) of
            true -> "dbg-parity self-test: --debug-prefix-map without -g was not rejected";
            false -> case ((BadAcrMac =:= nil orelse BadAcrMac =:= []) orelse
                (BadAcrIos =:= nil orelse BadAcrIos =:= []) orelse
                (BadAcrWin =:= nil orelse BadAcrWin =:= [])) of
                true -> "dbg-parity self-test: non-Linux --acr/--acr-coop was not rejected";
                false -> case (not (Dflags =:= [
                    "--debug-comp-dir",
                    "/wd",
                    "--debug-src",
                    "/wd/main.aln",
                    "--debug-src",
                    "/wd/lib.aln",
                    "--debug-map",
                    "/a=/b",
                    "--debug-map",
                    "/c=/d"
                ])) of
                    true -> ("dbg-parity self-test: unexpected obj CLI debug flags: " ++ al_str(Dflags));
                    false -> case (not (ElfSame =:= Elf0)) of
                        true -> "dbg-parity self-test: --bss-size 180224 mutated ELF bytes";
                        false -> case ((ElfBig =:= nil orelse ElfBig =:= []) orelse
                            (not (al_len(ElfBig) =:= al_len(Elf0))) orelse
                            (not (xal_elf_u64le(ElfBig, 160) =:= 528384)) orelse
                            (not (xal_elf_u64le(ElfBig, 288) =:= 524288)) orelse
                            (not (al_sub(ElfBig, 0, 160) =:= al_sub(Elf0, 0, 160))) orelse
                            (not (al_sub(ElfBig, 168, 288) =:= al_sub(Elf0, 168, 288))) orelse
                            (not (al_sub(ElfBig, 296, al_len(ElfBig)) =:= al_sub(Elf0, 296, al_len(Elf0))))) of
                            true -> "dbg-parity self-test: ELF64 PT_LOAD/.bss sh_size patch mismatch";
                            false -> case ((not (ElfNobss =:= nil orelse ElfNobss =:= [])) orelse
                                (not (ElfCls32 =:= nil orelse ElfCls32 =:= [])) orelse
                                (not (ElfBe =:= nil orelse ElfBe =:= [])) orelse
                                (not (ElfDrift =:= nil orelse ElfDrift =:= []))) of
                                true -> "dbg-parity self-test: invalid ELF64 header or misaligned .bss did not fail closed";
                                false -> case (not (xal_elf_u64le((bytes_u32(0) ++ bytes_u32(268435456)), 0) =:= -1)) of
                                    true -> "dbg-parity self-test: xal-elf-u64le did not reject >= 2^60 value";
                                    false -> case (not al_null(xal_dbg_patch_elf_bss_size(
                                        xal_st_patch_elf_ranges(Elf0, 0, 1152921504606846875, 0, 1152921504606846875),
                                        524288
                                    ))) of
                                        true -> "dbg-parity self-test: xal-dbg-patch-elf-bss-size did not reject p_memsz+delta 61-bit wrap";
                                        false -> case (not al_null(xal_dbg_patch_elf_bss_size(
                                            xal_st_patch_elf_ranges(
                                                Elf0,
                                                576460752303423488,
                                                576460752303423488,
                                                576460752303423488,
                                                576460752303423488
                                            ),
                                            524288
                                        ))) of
                                            true -> "dbg-parity self-test: xal-dbg-patch-elf-bss-size did not reject vaddr+memsz 61-bit wrap";
                                            false -> case (not al_null(xa_xao_ae_evex(xal_bytes_of([98, 13, 125, 72, 111, 192]), 0, 0, 6))) of
                                                true -> "dbg-parity self-test: xa-xao-ae-evex accepted reserved P0[3:2] bits";
                                                false -> case (not al_null(xa_xao_ae_evex(xal_bytes_of([98, 1, 121, 72, 111, 192]), 0, 0, 6))) of
                                                    true -> "dbg-parity self-test: xa-xao-ae-evex accepted reserved P1[2]==0 bit";
                                                    false -> case al_truthy(al_at(xa_xao_ae_def_offs((bytes_u32(0) ++ bytes_u32(99) ++ "abc"), 0, nil), 0)) of
                                                        true -> "dbg-parity self-test: xa-xao-ae-def-offs did not fail closed on truncated slen";
                                                        false -> case al_truthy(begin
                                                            Wdef = (bytes_u32(0) ++ bytes_u32(10) ++ "__air_w_f1"),
                                                            Rdup = xa_xao_abi_entry_owners_bin((Wdef ++ Wdef), 0, al_wrap((2 * al_len(Wdef))), 0, #{}),
                                                            al_null(al_at(Rdup, 1))
                                                        end) of
                                                            true -> "dbg-parity self-test: duplicate __air_w_* within one object was not rejected";
                                                            false -> case al_truthy(begin
                                                                Obj = xal_build_obj(
                                                                    "o_trunc_",
                                                                    nil,
                                                                    nil,
                                                                    xal_bytes_of([195]),
                                                                    nil,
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
                                                                BadObj = al_put(Obj, 7, (bytes_u32(0) ++ bytes_u32(99) ++ "ab")),
                                                                BadRaw = xal_encode_xao2(BadObj),
                                                                {values, Dec, _Err} = xal_decode_xao2_safe(BadRaw),
                                                                (not (Dec =:= nil orelse Dec =:= []))
                                                            end) of
                                                                true -> "dbg-parity self-test: truncated XAO2 text_defs was not rejected at decode";
                                                                false -> case al_truthy(begin
                                                                    Z16 = xal_bytes_of([0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0]),
                                                                    O0 = xal_build_obj(
                                                                        "o_xclo_",
                                                                        nil,
                                                                        nil,
                                                                        xal_bytes_of([195]),
                                                                        nil,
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
                                                                    O16 = xal_build_obj(
                                                                        "o_xclo16_",
                                                                        nil,
                                                                        nil,
                                                                        xal_bytes_of([195]),
                                                                        nil,
                                                                        nil,
                                                                        "",
                                                                        nil,
                                                                        "",
                                                                        nil,
                                                                        Z16,
                                                                        nil,
                                                                        nil,
                                                                        nil
                                                                    ),
                                                                    BEmpty = xal_encode_xao2(al_put(O0, 15, (bytes_u32(0) ++ bytes_u32(6) ++ "xclo:f"))),
                                                                    BPart = xal_encode_xao2(al_put(O16, 15, (bytes_u32(8) ++ bytes_u32(6) ++ "xclo:f"))),
                                                                    BMax = xal_encode_xao2(al_put(O16, 15, (bytes_u32(4294967295) ++ bytes_u32(6) ++ "xclo:f"))),
                                                                    BOk = xal_encode_xao2(al_put(O16, 15, (bytes_u32(0) ++ bytes_u32(6) ++ "xclo:f"))),
                                                                    case begin
                                                                        {values, D1, _E1} = xal_decode_xao2_safe(BEmpty),
                                                                        (not (D1 =:= nil orelse D1 =:= []))
                                                                    end of
                                                                        AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                                        _ ->
                                                                            case begin
                                                                                {values, D2, _E2} = xal_decode_xao2_safe(BPart),
                                                                                (not (D2 =:= nil orelse D2 =:= []))
                                                                            end of
                                                                                AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                                                                                _ ->
                                                                                    case begin
                                                                                        {values, D3, _E3} = xal_decode_xao2_safe(BMax),
                                                                                        (not (D3 =:= nil orelse D3 =:= []))
                                                                                    end of
                                                                                        AlOr_8 when AlOr_8 =/= nil, AlOr_8 =/= false -> AlOr_8;
                                                                                        _ ->
                                                                                            begin
                                                                                                {values, D4, _E4} = xal_decode_xao2_safe(BOk),
                                                                                                (D4 =:= nil orelse D4 =:= [])
                                                                                            end
                                                                                    end
                                                                            end
                                                                    end
                                                                end) of
                                                                    true -> "dbg-parity self-test: XAO2 xclo_defs .cdata offset bounds check failed";
                                                                    false -> case (al_truthy(xa_xao_ae_worker_kind_ok_p("raw-f64-v2", "x86_64-pc-windows-msvc", [f64, f64], [f64])) orelse
                                                                        al_truthy(xa_xao_ae_worker_kind_ok_p("raw-mv", "x86_64-linux", [i64], [i64, i64, i64, i64, i64])) orelse
                                                                        al_truthy(xa_xao_ae_worker_kind_ok_p(
                                                                            "raw-mv",
                                                                            "x86_64-pc-windows-msvc",
                                                                            [f64],
                                                                            [f64, f64, f64, f64, f64, f64, f64]
                                                                        )) orelse
                                                                        (not al_truthy(xa_xao_ae_worker_kind_ok_p(
                                                                            "raw-mv",
                                                                            "aarch64-linux",
                                                                            [i64],
                                                                            [i64, i64, i64, i64, i64, i64, i64, i64]
                                                                        ))) orelse
                                                                        (not al_truthy(xa_xao_ae_worker_kind_ok_p("raw-f64-v2", "x86_64-linux", [f64, f64], [f64])))) of
                                                                        true -> "dbg-parity self-test: XIF1 target-aware raw-f64-v2/raw-mv worker-kind check failed";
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

%% Verify cgroup v1/v2 CPU + memory auto-worker parsing, 61-bit overflow safety, period-0 guard, and path sanitization.
% !caps: (!fs-ro !try)
% -spec xal_st_cgroup_workers() -> string() | nil.
xal_st_cgroup_workers() ->
    Huge = "99999999999999999999999999999999999999999999999999",
    Cg1 = "4:cpuset:/cs\n5:cpu,cpuacct:/dock/c1\n6:memory:/dock/m1/\r\n",
    Dw = xal_default_workers(),
    case ((not (xal_parse_cg_mem_bytes("805306368\n") =:= 805306368)) orelse
        (not (xal_parse_cg_mem_bytes("max\n") =:= -1)) orelse
        (not (xal_parse_cg_mem_bytes("2305843009213693952\n") =:= -2)) orelse
        (not (xal_parse_cg_mem_bytes("2305843009213698048\n") =:= -2)) orelse
        (not (xal_parse_cg_mem_bytes("9223372036854771712\n") =:= -2)) orelse
        (not (xal_parse_cg_mem_bytes((Huge ++ "\n")) =:= -2)) orelse
        (not (xal_parse_cg_mem_bytes("0abc") =:= -1)) orelse
        (not (xal_parse_cg_mem_bytes("123 456") =:= -1)) orelse
        (not (xal_parse_cg_mem_bytes("  \n") =:= -1))) of
        true -> "cgroup-workers self-test: xal-parse-cg-mem-bytes overflow or malformed-input check failed";
        false -> case ((not (xal_parse_cg2_cpu_max("max 100000\n") =:= -1)) orelse
            (not (xal_parse_cg2_cpu_max("0 100000\n") =:= 1)) orelse
            (not (xal_parse_cg2_cpu_max("50000 100000\n") =:= 1)) orelse
            (not (xal_parse_cg2_cpu_max("200000 100000\n") =:= 2)) orelse
            (not (xal_parse_cg2_cpu_max("250000 100000\n") =:= 2)) orelse
            (not (xal_parse_cg2_cpu_max("100000 0\n") =:= -1)) orelse
            (not (xal_parse_cg2_cpu_max((Huge ++ " 100000\n")) =:= -1)) orelse
            (not (xal_parse_cg2_cpu_max(("100000 " ++ Huge ++ "\n")) =:= -1)) orelse
            (not (xal_parse_cg2_cpu_max("100000\n") =:= -1)) orelse
            (not (xal_parse_cg2_cpu_max("100000 100000 extra\n") =:= -1)) orelse
            (not (xal_parse_cg2_cpu_max("  \n") =:= -1))) of
            true -> "cgroup-workers self-test: xal-parse-cg2-cpu-max edge-case check failed";
            false -> case ((not (xal_parse_cg1_cpu_quota("-1\n", "100000\n") =:= -1)) orelse
                (not (xal_parse_cg1_cpu_quota("0\n", "100000\n") =:= 1)) orelse
                (not (xal_parse_cg1_cpu_quota("50000\n", "100000\n") =:= 1)) orelse
                (not (xal_parse_cg1_cpu_quota("300000\n", "100000\n") =:= 3)) orelse
                (not (xal_parse_cg1_cpu_quota("100000\n", "0\n") =:= -1)) orelse
                (not (xal_parse_cg1_cpu_quota((Huge ++ "\n"), "100000\n") =:= -1)) orelse
                (not (xal_parse_cg1_cpu_quota("", "100000\n") =:= -1)) orelse
                (not (xal_parse_cg1_cpu_quota("100000\n", "") =:= -1))) of
                true -> "cgroup-workers self-test: xal-parse-cg1-cpu-quota edge-case check failed";
                false -> case ((not (xal_cg_sanitize_path("/") =:= "")) orelse
                    (not (xal_cg_sanitize_path("/a/b/\r") =:= "/a/b")) orelse
                    (not al_null(xal_cg_sanitize_path("/a/../b"))) orelse
                    (not al_null(xal_cg_sanitize_path("rel/path"))) orelse
                    (not (xal_cg_find_v2_path("0::/user.slice/x\n") =:= "/user.slice/x")) orelse
                    (not (xal_cg_find_v1_path(Cg1, "cpu") =:= "/dock/c1")) orelse
                    (not (xal_cg_find_v1_path(Cg1, "memory") =:= "/dock/m1"))) of
                    true -> "cgroup-workers self-test: cgroup path extraction or sanitization failed";
                    false -> case ((not (xal_compute_default_workers(166, 158000000, -1, -1) =:= 12)) orelse
                        (not (xal_compute_default_workers(166, 158000000, 786432, -1) =:= 4)) orelse
                        (not (xal_compute_default_workers(166, 158000000, -1, 1) =:= 1)) orelse
                        (not (xal_compute_default_workers(166, 158000000, -1, 2) =:= 2)) orelse
                        (not (xal_compute_default_workers(0, 158000000, -1, 1) =:= 1)) orelse
                        (not (xal_compute_default_workers(166, -2, -1, -1) =:= 12)) orelse
                        (not (xal_compute_default_workers(2, 158000000, -1, 8) =:= 2)) orelse
                        (Dw < 1) orelse
                        (Dw > 12)) of
                        true -> "cgroup-workers self-test: xal-compute-default-workers or live xal-default-workers failed";
                        false -> nil
                    end
                end
            end
        end
    end.

%% Verify parallel compile jobs always report the lowest-index failing unit even when LPT dispatches larger later units first.
% !caps: (!io !fs !exec !actors !try)
% -spec xal_st_comp_err_order() -> string() | nil.
xal_st_comp_err_order() ->
    MkJob = fun(Idx, Nm, Sz) -> al_vec([
            user,
            "",
            ("/nonexistent/xal_st_" ++ Nm),
            ("o" ++ al_str(Idx) ++ "_"),
            al_vec([Nm, "", "/tmp", Idx, "0000000000000000", Nm, "x86_64-linux", ""]),
            "/tmp/xal_st_unused.xao2",
            Sz,
            ""
        ]) end,
    Jobs = [MkJob(0, "u0.aln", 10), MkJob(1, "u1.aln", 50), MkJob(2, "u2.aln", 200), MkJob(3, "u3.aln", 500)],
    Tagged = xal_tag_comp_jobs(Jobs, 0, nil),
    Pick = xal_comp_take_earliest(lists:reverse(Tagged), 3, nil, nil),
    P0 = al_car(Pick),
    Err2 = xal_run_compile_jobs(Jobs, 2),
    Err4 = xal_run_compile_jobs(Jobs, 4),
    Want = "Source changed during XAO build: u0.aln",
    case ((P0 =:= nil orelse P0 =:= []) orelse
        (not (al_at(P0, 0) =:= 0)) orelse
        (not (xal_list_len(al_cdr(Pick)) =:= 2))) of
        true -> "comp-err-order self-test: xal-comp-take-earliest failed to pick lowest index and prune >= limit";
        false -> case (not (Err2 =:= Want)) of
            true -> ("comp-err-order self-test (--workers 2): expected " ++ Want ++ ", got " ++ case Err2 of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> "nil" end);
            false -> case (not (Err4 =:= Want)) of
                true -> ("comp-err-order self-test (--workers 4): expected " ++ Want ++ ", got " ++ case Err4 of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> "nil" end);
                false -> nil
            end
        end
    end.

%% Verify CLI hardening: --acr/--acr-coop conflict in both orders, --self-test rejecting build-only flags, and absolute TMPDIR fallback.
% !caps: (!io !fs !exec !try)
% -spec xal_st_cli_hardening() -> string() | nil.
xal_st_cli_hardening() ->
    {values, O1, E1} = xal_parse_cli(["--acr", "--acr-coop"], xal_default_cli_opts()),
    {values, O2, E2} = xal_parse_cli(["--acr-coop", "--acr"], xal_default_cli_opts()),
    Bin = al_car(sys_argv()),
    RMan = sys_exec([Bin, "--self-test", "--manifest", "/nonexistent"], ""),
    RO2 = sys_exec([Bin, "--self-test", "-O2"], ""),
    RTmp = sys_exec(
        [
            "/bin/sh",
            "-c",
            "TMPDIR=rel_bad_tmpdir; export TMPDIR; PATH=/usr/bin:/bin; td=${TMPDIR:-/tmp}; case \"$td\" in /*) ;; *) td=/tmp;; esac; d=$(mktemp -d -- \"${td%/}/xal_st_tmp.XXXXXX\") && chmod 700 \"$d\" && printf %s \"$d\" && rm -rf -- \"$d\""
        ],
        ""
    ),
    case ((not (O1 =:= nil orelse O1 =:= [])) orelse (E1 =:= nil orelse E1 =:= [])) of
        true -> "cli-hardening self-test: --acr --acr-coop was not rejected";
        false -> case ((not (O2 =:= nil orelse O2 =:= [])) orelse (E2 =:= nil orelse E2 =:= [])) of
            true -> "cli-hardening self-test: --acr-coop --acr was not rejected";
            false -> case (al_car(RMan) =:= 0) of
                true -> "cli-hardening self-test: --self-test --manifest was not rejected";
                false -> case (al_car(RO2) =:= 0) of
                    true -> "cli-hardening self-test: --self-test -O2 was not rejected";
                    false -> case ((not (al_car(RTmp) =:= 0)) orelse
                        (string_find(al_car(al_cdr(RTmp)), "/tmp/xal_st_tmp.", 0) < 0)) of
                        true -> "cli-hardening self-test: relative TMPDIR did not fall back to /tmp";
                        false -> nil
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

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

