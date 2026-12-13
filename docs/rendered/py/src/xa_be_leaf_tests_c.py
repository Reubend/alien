# [Alien pure view (python) | 56 fns, 0 structs | 6 effectful]
from __future__ import annotations
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))
class AlienError(RuntimeError): pass
def raise_err(message): raise AlienError(message)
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

# Build fn-map from parsed AIR module text src and run `xa-be-leaf-unify-mod` on function rname.
def xa_be_leaf_stc_mod_unify(src, rname, cps, cret):
    pr = xa_air_parse_str(src)
    if al_truthy(xa_air_err_p(pr)):
        raise RuntimeError(("xa-be-leaf-stc-mod-unify: parse failed: " + str(tail(pr))))
    else:
        fm = xa_be_leaf_stc_fm(xa_air_mod_funcs(tail(pr)), {})
        return xa_be_leaf_unify_mod(fm.get(rname), fm, cps, cret)

def xa_be_leaf_stc_fm(fs, m):
    if (fs is None):
        return m
    else:
        return xa_be_leaf_stc_fm(tail(fs), map_put(m, str(xa_air_fn_name(head(fs))), head(fs)))

# Run `xa-be-leaf-splice-helpers` on function rname of AIR module text src.
def xa_be_leaf_stc_mod_splice(src, rname):
    pr = xa_air_parse_str(src)
    if al_truthy(xa_air_err_p(pr)):
        raise RuntimeError(("xa-be-leaf-stc-mod-splice: parse failed: " + str(tail(pr))))
    else:
        fm = xa_be_leaf_stc_fm(xa_air_mod_funcs(tail(pr)), {})
        return xa_be_leaf_splice_helpers(fm.get(rname), fm)

# Fixture for R2z: `(l.zext i64 (cmp (l.tc.load i64 sandbox) k))`.
def xa_be_leaf_fx_r2z(cmp, k):
    return ("(air-module m (func f ((x val)) -> (val) (attrs (effects read))" + " (block entry ((x val)) (= (sb i64) (l.tc.load (type i64) (sym sandbox)))" + " (= (c b1) (" + cmp + " sb (i " + str(k) + "))) (= (z i64) (l.zext (type i64) c))" + " (= (w i64) (l.val.bits x)) (= (sh i64) (l.shl z (i 3))) (= (s i64) (l.add w sh))" + " (= (r val) (l.fix.word s)) (ret r))))")

# Fixture for R5u + Granlund-Montgomery constant-divisor `u64-rem` (m = 5165088340638674453 for d = 100).
def xa_be_leaf_fx_gm(m):
    return ("(air-module m (func f ((x val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn))" + " (block entry ((x val)) (= (w i64) (l.val.bits x)) (= (tg i64) (l.and w (i 7))) (= (c b1) (l.eq tg (i 0))) (br c lb0 lb1))" + " (block lb0 () (= (u0 i64) (l.sar w (i 3))) (jump lb2 u0))" + " (block lb1 () (attrs cold) (= (u1 i64) (call.rt (sym rt_w1d_val_to_low_u64) x)) (jump lb2 u1))" + " (block lb2 ((u i64)) (= (t1 i64) (l.umulh u (i " + str(m) + "))) (= (t2 i64) (l.sub u t1))" + " (= (t3 i64) (l.shr t2 (i 1))) (= (t4 i64) (l.add t1 t3)) (= (q i64) (l.shr t4 (i 6)))" + " (= (qd i64) (l.mul q (i 100))) (= (rm i64) (l.sub u qd))" + " (= (rv val) (call.rt (sym rt_w1d_u64_to_val) rm)) (ret rv))))")

# Fixture for R5u with variable-count `l.shl (i 1) k` bounded by `k <= lim`.
def xa_be_leaf_fx_vsh(lim):
    return ("(air-module m (func f ((k val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn))" + " (block entry ((k val)) (= (w i64) (l.val.bits k)) (= (u i64) (l.sar w (i 3)))" + " (= (ok b1) (l.ule u (i " + str(lim) + "))) (br ok go bad))" + " (block bad () (= (z val) (h.const (i 0))) (ret z))" + " (block go () (= (s i64) (l.shl (i 1) u)) (= (rv val) (call.rt (sym rt_w1d_u64_to_val) s)) (ret rv))))")

# Fixture for R7b (`-> bool` join of `l.select` of `h.const t`/`nil`) and `R11bj` (two `bool` params compared via `eq`).
def xa_be_leaf_fx_r7b_join():
    return ("(air-module m (func f ((a val) (b val)) -> (val)" + " (block entry ((a val) (b val)) (= (wa i64) (l.val.bits a)) (= (wb i64) (l.val.bits b))" + " (= (c b1) (l.eq wa wb)) (= (ct val) (h.const t)) (= (cn val) (h.const nil))" + " (= (sel val) (l.select c ct cn)) (jump j sel)) (block j ((r val)) (ret r))))")

def xa_be_leaf_fx_r7b_eq():
    return ("(air-module m (func f ((a val) (b val)) -> (val)" + " (block entry ((a val) (b val)) (= (wa i64) (l.val.bits a)) (= (wb i64) (l.val.bits b))" + " (= (c1 b1) (l.eq wa (i 0))) (= (c2 b1) (l.eq wb (i 0))) (= (ct val) (h.const t)) (= (cn val) (h.const nil))" + " (= (s1 val) (l.select c1 cn ct)) (= (s2 val) (l.select c2 cn ct)) (jump j s1 s2))" + " (block j ((b1 val) (b2 val)) (= (w1 i64) (l.val.bits b1)) (= (w2 i64) (l.val.bits b2))" + " (= (eqb b1) (l.eq w1 w2)) (= (k1 val) (h.const (i 1))) (= (k0 val) (h.const (i 0)))" + " (= (rv val) (l.select eqb k1 k0)) (ret rv))))")

def xa_be_leaf_fx_r11bj():
    return ("(air-module m (func f ((a val) (b val)) -> (val)" + " (block entry ((a val) (b val)) (= (wa i64) (l.val.bits a)) (= (wb i64) (l.val.bits b))" + " (= (c b1) (l.eq wa wb)) (= (k1 val) (h.const (i 1))) (= (k0 val) (h.const (i 0)))" + " (= (rv val) (l.select c k1 k0)) (ret rv))))")

# Fixture for R3w (`rt_ffi_write_i64` of `box-rt` on masked or unmasked u64 word, with/without base guard & disp).
def xa_be_leaf_fx_r3w(box_rt, mask, guard_p, disp):
    return ("(air-module m (func f ((p val) (x val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn) (caps ffi))" + " (block entry ((p val) (x val)) (= (wp i64) (l.val.bits p))" + (" (= (gp b1) (l.gt wp (i 0))) (br gp go bad))" if al_truthy(guard_p) else " (jump go))") + " (block bad () (= (neg val) (h.const (i -1))) (ret neg))" + " (block go () (= (wx i64) (l.val.bits x)) (= (tx i64) (l.and wx (i 7))) (= (cx b1) (l.eq tx (i 0))) (br cx lb0 lb1))" + " (block lb0 () (= (u0 i64) (l.sar wx (i 3))) (jump lb2 u0))" + " (block lb1 () (attrs cold) (= (u1 i64) (call.rt (sym rt_w1d_val_to_low_u64) x)) (jump lb2 u1))" + " (block lb2 ((u i64))" + (
        (" (= (um i64) (l.and u (i " + str(mask) + "))) (= (bx val) (call.rt (sym " + box_rt + ") um))")
        if al_truthy(mask)
        else (" (= (um i64) (l.xor u (i 1))) (= (bx val) (call.rt (sym " + box_rt + ") um))")
    ) + " (= (fvw i64) (l.val.bits bx)) (= (fvt i64) (l.and fvw (i 7))) (= (fvf b1) (l.eq fvt (i 0))) (br fvf ffv ffcl))" + " (block ffv () (= (ffb i64) (l.shr wp (i 3))) (= (ffp ptr) (l.i64.to.ptr ffb) (cap ffi))" + " (= (ffi i64) (l.sar fvw (i 3))) (l.store (type i64) ffp (i " + str(disp) + ") ffi) (= (vn val) (h.const nil)) (jump ffjn vn))" + " (block ffcl () (attrs cold) (= (vo val) (h.const (i 0))) (= (fc val) (call.rt (sym rt_ffi_write_i64) p vo bx) (cap ffi)) (jump ffjn fc))" + " (block ffjn ((fr val)) (= (ok val) (h.const (i 0))) (ret ok))))")

# Fixture for R3w on `rt_ffi_write_u64_be` (unconstrained u64 box).
def xa_be_leaf_fx_r3w_u64be():
    return ("(air-module m (func f ((p val) (x val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn) (caps ffi))" + " (block entry ((p val) (x val)) (= (wp i64) (l.val.bits p)) (= (gp b1) (l.gt wp (i 0))) (br gp go bad))" + " (block bad () (= (neg val) (h.const (i -1))) (ret neg))" + " (block go () (= (wx i64) (l.val.bits x)) (= (tx i64) (l.and wx (i 7))) (= (cx b1) (l.eq tx (i 0))) (br cx lb0 lb1))" + " (block lb0 () (= (u0 i64) (l.sar wx (i 3))) (jump lb2 u0))" + " (block lb1 () (attrs cold) (= (u1 i64) (call.rt (sym rt_w1d_val_to_low_u64) x)) (jump lb2 u1))" + " (block lb2 ((u i64)) (= (um i64) (l.xor u (i 1))) (= (bx val) (call.rt (sym rt_w1d_u64_to_val) um))" + " (= (fvw i64) (l.val.bits bx)) (= (fvt i64) (l.and fvw (i 7))) (= (fvf b1) (l.eq fvt (i 0))) (br fvf ffv ffcl))" + " (block ffv () (= (ffq b1) (l.ge fvw (i 0))) (br ffq ffok ffcl))" + " (block ffok () (= (ffb i64) (l.shr wp (i 3))) (= (ffp ptr) (l.i64.to.ptr ffb) (cap ffi))" + " (= (ffi i64) (l.shr fvw (i 3))) (= (bs i64) (l.bswap ffi)) (l.store (type i64) ffp (i 0) bs)" + " (= (vn val) (h.const nil)) (jump ffjn vn))" + " (block ffcl () (attrs cold) (= (vo val) (h.const (i 0))) (= (fc val) (call.rt (sym rt_ffi_write_u64_be) p vo bx) (cap ffi)) (jump ffjn fc))" + " (block ffjn ((fr val)) (= (ok val) (h.const (i 0))) (ret ok))))")

# B0 / interval / rewrite positive and negative cases.
def xa_be_leaf_stc_w4a2_b0_cases():
    cp1 = [cons("x", "i64")]
    cu1 = [cons("x", "u64")]
    cp2 = [cons("a", "i64"), cons("b", "i64")]
    cpu = [cons("p", "c-ptr"), cons("x", "u64")]
    u_r2z_ne = xa_be_leaf_st_unify(xa_be_leaf_fx_r2z("l.ne", 2), cp1, "i64")
    u_r2z_eq = xa_be_leaf_st_unify(xa_be_leaf_fx_r2z("l.eq", 2), cp1, "i64")
    u_gm = xa_be_leaf_st_unify(xa_be_leaf_fx_gm(5165088340638674453), cu1, "i64")
    u_vsh = xa_be_leaf_st_unify(xa_be_leaf_fx_vsh(32), [cons("k", "i32")], "i64")
    u_r7j = xa_be_leaf_st_unify(xa_be_leaf_fx_r7b_join(), cp2, "bool")
    u_r7e = xa_be_leaf_st_unify(xa_be_leaf_fx_r7b_eq(), cp2, "i64")
    u_11bj = xa_be_leaf_st_unify(xa_be_leaf_fx_r11bj(), [cons("a", "bool"), cons("b", "bool")], "i64")
    u_r3w62 = xa_be_leaf_st_unify(
        xa_be_leaf_fx_r3w("rt_w1d_u64_to_val", 4611686018427387903, True, 0),
        cpu,
        "i64"
    )
    u_r3wi64 = xa_be_leaf_st_unify(xa_be_leaf_fx_r3w("rt_w1d_i64_to_val", None, True, 0), cpu, "i64")
    u_r3wbe = xa_be_leaf_st_unify(xa_be_leaf_fx_r3w_u64be(), cpu, "i64")
    uiv2_an = xa_be_leaf_st_an(
        ("(air-module m (func f ((n val)) -> (val)" + " (block entry ((n val)) (jump hd (i 0)))" + " (block hd ((i i64)) (= (c b1) (l.ge i (i 100))) (br c done body))" + " (block body () (= (s i64) (l.shl i (i 3))) (= (a i64) (l.add s (i 8))) (= (i2 i64) (l.sar a (i 3))) (jump hd i2))" + " (block done () (ret n))))"),
        [cons("n", "tagged-61-signed")]
    )
    lsub_an = xa_be_leaf_st_an(
        ("(air-module m (func f ((n val)) -> (val)" + " (block entry ((n val)) (= (z val) (h.const (i 50))) (jump hd z))" + " (block hd ((x val)) (= (w i64) (l.val.bits x)) (= (c b1) (l.le w (i 0))) (br c done body))" + " (block body () (= (w2 i64) (l.sub w (i 8))) (= (x2 val) (l.fix.word w2)) (jump hd x2))" + " (block done () (ret x))))"),
        [cons("n", "tagged-61-signed")]
    )
    sym_an = xa_be_leaf_st_an(
        ("(air-module m (func f ((n val)) -> (val)" + " (block entry ((n val)) (jump hd (i 0)))" + " (block hd ((i i64)) (= (c b1) (l.le (i 100) i)) (br c done body))" + " (block body () (= (i2 i64) (l.add i (i 1))) (jump hd i2))" + " (block done () (ret n))))"),
        [cons("n", "tagged-61-signed")]
    )
    return [
        [
            "w4a2-r2z-ne-tier1",
            (
                pairp(u_r2z_ne) and
                al_bool((not al_truthy(xa_be_leaf_st_has_op_p(nth(1, u_r2z_ne), "l.tc.load", None))))
            ),
            True
        ],
        [
            "w4a2-r2z-eq-tier1",
            (
                pairp(u_r2z_eq) and
                al_bool((not al_truthy(xa_be_leaf_st_has_op_p(nth(1, u_r2z_eq), "l.tc.load", None))))
            ),
            True
        ],
        ["w4a2-r2z-eq-3-declines", xa_be_leaf_st_unify(xa_be_leaf_fx_r2z("l.eq", 3), cp1, "i64"), None],
        ["w4a2-r5u-gm-rem-100-tier1", xa_be_leaf_st_sum(u_gm), [["raw-u64-mod"], ["i64"], 0]],
        [
            "w4a2-r5u-gm-bad-magic-declines",
            xa_be_leaf_st_unify(xa_be_leaf_fx_gm(5165088340638674452), cu1, "i64"),
            None
        ],
        ["w4a2-r5u-vsh-32-tier1", xa_be_leaf_st_sum(u_vsh), [["raw-i32"], ["i64"], 0]],
        [
            "w4a2-r5u-vsh-64-declines",
            xa_be_leaf_st_unify(xa_be_leaf_fx_vsh(64), [cons("k", "i32")], "i64"),
            None
        ],
        [
            "w4a2-r7b-bool-join-ret-tier1",
            (
                pairp(u_r7j) and
                al_bool((not al_truthy(xa_be_leaf_st_has_op_p(nth(1, u_r7j), "h.const", None))))
            ),
            True
        ],
        [
            "w4a2-r7b-bool-eq-tier1",
            xa_be_leaf_st_sum(u_r7e),
            [["tagged-61-signed", "tagged-61-signed"], ["i64"], 0]
        ],
        [
            "w4a2-r11bj-two-bool-params-tier1",
            xa_be_leaf_st_sum(u_11bj),
            [["raw-bool", "raw-bool"], ["i64"], 0]
        ],
        [
            "w4a2-r3w-write-i64-62bit-tier1",
            xa_be_leaf_st_sum(u_r3w62),
            [["tagged-56-ptr", "raw-u64-mod"], ["i64"], 0]
        ],
        [
            "w4a2-r3w-write-i64-unbounded-u64-declines",
            xa_be_leaf_st_unify(xa_be_leaf_fx_r3w("rt_w1d_u64_to_val", None, True, 0), cpu, "i64"),
            None
        ],
        [
            "w4a2-r3w-write-i64-signed-box-tier1",
            xa_be_leaf_st_sum(u_r3wi64),
            [["tagged-56-ptr", "raw-u64-mod"], ["i64"], 0]
        ],
        [
            "w4a2-r3w-write-u64be-tier1",
            xa_be_leaf_st_sum(u_r3wbe),
            [["tagged-56-ptr", "raw-u64-mod"], ["i64"], 0]
        ],
        [
            "w4a2-r3w-missing-base-guard-declines",
            xa_be_leaf_st_unify(
                xa_be_leaf_fx_r3w("rt_w1d_u64_to_val", 4611686018427387903, None, 0),
                cpu,
                "i64"
            ),
            None
        ],
        [
            "w4a2-r3w-wrong-disp-declines",
            xa_be_leaf_st_unify(
                xa_be_leaf_fx_r3w("rt_w1d_u64_to_val", 4611686018427387903, True, 8),
                cpu,
                "i64"
            ),
            None
        ],
        ["w4a2-iv-uiv2-step-bounds", xa_be_leaf_st_av(uiv2_an, "body", "i"), [0, 99, None]],
        ["w4a2-iv-lsub-countdown-bounds", xa_be_leaf_st_av(lsub_an, "body", "x"), [8, 400, True]],
        ["w4a2-iv-symmetric-bound", xa_be_leaf_st_av(sym_an, "body", "i"), [0, 99, None]]
    ]

# Build an 8-level doubling diamond DAG (`w -> a0 (2x) -> a1 (2x) -> ... -> a7 (2x)` = 256 transitive copies) to
# verify O(V+E) upfront size-DP rejection with zero exponential cloning.
def xa_be_leaf_fx_diamond_dag(k, acc):
    if (k > 7):
        return ("(air-module m (func leaf ((x val)) -> (val) (block e ((x val)) (ret x)))" + acc + " (func w ((x val)) -> (val) (block e ((x val)) (= (r val) (call (sym a7) x)) (ret r))))")
    else:
        nm = ("a" + str(k))
        nxt = ("leaf" if al_num_eq(k, 0) else ("a" + str(al_wrap((k - 1)))))
        return xa_be_leaf_fx_diamond_dag(al_wrap((k + 1)), (acc + " (func " + nm + " ((x val)) -> (val) (block e ((x val))" + " (= (r1 val) (call (sym " + nxt + ") x)) (= (r2 val) (call (sym " + nxt + ") r1)) (ret r2)))"))

# Wave 4A-2 helper-splicer positive and negative cases (Section 3.7 + Test #10).
def xa_be_leaf_stc_w4a2_sp_cases():
    cp1 = [cons("x", "i64")]
    s_ct = ("(air-module m" + " (func b ((x val)) -> (val) (block e ((x val)) (= (w i64) (l.val.bits x)) (= (w2 i64) (l.add w (i 8))) (= (r val) (l.fix.word w2)) (ret r)))" + " (func a ((x val)) -> (val) (block e ((x val)) (tailcall (sym b) x)))" + " (func w ((x val)) -> (val) (block e ((x val)) (= (y val) (call (sym a) x))" + "  (= (wy i64) (l.val.bits y)) (= (wy2 i64) (l.add wy (i 16))) (= (r val) (l.fix.word wy2)) (ret r))))")
    s_2c = ("(air-module m" + " (func h ((x val)) -> (val) (block e ((x val)) (jump join x)) (block join ((v val)) (ret v)))" + " (func w ((x val)) -> (val) (block e ((x val)) (= (a val) (call (sym h) x)) (= (b val) (call (sym h) a)) (ret b))))")
    s_cu = ("(air-module m" + " (func hf ((x f64)) -> (f64) (block e ((x f64)) (= (y f64) (l.fadd x x)) (ret y)))" + " (func w ((x val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn))" + "  (block e ((x val)) (= (p f64) (l.load (type f64) x (i 3)))" + "  (= (r f64) (call.u (sym hf) p)) (= (b val) (call.rt (sym rt_f64_box) r)) (ret b))))")
    s_lp = ("(air-module m" + " (func lp ((i val) (n val)) -> (val) (attrs (effects div))" + "  (block entry ((i val) (n val)) (= (wi i64) (l.val.bits i)) (= (wn i64) (l.val.bits n))" + "   (= (c b1) (l.ge wi wn)) (br c done step))" + "  (block step () (= (wi2 i64) (l.add wi (i 8))) (= (i2 val) (l.fix.word wi2)) (jump entry i2 n))" + "  (block done () (ret i)))" + " (func w ((n val)) -> (val) (attrs (effects div))" + "  (block entry ((n val)) (= (wn i64) (l.val.bits n)) (= (ok b1) (l.ule wn (i 800))) (br ok go bad))" + "  (block bad () (= (z val) (h.const (i 0))) (ret z))" + "  (block go () (= (z0 val) (h.const (i 0))) (tailcall (sym lp) z0 n))))")
    s_zr = ("(air-module m" + " (func tr ((x val)) -> (val) (attrs (effects trap noreturn)) (block e ((x val)) (trap (sym type))))" + " (func w ((x val)) -> (val) (attrs (effects trap noreturn))" + "  (block e ((x val)) (= (w i64) (l.val.bits x)) (= (c b1) (l.eq w (i 0))) (br c ok bad))" + "  (block ok () (ret x))" + "  (block bad () (attrs cold) (= (y val) (call (sym tr) x)) (ret y))))")
    s_rec = "(air-module m (func r ((x val)) -> (val) (block e ((x val)) (tailcall (sym r) x))) (func w ((x val)) -> (val) (block e ((x val)) (tailcall (sym r) x))))"
    s_mut = "(air-module m (func a ((x val)) -> (val) (block e ((x val)) (tailcall (sym b) x))) (func b ((x val)) -> (val) (block e ((x val)) (tailcall (sym a) x))) (func w ((x val)) -> (val) (block e ((x val)) (tailcall (sym a) x))))"
    s_unk = "(air-module m (func w ((x val)) -> (val) (block e ((x val)) (tailcall (sym missing) x))))"
    s_mv = "(air-module m (func h ((x val)) -> (val val) (block e ((x val)) (ret x x))) (func w ((x val)) -> (val) (block e ((x val)) (tailcall (sym h) x))))"
    s_rg = "(air-module m (func h ((x val)) -> (val) (block e ((x val)) (ret x))) (func w ((x val)) -> (val) (block e ((x val)) (tailcall (sym h) x (attr ret-guard \"i64\")))))"
    s_cap = "(air-module m (func h ((x val)) -> (val) (attrs (caps ffi)) (block e ((x val)) (ret x))) (func w ((x val)) -> (val) (block e ((x val)) (tailcall (sym h) x))))"
    s_eff = "(air-module m (func h ((x val)) -> (val) (attrs (effects write)) (block e ((x val)) (ret x))) (func w ((x val)) -> (val) (block e ((x val)) (tailcall (sym h) x))))"
    s_prv = "(air-module m (func h ((x val)) -> (val) (attrs no-tc) (block e ((x val)) (ret x))) (func w ((x val)) -> (val) (block e ((x val)) (tailcall (sym h) x))))"
    s_ty = "(air-module m (func h ((x i64)) -> (val) (block e ((x i64)) (= (z val) (h.const (i 0))) (ret z))) (func w ((x val)) -> (val) (block e ((x val)) (tailcall (sym h) x))))"
    s_alc = "(air-module m (func h ((x val)) -> (val) (attrs (effects alloc)) (block e ((x val)) (= (p ptr) (l.alloc (i 24) (i 6152))) (= (v val) (l.tag p (i 1))) (ret v))) (func w ((x val)) -> (val) (attrs (effects alloc)) (block e ((x val)) (tailcall (sym h) x))))"
    s_tc = "(air-module m (func h ((x val)) -> (val) (attrs (effects read)) (block e ((x val)) (= (hp i64) (l.tc.load (type i64) (sym hp))) (= (v val) (l.fix.word hp)) (ret v))) (func w ((x val)) -> (val) (attrs (effects read)) (block e ((x val)) (tailcall (sym h) x))))"
    u_ct = xa_be_leaf_stc_mod_unify(s_ct, "w", cp1, "i64")
    u_2c = xa_be_leaf_stc_mod_unify(s_2c, "w", cp1, "i64")
    u_cu = xa_be_leaf_stc_mod_unify(s_cu, "w", [cons("x", "f64")], "f64")
    u_lp = xa_be_leaf_stc_mod_unify(s_lp, "w", [cons("n", "i32")], "i64")
    u_zr = xa_be_leaf_stc_mod_unify(s_zr, "w", cp1, "i64")
    sp_ct = xa_be_leaf_stc_mod_splice(s_ct, "w")
    sp_lp = xa_be_leaf_stc_mod_splice(s_lp, "w")
    lp_orig = xa_be_leaf_st_fn(s_lp, "lp")
    w_lp = xa_be_leaf_st_fn(s_lp, "w")
    w_ct = xa_be_leaf_st_fn(s_ct, "w")
    return [
        ["w4a2-sp-call-to-tailcall-tier1", xa_be_leaf_st_sum(u_ct), [["tagged-61-signed"], ["i64"], 0]],
        [
            "w4a2-sp-call-to-tailcall-post-code-kept",
            (xa_be_leaf_st_has_op_p(nth(1, u_ct), "l.add", None) if pairp(u_ct) else None),
            True
        ],
        [
            "w4a2-sp-two-calls-and-join-name-tier1",
            xa_be_leaf_st_sum(u_2c),
            [["tagged-61-signed"], ["i64"], 0]
        ],
        ["w4a2-sp-call-u-f64-tier1", xa_be_leaf_st_sum(u_cu), [["raw-f64"], ["f64"], 0]],
        ["w4a2-sp-self-loop-entry-tier1", xa_be_leaf_st_sum(u_lp), [["raw-i32"], ["i64"], 0]],
        ["w4a2-sp-zero-ret-pruned-tier2", xa_be_leaf_st_sum(u_zr), [["tagged-61-signed"], ["i64"], 1]],
        ["w4a2-sp-direct-rec-declines", xa_be_leaf_stc_mod_splice(s_rec, "w"), None],
        ["w4a2-sp-mutual-rec-declines", xa_be_leaf_stc_mod_splice(s_mut, "w"), None],
        ["w4a2-sp-unknown-callee-declines", xa_be_leaf_stc_mod_splice(s_unk, "w"), None],
        ["w4a2-sp-multi-value-declines", xa_be_leaf_stc_mod_splice(s_mv, "w"), None],
        ["w4a2-sp-ret-guard-declines", xa_be_leaf_stc_mod_splice(s_rg, "w"), None],
        ["w4a2-sp-cap-widening-declines", xa_be_leaf_stc_mod_splice(s_cap, "w"), None],
        ["w4a2-sp-eff-widening-declines", xa_be_leaf_stc_mod_splice(s_eff, "w"), None],
        ["w4a2-sp-priv-callee-declines", xa_be_leaf_stc_mod_splice(s_prv, "w"), None],
        ["w4a2-sp-type-mismatch-declines", xa_be_leaf_stc_mod_splice(s_ty, "w"), None],
        ["w4a2-sp-alloc-helper-declines", xa_be_leaf_stc_mod_unify(s_alc, "w", cp1, "i64"), None],
        ["w4a2-sp-tc-helper-declines", xa_be_leaf_stc_mod_unify(s_tc, "w", cp1, "i64"), None],
        [
            "w4a2-sp-oversize-diamond-declines",
            xa_be_leaf_stc_mod_splice(xa_be_leaf_fx_diamond_dag(0, ""), "w"),
            None
        ],
        [
            "w4a2-sp-verify-rejects-corrupt-edge-arg",
            (
                al_bool((not (sp_lp is None))) and
                al_bool((not al_truthy(xa_be_leaf_sp_verify(
                    w_lp,
                    sp_lp,
                    [["_li0_", lp_orig, "go", [[sym("var"), "n"], [sym("var"), "z0"]], None]]
                ))))
            ),
            True
        ],
        [
            "w4a2-sp-verify-rejects-wrong-cont",
            (
                al_bool((not (sp_ct is None))) and
                al_bool((not al_truthy(xa_be_leaf_sp_verify(
                    w_ct,
                    sp_ct,
                    [["_li1_", xa_be_leaf_st_fn(s_ct, "a"), "e", [[sym("var"), "x"]], None]]
                ))))
            ),
            True
        ]
    ]

# Fixture for Sol-H1: `v = l.fix.word(k)`, `w = l.val.bits(v)`, `(br (l.eq w cmp-val) bt bf)` returning 1 or 0.
def xa_be_leaf_fx_fixw(k, cmp_val, attr_s):
    return ("(air-module m (func f ((x val)) -> (val)" + " (block entry ((x val)) (= (v val) (l.fix.word (i " + str(k) + "))" + attr_s + ")" + "  (= (w i64) (l.val.bits v)) (= (c b1) (l.eq w (i " + str(cmp_val) + "))) (br c bt bf))" + " (block bt () (= (r1 val) (h.const (i 1))) (ret r1))" + " (block bf () (= (r0 val) (h.const (i 0))) (ret r0))))")

# Variable `l.fix.word` counterpart of Sol-H1: `k = l.add 0 val`, `v = l.fix.word(k)`, branch on `w == cmp-val`.
def xa_be_leaf_fx_fixw_var(k, cmp_val):
    return ("(air-module m (func f ((x val)) -> (val)" + " (block entry ((x val)) (= (k i64) (l.add (i 0) (i " + str(k) + "))) (= (v val) (l.fix.word k))" + "  (= (w i64) (l.val.bits v)) (= (c b1) (l.eq w (i " + str(cmp_val) + "))) (br c bt bf))" + " (block bt () (= (r1 val) (h.const (i 1))) (ret r1))" + " (block bf () (= (r0 val) (h.const (i 0))) (ret r0))))")

# Extract the single returned `(imm-i n)` integer of a constant-returning unified clone, or 'bad.
def xa_be_leaf_stc_ret_imm(u):
    if (u is None):
        return sym("bad")
    else:
        f = nth(1, u)
        blks = xa_air_fn_blocks(f)
        return xa_be_leaf_stc_ret_imm_b(blks, 0, xa_air_v_nblks(blks), None)

def xa_be_leaf_stc_ret_imm_b(blks, b, nb, found):
    if (b >= nb):
        if (found is None):
            return sym("bad")
        else:
            return head(found)
    else:
        tm = xa_air_blk_term(xa_air_v_blk_at(blks, b))
        op = str(xa_air_term_op(tm))
        as_ = xa_air_term_args(tm)
        if al_equal(op, "ret"):
            if ((found is None) and pairp(as_) and pairp(head(as_)) and al_eq(head(head(as_)), sym("imm-i"))):
                return xa_be_leaf_stc_ret_imm_b(blks, al_wrap((b + 1)), nb, [nth(1, head(as_))])
            else:
                return sym("bad")
        else:
            return xa_be_leaf_stc_ret_imm_b(blks, al_wrap((b + 1)), nb, found)

# Build a caller calling non-returning `tr` followed by `n` unreachable calls to identity helper `id` (Sol-M1).
def xa_be_leaf_fx_dead_calls(n):
    return ("(air-module m" + " (func tr ((x val)) -> (val) (attrs (effects trap noreturn)) (block e ((x val)) (trap (sym type))))" + " (func id ((x val)) -> (val) (block e ((x val)) (ret x)))" + " (func w ((x val)) -> (val) (attrs (effects trap noreturn))" + "  (block e ((x val)) (= (y0 val) (call (sym tr) x))" + xa_be_leaf_fx_dead_calls_loop(1, n, "") + " (ret y" + str(n) + "))))")

def xa_be_leaf_fx_dead_calls_loop(i, n, acc):
    if (i > n):
        return acc
    else:
        return xa_be_leaf_fx_dead_calls_loop(al_wrap((i + 1)), n, (acc + " (= (y" + str(i) + " val) (call (sym id) y" + str(al_wrap((i - 1))) + "))"))

# Round-2 regression cases: Sol-H1 (immediate & variable `l.fix.word` + unaligned `val` IVs), Sol-H2 (deleted
# reachable call path & clone-body mutations rejected by `xa-be-leaf-sp-verify`), and Sol-M1 (unreachable `ret`
# in trap-only callee and 50 unreachable calls after non-returning call).
def xa_be_leaf_stc_w4a2_r2_cases():
    cp1 = [cons("x", "i64")]
    iv_unaligned = xa_be_leaf_st_an(
        ("(air-module m (func f ((n val)) -> (val)" + " (block entry ((n val)) (= (z val) (h.const (i 2))) (jump hd z))" + " (block hd ((x val)) (= (w i64) (l.val.bits x)) (= (c b1) (l.gt w (i 5))) (br c body done))" + " (block body () (= (w2 i64) (l.sub w (i 1))) (= (x2 val) (l.fix.word w2)) (jump hd x2))" + " (block done () (ret x))))"),
        [cons("n", "tagged-61-signed")]
    )
    iv_nonz = xa_be_leaf_st_an(
        ("(air-module m (func f ((n val)) -> (val)" + " (block entry ((n val)) (= (z val) (h.const nil)) (jump hd z))" + " (block hd ((x val)) (= (w i64) (l.val.bits x)) (= (c b1) (l.lt w (i 80))) (br c body done))" + " (block body () (= (w2 i64) (l.add w (i 8))) (= (x2 val) (l.fix.word w2)) (jump hd x2))" + " (block done () (ret x))))"),
        [cons("n", "tagged-61-signed")]
    )
    an_forged = xa_be_leaf_st_an(xa_be_leaf_fx_fixw(7, 7, " (attr tag0 t)"), [cons("x", "tagged-61-signed")])
    f_forged_ret = "(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (= (v val) (l.fix.word (i 7)) (attr tag0 t)) (ret v))))"
    s_lp = ("(air-module m" + " (func lp ((i val) (n val)) -> (val) (attrs (effects div))" + "  (block entry ((i val) (n val)) (= (wi i64) (l.val.bits i)) (= (wn i64) (l.val.bits n))" + "   (= (c b1) (l.ge wi wn)) (br c done step))" + "  (block step () (= (wi2 i64) (l.add wi (i 8))) (= (i2 val) (l.fix.word wi2)) (jump entry i2 n))" + "  (block done () (ret i)))" + " (func w ((n val)) -> (val) (attrs (effects div))" + "  (block entry ((n val)) (= (wn i64) (l.val.bits n)) (= (ok b1) (l.ule wn (i 800))) (br ok go bad))" + "  (block bad () (= (z val) (h.const (i 0))) (ret z))" + "  (block go () (= (z0 val) (h.const (i 0))) (tailcall (sym lp) z0 n))))")
    w_lp = xa_be_leaf_st_fn(s_lp, "w")
    lp_orig = xa_be_leaf_st_fn(s_lp, "lp")
    sp_lp = xa_be_leaf_stc_mod_splice(s_lp, "w")
    rec_lp = [["_li0_", lp_orig, "go", [[sym("var"), "z0"], [sym("var"), "n"]], None]]
    w_del = xa_be_leaf_st_fn(
        "(air-module m (func w ((n val)) -> (val) (attrs (effects div)) (block entry ((n val)) (ret n))))",
        "w"
    )
    sp_lp_bad_inst = xa_be_leaf_stc_mod_splice(xa_be_leaf_st_mut(s_lp, "(l.add wi (i 8))", "(l.add wi (i 16))"), "w")
    s_deadret = ("(air-module m" + " (func tr ((x val)) -> (val) (attrs (effects trap noreturn))" + "  (block e ((x val)) (trap (sym type))) (block dead () (ret x)))" + " (func w ((x val)) -> (val) (attrs (effects trap noreturn))" + "  (block e ((x val)) (= (y val) (call (sym tr) x)) (ret y))))")
    sp_dr = xa_be_leaf_stc_mod_splice(s_deadret, "w")
    sp_50 = xa_be_leaf_stc_mod_splice(xa_be_leaf_fx_dead_calls(50), "w")
    s_unreach = ("(air-module m" + " (func rec ((x val)) -> (val) (block e ((x val)) (tailcall (sym rec) x)))" + " (func w ((x val)) -> (val)" + "  (block e ((x val)) (jump ok x)) (block ok ((v val)) (ret v))" + "  (block dead () (= (y val) (call (sym rec) x)) (ret y))))")
    sp_ur = xa_be_leaf_stc_mod_splice(s_unreach, "w")
    return [
        [
            "r2-sol-h1-fixw-imm-7-eq-7-returns-0",
            xa_be_leaf_stc_ret_imm(xa_be_leaf_st_unify(xa_be_leaf_fx_fixw(7, 7, ""), cp1, "i64")),
            0
        ],
        [
            "r2-sol-h1-fixw-imm-7-eq-0-returns-1",
            xa_be_leaf_stc_ret_imm(xa_be_leaf_st_unify(xa_be_leaf_fx_fixw(7, 0, ""), cp1, "i64")),
            1
        ],
        [
            "r2-sol-h1-fixw-imm-13-eq-8-returns-1",
            xa_be_leaf_stc_ret_imm(xa_be_leaf_st_unify(xa_be_leaf_fx_fixw(13, 8, ""), cp1, "i64")),
            1
        ],
        [
            "r2-sol-h1-fixw-imm-neg1-eq-neg1-returns-0",
            xa_be_leaf_stc_ret_imm(xa_be_leaf_st_unify(xa_be_leaf_fx_fixw(-1, -1, ""), cp1, "i64")),
            0
        ],
        [
            "r2-sol-h1-fixw-imm-neg1-eq-neg8-returns-1",
            xa_be_leaf_stc_ret_imm(xa_be_leaf_st_unify(xa_be_leaf_fx_fixw(-1, -8, ""), cp1, "i64")),
            1
        ],
        [
            "r2-sol-h1-fixw-imm-16-aligned-returns-1",
            xa_be_leaf_stc_ret_imm(xa_be_leaf_st_unify(xa_be_leaf_fx_fixw(16, 16, ""), cp1, "i64")),
            1
        ],
        [
            "r2-sol-h1-fixw-imm-neg16-aligned-returns-1",
            xa_be_leaf_stc_ret_imm(xa_be_leaf_st_unify(xa_be_leaf_fx_fixw(-16, -16, ""), cp1, "i64")),
            1
        ],
        [
            "r2-sol-h1-fixw-var-7-eq-7-returns-0",
            xa_be_leaf_stc_ret_imm(xa_be_leaf_st_unify(xa_be_leaf_fx_fixw_var(7, 7), cp1, "i64")),
            0
        ],
        [
            "r2-sol-h1-fixw-var-7-eq-0-returns-1",
            xa_be_leaf_stc_ret_imm(xa_be_leaf_st_unify(xa_be_leaf_fx_fixw_var(7, 0), cp1, "i64")),
            1
        ],
        [
            "r2-sol-h1-fixw-forged-tag0-no-fold",
            xa_be_leaf_iv_decision(an_forged, xa_be_leaf_iv_bidx(an_forged, "entry")),
            None
        ],
        ["r2-sol-h1-fixw-forged-tag0-declines", xa_be_leaf_st_unify(f_forged_ret, cp1, "i64"), None],
        [
            "r2-sol-h1-val-iv-unaligned-lsub-widens",
            nth(0, xa_be_leaf_st_av(iv_unaligned, "done", "x")),
            xa_be_leaf_iv_smin()
        ],
        [
            "r2-sol-h1-val-iv-nonz-entry-widens",
            nth(0, xa_be_leaf_st_av(iv_nonz, "hd", "x")),
            xa_be_leaf_iv_smin()
        ],
        [
            "r2-sol-h2-sp-verify-good-accepts",
            (xa_be_leaf_sp_verify(w_lp, sp_lp, rec_lp) if (not (sp_lp is None)) else None),
            True
        ],
        [
            "r2-sol-h2-sp-verify-rejects-deleted-call-path",
            (
                al_bool((not al_truthy(xa_be_leaf_sp_verify(w_lp, w_del, rec_lp))))
                if al_truthy(xa_be_leaf_ub_verify_air_p(w_del, None))
                else None
            ),
            True
        ],
        [
            "r2-sol-h2-sp-verify-rejects-mutated-clone-inst",
            al_bool((not al_truthy(xa_be_leaf_sp_verify(w_lp, sp_lp_bad_inst, rec_lp)))),
            True
        ],
        [
            "r2-sol-m1-dead-ret-callee-2blks",
            (
                (
                    xa_be_leaf_ub_verify_air_p(sp_dr, None)
                    if al_num_eq(xa_air_v_nblks(xa_air_fn_blocks(sp_dr)), 2)
                    else None
                )
                if (not (sp_dr is None))
                else None
            ),
            True
        ],
        [
            "r2-sol-m1-50-dead-calls-after-noret-2blks",
            (
                (
                    xa_be_leaf_ub_verify_air_p(sp_50, None)
                    if al_num_eq(xa_air_v_nblks(xa_air_fn_blocks(sp_50)), 2)
                    else None
                )
                if (not (sp_50 is None))
                else None
            ),
            True
        ],
        [
            "r2-sol-m1-unreach-caller-blk-pruned",
            (
                al_bool((not (sp_ur is None))) and
                (
                    al_bool(al_num_eq(xa_air_v_nblks(xa_air_fn_blocks(sp_ur)), 2)) and
                    al_bool((not al_truthy(xa_be_leaf_fn_has_calls_p(sp_ur))))
                )
            ),
            True
        ]
    ]

# Live multi-target Sol-H1 parity object writer (x86-64 / AArch64): compiles Sol-H1's exact AIR-L fixtures through
# the real leaf drivers into ELF object `path` exposing `xa_lf_fast_fw_{pos7,neg1,al16,var7}`. Returns t or nil.
# !caps: (!fs)
def xa_be_leaf_st_write_fixw(isa, path):
    c1 = xa_be_leaf_stc_fixw_fast(isa, "fw_pos7", xa_be_leaf_fx_fixw(7, 7, ""))
    c2 = xa_be_leaf_stc_fixw_fast(isa, "fw_neg1", xa_be_leaf_fx_fixw(-1, -8, ""))
    c3 = xa_be_leaf_stc_fixw_fast(isa, "fw_al16", xa_be_leaf_fx_fixw(16, 16, ""))
    c4 = xa_be_leaf_stc_fixw_fast(isa, "fw_var7", xa_be_leaf_fx_fixw_var(7, 7))
    if ((c1 is None) or (c2 is None) or (c3 is None) or (c4 is None)):
        return None
    else:
        code = xa_append_fast(c1, xa_append_fast(c2, xa_append_fast(c3, c4)))
        globs = ["xa_lf_fast_fw_pos7", "xa_lf_fast_fw_neg1", "xa_lf_fast_fw_al16", "xa_lf_fast_fw_var7"]
        b = (
            xa_emit_x64_obj_bundle(code, None, 0, globs, None, None)
            if al_equal(isa, "x86-64")
            else xa_be_a64_emit_obj_bundle(code, None, 0, globs, None, xa_tgt_lookup("aarch64-linux"), None)
        )
        write_file(path, xa_obj_elf_emit(b))
        return True

def xa_be_leaf_stc_fixw_fast(isa, c_sym, src):
    f = xa_be_leaf_st_fn(src, "f")
    d = xa_ffi_mk_export(c_sym, "f", [cons("x", "i64")], "i64")
    idx = map_put({}, "f", [f])
    cl = (
        xa_be_x64_leaf_u_try(d, "f", idx, xa_tgt_lookup("x86-64-linux"))
        if al_equal(isa, "x86-64")
        else xa_be_a64_leaf_u_try(d, "f", idx)
    )
    if ((not (cl is None)) and al_num_eq(cl[3], 1)):
        return cl[1]
    else:
        return None

# Qualify interior-fill ELF fixture emitter (Sol-M2 + Opus-L1): builds a minimal valid Tier-1 ELF object with an
# explicit interior alignment fill (aligned, misaligned, or trailing unreachable run) on AArch64 or x86-64.
# !caps: (!fs)
def xa_be_leaf_st_write_fill(kind, path):
    nop = 3573751839
    ret = 3596551104
    b4 = 335544321
    mov1 = 3531604000
    spec = ([
        "aarch64",
        xa_be_leaf_stc_a64_words([b4, 3019899104, ret, nop, nop, nop, nop, nop, mov1, ret, ret]),
        4,
        36,
        40,
        4
    ] if al_equal(kind, "a64-ok") else ([
        "aarch64",
        xa_be_leaf_stc_a64_words([b4, 3019899072, ret, nop, nop, nop, nop, mov1, ret, ret]),
        4,
        32,
        36,
        4
    ] if al_equal(kind, "a64-mis") else (["aarch64", xa_be_leaf_stc_a64_words([b4, mov1, ret, nop, ret, ret]), 4, 16, 20, 4] if al_equal(kind, "a64-trail") else ([
        "x86-64",
        xa_dwc_bytes(reverse([235, 0, 72, 133, 255, 116, 9, 195, 15, 31, 132, 0, 0, 0, 0, 0, 144, 195, 195])),
        2,
        16,
        18,
        1
    ] if al_equal(kind, "x64-ok") else ([
        "x86-64",
        xa_dwc_bytes(reverse([235, 0, 72, 133, 255, 116, 7, 195, 102, 15, 31, 68, 0, 0, 144, 195, 195])),
        2,
        14,
        16,
        1
    ] if al_equal(kind, "x64-mis") else (["x86-64", xa_dwc_bytes(reverse([235, 0, 195, 144, 195, 195])), 2, 3, 5, 1] if al_equal(kind, "x64-trail") else raise_err(("xa-be-leaf-st-write-fill: unknown kind " + kind))))))))
    arch = nth(0, spec)
    tb = nth(1, spec)
    clen = nth(2, spec)
    flen = nth(3, spec)
    soff = nth(4, spec)
    slen = nth(5, spec)
    locs = [
        xa_obj_mk_sym("xa_lf_fast_f", sym("text"), clen, flen, sym("func")),
        xa_obj_mk_sym("xa_lf_slow_f", sym("text"), soff, slen, sym("func"))
    ]
    globs = [xa_obj_mk_sym("f", sym("text"), 0, clen, sym("func"))]
    b0 = xa_obj_mk_bundle(arch, "linux", "elf64", True, "", 0, 0, tb, None, 0, None, None, locs, globs, None)
    b1 = xa_be_leaf_gm_set(b0, xa_be_leaf_gm_encode([["f", 1, 0, clen, clen, flen, soff, slen]]), None)
    write_file(path, xa_obj_elf_emit(b1))
    return True

# `csh` (`(l.shl phi 3)` header compare) positive + wrap-attack negative regressions (rule (f) / (g) after R733).
def xa_be_leaf_stc_csh_cases():
    sd = [cons("n", "tagged-61-signed")]
    an_inc = xa_be_leaf_st_an(
        ("(air-module m (func f ((n val)) -> (val)" + " (block entry ((n val)) (jump hd (i 0) (i 0)))" + " (block hd ((i i64) (q i64)) (= (s i64) (l.shl i (i 3))) (= (c b1) (l.ge s (i 56))) (br c done body))" + " (block body () (= (a i64) (l.add s (i 8))) (= (i2 i64) (l.sar a (i 3))) (= (q2 i64) (l.add q (i 32))) (jump hd i2 q2))" + " (block done () (ret n))))"),
        sd
    )
    an_dec = xa_be_leaf_st_an(
        ("(air-module m (func f ((n val)) -> (val)" + " (block entry ((n val)) (jump hd (i 10)))" + " (block hd ((i i64)) (= (s i64) (l.shl i (i 3))) (= (c b1) (l.le s (i 1))) (br c done body))" + " (block body () (= (i2 i64) (l.sub i (i 1))) (jump hd i2))" + " (block done () (ret n))))"),
        sd
    )
    an_sym = xa_be_leaf_st_an(
        ("(air-module m (func f ((n val)) -> (val)" + " (block entry ((n val)) (jump hd (i 56) (i 0)))" + " (block hd ((b i64) (i i64)) (= (s i64) (l.shl i (i 3))) (= (c b1) (l.le b s)) (br c done body))" + " (block body () (= (i2 i64) (l.add i (i 1))) (jump hd b i2))" + " (block done () (ret n))))"),
        sd
    )
    an_zt = xa_be_leaf_st_an(
        ("(air-module m (func f ((n val)) -> (val)" + " (block entry ((n val)) (jump hd (i 10)))" + " (block hd ((i i64)) (= (s i64) (l.shl i (i 3))) (= (c b1) (l.ge s (i 56))) (br c done body))" + " (block body () (= (i2 i64) (l.add i (i 1))) (jump hd i2))" + " (block done () (ret n))))"),
        sd
    )
    an_w1 = xa_be_leaf_st_an(
        ("(air-module m (func f ((n val)) -> (val)" + " (block entry ((n val)) (jump hd (i 1152921504606846976)))" + " (block hd ((i i64)) (= (s i64) (l.shl i (i 3))) (= (c b1) (l.lt s (i 0))) (br c body done))" + " (block body () (= (i2 i64) (l.add i (i 1))) (jump hd i2))" + " (block done () (ret n))))"),
        sd
    )
    an_w2 = xa_be_leaf_st_an(
        ("(air-module m (func f ((n val)) -> (val)" + " (block entry ((n val)) (jump hd (i 0)))" + " (block hd ((i i64)) (= (s i64) (l.shl i (i 3))) (= (c b1) (l.lt s (i 9223372036854775807))) (br c body done))" + " (block body () (= (i2 i64) (l.add i (i 1))) (jump hd i2))" + " (block done () (ret n))))"),
        sd
    )
    an_w3 = xa_be_leaf_st_an(
        ("(air-module m (func f ((n val)) -> (val)" + " (block entry ((n val)) (jump hd (i 0)))" + " (block hd ((i i64)) (= (s i64) (l.shl i (i 3))) (= (c b1) (l.ge s (i -9223372036854775808))) (br c body done))" + " (block body () (= (i2 i64) (l.sub i (i 1))) (jump hd i2))" + " (block done () (ret n))))"),
        sd
    )
    return [
        ["w4a2-csh-inc-uiv2-body-i-0-6", xa_be_leaf_st_av(an_inc, "body", "i"), [0, 6, None]],
        ["w4a2-csh-inc-lockstep-q-0-192", xa_be_leaf_st_av(an_inc, "body", "q"), [0, 192, True]],
        ["w4a2-csh-dec-nonmult8-body-i-1-10", xa_be_leaf_st_av(an_dec, "body", "i"), [1, 10, None]],
        ["w4a2-csh-sym-passthrough-body-i-0-6", xa_be_leaf_st_av(an_sym, "body", "i"), [0, 6, None]],
        [
            "w4a2-csh-zero-trip-safe-folds",
            xa_be_leaf_iv_decision(an_zt, xa_be_leaf_iv_bidx(an_zt, "hd")),
            sym("true")
        ],
        [
            "w4a2-csh-zero-trip-wrap-2p60-no-fold",
            xa_be_leaf_iv_decision(an_w1, xa_be_leaf_iv_bidx(an_w1, "hd")),
            None
        ],
        ["w4a2-csh-inc-wrap-smax-widens", nth(1, xa_be_leaf_st_av(an_w2, "hd", "i")), xa_be_leaf_iv_smax()],
        ["w4a2-csh-dec-wrap-smin-widens", nth(0, xa_be_leaf_st_av(an_w3, "hd", "i")), xa_be_leaf_iv_smin()]
    ]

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
                    xa_append_fast(
                        xa_be_leaf_stc_t9_cases(),
                        xa_append_fast(
                            xa_be_leaf_stc_t15b_cases(),
                            xa_append_fast(
                                xa_be_leaf_stc_w4a2_b0_cases(),
                                xa_append_fast(
                                    xa_be_leaf_stc_w4a2_sp_cases(),
                                    xa_append_fast(xa_be_leaf_stc_w4a2_r2_cases(), xa_be_leaf_stc_csh_cases())
                                )
                            )
                        )
                    )
                )
            )
        ),
        0
    )))

