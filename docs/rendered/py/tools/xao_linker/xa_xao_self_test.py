# [Alien pure view (python) | 51 fns, 0 structs | 14 effectful]
# effects: sys-exec=6
from __future__ import annotations
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))
def al_truthy(x): return x is not None and x is not False  # only nil is false (0, "", [] are true)
def al_bool(x): return True if x else None  # Alien predicates return True or None (nil)
def al_num_eq(a, b): return type(a) is type(b) and type(a) in (int, float) and a == b  # =: strict numeric equality (bool != int, int != float)
def al_or(a, b): return a if al_truthy(a) else b()  # Alien `or`: first non-nil operand
def al_eq(a, b):  # eq: identity (integers by value; bool != int, int != float); returns True or None
    if a is b: return True
    if (a is None or a is False) and (b is None or b is False): return True
    return True if (type(a) is int and type(b) is int and a == b) else None
def al_equal(a, b):  # equal: structural (bool != int, int != float, NaN != NaN, type-exact dict keys); returns True or None
    if (a is None or a is False) and (b is None or b is False): return True
    if type(a) is not type(b): return None
    if type(a) is float: return True if a == b else None
    if isinstance(a, (list, tuple)): return True if len(a) == len(b) and all(al_equal(x, y) is True for x, y in zip(a, b)) else None
    if isinstance(a, dict):
        if len(a) != len(b): return None
        bm = {(type(bk), bk): (bk, bv) for bk, bv in b.items()}
        for k, v in a.items():
            hit = bm.get((type(k), k))
            if hit is None or al_equal(k, hit[0]) is not True or al_equal(v, hit[1]) is not True: return None
        return True
    if hasattr(a, "__dataclass_fields__"): return True if all(al_equal(getattr(a, f), getattr(b, f)) is True for f in a.__dataclass_fields__) else None
    return True if (a is b or a == b) else None
def al_at(v, i):  # at: string -> byte code; negative i counts from the end (out of range raises as for vec; a list `at` yields nil)
    if v is None: return None
    return v.encode("utf-8", "surrogateescape")[i] if isinstance(v, str) else v[i]
def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count
    return 0 if v is None else (len(v.encode("utf-8", "surrogateescape")) if isinstance(v, str) else len(v))
def al_sub(s, i, j):  # sub: byte-string slice; bytes that are not valid UTF-8 are kept as surrogate escapes
    if not isinstance(s, str): return s[i:j]
    return s.encode("utf-8", "surrogateescape")[i:j].decode("utf-8", "surrogateescape")
def al_map_get_or(m, k, d):  # preserves nil values when key is present
    if not isinstance(m, dict): raise TypeError("map-get-or: expected map")
    return m[k] if k in m else d
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Self-test helper appending an x86-64 RIP-relative instruction prefix, 4-byte placeholder, and TEXT_REL32 record.
def xal_emit_rip(code_rev: XalStrlist, rels_rev: list[XalIntstrpair], cur_len: int, pfx_bytes: str, sym_2: str):
    plen = al_len(pfx_bytes)
    rel_off = al_wrap((cur_len + plen))
    nc = cons(bytes_u32(0), cons(pfx_bytes, code_rev))
    nr = cons(cons(rel_off, sym_2), rels_rev)
    return (nc, nr, al_wrap((rel_off + 4)))

# Self-test helper appending literal machine code bytes to the synthetic object code buffer.
def xal_emit_raw(code_rev: XalStrlist, cur_len: int, b: str):
    return (cons(b, code_rev), al_wrap((cur_len + al_len(b))))

# Construct a synthetic x86-64 XaoObject verifying global bounds, exports table, and cross-object relocations (returns exit code 42).
def xal_self_test_build_obj2() -> list[Any]:
    return xal_binds(
        ((c1(r1, l1))(xal_emit_rip(None, None, 0, xal_bytes_of([72, 141, 5]), "xg_const_val")))(
            c2(l2)(xal_emit_raw(c1, l1, xal_bytes_of([72, 199, 0, 10, 0, 0, 0]))),
            (c3(r3, l3))(xal_emit_rip(c2, r1, l2, xal_bytes_of([72, 141, 5]), "xm_mut_accum")),
            c4(l4)(xal_emit_raw(c3, l3, xal_bytes_of([72, 199, 0, 2, 0, 0, 0, 195])))
        ),
        (
            lambda pad:
                (
                    lambda c5:
                        (
                            lambda fn_off:
                                xal_binds(
                                    ((c6(r6, l6))(xal_emit_rip(c5, r3, fn_off, xal_bytes_of([72, 141, 53]), "obj2_glob_bounds")))(
                                        c7(l7)(xal_emit_raw(c6, l6, xal_bytes_of([72, 139, 6, 72, 59, 70, 8, 116, 6, 184, 91, 0, 0, 0, 195]))),
                                        (c8(r8, l8))(xal_emit_rip(c7, r6, l7, xal_bytes_of([72, 141, 21]), "xg_const_val")),
                                        c9(l9)(xal_emit_raw(c8, l8, xal_bytes_of([72, 59, 86, 8, 115, 6, 184, 92, 0, 0, 0, 195, 72, 59, 86, 16, 114, 6, 184, 92, 0, 0, 0, 195]))),
                                        c10(l10)(xal_emit_raw(c9, l9, xal_bytes_of([72, 139, 70, 16, 72, 59, 70, 24, 116, 6, 184, 93, 0, 0, 0, 195]))),
                                        (c11(r11, l11))(xal_emit_rip(c10, r8, l10, xal_bytes_of([72, 141, 13]), "xm_mut_accum")),
                                        c12(l12)(xal_emit_raw(c11, l11, xal_bytes_of([72, 59, 78, 24, 115, 6, 184, 94, 0, 0, 0, 195, 72, 59, 78, 32, 114, 6, 184, 94, 0, 0, 0, 195]))),
                                        c13(l13)(xal_emit_raw(c12, l12, xal_bytes_of([72, 139, 70, 32, 72, 59, 70, 40, 116, 6, 184, 95, 0, 0, 0, 195]))),
                                        (c14(r14, l14))(xal_emit_rip(c13, r11, l13, xal_bytes_of([76, 139, 5]), "obj2_exports_ref")),
                                        c15(l15)(xal_emit_raw(c14, l14, xal_bytes_of([77, 139, 0]))),
                                        (c16(r16, l16))(xal_emit_rip(c15, r14, l15, xal_bytes_of([76, 141, 13]), "obj2_name_cstr")),
                                        c17(l17)(xal_emit_raw(c16, l16, xal_bytes_of([77, 57, 200, 116, 6, 184, 99, 0, 0, 0, 195, 72, 139, 2, 72, 3, 1]))),
                                        (c18(r18, l18))(xal_emit_rip(c17, r16, l17, xal_bytes_of([76, 139, 5]), "rt_ptr_to_obj2")),
                                        c19(_l19)(xal_emit_raw(c18, l18, xal_bytes_of([73, 3, 0, 195])))
                                    ),
                                    (
                                        lambda cdata:
                                            xal_build_obj(
                                                "o_mock2_",
                                                "init_obj2",
                                                None,
                                                bytes_concat(reverse(c19)),
                                                [cons("init_obj2", 0), cons("obj2_get_exit_code", fn_off)],
                                                reverse(r18),
                                                bytes_u64(0),
                                                [cons("xg_const_val", 0)],
                                                bytes_u64(0),
                                                [cons("xm_mut_accum", 0)],
                                                cdata,
                                                [
                                                    cons("obj2_cval", 0),
                                                    cons("obj2_clo_ptr", 8),
                                                    cons("obj2_name_cstr", 16),
                                                    cons("obj2_exports_ref", 24),
                                                    cons("obj2_glob_bounds", 32)
                                                ],
                                                [
                                                    cons(8, "obj2_get_exit_code"),
                                                    cons(24, "xa_exports_table"),
                                                    cons(32, "xa_user_globals_start"),
                                                    cons(40, "xa_const_globals_start"),
                                                    cons(48, "xa_const_globals_end"),
                                                    cons(56, "xa_mut_globals_start"),
                                                    cons(64, "xa_mut_globals_end"),
                                                    cons(72, "xa_user_globals_end")
                                                ],
                                                [["mock-fn", "obj2_clo_ptr", "obj2_name_cstr", 0]]
                                            )
                                    )(bytes_concat([bytes_u64(30), bytes_u64(0), "mock-fn", bytes_byte(0), bytes_u64(0), xal_zeros(48)]))
                                )
                        )(al_wrap((l4 + pad)))
                )((cons(xal_nops(pad), c4) if (pad > 0) else c4))
        )(xal_align_pad(l4, 16))
    )

# Check lexical scanning, extern serialization and splice reference tracking.
# local
def xal_st_sigs_reader() -> str | None:
    sample = bytes_concat(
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
    )
    sig = xal_scan_sigs(sample)
    df = al_at(sig, 0)
    ldf = al_at(sig, 1)
    refs = al_at(sig, 3)
    ext_e0: XalStranypair = cons("ext-fn", 1)
    ext_e1: XalStranypair = cons("mut", cons(1, 1))
    ext_e2: XalStranypair = cons("log1", cons(1, cons(0, 1)))
    ext_e3: XalStranypair = cons("um", cons(2, cons(1, 257)))
    ext_str = xal_format_externs([ext_e0, ext_e1, ext_e2, ext_e3])
    if (not (al_num_eq(al_len(df), 4) and
        al_num_eq(df.get("g-str"), 0) and
        al_num_eq(df.get("after-str"), 1) and
        al_num_eq(df.get("add-two"), 2) and
        al_num_eq(df.get("zero-nil"), 0))):
        return "Self-test failed: bad defuns map"
    elif (not (al_num_eq(al_len(ldf), 1) and al_num_eq(ldf.get("helper"), 0))):
        return "Self-test failed: bad local-defuns map"
    elif (not (("*ext-g*" in refs) and ("ext-fn" in refs))):
        return "Self-test failed: missing referenced_syms"
    elif (("fake" in refs) or ("in-str" in refs)):
        return "Self-test failed: comment or string leaked into referenced_syms"
    elif ("quoted-fn" in df):
        return "Self-test failed: quoted-fn wrongly recorded as defun"
    elif (not al_equal(ext_str, "((\"ext-fn\" . 1) (\"mut\" 1 . 1) (\"log1\" 1 0 . 1) (\"um\" 2 1 . 257))\n")):
        return ("Self-test failed: bad format-externs: " + ext_str)
    elif al_truthy((
        lambda evil_nm:
            (
                lambda evil_ext:
                    (
                        lambda parsed_e:
                            al_bool((not (pairp(parsed_e) and
                                (tail(parsed_e) is None) and
                                pairp(head(parsed_e)) and
                                (tail(head(parsed_e)) is None) and
                                al_equal(head(head(head(parsed_e))), evil_nm) and
                                al_num_eq(tail(head(head(parsed_e))), 0))))
                    )(parse_lisp(evil_ext))
            )(xal_format_externs([cons(evil_nm, 0)]))
    )("z . 0)) ((xif-sig \"id-vec\" 1 (def id-vec (v) -> !vec nil))) ;")):
        return "Self-test failed: xal-format-externs did not neutralize symbol injection"
    elif (not ("xa-std-proper-list-p" in al_at(xal_scan_sigs("(def f (xs) `(1 ,@xs))\n"), 3))):
        return "Self-test failed: ,@ splice scanner missed xa-std-proper-list-p ref"
    elif (not al_truthy(xal_is_int_slice("99999999999999999999", 0, 20))):
        return "Self-test failed: BigInt token should scan as integer"
    else:
        return None

# Check module export visibility, imports and CLI numeric bounds.
# local
def xal_st_sigs_module() -> str | None:
    mod_sample = bytes_concat(
        [
            "(import base)\n",
            "(module util.math (export add typed)\n",
            "  (import helper :as h)\n",
            "  (def- priv (x) x)\n",
            "  (def unexp () 1)\n",
            "  (def add (a b) (+ a b))\n",
            "  (def typed ((x i64) (y (vec i64))) -> i64 (+ x 1)))\n"
        ]
    )
    msig = xal_scan_sigs(mod_sample)
    mdf = al_at(msig, 0)
    mldf = al_at(msig, 1)
    mimps = al_at(msig, 4)
    if (not (al_num_eq(al_len(mdf), 2) and
        al_num_eq(mdf.get("util.math/add"), 2) and
        al_num_eq(mdf.get("util.math/typed"), 2))):
        return "Self-test failed: bad module exported defuns map"
    elif (not (al_num_eq(al_len(mldf), 2) and
        al_num_eq(mldf.get("util.math/priv"), 1) and
        al_num_eq(mldf.get("util.math/unexp"), 0))):
        return "Self-test failed: bad module local-defuns map"
    elif (not (("base" in mimps) and ("helper" in mimps))):
        return "Self-test failed: missing module imports"
    elif al_truthy((lambda _ov, ok_ov: ok_ov)(*(xal_parse_int_slice("99999999999999999999", 0, 20)))):
        return "Self-test failed: integer overflow was not rejected"
    elif (xal_err_of(xal_parse_cli(["--workers", "65"], xal_default_cli_opts())) is None):
        return "Self-test failed: --workers 65 was not rejected"
    elif (xal_err_of(xal_parse_cli(["--bss-size", "268435457"], xal_default_cli_opts())) is None):
        return "Self-test failed: --bss-size > 256MiB was not rejected"
    else:
        return None

# Check that private sibling-module definitions do not hide cross-module externs.
# local
def xal_st_sigs_privacy() -> str | None:
    sum_mm = xal_scan_summary(
        "(module m (def helper () 99))\n(module n (export g) (def g () (helper)))\n",
        72,
        1,
        "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
    )
    sum_mm_loc = xal_scan_summary(
        "(module m (def helper () 99) (def f () (helper)))\n",
        50,
        1,
        "bbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbb"
    )
    hlp_tok = (bytes_u32(6) + "helper")
    if ((string_find(al_at(sum_mm, 5), hlp_tok, 0) < 0) or
        (string_find(al_at(sum_mm_loc, 5), hlp_tok, 0) >= 0) or
        (string_find(al_at(sum_mm_loc, 10), hlp_tok, 0) < 0)):
        return "Self-test failed: cross-module top-level extern hidden by sibling module def"
    else:
        return None

# Check declaration-key invalidation and XSG8 round-trip of declaration keys and pruned refs.
# local
def xal_st_sigs_cache() -> str | None:
    s_a1 = al_at(xal_scan_sigs("(struct pt (x i64))\n"), 7)
    s_a2 = al_at(xal_scan_sigs("(struct pt (x i64) (y i64))\n"), 7)
    s_b1 = al_at(xal_scan_sigs("(data box (Box (v i64)))\n"), 7)
    s_b2 = al_at(xal_scan_sigs("(data box (Box (v i64)) Empty)\n"), 7)
    s_c1 = al_at(xal_scan_sigs("(defmacro m (x) x)\n"), 7)
    s_c2 = al_at(xal_scan_sigs("(defmacro m (x) (+ x 1))\n"), 7)
    s_d1 = al_at(xal_scan_sigs("(module foo (export a) (import b :only (x) :as c) (def a () 1))\n"), 7)
    s_d2 = al_at(xal_scan_sigs("(module foo (export a) (import b :only (x y) :as c) (def a () 1))\n"), 7)
    s_d3 = al_at(xal_scan_sigs("(module foo (export a) (import b :only (x) :as d) (def a () 1))\n"), 7)
    s_d4 = al_at(xal_scan_sigs("(module foo (export a e) (import b :only (x) :as c) (def a () 1))\n"), 7)
    cmap0 = map_put({}, "u.aln", xal_scan_summary(
        "(struct pt (x i64))\n(def f () 1)\n",
        30,
        7,
        "0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef"
    ))
    blob = xal_enc_sig_entries(["u.aln"], cmap0, [bytes_u32(1), "XSG8"])
    cmap1 = xal_dec_sig_entries(blob, 8, al_len(blob), 1, {})
    f_tok = (bytes_u32(1) + "f")
    if (al_equal(s_a1, s_a2) or
        al_equal(s_b1, s_b2) or
        al_equal(s_c1, s_c2) or
        al_equal(s_d1, s_d2) or
        al_equal(s_d1, s_d3) or
        al_equal(s_d1, s_d4) or
        (not al_equal(al_at(cmap1.get("u.aln"), 7), s_a1)) or
        (string_find(al_at(cmap1.get("u.aln"), 10), f_tok, 0) < 0)):
        return "Self-test failed: XSG8 decl signature or pruned-refs round-trip mismatch"
    else:
        return None

# Check extraction, visibility and serialization of unique parameter masks.
# local
def xal_st_sigs_unique() -> str | None:
    sum_u = xal_scan_summary(
        "(def mut ((v !vec)) -> !vec v)\n",
        31,
        1,
        "1111111111111111111111111111111111111111111111111111111111111111"
    )
    sum_s = xal_scan_summary(
        "(def mut ((v vec)) -> vec v)\n",
        30,
        1,
        "2222222222222222222222222222222222222222222222222222222222222222"
    )
    umap_u = xal_unpack_u64_map(al_at(sum_u, 8))
    umap_s = xal_unpack_u64_map(al_at(sum_s, 8))
    ext_u = xal_format_externs([cons("mut", xal_ext_sig_val("mut", 1, umap_u, {}))])
    ext_s = xal_format_externs([cons("mut", xal_ext_sig_val("mut", 1, umap_s, {}))])
    sum_m = xal_scan_summary(
        "(def mfn ((a i64) (b !i64-vec) (c (vec i64)) (d !map (> (len d) 0))) -> i64 0)\n",
        79,
        1,
        "3333333333333333333333333333333333333333333333333333333333333333"
    )
    umap_m = xal_unpack_u64_map(al_at(sum_m, 8))
    sum_mod = xal_scan_summary(
        "(module um (export mu) (def mu ((v !vec)) -> !vec v) (def hu ((v !vec)) v))\n",
        73,
        1,
        "4444444444444444444444444444444444444444444444444444444444444444"
    )
    umap_mod = xal_unpack_u64_map(al_at(sum_mod, 8))
    if ((not al_equal(umap_u.get("mut"), 1)) or
        ("mut" in umap_s) or
        al_equal(al_at(sum_u, 7), al_at(sum_s, 7)) or
        (not al_equal(umap_m.get("mfn"), 10)) or
        (not al_equal(umap_mod.get("um/mu"), 1)) or
        ("um/hu" in umap_mod)):
        return "Self-test failed: !unique umask extraction or hash invalidation"
    elif ((not al_equal(ext_u, "((\"mut\" 1 . 1))\n")) or (not al_equal(ext_s, "((\"mut\" . 1))\n"))):
        return ("Self-test failed: !unique externs formatting: " + ext_u + " / " + ext_s)
    else:
        return None

# Check effect masks, foreign declarations and XSG8 capability round-trip.
# local
def xal_st_sigs_effects() -> str | None:
    sum_c0 = xal_scan_summary(
        "(def cfn (x) x)\n",
        15,
        1,
        "5555555555555555555555555555555555555555555555555555555555555555"
    )
    sum_c1 = xal_scan_summary(
        "(def cfn (x) !io (print x))\n",
        27,
        1,
        "6666666666666666666666666666666666666666666666666666666666666666"
    )
    sum_c2 = xal_scan_summary(
        "(def cret ((x i64)) -> (vec i64) (!fs-ro !dyn) x)\n",
        50,
        1,
        "7777777777777777777777777777777777777777777777777777777777777777"
    )
    sum_c3 = xal_scan_summary(
        "(def cnil nil -> (i64 (> result 0)) (!io !try) 1)\n",
        49,
        1,
        "8888888888888888888888888888888888888888888888888888888888888888"
    )
    sum_cm = xal_scan_summary(
        "(module cm (export cpub) (def cpub () !exec 1) (def chid () !net 2))\n",
        73,
        1,
        "9999999999999999999999999999999999999999999999999999999999999999"
    )
    sum_ffi1 = xal_scan_summary(
        "(def f1 (p) !ffi (ffi-ptr-add p 8))\n",
        36,
        1,
        "c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1"
    )
    sum_ffi2 = xal_scan_summary(
        "(def f2 (p) (!ffi !ffi) (ffi-read-i64 p 0))\n",
        44,
        1,
        "c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2"
    )
    sum_ffi3 = xal_scan_summary(
        "(def f3 (p) (!io !ffi) (ffi-write-i64 p 0 1))\n",
        46,
        1,
        "c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3"
    )
    sum_ext1 = xal_scan_summary(
        "(extern-c c-hypot \"hypot\" ((x f64) (y f64)) -> f64)\n",
        52,
        1,
        "c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4"
    )
    sum_ext2 = xal_scan_summary(
        "(extern-c c-hypot \"hypot\" ((x f64) (y f64)) -> i64)\n",
        52,
        1,
        "c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5"
    )
    cpm_c0 = xal_unpack_u64_map(al_at(sum_c0, 9))
    cpm_c1 = xal_unpack_u64_map(al_at(sum_c1, 9))
    cpm_c2 = xal_unpack_u64_map(al_at(sum_c2, 9))
    cpm_c3 = xal_unpack_u64_map(al_at(sum_c3, 9))
    cpm_cm = xal_unpack_u64_map(al_at(sum_cm, 9))
    cpm_f1 = xal_unpack_u64_map(al_at(sum_ffi1, 9))
    cpm_f2 = xal_unpack_u64_map(al_at(sum_ffi2, 9))
    cpm_f3 = xal_unpack_u64_map(al_at(sum_ffi3, 9))
    ccache0 = map_put({}, "c.aln", sum_c1)
    cblob = xal_enc_sig_entries(["c.aln"], ccache0, [bytes_u32(1), "XSG8"])
    ccache1 = xal_dec_sig_entries(cblob, 8, al_len(cblob), 1, {})
    if (("cfn" in cpm_c0) or
        (not al_equal(cpm_c1.get("cfn"), 1)) or
        al_equal(al_at(sum_c0, 7), al_at(sum_c1, 7)) or
        (not al_equal(cpm_c2.get("cret"), 258)) or
        (not al_equal(cpm_c3.get("cnil"), 129)) or
        (not al_equal(cpm_cm.get("cm/cpub"), 16)) or
        ("cm/chid" in cpm_cm) or
        (not al_equal(al_at(ccache1.get("c.aln"), 9), al_at(sum_c1, 9))) or
        (not al_equal(cpm_f1.get("f1"), 512)) or
        (not al_equal(cpm_f2.get("f2"), 512)) or
        (not al_equal(cpm_f3.get("f3"), 513)) or
        al_equal(al_at(sum_ext1, 7), al_at(sum_ext2, 7)) or
        (not al_truthy(xal_cchk_mask_valid_p(512))) or
        (not al_truthy(xal_cchk_mask_valid_p(1023))) or
        al_truthy(xal_cchk_mask_valid_p(1024)) or
        (not al_truthy(xal_cchk_mask_valid_p(66048))) or
        (not al_truthy(xal_cchk_mask_valid_p(66559))) or
        al_truthy(xal_cchk_mask_valid_p(66560)) or
        (not al_truthy(xal_unit_may_have_iface_p("(extern-c c-h \"hypot\" ((x f64)) -> f64)\n"))) or
        (not al_truthy(xal_unit_may_have_iface_p("(export-c \"my_fn\" my-fn ((x i64)) -> i64)\n")))):
        return "Self-test failed: effect cap cmask scan, !ffi bit 9, hash invalidation, or XSG8 cap round-trip"
    else:
        return None

# Run the signature checks in order and report the first failure.
def xal_run_self_test_sigs() -> str | None:
    return al_or(
        xal_st_sigs_reader(),
        lambda: al_or(
            xal_st_sigs_module(),
            lambda: al_or(
                xal_run_self_test_xif(),
                lambda: al_or(
                    xal_run_self_test_xif_closure(),
                    lambda: al_or(
                        xal_st_sig_overrides(),
                        lambda: al_or(
                            xal_st_sigs_privacy(),
                            lambda: al_or(
                                xal_st_sigs_cache(),
                                lambda: al_or(
                                    xal_st_sigs_unique(),
                                    lambda: al_or(
                                        xal_st_sigs_effects(),
                                        lambda: al_or(
                                            xal_run_self_test_t14_tgen(),
                                            lambda: al_or(
                                                xal_run_self_test_t15(),
                                                lambda: al_or(
                                                    xal_st_ref_marks(),
                                                    lambda: al_or(xal_run_self_test_xu(), lambda: xal_run_self_test_t18())
                                                )
                                            )
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )
    )

# Wave-T18D: slot 5 of `__xa_type_meta` carries a refined alias's predicate (`(refine (b pred ...) ...)`) or a refined
# container alias's raw target (`(ctr T)`); the linker accepts exactly those shapes and the legacy `t` marker, and
# rejects reserved `__xa_` names, bad binders, non-call predicates, improper lists and non-container targets.
# local
def xal_st_ref_marks() -> str | None:
    ok = [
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
    ]
    bad = [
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
    ]
    if (not al_truthy(xal_st_all_valid_meta_p(ok))):
        return "Self-test failed: XIF1 rejected a well-formed refinement mark in __xa_type_meta"
    elif al_truthy(xal_st_any_valid_meta_p(bad)):
        return "Self-test failed: XIF1 accepted a malformed refinement mark in __xa_type_meta"
    else:
        return None

# True when every metadata text of a list passes `xal-xif-valid-meta-p`.
# local
def xal_st_all_valid_meta_p(ms: XalStrlist) -> bool:
    if (ms is None):
        return True
    elif al_truthy(xal_xif_valid_meta_p(head(ms))):
        return xal_st_all_valid_meta_p(tail(ms))
    else:
        return None

# Interface (XIF1) protocol: trigger/meta/sig lines parse, escaped weird names round-trip, bad input is rejected
def xal_run_self_test_xif():
    txt = bytes_concat(
        [
            "XIF1\n",
            "T pt make-pt mod:m a\\sb\n",
            "M (__xa_struct_meta \"pt\" 1 (0) 0 (any) nil)\n",
            "S make-pt 1 (def make-pt ((x any)) -> pt nil)\n",
            "S a\\s\"b 1 (def |a \"b| ((x i64)) -> i64 nil)\n"
        ]
    )
    rec, err = xal_xif_parse(txt)
    if al_truthy(err):
        return ("Self-test failed: interface parse: " + err)
    elif (not (al_equal(al_at(rec, 0), ["pt", "make-pt", "mod:m", "a b"]) and
        al_num_eq(xal_list_len(al_at(rec, 1)), 1) and
        al_equal(head(al_at(rec, 1)), "(__xa_struct_meta \"pt\" 1 (0) 0 (any) nil)") and
        al_num_eq(xal_list_len(al_at(rec, 2)), 2) and
        al_equal(al_at(head(al_at(rec, 2)), 0), "make-pt") and
        al_num_eq(al_at(head(al_at(rec, 2)), 1), 1) and
        al_equal(al_at(head(al_at(rec, 2)), 2), "(def make-pt ((x any)) -> pt nil)") and
        al_equal(al_at(head(tail(al_at(rec, 2))), 0), "a \"b") and
        al_equal(xal_xif_meta_name("(__xa_struct_meta \"p\\\"t\" 1)"), "p\"t"))):
        return "Self-test failed: bad interface record"
    elif al_truthy((
        lambda smap:
            (
                lambda sits:
                    (
                        lambda parsed_s:
                            al_bool((not (pairp(parsed_s) and (tail(parsed_s) is None) and al_equal(nth(1, head(parsed_s)), "a \"b"))))
                    )(parse_lisp(head(sits)))
            )(xal_xif_sig_items(["a \"b"], smap, None))
    )(map_put({}, "a \"b", [0, 1, "(def |a \"b| ((x i64)) -> i64 nil)"]))):
        return "Self-test failed: xal-xif-sig-items did not escape quote in name"
    elif (not (al_truthy(xal_err_of(xal_xif_parse("XIF0\n"))) and
        al_truthy(xal_err_of(xal_xif_parse("XIF1\nS broken\n"))) and
        al_truthy(xal_err_of(xal_xif_parse("XIF1\nS f 1 (def g (x) nil)\n"))) and
        al_truthy(xal_err_of(xal_xif_parse("XIF1\nS f 1 (def f (x) nil) (def h () nil)\n"))) and
        al_truthy(xal_err_of(xal_xif_parse("XIF1\nM (def bogus () 1)\n"))) and
        al_truthy(xal_err_of(xal_xif_parse("XIF1\nT bad\\q\n"))))):
        return "Self-test failed: malformed interface accepted"
    else:
        return xal_binds(
            (k1(m1)(xal_iface_header_key("(struct pt (x i64))\n(def f ((a i64)) -> i64 (+ a 1))\n", "fh1")))(
                k2(m2)(xal_iface_header_key("; comment\n(struct pt (x i64))\n(def f ((a i64)) -> i64 (+ a 999))\n", "fh2")),
                k3(m3)(xal_iface_header_key("(struct pt (x i64))\n(def f ((a i64)) -> f64 (+ a 1))\n", "fh3")),
                k4(m4)(xal_iface_header_key("(def plain (x) (+ x 1))\n", "fh4")),
                k5(m5)(xal_iface_header_key("(defmacro m (x) x)\n(def f ((a i64)) -> i64 a)\n", "fh5")),
                k6(m6)(xal_iface_header_key("(def |f x| ((a i64)) -> i64 a)\n", "fh6"))
            ),
            ("Self-test failed: xal-iface-header-key changed on body-only edit" if (not (al_truthy(m1) and al_truthy(m2) and al_equal(k1, k2) and (not al_equal(k1, "fh1")))) else ("Self-test failed: xal-iface-header-key missed return-type change" if ((not al_truthy(m3)) or al_equal(k1, k3)) else ("Self-test failed: xal-iface-header-key false positive on untyped file" if al_truthy(m4) else ("Self-test failed: xal-iface-header-key did not fail closed on defmacro" if (not (al_truthy(m5) and al_equal(k5, "fh5"))) else ("Self-test failed: xal-iface-header-key did not fail closed on |...|" if (not (al_truthy(m6) and al_equal(k6, "fh6"))) else xal_run_self_test_t7_types())))))
        )

# Wave-T15 Feature B: signature stubs carrying record types must follow the record grammar (keyword keys, one type
# or `:opt` plus one type per field, no duplicate keys, `&open [r]` last, nested records too), and the
# `(__xa_xif_feat "t15")` marker validates and is never treated as a duplicate across units.
def xal_run_self_test_t15_records():
    if (not al_truthy(xal_xif_valid_stub_p(
        "f",
        "(def f ((c (record (:host str) (:t :opt i64) &open))) -> (record (:x result)) nil)"
    ))):
        return "Self-test failed: xal-xif-valid-stub-p rejected a well-formed record stub"
    elif (not al_truthy(xal_xif_valid_stub_p("g", "(def (g r) ((c (!record (:a (record (:b i64))) &open r))) -> i64 nil)"))):
        return "Self-test failed: xal-xif-valid-stub-p rejected a row-polymorphic nested record stub"
    elif (not (al_truthy(xal_xif_valid_stub_p("f", "(def f ((record i64)) -> i64 nil)")) and
        al_truthy(xal_xif_valid_stub_p("g", "(def g (record x) -> i64 nil)")))):
        return "Self-test failed: xal-xif-valid-stub-p read a parameter named record as a record type"
    elif al_truthy(xal_xif_valid_stub_p("f", "(def f ((c (record (:a i64) &open t))) -> i64 nil)")):
        return "Self-test failed: xal-xif-valid-stub-p accepted t as a row variable"
    elif al_truthy(xal_xif_valid_stub_p("f", "(def f ((c (record (:k)))) -> i64 nil)")):
        return "Self-test failed: xal-xif-valid-stub-p accepted the malformed record field (:k)"
    elif al_truthy(xal_xif_valid_stub_p("f", "(def f ((c (record (:k i64) (:k str)))) -> i64 nil)")):
        return "Self-test failed: xal-xif-valid-stub-p accepted a duplicate record key"
    elif al_truthy(xal_xif_valid_stub_p("f", "(def f ((c (record &open (:k i64)))) -> i64 nil)")):
        return "Self-test failed: xal-xif-valid-stub-p accepted a misplaced &open"
    elif al_truthy(xal_xif_valid_stub_p("f", "(def f ((c (record (k i64)))) -> i64 nil)")):
        return "Self-test failed: xal-xif-valid-stub-p accepted a non-keyword record key"
    elif al_truthy(xal_xif_valid_stub_p("f", "(def f ((c (list (record (:a (record (:b :maybe i64))))))) -> i64 nil)")):
        return "Self-test failed: xal-xif-valid-stub-p accepted a malformed nested record"
    elif (not al_truthy(xal_xif_valid_meta_p("(__xa_xif_feat \"t15\")"))):
        return "Self-test failed: xal-xif-valid-meta-p rejected the t15 feature marker"
    elif (not al_truthy(xal_xif_valid_meta_p("(__xa_xif_feat \"t18\")"))):
        return "Self-test failed: xal-xif-valid-meta-p rejected the t18 feature marker"
    elif al_truthy(xal_xif_valid_meta_p("(__xa_xif_feat \"t99\")")):
        return "Self-test failed: xal-xif-valid-meta-p accepted an unknown feature marker"
    elif (not (xal_xif_meta_dup_key("(__xa_xif_feat \"t15\")") is None)):
        return "Self-test failed: the t15 feature marker got a duplicate-detection key"
    else:
        return None

# Verify XIF1 stub validation, header-key invalidation, and XSG8 sig scanning for T7 effect-poly defs and new types.
def xal_run_self_test_t7_types():
    stub_opt = "(def (option-map a b !e) ((o (Option a)) (f (fn (a) b !e))) -> (Option b) !e nil)"
    stub_t7 = "(def (t7-fn !e) ((x (? i64)) (t (tuple i64 str)) (fut (future i64))) -> (? (tuple i64 str)) (!io !e) nil)"
    stub_bad_hdr = "(def (bad-fn 123) ((x i64)) -> i64 nil)"
    src_eff1 = "(def (option-map a b !e) ((o (Option a)) (f (fn (a) b !e))) -> (Option b) !e (match o ((Some x) (Some (f x))) (None None)))\n"
    src_eff2 = "(def (option-map a b !e) ((o (Option a)) (f (fn (a) b !e))) -> (Option b) !e (match o ((Some x) (Some (f x))) (None (None))))\n"
    src_eff3 = "(def (option-map a b !e) ((o (Option a)) (f (fn (a) b !e))) -> (Option b) (!io !e) (match o ((Some x) (Some (f x))) (None None)))\n"
    src_eff4 = "(def (option-map a b !e) ((o (Option a)) (f (fn (a) b (!io !e)))) -> (Option b) !e (match o ((Some x) (Some (f x))) (None None)))\n"
    src_cap1 = "(def log-x ((x i64)) -> i64 !io x)\n"
    src_cap2 = "(def log-x ((x i64)) -> i64 !net x)\n"
    src_t7a = "(def f ((x (? i64)) (t (tuple i64 str)) (fut (future i64))) -> (? (tuple i64 str)) (if (null x) nil (vec (force fut) \"ok\")))\n"
    src_t7b = "(def f ((x (? i64)) (t (tuple i64 str)) (fut (future i64))) -> (? (tuple i64 str)) nil)\n"
    src_t7c = "(def f ((x (? str)) (t (tuple i64 str)) (fut (future i64))) -> (? (tuple i64 str)) nil)\n"
    src_type1 = "(type OptInt (? i64))\n"
    src_type2 = "(type OptInt (? str))\n"
    sig_eff = xal_scan_sigs(src_eff1)
    sig_ioe = xal_scan_sigs(src_eff3)
    sig_rev = xal_scan_sigs("(def (rev-cap !e) ((f (fn () i64 (!e !net)))) -> i64 (!e !net) (f))\n")
    sig_mod = xal_scan_sigs("(module em (export om) (def (om a b !e) ((o (Option a)) (f (fn (a) b !e))) -> (Option b) (!io !e) o))\n")
    dh_t1 = al_at(xal_scan_sigs(src_type1), 7)
    dh_t2 = al_at(xal_scan_sigs(src_type2), 7)
    if (not al_truthy(xal_xif_valid_stub_p("option-map", stub_opt))):
        return "Self-test failed: xal-xif-valid-stub-p rejected effect-poly option-map stub"
    elif (not al_truthy(xal_xif_valid_stub_p("t7-fn", stub_t7))):
        return "Self-test failed: xal-xif-valid-stub-p rejected T7 (?/tuple/future/!e) stub"
    elif al_truthy(xal_xif_valid_stub_p("bad-fn", stub_bad_hdr)):
        return "Self-test failed: xal-xif-valid-stub-p accepted non-symbol generic header"
    elif al_truthy(xal_xif_valid_stub_p("bad-dot", "(def (bad-dot a) (x) nil . tail)")):
        return "Self-test failed: xal-xif-valid-stub-p accepted improper stub list"
    elif (not (al_num_eq((al_at(sig_eff, 0)).get("option-map"), 2) and
        (not ("option-map" in al_at(sig_eff, 9))) and
        al_num_eq((al_at(sig_ioe, 0)).get("option-map"), 2) and
        al_num_eq((al_at(sig_ioe, 9)).get("option-map"), 1) and
        al_num_eq((al_at(sig_rev, 0)).get("rev-cap"), 1) and
        al_num_eq((al_at(sig_rev, 9)).get("rev-cap"), 8) and
        al_num_eq((al_at(sig_mod, 0)).get("em/om"), 2) and
        al_num_eq((al_at(sig_mod, 9)).get("em/om"), 1) and
        al_num_eq(al_len(al_at(xal_scan_sigs("(def (. a) (x) x)\n(def (g . b) (x) x)\n"), 0)), 0))):
        return "Self-test failed: XSG8 scanner missed generic/effect-poly def arity, cap mask, or malformed header rejection"
    elif al_equal(dh_t1, dh_t2):
        return "Self-test failed: XSG8 decl hash missed (type ...) alias change"
    elif (not (al_truthy(xal_unit_may_have_iface_p(src_eff1)) and
        al_truthy(xal_unit_may_have_iface_p(src_t7a)) and
        al_truthy(xal_unit_may_have_iface_p(src_type1)) and
        al_truthy(xal_unit_may_have_iface_p("(def f (x) !io (print x))\n")) and
        al_truthy(xal_unit_may_have_iface_p("(def f (x) (!io !net) (print x))\n")) and
        al_truthy(xal_unit_may_have_iface_p("(def f (x) (|!io|) (print x))\n")) and
        al_truthy(xal_unit_may_have_iface_p("(def f (x) (\\!io) (print x))\n")) and
        al_truthy(xal_unit_may_have_iface_p("(def f (x) (|!io| !net) (print x))\n")) and
        (not al_truthy(xal_unit_may_have_iface_p("(def plain (x) (+ x 1))\n"))))):
        return "Self-test failed: xal-unit-may-have-iface-p regression on T7 forms"
    else:
        return xal_binds(
            (ke1(me1)(xal_iface_header_key(src_eff1, "e1")))(
                ke2(me2)(xal_iface_header_key(src_eff2, "e2")),
                ke3(me3)(xal_iface_header_key(src_eff3, "e3")),
                ke4(me4)(xal_iface_header_key(src_eff4, "e4")),
                kc1(mc1)(xal_iface_header_key(src_cap1, "c1")),
                kc2(mc2)(xal_iface_header_key(src_cap2, "c2")),
                kt1(mt1)(xal_iface_header_key(src_t7a, "t1")),
                kt2(mt2)(xal_iface_header_key(src_t7b, "t2")),
                kt3(mt3)(xal_iface_header_key(src_t7c, "t3"))
            ),
            ("Self-test failed: xal-iface-header-key failed on effect-poly body-only edit" if (not (al_truthy(me1) and al_truthy(me2) and al_equal(ke1, ke2) and (not al_equal(ke1, "e1")))) else ("Self-test failed: xal-iface-header-key missed !e -> (!io !e) cap change" if ((not al_truthy(me3)) or al_equal(ke1, ke3)) else ("Self-test failed: xal-iface-header-key missed fn effect param change" if ((not al_truthy(me4)) or al_equal(ke1, ke4)) else ("Self-test failed: xal-iface-header-key missed !io -> !net cap change" if ((not al_truthy(mc1)) or (not al_truthy(mc2)) or al_equal(kc1, kc2)) else ("Self-test failed: xal-iface-header-key changed on (?/tuple/future) body-only edit" if (not (al_truthy(mt1) and al_truthy(mt2) and al_equal(kt1, kt2) and (not al_equal(kt1, "t1")))) else ("Self-test failed: xal-iface-header-key missed (? i64) -> (? str) change" if ((not al_truthy(mt3)) or al_equal(kt1, kt3)) else al_or(xal_run_self_test_t15_records(), lambda: xal_run_self_test_t7_multi_unit_eff())))))))
        )

# Verify multi-unit XIF1/XSG8 propagation and !e -> (!io !e) header-key invalidation for effect-polymorphic apply-e.
def xal_run_self_test_t7_multi_unit_eff():
    stub_ae = "(def (apply-e !e) ((f (fn (i64) i64 !e)) (x i64)) -> i64 !e nil)"
    stub_ae_io = "(def (apply-e !e) ((f (fn (i64) i64 !e)) (x i64)) -> i64 (!io !e) nil)"
    src_u0_e = "(def (apply-e !e) ((f (fn (i64) i64 !e)) (x i64)) -> i64 !e (f x))\n"
    src_u0_e2 = "(def (apply-e !e) ((f (fn (i64) i64 !e)) (x i64)) -> i64 !e (+ (f x) 1))\n"
    src_u0_ioe = "(def (apply-e !e) ((f (fn (i64) i64 !e)) (x i64)) -> i64 (!io !e) (f x))\n"
    src_u0_noret_e = "(def (apply-e !e) ((f (fn (i64) i64 !e)) (x i64)) !e (f x))\n"
    src_u0_noret_ioe = "(def (apply-e !e) ((f (fn (i64) i64 !e)) (x i64)) (!io !e) (f x))\n"
    src_u1 = "(def main () -> i64 !io (apply-e (lambda ((n i64)) -> i64 (+ n 1)) 41))\n"
    xif_u0_txt = ("XIF1\nT apply-e\nS apply-e 2 " + stub_ae + "\n")
    sum_u0_e = xal_scan_summary(
        src_u0_e,
        al_len(src_u0_e),
        1,
        "1111111111111111111111111111111111111111111111111111111111111111"
    )
    sum_u0_ioe = xal_scan_summary(
        src_u0_ioe,
        al_len(src_u0_ioe),
        2,
        "2222222222222222222222222222222222222222222222222222222222222222"
    )
    sum_u1 = xal_scan_summary(
        src_u1,
        al_len(src_u1),
        1,
        "3333333333333333333333333333333333333333333333333333333333333333"
    )
    cm_u0_e = xal_unpack_u64_map(al_at(sum_u0_e, 9))
    cm_u0_ioe = xal_unpack_u64_map(al_at(sum_u0_ioe, 9))
    rec_u0, perr = xal_xif_parse(xif_u0_txt)
    if (al_truthy(perr) or
        (not al_truthy(xal_xif_valid_stub_p("apply-e", stub_ae))) or
        (not al_truthy(xal_xif_valid_stub_p("apply-e", stub_ae_io)))):
        return "Self-test failed: XIF1 rejected apply-e effect-poly stub"
    else:
        imap = map_put(map_put({}, 0, rec_u0), 1, [None, None, None])
        ictx = xal_xif_context(imap, 2, {})
        xif_for_u1 = xal_xif_text_for(1, al_at(sum_u1, 5), al_at(sum_u1, 10), "", ictx)
        return xal_binds(
            (ka1(ma1)(xal_iface_header_key(src_u0_e, "ae1")))(
                ka2(ma2)(xal_iface_header_key(src_u0_e2, "ae2")),
                ka3(ma3)(xal_iface_header_key(src_u0_ioe, "ae3")),
                kn1(mn1)(xal_iface_header_key(src_u0_noret_e, "an1")),
                kn2(mn2)(xal_iface_header_key(src_u0_noret_ioe, "an2"))
            ),
            ("Self-test failed: multi-unit XIF1 did not propagate apply-e effect-poly stub to caller unit" if (string_find(xif_for_u1, ("(xif-sig \"apply-e\" 2 " + stub_ae + ")"), 0) < 0) else ("Self-test failed: XSG8 cmask or decl-hash missed apply-e !e -> (!io !e) change" if (("apply-e" in cm_u0_e) or
                (not al_num_eq(cm_u0_ioe.get("apply-e"), 1)) or
                al_equal(al_at(sum_u0_e, 7), al_at(sum_u0_ioe, 7))) else ("Self-test failed: xal-iface-header-key changed on apply-e body-only edit" if (not (al_truthy(ma1) and al_truthy(ma2) and al_equal(ka1, ka2) and (not al_equal(ka1, "ae1")))) else ("Self-test failed: xal-iface-header-key missed apply-e !e -> (!io !e) invalidation" if ((not al_truthy(ma3)) or al_equal(ka1, ka3)) else ("Self-test failed: xal-iface-header-key missed no-ret apply-e !e -> (!io !e) invalidation" if ((not al_truthy(mn1)) or (not al_truthy(mn2)) or al_equal(kn1, kn2)) else xal_run_self_test_w8_fixes())))))
        )

# Verify W8 linker fixes: string return type + !io cap scanning, sole-body !io/(!io) not misparsed as caps,
# untyped (values ...) XIF1 trigger, bit-16 clo-ok verification, CAP_CHECKED high-bit rejection at the
# XAO1, binary cchk, and link-check boundaries, the private-xao-v8 cache key bump, and the tc CLI flags.
def xal_run_self_test_w8_fixes():
    s_str = xal_scan_sigs("(def f () -> \"i64\" !io (print 1))\n")
    s_sb1 = xal_scan_sigs("(def f (!io) !io)\n")
    s_sb2 = xal_scan_sigs("(def f () (!io))\n")
    cm_str = al_at(s_str, 9)
    cm_sb1 = al_at(s_sb1, 9)
    cm_sb2 = al_at(s_sb2, 9)
    mv_src = "(def get-p () (values 1 2))\n"
    base_opts = xal_default_cli_opts()
    x6_after = xal_xao6_cmd(["comp", "--call", "xa-compile-xao-air-x64", "--strict-types", "--arg", "u0"])
    x6_notc = xal_xao6_cmd(["comp", "--call", "xa-compile-xao-a64", "--no-typecheck", "--arg", "u0"])
    x6_before = xal_xao6_cmd(["comp", "--strict-types", "--call", "xa-compile-xao-air-x64", "--arg", "u0"])
    x6_val_skip = xal_xao6_cmd(["comp", "--arg", "--call", "xa-compile-xao-air-x64"])
    cchk_ok = map_put({}, "noisy", 65537)
    cchk_hi = map_put({}, "noisy", 131073)
    cchk_hi_clo = map_put({}, "noisy", 196609)
    cchk_mid = map_put({}, "noisy", 1025)
    cchk_bare = map_put({}, "noisy", 65536)
    cchk_neg = map_put({}, "noisy", -1)
    cexp_io = map_put({}, "noisy", cons(1, 1))
    want_bad = "Link error: invalid CAP_CHECKED mask for noisy"
    bin_ok = bytes_concat([bytes_u32(5), "noisy", bytes_u32(65537), bytes_u32(0)])
    bin_hi17 = bytes_concat([bytes_u32(5), "noisy", bytes_u32(131073), bytes_u32(0)])
    bin_hi63 = bytes_concat([bytes_u32(5), "noisy", bytes_u32(1), bytes_u32(2147483648)])
    bin_short = bytes_concat([bytes_u32(5), "noisy", bytes_u32(65537)])
    xao1_hi = "XAO1 o_hi_\nINIT NONE\nTEXT_LEN 1\nTEXT_HEX c3\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nCAP_CHECKED noisy 131073\nEND\n"
    key_v7 = xal_hash16_multi(["private-xao-v7", "x86_64-linux", sha256("same")])
    key_v8 = xal_compiler_cache_key("x86_64-linux", "same")
    key_strict = xal_compiler_cache_key_tc("x86_64-linux", "strict", "same")
    key_notc = xal_compiler_cache_key_tc("x86_64-linux", "notc", "same")
    return xal_binds(
        (kmv(mmv)(xal_iface_header_key(mv_src, "mv1")))(
            op1(e1)(xal_parse_cli(["--strict-types"], base_opts)),
            op2(e2)(xal_parse_cli(["--strict-types", "--no-typecheck"], base_opts)),
            op3(e3)(xal_parse_cli(["--no-typecheck"], base_opts)),
            _op4(e4)(xal_parse_cli(["--no-typecheck", "--strict-types"], base_opts)),
            _xo(e_xao1_hi)(xal_parse_xao1(xao1_hi))
        ),
        ("Self-test failed: XSG8 missed !io after string literal return type" if (not al_num_eq(cm_str.get("f"), 1)) else ("Self-test failed: XSG8 misparsed sole-body !io or (!io) as capability clause" if (("f" in cm_sb1) or ("f" in cm_sb2)) else ("Self-test failed: untyped (values ...) must trigger XIF1 extraction" if ((not al_truthy(xal_unit_may_have_iface_p(mv_src))) or
            (not al_truthy(mmv)) or
            (not al_equal(kmv, "mv1"))) else ("Self-test failed: bit-16 clo-ok flag in obj-cchk must allow verified effect-poly closure pass" if (not (xal_check_one_cap(sym("clo"), "noisy", 0, None, cchk_ok, cexp_io, {}) is None)) else ("Self-test failed: xal-check-one-cap did not reject unvalidated CAP_CHECKED bits" if ((not al_equal(xal_check_one_cap(sym("clo"), "noisy", 0, None, cchk_hi, cexp_io, {}), want_bad)) or
            (not al_equal(xal_check_one_cap(sym("clo"), "noisy", 0, None, cchk_hi_clo, cexp_io, {}), want_bad)) or
            (not al_equal(xal_check_one_cap(sym("fn"), "noisy", 0, None, cchk_mid, cexp_io, {}), want_bad)) or
            (not al_equal(xal_check_one_cap(sym("clo"), "noisy", 0, None, cchk_bare, cexp_io, {}), want_bad)) or
            (not al_equal(xal_check_one_cap(sym("fn"), "noisy", 1, None, cchk_neg, cexp_io, {}), want_bad))) else ("Self-test failed: xal-parse-xao1 did not reject high-bit CAP_CHECKED" if (e_xao1_hi is None) else ("Self-test failed: xal-validate-cchk-bin did not reject high-bit, u64-hi, or truncated CAP_CHECKED" if ((not al_truthy(xal_validate_cchk_bin(bin_ok, 0, al_len(bin_ok)))) or
            al_truthy(xal_validate_cchk_bin(bin_hi17, 0, al_len(bin_hi17))) or
            al_truthy(xal_validate_cchk_bin(bin_hi63, 0, al_len(bin_hi63))) or
            al_truthy(xal_validate_cchk_bin(bin_short, 0, al_len(bin_short)))) else ("Self-test failed: private-xao-v8 cache key did not invalidate v7 or isolate tc-mode" if (al_equal(key_v8, key_v7) or
            al_equal(key_v8, key_strict) or
            al_equal(key_v8, key_notc) or
            al_equal(key_strict, key_notc)) else ("Self-test failed: xal-xao6-cmd did not preserve XAO7 fast path with tc flags" if ((not al_equal(x6_after, ["comp", "--call", "xa-compile-xao7-air-x64", "--strict-types", "--arg", "u0"])) or
            (not al_equal(x6_notc, ["comp", "--call", "xa-compile-xao7-a64", "--no-typecheck", "--arg", "u0"])) or
            (not al_equal(x6_before, ["comp", "--strict-types", "--call", "xa-compile-xao7-air-x64", "--arg", "u0"])) or
            (not (x6_val_skip is None))) else ("Self-test failed: xal-parse-cli did not accept --strict-types / --no-typecheck" if (al_truthy(e1) or
            (not al_equal(al_at(op1, 9), "strict")) or
            al_truthy(e3) or
            (not al_equal(al_at(op3, 9), "notc"))) else ("Self-test failed: xal-parse-cli did not reject --strict-types with --no-typecheck" if ((e2 is None) or (e4 is None)) else xal_run_self_test_t9a_types())))))))))))
    )

# Verify XIF1 stub validation/serialization, XSG8 arity scanning, and header-key invalidation for the Wave-T9A
# surface types: typed &rest binders, typed actors (pid M), and closed unions (or T1 T2 ...).
def xal_run_self_test_t9a_types():
    stub_rest = "(def rest-sum ((a i64) &rest (xs (list i64))) -> i64 nil)"
    stub_bare = "(def bare-rest (a &rest xs) nil)"
    stub_pid = "(def ping ((p (pid Msg)) (x (or i64 str))) -> (pid Msg) nil)"
    stub_union = "(def pick ((x (? (or i64 str)))) -> (or i64 str (list i64)) nil)"
    meta_union = "(__xa_type_meta \"u\" 0 nil (or i64 str))"
    src_rest = "(def rest-sum ((a i64) &rest (xs (list i64))) -> i64 (+ a (len xs)))\n"
    src_rest2 = "(def rest-sum ((a i64) &rest (xs (list i64))) -> i64 (+ a (len xs) 1))\n"
    src_rest3 = "(def rest-sum ((a i64) &rest (xs (list str))) -> i64 (+ a (len xs)))\n"
    src_bare = "(def bare-rest (a &rest xs) (list a xs))\n"
    src_bare2 = "(def bare-rest (a b) (list a b))\n"
    src_union = "(def pick ((x (or i64 str))) -> (or i64 str) x)\n"
    src_union2 = "(def pick ((x (or i64 sym))) -> (or i64 str) x)\n"
    src_pid = "(def ping ((p (pid i64))) -> (pid i64) p)\n"
    src_pid2 = "(def ping ((p (pid str))) -> (pid i64) p)\n"
    xif_txt = ("XIF1\nT rest-sum ping pick\n" + "M " + meta_union + "\n" + "S rest-sum 2 " + stub_rest + "\n" + "S ping 2 " + stub_pid + "\n" + "S pick 1 " + stub_union + "\n")
    df_rest = al_at(xal_scan_sigs(src_rest), 0)
    df_bare = al_at(xal_scan_sigs(src_bare), 0)
    df_pid = al_at(xal_scan_sigs(src_pid), 0)
    df_union = al_at(xal_scan_sigs(src_union), 0)
    rec, perr = xal_xif_parse(xif_txt)
    if al_truthy(perr):
        return ("Self-test failed: T9A interface parse: " + perr)
    elif (not (al_truthy(xal_xif_valid_stub_p("rest-sum", stub_rest)) and
        al_truthy(xal_xif_valid_stub_p("bare-rest", stub_bare)) and
        al_truthy(xal_xif_valid_stub_p("ping", stub_pid)) and
        al_truthy(xal_xif_valid_stub_p("pick", stub_union)) and
        al_truthy(xal_xif_valid_meta_p(meta_union)))):
        return "Self-test failed: XIF1 rejected a T9A typed &rest / bare &rest / (pid M) / (or ...) stub"
    elif (not (al_num_eq(xal_list_len(al_at(rec, 2)), 3) and
        al_equal(al_at(head(al_at(rec, 2)), 0), "rest-sum") and
        al_num_eq(al_at(head(al_at(rec, 2)), 1), 2) and
        al_equal(al_at(head(al_at(rec, 2)), 2), stub_rest))):
        return "Self-test failed: XIF1 did not round-trip the T9A typed &rest stub"
    elif (not al_num_eq(al_map_get_or(df_rest, "rest-sum", -1), 2)):
        return "Self-test failed: XSG8 sig scan counted the &rest marker as a parameter"
    elif (not al_num_eq(al_map_get_or(df_bare, "bare-rest", -1), 2)):
        return "Self-test failed: XSG8 sig scan miscounted a bare &rest parameter list"
    elif (not (al_num_eq(al_map_get_or(df_pid, "ping", -1), 1) and
        al_num_eq(al_map_get_or(df_union, "pick", -1), 1))):
        return "Self-test failed: XSG8 sig scan miscounted (pid M) / (or ...) parameters"
    else:
        return xal_binds(
            (kr1(mr1)(xal_iface_header_key(src_rest, "r1")))(
                kr2(mr2)(xal_iface_header_key(src_rest2, "r2")),
                kr3(mr3)(xal_iface_header_key(src_rest3, "r3")),
                kb1(mb1)(xal_iface_header_key(src_bare, "b1")),
                kb2(mb2)(xal_iface_header_key(src_bare2, "b2")),
                ku1(mu1)(xal_iface_header_key(src_union, "u1")),
                ku2(mu2)(xal_iface_header_key(src_union2, "u2")),
                kp1(mp1)(xal_iface_header_key(src_pid, "p1")),
                kp2(mp2)(xal_iface_header_key(src_pid2, "p2"))
            ),
            ("Self-test failed: xal-iface-header-key changed on a typed &rest body-only edit" if (not (al_truthy(mr1) and al_truthy(mr2) and al_equal(kr1, kr2) and (not al_equal(kr1, "r1")))) else ("Self-test failed: xal-iface-header-key missed &rest (list i64) -> (list str) change" if ((not al_truthy(mr3)) or al_equal(kr1, kr3)) else ("Self-test failed: xal-iface-header-key treated a bare &rest unit as interface-free" if (not al_truthy(mb1)) else ("Self-test failed: xal-iface-header-key missed bare (a &rest xs) -> (a b) change" if al_equal(kb1, kb2) else ("Self-test failed: xal-iface-header-key missed (or i64 str) -> (or i64 sym) change" if ((not al_truthy(mu1)) or (not al_truthy(mu2)) or al_equal(ku1, ku2)) else ("Self-test failed: xal-iface-header-key missed (pid i64) -> (pid str) change" if ((not al_truthy(mp1)) or (not al_truthy(mp2)) or al_equal(kp1, kp2)) else xal_run_self_test_t9b_types()))))))
        )

# Verify XIF1 stub validation/serialization, XSG8 arity and uniqueness scanning, and header-key invalidation for the
# Wave-T9B surface types: effect-parameterized struct/data/type headers and length-indexed vectors, plus a
# real cross-unit `(type (Handler !e) ...)` alias pulled through the XIF closure by a sibling stub.
def xal_run_self_test_t9b_types():
    stub_eff = "(def (route !e) ((r (Router !e)) (x i64)) -> (Router !e) nil)"
    stub_vecn = "(def lanes ((v (f64-vec 4)) (w (vec i64 3))) -> (u8-vec 2) nil)"
    stub_uvecn = "(def mut ((v (!f64-vec 4)) (w (!vec i64 3))) -> (!u8-vec 2) nil)"
    meta_eff = "(__xa_type_meta \"handler\" 1 (\"!e\") (fn (i64) i64 !e))"
    meta_eff_bad = "(__xa_type_meta \"handler\" 1 (fn (i64) i64 !e) nil)"
    meta_struct = "(__xa_struct_meta \"router\" 1 ((h (fn (i64) i64 !e))))"
    src_eff = "(def (route !e) ((r (Router !e)) (x i64)) -> (Router !e) !e r)\n"
    src_eff2 = "(def (route !e) ((r (Router !io)) (x i64)) -> (Router !e) !e r)\n"
    src_vecn = "(def lanes ((v (f64-vec 4)) (w (vec i64 3))) -> i64 (f64-vec-len v))\n"
    src_vecn2 = "(def lanes ((v (f64-vec 8)) (w (vec i64 3))) -> i64 (f64-vec-len v))\n"
    src_vecn3 = "(def lanes ((v (f64-vec 4)) (w (vec i64 3))) -> i64 (fx+ 1 (f64-vec-len v)))\n"
    src_uvecn = "(def mut ((v (!f64-vec 4)) (x i64)) -> i64 (f64-vec-len v))\n"
    src_struct = "(struct (Router !e) (h (fn (i64) i64 !e)))\n"
    src_struct2 = "(struct (Router !e) (h (fn (i64) i64 !e)) (nm str))\n"
    xif_txt = ("XIF1\nT route lanes mut\n" + "M " + meta_eff + "\n" + "M " + meta_struct + "\n" + "S route 2 " + stub_eff + "\n" + "S lanes 2 " + stub_vecn + "\n" + "S mut 2 " + stub_uvecn + "\n")
    df_eff = al_at(xal_scan_sigs(src_eff), 0)
    df_vecn = al_at(xal_scan_sigs(src_vecn), 0)
    imap_h = map_put(map_put(map_put({}, 0, [["handler"], [meta_eff], None]), 1, [None, None, [["use-h", 2, "(def (use-h !e) ((f (Handler !e)) (x i64)) -> i64 !e nil)"]]]), 2, [None, None, None])
    ictx_h = xal_xif_context(imap_h, 3, {})
    txt_h = xal_xif_text_for(2, bytes_concat([bytes_u32(5), "use-h"]), "", "", ictx_h)
    uq_uvecn = al_at(xal_scan_sigs(src_uvecn), 8)
    rec, perr = xal_xif_parse(xif_txt)
    if al_truthy(perr):
        return ("Self-test failed: T9B interface parse: " + perr)
    elif (not (al_truthy(xal_xif_valid_stub_p("route", stub_eff)) and
        al_truthy(xal_xif_valid_stub_p("lanes", stub_vecn)) and
        al_truthy(xal_xif_valid_stub_p("mut", stub_uvecn)) and
        al_truthy(xal_xif_valid_meta_p(meta_eff)) and
        al_truthy(xal_xif_valid_meta_p(meta_struct)))):
        return "Self-test failed: XIF1 rejected a T9B effect-parameterized / length-indexed stub or meta"
    elif al_truthy(xal_xif_valid_meta_p(meta_eff_bad)):
        return "Self-test failed: XIF1 accepted a __xa_type_meta with tparams and target swapped"
    elif ((string_find(txt_h, ("(xif-meta " + (meta_eff + ")")), 0) < 0) or
        (string_find(txt_h, "(xif-sig \"use-h\" 2 ", 0) < 0)):
        return "Self-test failed: XIF closure did not pull the cross-unit (type (Handler !e) ...) alias meta"
    elif (not (al_num_eq(xal_list_len(al_at(rec, 2)), 3) and
        al_equal(al_at(head(al_at(rec, 2)), 0), "route") and
        al_num_eq(al_at(head(al_at(rec, 2)), 1), 2) and
        al_equal(al_at(head(al_at(rec, 2)), 2), stub_eff))):
        return "Self-test failed: XIF1 did not round-trip the T9B effect-parameterized stub"
    elif (not (al_num_eq(al_map_get_or(df_eff, "route", -1), 2) and
        al_num_eq(al_map_get_or(df_vecn, "lanes", -1), 2))):
        return "Self-test failed: XSG8 sig scan miscounted (Router !e) / (f64-vec N) parameters"
    elif (not al_num_eq(al_map_get_or(uq_uvecn, "mut", -1), 1)):
        return "Self-test failed: XSG8 sig scan lost the unique mask of a (!f64-vec N) parameter"
    else:
        return xal_binds(
            (ke1(me1)(xal_iface_header_key(src_eff, "e1")))(
                ke2(me2)(xal_iface_header_key(src_eff2, "e2")),
                kv1(mv1)(xal_iface_header_key(src_vecn, "v1")),
                kv2(mv2)(xal_iface_header_key(src_vecn2, "v2")),
                kv3(mv3)(xal_iface_header_key(src_vecn3, "v3")),
                ks1(ms1)(xal_iface_header_key(src_struct, "s1")),
                ks2(ms2)(xal_iface_header_key(src_struct2, "s2"))
            ),
            ("Self-test failed: xal-iface-header-key missed (Router !e) -> (Router !io) change" if ((not al_truthy(me1)) or (not al_truthy(me2)) or al_equal(ke1, ke2)) else ("Self-test failed: xal-iface-header-key missed (f64-vec 4) -> (f64-vec 8) change" if ((not al_truthy(mv1)) or (not al_truthy(mv2)) or al_equal(kv1, kv2)) else ("Self-test failed: xal-iface-header-key changed on a length-indexed body-only edit" if (not (al_truthy(mv3) and al_equal(kv1, kv3) and (not al_equal(kv1, "v1")))) else ("Self-test failed: xal-iface-header-key treated an (struct (Name !e) ...) unit as interface-free" if (not al_truthy(ms1)) else ("Self-test failed: xal-iface-header-key missed an effect-parameterized struct field change" if ((not al_truthy(ms2)) or al_equal(ks1, ks2)) else xal_run_self_test_t9c_types())))))
        )

# Verify Wave-T9C linking support: XIF1 validation of trait/impl metadata and trait-constrained generic stubs,
# cross-unit duplicate-impl detection that still allows one trait to be implemented for several types, and XSG8
# scanning that keeps impl method clauses out of a unit's top-level definition table.
def xal_run_self_test_t9c_types():
    stub_con = "(def (max-of (a Ord) (b Show) !e) ((x a) (y a) (tag b)) -> a nil)"
    stub_bad = "(def (max-of (a Ord) 5) ((x a) (y a)) -> a nil)"
    meta_trait = "(__xa_trait_meta \"ord\" \"Ord\" \"a\" ((\"cmp\" ((\"x\" a) (\"y\" a)) i64 nil)))"
    meta_impl_i64 = "(__xa_impl_meta \"ord\" \"i64\" ((\"cmp\" \"__xat_impl_ord_i64_cmp\")))"
    meta_impl_str = "(__xa_impl_meta \"ord\" \"str\" ((\"cmp\" \"__xat_impl_ord_str_cmp\")))"
    meta_trait_bad = "(__xa_trait_meta \"ord\" \"Ord\" \"a\" ())"
    meta_impl_bad = "(__xa_impl_meta \"ord\" 5 ((\"cmp\" \"__xat_impl_ord_i64_cmp\")))"
    meta_trait_old = "(__xa_trait_meta \"ord\" \"a\" ((\"cmp\" 2)))"
    meta_impl_old = "(__xa_impl_meta \"ord\" \"i64\" (\"cmp\"))"
    meta_trait_noret = "(__xa_trait_meta \"ord\" \"Ord\" \"a\" ((\"cmp\" ((\"x\" a)) nil nil)))"
    meta_impl_dotted = "(__xa_impl_meta \"ord\" \"i64\" ((\"cmp\" . \"__xat_impl_ord_i64_cmp\")))"
    meta_trait_ctr = "(__xa_trait_meta \"pos\" \"Pos\" \"a\" ((\"bump\" ((\"x\" a)) i64 nil ((ensures (>= result 50))))))"
    meta_trait_ctr_bad = "(__xa_trait_meta \"pos\" \"Pos\" \"a\" ((\"bump\" ((\"x\" a)) i64 nil (bogus))))"
    meta_trait_ptx = "(__xa_trait_meta \"evil\" \"Evil\" \"a\" ((\"pt-x\" ((\"v\" a)) i64 nil)))"
    imap_hij = map_put(map_put({}, 0, [["evil", "pt-x"], [meta_trait_ptx], None]), 1, [["pt", "pt-x"], None, [["pt-x", 1, "(def pt-x ((v pt)) -> i64 nil)"]]])
    imap_nohij = map_put(map_put({}, 0, [["evil", "pt-x"], [meta_trait_ptx], None]), 1, [["pt"], None, [["pt-y", 1, "(def pt-y ((v pt)) -> i64 nil)"]]])
    src_t9c = ("(trait (Ord a) (cmp ((x a) (y a)) -> i64))\n" + "(impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 (if (< x y) -1 1)))\n" + "(def (max-of (a Ord)) ((x a) (y a)) -> a (if (> (cmp x y) 0) x y))\n")
    src_t9c2 = ("(trait (Ord a) (cmp ((x a) (y a)) -> str))\n" + "(impl (Ord i64) (def cmp ((x i64) (y i64)) -> str \"x\"))\n" + "(def (max-of (a Ord)) ((x a) (y a)) -> a (if (> (len (cmp x y)) 0) x y))\n")
    sig_t9c = xal_scan_sigs(src_t9c)
    df_t9c = al_at(sig_t9c, 0)
    paths = ["u0.aln", "u1.aln"]
    imap_dup = map_put(map_put({}, 0, [["ord"], [meta_trait, meta_impl_i64], None]), 1, [["ord"], [meta_impl_i64], None])
    imap_ok = map_put(map_put({}, 0, [["ord"], [meta_trait, meta_impl_i64], None]), 1, [["ord"], [meta_impl_str], None])
    xif_txt = ("XIF1\nT ord cmp max-of\n" + "M " + meta_trait + "\n" + "M " + meta_impl_i64 + "\n" + "S max-of 3 " + stub_con + "\n")
    rec, perr = xal_xif_parse(xif_txt)
    if al_truthy(perr):
        return ("Self-test failed: T9C interface parse: " + perr)
    elif (not (al_truthy(xal_xif_valid_meta_p(meta_trait)) and
        al_truthy(xal_xif_valid_meta_p(meta_impl_i64)) and
        al_truthy(xal_xif_valid_stub_p("max-of", stub_con)))):
        return "Self-test failed: XIF1 rejected a T9C trait/impl meta or trait-constrained generic stub"
    elif (al_truthy(xal_xif_valid_meta_p(meta_trait_bad)) or
        al_truthy(xal_xif_valid_meta_p(meta_impl_bad)) or
        al_truthy(xal_xif_valid_meta_p(meta_trait_old)) or
        al_truthy(xal_xif_valid_meta_p(meta_impl_old)) or
        al_truthy(xal_xif_valid_meta_p(meta_trait_noret)) or
        al_truthy(xal_xif_valid_meta_p(meta_impl_dotted))):
        return "Self-test failed: XIF1 accepted a malformed T9C trait/impl meta"
    elif al_truthy(xal_xif_valid_stub_p("max-of", stub_bad)):
        return "Self-test failed: XIF1 accepted a constrained generic header with a non-symbol constraint entry"
    elif (not al_truthy(xal_xif_valid_meta_p(meta_trait_ctr))):
        return "Self-test failed: XIF1 rejected a T9C trait meta carrying method contracts"
    elif al_truthy(xal_xif_valid_meta_p(meta_trait_ctr_bad)):
        return "Self-test failed: XIF1 accepted a T9C trait meta with a malformed contract slot"
    elif (xal_xif_trait_collide_check(imap_hij, None, 2, paths, {}) is None):
        return "Self-test failed: linker accepted a trait method named like a sibling unit's struct accessor"
    elif (not (xal_xif_trait_collide_check(imap_nohij, None, 2, paths, {}) is None)):
        return "Self-test failed: linker rejected a trait method that collides with nothing"
    elif (xal_xif_trait_collide_check(imap_nohij, None, 2, paths, map_put({}, "pt-x", 1)) is None):
        return "Self-test failed: linker accepted a trait method named like a user macro"
    elif (not al_equal(xal_src_macro_names("#!/usr/bin/env alien-run\n(defmacro twice (e) e)\n(def f () 1)\n"), ["twice"])):
        return "Self-test failed: linker missed a top-level defmacro name"
    elif (not al_equal(xal_src_macro_names("(DEFMACRO twice (e) e)\n"), ["twice"])):
        return "Self-test failed: linker missed an uppercase top-level DEFMACRO name"
    elif (not al_equal(xal_src_macro_names("(|de\\fmacro| twice (e) e)\n"), ["twice"])):
        return "Self-test failed: linker missed a pipe-escaped top-level defmacro name"
    elif (xal_xif_trait_collide_check(
        imap_nohij,
        None,
        2,
        paths,
        xal_prelude_macro_owners("(xao-pre-item 1 (defmacro pt-x (x) x))\n", 2, {})
    ) is None):
        return "Self-test failed: linker accepted a trait method named like a prelude wave-generated macro"
    elif (not al_equal(xal_parse_xme_meta(";; xao-xme-meta: ((\"bar\" \"m1\") (\"baz\"))\n(def main () 1)\n"), cons(["bar", "m1"], ["baz"]))):
        return "Self-test failed: linker misparsed a valid xao-xme-meta header"
    elif (not (xal_parse_xme_meta("(def main () 1)\n") is None)):
        return "Self-test failed: linker accepted an .xme payload missing xao-xme-meta"
    elif (not (xal_parse_xme_meta(";; xao-xme-meta: ((123) ())\n(def main () 1)\n") is None)):
        return "Self-test failed: linker accepted a malformed xao-xme-meta header"
    elif (xal_xif_trait_collide_check_with(imap_nohij, None, 2, paths, {}, map_put({}, "pt-x", 1), {}) is None):
        return "Self-test failed: linker accepted a trait method named like an unqualified import"
    elif (xal_xif_trait_collide_check_with(
        imap_nohij,
        None,
        2,
        paths,
        {},
        {},
        xal_unit_scope_owners(
            al_at(try_parse_lisp("(module mc (export f) (import mb) (def f () (pt-x 1)))"), 1),
            map_put({}, "mb", ["pt-x"]),
            1,
            {}
        )
    ) is None):
        return "Self-test failed: linker accepted a trait method named like a module-scope import its module calls"
    elif (not (xal_xif_trait_collide_check_with(
        imap_nohij,
        None,
        2,
        paths,
        {},
        {},
        xal_unit_scope_owners(
            al_at(try_parse_lisp("(module mc (export f) (import mb :as b) (def- pt-y () 0) (def f () (b/pt-x 1)))"), 1),
            map_put({}, "mb", ["pt-x"]),
            1,
            {}
        )
    ) is None)):
        return "Self-test failed: linker rejected a qualified module import or an uncalled module definition"
    elif (not al_equal(xal_src_unqual_import_names(
        "(IMPORT mb)\n(import mc :as c)\n(import md :only (qux))\n",
        map_put(map_put({}, "mb", ["bar"]), "mc", ["baz"])
    ), ["qux", "bar"])):
        return "Self-test failed: linker miscollected unqualified import names from source"
    elif (not (al_num_eq(xal_list_len(al_at(rec, 2)), 1) and
        al_equal(al_at(head(al_at(rec, 2)), 0), "max-of") and
        al_equal(al_at(head(al_at(rec, 2)), 2), stub_con))):
        return "Self-test failed: XIF1 did not round-trip the T9C trait-constrained generic stub"
    elif (not al_num_eq(al_map_get_or(df_t9c, "max-of", -1), 2)):
        return "Self-test failed: XSG8 sig scan miscounted a trait-constrained generic def"
    elif ("cmp" in df_t9c):
        return "Self-test failed: XSG8 sig scan exported an impl method clause as a top-level definition"
    elif (xal_xif_dup_check(0, 2, imap_dup, paths, {}) is None):
        return "Self-test failed: linker accepted the same (trait, type) impl from two units"
    elif (not (xal_xif_dup_check(0, 2, imap_ok, paths, {}) is None)):
        return "Self-test failed: linker rejected one trait implemented for two different types"
    else:
        k1, m1 = xal_iface_header_key(src_t9c, "c1")
        k2, m2 = xal_iface_header_key(src_t9c2, "c2")
        if (not al_truthy(m1)):
            return "Self-test failed: xal-iface-header-key treated a (trait ...) unit as interface-free"
        elif ((not al_truthy(m2)) or al_equal(k1, k2)):
            return "Self-test failed: xal-iface-header-key missed a trait method signature change"
        else:
            return xal_run_self_test_t11_types()

# Verify Wave-T11 linking support: `int`/`num` primitive types survive an XIF1 stub round trip, a
# `__xa_trait_meta` may carry the `:super` supertrait slot and a default-method marker on a method entry, a
# `__xa_impl_meta` may carry the constraint slot of a parameterized `(impl ((a Ord)) (Ord (list a)) ...)`, and
# XSG8 scanning keeps both an impl method clause and a trait's default method out of the top-level table.
def xal_run_self_test_t11_types():
    stub_int = "(def t11-f ((x int) (y num)) -> int nil)"
    stub_int_or = "(def t11-g ((x (or int str)) (y (? num))) -> (or int f64) nil)"
    meta_super = ("(__xa_trait_meta \"ord\" \"Ord\" \"a\" " + "((\"cmp\" ((\"x\" a) (\"y\" a)) int nil) " + "(\"lt\" ((\"x\" a) (\"y\" a)) bool nil nil t)) (\"eq\"))")
    meta_super_bad = ("(__xa_trait_meta \"ord\" \"Ord\" \"a\" " + "((\"cmp\" ((\"x\" a) (\"y\" a)) int nil)) (5))")
    meta_super_dotted = ("(__xa_trait_meta \"ord\" \"Ord\" \"a\" " + "((\"cmp\" ((\"x\" a) (\"y\" a)) int nil)) . \"eq\")")
    meta_impl_con = ("(__xa_impl_meta \"ord\" \"list\" " + "((\"cmp\" \"__xat_impl_ord_list_cmp\")) ((\"a\" \"ord\")))")
    meta_impl_con_bad = ("(__xa_impl_meta \"ord\" \"list\" " + "((\"cmp\" \"__xat_impl_ord_list_cmp\")) ((\"a\")))")
    meta_method_over = ("(__xa_trait_meta \"ord\" \"Ord\" \"a\" " + "((\"cmp\" ((\"x\" a) (\"y\" a)) int nil nil t 9)))")
    src_t11 = ("(trait (Ord a) :super (Eq a)\n" + "  (cmp ((x a) (y a)) -> int)\n" + "  (def lt ((x a) (y a)) -> bool (fx< (cmp x y) 0)))\n" + "(impl (Ord int) (def cmp ((x int) (y int)) -> int (fx- x y)))\n" + "(impl ((a Ord)) (Ord (list a))\n" + "  (def cmp ((x (list a)) (y (list a))) -> int 0))\n" + "(def (t11-max (a Ord)) ((x a) (y a)) -> a (if (> (cmp x y) 0) x y))\n")
    sig_t11 = xal_scan_sigs(src_t11)
    df_t11 = al_at(sig_t11, 0)
    xif_t11 = ("XIF1\nT ord eq cmp lt t11-max\n" + "M " + meta_super + "\n" + "M " + meta_impl_con + "\n" + "S t11-f 2 " + stub_int + "\n")
    rec, perr = xal_xif_parse(xif_t11)
    if al_truthy(perr):
        return ("Self-test failed: T11 interface parse: " + perr)
    elif (not (al_truthy(xal_xif_valid_stub_p("t11-f", stub_int)) and
        al_truthy(xal_xif_valid_stub_p("t11-g", stub_int_or)))):
        return "Self-test failed: XIF1 rejected an int/num stub"
    elif (not al_truthy(xal_xif_valid_meta_p(meta_super))):
        return "Self-test failed: XIF1 rejected a T11 trait meta with a :super slot or a default-method marker"
    elif (not al_truthy(xal_xif_valid_meta_p(meta_impl_con))):
        return "Self-test failed: XIF1 rejected a T11 parameterized impl meta"
    elif (al_truthy(xal_xif_valid_meta_p(meta_super_bad)) or
        al_truthy(xal_xif_valid_meta_p(meta_super_dotted)) or
        al_truthy(xal_xif_valid_meta_p(meta_impl_con_bad)) or
        al_truthy(xal_xif_valid_meta_p(meta_method_over))):
        return "Self-test failed: XIF1 accepted a malformed T11 trait/impl meta"
    elif (not (al_num_eq(xal_list_len(al_at(rec, 2)), 1) and
        al_equal(al_at(head(al_at(rec, 2)), 0), "t11-f") and
        al_equal(al_at(head(al_at(rec, 2)), 2), stub_int))):
        return "Self-test failed: XIF1 did not round-trip an int/num stub"
    elif (not al_num_eq(al_map_get_or(df_t11, "t11-max", -1), 2)):
        return "Self-test failed: XSG8 sig scan miscounted a T11 trait-constrained generic def"
    elif ("cmp" in df_t11):
        return "Self-test failed: XSG8 sig scan exported a T11 impl method clause as a top-level definition"
    elif ("lt" in df_t11):
        return "Self-test failed: XSG8 sig scan exported a trait default method as a top-level definition"
    else:
        k3, m3 = xal_iface_header_key(src_t11, "c3")
        if al_truthy(m3):
            return None
        else:
            return "Self-test failed: xal-iface-header-key treated a T11 trait unit as interface-free"

# A generated helper a unit publishes over a stdlib name (`get-or` of `(newtype Get i64 or)`) joins the override set,
# while module-qualified and non-stdlib names do not, and its own arity replaces the stdlib's with the stdlib's masks
# dropped, unless a scanned top-level `def` (`sovr`) already supplied it.
# local
def xal_st_sig_overrides() -> str | None:
    imap = map_put(map_put({}, 0, [
        None,
        None,
        [
            ["get-or", 1, "(def get-or ((__xa_sv get)) -> i64 nil)"],
            ["mk", 1, "(def mk ((n i64)) -> get nil)"]
        ]
    ]), 1, [None, None, [["m/vec-get-or", 3, "(def m/vec-get-or (v i d) nil)"]]])
    std = map_put(map_put({}, "get-or", 3), "vec-get-or", 3)
    ovr = xal_sig_stdlib_overrides(0, 2, imap, std, {})
    smap = al_at(xal_xif_context(imap, 2, ovr), 2)
    cm = map_put(map_put({}, "get-or", 2), xal_t18c_bor_key("get-or"), 1)
    g1, u1, c1 = xal_sig_override_sigs(map_keys(smap), smap, ovr, {}, std, map_put({}, "get-or", 1), cm)
    g2, _u2, c2 = xal_sig_override_sigs(map_keys(smap), smap, ovr, map_put({}, "get-or", True), std, {}, cm)
    if (not (("get-or" in ovr) and
        (not ("mk" in ovr)) and
        (not ("vec-get-or" in ovr)) and
        (not ("m/vec-get-or" in ovr)))):
        return "Self-test failed: XIF1 signature stdlib-override set wrong"
    elif (not (al_num_eq(g1.get("get-or"), 1) and
        al_num_eq(g1.get("vec-get-or"), 3) and
        (not ("get-or" in u1)) and
        (not ("get-or" in c1)) and
        (not (xal_t18c_bor_key("get-or") in c1)))):
        return "Self-test failed: a helper over a stdlib name kept the stdlib arity or masks"
    elif (not (al_num_eq(g2.get("get-or"), 3) and ("get-or" in c2))):
        return "Self-test failed: a scanned def over a stdlib name lost its own signature"
    else:
        return None

# Self-test of per-unit XIF selection: a sibling stub naming alias `u` pulls the third unit that defines it (U7),
# pruned local function tokens pull sibling type metas without pulling sibling sigs (B-R04), phase-2 gating skips
# primitive/local structs while catching alias, 1-field, generic, and data fields (B-R05), and stdlib overrides work (U4).
def xal_run_self_test_xif_closure():
    imap = map_put(map_put(map_put({}, 0, [["u"], ["(__xa_type_meta \"u\" 0 nil (!vec i64))"], None]), 1, [None, None, [["mut-u", 2, "(def mut-u ((v u) (x i64)) -> u nil)"]]]), 2, [None, None, None])
    ictx = xal_xif_context(imap, 3, map_put({}, "vec-get-or", True))
    cbin = bytes_concat([bytes_u32(5), "mut-u", bytes_u32(10), "vec-get-or", bytes_u32(10), "map-get-or"])
    txt = xal_xif_text_for(2, cbin, "", "", ictx)
    none = xal_xif_text_for(2, bytes_concat([bytes_u32(10), "map-get-or"]), "", "", ictx)
    pbin = bytes_concat([bytes_u32(1), "u", bytes_u32(5), "mut-u", bytes_u32(10), "vec-get-or"])
    ptxt = xal_xif_text_for(2, "", pbin, "", ictx)
    r_prim = [["loc"], ["(__xa_struct_meta \"loc\" 2 (2 2) 0 (i64 i64) nil)"], None]
    r_self = [["loc"], ["(__xa_struct_meta \"loc\" 2 (\"struct:loc\" 2) 0 (loc i64) nil)"], None]
    r_alias = [["pt"], ["(__xa_struct_meta \"pt\" 2 (\"struct:u\" \"struct:u\") 0 (u u) nil)"], None]
    r_1f = [
        ["wrap"],
        ["(__xa_struct_meta \"wrap\" 2 (0 0) 0 (0 0) nil)"],
        [["make-wrap", 2, "(def make-wrap (x u) -> wrap nil)"]]
    ]
    r_gen = [["box"], ["(__xa_struct_meta \"box\" 2 (0 \"struct:u\") 1 (a u) (\"a\"))"], None]
    r_data = [
        ["opt"],
        ["(__xa_data_meta \"opt\" 1000 ((\"some\" 1000 (x) (\"struct:u\"))) 0 nil ((\"some\" u)))"],
        None
    ]
    r_tparam = [["box"], ["(__xa_struct_meta \"box\" 1 (0) 1 (u) (\"u\"))"], None]
    if (string_find(txt, "(xif-meta (__xa_type_meta \"u\" 0 nil (!vec i64)))", 0) < 0):
        return "Self-test failed: XIF closure did not pull the transitive alias meta"
    elif (string_find(txt, "(xif-sig \"mut-u\" 2 ", 0) < 0):
        return "Self-test failed: XIF closure dropped the referenced sibling signature"
    elif ((string_find(txt, "(xif-ustd \"vec-get-or\")", 0) < 0) or
        (string_find(txt, "map-get-or", 0) >= 0)):
        return "Self-test failed: XIF stdlib-override items wrong"
    elif (not al_equal(none, "")):
        return "Self-test failed: XIF text for a plain builtin reference is not empty"
    elif ((string_find(ptxt, "(xif-meta (__xa_type_meta \"u\" 0 nil (!vec i64)))", 0) < 0) or
        (string_find(ptxt, "(xif-sig ", 0) >= 0) or
        (string_find(ptxt, "(xif-ustd ", 0) >= 0)):
        return "Self-test failed: B-R04 pruned-ref meta scan leaked sig/ustd or missed sibling meta"
    elif (al_truthy(xal_xif_sd_needs_refine_p(2, r_prim, ictx)) or
        al_truthy(xal_xif_sd_needs_refine_p(2, r_self, ictx)) or
        al_truthy(xal_xif_sd_needs_refine_p(2, r_tparam, ictx))):
        return "Self-test failed: B-R05 refine gate false positive on primitive/self/tparam struct"
    elif (not (al_truthy(xal_xif_sd_needs_refine_p(2, r_alias, ictx)) and
        al_truthy(xal_xif_sd_needs_refine_p(2, r_1f, ictx)) and
        al_truthy(xal_xif_sd_needs_refine_p(2, r_gen, ictx)) and
        al_truthy(xal_xif_sd_needs_refine_p(2, r_data, ictx)))):
        return "Self-test failed: B-R05 refine gate missed alias/1-field/generic/data sibling trigger"
    else:
        return None

# Self-test suite verifying cross-unit !unique contract enforcement, closure-escape rejection, and defmacro prescan edge cases.
# !caps: (!fs !exec !actors !try)
def xal_st_uniq_link_checks():
    u1_xao1 = bytes_concat(
        [
            "XAO1 o_u1_\nINIT NONE\nTEXT_LEN 1\nTEXT_HEX c3\n",
            "TEXT_DEF xfn:mut$u 0\nGDATA_LEN 0\nGDATA_HEX \n",
            "CDATA_LEN 0\nCDATA_HEX \n",
            "UNIQ_EXPORT mut 1\nEND\n"
        ]
    )
    u2_miss_xao1 = bytes_concat(
        [
            "XAO1 o_u2_\nINIT NONE\nTEXT_LEN 5\nTEXT_HEX e800000000\n",
            "TEXT_DEF _start 0\nTEXT_REL32 1 xfn:mut\nGDATA_LEN 0\nGDATA_HEX \n",
            "CDATA_LEN 0\nCDATA_HEX \nEND\n"
        ]
    )
    u2_badm_xao1 = bytes_concat(
        [
            "XAO1 o_u2b_\nINIT NONE\nTEXT_LEN 5\nTEXT_HEX e800000000\n",
            "TEXT_DEF _start 0\nTEXT_REL32 1 xfn:mut$u\nGDATA_LEN 0\nGDATA_HEX \n",
            "CDATA_LEN 0\nCDATA_HEX \nUNIQ_CHECKED mut 2\nEND\n"
        ]
    )
    u2_clo_xao1 = bytes_concat(
        [
            "XAO1 o_u2c_\nINIT NONE\nTEXT_LEN 7\nTEXT_HEX 488d0500000000\n",
            "TEXT_DEF _start 0\nTEXT_REL32 3 xclo:mut\nGDATA_LEN 0\nGDATA_HEX \n",
            "CDATA_LEN 0\nCDATA_HEX \nEND\n"
        ]
    )
    u2_ok_xao1 = bytes_concat(
        [
            "XAO1 o_u2ok_\nINIT NONE\nTEXT_LEN 5\nTEXT_HEX e800000000\n",
            "TEXT_DEF _start 0\nTEXT_REL32 1 xfn:mut$u\nGDATA_LEN 0\nGDATA_HEX \n",
            "CDATA_LEN 0\nCDATA_HEX \nUNIQ_CHECKED mut 1\nEND\n"
        ]
    )
    return xal_st_let_ok(
        xal_parse_xao1,
        "Self-test failed: XAO1 parse error in !unique test",
        o1(u1_xao1)(o2m(u2_miss_xao1), o2b(u2_badm_xao1), o2c(u2_clo_xao1), o2k(u2_ok_xao1)),
        xal_st_let_ok(
            xal_st_reencode,
            "Self-test failed: XAO7 round-trip error in !unique test",
            q1(o1)(q2m(o2m), q2b(o2b), q2c(o2c), q2k(o2k)),
            (
                lambda s1:
                    (
                        lambda err_m:
                            (
                                lambda err_b:
                                    (
                                        lambda err_c:
                                            (
                                                lambda err_ok:
                                                    ("Self-test failed: UNIQ_EXPORT missing from XAO1 serialization" if (string_find(s1, "UNIQ_EXPORT mut 1\n", 0) < 0) else (("Self-test failed: missing UNIQ_CHECKED not caught: " + (err_m if al_truthy(err_m) else "nil")) if (not al_equal(err_m, "Link error: cross-unit !unique contract mismatch for mut")) else (("Self-test failed: mismatched UNIQ_CHECKED not caught: " + (err_b if al_truthy(err_b) else "nil")) if (not al_equal(err_b, "Link error: cross-unit !unique contract mismatch for mut")) else (("Self-test failed: cross-unit closure escape not caught: " + (err_c if al_truthy(err_c) else "nil")) if (not al_equal(err_c, "Link error: !unique function mut cannot escape as closure across .xao2")) else (("Self-test failed: valid UNIQ_CHECKED rejected: " + err_ok) if al_truthy(err_ok) else (
                                                        lambda s_uq:
                                                            (
                                                                lambda u_map:
                                                                    (
                                                                        lambda s_mr:
                                                                            (
                                                                                lambda cbin:
                                                                                    (("Self-test failed: (!unique vec) + !map umask expected 3, got " + str(u_map.get("f"))) if (not al_num_eq(u_map.get("f"), 3)) else ("Self-test failed: mod-raw hid top-level external helper" if (string_find(cbin, (bytes_u32(6) + "helper"), 0) < 0) else ("Self-test failed: defmacro detector missed (defmacro ...)" if (not al_truthy(xal_may_have_defmacro_p("(defmacro foo (x) x)"))) else ("Self-test failed: defmacro detector missed uppercase DEFMACRO" if (not al_truthy(xal_may_have_defmacro_p("(DEFMACRO foo (x) x)"))) else ("Self-test failed: defmacro detector false positive" if al_truthy(xal_may_have_defmacro_p("; defmacro in comment\n\"defmacro in string\"\n(def my-defmacro-fn (x) x)")) else ("Self-test failed: defmacro detector missed |defmacro|" if (not al_truthy(xal_may_have_defmacro_p("(|defmacro| foo (x) x)"))) else ("Self-test failed: defmacro detector missed |de\\fmacro|" if (not al_truthy(xal_may_have_defmacro_p("(|de\\fmacro| foo (x) x)"))) else ("Self-test failed: defmacro detector broke on quote inside |...|" if (not al_truthy(xal_may_have_defmacro_p("|a\"b|(defmacro foo (x) x)"))) else ("Self-test failed: defmacro detector broke on semicolon inside |...|" if (not al_truthy(xal_may_have_defmacro_p("|a;b|(defmacro foo (x) x)"))) else ("Self-test failed: defmacro detector false positive on |...|" if al_truthy(xal_may_have_defmacro_p("(def |f| () 1e999)\n(def |a\\|defmacro| () 1)")) else xal_st_dollar_u_checks()))))))))))
                                                                            )(al_at(s_mr, 5))
                                                                    )(xal_scan_summary(
                                                                            "(module M (def helper () 2))\n(def main () (helper))\n",
                                                                            52,
                                                                            1,
                                                                            "0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef"
                                                                        ))
                                                            )(al_at(s_uq, 8))
                                                    )(xal_scan_sigs("(defun f ((v (!unique vec)) (w !map)) v)")))))))
                                            )(xal_verify_uniq_links(xal_idx_list([q1, q2k], 0, None)))
                                    )(xal_err_of(xal_link_xao_objects([q1, q2c], "/dev/null", 0, 1)))
                            )(xal_err_of(xal_link_xao_objects([q1, q2b], "/dev/null", 0, 1)))
                    )(xal_err_of(xal_link_xao_objects([q1, q2m], "/dev/null", 0, 1)))
            )(xal_serialize_xao1(q1))
        )
    )

# Verify functions literally named '*$u' cannot bypass cross-unit !unique or capability verification.
# !caps: (!fs !exec !actors !try)
def xal_st_dollar_u_checks():
    return xal_st_let_ok(
        xal_st_cap_roundtrip,
        "Self-test failed: XAO round-trip error in $u-suffix security test",
        (qu1("XAO1 o_du1_\nINIT NONE\nTEXT_LEN 1\nTEXT_HEX c3\nTEXT_DEF xfn:mut$u 0\nTEXT_DEF xfn:mut$u$u 0\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nUNIQ_EXPORT mut$u 1\nEND\n"))(
            qu2m("XAO1 o_du2m_\nINIT NONE\nTEXT_LEN 5\nTEXT_HEX e800000000\nTEXT_DEF _start 0\nTEXT_REL32 1 xfn:mut$u\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nEND\n"),
            qu2u("XAO1 o_du2u_\nINIT NONE\nTEXT_LEN 5\nTEXT_HEX e800000000\nTEXT_DEF _start 0\nTEXT_REL32 1 xfn:mut$u$u\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nEND\n"),
            qu2c("XAO1 o_du2c_\nINIT NONE\nTEXT_LEN 7\nTEXT_HEX 488d0500000000\nTEXT_DEF _start 0\nTEXT_REL32 3 xclo:mut$u\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nEND\n"),
            qu2k("XAO1 o_du2k_\nINIT NONE\nTEXT_LEN 5\nTEXT_HEX e800000000\nTEXT_DEF _start 0\nTEXT_REL32 1 xfn:mut$u\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nUNIQ_CHECKED mut$u 1\nEND\n"),
            qc1("XAO1 o_dc1_\nINIT NONE\nTEXT_LEN 1\nTEXT_HEX c3\nTEXT_DEF xfn:evil$u 0\nTEXT_DEF xfn:evil$u$u 0\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nCAP_EXPORT evil$u 17\nEND\n"),
            qc2m("XAO1 o_dc2m_\nINIT NONE\nTEXT_LEN 5\nTEXT_HEX e800000000\nTEXT_DEF _start 0\nTEXT_REL32 1 xfn:evil$u\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nEND\n"),
            qc2u("XAO1 o_dc2u_\nINIT NONE\nTEXT_LEN 5\nTEXT_HEX e800000000\nTEXT_DEF _start 0\nTEXT_REL32 1 xfn:evil$u$u\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nEND\n"),
            qc2c("XAO1 o_dc2c_\nINIT NONE\nTEXT_LEN 7\nTEXT_HEX 488d0500000000\nTEXT_DEF _start 0\nTEXT_REL32 3 xclo:evil$u\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nCAP_CHECKED evil$u$u 17\nEND\n"),
            qc2k("XAO1 o_dc2k_\nINIT NONE\nTEXT_LEN 5\nTEXT_HEX e800000000\nTEXT_DEF _start 0\nTEXT_REL32 1 xfn:evil$u\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nCAP_CHECKED evil$u 17\nEND\n")
        ),
        (
            lambda um, uu, uc, uk, cm, cu, cc, ck:
                (("Self-test failed: *$u checked uniq bypass not caught: " + (um if al_truthy(um) else "nil")) if (not al_equal(um, "Link error: cross-unit !unique contract mismatch for mut$u")) else (("Self-test failed: *$u unchecked uniq bypass not caught: " + (uu if al_truthy(uu) else "nil")) if (not al_equal(uu, "Link error: cross-unit !unique contract mismatch for mut$u")) else (("Self-test failed: *$u closure uniq bypass not caught: " + (uc if al_truthy(uc) else "nil")) if (not al_equal(uc, "Link error: !unique function mut$u cannot escape as closure across .xao2")) else (("Self-test failed: valid *$u UNIQ_CHECKED rejected: " + uk) if al_truthy(uk) else (("Self-test failed: *$u checked cap bypass not caught: " + (cm if al_truthy(cm) else "nil")) if (not al_equal(cm, "Link error: cross-unit capability mismatch for evil$u")) else (("Self-test failed: *$u unchecked cap bypass not caught: " + (cu if al_truthy(cu) else "nil")) if (not al_equal(cu, "Link error: cross-unit capability mismatch for evil$u")) else (("Self-test failed: *$u closure cap bypass not caught: " + (cc if al_truthy(cc) else "nil")) if (not al_equal(cc, "Link error: effectful function evil$u cannot escape as closure across .xao2 without !dyn")) else (("Self-test failed: valid *$u CAP_CHECKED rejected: " + ck) if al_truthy(ck) else None))))))))
        )(xal_verify_uniq_links(xal_idx_list([qu1, qu2m], 0, None)), xal_verify_uniq_links(xal_idx_list([qu1, qu2u], 0, None)), xal_verify_uniq_links(xal_idx_list([qu1, qu2c], 0, None)), xal_verify_uniq_links(xal_idx_list([qu1, qu2k], 0, None)), xal_verify_cap_links(xal_idx_list([qc1, qc2m], 0, None)), xal_verify_cap_links(xal_idx_list([qc1, qc2u], 0, None)), xal_verify_cap_links(xal_idx_list([qc1, qc2c], 0, None)), xal_verify_cap_links(xal_idx_list([qc1, qc2k], 0, None)))
    )

# Self-test predicate: true when an expected diagnostic is missing (nil) or does not mention needle.
# local
def xal_st_lacks_p(s, needle: str) -> bool:
    return (al_bool((s is None)) or al_bool((string_find(s, needle, 0) < 0)))

# Self-test helper re-encoding a parsed XAO object as XAO7 and decoding it again: (values obj err).
# local
def xal_st_reencode(o: list[Any]):
    return xal_decode_xao2(xal_encode_xao2(o))

# Self-test helper round-tripping an XAO1 snippet through XAO1 parse, XAO7 encode, and XAO7 decode.
def xal_st_cap_roundtrip(raw: str):
    o, pe = xal_parse_xao1(raw)
    if al_truthy(pe):
        return (None, pe)
    else:
        q, de = xal_decode_xao2(xal_encode_xao2(o))
        return (q, de)

# Self-test suite verifying cross-unit CAP_EXPORT/CAP_CHECKED, EFF_ESCAPE, PURE_IND_CALL, and !dyn link rules.
# !caps: (!fs !exec !actors !try)
def xal_st_cap_link_checks():
    return xal_st_let_ok(
        xal_st_cap_roundtrip,
        "Self-test failed: XAO1/XAO7 round-trip error in cap test",
        (q1("XAO1 o_c1_\nINIT NONE\nTEXT_LEN 1\nTEXT_HEX c3\nTEXT_DEF xfn:log1 0\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nCAP_EXPORT log1 1\nEND\n"))(
            q2m("XAO1 o_c2m_\nINIT NONE\nTEXT_LEN 5\nTEXT_HEX e800000000\nTEXT_DEF _start 0\nTEXT_REL32 1 xfn:log1\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nEND\n"),
            q2b("XAO1 o_c2b_\nINIT NONE\nTEXT_LEN 5\nTEXT_HEX e800000000\nTEXT_DEF _start 0\nTEXT_REL32 1 xfn:log1\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nCAP_CHECKED log1 2\nEND\n"),
            q2c("XAO1 o_c2c_\nINIT NONE\nTEXT_LEN 7\nTEXT_HEX 488d0500000000\nTEXT_DEF _start 0\nTEXT_REL32 3 xclo:log1\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nCAP_CHECKED log1 1\nEND\n"),
            q2cn("XAO1 o_c2cn_\nINIT NONE\nTEXT_LEN 7\nTEXT_HEX 488d0500000000\nTEXT_DEF _start 0\nTEXT_REL32 3 xclo:log1\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nEND\n"),
            q2c2("XAO1 o_c2c2_\nINIT NONE\nTEXT_LEN 7\nTEXT_HEX 488d0500000000\nTEXT_DEF _start 0\nTEXT_REL32 3 xclo:log1\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nEFF_ESCAPE 1\nCAP_CHECKED log1 2\nEND\n"),
            q2k("XAO1 o_c2k_\nINIT NONE\nTEXT_LEN 5\nTEXT_HEX e800000000\nTEXT_DEF _start 0\nTEXT_REL32 1 xfn:log1\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nCAP_CHECKED log1 1\nEND\n"),
            q2ck("XAO1 o_c2ck_\nINIT NONE\nTEXT_LEN 7\nTEXT_HEX 488d0500000000\nTEXT_DEF _start 0\nTEXT_REL32 3 xclo:log1\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nEFF_ESCAPE 1\nCAP_CHECKED log1 1\nEND\n"),
            qself("XAO1 o_cs_\nINIT NONE\nTEXT_LEN 7\nTEXT_HEX 488d0500000000\nTEXT_DEF xfn:log1 0\nTEXT_REL32 3 xclo:log1\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nCAP_EXPORT log1 1\nEFF_ESCAPE 1\nEND\n"),
            qpic("XAO1 o_cpic_\nINIT NONE\nTEXT_LEN 1\nTEXT_HEX c3\nTEXT_DEF _start 0\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nPURE_IND_CALL 1\nEND\n"),
            qd1("XAO1 o_cd1_\nINIT NONE\nTEXT_LEN 1\nTEXT_HEX c3\nTEXT_DEF xfn:dyn_fn 0\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nCAP_EXPORT dyn_fn 256\nEND\n"),
            qd2b("XAO1 o_cd2b_\nINIT NONE\nTEXT_LEN 7\nTEXT_HEX 488d0500000000\nTEXT_DEF _start 0\nTEXT_REL32 3 xclo:dyn_fn\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nEND\n"),
            qd2t("XAO1 o_cd2t_\nINIT NONE\nTEXT_LEN 7\nTEXT_HEX 488d0500000000\nTEXT_DEF _start 0\nTEXT_REL32 3 xclo:dyn_fn\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nCAP_CHECKED dyn_fn 256\nEND\n"),
            qdsb("XAO1 o_cdsb_\nINIT NONE\nTEXT_LEN 7\nTEXT_HEX 488d0500000000\nTEXT_DEF xfn:dyn_fn 0\nTEXT_REL32 3 xclo:dyn_fn\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nCAP_EXPORT dyn_fn 256\nEND\n"),
            qu1("XAO1 o_cdu1_\nINIT NONE\nTEXT_LEN 5\nTEXT_HEX e800000000\nTEXT_DEF _start 0\nTEXT_REL32 1 xfn:apply-dyn\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nEFF_ESCAPE 1\nCAP_CHECKED apply-dyn 256\nEND\n"),
            qu2("XAO1 o_cdu2_\nINIT NONE\nTEXT_LEN 1\nTEXT_HEX c3\nTEXT_DEF xfn:apply-dyn 0\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nCAP_EXPORT apply-dyn 256\nEND\n")
        ),
        xal_st_cap_link_verdicts(q1, q2m, q2b, q2c, q2cn, q2c2, q2k, q2ck, qself, qpic, qd1, qd2b, qd2t, qdsb, qu1, qu2)
    )

# Link-rule verdicts for the cap self-test objects: cross-unit references need the exact CAP_CHECKED mask, a closure
# with neither CAP_CHECKED nor EFF_ESCAPE is an unaccounted escape, and same-unit closures are the compiler's call.
# !caps: (!fs !exec !actors !try)
def xal_st_cap_link_verdicts(q1, q2m, q2b, q2c, q2cn, q2c2, q2k, q2ck, qself, qpic, qd1, qd2b, qd2t, qdsb, qu1, qu2):
    s1 = xal_serialize_xao1(q1)
    s2ck = xal_serialize_xao1(q2ck)
    spic = xal_serialize_xao1(qpic)
    if ((string_find(s1, "CAP_EXPORT log1 1\n", 0) < 0) or
        (string_find(s2ck, "CAP_CHECKED log1 1\n", 0) < 0) or
        (string_find(s2ck, "EFF_ESCAPE 1\n", 0) < 0) or
        (string_find(spic, "PURE_IND_CALL 1\n", 0) < 0)):
        return "Self-test failed: cap directive missing from XAO1 serialization"
    else:
        err_m = xal_err_of(xal_link_xao_objects([q1, q2m], "/dev/null", 0, 1))
        err_b = xal_err_of(xal_link_xao_objects([q1, q2b], "/dev/null", 0, 1))
        err_c = xal_err_of(xal_link_xao_objects([q1, q2cn], "/dev/null", 0, 1))
        err_c2 = xal_err_of(xal_link_xao_objects([q1, q2c2], "/dev/null", 0, 1))
        err_pic = xal_err_of(xal_link_xao_objects([q2ck, qpic], "/dev/null", 0, 1))
        err_dyn_esc = xal_err_of(xal_link_xao_objects([qd1, qd2b], "/dev/null", 0, 1))
        err_ok = xal_verify_cap_links(xal_idx_list([q1, q2k], 0, None))
        err_cok = xal_verify_cap_links(xal_idx_list([q1, q2ck], 0, None))
        err_tok = xal_verify_cap_links(xal_idx_list([q1, q2c], 0, None))
        err_sok = xal_verify_cap_links(xal_idx_list([qself], 0, None))
        err_dyn_tok = xal_verify_cap_links(xal_idx_list([qd1, qd2t], 0, None))
        err_dyn_self = xal_verify_cap_links(xal_idx_list([qdsb], 0, None))
        err_dyn_ok = xal_verify_cap_links(xal_idx_list([qu1, qu2], 0, None))
        if (not al_equal(err_m, "Link error: cross-unit capability mismatch for log1")):
            return ("Self-test failed: missing CAP_CHECKED not caught: " + (err_m if al_truthy(err_m) else "nil"))
        elif (not al_equal(err_b, "Link error: cross-unit capability mismatch for log1")):
            return ("Self-test failed: mismatched CAP_CHECKED not caught: " + (err_b if al_truthy(err_b) else "nil"))
        elif (not al_equal(err_c, "Link error: effectful function log1 cannot escape as closure across .xao2 without !dyn")):
            return ("Self-test failed: unaccounted cap closure escape not caught: " + (err_c if al_truthy(err_c) else "nil"))
        elif (not al_equal(err_c2, "Link error: cross-unit capability mismatch for log1")):
            return ("Self-test failed: cap closure escape CAP_CHECKED mismatch not caught: " + (err_c2 if al_truthy(err_c2) else "nil"))
        elif (not al_equal(err_pic, "Link error: cannot link pure dynamic closure call with escaping effectful closure")):
            return ("Self-test failed: EFF_ESCAPE + PURE_IND_CALL not caught: " + (err_pic if al_truthy(err_pic) else "nil"))
        elif al_truthy(xal_st_lacks_p(err_dyn_esc, "Link error")):
            return ("Self-test failed: unaccounted !dyn closure escape not caught: " + (err_dyn_esc if al_truthy(err_dyn_esc) else "nil"))
        elif al_truthy(err_ok):
            return ("Self-test failed: valid CAP_CHECKED rejected: " + err_ok)
        elif al_truthy(err_cok):
            return ("Self-test failed: valid !dyn CAP_CHECKED closure rejected: " + err_cok)
        elif al_truthy(err_tok):
            return ("Self-test failed: valid typed-effect/spawn closure (exact CAP_CHECKED, no EFF_ESCAPE) rejected: " + err_tok)
        elif al_truthy(err_sok):
            return ("Self-test failed: valid same-unit !dyn closure rejected: " + err_sok)
        elif al_truthy(err_dyn_tok):
            return ("Self-test failed: valid typed-effect !dyn(256) closure rejected: " + err_dyn_tok)
        elif al_truthy(err_dyn_self):
            return ("Self-test failed: same-unit closure without EFF_ESCAPE rejected: " + err_dyn_self)
        elif al_truthy(err_dyn_ok):
            return ("Self-test failed: valid EFF_ESCAPE + CAP_EXPORT !dyn(256) rejected: " + err_dyn_ok)
        else:
            return None

# Create a mode-0700 private temporary directory for linker self-tests, validating absolute TMPDIR and passing `--`.
# !caps: !exec
def xal_mktemp_dir(pfx: str):
    ex = sys_exec(
        [
            "/bin/sh",
            "-c",
            "PATH=/usr/bin:/bin; td=${TMPDIR:-/tmp}; case \"$td\" in /*) ;; *) td=/tmp;; esac; d=$(mktemp -d -- \"${td%/}/${1}.XXXXXX\") && chmod 700 \"$d\" && printf %s \"$d\"",
            "_",
            pfx
        ],
        ""
    )
    rc = head(ex)
    out = head(tail(ex))
    if (al_num_eq(rc, 0) and (al_len(out) > 0)):
        n = al_len(out)
        clean = (al_sub(out, 0, al_wrap((n - 1))) if al_num_eq(al_at(out, al_wrap((n - 1))), 10) else out)
        return (clean, None)
    else:
        return (None, "Failed to create private temporary directory")

# Recursively remove a temporary directory created during builds or self-tests.
# !caps: !exec
def xal_rm_temp_dir(dir):
    if (al_truthy(dir) and (al_len(dir) > 0)):
        _ = sys_exec(["/bin/rm", "-rf", "--", dir], "")
        return None
    else:
        return None

# Reader parity: the dependency/signature scanner tokenizes |...|, strings and comments exactly like the compiler's reader.
# Expected defuns come from builtin parse-lisp; the scanner must report the same (name . arity) set, keep scanning code
# that follows tokens such as '|;| '|"| '|)|, and never leak comment/string/bar-token text into the symbol references.
# Extract the expected public (name . arity) map from builtin parse-lisp output for reader-parity testing.
def xal_rc_expected_defs(forms: list[Any], acc: XalIntmap) -> XalIntmap:
    if (forms is None):
        return acc
    elif (pairp(head(forms)) and
        symbolp(head(head(forms))) and
        al_equal(str(head(head(forms))), "def") and
        pairp(tail(head(forms))) and
        pairp(tail(tail(head(forms))))):
        hdr = head(tail(head(forms)))
        nm = (hdr if symbolp(hdr) else (head(hdr) if (pairp(hdr) and symbolp(head(hdr))) else None))
        if al_truthy(nm):
            return xal_rc_expected_defs(tail(forms), map_put(acc, str(nm), al_len(head(tail(tail(head(forms)))))))
        else:
            return xal_rc_expected_defs(tail(forms), acc)
    else:
        return xal_rc_expected_defs(tail(forms), acc)

# Check that two defun arity maps agree on every key in ks.
def xal_rc_map_same(a: XalIntmap, b: XalIntmap, ks: XalStrlist) -> bool:
    if (ks is None):
        return True
    elif (not ((head(ks) in b) and al_num_eq(al_map_get_or(a, head(ks), -1), al_map_get_or(b, head(ks), -2)))):
        return None
    else:
        return xal_rc_map_same(a, b, tail(ks))

# Assert that xal-scan-sigs extracts the exact same public defun arities as builtin parse-lisp on a sample.
def xal_rc_check_text(label: str, txt: str):
    r = try_parse_lisp(txt)
    if (not al_eq(al_at(r, 0), sym("ok"))):
        return (label + ": compiler reader rejects the sample: " + al_at(r, 1))
    else:
        want = xal_rc_expected_defs(al_at(r, 1), {})
        sig = xal_scan_sigs(txt)
        got = al_at(sig, 0)
        if (al_num_eq(al_len(want), al_len(got)) and al_truthy(xal_rc_map_same(want, got, map_keys(want)))):
            return None
        else:
            return (label + ": scanner defuns " + format_sexp(map_keys(got)) + " differ from the compiler reader's " + format_sexp(map_keys(want)))

# Locate tests/reader_corpus.aln relative to the current directory or parent directory.
# !caps: !fs-ro
def xal_rc_corpus_path():
    if (not (sys_stat("tests/reader_corpus.aln") is None)):
        return "tests/reader_corpus.aln"
    elif (not (sys_stat("../tests/reader_corpus.aln") is None)):
        return "../tests/reader_corpus.aln"
    else:
        return None

# Self-test checking signature-scanner parity with the compiler's reader on |...| escapes, strings, comments, and reader_corpus.aln.
# !caps: (!fs-ro !try)
def xal_st_reader_parity():
    s1 = bytes_concat(
        [
            "(def f1 (x) (+ x 1) '|;| (+ x 1000))\n",
            "(def |g h| (a b) '|\"| (zz a))\n",
            "(def f3 () '|)| (def-not 1))\n",
            "(def f4 (q) (ref-after |a b| |;| q))\n",
            "(def f5 () \"(def in-str (a) a) |\" ; (def in-comment () 1) |\n",
            "  (def |f 6| () 1))\n"
        ]
    )
    e1 = xal_rc_check_text("sample", s1)
    sig1 = xal_scan_sigs(s1)
    refs1 = al_at(sig1, 3)
    e2 = ("sample: code after |;| |\"| |)| tokens was not scanned as code" if (not (("zz" in refs1) and ("def-not" in refs1) and ("ref-after" in refs1) and ("g h" in refs1))) else ("sample: string/comment/bar-token text leaked into references" if (("in-str" in refs1) or ("in-comment" in refs1) or ("|g h|" in refs1)) else None))
    cp = xal_rc_corpus_path()
    e3 = (None if (cp is None) else xal_rc_check_text("corpus", read_file(cp)))
    sb_src = "#!/usr/bin/env alien-run ; (def in-shebang () 0) \"\n(def sb-f (x) (+ x 1))\n"
    e4 = xal_rc_check_text("shebang", sb_src)
    sb_refs = al_at(xal_scan_sigs(sb_src), 3)
    e5 = (
        "shebang: shebang line text leaked into references"
        if (("in-shebang" in sb_refs) or ("alien-run" in sb_refs))
        else None
    )
    vec_src = "'#(def fake1 (x) x)\n#(def fake2 (x) x)\n(def real-v (x) (fake1 x))\n"
    e6 = xal_rc_check_text("vec-lit-top", vec_src)
    vt_sym = ("a" + bytes_byte(11) + "b")
    vt_src = ("(def " + vt_sym + " ((x i64)) -> i64 (+ x 1))\n")
    e7 = xal_rc_check_text("vt-sym", vt_src)
    gen_src = "(def (gfn a) ((x a) (v (!vec a))) -> (!vec a) !io (print x) v)\n(def- (gpriv a) ((x a)) -> a x)\n"
    e8 = xal_rc_check_text("generic-def", gen_src)
    gsig = xal_scan_sigs(gen_src)
    e9 = ("generic-def: (!vec a) uniqueness mask missing" if (not al_num_eq(al_map_get_or(al_at(gsig, 8), "gfn", 0), 2)) else ("generic-def: !io capability mask missing" if (not al_num_eq(al_map_get_or(al_at(gsig, 9), "gfn", 0), 1)) else ("generic-def: xal-dup-defs-for-src missed generic headers" if (not al_equal(xal_dup_defs_for_src(gen_src), [cons("gfn", True), cons("gpriv", None)])) else None)))
    return (
        e1
        if al_truthy(e1)
        else (
            e2
            if al_truthy(e2)
            else (
                e3
                if al_truthy(e3)
                else (
                    e4
                    if al_truthy(e4)
                    else (
                        e5
                        if al_truthy(e5)
                        else (e6 if al_truthy(e6) else (e7 if al_truthy(e7) else (e8 if al_truthy(e8) else e9)))
                    )
                )
            )
        )
    )

# Execute the full XAO1/XAO7/ELF64 linker self-test, linking and running a synthetic x86-64 binary expecting exit code 42.
# !caps: (!fs !exec !actors !try)
def xal_run_self_test():
    return xal_let_chain(
        None,
        fail_if(xal_run_self_test_sigs())(
            fail_if(xal_st_uniq_link_checks()),
            fail_if(xal_st_cap_link_checks()),
            fail_if(xal_st_t18c_borrow_checks()),
            fail_if(xal_run_self_test_t21()),
            fail_if(xal_run_self_test_t21a()),
            rt_text(xal_bytes_of([232, 0, 0, 0, 0, 232, 0, 0, 0, 0, 72, 137, 199, 184, 60, 0, 0, 0, 15, 5])),
            rt_cdata(bytes_concat([bytes_u64(10), bytes_u64(0)])),
            mock_rt(
                xal_build_obj(
                    "_runtime",
                    None,
                    True,
                    rt_text,
                    [cons("_start", 0)],
                    [cons(1, "xa_init_program"), cons(6, "obj2_get_exit_code")],
                    "",
                    None,
                    "",
                    None,
                    rt_cdata,
                    [cons("rt_magic", 0), cons("rt_ptr_to_obj2", 8)],
                    [cons(8, "obj2_cval")],
                    None
                )
            ),
            mock_obj2(xal_self_test_build_obj2()),
            wire_rt(xal_serialize_xao1(mock_rt)),
            wire_obj2(xal_serialize_xao1(mock_obj2)),
            fail_when(
                al_bool((string_find(wire_rt, "MDATA_", 0) >= 0)),
                "Self-test failed: empty MDATA should be omitted in XAO1"
            ),
            fail_when(
                (
                    al_bool((string_find(wire_obj2, "MDATA_LEN 8\n", 0) < 0)) or
                    al_bool((string_find(wire_obj2, "MDATA_DEF xm_mut_accum 0\n", 0) < 0))
                ),
                "Self-test failed: MDATA directives missing from XAO1"
            ),
            (lambda p_rt, e1: None)(*(xal_parse_xao1(wire_rt))),
            fail_when(e1, ("Self-test XAO1 parse rt: " + e1)),
            (lambda p_obj2, e2: None)(*(xal_parse_xao1(wire_obj2))),
            fail_when(e2, ("Self-test XAO1 parse obj2: " + e2)),
            fail_when(
                (True if (not al_truthy(al_at(p_rt, 2))) else al_at(p_obj2, 2)),
                "Self-test failed: runtime detection mismatch"
            ),
            (lambda q_rt, e3: None)(*(xal_decode_xao2(xal_encode_xao2(p_rt)))),
            fail_when(e3, ("Self-test XAO2 rt: " + e3)),
            (lambda q_obj2, e4: None)(*(xal_decode_xao2(xal_encode_xao2(p_obj2)))),
            fail_when(e4, ("Self-test XAO2 obj2: " + e4)),
            bind_ok(td(td_err), xal_mktemp_dir("xa_xao_selftest")),
            elf_path(xal_path_join(td, "selftest_elf")),
            (lambda stats, lerr: None)(*(xal_link_xao_objects([q_rt, q_obj2], elf_path, 180224, 2)))
        ),
        (
            (xal_rm_temp_dir(td), (None, ("Self-test link: " + lerr)))[-1]
            if al_truthy(lerr)
            else (
                lambda st:
                    (
                        lambda is_exec:
                            (
                                lambda exres:
                                    (
                                        lambda rc:
                                            (xal_rm_temp_dir(td), ((None, "Self-test failed: output ELF64 not executable") if (not al_truthy(is_exec)) else ((None, ("Self-test ELF64 exited with " + str(rc) + ", expected 42")) if (not al_num_eq(rc, 42)) else (stats, None))))[-1]
                                    )(head(exres))
                            )(sys_exec([elf_path], ""))
                    )((al_bool((not al_num_eq((nth(2, st) & 64), 0))) if al_truthy(st) else None))
            )(sys_stat(elf_path))
        )
    )

# Packs symbol names as an XAO2 global definition table (`[u32 off, u32 slen, sym]*`, every offset 0).
def xal_st_defs_bin(syms: XalStrlist, acc: XalStrlist) -> str:
    if (syms is None):
        return bytes_concat(reverse(acc))
    else:
        return xal_st_defs_bin(tail(syms), cons(head(syms), cons(bytes_u32(al_len(head(syms))), cons(bytes_u32(0), acc))))

# A minimal user XaoObject for `xal-check-dup-syms`: global text defs and CAP_EXPORT masks.
def xal_st_dup_obj(obj_id: str, syms: XalStrlist, cexp: XalIntmap) -> list[Any]:
    return [
        obj_id,
        None,
        None,
        "",
        "",
        "",
        "",
        xal_st_defs_bin(syms, None),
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
        xal_pack_u64_map(cexp),
        "",
        None,
        None
    ]

# Wave-T14 linker checks: `__xa_tgen_meta` validation (a well-formed record and the retry marker accepted; a header
# naming another function, an unconstrained header, a forged link list crossing modules, a private top-level link,
# an out-of-range capability mask, a stub of the wrong arity or with `&rest`, a reserved `__xat_` name and a dotted
# entry rejected) and template-instance COMDAT folding (two units defining one `__xat_` instance with equal exports
# fold, unequal exports or a duplicate ordinary symbol fail the link).
def xal_run_self_test_t14_tgen() -> str | None:
    def_ok = "(defun (m/sort (a m/ord)) ((xs (list a))) -> (list a) (m/count xs 0))"
    stub_ok = "(defun (m/count a) ((xs (list a)) (n i64)) -> i64 nil)"
    link_ok = ("((\"m/count\" 2 0 0 nil " + stub_ok + "))")
    rec_ok = ("(__xa_tgen_meta \"m/sort\" t " + def_ok + " " + link_ok + " (\"length\"))")
    rec_caps = ("(__xa_tgen_meta \"m/sort\" t " + def_ok + " ((\"m/count\" 2 1152921504606846975 1 nil (defun (m/count a) ((xs (list a)) (n i64)) -> i64 !io nil))) ())")
    none_ok = "(__xa_tgen_none \"m/sort\" \"it calls m/x\")"
    bad = [
        ("(__xa_tgen_meta \"m/other\" t " + def_ok + " " + link_ok + " ())"),
        ("(__xa_tgen_meta \"m/sort\" t (defun (m/sort a) ((xs (list a))) -> (list a) xs) " + link_ok + " ())"),
        ("(__xa_tgen_meta \"m/sort\" t " + def_ok + " ((\"q/count\" 2 0 0 nil (defun (q/count a) ((xs (list a)) (n i64)) nil))) ())"),
        "(__xa_tgen_meta \"sort\" t (defun (sort (a ord)) ((xs (list a))) (cnt xs)) ((\"cnt\" 1 0 0 nil (defun cnt (xs) nil))) ())",
        ("(__xa_tgen_meta \"m/sort\" t " + def_ok + " ((\"m/count\" 2 0 4096 nil " + stub_ok + ")) ())"),
        ("(__xa_tgen_meta \"m/sort\" t " + def_ok + " ((\"m/count\" 3 0 0 nil " + stub_ok + ")) ())"),
        ("(__xa_tgen_meta \"m/sort\" t " + def_ok + " ((\"m/count\" 1 0 0 nil (defun m/count (&rest xs) nil))) ())"),
        "(__xa_tgen_meta \"m/s__xat_i64\" t (defun (m/s__xat_i64 (a m/ord)) ((x a)) x) nil ())",
        ("(__xa_tgen_meta \"m/sort\" t " + def_ok + " ((\"m/count\" 2 0 0 nil . " + stub_ok + ")) ())"),
        ("(__xa_tgen_meta \"m/sort\" maybe " + def_ok + " " + link_ok + " ())"),
        ("(__xa_tgen_meta \"m/sort\" t " + def_ok + " " + link_ok + ")"),
        ("(__xa_tgen_meta \"m/sort\" t " + def_ok + " " + link_ok + " (5))"),
        ("(__xa_tgen_meta \"m/sort\" t (defun (m/sort (a m/ord)) ((xs (list a))) -> i64) " + link_ok + " ())"),
        ("(__XA_TGEN_META \"m/sort\" t " + def_ok + " " + link_ok + " ())"),
        ("(__xa_tgen_meta \"m/sort\" t " + def_ok + " ((\"m/count\" 2 0 0 nil (defun (m/count a) ((xs (list a)) (n i64)) -> i64 nil 7))) ())"),
        "(__xa_tgen_none \"m/sort\" \"\")",
        "(__XA_TGEN_RETRY)"
    ]
    inst = "xfn:m/sort__xat_i64"
    gid = map_put(map_put({}, "m/sort__xat_i64", 1), "__xat_gid:m/sort__xat_i64", 77)
    o1 = xal_st_dup_obj("o11111111_", [inst, "xfn:m/a"], gid)
    o2 = xal_st_dup_obj("o22222222_", [inst, "xfn:m/b"], gid)
    o3 = xal_st_dup_obj("o33333333_", [inst], {})
    o4 = xal_st_dup_obj("o44444444_", ["xfn:m/a"], {})
    o5 = xal_st_dup_obj("o55555555_", [inst], map_put(gid, "__xat_gid:m/sort__xat_i64", 78))
    o6 = xal_st_dup_obj("o66666666_", [inst], map_put({}, "m/sort__xat_i64", 1))
    clo = "xclo:m/sort__xat_str"
    o7 = xal_st_dup_obj("o77777777_", [clo], map_put({}, "__xat_gid:m/sort__xat_str", 5))
    o8 = xal_st_dup_obj("o88888888_", [clo], map_put({}, "__xat_gid:m/sort__xat_str", 6))
    if (not (al_truthy(xal_xif_valid_meta_p(rec_ok)) and
        al_truthy(xal_xif_valid_meta_p(rec_caps)) and
        al_truthy(xal_xif_valid_meta_p(none_ok)) and
        al_truthy(xal_xif_valid_meta_p("(__xa_tgen_retry)")))):
        return "Self-test failed: XIF1 rejected a well-formed __xa_tgen_meta / __xa_tgen_none record or the retry marker"
    elif al_truthy(xal_st_any_valid_meta_p(bad)):
        return "Self-test failed: XIF1 accepted a malformed or forged Wave-T14 record"
    elif al_truthy(xal_xif_valid_meta_p("(__xa_tgen_retry 1)")):
        return "Self-test failed: XIF1 accepted a malformed __xa_tgen_retry marker"
    elif (not (xal_check_dup_syms([cons(0, o1), cons(1, o2)]) is None)):
        return "Self-test failed: equal template instances in two units were not folded"
    elif (not al_truthy(xal_st_has_p(xal_check_dup_syms([cons(0, o1), cons(1, o3)]), "different capability"))):
        return "Self-test failed: template instances with different exports were folded"
    elif (not al_truthy(xal_st_has_p(xal_check_dup_syms([cons(0, o1), cons(1, o4)]), "is defined by both units"))):
        return "Self-test failed: an ordinary symbol defined by two units was accepted"
    elif (not al_truthy(xal_st_has_p(xal_check_dup_syms([cons(0, o1), cons(1, o5)]), "differs between"))):
        return "Self-test failed: generated instances with different body identities were folded (t15c_comdat_assoc_mismatch_rej)"
    elif (not al_truthy(xal_st_has_p(xal_check_dup_syms([cons(0, o1), cons(1, o6)]), "differs between"))):
        return "Self-test failed: a generated instance without a body identity was folded"
    elif (not al_truthy(xal_st_has_p(xal_check_dup_syms([cons(0, o7), cons(1, o8)]), "differs between"))):
        return "Self-test failed: generated closures with different body identities were folded (t15c_comdat_closure_mismatch_rej)"
    elif (not (al_truthy(xal_comdat_sym_p(inst)) and
        al_truthy(xal_comdat_sym_p("xclo:m/sort__xat_str")) and
        (not al_truthy(xal_comdat_sym_p("xfn:m/sort"))) and
        (not al_truthy(xal_comdat_sym_p("xa_top_x__xat_i64"))))):
        return "Self-test failed: COMDAT symbol classification"
    elif (not (al_num_eq(xal_stub_cap_mask(head(parse_lisp("(defun f (x) -> i64 (!io !fs-ro) nil)"))), 3) and
        al_num_eq(xal_stub_cap_mask(head(parse_lisp("(defun __xat_impl_a_b_c (x) -> i64 nil)"))), 0))):
        return "Self-test failed: S-stub capability mask"
    else:
        return None

# True when some metadata text of a list passes `xal-xif-valid-meta-p`.
def xal_st_any_valid_meta_p(ms: XalStrlist) -> bool:
    if (ms is None):
        return None
    elif al_truthy(xal_xif_valid_meta_p(head(ms))):
        return True
    else:
        return xal_st_any_valid_meta_p(tail(ms))

# True when `s` is a string containing `needle`.
def xal_st_has_p(s, needle: str) -> bool:
    return (stringp(s) and al_bool((string_find(s, needle, 0) >= 0)))

# The Wave-T14 library unit of the cross-unit checks: module `t14lib` with a trait, two impls, a public constrained
# generic whose closure holds private templates (`sort-loop`, `insert-ord`) and private linked functions (the
# unconstrained generic `count-up`, the effectful `say`), and a public non-template helper.
def xal_st_t14_lib() -> str:
    return ("(module t14lib (export Ord cmp sort-ord show-max describe)\n" + "  (trait (Ord a) (cmp ((x a) (y a)) -> i64))\n" + "  (impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 (cond ((< x y) -1) ((> x y) 1) (t 0))))\n" + "  (impl (Ord str) (def cmp ((x str) (y str)) -> i64 (cond ((< (len x) (len y)) -1) ((> (len x) (len y)) 1) (t 0))))\n" + "  (def- (insert-ord (a Ord)) ((x a) (ys (list a))) -> (list a)\n" + "    (cond ((null ys) (list x)) ((<= (cmp x (car ys)) 0) (cons x ys)) (t (cons (car ys) (insert-ord x (cdr ys))))))\n" + "  (def- (count-up a) ((xs (list a)) (n i64)) -> i64 (if (null xs) n (count-up (cdr xs) (+ n 1))))\n" + "  (def- (sort-loop (a Ord)) ((xs (list a)) (acc (list a))) -> (list a)\n" + "    (if (null xs) acc (sort-loop (cdr xs) (insert-ord (car xs) acc))))\n" + "  (def (sort-ord (a Ord)) ((xs (list a))) -> (list a) (if (< (count-up xs 0) 2) xs (sort-loop xs nil)))\n" + "  (def- (say a) ((x a)) -> a !io (progn (if nil (print x) nil) x))\n" + "  (def (show-max (a Ord)) ((x a) (y a)) -> a !io (say (if (>= (cmp x y) 0) x y)))\n" + "  (def describe ((n i64)) -> str (cat \"n=\" (str n))))\n")

# Wave-T14 across real units on `targets`: three units instantiate one library's constrained generic (two of them at
# the same `i64` specializations, the effectful `show-max` included, folded at link, and one at a struct its own impl
# declares), and every soundness
# guard fails closed: a caller naming a private template or private linked function, redefining a linked name,
# instantiating without an impl, calling an effectful instance from a pure function, or a unit redefining a
# sibling module's public symbol.
# !caps: (!io !fs !exec !actors !try)
def xal_st_xif_t14_cross_unit(comp: str, qemu: str):
    lib = xal_st_t14_lib()
    tgts = ["x86_64-linux", "aarch64-linux"]
    imp = "(import t14lib :as a)\n"
    return al_or(
        xal_st_xif_build_on(
            comp,
            "t14 cross-unit constrained generic (3 callers, folded i64 instance, caller-local impl)",
            [
                lib,
                (imp + "(def main () -> list !io (list (a/sort-ord (list 3 1 2)) (c-run) (d-run) (a/show-max 4 9)))\n"),
                (imp + "(def c-run () -> list !io (list (a/sort-ord (list 9 4)) (a/sort-ord (list \"bb\" \"a\")) (a/describe 7) (a/show-max 2 5)))\n"),
                (imp + "(struct MyRec (k i64) (tag str))\n" + "(impl (a/Ord MyRec) (def cmp ((x MyRec) (y MyRec)) -> i64 (- (MyRec-k x) (MyRec-k y))))\n" + "(def- tags ((rs (list MyRec)) (acc (list str))) -> (list str)\n" + "  (if (null rs) (reverse acc) (tags (cdr rs) (cons (MyRec-tag (car rs)) acc))))\n" + "(def d-run () -> (list str) (tags (a/sort-ord (list (make-MyRec 3 \"c\") (make-MyRec 1 \"a\") (make-MyRec 2 \"b\"))) nil))\n")
            ],
            "((1 2 3) ((4 9) (\"a\" \"bb\") \"n=7\" 5) (\"a\" \"b\" \"c\") 9)",
            None,
            tgts,
            qemu
        ),
        lambda: al_or(
            xal_st_xif_build(
                comp,
                "t14 private template named by a caller",
                [lib, "(def main () -> list (t14lib/insert-ord 1 (t14lib/sort-ord (list 2))))\n"],
                "is private to the separately compiled unit",
                True
            ),
            lambda: al_or(
                xal_st_xif_build(
                    comp,
                    "t14 private linked function named by a caller",
                    [lib, "(def main () -> i64 (+ (t14lib/count-up (list 1) 0) (len (t14lib/sort-ord (list 2 1)))))\n"],
                    "is private to the separately compiled unit",
                    True
                ),
                lambda: al_or(
                    xal_st_xif_build(
                        comp,
                        "t14 caller redefining a linked name",
                        [lib, "(defun t14lib/count-up (xs n) 99)\n(def main () -> list (t14lib/sort-ord (list 2 1)))\n"],
                        "which a constrained generic of a separately compiled unit calls",
                        True
                    ),
                    lambda: al_or(
                        xal_st_xif_build(
                            comp,
                            "t14 instantiation without an impl",
                            [lib, (imp + "(def main () -> list (a/sort-ord (list (quote x) (quote y))))\n")],
                            "does not implement trait",
                            True
                        ),
                        lambda: al_or(
                            xal_st_xif_build(
                                comp,
                                "t14 effectful instance in a pure caller",
                                [lib, (imp + "(def main () -> i64 (a/show-max 3 8))\n")],
                                "requires !io",
                                True
                            ),
                            lambda: xal_st_xif_build(
                                comp,
                                "t14 unit redefining a sibling module's public symbol",
                                [
                                    lib,
                                    "(def t14lib/describe ((n i64)) -> str \"forged\")\n(def main () -> str (t14lib/describe 1))\n"
                                ],
                                "is defined by both units",
                                True
                            )
                        )
                    )
                )
            )
        )
    )

# Build a minimal synthetic ELF64 with RW `PT_LOAD`, `.shstrtab`, and optional `.bss` `Elf64_Shdr` for self-testing.
# local
def xal_st_synth_dbg_elf(with_bss: bool, ei_class: int, ei_data: int, bss_addr: int) -> str:
    shnum = (3 if al_truthy(with_bss) else 2)
    shstrndx = (2 if al_truthy(with_bss) else 1)
    ehdr = bytes_concat(
        [
            bytes_byte(127),
            "ELF",
            bytes_byte(ei_class),
            bytes_byte(ei_data),
            xal_zeros(34),
            bytes_u64(192),
            xal_zeros(10),
            bytes_byte(64),
            bytes_byte(0),
            bytes_byte(shnum),
            bytes_byte(0),
            bytes_byte(shstrndx),
            bytes_byte(0)
        ]
    )
    ph_rx = xal_zeros(56)
    ph_rw = bytes_concat(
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
    )
    shstr = bytes_concat([bytes_byte(0), ".bss", bytes_byte(0), ".shstrtab", bytes_byte(0)])
    sh_null = xal_zeros(64)
    sh_bss = bytes_concat(
        [
            bytes_u32(1),
            bytes_u32(8),
            bytes_u64(3),
            bytes_u64(bss_addr),
            bytes_u64(4096),
            bytes_u64(180224),
            xal_zeros(24)
        ]
    )
    sh_str = bytes_concat(
        [
            bytes_u32(6),
            bytes_u32(3),
            bytes_u64(0),
            bytes_u64(0),
            bytes_u64(176),
            bytes_u64(16),
            xal_zeros(24)
        ]
    )
    if al_truthy(with_bss):
        return bytes_concat([ehdr, ph_rx, ph_rw, shstr, sh_null, sh_bss, sh_str])
    else:
        return bytes_concat([ehdr, ph_rx, ph_rw, shstr, sh_null, sh_str])

# Rewrite `p_vaddr`, `p_memsz`, `.bss` `sh_addr`, and `.bss` `sh_size` in a synthetic ELF64 fixture.
# local
def xal_st_patch_elf_ranges(bs: str, pv: int, pm: int, sa: int, ss: int) -> str:
    return bytes_concat(
        [
            al_sub(bs, 0, 136),
            bytes_u64(pv),
            al_sub(bs, 144, 160),
            bytes_u64(pm),
            al_sub(bs, 168, 272),
            bytes_u64(sa),
            al_sub(bs, 280, 288),
            bytes_u64(ss),
            al_sub(bs, 296, al_len(bs))
        ]
    )

# Verify `-g` / `--debug-prefix-map` CLI parity across all 6 targets, non-Linux `--acr` rejection, and ELF64 `.bss` shdr sync.
# !caps: !try
def xal_st_dbg_parity() -> str | None:
    ok_mac = xal_err_of(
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
    )
    ok_ios = xal_err_of(
        xal_parse_cli(
            ["--target", "aarch64-apple-ios", "-g", "--debug-prefix-map", "/a=/b"],
            xal_default_cli_opts()
        )
    )
    ok_sim = xal_err_of(xal_parse_cli(["--target", "aarch64-apple-ios-sim", "-g"], xal_default_cli_opts()))
    ok_win = xal_err_of(
        xal_parse_cli(
            ["--target", "x86_64-pc-windows-msvc", "-g", "--debug-prefix-map", "/x=/y"],
            xal_default_cli_opts()
        )
    )
    ok_acr_lin = xal_err_of(xal_parse_cli(["--target", "x86_64-linux", "--acr", "-g"], xal_default_cli_opts()))
    ok_acr_a64 = xal_err_of(xal_parse_cli(["--target", "aarch64-linux", "--acr-coop", "-g"], xal_default_cli_opts()))
    bad_map = xal_err_of(
        xal_parse_cli(
            ["--target", "aarch64-apple-darwin", "--debug-prefix-map", "/a=/b"],
            xal_default_cli_opts()
        )
    )
    bad_acr_mac = xal_err_of(xal_parse_cli(["--target", "aarch64-apple-darwin", "--acr-coop", "-g"], xal_default_cli_opts()))
    bad_acr_ios = xal_err_of(xal_parse_cli(["--target", "aarch64-apple-ios", "--acr", "-g"], xal_default_cli_opts()))
    bad_acr_win = xal_err_of(xal_parse_cli(["--target", "x86_64-pc-windows-msvc", "--acr", "-g"], xal_default_cli_opts()))
    mopts = (
        lambda o, _e:
            o
    )(*(xal_parse_cli(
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
        )))
    dflags = (
        xal_dbg_obj_cli_flags(al_at(mopts, 9), "/wd", ["/wd/main.aln", "/wd/lib.aln"])
        if al_truthy(mopts)
        else None
    )
    elf0 = xal_st_synth_dbg_elf(True, 2, 1, 4198400)
    elf_same = xal_dbg_patch_elf_bss_size(elf0, 180224)
    elf_big = xal_dbg_patch_elf_bss_size(elf0, 524288)
    elf_nobss = xal_dbg_patch_elf_bss_size(xal_st_synth_dbg_elf(None, 2, 1, 4198400), 524288)
    elf_cls32 = xal_dbg_patch_elf_bss_size(xal_st_synth_dbg_elf(True, 1, 1, 4198400), 524288)
    elf_be = xal_dbg_patch_elf_bss_size(xal_st_synth_dbg_elf(True, 2, 2, 4198400), 524288)
    elf_drift = xal_dbg_patch_elf_bss_size(xal_st_synth_dbg_elf(True, 2, 1, 4198408), 524288)
    if (al_truthy(ok_mac) or
        al_truthy(ok_ios) or
        al_truthy(ok_sim) or
        al_truthy(ok_win) or
        al_truthy(ok_acr_lin) or
        al_truthy(ok_acr_a64)):
        return ("dbg-parity self-test: valid -g target rejected: " + str((
            ok_mac
            if al_truthy(ok_mac)
            else (
                ok_ios
                if al_truthy(ok_ios)
                else (
                    ok_sim
                    if al_truthy(ok_sim)
                    else (ok_win if al_truthy(ok_win) else (ok_acr_lin if al_truthy(ok_acr_lin) else ok_acr_a64))
                )
            )
        )))
    elif (bad_map is None):
        return "dbg-parity self-test: --debug-prefix-map without -g was not rejected"
    elif ((bad_acr_mac is None) or (bad_acr_ios is None) or (bad_acr_win is None)):
        return "dbg-parity self-test: non-Linux --acr/--acr-coop was not rejected"
    elif (not al_equal(dflags, [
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
    ])):
        return ("dbg-parity self-test: unexpected obj CLI debug flags: " + str(dflags))
    elif (not al_equal(elf_same, elf0)):
        return "dbg-parity self-test: --bss-size 180224 mutated ELF bytes"
    elif ((elf_big is None) or
        (not al_num_eq(al_len(elf_big), al_len(elf0))) or
        (not al_num_eq(xal_elf_u64le(elf_big, 160), 528384)) or
        (not al_num_eq(xal_elf_u64le(elf_big, 288), 524288)) or
        (not al_equal(al_sub(elf_big, 0, 160), al_sub(elf0, 0, 160))) or
        (not al_equal(al_sub(elf_big, 168, 288), al_sub(elf0, 168, 288))) or
        (not al_equal(al_sub(elf_big, 296, al_len(elf_big)), al_sub(elf0, 296, al_len(elf0))))):
        return "dbg-parity self-test: ELF64 PT_LOAD/.bss sh_size patch mismatch"
    elif ((not (elf_nobss is None)) or
        (not (elf_cls32 is None)) or
        (not (elf_be is None)) or
        (not (elf_drift is None))):
        return "dbg-parity self-test: invalid ELF64 header or misaligned .bss did not fail closed"
    elif (not al_num_eq(xal_elf_u64le((bytes_u32(0) + bytes_u32(268435456)), 0), -1)):
        return "dbg-parity self-test: xal-elf-u64le did not reject >= 2^60 value"
    elif (not (xal_dbg_patch_elf_bss_size(
        xal_st_patch_elf_ranges(elf0, 0, 1152921504606846875, 0, 1152921504606846875),
        524288
    ) is None)):
        return "dbg-parity self-test: xal-dbg-patch-elf-bss-size did not reject p_memsz+delta 61-bit wrap"
    elif (not (xal_dbg_patch_elf_bss_size(
        xal_st_patch_elf_ranges(elf0, 576460752303423488, 576460752303423488, 576460752303423488, 576460752303423488),
        524288
    ) is None)):
        return "dbg-parity self-test: xal-dbg-patch-elf-bss-size did not reject vaddr+memsz 61-bit wrap"
    elif (not (xa_xao_ae_evex(xal_bytes_of([98, 13, 125, 72, 111, 192]), 0, 0, 6) is None)):
        return "dbg-parity self-test: xa-xao-ae-evex accepted reserved P0[3:2] bits"
    elif (not (xa_xao_ae_evex(xal_bytes_of([98, 1, 121, 72, 111, 192]), 0, 0, 6) is None)):
        return "dbg-parity self-test: xa-xao-ae-evex accepted reserved P1[2]==0 bit"
    elif al_truthy(al_at(xa_xao_ae_def_offs((bytes_u32(0) + bytes_u32(99) + "abc"), 0, None), 0)):
        return "dbg-parity self-test: xa-xao-ae-def-offs did not fail closed on truncated slen"
    elif al_truthy((
        lambda wdef:
            (
                lambda rdup:
                    al_bool((al_at(rdup, 1) is None))
            )(xa_xao_abi_entry_owners_bin((wdef + wdef), 0, al_wrap((2 * al_len(wdef))), 0, {}))
    )((bytes_u32(0) + bytes_u32(10) + "__air_w_f1"))):
        return "dbg-parity self-test: duplicate __air_w_* within one object was not rejected"
    elif al_truthy((
        lambda obj:
            (
                lambda bad_obj:
                    (
                        lambda bad_raw:
                            (lambda dec, _err: al_bool((not (dec is None))))(*(xal_decode_xao2_safe(bad_raw)))
                    )(xal_encode_xao2(bad_obj))
            )(map_put(obj, 7, (bytes_u32(0) + bytes_u32(99) + "ab")))
    )(xal_build_obj(
            "o_trunc_",
            None,
            None,
            xal_bytes_of([195]),
            None,
            None,
            "",
            None,
            "",
            None,
            "",
            None,
            None,
            None
        ))):
        return "dbg-parity self-test: truncated XAO2 text_defs was not rejected at decode"
    elif al_truthy((
        lambda z16:
            (
                lambda o0:
                    (
                        lambda o16:
                            (
                                lambda b_empty:
                                    (
                                        lambda b_part:
                                            (
                                                lambda b_max:
                                                    (
                                                        lambda b_ok:
                                                            al_or(
                                                                (lambda d1, _e1: al_bool((not (d1 is None))))(*(xal_decode_xao2_safe(b_empty))),
                                                                lambda: al_or(
                                                                    (lambda d2, _e2: al_bool((not (d2 is None))))(*(xal_decode_xao2_safe(b_part))),
                                                                    lambda: al_or(
                                                                        (lambda d3, _e3: al_bool((not (d3 is None))))(*(xal_decode_xao2_safe(b_max))),
                                                                        lambda: (lambda d4, _e4: al_bool((d4 is None)))(*(xal_decode_xao2_safe(b_ok)))
                                                                    )
                                                                )
                                                            )
                                                    )(xal_encode_xao2(map_put(o16, 15, (bytes_u32(0) + bytes_u32(6) + "xclo:f"))))
                                            )(xal_encode_xao2(map_put(o16, 15, (bytes_u32(4294967295) + bytes_u32(6) + "xclo:f"))))
                                    )(xal_encode_xao2(map_put(o16, 15, (bytes_u32(8) + bytes_u32(6) + "xclo:f"))))
                            )(xal_encode_xao2(map_put(o0, 15, (bytes_u32(0) + bytes_u32(6) + "xclo:f"))))
                    )(xal_build_obj(
                            "o_xclo16_",
                            None,
                            None,
                            xal_bytes_of([195]),
                            None,
                            None,
                            "",
                            None,
                            "",
                            None,
                            z16,
                            None,
                            None,
                            None
                        ))
            )(xal_build_obj(
                    "o_xclo_",
                    None,
                    None,
                    xal_bytes_of([195]),
                    None,
                    None,
                    "",
                    None,
                    "",
                    None,
                    "",
                    None,
                    None,
                    None
                ))
    )(xal_bytes_of([0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0]))):
        return "dbg-parity self-test: XAO2 xclo_defs .cdata offset bounds check failed"
    elif (al_truthy(xa_xao_ae_worker_kind_ok_p(
            "raw-f64-v2",
            "x86_64-pc-windows-msvc",
            [sym("f64"), sym("f64")],
            [sym("f64")]
        )) or
        al_truthy(xa_xao_ae_worker_kind_ok_p(
            "raw-mv",
            "x86_64-linux",
            [sym("i64")],
            [sym("i64"), sym("i64"), sym("i64"), sym("i64"), sym("i64")]
        )) or
        al_truthy(xa_xao_ae_worker_kind_ok_p(
            "raw-mv",
            "x86_64-pc-windows-msvc",
            [sym("f64")],
            [sym("f64"), sym("f64"), sym("f64"), sym("f64"), sym("f64"), sym("f64"), sym("f64")]
        )) or
        (not al_truthy(xa_xao_ae_worker_kind_ok_p(
            "raw-mv",
            "aarch64-linux",
            [sym("i64")],
            [sym("i64"), sym("i64"), sym("i64"), sym("i64"), sym("i64"), sym("i64"), sym("i64"), sym("i64")]
        ))) or
        (not al_truthy(xa_xao_ae_worker_kind_ok_p("raw-f64-v2", "x86_64-linux", [sym("f64"), sym("f64")], [sym("f64")])))):
        return "dbg-parity self-test: XIF1 target-aware raw-f64-v2/raw-mv worker-kind check failed"
    else:
        return None

# Verify cgroup v1/v2 CPU + memory auto-worker parsing, 61-bit overflow safety, period-0 guard, and path sanitization.
# !caps: (!fs-ro !try)
def xal_st_cgroup_workers() -> str | None:
    huge = "99999999999999999999999999999999999999999999999999"
    cg1 = "4:cpuset:/cs\n5:cpu,cpuacct:/dock/c1\n6:memory:/dock/m1/\r\n"
    dw = xal_default_workers()
    if ((not al_num_eq(xal_parse_cg_mem_bytes("805306368\n"), 805306368)) or
        (not al_num_eq(xal_parse_cg_mem_bytes("max\n"), -1)) or
        (not al_num_eq(xal_parse_cg_mem_bytes("2305843009213693952\n"), -2)) or
        (not al_num_eq(xal_parse_cg_mem_bytes("2305843009213698048\n"), -2)) or
        (not al_num_eq(xal_parse_cg_mem_bytes("9223372036854771712\n"), -2)) or
        (not al_num_eq(xal_parse_cg_mem_bytes((huge + "\n")), -2)) or
        (not al_num_eq(xal_parse_cg_mem_bytes("0abc"), -1)) or
        (not al_num_eq(xal_parse_cg_mem_bytes("123 456"), -1)) or
        (not al_num_eq(xal_parse_cg_mem_bytes("  \n"), -1))):
        return "cgroup-workers self-test: xal-parse-cg-mem-bytes overflow or malformed-input check failed"
    elif ((not al_num_eq(xal_parse_cg2_cpu_max("max 100000\n"), -1)) or
        (not al_num_eq(xal_parse_cg2_cpu_max("0 100000\n"), 1)) or
        (not al_num_eq(xal_parse_cg2_cpu_max("50000 100000\n"), 1)) or
        (not al_num_eq(xal_parse_cg2_cpu_max("200000 100000\n"), 2)) or
        (not al_num_eq(xal_parse_cg2_cpu_max("250000 100000\n"), 2)) or
        (not al_num_eq(xal_parse_cg2_cpu_max("100000 0\n"), -1)) or
        (not al_num_eq(xal_parse_cg2_cpu_max((huge + " 100000\n")), -1)) or
        (not al_num_eq(xal_parse_cg2_cpu_max(("100000 " + huge + "\n")), -1)) or
        (not al_num_eq(xal_parse_cg2_cpu_max("100000\n"), -1)) or
        (not al_num_eq(xal_parse_cg2_cpu_max("100000 100000 extra\n"), -1)) or
        (not al_num_eq(xal_parse_cg2_cpu_max("  \n"), -1))):
        return "cgroup-workers self-test: xal-parse-cg2-cpu-max edge-case check failed"
    elif ((not al_num_eq(xal_parse_cg1_cpu_quota("-1\n", "100000\n"), -1)) or
        (not al_num_eq(xal_parse_cg1_cpu_quota("0\n", "100000\n"), 1)) or
        (not al_num_eq(xal_parse_cg1_cpu_quota("50000\n", "100000\n"), 1)) or
        (not al_num_eq(xal_parse_cg1_cpu_quota("300000\n", "100000\n"), 3)) or
        (not al_num_eq(xal_parse_cg1_cpu_quota("100000\n", "0\n"), -1)) or
        (not al_num_eq(xal_parse_cg1_cpu_quota((huge + "\n"), "100000\n"), -1)) or
        (not al_num_eq(xal_parse_cg1_cpu_quota("", "100000\n"), -1)) or
        (not al_num_eq(xal_parse_cg1_cpu_quota("100000\n", ""), -1))):
        return "cgroup-workers self-test: xal-parse-cg1-cpu-quota edge-case check failed"
    elif ((not al_equal(xal_cg_sanitize_path("/"), "")) or
        (not al_equal(xal_cg_sanitize_path("/a/b/\r"), "/a/b")) or
        (not (xal_cg_sanitize_path("/a/../b") is None)) or
        (not (xal_cg_sanitize_path("rel/path") is None)) or
        (not al_equal(xal_cg_find_v2_path("0::/user.slice/x\n"), "/user.slice/x")) or
        (not al_equal(xal_cg_find_v1_path(cg1, "cpu"), "/dock/c1")) or
        (not al_equal(xal_cg_find_v1_path(cg1, "memory"), "/dock/m1"))):
        return "cgroup-workers self-test: cgroup path extraction or sanitization failed"
    elif ((not al_num_eq(xal_compute_default_workers(166, 158000000, -1, -1), 12)) or
        (not al_num_eq(xal_compute_default_workers(166, 158000000, 786432, -1), 4)) or
        (not al_num_eq(xal_compute_default_workers(166, 158000000, -1, 1), 1)) or
        (not al_num_eq(xal_compute_default_workers(166, 158000000, -1, 2), 2)) or
        (not al_num_eq(xal_compute_default_workers(0, 158000000, -1, 1), 1)) or
        (not al_num_eq(xal_compute_default_workers(166, -2, -1, -1), 12)) or
        (not al_num_eq(xal_compute_default_workers(2, 158000000, -1, 8), 2)) or
        (dw < 1) or
        (dw > 12)):
        return "cgroup-workers self-test: xal-compute-default-workers or live xal-default-workers failed"
    else:
        return None

# Verify parallel compile jobs always report the lowest-index failing unit even when LPT dispatches larger later units first.
# !caps: (!io !fs !exec !actors !try)
def xal_st_comp_err_order() -> str | None:
    mk_job = (lambda idx, nm, sz: [
        sym("user"),
        "",
        ("/nonexistent/xal_st_" + nm),
        ("o" + str(idx) + "_"),
        [nm, "", "/tmp", idx, "0000000000000000", nm, "x86_64-linux", ""],
        "/tmp/xal_st_unused.xao2",
        sz,
        ""
    ])
    jobs = [
        mk_job(0, "u0.aln", 10),
        mk_job(1, "u1.aln", 50),
        mk_job(2, "u2.aln", 200),
        mk_job(3, "u3.aln", 500)
    ]
    tagged = xal_tag_comp_jobs(jobs, 0, None)
    pick = xal_comp_take_earliest(reverse(tagged), 3, None, None)
    p0 = head(pick)
    err2 = xal_run_compile_jobs(jobs, 2)
    err4 = xal_run_compile_jobs(jobs, 4)
    want = "Source changed during XAO build: u0.aln"
    if ((p0 is None) or
        (not al_num_eq(al_at(p0, 0), 0)) or
        (not al_num_eq(xal_list_len(tail(pick)), 2))):
        return "comp-err-order self-test: xal-comp-take-earliest failed to pick lowest index and prune >= limit"
    elif (not al_equal(err2, want)):
        return ("comp-err-order self-test (--workers 2): expected " + want + ", got " + (err2 if al_truthy(err2) else "nil"))
    elif (not al_equal(err4, want)):
        return ("comp-err-order self-test (--workers 4): expected " + want + ", got " + (err4 if al_truthy(err4) else "nil"))
    else:
        return None

# Verify CLI hardening: --acr/--acr-coop conflict in both orders, --self-test rejecting build-only flags, and absolute TMPDIR fallback.
# !caps: (!io !fs !exec !try)
def xal_st_cli_hardening() -> str | None:
    o1, e1 = xal_parse_cli(["--acr", "--acr-coop"], xal_default_cli_opts())
    o2, e2 = xal_parse_cli(["--acr-coop", "--acr"], xal_default_cli_opts())
    bin = head(sys_argv())
    r_man = sys_exec([bin, "--self-test", "--manifest", "/nonexistent"], "")
    r_o2 = sys_exec([bin, "--self-test", "-O2"], "")
    r_tmp = sys_exec(
        [
            "/bin/sh",
            "-c",
            "TMPDIR=rel_bad_tmpdir; export TMPDIR; PATH=/usr/bin:/bin; td=${TMPDIR:-/tmp}; case \"$td\" in /*) ;; *) td=/tmp;; esac; d=$(mktemp -d -- \"${td%/}/xal_st_tmp.XXXXXX\") && chmod 700 \"$d\" && printf %s \"$d\" && rm -rf -- \"$d\""
        ],
        ""
    )
    if ((not (o1 is None)) or (e1 is None)):
        return "cli-hardening self-test: --acr --acr-coop was not rejected"
    elif ((not (o2 is None)) or (e2 is None)):
        return "cli-hardening self-test: --acr-coop --acr was not rejected"
    elif al_num_eq(head(r_man), 0):
        return "cli-hardening self-test: --self-test --manifest was not rejected"
    elif al_num_eq(head(r_o2), 0):
        return "cli-hardening self-test: --self-test -O2 was not rejected"
    elif ((not al_num_eq(head(r_tmp), 0)) or (string_find(head(tail(r_tmp)), "/tmp/xal_st_tmp.", 0) < 0)):
        return "cli-hardening self-test: relative TMPDIR did not fall back to /tmp"
    else:
        return None

