# [Alien pure view (python) | 61 fns, 0 structs | 3 effectful]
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
def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count
    return 0 if v is None else (len(v.encode("utf-8", "surrogateescape")) if isinstance(v, str) else len(v))
def al_sub(s, i, j):  # sub: byte-string slice; bytes that are not valid UTF-8 are kept as surrogate escapes
    if not isinstance(s, str): return s[i:j]
    return s.encode("utf-8", "surrogateescape")[i:j].decode("utf-8", "surrogateescape")
def al_vec_ref(v, i): return v[i]  # negative i counts from the end; out of range is an error
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Re-run the post-emission IR checker across every compiled function in a selftest module.
def xa_be_x64_check_all_fns_ir(fn_irs, fns):
    if (fn_irs is None):
        return True
    else:
        f = head(fns)
        counted = (None if (not (xa_air_fn_attrs(f) is None)) else None)
        noguard_p = xa_air_v_has_attr_p(xa_air_fn_attrs(f), "noguard")
        ir = head(fn_irs)
        has_push_i = xa_be_x64_ir_has_pushi_p(ir)
        c = xa_be_x64_check_ir_opts(ir, has_push_i, 0, noguard_p)
        if al_truthy(head(c)):
            return xa_be_x64_check_all_fns_ir(tail(fn_irs), tail(fns))
        else:
            return None

# Selftest helper: check whether an IR list emits a counted-frame `push imm` (opcode 20).
def xa_be_x64_ir_has_pushi_p(ir):
    if (ir is None):
        return None
    elif (pairp(head(ir)) and al_num_eq(head(head(ir)), 20)):
        return True
    else:
        return xa_be_x64_ir_has_pushi_p(tail(ir))

# Selftest helper: check whether an IR list contains any instruction with the given opcode number.
def xa_be_x64_ir_has_op_p(ir, op):
    if (ir is None):
        return None
    elif (pairp(head(ir)) and al_num_eq(head(head(ir)), op)):
        return True
    else:
        return xa_be_x64_ir_has_op_p(tail(ir), op)

# Selftest helper: check whether an IR list contains an instruction matching an exact tuple.
def xa_be_x64_ir_has_exact_op_p(ir, pat):
    if (ir is None):
        return None
    elif al_equal(head(ir), pat):
        return True
    else:
        return xa_be_x64_ir_has_exact_op_p(tail(ir), pat)

# Selftest helper: return the 0-based index of the first IR instruction matching `pat`, or -1 if absent.
def xa_be_x64_ir_index_exact(ir, pat, idx):
    if (ir is None):
        return -1
    elif al_equal(head(ir), pat):
        return idx
    else:
        return xa_be_x64_ir_index_exact(tail(ir), pat, al_wrap((idx + 1)))

# Selftest helper: verify that an IR list copies closure-self out of entry register r10 (id 10).
def xa_be_x64_ir_has_r10_copy_p(ir):
    if (ir is None):
        return None
    elif (pairp(head(ir)) and
        al_truthy((
            lambda ins:
                (
                    (al_bool(al_num_eq(head(ins), 1)) and al_bool(al_num_eq(nth(2, ins), 10))) or
                    (al_bool(al_num_eq(head(ins), 3)) and al_bool(al_num_eq(nth(3, ins), 10)))
                )
        )(head(ir)))):
        return True
    else:
        return xa_be_x64_ir_has_r10_copy_p(tail(ir))

# Selftest helper: check whether an IR list references a given RIP-relative symbol label.
def xa_be_x64_ir_has_lbl_ref_p(ir, lbl):
    if (ir is None):
        return None
    elif (pairp(head(ir)) and
        al_truthy((
            lambda ins:
                (
                    (
                        (al_bool(al_num_eq(head(ins), 16)) or al_bool(al_num_eq(head(ins), 15))) and
                        al_equal(nth(2, ins), lbl)
                    ) or
                    (al_bool(al_num_eq(head(ins), 17)) and al_equal(nth(1, ins), lbl))
                )
        )(head(ir)))):
        return True
    else:
        return xa_be_x64_ir_has_lbl_ref_p(tail(ir), lbl)

# Selftest helper: check whether an IR list defines a given assembly label (opcode 0).
def xa_be_x64_ir_has_lbl_def_p(ir, lbl):
    if (ir is None):
        return None
    elif (pairp(head(ir)) and al_num_eq(head(head(ir)), 0) and al_equal(nth(1, head(ir)), lbl)):
        return True
    else:
        return xa_be_x64_ir_has_lbl_def_p(tail(ir), lbl)

# Selftest helper: check whether an IR list moves from or into a specific GPR id (e.g. hp=r12, hl=r13).
# Selftest helper: check whether an IR list references a specific GPR id in a mov/load/store/lea/alu op.
def xa_be_x64_ir_has_mov_reg_p(ir, reg):
    if (ir is None):
        return None
    elif (pairp(head(ir)) and
        al_truthy((
            lambda ins:
                (
                    lambda op:
                        (
                            (
                                al_bool(al_num_eq(op, 1)) and
                                (al_bool(al_num_eq(nth(1, ins), reg)) or al_bool(al_num_eq(nth(2, ins), reg)))
                            ) or
                            (
                                (
                                    al_bool(al_num_eq(op, 2)) and
                                    (al_bool(al_num_eq(nth(1, ins), reg)) or al_bool(al_num_eq(nth(2, ins), reg)))
                                ) or
                                (
                                    (al_bool(al_num_eq(op, 3)) and al_bool(al_num_eq(nth(3, ins), reg))) or
                                    (
                                        (al_bool(al_num_eq(op, 14)) and al_bool(al_num_eq(nth(2, ins), reg))) or
                                        (
                                            (
                                                al_bool(al_num_eq(op, 148)) and
                                                (al_bool(al_num_eq(nth(2, ins), reg)) or al_bool(al_num_eq(nth(3, ins), reg)))
                                            ) or
                                            (
                                                (al_bool(al_num_eq(op, 23)) or al_bool(al_num_eq(op, 24))) and
                                                (al_bool(al_num_eq(nth(1, ins), reg)) or al_bool(al_num_eq(nth(2, ins), reg)))
                                            )
                                        )
                                    )
                                )
                            )
                        )
                )(head(ins))
        )(head(ir)))):
        return True
    else:
        return xa_be_x64_ir_has_mov_reg_p(tail(ir), reg)

# Selftest helper: check whether an IR list reads a specific GPR id as a move/store source.
def xa_be_x64_ir_has_src_reg_p(ir, reg):
    if (ir is None):
        return None
    elif (pairp(head(ir)) and
        al_truthy((
            lambda ins:
                (
                    lambda op:
                        (
                            (al_bool(al_num_eq(op, 1)) and al_bool(al_num_eq(nth(2, ins), reg))) or
                            (al_bool(al_num_eq(op, 3)) and al_bool(al_num_eq(nth(3, ins), reg)))
                        )
                )(head(ins))
        )(head(ir)))):
        return True
    else:
        return xa_be_x64_ir_has_src_reg_p(tail(ir), reg)

# Selftest helper: count occurrences of a specific numeric opcode in an IR list.
def xa_be_x64_ir_count_op(ir, op, acc):
    if (ir is None):
        return acc
    elif (pairp(head(ir)) and al_num_eq(head(head(ir)), op)):
        return xa_be_x64_ir_count_op(tail(ir), op, al_wrap((acc + 1)))
    else:
        return xa_be_x64_ir_count_op(tail(ir), op, acc)

# Verify tailcall frame-retention and safepoint invariants across fixture functions for x64 or a64.
def xa_be_x64_tail_frame_test_loop(fns, target, a64_p, fast_p):
    if (fns is None):
        return True
    else:
        f = head(fns)
        name = xa_air_fn_name(f)
        retains = (
            al_equal(name, "closure_zero") or
            (al_equal(name, "variadic_zero") or al_equal(name, "variadic_one"))
        )
        counted = (retains if al_truthy(retains) else al_equal(name, "normal_call"))
        pr = (xa_be_a64_build_mir(f, target) if al_truthy(a64_p) else xa_be_x64_build_mir(f, target))
        mfn = nth(0, pr)
        minsts = xa_air_ra_mblk_minsts(xa_air_ra_mfn_blks(mfn)[0])
        flags = xa_air_ra_minst_flags(al_vec_ref(minsts, al_wrap((al_len(minsts) - 1))))
        ra = (xa_air_ra_allocate_fast(mfn, target) if al_truthy(fast_p) else xa_air_ra_allocate(mfn, target))
        fr = (
            xa_be_a64_build_frame(f, mfn, ra, nth(2, pr))
            if al_truthy(a64_p)
            else xa_be_x64_build_frame(f, mfn, ra, nth(2, pr))
        )
        fr_counted = (xa_be_a64_fr_counted_p(fr) if al_truthy(a64_p) else xa_be_x64_fr_counted_p(fr))
        stage = (xa_be_a64_fr_max_stage(fr) if al_truthy(a64_p) else xa_be_x64_fr_max_stage(fr))
        raw_roots = (xa_be_a64_fr_saved_raw_offs(fr) if al_truthy(a64_p) else xa_be_x64_fr_saved_raw_offs(fr))
        if (al_equal(al_bool((not (xa_air_ra_mfn_has_safepoint(mfn) is None))), counted) and
            al_equal(al_bool((not (xa_air_ra_res_counted_p(ra) is None))), counted) and
            al_equal(al_bool((not (fr_counted is None))), counted) and
            al_truthy((
                al_bool(al_num_eq((flags & 3), 3))
                if al_truthy(retains)
                else al_bool(al_num_eq((flags & 1), 0))
            )) and
            al_num_eq(stage, (1 if al_equal(name, "variadic_one") else 0)) and
            ((not al_truthy(counted)) or (raw_roots is None)) and
            al_truthy(head(xa_air_ra_check_result(mfn, target, ra)))):
            return xa_be_x64_tail_frame_test_loop(tail(fns), target, a64_p, fast_p)
        else:
            raise RuntimeError(("tail frame layout mismatch in " + xa_air_ra_tgt_name(target) + " " + name))

# Selftest helper: dense switch arm text `(k (blk))` for keys lo..hi-1.
def xa_be_x64_jtbl_arms_text(k, hi, blk, acc):
    if (k >= hi):
        return string_join(reverse(acc), " ")
    else:
        return xa_be_x64_jtbl_arms_text(al_wrap((k + 1)), hi, blk, cons(("(" + (str(k) + (" (" + (blk + "))")))), acc))

# Selftest helper: true when an IR list compares some register against immediate `imm` (op 10).
def xa_be_x64_ir_has_cmp_imm_p(ir, imm):
    if (ir is None):
        return None
    elif (pairp(head(ir)) and al_num_eq(head(head(ir)), 10) and al_equal(nth(2, head(ir)), imm)):
        return True
    else:
        return xa_be_x64_ir_has_cmp_imm_p(tail(ir), imm)

# Edge-copy adjacency regression: a block param holding its source's register from their shared boundary must not be
# evicted by another interval starting there (it would touch that source in the same register). Compiles the
# triggering program through the checked AIR dump pipeline (post-RA checker on), which raises on an overlap.
# !caps: (!jit !io !try)
def xa_be_x64_adj_evict_selftest():
    src = "(def opaque (x n) (if (<= n 0) x (opaque x (- n 1))))\n              (def trigger (c a b)\n                (mv-let (p1 p2)\n                  (if c\n                    (let* ((x1 (opaque a 0)) (y1 (opaque b 0))) (values x1 y1))\n                    (let* ((x2 (opaque a 0)) (y2 (opaque b 0))) (values x2 y2)))\n                  (opaque p2 1) (opaque p2 2) (opaque p2 3) (opaque p2 4) (opaque p2 5)\n                  (opaque a 1) (opaque a 2) (opaque a 3) (opaque a 4) (opaque a 5)\n                  (opaque b 1) (opaque b 2) (opaque b 3) (opaque b 4) (opaque b 5)\n                  (opaque a 6) (opaque b 6)\n                  (if (null p1) 1 2)))\n              (print (list (trigger t 10 20) (trigger nil 30 40)))"
    return stringp(xa_dump_air_mir_sexp_core(xa_std_parse_lisp(src), None, None))

# Jump-table bounds regression: a masked switch index elides its bounds check only when the mask also clears the
# result type's sign bit (an i8 `l.and` with mask 128 is sign-extended negative and must keep `cmp idx, span`); an
# i64 index masked below the span drops it. Raises on failure.
def xa_be_x64_jtbl_mask_selftest():
    src = string_join(
        [
            "(air-module jtbl_mask (func sw_i8 ((a i8)) -> (i64) (block entry ((a i8))",
            "(= (x i8) (l.and a (i 128))) (switch x",
            xa_be_x64_jtbl_arms_text(0, 64, "b0", None),
            "(128 (b1)) (default (bd)))) (block b0 () (ret (i 10))) (block b1 () (ret (i 128)))",
            "(block bd () (ret (i 42)))) (func sw_i64 ((a i64)) -> (i64) (block entry ((a i64))",
            "(= (x i64) (l.and a (i 7))) (switch x",
            xa_be_x64_jtbl_arms_text(0, 8, "b0", None),
            "(default (bd)))) (block b0 () (ret (i 1))) (block bd () (ret (i 2)))))"
        ],
        " "
    )
    pr = xa_air_parse_str(src)
    res = (
        xa_be_x64_compile_mod(tail(pr), {}, xa_cmod_new(), None)
        if al_truthy(head(pr))
        else xa_air_err("jtbl fixture parse")
    )
    irs = (None if al_truthy(xa_air_err_p(res)) else nth(0, tail(res)))
    if (pairp(irs) and
        pairp(tail(irs)) and
        al_truthy(xa_be_x64_ir_has_op_p(head(irs), 60)) and
        al_truthy(xa_be_x64_ir_has_cmp_imm_p(head(irs), 129)) and
        al_truthy(xa_be_x64_ir_has_op_p(nth(1, irs), 60)) and
        (not al_truthy(xa_be_x64_ir_has_cmp_imm_p(nth(1, irs), 8)))):
        return True
    else:
        raise RuntimeError("x64 selftest: jump-table mask bounds check regression")

# Run tailcall frame-layout regression checks under both full and fast RA on x64 or a64.
def xa_be_x64_tail_frame_selftest(a64_p):
    src = "(air-module tail_frame\n             (func closure_zero ((c val)) -> (val)\n               (block entry ((c val)) (tailcall.clo c)))\n             (func variadic_zero () -> (val)\n               (block entry () (tailcall.rt (sym rt_b_vec))))\n             (func variadic_one ((v val)) -> (val)\n               (block entry ((v val)) (tailcall.rt (sym rt_b_vec) v)))\n             (func normal_call () -> (val)\n               (block entry ()\n                 (= (v val) (call.rt (sym rt_b_vec)))\n                 (ret v)))\n             (func fixed_jump ((v val)) -> (val)\n               (block entry ((v val)) (tailcall.rt (sym rt_b_car) v)))\n             (func user_jump () -> (val)\n               (block entry () (tailcall variadic_zero))))"
    parsed = xa_air_parse_str(src)
    fns = (
        xa_air_mod_funcs(tail(parsed))
        if al_truthy(head(parsed))
        else raise_err(("tail frame fixture: " + tail(parsed)))
    )
    target = (xa_air_ra_target_a64() if al_truthy(a64_p) else xa_air_ra_target_x64())
    return (
        xa_be_x64_tail_frame_test_loop(fns, target, a64_p, True)
        if al_truthy(xa_be_x64_tail_frame_test_loop(fns, target, a64_p, None))
        else None
    )

# Normal successor lists (xa-air-ra-mblk-norm-succs) of MIR blocks `blks` from index `i` down to 0, in block order.
def xa_be_x64_norm_succs_loop(blks, i, acc):
    if (i < 0):
        return acc
    else:
        return xa_be_x64_norm_succs_loop(blks, al_wrap((i - 1)), cons(xa_air_ra_mblk_norm_succs(al_vec_ref(blks, i)), acc))

# Arena-edge shape `m1` .. `m5` of xa-air-ra-arena-edge-air built by the x86-64 (`x64-`) or AArch64 (`a64-`) backend's
# own MIR builder, then allocated by linear scan or, under a leading `fast-`, the fast allocator. Each block must get
# the normal successors the AIR-to-MIR bridge derives (a lost normal edge would escape the arena region checks), so
# the allocator refuses m3 .. m5 naming the handler and the post-RA checker's `(ok errs)` accepts m1/m2.
def xa_be_x64_arena_edge_refusal(which):
    fast_p = (string_eq_at(which, 0, "fast-") if (al_len(which) > 5) else None)
    n0 = (al_sub(which, 5, al_len(which)) if al_truthy(fast_p) else which)
    a64_p = (string_eq_at(n0, 0, "a64-") if (al_len(n0) > 4) else None)
    x64_p = (string_eq_at(n0, 0, "x64-") if (al_len(n0) > 4) else None)
    _pok = (
        True
        if (al_truthy(a64_p) or al_truthy(x64_p))
        else raise_err(("be-arena-edge: expected an x64- or a64- shape, got " + which))
    )
    tgt = (xa_air_ra_target_a64() if al_truthy(a64_p) else xa_air_ra_target_x64())
    f = tail(xa_air_parse_func(head(xa_std_parse_lisp(xa_air_ra_arena_edge_air(al_sub(n0, 4, al_len(n0)))))))
    mfn = head((xa_be_a64_build_mir(f, tgt) if al_truthy(a64_p) else xa_be_x64_build_mir(f, tgt)))
    blks = xa_air_ra_mfn_blks(mfn)
    bblks = xa_air_ra_mfn_blks(xa_air_ra_from_air_fn(f, tgt))
    if al_equal(xa_be_x64_norm_succs_loop(blks, al_wrap((al_len(blks) - 1)), None), xa_be_x64_norm_succs_loop(bblks, al_wrap((al_len(bblks) - 1)), None)):
        return xa_air_ra_check_result(
            mfn,
            tgt,
            (xa_air_ra_allocate_fast(mfn, tgt) if al_truthy(fast_p) else xa_air_ra_allocate(mfn, tgt))
        )
    else:
        raise RuntimeError(("be-arena-edge: backend MIR normal successors differ from the AIR-to-MIR bridge for " + which))

# Selftest helper: collect the `jl` targets of every contiguous sandbox fuel tick (gs:[328] load, `sub 1`, store, `jl`).
def xa_be_x64_ir_fuel_tick_tgts(ir, acc):
    if (ir is None):
        return reverse(acc)
    elif (al_equal(head(ir), [70, 11, 328]) and
        al_equal(nth(1, ir), [12, 11, 1]) and
        al_equal(nth(2, ir), [71, 328, 11]) and
        pairp(nth(3, ir)) and
        al_num_eq(head(nth(3, ir)), 5) and
        al_equal(nth(1, nth(3, ir)), "l")):
        return xa_be_x64_ir_fuel_tick_tgts(tail(ir), cons(nth(2, nth(3, ir)), acc))
    else:
        return xa_be_x64_ir_fuel_tick_tgts(tail(ir), acc)

# Selftest helper: true iff `ir` defines label `lbl` immediately followed by `call rt_sandbox_fuel_err; pause`.
def xa_be_x64_ir_has_fuel_stub_p(ir, lbl):
    if (ir is None):
        return None
    elif (al_equal(head(ir), [0, lbl]) and
        al_equal(nth(1, ir), [9, "rt_sandbox_fuel_err"]) and
        al_equal(nth(2, ir), [75])):
        return True
    else:
        return xa_be_x64_ir_has_fuel_stub_p(tail(ir), lbl)

# Selftest helper: every loop-header tick target is a direct `rt_sandbox_fuel_err` (`cold-p` nil) or a local label
# whose cold stub CALLs it (`cold-p` t).
def xa_be_x64_fuel_loop_tgts_ok_p(ir, tgts, cold_p):
    if (tgts is None):
        return True
    elif al_truthy((
        (xa_be_x64_ir_has_fuel_stub_p(ir, head(tgts)) if numberp(head(tgts)) else None)
        if al_truthy(cold_p)
        else al_equal(head(tgts), "rt_sandbox_fuel_err")
    )):
        return xa_be_x64_fuel_loop_tgts_ok_p(ir, tail(tgts), cold_p)
    else:
        return None

# Selftest helper: true iff `ir` carries exactly one direct prologue fuel tick followed by `n-loop` loop-header ticks
# of the expected kind (direct `jl` when frameless, cold CALL stub when framed).
def xa_be_x64_fuel_ticks_ok_p(ir, n_loop, cold_p):
    tgts = xa_be_x64_ir_fuel_tick_tgts(ir, None)
    return (
        (
            xa_be_x64_fuel_loop_tgts_ok_p(ir, tail(tgts), cold_p)
            if al_equal(head(tgts), "rt_sandbox_fuel_err")
            else None
        )
        if al_num_eq(xa_list_len(tgts), al_wrap((1 + n_loop)))
        else None
    )

# Selftest helper: true iff `ir` references the sandbox fuel trap anywhere (it must not in non-sandbox code).
def xa_be_x64_ir_refs_fuel_p(ir):
    return al_or(
        xa_be_x64_ir_has_exact_op_p(ir, [5, "l", "rt_sandbox_fuel_err"]),
        lambda: al_or(
            xa_be_x64_ir_has_exact_op_p(ir, [9, "rt_sandbox_fuel_err"]),
            lambda: al_bool((not (xa_be_x64_ir_fuel_tick_tgts(ir, None) is None)))
        )
    )

# Selftest for the M6 x86-64 AIR JIT: sandbox prologue/loop-header fuel ticks (direct `jl` in frameless bodies,
# cold CALL stub in framed ones) that survive both peepholes and stay out of non-sandbox code, plus near/far
# external-reference rewriting, data relocation, and shadow-safe seeding. Returns t or a diagnostic list.
def xa_be_x64_jit_selftest(cmod0):
    pr = xa_air_parse_str("(air-module jit_sb_x64\n                  (func jsb_framed ((n i64) (f f64)) -> (i64)\n                    (attrs (effects read write alloc move hp trap div) (caps))\n                    (block entry ((n i64) (f f64))\n                      (jump (lh n)))\n                    (block lh ((k i64)) (attrs loop-header)\n                      (= (s val) (call.rt (sym rt_f64_to_str_raw) f))\n                      (= (k1 i64) (l.sub k (i 1)))\n                      (= (done b1) (l.eq k1 (i 0)))\n                      (br done (ex k1) (lh k1)))\n                    (block ex ((res i64))\n                      (ret res)))\n                  (func jsb_leaf ((x i64)) -> (i64)\n                    (attrs (effects div) (caps))\n                    (block entry ((x i64))\n                      (jump (lh2 x)))\n                    (block lh2 ((k i64)) (attrs loop-header)\n                      (= (k1 i64) (l.sub k (i 1)))\n                      (= (done b1) (l.eq k1 (i 0)))\n                      (br done (ex2 k1) (lh2 k1)))\n                    (block ex2 ((res i64))\n                      (ret res))))")
    amod = (tail(pr) if al_truthy(head(pr)) else None)
    sb_cmod = xa_be_x64_cmod_set_pure_o2(cmod0, [None, None, None, [None, None, True]])
    fa_res = (xa_air_err("jit parse") if (amod is None) else xa_be_x64_compile_mod(amod, {}, sb_cmod, True))
    fu_res = (xa_air_err("jit parse") if (amod is None) else xa_be_x64_compile_mod(amod, {}, sb_cmod, None))
    pl_res = (xa_air_err("jit parse") if (amod is None) else xa_be_x64_compile_mod(amod, {}, cmod0, None))
    fa_irs = (None if al_truthy(xa_air_err_p(fa_res)) else nth(0, tail(fa_res)))
    fu_irs = (None if al_truthy(xa_air_err_p(fu_res)) else nth(0, tail(fu_res)))
    pl_irs = (None if al_truthy(xa_air_err_p(pl_res)) else nth(0, tail(pl_res)))
    fr_ir = nth(0, fa_irs)
    lf_ir = nth(1, fu_irs)
    fuel_ok = (
        (
            (
                (
                    (
                        (
                            (
                                (
                                    (
                                        (
                                            (
                                                (
                                                    al_bool((not al_truthy(xa_be_x64_ir_has_exact_op_p(lf_ir, [9, "rt_sandbox_fuel_err"])))) and
                                                    (
                                                        al_bool((not al_truthy(xa_be_x64_ir_refs_fuel_p(nth(0, pl_irs))))) and
                                                        al_bool((not al_truthy(xa_be_x64_ir_refs_fuel_p(nth(1, pl_irs)))))
                                                    )
                                                )
                                                if al_truthy(xa_be_x64_fuel_ticks_ok_p(xa_peephole_o2(lf_ir), 1, None))
                                                else None
                                            )
                                            if al_truthy(xa_be_x64_fuel_ticks_ok_p(xa_peephole_for_mod(lf_ir, sb_cmod), 1, None))
                                            else None
                                        )
                                        if al_truthy(xa_be_x64_fuel_ticks_ok_p(lf_ir, 1, None))
                                        else None
                                    )
                                    if (not al_truthy(xa_be_x64_ir_has_exact_op_p(lf_ir, [18, 5])))
                                    else None
                                )
                                if al_truthy(xa_be_x64_fuel_ticks_ok_p(xa_peephole_o2(fr_ir), 1, True))
                                else None
                            )
                            if al_truthy(xa_be_x64_fuel_ticks_ok_p(xa_peephole_for_mod(fr_ir, sb_cmod), 1, True))
                            else None
                        )
                        if al_truthy(xa_be_x64_fuel_ticks_ok_p(fr_ir, 1, True))
                        else None
                    )
                    if al_truthy(xa_be_x64_ir_has_exact_op_p(fr_ir, [18, 5]))
                    else None
                )
                if (not al_truthy(xa_air_err_p(pl_res)))
                else None
            )
            if (not al_truthy(xa_air_err_p(fu_res)))
            else None
        )
        if (not al_truthy(xa_air_err_p(fa_res)))
        else None
    )
    ext = xa_be_x64_jit_ext_tbl(
        [cons("rt_alloc", 4200000), cons("rt_val_t", 4204096), cons("rt_clo_x", 4208192)],
        {}
    )
    lcl = map_put({}, "xfn_f", True)
    src = [
        [0, "xfn_f"],
        [9, "rt_alloc"],
        [6, "e", "rt_alloc"],
        [8, "rt_alloc"],
        [16, 0, "rt_val_t"],
        [15, 1, "rt_clo_x"],
        [17, "rt_val_t", 2],
        [9, "xfn_f"],
        [21]
    ]
    far = xa_be_x64_jit_rw_loop(src, [lcl, ext, 139637976727552], 0, {}, None, None)
    near = xa_be_x64_jit_rw_loop(src, [lcl, ext, 134217728], 0, {}, None, None)
    rw_ok = (
        (
            (
                (
                    (
                        (
                            (
                                (
                                    (
                                        (
                                            (
                                                al_bool((not al_truthy(xa_be_x64_jit_rel32_safe_p(((134217728 + 33619968) - 2147483649), 134217728))))
                                                if al_truthy(xa_be_x64_jit_rel32_safe_p(((134217728 + 33619968) - 2147483648), 134217728))
                                                else None
                                            )
                                            if (not al_truthy(xa_be_x64_jit_rel32_safe_p((134217728 + 2147483648), 134217728)))
                                            else None
                                        )
                                        if al_truthy(xa_be_x64_jit_rel32_safe_p((134217728 + 2147483647), 134217728))
                                        else None
                                    )
                                    if al_truthy((
                                        lambda cv:
                                            (
                                                al_equal(nth(0, cv), [[9, ".Ljit_ven_1"], [9, ".Ljit_ven_0"]]) and
                                                (
                                                    al_bool(al_num_eq(nth(1, cv), 2)) and
                                                    al_equal(reverse(nth(3, cv)), [[0, ".Ljit_ven_1"], [46, 796855659068007935], [46, 4200000]])
                                                )
                                            )
                                    )(xa_be_x64_jit_rw_loop(
                                            [[9, "rt_alloc"], [9, ".Ljit_ven_0"]],
                                            [map_put(lcl, ".Ljit_ven_0", True), ext, 139637976727552],
                                            0,
                                            {},
                                            None,
                                            None
                                        )))
                                    else None
                                )
                                if al_truthy((
                                    lambda seed:
                                        (al_equal(seed.get("rt_alloc"), 4200000) and al_bool((not ("xfn_f" in seed))))
                                )(xa_be_x64_jit_seed_tbl([cons("xfn_f", 1), cons("rt_alloc", 4200000)], lcl, None)))
                                else None
                            )
                            if al_equal(xa_be_x64_jit_rewrite_data([[47, "rt_clo_x"], [47, "xfn_f"], [46, 5]], lcl, ext, None), [[46, 4208192], [47, "xfn_f"], [46, 5]])
                            else None
                        )
                        if (nth(3, near) is None)
                        else None
                    )
                    if al_equal(nth(0, near), [
                        [0, "xfn_f"],
                        [9, "rt_alloc"],
                        [5, "e", "rt_alloc"],
                        [7, "rt_alloc"],
                        [16, 0, "rt_val_t"],
                        [15, 1, "rt_clo_x"],
                        [17, "rt_val_t", 2],
                        [9, "xfn_f"],
                        [21]
                    ])
                    else None
                )
                if al_equal(reverse(nth(3, far)), [[0, ".Ljit_ven_0"], [46, 796855659068007935], [46, 4200000]])
                else None
            )
            if al_num_eq(nth(1, far), 1)
            else None
        )
        if al_equal(nth(0, far), [
            [0, "xfn_f"],
            [9, ".Ljit_ven_0"],
            [5, "e", ".Ljit_ven_0"],
            [7, ".Ljit_ven_0"],
            [4, 0, 4204096],
            [2, 0, 0, 0],
            [4, 1, 4208192],
            [4, 11, 4204096],
            [3, 11, 0, 2],
            [9, "xfn_f"],
            [21]
        ])
        else None
    )
    if (al_truthy(fuel_ok) and al_truthy(rw_ok)):
        return True
    else:
        return [
            sym("fuel"),
            fuel_ok,
            sym("errs"),
            [
                (tail(fa_res) if al_truthy(xa_air_err_p(fa_res)) else True),
                (tail(fu_res) if al_truthy(xa_air_err_p(fu_res)) else True),
                (tail(pl_res) if al_truthy(xa_air_err_p(pl_res)) else True)
            ],
            sym("framed"),
            xa_be_x64_ir_fuel_tick_tgts(fr_ir, None),
            sym("leaf"),
            [xa_be_x64_ir_has_exact_op_p(lf_ir, [18, 5]), xa_be_x64_ir_fuel_tick_tgts(lf_ir, None)],
            sym("rw"),
            rw_ok,
            sym("far"),
            nth(0, far)
        ]

# Regression checks for the AIR SIMD backend fixes: memory-staged v.or/v.widen/v.extract, vfmadd213 aliasing,
# the post-emission opcode range, fail-closed 256-bit function boundaries and operands, and the AVX2 dual-width loop
# lowering (xa-be-x64-avx2-dual-selftest). Returns t or failures.
def xa_be_x64_simd_selftest():
    pos_src = "(air-module simd_pos (attrs privileged)\n              (func t_vz ((p ptr)) -> ()\n                (attrs (effects read write) noguard)\n                (block b0 ((p ptr))\n                  (= (z (vec f32 4)) (v.broadcast (type (vec f32 4)) (f 0.0)))\n                  (v.store (type (vec f32 4)) p (i 0) z)\n                  (ret)))\n              (func t_or ((p ptr)) -> ()\n                (attrs (effects read write) noguard)\n                (block b0 ((p ptr))\n                  (= (v0 (vec i8 16)) (v.load (type (vec i8 16)) p (i 0)))\n                  (= (v1 (vec i8 16)) (v.load (type (vec i8 16)) p (i 16)))\n                  (= (v2 (vec i8 16)) (v.load (type (vec i8 16)) p (i 32)))\n                  (= (v3 (vec i8 16)) (v.load (type (vec i8 16)) p (i 48)))\n                  (= (v4 (vec i8 16)) (v.load (type (vec i8 16)) p (i 64)))\n                  (= (v5 (vec i8 16)) (v.load (type (vec i8 16)) p (i 80)))\n                  (= (v6 (vec i8 16)) (v.load (type (vec i8 16)) p (i 96)))\n                  (= (v7 (vec i8 16)) (v.load (type (vec i8 16)) p (i 112)))\n                  (= (v8 (vec i8 16)) (v.load (type (vec i8 16)) p (i 128)))\n                  (= (v9 (vec i8 16)) (v.load (type (vec i8 16)) p (i 144)))\n                  (= (v10 (vec i8 16)) (v.load (type (vec i8 16)) p (i 160)))\n                  (= (v11 (vec i8 16)) (v.load (type (vec i8 16)) p (i 176)))\n                  (= (v12 (vec i8 16)) (v.load (type (vec i8 16)) p (i 192)))\n                  (= (v13 (vec i8 16)) (v.load (type (vec i8 16)) p (i 208)))\n                  (= (v14 (vec i8 16)) (v.load (type (vec i8 16)) p (i 224)))\n                  (= (v15 (vec i8 16)) (v.load (type (vec i8 16)) p (i 240)))\n                  (= (v16 (vec i8 16)) (v.load (type (vec i8 16)) p (i 256)))\n                  (= (v17 (vec i8 16)) (v.load (type (vec i8 16)) p (i 272)))\n                  (= (o1 (vec i8 16)) (v.or v17 v16))\n                  (= (o2 (vec i8 16)) (v.or o1 v15))\n                  (= (o3 (vec i8 16)) (v.or o2 v14))\n                  (= (o4 (vec i8 16)) (v.or o3 v13))\n                  (= (o5 (vec i8 16)) (v.or o4 v12))\n                  (= (o6 (vec i8 16)) (v.or o5 v11))\n                  (= (o7 (vec i8 16)) (v.or o6 v10))\n                  (= (o8 (vec i8 16)) (v.or o7 v9))\n                  (= (o9 (vec i8 16)) (v.or o8 v8))\n                  (= (o10 (vec i8 16)) (v.or o9 v7))\n                  (= (o11 (vec i8 16)) (v.or o10 v6))\n                  (= (o12 (vec i8 16)) (v.or o11 v5))\n                  (= (o13 (vec i8 16)) (v.or o12 v4))\n                  (= (o14 (vec i8 16)) (v.or o13 v3))\n                  (= (o15 (vec i8 16)) (v.or o14 v2))\n                  (= (o16 (vec i8 16)) (v.or o15 v1))\n                  (= (o17 (vec i8 16)) (v.or o16 v0))\n                  (v.store (type (vec i8 16)) p (i 0) o17)\n                  (ret)))\n              (func t_we ((p ptr)) -> (i64)\n                (attrs (effects read write) noguard)\n                (block b0 ((p ptr))\n                  (= (a (vec f32 4)) (v.load (type (vec f32 4)) p (i 0)))\n                  (= (w (vec f64 2)) (v.widen (type (vec f64 2)) a))\n                  (v.store (type (vec f64 2)) p (i 16) w)\n                  (= (b (vec i32 4)) (v.load (type (vec i32 4)) p (i 32)))\n                  (= (wi (vec i64 2)) (v.widen (type (vec i64 2)) b))\n                  (v.store (type (vec i64 2)) p (i 48) wi)\n                  (= (h (vec f64 2)) (v.extract (type (vec f64 2)) w (i 0)))\n                  (v.store (type (vec f64 2)) p (i 64) h)\n                  (= (e i32) (v.extract (type i32) b (i 2)))\n                  (= (r i64) (l.sext (type i64) e))\n                  (ret r)))\n              (func t_fma ((p ptr)) -> ()\n                (attrs (effects read write sync) noguard)\n                (block b0 ((p ptr))\n                  (= (has b1) (l.cpu.has (sym avx2-fma)))\n                  (br has (b1 p) (b2)))\n                (block b1 ((p1 ptr))\n                  (= (a (vec f64 4)) (v.load (type (vec f64 4)) p1 (i 0)))\n                  (= (b (vec f64 4)) (v.load (type (vec f64 4)) p1 (i 32)))\n                  (= (c (vec f64 4)) (v.load (type (vec f64 4)) p1 (i 64)))\n                  (= (d (vec f64 4)) (v.fma a b c))\n                  (= (e (vec f64 4)) (v.add d c))\n                  (v.store (type (vec f64 4)) p1 (i 96) e)\n                  (v.zeroupper)\n                  (ret))\n                (block b2 ()\n                  (ret))))"
    neg_src = "(air-module simd_neg (attrs privileged)\n              (func t_p256 ((v (vec f64 4))) -> ()\n                (attrs noguard)\n                (block b0 ((v (vec f64 4)))\n                  (ret))))"
    pos_pr = xa_air_parse_str(pos_src)
    neg_pr = xa_air_parse_str(neg_src)
    pos_res = (
        xa_be_x64_compile_mod_full_opts(tail(pos_pr), {}, xa_cmod_new(), None, True, True, True)
        if al_truthy(head(pos_pr))
        else xa_air_err(("parse: " + str(tail(pos_pr))))
    )
    neg_res = (
        xa_be_x64_compile_mod_full_opts(tail(neg_pr), {}, xa_cmod_new(), None, True, True, True)
        if al_truthy(head(neg_pr))
        else xa_air_err(("parse: " + str(tail(neg_pr))))
    )
    neg_msg = (str(tail(neg_res)) if al_truthy(xa_air_err_p(neg_res)) else "")
    v4 = [sym("vec"), "f64", 4]
    v2 = [sym("vec"), "f64", 2]
    vt = map_put(map_put({}, "n", ["n", v2]), "w", ["w", v4])
    red_wide = xa_be_x64_v_wide_inst_p("v.reduce", [[sym("imm-sym"), "add"], [sym("var"), "w"]], "f64", vt)
    red_narrow = xa_be_x64_v_wide_inst_p("v.reduce", [[sym("imm-sym"), "add"], [sym("var"), "n"]], "f64", vt)
    lg_ir = reverse(nth(0, xa_be_x64_load_gpr(cons(sym("mem-ymm"), -64), 0, [None, None, xa_cmod_new()])))
    sg_ir = reverse(nth(0, xa_be_x64_store_gpr(cons(sym("mem-simd"), -48), 2, [None, None, xa_cmod_new()])))
    fails = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    (
                                        lambda __th_5:
                                            cons(
                                                (
                                                    None
                                                    if (al_equal(lg_ir, [[2, 0, 5, -64]]) and al_equal(sg_ir, [[3, 5, -48, 2]]))
                                                    else [sym("gpr-slot-moves"), lg_ir, sg_ir]
                                                ),
                                                __th_5
                                            )
                                    )(cons(
                                            (
                                                None
                                                if (al_truthy(xa_be_a64_v_wide_ty_p(v4)) and (not al_truthy(xa_be_a64_v_wide_ty_p(v2))))
                                                else [sym("a64-wide")]
                                            ),
                                            __th_4
                                        ))
                            )(cons(
                                    (
                                        None
                                        if (al_truthy(red_wide) and (not al_truthy(red_narrow)))
                                        else [sym("wide-reduce"), red_wide, red_narrow]
                                    ),
                                    __th_3
                                ))
                    )(cons(
                            (
                                None
                                if (al_truthy(xa_air_err_p(neg_res)) and
                                    al_truthy(string_find(neg_msg, "crosses a function boundary", 0)))
                                else [sym("neg-abi"), neg_msg]
                            ),
                            __th_2
                        ))
            )(cons(([sym("pos"), tail(pos_res)] if al_truthy(xa_air_err_p(pos_res)) else None), __th_1))
    )(None)
    bad = xa_be_x64_simd_st_nonnil(append(fails, xa_be_x64_avx2_dual_selftest()), None)
    if (bad is None):
        return True
    else:
        return bad

# Collects the non-nil entries of a failure list.
def xa_be_x64_simd_st_nonnil(xs, acc):
    if (xs is None):
        return reverse(acc)
    elif (head(xs) is None):
        return xa_be_x64_simd_st_nonnil(tail(xs), acc)
    else:
        return xa_be_x64_simd_st_nonnil(tail(xs), cons(head(xs), acc))

# Regression tests for Round 2 peepholes, Rev-NeonPerf3 fixes (stale copy-m on `add d, d` and `jmp-s` edge
# recording), `imul->lea-sib`, dead-dst `and->test`, `setcc+cmovcc` collapse, and callee-saved frameless recovery.
def xa_be_x64_r2_selftest():
    fr0 = [
        sym("x64-frame"),
        None,
        None,
        0,
        0,
        0,
        0,
        None,
        None,
        {},
        -32,
        -48,
        -64,
        -80,
        96,
        96,
        {},
        None,
        {},
        None,
        0,
        0,
        {},
        0,
        0,
        {}
    ]
    fr_cs = [
        sym("x64-frame"),
        None,
        None,
        0,
        0,
        0,
        0,
        None,
        [cons("rbx", -16)],
        {},
        -32,
        -48,
        -64,
        -80,
        32,
        32,
        {},
        None,
        {},
        None,
        0,
        0,
        {},
        0,
        0,
        {}
    ]
    rev1_mov = xa_be_x64_peephole(
        [[0, "xfn_rev1m"], [1, 1, 7], [1, 1, 0], [23, 1, 1], [1, 0, 1], [21]],
        fr0,
        None,
        None
    )
    rev1_lea = xa_be_x64_peephole(
        [[0, "xfn_rev1l"], [1, 1, 7], [14, 1, 0, 8], [23, 1, 1], [1, 0, 1], [21]],
        fr0,
        None,
        None
    )
    rev2_jmps = xa_be_x64_peephole(
        [
            [0, "xfn_rev2"],
            [1, 1, 7],
            [8, 10],
            [0, 11],
            [4, 0, 0],
            [21],
            [0, 10],
            [10, 1, 7],
            [5, "e", 11],
            [1, 0, 7],
            [21]
        ],
        fr0,
        None,
        None
    )
    w2_ir = xa_be_x64_peephole(
        [
            [0, "xfn_w2"],
            [77, 0, 7, 5],
            [1, 2, 6],
            [34, 2, 1],
            [1, 1, 0],
            [31, 1, 7],
            [5, "e", 30],
            [22, 0, 2],
            [140, "l", 8],
            [141, 8],
            [28, 8, 8],
            [76, "ne", 0, 2],
            [0, 30],
            [21]
        ],
        fr0,
        None,
        None
    )
    w3_ir = xa_be_x64_remap_callee_saved(
        [
            [0, "xfn_w3"],
            [18, 5],
            [1, 5, 4],
            [20, 0],
            [12, 4, 8],
            [3, 5, -16, 3],
            [1, 3, 7],
            [11, 3, 1],
            [1, 0, 3],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ],
        fr_cs,
        None,
        None,
        None
    )
    checks = [
        cons(
            sym("rev1m-1"),
            al_bool((not al_truthy(xa_be_x64_ir_has_exact_op_p(rev1_mov, [148, 1, 0, 7, 0, 0]))))
        ),
        cons(
            sym("rev1m-2"),
            al_bool((not al_truthy(xa_be_x64_ir_has_exact_op_p(rev1_mov, [148, 0, 0, 7, 0, 0]))))
        ),
        cons(
            sym("rev1l-1"),
            al_bool((not al_truthy(xa_be_x64_ir_has_exact_op_p(rev1_lea, [148, 1, 0, 7, 0, 8]))))
        ),
        cons(
            sym("rev1l-2"),
            al_bool((not al_truthy(xa_be_x64_ir_has_exact_op_p(rev1_lea, [148, 0, 0, 7, 0, 8]))))
        ),
        cons(sym("rev2-jmps"), xa_be_x64_ir_has_exact_op_p(rev2_jmps, [10, 7, 7])),
        cons(sym("w2-mul5"), xa_be_x64_ir_has_exact_op_p(w2_ir, [148, 0, 7, 7, 2, 0])),
        cons(sym("w2-shl1"), xa_be_x64_ir_has_exact_op_p(w2_ir, [148, 2, 6, 6, 0, 0])),
        cons(sym("w2-test"), xa_be_x64_ir_has_exact_op_p(w2_ir, [13, 0, 7])),
        cons(sym("w2-no-setcc"), al_bool((not al_truthy(xa_be_x64_ir_has_op_p(w2_ir, 140))))),
        cons(sym("w2-cmov"), xa_be_x64_ir_has_exact_op_p(w2_ir, [76, "l", 0, 2])),
        cons(sym("w3-no-push"), al_bool((not al_truthy(xa_be_x64_ir_has_op_p(w3_ir, 18))))),
        cons(sym("w3-no-pop"), al_bool((not al_truthy(xa_be_x64_ir_has_op_p(w3_ir, 19)))))
    ]
    if al_truthy(xa_be_x64_all_pairs_t(checks)):
        return True
    else:
        return checks

# Selftest helper: true when some instruction of `ir` has opcode `op` and operand `val` at index `idx`.
def xa_be_x64_ir_has_op_at_p(ir, op, idx, val):
    if (ir is None):
        return None
    elif (pairp(head(ir)) and al_num_eq(head(head(ir)), op) and al_equal(nth(idx, head(ir)), val)):
        return True
    else:
        return xa_be_x64_ir_has_op_at_p(tail(ir), op, idx, val)

# Round-3 codegen regressions: fused `lea`+`test` tag checks (and the multi-use mutant that must keep `and`),
# loop rotation of an aligned loop, back-edge test duplication of an unaligned loop, alignment dropped for a loop
# that calls, small return-block duplication, redundant-lea elimination and branch-free ctz/clz.
def xa_be_x64_cg3_selftest():
    fr0 = [
        sym("x64-frame"),
        None,
        None,
        0,
        0,
        0,
        0,
        None,
        None,
        {},
        -32,
        -48,
        -64,
        -80,
        96,
        96,
        {},
        None,
        {},
        None,
        0,
        0,
        {},
        0,
        0,
        {}
    ]
    cmod0 = xa_cmod_new()
    src = "(air-module cg3_mod\n                 (func cg3_tag ((x val)) -> (val)\n                   (attrs (effects read) (caps))\n                   (block entry ((x val))\n                     (= (l0 i64) (l.val.bits x))\n                     (= (l1 i64) (l.and l0 (i 7)))\n                     (= (c b1) (l.eq l1 (i 1)))\n                     (br c yes no))\n                   (block yes () (ret x))\n                   (block no () (= (v val) (h.const nil)) (ret v)))\n                 (func cg3_tag2 ((x val)) -> (i64)\n                   (attrs (effects read) (caps))\n                   (block entry ((x val))\n                     (= (l0 i64) (l.val.bits x))\n                     (= (l1 i64) (l.and l0 (i 7)))\n                     (= (c b1) (l.eq l1 (i 1)))\n                     (br c yes no))\n                   (block yes () (ret l1))\n                   (block no () (ret l1)))\n                 (func cg3_ctz ((x i64)) -> (i64)\n                   (attrs (effects) (caps))\n                   (block entry ((x i64))\n                     (= (tz i64) (l.ctz x))\n                     (= (lz i64) (l.clz x))\n                     (= (sm i64) (l.add tz lz))\n                     (ret sm))))"
    pr = xa_air_parse_str(src)
    md = (tail(pr) if al_truthy(head(pr)) else None)
    res = (xa_air_err("cg3 parse") if (md is None) else xa_be_x64_compile_mod(md, {}, cmod0, None))
    irs = (None if al_truthy(xa_air_err_p(res)) else nth(0, tail(res)))
    tag_ir = (None if (irs is None) else nth(0, irs))
    tag2_ir = (None if (irs is None) else nth(1, irs))
    ctz_ir = (None if (irs is None) else nth(2, irs))
    rot_ir = xa_be_x64_peephole(
        [
            [0, "xfn_cg3r"],
            [4, 0, 0],
            [4, 1, 10],
            [51],
            [0, 20],
            [22, 0, 1],
            [5, "ge", 30],
            [0, 21],
            [11, 0, 1],
            [7, 20],
            [0, 30],
            [21]
        ],
        fr0,
        None,
        None
    )
    inv_ir = xa_be_x64_peephole(
        [
            [0, "xfn_cg3i"],
            [4, 0, 0],
            [0, 20],
            [10, 0, 100],
            [5, "ge", 30],
            [0, 21],
            [11, 0, 1],
            [7, 20],
            [0, 30],
            [21]
        ],
        fr0,
        None,
        None
    )
    call_ir = xa_be_x64_peephole(
        [
            [0, "xfn_cg3c"],
            [4, 3, 0],
            [51],
            [0, 20],
            [10, 3, 100],
            [5, "ge", 30],
            [0, 21],
            [9, "rt_cg3_probe"],
            [11, 3, 1],
            [7, 20],
            [0, 30],
            [1, 0, 3],
            [21]
        ],
        fr0,
        None,
        None
    )
    lea_ir = xa_be_x64_peephole(
        [
            [0, "xfn_cg3l"],
            [14, 0, 7, -1],
            [13, 0, 7],
            [5, "ne", 30],
            [0, 21],
            [14, 0, 7, -1],
            [2, 1, 0, 16],
            [23, 1, 0],
            [1, 0, 1],
            [21],
            [0, 30],
            [4, 0, 7],
            [21]
        ],
        fr0,
        None,
        None
    )
    checks = [
        cons(sym("parse"), al_bool((not (md is None)))),
        cons(sym("compile"), al_bool((not al_truthy(xa_air_err_p(res))))),
        cons(
            sym("ir-check"),
            (xa_be_x64_check_all_fns_ir(irs, xa_air_mod_funcs(md)) if (not (irs is None)) else None)
        ),
        cons(sym("tag-test"), xa_be_x64_ir_has_op_at_p(tag_ir, 13, 2, 7)),
        cons(sym("tag-lea"), xa_be_x64_ir_has_op_at_p(tag_ir, 14, 3, -1)),
        cons(sym("tag-no-and"), al_bool((not al_truthy(xa_be_x64_ir_has_op_p(tag_ir, 31))))),
        cons(sym("tag-no-cmp1"), al_bool((not al_truthy(xa_be_x64_ir_has_cmp_imm_p(tag_ir, 1))))),
        cons(sym("tag2-keeps-and"), xa_be_x64_ir_has_op_p(tag2_ir, 31)),
        cons(sym("ctz-bsf"), xa_be_x64_ir_has_op_p(ctz_ir, 78)),
        cons(sym("clz-bsr"), xa_be_x64_ir_has_op_p(ctz_ir, 139)),
        cons(sym("ctz-cmov"), al_bool((xa_be_x64_ir_count_op(ctz_ir, 76, 0) >= 2))),
        cons(sym("rot-inv"), xa_be_x64_ir_has_exact_op_p(rot_ir, [5, "l", 21])),
        cons(
            sym("rot-no-exit"),
            al_bool((not al_truthy(xa_be_x64_ir_has_exact_op_p(rot_ir, [5, "ge", 30]))))
        ),
        cons(sym("rot-entry"), xa_be_x64_ir_has_exact_op_p(rot_ir, [7, 20])),
        cons(sym("rot-align"), xa_be_x64_ir_has_op_p(rot_ir, 51)),
        cons(
            sym("rot-order"),
            al_bool((xa_be_x64_ir_index_exact(rot_ir, [0, 21], 0) < xa_be_x64_ir_index_exact(rot_ir, [0, 20], 0)))
        ),
        cons(sym("inv-copy"), xa_be_x64_ir_has_exact_op_p(inv_ir, [5, "l", 21])),
        cons(sym("inv-ret-dup"), al_bool(al_num_eq(xa_be_x64_ir_count_op(inv_ir, 21, 0), 2))),
        cons(sym("call-no-align"), al_bool((not al_truthy(xa_be_x64_ir_has_op_p(call_ir, 51))))),
        cons(sym("lea-cse"), al_bool(al_num_eq(xa_be_x64_ir_count_op(lea_ir, 14, 0), 1)))
    ]
    if al_truthy(xa_be_x64_all_pairs_t(checks)):
        return True
    else:
        return checks

# Return true if every `(name . ok)` pair in `xs` has a truthy `cdr`.
def xa_be_x64_all_pairs_t(xs):
    if (xs is None):
        return True
    elif (not al_truthy(tail(head(xs)))):
        return None
    else:
        return xa_be_x64_all_pairs_t(tail(xs))

# Self-test the steady-state -O2 machine passes on hand-built IR: branch-site stub hoisting (and its refusal when the
# destination stays live around a `pause` spin loop), join-reload forwarding, runtime tail-call conversion, and
# stack-guard sinking onto trap frames (refused when a call is reachable before any frame push). Returns t or the
# name of the failing check.
def xa_be_x64_steady_selftest(cmod0):
    pro = [[0, "xfn_sst"], [18, 5], [1, 5, 4], [20, 0], [12, 4, 16]]
    hoist_in = xa_append_fast(
        pro,
        [
            [0, ".L1"],
            [10, 0, 7],
            [5, "ne", ".Ls"],
            [4, 1, 5],
            [7, ".Lt"],
            [0, ".Ls"],
            [1, 1, 0],
            [7, ".Lt"],
            [0, ".Lt"],
            [1, 0, 1],
            [1, 4, 5],
            [19, 5],
            [21]
        ]
    )
    hoist_out = xa_be_x64_stub_hoist(hoist_in, None, None, -1000000000)
    hoist_ok = (
        xa_be_x64_ir_has_exact_op_p(hoist_out, [5, "ne", ".Lt"])
        if al_num_eq(xa_be_x64_ir_index_exact(hoist_out, [1, 1, 0], 0), 6)
        else None
    )
    spin_in = xa_append_fast(
        pro,
        [
            [4, 0, 0],
            [4, 1, 0],
            [0, ".Lloop"],
            [16, 2, "xd_spin_flag"],
            [28, 2, 2],
            [5, "ne", ".Ls"],
            [75],
            [11, 1, 1],
            [10, 1, 256],
            [5, "l", ".Lloop"],
            [7, ".Lexit"],
            [0, ".Ls"],
            [4, 0, 1],
            [7, ".Lexit"],
            [0, ".Lexit"],
            [1, 4, 5],
            [19, 5],
            [21]
        ]
    )
    spin_out = xa_be_x64_stub_hoist(spin_in, None, None, -1000000000)
    spin_ok = al_equal(spin_out, spin_in)
    jrf_out = xa_be_x64_join_reload_fwd(
        xa_append_fast(
            pro,
            [
                [0, ".L1"],
                [3, 5, -24, 6],
                [10, 2, 32],
                [5, "g", ".Lj"],
                [11, 6, 8],
                [3, 5, -24, 6],
                [0, ".Lj"],
                [2, 0, 5, -24],
                [1, 4, 5],
                [19, 5],
                [21]
            ]
        )
    )
    jrf_ok = (
        al_bool((not al_truthy(xa_be_x64_ir_has_exact_op_p(jrf_out, [2, 0, 5, -24]))))
        if al_truthy(xa_be_x64_ir_has_exact_op_p(jrf_out, [1, 0, 6]))
        else None
    )
    rtc_in = [
        [0, "xfn_rtc"],
        [18, 5],
        [1, 5, 4],
        [20, 0],
        [18, 3],
        [9, "rt_b_cons"],
        [2, 3, 5, -16],
        [1, 4, 5],
        [19, 5],
        [21]
    ]
    rtc_out = xa_be_x64_rt_tailcall(rtc_in, None)
    rtc_ok = (
        al_equal(head(reverse(rtc_out)), [7, "rt_b_cons"]) and
        (
            al_bool((not al_truthy(xa_be_x64_ir_has_op_p(rtc_out, 9)))) and
            (
                al_equal(xa_be_x64_rt_tailcall([[9, "rt_b_vec_ref"], [1, 4, 5], [19, 5], [21]], None), [[9, "rt_b_vec_ref"], [1, 4, 5], [19, 5], [21]]) and
                (
                    al_equal(xa_be_x64_rt_tailcall([[9, "rt_b_custom_unknown"], [1, 4, 5], [19, 5], [21]], None), [[9, "rt_b_custom_unknown"], [1, 4, 5], [19, 5], [21]]) and
                    (
                        al_bool(al_num_eq((xa_be_x64_steady_prescan(rtc_in, None, None, None, 0) & 10), 2)) and
                        al_bool(al_num_eq((xa_be_x64_steady_prescan(cons([14, 7, 5, -40], rtc_in), None, None, None, 0) & 8), 8))
                    )
                )
            )
        )
    )
    gs_in = [
        [0, "xfn_gs"],
        [70, 11, 504],
        [22, 4, 11],
        [5, "be", "rt_sb_stack_err"],
        [28, 7, 7],
        [5, "e", ".Ltrap"],
        [1, 0, 7],
        [21],
        [0, ".Ltrap"],
        [18, 5],
        [1, 5, 4],
        [9, "rt_err_type"],
        [75]
    ]
    gs_out = xa_be_x64_guard_sink(gs_in, cmod0)
    gs_ok = (
        al_bool(al_num_eq(xa_be_x64_ir_index_exact(gs_out, [70, 11, 504], 0), 6)) and
        al_equal(nth(9, gs_out), [18, 5])
    )
    gs_call_in = [
        [0, "xfn_gs2"],
        [70, 11, 504],
        [22, 4, 11],
        [5, "be", "rt_sb_stack_err"],
        [28, 7, 7],
        [5, "e", ".Ltrap"],
        [9, "rt_b_cons"],
        [21],
        [0, ".Ltrap"],
        [18, 5],
        [1, 5, 4],
        [9, "rt_err_type"],
        [75]
    ]
    gs_call_ok = al_equal(xa_be_x64_guard_sink(gs_call_in, cmod0), gs_call_in)
    gc_pro = [[0, "xfn_gc_hoist2"], [18, 5], [1, 5, 4], [20, 2], [12, 4, 32]]
    gc_in = xa_append_fast(
        gc_pro,
        [
            [0, ".L1"],
            [10, 0, 7],
            [5, "ne", ".Ls"],
            [9, "rt_alloc"],
            [3, 5, -16, 0],
            [7, ".Lt"],
            [0, ".Ls"],
            [3, 5, -16, 1],
            [7, ".Lt"],
            [0, ".Lt"],
            [1, 4, 5],
            [19, 5],
            [21]
        ]
    )
    gc_ok = al_equal(xa_be_x64_stub_hoist(gc_in, None, None, -1000000000), gc_in)
    raw_in = xa_append_fast(
        gc_pro,
        [
            [0, ".L1"],
            [10, 0, 7],
            [5, "ne", ".Ls"],
            [9, "rt_alloc"],
            [3, 5, -40, 0],
            [7, ".Lt"],
            [0, ".Ls"],
            [3, 5, -40, 1],
            [7, ".Lt"],
            [0, ".Lt"],
            [1, 4, 5],
            [19, 5],
            [21]
        ]
    )
    raw_ok = xa_be_x64_ir_has_exact_op_p(xa_be_x64_stub_hoist(raw_in, None, None, -1000000000), [5, "ne", ".Lt"])
    sib_ok = (
        al_eq(xa_be_x64_sh_slot_touch([44, 0, 7, 5], -16, None), sym("use")) and
        (
            al_eq(xa_be_x64_sh_slot_touch([45, 7, 5, 0], -16, None), sym("use")) and
            (
                al_eq(xa_be_x64_sh_slot_touch([1, 4, 5], -16, None), sym("kill")) and
                (
                    al_eq(xa_be_x64_sh_slot_touch([9, "rt_alloc"], -16, True), sym("use")) and
                    al_bool((xa_be_x64_sh_slot_touch([9, "rt_alloc"], -40, None) is None))
                )
            )
        )
    )
    grow_ok = (
        (
            (
                (
                    (
                        (
                            (
                                al_bool((not al_truthy(xa_be_x64_gs_grow_p([11, 4, 8]))))
                                if al_truthy(xa_be_x64_sh_rbp_escape_p([71, 70056, 5]))
                                else None
                            )
                            if al_truthy(xa_be_x64_gs_grow_p([177, 4]))
                            else None
                        )
                        if al_truthy(xa_be_x64_gs_grow_p([73, 5, -16, 4]))
                        else None
                    )
                    if al_truthy(xa_be_x64_gs_grow_p([72, 5, -16, 4]))
                    else None
                )
                if al_truthy(xa_be_x64_gs_grow_p([14, 4, 4, -64]))
                else None
            )
            if al_truthy(xa_be_x64_gs_grow_p([24, 4, 0]))
            else None
        )
        if al_truthy(xa_be_x64_gs_grow_p([11, 4, -8]))
        else None
    )
    nl_slot_in = [
        [0, "xfn_nl_slot"],
        [18, 5],
        [1, 5, 4],
        [20, 0],
        [12, 4, 48],
        [3, 5, -40, 7],
        [0, ".L1"],
        [10, 6, 0],
        [5, "ne", ".Ls"],
        [10, 2, 10],
        [5, "ae", "xjtd_0"],
        [3, 5, -40, 1],
        [15, 11, "xjtbl_0"],
        [44, 11, 11, 2],
        [60, 11],
        [0, ".Ls"],
        [3, 5, -40, 8],
        [7, ".Lt"],
        [0, "xjtd_0"],
        [2, 0, 5, -40],
        [1, 4, 5],
        [19, 5],
        [21],
        [0, ".Lt"],
        [2, 0, 5, -40],
        [1, 4, 5],
        [19, 5],
        [21]
    ]
    nl_slot_ok = al_equal(xa_be_x64_stub_hoist(nl_slot_in, None, None, -1000000000), nl_slot_in)
    nl_r11_in = [
        [0, "xfn_nl_r11"],
        [18, 5],
        [1, 5, 4],
        [20, 0],
        [12, 4, 16],
        [0, ".L1"],
        [10, 6, 0],
        [5, "ne", ".Ls"],
        [7, "xjtd_0"],
        [0, ".Ls"],
        [4, 11, 999],
        [7, ".Lt"],
        [0, "xjtd_0"],
        [1, 0, 11],
        [1, 4, 5],
        [19, 5],
        [21],
        [0, ".Lt"],
        [1, 0, 11],
        [1, 4, 5],
        [19, 5],
        [21]
    ]
    nl_r11_ok = al_equal(xa_be_x64_stub_hoist(nl_r11_in, None, None, -1000000000), nl_r11_in)
    nl_gs_call_in = [
        [0, "xfn_nl_gsc"],
        [70, 11, 504],
        [22, 4, 11],
        [5, "be", "rt_sb_stack_err"],
        [10, 2, 10],
        [5, "ae", "xjtd_0"],
        [18, 5],
        [1, 5, 4],
        [20, 0],
        [12, 4, 16],
        [9, "rt_b_cons"],
        [1, 4, 5],
        [19, 5],
        [21],
        [0, "xjtd_0"],
        [9, "rt_b_cons"],
        [21]
    ]
    nl_gs_call_ok = al_equal(xa_be_x64_guard_sink(nl_gs_call_in, cmod0), nl_gs_call_in)
    nl_gs_fl_in = [
        [0, "xfn_nl_gsf"],
        [70, 11, 504],
        [22, 4, 11],
        [5, "be", "rt_sb_stack_err"],
        [10, 7, 0],
        [5, "e", ".Lret"],
        [10, 6, 5],
        [18, 5],
        [1, 5, 4],
        [20, 0],
        [7, "xjtd_0"],
        [0, "xjtd_0"],
        [76, "g", 0, 7],
        [1, 4, 5],
        [19, 5],
        [21],
        [0, ".Lret"],
        [4, 0, 0],
        [21]
    ]
    nl_gs_fl_ok = al_equal(xa_be_x64_guard_sink(nl_gs_fl_in, cmod0), nl_gs_fl_in)
    fx_oks = xa_be_x64_steady_selftest_fx(cmod0, gc_pro)
    fx_guard_ok = nth(0, fx_oks)
    fx_sete_ok = nth(1, fx_oks)
    xt_ok = nth(2, fx_oks)
    fx_groot_in = None
    if (not al_truthy(hoist_ok)):
        return sym("stub-hoist")
    elif (not al_truthy(spin_ok)):
        return sym("stub-hoist-spin-pause")
    elif (not al_truthy(jrf_ok)):
        return sym("join-reload-fwd")
    elif (not al_truthy(rtc_ok)):
        return sym("rt-tailcall")
    elif (not al_truthy(gs_ok)):
        return sym("guard-sink")
    elif (not al_truthy(gs_call_ok)):
        return sym("guard-sink-call-reach")
    elif (not al_truthy(gc_ok)):
        return sym("stub-hoist-gc-root-slot")
    elif (not al_truthy(raw_ok)):
        return sym("stub-hoist-raw-slot")
    elif (not al_truthy(sib_ok)):
        return sym("slot-touch-sib-rbp")
    elif (not al_truthy(grow_ok)):
        return sym("guard-sink-rsp-write")
    elif (not al_truthy(nl_slot_ok)):
        return sym("stub-hoist-nonlocal-slot")
    elif (not al_truthy(nl_r11_ok)):
        return sym("stub-hoist-nonlocal-r11")
    elif (not al_truthy(nl_gs_call_ok)):
        return sym("guard-sink-nonlocal-call")
    elif (not al_truthy(nl_gs_fl_ok)):
        return sym("guard-sink-nonlocal-flags")
    elif (not al_truthy(fx_guard_ok)):
        return sym("stub-hoist-fx-guard-r1")
    elif (not al_truthy(fx_sete_ok)):
        return sym("stub-hoist-sete-narrow")
    elif (not al_truthy(xt_ok)):
        return sym("fix-ext-jcc-stripped-frame")
    elif (not al_truthy(xa_be_x64_steady_ovf_r11_ok_p())):
        return sym("tc-ovf-r11-dead-cfg")
    else:
        return True

# Verify `xa-be-x64-tc-ovf-leaf-fwd` drops trailing dead `(70 11 600)` across `test`/`jcc`, keeps live `r11`,
# and never treats `bsr`/`bsf` (ops 78/139, destination unchanged on zero source on AMD) as killing `r11`.
# local
def xa_be_x64_steady_ovf_r11_ok_p():
    ir_dead = [
        [0, "xfn_d"],
        [70, 11, 600],
        [3, 5, -96, 11],
        [150, 200, 0],
        [29, 7, 7],
        [5, "ne", ".Lt"],
        [2, 0, 5, -96],
        [21],
        [0, ".Lt"],
        [1, 6, 7],
        [9, "rt_err_i64_val"]
    ]
    out_dead = xa_be_x64_tc_ovf_leaf_fwd(ir_dead)
    ir_live = [
        [0, "xfn_l"],
        [70, 11, 600],
        [3, 5, -96, 11],
        [150, 200, 0],
        [29, 7, 7],
        [5, "ne", ".Lt"],
        [2, 0, 5, -96],
        [21],
        [0, ".Lt"],
        [1, 0, 11],
        [21]
    ]
    out_live = xa_be_x64_tc_ovf_leaf_fwd(ir_live)
    ir_bsr = [[0, "xfn_b"], [70, 11, 600], [3, 5, -96, 11], [78, 11, 7], [1, 0, 11], [21]]
    out_bsr = xa_be_x64_tc_ovf_leaf_fwd(ir_bsr)
    return (
        (
            (
                (
                    (
                        al_bool((not al_truthy(xa_be_x64_r11_dead_cfg_p([[1, 0, 7]], {}, None))))
                        if al_truthy(xa_be_x64_ir_has_exact_op_p(out_bsr, [70, 11, 600]))
                        else None
                    )
                    if al_truthy(xa_be_x64_ir_has_exact_op_p(out_live, [70, 0, 600]))
                    else None
                )
                if al_truthy(xa_be_x64_ir_has_exact_op_p(out_live, [70, 11, 600]))
                else None
            )
            if al_truthy(xa_be_x64_ir_has_exact_op_p(out_dead, [70, 0, 600]))
            else None
        )
        if (not al_truthy(xa_be_x64_ir_has_exact_op_p(out_dead, [70, 11, 600])))
        else None
    )

# Fixnum-guard R1 preservation, sete-narrow refusal, and `xa-be-x64-fix-ext-jcc` stripped-frame xt tests; returns
# `(fx-guard-ok fx-sete-ok xt-ok)` for `xa-be-x64-steady-selftest`.
def xa_be_x64_steady_selftest_fx(cmod0, gc_pro):
    fx_groot_in = xa_append_fast(
        gc_pro,
        [
            [0, ".L1"],
            [1, 0, 7],
            [4, 11, 3],
            [37, 0, 11],
            [13, 0, 7],
            [5, "e", ".Ls"],
            [142, 5, -24, 7],
            [9, "rt_b_cons"],
            [7, ".Lt"],
            [0, ".Ls"],
            [3, 5, -24, 0],
            [7, ".Lt"],
            [0, ".Lt"],
            [9, "rt_b_cons"],
            [1, 4, 5],
            [19, 5],
            [21]
        ]
    )
    fx_or_in = xa_append_fast(
        gc_pro,
        [
            [0, ".L1"],
            [1, 0, 7],
            [25, 0, 6],
            [13, 0, 7],
            [5, "e", ".Ls"],
            [4, 8, 7],
            [9, "rt_b_cons"],
            [7, ".Lend"],
            [0, ".Ls"],
            [4, 8, 16],
            [7, ".Lt"],
            [0, ".Lt"],
            [3, 5, -24, 6],
            [9, "rt_b_cons"],
            [0, ".Lend"],
            [1, 4, 5],
            [19, 5],
            [21]
        ]
    )
    fx_and_in = xa_append_fast(
        gc_pro,
        [
            [0, ".L1"],
            [1, 0, 7],
            [31, 0, 7],
            [28, 0, 0],
            [5, "ne", ".Ls"],
            [4, 8, 7],
            [9, "rt_b_cons"],
            [7, ".Lend"],
            [0, ".Ls"],
            [4, 8, 16],
            [7, ".Lend"],
            [0, ".Lend"],
            [1, 4, 5],
            [19, 5],
            [21]
        ]
    )
    fx_rld_in = xa_append_fast(
        gc_pro,
        [
            [0, ".L1"],
            [3, 5, -56, 7],
            [2, 1, 5, -56],
            [13, 1, 7],
            [5, "e", ".Ls"],
            [4, 8, 7],
            [9, "rt_b_cons"],
            [7, ".Lend"],
            [0, ".Ls"],
            [4, 8, 16],
            [7, ".Lt"],
            [0, ".Lt"],
            [2, 0, 5, -56],
            [9, "rt_b_cons"],
            [0, ".Lend"],
            [1, 4, 5],
            [19, 5],
            [21]
        ]
    )
    fx_impl_in = xa_append_fast(
        gc_pro,
        [
            [0, ".L1"],
            [1, 0, 7],
            [1, 1, 0],
            [31, 1, 7],
            [140, "e", 2],
            [141, 2],
            [28, 2, 2],
            [5, "ne", ".Ls"],
            [4, 3, 7],
            [7, ".Lend"],
            [0, ".Ls"],
            [1, 3, 0],
            [7, ".Lt"],
            [0, ".Lt"],
            [9, "rt_b_cons"],
            [0, ".Lend"],
            [1, 4, 5],
            [19, 5],
            [21]
        ]
    )
    fx_impl2_in = xa_append_fast(
        gc_pro,
        [
            [0, ".L1"],
            [1, 6, 7],
            [4, 11, 3],
            [37, 6, 11],
            [1, 1, 6],
            [31, 1, 7],
            [140, "e", 2],
            [141, 2],
            [7, ".L2"],
            [0, ".L2"],
            [28, 2, 2],
            [5, "ne", ".Ls"],
            [4, 8, 7],
            [7, ".Lend"],
            [0, ".Ls"],
            [1, 8, 6],
            [7, ".Lt"],
            [0, ".Lt"],
            [3, 5, -24, 8],
            [9, "rt_b_cons"],
            [0, ".Lend"],
            [1, 4, 5],
            [19, 5],
            [21]
        ]
    )
    fx_rawslot_in = [
        [0, "xfn_p"],
        [18, 5],
        [1, 5, 4],
        [20, 4],
        [20, 7],
        [20, 7],
        [20, 7],
        [20, 7],
        [12, 4, 16],
        [0, ".L1"],
        [1, 0, 7],
        [4, 11, 3],
        [37, 0, 11],
        [13, 0, 7],
        [5, "e", ".Ls"],
        [3, 5, -56, 6],
        [9, "rt_b_cons"],
        [7, ".Lend"],
        [0, ".Ls"],
        [3, 5, -56, 0],
        [7, ".Lt"],
        [0, ".Lt"],
        [4, 2, 8],
        [2, 1, 5, -56],
        [3, 5, -40, 1],
        [9, "rt_b_cons"],
        [0, ".Lend"],
        [1, 4, 5],
        [19, 5],
        [21]
    ]
    fx_guard_ok = (
        al_equal(xa_be_x64_stub_hoist(fx_groot_in, None, None, -1000000000), fx_groot_in) and
        (
            al_equal(xa_be_x64_stub_hoist(fx_or_in, None, None, -1000000000), fx_or_in) and
            (
                al_equal(xa_be_x64_stub_hoist(fx_and_in, None, None, -1000000000), fx_and_in) and
                (
                    al_equal(xa_be_x64_stub_hoist(fx_rld_in, None, None, -1000000000), fx_rld_in) and
                    (
                        al_equal(xa_be_x64_stub_hoist(fx_impl_in, None, None, -1000000000), fx_impl_in) and
                        (
                            al_equal(xa_be_x64_stub_hoist(fx_impl2_in, None, None, -1000000000), fx_impl2_in) and
                            al_equal(xa_be_x64_stub_hoist(fx_rawslot_in, None, None, -1000000000), fx_rawslot_in)
                        )
                    )
                )
            )
        )
    )
    fx_sete_g_in = xa_append_fast(
        gc_pro,
        [
            [0, ".L1"],
            [1, 0, 7],
            [1, 1, 0],
            [31, 1, 7],
            [140, "e", 2],
            [141, 2],
            [28, 2, 2],
            [5, "g", ".Ls"],
            [4, 3, 7],
            [7, ".Lend"],
            [0, ".Ls"],
            [1, 3, 0],
            [7, ".Lt"],
            [0, ".Lt"],
            [9, "rt_b_cons"],
            [0, ".Lend"],
            [1, 4, 5],
            [19, 5],
            [21]
        ]
    )
    fx_sete_ld_in = xa_append_fast(
        gc_pro,
        [
            [0, ".L1"],
            [1, 0, 7],
            [1, 1, 0],
            [31, 1, 7],
            [140, "e", 2],
            [141, 2],
            [28, 2, 2],
            [5, "ne", ".Ls"],
            [4, 3, 7],
            [7, ".Lend"],
            [0, ".Ls"],
            [2, 3, 5, -24],
            [7, ".Lt"],
            [0, ".Lt"],
            [9, "rt_b_cons"],
            [0, ".Lend"],
            [1, 4, 5],
            [19, 5],
            [21]
        ]
    )
    fx_sete_cmov_in = xa_append_fast(
        gc_pro,
        [
            [0, ".L1"],
            [1, 0, 7],
            [1, 1, 0],
            [31, 1, 7],
            [140, "e", 2],
            [141, 2],
            [7, ".L2"],
            [0, ".L2"],
            [76, "ne", 2, 6],
            [28, 2, 2],
            [5, "ne", ".Ls"],
            [4, 3, 7],
            [7, ".Lend"],
            [0, ".Ls"],
            [1, 3, 0],
            [7, ".Lt"],
            [0, ".Lt"],
            [9, "rt_b_cons"],
            [0, ".Lend"],
            [1, 4, 5],
            [19, 5],
            [21]
        ]
    )
    fx_sete_wk_in = xa_append_fast(
        gc_pro,
        [
            [0, ".L1"],
            [1, 0, 7],
            [1, 1, 0],
            [31, 1, 7],
            [140, "e", 2],
            [141, 2],
            [7, ".L2"],
            [0, ".L2"],
            [2, 0, 5, -24],
            [28, 2, 2],
            [5, "ne", ".Ls"],
            [4, 3, 7],
            [7, ".Lend"],
            [0, ".Ls"],
            [1, 3, 0],
            [7, ".Lt"],
            [0, ".Lt"],
            [9, "rt_b_cons"],
            [0, ".Lend"],
            [1, 4, 5],
            [19, 5],
            [21]
        ]
    )
    fx_sete_ok = (
        (
            (
                xa_be_x64_ir_has_exact_op_p(xa_be_x64_stub_hoist(fx_sete_wk_in, None, None, -1000000000), [5, "ne", ".Lt"])
                if al_truthy(xa_be_x64_ir_has_exact_op_p(xa_be_x64_stub_hoist(fx_sete_cmov_in, None, None, -1000000000), [5, "ne", ".Lt"]))
                else None
            )
            if al_truthy(xa_be_x64_ir_has_exact_op_p(xa_be_x64_stub_hoist(fx_sete_ld_in, None, None, -1000000000), [5, "ne", ".Lt"]))
            else None
        )
        if al_truthy(xa_be_x64_ir_has_exact_op_p(xa_be_x64_stub_hoist(fx_sete_g_in, None, None, -1000000000), [5, "g", ".Lt"]))
        else None
    )
    xt_in = [[0, "xfn_xt"], [28, 7, 7], [5, "e", ".Ltail"], [4, 0, 7], [21], [0, ".Ltail"], [7, "rt_b_map_get"]]
    xt_fr = [
        sym("x64-frame"),
        None,
        None,
        0,
        0,
        0,
        0,
        None,
        None,
        {},
        -32,
        -48,
        -64,
        -80,
        96,
        96,
        {},
        None,
        {},
        None,
        0,
        0,
        {},
        0,
        0,
        {}
    ]
    xt_ok = (
        al_equal(head(xa_be_x64_fix_ext_jcc(xt_in, xt_fr, cmod0, None)), xt_in) and
        al_bool((not al_truthy(xa_be_x64_ir_has_exact_op_p(head(xa_be_x64_fix_ext_jcc(xt_in, xt_fr, cmod0, True)), [5, "e", ".Ltail"]))))
    )
    return [fx_guard_ok, fx_sete_ok, xt_ok]

# Self-test the x86-64 >4 KiB frame-sized stack guard emission (plus <=4 KiB 3-inst fast guard preservation)
# and strict guard-checker enforcement of minimum frame size and skip-target matching.
def xa_be_x64_guard_selftest(cmod0):
    pr = xa_air_parse_str("(air-module x64_sg_mod (attrs privileged)\n                  (func bigf_alloca ((x i64)) -> (i64)\n                    (attrs (effects read write) (caps))\n                    (block entry ((x i64))\n                      (= (buf ptr) (l.alloca (i 8192)))\n                      (l.store (type i64) buf (i 0) x)\n                      (= (v i64) (l.load (type i64) buf (i 0)))\n                      (ret v)))\n                  (func smallf_alloca ((x i64)) -> (i64)\n                    (attrs (effects read write) (caps))\n                    (block entry ((x i64))\n                      (= (buf ptr) (l.alloca (i 64)))\n                      (l.store (type i64) buf (i 0) x)\n                      (= (v i64) (l.load (type i64) buf (i 0)))\n                      (ret v))))")
    m = (tail(pr) if al_truthy(head(pr)) else None)
    fmap = map_put(map_put({}, "bigf_alloca", ["xfn_bigf_alloca", "xclo_bigf_alloca", 1]), "smallf_alloca", ["xfn_smallf_alloca", "xclo_smallf_alloca", 1])
    cr = (xa_air_err("parse") if (m is None) else xa_be_x64_compile_mod_opts(m, fmap, cmod0, None, True))
    irs = (None if al_truthy(xa_air_err_p(cr)) else nth(0, tail(cr)))
    big_ir = (nth(0, irs) if pairp(irs) else None)
    sml_ir = (nth(1, irs) if (pairp(irs) and pairp(tail(irs))) else None)
    bad_fast = xa_be_x64_check_ir_full(
        [[0, "xfn_bf"], [70, 11, 504], [22, 4, 11], [5, "be", "rt_sb_stack_err"], [21]],
        None,
        0,
        None,
        8208
    )
    bad_small = xa_be_x64_check_ir_full(
        [
            [0, "xfn_bs"],
            [70, 11, 504],
            [28, 11, 11],
            [5, "e", ".Lsg_0"],
            [11, 11, 4112],
            [5, "b", "rt_sb_stack_err"],
            [22, 4, 11],
            [5, "be", "rt_sb_stack_err"],
            [0, ".Lsg_0"],
            [21]
        ],
        None,
        0,
        None,
        8208
    )
    bad_skip = xa_be_x64_check_ir_full(
        [
            [0, "xfn_bk"],
            [70, 11, 504],
            [28, 11, 11],
            [5, "e", ".Lwrong"],
            [11, 11, 8208],
            [5, "b", "rt_sb_stack_err"],
            [22, 4, 11],
            [5, "be", "rt_sb_stack_err"],
            [0, ".Lsg_0"],
            [21]
        ],
        None,
        0,
        None,
        8208
    )
    ok_big = xa_be_x64_check_ir_full(
        [
            [0, "xfn_ok"],
            [70, 11, 504],
            [28, 11, 11],
            [5, "e", ".Lsg_0"],
            [11, 11, 8208],
            [5, "b", "rt_sb_stack_err"],
            [22, 4, 11],
            [5, "be", "rt_sb_stack_err"],
            [0, ".Lsg_0"],
            [21]
        ],
        None,
        0,
        None,
        8208
    )
    ok_al16 = xa_be_x64_check_ir_full([[51], [0, "rt_al16"], [21]], None, 0, True, 0)
    ok_al32 = xa_be_x64_check_ir_full([[191], [0, "rt_al32"], [21]], None, 0, True, 0)
    bad_al = xa_be_x64_check_ir_full([[51], [21]], None, 0, True, 0)
    ok = (
        (
            (
                (
                    (
                        (
                            (
                                (
                                    (
                                        (
                                            (
                                                (
                                                    (
                                                        (
                                                            (al_bool((head(bad_al) is None)) if al_truthy(head(ok_al32)) else None)
                                                            if al_truthy(head(ok_al16))
                                                            else None
                                                        )
                                                        if al_truthy(head(ok_big))
                                                        else None
                                                    )
                                                    if (head(bad_skip) is None)
                                                    else None
                                                )
                                                if (head(bad_small) is None)
                                                else None
                                            )
                                            if (head(bad_fast) is None)
                                            else None
                                        )
                                        if (not al_truthy(xa_be_x64_ir_has_exact_op_p(sml_ir, [5, "b", "rt_sb_stack_err"])))
                                        else None
                                    )
                                    if (not al_truthy(xa_be_x64_ir_has_exact_op_p(sml_ir, [28, 11, 11])))
                                    else None
                                )
                                if al_truthy(xa_be_x64_chk_guard_at_p(tail(sml_ir), 0))
                                else None
                            )
                            if pairp(sml_ir)
                            else None
                        )
                        if al_truthy(xa_be_x64_ir_has_exact_op_p(big_ir, [5, "b", "rt_sb_stack_err"]))
                        else None
                    )
                    if al_truthy(xa_be_x64_ir_has_exact_op_p(big_ir, [28, 11, 11]))
                    else None
                )
                if al_truthy(xa_be_x64_chk_guard_at_p(tail(big_ir), 8208))
                else None
            )
            if pairp(big_ir)
            else None
        )
        if (not al_truthy(xa_air_err_p(cr)))
        else None
    )
    if al_truthy(ok):
        return True
    else:
        return [
            sym("cr"),
            al_bool((not al_truthy(xa_air_err_p(cr)))),
            sym("big"),
            (xa_be_x64_chk_guard_at_p(tail(big_ir), 8208) if pairp(big_ir) else None),
            sym("sml"),
            (xa_be_x64_chk_guard_at_p(tail(sml_ir), 0) if pairp(sml_ir) else None),
            sym("bf"),
            head(bad_fast),
            sym("bs"),
            head(bad_small),
            sym("bk"),
            head(bad_skip),
            sym("ok"),
            head(ok_big)
        ]

# Count post-prologue nil-scrub stores `(142 5 off 7)` (`off < -8`) appearing after the first local label.
# local
def xa_be_x64_count_body_nil_scrubs(xs, seen_lbl, acc):
    if (xs is None):
        return acc
    else:
        ins = head(xs)
        op = head(ins)
        sl = (
            seen_lbl
            if al_truthy(seen_lbl)
            else (xa_be_x64_peep_local_lbl_p(nth(1, ins)) if al_num_eq(op, 0) else None)
        )
        hit = (
            (
                al_bool(al_num_eq(op, 142)) and
                (
                    al_bool(al_num_eq(nth(1, ins), 5)) and
                    (al_bool((nth(2, ins) < -8)) and al_equal(nth(3, ins), 7))
                )
            )
            if al_truthy(sl)
            else None
        )
        return xa_be_x64_count_body_nil_scrubs(tail(xs), sl, (al_wrap((acc + 1)) if al_truthy(hit) else acc))

# Verify loop-header dead GC-slot scrubbing declines fast RA (no backward liveness) and safepoint-free loops,
# while still scrubbing dead assigned GC slots on allocating loops. Raises on failure.
def xa_be_x64_backedge_scrub_selftest():
    src = "(air-module bs_scrub\n              (func f_pure_lp ((x val) (n i64)) -> (val)\n                (attrs (effects read write alloc move hp trap div) (caps))\n                (block entry ((x val) (n i64))\n                  (= (a val) (call.rt (sym rt_b_cons) x x))\n                  (= (b val) (call.rt (sym rt_b_cons) a x))\n                  (= (c val) (call.rt (sym rt_b_cons) b a))\n                  (= (d val) (call.rt (sym rt_b_cons) c b))\n                  (= (e val) (call.rt (sym rt_b_cons) d c))\n                  (= (f1 val) (call.rt (sym rt_b_cons) e a))\n                  (= (f2 val) (call.rt (sym rt_b_cons) f1 b))\n                  (= (f3 val) (call.rt (sym rt_b_cons) f2 c))\n                  (= (f4 val) (call.rt (sym rt_b_cons) f3 d))\n                  (jump (lh (i 0) (i 0))))\n                (block lh ((i i64) (acc i64)) (attrs loop-header)\n                  (= (c0 b1) (l.ge i n))\n                  (br c0 exit body))\n                (block body ()\n                  (= (ni i64) (l.add i (i 1)))\n                  (= (na i64) (l.xor acc ni))\n                  (jump (lh ni na)))\n                (block exit ()\n                  (= (r val) (call.rt (sym rt_b_cons) x x))\n                  (ret r)))\n              (func f_fast_edge ((x val) (n i64)) -> (val)\n                (attrs (effects read write alloc move hp trap div) (caps))\n                (block entry ((x val) (n i64))\n                  (= (k val) (call.rt (sym rt_b_cons) x x))\n                  (jump (lh (i 0) x)))\n                (block lh ((i i64) (acc val)) (attrs loop-header)\n                  (= (c b1) (l.ge i n))\n                  (br c exit body))\n                (block body ()\n                  (= (u val) (call.rt (sym rt_b_cons) acc acc))\n                  (= (ni i64) (l.add i (i 1)))\n                  (= (eq2 b1) (l.eq i (i 2)))\n                  (br eq2 (lh ni k) (lh ni u)))\n                (block exit ()\n                  (ret acc)))\n              (func f_alloc_lp ((x val) (n i64)) -> (val)\n                (attrs (effects read write alloc move hp trap div) (caps))\n                (block entry ((x val) (n i64))\n                  (jump (lh (i 0) x)))\n                (block lh ((i i64) (acc val)) (attrs loop-header)\n                  (= (c b1) (l.ge i n))\n                  (br c exit body))\n                (block body ()\n                  (= (t1 val) (call.rt (sym rt_b_cons) acc acc))\n                  (= (t2 val) (call.rt (sym rt_b_cons) t1 acc))\n                  (= (t3 val) (call.rt (sym rt_b_cons) t2 acc))\n                  (= (t4 val) (call.rt (sym rt_b_cons) t3 acc))\n                  (= (t5 val) (call.rt (sym rt_b_cons) t4 acc))\n                  (= (t6 val) (call.rt (sym rt_b_cons) t5 t1))\n                  (= (t7 val) (call.rt (sym rt_b_cons) t6 t2))\n                  (= (t8 val) (call.rt (sym rt_b_cons) t7 t3))\n                  (= (t9 val) (call.rt (sym rt_b_cons) t8 t4))\n                  (= (ni i64) (l.add i (i 1)))\n                  (jump (lh ni t9)))\n                (block exit ()\n                  (ret acc))))"
    pr = xa_air_parse_str(src)
    r_full = (
        xa_be_x64_compile_mod(tail(pr), {}, xa_cmod_new(), None)
        if al_truthy(head(pr))
        else xa_air_err("bs parse")
    )
    r_fast = (
        xa_be_x64_compile_mod(tail(pr), {}, xa_cmod_new(), True)
        if al_truthy(head(pr))
        else xa_air_err("bs parse")
    )
    irs_full = (None if al_truthy(xa_air_err_p(r_full)) else nth(0, tail(r_full)))
    irs_fast = (None if al_truthy(xa_air_err_p(r_fast)) else nth(0, tail(r_fast)))
    if (pairp(irs_full) and
        pairp(irs_fast) and
        al_num_eq(xa_be_x64_count_body_nil_scrubs(nth(0, irs_full), None, 0), 0) and
        al_num_eq(xa_be_x64_count_body_nil_scrubs(nth(1, irs_fast), None, 0), 0) and
        (xa_be_x64_count_body_nil_scrubs(nth(2, irs_full), None, 0) > 0)):
        return True
    else:
        raise RuntimeError(("x64 selftest: backedge scrub: " + str([
    (r_full if al_truthy(xa_air_err_p(r_full)) else sym("ok")),
    (r_fast if al_truthy(xa_air_err_p(r_fast)) else sym("ok")),
    (xa_be_x64_count_body_nil_scrubs(nth(0, irs_full), None, 0) if pairp(irs_full) else -1),
    (xa_be_x64_count_body_nil_scrubs(nth(1, irs_fast), None, 0) if pairp(irs_fast) else -1),
    (xa_be_x64_count_body_nil_scrubs(nth(2, irs_full), None, 0) if pairp(irs_full) else -1)
])))

# Comprehensive built-in self-test covering runtime ABIs, full/fast RA codegen, SIMD/FP/atomics,
# arenas/catches, privileged ops, SIB addressing, branch fusion, jump tables, and frameless retry.
# Main entry point of x86-64 backend selftest: parses an AIR-L test module and cascades check batches.
def xa_be_x64_selftest():
    _jtbl_mask_check = xa_be_x64_jtbl_mask_selftest()
    _bs_scrub_check = xa_be_x64_backedge_scrub_selftest()
    _peep_sext_check = xa_be_x64_peep_sext_selftest()
    _peep_ctz_check = xa_be_x64_peep_ctz_selftest()
    _rotate_check = xa_be_x64_rotate_selftest()
    _mmio_check = xa_be_x64_mmio_selftest()
    _crf_demote_check = xa_be_x64_crf_demote_selftest()
    _nhr_harden_check = xa_be_x64_nhr_harden_selftest()
    _dss_nhr_check = xa_be_x64_dss_nhr_selftest()
    _vsib_check = xa_be_x64_vsib_selftest()
    _raw_mv_peep_check = xa_be_x64_raw_mv_peep_selftest()
    _noop_tmpsave_check = xa_be_x64_noop_tmpsave_selftest()
    _word_abi_check = xa_word_abi_selftest()
    abi_vec = xa_be_x64_rt_abi("rt_b_vec")
    abi_cons = xa_be_x64_rt_abi("rt_b_cons")
    abi_fxadd = xa_be_x64_rt_abi("rt_b_fx_add")
    abi_vsum = xa_be_x64_rt_abi("rt_b_i64_vec_sum")
    abi_auw = xa_be_x64_rt_abi("rt_arena_unwind_to")
    abi_self = xa_be_x64_rt_abi("rt_b_self")
    abi_unk = xa_be_x64_rt_abi("rt_b_custom_unknown")
    abi_schk = xa_be_x64_rt_abi("rt_slice_chk")
    abi_srstr = xa_be_x64_rt_abi("rt_str_range_to_str")
    abi_srsym = xa_be_x64_rt_abi("rt_str_range_to_sym")
    abi_mgsr = xa_be_x64_rt_abi("rt_map_get_str_range")
    abi_sreq = xa_be_x64_rt_abi("rt_str_range_eq")
    abi_nump = xa_be_x64_rt_abi("rt_b_numberp")
    abi_v2i = xa_be_x64_rt_abi("rt_val_to_i64")
    abi_i2v = xa_be_x64_rt_abi("rt_i64_to_val")
    abi_fbox = xa_be_x64_rt_abi("rt_f64_box_slow")
    abi_rst = xa_be_x64_rt_abi("rt_b_recv_stash_take")
    abi_rsp = xa_be_x64_rt_abi("rt_b_recv_stash_put")
    abi_rdl = xa_be_x64_rt_abi("rt_b_recv_deadline")
    abi_rmb = xa_be_x64_rt_abi("rt_b_recv_mbox_raw")
    abi_par = xa_be_x64_rt_abi("rt_b_par_run")
    abi_fut = xa_be_x64_rt_abi("rt_b_future")
    abi_frc = xa_be_x64_rt_abi("rt_b_force")
    abi_spw = xa_be_x64_rt_abi("rt_b_spawn")
    abi_snd = xa_be_x64_rt_abi("rt_b_send")
    abi_rcv = xa_be_x64_rt_abi("rt_b_recv")
    abi_rtm = xa_be_x64_rt_abi("rt_b_recv_timeout")
    abi_mon = xa_be_x64_rt_abi("rt_b_monitor")
    abi_pmp = xa_be_x64_rt_abi("rt_b_pmap")
    abi_pmv = xa_be_x64_rt_abi("rt_b_pmap_vec")
    abi_pfd = xa_be_x64_rt_abi("rt_b_pfold")
    abi_hmc = xa_be_x64_rt_abi("rt_b_hmac_sha256")
    hijack_fm = map_put(map_put({}, "__xa_b_bogus", ["xfn_evil2", "xclo_evil2", 1]), "__xa_b_car", ["xfn_evil", "xclo_evil", 1])
    return xa_be_x64_selftest_c2([
        _jtbl_mask_check,
        abi_vec,
        abi_cons,
        abi_fxadd,
        abi_vsum,
        abi_auw,
        abi_self,
        abi_unk,
        abi_schk,
        abi_srstr,
        abi_srsym,
        abi_mgsr,
        abi_sreq,
        abi_nump,
        abi_v2i,
        abi_i2v,
        abi_fbox,
        abi_rst,
        abi_rsp,
        abi_rdl,
        abi_rmb,
        abi_par,
        abi_fut,
        abi_frc,
        abi_spw,
        abi_snd,
        abi_rcv,
        abi_rtm,
        abi_mon,
        abi_pmp,
        abi_pmv,
        abi_pfd,
        abi_hmc,
        hijack_fm
    ])

# Continuation #1 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks.
def xa_be_x64_selftest_c2(s):
    _jtbl_mask_check = s[0]
    abi_vec = s[1]
    abi_cons = s[2]
    abi_fxadd = s[3]
    abi_vsum = s[4]
    abi_auw = s[5]
    abi_self = s[6]
    abi_unk = s[7]
    abi_schk = s[8]
    abi_srstr = s[9]
    abi_srsym = s[10]
    abi_mgsr = s[11]
    abi_sreq = s[12]
    abi_nump = s[13]
    abi_v2i = s[14]
    abi_i2v = s[15]
    abi_fbox = s[16]
    abi_rst = s[17]
    abi_rsp = s[18]
    abi_rdl = s[19]
    abi_rmb = s[20]
    abi_par = s[21]
    abi_fut = s[22]
    abi_frc = s[23]
    abi_spw = s[24]
    abi_snd = s[25]
    abi_rcv = s[26]
    abi_rtm = s[27]
    abi_mon = s[28]
    abi_pmp = s[29]
    abi_pmv = s[30]
    abi_pfd = s[31]
    abi_hmc = s[32]
    hijack_fm = s[33]
    abi_ok = (
        al_equal(nth(2, abi_vec), True) and
        (
            al_eq(nth(5, abi_vec), sym("variadic")) and
            (
                al_equal(nth(3, abi_vec), True) and
                (
                    al_bool((nth(2, abi_cons) is None)) and
                    (
                        al_eq(nth(5, abi_cons), sym("fixed")) and
                        (
                            al_equal(nth(1, abi_cons), 2) and
                            (
                                al_bool((nth(2, abi_fxadd) is None)) and
                                (
                                    al_bool((nth(3, abi_fxadd) is None)) and
                                    (
                                        al_equal(nth(3, abi_vsum), True) and
                                        (
                                            al_equal(nth(3, abi_self), True) and
                                            (
                                                al_bool((nth(3, abi_auw) is None)) and
                                                (
                                                    al_bool((nth(2, abi_unk) is None)) and
                                                    (
                                                        al_equal(nth(3, abi_unk), True) and
                                                        (
                                                            al_bool(al_num_eq(xa_list_len(nth(4, abi_unk)), 25)) and
                                                            (
                                                                al_equal(nth(1, abi_schk), 3) and
                                                                (
                                                                    al_bool((nth(2, abi_schk) is None)) and
                                                                    (
                                                                        al_bool((nth(3, abi_schk) is None)) and
                                                                        (
                                                                            al_equal(nth(1, abi_srstr), 3) and
                                                                            (
                                                                                al_bool((nth(2, abi_srstr) is None)) and
                                                                                (
                                                                                    al_equal(nth(3, abi_srstr), True) and
                                                                                    (
                                                                                        al_equal(nth(1, abi_srsym), 3) and
                                                                                        (
                                                                                            al_bool((nth(2, abi_srsym) is None)) and
                                                                                            (
                                                                                                al_equal(nth(3, abi_srsym), True) and
                                                                                                (
                                                                                                    al_equal(nth(1, abi_mgsr), 4) and
                                                                                                    (
                                                                                                        al_bool((nth(2, abi_mgsr) is None)) and
                                                                                                        (
                                                                                                            al_bool((nth(3, abi_mgsr) is None)) and
                                                                                                            (
                                                                                                                al_equal(nth(1, abi_sreq), 4) and
                                                                                                                (
                                                                                                                    al_bool((nth(2, abi_sreq) is None)) and
                                                                                                                    (
                                                                                                                        al_bool((nth(3, abi_sreq) is None)) and
                                                                                                                        (
                                                                                                                            al_equal(nth(1, abi_nump), 1) and
                                                                                                                            (
                                                                                                                                al_bool((nth(2, abi_nump) is None)) and
                                                                                                                                (
                                                                                                                                    al_bool((nth(3, abi_nump) is None)) and
                                                                                                                                    (
                                                                                                                                        al_equal(nth(1, abi_v2i), 1) and
                                                                                                                                        (
                                                                                                                                            al_bool((nth(2, abi_v2i) is None)) and
                                                                                                                                            (
                                                                                                                                                al_bool((nth(3, abi_v2i) is None)) and
                                                                                                                                                (
                                                                                                                                                    al_equal(nth(1, abi_i2v), 1) and
                                                                                                                                                    (
                                                                                                                                                        al_bool((nth(2, abi_i2v) is None)) and
                                                                                                                                                        (
                                                                                                                                                            al_equal(nth(3, abi_i2v), True) and
                                                                                                                                                            (
                                                                                                                                                                al_equal(nth(1, abi_fbox), 1) and
                                                                                                                                                                (
                                                                                                                                                                    al_bool((nth(2, abi_fbox) is None)) and
                                                                                                                                                                    (
                                                                                                                                                                        al_equal(nth(3, abi_fbox), True) and
                                                                                                                                                                        (
                                                                                                                                                                            al_equal(nth(1, abi_rst), 0) and
                                                                                                                                                                            (
                                                                                                                                                                                al_bool((nth(2, abi_rst) is None)) and
                                                                                                                                                                                (
                                                                                                                                                                                    al_bool((nth(3, abi_rst) is None)) and
                                                                                                                                                                                    (
                                                                                                                                                                                        al_equal(nth(1, abi_rsp), 1) and
                                                                                                                                                                                        (
                                                                                                                                                                                            al_bool((nth(2, abi_rsp) is None)) and
                                                                                                                                                                                            (
                                                                                                                                                                                                al_bool((nth(3, abi_rsp) is None)) and
                                                                                                                                                                                                (
                                                                                                                                                                                                    al_equal(nth(1, abi_rdl), 1) and
                                                                                                                                                                                                    (
                                                                                                                                                                                                        al_bool((nth(2, abi_rdl) is None)) and
                                                                                                                                                                                                        (
                                                                                                                                                                                                            al_bool((nth(3, abi_rdl) is None)) and
                                                                                                                                                                                                            (
                                                                                                                                                                                                                al_equal(nth(1, abi_rmb), 1) and
                                                                                                                                                                                                                (
                                                                                                                                                                                                                    al_bool((nth(2, abi_rmb) is None)) and
                                                                                                                                                                                                                    (
                                                                                                                                                                                                                        al_equal(nth(3, abi_rmb), True) and
                                                                                                                                                                                                                        (
                                                                                                                                                                                                                            al_equal(nth(1, abi_par), 1) and
                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                al_bool((nth(2, abi_par) is None)) and
                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                    al_equal(nth(3, abi_par), True) and
                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                        al_equal(nth(1, abi_fut), 1) and
                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                            al_bool((nth(2, abi_fut) is None)) and
                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                al_equal(nth(3, abi_fut), True) and
                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                    al_equal(nth(1, abi_frc), 1) and
                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                        al_bool((nth(2, abi_frc) is None)) and
                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                            al_equal(nth(3, abi_frc), True) and
                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                al_equal(nth(1, abi_spw), 2) and
                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                    al_bool((nth(2, abi_spw) is None)) and
                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                        al_equal(nth(3, abi_spw), True) and
                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                            al_equal(nth(1, abi_snd), 2) and
                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                al_bool((nth(2, abi_snd) is None)) and
                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                    al_equal(nth(3, abi_snd), True) and
                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                        al_equal(nth(1, abi_rcv), 0) and
                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                            al_bool((nth(2, abi_rcv) is None)) and
                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                al_equal(nth(3, abi_rcv), True) and
                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                    al_equal(nth(1, abi_rtm), 1) and
                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                        al_bool((nth(2, abi_rtm) is None)) and
                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                            al_equal(nth(3, abi_rtm), True) and
                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                al_equal(nth(1, abi_mon), 1) and
                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                    al_bool((nth(2, abi_mon) is None)) and
                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                        al_equal(nth(3, abi_mon), True) and
                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                            al_equal(nth(1, abi_pmp), 2) and
                                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                                al_bool((nth(2, abi_pmp) is None)) and
                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                    al_equal(nth(3, abi_pmp), True) and
                                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                                        al_equal(nth(1, abi_pmv), 2) and
                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                            al_bool((nth(2, abi_pmv) is None)) and
                                                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                                                al_equal(nth(3, abi_pmv), True) and
                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                    al_equal(nth(1, abi_pfd), 4) and
                                                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                                                        al_bool((nth(2, abi_pfd) is None)) and
                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                            al_equal(nth(3, abi_pfd), True) and
                                                                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                                                                al_equal(nth(1, abi_hmc), 2) and
                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                    al_bool((nth(2, abi_hmc) is None)) and
                                                                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                                                                        al_equal(nth(3, abi_hmc), True) and
                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                            al_equal(xa_be_x64_clo_lbl("__xa_b_car", hijack_fm), "rt_clo_car") and
                                                                                                                                                                                                                                                                                                                                                                            al_bool((xa_be_x64_clo_lbl("__xa_b_bogus", hijack_fm) is None))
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
        )
    )
    air_src = xa_be_x64_selftest_air_src()
    pr = xa_air_parse_str(air_src)
    parsed_ok = head(pr)
    mod_ir = (tail(pr) if al_truthy(parsed_ok) else None)
    fn_lbl_map = (
        lambda m:
            (
                lambda m_2:
                    (
                        lambda m_3:
                            (
                                lambda m_4:
                                    (
                                        lambda m_5:
                                            (
                                                lambda m_6:
                                                    (
                                                        lambda m_7:
                                                            (
                                                                lambda m_8:
                                                                    (
                                                                        lambda m_9:
                                                                            (
                                                                                lambda m_10:
                                                                                    (
                                                                                        lambda m_11:
                                                                                            (lambda m_12: m_12)(map_put(m_11, "m3_features", ["xfn_m3_features", "xclo_m3_features", 4]))
                                                                                    )(map_put(m_10, "self_gc", ["xfn_self_gc", "xclo_self_gc", 1]))
                                                                            )(map_put(m_9, "tail_leaf", ["xfn_tail_leaf", "xclo_tail_leaf", 2]))
                                                                    )(map_put(m_8, "tail_fp_swap", ["xfn_tail_fp_swap", "xclo_tail_fp_swap", 2]))
                                                            )(map_put(m_7, "tail_fp_target", ["xfn_tail_fp_target", "xclo_tail_fp_target", 2]))
                                                    )(map_put(m_6, "tc_catch", ["xfn_tc_catch", "xclo_tc_catch", 3]))
                                            )(map_put(m_5, "arena_catch_mv", ["xfn_arena_catch_mv", "xclo_arena_catch_mv", 2]))
                                    )(map_put(m_4, "simd_mem", ["xfn_simd_mem", "xclo_simd_mem", 2]))
                            )(map_put(m_3, "fp10_mix", ["xfn_fp10_mix", "xclo_fp10_mix", 11]))
                    )(map_put(m_2, "arith_ops", ["xfn_arith_ops", "xclo_arith_ops", 4]))
            )(map_put(m, "helper", ["xfn_helper", "xclo_helper", 7]))
    )({})
    cmod0 = xa_cmod_new()
    res_full = (
        xa_be_x64_compile_mod(mod_ir, fn_lbl_map, cmod0, None)
        if al_truthy(parsed_ok)
        else xa_air_err("parse failed")
    )
    res_fast = (
        xa_be_x64_compile_mod(mod_ir, fn_lbl_map, cmod0, True)
        if al_truthy(parsed_ok)
        else xa_air_err("parse failed")
    )
    full_ok = (
        xa_be_x64_check_all_fns_ir(nth(0, tail(res_full)), xa_air_mod_funcs(mod_ir))
        if (not al_truthy(xa_air_err_p(res_full)))
        else None
    )
    fast_ok = (
        xa_be_x64_check_all_fns_ir(nth(0, tail(res_fast)), xa_air_mod_funcs(mod_ir))
        if (not al_truthy(xa_air_err_p(res_fast)))
        else None
    )
    m3_ir = (head(reverse(nth(0, tail(res_full)))) if al_truthy(full_ok) else None)
    arith_ir = (nth(1, nth(0, tail(res_full))) if al_truthy(full_ok) else None)
    simd_ir = (nth(3, nth(0, tail(res_full))) if al_truthy(full_ok) else None)
    leaf_ir = (nth(8, nth(0, tail(res_full))) if al_truthy(full_ok) else None)
    self_gc_ir = (nth(9, nth(0, tail(res_full))) if al_truthy(full_ok) else None)
    return xa_be_x64_selftest_c3([
        _jtbl_mask_check,
        abi_vec,
        abi_cons,
        abi_fxadd,
        abi_vsum,
        abi_auw,
        abi_self,
        abi_unk,
        abi_schk,
        abi_srstr,
        abi_srsym,
        abi_mgsr,
        abi_sreq,
        abi_nump,
        abi_v2i,
        abi_i2v,
        abi_fbox,
        abi_rst,
        abi_rsp,
        abi_rdl,
        abi_rmb,
        abi_par,
        abi_fut,
        abi_frc,
        abi_spw,
        abi_snd,
        abi_rcv,
        abi_rtm,
        abi_mon,
        abi_pmp,
        abi_pmv,
        abi_pfd,
        abi_hmc,
        hijack_fm,
        abi_ok,
        air_src,
        pr,
        parsed_ok,
        mod_ir,
        fn_lbl_map,
        cmod0,
        res_full,
        res_fast,
        full_ok,
        fast_ok,
        m3_ir,
        arith_ir,
        simd_ir,
        leaf_ir,
        self_gc_ir
    ])

# Continuation #2 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks.
def xa_be_x64_selftest_c3(s):
    _jtbl_mask_check = s[0]
    abi_vec = s[1]
    abi_cons = s[2]
    abi_fxadd = s[3]
    abi_vsum = s[4]
    abi_auw = s[5]
    abi_self = s[6]
    abi_unk = s[7]
    abi_schk = s[8]
    abi_srstr = s[9]
    abi_srsym = s[10]
    abi_mgsr = s[11]
    abi_sreq = s[12]
    abi_nump = s[13]
    abi_v2i = s[14]
    abi_i2v = s[15]
    abi_fbox = s[16]
    abi_rst = s[17]
    abi_rsp = s[18]
    abi_rdl = s[19]
    abi_rmb = s[20]
    abi_par = s[21]
    abi_fut = s[22]
    abi_frc = s[23]
    abi_spw = s[24]
    abi_snd = s[25]
    abi_rcv = s[26]
    abi_rtm = s[27]
    abi_mon = s[28]
    abi_pmp = s[29]
    abi_pmv = s[30]
    abi_pfd = s[31]
    abi_hmc = s[32]
    hijack_fm = s[33]
    abi_ok = s[34]
    air_src = s[35]
    pr = s[36]
    parsed_ok = s[37]
    mod_ir = s[38]
    fn_lbl_map = s[39]
    cmod0 = s[40]
    res_full = s[41]
    res_fast = s[42]
    full_ok = s[43]
    fast_ok = s[44]
    m3_ir = s[45]
    arith_ir = s[46]
    simd_ir = s[47]
    leaf_ir = s[48]
    self_gc_ir = s[49]
    m3_checks = (
        (
            (
                (
                    (
                        (
                            (
                                (
                                    (
                                        (
                                            (
                                                (
                                                    xa_be_x64_ir_has_lbl_ref_p(m3_ir, "xpc_42_t")
                                                    if al_truthy(xa_be_x64_ir_has_lbl_ref_p(m3_ir, "xpc_42_c"))
                                                    else None
                                                )
                                                if al_truthy(xa_be_x64_ir_has_op_p(m3_ir, 68))
                                                else None
                                            )
                                            if al_truthy(xa_be_x64_ir_has_op_p(m3_ir, 60))
                                            else None
                                        )
                                        if al_truthy(xa_be_x64_ir_has_op_p(m3_ir, 44))
                                        else None
                                    )
                                    if (not al_truthy(xa_be_x64_ir_has_op_p(leaf_ir, 28)))
                                    else None
                                )
                                if (not al_truthy(xa_be_x64_ir_has_op_p(leaf_ir, 76)))
                                else None
                            )
                            if (not al_truthy(xa_be_x64_ir_has_op_p(simd_ir, 105)))
                            else None
                        )
                        if al_truthy(xa_be_x64_ir_has_op_p(simd_ir, 110))
                        else None
                    )
                    if (not al_truthy(xa_be_x64_ir_has_op_p(arith_ir, 105)))
                    else None
                )
                if al_truthy(xa_be_x64_ir_has_op_p(arith_ir, 162))
                else None
            )
            if al_truthy(xa_be_x64_ir_has_op_p(arith_ir, 161))
            else None
        )
        if al_truthy(full_ok)
        else None
    )
    peep_ok = (
        (
            lambda p0:
                (pairp(p0) and al_equal(head(p0), [0, "xfn_helper"]))
        )(xa_peephole_for_mod(head(nth(0, tail(res_full))), nth(1, tail(res_full))))
        if al_truthy(full_ok)
        else None
    )
    vb_src = "(air-module vb_mod\n              (func vb_test ((x val)) -> (val)\n                (attrs (effects) (caps))\n                (block entry ((x val))\n                  (= (w i64) (l.val.bits x))\n                  (= (y val) (l.fix.word w) (attr tag0 t))\n                  (ret y))))"
    vb_pr = xa_air_parse_str(vb_src)
    vb_res = (
        xa_be_x64_compile_fn(head(xa_air_mod_funcs(tail(vb_pr))), fn_lbl_map, {}, cmod0, None)
        if al_truthy(head(vb_pr))
        else xa_air_err("vb parse failed")
    )
    vb_ok = (
        (
            al_bool((not al_truthy(xa_be_x64_ir_has_op_p(nth(0, tail(vb_res)), 31))))
            if al_truthy(head(xa_be_x64_check_ir(nth(0, tail(vb_res)), None, 0)))
            else None
        )
        if (not al_truthy(xa_air_err_p(vb_res)))
        else None
    )
    cs_src = "(air-module cs_mod\n              (func cs_fn ((x val)) -> (val)\n                (attrs (effects read write alloc move hp) (caps))\n                (block entry ((x val))\n                  (= (me val) (h.const nil))\n                  (= (p val) (call.rt (sym rt_b_cons) me x))\n                  (= (r val) (call.rt (sym rt_b_cons) p me))\n                  (ret r))))"
    cs_pr = xa_air_parse_str(cs_src)
    cs_fn0 = (head(xa_air_mod_funcs(tail(cs_pr))) if al_truthy(head(cs_pr)) else None)
    cs_blk0 = (None if (cs_fn0 is None) else xa_air_v_blk_at(xa_air_fn_blocks(cs_fn0), 0))
    cs_insts = (
        None
        if (cs_blk0 is None)
        else xa_air_list_to_vec(
            [
                xa_air_mk_inst([["me", "val"]], "l.clo.self", None, None, None, None),
                xa_air_v_inst_at(xa_air_blk_insts(cs_blk0), 1),
                xa_air_v_inst_at(xa_air_blk_insts(cs_blk0), 2)
            ]
        )
    )
    cs_fn1 = (
        None
        if (cs_fn0 is None)
        else xa_air_mk_fn(
            xa_air_fn_name(cs_fn0),
            xa_air_fn_params(cs_fn0),
            xa_air_fn_rets(cs_fn0),
            xa_air_fn_effects(cs_fn0),
            xa_air_fn_caps(cs_fn0),
            xa_air_list_to_vec(
                [
                    xa_air_mk_blk(
                        0,
                        "entry",
                        xa_air_blk_params(cs_blk0),
                        cs_insts,
                        xa_air_blk_term(cs_blk0),
                        xa_air_blk_attrs(cs_blk0)
                    )
                ]
            ),
            xa_air_fn_valtbl(cs_fn0),
            xa_air_fn_valord(cs_fn0),
            xa_air_fn_blkidx(cs_fn0),
            xa_air_fn_attrs(cs_fn0)
        )
    )
    cs_res_full = (
        xa_air_err("cs parse")
        if (cs_fn1 is None)
        else xa_be_x64_compile_fn(cs_fn1, fn_lbl_map, {}, cmod0, None)
    )
    cs_res_fast = (
        xa_air_err("cs parse")
        if (cs_fn1 is None)
        else xa_be_x64_compile_fn(cs_fn1, fn_lbl_map, {}, cmod0, True)
    )
    return xa_be_x64_selftest_c4([
        _jtbl_mask_check,
        abi_vec,
        abi_cons,
        abi_fxadd,
        abi_vsum,
        abi_auw,
        abi_self,
        abi_unk,
        abi_schk,
        abi_srstr,
        abi_srsym,
        abi_mgsr,
        abi_sreq,
        abi_nump,
        abi_v2i,
        abi_i2v,
        abi_fbox,
        abi_rst,
        abi_rsp,
        abi_rdl,
        abi_rmb,
        abi_par,
        abi_fut,
        abi_frc,
        abi_spw,
        abi_snd,
        abi_rcv,
        abi_rtm,
        abi_mon,
        abi_pmp,
        abi_pmv,
        abi_pfd,
        abi_hmc,
        hijack_fm,
        abi_ok,
        air_src,
        pr,
        parsed_ok,
        mod_ir,
        fn_lbl_map,
        cmod0,
        res_full,
        res_fast,
        full_ok,
        fast_ok,
        m3_ir,
        arith_ir,
        simd_ir,
        leaf_ir,
        self_gc_ir,
        m3_checks,
        peep_ok,
        vb_src,
        vb_pr,
        vb_res,
        vb_ok,
        cs_src,
        cs_pr,
        cs_fn0,
        cs_blk0,
        cs_insts,
        cs_fn1,
        cs_res_full,
        cs_res_fast
    ])

# Continuation #3 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks.
def xa_be_x64_selftest_c4(s):
    _jtbl_mask_check = s[0]
    abi_vec = s[1]
    abi_cons = s[2]
    abi_fxadd = s[3]
    abi_vsum = s[4]
    abi_auw = s[5]
    abi_self = s[6]
    abi_unk = s[7]
    abi_schk = s[8]
    abi_srstr = s[9]
    abi_srsym = s[10]
    abi_mgsr = s[11]
    abi_sreq = s[12]
    abi_nump = s[13]
    abi_v2i = s[14]
    abi_i2v = s[15]
    abi_fbox = s[16]
    abi_rst = s[17]
    abi_rsp = s[18]
    abi_rdl = s[19]
    abi_rmb = s[20]
    abi_par = s[21]
    abi_fut = s[22]
    abi_frc = s[23]
    abi_spw = s[24]
    abi_snd = s[25]
    abi_rcv = s[26]
    abi_rtm = s[27]
    abi_mon = s[28]
    abi_pmp = s[29]
    abi_pmv = s[30]
    abi_pfd = s[31]
    abi_hmc = s[32]
    hijack_fm = s[33]
    abi_ok = s[34]
    air_src = s[35]
    pr = s[36]
    parsed_ok = s[37]
    mod_ir = s[38]
    fn_lbl_map = s[39]
    cmod0 = s[40]
    res_full = s[41]
    res_fast = s[42]
    full_ok = s[43]
    fast_ok = s[44]
    m3_ir = s[45]
    arith_ir = s[46]
    simd_ir = s[47]
    leaf_ir = s[48]
    self_gc_ir = s[49]
    m3_checks = s[50]
    peep_ok = s[51]
    vb_src = s[52]
    vb_pr = s[53]
    vb_res = s[54]
    vb_ok = s[55]
    cs_src = s[56]
    cs_pr = s[57]
    cs_fn0 = s[58]
    cs_blk0 = s[59]
    cs_insts = s[60]
    cs_fn1 = s[61]
    cs_res_full = s[62]
    cs_res_fast = s[63]
    cs_ok = (
        (
            (
                (
                    (
                        xa_be_x64_ir_has_r10_copy_p(nth(0, tail(cs_res_fast)))
                        if al_truthy(xa_be_x64_ir_has_r10_copy_p(nth(0, tail(cs_res_full))))
                        else None
                    )
                    if al_truthy(xa_be_x64_ir_has_pushi_p(nth(0, tail(cs_res_fast))))
                    else None
                )
                if al_truthy(xa_be_x64_ir_has_pushi_p(nth(0, tail(cs_res_full))))
                else None
            )
            if (not al_truthy(xa_air_err_p(cs_res_fast)))
            else None
        )
        if (not al_truthy(xa_air_err_p(cs_res_full)))
        else None
    )
    par_cmod = make_xa_cmod(
        xa_cmod_xcmcode(cmod0),
        xa_cmod_xcmcold(cmod0),
        xa_cmod_xcmid(cmod0),
        xa_cmod_xcmfuns(cmod0),
        xa_cmod_xcmfunord(cmod0),
        xa_cmod_xcmglobs(cmod0),
        xa_cmod_xcmglobord(cmod0),
        xa_cmod_xcmtops(cmod0),
        xa_cmod_xcmlams(cmod0),
        xa_cmod_xcmsyms(cmod0),
        xa_cmod_xcmsymord(cmod0),
        xa_cmod_xcmstrs(cmod0),
        xa_cmod_xcmstrord(cmod0),
        xa_cmod_xcmbigs(cmod0),
        xa_cmod_xcmbigord(cmod0),
        xa_cmod_xcmquos(cmod0),
        xa_cmod_xcmdata(cmod0),
        xa_cmod_xcminline(cmod0),
        xa_cmod_xcmlocals(cmod0),
        xa_cmod_xcmexports(cmod0),
        xa_cmod_xcmfixparams(cmod0),
        xa_cmod_xcmprof(cmod0),
        "_p2_",
        xa_cmod_xcmpure(cmod0),
        xa_cmod_xcmo2(cmod0),
        xa_cmod_xcmqlbls(cmod0),
        None
    )
    par_lbl_ok = al_equal(head(xa_be_x64_new_data_lbl("xjtbl_", [None, None, par_cmod])), "_p2_xjtbl_1")
    neg_chk = xa_be_x64_check_ir([[0, "xfn_bad"], [21]], True, 2)
    neg_ok = al_bool((head(neg_chk) is None))
    h2_src = "(air-module h2_mod\n              (func h2_fn ((x val)) -> (val)\n                (attrs (effects) (caps))\n                (block entry ((x val))\n                  (= (c val) (h.const 576460752303423488))\n                  (= (w i64) (l.val.bits c))\n                  (= (s i64) (l.shl (i 1) w))\n                  (= (r i64) (l.rotr32 (i 305419896) w))\n                  (= (sm i64) (l.add s r))\n                  (= (sh i64) (l.shl sm (i 3)))\n                  (= (out val) (l.fix.word sh) (attr tag0 t))\n                  (ret out))))"
    h2_pr = xa_air_parse_str(h2_src)
    h2_opt = (xa_air_opt_l_fn(head(xa_air_mod_funcs(tail(h2_pr)))) if al_truthy(head(h2_pr)) else None)
    h2_res = (
        xa_air_err("h2 parse failed")
        if (h2_opt is None)
        else xa_be_x64_compile_fn(h2_opt, fn_lbl_map, {}, cmod0, None)
    )
    h2_ok = (
        head(xa_be_x64_check_ir(nth(0, tail(h2_res)), None, 0))
        if (not al_truthy(xa_air_err_p(h2_res)))
        else None
    )
    self_counted_ok = (xa_be_x64_ir_has_pushi_p(self_gc_ir) if al_truthy(full_ok) else None)
    priv_src = "(air-module priv_mod\n              (attrs privileged)\n              (func rt_priv_test ((x i64)) -> (val)\n                (attrs (effects read hp) noguard (entry \"rt_alias_test\"))\n                (block entry ((x i64))\n                  (= (hp i64) (l.hp.get))\n                  (= (hl i64) (l.hl.get))\n                  (= (fp i64) (l.fp.get))\n                  (= (p0 ptr) (l.i64.to.ptr hp))\n                  (= (p1 ptr) (l.ptr.add p0 (i 16)))\n                  (= (p2 ptr) (l.ptr.add p1 x))\n                  (= (a0 i64) (l.ptr.to.i64 p2))\n                  (= (sa i64) (l.sym.addr (sym rt_val_t)))\n                  (= (sum0 i64) (l.add a0 hl))\n                  (= (sum1 i64) (l.add sum0 fp))\n                  (= (sum2 i64) (l.add sum1 sa))\n                  (l.hp.set hp)\n                  (l.hl.set hl)\n                  (= (out val) (l.val.from.i64 sum2))\n                  (ret out))))"
    priv_pr = xa_air_parse_str(priv_src)
    priv_mod = (tail(priv_pr) if al_truthy(head(priv_pr)) else None)
    priv_nopriv_err = (
        None
        if (priv_mod is None)
        else xa_air_err_p(xa_be_x64_compile_mod(priv_mod, fn_lbl_map, cmod0, None))
    )
    priv_res_full = (
        xa_air_err("priv parse")
        if (priv_mod is None)
        else xa_be_x64_compile_mod_opts(priv_mod, fn_lbl_map, cmod0, None, True)
    )
    return xa_be_x64_selftest_c5([
        _jtbl_mask_check,
        abi_vec,
        abi_cons,
        abi_fxadd,
        abi_vsum,
        abi_auw,
        abi_self,
        abi_unk,
        abi_schk,
        abi_srstr,
        abi_srsym,
        abi_mgsr,
        abi_sreq,
        abi_nump,
        abi_v2i,
        abi_i2v,
        abi_fbox,
        abi_rst,
        abi_rsp,
        abi_rdl,
        abi_rmb,
        abi_par,
        abi_fut,
        abi_frc,
        abi_spw,
        abi_snd,
        abi_rcv,
        abi_rtm,
        abi_mon,
        abi_pmp,
        abi_pmv,
        abi_pfd,
        abi_hmc,
        hijack_fm,
        abi_ok,
        air_src,
        pr,
        parsed_ok,
        mod_ir,
        fn_lbl_map,
        cmod0,
        res_full,
        res_fast,
        full_ok,
        fast_ok,
        m3_ir,
        arith_ir,
        simd_ir,
        leaf_ir,
        self_gc_ir,
        m3_checks,
        peep_ok,
        vb_src,
        vb_pr,
        vb_res,
        vb_ok,
        cs_src,
        cs_pr,
        cs_fn0,
        cs_blk0,
        cs_insts,
        cs_fn1,
        cs_res_full,
        cs_res_fast,
        cs_ok,
        par_cmod,
        par_lbl_ok,
        neg_chk,
        neg_ok,
        h2_src,
        h2_pr,
        h2_opt,
        h2_res,
        h2_ok,
        self_counted_ok,
        priv_src,
        priv_pr,
        priv_mod,
        priv_nopriv_err,
        priv_res_full
    ])

# Continuation #4 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks.
def xa_be_x64_selftest_c5(s):
    _jtbl_mask_check = s[0]
    abi_vec = s[1]
    abi_cons = s[2]
    abi_fxadd = s[3]
    abi_vsum = s[4]
    abi_auw = s[5]
    abi_self = s[6]
    abi_unk = s[7]
    abi_schk = s[8]
    abi_srstr = s[9]
    abi_srsym = s[10]
    abi_mgsr = s[11]
    abi_sreq = s[12]
    abi_nump = s[13]
    abi_v2i = s[14]
    abi_i2v = s[15]
    abi_fbox = s[16]
    abi_rst = s[17]
    abi_rsp = s[18]
    abi_rdl = s[19]
    abi_rmb = s[20]
    abi_par = s[21]
    abi_fut = s[22]
    abi_frc = s[23]
    abi_spw = s[24]
    abi_snd = s[25]
    abi_rcv = s[26]
    abi_rtm = s[27]
    abi_mon = s[28]
    abi_pmp = s[29]
    abi_pmv = s[30]
    abi_pfd = s[31]
    abi_hmc = s[32]
    hijack_fm = s[33]
    abi_ok = s[34]
    air_src = s[35]
    pr = s[36]
    parsed_ok = s[37]
    mod_ir = s[38]
    fn_lbl_map = s[39]
    cmod0 = s[40]
    res_full = s[41]
    res_fast = s[42]
    full_ok = s[43]
    fast_ok = s[44]
    m3_ir = s[45]
    arith_ir = s[46]
    simd_ir = s[47]
    leaf_ir = s[48]
    self_gc_ir = s[49]
    m3_checks = s[50]
    peep_ok = s[51]
    vb_src = s[52]
    vb_pr = s[53]
    vb_res = s[54]
    vb_ok = s[55]
    cs_src = s[56]
    cs_pr = s[57]
    cs_fn0 = s[58]
    cs_blk0 = s[59]
    cs_insts = s[60]
    cs_fn1 = s[61]
    cs_res_full = s[62]
    cs_res_fast = s[63]
    cs_ok = s[64]
    par_cmod = s[65]
    par_lbl_ok = s[66]
    neg_chk = s[67]
    neg_ok = s[68]
    h2_src = s[69]
    h2_pr = s[70]
    h2_opt = s[71]
    h2_res = s[72]
    h2_ok = s[73]
    self_counted_ok = s[74]
    priv_src = s[75]
    priv_pr = s[76]
    priv_mod = s[77]
    priv_nopriv_err = s[78]
    priv_res_full = s[79]
    priv_res_fast = (
        xa_air_err("priv parse")
        if (priv_mod is None)
        else xa_be_x64_compile_mod_opts(priv_mod, fn_lbl_map, cmod0, True, True)
    )
    priv_ir_full = (None if al_truthy(xa_air_err_p(priv_res_full)) else head(nth(0, tail(priv_res_full))))
    priv_ir_fast = (None if al_truthy(xa_air_err_p(priv_res_fast)) else head(nth(0, tail(priv_res_fast))))
    priv_ok = (
        (
            (
                (
                    (
                        (
                            (
                                (
                                    (
                                        (
                                            (
                                                (
                                                    (
                                                        (
                                                            (
                                                                (
                                                                    (
                                                                        (
                                                                            (
                                                                                (
                                                                                    (
                                                                                        (
                                                                                            (
                                                                                                head(xa_be_x64_check_ir_opts(priv_ir_fast, None, 0, True))
                                                                                                if al_truthy(head(xa_be_x64_check_ir_opts(priv_ir_full, None, 0, True)))
                                                                                                else None
                                                                                            )
                                                                                            if al_truthy(xa_be_x64_ir_has_src_reg_p(priv_ir_fast, 5))
                                                                                            else None
                                                                                        )
                                                                                        if al_truthy(xa_be_x64_ir_has_src_reg_p(priv_ir_full, 5))
                                                                                        else None
                                                                                    )
                                                                                    if al_truthy(xa_be_x64_ir_has_mov_reg_p(priv_ir_fast, 13))
                                                                                    else None
                                                                                )
                                                                                if al_truthy(xa_be_x64_ir_has_mov_reg_p(priv_ir_full, 13))
                                                                                else None
                                                                            )
                                                                            if al_truthy(xa_be_x64_ir_has_mov_reg_p(priv_ir_fast, 12))
                                                                            else None
                                                                        )
                                                                        if al_truthy(xa_be_x64_ir_has_mov_reg_p(priv_ir_full, 12))
                                                                        else None
                                                                    )
                                                                    if al_truthy(al_or(xa_be_x64_ir_has_op_p(priv_ir_fast, 23), lambda: xa_be_x64_ir_has_op_p(priv_ir_fast, 148)))
                                                                    else None
                                                                )
                                                                if al_truthy(al_or(xa_be_x64_ir_has_op_p(priv_ir_full, 23), lambda: xa_be_x64_ir_has_op_p(priv_ir_full, 148)))
                                                                else None
                                                            )
                                                            if al_truthy(al_or(
                                                                xa_be_x64_ir_has_op_p(priv_ir_fast, 11),
                                                                lambda: al_or(xa_be_x64_ir_has_op_p(priv_ir_fast, 14), lambda: xa_be_x64_ir_has_op_p(priv_ir_fast, 148))
                                                            ))
                                                            else None
                                                        )
                                                        if al_truthy(al_or(
                                                            xa_be_x64_ir_has_op_p(priv_ir_full, 11),
                                                            lambda: al_or(xa_be_x64_ir_has_op_p(priv_ir_full, 14), lambda: xa_be_x64_ir_has_op_p(priv_ir_full, 148))
                                                        ))
                                                        else None
                                                    )
                                                    if al_truthy(xa_be_x64_ir_has_lbl_ref_p(priv_ir_fast, "rt_val_t"))
                                                    else None
                                                )
                                                if al_truthy(xa_be_x64_ir_has_lbl_ref_p(priv_ir_full, "rt_val_t"))
                                                else None
                                            )
                                            if (not al_truthy(xa_be_x64_ir_has_op_p(priv_ir_fast, 70)))
                                            else None
                                        )
                                        if (not al_truthy(xa_be_x64_ir_has_op_p(priv_ir_full, 70)))
                                        else None
                                    )
                                    if al_truthy(xa_be_x64_ir_has_lbl_def_p(priv_ir_fast, "rt_alias_test"))
                                    else None
                                )
                                if al_truthy(xa_be_x64_ir_has_lbl_def_p(priv_ir_fast, "xfn_rt_priv_test"))
                                else None
                            )
                            if al_truthy(xa_be_x64_ir_has_lbl_def_p(priv_ir_full, "rt_alias_test"))
                            else None
                        )
                        if al_truthy(xa_be_x64_ir_has_lbl_def_p(priv_ir_full, "xfn_rt_priv_test"))
                        else None
                    )
                    if (not al_truthy(xa_air_err_p(priv_res_fast)))
                    else None
                )
                if (not al_truthy(xa_air_err_p(priv_res_full)))
                else None
            )
            if al_truthy(priv_nopriv_err)
            else None
        )
        if (not (priv_mod is None))
        else None
    )
    m4b_sys_ok = (
        al_equal(xa_be_x64_sys_num("fchmod"), 91) and
        (
            al_equal(xa_be_x64_sys_num("prctl"), 157) and
            (
                al_equal(xa_be_x64_sys_num("accept4"), 288) and
                (
                    al_equal(xa_be_x64_sys_num("prlimit64"), 302) and
                    (
                        al_equal(xa_be_x64_sys_num("seccomp"), 317) and
                        (al_equal(xa_be_x64_sys_num("statx"), 332) and al_equal(xa_be_x64_sys_num("close_range"), 436))
                    )
                )
            )
        )
    )
    m4b_src = "(air-module m4b_x64_mod (attrs privileged)\n              (func m4b_alloca_only ((n i64)) -> (i64)\n                (attrs (effects read write) (caps))\n                (block entry ((n i64))\n                  (= (buf0 ptr) (l.alloca (i 24)))\n                  (= (buf1 ptr) (l.alloca (i 16)))\n                  (l.store (type i64) buf0 (i 0) n)\n                  (l.store (type i64) buf1 (i 0) (i 7))\n                  (= (v0 i64) (l.load (type i64) buf0 (i 0)))\n                  (= (v1 i64) (l.load (type i64) buf1 (i 0)))\n                  (= (a0 i64) (l.ptr.to.i64 buf0))\n                  (= (a1 i64) (l.ptr.to.i64 buf1))\n                  (= (s0 i64) (l.add v0 v1))\n                  (= (s1 i64) (l.xor a0 a1))\n                  (= (out i64) (l.add s0 s1))\n                  (ret out)))\n              (func m4b_flush_only ((p i64) (n i64)) -> (i64)\n                (attrs (effects sync) (caps))\n                (block entry ((p i64) (n i64))\n                  (l.icache.flush p n)\n                  (ret n)))\n              (func m4b_sys ((p i64)) -> (i64)\n                (attrs (effects read write trap div sync) (caps io))\n                (block entry ((p i64))\n                  (= (buf ptr) (l.alloca (i 256)))\n                  (= (bi i64) (l.ptr.to.i64 buf))\n                  (= (s0 i64) (l.sys (sym prctl) (i 0) (i 0) (i 0) (i 0) (i 0)))\n                  (= (s1 i64) (l.sys (sym statx) (i -100) p (i 0) (i 0) bi))\n                  (= (s2 i64) (l.sys (sym seccomp) (i 0) (i 0) (i 0)))\n                  (= (r0 i64) (l.add s0 s1))\n                  (= (out i64) (l.add r0 s2))\n                  (ret out))))"
    return xa_be_x64_selftest_c6([
        _jtbl_mask_check,
        abi_vec,
        abi_cons,
        abi_fxadd,
        abi_vsum,
        abi_auw,
        abi_self,
        abi_unk,
        abi_schk,
        abi_srstr,
        abi_srsym,
        abi_mgsr,
        abi_sreq,
        abi_nump,
        abi_v2i,
        abi_i2v,
        abi_fbox,
        abi_rst,
        abi_rsp,
        abi_rdl,
        abi_rmb,
        abi_par,
        abi_fut,
        abi_frc,
        abi_spw,
        abi_snd,
        abi_rcv,
        abi_rtm,
        abi_mon,
        abi_pmp,
        abi_pmv,
        abi_pfd,
        abi_hmc,
        hijack_fm,
        abi_ok,
        air_src,
        pr,
        parsed_ok,
        mod_ir,
        fn_lbl_map,
        cmod0,
        res_full,
        res_fast,
        full_ok,
        fast_ok,
        m3_ir,
        arith_ir,
        simd_ir,
        leaf_ir,
        self_gc_ir,
        m3_checks,
        peep_ok,
        vb_src,
        vb_pr,
        vb_res,
        vb_ok,
        cs_src,
        cs_pr,
        cs_fn0,
        cs_blk0,
        cs_insts,
        cs_fn1,
        cs_res_full,
        cs_res_fast,
        cs_ok,
        par_cmod,
        par_lbl_ok,
        neg_chk,
        neg_ok,
        h2_src,
        h2_pr,
        h2_opt,
        h2_res,
        h2_ok,
        self_counted_ok,
        priv_src,
        priv_pr,
        priv_mod,
        priv_nopriv_err,
        priv_res_full,
        priv_res_fast,
        priv_ir_full,
        priv_ir_fast,
        priv_ok,
        m4b_sys_ok,
        m4b_src
    ])

# Continuation #5 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks.
def xa_be_x64_selftest_c6(s):
    _jtbl_mask_check = s[0]
    abi_vec = s[1]
    abi_cons = s[2]
    abi_fxadd = s[3]
    abi_vsum = s[4]
    abi_auw = s[5]
    abi_self = s[6]
    abi_unk = s[7]
    abi_schk = s[8]
    abi_srstr = s[9]
    abi_srsym = s[10]
    abi_mgsr = s[11]
    abi_sreq = s[12]
    abi_nump = s[13]
    abi_v2i = s[14]
    abi_i2v = s[15]
    abi_fbox = s[16]
    abi_rst = s[17]
    abi_rsp = s[18]
    abi_rdl = s[19]
    abi_rmb = s[20]
    abi_par = s[21]
    abi_fut = s[22]
    abi_frc = s[23]
    abi_spw = s[24]
    abi_snd = s[25]
    abi_rcv = s[26]
    abi_rtm = s[27]
    abi_mon = s[28]
    abi_pmp = s[29]
    abi_pmv = s[30]
    abi_pfd = s[31]
    abi_hmc = s[32]
    hijack_fm = s[33]
    abi_ok = s[34]
    air_src = s[35]
    pr = s[36]
    parsed_ok = s[37]
    mod_ir = s[38]
    fn_lbl_map = s[39]
    cmod0 = s[40]
    res_full = s[41]
    res_fast = s[42]
    full_ok = s[43]
    fast_ok = s[44]
    m3_ir = s[45]
    arith_ir = s[46]
    simd_ir = s[47]
    leaf_ir = s[48]
    self_gc_ir = s[49]
    m3_checks = s[50]
    peep_ok = s[51]
    vb_src = s[52]
    vb_pr = s[53]
    vb_res = s[54]
    vb_ok = s[55]
    cs_src = s[56]
    cs_pr = s[57]
    cs_fn0 = s[58]
    cs_blk0 = s[59]
    cs_insts = s[60]
    cs_fn1 = s[61]
    cs_res_full = s[62]
    cs_res_fast = s[63]
    cs_ok = s[64]
    par_cmod = s[65]
    par_lbl_ok = s[66]
    neg_chk = s[67]
    neg_ok = s[68]
    h2_src = s[69]
    h2_pr = s[70]
    h2_opt = s[71]
    h2_res = s[72]
    h2_ok = s[73]
    self_counted_ok = s[74]
    priv_src = s[75]
    priv_pr = s[76]
    priv_mod = s[77]
    priv_nopriv_err = s[78]
    priv_res_full = s[79]
    priv_res_fast = s[80]
    priv_ir_full = s[81]
    priv_ir_fast = s[82]
    priv_ok = s[83]
    m4b_sys_ok = s[84]
    m4b_src = s[85]
    m4b_pr = xa_air_parse_str(m4b_src)
    m4b_mod = (tail(m4b_pr) if al_truthy(head(m4b_pr)) else None)
    m4b_res = (
        xa_air_err("m4b parse")
        if (m4b_mod is None)
        else xa_be_x64_compile_mod_opts(m4b_mod, fn_lbl_map, cmod0, None, True)
    )
    m4b_irs = (None if al_truthy(xa_air_err_p(m4b_res)) else nth(0, tail(m4b_res)))
    m4b_al_ir = (None if (m4b_irs is None) else nth(0, m4b_irs))
    m4b_fl_ir = (None if (m4b_irs is None) else nth(1, m4b_irs))
    m4b_sy_ir = (None if (m4b_irs is None) else nth(2, m4b_irs))
    m4b_ok = (
        (
            (
                (
                    (
                        (
                            (
                                (
                                    (
                                        head(xa_be_x64_check_ir_opts(m4b_sy_ir, None, 0, True))
                                        if al_truthy(xa_be_x64_ir_has_op_p(m4b_sy_ir, 53))
                                        else None
                                    )
                                    if al_truthy(head(xa_be_x64_check_ir_opts(m4b_fl_ir, None, 0, True)))
                                    else None
                                )
                                if (not al_truthy(xa_be_x64_ir_has_op_p(m4b_fl_ir, 18)))
                                else None
                            )
                            if al_truthy(head(xa_be_x64_check_ir_opts(m4b_al_ir, None, 0, True)))
                            else None
                        )
                        if al_truthy(xa_be_x64_ir_has_op_p(m4b_al_ir, 14))
                        else None
                    )
                    if al_truthy(xa_be_x64_ir_has_op_p(m4b_al_ir, 18))
                    else None
                )
                if (not al_truthy(xa_air_err_p(m4b_res)))
                else None
            )
            if (not (m4b_mod is None))
            else None
        )
        if al_truthy(m4b_sys_ok)
        else None
    )
    sh_fr = [
        sym("x64-frame"),
        None,
        None,
        0,
        0,
        0,
        0,
        None,
        None,
        {},
        -16,
        -24,
        -32,
        -40,
        48,
        48,
        {},
        None,
        {},
        None,
        0,
        0,
        {},
        0,
        0,
        {}
    ]
    sh_vm = map_put(map_put({}, "b", 1), "a", 0)
    sh_lm = map_put(map_put({}, 1, "rax"), 0, "rcx")
    sh_ir = reverse(
        nth(
            0,
            xa_be_x64_emit_shift(
                57,
                57,
                "shl",
                "i64",
                cons(sym("gpr"), 0),
                [sym("var"), "a"],
                [sym("var"), "b"],
                sh_lm,
                sh_vm,
                sh_fr,
                {},
                [None, None, cmod0]
            )
        )
    )
    sh_ok = (
        (
            xa_be_x64_ir_has_exact_op_p(sh_ir, [1, 1, 11])
            if al_truthy(xa_be_x64_ir_has_exact_op_p(sh_ir, [1, 0, 1]))
            else None
        )
        if al_truthy(xa_be_x64_ir_has_exact_op_p(sh_ir, [1, 11, 0]))
        else None
    )
    lim_ok = (
        (
            (
                (
                    (
                        (
                            (
                                al_bool((not al_truthy(xa_be_x64_extra_arg_slot_ok_p(1023, sym("simd")))))
                                if al_truthy(xa_be_x64_extra_arg_slot_ok_p(1022, sym("simd")))
                                else None
                            )
                            if (not al_truthy(xa_be_x64_extra_arg_slot_ok_p(1024, sym("gpr"))))
                            else None
                        )
                        if al_truthy(xa_be_x64_extra_arg_slot_ok_p(1023, sym("gpr")))
                        else None
                    )
                    if (not al_truthy(xa_be_x64_fp_ret_count_ok_p(9)))
                    else None
                )
                if al_truthy(xa_be_x64_fp_ret_count_ok_p(8))
                else None
            )
            if (not al_truthy(xa_be_x64_mv_off_ok_p(8)))
            else None
        )
        if al_truthy(xa_be_x64_mv_off_ok_p(7))
        else None
    )
    sx_vm = map_put(map_put(map_put(map_put(map_put(map_put(map_put({}, "r12", 6), "sp", 5), "r13", 4), "bp", 3), "v", 2), "i", 1), "b", 0)
    sx_lm = map_put(map_put(map_put(map_put(map_put(map_put(map_put({}, 6, "r12"), 5, "rsp"), 4, "r13"), 3, "rbp"), 2, "rdx"), 1, "rcx"), 0, "rax")
    sx_l64 = reverse(
        nth(
            0,
            xa_be_x64_emit_loadx(
                cons(sym("gpr"), 2),
                [
                    [sym("imm-type"), "i64"],
                    [sym("var"), "b"],
                    [sym("var"), "i"],
                    [sym("imm-i"), 8],
                    [sym("imm-i"), 0]
                ],
                "i64",
                sx_lm,
                sx_vm,
                sh_fr,
                {},
                [None, None, cmod0]
            )
        )
    )
    sx_l32 = reverse(
        nth(
            0,
            xa_be_x64_emit_loadx(
                cons(sym("gpr"), 2),
                [
                    [sym("imm-type"), "i32"],
                    [sym("var"), "b"],
                    [sym("var"), "i"],
                    [sym("imm-i"), 4],
                    [sym("imm-i"), 0]
                ],
                "i32",
                sx_lm,
                sx_vm,
                sh_fr,
                {},
                [None, None, cmod0]
            )
        )
    )
    sx_l8 = reverse(
        nth(
            0,
            xa_be_x64_emit_loadx(
                cons(sym("gpr"), 2),
                [
                    [sym("imm-type"), "i8"],
                    [sym("var"), "b"],
                    [sym("var"), "i"],
                    [sym("imm-i"), 1],
                    [sym("imm-i"), 0]
                ],
                "i8",
                sx_lm,
                sx_vm,
                sh_fr,
                {},
                [None, None, cmod0]
            )
        )
    )
    sx_s64 = reverse(
        nth(
            0,
            xa_be_x64_emit_storex(
                [
                    [sym("imm-type"), "i64"],
                    [sym("var"), "b"],
                    [sym("var"), "i"],
                    [sym("imm-i"), 8],
                    [sym("imm-i"), 0],
                    [sym("var"), "v"]
                ],
                {},
                sx_lm,
                sx_vm,
                sh_fr,
                {},
                [None, None, cmod0]
            )
        )
    )
    sx_s32 = reverse(
        nth(
            0,
            xa_be_x64_emit_storex(
                [
                    [sym("imm-type"), "i32"],
                    [sym("var"), "b"],
                    [sym("var"), "i"],
                    [sym("imm-i"), 4],
                    [sym("imm-i"), 0],
                    [sym("var"), "v"]
                ],
                {},
                sx_lm,
                sx_vm,
                sh_fr,
                {},
                [None, None, cmod0]
            )
        )
    )
    sx_s8 = reverse(
        nth(
            0,
            xa_be_x64_emit_storex(
                [
                    [sym("imm-type"), "i8"],
                    [sym("var"), "b"],
                    [sym("var"), "i"],
                    [sym("imm-i"), 1],
                    [sym("imm-i"), 0],
                    [sym("var"), "v"]
                ],
                {},
                sx_lm,
                sx_vm,
                sh_fr,
                {},
                [None, None, cmod0]
            )
        )
    )
    sx_rbp = reverse(
        nth(
            0,
            xa_be_x64_emit_loadx(
                cons(sym("gpr"), 2),
                [
                    [sym("imm-type"), "i64"],
                    [sym("var"), "bp"],
                    [sym("var"), "i"],
                    [sym("imm-i"), 8],
                    [sym("imm-i"), 0]
                ],
                "i64",
                sx_lm,
                sx_vm,
                sh_fr,
                {},
                [None, None, cmod0]
            )
        )
    )
    sx_r13 = reverse(
        nth(
            0,
            xa_be_x64_emit_loadx(
                cons(sym("gpr"), 2),
                [
                    [sym("imm-type"), "i64"],
                    [sym("var"), "r13"],
                    [sym("var"), "i"],
                    [sym("imm-i"), 8],
                    [sym("imm-i"), 0]
                ],
                "i64",
                sx_lm,
                sx_vm,
                sh_fr,
                {},
                [None, None, cmod0]
            )
        )
    )
    sx_rsp = reverse(
        nth(
            0,
            xa_be_x64_emit_loadx(
                cons(sym("gpr"), 2),
                [
                    [sym("imm-type"), "i64"],
                    [sym("var"), "b"],
                    [sym("var"), "sp"],
                    [sym("imm-i"), 8],
                    [sym("imm-i"), 0]
                ],
                "i64",
                sx_lm,
                sx_vm,
                sh_fr,
                {},
                [None, None, cmod0]
            )
        )
    )
    sx_r12 = reverse(
        nth(
            0,
            xa_be_x64_emit_loadx(
                cons(sym("gpr"), 2),
                [
                    [sym("imm-type"), "i64"],
                    [sym("var"), "b"],
                    [sym("var"), "r12"],
                    [sym("imm-i"), 8],
                    [sym("imm-i"), 0]
                ],
                "i64",
                sx_lm,
                sx_vm,
                sh_fr,
                {},
                [None, None, cmod0]
            )
        )
    )
    sx_d16 = reverse(
        nth(
            0,
            xa_be_x64_emit_loadx(
                cons(sym("gpr"), 2),
                [
                    [sym("imm-type"), "i64"],
                    [sym("var"), "b"],
                    [sym("var"), "i"],
                    [sym("imm-i"), 8],
                    [sym("imm-i"), 16]
                ],
                "i64",
                sx_lm,
                sx_vm,
                sh_fr,
                {},
                [None, None, cmod0]
            )
        )
    )
    sx_sd16 = reverse(
        nth(
            0,
            xa_be_x64_emit_storex(
                [
                    [sym("imm-type"), "i64"],
                    [sym("var"), "b"],
                    [sym("var"), "i"],
                    [sym("imm-i"), 8],
                    [sym("imm-i"), 16],
                    [sym("var"), "v"]
                ],
                {},
                sx_lm,
                sx_vm,
                sh_fr,
                {},
                [None, None, cmod0]
            )
        )
    )
    return xa_be_x64_selftest_c7([
        _jtbl_mask_check,
        abi_vec,
        abi_cons,
        abi_fxadd,
        abi_vsum,
        abi_auw,
        abi_self,
        abi_unk,
        abi_schk,
        abi_srstr,
        abi_srsym,
        abi_mgsr,
        abi_sreq,
        abi_nump,
        abi_v2i,
        abi_i2v,
        abi_fbox,
        abi_rst,
        abi_rsp,
        abi_rdl,
        abi_rmb,
        abi_par,
        abi_fut,
        abi_frc,
        abi_spw,
        abi_snd,
        abi_rcv,
        abi_rtm,
        abi_mon,
        abi_pmp,
        abi_pmv,
        abi_pfd,
        abi_hmc,
        hijack_fm,
        abi_ok,
        air_src,
        pr,
        parsed_ok,
        mod_ir,
        fn_lbl_map,
        cmod0,
        res_full,
        res_fast,
        full_ok,
        fast_ok,
        m3_ir,
        arith_ir,
        simd_ir,
        leaf_ir,
        self_gc_ir,
        m3_checks,
        peep_ok,
        vb_src,
        vb_pr,
        vb_res,
        vb_ok,
        cs_src,
        cs_pr,
        cs_fn0,
        cs_blk0,
        cs_insts,
        cs_fn1,
        cs_res_full,
        cs_res_fast,
        cs_ok,
        par_cmod,
        par_lbl_ok,
        neg_chk,
        neg_ok,
        h2_src,
        h2_pr,
        h2_opt,
        h2_res,
        h2_ok,
        self_counted_ok,
        priv_src,
        priv_pr,
        priv_mod,
        priv_nopriv_err,
        priv_res_full,
        priv_res_fast,
        priv_ir_full,
        priv_ir_fast,
        priv_ok,
        m4b_sys_ok,
        m4b_src,
        m4b_pr,
        m4b_mod,
        m4b_res,
        m4b_irs,
        m4b_al_ir,
        m4b_fl_ir,
        m4b_sy_ir,
        m4b_ok,
        sh_fr,
        sh_vm,
        sh_lm,
        sh_ir,
        sh_ok,
        lim_ok,
        sx_vm,
        sx_lm,
        sx_l64,
        sx_l32,
        sx_l8,
        sx_s64,
        sx_s32,
        sx_s8,
        sx_rbp,
        sx_r13,
        sx_rsp,
        sx_r12,
        sx_d16,
        sx_sd16
    ])

# Continuation #6 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks.
def xa_be_x64_selftest_c7(s):
    _jtbl_mask_check = s[0]
    abi_vec = s[1]
    abi_cons = s[2]
    abi_fxadd = s[3]
    abi_vsum = s[4]
    abi_auw = s[5]
    abi_self = s[6]
    abi_unk = s[7]
    abi_schk = s[8]
    abi_srstr = s[9]
    abi_srsym = s[10]
    abi_mgsr = s[11]
    abi_sreq = s[12]
    abi_nump = s[13]
    abi_v2i = s[14]
    abi_i2v = s[15]
    abi_fbox = s[16]
    abi_rst = s[17]
    abi_rsp = s[18]
    abi_rdl = s[19]
    abi_rmb = s[20]
    abi_par = s[21]
    abi_fut = s[22]
    abi_frc = s[23]
    abi_spw = s[24]
    abi_snd = s[25]
    abi_rcv = s[26]
    abi_rtm = s[27]
    abi_mon = s[28]
    abi_pmp = s[29]
    abi_pmv = s[30]
    abi_pfd = s[31]
    abi_hmc = s[32]
    hijack_fm = s[33]
    abi_ok = s[34]
    air_src = s[35]
    pr = s[36]
    parsed_ok = s[37]
    mod_ir = s[38]
    fn_lbl_map = s[39]
    cmod0 = s[40]
    res_full = s[41]
    res_fast = s[42]
    full_ok = s[43]
    fast_ok = s[44]
    m3_ir = s[45]
    arith_ir = s[46]
    simd_ir = s[47]
    leaf_ir = s[48]
    self_gc_ir = s[49]
    m3_checks = s[50]
    peep_ok = s[51]
    vb_src = s[52]
    vb_pr = s[53]
    vb_res = s[54]
    vb_ok = s[55]
    cs_src = s[56]
    cs_pr = s[57]
    cs_fn0 = s[58]
    cs_blk0 = s[59]
    cs_insts = s[60]
    cs_fn1 = s[61]
    cs_res_full = s[62]
    cs_res_fast = s[63]
    cs_ok = s[64]
    par_cmod = s[65]
    par_lbl_ok = s[66]
    neg_chk = s[67]
    neg_ok = s[68]
    h2_src = s[69]
    h2_pr = s[70]
    h2_opt = s[71]
    h2_res = s[72]
    h2_ok = s[73]
    self_counted_ok = s[74]
    priv_src = s[75]
    priv_pr = s[76]
    priv_mod = s[77]
    priv_nopriv_err = s[78]
    priv_res_full = s[79]
    priv_res_fast = s[80]
    priv_ir_full = s[81]
    priv_ir_fast = s[82]
    priv_ok = s[83]
    m4b_sys_ok = s[84]
    m4b_src = s[85]
    m4b_pr = s[86]
    m4b_mod = s[87]
    m4b_res = s[88]
    m4b_irs = s[89]
    m4b_al_ir = s[90]
    m4b_fl_ir = s[91]
    m4b_sy_ir = s[92]
    m4b_ok = s[93]
    sh_fr = s[94]
    sh_vm = s[95]
    sh_lm = s[96]
    sh_ir = s[97]
    sh_ok = s[98]
    lim_ok = s[99]
    sx_vm = s[100]
    sx_lm = s[101]
    sx_l64 = s[102]
    sx_l32 = s[103]
    sx_l8 = s[104]
    sx_s64 = s[105]
    sx_s32 = s[106]
    sx_s8 = s[107]
    sx_rbp = s[108]
    sx_r13 = s[109]
    sx_rsp = s[110]
    sx_r12 = s[111]
    sx_d16 = s[112]
    sx_sd16 = s[113]
    sx_ok = (
        (
            (
                (
                    (
                        (
                            (
                                (
                                    (
                                        (
                                            (
                                                (
                                                    (
                                                        (
                                                            (
                                                                (
                                                                    (
                                                                        (
                                                                            (
                                                                                (
                                                                                    (
                                                                                        (
                                                                                            head(xa_be_x64_check_ir_opts(cons([0, "xfn_sx"], xa_append_fast(sx_r13, [[21]])), None, 0, True))
                                                                                            if al_truthy(head(xa_be_x64_check_ir_opts(cons([0, "xfn_sx"], xa_append_fast(sx_rbp, [[21]])), None, 0, True)))
                                                                                            else None
                                                                                        )
                                                                                        if al_truthy(xa_be_x64_ir_has_exact_op_p(sx_sd16, [45, 0, 1, 2, 16]))
                                                                                        else None
                                                                                    )
                                                                                    if al_truthy(xa_be_x64_ir_has_exact_op_p(sx_d16, [44, 2, 0, 1, 16]))
                                                                                    else None
                                                                                )
                                                                                if al_num_eq(xa_list_len(sx_r12), 1)
                                                                                else None
                                                                            )
                                                                            if al_truthy(xa_be_x64_ir_has_exact_op_p(sx_r12, [44, 2, 0, 12]))
                                                                            else None
                                                                        )
                                                                        if al_truthy(head(xa_be_x64_check_ir_opts(cons([0, "xfn_sx"], xa_append_fast(sx_rsp, [[21]])), None, 0, True)))
                                                                        else None
                                                                    )
                                                                    if al_truthy(xa_be_x64_ir_has_exact_op_p(sx_rsp, [148, 11, 0, 11, 3, 0]))
                                                                    else None
                                                                )
                                                                if (not al_truthy(xa_be_x64_ir_has_op_p(sx_rsp, 44)))
                                                                else None
                                                            )
                                                            if al_truthy(xa_be_x64_ir_has_exact_op_p(sx_r13, [44, 2, 13, 1]))
                                                            else None
                                                        )
                                                        if al_truthy(xa_be_x64_ir_has_exact_op_p(sx_rbp, [44, 2, 5, 1]))
                                                        else None
                                                    )
                                                    if al_num_eq(xa_list_len(sx_s8), 1)
                                                    else None
                                                )
                                                if al_truthy(xa_be_x64_ir_has_exact_op_p(sx_s8, [41, 0, 1, 2]))
                                                else None
                                            )
                                            if al_num_eq(xa_list_len(sx_s32), 1)
                                            else None
                                        )
                                        if al_truthy(xa_be_x64_ir_has_exact_op_p(sx_s32, [43, 0, 1, 2]))
                                        else None
                                    )
                                    if al_num_eq(xa_list_len(sx_s64), 1)
                                    else None
                                )
                                if al_truthy(xa_be_x64_ir_has_exact_op_p(sx_s64, [45, 0, 1, 2]))
                                else None
                            )
                            if al_truthy(xa_be_x64_ir_has_exact_op_p(sx_l8, [40, 2, 0, 1]))
                            else None
                        )
                        if al_num_eq(xa_be_x64_ir_count_op(sx_l32, 36, 0), 0)
                        else None
                    )
                    if al_num_eq(xa_be_x64_ir_count_op(sx_l32, 34, 0), 0)
                    else None
                )
                if al_truthy(xa_be_x64_ir_has_exact_op_p(sx_l32, [120, 2, 0, 1]))
                else None
            )
            if al_num_eq(xa_list_len(sx_l64), 1)
            else None
        )
        if al_truthy(xa_be_x64_ir_has_exact_op_p(sx_l64, [44, 2, 0, 1]))
        else None
    )
    r3_nogc_ok = (
        al_bool((nth(3, xa_be_x64_rt_abi("rt_b_lt")) is None)) and
        (
            al_bool((nth(3, xa_be_x64_rt_abi("rt_b_gt")) is None)) and
            (
                al_bool((nth(3, xa_be_x64_rt_abi("rt_b_le")) is None)) and
                (
                    al_bool((nth(3, xa_be_x64_rt_abi("rt_b_ge")) is None)) and
                    (
                        al_bool((nth(3, xa_be_x64_rt_abi("rt_b_num_eq")) is None)) and
                        (
                            al_bool((nth(3, xa_be_x64_rt_abi("rt_b_nth")) is None)) and
                            (
                                al_bool((nth(3, xa_be_x64_rt_abi("rt_f64_both")) is None)) and
                                (
                                    al_bool((nth(3, xa_be_x64_rt_abi("rt_big_cmp_abs")) is None)) and
                                    (
                                        al_bool((nth(3, xa_be_x64_rt_abi("rt_el_core")) is None)) and
                                        (
                                            al_bool((nth(3, xa_be_x64_rt_abi("rt_ryu_ent_mv")) is None)) and
                                            (
                                                al_equal(nth(3, xa_be_x64_rt_abi("rt_b_int")), True) and
                                                (
                                                    al_equal(nth(3, xa_be_x64_rt_abi("rt_b_f64_to_int")), True) and
                                                    (
                                                        al_equal(nth(3, xa_be_x64_rt_abi("rt_b_string_to_number")), True) and
                                                        (
                                                            al_equal(nth(3, xa_be_x64_rt_abi("rt_b_string_ref")), True) and
                                                            al_equal(nth(3, xa_be_x64_rt_abi("rt_b_elt")), True)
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
    r3_src = "(air-module r3_mod\n              (func r3_clz_leaf ((x i64)) -> (i64)\n                (attrs (effects) (caps))\n                (block entry ((x i64))\n                  (= (z i64) (l.clz x))\n                  (ret z)))\n              (func r3_sel_leaf ((c b1) (a i64) (b i64)) -> (i64)\n                (attrs (effects) (caps))\n                (block entry ((c b1) (a i64) (b i64))\n                  (= (s i64) (l.select c a b))\n                  (ret s)))\n              (func r3_load_leaf ((p ptr)) -> (i64)\n                (attrs (effects read) (caps))\n                (block entry ((p ptr))\n                  (= (v i64) (l.load (type i64) p (i 8)))\n                  (= (w i64) (l.shl v (i 2)))\n                  (ret w)))\n              (func r3_bswap_fallback ((x i64)) -> (i64)\n                (attrs (effects trap) (caps))\n                (block entry ((x i64))\n                  (= (y i64) (l.bswap x))\n                  (= (z i64) (call r3_clz_leaf y))\n                  (ret z)))\n              (func r3_mem_ops ((d ptr) (s ptr) (n i64)) -> (i64)\n                (attrs (effects read write) (caps))\n                (block entry ((d ptr) (s ptr) (n i64))\n                  (l.memset d (i 65) n)\n                  (l.memcpy d s n)\n                  (ret n))))"
    r3_pr = xa_air_parse_str(r3_src)
    return xa_be_x64_selftest_c8([
        _jtbl_mask_check,
        abi_vec,
        abi_cons,
        abi_fxadd,
        abi_vsum,
        abi_auw,
        abi_self,
        abi_unk,
        abi_schk,
        abi_srstr,
        abi_srsym,
        abi_mgsr,
        abi_sreq,
        abi_nump,
        abi_v2i,
        abi_i2v,
        abi_fbox,
        abi_rst,
        abi_rsp,
        abi_rdl,
        abi_rmb,
        abi_par,
        abi_fut,
        abi_frc,
        abi_spw,
        abi_snd,
        abi_rcv,
        abi_rtm,
        abi_mon,
        abi_pmp,
        abi_pmv,
        abi_pfd,
        abi_hmc,
        hijack_fm,
        abi_ok,
        air_src,
        pr,
        parsed_ok,
        mod_ir,
        fn_lbl_map,
        cmod0,
        res_full,
        res_fast,
        full_ok,
        fast_ok,
        m3_ir,
        arith_ir,
        simd_ir,
        leaf_ir,
        self_gc_ir,
        m3_checks,
        peep_ok,
        vb_src,
        vb_pr,
        vb_res,
        vb_ok,
        cs_src,
        cs_pr,
        cs_fn0,
        cs_blk0,
        cs_insts,
        cs_fn1,
        cs_res_full,
        cs_res_fast,
        cs_ok,
        par_cmod,
        par_lbl_ok,
        neg_chk,
        neg_ok,
        h2_src,
        h2_pr,
        h2_opt,
        h2_res,
        h2_ok,
        self_counted_ok,
        priv_src,
        priv_pr,
        priv_mod,
        priv_nopriv_err,
        priv_res_full,
        priv_res_fast,
        priv_ir_full,
        priv_ir_fast,
        priv_ok,
        m4b_sys_ok,
        m4b_src,
        m4b_pr,
        m4b_mod,
        m4b_res,
        m4b_irs,
        m4b_al_ir,
        m4b_fl_ir,
        m4b_sy_ir,
        m4b_ok,
        sh_fr,
        sh_vm,
        sh_lm,
        sh_ir,
        sh_ok,
        lim_ok,
        sx_vm,
        sx_lm,
        sx_l64,
        sx_l32,
        sx_l8,
        sx_s64,
        sx_s32,
        sx_s8,
        sx_rbp,
        sx_r13,
        sx_rsp,
        sx_r12,
        sx_d16,
        sx_sd16,
        sx_ok,
        r3_nogc_ok,
        r3_src,
        r3_pr
    ])

# Continuation #7 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks.
def xa_be_x64_selftest_c8(s):
    _jtbl_mask_check = s[0]
    abi_vec = s[1]
    abi_cons = s[2]
    abi_fxadd = s[3]
    abi_vsum = s[4]
    abi_auw = s[5]
    abi_self = s[6]
    abi_unk = s[7]
    abi_schk = s[8]
    abi_srstr = s[9]
    abi_srsym = s[10]
    abi_mgsr = s[11]
    abi_sreq = s[12]
    abi_nump = s[13]
    abi_v2i = s[14]
    abi_i2v = s[15]
    abi_fbox = s[16]
    abi_rst = s[17]
    abi_rsp = s[18]
    abi_rdl = s[19]
    abi_rmb = s[20]
    abi_par = s[21]
    abi_fut = s[22]
    abi_frc = s[23]
    abi_spw = s[24]
    abi_snd = s[25]
    abi_rcv = s[26]
    abi_rtm = s[27]
    abi_mon = s[28]
    abi_pmp = s[29]
    abi_pmv = s[30]
    abi_pfd = s[31]
    abi_hmc = s[32]
    hijack_fm = s[33]
    abi_ok = s[34]
    air_src = s[35]
    pr = s[36]
    parsed_ok = s[37]
    mod_ir = s[38]
    fn_lbl_map = s[39]
    cmod0 = s[40]
    res_full = s[41]
    res_fast = s[42]
    full_ok = s[43]
    fast_ok = s[44]
    m3_ir = s[45]
    arith_ir = s[46]
    simd_ir = s[47]
    leaf_ir = s[48]
    self_gc_ir = s[49]
    m3_checks = s[50]
    peep_ok = s[51]
    vb_src = s[52]
    vb_pr = s[53]
    vb_res = s[54]
    vb_ok = s[55]
    cs_src = s[56]
    cs_pr = s[57]
    cs_fn0 = s[58]
    cs_blk0 = s[59]
    cs_insts = s[60]
    cs_fn1 = s[61]
    cs_res_full = s[62]
    cs_res_fast = s[63]
    cs_ok = s[64]
    par_cmod = s[65]
    par_lbl_ok = s[66]
    neg_chk = s[67]
    neg_ok = s[68]
    h2_src = s[69]
    h2_pr = s[70]
    h2_opt = s[71]
    h2_res = s[72]
    h2_ok = s[73]
    self_counted_ok = s[74]
    priv_src = s[75]
    priv_pr = s[76]
    priv_mod = s[77]
    priv_nopriv_err = s[78]
    priv_res_full = s[79]
    priv_res_fast = s[80]
    priv_ir_full = s[81]
    priv_ir_fast = s[82]
    priv_ok = s[83]
    m4b_sys_ok = s[84]
    m4b_src = s[85]
    m4b_pr = s[86]
    m4b_mod = s[87]
    m4b_res = s[88]
    m4b_irs = s[89]
    m4b_al_ir = s[90]
    m4b_fl_ir = s[91]
    m4b_sy_ir = s[92]
    m4b_ok = s[93]
    sh_fr = s[94]
    sh_vm = s[95]
    sh_lm = s[96]
    sh_ir = s[97]
    sh_ok = s[98]
    lim_ok = s[99]
    sx_vm = s[100]
    sx_lm = s[101]
    sx_l64 = s[102]
    sx_l32 = s[103]
    sx_l8 = s[104]
    sx_s64 = s[105]
    sx_s32 = s[106]
    sx_s8 = s[107]
    sx_rbp = s[108]
    sx_r13 = s[109]
    sx_rsp = s[110]
    sx_r12 = s[111]
    sx_d16 = s[112]
    sx_sd16 = s[113]
    sx_ok = s[114]
    r3_nogc_ok = s[115]
    r3_src = s[116]
    r3_pr = s[117]
    r3_mod = (tail(r3_pr) if al_truthy(head(r3_pr)) else None)
    r3_fn_map = (
        lambda m:
            (
                lambda m_2:
                    (
                        lambda m_3:
                            (
                                lambda m_4:
                                    (
                                        lambda m_5:
                                            (lambda m_6: m_6)(map_put(m_5, "r3_mem_ops", ["xfn_r3_mem", "xclo_r3_mem", 3]))
                                    )(map_put(m_4, "r3_bswap_fallback", ["xfn_r3_bswap", "xclo_r3_bswap", 1]))
                            )(map_put(m_3, "r3_load_leaf", ["xfn_r3_load", "xclo_r3_load", 1]))
                    )(map_put(m_2, "r3_sel_leaf", ["xfn_r3_sel", "xclo_r3_sel", 3]))
            )(map_put(m, "r3_clz_leaf", ["xfn_r3_clz", "xclo_r3_clz", 1]))
    )({})
    r3_res = (
        xa_air_err("r3 parse")
        if (r3_mod is None)
        else xa_be_x64_compile_mod(r3_mod, r3_fn_map, cmod0, None)
    )
    r3_irs = (None if al_truthy(xa_air_err_p(r3_res)) else nth(0, tail(r3_res)))
    r3_clz_ir = (None if (r3_irs is None) else nth(0, r3_irs))
    r3_sel_ir = (None if (r3_irs is None) else nth(1, r3_irs))
    r3_load_ir = (None if (r3_irs is None) else nth(2, r3_irs))
    r3_bsw_ir = (None if (r3_irs is None) else nth(3, r3_irs))
    r3_mem_ir = (None if (r3_irs is None) else nth(4, r3_irs))
    sel_vm = map_put(map_put(map_put({}, "f", 2), "t", 1), "c", 0)
    sel_lm_c = map_put(map_put(map_put({}, 2, "rdx"), 1, "rcx"), 0, "rax")
    sel_c_alias = reverse(
        nth(
            0,
            xa_be_x64_emit_select(
                cons(sym("gpr"), 0),
                [sym("var"), "c"],
                [sym("var"), "t"],
                [sym("imm-i"), 9],
                sel_lm_c,
                sel_vm,
                sh_fr,
                {},
                [None, None, cmod0]
            )
        )
    )
    sel_t_alias = reverse(
        nth(
            0,
            xa_be_x64_emit_select(
                cons(sym("gpr"), 1),
                [sym("var"), "c"],
                [sym("var"), "t"],
                [sym("imm-i"), 9],
                sel_lm_c,
                sel_vm,
                sh_fr,
                {},
                [None, None, cmod0]
            )
        )
    )
    sel_f_alias = reverse(
        nth(
            0,
            xa_be_x64_emit_select(
                cons(sym("gpr"), 2),
                [sym("var"), "c"],
                [sym("imm-i"), 4],
                [sym("var"), "f"],
                sel_lm_c,
                sel_vm,
                sh_fr,
                {},
                [None, None, cmod0]
            )
        )
    )
    sel_str_c = reverse(
        nth(
            0,
            xa_be_x64_emit_select(
                cons(sym("gpr"), 0),
                [sym("var"), "c"],
                [sym("imm-str"), "hi"],
                [sym("imm-nil")],
                sel_lm_c,
                sel_vm,
                sh_fr,
                {},
                [None, None, cmod0]
            )
        )
    )
    clz_alias = reverse(
        nth(
            0,
            xa_be_x64_emit_clz_clean(
                cons(sym("gpr"), 0),
                [sym("var"), "c"],
                sel_lm_c,
                sel_vm,
                sh_fr,
                {},
                [None, None, cmod0]
            )
        )
    )
    r3_ok = (
        (
            (
                (
                    (
                        (
                            (
                                (
                                    (
                                        (
                                            (
                                                (
                                                    (
                                                        (
                                                            (
                                                                (
                                                                    (
                                                                        (
                                                                            (
                                                                                (
                                                                                    (
                                                                                        (
                                                                                            (
                                                                                                (
                                                                                                    (
                                                                                                        (
                                                                                                            (
                                                                                                                xa_be_x64_ir_has_op_p(r3_bsw_ir, 18)
                                                                                                                if (not al_truthy(xa_be_x64_ir_has_op_p(r3_load_ir, 18)))
                                                                                                                else None
                                                                                                            )
                                                                                                            if al_truthy(xa_be_x64_ir_has_op_p(sel_str_c, 5))
                                                                                                            else None
                                                                                                        )
                                                                                                        if al_truthy(xa_be_x64_ir_has_exact_op_p(sel_f_alias, [76, "ne", 2, 11]))
                                                                                                        else None
                                                                                                    )
                                                                                                    if al_truthy(xa_be_x64_ir_has_exact_op_p(sel_t_alias, [76, "e", 1, 11]))
                                                                                                    else None
                                                                                                )
                                                                                                if al_truthy(xa_be_x64_ir_has_exact_op_p(sel_c_alias, [76, "ne", 0, 1]))
                                                                                                else None
                                                                                            )
                                                                                            if al_truthy(xa_be_x64_ir_has_exact_op_p(sel_c_alias, [28, 0, 0]))
                                                                                            else None
                                                                                        )
                                                                                        if (not al_truthy(xa_be_x64_ir_has_op_p(r3_sel_ir, 18)))
                                                                                        else None
                                                                                    )
                                                                                    if (not al_truthy(xa_be_x64_ir_has_op_p(r3_sel_ir, 7)))
                                                                                    else None
                                                                                )
                                                                                if al_num_eq(xa_be_x64_ir_count_op(r3_sel_ir, 5, 0), 1)
                                                                                else None
                                                                            )
                                                                            if al_truthy(xa_be_x64_ir_has_op_p(r3_sel_ir, 76))
                                                                            else None
                                                                        )
                                                                        if al_truthy(xa_be_x64_ir_has_op_p(r3_mem_ir, 54))
                                                                        else None
                                                                    )
                                                                    if al_truthy(xa_be_x64_ir_has_op_p(r3_mem_ir, 55))
                                                                    else None
                                                                )
                                                                if al_truthy(xa_be_x64_ir_has_op_p(r3_mem_ir, 39))
                                                                else None
                                                            )
                                                            if al_truthy(xa_be_x64_ir_has_exact_op_p(r3_mem_ir, [3, 7, 0, 0]))
                                                            else None
                                                        )
                                                        if al_truthy(xa_be_x64_ir_has_op_p(r3_mem_ir, 37))
                                                        else None
                                                    )
                                                    if al_truthy(xa_be_x64_ir_has_exact_op_p(r3_mem_ir, [4, 0, 72340172838076673]))
                                                    else None
                                                )
                                                if al_truthy(xa_be_x64_ir_has_exact_op_p(clz_alias, [76, "ne", 0, 11]))
                                                else None
                                            )
                                            if al_truthy(xa_be_x64_ir_has_exact_op_p(clz_alias, [139, 11, 11]))
                                            else None
                                        )
                                        if al_truthy(xa_be_x64_ir_has_exact_op_p(clz_alias, [4, 0, 127]))
                                        else None
                                    )
                                    if al_truthy(xa_be_x64_ir_has_exact_op_p(clz_alias, [1, 11, 0]))
                                    else None
                                )
                                if (not al_truthy(xa_be_x64_ir_has_op_p(r3_clz_ir, 18)))
                                else None
                            )
                            if al_truthy(xa_be_x64_ir_has_op_p(r3_clz_ir, 33))
                            else None
                        )
                        if al_truthy(xa_be_x64_ir_has_op_p(r3_clz_ir, 139))
                        else None
                    )
                    if al_truthy(xa_be_x64_check_all_fns_ir(r3_irs, xa_air_mod_funcs(r3_mod)))
                    else None
                )
                if (not al_truthy(xa_air_err_p(r3_res)))
                else None
            )
            if (not (r3_mod is None))
            else None
        )
        if al_truthy(r3_nogc_ok)
        else None
    )
    r4e_src = "(air-module r4e_mod\n              (func r4e_mcp_imm ((d ptr) (s ptr)) -> (i64)\n                (attrs (effects read write) (caps))\n                (block entry ((d ptr) (s ptr))\n                  (l.memcpy d s (i 15))\n                  (ret (i 15))))\n              (func r4e_call_clo_fast ((c val) (a val)) -> (val)\n                (attrs (effects read write alloc move hp trap div sync) (caps dyn))\n                (block entry ((c val) (a val))\n                  (= (r val) (call.clo c c a))\n                  (ret r))))"
    return xa_be_x64_selftest_c9([
        _jtbl_mask_check,
        abi_vec,
        abi_cons,
        abi_fxadd,
        abi_vsum,
        abi_auw,
        abi_self,
        abi_unk,
        abi_schk,
        abi_srstr,
        abi_srsym,
        abi_mgsr,
        abi_sreq,
        abi_nump,
        abi_v2i,
        abi_i2v,
        abi_fbox,
        abi_rst,
        abi_rsp,
        abi_rdl,
        abi_rmb,
        abi_par,
        abi_fut,
        abi_frc,
        abi_spw,
        abi_snd,
        abi_rcv,
        abi_rtm,
        abi_mon,
        abi_pmp,
        abi_pmv,
        abi_pfd,
        abi_hmc,
        hijack_fm,
        abi_ok,
        air_src,
        pr,
        parsed_ok,
        mod_ir,
        fn_lbl_map,
        cmod0,
        res_full,
        res_fast,
        full_ok,
        fast_ok,
        m3_ir,
        arith_ir,
        simd_ir,
        leaf_ir,
        self_gc_ir,
        m3_checks,
        peep_ok,
        vb_src,
        vb_pr,
        vb_res,
        vb_ok,
        cs_src,
        cs_pr,
        cs_fn0,
        cs_blk0,
        cs_insts,
        cs_fn1,
        cs_res_full,
        cs_res_fast,
        cs_ok,
        par_cmod,
        par_lbl_ok,
        neg_chk,
        neg_ok,
        h2_src,
        h2_pr,
        h2_opt,
        h2_res,
        h2_ok,
        self_counted_ok,
        priv_src,
        priv_pr,
        priv_mod,
        priv_nopriv_err,
        priv_res_full,
        priv_res_fast,
        priv_ir_full,
        priv_ir_fast,
        priv_ok,
        m4b_sys_ok,
        m4b_src,
        m4b_pr,
        m4b_mod,
        m4b_res,
        m4b_irs,
        m4b_al_ir,
        m4b_fl_ir,
        m4b_sy_ir,
        m4b_ok,
        sh_fr,
        sh_vm,
        sh_lm,
        sh_ir,
        sh_ok,
        lim_ok,
        sx_vm,
        sx_lm,
        sx_l64,
        sx_l32,
        sx_l8,
        sx_s64,
        sx_s32,
        sx_s8,
        sx_rbp,
        sx_r13,
        sx_rsp,
        sx_r12,
        sx_d16,
        sx_sd16,
        sx_ok,
        r3_nogc_ok,
        r3_src,
        r3_pr,
        r3_mod,
        r3_fn_map,
        r3_res,
        r3_irs,
        r3_clz_ir,
        r3_sel_ir,
        r3_load_ir,
        r3_bsw_ir,
        r3_mem_ir,
        sel_vm,
        sel_lm_c,
        sel_c_alias,
        sel_t_alias,
        sel_f_alias,
        sel_str_c,
        clz_alias,
        r3_ok,
        r4e_src
    ])

# Continuation #8 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks.
def xa_be_x64_selftest_c9(s):
    _jtbl_mask_check = s[0]
    abi_vec = s[1]
    abi_cons = s[2]
    abi_fxadd = s[3]
    abi_vsum = s[4]
    abi_auw = s[5]
    abi_self = s[6]
    abi_unk = s[7]
    abi_schk = s[8]
    abi_srstr = s[9]
    abi_srsym = s[10]
    abi_mgsr = s[11]
    abi_sreq = s[12]
    abi_nump = s[13]
    abi_v2i = s[14]
    abi_i2v = s[15]
    abi_fbox = s[16]
    abi_rst = s[17]
    abi_rsp = s[18]
    abi_rdl = s[19]
    abi_rmb = s[20]
    abi_par = s[21]
    abi_fut = s[22]
    abi_frc = s[23]
    abi_spw = s[24]
    abi_snd = s[25]
    abi_rcv = s[26]
    abi_rtm = s[27]
    abi_mon = s[28]
    abi_pmp = s[29]
    abi_pmv = s[30]
    abi_pfd = s[31]
    abi_hmc = s[32]
    hijack_fm = s[33]
    abi_ok = s[34]
    air_src = s[35]
    pr = s[36]
    parsed_ok = s[37]
    mod_ir = s[38]
    fn_lbl_map = s[39]
    cmod0 = s[40]
    res_full = s[41]
    res_fast = s[42]
    full_ok = s[43]
    fast_ok = s[44]
    m3_ir = s[45]
    arith_ir = s[46]
    simd_ir = s[47]
    leaf_ir = s[48]
    self_gc_ir = s[49]
    m3_checks = s[50]
    peep_ok = s[51]
    vb_src = s[52]
    vb_pr = s[53]
    vb_res = s[54]
    vb_ok = s[55]
    cs_src = s[56]
    cs_pr = s[57]
    cs_fn0 = s[58]
    cs_blk0 = s[59]
    cs_insts = s[60]
    cs_fn1 = s[61]
    cs_res_full = s[62]
    cs_res_fast = s[63]
    cs_ok = s[64]
    par_cmod = s[65]
    par_lbl_ok = s[66]
    neg_chk = s[67]
    neg_ok = s[68]
    h2_src = s[69]
    h2_pr = s[70]
    h2_opt = s[71]
    h2_res = s[72]
    h2_ok = s[73]
    self_counted_ok = s[74]
    priv_src = s[75]
    priv_pr = s[76]
    priv_mod = s[77]
    priv_nopriv_err = s[78]
    priv_res_full = s[79]
    priv_res_fast = s[80]
    priv_ir_full = s[81]
    priv_ir_fast = s[82]
    priv_ok = s[83]
    m4b_sys_ok = s[84]
    m4b_src = s[85]
    m4b_pr = s[86]
    m4b_mod = s[87]
    m4b_res = s[88]
    m4b_irs = s[89]
    m4b_al_ir = s[90]
    m4b_fl_ir = s[91]
    m4b_sy_ir = s[92]
    m4b_ok = s[93]
    sh_fr = s[94]
    sh_vm = s[95]
    sh_lm = s[96]
    sh_ir = s[97]
    sh_ok = s[98]
    lim_ok = s[99]
    sx_vm = s[100]
    sx_lm = s[101]
    sx_l64 = s[102]
    sx_l32 = s[103]
    sx_l8 = s[104]
    sx_s64 = s[105]
    sx_s32 = s[106]
    sx_s8 = s[107]
    sx_rbp = s[108]
    sx_r13 = s[109]
    sx_rsp = s[110]
    sx_r12 = s[111]
    sx_d16 = s[112]
    sx_sd16 = s[113]
    sx_ok = s[114]
    r3_nogc_ok = s[115]
    r3_src = s[116]
    r3_pr = s[117]
    r3_mod = s[118]
    r3_fn_map = s[119]
    r3_res = s[120]
    r3_irs = s[121]
    r3_clz_ir = s[122]
    r3_sel_ir = s[123]
    r3_load_ir = s[124]
    r3_bsw_ir = s[125]
    r3_mem_ir = s[126]
    sel_vm = s[127]
    sel_lm_c = s[128]
    sel_c_alias = s[129]
    sel_t_alias = s[130]
    sel_f_alias = s[131]
    sel_str_c = s[132]
    clz_alias = s[133]
    r3_ok = s[134]
    r4e_src = s[135]
    r4e_pr = xa_air_parse_str(r4e_src)
    r4e_mod = (tail(r4e_pr) if al_truthy(head(r4e_pr)) else None)
    r4e_res = (
        xa_air_err("r4e parse")
        if (r4e_mod is None)
        else xa_be_x64_compile_mod(r4e_mod, {}, cmod0, None)
    )
    r4e_irs = (None if al_truthy(xa_air_err_p(r4e_res)) else nth(0, tail(r4e_res)))
    r4e_mcp_ir = (None if (r4e_irs is None) else nth(0, r4e_irs))
    r4e_clo_ir = (None if (r4e_irs is None) else nth(1, r4e_irs))
    r4e_ok = (
        (
            (
                (
                    (
                        (
                            (
                                (
                                    (
                                        (
                                            (
                                                (
                                                    xa_be_x64_ir_has_exact_op_p(r4e_clo_ir, [9, "rt_call_clo"])
                                                    if al_truthy(xa_be_x64_ir_has_exact_op_p(r4e_clo_ir, [59, 11]))
                                                    else None
                                                )
                                                if al_truthy(xa_be_x64_ir_has_op_p(r3_mem_ir, 38))
                                                else None
                                            )
                                            if al_truthy(xa_be_x64_ir_has_cmp_imm_p(r3_mem_ir, 64))
                                            else None
                                        )
                                        if al_truthy(xa_be_x64_ir_has_exact_op_p(r4e_mcp_ir, [3, 7, 7, 1]))
                                        else None
                                    )
                                    if al_truthy(xa_be_x64_ir_has_exact_op_p(r4e_mcp_ir, [3, 7, 0, 11]))
                                    else None
                                )
                                if al_truthy(xa_be_x64_ir_has_exact_op_p(r4e_mcp_ir, [2, 1, 6, 7]))
                                else None
                            )
                            if al_truthy(xa_be_x64_ir_has_exact_op_p(r4e_mcp_ir, [2, 11, 6, 0]))
                            else None
                        )
                        if (not al_truthy(xa_be_x64_ir_has_op_p(r4e_mcp_ir, 54)))
                        else None
                    )
                    if (not al_truthy(xa_be_x64_ir_has_op_p(r4e_mcp_ir, 55)))
                    else None
                )
                if al_truthy(xa_be_x64_check_all_fns_ir(r4e_irs, xa_air_mod_funcs(r4e_mod)))
                else None
            )
            if (not al_truthy(xa_air_err_p(r4e_res)))
            else None
        )
        if (not (r4e_mod is None))
        else None
    )
    abi_f64str = xa_be_x64_rt_abi("rt_f64_to_str_raw")
    r5_src = "(air-module r5_mod\n              (func r5_ops ((p ptr) (x i64) (y i64)) -> (i64)\n                (attrs (effects read write div) (caps))\n                (block entry ((p ptr) (x i64) (y i64))\n                  (l.store (type i64) p (i 8) (i 0))\n                  (= (w16 i16) (l.load (type i16) p (i 16)))\n                  (l.store (type i16) p (i 16) w16)\n                  (= (w32 i32) (l.trunc x))\n                  (= (w32e i64) (l.sext w32))\n                  (= (m5 i64) (l.mul x (i 5)))\n                  (= (a3 i64) (l.add y w32e))\n                  (= (negp b1) (l.lt x (i 0)))\n                  (= (neg64 i64) (l.zext negp))\n                  (= (s0 i64) (l.add m5 a3))\n                  (= (s1 i64) (l.add s0 neg64))\n                  (jump (loop_hdr s1)))\n                (block loop_hdr ((k i64)) (attrs loop-header)\n                  (= (k1 i64) (l.sub k (i 1)))\n                  (= (done b1) (l.eq k1 (i 0)))\n                  (br done (exit_b k1) (loop_hdr k1)))\n                (block exit_b ((res i64))\n                  (ret res)))\n              (func r5_f64_str ((f f64)) -> (val)\n                (attrs (effects read write alloc move hp trap div) (caps))\n                (block entry ((f f64))\n                  (= (s val) (call.rt (sym rt_f64_to_str_raw) f))\n                  (ret s)))\n              (func r5_cret ((a0 val) (a1 val)) -> (val)\n                (attrs (effects read write move hp trap noreturn) (caps))\n                (block entry ((a0 val) (a1 val))\n                  (h.catch-ret a0 a1))))"
    r5_pr = xa_air_parse_str(r5_src)
    r5_mod = (tail(r5_pr) if al_truthy(head(r5_pr)) else None)
    r5_res = (xa_air_err("r5 parse") if (r5_mod is None) else xa_be_x64_compile_mod(r5_mod, {}, cmod0, None))
    r5_irs = (None if al_truthy(xa_air_err_p(r5_res)) else nth(0, tail(r5_res)))
    r5_ops_ir = (None if (r5_irs is None) else nth(0, r5_irs))
    r5_f64_ir = (None if (r5_irs is None) else nth(1, r5_irs))
    r5_cr_ir = (None if (r5_irs is None) else nth(2, r5_irs))
    tc_auw_idx = xa_be_x64_ir_index_exact(r5_cr_ir, [9, "rt_arena_unwind_to"], 0)
    tc_mvc_idx = xa_be_x64_ir_index_exact(r5_cr_ir, [71, 216, 11], 0)
    tc_mvm_idx = xa_be_x64_ir_index_exact(r5_cr_ir, [71, 224, 10], 0)
    return xa_be_x64_selftest_c10([
        _jtbl_mask_check,
        abi_vec,
        abi_cons,
        abi_fxadd,
        abi_vsum,
        abi_auw,
        abi_self,
        abi_unk,
        abi_schk,
        abi_srstr,
        abi_srsym,
        abi_mgsr,
        abi_sreq,
        abi_nump,
        abi_v2i,
        abi_i2v,
        abi_fbox,
        abi_rst,
        abi_rsp,
        abi_rdl,
        abi_rmb,
        abi_par,
        abi_fut,
        abi_frc,
        abi_spw,
        abi_snd,
        abi_rcv,
        abi_rtm,
        abi_mon,
        abi_pmp,
        abi_pmv,
        abi_pfd,
        abi_hmc,
        hijack_fm,
        abi_ok,
        air_src,
        pr,
        parsed_ok,
        mod_ir,
        fn_lbl_map,
        cmod0,
        res_full,
        res_fast,
        full_ok,
        fast_ok,
        m3_ir,
        arith_ir,
        simd_ir,
        leaf_ir,
        self_gc_ir,
        m3_checks,
        peep_ok,
        vb_src,
        vb_pr,
        vb_res,
        vb_ok,
        cs_src,
        cs_pr,
        cs_fn0,
        cs_blk0,
        cs_insts,
        cs_fn1,
        cs_res_full,
        cs_res_fast,
        cs_ok,
        par_cmod,
        par_lbl_ok,
        neg_chk,
        neg_ok,
        h2_src,
        h2_pr,
        h2_opt,
        h2_res,
        h2_ok,
        self_counted_ok,
        priv_src,
        priv_pr,
        priv_mod,
        priv_nopriv_err,
        priv_res_full,
        priv_res_fast,
        priv_ir_full,
        priv_ir_fast,
        priv_ok,
        m4b_sys_ok,
        m4b_src,
        m4b_pr,
        m4b_mod,
        m4b_res,
        m4b_irs,
        m4b_al_ir,
        m4b_fl_ir,
        m4b_sy_ir,
        m4b_ok,
        sh_fr,
        sh_vm,
        sh_lm,
        sh_ir,
        sh_ok,
        lim_ok,
        sx_vm,
        sx_lm,
        sx_l64,
        sx_l32,
        sx_l8,
        sx_s64,
        sx_s32,
        sx_s8,
        sx_rbp,
        sx_r13,
        sx_rsp,
        sx_r12,
        sx_d16,
        sx_sd16,
        sx_ok,
        r3_nogc_ok,
        r3_src,
        r3_pr,
        r3_mod,
        r3_fn_map,
        r3_res,
        r3_irs,
        r3_clz_ir,
        r3_sel_ir,
        r3_load_ir,
        r3_bsw_ir,
        r3_mem_ir,
        sel_vm,
        sel_lm_c,
        sel_c_alias,
        sel_t_alias,
        sel_f_alias,
        sel_str_c,
        clz_alias,
        r3_ok,
        r4e_src,
        r4e_pr,
        r4e_mod,
        r4e_res,
        r4e_irs,
        r4e_mcp_ir,
        r4e_clo_ir,
        r4e_ok,
        abi_f64str,
        r5_src,
        r5_pr,
        r5_mod,
        r5_res,
        r5_irs,
        r5_ops_ir,
        r5_f64_ir,
        r5_cr_ir,
        tc_auw_idx,
        tc_mvc_idx,
        tc_mvm_idx
    ])

# Continuation #9 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks.
def xa_be_x64_selftest_c10(s):
    _jtbl_mask_check = s[0]
    abi_vec = s[1]
    abi_cons = s[2]
    abi_fxadd = s[3]
    abi_vsum = s[4]
    abi_auw = s[5]
    abi_self = s[6]
    abi_unk = s[7]
    abi_schk = s[8]
    abi_srstr = s[9]
    abi_srsym = s[10]
    abi_mgsr = s[11]
    abi_sreq = s[12]
    abi_nump = s[13]
    abi_v2i = s[14]
    abi_i2v = s[15]
    abi_fbox = s[16]
    abi_rst = s[17]
    abi_rsp = s[18]
    abi_rdl = s[19]
    abi_rmb = s[20]
    abi_par = s[21]
    abi_fut = s[22]
    abi_frc = s[23]
    abi_spw = s[24]
    abi_snd = s[25]
    abi_rcv = s[26]
    abi_rtm = s[27]
    abi_mon = s[28]
    abi_pmp = s[29]
    abi_pmv = s[30]
    abi_pfd = s[31]
    abi_hmc = s[32]
    hijack_fm = s[33]
    abi_ok = s[34]
    air_src = s[35]
    pr = s[36]
    parsed_ok = s[37]
    mod_ir = s[38]
    fn_lbl_map = s[39]
    cmod0 = s[40]
    res_full = s[41]
    res_fast = s[42]
    full_ok = s[43]
    fast_ok = s[44]
    m3_ir = s[45]
    arith_ir = s[46]
    simd_ir = s[47]
    leaf_ir = s[48]
    self_gc_ir = s[49]
    m3_checks = s[50]
    peep_ok = s[51]
    vb_src = s[52]
    vb_pr = s[53]
    vb_res = s[54]
    vb_ok = s[55]
    cs_src = s[56]
    cs_pr = s[57]
    cs_fn0 = s[58]
    cs_blk0 = s[59]
    cs_insts = s[60]
    cs_fn1 = s[61]
    cs_res_full = s[62]
    cs_res_fast = s[63]
    cs_ok = s[64]
    par_cmod = s[65]
    par_lbl_ok = s[66]
    neg_chk = s[67]
    neg_ok = s[68]
    h2_src = s[69]
    h2_pr = s[70]
    h2_opt = s[71]
    h2_res = s[72]
    h2_ok = s[73]
    self_counted_ok = s[74]
    priv_src = s[75]
    priv_pr = s[76]
    priv_mod = s[77]
    priv_nopriv_err = s[78]
    priv_res_full = s[79]
    priv_res_fast = s[80]
    priv_ir_full = s[81]
    priv_ir_fast = s[82]
    priv_ok = s[83]
    m4b_sys_ok = s[84]
    m4b_src = s[85]
    m4b_pr = s[86]
    m4b_mod = s[87]
    m4b_res = s[88]
    m4b_irs = s[89]
    m4b_al_ir = s[90]
    m4b_fl_ir = s[91]
    m4b_sy_ir = s[92]
    m4b_ok = s[93]
    sh_fr = s[94]
    sh_vm = s[95]
    sh_lm = s[96]
    sh_ir = s[97]
    sh_ok = s[98]
    lim_ok = s[99]
    sx_vm = s[100]
    sx_lm = s[101]
    sx_l64 = s[102]
    sx_l32 = s[103]
    sx_l8 = s[104]
    sx_s64 = s[105]
    sx_s32 = s[106]
    sx_s8 = s[107]
    sx_rbp = s[108]
    sx_r13 = s[109]
    sx_rsp = s[110]
    sx_r12 = s[111]
    sx_d16 = s[112]
    sx_sd16 = s[113]
    sx_ok = s[114]
    r3_nogc_ok = s[115]
    r3_src = s[116]
    r3_pr = s[117]
    r3_mod = s[118]
    r3_fn_map = s[119]
    r3_res = s[120]
    r3_irs = s[121]
    r3_clz_ir = s[122]
    r3_sel_ir = s[123]
    r3_load_ir = s[124]
    r3_bsw_ir = s[125]
    r3_mem_ir = s[126]
    sel_vm = s[127]
    sel_lm_c = s[128]
    sel_c_alias = s[129]
    sel_t_alias = s[130]
    sel_f_alias = s[131]
    sel_str_c = s[132]
    clz_alias = s[133]
    r3_ok = s[134]
    r4e_src = s[135]
    r4e_pr = s[136]
    r4e_mod = s[137]
    r4e_res = s[138]
    r4e_irs = s[139]
    r4e_mcp_ir = s[140]
    r4e_clo_ir = s[141]
    r4e_ok = s[142]
    abi_f64str = s[143]
    r5_src = s[144]
    r5_pr = s[145]
    r5_mod = s[146]
    r5_res = s[147]
    r5_irs = s[148]
    r5_ops_ir = s[149]
    r5_f64_ir = s[150]
    r5_cr_ir = s[151]
    tc_auw_idx = s[152]
    tc_mvc_idx = s[153]
    tc_mvm_idx = s[154]
    wb_only_pr = xa_air_parse_str("(air-module wb_only_x64\n                (func wb ((p val) (v val)) -> (val)\n                  (attrs (effects write) (caps))\n                  (block entry ((p val) (v val))\n                    (l.store.wb (type val) p (i 7) v)\n                    (ret p))))")
    wb_only_refs = (
        xa_air_rt_shake_scan_mod_fns(xa_air_mod_funcs(tail(wb_only_pr)), None)
        if al_truthy(head(wb_only_pr))
        else None
    )
    r5_cmp0 = reverse(
        nth(
            0,
            xa_be_x64_emit_cmp_b1(
                "l",
                cons(sym("gpr"), 0),
                [sym("var"), "b"],
                [sym("imm-i"), 0],
                sx_lm,
                sx_vm,
                sh_fr,
                {},
                [None, None, cmod0]
            )
        )
    )
    r5_ok = (
        (
            (
                (
                    (
                        (
                            (
                                (
                                    (
                                        (
                                            (
                                                (
                                                    (
                                                        (
                                                            (
                                                                (
                                                                    (
                                                                        (
                                                                            (
                                                                                (
                                                                                    (
                                                                                        (
                                                                                            (
                                                                                                (
                                                                                                    (
                                                                                                        xa_be_x64_ir_has_exact_op_p(r5_f64_ir, [150, 224, 0])
                                                                                                        if (not al_truthy(xa_be_x64_ir_has_op_p(r5_f64_ir, 80)))
                                                                                                        else None
                                                                                                    )
                                                                                                    if al_truthy(xa_be_x64_ir_has_exact_op_p(r5_f64_ir, [9, "rt_f64_to_str_raw"]))
                                                                                                    else None
                                                                                                )
                                                                                                if al_truthy(xa_be_x64_ir_has_op_p(r5_ops_ir, 51))
                                                                                                else None
                                                                                            )
                                                                                            if al_truthy(xa_be_x64_ir_has_exact_op_p(r5_ops_ir, [150, 224, 0]))
                                                                                            else None
                                                                                        )
                                                                                        if al_truthy(xa_be_x64_ir_has_op_p(r5_ops_ir, 148))
                                                                                        else None
                                                                                    )
                                                                                    if al_truthy(xa_be_x64_ir_has_op_p(r5_ops_ir, 145))
                                                                                    else None
                                                                                )
                                                                                if al_truthy(xa_be_x64_ir_has_op_p(r5_ops_ir, 144))
                                                                                else None
                                                                            )
                                                                            if al_truthy(xa_be_x64_ir_has_op_p(r5_ops_ir, 143))
                                                                            else None
                                                                        )
                                                                        if al_truthy(xa_be_x64_ir_has_op_p(r5_ops_ir, 142))
                                                                        else None
                                                                    )
                                                                    if (not al_truthy(xa_be_x64_ir_has_op_p(r5_ops_ir, 31)))
                                                                    else None
                                                                )
                                                                if al_truthy(xa_be_x64_ir_has_op_p(r5_ops_ir, 141))
                                                                else None
                                                            )
                                                            if al_truthy(xa_be_x64_ir_has_op_p(r5_ops_ir, 140))
                                                            else None
                                                        )
                                                        if al_truthy(xa_be_x64_ir_has_exact_op_p(r5_cmp0, [141, 0]))
                                                        else None
                                                    )
                                                    if al_truthy(xa_be_x64_ir_has_exact_op_p(r5_cmp0, [140, "s", 0]))
                                                    else None
                                                )
                                                if al_truthy(xa_be_x64_ir_has_exact_op_p(r5_cmp0, [28, 0, 0]))
                                                else None
                                            )
                                            if al_truthy(xa_air_rt_in_list_p("rt_rem_slot", wb_only_refs))
                                            else None
                                        )
                                        if (tc_auw_idx < tc_mvm_idx)
                                        else None
                                    )
                                    if (tc_auw_idx < tc_mvc_idx)
                                    else None
                                )
                                if (tc_auw_idx >= 0)
                                else None
                            )
                            if al_truthy(xa_be_x64_check_all_fns_ir(r5_irs, xa_air_mod_funcs(r5_mod)))
                            else None
                        )
                        if (not al_truthy(xa_air_err_p(r5_res)))
                        else None
                    )
                    if (not (r5_mod is None))
                    else None
                )
                if al_equal(nth(3, abi_f64str), True)
                else None
            )
            if (nth(2, abi_f64str) is None)
            else None
        )
        if al_equal(nth(1, abi_f64str), 1)
        else None
    )
    bj_pr = xa_air_parse_str("(air-module bj_mod (attrs privileged)\n                     (func bj_bug ((a i64) (b i64)) -> (i64)\n                       (attrs (effects div) (caps))\n                       (block entry ((a i64) (b i64))\n                         (= (c b1) (l.lt a b))\n                         (jump (j c)))\n                       (block j ((p b1))\n                         (br p (exit c) (retry)))\n                       (block retry ()\n                         (= (t1 b1) (l.eq a a))\n                         (jump (j t1)))\n                       (block exit ((res b1))\n                         (= (z i64) (l.zext res))\n                         (ret z))))")
    bj_mod = (tail(bj_pr) if al_truthy(head(bj_pr)) else raise_err(("bj parse: " + tail(bj_pr))))
    bj_fmap = map_put({}, "bj_bug", ["xfn_bj_bug", "xclo_bj_bug", 2])
    bj_res = xa_be_x64_compile_mod_opts(bj_mod, bj_fmap, cmod0, None, True)
    bj_ir = (None if al_truthy(xa_air_err_p(bj_res)) else nth(0, nth(0, tail(bj_res))))
    bi_and_ok = al_bool((xa_be_x64_and_test_info(
        xa_air_mk_inst([["t", "i64"]], "l.and", [[sym("var"), "x"], [sym("imm-i"), 7]], None, None, None),
        xa_air_mk_inst(
            [["c", "b1"]],
            "l.eq",
            [[sym("var"), "t"], [sym("imm-i"), -9223372036854775808]],
            None,
            None,
            None
        ),
        map_put({}, "t", 1),
        {},
        {},
        None
    ) is None))
    return xa_be_x64_selftest_c11([
        _jtbl_mask_check,
        abi_vec,
        abi_cons,
        abi_fxadd,
        abi_vsum,
        abi_auw,
        abi_self,
        abi_unk,
        abi_schk,
        abi_srstr,
        abi_srsym,
        abi_mgsr,
        abi_sreq,
        abi_nump,
        abi_v2i,
        abi_i2v,
        abi_fbox,
        abi_rst,
        abi_rsp,
        abi_rdl,
        abi_rmb,
        abi_par,
        abi_fut,
        abi_frc,
        abi_spw,
        abi_snd,
        abi_rcv,
        abi_rtm,
        abi_mon,
        abi_pmp,
        abi_pmv,
        abi_pfd,
        abi_hmc,
        hijack_fm,
        abi_ok,
        air_src,
        pr,
        parsed_ok,
        mod_ir,
        fn_lbl_map,
        cmod0,
        res_full,
        res_fast,
        full_ok,
        fast_ok,
        m3_ir,
        arith_ir,
        simd_ir,
        leaf_ir,
        self_gc_ir,
        m3_checks,
        peep_ok,
        vb_src,
        vb_pr,
        vb_res,
        vb_ok,
        cs_src,
        cs_pr,
        cs_fn0,
        cs_blk0,
        cs_insts,
        cs_fn1,
        cs_res_full,
        cs_res_fast,
        cs_ok,
        par_cmod,
        par_lbl_ok,
        neg_chk,
        neg_ok,
        h2_src,
        h2_pr,
        h2_opt,
        h2_res,
        h2_ok,
        self_counted_ok,
        priv_src,
        priv_pr,
        priv_mod,
        priv_nopriv_err,
        priv_res_full,
        priv_res_fast,
        priv_ir_full,
        priv_ir_fast,
        priv_ok,
        m4b_sys_ok,
        m4b_src,
        m4b_pr,
        m4b_mod,
        m4b_res,
        m4b_irs,
        m4b_al_ir,
        m4b_fl_ir,
        m4b_sy_ir,
        m4b_ok,
        sh_fr,
        sh_vm,
        sh_lm,
        sh_ir,
        sh_ok,
        lim_ok,
        sx_vm,
        sx_lm,
        sx_l64,
        sx_l32,
        sx_l8,
        sx_s64,
        sx_s32,
        sx_s8,
        sx_rbp,
        sx_r13,
        sx_rsp,
        sx_r12,
        sx_d16,
        sx_sd16,
        sx_ok,
        r3_nogc_ok,
        r3_src,
        r3_pr,
        r3_mod,
        r3_fn_map,
        r3_res,
        r3_irs,
        r3_clz_ir,
        r3_sel_ir,
        r3_load_ir,
        r3_bsw_ir,
        r3_mem_ir,
        sel_vm,
        sel_lm_c,
        sel_c_alias,
        sel_t_alias,
        sel_f_alias,
        sel_str_c,
        clz_alias,
        r3_ok,
        r4e_src,
        r4e_pr,
        r4e_mod,
        r4e_res,
        r4e_irs,
        r4e_mcp_ir,
        r4e_clo_ir,
        r4e_ok,
        abi_f64str,
        r5_src,
        r5_pr,
        r5_mod,
        r5_res,
        r5_irs,
        r5_ops_ir,
        r5_f64_ir,
        r5_cr_ir,
        tc_auw_idx,
        tc_mvc_idx,
        tc_mvm_idx,
        wb_only_pr,
        wb_only_refs,
        r5_cmp0,
        r5_ok,
        bj_pr,
        bj_mod,
        bj_fmap,
        bj_res,
        bj_ir,
        bi_and_ok
    ])

# Continuation #10 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks.
def xa_be_x64_selftest_c11(s):
    _jtbl_mask_check = s[0]
    abi_vec = s[1]
    abi_cons = s[2]
    abi_fxadd = s[3]
    abi_vsum = s[4]
    abi_auw = s[5]
    abi_self = s[6]
    abi_unk = s[7]
    abi_schk = s[8]
    abi_srstr = s[9]
    abi_srsym = s[10]
    abi_mgsr = s[11]
    abi_sreq = s[12]
    abi_nump = s[13]
    abi_v2i = s[14]
    abi_i2v = s[15]
    abi_fbox = s[16]
    abi_rst = s[17]
    abi_rsp = s[18]
    abi_rdl = s[19]
    abi_rmb = s[20]
    abi_par = s[21]
    abi_fut = s[22]
    abi_frc = s[23]
    abi_spw = s[24]
    abi_snd = s[25]
    abi_rcv = s[26]
    abi_rtm = s[27]
    abi_mon = s[28]
    abi_pmp = s[29]
    abi_pmv = s[30]
    abi_pfd = s[31]
    abi_hmc = s[32]
    hijack_fm = s[33]
    abi_ok = s[34]
    air_src = s[35]
    pr = s[36]
    parsed_ok = s[37]
    mod_ir = s[38]
    fn_lbl_map = s[39]
    cmod0 = s[40]
    res_full = s[41]
    res_fast = s[42]
    full_ok = s[43]
    fast_ok = s[44]
    m3_ir = s[45]
    arith_ir = s[46]
    simd_ir = s[47]
    leaf_ir = s[48]
    self_gc_ir = s[49]
    m3_checks = s[50]
    peep_ok = s[51]
    vb_src = s[52]
    vb_pr = s[53]
    vb_res = s[54]
    vb_ok = s[55]
    cs_src = s[56]
    cs_pr = s[57]
    cs_fn0 = s[58]
    cs_blk0 = s[59]
    cs_insts = s[60]
    cs_fn1 = s[61]
    cs_res_full = s[62]
    cs_res_fast = s[63]
    cs_ok = s[64]
    par_cmod = s[65]
    par_lbl_ok = s[66]
    neg_chk = s[67]
    neg_ok = s[68]
    h2_src = s[69]
    h2_pr = s[70]
    h2_opt = s[71]
    h2_res = s[72]
    h2_ok = s[73]
    self_counted_ok = s[74]
    priv_src = s[75]
    priv_pr = s[76]
    priv_mod = s[77]
    priv_nopriv_err = s[78]
    priv_res_full = s[79]
    priv_res_fast = s[80]
    priv_ir_full = s[81]
    priv_ir_fast = s[82]
    priv_ok = s[83]
    m4b_sys_ok = s[84]
    m4b_src = s[85]
    m4b_pr = s[86]
    m4b_mod = s[87]
    m4b_res = s[88]
    m4b_irs = s[89]
    m4b_al_ir = s[90]
    m4b_fl_ir = s[91]
    m4b_sy_ir = s[92]
    m4b_ok = s[93]
    sh_fr = s[94]
    sh_vm = s[95]
    sh_lm = s[96]
    sh_ir = s[97]
    sh_ok = s[98]
    lim_ok = s[99]
    sx_vm = s[100]
    sx_lm = s[101]
    sx_l64 = s[102]
    sx_l32 = s[103]
    sx_l8 = s[104]
    sx_s64 = s[105]
    sx_s32 = s[106]
    sx_s8 = s[107]
    sx_rbp = s[108]
    sx_r13 = s[109]
    sx_rsp = s[110]
    sx_r12 = s[111]
    sx_d16 = s[112]
    sx_sd16 = s[113]
    sx_ok = s[114]
    r3_nogc_ok = s[115]
    r3_src = s[116]
    r3_pr = s[117]
    r3_mod = s[118]
    r3_fn_map = s[119]
    r3_res = s[120]
    r3_irs = s[121]
    r3_clz_ir = s[122]
    r3_sel_ir = s[123]
    r3_load_ir = s[124]
    r3_bsw_ir = s[125]
    r3_mem_ir = s[126]
    sel_vm = s[127]
    sel_lm_c = s[128]
    sel_c_alias = s[129]
    sel_t_alias = s[130]
    sel_f_alias = s[131]
    sel_str_c = s[132]
    clz_alias = s[133]
    r3_ok = s[134]
    r4e_src = s[135]
    r4e_pr = s[136]
    r4e_mod = s[137]
    r4e_res = s[138]
    r4e_irs = s[139]
    r4e_mcp_ir = s[140]
    r4e_clo_ir = s[141]
    r4e_ok = s[142]
    abi_f64str = s[143]
    r5_src = s[144]
    r5_pr = s[145]
    r5_mod = s[146]
    r5_res = s[147]
    r5_irs = s[148]
    r5_ops_ir = s[149]
    r5_f64_ir = s[150]
    r5_cr_ir = s[151]
    tc_auw_idx = s[152]
    tc_mvc_idx = s[153]
    tc_mvm_idx = s[154]
    wb_only_pr = s[155]
    wb_only_refs = s[156]
    r5_cmp0 = s[157]
    r5_ok = s[158]
    bj_pr = s[159]
    bj_mod = s[160]
    bj_fmap = s[161]
    bj_res = s[162]
    bj_ir = s[163]
    bi_and_ok = s[164]
    bi_bj_ok = al_bool((xa_be_x64_bool_join_info(
        [
            sym("air-blk"),
            1,
            "j",
            [["p", "i64", None]],
            xa_air_list_to_vec(
                [
                    xa_air_mk_inst(
                        [["q", "b1"]],
                        "l.eq",
                        [[sym("var"), "p"], [sym("imm-i"), -9223372036854775808]],
                        None,
                        None,
                        None
                    )
                ]
            ),
            xa_air_mk_term(
                sym("br"),
                [[sym("var"), "q"], [sym("blk-ref"), "t", None], [sym("blk-ref"), "f", None]],
                None,
                None
            ),
            None
        ],
        1,
        map_put(map_put({}, "q", 1), "p", 1)
    ) is None))
    fl_peep = xa_be_x64_peep_run(
        [[23, 0, 1], [28, 0, 0], [5, "e", 10], [10, 3, 0], [0, 10], [76, "o", 2, 1]],
        cons(map_put({}, 10, True), {}),
        -1000000000,
        True,
        None,
        None,
        None,
        None,
        None
    )
    live_flags = [[22, 2, 3], [4, 8, 0], [7, 10], [0, 9], [21], [0, 10], [76, "b", 8, 9]]
    zero_live = xa_be_x64_peep_run(
        live_flags,
        xa_be_x64_peep_label_info(live_flags, {}, {}),
        -1000000000,
        None,
        None,
        None,
        None,
        None,
        None
    )
    jump_dead = [[4, 8, 0], [7, 10], [0, 9], [21], [0, 10], [22, 2, 3], [21]]
    zero_jump = xa_be_x64_peep_run(
        jump_dead,
        xa_be_x64_peep_label_info(jump_dead, {}, {}),
        -1000000000,
        None,
        None,
        None,
        None,
        None,
        None
    )
    zero_dead = xa_be_x64_peep_run(
        [[4, 8, 0], [1, 3, 2], [28, 8, 8], [21]],
        cons({}, {}),
        -1000000000,
        None,
        None,
        None,
        None,
        None,
        None
    )
    removed_sink = [[10, 7, 0], [4, 11, 0], [1, 8, 9], [1, 10, 12], [32, 6, 0], [5, "e", 9], [4, 0, 7], [0, 9], [21]]
    zero_through_o2 = xa_peephole_o2(
        xa_be_x64_peep_run(
            removed_sink,
            xa_be_x64_peep_label_info(removed_sink, {}, {}),
            -1000000000,
            None,
            None,
            None,
            None,
            None,
            None
        )
    )
    test_after_nop = [[32, 6, 0], [28, 6, 6], [5, "e", 9], [4, 0, 1], [0, 9], [21]]
    test_through_o2 = xa_peephole_o2(xa_be_x64_peep_run(test_after_nop, cons({}, {}), -1000000000, None, None, None, None, None, None))
    test_o2_tail = [[5, "e", 9], [4, 0, 1], [0, 9], [21]]
    lea_copy = xa_be_x64_peep_run(
        [[14, 11, 2, 8], [1, 2, 11], [14, 11, 2, 8], [21]],
        cons({}, {}),
        -1000000000,
        None,
        None,
        None,
        None,
        None,
        None
    )
    lea_live = [[14, 11, 2, 8], [1, 2, 11], [14, 11, 11, 8], [21]]
    p_inv = xa_be_x64_peep_run(
        [[5, "e", 10], [7, 20], [51], [0, 9], [0, 10], [7, 11], [0, 11], [0, 20]],
        cons(map_put(map_put(map_put({}, 20, True), 11, True), 10, True), {}),
        -1000000000,
        True,
        None,
        None,
        None,
        None,
        None
    )
    p_dmv = xa_be_x64_peep_run(
        [[1, 3, 11], [1, 3, 10], [4, 1, 0], [51], [0, 10], [14, 2, 3, 8], [22, 2, 1]],
        cons(map_put({}, 10, True), {}),
        -1000000000,
        True,
        None,
        None,
        None,
        None,
        None
    )
    p_add = xa_be_x64_peep_run(
        [[11, 0, 16], [11, 0, 7], [1, 1, 3], [12, 1, 5], [2, 1, 1, 16], [21]],
        cons({}, {}),
        -1000000000,
        True,
        None,
        None,
        None,
        None,
        None
    )
    sx_sp_vm = map_put(map_put(map_put({}, "v", 2), "i", 1), "b", 0)
    sx_sp_lm = map_put(map_put(map_put({}, 2, "rdx"), 1, [sym("raw-slot"), 0]), 0, "rax")
    sx_sp_fr = [
        sym("x64-frame"),
        None,
        None,
        0,
        0,
        0,
        0,
        None,
        None,
        map_put({}, 0, -16),
        -32,
        -48,
        -64,
        -80,
        96,
        96,
        {},
        None,
        {},
        None,
        0,
        0,
        {},
        0,
        0,
        {}
    ]
    sx_sp_st = reverse(
        nth(
            0,
            xa_be_x64_emit_storex(
                [
                    [sym("imm-type"), "i32"],
                    [sym("var"), "b"],
                    [sym("var"), "i"],
                    [sym("imm-i"), 4],
                    [sym("imm-i"), 16],
                    [sym("var"), "v"]
                ],
                {},
                sx_sp_lm,
                sx_sp_vm,
                sx_sp_fr,
                {},
                [None, None, cmod0]
            )
        )
    )
    sx_sp_ld = reverse(
        nth(
            0,
            xa_be_x64_emit_loadx(
                cons(sym("gpr"), 2),
                [
                    [sym("imm-type"), "i64"],
                    [sym("var"), "b"],
                    [sym("var"), "i"],
                    [sym("imm-i"), 8],
                    [sym("imm-i"), 16]
                ],
                "i64",
                sx_sp_lm,
                sx_sp_vm,
                sx_sp_fr,
                {},
                [None, None, cmod0]
            )
        )
    )
    return xa_be_x64_selftest_c12([
        _jtbl_mask_check,
        abi_vec,
        abi_cons,
        abi_fxadd,
        abi_vsum,
        abi_auw,
        abi_self,
        abi_unk,
        abi_schk,
        abi_srstr,
        abi_srsym,
        abi_mgsr,
        abi_sreq,
        abi_nump,
        abi_v2i,
        abi_i2v,
        abi_fbox,
        abi_rst,
        abi_rsp,
        abi_rdl,
        abi_rmb,
        abi_par,
        abi_fut,
        abi_frc,
        abi_spw,
        abi_snd,
        abi_rcv,
        abi_rtm,
        abi_mon,
        abi_pmp,
        abi_pmv,
        abi_pfd,
        abi_hmc,
        hijack_fm,
        abi_ok,
        air_src,
        pr,
        parsed_ok,
        mod_ir,
        fn_lbl_map,
        cmod0,
        res_full,
        res_fast,
        full_ok,
        fast_ok,
        m3_ir,
        arith_ir,
        simd_ir,
        leaf_ir,
        self_gc_ir,
        m3_checks,
        peep_ok,
        vb_src,
        vb_pr,
        vb_res,
        vb_ok,
        cs_src,
        cs_pr,
        cs_fn0,
        cs_blk0,
        cs_insts,
        cs_fn1,
        cs_res_full,
        cs_res_fast,
        cs_ok,
        par_cmod,
        par_lbl_ok,
        neg_chk,
        neg_ok,
        h2_src,
        h2_pr,
        h2_opt,
        h2_res,
        h2_ok,
        self_counted_ok,
        priv_src,
        priv_pr,
        priv_mod,
        priv_nopriv_err,
        priv_res_full,
        priv_res_fast,
        priv_ir_full,
        priv_ir_fast,
        priv_ok,
        m4b_sys_ok,
        m4b_src,
        m4b_pr,
        m4b_mod,
        m4b_res,
        m4b_irs,
        m4b_al_ir,
        m4b_fl_ir,
        m4b_sy_ir,
        m4b_ok,
        sh_fr,
        sh_vm,
        sh_lm,
        sh_ir,
        sh_ok,
        lim_ok,
        sx_vm,
        sx_lm,
        sx_l64,
        sx_l32,
        sx_l8,
        sx_s64,
        sx_s32,
        sx_s8,
        sx_rbp,
        sx_r13,
        sx_rsp,
        sx_r12,
        sx_d16,
        sx_sd16,
        sx_ok,
        r3_nogc_ok,
        r3_src,
        r3_pr,
        r3_mod,
        r3_fn_map,
        r3_res,
        r3_irs,
        r3_clz_ir,
        r3_sel_ir,
        r3_load_ir,
        r3_bsw_ir,
        r3_mem_ir,
        sel_vm,
        sel_lm_c,
        sel_c_alias,
        sel_t_alias,
        sel_f_alias,
        sel_str_c,
        clz_alias,
        r3_ok,
        r4e_src,
        r4e_pr,
        r4e_mod,
        r4e_res,
        r4e_irs,
        r4e_mcp_ir,
        r4e_clo_ir,
        r4e_ok,
        abi_f64str,
        r5_src,
        r5_pr,
        r5_mod,
        r5_res,
        r5_irs,
        r5_ops_ir,
        r5_f64_ir,
        r5_cr_ir,
        tc_auw_idx,
        tc_mvc_idx,
        tc_mvm_idx,
        wb_only_pr,
        wb_only_refs,
        r5_cmp0,
        r5_ok,
        bj_pr,
        bj_mod,
        bj_fmap,
        bj_res,
        bj_ir,
        bi_and_ok,
        bi_bj_ok,
        fl_peep,
        live_flags,
        zero_live,
        jump_dead,
        zero_jump,
        zero_dead,
        removed_sink,
        zero_through_o2,
        test_after_nop,
        test_through_o2,
        test_o2_tail,
        lea_copy,
        lea_live,
        p_inv,
        p_dmv,
        p_add,
        sx_sp_vm,
        sx_sp_lm,
        sx_sp_fr,
        sx_sp_st,
        sx_sp_ld
    ])

# Continuation #11 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks.
def xa_be_x64_selftest_c12(s):
    _jtbl_mask_check = s[0]
    abi_vec = s[1]
    abi_cons = s[2]
    abi_fxadd = s[3]
    abi_vsum = s[4]
    abi_auw = s[5]
    abi_self = s[6]
    abi_unk = s[7]
    abi_schk = s[8]
    abi_srstr = s[9]
    abi_srsym = s[10]
    abi_mgsr = s[11]
    abi_sreq = s[12]
    abi_nump = s[13]
    abi_v2i = s[14]
    abi_i2v = s[15]
    abi_fbox = s[16]
    abi_rst = s[17]
    abi_rsp = s[18]
    abi_rdl = s[19]
    abi_rmb = s[20]
    abi_par = s[21]
    abi_fut = s[22]
    abi_frc = s[23]
    abi_spw = s[24]
    abi_snd = s[25]
    abi_rcv = s[26]
    abi_rtm = s[27]
    abi_mon = s[28]
    abi_pmp = s[29]
    abi_pmv = s[30]
    abi_pfd = s[31]
    abi_hmc = s[32]
    hijack_fm = s[33]
    abi_ok = s[34]
    air_src = s[35]
    pr = s[36]
    parsed_ok = s[37]
    mod_ir = s[38]
    fn_lbl_map = s[39]
    cmod0 = s[40]
    res_full = s[41]
    res_fast = s[42]
    full_ok = s[43]
    fast_ok = s[44]
    m3_ir = s[45]
    arith_ir = s[46]
    simd_ir = s[47]
    leaf_ir = s[48]
    self_gc_ir = s[49]
    m3_checks = s[50]
    peep_ok = s[51]
    vb_src = s[52]
    vb_pr = s[53]
    vb_res = s[54]
    vb_ok = s[55]
    cs_src = s[56]
    cs_pr = s[57]
    cs_fn0 = s[58]
    cs_blk0 = s[59]
    cs_insts = s[60]
    cs_fn1 = s[61]
    cs_res_full = s[62]
    cs_res_fast = s[63]
    cs_ok = s[64]
    par_cmod = s[65]
    par_lbl_ok = s[66]
    neg_chk = s[67]
    neg_ok = s[68]
    h2_src = s[69]
    h2_pr = s[70]
    h2_opt = s[71]
    h2_res = s[72]
    h2_ok = s[73]
    self_counted_ok = s[74]
    priv_src = s[75]
    priv_pr = s[76]
    priv_mod = s[77]
    priv_nopriv_err = s[78]
    priv_res_full = s[79]
    priv_res_fast = s[80]
    priv_ir_full = s[81]
    priv_ir_fast = s[82]
    priv_ok = s[83]
    m4b_sys_ok = s[84]
    m4b_src = s[85]
    m4b_pr = s[86]
    m4b_mod = s[87]
    m4b_res = s[88]
    m4b_irs = s[89]
    m4b_al_ir = s[90]
    m4b_fl_ir = s[91]
    m4b_sy_ir = s[92]
    m4b_ok = s[93]
    sh_fr = s[94]
    sh_vm = s[95]
    sh_lm = s[96]
    sh_ir = s[97]
    sh_ok = s[98]
    lim_ok = s[99]
    sx_vm = s[100]
    sx_lm = s[101]
    sx_l64 = s[102]
    sx_l32 = s[103]
    sx_l8 = s[104]
    sx_s64 = s[105]
    sx_s32 = s[106]
    sx_s8 = s[107]
    sx_rbp = s[108]
    sx_r13 = s[109]
    sx_rsp = s[110]
    sx_r12 = s[111]
    sx_d16 = s[112]
    sx_sd16 = s[113]
    sx_ok = s[114]
    r3_nogc_ok = s[115]
    r3_src = s[116]
    r3_pr = s[117]
    r3_mod = s[118]
    r3_fn_map = s[119]
    r3_res = s[120]
    r3_irs = s[121]
    r3_clz_ir = s[122]
    r3_sel_ir = s[123]
    r3_load_ir = s[124]
    r3_bsw_ir = s[125]
    r3_mem_ir = s[126]
    sel_vm = s[127]
    sel_lm_c = s[128]
    sel_c_alias = s[129]
    sel_t_alias = s[130]
    sel_f_alias = s[131]
    sel_str_c = s[132]
    clz_alias = s[133]
    r3_ok = s[134]
    r4e_src = s[135]
    r4e_pr = s[136]
    r4e_mod = s[137]
    r4e_res = s[138]
    r4e_irs = s[139]
    r4e_mcp_ir = s[140]
    r4e_clo_ir = s[141]
    r4e_ok = s[142]
    abi_f64str = s[143]
    r5_src = s[144]
    r5_pr = s[145]
    r5_mod = s[146]
    r5_res = s[147]
    r5_irs = s[148]
    r5_ops_ir = s[149]
    r5_f64_ir = s[150]
    r5_cr_ir = s[151]
    tc_auw_idx = s[152]
    tc_mvc_idx = s[153]
    tc_mvm_idx = s[154]
    wb_only_pr = s[155]
    wb_only_refs = s[156]
    r5_cmp0 = s[157]
    r5_ok = s[158]
    bj_pr = s[159]
    bj_mod = s[160]
    bj_fmap = s[161]
    bj_res = s[162]
    bj_ir = s[163]
    bi_and_ok = s[164]
    bi_bj_ok = s[165]
    fl_peep = s[166]
    live_flags = s[167]
    zero_live = s[168]
    jump_dead = s[169]
    zero_jump = s[170]
    zero_dead = s[171]
    removed_sink = s[172]
    zero_through_o2 = s[173]
    test_after_nop = s[174]
    test_through_o2 = s[175]
    test_o2_tail = s[176]
    lea_copy = s[177]
    lea_live = s[178]
    p_inv = s[179]
    p_dmv = s[180]
    p_add = s[181]
    sx_sp_vm = s[182]
    sx_sp_lm = s[183]
    sx_sp_fr = s[184]
    sx_sp_st = s[185]
    sx_sp_ld = s[186]
    adv_ok = (
        (
            (
                (
                    (
                        (
                            (
                                (
                                    (
                                        (
                                            (
                                                (
                                                    (
                                                        (
                                                            (
                                                                (
                                                                    (
                                                                        (
                                                                            (
                                                                                (
                                                                                    (
                                                                                        (
                                                                                            (
                                                                                                (
                                                                                                    al_bool(al_num_eq(xa_list_len(sx_sp_ld), 2))
                                                                                                    if al_truthy(xa_be_x64_ir_has_exact_op_p(sx_sp_ld, [44, 2, 0, 11, 16]))
                                                                                                    else None
                                                                                                )
                                                                                                if al_truthy(xa_be_x64_ir_has_exact_op_p(sx_sp_ld, [2, 11, 5, -16]))
                                                                                                else None
                                                                                            )
                                                                                            if al_num_eq(xa_list_len(sx_sp_st), 2)
                                                                                            else None
                                                                                        )
                                                                                        if al_truthy(xa_be_x64_ir_has_exact_op_p(sx_sp_st, [43, 0, 11, 2, 16]))
                                                                                        else None
                                                                                    )
                                                                                    if al_truthy(xa_be_x64_ir_has_exact_op_p(sx_sp_st, [2, 11, 5, -16]))
                                                                                    else None
                                                                                )
                                                                                if al_truthy(xa_be_x64_ir_has_exact_op_p(p_add, [2, 1, 3, 11]))
                                                                                else None
                                                                            )
                                                                            if al_truthy(xa_be_x64_ir_has_exact_op_p(p_add, [11, 0, 23]))
                                                                            else None
                                                                        )
                                                                        if al_truthy(xa_be_x64_ir_has_exact_op_p(p_dmv, [163, 1, 1]))
                                                                        else None
                                                                    )
                                                                    if (not al_truthy(xa_be_x64_ir_has_exact_op_p(p_dmv, [1, 3, 11])))
                                                                    else None
                                                                )
                                                                if (not al_truthy(xa_be_x64_ir_has_op_p(p_inv, 7)))
                                                                else None
                                                            )
                                                            if al_truthy(xa_be_x64_ir_has_exact_op_p(p_inv, [5, "ne", 20]))
                                                            else None
                                                        )
                                                        if al_truthy(xa_be_x64_ir_has_exact_op_p(fl_peep, [28, 0, 0]))
                                                        else None
                                                    )
                                                    if al_equal(lea_live, xa_be_x64_peep_run(lea_live, cons({}, {}), -1000000000, None, None, None, None, None, None))
                                                    else None
                                                )
                                                if al_equal(lea_copy, [[14, 2, 2, 8], [14, 11, 2, 8], [21]])
                                                else None
                                            )
                                            if (al_equal(test_through_o2, cons([32, 6, 0], test_o2_tail)) or
                                                al_equal(test_through_o2, cons([28, 6, 6], test_o2_tail)) or
                                                al_equal(test_through_o2, cons([32, 6, 0], cons([28, 6, 6], test_o2_tail))))
                                            else None
                                        )
                                        if al_truthy(al_or(
                                            xa_be_x64_ir_has_exact_op_p(zero_through_o2, [4, 11, 0]),
                                            lambda: xa_be_x64_ir_has_exact_op_p(zero_through_o2, [163, 11, 11])
                                        ))
                                        else None
                                    )
                                    if al_truthy(xa_be_x64_ir_has_exact_op_p(zero_through_o2, [32, 6, 0]))
                                    else None
                                )
                                if al_equal(zero_dead, [[163, 8, 8], [1, 3, 2], [28, 8, 8], [21]])
                                else None
                            )
                            if al_equal(zero_jump, cons([163, 8, 8], tail(jump_dead)))
                            else None
                        )
                        if al_equal(zero_live, live_flags)
                        else None
                    )
                    if al_truthy(bi_bj_ok)
                    else None
                )
                if al_truthy(bi_and_ok)
                else None
            )
            if al_truthy(xa_be_x64_ir_has_op_p(bj_ir, 140))
            else None
        )
        if (not al_truthy(xa_air_err_p(bj_res)))
        else None
    )
    p2_src = "(air-module p2_opt_mod (attrs privileged)\n              (func p2_cmp_sel ((x i64)) -> (i64)\n                (attrs (effects) (caps))\n                (block entry ((x i64))\n                  (= (c b1) (l.ult x (i 4)))\n                  (= (r i64) (l.select c x (i 4)))\n                  (ret r)))\n              (func p2_sib_ld ((b ptr) (i i64)) -> (i64)\n                (attrs (effects read) (caps))\n                (block entry ((b ptr) (i i64))\n                  (= (s i64) (l.shl i (i 3)))\n                  (= (p ptr) (l.ptr.add b s))\n                  (= (v i64) (l.load (type i64) p (i 0)))\n                  (ret v)))\n              (func p2_neg ((x i64)) -> (i64)\n                (attrs (effects) (caps))\n                (block entry ((x i64))\n                  (= (r i64) (l.sub (i 0) x))\n                  (ret r))))"
    p2_pr = xa_air_parse_str(p2_src)
    p2_mod = (tail(p2_pr) if al_truthy(head(p2_pr)) else None)
    p2_res = (
        xa_air_err("p2 parse")
        if (p2_mod is None)
        else xa_be_x64_compile_mod_opts(p2_mod, {}, cmod0, None, True)
    )
    p2_irs = (None if al_truthy(xa_air_err_p(p2_res)) else nth(0, tail(p2_res)))
    p2_cs = (None if (p2_irs is None) else nth(0, p2_irs))
    p2_sl = (None if (p2_irs is None) else nth(1, p2_irs))
    p2_ng = (None if (p2_irs is None) else nth(2, p2_irs))
    p2_dup_cmp = xa_be_x64_peep_run(
        [[10, 0, 10], [5, "g", 1], [10, 0, 10], [5, "e", 2], [21], [0, 1], [21], [0, 2], [21]],
        cons(map_put(map_put({}, 1, True), 2, True), {}),
        -1000000000,
        None,
        None,
        None,
        None,
        None,
        None
    )
    p2_lr = xa_be_x64_peep_run(
        [[15, 0, "g_sym"], [2, 0, 0, 0], [148, 1, 2, 3, 3, 0], [2, 1, 1, 8], [21]],
        cons({}, {}),
        -1000000000,
        None,
        None,
        None,
        None,
        None,
        None
    )
    return xa_be_x64_selftest_c13([
        _jtbl_mask_check,
        abi_vec,
        abi_cons,
        abi_fxadd,
        abi_vsum,
        abi_auw,
        abi_self,
        abi_unk,
        abi_schk,
        abi_srstr,
        abi_srsym,
        abi_mgsr,
        abi_sreq,
        abi_nump,
        abi_v2i,
        abi_i2v,
        abi_fbox,
        abi_rst,
        abi_rsp,
        abi_rdl,
        abi_rmb,
        abi_par,
        abi_fut,
        abi_frc,
        abi_spw,
        abi_snd,
        abi_rcv,
        abi_rtm,
        abi_mon,
        abi_pmp,
        abi_pmv,
        abi_pfd,
        abi_hmc,
        hijack_fm,
        abi_ok,
        air_src,
        pr,
        parsed_ok,
        mod_ir,
        fn_lbl_map,
        cmod0,
        res_full,
        res_fast,
        full_ok,
        fast_ok,
        m3_ir,
        arith_ir,
        simd_ir,
        leaf_ir,
        self_gc_ir,
        m3_checks,
        peep_ok,
        vb_src,
        vb_pr,
        vb_res,
        vb_ok,
        cs_src,
        cs_pr,
        cs_fn0,
        cs_blk0,
        cs_insts,
        cs_fn1,
        cs_res_full,
        cs_res_fast,
        cs_ok,
        par_cmod,
        par_lbl_ok,
        neg_chk,
        neg_ok,
        h2_src,
        h2_pr,
        h2_opt,
        h2_res,
        h2_ok,
        self_counted_ok,
        priv_src,
        priv_pr,
        priv_mod,
        priv_nopriv_err,
        priv_res_full,
        priv_res_fast,
        priv_ir_full,
        priv_ir_fast,
        priv_ok,
        m4b_sys_ok,
        m4b_src,
        m4b_pr,
        m4b_mod,
        m4b_res,
        m4b_irs,
        m4b_al_ir,
        m4b_fl_ir,
        m4b_sy_ir,
        m4b_ok,
        sh_fr,
        sh_vm,
        sh_lm,
        sh_ir,
        sh_ok,
        lim_ok,
        sx_vm,
        sx_lm,
        sx_l64,
        sx_l32,
        sx_l8,
        sx_s64,
        sx_s32,
        sx_s8,
        sx_rbp,
        sx_r13,
        sx_rsp,
        sx_r12,
        sx_d16,
        sx_sd16,
        sx_ok,
        r3_nogc_ok,
        r3_src,
        r3_pr,
        r3_mod,
        r3_fn_map,
        r3_res,
        r3_irs,
        r3_clz_ir,
        r3_sel_ir,
        r3_load_ir,
        r3_bsw_ir,
        r3_mem_ir,
        sel_vm,
        sel_lm_c,
        sel_c_alias,
        sel_t_alias,
        sel_f_alias,
        sel_str_c,
        clz_alias,
        r3_ok,
        r4e_src,
        r4e_pr,
        r4e_mod,
        r4e_res,
        r4e_irs,
        r4e_mcp_ir,
        r4e_clo_ir,
        r4e_ok,
        abi_f64str,
        r5_src,
        r5_pr,
        r5_mod,
        r5_res,
        r5_irs,
        r5_ops_ir,
        r5_f64_ir,
        r5_cr_ir,
        tc_auw_idx,
        tc_mvc_idx,
        tc_mvm_idx,
        wb_only_pr,
        wb_only_refs,
        r5_cmp0,
        r5_ok,
        bj_pr,
        bj_mod,
        bj_fmap,
        bj_res,
        bj_ir,
        bi_and_ok,
        bi_bj_ok,
        fl_peep,
        live_flags,
        zero_live,
        jump_dead,
        zero_jump,
        zero_dead,
        removed_sink,
        zero_through_o2,
        test_after_nop,
        test_through_o2,
        test_o2_tail,
        lea_copy,
        lea_live,
        p_inv,
        p_dmv,
        p_add,
        sx_sp_vm,
        sx_sp_lm,
        sx_sp_fr,
        sx_sp_st,
        sx_sp_ld,
        adv_ok,
        p2_src,
        p2_pr,
        p2_mod,
        p2_res,
        p2_irs,
        p2_cs,
        p2_sl,
        p2_ng,
        p2_dup_cmp,
        p2_lr
    ])

# Continuation #12 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks.
def xa_be_x64_selftest_c13(s):
    _jtbl_mask_check = s[0]
    abi_vec = s[1]
    abi_cons = s[2]
    abi_fxadd = s[3]
    abi_vsum = s[4]
    abi_auw = s[5]
    abi_self = s[6]
    abi_unk = s[7]
    abi_schk = s[8]
    abi_srstr = s[9]
    abi_srsym = s[10]
    abi_mgsr = s[11]
    abi_sreq = s[12]
    abi_nump = s[13]
    abi_v2i = s[14]
    abi_i2v = s[15]
    abi_fbox = s[16]
    abi_rst = s[17]
    abi_rsp = s[18]
    abi_rdl = s[19]
    abi_rmb = s[20]
    abi_par = s[21]
    abi_fut = s[22]
    abi_frc = s[23]
    abi_spw = s[24]
    abi_snd = s[25]
    abi_rcv = s[26]
    abi_rtm = s[27]
    abi_mon = s[28]
    abi_pmp = s[29]
    abi_pmv = s[30]
    abi_pfd = s[31]
    abi_hmc = s[32]
    hijack_fm = s[33]
    abi_ok = s[34]
    air_src = s[35]
    pr = s[36]
    parsed_ok = s[37]
    mod_ir = s[38]
    fn_lbl_map = s[39]
    cmod0 = s[40]
    res_full = s[41]
    res_fast = s[42]
    full_ok = s[43]
    fast_ok = s[44]
    m3_ir = s[45]
    arith_ir = s[46]
    simd_ir = s[47]
    leaf_ir = s[48]
    self_gc_ir = s[49]
    m3_checks = s[50]
    peep_ok = s[51]
    vb_src = s[52]
    vb_pr = s[53]
    vb_res = s[54]
    vb_ok = s[55]
    cs_src = s[56]
    cs_pr = s[57]
    cs_fn0 = s[58]
    cs_blk0 = s[59]
    cs_insts = s[60]
    cs_fn1 = s[61]
    cs_res_full = s[62]
    cs_res_fast = s[63]
    cs_ok = s[64]
    par_cmod = s[65]
    par_lbl_ok = s[66]
    neg_chk = s[67]
    neg_ok = s[68]
    h2_src = s[69]
    h2_pr = s[70]
    h2_opt = s[71]
    h2_res = s[72]
    h2_ok = s[73]
    self_counted_ok = s[74]
    priv_src = s[75]
    priv_pr = s[76]
    priv_mod = s[77]
    priv_nopriv_err = s[78]
    priv_res_full = s[79]
    priv_res_fast = s[80]
    priv_ir_full = s[81]
    priv_ir_fast = s[82]
    priv_ok = s[83]
    m4b_sys_ok = s[84]
    m4b_src = s[85]
    m4b_pr = s[86]
    m4b_mod = s[87]
    m4b_res = s[88]
    m4b_irs = s[89]
    m4b_al_ir = s[90]
    m4b_fl_ir = s[91]
    m4b_sy_ir = s[92]
    m4b_ok = s[93]
    sh_fr = s[94]
    sh_vm = s[95]
    sh_lm = s[96]
    sh_ir = s[97]
    sh_ok = s[98]
    lim_ok = s[99]
    sx_vm = s[100]
    sx_lm = s[101]
    sx_l64 = s[102]
    sx_l32 = s[103]
    sx_l8 = s[104]
    sx_s64 = s[105]
    sx_s32 = s[106]
    sx_s8 = s[107]
    sx_rbp = s[108]
    sx_r13 = s[109]
    sx_rsp = s[110]
    sx_r12 = s[111]
    sx_d16 = s[112]
    sx_sd16 = s[113]
    sx_ok = s[114]
    r3_nogc_ok = s[115]
    r3_src = s[116]
    r3_pr = s[117]
    r3_mod = s[118]
    r3_fn_map = s[119]
    r3_res = s[120]
    r3_irs = s[121]
    r3_clz_ir = s[122]
    r3_sel_ir = s[123]
    r3_load_ir = s[124]
    r3_bsw_ir = s[125]
    r3_mem_ir = s[126]
    sel_vm = s[127]
    sel_lm_c = s[128]
    sel_c_alias = s[129]
    sel_t_alias = s[130]
    sel_f_alias = s[131]
    sel_str_c = s[132]
    clz_alias = s[133]
    r3_ok = s[134]
    r4e_src = s[135]
    r4e_pr = s[136]
    r4e_mod = s[137]
    r4e_res = s[138]
    r4e_irs = s[139]
    r4e_mcp_ir = s[140]
    r4e_clo_ir = s[141]
    r4e_ok = s[142]
    abi_f64str = s[143]
    r5_src = s[144]
    r5_pr = s[145]
    r5_mod = s[146]
    r5_res = s[147]
    r5_irs = s[148]
    r5_ops_ir = s[149]
    r5_f64_ir = s[150]
    r5_cr_ir = s[151]
    tc_auw_idx = s[152]
    tc_mvc_idx = s[153]
    tc_mvm_idx = s[154]
    wb_only_pr = s[155]
    wb_only_refs = s[156]
    r5_cmp0 = s[157]
    r5_ok = s[158]
    bj_pr = s[159]
    bj_mod = s[160]
    bj_fmap = s[161]
    bj_res = s[162]
    bj_ir = s[163]
    bi_and_ok = s[164]
    bi_bj_ok = s[165]
    fl_peep = s[166]
    live_flags = s[167]
    zero_live = s[168]
    jump_dead = s[169]
    zero_jump = s[170]
    zero_dead = s[171]
    removed_sink = s[172]
    zero_through_o2 = s[173]
    test_after_nop = s[174]
    test_through_o2 = s[175]
    test_o2_tail = s[176]
    lea_copy = s[177]
    lea_live = s[178]
    p_inv = s[179]
    p_dmv = s[180]
    p_add = s[181]
    sx_sp_vm = s[182]
    sx_sp_lm = s[183]
    sx_sp_fr = s[184]
    sx_sp_st = s[185]
    sx_sp_ld = s[186]
    adv_ok = s[187]
    p2_src = s[188]
    p2_pr = s[189]
    p2_mod = s[190]
    p2_res = s[191]
    p2_irs = s[192]
    p2_cs = s[193]
    p2_sl = s[194]
    p2_ng = s[195]
    p2_dup_cmp = s[196]
    p2_lr = s[197]
    p2_lv = xa_be_x64_liveness_opt(
        [
            [0, "xfn_lv"],
            [1, 8, 7],
            [10, 7, 4],
            [140, "b", 9],
            [141, 9],
            [28, 9, 9],
            [5, "ne", 1],
            [14, 10, 7, 8],
            [1, 0, 10],
            [21],
            [0, 1],
            [4, 0, 0],
            [21]
        ]
    )
    p2_fwd_ir = xa_be_x64_peephole(
        [
            [0, "xfn_fwd"],
            [1, 1, 7],
            [10, 6, 0],
            [5, "e", 10],
            [10, 6, 1],
            [5, "e", 10],
            [4, 0, 1],
            [21],
            [0, 10],
            [10, 1, 7],
            [1, 0, 1],
            [21]
        ],
        sx_sp_fr,
        None,
        None
    )
    p2_loop_ir = xa_be_x64_peephole(
        [
            [0, "xfn_lp"],
            [1, 1, 7],
            [0, 20],
            [10, 1, 0],
            [5, "e", 21],
            [12, 1, 1],
            [7, 20],
            [0, 21],
            [1, 0, 1],
            [21]
        ],
        sx_sp_fr,
        None,
        None
    )
    p2_dbl_mov = xa_be_x64_peephole(
        [[0, "xfn_dm"], [1, 8, 9], [3, 6, 0, 8], [1, 8, 7], [23, 8, 8], [1, 0, 8], [21]],
        sx_sp_fr,
        None,
        None
    )
    p2_dbl_lea = xa_be_x64_peephole(
        [[0, "xfn_dl"], [1, 8, 9], [3, 6, 0, 8], [14, 8, 7, 5], [23, 8, 8], [1, 0, 8], [21]],
        sx_sp_fr,
        None,
        None
    )
    p2_boom5 = xa_be_x64_peephole(
        [[0, "xfn_b5"], [1, 8, 7], [3, 6, 0, 8], [11, 8, 5], [23, 8, 8], [1, 0, 8], [21]],
        sx_sp_fr,
        None,
        None
    )
    p2_jmps = xa_be_x64_peephole(
        [[0, "xfn_js"], [1, 1, 7], [10, 6, 0], [5, "e", 30], [1, 1, 2], [8, 30], [0, 30], [1, 0, 1], [21]],
        sx_sp_fr,
        None,
        None
    )
    return xa_be_x64_selftest_c14([
        _jtbl_mask_check,
        abi_vec,
        abi_cons,
        abi_fxadd,
        abi_vsum,
        abi_auw,
        abi_self,
        abi_unk,
        abi_schk,
        abi_srstr,
        abi_srsym,
        abi_mgsr,
        abi_sreq,
        abi_nump,
        abi_v2i,
        abi_i2v,
        abi_fbox,
        abi_rst,
        abi_rsp,
        abi_rdl,
        abi_rmb,
        abi_par,
        abi_fut,
        abi_frc,
        abi_spw,
        abi_snd,
        abi_rcv,
        abi_rtm,
        abi_mon,
        abi_pmp,
        abi_pmv,
        abi_pfd,
        abi_hmc,
        hijack_fm,
        abi_ok,
        air_src,
        pr,
        parsed_ok,
        mod_ir,
        fn_lbl_map,
        cmod0,
        res_full,
        res_fast,
        full_ok,
        fast_ok,
        m3_ir,
        arith_ir,
        simd_ir,
        leaf_ir,
        self_gc_ir,
        m3_checks,
        peep_ok,
        vb_src,
        vb_pr,
        vb_res,
        vb_ok,
        cs_src,
        cs_pr,
        cs_fn0,
        cs_blk0,
        cs_insts,
        cs_fn1,
        cs_res_full,
        cs_res_fast,
        cs_ok,
        par_cmod,
        par_lbl_ok,
        neg_chk,
        neg_ok,
        h2_src,
        h2_pr,
        h2_opt,
        h2_res,
        h2_ok,
        self_counted_ok,
        priv_src,
        priv_pr,
        priv_mod,
        priv_nopriv_err,
        priv_res_full,
        priv_res_fast,
        priv_ir_full,
        priv_ir_fast,
        priv_ok,
        m4b_sys_ok,
        m4b_src,
        m4b_pr,
        m4b_mod,
        m4b_res,
        m4b_irs,
        m4b_al_ir,
        m4b_fl_ir,
        m4b_sy_ir,
        m4b_ok,
        sh_fr,
        sh_vm,
        sh_lm,
        sh_ir,
        sh_ok,
        lim_ok,
        sx_vm,
        sx_lm,
        sx_l64,
        sx_l32,
        sx_l8,
        sx_s64,
        sx_s32,
        sx_s8,
        sx_rbp,
        sx_r13,
        sx_rsp,
        sx_r12,
        sx_d16,
        sx_sd16,
        sx_ok,
        r3_nogc_ok,
        r3_src,
        r3_pr,
        r3_mod,
        r3_fn_map,
        r3_res,
        r3_irs,
        r3_clz_ir,
        r3_sel_ir,
        r3_load_ir,
        r3_bsw_ir,
        r3_mem_ir,
        sel_vm,
        sel_lm_c,
        sel_c_alias,
        sel_t_alias,
        sel_f_alias,
        sel_str_c,
        clz_alias,
        r3_ok,
        r4e_src,
        r4e_pr,
        r4e_mod,
        r4e_res,
        r4e_irs,
        r4e_mcp_ir,
        r4e_clo_ir,
        r4e_ok,
        abi_f64str,
        r5_src,
        r5_pr,
        r5_mod,
        r5_res,
        r5_irs,
        r5_ops_ir,
        r5_f64_ir,
        r5_cr_ir,
        tc_auw_idx,
        tc_mvc_idx,
        tc_mvm_idx,
        wb_only_pr,
        wb_only_refs,
        r5_cmp0,
        r5_ok,
        bj_pr,
        bj_mod,
        bj_fmap,
        bj_res,
        bj_ir,
        bi_and_ok,
        bi_bj_ok,
        fl_peep,
        live_flags,
        zero_live,
        jump_dead,
        zero_jump,
        zero_dead,
        removed_sink,
        zero_through_o2,
        test_after_nop,
        test_through_o2,
        test_o2_tail,
        lea_copy,
        lea_live,
        p_inv,
        p_dmv,
        p_add,
        sx_sp_vm,
        sx_sp_lm,
        sx_sp_fr,
        sx_sp_st,
        sx_sp_ld,
        adv_ok,
        p2_src,
        p2_pr,
        p2_mod,
        p2_res,
        p2_irs,
        p2_cs,
        p2_sl,
        p2_ng,
        p2_dup_cmp,
        p2_lr,
        p2_lv,
        p2_fwd_ir,
        p2_loop_ir,
        p2_dbl_mov,
        p2_dbl_lea,
        p2_boom5,
        p2_jmps
    ])

# Continuation #13 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks.
def xa_be_x64_selftest_c14(s):
    _jtbl_mask_check = s[0]
    abi_vec = s[1]
    abi_cons = s[2]
    abi_fxadd = s[3]
    abi_vsum = s[4]
    abi_auw = s[5]
    abi_self = s[6]
    abi_unk = s[7]
    abi_schk = s[8]
    abi_srstr = s[9]
    abi_srsym = s[10]
    abi_mgsr = s[11]
    abi_sreq = s[12]
    abi_nump = s[13]
    abi_v2i = s[14]
    abi_i2v = s[15]
    abi_fbox = s[16]
    abi_rst = s[17]
    abi_rsp = s[18]
    abi_rdl = s[19]
    abi_rmb = s[20]
    abi_par = s[21]
    abi_fut = s[22]
    abi_frc = s[23]
    abi_spw = s[24]
    abi_snd = s[25]
    abi_rcv = s[26]
    abi_rtm = s[27]
    abi_mon = s[28]
    abi_pmp = s[29]
    abi_pmv = s[30]
    abi_pfd = s[31]
    abi_hmc = s[32]
    hijack_fm = s[33]
    abi_ok = s[34]
    air_src = s[35]
    pr = s[36]
    parsed_ok = s[37]
    mod_ir = s[38]
    fn_lbl_map = s[39]
    cmod0 = s[40]
    res_full = s[41]
    res_fast = s[42]
    full_ok = s[43]
    fast_ok = s[44]
    m3_ir = s[45]
    arith_ir = s[46]
    simd_ir = s[47]
    leaf_ir = s[48]
    self_gc_ir = s[49]
    m3_checks = s[50]
    peep_ok = s[51]
    vb_src = s[52]
    vb_pr = s[53]
    vb_res = s[54]
    vb_ok = s[55]
    cs_src = s[56]
    cs_pr = s[57]
    cs_fn0 = s[58]
    cs_blk0 = s[59]
    cs_insts = s[60]
    cs_fn1 = s[61]
    cs_res_full = s[62]
    cs_res_fast = s[63]
    cs_ok = s[64]
    par_cmod = s[65]
    par_lbl_ok = s[66]
    neg_chk = s[67]
    neg_ok = s[68]
    h2_src = s[69]
    h2_pr = s[70]
    h2_opt = s[71]
    h2_res = s[72]
    h2_ok = s[73]
    self_counted_ok = s[74]
    priv_src = s[75]
    priv_pr = s[76]
    priv_mod = s[77]
    priv_nopriv_err = s[78]
    priv_res_full = s[79]
    priv_res_fast = s[80]
    priv_ir_full = s[81]
    priv_ir_fast = s[82]
    priv_ok = s[83]
    m4b_sys_ok = s[84]
    m4b_src = s[85]
    m4b_pr = s[86]
    m4b_mod = s[87]
    m4b_res = s[88]
    m4b_irs = s[89]
    m4b_al_ir = s[90]
    m4b_fl_ir = s[91]
    m4b_sy_ir = s[92]
    m4b_ok = s[93]
    sh_fr = s[94]
    sh_vm = s[95]
    sh_lm = s[96]
    sh_ir = s[97]
    sh_ok = s[98]
    lim_ok = s[99]
    sx_vm = s[100]
    sx_lm = s[101]
    sx_l64 = s[102]
    sx_l32 = s[103]
    sx_l8 = s[104]
    sx_s64 = s[105]
    sx_s32 = s[106]
    sx_s8 = s[107]
    sx_rbp = s[108]
    sx_r13 = s[109]
    sx_rsp = s[110]
    sx_r12 = s[111]
    sx_d16 = s[112]
    sx_sd16 = s[113]
    sx_ok = s[114]
    r3_nogc_ok = s[115]
    r3_src = s[116]
    r3_pr = s[117]
    r3_mod = s[118]
    r3_fn_map = s[119]
    r3_res = s[120]
    r3_irs = s[121]
    r3_clz_ir = s[122]
    r3_sel_ir = s[123]
    r3_load_ir = s[124]
    r3_bsw_ir = s[125]
    r3_mem_ir = s[126]
    sel_vm = s[127]
    sel_lm_c = s[128]
    sel_c_alias = s[129]
    sel_t_alias = s[130]
    sel_f_alias = s[131]
    sel_str_c = s[132]
    clz_alias = s[133]
    r3_ok = s[134]
    r4e_src = s[135]
    r4e_pr = s[136]
    r4e_mod = s[137]
    r4e_res = s[138]
    r4e_irs = s[139]
    r4e_mcp_ir = s[140]
    r4e_clo_ir = s[141]
    r4e_ok = s[142]
    abi_f64str = s[143]
    r5_src = s[144]
    r5_pr = s[145]
    r5_mod = s[146]
    r5_res = s[147]
    r5_irs = s[148]
    r5_ops_ir = s[149]
    r5_f64_ir = s[150]
    r5_cr_ir = s[151]
    tc_auw_idx = s[152]
    tc_mvc_idx = s[153]
    tc_mvm_idx = s[154]
    wb_only_pr = s[155]
    wb_only_refs = s[156]
    r5_cmp0 = s[157]
    r5_ok = s[158]
    bj_pr = s[159]
    bj_mod = s[160]
    bj_fmap = s[161]
    bj_res = s[162]
    bj_ir = s[163]
    bi_and_ok = s[164]
    bi_bj_ok = s[165]
    fl_peep = s[166]
    live_flags = s[167]
    zero_live = s[168]
    jump_dead = s[169]
    zero_jump = s[170]
    zero_dead = s[171]
    removed_sink = s[172]
    zero_through_o2 = s[173]
    test_after_nop = s[174]
    test_through_o2 = s[175]
    test_o2_tail = s[176]
    lea_copy = s[177]
    lea_live = s[178]
    p_inv = s[179]
    p_dmv = s[180]
    p_add = s[181]
    sx_sp_vm = s[182]
    sx_sp_lm = s[183]
    sx_sp_fr = s[184]
    sx_sp_st = s[185]
    sx_sp_ld = s[186]
    adv_ok = s[187]
    p2_src = s[188]
    p2_pr = s[189]
    p2_mod = s[190]
    p2_res = s[191]
    p2_irs = s[192]
    p2_cs = s[193]
    p2_sl = s[194]
    p2_ng = s[195]
    p2_dup_cmp = s[196]
    p2_lr = s[197]
    p2_lv = s[198]
    p2_fwd_ir = s[199]
    p2_loop_ir = s[200]
    p2_dbl_mov = s[201]
    p2_dbl_lea = s[202]
    p2_boom5 = s[203]
    p2_jmps = s[204]
    p2_ripr_r11 = xa_be_x64_liveness_opt([[0, "xfn_ripr_r11"], [4, 11, 99], [15, 8, "ext_g"], [3, 8, 0, 7], [1, 0, 11], [21]])
    p2_ripr_mv11 = xa_be_x64_liveness_opt([[0, "xfn_ripr_mv11"], [4, 11, 42], [1, 8, 11], [17, "ext_g", 8], [21]])
    p2_ripr_chain11 = xa_be_x64_liveness_opt([[0, "xfn_ripr_chain11"], [4, 11, 42], [1, 9, 11], [15, 10, "ext_g"], [3, 10, 0, 9], [21]])
    p2_ripr_jc = [
        map_put(map_put({}, "xfn_ripr_mv11", True), "xfn_ripr_chain11", True),
        map_put({}, "ext_g", 140737488355328),
        4194304
    ]
    p2_ripr_jit_mv = xa_be_x64_jit_rw_loop(p2_ripr_mv11, p2_ripr_jc, 0, {}, None, None)
    p2_ripr_jit_ch = xa_be_x64_jit_rw_loop(p2_ripr_chain11, p2_ripr_jc, 0, {}, None, None)
    p2_setcc_live = xa_be_x64_liveness_opt(
        [
            [0, "xfn_setcc_live"],
            [22, 7, 6],
            [140, "l", 8],
            [141, 8],
            [10, 8, 0],
            [6, "e", 10],
            [1, 0, 8],
            [21],
            [0, 10],
            [14, 0, 8, 5],
            [21]
        ]
    )
    p2_sib_st = xa_be_x64_peephole(
        [[0, "xfn_sib_st"], [3, 5, -16, 7], [45, 5, 8, 6, -16], [2, 0, 5, -16], [21]],
        sx_sp_fr,
        None,
        None
    )
    p2_ovl_st = xa_be_x64_peephole(
        [[0, "xfn_ovl_st"], [3, 5, -16, 7], [3, 5, -20, 6], [2, 0, 5, -16], [21]],
        sx_sp_fr,
        None,
        None
    )
    return xa_be_x64_selftest_c15([
        _jtbl_mask_check,
        abi_vec,
        abi_cons,
        abi_fxadd,
        abi_vsum,
        abi_auw,
        abi_self,
        abi_unk,
        abi_schk,
        abi_srstr,
        abi_srsym,
        abi_mgsr,
        abi_sreq,
        abi_nump,
        abi_v2i,
        abi_i2v,
        abi_fbox,
        abi_rst,
        abi_rsp,
        abi_rdl,
        abi_rmb,
        abi_par,
        abi_fut,
        abi_frc,
        abi_spw,
        abi_snd,
        abi_rcv,
        abi_rtm,
        abi_mon,
        abi_pmp,
        abi_pmv,
        abi_pfd,
        abi_hmc,
        hijack_fm,
        abi_ok,
        air_src,
        pr,
        parsed_ok,
        mod_ir,
        fn_lbl_map,
        cmod0,
        res_full,
        res_fast,
        full_ok,
        fast_ok,
        m3_ir,
        arith_ir,
        simd_ir,
        leaf_ir,
        self_gc_ir,
        m3_checks,
        peep_ok,
        vb_src,
        vb_pr,
        vb_res,
        vb_ok,
        cs_src,
        cs_pr,
        cs_fn0,
        cs_blk0,
        cs_insts,
        cs_fn1,
        cs_res_full,
        cs_res_fast,
        cs_ok,
        par_cmod,
        par_lbl_ok,
        neg_chk,
        neg_ok,
        h2_src,
        h2_pr,
        h2_opt,
        h2_res,
        h2_ok,
        self_counted_ok,
        priv_src,
        priv_pr,
        priv_mod,
        priv_nopriv_err,
        priv_res_full,
        priv_res_fast,
        priv_ir_full,
        priv_ir_fast,
        priv_ok,
        m4b_sys_ok,
        m4b_src,
        m4b_pr,
        m4b_mod,
        m4b_res,
        m4b_irs,
        m4b_al_ir,
        m4b_fl_ir,
        m4b_sy_ir,
        m4b_ok,
        sh_fr,
        sh_vm,
        sh_lm,
        sh_ir,
        sh_ok,
        lim_ok,
        sx_vm,
        sx_lm,
        sx_l64,
        sx_l32,
        sx_l8,
        sx_s64,
        sx_s32,
        sx_s8,
        sx_rbp,
        sx_r13,
        sx_rsp,
        sx_r12,
        sx_d16,
        sx_sd16,
        sx_ok,
        r3_nogc_ok,
        r3_src,
        r3_pr,
        r3_mod,
        r3_fn_map,
        r3_res,
        r3_irs,
        r3_clz_ir,
        r3_sel_ir,
        r3_load_ir,
        r3_bsw_ir,
        r3_mem_ir,
        sel_vm,
        sel_lm_c,
        sel_c_alias,
        sel_t_alias,
        sel_f_alias,
        sel_str_c,
        clz_alias,
        r3_ok,
        r4e_src,
        r4e_pr,
        r4e_mod,
        r4e_res,
        r4e_irs,
        r4e_mcp_ir,
        r4e_clo_ir,
        r4e_ok,
        abi_f64str,
        r5_src,
        r5_pr,
        r5_mod,
        r5_res,
        r5_irs,
        r5_ops_ir,
        r5_f64_ir,
        r5_cr_ir,
        tc_auw_idx,
        tc_mvc_idx,
        tc_mvm_idx,
        wb_only_pr,
        wb_only_refs,
        r5_cmp0,
        r5_ok,
        bj_pr,
        bj_mod,
        bj_fmap,
        bj_res,
        bj_ir,
        bi_and_ok,
        bi_bj_ok,
        fl_peep,
        live_flags,
        zero_live,
        jump_dead,
        zero_jump,
        zero_dead,
        removed_sink,
        zero_through_o2,
        test_after_nop,
        test_through_o2,
        test_o2_tail,
        lea_copy,
        lea_live,
        p_inv,
        p_dmv,
        p_add,
        sx_sp_vm,
        sx_sp_lm,
        sx_sp_fr,
        sx_sp_st,
        sx_sp_ld,
        adv_ok,
        p2_src,
        p2_pr,
        p2_mod,
        p2_res,
        p2_irs,
        p2_cs,
        p2_sl,
        p2_ng,
        p2_dup_cmp,
        p2_lr,
        p2_lv,
        p2_fwd_ir,
        p2_loop_ir,
        p2_dbl_mov,
        p2_dbl_lea,
        p2_boom5,
        p2_jmps,
        p2_ripr_r11,
        p2_ripr_mv11,
        p2_ripr_chain11,
        p2_ripr_jc,
        p2_ripr_jit_mv,
        p2_ripr_jit_ch,
        p2_setcc_live,
        p2_sib_st,
        p2_ovl_st
    ])

# Continuation #14 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks.
def xa_be_x64_selftest_c15(s):
    _jtbl_mask_check = s[0]
    abi_vec = s[1]
    abi_cons = s[2]
    abi_fxadd = s[3]
    abi_vsum = s[4]
    abi_auw = s[5]
    abi_self = s[6]
    abi_unk = s[7]
    abi_schk = s[8]
    abi_srstr = s[9]
    abi_srsym = s[10]
    abi_mgsr = s[11]
    abi_sreq = s[12]
    abi_nump = s[13]
    abi_v2i = s[14]
    abi_i2v = s[15]
    abi_fbox = s[16]
    abi_rst = s[17]
    abi_rsp = s[18]
    abi_rdl = s[19]
    abi_rmb = s[20]
    abi_par = s[21]
    abi_fut = s[22]
    abi_frc = s[23]
    abi_spw = s[24]
    abi_snd = s[25]
    abi_rcv = s[26]
    abi_rtm = s[27]
    abi_mon = s[28]
    abi_pmp = s[29]
    abi_pmv = s[30]
    abi_pfd = s[31]
    abi_hmc = s[32]
    hijack_fm = s[33]
    abi_ok = s[34]
    air_src = s[35]
    pr = s[36]
    parsed_ok = s[37]
    mod_ir = s[38]
    fn_lbl_map = s[39]
    cmod0 = s[40]
    res_full = s[41]
    res_fast = s[42]
    full_ok = s[43]
    fast_ok = s[44]
    m3_ir = s[45]
    arith_ir = s[46]
    simd_ir = s[47]
    leaf_ir = s[48]
    self_gc_ir = s[49]
    m3_checks = s[50]
    peep_ok = s[51]
    vb_src = s[52]
    vb_pr = s[53]
    vb_res = s[54]
    vb_ok = s[55]
    cs_src = s[56]
    cs_pr = s[57]
    cs_fn0 = s[58]
    cs_blk0 = s[59]
    cs_insts = s[60]
    cs_fn1 = s[61]
    cs_res_full = s[62]
    cs_res_fast = s[63]
    cs_ok = s[64]
    par_cmod = s[65]
    par_lbl_ok = s[66]
    neg_chk = s[67]
    neg_ok = s[68]
    h2_src = s[69]
    h2_pr = s[70]
    h2_opt = s[71]
    h2_res = s[72]
    h2_ok = s[73]
    self_counted_ok = s[74]
    priv_src = s[75]
    priv_pr = s[76]
    priv_mod = s[77]
    priv_nopriv_err = s[78]
    priv_res_full = s[79]
    priv_res_fast = s[80]
    priv_ir_full = s[81]
    priv_ir_fast = s[82]
    priv_ok = s[83]
    m4b_sys_ok = s[84]
    m4b_src = s[85]
    m4b_pr = s[86]
    m4b_mod = s[87]
    m4b_res = s[88]
    m4b_irs = s[89]
    m4b_al_ir = s[90]
    m4b_fl_ir = s[91]
    m4b_sy_ir = s[92]
    m4b_ok = s[93]
    sh_fr = s[94]
    sh_vm = s[95]
    sh_lm = s[96]
    sh_ir = s[97]
    sh_ok = s[98]
    lim_ok = s[99]
    sx_vm = s[100]
    sx_lm = s[101]
    sx_l64 = s[102]
    sx_l32 = s[103]
    sx_l8 = s[104]
    sx_s64 = s[105]
    sx_s32 = s[106]
    sx_s8 = s[107]
    sx_rbp = s[108]
    sx_r13 = s[109]
    sx_rsp = s[110]
    sx_r12 = s[111]
    sx_d16 = s[112]
    sx_sd16 = s[113]
    sx_ok = s[114]
    r3_nogc_ok = s[115]
    r3_src = s[116]
    r3_pr = s[117]
    r3_mod = s[118]
    r3_fn_map = s[119]
    r3_res = s[120]
    r3_irs = s[121]
    r3_clz_ir = s[122]
    r3_sel_ir = s[123]
    r3_load_ir = s[124]
    r3_bsw_ir = s[125]
    r3_mem_ir = s[126]
    sel_vm = s[127]
    sel_lm_c = s[128]
    sel_c_alias = s[129]
    sel_t_alias = s[130]
    sel_f_alias = s[131]
    sel_str_c = s[132]
    clz_alias = s[133]
    r3_ok = s[134]
    r4e_src = s[135]
    r4e_pr = s[136]
    r4e_mod = s[137]
    r4e_res = s[138]
    r4e_irs = s[139]
    r4e_mcp_ir = s[140]
    r4e_clo_ir = s[141]
    r4e_ok = s[142]
    abi_f64str = s[143]
    r5_src = s[144]
    r5_pr = s[145]
    r5_mod = s[146]
    r5_res = s[147]
    r5_irs = s[148]
    r5_ops_ir = s[149]
    r5_f64_ir = s[150]
    r5_cr_ir = s[151]
    tc_auw_idx = s[152]
    tc_mvc_idx = s[153]
    tc_mvm_idx = s[154]
    wb_only_pr = s[155]
    wb_only_refs = s[156]
    r5_cmp0 = s[157]
    r5_ok = s[158]
    bj_pr = s[159]
    bj_mod = s[160]
    bj_fmap = s[161]
    bj_res = s[162]
    bj_ir = s[163]
    bi_and_ok = s[164]
    bi_bj_ok = s[165]
    fl_peep = s[166]
    live_flags = s[167]
    zero_live = s[168]
    jump_dead = s[169]
    zero_jump = s[170]
    zero_dead = s[171]
    removed_sink = s[172]
    zero_through_o2 = s[173]
    test_after_nop = s[174]
    test_through_o2 = s[175]
    test_o2_tail = s[176]
    lea_copy = s[177]
    lea_live = s[178]
    p_inv = s[179]
    p_dmv = s[180]
    p_add = s[181]
    sx_sp_vm = s[182]
    sx_sp_lm = s[183]
    sx_sp_fr = s[184]
    sx_sp_st = s[185]
    sx_sp_ld = s[186]
    adv_ok = s[187]
    p2_src = s[188]
    p2_pr = s[189]
    p2_mod = s[190]
    p2_res = s[191]
    p2_irs = s[192]
    p2_cs = s[193]
    p2_sl = s[194]
    p2_ng = s[195]
    p2_dup_cmp = s[196]
    p2_lr = s[197]
    p2_lv = s[198]
    p2_fwd_ir = s[199]
    p2_loop_ir = s[200]
    p2_dbl_mov = s[201]
    p2_dbl_lea = s[202]
    p2_boom5 = s[203]
    p2_jmps = s[204]
    p2_ripr_r11 = s[205]
    p2_ripr_mv11 = s[206]
    p2_ripr_chain11 = s[207]
    p2_ripr_jc = s[208]
    p2_ripr_jit_mv = s[209]
    p2_ripr_jit_ch = s[210]
    p2_setcc_live = s[211]
    p2_sib_st = s[212]
    p2_ovl_st = s[213]
    p2_sib_esc = xa_be_x64_peephole(
        [[0, "xfn_sib_esc"], [3, 5, -16, 7], [148, 8, 5, 9, 0, -16], [3, 8, 0, 6], [2, 0, 5, -16], [21]],
        sx_sp_fr,
        None,
        None
    )
    p2_mv_tcst = xa_be_x64_peephole(
        [[0, "xfn_mv_tcst"], [9, "rt_add2"], [70, 10, 0], [3, 10, 224, 7], [150, 224, 0], [21]],
        sx_sp_fr,
        None,
        None
    )
    p2_sw_drop_et = xa_be_x64_sw_build_stub(
        cons(sym("direct"), cons([[1, 7, 3]], [7, "fn_other"])),
        map_put({}, 3, 7),
        61496,
        None,
        None
    )
    p2_ripr_peep11 = xa_be_x64_peephole(
        [[0, "xfn_ripr_peep11"], [1, 11, 7], [17, "ext_g", 6], [1, 0, 11], [21]],
        sx_sp_fr,
        None,
        None
    )
    p2_drop_inv = xa_be_x64_peephole(
        [[0, "xfn_drop_inv"], [10, 7, 0], [5, "e", 10], [7, 10], [0, 10], [1, 0, 7], [21]],
        sx_sp_fr,
        None,
        None
    )
    p2_sv_only_m = map_put({}, "xfn_sv", True)
    p2_ddb_res = xa_be_x64_drop_dead_blks([[0, "xfn_ddb"], [4, 0, 1], [21], [0, 99], [7, "xfn_98"]], None)
    p2_ddb_addr = [[0, "xfn_ddb_addr"], [5, "e", 99], [21], [0, 99], [7, 100], [0, 100], [15, 0, 99], [21]]
    p2_ddb_rip17 = [[0, "xfn_ddb_r17"], [5, "e", 99], [21], [0, 99], [7, 100], [0, 100], [17, 99, 0], [21]]
    p2_ddb_quad47 = [[0, "xfn_ddb_q47"], [5, "e", 99], [21], [0, 99], [7, 100], [0, 100], [47, 99], [21]]
    p2_ddb_cyc3 = xa_be_x64_drop_dead_blks(
        [[0, "xfn_ddb_c3"], [5, "e", 10], [21], [0, 10], [7, 20], [0, 20], [7, 30], [0, 30], [7, 10]],
        None
    )
    p2_ddb_align = xa_be_x64_drop_dead_blks(
        [[0, "xfn_ddb_al"], [7, 10], [0, 99], [4, 0, 1], [21], [51], [0, 10], [4, 0, 2], [21]],
        None
    )
    return xa_be_x64_selftest_c16([
        _jtbl_mask_check,
        abi_vec,
        abi_cons,
        abi_fxadd,
        abi_vsum,
        abi_auw,
        abi_self,
        abi_unk,
        abi_schk,
        abi_srstr,
        abi_srsym,
        abi_mgsr,
        abi_sreq,
        abi_nump,
        abi_v2i,
        abi_i2v,
        abi_fbox,
        abi_rst,
        abi_rsp,
        abi_rdl,
        abi_rmb,
        abi_par,
        abi_fut,
        abi_frc,
        abi_spw,
        abi_snd,
        abi_rcv,
        abi_rtm,
        abi_mon,
        abi_pmp,
        abi_pmv,
        abi_pfd,
        abi_hmc,
        hijack_fm,
        abi_ok,
        air_src,
        pr,
        parsed_ok,
        mod_ir,
        fn_lbl_map,
        cmod0,
        res_full,
        res_fast,
        full_ok,
        fast_ok,
        m3_ir,
        arith_ir,
        simd_ir,
        leaf_ir,
        self_gc_ir,
        m3_checks,
        peep_ok,
        vb_src,
        vb_pr,
        vb_res,
        vb_ok,
        cs_src,
        cs_pr,
        cs_fn0,
        cs_blk0,
        cs_insts,
        cs_fn1,
        cs_res_full,
        cs_res_fast,
        cs_ok,
        par_cmod,
        par_lbl_ok,
        neg_chk,
        neg_ok,
        h2_src,
        h2_pr,
        h2_opt,
        h2_res,
        h2_ok,
        self_counted_ok,
        priv_src,
        priv_pr,
        priv_mod,
        priv_nopriv_err,
        priv_res_full,
        priv_res_fast,
        priv_ir_full,
        priv_ir_fast,
        priv_ok,
        m4b_sys_ok,
        m4b_src,
        m4b_pr,
        m4b_mod,
        m4b_res,
        m4b_irs,
        m4b_al_ir,
        m4b_fl_ir,
        m4b_sy_ir,
        m4b_ok,
        sh_fr,
        sh_vm,
        sh_lm,
        sh_ir,
        sh_ok,
        lim_ok,
        sx_vm,
        sx_lm,
        sx_l64,
        sx_l32,
        sx_l8,
        sx_s64,
        sx_s32,
        sx_s8,
        sx_rbp,
        sx_r13,
        sx_rsp,
        sx_r12,
        sx_d16,
        sx_sd16,
        sx_ok,
        r3_nogc_ok,
        r3_src,
        r3_pr,
        r3_mod,
        r3_fn_map,
        r3_res,
        r3_irs,
        r3_clz_ir,
        r3_sel_ir,
        r3_load_ir,
        r3_bsw_ir,
        r3_mem_ir,
        sel_vm,
        sel_lm_c,
        sel_c_alias,
        sel_t_alias,
        sel_f_alias,
        sel_str_c,
        clz_alias,
        r3_ok,
        r4e_src,
        r4e_pr,
        r4e_mod,
        r4e_res,
        r4e_irs,
        r4e_mcp_ir,
        r4e_clo_ir,
        r4e_ok,
        abi_f64str,
        r5_src,
        r5_pr,
        r5_mod,
        r5_res,
        r5_irs,
        r5_ops_ir,
        r5_f64_ir,
        r5_cr_ir,
        tc_auw_idx,
        tc_mvc_idx,
        tc_mvm_idx,
        wb_only_pr,
        wb_only_refs,
        r5_cmp0,
        r5_ok,
        bj_pr,
        bj_mod,
        bj_fmap,
        bj_res,
        bj_ir,
        bi_and_ok,
        bi_bj_ok,
        fl_peep,
        live_flags,
        zero_live,
        jump_dead,
        zero_jump,
        zero_dead,
        removed_sink,
        zero_through_o2,
        test_after_nop,
        test_through_o2,
        test_o2_tail,
        lea_copy,
        lea_live,
        p_inv,
        p_dmv,
        p_add,
        sx_sp_vm,
        sx_sp_lm,
        sx_sp_fr,
        sx_sp_st,
        sx_sp_ld,
        adv_ok,
        p2_src,
        p2_pr,
        p2_mod,
        p2_res,
        p2_irs,
        p2_cs,
        p2_sl,
        p2_ng,
        p2_dup_cmp,
        p2_lr,
        p2_lv,
        p2_fwd_ir,
        p2_loop_ir,
        p2_dbl_mov,
        p2_dbl_lea,
        p2_boom5,
        p2_jmps,
        p2_ripr_r11,
        p2_ripr_mv11,
        p2_ripr_chain11,
        p2_ripr_jc,
        p2_ripr_jit_mv,
        p2_ripr_jit_ch,
        p2_setcc_live,
        p2_sib_st,
        p2_ovl_st,
        p2_sib_esc,
        p2_mv_tcst,
        p2_sw_drop_et,
        p2_ripr_peep11,
        p2_drop_inv,
        p2_sv_only_m,
        p2_ddb_res,
        p2_ddb_addr,
        p2_ddb_rip17,
        p2_ddb_quad47,
        p2_ddb_cyc3,
        p2_ddb_align
    ])

# Continuation #15 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks.
def xa_be_x64_selftest_c16(s):
    _jtbl_mask_check = s[0]
    abi_vec = s[1]
    abi_cons = s[2]
    abi_fxadd = s[3]
    abi_vsum = s[4]
    abi_auw = s[5]
    abi_self = s[6]
    abi_unk = s[7]
    abi_schk = s[8]
    abi_srstr = s[9]
    abi_srsym = s[10]
    abi_mgsr = s[11]
    abi_sreq = s[12]
    abi_nump = s[13]
    abi_v2i = s[14]
    abi_i2v = s[15]
    abi_fbox = s[16]
    abi_rst = s[17]
    abi_rsp = s[18]
    abi_rdl = s[19]
    abi_rmb = s[20]
    abi_par = s[21]
    abi_fut = s[22]
    abi_frc = s[23]
    abi_spw = s[24]
    abi_snd = s[25]
    abi_rcv = s[26]
    abi_rtm = s[27]
    abi_mon = s[28]
    abi_pmp = s[29]
    abi_pmv = s[30]
    abi_pfd = s[31]
    abi_hmc = s[32]
    hijack_fm = s[33]
    abi_ok = s[34]
    air_src = s[35]
    pr = s[36]
    parsed_ok = s[37]
    mod_ir = s[38]
    fn_lbl_map = s[39]
    cmod0 = s[40]
    res_full = s[41]
    res_fast = s[42]
    full_ok = s[43]
    fast_ok = s[44]
    m3_ir = s[45]
    arith_ir = s[46]
    simd_ir = s[47]
    leaf_ir = s[48]
    self_gc_ir = s[49]
    m3_checks = s[50]
    peep_ok = s[51]
    vb_src = s[52]
    vb_pr = s[53]
    vb_res = s[54]
    vb_ok = s[55]
    cs_src = s[56]
    cs_pr = s[57]
    cs_fn0 = s[58]
    cs_blk0 = s[59]
    cs_insts = s[60]
    cs_fn1 = s[61]
    cs_res_full = s[62]
    cs_res_fast = s[63]
    cs_ok = s[64]
    par_cmod = s[65]
    par_lbl_ok = s[66]
    neg_chk = s[67]
    neg_ok = s[68]
    h2_src = s[69]
    h2_pr = s[70]
    h2_opt = s[71]
    h2_res = s[72]
    h2_ok = s[73]
    self_counted_ok = s[74]
    priv_src = s[75]
    priv_pr = s[76]
    priv_mod = s[77]
    priv_nopriv_err = s[78]
    priv_res_full = s[79]
    priv_res_fast = s[80]
    priv_ir_full = s[81]
    priv_ir_fast = s[82]
    priv_ok = s[83]
    m4b_sys_ok = s[84]
    m4b_src = s[85]
    m4b_pr = s[86]
    m4b_mod = s[87]
    m4b_res = s[88]
    m4b_irs = s[89]
    m4b_al_ir = s[90]
    m4b_fl_ir = s[91]
    m4b_sy_ir = s[92]
    m4b_ok = s[93]
    sh_fr = s[94]
    sh_vm = s[95]
    sh_lm = s[96]
    sh_ir = s[97]
    sh_ok = s[98]
    lim_ok = s[99]
    sx_vm = s[100]
    sx_lm = s[101]
    sx_l64 = s[102]
    sx_l32 = s[103]
    sx_l8 = s[104]
    sx_s64 = s[105]
    sx_s32 = s[106]
    sx_s8 = s[107]
    sx_rbp = s[108]
    sx_r13 = s[109]
    sx_rsp = s[110]
    sx_r12 = s[111]
    sx_d16 = s[112]
    sx_sd16 = s[113]
    sx_ok = s[114]
    r3_nogc_ok = s[115]
    r3_src = s[116]
    r3_pr = s[117]
    r3_mod = s[118]
    r3_fn_map = s[119]
    r3_res = s[120]
    r3_irs = s[121]
    r3_clz_ir = s[122]
    r3_sel_ir = s[123]
    r3_load_ir = s[124]
    r3_bsw_ir = s[125]
    r3_mem_ir = s[126]
    sel_vm = s[127]
    sel_lm_c = s[128]
    sel_c_alias = s[129]
    sel_t_alias = s[130]
    sel_f_alias = s[131]
    sel_str_c = s[132]
    clz_alias = s[133]
    r3_ok = s[134]
    r4e_src = s[135]
    r4e_pr = s[136]
    r4e_mod = s[137]
    r4e_res = s[138]
    r4e_irs = s[139]
    r4e_mcp_ir = s[140]
    r4e_clo_ir = s[141]
    r4e_ok = s[142]
    abi_f64str = s[143]
    r5_src = s[144]
    r5_pr = s[145]
    r5_mod = s[146]
    r5_res = s[147]
    r5_irs = s[148]
    r5_ops_ir = s[149]
    r5_f64_ir = s[150]
    r5_cr_ir = s[151]
    tc_auw_idx = s[152]
    tc_mvc_idx = s[153]
    tc_mvm_idx = s[154]
    wb_only_pr = s[155]
    wb_only_refs = s[156]
    r5_cmp0 = s[157]
    r5_ok = s[158]
    bj_pr = s[159]
    bj_mod = s[160]
    bj_fmap = s[161]
    bj_res = s[162]
    bj_ir = s[163]
    bi_and_ok = s[164]
    bi_bj_ok = s[165]
    fl_peep = s[166]
    live_flags = s[167]
    zero_live = s[168]
    jump_dead = s[169]
    zero_jump = s[170]
    zero_dead = s[171]
    removed_sink = s[172]
    zero_through_o2 = s[173]
    test_after_nop = s[174]
    test_through_o2 = s[175]
    test_o2_tail = s[176]
    lea_copy = s[177]
    lea_live = s[178]
    p_inv = s[179]
    p_dmv = s[180]
    p_add = s[181]
    sx_sp_vm = s[182]
    sx_sp_lm = s[183]
    sx_sp_fr = s[184]
    sx_sp_st = s[185]
    sx_sp_ld = s[186]
    adv_ok = s[187]
    p2_src = s[188]
    p2_pr = s[189]
    p2_mod = s[190]
    p2_res = s[191]
    p2_irs = s[192]
    p2_cs = s[193]
    p2_sl = s[194]
    p2_ng = s[195]
    p2_dup_cmp = s[196]
    p2_lr = s[197]
    p2_lv = s[198]
    p2_fwd_ir = s[199]
    p2_loop_ir = s[200]
    p2_dbl_mov = s[201]
    p2_dbl_lea = s[202]
    p2_boom5 = s[203]
    p2_jmps = s[204]
    p2_ripr_r11 = s[205]
    p2_ripr_mv11 = s[206]
    p2_ripr_chain11 = s[207]
    p2_ripr_jc = s[208]
    p2_ripr_jit_mv = s[209]
    p2_ripr_jit_ch = s[210]
    p2_setcc_live = s[211]
    p2_sib_st = s[212]
    p2_ovl_st = s[213]
    p2_sib_esc = s[214]
    p2_mv_tcst = s[215]
    p2_sw_drop_et = s[216]
    p2_ripr_peep11 = s[217]
    p2_drop_inv = s[218]
    p2_sv_only_m = s[219]
    p2_ddb_res = s[220]
    p2_ddb_addr = s[221]
    p2_ddb_rip17 = s[222]
    p2_ddb_quad47 = s[223]
    p2_ddb_cyc3 = s[224]
    p2_ddb_align = s[225]
    p2_jtbl_nostatic = xa_be_x64_peep_run_ex(
        [
            [0, "xfn_jtbl_ns"],
            [4, 7, 0],
            [10, 7, 1],
            [5, "e", 10],
            [4, 0, 42],
            [21],
            [0, 10],
            [4, 0, 99],
            [21]
        ],
        cons(map_put({}, 10, True), {}),
        -1000000000,
        None,
        None,
        None,
        None,
        None,
        None,
        [{}, {}, map_put({}, "xjta_0", True), None, True],
        {},
        None
    )
    p2_ccw_rax = xa_be_x64_ccw_scan_hot(
        [[2, 3, 5, -16], [1, 4, 5], [19, 5], [21]],
        [cons(3, -16)],
        -16,
        {},
        {},
        0,
        {},
        {}
    )
    p2_ext_tg = xa_be_x64_ext_tail_lbls([[0, 10], [7, "rt_tail_guard"], [0, 20], [7, "xfn_other"]], {})
    p2_fxguard_const = xa_be_x64_peep_run_ex(
        [
            [0, "xfn_fxg_c"],
            [10, 2, 7],
            [5, "ne", 10],
            [1, 1, 2],
            [25, 1, 0],
            [13, 1, 7],
            [5, "ne", 20],
            [148, 6, 2, 0, 0, 0],
            [0, 10],
            [21],
            [0, 20],
            [75]
        ],
        cons(map_put(map_put({}, 10, True), 20, True), {}),
        -1000000000,
        None,
        None,
        None,
        None,
        None,
        None,
        None,
        {},
        None
    )
    p2_pred_copy_const = xa_be_x64_peep_run_ex(
        [
            [0, "xfn_pcc"],
            [10, 0, 7],
            [5, "ne", 30],
            [4, 0, 7],
            [1, 15, 0],
            [7, 20],
            [0, 11],
            [10, 0, 7],
            [5, "ne", 30],
            [1, 14, 0],
            [8, 21],
            [0, 12],
            [1, 0, 3],
            [10, 3, 7],
            [5, "ne", 30],
            [1, 15, 0],
            [51],
            [0, 20],
            [1, 0, 15],
            [13, 0, 7],
            [5, "ne", 30],
            [21],
            [0, 21],
            [21],
            [0, 30],
            [75]
        ],
        cons(
            map_put(map_put(map_put(map_put(map_put({}, 11, True), 12, True), 20, True), 21, True), 30, True),
            {}
        ),
        -1000000000,
        None,
        None,
        None,
        None,
        None,
        None,
        [
            map_put(map_put({}, 20, True), 21, True),
            map_put(map_put({}, 20, cons(sym("copy"), cons(15, 0))), 21, cons(sym("copy"), cons(14, 0))),
            {},
            None,
            None
        ],
        {},
        None
    )
    return xa_be_x64_selftest_c17([
        _jtbl_mask_check,
        abi_vec,
        abi_cons,
        abi_fxadd,
        abi_vsum,
        abi_auw,
        abi_self,
        abi_unk,
        abi_schk,
        abi_srstr,
        abi_srsym,
        abi_mgsr,
        abi_sreq,
        abi_nump,
        abi_v2i,
        abi_i2v,
        abi_fbox,
        abi_rst,
        abi_rsp,
        abi_rdl,
        abi_rmb,
        abi_par,
        abi_fut,
        abi_frc,
        abi_spw,
        abi_snd,
        abi_rcv,
        abi_rtm,
        abi_mon,
        abi_pmp,
        abi_pmv,
        abi_pfd,
        abi_hmc,
        hijack_fm,
        abi_ok,
        air_src,
        pr,
        parsed_ok,
        mod_ir,
        fn_lbl_map,
        cmod0,
        res_full,
        res_fast,
        full_ok,
        fast_ok,
        m3_ir,
        arith_ir,
        simd_ir,
        leaf_ir,
        self_gc_ir,
        m3_checks,
        peep_ok,
        vb_src,
        vb_pr,
        vb_res,
        vb_ok,
        cs_src,
        cs_pr,
        cs_fn0,
        cs_blk0,
        cs_insts,
        cs_fn1,
        cs_res_full,
        cs_res_fast,
        cs_ok,
        par_cmod,
        par_lbl_ok,
        neg_chk,
        neg_ok,
        h2_src,
        h2_pr,
        h2_opt,
        h2_res,
        h2_ok,
        self_counted_ok,
        priv_src,
        priv_pr,
        priv_mod,
        priv_nopriv_err,
        priv_res_full,
        priv_res_fast,
        priv_ir_full,
        priv_ir_fast,
        priv_ok,
        m4b_sys_ok,
        m4b_src,
        m4b_pr,
        m4b_mod,
        m4b_res,
        m4b_irs,
        m4b_al_ir,
        m4b_fl_ir,
        m4b_sy_ir,
        m4b_ok,
        sh_fr,
        sh_vm,
        sh_lm,
        sh_ir,
        sh_ok,
        lim_ok,
        sx_vm,
        sx_lm,
        sx_l64,
        sx_l32,
        sx_l8,
        sx_s64,
        sx_s32,
        sx_s8,
        sx_rbp,
        sx_r13,
        sx_rsp,
        sx_r12,
        sx_d16,
        sx_sd16,
        sx_ok,
        r3_nogc_ok,
        r3_src,
        r3_pr,
        r3_mod,
        r3_fn_map,
        r3_res,
        r3_irs,
        r3_clz_ir,
        r3_sel_ir,
        r3_load_ir,
        r3_bsw_ir,
        r3_mem_ir,
        sel_vm,
        sel_lm_c,
        sel_c_alias,
        sel_t_alias,
        sel_f_alias,
        sel_str_c,
        clz_alias,
        r3_ok,
        r4e_src,
        r4e_pr,
        r4e_mod,
        r4e_res,
        r4e_irs,
        r4e_mcp_ir,
        r4e_clo_ir,
        r4e_ok,
        abi_f64str,
        r5_src,
        r5_pr,
        r5_mod,
        r5_res,
        r5_irs,
        r5_ops_ir,
        r5_f64_ir,
        r5_cr_ir,
        tc_auw_idx,
        tc_mvc_idx,
        tc_mvm_idx,
        wb_only_pr,
        wb_only_refs,
        r5_cmp0,
        r5_ok,
        bj_pr,
        bj_mod,
        bj_fmap,
        bj_res,
        bj_ir,
        bi_and_ok,
        bi_bj_ok,
        fl_peep,
        live_flags,
        zero_live,
        jump_dead,
        zero_jump,
        zero_dead,
        removed_sink,
        zero_through_o2,
        test_after_nop,
        test_through_o2,
        test_o2_tail,
        lea_copy,
        lea_live,
        p_inv,
        p_dmv,
        p_add,
        sx_sp_vm,
        sx_sp_lm,
        sx_sp_fr,
        sx_sp_st,
        sx_sp_ld,
        adv_ok,
        p2_src,
        p2_pr,
        p2_mod,
        p2_res,
        p2_irs,
        p2_cs,
        p2_sl,
        p2_ng,
        p2_dup_cmp,
        p2_lr,
        p2_lv,
        p2_fwd_ir,
        p2_loop_ir,
        p2_dbl_mov,
        p2_dbl_lea,
        p2_boom5,
        p2_jmps,
        p2_ripr_r11,
        p2_ripr_mv11,
        p2_ripr_chain11,
        p2_ripr_jc,
        p2_ripr_jit_mv,
        p2_ripr_jit_ch,
        p2_setcc_live,
        p2_sib_st,
        p2_ovl_st,
        p2_sib_esc,
        p2_mv_tcst,
        p2_sw_drop_et,
        p2_ripr_peep11,
        p2_drop_inv,
        p2_sv_only_m,
        p2_ddb_res,
        p2_ddb_addr,
        p2_ddb_rip17,
        p2_ddb_quad47,
        p2_ddb_cyc3,
        p2_ddb_align,
        p2_jtbl_nostatic,
        p2_ccw_rax,
        p2_ext_tg,
        p2_fxguard_const,
        p2_pred_copy_const
    ])

# Continuation #16 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks.
def xa_be_x64_selftest_c17(s):
    _jtbl_mask_check = s[0]
    abi_vec = s[1]
    abi_cons = s[2]
    abi_fxadd = s[3]
    abi_vsum = s[4]
    abi_auw = s[5]
    abi_self = s[6]
    abi_unk = s[7]
    abi_schk = s[8]
    abi_srstr = s[9]
    abi_srsym = s[10]
    abi_mgsr = s[11]
    abi_sreq = s[12]
    abi_nump = s[13]
    abi_v2i = s[14]
    abi_i2v = s[15]
    abi_fbox = s[16]
    abi_rst = s[17]
    abi_rsp = s[18]
    abi_rdl = s[19]
    abi_rmb = s[20]
    abi_par = s[21]
    abi_fut = s[22]
    abi_frc = s[23]
    abi_spw = s[24]
    abi_snd = s[25]
    abi_rcv = s[26]
    abi_rtm = s[27]
    abi_mon = s[28]
    abi_pmp = s[29]
    abi_pmv = s[30]
    abi_pfd = s[31]
    abi_hmc = s[32]
    hijack_fm = s[33]
    abi_ok = s[34]
    air_src = s[35]
    pr = s[36]
    parsed_ok = s[37]
    mod_ir = s[38]
    fn_lbl_map = s[39]
    cmod0 = s[40]
    res_full = s[41]
    res_fast = s[42]
    full_ok = s[43]
    fast_ok = s[44]
    m3_ir = s[45]
    arith_ir = s[46]
    simd_ir = s[47]
    leaf_ir = s[48]
    self_gc_ir = s[49]
    m3_checks = s[50]
    peep_ok = s[51]
    vb_src = s[52]
    vb_pr = s[53]
    vb_res = s[54]
    vb_ok = s[55]
    cs_src = s[56]
    cs_pr = s[57]
    cs_fn0 = s[58]
    cs_blk0 = s[59]
    cs_insts = s[60]
    cs_fn1 = s[61]
    cs_res_full = s[62]
    cs_res_fast = s[63]
    cs_ok = s[64]
    par_cmod = s[65]
    par_lbl_ok = s[66]
    neg_chk = s[67]
    neg_ok = s[68]
    h2_src = s[69]
    h2_pr = s[70]
    h2_opt = s[71]
    h2_res = s[72]
    h2_ok = s[73]
    self_counted_ok = s[74]
    priv_src = s[75]
    priv_pr = s[76]
    priv_mod = s[77]
    priv_nopriv_err = s[78]
    priv_res_full = s[79]
    priv_res_fast = s[80]
    priv_ir_full = s[81]
    priv_ir_fast = s[82]
    priv_ok = s[83]
    m4b_sys_ok = s[84]
    m4b_src = s[85]
    m4b_pr = s[86]
    m4b_mod = s[87]
    m4b_res = s[88]
    m4b_irs = s[89]
    m4b_al_ir = s[90]
    m4b_fl_ir = s[91]
    m4b_sy_ir = s[92]
    m4b_ok = s[93]
    sh_fr = s[94]
    sh_vm = s[95]
    sh_lm = s[96]
    sh_ir = s[97]
    sh_ok = s[98]
    lim_ok = s[99]
    sx_vm = s[100]
    sx_lm = s[101]
    sx_l64 = s[102]
    sx_l32 = s[103]
    sx_l8 = s[104]
    sx_s64 = s[105]
    sx_s32 = s[106]
    sx_s8 = s[107]
    sx_rbp = s[108]
    sx_r13 = s[109]
    sx_rsp = s[110]
    sx_r12 = s[111]
    sx_d16 = s[112]
    sx_sd16 = s[113]
    sx_ok = s[114]
    r3_nogc_ok = s[115]
    r3_src = s[116]
    r3_pr = s[117]
    r3_mod = s[118]
    r3_fn_map = s[119]
    r3_res = s[120]
    r3_irs = s[121]
    r3_clz_ir = s[122]
    r3_sel_ir = s[123]
    r3_load_ir = s[124]
    r3_bsw_ir = s[125]
    r3_mem_ir = s[126]
    sel_vm = s[127]
    sel_lm_c = s[128]
    sel_c_alias = s[129]
    sel_t_alias = s[130]
    sel_f_alias = s[131]
    sel_str_c = s[132]
    clz_alias = s[133]
    r3_ok = s[134]
    r4e_src = s[135]
    r4e_pr = s[136]
    r4e_mod = s[137]
    r4e_res = s[138]
    r4e_irs = s[139]
    r4e_mcp_ir = s[140]
    r4e_clo_ir = s[141]
    r4e_ok = s[142]
    abi_f64str = s[143]
    r5_src = s[144]
    r5_pr = s[145]
    r5_mod = s[146]
    r5_res = s[147]
    r5_irs = s[148]
    r5_ops_ir = s[149]
    r5_f64_ir = s[150]
    r5_cr_ir = s[151]
    tc_auw_idx = s[152]
    tc_mvc_idx = s[153]
    tc_mvm_idx = s[154]
    wb_only_pr = s[155]
    wb_only_refs = s[156]
    r5_cmp0 = s[157]
    r5_ok = s[158]
    bj_pr = s[159]
    bj_mod = s[160]
    bj_fmap = s[161]
    bj_res = s[162]
    bj_ir = s[163]
    bi_and_ok = s[164]
    bi_bj_ok = s[165]
    fl_peep = s[166]
    live_flags = s[167]
    zero_live = s[168]
    jump_dead = s[169]
    zero_jump = s[170]
    zero_dead = s[171]
    removed_sink = s[172]
    zero_through_o2 = s[173]
    test_after_nop = s[174]
    test_through_o2 = s[175]
    test_o2_tail = s[176]
    lea_copy = s[177]
    lea_live = s[178]
    p_inv = s[179]
    p_dmv = s[180]
    p_add = s[181]
    sx_sp_vm = s[182]
    sx_sp_lm = s[183]
    sx_sp_fr = s[184]
    sx_sp_st = s[185]
    sx_sp_ld = s[186]
    adv_ok = s[187]
    p2_src = s[188]
    p2_pr = s[189]
    p2_mod = s[190]
    p2_res = s[191]
    p2_irs = s[192]
    p2_cs = s[193]
    p2_sl = s[194]
    p2_ng = s[195]
    p2_dup_cmp = s[196]
    p2_lr = s[197]
    p2_lv = s[198]
    p2_fwd_ir = s[199]
    p2_loop_ir = s[200]
    p2_dbl_mov = s[201]
    p2_dbl_lea = s[202]
    p2_boom5 = s[203]
    p2_jmps = s[204]
    p2_ripr_r11 = s[205]
    p2_ripr_mv11 = s[206]
    p2_ripr_chain11 = s[207]
    p2_ripr_jc = s[208]
    p2_ripr_jit_mv = s[209]
    p2_ripr_jit_ch = s[210]
    p2_setcc_live = s[211]
    p2_sib_st = s[212]
    p2_ovl_st = s[213]
    p2_sib_esc = s[214]
    p2_mv_tcst = s[215]
    p2_sw_drop_et = s[216]
    p2_ripr_peep11 = s[217]
    p2_drop_inv = s[218]
    p2_sv_only_m = s[219]
    p2_ddb_res = s[220]
    p2_ddb_addr = s[221]
    p2_ddb_rip17 = s[222]
    p2_ddb_quad47 = s[223]
    p2_ddb_cyc3 = s[224]
    p2_ddb_align = s[225]
    p2_jtbl_nostatic = s[226]
    p2_ccw_rax = s[227]
    p2_ext_tg = s[228]
    p2_fxguard_const = s[229]
    p2_pred_copy_const = s[230]
    peep2_ok = (
        (
            (
                (
                    (
                        (
                            (
                                (
                                    (
                                        (
                                            (
                                                (
                                                    (
                                                        (
                                                            (
                                                                (
                                                                    (
                                                                        (
                                                                            (
                                                                                (
                                                                                    (
                                                                                        (
                                                                                            (
                                                                                                (
                                                                                                    (
                                                                                                        (
                                                                                                            (
                                                                                                                (
                                                                                                                    (
                                                                                                                        (
                                                                                                                            (
                                                                                                                                (
                                                                                                                                    (
                                                                                                                                        (
                                                                                                                                            (
                                                                                                                                                (
                                                                                                                                                    (
                                                                                                                                                        (
                                                                                                                                                            (
                                                                                                                                                                (
                                                                                                                                                                    (
                                                                                                                                                                        (
                                                                                                                                                                            (
                                                                                                                                                                                (
                                                                                                                                                                                    (
                                                                                                                                                                                        (
                                                                                                                                                                                            (
                                                                                                                                                                                                (
                                                                                                                                                                                                    (
                                                                                                                                                                                                        (
                                                                                                                                                                                                            (
                                                                                                                                                                                                                (
                                                                                                                                                                                                                    (
                                                                                                                                                                                                                        (
                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                xa_be_x64_ins_rbp_below_p([148, 8, 7, 5, 0, -16], -8)
                                                                                                                                                                                                                                                                                                                if (xa_be_x64_peep_fold_lea_load([14, 8, 5, -16], [148, 8, 7, 8, 0, 0]) is None)
                                                                                                                                                                                                                                                                                                                else None
                                                                                                                                                                                                                                                                                                            )
                                                                                                                                                                                                                                                                                                            if al_truthy(xa_be_x64_ir_has_exact_op_p(p2_sib_esc, [2, 0, 5, -16]))
                                                                                                                                                                                                                                                                                                            else None
                                                                                                                                                                                                                                                                                                        )
                                                                                                                                                                                                                                                                                                        if al_truthy(xa_be_x64_ir_has_exact_op_p(p2_ovl_st, [2, 0, 5, -16]))
                                                                                                                                                                                                                                                                                                        else None
                                                                                                                                                                                                                                                                                                    )
                                                                                                                                                                                                                                                                                                    if al_truthy(xa_be_x64_ir_has_exact_op_p(p2_sib_st, [2, 0, 5, -16]))
                                                                                                                                                                                                                                                                                                    else None
                                                                                                                                                                                                                                                                                                )
                                                                                                                                                                                                                                                                                                if al_truthy((
                                                                                                                                                                                                                                                                                                    lambda p2_setcc_mp:
                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                xa_be_x64_ir_has_exact_op_p(p2_setcc_mp, [6, "ge", 10])
                                                                                                                                                                                                                                                                                                                if al_truthy(xa_be_x64_ir_has_exact_op_p(p2_setcc_mp, [141, 8]))
                                                                                                                                                                                                                                                                                                                else None
                                                                                                                                                                                                                                                                                                            )
                                                                                                                                                                                                                                                                                                            if al_truthy(xa_be_x64_ir_has_exact_op_p(p2_setcc_mp, [140, "l", 8]))
                                                                                                                                                                                                                                                                                                            else None
                                                                                                                                                                                                                                                                                                        )
                                                                                                                                                                                                                                                                                                )(xa_be_x64_liveness_opt(
                                                                                                                                                                                                                                                                                                        [
                                                                                                                                                                                                                                                                                                            [0, "xfn_setcc_mp2"],
                                                                                                                                                                                                                                                                                                            [10, 9, 0],
                                                                                                                                                                                                                                                                                                            [5, "e", 10],
                                                                                                                                                                                                                                                                                                            [22, 7, 6],
                                                                                                                                                                                                                                                                                                            [140, "l", 8],
                                                                                                                                                                                                                                                                                                            [141, 8],
                                                                                                                                                                                                                                                                                                            [10, 8, 0],
                                                                                                                                                                                                                                                                                                            [6, "e", 10],
                                                                                                                                                                                                                                                                                                            [1, 0, 8],
                                                                                                                                                                                                                                                                                                            [21],
                                                                                                                                                                                                                                                                                                            [0, 10],
                                                                                                                                                                                                                                                                                                            [14, 0, 8, 5],
                                                                                                                                                                                                                                                                                                            [21]
                                                                                                                                                                                                                                                                                                        ]
                                                                                                                                                                                                                                                                                                    )))
                                                                                                                                                                                                                                                                                                else None
                                                                                                                                                                                                                                                                                            )
                                                                                                                                                                                                                                                                                            if al_truthy((
                                                                                                                                                                                                                                                                                                lambda mp:
                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                al_bool((not al_truthy(xa_be_x64_ir_has_op_p(mp, 10))))
                                                                                                                                                                                                                                                                                                                if al_truthy(xa_be_x64_ir_has_exact_op_p(mp, [6, "ge", 10]))
                                                                                                                                                                                                                                                                                                                else None
                                                                                                                                                                                                                                                                                                            )
                                                                                                                                                                                                                                                                                                            if al_truthy(xa_be_x64_ir_has_exact_op_p(mp, [141, 8]))
                                                                                                                                                                                                                                                                                                            else None
                                                                                                                                                                                                                                                                                                        )
                                                                                                                                                                                                                                                                                                        if al_truthy(xa_be_x64_ir_has_exact_op_p(mp, [140, "l", 8]))
                                                                                                                                                                                                                                                                                                        else None
                                                                                                                                                                                                                                                                                                    )
                                                                                                                                                                                                                                                                                            )(xa_be_x64_liveness_opt(
                                                                                                                                                                                                                                                                                                    [
                                                                                                                                                                                                                                                                                                        [0, "xfn_setcc_mp"],
                                                                                                                                                                                                                                                                                                        [22, 7, 6],
                                                                                                                                                                                                                                                                                                        [140, "l", 8],
                                                                                                                                                                                                                                                                                                        [141, 8],
                                                                                                                                                                                                                                                                                                        [10, 8, 0],
                                                                                                                                                                                                                                                                                                        [6, "e", 10],
                                                                                                                                                                                                                                                                                                        [1, 0, 8],
                                                                                                                                                                                                                                                                                                        [21],
                                                                                                                                                                                                                                                                                                        [0, 11],
                                                                                                                                                                                                                                                                                                        [4, 8, 3],
                                                                                                                                                                                                                                                                                                        [7, 10],
                                                                                                                                                                                                                                                                                                        [0, 10],
                                                                                                                                                                                                                                                                                                        [14, 0, 8, 5],
                                                                                                                                                                                                                                                                                                        [21]
                                                                                                                                                                                                                                                                                                    ]
                                                                                                                                                                                                                                                                                                )))
                                                                                                                                                                                                                                                                                            else None
                                                                                                                                                                                                                                                                                        )
                                                                                                                                                                                                                                                                                        if (not al_truthy(xa_be_x64_ir_has_op_p(p2_setcc_live, 10)))
                                                                                                                                                                                                                                                                                        else None
                                                                                                                                                                                                                                                                                    )
                                                                                                                                                                                                                                                                                    if al_truthy(xa_be_x64_ir_has_exact_op_p(p2_setcc_live, [4, 8, 0]))
                                                                                                                                                                                                                                                                                    else None
                                                                                                                                                                                                                                                                                )
                                                                                                                                                                                                                                                                                if al_truthy(xa_be_x64_ir_has_exact_op_p(p2_setcc_live, [4, 8, 1]))
                                                                                                                                                                                                                                                                                else None
                                                                                                                                                                                                                                                                            )
                                                                                                                                                                                                                                                                            if al_truthy(xa_be_x64_ir_has_exact_op_p(p2_setcc_live, [5, "ge", 10]))
                                                                                                                                                                                                                                                                            else None
                                                                                                                                                                                                                                                                        )
                                                                                                                                                                                                                                                                        if (not al_truthy(xa_be_x64_ir_has_op_p(p2_setcc_live, 141)))
                                                                                                                                                                                                                                                                        else None
                                                                                                                                                                                                                                                                    )
                                                                                                                                                                                                                                                                    if (not al_truthy(xa_be_x64_ir_has_op_p(p2_setcc_live, 140)))
                                                                                                                                                                                                                                                                    else None
                                                                                                                                                                                                                                                                )
                                                                                                                                                                                                                                                                if pairp(nth(0, p2_ripr_jit_ch))
                                                                                                                                                                                                                                                                else None
                                                                                                                                                                                                                                                            )
                                                                                                                                                                                                                                                            if pairp(nth(0, p2_ripr_jit_mv))
                                                                                                                                                                                                                                                            else None
                                                                                                                                                                                                                                                        )
                                                                                                                                                                                                                                                        if (not al_truthy(xa_be_x64_ir_has_exact_op_p(p2_ripr_chain11, [17, "ext_g", 11])))
                                                                                                                                                                                                                                                        else None
                                                                                                                                                                                                                                                    )
                                                                                                                                                                                                                                                    if (not al_truthy(xa_be_x64_ir_has_exact_op_p(p2_ripr_mv11, [17, "ext_g", 11])))
                                                                                                                                                                                                                                                    else None
                                                                                                                                                                                                                                                )
                                                                                                                                                                                                                                                if (not al_truthy(xa_be_x64_ir_has_op_p(p2_ripr_r11, 17)))
                                                                                                                                                                                                                                                else None
                                                                                                                                                                                                                                            )
                                                                                                                                                                                                                                            if al_truthy(xa_be_x64_ir_has_exact_op_p(p2_jmps, [1, 0, 1]))
                                                                                                                                                                                                                                            else None
                                                                                                                                                                                                                                        )
                                                                                                                                                                                                                                        if al_truthy(xa_be_x64_ir_has_exact_op_p(p2_boom5, [148, 0, 8, 8, 0, 0]))
                                                                                                                                                                                                                                        else None
                                                                                                                                                                                                                                    )
                                                                                                                                                                                                                                    if al_truthy(xa_be_x64_ir_has_exact_op_p(p2_dbl_lea, [148, 0, 8, 8, 0, 0]))
                                                                                                                                                                                                                                    else None
                                                                                                                                                                                                                                )
                                                                                                                                                                                                                                if al_truthy(xa_be_x64_ir_has_exact_op_p(p2_dbl_mov, [148, 0, 7, 7, 0, 0]))
                                                                                                                                                                                                                                else None
                                                                                                                                                                                                                            )
                                                                                                                                                                                                                            if al_truthy(xa_be_x64_ir_has_exact_op_p(p2_loop_ir, [1, 1, 7]))
                                                                                                                                                                                                                            else None
                                                                                                                                                                                                                        )
                                                                                                                                                                                                                        if al_truthy(xa_be_x64_ir_has_exact_op_p(p2_loop_ir, [10, 1, 0]))
                                                                                                                                                                                                                        else None
                                                                                                                                                                                                                    )
                                                                                                                                                                                                                    if (not al_truthy(xa_be_x64_ir_has_exact_op_p(p2_fwd_ir, [1, 1, 7])))
                                                                                                                                                                                                                    else None
                                                                                                                                                                                                                )
                                                                                                                                                                                                                if al_truthy(xa_be_x64_ir_has_exact_op_p(p2_fwd_ir, [10, 7, 7]))
                                                                                                                                                                                                                else None
                                                                                                                                                                                                            )
                                                                                                                                                                                                            if al_truthy(xa_be_x64_ir_has_exact_op_p(p2_lv, [163, 0, 0]))
                                                                                                                                                                                                            else None
                                                                                                                                                                                                        )
                                                                                                                                                                                                        if al_truthy(xa_be_x64_ir_has_exact_op_p(p2_lv, [14, 0, 7, 8]))
                                                                                                                                                                                                        else None
                                                                                                                                                                                                    )
                                                                                                                                                                                                    if al_truthy(xa_be_x64_ir_has_exact_op_p(p2_lv, [5, "b", 1]))
                                                                                                                                                                                                    else None
                                                                                                                                                                                                )
                                                                                                                                                                                                if (not al_truthy(xa_be_x64_ir_has_op_p(p2_lv, 140)))
                                                                                                                                                                                                else None
                                                                                                                                                                                            )
                                                                                                                                                                                            if (not al_truthy(xa_be_x64_ir_has_exact_op_p(p2_lv, [1, 8, 7])))
                                                                                                                                                                                            else None
                                                                                                                                                                                        )
                                                                                                                                                                                        if al_truthy(xa_be_x64_ir_has_exact_op_p(p2_lr, [44, 1, 2, 3, 8]))
                                                                                                                                                                                        else None
                                                                                                                                                                                    )
                                                                                                                                                                                    if al_truthy(xa_be_x64_ir_has_exact_op_p(p2_lr, [16, 0, "g_sym"]))
                                                                                                                                                                                    else None
                                                                                                                                                                                )
                                                                                                                                                                                if al_num_eq(xa_be_x64_ir_count_op(p2_dup_cmp, 10, 0), 1)
                                                                                                                                                                                else None
                                                                                                                                                                            )
                                                                                                                                                                            if al_truthy(xa_be_x64_ir_has_op_p(p2_ng, 61))
                                                                                                                                                                            else None
                                                                                                                                                                        )
                                                                                                                                                                        if (not al_truthy(xa_be_x64_ir_has_op_p(p2_sl, 34)))
                                                                                                                                                                        else None
                                                                                                                                                                    )
                                                                                                                                                                    if al_truthy(xa_be_x64_ir_has_op_p(p2_sl, 44))
                                                                                                                                                                    else None
                                                                                                                                                                )
                                                                                                                                                                if (not al_truthy(xa_be_x64_ir_has_op_p(p2_cs, 141)))
                                                                                                                                                                else None
                                                                                                                                                            )
                                                                                                                                                            if (not al_truthy(xa_be_x64_ir_has_op_p(p2_cs, 140)))
                                                                                                                                                            else None
                                                                                                                                                        )
                                                                                                                                                        if al_truthy(xa_be_x64_ir_has_op_p(p2_cs, 76))
                                                                                                                                                        else None
                                                                                                                                                    )
                                                                                                                                                    if (20 in p2_ext_tg)
                                                                                                                                                    else None
                                                                                                                                                )
                                                                                                                                                if (not (10 in p2_ext_tg))
                                                                                                                                                else None
                                                                                                                                            )
                                                                                                                                            if (not al_num_eq((nth(0, p2_ccw_rax) & 1), 0))
                                                                                                                                            else None
                                                                                                                                        )
                                                                                                                                        if (not (p2_ccw_rax is None))
                                                                                                                                        else None
                                                                                                                                    )
                                                                                                                                    if al_truthy(xa_be_x64_ir_has_exact_op_p(p2_jtbl_nostatic, [5, "e", 10]))
                                                                                                                                    else None
                                                                                                                                )
                                                                                                                                if al_truthy(xa_be_x64_ir_has_exact_op_p(p2_ddb_align, [0, 10]))
                                                                                                                                else None
                                                                                                                            )
                                                                                                                            if al_truthy(xa_be_x64_ir_has_exact_op_p(p2_ddb_align, [51]))
                                                                                                                            else None
                                                                                                                        )
                                                                                                                        if (not al_truthy(xa_be_x64_ir_has_exact_op_p(p2_ddb_align, [0, 99])))
                                                                                                                        else None
                                                                                                                    )
                                                                                                                    if al_truthy(xa_be_x64_ir_has_exact_op_p(p2_ddb_cyc3, [7, 30]))
                                                                                                                    else None
                                                                                                                )
                                                                                                                if al_truthy(xa_be_x64_ir_has_exact_op_p(p2_ddb_cyc3, [0, 30]))
                                                                                                                else None
                                                                                                            )
                                                                                                            if (not al_truthy(xa_be_x64_ir_has_exact_op_p(p2_ddb_cyc3, [0, 20])))
                                                                                                            else None
                                                                                                        )
                                                                                                        if (not al_truthy(xa_be_x64_ir_has_exact_op_p(p2_ddb_cyc3, [0, 10])))
                                                                                                        else None
                                                                                                    )
                                                                                                    if al_equal(xa_be_x64_drop_dead_blks(p2_ddb_quad47, None), p2_ddb_quad47)
                                                                                                    else None
                                                                                                )
                                                                                                if al_equal(xa_be_x64_drop_dead_blks(p2_ddb_rip17, None), p2_ddb_rip17)
                                                                                                else None
                                                                                            )
                                                                                            if al_equal(xa_be_x64_drop_dead_blks(p2_ddb_addr, None), p2_ddb_addr)
                                                                                            else None
                                                                                        )
                                                                                        if (not al_truthy(xa_be_x64_ir_has_exact_op_p(p2_ddb_res, [0, 99])))
                                                                                        else None
                                                                                    )
                                                                                    if al_truthy(xa_be_x64_sw_fc_callee_ok_p("rt_b_vec_ref", p2_sv_only_m, None))
                                                                                    else None
                                                                                )
                                                                                if (not al_truthy(xa_be_x64_sw_fc_callee_ok_p("rt_cmp", p2_sv_only_m, True)))
                                                                                else None
                                                                            )
                                                                            if al_truthy(xa_be_x64_sw_fc_callee_ok_p("xfn_mv", p2_sv_only_m, True))
                                                                            else None
                                                                        )
                                                                        if (not al_truthy(xa_be_x64_sw_fc_callee_ok_p("xfn_mv", p2_sv_only_m, None)))
                                                                        else None
                                                                    )
                                                                    if al_truthy(xa_be_x64_sw_fc_callee_ok_p("xfn_sv", p2_sv_only_m, None))
                                                                    else None
                                                                )
                                                                if (not al_truthy(xa_be_x64_ir_has_exact_op_p(p2_drop_inv, [163, 0, 0])))
                                                                else None
                                                            )
                                                            if (not al_truthy(xa_be_x64_ir_has_exact_op_p(p2_drop_inv, [4, 0, 0])))
                                                            else None
                                                        )
                                                        if al_truthy(xa_be_x64_ir_has_exact_op_p(p2_drop_inv, [1, 0, 7]))
                                                        else None
                                                    )
                                                    if al_truthy(xa_be_x64_ir_has_exact_op_p(p2_ripr_peep11, [1, 0, 11]))
                                                    else None
                                                )
                                                if (p2_sw_drop_et is None)
                                                else None
                                            )
                                            if al_truthy(xa_be_x64_ir_has_exact_op_p(p2_mv_tcst, [150, 224, 0]))
                                            else None
                                        )
                                        if (not al_truthy(xa_be_x64_ir_has_exact_op_p(p2_pred_copy_const, [4, 14, 7])))
                                        else None
                                    )
                                    if (not al_truthy(xa_be_x64_ir_has_exact_op_p(p2_pred_copy_const, [4, 15, 7])))
                                    else None
                                )
                                if al_truthy(xa_be_x64_ir_has_exact_op_p(p2_pred_copy_const, [1, 15, 3]))
                                else None
                            )
                            if al_truthy(xa_be_x64_ir_has_exact_op_p(p2_pred_copy_const, [1, 14, 0]))
                            else None
                        )
                        if al_truthy(xa_be_x64_ir_has_exact_op_p(p2_pred_copy_const, [1, 15, 0]))
                        else None
                    )
                    if (not al_truthy(xa_be_x64_ir_has_exact_op_p(p2_fxguard_const, [4, 1, 7])))
                    else None
                )
                if al_truthy(xa_be_x64_ir_has_exact_op_p(p2_fxguard_const, [1, 1, 2]))
                else None
            )
            if (not al_truthy(xa_air_err_p(p2_res)))
            else None
        )
        if (not (p2_mod is None))
        else None
    )
    return xa_be_x64_selftest_c18([
        _jtbl_mask_check,
        abi_vec,
        abi_cons,
        abi_fxadd,
        abi_vsum,
        abi_auw,
        abi_self,
        abi_unk,
        abi_schk,
        abi_srstr,
        abi_srsym,
        abi_mgsr,
        abi_sreq,
        abi_nump,
        abi_v2i,
        abi_i2v,
        abi_fbox,
        abi_rst,
        abi_rsp,
        abi_rdl,
        abi_rmb,
        abi_par,
        abi_fut,
        abi_frc,
        abi_spw,
        abi_snd,
        abi_rcv,
        abi_rtm,
        abi_mon,
        abi_pmp,
        abi_pmv,
        abi_pfd,
        abi_hmc,
        hijack_fm,
        abi_ok,
        air_src,
        pr,
        parsed_ok,
        mod_ir,
        fn_lbl_map,
        cmod0,
        res_full,
        res_fast,
        full_ok,
        fast_ok,
        m3_ir,
        arith_ir,
        simd_ir,
        leaf_ir,
        self_gc_ir,
        m3_checks,
        peep_ok,
        vb_src,
        vb_pr,
        vb_res,
        vb_ok,
        cs_src,
        cs_pr,
        cs_fn0,
        cs_blk0,
        cs_insts,
        cs_fn1,
        cs_res_full,
        cs_res_fast,
        cs_ok,
        par_cmod,
        par_lbl_ok,
        neg_chk,
        neg_ok,
        h2_src,
        h2_pr,
        h2_opt,
        h2_res,
        h2_ok,
        self_counted_ok,
        priv_src,
        priv_pr,
        priv_mod,
        priv_nopriv_err,
        priv_res_full,
        priv_res_fast,
        priv_ir_full,
        priv_ir_fast,
        priv_ok,
        m4b_sys_ok,
        m4b_src,
        m4b_pr,
        m4b_mod,
        m4b_res,
        m4b_irs,
        m4b_al_ir,
        m4b_fl_ir,
        m4b_sy_ir,
        m4b_ok,
        sh_fr,
        sh_vm,
        sh_lm,
        sh_ir,
        sh_ok,
        lim_ok,
        sx_vm,
        sx_lm,
        sx_l64,
        sx_l32,
        sx_l8,
        sx_s64,
        sx_s32,
        sx_s8,
        sx_rbp,
        sx_r13,
        sx_rsp,
        sx_r12,
        sx_d16,
        sx_sd16,
        sx_ok,
        r3_nogc_ok,
        r3_src,
        r3_pr,
        r3_mod,
        r3_fn_map,
        r3_res,
        r3_irs,
        r3_clz_ir,
        r3_sel_ir,
        r3_load_ir,
        r3_bsw_ir,
        r3_mem_ir,
        sel_vm,
        sel_lm_c,
        sel_c_alias,
        sel_t_alias,
        sel_f_alias,
        sel_str_c,
        clz_alias,
        r3_ok,
        r4e_src,
        r4e_pr,
        r4e_mod,
        r4e_res,
        r4e_irs,
        r4e_mcp_ir,
        r4e_clo_ir,
        r4e_ok,
        abi_f64str,
        r5_src,
        r5_pr,
        r5_mod,
        r5_res,
        r5_irs,
        r5_ops_ir,
        r5_f64_ir,
        r5_cr_ir,
        tc_auw_idx,
        tc_mvc_idx,
        tc_mvm_idx,
        wb_only_pr,
        wb_only_refs,
        r5_cmp0,
        r5_ok,
        bj_pr,
        bj_mod,
        bj_fmap,
        bj_res,
        bj_ir,
        bi_and_ok,
        bi_bj_ok,
        fl_peep,
        live_flags,
        zero_live,
        jump_dead,
        zero_jump,
        zero_dead,
        removed_sink,
        zero_through_o2,
        test_after_nop,
        test_through_o2,
        test_o2_tail,
        lea_copy,
        lea_live,
        p_inv,
        p_dmv,
        p_add,
        sx_sp_vm,
        sx_sp_lm,
        sx_sp_fr,
        sx_sp_st,
        sx_sp_ld,
        adv_ok,
        p2_src,
        p2_pr,
        p2_mod,
        p2_res,
        p2_irs,
        p2_cs,
        p2_sl,
        p2_ng,
        p2_dup_cmp,
        p2_lr,
        p2_lv,
        p2_fwd_ir,
        p2_loop_ir,
        p2_dbl_mov,
        p2_dbl_lea,
        p2_boom5,
        p2_jmps,
        p2_ripr_r11,
        p2_ripr_mv11,
        p2_ripr_chain11,
        p2_ripr_jc,
        p2_ripr_jit_mv,
        p2_ripr_jit_ch,
        p2_setcc_live,
        p2_sib_st,
        p2_ovl_st,
        p2_sib_esc,
        p2_mv_tcst,
        p2_sw_drop_et,
        p2_ripr_peep11,
        p2_drop_inv,
        p2_sv_only_m,
        p2_ddb_res,
        p2_ddb_addr,
        p2_ddb_rip17,
        p2_ddb_quad47,
        p2_ddb_cyc3,
        p2_ddb_align,
        p2_jtbl_nostatic,
        p2_ccw_rax,
        p2_ext_tg,
        p2_fxguard_const,
        peep2_ok
    ])

# Continuation #17 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks.
def xa_be_x64_selftest_c18(s):
    _jtbl_mask_check = s[0]
    abi_vec = s[1]
    abi_cons = s[2]
    abi_fxadd = s[3]
    abi_vsum = s[4]
    abi_auw = s[5]
    abi_self = s[6]
    abi_unk = s[7]
    abi_schk = s[8]
    abi_srstr = s[9]
    abi_srsym = s[10]
    abi_mgsr = s[11]
    abi_sreq = s[12]
    abi_nump = s[13]
    abi_v2i = s[14]
    abi_i2v = s[15]
    abi_fbox = s[16]
    abi_rst = s[17]
    abi_rsp = s[18]
    abi_rdl = s[19]
    abi_rmb = s[20]
    abi_par = s[21]
    abi_fut = s[22]
    abi_frc = s[23]
    abi_spw = s[24]
    abi_snd = s[25]
    abi_rcv = s[26]
    abi_rtm = s[27]
    abi_mon = s[28]
    abi_pmp = s[29]
    abi_pmv = s[30]
    abi_pfd = s[31]
    abi_hmc = s[32]
    hijack_fm = s[33]
    abi_ok = s[34]
    air_src = s[35]
    pr = s[36]
    parsed_ok = s[37]
    mod_ir = s[38]
    fn_lbl_map = s[39]
    cmod0 = s[40]
    res_full = s[41]
    res_fast = s[42]
    full_ok = s[43]
    fast_ok = s[44]
    m3_ir = s[45]
    arith_ir = s[46]
    simd_ir = s[47]
    leaf_ir = s[48]
    self_gc_ir = s[49]
    m3_checks = s[50]
    peep_ok = s[51]
    vb_src = s[52]
    vb_pr = s[53]
    vb_res = s[54]
    vb_ok = s[55]
    cs_src = s[56]
    cs_pr = s[57]
    cs_fn0 = s[58]
    cs_blk0 = s[59]
    cs_insts = s[60]
    cs_fn1 = s[61]
    cs_res_full = s[62]
    cs_res_fast = s[63]
    cs_ok = s[64]
    par_cmod = s[65]
    par_lbl_ok = s[66]
    neg_chk = s[67]
    neg_ok = s[68]
    h2_src = s[69]
    h2_pr = s[70]
    h2_opt = s[71]
    h2_res = s[72]
    h2_ok = s[73]
    self_counted_ok = s[74]
    priv_src = s[75]
    priv_pr = s[76]
    priv_mod = s[77]
    priv_nopriv_err = s[78]
    priv_res_full = s[79]
    priv_res_fast = s[80]
    priv_ir_full = s[81]
    priv_ir_fast = s[82]
    priv_ok = s[83]
    m4b_sys_ok = s[84]
    m4b_src = s[85]
    m4b_pr = s[86]
    m4b_mod = s[87]
    m4b_res = s[88]
    m4b_irs = s[89]
    m4b_al_ir = s[90]
    m4b_fl_ir = s[91]
    m4b_sy_ir = s[92]
    m4b_ok = s[93]
    sh_fr = s[94]
    sh_vm = s[95]
    sh_lm = s[96]
    sh_ir = s[97]
    sh_ok = s[98]
    lim_ok = s[99]
    sx_vm = s[100]
    sx_lm = s[101]
    sx_l64 = s[102]
    sx_l32 = s[103]
    sx_l8 = s[104]
    sx_s64 = s[105]
    sx_s32 = s[106]
    sx_s8 = s[107]
    sx_rbp = s[108]
    sx_r13 = s[109]
    sx_rsp = s[110]
    sx_r12 = s[111]
    sx_d16 = s[112]
    sx_sd16 = s[113]
    sx_ok = s[114]
    r3_nogc_ok = s[115]
    r3_src = s[116]
    r3_pr = s[117]
    r3_mod = s[118]
    r3_fn_map = s[119]
    r3_res = s[120]
    r3_irs = s[121]
    r3_clz_ir = s[122]
    r3_sel_ir = s[123]
    r3_load_ir = s[124]
    r3_bsw_ir = s[125]
    r3_mem_ir = s[126]
    sel_vm = s[127]
    sel_lm_c = s[128]
    sel_c_alias = s[129]
    sel_t_alias = s[130]
    sel_f_alias = s[131]
    sel_str_c = s[132]
    clz_alias = s[133]
    r3_ok = s[134]
    r4e_src = s[135]
    r4e_pr = s[136]
    r4e_mod = s[137]
    r4e_res = s[138]
    r4e_irs = s[139]
    r4e_mcp_ir = s[140]
    r4e_clo_ir = s[141]
    r4e_ok = s[142]
    abi_f64str = s[143]
    r5_src = s[144]
    r5_pr = s[145]
    r5_mod = s[146]
    r5_res = s[147]
    r5_irs = s[148]
    r5_ops_ir = s[149]
    r5_f64_ir = s[150]
    r5_cr_ir = s[151]
    tc_auw_idx = s[152]
    tc_mvc_idx = s[153]
    tc_mvm_idx = s[154]
    wb_only_pr = s[155]
    wb_only_refs = s[156]
    r5_cmp0 = s[157]
    r5_ok = s[158]
    bj_pr = s[159]
    bj_mod = s[160]
    bj_fmap = s[161]
    bj_res = s[162]
    bj_ir = s[163]
    bi_and_ok = s[164]
    bi_bj_ok = s[165]
    fl_peep = s[166]
    live_flags = s[167]
    zero_live = s[168]
    jump_dead = s[169]
    zero_jump = s[170]
    zero_dead = s[171]
    removed_sink = s[172]
    zero_through_o2 = s[173]
    test_after_nop = s[174]
    test_through_o2 = s[175]
    test_o2_tail = s[176]
    lea_copy = s[177]
    lea_live = s[178]
    p_inv = s[179]
    p_dmv = s[180]
    p_add = s[181]
    sx_sp_vm = s[182]
    sx_sp_lm = s[183]
    sx_sp_fr = s[184]
    sx_sp_st = s[185]
    sx_sp_ld = s[186]
    adv_ok = s[187]
    p2_src = s[188]
    p2_pr = s[189]
    p2_mod = s[190]
    p2_res = s[191]
    p2_irs = s[192]
    p2_cs = s[193]
    p2_sl = s[194]
    p2_ng = s[195]
    p2_dup_cmp = s[196]
    p2_lr = s[197]
    p2_lv = s[198]
    p2_fwd_ir = s[199]
    p2_loop_ir = s[200]
    p2_dbl_mov = s[201]
    p2_dbl_lea = s[202]
    p2_boom5 = s[203]
    p2_jmps = s[204]
    p2_ripr_r11 = s[205]
    p2_ripr_mv11 = s[206]
    p2_ripr_chain11 = s[207]
    p2_ripr_jc = s[208]
    p2_ripr_jit_mv = s[209]
    p2_ripr_jit_ch = s[210]
    p2_setcc_live = s[211]
    p2_sib_st = s[212]
    p2_ovl_st = s[213]
    p2_sib_esc = s[214]
    p2_mv_tcst = s[215]
    p2_sw_drop_et = s[216]
    p2_ripr_peep11 = s[217]
    p2_drop_inv = s[218]
    p2_sv_only_m = s[219]
    p2_ddb_res = s[220]
    p2_ddb_addr = s[221]
    p2_ddb_rip17 = s[222]
    p2_ddb_quad47 = s[223]
    p2_ddb_cyc3 = s[224]
    p2_ddb_align = s[225]
    p2_jtbl_nostatic = s[226]
    p2_ccw_rax = s[227]
    p2_ext_tg = s[228]
    p2_fxguard_const = s[229]
    peep2_ok = s[230]
    r2_st = xa_be_x64_r2_selftest()
    r2_ok = al_eq(r2_st, True)
    cg3_st = xa_be_x64_cg3_selftest()
    cg3_ok = al_eq(cg3_st, True)
    lep_st = xa_be_x64_load_extra_params(True, None, sx_sp_fr, [None, None, cmod0])
    lep_ok = xa_be_x64_ir_has_exact_op_p(nth(0, lep_st), [150, 200, 0])
    raw_ok = (
        (xa_be_x64_bclo_align_ok_p() if al_truthy(xa_be_x64_raw_str_align_ok_p(24)) else None)
        if al_truthy(lep_ok)
        else None
    )
    jit_res = xa_be_x64_jit_selftest(cmod0)
    jit_ok = al_eq(jit_res, True)
    simd_st = xa_be_x64_simd_selftest()
    simd_ok = al_eq(simd_st, True)
    sg_st = xa_be_x64_guard_selftest(cmod0)
    sg_ok = al_eq(sg_st, True)
    ss_st = xa_be_x64_steady_selftest(cmod0)
    ss_ok = al_eq(ss_st, True)
    all_ok = (
        (
            (
                (
                    (
                        (
                            (
                                (
                                    (
                                        (
                                            (
                                                (
                                                    (
                                                        (
                                                            (
                                                                (
                                                                    (
                                                                        (
                                                                            (
                                                                                (
                                                                                    (
                                                                                        (
                                                                                            (
                                                                                                (
                                                                                                    (
                                                                                                        (
                                                                                                            ((ss_ok if al_truthy(sg_ok) else None) if al_truthy(simd_ok) else None)
                                                                                                            if al_truthy(jit_ok)
                                                                                                            else None
                                                                                                        )
                                                                                                        if al_truthy(raw_ok)
                                                                                                        else None
                                                                                                    )
                                                                                                    if al_truthy(cg3_ok)
                                                                                                    else None
                                                                                                )
                                                                                                if al_truthy(r2_ok)
                                                                                                else None
                                                                                            )
                                                                                            if al_truthy(peep2_ok)
                                                                                            else None
                                                                                        )
                                                                                        if al_truthy(adv_ok)
                                                                                        else None
                                                                                    )
                                                                                    if al_truthy(r5_ok)
                                                                                    else None
                                                                                )
                                                                                if al_truthy(r4e_ok)
                                                                                else None
                                                                            )
                                                                            if al_truthy(r3_ok)
                                                                            else None
                                                                        )
                                                                        if al_truthy(sx_ok)
                                                                        else None
                                                                    )
                                                                    if al_truthy(lim_ok)
                                                                    else None
                                                                )
                                                                if al_truthy(sh_ok)
                                                                else None
                                                            )
                                                            if al_truthy(m4b_ok)
                                                            else None
                                                        )
                                                        if al_truthy(priv_ok)
                                                        else None
                                                    )
                                                    if al_truthy(self_counted_ok)
                                                    else None
                                                )
                                                if al_truthy(h2_ok)
                                                else None
                                            )
                                            if al_truthy(neg_ok)
                                            else None
                                        )
                                        if al_truthy(par_lbl_ok)
                                        else None
                                    )
                                    if al_truthy(cs_ok)
                                    else None
                                )
                                if al_truthy(vb_ok)
                                else None
                            )
                            if al_truthy(peep_ok)
                            else None
                        )
                        if al_truthy(m3_checks)
                        else None
                    )
                    if al_truthy(fast_ok)
                    else None
                )
                if al_truthy(full_ok)
                else None
            )
            if al_truthy(parsed_ok)
            else None
        )
        if al_truthy(abi_ok)
        else None
    )
    return xa_be_x64_selftest_c19([
        _jtbl_mask_check,
        abi_vec,
        abi_cons,
        abi_fxadd,
        abi_vsum,
        abi_auw,
        abi_self,
        abi_unk,
        abi_schk,
        abi_srstr,
        abi_srsym,
        abi_mgsr,
        abi_sreq,
        abi_nump,
        abi_v2i,
        abi_i2v,
        abi_fbox,
        abi_rst,
        abi_rsp,
        abi_rdl,
        abi_rmb,
        abi_par,
        abi_fut,
        abi_frc,
        abi_spw,
        abi_snd,
        abi_rcv,
        abi_rtm,
        abi_mon,
        abi_pmp,
        abi_pmv,
        abi_pfd,
        abi_hmc,
        hijack_fm,
        abi_ok,
        air_src,
        pr,
        parsed_ok,
        mod_ir,
        fn_lbl_map,
        cmod0,
        res_full,
        res_fast,
        full_ok,
        fast_ok,
        m3_ir,
        arith_ir,
        simd_ir,
        leaf_ir,
        self_gc_ir,
        m3_checks,
        peep_ok,
        vb_src,
        vb_pr,
        vb_res,
        vb_ok,
        cs_src,
        cs_pr,
        cs_fn0,
        cs_blk0,
        cs_insts,
        cs_fn1,
        cs_res_full,
        cs_res_fast,
        cs_ok,
        par_cmod,
        par_lbl_ok,
        neg_chk,
        neg_ok,
        h2_src,
        h2_pr,
        h2_opt,
        h2_res,
        h2_ok,
        self_counted_ok,
        priv_src,
        priv_pr,
        priv_mod,
        priv_nopriv_err,
        priv_res_full,
        priv_res_fast,
        priv_ir_full,
        priv_ir_fast,
        priv_ok,
        m4b_sys_ok,
        m4b_src,
        m4b_pr,
        m4b_mod,
        m4b_res,
        m4b_irs,
        m4b_al_ir,
        m4b_fl_ir,
        m4b_sy_ir,
        m4b_ok,
        sh_fr,
        sh_vm,
        sh_lm,
        sh_ir,
        sh_ok,
        lim_ok,
        sx_vm,
        sx_lm,
        sx_l64,
        sx_l32,
        sx_l8,
        sx_s64,
        sx_s32,
        sx_s8,
        sx_rbp,
        sx_r13,
        sx_rsp,
        sx_r12,
        sx_d16,
        sx_sd16,
        sx_ok,
        r3_nogc_ok,
        r3_src,
        r3_pr,
        r3_mod,
        r3_fn_map,
        r3_res,
        r3_irs,
        r3_clz_ir,
        r3_sel_ir,
        r3_load_ir,
        r3_bsw_ir,
        r3_mem_ir,
        sel_vm,
        sel_lm_c,
        sel_c_alias,
        sel_t_alias,
        sel_f_alias,
        sel_str_c,
        clz_alias,
        r3_ok,
        r4e_src,
        r4e_pr,
        r4e_mod,
        r4e_res,
        r4e_irs,
        r4e_mcp_ir,
        r4e_clo_ir,
        r4e_ok,
        abi_f64str,
        r5_src,
        r5_pr,
        r5_mod,
        r5_res,
        r5_irs,
        r5_ops_ir,
        r5_f64_ir,
        r5_cr_ir,
        tc_auw_idx,
        tc_mvc_idx,
        tc_mvm_idx,
        wb_only_pr,
        wb_only_refs,
        r5_cmp0,
        r5_ok,
        bj_pr,
        bj_mod,
        bj_fmap,
        bj_res,
        bj_ir,
        bi_and_ok,
        bi_bj_ok,
        fl_peep,
        live_flags,
        zero_live,
        jump_dead,
        zero_jump,
        zero_dead,
        removed_sink,
        zero_through_o2,
        test_after_nop,
        test_through_o2,
        test_o2_tail,
        lea_copy,
        lea_live,
        p_inv,
        p_dmv,
        p_add,
        sx_sp_vm,
        sx_sp_lm,
        sx_sp_fr,
        sx_sp_st,
        sx_sp_ld,
        adv_ok,
        p2_src,
        p2_pr,
        p2_mod,
        p2_res,
        p2_irs,
        p2_cs,
        p2_sl,
        p2_ng,
        p2_dup_cmp,
        p2_lr,
        p2_lv,
        p2_fwd_ir,
        p2_loop_ir,
        p2_dbl_mov,
        p2_dbl_lea,
        p2_boom5,
        p2_jmps,
        p2_ripr_r11,
        p2_ripr_mv11,
        p2_ripr_chain11,
        p2_ripr_jc,
        p2_ripr_jit_mv,
        p2_ripr_jit_ch,
        p2_setcc_live,
        p2_sib_st,
        p2_ovl_st,
        p2_sib_esc,
        p2_mv_tcst,
        p2_sw_drop_et,
        p2_ripr_peep11,
        p2_drop_inv,
        p2_sv_only_m,
        p2_ddb_res,
        p2_ddb_addr,
        p2_ddb_rip17,
        p2_ddb_quad47,
        p2_ddb_cyc3,
        p2_ddb_align,
        p2_jtbl_nostatic,
        p2_ccw_rax,
        p2_ext_tg,
        p2_fxguard_const,
        peep2_ok,
        r2_st,
        r2_ok,
        cg3_st,
        cg3_ok,
        lep_st,
        lep_ok,
        raw_ok,
        jit_res,
        jit_ok,
        simd_st,
        simd_ok,
        sg_st,
        sg_ok,
        ss_st,
        ss_ok,
        all_ok
    ])

# Final continuation of `xa-be-x64-selftest`: unpacks the full state vec and returns the combined check report.
def xa_be_x64_selftest_c19(s):
    _jtbl_mask_check = s[0]
    abi_vec = s[1]
    abi_cons = s[2]
    abi_fxadd = s[3]
    abi_vsum = s[4]
    abi_auw = s[5]
    abi_self = s[6]
    abi_unk = s[7]
    abi_schk = s[8]
    abi_srstr = s[9]
    abi_srsym = s[10]
    abi_mgsr = s[11]
    abi_sreq = s[12]
    abi_nump = s[13]
    abi_v2i = s[14]
    abi_i2v = s[15]
    abi_fbox = s[16]
    abi_rst = s[17]
    abi_rsp = s[18]
    abi_rdl = s[19]
    abi_rmb = s[20]
    abi_par = s[21]
    abi_fut = s[22]
    abi_frc = s[23]
    abi_spw = s[24]
    abi_snd = s[25]
    abi_rcv = s[26]
    abi_rtm = s[27]
    abi_mon = s[28]
    abi_pmp = s[29]
    abi_pmv = s[30]
    abi_pfd = s[31]
    abi_hmc = s[32]
    hijack_fm = s[33]
    abi_ok = s[34]
    air_src = s[35]
    pr = s[36]
    parsed_ok = s[37]
    mod_ir = s[38]
    fn_lbl_map = s[39]
    cmod0 = s[40]
    res_full = s[41]
    res_fast = s[42]
    full_ok = s[43]
    fast_ok = s[44]
    m3_ir = s[45]
    arith_ir = s[46]
    simd_ir = s[47]
    leaf_ir = s[48]
    self_gc_ir = s[49]
    m3_checks = s[50]
    peep_ok = s[51]
    vb_src = s[52]
    vb_pr = s[53]
    vb_res = s[54]
    vb_ok = s[55]
    cs_src = s[56]
    cs_pr = s[57]
    cs_fn0 = s[58]
    cs_blk0 = s[59]
    cs_insts = s[60]
    cs_fn1 = s[61]
    cs_res_full = s[62]
    cs_res_fast = s[63]
    cs_ok = s[64]
    par_cmod = s[65]
    par_lbl_ok = s[66]
    neg_chk = s[67]
    neg_ok = s[68]
    h2_src = s[69]
    h2_pr = s[70]
    h2_opt = s[71]
    h2_res = s[72]
    h2_ok = s[73]
    self_counted_ok = s[74]
    priv_src = s[75]
    priv_pr = s[76]
    priv_mod = s[77]
    priv_nopriv_err = s[78]
    priv_res_full = s[79]
    priv_res_fast = s[80]
    priv_ir_full = s[81]
    priv_ir_fast = s[82]
    priv_ok = s[83]
    m4b_sys_ok = s[84]
    m4b_src = s[85]
    m4b_pr = s[86]
    m4b_mod = s[87]
    m4b_res = s[88]
    m4b_irs = s[89]
    m4b_al_ir = s[90]
    m4b_fl_ir = s[91]
    m4b_sy_ir = s[92]
    m4b_ok = s[93]
    sh_fr = s[94]
    sh_vm = s[95]
    sh_lm = s[96]
    sh_ir = s[97]
    sh_ok = s[98]
    lim_ok = s[99]
    sx_vm = s[100]
    sx_lm = s[101]
    sx_l64 = s[102]
    sx_l32 = s[103]
    sx_l8 = s[104]
    sx_s64 = s[105]
    sx_s32 = s[106]
    sx_s8 = s[107]
    sx_rbp = s[108]
    sx_r13 = s[109]
    sx_rsp = s[110]
    sx_r12 = s[111]
    sx_d16 = s[112]
    sx_sd16 = s[113]
    sx_ok = s[114]
    r3_nogc_ok = s[115]
    r3_src = s[116]
    r3_pr = s[117]
    r3_mod = s[118]
    r3_fn_map = s[119]
    r3_res = s[120]
    r3_irs = s[121]
    r3_clz_ir = s[122]
    r3_sel_ir = s[123]
    r3_load_ir = s[124]
    r3_bsw_ir = s[125]
    r3_mem_ir = s[126]
    sel_vm = s[127]
    sel_lm_c = s[128]
    sel_c_alias = s[129]
    sel_t_alias = s[130]
    sel_f_alias = s[131]
    sel_str_c = s[132]
    clz_alias = s[133]
    r3_ok = s[134]
    r4e_src = s[135]
    r4e_pr = s[136]
    r4e_mod = s[137]
    r4e_res = s[138]
    r4e_irs = s[139]
    r4e_mcp_ir = s[140]
    r4e_clo_ir = s[141]
    r4e_ok = s[142]
    abi_f64str = s[143]
    r5_src = s[144]
    r5_pr = s[145]
    r5_mod = s[146]
    r5_res = s[147]
    r5_irs = s[148]
    r5_ops_ir = s[149]
    r5_f64_ir = s[150]
    r5_cr_ir = s[151]
    tc_auw_idx = s[152]
    tc_mvc_idx = s[153]
    tc_mvm_idx = s[154]
    wb_only_pr = s[155]
    wb_only_refs = s[156]
    r5_cmp0 = s[157]
    r5_ok = s[158]
    bj_pr = s[159]
    bj_mod = s[160]
    bj_fmap = s[161]
    bj_res = s[162]
    bj_ir = s[163]
    bi_and_ok = s[164]
    bi_bj_ok = s[165]
    fl_peep = s[166]
    live_flags = s[167]
    zero_live = s[168]
    jump_dead = s[169]
    zero_jump = s[170]
    zero_dead = s[171]
    removed_sink = s[172]
    zero_through_o2 = s[173]
    test_after_nop = s[174]
    test_through_o2 = s[175]
    test_o2_tail = s[176]
    lea_copy = s[177]
    lea_live = s[178]
    p_inv = s[179]
    p_dmv = s[180]
    p_add = s[181]
    sx_sp_vm = s[182]
    sx_sp_lm = s[183]
    sx_sp_fr = s[184]
    sx_sp_st = s[185]
    sx_sp_ld = s[186]
    adv_ok = s[187]
    p2_src = s[188]
    p2_pr = s[189]
    p2_mod = s[190]
    p2_res = s[191]
    p2_irs = s[192]
    p2_cs = s[193]
    p2_sl = s[194]
    p2_ng = s[195]
    p2_dup_cmp = s[196]
    p2_lr = s[197]
    p2_lv = s[198]
    p2_fwd_ir = s[199]
    p2_loop_ir = s[200]
    p2_dbl_mov = s[201]
    p2_dbl_lea = s[202]
    p2_boom5 = s[203]
    p2_jmps = s[204]
    p2_ripr_r11 = s[205]
    p2_ripr_mv11 = s[206]
    p2_ripr_chain11 = s[207]
    p2_ripr_jc = s[208]
    p2_ripr_jit_mv = s[209]
    p2_ripr_jit_ch = s[210]
    p2_setcc_live = s[211]
    p2_sib_st = s[212]
    p2_ovl_st = s[213]
    p2_sib_esc = s[214]
    p2_mv_tcst = s[215]
    p2_sw_drop_et = s[216]
    p2_ripr_peep11 = s[217]
    p2_drop_inv = s[218]
    p2_sv_only_m = s[219]
    p2_ddb_res = s[220]
    p2_ddb_addr = s[221]
    p2_ddb_rip17 = s[222]
    p2_ddb_quad47 = s[223]
    p2_ddb_cyc3 = s[224]
    p2_ddb_align = s[225]
    p2_jtbl_nostatic = s[226]
    p2_ccw_rax = s[227]
    p2_ext_tg = s[228]
    p2_fxguard_const = s[229]
    peep2_ok = s[230]
    r2_st = s[231]
    r2_ok = s[232]
    cg3_st = s[233]
    cg3_ok = s[234]
    lep_st = s[235]
    lep_ok = s[236]
    raw_ok = s[237]
    jit_res = s[238]
    jit_ok = s[239]
    simd_st = s[240]
    simd_ok = s[241]
    sg_st = s[242]
    sg_ok = s[243]
    ss_st = s[244]
    ss_ok = s[245]
    all_ok = s[246]
    if al_truthy(all_ok):
        return xa_air_ok(
            [
                sym("abi"),
                abi_ok,
                sym("full"),
                full_ok,
                sym("fast"),
                fast_ok,
                sym("m3"),
                m3_checks,
                sym("peephole"),
                peep_ok,
                sym("val-bits"),
                vb_ok,
                sym("clo-self"),
                cs_ok,
                sym("par-lbl"),
                par_lbl_ok,
                sym("neg-caught"),
                neg_ok,
                sym("h2-big-shift"),
                h2_ok,
                sym("priv"),
                priv_ok,
                sym("m4b"),
                m4b_ok,
                sym("shift-clobber"),
                sh_ok,
                sym("limits"),
                lim_ok,
                sym("sib-loadx-storex"),
                sx_ok,
                sym("r3"),
                r3_ok,
                sym("r4e"),
                r4e_ok,
                sym("r5"),
                r5_ok,
                sym("peep2"),
                peep2_ok,
                sym("r2"),
                r2_ok,
                sym("cg3"),
                cg3_ok,
                sym("raw-data"),
                raw_ok,
                sym("jit"),
                jit_ok,
                sym("simd"),
                simd_ok,
                sym("stack-guard"),
                sg_ok,
                sym("steady"),
                ss_ok,
                sym("n-funcs"),
                (xa_list_len(nth(0, tail(res_full))) if al_truthy(full_ok) else 0)
            ]
        )
    else:
        return xa_air_err(
            [
                sym("abi"),
                abi_ok,
                sym("parsed"),
                (True if al_truthy(parsed_ok) else tail(pr)),
                sym("full"),
                (tail(res_full) if al_truthy(xa_air_err_p(res_full)) else full_ok),
                sym("fast"),
                (tail(res_fast) if al_truthy(xa_air_err_p(res_fast)) else fast_ok),
                sym("m3"),
                m3_checks,
                sym("peephole"),
                peep_ok,
                sym("val-bits"),
                (tail(vb_res) if al_truthy(xa_air_err_p(vb_res)) else vb_ok),
                sym("clo-self"),
                (tail(cs_res_full) if al_truthy(xa_air_err_p(cs_res_full)) else cs_ok),
                sym("par-lbl"),
                par_lbl_ok,
                sym("neg-caught"),
                neg_ok,
                sym("h2-big-shift"),
                (tail(h2_res) if al_truthy(xa_air_err_p(h2_res)) else h2_ok),
                sym("priv"),
                (tail(priv_res_full) if al_truthy(xa_air_err_p(priv_res_full)) else priv_ok),
                sym("m4b"),
                (tail(m4b_res) if al_truthy(xa_air_err_p(m4b_res)) else (True if al_truthy(m4b_ok) else [
                    sym("sys"),
                    m4b_sys_ok,
                    sym("al18"),
                    xa_be_x64_ir_has_op_p(m4b_al_ir, 18),
                    sym("al14"),
                    xa_be_x64_ir_has_op_p(m4b_al_ir, 14),
                    sym("alchk"),
                    xa_be_x64_check_ir_opts(m4b_al_ir, None, 0, True),
                    sym("fl18"),
                    xa_be_x64_ir_has_op_p(m4b_fl_ir, 18),
                    sym("flchk"),
                    xa_be_x64_check_ir_opts(m4b_fl_ir, None, 0, True),
                    sym("sy53"),
                    xa_be_x64_ir_has_op_p(m4b_sy_ir, 53),
                    sym("sychk"),
                    xa_be_x64_check_ir_opts(m4b_sy_ir, None, 0, True)
                ])),
                sym("shift-clobber"),
                sh_ok,
                sym("limits"),
                lim_ok,
                sym("sib-loadx-storex"),
                [
                    sym("l64"),
                    xa_be_x64_ir_has_exact_op_p(sx_l64, [44, 2, 0, 1]),
                    sym("l64len"),
                    xa_list_len(sx_l64),
                    sym("l32"),
                    xa_be_x64_ir_has_exact_op_p(sx_l32, [120, 2, 0, 1]),
                    sym("l32sh"),
                    xa_be_x64_ir_count_op(sx_l32, 34, 0),
                    sym("l32sa"),
                    xa_be_x64_ir_count_op(sx_l32, 36, 0),
                    sym("l8"),
                    xa_be_x64_ir_has_exact_op_p(sx_l8, [40, 2, 0, 1]),
                    sym("s64"),
                    xa_be_x64_ir_has_exact_op_p(sx_s64, [45, 0, 1, 2]),
                    sym("s32"),
                    xa_be_x64_ir_has_exact_op_p(sx_s32, [43, 0, 1, 2]),
                    sym("s8"),
                    xa_be_x64_ir_has_exact_op_p(sx_s8, [41, 0, 1, 2]),
                    sym("rbp"),
                    xa_be_x64_ir_has_exact_op_p(sx_rbp, [44, 2, 5, 1]),
                    sym("r13"),
                    xa_be_x64_ir_has_exact_op_p(sx_r13, [44, 2, 13, 1]),
                    sym("rsp"),
                    [
                        al_bool((not al_truthy(xa_be_x64_ir_has_op_p(sx_rsp, 44)))),
                        xa_be_x64_ir_has_exact_op_p(sx_rsp, [148, 11, 0, 11, 3, 0])
                    ],
                    sym("r12"),
                    [xa_be_x64_ir_has_exact_op_p(sx_r12, [44, 2, 0, 12]), xa_list_len(sx_r12)],
                    sym("d16"),
                    xa_be_x64_ir_has_exact_op_p(sx_d16, [44, 2, 0, 1, 16]),
                    sym("sd16"),
                    xa_be_x64_ir_has_exact_op_p(sx_sd16, [45, 0, 1, 2, 16]),
                    sym("chk1"),
                    xa_be_x64_check_ir_opts(cons([0, "xfn_sx"], xa_append_fast(sx_rbp, [[21]])), None, 0, True),
                    sym("chk2"),
                    xa_be_x64_check_ir_opts(cons([0, "xfn_sx"], xa_append_fast(sx_r13, [[21]])), None, 0, True)
                ],
                sym("r3"),
                (tail(r3_res) if al_truthy(xa_air_err_p(r3_res)) else (True if al_truthy(r3_ok) else [
                    sym("nogc"),
                    r3_nogc_ok,
                    sym("chk"),
                    xa_be_x64_check_all_fns_ir(r3_irs, xa_air_mod_funcs(r3_mod)),
                    sym("clz"),
                    [
                        xa_be_x64_ir_has_op_p(r3_clz_ir, 139),
                        al_bool((not al_truthy(xa_be_x64_ir_has_op_p(r3_clz_ir, 18))))
                    ],
                    sym("mem"),
                    [
                        xa_be_x64_ir_has_exact_op_p(r3_mem_ir, [4, 0, 72340172838076673]),
                        xa_be_x64_ir_has_op_p(r3_mem_ir, 37),
                        xa_be_x64_ir_has_exact_op_p(r3_mem_ir, [3, 7, 0, 0]),
                        xa_be_x64_ir_has_op_p(r3_mem_ir, 39),
                        xa_be_x64_ir_has_op_p(r3_mem_ir, 55),
                        xa_be_x64_ir_has_op_p(r3_mem_ir, 54)
                    ],
                    sym("sel"),
                    [
                        xa_be_x64_ir_has_op_p(r3_sel_ir, 76),
                        xa_be_x64_ir_count_op(r3_sel_ir, 5, 0),
                        al_bool((not al_truthy(xa_be_x64_ir_has_op_p(r3_sel_ir, 7)))),
                        al_bool((not al_truthy(xa_be_x64_ir_has_op_p(r3_sel_ir, 18)))),
                        xa_be_x64_ir_has_exact_op_p(sel_c_alias, [28, 0, 0]),
                        xa_be_x64_ir_has_exact_op_p(sel_c_alias, [76, "ne", 0, 1]),
                        xa_be_x64_ir_has_exact_op_p(sel_t_alias, [76, "e", 1, 11]),
                        xa_be_x64_ir_has_exact_op_p(sel_f_alias, [76, "ne", 2, 11]),
                        xa_be_x64_ir_has_op_p(sel_str_c, 5)
                    ],
                    sym("frameless"),
                    [
                        al_bool((not al_truthy(xa_be_x64_ir_has_op_p(r3_load_ir, 18)))),
                        xa_be_x64_ir_has_op_p(r3_bsw_ir, 18)
                    ]
                ])),
                sym("r4e"),
                (tail(r4e_res) if al_truthy(xa_air_err_p(r4e_res)) else r4e_ok),
                sym("r5"),
                (tail(r5_res) if al_truthy(xa_air_err_p(r5_res)) else r5_ok),
                sym("adv"),
                adv_ok,
                sym("self-counted"),
                self_counted_ok,
                sym("peep2"),
                (tail(p2_res) if al_truthy(xa_air_err_p(p2_res)) else peep2_ok),
                sym("r2"),
                r2_st,
                sym("cg3"),
                cg3_st,
                sym("raw-data"),
                raw_ok,
                sym("jit"),
                jit_res,
                sym("simd"),
                simd_st,
                sym("stack-guard"),
                sg_st,
                sym("steady"),
                ss_st
            ]
        )

# Alien-S AIR-L test module source (part a) consumed by `xa-be-x64-selftest`.
def xa_be_x64_selftest_air_src_a():
    return "(air-module be_x64_test\n              (data d_str string \"hello\")\n              (data d_big bigint 123456789012345678901234567890)\n              (data d_f64 f64 3.5)\n              (data d_pair pair (1 . 2))\n              (func helper ((a val) (b val) (c val) (d val) (e val) (f val) (g val)) -> (val val)\n                (attrs (effects read write alloc move hp) (caps))\n                (block entry ((a val) (b val) (c val) (d val) (e val) (f val) (g val))\n                  (= (p ptr) (l.alloc (i 24) (i 6152)))\n                  (l.store (type val) p (i 8) a)\n                  (l.store (type val) p (i 16) g)\n                  (= (pv val) (l.tag p (i 1)))\n                  (l.store.wb (type val) pv (i 7) b)\n                  (ret pv g)))\n              (func arith_ops ((x i64) (y i64) (fx f64) (fy f64)) -> (i64)\n                (attrs (effects div trap) (caps))\n                (block entry ((x i64) (y i64) (fx f64) (fy f64))\n                  (= ((s i64) (ovf b1)) (l.add.ovf x y))\n                  (= (q i64) (l.sdiv s y))\n                  (= (r i64) (l.srem x y))\n                  (= (sh i64) (l.shl q r))\n                  (= (rt i32) (l.trunc q))\n                  (= (r32 i32) (l.trunc r))\n                  (= (rr i32) (l.rotr32 rt r32))\n                  (= (pc i64) (l.popcnt sh))\n                  (= (lz i64) (l.clz pc))\n                  (= (tz i64) (l.ctz lz))\n                  (= (has_sse2 b1) (l.cpu.has (sym sse2)))\n                  (= (fz f64) (l.fadd fx fy))\n                  (= (fm f64) (l.fma fx fy fz))\n                  (= (fs f64) (l.fsqrt fm))\n                  (= (fc b1) (l.fcmp (sym ult) fx fs))\n                  (= (f32a f32) (l.cvt.f32.f64 fx))\n                  (= (f32b f32) (l.cvt.f32.f64 fy))\n                  (= (f32m f32) (l.fma f32a f32b f32a))\n                  (= (f32s f32) (l.fsqrt f32m))\n                  (= (f32c b1) (l.fcmp (sym oeq) f32a f32s))\n                  (= (fc64 i64) (l.zext fc))\n                  (= (f32c64 i64) (l.zext f32c))\n                  (= (cboth i64) (l.or fc64 f32c64))\n                  (= (tzc i64) (l.add tz cboth))\n                  (= (rri i64) (l.zext rr))\n                  (= (tzi i64) (l.add tzc rri))\n                  (= (fi i64) (l.cvt.i64.f64 fm))\n                  (= (sel i64) (l.select ovf fi tzi))\n                  (switch sel ((i 0) (b0 sel)) ((i 1) (b1 sel)) (default (bdef sel))))\n                (block b0 ((v0 i64))\n                  (= (b0v i64) (l.add v0 (i 10)))\n                  (ret b0v))\n                (block b1 ((v1 i64))\n                  (= (b1v i64) (l.sub v1 (i 1)))\n                  (ret b1v))\n                (block bdef ((vd i64))\n                  (ret vd)))\n              (func fp10_mix ((a0 f64) (a1 f64) (a2 f64) (a3 f64) (a4 f64) (a5 f64) (a6 f64) (a7 f64) (a8 f64) (a9 f64) (unused val)) -> (val f64)\n                (attrs (effects) (caps))\n                (block entry ((a0 f64) (a1 f64) (a2 f64) (a3 f64) (a4 f64) (a5 f64) (a6 f64) (a7 f64) (a8 f64) (a9 f64) (unused val))\n                  (= (s89 f64) (l.fadd a8 a9))\n                  (= (s f64) (l.fadd a0 s89))\n                  (= (cinf val) (h.const (f inf)))\n                  (ret cinf s)))\n              (func simd_mem ((p ptr) (n i64)) -> (i64)\n                (attrs (effects read write alloc move hp sync) (caps))\n                (block entry ((p ptr) (n i64))\n                  (l.storex (type i64) p n (i 8) (i 0) (i 42))\n                  (= (lv i64) (l.loadx (type i64) p n (i 8) (i 0)))\n                  (= (c1 i32) (l.trunc (i 1)))\n                  (= (c2 i32) (l.trunc (i 2)))\n                  (= ((old32 i32) (ok b1)) (l.cas (type i32) p (i 0) c1 c2) (ord sc))\n                  (= (cnil val) (h.const nil))\n                  (= (dynp ptr) (l.alloc.fill (i 24) (i 6152) cnil))\n                  (= (dynt val) (l.tag dynp (i 1)))\n                  (= (va (vec f64 2)) (v.broadcast (type (vec f64 2)) (f 1.5)))\n                  (= (vb (vec f64 2)) (v.load (type (vec f64 2)) dynp (i 0)))\n                  (= (vc (vec f64 2)) (v.fma va vb va))\n                  (v.store (type (vec f64 2)) dynp (i 0) vc)\n                  (= (rsum f64) (v.reduce vc))\n                  (= (c7 i32) (l.trunc (i 7)))\n                  (= (vi (vec i32 4)) (v.broadcast (type (vec i32 4)) c7))\n                  (= (vj (vec i32 4)) (v.add vi vi))\n                  (= (vceq (vec i32 4)) (v.cmpeq vj vi))\n                  (= (vcgt (vec i32 4)) (v.cmpgt vj vi))\n                  (= (msk i64) (v.movemask vceq))\n                  (= (mskg i64) (v.movemask vcgt))\n                  (= (vb32 (vec i8 16)) (v.broadcast (type (vec i8 16)) (i 32)))\n                  (= (vb0 (vec i8 16)) (v.broadcast (type (vec i8 16)) (i 0)))\n                  (= (vbg (vec i8 16)) (v.cmpgt vb32 vb0))\n                  (= (mskb i64) (v.movemask vbg))\n                  (= (ri i64) (l.cvt.i64.f64 rsum))\n                  (= (s0 i64) (l.add msk mskg))\n                  (= (s0b i64) (l.add s0 mskb))\n                  (= (s1 i64) (l.add s0b ri))\n                  (= (s2 i64) (l.add lv s1))\n                  (ret s2)))\n              (func arena_catch_mv ((x val) (n i64)) -> (val)\n                (attrs (effects read write alloc move hp trap div) (caps dyn))\n                (block entry ((x val) (n i64))\n                  (= cnil (h.const nil))\n                  (= ct (h.const t))\n"

# Alien-S AIR-L test module source (part b) consumed by `xa-be-x64-selftest`.
def xa_be_x64_selftest_air_src_b():
    return "                  (= csym (h.const (sym foo)))\n                  (= cstr (h.const \"hi\"))\n                  (= cs (h.const (data d_str)))\n                  (= cb (h.const (data d_big)))\n                  (= cf (h.const (data d_f64)))\n                  (= cp (h.const (data d_pair)))\n                  (= clo0 (h.clo.new (sym helper)))\n                  (= ((r0 val) (r1 val)) (call helper cnil ct csym cstr cs cb cf))\n                  (h.arena.enter)\n                  (= (p ptr) (l.alloc (i 24) (i 6152)))\n                  (l.store (type val) p (i 8) r0)\n                  (l.store (type val) p (i 16) r1)\n                  (= (av val) (l.tag p (i 1)))\n                  (= ((e0 val) (e1 val)) (h.arena.exit av cp))\n                  (= (vv val) (call.rt (sym rt_b_vec) e0 e1))\n                  (h.catch.enter (blk hblk))\n                  (= (cv val) (call.clo clo0 e0 vv cnil ct csym cstr cs))\n                  (h.catch.exit)\n                  (ret cv))\n                (block hblk ((hv0 val) (unused1 val) (unused2 val)) (attrs handler)\n                  (ret hv0)))\n              (func tc_catch ((c val) (a0 val) (a1 val)) -> (val)\n                (attrs (effects read write alloc move hp trap div sync noreturn) (caps dyn))\n                (block entry ((c val) (a0 val) (a1 val))\n                  (= (x0 i64) (l.tc.load (type i64) (sym extra-argc)))\n                  (l.tc.store (sym mv-roots) (i 1) a0)\n                  (l.tc.store (type i64) (sym mv-count) x0)\n                  (h.catch.enter (blk hblk))\n                  (h.catch-ret a0 a1))\n                (block hblk ((hv0 val) (hv1 val)) (attrs handler)\n                  (tailcall.clo c hv0 hv1 c c c c c)))\n              (func tail_fp_target ((a f64) (b f64)) -> (f64)\n                (attrs (effects) (caps))\n                (block entry ((a f64) (b f64))\n                  (= (s f64) (l.fadd a b))\n                  (ret s)))\n              (func tail_fp_swap ((a f64) (b f64)) -> (f64)\n                (attrs (effects) (caps))\n                (block entry ((a f64) (b f64))\n                  (tailcall tail_fp_target b a)))\n              (func tail_leaf ((x i64) (y i64)) -> (i64)\n                (attrs (effects) (caps))\n                (block entry ((x i64) (y i64))\n                  (= (c b1) (l.lt x y))\n                  (br c tblk fblk))\n                (block tblk ()\n                  (ret x))\n                (block fblk ()\n                  (ret y)))\n              (func self_gc ((x val)) -> (val)\n                (attrs (effects read write alloc move hp trap div) (caps))\n                (block entry ((x val))\n                  (= (me val) (call.rt (sym rt_b_self)))\n                  (l.store.wb (type val) x (i 7) me)\n                  (ret x)))\n              (func m3_features ((x val) (y i64) (fx f64) (fy f64)) -> (val)\n                (attrs (effects read write alloc move hp) (caps) (prof-fid 42))\n                (block entry ((x val) (y i64) (fx f64) (fy f64))\n                  (= (p1 ptr) (l.alloc (i 24) (i 6152)) (attr alloc-batch-total 48))\n                  (l.store (type val) p1 (i 8) x)\n                  (l.store (type val) p1 (i 16) x)\n                  (= (t1 val) (l.tag p1 (i 1)))\n                  (= (p2 ptr) (l.alloc (i 24) (i 6152)) (attr alloc-batch-member t))\n                  (l.store (type val) p2 (i 8) t1)\n                  (l.store (type val) p2 (i 16) t1)\n                  (= (t2 val) (l.tag p2 (i 1)))\n                  (= (clo1 val) (h.clo.new (sym tail_leaf) t1 t2))\n                  (= (w1 i64) (l.shl y (i 3)))\n                  (= (v1 val) (l.fix.word w1) (attr tag0 t))\n                  (= ((s i64) (ovf b1)) (l.add.ovf y (i 1)))\n                  (br ovf (bovf s) (bfcmp s)))\n                (block bovf ((sv i64))\n                  (= (fv val) (l.fix.word sv))\n                  (ret fv))\n                (block bfcmp ((sv2 i64))\n                  (= (fc2 b1) (l.fcmp (sym oeq) fx fy))\n                  (br fc2 (bsw x) (bdef x)))\n                (block bsw ((k val))\n                  (switch k\n                    ((i 10) (barm0 k))\n                    ((i 11) (barm1 k))\n                    ((i 12) (barm0 k))\n                    ((i 13) (barm1 k))\n                    ((i 14) (barm0 k))\n                    (default (bdef k))))\n                (block barm0 ((a0 val))\n                  (ret a0))\n                (block barm1 ((a1 val))\n                  (ret a1))\n                (block bdef ((ad val))\n                  (ret ad))))"

# Concatenated AIR-L test source used by `xa-be-x64-selftest`.
def xa_be_x64_selftest_air_src():
    return (xa_be_x64_selftest_air_src_a() + xa_be_x64_selftest_air_src_b())

# Compile a standalone privileged AIR-L module with `main () -> (i64)` to a Linux x86-64 ELF64 executable
# whose `_start` calls `xfn_main` and exits with its return code (for multi-target regression tests).
# !caps: (!io !fs-rw)
def xa_be_x64_air_elf_cli():
    args = xa_obj_cli_after_dd(sys_argv())
    in_path = nth(0, args)
    out_path = nth(1, args)
    pr = xa_air_parse_str(read_file(in_path))
    m = (tail(pr) if al_truthy(head(pr)) else raise_err(("x64 AIR-L parse failed: " + str(tail(pr)))))
    res = xa_be_x64_compile_mod_opts(m, {}, xa_cmod_new(), None, True)
    irs = (raise_err(str(tail(res))) if al_truthy(xa_air_err_p(res)) else nth(1, res))
    fn_ir = xa_obj_flatten_irs_rev(irs, None)
    cmod_out = nth(2, res)
    start_ir = [
        [0, "_start"],
        [4, 0, 158],
        [4, 7, 4097],
        [15, 6, "tc_stub"],
        [53],
        [9, "xfn_main"],
        [1, 7, 0],
        [4, 0, 231],
        [53]
    ]
    sst = xa_stream_add_ir(xa_append_fast(start_ir, fn_ir), 4194304, xa_stream_new(xa_elf_code_off(), None))
    udata = xa_append_fast(reverse(xa_cmod_xcmdata(cmod_out)), [[50], [0, "tc_stub"], [49, 4096]])
    elf = xa_stream_finish_elf_opts(sst, None, udata, 0, None)
    xa_obj_write_file(out_path, xa_chunks_to_bytes(tail(elf)))
    return 0

# Lower a standalone verified AIR-L module to `(xa-air-mir-dump-v2 "air" nil <air-l> <mir-fns>)`
# for standalone `alien-ir-verify --air-file` regression checks.
# !caps: (!io !fs-rw)
def xa_be_x64_airl_mir_dump_cli():
    args = xa_obj_cli_after_dd(sys_argv())
    in_path = nth(0, args)
    out_path = nth(1, args)
    pr = xa_air_parse_str(read_file(in_path))
    m = (tail(pr) if al_truthy(head(pr)) else raise_err(("x64 AIR-L parse failed: " + str(tail(pr)))))
    vr = xa_air_verify_mod_opts(m, True)
    _ = (True if al_truthy(head(vr)) else raise_err(xa_air_drv_join_errs(nth(1, vr), "")))
    funcs = xa_air_mod_funcs(m)
    dm = xa_air_build_data_map_loop(xa_air_mod_data(m), {})
    sl = xa_air_print_mod(m)
    smir = xa_dump_air_mir_fns_loop(funcs, {}, dm, xa_cmod_new(), None, None, cons("(\n", None))
    xa_dump_air_a64_write(
        out_path,
        [xa_cat3("(", xa_be_x64_mir_dump_root(), " \"air\"\nnil\n"), sl, "\n", smir, ")\n"]
    )
    return 0

