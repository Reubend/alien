# [Alien pure view (python) | 36 fns, 0 structs | 1 effectful]
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))
def al_truthy(x): return x is not None and x is not False  # only nil is false (0, "", [] are true)
def al_bool(x): return True if x else None  # Alien predicates return True or None (nil)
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
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# True when instruction ins occurs in the list xs.
def xa_be_leaf_st_has_ins_p(xs, ins):
    if (xs is None):
        return None
    elif al_equal(head(xs), ins):
        return True
    else:
        return xa_be_leaf_st_has_ins_p(tail(xs), ins)

# Unify fixture src and run the x86-64 clone with every independent check, volatile target (Win64 when win64-p):
# the tier (1 or 2), or 0 when declined.
def xa_be_leaf_st_x64_tier(src, cps, cret, win64_p):
    u = xa_be_leaf_unify(xa_be_leaf_st_fn(src, ""), cps, cret)
    if (u is None):
        return -1
    else:
        tags = nth(3, u)
        tl = xa_be_leaf_ub_tag_list(xa_air_fn_params(xa_be_leaf_st_fn(src, "")), tags)
        ir = xa_be_x64_leaf_u_compile(
            nth(0, u),
            "f",
            "t",
            (xa_be_x64_leaf_ra_tgt_win64() if al_truthy(win64_p) else xa_be_x64_leaf_ra_tgt_sysv()),
            None
        )
        fixr = xa_be_x64_leaf_fix_regs_tags(
            xa_be_leaf_entry_params(cps, tl),
            ([1, 2, 8, 9] if al_truthy(win64_p) else [7, 6, 2, 1, 8, 9]),
            0,
            None
        )
        r = xa_be_x64_leaf_u_clone_checked(
            ir,
            "f",
            "t",
            fixr,
            win64_p,
            None,
            xa_be_leaf_mem_ok_p(nth(0, u), tl),
            None,
            nth(4, u)
        )
        if (r is None):
            return 0
        else:
            return r[1]

# Same on AArch64: the tier, 0 when declined, -1 when the unified pipeline declined.
def xa_be_leaf_st_a64_tier(src, cps, cret):
    u = xa_be_leaf_unify(xa_be_leaf_st_fn(src, ""), cps, cret)
    if (u is None):
        return -1
    else:
        tl = xa_be_leaf_ub_tag_list(xa_air_fn_params(xa_be_leaf_st_fn(src, "")), nth(3, u))
        rc = xa_be_leaf_count_regs(cps, 0, 0)
        ir = xa_be_a64_leaf_u_compile(nth(0, u), "f", "t", xa_be_a64_leaf_ra_tgt())
        r = xa_be_a64_leaf_u_clone_checked(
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
        )
        if (r is None):
            return 0
        else:
            return r[1]

# Compile the unified clone of fixture src for AArch64: the raw MIR list or nil (debug helper).
def xa_be_leaf_st_a64_mir(src, cps, cret):
    u = xa_be_leaf_unify(xa_be_leaf_st_fn(src, ""), cps, cret)
    if (u is None):
        return None
    else:
        return xa_be_a64_leaf_u_compile(nth(0, u), "f", "t", xa_be_a64_leaf_ra_tgt())

# Debug entry: unify function fname of the AIR-L module text in file path (C params cps, C return cret) and compile
# its clone for x86-64 (win64-p, cs-p select the RA target): `(lfn-ok mir clone)`.
# !caps: (!fs-ro)
def xa_be_leaf_st_dbg_x64(path, fname, cps, cret, win64_p, cs_p):
    f = xa_be_leaf_st_fn(read_file(path), fname)
    u = xa_be_leaf_unify(f, cps, cret)
    if (u is None):
        return [None, None, None]
    else:
        ir = xa_be_x64_leaf_u_compile(
            nth(0, u),
            "f",
            "t",
            (xa_be_x64_leaf_ra_tgt_cs(win64_p) if al_truthy(cs_p) else (xa_be_x64_leaf_ra_tgt_win64() if al_truthy(win64_p) else xa_be_x64_leaf_ra_tgt_sysv())),
            None
        )
        return [
            True,
            ir,
            (
                None
                if (ir is None)
                else xa_be_x64_leaf_clone_u(ir, "f", "t", None, win64_p, cs_p, None, True)
            )
        ]

def xa_be_leaf_st_ctx_cases():
    f = xa_be_leaf_st_bail_fn()
    fm = map_put({}, xa_air_fn_name(f), ["f", ""])
    x = xa_be_x64_compile_fn_ra_sv_td_nhr(
        f,
        fm,
        xa_be_leaf_ctx_data_map("t", None),
        xa_cmod_new(),
        None,
        True,
        xa_be_x64_leaf_ra_tgt_sysv(),
        {},
        None,
        None,
        None
    )
    a = xa_be_a64_compile_fn_with_tgt_sv_nhr(
        f,
        fm,
        xa_be_leaf_ctx_data_map("t", None),
        xa_cmod_new(),
        None,
        True,
        xa_be_a64_leaf_ra_tgt(),
        {},
        None
    )
    return [
        ["x64-ctx-lowers-to-jmp-bail", xa_be_leaf_st_has_ins_p(nth(0, tail(x)), [7, ".Lleaf_bail_t"]), True],
        [
            "a64-ctx-lowers-to-b-bail",
            xa_be_leaf_st_has_ins_p(nth(0, tail(a)), [sym("b"), ".Lleaf_bail_t"]),
            True
        ],
        ["ctx-of-plain-map", xa_be_leaf_ctx_of({}), None],
        [
            "ctx-of-string-key",
            xa_be_leaf_ctx_of(map_put({}, "xa-leaf-clone-ctx", [sym("leaf-ctx"), "t", ".Lleaf_bail_t", None])),
            None
        ],
        [
            "ctx-of-forged-shape",
            xa_be_leaf_ctx_of(map_put({}, sym("xa-leaf-clone-ctx"), [sym("leaf-ctx"), "t"])),
            None
        ],
        [
            "ctx-of-forged-tag",
            xa_be_leaf_ctx_of(map_put({}, sym("xa-leaf-clone-ctx"), [sym("other"), "t", ".L", None])),
            None
        ],
        ["ctx-of-valid", (xa_be_leaf_ctx_of(xa_be_leaf_ctx_data_map("k", None)))[2], ".Lleaf_bail_k"],
        [
            "three-symbol-names",
            [xa_be_leaf_fast_lbl("k"), xa_be_leaf_slow_lbl("k"), xa_be_leaf_bail_lbl("k")],
            ["xa_lf_fast_k", "xa_lf_slow_k", ".Lleaf_bail_k"]
        ]
    ]

def xa_be_leaf_st_tier_cases():
    return [
        [
            "x64-pkt-parse-tier1",
            xa_be_leaf_st_x64_tier(xa_be_leaf_fx_pkt(), xa_be_leaf_st_pp(), "int", None),
            1
        ],
        ["x64-add1-tier2", xa_be_leaf_st_x64_tier(xa_be_leaf_fx_add1(), [cons("x", "i64")], "i64", None), 2],
        [
            "x64-read-u8-tier1",
            xa_be_leaf_st_x64_tier(xa_be_leaf_fx_readu8(), [cons("p", "c-ptr")], "i64", None),
            1
        ],
        [
            "x64-write-i32-tier2",
            xa_be_leaf_st_x64_tier(xa_be_leaf_fx_writei32(), [cons("p", "c-ptr"), cons("v", "i64")], "i64", None),
            2
        ],
        [
            "x64-u64-mix-tier1",
            xa_be_leaf_st_x64_tier(xa_be_leaf_fx_u64mix(), xa_be_leaf_st_uu(), "u64", None),
            1
        ],
        [
            "x64-win64-pkt-parse-tier1",
            xa_be_leaf_st_x64_tier(xa_be_leaf_fx_pkt(), xa_be_leaf_st_pp(), "int", True),
            1
        ],
        [
            "x64-f64add-tier1",
            xa_be_leaf_st_x64_tier(xa_be_leaf_fx_f64add(), xa_be_leaf_st_ff(), "f64", None),
            1
        ],
        [
            "x64-noop-alloc-declined",
            xa_be_leaf_st_x64_tier(xa_be_leaf_fx_noop(), [cons("x", "i64")], "i64", None),
            -1
        ],
        ["a64-pkt-parse-tier1", xa_be_leaf_st_a64_tier(xa_be_leaf_fx_pkt(), xa_be_leaf_st_pp(), "int"), 1],
        ["a64-add1-tier2", xa_be_leaf_st_a64_tier(xa_be_leaf_fx_add1(), [cons("x", "i64")], "i64"), 2],
        [
            "a64-read-u8-tier1",
            xa_be_leaf_st_a64_tier(xa_be_leaf_fx_readu8(), [cons("p", "c-ptr")], "i64"),
            1
        ],
        [
            "a64-write-i32-tier2",
            xa_be_leaf_st_a64_tier(xa_be_leaf_fx_writei32(), [cons("p", "c-ptr"), cons("v", "i64")], "i64"),
            2
        ],
        ["a64-u64-mix-tier1", xa_be_leaf_st_a64_tier(xa_be_leaf_fx_u64mix(), xa_be_leaf_st_uu(), "u64"), 1],
        ["a64-f64add-tier1", xa_be_leaf_st_a64_tier(xa_be_leaf_fx_f64add(), xa_be_leaf_st_ff(), "f64"), 1]
    ]

def xa_be_leaf_st_desc_cases():
    d2 = xa_be_x64_leaf_mk_desc("sysv", [3, 12], True, [cons(sym("g"), 7), cons(sym("g"), 6)], 0)
    d3 = xa_be_x64_leaf_mk_desc("sysv", [3, 12, 13], None, None, 16)
    a3 = xa_be_a64_leaf_mk_desc([19, 20, 21], True, [cons(sym("g"), 0), cons(sym("f"), 0)])
    bad = xa_be_leaf_st_frameless_cs_bad()
    return [
        ["x64-desc-k2-raw-ok", xa_be_leaf_desc_ok_p(d2, 2), True],
        ["x64-desc-k2-raw-n16", xa_be_leaf_desc_n(d2), 16],
        ["x64-desc-k3-spill-align", (al_wrap((al_wrap((8 * 3)) + xa_be_leaf_desc_n(d3))) & 15), 0],
        ["x64-desc-k3-ok", xa_be_leaf_desc_ok_p(d3, 1), True],
        ["a64-desc-odd-cs-ok", xa_be_leaf_desc_ok_p(a3, 2), True],
        ["a64-desc-odd-cs-n", xa_be_leaf_desc_n(a3), 48],
        [
            "x64-desc-rejects-rbp-cs",
            xa_be_leaf_desc_ok_p(xa_be_leaf_mk_desc("x86-64", "sysv", True, None, [5], 8, None), 1),
            None
        ],
        [
            "x64-desc-rejects-r11-cs",
            xa_be_leaf_desc_ok_p(xa_be_leaf_mk_desc("x86-64", "sysv", True, None, [11], 8, None), 1),
            None
        ],
        [
            "x64-desc-rejects-dup-cs",
            xa_be_leaf_desc_ok_p(xa_be_leaf_mk_desc("x86-64", "sysv", True, None, [3, 3], 0, None), 1),
            None
        ],
        [
            "x64-desc-rejects-misaligned",
            xa_be_leaf_desc_ok_p(xa_be_leaf_mk_desc("x86-64", "sysv", True, None, [3], 0, None), 1),
            None
        ],
        [
            "x64-desc-rejects-save-outside",
            xa_be_leaf_desc_ok_p(
                xa_be_leaf_mk_desc("x86-64", "sysv", True, True, None, 16, [[sym("g"), 7, -24]]),
                2
            ),
            None
        ],
        [
            "x64-desc-rejects-overlap",
            xa_be_leaf_desc_ok_p(
                xa_be_leaf_mk_desc("x86-64", "sysv", True, True, None, 16, [[sym("g"), 7, -8], [sym("g"), 6, -8]]),
                2
            ),
            None
        ],
        [
            "x64-desc-win64-tier2-cap",
            xa_be_leaf_desc_ok_p(xa_be_leaf_mk_desc("x86-64", "win64", True, None, None, 4000, None), 2),
            None
        ],
        [
            "x64-desc-win64-tier1-4000",
            xa_be_leaf_desc_ok_p(xa_be_leaf_mk_desc("x86-64", "win64", True, None, None, 4000, None), 1),
            True
        ],
        [
            "x64-desc-win64-tier2-1024",
            xa_be_leaf_desc_ok_p(xa_be_leaf_mk_desc("x86-64", "win64", True, None, None, 1024, None), 2),
            True
        ],
        [
            "x64-desc-win64-tier2-1040",
            xa_be_leaf_desc_ok_p(xa_be_leaf_mk_desc("x86-64", "win64", True, None, None, 1040, None), 2),
            None
        ],
        [
            "x64-desc-win64-tier2-1032-cs1",
            xa_be_leaf_desc_ok_p(xa_be_leaf_mk_desc("x86-64", "win64", True, None, [3], 1032, None), 2),
            None
        ],
        [
            "x64-desc-win64-tier1-1040",
            xa_be_leaf_desc_ok_p(xa_be_leaf_mk_desc("x86-64", "win64", True, None, None, 1040, None), 1),
            True
        ],
        [
            "x64-desc-win64-tier1-3984",
            xa_be_leaf_desc_ok_p(xa_be_leaf_mk_desc("x86-64", "win64", True, None, None, 3984, None), 1),
            True
        ],
        [
            "x64-desc-rejects-4097",
            xa_be_leaf_desc_ok_p(xa_be_leaf_mk_desc("x86-64", "sysv", True, None, None, 4112, None), 1),
            None
        ],
        [
            "a64-desc-rejects-x18",
            xa_be_leaf_desc_ok_p(xa_be_leaf_mk_desc("aarch64", "aapcs64", True, None, [18], 16, None), 1),
            None
        ],
        [
            "a64-desc-rejects-x28",
            xa_be_leaf_desc_ok_p(xa_be_leaf_mk_desc("aarch64", "aapcs64", True, None, [28], 16, None), 1),
            None
        ],
        ["frameless-desc-ok", xa_be_leaf_desc_ok_p(xa_be_leaf_frameless_desc("x86-64", "sysv"), 1), True],
        ["frameless-desc-with-cs-bad", bad, None],
        [
            "x64-prologue",
            xa_be_x64_leaf_prologue(d2),
            [[18, 5], [1, 5, 4], [18, 3], [18, 12], [12, 4, 16], [3, 5, -24, 7], [3, 5, -32, 6]]
        ],
        [
            "x64-epilogue-reverse-pops",
            xa_be_x64_leaf_epilogue(d2, [21]),
            [[11, 4, 16], [19, 12], [19, 3], [19, 5], [21]]
        ],
        [
            "x64-bail-stub",
            xa_be_x64_leaf_bail_stub(d2, "k"),
            [
                [0, ".Lleaf_bail_k"],
                [2, 7, 5, -24],
                [2, 6, 5, -32],
                [11, 4, 16],
                [19, 12],
                [19, 3],
                [19, 5],
                [7, "xa_lf_slow_k"]
            ]
        ],
        [
            "a64-prologue-xzr-pair",
            xa_be_a64_leaf_prologue(a3),
            [
                [sym("stp-pre"), 29, 30, 31, -2],
                [sym("mov-rr"), 29, 31],
                [sym("sub-i"), 31, 31, 48],
                [sym("stp-off"), 19, 20, 29, -2],
                [sym("stp-off"), 21, 31, 29, -4],
                [sym("stur-x"), 0, 29, -40],
                [sym("stur-d"), 0, 29, -48]
            ]
        ],
        [
            "a64-epilogue",
            xa_be_a64_leaf_epilogue(a3, [sym("ret")]),
            [
                [sym("ldp-off"), 19, 20, 29, -2],
                [sym("ldp-off"), 21, 31, 29, -4],
                [sym("mov-rr"), 31, 29],
                [sym("ldp-post"), 29, 30, 31, 2],
                [sym("ret")]
            ]
        ]
    ]

# A frameless descriptor that nevertheless names a callee-saved register (must be rejected).
def xa_be_leaf_st_frameless_cs_bad():
    return xa_be_leaf_desc_ok_p(xa_be_leaf_mk_desc("x86-64", "sysv", None, None, [3], 0, None), 1)

def xa_be_leaf_st_mir_cases():
    lm = map_put({}, ".Lx", True)
    sys = xa_be_x64_leaf_rmask(None, None)
    sys_cs = xa_be_x64_leaf_rmask(None, True)
    w64 = xa_be_x64_leaf_rmask(True, None)
    s0 = [3, 0, 0]
    s_cs = [524291, 0, 0]
    return [
        [
            "x64-load-base-rdi-mem",
            al_bool((xa_be_x64_leaf_mir_regs([2, 0, 7, 8], lm, sys, None, True) > 0)),
            True
        ],
        ["x64-load-without-mem-p", xa_be_x64_leaf_mir_regs([2, 0, 7, 8], lm, sys, None, None), -1],
        ["x64-gs-load", xa_be_x64_leaf_mir_regs([70, 0, 504], lm, sys, None, True), -1],
        ["x64-rsp-base", xa_be_x64_leaf_mir_regs([2, 0, 4, 8], lm, sys, None, True), -1],
        ["x64-rbp-base-no-spill", xa_be_x64_leaf_mir_regs([2, 0, 5, -8], lm, sys, None, True), -1],
        [
            "x64-rbp-spill-slot",
            al_bool((xa_be_x64_leaf_mir_regs([2, 0, 5, -16], lm, sys, None, [True, -24, -8]) > 0)),
            True
        ],
        [
            "x64-rbp-spill-out-of-range",
            xa_be_x64_leaf_mir_regs([2, 0, 5, -32], lm, sys, None, [True, -24, -8]),
            -1
        ],
        ["x64-win64-xmm6", xa_be_x64_leaf_mir_regs([95, 6, 7, 0], lm, w64, True, True), -1],
        ["x64-win64-rdi-forbidden", xa_be_x64_leaf_mir_regs([1, 0, 7], lm, w64, True, None), -1],
        ["x64-div-r32-forbidden", xa_be_x64_leaf_mir_regs([238, 11], lm, sys, None, True), -1],
        ["x64-index-rsp-forbidden", xa_be_x64_leaf_mir_regs([44, 0, 7, 4], lm, sys, None, True), -1],
        [
            "x64-index-r12-allowed",
            al_bool((xa_be_x64_leaf_mir_regs([44, 0, 7, 12], lm, sys_cs, None, True) > 0)),
            True
        ],
        ["x64-disp-over-int32", xa_be_x64_leaf_mir_regs([2, 0, 7, 4294967296], lm, sys, None, True), -1],
        ["x64-call-forbidden", xa_be_x64_leaf_mir_regs([9, "rt_div_zero"], lm, sys, None, True), -1],
        ["x64-rbx-needs-cs", xa_be_x64_leaf_mir_regs([1, 3, 0], lm, sys, None, None), -1],
        ["x64-rbx-with-cs", al_bool((xa_be_x64_leaf_mir_regs([1, 3, 0], lm, sys_cs, None, None) > 0)), True],
        ["x64-branch-outside", xa_be_x64_leaf_mir_regs([7, ".Lnope"], lm, sys, None, None), -1],
        ["x64-div-r", xa_be_x64_leaf_mir_regs([65, 11], lm, sys, None, None), 2055],
        [
            "a64-x18-write",
            xa_be_a64_leaf_u_mins([sym("movz"), 18, 0, 0], s0, xa_be_a64_leaf_gmask(None), None),
            sym("fail")
        ],
        [
            "a64-x28-read",
            xa_be_a64_leaf_u_mins([sym("mov-rr"), 0, 28], s0, xa_be_a64_leaf_gmask(True), None),
            sym("fail")
        ],
        [
            "a64-d8-write",
            xa_be_a64_leaf_u_mins([sym("fmov-dx"), 8, 0], s0, xa_be_a64_leaf_gmask(None), None),
            sym("fail")
        ],
        [
            "a64-ldr-sp-base",
            xa_be_a64_leaf_u_mins([sym("ldr-x"), 0, 31, 0], s0, xa_be_a64_leaf_gmask(None), True),
            sym("fail")
        ],
        [
            "a64-ldr-x29-base",
            xa_be_a64_leaf_u_mins([sym("ldr-x"), 0, 29, 0], s0, xa_be_a64_leaf_gmask(None), True),
            sym("fail")
        ],
        [
            "a64-ldr-misaligned",
            xa_be_a64_leaf_u_mins([sym("ldr-x"), 0, 1, 4], s0, xa_be_a64_leaf_gmask(None), True),
            sym("fail")
        ],
        [
            "a64-ldr-ok",
            vecp(xa_be_a64_leaf_u_mins([sym("ldr-x"), 2, 1, 8], s0, xa_be_a64_leaf_gmask(None), True)),
            True
        ],
        [
            "a64-ldr-without-mem-p",
            xa_be_a64_leaf_u_mins([sym("ldr-x"), 2, 1, 8], s0, xa_be_a64_leaf_gmask(None), None),
            sym("fail")
        ],
        [
            "a64-x19-needs-cs",
            xa_be_a64_leaf_u_mins([sym("mov-rr"), 19, 0], s0, xa_be_a64_leaf_gmask(None), None),
            sym("fail")
        ],
        [
            "a64-x19-with-cs-split-masks",
            (xa_be_a64_leaf_u_mins([sym("add-r"), 0, 19, 1], s_cs, xa_be_a64_leaf_gmask(True), None))[2],
            0
        ],
        [
            "a64-udiv32-forbidden",
            xa_be_a64_leaf_u_mins([sym("udiv32"), 0, 0, 1], s0, xa_be_a64_leaf_gmask(None), True),
            sym("fail")
        ],
        [
            "a64-bl-forbidden",
            xa_be_a64_leaf_u_mins([sym("bl"), "rt_div_zero"], s0, xa_be_a64_leaf_gmask(None), True),
            sym("fail")
        ]
    ]

def xa_be_leaf_st_flag_cases():
    return [
        ["x64-mov-no-write", xa_be_x64_leaf_flags_may_write_p([1, 0, 1]), None],
        ["x64-cqo-no-write", xa_be_x64_leaf_flags_may_write_p([52]), None],
        ["x64-setcc-no-write", xa_be_x64_leaf_flags_may_write_p([140, "e", 0]), None],
        ["x64-shl-cl-writes", xa_be_x64_leaf_flags_may_write_p([57, 0]), True],
        ["x64-shr-cl-writes", xa_be_x64_leaf_flags_may_write_p([58, 0]), True],
        ["x64-sar-cl-writes", xa_be_x64_leaf_flags_may_write_p([67, 0]), True],
        ["x64-shl-imm-writes", xa_be_x64_leaf_flags_may_write_p([34, 0, 3]), True],
        ["x64-ror-writes", xa_be_x64_leaf_flags_may_write_p([183, 0, 5]), True],
        ["x64-imul-writes", xa_be_x64_leaf_flags_may_write_p([37, 0, 1]), True],
        ["x64-div-writes", xa_be_x64_leaf_flags_may_write_p([65, 11]), True],
        ["x64-unknown-writes", xa_be_x64_leaf_flags_may_write_p([999, 0]), True],
        ["a64-csel-no-write", xa_be_a64_leaf_nzcv_may_write_p([sym("csel"), 0, 1, 2, "eq"]), None],
        ["a64-and-bm-no-write", xa_be_a64_leaf_nzcv_may_write_p([sym("and-bm"), 0, 1, 1, 0, 7]), None],
        ["a64-tst-bm-writes", xa_be_a64_leaf_nzcv_may_write_p([sym("tst-bm"), 0, 0, 7]), True],
        ["a64-tst-bm0-writes", xa_be_a64_leaf_nzcv_may_write_p([sym("tst-bm0"), 0, 0, 7]), True],
        ["a64-adds-writes", xa_be_a64_leaf_nzcv_may_write_p([sym("adds-r"), 0, 1, 2]), True],
        ["a64-cmp-writes", xa_be_a64_leaf_nzcv_may_write_p([sym("cmp-i"), 0, 0]), True],
        ["a64-udiv-writes", xa_be_a64_leaf_nzcv_may_write_p([sym("udiv"), 0, 1, 2]), True],
        ["a64-unknown-writes", xa_be_a64_leaf_nzcv_may_write_p([sym("frob"), 0]), True]
    ]

def xa_be_leaf_st_prefix_ok(xs, isa):
    return xa_be_leaf_prefix_ok_p(xa_air_list_to_vec(xs), isa, ".Lb")

def xa_be_leaf_st_prefix_cases():
    return [
        [
            "x64-pre-test-then-bail",
            xa_be_leaf_st_prefix_ok([[0, ".L0"], [28, 7, 7], [5, "e", ".Lb"], [2, 0, 7, 0], [21]], "x86-64"),
            True
        ],
        [
            "x64-load-before-bail",
            xa_be_leaf_st_prefix_ok([[0, ".L0"], [2, 0, 7, 0], [28, 0, 0], [5, "e", ".Lb"], [21]], "x86-64"),
            None
        ],
        [
            "x64-store-before-bail",
            xa_be_leaf_st_prefix_ok([[0, ".L0"], [3, 7, 0, 6], [7, ".Lb"]], "x86-64"),
            None
        ],
        [
            "x64-fp-before-bail",
            xa_be_leaf_st_prefix_ok([[0, ".L0"], [86, 0, 1], [7, ".Lb"]], "x86-64"),
            None
        ],
        [
            "x64-div-before-bail",
            xa_be_leaf_st_prefix_ok([[0, ".L0"], [163, 2, 2], [65, 11], [7, ".Lb"]], "x86-64"),
            None
        ],
        [
            "x64-popcnt-before-bail",
            xa_be_leaf_st_prefix_ok([[0, ".L0"], [69, 0, 1], [7, ".Lb"]], "x86-64"),
            None
        ],
        [
            "x64-join-one-touched-path",
            xa_be_leaf_st_prefix_ok([[0, ".L0"], [28, 7, 7], [5, "e", ".L2"], [2, 0, 7, 0], [0, ".L2"], [7, ".Lb"]], "x86-64"),
            None
        ],
        [
            "x64-loop-back-touched",
            xa_be_leaf_st_prefix_ok([[0, ".L0"], [28, 7, 7], [5, "e", ".Lb"], [3, 7, 0, 6], [7, ".L0"]], "x86-64"),
            None
        ],
        [
            "x64-spill-move-is-pre",
            xa_be_leaf_st_prefix_ok([[0, ".L0"], [3, 5, -16, 7], [2, 7, 5, -16], [7, ".Lb"]], "x86-64"),
            True
        ],
        [
            "a64-load-before-bail",
            xa_be_leaf_st_prefix_ok([[sym("lbl"), ".L0"], [sym("ldr-x"), 0, 1, 0], [sym("b"), ".Lb"]], "aarch64"),
            None
        ],
        [
            "a64-fadd-before-bail",
            xa_be_leaf_st_prefix_ok([[sym("lbl"), ".L0"], [sym("fadd-d"), 0, 0, 1], [sym("cbz"), 0, ".Lb"], [sym("ret")]], "aarch64"),
            None
        ],
        [
            "a64-alu-then-bail",
            xa_be_leaf_st_prefix_ok([
                [sym("lbl"), ".L0"],
                [sym("adds-r"), 0, 0, 1],
                [sym("bcond"), "vs", ".Lb"],
                [sym("ldr-x"), 0, 1, 0],
                [sym("ret")]
            ], "aarch64"),
            True
        ]
    ]

# Synthetic MIR divisions carry the identity tag the selector attaches in a clone context: `(xa-div name aloc bloc)`
# with the AIR division's SSA name and its dividend / divisor locations. The default fixture names AIR division "q",
# its dividend in rax (x86-64) / x0 (AArch64) and its divisor in rsi / x1, under one W2 record; rsi, rdi / x0, x1 are
# the tagged entry registers (zin).
def xa_be_leaf_st_sdiv_body(extra):
    return xa_append_fast(
        [
            [0, ".L0"],
            [28, 6, 6],
            [5, "e", ".Lb"],
            [1, 11, 6],
            [1, 0, 7],
            [10, 11, -1],
            [5, "ne", ".Lok"],
            [4, 2, -9223372036854775808],
            [22, 0, 2],
            [5, "ne", ".Lok"],
            [4, 0, -9223372036854775808],
            [7, ".Ldn"]
        ],
        xa_append_fast(
            extra,
            [
                [0, ".Lok"],
                [52],
                [66, 11, [sym("xa-div"), "q", cons(sym("gpr"), 7), cons(sym("gpr"), 6)]],
                [0, ".Ldn"],
                [21]
            ]
        )
    )

def xa_be_leaf_st_x64_div(body):
    return xa_be_x64_leaf_div_ok_p(body, [["q", sym("w2")]], [6, 7])

def xa_be_leaf_st_a64_div(body):
    return xa_be_a64_leaf_div_ok_p(body, [["q", sym("w2")]], [0, 1])

def xa_be_leaf_st_x64_w1(body, u):
    return xa_be_x64_leaf_div_ok_p(body, [cons("q", cons(sym("w1"), u))], [6, 7])

def xa_be_leaf_st_a64_w1(body, u):
    return xa_be_a64_leaf_div_ok_p(body, [cons("q", cons(sym("w1"), u))], [0, 1])

# Neon R1 HIGH-1 / Sol R1 B1 live probes: a `sar 3` / `asr #3` link is stepped only under the division's own `Z` witness,
# a W1 chain is evaluated to its exact 64-bit word, and an exact W1 identity pins the materialized word.
def xa_be_leaf_st_div_r2_cases():
    nx = [
        [0, ".Lleaf_t"],
        [28, 1, 1],
        [5, "e", ".Lleaf_bail_t"],
        [36, 1, 3],
        [163, 2, 2],
        [65, 1, [sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("gpr"), 1)]],
        [21]
    ]
    na = [
        [sym("lbl"), ".Lleaf_a64_t"],
        [sym("cbz"), 1, ".Lleaf_bail_t"],
        [sym("sbfm"), 1, 1, 3, 63],
        [sym("udiv"), 0, 0, 1, [sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("gpr"), 1)]],
        [sym("ret")]
    ]
    return [
        [
            "r2-x64-sar3-without-z-witness-rejected",
            xa_be_x64_leaf_div_ok_p(nx, [["q", sym("w2")]], [1]),
            None
        ],
        [
            "r2-x64-sar3-with-z-witness-accepted",
            xa_be_x64_leaf_div_ok_p(nx, [cons("q", cons(sym("w2"), True))], [1]),
            True
        ],
        [
            "r2-x64-copy-sar3-without-z-rejected",
            xa_be_x64_leaf_div_ok_p(
                [
                    [0, ".L0"],
                    [28, 1, 1],
                    [5, "e", ".Lb"],
                    [1, 3, 1],
                    [36, 3, 3],
                    [163, 2, 2],
                    [65, 3, [sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("gpr"), 3)]],
                    [21]
                ],
                [["q", sym("w2")]],
                [1]
            ),
            None
        ],
        ["r2-x64-sar3-no-witnesses-rejected", xa_be_x64_leaf_div_ok_p(nx, None, [1]), None],
        [
            "r2-x64-w1-identity-mismatch-rejected",
            xa_be_leaf_st_x64_w1([
                [0, ".L0"],
                [4, 11, 7],
                [163, 2, 2],
                [65, 11, [sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("imm"), 7)]],
                [21]
            ], 9),
            None
        ],
        [
            "r2-x64-w1-identity-exact-accepted",
            xa_be_leaf_st_x64_w1([
                [0, ".L0"],
                [4, 11, 7],
                [163, 2, 2],
                [65, 11, [sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("imm"), 7)]],
                [21]
            ], 7),
            True
        ],
        [
            "r2-a64-asr3-without-z-witness-rejected",
            xa_be_a64_leaf_div_ok_p(na, [["q", sym("w2")]], [1]),
            None
        ],
        [
            "r2-a64-asr3-with-z-witness-accepted",
            xa_be_a64_leaf_div_ok_p(na, [cons("q", cons(sym("w2"), True))], [1]),
            True
        ],
        [
            "r2-a64-copy-asr3-without-z-rejected",
            xa_be_a64_leaf_div_ok_p(
                [
                    [sym("lbl"), ".L0"],
                    [sym("cbz"), 1, ".Lb"],
                    [sym("sbfm"), 2, 1, 3, 63],
                    [sym("udiv"), 0, 0, 2, [sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("gpr"), 2)]],
                    [sym("ret")]
                ],
                [["q", sym("w2")]],
                [1]
            ),
            None
        ],
        [
            "r2-a64-movz1-movk0-zero-word-rejected",
            xa_be_leaf_st_a64_w1([
                [sym("lbl"), ".L0"],
                [sym("movz"), 2, 1, 0],
                [sym("movk"), 2, 0, 0],
                [sym("udiv"), 0, 0, 2, [sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("imm"), 1)]],
                [sym("ret")]
            ], 1),
            None
        ],
        [
            "r2-a64-movz1-movk0-zero-word-rejected-w2",
            xa_be_leaf_st_a64_div([
                [sym("lbl"), ".L0"],
                [sym("movz"), 2, 1, 0],
                [sym("movk"), 2, 0, 0],
                [sym("udiv"), 0, 0, 2, [sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("imm"), 0)]],
                [sym("ret")]
            ]),
            None
        ],
        [
            "r2-a64-movn-movk-chain-zero-rejected",
            xa_be_leaf_st_a64_w1([
                [sym("lbl"), ".L0"],
                [sym("movn"), 2, 0, 0],
                [sym("movk"), 2, 0, 0],
                [sym("movk"), 2, 0, 1],
                [sym("movk"), 2, 0, 2],
                [sym("movk"), 2, 0, 3],
                [sym("udiv"), 0, 0, 2, [sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("imm"), 0)]],
                [sym("ret")]
            ], 1),
            None
        ],
        [
            "r2-a64-movz-movk-chain-exact-word",
            xa_be_leaf_st_a64_w1([
                [sym("lbl"), ".L0"],
                [sym("movz"), 2, 26505, 0],
                [sym("movk"), 2, 9029, 1],
                [sym("movk"), 2, 1, 2],
                [sym("udiv"), 0, 0, 2, [sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("imm"), 4886718345)]],
                [sym("ret")]
            ], 4886718345),
            True
        ],
        [
            "r2-a64-movk-chain-identity-mismatch",
            xa_be_leaf_st_a64_w1([
                [sym("lbl"), ".L0"],
                [sym("movz"), 2, 26505, 0],
                [sym("movk"), 2, 9029, 1],
                [sym("udiv"), 0, 0, 2, [sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("imm"), 591751049)]],
                [sym("ret")]
            ], 4886718345),
            None
        ],
        [
            "r2-a64-movn-word",
            xa_be_a64_leaf_imm_word(xa_air_list_to_vec([[sym("movn"), 2, 4660, 0]]), 0, 2, None),
            18446744073709546955
        ],
        ["r2-a64-bitmask-decode", xa_be_a64_leaf_bm_word(0, 0, 39), 71777214294589695],
        [
            "r2-a64-orr-bitmask-exact",
            xa_be_leaf_st_a64_w1([
                [sym("lbl"), ".L0"],
                [sym("orr-bm0"), 2, 31, 0, 39],
                [
                    sym("udiv"),
                    0,
                    0,
                    2,
                    [sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("imm"), 71777214294589695)]
                ],
                [sym("ret")]
            ], 71777214294589695),
            True
        ]
    ]

# Sol R2-H1: every MIR division is matched by its identity tag to its OWN AIR witness record (never a body-wide
# authorization), `'none` and untagged / unknown / repeated identities fail, W1 is never satisfied by a zero test, the
# `sar 3` / `asr #3` link needs a MIR low3-zero proof of its input from the tagged entry registers, and the dividend and
# divisor registers are bound to the AIR operand locations of the tag. Each probe runs on both ISAs.
def xa_be_leaf_st_div_r3_cases():
    x2 = [
        [0, ".L0"],
        [4, 11, 11],
        [163, 2, 2],
        [65, 11, [sym("xa-div"), "q1", cons(sym("gpr"), 0), cons(sym("imm"), 11)]],
        [4, 11, 13],
        [163, 2, 2],
        [65, 11, [sym("xa-div"), "q2", cons(sym("gpr"), 0), cons(sym("imm"), 13)]],
        [21]
    ]
    a2 = [
        [sym("lbl"), ".L0"],
        [sym("movz"), 2, 11, 0],
        [sym("udiv"), 0, 0, 2, [sym("xa-div"), "q1", cons(sym("gpr"), 0), cons(sym("imm"), 11)]],
        [sym("movz"), 3, 13, 0],
        [sym("udiv"), 0, 0, 3, [sym("xa-div"), "q2", cons(sym("gpr"), 0), cons(sym("imm"), 13)]],
        [sym("ret")]
    ]
    xz = [
        [0, ".L0"],
        [28, 6, 6],
        [5, "e", ".Lb"],
        [1, 1, 6],
        [36, 1, 3],
        [1, 11, 1],
        [163, 2, 2],
        [65, 11, [sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("gpr"), 1)]],
        [21]
    ]
    az = [
        [sym("lbl"), ".L0"],
        [sym("cbz"), 1, ".Lb"],
        [sym("sbfm"), 2, 1, 3, 63],
        [sym("udiv"), 0, 0, 2, [sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("gpr"), 2)]],
        [sym("ret")]
    ]
    return [
        [
            "r3-x64-multi-w1-mismatch-rejected",
            xa_be_x64_leaf_div_ok_p(x2, [cons("q1", cons(sym("w1"), 3)), cons("q2", cons(sym("w1"), 5))], None),
            None
        ],
        [
            "r3-x64-multi-w1-exact-accepted",
            xa_be_x64_leaf_div_ok_p(
                x2,
                [cons("q1", cons(sym("w1"), 11)), cons("q2", cons(sym("w1"), 13))],
                None
            ),
            True
        ],
        [
            "r3-x64-multi-w1-swapped-identity-rejected",
            xa_be_x64_leaf_div_ok_p(
                x2,
                [cons("q1", cons(sym("w1"), 13)), cons("q2", cons(sym("w1"), 11))],
                None
            ),
            None
        ],
        [
            "r3-a64-multi-w1-mismatch-rejected",
            xa_be_a64_leaf_div_ok_p(a2, [cons("q1", cons(sym("w1"), 3)), cons("q2", cons(sym("w1"), 5))], None),
            None
        ],
        [
            "r3-a64-multi-w1-exact-accepted",
            xa_be_a64_leaf_div_ok_p(
                a2,
                [cons("q1", cons(sym("w1"), 11)), cons("q2", cons(sym("w1"), 13))],
                None
            ),
            True
        ],
        [
            "r3-a64-multi-w1-swapped-identity-rejected",
            xa_be_a64_leaf_div_ok_p(
                a2,
                [cons("q1", cons(sym("w1"), 13)), cons("q2", cons(sym("w1"), 11))],
                None
            ),
            None
        ],
        [
            "r3-x64-none-witness-rejected",
            xa_be_x64_leaf_div_ok_p(
                [
                    [0, ".L0"],
                    [4, 11, 7],
                    [163, 2, 2],
                    [65, 11, [sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("imm"), 7)]],
                    [21]
                ],
                [["q", sym("none")]],
                None
            ),
            None
        ],
        [
            "r3-x64-none-witness-zero-test-rejected",
            xa_be_x64_leaf_div_ok_p(
                [
                    [0, ".L0"],
                    [28, 6, 6],
                    [5, "e", ".Lb"],
                    [1, 11, 6],
                    [163, 2, 2],
                    [65, 11, [sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("gpr"), 6)]],
                    [21]
                ],
                [["q", sym("none")]],
                [6]
            ),
            None
        ],
        [
            "r3-a64-none-witness-rejected",
            xa_be_a64_leaf_div_ok_p(
                [
                    [sym("lbl"), ".L0"],
                    [sym("movz"), 1, 7, 0],
                    [sym("udiv"), 0, 0, 1, [sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("imm"), 7)]],
                    [sym("ret")]
                ],
                [["q", sym("none")]],
                None
            ),
            None
        ],
        [
            "r3-a64-none-witness-zero-test-rejected",
            xa_be_a64_leaf_div_ok_p(
                [
                    [sym("lbl"), ".L0"],
                    [sym("cbz"), 1, ".Lb"],
                    [sym("udiv"), 0, 0, 1, [sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("gpr"), 1)]],
                    [sym("ret")]
                ],
                [["q", sym("none")]],
                [1]
            ),
            None
        ],
        [
            "r3-x64-w1-bypass-by-je-zero-test-rejected",
            xa_be_leaf_st_x64_w1([
                [0, ".L0"],
                [28, 6, 6],
                [5, "e", ".Lb"],
                [1, 11, 6],
                [163, 2, 2],
                [65, 11, [sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("gpr"), 6)]],
                [21]
            ], 7),
            None
        ],
        [
            "r3-x64-w1-bypass-by-jne-zero-test-rejected",
            xa_be_leaf_st_x64_w1([
                [0, ".L0"],
                [28, 6, 6],
                [5, "ne", ".L1"],
                [7, ".Lb"],
                [0, ".L1"],
                [1, 11, 6],
                [163, 2, 2],
                [65, 11, [sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("gpr"), 6)]],
                [21]
            ], 7),
            None
        ],
        [
            "r3-a64-w1-bypass-by-cbz-rejected",
            xa_be_leaf_st_a64_w1([
                [sym("lbl"), ".L0"],
                [sym("cbz"), 1, ".Lb"],
                [sym("udiv"), 0, 0, 1, [sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("gpr"), 1)]],
                [sym("ret")]
            ], 7),
            None
        ],
        [
            "r3-a64-w1-bypass-by-cbnz-rejected",
            xa_be_leaf_st_a64_w1([
                [sym("lbl"), ".L0"],
                [sym("cbnz"), 1, ".L1"],
                [sym("b"), ".Lb"],
                [sym("lbl"), ".L1"],
                [sym("udiv"), 0, 0, 1, [sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("gpr"), 1)]],
                [sym("ret")]
            ], 7),
            None
        ],
        [
            "r3-x64-w2z-tagged-source-accepted",
            xa_be_x64_leaf_div_ok_p(xz, [cons("q", cons(sym("w2"), True))], [6]),
            True
        ],
        [
            "r3-x64-w2z-unconstrained-source-rejected",
            xa_be_x64_leaf_div_ok_p(xz, [cons("q", cons(sym("w2"), True))], [7]),
            None
        ],
        [
            "r3-x64-w2z-test-on-other-register-rejected",
            xa_be_x64_leaf_div_ok_p(
                [
                    [0, ".L0"],
                    [28, 7, 7],
                    [5, "e", ".Lb"],
                    [1, 1, 6],
                    [36, 1, 3],
                    [1, 11, 1],
                    [163, 2, 2],
                    [65, 11, [sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("gpr"), 1)]],
                    [21]
                ],
                [cons("q", cons(sym("w2"), True))],
                [6, 7]
            ),
            None
        ],
        [
            "r3-x64-w2z-source-clobbered-rejected",
            xa_be_x64_leaf_div_ok_p(
                [
                    [0, ".L0"],
                    [11, 6, 1],
                    [28, 6, 6],
                    [5, "e", ".Lb"],
                    [1, 1, 6],
                    [36, 1, 3],
                    [1, 11, 1],
                    [163, 2, 2],
                    [65, 11, [sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("gpr"), 1)]],
                    [21]
                ],
                [cons("q", cons(sym("w2"), True))],
                [6]
            ),
            None
        ],
        [
            "r3-x64-w2z-other-division-witness-rejected",
            xa_be_x64_leaf_div_ok_p(xz, [["q", sym("w2")], cons("p", cons(sym("w2"), True))], [6]),
            None
        ],
        [
            "r3-a64-w2z-tagged-source-accepted",
            xa_be_a64_leaf_div_ok_p(az, [cons("q", cons(sym("w2"), True))], [1]),
            True
        ],
        [
            "r3-a64-w2z-unconstrained-source-rejected",
            xa_be_a64_leaf_div_ok_p(az, [cons("q", cons(sym("w2"), True))], [0]),
            None
        ],
        [
            "r3-a64-w2z-test-on-other-register-rejected",
            xa_be_a64_leaf_div_ok_p(
                [
                    [sym("lbl"), ".L0"],
                    [sym("cbz"), 0, ".Lb"],
                    [sym("sbfm"), 2, 1, 3, 63],
                    [sym("udiv"), 3, 0, 2, [sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("gpr"), 2)]],
                    [sym("ret")]
                ],
                [cons("q", cons(sym("w2"), True))],
                [0, 1]
            ),
            None
        ],
        [
            "r3-a64-w2z-source-clobbered-rejected",
            xa_be_a64_leaf_div_ok_p(
                [
                    [sym("lbl"), ".L0"],
                    [sym("add-i"), 1, 1, 1],
                    [sym("cbz"), 1, ".Lb"],
                    [sym("sbfm"), 2, 1, 3, 63],
                    [sym("udiv"), 0, 0, 2, [sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("gpr"), 2)]],
                    [sym("ret")]
                ],
                [cons("q", cons(sym("w2"), True))],
                [1]
            ),
            None
        ],
        [
            "r3-a64-w2z-other-division-witness-rejected",
            xa_be_a64_leaf_div_ok_p(az, [["q", sym("w2")], cons("p", cons(sym("w2"), True))], [1]),
            None
        ],
        [
            "r3-x64-untagged-division-rejected",
            xa_be_leaf_st_x64_w1([[0, ".L0"], [4, 11, 7], [163, 2, 2], [65, 11], [21]], 7),
            None
        ],
        [
            "r3-x64-repeated-identity-rejected",
            xa_be_leaf_st_x64_w1([
                [0, ".L0"],
                [4, 11, 7],
                [163, 2, 2],
                [65, 11, [sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("imm"), 7)]],
                [4, 11, 7],
                [163, 2, 2],
                [65, 11, [sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("imm"), 7)]],
                [21]
            ], 7),
            None
        ],
        [
            "r3-a64-untagged-division-rejected",
            xa_be_leaf_st_a64_w1([[sym("lbl"), ".L0"], [sym("movz"), 1, 7, 0], [sym("udiv"), 0, 0, 1], [sym("ret")]], 7),
            None
        ],
        [
            "r3-a64-repeated-identity-rejected",
            xa_be_leaf_st_a64_w1([
                [sym("lbl"), ".L0"],
                [sym("movz"), 1, 7, 0],
                [sym("udiv"), 0, 0, 1, [sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("imm"), 7)]],
                [sym("udiv"), 0, 0, 1, [sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("imm"), 7)]],
                [sym("ret")]
            ], 7),
            None
        ],
        [
            "r3-x64-two-divs-own-witnesses-accepted",
            xa_be_x64_leaf_div_ok_p(
                [
                    [0, ".L0"],
                    [28, 6, 6],
                    [5, "e", ".Lb"],
                    [1, 1, 6],
                    [36, 1, 3],
                    [1, 11, 1],
                    [163, 2, 2],
                    [65, 11, [sym("xa-div"), "a", cons(sym("gpr"), 0), cons(sym("gpr"), 1)]],
                    [4, 11, 7],
                    [163, 2, 2],
                    [65, 11, [sym("xa-div"), "b", cons(sym("gpr"), 0), cons(sym("imm"), 7)]],
                    [21]
                ],
                [cons("a", cons(sym("w2"), True)), cons("b", cons(sym("w1"), 7))],
                [6]
            ),
            True
        ],
        [
            "r3-x64-two-divs-crossed-witnesses-rejected",
            xa_be_x64_leaf_div_ok_p(
                [
                    [0, ".L0"],
                    [28, 6, 6],
                    [5, "e", ".Lb"],
                    [1, 1, 6],
                    [36, 1, 3],
                    [1, 11, 1],
                    [163, 2, 2],
                    [65, 11, [sym("xa-div"), "a", cons(sym("gpr"), 0), cons(sym("gpr"), 1)]],
                    [4, 11, 7],
                    [163, 2, 2],
                    [65, 11, [sym("xa-div"), "b", cons(sym("gpr"), 0), cons(sym("imm"), 7)]],
                    [21]
                ],
                [cons("a", cons(sym("w1"), 7)), cons("b", cons(sym("w2"), True))],
                [6]
            ),
            None
        ],
        [
            "r3-x64-unsigned-dividend-bound",
            xa_be_leaf_st_x64_div([
                [0, ".L0"],
                [28, 6, 6],
                [5, "e", ".Lb"],
                [1, 11, 6],
                [1, 0, 7],
                [163, 2, 2],
                [65, 11, [sym("xa-div"), "q", cons(sym("gpr"), 7), cons(sym("gpr"), 6)]],
                [21]
            ]),
            True
        ],
        [
            "r3-x64-unsigned-rax-not-the-air-dividend-rejected",
            xa_be_leaf_st_x64_div([
                [0, ".L0"],
                [28, 6, 6],
                [5, "e", ".Lb"],
                [1, 11, 6],
                [1, 0, 1],
                [163, 2, 2],
                [65, 11, [sym("xa-div"), "q", cons(sym("gpr"), 7), cons(sym("gpr"), 6)]],
                [21]
            ]),
            None
        ],
        [
            "r3-x64-dividend-location-rewritten-rejected",
            xa_be_leaf_st_x64_div([
                [0, ".L0"],
                [28, 6, 6],
                [5, "e", ".Lb"],
                [1, 11, 6],
                [1, 0, 7],
                [4, 7, 5],
                [163, 2, 2],
                [65, 11, [sym("xa-div"), "q", cons(sym("gpr"), 7), cons(sym("gpr"), 6)]],
                [21]
            ]),
            None
        ],
        [
            "r3-x64-dividend-in-rdx-read-before-clobber",
            xa_be_leaf_st_x64_div([
                [0, ".L0"],
                [28, 6, 6],
                [5, "e", ".Lb"],
                [1, 11, 6],
                [1, 0, 2],
                [163, 2, 2],
                [65, 11, [sym("xa-div"), "q", cons(sym("gpr"), 2), cons(sym("gpr"), 6)]],
                [21]
            ]),
            True
        ],
        [
            "r3-x64-divisor-not-the-air-divisor-rejected",
            xa_be_leaf_st_x64_div([
                [0, ".L0"],
                [28, 6, 6],
                [5, "e", ".Lb"],
                [1, 11, 6],
                [163, 2, 2],
                [65, 11, [sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("gpr"), 8)]],
                [21]
            ]),
            None
        ],
        [
            "r3-x64-signed-guard-bound-to-air-operands",
            xa_be_leaf_st_x64_div(xa_be_leaf_st_sdiv_body(None)),
            True
        ],
        [
            "r3-x64-signed-guard-other-air-dividend-rejected",
            xa_be_x64_leaf_div_ok_p(
                xa_be_leaf_st_subst_tag(xa_be_leaf_st_sdiv_body(None), [sym("xa-div"), "q", cons(sym("gpr"), 1), cons(sym("gpr"), 6)]),
                [["q", sym("w2")]],
                [6, 7]
            ),
            None
        ],
        [
            "r3-x64-const-dividend-bound",
            xa_be_leaf_st_x64_w1([
                [0, ".L0"],
                [4, 11, 7],
                [4, 0, 5],
                [52],
                [66, 11, [sym("xa-div"), "q", cons(sym("imm"), 5), cons(sym("imm"), 7)]],
                [21]
            ], 7),
            True
        ],
        [
            "r3-x64-const-dividend-mismatch-rejected",
            xa_be_leaf_st_x64_w1([
                [0, ".L0"],
                [4, 11, 7],
                [4, 0, 5],
                [52],
                [66, 11, [sym("xa-div"), "q", cons(sym("imm"), 6), cons(sym("imm"), 7)]],
                [21]
            ], 7),
            None
        ],
        [
            "r3-a64-dividend-not-the-air-dividend-rejected",
            xa_be_leaf_st_a64_div([
                [sym("lbl"), ".L0"],
                [sym("cbz"), 1, ".Lb"],
                [sym("udiv"), 0, 2, 1, [sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("gpr"), 1)]],
                [sym("ret")]
            ]),
            None
        ],
        [
            "r3-a64-dividend-copy-bound",
            xa_be_leaf_st_a64_div([
                [sym("lbl"), ".L0"],
                [sym("cbz"), 1, ".Lb"],
                [sym("mov-rr"), 2, 0],
                [sym("udiv"), 3, 2, 1, [sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("gpr"), 1)]],
                [sym("ret")]
            ]),
            True
        ],
        [
            "r3-a64-dividend-location-rewritten-rejected",
            xa_be_leaf_st_a64_div([
                [sym("lbl"), ".L0"],
                [sym("cbz"), 1, ".Lb"],
                [sym("mov-rr"), 2, 0],
                [sym("movz"), 0, 5, 0],
                [sym("udiv"), 3, 2, 1, [sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("gpr"), 1)]],
                [sym("ret")]
            ]),
            None
        ],
        [
            "r3-a64-divisor-not-the-air-divisor-rejected",
            xa_be_leaf_st_a64_div([
                [sym("lbl"), ".L0"],
                [sym("cbz"), 1, ".Lb"],
                [sym("udiv"), 0, 0, 1, [sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("gpr"), 4)]],
                [sym("ret")]
            ]),
            None
        ],
        [
            "r3-x64-divisor-location-copied-from-chain-bound",
            xa_be_leaf_st_x64_div([
                [0, ".L0"],
                [28, 6, 6],
                [5, "e", ".Lb"],
                [1, 1, 6],
                [1, 11, 6],
                [163, 2, 2],
                [65, 11, [sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("gpr"), 1)]],
                [21]
            ]),
            True
        ],
        [
            "r3-a64-divisor-location-copied-from-chain-bound",
            xa_be_leaf_st_a64_div([
                [sym("lbl"), ".L0"],
                [sym("cbz"), 1, ".Lb"],
                [sym("mov-rr"), 2, 1],
                [sym("udiv"), 0, 0, 1, [sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("gpr"), 2)]],
                [sym("ret")]
            ]),
            True
        ],
        [
            "r3-a64-divisor-location-copied-then-rewritten-rejected",
            xa_be_leaf_st_a64_div([
                [sym("lbl"), ".L0"],
                [sym("cbz"), 1, ".Lb"],
                [sym("mov-rr"), 2, 1],
                [sym("movz"), 2, 5, 0],
                [sym("udiv"), 0, 0, 1, [sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("gpr"), 2)]],
                [sym("ret")]
            ]),
            None
        ],
        [
            "r3-a64-copy-prop-keeps-identity",
            xa_be_leaf_keep_div_tag(
                [sym("sdiv"), 0, 2, 1, [sym("xa-div"), "q", cons(sym("gpr"), 2), cons(sym("gpr"), 1)]],
                [sym("sdiv"), 0, 3, 1]
            ),
            [sym("sdiv"), 0, 3, 1, [sym("xa-div"), "q", cons(sym("gpr"), 2), cons(sym("gpr"), 1)]]
        ],
        [
            "r3-strip-div-tags",
            xa_be_leaf_strip_div_tags(
                [
                    [65, 11, [sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("imm"), 7)]],
                    [sym("udiv"), 0, 0, 1, [sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("gpr"), 1)]],
                    [1, 0, 7]
                ],
                None
            ),
            [[65, 11], [sym("udiv"), 0, 0, 1], [1, 0, 7]]
        ],
        [
            "r4-x64-sol-r3-h1-unrelated-rdx-min-before-xor-rejected-by-driver",
            xa_be_leaf_st_x64_drv(xa_be_leaf_st_r4_udiv([[4, 2, -9223372036854775808]]), [["q", sym("w2")]]),
            0
        ],
        [
            "r4-x64-sol-r3-h1-unrelated-rdx-123-before-xor-rejected-by-driver",
            xa_be_leaf_st_x64_drv(xa_be_leaf_st_r4_udiv([[4, 2, 123]]), [["q", sym("w2")]]),
            0
        ],
        [
            "r4-x64-unsigned-dividend-in-rdx-read-before-xor-accepted-by-driver",
            xa_be_leaf_st_x64_drv(xa_be_leaf_st_r4_udiv(None), [["q", sym("w2")]]),
            2
        ],
        [
            "r4-x64-unsigned-dividend-read-after-own-xor-rejected",
            xa_be_leaf_st_x64_drv([
                [0, "f"],
                [28, 6, 6],
                [5, "e", ".Lleaf_bail_t"],
                [1, 11, 6],
                [163, 2, 2],
                [1, 0, 2],
                [65, 11, [sym("xa-div"), "q", cons(sym("gpr"), 2), cons(sym("gpr"), 6)]],
                [21]
            ], [["q", sym("w2")]]),
            0
        ],
        [
            "r4-x64-unsigned-divisor-in-rdx-read-after-own-xor-rejected",
            xa_be_leaf_st_x64_drv([
                [0, "f"],
                [28, 2, 2],
                [5, "e", ".Lleaf_bail_t"],
                [1, 0, 7],
                [163, 2, 2],
                [1, 11, 2],
                [65, 11, [sym("xa-div"), "q", cons(sym("gpr"), 7), cons(sym("gpr"), 2)]],
                [21]
            ], [["q", sym("w2")]]),
            0
        ],
        [
            "r4-x64-unsigned-branch-inside-xor-shadow-rejected",
            xa_be_leaf_st_x64_w1([
                [0, ".L0"],
                [4, 11, 7],
                [163, 2, 2],
                [28, 11, 11],
                [5, "e", ".Lb"],
                [65, 11, [sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("imm"), 7)]],
                [21]
            ], 7),
            None
        ],
        [
            "r4-x64-signed-guard-dividend-in-rdx-accepted-by-driver",
            xa_be_leaf_st_x64_drv(xa_be_leaf_st_r4_sdiv(None, None), [["q", sym("w2")]]),
            2
        ],
        [
            "r4-x64-signed-guard-dividend-in-rdx-accepted",
            xa_be_leaf_st_x64_div(xa_be_leaf_st_r4_sdiv(None, None)),
            True
        ],
        [
            "r4-x64-signed-dividend-read-after-guard-min-rejected",
            xa_be_leaf_st_x64_drv(xa_be_leaf_st_r4_sdiv(None, [[1, 0, 2]]), [["q", sym("w2")]]),
            0
        ],
        [
            "r4-x64-signed-unrelated-rdx-min-before-guard-rejected",
            xa_be_leaf_st_x64_drv(xa_be_leaf_st_r4_sdiv([[4, 2, -9223372036854775808]], None), [["q", sym("w2")]]),
            0
        ],
        [
            "r5-x64-neon-r4-h1-probe-a-guard-min-first-rejected-by-driver",
            xa_be_leaf_st_x64_drv(xa_be_leaf_st_r5_a(None), [["q", sym("w2")]]),
            0
        ],
        [
            "r5-x64-neon-r4-h1-probe-b-jne-fallthrough-loops-back-rejected-by-driver",
            xa_be_leaf_st_x64_drv([
                [0, "f"],
                [28, 2, 2],
                [5, "e", ".Lleaf_bail_t"],
                [0, ".Ltop"],
                [1, 0, 7],
                [1, 11, 2],
                [10, 11, -1],
                [5, "ne", ".Lok"],
                [4, 2, -9223372036854775808],
                [22, 0, 2],
                [5, "ne", ".Lok"],
                [28, 2, 2],
                [5, "e", ".Lleaf_bail_t"],
                [7, ".Ltop"],
                [0, ".Lok"],
                [52],
                [66, 11, [sym("xa-div"), "q", cons(sym("gpr"), 7), cons(sym("gpr"), 2)]],
                [21]
            ], [["q", sym("w2")]]),
            0
        ],
        [
            "r5-x64-rdx-min-kept-by-add-after-guard-rejected-by-driver",
            xa_be_leaf_st_x64_drv(xa_be_leaf_st_r5_a([[11, 2, 0]]), [["q", sym("w2")]]),
            0
        ],
        [
            "r5-x64-rdx-min-kept-by-cmov-after-guard-rejected-by-driver",
            xa_be_leaf_st_x64_drv(xa_be_leaf_st_r5_a([[76, "ne", 2, 1]]), [["q", sym("w2")]]),
            0
        ],
        [
            "r5-x64-signed-guard-divisor-in-rdx-accepted-by-driver",
            xa_be_leaf_st_x64_drv([
                [0, "f"],
                [28, 2, 2],
                [5, "e", ".Lleaf_bail_t"],
                [1, 11, 2],
                [1, 0, 7],
                [10, 11, -1],
                [5, "ne", ".Lok"],
                [4, 2, -9223372036854775808],
                [22, 0, 2],
                [5, "ne", ".Lok"],
                [4, 0, -9223372036854775808],
                [7, ".Ldn"],
                [0, ".Lok"],
                [52],
                [66, 11, [sym("xa-div"), "q", cons(sym("gpr"), 7), cons(sym("gpr"), 2)]],
                [0, ".Ldn"],
                [21]
            ], [["q", sym("w2")]]),
            2
        ],
        [
            "r5-x64-loop-rdx-redefined-before-read-accepted-by-driver",
            xa_be_leaf_st_x64_drv(xa_be_leaf_st_r5_loop([1, 2, 6]), [["q", sym("w2")]]),
            2
        ],
        [
            "r5-x64-loop-rdx-kept-by-add-rejected-by-driver",
            xa_be_leaf_st_x64_drv(xa_be_leaf_st_r5_loop([11, 2, 0]), [["q", sym("w2")]]),
            0
        ],
        [
            "r5-x64-min-shadow-follows-jne-fallthrough-stops-at-cqo",
            (
                lambda v:
                    (
                        lambda m:
                            [
                                al_bool((5 in m)),
                                al_bool((7 in m)),
                                al_bool((8 in m)),
                                al_bool((10 in m)),
                                al_bool((15 in m)),
                                al_bool((16 in m)),
                                al_bool((17 in m))
                            ]
                    )(xa_be_x64_leaf_min_reach(v, xa_be_leaf_mir_labels(v, 0, 0, {}), 5, 17))
            )(xa_air_list_to_vec(xa_be_leaf_st_r5_a(None))),
            [True, True, True, True, True, None, None]
        ]
    ]

# Neon R4-H1 fixtures (synthetic final MIR for the full checked driver): Neon's probe A, the AIR divisor in rdx, its
# guard's INT64_MIN compare and `jne ok` first, `mid` on the `jne` fallthrough, then a zero test of rdx and its copy into
# r11 ahead of the `cmp r11, -1; jne ok` half; and a loop whose overflow path jumps back to a top `redef` of rdx ahead
# of the same copy.
def xa_be_leaf_st_r5_a(mid):
    return xa_append_fast(
        [
            [0, "f"],
            [1, 0, 7],
            [1, 11, 2],
            [28, 11, 11],
            [5, "e", ".Lleaf_bail_t"],
            [4, 2, -9223372036854775808],
            [22, 0, 2],
            [5, "ne", ".Lok"]
        ],
        xa_append_fast(
            mid,
            [
                [28, 2, 2],
                [5, "e", ".Lleaf_bail_t"],
                [1, 11, 2],
                [10, 11, -1],
                [5, "ne", ".Lok"],
                [4, 0, -9223372036854775808],
                [7, ".Ldn"],
                [0, ".Lok"],
                [52],
                [66, 11, [sym("xa-div"), "q", cons(sym("gpr"), 7), cons(sym("gpr"), 2)]],
                [0, ".Ldn"],
                [21]
            ]
        )
    )

def xa_be_leaf_st_r5_loop(redef):
    return [
        [0, "f"],
        [0, ".Ltop"],
        redef,
        [28, 2, 2],
        [5, "e", ".Lleaf_bail_t"],
        [1, 0, 7],
        [1, 11, 2],
        [10, 11, -1],
        [5, "ne", ".Lok"],
        [4, 2, -9223372036854775808],
        [22, 0, 2],
        [5, "ne", ".Lok"],
        [4, 0, -9223372036854775808],
        [7, ".Ltop"],
        [0, ".Lok"],
        [52],
        [66, 11, [sym("xa-div"), "q", cons(sym("gpr"), 7), cons(sym("gpr"), 2)]],
        [21]
    ]

# Sol R3-H1 fixtures (synthetic final MIR for the full checked driver; entry label "f", c-sym "t"): the AIR dividend in
# rdx and the divisor in rsi, zero-tested, copied into r11 and rax, then `pre` before the division's own `xor edx, edx`
# and the unsigned `div r11`; resp. the selector's signed INT64_MIN / -1 guard with `pre` before it and `mid` right after
# its `mov rdx, INT64_MIN`.
def xa_be_leaf_st_r4_udiv(pre):
    return xa_append_fast(
        [[0, "f"], [28, 6, 6], [5, "e", ".Lleaf_bail_t"], [1, 11, 6], [1, 0, 2]],
        xa_append_fast(
            pre,
            [[163, 2, 2], [65, 11, [sym("xa-div"), "q", cons(sym("gpr"), 2), cons(sym("gpr"), 6)]], [21]]
        )
    )

def xa_be_leaf_st_r4_sdiv(pre, mid):
    return xa_append_fast(
        [[0, "f"], [28, 6, 6], [5, "e", ".Lleaf_bail_t"], [1, 11, 6], [1, 0, 2]],
        xa_append_fast(
            pre,
            xa_append_fast(
                [[10, 11, -1], [5, "ne", ".Lok"], [4, 2, -9223372036854775808]],
                xa_append_fast(
                    mid,
                    [
                        [22, 0, 2],
                        [5, "ne", ".Lok"],
                        [4, 0, -9223372036854775808],
                        [7, ".Ldn"],
                        [0, ".Lok"],
                        [52],
                        [66, 11, [sym("xa-div"), "q", cons(sym("gpr"), 2), cons(sym("gpr"), 6)]],
                        [0, ".Ldn"],
                        [21]
                    ]
                )
            )
        )
    )

# Tier of the full checked x86-64 clone driver on synthetic final MIR ir (register-only volatile SysV target, tagged
# entry registers rsi and rdi) under the per-division witness table wits: 1 or 2 when accepted with every division tag
# stripped, 0 when declined, -1 when a tag survives.
def xa_be_leaf_st_x64_drv(ir, wits):
    r = xa_be_x64_leaf_u_clone_checked(ir, "f", "t", [6, 7], None, None, None, None, wits)
    if (r is None):
        return 0
    elif al_truthy(xa_be_leaf_st_tagged_p(r[0])):
        return -1
    else:
        return r[1]

def xa_be_leaf_st_tagged_p(xs):
    if (xs is None):
        return None
    elif (pairp(head(xs)) and al_truthy(xa_be_leaf_div_tag_p(xa_be_leaf_last(head(xs))))):
        return True
    else:
        return xa_be_leaf_st_tagged_p(tail(xs))

# Body xs with every division identity tag (and every `tq` placeholder) replaced by tag.
def xa_be_leaf_st_subst_tag(xs, tag):
    return xa_be_leaf_st_subst_tag_acc(xs, tag, None)

def xa_be_leaf_st_subst_tag_acc(xs, tag, acc):
    if (xs is None):
        return reverse(acc)
    elif (pairp(head(xs)) and
        al_truthy((
            lambda z:
                (True if al_eq(z, sym("tq")) else xa_be_leaf_div_tag_p(z))
        )(xa_be_leaf_last(head(xs))))):
        return xa_be_leaf_st_subst_tag_acc(tail(xs), tag, cons(xa_append_fast(xa_be_leaf_butlast(head(xs)), [tag]), acc))
    else:
        return xa_be_leaf_st_subst_tag_acc(tail(xs), tag, cons(head(xs), acc))

def xa_be_leaf_st_div_cases():
    tq = [sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("gpr"), 6)]
    return [
        [
            "x64-w2-unsigned-ok",
            xa_be_leaf_st_x64_div([
                [0, ".L0"],
                [28, 6, 6],
                [5, "e", ".Lb"],
                [1, 11, 6],
                [163, 2, 2],
                [65, 11, [sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("gpr"), 6)]],
                [21]
            ]),
            True
        ],
        [
            "x64-w2-zf-producer-sar",
            xa_be_leaf_st_x64_div([
                [0, ".L0"],
                [36, 6, 3],
                [5, "e", ".Lb"],
                [1, 11, 6],
                [163, 2, 2],
                [65, 11, [sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("gpr"), 6)]],
                [21]
            ]),
            True
        ],
        [
            "x64-w2-sar-link-ok",
            xa_be_x64_leaf_div_ok_p(
                [
                    [0, ".L0"],
                    [28, 6, 6],
                    [5, "e", ".Lb"],
                    [1, 1, 6],
                    [36, 1, 3],
                    [1, 11, 1],
                    [163, 2, 2],
                    [65, 11, [sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("gpr"), 1)]],
                    [21]
                ],
                [cons("q", cons(sym("w2"), True))],
                [6]
            ),
            True
        ],
        [
            "x64-divisor-rewritten",
            xa_be_leaf_st_x64_div(xa_be_leaf_st_subst_tag([
                [0, ".L0"],
                [28, 6, 6],
                [5, "e", ".Lb"],
                [11, 6, 1],
                [1, 11, 6],
                [163, 2, 2],
                [65, 11, sym("tq")],
                [21]
            ], tq)),
            None
        ],
        [
            "x64-flag-clobber-add",
            xa_be_leaf_st_x64_div(xa_be_leaf_st_subst_tag([
                [0, ".L0"],
                [28, 6, 6],
                [23, 8, 9],
                [5, "e", ".Lb"],
                [1, 11, 6],
                [163, 2, 2],
                [65, 11, sym("tq")],
                [21]
            ], tq)),
            None
        ],
        [
            "x64-flag-clobber-shl-cl",
            xa_be_leaf_st_x64_div(xa_be_leaf_st_subst_tag([
                [0, ".L0"],
                [28, 6, 6],
                [57, 8],
                [5, "e", ".Lb"],
                [1, 11, 6],
                [163, 2, 2],
                [65, 11, sym("tq")],
                [21]
            ], tq)),
            None
        ],
        [
            "x64-flag-clobber-unknown",
            xa_be_leaf_st_x64_div(xa_be_leaf_st_subst_tag([
                [0, ".L0"],
                [28, 6, 6],
                [999, 8],
                [5, "e", ".Lb"],
                [1, 11, 6],
                [163, 2, 2],
                [65, 11, sym("tq")],
                [21]
            ], tq)),
            None
        ],
        [
            "x64-label-between-test-and-je",
            xa_be_leaf_st_x64_div(xa_be_leaf_st_subst_tag([
                [0, ".L0"],
                [28, 6, 6],
                [0, ".Lm"],
                [5, "e", ".Lb"],
                [1, 11, 6],
                [163, 2, 2],
                [65, 11, sym("tq")],
                [21],
                [0, ".Lz"],
                [10, 6, 1],
                [7, ".Lm"]
            ], tq)),
            None
        ],
        [
            "x64-zf-producer-imul",
            xa_be_leaf_st_x64_div(xa_be_leaf_st_subst_tag([[0, ".L0"], [37, 6, 6], [5, "e", ".Lb"], [1, 11, 6], [163, 2, 2], [65, 11, sym("tq")], [21]], tq)),
            None
        ],
        [
            "x64-zf-producer-shift-0",
            xa_be_leaf_st_x64_div(xa_be_leaf_st_subst_tag([[0, ".L0"], [34, 6, 64], [5, "e", ".Lb"], [1, 11, 6], [163, 2, 2], [65, 11, sym("tq")], [21]], tq)),
            None
        ],
        [
            "x64-test-other-reg",
            xa_be_leaf_st_x64_div(xa_be_leaf_st_subst_tag([[0, ".L0"], [28, 7, 7], [5, "e", ".Lb"], [1, 11, 6], [163, 2, 2], [65, 11, sym("tq")], [21]], tq)),
            None
        ],
        [
            "x64-jne-polarity",
            xa_be_leaf_st_x64_div(xa_be_leaf_st_subst_tag([[0, ".L0"], [28, 6, 6], [5, "ne", ".Lb"], [1, 11, 6], [163, 2, 2], [65, 11, sym("tq")], [21]], tq)),
            None
        ],
        [
            "x64-w1-nonzero",
            xa_be_leaf_st_x64_w1([
                [0, ".L0"],
                [4, 11, 7],
                [163, 2, 2],
                [65, 11, [sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("imm"), 7)]],
                [21]
            ], 7),
            True
        ],
        [
            "x64-w1-zero",
            xa_be_leaf_st_x64_w1([
                [0, ".L0"],
                [4, 11, 0],
                [163, 2, 2],
                [65, 11, [sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("imm"), 0)]],
                [21]
            ], 0),
            None
        ],
        [
            "x64-w1-2^64-normalizes-to-0",
            xa_be_leaf_st_x64_w1([
                [0, ".L0"],
                [4, 11, 18446744073709551616],
                [163, 2, 2],
                [65, 11, [sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("imm"), 0)]],
                [21]
            ], 7),
            None
        ],
        [
            "x64-w2-constant-divisor-rejected",
            xa_be_leaf_st_x64_div([
                [0, ".L0"],
                [4, 11, 7],
                [163, 2, 2],
                [65, 11, [sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("imm"), 7)]],
                [21]
            ]),
            None
        ],
        [
            "x64-unsigned-no-rdx-zero",
            xa_be_leaf_st_x64_w1([
                [0, ".L0"],
                [4, 11, 7],
                [65, 11, [sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("imm"), 7)]],
                [21]
            ], 7),
            None
        ],
        [
            "x64-unsigned-rdx-rewritten",
            xa_be_leaf_st_x64_w1([
                [0, ".L0"],
                [4, 11, 7],
                [163, 2, 2],
                [4, 2, 5],
                [65, 11, [sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("imm"), 7)]],
                [21]
            ], 7),
            None
        ],
        [
            "x64-div-r32-rejected",
            xa_be_leaf_st_x64_w1([
                [0, ".L0"],
                [4, 11, 7],
                [163, 2, 2],
                [238, 11, [sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("imm"), 7)]],
                [21]
            ], 7),
            None
        ],
        ["x64-signed-guard-ok", xa_be_leaf_st_x64_div(xa_be_leaf_st_sdiv_body(None)), True],
        [
            "x64-signed-write-after-cqo",
            xa_be_leaf_st_x64_w1([
                [0, ".L0"],
                [4, 11, 7],
                [4, 0, 5],
                [52],
                [4, 2, 0],
                [66, 11, [sym("xa-div"), "q", cons(sym("imm"), 5), cons(sym("imm"), 7)]],
                [21]
            ], 7),
            None
        ],
        [
            "x64-signed-const-dividend",
            xa_be_leaf_st_x64_w1([
                [0, ".L0"],
                [4, 11, 7],
                [4, 0, 5],
                [52],
                [66, 11, [sym("xa-div"), "q", cons(sym("imm"), 5), cons(sym("imm"), 7)]],
                [21]
            ], 7),
            True
        ],
        [
            "x64-signed-const-int64-min",
            xa_be_leaf_st_x64_w1([
                [0, ".L0"],
                [4, 11, 7],
                [4, 0, -9223372036854775808],
                [52],
                [66, 11, [sym("xa-div"), "q", cons(sym("imm"), 9223372036854775808), cons(sym("imm"), 7)]],
                [21]
            ], 7),
            None
        ],
        [
            "x64-signed-extra-jump-into-ok",
            xa_be_leaf_st_x64_div(cons(
                [0, ".Lpre"],
                cons([28, 6, 6], cons([5, "e", ".Lb"], cons([5, "s", ".Lok"], tail(xa_be_leaf_st_sdiv_body(None)))))
            )),
            None
        ],
        [
            "x64-signed-guard-other-divisor",
            xa_be_leaf_st_x64_div([
                [0, ".L0"],
                [28, 6, 6],
                [5, "e", ".Lb"],
                [1, 11, 6],
                [1, 0, 7],
                [10, 1, -1],
                [5, "ne", ".Lok"],
                [4, 2, -9223372036854775808],
                [22, 0, 2],
                [5, "ne", ".Lok"],
                [4, 0, -9223372036854775808],
                [7, ".Ldn"],
                [0, ".Lok"],
                [52],
                [66, 11, [sym("xa-div"), "q", cons(sym("gpr"), 7), cons(sym("gpr"), 6)]],
                [0, ".Ldn"],
                [21]
            ]),
            None
        ],
        [
            "x64-signed-rmin-rewritten",
            xa_be_leaf_st_x64_div([
                [0, ".L0"],
                [28, 6, 6],
                [5, "e", ".Lb"],
                [1, 11, 6],
                [1, 0, 7],
                [10, 11, -1],
                [5, "ne", ".Lok"],
                [4, 2, -9223372036854775808],
                [11, 2, 1],
                [22, 0, 2],
                [5, "ne", ".Lok"],
                [4, 0, -9223372036854775808],
                [7, ".Ldn"],
                [0, ".Lok"],
                [52],
                [66, 11, [sym("xa-div"), "q", cons(sym("gpr"), 7), cons(sym("gpr"), 6)]],
                [0, ".Ldn"],
                [21]
            ]),
            None
        ],
        [
            "a64-cbz-witness",
            xa_be_leaf_st_a64_div([
                [sym("lbl"), ".L0"],
                [sym("cbz"), 1, ".Lb"],
                [sym("sdiv"), 0, 0, 1, [sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("gpr"), 1)]],
                [sym("ret")]
            ]),
            True
        ],
        [
            "a64-cmp-beq-witness",
            xa_be_leaf_st_a64_div([
                [sym("lbl"), ".L0"],
                [sym("cmp-i"), 1, 0],
                [sym("bcond"), "eq", ".Lb"],
                [sym("udiv"), 0, 0, 1, [sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("gpr"), 1)]],
                [sym("ret")]
            ]),
            True
        ],
        [
            "a64-cbnz-taken-witness",
            xa_be_leaf_st_a64_div([
                [sym("lbl"), ".L0"],
                [sym("cbnz"), 1, ".L1"],
                [sym("b"), ".Lb"],
                [sym("lbl"), ".L1"],
                [sym("sdiv"), 0, 0, 1, [sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("gpr"), 1)]],
                [sym("ret")]
            ]),
            True
        ],
        [
            "a64-cbnz-fallthrough",
            xa_be_leaf_st_a64_div([
                [sym("lbl"), ".L0"],
                [sym("cbnz"), 1, ".Lb"],
                [sym("sdiv"), 0, 0, 1, [sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("gpr"), 1)]],
                [sym("ret")]
            ]),
            None
        ],
        [
            "a64-divisor-rewritten-after-cbz",
            xa_be_leaf_st_a64_div([
                [sym("lbl"), ".L0"],
                [sym("cbz"), 1, ".Lb"],
                [sym("add-i"), 1, 1, 1],
                [sym("sdiv"), 0, 0, 1, [sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("gpr"), 1)]],
                [sym("ret")]
            ]),
            None
        ],
        [
            "a64-flag-clobber-adds",
            xa_be_leaf_st_a64_div([
                [sym("lbl"), ".L0"],
                [sym("cmp-i"), 1, 0],
                [sym("adds-r"), 2, 2, 3],
                [sym("bcond"), "eq", ".Lb"],
                [sym("udiv"), 0, 0, 1, [sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("gpr"), 1)]],
                [sym("ret")]
            ]),
            None
        ],
        [
            "a64-flag-clobber-tst-bm",
            xa_be_leaf_st_a64_div([
                [sym("lbl"), ".L0"],
                [sym("cmp-i"), 1, 0],
                [sym("tst-bm"), 2, 0, 7],
                [sym("bcond"), "eq", ".Lb"],
                [sym("udiv"), 0, 0, 1, [sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("gpr"), 1)]],
                [sym("ret")]
            ]),
            None
        ],
        [
            "a64-w1-movz",
            xa_be_leaf_st_a64_w1([
                [sym("lbl"), ".L0"],
                [sym("movz"), 1, 7, 0],
                [sym("udiv"), 0, 0, 1, [sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("imm"), 7)]],
                [sym("ret")]
            ], 7),
            True
        ],
        [
            "a64-w1-movz-zero",
            xa_be_leaf_st_a64_w1([
                [sym("lbl"), ".L0"],
                [sym("movz"), 1, 0, 0],
                [sym("udiv"), 0, 0, 1, [sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("imm"), 0)]],
                [sym("ret")]
            ], 7),
            None
        ],
        [
            "a64-w2-constant-divisor-rejected",
            xa_be_leaf_st_a64_div([
                [sym("lbl"), ".L0"],
                [sym("movz"), 1, 7, 0],
                [sym("udiv"), 0, 0, 1, [sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("imm"), 7)]],
                [sym("ret")]
            ]),
            None
        ],
        [
            "a64-no-witness",
            xa_be_leaf_st_a64_div([
                [sym("lbl"), ".L0"],
                [sym("udiv"), 0, 0, 1, [sym("xa-div"), "q", cons(sym("gpr"), 0), cons(sym("gpr"), 1)]],
                [sym("ret")]
            ]),
            None
        ]
    ]

def xa_be_leaf_st_misc_cases():
    ops = [[sym("push-nonvol"), 2, 3], [sym("push-nonvol"), 1, 5]]
    d = xa_be_x64_leaf_mk_desc("sysv", [3, 12], None, None, 16)
    good = xa_be_x64_leaf_fast_body("k", [[0, ".Lleaf_k"], [1, 0, 7], [21]], d, 1, None)
    bad = xa_append_fast(
        xa_be_leaf_st_take(good, 6),
        [[1, 0, 7], [11, 4, 16], [19, 3], [19, 12], [19, 5], [21]]
    )
    ta = xa_be_leaf_iv_top()
    za = xa_be_leaf_iv_norm(0, 800, 0, 800, True)
    return [
        [
            "seh-leaf-alloc-no-fpreg",
            xa_obj_x64_leaf_unw_close("xa_lf_fast_k", [12, 4, 24], ops, 2, 6, 1),
            cons(6, cons([sym("alloc"), 6, 24], ops))
        ],
        [
            "seh-non-leaf-fpreg",
            head(head(tail(xa_obj_x64_leaf_unw_close("f", [12, 4, 24], ops, 2, 6, 1)))),
            sym("set-fpreg")
        ],
        [
            "seh-leaf-with-push-imm-fpreg",
            head(head(tail(xa_obj_x64_leaf_unw_close("xa_lf_fast_k", [12, 4, 24], cons([sym("alloc"), 3, 8], ops), 3, 7, 2)))),
            sym("set-fpreg")
        ],
        [
            "seh-leaf-n0-fpreg",
            head(head(tail(xa_obj_x64_leaf_unw_close("xa_lf_fast_k", [1, 0, 7], ops, 2, 5, 1)))),
            sym("set-fpreg")
        ],
        [
            "shl-var-count-keeps-z",
            xa_be_leaf_iv_z(xa_be_leaf_iv_shift("l.shl", za, [sym("var"), "n"])),
            True
        ],
        [
            "shl-var-count-non-z-top",
            xa_be_leaf_iv_top_p(xa_be_leaf_iv_shift("l.shl", ta, [sym("var"), "n"])),
            True
        ],
        ["shl-imm-1-keeps-z", xa_be_leaf_iv_z(xa_be_leaf_iv_shift("l.shl", za, [sym("imm-i"), 1])), True],
        ["shl-imm-64-no-z", xa_be_leaf_iv_z(xa_be_leaf_iv_shift("l.shl", za, [sym("imm-i"), 64])), None],
        ["final-ok-good", xa_be_x64_leaf_final_ok_p(good, d, 1, "k"), True],
        ["final-ok-wrong-pop-order", xa_be_x64_leaf_final_ok_p(bad, d, 1, "k"), None],
        [
            "final-ok-instr-after-pop",
            xa_be_x64_leaf_final_ok_p(
                xa_append_fast(xa_be_leaf_st_take(good, 9), [[1, 0, 7], [19, 5], [21]]),
                d,
                1,
                "k"
            ),
            None
        ],
        ["final-ok-tier2-without-stub", xa_be_x64_leaf_final_ok_p(good, d, 2, "k"), None],
        [
            "md-decode-trunc-28",
            xa_be_leaf_md_decode(bytes_concat([bytes_u32(1), bytes_u32(1), xa_dw_zeros(28)])),
            None
        ],
        [
            "md-decode-trunc-29",
            xa_be_leaf_md_decode(bytes_concat([bytes_u32(1), bytes_u32(1), xa_dw_zeros(29)])),
            None
        ],
        [
            "md-decode-trunc-name",
            xa_be_leaf_md_decode(bytes_concat([bytes_u32(1), bytes_u32(1), xa_dw_zeros(28), bytes_byte(50), bytes_byte(0)])),
            None
        ],
        [
            "md-decode-trunc-epi-hdr",
            xa_be_leaf_md_decode(bytes_concat([bytes_u32(1), bytes_u32(1), xa_dw_zeros(27), bytes_byte(1), bytes_byte(0), bytes_byte(0)])),
            None
        ],
        [
            "md-decode-trunc-epi-ends",
            xa_be_leaf_md_decode(
                bytes_concat(
                    [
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

# The first n elements of xs.
def xa_be_leaf_st_take(xs, n):
    return xa_be_leaf_st_take_acc(xs, n, None)

def xa_be_leaf_st_take_acc(xs, n, acc):
    if ((xs is None) or (n <= 0)):
        return reverse(acc)
    else:
        return xa_be_leaf_st_take_acc(tail(xs), al_wrap((n - 1)), cons(head(xs), acc))

# Sol R1 C4: the complete fast body after frame expansion holds at most 2048 MIR instructions (labels excluded), on
# x86-64 and AArch64 alike: a frameless Tier-1 body of exactly 2048 instructions passes, one of 2049 declines.
def xa_be_leaf_st_rep(x, n, acc):
    if (n <= 0):
        return acc
    else:
        return xa_be_leaf_st_rep(x, al_wrap((n - 1)), cons(x, acc))

def xa_be_leaf_st_cap_cases():
    dx = xa_be_leaf_frameless_desc("x86-64", "sysv")
    da = xa_be_leaf_frameless_desc("aarch64", "aapcs64")
    return [
        [
            "r2-x64-mir-cap-2048-accepted",
            xa_be_x64_leaf_final_ok_p(
                cons([0, "xa_lf_fast_f"], xa_be_leaf_st_rep([1, 0, 0], 2047, [[21]])),
                dx,
                1,
                "f"
            ),
            True
        ],
        [
            "r2-x64-mir-cap-2049-declines",
            xa_be_x64_leaf_final_ok_p(
                cons([0, "xa_lf_fast_f"], xa_be_leaf_st_rep([1, 0, 0], 2048, [[21]])),
                dx,
                1,
                "f"
            ),
            None
        ],
        [
            "r2-a64-mir-cap-2048-accepted",
            xa_be_a64_leaf_final_ok_p(
                cons([sym("lbl"), "xa_lf_fast_f"], xa_be_leaf_st_rep([sym("mov-rr"), 0, 0], 2047, [[sym("ret")]])),
                da,
                1,
                "f"
            ),
            True
        ],
        [
            "r2-a64-mir-cap-2049-declines",
            xa_be_a64_leaf_final_ok_p(
                cons([sym("lbl"), "xa_lf_fast_f"], xa_be_leaf_st_rep([sym("mov-rr"), 0, 0], 2048, [[sym("ret")]])),
                da,
                1,
                "f"
            ),
            None
        ],
        [
            "r2-mir-cap-labels-excluded",
            xa_be_leaf_mir_cap_ok_p(cons([0, "a"], cons([0, "b"], xa_be_leaf_st_rep([1, 0, 0], 2048, None))), 0),
            True
        ]
    ]

# Item 4: x86-64 constant spill store op 142 `(142 5 off imm32)` positive and negative checks.
def xa_be_leaf_st_spill142_cases():
    mo = [True, -32, 0]
    rm = xa_be_x64_leaf_rmask(None, None)
    ok = [142, 5, -16, 704]
    bad_pos = [142, 5, 16, 704]
    bad_align = [142, 5, -12, 704]
    bad_oob = [142, 5, -40, 704]
    stk_ok = xa_be_leaf_x64_stk_at([ok], 0, None, -32, 0, None, {})
    stk_pos = xa_be_leaf_x64_stk_at([bad_pos], 0, None, -32, 0, None, {})
    stk_align = xa_be_leaf_x64_stk_at([bad_align], 0, None, -32, 0, None, {})
    stk_oob = xa_be_leaf_x64_stk_at([bad_oob], 0, None, -32, 0, None, {})
    return [
        ["spill142-spill-p-ok", xa_be_x64_leaf_spill_p(ok, mo), True],
        ["spill142-mir-regs-ok", xa_be_x64_leaf_mir_regs(ok, {}, rm, None, mo), 0],
        ["spill142-pre-ins-ok", xa_be_x64_leaf_pre_ins_ex_p(ok, -32, 0), True],
        ["spill142-stk-at-ok", stk_ok, 0],
        ["spill142-remap-spills", xa_be_x64_leaf_remap_spills([ok], -16, None), [[142, 5, -32, 704]]],
        ["spill142-min-neg-rbp", xa_be_x64_leaf_min_neg_rbp([ok], 0), -16],
        ["spill142-uses-rbp-off", xa_be_x64_leaf_uses_rbp_off_p([ok], -16), True],
        ["spill142-rejects-pos-slot", xa_be_x64_leaf_spill_p(bad_pos, mo), None],
        ["spill142-rejects-misaligned", xa_be_x64_leaf_spill_p(bad_align, mo), None],
        ["spill142-rejects-oob", xa_be_x64_leaf_spill_p(bad_oob, mo), None],
        ["spill142-stk-rejects-pos", stk_pos, sym("bad")],
        ["spill142-stk-rejects-align", stk_align, sym("bad")],
        ["spill142-stk-rejects-oob", stk_oob, sym("bad")]
    ]

# Part B backend self-test entry: "OK <n>" or raises.
def xa_be_leaf_backend_selftest():
    n = xa_be_leaf_st_loop(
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
    )
    return ("OK " + str(n))

