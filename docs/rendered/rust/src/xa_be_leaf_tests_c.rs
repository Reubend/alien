// [Alien pure view (rust) | 80 fns, 0 structs | 6 effectful]
fn cons<A, B, A0: Into<A>, B0: Into<B>>(a: A0, b: B0) -> (A, B) { (a.into(), b.into()) }
fn concat(a: impl AsRef<str>, b: impl AsRef<str>) -> String { format!("{}{}", a.as_ref(), b.as_ref()) }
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
/// R5 / R6), keep the division with `(attr nz t)` and one `(trap "leaf_bail")`, and select Tier 2 on x86-64 SysV,
/// AArch64 and, through the full leaf driver, Win64 with the `--win64-leaf-tier2` opt-in (declining without it).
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
        vec!["t9-srem-a64-tier2", xa_be_leaf_st_a64_tier(r, uu, "u64"), 2],
        vec![
            "t9-sdiv-x64-win64-driver-tier2",
            xa_be_leaf_stc_drv_tier(d, "sdivu", uu, "u64", "win64-t2"),
            2
        ],
        vec![
            "t9-srem-x64-win64-driver-tier2",
            xa_be_leaf_stc_drv_tier(r, "sremu", uu, "u64", "win64-t2"),
            2
        ],
        vec![
            "t9-sdiv-x64-sysv-driver-tier2",
            xa_be_leaf_stc_drv_tier(d, "sdivu", uu, "u64", "x86-64-linux"),
            2
        ],
        vec![
            "win64-driver-add1-tier2",
            xa_be_leaf_stc_drv_tier(xa_be_leaf_fx_add1(), "add1", vec![cons("x", "i64")], "i64", "win64-t2"),
            2
        ],
        vec![
            "win64-driver-write-i32-tier2",
            xa_be_leaf_stc_drv_tier(xa_be_leaf_fx_writei32(), "wri32", vec![cons("p", "c-ptr"), cons("v", "i64")], "i64", "win64-t2"),
            2
        ],
        vec![
            "t9-sdiv-x64-win64-default-declines",
            xa_be_leaf_stc_drv_tier(d, "sdivu", uu, "u64", "x86-64-pc-windows-msvc"),
            0
        ],
        vec![
            "win64-default-add1-declines",
            xa_be_leaf_stc_drv_tier(xa_be_leaf_fx_add1(), "add1", vec![cons("x", "i64")], "i64", "x86-64-pc-windows-msvc"),
            0
        ],
        vec![
            "win64-driver-read-u8-tier1",
            xa_be_leaf_stc_drv_tier(xa_be_leaf_fx_readu8(), "rdu8", vec![cons("p", "c-ptr")], "i64", "x86-64-pc-windows-msvc"),
            1
        ],
        vec![
            "win64-t2-read-u8-tier1",
            xa_be_leaf_stc_drv_tier(xa_be_leaf_fx_readu8(), "rdu8", vec![cons("p", "c-ptr")], "i64", "win64-t2"),
            1
        ],
        vec![
            "win64-arg-regs-int-f64-int-f64",
            xa_be_x64_leaf_arg_regs(
                vec![cons("x", "i64"), cons("a", "f64"), cons("y", "i64"), cons("b", "f64")],
                true,
                0,
                0,
                0,
                None
            ),
            vec![cons(sym("g"), 1), cons(sym("f"), 1), cons(sym("g"), 8), cons(sym("f"), 3)]
        ],
        vec![
            "win64-arg-regs-f64-f64-f64-int",
            xa_be_x64_leaf_arg_regs(
                vec![cons("a", "f64"), cons("b", "f64"), cons("c", "f64"), cons("x", "i64")],
                true,
                0,
                0,
                0,
                None
            ),
            vec![cons(sym("f"), 0), cons(sym("f"), 1), cons(sym("f"), 2), cons(sym("g"), 9)]
        ],
        vec![
            "sysv-arg-regs-int-f64-int-f64",
            xa_be_x64_leaf_arg_regs(
                vec![cons("x", "i64"), cons("a", "f64"), cons("y", "i64"), cons("b", "f64")],
                None,
                0,
                0,
                0,
                None
            ),
            vec![cons(sym("g"), 7), cons(sym("f"), 0), cons(sym("g"), 6), cons(sym("f"), 1)]
        ]
    ]
}

/// Tier the full x86-64 leaf driver `xa-be-x64-leaf-u-try` selects for fixture src exported as c-sym with C params cps
/// and return cret on target tgt (`"win64-t2"`: Win64 with the opt-in marker): 1 or 2, or 0 for the general trampoline.
pub fn xa_be_leaf_stc_drv_tier(src: Val, c_sym: Val, cps: Val, cret: Val, tgt: Val) -> Val {
    let f = xa_be_leaf_st_fn(src, "");
    let d = xa_ffi_mk_export(c_sym, xa_air_fn_name(f).to_string(), cps, cret);
    let td0 = xa_tgt_lookup((if (tgt == "win64-t2") { "x86-64-pc-windows-msvc" } else { tgt }));
    let cl = xa_be_x64_leaf_u_try(
        d,
        "f",
        map_put(HashMap::new(), "f", vec![f]),
        (if (tgt == "win64-t2") { xa_tgt_with_win64_leaf_tier2(td0) } else { td0 })
    );
    if cl.is_none() {
        0
    } else {
        cl[3]
    }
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

/// Build fn-map from parsed AIR module text src and run `xa-be-leaf-unify-mod` on function rname.
pub fn xa_be_leaf_stc_mod_unify(src: Val, rname: Val, cps: Val, cret: Val) -> Val {
    let pr = xa_air_parse_str(src);
    if al_truthy(&(xa_air_err_p(pr))) {
        panic!("{}", concat("xa-be-leaf-stc-mod-unify: parse failed: ", tail(pr).to_string()));
    } else {
        let fm = xa_be_leaf_stc_fm(xa_air_mod_funcs(tail(pr)), HashMap::new());
        xa_be_leaf_unify_mod(fm.get(rname), fm, cps, cret)
    }
}

pub fn xa_be_leaf_stc_fm(fs: Val, m: Val) -> Val {
    if fs.is_none() {
        m
    } else {
        xa_be_leaf_stc_fm(tail(fs), map_put(m, xa_air_fn_name(head(fs)).to_string(), head(fs)))
    }
}

/// Run `xa-be-leaf-splice-helpers` on function rname of AIR module text src.
pub fn xa_be_leaf_stc_mod_splice(src: Val, rname: Val) -> Val {
    let pr = xa_air_parse_str(src);
    if al_truthy(&(xa_air_err_p(pr))) {
        panic!("{}", concat("xa-be-leaf-stc-mod-splice: parse failed: ", tail(pr).to_string()));
    } else {
        let fm = xa_be_leaf_stc_fm(xa_air_mod_funcs(tail(pr)), HashMap::new());
        xa_be_leaf_splice_helpers(fm.get(rname), fm)
    }
}

/// Fixture for R2z: `(l.zext i64 (cmp (l.tc.load i64 sandbox) k))`.
pub fn xa_be_leaf_fx_r2z(cmp: Val, k: Val) -> Val {
    concat("(air-module m (func f ((x val)) -> (val) (attrs (effects read))", " (block entry ((x val)) (= (sb i64) (l.tc.load (type i64) (sym sandbox)))", " (= (c b1) (", cmp, " sb (i ", k.to_string(), "))) (= (z i64) (l.zext (type i64) c))", " (= (w i64) (l.val.bits x)) (= (sh i64) (l.shl z (i 3))) (= (s i64) (l.add w sh))", " (= (r val) (l.fix.word s)) (ret r))))")
}

/// Fixture for R5u + Granlund-Montgomery constant-divisor `u64-rem` (m = 5165088340638674453 for d = 100).
pub fn xa_be_leaf_fx_gm(m: Val) -> Val {
    concat("(air-module m (func f ((x val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn))", " (block entry ((x val)) (= (w i64) (l.val.bits x)) (= (tg i64) (l.and w (i 7))) (= (c b1) (l.eq tg (i 0))) (br c lb0 lb1))", " (block lb0 () (= (u0 i64) (l.sar w (i 3))) (jump lb2 u0))", " (block lb1 () (attrs cold) (= (u1 i64) (call.rt (sym rt_w1d_val_to_low_u64) x)) (jump lb2 u1))", " (block lb2 ((u i64)) (= (t1 i64) (l.umulh u (i ", m.to_string(), "))) (= (t2 i64) (l.sub u t1))", " (= (t3 i64) (l.shr t2 (i 1))) (= (t4 i64) (l.add t1 t3)) (= (q i64) (l.shr t4 (i 6)))", " (= (qd i64) (l.mul q (i 100))) (= (rm i64) (l.sub u qd))", " (= (rv val) (call.rt (sym rt_w1d_u64_to_val) rm)) (ret rv))))")
}

/// Fixture for R5u bounded-dividend GM remainder `x - umulh(x, m) * 100` with `x = u & mask` (mask nil: unmasked `u`),
/// the fixup-free shape `xa-air-opt-kd-div-rw` emits when the dividend bound admits magic m.
pub fn xa_be_leaf_fx_gmb(mask: Val, m: Val) -> Val {
    concat("(air-module m (func f ((x val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn))", " (block entry ((x val)) (= (w i64) (l.val.bits x)) (= (tg i64) (l.and w (i 7))) (= (c b1) (l.eq tg (i 0))) (br c lb0 lb1))", " (block lb0 () (= (u0 i64) (l.sar w (i 3))) (jump lb2 u0))", " (block lb1 () (attrs cold) (= (u1 i64) (call.rt (sym rt_w1d_val_to_low_u64) x)) (jump lb2 u1))", " (block lb2 ((u i64)) (= (um i64) ", if mask.is_none() {
        "(l.add u (i 0))"
    } else {
        concat("(l.and u (i ", mask.to_string(), "))")
    }, ")", " (= (q i64) (l.umulh um (i ", m.to_string(), "))) (= (qd i64) (l.mul q (i 100))) (= (rm i64) (l.sub um qd))", " (= (rv val) (call.rt (sym rt_w1d_u64_to_val) rm)) (ret rv))))")
}

/// Fixture for R5u chained bounded GM remainders `(x & 65535) % d1 % 100` where the inner `q * d1` is the
/// strength-reduced `p1` form over `s1 = q1 << 8` with inner magic `m1` (d1 = 257: `(l.add s1 q1)`; d1 = 255:
/// `(l.sub s1 q1)`), as `xa-air-opt-kd-div-rw` + SR emit.
pub fn xa_be_leaf_fx_gmc(p1: Val, m1: Val) -> Val {
    xa_be_leaf_fx_gmc_t(p1, m1, "i64")
}

/// `xa-be-leaf-fx-gmc` with destination type `sty` for `s1 = q1 << 8` (a narrow type wraps the product).
pub fn xa_be_leaf_fx_gmc_t(p1: Val, m1: Val, sty: Val) -> Val {
    concat("(air-module m (func f ((x val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn))", " (block entry ((x val)) (= (w i64) (l.val.bits x)) (= (tg i64) (l.and w (i 7))) (= (c b1) (l.eq tg (i 0))) (br c lb0 lb1))", " (block lb0 () (= (u0 i64) (l.sar w (i 3))) (jump lb2 u0))", " (block lb1 () (attrs cold) (= (u1 i64) (call.rt (sym rt_w1d_val_to_low_u64) x)) (jump lb2 u1))", " (block lb2 ((u i64)) (= (um i64) (l.and u (i 65535))) (= (q1 i64) (l.umulh um (i ", m1.to_string(), ")))", " (= (s1 ", sty, ") (l.shl q1 (i 8))) (= (p1 i64) ", p1, ") (= (r1 i64) (l.sub um p1))", " (= (q i64) (l.umulh r1 (i 184467440737095517))) (= (qd i64) (l.mul q (i 100))) (= (rm i64) (l.sub r1 qd))", " (= (rv val) (call.rt (sym rt_w1d_u64_to_val) rm)) (ret rv))))")
}

/// Fixture for R5u with variable-count `l.shl (i 1) k` bounded by `k <= lim`.
pub fn xa_be_leaf_fx_vsh(lim: Val) -> Val {
    concat("(air-module m (func f ((k val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn))", " (block entry ((k val)) (= (w i64) (l.val.bits k)) (= (u i64) (l.sar w (i 3)))", " (= (ok b1) (l.ule u (i ", lim.to_string(), "))) (br ok go bad))", " (block bad () (= (z val) (h.const (i 0))) (ret z))", " (block go () (= (s i64) (l.shl (i 1) u)) (= (rv val) (call.rt (sym rt_w1d_u64_to_val) s)) (ret rv))))")
}

/// Fixture for R7b (`-> bool` join of `l.select` of `h.const t`/`nil`) and `R11bj` (two `bool` params compared via `eq`).
pub fn xa_be_leaf_fx_r7b_join() -> Val {
    concat("(air-module m (func f ((a val) (b val)) -> (val)", " (block entry ((a val) (b val)) (= (wa i64) (l.val.bits a)) (= (wb i64) (l.val.bits b))", " (= (c b1) (l.eq wa wb)) (= (ct val) (h.const t)) (= (cn val) (h.const nil))", " (= (sel val) (l.select c ct cn)) (jump j sel)) (block j ((r val)) (ret r))))")
}

pub fn xa_be_leaf_fx_r7b_eq() -> Val {
    concat("(air-module m (func f ((a val) (b val)) -> (val)", " (block entry ((a val) (b val)) (= (wa i64) (l.val.bits a)) (= (wb i64) (l.val.bits b))", " (= (c1 b1) (l.eq wa (i 0))) (= (c2 b1) (l.eq wb (i 0))) (= (ct val) (h.const t)) (= (cn val) (h.const nil))", " (= (s1 val) (l.select c1 cn ct)) (= (s2 val) (l.select c2 cn ct)) (jump j s1 s2))", " (block j ((b1 val) (b2 val)) (= (w1 i64) (l.val.bits b1)) (= (w2 i64) (l.val.bits b2))", " (= (eqb b1) (l.eq w1 w2)) (= (k1 val) (h.const (i 1))) (= (k0 val) (h.const (i 0)))", " (= (rv val) (l.select eqb k1 k0)) (ret rv))))")
}

pub fn xa_be_leaf_fx_r11bj() -> Val {
    concat("(air-module m (func f ((a val) (b val)) -> (val)", " (block entry ((a val) (b val)) (= (wa i64) (l.val.bits a)) (= (wb i64) (l.val.bits b))", " (= (c b1) (l.eq wa wb)) (= (k1 val) (h.const (i 1))) (= (k0 val) (h.const (i 0)))", " (= (rv val) (l.select c k1 k0)) (ret rv))))")
}

/// Fixture for R3w (`rt_ffi_write_i64` of `box-rt` on masked or unmasked u64 word, with/without base guard & disp).
pub fn xa_be_leaf_fx_r3w(box_rt: Val, mask: Val, guard_p: Val, disp: Val) -> Val {
    concat("(air-module m (func f ((p val) (x val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn) (caps ffi))", " (block entry ((p val) (x val)) (= (wp i64) (l.val.bits p))", if al_truthy(&(guard_p)) {
        " (= (gp b1) (l.gt wp (i 0))) (br gp go bad))"
    } else {
        " (jump go))"
    }, " (block bad () (= (neg val) (h.const (i -1))) (ret neg))", " (block go () (= (wx i64) (l.val.bits x)) (= (tx i64) (l.and wx (i 7))) (= (cx b1) (l.eq tx (i 0))) (br cx lb0 lb1))", " (block lb0 () (= (u0 i64) (l.sar wx (i 3))) (jump lb2 u0))", " (block lb1 () (attrs cold) (= (u1 i64) (call.rt (sym rt_w1d_val_to_low_u64) x)) (jump lb2 u1))", " (block lb2 ((u i64))", if al_truthy(&(mask)) {
        concat(" (= (um i64) (l.and u (i ", mask.to_string(), "))) (= (bx val) (call.rt (sym ", box_rt, ") um))")
    } else {
        concat(" (= (um i64) (l.xor u (i 1))) (= (bx val) (call.rt (sym ", box_rt, ") um))")
    }, " (= (fvw i64) (l.val.bits bx)) (= (fvt i64) (l.and fvw (i 7))) (= (fvf b1) (l.eq fvt (i 0))) (br fvf ffv ffcl))", " (block ffv () (= (ffb i64) (l.shr wp (i 3))) (= (ffp ptr) (l.i64.to.ptr ffb) (cap ffi))", " (= (ffi i64) (l.sar fvw (i 3))) (l.store (type i64) ffp (i ", disp.to_string(), ") ffi) (= (vn val) (h.const nil)) (jump ffjn vn))", " (block ffcl () (attrs cold) (= (vo val) (h.const (i 0))) (= (fc val) (call.rt (sym rt_ffi_write_i64) p vo bx) (cap ffi)) (jump ffjn fc))", " (block ffjn ((fr val)) (= (ok val) (h.const (i 0))) (ret ok))))")
}

/// Fixture for R3w on `rt_ffi_write_u64_be` (unconstrained u64 box).
pub fn xa_be_leaf_fx_r3w_u64be() -> Val {
    concat("(air-module m (func f ((p val) (x val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn) (caps ffi))", " (block entry ((p val) (x val)) (= (wp i64) (l.val.bits p)) (= (gp b1) (l.gt wp (i 0))) (br gp go bad))", " (block bad () (= (neg val) (h.const (i -1))) (ret neg))", " (block go () (= (wx i64) (l.val.bits x)) (= (tx i64) (l.and wx (i 7))) (= (cx b1) (l.eq tx (i 0))) (br cx lb0 lb1))", " (block lb0 () (= (u0 i64) (l.sar wx (i 3))) (jump lb2 u0))", " (block lb1 () (attrs cold) (= (u1 i64) (call.rt (sym rt_w1d_val_to_low_u64) x)) (jump lb2 u1))", " (block lb2 ((u i64)) (= (um i64) (l.xor u (i 1))) (= (bx val) (call.rt (sym rt_w1d_u64_to_val) um))", " (= (fvw i64) (l.val.bits bx)) (= (fvt i64) (l.and fvw (i 7))) (= (fvf b1) (l.eq fvt (i 0))) (br fvf ffv ffcl))", " (block ffv () (= (ffq b1) (l.ge fvw (i 0))) (br ffq ffok ffcl))", " (block ffok () (= (ffb i64) (l.shr wp (i 3))) (= (ffp ptr) (l.i64.to.ptr ffb) (cap ffi))", " (= (ffi i64) (l.shr fvw (i 3))) (= (bs i64) (l.bswap ffi)) (l.store (type i64) ffp (i 0) bs)", " (= (vn val) (h.const nil)) (jump ffjn vn))", " (block ffcl () (attrs cold) (= (vo val) (h.const (i 0))) (= (fc val) (call.rt (sym rt_ffi_write_u64_be) p vo bx) (cap ffi)) (jump ffjn fc))", " (block ffjn ((fr val)) (= (ok val) (h.const (i 0))) (ret ok))))")
}

/// B0 / interval / rewrite positive and negative cases.
pub fn xa_be_leaf_stc_w4a2_b0_cases() -> Val {
    let cp1 = vec![cons("x", "i64")];
    let cu1 = vec![cons("x", "u64")];
    let cp2 = vec![cons("a", "i64"), cons("b", "i64")];
    let cpu = vec![cons("p", "c-ptr"), cons("x", "u64")];
    let u_r2z_ne = xa_be_leaf_st_unify(xa_be_leaf_fx_r2z("l.ne", 2), cp1, "i64");
    let u_r2z_eq = xa_be_leaf_st_unify(xa_be_leaf_fx_r2z("l.eq", 2), cp1, "i64");
    let u_gm = xa_be_leaf_st_unify(xa_be_leaf_fx_gm(5165088340638674453), cu1, "i64");
    let u_vsh = xa_be_leaf_st_unify(xa_be_leaf_fx_vsh(32), vec![cons("k", "i32")], "i64");
    let u_r7j = xa_be_leaf_st_unify(xa_be_leaf_fx_r7b_join(), cp2, "bool");
    let u_r7e = xa_be_leaf_st_unify(xa_be_leaf_fx_r7b_eq(), cp2, "i64");
    let u_11bj = xa_be_leaf_st_unify(xa_be_leaf_fx_r11bj(), vec![cons("a", "bool"), cons("b", "bool")], "i64");
    let u_r3w62 = xa_be_leaf_st_unify(
        xa_be_leaf_fx_r3w("rt_w1d_u64_to_val", 4611686018427387903, true, 0),
        cpu,
        "i64"
    );
    let u_r3wi64 = xa_be_leaf_st_unify(xa_be_leaf_fx_r3w("rt_w1d_i64_to_val", None, true, 0), cpu, "i64");
    let u_r3wbe = xa_be_leaf_st_unify(xa_be_leaf_fx_r3w_u64be(), cpu, "i64");
    let uiv2_an = xa_be_leaf_st_an(
        concat("(air-module m (func f ((n val)) -> (val)", " (block entry ((n val)) (jump hd (i 0)))", " (block hd ((i i64)) (= (c b1) (l.ge i (i 100))) (br c done body))", " (block body () (= (s i64) (l.shl i (i 3))) (= (a i64) (l.add s (i 8))) (= (i2 i64) (l.sar a (i 3))) (jump hd i2))", " (block done () (ret n))))"),
        vec![cons("n", "tagged-61-signed")]
    );
    let lsub_an = xa_be_leaf_st_an(
        concat("(air-module m (func f ((n val)) -> (val)", " (block entry ((n val)) (= (z val) (h.const (i 50))) (jump hd z))", " (block hd ((x val)) (= (w i64) (l.val.bits x)) (= (c b1) (l.le w (i 0))) (br c done body))", " (block body () (= (w2 i64) (l.sub w (i 8))) (= (x2 val) (l.fix.word w2)) (jump hd x2))", " (block done () (ret x))))"),
        vec![cons("n", "tagged-61-signed")]
    );
    let sym_an = xa_be_leaf_st_an(
        concat("(air-module m (func f ((n val)) -> (val)", " (block entry ((n val)) (jump hd (i 0)))", " (block hd ((i i64)) (= (c b1) (l.le (i 100) i)) (br c done body))", " (block body () (= (i2 i64) (l.add i (i 1))) (jump hd i2))", " (block done () (ret n))))"),
        vec![cons("n", "tagged-61-signed")]
    );
    vec![
        vec![
            "w4a2-r2z-ne-tier1",
            (
                pairp(u_r2z_ne) &&
                (!(al_truthy(&(xa_be_leaf_st_has_op_p(nth(1, u_r2z_ne), "l.tc.load", None)))))
            ),
            true
        ],
        vec![
            "w4a2-r2z-eq-tier1",
            (
                pairp(u_r2z_eq) &&
                (!(al_truthy(&(xa_be_leaf_st_has_op_p(nth(1, u_r2z_eq), "l.tc.load", None)))))
            ),
            true
        ],
        vec!["w4a2-r2z-eq-3-declines", xa_be_leaf_st_unify(xa_be_leaf_fx_r2z("l.eq", 3), cp1, "i64"), None],
        vec![
            "w4a2-r5u-gm-rem-100-tier1",
            xa_be_leaf_st_sum(u_gm),
            vec![vec!["raw-u64-mod"], vec!["i64"], 0]
        ],
        vec![
            "w4a2-r5u-gm-bad-magic-declines",
            xa_be_leaf_st_unify(xa_be_leaf_fx_gm(5165088340638674452), cu1, "i64"),
            None
        ],
        vec![
            "w4a2-r5u-gm-bounded-1023-tier1",
            xa_be_leaf_st_sum(xa_be_leaf_st_unify(xa_be_leaf_fx_gmb(1023, 184467440737095517), cu1, "i64")),
            vec![vec!["raw-u64-mod"], vec!["i64"], 0]
        ],
        vec![
            "w4a2-r5u-gm-bounded-unmasked-declines",
            xa_be_leaf_st_unify(xa_be_leaf_fx_gmb(None, 184467440737095517), cu1, "i64"),
            None
        ],
        vec![
            "w4a2-r5u-gm-chained-shl-add-tier1",
            xa_be_leaf_st_sum(xa_be_leaf_st_unify(xa_be_leaf_fx_gmc("(l.add s1 q1)", 71777214294589696), cu1, "i64")),
            vec![vec!["raw-u64-mod"], vec!["i64"], 0]
        ],
        vec![
            "w4a2-r5u-gm-chained-shl-add-commuted-tier1",
            xa_be_leaf_st_sum(xa_be_leaf_st_unify(xa_be_leaf_fx_gmc("(l.add q1 s1)", 71777214294589696), cu1, "i64")),
            vec![vec!["raw-u64-mod"], vec!["i64"], 0]
        ],
        vec![
            "w4a2-r5u-gm-chained-wrong-addend-declines",
            xa_be_leaf_st_unify(xa_be_leaf_fx_gmc("(l.add s1 um)", 71777214294589696), cu1, "i64"),
            None
        ],
        vec![
            "w4a2-r5u-gm-chained-sub-form-declines",
            xa_be_leaf_st_unify(xa_be_leaf_fx_gmc("(l.sub s1 q1)", 71777214294589696), cu1, "i64"),
            None
        ],
        vec![
            "w4a2-r5u-gm-chained-shl-sub-255-tier1",
            xa_be_leaf_st_sum(xa_be_leaf_st_unify(xa_be_leaf_fx_gmc("(l.sub s1 q1)", 72340172838076674), cu1, "i64")),
            vec![vec!["raw-u64-mod"], vec!["i64"], 0]
        ],
        vec![
            "w4a2-r5u-gm-narrow-quotient-shr-declines",
            xa_be_leaf_st_unify(
                xa_be_leaf_st_mut(
                    xa_be_leaf_fx_gm(5165088340638674453),
                    "(= (q i64) (l.shr t4",
                    "(= (q i8) (l.shr t4"
                ),
                cu1,
                "i64"
            ),
            None
        ],
        vec![
            "w4a2-r5u-gm-narrow-umulh-declines",
            xa_be_leaf_st_unify(
                xa_be_leaf_st_mut(
                    xa_be_leaf_fx_gm(5165088340638674453),
                    "(= (t1 i64) (l.umulh",
                    "(= (t1 i8) (l.umulh"
                ),
                cu1,
                "i64"
            ),
            None
        ],
        vec![
            "w4a2-r5u-gm-narrow-t2-sub-declines",
            xa_be_leaf_st_unify(
                xa_be_leaf_st_mut(xa_be_leaf_fx_gm(5165088340638674453), "(= (t2 i64) (l.sub", "(= (t2 i32) (l.sub"),
                cu1,
                "i64"
            ),
            None
        ],
        vec![
            "w4a2-r5u-gm-narrow-t3-shr-declines",
            xa_be_leaf_st_unify(
                xa_be_leaf_st_mut(xa_be_leaf_fx_gm(5165088340638674453), "(= (t3 i64) (l.shr", "(= (t3 i32) (l.shr"),
                cu1,
                "i64"
            ),
            None
        ],
        vec![
            "w4a2-r5u-gm-narrow-t4-add-declines",
            xa_be_leaf_st_unify(
                xa_be_leaf_st_mut(xa_be_leaf_fx_gm(5165088340638674453), "(= (t4 i64) (l.add", "(= (t4 i32) (l.add"),
                cu1,
                "i64"
            ),
            None
        ],
        vec![
            "w4a2-r5u-gm-narrow-qd-mul-declines",
            xa_be_leaf_st_unify(
                xa_be_leaf_st_mut(xa_be_leaf_fx_gm(5165088340638674453), "(= (qd i64) (l.mul", "(= (qd i32) (l.mul"),
                cu1,
                "i64"
            ),
            None
        ],
        vec![
            "w4a2-r5u-gm-chained-narrow-shl-declines",
            xa_be_leaf_st_unify(xa_be_leaf_fx_gmc_t("(l.add s1 q1)", 71777214294589696, "i8"), cu1, "i64"),
            None
        ],
        vec![
            "w4a2-r5u-gm-chained-sub-commuted-declines",
            xa_be_leaf_st_unify(xa_be_leaf_fx_gmc("(l.sub q1 s1)", 72340172838076674), cu1, "i64"),
            None
        ],
        vec![
            "w4a2-r5u-gm-bounded-too-wide-declines",
            xa_be_leaf_st_unify(xa_be_leaf_fx_gmb(4611686018427387903, 184467440737095517), cu1, "i64"),
            None
        ],
        vec!["w4a2-r5u-vsh-32-tier1", xa_be_leaf_st_sum(u_vsh), vec![vec!["raw-i32"], vec!["i64"], 0]],
        vec![
            "w4a2-r5u-vsh-64-declines",
            xa_be_leaf_st_unify(xa_be_leaf_fx_vsh(64), vec![cons("k", "i32")], "i64"),
            None
        ],
        vec![
            "w4a2-r7b-bool-join-ret-tier1",
            (pairp(u_r7j) && (!(al_truthy(&(xa_be_leaf_st_has_op_p(nth(1, u_r7j), "h.const", None)))))),
            true
        ],
        vec![
            "w4a2-r7b-bool-eq-tier1",
            xa_be_leaf_st_sum(u_r7e),
            vec![vec!["tagged-61-signed", "tagged-61-signed"], vec!["i64"], 0]
        ],
        vec![
            "w4a2-r11bj-two-bool-params-tier1",
            xa_be_leaf_st_sum(u_11bj),
            vec![vec!["raw-bool", "raw-bool"], vec!["i64"], 0]
        ],
        vec![
            "w4a2-r3w-write-i64-62bit-tier1",
            xa_be_leaf_st_sum(u_r3w62),
            vec![vec!["tagged-56-ptr", "raw-u64-mod"], vec!["i64"], 0]
        ],
        vec![
            "w4a2-r3w-write-i64-unbounded-u64-declines",
            xa_be_leaf_st_unify(xa_be_leaf_fx_r3w("rt_w1d_u64_to_val", None, true, 0), cpu, "i64"),
            None
        ],
        vec![
            "w4a2-r3w-write-i64-signed-box-tier1",
            xa_be_leaf_st_sum(u_r3wi64),
            vec![vec!["tagged-56-ptr", "raw-u64-mod"], vec!["i64"], 0]
        ],
        vec![
            "w4a2-r3w-write-u64be-tier1",
            xa_be_leaf_st_sum(u_r3wbe),
            vec![vec!["tagged-56-ptr", "raw-u64-mod"], vec!["i64"], 0]
        ],
        vec![
            "w4a2-r3w-missing-base-guard-declines",
            xa_be_leaf_st_unify(
                xa_be_leaf_fx_r3w("rt_w1d_u64_to_val", 4611686018427387903, None, 0),
                cpu,
                "i64"
            ),
            None
        ],
        vec![
            "w4a2-r3w-wrong-disp-declines",
            xa_be_leaf_st_unify(
                xa_be_leaf_fx_r3w("rt_w1d_u64_to_val", 4611686018427387903, true, 8),
                cpu,
                "i64"
            ),
            None
        ],
        vec!["w4a2-iv-uiv2-step-bounds", xa_be_leaf_st_av(uiv2_an, "body", "i"), vec![0, 99, None]],
        vec!["w4a2-iv-lsub-countdown-bounds", xa_be_leaf_st_av(lsub_an, "body", "x"), vec![8, 400, true]],
        vec!["w4a2-iv-symmetric-bound", xa_be_leaf_st_av(sym_an, "body", "i"), vec![0, 99, None]]
    ]
}

/// Build an 8-level doubling diamond DAG (`w -> a0 (2x) -> a1 (2x) -> ... -> a7 (2x)` = 256 transitive copies) to
/// verify O(V+E) upfront size-DP rejection with zero exponential cloning.
pub fn xa_be_leaf_fx_diamond_dag(k: Val, acc: Val) -> Val {
    if (k > 7) {
        concat("(air-module m (func leaf ((x val)) -> (val) (block e ((x val)) (ret x)))", acc, " (func w ((x val)) -> (val) (block e ((x val)) (= (r val) (call (sym a7) x)) (ret r))))")
    } else {
        let nm = concat("a", k.to_string());
        let nxt = (if (k == 0) { "leaf" } else { concat("a", (al_wrap((k - 1))).to_string()) });
        xa_be_leaf_fx_diamond_dag(al_wrap((k + 1)), concat(acc, " (func ", nm, " ((x val)) -> (val) (block e ((x val))", " (= (r1 val) (call (sym ", nxt, ") x)) (= (r2 val) (call (sym ", nxt, ") r1)) (ret r2)))"))
    }
}

/// Wave 4A-2 helper-splicer positive and negative cases (Section 3.7 + Test #10).
pub fn xa_be_leaf_stc_w4a2_sp_cases() -> Val {
    let cp1 = vec![cons("x", "i64")];
    let s_ct = concat("(air-module m", " (func b ((x val)) -> (val) (block e ((x val)) (= (w i64) (l.val.bits x)) (= (w2 i64) (l.add w (i 8))) (= (r val) (l.fix.word w2)) (ret r)))", " (func a ((x val)) -> (val) (block e ((x val)) (tailcall (sym b) x)))", " (func w ((x val)) -> (val) (block e ((x val)) (= (y val) (call (sym a) x))", "  (= (wy i64) (l.val.bits y)) (= (wy2 i64) (l.add wy (i 16))) (= (r val) (l.fix.word wy2)) (ret r))))");
    let s_2c = concat("(air-module m", " (func h ((x val)) -> (val) (block e ((x val)) (jump join x)) (block join ((v val)) (ret v)))", " (func w ((x val)) -> (val) (block e ((x val)) (= (a val) (call (sym h) x)) (= (b val) (call (sym h) a)) (ret b))))");
    let s_cu = concat("(air-module m", " (func hf ((x f64)) -> (f64) (block e ((x f64)) (= (y f64) (l.fadd x x)) (ret y)))", " (func w ((x val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn))", "  (block e ((x val)) (= (p f64) (l.load (type f64) x (i 3)))", "  (= (r f64) (call.u (sym hf) p)) (= (b val) (call.rt (sym rt_f64_box) r)) (ret b))))");
    let s_lp = concat("(air-module m", " (func lp ((i val) (n val)) -> (val) (attrs (effects div))", "  (block entry ((i val) (n val)) (= (wi i64) (l.val.bits i)) (= (wn i64) (l.val.bits n))", "   (= (c b1) (l.ge wi wn)) (br c done step))", "  (block step () (= (wi2 i64) (l.add wi (i 8))) (= (i2 val) (l.fix.word wi2)) (jump entry i2 n))", "  (block done () (ret i)))", " (func w ((n val)) -> (val) (attrs (effects div))", "  (block entry ((n val)) (= (wn i64) (l.val.bits n)) (= (ok b1) (l.ule wn (i 800))) (br ok go bad))", "  (block bad () (= (z val) (h.const (i 0))) (ret z))", "  (block go () (= (z0 val) (h.const (i 0))) (tailcall (sym lp) z0 n))))");
    let s_zr = concat("(air-module m", " (func tr ((x val)) -> (val) (attrs (effects trap noreturn)) (block e ((x val)) (trap (sym type))))", " (func w ((x val)) -> (val) (attrs (effects trap noreturn))", "  (block e ((x val)) (= (w i64) (l.val.bits x)) (= (c b1) (l.eq w (i 0))) (br c ok bad))", "  (block ok () (ret x))", "  (block bad () (attrs cold) (= (y val) (call (sym tr) x)) (ret y))))");
    let s_rec = "(air-module m (func r ((x val)) -> (val) (block e ((x val)) (tailcall (sym r) x))) (func w ((x val)) -> (val) (block e ((x val)) (tailcall (sym r) x))))";
    let s_mut = "(air-module m (func a ((x val)) -> (val) (block e ((x val)) (tailcall (sym b) x))) (func b ((x val)) -> (val) (block e ((x val)) (tailcall (sym a) x))) (func w ((x val)) -> (val) (block e ((x val)) (tailcall (sym a) x))))";
    let s_unk = "(air-module m (func w ((x val)) -> (val) (block e ((x val)) (tailcall (sym missing) x))))";
    let s_mv = "(air-module m (func h ((x val)) -> (val val) (block e ((x val)) (ret x x))) (func w ((x val)) -> (val) (block e ((x val)) (tailcall (sym h) x))))";
    let s_rg = "(air-module m (func h ((x val)) -> (val) (block e ((x val)) (ret x))) (func w ((x val)) -> (val) (block e ((x val)) (tailcall (sym h) x (attr ret-guard \"i64\")))))";
    let s_cap = "(air-module m (func h ((x val)) -> (val) (attrs (caps ffi)) (block e ((x val)) (ret x))) (func w ((x val)) -> (val) (block e ((x val)) (tailcall (sym h) x))))";
    let s_eff = "(air-module m (func h ((x val)) -> (val) (attrs (effects write)) (block e ((x val)) (ret x))) (func w ((x val)) -> (val) (block e ((x val)) (tailcall (sym h) x))))";
    let s_prv = "(air-module m (func h ((x val)) -> (val) (attrs no-tc) (block e ((x val)) (ret x))) (func w ((x val)) -> (val) (block e ((x val)) (tailcall (sym h) x))))";
    let s_ty = "(air-module m (func h ((x i64)) -> (val) (block e ((x i64)) (= (z val) (h.const (i 0))) (ret z))) (func w ((x val)) -> (val) (block e ((x val)) (tailcall (sym h) x))))";
    let s_alc = "(air-module m (func h ((x val)) -> (val) (attrs (effects alloc)) (block e ((x val)) (= (p ptr) (l.alloc (i 24) (i 6152))) (= (v val) (l.tag p (i 1))) (ret v))) (func w ((x val)) -> (val) (attrs (effects alloc)) (block e ((x val)) (tailcall (sym h) x))))";
    let s_tc = "(air-module m (func h ((x val)) -> (val) (attrs (effects read)) (block e ((x val)) (= (hp i64) (l.tc.load (type i64) (sym hp))) (= (v val) (l.fix.word hp)) (ret v))) (func w ((x val)) -> (val) (attrs (effects read)) (block e ((x val)) (tailcall (sym h) x))))";
    let u_ct = xa_be_leaf_stc_mod_unify(s_ct, "w", cp1, "i64");
    let u_2c = xa_be_leaf_stc_mod_unify(s_2c, "w", cp1, "i64");
    let u_cu = xa_be_leaf_stc_mod_unify(s_cu, "w", vec![cons("x", "f64")], "f64");
    let u_lp = xa_be_leaf_stc_mod_unify(s_lp, "w", vec![cons("n", "i32")], "i64");
    let u_zr = xa_be_leaf_stc_mod_unify(s_zr, "w", cp1, "i64");
    let sp_ct = xa_be_leaf_stc_mod_splice(s_ct, "w");
    let sp_lp = xa_be_leaf_stc_mod_splice(s_lp, "w");
    let lp_orig = xa_be_leaf_st_fn(s_lp, "lp");
    let w_lp = xa_be_leaf_st_fn(s_lp, "w");
    let w_ct = xa_be_leaf_st_fn(s_ct, "w");
    vec![
        vec![
            "w4a2-sp-call-to-tailcall-tier1",
            xa_be_leaf_st_sum(u_ct),
            vec![vec!["tagged-61-signed"], vec!["i64"], 0]
        ],
        vec![
            "w4a2-sp-call-to-tailcall-post-code-kept",
            (if pairp(u_ct) { xa_be_leaf_st_has_op_p(nth(1, u_ct), "l.add", None) } else { None }),
            true
        ],
        vec![
            "w4a2-sp-two-calls-and-join-name-tier1",
            xa_be_leaf_st_sum(u_2c),
            vec![vec!["tagged-61-signed"], vec!["i64"], 0]
        ],
        vec!["w4a2-sp-call-u-f64-tier1", xa_be_leaf_st_sum(u_cu), vec![vec!["raw-f64"], vec!["f64"], 0]],
        vec![
            "w4a2-sp-self-loop-entry-tier1",
            xa_be_leaf_st_sum(u_lp),
            vec![vec!["raw-i32"], vec!["i64"], 0]
        ],
        vec![
            "w4a2-sp-zero-ret-pruned-tier2",
            xa_be_leaf_st_sum(u_zr),
            vec![vec!["tagged-61-signed"], vec!["i64"], 1]
        ],
        vec!["w4a2-sp-direct-rec-declines", xa_be_leaf_stc_mod_splice(s_rec, "w"), None],
        vec!["w4a2-sp-mutual-rec-declines", xa_be_leaf_stc_mod_splice(s_mut, "w"), None],
        vec!["w4a2-sp-unknown-callee-declines", xa_be_leaf_stc_mod_splice(s_unk, "w"), None],
        vec!["w4a2-sp-multi-value-declines", xa_be_leaf_stc_mod_splice(s_mv, "w"), None],
        vec!["w4a2-sp-ret-guard-declines", xa_be_leaf_stc_mod_splice(s_rg, "w"), None],
        vec!["w4a2-sp-cap-widening-declines", xa_be_leaf_stc_mod_splice(s_cap, "w"), None],
        vec!["w4a2-sp-eff-widening-declines", xa_be_leaf_stc_mod_splice(s_eff, "w"), None],
        vec!["w4a2-sp-priv-callee-declines", xa_be_leaf_stc_mod_splice(s_prv, "w"), None],
        vec!["w4a2-sp-type-mismatch-declines", xa_be_leaf_stc_mod_splice(s_ty, "w"), None],
        vec!["w4a2-sp-alloc-helper-declines", xa_be_leaf_stc_mod_unify(s_alc, "w", cp1, "i64"), None],
        vec!["w4a2-sp-tc-helper-declines", xa_be_leaf_stc_mod_unify(s_tc, "w", cp1, "i64"), None],
        vec![
            "w4a2-sp-oversize-diamond-declines",
            xa_be_leaf_stc_mod_splice(xa_be_leaf_fx_diamond_dag(0, ""), "w"),
            None
        ],
        vec![
            "w4a2-sp-verify-rejects-corrupt-edge-arg",
            (
                (!sp_lp.is_none()) &&
                (!(al_truthy(&(xa_be_leaf_sp_verify(
                    w_lp,
                    sp_lp,
                    vec![vec!["_li0_", lp_orig, "go", vec![vec![sym("var"), "n"], vec![sym("var"), "z0"]], None]]
                )))))
            ),
            true
        ],
        vec![
            "w4a2-sp-verify-rejects-wrong-cont",
            (
                (!sp_ct.is_none()) &&
                (!(al_truthy(&(xa_be_leaf_sp_verify(
                    w_ct,
                    sp_ct,
                    vec![vec!["_li1_", xa_be_leaf_st_fn(s_ct, "a"), "e", vec![vec![sym("var"), "x"]], None]]
                )))))
            ),
            true
        ]
    ]
}

/// Fixture for Sol-H1: `v = l.fix.word(k)`, `w = l.val.bits(v)`, `(br (l.eq w cmp-val) bt bf)` returning 1 or 0.
pub fn xa_be_leaf_fx_fixw(k: Val, cmp_val: Val, attr_s: Val) -> Val {
    concat("(air-module m (func f ((x val)) -> (val)", " (block entry ((x val)) (= (v val) (l.fix.word (i ", k.to_string(), "))", attr_s, ")", "  (= (w i64) (l.val.bits v)) (= (c b1) (l.eq w (i ", cmp_val.to_string(), "))) (br c bt bf))", " (block bt () (= (r1 val) (h.const (i 1))) (ret r1))", " (block bf () (= (r0 val) (h.const (i 0))) (ret r0))))")
}

/// Variable `l.fix.word` counterpart of Sol-H1: `k = l.add 0 val`, `v = l.fix.word(k)`, branch on `w == cmp-val`.
pub fn xa_be_leaf_fx_fixw_var(k: Val, cmp_val: Val) -> Val {
    concat("(air-module m (func f ((x val)) -> (val)", " (block entry ((x val)) (= (k i64) (l.add (i 0) (i ", k.to_string(), "))) (= (v val) (l.fix.word k))", "  (= (w i64) (l.val.bits v)) (= (c b1) (l.eq w (i ", cmp_val.to_string(), "))) (br c bt bf))", " (block bt () (= (r1 val) (h.const (i 1))) (ret r1))", " (block bf () (= (r0 val) (h.const (i 0))) (ret r0))))")
}

/// Extract the single returned `(imm-i n)` integer of a constant-returning unified clone, or 'bad.
pub fn xa_be_leaf_stc_ret_imm(u: Val) -> Val {
    if u.is_none() {
        sym("bad")
    } else {
        let f = nth(1, u);
        let blks = xa_air_fn_blocks(f);
        xa_be_leaf_stc_ret_imm_b(blks, 0, xa_air_v_nblks(blks), None)
    }
}

pub fn xa_be_leaf_stc_ret_imm_b(blks: Val, b: Val, nb: Val, found: Val) -> Val {
    if (b >= nb) {
        if found.is_none() {
            sym("bad")
        } else {
            head(found)
        }
    } else {
        let tm = xa_air_blk_term(xa_air_v_blk_at(blks, b));
        let op = xa_air_term_op(tm).to_string();
        let as_ = xa_air_term_args(tm);
        if (op == "ret") {
            if (found.is_none() && pairp(as_) && pairp(head(as_)) && al_eq(head(head(as_)), sym("imm-i"))) {
                xa_be_leaf_stc_ret_imm_b(blks, al_wrap((b + 1)), nb, vec![nth(1, head(as_))])
            } else {
                sym("bad")
            }
        } else {
            xa_be_leaf_stc_ret_imm_b(blks, al_wrap((b + 1)), nb, found)
        }
    }
}

/// Build a caller calling non-returning `tr` followed by `n` unreachable calls to identity helper `id` (Sol-M1).
pub fn xa_be_leaf_fx_dead_calls(n: Val) -> Val {
    concat("(air-module m", " (func tr ((x val)) -> (val) (attrs (effects trap noreturn)) (block e ((x val)) (trap (sym type))))", " (func id ((x val)) -> (val) (block e ((x val)) (ret x)))", " (func w ((x val)) -> (val) (attrs (effects trap noreturn))", "  (block e ((x val)) (= (y0 val) (call (sym tr) x))", xa_be_leaf_fx_dead_calls_loop(1, n, ""), " (ret y", n.to_string(), "))))")
}

pub fn xa_be_leaf_fx_dead_calls_loop(i: Val, n: Val, acc: Val) -> Val {
    if (i > n) {
        acc
    } else {
        xa_be_leaf_fx_dead_calls_loop(al_wrap((i + 1)), n, concat(acc, " (= (y", i.to_string(), " val) (call (sym id) y", (al_wrap((i - 1))).to_string(), "))"))
    }
}

/// Round-2 regression cases: Sol-H1 (immediate & variable `l.fix.word` + unaligned `val` IVs), Sol-H2 (deleted
/// reachable call path & clone-body mutations rejected by `xa-be-leaf-sp-verify`), and Sol-M1 (unreachable `ret`
/// in trap-only callee and 50 unreachable calls after non-returning call).
pub fn xa_be_leaf_stc_w4a2_r2_cases() -> Val {
    let cp1 = vec![cons("x", "i64")];
    let iv_unaligned = xa_be_leaf_st_an(
        concat("(air-module m (func f ((n val)) -> (val)", " (block entry ((n val)) (= (z val) (h.const (i 2))) (jump hd z))", " (block hd ((x val)) (= (w i64) (l.val.bits x)) (= (c b1) (l.gt w (i 5))) (br c body done))", " (block body () (= (w2 i64) (l.sub w (i 1))) (= (x2 val) (l.fix.word w2)) (jump hd x2))", " (block done () (ret x))))"),
        vec![cons("n", "tagged-61-signed")]
    );
    let iv_nonz = xa_be_leaf_st_an(
        concat("(air-module m (func f ((n val)) -> (val)", " (block entry ((n val)) (= (z val) (h.const nil)) (jump hd z))", " (block hd ((x val)) (= (w i64) (l.val.bits x)) (= (c b1) (l.lt w (i 80))) (br c body done))", " (block body () (= (w2 i64) (l.add w (i 8))) (= (x2 val) (l.fix.word w2)) (jump hd x2))", " (block done () (ret x))))"),
        vec![cons("n", "tagged-61-signed")]
    );
    let an_forged = xa_be_leaf_st_an(xa_be_leaf_fx_fixw(7, 7, " (attr tag0 t)"), vec![cons("x", "tagged-61-signed")]);
    let f_forged_ret = "(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (= (v val) (l.fix.word (i 7)) (attr tag0 t)) (ret v))))";
    let s_lp = concat("(air-module m", " (func lp ((i val) (n val)) -> (val) (attrs (effects div))", "  (block entry ((i val) (n val)) (= (wi i64) (l.val.bits i)) (= (wn i64) (l.val.bits n))", "   (= (c b1) (l.ge wi wn)) (br c done step))", "  (block step () (= (wi2 i64) (l.add wi (i 8))) (= (i2 val) (l.fix.word wi2)) (jump entry i2 n))", "  (block done () (ret i)))", " (func w ((n val)) -> (val) (attrs (effects div))", "  (block entry ((n val)) (= (wn i64) (l.val.bits n)) (= (ok b1) (l.ule wn (i 800))) (br ok go bad))", "  (block bad () (= (z val) (h.const (i 0))) (ret z))", "  (block go () (= (z0 val) (h.const (i 0))) (tailcall (sym lp) z0 n))))");
    let w_lp = xa_be_leaf_st_fn(s_lp, "w");
    let lp_orig = xa_be_leaf_st_fn(s_lp, "lp");
    let sp_lp = xa_be_leaf_stc_mod_splice(s_lp, "w");
    let rec_lp = vec![vec!["_li0_", lp_orig, "go", vec![vec![sym("var"), "z0"], vec![sym("var"), "n"]], None]];
    let w_del = xa_be_leaf_st_fn(
        "(air-module m (func w ((n val)) -> (val) (attrs (effects div)) (block entry ((n val)) (ret n))))",
        "w"
    );
    let sp_lp_bad_inst = xa_be_leaf_stc_mod_splice(xa_be_leaf_st_mut(s_lp, "(l.add wi (i 8))", "(l.add wi (i 16))"), "w");
    let s_deadret = concat("(air-module m", " (func tr ((x val)) -> (val) (attrs (effects trap noreturn))", "  (block e ((x val)) (trap (sym type))) (block dead () (ret x)))", " (func w ((x val)) -> (val) (attrs (effects trap noreturn))", "  (block e ((x val)) (= (y val) (call (sym tr) x)) (ret y))))");
    let sp_dr = xa_be_leaf_stc_mod_splice(s_deadret, "w");
    let sp_50 = xa_be_leaf_stc_mod_splice(xa_be_leaf_fx_dead_calls(50), "w");
    let s_unreach = concat("(air-module m", " (func rec ((x val)) -> (val) (block e ((x val)) (tailcall (sym rec) x)))", " (func w ((x val)) -> (val)", "  (block e ((x val)) (jump ok x)) (block ok ((v val)) (ret v))", "  (block dead () (= (y val) (call (sym rec) x)) (ret y))))");
    let sp_ur = xa_be_leaf_stc_mod_splice(s_unreach, "w");
    vec![
        vec![
            "r2-sol-h1-fixw-imm-7-eq-7-returns-0",
            xa_be_leaf_stc_ret_imm(xa_be_leaf_st_unify(xa_be_leaf_fx_fixw(7, 7, ""), cp1, "i64")),
            0
        ],
        vec![
            "r2-sol-h1-fixw-imm-7-eq-0-returns-1",
            xa_be_leaf_stc_ret_imm(xa_be_leaf_st_unify(xa_be_leaf_fx_fixw(7, 0, ""), cp1, "i64")),
            1
        ],
        vec![
            "r2-sol-h1-fixw-imm-13-eq-8-returns-1",
            xa_be_leaf_stc_ret_imm(xa_be_leaf_st_unify(xa_be_leaf_fx_fixw(13, 8, ""), cp1, "i64")),
            1
        ],
        vec![
            "r2-sol-h1-fixw-imm-neg1-eq-neg1-returns-0",
            xa_be_leaf_stc_ret_imm(xa_be_leaf_st_unify(xa_be_leaf_fx_fixw(-1, -1, ""), cp1, "i64")),
            0
        ],
        vec![
            "r2-sol-h1-fixw-imm-neg1-eq-neg8-returns-1",
            xa_be_leaf_stc_ret_imm(xa_be_leaf_st_unify(xa_be_leaf_fx_fixw(-1, -8, ""), cp1, "i64")),
            1
        ],
        vec![
            "r2-sol-h1-fixw-imm-16-aligned-returns-1",
            xa_be_leaf_stc_ret_imm(xa_be_leaf_st_unify(xa_be_leaf_fx_fixw(16, 16, ""), cp1, "i64")),
            1
        ],
        vec![
            "r2-sol-h1-fixw-imm-neg16-aligned-returns-1",
            xa_be_leaf_stc_ret_imm(xa_be_leaf_st_unify(xa_be_leaf_fx_fixw(-16, -16, ""), cp1, "i64")),
            1
        ],
        vec![
            "r2-sol-h1-fixw-var-7-eq-7-returns-0",
            xa_be_leaf_stc_ret_imm(xa_be_leaf_st_unify(xa_be_leaf_fx_fixw_var(7, 7), cp1, "i64")),
            0
        ],
        vec![
            "r2-sol-h1-fixw-var-7-eq-0-returns-1",
            xa_be_leaf_stc_ret_imm(xa_be_leaf_st_unify(xa_be_leaf_fx_fixw_var(7, 0), cp1, "i64")),
            1
        ],
        vec![
            "r2-sol-h1-fixw-forged-tag0-no-fold",
            xa_be_leaf_iv_decision(an_forged, xa_be_leaf_iv_bidx(an_forged, "entry")),
            None
        ],
        vec!["r2-sol-h1-fixw-forged-tag0-declines", xa_be_leaf_st_unify(f_forged_ret, cp1, "i64"), None],
        vec![
            "r2-sol-h1-val-iv-unaligned-lsub-widens",
            nth(0, xa_be_leaf_st_av(iv_unaligned, "done", "x")),
            xa_be_leaf_iv_smin()
        ],
        vec![
            "r2-sol-h1-val-iv-nonz-entry-widens",
            nth(0, xa_be_leaf_st_av(iv_nonz, "hd", "x")),
            xa_be_leaf_iv_smin()
        ],
        vec![
            "r2-sol-h2-sp-verify-good-accepts",
            (if (!sp_lp.is_none()) { xa_be_leaf_sp_verify(w_lp, sp_lp, rec_lp) } else { None }),
            true
        ],
        vec![
            "r2-sol-h2-sp-verify-rejects-deleted-call-path",
            if al_truthy(&(xa_be_leaf_ub_verify_air_p(w_del, None))) {
                (!(al_truthy(&(xa_be_leaf_sp_verify(w_lp, w_del, rec_lp)))))
            } else {
                None
            },
            true
        ],
        vec![
            "r2-sol-h2-sp-verify-rejects-mutated-clone-inst",
            (!(al_truthy(&(xa_be_leaf_sp_verify(w_lp, sp_lp_bad_inst, rec_lp))))),
            true
        ],
        vec![
            "r2-sol-m1-dead-ret-callee-2blks",
            if (!sp_dr.is_none()) {
                if (xa_air_v_nblks(xa_air_fn_blocks(sp_dr)) == 2) {
                    xa_be_leaf_ub_verify_air_p(sp_dr, None)
                } else {
                    None
                }
            } else {
                None
            },
            true
        ],
        vec![
            "r2-sol-m1-50-dead-calls-after-noret-2blks",
            if (!sp_50.is_none()) {
                if (xa_air_v_nblks(xa_air_fn_blocks(sp_50)) == 2) {
                    xa_be_leaf_ub_verify_air_p(sp_50, None)
                } else {
                    None
                }
            } else {
                None
            },
            true
        ],
        vec![
            "r2-sol-m1-unreach-caller-blk-pruned",
            (
                (!sp_ur.is_none()) &&
                (
                    (xa_air_v_nblks(xa_air_fn_blocks(sp_ur)) == 2) &&
                    (!al_truthy(&(xa_be_leaf_fn_has_calls_p(sp_ur))))
                )
            ),
            true
        ]
    ]
}

/// Live multi-target Sol-H1 parity object writer (x86-64 / AArch64): compiles Sol-H1's exact AIR-L fixtures through
/// the real leaf drivers into ELF object `path` exposing `xa_lf_fast_fw_{pos7,neg1,al16,var7}`. Returns t or nil.
// !caps: (!fs)
pub fn xa_be_leaf_st_write_fixw(isa: Val, path: Val) -> Val {
    let c1 = xa_be_leaf_stc_fixw_fast(isa, "fw_pos7", xa_be_leaf_fx_fixw(7, 7, ""));
    let c2 = xa_be_leaf_stc_fixw_fast(isa, "fw_neg1", xa_be_leaf_fx_fixw(-1, -8, ""));
    let c3 = xa_be_leaf_stc_fixw_fast(isa, "fw_al16", xa_be_leaf_fx_fixw(16, 16, ""));
    let c4 = xa_be_leaf_stc_fixw_fast(isa, "fw_var7", xa_be_leaf_fx_fixw_var(7, 7));
    if (c1.is_none() || c2.is_none() || c3.is_none() || c4.is_none()) {
        None
    } else {
        let code = xa_append_fast(c1, xa_append_fast(c2, xa_append_fast(c3, c4)));
        let globs = vec!["xa_lf_fast_fw_pos7", "xa_lf_fast_fw_neg1", "xa_lf_fast_fw_al16", "xa_lf_fast_fw_var7"];
        let b = if (isa == "x86-64") {
            xa_emit_x64_obj_bundle(code, None, 0, globs, None, None)
        } else {
            xa_be_a64_emit_obj_bundle(code, None, 0, globs, None, xa_tgt_lookup("aarch64-linux"), None)
        };
        write_file(path, xa_obj_elf_emit(b));
        true
    }
}

pub fn xa_be_leaf_stc_fixw_fast(isa: Val, c_sym: Val, src: Val) -> Val {
    let f = xa_be_leaf_st_fn(src, "f");
    let d = xa_ffi_mk_export(c_sym, "f", vec![cons("x", "i64")], "i64");
    let idx = map_put(HashMap::new(), "f", vec![f]);
    let cl = if (isa == "x86-64") {
        xa_be_x64_leaf_u_try(d, "f", idx, xa_tgt_lookup("x86-64-linux"))
    } else {
        xa_be_a64_leaf_u_try(d, "f", idx)
    };
    if ((!cl.is_none()) && (cl[3] == 1)) {
        cl[1]
    } else {
        None
    }
}

/// Qualify interior-fill ELF fixture emitter (Sol-M2 + Opus-L1): builds a minimal valid Tier-1 ELF object with an
/// explicit interior alignment fill (aligned, misaligned, or trailing unreachable run) on AArch64 or x86-64.
// !caps: (!fs)
pub fn xa_be_leaf_st_write_fill(kind: Val, path: Val) -> Val {
    let nop = 3573751839;
    let ret = 3596551104;
    let b4 = 335544321;
    let mov1 = 3531604000;
    let spec = (if (kind == "a64-ok") { vec![
        "aarch64",
        xa_be_leaf_stc_a64_words(vec![b4, 3019899104, ret, nop, nop, nop, nop, nop, mov1, ret, ret]),
        4,
        36,
        40,
        4
    ] } else { (if (kind == "a64-mis") { vec![
        "aarch64",
        xa_be_leaf_stc_a64_words(vec![b4, 3019899072, ret, nop, nop, nop, nop, mov1, ret, ret]),
        4,
        32,
        36,
        4
    ] } else { (if (kind == "a64-trail") { vec!["aarch64", xa_be_leaf_stc_a64_words(vec![b4, mov1, ret, nop, ret, ret]), 4, 16, 20, 4] } else { (if (kind == "x64-ok") { vec![
        "x86-64",
        xa_dwc_bytes(reverse(vec![235, 0, 72, 133, 255, 116, 9, 195, 15, 31, 132, 0, 0, 0, 0, 0, 144, 195, 195])),
        2,
        16,
        18,
        1
    ] } else { (if (kind == "x64-mis") { vec![
        "x86-64",
        xa_dwc_bytes(reverse(vec![235, 0, 72, 133, 255, 116, 7, 195, 102, 15, 31, 68, 0, 0, 144, 195, 195])),
        2,
        14,
        16,
        1
    ] } else { (if (kind == "x64-trail") { vec!["x86-64", xa_dwc_bytes(reverse(vec![235, 0, 195, 144, 195, 195])), 2, 3, 5, 1] } else { panic!("{}", concat("xa-be-leaf-st-write-fill: unknown kind ", kind)) }) }) }) }) }) });
    let arch = nth(0, spec);
    let tb = nth(1, spec);
    let clen = nth(2, spec);
    let flen = nth(3, spec);
    let soff = nth(4, spec);
    let slen = nth(5, spec);
    let locs = vec![
        xa_obj_mk_sym("xa_lf_fast_f", sym("text"), clen, flen, sym("func")),
        xa_obj_mk_sym("xa_lf_slow_f", sym("text"), soff, slen, sym("func"))
    ];
    let globs = vec![xa_obj_mk_sym("f", sym("text"), 0, clen, sym("func"))];
    let b0 = xa_obj_mk_bundle(arch, "linux", "elf64", true, "", 0, 0, tb, None, 0, None, None, locs, globs, None);
    let b1 = xa_be_leaf_gm_set(
        b0,
        xa_be_leaf_gm_encode(vec![vec!["f", 1, 0, clen, clen, flen, soff, slen]]),
        None
    );
    write_file(path, xa_obj_elf_emit(b1));
    true
}

/// `csh` (`(l.shl phi 3)` header compare) positive + wrap-attack negative regressions (rule (f) / (g) after R733).
pub fn xa_be_leaf_stc_csh_cases() -> Val {
    let sd = vec![cons("n", "tagged-61-signed")];
    let an_inc = xa_be_leaf_st_an(
        concat("(air-module m (func f ((n val)) -> (val)", " (block entry ((n val)) (jump hd (i 0) (i 0)))", " (block hd ((i i64) (q i64)) (= (s i64) (l.shl i (i 3))) (= (c b1) (l.ge s (i 56))) (br c done body))", " (block body () (= (a i64) (l.add s (i 8))) (= (i2 i64) (l.sar a (i 3))) (= (q2 i64) (l.add q (i 32))) (jump hd i2 q2))", " (block done () (ret n))))"),
        sd
    );
    let an_dec = xa_be_leaf_st_an(
        concat("(air-module m (func f ((n val)) -> (val)", " (block entry ((n val)) (jump hd (i 10)))", " (block hd ((i i64)) (= (s i64) (l.shl i (i 3))) (= (c b1) (l.le s (i 1))) (br c done body))", " (block body () (= (i2 i64) (l.sub i (i 1))) (jump hd i2))", " (block done () (ret n))))"),
        sd
    );
    let an_sym = xa_be_leaf_st_an(
        concat("(air-module m (func f ((n val)) -> (val)", " (block entry ((n val)) (jump hd (i 56) (i 0)))", " (block hd ((b i64) (i i64)) (= (s i64) (l.shl i (i 3))) (= (c b1) (l.le b s)) (br c done body))", " (block body () (= (i2 i64) (l.add i (i 1))) (jump hd b i2))", " (block done () (ret n))))"),
        sd
    );
    let an_zt = xa_be_leaf_st_an(
        concat("(air-module m (func f ((n val)) -> (val)", " (block entry ((n val)) (jump hd (i 10)))", " (block hd ((i i64)) (= (s i64) (l.shl i (i 3))) (= (c b1) (l.ge s (i 56))) (br c done body))", " (block body () (= (i2 i64) (l.add i (i 1))) (jump hd i2))", " (block done () (ret n))))"),
        sd
    );
    let an_w1 = xa_be_leaf_st_an(
        concat("(air-module m (func f ((n val)) -> (val)", " (block entry ((n val)) (jump hd (i 1152921504606846976)))", " (block hd ((i i64)) (= (s i64) (l.shl i (i 3))) (= (c b1) (l.lt s (i 0))) (br c body done))", " (block body () (= (i2 i64) (l.add i (i 1))) (jump hd i2))", " (block done () (ret n))))"),
        sd
    );
    let an_w2 = xa_be_leaf_st_an(
        concat("(air-module m (func f ((n val)) -> (val)", " (block entry ((n val)) (jump hd (i 0)))", " (block hd ((i i64)) (= (s i64) (l.shl i (i 3))) (= (c b1) (l.lt s (i 9223372036854775807))) (br c body done))", " (block body () (= (i2 i64) (l.add i (i 1))) (jump hd i2))", " (block done () (ret n))))"),
        sd
    );
    let an_w3 = xa_be_leaf_st_an(
        concat("(air-module m (func f ((n val)) -> (val)", " (block entry ((n val)) (jump hd (i 0)))", " (block hd ((i i64)) (= (s i64) (l.shl i (i 3))) (= (c b1) (l.ge s (i -9223372036854775808))) (br c body done))", " (block body () (= (i2 i64) (l.sub i (i 1))) (jump hd i2))", " (block done () (ret n))))"),
        sd
    );
    vec![
        vec!["w4a2-csh-inc-uiv2-body-i-0-6", xa_be_leaf_st_av(an_inc, "body", "i"), vec![0, 6, None]],
        vec!["w4a2-csh-inc-lockstep-q-0-192", xa_be_leaf_st_av(an_inc, "body", "q"), vec![0, 192, true]],
        vec!["w4a2-csh-dec-nonmult8-body-i-1-10", xa_be_leaf_st_av(an_dec, "body", "i"), vec![1, 10, None]],
        vec!["w4a2-csh-sym-passthrough-body-i-0-6", xa_be_leaf_st_av(an_sym, "body", "i"), vec![0, 6, None]],
        vec![
            "w4a2-csh-zero-trip-safe-folds",
            xa_be_leaf_iv_decision(an_zt, xa_be_leaf_iv_bidx(an_zt, "hd")),
            sym("true")
        ],
        vec![
            "w4a2-csh-zero-trip-wrap-2p60-no-fold",
            xa_be_leaf_iv_decision(an_w1, xa_be_leaf_iv_bidx(an_w1, "hd")),
            None
        ],
        vec![
            "w4a2-csh-inc-wrap-smax-widens",
            nth(1, xa_be_leaf_st_av(an_w2, "hd", "i")),
            xa_be_leaf_iv_smax()
        ],
        vec![
            "w4a2-csh-dec-wrap-smin-widens",
            nth(0, xa_be_leaf_st_av(an_w3, "hd", "i")),
            xa_be_leaf_iv_smin()
        ]
    ]
}

/// Wave 4A-3 classifier, signature-gate, and `xa-be-x64-load-tier2-params` emitted `r11`-pair self-tests (Section 3.5, 3.8, Test #10).
pub fn xa_be_leaf_stc_w4a3_cls_cases() -> Val {
    let td_lin = xa_tgt_lookup("x86-64-linux");
    let td_w64 = xa_tgt_lookup("x86-64-pc-windows-msvc");
    let td_a64 = xa_tgt_lookup("aarch64-linux");
    let td_mac = xa_tgt_lookup("aarch64-apple-darwin");
    let p8f = vec![
        cons("a", "f64"),
        cons("b", "f64"),
        cons("c", "f64"),
        cons("d", "f64"),
        cons("e", "f64"),
        cons("f", "f64"),
        cons("g", "f64"),
        cons("h", "f64")
    ];
    let p10i = vec![
        cons("a", "i64"),
        cons("b", "i64"),
        cons("c", "i64"),
        cons("d", "i64"),
        cons("e", "i64"),
        cons("f", "i64"),
        cons("g", "i64"),
        cons("h", "i64"),
        cons("i", "bool"),
        cons("j", "i32")
    ];
    let p16i = xa_append_fast(
        p10i,
        vec![
            cons("k", "i64"),
            cons("l", "i64"),
            cons("m", "i64"),
            cons("n", "i64"),
            cons("o", "i64"),
            cons("p", "i64")
        ]
    );
    let p17i = cons(cons("q", "i64"), p16i);
    let cw64 = xa_ffi_classify_args(p8f, td_w64, 0);
    let ca64 = xa_be_a64_classify_args(p10i, td_a64, 0);
    let cmac = xa_be_a64_classify_args(p10i, td_mac, 0);
    let fr_t2 = {
        let f = xa_air_list_to_vec(xa_be_leaf_st_rep(None, 29, None));
        map_put(f, 9, map_put(HashMap::new(), 0, -24))
    };
    let t2_st = xa_be_x64_load_tier2_params(vec![cons(4, vec![sym("raw-slot"), 0])], fr_t2, vec![None, None, None]);
    let t2_ins = reverse(head(t2_st));
    let t2_body = xa_air_list_to_vec(
        xa_append_fast(
            vec![vec![0, ".L0"]],
            xa_append_fast(t2_ins, vec![vec![28, 7, 7], vec![5, "e", ".Lb"], vec![21]])
        )
    );
    let t2_desc = vec![vec![48, "raw-f64", 8, cons(sym("mem"), -24)]];
    vec![
        vec!["w4a3-sig-10-sysv-ok", xa_be_x64_leaf_u_sig_p(p10i, "i64", None), true],
        vec!["w4a3-sig-10-win64-ok", xa_be_x64_leaf_u_sig_p(p10i, "i64", true), true],
        vec!["w4a3-sig-10-a64-ok", xa_be_a64_leaf_u_sig_p(p10i, "i64"), true],
        vec!["w4a3-sig-16-sysv-ok", xa_be_x64_leaf_u_sig_p(p16i, "i64", None), true],
        vec!["w4a3-sig-16-win64-ok", xa_be_x64_leaf_u_sig_p(p16i, "i64", true), true],
        vec!["w4a3-sig-16-a64-ok", xa_be_a64_leaf_u_sig_p(p16i, "i64"), true],
        vec!["w4a3-sig-17-sysv-reject", xa_be_x64_leaf_u_sig_p(p17i, "i64", None), None],
        vec!["w4a3-sig-17-win64-reject", xa_be_x64_leaf_u_sig_p(p17i, "i64", true), None],
        vec!["w4a3-sig-17-a64-reject", xa_be_a64_leaf_u_sig_p(p17i, "i64"), None],
        vec![
            "w4a3-win64-sum8-slots",
            vec![nth(2, nth(4, cw64)), nth(2, nth(5, cw64)), nth(2, nth(6, cw64)), nth(2, nth(7, cw64))],
            vec![32, 40, 48, 56]
        ],
        vec![
            "w4a3-win64-sum8-arg-regs-only4",
            xa_be_x64_leaf_arg_regs_cls(cw64, true, None),
            vec![cons(sym("f"), 0), cons(sym("f"), 1), cons(sym("f"), 2), cons(sym("f"), 3)]
        ],
        vec!["w4a3-linux-a64-stack-slots", vec![nth(2, nth(8, ca64)), nth(2, nth(9, ca64))], vec![0, 8]],
        vec![
            "w4a3-apple-a64-packed-slots",
            vec![nth(2, nth(8, cmac)), nth(3, nth(8, cmac)), nth(2, nth(9, cmac)), nth(3, nth(9, cmac))],
            vec![0, 1, 4, 4]
        ],
        vec!["w4a3-load-tier2-params-emits-r11-pair", t2_ins, vec![vec![2, 11, 5, 48], vec![3, 5, -24, 11]]],
        vec![
            "w4a3-load-tier2-params-pair-passes-mir-prefix",
            xa_be_leaf_prefix_ok_ex_p(t2_body, "x86-64", ".Lb", t2_desc, -32, -16, None),
            true
        ],
        vec![
            "w4a3-frameless-desc-with-stack-rejected",
            xa_be_leaf_desc_ok_p(xa_be_leaf_mk_desc("x86-64", "sysv", None, true, None, 0, None), 2),
            None
        ]
    ]
}

/// Helper: run `xa-be-leaf-prefix-ok-ex-p` on instruction list xs with explicit caller-stack descriptor and bounds.
pub fn xa_be_leaf_stc_stk_ok(xs: Val, isa: Val, bail: Val, desc: Val, flo: Val, fhi: Val, w64: Val) -> Val {
    xa_be_leaf_prefix_ok_ex_p(xa_air_list_to_vec(xs), isa, bail, desc, flo, fhi, w64)
}

/// Wave 4A-3 Section 3.5 caller-stack MIR prefix exception positives & adversarial negatives (Test #10).
pub fn xa_be_leaf_stc_w4a3_mir_cases() -> Val {
    let d_all = vec![
        vec![16, "tagged-61-signed", 8, cons(sym("gpr"), 0)],
        vec![24, "tagged-60-unsigned", 8, cons(sym("gpr"), 10)],
        vec![32, "raw-i32", 4, cons(sym("gpr"), 8)],
        vec![40, "raw-u32", 4, cons(sym("gpr"), 9)],
        vec![48, "raw-bool", 1, cons(sym("gpr"), 7)],
        vec![56, "raw-f64", 8, cons(sym("fpr"), 4)]
    ];
    let d_k2 = vec![vec![64, "raw-f64", 8, cons(sym("mem"), -104)], vec![72, "raw-f64", 8, cons(sym("mem"), -112)]];
    let d_i32 = vec![vec![16, "raw-i32", 4, cons(sym("gpr"), 0)]];
    let d_a64 = vec![
        vec![16, "raw-bool", 1, cons(sym("gpr"), 8)],
        vec![17, "raw-bool", 1, cons(sym("gpr"), 9)],
        vec![20, "raw-i32", 4, cons(sym("gpr"), 10)],
        vec![24, "tagged-60-unsigned", 8, cons(sym("gpr"), 11)],
        vec![32, "raw-f64", 8, cons(sym("fpr"), 4)],
        vec![40, "raw-f64", 8, cons(sym("mem"), -48)]
    ];
    vec![
        vec![
            "w4a3-x64-all-tags-t2-prefix-ok",
            xa_be_leaf_stc_stk_ok(vec![
                vec![0, ".L0"],
                vec![2, 0, 5, 16],
                vec![34, 0, 3],
                vec![2, 10, 5, 24],
                vec![34, 10, 3],
                vec![135, 11, 5, 32],
                vec![145, 32, 8, 11],
                vec![34, 8, 3],
                vec![135, 9, 5, 40],
                vec![34, 9, 3],
                vec![38, 7, 5, 48],
                vec![95, 4, 5, 56],
                vec![28, 7, 7],
                vec![5, "e", ".Lb"],
                vec![86, 0, 4],
                vec![21]
            ], "x86-64", ".Lb", d_all, -64, 0, None),
            true
        ],
        vec![
            "w4a3-x64-k2-n96-two-spilled-f64-r11-pairs-ok",
            xa_be_leaf_stc_stk_ok(vec![
                vec![0, ".L0"],
                vec![2, 11, 5, 64],
                vec![3, 5, -104, 11],
                vec![2, 11, 5, 72],
                vec![3, 5, -112, 11],
                vec![28, 7, 7],
                vec![5, "e", ".Lb"],
                vec![95, 0, 5, -112],
                vec![21]
            ], "x86-64", ".Lb", d_k2, -112, -16, None),
            true
        ],
        vec![
            "w4a3-a64-apple-packed-t2-prefix-ok",
            xa_be_leaf_stc_stk_ok(vec![
                vec![sym("lbl"), ".L0"],
                vec![sym("ldr-b"), 8, 29, 16],
                vec![sym("ldr-b"), 9, 29, 17],
                vec![sym("ldrsw-x"), 10, 29, 20],
                vec![sym("ldr-x"), 11, 29, 24],
                vec![sym("ldr-d"), 4, 29, 32],
                vec![sym("ldr-x"), 16, 29, 40],
                vec![sym("stur-x"), 16, 29, -48],
                vec![sym("cbz"), 0, ".Lb"],
                vec![sym("fadd-d"), 0, 0, 4],
                vec![sym("ret")]
            ], "aarch64", ".Lb", d_a64, -64, -16, None),
            true
        ],
        vec![
            "w4a3-neg-x64-write-caller-stack-gpr",
            xa_be_leaf_stc_stk_ok(vec![vec![0, ".L0"], vec![3, 5, 16, 0], vec![21]], "x86-64", None, d_all, -64, 0, None),
            None
        ],
        vec![
            "w4a3-neg-x64-write-caller-stack-xmm",
            xa_be_leaf_stc_stk_ok(vec![vec![0, ".L0"], vec![96, 5, 56, 4], vec![21]], "x86-64", None, d_all, -64, 0, None),
            None
        ],
        vec![
            "w4a3-neg-a64-write-caller-stack",
            xa_be_leaf_stc_stk_ok(vec![vec![sym("lbl"), ".L0"], vec![sym("str-x"), 0, 29, 24], vec![sym("ret")]], "aarch64", None, d_a64, -64, -16, None),
            None
        ],
        vec![
            "w4a3-neg-x64-load-retaddr-rbp8",
            xa_be_leaf_stc_stk_ok(vec![vec![0, ".L0"], vec![2, 0, 5, 8], vec![21]], "x86-64", None, d_all, -64, 0, None),
            None
        ],
        vec![
            "w4a3-neg-x64-load-saved-rbp0",
            xa_be_leaf_stc_stk_ok(vec![vec![0, ".L0"], vec![2, 0, 5, 0], vec![21]], "x86-64", None, d_all, -64, 0, None),
            None
        ],
        vec![
            "w4a3-neg-x64-load-undeclared-rbp80",
            xa_be_leaf_stc_stk_ok(vec![vec![0, ".L0"], vec![2, 0, 5, 80], vec![21]], "x86-64", None, d_all, -64, 0, None),
            None
        ],
        vec![
            "w4a3-neg-a64-load-saved-lr-x29-8",
            xa_be_leaf_stc_stk_ok(vec![vec![sym("lbl"), ".L0"], vec![sym("ldr-x"), 0, 29, 8], vec![sym("ret")]], "aarch64", None, d_a64, -64, -16, None),
            None
        ],
        vec![
            "w4a3-neg-a64-unaligned-desc-4b",
            xa_be_leaf_stc_stk_ok(vec![vec![sym("lbl"), ".L0"], vec![sym("ldrsw-x"), 10, 29, 18], vec![sym("ret")]], "aarch64", None, vec![vec![18, "raw-i32", 4, cons(sym("gpr"), 10)]], -64, -16, None),
            None
        ],
        vec![
            "w4a3-neg-x64-wrong-width-8b-on-u32",
            xa_be_leaf_stc_stk_ok(vec![vec![0, ".L0"], vec![2, 9, 5, 40], vec![21]], "x86-64", None, d_all, -64, 0, None),
            None
        ],
        vec![
            "w4a3-neg-x64-wrong-width-8b-on-bool",
            xa_be_leaf_stc_stk_ok(vec![vec![0, ".L0"], vec![2, 7, 5, 48], vec![21]], "x86-64", None, d_all, -64, 0, None),
            None
        ],
        vec![
            "w4a3-neg-x64-wrong-width-4b-on-i64",
            xa_be_leaf_stc_stk_ok(vec![vec![0, ".L0"], vec![135, 0, 5, 16], vec![21]], "x86-64", None, d_all, -64, 0, None),
            None
        ],
        vec![
            "w4a3-neg-a64-wrong-width-ldrx-on-bool",
            xa_be_leaf_stc_stk_ok(vec![vec![sym("lbl"), ".L0"], vec![sym("ldr-x"), 8, 29, 16], vec![sym("ret")]], "aarch64", None, d_a64, -64, -16, None),
            None
        ],
        vec![
            "w4a3-neg-x64-load-after-store",
            xa_be_leaf_stc_stk_ok(vec![vec![0, ".L0"], vec![3, 7, 0, 6], vec![2, 0, 5, 16], vec![21]], "x86-64", ".Lb", d_all, -64, 0, None),
            None
        ],
        vec![
            "w4a3-neg-x64-load-after-fp",
            xa_be_leaf_stc_stk_ok(vec![vec![0, ".L0"], vec![86, 0, 1], vec![2, 0, 5, 16], vec![21]], "x86-64", None, d_all, -64, 0, None),
            None
        ],
        vec![
            "w4a3-neg-x64-load-after-branch-label",
            xa_be_leaf_stc_stk_ok(vec![
                vec![0, ".L0"],
                vec![28, 7, 7],
                vec![5, "e", ".L1"],
                vec![0, ".L1"],
                vec![2, 0, 5, 16],
                vec![21]
            ], "x86-64", None, d_all, -64, 0, None),
            None
        ],
        vec![
            "w4a3-neg-a64-load-after-store",
            xa_be_leaf_stc_stk_ok(vec![
                vec![sym("lbl"), ".L0"],
                vec![sym("str-x"), 0, 1, 0],
                vec![sym("ldr-x"), 11, 29, 24],
                vec![sym("ret")]
            ], "aarch64", ".Lb", d_a64, -64, -16, None),
            None
        ],
        vec![
            "w4a3-neg-i32-lone-mov-rm32",
            xa_be_leaf_stc_stk_ok(vec![vec![0, ".L0"], vec![135, 0, 5, 16], vec![34, 0, 3], vec![21]], "x86-64", None, d_i32, -64, 0, None),
            None
        ],
        vec![
            "w4a3-neg-i32-movsx-wrong-src",
            xa_be_leaf_stc_stk_ok(vec![vec![0, ".L0"], vec![135, 11, 5, 16], vec![145, 32, 0, 6], vec![21]], "x86-64", None, d_i32, -64, 0, None),
            None
        ],
        vec![
            "w4a3-neg-i32-movsx-width-16",
            xa_be_leaf_stc_stk_ok(vec![vec![0, ".L0"], vec![135, 11, 5, 16], vec![145, 16, 0, 11], vec![21]], "x86-64", None, d_i32, -64, 0, None),
            None
        ],
        vec![
            "w4a3-neg-i32-separated-pair",
            xa_be_leaf_stc_stk_ok(vec![vec![0, ".L0"], vec![135, 11, 5, 16], vec![1, 10, 6], vec![145, 32, 0, 11], vec![21]], "x86-64", None, d_i32, -64, 0, None),
            None
        ],
        vec![
            "w4a3-neg-i32-label-between-pair",
            xa_be_leaf_stc_stk_ok(vec![vec![0, ".L0"], vec![135, 11, 5, 16], vec![0, ".Lm"], vec![145, 32, 0, 11], vec![21]], "x86-64", None, d_i32, -64, 0, None),
            None
        ],
        vec![
            "w4a3-neg-i32-indexed-120",
            xa_be_leaf_stc_stk_ok(vec![vec![0, ".L0"], vec![120, 0, 5, 11, 16], vec![21]], "x86-64", None, d_i32, -64, 0, None),
            None
        ],
        vec![
            "w4a3-neg-i32-scratch-read-after-pair",
            xa_be_leaf_stc_stk_ok(vec![vec![0, ".L0"], vec![135, 11, 5, 16], vec![145, 32, 0, 11], vec![23, 0, 11], vec![21]], "x86-64", None, d_i32, -64, 0, None),
            None
        ],
        vec![
            "w4a3-neg-f64-store-wrong-arg-slot",
            xa_be_leaf_stc_stk_ok(vec![vec![0, ".L0"], vec![2, 11, 5, 64], vec![3, 5, -112, 11], vec![21]], "x86-64", ".Lb", d_k2, -112, -16, None),
            None
        ],
        vec![
            "w4a3-neg-f64-store-temp-slot",
            xa_be_leaf_stc_stk_ok(vec![vec![0, ".L0"], vec![2, 11, 5, 64], vec![3, 5, -24, 11], vec![21]], "x86-64", ".Lb", d_k2, -112, -16, None),
            None
        ],
        vec![
            "w4a3-neg-f64-store-cs-slot-8",
            xa_be_leaf_stc_stk_ok(vec![vec![0, ".L0"], vec![2, 11, 5, 64], vec![3, 5, -8, 11], vec![21]], "x86-64", ".Lb", vec![vec![64, "raw-f64", 8, cons(sym("mem"), -8)]], -112, -16, None),
            None
        ],
        vec![
            "w4a3-neg-f64-store-cs-slot-16",
            xa_be_leaf_stc_stk_ok(vec![vec![0, ".L0"], vec![2, 11, 5, 64], vec![3, 5, -16, 11], vec![21]], "x86-64", ".Lb", vec![vec![64, "raw-f64", 8, cons(sym("mem"), -16)]], -112, -16, None),
            None
        ],
        vec![
            "w4a3-neg-f64-store-below-alloc-120",
            xa_be_leaf_stc_stk_ok(vec![vec![0, ".L0"], vec![2, 11, 5, 72], vec![3, 5, -120, 11], vec![21]], "x86-64", ".Lb", vec![vec![72, "raw-f64", 8, cons(sym("mem"), -120)]], -112, -16, None),
            None
        ],
        vec![
            "w4a3-neg-f64-store-wrong-width-mr32",
            xa_be_leaf_stc_stk_ok(vec![vec![0, ".L0"], vec![2, 11, 5, 64], vec![136, 5, -104, 11], vec![21]], "x86-64", ".Lb", d_k2, -112, -16, None),
            None
        ],
        vec![
            "w4a3-neg-f64-wrong-scratch-r10",
            xa_be_leaf_stc_stk_ok(vec![vec![0, ".L0"], vec![2, 10, 5, 64], vec![3, 5, -104, 10], vec![21]], "x86-64", ".Lb", d_k2, -112, -16, None),
            None
        ],
        vec![
            "w4a3-neg-f64-separated-pair",
            xa_be_leaf_stc_stk_ok(vec![vec![0, ".L0"], vec![2, 11, 5, 64], vec![1, 10, 7], vec![3, 5, -104, 11], vec![21]], "x86-64", ".Lb", d_k2, -112, -16, None),
            None
        ],
        vec![
            "w4a3-neg-f64-jump-lands-on-store",
            xa_be_leaf_stc_stk_ok(vec![vec![0, ".L0"], vec![2, 11, 5, 64], vec![0, ".Ls"], vec![3, 5, -104, 11], vec![21]], "x86-64", ".Lb", d_k2, -112, -16, None),
            None
        ],
        vec![
            "w4a3-neg-f64-r11-read-after-store",
            xa_be_leaf_stc_stk_ok(vec![vec![0, ".L0"], vec![2, 11, 5, 64], vec![3, 5, -104, 11], vec![1, 0, 11], vec![21]], "x86-64", ".Lb", d_k2, -112, -16, None),
            None
        ],
        vec![
            "w4a3-neg-win64-xmm6-stack-load",
            xa_be_leaf_stc_stk_ok(vec![vec![0, ".L0"], vec![95, 6, 5, 48], vec![21]], "x86-64", None, vec![vec![48, "raw-f64", 8, cons(sym("fpr"), 6)]], -64, 0, true),
            None
        ]
    ]
}

/// Round-2 Wave 4A-3 adversarial MIR & descriptor regressions (Sol-H1, Opus-L1, Sol-M1, Opus-L2, Opus-L4).
pub fn xa_be_leaf_stc_w4a3_r2_cases() -> Val {
    let d_i32_0 = vec![vec![16, "raw-i32", 4, cons(sym("gpr"), 0)]];
    let d_i32_1 = vec![vec![16, "raw-i32", 4, cons(sym("gpr"), 1)]];
    let d_i64_0 = vec![vec![16, "tagged-61-signed", 8, cons(sym("gpr"), 0)]];
    let d_two = vec![
        vec![16, "tagged-61-signed", 8, cons(sym("gpr"), 0)],
        vec![24, "tagged-61-signed", 8, cons(sym("gpr"), 10)]
    ];
    let d_f64_4 = vec![vec![48, "raw-f64", 8, cons(sym("fpr"), 4)]];
    let d_i32_m = vec![vec![24, "raw-i32", 4, cons(sym("mem"), -16)]];
    let da_i64 = vec![vec![16, "tagged-61-signed", 8, cons(sym("gpr"), 8)]];
    let da_f64 = vec![vec![32, "raw-f64", 8, cons(sym("fpr"), 4)]];
    let da_f64m = vec![vec![16, "raw-f64", 8, cons(sym("mem"), -16)]];
    let p7 = vec![
        cons(sym("a"), "i32"),
        cons(sym("b"), "i32"),
        cons(sym("c"), "i32"),
        cons(sym("d"), "i32"),
        cons(sym("e"), "i32"),
        cons(sym("f"), "i32"),
        cons(sym("g"), "i32")
    ];
    let s7 = concat("(air-module m (func f7 ((a val) (b val) (c val) (d val) (e val) (f val) (g val)) -> (val)", " (block entry ((a val) (b val) (c val) (d val) (e val) (f val) (g val))", "  (= (wa i64) (l.val.bits a)) (= (wg i64) (l.val.bits g)) (= (s i64) (l.add wa wg))", "  (= (r val) (l.fix.word s)) (ret r))))");
    let u7 = xa_be_leaf_st_unify(
        s7,
        vec![
            cons("a", "i32"),
            cons("b", "i32"),
            cons("c", "i32"),
            cons("d", "i32"),
            cons("e", "i32"),
            cons("f", "i32"),
            cons("g", "i32")
        ],
        "i64"
    );
    let tdx = xa_tgt_lookup("x86-64-linux");
    let cls7 = xa_ffi_classify_args(p7, tdx, 0);
    let tags7 = if u7.is_none() {
        None
    } else {
        xa_be_leaf_ub_tag_list(xa_air_fn_params(nth(0, u7)), nth(3, u7))
    };
    let plan7 = (if u7.is_none() { None } else { vec![sym("leaf-c-abi"), cls7, tags7, tdx] });
    let c7 = if u7.is_none() {
        None
    } else {
        xa_be_x64_leaf_u_compile_plan(nth(0, u7), "f7", "f7", xa_be_x64_leaf_ra_tgt_sysv(), tdx, plan7)
    };
    let h7 = (if pairp(c7) { tail(c7) } else { None });
    let g7_home = (if pairp(h7) { nth(3, head(h7)) } else { None });
    let g7_wrong = if (pairp(g7_home) && al_eq(head(g7_home), sym("gpr")) && (tail(g7_home) == 0)) {
        10
    } else {
        0
    };
    let p9 = vec![
        cons(sym("a"), "i32"),
        cons(sym("b"), "i32"),
        cons(sym("c"), "i32"),
        cons(sym("d"), "i32"),
        cons(sym("e"), "i32"),
        cons(sym("f"), "i32"),
        cons(sym("g"), "i32"),
        cons(sym("h"), "i32"),
        cons(sym("i"), "i32")
    ];
    let s9 = concat("(air-module m (func f9 ((a val) (b val) (c val) (d val) (e val) (f val) (g val) (h val) (i val)) -> (val)", " (block entry ((a val) (b val) (c val) (d val) (e val) (f val) (g val) (h val) (i val))", "  (= (wa i64) (l.val.bits a)) (= (wi i64) (l.val.bits i)) (= (s i64) (l.add wa wi))", "  (= (r val) (l.fix.word s)) (ret r))))");
    let u9 = xa_be_leaf_st_unify(
        s9,
        vec![
            cons("a", "i32"),
            cons("b", "i32"),
            cons("c", "i32"),
            cons("d", "i32"),
            cons("e", "i32"),
            cons("f", "i32"),
            cons("g", "i32"),
            cons("h", "i32"),
            cons("i", "i32")
        ],
        "i64"
    );
    let tda = xa_tgt_lookup("aarch64-linux");
    let cls9 = xa_be_a64_classify_args(p9, tda, 0);
    let tags9 = if u9.is_none() {
        None
    } else {
        xa_be_leaf_ub_tag_list(xa_air_fn_params(nth(0, u9)), nth(3, u9))
    };
    let plan9 = (if u9.is_none() { None } else { vec![sym("leaf-c-abi"), cls9, tags9, tda] });
    let c9 = if u9.is_none() {
        None
    } else {
        xa_be_a64_leaf_u_compile_plan(nth(0, u9), "f9", "f9", xa_be_a64_leaf_ra_tgt(), plan9)
    };
    let h9 = (if pairp(c9) { tail(c9) } else { None });
    let i9_home = (if pairp(h9) { nth(3, head(h9)) } else { None });
    let i9_wrong = if (pairp(i9_home) && al_eq(head(i9_home), sym("gpr"))) {
        (if (tail(i9_home) == 8) { 9 } else { 8 })
    } else {
        9
    };
    let da_n0 = xa_be_a64_leaf_mk_desc_ex(None, None, None, 0, true);
    let pa_n0 = xa_be_a64_leaf_prologue(da_n0);
    let mda_n0 = xa_be_leaf_md_desc(
        xa_append_fast(
            pa_n0,
            vec![
                vec![sym("ldr-x"), 0, 29, 16],
                vec![sym("mov-rr"), 31, 29],
                vec![sym("ldp-post"), 29, 30, 31, 2],
                vec![sym("ret")]
            ]
        ),
        "k",
        "aarch64",
        "aapcs64"
    );
    vec![
        vec![
            "w4a3-r2-neg-reg-wildcard-rejected",
            xa_be_leaf_stc_stk_ok(vec![vec![0, ".L0"], vec![135, 11, 5, 16], vec![145, 32, 0, 11], vec![21]], "x86-64", None, vec![vec![16, "raw-i32", 4, sym("reg")]], -16, 0, None),
            None
        ],
        vec![
            "w4a3-r2-neg-x64-i32-wrong-dst-reg",
            xa_be_leaf_stc_stk_ok(vec![vec![0, ".L0"], vec![135, 11, 5, 16], vec![145, 32, 1, 11], vec![21]], "x86-64", None, d_i32_0, -16, 0, None),
            None
        ],
        vec![
            "w4a3-r2-neg-x64-f64-wrong-dst-xmm",
            xa_be_leaf_stc_stk_ok(vec![vec![0, ".L0"], vec![95, 3, 5, 48], vec![21]], "x86-64", None, d_f64_4, -16, 0, None),
            None
        ],
        vec![
            "w4a3-r2-neg-x64-i64-wrong-dst-reg",
            xa_be_leaf_stc_stk_ok(vec![vec![0, ".L0"], vec![2, 10, 5, 16], vec![21]], "x86-64", None, d_i64_0, -16, 0, None),
            None
        ],
        vec![
            "w4a3-r2-neg-x64-missing-load",
            xa_be_leaf_stc_stk_ok(vec![vec![0, ".L0"], vec![4, 0, 0], vec![21]], "x86-64", None, d_i32_0, -16, 0, None),
            None
        ],
        vec![
            "w4a3-r2-neg-x64-missing-one-of-two",
            xa_be_leaf_stc_stk_ok(vec![vec![0, ".L0"], vec![2, 0, 5, 16], vec![21]], "x86-64", None, d_two, -16, 0, None),
            None
        ],
        vec![
            "w4a3-r2-neg-x64-duplicate-load",
            xa_be_leaf_stc_stk_ok(vec![vec![0, ".L0"], vec![2, 0, 5, 16], vec![2, 0, 5, 16], vec![21]], "x86-64", None, d_i64_0, -16, 0, None),
            None
        ],
        vec![
            "w4a3-r2-neg-x64-disp-exceeds-i32",
            xa_be_leaf_stc_stk_ok(vec![vec![0, ".L0"], vec![2, 0, 5, 4294967312], vec![21]], "x86-64", None, vec![vec![4294967312, "tagged-61-signed", 8, cons(sym("gpr"), 0)]], -16, 0, None),
            None
        ],
        vec![
            "w4a3-r2-neg-x64-loop-to-entry-lbl0",
            xa_be_leaf_stc_stk_ok(vec![vec![0, ".L0"], vec![2, 0, 5, 16], vec![7, ".L0"]], "x86-64", None, d_i64_0, -16, 0, None),
            None
        ],
        vec![
            "w4a3-r2-neg-x64-spilled-int-wrong-slot",
            xa_be_leaf_stc_stk_ok(vec![
                vec![0, ".L0"],
                vec![135, 11, 5, 24],
                vec![145, 32, 11, 11],
                vec![34, 11, 3],
                vec![3, 5, -24, 11],
                vec![21]
            ], "x86-64", None, d_i32_m, -32, 0, None),
            None
        ],
        vec![
            "w4a3-r2-pos-x64-spilled-int-exact-slot",
            xa_be_leaf_stc_stk_ok(vec![
                vec![0, ".L0"],
                vec![135, 11, 5, 24],
                vec![145, 32, 11, 11],
                vec![34, 11, 3],
                vec![3, 5, -16, 11],
                vec![21]
            ], "x86-64", None, d_i32_m, -32, 0, None),
            true
        ],
        vec![
            "w4a3-r2-neg-a64-wrong-dst-gpr",
            xa_be_leaf_stc_stk_ok(vec![vec![sym("lbl"), ".L0"], vec![sym("ldr-x"), 9, 29, 16], vec![sym("ret")]], "aarch64", None, da_i64, -16, 0, None),
            None
        ],
        vec![
            "w4a3-r2-neg-a64-wrong-dst-fpr",
            xa_be_leaf_stc_stk_ok(vec![vec![sym("lbl"), ".L0"], vec![sym("ldr-d"), 5, 29, 32], vec![sym("ret")]], "aarch64", None, da_f64, -16, 0, None),
            None
        ],
        vec![
            "w4a3-r2-neg-a64-missing-load",
            xa_be_leaf_stc_stk_ok(vec![vec![sym("lbl"), ".L0"], vec![sym("movz"), 0, 0, 0], vec![sym("ret")]], "aarch64", None, da_i64, -16, 0, None),
            None
        ],
        vec![
            "w4a3-r2-neg-a64-duplicate-load",
            xa_be_leaf_stc_stk_ok(vec![
                vec![sym("lbl"), ".L0"],
                vec![sym("ldr-x"), 8, 29, 16],
                vec![sym("ldr-x"), 8, 29, 16],
                vec![sym("ret")]
            ], "aarch64", None, da_i64, -16, 0, None),
            None
        ],
        vec![
            "w4a3-r2-neg-a64-overlapping-desc",
            xa_be_leaf_stc_stk_ok(vec![
                vec![sym("lbl"), ".L0"],
                vec![sym("ldr-x"), 8, 29, 16],
                vec![sym("ldrsw-x"), 9, 29, 20],
                vec![sym("ret")]
            ], "aarch64", None, vec![
                vec![16, "tagged-61-signed", 8, cons(sym("gpr"), 8)],
                vec![20, "raw-i32", 4, cons(sym("gpr"), 9)]
            ], -16, 0, None),
            None
        ],
        vec!["w4a3-r2-prod-x64-home-exact-gpr", (pairp(g7_home) && al_eq(head(g7_home), sym("gpr"))), true],
        vec![
            "w4a3-r2-prod-x64-mut-wrong-reg-rejected",
            xa_be_leaf_stc_stk_ok(vec![vec![0, ".L0"], vec![135, 11, 5, 16], vec![145, 32, g7_wrong, 11], vec![21]], "x86-64", None, h7, -16, 0, None),
            None
        ],
        vec![
            "w4a3-r2-prod-x64-mut-missing-rejected",
            xa_be_leaf_stc_stk_ok(vec![vec![0, ".L0"], vec![4, 0, 0], vec![21]], "x86-64", None, h7, -16, 0, None),
            None
        ],
        vec![
            "w4a3-r2-prod-x64-mut-dup-rejected",
            xa_be_leaf_stc_stk_ok(vec![
                vec![0, ".L0"],
                vec![135, 11, 5, 16],
                vec![145, 32, tail(g7_home), 11],
                vec![135, 11, 5, 16],
                vec![145, 32, tail(g7_home), 11],
                vec![21]
            ], "x86-64", None, h7, -16, 0, None),
            None
        ],
        vec!["w4a3-r2-prod-a64-home-exact-gpr", (pairp(i9_home) && al_eq(head(i9_home), sym("gpr"))), true],
        vec![
            "w4a3-r2-prod-a64-mut-wrong-reg-rejected",
            xa_be_leaf_stc_stk_ok(vec![vec![sym("lbl"), ".L0"], vec![sym("ldrsw-x"), i9_wrong, 29, 16], vec![sym("ret")]], "aarch64", None, h9, -16, 0, None),
            None
        ],
        vec![
            "w4a3-r2-neg-x64-i32-scratch-rax-escapes-ret",
            xa_be_leaf_stc_stk_ok(vec![vec![0, ".L0"], vec![135, 0, 5, 16], vec![145, 32, 1, 0], vec![21]], "x86-64", None, d_i32_1, -16, 0, None),
            None
        ],
        vec![
            "w4a3-r2-pos-x64-i32-scratch-rax-killed-before-ret",
            xa_be_leaf_stc_stk_ok(vec![vec![0, ".L0"], vec![135, 0, 5, 16], vec![145, 32, 1, 0], vec![4, 0, 7], vec![21]], "x86-64", None, d_i32_1, -16, 0, None),
            true
        ],
        vec![
            "w4a3-r2-neg-x64-i32-scratch-rdx-escapes-ret",
            xa_be_leaf_stc_stk_ok(vec![vec![0, ".L0"], vec![135, 2, 5, 16], vec![145, 32, 1, 2], vec![21]], "x86-64", None, d_i32_1, -16, 0, None),
            None
        ],
        vec![
            "w4a3-r2-neg-a64-f64-x16-read-mov",
            xa_be_leaf_stc_stk_ok(vec![
                vec![sym("lbl"), ".L0"],
                vec![sym("ldr-x"), 16, 29, 16],
                vec![sym("stur-x"), 16, 29, -16],
                vec![sym("mov-rr"), 0, 16],
                vec![sym("ret")]
            ], "aarch64", None, da_f64m, -16, 0, None),
            None
        ],
        vec![
            "w4a3-r2-neg-a64-f64-x16-read-cbz",
            xa_be_leaf_stc_stk_ok(vec![
                vec![sym("lbl"), ".L0"],
                vec![sym("ldr-x"), 16, 29, 16],
                vec![sym("stur-x"), 16, 29, -16],
                vec![sym("cbz"), 16, ".Lb"],
                vec![sym("ret")]
            ], "aarch64", ".Lb", da_f64m, -16, 0, None),
            None
        ],
        vec![
            "w4a3-r2-neg-a64-f64-x16-read-tbz",
            xa_be_leaf_stc_stk_ok(vec![
                vec![sym("lbl"), ".L0"],
                vec![sym("ldr-x"), 16, 29, 16],
                vec![sym("stur-x"), 16, 29, -16],
                vec![sym("tbz"), 16, 0, ".Lb"],
                vec![sym("ret")]
            ], "aarch64", ".Lb", da_f64m, -16, 0, None),
            None
        ],
        vec![
            "w4a3-r2-neg-a64-f64-x16-read-after-branch",
            xa_be_leaf_stc_stk_ok(vec![
                vec![sym("lbl"), ".L0"],
                vec![sym("ldr-x"), 16, 29, 16],
                vec![sym("stur-x"), 16, 29, -16],
                vec![sym("b"), ".L1"],
                vec![sym("lbl"), ".L1"],
                vec![sym("add-r"), 0, 0, 16],
                vec![sym("ret")]
            ], "aarch64", None, da_f64m, -16, 0, None),
            None
        ],
        vec![
            "w4a3-r2-pos-a64-f64-x16-killed-before-read",
            xa_be_leaf_stc_stk_ok(vec![
                vec![sym("lbl"), ".L0"],
                vec![sym("ldr-x"), 16, 29, 16],
                vec![sym("stur-x"), 16, 29, -16],
                vec![sym("movz"), 16, 0, 0],
                vec![sym("mov-rr"), 0, 16],
                vec![sym("ret")]
            ], "aarch64", None, da_f64m, -16, 0, None),
            true
        ],
        vec![
            "w4a3-r2-neg-x64-lock-xadd-rbp",
            xa_be_leaf_stc_stk_ok(vec![vec![0, ".L0"], vec![2, 0, 5, 16], vec![72, 5, 16, 0], vec![21]], "x86-64", None, d_i64_0, -16, 0, None),
            None
        ],
        vec![
            "w4a3-r2-neg-x64-movdqu-store-rbp",
            xa_be_leaf_stc_stk_ok(vec![vec![0, ".L0"], vec![2, 0, 5, 16], vec![151, 5, 16, 0], vec![21]], "x86-64", None, d_i64_0, -16, 0, None),
            None
        ],
        vec![
            "w4a3-r2-neg-x64-vsib-rbp",
            xa_be_leaf_stc_stk_ok(vec![vec![0, ".L0"], vec![2, 0, 5, 16], vec![210, 0, 5, 1, 0, 16], vec![21]], "x86-64", None, d_i64_0, -16, 0, None),
            None
        ],
        vec![
            "w4a3-r2-neg-x64-add-rbp",
            xa_be_leaf_stc_stk_ok(vec![vec![0, ".L0"], vec![11, 5, 8], vec![2, 0, 5, 16], vec![21]], "x86-64", None, d_i64_0, -16, 0, None),
            None
        ],
        vec![
            "w4a3-r2-neg-x64-mov-rbp",
            xa_be_leaf_stc_stk_ok(vec![vec![0, ".L0"], vec![1, 5, 0], vec![2, 0, 5, 16], vec![21]], "x86-64", None, d_i64_0, -16, 0, None),
            None
        ],
        vec![
            "w4a3-r2-neg-x64-sub-rsp",
            xa_be_leaf_stc_stk_ok(vec![vec![0, ".L0"], vec![12, 4, 16], vec![2, 0, 5, 16], vec![21]], "x86-64", None, d_i64_0, -16, 0, None),
            None
        ],
        vec![
            "w4a3-r2-neg-a64-add-x29",
            xa_be_leaf_stc_stk_ok(vec![
                vec![sym("lbl"), ".L0"],
                vec![sym("add-i"), 29, 29, 8],
                vec![sym("ldr-x"), 8, 29, 16],
                vec![sym("ret")]
            ], "aarch64", None, da_i64, -16, 0, None),
            None
        ],
        vec![
            "w4a3-r2-neg-a64-stp-pre-x29",
            xa_be_leaf_stc_stk_ok(vec![
                vec![sym("lbl"), ".L0"],
                vec![sym("ldr-x"), 8, 29, 16],
                vec![sym("stp-pre"), 0, 1, 29, 2],
                vec![sym("ret")]
            ], "aarch64", None, da_i64, -16, 0, None),
            None
        ],
        vec![
            "w4a3-r2-neg-a64-str-pre-x29",
            xa_be_leaf_stc_stk_ok(vec![
                vec![sym("lbl"), ".L0"],
                vec![sym("ldr-x"), 8, 29, 16],
                vec![sym("str-pre"), 0, 29, 16],
                vec![sym("ret")]
            ], "aarch64", None, da_i64, -16, 0, None),
            None
        ],
        vec![
            "w4a3-r2-neg-a64-sub-sp",
            xa_be_leaf_stc_stk_ok(vec![
                vec![sym("lbl"), ".L0"],
                vec![sym("sub-i"), 31, 31, 16],
                vec![sym("ldr-x"), 8, 29, 16],
                vec![sym("ret")]
            ], "aarch64", None, da_i64, -16, 0, None),
            None
        ],
        vec![
            "w4a3-r2-a64-n0-prologue-no-sub-sp0",
            pa_n0,
            vec![vec![sym("stp-pre"), 29, 30, 31, -2], vec![sym("mov-rr"), 29, 31]]
        ],
        vec![
            "w4a3-r2-a64-n0-md-desc-roundtrip",
            if (!mda_n0.is_none()) {
                if (xa_be_leaf_desc_n(mda_n0[0]) == 0) {
                    if al_truthy(&(xa_be_leaf_desc_framed_p(mda_n0[0]))) {
                        (xa_be_leaf_md_npro(mda_n0[0]) == 2)
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            },
            true
        ]
    ]
}

/// Round-3 Wave 4A-3 Sol-R2-H1 assembler regressions (misdirected/copy-misdirected/omitted/double-promoted non-f64 spills).
pub fn xa_be_leaf_stc_w4a3_r3_asm_cases() -> Val {
    let tdx = xa_tgt_lookup("x86-64-linux");
    let tda = xa_tgt_lookup("aarch64-linux");
    let p7u = vec![
        cons("a", "u64"),
        cons("b", "u64"),
        cons("c", "u64"),
        cons("d", "u64"),
        cons("e", "u64"),
        cons("f", "u64"),
        cons("g", "u64")
    ];
    let p8u = xa_append_fast(p7u, vec![cons("h", "u64")]);
    let t7u = vec![
        "raw-u64-mod",
        "raw-u64-mod",
        "raw-u64-mod",
        "raw-u64-mod",
        "raw-u64-mod",
        "raw-u64-mod",
        "raw-u64-mod"
    ];
    let t8u = cons("raw-u64-mod", t7u);
    let c7x = xa_ffi_classify_args(p7u, tdx, 0);
    let c8x = xa_ffi_classify_args(p8u, tdx, 0);
    let hx1 = vec![vec![16, "raw-u64-mod", 8, cons(sym("mem"), -24)]];
    let hx2 = vec![
        vec![16, "raw-u64-mod", 8, cons(sym("mem"), -24)],
        vec![24, "raw-u64-mod", 8, cons(sym("mem"), -32)]
    ];
    let p9u = xa_append_fast(p8u, vec![cons("i", "u64")]);
    let p10u = xa_append_fast(p9u, vec![cons("j", "u64")]);
    let t9u = cons("raw-u64-mod", t8u);
    let t10u = cons("raw-u64-mod", t9u);
    let c9a = xa_be_a64_classify_args(p9u, tda, 0);
    let c10a = xa_be_a64_classify_args(p10u, tda, 0);
    let x_ok = xa_be_x64_leaf_u_assemble(
        "f",
        p7u,
        vec![
            vec![
                vec![0, ".Lleaf_f"],
                vec![3, 5, -16, 7],
                vec![2, 11, 5, 16],
                vec![3, 5, -24, 11],
                vec![2, 0, 5, -16],
                vec![2, 11, 5, -24],
                vec![23, 0, 11],
                vec![21]
            ],
            1,
            None,
            16,
            8,
            hx1
        ],
        tdx,
        t7u,
        c7x
    );
    let x_fwd = xa_be_x64_leaf_u_assemble(
        "f",
        p7u,
        vec![
            vec![
                vec![0, ".Lleaf_f"],
                vec![3, 5, -16, 7],
                vec![2, 11, 5, 16],
                vec![2, 0, 5, -16],
                vec![23, 0, 11],
                vec![21]
            ],
            1,
            None,
            16,
            8,
            hx1
        ],
        tdx,
        t7u,
        c7x
    );
    let x_mis = xa_be_x64_leaf_u_assemble(
        "f",
        p7u,
        vec![
            vec![
                vec![0, ".Lleaf_f"],
                vec![3, 5, -16, 7],
                vec![2, 11, 5, 16],
                vec![3, 5, -16, 11],
                vec![2, 0, 5, -16],
                vec![23, 0, 11],
                vec![21]
            ],
            1,
            None,
            16,
            8,
            hx1
        ],
        tdx,
        t7u,
        c7x
    );
    let x_cmis = xa_be_x64_leaf_u_assemble(
        "f",
        p7u,
        vec![
            vec![
                vec![0, ".Lleaf_f"],
                vec![3, 5, -16, 7],
                vec![2, 11, 5, 16],
                vec![1, 10, 11],
                vec![3, 5, -16, 10],
                vec![2, 0, 5, -16],
                vec![23, 0, 11],
                vec![21]
            ],
            1,
            None,
            16,
            8,
            hx1
        ],
        tdx,
        t7u,
        c7x
    );
    let x_omit = xa_be_x64_leaf_u_assemble(
        "f",
        p7u,
        vec![
            vec![vec![0, ".Lleaf_f"], vec![3, 5, -16, 7], vec![2, 11, 5, 16], vec![2, 0, 5, -16], vec![21]],
            1,
            None,
            16,
            8,
            hx1
        ],
        tdx,
        t7u,
        c7x
    );
    let x_dbl = xa_be_x64_leaf_u_assemble(
        "f",
        p8u,
        vec![
            vec![vec![0, ".Lleaf_f"], vec![2, 11, 5, 16], vec![2, 11, 5, 24], vec![1, 0, 11], vec![21]],
            1,
            None,
            24,
            8,
            hx2
        ],
        tdx,
        t8u,
        c8x
    );
    let a_ok = xa_be_a64_leaf_u_assemble(
        "f",
        p9u,
        vec![
            vec![
                vec![sym("lbl"), ".Lleaf_f"],
                vec![sym("stur-x"), 0, 29, -16],
                vec![sym("ldr-x"), 16, 29, 16],
                vec![sym("stur-x"), 16, 29, -24],
                vec![sym("ldur-x"), 0, 29, -16],
                vec![sym("ldur-x"), 16, 29, -24],
                vec![sym("add-r"), 0, 0, 16],
                vec![sym("ret")]
            ],
            1,
            None,
            16,
            8,
            hx1
        ],
        t9u,
        c9a
    );
    let a_fwd = xa_be_a64_leaf_u_assemble(
        "f",
        p9u,
        vec![
            vec![
                vec![sym("lbl"), ".Lleaf_f"],
                vec![sym("stur-x"), 0, 29, -16],
                vec![sym("ldr-x"), 16, 29, 16],
                vec![sym("ldur-x"), 0, 29, -16],
                vec![sym("add-r"), 0, 0, 16],
                vec![sym("ret")]
            ],
            1,
            None,
            16,
            8,
            hx1
        ],
        t9u,
        c9a
    );
    let a_mis = xa_be_a64_leaf_u_assemble(
        "f",
        p9u,
        vec![
            vec![
                vec![sym("lbl"), ".Lleaf_f"],
                vec![sym("stur-x"), 0, 29, -16],
                vec![sym("ldr-x"), 16, 29, 16],
                vec![sym("stur-x"), 16, 29, -16],
                vec![sym("ldur-x"), 0, 29, -16],
                vec![sym("add-r"), 0, 0, 16],
                vec![sym("ret")]
            ],
            1,
            None,
            16,
            8,
            hx1
        ],
        t9u,
        c9a
    );
    let a_cmis = xa_be_a64_leaf_u_assemble(
        "f",
        p9u,
        vec![
            vec![
                vec![sym("lbl"), ".Lleaf_f"],
                vec![sym("stur-x"), 0, 29, -16],
                vec![sym("ldr-x"), 16, 29, 16],
                vec![sym("mov-rr"), 9, 16],
                vec![sym("stur-x"), 9, 29, -16],
                vec![sym("ldur-x"), 0, 29, -16],
                vec![sym("add-r"), 0, 0, 16],
                vec![sym("ret")]
            ],
            1,
            None,
            16,
            8,
            hx1
        ],
        t9u,
        c9a
    );
    let a_omit = xa_be_a64_leaf_u_assemble(
        "f",
        p9u,
        vec![
            vec![
                vec![sym("lbl"), ".Lleaf_f"],
                vec![sym("stur-x"), 0, 29, -16],
                vec![sym("ldr-x"), 16, 29, 16],
                vec![sym("ldur-x"), 0, 29, -16],
                vec![sym("ret")]
            ],
            1,
            None,
            16,
            8,
            hx1
        ],
        t9u,
        c9a
    );
    let a_dbl = xa_be_a64_leaf_u_assemble(
        "f",
        p10u,
        vec![
            vec![
                vec![sym("lbl"), ".Lleaf_f"],
                vec![sym("ldr-x"), 16, 29, 16],
                vec![sym("ldr-x"), 16, 29, 24],
                vec![sym("mov-rr"), 0, 16],
                vec![sym("ret")]
            ],
            1,
            None,
            24,
            8,
            hx2
        ],
        t10u,
        c10a
    );
    vec![
        vec![
            "w4a3-r3-pos-x64-asm-exact-spill",
            ((!x_ok.is_none()) && al_eq(x_ok[0], sym("leaf-clone"))),
            true
        ],
        vec![
            "w4a3-r3-pos-x64-asm-genuine-forwarded-r11",
            ((!x_fwd.is_none()) && al_eq(x_fwd[0], sym("leaf-clone"))),
            true
        ],
        vec!["w4a3-r3-neg-x64-asm-sol-r2-h1-misdirected-store", x_mis, None],
        vec!["w4a3-r3-neg-x64-asm-copy-misdirected-store", x_cmis, None],
        vec!["w4a3-r3-neg-x64-asm-omitted-dead-store", x_omit, None],
        vec!["w4a3-r3-neg-x64-asm-double-promoted-r11", x_dbl, None],
        vec![
            "w4a3-r3-pos-a64-asm-exact-spill",
            ((!a_ok.is_none()) && al_eq(a_ok[0], sym("leaf-clone"))),
            true
        ],
        vec![
            "w4a3-r3-pos-a64-asm-genuine-forwarded-x16",
            ((!a_fwd.is_none()) && al_eq(a_fwd[0], sym("leaf-clone"))),
            true
        ],
        vec!["w4a3-r3-neg-a64-asm-sol-r2-h1-misdirected-store", a_mis, None],
        vec!["w4a3-r3-neg-a64-asm-copy-misdirected-store", a_cmis, None],
        vec!["w4a3-r3-neg-a64-asm-omitted-dead-store", a_omit, None],
        vec!["w4a3-r3-neg-a64-asm-double-promoted-x16", a_dbl, None]
    ]
}

/// Round-3 Wave 4A-3 Opus-R2-M1 & Sol/Opus-R2-L1 MIR verifier regressions (XP1..XP4, AP1..AP3, XN6G, AN1F, AE1..AE4,
/// duplicate GPR/FPR homes, and standalone implicit SP/LR writers push/pop/push-i/call/call-r/bl/blr).
pub fn xa_be_leaf_stc_w4a3_r3_mir_cases() -> Val {
    let dx_pm = vec![
        vec![16, "tagged-61-signed", 8, cons(sym("gpr"), 11)],
        vec![24, "tagged-61-signed", 8, cons(sym("mem"), -16)]
    ];
    let dx_mp = vec![
        vec![16, "tagged-61-signed", 8, cons(sym("mem"), -16)],
        vec![24, "tagged-61-signed", 8, cons(sym("gpr"), 11)]
    ];
    let dx_pp = vec![
        vec![16, "tagged-61-signed", 8, cons(sym("gpr"), 11)],
        vec![24, "tagged-61-signed", 8, cons(sym("gpr"), 11)]
    ];
    let dx_pf = vec![
        vec![16, "tagged-61-signed", 8, cons(sym("gpr"), 11)],
        vec![24, "raw-f64", 8, cons(sym("mem"), -16)]
    ];
    let dx_pi = vec![
        vec![16, "tagged-61-signed", 8, cons(sym("gpr"), 11)],
        vec![24, "raw-i32", 4, cons(sym("gpr"), 1)]
    ];
    let dx_tm = vec![vec![16, "tagged-61-signed", 8, cons(sym("mem"), -16)]];
    let dx_im = vec![vec![24, "raw-i32", 4, cons(sym("mem"), -16)]];
    let dx_i64 = vec![vec![16, "tagged-61-signed", 8, cons(sym("gpr"), 0)]];
    let da_pm = vec![
        vec![16, "tagged-61-signed", 8, cons(sym("gpr"), 16)],
        vec![24, "tagged-61-signed", 8, cons(sym("mem"), -16)]
    ];
    let da_mp = vec![
        vec![16, "tagged-61-signed", 8, cons(sym("mem"), -16)],
        vec![24, "tagged-61-signed", 8, cons(sym("gpr"), 16)]
    ];
    let da_pp = vec![
        vec![16, "tagged-61-signed", 8, cons(sym("gpr"), 16)],
        vec![24, "tagged-61-signed", 8, cons(sym("gpr"), 16)]
    ];
    let da_pf = vec![
        vec![16, "tagged-61-signed", 8, cons(sym("gpr"), 16)],
        vec![24, "raw-f64", 8, cons(sym("mem"), -16)]
    ];
    let da_tm = vec![vec![16, "tagged-61-signed", 8, cons(sym("mem"), -16)]];
    let da_bm = vec![vec![16, "raw-bool", 1, cons(sym("mem"), -16)]];
    let da_i64 = vec![vec![16, "tagged-61-signed", 8, cons(sym("gpr"), 8)]];
    vec![
        vec![
            "w4a3-r3-neg-xp1-promoted-r11-clobbered-by-mem-pair",
            xa_be_leaf_stc_stk_ok(vec![
                vec![0, "f"],
                vec![2, 11, 5, 16],
                vec![2, 11, 5, 24],
                vec![3, 5, -16, 11],
                vec![1, 0, 11],
                vec![21]
            ], "x86-64", None, dx_pm, -16, 0, None),
            None
        ],
        vec![
            "w4a3-r3-neg-xp1b-promoted-r11-clobbered-no-postread",
            xa_be_leaf_stc_stk_ok(vec![vec![0, "f"], vec![2, 11, 5, 16], vec![2, 11, 5, 24], vec![3, 5, -16, 11], vec![21]], "x86-64", None, dx_pm, -16, 0, None),
            None
        ],
        vec![
            "w4a3-r3-neg-xp2-double-promoted-r11",
            xa_be_leaf_stc_stk_ok(vec![vec![0, "f"], vec![2, 11, 5, 16], vec![2, 11, 5, 24], vec![1, 0, 11], vec![21]], "x86-64", None, dx_pp, -16, 0, None),
            None
        ],
        vec![
            "w4a3-r3-neg-xp3-promoted-r11-clobbered-by-f64-pair",
            xa_be_leaf_stc_stk_ok(vec![
                vec![0, "f"],
                vec![2, 11, 5, 16],
                vec![2, 11, 5, 24],
                vec![3, 5, -16, 11],
                vec![1, 0, 11],
                vec![21]
            ], "x86-64", None, dx_pf, -16, 0, None),
            None
        ],
        vec![
            "w4a3-r3-neg-xp4-promoted-r11-clobbered-by-i32-pair",
            xa_be_leaf_stc_stk_ok(vec![
                vec![0, "f"],
                vec![2, 11, 5, 16],
                vec![135, 11, 5, 24],
                vec![145, 32, 1, 11],
                vec![1, 0, 11],
                vec![21]
            ], "x86-64", None, dx_pi, -16, 0, None),
            None
        ],
        vec![
            "w4a3-r3-neg-ap1-promoted-x16-clobbered-by-mem-pair",
            xa_be_leaf_stc_stk_ok(vec![
                vec![sym("lbl"), "f"],
                vec![sym("ldr-x"), 16, 29, 16],
                vec![sym("ldr-x"), 16, 29, 24],
                vec![sym("stur-x"), 16, 29, -16],
                vec![sym("mov-rr"), 0, 16],
                vec![sym("ret")]
            ], "aarch64", None, da_pm, -16, 0, None),
            None
        ],
        vec![
            "w4a3-r3-neg-ap1b-promoted-x16-clobbered-no-postread",
            xa_be_leaf_stc_stk_ok(vec![
                vec![sym("lbl"), "f"],
                vec![sym("ldr-x"), 16, 29, 16],
                vec![sym("ldr-x"), 16, 29, 24],
                vec![sym("stur-x"), 16, 29, -16],
                vec![sym("ret")]
            ], "aarch64", None, da_pm, -16, 0, None),
            None
        ],
        vec![
            "w4a3-r3-neg-ap2-double-promoted-x16",
            xa_be_leaf_stc_stk_ok(vec![
                vec![sym("lbl"), "f"],
                vec![sym("ldr-x"), 16, 29, 16],
                vec![sym("ldr-x"), 16, 29, 24],
                vec![sym("mov-rr"), 0, 16],
                vec![sym("ret")]
            ], "aarch64", None, da_pp, -16, 0, None),
            None
        ],
        vec![
            "w4a3-r3-neg-ap3-promoted-x16-clobbered-by-f64-pair",
            xa_be_leaf_stc_stk_ok(vec![
                vec![sym("lbl"), "f"],
                vec![sym("ldr-x"), 16, 29, 16],
                vec![sym("ldr-x"), 16, 29, 24],
                vec![sym("stur-x"), 16, 29, -16],
                vec![sym("mov-rr"), 0, 16],
                vec![sym("ret")]
            ], "aarch64", None, da_pf, -16, 0, None),
            None
        ],
        vec![
            "w4a3-r3-neg-xn6g-tag-mem-clobber-r11",
            xa_be_leaf_stc_stk_ok(vec![
                vec![0, "f"],
                vec![1, 11, 7],
                vec![2, 11, 5, 16],
                vec![3, 5, -16, 11],
                vec![1, 0, 11],
                vec![21]
            ], "x86-64", None, dx_tm, -16, 0, None),
            None
        ],
        vec![
            "w4a3-r3-neg-an1f-tag-mem-clobber-x16",
            xa_be_leaf_stc_stk_ok(vec![
                vec![sym("lbl"), "f"],
                vec![sym("mov-rr"), 16, 0],
                vec![sym("ldr-x"), 16, 29, 16],
                vec![sym("stur-x"), 16, 29, -16],
                vec![sym("mov-rr"), 0, 16],
                vec![sym("ret")]
            ], "aarch64", None, da_tm, -16, 0, None),
            None
        ],
        vec![
            "w4a3-r3-neg-ae1-a64-tag-mem-postread",
            xa_be_leaf_stc_stk_ok(vec![
                vec![sym("lbl"), "f"],
                vec![sym("ldr-x"), 16, 29, 16],
                vec![sym("stur-x"), 16, 29, -16],
                vec![sym("mov-rr"), 0, 16],
                vec![sym("ret")]
            ], "aarch64", None, da_tm, -16, 0, None),
            None
        ],
        vec![
            "w4a3-r3-neg-ae2-x64-tag-mem-postread",
            xa_be_leaf_stc_stk_ok(vec![vec![0, "f"], vec![2, 11, 5, 16], vec![3, 5, -16, 11], vec![1, 0, 11], vec![21]], "x86-64", None, dx_tm, -16, 0, None),
            None
        ],
        vec![
            "w4a3-r3-neg-ae3-x64-i32-mem-postread",
            xa_be_leaf_stc_stk_ok(vec![
                vec![0, "f"],
                vec![135, 11, 5, 24],
                vec![145, 32, 11, 11],
                vec![3, 5, -16, 11],
                vec![1, 0, 11],
                vec![21]
            ], "x86-64", None, dx_im, -16, 0, None),
            None
        ],
        vec![
            "w4a3-r3-neg-ae4-a64-bool-mem-postread",
            xa_be_leaf_stc_stk_ok(vec![
                vec![sym("lbl"), "f"],
                vec![sym("ldr-b"), 16, 29, 16],
                vec![sym("stur-x"), 16, 29, -16],
                vec![sym("add-r"), 0, 0, 16],
                vec![sym("ret")]
            ], "aarch64", None, da_bm, -16, 0, None),
            None
        ],
        vec![
            "w4a3-r3-neg-x64-dup-gpr-home",
            xa_be_leaf_stc_stk_ok(vec![vec![0, "f"], vec![2, 0, 5, 16], vec![2, 0, 5, 24], vec![21]], "x86-64", None, vec![
                vec![16, "tagged-61-signed", 8, cons(sym("gpr"), 0)],
                vec![24, "tagged-61-signed", 8, cons(sym("gpr"), 0)]
            ], -16, 0, None),
            None
        ],
        vec![
            "w4a3-r3-neg-x64-dup-fpr-home",
            xa_be_leaf_stc_stk_ok(vec![vec![0, "f"], vec![95, 0, 5, 16], vec![95, 0, 5, 24], vec![21]], "x86-64", None, vec![vec![16, "raw-f64", 8, cons(sym("fpr"), 0)], vec![24, "raw-f64", 8, cons(sym("fpr"), 0)]], -16, 0, None),
            None
        ],
        vec![
            "w4a3-r3-neg-a64-dup-gpr-home",
            xa_be_leaf_stc_stk_ok(vec![
                vec![sym("lbl"), "f"],
                vec![sym("ldr-x"), 0, 29, 16],
                vec![sym("ldr-x"), 0, 29, 24],
                vec![sym("ret")]
            ], "aarch64", None, vec![
                vec![16, "tagged-61-signed", 8, cons(sym("gpr"), 0)],
                vec![24, "tagged-61-signed", 8, cons(sym("gpr"), 0)]
            ], -16, 0, None),
            None
        ],
        vec![
            "w4a3-r3-neg-a64-dup-fpr-home",
            xa_be_leaf_stc_stk_ok(vec![
                vec![sym("lbl"), "f"],
                vec![sym("ldr-d"), 0, 29, 16],
                vec![sym("ldr-d"), 0, 29, 24],
                vec![sym("ret")]
            ], "aarch64", None, vec![vec![16, "raw-f64", 8, cons(sym("fpr"), 0)], vec![24, "raw-f64", 8, cons(sym("fpr"), 0)]], -16, 0, None),
            None
        ],
        vec![
            "w4a3-r3-pos-x64-mem-pair-then-promoted-r11",
            xa_be_leaf_stc_stk_ok(vec![
                vec![0, "f"],
                vec![2, 11, 5, 16],
                vec![3, 5, -16, 11],
                vec![2, 11, 5, 24],
                vec![1, 0, 11],
                vec![21]
            ], "x86-64", None, dx_mp, -16, 0, None),
            true
        ],
        vec![
            "w4a3-r3-pos-a64-mem-pair-then-promoted-x16",
            xa_be_leaf_stc_stk_ok(vec![
                vec![sym("lbl"), "f"],
                vec![sym("ldr-x"), 16, 29, 16],
                vec![sym("stur-x"), 16, 29, -16],
                vec![sym("ldr-x"), 16, 29, 24],
                vec![sym("mov-rr"), 0, 16],
                vec![sym("ret")]
            ], "aarch64", None, da_mp, -16, 0, None),
            true
        ],
        vec![
            "w4a3-r3-neg-x64-implicit-push-rax",
            xa_be_leaf_stc_stk_ok(vec![vec![0, "f"], vec![2, 0, 5, 16], vec![18, 0], vec![21]], "x86-64", None, dx_i64, -16, 0, None),
            None
        ],
        vec![
            "w4a3-r3-neg-x64-implicit-push-pop-rcx",
            xa_be_leaf_stc_stk_ok(vec![vec![0, "f"], vec![2, 0, 5, 16], vec![18, 1], vec![19, 1], vec![21]], "x86-64", None, dx_i64, -16, 0, None),
            None
        ],
        vec![
            "w4a3-r3-neg-x64-implicit-pop-rcx",
            xa_be_leaf_stc_stk_ok(vec![vec![0, "f"], vec![2, 0, 5, 16], vec![19, 1], vec![21]], "x86-64", None, dx_i64, -16, 0, None),
            None
        ],
        vec![
            "w4a3-r3-neg-x64-implicit-push-imm",
            xa_be_leaf_stc_stk_ok(vec![vec![0, "f"], vec![2, 0, 5, 16], vec![20, 7], vec![21]], "x86-64", None, dx_i64, -16, 0, None),
            None
        ],
        vec![
            "w4a3-r3-neg-x64-implicit-call",
            xa_be_leaf_stc_stk_ok(vec![vec![0, "f"], vec![2, 0, 5, 16], vec![9, "g"], vec![21]], "x86-64", None, dx_i64, -16, 0, None),
            None
        ],
        vec![
            "w4a3-r3-neg-x64-implicit-call-r",
            xa_be_leaf_stc_stk_ok(vec![vec![0, "f"], vec![2, 0, 5, 16], vec![59, 0], vec![21]], "x86-64", None, dx_i64, -16, 0, None),
            None
        ],
        vec![
            "w4a3-r3-neg-x64-implicit-win64-probe",
            xa_be_leaf_stc_stk_ok(vec![vec![0, "f"], vec![2, 0, 5, 16], vec![182, 4096], vec![21]], "x86-64", None, dx_i64, -16, 0, None),
            None
        ],
        vec![
            "w4a3-r3-neg-a64-implicit-bl",
            xa_be_leaf_stc_stk_ok(vec![vec![sym("lbl"), "f"], vec![sym("ldr-x"), 8, 29, 16], vec![sym("bl"), "g"], vec![sym("ret")]], "aarch64", None, da_i64, -16, 0, None),
            None
        ],
        vec![
            "w4a3-r3-neg-a64-implicit-blr",
            xa_be_leaf_stc_stk_ok(vec![vec![sym("lbl"), "f"], vec![sym("ldr-x"), 8, 29, 16], vec![sym("blr"), 9], vec![sym("ret")]], "aarch64", None, da_i64, -16, 0, None),
            None
        ]
    ]
}

/// Round-4 Wave 4A-3 Sol-R3-H1 / Opus-R3-L1 sound scratch-promotion assembler regressions: non-`mov` copies (`lea`,
/// `add #0`, `orr xzr`, `cmov`/`csel`, 32-bit `mov`), in-place identities (`lea r11,[r11]`, `add x16,x16,#0`),
/// GPR-to-FPR copies + `movsd`/`stur d`, private stores after scratch kill, and `rsp`/`sp` stores MUST all be rejected
/// through BOTH real `xa-be-x64-leaf-u-assemble` and `xa-be-a64-leaf-u-assemble` entry points, while genuine
/// Tier-2 forwarded positives (zero reachable private stores after promoted load) still promote cleanly.
pub fn xa_be_leaf_stc_w4a3_r4_asm_cases() -> Val {
    let tdx = xa_tgt_lookup("x86-64-linux");
    let tda = xa_tgt_lookup("aarch64-linux");
    let p7u = vec![
        cons("a", "u64"),
        cons("b", "u64"),
        cons("c", "u64"),
        cons("d", "u64"),
        cons("e", "u64"),
        cons("f", "u64"),
        cons("g", "u64")
    ];
    let t7u = vec![
        "raw-u64-mod",
        "raw-u64-mod",
        "raw-u64-mod",
        "raw-u64-mod",
        "raw-u64-mod",
        "raw-u64-mod",
        "raw-u64-mod"
    ];
    let c7x = xa_ffi_classify_args(p7u, tdx, 0);
    let hx1 = vec![vec![16, "raw-u64-mod", 8, cons(sym("mem"), -24)]];
    let p9u = xa_append_fast(p7u, vec![cons("h", "u64"), cons("i", "u64")]);
    let t9u = cons("raw-u64-mod", cons("raw-u64-mod", t7u));
    let c9a = xa_be_a64_classify_args(p9u, tda, 0);
    let x_lea = xa_be_x64_leaf_u_assemble(
        "f",
        p7u,
        vec![
            vec![
                vec![0, ".Lleaf_f"],
                vec![3, 5, -16, 7],
                vec![2, 11, 5, 16],
                vec![14, 10, 11, 0],
                vec![3, 5, -16, 10],
                vec![2, 0, 5, -16],
                vec![23, 0, 11],
                vec![21]
            ],
            1,
            None,
            16,
            8,
            hx1
        ],
        tdx,
        t7u,
        c7x
    );
    let x_id = xa_be_x64_leaf_u_assemble(
        "f",
        p7u,
        vec![
            vec![
                vec![0, ".Lleaf_f"],
                vec![3, 5, -16, 7],
                vec![2, 11, 5, 16],
                vec![14, 11, 11, 0],
                vec![3, 5, -16, 11],
                vec![2, 0, 5, -16],
                vec![23, 0, 11],
                vec![21]
            ],
            1,
            None,
            16,
            8,
            hx1
        ],
        tdx,
        t7u,
        c7x
    );
    let x_fpr = xa_be_x64_leaf_u_assemble(
        "f",
        p7u,
        vec![
            vec![
                vec![0, ".Lleaf_f"],
                vec![3, 5, -16, 7],
                vec![2, 11, 5, 16],
                vec![79, 0, 11],
                vec![96, 5, -16, 0],
                vec![2, 0, 5, -16],
                vec![23, 0, 11],
                vec![21]
            ],
            1,
            None,
            16,
            8,
            hx1
        ],
        tdx,
        t7u,
        c7x
    );
    let x_cmov = xa_be_x64_leaf_u_assemble(
        "f",
        p7u,
        vec![
            vec![
                vec![0, ".Lleaf_f"],
                vec![3, 5, -16, 7],
                vec![2, 11, 5, 16],
                vec![28, 0, 0],
                vec![76, "ne", 10, 11],
                vec![3, 5, -16, 10],
                vec![2, 0, 5, -16],
                vec![23, 0, 11],
                vec![21]
            ],
            1,
            None,
            16,
            8,
            hx1
        ],
        tdx,
        t7u,
        c7x
    );
    let x_m32 = xa_be_x64_leaf_u_assemble(
        "f",
        p7u,
        vec![
            vec![
                vec![0, ".Lleaf_f"],
                vec![3, 5, -16, 7],
                vec![2, 11, 5, 16],
                vec![56, 10, 11],
                vec![3, 5, -16, 10],
                vec![2, 0, 5, -16],
                vec![23, 0, 11],
                vec![21]
            ],
            1,
            None,
            16,
            8,
            hx1
        ],
        tdx,
        t7u,
        c7x
    );
    let x_kill = xa_be_x64_leaf_u_assemble(
        "f",
        p7u,
        vec![
            vec![
                vec![0, ".Lleaf_f"],
                vec![3, 5, -16, 7],
                vec![2, 11, 5, 16],
                vec![2, 0, 5, -16],
                vec![23, 0, 11],
                vec![4, 11, 0],
                vec![3, 5, -16, 0],
                vec![21]
            ],
            1,
            None,
            16,
            8,
            hx1
        ],
        tdx,
        t7u,
        c7x
    );
    let x_rsp = xa_be_x64_leaf_u_assemble(
        "f",
        p7u,
        vec![
            vec![
                vec![0, ".Lleaf_f"],
                vec![3, 5, -16, 7],
                vec![2, 11, 5, 16],
                vec![3, 4, 0, 11],
                vec![2, 0, 5, -16],
                vec![23, 0, 11],
                vec![21]
            ],
            1,
            None,
            16,
            8,
            hx1
        ],
        tdx,
        t7u,
        c7x
    );
    let x_t2_ok = xa_be_x64_leaf_u_assemble(
        "f",
        p7u,
        vec![
            vec![
                vec![0, ".Lleaf_f"],
                vec![3, 5, -16, 7],
                vec![2, 11, 5, 16],
                vec![2, 0, 5, -16],
                vec![28, 0, 0],
                vec![5, "e", ".Lleaf_bail_f"],
                vec![23, 0, 11],
                vec![21]
            ],
            2,
            None,
            16,
            8,
            hx1
        ],
        tdx,
        t7u,
        c7x
    );
    let x_t2_bad = xa_be_x64_leaf_u_assemble(
        "f",
        p7u,
        vec![
            vec![
                vec![0, ".Lleaf_f"],
                vec![3, 5, -16, 7],
                vec![2, 11, 5, 16],
                vec![2, 0, 5, -16],
                vec![28, 0, 0],
                vec![5, "e", ".Lleaf_bail_f"],
                vec![79, 0, 11],
                vec![96, 5, -16, 0],
                vec![23, 0, 11],
                vec![21]
            ],
            2,
            None,
            16,
            8,
            hx1
        ],
        tdx,
        t7u,
        c7x
    );
    let a_add0 = xa_be_a64_leaf_u_assemble(
        "f",
        p9u,
        vec![
            vec![
                vec![sym("lbl"), ".Lleaf_f"],
                vec![sym("stur-x"), 0, 29, -16],
                vec![sym("ldr-x"), 16, 29, 16],
                vec![sym("add-i"), 9, 16, 0],
                vec![sym("stur-x"), 9, 29, -16],
                vec![sym("ldur-x"), 0, 29, -16],
                vec![sym("add-r"), 0, 0, 16],
                vec![sym("ret")]
            ],
            1,
            None,
            16,
            8,
            hx1
        ],
        t9u,
        c9a
    );
    let a_id = xa_be_a64_leaf_u_assemble(
        "f",
        p9u,
        vec![
            vec![
                vec![sym("lbl"), ".Lleaf_f"],
                vec![sym("stur-x"), 0, 29, -16],
                vec![sym("ldr-x"), 16, 29, 16],
                vec![sym("add-i"), 16, 16, 0],
                vec![sym("stur-x"), 16, 29, -16],
                vec![sym("ldur-x"), 0, 29, -16],
                vec![sym("add-r"), 0, 0, 16],
                vec![sym("ret")]
            ],
            1,
            None,
            16,
            8,
            hx1
        ],
        t9u,
        c9a
    );
    let a_fpr = xa_be_a64_leaf_u_assemble(
        "f",
        p9u,
        vec![
            vec![
                vec![sym("lbl"), ".Lleaf_f"],
                vec![sym("stur-x"), 0, 29, -16],
                vec![sym("ldr-x"), 16, 29, 16],
                vec![sym("fmov-dx"), 0, 16],
                vec![sym("stur-d"), 0, 29, -16],
                vec![sym("ldur-x"), 0, 29, -16],
                vec![sym("add-r"), 0, 0, 16],
                vec![sym("ret")]
            ],
            1,
            None,
            16,
            8,
            hx1
        ],
        t9u,
        c9a
    );
    let a_orr = xa_be_a64_leaf_u_assemble(
        "f",
        p9u,
        vec![
            vec![
                vec![sym("lbl"), ".Lleaf_f"],
                vec![sym("stur-x"), 0, 29, -16],
                vec![sym("ldr-x"), 16, 29, 16],
                vec![sym("orr-r"), 9, 31, 16],
                vec![sym("stur-x"), 9, 29, -16],
                vec![sym("ldur-x"), 0, 29, -16],
                vec![sym("add-r"), 0, 0, 16],
                vec![sym("ret")]
            ],
            1,
            None,
            16,
            8,
            hx1
        ],
        t9u,
        c9a
    );
    let a_csel = xa_be_a64_leaf_u_assemble(
        "f",
        p9u,
        vec![
            vec![
                vec![sym("lbl"), ".Lleaf_f"],
                vec![sym("stur-x"), 0, 29, -16],
                vec![sym("ldr-x"), 16, 29, 16],
                vec![sym("cmp-i"), 0, 0],
                vec![sym("csel"), 9, 16, 16, "eq"],
                vec![sym("stur-x"), 9, 29, -16],
                vec![sym("ldur-x"), 0, 29, -16],
                vec![sym("add-r"), 0, 0, 16],
                vec![sym("ret")]
            ],
            1,
            None,
            16,
            8,
            hx1
        ],
        t9u,
        c9a
    );
    let a_kill = xa_be_a64_leaf_u_assemble(
        "f",
        p9u,
        vec![
            vec![
                vec![sym("lbl"), ".Lleaf_f"],
                vec![sym("stur-x"), 0, 29, -16],
                vec![sym("ldr-x"), 16, 29, 16],
                vec![sym("ldur-x"), 0, 29, -16],
                vec![sym("add-r"), 0, 0, 16],
                vec![sym("movz"), 16, 0, 0],
                vec![sym("stur-x"), 0, 29, -16],
                vec![sym("ret")]
            ],
            1,
            None,
            16,
            8,
            hx1
        ],
        t9u,
        c9a
    );
    let a_sp = xa_be_a64_leaf_u_assemble(
        "f",
        p9u,
        vec![
            vec![
                vec![sym("lbl"), ".Lleaf_f"],
                vec![sym("stur-x"), 0, 29, -16],
                vec![sym("ldr-x"), 16, 29, 16],
                vec![sym("str-x"), 16, 31, 0],
                vec![sym("ldur-x"), 0, 29, -16],
                vec![sym("add-r"), 0, 0, 16],
                vec![sym("ret")]
            ],
            1,
            None,
            16,
            8,
            hx1
        ],
        t9u,
        c9a
    );
    let a_t2_ok = xa_be_a64_leaf_u_assemble(
        "f",
        p9u,
        vec![
            vec![
                vec![sym("lbl"), ".Lleaf_f"],
                vec![sym("stur-x"), 0, 29, -16],
                vec![sym("ldr-x"), 16, 29, 16],
                vec![sym("ldur-x"), 0, 29, -16],
                vec![sym("cbz"), 0, ".Lleaf_bail_f"],
                vec![sym("add-r"), 0, 0, 16],
                vec![sym("ret")]
            ],
            2,
            None,
            16,
            8,
            hx1
        ],
        t9u,
        c9a
    );
    let a_t2_bad = xa_be_a64_leaf_u_assemble(
        "f",
        p9u,
        vec![
            vec![
                vec![sym("lbl"), ".Lleaf_f"],
                vec![sym("stur-x"), 0, 29, -16],
                vec![sym("ldr-x"), 16, 29, 16],
                vec![sym("ldur-x"), 0, 29, -16],
                vec![sym("cbz"), 0, ".Lleaf_bail_f"],
                vec![sym("fmov-dx"), 0, 16],
                vec![sym("stur-d"), 0, 29, -16],
                vec![sym("add-r"), 0, 0, 16],
                vec![sym("ret")]
            ],
            2,
            None,
            16,
            8,
            hx1
        ],
        t9u,
        c9a
    );
    vec![
        vec!["w4a3-r4-neg-x64-asm-lea-copy-priv-store", x_lea, None],
        vec!["w4a3-r4-neg-x64-asm-inplace-lea-id-priv-store", x_id, None],
        vec!["w4a3-r4-neg-x64-asm-gpr-fpr-movsd-priv-store", x_fpr, None],
        vec!["w4a3-r4-neg-x64-asm-cmov-copy-priv-store", x_cmov, None],
        vec!["w4a3-r4-neg-x64-asm-mov32-copy-priv-store", x_m32, None],
        vec!["w4a3-r4-neg-x64-asm-kill-then-priv-store", x_kill, None],
        vec!["w4a3-r4-neg-x64-asm-rsp-priv-store", x_rsp, None],
        vec![
            "w4a3-r4-pos-x64-asm-t2-genuine-forwarded-r11",
            ((!x_t2_ok.is_none()) && al_eq(x_t2_ok[0], sym("leaf-clone"))),
            true
        ],
        vec!["w4a3-r4-neg-x64-asm-t2-priv-store-after-bail", x_t2_bad, None],
        vec!["w4a3-r4-neg-a64-asm-add0-copy-priv-store", a_add0, None],
        vec!["w4a3-r4-neg-a64-asm-inplace-add0-id-priv-store", a_id, None],
        vec!["w4a3-r4-neg-a64-asm-gpr-fpr-sturd-priv-store", a_fpr, None],
        vec!["w4a3-r4-neg-a64-asm-orr-xzr-copy-priv-store", a_orr, None],
        vec!["w4a3-r4-neg-a64-asm-csel-copy-priv-store", a_csel, None],
        vec!["w4a3-r4-neg-a64-asm-kill-then-priv-store", a_kill, None],
        vec!["w4a3-r4-neg-a64-asm-sp-priv-store", a_sp, None],
        vec![
            "w4a3-r4-pos-a64-asm-t2-genuine-forwarded-x16",
            ((!a_t2_ok.is_none()) && al_eq(a_t2_ok[0], sym("leaf-clone"))),
            true
        ],
        vec!["w4a3-r4-neg-a64-asm-t2-priv-store-after-bail", a_t2_bad, None]
    ]
}

/// Wave 4C Part A/B unit regressions: loop-header constant offset `(l.le (l.add X k) B)` (wrap/zero-trip/non-8-aligned
/// negatives), R10m jump-chain merge & chronological effect accounting, R1b constant-BigInt comparison collapse,
/// ordered W2 division witnesses + `cmov`/`csel` zwalk + AArch64 `ccmp-i` chain + verified non-trapping div in PRE.
pub fn xa_be_leaf_stc_w4c_air_cases() -> Val {
    let off_ok = xa_be_leaf_st_an(
        "(air-module m (func f ((n val)) -> (val) (block entry ((n val)) (= (z val) (h.const (i 1))) (jump hd z)) (block hd ((x val)) (= (w i64) (l.val.bits x)) (= (w1 i64) (l.add w (i 32))) (= (c b1) (l.le w1 (i 2048))) (br c body done)) (block body () (= (w2 i64) (l.add w (i 32))) (= (x2 val) (l.fix.word w2)) (jump hd x2)) (block done () (ret x))))",
        vec![cons("n", "tagged-61-signed")]
    );
    let off_n8 = xa_be_leaf_st_an(
        "(air-module m (func f ((n val)) -> (val) (block entry ((n val)) (= (z val) (h.const (i 0))) (jump hd z)) (block hd ((x val)) (= (w i64) (l.val.bits x)) (= (w1 i64) (l.add w (i 4))) (= (c b1) (l.lt w1 (i 8))) (br c body done)) (block body () (= (w2 i64) (l.add w (i 8))) (= (x2 val) (l.fix.word w2)) (jump hd x2)) (block done () (ret x))))",
        vec![cons("n", "tagged-61-signed")]
    );
    let off_wrap = xa_be_leaf_st_an(
        "(air-module m (func f ((n val)) -> (val) (block entry ((n val)) (jump hd (i 9223372036854775800))) (block hd ((x i64)) (= (w1 i64) (l.add x (i 32))) (= (c b1) (l.lt w1 (i 100))) (br c body done)) (block body () (= (x2 i64) (l.add x (i 8))) (jump hd x2)) (block done () (ret n))))",
        vec![cons("n", "tagged-61-signed")]
    );
    let r1b_src = concat("(air-module m (data bi_lo bigint -9223372036854775808) (data bi_hi bigint 9223372036854775807)", " (func f ((x val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn))", "  (block entry ((x val)) (= (k val) (h.const (data bi_lo))) (= (wx i64) (l.val.bits x)) (= (wk i64) (l.val.bits k))", "   (= (o i64) (l.or wx wk)) (= (t1 i64) (l.and o (i 7))) (= (c b1) (l.eq t1 (i 0))) (br c f1 c1))", "  (block f1 () (= (cf b1) (l.ge wx wk)) (br cf ok bad))", "  (block c1 () (attrs cold) (= (rv val) (call.rt (sym rt_b_ge) x k)) (= (rw i64) (l.val.bits rv)) (= (rc b1) (l.ne rw (i 7))) (br rc ok bad))", "  (block ok () (= (k2 val) (h.const (data bi_hi))) (= (wk2 i64) (l.val.bits k2)) (= (o2 i64) (l.or wx wk2))", "   (= (t2 i64) (l.and o2 (i 7))) (= (c2 b1) (l.eq t2 (i 0))) (br c2 f2 c2b))", "  (block f2 () (= (cf2 b1) (l.gt wx wk2)) (br cf2 bad retok))", "  (block c2b () (attrs cold) (= (rv2 val) (call.rt (sym rt_b_gt) x k2)) (= (rw2 i64) (l.val.bits rv2)) (= (rc2 b1) (l.ne rw2 (i 7))) (br rc2 bad retok))", "  (block retok () (ret x))", "  (block bad () (= (m val) (h.const (i -1))) (ret m))))");
    let r1b_mod = tail(xa_air_parse_str(r1b_src));
    let r1b_fn = head(xa_air_mod_funcs(r1b_mod));
    let r1b_md = xa_be_leaf_mod_data_pack(xa_air_mod_data(r1b_mod));
    let r1b_ok = xa_be_leaf_unify_data(r1b_fn, vec![cons("x", "i64")], "i64", r1b_md);
    let r1b_nomd = xa_be_leaf_unify_data(r1b_fn, vec![cons("x", "i64")], "i64", None);
    let r1b_inrng = xa_be_leaf_mod_data_pack(vec![vec!["bi_fx", "bigint", 42]]);
    let m_cold = xa_be_leaf_rw_of_fn(
        xa_be_leaf_st_fn(
            "(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (jump c)) (block c () (attrs cold) (ret x))))",
            ""
        ),
        vec![cons("x", "i64")],
        "i64"
    );
    let m_conv = map_put(xa_be_leaf_rw_of_fn(
        xa_be_leaf_st_fn(
            "(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (jump b)) (block b () (ret x))))",
            ""
        ),
        vec![cons("x", "i64")],
        "i64"
    ), "conv", map_put(HashMap::new(), "b", true));
    vec![
        vec!["w4c-iv-hdr-off-body", xa_be_leaf_st_av(off_ok, "body", "x"), vec![8, 2016, true]],
        vec!["w4c-iv-hdr-off-hdr", xa_be_leaf_st_av(off_ok, "hd", "x"), vec![8, 2048, true]],
        vec![
            "w4c-iv-hdr-off-non8-not-zerotrip",
            xa_be_leaf_iv_reached_p(off_n8, xa_be_leaf_iv_bidx(off_n8, "body")),
            true
        ],
        vec![
            "w4c-iv-hdr-off-wrap-unmatched",
            vec![
                xa_be_leaf_iv_lo(xa_be_leaf_iv_base(off_wrap, "x")),
                xa_be_leaf_iv_reached_p(off_wrap, xa_be_leaf_iv_bidx(off_wrap, "body"))
            ],
            vec![xa_be_leaf_iv_smin(), true]
        ],
        vec![
            "w4c-r1b-bigint-bounds-unifies",
            (pairp(r1b_ok) && (xa_be_leaf_st_nbail(nth(1, r1b_ok)) == 0)),
            true
        ],
        vec!["w4c-r1b-no-data-declines", r1b_nomd, None],
        vec!["w4c-r1b-inrange-bigint-excluded", xa_be_leaf_md_bigs(r1b_inrng).contains_key("bi_fx"), None],
        vec!["w4c-r10m-refuses-cold-target", xa_be_leaf_rw_r10m(m_cold, "entry"), sym("fail")],
        vec!["w4c-r10m-refuses-post-r6-conv", xa_be_leaf_rw_r10m(m_conv, "entry"), sym("fail")],
        vec![
            "w4c-eff-replay-rejects-double-merge",
            xa_be_leaf_ub_effects_ok_p(
                xa_be_leaf_st_fn(
                    "(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (jump b)) (block b () (ret x))))",
                    ""
                ),
                xa_be_leaf_st_fn("(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (ret x))))", ""),
                vec![vec![sym("r10m"), "entry", "b"], vec![sym("r10m"), "entry", "b"]]
            ),
            None
        ]
    ]
}

/// Wave 4C MIR regressions: ordered W2 witnesses on x86-64 & AArch64, `same-val-p` copy aliases, AArch64 `ccmp-i`
/// chains, `cmov`/`csel` zwalk, and verified non-trapping division in PRE (`div-pre-ok-p = t` vs `nil`).
pub fn xa_be_leaf_stc_w4c_mir_cases() -> Val {
    let x_le = vec![
        vec![0, ".L0"],
        vec![28, 6, 6],
        vec![5, "le", ".Lb"],
        vec![1, 1, 6],
        vec![36, 1, 3],
        vec![1, 11, 1],
        vec![163, 2, 2],
        vec![65, 11, vec![sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("gpr"), 1)]],
        vec![21]
    ];
    let x_alias = vec![
        vec![0, ".L0"],
        vec![1, 1, 2],
        vec![28, 2, 2],
        vec![5, "le", ".Lb"],
        vec![4, 2, 0],
        vec![1, 8, 1],
        vec![36, 8, 3],
        vec![1, 11, 8],
        vec![163, 2, 2],
        vec![65, 11, vec![sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("gpr"), 8)]],
        vec![21]
    ];
    let x_alias_bad = vec![
        vec![0, ".L0"],
        vec![1, 1, 2],
        vec![28, 2, 2],
        vec![4, 1, 0],
        vec![5, "le", ".Lb"],
        vec![1, 8, 1],
        vec![36, 8, 3],
        vec![1, 11, 8],
        vec![163, 2, 2],
        vec![65, 11, vec![sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("gpr"), 8)]],
        vec![21]
    ];
    let x_cmov = vec![
        vec![0, ".L0"],
        vec![4, 1, 800],
        vec![28, 6, 6],
        vec![76, "g", 1, 6],
        vec![28, 1, 1],
        vec![5, "e", ".Lb"],
        vec![36, 1, 3],
        vec![1, 11, 1],
        vec![163, 2, 2],
        vec![65, 11, vec![sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("gpr"), 1)]],
        vec![21]
    ];
    let x_cmov_bad = vec![
        vec![0, ".L0"],
        vec![4, 1, 801],
        vec![28, 6, 6],
        vec![76, "g", 1, 6],
        vec![28, 1, 1],
        vec![5, "e", ".Lb"],
        vec![36, 1, 3],
        vec![1, 11, 1],
        vec![163, 2, 2],
        vec![65, 11, vec![sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("gpr"), 1)]],
        vec![21]
    ];
    let a_ccmp = vec![
        vec![sym("lbl"), ".L0"],
        vec![sym("cmp-i"), 0, 0],
        vec![sym("ccmp-i"), 1, 0, 4, "gt"],
        vec![sym("bcond"), "le", ".Lb"],
        vec![sym("sbfm"), 2, 1, 3, 63],
        vec![sym("sdiv"), 3, 0, 2, vec![sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("gpr"), 2)]],
        vec![sym("ret")]
    ];
    let a_ccmp_first = vec![
        vec![sym("lbl"), ".L0"],
        vec![sym("cmp-i"), 0, 0],
        vec![sym("ccmp-i"), 1, 0, 4, "gt"],
        vec![sym("bcond"), "le", ".Lb"],
        vec![sym("sbfm"), 2, 0, 3, 63],
        vec![sym("sdiv"), 3, 1, 2, vec![sym("xa-div"), "q", cons(sym("gpr"), 1), cons(sym("gpr"), 2)]],
        vec![sym("ret")]
    ];
    let a_ccmp_pos_ctrl = vec![
        vec![sym("lbl"), ".L0"],
        vec![sym("cmp-i"), 0, 0],
        vec![sym("ccmp-i"), 1, 0, 4, "gt"],
        vec![sym("bcond"), "le", ".Lb"],
        vec![sym("sdiv"), 3, 1, 0, vec![sym("xa-div"), "q", cons(sym("gpr"), 1), cons(sym("gpr"), 0)]],
        vec![sym("ret")]
    ];
    let a_ccmp_bad = vec![
        vec![sym("lbl"), ".L0"],
        vec![sym("cmp-i"), 0, 0],
        vec![sym("ccmp-i"), 1, 0, 0, "gt"],
        vec![sym("bcond"), "le", ".Lb"],
        vec![sym("sbfm"), 2, 1, 3, 63],
        vec![sym("sdiv"), 3, 0, 2, vec![sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("gpr"), 2)]],
        vec![sym("ret")]
    ];
    let a_ccmp_mi = vec![
        vec![sym("lbl"), ".L0"],
        vec![sym("cmp-i"), 0, 0],
        vec![sym("ccmp-i"), 1, 0, 8, "gt"],
        vec![sym("bcond"), "mi", ".Lt"],
        vec![sym("b"), ".Lb"],
        vec![sym("lbl"), ".Lt"],
        vec![sym("sdiv"), 3, 1, 0, vec![sym("xa-div"), "q", cons(sym("gpr"), 1), cons(sym("gpr"), 0)]],
        vec![sym("ret")]
    ];
    let a_ccmp_mi_asr = vec![
        vec![sym("lbl"), ".L0"],
        vec![sym("cmp-i"), 0, 0],
        vec![sym("ccmp-i"), 1, 0, 8, "gt"],
        vec![sym("bcond"), "mi", ".Lt"],
        vec![sym("b"), ".Lb"],
        vec![sym("lbl"), ".Lt"],
        vec![sym("sbfm"), 2, 0, 3, 63],
        vec![sym("sdiv"), 3, 1, 2, vec![sym("xa-div"), "q", cons(sym("gpr"), 1), cons(sym("gpr"), 2)]],
        vec![sym("ret")]
    ];
    let a_ccmp_pl = vec![
        vec![sym("lbl"), ".L0"],
        vec![sym("cmp-i"), 0, 0],
        vec![sym("ccmp-i"), 1, 0, 0, "gt"],
        vec![sym("bcond"), "pl", ".Lt"],
        vec![sym("b"), ".Lb"],
        vec![sym("lbl"), ".Lt"],
        vec![sym("sdiv"), 3, 1, 0, vec![sym("xa-div"), "q", cons(sym("gpr"), 1), cons(sym("gpr"), 0)]],
        vec![sym("ret")]
    ];
    let a_ccmp_e = vec![
        vec![sym("lbl"), ".L0"],
        vec![sym("cmp-i"), 0, 0],
        vec![sym("ccmp-i"), 1, 0, 4, "gt"],
        vec![sym("bcond"), "e", ".Lt"],
        vec![sym("b"), ".Lb"],
        vec![sym("lbl"), ".Lt"],
        vec![sym("sdiv"), 3, 1, 0, vec![sym("xa-div"), "q", cons(sym("gpr"), 1), cons(sym("gpr"), 0)]],
        vec![sym("ret")]
    ];
    let a_ccmp_vs = vec![
        vec![sym("lbl"), ".L0"],
        vec![sym("cmp-i"), 0, 0],
        vec![sym("ccmp-i"), 1, 0, 1, "gt"],
        vec![sym("bcond"), "vs", ".Lt"],
        vec![sym("b"), ".Lb"],
        vec![sym("lbl"), ".Lt"],
        vec![sym("sdiv"), 3, 1, 0, vec![sym("xa-div"), "q", cons(sym("gpr"), 1), cons(sym("gpr"), 0)]],
        vec![sym("ret")]
    ];
    let a_ccmp_al = vec![
        vec![sym("lbl"), ".L0"],
        vec![sym("cmp-i"), 0, 0],
        vec![sym("ccmp-i"), 1, 0, 0, "gt"],
        vec![sym("bcond"), "al", ".Lt"],
        vec![sym("b"), ".Lb"],
        vec![sym("lbl"), ".Lt"],
        vec![sym("sdiv"), 3, 1, 0, vec![sym("xa-div"), "q", cons(sym("gpr"), 1), cons(sym("gpr"), 0)]],
        vec![sym("ret")]
    ];
    let a_alias = vec![
        vec![sym("lbl"), ".L0"],
        vec![sym("mov-rr"), 19, 0],
        vec![sym("cmp-i"), 0, 0],
        vec![sym("bcond"), "le", ".Lb"],
        vec![sym("movz"), 0, 5, 0],
        vec![sym("sbfm"), 2, 19, 3, 63],
        vec![sym("sdiv"), 3, 1, 2, vec![sym("xa-div"), "q", cons(sym("gpr"), 1), cons(sym("gpr"), 2)]],
        vec![sym("ret")]
    ];
    let a_csel = vec![
        vec![sym("lbl"), ".L0"],
        vec![sym("movz"), 2, 800, 0],
        vec![sym("cmp-i"), 1, 0],
        vec![sym("csel"), 3, 2, 1, "gt"],
        vec![sym("cbz"), 3, ".Lb"],
        vec![sym("sbfm"), 4, 3, 3, 63],
        vec![sym("sdiv"), 0, 0, 4, vec![sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("gpr"), 4)]],
        vec![sym("ret")]
    ];
    let a_csel_bad = vec![
        vec![sym("lbl"), ".L0"],
        vec![sym("movz"), 2, 801, 0],
        vec![sym("cmp-i"), 1, 0],
        vec![sym("csel"), 3, 2, 1, "gt"],
        vec![sym("cbz"), 3, ".Lb"],
        vec![sym("sbfm"), 4, 3, 3, 63],
        vec![sym("sdiv"), 0, 0, 4, vec![sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("gpr"), 4)]],
        vec![sym("ret")]
    ];
    vec![
        vec![
            "w4c-x64-w2-test-jle-accepted",
            xa_be_x64_leaf_div_ok_p(x_le, vec![cons("q", cons(sym("w2"), true))], vec![6]),
            true
        ],
        vec![
            "w4c-x64-w2-cmp-neg1-jle-rejected",
            xa_be_x64_leaf_div_ok_p(
                vec![
                    vec![0, ".L0"],
                    vec![10, 6, -1],
                    vec![5, "le", ".Lb"],
                    vec![1, 11, 6],
                    vec![163, 2, 2],
                    vec![65, 11, vec![sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("gpr"), 6)]],
                    vec![21]
                ],
                vec![vec!["q", sym("w2")]],
                vec![6]
            ),
            None
        ],
        vec![
            "w4c-x64-w2-cmp-0-jl-rejected",
            xa_be_x64_leaf_div_ok_p(
                vec![
                    vec![0, ".L0"],
                    vec![10, 6, 0],
                    vec![5, "l", ".Lb"],
                    vec![1, 11, 6],
                    vec![163, 2, 2],
                    vec![65, 11, vec![sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("gpr"), 6)]],
                    vec![21]
                ],
                vec![vec!["q", sym("w2")]],
                vec![6]
            ),
            None
        ],
        vec![
            "w4c-x64-w2-sar-jle-rejected",
            xa_be_x64_leaf_div_ok_p(
                vec![
                    vec![0, ".L0"],
                    vec![36, 6, 3],
                    vec![5, "le", ".Lb"],
                    vec![1, 11, 6],
                    vec![163, 2, 2],
                    vec![65, 11, vec![sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("gpr"), 6)]],
                    vec![21]
                ],
                vec![vec!["q", sym("w2")]],
                vec![6]
            ),
            None
        ],
        vec![
            "w4c-x64-w2-copy-alias-accepted",
            xa_be_x64_leaf_div_ok_p(x_alias, vec![cons("q", cons(sym("w2"), true))], vec![2]),
            true
        ],
        vec![
            "w4c-x64-w2-copy-alias-clobbered-rejected",
            xa_be_x64_leaf_div_ok_p(x_alias_bad, vec![cons("q", cons(sym("w2"), true))], vec![2]),
            None
        ],
        vec![
            "w4c-x64-zwalk-cmov-accepted",
            xa_be_x64_leaf_div_ok_p(x_cmov, vec![cons("q", cons(sym("w2"), true))], vec![6]),
            true
        ],
        vec![
            "w4c-x64-zwalk-cmov-nonz-rejected",
            xa_be_x64_leaf_div_ok_p(x_cmov_bad, vec![cons("q", cons(sym("w2"), true))], vec![6]),
            None
        ],
        vec![
            "w4c-a64-w2-ccmp-second-accepted",
            xa_be_a64_leaf_div_ok_p(a_ccmp, vec![cons("q", cons(sym("w2"), true))], vec![0, 1]),
            true
        ],
        vec![
            "w4c-a64-w2-ccmp-first-accepted",
            xa_be_a64_leaf_div_ok_p(a_ccmp_first, vec![cons("q", cons(sym("w2"), true))], vec![0, 1]),
            true
        ],
        vec![
            "w4c-a64-w2-ccmp-gt-ble-pos-control",
            xa_be_a64_leaf_div_ok_p(a_ccmp_pos_ctrl, vec![vec!["q", sym("w2")]], vec![0, 1]),
            true
        ],
        vec![
            "w4c-a64-w2-ccmp-wrong-nzcv-rejected",
            xa_be_a64_leaf_div_ok_p(a_ccmp_bad, vec![cons("q", cons(sym("w2"), true))], vec![0, 1]),
            None
        ],
        vec![
            "w4c-a64-w2-ccmp-unknown-mi-rejected",
            xa_be_a64_leaf_div_ok_p(a_ccmp_mi, vec![vec!["q", sym("w2")]], vec![0, 1]),
            None
        ],
        vec![
            "w4c-a64-w2-ccmp-unknown-mi-asr-rejected",
            xa_be_a64_leaf_div_ok_p(a_ccmp_mi_asr, vec![cons("q", cons(sym("w2"), true))], vec![0, 1]),
            None
        ],
        vec![
            "w4c-a64-w2-ccmp-unknown-pl-rejected",
            xa_be_a64_leaf_div_ok_p(a_ccmp_pl, vec![vec!["q", sym("w2")]], vec![0, 1]),
            None
        ],
        vec![
            "w4c-a64-w2-ccmp-alias-e-rejected",
            xa_be_a64_leaf_div_ok_p(a_ccmp_e, vec![vec!["q", sym("w2")]], vec![0, 1]),
            None
        ],
        vec![
            "w4c-a64-w2-ccmp-unknown-vs-rejected",
            xa_be_a64_leaf_div_ok_p(a_ccmp_vs, vec![vec!["q", sym("w2")]], vec![0, 1]),
            None
        ],
        vec![
            "w4c-a64-w2-ccmp-unknown-al-rejected",
            xa_be_a64_leaf_div_ok_p(a_ccmp_al, vec![vec!["q", sym("w2")]], vec![0, 1]),
            None
        ],
        vec![
            "w4c-a64-reg31-same-val-rejected",
            xa_be_a64_leaf_same_val_p(
                xa_air_list_to_vec(vec![vec![sym("lbl"), ".L0"], vec![sym("mov-rr"), 0, 31]]),
                1,
                31,
                31
            ),
            None
        ],
        vec!["w4c-a64-reg31-cmp-reg-rejected", xa_be_a64_leaf_cmp_reg(vec![sym("cmp-i"), 31, 0]), None],
        vec![
            "w4c-a64-w2-cmp-1-blt-rejected",
            xa_be_a64_leaf_div_ok_p(
                vec![
                    vec![sym("lbl"), ".L0"],
                    vec![sym("cmp-i"), 1, 1],
                    vec![sym("bcond"), "ge", ".Lb"],
                    vec![sym("udiv"), 0, 0, 1, vec![sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("gpr"), 1)]],
                    vec![sym("ret")]
                ],
                vec![vec!["q", sym("w2")]],
                vec![1]
            ),
            None
        ],
        vec![
            "w4c-a64-w2-copy-alias-accepted",
            xa_be_a64_leaf_div_ok_p(a_alias, vec![cons("q", cons(sym("w2"), true))], vec![0, 1]),
            true
        ],
        vec![
            "w4c-a64-zwalk-csel-accepted",
            xa_be_a64_leaf_div_ok_p(a_csel, vec![cons("q", cons(sym("w2"), true))], vec![1]),
            true
        ],
        vec![
            "w4c-a64-zwalk-csel-nonz-rejected",
            xa_be_a64_leaf_div_ok_p(a_csel_bad, vec![cons("q", cons(sym("w2"), true))], vec![1]),
            None
        ],
        vec![
            "w4c-x64-pre-div-verified-accepted",
            xa_be_leaf_prefix_ok_ex2_p(
                xa_air_list_to_vec(vec![vec![0, ".L0"], vec![163, 2, 2], vec![65, 11], vec![7, ".Lb"]]),
                "x86-64",
                ".Lb",
                None,
                -4096,
                0,
                None,
                true
            ),
            true
        ],
        vec![
            "w4c-x64-pre-div-unverified-rejected",
            xa_be_leaf_prefix_ok_ex2_p(
                xa_air_list_to_vec(vec![vec![0, ".L0"], vec![163, 2, 2], vec![65, 11], vec![7, ".Lb"]]),
                "x86-64",
                ".Lb",
                None,
                -4096,
                0,
                None,
                None
            ),
            None
        ],
        vec![
            "w4c-a64-pre-sdiv-verified-accepted",
            xa_be_leaf_prefix_ok_ex2_p(
                xa_air_list_to_vec(vec![vec![sym("lbl"), ".L0"], vec![sym("sdiv"), 0, 0, 1], vec![sym("b"), ".Lb"]]),
                "aarch64",
                ".Lb",
                None,
                -256,
                0,
                None,
                true
            ),
            true
        ],
        vec![
            "w4c-a64-pre-sdiv-unverified-rejected",
            xa_be_leaf_prefix_ok_ex2_p(
                xa_air_list_to_vec(vec![vec![sym("lbl"), ".L0"], vec![sym("sdiv"), 0, 0, 1], vec![sym("b"), ".Lb"]]),
                "aarch64",
                ".Lb",
                None,
                -256,
                0,
                None,
                None
            ),
            None
        ]
    ]
}

/// Wave 4D AIR-L unit & adversarial negatives: multi-value exact-arity splicing (+ arity mismatch / root-mv / mutated
/// return rejection), R5u immediate bounds (0, 2^60-1 vs 2^60, -1), R5u64 closed-network u64 box/unbox + <0 + mod
/// collapse (+ escape / unguarded divisor / forged R5u64add op rejection), R1bt BigInt tag-6 fold (+ non-BigInt data
/// rejection), and x86-64 / AArch64 leaf-index alignment skip.
pub fn xa_be_leaf_stc_w4d_air_cases() -> Val {
    let mv_ok = concat("(air-module m", " (func pair ((a val) (b val)) -> (val val)", "  (block e ((a val) (b val)) (= (wa i64) (l.val.bits a)) (= (wb i64) (l.val.bits b))", "   (= (s i64) (l.add wa wb)) (= (d i64) (l.sub wa wb))", "   (= (vs val) (l.fix.word s)) (= (vd val) (l.fix.word d)) (ret vs vd)))", " (func w ((x val) (y val)) -> (val)", "  (block e ((x val) (y val)) (= ((r0 val) (r1 val)) (call (sym pair) x y))", "   (= (w0 i64) (l.val.bits r0)) (= (w1 i64) (l.val.bits r1))", "   (= (q i64) (l.xor w0 w1)) (= (vq val) (l.fix.word q)) (ret vq))))");
    let mv_bad = concat("(air-module m", " (func tri ((a val)) -> (val val val) (block e ((a val)) (ret a a a)))", " (func w ((x val)) -> (val) (block e ((x val)) (= ((r0 val) (r1 val)) (call (sym tri) x)) (ret r0))))");
    let mv_root = "(air-module m (func id ((a val)) -> (val) (block e ((a val)) (ret a))) (func w ((x val)) -> (val val) (block e ((x val)) (= (y val) (call (sym id) x)) (ret y y))))";
    let sp_ok = xa_be_leaf_stc_mod_splice(mv_ok, "w");
    let sp_bad = xa_be_leaf_stc_mod_splice(mv_bad, "w");
    let sp_root = xa_be_leaf_stc_mod_splice(mv_root, "w");
    let r5u_ok = "(air-module m (func f ((x val)) -> (val) (attrs (effects read write alloc move hp trap div)) (block e ((x val)) (= (v val) (call.rt (sym rt_w1d_u64_to_val) (i 1152921504606846975))) (ret v))))";
    let r5u_ov = "(air-module m (func f ((x val)) -> (val) (attrs (effects read write alloc move hp trap div)) (block e ((x val)) (= (v val) (call.rt (sym rt_w1d_u64_to_val) (i 1152921504606846976))) (ret v))))";
    let r5u_neg = "(air-module m (func f ((x val)) -> (val) (attrs (effects read write alloc move hp trap div)) (block e ((x val)) (= (v val) (call.rt (sym rt_w1d_u64_to_val) (i -1))) (ret v))))";
    let r5u64_ok = concat("(air-module m (func f ((x val) (d val)) -> (val) (attrs (effects read write alloc move hp trap div))", " (block e ((x val) (d val)) (= (wx i64) (l.val.bits x)) (= (wd i64) (l.val.bits d))", "  (= (ok b1) (l.gt wd (i 0))) (br ok go bad))", " (block bad () (= (z val) (h.const (i 0))) (ret z))", " (block go () (= (u i64) (l.xor wx (i -1))) (= (bv val) (call.rt (sym rt_w1d_u64_to_val) u))", "  (= (w0 i64) (l.val.bits bv)) (= (ov i64) (l.or w0 wd)) (= (t0 i64) (l.and ov (i 7))) (= (c0 b1) (l.eq t0 (i 0))) (br c0 mfast mcold))", " (block mfast () (= (s0 i64) (l.sar w0 (i 3))) (= (s1 i64) (l.sar wd (i 3))) (= (rm i64) (l.srem s0 s1))", "  (= (rs i64) (l.shl rm (i 3))) (= (rv val) (l.fix.word rs)) (jump mjn rv))", " (block mcold () (attrs cold) (= (cm val) (call.rt (sym rt_mod2) bv d)) (jump mjn cm))", " (block mjn ((mr val)) (ret mr))))");
    let r5u64_esc = concat("(air-module m (func f ((x val)) -> (val) (attrs (effects read write alloc move hp trap div))", " (block e ((x val)) (= (wx i64) (l.val.bits x)) (= (u i64) (l.xor wx (i -1)))", "  (= (bv val) (call.rt (sym rt_w1d_u64_to_val) u)) (ret bv))))");
    let r5u64_unw = concat("(air-module m (func f ((x val) (d val)) -> (val) (attrs (effects read write alloc move hp trap div))", " (block e ((x val) (d val)) (= (wx i64) (l.val.bits x)) (= (wd i64) (l.val.bits d))", "  (= (u i64) (l.xor wx (i -1))) (= (bv val) (call.rt (sym rt_w1d_u64_to_val) u))", "  (= (w0 i64) (l.val.bits bv)) (= (ov i64) (l.or w0 wd)) (= (t0 i64) (l.and ov (i 7))) (= (c0 b1) (l.eq t0 (i 0))) (br c0 mfast mcold))", " (block mfast () (= (s0 i64) (l.sar w0 (i 3))) (= (s1 i64) (l.sar wd (i 3))) (= (rm i64) (l.srem s0 s1))", "  (= (rs i64) (l.shl rm (i 3))) (= (rv val) (l.fix.word rs)) (jump mjn rv))", " (block mcold () (attrs cold) (= (cm val) (call.rt (sym rt_mod2) bv d)) (jump mjn cm))", " (block mjn ((mr val)) (ret mr))))");
    let r1bt_mod = tail(xa_air_parse_str("(air-module m (data bi0 bigint 18446744073709551616) (func f ((x val)) -> (val) (block e ((x val)) (= (k val) (h.const (data bi0))) (= (wk i64) (l.val.bits k)) (= (tk i64) (l.and wk (i 7))) (= (ck b1) (l.eq tk (i 0))) (br ck bad ok)) (block bad () (ret k)) (block ok () (= (r val) (h.const (i 7))) (ret r))))"));
    let r1bt_str = tail(xa_air_parse_str("(air-module m (data s0 bytes \"abc\") (func f ((x val)) -> (val) (block e ((x val)) (= (k val) (h.const (data s0))) (= (wk i64) (l.val.bits k)) (= (tk i64) (l.and wk (i 7))) (= (ck b1) (l.eq tk (i 0))) (br ck bad ok)) (block bad () (ret k)) (block ok () (= (r val) (h.const (i 7))) (ret r))))"));
    let u_r5u64 = xa_be_leaf_st_unify(r5u64_ok, vec![cons("x", "i64"), cons("d", "i64")], "i64");
    let u_mv = if al_truthy(&(sp_ok)) {
        xa_be_leaf_unify_data(sp_ok, vec![cons("x", "i64"), cons("y", "i64")], "i64", None)
    } else {
        None
    };
    vec![
        vec!["w4d-mv-splice-2ret-ok", ((!sp_ok.is_none()) && pairp(u_mv)), true],
        vec!["w4d-mv-splice-arity-mismatch-rejects", sp_bad, None],
        vec!["w4d-mv-splice-root-2ret-rejects", sp_root, None],
        vec![
            "w4d-r5u-imm-max-fix-ok",
            pairp(xa_be_leaf_st_unify(r5u_ok, vec![cons("x", "i64")], "i64")),
            true
        ],
        vec!["w4d-r5u-imm-2p60-declines", xa_be_leaf_st_unify(r5u_ov, vec![cons("x", "i64")], "i64"), None],
        vec!["w4d-r5u-imm-neg1-declines", xa_be_leaf_st_unify(r5u_neg, vec![cons("x", "i64")], "i64"), None],
        vec!["w4d-r5u64-closed-mod-ok", pairp(u_r5u64), true],
        vec![
            "w4d-r5u64-escape-declines",
            xa_be_leaf_st_unify(r5u64_esc, vec![cons("x", "i64")], "i64"),
            None
        ],
        vec![
            "w4d-r5u64-unguarded-div-declines",
            xa_be_leaf_st_unify(r5u64_unw, vec![cons("x", "i64"), cons("d", "i64")], "i64"),
            None
        ],
        vec![
            "w4d-r5u64-forged-add-op-rejected",
            xa_be_leaf_ub_eff_replay(
                vec![vec![sym("r5u64add"), "go", "r", "l.sdiv", sym("add")]],
                map_put(HashMap::new(), "go", None),
                HashMap::new()
            ),
            sym("fail")
        ],
        vec![
            "w4d-r1bt-bigint-tag6-folds",
            pairp(
                xa_be_leaf_unify_data(
                    head(xa_air_mod_funcs(r1bt_mod)),
                    vec![cons("x", "i64")],
                    "i64",
                    xa_be_leaf_mod_data_pack(xa_air_mod_data(r1bt_mod))
                )
            ),
            true
        ],
        vec![
            "w4d-r1bt-nonbigint-bytes-declines",
            xa_be_leaf_unify_data(
                head(xa_air_mod_funcs(r1bt_str)),
                vec![cons("x", "i64")],
                "i64",
                xa_be_leaf_mod_data_pack(xa_air_mod_data(r1bt_str))
            ),
            None
        ],
        vec![
            "w4d-x64-first-lbl-skips-align",
            xa_be_x64_leaf_first_lbl(vec![vec![51], vec![191], vec![0, "xfn_9"], vec![21]]),
            "xfn_9"
        ],
        vec![
            "w4d-a64-first-lbl-skips-align",
            xa_be_a64_leaf_first_lbl(vec![vec![sym("align16")], vec![sym("align32")], vec![sym("lbl"), "xfn_9"], vec![sym("ret")]]),
            "xfn_9"
        ]
    ]
}

/// Wave 4D IV unit & adversarial negatives: checked `imp` (n > 0 => p >= 8) with derived sub-counts and non-ptr /
/// weak-guard negatives, binary-search midpoint convexity (`l.and -8` and `l.shl (l.sar d 4) 3` + overflow negative),
/// directional Cousot-Cousot widening, path-sensitive `l.select`, and `mask-rem` `floor8` negative.
pub fn xa_be_leaf_stc_w4d_iv_cases() -> Val {
    let imp_ok = concat("(air-module m (func f ((p val) (n val)) -> (val)", " (block e ((p val) (n val)) (= (wp i64) (l.val.bits p)) (= (wn i64) (l.val.bits n))", "  (= (cn b1) (l.lt wn (i 0))) (br cn bad chk))", " (block chk () (= (cp b1) (l.eq wp (i 0))) (br cp chk2 go))", " (block chk2 () (= (cz b1) (l.eq wn (i 0))) (br cz go bad))", " (block go () (= (en i64) (l.and wn (i -64))) (= (rm i64) (l.sub wn en)) (jump go2))", " (block go2 () (= (cr b1) (l.eq rm (i 0))) (br cr bad use))", " (block use () (ret p)) (block bad () (ret p))))");
    let imp_weak = concat("(air-module m (func f ((p val) (n val)) -> (val)", " (block e ((p val) (n val)) (= (wp i64) (l.val.bits p)) (= (wn i64) (l.val.bits n))", "  (= (cp b1) (l.eq wp (i 0))) (br cp chk2 go))", " (block chk2 () (= (cz b1) (l.ge wn (i 0))) (br cz go bad))", " (block go () (= (cr b1) (l.gt wn (i 0))) (br cr use bad))", " (block use () (ret p)) (block bad () (ret p))))");
    let bs_shl = concat("(air-module m (func f ((n val)) -> (val)", " (block e ((n val)) (= (z val) (h.const (i 0))) (= (h val) (h.const (i 128))) (jump hd z h))", " (block hd ((lo val) (hi val)) (= (l0 i64) (l.val.bits lo)) (= (l1 i64) (l.val.bits hi))", "  (= (c b1) (l.ge l0 l1)) (br c done body))", " (block done () (ret lo))", " (block body () (= (d i64) (l.sub l1 l0)) (= (s i64) (l.sar d (i 4))) (= (m i64) (l.shl s (i 3)))", "  (= (mid i64) (l.add l0 m)) (= (mv val) (l.fix.word mid)) (= (p i64) (l.add mid (i 8)))", "  (= (pv val) (l.fix.word p)) (= (c2 b1) (l.lt l0 (i 64))) (br c2 t1 t2))", " (block t1 () (jump hd pv hi)) (block t2 () (jump hd lo mv))))");
    let mid_ovf = concat("(air-module m (func f ((a val) (b val)) -> (val)", " (block e ((a val) (b val)) (= (la i64) (l.val.bits a)) (= (lb i64) (l.val.bits b))", "  (= (d i64) (l.sub lb la)) (= (s i64) (l.sar d (i 1))) (= (mid i64) (l.add la s)) (ret a))))");
    let sel_u32 = concat("(air-module m (func f ((x val)) -> (val)", " (block e ((x val)) (= (w i64) (l.val.bits x)) (= (c0 b1) (l.ge w (i 0))) (br c0 b1 bad))", " (block b1 () (= (c1 b1) (l.le w (i 34359738360))) (br c1 ok bad))", " (block ok () (= (sub i64) (l.sub w (i 34359738368))) (= (vs val) (l.fix.word sub))", "  (= (ws i64) (l.val.bits vs)) (= (s1 i64) (l.sar ws (i 3))) (= (s2 i64) (l.sar w (i 3)))", "  (= (cg b1) (l.ge w (i 17179869184))) (= (sel i64) (l.select cg s1 s2)) (ret x))", " (block bad () (ret x))))");
    let mrem_fw = concat("(air-module m (func f ((w i64)) -> (i64)", " (block e ((w i64)) (= (c0 b1) (l.ge w (i 0))) (br c0 ok bad))", " (block ok () (= (a i64) (l.and w (i -4))) (= (v val) (l.fix.word a))", "  (= (wv i64) (l.val.bits v)) (= (r i64) (l.sub w wv)) (ret r)) (block bad () (ret w))))");
    let an_imp = xa_be_leaf_st_an(imp_ok, vec![cons("p", "tagged-56-ptr"), cons("n", "tagged-61-signed")]);
    let an_imp_nonptr = xa_be_leaf_st_an(imp_ok, vec![cons("p", "tagged-61-signed"), cons("n", "tagged-61-signed")]);
    let an_imp_weak = xa_be_leaf_st_an(imp_weak, vec![cons("p", "tagged-56-ptr"), cons("n", "tagged-61-signed")]);
    let an_bs = xa_be_leaf_st_an(bs_shl, vec![cons("n", "tagged-61-signed")]);
    let an_ovf = xa_be_leaf_st_an(mid_ovf, vec![cons("a", "tagged-61-signed"), cons("b", "tagged-61-signed")]);
    let an_sel = xa_be_leaf_st_an(sel_u32, vec![cons("x", "tagged-61-signed")]);
    let an_mr = xa_be_leaf_st_an(mrem_fw, vec![cons("w", "i64")]);
    vec![
        vec!["w4d-iv-imp-maskrem-proves-ptr-ge-8", nth(0, xa_be_leaf_st_av(an_imp, "use", "p")), 8],
        vec![
            "w4d-iv-imp-nonptr-does-not-fire",
            (nth(0, xa_be_leaf_st_av(an_imp_nonptr, "use", "p")) <= 0),
            true
        ],
        vec!["w4d-iv-imp-weak-ge0-does-not-fire", nth(0, xa_be_leaf_st_av(an_imp_weak, "use", "p")), 0],
        vec!["w4d-iv-bsearch-shl-sar-exact-lo", nth(0, xa_be_leaf_st_av(an_bs, "body", "mid")), 0],
        vec!["w4d-iv-bsearch-shl-sar-exact-hi", nth(1, xa_be_leaf_st_av(an_bs, "body", "mid")), 1016],
        vec![
            "w4d-iv-mid-overflow-stays-sound",
            (nth(0, xa_be_leaf_st_av(an_ovf, "e", "mid")) <= xa_be_leaf_iv_smin()),
            true
        ],
        vec!["w4d-iv-select-u32-to-i32-lo", nth(0, xa_be_leaf_st_av(an_sel, "ok", "sel")), -2147483648],
        vec!["w4d-iv-select-u32-to-i32-hi", nth(1, xa_be_leaf_st_av(an_sel, "ok", "sel")), 2147483647],
        vec!["w4d-iv-maskrem-fixword-floor8-hi", (nth(1, xa_be_leaf_st_av(an_mr, "ok", "r")) >= 7), true]
    ]
}

/// Wave 4D Round-2 IV adversarial regressions: Opus-R1-C1 + Sol-R1-H2 live-in `imp` restriction (and independent
/// `imp-sound-p` backstop), Opus-R1-H1 `mid1` `(l.shl (l.sar d 5) 4)` negative, and Opus-R1-M2 directional-widening
/// outgoing edge-env (`eenv`) post-fixpoint regression (modeling `w4d-unrolled-diff` step-58 `_li2_cel_14`).
pub fn xa_be_leaf_stc_w4d_r2_iv_cases() -> Val {
    let imp_stale = concat("(air-module m (func f ((p val) (q val) (n0 val)) -> (val)", " (block e ((p val) (q val) (n0 val)) (= (wp i64) (l.val.bits p)) (= (cp b1) (l.eq wp (i 0))) (br cp bad pre))", " (block pre () (= (z i64) (h.const (i 0))) (jump hd p z))", " (block hd ((pb val) (i i64)) (= (n i64) (l.sub i (i 5))) (= (cn b1) (l.gt n (i 0))) (br cn use latch))", " (block use () (ret pb)) (block latch () (= (i2 i64) (l.add i (i 1))) (jump hd q i2))", " (block bad () (ret p))))");
    let imp_stale2 = concat("(air-module m (func f ((p val) (q val) (n0 val)) -> (val)", " (block e ((p val) (q val) (n0 val)) (= (wp i64) (l.val.bits p)) (= (cp b1) (l.eq wp (i 0))) (br cp bad pre))", " (block pre () (= (wn i64) (l.val.bits n0)) (jump hd p wn))", " (block hd ((pb val) (i i64)) (= (n i64) (l.and i (i 255))) (= (cn b1) (l.gt n (i 0))) (br cn use latch))", " (block use () (ret pb)) (block latch () (= (i2 i64) (l.add i (i 1))) (jump hd q i2))", " (block bad () (ret p))))");
    let imp_sol_h2 = concat("(air-module m (func f ((p val) (q val)) -> (val)", " (block e ((p val) (q val)) (= (wp i64) (l.val.bits p)) (= (cp b1) (l.eq wp (i 0))) (br cp bad pre))", " (block pre () (= (z i64) (h.const (i 0))) (jump hd p z))", " (block hd ((pb val) (c i64)) (= (k i64) (l.sub c (i 0))) (= (ck b1) (l.gt k (i 0))) (br ck use latch))", " (block use () (ret pb)) (block latch () (= (o i64) (h.const (i 1))) (jump hd q o))", " (block bad () (ret p))))");
    let mid54 = concat("(air-module m (func f ((x i64) (y i64)) -> (i64)", " (block e ((x i64) (y i64)) (= (c0 b1) (l.ge x (i 0))) (br c0 e1 bad))", " (block e1 () (= (c1 b1) (l.le x (i 100))) (br c1 e2 bad))", " (block e2 () (= (c2 b1) (l.ge y (i 0))) (br c2 e3 bad))", " (block e3 () (= (c3 b1) (l.le y (i 100))) (br c3 ok bad))", " (block ok () (= (a8 i64) (l.shl x (i 3))) (= (b8 i64) (l.shl y (i 3)))", "  (= (d i64) (l.sub b8 a8)) (= (s i64) (l.sar d (i 5))) (= (m i64) (l.shl s (i 4)))", "  (= (mid i64) (l.add a8 m)) (= (cm b1) (l.lt mid (i 0))) (br cm neg pos))", " (block neg () (ret x)) (block pos () (ret y)) (block bad () (ret x))))");
    let mid43 = concat("(air-module m (func f ((x i64) (y i64)) -> (i64)", " (block e ((x i64) (y i64)) (= (c0 b1) (l.ge x (i 0))) (br c0 e1 bad))", " (block e1 () (= (c1 b1) (l.le x (i 100))) (br c1 e2 bad))", " (block e2 () (= (c2 b1) (l.ge y (i 0))) (br c2 e3 bad))", " (block e3 () (= (c3 b1) (l.le y (i 100))) (br c3 ok bad))", " (block ok () (= (a8 i64) (l.shl x (i 3))) (= (b8 i64) (l.shl y (i 3)))", "  (= (d i64) (l.sub b8 a8)) (= (s i64) (l.sar d (i 4))) (= (m i64) (l.shl s (i 3)))", "  (= (mid i64) (l.add a8 m)) (ret mid)) (block bad () (ret x))))");
    let step58 = concat("(air-module m (func f ((n val)) -> (val)", " (block e ((n val)) (= (wn i64) (l.val.bits n)) (= (c0 b1) (l.le wn (i 0))) (br c0 bad e1))", " (block e1 () (= (c1 b1) (l.gt wn (i 32768))) (br c1 bad pre))", " (block pre () (= (z val) (h.const (i 0))) (jump hd z n))", " (block hd ((cnt val) (cap val)) (= (lc i64) (l.val.bits cnt)) (jump brk))", " (block brk () (= (lp i64) (l.val.bits cap)) (= (cg b1) (l.ge lc lp)) (br cg done cel))", " (block cel () (= (nx i64) (l.add lc (i 8))) (= (nv val) (l.fix.word nx)) (jump hd nv cap))", " (block done () (ret cnt)) (block bad () (ret n))))");
    let imp_local_sub = concat("(air-module m (func f ((p val) (n val)) -> (val)", " (block e ((p val) (n val)) (= (wp i64) (l.val.bits p)) (= (wn i64) (l.val.bits n))", "  (= (cn b1) (l.lt wn (i 0))) (br cn bad chk))", " (block chk () (= (cp b1) (l.eq wp (i 0))) (br cp chk2 go))", " (block chk2 () (= (cz b1) (l.eq wn (i 0))) (br cz go bad))", " (block go () (= (rm i64) (l.and wn (i 56))) (= (cr b1) (l.eq rm (i 0))) (br cr bad use))", " (block use () (ret p)) (block bad () (ret p))))");
    let a1 = xa_be_leaf_st_an(
        imp_stale,
        vec![cons("p", "tagged-56-ptr"), cons("q", "tagged-56-ptr"), cons("n0", "tagged-61-signed")]
    );
    let a2 = xa_be_leaf_st_an(
        imp_stale2,
        vec![cons("p", "tagged-56-ptr"), cons("q", "tagged-56-ptr"), cons("n0", "tagged-61-signed")]
    );
    let a3 = xa_be_leaf_st_an(imp_sol_h2, vec![cons("p", "tagged-56-ptr"), cons("q", "tagged-56-ptr")]);
    let a4 = xa_be_leaf_st_an(imp_local_sub, vec![cons("p", "tagged-56-ptr"), cons("n", "tagged-61-signed")]);
    let hd1 = (if al_eq(a1, sym("fail")) { 0 } else { xa_be_leaf_iv_bidx(a1, "hd") });
    let frs1 = if al_eq(a1, sym("fail")) {
        None
    } else {
        xa_be_leaf_iv_feasible(a1, xa_be_leaf_iv_preds(a1.get("cfg"), hd1), None)
    };
    let am54 = xa_be_leaf_st_an(mid54, vec![cons("x", "i64"), cons("y", "i64")]);
    let am43 = xa_be_leaf_st_an(mid43, vec![cons("x", "i64"), cons("y", "i64")]);
    let as58 = xa_be_leaf_st_an(step58, vec![cons("n", "tagged-61-signed")]);
    vec![
        vec![
            "w4d-r2-c1-imp-stale-sub-use-lo-0",
            ((!(al_eq(a1, sym("fail")))) && (nth(0, xa_be_leaf_st_av(a1, "use", "pb")) == 0)),
            true
        ],
        vec![
            "w4d-r2-c1-imp-stale-and-use-lo-0",
            ((!(al_eq(a2, sym("fail")))) && (nth(0, xa_be_leaf_st_av(a2, "use", "pb")) == 0)),
            true
        ],
        vec![
            "w4d-r2-h2-imp-backedge-nullable-lo-0",
            ((!(al_eq(a3, sym("fail")))) && (nth(0, xa_be_leaf_st_av(a3, "use", "pb")) == 0)),
            true
        ],
        vec![
            "w4d-r2-c1-imp-sameblk-subcount-pos",
            ((!(al_eq(a4, sym("fail")))) && (nth(0, xa_be_leaf_st_av(a4, "use", "p")) == 8)),
            true
        ],
        vec![
            "w4d-r2-c1-imp-sound-rejects-non-livein",
            (
                (!(al_eq(a1, sym("fail")))) &&
                (!(al_truthy(&(xa_be_leaf_iv_imp_sound_p(a1, hd1, frs1, map_put(HashMap::new(), "n", vec!["pb"]))))))
            ),
            true
        ],
        vec![
            "w4d-r2-h1-mid54-lo-negative",
            ((!(al_eq(am54, sym("fail")))) && (nth(0, xa_be_leaf_st_av(am54, "ok", "mid")) < 0)),
            true
        ],
        vec![
            "w4d-r2-h1-mid54-cmp-not-false",
            ((!(al_eq(am54, sym("fail")))) && (xa_be_leaf_iv_b1_of(am54, vec![sym("var"), "cm"])).is_none()),
            true
        ],
        vec!["w4d-r2-h1-mid43-pos-control", xa_be_leaf_st_av(am43, "ok", "mid"), vec![0, 800, true]],
        vec!["w4d-r2-m2-step58-fresh-an-ok", (!(al_eq(as58, sym("fail")))), true],
        vec!["w4d-r2-m2-step58-cel-cnt-widened", xa_be_leaf_st_av(as58, "cel", "cnt"), vec![0, 32760, true]]
    ]
}

/// Build an R5u64 constant-divisor modulo AIR fixture for divisor `dk` with custom fast-arm body `fbody` and tail `ftail`.
pub fn xa_be_leaf_stc_w4d_gm_mod(dk: Val, fbody: Val, ftail: Val) -> Val {
    concat("(air-module m (func f ((x val) (d0 val)) -> (val) (attrs (effects read write alloc move hp trap div))", " (block e ((x val) (d0 val)) (= (wx i64) (l.val.bits x)) (= (d val) (h.const (i ", dk, ")))", "  (= (wd i64) (l.val.bits d)) (= (ok b1) (l.gt wd (i 0))) (br ok go bad))", " (block bad () (= (z val) (h.const (i 0))) (ret z))", " (block go () (= (u i64) (l.xor wx (i -1))) (= (bv val) (call.rt (sym rt_w1d_u64_to_val) u))", "  (= (w0 i64) (l.val.bits bv)) (= (ov i64) (l.or w0 wd)) (= (t0 i64) (l.and ov (i 7)))", "  (= (c0 b1) (l.eq t0 (i 0))) (br c0 mfast mcold))", " (block mfast () (= (s0 i64) (l.sar w0 (i 3))) ", fbody, " ", ftail, ")", " (block mcold () (attrs cold) (= (cm val) (call.rt (sym rt_mod2) bv d)) (jump mjn cm))", " (block mjn ((mr val)) (ret mr))))")
}

/// Build an R5u64 `dk = 1000000000` signed Granlund-Montgomery AIR fixture for multiplier `ms` and shift `sh`.
pub fn xa_be_leaf_stc_w4d_gm_1e9(ms: Val, sh: Val) -> Val {
    xa_be_leaf_stc_w4d_gm_mod("1000000000", concat("(= (hh i64) (l.mulh s0 (i ", ms, "))) (= (sh i64) (l.sar hh (i ", sh, ")))", " (= (sg i64) (l.shr s0 (i 63))) (= (q i64) (l.add sh sg)) (= (qd i64) (l.mul q (i 1000000000)))"), "(= (rm i64) (l.sub s0 qd)) (= (rs i64) (l.shl rm (i 3))) (= (rv val) (l.fix.word rs)) (jump mjn rv)")
}

/// Build an R5u64 `dk = 1000003` negative-magic signed Granlund-Montgomery AIR fixture with shift step `add-s`.
pub fn xa_be_leaf_stc_w4d_gm_neg(add_s: Val) -> Val {
    xa_be_leaf_stc_w4d_gm_mod("1000003", concat("(= (hh i64) (l.mulh s0 (i -8775366530925146571))) ", add_s, " (= (sg i64) (l.shr s0 (i 63))) (= (q i64) (l.add sh sg)) (= (qd i64) (l.mul q (i 1000003)))"), "(= (rm i64) (l.sub s0 qd)) (= (rs i64) (l.shl rm (i 3))) (= (rv val) (l.fix.word rs)) (jump mjn rv)")
}

/// Wave 4D Round-2/Round-3 R5u64 adversarial regressions: Sol-R1-H1 fast-arm equivalence, Opus-R1-M1 direct
/// `xa-be-leaf-rw-r5u64` closure completeness, Opus-R2-M1 `(q<<k)-/+q` & `_c64_` shapes, and Sol-R2-L1 signed-GM bounds.
pub fn xa_be_leaf_stc_w4d_r2_rw_cases() -> Val {
    let pfx = concat("(air-module m (func f ((x val) (d val)) -> (val) (attrs (effects read write alloc move hp trap div))", " (block e ((x val) (d val)) (= (wx i64) (l.val.bits x)) (= (wd i64) (l.val.bits d))", "  (= (ok b1) (l.gt wd (i 0))) (br ok go bad)) (block bad () (= (z val) (h.const (i 0))) (ret z))", " (block go () (= (u i64) (l.xor wx (i -1))) (= (bv val) (call.rt (sym rt_w1d_u64_to_val) u))", "  (= (w0 i64) (l.val.bits bv)) (= (ov i64) (l.or w0 wd)) (= (t0 i64) (l.and ov (i 7))) (= (c0 b1) (l.eq t0 (i 0))) (br c0 mfast mcold))");
    let sfx = concat(" (block mcold () (attrs cold) (= (cm val) (call.rt (sym rt_mod2) bv d)) (jump mjn cm))", " (block mjn ((mr val)) (ret mr))))");
    let h1_retd = concat(pfx, " (block mfast () (jump mjn d))", sfx);
    let h1_swap = concat(pfx, " (block mfast () (= (s0 i64) (l.sar w0 (i 3))) (= (s1 i64) (l.sar wd (i 3))) (= (rm i64) (l.srem s1 s0)) (= (rs i64) (l.shl rm (i 3))) (= (rv val) (l.fix.word rs)) (jump mjn rv))", sfx);
    let h1_unrel = concat(pfx, " (block mfast () (= (s0 i64) (l.sar w0 (i 3))) (= (rm i64) (l.srem s0 s0)) (= (rs i64) (l.shl rm (i 3))) (= (rv val) (l.fix.word rs)) (jump mjn rv))", sfx);
    let h1_3bad = concat(pfx, " (block mfast () (= (cz b1) (l.eq wd (i 0))) (br cz mfast2 mcold2))", " (block mfast2 () (= (s0 i64) (l.sar w0 (i 3))) (= (s1 i64) (l.sar wd (i 3))) (= (rm i64) (l.srem s0 s1)) (= (rs i64) (l.shl rm (i 3))) (= (rv val) (l.fix.word rs)) (jump mjn rv))", " (block mcold2 () (attrs cold) (= (cm2 val) (call.rt (sym rt_mod2) bv d)) (jump mjn cm2))", sfx);
    let h1_3ok = concat(pfx, " (block mfast () (= (cz b1) (l.ne wd (i 0))) (br cz mfast2 mcold2))", " (block mfast2 () (= (s0 i64) (l.sar w0 (i 3))) (= (s1 i64) (l.sar wd (i 3))) (= (rm i64) (l.srem s0 s1))", "  (= (sgn i64) (l.sar wd (i 63))) (= (flp i64) (l.xor rm sgn)) (= (dr i64) (l.sub flp sgn))", "  (= (msk i64) (l.sar dr (i 63))) (= (adj i64) (l.and msk s1)) (= (flr i64) (l.add rm adj))", "  (= (rs i64) (l.shl flr (i 3))) (= (rv val) (l.fix.word rs)) (jump mjn rv))", " (block mcold2 () (attrs cold) (= (cm2 val) (call.rt (sym rt_mod2) bv d)) (jump mjn cm2))", sfx);
    let stray_sel = concat("(air-module m (func f ((x val)) -> (val) (attrs (effects read write alloc move hp trap div))", " (block e ((x val)) (= (wx i64) (l.val.bits x)) (= (u i64) (l.xor wx (i -1)))", "  (= (bv val) (call.rt (sym rt_w1d_u64_to_val) u))", "  (= (w0 i64) (l.val.bits bv)) (= (t0 i64) (l.and w0 (i 7))) (= (c0 b1) (l.eq t0 (i 0)))", "  (= (s i64) (l.sar w0 (i 3))) (= (sel i64) (l.select c0 s (i 5))) (= (sh i64) (l.shl sel (i 3)))", "  (= (rv val) (l.fix.word sh)) (ret rv))))");
    let stray_sar = concat("(air-module m (func f ((x val)) -> (val) (attrs (effects read write alloc move hp trap div))", " (block e ((x val)) (= (wx i64) (l.val.bits x)) (= (u i64) (l.xor wx (i -1)))", "  (= (bv val) (call.rt (sym rt_w1d_u64_to_val) u))", "  (= (w0 i64) (l.val.bits bv)) (= (s i64) (l.sar w0 (i 3))) (= (sh i64) (l.shl s (i 3)))", "  (= (rv val) (l.fix.word sh)) (ret rv))))");
    let stray_lt = concat("(air-module m (func f ((x val)) -> (val) (attrs (effects read write alloc move hp trap div))", " (block e ((x val)) (= (wx i64) (l.val.bits x)) (= (u i64) (l.xor wx (i -1)))", "  (= (bv val) (call.rt (sym rt_w1d_u64_to_val) u))", "  (= (w0 i64) (l.val.bits bv)) (= (c b1) (l.lt w0 (i 0))) (= (z i64) (l.zext (type i64) c))", "  (= (sh i64) (l.shl z (i 3))) (= (rv val) (l.fix.word sh)) (ret rv))))");
    let gtail = "(= (rm i64) (l.sub s0 qd)) (= (rs i64) (l.shl rm (i 3))) (= (rv val) (l.fix.word rs)) (jump mjn rv)";
    let q7 = "(= (hh i64) (l.mulh s0 (i 5270498306774157605))) (= (sh i64) (l.sar hh (i 1))) (= (sg i64) (l.shr s0 (i 63))) (= (q i64) (l.add sh sg)) ";
    let q9 = "(= (hh i64) (l.mulh s0 (i 2049638230412172402))) (= (sg i64) (l.shr s0 (i 63))) (= (q i64) (l.add hh sg)) ";
    let qmax = concat("(= (hh i64) (l.mulh s0 (i -9223372036854775799))) (= (v1 i64) (l.add hh s0))", " (= (sh i64) (l.sar v1 (i 59))) (= (sg i64) (l.shr s0 (i 63))) (= (q i64) (l.add sh sg))", " (= (c64 i64) (l.add (i 1152921504606846975) (i 0))) (= (qd i64) (l.mul q c64))");
    let qmax_tail = concat("(= (rm i64) (l.sub s0 qd)) (= (msk i64) (l.sar rm (i 63))) (= (adj i64) (l.and msk c64))", " (= (flr i64) (l.add rm adj)) (= (rs i64) (l.shl flr (i 3))) (= (rv val) (l.fix.word rs)) (jump mjn rv)");
    let cps2 = vec![cons("x", "i64"), cons("d", "i64")];
    let cps2k = vec![cons("x", "i64"), cons("d0", "i64")];
    let cps1 = vec![cons("x", "i64")];
    vec![
        vec!["w4d-r2-h1-mod-ret-divisor-declines", xa_be_leaf_st_unify(h1_retd, cps2, "i64"), None],
        vec!["w4d-r2-h1-mod-swapped-srem-declines", xa_be_leaf_st_unify(h1_swap, cps2, "i64"), None],
        vec!["w4d-r2-h1-mod-unrelated-srem-declines", xa_be_leaf_st_unify(h1_unrel, cps2, "i64"), None],
        vec!["w4d-r2-h1-mod-3arm-inverted-declines", xa_be_leaf_st_unify(h1_3bad, cps2, "i64"), None],
        vec!["w4d-r2-h1-mod-3arm-valid-floored-ok", pairp(xa_be_leaf_st_unify(h1_3ok, cps2, "i64")), true],
        vec![
            "w4d-r2-m1-direct-r5u64-stray-select-fail",
            xa_be_leaf_rw_r5u64(xa_be_leaf_rw_of_fn_ex(xa_be_leaf_st_fn(stray_sel, ""), cps1, "i64", HashMap::new())),
            sym("fail")
        ],
        vec![
            "w4d-r2-m1-direct-r5u64-stray-sar-fail",
            xa_be_leaf_rw_r5u64(xa_be_leaf_rw_of_fn_ex(xa_be_leaf_st_fn(stray_sar, ""), cps1, "i64", HashMap::new())),
            sym("fail")
        ],
        vec![
            "w4d-r2-m1-direct-r5u64-stray-lt-fail",
            xa_be_leaf_rw_r5u64(xa_be_leaf_rw_of_fn_ex(xa_be_leaf_st_fn(stray_lt, ""), cps1, "i64", HashMap::new())),
            sym("fail")
        ],
        vec![
            "w4d-r3-m1-mod7-shlsub-ok",
            pairp(
                xa_be_leaf_st_unify(
                    xa_be_leaf_stc_w4d_gm_mod("7", concat(q7, "(= (mk i64) (l.shl q (i 3))) (= (qd i64) (l.sub mk q))"), gtail),
                    cps2k,
                    "i64"
                )
            ),
            true
        ],
        vec![
            "w4d-r3-m1-mod9-shladd-ok",
            pairp(
                xa_be_leaf_st_unify(
                    xa_be_leaf_stc_w4d_gm_mod("9", concat(q9, "(= (mk i64) (l.shl q (i 3))) (= (qd i64) (l.add mk q))"), gtail),
                    cps2k,
                    "i64"
                )
            ),
            true
        ],
        vec![
            "w4d-r3-m1-mod9-shladd-comm-ok",
            pairp(
                xa_be_leaf_st_unify(
                    xa_be_leaf_stc_w4d_gm_mod("9", concat(q9, "(= (mk i64) (l.shl q (i 3))) (= (qd i64) (l.add q mk))"), gtail),
                    cps2k,
                    "i64"
                )
            ),
            true
        ],
        vec![
            "w4d-r3-m1-modmax-c64-ok",
            pairp(xa_be_leaf_st_unify(xa_be_leaf_stc_w4d_gm_mod("1152921504606846975", qmax, qmax_tail), cps2k, "i64")),
            true
        ],
        vec![
            "w4d-r3-m1-mod7-shlsub-k2-declines",
            xa_be_leaf_st_unify(
                xa_be_leaf_stc_w4d_gm_mod("7", concat(q7, "(= (mk i64) (l.shl q (i 2))) (= (qd i64) (l.sub mk q))"), gtail),
                cps2k,
                "i64"
            ),
            None
        ],
        vec![
            "w4d-r3-m1-mod7-shladd-declines",
            xa_be_leaf_st_unify(
                xa_be_leaf_stc_w4d_gm_mod("7", concat(q7, "(= (mk i64) (l.shl q (i 3))) (= (qd i64) (l.add mk q))"), gtail),
                cps2k,
                "i64"
            ),
            None
        ],
        vec![
            "w4d-r3-m1-mod7-shlsub-s0-declines",
            xa_be_leaf_st_unify(
                xa_be_leaf_stc_w4d_gm_mod("7", concat(q7, "(= (mk i64) (l.shl q (i 3))) (= (qd i64) (l.sub mk s0))"), gtail),
                cps2k,
                "i64"
            ),
            None
        ],
        vec![
            "w4d-r3-m1-mod7-subswap-declines",
            xa_be_leaf_st_unify(
                xa_be_leaf_stc_w4d_gm_mod("7", concat(q7, "(= (mk i64) (l.shl q (i 3))) (= (qd i64) (l.sub q mk))"), gtail),
                cps2k,
                "i64"
            ),
            None
        ],
        vec![
            "w4d-r3-m1-mod9-shlsub-declines",
            xa_be_leaf_st_unify(
                xa_be_leaf_stc_w4d_gm_mod("9", concat(q9, "(= (mk i64) (l.shl q (i 3))) (= (qd i64) (l.sub mk q))"), gtail),
                cps2k,
                "i64"
            ),
            None
        ],
        vec![
            "w4d-r3-l1-gm-1e9-canon-ok",
            pairp(xa_be_leaf_st_unify(xa_be_leaf_stc_w4d_gm_1e9("1237940039285380275", "26"), cps2k, "i64")),
            true
        ],
        vec![
            "w4d-r3-l1-gm-1e9-m-minus1-declines",
            xa_be_leaf_st_unify(xa_be_leaf_stc_w4d_gm_1e9("1237940039285380274", "26"), cps2k, "i64"),
            None
        ],
        vec![
            "w4d-r3-l1-gm-1e9-m-plus1-declines",
            xa_be_leaf_st_unify(xa_be_leaf_stc_w4d_gm_1e9("1237940039285380276", "26"), cps2k, "i64"),
            None
        ],
        vec![
            "w4d-r3-l1-gm-1e9-s-minus1-declines",
            xa_be_leaf_st_unify(xa_be_leaf_stc_w4d_gm_1e9("1237940039285380275", "25"), cps2k, "i64"),
            None
        ],
        vec![
            "w4d-r3-l1-gm-1e9-s-plus1-declines",
            xa_be_leaf_st_unify(xa_be_leaf_stc_w4d_gm_1e9("1237940039285380275", "27"), cps2k, "i64"),
            None
        ],
        vec![
            "w4d-r3-l1-gm-neg-add-ok",
            pairp(
                xa_be_leaf_st_unify(
                    xa_be_leaf_stc_w4d_gm_neg("(= (v1 i64) (l.add hh s0)) (= (sh i64) (l.sar v1 (i 19)))"),
                    cps2k,
                    "i64"
                )
            ),
            true
        ],
        vec![
            "w4d-r3-l1-gm-neg-noadd-declines",
            xa_be_leaf_st_unify(xa_be_leaf_stc_w4d_gm_neg("(= (sh i64) (l.sar hh (i 19)))"), cps2k, "i64"),
            None
        ]
    ]
}

/// Wave 4D path-sensitive `l.select` `'bot` propagation and R5/R5u64 signed `rp` provenance preservation regressions.
pub fn xa_be_leaf_stc_w4d_sel_rp_cases() -> Val {
    let sel_pfx = concat("(air-module m (func f ((a val) (b val)) -> (val)", " (block e ((a val) (b val)) (= (wa i64) (l.val.bits a)) (= (wb i64) (l.val.bits b))", "  (= (c0 b1) (l.ge wa (i 0))) (br c0 e1 bad))", " (block e1 () (= (c1 b1) (l.le wa (i 800))) (br c1 e2 bad))", " (block e2 () (= (c2 b1) (l.ge wb (i 0))) (br c2 e3 bad))", " (block e3 () (= (c3 b1) (l.le wb (i 800))) (br c3 e4 bad))", " (block e4 () (= (z i64) (l.sub wa (i 160))) (= (cz b1) (l.ge z (i 0))) (br cz ok bad))", " (block bad () (= (zz val) (h.const (i 0))) (ret zz))");
    let sel_fw = concat(sel_pfx, " (block ok () (= (zf val) (l.fix.word z) (attr tag0 t)) (= (cs b1) (l.lt wa (i 80)))", "  (= (sr val) (l.select cs zf b)) (ret sr))))");
    let sel_shl = concat(sel_pfx, " (block ok () (= (y i64) (l.shl z (i 1))) (= (cs b1) (l.lt wa (i 80)))", "  (= (sr i64) (l.select cs y wb)) (= (sv val) (l.fix.word sr)) (ret sv))))");
    let sel_add = concat(sel_pfx, " (block ok () (= (y i64) (l.add z wb)) (= (cs b1) (l.lt wa (i 80)))", "  (= (sr i64) (l.select cs y wb)) (= (sv val) (l.fix.word sr)) (ret sv))))");
    let afw = xa_be_leaf_st_an(sel_fw, vec![cons("a", "tagged-61-signed"), cons("b", "tagged-61-signed")]);
    let ashl = xa_be_leaf_st_an(sel_shl, vec![cons("a", "tagged-61-signed"), cons("b", "tagged-61-signed")]);
    let aadd = xa_be_leaf_st_an(sel_add, vec![cons("a", "tagged-61-signed"), cons("b", "tagged-61-signed")]);
    let rp_ret = concat("(air-module m (func f ((x val)) -> (val) (attrs (effects read write alloc move hp trap div))", " (block e ((x val)) (= (w i64) (l.val.bits x)) (= (bv val) (call.rt (sym rt_w1d_u64_to_val) w))", "  (ret bv))))");
    let rp_mod = concat("(air-module m (func f ((x val)) -> (val) (attrs (effects read write alloc move hp trap div))", " (block e ((x val)) (= (w i64) (l.val.bits x)) (= (d val) (h.const (i 7))) (= (wd i64) (l.val.bits d))", "  (= (bv val) (call.rt (sym rt_w1d_u64_to_val) w)) (= (w0 i64) (l.val.bits bv))", "  (= (ov i64) (l.or w0 wd)) (= (t0 i64) (l.and ov (i 7))) (= (c0 b1) (l.eq t0 (i 0))) (br c0 mfast mcold))", " (block mfast () (= (s0 i64) (l.sar w0 (i 3))) (= (s1 i64) (l.sar wd (i 3)))", "  (= (rm i64) (l.srem s0 s1)) (= (rs i64) (l.shl rm (i 3))) (= (rv val) (l.fix.word rs)) (jump mjn rv))", " (block mcold () (attrs cold) (= (cm val) (call.rt (sym rt_mod2) bv d)) (jump mjn cm))", " (block mjn ((mr val)) (ret mr))))");
    let ref_r5 = {
        let r0 = xa_be_leaf_rw_of_fn_ex(xa_be_leaf_st_fn(rp_ret, ""), vec![cons("x", "i64")], "u64", HashMap::new());
        map_put(r0, "rp", map_put(r0.get("rp"), "w", sym("signed")))
    };
    let ref_m = {
        let r0 = xa_be_leaf_rw_of_fn_ex(xa_be_leaf_st_fn(rp_mod, ""), vec![cons("x", "i64")], "u64", HashMap::new());
        map_put(r0, "rp", map_put(r0.get("rp"), "w", sym("signed")))
    };
    let res_m = xa_be_leaf_rw_r5u64(ref_m);
    vec![
        vec!["w4d-sel-bot-fixword-exact-live-arm", xa_be_leaf_st_av(afw, "ok", "sr"), vec![0, 800, true]],
        vec!["w4d-sel-bot-shl-exact-live-arm", xa_be_leaf_st_av(ashl, "ok", "sr"), vec![0, 800, true]],
        vec!["w4d-sel-bot-add-exact-live-arm", xa_be_leaf_st_av(aadd, "ok", "sr"), vec![0, 800, true]],
        vec!["w4d-r5-signed-rp-conflict-declines", xa_be_leaf_rw_r5(ref_r5, "e"), sym("fail")],
        vec!["w4d-r5u64-signed-rp-ret-conflict-declines", xa_be_leaf_rw_r5u64(ref_r5), sym("fail")],
        vec![
            "w4d-r5u64-signed-rp-nonret-preserves-signed",
            ((!(al_eq(res_m, sym("fail")))) && al_eq(res_m.get("rp").get("w"), sym("signed"))),
            true
        ]
    ]
}

/// Wave 4E IV unit and adversarial tests: 4-corner `l.mul`, strength-reduced `3*x`, exact 64-bit `l.and`, rule (g)
/// loop-invariant `val` step and bounded loop-body accumulator, and 0-threshold widening.
pub fn xa_be_leaf_stc_w4e_iv_cases() -> Val {
    let a1 = xa_be_leaf_iv_norm(-10, 20, 0, 18446744073709551615i128, None);
    let b1 = xa_be_leaf_iv_norm(3, 5, 3, 5, None);
    let m1 = xa_be_leaf_iv_mul(a1, b1, vec![sym("var"), "a"], vec![sym("var"), "b"]);
    let abig = xa_be_leaf_iv_norm(0, 4294967296, 0, 4294967296, None);
    let mbig = xa_be_leaf_iv_mul(abig, abig, vec![sym("var"), "a"], vec![sym("var"), "b"]);
    let u1 = xa_be_leaf_iv_uand(10344, 248);
    let u2 = xa_be_leaf_iv_uand(18446744073709551615i128, 248);
    let sr_src = concat("(air-module m (func f ((w val)) -> (val)", " (block entry ((w val)) (= (wb i64) (l.val.bits w)) (= (c0 b1) (l.gt wb (i 0))) (br c0 b1 bad))", " (block b1 () (= (c1 b1) (l.le wb (i 8000))) (br c1 b2 bad))", " (block b2 () (= (s1 i64) (l.shl wb (i 1))) (= (s3 i64) (l.add s1 wb)) (= (fw val) (l.fix.word s3)) (ret fw))", " (block bad () (ret w))))");
    let sr_an = xa_be_leaf_iv_analyze(
        xa_be_leaf_st_fn(sr_src, ""),
        map_put(HashMap::new(), "w", xa_be_leaf_iv_seed("tagged-61-signed"))
    );
    let sr_av = xa_be_leaf_rw_av(sr_an, "b2", vec![sym("var"), "s3"]);
    let g_src = concat("(air-module m (func f ((w val) (d val)) -> (val)", " (block entry ((w val) (d val)) (= (ww i64) (l.val.bits w)) (= (dw i64) (l.val.bits d))", "  (= (c0 b1) (l.ge ww (i 8))) (br c0 b1 bad))", " (block b1 () (= (c1 b1) (l.le ww (i 8000))) (br c1 b2 bad))", " (block b2 () (= (c2 b1) (l.ge dw (i 8))) (br c2 b3 bad))", " (block b3 () (= (c3 b1) (l.le dw (i 64))) (br c3 b4 bad))", " (block b4 () (= (z0 val) (l.fix.word (i 0))) (jump lh z0 z0))", " (block lh ((i val) (rb val)) (= (iw i64) (l.val.bits i)) (= (cl b1) (l.lt iw dw)) (br cl body done))", " (block body () (= (rw i64) (l.val.bits rb)) (= (rn i64) (l.add rw ww)) (= (rb1 val) (l.fix.word rn))", "  (= (in i64) (l.add iw (i 8))) (= (i1 val) (l.fix.word in)) (jump lh i1 rb1))", " (block done () (ret rb)) (block bad () (ret w))))");
    let g_an = xa_be_leaf_iv_analyze(
        xa_be_leaf_st_fn(g_src, ""),
        map_put(map_put(HashMap::new(), "w", xa_be_leaf_iv_seed("tagged-61-signed")), "d", xa_be_leaf_iv_seed("tagged-61-signed"))
    );
    let g_av = xa_be_leaf_rw_av(g_an, "body", vec![sym("var"), "rb"]);
    vec![
        vec!["w4e-iv-mul-4corner-lo", xa_be_leaf_iv_lo(m1), -50],
        vec!["w4e-iv-mul-4corner-hi", xa_be_leaf_iv_hi(m1), 100],
        vec!["w4e-iv-mul-overflow-top", xa_be_leaf_iv_hi(mbig), xa_be_leaf_iv_smax()],
        vec!["w4e-iv-uand-struct-hdr", u1, 104],
        vec!["w4e-iv-uand-u64max", u2, 248],
        vec!["w4e-iv-sr-lin-3x-lo", xa_be_leaf_iv_lo(sr_av), 24],
        vec!["w4e-iv-sr-lin-3x-hi", xa_be_leaf_iv_hi(sr_av), 24000],
        vec!["w4e-iv-rule-g-inv-val-lo", xa_be_leaf_iv_lo(g_av), 0],
        vec!["w4e-iv-rule-g-inv-val-hi", (xa_be_leaf_iv_hi(g_av) <= 64000), true]
    ]
}

/// Wave 4E AIR rewrite unit and adversarial tests: R3-eq ret-select, R7b nested select, R5s struct/pair SRA, R8nc
/// profitability, and R9g guarded division W2 injection.
pub fn xa_be_leaf_stc_w4e_rw_cases() -> Val {
    let r5s_ok = concat("(air-module m (func f ((x val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn))", " (block entry ((x val))", "  (= (s val) (h.const (sym __struct_demo/pair2)))", "  (= (p ptr) (l.alloc (i 40) (i 10344)))", "  (l.store (type i64) p (i 8) (i 3))", "  (l.store (type val) p (i 16) s)", "  (l.store (type val) p (i 24) x)", "  (l.store (type val) p (i 32) x)", "  (= (b val) (l.tag p (i 5)))", "  (= (h i64) (l.load (type i64) b (i -5)))", "  (= (hm i64) (l.and h (i 248)))", "  (= (hc b1) (l.eq hm (i 104)))", "  (br hc ok err))", " (block ok () (= (v val) (l.load (type val) b (i 19))) (ret v))", " (block err () (trap (sym type)))))");
    let r5s_esc = concat("(air-module m (func f ((x val) (dst val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn))", " (block entry ((x val) (dst val))", "  (= (p ptr) (l.alloc (i 24) (i 6152)))", "  (l.store (type val) p (i 8) x)", "  (l.store (type val) p (i 16) dst)", "  (= (b val) (l.tag p (i 1)))", "  (= (r val) (call.rt (sym rt_b_cons) b dst))", "  (ret r))))");
    let r9g_src = concat("(air-module m (func f ((a val) (b val)) -> (val) (attrs (effects trap div noreturn))", " (block entry ((a val) (b val))", "  (= (aw i64) (l.val.bits a)) (= (bw i64) (l.val.bits b))", "  (= (au i64) (l.sar aw (i 3))) (= (bu i64) (l.sar bw (i 3)))", "  (= (q i64) (l.sdiv au bu))", "  (= (qs i64) (l.shl q (i 3))) (= (rv val) (l.fix.word qs)) (ret rv))))");
    let r8nc_stub = concat("(air-module m (func f ((x val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn) (caps ffi))", " (block entry ((x val)) (= (w i64) (l.val.bits x)) (= (c b1) (l.lt w (i 0))) (br c e1 b1))", " (block e1 () (= (v1 val) (h.const (i -1))) (jump jn v1))", " (block b1 () (= (c2 b1) (l.gt w (i 80))) (br c2 e2 slow))", " (block e2 () (= (v2 val) (h.const (i -2))) (jump jn v2))", " (block slow () (= (s val) (call.rt (sym rt_ffi_read_str) x x) (cap ffi)) (ret s))", " (block jn ((rv val)) (ret rv))))");
    let r8nc_good = concat("(air-module m (func f ((x val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn) (caps ffi))", " (block entry ((x val)) (= (w i64) (l.val.bits x)) (= (c b1) (l.le w (i 80))) (br c fast slow))", " (block fast () (= (r val) (l.fix.word w)) (ret r))", " (block slow () (= (s val) (call.rt (sym rt_ffi_read_str) x x) (cap ffi)) (ret s))))");
    let r7b_nest = concat("(air-module m (func f ((a val) (b val)) -> (val)", " (block entry ((a val) (b val))", "  (= (aw i64) (l.val.bits a)) (= (bw i64) (l.val.bits b))", "  (= (c1 b1) (l.eq aw (i 8))) (= (c2 b1) (l.eq bw (i 8)))", "  (= (vt val) (h.const t)) (= (vn val) (h.const nil))", "  (= (s1 val) (l.select c1 vt vn)) (= (w1 i64) (l.val.bits s1))", "  (= (s2 i64) (l.select c2 w1 (i 7)))", "  (= (c3 b1) (l.ne s2 (i 7)))", "  (= (r i64) (l.select c3 (i 8) (i 0))) (= (rv val) (l.fix.word r)) (ret rv))))");
    let r7b_sib = concat("(air-module m (func f ((x val)) -> (val)", " (block entry ((x val)) (= (xw i64) (l.val.bits x))", "  (= (c b1) (l.eq xw (i 8))) (= (d b1) (l.eq xw (i 16)))", "  (= (vt val) (h.const t)) (= (vn val) (h.const nil))", "  (= (sel val) (l.select c vt vn)) (= (sw i64) (l.val.bits sel))", "  (= (sib i64) (l.select d (i 15) (i 7)))", "  (= (out i64) (l.select c sw sib)) (= (test b1) (l.ne out (i 7)))", "  (= (rv val) (l.select test vt vn)) (ret rv))))");
    let r7b_sib_rw = xa_be_leaf_rw_r7b(
        xa_be_leaf_rw_of_fn_ex(
            xa_be_leaf_st_fn(r7b_sib, ""),
            vec![cons("x", "i64")],
            "bool",
            HashMap::new()
        )
    );
    let r7b_sib_shr = concat("(air-module m (func f ((x val)) -> (val)", " (block entry ((x val)) (= (xw i64) (l.val.bits x))", "  (= (c b1) (l.eq xw (i 8))) (= (d b1) (l.eq xw (i 16)))", "  (= (vt val) (h.const t)) (= (vn val) (h.const nil))", "  (= (sel val) (l.select c vt vn)) (= (sw i64) (l.val.bits sel))", "  (= (sib i64) (l.select d (i 15) (i 7)))", "  (= (ext b1) (l.eq sib (i 15)))", "  (= (out i64) (l.select c sw sib)) (= (test b1) (l.ne out (i 7)))", "  (= (rv val) (l.select test vt vn)) (ret rv))))");
    let r7b_sib_shr_ref = xa_be_leaf_rw_of_fn_ex(
        xa_be_leaf_st_fn(r7b_sib_shr, ""),
        vec![cons("x", "i64")],
        "bool",
        HashMap::new()
    );
    let r5s_bad_hdr = concat("(air-module m (func f ((x val)) -> (val) (attrs (effects read write alloc move hp trap div noreturn))", " (block entry ((x val)) (= (p ptr) (l.alloc (i 24) (i 6160)))", "  (l.store (type val) p (i 8) x) (l.store (type val) p (i 16) x)", "  (= (b val) (l.tag p (i 5))) (= (v val) (l.load (type val) b (i 3))) (ret v))))");
    let r5u_ref = xa_be_leaf_rw_of_fn_ex(
        xa_be_leaf_st_fn(
            concat("(air-module m (func f ((a val) (b val)) -> (val)", " (block entry ((a val) (b val))", "  (= (neg val) (h.const -4611686018427387904))", "  (= (pos val) (h.const 18446744073709551615))", "  (jump jn neg))", " (block jn ((p val)) (ret p))))"),
            ""
        ),
        vec![cons("a", "i64"), cons("b", "i64")],
        "i64",
        HashMap::new()
    );
    let r5u_cm = map_put(map_put(HashMap::new(), "a", sym("s")), "b", sym("u"));
    let iv_mix_f = xa_be_leaf_st_fn(
        concat("(air-module m (func f ((side b1) (d i64)) -> (i64)", " (block entry ((side b1) (d i64)) (jump h (i 0) (i 0)))", " (block h ((i i64) (q i64)) (= (c b1) (l.lt i (i 4))) (br c body done))", " (block body () (br side a b))", " (block a () (= (i1 i64) (l.add i (i 1))) (= (q1 i64) (l.add q d)) (jump h i1 q1))", " (block b () (= (d2 i64) (l.and i (i 1))) (= (i2 i64) (l.add i (i 1))) (= (q2 i64) (l.add q d2)) (jump h i2 q2))", " (block done () (ret q))))"),
        ""
    );
    let iv_mix_cfg = xa_be_leaf_iv_cfg(iv_mix_f);
    let iv_mix_rpo = xa_be_leaf_iv_rpo(iv_mix_cfg);
    let iv_mix_idom = xa_be_leaf_iv_idom(iv_mix_cfg, iv_mix_rpo, xa_be_leaf_iv_rpo_pos(iv_mix_rpo, 0, HashMap::new()));
    let iv_mix_loops = xa_be_leaf_iv_loops(iv_mix_cfg, iv_mix_rpo, iv_mix_idom, HashMap::new());
    let iv_mix_gs = iv_mix_loops.get(iv_mix_cfg.get("bidx").get("h")).get("g");
    let iv_mix_ps = tail(nth(2, head(iv_mix_gs)));
    vec![
        vec![
            "w4e-r5s-struct-sra-ok",
            pairp(xa_be_leaf_st_unify(r5s_ok, vec![cons("x", "i64")], "i64")),
            true
        ],
        vec![
            "w4e-r5s-escaping-alloc-declines",
            xa_be_leaf_st_unify(r5s_esc, vec![cons("x", "i64"), cons("dst", "i64")], "i64"),
            None
        ],
        vec![
            "w4e-r5s-bad-hdr-declines",
            xa_be_leaf_rw_r5s(
                xa_be_leaf_rw_of_fn_ex(
                    xa_be_leaf_st_fn(r5s_bad_hdr, ""),
                    vec![cons("x", "i64")],
                    "i64",
                    HashMap::new()
                ),
                "p"
            ),
            sym("fail")
        ],
        vec![
            "w4e-r9g-unwitnessed-sdiv-ok",
            pairp(xa_be_leaf_st_unify(r9g_src, vec![cons("a", "i64"), cons("b", "i64")], "i64")),
            true
        ],
        vec![
            "w4e-r8nc-neg-phi-stub-declines",
            xa_be_leaf_st_unify(r8nc_stub, vec![cons("x", "i64")], "i64"),
            None
        ],
        vec![
            "w4e-r8nc-good-fastpath-ok",
            pairp(xa_be_leaf_st_unify(r8nc_good, vec![cons("x", "i64")], "i64")),
            true
        ],
        vec![
            "w4e-r7b-nested-select-ok",
            pairp(xa_be_leaf_st_unify(r7b_nest, vec![cons("a", "i64"), cons("b", "i64")], "i64")),
            true
        ],
        vec![
            "w4e-r7b-sib-sel-rewrites-arms-to-01",
            xa_air_inst_args(xa_be_leaf_rw_dinst(r7b_sib_rw, "sib")),
            vec![vec![sym("var"), "d"], vec![sym("imm-i"), 1], vec![sym("imm-i"), 0]]
        ],
        vec![
            "w4e-r7b-sib-multiuse-declines",
            xa_be_leaf_rw_bool_sel_op_p(r7b_sib_shr_ref, vec!["sel"], vec![sym("var"), "sib"], "sw"),
            None
        ],
        vec![
            "w4e-r5u64a-jpreds-s-into-u-declines",
            xa_be_leaf_rw_r5u64a_jpreds_ok_p(
                r5u_ref,
                vec![vec!["entry", sym("jump"), vec![vec![sym("var"), "a"]]]],
                HashMap::new(),
                r5u_cm,
                sym("u")
            ),
            None
        ],
        vec![
            "w4e-r5u64a-jpreds-u-into-s-declines",
            xa_be_leaf_rw_r5u64a_jpreds_ok_p(
                r5u_ref,
                vec![vec!["entry", sym("jump"), vec![vec![sym("var"), "b"]]]],
                HashMap::new(),
                r5u_cm,
                sym("s")
            ),
            None
        ],
        vec![
            "w4e-r5u64a-jpreds-neg-bigint-into-u-declines",
            xa_be_leaf_rw_r5u64a_jpreds_ok_p(
                r5u_ref,
                vec![vec!["entry", sym("jump"), vec![vec![sym("var"), "neg"]]]],
                HashMap::new(),
                r5u_cm,
                sym("u")
            ),
            None
        ],
        vec![
            "w4e-r5u64a-jpreds-uconst-into-s-declines",
            xa_be_leaf_rw_r5u64a_jpreds_ok_p(
                r5u_ref,
                vec![vec!["entry", sym("jump"), vec![vec![sym("var"), "pos"]]]],
                HashMap::new(),
                r5u_cm,
                sym("s")
            ),
            None
        ],
        vec![
            "w4e-r5u64a-jpreds-same-sort-ok",
            xa_be_leaf_rw_r5u64a_jpreds_ok_p(
                r5u_ref,
                vec![vec!["entry", sym("jump"), vec![vec![sym("var"), "b"]]]],
                HashMap::new(),
                r5u_cm,
                sym("u")
            ),
            true
        ],
        vec![
            "w4e-iv-ruleg-mixed-latch-distinct-ids",
            (!(head(nth(0, iv_mix_ps)) == head(nth(1, iv_mix_ps)))),
            true
        ]
    ]
}

/// Wave 4E MIR verifier unit and adversarial tests: coinductive loop-invariant wwalk/zwalk, private spill-slot wwalk,
/// rax dividend-load exemption in b1, peephole-inverted `je` fallthrough in sdiv-ex, op 142 private immediate spill,
/// and 16B leaf fast-entry alignment.
pub fn xa_be_leaf_stc_w4e_mir_cases() -> Val {
    let wits = vec![vec!["d1", sym("w2")]];
    let wits_s = vec![cons("d1", cons(sym("w2"), true))];
    let loop_ok = vec![
        vec![0, ".L0"],
        vec![28, 12, 12],
        vec![5, "e", ".Lb"],
        vec![0, ".Lh"],
        vec![1, 11, 12],
        vec![4, 0, -1],
        vec![163, 2, 2],
        vec![
            65,
            11,
            vec![sym("xa-div"), "d1", cons(sym("imm"), 18446744073709551615i128), cons(sym("gpr"), 12)]
        ],
        vec![5, "ne", ".Lh"],
        vec![21],
        vec![0, ".Lb"],
        vec![21]
    ];
    let loop_bad = vec![
        vec![0, ".L0"],
        vec![28, 12, 12],
        vec![5, "e", ".Lb"],
        vec![0, ".Lh"],
        vec![1, 11, 12],
        vec![4, 0, -1],
        vec![163, 2, 2],
        vec![
            65,
            11,
            vec![sym("xa-div"), "d1", cons(sym("imm"), 18446744073709551615i128), cons(sym("gpr"), 12)]
        ],
        vec![12, 12, 1],
        vec![28, 8, 8],
        vec![5, "ne", ".Lh"],
        vec![21],
        vec![0, ".Lb"],
        vec![21]
    ];
    let rax_ok = vec![
        vec![0, ".L0"],
        vec![28, 0, 0],
        vec![5, "e", ".Lb"],
        vec![1, 11, 0],
        vec![4, 0, -1],
        vec![163, 2, 2],
        vec![
            65,
            11,
            vec![sym("xa-div"), "d1", cons(sym("imm"), 18446744073709551615i128), cons(sym("gpr"), 0)]
        ],
        vec![21],
        vec![0, ".Lb"],
        vec![21]
    ];
    let je_ok = vec![
        vec![0, ".L0"],
        vec![28, 8, 8],
        vec![5, "e", ".Lb"],
        vec![1, 0, 7],
        vec![1, 2, 8],
        vec![1, 11, 2],
        vec![10, 2, -1],
        vec![5, "ne", ".Lok"],
        vec![4, 2, -9223372036854775808],
        vec![22, 0, 2],
        vec![5, "e", ".Lovf"],
        vec![0, ".Lok"],
        vec![52],
        vec![66, 11, vec![sym("xa-div"), "d1", cons(sym("gpr"), 0), cons(sym("gpr"), 2)]],
        vec![21],
        vec![0, ".Lovf"],
        vec![21],
        vec![0, ".Lb"],
        vec![21]
    ];
    let je_bad = vec![
        vec![0, ".L0"],
        vec![28, 8, 8],
        vec![5, "e", ".Lb"],
        vec![1, 0, 7],
        vec![1, 2, 8],
        vec![1, 11, 2],
        vec![10, 2, -1],
        vec![5, "ne", ".Lok"],
        vec![4, 2, 0],
        vec![22, 0, 2],
        vec![5, "e", ".Lovf"],
        vec![0, ".Lok"],
        vec![52],
        vec![66, 11, vec![sym("xa-div"), "d1", cons(sym("gpr"), 0), cons(sym("gpr"), 2)]],
        vec![21],
        vec![0, ".Lovf"],
        vec![21],
        vec![0, ".Lb"],
        vec![21]
    ];
    let sp_ok = vec![
        vec![0, ".L0"],
        vec![28, 7, 7],
        vec![5, "e", ".Lb"],
        vec![3, 5, -16, 7],
        vec![2, 11, 5, -16],
        vec![4, 0, 10],
        vec![163, 2, 2],
        vec![65, 11, vec![sym("xa-div"), "d1", cons(sym("imm"), 10), cons(sym("mem"), -16)]],
        vec![21],
        vec![0, ".Lb"],
        vec![21]
    ];
    let sp_bad = vec![
        vec![0, ".L0"],
        vec![28, 7, 7],
        vec![5, "e", ".Lb"],
        vec![3, 5, -16, 7],
        vec![142, 5, -16, 0],
        vec![2, 11, 5, -16],
        vec![4, 0, 10],
        vec![163, 2, 2],
        vec![65, 11, vec![sym("xa-div"), "d1", cons(sym("imm"), 10), cons(sym("mem"), -16)]],
        vec![21],
        vec![0, ".Lb"],
        vec![21]
    ];
    let mo = vec![None, -48, -8, None];
    vec![
        vec!["w4e-mir-loop-inv-wwalk-ok", xa_be_x64_leaf_div_ok_p(loop_ok, wits, None), true],
        vec!["w4e-mir-loop-mutated-wwalk-rejects", xa_be_x64_leaf_div_ok_p(loop_bad, wits, None), None],
        vec!["w4e-mir-rax-divisor-b1-ok", xa_be_x64_leaf_div_ok_p(rax_ok, wits, None), true],
        vec!["w4e-mir-sdiv-je-fallthrough-ok", xa_be_x64_leaf_div_ok_p(je_ok, wits, None), true],
        vec!["w4e-mir-sdiv-je-wrong-imm-rejects", xa_be_x64_leaf_div_ok_p(je_bad, wits, None), None],
        vec!["w4e-mir-spill-slot-wwalk-ok", xa_be_x64_leaf_div_ok_p(sp_ok, wits, None), true],
        vec!["w4e-mir-spill-slot-clobbered-rejects", xa_be_x64_leaf_div_ok_p(sp_bad, wits, None), None],
        vec!["w4e-mir-op142-priv-spill-ok", xa_be_x64_leaf_spill_p(vec![142, 5, -40, 800], mo), true],
        vec!["w4e-mir-op142-pos-slot-rejects", xa_be_x64_leaf_spill_p(vec![142, 5, 16, 800], mo), None],
        vec!["w4e-mir-op142-pre-ok", xa_be_x64_leaf_pre_ins_ex_p(vec![142, 5, -40, 800], -48, -8), true],
        vec![
            "w4e-mir-op142-remap-ok",
            xa_be_x64_leaf_remap_spills(vec![vec![142, 5, -40, 800]], -16, None),
            vec![vec![142, 5, -56, 800]]
        ],
        vec![
            "w4e-mir-zwalk-sar-loop-ok",
            xa_be_x64_leaf_div_ok_p(
                vec![
                    vec![0, ".L0"],
                    vec![28, 7, 7],
                    vec![5, "e", ".Lb"],
                    vec![0, ".Lh"],
                    vec![1, 11, 7],
                    vec![36, 11, 3],
                    vec![4, 0, -1],
                    vec![163, 2, 2],
                    vec![
                        65,
                        11,
                        vec![sym("xa-div"), "d1", cons(sym("imm"), 18446744073709551615i128), cons(sym("gpr"), 11)]
                    ],
                    vec![11, 7, 16],
                    vec![5, "ne", ".Lh"],
                    vec![21],
                    vec![0, ".Lb"],
                    vec![21]
                ],
                wits_s,
                vec![7]
            ),
            true
        ],
        vec![
            "w4e-mir-zwalk-sar-loop-unaligned-rejects",
            xa_be_x64_leaf_div_ok_p(
                vec![
                    vec![0, ".L0"],
                    vec![28, 7, 7],
                    vec![5, "e", ".Lb"],
                    vec![0, ".Lh"],
                    vec![1, 11, 7],
                    vec![36, 11, 3],
                    vec![4, 0, -1],
                    vec![163, 2, 2],
                    vec![
                        65,
                        11,
                        vec![sym("xa-div"), "d1", cons(sym("imm"), 18446744073709551615i128), cons(sym("gpr"), 11)]
                    ],
                    vec![11, 7, 1],
                    vec![5, "ne", ".Lh"],
                    vec![21],
                    vec![0, ".Lb"],
                    vec![21]
                ],
                wits_s,
                vec![7]
            ),
            None
        ],
        vec![
            "w4e-a64-slot-partial-overlap-detected",
            xa_be_a64_leaf_slot_written_p(vec![sym("stur-x"), 0, 29, -20], -16),
            true
        ],
        vec![
            "w4e-a64-slot-disjoint-not-written",
            xa_be_a64_leaf_slot_written_p(vec![sym("stur-x"), 0, 29, -24], -16),
            None
        ]
    ]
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
                    xa_append_fast(
                        xa_be_leaf_stc_t9_cases(),
                        xa_append_fast(
                            xa_be_leaf_stc_t15b_cases(),
                            xa_append_fast(
                                xa_be_leaf_stc_w4a2_b0_cases(),
                                xa_append_fast(
                                    xa_be_leaf_stc_w4a2_sp_cases(),
                                    xa_append_fast(
                                        xa_be_leaf_stc_w4a2_r2_cases(),
                                        xa_append_fast(
                                            xa_be_leaf_stc_csh_cases(),
                                            xa_append_fast(
                                                xa_be_leaf_stc_w4a3_cls_cases(),
                                                xa_append_fast(
                                                    xa_be_leaf_stc_w4a3_mir_cases(),
                                                    xa_append_fast(
                                                        xa_be_leaf_stc_w4a3_r2_cases(),
                                                        xa_append_fast(
                                                            xa_be_leaf_stc_w4a3_r3_asm_cases(),
                                                            xa_append_fast(
                                                                xa_be_leaf_stc_w4a3_r3_mir_cases(),
                                                                xa_append_fast(
                                                                    xa_be_leaf_stc_w4a3_r4_asm_cases(),
                                                                    xa_append_fast(
                                                                        xa_be_leaf_stc_w4c_air_cases(),
                                                                        xa_append_fast(
                                                                            xa_be_leaf_stc_w4c_mir_cases(),
                                                                            xa_append_fast(
                                                                                xa_be_leaf_stc_w4d_air_cases(),
                                                                                xa_append_fast(
                                                                                    xa_be_leaf_stc_w4d_iv_cases(),
                                                                                    xa_append_fast(
                                                                                        xa_be_leaf_stc_w4d_r2_iv_cases(),
                                                                                        xa_append_fast(
                                                                                            xa_be_leaf_stc_w4d_r2_rw_cases(),
                                                                                            xa_append_fast(
                                                                                                xa_be_leaf_stc_w4d_sel_rp_cases(),
                                                                                                xa_append_fast(
                                                                                                    xa_be_leaf_stc_w4e_iv_cases(),
                                                                                                    xa_append_fast(xa_be_leaf_stc_w4e_rw_cases(), xa_be_leaf_stc_w4e_mir_cases())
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
        ),
        0
    )).to_string())
}

