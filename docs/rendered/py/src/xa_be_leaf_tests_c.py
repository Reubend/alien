# [Alien pure view (python) | 31 fns, 0 structs | 4 effectful]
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
def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count
    return 0 if v is None else (len(v.encode("utf-8", "surrogateescape")) if isinstance(v, str) else len(v))
def al_sub(s, i, j):  # sub: byte-string slice; bytes that are not valid UTF-8 are kept as surrogate escapes
    if not isinstance(s, str): return s[i:j]
    return s.encode("utf-8", "surrogateescape")[i:j].decode("utf-8", "surrogateescape")
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# `-O2` AIR-L of the spilling four-argument `f64` kernel `f64-wide` (bench/leaf_cabi/frames.aln).
def xa_be_leaf_fx_f64wide():
    return xa_be_leaf_fx_mod(
        [
            "  (func f64-wide ((a val) (b val) (c val) (d val)) -> (val)",
            "    (attrs (effects read write alloc move hp trap noreturn) loop-opt)",
            "    (block entry ((a val) (b val) (c val) (d val))",
            "      (= (l_0 i64) (l.val.bits a))",
            "      (= (l_1 i64) (l.and l_0 (i 7)))",
            "      (= (l_2 b1) (l.eq l_1 (i 5)))",
            "      (br l_2 lb_0 lb_3))",
            "    (block lb_0 ()",
            "      (= (l_3 val) (h.refine a (fact (tag 5))))",
            "      (= (l_4 i64) (l.load (type i64) l_3 (i -5)))",
            "      (= (l_5 i64) (l.and l_4 (i 248)))",
            "      (= (l_6 b1) (l.eq l_5 (i 216)))",
            "      (br l_6 lb_2 lb_3))",
            "    (block lb_2 ()",
            "      (= (l_8 i64) (l.val.bits b))",
            "      (= (l_9 i64) (l.and l_8 (i 7)))",
            "      (= (l_10 b1) (l.eq l_9 (i 5)))",
            "      (br l_10 lb_4 lb_3))",
            "    (block lb_4 ()",
            "      (= (l_11 val) (h.refine b (fact (tag 5))))",
            "      (= (l_12 i64) (l.load (type i64) l_11 (i -5)))",
            "      (= (l_13 i64) (l.and l_12 (i 248)))",
            "      (= (l_14 b1) (l.eq l_13 (i 216)))",
            "      (br l_14 lb_6 lb_3))",
            "    (block lb_6 ()",
            "      (= (l_16 i64) (l.val.bits c))",
            "      (= (l_17 i64) (l.and l_16 (i 7)))",
            "      (= (l_18 b1) (l.eq l_17 (i 5)))",
            "      (br l_18 lb_7 lb_3))",
            "    (block lb_7 ()",
            "      (= (l_19 val) (h.refine c (fact (tag 5))))",
            "      (= (l_20 i64) (l.load (type i64) l_19 (i -5)))",
            "      (= (l_21 i64) (l.and l_20 (i 248)))",
            "      (= (l_22 b1) (l.eq l_21 (i 216)))",
            "      (br l_22 lb_9 lb_3))",
            "    (block lb_9 ()",
            "      (= (l_24 i64) (l.val.bits d))",
            "      (= (l_25 i64) (l.and l_24 (i 7)))",
            "      (= (l_26 b1) (l.eq l_25 (i 5)))",
            "      (br l_26 lb_10 lb_3))",
            "    (block lb_10 ()",
            "      (= (l_27 val) (h.refine d (fact (tag 5))))",
            "      (= (l_28 i64) (l.load (type i64) l_27 (i -5)))",
            "      (= (l_29 i64) (l.and l_28 (i 248)))",
            "      (= (l_30 b1) (l.eq l_29 (i 216)))",
            "      (br l_30 body_0 lb_3))",
            "    (block body_0 ()",
            "      (= (l_32 f64) (l.load (type f64) a (i 3)))",
            "      (= (l_33 f64) (l.load (type f64) b (i 3)))",
            "      (= (l_34 f64) (l.fmul l_32 l_33))",
            "      (= (l_35 f64) (l.load (type f64) c (i 3)))",
            "      (= (l_36 f64) (l.load (type f64) d (i 3)))",
            "      (= (l_37 f64) (l.fmul l_35 l_36))",
            "      (= (l_40 f64) (l.fadd l_32 l_35))",
            "      (= (l_43 f64) (l.fadd l_33 l_36))",
            "      (= (l_44 f64) (l.fsub l_34 l_37))",
            "      (= (l_45 f64) (l.fsub l_40 l_43))",
            "      (= (l_46 f64) (l.fmul l_44 l_45))",
            "      (= (l_47 f64) (l.fadd l_34 l_40))",
            "      (= (l_48 f64) (l.fmul l_46 l_47))",
            "      (= (l_49 f64) (l.fmul l_34 l_43))",
            "      (= (l_50 f64) (l.fadd l_48 l_49))",
            "      (= (l_51 f64) (l.fmul l_37 l_40))",
            "      (= (l_52 f64) (l.fmul l_45 l_47))",
            "      (= (l_53 f64) (l.fsub l_44 l_52))",
            "      (= (l_54 f64) (l.fadd l_51 l_53))",
            "      (= (l_55 f64) (l.fadd l_50 l_54))",
            "      (= (l_56 ptr) (l.alloc (i 16) (i 4312)))",
            "      (l.store (type f64) l_56 (i 8) l_55)",
            "      (= (r23 val) (l.tag l_56 (i 5)) (facts (kind f64)))",
            "      (ret r23))",
            "    (block lb_3 ()",
            "      (attrs cold)",
            "      (trap (sym type))))"
        ]
    )

# Unified clone MIR of f64-wide compiled under the explicit clone context: with the Win64 target descriptor its frame
# draws XMM temporaries from `(5 4 3 2 1 0)` (w64-p), without it from the shared `(15 14 0 1 2 3)` (the forced-old
# picker negative of Test #11). cs-p selects the framed callee-saved target.
def xa_be_leaf_stc_w64_mir(w64_p, cs_p):
    u = xa_be_leaf_unify(
        xa_be_leaf_st_fn(xa_be_leaf_fx_f64wide(), "f64-wide"),
        xa_be_leaf_stc_ffff(),
        "f64"
    )
    if (u is None):
        return None
    else:
        return xa_be_x64_leaf_u_compile(
            nth(0, u),
            "f",
            "t",
            (xa_be_x64_leaf_ra_tgt_cs(True) if al_truthy(cs_p) else xa_be_x64_leaf_ra_tgt_win64()),
            (xa_tgt_lookup("x86-64-pc-windows-msvc") if al_truthy(w64_p) else None)
        )

def xa_be_leaf_stc_ffff():
    return [cons("a", "f64"), cons("b", "f64"), cons("c", "f64"), cons("d", "f64")]

# Highest XMM register a MIR names (-1 without XMM operands).
def xa_be_leaf_stc_max_xmm(mir):
    us = xa_be_x64_leaf_xmm_used(mir, None)
    if al_eq(us, sym("unknown")):
        return 99
    else:
        return xa_be_leaf_stc_max(us, -1)

def xa_be_leaf_stc_max(xs, m):
    if (xs is None):
        return m
    else:
        return xa_be_leaf_stc_max(tail(xs), (head(xs) if (head(xs) > m) else m))

# Clone check of a Win64 MIR (cs-p framed target, private spill slots), tier or 0.
def xa_be_leaf_stc_w64_tier(mir, cs_p):
    if (mir is None):
        return -1
    else:
        r = xa_be_x64_leaf_u_clone_checked(mir, "f", "t", None, True, cs_p, None, True, None)
        if (r is None):
            return 0
        else:
            return r[1]

# Test #11 / Neon R1 MEDIUM-1 / Sol R1 B4: the Win64 leaf frame's candidate list is the frame-local `(5 4 3 2 1 0)` at
# selection time (no post-pass rename): every other frame keeps `(15 14 0 1 2 3)`, the Win64 clone never names
# xmm6..xmm15 and is selected, and the forced-old picker names xmm15 / xmm14 and declines.
def xa_be_leaf_stc_xmm_cases():
    f29 = xa_air_list_to_vec(xa_be_leaf_st_rep(None, 29, None))
    fw = xa_be_x64_fr_with_xmm_cands(f29, [5, 4, 3, 2, 1, 0])
    nw = xa_be_leaf_stc_w64_mir(True, True)
    no = xa_be_leaf_stc_w64_mir(None, True)
    return [
        ["w64-frame-default-candidates", xa_be_x64_fr_xmm_cands(f29), [15, 14, 0, 1, 2, 3]],
        ["w64-frame-leaf-candidates", xa_be_x64_fr_xmm_cands(fw), [5, 4, 3, 2, 1, 0]],
        ["w64-frame-nil-candidates-unchanged", al_eq(xa_be_x64_fr_with_xmm_cands(f29, None), f29), True],
        ["w64-picker-first-volatile", xa_be_x64_pick_xmm_temp(fw, None), 5],
        ["w64-picker-forbid-skips", xa_be_x64_pick_xmm_temp(fw, [5, 4]), 3],
        ["default-picker-unchanged", xa_be_x64_pick_xmm_temp(f29, [15]), 14],
        ["w64-direct-temps-no-xmm-above-5", al_bool((xa_be_leaf_stc_max_xmm(nw) <= 5)), True],
        ["w64-direct-temps-clone-tier1", xa_be_leaf_stc_w64_tier(nw, True), 1],
        ["w64-forced-old-picker-names-xmm14-15", al_bool((xa_be_leaf_stc_max_xmm(no) >= 14)), True],
        ["w64-forced-old-picker-clone-rejected", xa_be_leaf_stc_w64_tier(no, True), 0]
    ]

# A two-record payload: a Tier-2 export and a declined one.
def xa_be_leaf_stc_recs():
    return [["fa", 2, 16, 8, 32, 12, 48, 40], ["nb", 0, 96, 20, 0, 0, 0, 0]]

# Payload s with byte i replaced by v.
def xa_be_leaf_stc_poke(s, i, v):
    return bytes_concat([al_sub(s, 0, i), xa_dwc_bytes([v]), al_sub(s, al_wrap((i + 1)), al_len(s))])

def xa_be_leaf_stc_meta_cases():
    p = xa_be_leaf_gm_encode(xa_be_leaf_stc_recs())
    d = xa_be_leaf_gm_decode(p)
    return [
        ["gm-size-exact", al_len(p), al_wrap((al_wrap((16 + 80)) + 6))],
        ["gm-magic", al_sub(p, 0, 8), "ALNLEAF1"],
        ["gm-roundtrip-names", [(nth(0, d))[0], (nth(1, d))[0]], ["fa", "nb"]],
        [
            "gm-roundtrip-extents",
            [(nth(0, d))[3], (nth(0, d))[4], (nth(0, d))[5], (nth(0, d))[6], (nth(0, d))[7], (nth(0, d))[8]],
            [16, 8, 32, 12, 48, 40]
        ],
        ["gm-tier0-zero-fields", [(nth(1, d))[1], (nth(1, d))[5], (nth(1, d))[7]], [0, 0, 0]],
        ["gm-rejects-bad-magic", xa_be_leaf_gm_decode(xa_be_leaf_stc_poke(p, 0, 66)), None],
        ["gm-rejects-version-2", xa_be_leaf_gm_decode(xa_be_leaf_stc_poke(p, 8, 2)), None],
        ["gm-rejects-trailing-byte", xa_be_leaf_gm_decode((p + "x")), None],
        ["gm-rejects-truncated", xa_be_leaf_gm_decode(al_sub(p, 0, al_wrap((al_len(p) - 1)))), None],
        ["gm-rejects-text-sec-2", xa_be_leaf_gm_decode(xa_be_leaf_stc_poke(p, 24, 2)), None],
        ["gm-rejects-reserved", xa_be_leaf_gm_decode(xa_be_leaf_stc_poke(p, 28, 1)), None],
        [
            "gm-rejects-tier0-with-fast",
            xa_be_leaf_gm_decode(xa_be_leaf_gm_encode([["nb", 0, 96, 20, 120, 4, 0, 0]])),
            None
        ],
        [
            "gm-rejects-tier1-zero-slow",
            xa_be_leaf_gm_decode(xa_be_leaf_gm_encode([["fa", 1, 16, 8, 32, 12, 48, 0]])),
            None
        ],
        [
            "gm-rejects-overlap",
            xa_be_leaf_gm_decode(xa_be_leaf_gm_encode([["fa", 1, 16, 8, 32, 12, 48, 40], ["nb", 0, 60, 4, 0, 0, 0, 0]])),
            None
        ],
        [
            "gm-rejects-dup-names",
            xa_be_leaf_gm_decode(xa_be_leaf_gm_encode([["fa", 0, 16, 8, 0, 0, 0, 0], ["fa", 0, 32, 8, 0, 0, 0, 0]])),
            None
        ],
        [
            "gm-rejects-tier3",
            xa_be_leaf_gm_decode(xa_be_leaf_gm_encode([["fa", 3, 16, 8, 32, 12, 48, 40]])),
            None
        ],
        ["gm-empty-payload-ok", xa_be_leaf_gm_decode(xa_be_leaf_gm_encode(None)), None],
        ["gm-nops-10", xa_dwc_bytes(reverse([102, 46, 15, 31, 132, 0, 0, 0, 0, 0])), xa_be_leaf_gm_nops(10)],
        ["gm-nops-12", al_len(xa_be_leaf_gm_nops(12)), 12],
        [
            "gm-x64-fill-nops",
            xa_be_leaf_gm_x64_fill_p((xa_dwc_bytes([195]) + xa_be_leaf_gm_nops(15)), 1, 16),
            True
        ],
        [
            "gm-x64-fill-rejects-int3",
            xa_be_leaf_gm_x64_fill_p(
                (xa_dwc_bytes([195]) + xa_be_leaf_gm_nops(14) + xa_dwc_bytes([204])),
                1,
                16
            ),
            None
        ],
        [
            "gm-x64-end-before-fill",
            xa_be_leaf_gm_end((xa_dwc_bytes([195]) + xa_be_leaf_gm_nops(15)), "x86-64", 0, 16),
            1
        ],
        [
            "gm-a64-end-before-nops",
            xa_be_leaf_gm_end(
                xa_be_leaf_stc_a64_words([3596551104, 3573751839, 3573751839, 3573751839, 3573751839, 3573751839, 3573751839, 3573751839]),
                "aarch64",
                0,
                32
            ),
            4
        ],
        [
            "gm-a64-end-no-fill",
            xa_be_leaf_gm_end(xa_be_leaf_stc_a64_words([3596551104, 3596551104]), "aarch64", 0, 8),
            8
        ],
        ["macho-leaf-header", xa_be_leaf_stc_macho_shape(True), [4, 520, 4, "__leaf", 33554432]],
        ["macho-no-leaf-header", xa_be_leaf_stc_macho_shape(None), [4, 440, 3, "", 0]],
        [
            "macho-leaf-g-layout-ok",
            xa_dwo_m_layout_ok_p(xa_obj_macho_emit(xa_be_leaf_stc_bundle(True))),
            True
        ],
        ["macho-leaf-shift", xa_dwo_m_leaf_d(xa_obj_macho_emit(xa_be_leaf_stc_bundle(True))), 80],
        ["macho-leaf-payload-verbatim", xa_be_leaf_stc_macho_payload(), p],
        ["elf-note-padded", (al_len(xa_obj_leaf_elf_note(p)) & 3), 0],
        ["elf-note-desc-roundtrip", xa_be_leaf_note_desc(xa_obj_leaf_elf_note(p)), p],
        [
            "coff-alienlf-flags",
            nth(4, head(xa_obj_leaf_coff_dsecs(xa_be_leaf_stc_bundle(True), None))),
            1110444096
        ]
    ]

# Little-endian words as a byte string.
def xa_be_leaf_stc_a64_words(ws):
    return xa_dwc_bytes(xa_be_leaf_stc_words_rev(ws, None))

def xa_be_leaf_stc_words_rev(ws, acc):
    if (ws is None):
        return acc
    else:
        return xa_be_leaf_stc_words_rev(tail(ws), xa_be_leaf_md_u(head(ws), 4, acc))

# A one-function AArch64 Apple bundle, with the Section 6.3 payload of `xa-be-leaf-stc-recs` in field 16 when leaf-p.
def xa_be_leaf_stc_bundle(leaf_p):
    b = xa_obj_mk_bundle(
        "aarch64",
        "darwin",
        "macho64",
        True,
        "",
        0,
        0,
        xa_be_leaf_stc_a64_words([3596551104, 3596551104]),
        None,
        0,
        None,
        None,
        None,
        [xa_obj_mk_sym("f", sym("text"), 0, 0, sym("func"))],
        None
    )
    if al_truthy(leaf_p):
        return xa_be_leaf_gm_set(b, xa_be_leaf_gm_encode(xa_be_leaf_stc_recs()), None)
    else:
        return b

# `(ncmds sizeofcmds nsects sect4-name sect4-flags)` of the Mach-O object of the bundle.
def xa_be_leaf_stc_macho_shape(leaf_p):
    o = xa_obj_macho_emit(xa_be_leaf_stc_bundle(leaf_p))
    return [
        xa_dwo_rd(o, 16, 4),
        xa_dwo_rd(o, 20, 4),
        xa_dwo_rd(o, 96, 4),
        (xa_be_leaf_gm_cstr(al_sub(o, 344, 360), 0, 16) if al_truthy(leaf_p) else ""),
        (xa_dwo_rd(o, 408, 4) if al_truthy(leaf_p) else 0)
    ]

# The `__ALIEN,__leaf` bytes of the leaf bundle's Mach-O object (section offset 392, size 384).
def xa_be_leaf_stc_macho_payload():
    o = xa_obj_macho_emit(xa_be_leaf_stc_bundle(True))
    return al_sub(o, xa_dwo_rd(o, 392, 4), al_wrap((xa_dwo_rd(o, 392, 4) + xa_dwo_rd(o, 384, 8))))

# Full validator replay of function fname of the AIR-L module text in file path for C parameters cps and C return
# cret: `(unified replay-exact unpriv-verified one-return attrs-delta tier-tags)`; every flag nil when the unified
# pipeline declines.
# !caps: (!fs-ro)
def xa_be_leaf_st_replay_file(path, fname, cps, cret):
    f = xa_be_leaf_st_fn(read_file(path), fname)
    u = xa_be_leaf_unify(f, cps, cret)
    if (u is None):
        return [None, None, None, None, None, None]
    else:
        return [
            True,
            xa_be_leaf_ub_verify_fn(f, nth(1, u), cps, cret, nth(2, u)),
            xa_be_leaf_ub_verify_air_p(nth(1, u), True),
            al_bool(al_num_eq(xa_list_len(xa_air_fn_rets(nth(1, u))), 1)),
            xa_be_leaf_ub_attrs_delta_p(nth(0, u), nth(1, u)),
            xa_be_leaf_ub_tag_list(xa_air_fn_params(f), nth(3, u))
        ]

# `-O2` AIR-L of the untyped `(def f64-add-raw (a b) (f64+ a b))` (Test #15a, Opus R7-1c): header loads straight on the
# parameters, the payload read of a between the two checks, and one shared cold `rt_b_f64_add` arm feeding the join.
def xa_be_leaf_fx_f64addraw():
    return xa_be_leaf_fx_mod(
        [
            "  (func f64-add-raw ((a val) (b val)) -> (val)",
            "    (attrs (effects read write alloc move hp trap div) loop-opt)",
            "    (block entry ((a val) (b val))",
            "      (= (l_0 i64) (l.val.bits a))",
            "      (= (l_1 i64) (l.and l_0 (i 7)))",
            "      (= (l_2 b1) (l.eq l_1 (i 5)))",
            "      (br l_2 lb_2 lb_0))",
            "    (block lb_2 ()",
            "      (= (l_3 i64) (l.load (type i64) a (i -5)))",
            "      (= (l_4 i64) (l.and l_3 (i 248)))",
            "      (= (l_5 b1) (l.eq l_4 (i 216)))",
            "      (br l_5 lb_3 lb_0))",
            "    (block lb_3 ()",
            "      (= (l_6 f64) (l.load (type f64) a (i 3)))",
            "      (= (l_7 i64) (l.val.bits b))",
            "      (= (l_8 i64) (l.and l_7 (i 7)))",
            "      (= (l_9 b1) (l.eq l_8 (i 5)))",
            "      (br l_9 lb_4 lb_0))",
            "    (block lb_4 ()",
            "      (= (l_10 i64) (l.load (type i64) b (i -5)))",
            "      (= (l_11 i64) (l.and l_10 (i 248)))",
            "      (= (l_12 b1) (l.eq l_11 (i 216)))",
            "      (br l_12 lb_5 lb_0))",
            "    (block lb_5 ()",
            "      (= (l_13 f64) (l.load (type f64) b (i 3)))",
            "      (= (l_14 f64) (l.fadd l_6 l_13))",
            "      (= (l_15 ptr) (l.alloc (i 16) (i 4312)))",
            "      (l.store (type f64) l_15 (i 8) l_14)",
            "      (= (l_16 val) (l.tag l_15 (i 5)))",
            "      (jump lb_1 l_16))",
            "    (block lb_0 ()",
            "      (attrs cold)",
            "      (= (l_17 val) (call.rt (sym rt_b_f64_add) a b))",
            "      (jump lb_1 l_17))",
            "    (block lb_1 ((r0 val))",
            "      (ret r0)))"
        ]
    )

# Unified result of the untyped f64 add for C `((a f64) (b f64)) -> f64`.
def xa_be_leaf_stc_addraw():
    return xa_be_leaf_unify(
        xa_be_leaf_st_fn(xa_be_leaf_fx_f64addraw(), "f64-add-raw"),
        [cons("a", "f64"), cons("b", "f64")],
        "f64"
    )

def xa_be_leaf_stc_replay_cases():
    u = xa_be_leaf_stc_addraw()
    return [
        ["f64-add-raw-untyped-unified", al_bool((not (u is None))), True],
        [
            "f64-add-raw-untyped-raw-carriers",
            (
                None
                if (u is None)
                else xa_be_leaf_ub_tag_list(
                    xa_air_fn_params(xa_be_leaf_st_fn(xa_be_leaf_fx_f64addraw(), "f64-add-raw")),
                    nth(3, u)
                )
            ),
            ["raw-f64", "raw-f64"]
        ],
        [
            "f64-add-raw-untyped-script",
            (None if (u is None) else xa_be_leaf_st_rules(nth(2, u))),
            ["r0", "r11f", "r6", "r6final"]
        ],
        [
            "f64-add-raw-untyped-no-cold-call",
            (True if (u is None) else xa_be_leaf_st_has_op_p(nth(1, u), "call.rt", None)),
            None
        ],
        [
            "f64-add-raw-untyped-box-gone",
            (True if (u is None) else xa_be_leaf_st_has_op_p(nth(1, u), "l.alloc", None)),
            None
        ],
        ["f64-add-raw-untyped-one-ret", (0 if (u is None) else xa_list_len(xa_air_fn_rets(nth(1, u)))), 1]
    ]

# A raw-word AArch64 Apple bundle carrying an empty Section 6.3 payload (zero records), so the gate's Mach-O checks run.
def xa_be_leaf_stc_hb(words, data, locals, globals):
    return xa_be_leaf_gm_set(
        xa_obj_mk_bundle(
            "aarch64",
            "darwin",
            "macho64",
            True,
            "",
            0,
            0,
            xa_be_leaf_stc_a64_words(words),
            xa_dwc_bytes(data),
            0,
            None,
            None,
            locals,
            globals,
            None
        ),
        xa_be_leaf_gm_encode(None),
        None
    )

# An IR-built AArch64 Apple bundle (the compiler's own object collector) carrying an empty Section 6.3 payload.
def xa_be_leaf_stc_ir(code, data, globals):
    return xa_be_leaf_gm_set(
        xa_be_a64_emit_obj_bundle(code, data, 0, globals, None, xa_tgt_lookup("aarch64-apple-darwin"), None),
        xa_be_leaf_gm_encode(None),
        None
    )

# The hand-built bundle of kind: "ws4" (the tests/multi_target/ws4_macho_test.aln subsections shape: roots 0, 16, 20,
# one BRANCH26 at 4 against _fn_helper, N_ALT_ENTRY on L_intra and d_off8), "backspan" (a backward b.eq from 12 to 0
# merges the candidate at 8), "globalonly" (a global _g at 16 merged by a fallthrough span and reached by a bl from
# another atom: the BRANCH26 names _g), "pageoff1" (an 8-byte load at addend 16 and an ldrb at addend 1 against one data
# label), "xid-a" / "xid-b" (one load of data + 8 through the label at 8, or through the label at 0 with addend 8),
# "xpart-a" / "xpart-b" (a local T reached by a bl; the second build adds an unreferenced local behind a ret, a new
# root that moves T to another atom).
def xa_be_leaf_stc_hb_kind(kind):
    nop = 3573751839
    ret = 3596551104
    d8 = [0, 0, 0, 0, 0, 0, 0, 0]
    if al_equal(kind, "ws4"):
        return xa_be_leaf_stc_hb([1409286208, 2483027971, ret, 0, ret, ret], [0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0], [
            xa_obj_mk_sym("L_intra", sym("text"), 8, 0, sym("func")),
            xa_obj_mk_sym("d_off8", sym("data"), 8, 8, sym("obj"))
        ], [
            xa_obj_mk_sym("fn_live", sym("text"), 0, 16, sym("func")),
            xa_obj_mk_sym("fn_helper", sym("text"), 16, 4, sym("func")),
            xa_obj_mk_sym("fn_dead", sym("text"), 20, 4, sym("func"))
        ])
    elif al_equal(kind, "backspan"):
        return xa_be_leaf_stc_hb([nop, ret, nop, 1426063264, ret, ret], d8, [xa_obj_mk_sym("L_mid", sym("text"), 8, 0, sym("func"))], [
            xa_obj_mk_sym("fn_a", sym("text"), 0, 16, sym("func")),
            xa_obj_mk_sym("fn_b", sym("text"), 20, 4, sym("func"))
        ])
    elif al_equal(kind, "globalonly"):
        return xa_be_leaf_stc_hb([2483027972, ret, nop, nop, nop, ret], d8, None, [
            xa_obj_mk_sym("fn_main", sym("text"), 0, 8, sym("func")),
            xa_obj_mk_sym("fn_c", sym("text"), 8, 8, sym("func")),
            xa_obj_mk_sym("g", sym("text"), 16, 8, sym("func"))
        ])
    elif al_equal(kind, "pageoff1"):
        return xa_be_leaf_stc_ir([
            [sym("lbl"), "pf_main"],
            [sym("adrp-ldr-lbl"), 8, "pf_tbl", 64, 16],
            [sym("adrp-ldr-lbl"), 9, "pf_tbl", 8, 1],
            [sym("ret")]
        ], [[sym("lbl"), "pf_tbl"], [sym("u64"), 1], [sym("u64"), 2], [sym("u64"), 3]], ["pf_main"])
    elif (al_equal(kind, "xid-a") or al_equal(kind, "xid-b")):
        return xa_be_leaf_stc_ir([
            [sym("lbl"), "xi_f"],
            (
                [sym("adrp-ldr-lbl"), 8, "xi_b", 64, 0]
                if al_equal(kind, "xid-a")
                else [sym("adrp-ldr-lbl"), 8, "xi_a", 64, 8]
            ),
            [sym("ret")]
        ], [[sym("lbl"), "xi_a"], [sym("u64"), 1], [sym("lbl"), "xi_b"], [sym("u64"), 2]], ["xi_f"])
    elif (al_equal(kind, "xpart-a") or al_equal(kind, "xpart-b")):
        return xa_be_leaf_stc_hb([2483027973, ret, nop, ret, nop, nop, ret], d8, (
            [xa_obj_mk_sym("xp_t", sym("text"), 20, 0, sym("func"))]
            if al_equal(kind, "xpart-a")
            else [
                xa_obj_mk_sym("xp_u", sym("text"), 16, 0, sym("func")),
                xa_obj_mk_sym("xp_t", sym("text"), 20, 0, sym("func"))
            ]
        ), [
            xa_obj_mk_sym("xp_main", sym("text"), 0, 8, sym("func")),
            xa_obj_mk_sym("xp_r", sym("text"), 8, 8, sym("func"))
        ])
    else:
        raise RuntimeError(("xa-be-leaf-stc-hb-kind: unknown kind " + kind))

# Gate self-test entry: write the bundle of kind as the Mach-O object path, its ELF twin `<path>.twin.o` and its bundle
# symbol manifest `<path>.manifest` (the three gate inputs of an Apple build). Returns t.
# !caps: (!fs)
def xa_be_leaf_st_write_bundle(kind, path):
    b = xa_be_leaf_stc_hb_kind(kind)
    write_file(path, xa_obj_macho_emit(b))
    write_file((path + ".twin.o"), xa_obj_elf_emit(b))
    write_file((path + ".manifest"), xa_obj_leaf_manifest(b))
    return True

# The synthetic `fn-pre` of op (`"l.sdiv"` or `"l.srem"`): the `xa-word-u64-unbox-op` diamond on each parameter, then
# `(br (l.ne wb 0) ok z)` with a cold pre-effect `(trap (sym div0))`, the division, and the C `-> u64` box.
def xa_be_leaf_fx_sdivu(op):
    return xa_be_leaf_fx_mod(
        [
            "  (func sdiv-u ((a val) (b val)) -> (val)",
            "    (attrs (effects read write alloc move hp trap div noreturn) loop-opt)",
            "    (block entry ((a val) (b val)) (= (l_0 i64) (l.val.bits a)) (= (l_1 i64) (l.and l_0 (i 7))) (= (mgk1 b1) (l.eq l_1 (i 0)))",
            "      (br mgk1 orok_3 orn_1))",
            "    (block orn_1 () (= (mgk3 b1) (l.eq l_1 (i 6))) (br mgk3 orok_3 ortr_4))",
            "    (block ortr_4 () (attrs cold) (trap (sym type)))",
            "    (block orok_3 () (= (l_4 i64) (l.val.bits b)) (= (l_5 i64) (l.and l_4 (i 7))) (= (mgk6 b1) (l.eq l_5 (i 0))) (br mgk6 orok_8 orn_6))",
            "    (block orn_6 () (= (mgk8 b1) (l.eq l_5 (i 6))) (br mgk8 orok_8 ortr_9))",
            "    (block ortr_9 () (attrs cold) (trap (sym type)))",
            "    (block orok_8 () (= (l_11 b1) (l.eq l_1 (i 0))) (br l_11 lb_0 lb_1))",
            "    (block lb_0 () (= (l_12 i64) (l.sar l_0 (i 3))) (jump lb_2 l_12))",
            "    (block lb_1 () (attrs cold) (= (l_13 i64) (call.rt (sym rt_w1d_val_to_low_u64) a)) (jump lb_2 l_13))",
            "    (block lb_2 ((l_8 i64)) (= (l_15 i64) (l.val.bits b)) (= (l_16 i64) (l.and l_15 (i 7))) (= (l_17 b1) (l.eq l_16 (i 0)))",
            "      (br l_17 lb_3 lb_4))",
            "    (block lb_3 () (= (l_18 i64) (l.sar l_15 (i 3))) (jump lb_5 l_18))",
            "    (block lb_4 () (attrs cold) (= (l_19 i64) (call.rt (sym rt_w1d_val_to_low_u64) b)) (jump lb_5 l_19))",
            "    (block lb_5 ((l_14 i64)) (= (nz1 b1) (l.ne l_14 (i 0))) (br nz1 ok_6 z_7))",
            "    (block z_7 () (attrs cold) (trap (sym div0)))",
            ("    (block ok_6 () (= (q_8 i64) (" + op + " l_8 l_14)) (= (r16 val) (call.rt (sym rt_w1d_u64_to_val) q_8)) (ret r16)))")
        ]
    )

# Test #9 full-replay cases: both ops unify through the whole replay (two R11 transactions, the witnessed division,
# R5 / R6), keep the division with `(attr nz t)` and one `(trap "leaf_bail")`, and select Tier 2 on x86-64 SysV and
# AArch64 (Win64 declines its Tier-2 outcome until the live RtlVirtualUnwind gate).
def xa_be_leaf_stc_t9_cases():
    uu = [cons("a", "u64"), cons("b", "u64")]
    d = xa_be_leaf_fx_sdivu("l.sdiv")
    r = xa_be_leaf_fx_sdivu("l.srem")
    ud = xa_be_leaf_st_unify(d, uu, "u64")
    ur = xa_be_leaf_st_unify(r, uu, "u64")
    return [
        ["t9-sdiv-full-replay", xa_be_leaf_st_sum(ud), [["raw-u64-mod", "raw-u64-mod"], ["i64"], 1]],
        ["t9-srem-full-replay", xa_be_leaf_st_sum(ur), [["raw-u64-mod", "raw-u64-mod"], ["i64"], 1]],
        [
            "t9-sdiv-script",
            (None if (ud is None) else xa_be_leaf_st_rules(nth(2, ud))),
            ["r11u", "r11u", "r5", "r8", "r6", "r6final", "r9"]
        ],
        [
            "t9-sdiv-witnessed-nz",
            (xa_be_leaf_st_has_op_p(nth(1, ud), "l.sdiv", "nz") if al_truthy(ud) else None),
            True
        ],
        [
            "t9-srem-witnessed-nz",
            (xa_be_leaf_st_has_op_p(nth(1, ur), "l.srem", "nz") if al_truthy(ur) else None),
            True
        ],
        ["t9-sdiv-w2-witness-no-sar", (None if (ud is None) else nth(4, ud)), [["q_8", sym("w2")]]],
        [
            "t9-sdiv-box-collapsed",
            (xa_be_leaf_st_has_op_p(nth(1, ud), "call.rt", None) if al_truthy(ud) else None),
            None
        ],
        ["t9-sdiv-x64-sysv-tier2", xa_be_leaf_st_x64_tier(d, uu, "u64", None), 2],
        ["t9-srem-x64-sysv-tier2", xa_be_leaf_st_x64_tier(r, uu, "u64", None), 2],
        ["t9-sdiv-a64-tier2", xa_be_leaf_st_a64_tier(d, uu, "u64"), 2],
        ["t9-srem-a64-tier2", xa_be_leaf_st_a64_tier(r, uu, "u64"), 2]
    ]

# Live Test #9 object for leaf_cabi_c.aln: the x86-64 SysV (isa "x86-64") or AArch64 (isa "aarch64") fast bodies
# `xa_lf_fast_sdivu` / `xa_lf_fast_sremu` of the full-replay fixtures, as selected and checked by the real leaf drivers,
# each followed by a stand-in `xa_lf_slow_*` returning 0xdeadbeef (the bailout target), written as an ELF object at
# path. Returns t, or nil when either export declines.
# !caps: (!fs)
def xa_be_leaf_st_write_t9(isa, path):
    cd = xa_be_leaf_stc_t9_fast(isa, "sdivu", "l.sdiv")
    cr = xa_be_leaf_stc_t9_fast(isa, "sremu", "l.srem")
    if ((cd is None) or (cr is None)):
        return None
    else:
        b = (
            xa_emit_x64_obj_bundle(
                xa_append_fast(cd, cr),
                None,
                0,
                ["xa_lf_fast_sdivu", "xa_lf_fast_sremu"],
                None,
                None
            )
            if al_equal(isa, "x86-64")
            else xa_be_a64_emit_obj_bundle(
                xa_append_fast(cd, cr),
                None,
                0,
                ["xa_lf_fast_sdivu", "xa_lf_fast_sremu"],
                None,
                xa_tgt_lookup("aarch64-linux"),
                None
            )
        )
        write_file(path, xa_obj_elf_emit(b))
        return True

def xa_be_leaf_stc_t9_fast(isa, c_sym, op):
    f = xa_be_leaf_st_fn(xa_be_leaf_fx_sdivu(op), "")
    d = xa_ffi_mk_export(c_sym, "sdiv-u", [cons("a", "u64"), cons("b", "u64")], "u64")
    idx = map_put({}, "f", [f])
    cl = (
        xa_be_x64_leaf_u_try(d, "f", idx, xa_tgt_lookup("x86-64-linux"))
        if al_equal(isa, "x86-64")
        else xa_be_a64_leaf_u_try(d, "f", idx)
    )
    if ((cl is None) or (not al_num_eq(cl[3], 2))):
        return None
    elif al_equal(isa, "x86-64"):
        return xa_append_fast(cl[1], [[0, xa_be_leaf_slow_lbl(c_sym)], [4, 0, 3735928559], [21]])
    else:
        return xa_append_fast(
            cl[1],
            [
                [sym("lbl"), xa_be_leaf_slow_lbl(c_sym)],
                [sym("movz"), 0, 48879, 0],
                [sym("movk"), 0, 57005, 1],
                [sym("ret")]
            ]
        )

# `u64-inc` from the `-O2` dump of its kernel source; sym replaces the R4 cold arm's runtime routine.
def xa_be_leaf_fx_u64inc(sym_2):
    return xa_be_leaf_fx_mod(
        [
            "  (func u64-inc ((p val)) -> (val)",
            "    (attrs (effects read write alloc move hp trap div noreturn) (caps ffi) loop-opt)",
            "    (block entry ((p val))",
            "      (= (l_0 i64) (l.val.bits p))",
            "      (= (l_1 i64) (l.and l_0 (i 7)))",
            "      (= (mgk1 b1) (l.eq l_1 (i 0)))",
            "      (br mgk1 body_0 orn_1))",
            "    (block orn_1 ()",
            "      (= (mgk3 b1) (l.eq l_1 (i 6)))",
            "      (br mgk3 body_0 ortr_4))",
            "    (block ortr_4 ()",
            "      (attrs cold)",
            "      (trap (sym type)))",
            "    (block body_0 ()",
            "      (= (v6 val) (h.const (i 0)) (facts fix))",
            "      (= (sbm7 i64) (l.tc.load (type i64) (sym sandbox)))",
            "      (= (sbc8 b1) (l.eq sbm7 (i 2)))",
            "      (br sbc8 ffcl_5 sbo_7))",
            "    (block sbo_7 ()",
            "      (= (fpf11 b1) (l.eq l_1 (i 0)))",
            "      (br fpf11 ffp_8 ffcl_5))",
            "    (block ffp_8 ()",
            "      (= (fpp12 b1) (l.gt l_0 (i 0)))",
            "      (br fpp12 ffo_9 ffcl_5))",
            "    (block ffo_9 ()",
            "      (= (ffb18 i64) (l.shr l_0 (i 3)))",
            "      (= (ffp19 ptr) (l.i64.to.ptr ffb18) (cap ffi))",
            "      (= (ffv21 i64) (l.load (type i64) ffp19 (i 0)))",
            "      (= (ffh22 i64) (l.shl ffv21 (i 3)))",
            "      (= (ffk23 i64) (l.sar ffh22 (i 3)))",
            "      (= (ffq24 b1) (l.eq ffk23 ffv21))",
            "      (br ffq24 ffok_12 ffcl_5))",
            "    (block ffok_12 ()",
            "      (= (ffx25 val) (l.fix.word ffh22) (attr tag0 t))",
            "      (jump ffjn_6 ffx25))",
            "    (block ffcl_5 ()",
            "      (attrs cold)",
            "      (= (ffc26 val) (call.rt (sym rt_ffi_read_i64) p v6) (cap ffi))",
            "      (jump ffjn_6 ffc26))",
            "    (block ffjn_6 ((ffr_27 val))",
            "      (= (l_5 i64) (l.val.bits ffr_27))",
            "      (= (l_6 i64) (l.and l_5 (i 7)))",
            "      (= (l_7 b1) (l.eq l_6 (i 0)))",
            "      (br l_7 lb_0 lb_1))",
            "    (block lb_0 ()",
            "      (= (l_8 i64) (l.sar l_5 (i 3)))",
            "      (jump lb_2 l_8))",
            "    (block lb_1 ()",
            "      (attrs cold)",
            ("      (= (l_9 i64) (call.rt (sym " + sym_2 + ") ffr_27))"),
            "      (jump lb_2 l_9))",
            "    (block lb_2 ((l_4 i64))",
            "      (= (l_10 i64) (l.add l_4 (i 1)))",
            "      (= (r29 val) (call.rt (sym rt_w1d_u64_to_val) l_10))",
            "      (ret r29)))"
        ]
    )

def xa_be_leaf_stc_t15b_cases():
    cp = [cons("p", "c-ptr")]
    src = xa_be_leaf_fx_u64inc("rt_w1d_val_to_low_u64")
    u = xa_be_leaf_st_unify(src, cp, "u64")
    return [
        ["t15b-u64inc-full-replay", xa_be_leaf_st_sum(u), [["tagged-56-ptr"], ["i64"], 1]],
        [
            "t15b-u64inc-r3-consumes-r4",
            (None if (u is None) else xa_be_leaf_st_rules(nth(2, u))),
            ["r0", "r2", "r1", "r1", "r5", "r10", "r10", "r10", "r8", "r3", "r10", "r6", "r6final"]
        ],
        [
            "t15b-u64inc-no-val-reads",
            (
                (
                    al_bool((not al_truthy(xa_be_leaf_st_has_op_p(nth(1, u), "call.rt", None)))) and
                    al_bool((not al_truthy(xa_be_leaf_st_has_op_p(nth(1, u), "l.val.bits", None))))
                )
                if al_truthy(u)
                else None
            ),
            None
        ],
        ["t15b-u64inc-x64-tier2", xa_be_leaf_st_x64_tier(src, cp, "u64", None), 2],
        ["t15b-u64inc-a64-tier2", xa_be_leaf_st_a64_tier(src, cp, "u64"), 2],
        [
            "t15b-u64inc-other-cold-routine-declines",
            xa_be_leaf_st_unify(xa_be_leaf_fx_u64inc("rt_w1d_val_to_u64"), cp, "u64"),
            None
        ],
        [
            "t15b-u64inc-u64-box-under-c-i64-return-declines",
            xa_be_leaf_st_sum(xa_be_leaf_st_unify(src, cp, "i64")),
            sym("decline")
        ]
    ]

# Harness-only object CLI of the Test #12 two-export Apple negative control (Sol R9-1, Sol R2-M4): exactly the hosted object
# CLI (`--call xa-be-leaf-st-obj-cli-short-catch -- <object CLI flags>`, twin and manifest modes included) with the
# AArch64 `--lib` general trampoline's catch-depth check left as the short `(bcond "cs" "rt_err_catch_depth")`, so the
# Mach-O object, its ELF twin, its manifest and its metadata are all re-emitted from that branch. No CLI flag sets it.
# !caps: (!io !fs !exec !try !jit)
def xa_be_leaf_st_obj_cli_short_catch():
    return xa_compile_air_obj_cli_opts(map_put(xa_obj_cli_parse(xa_obj_cli_after_dd(sys_argv()), xa_obj_cli_hosted_defaults()), "leaf-test-short-catch", True))

# Part C self-test entry: "OK <n>" or raises.
def xa_be_leaf_partc_selftest():
    return ("OK " + str(xa_be_leaf_st_loop(
        "xa-be-leaf-partc-selftest",
        xa_append_fast(
            xa_be_leaf_stc_xmm_cases(),
            xa_append_fast(
                xa_be_leaf_stc_meta_cases(),
                xa_append_fast(
                    xa_be_leaf_stc_replay_cases(),
                    xa_append_fast(xa_be_leaf_stc_t9_cases(), xa_be_leaf_stc_t15b_cases())
                )
            )
        ),
        0
    )))

