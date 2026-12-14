// [Alien pure view (rust) | 36 fns, 0 structs | 1 effectful]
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

/// True when instruction ins occurs in the list xs.
pub fn xa_be_leaf_st_has_ins_p(xs: Val, ins: Val) -> Val {
    if xs.is_none() {
        None
    } else if (head(xs) == ins) {
        true
    } else {
        xa_be_leaf_st_has_ins_p(tail(xs), ins)
    }
}

/// Unify fixture src and run the x86-64 clone with every independent check, volatile target (Win64 when win64-p):
/// the tier (1 or 2), or 0 when declined.
pub fn xa_be_leaf_st_x64_tier(src: Val, cps: Val, cret: Val, win64_p: Val) -> Val {
    let u = xa_be_leaf_unify(xa_be_leaf_st_fn(src, ""), cps, cret);
    if u.is_none() {
        -1
    } else {
        let tags = nth(3, u);
        let tl = xa_be_leaf_ub_tag_list(xa_air_fn_params(xa_be_leaf_st_fn(src, "")), tags);
        let ir = xa_be_x64_leaf_u_compile(
            nth(0, u),
            "f",
            "t",
            if al_truthy(&(win64_p)) {
                xa_be_x64_leaf_ra_tgt_win64()
            } else {
                xa_be_x64_leaf_ra_tgt_sysv()
            },
            None
        );
        let fixr = xa_be_x64_leaf_fix_regs_tags(
            xa_be_leaf_entry_params(cps, tl),
            (if al_truthy(&(win64_p)) { vec![1, 2, 8, 9] } else { vec![7, 6, 2, 1, 8, 9] }),
            0,
            None
        );
        let r = xa_be_x64_leaf_u_clone_checked(
            ir,
            "f",
            "t",
            fixr,
            win64_p,
            None,
            xa_be_leaf_mem_ok_p(nth(0, u), tl),
            None,
            nth(4, u)
        );
        if r.is_none() {
            0
        } else {
            r[1]
        }
    }
}

/// Same on AArch64: the tier, 0 when declined, -1 when the unified pipeline declined.
pub fn xa_be_leaf_st_a64_tier(src: Val, cps: Val, cret: Val) -> Val {
    let u = xa_be_leaf_unify(xa_be_leaf_st_fn(src, ""), cps, cret);
    if u.is_none() {
        -1
    } else {
        let tl = xa_be_leaf_ub_tag_list(xa_air_fn_params(xa_be_leaf_st_fn(src, "")), nth(3, u));
        let rc = xa_be_leaf_count_regs(cps, 0, 0);
        let ir = xa_be_a64_leaf_u_compile(nth(0, u), "f", "t", xa_be_a64_leaf_ra_tgt());
        let r = xa_be_a64_leaf_u_clone_checked(
            ir,
            "f",
            "t",
            xa_be_a64_leaf_fix_regs(xa_be_leaf_entry_params(cps, tl), 0, None),
            head(rc),
            tail(rc),
            xa_be_leaf_clone_ret_ty(nth(0, u)),
            None,
            xa_be_leaf_mem_ok_p(nth(0, u), tl),
            nth(4, u)
        );
        if r.is_none() {
            0
        } else {
            r[1]
        }
    }
}

/// Compile the unified clone of fixture src for AArch64: the raw MIR list or nil (debug helper).
pub fn xa_be_leaf_st_a64_mir(src: Val, cps: Val, cret: Val) -> Val {
    let u = xa_be_leaf_unify(xa_be_leaf_st_fn(src, ""), cps, cret);
    if u.is_none() {
        None
    } else {
        xa_be_a64_leaf_u_compile(nth(0, u), "f", "t", xa_be_a64_leaf_ra_tgt())
    }
}

/// Debug entry: unify function fname of the AIR-L module text in file path (C params cps, C return cret) and compile
/// its clone for x86-64 (win64-p, cs-p select the RA target): `(lfn-ok mir clone)`.
// !caps: (!fs-ro)
pub fn xa_be_leaf_st_dbg_x64(path: Val, fname: Val, cps: Val, cret: Val, win64_p: Val, cs_p: Val) -> Val {
    let f = xa_be_leaf_st_fn(read_file(path), fname);
    let u = xa_be_leaf_unify(f, cps, cret);
    if u.is_none() {
        vec![None, None, None]
    } else {
        let ir = xa_be_x64_leaf_u_compile(
            nth(0, u),
            "f",
            "t",
            (if al_truthy(&(cs_p)) { xa_be_x64_leaf_ra_tgt_cs(win64_p) } else { (if al_truthy(&(win64_p)) { xa_be_x64_leaf_ra_tgt_win64() } else { xa_be_x64_leaf_ra_tgt_sysv() }) }),
            None
        );
        vec![
            true,
            ir,
            if ir.is_none() {
                None
            } else {
                xa_be_x64_leaf_clone_u(ir, "f", "t", None, win64_p, cs_p, None, true)
            }
        ]
    }
}

pub fn xa_be_leaf_st_ctx_cases() -> Val {
    let f = xa_be_leaf_st_bail_fn();
    let fm = map_put(HashMap::new(), xa_air_fn_name(f), vec!["f", ""]);
    let x = xa_be_x64_compile_fn_ra_sv_td_nhr(
        f,
        fm,
        xa_be_leaf_ctx_data_map("t", None),
        xa_cmod_new(),
        None,
        true,
        xa_be_x64_leaf_ra_tgt_sysv(),
        HashMap::new(),
        None,
        None,
        None
    );
    let a = xa_be_a64_compile_fn_with_tgt_sv_nhr(
        f,
        fm,
        xa_be_leaf_ctx_data_map("t", None),
        xa_cmod_new(),
        None,
        true,
        xa_be_a64_leaf_ra_tgt(),
        HashMap::new(),
        None
    );
    vec![
        vec![
            "x64-ctx-lowers-to-jmp-bail",
            xa_be_leaf_st_has_ins_p(nth(0, tail(x)), vec![7, ".Lleaf_bail_t"]),
            true
        ],
        vec![
            "a64-ctx-lowers-to-b-bail",
            xa_be_leaf_st_has_ins_p(nth(0, tail(a)), vec![sym("b"), ".Lleaf_bail_t"]),
            true
        ],
        vec!["ctx-of-plain-map", xa_be_leaf_ctx_of(HashMap::new()), None],
        vec![
            "ctx-of-string-key",
            xa_be_leaf_ctx_of(map_put(HashMap::new(), "xa-leaf-clone-ctx", vec![sym("leaf-ctx"), "t", ".Lleaf_bail_t", None])),
            None
        ],
        vec![
            "ctx-of-forged-shape",
            xa_be_leaf_ctx_of(map_put(HashMap::new(), sym("xa-leaf-clone-ctx"), vec![sym("leaf-ctx"), "t"])),
            None
        ],
        vec![
            "ctx-of-forged-tag",
            xa_be_leaf_ctx_of(map_put(HashMap::new(), sym("xa-leaf-clone-ctx"), vec![sym("other"), "t", ".L", None])),
            None
        ],
        vec!["ctx-of-valid", (xa_be_leaf_ctx_of(xa_be_leaf_ctx_data_map("k", None)))[2], ".Lleaf_bail_k"],
        vec![
            "three-symbol-names",
            vec![xa_be_leaf_fast_lbl("k"), xa_be_leaf_slow_lbl("k"), xa_be_leaf_bail_lbl("k")],
            vec!["xa_lf_fast_k", "xa_lf_slow_k", ".Lleaf_bail_k"]
        ]
    ]
}

pub fn xa_be_leaf_st_tier_cases() -> Val {
    vec![
        vec![
            "x64-pkt-parse-tier1",
            xa_be_leaf_st_x64_tier(xa_be_leaf_fx_pkt(), xa_be_leaf_st_pp(), "int", None),
            1
        ],
        vec![
            "x64-add1-tier2",
            xa_be_leaf_st_x64_tier(xa_be_leaf_fx_add1(), vec![cons("x", "i64")], "i64", None),
            2
        ],
        vec![
            "x64-read-u8-tier1",
            xa_be_leaf_st_x64_tier(xa_be_leaf_fx_readu8(), vec![cons("p", "c-ptr")], "i64", None),
            1
        ],
        vec![
            "x64-write-i32-tier2",
            xa_be_leaf_st_x64_tier(xa_be_leaf_fx_writei32(), vec![cons("p", "c-ptr"), cons("v", "i64")], "i64", None),
            2
        ],
        vec![
            "x64-u64-mix-tier1",
            xa_be_leaf_st_x64_tier(xa_be_leaf_fx_u64mix(), xa_be_leaf_st_uu(), "u64", None),
            1
        ],
        vec![
            "x64-win64-pkt-parse-tier1",
            xa_be_leaf_st_x64_tier(xa_be_leaf_fx_pkt(), xa_be_leaf_st_pp(), "int", true),
            1
        ],
        vec![
            "x64-f64add-tier1",
            xa_be_leaf_st_x64_tier(xa_be_leaf_fx_f64add(), xa_be_leaf_st_ff(), "f64", None),
            1
        ],
        vec![
            "x64-noop-alloc-declined",
            xa_be_leaf_st_x64_tier(xa_be_leaf_fx_noop(), vec![cons("x", "i64")], "i64", None),
            -1
        ],
        vec![
            "a64-pkt-parse-tier1",
            xa_be_leaf_st_a64_tier(xa_be_leaf_fx_pkt(), xa_be_leaf_st_pp(), "int"),
            1
        ],
        vec![
            "a64-add1-tier2",
            xa_be_leaf_st_a64_tier(xa_be_leaf_fx_add1(), vec![cons("x", "i64")], "i64"),
            2
        ],
        vec![
            "a64-read-u8-tier1",
            xa_be_leaf_st_a64_tier(xa_be_leaf_fx_readu8(), vec![cons("p", "c-ptr")], "i64"),
            1
        ],
        vec![
            "a64-write-i32-tier2",
            xa_be_leaf_st_a64_tier(xa_be_leaf_fx_writei32(), vec![cons("p", "c-ptr"), cons("v", "i64")], "i64"),
            2
        ],
        vec![
            "a64-u64-mix-tier1",
            xa_be_leaf_st_a64_tier(xa_be_leaf_fx_u64mix(), xa_be_leaf_st_uu(), "u64"),
            1
        ],
        vec![
            "a64-f64add-tier1",
            xa_be_leaf_st_a64_tier(xa_be_leaf_fx_f64add(), xa_be_leaf_st_ff(), "f64"),
            1
        ]
    ]
}

pub fn xa_be_leaf_st_desc_cases() -> Val {
    let d2 = xa_be_x64_leaf_mk_desc("sysv", vec![3, 12], true, vec![cons(sym("g"), 7), cons(sym("g"), 6)], 0);
    let d3 = xa_be_x64_leaf_mk_desc("sysv", vec![3, 12, 13], None, None, 16);
    let a3 = xa_be_a64_leaf_mk_desc(vec![19, 20, 21], true, vec![cons(sym("g"), 0), cons(sym("f"), 0)]);
    let bad = xa_be_leaf_st_frameless_cs_bad();
    vec![
        vec!["x64-desc-k2-raw-ok", xa_be_leaf_desc_ok_p(d2, 2), true],
        vec!["x64-desc-k2-raw-n16", xa_be_leaf_desc_n(d2), 16],
        vec!["x64-desc-k3-spill-align", (al_wrap((al_wrap((8 * 3)) + xa_be_leaf_desc_n(d3))) & 15), 0],
        vec!["x64-desc-k3-ok", xa_be_leaf_desc_ok_p(d3, 1), true],
        vec!["a64-desc-odd-cs-ok", xa_be_leaf_desc_ok_p(a3, 2), true],
        vec!["a64-desc-odd-cs-n", xa_be_leaf_desc_n(a3), 48],
        vec![
            "x64-desc-rejects-rbp-cs",
            xa_be_leaf_desc_ok_p(xa_be_leaf_mk_desc("x86-64", "sysv", true, None, vec![5], 8, None), 1),
            None
        ],
        vec![
            "x64-desc-rejects-r11-cs",
            xa_be_leaf_desc_ok_p(xa_be_leaf_mk_desc("x86-64", "sysv", true, None, vec![11], 8, None), 1),
            None
        ],
        vec![
            "x64-desc-rejects-dup-cs",
            xa_be_leaf_desc_ok_p(xa_be_leaf_mk_desc("x86-64", "sysv", true, None, vec![3, 3], 0, None), 1),
            None
        ],
        vec![
            "x64-desc-rejects-misaligned",
            xa_be_leaf_desc_ok_p(xa_be_leaf_mk_desc("x86-64", "sysv", true, None, vec![3], 0, None), 1),
            None
        ],
        vec![
            "x64-desc-rejects-save-outside",
            xa_be_leaf_desc_ok_p(
                xa_be_leaf_mk_desc("x86-64", "sysv", true, true, None, 16, vec![vec![sym("g"), 7, -24]]),
                2
            ),
            None
        ],
        vec![
            "x64-desc-rejects-overlap",
            xa_be_leaf_desc_ok_p(
                xa_be_leaf_mk_desc(
                    "x86-64",
                    "sysv",
                    true,
                    true,
                    None,
                    16,
                    vec![vec![sym("g"), 7, -8], vec![sym("g"), 6, -8]]
                ),
                2
            ),
            None
        ],
        vec![
            "x64-desc-win64-tier2-cap",
            xa_be_leaf_desc_ok_p(xa_be_leaf_mk_desc("x86-64", "win64", true, None, None, 4000, None), 2),
            None
        ],
        vec![
            "x64-desc-win64-tier1-4000",
            xa_be_leaf_desc_ok_p(xa_be_leaf_mk_desc("x86-64", "win64", true, None, None, 4000, None), 1),
            true
        ],
        vec![
            "x64-desc-win64-tier2-1024",
            xa_be_leaf_desc_ok_p(xa_be_leaf_mk_desc("x86-64", "win64", true, None, None, 1024, None), 2),
            true
        ],
        vec![
            "x64-desc-win64-tier2-1040",
            xa_be_leaf_desc_ok_p(xa_be_leaf_mk_desc("x86-64", "win64", true, None, None, 1040, None), 2),
            None
        ],
        vec![
            "x64-desc-win64-tier2-1032-cs1",
            xa_be_leaf_desc_ok_p(xa_be_leaf_mk_desc("x86-64", "win64", true, None, vec![3], 1032, None), 2),
            None
        ],
        vec![
            "x64-desc-win64-tier1-1040",
            xa_be_leaf_desc_ok_p(xa_be_leaf_mk_desc("x86-64", "win64", true, None, None, 1040, None), 1),
            true
        ],
        vec![
            "x64-desc-win64-tier1-3984",
            xa_be_leaf_desc_ok_p(xa_be_leaf_mk_desc("x86-64", "win64", true, None, None, 3984, None), 1),
            true
        ],
        vec![
            "x64-desc-rejects-4097",
            xa_be_leaf_desc_ok_p(xa_be_leaf_mk_desc("x86-64", "sysv", true, None, None, 4112, None), 1),
            None
        ],
        vec![
            "a64-desc-rejects-x18",
            xa_be_leaf_desc_ok_p(xa_be_leaf_mk_desc("aarch64", "aapcs64", true, None, vec![18], 16, None), 1),
            None
        ],
        vec![
            "a64-desc-rejects-x28",
            xa_be_leaf_desc_ok_p(xa_be_leaf_mk_desc("aarch64", "aapcs64", true, None, vec![28], 16, None), 1),
            None
        ],
        vec![
            "frameless-desc-ok",
            xa_be_leaf_desc_ok_p(xa_be_leaf_frameless_desc("x86-64", "sysv"), 1),
            true
        ],
        vec!["frameless-desc-with-cs-bad", bad, None],
        vec![
            "x64-prologue",
            xa_be_x64_leaf_prologue(d2),
            vec![
                vec![18, 5],
                vec![1, 5, 4],
                vec![18, 3],
                vec![18, 12],
                vec![12, 4, 16],
                vec![3, 5, -24, 7],
                vec![3, 5, -32, 6]
            ]
        ],
        vec![
            "x64-epilogue-reverse-pops",
            xa_be_x64_leaf_epilogue(d2, vec![21]),
            vec![vec![11, 4, 16], vec![19, 12], vec![19, 3], vec![19, 5], vec![21]]
        ],
        vec![
            "x64-bail-stub",
            xa_be_x64_leaf_bail_stub(d2, "k"),
            vec![
                vec![0, ".Lleaf_bail_k"],
                vec![2, 7, 5, -24],
                vec![2, 6, 5, -32],
                vec![11, 4, 16],
                vec![19, 12],
                vec![19, 3],
                vec![19, 5],
                vec![7, "xa_lf_slow_k"]
            ]
        ],
        vec![
            "a64-prologue-xzr-pair",
            xa_be_a64_leaf_prologue(a3),
            vec![
                vec![sym("stp-pre"), 29, 30, 31, -2],
                vec![sym("mov-rr"), 29, 31],
                vec![sym("sub-i"), 31, 31, 48],
                vec![sym("stp-off"), 19, 20, 29, -2],
                vec![sym("stp-off"), 21, 31, 29, -4],
                vec![sym("stur-x"), 0, 29, -40],
                vec![sym("stur-d"), 0, 29, -48]
            ]
        ],
        vec![
            "a64-epilogue",
            xa_be_a64_leaf_epilogue(a3, vec![sym("ret")]),
            vec![
                vec![sym("ldp-off"), 19, 20, 29, -2],
                vec![sym("ldp-off"), 21, 31, 29, -4],
                vec![sym("mov-rr"), 31, 29],
                vec![sym("ldp-post"), 29, 30, 31, 2],
                vec![sym("ret")]
            ]
        ]
    ]
}

/// A frameless descriptor that nevertheless names a callee-saved register (must be rejected).
pub fn xa_be_leaf_st_frameless_cs_bad() -> Val {
    xa_be_leaf_desc_ok_p(xa_be_leaf_mk_desc("x86-64", "sysv", None, None, vec![3], 0, None), 1)
}

pub fn xa_be_leaf_st_mir_cases() -> Val {
    let lm = map_put(HashMap::new(), ".Lx", true);
    let sys = xa_be_x64_leaf_rmask(None, None);
    let sys_cs = xa_be_x64_leaf_rmask(None, true);
    let w64 = xa_be_x64_leaf_rmask(true, None);
    let s0 = vec![3, 0, 0];
    let s_cs = vec![524291, 0, 0];
    vec![
        vec![
            "x64-load-base-rdi-mem",
            (xa_be_x64_leaf_mir_regs(vec![2, 0, 7, 8], lm, sys, None, true) > 0),
            true
        ],
        vec!["x64-load-without-mem-p", xa_be_x64_leaf_mir_regs(vec![2, 0, 7, 8], lm, sys, None, None), -1],
        vec!["x64-gs-load", xa_be_x64_leaf_mir_regs(vec![70, 0, 504], lm, sys, None, true), -1],
        vec!["x64-rsp-base", xa_be_x64_leaf_mir_regs(vec![2, 0, 4, 8], lm, sys, None, true), -1],
        vec!["x64-rbp-base-no-spill", xa_be_x64_leaf_mir_regs(vec![2, 0, 5, -8], lm, sys, None, true), -1],
        vec![
            "x64-rbp-spill-slot",
            (xa_be_x64_leaf_mir_regs(vec![2, 0, 5, -16], lm, sys, None, vec![true, -24, -8]) > 0),
            true
        ],
        vec![
            "x64-rbp-spill-out-of-range",
            xa_be_x64_leaf_mir_regs(vec![2, 0, 5, -32], lm, sys, None, vec![true, -24, -8]),
            -1
        ],
        vec!["x64-win64-xmm6", xa_be_x64_leaf_mir_regs(vec![95, 6, 7, 0], lm, w64, true, true), -1],
        vec!["x64-win64-rdi-forbidden", xa_be_x64_leaf_mir_regs(vec![1, 0, 7], lm, w64, true, None), -1],
        vec!["x64-div-r32-forbidden", xa_be_x64_leaf_mir_regs(vec![238, 11], lm, sys, None, true), -1],
        vec!["x64-index-rsp-forbidden", xa_be_x64_leaf_mir_regs(vec![44, 0, 7, 4], lm, sys, None, true), -1],
        vec![
            "x64-index-r12-allowed",
            (xa_be_x64_leaf_mir_regs(vec![44, 0, 7, 12], lm, sys_cs, None, true) > 0),
            true
        ],
        vec![
            "x64-disp-over-int32",
            xa_be_x64_leaf_mir_regs(vec![2, 0, 7, 4294967296], lm, sys, None, true),
            -1
        ],
        vec!["x64-call-forbidden", xa_be_x64_leaf_mir_regs(vec![9, "rt_div_zero"], lm, sys, None, true), -1],
        vec!["x64-rbx-needs-cs", xa_be_x64_leaf_mir_regs(vec![1, 3, 0], lm, sys, None, None), -1],
        vec!["x64-rbx-with-cs", (xa_be_x64_leaf_mir_regs(vec![1, 3, 0], lm, sys_cs, None, None) > 0), true],
        vec!["x64-branch-outside", xa_be_x64_leaf_mir_regs(vec![7, ".Lnope"], lm, sys, None, None), -1],
        vec!["x64-div-r", xa_be_x64_leaf_mir_regs(vec![65, 11], lm, sys, None, None), 2055],
        vec![
            "a64-x18-write",
            xa_be_a64_leaf_u_mins(vec![sym("movz"), 18, 0, 0], s0, xa_be_a64_leaf_gmask(None), None),
            sym("fail")
        ],
        vec![
            "a64-x28-read",
            xa_be_a64_leaf_u_mins(vec![sym("mov-rr"), 0, 28], s0, xa_be_a64_leaf_gmask(true), None),
            sym("fail")
        ],
        vec![
            "a64-d8-write",
            xa_be_a64_leaf_u_mins(vec![sym("fmov-dx"), 8, 0], s0, xa_be_a64_leaf_gmask(None), None),
            sym("fail")
        ],
        vec![
            "a64-ldr-sp-base",
            xa_be_a64_leaf_u_mins(vec![sym("ldr-x"), 0, 31, 0], s0, xa_be_a64_leaf_gmask(None), true),
            sym("fail")
        ],
        vec![
            "a64-ldr-x29-base",
            xa_be_a64_leaf_u_mins(vec![sym("ldr-x"), 0, 29, 0], s0, xa_be_a64_leaf_gmask(None), true),
            sym("fail")
        ],
        vec![
            "a64-ldr-misaligned",
            xa_be_a64_leaf_u_mins(vec![sym("ldr-x"), 0, 1, 4], s0, xa_be_a64_leaf_gmask(None), true),
            sym("fail")
        ],
        vec![
            "a64-ldr-ok",
            vecp(xa_be_a64_leaf_u_mins(vec![sym("ldr-x"), 2, 1, 8], s0, xa_be_a64_leaf_gmask(None), true)),
            true
        ],
        vec![
            "a64-ldr-without-mem-p",
            xa_be_a64_leaf_u_mins(vec![sym("ldr-x"), 2, 1, 8], s0, xa_be_a64_leaf_gmask(None), None),
            sym("fail")
        ],
        vec![
            "a64-x19-needs-cs",
            xa_be_a64_leaf_u_mins(vec![sym("mov-rr"), 19, 0], s0, xa_be_a64_leaf_gmask(None), None),
            sym("fail")
        ],
        vec![
            "a64-x19-with-cs-split-masks",
            (xa_be_a64_leaf_u_mins(vec![sym("add-r"), 0, 19, 1], s_cs, xa_be_a64_leaf_gmask(true), None))[2],
            0
        ],
        vec![
            "a64-udiv32-forbidden",
            xa_be_a64_leaf_u_mins(vec![sym("udiv32"), 0, 0, 1], s0, xa_be_a64_leaf_gmask(None), true),
            sym("fail")
        ],
        vec![
            "a64-bl-forbidden",
            xa_be_a64_leaf_u_mins(vec![sym("bl"), "rt_div_zero"], s0, xa_be_a64_leaf_gmask(None), true),
            sym("fail")
        ]
    ]
}

pub fn xa_be_leaf_st_flag_cases() -> Val {
    vec![
        vec!["x64-mov-no-write", xa_be_x64_leaf_flags_may_write_p(vec![1, 0, 1]), None],
        vec!["x64-cqo-no-write", xa_be_x64_leaf_flags_may_write_p(vec![52]), None],
        vec!["x64-setcc-no-write", xa_be_x64_leaf_flags_may_write_p(vec![140, "e", 0]), None],
        vec!["x64-shl-cl-writes", xa_be_x64_leaf_flags_may_write_p(vec![57, 0]), true],
        vec!["x64-shr-cl-writes", xa_be_x64_leaf_flags_may_write_p(vec![58, 0]), true],
        vec!["x64-sar-cl-writes", xa_be_x64_leaf_flags_may_write_p(vec![67, 0]), true],
        vec!["x64-shl-imm-writes", xa_be_x64_leaf_flags_may_write_p(vec![34, 0, 3]), true],
        vec!["x64-ror-writes", xa_be_x64_leaf_flags_may_write_p(vec![183, 0, 5]), true],
        vec!["x64-imul-writes", xa_be_x64_leaf_flags_may_write_p(vec![37, 0, 1]), true],
        vec!["x64-div-writes", xa_be_x64_leaf_flags_may_write_p(vec![65, 11]), true],
        vec!["x64-unknown-writes", xa_be_x64_leaf_flags_may_write_p(vec![999, 0]), true],
        vec!["a64-csel-no-write", xa_be_a64_leaf_nzcv_may_write_p(vec![sym("csel"), 0, 1, 2, "eq"]), None],
        vec![
            "a64-and-bm-no-write",
            xa_be_a64_leaf_nzcv_may_write_p(vec![sym("and-bm"), 0, 1, 1, 0, 7]),
            None
        ],
        vec!["a64-tst-bm-writes", xa_be_a64_leaf_nzcv_may_write_p(vec![sym("tst-bm"), 0, 0, 7]), true],
        vec!["a64-tst-bm0-writes", xa_be_a64_leaf_nzcv_may_write_p(vec![sym("tst-bm0"), 0, 0, 7]), true],
        vec!["a64-adds-writes", xa_be_a64_leaf_nzcv_may_write_p(vec![sym("adds-r"), 0, 1, 2]), true],
        vec!["a64-cmp-writes", xa_be_a64_leaf_nzcv_may_write_p(vec![sym("cmp-i"), 0, 0]), true],
        vec!["a64-udiv-writes", xa_be_a64_leaf_nzcv_may_write_p(vec![sym("udiv"), 0, 1, 2]), true],
        vec!["a64-unknown-writes", xa_be_a64_leaf_nzcv_may_write_p(vec![sym("frob"), 0]), true]
    ]
}

pub fn xa_be_leaf_st_prefix_ok(xs: Val, isa: Val) -> Val {
    xa_be_leaf_prefix_ok_p(xa_air_list_to_vec(xs), isa, ".Lb")
}

pub fn xa_be_leaf_st_prefix_cases() -> Val {
    vec![
        vec![
            "x64-pre-test-then-bail",
            xa_be_leaf_st_prefix_ok(vec![vec![0, ".L0"], vec![28, 7, 7], vec![5, "e", ".Lb"], vec![2, 0, 7, 0], vec![21]], "x86-64"),
            true
        ],
        vec![
            "x64-load-before-bail",
            xa_be_leaf_st_prefix_ok(vec![vec![0, ".L0"], vec![2, 0, 7, 0], vec![28, 0, 0], vec![5, "e", ".Lb"], vec![21]], "x86-64"),
            None
        ],
        vec![
            "x64-store-before-bail",
            xa_be_leaf_st_prefix_ok(vec![vec![0, ".L0"], vec![3, 7, 0, 6], vec![7, ".Lb"]], "x86-64"),
            None
        ],
        vec![
            "x64-fp-before-bail",
            xa_be_leaf_st_prefix_ok(vec![vec![0, ".L0"], vec![86, 0, 1], vec![7, ".Lb"]], "x86-64"),
            None
        ],
        vec![
            "x64-div-before-bail",
            xa_be_leaf_st_prefix_ok(vec![vec![0, ".L0"], vec![163, 2, 2], vec![65, 11], vec![7, ".Lb"]], "x86-64"),
            None
        ],
        vec![
            "x64-popcnt-before-bail",
            xa_be_leaf_st_prefix_ok(vec![vec![0, ".L0"], vec![69, 0, 1], vec![7, ".Lb"]], "x86-64"),
            None
        ],
        vec![
            "x64-join-one-touched-path",
            xa_be_leaf_st_prefix_ok(vec![
                vec![0, ".L0"],
                vec![28, 7, 7],
                vec![5, "e", ".L2"],
                vec![2, 0, 7, 0],
                vec![0, ".L2"],
                vec![7, ".Lb"]
            ], "x86-64"),
            None
        ],
        vec![
            "x64-loop-back-touched",
            xa_be_leaf_st_prefix_ok(vec![vec![0, ".L0"], vec![28, 7, 7], vec![5, "e", ".Lb"], vec![3, 7, 0, 6], vec![7, ".L0"]], "x86-64"),
            None
        ],
        vec![
            "x64-spill-move-is-pre",
            xa_be_leaf_st_prefix_ok(vec![vec![0, ".L0"], vec![3, 5, -16, 7], vec![2, 7, 5, -16], vec![7, ".Lb"]], "x86-64"),
            true
        ],
        vec![
            "a64-load-before-bail",
            xa_be_leaf_st_prefix_ok(vec![vec![sym("lbl"), ".L0"], vec![sym("ldr-x"), 0, 1, 0], vec![sym("b"), ".Lb"]], "aarch64"),
            None
        ],
        vec![
            "a64-fadd-before-bail",
            xa_be_leaf_st_prefix_ok(vec![
                vec![sym("lbl"), ".L0"],
                vec![sym("fadd-d"), 0, 0, 1],
                vec![sym("cbz"), 0, ".Lb"],
                vec![sym("ret")]
            ], "aarch64"),
            None
        ],
        vec![
            "a64-alu-then-bail",
            xa_be_leaf_st_prefix_ok(vec![
                vec![sym("lbl"), ".L0"],
                vec![sym("adds-r"), 0, 0, 1],
                vec![sym("bcond"), "vs", ".Lb"],
                vec![sym("ldr-x"), 0, 1, 0],
                vec![sym("ret")]
            ], "aarch64"),
            true
        ]
    ]
}

/// Synthetic MIR divisions carry the identity tag the selector attaches in a clone context: `(xa-div name aloc bloc)`
/// with the AIR division's SSA name and its dividend / divisor locations. The default fixture names AIR division "q",
/// its dividend in rax (x86-64) / x0 (AArch64) and its divisor in rsi / x1, under one W2 record; rsi, rdi / x0, x1 are
/// the tagged entry registers (zin).
pub fn xa_be_leaf_st_sdiv_body(extra: Val) -> Val {
    xa_append_fast(
        vec![
            vec![0, ".L0"],
            vec![28, 6, 6],
            vec![5, "e", ".Lb"],
            vec![1, 11, 6],
            vec![1, 0, 7],
            vec![10, 11, -1],
            vec![5, "ne", ".Lok"],
            vec![4, 2, -9223372036854775808],
            vec![22, 0, 2],
            vec![5, "ne", ".Lok"],
            vec![4, 0, -9223372036854775808],
            vec![7, ".Ldn"]
        ],
        xa_append_fast(
            extra,
            vec![
                vec![0, ".Lok"],
                vec![52],
                vec![66, 11, vec![sym("xa-div"), "q", cons(sym("gpr"), 7), cons(sym("gpr"), 6)]],
                vec![0, ".Ldn"],
                vec![21]
            ]
        )
    )
}

pub fn xa_be_leaf_st_x64_div(body: Val) -> Val {
    xa_be_x64_leaf_div_ok_p(body, vec![vec!["q", sym("w2")]], vec![6, 7])
}

pub fn xa_be_leaf_st_a64_div(body: Val) -> Val {
    xa_be_a64_leaf_div_ok_p(body, vec![vec!["q", sym("w2")]], vec![0, 1])
}

pub fn xa_be_leaf_st_x64_w1(body: Val, u: Val) -> Val {
    xa_be_x64_leaf_div_ok_p(body, vec![cons("q", cons(sym("w1"), u))], vec![6, 7])
}

pub fn xa_be_leaf_st_a64_w1(body: Val, u: Val) -> Val {
    xa_be_a64_leaf_div_ok_p(body, vec![cons("q", cons(sym("w1"), u))], vec![0, 1])
}

/// Neon R1 HIGH-1 / Sol R1 B1 live probes: a `sar 3` / `asr #3` link is stepped only under the division's own `Z` witness,
/// a W1 chain is evaluated to its exact 64-bit word, and an exact W1 identity pins the materialized word.
pub fn xa_be_leaf_st_div_r2_cases() -> Val {
    let nx = vec![
        vec![0, ".Lleaf_t"],
        vec![28, 1, 1],
        vec![5, "e", ".Lleaf_bail_t"],
        vec![36, 1, 3],
        vec![163, 2, 2],
        vec![65, 1, vec![sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("gpr"), 1)]],
        vec![21]
    ];
    let na = vec![
        vec![sym("lbl"), ".Lleaf_a64_t"],
        vec![sym("cbz"), 1, ".Lleaf_bail_t"],
        vec![sym("sbfm"), 1, 1, 3, 63],
        vec![sym("udiv"), 0, 0, 1, vec![sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("gpr"), 1)]],
        vec![sym("ret")]
    ];
    vec![
        vec![
            "r2-x64-sar3-without-z-witness-rejected",
            xa_be_x64_leaf_div_ok_p(nx, vec![vec!["q", sym("w2")]], vec![1]),
            None
        ],
        vec![
            "r2-x64-sar3-with-z-witness-accepted",
            xa_be_x64_leaf_div_ok_p(nx, vec![cons("q", cons(sym("w2"), true))], vec![1]),
            true
        ],
        vec![
            "r2-x64-copy-sar3-without-z-rejected",
            xa_be_x64_leaf_div_ok_p(
                vec![
                    vec![0, ".L0"],
                    vec![28, 1, 1],
                    vec![5, "e", ".Lb"],
                    vec![1, 3, 1],
                    vec![36, 3, 3],
                    vec![163, 2, 2],
                    vec![65, 3, vec![sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("gpr"), 3)]],
                    vec![21]
                ],
                vec![vec!["q", sym("w2")]],
                vec![1]
            ),
            None
        ],
        vec!["r2-x64-sar3-no-witnesses-rejected", xa_be_x64_leaf_div_ok_p(nx, None, vec![1]), None],
        vec![
            "r2-x64-w1-identity-mismatch-rejected",
            xa_be_leaf_st_x64_w1(vec![
                vec![0, ".L0"],
                vec![4, 11, 7],
                vec![163, 2, 2],
                vec![65, 11, vec![sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("imm"), 7)]],
                vec![21]
            ], 9),
            None
        ],
        vec![
            "r2-x64-w1-identity-exact-accepted",
            xa_be_leaf_st_x64_w1(vec![
                vec![0, ".L0"],
                vec![4, 11, 7],
                vec![163, 2, 2],
                vec![65, 11, vec![sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("imm"), 7)]],
                vec![21]
            ], 7),
            true
        ],
        vec![
            "r2-a64-asr3-without-z-witness-rejected",
            xa_be_a64_leaf_div_ok_p(na, vec![vec!["q", sym("w2")]], vec![1]),
            None
        ],
        vec![
            "r2-a64-asr3-with-z-witness-accepted",
            xa_be_a64_leaf_div_ok_p(na, vec![cons("q", cons(sym("w2"), true))], vec![1]),
            true
        ],
        vec![
            "r2-a64-copy-asr3-without-z-rejected",
            xa_be_a64_leaf_div_ok_p(
                vec![
                    vec![sym("lbl"), ".L0"],
                    vec![sym("cbz"), 1, ".Lb"],
                    vec![sym("sbfm"), 2, 1, 3, 63],
                    vec![sym("udiv"), 0, 0, 2, vec![sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("gpr"), 2)]],
                    vec![sym("ret")]
                ],
                vec![vec!["q", sym("w2")]],
                vec![1]
            ),
            None
        ],
        vec![
            "r2-a64-movz1-movk0-zero-word-rejected",
            xa_be_leaf_st_a64_w1(vec![
                vec![sym("lbl"), ".L0"],
                vec![sym("movz"), 2, 1, 0],
                vec![sym("movk"), 2, 0, 0],
                vec![sym("udiv"), 0, 0, 2, vec![sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("imm"), 1)]],
                vec![sym("ret")]
            ], 1),
            None
        ],
        vec![
            "r2-a64-movz1-movk0-zero-word-rejected-w2",
            xa_be_leaf_st_a64_div(vec![
                vec![sym("lbl"), ".L0"],
                vec![sym("movz"), 2, 1, 0],
                vec![sym("movk"), 2, 0, 0],
                vec![sym("udiv"), 0, 0, 2, vec![sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("imm"), 0)]],
                vec![sym("ret")]
            ]),
            None
        ],
        vec![
            "r2-a64-movn-movk-chain-zero-rejected",
            xa_be_leaf_st_a64_w1(vec![
                vec![sym("lbl"), ".L0"],
                vec![sym("movn"), 2, 0, 0],
                vec![sym("movk"), 2, 0, 0],
                vec![sym("movk"), 2, 0, 1],
                vec![sym("movk"), 2, 0, 2],
                vec![sym("movk"), 2, 0, 3],
                vec![sym("udiv"), 0, 0, 2, vec![sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("imm"), 0)]],
                vec![sym("ret")]
            ], 1),
            None
        ],
        vec![
            "r2-a64-movz-movk-chain-exact-word",
            xa_be_leaf_st_a64_w1(vec![
                vec![sym("lbl"), ".L0"],
                vec![sym("movz"), 2, 26505, 0],
                vec![sym("movk"), 2, 9029, 1],
                vec![sym("movk"), 2, 1, 2],
                vec![
                    sym("udiv"),
                    0,
                    0,
                    2,
                    vec![sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("imm"), 4886718345)]
                ],
                vec![sym("ret")]
            ], 4886718345),
            true
        ],
        vec![
            "r2-a64-movk-chain-identity-mismatch",
            xa_be_leaf_st_a64_w1(vec![
                vec![sym("lbl"), ".L0"],
                vec![sym("movz"), 2, 26505, 0],
                vec![sym("movk"), 2, 9029, 1],
                vec![
                    sym("udiv"),
                    0,
                    0,
                    2,
                    vec![sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("imm"), 591751049)]
                ],
                vec![sym("ret")]
            ], 4886718345),
            None
        ],
        vec![
            "r2-a64-movn-word",
            xa_be_a64_leaf_imm_word(xa_air_list_to_vec(vec![vec![sym("movn"), 2, 4660, 0]]), 0, 2, None),
            18446744073709546955i128
        ],
        vec!["r2-a64-bitmask-decode", xa_be_a64_leaf_bm_word(0, 0, 39), 71777214294589695],
        vec![
            "r2-a64-orr-bitmask-exact",
            xa_be_leaf_st_a64_w1(vec![
                vec![sym("lbl"), ".L0"],
                vec![sym("orr-bm0"), 2, 31, 0, 39],
                vec![
                    sym("udiv"),
                    0,
                    0,
                    2,
                    vec![sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("imm"), 71777214294589695)]
                ],
                vec![sym("ret")]
            ], 71777214294589695),
            true
        ]
    ]
}

/// Sol R2-H1: every MIR division is matched by its identity tag to its OWN AIR witness record (never a body-wide
/// authorization), `'none` and untagged / unknown / repeated identities fail, W1 is never satisfied by a zero test, the
/// `sar 3` / `asr #3` link needs a MIR low3-zero proof of its input from the tagged entry registers, and the dividend and
/// divisor registers are bound to the AIR operand locations of the tag. Each probe runs on both ISAs.
pub fn xa_be_leaf_st_div_r3_cases() -> Val {
    let x2 = vec![
        vec![0, ".L0"],
        vec![4, 11, 11],
        vec![163, 2, 2],
        vec![65, 11, vec![sym("xa-div"), "q1", cons(sym("gpr"), 0), cons(sym("imm"), 11)]],
        vec![4, 11, 13],
        vec![163, 2, 2],
        vec![65, 11, vec![sym("xa-div"), "q2", cons(sym("gpr"), 0), cons(sym("imm"), 13)]],
        vec![21]
    ];
    let a2 = vec![
        vec![sym("lbl"), ".L0"],
        vec![sym("movz"), 2, 11, 0],
        vec![sym("udiv"), 0, 0, 2, vec![sym("xa-div"), "q1", cons(sym("gpr"), 0), cons(sym("imm"), 11)]],
        vec![sym("movz"), 3, 13, 0],
        vec![sym("udiv"), 0, 0, 3, vec![sym("xa-div"), "q2", cons(sym("gpr"), 0), cons(sym("imm"), 13)]],
        vec![sym("ret")]
    ];
    let xz = vec![
        vec![0, ".L0"],
        vec![28, 6, 6],
        vec![5, "e", ".Lb"],
        vec![1, 1, 6],
        vec![36, 1, 3],
        vec![1, 11, 1],
        vec![163, 2, 2],
        vec![65, 11, vec![sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("gpr"), 1)]],
        vec![21]
    ];
    let az = vec![
        vec![sym("lbl"), ".L0"],
        vec![sym("cbz"), 1, ".Lb"],
        vec![sym("sbfm"), 2, 1, 3, 63],
        vec![sym("udiv"), 0, 0, 2, vec![sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("gpr"), 2)]],
        vec![sym("ret")]
    ];
    vec![
        vec![
            "r3-x64-multi-w1-mismatch-rejected",
            xa_be_x64_leaf_div_ok_p(
                x2,
                vec![cons("q1", cons(sym("w1"), 3)), cons("q2", cons(sym("w1"), 5))],
                None
            ),
            None
        ],
        vec![
            "r3-x64-multi-w1-exact-accepted",
            xa_be_x64_leaf_div_ok_p(
                x2,
                vec![cons("q1", cons(sym("w1"), 11)), cons("q2", cons(sym("w1"), 13))],
                None
            ),
            true
        ],
        vec![
            "r3-x64-multi-w1-swapped-identity-rejected",
            xa_be_x64_leaf_div_ok_p(
                x2,
                vec![cons("q1", cons(sym("w1"), 13)), cons("q2", cons(sym("w1"), 11))],
                None
            ),
            None
        ],
        vec![
            "r3-a64-multi-w1-mismatch-rejected",
            xa_be_a64_leaf_div_ok_p(
                a2,
                vec![cons("q1", cons(sym("w1"), 3)), cons("q2", cons(sym("w1"), 5))],
                None
            ),
            None
        ],
        vec![
            "r3-a64-multi-w1-exact-accepted",
            xa_be_a64_leaf_div_ok_p(
                a2,
                vec![cons("q1", cons(sym("w1"), 11)), cons("q2", cons(sym("w1"), 13))],
                None
            ),
            true
        ],
        vec![
            "r3-a64-multi-w1-swapped-identity-rejected",
            xa_be_a64_leaf_div_ok_p(
                a2,
                vec![cons("q1", cons(sym("w1"), 13)), cons("q2", cons(sym("w1"), 11))],
                None
            ),
            None
        ],
        vec![
            "r3-x64-none-witness-rejected",
            xa_be_x64_leaf_div_ok_p(
                vec![
                    vec![0, ".L0"],
                    vec![4, 11, 7],
                    vec![163, 2, 2],
                    vec![65, 11, vec![sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("imm"), 7)]],
                    vec![21]
                ],
                vec![vec!["q", sym("none")]],
                None
            ),
            None
        ],
        vec![
            "r3-x64-none-witness-zero-test-rejected",
            xa_be_x64_leaf_div_ok_p(
                vec![
                    vec![0, ".L0"],
                    vec![28, 6, 6],
                    vec![5, "e", ".Lb"],
                    vec![1, 11, 6],
                    vec![163, 2, 2],
                    vec![65, 11, vec![sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("gpr"), 6)]],
                    vec![21]
                ],
                vec![vec!["q", sym("none")]],
                vec![6]
            ),
            None
        ],
        vec![
            "r3-a64-none-witness-rejected",
            xa_be_a64_leaf_div_ok_p(
                vec![
                    vec![sym("lbl"), ".L0"],
                    vec![sym("movz"), 1, 7, 0],
                    vec![sym("udiv"), 0, 0, 1, vec![sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("imm"), 7)]],
                    vec![sym("ret")]
                ],
                vec![vec!["q", sym("none")]],
                None
            ),
            None
        ],
        vec![
            "r3-a64-none-witness-zero-test-rejected",
            xa_be_a64_leaf_div_ok_p(
                vec![
                    vec![sym("lbl"), ".L0"],
                    vec![sym("cbz"), 1, ".Lb"],
                    vec![sym("udiv"), 0, 0, 1, vec![sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("gpr"), 1)]],
                    vec![sym("ret")]
                ],
                vec![vec!["q", sym("none")]],
                vec![1]
            ),
            None
        ],
        vec![
            "r3-x64-w1-bypass-by-je-zero-test-rejected",
            xa_be_leaf_st_x64_w1(vec![
                vec![0, ".L0"],
                vec![28, 6, 6],
                vec![5, "e", ".Lb"],
                vec![1, 11, 6],
                vec![163, 2, 2],
                vec![65, 11, vec![sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("gpr"), 6)]],
                vec![21]
            ], 7),
            None
        ],
        vec![
            "r3-x64-w1-bypass-by-jne-zero-test-rejected",
            xa_be_leaf_st_x64_w1(vec![
                vec![0, ".L0"],
                vec![28, 6, 6],
                vec![5, "ne", ".L1"],
                vec![7, ".Lb"],
                vec![0, ".L1"],
                vec![1, 11, 6],
                vec![163, 2, 2],
                vec![65, 11, vec![sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("gpr"), 6)]],
                vec![21]
            ], 7),
            None
        ],
        vec![
            "r3-a64-w1-bypass-by-cbz-rejected",
            xa_be_leaf_st_a64_w1(vec![
                vec![sym("lbl"), ".L0"],
                vec![sym("cbz"), 1, ".Lb"],
                vec![sym("udiv"), 0, 0, 1, vec![sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("gpr"), 1)]],
                vec![sym("ret")]
            ], 7),
            None
        ],
        vec![
            "r3-a64-w1-bypass-by-cbnz-rejected",
            xa_be_leaf_st_a64_w1(vec![
                vec![sym("lbl"), ".L0"],
                vec![sym("cbnz"), 1, ".L1"],
                vec![sym("b"), ".Lb"],
                vec![sym("lbl"), ".L1"],
                vec![sym("udiv"), 0, 0, 1, vec![sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("gpr"), 1)]],
                vec![sym("ret")]
            ], 7),
            None
        ],
        vec![
            "r3-x64-w2z-tagged-source-accepted",
            xa_be_x64_leaf_div_ok_p(xz, vec![cons("q", cons(sym("w2"), true))], vec![6]),
            true
        ],
        vec![
            "r3-x64-w2z-unconstrained-source-rejected",
            xa_be_x64_leaf_div_ok_p(xz, vec![cons("q", cons(sym("w2"), true))], vec![7]),
            None
        ],
        vec![
            "r3-x64-w2z-test-on-other-register-rejected",
            xa_be_x64_leaf_div_ok_p(
                vec![
                    vec![0, ".L0"],
                    vec![28, 7, 7],
                    vec![5, "e", ".Lb"],
                    vec![1, 1, 6],
                    vec![36, 1, 3],
                    vec![1, 11, 1],
                    vec![163, 2, 2],
                    vec![65, 11, vec![sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("gpr"), 1)]],
                    vec![21]
                ],
                vec![cons("q", cons(sym("w2"), true))],
                vec![6, 7]
            ),
            None
        ],
        vec![
            "r3-x64-w2z-source-clobbered-rejected",
            xa_be_x64_leaf_div_ok_p(
                vec![
                    vec![0, ".L0"],
                    vec![11, 6, 1],
                    vec![28, 6, 6],
                    vec![5, "e", ".Lb"],
                    vec![1, 1, 6],
                    vec![36, 1, 3],
                    vec![1, 11, 1],
                    vec![163, 2, 2],
                    vec![65, 11, vec![sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("gpr"), 1)]],
                    vec![21]
                ],
                vec![cons("q", cons(sym("w2"), true))],
                vec![6]
            ),
            None
        ],
        vec![
            "r3-x64-w2z-other-division-witness-rejected",
            xa_be_x64_leaf_div_ok_p(xz, vec![vec!["q", sym("w2")], cons("p", cons(sym("w2"), true))], vec![6]),
            None
        ],
        vec![
            "r3-a64-w2z-tagged-source-accepted",
            xa_be_a64_leaf_div_ok_p(az, vec![cons("q", cons(sym("w2"), true))], vec![1]),
            true
        ],
        vec![
            "r3-a64-w2z-unconstrained-source-rejected",
            xa_be_a64_leaf_div_ok_p(az, vec![cons("q", cons(sym("w2"), true))], vec![0]),
            None
        ],
        vec![
            "r3-a64-w2z-test-on-other-register-rejected",
            xa_be_a64_leaf_div_ok_p(
                vec![
                    vec![sym("lbl"), ".L0"],
                    vec![sym("cbz"), 0, ".Lb"],
                    vec![sym("sbfm"), 2, 1, 3, 63],
                    vec![sym("udiv"), 3, 0, 2, vec![sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("gpr"), 2)]],
                    vec![sym("ret")]
                ],
                vec![cons("q", cons(sym("w2"), true))],
                vec![0, 1]
            ),
            None
        ],
        vec![
            "r3-a64-w2z-source-clobbered-rejected",
            xa_be_a64_leaf_div_ok_p(
                vec![
                    vec![sym("lbl"), ".L0"],
                    vec![sym("add-i"), 1, 1, 1],
                    vec![sym("cbz"), 1, ".Lb"],
                    vec![sym("sbfm"), 2, 1, 3, 63],
                    vec![sym("udiv"), 0, 0, 2, vec![sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("gpr"), 2)]],
                    vec![sym("ret")]
                ],
                vec![cons("q", cons(sym("w2"), true))],
                vec![1]
            ),
            None
        ],
        vec![
            "r3-a64-w2z-other-division-witness-rejected",
            xa_be_a64_leaf_div_ok_p(az, vec![vec!["q", sym("w2")], cons("p", cons(sym("w2"), true))], vec![1]),
            None
        ],
        vec![
            "r3-x64-untagged-division-rejected",
            xa_be_leaf_st_x64_w1(vec![vec![0, ".L0"], vec![4, 11, 7], vec![163, 2, 2], vec![65, 11], vec![21]], 7),
            None
        ],
        vec![
            "r3-x64-repeated-identity-rejected",
            xa_be_leaf_st_x64_w1(vec![
                vec![0, ".L0"],
                vec![4, 11, 7],
                vec![163, 2, 2],
                vec![65, 11, vec![sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("imm"), 7)]],
                vec![4, 11, 7],
                vec![163, 2, 2],
                vec![65, 11, vec![sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("imm"), 7)]],
                vec![21]
            ], 7),
            None
        ],
        vec![
            "r3-a64-untagged-division-rejected",
            xa_be_leaf_st_a64_w1(vec![
                vec![sym("lbl"), ".L0"],
                vec![sym("movz"), 1, 7, 0],
                vec![sym("udiv"), 0, 0, 1],
                vec![sym("ret")]
            ], 7),
            None
        ],
        vec![
            "r3-a64-repeated-identity-rejected",
            xa_be_leaf_st_a64_w1(vec![
                vec![sym("lbl"), ".L0"],
                vec![sym("movz"), 1, 7, 0],
                vec![sym("udiv"), 0, 0, 1, vec![sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("imm"), 7)]],
                vec![sym("udiv"), 0, 0, 1, vec![sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("imm"), 7)]],
                vec![sym("ret")]
            ], 7),
            None
        ],
        vec![
            "r3-x64-two-divs-own-witnesses-accepted",
            xa_be_x64_leaf_div_ok_p(
                vec![
                    vec![0, ".L0"],
                    vec![28, 6, 6],
                    vec![5, "e", ".Lb"],
                    vec![1, 1, 6],
                    vec![36, 1, 3],
                    vec![1, 11, 1],
                    vec![163, 2, 2],
                    vec![65, 11, vec![sym("xa-div"), "a", cons(sym("gpr"), 0), cons(sym("gpr"), 1)]],
                    vec![4, 11, 7],
                    vec![163, 2, 2],
                    vec![65, 11, vec![sym("xa-div"), "b", cons(sym("gpr"), 0), cons(sym("imm"), 7)]],
                    vec![21]
                ],
                vec![cons("a", cons(sym("w2"), true)), cons("b", cons(sym("w1"), 7))],
                vec![6]
            ),
            true
        ],
        vec![
            "r3-x64-two-divs-crossed-witnesses-rejected",
            xa_be_x64_leaf_div_ok_p(
                vec![
                    vec![0, ".L0"],
                    vec![28, 6, 6],
                    vec![5, "e", ".Lb"],
                    vec![1, 1, 6],
                    vec![36, 1, 3],
                    vec![1, 11, 1],
                    vec![163, 2, 2],
                    vec![65, 11, vec![sym("xa-div"), "a", cons(sym("gpr"), 0), cons(sym("gpr"), 1)]],
                    vec![4, 11, 7],
                    vec![163, 2, 2],
                    vec![65, 11, vec![sym("xa-div"), "b", cons(sym("gpr"), 0), cons(sym("imm"), 7)]],
                    vec![21]
                ],
                vec![cons("a", cons(sym("w1"), 7)), cons("b", cons(sym("w2"), true))],
                vec![6]
            ),
            None
        ],
        vec![
            "r3-x64-unsigned-dividend-bound",
            xa_be_leaf_st_x64_div(vec![
                vec![0, ".L0"],
                vec![28, 6, 6],
                vec![5, "e", ".Lb"],
                vec![1, 11, 6],
                vec![1, 0, 7],
                vec![163, 2, 2],
                vec![65, 11, vec![sym("xa-div"), "q", cons(sym("gpr"), 7), cons(sym("gpr"), 6)]],
                vec![21]
            ]),
            true
        ],
        vec![
            "r3-x64-unsigned-rax-not-the-air-dividend-rejected",
            xa_be_leaf_st_x64_div(vec![
                vec![0, ".L0"],
                vec![28, 6, 6],
                vec![5, "e", ".Lb"],
                vec![1, 11, 6],
                vec![1, 0, 1],
                vec![163, 2, 2],
                vec![65, 11, vec![sym("xa-div"), "q", cons(sym("gpr"), 7), cons(sym("gpr"), 6)]],
                vec![21]
            ]),
            None
        ],
        vec![
            "r3-x64-dividend-location-rewritten-rejected",
            xa_be_leaf_st_x64_div(vec![
                vec![0, ".L0"],
                vec![28, 6, 6],
                vec![5, "e", ".Lb"],
                vec![1, 11, 6],
                vec![1, 0, 7],
                vec![4, 7, 5],
                vec![163, 2, 2],
                vec![65, 11, vec![sym("xa-div"), "q", cons(sym("gpr"), 7), cons(sym("gpr"), 6)]],
                vec![21]
            ]),
            None
        ],
        vec![
            "r3-x64-dividend-in-rdx-read-before-clobber",
            xa_be_leaf_st_x64_div(vec![
                vec![0, ".L0"],
                vec![28, 6, 6],
                vec![5, "e", ".Lb"],
                vec![1, 11, 6],
                vec![1, 0, 2],
                vec![163, 2, 2],
                vec![65, 11, vec![sym("xa-div"), "q", cons(sym("gpr"), 2), cons(sym("gpr"), 6)]],
                vec![21]
            ]),
            true
        ],
        vec![
            "r3-x64-divisor-not-the-air-divisor-rejected",
            xa_be_leaf_st_x64_div(vec![
                vec![0, ".L0"],
                vec![28, 6, 6],
                vec![5, "e", ".Lb"],
                vec![1, 11, 6],
                vec![163, 2, 2],
                vec![65, 11, vec![sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("gpr"), 8)]],
                vec![21]
            ]),
            None
        ],
        vec![
            "r3-x64-signed-guard-bound-to-air-operands",
            xa_be_leaf_st_x64_div(xa_be_leaf_st_sdiv_body(None)),
            true
        ],
        vec![
            "r3-x64-signed-guard-other-air-dividend-rejected",
            xa_be_x64_leaf_div_ok_p(
                xa_be_leaf_st_subst_tag(xa_be_leaf_st_sdiv_body(None), vec![sym("xa-div"), "q", cons(sym("gpr"), 1), cons(sym("gpr"), 6)]),
                vec![vec!["q", sym("w2")]],
                vec![6, 7]
            ),
            None
        ],
        vec![
            "r3-x64-const-dividend-bound",
            xa_be_leaf_st_x64_w1(vec![
                vec![0, ".L0"],
                vec![4, 11, 7],
                vec![4, 0, 5],
                vec![52],
                vec![66, 11, vec![sym("xa-div"), "q", cons(sym("imm"), 5), cons(sym("imm"), 7)]],
                vec![21]
            ], 7),
            true
        ],
        vec![
            "r3-x64-const-dividend-mismatch-rejected",
            xa_be_leaf_st_x64_w1(vec![
                vec![0, ".L0"],
                vec![4, 11, 7],
                vec![4, 0, 5],
                vec![52],
                vec![66, 11, vec![sym("xa-div"), "q", cons(sym("imm"), 6), cons(sym("imm"), 7)]],
                vec![21]
            ], 7),
            None
        ],
        vec![
            "r3-a64-dividend-not-the-air-dividend-rejected",
            xa_be_leaf_st_a64_div(vec![
                vec![sym("lbl"), ".L0"],
                vec![sym("cbz"), 1, ".Lb"],
                vec![sym("udiv"), 0, 2, 1, vec![sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("gpr"), 1)]],
                vec![sym("ret")]
            ]),
            None
        ],
        vec![
            "r3-a64-dividend-copy-bound",
            xa_be_leaf_st_a64_div(vec![
                vec![sym("lbl"), ".L0"],
                vec![sym("cbz"), 1, ".Lb"],
                vec![sym("mov-rr"), 2, 0],
                vec![sym("udiv"), 3, 2, 1, vec![sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("gpr"), 1)]],
                vec![sym("ret")]
            ]),
            true
        ],
        vec![
            "r3-a64-dividend-location-rewritten-rejected",
            xa_be_leaf_st_a64_div(vec![
                vec![sym("lbl"), ".L0"],
                vec![sym("cbz"), 1, ".Lb"],
                vec![sym("mov-rr"), 2, 0],
                vec![sym("movz"), 0, 5, 0],
                vec![sym("udiv"), 3, 2, 1, vec![sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("gpr"), 1)]],
                vec![sym("ret")]
            ]),
            None
        ],
        vec![
            "r3-a64-divisor-not-the-air-divisor-rejected",
            xa_be_leaf_st_a64_div(vec![
                vec![sym("lbl"), ".L0"],
                vec![sym("cbz"), 1, ".Lb"],
                vec![sym("udiv"), 0, 0, 1, vec![sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("gpr"), 4)]],
                vec![sym("ret")]
            ]),
            None
        ],
        vec![
            "r3-x64-divisor-location-copied-from-chain-bound",
            xa_be_leaf_st_x64_div(vec![
                vec![0, ".L0"],
                vec![28, 6, 6],
                vec![5, "e", ".Lb"],
                vec![1, 1, 6],
                vec![1, 11, 6],
                vec![163, 2, 2],
                vec![65, 11, vec![sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("gpr"), 1)]],
                vec![21]
            ]),
            true
        ],
        vec![
            "r3-a64-divisor-location-copied-from-chain-bound",
            xa_be_leaf_st_a64_div(vec![
                vec![sym("lbl"), ".L0"],
                vec![sym("cbz"), 1, ".Lb"],
                vec![sym("mov-rr"), 2, 1],
                vec![sym("udiv"), 0, 0, 1, vec![sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("gpr"), 2)]],
                vec![sym("ret")]
            ]),
            true
        ],
        vec![
            "r3-a64-divisor-location-copied-then-rewritten-rejected",
            xa_be_leaf_st_a64_div(vec![
                vec![sym("lbl"), ".L0"],
                vec![sym("cbz"), 1, ".Lb"],
                vec![sym("mov-rr"), 2, 1],
                vec![sym("movz"), 2, 5, 0],
                vec![sym("udiv"), 0, 0, 1, vec![sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("gpr"), 2)]],
                vec![sym("ret")]
            ]),
            None
        ],
        vec![
            "r3-a64-copy-prop-keeps-identity",
            xa_be_leaf_keep_div_tag(
                vec![sym("sdiv"), 0, 2, 1, vec![sym("xa-div"), "q", cons(sym("gpr"), 2), cons(sym("gpr"), 1)]],
                vec![sym("sdiv"), 0, 3, 1]
            ),
            vec![sym("sdiv"), 0, 3, 1, vec![sym("xa-div"), "q", cons(sym("gpr"), 2), cons(sym("gpr"), 1)]]
        ],
        vec![
            "r3-strip-div-tags",
            xa_be_leaf_strip_div_tags(
                vec![
                    vec![65, 11, vec![sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("imm"), 7)]],
                    vec![sym("udiv"), 0, 0, 1, vec![sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("gpr"), 1)]],
                    vec![1, 0, 7]
                ],
                None
            ),
            vec![vec![65, 11], vec![sym("udiv"), 0, 0, 1], vec![1, 0, 7]]
        ],
        vec![
            "r4-x64-sol-r3-h1-unrelated-rdx-min-before-xor-rejected-by-driver",
            xa_be_leaf_st_x64_drv(xa_be_leaf_st_r4_udiv(vec![vec![4, 2, -9223372036854775808]]), vec![vec!["q", sym("w2")]]),
            0
        ],
        vec![
            "r4-x64-sol-r3-h1-unrelated-rdx-123-before-xor-rejected-by-driver",
            xa_be_leaf_st_x64_drv(xa_be_leaf_st_r4_udiv(vec![vec![4, 2, 123]]), vec![vec!["q", sym("w2")]]),
            0
        ],
        vec![
            "r4-x64-unsigned-dividend-in-rdx-read-before-xor-accepted-by-driver",
            xa_be_leaf_st_x64_drv(xa_be_leaf_st_r4_udiv(None), vec![vec!["q", sym("w2")]]),
            2
        ],
        vec![
            "r4-x64-unsigned-dividend-read-after-own-xor-rejected",
            xa_be_leaf_st_x64_drv(vec![
                vec![0, "f"],
                vec![28, 6, 6],
                vec![5, "e", ".Lleaf_bail_t"],
                vec![1, 11, 6],
                vec![163, 2, 2],
                vec![1, 0, 2],
                vec![65, 11, vec![sym("xa-div"), "q", cons(sym("gpr"), 2), cons(sym("gpr"), 6)]],
                vec![21]
            ], vec![vec!["q", sym("w2")]]),
            0
        ],
        vec![
            "r4-x64-unsigned-divisor-in-rdx-read-after-own-xor-rejected",
            xa_be_leaf_st_x64_drv(vec![
                vec![0, "f"],
                vec![28, 2, 2],
                vec![5, "e", ".Lleaf_bail_t"],
                vec![1, 0, 7],
                vec![163, 2, 2],
                vec![1, 11, 2],
                vec![65, 11, vec![sym("xa-div"), "q", cons(sym("gpr"), 7), cons(sym("gpr"), 2)]],
                vec![21]
            ], vec![vec!["q", sym("w2")]]),
            0
        ],
        vec![
            "r4-x64-unsigned-branch-inside-xor-shadow-rejected",
            xa_be_leaf_st_x64_w1(vec![
                vec![0, ".L0"],
                vec![4, 11, 7],
                vec![163, 2, 2],
                vec![28, 11, 11],
                vec![5, "e", ".Lb"],
                vec![65, 11, vec![sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("imm"), 7)]],
                vec![21]
            ], 7),
            None
        ],
        vec![
            "r4-x64-signed-guard-dividend-in-rdx-accepted-by-driver",
            xa_be_leaf_st_x64_drv(xa_be_leaf_st_r4_sdiv(None, None), vec![vec!["q", sym("w2")]]),
            2
        ],
        vec![
            "r4-x64-signed-guard-dividend-in-rdx-accepted",
            xa_be_leaf_st_x64_div(xa_be_leaf_st_r4_sdiv(None, None)),
            true
        ],
        vec![
            "r4-x64-signed-dividend-read-after-guard-min-rejected",
            xa_be_leaf_st_x64_drv(xa_be_leaf_st_r4_sdiv(None, vec![vec![1, 0, 2]]), vec![vec!["q", sym("w2")]]),
            0
        ],
        vec![
            "r4-x64-signed-unrelated-rdx-min-before-guard-rejected",
            xa_be_leaf_st_x64_drv(xa_be_leaf_st_r4_sdiv(vec![vec![4, 2, -9223372036854775808]], None), vec![vec!["q", sym("w2")]]),
            0
        ],
        vec![
            "r5-x64-neon-r4-h1-probe-a-guard-min-first-rejected-by-driver",
            xa_be_leaf_st_x64_drv(xa_be_leaf_st_r5_a(None), vec![vec!["q", sym("w2")]]),
            0
        ],
        vec![
            "r5-x64-neon-r4-h1-probe-b-jne-fallthrough-loops-back-rejected-by-driver",
            xa_be_leaf_st_x64_drv(vec![
                vec![0, "f"],
                vec![28, 2, 2],
                vec![5, "e", ".Lleaf_bail_t"],
                vec![0, ".Ltop"],
                vec![1, 0, 7],
                vec![1, 11, 2],
                vec![10, 11, -1],
                vec![5, "ne", ".Lok"],
                vec![4, 2, -9223372036854775808],
                vec![22, 0, 2],
                vec![5, "ne", ".Lok"],
                vec![28, 2, 2],
                vec![5, "e", ".Lleaf_bail_t"],
                vec![7, ".Ltop"],
                vec![0, ".Lok"],
                vec![52],
                vec![66, 11, vec![sym("xa-div"), "q", cons(sym("gpr"), 7), cons(sym("gpr"), 2)]],
                vec![21]
            ], vec![vec!["q", sym("w2")]]),
            0
        ],
        vec![
            "r5-x64-rdx-min-kept-by-add-after-guard-rejected-by-driver",
            xa_be_leaf_st_x64_drv(xa_be_leaf_st_r5_a(vec![vec![11, 2, 0]]), vec![vec!["q", sym("w2")]]),
            0
        ],
        vec![
            "r5-x64-rdx-min-kept-by-cmov-after-guard-rejected-by-driver",
            xa_be_leaf_st_x64_drv(xa_be_leaf_st_r5_a(vec![vec![76, "ne", 2, 1]]), vec![vec!["q", sym("w2")]]),
            0
        ],
        vec![
            "r5-x64-signed-guard-divisor-in-rdx-accepted-by-driver",
            xa_be_leaf_st_x64_drv(vec![
                vec![0, "f"],
                vec![28, 2, 2],
                vec![5, "e", ".Lleaf_bail_t"],
                vec![1, 11, 2],
                vec![1, 0, 7],
                vec![10, 11, -1],
                vec![5, "ne", ".Lok"],
                vec![4, 2, -9223372036854775808],
                vec![22, 0, 2],
                vec![5, "ne", ".Lok"],
                vec![4, 0, -9223372036854775808],
                vec![7, ".Ldn"],
                vec![0, ".Lok"],
                vec![52],
                vec![66, 11, vec![sym("xa-div"), "q", cons(sym("gpr"), 7), cons(sym("gpr"), 2)]],
                vec![0, ".Ldn"],
                vec![21]
            ], vec![vec!["q", sym("w2")]]),
            2
        ],
        vec![
            "r5-x64-loop-rdx-redefined-before-read-accepted-by-driver",
            xa_be_leaf_st_x64_drv(xa_be_leaf_st_r5_loop(vec![1, 2, 6]), vec![vec!["q", sym("w2")]]),
            2
        ],
        vec![
            "r5-x64-loop-rdx-kept-by-add-rejected-by-driver",
            xa_be_leaf_st_x64_drv(xa_be_leaf_st_r5_loop(vec![11, 2, 0]), vec![vec!["q", sym("w2")]]),
            0
        ],
        vec![
            "r5-x64-min-shadow-follows-jne-fallthrough-stops-at-cqo",
            {
                let v = xa_air_list_to_vec(xa_be_leaf_st_r5_a(None));
                let m = xa_be_x64_leaf_min_reach(v, xa_be_leaf_mir_labels(v, 0, 0, HashMap::new()), 5, 17);
                vec![
                    m.contains_key(5),
                    m.contains_key(7),
                    m.contains_key(8),
                    m.contains_key(10),
                    m.contains_key(15),
                    m.contains_key(16),
                    m.contains_key(17)
                ]
            },
            vec![true, true, true, true, true, None, None]
        ]
    ]
}

/// Neon R4-H1 fixtures (synthetic final MIR for the full checked driver): Neon's probe A, the AIR divisor in rdx, its
/// guard's INT64_MIN compare and `jne ok` first, `mid` on the `jne` fallthrough, then a zero test of rdx and its copy into
/// r11 ahead of the `cmp r11, -1; jne ok` half; and a loop whose overflow path jumps back to a top `redef` of rdx ahead
/// of the same copy.
pub fn xa_be_leaf_st_r5_a(mid: Val) -> Val {
    xa_append_fast(
        vec![
            vec![0, "f"],
            vec![1, 0, 7],
            vec![1, 11, 2],
            vec![28, 11, 11],
            vec![5, "e", ".Lleaf_bail_t"],
            vec![4, 2, -9223372036854775808],
            vec![22, 0, 2],
            vec![5, "ne", ".Lok"]
        ],
        xa_append_fast(
            mid,
            vec![
                vec![28, 2, 2],
                vec![5, "e", ".Lleaf_bail_t"],
                vec![1, 11, 2],
                vec![10, 11, -1],
                vec![5, "ne", ".Lok"],
                vec![4, 0, -9223372036854775808],
                vec![7, ".Ldn"],
                vec![0, ".Lok"],
                vec![52],
                vec![66, 11, vec![sym("xa-div"), "q", cons(sym("gpr"), 7), cons(sym("gpr"), 2)]],
                vec![0, ".Ldn"],
                vec![21]
            ]
        )
    )
}

pub fn xa_be_leaf_st_r5_loop(redef: Val) -> Val {
    vec![
        vec![0, "f"],
        vec![0, ".Ltop"],
        redef,
        vec![28, 2, 2],
        vec![5, "e", ".Lleaf_bail_t"],
        vec![1, 0, 7],
        vec![1, 11, 2],
        vec![10, 11, -1],
        vec![5, "ne", ".Lok"],
        vec![4, 2, -9223372036854775808],
        vec![22, 0, 2],
        vec![5, "ne", ".Lok"],
        vec![4, 0, -9223372036854775808],
        vec![7, ".Ltop"],
        vec![0, ".Lok"],
        vec![52],
        vec![66, 11, vec![sym("xa-div"), "q", cons(sym("gpr"), 7), cons(sym("gpr"), 2)]],
        vec![21]
    ]
}

/// Sol R3-H1 fixtures (synthetic final MIR for the full checked driver; entry label "f", c-sym "t"): the AIR dividend in
/// rdx and the divisor in rsi, zero-tested, copied into r11 and rax, then `pre` before the division's own `xor edx, edx`
/// and the unsigned `div r11`; resp. the selector's signed INT64_MIN / -1 guard with `pre` before it and `mid` right after
/// its `mov rdx, INT64_MIN`.
pub fn xa_be_leaf_st_r4_udiv(pre: Val) -> Val {
    xa_append_fast(
        vec![vec![0, "f"], vec![28, 6, 6], vec![5, "e", ".Lleaf_bail_t"], vec![1, 11, 6], vec![1, 0, 2]],
        xa_append_fast(
            pre,
            vec![
                vec![163, 2, 2],
                vec![65, 11, vec![sym("xa-div"), "q", cons(sym("gpr"), 2), cons(sym("gpr"), 6)]],
                vec![21]
            ]
        )
    )
}

pub fn xa_be_leaf_st_r4_sdiv(pre: Val, mid: Val) -> Val {
    xa_append_fast(
        vec![vec![0, "f"], vec![28, 6, 6], vec![5, "e", ".Lleaf_bail_t"], vec![1, 11, 6], vec![1, 0, 2]],
        xa_append_fast(
            pre,
            xa_append_fast(
                vec![vec![10, 11, -1], vec![5, "ne", ".Lok"], vec![4, 2, -9223372036854775808]],
                xa_append_fast(
                    mid,
                    vec![
                        vec![22, 0, 2],
                        vec![5, "ne", ".Lok"],
                        vec![4, 0, -9223372036854775808],
                        vec![7, ".Ldn"],
                        vec![0, ".Lok"],
                        vec![52],
                        vec![66, 11, vec![sym("xa-div"), "q", cons(sym("gpr"), 2), cons(sym("gpr"), 6)]],
                        vec![0, ".Ldn"],
                        vec![21]
                    ]
                )
            )
        )
    )
}

/// Tier of the full checked x86-64 clone driver on synthetic final MIR ir (register-only volatile SysV target, tagged
/// entry registers rsi and rdi) under the per-division witness table wits: 1 or 2 when accepted with every division tag
/// stripped, 0 when declined, -1 when a tag survives.
pub fn xa_be_leaf_st_x64_drv(ir: Val, wits: Val) -> Val {
    let r = xa_be_x64_leaf_u_clone_checked(ir, "f", "t", vec![6, 7], None, None, None, None, wits);
    if r.is_none() {
        0
    } else if al_truthy(&(xa_be_leaf_st_tagged_p(r[0]))) {
        -1
    } else {
        r[1]
    }
}

pub fn xa_be_leaf_st_tagged_p(xs: Val) -> Val {
    if xs.is_none() {
        None
    } else if (pairp(head(xs)) && al_truthy(&(xa_be_leaf_div_tag_p(xa_be_leaf_last(head(xs)))))) {
        true
    } else {
        xa_be_leaf_st_tagged_p(tail(xs))
    }
}

/// Body xs with every division identity tag (and every `tq` placeholder) replaced by tag.
pub fn xa_be_leaf_st_subst_tag(xs: Val, tag: Val) -> Val {
    xa_be_leaf_st_subst_tag_acc(xs, tag, None)
}

pub fn xa_be_leaf_st_subst_tag_acc(xs: Val, tag: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else if (pairp(head(xs)) &&
        al_truthy(&({
            let z = xa_be_leaf_last(head(xs));
            (if al_eq(z, sym("tq")) { true } else { xa_be_leaf_div_tag_p(z) })
        }))) {
        xa_be_leaf_st_subst_tag_acc(tail(xs), tag, cons(xa_append_fast(xa_be_leaf_butlast(head(xs)), vec![tag]), acc))
    } else {
        xa_be_leaf_st_subst_tag_acc(tail(xs), tag, cons(head(xs), acc))
    }
}

pub fn xa_be_leaf_st_div_cases() -> Val {
    let tq = vec![sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("gpr"), 6)];
    vec![
        vec![
            "x64-w2-unsigned-ok",
            xa_be_leaf_st_x64_div(vec![
                vec![0, ".L0"],
                vec![28, 6, 6],
                vec![5, "e", ".Lb"],
                vec![1, 11, 6],
                vec![163, 2, 2],
                vec![65, 11, vec![sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("gpr"), 6)]],
                vec![21]
            ]),
            true
        ],
        vec![
            "x64-w2-zf-producer-sar",
            xa_be_leaf_st_x64_div(vec![
                vec![0, ".L0"],
                vec![36, 6, 3],
                vec![5, "e", ".Lb"],
                vec![1, 11, 6],
                vec![163, 2, 2],
                vec![65, 11, vec![sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("gpr"), 6)]],
                vec![21]
            ]),
            true
        ],
        vec![
            "x64-w2-sar-link-ok",
            xa_be_x64_leaf_div_ok_p(
                vec![
                    vec![0, ".L0"],
                    vec![28, 6, 6],
                    vec![5, "e", ".Lb"],
                    vec![1, 1, 6],
                    vec![36, 1, 3],
                    vec![1, 11, 1],
                    vec![163, 2, 2],
                    vec![65, 11, vec![sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("gpr"), 1)]],
                    vec![21]
                ],
                vec![cons("q", cons(sym("w2"), true))],
                vec![6]
            ),
            true
        ],
        vec![
            "x64-divisor-rewritten",
            xa_be_leaf_st_x64_div(xa_be_leaf_st_subst_tag(vec![
                vec![0, ".L0"],
                vec![28, 6, 6],
                vec![5, "e", ".Lb"],
                vec![11, 6, 1],
                vec![1, 11, 6],
                vec![163, 2, 2],
                vec![65, 11, sym("tq")],
                vec![21]
            ], tq)),
            None
        ],
        vec![
            "x64-flag-clobber-add",
            xa_be_leaf_st_x64_div(xa_be_leaf_st_subst_tag(vec![
                vec![0, ".L0"],
                vec![28, 6, 6],
                vec![23, 8, 9],
                vec![5, "e", ".Lb"],
                vec![1, 11, 6],
                vec![163, 2, 2],
                vec![65, 11, sym("tq")],
                vec![21]
            ], tq)),
            None
        ],
        vec![
            "x64-flag-clobber-shl-cl",
            xa_be_leaf_st_x64_div(xa_be_leaf_st_subst_tag(vec![
                vec![0, ".L0"],
                vec![28, 6, 6],
                vec![57, 8],
                vec![5, "e", ".Lb"],
                vec![1, 11, 6],
                vec![163, 2, 2],
                vec![65, 11, sym("tq")],
                vec![21]
            ], tq)),
            None
        ],
        vec![
            "x64-flag-clobber-unknown",
            xa_be_leaf_st_x64_div(xa_be_leaf_st_subst_tag(vec![
                vec![0, ".L0"],
                vec![28, 6, 6],
                vec![999, 8],
                vec![5, "e", ".Lb"],
                vec![1, 11, 6],
                vec![163, 2, 2],
                vec![65, 11, sym("tq")],
                vec![21]
            ], tq)),
            None
        ],
        vec![
            "x64-label-between-test-and-je",
            xa_be_leaf_st_x64_div(xa_be_leaf_st_subst_tag(vec![
                vec![0, ".L0"],
                vec![28, 6, 6],
                vec![0, ".Lm"],
                vec![5, "e", ".Lb"],
                vec![1, 11, 6],
                vec![163, 2, 2],
                vec![65, 11, sym("tq")],
                vec![21],
                vec![0, ".Lz"],
                vec![10, 6, 1],
                vec![7, ".Lm"]
            ], tq)),
            None
        ],
        vec![
            "x64-zf-producer-imul",
            xa_be_leaf_st_x64_div(xa_be_leaf_st_subst_tag(vec![
                vec![0, ".L0"],
                vec![37, 6, 6],
                vec![5, "e", ".Lb"],
                vec![1, 11, 6],
                vec![163, 2, 2],
                vec![65, 11, sym("tq")],
                vec![21]
            ], tq)),
            None
        ],
        vec![
            "x64-zf-producer-shift-0",
            xa_be_leaf_st_x64_div(xa_be_leaf_st_subst_tag(vec![
                vec![0, ".L0"],
                vec![34, 6, 64],
                vec![5, "e", ".Lb"],
                vec![1, 11, 6],
                vec![163, 2, 2],
                vec![65, 11, sym("tq")],
                vec![21]
            ], tq)),
            None
        ],
        vec![
            "x64-test-other-reg",
            xa_be_leaf_st_x64_div(xa_be_leaf_st_subst_tag(vec![
                vec![0, ".L0"],
                vec![28, 7, 7],
                vec![5, "e", ".Lb"],
                vec![1, 11, 6],
                vec![163, 2, 2],
                vec![65, 11, sym("tq")],
                vec![21]
            ], tq)),
            None
        ],
        vec![
            "x64-jne-polarity",
            xa_be_leaf_st_x64_div(xa_be_leaf_st_subst_tag(vec![
                vec![0, ".L0"],
                vec![28, 6, 6],
                vec![5, "ne", ".Lb"],
                vec![1, 11, 6],
                vec![163, 2, 2],
                vec![65, 11, sym("tq")],
                vec![21]
            ], tq)),
            None
        ],
        vec![
            "x64-w1-nonzero",
            xa_be_leaf_st_x64_w1(vec![
                vec![0, ".L0"],
                vec![4, 11, 7],
                vec![163, 2, 2],
                vec![65, 11, vec![sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("imm"), 7)]],
                vec![21]
            ], 7),
            true
        ],
        vec![
            "x64-w1-zero",
            xa_be_leaf_st_x64_w1(vec![
                vec![0, ".L0"],
                vec![4, 11, 0],
                vec![163, 2, 2],
                vec![65, 11, vec![sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("imm"), 0)]],
                vec![21]
            ], 0),
            None
        ],
        vec![
            "x64-w1-2^64-normalizes-to-0",
            xa_be_leaf_st_x64_w1(vec![
                vec![0, ".L0"],
                vec![4, 11, 18446744073709551616i128],
                vec![163, 2, 2],
                vec![65, 11, vec![sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("imm"), 0)]],
                vec![21]
            ], 7),
            None
        ],
        vec![
            "x64-w2-constant-divisor-rejected",
            xa_be_leaf_st_x64_div(vec![
                vec![0, ".L0"],
                vec![4, 11, 7],
                vec![163, 2, 2],
                vec![65, 11, vec![sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("imm"), 7)]],
                vec![21]
            ]),
            None
        ],
        vec![
            "x64-unsigned-no-rdx-zero",
            xa_be_leaf_st_x64_w1(vec![
                vec![0, ".L0"],
                vec![4, 11, 7],
                vec![65, 11, vec![sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("imm"), 7)]],
                vec![21]
            ], 7),
            None
        ],
        vec![
            "x64-unsigned-rdx-rewritten",
            xa_be_leaf_st_x64_w1(vec![
                vec![0, ".L0"],
                vec![4, 11, 7],
                vec![163, 2, 2],
                vec![4, 2, 5],
                vec![65, 11, vec![sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("imm"), 7)]],
                vec![21]
            ], 7),
            None
        ],
        vec![
            "x64-div-r32-rejected",
            xa_be_leaf_st_x64_w1(vec![
                vec![0, ".L0"],
                vec![4, 11, 7],
                vec![163, 2, 2],
                vec![238, 11, vec![sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("imm"), 7)]],
                vec![21]
            ], 7),
            None
        ],
        vec!["x64-signed-guard-ok", xa_be_leaf_st_x64_div(xa_be_leaf_st_sdiv_body(None)), true],
        vec![
            "x64-signed-write-after-cqo",
            xa_be_leaf_st_x64_w1(vec![
                vec![0, ".L0"],
                vec![4, 11, 7],
                vec![4, 0, 5],
                vec![52],
                vec![4, 2, 0],
                vec![66, 11, vec![sym("xa-div"), "q", cons(sym("imm"), 5), cons(sym("imm"), 7)]],
                vec![21]
            ], 7),
            None
        ],
        vec![
            "x64-signed-const-dividend",
            xa_be_leaf_st_x64_w1(vec![
                vec![0, ".L0"],
                vec![4, 11, 7],
                vec![4, 0, 5],
                vec![52],
                vec![66, 11, vec![sym("xa-div"), "q", cons(sym("imm"), 5), cons(sym("imm"), 7)]],
                vec![21]
            ], 7),
            true
        ],
        vec![
            "x64-signed-const-int64-min",
            xa_be_leaf_st_x64_w1(vec![
                vec![0, ".L0"],
                vec![4, 11, 7],
                vec![4, 0, -9223372036854775808],
                vec![52],
                vec![
                    66,
                    11,
                    vec![sym("xa-div"), "q", cons(sym("imm"), 9223372036854775808i128), cons(sym("imm"), 7)]
                ],
                vec![21]
            ], 7),
            None
        ],
        vec![
            "x64-signed-extra-jump-into-ok",
            xa_be_leaf_st_x64_div(cons(
                vec![0, ".Lpre"],
                cons(
                    vec![28, 6, 6],
                    cons(vec![5, "e", ".Lb"], cons(vec![5, "s", ".Lok"], tail(xa_be_leaf_st_sdiv_body(None))))
                )
            )),
            None
        ],
        vec![
            "x64-signed-guard-other-divisor",
            xa_be_leaf_st_x64_div(vec![
                vec![0, ".L0"],
                vec![28, 6, 6],
                vec![5, "e", ".Lb"],
                vec![1, 11, 6],
                vec![1, 0, 7],
                vec![10, 1, -1],
                vec![5, "ne", ".Lok"],
                vec![4, 2, -9223372036854775808],
                vec![22, 0, 2],
                vec![5, "ne", ".Lok"],
                vec![4, 0, -9223372036854775808],
                vec![7, ".Ldn"],
                vec![0, ".Lok"],
                vec![52],
                vec![66, 11, vec![sym("xa-div"), "q", cons(sym("gpr"), 7), cons(sym("gpr"), 6)]],
                vec![0, ".Ldn"],
                vec![21]
            ]),
            None
        ],
        vec![
            "x64-signed-rmin-rewritten",
            xa_be_leaf_st_x64_div(vec![
                vec![0, ".L0"],
                vec![28, 6, 6],
                vec![5, "e", ".Lb"],
                vec![1, 11, 6],
                vec![1, 0, 7],
                vec![10, 11, -1],
                vec![5, "ne", ".Lok"],
                vec![4, 2, -9223372036854775808],
                vec![11, 2, 1],
                vec![22, 0, 2],
                vec![5, "ne", ".Lok"],
                vec![4, 0, -9223372036854775808],
                vec![7, ".Ldn"],
                vec![0, ".Lok"],
                vec![52],
                vec![66, 11, vec![sym("xa-div"), "q", cons(sym("gpr"), 7), cons(sym("gpr"), 6)]],
                vec![0, ".Ldn"],
                vec![21]
            ]),
            None
        ],
        vec![
            "a64-cbz-witness",
            xa_be_leaf_st_a64_div(vec![
                vec![sym("lbl"), ".L0"],
                vec![sym("cbz"), 1, ".Lb"],
                vec![sym("sdiv"), 0, 0, 1, vec![sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("gpr"), 1)]],
                vec![sym("ret")]
            ]),
            true
        ],
        vec![
            "a64-cmp-beq-witness",
            xa_be_leaf_st_a64_div(vec![
                vec![sym("lbl"), ".L0"],
                vec![sym("cmp-i"), 1, 0],
                vec![sym("bcond"), "eq", ".Lb"],
                vec![sym("udiv"), 0, 0, 1, vec![sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("gpr"), 1)]],
                vec![sym("ret")]
            ]),
            true
        ],
        vec![
            "a64-cbnz-taken-witness",
            xa_be_leaf_st_a64_div(vec![
                vec![sym("lbl"), ".L0"],
                vec![sym("cbnz"), 1, ".L1"],
                vec![sym("b"), ".Lb"],
                vec![sym("lbl"), ".L1"],
                vec![sym("sdiv"), 0, 0, 1, vec![sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("gpr"), 1)]],
                vec![sym("ret")]
            ]),
            true
        ],
        vec![
            "a64-cbnz-fallthrough",
            xa_be_leaf_st_a64_div(vec![
                vec![sym("lbl"), ".L0"],
                vec![sym("cbnz"), 1, ".Lb"],
                vec![sym("sdiv"), 0, 0, 1, vec![sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("gpr"), 1)]],
                vec![sym("ret")]
            ]),
            None
        ],
        vec![
            "a64-divisor-rewritten-after-cbz",
            xa_be_leaf_st_a64_div(vec![
                vec![sym("lbl"), ".L0"],
                vec![sym("cbz"), 1, ".Lb"],
                vec![sym("add-i"), 1, 1, 1],
                vec![sym("sdiv"), 0, 0, 1, vec![sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("gpr"), 1)]],
                vec![sym("ret")]
            ]),
            None
        ],
        vec![
            "a64-flag-clobber-adds",
            xa_be_leaf_st_a64_div(vec![
                vec![sym("lbl"), ".L0"],
                vec![sym("cmp-i"), 1, 0],
                vec![sym("adds-r"), 2, 2, 3],
                vec![sym("bcond"), "eq", ".Lb"],
                vec![sym("udiv"), 0, 0, 1, vec![sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("gpr"), 1)]],
                vec![sym("ret")]
            ]),
            None
        ],
        vec![
            "a64-flag-clobber-tst-bm",
            xa_be_leaf_st_a64_div(vec![
                vec![sym("lbl"), ".L0"],
                vec![sym("cmp-i"), 1, 0],
                vec![sym("tst-bm"), 2, 0, 7],
                vec![sym("bcond"), "eq", ".Lb"],
                vec![sym("udiv"), 0, 0, 1, vec![sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("gpr"), 1)]],
                vec![sym("ret")]
            ]),
            None
        ],
        vec![
            "a64-w1-movz",
            xa_be_leaf_st_a64_w1(vec![
                vec![sym("lbl"), ".L0"],
                vec![sym("movz"), 1, 7, 0],
                vec![sym("udiv"), 0, 0, 1, vec![sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("imm"), 7)]],
                vec![sym("ret")]
            ], 7),
            true
        ],
        vec![
            "a64-w1-movz-zero",
            xa_be_leaf_st_a64_w1(vec![
                vec![sym("lbl"), ".L0"],
                vec![sym("movz"), 1, 0, 0],
                vec![sym("udiv"), 0, 0, 1, vec![sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("imm"), 0)]],
                vec![sym("ret")]
            ], 7),
            None
        ],
        vec![
            "a64-w2-constant-divisor-rejected",
            xa_be_leaf_st_a64_div(vec![
                vec![sym("lbl"), ".L0"],
                vec![sym("movz"), 1, 7, 0],
                vec![sym("udiv"), 0, 0, 1, vec![sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("imm"), 7)]],
                vec![sym("ret")]
            ]),
            None
        ],
        vec![
            "a64-no-witness",
            xa_be_leaf_st_a64_div(vec![
                vec![sym("lbl"), ".L0"],
                vec![sym("udiv"), 0, 0, 1, vec![sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("gpr"), 1)]],
                vec![sym("ret")]
            ]),
            None
        ]
    ]
}

pub fn xa_be_leaf_st_misc_cases() -> Val {
    let ops = vec![vec![sym("push-nonvol"), 2, 3], vec![sym("push-nonvol"), 1, 5]];
    let d = xa_be_x64_leaf_mk_desc("sysv", vec![3, 12], None, None, 16);
    let good = xa_be_x64_leaf_fast_body("k", vec![vec![0, ".Lleaf_k"], vec![1, 0, 7], vec![21]], d, 1, None);
    let bad = xa_append_fast(
        xa_be_leaf_st_take(good, 6),
        vec![vec![1, 0, 7], vec![11, 4, 16], vec![19, 3], vec![19, 12], vec![19, 5], vec![21]]
    );
    let ta = xa_be_leaf_iv_top();
    let za = xa_be_leaf_iv_norm(0, 800, 0, 800, true);
    vec![
        vec![
            "seh-leaf-alloc-no-fpreg",
            xa_obj_x64_leaf_unw_close("xa_lf_fast_k", vec![12, 4, 24], ops, 2, 6, 1),
            cons(6, cons(vec![sym("alloc"), 6, 24], ops))
        ],
        vec![
            "seh-non-leaf-fpreg",
            head(head(tail(xa_obj_x64_leaf_unw_close("f", vec![12, 4, 24], ops, 2, 6, 1)))),
            sym("set-fpreg")
        ],
        vec![
            "seh-leaf-with-push-imm-fpreg",
            head(head(tail(xa_obj_x64_leaf_unw_close(
                "xa_lf_fast_k",
                vec![12, 4, 24],
                cons(vec![sym("alloc"), 3, 8], ops),
                3,
                7,
                2
            )))),
            sym("set-fpreg")
        ],
        vec![
            "seh-leaf-n0-fpreg",
            head(head(tail(xa_obj_x64_leaf_unw_close("xa_lf_fast_k", vec![1, 0, 7], ops, 2, 5, 1)))),
            sym("set-fpreg")
        ],
        vec![
            "shl-var-count-keeps-z",
            xa_be_leaf_iv_z(xa_be_leaf_iv_shift("l.shl", za, vec![sym("var"), "n"])),
            true
        ],
        vec![
            "shl-var-count-non-z-top",
            xa_be_leaf_iv_top_p(xa_be_leaf_iv_shift("l.shl", ta, vec![sym("var"), "n"])),
            true
        ],
        vec![
            "shl-imm-1-keeps-z",
            xa_be_leaf_iv_z(xa_be_leaf_iv_shift("l.shl", za, vec![sym("imm-i"), 1])),
            true
        ],
        vec![
            "shl-imm-64-no-z",
            xa_be_leaf_iv_z(xa_be_leaf_iv_shift("l.shl", za, vec![sym("imm-i"), 64])),
            None
        ],
        vec!["final-ok-good", xa_be_x64_leaf_final_ok_p(good, d, 1, "k"), true],
        vec!["final-ok-wrong-pop-order", xa_be_x64_leaf_final_ok_p(bad, d, 1, "k"), None],
        vec![
            "final-ok-instr-after-pop",
            xa_be_x64_leaf_final_ok_p(
                xa_append_fast(xa_be_leaf_st_take(good, 9), vec![vec![1, 0, 7], vec![19, 5], vec![21]]),
                d,
                1,
                "k"
            ),
            None
        ],
        vec!["final-ok-tier2-without-stub", xa_be_x64_leaf_final_ok_p(good, d, 2, "k"), None],
        vec![
            "md-decode-trunc-28",
            xa_be_leaf_md_decode(bytes_concat(vec![bytes_u32(1), bytes_u32(1), xa_dw_zeros(28)])),
            None
        ],
        vec![
            "md-decode-trunc-29",
            xa_be_leaf_md_decode(bytes_concat(vec![bytes_u32(1), bytes_u32(1), xa_dw_zeros(29)])),
            None
        ],
        vec![
            "md-decode-trunc-name",
            xa_be_leaf_md_decode(bytes_concat(vec![bytes_u32(1), bytes_u32(1), xa_dw_zeros(28), bytes_byte(50), bytes_byte(0)])),
            None
        ],
        vec![
            "md-decode-trunc-epi-hdr",
            xa_be_leaf_md_decode(bytes_concat(vec![bytes_u32(1), bytes_u32(1), xa_dw_zeros(27), bytes_byte(1), bytes_byte(0), bytes_byte(0)])),
            None
        ],
        vec![
            "md-decode-trunc-epi-ends",
            xa_be_leaf_md_decode(
                bytes_concat(
                    vec![
                        bytes_u32(1),
                        bytes_u32(1),
                        xa_dw_zeros(27),
                        bytes_byte(1),
                        bytes_byte(0),
                        bytes_byte(0),
                        bytes_byte(0),
                        bytes_byte(4),
                        bytes_byte(0),
                        bytes_byte(0)
                    ]
                )
            ),
            None
        ]
    ]
}

/// The first n elements of xs.
pub fn xa_be_leaf_st_take(xs: Val, n: Val) -> Val {
    xa_be_leaf_st_take_acc(xs, n, None)
}

pub fn xa_be_leaf_st_take_acc(xs: Val, n: Val, acc: Val) -> Val {
    if (xs.is_none() || (n <= 0)) {
        reverse(acc)
    } else {
        xa_be_leaf_st_take_acc(tail(xs), al_wrap((n - 1)), cons(head(xs), acc))
    }
}

/// Sol R1 C4: the complete fast body after frame expansion holds at most 2048 MIR instructions (labels excluded), on
/// x86-64 and AArch64 alike: a frameless Tier-1 body of exactly 2048 instructions passes, one of 2049 declines.
pub fn xa_be_leaf_st_rep(x: Val, n: Val, acc: Val) -> Val {
    if (n <= 0) {
        acc
    } else {
        xa_be_leaf_st_rep(x, al_wrap((n - 1)), cons(x, acc))
    }
}

pub fn xa_be_leaf_st_cap_cases() -> Val {
    let dx = xa_be_leaf_frameless_desc("x86-64", "sysv");
    let da = xa_be_leaf_frameless_desc("aarch64", "aapcs64");
    vec![
        vec![
            "r2-x64-mir-cap-2048-accepted",
            xa_be_x64_leaf_final_ok_p(
                cons(vec![0, "xa_lf_fast_f"], xa_be_leaf_st_rep(vec![1, 0, 0], 2047, vec![vec![21]])),
                dx,
                1,
                "f"
            ),
            true
        ],
        vec![
            "r2-x64-mir-cap-2049-declines",
            xa_be_x64_leaf_final_ok_p(
                cons(vec![0, "xa_lf_fast_f"], xa_be_leaf_st_rep(vec![1, 0, 0], 2048, vec![vec![21]])),
                dx,
                1,
                "f"
            ),
            None
        ],
        vec![
            "r2-a64-mir-cap-2048-accepted",
            xa_be_a64_leaf_final_ok_p(
                cons(
                    vec![sym("lbl"), "xa_lf_fast_f"],
                    xa_be_leaf_st_rep(vec![sym("mov-rr"), 0, 0], 2047, vec![vec![sym("ret")]])
                ),
                da,
                1,
                "f"
            ),
            true
        ],
        vec![
            "r2-a64-mir-cap-2049-declines",
            xa_be_a64_leaf_final_ok_p(
                cons(
                    vec![sym("lbl"), "xa_lf_fast_f"],
                    xa_be_leaf_st_rep(vec![sym("mov-rr"), 0, 0], 2048, vec![vec![sym("ret")]])
                ),
                da,
                1,
                "f"
            ),
            None
        ],
        vec![
            "r2-mir-cap-labels-excluded",
            xa_be_leaf_mir_cap_ok_p(
                cons(vec![0, "a"], cons(vec![0, "b"], xa_be_leaf_st_rep(vec![1, 0, 0], 2048, None))),
                0
            ),
            true
        ]
    ]
}

/// Item 4: x86-64 constant spill store op 142 `(142 5 off imm32)` positive and negative checks.
pub fn xa_be_leaf_st_spill142_cases() -> Val {
    let mo = vec![true, -32, 0];
    let rm = xa_be_x64_leaf_rmask(None, None);
    let ok = vec![142, 5, -16, 704];
    let bad_pos = vec![142, 5, 16, 704];
    let bad_align = vec![142, 5, -12, 704];
    let bad_oob = vec![142, 5, -40, 704];
    let stk_ok = xa_be_leaf_x64_stk_at(vec![ok], 0, None, -32, 0, None, HashMap::new());
    let stk_pos = xa_be_leaf_x64_stk_at(vec![bad_pos], 0, None, -32, 0, None, HashMap::new());
    let stk_align = xa_be_leaf_x64_stk_at(vec![bad_align], 0, None, -32, 0, None, HashMap::new());
    let stk_oob = xa_be_leaf_x64_stk_at(vec![bad_oob], 0, None, -32, 0, None, HashMap::new());
    vec![
        vec!["spill142-spill-p-ok", xa_be_x64_leaf_spill_p(ok, mo), true],
        vec!["spill142-mir-regs-ok", xa_be_x64_leaf_mir_regs(ok, HashMap::new(), rm, None, mo), 0],
        vec!["spill142-pre-ins-ok", xa_be_x64_leaf_pre_ins_ex_p(ok, -32, 0), true],
        vec!["spill142-stk-at-ok", stk_ok, 0],
        vec![
            "spill142-remap-spills",
            xa_be_x64_leaf_remap_spills(vec![ok], -16, None),
            vec![vec![142, 5, -32, 704]]
        ],
        vec!["spill142-min-neg-rbp", xa_be_x64_leaf_min_neg_rbp(vec![ok], 0), -16],
        vec!["spill142-uses-rbp-off", xa_be_x64_leaf_uses_rbp_off_p(vec![ok], -16), true],
        vec!["spill142-rejects-pos-slot", xa_be_x64_leaf_spill_p(bad_pos, mo), None],
        vec!["spill142-rejects-misaligned", xa_be_x64_leaf_spill_p(bad_align, mo), None],
        vec!["spill142-rejects-oob", xa_be_x64_leaf_spill_p(bad_oob, mo), None],
        vec!["spill142-stk-rejects-pos", stk_pos, sym("bad")],
        vec!["spill142-stk-rejects-align", stk_align, sym("bad")],
        vec!["spill142-stk-rejects-oob", stk_oob, sym("bad")]
    ]
}

/// Part B backend self-test entry: "OK <n>" or raises.
pub fn xa_be_leaf_backend_selftest() -> Val {
    let n = xa_be_leaf_st_loop(
        "xa-be-leaf-backend-selftest",
        xa_append_fast(
            xa_be_leaf_st_ctx_cases(),
            xa_append_fast(
                xa_be_leaf_st_tier_cases(),
                xa_append_fast(
                    xa_be_leaf_st_desc_cases(),
                    xa_append_fast(
                        xa_be_leaf_st_mir_cases(),
                        xa_append_fast(
                            xa_be_leaf_st_flag_cases(),
                            xa_append_fast(
                                xa_be_leaf_st_prefix_cases(),
                                xa_append_fast(
                                    xa_be_leaf_st_div_cases(),
                                    xa_append_fast(
                                        xa_be_leaf_st_div_r2_cases(),
                                        xa_append_fast(
                                            xa_be_leaf_st_div_r3_cases(),
                                            xa_append_fast(
                                                xa_be_leaf_st_cap_cases(),
                                                xa_append_fast(xa_be_leaf_st_misc_cases(), xa_be_leaf_st_spill142_cases())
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
    );
    concat("OK ", n.to_string())
}

