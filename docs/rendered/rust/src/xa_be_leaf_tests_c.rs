// [Alien pure view (rust) | 31 fns, 0 structs | 4 effectful]
// Alien semantics helpers used below
// al_truthy(v): false only for nil (0, "", empty vec are true); al_or(a, f): first non-nil
// al_eq(a, b): identity (numbers by value); al_equal: structural; al_at(v, i): string -> byte, i < 0 counts from the end
// al_vec_ref(v, i): negative i counts from the end, out of range is an error
// al_map_get_or(m, k, d): lookup preserving nil; al_map_fold(fn, init, m): unordered entry fold; al_vec_get_or(v, i, d): safe indexed get; al_list_head_or(xs, d): head or default
pub trait AlienTruthy { fn is_alien_truthy(&self) -> bool; } // nil is the only false value
impl AlienTruthy for bool { fn is_alien_truthy(&self) -> bool { *self } }
impl<T> AlienTruthy for Option<T> { fn is_alien_truthy(&self) -> bool { self.is_some() } } // nil is spelled None
impl<T> AlienTruthy for Vec<T> { fn is_alien_truthy(&self) -> bool { true } } // an empty vec is true in Alien
impl<T> AlienTruthy for [T] { fn is_alien_truthy(&self) -> bool { true } }
impl<T: AlienTruthy + ?Sized> AlienTruthy for &T { fn is_alien_truthy(&self) -> bool { (**self).is_alien_truthy() } }
macro_rules! alien_truthy_always { ($($t:ty),+) => { $(impl AlienTruthy for $t { fn is_alien_truthy(&self) -> bool { true } })+ }; }
alien_truthy_always!(i8, i16, i32, i64, i128, isize, u8, u16, u32, u64, u128, usize, f32, f64, char, str, String);
fn al_truthy<T: AlienTruthy + ?Sized>(x: &T) -> bool { x.is_alien_truthy() }
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// `-O2` AIR-L of the spilling four-argument `f64` kernel `f64-wide` (bench/leaf_cabi/frames.aln).
pub fn xa_be_leaf_fx_f64wide() -> Val {
    xa_be_leaf_fx_mod(
        vec![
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
}

/// Unified clone MIR of f64-wide compiled under the explicit clone context: with the Win64 target descriptor its frame
/// draws XMM temporaries from `(5 4 3 2 1 0)` (w64-p), without it from the shared `(15 14 0 1 2 3)` (the forced-old
/// picker negative of Test #11). cs-p selects the framed callee-saved target.
pub fn xa_be_leaf_stc_w64_mir(w64_p: Val, cs_p: Val) -> Val {
    let u = xa_be_leaf_unify(
        xa_be_leaf_st_fn(xa_be_leaf_fx_f64wide(), "f64-wide"),
        xa_be_leaf_stc_ffff(),
        "f64"
    );
    if u.is_none() {
        None
    } else {
        xa_be_x64_leaf_u_compile(
            nth(0, u),
            "f",
            "t",
            if al_truthy(&(cs_p)) {
                xa_be_x64_leaf_ra_tgt_cs(true)
            } else {
                xa_be_x64_leaf_ra_tgt_win64()
            },
            (if al_truthy(&(w64_p)) { xa_tgt_lookup("x86-64-pc-windows-msvc") } else { None })
        )
    }
}

pub fn xa_be_leaf_stc_ffff() -> Val {
    vec![cons("a", "f64"), cons("b", "f64"), cons("c", "f64"), cons("d", "f64")]
}

/// Highest XMM register a MIR names (-1 without XMM operands).
pub fn xa_be_leaf_stc_max_xmm(mir: Val) -> Val {
    let us = xa_be_x64_leaf_xmm_used(mir, None);
    if al_eq(us, sym("unknown")) {
        99
    } else {
        xa_be_leaf_stc_max(us, -1)
    }
}

pub fn xa_be_leaf_stc_max(xs: Val, m: Val) -> Val {
    if xs.is_none() {
        m
    } else {
        xa_be_leaf_stc_max(tail(xs), (if (head(xs) > m) { head(xs) } else { m }))
    }
}

/// Clone check of a Win64 MIR (cs-p framed target, private spill slots), tier or 0.
pub fn xa_be_leaf_stc_w64_tier(mir: Val, cs_p: Val) -> Val {
    if mir.is_none() {
        -1
    } else {
        let r = xa_be_x64_leaf_u_clone_checked(mir, "f", "t", None, true, cs_p, None, true, None);
        if r.is_none() {
            0
        } else {
            r[1]
        }
    }
}

/// Test #11 / Neon R1 MEDIUM-1 / Sol R1 B4: the Win64 leaf frame's candidate list is the frame-local `(5 4 3 2 1 0)` at
/// selection time (no post-pass rename): every other frame keeps `(15 14 0 1 2 3)`, the Win64 clone never names
/// xmm6..xmm15 and is selected, and the forced-old picker names xmm15 / xmm14 and declines.
pub fn xa_be_leaf_stc_xmm_cases() -> Val {
    let f29 = xa_air_list_to_vec(xa_be_leaf_st_rep(None, 29, None));
    let fw = xa_be_x64_fr_with_xmm_cands(f29, vec![5, 4, 3, 2, 1, 0]);
    let nw = xa_be_leaf_stc_w64_mir(true, true);
    let no = xa_be_leaf_stc_w64_mir(None, true);
    vec![
        vec!["w64-frame-default-candidates", xa_be_x64_fr_xmm_cands(f29), vec![15, 14, 0, 1, 2, 3]],
        vec!["w64-frame-leaf-candidates", xa_be_x64_fr_xmm_cands(fw), vec![5, 4, 3, 2, 1, 0]],
        vec!["w64-frame-nil-candidates-unchanged", al_eq(xa_be_x64_fr_with_xmm_cands(f29, None), f29), true],
        vec!["w64-picker-first-volatile", xa_be_x64_pick_xmm_temp(fw, None), 5],
        vec!["w64-picker-forbid-skips", xa_be_x64_pick_xmm_temp(fw, vec![5, 4]), 3],
        vec!["default-picker-unchanged", xa_be_x64_pick_xmm_temp(f29, vec![15]), 14],
        vec!["w64-direct-temps-no-xmm-above-5", (xa_be_leaf_stc_max_xmm(nw) <= 5), true],
        vec!["w64-direct-temps-clone-tier1", xa_be_leaf_stc_w64_tier(nw, true), 1],
        vec!["w64-forced-old-picker-names-xmm14-15", (xa_be_leaf_stc_max_xmm(no) >= 14), true],
        vec!["w64-forced-old-picker-clone-rejected", xa_be_leaf_stc_w64_tier(no, true), 0]
    ]
}

/// A two-record payload: a Tier-2 export and a declined one.
pub fn xa_be_leaf_stc_recs() -> Val {
    vec![vec!["fa", 2, 16, 8, 32, 12, 48, 40], vec!["nb", 0, 96, 20, 0, 0, 0, 0]]
}

/// Payload s with byte i replaced by v.
pub fn xa_be_leaf_stc_poke(s: Val, i: Val, v: Val) -> Val {
    bytes_concat(
        vec![
            (&s[0..i] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
            xa_dwc_bytes(vec![v]),
            (&s[al_wrap((i + 1))..s.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        ]
    )
}

pub fn xa_be_leaf_stc_meta_cases() -> Val {
    let p = xa_be_leaf_gm_encode(xa_be_leaf_stc_recs());
    let d = xa_be_leaf_gm_decode(p);
    vec![
        vec!["gm-size-exact", p.len(), al_wrap((al_wrap((16 + 80)) + 6))],
        vec![
            "gm-magic",
            (&p[0..8] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
            "ALNLEAF1"
        ],
        vec!["gm-roundtrip-names", vec![(nth(0, d))[0], (nth(1, d))[0]], vec!["fa", "nb"]],
        vec![
            "gm-roundtrip-extents",
            vec![(nth(0, d))[3], (nth(0, d))[4], (nth(0, d))[5], (nth(0, d))[6], (nth(0, d))[7], (nth(0, d))[8]],
            vec![16, 8, 32, 12, 48, 40]
        ],
        vec!["gm-tier0-zero-fields", vec![(nth(1, d))[1], (nth(1, d))[5], (nth(1, d))[7]], vec![0, 0, 0]],
        vec!["gm-rejects-bad-magic", xa_be_leaf_gm_decode(xa_be_leaf_stc_poke(p, 0, 66)), None],
        vec!["gm-rejects-version-2", xa_be_leaf_gm_decode(xa_be_leaf_stc_poke(p, 8, 2)), None],
        vec!["gm-rejects-trailing-byte", xa_be_leaf_gm_decode(concat(p, "x")), None],
        vec![
            "gm-rejects-truncated",
            xa_be_leaf_gm_decode((&p[0..al_wrap((p.len() - 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */)),
            None
        ],
        vec!["gm-rejects-text-sec-2", xa_be_leaf_gm_decode(xa_be_leaf_stc_poke(p, 24, 2)), None],
        vec!["gm-rejects-reserved", xa_be_leaf_gm_decode(xa_be_leaf_stc_poke(p, 28, 1)), None],
        vec![
            "gm-rejects-tier0-with-fast",
            xa_be_leaf_gm_decode(xa_be_leaf_gm_encode(vec![vec!["nb", 0, 96, 20, 120, 4, 0, 0]])),
            None
        ],
        vec![
            "gm-rejects-tier1-zero-slow",
            xa_be_leaf_gm_decode(xa_be_leaf_gm_encode(vec![vec!["fa", 1, 16, 8, 32, 12, 48, 0]])),
            None
        ],
        vec![
            "gm-rejects-overlap",
            xa_be_leaf_gm_decode(xa_be_leaf_gm_encode(vec![vec!["fa", 1, 16, 8, 32, 12, 48, 40], vec!["nb", 0, 60, 4, 0, 0, 0, 0]])),
            None
        ],
        vec![
            "gm-rejects-dup-names",
            xa_be_leaf_gm_decode(xa_be_leaf_gm_encode(vec![vec!["fa", 0, 16, 8, 0, 0, 0, 0], vec!["fa", 0, 32, 8, 0, 0, 0, 0]])),
            None
        ],
        vec![
            "gm-rejects-tier3",
            xa_be_leaf_gm_decode(xa_be_leaf_gm_encode(vec![vec!["fa", 3, 16, 8, 32, 12, 48, 40]])),
            None
        ],
        vec!["gm-empty-payload-ok", xa_be_leaf_gm_decode(xa_be_leaf_gm_encode(None)), None],
        vec![
            "gm-nops-10",
            xa_dwc_bytes(reverse(vec![102, 46, 15, 31, 132, 0, 0, 0, 0, 0])),
            xa_be_leaf_gm_nops(10)
        ],
        vec!["gm-nops-12", xa_be_leaf_gm_nops(12).len(), 12],
        vec![
            "gm-x64-fill-nops",
            xa_be_leaf_gm_x64_fill_p(concat(xa_dwc_bytes(vec![195]), xa_be_leaf_gm_nops(15)), 1, 16),
            true
        ],
        vec![
            "gm-x64-fill-rejects-int3",
            xa_be_leaf_gm_x64_fill_p(
                concat(xa_dwc_bytes(vec![195]), xa_be_leaf_gm_nops(14), xa_dwc_bytes(vec![204])),
                1,
                16
            ),
            None
        ],
        vec![
            "gm-x64-end-before-fill",
            xa_be_leaf_gm_end(concat(xa_dwc_bytes(vec![195]), xa_be_leaf_gm_nops(15)), "x86-64", 0, 16),
            1
        ],
        vec![
            "gm-a64-end-before-nops",
            xa_be_leaf_gm_end(
                xa_be_leaf_stc_a64_words(vec![3596551104, 3573751839, 3573751839, 3573751839, 3573751839, 3573751839, 3573751839, 3573751839]),
                "aarch64",
                0,
                32
            ),
            4
        ],
        vec![
            "gm-a64-end-no-fill",
            xa_be_leaf_gm_end(xa_be_leaf_stc_a64_words(vec![3596551104, 3596551104]), "aarch64", 0, 8),
            8
        ],
        vec!["macho-leaf-header", xa_be_leaf_stc_macho_shape(true), vec![4, 520, 4, "__leaf", 33554432]],
        vec!["macho-no-leaf-header", xa_be_leaf_stc_macho_shape(None), vec![4, 440, 3, "", 0]],
        vec![
            "macho-leaf-g-layout-ok",
            xa_dwo_m_layout_ok_p(xa_obj_macho_emit(xa_be_leaf_stc_bundle(true))),
            true
        ],
        vec!["macho-leaf-shift", xa_dwo_m_leaf_d(xa_obj_macho_emit(xa_be_leaf_stc_bundle(true))), 80],
        vec!["macho-leaf-payload-verbatim", xa_be_leaf_stc_macho_payload(), p],
        vec!["elf-note-padded", (xa_obj_leaf_elf_note(p).len() & 3), 0],
        vec!["elf-note-desc-roundtrip", xa_be_leaf_note_desc(xa_obj_leaf_elf_note(p)), p],
        vec![
            "coff-alienlf-flags",
            nth(4, head(xa_obj_leaf_coff_dsecs(xa_be_leaf_stc_bundle(true), None))),
            1110444096
        ]
    ]
}

/// Little-endian words as a byte string.
pub fn xa_be_leaf_stc_a64_words(ws: Val) -> Val {
    xa_dwc_bytes(xa_be_leaf_stc_words_rev(ws, None))
}

pub fn xa_be_leaf_stc_words_rev(ws: Val, acc: Val) -> Val {
    if ws.is_none() {
        acc
    } else {
        xa_be_leaf_stc_words_rev(tail(ws), xa_be_leaf_md_u(head(ws), 4, acc))
    }
}

/// A one-function AArch64 Apple bundle, with the Section 6.3 payload of `xa-be-leaf-stc-recs` in field 16 when leaf-p.
pub fn xa_be_leaf_stc_bundle(leaf_p: Val) -> Val {
    let b = xa_obj_mk_bundle(
        "aarch64",
        "darwin",
        "macho64",
        true,
        "",
        0,
        0,
        xa_be_leaf_stc_a64_words(vec![3596551104, 3596551104]),
        None,
        0,
        None,
        None,
        None,
        vec![xa_obj_mk_sym("f", sym("text"), 0, 0, sym("func"))],
        None
    );
    if al_truthy(&(leaf_p)) {
        xa_be_leaf_gm_set(b, xa_be_leaf_gm_encode(xa_be_leaf_stc_recs()), None)
    } else {
        b
    }
}

/// `(ncmds sizeofcmds nsects sect4-name sect4-flags)` of the Mach-O object of the bundle.
pub fn xa_be_leaf_stc_macho_shape(leaf_p: Val) -> Val {
    let o = xa_obj_macho_emit(xa_be_leaf_stc_bundle(leaf_p));
    vec![
        xa_dwo_rd(o, 16, 4),
        xa_dwo_rd(o, 20, 4),
        xa_dwo_rd(o, 96, 4),
        if al_truthy(&(leaf_p)) {
            xa_be_leaf_gm_cstr(
                (&o[344..360] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
                0,
                16
            )
        } else {
            ""
        },
        (if al_truthy(&(leaf_p)) { xa_dwo_rd(o, 408, 4) } else { 0 })
    ]
}

/// The `__ALIEN,__leaf` bytes of the leaf bundle's Mach-O object (section offset 392, size 384).
pub fn xa_be_leaf_stc_macho_payload() -> Val {
    let o = xa_obj_macho_emit(xa_be_leaf_stc_bundle(true));
    (&o[xa_dwo_rd(o, 392, 4)..al_wrap((xa_dwo_rd(o, 392, 4) + xa_dwo_rd(o, 384, 8)))] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
}

/// Full validator replay of function fname of the AIR-L module text in file path for C parameters cps and C return
/// cret: `(unified replay-exact unpriv-verified one-return attrs-delta tier-tags)`; every flag nil when the unified
/// pipeline declines.
// !caps: (!fs-ro)
pub fn xa_be_leaf_st_replay_file(path: Val, fname: Val, cps: Val, cret: Val) -> Val {
    let f = xa_be_leaf_st_fn(read_file(path), fname);
    let u = xa_be_leaf_unify(f, cps, cret);
    if u.is_none() {
        vec![None, None, None, None, None, None]
    } else {
        vec![
            true,
            xa_be_leaf_ub_verify_fn(f, nth(1, u), cps, cret, nth(2, u)),
            xa_be_leaf_ub_verify_air_p(nth(1, u), true),
            (xa_list_len(xa_air_fn_rets(nth(1, u))) == 1),
            xa_be_leaf_ub_attrs_delta_p(nth(0, u), nth(1, u)),
            xa_be_leaf_ub_tag_list(xa_air_fn_params(f), nth(3, u))
        ]
    }
}

/// `-O2` AIR-L of the untyped `(def f64-add-raw (a b) (f64+ a b))` (Test #15a, Opus R7-1c): header loads straight on the
/// parameters, the payload read of a between the two checks, and one shared cold `rt_b_f64_add` arm feeding the join.
pub fn xa_be_leaf_fx_f64addraw() -> Val {
    xa_be_leaf_fx_mod(
        vec![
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
}

/// Unified result of the untyped f64 add for C `((a f64) (b f64)) -> f64`.
pub fn xa_be_leaf_stc_addraw() -> Val {
    xa_be_leaf_unify(
        xa_be_leaf_st_fn(xa_be_leaf_fx_f64addraw(), "f64-add-raw"),
        vec![cons("a", "f64"), cons("b", "f64")],
        "f64"
    )
}

pub fn xa_be_leaf_stc_replay_cases() -> Val {
    let u = xa_be_leaf_stc_addraw();
    vec![
        vec!["f64-add-raw-untyped-unified", (!u.is_none()), true],
        vec![
            "f64-add-raw-untyped-raw-carriers",
            if u.is_none() {
                None
            } else {
                xa_be_leaf_ub_tag_list(
                    xa_air_fn_params(xa_be_leaf_st_fn(xa_be_leaf_fx_f64addraw(), "f64-add-raw")),
                    nth(3, u)
                )
            },
            vec!["raw-f64", "raw-f64"]
        ],
        vec![
            "f64-add-raw-untyped-script",
            (if u.is_none() { None } else { xa_be_leaf_st_rules(nth(2, u)) }),
            vec!["r0", "r11f", "r6", "r6final"]
        ],
        vec![
            "f64-add-raw-untyped-no-cold-call",
            (if u.is_none() { true } else { xa_be_leaf_st_has_op_p(nth(1, u), "call.rt", None) }),
            None
        ],
        vec![
            "f64-add-raw-untyped-box-gone",
            (if u.is_none() { true } else { xa_be_leaf_st_has_op_p(nth(1, u), "l.alloc", None) }),
            None
        ],
        vec![
            "f64-add-raw-untyped-one-ret",
            (if u.is_none() { 0 } else { xa_list_len(xa_air_fn_rets(nth(1, u))) }),
            1
        ]
    ]
}

/// A raw-word AArch64 Apple bundle carrying an empty Section 6.3 payload (zero records), so the gate's Mach-O checks run.
pub fn xa_be_leaf_stc_hb(words: Val, data: Val, locals: Val, globals: Val) -> Val {
    xa_be_leaf_gm_set(
        xa_obj_mk_bundle(
            "aarch64",
            "darwin",
            "macho64",
            true,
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
}

/// An IR-built AArch64 Apple bundle (the compiler's own object collector) carrying an empty Section 6.3 payload.
pub fn xa_be_leaf_stc_ir(code: Val, data: Val, globals: Val) -> Val {
    xa_be_leaf_gm_set(
        xa_be_a64_emit_obj_bundle(code, data, 0, globals, None, xa_tgt_lookup("aarch64-apple-darwin"), None),
        xa_be_leaf_gm_encode(None),
        None
    )
}

/// The hand-built bundle of kind: "ws4" (the tests/multi_target/ws4_macho_test.aln subsections shape: roots 0, 16, 20,
/// one BRANCH26 at 4 against _fn_helper, N_ALT_ENTRY on L_intra and d_off8), "backspan" (a backward b.eq from 12 to 0
/// merges the candidate at 8), "globalonly" (a global _g at 16 merged by a fallthrough span and reached by a bl from
/// another atom: the BRANCH26 names _g), "pageoff1" (an 8-byte load at addend 16 and an ldrb at addend 1 against one data
/// label), "xid-a" / "xid-b" (one load of data + 8 through the label at 8, or through the label at 0 with addend 8),
/// "xpart-a" / "xpart-b" (a local T reached by a bl; the second build adds an unreferenced local behind a ret, a new
/// root that moves T to another atom).
pub fn xa_be_leaf_stc_hb_kind(kind: Val) -> Val {
    let nop = 3573751839;
    let ret = 3596551104;
    let d8 = vec![0, 0, 0, 0, 0, 0, 0, 0];
    if (kind == "ws4") {
        xa_be_leaf_stc_hb(vec![1409286208, 2483027971, ret, 0, ret, ret], vec![0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0], vec![
            xa_obj_mk_sym("L_intra", sym("text"), 8, 0, sym("func")),
            xa_obj_mk_sym("d_off8", sym("data"), 8, 8, sym("obj"))
        ], vec![
            xa_obj_mk_sym("fn_live", sym("text"), 0, 16, sym("func")),
            xa_obj_mk_sym("fn_helper", sym("text"), 16, 4, sym("func")),
            xa_obj_mk_sym("fn_dead", sym("text"), 20, 4, sym("func"))
        ])
    } else if (kind == "backspan") {
        xa_be_leaf_stc_hb(vec![nop, ret, nop, 1426063264, ret, ret], d8, vec![xa_obj_mk_sym("L_mid", sym("text"), 8, 0, sym("func"))], vec![
            xa_obj_mk_sym("fn_a", sym("text"), 0, 16, sym("func")),
            xa_obj_mk_sym("fn_b", sym("text"), 20, 4, sym("func"))
        ])
    } else if (kind == "globalonly") {
        xa_be_leaf_stc_hb(vec![2483027972, ret, nop, nop, nop, ret], d8, None, vec![
            xa_obj_mk_sym("fn_main", sym("text"), 0, 8, sym("func")),
            xa_obj_mk_sym("fn_c", sym("text"), 8, 8, sym("func")),
            xa_obj_mk_sym("g", sym("text"), 16, 8, sym("func"))
        ])
    } else if (kind == "pageoff1") {
        xa_be_leaf_stc_ir(vec![
            vec![sym("lbl"), "pf_main"],
            vec![sym("adrp-ldr-lbl"), 8, "pf_tbl", 64, 16],
            vec![sym("adrp-ldr-lbl"), 9, "pf_tbl", 8, 1],
            vec![sym("ret")]
        ], vec![vec![sym("lbl"), "pf_tbl"], vec![sym("u64"), 1], vec![sym("u64"), 2], vec![sym("u64"), 3]], vec!["pf_main"])
    } else if ((kind == "xid-a") || (kind == "xid-b")) {
        xa_be_leaf_stc_ir(vec![
            vec![sym("lbl"), "xi_f"],
            if (kind == "xid-a") {
                vec![sym("adrp-ldr-lbl"), 8, "xi_b", 64, 0]
            } else {
                vec![sym("adrp-ldr-lbl"), 8, "xi_a", 64, 8]
            },
            vec![sym("ret")]
        ], vec![vec![sym("lbl"), "xi_a"], vec![sym("u64"), 1], vec![sym("lbl"), "xi_b"], vec![sym("u64"), 2]], vec!["xi_f"])
    } else if ((kind == "xpart-a") || (kind == "xpart-b")) {
        xa_be_leaf_stc_hb(vec![2483027973, ret, nop, ret, nop, nop, ret], d8, if (kind == "xpart-a") {
            vec![xa_obj_mk_sym("xp_t", sym("text"), 20, 0, sym("func"))]
        } else {
            vec![
                xa_obj_mk_sym("xp_u", sym("text"), 16, 0, sym("func")),
                xa_obj_mk_sym("xp_t", sym("text"), 20, 0, sym("func"))
            ]
        }, vec![
            xa_obj_mk_sym("xp_main", sym("text"), 0, 8, sym("func")),
            xa_obj_mk_sym("xp_r", sym("text"), 8, 8, sym("func"))
        ])
    } else {
        panic!("{}", concat("xa-be-leaf-stc-hb-kind: unknown kind ", kind));
    }
}

/// Gate self-test entry: write the bundle of kind as the Mach-O object path, its ELF twin `<path>.twin.o` and its bundle
/// symbol manifest `<path>.manifest` (the three gate inputs of an Apple build). Returns t.
// !caps: (!fs)
pub fn xa_be_leaf_st_write_bundle(kind: Val, path: Val) -> Val {
    let b = xa_be_leaf_stc_hb_kind(kind);
    write_file(path, xa_obj_macho_emit(b));
    write_file(concat(path, ".twin.o"), xa_obj_elf_emit(b));
    write_file(concat(path, ".manifest"), xa_obj_leaf_manifest(b));
    true
}

/// The synthetic `fn-pre` of op (`"l.sdiv"` or `"l.srem"`): the `xa-word-u64-unbox-op` diamond on each parameter, then
/// `(br (l.ne wb 0) ok z)` with a cold pre-effect `(trap (sym div0))`, the division, and the C `-> u64` box.
pub fn xa_be_leaf_fx_sdivu(op: Val) -> Val {
    xa_be_leaf_fx_mod(
        vec![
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
            concat("    (block ok_6 () (= (q_8 i64) (", op, " l_8 l_14)) (= (r16 val) (call.rt (sym rt_w1d_u64_to_val) q_8)) (ret r16)))")
        ]
    )
}

/// Test #9 full-replay cases: both ops unify through the whole replay (two R11 transactions, the witnessed division,
/// R5 / R6), keep the division with `(attr nz t)` and one `(trap "leaf_bail")`, and select Tier 2 on x86-64 SysV and
/// AArch64 (Win64 declines its Tier-2 outcome until the live RtlVirtualUnwind gate).
pub fn xa_be_leaf_stc_t9_cases() -> Val {
    let uu = vec![cons("a", "u64"), cons("b", "u64")];
    let d = xa_be_leaf_fx_sdivu("l.sdiv");
    let r = xa_be_leaf_fx_sdivu("l.srem");
    let ud = xa_be_leaf_st_unify(d, uu, "u64");
    let ur = xa_be_leaf_st_unify(r, uu, "u64");
    vec![
        vec![
            "t9-sdiv-full-replay",
            xa_be_leaf_st_sum(ud),
            vec![vec!["raw-u64-mod", "raw-u64-mod"], vec!["i64"], 1]
        ],
        vec![
            "t9-srem-full-replay",
            xa_be_leaf_st_sum(ur),
            vec![vec!["raw-u64-mod", "raw-u64-mod"], vec!["i64"], 1]
        ],
        vec![
            "t9-sdiv-script",
            (if ud.is_none() { None } else { xa_be_leaf_st_rules(nth(2, ud)) }),
            vec!["r11u", "r11u", "r5", "r8", "r6", "r6final", "r9"]
        ],
        vec![
            "t9-sdiv-witnessed-nz",
            (if al_truthy(&(ud)) { xa_be_leaf_st_has_op_p(nth(1, ud), "l.sdiv", "nz") } else { None }),
            true
        ],
        vec![
            "t9-srem-witnessed-nz",
            (if al_truthy(&(ur)) { xa_be_leaf_st_has_op_p(nth(1, ur), "l.srem", "nz") } else { None }),
            true
        ],
        vec![
            "t9-sdiv-w2-witness-no-sar",
            (if ud.is_none() { None } else { nth(4, ud) }),
            vec![vec!["q_8", sym("w2")]]
        ],
        vec![
            "t9-sdiv-box-collapsed",
            (if al_truthy(&(ud)) { xa_be_leaf_st_has_op_p(nth(1, ud), "call.rt", None) } else { None }),
            None
        ],
        vec!["t9-sdiv-x64-sysv-tier2", xa_be_leaf_st_x64_tier(d, uu, "u64", None), 2],
        vec!["t9-srem-x64-sysv-tier2", xa_be_leaf_st_x64_tier(r, uu, "u64", None), 2],
        vec!["t9-sdiv-a64-tier2", xa_be_leaf_st_a64_tier(d, uu, "u64"), 2],
        vec!["t9-srem-a64-tier2", xa_be_leaf_st_a64_tier(r, uu, "u64"), 2]
    ]
}

/// Live Test #9 object for leaf_cabi_c.aln: the x86-64 SysV (isa "x86-64") or AArch64 (isa "aarch64") fast bodies
/// `xa_lf_fast_sdivu` / `xa_lf_fast_sremu` of the full-replay fixtures, as selected and checked by the real leaf drivers,
/// each followed by a stand-in `xa_lf_slow_*` returning 0xdeadbeef (the bailout target), written as an ELF object at
/// path. Returns t, or nil when either export declines.
// !caps: (!fs)
pub fn xa_be_leaf_st_write_t9(isa: Val, path: Val) -> Val {
    let cd = xa_be_leaf_stc_t9_fast(isa, "sdivu", "l.sdiv");
    let cr = xa_be_leaf_stc_t9_fast(isa, "sremu", "l.srem");
    if (cd.is_none() || cr.is_none()) {
        None
    } else {
        let b = if (isa == "x86-64") {
            xa_emit_x64_obj_bundle(
                xa_append_fast(cd, cr),
                None,
                0,
                vec!["xa_lf_fast_sdivu", "xa_lf_fast_sremu"],
                None,
                None
            )
        } else {
            xa_be_a64_emit_obj_bundle(
                xa_append_fast(cd, cr),
                None,
                0,
                vec!["xa_lf_fast_sdivu", "xa_lf_fast_sremu"],
                None,
                xa_tgt_lookup("aarch64-linux"),
                None
            )
        };
        write_file(path, xa_obj_elf_emit(b));
        true
    }
}

pub fn xa_be_leaf_stc_t9_fast(isa: Val, c_sym: Val, op: Val) -> Val {
    let f = xa_be_leaf_st_fn(xa_be_leaf_fx_sdivu(op), "");
    let d = xa_ffi_mk_export(c_sym, "sdiv-u", vec![cons("a", "u64"), cons("b", "u64")], "u64");
    let idx = map_put(HashMap::new(), "f", vec![f]);
    let cl = if (isa == "x86-64") {
        xa_be_x64_leaf_u_try(d, "f", idx, xa_tgt_lookup("x86-64-linux"))
    } else {
        xa_be_a64_leaf_u_try(d, "f", idx)
    };
    if (cl.is_none() || (!(cl[3] == 2))) {
        None
    } else if (isa == "x86-64") {
        xa_append_fast(cl[1], vec![vec![0, xa_be_leaf_slow_lbl(c_sym)], vec![4, 0, 3735928559], vec![21]])
    } else {
        xa_append_fast(
            cl[1],
            vec![
                vec![sym("lbl"), xa_be_leaf_slow_lbl(c_sym)],
                vec![sym("movz"), 0, 48879, 0],
                vec![sym("movk"), 0, 57005, 1],
                vec![sym("ret")]
            ]
        )
    }
}

/// `u64-inc` from the `-O2` dump of its kernel source; sym replaces the R4 cold arm's runtime routine.
pub fn xa_be_leaf_fx_u64inc(sym_2: Val) -> Val {
    xa_be_leaf_fx_mod(
        vec![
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
            concat("      (= (l_9 i64) (call.rt (sym ", sym_2, ") ffr_27))"),
            "      (jump lb_2 l_9))",
            "    (block lb_2 ((l_4 i64))",
            "      (= (l_10 i64) (l.add l_4 (i 1)))",
            "      (= (r29 val) (call.rt (sym rt_w1d_u64_to_val) l_10))",
            "      (ret r29)))"
        ]
    )
}

pub fn xa_be_leaf_stc_t15b_cases() -> Val {
    let cp = vec![cons("p", "c-ptr")];
    let src = xa_be_leaf_fx_u64inc("rt_w1d_val_to_low_u64");
    let u = xa_be_leaf_st_unify(src, cp, "u64");
    vec![
        vec!["t15b-u64inc-full-replay", xa_be_leaf_st_sum(u), vec![vec!["tagged-56-ptr"], vec!["i64"], 1]],
        vec![
            "t15b-u64inc-r3-consumes-r4",
            (if u.is_none() { None } else { xa_be_leaf_st_rules(nth(2, u)) }),
            vec!["r0", "r2", "r1", "r1", "r5", "r10", "r10", "r10", "r8", "r3", "r10", "r6", "r6final"]
        ],
        vec![
            "t15b-u64inc-no-val-reads",
            if al_truthy(&(u)) {
                (
                    (!(al_truthy(&(xa_be_leaf_st_has_op_p(nth(1, u), "call.rt", None))))) &&
                    (!(al_truthy(&(xa_be_leaf_st_has_op_p(nth(1, u), "l.val.bits", None)))))
                )
            } else {
                None
            },
            None
        ],
        vec!["t15b-u64inc-x64-tier2", xa_be_leaf_st_x64_tier(src, cp, "u64", None), 2],
        vec!["t15b-u64inc-a64-tier2", xa_be_leaf_st_a64_tier(src, cp, "u64"), 2],
        vec![
            "t15b-u64inc-other-cold-routine-declines",
            xa_be_leaf_st_unify(xa_be_leaf_fx_u64inc("rt_w1d_val_to_u64"), cp, "u64"),
            None
        ],
        vec![
            "t15b-u64inc-u64-box-under-c-i64-return-declines",
            xa_be_leaf_st_sum(xa_be_leaf_st_unify(src, cp, "i64")),
            sym("decline")
        ]
    ]
}

/// Harness-only object CLI of the Test #12 two-export Apple negative control (Sol R9-1, Sol R2-M4): exactly the hosted object
/// CLI (`--call xa-be-leaf-st-obj-cli-short-catch -- <object CLI flags>`, twin and manifest modes included) with the
/// AArch64 `--lib` general trampoline's catch-depth check left as the short `(bcond "cs" "rt_err_catch_depth")`, so the
/// Mach-O object, its ELF twin, its manifest and its metadata are all re-emitted from that branch. No CLI flag sets it.
// !caps: (!io !fs !exec !try !jit)
pub fn xa_be_leaf_st_obj_cli_short_catch() -> Val {
    xa_compile_air_obj_cli_opts(map_put(xa_obj_cli_parse(xa_obj_cli_after_dd(sys_argv()), xa_obj_cli_hosted_defaults()), "leaf-test-short-catch", true))
}

/// Part C self-test entry: "OK <n>" or raises.
pub fn xa_be_leaf_partc_selftest() -> Val {
    concat("OK ", (xa_be_leaf_st_loop(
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
    )).to_string())
}

