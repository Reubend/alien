// [Alien pure view (rust) | 61 fns, 0 structs | 3 effectful]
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
fn al_or<T: AlienTruthy>(a: T, b: impl FnOnce() -> T) -> T { if a.is_alien_truthy() { a } else { b() } } // first non-nil operand
fn al_vec_ref<T: Clone>(v: impl AsRef<[T]>, i: i64) -> T { let s = v.as_ref(); let k = if i < 0 { (s.len() as i64) + i } else { i }; s[k as usize].clone() }
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Re-run the post-emission IR checker across every compiled function in a selftest module.
pub fn xa_be_x64_check_all_fns_ir(fn_irs: Val, fns: Val) -> Val {
    if fn_irs.is_none() {
        true
    } else {
        let f = head(fns);
        let counted = (if (!xa_air_fn_attrs(f).is_none()) { None } else { None });
        let noguard_p = xa_air_v_has_attr_p(xa_air_fn_attrs(f), "noguard");
        let ir = head(fn_irs);
        let has_push_i = xa_be_x64_ir_has_pushi_p(ir);
        let c = xa_be_x64_check_ir_opts(ir, has_push_i, 0, noguard_p);
        if al_truthy(&(head(c))) {
            xa_be_x64_check_all_fns_ir(tail(fn_irs), tail(fns))
        } else {
            None
        }
    }
}

/// Selftest helper: check whether an IR list emits a counted-frame `push imm` (opcode 20).
pub fn xa_be_x64_ir_has_pushi_p(ir: Val) -> Val {
    if ir.is_none() {
        None
    } else if (pairp(head(ir)) && (head(head(ir)) == 20)) {
        true
    } else {
        xa_be_x64_ir_has_pushi_p(tail(ir))
    }
}

/// Selftest helper: check whether an IR list contains any instruction with the given opcode number.
pub fn xa_be_x64_ir_has_op_p(ir: Val, op: Val) -> Val {
    if ir.is_none() {
        None
    } else if (pairp(head(ir)) && (head(head(ir)) == op)) {
        true
    } else {
        xa_be_x64_ir_has_op_p(tail(ir), op)
    }
}

/// Selftest helper: check whether an IR list contains an instruction matching an exact tuple.
pub fn xa_be_x64_ir_has_exact_op_p(ir: Val, pat: Val) -> Val {
    if ir.is_none() {
        None
    } else if (head(ir) == pat) {
        true
    } else {
        xa_be_x64_ir_has_exact_op_p(tail(ir), pat)
    }
}

/// Selftest helper: return the 0-based index of the first IR instruction matching `pat`, or -1 if absent.
pub fn xa_be_x64_ir_index_exact(ir: Val, pat: Val, idx: Val) -> Val {
    if ir.is_none() {
        -1
    } else if (head(ir) == pat) {
        idx
    } else {
        xa_be_x64_ir_index_exact(tail(ir), pat, al_wrap((idx + 1)))
    }
}

/// Selftest helper: verify that an IR list copies closure-self out of entry register r10 (id 10).
pub fn xa_be_x64_ir_has_r10_copy_p(ir: Val) -> Val {
    if ir.is_none() {
        None
    } else if (pairp(head(ir)) &&
        al_truthy(&({
            let ins = head(ir);
            (((head(ins) == 1) && (nth(2, ins) == 10)) || ((head(ins) == 3) && (nth(3, ins) == 10)))
        }))) {
        true
    } else {
        xa_be_x64_ir_has_r10_copy_p(tail(ir))
    }
}

/// Selftest helper: check whether an IR list references a given RIP-relative symbol label.
pub fn xa_be_x64_ir_has_lbl_ref_p(ir: Val, lbl: Val) -> Val {
    if ir.is_none() {
        None
    } else if (pairp(head(ir)) &&
        al_truthy(&({
            let ins = head(ir);
            (
                (((head(ins) == 16) || (head(ins) == 15)) && (nth(2, ins) == lbl)) ||
                ((head(ins) == 17) && (nth(1, ins) == lbl))
            )
        }))) {
        true
    } else {
        xa_be_x64_ir_has_lbl_ref_p(tail(ir), lbl)
    }
}

/// Selftest helper: check whether an IR list defines a given assembly label (opcode 0).
pub fn xa_be_x64_ir_has_lbl_def_p(ir: Val, lbl: Val) -> Val {
    if ir.is_none() {
        None
    } else if (pairp(head(ir)) && (head(head(ir)) == 0) && (nth(1, head(ir)) == lbl)) {
        true
    } else {
        xa_be_x64_ir_has_lbl_def_p(tail(ir), lbl)
    }
}

/// Selftest helper: check whether an IR list moves from or into a specific GPR id (e.g. hp=r12, hl=r13).
/// Selftest helper: check whether an IR list references a specific GPR id in a mov/load/store/lea/alu op.
pub fn xa_be_x64_ir_has_mov_reg_p(ir: Val, reg: Val) -> Val {
    if ir.is_none() {
        None
    } else if (pairp(head(ir)) &&
        al_truthy(&({
            let ins = head(ir);
            let op = head(ins);
            (
                ((op == 1) && ((nth(1, ins) == reg) || (nth(2, ins) == reg))) ||
                (
                    ((op == 2) && ((nth(1, ins) == reg) || (nth(2, ins) == reg))) ||
                    (
                        ((op == 3) && (nth(3, ins) == reg)) ||
                        (
                            ((op == 14) && (nth(2, ins) == reg)) ||
                            (
                                ((op == 148) && ((nth(2, ins) == reg) || (nth(3, ins) == reg))) ||
                                (((op == 23) || (op == 24)) && ((nth(1, ins) == reg) || (nth(2, ins) == reg)))
                            )
                        )
                    )
                )
            )
        }))) {
        true
    } else {
        xa_be_x64_ir_has_mov_reg_p(tail(ir), reg)
    }
}

/// Selftest helper: check whether an IR list reads a specific GPR id as a move/store source.
pub fn xa_be_x64_ir_has_src_reg_p(ir: Val, reg: Val) -> Val {
    if ir.is_none() {
        None
    } else if (pairp(head(ir)) &&
        al_truthy(&({
            let ins = head(ir);
            let op = head(ins);
            (((op == 1) && (nth(2, ins) == reg)) || ((op == 3) && (nth(3, ins) == reg)))
        }))) {
        true
    } else {
        xa_be_x64_ir_has_src_reg_p(tail(ir), reg)
    }
}

/// Selftest helper: count occurrences of a specific numeric opcode in an IR list.
pub fn xa_be_x64_ir_count_op(ir: Val, op: Val, acc: Val) -> Val {
    if ir.is_none() {
        acc
    } else if (pairp(head(ir)) && (head(head(ir)) == op)) {
        xa_be_x64_ir_count_op(tail(ir), op, al_wrap((acc + 1)))
    } else {
        xa_be_x64_ir_count_op(tail(ir), op, acc)
    }
}

/// Verify tailcall frame-retention and safepoint invariants across fixture functions for x64 or a64.
pub fn xa_be_x64_tail_frame_test_loop(fns: Val, target: Val, a64_p: Val, fast_p: Val) -> Val {
    if fns.is_none() {
        true
    } else {
        let f = head(fns);
        let name = xa_air_fn_name(f);
        let retains = ((name == "closure_zero") || ((name == "variadic_zero") || (name == "variadic_one")));
        let counted = (if al_truthy(&(retains)) { retains } else { (name == "normal_call") });
        let pr = if al_truthy(&(a64_p)) {
            xa_be_a64_build_mir(f, target)
        } else {
            xa_be_x64_build_mir(f, target)
        };
        let mfn = nth(0, pr);
        let minsts = xa_air_ra_mblk_minsts(xa_air_ra_mfn_blks(mfn)[0]);
        let flags = xa_air_ra_minst_flags(al_vec_ref(minsts, al_wrap((minsts.len() - 1))));
        let ra = if al_truthy(&(fast_p)) {
            xa_air_ra_allocate_fast(mfn, target)
        } else {
            xa_air_ra_allocate(mfn, target)
        };
        let fr = if al_truthy(&(a64_p)) {
            xa_be_a64_build_frame(f, mfn, ra, nth(2, pr))
        } else {
            xa_be_x64_build_frame(f, mfn, ra, nth(2, pr))
        };
        let fr_counted = (if al_truthy(&(a64_p)) { xa_be_a64_fr_counted_p(fr) } else { xa_be_x64_fr_counted_p(fr) });
        let stage = (if al_truthy(&(a64_p)) { xa_be_a64_fr_max_stage(fr) } else { xa_be_x64_fr_max_stage(fr) });
        let raw_roots = if al_truthy(&(a64_p)) {
            xa_be_a64_fr_saved_raw_offs(fr)
        } else {
            xa_be_x64_fr_saved_raw_offs(fr)
        };
        if (((!xa_air_ra_mfn_has_safepoint(mfn).is_none()) == counted) &&
            ((!xa_air_ra_res_counted_p(ra).is_none()) == counted) &&
            ((!fr_counted.is_none()) == counted) &&
            al_truthy(&((if al_truthy(&(retains)) { ((flags & 3) == 3) } else { ((flags & 1) == 0) }))) &&
            (stage == (if (name == "variadic_one") { 1 } else { 0 })) &&
            ((!al_truthy(&(counted))) || raw_roots.is_none()) &&
            al_truthy(&(head(xa_air_ra_check_result(mfn, target, ra))))) {
            xa_be_x64_tail_frame_test_loop(tail(fns), target, a64_p, fast_p)
        } else {
            panic!("{}", concat("tail frame layout mismatch in ", xa_air_ra_tgt_name(target), " ", name));
        }
    }
}

/// Selftest helper: dense switch arm text `(k (blk))` for keys lo..hi-1.
pub fn xa_be_x64_jtbl_arms_text(k: Val, hi: Val, blk: Val, acc: Val) -> Val {
    if (k >= hi) {
        string_join(reverse(acc), " ")
    } else {
        xa_be_x64_jtbl_arms_text(al_wrap((k + 1)), hi, blk, cons(concat("(", concat(k.to_string(), concat(" (", concat(blk, "))")))), acc))
    }
}

/// Selftest helper: true when an IR list compares some register against immediate `imm` (op 10).
pub fn xa_be_x64_ir_has_cmp_imm_p(ir: Val, imm: Val) -> Val {
    if ir.is_none() {
        None
    } else if (pairp(head(ir)) && (head(head(ir)) == 10) && (nth(2, head(ir)) == imm)) {
        true
    } else {
        xa_be_x64_ir_has_cmp_imm_p(tail(ir), imm)
    }
}

/// Edge-copy adjacency regression: a block param holding its source's register from their shared boundary must not be
/// evicted by another interval starting there (it would touch that source in the same register). Compiles the
/// triggering program through the checked AIR dump pipeline (post-RA checker on), which raises on an overlap.
// !caps: (!jit !io !try)
pub fn xa_be_x64_adj_evict_selftest() -> Val {
    let src = "(def opaque (x n) (if (<= n 0) x (opaque x (- n 1))))\n              (def trigger (c a b)\n                (mv-let (p1 p2)\n                  (if c\n                    (let* ((x1 (opaque a 0)) (y1 (opaque b 0))) (values x1 y1))\n                    (let* ((x2 (opaque a 0)) (y2 (opaque b 0))) (values x2 y2)))\n                  (opaque p2 1) (opaque p2 2) (opaque p2 3) (opaque p2 4) (opaque p2 5)\n                  (opaque a 1) (opaque a 2) (opaque a 3) (opaque a 4) (opaque a 5)\n                  (opaque b 1) (opaque b 2) (opaque b 3) (opaque b 4) (opaque b 5)\n                  (opaque a 6) (opaque b 6)\n                  (if (null p1) 1 2)))\n              (print (list (trigger t 10 20) (trigger nil 30 40)))";
    stringp(xa_dump_air_mir_sexp_core(xa_std_parse_lisp(src), None, None))
}

/// Jump-table bounds regression: a masked switch index elides its bounds check only when the mask also clears the
/// result type's sign bit (an i8 `l.and` with mask 128 is sign-extended negative and must keep `cmp idx, span`); an
/// i64 index masked below the span drops it. Raises on failure.
pub fn xa_be_x64_jtbl_mask_selftest() -> Val {
    let src = string_join(
        vec![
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
    );
    let pr = xa_air_parse_str(src);
    let res = if al_truthy(&(head(pr))) {
        xa_be_x64_compile_mod(tail(pr), HashMap::new(), xa_cmod_new(), None)
    } else {
        xa_air_err("jtbl fixture parse")
    };
    let irs = (if al_truthy(&(xa_air_err_p(res))) { None } else { nth(0, tail(res)) });
    if (pairp(irs) &&
        pairp(tail(irs)) &&
        al_truthy(&(xa_be_x64_ir_has_op_p(head(irs), 60))) &&
        al_truthy(&(xa_be_x64_ir_has_cmp_imm_p(head(irs), 129))) &&
        al_truthy(&(xa_be_x64_ir_has_op_p(nth(1, irs), 60))) &&
        (!(al_truthy(&(xa_be_x64_ir_has_cmp_imm_p(nth(1, irs), 8)))))) {
        true
    } else {
        panic!("{}", "x64 selftest: jump-table mask bounds check regression");
    }
}

/// Run tailcall frame-layout regression checks under both full and fast RA on x64 or a64.
pub fn xa_be_x64_tail_frame_selftest(a64_p: Val) -> Val {
    let src = "(air-module tail_frame\n             (func closure_zero ((c val)) -> (val)\n               (block entry ((c val)) (tailcall.clo c)))\n             (func variadic_zero () -> (val)\n               (block entry () (tailcall.rt (sym rt_b_vec))))\n             (func variadic_one ((v val)) -> (val)\n               (block entry ((v val)) (tailcall.rt (sym rt_b_vec) v)))\n             (func normal_call () -> (val)\n               (block entry ()\n                 (= (v val) (call.rt (sym rt_b_vec)))\n                 (ret v)))\n             (func fixed_jump ((v val)) -> (val)\n               (block entry ((v val)) (tailcall.rt (sym rt_b_car) v)))\n             (func user_jump () -> (val)\n               (block entry () (tailcall variadic_zero))))";
    let parsed = xa_air_parse_str(src);
    let fns = if al_truthy(&(head(parsed))) {
        xa_air_mod_funcs(tail(parsed))
    } else {
        panic!("{}", concat("tail frame fixture: ", tail(parsed)))
    };
    let target = (if al_truthy(&(a64_p)) { xa_air_ra_target_a64() } else { xa_air_ra_target_x64() });
    if al_truthy(&(xa_be_x64_tail_frame_test_loop(fns, target, a64_p, None))) {
        xa_be_x64_tail_frame_test_loop(fns, target, a64_p, true)
    } else {
        None
    }
}

/// Normal successor lists (xa-air-ra-mblk-norm-succs) of MIR blocks `blks` from index `i` down to 0, in block order.
pub fn xa_be_x64_norm_succs_loop(blks: Val, i: Val, acc: Val) -> Val {
    if (i < 0) {
        acc
    } else {
        xa_be_x64_norm_succs_loop(blks, al_wrap((i - 1)), cons(xa_air_ra_mblk_norm_succs(al_vec_ref(blks, i)), acc))
    }
}

/// Arena-edge shape `m1` .. `m5` of xa-air-ra-arena-edge-air built by the x86-64 (`x64-`) or AArch64 (`a64-`) backend's
/// own MIR builder, then allocated by linear scan or, under a leading `fast-`, the fast allocator. Each block must get
/// the normal successors the AIR-to-MIR bridge derives (a lost normal edge would escape the arena region checks), so
/// the allocator refuses m3 .. m5 naming the handler and the post-RA checker's `(ok errs)` accepts m1/m2.
pub fn xa_be_x64_arena_edge_refusal(which: Val) -> Val {
    let fast_p = (if (which.len() > 5) { string_eq_at(which, 0, "fast-") } else { None });
    let n0 = if al_truthy(&(fast_p)) {
        (&which[5..which.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    } else {
        which
    };
    let a64_p = (if (n0.len() > 4) { string_eq_at(n0, 0, "a64-") } else { None });
    let x64_p = (if (n0.len() > 4) { string_eq_at(n0, 0, "x64-") } else { None });
    let _pok = if (al_truthy(&(a64_p)) || al_truthy(&(x64_p))) {
        true
    } else {
        panic!("{}", concat("be-arena-edge: expected an x64- or a64- shape, got ", which))
    };
    let tgt = (if al_truthy(&(a64_p)) { xa_air_ra_target_a64() } else { xa_air_ra_target_x64() });
    let f = tail(xa_air_parse_func(head(xa_std_parse_lisp(xa_air_ra_arena_edge_air((&n0[4..n0.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))))));
    let mfn = head((if al_truthy(&(a64_p)) { xa_be_a64_build_mir(f, tgt) } else { xa_be_x64_build_mir(f, tgt) }));
    let blks = xa_air_ra_mfn_blks(mfn);
    let bblks = xa_air_ra_mfn_blks(xa_air_ra_from_air_fn(f, tgt));
    if (xa_be_x64_norm_succs_loop(blks, al_wrap((blks.len() - 1)), None) == xa_be_x64_norm_succs_loop(bblks, al_wrap((bblks.len() - 1)), None)) {
        xa_air_ra_check_result(
            mfn,
            tgt,
            if al_truthy(&(fast_p)) {
                xa_air_ra_allocate_fast(mfn, tgt)
            } else {
                xa_air_ra_allocate(mfn, tgt)
            }
        )
    } else {
        panic!("{}", concat("be-arena-edge: backend MIR normal successors differ from the AIR-to-MIR bridge for ", which));
    }
}

/// Selftest helper: collect the `jl` targets of every contiguous sandbox fuel tick (gs:[328] load, `sub 1`, store, `jl`).
pub fn xa_be_x64_ir_fuel_tick_tgts(ir: Val, acc: Val) -> Val {
    if ir.is_none() {
        reverse(acc)
    } else if ((head(ir) == vec![70, 11, 328]) &&
        (nth(1, ir) == vec![12, 11, 1]) &&
        (nth(2, ir) == vec![71, 328, 11]) &&
        pairp(nth(3, ir)) &&
        (head(nth(3, ir)) == 5) &&
        (nth(1, nth(3, ir)) == "l")) {
        xa_be_x64_ir_fuel_tick_tgts(tail(ir), cons(nth(2, nth(3, ir)), acc))
    } else {
        xa_be_x64_ir_fuel_tick_tgts(tail(ir), acc)
    }
}

/// Selftest helper: true iff `ir` defines label `lbl` immediately followed by `call rt_sandbox_fuel_err; pause`.
pub fn xa_be_x64_ir_has_fuel_stub_p(ir: Val, lbl: Val) -> Val {
    if ir.is_none() {
        None
    } else if ((head(ir) == vec![0, lbl]) &&
        (nth(1, ir) == vec![9, "rt_sandbox_fuel_err"]) &&
        (nth(2, ir) == vec![75])) {
        true
    } else {
        xa_be_x64_ir_has_fuel_stub_p(tail(ir), lbl)
    }
}

/// Selftest helper: every loop-header tick target is a direct `rt_sandbox_fuel_err` (`cold-p` nil) or a local label
/// whose cold stub CALLs it (`cold-p` t).
pub fn xa_be_x64_fuel_loop_tgts_ok_p(ir: Val, tgts: Val, cold_p: Val) -> Val {
    if tgts.is_none() {
        true
    } else if al_truthy(&(if al_truthy(&(cold_p)) {
        (if numberp(head(tgts)) { xa_be_x64_ir_has_fuel_stub_p(ir, head(tgts)) } else { None })
    } else {
        (head(tgts) == "rt_sandbox_fuel_err")
    })) {
        xa_be_x64_fuel_loop_tgts_ok_p(ir, tail(tgts), cold_p)
    } else {
        None
    }
}

/// Selftest helper: true iff `ir` carries exactly one direct prologue fuel tick followed by `n-loop` loop-header ticks
/// of the expected kind (direct `jl` when frameless, cold CALL stub when framed).
pub fn xa_be_x64_fuel_ticks_ok_p(ir: Val, n_loop: Val, cold_p: Val) -> Val {
    let tgts = xa_be_x64_ir_fuel_tick_tgts(ir, None);
    if (xa_list_len(tgts) == al_wrap((1 + n_loop))) {
        if (head(tgts) == "rt_sandbox_fuel_err") {
            xa_be_x64_fuel_loop_tgts_ok_p(ir, tail(tgts), cold_p)
        } else {
            None
        }
    } else {
        None
    }
}

/// Selftest helper: true iff `ir` references the sandbox fuel trap anywhere (it must not in non-sandbox code).
pub fn xa_be_x64_ir_refs_fuel_p(ir: Val) -> Val {
    al_or(
        xa_be_x64_ir_has_exact_op_p(ir, vec![5, "l", "rt_sandbox_fuel_err"]),
        || al_or(
            xa_be_x64_ir_has_exact_op_p(ir, vec![9, "rt_sandbox_fuel_err"]),
            || (!((xa_be_x64_ir_fuel_tick_tgts(ir, None)).is_none()))
        )
    )
}

/// Selftest for the M6 x86-64 AIR JIT: sandbox prologue/loop-header fuel ticks (direct `jl` in frameless bodies,
/// cold CALL stub in framed ones) that survive both peepholes and stay out of non-sandbox code, plus near/far
/// external-reference rewriting, data relocation, and shadow-safe seeding. Returns t or a diagnostic list.
pub fn xa_be_x64_jit_selftest(cmod0: Val) -> Val {
    let pr = xa_air_parse_str("(air-module jit_sb_x64\n                  (func jsb_framed ((n i64) (f f64)) -> (i64)\n                    (attrs (effects read write alloc move hp trap div) (caps))\n                    (block entry ((n i64) (f f64))\n                      (jump (lh n)))\n                    (block lh ((k i64)) (attrs loop-header)\n                      (= (s val) (call.rt (sym rt_f64_to_str_raw) f))\n                      (= (k1 i64) (l.sub k (i 1)))\n                      (= (done b1) (l.eq k1 (i 0)))\n                      (br done (ex k1) (lh k1)))\n                    (block ex ((res i64))\n                      (ret res)))\n                  (func jsb_leaf ((x i64)) -> (i64)\n                    (attrs (effects div) (caps))\n                    (block entry ((x i64))\n                      (jump (lh2 x)))\n                    (block lh2 ((k i64)) (attrs loop-header)\n                      (= (k1 i64) (l.sub k (i 1)))\n                      (= (done b1) (l.eq k1 (i 0)))\n                      (br done (ex2 k1) (lh2 k1)))\n                    (block ex2 ((res i64))\n                      (ret res))))");
    let amod = (if al_truthy(&(head(pr))) { tail(pr) } else { None });
    let sb_cmod = xa_be_x64_cmod_set_pure_o2(cmod0, vec![None, None, None, vec![None, None, true]]);
    let fa_res = if amod.is_none() {
        xa_air_err("jit parse")
    } else {
        xa_be_x64_compile_mod(amod, HashMap::new(), sb_cmod, true)
    };
    let fu_res = if amod.is_none() {
        xa_air_err("jit parse")
    } else {
        xa_be_x64_compile_mod(amod, HashMap::new(), sb_cmod, None)
    };
    let pl_res = if amod.is_none() {
        xa_air_err("jit parse")
    } else {
        xa_be_x64_compile_mod(amod, HashMap::new(), cmod0, None)
    };
    let fa_irs = (if al_truthy(&(xa_air_err_p(fa_res))) { None } else { nth(0, tail(fa_res)) });
    let fu_irs = (if al_truthy(&(xa_air_err_p(fu_res))) { None } else { nth(0, tail(fu_res)) });
    let pl_irs = (if al_truthy(&(xa_air_err_p(pl_res))) { None } else { nth(0, tail(pl_res)) });
    let fr_ir = nth(0, fa_irs);
    let lf_ir = nth(1, fu_irs);
    let fuel_ok = if (!al_truthy(&(xa_air_err_p(fa_res)))) {
        if (!al_truthy(&(xa_air_err_p(fu_res)))) {
            if (!al_truthy(&(xa_air_err_p(pl_res)))) {
                if al_truthy(&(xa_be_x64_ir_has_exact_op_p(fr_ir, vec![18, 5]))) {
                    if al_truthy(&(xa_be_x64_fuel_ticks_ok_p(fr_ir, 1, true))) {
                        if al_truthy(&(xa_be_x64_fuel_ticks_ok_p(xa_peephole_for_mod(fr_ir, sb_cmod), 1, true))) {
                            if al_truthy(&(xa_be_x64_fuel_ticks_ok_p(xa_peephole_o2(fr_ir), 1, true))) {
                                if (!(al_truthy(&(xa_be_x64_ir_has_exact_op_p(lf_ir, vec![18, 5]))))) {
                                    if al_truthy(&(xa_be_x64_fuel_ticks_ok_p(lf_ir, 1, None))) {
                                        if al_truthy(&(xa_be_x64_fuel_ticks_ok_p(xa_peephole_for_mod(lf_ir, sb_cmod), 1, None))) {
                                            if al_truthy(&(xa_be_x64_fuel_ticks_ok_p(xa_peephole_o2(lf_ir), 1, None))) {
                                                (
                                                    (!(al_truthy(&(xa_be_x64_ir_has_exact_op_p(lf_ir, vec![9, "rt_sandbox_fuel_err"]))))) &&
                                                    (
                                                        (!(al_truthy(&(xa_be_x64_ir_refs_fuel_p(nth(0, pl_irs)))))) &&
                                                        (!(al_truthy(&(xa_be_x64_ir_refs_fuel_p(nth(1, pl_irs))))))
                                                    )
                                                )
                                            } else {
                                                None
                                            }
                                        } else {
                                            None
                                        }
                                    } else {
                                        None
                                    }
                                } else {
                                    None
                                }
                            } else {
                                None
                            }
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    };
    let ext = xa_be_x64_jit_ext_tbl(
        vec![cons("rt_alloc", 4200000), cons("rt_val_t", 4204096), cons("rt_clo_x", 4208192)],
        HashMap::new()
    );
    let lcl = map_put(HashMap::new(), "xfn_f", true);
    let src = vec![
        vec![0, "xfn_f"],
        vec![9, "rt_alloc"],
        vec![6, "e", "rt_alloc"],
        vec![8, "rt_alloc"],
        vec![16, 0, "rt_val_t"],
        vec![15, 1, "rt_clo_x"],
        vec![17, "rt_val_t", 2],
        vec![9, "xfn_f"],
        vec![21]
    ];
    let far = xa_be_x64_jit_rw_loop(src, vec![lcl, ext, 139637976727552], 0, HashMap::new(), None, None);
    let near = xa_be_x64_jit_rw_loop(src, vec![lcl, ext, 134217728], 0, HashMap::new(), None, None);
    let rw_ok = if (nth(0, far) == vec![
            vec![0, "xfn_f"],
            vec![9, ".Ljit_ven_0"],
            vec![5, "e", ".Ljit_ven_0"],
            vec![7, ".Ljit_ven_0"],
            vec![4, 0, 4204096],
            vec![2, 0, 0, 0],
            vec![4, 1, 4208192],
            vec![4, 11, 4204096],
            vec![3, 11, 0, 2],
            vec![9, "xfn_f"],
            vec![21]
        ]) {
        if (nth(1, far) == 1) {
            if (reverse(nth(3, far)) == vec![vec![0, ".Ljit_ven_0"], vec![46, 796855659068007935], vec![46, 4200000]]) {
                if (nth(0, near) == vec![
                        vec![0, "xfn_f"],
                        vec![9, "rt_alloc"],
                        vec![5, "e", "rt_alloc"],
                        vec![7, "rt_alloc"],
                        vec![16, 0, "rt_val_t"],
                        vec![15, 1, "rt_clo_x"],
                        vec![17, "rt_val_t", 2],
                        vec![9, "xfn_f"],
                        vec![21]
                    ]) {
                    if (nth(3, near)).is_none() {
                        if (xa_be_x64_jit_rewrite_data(
                                vec![vec![47, "rt_clo_x"], vec![47, "xfn_f"], vec![46, 5]],
                                lcl,
                                ext,
                                None
                            ) == vec![vec![46, 4208192], vec![47, "xfn_f"], vec![46, 5]]) {
                            if al_truthy(&({
                                    let seed = xa_be_x64_jit_seed_tbl(vec![cons("xfn_f", 1), cons("rt_alloc", 4200000)], lcl, None);
                                    ((seed.get("rt_alloc") == 4200000) && (!seed.contains_key("xfn_f")))
                                })) {
                                if al_truthy(&({
                                        let cv = xa_be_x64_jit_rw_loop(
                                            vec![vec![9, "rt_alloc"], vec![9, ".Ljit_ven_0"]],
                                            vec![map_put(lcl, ".Ljit_ven_0", true), ext, 139637976727552],
                                            0,
                                            HashMap::new(),
                                            None,
                                            None
                                        );
                                        (
                                            (nth(0, cv) == vec![vec![9, ".Ljit_ven_1"], vec![9, ".Ljit_ven_0"]]) &&
                                            (
                                                (nth(1, cv) == 2) &&
                                                (reverse(nth(3, cv)) == vec![vec![0, ".Ljit_ven_1"], vec![46, 796855659068007935], vec![46, 4200000]])
                                            )
                                        )
                                    })) {
                                    if al_truthy(&(xa_be_x64_jit_rel32_safe_p((134217728 + 2147483647), 134217728))) {
                                        if (!(al_truthy(&(xa_be_x64_jit_rel32_safe_p((134217728 + 2147483648), 134217728))))) {
                                            if al_truthy(&(xa_be_x64_jit_rel32_safe_p(((134217728 + 33619968) - 2147483648), 134217728))) {
                                                (!(al_truthy(&(xa_be_x64_jit_rel32_safe_p(((134217728 + 33619968) - 2147483649), 134217728)))))
                                            } else {
                                                None
                                            }
                                        } else {
                                            None
                                        }
                                    } else {
                                        None
                                    }
                                } else {
                                    None
                                }
                            } else {
                                None
                            }
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    };
    if (al_truthy(&(fuel_ok)) && al_truthy(&(rw_ok))) {
        true
    } else {
        vec![
            sym("fuel"),
            fuel_ok,
            sym("errs"),
            vec![
                (if al_truthy(&(xa_air_err_p(fa_res))) { tail(fa_res) } else { true }),
                (if al_truthy(&(xa_air_err_p(fu_res))) { tail(fu_res) } else { true }),
                (if al_truthy(&(xa_air_err_p(pl_res))) { tail(pl_res) } else { true })
            ],
            sym("framed"),
            xa_be_x64_ir_fuel_tick_tgts(fr_ir, None),
            sym("leaf"),
            vec![xa_be_x64_ir_has_exact_op_p(lf_ir, vec![18, 5]), xa_be_x64_ir_fuel_tick_tgts(lf_ir, None)],
            sym("rw"),
            rw_ok,
            sym("far"),
            nth(0, far)
        ]
    }
}

/// Regression checks for the AIR SIMD backend fixes: memory-staged v.or/v.widen/v.extract, vfmadd213 aliasing,
/// the post-emission opcode range, fail-closed 256-bit function boundaries and operands, and the AVX2 dual-width loop
/// lowering (xa-be-x64-avx2-dual-selftest). Returns t or failures.
pub fn xa_be_x64_simd_selftest() -> Val {
    let pos_src = "(air-module simd_pos (attrs privileged)\n              (func t_vz ((p ptr)) -> ()\n                (attrs (effects read write) noguard)\n                (block b0 ((p ptr))\n                  (= (z (vec f32 4)) (v.broadcast (type (vec f32 4)) (f 0.0)))\n                  (v.store (type (vec f32 4)) p (i 0) z)\n                  (ret)))\n              (func t_or ((p ptr)) -> ()\n                (attrs (effects read write) noguard)\n                (block b0 ((p ptr))\n                  (= (v0 (vec i8 16)) (v.load (type (vec i8 16)) p (i 0)))\n                  (= (v1 (vec i8 16)) (v.load (type (vec i8 16)) p (i 16)))\n                  (= (v2 (vec i8 16)) (v.load (type (vec i8 16)) p (i 32)))\n                  (= (v3 (vec i8 16)) (v.load (type (vec i8 16)) p (i 48)))\n                  (= (v4 (vec i8 16)) (v.load (type (vec i8 16)) p (i 64)))\n                  (= (v5 (vec i8 16)) (v.load (type (vec i8 16)) p (i 80)))\n                  (= (v6 (vec i8 16)) (v.load (type (vec i8 16)) p (i 96)))\n                  (= (v7 (vec i8 16)) (v.load (type (vec i8 16)) p (i 112)))\n                  (= (v8 (vec i8 16)) (v.load (type (vec i8 16)) p (i 128)))\n                  (= (v9 (vec i8 16)) (v.load (type (vec i8 16)) p (i 144)))\n                  (= (v10 (vec i8 16)) (v.load (type (vec i8 16)) p (i 160)))\n                  (= (v11 (vec i8 16)) (v.load (type (vec i8 16)) p (i 176)))\n                  (= (v12 (vec i8 16)) (v.load (type (vec i8 16)) p (i 192)))\n                  (= (v13 (vec i8 16)) (v.load (type (vec i8 16)) p (i 208)))\n                  (= (v14 (vec i8 16)) (v.load (type (vec i8 16)) p (i 224)))\n                  (= (v15 (vec i8 16)) (v.load (type (vec i8 16)) p (i 240)))\n                  (= (v16 (vec i8 16)) (v.load (type (vec i8 16)) p (i 256)))\n                  (= (v17 (vec i8 16)) (v.load (type (vec i8 16)) p (i 272)))\n                  (= (o1 (vec i8 16)) (v.or v17 v16))\n                  (= (o2 (vec i8 16)) (v.or o1 v15))\n                  (= (o3 (vec i8 16)) (v.or o2 v14))\n                  (= (o4 (vec i8 16)) (v.or o3 v13))\n                  (= (o5 (vec i8 16)) (v.or o4 v12))\n                  (= (o6 (vec i8 16)) (v.or o5 v11))\n                  (= (o7 (vec i8 16)) (v.or o6 v10))\n                  (= (o8 (vec i8 16)) (v.or o7 v9))\n                  (= (o9 (vec i8 16)) (v.or o8 v8))\n                  (= (o10 (vec i8 16)) (v.or o9 v7))\n                  (= (o11 (vec i8 16)) (v.or o10 v6))\n                  (= (o12 (vec i8 16)) (v.or o11 v5))\n                  (= (o13 (vec i8 16)) (v.or o12 v4))\n                  (= (o14 (vec i8 16)) (v.or o13 v3))\n                  (= (o15 (vec i8 16)) (v.or o14 v2))\n                  (= (o16 (vec i8 16)) (v.or o15 v1))\n                  (= (o17 (vec i8 16)) (v.or o16 v0))\n                  (v.store (type (vec i8 16)) p (i 0) o17)\n                  (ret)))\n              (func t_we ((p ptr)) -> (i64)\n                (attrs (effects read write) noguard)\n                (block b0 ((p ptr))\n                  (= (a (vec f32 4)) (v.load (type (vec f32 4)) p (i 0)))\n                  (= (w (vec f64 2)) (v.widen (type (vec f64 2)) a))\n                  (v.store (type (vec f64 2)) p (i 16) w)\n                  (= (b (vec i32 4)) (v.load (type (vec i32 4)) p (i 32)))\n                  (= (wi (vec i64 2)) (v.widen (type (vec i64 2)) b))\n                  (v.store (type (vec i64 2)) p (i 48) wi)\n                  (= (h (vec f64 2)) (v.extract (type (vec f64 2)) w (i 0)))\n                  (v.store (type (vec f64 2)) p (i 64) h)\n                  (= (e i32) (v.extract (type i32) b (i 2)))\n                  (= (r i64) (l.sext (type i64) e))\n                  (ret r)))\n              (func t_fma ((p ptr)) -> ()\n                (attrs (effects read write sync) noguard)\n                (block b0 ((p ptr))\n                  (= (has b1) (l.cpu.has (sym avx2-fma)))\n                  (br has (b1 p) (b2)))\n                (block b1 ((p1 ptr))\n                  (= (a (vec f64 4)) (v.load (type (vec f64 4)) p1 (i 0)))\n                  (= (b (vec f64 4)) (v.load (type (vec f64 4)) p1 (i 32)))\n                  (= (c (vec f64 4)) (v.load (type (vec f64 4)) p1 (i 64)))\n                  (= (d (vec f64 4)) (v.fma a b c))\n                  (= (e (vec f64 4)) (v.add d c))\n                  (v.store (type (vec f64 4)) p1 (i 96) e)\n                  (v.zeroupper)\n                  (ret))\n                (block b2 ()\n                  (ret))))";
    let neg_src = "(air-module simd_neg (attrs privileged)\n              (func t_p256 ((v (vec f64 4))) -> ()\n                (attrs noguard)\n                (block b0 ((v (vec f64 4)))\n                  (ret))))";
    let pos_pr = xa_air_parse_str(pos_src);
    let neg_pr = xa_air_parse_str(neg_src);
    let pos_res = if al_truthy(&(head(pos_pr))) {
        xa_be_x64_compile_mod_full_opts(tail(pos_pr), HashMap::new(), xa_cmod_new(), None, true, true, true)
    } else {
        xa_air_err(concat("parse: ", tail(pos_pr).to_string()))
    };
    let neg_res = if al_truthy(&(head(neg_pr))) {
        xa_be_x64_compile_mod_full_opts(tail(neg_pr), HashMap::new(), xa_cmod_new(), None, true, true, true)
    } else {
        xa_air_err(concat("parse: ", tail(neg_pr).to_string()))
    };
    let neg_msg = (if al_truthy(&(xa_air_err_p(neg_res))) { tail(neg_res).to_string() } else { "" });
    let v4 = vec![sym("vec"), "f64", 4];
    let v2 = vec![sym("vec"), "f64", 2];
    let vt = map_put(map_put(HashMap::new(), "n", vec!["n", v2]), "w", vec!["w", v4]);
    let red_wide = xa_be_x64_v_wide_inst_p(
        "v.reduce",
        vec![vec![sym("imm-sym"), "add"], vec![sym("var"), "w"]],
        "f64",
        vt
    );
    let red_narrow = xa_be_x64_v_wide_inst_p(
        "v.reduce",
        vec![vec![sym("imm-sym"), "add"], vec![sym("var"), "n"]],
        "f64",
        vt
    );
    let lg_ir = reverse(nth(0, xa_be_x64_load_gpr(cons(sym("mem-ymm"), -64), 0, vec![None, None, xa_cmod_new()])));
    let sg_ir = reverse(nth(0, xa_be_x64_store_gpr(cons(sym("mem-simd"), -48), 2, vec![None, None, xa_cmod_new()])));
    let fails = {
        let __th_1 = None;
        let __th_2 = cons(
            (if al_truthy(&(xa_air_err_p(pos_res))) { vec![sym("pos"), tail(pos_res)] } else { None }),
            __th_1
        );
        let __th_3 = cons(
            if (al_truthy(&(xa_air_err_p(neg_res))) &&
                    al_truthy(&(string_find(neg_msg, "crosses a function boundary", 0)))) {
                None
            } else {
                vec![sym("neg-abi"), neg_msg]
            },
            __th_2
        );
        let __th_4 = cons(
            if (al_truthy(&(red_wide)) && (!al_truthy(&(red_narrow)))) {
                None
            } else {
                vec![sym("wide-reduce"), red_wide, red_narrow]
            },
            __th_3
        );
        let __th_5 = cons(
            if (al_truthy(&(xa_be_a64_v_wide_ty_p(v4))) && (!al_truthy(&(xa_be_a64_v_wide_ty_p(v2))))) {
                None
            } else {
                vec![sym("a64-wide")]
            },
            __th_4
        );
        cons(
            if ((lg_ir == vec![vec![2, 0, 5, -64]]) && (sg_ir == vec![vec![3, 5, -48, 2]])) {
                None
            } else {
                vec![sym("gpr-slot-moves"), lg_ir, sg_ir]
            },
            __th_5
        )
    };
    let bad = xa_be_x64_simd_st_nonnil(append(fails, xa_be_x64_avx2_dual_selftest()), None);
    if bad.is_none() {
        true
    } else {
        bad
    }
}

/// Collects the non-nil entries of a failure list.
pub fn xa_be_x64_simd_st_nonnil(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else if head(xs).is_none() {
        xa_be_x64_simd_st_nonnil(tail(xs), acc)
    } else {
        xa_be_x64_simd_st_nonnil(tail(xs), cons(head(xs), acc))
    }
}

/// Regression tests for Round 2 peepholes, Rev-NeonPerf3 fixes (stale copy-m on `add d, d` and `jmp-s` edge
/// recording), `imul->lea-sib`, dead-dst `and->test`, `setcc+cmovcc` collapse, and callee-saved frameless recovery.
pub fn xa_be_x64_r2_selftest() -> Val {
    let fr0 = vec![
        sym("x64-frame"),
        None,
        None,
        0,
        0,
        0,
        0,
        None,
        None,
        HashMap::new(),
        -32,
        -48,
        -64,
        -80,
        96,
        96,
        HashMap::new(),
        None,
        HashMap::new(),
        None,
        0,
        0,
        HashMap::new(),
        0,
        0,
        HashMap::new()
    ];
    let fr_cs = vec![
        sym("x64-frame"),
        None,
        None,
        0,
        0,
        0,
        0,
        None,
        vec![cons("rbx", -16)],
        HashMap::new(),
        -32,
        -48,
        -64,
        -80,
        32,
        32,
        HashMap::new(),
        None,
        HashMap::new(),
        None,
        0,
        0,
        HashMap::new(),
        0,
        0,
        HashMap::new()
    ];
    let rev1_mov = xa_be_x64_peephole(
        vec![vec![0, "xfn_rev1m"], vec![1, 1, 7], vec![1, 1, 0], vec![23, 1, 1], vec![1, 0, 1], vec![21]],
        fr0,
        None,
        None
    );
    let rev1_lea = xa_be_x64_peephole(
        vec![
            vec![0, "xfn_rev1l"],
            vec![1, 1, 7],
            vec![14, 1, 0, 8],
            vec![23, 1, 1],
            vec![1, 0, 1],
            vec![21]
        ],
        fr0,
        None,
        None
    );
    let rev2_jmps = xa_be_x64_peephole(
        vec![
            vec![0, "xfn_rev2"],
            vec![1, 1, 7],
            vec![8, 10],
            vec![0, 11],
            vec![4, 0, 0],
            vec![21],
            vec![0, 10],
            vec![10, 1, 7],
            vec![5, "e", 11],
            vec![1, 0, 7],
            vec![21]
        ],
        fr0,
        None,
        None
    );
    let w2_ir = xa_be_x64_peephole(
        vec![
            vec![0, "xfn_w2"],
            vec![77, 0, 7, 5],
            vec![1, 2, 6],
            vec![34, 2, 1],
            vec![1, 1, 0],
            vec![31, 1, 7],
            vec![5, "e", 30],
            vec![22, 0, 2],
            vec![140, "l", 8],
            vec![141, 8],
            vec![28, 8, 8],
            vec![76, "ne", 0, 2],
            vec![0, 30],
            vec![21]
        ],
        fr0,
        None,
        None
    );
    let w3_ir = xa_be_x64_remap_callee_saved(
        vec![
            vec![0, "xfn_w3"],
            vec![18, 5],
            vec![1, 5, 4],
            vec![20, 0],
            vec![12, 4, 8],
            vec![3, 5, -16, 3],
            vec![1, 3, 7],
            vec![11, 3, 1],
            vec![1, 0, 3],
            vec![2, 3, 5, -16],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ],
        fr_cs,
        None,
        None,
        None
    );
    let checks = vec![
        cons(
            sym("rev1m-1"),
            (!(al_truthy(&(xa_be_x64_ir_has_exact_op_p(rev1_mov, vec![148, 1, 0, 7, 0, 0])))))
        ),
        cons(
            sym("rev1m-2"),
            (!(al_truthy(&(xa_be_x64_ir_has_exact_op_p(rev1_mov, vec![148, 0, 0, 7, 0, 0])))))
        ),
        cons(
            sym("rev1l-1"),
            (!(al_truthy(&(xa_be_x64_ir_has_exact_op_p(rev1_lea, vec![148, 1, 0, 7, 0, 8])))))
        ),
        cons(
            sym("rev1l-2"),
            (!(al_truthy(&(xa_be_x64_ir_has_exact_op_p(rev1_lea, vec![148, 0, 0, 7, 0, 8])))))
        ),
        cons(sym("rev2-jmps"), xa_be_x64_ir_has_exact_op_p(rev2_jmps, vec![10, 7, 7])),
        cons(sym("w2-mul5"), xa_be_x64_ir_has_exact_op_p(w2_ir, vec![148, 0, 7, 7, 2, 0])),
        cons(sym("w2-shl1"), xa_be_x64_ir_has_exact_op_p(w2_ir, vec![148, 2, 6, 6, 0, 0])),
        cons(sym("w2-test"), xa_be_x64_ir_has_exact_op_p(w2_ir, vec![13, 0, 7])),
        cons(sym("w2-no-setcc"), (!(al_truthy(&(xa_be_x64_ir_has_op_p(w2_ir, 140)))))),
        cons(sym("w2-cmov"), xa_be_x64_ir_has_exact_op_p(w2_ir, vec![76, "l", 0, 2])),
        cons(sym("w3-no-push"), (!(al_truthy(&(xa_be_x64_ir_has_op_p(w3_ir, 18)))))),
        cons(sym("w3-no-pop"), (!(al_truthy(&(xa_be_x64_ir_has_op_p(w3_ir, 19))))))
    ];
    if al_truthy(&(xa_be_x64_all_pairs_t(checks))) {
        true
    } else {
        checks
    }
}

/// Selftest helper: true when some instruction of `ir` has opcode `op` and operand `val` at index `idx`.
pub fn xa_be_x64_ir_has_op_at_p(ir: Val, op: Val, idx: Val, val: Val) -> Val {
    if ir.is_none() {
        None
    } else if (pairp(head(ir)) && (head(head(ir)) == op) && (nth(idx, head(ir)) == val)) {
        true
    } else {
        xa_be_x64_ir_has_op_at_p(tail(ir), op, idx, val)
    }
}

/// Round-3 codegen regressions: fused `lea`+`test` tag checks (and the multi-use mutant that must keep `and`),
/// loop rotation of an aligned loop, back-edge test duplication of an unaligned loop, alignment dropped for a loop
/// that calls, small return-block duplication, redundant-lea elimination and branch-free ctz/clz.
pub fn xa_be_x64_cg3_selftest() -> Val {
    let fr0 = vec![
        sym("x64-frame"),
        None,
        None,
        0,
        0,
        0,
        0,
        None,
        None,
        HashMap::new(),
        -32,
        -48,
        -64,
        -80,
        96,
        96,
        HashMap::new(),
        None,
        HashMap::new(),
        None,
        0,
        0,
        HashMap::new(),
        0,
        0,
        HashMap::new()
    ];
    let cmod0 = xa_cmod_new();
    let src = "(air-module cg3_mod\n                 (func cg3_tag ((x val)) -> (val)\n                   (attrs (effects read) (caps))\n                   (block entry ((x val))\n                     (= (l0 i64) (l.val.bits x))\n                     (= (l1 i64) (l.and l0 (i 7)))\n                     (= (c b1) (l.eq l1 (i 1)))\n                     (br c yes no))\n                   (block yes () (ret x))\n                   (block no () (= (v val) (h.const nil)) (ret v)))\n                 (func cg3_tag2 ((x val)) -> (i64)\n                   (attrs (effects read) (caps))\n                   (block entry ((x val))\n                     (= (l0 i64) (l.val.bits x))\n                     (= (l1 i64) (l.and l0 (i 7)))\n                     (= (c b1) (l.eq l1 (i 1)))\n                     (br c yes no))\n                   (block yes () (ret l1))\n                   (block no () (ret l1)))\n                 (func cg3_ctz ((x i64)) -> (i64)\n                   (attrs (effects) (caps))\n                   (block entry ((x i64))\n                     (= (tz i64) (l.ctz x))\n                     (= (lz i64) (l.clz x))\n                     (= (sm i64) (l.add tz lz))\n                     (ret sm))))";
    let pr = xa_air_parse_str(src);
    let md = (if al_truthy(&(head(pr))) { tail(pr) } else { None });
    let res = if md.is_none() {
        xa_air_err("cg3 parse")
    } else {
        xa_be_x64_compile_mod(md, HashMap::new(), cmod0, None)
    };
    let irs = (if al_truthy(&(xa_air_err_p(res))) { None } else { nth(0, tail(res)) });
    let tag_ir = (if irs.is_none() { None } else { nth(0, irs) });
    let tag2_ir = (if irs.is_none() { None } else { nth(1, irs) });
    let ctz_ir = (if irs.is_none() { None } else { nth(2, irs) });
    let rot_ir = xa_be_x64_peephole(
        vec![
            vec![0, "xfn_cg3r"],
            vec![4, 0, 0],
            vec![4, 1, 10],
            vec![51],
            vec![0, 20],
            vec![22, 0, 1],
            vec![5, "ge", 30],
            vec![0, 21],
            vec![11, 0, 1],
            vec![7, 20],
            vec![0, 30],
            vec![21]
        ],
        fr0,
        None,
        None
    );
    let inv_ir = xa_be_x64_peephole(
        vec![
            vec![0, "xfn_cg3i"],
            vec![4, 0, 0],
            vec![0, 20],
            vec![10, 0, 100],
            vec![5, "ge", 30],
            vec![0, 21],
            vec![11, 0, 1],
            vec![7, 20],
            vec![0, 30],
            vec![21]
        ],
        fr0,
        None,
        None
    );
    let call_ir = xa_be_x64_peephole(
        vec![
            vec![0, "xfn_cg3c"],
            vec![4, 3, 0],
            vec![51],
            vec![0, 20],
            vec![10, 3, 100],
            vec![5, "ge", 30],
            vec![0, 21],
            vec![9, "rt_cg3_probe"],
            vec![11, 3, 1],
            vec![7, 20],
            vec![0, 30],
            vec![1, 0, 3],
            vec![21]
        ],
        fr0,
        None,
        None
    );
    let lea_ir = xa_be_x64_peephole(
        vec![
            vec![0, "xfn_cg3l"],
            vec![14, 0, 7, -1],
            vec![13, 0, 7],
            vec![5, "ne", 30],
            vec![0, 21],
            vec![14, 0, 7, -1],
            vec![2, 1, 0, 16],
            vec![23, 1, 0],
            vec![1, 0, 1],
            vec![21],
            vec![0, 30],
            vec![4, 0, 7],
            vec![21]
        ],
        fr0,
        None,
        None
    );
    let checks = vec![
        cons(sym("parse"), (!md.is_none())),
        cons(sym("compile"), (!al_truthy(&(xa_air_err_p(res))))),
        cons(
            sym("ir-check"),
            (if (!irs.is_none()) { xa_be_x64_check_all_fns_ir(irs, xa_air_mod_funcs(md)) } else { None })
        ),
        cons(sym("tag-test"), xa_be_x64_ir_has_op_at_p(tag_ir, 13, 2, 7)),
        cons(sym("tag-lea"), xa_be_x64_ir_has_op_at_p(tag_ir, 14, 3, -1)),
        cons(sym("tag-no-and"), (!(al_truthy(&(xa_be_x64_ir_has_op_p(tag_ir, 31)))))),
        cons(sym("tag-no-cmp1"), (!(al_truthy(&(xa_be_x64_ir_has_cmp_imm_p(tag_ir, 1)))))),
        cons(sym("tag2-keeps-and"), xa_be_x64_ir_has_op_p(tag2_ir, 31)),
        cons(sym("ctz-bsf"), xa_be_x64_ir_has_op_p(ctz_ir, 78)),
        cons(sym("clz-bsr"), xa_be_x64_ir_has_op_p(ctz_ir, 139)),
        cons(sym("ctz-cmov"), (xa_be_x64_ir_count_op(ctz_ir, 76, 0) >= 2)),
        cons(sym("rot-inv"), xa_be_x64_ir_has_exact_op_p(rot_ir, vec![5, "l", 21])),
        cons(sym("rot-no-exit"), (!(al_truthy(&(xa_be_x64_ir_has_exact_op_p(rot_ir, vec![5, "ge", 30])))))),
        cons(sym("rot-entry"), xa_be_x64_ir_has_exact_op_p(rot_ir, vec![7, 20])),
        cons(sym("rot-align"), xa_be_x64_ir_has_op_p(rot_ir, 51)),
        cons(
            sym("rot-order"),
            (xa_be_x64_ir_index_exact(rot_ir, vec![0, 21], 0) < xa_be_x64_ir_index_exact(rot_ir, vec![0, 20], 0))
        ),
        cons(sym("inv-copy"), xa_be_x64_ir_has_exact_op_p(inv_ir, vec![5, "l", 21])),
        cons(sym("inv-ret-dup"), (xa_be_x64_ir_count_op(inv_ir, 21, 0) == 2)),
        cons(sym("call-no-align"), (!(al_truthy(&(xa_be_x64_ir_has_op_p(call_ir, 51)))))),
        cons(sym("lea-cse"), (xa_be_x64_ir_count_op(lea_ir, 14, 0) == 1))
    ];
    if al_truthy(&(xa_be_x64_all_pairs_t(checks))) {
        true
    } else {
        checks
    }
}

/// Return true if every `(name . ok)` pair in `xs` has a truthy `cdr`.
pub fn xa_be_x64_all_pairs_t(xs: Val) -> Val {
    if xs.is_none() {
        true
    } else if (!al_truthy(&(tail(head(xs))))) {
        None
    } else {
        xa_be_x64_all_pairs_t(tail(xs))
    }
}

/// Self-test the steady-state -O2 machine passes on hand-built IR: branch-site stub hoisting (and its refusal when the
/// destination stays live around a `pause` spin loop), join-reload forwarding, runtime tail-call conversion, and
/// stack-guard sinking onto trap frames (refused when a call is reachable before any frame push). Returns t or the
/// name of the failing check.
pub fn xa_be_x64_steady_selftest(cmod0: Val) -> Val {
    let pro = vec![vec![0, "xfn_sst"], vec![18, 5], vec![1, 5, 4], vec![20, 0], vec![12, 4, 16]];
    let hoist_in = xa_append_fast(
        pro,
        vec![
            vec![0, ".L1"],
            vec![10, 0, 7],
            vec![5, "ne", ".Ls"],
            vec![4, 1, 5],
            vec![7, ".Lt"],
            vec![0, ".Ls"],
            vec![1, 1, 0],
            vec![7, ".Lt"],
            vec![0, ".Lt"],
            vec![1, 0, 1],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ]
    );
    let hoist_out = xa_be_x64_stub_hoist(hoist_in, None, None, -1000000000);
    let hoist_ok = if (xa_be_x64_ir_index_exact(hoist_out, vec![1, 1, 0], 0) == 6) {
        xa_be_x64_ir_has_exact_op_p(hoist_out, vec![5, "ne", ".Lt"])
    } else {
        None
    };
    let spin_in = xa_append_fast(
        pro,
        vec![
            vec![4, 0, 0],
            vec![4, 1, 0],
            vec![0, ".Lloop"],
            vec![16, 2, "xd_spin_flag"],
            vec![28, 2, 2],
            vec![5, "ne", ".Ls"],
            vec![75],
            vec![11, 1, 1],
            vec![10, 1, 256],
            vec![5, "l", ".Lloop"],
            vec![7, ".Lexit"],
            vec![0, ".Ls"],
            vec![4, 0, 1],
            vec![7, ".Lexit"],
            vec![0, ".Lexit"],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ]
    );
    let spin_out = xa_be_x64_stub_hoist(spin_in, None, None, -1000000000);
    let spin_ok = (spin_out == spin_in);
    let jrf_out = xa_be_x64_join_reload_fwd(
        xa_append_fast(
            pro,
            vec![
                vec![0, ".L1"],
                vec![3, 5, -24, 6],
                vec![10, 2, 32],
                vec![5, "g", ".Lj"],
                vec![11, 6, 8],
                vec![3, 5, -24, 6],
                vec![0, ".Lj"],
                vec![2, 0, 5, -24],
                vec![1, 4, 5],
                vec![19, 5],
                vec![21]
            ]
        )
    );
    let jrf_ok = if al_truthy(&(xa_be_x64_ir_has_exact_op_p(jrf_out, vec![1, 0, 6]))) {
        (!(al_truthy(&(xa_be_x64_ir_has_exact_op_p(jrf_out, vec![2, 0, 5, -24])))))
    } else {
        None
    };
    let rtc_in = vec![
        vec![0, "xfn_rtc"],
        vec![18, 5],
        vec![1, 5, 4],
        vec![20, 0],
        vec![18, 3],
        vec![9, "rt_b_cons"],
        vec![2, 3, 5, -16],
        vec![1, 4, 5],
        vec![19, 5],
        vec![21]
    ];
    let rtc_out = xa_be_x64_rt_tailcall(rtc_in, None);
    let rtc_ok = (
        (head(reverse(rtc_out)) == vec![7, "rt_b_cons"]) &&
        (
            (!(al_truthy(&(xa_be_x64_ir_has_op_p(rtc_out, 9))))) &&
            (
                (xa_be_x64_rt_tailcall(vec![vec![9, "rt_b_vec_ref"], vec![1, 4, 5], vec![19, 5], vec![21]], None) == vec![vec![9, "rt_b_vec_ref"], vec![1, 4, 5], vec![19, 5], vec![21]]) &&
                (
                    (xa_be_x64_rt_tailcall(
                        vec![vec![9, "rt_b_custom_unknown"], vec![1, 4, 5], vec![19, 5], vec![21]],
                        None
                    ) == vec![vec![9, "rt_b_custom_unknown"], vec![1, 4, 5], vec![19, 5], vec![21]]) &&
                    (
                        ((xa_be_x64_steady_prescan(rtc_in, None, None, None, 0) & 10) == 2) &&
                        ((xa_be_x64_steady_prescan(cons(vec![14, 7, 5, -40], rtc_in), None, None, None, 0) & 8) == 8)
                    )
                )
            )
        )
    );
    let gs_in = vec![
        vec![0, "xfn_gs"],
        vec![70, 11, 504],
        vec![22, 4, 11],
        vec![5, "be", "rt_sb_stack_err"],
        vec![28, 7, 7],
        vec![5, "e", ".Ltrap"],
        vec![1, 0, 7],
        vec![21],
        vec![0, ".Ltrap"],
        vec![18, 5],
        vec![1, 5, 4],
        vec![9, "rt_err_type"],
        vec![75]
    ];
    let gs_out = xa_be_x64_guard_sink(gs_in, cmod0);
    let gs_ok = (
        (xa_be_x64_ir_index_exact(gs_out, vec![70, 11, 504], 0) == 6) &&
        (nth(9, gs_out) == vec![18, 5])
    );
    let gs_call_in = vec![
        vec![0, "xfn_gs2"],
        vec![70, 11, 504],
        vec![22, 4, 11],
        vec![5, "be", "rt_sb_stack_err"],
        vec![28, 7, 7],
        vec![5, "e", ".Ltrap"],
        vec![9, "rt_b_cons"],
        vec![21],
        vec![0, ".Ltrap"],
        vec![18, 5],
        vec![1, 5, 4],
        vec![9, "rt_err_type"],
        vec![75]
    ];
    let gs_call_ok = (xa_be_x64_guard_sink(gs_call_in, cmod0) == gs_call_in);
    let gc_pro = vec![vec![0, "xfn_gc_hoist2"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![12, 4, 32]];
    let gc_in = xa_append_fast(
        gc_pro,
        vec![
            vec![0, ".L1"],
            vec![10, 0, 7],
            vec![5, "ne", ".Ls"],
            vec![9, "rt_alloc"],
            vec![3, 5, -16, 0],
            vec![7, ".Lt"],
            vec![0, ".Ls"],
            vec![3, 5, -16, 1],
            vec![7, ".Lt"],
            vec![0, ".Lt"],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ]
    );
    let gc_ok = (xa_be_x64_stub_hoist(gc_in, None, None, -1000000000) == gc_in);
    let raw_in = xa_append_fast(
        gc_pro,
        vec![
            vec![0, ".L1"],
            vec![10, 0, 7],
            vec![5, "ne", ".Ls"],
            vec![9, "rt_alloc"],
            vec![3, 5, -40, 0],
            vec![7, ".Lt"],
            vec![0, ".Ls"],
            vec![3, 5, -40, 1],
            vec![7, ".Lt"],
            vec![0, ".Lt"],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ]
    );
    let raw_ok = xa_be_x64_ir_has_exact_op_p(xa_be_x64_stub_hoist(raw_in, None, None, -1000000000), vec![5, "ne", ".Lt"]);
    let sib_ok = (
        al_eq(xa_be_x64_sh_slot_touch(vec![44, 0, 7, 5], -16, None), sym("use")) &&
        (
            al_eq(xa_be_x64_sh_slot_touch(vec![45, 7, 5, 0], -16, None), sym("use")) &&
            (
                al_eq(xa_be_x64_sh_slot_touch(vec![1, 4, 5], -16, None), sym("kill")) &&
                (
                    al_eq(xa_be_x64_sh_slot_touch(vec![9, "rt_alloc"], -16, true), sym("use")) &&
                    (xa_be_x64_sh_slot_touch(vec![9, "rt_alloc"], -40, None)).is_none()
                )
            )
        )
    );
    let grow_ok = if al_truthy(&(xa_be_x64_gs_grow_p(vec![11, 4, -8]))) {
        if al_truthy(&(xa_be_x64_gs_grow_p(vec![24, 4, 0]))) {
            if al_truthy(&(xa_be_x64_gs_grow_p(vec![14, 4, 4, -64]))) {
                if al_truthy(&(xa_be_x64_gs_grow_p(vec![72, 5, -16, 4]))) {
                    if al_truthy(&(xa_be_x64_gs_grow_p(vec![73, 5, -16, 4]))) {
                        if al_truthy(&(xa_be_x64_gs_grow_p(vec![177, 4]))) {
                            if al_truthy(&(xa_be_x64_sh_rbp_escape_p(vec![71, 70056, 5]))) {
                                (!(al_truthy(&(xa_be_x64_gs_grow_p(vec![11, 4, 8])))))
                            } else {
                                None
                            }
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    };
    let nl_slot_in = vec![
        vec![0, "xfn_nl_slot"],
        vec![18, 5],
        vec![1, 5, 4],
        vec![20, 0],
        vec![12, 4, 48],
        vec![3, 5, -40, 7],
        vec![0, ".L1"],
        vec![10, 6, 0],
        vec![5, "ne", ".Ls"],
        vec![10, 2, 10],
        vec![5, "ae", "xjtd_0"],
        vec![3, 5, -40, 1],
        vec![15, 11, "xjtbl_0"],
        vec![44, 11, 11, 2],
        vec![60, 11],
        vec![0, ".Ls"],
        vec![3, 5, -40, 8],
        vec![7, ".Lt"],
        vec![0, "xjtd_0"],
        vec![2, 0, 5, -40],
        vec![1, 4, 5],
        vec![19, 5],
        vec![21],
        vec![0, ".Lt"],
        vec![2, 0, 5, -40],
        vec![1, 4, 5],
        vec![19, 5],
        vec![21]
    ];
    let nl_slot_ok = (xa_be_x64_stub_hoist(nl_slot_in, None, None, -1000000000) == nl_slot_in);
    let nl_r11_in = vec![
        vec![0, "xfn_nl_r11"],
        vec![18, 5],
        vec![1, 5, 4],
        vec![20, 0],
        vec![12, 4, 16],
        vec![0, ".L1"],
        vec![10, 6, 0],
        vec![5, "ne", ".Ls"],
        vec![7, "xjtd_0"],
        vec![0, ".Ls"],
        vec![4, 11, 999],
        vec![7, ".Lt"],
        vec![0, "xjtd_0"],
        vec![1, 0, 11],
        vec![1, 4, 5],
        vec![19, 5],
        vec![21],
        vec![0, ".Lt"],
        vec![1, 0, 11],
        vec![1, 4, 5],
        vec![19, 5],
        vec![21]
    ];
    let nl_r11_ok = (xa_be_x64_stub_hoist(nl_r11_in, None, None, -1000000000) == nl_r11_in);
    let nl_gs_call_in = vec![
        vec![0, "xfn_nl_gsc"],
        vec![70, 11, 504],
        vec![22, 4, 11],
        vec![5, "be", "rt_sb_stack_err"],
        vec![10, 2, 10],
        vec![5, "ae", "xjtd_0"],
        vec![18, 5],
        vec![1, 5, 4],
        vec![20, 0],
        vec![12, 4, 16],
        vec![9, "rt_b_cons"],
        vec![1, 4, 5],
        vec![19, 5],
        vec![21],
        vec![0, "xjtd_0"],
        vec![9, "rt_b_cons"],
        vec![21]
    ];
    let nl_gs_call_ok = (xa_be_x64_guard_sink(nl_gs_call_in, cmod0) == nl_gs_call_in);
    let nl_gs_fl_in = vec![
        vec![0, "xfn_nl_gsf"],
        vec![70, 11, 504],
        vec![22, 4, 11],
        vec![5, "be", "rt_sb_stack_err"],
        vec![10, 7, 0],
        vec![5, "e", ".Lret"],
        vec![10, 6, 5],
        vec![18, 5],
        vec![1, 5, 4],
        vec![20, 0],
        vec![7, "xjtd_0"],
        vec![0, "xjtd_0"],
        vec![76, "g", 0, 7],
        vec![1, 4, 5],
        vec![19, 5],
        vec![21],
        vec![0, ".Lret"],
        vec![4, 0, 0],
        vec![21]
    ];
    let nl_gs_fl_ok = (xa_be_x64_guard_sink(nl_gs_fl_in, cmod0) == nl_gs_fl_in);
    let fx_oks = xa_be_x64_steady_selftest_fx(cmod0, gc_pro);
    let fx_guard_ok = nth(0, fx_oks);
    let fx_sete_ok = nth(1, fx_oks);
    let xt_ok = nth(2, fx_oks);
    let fx_groot_in = None;
    if (!al_truthy(&(hoist_ok))) {
        sym("stub-hoist")
    } else if (!al_truthy(&(spin_ok))) {
        sym("stub-hoist-spin-pause")
    } else if (!al_truthy(&(jrf_ok))) {
        sym("join-reload-fwd")
    } else if (!al_truthy(&(rtc_ok))) {
        sym("rt-tailcall")
    } else if (!al_truthy(&(gs_ok))) {
        sym("guard-sink")
    } else if (!al_truthy(&(gs_call_ok))) {
        sym("guard-sink-call-reach")
    } else if (!al_truthy(&(gc_ok))) {
        sym("stub-hoist-gc-root-slot")
    } else if (!al_truthy(&(raw_ok))) {
        sym("stub-hoist-raw-slot")
    } else if (!al_truthy(&(sib_ok))) {
        sym("slot-touch-sib-rbp")
    } else if (!al_truthy(&(grow_ok))) {
        sym("guard-sink-rsp-write")
    } else if (!al_truthy(&(nl_slot_ok))) {
        sym("stub-hoist-nonlocal-slot")
    } else if (!al_truthy(&(nl_r11_ok))) {
        sym("stub-hoist-nonlocal-r11")
    } else if (!al_truthy(&(nl_gs_call_ok))) {
        sym("guard-sink-nonlocal-call")
    } else if (!al_truthy(&(nl_gs_fl_ok))) {
        sym("guard-sink-nonlocal-flags")
    } else if (!al_truthy(&(fx_guard_ok))) {
        sym("stub-hoist-fx-guard-r1")
    } else if (!al_truthy(&(fx_sete_ok))) {
        sym("stub-hoist-sete-narrow")
    } else if (!al_truthy(&(xt_ok))) {
        sym("fix-ext-jcc-stripped-frame")
    } else if (!al_truthy(&(xa_be_x64_steady_ovf_r11_ok_p()))) {
        sym("tc-ovf-r11-dead-cfg")
    } else {
        true
    }
}

/// Verify `xa-be-x64-tc-ovf-leaf-fwd` drops trailing dead `(70 11 600)` across `test`/`jcc`, keeps live `r11`,
/// and never treats `bsr`/`bsf` (ops 78/139, destination unchanged on zero source on AMD) as killing `r11`.
// local
fn xa_be_x64_steady_ovf_r11_ok_p() -> Val {
    let ir_dead = vec![
        vec![0, "xfn_d"],
        vec![70, 11, 600],
        vec![3, 5, -96, 11],
        vec![150, 200, 0],
        vec![29, 7, 7],
        vec![5, "ne", ".Lt"],
        vec![2, 0, 5, -96],
        vec![21],
        vec![0, ".Lt"],
        vec![1, 6, 7],
        vec![9, "rt_err_i64_val"]
    ];
    let out_dead = xa_be_x64_tc_ovf_leaf_fwd(ir_dead);
    let ir_live = vec![
        vec![0, "xfn_l"],
        vec![70, 11, 600],
        vec![3, 5, -96, 11],
        vec![150, 200, 0],
        vec![29, 7, 7],
        vec![5, "ne", ".Lt"],
        vec![2, 0, 5, -96],
        vec![21],
        vec![0, ".Lt"],
        vec![1, 0, 11],
        vec![21]
    ];
    let out_live = xa_be_x64_tc_ovf_leaf_fwd(ir_live);
    let ir_bsr = vec![
        vec![0, "xfn_b"],
        vec![70, 11, 600],
        vec![3, 5, -96, 11],
        vec![78, 11, 7],
        vec![1, 0, 11],
        vec![21]
    ];
    let out_bsr = xa_be_x64_tc_ovf_leaf_fwd(ir_bsr);
    if (!(al_truthy(&(xa_be_x64_ir_has_exact_op_p(out_dead, vec![70, 11, 600]))))) {
        if al_truthy(&(xa_be_x64_ir_has_exact_op_p(out_dead, vec![70, 0, 600]))) {
            if al_truthy(&(xa_be_x64_ir_has_exact_op_p(out_live, vec![70, 11, 600]))) {
                if al_truthy(&(xa_be_x64_ir_has_exact_op_p(out_live, vec![70, 0, 600]))) {
                    if al_truthy(&(xa_be_x64_ir_has_exact_op_p(out_bsr, vec![70, 11, 600]))) {
                        (!(al_truthy(&(xa_be_x64_r11_dead_cfg_p(vec![vec![1, 0, 7]], HashMap::new(), None)))))
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// Fixnum-guard R1 preservation, sete-narrow refusal, and `xa-be-x64-fix-ext-jcc` stripped-frame xt tests; returns
/// `(fx-guard-ok fx-sete-ok xt-ok)` for `xa-be-x64-steady-selftest`.
pub fn xa_be_x64_steady_selftest_fx(cmod0: Val, gc_pro: Val) -> Val {
    let fx_groot_in = xa_append_fast(
        gc_pro,
        vec![
            vec![0, ".L1"],
            vec![1, 0, 7],
            vec![4, 11, 3],
            vec![37, 0, 11],
            vec![13, 0, 7],
            vec![5, "e", ".Ls"],
            vec![142, 5, -24, 7],
            vec![9, "rt_b_cons"],
            vec![7, ".Lt"],
            vec![0, ".Ls"],
            vec![3, 5, -24, 0],
            vec![7, ".Lt"],
            vec![0, ".Lt"],
            vec![9, "rt_b_cons"],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ]
    );
    let fx_or_in = xa_append_fast(
        gc_pro,
        vec![
            vec![0, ".L1"],
            vec![1, 0, 7],
            vec![25, 0, 6],
            vec![13, 0, 7],
            vec![5, "e", ".Ls"],
            vec![4, 8, 7],
            vec![9, "rt_b_cons"],
            vec![7, ".Lend"],
            vec![0, ".Ls"],
            vec![4, 8, 16],
            vec![7, ".Lt"],
            vec![0, ".Lt"],
            vec![3, 5, -24, 6],
            vec![9, "rt_b_cons"],
            vec![0, ".Lend"],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ]
    );
    let fx_and_in = xa_append_fast(
        gc_pro,
        vec![
            vec![0, ".L1"],
            vec![1, 0, 7],
            vec![31, 0, 7],
            vec![28, 0, 0],
            vec![5, "ne", ".Ls"],
            vec![4, 8, 7],
            vec![9, "rt_b_cons"],
            vec![7, ".Lend"],
            vec![0, ".Ls"],
            vec![4, 8, 16],
            vec![7, ".Lend"],
            vec![0, ".Lend"],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ]
    );
    let fx_rld_in = xa_append_fast(
        gc_pro,
        vec![
            vec![0, ".L1"],
            vec![3, 5, -56, 7],
            vec![2, 1, 5, -56],
            vec![13, 1, 7],
            vec![5, "e", ".Ls"],
            vec![4, 8, 7],
            vec![9, "rt_b_cons"],
            vec![7, ".Lend"],
            vec![0, ".Ls"],
            vec![4, 8, 16],
            vec![7, ".Lt"],
            vec![0, ".Lt"],
            vec![2, 0, 5, -56],
            vec![9, "rt_b_cons"],
            vec![0, ".Lend"],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ]
    );
    let fx_impl_in = xa_append_fast(
        gc_pro,
        vec![
            vec![0, ".L1"],
            vec![1, 0, 7],
            vec![1, 1, 0],
            vec![31, 1, 7],
            vec![140, "e", 2],
            vec![141, 2],
            vec![28, 2, 2],
            vec![5, "ne", ".Ls"],
            vec![4, 3, 7],
            vec![7, ".Lend"],
            vec![0, ".Ls"],
            vec![1, 3, 0],
            vec![7, ".Lt"],
            vec![0, ".Lt"],
            vec![9, "rt_b_cons"],
            vec![0, ".Lend"],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ]
    );
    let fx_impl2_in = xa_append_fast(
        gc_pro,
        vec![
            vec![0, ".L1"],
            vec![1, 6, 7],
            vec![4, 11, 3],
            vec![37, 6, 11],
            vec![1, 1, 6],
            vec![31, 1, 7],
            vec![140, "e", 2],
            vec![141, 2],
            vec![7, ".L2"],
            vec![0, ".L2"],
            vec![28, 2, 2],
            vec![5, "ne", ".Ls"],
            vec![4, 8, 7],
            vec![7, ".Lend"],
            vec![0, ".Ls"],
            vec![1, 8, 6],
            vec![7, ".Lt"],
            vec![0, ".Lt"],
            vec![3, 5, -24, 8],
            vec![9, "rt_b_cons"],
            vec![0, ".Lend"],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ]
    );
    let fx_rawslot_in = vec![
        vec![0, "xfn_p"],
        vec![18, 5],
        vec![1, 5, 4],
        vec![20, 4],
        vec![20, 7],
        vec![20, 7],
        vec![20, 7],
        vec![20, 7],
        vec![12, 4, 16],
        vec![0, ".L1"],
        vec![1, 0, 7],
        vec![4, 11, 3],
        vec![37, 0, 11],
        vec![13, 0, 7],
        vec![5, "e", ".Ls"],
        vec![3, 5, -56, 6],
        vec![9, "rt_b_cons"],
        vec![7, ".Lend"],
        vec![0, ".Ls"],
        vec![3, 5, -56, 0],
        vec![7, ".Lt"],
        vec![0, ".Lt"],
        vec![4, 2, 8],
        vec![2, 1, 5, -56],
        vec![3, 5, -40, 1],
        vec![9, "rt_b_cons"],
        vec![0, ".Lend"],
        vec![1, 4, 5],
        vec![19, 5],
        vec![21]
    ];
    let fx_guard_ok = (
        (xa_be_x64_stub_hoist(fx_groot_in, None, None, -1000000000) == fx_groot_in) &&
        (
            (xa_be_x64_stub_hoist(fx_or_in, None, None, -1000000000) == fx_or_in) &&
            (
                (xa_be_x64_stub_hoist(fx_and_in, None, None, -1000000000) == fx_and_in) &&
                (
                    (xa_be_x64_stub_hoist(fx_rld_in, None, None, -1000000000) == fx_rld_in) &&
                    (
                        (xa_be_x64_stub_hoist(fx_impl_in, None, None, -1000000000) == fx_impl_in) &&
                        (
                            (xa_be_x64_stub_hoist(fx_impl2_in, None, None, -1000000000) == fx_impl2_in) &&
                            (xa_be_x64_stub_hoist(fx_rawslot_in, None, None, -1000000000) == fx_rawslot_in)
                        )
                    )
                )
            )
        )
    );
    let fx_sete_g_in = xa_append_fast(
        gc_pro,
        vec![
            vec![0, ".L1"],
            vec![1, 0, 7],
            vec![1, 1, 0],
            vec![31, 1, 7],
            vec![140, "e", 2],
            vec![141, 2],
            vec![28, 2, 2],
            vec![5, "g", ".Ls"],
            vec![4, 3, 7],
            vec![7, ".Lend"],
            vec![0, ".Ls"],
            vec![1, 3, 0],
            vec![7, ".Lt"],
            vec![0, ".Lt"],
            vec![9, "rt_b_cons"],
            vec![0, ".Lend"],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ]
    );
    let fx_sete_ld_in = xa_append_fast(
        gc_pro,
        vec![
            vec![0, ".L1"],
            vec![1, 0, 7],
            vec![1, 1, 0],
            vec![31, 1, 7],
            vec![140, "e", 2],
            vec![141, 2],
            vec![28, 2, 2],
            vec![5, "ne", ".Ls"],
            vec![4, 3, 7],
            vec![7, ".Lend"],
            vec![0, ".Ls"],
            vec![2, 3, 5, -24],
            vec![7, ".Lt"],
            vec![0, ".Lt"],
            vec![9, "rt_b_cons"],
            vec![0, ".Lend"],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ]
    );
    let fx_sete_cmov_in = xa_append_fast(
        gc_pro,
        vec![
            vec![0, ".L1"],
            vec![1, 0, 7],
            vec![1, 1, 0],
            vec![31, 1, 7],
            vec![140, "e", 2],
            vec![141, 2],
            vec![7, ".L2"],
            vec![0, ".L2"],
            vec![76, "ne", 2, 6],
            vec![28, 2, 2],
            vec![5, "ne", ".Ls"],
            vec![4, 3, 7],
            vec![7, ".Lend"],
            vec![0, ".Ls"],
            vec![1, 3, 0],
            vec![7, ".Lt"],
            vec![0, ".Lt"],
            vec![9, "rt_b_cons"],
            vec![0, ".Lend"],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ]
    );
    let fx_sete_wk_in = xa_append_fast(
        gc_pro,
        vec![
            vec![0, ".L1"],
            vec![1, 0, 7],
            vec![1, 1, 0],
            vec![31, 1, 7],
            vec![140, "e", 2],
            vec![141, 2],
            vec![7, ".L2"],
            vec![0, ".L2"],
            vec![2, 0, 5, -24],
            vec![28, 2, 2],
            vec![5, "ne", ".Ls"],
            vec![4, 3, 7],
            vec![7, ".Lend"],
            vec![0, ".Ls"],
            vec![1, 3, 0],
            vec![7, ".Lt"],
            vec![0, ".Lt"],
            vec![9, "rt_b_cons"],
            vec![0, ".Lend"],
            vec![1, 4, 5],
            vec![19, 5],
            vec![21]
        ]
    );
    let fx_sete_ok = if al_truthy(&(xa_be_x64_ir_has_exact_op_p(xa_be_x64_stub_hoist(fx_sete_g_in, None, None, -1000000000), vec![5, "g", ".Lt"]))) {
        if al_truthy(&(xa_be_x64_ir_has_exact_op_p(xa_be_x64_stub_hoist(fx_sete_ld_in, None, None, -1000000000), vec![5, "ne", ".Lt"]))) {
            if al_truthy(&(xa_be_x64_ir_has_exact_op_p(xa_be_x64_stub_hoist(fx_sete_cmov_in, None, None, -1000000000), vec![5, "ne", ".Lt"]))) {
                xa_be_x64_ir_has_exact_op_p(xa_be_x64_stub_hoist(fx_sete_wk_in, None, None, -1000000000), vec![5, "ne", ".Lt"])
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    };
    let xt_in = vec![
        vec![0, "xfn_xt"],
        vec![28, 7, 7],
        vec![5, "e", ".Ltail"],
        vec![4, 0, 7],
        vec![21],
        vec![0, ".Ltail"],
        vec![7, "rt_b_map_get"]
    ];
    let xt_fr = vec![
        sym("x64-frame"),
        None,
        None,
        0,
        0,
        0,
        0,
        None,
        None,
        HashMap::new(),
        -32,
        -48,
        -64,
        -80,
        96,
        96,
        HashMap::new(),
        None,
        HashMap::new(),
        None,
        0,
        0,
        HashMap::new(),
        0,
        0,
        HashMap::new()
    ];
    let xt_ok = (
        (head(xa_be_x64_fix_ext_jcc(xt_in, xt_fr, cmod0, None)) == xt_in) &&
        (!(al_truthy(&(xa_be_x64_ir_has_exact_op_p(head(xa_be_x64_fix_ext_jcc(xt_in, xt_fr, cmod0, true)), vec![5, "e", ".Ltail"])))))
    );
    vec![fx_guard_ok, fx_sete_ok, xt_ok]
}

/// Self-test the x86-64 >4 KiB frame-sized stack guard emission (plus <=4 KiB 3-inst fast guard preservation)
/// and strict guard-checker enforcement of minimum frame size and skip-target matching.
pub fn xa_be_x64_guard_selftest(cmod0: Val) -> Val {
    let pr = xa_air_parse_str("(air-module x64_sg_mod (attrs privileged)\n                  (func bigf_alloca ((x i64)) -> (i64)\n                    (attrs (effects read write) (caps))\n                    (block entry ((x i64))\n                      (= (buf ptr) (l.alloca (i 8192)))\n                      (l.store (type i64) buf (i 0) x)\n                      (= (v i64) (l.load (type i64) buf (i 0)))\n                      (ret v)))\n                  (func smallf_alloca ((x i64)) -> (i64)\n                    (attrs (effects read write) (caps))\n                    (block entry ((x i64))\n                      (= (buf ptr) (l.alloca (i 64)))\n                      (l.store (type i64) buf (i 0) x)\n                      (= (v i64) (l.load (type i64) buf (i 0)))\n                      (ret v))))");
    let m = (if al_truthy(&(head(pr))) { tail(pr) } else { None });
    let fmap = map_put(map_put(HashMap::new(), "bigf_alloca", vec!["xfn_bigf_alloca", "xclo_bigf_alloca", 1]), "smallf_alloca", vec!["xfn_smallf_alloca", "xclo_smallf_alloca", 1]);
    let cr = if m.is_none() {
        xa_air_err("parse")
    } else {
        xa_be_x64_compile_mod_opts(m, fmap, cmod0, None, true)
    };
    let irs = (if al_truthy(&(xa_air_err_p(cr))) { None } else { nth(0, tail(cr)) });
    let big_ir = (if pairp(irs) { nth(0, irs) } else { None });
    let sml_ir = (if (pairp(irs) && pairp(tail(irs))) { nth(1, irs) } else { None });
    let bad_fast = xa_be_x64_check_ir_full(
        vec![
            vec![0, "xfn_bf"],
            vec![70, 11, 504],
            vec![22, 4, 11],
            vec![5, "be", "rt_sb_stack_err"],
            vec![21]
        ],
        None,
        0,
        None,
        8208
    );
    let bad_small = xa_be_x64_check_ir_full(
        vec![
            vec![0, "xfn_bs"],
            vec![70, 11, 504],
            vec![28, 11, 11],
            vec![5, "e", ".Lsg_0"],
            vec![11, 11, 4112],
            vec![5, "b", "rt_sb_stack_err"],
            vec![22, 4, 11],
            vec![5, "be", "rt_sb_stack_err"],
            vec![0, ".Lsg_0"],
            vec![21]
        ],
        None,
        0,
        None,
        8208
    );
    let bad_skip = xa_be_x64_check_ir_full(
        vec![
            vec![0, "xfn_bk"],
            vec![70, 11, 504],
            vec![28, 11, 11],
            vec![5, "e", ".Lwrong"],
            vec![11, 11, 8208],
            vec![5, "b", "rt_sb_stack_err"],
            vec![22, 4, 11],
            vec![5, "be", "rt_sb_stack_err"],
            vec![0, ".Lsg_0"],
            vec![21]
        ],
        None,
        0,
        None,
        8208
    );
    let ok_big = xa_be_x64_check_ir_full(
        vec![
            vec![0, "xfn_ok"],
            vec![70, 11, 504],
            vec![28, 11, 11],
            vec![5, "e", ".Lsg_0"],
            vec![11, 11, 8208],
            vec![5, "b", "rt_sb_stack_err"],
            vec![22, 4, 11],
            vec![5, "be", "rt_sb_stack_err"],
            vec![0, ".Lsg_0"],
            vec![21]
        ],
        None,
        0,
        None,
        8208
    );
    let ok_al16 = xa_be_x64_check_ir_full(vec![vec![51], vec![0, "rt_al16"], vec![21]], None, 0, true, 0);
    let ok_al32 = xa_be_x64_check_ir_full(vec![vec![191], vec![0, "rt_al32"], vec![21]], None, 0, true, 0);
    let bad_al = xa_be_x64_check_ir_full(vec![vec![51], vec![21]], None, 0, true, 0);
    let ok = if (!al_truthy(&(xa_air_err_p(cr)))) {
        if pairp(big_ir) {
            if al_truthy(&(xa_be_x64_chk_guard_at_p(tail(big_ir), 8208))) {
                if al_truthy(&(xa_be_x64_ir_has_exact_op_p(big_ir, vec![28, 11, 11]))) {
                    if al_truthy(&(xa_be_x64_ir_has_exact_op_p(big_ir, vec![5, "b", "rt_sb_stack_err"]))) {
                        if pairp(sml_ir) {
                            if al_truthy(&(xa_be_x64_chk_guard_at_p(tail(sml_ir), 0))) {
                                if (!(al_truthy(&(xa_be_x64_ir_has_exact_op_p(sml_ir, vec![28, 11, 11]))))) {
                                    if (!(al_truthy(&(xa_be_x64_ir_has_exact_op_p(sml_ir, vec![5, "b", "rt_sb_stack_err"]))))) {
                                        if head(bad_fast).is_none() {
                                            if head(bad_small).is_none() {
                                                if head(bad_skip).is_none() {
                                                    if al_truthy(&(head(ok_big))) {
                                                        if al_truthy(&(head(ok_al16))) {
                                                            (if al_truthy(&(head(ok_al32))) { head(bad_al).is_none() } else { None })
                                                        } else {
                                                            None
                                                        }
                                                    } else {
                                                        None
                                                    }
                                                } else {
                                                    None
                                                }
                                            } else {
                                                None
                                            }
                                        } else {
                                            None
                                        }
                                    } else {
                                        None
                                    }
                                } else {
                                    None
                                }
                            } else {
                                None
                            }
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    };
    if al_truthy(&(ok)) {
        true
    } else {
        vec![
            sym("cr"),
            (!al_truthy(&(xa_air_err_p(cr)))),
            sym("big"),
            (if pairp(big_ir) { xa_be_x64_chk_guard_at_p(tail(big_ir), 8208) } else { None }),
            sym("sml"),
            (if pairp(sml_ir) { xa_be_x64_chk_guard_at_p(tail(sml_ir), 0) } else { None }),
            sym("bf"),
            head(bad_fast),
            sym("bs"),
            head(bad_small),
            sym("bk"),
            head(bad_skip),
            sym("ok"),
            head(ok_big)
        ]
    }
}

/// Count post-prologue nil-scrub stores `(142 5 off 7)` (`off < -8`) appearing after the first local label.
// local
fn xa_be_x64_count_body_nil_scrubs(xs: Val, seen_lbl: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else {
        let ins = head(xs);
        let op = head(ins);
        let sl = if al_truthy(&(seen_lbl)) {
            seen_lbl
        } else {
            (if (op == 0) { xa_be_x64_peep_local_lbl_p(nth(1, ins)) } else { None })
        };
        let hit = if al_truthy(&(sl)) {
            ((op == 142) && ((nth(1, ins) == 5) && ((nth(2, ins) < -8) && (nth(3, ins) == 7))))
        } else {
            None
        };
        xa_be_x64_count_body_nil_scrubs(tail(xs), sl, (if al_truthy(&(hit)) { al_wrap((acc + 1)) } else { acc }))
    }
}

/// Verify loop-header dead GC-slot scrubbing declines fast RA (no backward liveness) and safepoint-free loops,
/// while still scrubbing dead assigned GC slots on allocating loops. Raises on failure.
pub fn xa_be_x64_backedge_scrub_selftest() -> Val {
    let src = "(air-module bs_scrub\n              (func f_pure_lp ((x val) (n i64)) -> (val)\n                (attrs (effects read write alloc move hp trap div) (caps))\n                (block entry ((x val) (n i64))\n                  (= (a val) (call.rt (sym rt_b_cons) x x))\n                  (= (b val) (call.rt (sym rt_b_cons) a x))\n                  (= (c val) (call.rt (sym rt_b_cons) b a))\n                  (= (d val) (call.rt (sym rt_b_cons) c b))\n                  (= (e val) (call.rt (sym rt_b_cons) d c))\n                  (= (f1 val) (call.rt (sym rt_b_cons) e a))\n                  (= (f2 val) (call.rt (sym rt_b_cons) f1 b))\n                  (= (f3 val) (call.rt (sym rt_b_cons) f2 c))\n                  (= (f4 val) (call.rt (sym rt_b_cons) f3 d))\n                  (jump (lh (i 0) (i 0))))\n                (block lh ((i i64) (acc i64)) (attrs loop-header)\n                  (= (c0 b1) (l.ge i n))\n                  (br c0 exit body))\n                (block body ()\n                  (= (ni i64) (l.add i (i 1)))\n                  (= (na i64) (l.xor acc ni))\n                  (jump (lh ni na)))\n                (block exit ()\n                  (= (r val) (call.rt (sym rt_b_cons) x x))\n                  (ret r)))\n              (func f_fast_edge ((x val) (n i64)) -> (val)\n                (attrs (effects read write alloc move hp trap div) (caps))\n                (block entry ((x val) (n i64))\n                  (= (k val) (call.rt (sym rt_b_cons) x x))\n                  (jump (lh (i 0) x)))\n                (block lh ((i i64) (acc val)) (attrs loop-header)\n                  (= (c b1) (l.ge i n))\n                  (br c exit body))\n                (block body ()\n                  (= (u val) (call.rt (sym rt_b_cons) acc acc))\n                  (= (ni i64) (l.add i (i 1)))\n                  (= (eq2 b1) (l.eq i (i 2)))\n                  (br eq2 (lh ni k) (lh ni u)))\n                (block exit ()\n                  (ret acc)))\n              (func f_alloc_lp ((x val) (n i64)) -> (val)\n                (attrs (effects read write alloc move hp trap div) (caps))\n                (block entry ((x val) (n i64))\n                  (jump (lh (i 0) x)))\n                (block lh ((i i64) (acc val)) (attrs loop-header)\n                  (= (c b1) (l.ge i n))\n                  (br c exit body))\n                (block body ()\n                  (= (t1 val) (call.rt (sym rt_b_cons) acc acc))\n                  (= (t2 val) (call.rt (sym rt_b_cons) t1 acc))\n                  (= (t3 val) (call.rt (sym rt_b_cons) t2 acc))\n                  (= (t4 val) (call.rt (sym rt_b_cons) t3 acc))\n                  (= (t5 val) (call.rt (sym rt_b_cons) t4 acc))\n                  (= (t6 val) (call.rt (sym rt_b_cons) t5 t1))\n                  (= (t7 val) (call.rt (sym rt_b_cons) t6 t2))\n                  (= (t8 val) (call.rt (sym rt_b_cons) t7 t3))\n                  (= (t9 val) (call.rt (sym rt_b_cons) t8 t4))\n                  (= (ni i64) (l.add i (i 1)))\n                  (jump (lh ni t9)))\n                (block exit ()\n                  (ret acc))))";
    let pr = xa_air_parse_str(src);
    let r_full = if al_truthy(&(head(pr))) {
        xa_be_x64_compile_mod(tail(pr), HashMap::new(), xa_cmod_new(), None)
    } else {
        xa_air_err("bs parse")
    };
    let r_fast = if al_truthy(&(head(pr))) {
        xa_be_x64_compile_mod(tail(pr), HashMap::new(), xa_cmod_new(), true)
    } else {
        xa_air_err("bs parse")
    };
    let irs_full = (if al_truthy(&(xa_air_err_p(r_full))) { None } else { nth(0, tail(r_full)) });
    let irs_fast = (if al_truthy(&(xa_air_err_p(r_fast))) { None } else { nth(0, tail(r_fast)) });
    if (pairp(irs_full) &&
        pairp(irs_fast) &&
        (xa_be_x64_count_body_nil_scrubs(nth(0, irs_full), None, 0) == 0) &&
        (xa_be_x64_count_body_nil_scrubs(nth(1, irs_fast), None, 0) == 0) &&
        (xa_be_x64_count_body_nil_scrubs(nth(2, irs_full), None, 0) > 0)) {
        true
    } else {
        panic!("{}", concat("x64 selftest: backedge scrub: ", (vec![
    (if al_truthy(&(xa_air_err_p(r_full))) { r_full } else { sym("ok") }),
    (if al_truthy(&(xa_air_err_p(r_fast))) { r_fast } else { sym("ok") }),
    (if pairp(irs_full) { xa_be_x64_count_body_nil_scrubs(nth(0, irs_full), None, 0) } else { -1 }),
    (if pairp(irs_fast) { xa_be_x64_count_body_nil_scrubs(nth(1, irs_fast), None, 0) } else { -1 }),
    (if pairp(irs_full) { xa_be_x64_count_body_nil_scrubs(nth(2, irs_full), None, 0) } else { -1 })
]).to_string()));
    }
}

/// Comprehensive built-in self-test covering runtime ABIs, full/fast RA codegen, SIMD/FP/atomics,
/// arenas/catches, privileged ops, SIB addressing, branch fusion, jump tables, and frameless retry.
/// Main entry point of x86-64 backend selftest: parses an AIR-L test module and cascades check batches.
pub fn xa_be_x64_selftest() -> Val {
    let _jtbl_mask_check = xa_be_x64_jtbl_mask_selftest();
    let _bs_scrub_check = xa_be_x64_backedge_scrub_selftest();
    let _peep_sext_check = xa_be_x64_peep_sext_selftest();
    let _peep_ctz_check = xa_be_x64_peep_ctz_selftest();
    let _rotate_check = xa_be_x64_rotate_selftest();
    let _mmio_check = xa_be_x64_mmio_selftest();
    let _crf_demote_check = xa_be_x64_crf_demote_selftest();
    let _nhr_harden_check = xa_be_x64_nhr_harden_selftest();
    let _dss_nhr_check = xa_be_x64_dss_nhr_selftest();
    let _vsib_check = xa_be_x64_vsib_selftest();
    let _raw_mv_peep_check = xa_be_x64_raw_mv_peep_selftest();
    let _noop_tmpsave_check = xa_be_x64_noop_tmpsave_selftest();
    let _word_abi_check = xa_word_abi_selftest();
    let abi_vec = xa_be_x64_rt_abi("rt_b_vec");
    let abi_cons = xa_be_x64_rt_abi("rt_b_cons");
    let abi_fxadd = xa_be_x64_rt_abi("rt_b_fx_add");
    let abi_vsum = xa_be_x64_rt_abi("rt_b_i64_vec_sum");
    let abi_auw = xa_be_x64_rt_abi("rt_arena_unwind_to");
    let abi_self = xa_be_x64_rt_abi("rt_b_self");
    let abi_unk = xa_be_x64_rt_abi("rt_b_custom_unknown");
    let abi_schk = xa_be_x64_rt_abi("rt_slice_chk");
    let abi_srstr = xa_be_x64_rt_abi("rt_str_range_to_str");
    let abi_srsym = xa_be_x64_rt_abi("rt_str_range_to_sym");
    let abi_mgsr = xa_be_x64_rt_abi("rt_map_get_str_range");
    let abi_sreq = xa_be_x64_rt_abi("rt_str_range_eq");
    let abi_nump = xa_be_x64_rt_abi("rt_b_numberp");
    let abi_v2i = xa_be_x64_rt_abi("rt_val_to_i64");
    let abi_i2v = xa_be_x64_rt_abi("rt_i64_to_val");
    let abi_fbox = xa_be_x64_rt_abi("rt_f64_box_slow");
    let abi_rst = xa_be_x64_rt_abi("rt_b_recv_stash_take");
    let abi_rsp = xa_be_x64_rt_abi("rt_b_recv_stash_put");
    let abi_rdl = xa_be_x64_rt_abi("rt_b_recv_deadline");
    let abi_rmb = xa_be_x64_rt_abi("rt_b_recv_mbox_raw");
    let abi_par = xa_be_x64_rt_abi("rt_b_par_run");
    let abi_fut = xa_be_x64_rt_abi("rt_b_future");
    let abi_frc = xa_be_x64_rt_abi("rt_b_force");
    let abi_spw = xa_be_x64_rt_abi("rt_b_spawn");
    let abi_snd = xa_be_x64_rt_abi("rt_b_send");
    let abi_rcv = xa_be_x64_rt_abi("rt_b_recv");
    let abi_rtm = xa_be_x64_rt_abi("rt_b_recv_timeout");
    let abi_mon = xa_be_x64_rt_abi("rt_b_monitor");
    let abi_pmp = xa_be_x64_rt_abi("rt_b_pmap");
    let abi_pmv = xa_be_x64_rt_abi("rt_b_pmap_vec");
    let abi_pfd = xa_be_x64_rt_abi("rt_b_pfold");
    let abi_hmc = xa_be_x64_rt_abi("rt_b_hmac_sha256");
    let hijack_fm = map_put(map_put(HashMap::new(), "__xa_b_bogus", vec!["xfn_evil2", "xclo_evil2", 1]), "__xa_b_car", vec!["xfn_evil", "xclo_evil", 1]);
    xa_be_x64_selftest_c2(vec![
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
}

/// Continuation #1 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks.
pub fn xa_be_x64_selftest_c2(s: Val) -> Val {
    let _jtbl_mask_check = s[0];
    let abi_vec = s[1];
    let abi_cons = s[2];
    let abi_fxadd = s[3];
    let abi_vsum = s[4];
    let abi_auw = s[5];
    let abi_self = s[6];
    let abi_unk = s[7];
    let abi_schk = s[8];
    let abi_srstr = s[9];
    let abi_srsym = s[10];
    let abi_mgsr = s[11];
    let abi_sreq = s[12];
    let abi_nump = s[13];
    let abi_v2i = s[14];
    let abi_i2v = s[15];
    let abi_fbox = s[16];
    let abi_rst = s[17];
    let abi_rsp = s[18];
    let abi_rdl = s[19];
    let abi_rmb = s[20];
    let abi_par = s[21];
    let abi_fut = s[22];
    let abi_frc = s[23];
    let abi_spw = s[24];
    let abi_snd = s[25];
    let abi_rcv = s[26];
    let abi_rtm = s[27];
    let abi_mon = s[28];
    let abi_pmp = s[29];
    let abi_pmv = s[30];
    let abi_pfd = s[31];
    let abi_hmc = s[32];
    let hijack_fm = s[33];
    let abi_ok = (
        (nth(2, abi_vec) == true) &&
        (
            al_eq(nth(5, abi_vec), sym("variadic")) &&
            (
                (nth(3, abi_vec) == true) &&
                (
                    (nth(2, abi_cons)).is_none() &&
                    (
                        al_eq(nth(5, abi_cons), sym("fixed")) &&
                        (
                            (nth(1, abi_cons) == 2) &&
                            (
                                (nth(2, abi_fxadd)).is_none() &&
                                (
                                    (nth(3, abi_fxadd)).is_none() &&
                                    (
                                        (nth(3, abi_vsum) == true) &&
                                        (
                                            (nth(3, abi_self) == true) &&
                                            (
                                                (nth(3, abi_auw)).is_none() &&
                                                (
                                                    (nth(2, abi_unk)).is_none() &&
                                                    (
                                                        (nth(3, abi_unk) == true) &&
                                                        (
                                                            (xa_list_len(nth(4, abi_unk)) == 25) &&
                                                            (
                                                                (nth(1, abi_schk) == 3) &&
                                                                (
                                                                    (nth(2, abi_schk)).is_none() &&
                                                                    (
                                                                        (nth(3, abi_schk)).is_none() &&
                                                                        (
                                                                            (nth(1, abi_srstr) == 3) &&
                                                                            (
                                                                                (nth(2, abi_srstr)).is_none() &&
                                                                                (
                                                                                    (nth(3, abi_srstr) == true) &&
                                                                                    (
                                                                                        (nth(1, abi_srsym) == 3) &&
                                                                                        (
                                                                                            (nth(2, abi_srsym)).is_none() &&
                                                                                            (
                                                                                                (nth(3, abi_srsym) == true) &&
                                                                                                (
                                                                                                    (nth(1, abi_mgsr) == 4) &&
                                                                                                    (
                                                                                                        (nth(2, abi_mgsr)).is_none() &&
                                                                                                        (
                                                                                                            (nth(3, abi_mgsr)).is_none() &&
                                                                                                            (
                                                                                                                (nth(1, abi_sreq) == 4) &&
                                                                                                                (
                                                                                                                    (nth(2, abi_sreq)).is_none() &&
                                                                                                                    (
                                                                                                                        (nth(3, abi_sreq)).is_none() &&
                                                                                                                        (
                                                                                                                            (nth(1, abi_nump) == 1) &&
                                                                                                                            (
                                                                                                                                (nth(2, abi_nump)).is_none() &&
                                                                                                                                (
                                                                                                                                    (nth(3, abi_nump)).is_none() &&
                                                                                                                                    (
                                                                                                                                        (nth(1, abi_v2i) == 1) &&
                                                                                                                                        (
                                                                                                                                            (nth(2, abi_v2i)).is_none() &&
                                                                                                                                            (
                                                                                                                                                (nth(3, abi_v2i)).is_none() &&
                                                                                                                                                (
                                                                                                                                                    (nth(1, abi_i2v) == 1) &&
                                                                                                                                                    (
                                                                                                                                                        (nth(2, abi_i2v)).is_none() &&
                                                                                                                                                        (
                                                                                                                                                            (nth(3, abi_i2v) == true) &&
                                                                                                                                                            (
                                                                                                                                                                (nth(1, abi_fbox) == 1) &&
                                                                                                                                                                (
                                                                                                                                                                    (nth(2, abi_fbox)).is_none() &&
                                                                                                                                                                    (
                                                                                                                                                                        (nth(3, abi_fbox) == true) &&
                                                                                                                                                                        (
                                                                                                                                                                            (nth(1, abi_rst) == 0) &&
                                                                                                                                                                            (
                                                                                                                                                                                (nth(2, abi_rst)).is_none() &&
                                                                                                                                                                                (
                                                                                                                                                                                    (nth(3, abi_rst)).is_none() &&
                                                                                                                                                                                    (
                                                                                                                                                                                        (nth(1, abi_rsp) == 1) &&
                                                                                                                                                                                        (
                                                                                                                                                                                            (nth(2, abi_rsp)).is_none() &&
                                                                                                                                                                                            (
                                                                                                                                                                                                (nth(3, abi_rsp)).is_none() &&
                                                                                                                                                                                                (
                                                                                                                                                                                                    (nth(1, abi_rdl) == 1) &&
                                                                                                                                                                                                    (
                                                                                                                                                                                                        (nth(2, abi_rdl)).is_none() &&
                                                                                                                                                                                                        (
                                                                                                                                                                                                            (nth(3, abi_rdl)).is_none() &&
                                                                                                                                                                                                            (
                                                                                                                                                                                                                (nth(1, abi_rmb) == 1) &&
                                                                                                                                                                                                                (
                                                                                                                                                                                                                    (nth(2, abi_rmb)).is_none() &&
                                                                                                                                                                                                                    (
                                                                                                                                                                                                                        (nth(3, abi_rmb) == true) &&
                                                                                                                                                                                                                        (
                                                                                                                                                                                                                            (nth(1, abi_par) == 1) &&
                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                (nth(2, abi_par)).is_none() &&
                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                    (nth(3, abi_par) == true) &&
                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                        (nth(1, abi_fut) == 1) &&
                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                            (nth(2, abi_fut)).is_none() &&
                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                (nth(3, abi_fut) == true) &&
                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                    (nth(1, abi_frc) == 1) &&
                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                        (nth(2, abi_frc)).is_none() &&
                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                            (nth(3, abi_frc) == true) &&
                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                (nth(1, abi_spw) == 2) &&
                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                    (nth(2, abi_spw)).is_none() &&
                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                        (nth(3, abi_spw) == true) &&
                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                            (nth(1, abi_snd) == 2) &&
                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                (nth(2, abi_snd)).is_none() &&
                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                    (nth(3, abi_snd) == true) &&
                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                        (nth(1, abi_rcv) == 0) &&
                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                            (nth(2, abi_rcv)).is_none() &&
                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                (nth(3, abi_rcv) == true) &&
                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                    (nth(1, abi_rtm) == 1) &&
                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                        (nth(2, abi_rtm)).is_none() &&
                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                            (nth(3, abi_rtm) == true) &&
                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                (nth(1, abi_mon) == 1) &&
                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                    (nth(2, abi_mon)).is_none() &&
                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                        (nth(3, abi_mon) == true) &&
                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                            (nth(1, abi_pmp) == 2) &&
                                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                                (nth(2, abi_pmp)).is_none() &&
                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                    (nth(3, abi_pmp) == true) &&
                                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                                        (nth(1, abi_pmv) == 2) &&
                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                            (nth(2, abi_pmv)).is_none() &&
                                                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                                                (nth(3, abi_pmv) == true) &&
                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                    (nth(1, abi_pfd) == 4) &&
                                                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                                                        (nth(2, abi_pfd)).is_none() &&
                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                            (nth(3, abi_pfd) == true) &&
                                                                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                                                                (nth(1, abi_hmc) == 2) &&
                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                    (nth(2, abi_hmc)).is_none() &&
                                                                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                                                                        (nth(3, abi_hmc) == true) &&
                                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                                            (xa_be_x64_clo_lbl("__xa_b_car", hijack_fm) == "rt_clo_car") &&
                                                                                                                                                                                                                                                                                                                                                                            (xa_be_x64_clo_lbl("__xa_b_bogus", hijack_fm)).is_none()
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
    );
    let air_src = xa_be_x64_selftest_air_src();
    let pr = xa_air_parse_str(air_src);
    let parsed_ok = head(pr);
    let mod_ir = (if al_truthy(&(parsed_ok)) { tail(pr) } else { None });
    let fn_lbl_map = {
        let m = HashMap::new();
        let m_2 = map_put(m, "helper", vec!["xfn_helper", "xclo_helper", 7]);
        let m_3 = map_put(m_2, "arith_ops", vec!["xfn_arith_ops", "xclo_arith_ops", 4]);
        let m_4 = map_put(m_3, "fp10_mix", vec!["xfn_fp10_mix", "xclo_fp10_mix", 11]);
        let m_5 = map_put(m_4, "simd_mem", vec!["xfn_simd_mem", "xclo_simd_mem", 2]);
        let m_6 = map_put(m_5, "arena_catch_mv", vec!["xfn_arena_catch_mv", "xclo_arena_catch_mv", 2]);
        let m_7 = map_put(m_6, "tc_catch", vec!["xfn_tc_catch", "xclo_tc_catch", 3]);
        let m_8 = map_put(m_7, "tail_fp_target", vec!["xfn_tail_fp_target", "xclo_tail_fp_target", 2]);
        let m_9 = map_put(m_8, "tail_fp_swap", vec!["xfn_tail_fp_swap", "xclo_tail_fp_swap", 2]);
        let m_10 = map_put(m_9, "tail_leaf", vec!["xfn_tail_leaf", "xclo_tail_leaf", 2]);
        let m_11 = map_put(m_10, "self_gc", vec!["xfn_self_gc", "xclo_self_gc", 1]);
        let m_12 = map_put(m_11, "m3_features", vec!["xfn_m3_features", "xclo_m3_features", 4]);
        m_12
    };
    let cmod0 = xa_cmod_new();
    let res_full = if al_truthy(&(parsed_ok)) {
        xa_be_x64_compile_mod(mod_ir, fn_lbl_map, cmod0, None)
    } else {
        xa_air_err("parse failed")
    };
    let res_fast = if al_truthy(&(parsed_ok)) {
        xa_be_x64_compile_mod(mod_ir, fn_lbl_map, cmod0, true)
    } else {
        xa_air_err("parse failed")
    };
    let full_ok = if (!al_truthy(&(xa_air_err_p(res_full)))) {
        xa_be_x64_check_all_fns_ir(nth(0, tail(res_full)), xa_air_mod_funcs(mod_ir))
    } else {
        None
    };
    let fast_ok = if (!al_truthy(&(xa_air_err_p(res_fast)))) {
        xa_be_x64_check_all_fns_ir(nth(0, tail(res_fast)), xa_air_mod_funcs(mod_ir))
    } else {
        None
    };
    let m3_ir = (if al_truthy(&(full_ok)) { head(reverse(nth(0, tail(res_full)))) } else { None });
    let arith_ir = (if al_truthy(&(full_ok)) { nth(1, nth(0, tail(res_full))) } else { None });
    let simd_ir = (if al_truthy(&(full_ok)) { nth(3, nth(0, tail(res_full))) } else { None });
    let leaf_ir = (if al_truthy(&(full_ok)) { nth(8, nth(0, tail(res_full))) } else { None });
    let self_gc_ir = (if al_truthy(&(full_ok)) { nth(9, nth(0, tail(res_full))) } else { None });
    xa_be_x64_selftest_c3(vec![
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
}

/// Continuation #2 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks.
pub fn xa_be_x64_selftest_c3(s: Val) -> Val {
    let _jtbl_mask_check = s[0];
    let abi_vec = s[1];
    let abi_cons = s[2];
    let abi_fxadd = s[3];
    let abi_vsum = s[4];
    let abi_auw = s[5];
    let abi_self = s[6];
    let abi_unk = s[7];
    let abi_schk = s[8];
    let abi_srstr = s[9];
    let abi_srsym = s[10];
    let abi_mgsr = s[11];
    let abi_sreq = s[12];
    let abi_nump = s[13];
    let abi_v2i = s[14];
    let abi_i2v = s[15];
    let abi_fbox = s[16];
    let abi_rst = s[17];
    let abi_rsp = s[18];
    let abi_rdl = s[19];
    let abi_rmb = s[20];
    let abi_par = s[21];
    let abi_fut = s[22];
    let abi_frc = s[23];
    let abi_spw = s[24];
    let abi_snd = s[25];
    let abi_rcv = s[26];
    let abi_rtm = s[27];
    let abi_mon = s[28];
    let abi_pmp = s[29];
    let abi_pmv = s[30];
    let abi_pfd = s[31];
    let abi_hmc = s[32];
    let hijack_fm = s[33];
    let abi_ok = s[34];
    let air_src = s[35];
    let pr = s[36];
    let parsed_ok = s[37];
    let mod_ir = s[38];
    let fn_lbl_map = s[39];
    let cmod0 = s[40];
    let res_full = s[41];
    let res_fast = s[42];
    let full_ok = s[43];
    let fast_ok = s[44];
    let m3_ir = s[45];
    let arith_ir = s[46];
    let simd_ir = s[47];
    let leaf_ir = s[48];
    let self_gc_ir = s[49];
    let m3_checks = if al_truthy(&(full_ok)) {
        if al_truthy(&(xa_be_x64_ir_has_op_p(arith_ir, 161))) {
            if al_truthy(&(xa_be_x64_ir_has_op_p(arith_ir, 162))) {
                if (!(al_truthy(&(xa_be_x64_ir_has_op_p(arith_ir, 105))))) {
                    if al_truthy(&(xa_be_x64_ir_has_op_p(simd_ir, 110))) {
                        if (!(al_truthy(&(xa_be_x64_ir_has_op_p(simd_ir, 105))))) {
                            if (!(al_truthy(&(xa_be_x64_ir_has_op_p(leaf_ir, 76))))) {
                                if (!(al_truthy(&(xa_be_x64_ir_has_op_p(leaf_ir, 28))))) {
                                    if al_truthy(&(xa_be_x64_ir_has_op_p(m3_ir, 44))) {
                                        if al_truthy(&(xa_be_x64_ir_has_op_p(m3_ir, 60))) {
                                            if al_truthy(&(xa_be_x64_ir_has_op_p(m3_ir, 68))) {
                                                if al_truthy(&(xa_be_x64_ir_has_lbl_ref_p(m3_ir, "xpc_42_c"))) {
                                                    xa_be_x64_ir_has_lbl_ref_p(m3_ir, "xpc_42_t")
                                                } else {
                                                    None
                                                }
                                            } else {
                                                None
                                            }
                                        } else {
                                            None
                                        }
                                    } else {
                                        None
                                    }
                                } else {
                                    None
                                }
                            } else {
                                None
                            }
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    };
    let peep_ok = if al_truthy(&(full_ok)) {
        {
            let p0 = xa_peephole_for_mod(head(nth(0, tail(res_full))), nth(1, tail(res_full)));
            (pairp(p0) && (head(p0) == vec![0, "xfn_helper"]))
        }
    } else {
        None
    };
    let vb_src = "(air-module vb_mod\n              (func vb_test ((x val)) -> (val)\n                (attrs (effects) (caps))\n                (block entry ((x val))\n                  (= (w i64) (l.val.bits x))\n                  (= (y val) (l.fix.word w) (attr tag0 t))\n                  (ret y))))";
    let vb_pr = xa_air_parse_str(vb_src);
    let vb_res = if al_truthy(&(head(vb_pr))) {
        xa_be_x64_compile_fn(head(xa_air_mod_funcs(tail(vb_pr))), fn_lbl_map, HashMap::new(), cmod0, None)
    } else {
        xa_air_err("vb parse failed")
    };
    let vb_ok = if (!al_truthy(&(xa_air_err_p(vb_res)))) {
        if al_truthy(&(head(xa_be_x64_check_ir(nth(0, tail(vb_res)), None, 0)))) {
            (!(al_truthy(&(xa_be_x64_ir_has_op_p(nth(0, tail(vb_res)), 31)))))
        } else {
            None
        }
    } else {
        None
    };
    let cs_src = "(air-module cs_mod\n              (func cs_fn ((x val)) -> (val)\n                (attrs (effects read write alloc move hp) (caps))\n                (block entry ((x val))\n                  (= (me val) (h.const nil))\n                  (= (p val) (call.rt (sym rt_b_cons) me x))\n                  (= (r val) (call.rt (sym rt_b_cons) p me))\n                  (ret r))))";
    let cs_pr = xa_air_parse_str(cs_src);
    let cs_fn0 = (if al_truthy(&(head(cs_pr))) { head(xa_air_mod_funcs(tail(cs_pr))) } else { None });
    let cs_blk0 = (if cs_fn0.is_none() { None } else { xa_air_v_blk_at(xa_air_fn_blocks(cs_fn0), 0) });
    let cs_insts = if cs_blk0.is_none() {
        None
    } else {
        xa_air_list_to_vec(
            vec![
                xa_air_mk_inst(vec![vec!["me", "val"]], "l.clo.self", None, None, None, None),
                xa_air_v_inst_at(xa_air_blk_insts(cs_blk0), 1),
                xa_air_v_inst_at(xa_air_blk_insts(cs_blk0), 2)
            ]
        )
    };
    let cs_fn1 = if cs_fn0.is_none() {
        None
    } else {
        xa_air_mk_fn(
            xa_air_fn_name(cs_fn0),
            xa_air_fn_params(cs_fn0),
            xa_air_fn_rets(cs_fn0),
            xa_air_fn_effects(cs_fn0),
            xa_air_fn_caps(cs_fn0),
            xa_air_list_to_vec(
                vec![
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
    };
    let cs_res_full = if cs_fn1.is_none() {
        xa_air_err("cs parse")
    } else {
        xa_be_x64_compile_fn(cs_fn1, fn_lbl_map, HashMap::new(), cmod0, None)
    };
    let cs_res_fast = if cs_fn1.is_none() {
        xa_air_err("cs parse")
    } else {
        xa_be_x64_compile_fn(cs_fn1, fn_lbl_map, HashMap::new(), cmod0, true)
    };
    xa_be_x64_selftest_c4(vec![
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
}

/// Continuation #3 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks.
pub fn xa_be_x64_selftest_c4(s: Val) -> Val {
    let _jtbl_mask_check = s[0];
    let abi_vec = s[1];
    let abi_cons = s[2];
    let abi_fxadd = s[3];
    let abi_vsum = s[4];
    let abi_auw = s[5];
    let abi_self = s[6];
    let abi_unk = s[7];
    let abi_schk = s[8];
    let abi_srstr = s[9];
    let abi_srsym = s[10];
    let abi_mgsr = s[11];
    let abi_sreq = s[12];
    let abi_nump = s[13];
    let abi_v2i = s[14];
    let abi_i2v = s[15];
    let abi_fbox = s[16];
    let abi_rst = s[17];
    let abi_rsp = s[18];
    let abi_rdl = s[19];
    let abi_rmb = s[20];
    let abi_par = s[21];
    let abi_fut = s[22];
    let abi_frc = s[23];
    let abi_spw = s[24];
    let abi_snd = s[25];
    let abi_rcv = s[26];
    let abi_rtm = s[27];
    let abi_mon = s[28];
    let abi_pmp = s[29];
    let abi_pmv = s[30];
    let abi_pfd = s[31];
    let abi_hmc = s[32];
    let hijack_fm = s[33];
    let abi_ok = s[34];
    let air_src = s[35];
    let pr = s[36];
    let parsed_ok = s[37];
    let mod_ir = s[38];
    let fn_lbl_map = s[39];
    let cmod0 = s[40];
    let res_full = s[41];
    let res_fast = s[42];
    let full_ok = s[43];
    let fast_ok = s[44];
    let m3_ir = s[45];
    let arith_ir = s[46];
    let simd_ir = s[47];
    let leaf_ir = s[48];
    let self_gc_ir = s[49];
    let m3_checks = s[50];
    let peep_ok = s[51];
    let vb_src = s[52];
    let vb_pr = s[53];
    let vb_res = s[54];
    let vb_ok = s[55];
    let cs_src = s[56];
    let cs_pr = s[57];
    let cs_fn0 = s[58];
    let cs_blk0 = s[59];
    let cs_insts = s[60];
    let cs_fn1 = s[61];
    let cs_res_full = s[62];
    let cs_res_fast = s[63];
    let cs_ok = if (!al_truthy(&(xa_air_err_p(cs_res_full)))) {
        if (!al_truthy(&(xa_air_err_p(cs_res_fast)))) {
            if al_truthy(&(xa_be_x64_ir_has_pushi_p(nth(0, tail(cs_res_full))))) {
                if al_truthy(&(xa_be_x64_ir_has_pushi_p(nth(0, tail(cs_res_fast))))) {
                    if al_truthy(&(xa_be_x64_ir_has_r10_copy_p(nth(0, tail(cs_res_full))))) {
                        xa_be_x64_ir_has_r10_copy_p(nth(0, tail(cs_res_fast)))
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    };
    let par_cmod = make_xa_cmod(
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
    );
    let par_lbl_ok = (head(xa_be_x64_new_data_lbl("xjtbl_", vec![None, None, par_cmod])) == "_p2_xjtbl_1");
    let neg_chk = xa_be_x64_check_ir(vec![vec![0, "xfn_bad"], vec![21]], true, 2);
    let neg_ok = head(neg_chk).is_none();
    let h2_src = "(air-module h2_mod\n              (func h2_fn ((x val)) -> (val)\n                (attrs (effects) (caps))\n                (block entry ((x val))\n                  (= (c val) (h.const 576460752303423488))\n                  (= (w i64) (l.val.bits c))\n                  (= (s i64) (l.shl (i 1) w))\n                  (= (r i64) (l.rotr32 (i 305419896) w))\n                  (= (sm i64) (l.add s r))\n                  (= (sh i64) (l.shl sm (i 3)))\n                  (= (out val) (l.fix.word sh) (attr tag0 t))\n                  (ret out))))";
    let h2_pr = xa_air_parse_str(h2_src);
    let h2_opt = if al_truthy(&(head(h2_pr))) {
        xa_air_opt_l_fn(head(xa_air_mod_funcs(tail(h2_pr))))
    } else {
        None
    };
    let h2_res = if h2_opt.is_none() {
        xa_air_err("h2 parse failed")
    } else {
        xa_be_x64_compile_fn(h2_opt, fn_lbl_map, HashMap::new(), cmod0, None)
    };
    let h2_ok = if (!al_truthy(&(xa_air_err_p(h2_res)))) {
        head(xa_be_x64_check_ir(nth(0, tail(h2_res)), None, 0))
    } else {
        None
    };
    let self_counted_ok = (if al_truthy(&(full_ok)) { xa_be_x64_ir_has_pushi_p(self_gc_ir) } else { None });
    let priv_src = "(air-module priv_mod\n              (attrs privileged)\n              (func rt_priv_test ((x i64)) -> (val)\n                (attrs (effects read hp) noguard (entry \"rt_alias_test\"))\n                (block entry ((x i64))\n                  (= (hp i64) (l.hp.get))\n                  (= (hl i64) (l.hl.get))\n                  (= (fp i64) (l.fp.get))\n                  (= (p0 ptr) (l.i64.to.ptr hp))\n                  (= (p1 ptr) (l.ptr.add p0 (i 16)))\n                  (= (p2 ptr) (l.ptr.add p1 x))\n                  (= (a0 i64) (l.ptr.to.i64 p2))\n                  (= (sa i64) (l.sym.addr (sym rt_val_t)))\n                  (= (sum0 i64) (l.add a0 hl))\n                  (= (sum1 i64) (l.add sum0 fp))\n                  (= (sum2 i64) (l.add sum1 sa))\n                  (l.hp.set hp)\n                  (l.hl.set hl)\n                  (= (out val) (l.val.from.i64 sum2))\n                  (ret out))))";
    let priv_pr = xa_air_parse_str(priv_src);
    let priv_mod = (if al_truthy(&(head(priv_pr))) { tail(priv_pr) } else { None });
    let priv_nopriv_err = if priv_mod.is_none() {
        None
    } else {
        xa_air_err_p(xa_be_x64_compile_mod(priv_mod, fn_lbl_map, cmod0, None))
    };
    let priv_res_full = if priv_mod.is_none() {
        xa_air_err("priv parse")
    } else {
        xa_be_x64_compile_mod_opts(priv_mod, fn_lbl_map, cmod0, None, true)
    };
    xa_be_x64_selftest_c5(vec![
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
}

/// Continuation #4 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks.
pub fn xa_be_x64_selftest_c5(s: Val) -> Val {
    let _jtbl_mask_check = s[0];
    let abi_vec = s[1];
    let abi_cons = s[2];
    let abi_fxadd = s[3];
    let abi_vsum = s[4];
    let abi_auw = s[5];
    let abi_self = s[6];
    let abi_unk = s[7];
    let abi_schk = s[8];
    let abi_srstr = s[9];
    let abi_srsym = s[10];
    let abi_mgsr = s[11];
    let abi_sreq = s[12];
    let abi_nump = s[13];
    let abi_v2i = s[14];
    let abi_i2v = s[15];
    let abi_fbox = s[16];
    let abi_rst = s[17];
    let abi_rsp = s[18];
    let abi_rdl = s[19];
    let abi_rmb = s[20];
    let abi_par = s[21];
    let abi_fut = s[22];
    let abi_frc = s[23];
    let abi_spw = s[24];
    let abi_snd = s[25];
    let abi_rcv = s[26];
    let abi_rtm = s[27];
    let abi_mon = s[28];
    let abi_pmp = s[29];
    let abi_pmv = s[30];
    let abi_pfd = s[31];
    let abi_hmc = s[32];
    let hijack_fm = s[33];
    let abi_ok = s[34];
    let air_src = s[35];
    let pr = s[36];
    let parsed_ok = s[37];
    let mod_ir = s[38];
    let fn_lbl_map = s[39];
    let cmod0 = s[40];
    let res_full = s[41];
    let res_fast = s[42];
    let full_ok = s[43];
    let fast_ok = s[44];
    let m3_ir = s[45];
    let arith_ir = s[46];
    let simd_ir = s[47];
    let leaf_ir = s[48];
    let self_gc_ir = s[49];
    let m3_checks = s[50];
    let peep_ok = s[51];
    let vb_src = s[52];
    let vb_pr = s[53];
    let vb_res = s[54];
    let vb_ok = s[55];
    let cs_src = s[56];
    let cs_pr = s[57];
    let cs_fn0 = s[58];
    let cs_blk0 = s[59];
    let cs_insts = s[60];
    let cs_fn1 = s[61];
    let cs_res_full = s[62];
    let cs_res_fast = s[63];
    let cs_ok = s[64];
    let par_cmod = s[65];
    let par_lbl_ok = s[66];
    let neg_chk = s[67];
    let neg_ok = s[68];
    let h2_src = s[69];
    let h2_pr = s[70];
    let h2_opt = s[71];
    let h2_res = s[72];
    let h2_ok = s[73];
    let self_counted_ok = s[74];
    let priv_src = s[75];
    let priv_pr = s[76];
    let priv_mod = s[77];
    let priv_nopriv_err = s[78];
    let priv_res_full = s[79];
    let priv_res_fast = if priv_mod.is_none() {
        xa_air_err("priv parse")
    } else {
        xa_be_x64_compile_mod_opts(priv_mod, fn_lbl_map, cmod0, true, true)
    };
    let priv_ir_full = if al_truthy(&(xa_air_err_p(priv_res_full))) {
        None
    } else {
        head(nth(0, tail(priv_res_full)))
    };
    let priv_ir_fast = if al_truthy(&(xa_air_err_p(priv_res_fast))) {
        None
    } else {
        head(nth(0, tail(priv_res_fast)))
    };
    let priv_ok = if (!priv_mod.is_none()) {
        if al_truthy(&(priv_nopriv_err)) {
            if (!al_truthy(&(xa_air_err_p(priv_res_full)))) {
                if (!al_truthy(&(xa_air_err_p(priv_res_fast)))) {
                    if al_truthy(&(xa_be_x64_ir_has_lbl_def_p(priv_ir_full, "xfn_rt_priv_test"))) {
                        if al_truthy(&(xa_be_x64_ir_has_lbl_def_p(priv_ir_full, "rt_alias_test"))) {
                            if al_truthy(&(xa_be_x64_ir_has_lbl_def_p(priv_ir_fast, "xfn_rt_priv_test"))) {
                                if al_truthy(&(xa_be_x64_ir_has_lbl_def_p(priv_ir_fast, "rt_alias_test"))) {
                                    if (!(al_truthy(&(xa_be_x64_ir_has_op_p(priv_ir_full, 70))))) {
                                        if (!(al_truthy(&(xa_be_x64_ir_has_op_p(priv_ir_fast, 70))))) {
                                            if al_truthy(&(xa_be_x64_ir_has_lbl_ref_p(priv_ir_full, "rt_val_t"))) {
                                                if al_truthy(&(xa_be_x64_ir_has_lbl_ref_p(priv_ir_fast, "rt_val_t"))) {
                                                    if al_truthy(&(al_or(
                                                            xa_be_x64_ir_has_op_p(priv_ir_full, 11),
                                                            || al_or(xa_be_x64_ir_has_op_p(priv_ir_full, 14), || xa_be_x64_ir_has_op_p(priv_ir_full, 148))
                                                        ))) {
                                                        if al_truthy(&(al_or(
                                                                xa_be_x64_ir_has_op_p(priv_ir_fast, 11),
                                                                || al_or(xa_be_x64_ir_has_op_p(priv_ir_fast, 14), || xa_be_x64_ir_has_op_p(priv_ir_fast, 148))
                                                            ))) {
                                                            if al_truthy(&(al_or(xa_be_x64_ir_has_op_p(priv_ir_full, 23), || xa_be_x64_ir_has_op_p(priv_ir_full, 148)))) {
                                                                if al_truthy(&(al_or(xa_be_x64_ir_has_op_p(priv_ir_fast, 23), || xa_be_x64_ir_has_op_p(priv_ir_fast, 148)))) {
                                                                    if al_truthy(&(xa_be_x64_ir_has_mov_reg_p(priv_ir_full, 12))) {
                                                                        if al_truthy(&(xa_be_x64_ir_has_mov_reg_p(priv_ir_fast, 12))) {
                                                                            if al_truthy(&(xa_be_x64_ir_has_mov_reg_p(priv_ir_full, 13))) {
                                                                                if al_truthy(&(xa_be_x64_ir_has_mov_reg_p(priv_ir_fast, 13))) {
                                                                                    if al_truthy(&(xa_be_x64_ir_has_src_reg_p(priv_ir_full, 5))) {
                                                                                        if al_truthy(&(xa_be_x64_ir_has_src_reg_p(priv_ir_fast, 5))) {
                                                                                            if al_truthy(&(head(xa_be_x64_check_ir_opts(priv_ir_full, None, 0, true)))) {
                                                                                                head(xa_be_x64_check_ir_opts(priv_ir_fast, None, 0, true))
                                                                                            } else {
                                                                                                None
                                                                                            }
                                                                                        } else {
                                                                                            None
                                                                                        }
                                                                                    } else {
                                                                                        None
                                                                                    }
                                                                                } else {
                                                                                    None
                                                                                }
                                                                            } else {
                                                                                None
                                                                            }
                                                                        } else {
                                                                            None
                                                                        }
                                                                    } else {
                                                                        None
                                                                    }
                                                                } else {
                                                                    None
                                                                }
                                                            } else {
                                                                None
                                                            }
                                                        } else {
                                                            None
                                                        }
                                                    } else {
                                                        None
                                                    }
                                                } else {
                                                    None
                                                }
                                            } else {
                                                None
                                            }
                                        } else {
                                            None
                                        }
                                    } else {
                                        None
                                    }
                                } else {
                                    None
                                }
                            } else {
                                None
                            }
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    };
    let m4b_sys_ok = (
        (xa_be_x64_sys_num("fchmod") == 91) &&
        (
            (xa_be_x64_sys_num("prctl") == 157) &&
            (
                (xa_be_x64_sys_num("accept4") == 288) &&
                (
                    (xa_be_x64_sys_num("prlimit64") == 302) &&
                    (
                        (xa_be_x64_sys_num("seccomp") == 317) &&
                        ((xa_be_x64_sys_num("statx") == 332) && (xa_be_x64_sys_num("close_range") == 436))
                    )
                )
            )
        )
    );
    let m4b_src = "(air-module m4b_x64_mod (attrs privileged)\n              (func m4b_alloca_only ((n i64)) -> (i64)\n                (attrs (effects read write) (caps))\n                (block entry ((n i64))\n                  (= (buf0 ptr) (l.alloca (i 24)))\n                  (= (buf1 ptr) (l.alloca (i 16)))\n                  (l.store (type i64) buf0 (i 0) n)\n                  (l.store (type i64) buf1 (i 0) (i 7))\n                  (= (v0 i64) (l.load (type i64) buf0 (i 0)))\n                  (= (v1 i64) (l.load (type i64) buf1 (i 0)))\n                  (= (a0 i64) (l.ptr.to.i64 buf0))\n                  (= (a1 i64) (l.ptr.to.i64 buf1))\n                  (= (s0 i64) (l.add v0 v1))\n                  (= (s1 i64) (l.xor a0 a1))\n                  (= (out i64) (l.add s0 s1))\n                  (ret out)))\n              (func m4b_flush_only ((p i64) (n i64)) -> (i64)\n                (attrs (effects sync) (caps))\n                (block entry ((p i64) (n i64))\n                  (l.icache.flush p n)\n                  (ret n)))\n              (func m4b_sys ((p i64)) -> (i64)\n                (attrs (effects read write trap div sync) (caps io))\n                (block entry ((p i64))\n                  (= (buf ptr) (l.alloca (i 256)))\n                  (= (bi i64) (l.ptr.to.i64 buf))\n                  (= (s0 i64) (l.sys (sym prctl) (i 0) (i 0) (i 0) (i 0) (i 0)))\n                  (= (s1 i64) (l.sys (sym statx) (i -100) p (i 0) (i 0) bi))\n                  (= (s2 i64) (l.sys (sym seccomp) (i 0) (i 0) (i 0)))\n                  (= (r0 i64) (l.add s0 s1))\n                  (= (out i64) (l.add r0 s2))\n                  (ret out))))";
    xa_be_x64_selftest_c6(vec![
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
}

/// Continuation #5 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks.
pub fn xa_be_x64_selftest_c6(s: Val) -> Val {
    let _jtbl_mask_check = s[0];
    let abi_vec = s[1];
    let abi_cons = s[2];
    let abi_fxadd = s[3];
    let abi_vsum = s[4];
    let abi_auw = s[5];
    let abi_self = s[6];
    let abi_unk = s[7];
    let abi_schk = s[8];
    let abi_srstr = s[9];
    let abi_srsym = s[10];
    let abi_mgsr = s[11];
    let abi_sreq = s[12];
    let abi_nump = s[13];
    let abi_v2i = s[14];
    let abi_i2v = s[15];
    let abi_fbox = s[16];
    let abi_rst = s[17];
    let abi_rsp = s[18];
    let abi_rdl = s[19];
    let abi_rmb = s[20];
    let abi_par = s[21];
    let abi_fut = s[22];
    let abi_frc = s[23];
    let abi_spw = s[24];
    let abi_snd = s[25];
    let abi_rcv = s[26];
    let abi_rtm = s[27];
    let abi_mon = s[28];
    let abi_pmp = s[29];
    let abi_pmv = s[30];
    let abi_pfd = s[31];
    let abi_hmc = s[32];
    let hijack_fm = s[33];
    let abi_ok = s[34];
    let air_src = s[35];
    let pr = s[36];
    let parsed_ok = s[37];
    let mod_ir = s[38];
    let fn_lbl_map = s[39];
    let cmod0 = s[40];
    let res_full = s[41];
    let res_fast = s[42];
    let full_ok = s[43];
    let fast_ok = s[44];
    let m3_ir = s[45];
    let arith_ir = s[46];
    let simd_ir = s[47];
    let leaf_ir = s[48];
    let self_gc_ir = s[49];
    let m3_checks = s[50];
    let peep_ok = s[51];
    let vb_src = s[52];
    let vb_pr = s[53];
    let vb_res = s[54];
    let vb_ok = s[55];
    let cs_src = s[56];
    let cs_pr = s[57];
    let cs_fn0 = s[58];
    let cs_blk0 = s[59];
    let cs_insts = s[60];
    let cs_fn1 = s[61];
    let cs_res_full = s[62];
    let cs_res_fast = s[63];
    let cs_ok = s[64];
    let par_cmod = s[65];
    let par_lbl_ok = s[66];
    let neg_chk = s[67];
    let neg_ok = s[68];
    let h2_src = s[69];
    let h2_pr = s[70];
    let h2_opt = s[71];
    let h2_res = s[72];
    let h2_ok = s[73];
    let self_counted_ok = s[74];
    let priv_src = s[75];
    let priv_pr = s[76];
    let priv_mod = s[77];
    let priv_nopriv_err = s[78];
    let priv_res_full = s[79];
    let priv_res_fast = s[80];
    let priv_ir_full = s[81];
    let priv_ir_fast = s[82];
    let priv_ok = s[83];
    let m4b_sys_ok = s[84];
    let m4b_src = s[85];
    let m4b_pr = xa_air_parse_str(m4b_src);
    let m4b_mod = (if al_truthy(&(head(m4b_pr))) { tail(m4b_pr) } else { None });
    let m4b_res = if m4b_mod.is_none() {
        xa_air_err("m4b parse")
    } else {
        xa_be_x64_compile_mod_opts(m4b_mod, fn_lbl_map, cmod0, None, true)
    };
    let m4b_irs = (if al_truthy(&(xa_air_err_p(m4b_res))) { None } else { nth(0, tail(m4b_res)) });
    let m4b_al_ir = (if m4b_irs.is_none() { None } else { nth(0, m4b_irs) });
    let m4b_fl_ir = (if m4b_irs.is_none() { None } else { nth(1, m4b_irs) });
    let m4b_sy_ir = (if m4b_irs.is_none() { None } else { nth(2, m4b_irs) });
    let m4b_ok = if al_truthy(&(m4b_sys_ok)) {
        if (!m4b_mod.is_none()) {
            if (!al_truthy(&(xa_air_err_p(m4b_res)))) {
                if al_truthy(&(xa_be_x64_ir_has_op_p(m4b_al_ir, 18))) {
                    if al_truthy(&(xa_be_x64_ir_has_op_p(m4b_al_ir, 14))) {
                        if al_truthy(&(head(xa_be_x64_check_ir_opts(m4b_al_ir, None, 0, true)))) {
                            if (!(al_truthy(&(xa_be_x64_ir_has_op_p(m4b_fl_ir, 18))))) {
                                if al_truthy(&(head(xa_be_x64_check_ir_opts(m4b_fl_ir, None, 0, true)))) {
                                    if al_truthy(&(xa_be_x64_ir_has_op_p(m4b_sy_ir, 53))) {
                                        head(xa_be_x64_check_ir_opts(m4b_sy_ir, None, 0, true))
                                    } else {
                                        None
                                    }
                                } else {
                                    None
                                }
                            } else {
                                None
                            }
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    };
    let sh_fr = vec![
        sym("x64-frame"),
        None,
        None,
        0,
        0,
        0,
        0,
        None,
        None,
        HashMap::new(),
        -16,
        -24,
        -32,
        -40,
        48,
        48,
        HashMap::new(),
        None,
        HashMap::new(),
        None,
        0,
        0,
        HashMap::new(),
        0,
        0,
        HashMap::new()
    ];
    let sh_vm = map_put(map_put(HashMap::new(), "b", 1), "a", 0);
    let sh_lm = map_put(map_put(HashMap::new(), 1, "rax"), 0, "rcx");
    let sh_ir = reverse(
        nth(
            0,
            xa_be_x64_emit_shift(
                57,
                57,
                "shl",
                "i64",
                cons(sym("gpr"), 0),
                vec![sym("var"), "a"],
                vec![sym("var"), "b"],
                sh_lm,
                sh_vm,
                sh_fr,
                HashMap::new(),
                vec![None, None, cmod0]
            )
        )
    );
    let sh_ok = if al_truthy(&(xa_be_x64_ir_has_exact_op_p(sh_ir, vec![1, 11, 0]))) {
        if al_truthy(&(xa_be_x64_ir_has_exact_op_p(sh_ir, vec![1, 0, 1]))) {
            xa_be_x64_ir_has_exact_op_p(sh_ir, vec![1, 1, 11])
        } else {
            None
        }
    } else {
        None
    };
    let lim_ok = if al_truthy(&(xa_be_x64_mv_off_ok_p(7))) {
        if (!al_truthy(&(xa_be_x64_mv_off_ok_p(8)))) {
            if al_truthy(&(xa_be_x64_fp_ret_count_ok_p(8))) {
                if (!al_truthy(&(xa_be_x64_fp_ret_count_ok_p(9)))) {
                    if al_truthy(&(xa_be_x64_extra_arg_slot_ok_p(1023, sym("gpr")))) {
                        if (!(al_truthy(&(xa_be_x64_extra_arg_slot_ok_p(1024, sym("gpr")))))) {
                            if al_truthy(&(xa_be_x64_extra_arg_slot_ok_p(1022, sym("simd")))) {
                                (!(al_truthy(&(xa_be_x64_extra_arg_slot_ok_p(1023, sym("simd"))))))
                            } else {
                                None
                            }
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    };
    let sx_vm = map_put(map_put(map_put(map_put(map_put(map_put(map_put(HashMap::new(), "r12", 6), "sp", 5), "r13", 4), "bp", 3), "v", 2), "i", 1), "b", 0);
    let sx_lm = map_put(map_put(map_put(map_put(map_put(map_put(map_put(HashMap::new(), 6, "r12"), 5, "rsp"), 4, "r13"), 3, "rbp"), 2, "rdx"), 1, "rcx"), 0, "rax");
    let sx_l64 = reverse(
        nth(
            0,
            xa_be_x64_emit_loadx(
                cons(sym("gpr"), 2),
                vec![
                    vec![sym("imm-type"), "i64"],
                    vec![sym("var"), "b"],
                    vec![sym("var"), "i"],
                    vec![sym("imm-i"), 8],
                    vec![sym("imm-i"), 0]
                ],
                "i64",
                sx_lm,
                sx_vm,
                sh_fr,
                HashMap::new(),
                vec![None, None, cmod0]
            )
        )
    );
    let sx_l32 = reverse(
        nth(
            0,
            xa_be_x64_emit_loadx(
                cons(sym("gpr"), 2),
                vec![
                    vec![sym("imm-type"), "i32"],
                    vec![sym("var"), "b"],
                    vec![sym("var"), "i"],
                    vec![sym("imm-i"), 4],
                    vec![sym("imm-i"), 0]
                ],
                "i32",
                sx_lm,
                sx_vm,
                sh_fr,
                HashMap::new(),
                vec![None, None, cmod0]
            )
        )
    );
    let sx_l8 = reverse(
        nth(
            0,
            xa_be_x64_emit_loadx(
                cons(sym("gpr"), 2),
                vec![
                    vec![sym("imm-type"), "i8"],
                    vec![sym("var"), "b"],
                    vec![sym("var"), "i"],
                    vec![sym("imm-i"), 1],
                    vec![sym("imm-i"), 0]
                ],
                "i8",
                sx_lm,
                sx_vm,
                sh_fr,
                HashMap::new(),
                vec![None, None, cmod0]
            )
        )
    );
    let sx_s64 = reverse(
        nth(
            0,
            xa_be_x64_emit_storex(
                vec![
                    vec![sym("imm-type"), "i64"],
                    vec![sym("var"), "b"],
                    vec![sym("var"), "i"],
                    vec![sym("imm-i"), 8],
                    vec![sym("imm-i"), 0],
                    vec![sym("var"), "v"]
                ],
                HashMap::new(),
                sx_lm,
                sx_vm,
                sh_fr,
                HashMap::new(),
                vec![None, None, cmod0]
            )
        )
    );
    let sx_s32 = reverse(
        nth(
            0,
            xa_be_x64_emit_storex(
                vec![
                    vec![sym("imm-type"), "i32"],
                    vec![sym("var"), "b"],
                    vec![sym("var"), "i"],
                    vec![sym("imm-i"), 4],
                    vec![sym("imm-i"), 0],
                    vec![sym("var"), "v"]
                ],
                HashMap::new(),
                sx_lm,
                sx_vm,
                sh_fr,
                HashMap::new(),
                vec![None, None, cmod0]
            )
        )
    );
    let sx_s8 = reverse(
        nth(
            0,
            xa_be_x64_emit_storex(
                vec![
                    vec![sym("imm-type"), "i8"],
                    vec![sym("var"), "b"],
                    vec![sym("var"), "i"],
                    vec![sym("imm-i"), 1],
                    vec![sym("imm-i"), 0],
                    vec![sym("var"), "v"]
                ],
                HashMap::new(),
                sx_lm,
                sx_vm,
                sh_fr,
                HashMap::new(),
                vec![None, None, cmod0]
            )
        )
    );
    let sx_rbp = reverse(
        nth(
            0,
            xa_be_x64_emit_loadx(
                cons(sym("gpr"), 2),
                vec![
                    vec![sym("imm-type"), "i64"],
                    vec![sym("var"), "bp"],
                    vec![sym("var"), "i"],
                    vec![sym("imm-i"), 8],
                    vec![sym("imm-i"), 0]
                ],
                "i64",
                sx_lm,
                sx_vm,
                sh_fr,
                HashMap::new(),
                vec![None, None, cmod0]
            )
        )
    );
    let sx_r13 = reverse(
        nth(
            0,
            xa_be_x64_emit_loadx(
                cons(sym("gpr"), 2),
                vec![
                    vec![sym("imm-type"), "i64"],
                    vec![sym("var"), "r13"],
                    vec![sym("var"), "i"],
                    vec![sym("imm-i"), 8],
                    vec![sym("imm-i"), 0]
                ],
                "i64",
                sx_lm,
                sx_vm,
                sh_fr,
                HashMap::new(),
                vec![None, None, cmod0]
            )
        )
    );
    let sx_rsp = reverse(
        nth(
            0,
            xa_be_x64_emit_loadx(
                cons(sym("gpr"), 2),
                vec![
                    vec![sym("imm-type"), "i64"],
                    vec![sym("var"), "b"],
                    vec![sym("var"), "sp"],
                    vec![sym("imm-i"), 8],
                    vec![sym("imm-i"), 0]
                ],
                "i64",
                sx_lm,
                sx_vm,
                sh_fr,
                HashMap::new(),
                vec![None, None, cmod0]
            )
        )
    );
    let sx_r12 = reverse(
        nth(
            0,
            xa_be_x64_emit_loadx(
                cons(sym("gpr"), 2),
                vec![
                    vec![sym("imm-type"), "i64"],
                    vec![sym("var"), "b"],
                    vec![sym("var"), "r12"],
                    vec![sym("imm-i"), 8],
                    vec![sym("imm-i"), 0]
                ],
                "i64",
                sx_lm,
                sx_vm,
                sh_fr,
                HashMap::new(),
                vec![None, None, cmod0]
            )
        )
    );
    let sx_d16 = reverse(
        nth(
            0,
            xa_be_x64_emit_loadx(
                cons(sym("gpr"), 2),
                vec![
                    vec![sym("imm-type"), "i64"],
                    vec![sym("var"), "b"],
                    vec![sym("var"), "i"],
                    vec![sym("imm-i"), 8],
                    vec![sym("imm-i"), 16]
                ],
                "i64",
                sx_lm,
                sx_vm,
                sh_fr,
                HashMap::new(),
                vec![None, None, cmod0]
            )
        )
    );
    let sx_sd16 = reverse(
        nth(
            0,
            xa_be_x64_emit_storex(
                vec![
                    vec![sym("imm-type"), "i64"],
                    vec![sym("var"), "b"],
                    vec![sym("var"), "i"],
                    vec![sym("imm-i"), 8],
                    vec![sym("imm-i"), 16],
                    vec![sym("var"), "v"]
                ],
                HashMap::new(),
                sx_lm,
                sx_vm,
                sh_fr,
                HashMap::new(),
                vec![None, None, cmod0]
            )
        )
    );
    xa_be_x64_selftest_c7(vec![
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
}

/// Continuation #6 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks.
pub fn xa_be_x64_selftest_c7(s: Val) -> Val {
    let _jtbl_mask_check = s[0];
    let abi_vec = s[1];
    let abi_cons = s[2];
    let abi_fxadd = s[3];
    let abi_vsum = s[4];
    let abi_auw = s[5];
    let abi_self = s[6];
    let abi_unk = s[7];
    let abi_schk = s[8];
    let abi_srstr = s[9];
    let abi_srsym = s[10];
    let abi_mgsr = s[11];
    let abi_sreq = s[12];
    let abi_nump = s[13];
    let abi_v2i = s[14];
    let abi_i2v = s[15];
    let abi_fbox = s[16];
    let abi_rst = s[17];
    let abi_rsp = s[18];
    let abi_rdl = s[19];
    let abi_rmb = s[20];
    let abi_par = s[21];
    let abi_fut = s[22];
    let abi_frc = s[23];
    let abi_spw = s[24];
    let abi_snd = s[25];
    let abi_rcv = s[26];
    let abi_rtm = s[27];
    let abi_mon = s[28];
    let abi_pmp = s[29];
    let abi_pmv = s[30];
    let abi_pfd = s[31];
    let abi_hmc = s[32];
    let hijack_fm = s[33];
    let abi_ok = s[34];
    let air_src = s[35];
    let pr = s[36];
    let parsed_ok = s[37];
    let mod_ir = s[38];
    let fn_lbl_map = s[39];
    let cmod0 = s[40];
    let res_full = s[41];
    let res_fast = s[42];
    let full_ok = s[43];
    let fast_ok = s[44];
    let m3_ir = s[45];
    let arith_ir = s[46];
    let simd_ir = s[47];
    let leaf_ir = s[48];
    let self_gc_ir = s[49];
    let m3_checks = s[50];
    let peep_ok = s[51];
    let vb_src = s[52];
    let vb_pr = s[53];
    let vb_res = s[54];
    let vb_ok = s[55];
    let cs_src = s[56];
    let cs_pr = s[57];
    let cs_fn0 = s[58];
    let cs_blk0 = s[59];
    let cs_insts = s[60];
    let cs_fn1 = s[61];
    let cs_res_full = s[62];
    let cs_res_fast = s[63];
    let cs_ok = s[64];
    let par_cmod = s[65];
    let par_lbl_ok = s[66];
    let neg_chk = s[67];
    let neg_ok = s[68];
    let h2_src = s[69];
    let h2_pr = s[70];
    let h2_opt = s[71];
    let h2_res = s[72];
    let h2_ok = s[73];
    let self_counted_ok = s[74];
    let priv_src = s[75];
    let priv_pr = s[76];
    let priv_mod = s[77];
    let priv_nopriv_err = s[78];
    let priv_res_full = s[79];
    let priv_res_fast = s[80];
    let priv_ir_full = s[81];
    let priv_ir_fast = s[82];
    let priv_ok = s[83];
    let m4b_sys_ok = s[84];
    let m4b_src = s[85];
    let m4b_pr = s[86];
    let m4b_mod = s[87];
    let m4b_res = s[88];
    let m4b_irs = s[89];
    let m4b_al_ir = s[90];
    let m4b_fl_ir = s[91];
    let m4b_sy_ir = s[92];
    let m4b_ok = s[93];
    let sh_fr = s[94];
    let sh_vm = s[95];
    let sh_lm = s[96];
    let sh_ir = s[97];
    let sh_ok = s[98];
    let lim_ok = s[99];
    let sx_vm = s[100];
    let sx_lm = s[101];
    let sx_l64 = s[102];
    let sx_l32 = s[103];
    let sx_l8 = s[104];
    let sx_s64 = s[105];
    let sx_s32 = s[106];
    let sx_s8 = s[107];
    let sx_rbp = s[108];
    let sx_r13 = s[109];
    let sx_rsp = s[110];
    let sx_r12 = s[111];
    let sx_d16 = s[112];
    let sx_sd16 = s[113];
    let sx_ok = if al_truthy(&(xa_be_x64_ir_has_exact_op_p(sx_l64, vec![44, 2, 0, 1]))) {
        if (xa_list_len(sx_l64) == 1) {
            if al_truthy(&(xa_be_x64_ir_has_exact_op_p(sx_l32, vec![120, 2, 0, 1]))) {
                if (xa_be_x64_ir_count_op(sx_l32, 34, 0) == 0) {
                    if (xa_be_x64_ir_count_op(sx_l32, 36, 0) == 0) {
                        if al_truthy(&(xa_be_x64_ir_has_exact_op_p(sx_l8, vec![40, 2, 0, 1]))) {
                            if al_truthy(&(xa_be_x64_ir_has_exact_op_p(sx_s64, vec![45, 0, 1, 2]))) {
                                if (xa_list_len(sx_s64) == 1) {
                                    if al_truthy(&(xa_be_x64_ir_has_exact_op_p(sx_s32, vec![43, 0, 1, 2]))) {
                                        if (xa_list_len(sx_s32) == 1) {
                                            if al_truthy(&(xa_be_x64_ir_has_exact_op_p(sx_s8, vec![41, 0, 1, 2]))) {
                                                if (xa_list_len(sx_s8) == 1) {
                                                    if al_truthy(&(xa_be_x64_ir_has_exact_op_p(sx_rbp, vec![44, 2, 5, 1]))) {
                                                        if al_truthy(&(xa_be_x64_ir_has_exact_op_p(sx_r13, vec![44, 2, 13, 1]))) {
                                                            if (!(al_truthy(&(xa_be_x64_ir_has_op_p(sx_rsp, 44))))) {
                                                                if al_truthy(&(xa_be_x64_ir_has_exact_op_p(sx_rsp, vec![148, 11, 0, 11, 3, 0]))) {
                                                                    if al_truthy(&(head(xa_be_x64_check_ir_opts(
                                                                            cons(vec![0, "xfn_sx"], xa_append_fast(sx_rsp, vec![vec![21]])),
                                                                            None,
                                                                            0,
                                                                            true
                                                                        )))) {
                                                                        if al_truthy(&(xa_be_x64_ir_has_exact_op_p(sx_r12, vec![44, 2, 0, 12]))) {
                                                                            if (xa_list_len(sx_r12) == 1) {
                                                                                if al_truthy(&(xa_be_x64_ir_has_exact_op_p(sx_d16, vec![44, 2, 0, 1, 16]))) {
                                                                                    if al_truthy(&(xa_be_x64_ir_has_exact_op_p(sx_sd16, vec![45, 0, 1, 2, 16]))) {
                                                                                        if al_truthy(&(head(xa_be_x64_check_ir_opts(
                                                                                                cons(vec![0, "xfn_sx"], xa_append_fast(sx_rbp, vec![vec![21]])),
                                                                                                None,
                                                                                                0,
                                                                                                true
                                                                                            )))) {
                                                                                            head(xa_be_x64_check_ir_opts(
                                                                                                cons(vec![0, "xfn_sx"], xa_append_fast(sx_r13, vec![vec![21]])),
                                                                                                None,
                                                                                                0,
                                                                                                true
                                                                                            ))
                                                                                        } else {
                                                                                            None
                                                                                        }
                                                                                    } else {
                                                                                        None
                                                                                    }
                                                                                } else {
                                                                                    None
                                                                                }
                                                                            } else {
                                                                                None
                                                                            }
                                                                        } else {
                                                                            None
                                                                        }
                                                                    } else {
                                                                        None
                                                                    }
                                                                } else {
                                                                    None
                                                                }
                                                            } else {
                                                                None
                                                            }
                                                        } else {
                                                            None
                                                        }
                                                    } else {
                                                        None
                                                    }
                                                } else {
                                                    None
                                                }
                                            } else {
                                                None
                                            }
                                        } else {
                                            None
                                        }
                                    } else {
                                        None
                                    }
                                } else {
                                    None
                                }
                            } else {
                                None
                            }
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    };
    let r3_nogc_ok = (
        (nth(3, xa_be_x64_rt_abi("rt_b_lt"))).is_none() &&
        (
            (nth(3, xa_be_x64_rt_abi("rt_b_gt"))).is_none() &&
            (
                (nth(3, xa_be_x64_rt_abi("rt_b_le"))).is_none() &&
                (
                    (nth(3, xa_be_x64_rt_abi("rt_b_ge"))).is_none() &&
                    (
                        (nth(3, xa_be_x64_rt_abi("rt_b_num_eq"))).is_none() &&
                        (
                            (nth(3, xa_be_x64_rt_abi("rt_b_nth"))).is_none() &&
                            (
                                (nth(3, xa_be_x64_rt_abi("rt_f64_both"))).is_none() &&
                                (
                                    (nth(3, xa_be_x64_rt_abi("rt_big_cmp_abs"))).is_none() &&
                                    (
                                        (nth(3, xa_be_x64_rt_abi("rt_el_core"))).is_none() &&
                                        (
                                            (nth(3, xa_be_x64_rt_abi("rt_ryu_ent_mv"))).is_none() &&
                                            (
                                                (nth(3, xa_be_x64_rt_abi("rt_b_int")) == true) &&
                                                (
                                                    (nth(3, xa_be_x64_rt_abi("rt_b_f64_to_int")) == true) &&
                                                    (
                                                        (nth(3, xa_be_x64_rt_abi("rt_b_string_to_number")) == true) &&
                                                        (
                                                            (nth(3, xa_be_x64_rt_abi("rt_b_string_ref")) == true) &&
                                                            (nth(3, xa_be_x64_rt_abi("rt_b_elt")) == true)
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
    );
    let r3_src = "(air-module r3_mod\n              (func r3_clz_leaf ((x i64)) -> (i64)\n                (attrs (effects) (caps))\n                (block entry ((x i64))\n                  (= (z i64) (l.clz x))\n                  (ret z)))\n              (func r3_sel_leaf ((c b1) (a i64) (b i64)) -> (i64)\n                (attrs (effects) (caps))\n                (block entry ((c b1) (a i64) (b i64))\n                  (= (s i64) (l.select c a b))\n                  (ret s)))\n              (func r3_load_leaf ((p ptr)) -> (i64)\n                (attrs (effects read) (caps))\n                (block entry ((p ptr))\n                  (= (v i64) (l.load (type i64) p (i 8)))\n                  (= (w i64) (l.shl v (i 2)))\n                  (ret w)))\n              (func r3_bswap_fallback ((x i64)) -> (i64)\n                (attrs (effects trap) (caps))\n                (block entry ((x i64))\n                  (= (y i64) (l.bswap x))\n                  (= (z i64) (call r3_clz_leaf y))\n                  (ret z)))\n              (func r3_mem_ops ((d ptr) (s ptr) (n i64)) -> (i64)\n                (attrs (effects read write) (caps))\n                (block entry ((d ptr) (s ptr) (n i64))\n                  (l.memset d (i 65) n)\n                  (l.memcpy d s n)\n                  (ret n))))";
    let r3_pr = xa_air_parse_str(r3_src);
    xa_be_x64_selftest_c8(vec![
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
}

/// Continuation #7 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks.
pub fn xa_be_x64_selftest_c8(s: Val) -> Val {
    let _jtbl_mask_check = s[0];
    let abi_vec = s[1];
    let abi_cons = s[2];
    let abi_fxadd = s[3];
    let abi_vsum = s[4];
    let abi_auw = s[5];
    let abi_self = s[6];
    let abi_unk = s[7];
    let abi_schk = s[8];
    let abi_srstr = s[9];
    let abi_srsym = s[10];
    let abi_mgsr = s[11];
    let abi_sreq = s[12];
    let abi_nump = s[13];
    let abi_v2i = s[14];
    let abi_i2v = s[15];
    let abi_fbox = s[16];
    let abi_rst = s[17];
    let abi_rsp = s[18];
    let abi_rdl = s[19];
    let abi_rmb = s[20];
    let abi_par = s[21];
    let abi_fut = s[22];
    let abi_frc = s[23];
    let abi_spw = s[24];
    let abi_snd = s[25];
    let abi_rcv = s[26];
    let abi_rtm = s[27];
    let abi_mon = s[28];
    let abi_pmp = s[29];
    let abi_pmv = s[30];
    let abi_pfd = s[31];
    let abi_hmc = s[32];
    let hijack_fm = s[33];
    let abi_ok = s[34];
    let air_src = s[35];
    let pr = s[36];
    let parsed_ok = s[37];
    let mod_ir = s[38];
    let fn_lbl_map = s[39];
    let cmod0 = s[40];
    let res_full = s[41];
    let res_fast = s[42];
    let full_ok = s[43];
    let fast_ok = s[44];
    let m3_ir = s[45];
    let arith_ir = s[46];
    let simd_ir = s[47];
    let leaf_ir = s[48];
    let self_gc_ir = s[49];
    let m3_checks = s[50];
    let peep_ok = s[51];
    let vb_src = s[52];
    let vb_pr = s[53];
    let vb_res = s[54];
    let vb_ok = s[55];
    let cs_src = s[56];
    let cs_pr = s[57];
    let cs_fn0 = s[58];
    let cs_blk0 = s[59];
    let cs_insts = s[60];
    let cs_fn1 = s[61];
    let cs_res_full = s[62];
    let cs_res_fast = s[63];
    let cs_ok = s[64];
    let par_cmod = s[65];
    let par_lbl_ok = s[66];
    let neg_chk = s[67];
    let neg_ok = s[68];
    let h2_src = s[69];
    let h2_pr = s[70];
    let h2_opt = s[71];
    let h2_res = s[72];
    let h2_ok = s[73];
    let self_counted_ok = s[74];
    let priv_src = s[75];
    let priv_pr = s[76];
    let priv_mod = s[77];
    let priv_nopriv_err = s[78];
    let priv_res_full = s[79];
    let priv_res_fast = s[80];
    let priv_ir_full = s[81];
    let priv_ir_fast = s[82];
    let priv_ok = s[83];
    let m4b_sys_ok = s[84];
    let m4b_src = s[85];
    let m4b_pr = s[86];
    let m4b_mod = s[87];
    let m4b_res = s[88];
    let m4b_irs = s[89];
    let m4b_al_ir = s[90];
    let m4b_fl_ir = s[91];
    let m4b_sy_ir = s[92];
    let m4b_ok = s[93];
    let sh_fr = s[94];
    let sh_vm = s[95];
    let sh_lm = s[96];
    let sh_ir = s[97];
    let sh_ok = s[98];
    let lim_ok = s[99];
    let sx_vm = s[100];
    let sx_lm = s[101];
    let sx_l64 = s[102];
    let sx_l32 = s[103];
    let sx_l8 = s[104];
    let sx_s64 = s[105];
    let sx_s32 = s[106];
    let sx_s8 = s[107];
    let sx_rbp = s[108];
    let sx_r13 = s[109];
    let sx_rsp = s[110];
    let sx_r12 = s[111];
    let sx_d16 = s[112];
    let sx_sd16 = s[113];
    let sx_ok = s[114];
    let r3_nogc_ok = s[115];
    let r3_src = s[116];
    let r3_pr = s[117];
    let r3_mod = (if al_truthy(&(head(r3_pr))) { tail(r3_pr) } else { None });
    let r3_fn_map = {
        let m = HashMap::new();
        let m_2 = map_put(m, "r3_clz_leaf", vec!["xfn_r3_clz", "xclo_r3_clz", 1]);
        let m_3 = map_put(m_2, "r3_sel_leaf", vec!["xfn_r3_sel", "xclo_r3_sel", 3]);
        let m_4 = map_put(m_3, "r3_load_leaf", vec!["xfn_r3_load", "xclo_r3_load", 1]);
        let m_5 = map_put(m_4, "r3_bswap_fallback", vec!["xfn_r3_bswap", "xclo_r3_bswap", 1]);
        let m_6 = map_put(m_5, "r3_mem_ops", vec!["xfn_r3_mem", "xclo_r3_mem", 3]);
        m_6
    };
    let r3_res = if r3_mod.is_none() {
        xa_air_err("r3 parse")
    } else {
        xa_be_x64_compile_mod(r3_mod, r3_fn_map, cmod0, None)
    };
    let r3_irs = (if al_truthy(&(xa_air_err_p(r3_res))) { None } else { nth(0, tail(r3_res)) });
    let r3_clz_ir = (if r3_irs.is_none() { None } else { nth(0, r3_irs) });
    let r3_sel_ir = (if r3_irs.is_none() { None } else { nth(1, r3_irs) });
    let r3_load_ir = (if r3_irs.is_none() { None } else { nth(2, r3_irs) });
    let r3_bsw_ir = (if r3_irs.is_none() { None } else { nth(3, r3_irs) });
    let r3_mem_ir = (if r3_irs.is_none() { None } else { nth(4, r3_irs) });
    let sel_vm = map_put(map_put(map_put(HashMap::new(), "f", 2), "t", 1), "c", 0);
    let sel_lm_c = map_put(map_put(map_put(HashMap::new(), 2, "rdx"), 1, "rcx"), 0, "rax");
    let sel_c_alias = reverse(
        nth(
            0,
            xa_be_x64_emit_select(
                cons(sym("gpr"), 0),
                vec![sym("var"), "c"],
                vec![sym("var"), "t"],
                vec![sym("imm-i"), 9],
                sel_lm_c,
                sel_vm,
                sh_fr,
                HashMap::new(),
                vec![None, None, cmod0]
            )
        )
    );
    let sel_t_alias = reverse(
        nth(
            0,
            xa_be_x64_emit_select(
                cons(sym("gpr"), 1),
                vec![sym("var"), "c"],
                vec![sym("var"), "t"],
                vec![sym("imm-i"), 9],
                sel_lm_c,
                sel_vm,
                sh_fr,
                HashMap::new(),
                vec![None, None, cmod0]
            )
        )
    );
    let sel_f_alias = reverse(
        nth(
            0,
            xa_be_x64_emit_select(
                cons(sym("gpr"), 2),
                vec![sym("var"), "c"],
                vec![sym("imm-i"), 4],
                vec![sym("var"), "f"],
                sel_lm_c,
                sel_vm,
                sh_fr,
                HashMap::new(),
                vec![None, None, cmod0]
            )
        )
    );
    let sel_str_c = reverse(
        nth(
            0,
            xa_be_x64_emit_select(
                cons(sym("gpr"), 0),
                vec![sym("var"), "c"],
                vec![sym("imm-str"), "hi"],
                vec![sym("imm-nil")],
                sel_lm_c,
                sel_vm,
                sh_fr,
                HashMap::new(),
                vec![None, None, cmod0]
            )
        )
    );
    let clz_alias = reverse(
        nth(
            0,
            xa_be_x64_emit_clz_clean(
                cons(sym("gpr"), 0),
                vec![sym("var"), "c"],
                sel_lm_c,
                sel_vm,
                sh_fr,
                HashMap::new(),
                vec![None, None, cmod0]
            )
        )
    );
    let r3_ok = if al_truthy(&(r3_nogc_ok)) {
        if (!r3_mod.is_none()) {
            if (!al_truthy(&(xa_air_err_p(r3_res)))) {
                if al_truthy(&(xa_be_x64_check_all_fns_ir(r3_irs, xa_air_mod_funcs(r3_mod)))) {
                    if al_truthy(&(xa_be_x64_ir_has_op_p(r3_clz_ir, 139))) {
                        if al_truthy(&(xa_be_x64_ir_has_op_p(r3_clz_ir, 33))) {
                            if (!(al_truthy(&(xa_be_x64_ir_has_op_p(r3_clz_ir, 18))))) {
                                if al_truthy(&(xa_be_x64_ir_has_exact_op_p(clz_alias, vec![1, 11, 0]))) {
                                    if al_truthy(&(xa_be_x64_ir_has_exact_op_p(clz_alias, vec![4, 0, 127]))) {
                                        if al_truthy(&(xa_be_x64_ir_has_exact_op_p(clz_alias, vec![139, 11, 11]))) {
                                            if al_truthy(&(xa_be_x64_ir_has_exact_op_p(clz_alias, vec![76, "ne", 0, 11]))) {
                                                if al_truthy(&(xa_be_x64_ir_has_exact_op_p(r3_mem_ir, vec![4, 0, 72340172838076673]))) {
                                                    if al_truthy(&(xa_be_x64_ir_has_op_p(r3_mem_ir, 37))) {
                                                        if al_truthy(&(xa_be_x64_ir_has_exact_op_p(r3_mem_ir, vec![3, 7, 0, 0]))) {
                                                            if al_truthy(&(xa_be_x64_ir_has_op_p(r3_mem_ir, 39))) {
                                                                if al_truthy(&(xa_be_x64_ir_has_op_p(r3_mem_ir, 55))) {
                                                                    if al_truthy(&(xa_be_x64_ir_has_op_p(r3_mem_ir, 54))) {
                                                                        if al_truthy(&(xa_be_x64_ir_has_op_p(r3_sel_ir, 76))) {
                                                                            if (xa_be_x64_ir_count_op(r3_sel_ir, 5, 0) == 1) {
                                                                                if (!(al_truthy(&(xa_be_x64_ir_has_op_p(r3_sel_ir, 7))))) {
                                                                                    if (!(al_truthy(&(xa_be_x64_ir_has_op_p(r3_sel_ir, 18))))) {
                                                                                        if al_truthy(&(xa_be_x64_ir_has_exact_op_p(sel_c_alias, vec![28, 0, 0]))) {
                                                                                            if al_truthy(&(xa_be_x64_ir_has_exact_op_p(sel_c_alias, vec![76, "ne", 0, 1]))) {
                                                                                                if al_truthy(&(xa_be_x64_ir_has_exact_op_p(sel_t_alias, vec![76, "e", 1, 11]))) {
                                                                                                    if al_truthy(&(xa_be_x64_ir_has_exact_op_p(sel_f_alias, vec![76, "ne", 2, 11]))) {
                                                                                                        if al_truthy(&(xa_be_x64_ir_has_op_p(sel_str_c, 5))) {
                                                                                                            if (!(al_truthy(&(xa_be_x64_ir_has_op_p(r3_load_ir, 18))))) {
                                                                                                                xa_be_x64_ir_has_op_p(r3_bsw_ir, 18)
                                                                                                            } else {
                                                                                                                None
                                                                                                            }
                                                                                                        } else {
                                                                                                            None
                                                                                                        }
                                                                                                    } else {
                                                                                                        None
                                                                                                    }
                                                                                                } else {
                                                                                                    None
                                                                                                }
                                                                                            } else {
                                                                                                None
                                                                                            }
                                                                                        } else {
                                                                                            None
                                                                                        }
                                                                                    } else {
                                                                                        None
                                                                                    }
                                                                                } else {
                                                                                    None
                                                                                }
                                                                            } else {
                                                                                None
                                                                            }
                                                                        } else {
                                                                            None
                                                                        }
                                                                    } else {
                                                                        None
                                                                    }
                                                                } else {
                                                                    None
                                                                }
                                                            } else {
                                                                None
                                                            }
                                                        } else {
                                                            None
                                                        }
                                                    } else {
                                                        None
                                                    }
                                                } else {
                                                    None
                                                }
                                            } else {
                                                None
                                            }
                                        } else {
                                            None
                                        }
                                    } else {
                                        None
                                    }
                                } else {
                                    None
                                }
                            } else {
                                None
                            }
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    };
    let r4e_src = "(air-module r4e_mod\n              (func r4e_mcp_imm ((d ptr) (s ptr)) -> (i64)\n                (attrs (effects read write) (caps))\n                (block entry ((d ptr) (s ptr))\n                  (l.memcpy d s (i 15))\n                  (ret (i 15))))\n              (func r4e_call_clo_fast ((c val) (a val)) -> (val)\n                (attrs (effects read write alloc move hp trap div sync) (caps dyn))\n                (block entry ((c val) (a val))\n                  (= (r val) (call.clo c c a))\n                  (ret r))))";
    xa_be_x64_selftest_c9(vec![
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
}

/// Continuation #8 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks.
pub fn xa_be_x64_selftest_c9(s: Val) -> Val {
    let _jtbl_mask_check = s[0];
    let abi_vec = s[1];
    let abi_cons = s[2];
    let abi_fxadd = s[3];
    let abi_vsum = s[4];
    let abi_auw = s[5];
    let abi_self = s[6];
    let abi_unk = s[7];
    let abi_schk = s[8];
    let abi_srstr = s[9];
    let abi_srsym = s[10];
    let abi_mgsr = s[11];
    let abi_sreq = s[12];
    let abi_nump = s[13];
    let abi_v2i = s[14];
    let abi_i2v = s[15];
    let abi_fbox = s[16];
    let abi_rst = s[17];
    let abi_rsp = s[18];
    let abi_rdl = s[19];
    let abi_rmb = s[20];
    let abi_par = s[21];
    let abi_fut = s[22];
    let abi_frc = s[23];
    let abi_spw = s[24];
    let abi_snd = s[25];
    let abi_rcv = s[26];
    let abi_rtm = s[27];
    let abi_mon = s[28];
    let abi_pmp = s[29];
    let abi_pmv = s[30];
    let abi_pfd = s[31];
    let abi_hmc = s[32];
    let hijack_fm = s[33];
    let abi_ok = s[34];
    let air_src = s[35];
    let pr = s[36];
    let parsed_ok = s[37];
    let mod_ir = s[38];
    let fn_lbl_map = s[39];
    let cmod0 = s[40];
    let res_full = s[41];
    let res_fast = s[42];
    let full_ok = s[43];
    let fast_ok = s[44];
    let m3_ir = s[45];
    let arith_ir = s[46];
    let simd_ir = s[47];
    let leaf_ir = s[48];
    let self_gc_ir = s[49];
    let m3_checks = s[50];
    let peep_ok = s[51];
    let vb_src = s[52];
    let vb_pr = s[53];
    let vb_res = s[54];
    let vb_ok = s[55];
    let cs_src = s[56];
    let cs_pr = s[57];
    let cs_fn0 = s[58];
    let cs_blk0 = s[59];
    let cs_insts = s[60];
    let cs_fn1 = s[61];
    let cs_res_full = s[62];
    let cs_res_fast = s[63];
    let cs_ok = s[64];
    let par_cmod = s[65];
    let par_lbl_ok = s[66];
    let neg_chk = s[67];
    let neg_ok = s[68];
    let h2_src = s[69];
    let h2_pr = s[70];
    let h2_opt = s[71];
    let h2_res = s[72];
    let h2_ok = s[73];
    let self_counted_ok = s[74];
    let priv_src = s[75];
    let priv_pr = s[76];
    let priv_mod = s[77];
    let priv_nopriv_err = s[78];
    let priv_res_full = s[79];
    let priv_res_fast = s[80];
    let priv_ir_full = s[81];
    let priv_ir_fast = s[82];
    let priv_ok = s[83];
    let m4b_sys_ok = s[84];
    let m4b_src = s[85];
    let m4b_pr = s[86];
    let m4b_mod = s[87];
    let m4b_res = s[88];
    let m4b_irs = s[89];
    let m4b_al_ir = s[90];
    let m4b_fl_ir = s[91];
    let m4b_sy_ir = s[92];
    let m4b_ok = s[93];
    let sh_fr = s[94];
    let sh_vm = s[95];
    let sh_lm = s[96];
    let sh_ir = s[97];
    let sh_ok = s[98];
    let lim_ok = s[99];
    let sx_vm = s[100];
    let sx_lm = s[101];
    let sx_l64 = s[102];
    let sx_l32 = s[103];
    let sx_l8 = s[104];
    let sx_s64 = s[105];
    let sx_s32 = s[106];
    let sx_s8 = s[107];
    let sx_rbp = s[108];
    let sx_r13 = s[109];
    let sx_rsp = s[110];
    let sx_r12 = s[111];
    let sx_d16 = s[112];
    let sx_sd16 = s[113];
    let sx_ok = s[114];
    let r3_nogc_ok = s[115];
    let r3_src = s[116];
    let r3_pr = s[117];
    let r3_mod = s[118];
    let r3_fn_map = s[119];
    let r3_res = s[120];
    let r3_irs = s[121];
    let r3_clz_ir = s[122];
    let r3_sel_ir = s[123];
    let r3_load_ir = s[124];
    let r3_bsw_ir = s[125];
    let r3_mem_ir = s[126];
    let sel_vm = s[127];
    let sel_lm_c = s[128];
    let sel_c_alias = s[129];
    let sel_t_alias = s[130];
    let sel_f_alias = s[131];
    let sel_str_c = s[132];
    let clz_alias = s[133];
    let r3_ok = s[134];
    let r4e_src = s[135];
    let r4e_pr = xa_air_parse_str(r4e_src);
    let r4e_mod = (if al_truthy(&(head(r4e_pr))) { tail(r4e_pr) } else { None });
    let r4e_res = if r4e_mod.is_none() {
        xa_air_err("r4e parse")
    } else {
        xa_be_x64_compile_mod(r4e_mod, HashMap::new(), cmod0, None)
    };
    let r4e_irs = (if al_truthy(&(xa_air_err_p(r4e_res))) { None } else { nth(0, tail(r4e_res)) });
    let r4e_mcp_ir = (if r4e_irs.is_none() { None } else { nth(0, r4e_irs) });
    let r4e_clo_ir = (if r4e_irs.is_none() { None } else { nth(1, r4e_irs) });
    let r4e_ok = if (!r4e_mod.is_none()) {
        if (!al_truthy(&(xa_air_err_p(r4e_res)))) {
            if al_truthy(&(xa_be_x64_check_all_fns_ir(r4e_irs, xa_air_mod_funcs(r4e_mod)))) {
                if (!(al_truthy(&(xa_be_x64_ir_has_op_p(r4e_mcp_ir, 55))))) {
                    if (!(al_truthy(&(xa_be_x64_ir_has_op_p(r4e_mcp_ir, 54))))) {
                        if al_truthy(&(xa_be_x64_ir_has_exact_op_p(r4e_mcp_ir, vec![2, 11, 6, 0]))) {
                            if al_truthy(&(xa_be_x64_ir_has_exact_op_p(r4e_mcp_ir, vec![2, 1, 6, 7]))) {
                                if al_truthy(&(xa_be_x64_ir_has_exact_op_p(r4e_mcp_ir, vec![3, 7, 0, 11]))) {
                                    if al_truthy(&(xa_be_x64_ir_has_exact_op_p(r4e_mcp_ir, vec![3, 7, 7, 1]))) {
                                        if al_truthy(&(xa_be_x64_ir_has_cmp_imm_p(r3_mem_ir, 64))) {
                                            if al_truthy(&(xa_be_x64_ir_has_op_p(r3_mem_ir, 38))) {
                                                if al_truthy(&(xa_be_x64_ir_has_exact_op_p(r4e_clo_ir, vec![59, 11]))) {
                                                    xa_be_x64_ir_has_exact_op_p(r4e_clo_ir, vec![9, "rt_call_clo"])
                                                } else {
                                                    None
                                                }
                                            } else {
                                                None
                                            }
                                        } else {
                                            None
                                        }
                                    } else {
                                        None
                                    }
                                } else {
                                    None
                                }
                            } else {
                                None
                            }
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    };
    let abi_f64str = xa_be_x64_rt_abi("rt_f64_to_str_raw");
    let r5_src = "(air-module r5_mod\n              (func r5_ops ((p ptr) (x i64) (y i64)) -> (i64)\n                (attrs (effects read write div) (caps))\n                (block entry ((p ptr) (x i64) (y i64))\n                  (l.store (type i64) p (i 8) (i 0))\n                  (= (w16 i16) (l.load (type i16) p (i 16)))\n                  (l.store (type i16) p (i 16) w16)\n                  (= (w32 i32) (l.trunc x))\n                  (= (w32e i64) (l.sext w32))\n                  (= (m5 i64) (l.mul x (i 5)))\n                  (= (a3 i64) (l.add y w32e))\n                  (= (negp b1) (l.lt x (i 0)))\n                  (= (neg64 i64) (l.zext negp))\n                  (= (s0 i64) (l.add m5 a3))\n                  (= (s1 i64) (l.add s0 neg64))\n                  (jump (loop_hdr s1)))\n                (block loop_hdr ((k i64)) (attrs loop-header)\n                  (= (k1 i64) (l.sub k (i 1)))\n                  (= (done b1) (l.eq k1 (i 0)))\n                  (br done (exit_b k1) (loop_hdr k1)))\n                (block exit_b ((res i64))\n                  (ret res)))\n              (func r5_f64_str ((f f64)) -> (val)\n                (attrs (effects read write alloc move hp trap div) (caps))\n                (block entry ((f f64))\n                  (= (s val) (call.rt (sym rt_f64_to_str_raw) f))\n                  (ret s)))\n              (func r5_cret ((a0 val) (a1 val)) -> (val)\n                (attrs (effects read write move hp trap noreturn) (caps))\n                (block entry ((a0 val) (a1 val))\n                  (h.catch-ret a0 a1))))";
    let r5_pr = xa_air_parse_str(r5_src);
    let r5_mod = (if al_truthy(&(head(r5_pr))) { tail(r5_pr) } else { None });
    let r5_res = if r5_mod.is_none() {
        xa_air_err("r5 parse")
    } else {
        xa_be_x64_compile_mod(r5_mod, HashMap::new(), cmod0, None)
    };
    let r5_irs = (if al_truthy(&(xa_air_err_p(r5_res))) { None } else { nth(0, tail(r5_res)) });
    let r5_ops_ir = (if r5_irs.is_none() { None } else { nth(0, r5_irs) });
    let r5_f64_ir = (if r5_irs.is_none() { None } else { nth(1, r5_irs) });
    let r5_cr_ir = (if r5_irs.is_none() { None } else { nth(2, r5_irs) });
    let tc_auw_idx = xa_be_x64_ir_index_exact(r5_cr_ir, vec![9, "rt_arena_unwind_to"], 0);
    let tc_mvc_idx = xa_be_x64_ir_index_exact(r5_cr_ir, vec![71, 216, 11], 0);
    let tc_mvm_idx = xa_be_x64_ir_index_exact(r5_cr_ir, vec![71, 224, 10], 0);
    xa_be_x64_selftest_c10(vec![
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
}

/// Continuation #9 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks.
pub fn xa_be_x64_selftest_c10(s: Val) -> Val {
    let _jtbl_mask_check = s[0];
    let abi_vec = s[1];
    let abi_cons = s[2];
    let abi_fxadd = s[3];
    let abi_vsum = s[4];
    let abi_auw = s[5];
    let abi_self = s[6];
    let abi_unk = s[7];
    let abi_schk = s[8];
    let abi_srstr = s[9];
    let abi_srsym = s[10];
    let abi_mgsr = s[11];
    let abi_sreq = s[12];
    let abi_nump = s[13];
    let abi_v2i = s[14];
    let abi_i2v = s[15];
    let abi_fbox = s[16];
    let abi_rst = s[17];
    let abi_rsp = s[18];
    let abi_rdl = s[19];
    let abi_rmb = s[20];
    let abi_par = s[21];
    let abi_fut = s[22];
    let abi_frc = s[23];
    let abi_spw = s[24];
    let abi_snd = s[25];
    let abi_rcv = s[26];
    let abi_rtm = s[27];
    let abi_mon = s[28];
    let abi_pmp = s[29];
    let abi_pmv = s[30];
    let abi_pfd = s[31];
    let abi_hmc = s[32];
    let hijack_fm = s[33];
    let abi_ok = s[34];
    let air_src = s[35];
    let pr = s[36];
    let parsed_ok = s[37];
    let mod_ir = s[38];
    let fn_lbl_map = s[39];
    let cmod0 = s[40];
    let res_full = s[41];
    let res_fast = s[42];
    let full_ok = s[43];
    let fast_ok = s[44];
    let m3_ir = s[45];
    let arith_ir = s[46];
    let simd_ir = s[47];
    let leaf_ir = s[48];
    let self_gc_ir = s[49];
    let m3_checks = s[50];
    let peep_ok = s[51];
    let vb_src = s[52];
    let vb_pr = s[53];
    let vb_res = s[54];
    let vb_ok = s[55];
    let cs_src = s[56];
    let cs_pr = s[57];
    let cs_fn0 = s[58];
    let cs_blk0 = s[59];
    let cs_insts = s[60];
    let cs_fn1 = s[61];
    let cs_res_full = s[62];
    let cs_res_fast = s[63];
    let cs_ok = s[64];
    let par_cmod = s[65];
    let par_lbl_ok = s[66];
    let neg_chk = s[67];
    let neg_ok = s[68];
    let h2_src = s[69];
    let h2_pr = s[70];
    let h2_opt = s[71];
    let h2_res = s[72];
    let h2_ok = s[73];
    let self_counted_ok = s[74];
    let priv_src = s[75];
    let priv_pr = s[76];
    let priv_mod = s[77];
    let priv_nopriv_err = s[78];
    let priv_res_full = s[79];
    let priv_res_fast = s[80];
    let priv_ir_full = s[81];
    let priv_ir_fast = s[82];
    let priv_ok = s[83];
    let m4b_sys_ok = s[84];
    let m4b_src = s[85];
    let m4b_pr = s[86];
    let m4b_mod = s[87];
    let m4b_res = s[88];
    let m4b_irs = s[89];
    let m4b_al_ir = s[90];
    let m4b_fl_ir = s[91];
    let m4b_sy_ir = s[92];
    let m4b_ok = s[93];
    let sh_fr = s[94];
    let sh_vm = s[95];
    let sh_lm = s[96];
    let sh_ir = s[97];
    let sh_ok = s[98];
    let lim_ok = s[99];
    let sx_vm = s[100];
    let sx_lm = s[101];
    let sx_l64 = s[102];
    let sx_l32 = s[103];
    let sx_l8 = s[104];
    let sx_s64 = s[105];
    let sx_s32 = s[106];
    let sx_s8 = s[107];
    let sx_rbp = s[108];
    let sx_r13 = s[109];
    let sx_rsp = s[110];
    let sx_r12 = s[111];
    let sx_d16 = s[112];
    let sx_sd16 = s[113];
    let sx_ok = s[114];
    let r3_nogc_ok = s[115];
    let r3_src = s[116];
    let r3_pr = s[117];
    let r3_mod = s[118];
    let r3_fn_map = s[119];
    let r3_res = s[120];
    let r3_irs = s[121];
    let r3_clz_ir = s[122];
    let r3_sel_ir = s[123];
    let r3_load_ir = s[124];
    let r3_bsw_ir = s[125];
    let r3_mem_ir = s[126];
    let sel_vm = s[127];
    let sel_lm_c = s[128];
    let sel_c_alias = s[129];
    let sel_t_alias = s[130];
    let sel_f_alias = s[131];
    let sel_str_c = s[132];
    let clz_alias = s[133];
    let r3_ok = s[134];
    let r4e_src = s[135];
    let r4e_pr = s[136];
    let r4e_mod = s[137];
    let r4e_res = s[138];
    let r4e_irs = s[139];
    let r4e_mcp_ir = s[140];
    let r4e_clo_ir = s[141];
    let r4e_ok = s[142];
    let abi_f64str = s[143];
    let r5_src = s[144];
    let r5_pr = s[145];
    let r5_mod = s[146];
    let r5_res = s[147];
    let r5_irs = s[148];
    let r5_ops_ir = s[149];
    let r5_f64_ir = s[150];
    let r5_cr_ir = s[151];
    let tc_auw_idx = s[152];
    let tc_mvc_idx = s[153];
    let tc_mvm_idx = s[154];
    let wb_only_pr = xa_air_parse_str("(air-module wb_only_x64\n                (func wb ((p val) (v val)) -> (val)\n                  (attrs (effects write) (caps))\n                  (block entry ((p val) (v val))\n                    (l.store.wb (type val) p (i 7) v)\n                    (ret p))))");
    let wb_only_refs = if al_truthy(&(head(wb_only_pr))) {
        xa_air_rt_shake_scan_mod_fns(xa_air_mod_funcs(tail(wb_only_pr)), None)
    } else {
        None
    };
    let r5_cmp0 = reverse(
        nth(
            0,
            xa_be_x64_emit_cmp_b1(
                "l",
                cons(sym("gpr"), 0),
                vec![sym("var"), "b"],
                vec![sym("imm-i"), 0],
                sx_lm,
                sx_vm,
                sh_fr,
                HashMap::new(),
                vec![None, None, cmod0]
            )
        )
    );
    let r5_ok = if (nth(1, abi_f64str) == 1) {
        if (nth(2, abi_f64str)).is_none() {
            if (nth(3, abi_f64str) == true) {
                if (!r5_mod.is_none()) {
                    if (!al_truthy(&(xa_air_err_p(r5_res)))) {
                        if al_truthy(&(xa_be_x64_check_all_fns_ir(r5_irs, xa_air_mod_funcs(r5_mod)))) {
                            if (tc_auw_idx >= 0) {
                                if (tc_auw_idx < tc_mvc_idx) {
                                    if (tc_auw_idx < tc_mvm_idx) {
                                        if al_truthy(&(xa_air_rt_in_list_p("rt_rem_slot", wb_only_refs))) {
                                            if al_truthy(&(xa_be_x64_ir_has_exact_op_p(r5_cmp0, vec![28, 0, 0]))) {
                                                if al_truthy(&(xa_be_x64_ir_has_exact_op_p(r5_cmp0, vec![140, "s", 0]))) {
                                                    if al_truthy(&(xa_be_x64_ir_has_exact_op_p(r5_cmp0, vec![141, 0]))) {
                                                        if al_truthy(&(xa_be_x64_ir_has_op_p(r5_ops_ir, 140))) {
                                                            if al_truthy(&(xa_be_x64_ir_has_op_p(r5_ops_ir, 141))) {
                                                                if (!(al_truthy(&(xa_be_x64_ir_has_op_p(r5_ops_ir, 31))))) {
                                                                    if al_truthy(&(xa_be_x64_ir_has_op_p(r5_ops_ir, 142))) {
                                                                        if al_truthy(&(xa_be_x64_ir_has_op_p(r5_ops_ir, 143))) {
                                                                            if al_truthy(&(xa_be_x64_ir_has_op_p(r5_ops_ir, 144))) {
                                                                                if al_truthy(&(xa_be_x64_ir_has_op_p(r5_ops_ir, 145))) {
                                                                                    if al_truthy(&(xa_be_x64_ir_has_op_p(r5_ops_ir, 148))) {
                                                                                        if al_truthy(&(xa_be_x64_ir_has_exact_op_p(r5_ops_ir, vec![150, 224, 0]))) {
                                                                                            if al_truthy(&(xa_be_x64_ir_has_op_p(r5_ops_ir, 51))) {
                                                                                                if al_truthy(&(xa_be_x64_ir_has_exact_op_p(r5_f64_ir, vec![9, "rt_f64_to_str_raw"]))) {
                                                                                                    if (!(al_truthy(&(xa_be_x64_ir_has_op_p(r5_f64_ir, 80))))) {
                                                                                                        xa_be_x64_ir_has_exact_op_p(r5_f64_ir, vec![150, 224, 0])
                                                                                                    } else {
                                                                                                        None
                                                                                                    }
                                                                                                } else {
                                                                                                    None
                                                                                                }
                                                                                            } else {
                                                                                                None
                                                                                            }
                                                                                        } else {
                                                                                            None
                                                                                        }
                                                                                    } else {
                                                                                        None
                                                                                    }
                                                                                } else {
                                                                                    None
                                                                                }
                                                                            } else {
                                                                                None
                                                                            }
                                                                        } else {
                                                                            None
                                                                        }
                                                                    } else {
                                                                        None
                                                                    }
                                                                } else {
                                                                    None
                                                                }
                                                            } else {
                                                                None
                                                            }
                                                        } else {
                                                            None
                                                        }
                                                    } else {
                                                        None
                                                    }
                                                } else {
                                                    None
                                                }
                                            } else {
                                                None
                                            }
                                        } else {
                                            None
                                        }
                                    } else {
                                        None
                                    }
                                } else {
                                    None
                                }
                            } else {
                                None
                            }
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    };
    let bj_pr = xa_air_parse_str("(air-module bj_mod (attrs privileged)\n                     (func bj_bug ((a i64) (b i64)) -> (i64)\n                       (attrs (effects div) (caps))\n                       (block entry ((a i64) (b i64))\n                         (= (c b1) (l.lt a b))\n                         (jump (j c)))\n                       (block j ((p b1))\n                         (br p (exit c) (retry)))\n                       (block retry ()\n                         (= (t1 b1) (l.eq a a))\n                         (jump (j t1)))\n                       (block exit ((res b1))\n                         (= (z i64) (l.zext res))\n                         (ret z))))");
    let bj_mod = if al_truthy(&(head(bj_pr))) {
        tail(bj_pr)
    } else {
        panic!("{}", concat("bj parse: ", tail(bj_pr)))
    };
    let bj_fmap = map_put(HashMap::new(), "bj_bug", vec!["xfn_bj_bug", "xclo_bj_bug", 2]);
    let bj_res = xa_be_x64_compile_mod_opts(bj_mod, bj_fmap, cmod0, None, true);
    let bj_ir = (if al_truthy(&(xa_air_err_p(bj_res))) { None } else { nth(0, nth(0, tail(bj_res))) });
    let bi_and_ok = (xa_be_x64_and_test_info(
        xa_air_mk_inst(
            vec![vec!["t", "i64"]],
            "l.and",
            vec![vec![sym("var"), "x"], vec![sym("imm-i"), 7]],
            None,
            None,
            None
        ),
        xa_air_mk_inst(
            vec![vec!["c", "b1"]],
            "l.eq",
            vec![vec![sym("var"), "t"], vec![sym("imm-i"), -9223372036854775808]],
            None,
            None,
            None
        ),
        map_put(HashMap::new(), "t", 1),
        HashMap::new(),
        HashMap::new(),
        None
    )).is_none();
    xa_be_x64_selftest_c11(vec![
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
}

/// Continuation #10 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks.
pub fn xa_be_x64_selftest_c11(s: Val) -> Val {
    let _jtbl_mask_check = s[0];
    let abi_vec = s[1];
    let abi_cons = s[2];
    let abi_fxadd = s[3];
    let abi_vsum = s[4];
    let abi_auw = s[5];
    let abi_self = s[6];
    let abi_unk = s[7];
    let abi_schk = s[8];
    let abi_srstr = s[9];
    let abi_srsym = s[10];
    let abi_mgsr = s[11];
    let abi_sreq = s[12];
    let abi_nump = s[13];
    let abi_v2i = s[14];
    let abi_i2v = s[15];
    let abi_fbox = s[16];
    let abi_rst = s[17];
    let abi_rsp = s[18];
    let abi_rdl = s[19];
    let abi_rmb = s[20];
    let abi_par = s[21];
    let abi_fut = s[22];
    let abi_frc = s[23];
    let abi_spw = s[24];
    let abi_snd = s[25];
    let abi_rcv = s[26];
    let abi_rtm = s[27];
    let abi_mon = s[28];
    let abi_pmp = s[29];
    let abi_pmv = s[30];
    let abi_pfd = s[31];
    let abi_hmc = s[32];
    let hijack_fm = s[33];
    let abi_ok = s[34];
    let air_src = s[35];
    let pr = s[36];
    let parsed_ok = s[37];
    let mod_ir = s[38];
    let fn_lbl_map = s[39];
    let cmod0 = s[40];
    let res_full = s[41];
    let res_fast = s[42];
    let full_ok = s[43];
    let fast_ok = s[44];
    let m3_ir = s[45];
    let arith_ir = s[46];
    let simd_ir = s[47];
    let leaf_ir = s[48];
    let self_gc_ir = s[49];
    let m3_checks = s[50];
    let peep_ok = s[51];
    let vb_src = s[52];
    let vb_pr = s[53];
    let vb_res = s[54];
    let vb_ok = s[55];
    let cs_src = s[56];
    let cs_pr = s[57];
    let cs_fn0 = s[58];
    let cs_blk0 = s[59];
    let cs_insts = s[60];
    let cs_fn1 = s[61];
    let cs_res_full = s[62];
    let cs_res_fast = s[63];
    let cs_ok = s[64];
    let par_cmod = s[65];
    let par_lbl_ok = s[66];
    let neg_chk = s[67];
    let neg_ok = s[68];
    let h2_src = s[69];
    let h2_pr = s[70];
    let h2_opt = s[71];
    let h2_res = s[72];
    let h2_ok = s[73];
    let self_counted_ok = s[74];
    let priv_src = s[75];
    let priv_pr = s[76];
    let priv_mod = s[77];
    let priv_nopriv_err = s[78];
    let priv_res_full = s[79];
    let priv_res_fast = s[80];
    let priv_ir_full = s[81];
    let priv_ir_fast = s[82];
    let priv_ok = s[83];
    let m4b_sys_ok = s[84];
    let m4b_src = s[85];
    let m4b_pr = s[86];
    let m4b_mod = s[87];
    let m4b_res = s[88];
    let m4b_irs = s[89];
    let m4b_al_ir = s[90];
    let m4b_fl_ir = s[91];
    let m4b_sy_ir = s[92];
    let m4b_ok = s[93];
    let sh_fr = s[94];
    let sh_vm = s[95];
    let sh_lm = s[96];
    let sh_ir = s[97];
    let sh_ok = s[98];
    let lim_ok = s[99];
    let sx_vm = s[100];
    let sx_lm = s[101];
    let sx_l64 = s[102];
    let sx_l32 = s[103];
    let sx_l8 = s[104];
    let sx_s64 = s[105];
    let sx_s32 = s[106];
    let sx_s8 = s[107];
    let sx_rbp = s[108];
    let sx_r13 = s[109];
    let sx_rsp = s[110];
    let sx_r12 = s[111];
    let sx_d16 = s[112];
    let sx_sd16 = s[113];
    let sx_ok = s[114];
    let r3_nogc_ok = s[115];
    let r3_src = s[116];
    let r3_pr = s[117];
    let r3_mod = s[118];
    let r3_fn_map = s[119];
    let r3_res = s[120];
    let r3_irs = s[121];
    let r3_clz_ir = s[122];
    let r3_sel_ir = s[123];
    let r3_load_ir = s[124];
    let r3_bsw_ir = s[125];
    let r3_mem_ir = s[126];
    let sel_vm = s[127];
    let sel_lm_c = s[128];
    let sel_c_alias = s[129];
    let sel_t_alias = s[130];
    let sel_f_alias = s[131];
    let sel_str_c = s[132];
    let clz_alias = s[133];
    let r3_ok = s[134];
    let r4e_src = s[135];
    let r4e_pr = s[136];
    let r4e_mod = s[137];
    let r4e_res = s[138];
    let r4e_irs = s[139];
    let r4e_mcp_ir = s[140];
    let r4e_clo_ir = s[141];
    let r4e_ok = s[142];
    let abi_f64str = s[143];
    let r5_src = s[144];
    let r5_pr = s[145];
    let r5_mod = s[146];
    let r5_res = s[147];
    let r5_irs = s[148];
    let r5_ops_ir = s[149];
    let r5_f64_ir = s[150];
    let r5_cr_ir = s[151];
    let tc_auw_idx = s[152];
    let tc_mvc_idx = s[153];
    let tc_mvm_idx = s[154];
    let wb_only_pr = s[155];
    let wb_only_refs = s[156];
    let r5_cmp0 = s[157];
    let r5_ok = s[158];
    let bj_pr = s[159];
    let bj_mod = s[160];
    let bj_fmap = s[161];
    let bj_res = s[162];
    let bj_ir = s[163];
    let bi_and_ok = s[164];
    let bi_bj_ok = (xa_be_x64_bool_join_info(
        vec![
            sym("air-blk"),
            1,
            "j",
            vec![vec!["p", "i64", None]],
            xa_air_list_to_vec(
                vec![
                    xa_air_mk_inst(
                        vec![vec!["q", "b1"]],
                        "l.eq",
                        vec![vec![sym("var"), "p"], vec![sym("imm-i"), -9223372036854775808]],
                        None,
                        None,
                        None
                    )
                ]
            ),
            xa_air_mk_term(
                sym("br"),
                vec![vec![sym("var"), "q"], vec![sym("blk-ref"), "t", None], vec![sym("blk-ref"), "f", None]],
                None,
                None
            ),
            None
        ],
        1,
        map_put(map_put(HashMap::new(), "q", 1), "p", 1)
    )).is_none();
    let fl_peep = xa_be_x64_peep_run(
        vec![
            vec![23, 0, 1],
            vec![28, 0, 0],
            vec![5, "e", 10],
            vec![10, 3, 0],
            vec![0, 10],
            vec![76, "o", 2, 1]
        ],
        cons(map_put(HashMap::new(), 10, true), HashMap::new()),
        -1000000000,
        true,
        None,
        None,
        None,
        None,
        None
    );
    let live_flags = vec![
        vec![22, 2, 3],
        vec![4, 8, 0],
        vec![7, 10],
        vec![0, 9],
        vec![21],
        vec![0, 10],
        vec![76, "b", 8, 9]
    ];
    let zero_live = xa_be_x64_peep_run(
        live_flags,
        xa_be_x64_peep_label_info(live_flags, HashMap::new(), HashMap::new()),
        -1000000000,
        None,
        None,
        None,
        None,
        None,
        None
    );
    let jump_dead = vec![vec![4, 8, 0], vec![7, 10], vec![0, 9], vec![21], vec![0, 10], vec![22, 2, 3], vec![21]];
    let zero_jump = xa_be_x64_peep_run(
        jump_dead,
        xa_be_x64_peep_label_info(jump_dead, HashMap::new(), HashMap::new()),
        -1000000000,
        None,
        None,
        None,
        None,
        None,
        None
    );
    let zero_dead = xa_be_x64_peep_run(
        vec![vec![4, 8, 0], vec![1, 3, 2], vec![28, 8, 8], vec![21]],
        cons(HashMap::new(), HashMap::new()),
        -1000000000,
        None,
        None,
        None,
        None,
        None,
        None
    );
    let removed_sink = vec![
        vec![10, 7, 0],
        vec![4, 11, 0],
        vec![1, 8, 9],
        vec![1, 10, 12],
        vec![32, 6, 0],
        vec![5, "e", 9],
        vec![4, 0, 7],
        vec![0, 9],
        vec![21]
    ];
    let zero_through_o2 = xa_peephole_o2(
        xa_be_x64_peep_run(
            removed_sink,
            xa_be_x64_peep_label_info(removed_sink, HashMap::new(), HashMap::new()),
            -1000000000,
            None,
            None,
            None,
            None,
            None,
            None
        )
    );
    let test_after_nop = vec![vec![32, 6, 0], vec![28, 6, 6], vec![5, "e", 9], vec![4, 0, 1], vec![0, 9], vec![21]];
    let test_through_o2 = xa_peephole_o2(
        xa_be_x64_peep_run(
            test_after_nop,
            cons(HashMap::new(), HashMap::new()),
            -1000000000,
            None,
            None,
            None,
            None,
            None,
            None
        )
    );
    let test_o2_tail = vec![vec![5, "e", 9], vec![4, 0, 1], vec![0, 9], vec![21]];
    let lea_copy = xa_be_x64_peep_run(
        vec![vec![14, 11, 2, 8], vec![1, 2, 11], vec![14, 11, 2, 8], vec![21]],
        cons(HashMap::new(), HashMap::new()),
        -1000000000,
        None,
        None,
        None,
        None,
        None,
        None
    );
    let lea_live = vec![vec![14, 11, 2, 8], vec![1, 2, 11], vec![14, 11, 11, 8], vec![21]];
    let p_inv = xa_be_x64_peep_run(
        vec![
            vec![5, "e", 10],
            vec![7, 20],
            vec![51],
            vec![0, 9],
            vec![0, 10],
            vec![7, 11],
            vec![0, 11],
            vec![0, 20]
        ],
        cons(map_put(map_put(map_put(HashMap::new(), 20, true), 11, true), 10, true), HashMap::new()),
        -1000000000,
        true,
        None,
        None,
        None,
        None,
        None
    );
    let p_dmv = xa_be_x64_peep_run(
        vec![
            vec![1, 3, 11],
            vec![1, 3, 10],
            vec![4, 1, 0],
            vec![51],
            vec![0, 10],
            vec![14, 2, 3, 8],
            vec![22, 2, 1]
        ],
        cons(map_put(HashMap::new(), 10, true), HashMap::new()),
        -1000000000,
        true,
        None,
        None,
        None,
        None,
        None
    );
    let p_add = xa_be_x64_peep_run(
        vec![vec![11, 0, 16], vec![11, 0, 7], vec![1, 1, 3], vec![12, 1, 5], vec![2, 1, 1, 16], vec![21]],
        cons(HashMap::new(), HashMap::new()),
        -1000000000,
        true,
        None,
        None,
        None,
        None,
        None
    );
    let sx_sp_vm = map_put(map_put(map_put(HashMap::new(), "v", 2), "i", 1), "b", 0);
    let sx_sp_lm = map_put(map_put(map_put(HashMap::new(), 2, "rdx"), 1, vec![sym("raw-slot"), 0]), 0, "rax");
    let sx_sp_fr = vec![
        sym("x64-frame"),
        None,
        None,
        0,
        0,
        0,
        0,
        None,
        None,
        map_put(HashMap::new(), 0, -16),
        -32,
        -48,
        -64,
        -80,
        96,
        96,
        HashMap::new(),
        None,
        HashMap::new(),
        None,
        0,
        0,
        HashMap::new(),
        0,
        0,
        HashMap::new()
    ];
    let sx_sp_st = reverse(
        nth(
            0,
            xa_be_x64_emit_storex(
                vec![
                    vec![sym("imm-type"), "i32"],
                    vec![sym("var"), "b"],
                    vec![sym("var"), "i"],
                    vec![sym("imm-i"), 4],
                    vec![sym("imm-i"), 16],
                    vec![sym("var"), "v"]
                ],
                HashMap::new(),
                sx_sp_lm,
                sx_sp_vm,
                sx_sp_fr,
                HashMap::new(),
                vec![None, None, cmod0]
            )
        )
    );
    let sx_sp_ld = reverse(
        nth(
            0,
            xa_be_x64_emit_loadx(
                cons(sym("gpr"), 2),
                vec![
                    vec![sym("imm-type"), "i64"],
                    vec![sym("var"), "b"],
                    vec![sym("var"), "i"],
                    vec![sym("imm-i"), 8],
                    vec![sym("imm-i"), 16]
                ],
                "i64",
                sx_sp_lm,
                sx_sp_vm,
                sx_sp_fr,
                HashMap::new(),
                vec![None, None, cmod0]
            )
        )
    );
    xa_be_x64_selftest_c12(vec![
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
}

/// Continuation #11 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks.
pub fn xa_be_x64_selftest_c12(s: Val) -> Val {
    let _jtbl_mask_check = s[0];
    let abi_vec = s[1];
    let abi_cons = s[2];
    let abi_fxadd = s[3];
    let abi_vsum = s[4];
    let abi_auw = s[5];
    let abi_self = s[6];
    let abi_unk = s[7];
    let abi_schk = s[8];
    let abi_srstr = s[9];
    let abi_srsym = s[10];
    let abi_mgsr = s[11];
    let abi_sreq = s[12];
    let abi_nump = s[13];
    let abi_v2i = s[14];
    let abi_i2v = s[15];
    let abi_fbox = s[16];
    let abi_rst = s[17];
    let abi_rsp = s[18];
    let abi_rdl = s[19];
    let abi_rmb = s[20];
    let abi_par = s[21];
    let abi_fut = s[22];
    let abi_frc = s[23];
    let abi_spw = s[24];
    let abi_snd = s[25];
    let abi_rcv = s[26];
    let abi_rtm = s[27];
    let abi_mon = s[28];
    let abi_pmp = s[29];
    let abi_pmv = s[30];
    let abi_pfd = s[31];
    let abi_hmc = s[32];
    let hijack_fm = s[33];
    let abi_ok = s[34];
    let air_src = s[35];
    let pr = s[36];
    let parsed_ok = s[37];
    let mod_ir = s[38];
    let fn_lbl_map = s[39];
    let cmod0 = s[40];
    let res_full = s[41];
    let res_fast = s[42];
    let full_ok = s[43];
    let fast_ok = s[44];
    let m3_ir = s[45];
    let arith_ir = s[46];
    let simd_ir = s[47];
    let leaf_ir = s[48];
    let self_gc_ir = s[49];
    let m3_checks = s[50];
    let peep_ok = s[51];
    let vb_src = s[52];
    let vb_pr = s[53];
    let vb_res = s[54];
    let vb_ok = s[55];
    let cs_src = s[56];
    let cs_pr = s[57];
    let cs_fn0 = s[58];
    let cs_blk0 = s[59];
    let cs_insts = s[60];
    let cs_fn1 = s[61];
    let cs_res_full = s[62];
    let cs_res_fast = s[63];
    let cs_ok = s[64];
    let par_cmod = s[65];
    let par_lbl_ok = s[66];
    let neg_chk = s[67];
    let neg_ok = s[68];
    let h2_src = s[69];
    let h2_pr = s[70];
    let h2_opt = s[71];
    let h2_res = s[72];
    let h2_ok = s[73];
    let self_counted_ok = s[74];
    let priv_src = s[75];
    let priv_pr = s[76];
    let priv_mod = s[77];
    let priv_nopriv_err = s[78];
    let priv_res_full = s[79];
    let priv_res_fast = s[80];
    let priv_ir_full = s[81];
    let priv_ir_fast = s[82];
    let priv_ok = s[83];
    let m4b_sys_ok = s[84];
    let m4b_src = s[85];
    let m4b_pr = s[86];
    let m4b_mod = s[87];
    let m4b_res = s[88];
    let m4b_irs = s[89];
    let m4b_al_ir = s[90];
    let m4b_fl_ir = s[91];
    let m4b_sy_ir = s[92];
    let m4b_ok = s[93];
    let sh_fr = s[94];
    let sh_vm = s[95];
    let sh_lm = s[96];
    let sh_ir = s[97];
    let sh_ok = s[98];
    let lim_ok = s[99];
    let sx_vm = s[100];
    let sx_lm = s[101];
    let sx_l64 = s[102];
    let sx_l32 = s[103];
    let sx_l8 = s[104];
    let sx_s64 = s[105];
    let sx_s32 = s[106];
    let sx_s8 = s[107];
    let sx_rbp = s[108];
    let sx_r13 = s[109];
    let sx_rsp = s[110];
    let sx_r12 = s[111];
    let sx_d16 = s[112];
    let sx_sd16 = s[113];
    let sx_ok = s[114];
    let r3_nogc_ok = s[115];
    let r3_src = s[116];
    let r3_pr = s[117];
    let r3_mod = s[118];
    let r3_fn_map = s[119];
    let r3_res = s[120];
    let r3_irs = s[121];
    let r3_clz_ir = s[122];
    let r3_sel_ir = s[123];
    let r3_load_ir = s[124];
    let r3_bsw_ir = s[125];
    let r3_mem_ir = s[126];
    let sel_vm = s[127];
    let sel_lm_c = s[128];
    let sel_c_alias = s[129];
    let sel_t_alias = s[130];
    let sel_f_alias = s[131];
    let sel_str_c = s[132];
    let clz_alias = s[133];
    let r3_ok = s[134];
    let r4e_src = s[135];
    let r4e_pr = s[136];
    let r4e_mod = s[137];
    let r4e_res = s[138];
    let r4e_irs = s[139];
    let r4e_mcp_ir = s[140];
    let r4e_clo_ir = s[141];
    let r4e_ok = s[142];
    let abi_f64str = s[143];
    let r5_src = s[144];
    let r5_pr = s[145];
    let r5_mod = s[146];
    let r5_res = s[147];
    let r5_irs = s[148];
    let r5_ops_ir = s[149];
    let r5_f64_ir = s[150];
    let r5_cr_ir = s[151];
    let tc_auw_idx = s[152];
    let tc_mvc_idx = s[153];
    let tc_mvm_idx = s[154];
    let wb_only_pr = s[155];
    let wb_only_refs = s[156];
    let r5_cmp0 = s[157];
    let r5_ok = s[158];
    let bj_pr = s[159];
    let bj_mod = s[160];
    let bj_fmap = s[161];
    let bj_res = s[162];
    let bj_ir = s[163];
    let bi_and_ok = s[164];
    let bi_bj_ok = s[165];
    let fl_peep = s[166];
    let live_flags = s[167];
    let zero_live = s[168];
    let jump_dead = s[169];
    let zero_jump = s[170];
    let zero_dead = s[171];
    let removed_sink = s[172];
    let zero_through_o2 = s[173];
    let test_after_nop = s[174];
    let test_through_o2 = s[175];
    let test_o2_tail = s[176];
    let lea_copy = s[177];
    let lea_live = s[178];
    let p_inv = s[179];
    let p_dmv = s[180];
    let p_add = s[181];
    let sx_sp_vm = s[182];
    let sx_sp_lm = s[183];
    let sx_sp_fr = s[184];
    let sx_sp_st = s[185];
    let sx_sp_ld = s[186];
    let adv_ok = if (!al_truthy(&(xa_air_err_p(bj_res)))) {
        if al_truthy(&(xa_be_x64_ir_has_op_p(bj_ir, 140))) {
            if al_truthy(&(bi_and_ok)) {
                if al_truthy(&(bi_bj_ok)) {
                    if (zero_live == live_flags) {
                        if (zero_jump == cons(vec![163, 8, 8], tail(jump_dead))) {
                            if (zero_dead == vec![vec![163, 8, 8], vec![1, 3, 2], vec![28, 8, 8], vec![21]]) {
                                if al_truthy(&(xa_be_x64_ir_has_exact_op_p(zero_through_o2, vec![32, 6, 0]))) {
                                    if al_truthy(&(al_or(
                                            xa_be_x64_ir_has_exact_op_p(zero_through_o2, vec![4, 11, 0]),
                                            || xa_be_x64_ir_has_exact_op_p(zero_through_o2, vec![163, 11, 11])
                                        ))) {
                                        if ((test_through_o2 == cons(vec![32, 6, 0], test_o2_tail)) ||
                                                (test_through_o2 == cons(vec![28, 6, 6], test_o2_tail)) ||
                                                (test_through_o2 == cons(vec![32, 6, 0], cons(vec![28, 6, 6], test_o2_tail)))) {
                                            if (lea_copy == vec![vec![14, 2, 2, 8], vec![14, 11, 2, 8], vec![21]]) {
                                                if (lea_live == xa_be_x64_peep_run(
                                                        lea_live,
                                                        cons(HashMap::new(), HashMap::new()),
                                                        -1000000000,
                                                        None,
                                                        None,
                                                        None,
                                                        None,
                                                        None,
                                                        None
                                                    )) {
                                                    if al_truthy(&(xa_be_x64_ir_has_exact_op_p(fl_peep, vec![28, 0, 0]))) {
                                                        if al_truthy(&(xa_be_x64_ir_has_exact_op_p(p_inv, vec![5, "ne", 20]))) {
                                                            if (!(al_truthy(&(xa_be_x64_ir_has_op_p(p_inv, 7))))) {
                                                                if (!(al_truthy(&(xa_be_x64_ir_has_exact_op_p(p_dmv, vec![1, 3, 11]))))) {
                                                                    if al_truthy(&(xa_be_x64_ir_has_exact_op_p(p_dmv, vec![163, 1, 1]))) {
                                                                        if al_truthy(&(xa_be_x64_ir_has_exact_op_p(p_add, vec![11, 0, 23]))) {
                                                                            if al_truthy(&(xa_be_x64_ir_has_exact_op_p(p_add, vec![2, 1, 3, 11]))) {
                                                                                if al_truthy(&(xa_be_x64_ir_has_exact_op_p(sx_sp_st, vec![2, 11, 5, -16]))) {
                                                                                    if al_truthy(&(xa_be_x64_ir_has_exact_op_p(sx_sp_st, vec![43, 0, 11, 2, 16]))) {
                                                                                        if (xa_list_len(sx_sp_st) == 2) {
                                                                                            if al_truthy(&(xa_be_x64_ir_has_exact_op_p(sx_sp_ld, vec![2, 11, 5, -16]))) {
                                                                                                if al_truthy(&(xa_be_x64_ir_has_exact_op_p(sx_sp_ld, vec![44, 2, 0, 11, 16]))) {
                                                                                                    (xa_list_len(sx_sp_ld) == 2)
                                                                                                } else {
                                                                                                    None
                                                                                                }
                                                                                            } else {
                                                                                                None
                                                                                            }
                                                                                        } else {
                                                                                            None
                                                                                        }
                                                                                    } else {
                                                                                        None
                                                                                    }
                                                                                } else {
                                                                                    None
                                                                                }
                                                                            } else {
                                                                                None
                                                                            }
                                                                        } else {
                                                                            None
                                                                        }
                                                                    } else {
                                                                        None
                                                                    }
                                                                } else {
                                                                    None
                                                                }
                                                            } else {
                                                                None
                                                            }
                                                        } else {
                                                            None
                                                        }
                                                    } else {
                                                        None
                                                    }
                                                } else {
                                                    None
                                                }
                                            } else {
                                                None
                                            }
                                        } else {
                                            None
                                        }
                                    } else {
                                        None
                                    }
                                } else {
                                    None
                                }
                            } else {
                                None
                            }
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    };
    let p2_src = "(air-module p2_opt_mod (attrs privileged)\n              (func p2_cmp_sel ((x i64)) -> (i64)\n                (attrs (effects) (caps))\n                (block entry ((x i64))\n                  (= (c b1) (l.ult x (i 4)))\n                  (= (r i64) (l.select c x (i 4)))\n                  (ret r)))\n              (func p2_sib_ld ((b ptr) (i i64)) -> (i64)\n                (attrs (effects read) (caps))\n                (block entry ((b ptr) (i i64))\n                  (= (s i64) (l.shl i (i 3)))\n                  (= (p ptr) (l.ptr.add b s))\n                  (= (v i64) (l.load (type i64) p (i 0)))\n                  (ret v)))\n              (func p2_neg ((x i64)) -> (i64)\n                (attrs (effects) (caps))\n                (block entry ((x i64))\n                  (= (r i64) (l.sub (i 0) x))\n                  (ret r))))";
    let p2_pr = xa_air_parse_str(p2_src);
    let p2_mod = (if al_truthy(&(head(p2_pr))) { tail(p2_pr) } else { None });
    let p2_res = if p2_mod.is_none() {
        xa_air_err("p2 parse")
    } else {
        xa_be_x64_compile_mod_opts(p2_mod, HashMap::new(), cmod0, None, true)
    };
    let p2_irs = (if al_truthy(&(xa_air_err_p(p2_res))) { None } else { nth(0, tail(p2_res)) });
    let p2_cs = (if p2_irs.is_none() { None } else { nth(0, p2_irs) });
    let p2_sl = (if p2_irs.is_none() { None } else { nth(1, p2_irs) });
    let p2_ng = (if p2_irs.is_none() { None } else { nth(2, p2_irs) });
    let p2_dup_cmp = xa_be_x64_peep_run(
        vec![
            vec![10, 0, 10],
            vec![5, "g", 1],
            vec![10, 0, 10],
            vec![5, "e", 2],
            vec![21],
            vec![0, 1],
            vec![21],
            vec![0, 2],
            vec![21]
        ],
        cons(map_put(map_put(HashMap::new(), 1, true), 2, true), HashMap::new()),
        -1000000000,
        None,
        None,
        None,
        None,
        None,
        None
    );
    let p2_lr = xa_be_x64_peep_run(
        vec![vec![15, 0, "g_sym"], vec![2, 0, 0, 0], vec![148, 1, 2, 3, 3, 0], vec![2, 1, 1, 8], vec![21]],
        cons(HashMap::new(), HashMap::new()),
        -1000000000,
        None,
        None,
        None,
        None,
        None,
        None
    );
    xa_be_x64_selftest_c13(vec![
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
}

/// Continuation #12 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks.
pub fn xa_be_x64_selftest_c13(s: Val) -> Val {
    let _jtbl_mask_check = s[0];
    let abi_vec = s[1];
    let abi_cons = s[2];
    let abi_fxadd = s[3];
    let abi_vsum = s[4];
    let abi_auw = s[5];
    let abi_self = s[6];
    let abi_unk = s[7];
    let abi_schk = s[8];
    let abi_srstr = s[9];
    let abi_srsym = s[10];
    let abi_mgsr = s[11];
    let abi_sreq = s[12];
    let abi_nump = s[13];
    let abi_v2i = s[14];
    let abi_i2v = s[15];
    let abi_fbox = s[16];
    let abi_rst = s[17];
    let abi_rsp = s[18];
    let abi_rdl = s[19];
    let abi_rmb = s[20];
    let abi_par = s[21];
    let abi_fut = s[22];
    let abi_frc = s[23];
    let abi_spw = s[24];
    let abi_snd = s[25];
    let abi_rcv = s[26];
    let abi_rtm = s[27];
    let abi_mon = s[28];
    let abi_pmp = s[29];
    let abi_pmv = s[30];
    let abi_pfd = s[31];
    let abi_hmc = s[32];
    let hijack_fm = s[33];
    let abi_ok = s[34];
    let air_src = s[35];
    let pr = s[36];
    let parsed_ok = s[37];
    let mod_ir = s[38];
    let fn_lbl_map = s[39];
    let cmod0 = s[40];
    let res_full = s[41];
    let res_fast = s[42];
    let full_ok = s[43];
    let fast_ok = s[44];
    let m3_ir = s[45];
    let arith_ir = s[46];
    let simd_ir = s[47];
    let leaf_ir = s[48];
    let self_gc_ir = s[49];
    let m3_checks = s[50];
    let peep_ok = s[51];
    let vb_src = s[52];
    let vb_pr = s[53];
    let vb_res = s[54];
    let vb_ok = s[55];
    let cs_src = s[56];
    let cs_pr = s[57];
    let cs_fn0 = s[58];
    let cs_blk0 = s[59];
    let cs_insts = s[60];
    let cs_fn1 = s[61];
    let cs_res_full = s[62];
    let cs_res_fast = s[63];
    let cs_ok = s[64];
    let par_cmod = s[65];
    let par_lbl_ok = s[66];
    let neg_chk = s[67];
    let neg_ok = s[68];
    let h2_src = s[69];
    let h2_pr = s[70];
    let h2_opt = s[71];
    let h2_res = s[72];
    let h2_ok = s[73];
    let self_counted_ok = s[74];
    let priv_src = s[75];
    let priv_pr = s[76];
    let priv_mod = s[77];
    let priv_nopriv_err = s[78];
    let priv_res_full = s[79];
    let priv_res_fast = s[80];
    let priv_ir_full = s[81];
    let priv_ir_fast = s[82];
    let priv_ok = s[83];
    let m4b_sys_ok = s[84];
    let m4b_src = s[85];
    let m4b_pr = s[86];
    let m4b_mod = s[87];
    let m4b_res = s[88];
    let m4b_irs = s[89];
    let m4b_al_ir = s[90];
    let m4b_fl_ir = s[91];
    let m4b_sy_ir = s[92];
    let m4b_ok = s[93];
    let sh_fr = s[94];
    let sh_vm = s[95];
    let sh_lm = s[96];
    let sh_ir = s[97];
    let sh_ok = s[98];
    let lim_ok = s[99];
    let sx_vm = s[100];
    let sx_lm = s[101];
    let sx_l64 = s[102];
    let sx_l32 = s[103];
    let sx_l8 = s[104];
    let sx_s64 = s[105];
    let sx_s32 = s[106];
    let sx_s8 = s[107];
    let sx_rbp = s[108];
    let sx_r13 = s[109];
    let sx_rsp = s[110];
    let sx_r12 = s[111];
    let sx_d16 = s[112];
    let sx_sd16 = s[113];
    let sx_ok = s[114];
    let r3_nogc_ok = s[115];
    let r3_src = s[116];
    let r3_pr = s[117];
    let r3_mod = s[118];
    let r3_fn_map = s[119];
    let r3_res = s[120];
    let r3_irs = s[121];
    let r3_clz_ir = s[122];
    let r3_sel_ir = s[123];
    let r3_load_ir = s[124];
    let r3_bsw_ir = s[125];
    let r3_mem_ir = s[126];
    let sel_vm = s[127];
    let sel_lm_c = s[128];
    let sel_c_alias = s[129];
    let sel_t_alias = s[130];
    let sel_f_alias = s[131];
    let sel_str_c = s[132];
    let clz_alias = s[133];
    let r3_ok = s[134];
    let r4e_src = s[135];
    let r4e_pr = s[136];
    let r4e_mod = s[137];
    let r4e_res = s[138];
    let r4e_irs = s[139];
    let r4e_mcp_ir = s[140];
    let r4e_clo_ir = s[141];
    let r4e_ok = s[142];
    let abi_f64str = s[143];
    let r5_src = s[144];
    let r5_pr = s[145];
    let r5_mod = s[146];
    let r5_res = s[147];
    let r5_irs = s[148];
    let r5_ops_ir = s[149];
    let r5_f64_ir = s[150];
    let r5_cr_ir = s[151];
    let tc_auw_idx = s[152];
    let tc_mvc_idx = s[153];
    let tc_mvm_idx = s[154];
    let wb_only_pr = s[155];
    let wb_only_refs = s[156];
    let r5_cmp0 = s[157];
    let r5_ok = s[158];
    let bj_pr = s[159];
    let bj_mod = s[160];
    let bj_fmap = s[161];
    let bj_res = s[162];
    let bj_ir = s[163];
    let bi_and_ok = s[164];
    let bi_bj_ok = s[165];
    let fl_peep = s[166];
    let live_flags = s[167];
    let zero_live = s[168];
    let jump_dead = s[169];
    let zero_jump = s[170];
    let zero_dead = s[171];
    let removed_sink = s[172];
    let zero_through_o2 = s[173];
    let test_after_nop = s[174];
    let test_through_o2 = s[175];
    let test_o2_tail = s[176];
    let lea_copy = s[177];
    let lea_live = s[178];
    let p_inv = s[179];
    let p_dmv = s[180];
    let p_add = s[181];
    let sx_sp_vm = s[182];
    let sx_sp_lm = s[183];
    let sx_sp_fr = s[184];
    let sx_sp_st = s[185];
    let sx_sp_ld = s[186];
    let adv_ok = s[187];
    let p2_src = s[188];
    let p2_pr = s[189];
    let p2_mod = s[190];
    let p2_res = s[191];
    let p2_irs = s[192];
    let p2_cs = s[193];
    let p2_sl = s[194];
    let p2_ng = s[195];
    let p2_dup_cmp = s[196];
    let p2_lr = s[197];
    let p2_lv = xa_be_x64_liveness_opt(
        vec![
            vec![0, "xfn_lv"],
            vec![1, 8, 7],
            vec![10, 7, 4],
            vec![140, "b", 9],
            vec![141, 9],
            vec![28, 9, 9],
            vec![5, "ne", 1],
            vec![14, 10, 7, 8],
            vec![1, 0, 10],
            vec![21],
            vec![0, 1],
            vec![4, 0, 0],
            vec![21]
        ]
    );
    let p2_fwd_ir = xa_be_x64_peephole(
        vec![
            vec![0, "xfn_fwd"],
            vec![1, 1, 7],
            vec![10, 6, 0],
            vec![5, "e", 10],
            vec![10, 6, 1],
            vec![5, "e", 10],
            vec![4, 0, 1],
            vec![21],
            vec![0, 10],
            vec![10, 1, 7],
            vec![1, 0, 1],
            vec![21]
        ],
        sx_sp_fr,
        None,
        None
    );
    let p2_loop_ir = xa_be_x64_peephole(
        vec![
            vec![0, "xfn_lp"],
            vec![1, 1, 7],
            vec![0, 20],
            vec![10, 1, 0],
            vec![5, "e", 21],
            vec![12, 1, 1],
            vec![7, 20],
            vec![0, 21],
            vec![1, 0, 1],
            vec![21]
        ],
        sx_sp_fr,
        None,
        None
    );
    let p2_dbl_mov = xa_be_x64_peephole(
        vec![
            vec![0, "xfn_dm"],
            vec![1, 8, 9],
            vec![3, 6, 0, 8],
            vec![1, 8, 7],
            vec![23, 8, 8],
            vec![1, 0, 8],
            vec![21]
        ],
        sx_sp_fr,
        None,
        None
    );
    let p2_dbl_lea = xa_be_x64_peephole(
        vec![
            vec![0, "xfn_dl"],
            vec![1, 8, 9],
            vec![3, 6, 0, 8],
            vec![14, 8, 7, 5],
            vec![23, 8, 8],
            vec![1, 0, 8],
            vec![21]
        ],
        sx_sp_fr,
        None,
        None
    );
    let p2_boom5 = xa_be_x64_peephole(
        vec![
            vec![0, "xfn_b5"],
            vec![1, 8, 7],
            vec![3, 6, 0, 8],
            vec![11, 8, 5],
            vec![23, 8, 8],
            vec![1, 0, 8],
            vec![21]
        ],
        sx_sp_fr,
        None,
        None
    );
    let p2_jmps = xa_be_x64_peephole(
        vec![
            vec![0, "xfn_js"],
            vec![1, 1, 7],
            vec![10, 6, 0],
            vec![5, "e", 30],
            vec![1, 1, 2],
            vec![8, 30],
            vec![0, 30],
            vec![1, 0, 1],
            vec![21]
        ],
        sx_sp_fr,
        None,
        None
    );
    xa_be_x64_selftest_c14(vec![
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
}

/// Continuation #13 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks.
pub fn xa_be_x64_selftest_c14(s: Val) -> Val {
    let _jtbl_mask_check = s[0];
    let abi_vec = s[1];
    let abi_cons = s[2];
    let abi_fxadd = s[3];
    let abi_vsum = s[4];
    let abi_auw = s[5];
    let abi_self = s[6];
    let abi_unk = s[7];
    let abi_schk = s[8];
    let abi_srstr = s[9];
    let abi_srsym = s[10];
    let abi_mgsr = s[11];
    let abi_sreq = s[12];
    let abi_nump = s[13];
    let abi_v2i = s[14];
    let abi_i2v = s[15];
    let abi_fbox = s[16];
    let abi_rst = s[17];
    let abi_rsp = s[18];
    let abi_rdl = s[19];
    let abi_rmb = s[20];
    let abi_par = s[21];
    let abi_fut = s[22];
    let abi_frc = s[23];
    let abi_spw = s[24];
    let abi_snd = s[25];
    let abi_rcv = s[26];
    let abi_rtm = s[27];
    let abi_mon = s[28];
    let abi_pmp = s[29];
    let abi_pmv = s[30];
    let abi_pfd = s[31];
    let abi_hmc = s[32];
    let hijack_fm = s[33];
    let abi_ok = s[34];
    let air_src = s[35];
    let pr = s[36];
    let parsed_ok = s[37];
    let mod_ir = s[38];
    let fn_lbl_map = s[39];
    let cmod0 = s[40];
    let res_full = s[41];
    let res_fast = s[42];
    let full_ok = s[43];
    let fast_ok = s[44];
    let m3_ir = s[45];
    let arith_ir = s[46];
    let simd_ir = s[47];
    let leaf_ir = s[48];
    let self_gc_ir = s[49];
    let m3_checks = s[50];
    let peep_ok = s[51];
    let vb_src = s[52];
    let vb_pr = s[53];
    let vb_res = s[54];
    let vb_ok = s[55];
    let cs_src = s[56];
    let cs_pr = s[57];
    let cs_fn0 = s[58];
    let cs_blk0 = s[59];
    let cs_insts = s[60];
    let cs_fn1 = s[61];
    let cs_res_full = s[62];
    let cs_res_fast = s[63];
    let cs_ok = s[64];
    let par_cmod = s[65];
    let par_lbl_ok = s[66];
    let neg_chk = s[67];
    let neg_ok = s[68];
    let h2_src = s[69];
    let h2_pr = s[70];
    let h2_opt = s[71];
    let h2_res = s[72];
    let h2_ok = s[73];
    let self_counted_ok = s[74];
    let priv_src = s[75];
    let priv_pr = s[76];
    let priv_mod = s[77];
    let priv_nopriv_err = s[78];
    let priv_res_full = s[79];
    let priv_res_fast = s[80];
    let priv_ir_full = s[81];
    let priv_ir_fast = s[82];
    let priv_ok = s[83];
    let m4b_sys_ok = s[84];
    let m4b_src = s[85];
    let m4b_pr = s[86];
    let m4b_mod = s[87];
    let m4b_res = s[88];
    let m4b_irs = s[89];
    let m4b_al_ir = s[90];
    let m4b_fl_ir = s[91];
    let m4b_sy_ir = s[92];
    let m4b_ok = s[93];
    let sh_fr = s[94];
    let sh_vm = s[95];
    let sh_lm = s[96];
    let sh_ir = s[97];
    let sh_ok = s[98];
    let lim_ok = s[99];
    let sx_vm = s[100];
    let sx_lm = s[101];
    let sx_l64 = s[102];
    let sx_l32 = s[103];
    let sx_l8 = s[104];
    let sx_s64 = s[105];
    let sx_s32 = s[106];
    let sx_s8 = s[107];
    let sx_rbp = s[108];
    let sx_r13 = s[109];
    let sx_rsp = s[110];
    let sx_r12 = s[111];
    let sx_d16 = s[112];
    let sx_sd16 = s[113];
    let sx_ok = s[114];
    let r3_nogc_ok = s[115];
    let r3_src = s[116];
    let r3_pr = s[117];
    let r3_mod = s[118];
    let r3_fn_map = s[119];
    let r3_res = s[120];
    let r3_irs = s[121];
    let r3_clz_ir = s[122];
    let r3_sel_ir = s[123];
    let r3_load_ir = s[124];
    let r3_bsw_ir = s[125];
    let r3_mem_ir = s[126];
    let sel_vm = s[127];
    let sel_lm_c = s[128];
    let sel_c_alias = s[129];
    let sel_t_alias = s[130];
    let sel_f_alias = s[131];
    let sel_str_c = s[132];
    let clz_alias = s[133];
    let r3_ok = s[134];
    let r4e_src = s[135];
    let r4e_pr = s[136];
    let r4e_mod = s[137];
    let r4e_res = s[138];
    let r4e_irs = s[139];
    let r4e_mcp_ir = s[140];
    let r4e_clo_ir = s[141];
    let r4e_ok = s[142];
    let abi_f64str = s[143];
    let r5_src = s[144];
    let r5_pr = s[145];
    let r5_mod = s[146];
    let r5_res = s[147];
    let r5_irs = s[148];
    let r5_ops_ir = s[149];
    let r5_f64_ir = s[150];
    let r5_cr_ir = s[151];
    let tc_auw_idx = s[152];
    let tc_mvc_idx = s[153];
    let tc_mvm_idx = s[154];
    let wb_only_pr = s[155];
    let wb_only_refs = s[156];
    let r5_cmp0 = s[157];
    let r5_ok = s[158];
    let bj_pr = s[159];
    let bj_mod = s[160];
    let bj_fmap = s[161];
    let bj_res = s[162];
    let bj_ir = s[163];
    let bi_and_ok = s[164];
    let bi_bj_ok = s[165];
    let fl_peep = s[166];
    let live_flags = s[167];
    let zero_live = s[168];
    let jump_dead = s[169];
    let zero_jump = s[170];
    let zero_dead = s[171];
    let removed_sink = s[172];
    let zero_through_o2 = s[173];
    let test_after_nop = s[174];
    let test_through_o2 = s[175];
    let test_o2_tail = s[176];
    let lea_copy = s[177];
    let lea_live = s[178];
    let p_inv = s[179];
    let p_dmv = s[180];
    let p_add = s[181];
    let sx_sp_vm = s[182];
    let sx_sp_lm = s[183];
    let sx_sp_fr = s[184];
    let sx_sp_st = s[185];
    let sx_sp_ld = s[186];
    let adv_ok = s[187];
    let p2_src = s[188];
    let p2_pr = s[189];
    let p2_mod = s[190];
    let p2_res = s[191];
    let p2_irs = s[192];
    let p2_cs = s[193];
    let p2_sl = s[194];
    let p2_ng = s[195];
    let p2_dup_cmp = s[196];
    let p2_lr = s[197];
    let p2_lv = s[198];
    let p2_fwd_ir = s[199];
    let p2_loop_ir = s[200];
    let p2_dbl_mov = s[201];
    let p2_dbl_lea = s[202];
    let p2_boom5 = s[203];
    let p2_jmps = s[204];
    let p2_ripr_r11 = xa_be_x64_liveness_opt(
        vec![
            vec![0, "xfn_ripr_r11"],
            vec![4, 11, 99],
            vec![15, 8, "ext_g"],
            vec![3, 8, 0, 7],
            vec![1, 0, 11],
            vec![21]
        ]
    );
    let p2_ripr_mv11 = xa_be_x64_liveness_opt(vec![vec![0, "xfn_ripr_mv11"], vec![4, 11, 42], vec![1, 8, 11], vec![17, "ext_g", 8], vec![21]]);
    let p2_ripr_chain11 = xa_be_x64_liveness_opt(
        vec![
            vec![0, "xfn_ripr_chain11"],
            vec![4, 11, 42],
            vec![1, 9, 11],
            vec![15, 10, "ext_g"],
            vec![3, 10, 0, 9],
            vec![21]
        ]
    );
    let p2_ripr_jc = vec![
        map_put(map_put(HashMap::new(), "xfn_ripr_mv11", true), "xfn_ripr_chain11", true),
        map_put(HashMap::new(), "ext_g", 140737488355328),
        4194304
    ];
    let p2_ripr_jit_mv = xa_be_x64_jit_rw_loop(p2_ripr_mv11, p2_ripr_jc, 0, HashMap::new(), None, None);
    let p2_ripr_jit_ch = xa_be_x64_jit_rw_loop(p2_ripr_chain11, p2_ripr_jc, 0, HashMap::new(), None, None);
    let p2_setcc_live = xa_be_x64_liveness_opt(
        vec![
            vec![0, "xfn_setcc_live"],
            vec![22, 7, 6],
            vec![140, "l", 8],
            vec![141, 8],
            vec![10, 8, 0],
            vec![6, "e", 10],
            vec![1, 0, 8],
            vec![21],
            vec![0, 10],
            vec![14, 0, 8, 5],
            vec![21]
        ]
    );
    let p2_sib_st = xa_be_x64_peephole(
        vec![
            vec![0, "xfn_sib_st"],
            vec![3, 5, -16, 7],
            vec![45, 5, 8, 6, -16],
            vec![2, 0, 5, -16],
            vec![21]
        ],
        sx_sp_fr,
        None,
        None
    );
    let p2_ovl_st = xa_be_x64_peephole(
        vec![vec![0, "xfn_ovl_st"], vec![3, 5, -16, 7], vec![3, 5, -20, 6], vec![2, 0, 5, -16], vec![21]],
        sx_sp_fr,
        None,
        None
    );
    xa_be_x64_selftest_c15(vec![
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
}

/// Continuation #14 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks.
pub fn xa_be_x64_selftest_c15(s: Val) -> Val {
    let _jtbl_mask_check = s[0];
    let abi_vec = s[1];
    let abi_cons = s[2];
    let abi_fxadd = s[3];
    let abi_vsum = s[4];
    let abi_auw = s[5];
    let abi_self = s[6];
    let abi_unk = s[7];
    let abi_schk = s[8];
    let abi_srstr = s[9];
    let abi_srsym = s[10];
    let abi_mgsr = s[11];
    let abi_sreq = s[12];
    let abi_nump = s[13];
    let abi_v2i = s[14];
    let abi_i2v = s[15];
    let abi_fbox = s[16];
    let abi_rst = s[17];
    let abi_rsp = s[18];
    let abi_rdl = s[19];
    let abi_rmb = s[20];
    let abi_par = s[21];
    let abi_fut = s[22];
    let abi_frc = s[23];
    let abi_spw = s[24];
    let abi_snd = s[25];
    let abi_rcv = s[26];
    let abi_rtm = s[27];
    let abi_mon = s[28];
    let abi_pmp = s[29];
    let abi_pmv = s[30];
    let abi_pfd = s[31];
    let abi_hmc = s[32];
    let hijack_fm = s[33];
    let abi_ok = s[34];
    let air_src = s[35];
    let pr = s[36];
    let parsed_ok = s[37];
    let mod_ir = s[38];
    let fn_lbl_map = s[39];
    let cmod0 = s[40];
    let res_full = s[41];
    let res_fast = s[42];
    let full_ok = s[43];
    let fast_ok = s[44];
    let m3_ir = s[45];
    let arith_ir = s[46];
    let simd_ir = s[47];
    let leaf_ir = s[48];
    let self_gc_ir = s[49];
    let m3_checks = s[50];
    let peep_ok = s[51];
    let vb_src = s[52];
    let vb_pr = s[53];
    let vb_res = s[54];
    let vb_ok = s[55];
    let cs_src = s[56];
    let cs_pr = s[57];
    let cs_fn0 = s[58];
    let cs_blk0 = s[59];
    let cs_insts = s[60];
    let cs_fn1 = s[61];
    let cs_res_full = s[62];
    let cs_res_fast = s[63];
    let cs_ok = s[64];
    let par_cmod = s[65];
    let par_lbl_ok = s[66];
    let neg_chk = s[67];
    let neg_ok = s[68];
    let h2_src = s[69];
    let h2_pr = s[70];
    let h2_opt = s[71];
    let h2_res = s[72];
    let h2_ok = s[73];
    let self_counted_ok = s[74];
    let priv_src = s[75];
    let priv_pr = s[76];
    let priv_mod = s[77];
    let priv_nopriv_err = s[78];
    let priv_res_full = s[79];
    let priv_res_fast = s[80];
    let priv_ir_full = s[81];
    let priv_ir_fast = s[82];
    let priv_ok = s[83];
    let m4b_sys_ok = s[84];
    let m4b_src = s[85];
    let m4b_pr = s[86];
    let m4b_mod = s[87];
    let m4b_res = s[88];
    let m4b_irs = s[89];
    let m4b_al_ir = s[90];
    let m4b_fl_ir = s[91];
    let m4b_sy_ir = s[92];
    let m4b_ok = s[93];
    let sh_fr = s[94];
    let sh_vm = s[95];
    let sh_lm = s[96];
    let sh_ir = s[97];
    let sh_ok = s[98];
    let lim_ok = s[99];
    let sx_vm = s[100];
    let sx_lm = s[101];
    let sx_l64 = s[102];
    let sx_l32 = s[103];
    let sx_l8 = s[104];
    let sx_s64 = s[105];
    let sx_s32 = s[106];
    let sx_s8 = s[107];
    let sx_rbp = s[108];
    let sx_r13 = s[109];
    let sx_rsp = s[110];
    let sx_r12 = s[111];
    let sx_d16 = s[112];
    let sx_sd16 = s[113];
    let sx_ok = s[114];
    let r3_nogc_ok = s[115];
    let r3_src = s[116];
    let r3_pr = s[117];
    let r3_mod = s[118];
    let r3_fn_map = s[119];
    let r3_res = s[120];
    let r3_irs = s[121];
    let r3_clz_ir = s[122];
    let r3_sel_ir = s[123];
    let r3_load_ir = s[124];
    let r3_bsw_ir = s[125];
    let r3_mem_ir = s[126];
    let sel_vm = s[127];
    let sel_lm_c = s[128];
    let sel_c_alias = s[129];
    let sel_t_alias = s[130];
    let sel_f_alias = s[131];
    let sel_str_c = s[132];
    let clz_alias = s[133];
    let r3_ok = s[134];
    let r4e_src = s[135];
    let r4e_pr = s[136];
    let r4e_mod = s[137];
    let r4e_res = s[138];
    let r4e_irs = s[139];
    let r4e_mcp_ir = s[140];
    let r4e_clo_ir = s[141];
    let r4e_ok = s[142];
    let abi_f64str = s[143];
    let r5_src = s[144];
    let r5_pr = s[145];
    let r5_mod = s[146];
    let r5_res = s[147];
    let r5_irs = s[148];
    let r5_ops_ir = s[149];
    let r5_f64_ir = s[150];
    let r5_cr_ir = s[151];
    let tc_auw_idx = s[152];
    let tc_mvc_idx = s[153];
    let tc_mvm_idx = s[154];
    let wb_only_pr = s[155];
    let wb_only_refs = s[156];
    let r5_cmp0 = s[157];
    let r5_ok = s[158];
    let bj_pr = s[159];
    let bj_mod = s[160];
    let bj_fmap = s[161];
    let bj_res = s[162];
    let bj_ir = s[163];
    let bi_and_ok = s[164];
    let bi_bj_ok = s[165];
    let fl_peep = s[166];
    let live_flags = s[167];
    let zero_live = s[168];
    let jump_dead = s[169];
    let zero_jump = s[170];
    let zero_dead = s[171];
    let removed_sink = s[172];
    let zero_through_o2 = s[173];
    let test_after_nop = s[174];
    let test_through_o2 = s[175];
    let test_o2_tail = s[176];
    let lea_copy = s[177];
    let lea_live = s[178];
    let p_inv = s[179];
    let p_dmv = s[180];
    let p_add = s[181];
    let sx_sp_vm = s[182];
    let sx_sp_lm = s[183];
    let sx_sp_fr = s[184];
    let sx_sp_st = s[185];
    let sx_sp_ld = s[186];
    let adv_ok = s[187];
    let p2_src = s[188];
    let p2_pr = s[189];
    let p2_mod = s[190];
    let p2_res = s[191];
    let p2_irs = s[192];
    let p2_cs = s[193];
    let p2_sl = s[194];
    let p2_ng = s[195];
    let p2_dup_cmp = s[196];
    let p2_lr = s[197];
    let p2_lv = s[198];
    let p2_fwd_ir = s[199];
    let p2_loop_ir = s[200];
    let p2_dbl_mov = s[201];
    let p2_dbl_lea = s[202];
    let p2_boom5 = s[203];
    let p2_jmps = s[204];
    let p2_ripr_r11 = s[205];
    let p2_ripr_mv11 = s[206];
    let p2_ripr_chain11 = s[207];
    let p2_ripr_jc = s[208];
    let p2_ripr_jit_mv = s[209];
    let p2_ripr_jit_ch = s[210];
    let p2_setcc_live = s[211];
    let p2_sib_st = s[212];
    let p2_ovl_st = s[213];
    let p2_sib_esc = xa_be_x64_peephole(
        vec![
            vec![0, "xfn_sib_esc"],
            vec![3, 5, -16, 7],
            vec![148, 8, 5, 9, 0, -16],
            vec![3, 8, 0, 6],
            vec![2, 0, 5, -16],
            vec![21]
        ],
        sx_sp_fr,
        None,
        None
    );
    let p2_mv_tcst = xa_be_x64_peephole(
        vec![
            vec![0, "xfn_mv_tcst"],
            vec![9, "rt_add2"],
            vec![70, 10, 0],
            vec![3, 10, 224, 7],
            vec![150, 224, 0],
            vec![21]
        ],
        sx_sp_fr,
        None,
        None
    );
    let p2_sw_drop_et = xa_be_x64_sw_build_stub(
        cons(sym("direct"), cons(vec![vec![1, 7, 3]], vec![7, "fn_other"])),
        map_put(HashMap::new(), 3, 7),
        61496,
        None,
        None
    );
    let p2_ripr_peep11 = xa_be_x64_peephole(
        vec![vec![0, "xfn_ripr_peep11"], vec![1, 11, 7], vec![17, "ext_g", 6], vec![1, 0, 11], vec![21]],
        sx_sp_fr,
        None,
        None
    );
    let p2_drop_inv = xa_be_x64_peephole(
        vec![
            vec![0, "xfn_drop_inv"],
            vec![10, 7, 0],
            vec![5, "e", 10],
            vec![7, 10],
            vec![0, 10],
            vec![1, 0, 7],
            vec![21]
        ],
        sx_sp_fr,
        None,
        None
    );
    let p2_sv_only_m = map_put(HashMap::new(), "xfn_sv", true);
    let p2_ddb_res = xa_be_x64_drop_dead_blks(
        vec![vec![0, "xfn_ddb"], vec![4, 0, 1], vec![21], vec![0, 99], vec![7, "xfn_98"]],
        None
    );
    let p2_ddb_addr = vec![
        vec![0, "xfn_ddb_addr"],
        vec![5, "e", 99],
        vec![21],
        vec![0, 99],
        vec![7, 100],
        vec![0, 100],
        vec![15, 0, 99],
        vec![21]
    ];
    let p2_ddb_rip17 = vec![
        vec![0, "xfn_ddb_r17"],
        vec![5, "e", 99],
        vec![21],
        vec![0, 99],
        vec![7, 100],
        vec![0, 100],
        vec![17, 99, 0],
        vec![21]
    ];
    let p2_ddb_quad47 = vec![
        vec![0, "xfn_ddb_q47"],
        vec![5, "e", 99],
        vec![21],
        vec![0, 99],
        vec![7, 100],
        vec![0, 100],
        vec![47, 99],
        vec![21]
    ];
    let p2_ddb_cyc3 = xa_be_x64_drop_dead_blks(
        vec![
            vec![0, "xfn_ddb_c3"],
            vec![5, "e", 10],
            vec![21],
            vec![0, 10],
            vec![7, 20],
            vec![0, 20],
            vec![7, 30],
            vec![0, 30],
            vec![7, 10]
        ],
        None
    );
    let p2_ddb_align = xa_be_x64_drop_dead_blks(
        vec![
            vec![0, "xfn_ddb_al"],
            vec![7, 10],
            vec![0, 99],
            vec![4, 0, 1],
            vec![21],
            vec![51],
            vec![0, 10],
            vec![4, 0, 2],
            vec![21]
        ],
        None
    );
    xa_be_x64_selftest_c16(vec![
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
}

/// Continuation #15 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks.
pub fn xa_be_x64_selftest_c16(s: Val) -> Val {
    let _jtbl_mask_check = s[0];
    let abi_vec = s[1];
    let abi_cons = s[2];
    let abi_fxadd = s[3];
    let abi_vsum = s[4];
    let abi_auw = s[5];
    let abi_self = s[6];
    let abi_unk = s[7];
    let abi_schk = s[8];
    let abi_srstr = s[9];
    let abi_srsym = s[10];
    let abi_mgsr = s[11];
    let abi_sreq = s[12];
    let abi_nump = s[13];
    let abi_v2i = s[14];
    let abi_i2v = s[15];
    let abi_fbox = s[16];
    let abi_rst = s[17];
    let abi_rsp = s[18];
    let abi_rdl = s[19];
    let abi_rmb = s[20];
    let abi_par = s[21];
    let abi_fut = s[22];
    let abi_frc = s[23];
    let abi_spw = s[24];
    let abi_snd = s[25];
    let abi_rcv = s[26];
    let abi_rtm = s[27];
    let abi_mon = s[28];
    let abi_pmp = s[29];
    let abi_pmv = s[30];
    let abi_pfd = s[31];
    let abi_hmc = s[32];
    let hijack_fm = s[33];
    let abi_ok = s[34];
    let air_src = s[35];
    let pr = s[36];
    let parsed_ok = s[37];
    let mod_ir = s[38];
    let fn_lbl_map = s[39];
    let cmod0 = s[40];
    let res_full = s[41];
    let res_fast = s[42];
    let full_ok = s[43];
    let fast_ok = s[44];
    let m3_ir = s[45];
    let arith_ir = s[46];
    let simd_ir = s[47];
    let leaf_ir = s[48];
    let self_gc_ir = s[49];
    let m3_checks = s[50];
    let peep_ok = s[51];
    let vb_src = s[52];
    let vb_pr = s[53];
    let vb_res = s[54];
    let vb_ok = s[55];
    let cs_src = s[56];
    let cs_pr = s[57];
    let cs_fn0 = s[58];
    let cs_blk0 = s[59];
    let cs_insts = s[60];
    let cs_fn1 = s[61];
    let cs_res_full = s[62];
    let cs_res_fast = s[63];
    let cs_ok = s[64];
    let par_cmod = s[65];
    let par_lbl_ok = s[66];
    let neg_chk = s[67];
    let neg_ok = s[68];
    let h2_src = s[69];
    let h2_pr = s[70];
    let h2_opt = s[71];
    let h2_res = s[72];
    let h2_ok = s[73];
    let self_counted_ok = s[74];
    let priv_src = s[75];
    let priv_pr = s[76];
    let priv_mod = s[77];
    let priv_nopriv_err = s[78];
    let priv_res_full = s[79];
    let priv_res_fast = s[80];
    let priv_ir_full = s[81];
    let priv_ir_fast = s[82];
    let priv_ok = s[83];
    let m4b_sys_ok = s[84];
    let m4b_src = s[85];
    let m4b_pr = s[86];
    let m4b_mod = s[87];
    let m4b_res = s[88];
    let m4b_irs = s[89];
    let m4b_al_ir = s[90];
    let m4b_fl_ir = s[91];
    let m4b_sy_ir = s[92];
    let m4b_ok = s[93];
    let sh_fr = s[94];
    let sh_vm = s[95];
    let sh_lm = s[96];
    let sh_ir = s[97];
    let sh_ok = s[98];
    let lim_ok = s[99];
    let sx_vm = s[100];
    let sx_lm = s[101];
    let sx_l64 = s[102];
    let sx_l32 = s[103];
    let sx_l8 = s[104];
    let sx_s64 = s[105];
    let sx_s32 = s[106];
    let sx_s8 = s[107];
    let sx_rbp = s[108];
    let sx_r13 = s[109];
    let sx_rsp = s[110];
    let sx_r12 = s[111];
    let sx_d16 = s[112];
    let sx_sd16 = s[113];
    let sx_ok = s[114];
    let r3_nogc_ok = s[115];
    let r3_src = s[116];
    let r3_pr = s[117];
    let r3_mod = s[118];
    let r3_fn_map = s[119];
    let r3_res = s[120];
    let r3_irs = s[121];
    let r3_clz_ir = s[122];
    let r3_sel_ir = s[123];
    let r3_load_ir = s[124];
    let r3_bsw_ir = s[125];
    let r3_mem_ir = s[126];
    let sel_vm = s[127];
    let sel_lm_c = s[128];
    let sel_c_alias = s[129];
    let sel_t_alias = s[130];
    let sel_f_alias = s[131];
    let sel_str_c = s[132];
    let clz_alias = s[133];
    let r3_ok = s[134];
    let r4e_src = s[135];
    let r4e_pr = s[136];
    let r4e_mod = s[137];
    let r4e_res = s[138];
    let r4e_irs = s[139];
    let r4e_mcp_ir = s[140];
    let r4e_clo_ir = s[141];
    let r4e_ok = s[142];
    let abi_f64str = s[143];
    let r5_src = s[144];
    let r5_pr = s[145];
    let r5_mod = s[146];
    let r5_res = s[147];
    let r5_irs = s[148];
    let r5_ops_ir = s[149];
    let r5_f64_ir = s[150];
    let r5_cr_ir = s[151];
    let tc_auw_idx = s[152];
    let tc_mvc_idx = s[153];
    let tc_mvm_idx = s[154];
    let wb_only_pr = s[155];
    let wb_only_refs = s[156];
    let r5_cmp0 = s[157];
    let r5_ok = s[158];
    let bj_pr = s[159];
    let bj_mod = s[160];
    let bj_fmap = s[161];
    let bj_res = s[162];
    let bj_ir = s[163];
    let bi_and_ok = s[164];
    let bi_bj_ok = s[165];
    let fl_peep = s[166];
    let live_flags = s[167];
    let zero_live = s[168];
    let jump_dead = s[169];
    let zero_jump = s[170];
    let zero_dead = s[171];
    let removed_sink = s[172];
    let zero_through_o2 = s[173];
    let test_after_nop = s[174];
    let test_through_o2 = s[175];
    let test_o2_tail = s[176];
    let lea_copy = s[177];
    let lea_live = s[178];
    let p_inv = s[179];
    let p_dmv = s[180];
    let p_add = s[181];
    let sx_sp_vm = s[182];
    let sx_sp_lm = s[183];
    let sx_sp_fr = s[184];
    let sx_sp_st = s[185];
    let sx_sp_ld = s[186];
    let adv_ok = s[187];
    let p2_src = s[188];
    let p2_pr = s[189];
    let p2_mod = s[190];
    let p2_res = s[191];
    let p2_irs = s[192];
    let p2_cs = s[193];
    let p2_sl = s[194];
    let p2_ng = s[195];
    let p2_dup_cmp = s[196];
    let p2_lr = s[197];
    let p2_lv = s[198];
    let p2_fwd_ir = s[199];
    let p2_loop_ir = s[200];
    let p2_dbl_mov = s[201];
    let p2_dbl_lea = s[202];
    let p2_boom5 = s[203];
    let p2_jmps = s[204];
    let p2_ripr_r11 = s[205];
    let p2_ripr_mv11 = s[206];
    let p2_ripr_chain11 = s[207];
    let p2_ripr_jc = s[208];
    let p2_ripr_jit_mv = s[209];
    let p2_ripr_jit_ch = s[210];
    let p2_setcc_live = s[211];
    let p2_sib_st = s[212];
    let p2_ovl_st = s[213];
    let p2_sib_esc = s[214];
    let p2_mv_tcst = s[215];
    let p2_sw_drop_et = s[216];
    let p2_ripr_peep11 = s[217];
    let p2_drop_inv = s[218];
    let p2_sv_only_m = s[219];
    let p2_ddb_res = s[220];
    let p2_ddb_addr = s[221];
    let p2_ddb_rip17 = s[222];
    let p2_ddb_quad47 = s[223];
    let p2_ddb_cyc3 = s[224];
    let p2_ddb_align = s[225];
    let p2_jtbl_nostatic = xa_be_x64_peep_run_ex(
        vec![
            vec![0, "xfn_jtbl_ns"],
            vec![4, 7, 0],
            vec![10, 7, 1],
            vec![5, "e", 10],
            vec![4, 0, 42],
            vec![21],
            vec![0, 10],
            vec![4, 0, 99],
            vec![21]
        ],
        cons(map_put(HashMap::new(), 10, true), HashMap::new()),
        -1000000000,
        None,
        None,
        None,
        None,
        None,
        None,
        vec![HashMap::new(), HashMap::new(), map_put(HashMap::new(), "xjta_0", true), None, true],
        HashMap::new(),
        None
    );
    let p2_ccw_rax = xa_be_x64_ccw_scan_hot(
        vec![vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]],
        vec![cons(3, -16)],
        -16,
        HashMap::new(),
        HashMap::new(),
        0,
        HashMap::new(),
        HashMap::new()
    );
    let p2_ext_tg = xa_be_x64_ext_tail_lbls(
        vec![vec![0, 10], vec![7, "rt_tail_guard"], vec![0, 20], vec![7, "xfn_other"]],
        HashMap::new()
    );
    let p2_fxguard_const = xa_be_x64_peep_run_ex(
        vec![
            vec![0, "xfn_fxg_c"],
            vec![10, 2, 7],
            vec![5, "ne", 10],
            vec![1, 1, 2],
            vec![25, 1, 0],
            vec![13, 1, 7],
            vec![5, "ne", 20],
            vec![148, 6, 2, 0, 0, 0],
            vec![0, 10],
            vec![21],
            vec![0, 20],
            vec![75]
        ],
        cons(map_put(map_put(HashMap::new(), 10, true), 20, true), HashMap::new()),
        -1000000000,
        None,
        None,
        None,
        None,
        None,
        None,
        None,
        HashMap::new(),
        None
    );
    let p2_pred_copy_const = xa_be_x64_peep_run_ex(
        vec![
            vec![0, "xfn_pcc"],
            vec![10, 0, 7],
            vec![5, "ne", 30],
            vec![4, 0, 7],
            vec![1, 15, 0],
            vec![7, 20],
            vec![0, 11],
            vec![10, 0, 7],
            vec![5, "ne", 30],
            vec![1, 14, 0],
            vec![8, 21],
            vec![0, 12],
            vec![1, 0, 3],
            vec![10, 3, 7],
            vec![5, "ne", 30],
            vec![1, 15, 0],
            vec![51],
            vec![0, 20],
            vec![1, 0, 15],
            vec![13, 0, 7],
            vec![5, "ne", 30],
            vec![21],
            vec![0, 21],
            vec![21],
            vec![0, 30],
            vec![75]
        ],
        cons(
            map_put(map_put(map_put(map_put(map_put(HashMap::new(), 11, true), 12, true), 20, true), 21, true), 30, true),
            HashMap::new()
        ),
        -1000000000,
        None,
        None,
        None,
        None,
        None,
        None,
        vec![
            map_put(map_put(HashMap::new(), 20, true), 21, true),
            map_put(map_put(HashMap::new(), 20, cons(sym("copy"), cons(15, 0))), 21, cons(sym("copy"), cons(14, 0))),
            HashMap::new(),
            None,
            None
        ],
        HashMap::new(),
        None
    );
    xa_be_x64_selftest_c17(vec![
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
}

/// Continuation #16 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks.
pub fn xa_be_x64_selftest_c17(s: Val) -> Val {
    let _jtbl_mask_check = s[0];
    let abi_vec = s[1];
    let abi_cons = s[2];
    let abi_fxadd = s[3];
    let abi_vsum = s[4];
    let abi_auw = s[5];
    let abi_self = s[6];
    let abi_unk = s[7];
    let abi_schk = s[8];
    let abi_srstr = s[9];
    let abi_srsym = s[10];
    let abi_mgsr = s[11];
    let abi_sreq = s[12];
    let abi_nump = s[13];
    let abi_v2i = s[14];
    let abi_i2v = s[15];
    let abi_fbox = s[16];
    let abi_rst = s[17];
    let abi_rsp = s[18];
    let abi_rdl = s[19];
    let abi_rmb = s[20];
    let abi_par = s[21];
    let abi_fut = s[22];
    let abi_frc = s[23];
    let abi_spw = s[24];
    let abi_snd = s[25];
    let abi_rcv = s[26];
    let abi_rtm = s[27];
    let abi_mon = s[28];
    let abi_pmp = s[29];
    let abi_pmv = s[30];
    let abi_pfd = s[31];
    let abi_hmc = s[32];
    let hijack_fm = s[33];
    let abi_ok = s[34];
    let air_src = s[35];
    let pr = s[36];
    let parsed_ok = s[37];
    let mod_ir = s[38];
    let fn_lbl_map = s[39];
    let cmod0 = s[40];
    let res_full = s[41];
    let res_fast = s[42];
    let full_ok = s[43];
    let fast_ok = s[44];
    let m3_ir = s[45];
    let arith_ir = s[46];
    let simd_ir = s[47];
    let leaf_ir = s[48];
    let self_gc_ir = s[49];
    let m3_checks = s[50];
    let peep_ok = s[51];
    let vb_src = s[52];
    let vb_pr = s[53];
    let vb_res = s[54];
    let vb_ok = s[55];
    let cs_src = s[56];
    let cs_pr = s[57];
    let cs_fn0 = s[58];
    let cs_blk0 = s[59];
    let cs_insts = s[60];
    let cs_fn1 = s[61];
    let cs_res_full = s[62];
    let cs_res_fast = s[63];
    let cs_ok = s[64];
    let par_cmod = s[65];
    let par_lbl_ok = s[66];
    let neg_chk = s[67];
    let neg_ok = s[68];
    let h2_src = s[69];
    let h2_pr = s[70];
    let h2_opt = s[71];
    let h2_res = s[72];
    let h2_ok = s[73];
    let self_counted_ok = s[74];
    let priv_src = s[75];
    let priv_pr = s[76];
    let priv_mod = s[77];
    let priv_nopriv_err = s[78];
    let priv_res_full = s[79];
    let priv_res_fast = s[80];
    let priv_ir_full = s[81];
    let priv_ir_fast = s[82];
    let priv_ok = s[83];
    let m4b_sys_ok = s[84];
    let m4b_src = s[85];
    let m4b_pr = s[86];
    let m4b_mod = s[87];
    let m4b_res = s[88];
    let m4b_irs = s[89];
    let m4b_al_ir = s[90];
    let m4b_fl_ir = s[91];
    let m4b_sy_ir = s[92];
    let m4b_ok = s[93];
    let sh_fr = s[94];
    let sh_vm = s[95];
    let sh_lm = s[96];
    let sh_ir = s[97];
    let sh_ok = s[98];
    let lim_ok = s[99];
    let sx_vm = s[100];
    let sx_lm = s[101];
    let sx_l64 = s[102];
    let sx_l32 = s[103];
    let sx_l8 = s[104];
    let sx_s64 = s[105];
    let sx_s32 = s[106];
    let sx_s8 = s[107];
    let sx_rbp = s[108];
    let sx_r13 = s[109];
    let sx_rsp = s[110];
    let sx_r12 = s[111];
    let sx_d16 = s[112];
    let sx_sd16 = s[113];
    let sx_ok = s[114];
    let r3_nogc_ok = s[115];
    let r3_src = s[116];
    let r3_pr = s[117];
    let r3_mod = s[118];
    let r3_fn_map = s[119];
    let r3_res = s[120];
    let r3_irs = s[121];
    let r3_clz_ir = s[122];
    let r3_sel_ir = s[123];
    let r3_load_ir = s[124];
    let r3_bsw_ir = s[125];
    let r3_mem_ir = s[126];
    let sel_vm = s[127];
    let sel_lm_c = s[128];
    let sel_c_alias = s[129];
    let sel_t_alias = s[130];
    let sel_f_alias = s[131];
    let sel_str_c = s[132];
    let clz_alias = s[133];
    let r3_ok = s[134];
    let r4e_src = s[135];
    let r4e_pr = s[136];
    let r4e_mod = s[137];
    let r4e_res = s[138];
    let r4e_irs = s[139];
    let r4e_mcp_ir = s[140];
    let r4e_clo_ir = s[141];
    let r4e_ok = s[142];
    let abi_f64str = s[143];
    let r5_src = s[144];
    let r5_pr = s[145];
    let r5_mod = s[146];
    let r5_res = s[147];
    let r5_irs = s[148];
    let r5_ops_ir = s[149];
    let r5_f64_ir = s[150];
    let r5_cr_ir = s[151];
    let tc_auw_idx = s[152];
    let tc_mvc_idx = s[153];
    let tc_mvm_idx = s[154];
    let wb_only_pr = s[155];
    let wb_only_refs = s[156];
    let r5_cmp0 = s[157];
    let r5_ok = s[158];
    let bj_pr = s[159];
    let bj_mod = s[160];
    let bj_fmap = s[161];
    let bj_res = s[162];
    let bj_ir = s[163];
    let bi_and_ok = s[164];
    let bi_bj_ok = s[165];
    let fl_peep = s[166];
    let live_flags = s[167];
    let zero_live = s[168];
    let jump_dead = s[169];
    let zero_jump = s[170];
    let zero_dead = s[171];
    let removed_sink = s[172];
    let zero_through_o2 = s[173];
    let test_after_nop = s[174];
    let test_through_o2 = s[175];
    let test_o2_tail = s[176];
    let lea_copy = s[177];
    let lea_live = s[178];
    let p_inv = s[179];
    let p_dmv = s[180];
    let p_add = s[181];
    let sx_sp_vm = s[182];
    let sx_sp_lm = s[183];
    let sx_sp_fr = s[184];
    let sx_sp_st = s[185];
    let sx_sp_ld = s[186];
    let adv_ok = s[187];
    let p2_src = s[188];
    let p2_pr = s[189];
    let p2_mod = s[190];
    let p2_res = s[191];
    let p2_irs = s[192];
    let p2_cs = s[193];
    let p2_sl = s[194];
    let p2_ng = s[195];
    let p2_dup_cmp = s[196];
    let p2_lr = s[197];
    let p2_lv = s[198];
    let p2_fwd_ir = s[199];
    let p2_loop_ir = s[200];
    let p2_dbl_mov = s[201];
    let p2_dbl_lea = s[202];
    let p2_boom5 = s[203];
    let p2_jmps = s[204];
    let p2_ripr_r11 = s[205];
    let p2_ripr_mv11 = s[206];
    let p2_ripr_chain11 = s[207];
    let p2_ripr_jc = s[208];
    let p2_ripr_jit_mv = s[209];
    let p2_ripr_jit_ch = s[210];
    let p2_setcc_live = s[211];
    let p2_sib_st = s[212];
    let p2_ovl_st = s[213];
    let p2_sib_esc = s[214];
    let p2_mv_tcst = s[215];
    let p2_sw_drop_et = s[216];
    let p2_ripr_peep11 = s[217];
    let p2_drop_inv = s[218];
    let p2_sv_only_m = s[219];
    let p2_ddb_res = s[220];
    let p2_ddb_addr = s[221];
    let p2_ddb_rip17 = s[222];
    let p2_ddb_quad47 = s[223];
    let p2_ddb_cyc3 = s[224];
    let p2_ddb_align = s[225];
    let p2_jtbl_nostatic = s[226];
    let p2_ccw_rax = s[227];
    let p2_ext_tg = s[228];
    let p2_fxguard_const = s[229];
    let p2_pred_copy_const = s[230];
    let peep2_ok = if (!p2_mod.is_none()) {
        if (!al_truthy(&(xa_air_err_p(p2_res)))) {
            if al_truthy(&(xa_be_x64_ir_has_exact_op_p(p2_fxguard_const, vec![1, 1, 2]))) {
                if (!(al_truthy(&(xa_be_x64_ir_has_exact_op_p(p2_fxguard_const, vec![4, 1, 7]))))) {
                    if al_truthy(&(xa_be_x64_ir_has_exact_op_p(p2_pred_copy_const, vec![1, 15, 0]))) {
                        if al_truthy(&(xa_be_x64_ir_has_exact_op_p(p2_pred_copy_const, vec![1, 14, 0]))) {
                            if al_truthy(&(xa_be_x64_ir_has_exact_op_p(p2_pred_copy_const, vec![1, 15, 3]))) {
                                if (!(al_truthy(&(xa_be_x64_ir_has_exact_op_p(p2_pred_copy_const, vec![4, 15, 7]))))) {
                                    if (!(al_truthy(&(xa_be_x64_ir_has_exact_op_p(p2_pred_copy_const, vec![4, 14, 7]))))) {
                                        if al_truthy(&(xa_be_x64_ir_has_exact_op_p(p2_mv_tcst, vec![150, 224, 0]))) {
                                            if p2_sw_drop_et.is_none() {
                                                if al_truthy(&(xa_be_x64_ir_has_exact_op_p(p2_ripr_peep11, vec![1, 0, 11]))) {
                                                    if al_truthy(&(xa_be_x64_ir_has_exact_op_p(p2_drop_inv, vec![1, 0, 7]))) {
                                                        if (!(al_truthy(&(xa_be_x64_ir_has_exact_op_p(p2_drop_inv, vec![4, 0, 0]))))) {
                                                            if (!(al_truthy(&(xa_be_x64_ir_has_exact_op_p(p2_drop_inv, vec![163, 0, 0]))))) {
                                                                if al_truthy(&(xa_be_x64_sw_fc_callee_ok_p("xfn_sv", p2_sv_only_m, None))) {
                                                                    if (!(al_truthy(&(xa_be_x64_sw_fc_callee_ok_p("xfn_mv", p2_sv_only_m, None))))) {
                                                                        if al_truthy(&(xa_be_x64_sw_fc_callee_ok_p("xfn_mv", p2_sv_only_m, true))) {
                                                                            if (!(al_truthy(&(xa_be_x64_sw_fc_callee_ok_p("rt_cmp", p2_sv_only_m, true))))) {
                                                                                if al_truthy(&(xa_be_x64_sw_fc_callee_ok_p("rt_b_vec_ref", p2_sv_only_m, None))) {
                                                                                    if (!(al_truthy(&(xa_be_x64_ir_has_exact_op_p(p2_ddb_res, vec![0, 99]))))) {
                                                                                        if (xa_be_x64_drop_dead_blks(p2_ddb_addr, None) == p2_ddb_addr) {
                                                                                            if (xa_be_x64_drop_dead_blks(p2_ddb_rip17, None) == p2_ddb_rip17) {
                                                                                                if (xa_be_x64_drop_dead_blks(p2_ddb_quad47, None) == p2_ddb_quad47) {
                                                                                                    if (!(al_truthy(&(xa_be_x64_ir_has_exact_op_p(p2_ddb_cyc3, vec![0, 10]))))) {
                                                                                                        if (!(al_truthy(&(xa_be_x64_ir_has_exact_op_p(p2_ddb_cyc3, vec![0, 20]))))) {
                                                                                                            if al_truthy(&(xa_be_x64_ir_has_exact_op_p(p2_ddb_cyc3, vec![0, 30]))) {
                                                                                                                if al_truthy(&(xa_be_x64_ir_has_exact_op_p(p2_ddb_cyc3, vec![7, 30]))) {
                                                                                                                    if (!(al_truthy(&(xa_be_x64_ir_has_exact_op_p(p2_ddb_align, vec![0, 99]))))) {
                                                                                                                        if al_truthy(&(xa_be_x64_ir_has_exact_op_p(p2_ddb_align, vec![51]))) {
                                                                                                                            if al_truthy(&(xa_be_x64_ir_has_exact_op_p(p2_ddb_align, vec![0, 10]))) {
                                                                                                                                if al_truthy(&(xa_be_x64_ir_has_exact_op_p(p2_jtbl_nostatic, vec![5, "e", 10]))) {
                                                                                                                                    if (!p2_ccw_rax.is_none()) {
                                                                                                                                        if (!((nth(0, p2_ccw_rax) & 1) == 0)) {
                                                                                                                                            if (!p2_ext_tg.contains_key(10)) {
                                                                                                                                                if p2_ext_tg.contains_key(20) {
                                                                                                                                                    if al_truthy(&(xa_be_x64_ir_has_op_p(p2_cs, 76))) {
                                                                                                                                                        if (!(al_truthy(&(xa_be_x64_ir_has_op_p(p2_cs, 140))))) {
                                                                                                                                                            if (!(al_truthy(&(xa_be_x64_ir_has_op_p(p2_cs, 141))))) {
                                                                                                                                                                if al_truthy(&(xa_be_x64_ir_has_op_p(p2_sl, 44))) {
                                                                                                                                                                    if (!(al_truthy(&(xa_be_x64_ir_has_op_p(p2_sl, 34))))) {
                                                                                                                                                                        if al_truthy(&(xa_be_x64_ir_has_op_p(p2_ng, 61))) {
                                                                                                                                                                            if (xa_be_x64_ir_count_op(p2_dup_cmp, 10, 0) == 1) {
                                                                                                                                                                                if al_truthy(&(xa_be_x64_ir_has_exact_op_p(p2_lr, vec![16, 0, "g_sym"]))) {
                                                                                                                                                                                    if al_truthy(&(xa_be_x64_ir_has_exact_op_p(p2_lr, vec![44, 1, 2, 3, 8]))) {
                                                                                                                                                                                        if (!(al_truthy(&(xa_be_x64_ir_has_exact_op_p(p2_lv, vec![1, 8, 7]))))) {
                                                                                                                                                                                            if (!(al_truthy(&(xa_be_x64_ir_has_op_p(p2_lv, 140))))) {
                                                                                                                                                                                                if al_truthy(&(xa_be_x64_ir_has_exact_op_p(p2_lv, vec![5, "b", 1]))) {
                                                                                                                                                                                                    if al_truthy(&(xa_be_x64_ir_has_exact_op_p(p2_lv, vec![14, 0, 7, 8]))) {
                                                                                                                                                                                                        if al_truthy(&(xa_be_x64_ir_has_exact_op_p(p2_lv, vec![163, 0, 0]))) {
                                                                                                                                                                                                            if al_truthy(&(xa_be_x64_ir_has_exact_op_p(p2_fwd_ir, vec![10, 7, 7]))) {
                                                                                                                                                                                                                if (!(al_truthy(&(xa_be_x64_ir_has_exact_op_p(p2_fwd_ir, vec![1, 1, 7]))))) {
                                                                                                                                                                                                                    if al_truthy(&(xa_be_x64_ir_has_exact_op_p(p2_loop_ir, vec![10, 1, 0]))) {
                                                                                                                                                                                                                        if al_truthy(&(xa_be_x64_ir_has_exact_op_p(p2_loop_ir, vec![1, 1, 7]))) {
                                                                                                                                                                                                                            if al_truthy(&(xa_be_x64_ir_has_exact_op_p(p2_dbl_mov, vec![148, 0, 7, 7, 0, 0]))) {
                                                                                                                                                                                                                                if al_truthy(&(xa_be_x64_ir_has_exact_op_p(p2_dbl_lea, vec![148, 0, 8, 8, 0, 0]))) {
                                                                                                                                                                                                                                    if al_truthy(&(xa_be_x64_ir_has_exact_op_p(p2_boom5, vec![148, 0, 8, 8, 0, 0]))) {
                                                                                                                                                                                                                                        if al_truthy(&(xa_be_x64_ir_has_exact_op_p(p2_jmps, vec![1, 0, 1]))) {
                                                                                                                                                                                                                                            if (!(al_truthy(&(xa_be_x64_ir_has_op_p(p2_ripr_r11, 17))))) {
                                                                                                                                                                                                                                                if (!(al_truthy(&(xa_be_x64_ir_has_exact_op_p(p2_ripr_mv11, vec![17, "ext_g", 11]))))) {
                                                                                                                                                                                                                                                    if (!(al_truthy(&(xa_be_x64_ir_has_exact_op_p(p2_ripr_chain11, vec![17, "ext_g", 11]))))) {
                                                                                                                                                                                                                                                        if pairp(nth(0, p2_ripr_jit_mv)) {
                                                                                                                                                                                                                                                            if pairp(nth(0, p2_ripr_jit_ch)) {
                                                                                                                                                                                                                                                                if (!(al_truthy(&(xa_be_x64_ir_has_op_p(p2_setcc_live, 140))))) {
                                                                                                                                                                                                                                                                    if (!(al_truthy(&(xa_be_x64_ir_has_op_p(p2_setcc_live, 141))))) {
                                                                                                                                                                                                                                                                        if al_truthy(&(xa_be_x64_ir_has_exact_op_p(p2_setcc_live, vec![5, "ge", 10]))) {
                                                                                                                                                                                                                                                                            if al_truthy(&(xa_be_x64_ir_has_exact_op_p(p2_setcc_live, vec![4, 8, 1]))) {
                                                                                                                                                                                                                                                                                if al_truthy(&(xa_be_x64_ir_has_exact_op_p(p2_setcc_live, vec![4, 8, 0]))) {
                                                                                                                                                                                                                                                                                    if (!(al_truthy(&(xa_be_x64_ir_has_op_p(p2_setcc_live, 10))))) {
                                                                                                                                                                                                                                                                                        if al_truthy(&({
                                                                                                                                                                                                                                                                                                let mp = xa_be_x64_liveness_opt(
                                                                                                                                                                                                                                                                                                    vec![
                                                                                                                                                                                                                                                                                                        vec![0, "xfn_setcc_mp"],
                                                                                                                                                                                                                                                                                                        vec![22, 7, 6],
                                                                                                                                                                                                                                                                                                        vec![140, "l", 8],
                                                                                                                                                                                                                                                                                                        vec![141, 8],
                                                                                                                                                                                                                                                                                                        vec![10, 8, 0],
                                                                                                                                                                                                                                                                                                        vec![6, "e", 10],
                                                                                                                                                                                                                                                                                                        vec![1, 0, 8],
                                                                                                                                                                                                                                                                                                        vec![21],
                                                                                                                                                                                                                                                                                                        vec![0, 11],
                                                                                                                                                                                                                                                                                                        vec![4, 8, 3],
                                                                                                                                                                                                                                                                                                        vec![7, 10],
                                                                                                                                                                                                                                                                                                        vec![0, 10],
                                                                                                                                                                                                                                                                                                        vec![14, 0, 8, 5],
                                                                                                                                                                                                                                                                                                        vec![21]
                                                                                                                                                                                                                                                                                                    ]
                                                                                                                                                                                                                                                                                                );
                                                                                                                                                                                                                                                                                                if al_truthy(&(xa_be_x64_ir_has_exact_op_p(mp, vec![140, "l", 8]))) {
                                                                                                                                                                                                                                                                                                    if al_truthy(&(xa_be_x64_ir_has_exact_op_p(mp, vec![141, 8]))) {
                                                                                                                                                                                                                                                                                                        if al_truthy(&(xa_be_x64_ir_has_exact_op_p(mp, vec![6, "ge", 10]))) {
                                                                                                                                                                                                                                                                                                            (!(al_truthy(&(xa_be_x64_ir_has_op_p(mp, 10)))))
                                                                                                                                                                                                                                                                                                        } else {
                                                                                                                                                                                                                                                                                                            None
                                                                                                                                                                                                                                                                                                        }
                                                                                                                                                                                                                                                                                                    } else {
                                                                                                                                                                                                                                                                                                        None
                                                                                                                                                                                                                                                                                                    }
                                                                                                                                                                                                                                                                                                } else {
                                                                                                                                                                                                                                                                                                    None
                                                                                                                                                                                                                                                                                                }
                                                                                                                                                                                                                                                                                            })) {
                                                                                                                                                                                                                                                                                            if al_truthy(&({
                                                                                                                                                                                                                                                                                                    let p2_setcc_mp = xa_be_x64_liveness_opt(
                                                                                                                                                                                                                                                                                                        vec![
                                                                                                                                                                                                                                                                                                            vec![0, "xfn_setcc_mp2"],
                                                                                                                                                                                                                                                                                                            vec![10, 9, 0],
                                                                                                                                                                                                                                                                                                            vec![5, "e", 10],
                                                                                                                                                                                                                                                                                                            vec![22, 7, 6],
                                                                                                                                                                                                                                                                                                            vec![140, "l", 8],
                                                                                                                                                                                                                                                                                                            vec![141, 8],
                                                                                                                                                                                                                                                                                                            vec![10, 8, 0],
                                                                                                                                                                                                                                                                                                            vec![6, "e", 10],
                                                                                                                                                                                                                                                                                                            vec![1, 0, 8],
                                                                                                                                                                                                                                                                                                            vec![21],
                                                                                                                                                                                                                                                                                                            vec![0, 10],
                                                                                                                                                                                                                                                                                                            vec![14, 0, 8, 5],
                                                                                                                                                                                                                                                                                                            vec![21]
                                                                                                                                                                                                                                                                                                        ]
                                                                                                                                                                                                                                                                                                    );
                                                                                                                                                                                                                                                                                                    if al_truthy(&(xa_be_x64_ir_has_exact_op_p(p2_setcc_mp, vec![140, "l", 8]))) {
                                                                                                                                                                                                                                                                                                        if al_truthy(&(xa_be_x64_ir_has_exact_op_p(p2_setcc_mp, vec![141, 8]))) {
                                                                                                                                                                                                                                                                                                            xa_be_x64_ir_has_exact_op_p(p2_setcc_mp, vec![6, "ge", 10])
                                                                                                                                                                                                                                                                                                        } else {
                                                                                                                                                                                                                                                                                                            None
                                                                                                                                                                                                                                                                                                        }
                                                                                                                                                                                                                                                                                                    } else {
                                                                                                                                                                                                                                                                                                        None
                                                                                                                                                                                                                                                                                                    }
                                                                                                                                                                                                                                                                                                })) {
                                                                                                                                                                                                                                                                                                if al_truthy(&(xa_be_x64_ir_has_exact_op_p(p2_sib_st, vec![2, 0, 5, -16]))) {
                                                                                                                                                                                                                                                                                                    if al_truthy(&(xa_be_x64_ir_has_exact_op_p(p2_ovl_st, vec![2, 0, 5, -16]))) {
                                                                                                                                                                                                                                                                                                        if al_truthy(&(xa_be_x64_ir_has_exact_op_p(p2_sib_esc, vec![2, 0, 5, -16]))) {
                                                                                                                                                                                                                                                                                                            if (xa_be_x64_peep_fold_lea_load(vec![14, 8, 5, -16], vec![148, 8, 7, 8, 0, 0])).is_none() {
                                                                                                                                                                                                                                                                                                                xa_be_x64_ins_rbp_below_p(vec![148, 8, 7, 5, 0, -16], -8)
                                                                                                                                                                                                                                                                                                            } else {
                                                                                                                                                                                                                                                                                                                None
                                                                                                                                                                                                                                                                                                            }
                                                                                                                                                                                                                                                                                                        } else {
                                                                                                                                                                                                                                                                                                            None
                                                                                                                                                                                                                                                                                                        }
                                                                                                                                                                                                                                                                                                    } else {
                                                                                                                                                                                                                                                                                                        None
                                                                                                                                                                                                                                                                                                    }
                                                                                                                                                                                                                                                                                                } else {
                                                                                                                                                                                                                                                                                                    None
                                                                                                                                                                                                                                                                                                }
                                                                                                                                                                                                                                                                                            } else {
                                                                                                                                                                                                                                                                                                None
                                                                                                                                                                                                                                                                                            }
                                                                                                                                                                                                                                                                                        } else {
                                                                                                                                                                                                                                                                                            None
                                                                                                                                                                                                                                                                                        }
                                                                                                                                                                                                                                                                                    } else {
                                                                                                                                                                                                                                                                                        None
                                                                                                                                                                                                                                                                                    }
                                                                                                                                                                                                                                                                                } else {
                                                                                                                                                                                                                                                                                    None
                                                                                                                                                                                                                                                                                }
                                                                                                                                                                                                                                                                            } else {
                                                                                                                                                                                                                                                                                None
                                                                                                                                                                                                                                                                            }
                                                                                                                                                                                                                                                                        } else {
                                                                                                                                                                                                                                                                            None
                                                                                                                                                                                                                                                                        }
                                                                                                                                                                                                                                                                    } else {
                                                                                                                                                                                                                                                                        None
                                                                                                                                                                                                                                                                    }
                                                                                                                                                                                                                                                                } else {
                                                                                                                                                                                                                                                                    None
                                                                                                                                                                                                                                                                }
                                                                                                                                                                                                                                                            } else {
                                                                                                                                                                                                                                                                None
                                                                                                                                                                                                                                                            }
                                                                                                                                                                                                                                                        } else {
                                                                                                                                                                                                                                                            None
                                                                                                                                                                                                                                                        }
                                                                                                                                                                                                                                                    } else {
                                                                                                                                                                                                                                                        None
                                                                                                                                                                                                                                                    }
                                                                                                                                                                                                                                                } else {
                                                                                                                                                                                                                                                    None
                                                                                                                                                                                                                                                }
                                                                                                                                                                                                                                            } else {
                                                                                                                                                                                                                                                None
                                                                                                                                                                                                                                            }
                                                                                                                                                                                                                                        } else {
                                                                                                                                                                                                                                            None
                                                                                                                                                                                                                                        }
                                                                                                                                                                                                                                    } else {
                                                                                                                                                                                                                                        None
                                                                                                                                                                                                                                    }
                                                                                                                                                                                                                                } else {
                                                                                                                                                                                                                                    None
                                                                                                                                                                                                                                }
                                                                                                                                                                                                                            } else {
                                                                                                                                                                                                                                None
                                                                                                                                                                                                                            }
                                                                                                                                                                                                                        } else {
                                                                                                                                                                                                                            None
                                                                                                                                                                                                                        }
                                                                                                                                                                                                                    } else {
                                                                                                                                                                                                                        None
                                                                                                                                                                                                                    }
                                                                                                                                                                                                                } else {
                                                                                                                                                                                                                    None
                                                                                                                                                                                                                }
                                                                                                                                                                                                            } else {
                                                                                                                                                                                                                None
                                                                                                                                                                                                            }
                                                                                                                                                                                                        } else {
                                                                                                                                                                                                            None
                                                                                                                                                                                                        }
                                                                                                                                                                                                    } else {
                                                                                                                                                                                                        None
                                                                                                                                                                                                    }
                                                                                                                                                                                                } else {
                                                                                                                                                                                                    None
                                                                                                                                                                                                }
                                                                                                                                                                                            } else {
                                                                                                                                                                                                None
                                                                                                                                                                                            }
                                                                                                                                                                                        } else {
                                                                                                                                                                                            None
                                                                                                                                                                                        }
                                                                                                                                                                                    } else {
                                                                                                                                                                                        None
                                                                                                                                                                                    }
                                                                                                                                                                                } else {
                                                                                                                                                                                    None
                                                                                                                                                                                }
                                                                                                                                                                            } else {
                                                                                                                                                                                None
                                                                                                                                                                            }
                                                                                                                                                                        } else {
                                                                                                                                                                            None
                                                                                                                                                                        }
                                                                                                                                                                    } else {
                                                                                                                                                                        None
                                                                                                                                                                    }
                                                                                                                                                                } else {
                                                                                                                                                                    None
                                                                                                                                                                }
                                                                                                                                                            } else {
                                                                                                                                                                None
                                                                                                                                                            }
                                                                                                                                                        } else {
                                                                                                                                                            None
                                                                                                                                                        }
                                                                                                                                                    } else {
                                                                                                                                                        None
                                                                                                                                                    }
                                                                                                                                                } else {
                                                                                                                                                    None
                                                                                                                                                }
                                                                                                                                            } else {
                                                                                                                                                None
                                                                                                                                            }
                                                                                                                                        } else {
                                                                                                                                            None
                                                                                                                                        }
                                                                                                                                    } else {
                                                                                                                                        None
                                                                                                                                    }
                                                                                                                                } else {
                                                                                                                                    None
                                                                                                                                }
                                                                                                                            } else {
                                                                                                                                None
                                                                                                                            }
                                                                                                                        } else {
                                                                                                                            None
                                                                                                                        }
                                                                                                                    } else {
                                                                                                                        None
                                                                                                                    }
                                                                                                                } else {
                                                                                                                    None
                                                                                                                }
                                                                                                            } else {
                                                                                                                None
                                                                                                            }
                                                                                                        } else {
                                                                                                            None
                                                                                                        }
                                                                                                    } else {
                                                                                                        None
                                                                                                    }
                                                                                                } else {
                                                                                                    None
                                                                                                }
                                                                                            } else {
                                                                                                None
                                                                                            }
                                                                                        } else {
                                                                                            None
                                                                                        }
                                                                                    } else {
                                                                                        None
                                                                                    }
                                                                                } else {
                                                                                    None
                                                                                }
                                                                            } else {
                                                                                None
                                                                            }
                                                                        } else {
                                                                            None
                                                                        }
                                                                    } else {
                                                                        None
                                                                    }
                                                                } else {
                                                                    None
                                                                }
                                                            } else {
                                                                None
                                                            }
                                                        } else {
                                                            None
                                                        }
                                                    } else {
                                                        None
                                                    }
                                                } else {
                                                    None
                                                }
                                            } else {
                                                None
                                            }
                                        } else {
                                            None
                                        }
                                    } else {
                                        None
                                    }
                                } else {
                                    None
                                }
                            } else {
                                None
                            }
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    };
    xa_be_x64_selftest_c18(vec![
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
}

/// Continuation #17 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks.
pub fn xa_be_x64_selftest_c18(s: Val) -> Val {
    let _jtbl_mask_check = s[0];
    let abi_vec = s[1];
    let abi_cons = s[2];
    let abi_fxadd = s[3];
    let abi_vsum = s[4];
    let abi_auw = s[5];
    let abi_self = s[6];
    let abi_unk = s[7];
    let abi_schk = s[8];
    let abi_srstr = s[9];
    let abi_srsym = s[10];
    let abi_mgsr = s[11];
    let abi_sreq = s[12];
    let abi_nump = s[13];
    let abi_v2i = s[14];
    let abi_i2v = s[15];
    let abi_fbox = s[16];
    let abi_rst = s[17];
    let abi_rsp = s[18];
    let abi_rdl = s[19];
    let abi_rmb = s[20];
    let abi_par = s[21];
    let abi_fut = s[22];
    let abi_frc = s[23];
    let abi_spw = s[24];
    let abi_snd = s[25];
    let abi_rcv = s[26];
    let abi_rtm = s[27];
    let abi_mon = s[28];
    let abi_pmp = s[29];
    let abi_pmv = s[30];
    let abi_pfd = s[31];
    let abi_hmc = s[32];
    let hijack_fm = s[33];
    let abi_ok = s[34];
    let air_src = s[35];
    let pr = s[36];
    let parsed_ok = s[37];
    let mod_ir = s[38];
    let fn_lbl_map = s[39];
    let cmod0 = s[40];
    let res_full = s[41];
    let res_fast = s[42];
    let full_ok = s[43];
    let fast_ok = s[44];
    let m3_ir = s[45];
    let arith_ir = s[46];
    let simd_ir = s[47];
    let leaf_ir = s[48];
    let self_gc_ir = s[49];
    let m3_checks = s[50];
    let peep_ok = s[51];
    let vb_src = s[52];
    let vb_pr = s[53];
    let vb_res = s[54];
    let vb_ok = s[55];
    let cs_src = s[56];
    let cs_pr = s[57];
    let cs_fn0 = s[58];
    let cs_blk0 = s[59];
    let cs_insts = s[60];
    let cs_fn1 = s[61];
    let cs_res_full = s[62];
    let cs_res_fast = s[63];
    let cs_ok = s[64];
    let par_cmod = s[65];
    let par_lbl_ok = s[66];
    let neg_chk = s[67];
    let neg_ok = s[68];
    let h2_src = s[69];
    let h2_pr = s[70];
    let h2_opt = s[71];
    let h2_res = s[72];
    let h2_ok = s[73];
    let self_counted_ok = s[74];
    let priv_src = s[75];
    let priv_pr = s[76];
    let priv_mod = s[77];
    let priv_nopriv_err = s[78];
    let priv_res_full = s[79];
    let priv_res_fast = s[80];
    let priv_ir_full = s[81];
    let priv_ir_fast = s[82];
    let priv_ok = s[83];
    let m4b_sys_ok = s[84];
    let m4b_src = s[85];
    let m4b_pr = s[86];
    let m4b_mod = s[87];
    let m4b_res = s[88];
    let m4b_irs = s[89];
    let m4b_al_ir = s[90];
    let m4b_fl_ir = s[91];
    let m4b_sy_ir = s[92];
    let m4b_ok = s[93];
    let sh_fr = s[94];
    let sh_vm = s[95];
    let sh_lm = s[96];
    let sh_ir = s[97];
    let sh_ok = s[98];
    let lim_ok = s[99];
    let sx_vm = s[100];
    let sx_lm = s[101];
    let sx_l64 = s[102];
    let sx_l32 = s[103];
    let sx_l8 = s[104];
    let sx_s64 = s[105];
    let sx_s32 = s[106];
    let sx_s8 = s[107];
    let sx_rbp = s[108];
    let sx_r13 = s[109];
    let sx_rsp = s[110];
    let sx_r12 = s[111];
    let sx_d16 = s[112];
    let sx_sd16 = s[113];
    let sx_ok = s[114];
    let r3_nogc_ok = s[115];
    let r3_src = s[116];
    let r3_pr = s[117];
    let r3_mod = s[118];
    let r3_fn_map = s[119];
    let r3_res = s[120];
    let r3_irs = s[121];
    let r3_clz_ir = s[122];
    let r3_sel_ir = s[123];
    let r3_load_ir = s[124];
    let r3_bsw_ir = s[125];
    let r3_mem_ir = s[126];
    let sel_vm = s[127];
    let sel_lm_c = s[128];
    let sel_c_alias = s[129];
    let sel_t_alias = s[130];
    let sel_f_alias = s[131];
    let sel_str_c = s[132];
    let clz_alias = s[133];
    let r3_ok = s[134];
    let r4e_src = s[135];
    let r4e_pr = s[136];
    let r4e_mod = s[137];
    let r4e_res = s[138];
    let r4e_irs = s[139];
    let r4e_mcp_ir = s[140];
    let r4e_clo_ir = s[141];
    let r4e_ok = s[142];
    let abi_f64str = s[143];
    let r5_src = s[144];
    let r5_pr = s[145];
    let r5_mod = s[146];
    let r5_res = s[147];
    let r5_irs = s[148];
    let r5_ops_ir = s[149];
    let r5_f64_ir = s[150];
    let r5_cr_ir = s[151];
    let tc_auw_idx = s[152];
    let tc_mvc_idx = s[153];
    let tc_mvm_idx = s[154];
    let wb_only_pr = s[155];
    let wb_only_refs = s[156];
    let r5_cmp0 = s[157];
    let r5_ok = s[158];
    let bj_pr = s[159];
    let bj_mod = s[160];
    let bj_fmap = s[161];
    let bj_res = s[162];
    let bj_ir = s[163];
    let bi_and_ok = s[164];
    let bi_bj_ok = s[165];
    let fl_peep = s[166];
    let live_flags = s[167];
    let zero_live = s[168];
    let jump_dead = s[169];
    let zero_jump = s[170];
    let zero_dead = s[171];
    let removed_sink = s[172];
    let zero_through_o2 = s[173];
    let test_after_nop = s[174];
    let test_through_o2 = s[175];
    let test_o2_tail = s[176];
    let lea_copy = s[177];
    let lea_live = s[178];
    let p_inv = s[179];
    let p_dmv = s[180];
    let p_add = s[181];
    let sx_sp_vm = s[182];
    let sx_sp_lm = s[183];
    let sx_sp_fr = s[184];
    let sx_sp_st = s[185];
    let sx_sp_ld = s[186];
    let adv_ok = s[187];
    let p2_src = s[188];
    let p2_pr = s[189];
    let p2_mod = s[190];
    let p2_res = s[191];
    let p2_irs = s[192];
    let p2_cs = s[193];
    let p2_sl = s[194];
    let p2_ng = s[195];
    let p2_dup_cmp = s[196];
    let p2_lr = s[197];
    let p2_lv = s[198];
    let p2_fwd_ir = s[199];
    let p2_loop_ir = s[200];
    let p2_dbl_mov = s[201];
    let p2_dbl_lea = s[202];
    let p2_boom5 = s[203];
    let p2_jmps = s[204];
    let p2_ripr_r11 = s[205];
    let p2_ripr_mv11 = s[206];
    let p2_ripr_chain11 = s[207];
    let p2_ripr_jc = s[208];
    let p2_ripr_jit_mv = s[209];
    let p2_ripr_jit_ch = s[210];
    let p2_setcc_live = s[211];
    let p2_sib_st = s[212];
    let p2_ovl_st = s[213];
    let p2_sib_esc = s[214];
    let p2_mv_tcst = s[215];
    let p2_sw_drop_et = s[216];
    let p2_ripr_peep11 = s[217];
    let p2_drop_inv = s[218];
    let p2_sv_only_m = s[219];
    let p2_ddb_res = s[220];
    let p2_ddb_addr = s[221];
    let p2_ddb_rip17 = s[222];
    let p2_ddb_quad47 = s[223];
    let p2_ddb_cyc3 = s[224];
    let p2_ddb_align = s[225];
    let p2_jtbl_nostatic = s[226];
    let p2_ccw_rax = s[227];
    let p2_ext_tg = s[228];
    let p2_fxguard_const = s[229];
    let peep2_ok = s[230];
    let r2_st = xa_be_x64_r2_selftest();
    let r2_ok = al_eq(r2_st, true);
    let cg3_st = xa_be_x64_cg3_selftest();
    let cg3_ok = al_eq(cg3_st, true);
    let lep_st = xa_be_x64_load_extra_params(true, None, sx_sp_fr, vec![None, None, cmod0]);
    let lep_ok = xa_be_x64_ir_has_exact_op_p(nth(0, lep_st), vec![150, 200, 0]);
    let raw_ok = if al_truthy(&(lep_ok)) {
        if al_truthy(&(xa_be_x64_raw_str_align_ok_p(24))) {
            xa_be_x64_bclo_align_ok_p()
        } else {
            None
        }
    } else {
        None
    };
    let jit_res = xa_be_x64_jit_selftest(cmod0);
    let jit_ok = al_eq(jit_res, true);
    let simd_st = xa_be_x64_simd_selftest();
    let simd_ok = al_eq(simd_st, true);
    let sg_st = xa_be_x64_guard_selftest(cmod0);
    let sg_ok = al_eq(sg_st, true);
    let ss_st = xa_be_x64_steady_selftest(cmod0);
    let ss_ok = al_eq(ss_st, true);
    let all_ok = if al_truthy(&(abi_ok)) {
        if al_truthy(&(parsed_ok)) {
            if al_truthy(&(full_ok)) {
                if al_truthy(&(fast_ok)) {
                    if al_truthy(&(m3_checks)) {
                        if al_truthy(&(peep_ok)) {
                            if al_truthy(&(vb_ok)) {
                                if al_truthy(&(cs_ok)) {
                                    if al_truthy(&(par_lbl_ok)) {
                                        if al_truthy(&(neg_ok)) {
                                            if al_truthy(&(h2_ok)) {
                                                if al_truthy(&(self_counted_ok)) {
                                                    if al_truthy(&(priv_ok)) {
                                                        if al_truthy(&(m4b_ok)) {
                                                            if al_truthy(&(sh_ok)) {
                                                                if al_truthy(&(lim_ok)) {
                                                                    if al_truthy(&(sx_ok)) {
                                                                        if al_truthy(&(r3_ok)) {
                                                                            if al_truthy(&(r4e_ok)) {
                                                                                if al_truthy(&(r5_ok)) {
                                                                                    if al_truthy(&(adv_ok)) {
                                                                                        if al_truthy(&(peep2_ok)) {
                                                                                            if al_truthy(&(r2_ok)) {
                                                                                                if al_truthy(&(cg3_ok)) {
                                                                                                    if al_truthy(&(raw_ok)) {
                                                                                                        if al_truthy(&(jit_ok)) {
                                                                                                            (if al_truthy(&(simd_ok)) { (if al_truthy(&(sg_ok)) { ss_ok } else { None }) } else { None })
                                                                                                        } else {
                                                                                                            None
                                                                                                        }
                                                                                                    } else {
                                                                                                        None
                                                                                                    }
                                                                                                } else {
                                                                                                    None
                                                                                                }
                                                                                            } else {
                                                                                                None
                                                                                            }
                                                                                        } else {
                                                                                            None
                                                                                        }
                                                                                    } else {
                                                                                        None
                                                                                    }
                                                                                } else {
                                                                                    None
                                                                                }
                                                                            } else {
                                                                                None
                                                                            }
                                                                        } else {
                                                                            None
                                                                        }
                                                                    } else {
                                                                        None
                                                                    }
                                                                } else {
                                                                    None
                                                                }
                                                            } else {
                                                                None
                                                            }
                                                        } else {
                                                            None
                                                        }
                                                    } else {
                                                        None
                                                    }
                                                } else {
                                                    None
                                                }
                                            } else {
                                                None
                                            }
                                        } else {
                                            None
                                        }
                                    } else {
                                        None
                                    }
                                } else {
                                    None
                                }
                            } else {
                                None
                            }
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    };
    xa_be_x64_selftest_c19(vec![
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
}

/// Final continuation of `xa-be-x64-selftest`: unpacks the full state vec and returns the combined check report.
pub fn xa_be_x64_selftest_c19(s: Val) -> Val {
    let _jtbl_mask_check = s[0];
    let abi_vec = s[1];
    let abi_cons = s[2];
    let abi_fxadd = s[3];
    let abi_vsum = s[4];
    let abi_auw = s[5];
    let abi_self = s[6];
    let abi_unk = s[7];
    let abi_schk = s[8];
    let abi_srstr = s[9];
    let abi_srsym = s[10];
    let abi_mgsr = s[11];
    let abi_sreq = s[12];
    let abi_nump = s[13];
    let abi_v2i = s[14];
    let abi_i2v = s[15];
    let abi_fbox = s[16];
    let abi_rst = s[17];
    let abi_rsp = s[18];
    let abi_rdl = s[19];
    let abi_rmb = s[20];
    let abi_par = s[21];
    let abi_fut = s[22];
    let abi_frc = s[23];
    let abi_spw = s[24];
    let abi_snd = s[25];
    let abi_rcv = s[26];
    let abi_rtm = s[27];
    let abi_mon = s[28];
    let abi_pmp = s[29];
    let abi_pmv = s[30];
    let abi_pfd = s[31];
    let abi_hmc = s[32];
    let hijack_fm = s[33];
    let abi_ok = s[34];
    let air_src = s[35];
    let pr = s[36];
    let parsed_ok = s[37];
    let mod_ir = s[38];
    let fn_lbl_map = s[39];
    let cmod0 = s[40];
    let res_full = s[41];
    let res_fast = s[42];
    let full_ok = s[43];
    let fast_ok = s[44];
    let m3_ir = s[45];
    let arith_ir = s[46];
    let simd_ir = s[47];
    let leaf_ir = s[48];
    let self_gc_ir = s[49];
    let m3_checks = s[50];
    let peep_ok = s[51];
    let vb_src = s[52];
    let vb_pr = s[53];
    let vb_res = s[54];
    let vb_ok = s[55];
    let cs_src = s[56];
    let cs_pr = s[57];
    let cs_fn0 = s[58];
    let cs_blk0 = s[59];
    let cs_insts = s[60];
    let cs_fn1 = s[61];
    let cs_res_full = s[62];
    let cs_res_fast = s[63];
    let cs_ok = s[64];
    let par_cmod = s[65];
    let par_lbl_ok = s[66];
    let neg_chk = s[67];
    let neg_ok = s[68];
    let h2_src = s[69];
    let h2_pr = s[70];
    let h2_opt = s[71];
    let h2_res = s[72];
    let h2_ok = s[73];
    let self_counted_ok = s[74];
    let priv_src = s[75];
    let priv_pr = s[76];
    let priv_mod = s[77];
    let priv_nopriv_err = s[78];
    let priv_res_full = s[79];
    let priv_res_fast = s[80];
    let priv_ir_full = s[81];
    let priv_ir_fast = s[82];
    let priv_ok = s[83];
    let m4b_sys_ok = s[84];
    let m4b_src = s[85];
    let m4b_pr = s[86];
    let m4b_mod = s[87];
    let m4b_res = s[88];
    let m4b_irs = s[89];
    let m4b_al_ir = s[90];
    let m4b_fl_ir = s[91];
    let m4b_sy_ir = s[92];
    let m4b_ok = s[93];
    let sh_fr = s[94];
    let sh_vm = s[95];
    let sh_lm = s[96];
    let sh_ir = s[97];
    let sh_ok = s[98];
    let lim_ok = s[99];
    let sx_vm = s[100];
    let sx_lm = s[101];
    let sx_l64 = s[102];
    let sx_l32 = s[103];
    let sx_l8 = s[104];
    let sx_s64 = s[105];
    let sx_s32 = s[106];
    let sx_s8 = s[107];
    let sx_rbp = s[108];
    let sx_r13 = s[109];
    let sx_rsp = s[110];
    let sx_r12 = s[111];
    let sx_d16 = s[112];
    let sx_sd16 = s[113];
    let sx_ok = s[114];
    let r3_nogc_ok = s[115];
    let r3_src = s[116];
    let r3_pr = s[117];
    let r3_mod = s[118];
    let r3_fn_map = s[119];
    let r3_res = s[120];
    let r3_irs = s[121];
    let r3_clz_ir = s[122];
    let r3_sel_ir = s[123];
    let r3_load_ir = s[124];
    let r3_bsw_ir = s[125];
    let r3_mem_ir = s[126];
    let sel_vm = s[127];
    let sel_lm_c = s[128];
    let sel_c_alias = s[129];
    let sel_t_alias = s[130];
    let sel_f_alias = s[131];
    let sel_str_c = s[132];
    let clz_alias = s[133];
    let r3_ok = s[134];
    let r4e_src = s[135];
    let r4e_pr = s[136];
    let r4e_mod = s[137];
    let r4e_res = s[138];
    let r4e_irs = s[139];
    let r4e_mcp_ir = s[140];
    let r4e_clo_ir = s[141];
    let r4e_ok = s[142];
    let abi_f64str = s[143];
    let r5_src = s[144];
    let r5_pr = s[145];
    let r5_mod = s[146];
    let r5_res = s[147];
    let r5_irs = s[148];
    let r5_ops_ir = s[149];
    let r5_f64_ir = s[150];
    let r5_cr_ir = s[151];
    let tc_auw_idx = s[152];
    let tc_mvc_idx = s[153];
    let tc_mvm_idx = s[154];
    let wb_only_pr = s[155];
    let wb_only_refs = s[156];
    let r5_cmp0 = s[157];
    let r5_ok = s[158];
    let bj_pr = s[159];
    let bj_mod = s[160];
    let bj_fmap = s[161];
    let bj_res = s[162];
    let bj_ir = s[163];
    let bi_and_ok = s[164];
    let bi_bj_ok = s[165];
    let fl_peep = s[166];
    let live_flags = s[167];
    let zero_live = s[168];
    let jump_dead = s[169];
    let zero_jump = s[170];
    let zero_dead = s[171];
    let removed_sink = s[172];
    let zero_through_o2 = s[173];
    let test_after_nop = s[174];
    let test_through_o2 = s[175];
    let test_o2_tail = s[176];
    let lea_copy = s[177];
    let lea_live = s[178];
    let p_inv = s[179];
    let p_dmv = s[180];
    let p_add = s[181];
    let sx_sp_vm = s[182];
    let sx_sp_lm = s[183];
    let sx_sp_fr = s[184];
    let sx_sp_st = s[185];
    let sx_sp_ld = s[186];
    let adv_ok = s[187];
    let p2_src = s[188];
    let p2_pr = s[189];
    let p2_mod = s[190];
    let p2_res = s[191];
    let p2_irs = s[192];
    let p2_cs = s[193];
    let p2_sl = s[194];
    let p2_ng = s[195];
    let p2_dup_cmp = s[196];
    let p2_lr = s[197];
    let p2_lv = s[198];
    let p2_fwd_ir = s[199];
    let p2_loop_ir = s[200];
    let p2_dbl_mov = s[201];
    let p2_dbl_lea = s[202];
    let p2_boom5 = s[203];
    let p2_jmps = s[204];
    let p2_ripr_r11 = s[205];
    let p2_ripr_mv11 = s[206];
    let p2_ripr_chain11 = s[207];
    let p2_ripr_jc = s[208];
    let p2_ripr_jit_mv = s[209];
    let p2_ripr_jit_ch = s[210];
    let p2_setcc_live = s[211];
    let p2_sib_st = s[212];
    let p2_ovl_st = s[213];
    let p2_sib_esc = s[214];
    let p2_mv_tcst = s[215];
    let p2_sw_drop_et = s[216];
    let p2_ripr_peep11 = s[217];
    let p2_drop_inv = s[218];
    let p2_sv_only_m = s[219];
    let p2_ddb_res = s[220];
    let p2_ddb_addr = s[221];
    let p2_ddb_rip17 = s[222];
    let p2_ddb_quad47 = s[223];
    let p2_ddb_cyc3 = s[224];
    let p2_ddb_align = s[225];
    let p2_jtbl_nostatic = s[226];
    let p2_ccw_rax = s[227];
    let p2_ext_tg = s[228];
    let p2_fxguard_const = s[229];
    let peep2_ok = s[230];
    let r2_st = s[231];
    let r2_ok = s[232];
    let cg3_st = s[233];
    let cg3_ok = s[234];
    let lep_st = s[235];
    let lep_ok = s[236];
    let raw_ok = s[237];
    let jit_res = s[238];
    let jit_ok = s[239];
    let simd_st = s[240];
    let simd_ok = s[241];
    let sg_st = s[242];
    let sg_ok = s[243];
    let ss_st = s[244];
    let ss_ok = s[245];
    let all_ok = s[246];
    if al_truthy(&(all_ok)) {
        xa_air_ok(
            vec![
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
                (if al_truthy(&(full_ok)) { xa_list_len(nth(0, tail(res_full))) } else { 0 })
            ]
        )
    } else {
        xa_air_err(
            vec![
                sym("abi"),
                abi_ok,
                sym("parsed"),
                (if al_truthy(&(parsed_ok)) { true } else { tail(pr) }),
                sym("full"),
                (if al_truthy(&(xa_air_err_p(res_full))) { tail(res_full) } else { full_ok }),
                sym("fast"),
                (if al_truthy(&(xa_air_err_p(res_fast))) { tail(res_fast) } else { fast_ok }),
                sym("m3"),
                m3_checks,
                sym("peephole"),
                peep_ok,
                sym("val-bits"),
                (if al_truthy(&(xa_air_err_p(vb_res))) { tail(vb_res) } else { vb_ok }),
                sym("clo-self"),
                (if al_truthy(&(xa_air_err_p(cs_res_full))) { tail(cs_res_full) } else { cs_ok }),
                sym("par-lbl"),
                par_lbl_ok,
                sym("neg-caught"),
                neg_ok,
                sym("h2-big-shift"),
                (if al_truthy(&(xa_air_err_p(h2_res))) { tail(h2_res) } else { h2_ok }),
                sym("priv"),
                (if al_truthy(&(xa_air_err_p(priv_res_full))) { tail(priv_res_full) } else { priv_ok }),
                sym("m4b"),
                (if al_truthy(&(xa_air_err_p(m4b_res))) { tail(m4b_res) } else { (if al_truthy(&(m4b_ok)) { true } else { vec![
                    sym("sys"),
                    m4b_sys_ok,
                    sym("al18"),
                    xa_be_x64_ir_has_op_p(m4b_al_ir, 18),
                    sym("al14"),
                    xa_be_x64_ir_has_op_p(m4b_al_ir, 14),
                    sym("alchk"),
                    xa_be_x64_check_ir_opts(m4b_al_ir, None, 0, true),
                    sym("fl18"),
                    xa_be_x64_ir_has_op_p(m4b_fl_ir, 18),
                    sym("flchk"),
                    xa_be_x64_check_ir_opts(m4b_fl_ir, None, 0, true),
                    sym("sy53"),
                    xa_be_x64_ir_has_op_p(m4b_sy_ir, 53),
                    sym("sychk"),
                    xa_be_x64_check_ir_opts(m4b_sy_ir, None, 0, true)
                ] }) }),
                sym("shift-clobber"),
                sh_ok,
                sym("limits"),
                lim_ok,
                sym("sib-loadx-storex"),
                vec![
                    sym("l64"),
                    xa_be_x64_ir_has_exact_op_p(sx_l64, vec![44, 2, 0, 1]),
                    sym("l64len"),
                    xa_list_len(sx_l64),
                    sym("l32"),
                    xa_be_x64_ir_has_exact_op_p(sx_l32, vec![120, 2, 0, 1]),
                    sym("l32sh"),
                    xa_be_x64_ir_count_op(sx_l32, 34, 0),
                    sym("l32sa"),
                    xa_be_x64_ir_count_op(sx_l32, 36, 0),
                    sym("l8"),
                    xa_be_x64_ir_has_exact_op_p(sx_l8, vec![40, 2, 0, 1]),
                    sym("s64"),
                    xa_be_x64_ir_has_exact_op_p(sx_s64, vec![45, 0, 1, 2]),
                    sym("s32"),
                    xa_be_x64_ir_has_exact_op_p(sx_s32, vec![43, 0, 1, 2]),
                    sym("s8"),
                    xa_be_x64_ir_has_exact_op_p(sx_s8, vec![41, 0, 1, 2]),
                    sym("rbp"),
                    xa_be_x64_ir_has_exact_op_p(sx_rbp, vec![44, 2, 5, 1]),
                    sym("r13"),
                    xa_be_x64_ir_has_exact_op_p(sx_r13, vec![44, 2, 13, 1]),
                    sym("rsp"),
                    vec![
                        (!(al_truthy(&(xa_be_x64_ir_has_op_p(sx_rsp, 44))))),
                        xa_be_x64_ir_has_exact_op_p(sx_rsp, vec![148, 11, 0, 11, 3, 0])
                    ],
                    sym("r12"),
                    vec![xa_be_x64_ir_has_exact_op_p(sx_r12, vec![44, 2, 0, 12]), xa_list_len(sx_r12)],
                    sym("d16"),
                    xa_be_x64_ir_has_exact_op_p(sx_d16, vec![44, 2, 0, 1, 16]),
                    sym("sd16"),
                    xa_be_x64_ir_has_exact_op_p(sx_sd16, vec![45, 0, 1, 2, 16]),
                    sym("chk1"),
                    xa_be_x64_check_ir_opts(
                        cons(vec![0, "xfn_sx"], xa_append_fast(sx_rbp, vec![vec![21]])),
                        None,
                        0,
                        true
                    ),
                    sym("chk2"),
                    xa_be_x64_check_ir_opts(
                        cons(vec![0, "xfn_sx"], xa_append_fast(sx_r13, vec![vec![21]])),
                        None,
                        0,
                        true
                    )
                ],
                sym("r3"),
                (if al_truthy(&(xa_air_err_p(r3_res))) { tail(r3_res) } else { (if al_truthy(&(r3_ok)) { true } else { vec![
                    sym("nogc"),
                    r3_nogc_ok,
                    sym("chk"),
                    xa_be_x64_check_all_fns_ir(r3_irs, xa_air_mod_funcs(r3_mod)),
                    sym("clz"),
                    vec![xa_be_x64_ir_has_op_p(r3_clz_ir, 139), (!(al_truthy(&(xa_be_x64_ir_has_op_p(r3_clz_ir, 18)))))],
                    sym("mem"),
                    vec![
                        xa_be_x64_ir_has_exact_op_p(r3_mem_ir, vec![4, 0, 72340172838076673]),
                        xa_be_x64_ir_has_op_p(r3_mem_ir, 37),
                        xa_be_x64_ir_has_exact_op_p(r3_mem_ir, vec![3, 7, 0, 0]),
                        xa_be_x64_ir_has_op_p(r3_mem_ir, 39),
                        xa_be_x64_ir_has_op_p(r3_mem_ir, 55),
                        xa_be_x64_ir_has_op_p(r3_mem_ir, 54)
                    ],
                    sym("sel"),
                    vec![
                        xa_be_x64_ir_has_op_p(r3_sel_ir, 76),
                        xa_be_x64_ir_count_op(r3_sel_ir, 5, 0),
                        (!(al_truthy(&(xa_be_x64_ir_has_op_p(r3_sel_ir, 7))))),
                        (!(al_truthy(&(xa_be_x64_ir_has_op_p(r3_sel_ir, 18))))),
                        xa_be_x64_ir_has_exact_op_p(sel_c_alias, vec![28, 0, 0]),
                        xa_be_x64_ir_has_exact_op_p(sel_c_alias, vec![76, "ne", 0, 1]),
                        xa_be_x64_ir_has_exact_op_p(sel_t_alias, vec![76, "e", 1, 11]),
                        xa_be_x64_ir_has_exact_op_p(sel_f_alias, vec![76, "ne", 2, 11]),
                        xa_be_x64_ir_has_op_p(sel_str_c, 5)
                    ],
                    sym("frameless"),
                    vec![(!(al_truthy(&(xa_be_x64_ir_has_op_p(r3_load_ir, 18))))), xa_be_x64_ir_has_op_p(r3_bsw_ir, 18)]
                ] }) }),
                sym("r4e"),
                (if al_truthy(&(xa_air_err_p(r4e_res))) { tail(r4e_res) } else { r4e_ok }),
                sym("r5"),
                (if al_truthy(&(xa_air_err_p(r5_res))) { tail(r5_res) } else { r5_ok }),
                sym("adv"),
                adv_ok,
                sym("self-counted"),
                self_counted_ok,
                sym("peep2"),
                (if al_truthy(&(xa_air_err_p(p2_res))) { tail(p2_res) } else { peep2_ok }),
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
    }
}

/// Alien-S AIR-L test module source (part a) consumed by `xa-be-x64-selftest`.
pub fn xa_be_x64_selftest_air_src_a() -> Val {
    concat("(air-module be_x64_test\n              (data d_str string \"hello\")\n              (data d_big bigint 123456789012345678901234567890)\n              (data d_f64 f64 3.5)\n              (data d_pair pair (1 . 2))\n              (func helper ((a val) (b val) (c val) (d val) (e val) (f val) (g val)) -> (val val)\n                (attrs (effects read write alloc move hp) (caps))\n                (block entry ((a val) (b val) (c val) (d val) (e val) (f val) (g val))\n                  (= (p ptr) (l.alloc (i 24) (i 6152)))\n                  (l.store (type val) p (i 8) a)\n                  (l.store (type val) p (i 16) g)\n                  (= (pv val) (l.tag p (i 1)))\n                  (l.store.wb (type val) pv (i 7) b)\n                  (ret pv g)))\n              (func arith_ops ((x i64) (y i64) (fx f64) (fy f64)) -> (i64)\n                (attrs (effects div trap) (caps))\n                (block entry ((x i64) (y i64) (fx f64) (fy f64))\n                  (= ((s i64) (ovf b1)) (l.add.ovf x y))\n                  (= (q i64) (l.sdiv s y))\n                  (= (r i64) (l.srem x y))\n                  (= (sh i64) (l.shl q r))\n                  (= (rt i32) (l.trunc q))\n                  (= (r32 i32) (l.trunc r))\n                  (= (rr i32) (l.rotr32 rt r32))\n                  (= (pc i64) (l.popcnt sh))\n                  (= (lz i64) (l.clz pc))\n                  (= (tz i64) (l.ctz lz))\n                  (= (has_sse2 b1) (l.cpu.has (sym sse2)))\n                  (= (fz f64) (l.fadd fx fy))\n                  (= (fm f64) (l.fma fx fy fz))\n                  (= (fs f64) (l.fsqrt fm))\n                  (= (fc b1) (l.fcmp (sym ult) fx fs))\n                  (= (f32a f32) (l.cvt.f32.f64 fx))\n                  (= (f32b f32) (l.cvt.f32.f64 fy))\n                  (= (f32m f32) (l.fma f32a f32b f32a))\n                  (= (f32s f32) (l.fsqrt f32m))\n                  (= (f32c b1) (l.fcmp (sym oeq) f32a f32s))\n                  (= (fc64 i64) (l.zext fc))\n                  (= (f32c64 i64) (l.zext f32c))\n                  (= (cboth i64) (l.or fc64 f32c64))\n                  (= (tzc i64) (l.add tz cboth))\n                  (= (rri i64) (l.zext rr))\n                  (= (tzi i64) (l.add tzc rri))\n                  (= (fi i64) (l.cvt.i64.f64 fm))\n                  (= (sel i64) (l.select ovf fi tzi))\n                  (switch sel ((i 0) (b0 sel)) ((i 1) (b1 sel)) (default (bdef sel))))\n                (block b0 ((v0 i64))\n                  (= (b0v i64) (l.add v0 (i 10)))\n                  (ret b0v))\n                (block b1 ((v1 i64))\n                  (= (b1v i64) (l.sub v1 (i 1)))\n                  (ret b1v))\n                (block bdef ((vd i64))\n                  (ret vd)))\n              (func fp10_mix ((a0 f64) (a1 f64) (a2 f64) (a3 f64) (a4 f64) (a5 f64) (a6 f64) (a7 f64) (a8 f64) (a9 f64) (unused val)) -> (val f64)\n                (attrs (effects) (caps))\n                (block entry ((a0 f64) (a1 f64) (a2 f64) (a3 f64) (a4 f64) (a5 f64) (a6 f64) (a7 f64) (a8 f64) (a9 f64) (unused val))\n                  (= (s89 f64) (l.fadd a8 a9))\n                  (= (s f64) (l.fadd a0 s89))\n                  (= (cinf val) (h.const (f inf)))\n                  (ret cinf s)))\n              (func simd_mem ((p ptr) (n i64)) -> (i64)\n                (attrs (effects read write alloc move hp sync) (caps))\n                (block entry ((p ptr) (n i64))\n                  (l.storex (type i64) p n (i 8) (i 0) (i 42))\n                  (= (lv i64) (l.loadx (type i64) p n (i 8) (i 0)))\n                  (= (c1 i32) (l.trunc (i 1)))\n                  (= (c2 i32) (l.trunc (i 2)))\n                  (= ((old32 i32) (ok b1)) (l.cas (type i32) p (i 0) c1 c2) (ord sc))\n                  (= (cnil val) (h.const nil))\n                  (= (dynp ptr) (l.alloc.fill (i 24) (i 6152) cnil))\n                  (= (dynt val) (l.tag dynp (i 1)))\n                  (= (va (vec f64 2)) (v.broadcast (type (vec f64 2)) (f 1.5)))\n                  (= (vb (vec f64 2)) (v.load (type (vec f64 2)) dynp (i 0)))\n                  (= (vc (vec f64 2)) (v.fma va vb va))\n                  (v.store (type (vec f64 2)) dynp (i 0) vc)\n                  (= (rsum f64) (v.reduce vc))\n                  (= (c7 i32) (l.trunc (i 7)))\n                  (= (vi (vec i32 4)) (v.broadcast (type (vec i32 4)) c7))\n                  (= (vj (vec i32 4)) (v.add vi vi))\n                  (= (vceq (vec i32 4)) (v.cmpeq vj vi))\n                  (= (vcgt (vec i32 4)) (v.cmpgt vj vi))\n                  (= (msk i64) (v.movemask vceq))\n                  (= (mskg i64) (v.movemask vcgt))\n                  (= (vb32 (vec i8 16)) (v.broadcast (type (vec i8 16)) (i 32)))\n                  (= (vb0 (vec i8 16)) (v.broadcast (type (vec i8 16)) (i 0)))\n                  (= (vbg (vec i8 16)) (v.cmpgt vb32 vb0))\n                  (= (mskb i64) (v.movemask vbg))\n                  (= (ri i64) (l.cvt.i64.f64 rsum))\n                  (= (s0 i64) (l.add msk mskg))\n                  (= (s0b i64) (l.add s0 mskb))\n                  (= (s1 i64) (l.add s0b ri))\n                  (= (s2 i64) (l.add lv s1))\n                  (ret s2)))\n              (func arena_catch_mv ((x val) (n i64)) -> (val)\n                (attrs (effects read write alloc move hp trap div) (caps dyn))\n                (block entry ((x val) (n i64))\n                  (= cnil (h.const nil))\n                  (= ct (h.const t))\n")
}

/// Alien-S AIR-L test module source (part b) consumed by `xa-be-x64-selftest`.
pub fn xa_be_x64_selftest_air_src_b() -> Val {
    concat("                  (= csym (h.const (sym foo)))\n                  (= cstr (h.const \"hi\"))\n                  (= cs (h.const (data d_str)))\n                  (= cb (h.const (data d_big)))\n                  (= cf (h.const (data d_f64)))\n                  (= cp (h.const (data d_pair)))\n                  (= clo0 (h.clo.new (sym helper)))\n                  (= ((r0 val) (r1 val)) (call helper cnil ct csym cstr cs cb cf))\n                  (h.arena.enter)\n                  (= (p ptr) (l.alloc (i 24) (i 6152)))\n                  (l.store (type val) p (i 8) r0)\n                  (l.store (type val) p (i 16) r1)\n                  (= (av val) (l.tag p (i 1)))\n                  (= ((e0 val) (e1 val)) (h.arena.exit av cp))\n                  (= (vv val) (call.rt (sym rt_b_vec) e0 e1))\n                  (h.catch.enter (blk hblk))\n                  (= (cv val) (call.clo clo0 e0 vv cnil ct csym cstr cs))\n                  (h.catch.exit)\n                  (ret cv))\n                (block hblk ((hv0 val) (unused1 val) (unused2 val)) (attrs handler)\n                  (ret hv0)))\n              (func tc_catch ((c val) (a0 val) (a1 val)) -> (val)\n                (attrs (effects read write alloc move hp trap div sync noreturn) (caps dyn))\n                (block entry ((c val) (a0 val) (a1 val))\n                  (= (x0 i64) (l.tc.load (type i64) (sym extra-argc)))\n                  (l.tc.store (sym mv-roots) (i 1) a0)\n                  (l.tc.store (type i64) (sym mv-count) x0)\n                  (h.catch.enter (blk hblk))\n                  (h.catch-ret a0 a1))\n                (block hblk ((hv0 val) (hv1 val)) (attrs handler)\n                  (tailcall.clo c hv0 hv1 c c c c c)))\n              (func tail_fp_target ((a f64) (b f64)) -> (f64)\n                (attrs (effects) (caps))\n                (block entry ((a f64) (b f64))\n                  (= (s f64) (l.fadd a b))\n                  (ret s)))\n              (func tail_fp_swap ((a f64) (b f64)) -> (f64)\n                (attrs (effects) (caps))\n                (block entry ((a f64) (b f64))\n                  (tailcall tail_fp_target b a)))\n              (func tail_leaf ((x i64) (y i64)) -> (i64)\n                (attrs (effects) (caps))\n                (block entry ((x i64) (y i64))\n                  (= (c b1) (l.lt x y))\n                  (br c tblk fblk))\n                (block tblk ()\n                  (ret x))\n                (block fblk ()\n                  (ret y)))\n              (func self_gc ((x val)) -> (val)\n                (attrs (effects read write alloc move hp trap div) (caps))\n                (block entry ((x val))\n                  (= (me val) (call.rt (sym rt_b_self)))\n                  (l.store.wb (type val) x (i 7) me)\n                  (ret x)))\n              (func m3_features ((x val) (y i64) (fx f64) (fy f64)) -> (val)\n                (attrs (effects read write alloc move hp) (caps) (prof-fid 42))\n                (block entry ((x val) (y i64) (fx f64) (fy f64))\n                  (= (p1 ptr) (l.alloc (i 24) (i 6152)) (attr alloc-batch-total 48))\n                  (l.store (type val) p1 (i 8) x)\n                  (l.store (type val) p1 (i 16) x)\n                  (= (t1 val) (l.tag p1 (i 1)))\n                  (= (p2 ptr) (l.alloc (i 24) (i 6152)) (attr alloc-batch-member t))\n                  (l.store (type val) p2 (i 8) t1)\n                  (l.store (type val) p2 (i 16) t1)\n                  (= (t2 val) (l.tag p2 (i 1)))\n                  (= (clo1 val) (h.clo.new (sym tail_leaf) t1 t2))\n                  (= (w1 i64) (l.shl y (i 3)))\n                  (= (v1 val) (l.fix.word w1) (attr tag0 t))\n                  (= ((s i64) (ovf b1)) (l.add.ovf y (i 1)))\n                  (br ovf (bovf s) (bfcmp s)))\n                (block bovf ((sv i64))\n                  (= (fv val) (l.fix.word sv))\n                  (ret fv))\n                (block bfcmp ((sv2 i64))\n                  (= (fc2 b1) (l.fcmp (sym oeq) fx fy))\n                  (br fc2 (bsw x) (bdef x)))\n                (block bsw ((k val))\n                  (switch k\n                    ((i 10) (barm0 k))\n                    ((i 11) (barm1 k))\n                    ((i 12) (barm0 k))\n                    ((i 13) (barm1 k))\n                    ((i 14) (barm0 k))\n                    (default (bdef k))))\n                (block barm0 ((a0 val))\n                  (ret a0))\n                (block barm1 ((a1 val))\n                  (ret a1))\n                (block bdef ((ad val))\n                  (ret ad))))")
}

/// Concatenated AIR-L test source used by `xa-be-x64-selftest`.
pub fn xa_be_x64_selftest_air_src() -> Val {
    concat(xa_be_x64_selftest_air_src_a(), xa_be_x64_selftest_air_src_b())
}

/// Compile a standalone privileged AIR-L module with `main () -> (i64)` to a Linux x86-64 ELF64 executable
/// whose `_start` calls `xfn_main` and exits with its return code (for multi-target regression tests).
// !caps: (!io !fs-rw)
pub fn xa_be_x64_air_elf_cli() -> Val {
    let args = xa_obj_cli_after_dd(sys_argv());
    let in_path = nth(0, args);
    let out_path = nth(1, args);
    let pr = xa_air_parse_str(read_file(in_path));
    let m = if al_truthy(&(head(pr))) {
        tail(pr)
    } else {
        panic!("{}", concat("x64 AIR-L parse failed: ", tail(pr).to_string()))
    };
    let res = xa_be_x64_compile_mod_opts(m, HashMap::new(), xa_cmod_new(), None, true);
    let irs = if al_truthy(&(xa_air_err_p(res))) {
        panic!("{}", tail(res).to_string())
    } else {
        nth(1, res)
    };
    let fn_ir = xa_obj_flatten_irs_rev(irs, None);
    let cmod_out = nth(2, res);
    let start_ir = vec![
        vec![0, "_start"],
        vec![4, 0, 158],
        vec![4, 7, 4097],
        vec![15, 6, "tc_stub"],
        vec![53],
        vec![9, "xfn_main"],
        vec![1, 7, 0],
        vec![4, 0, 231],
        vec![53]
    ];
    let sst = xa_stream_add_ir(xa_append_fast(start_ir, fn_ir), 4194304, xa_stream_new(xa_elf_code_off(), None));
    let udata = xa_append_fast(
        reverse(xa_cmod_xcmdata(cmod_out)),
        vec![vec![50], vec![0, "tc_stub"], vec![49, 4096]]
    );
    let elf = xa_stream_finish_elf_opts(sst, None, udata, 0, None);
    xa_obj_write_file(out_path, xa_chunks_to_bytes(tail(elf)));
    0
}

/// Lower a standalone verified AIR-L module to `(xa-air-mir-dump-v2 "air" nil <air-l> <mir-fns>)`
/// for standalone `alien-ir-verify --air-file` regression checks.
// !caps: (!io !fs-rw)
pub fn xa_be_x64_airl_mir_dump_cli() -> Val {
    let args = xa_obj_cli_after_dd(sys_argv());
    let in_path = nth(0, args);
    let out_path = nth(1, args);
    let pr = xa_air_parse_str(read_file(in_path));
    let m = if al_truthy(&(head(pr))) {
        tail(pr)
    } else {
        panic!("{}", concat("x64 AIR-L parse failed: ", tail(pr).to_string()))
    };
    let vr = xa_air_verify_mod_opts(m, true);
    let _ = (if al_truthy(&(head(vr))) { true } else { panic!("{}", xa_air_drv_join_errs(nth(1, vr), "")) });
    let funcs = xa_air_mod_funcs(m);
    let dm = xa_air_build_data_map_loop(xa_air_mod_data(m), HashMap::new());
    let sl = xa_air_print_mod(m);
    let smir = xa_dump_air_mir_fns_loop(funcs, HashMap::new(), dm, xa_cmod_new(), None, None, cons("(\n", None));
    xa_dump_air_a64_write(
        out_path,
        vec![xa_cat3("(", xa_be_x64_mir_dump_root(), " \"air\"\nnil\n"), sl, "\n", smir, ")\n"]
    );
    0
}

