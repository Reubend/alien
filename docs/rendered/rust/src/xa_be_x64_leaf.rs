// [Alien pure view (rust) | 225 fns, 0 structs | 0 effectful]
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
fn al_or<T: AlienTruthy>(a: T, b: impl FnOnce() -> T) -> T { if a.is_alien_truthy() { a } else { b() } } // first non-nil operand
fn al_vec_ref<T: Clone>(v: impl AsRef<[T]>, i: i64) -> T { let s = v.as_ref(); let k = if i < 0 { (s.len() as i64) + i } else { i }; s[k as usize].clone() }
fn al_div(a: i64, b: i64) -> i64 { let q = a / b; if a % b != 0 && ((a < 0) != (b < 0)) { q - 1 } else { q } } // floored
fn al_mod(a: i64, b: i64) -> i64 { let m = a % b; if m != 0 && ((m < 0) != (b < 0)) { m + b } else { m } } // floored
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Report whether an FFI scalar type is one the leaf entry tags in place: i64/int and u64/c-ptr after a 61-bit range
/// check, i32/u32 always.
pub fn xa_be_x64_leaf_int_fty_p(fty: Val) -> Val {
    (
        (fty == "i64") ||
        ((fty == "int") || ((fty == "u64") || ((fty == "c-ptr") || ((fty == "i32") || (fty == "u32")))))
    )
}

/// Check an export-c signature against the leaf entry: at most 6 integer/pointer/bool params (all in rdi..r9) and an
/// i64/int/bool/void return; f64/f32/c-str params or returns keep the general trampoline.
pub fn xa_be_x64_leaf_sig_ok_p(params: Val, ret_ty: Val, n: Val) -> Val {
    if params.is_none() {
        ((ret_ty == "i64") || ((ret_ty == "int") || ((ret_ty == "bool") || (ret_ty == "void"))))
    } else {
        let fty = xa_be_x64_param_fty(head(params));
        if ((n < 6) && (al_truthy(&(xa_be_x64_leaf_int_fty_p(fty))) || (fty == "bool"))) {
            xa_be_x64_leaf_sig_ok_p(tail(params), ret_ty, al_wrap((n + 1)))
        } else {
            None
        }
    }
}

/// Return the SysV argument registers holding tagged fixnums once the leaf entry tagged the integer/pointer params
/// (bool params hold nil/t and are left out).
pub fn xa_be_x64_leaf_fix_regs(params: Val, gi: Val, acc: Val) -> Val {
    if params.is_none() {
        acc
    } else {
        xa_be_x64_leaf_fix_regs(tail(params), al_wrap((gi + 1)), if al_truthy(&(xa_be_x64_leaf_int_fty_p(xa_be_x64_param_fty(head(params))))) {
            cons(nth(gi, vec![7, 6, 2, 1, 8, 9]), acc)
        } else {
            acc
        })
    }
}

/// Tail-recursively test whether x is equal to an element of xs.
pub fn xa_be_x64_leaf_in_p(x: Val, xs: Val) -> Val {
    if xs.is_none() {
        None
    } else if (x == head(xs)) {
        true
    } else {
        xa_be_x64_leaf_in_p(x, tail(xs))
    }
}

/// Report whether an AIR-L opcode may appear in a leaf body: constants, pinned refinements, tag/untag, select,
/// integer ALU, bit counts and compares (no memory, TC, allocation, call, division, overflow branch or check).
pub fn xa_be_x64_leaf_air_op_ok_p(op: Val) -> Val {
    xa_be_x64_leaf_in_p(op, vec![
        "h.const",
        "h.refine",
        "l.val.bits",
        "l.fix.word",
        "l.select",
        "l.add",
        "l.sub",
        "l.mul",
        "l.and",
        "l.or",
        "l.xor",
        "l.shl",
        "l.shr",
        "l.sar",
        "l.neg",
        "l.not",
        "l.clz",
        "l.ctz",
        "l.popcnt",
        "l.bswap",
        "l.rotr32",
        "l.eq",
        "l.ne",
        "l.lt",
        "l.le",
        "l.gt",
        "l.ge",
        "l.ult",
        "l.ule",
        "l.ugt",
        "l.uge",
        "l.zext",
        "l.sext",
        "l.trunc"
    ])
}

/// Add every SSA name defined by dsts (instruction destinations or block parameters) to defs, returning 'fail when a
/// name is missing or already defined.
pub fn xa_be_x64_leaf_add_defs(dsts: Val, defs: Val) -> Val {
    if dsts.is_none() {
        defs
    } else {
        let nm = xa_air_v_dst_name(head(dsts));
        if (nm.is_none() || defs.contains_key(nm)) {
            sym("fail")
        } else {
            xa_be_x64_leaf_add_defs(tail(dsts), map_put(defs, nm, true))
        }
    }
}

/// Return the SSA names of a parameter list in order.
pub fn xa_be_x64_leaf_names(ps: Val, acc: Val) -> Val {
    if ps.is_none() {
        reverse(acc)
    } else {
        xa_be_x64_leaf_names(tail(ps), cons(xa_air_v_param_name(head(ps)), acc))
    }
}

/// Prepend the fixnum rule (dst . source operands) of one leaf instruction onto rules: l.fix.word and an in-range
/// integer h.const always yield a tagged fixnum, h.refine and l.select do when every source does.
pub fn xa_be_x64_leaf_inst_rule(op: Val, args: Val, d0: Val, rules: Val) -> Val {
    let a0 = (if pairp(args) { head(args) } else { None });
    if d0.is_none() {
        rules
    } else if (op == "l.fix.word") {
        cons(cons(d0, None), rules)
    } else if (op == "h.const") {
        if (pairp(a0) &&
            al_eq(head(a0), sym("imm-i")) &&
            numberp(nth(1, a0)) &&
            al_truthy(&(xa_be_x64_fixnum_fits(nth(1, a0))))) {
            cons(cons(d0, None), rules)
        } else {
            rules
        }
    } else if ((op == "h.refine") && pairp(a0)) {
        cons(cons(d0, vec![a0]), rules)
    } else if ((op == "l.select") && (xa_list_len(args) == 3)) {
        cons(cons(d0, tail(args)), rules)
    } else {
        rules
    }
}

/// Scan instructions i..n-1 of one leaf candidate block into (defs rules), or 'fail when an instruction is not a
/// whitelisted pure scalar op, an h.const is not an integer/nil/t immediate, or an SSA name is redefined.
pub fn xa_be_x64_leaf_air_insts(insts: Val, i: Val, n: Val, defs: Val, rules: Val) -> Val {
    if (i >= n) {
        vec![defs, rules]
    } else {
        let ins = xa_air_v_inst_at(insts, i);
        let op = xa_air_inst_op(ins);
        let args = xa_air_inst_args(ins);
        let dsts = xa_air_inst_dsts(ins);
        let a0 = (if pairp(args) { head(args) } else { None });
        let ndefs = xa_be_x64_leaf_add_defs(dsts, defs);
        if (!al_truthy(&(xa_be_x64_leaf_air_op_ok_p(op)))) {
            sym("fail")
        } else if ((op == "h.const") &&
            (!(pairp(a0) &&
                (al_eq(head(a0), sym("imm-i")) ||
                    al_eq(head(a0), sym("imm-nil")) ||
                    al_eq(head(a0), sym("imm-t")))))) {
            sym("fail")
        } else if al_eq(ndefs, sym("fail")) {
            sym("fail")
        } else {
            xa_be_x64_leaf_air_insts(insts, al_wrap((i + 1)), n, ndefs, xa_be_x64_leaf_inst_rule(op, args, (if (pairp(dsts) && tail(dsts).is_none()) { xa_air_v_dst_name(head(dsts)) } else { None }), rules))
        }
    }
}

/// Report whether an AIR-L terminator operand is a block reference (blk-ref name args).
pub fn xa_be_x64_leaf_bref_p(o: Val) -> Val {
    (pairp(o) && (al_eq(head(o), sym("blk-ref")) && pairp(tail(o))))
}

/// Scan blocks b..nb-1 of a leaf candidate, threading st = (defs rules edges rets bparams pnames): instructions, non-entry
/// block parameters as SSA definitions, jump/br edges as (target . args), ret operands, each non-entry block's
/// parameter names, and all of them. Returns 'fail on any other terminator, a multi-value ret, an edge into entry or a
/// block name defined twice (which would bind edges to the wrong parameters).
pub fn xa_be_x64_leaf_air_blks(blks: Val, b: Val, nb: Val, entry: Val, st: Val) -> Val {
    if (b >= nb) {
        st
    } else {
        let blk = xa_air_v_blk_at(blks, b);
        let dup = (
            (b > 0) &&
            ((nth(4, st)).contains_key(xa_air_blk_name(blk)) || (xa_air_blk_name(blk) == entry))
        );
        let bps = (if (b == 0) { None } else { xa_air_blk_params(blk) });
        let bnames = xa_be_x64_leaf_names(bps, None);
        let defs1 = xa_be_x64_leaf_add_defs(bps, nth(0, st));
        let insts = xa_air_blk_insts(blk);
        let ir = if al_eq(defs1, sym("fail")) {
            sym("fail")
        } else {
            xa_be_x64_leaf_air_insts(insts, 0, xa_air_v_ninsts(insts), defs1, nth(1, st))
        };
        let tm = xa_air_blk_term(blk);
        let top = xa_air_term_op(tm);
        let targs = xa_air_term_args(tm);
        let bpm = (if (b == 0) { nth(4, st) } else { map_put(nth(4, st), xa_air_blk_name(blk), bnames) });
        let pns = xa_rev_prepend(bnames, nth(5, st));
        let edges = nth(2, st);
        let rets = nth(3, st);
        let rt = (if ((top == "br") && (xa_list_len(targs) == 3)) { nth(1, targs) } else { None });
        let rf = (if ((top == "br") && (xa_list_len(targs) == 3)) { nth(2, targs) } else { None });
        let rj = (if ((top == "jump") && (xa_list_len(targs) == 1)) { head(targs) } else { None });
        if (al_truthy(&(dup)) || al_eq(ir, sym("fail"))) {
            sym("fail")
        } else if ((top == "ret") && (xa_list_len(targs) == 1)) {
            xa_be_x64_leaf_air_blks(blks, al_wrap((b + 1)), nb, entry, vec![nth(0, ir), nth(1, ir), edges, cons(head(targs), rets), bpm, pns])
        } else if (top == "trap") {
            xa_be_x64_leaf_air_blks(blks, al_wrap((b + 1)), nb, entry, vec![nth(0, ir), nth(1, ir), edges, rets, bpm, pns])
        } else if (al_truthy(&(xa_be_x64_leaf_bref_p(rj))) && (!(nth(1, rj) == entry))) {
            xa_be_x64_leaf_air_blks(blks, al_wrap((b + 1)), nb, entry, vec![nth(0, ir), nth(1, ir), cons(cons(nth(1, rj), nth(2, rj)), edges), rets, bpm, pns])
        } else if (al_truthy(&(xa_be_x64_leaf_bref_p(rt))) &&
            al_truthy(&(xa_be_x64_leaf_bref_p(rf))) &&
            (!(nth(1, rt) == entry)) &&
            (!(nth(1, rf) == entry))) {
            xa_be_x64_leaf_air_blks(blks, al_wrap((b + 1)), nb, entry, vec![
                nth(0, ir),
                nth(1, ir),
                cons(cons(nth(1, rt), nth(2, rt)), cons(cons(nth(1, rf), nth(2, rf)), edges)),
                rets,
                bpm,
                pns
            ])
        } else {
            sym("fail")
        }
    }
}

/// Prepend each argument operand of one edge onto the source list of the target parameter at the same position.
pub fn xa_be_x64_leaf_zip_srcs(pnames: Val, args: Val, srcs: Val) -> Val {
    if (pnames.is_none() || args.is_none()) {
        srcs
    } else {
        xa_be_x64_leaf_zip_srcs(tail(pnames), tail(args), map_put(srcs, head(pnames), cons(head(args), srcs.get(head(pnames)))))
    }
}

/// Collect the incoming operands of every non-entry block parameter from edges (target . args) into srcs
/// (param -> operands); 'fail on an unknown target block or an argument-count mismatch.
pub fn xa_be_x64_leaf_edge_srcs(edges: Val, bpm: Val, srcs: Val) -> Val {
    if edges.is_none() {
        srcs
    } else {
        let e = head(edges);
        let pnames = bpm.get(head(e));
        if (bpm.contains_key(head(e)) && (xa_list_len(pnames) == xa_list_len(tail(e)))) {
            xa_be_x64_leaf_edge_srcs(tail(edges), bpm, xa_be_x64_leaf_zip_srcs(pnames, tail(e), srcs))
        } else {
            sym("fail")
        }
    }
}

/// Prepend the rule (param . incoming operands) of every non-entry block parameter some edge reaches onto rules
/// (a parameter with no incoming edge is never assumed to hold a fixnum).
pub fn xa_be_x64_leaf_bparam_rules(pnames: Val, srcs: Val, rules: Val) -> Val {
    if pnames.is_none() {
        rules
    } else {
        let ss = srcs.get(head(pnames));
        xa_be_x64_leaf_bparam_rules(tail(pnames), srcs, (if ss.is_none() { rules } else { cons(cons(head(pnames), ss), rules) }))
    }
}

/// Seed the rules with (param) for every Alien parameter whose FFI type the leaf entry tags as a fixnum.
pub fn xa_be_x64_leaf_param_rules(fps: Val, params: Val, rules: Val) -> Val {
    if (fps.is_none() || params.is_none()) {
        rules
    } else {
        xa_be_x64_leaf_param_rules(tail(fps), tail(params), if al_truthy(&(xa_be_x64_leaf_int_fty_p(xa_be_x64_param_fty(head(params))))) {
            cons(cons(xa_air_v_param_name(head(fps)), None), rules)
        } else {
            rules
        })
    }
}

/// Report whether AIR-L operand o is a tagged fixnum val under the candidate map fm (SSA name -> t). An (i n) immediate
/// is a raw i64 word, never a tagged val, so only SSA names count.
pub fn xa_be_x64_leaf_fix_opnd_p(o: Val, fm: Val) -> Val {
    (pairp(o) && (al_eq(head(o), sym("var")) && (!((fm.get(nth(1, o))).is_none()))))
}

/// Report whether every operand of os is a tagged fixnum under fm.
pub fn xa_be_x64_leaf_all_fix_p(os: Val, fm: Val) -> Val {
    if os.is_none() {
        true
    } else if al_truthy(&(xa_be_x64_leaf_fix_opnd_p(head(os), fm))) {
        xa_be_x64_leaf_all_fix_p(tail(os), fm)
    } else {
        None
    }
}

/// Seed the candidate map with every rule head.
pub fn xa_be_x64_leaf_fm_init(rules: Val, fm: Val) -> Val {
    if rules.is_none() {
        fm
    } else {
        xa_be_x64_leaf_fm_init(tail(rules), map_put(fm, head(head(rules)), true))
    }
}

/// One refinement sweep: drop every candidate that has a source operand which is not a fixnum under fm, returning
/// (fm . changed-p).
pub fn xa_be_x64_leaf_fm_sweep(rules: Val, fm: Val, changed: Val) -> Val {
    if rules.is_none() {
        cons(fm, changed)
    } else {
        let r = head(rules);
        if (al_truthy(&(fm.get(head(r)))) && (!(al_truthy(&(xa_be_x64_leaf_all_fix_p(tail(r), fm)))))) {
            xa_be_x64_leaf_fm_sweep(tail(rules), map_put(fm, head(r), None), true)
        } else {
            xa_be_x64_leaf_fm_sweep(tail(rules), fm, changed)
        }
    }
}

/// Sweep to the greatest fixpoint: each surviving name is a tagged argument, an l.fix.word or in-range integer h.const
/// result, or defined only from surviving names, so by induction over SSA execution it holds a tagged fixnum on every
/// run. 'fail if fuel runs out.
pub fn xa_be_x64_leaf_fm_fix(rules: Val, fm: Val, fuel: Val) -> Val {
    let r = xa_be_x64_leaf_fm_sweep(rules, fm, None);
    if (!al_truthy(&(tail(r)))) {
        head(r)
    } else if (fuel <= 0) {
        sym("fail")
    } else {
        xa_be_x64_leaf_fm_fix(rules, head(r), al_wrap((fuel - 1)))
    }
}

/// Report whether every parameter of ps has AIR type val.
pub fn xa_be_x64_leaf_all_val_p(ps: Val) -> Val {
    if ps.is_none() {
        true
    } else if al_truthy(&(xa_air_v_type_is_p(xa_air_v_param_type(head(ps)), "val"))) {
        xa_be_x64_leaf_all_val_p(tail(ps))
    } else {
        None
    }
}

/// AIR-L half of the leaf proof for export target fn: val parameters and one val result (what the trampoline passes
/// and untags), SSA, whitelisted pure scalar instructions, jump/br/ret/trap terminators, no edge back into the entry
/// block, one value per ret and, for an i64/int return, a tagged fixnum at every ret. Traps stay to
/// xa-be-x64-leaf-clone-ir, which must prove each one unreachable.
pub fn xa_be_x64_leaf_air_ok_p(fn_: Val, params: Val, ret_ty: Val) -> Val {
    let fps = xa_air_fn_params(fn_);
    let rets = xa_air_fn_rets(fn_);
    let blks = xa_air_fn_blocks(fn_);
    let nb = xa_air_v_nblks(blks);
    let b0 = (if (nb > 0) { xa_air_v_blk_at(blks, 0) } else { None });
    let defs0 = xa_be_x64_leaf_add_defs(fps, HashMap::new());
    let st = if (b0.is_none() ||
            al_eq(defs0, sym("fail")) ||
            (!al_truthy(&(xa_be_x64_leaf_all_val_p(fps)))) ||
            (!(pairp(rets) && tail(rets).is_none() && al_truthy(&(xa_air_v_type_is_p(head(rets), "val"))))) ||
            (!(xa_list_len(fps) == xa_list_len(params))) ||
            (!(xa_be_x64_leaf_names(xa_air_blk_params(b0), None) == xa_be_x64_leaf_names(fps, None)))) {
        sym("fail")
    } else {
        xa_be_x64_leaf_air_blks(blks, 0, nb, xa_air_blk_name(b0), vec![defs0, xa_be_x64_leaf_param_rules(fps, params, None), None, None, HashMap::new(), None])
    };
    let srcs = if al_eq(st, sym("fail")) {
        sym("fail")
    } else {
        xa_be_x64_leaf_edge_srcs(nth(2, st), nth(4, st), HashMap::new())
    };
    let rules = if al_eq(srcs, sym("fail")) {
        None
    } else {
        xa_be_x64_leaf_bparam_rules(nth(5, st), srcs, nth(1, st))
    };
    let fm = if al_eq(srcs, sym("fail")) {
        sym("fail")
    } else {
        xa_be_x64_leaf_fm_fix(rules, xa_be_x64_leaf_fm_init(rules, HashMap::new()), al_wrap((xa_list_len(rules) + 1)))
    };
    if al_eq(fm, sym("fail")) {
        None
    } else if ((ret_ty == "i64") || (ret_ty == "int")) {
        xa_be_x64_leaf_all_fix_p(nth(3, st), fm)
    } else {
        true
    }
}

/// Report whether r is a caller-saved GPR a leaf clone may touch: SysV rax/rcx/rdx/rsi/rdi/r8..r11, or Win64
/// rax/rcx/rdx/r8..r11 (rdi and rsi are callee-saved on Win64 and strictly forbidden there).
pub fn xa_be_x64_leaf_reg_ok_p_win(r: Val, win64_p: Val) -> Val {
    (
        numberp(r) &&
        (
            ((r >= 0) && (r <= 2)) ||
            (((!al_truthy(&(win64_p))) && ((r == 6) || (r == 7))) || ((r >= 8) && (r <= 11)))
        )
    )
}

/// Report whether r is a SysV caller-saved scratch GPR.
pub fn xa_be_x64_leaf_reg_ok_p(r: Val) -> Val {
    xa_be_x64_leaf_reg_ok_p_win(r, None)
}

/// Report whether x is a caller-saved XMM register: xmm0..xmm15 on SysV, xmm0..xmm5 only on Win64 (xmm6..15 nonvol).
pub fn xa_be_x64_leaf_xmm_ok_p(x: Val, win64_p: Val) -> Val {
    (numberp(x) && ((x >= 0) && (x <= (if al_truthy(&(win64_p)) { 5 } else { 15 }))))
}

/// Check one clone instruction: register-only integer or scalar SSE2 ops over ABI-volatile GPRs/XMMs, the RIP-relative
/// load of rt_val_t, align16 padding, ret, and branches to clone labels (keys of lm). Any store, memory load, push/pop,
/// rsp/rbp/callee-saved use, call, gs:/TC access, syscall, division, AVX or external branch fails.
pub fn xa_be_x64_leaf_mins_ok_p_opts(ins: Val, lm: Val, win64_p: Val) -> Val {
    let op = (if pairp(ins) { head(ins) } else { None });
    if (!numberp(op)) {
        None
    } else if ((op == 0) || (op == 21) || (op == 51) || (op == 191)) {
        true
    } else if ((op == 5) || (op == 6)) {
        (stringp(nth(1, ins)) && lm.contains_key(nth(2, ins)))
    } else if ((op == 7) || (op == 8)) {
        lm.contains_key(nth(1, ins))
    } else if al_truthy(&(xa_be_x64_leaf_in_p(op, vec![1, 14, 22, 23, 24, 25, 26, 27, 28, 29, 30, 37, 56, 69, 77, 78, 189, 139, 163, 263]))) {
        if al_truthy(&(xa_be_x64_leaf_reg_ok_p_win(nth(1, ins), win64_p))) {
            xa_be_x64_leaf_reg_ok_p_win(nth(2, ins), win64_p)
        } else {
            None
        }
    } else if al_truthy(&(xa_be_x64_leaf_in_p(op, vec![4, 10, 11, 12, 13, 31, 32, 33, 34, 35, 36, 57, 58, 61, 62, 67, 137, 183, 138, 207, 141]))) {
        xa_be_x64_leaf_reg_ok_p_win(nth(1, ins), win64_p)
    } else if (op == 148) {
        if al_truthy(&(xa_be_x64_leaf_reg_ok_p_win(nth(1, ins), win64_p))) {
            if al_truthy(&(xa_be_x64_leaf_reg_ok_p_win(nth(2, ins), win64_p))) {
                xa_be_x64_leaf_reg_ok_p_win(nth(3, ins), win64_p)
            } else {
                None
            }
        } else {
            None
        }
    } else if (op == 76) {
        if al_truthy(&(xa_be_x64_leaf_reg_ok_p_win(nth(2, ins), win64_p))) {
            xa_be_x64_leaf_reg_ok_p_win(nth(3, ins), win64_p)
        } else {
            None
        }
    } else if (op == 140) {
        xa_be_x64_leaf_reg_ok_p_win(nth(2, ins), win64_p)
    } else if (op == 145) {
        if al_truthy(&(xa_be_x64_leaf_in_p(nth(1, ins), vec![8, 16, 32]))) {
            if al_truthy(&(xa_be_x64_leaf_reg_ok_p_win(nth(2, ins), win64_p))) {
                xa_be_x64_leaf_reg_ok_p_win(nth(3, ins), win64_p)
            } else {
                None
            }
        } else {
            None
        }
    } else if (op == 16) {
        if al_truthy(&(xa_be_x64_leaf_reg_ok_p_win(nth(1, ins), win64_p))) {
            (nth(2, ins) == "rt_val_t")
        } else {
            None
        }
    } else if al_truthy(&(xa_be_x64_leaf_in_p(op, vec![79, 92]))) {
        if al_truthy(&(xa_be_x64_leaf_xmm_ok_p(nth(1, ins), win64_p))) {
            xa_be_x64_leaf_reg_ok_p_win(nth(2, ins), win64_p)
        } else {
            None
        }
    } else if (op == 80) {
        if al_truthy(&(xa_be_x64_leaf_reg_ok_p_win(nth(1, ins), win64_p))) {
            xa_be_x64_leaf_xmm_ok_p(nth(2, ins), win64_p)
        } else {
            None
        }
    } else if al_truthy(&(xa_be_x64_leaf_in_p(op, vec![83, 86, 87, 88, 89, 90, 91, 94, 152, 168, 184, 185, 195]))) {
        if al_truthy(&(xa_be_x64_leaf_xmm_ok_p(nth(1, ins), win64_p))) {
            xa_be_x64_leaf_xmm_ok_p(nth(2, ins), win64_p)
        } else {
            None
        }
    } else {
        None
    }
}

/// Check one SysV clone instruction against the register-only allowlist.
pub fn xa_be_x64_leaf_mins_ok_p(ins: Val, lm: Val) -> Val {
    xa_be_x64_leaf_mins_ok_p_opts(ins, lm, None)
}

/// Report whether IR instruction ins reads the flags (jcc, cmovcc, setcc, adc, sbb).
pub fn xa_be_x64_leaf_flags_use_p(ins: Val) -> Val {
    (if pairp(ins) { xa_be_x64_leaf_in_p(head(ins), vec![5, 6, 29, 30, 76, 140]) } else { None })
}

/// Return the reader-visible flags (CF PF ZF SF OF; AF is read only by LAHF/PUSHF, which no clone holds).
pub fn xa_be_x64_leaf_all_flags() -> Val {
    vec!["cf", "pf", "zf", "sf", "of"]
}

/// Return the flags clone instruction ins is architecturally guaranteed to define (SDM). A flag the op leaves
/// undefined (OF after a multi-bit shift, SF/ZF/PF after imul, all but ZF after bsf/bsr) or unaffected (shift by a
/// masked count of 0, any shift by cl, rotates' SF/ZF/PF) is not defined and may still hold its earlier value.
pub fn xa_be_x64_leaf_flags_def(ins: Val) -> Val {
    let op = head(ins);
    if al_truthy(&(xa_be_x64_leaf_in_p(op, vec![10, 11, 12, 13, 22, 23, 24, 25, 26, 27, 28, 31, 32, 33, 61, 69, 91, 163]))) {
        xa_be_x64_leaf_all_flags()
    } else if (op == 263) {
        vec!["cf", "of", "sf", "af", "pf"]
    } else if (al_truthy(&(xa_be_x64_leaf_in_p(op, vec![34, 35, 36]))) && numberp(nth(2, ins))) {
        let c = (nth(2, ins) & 63);
        if (c == 0) {
            None
        } else if (c == 1) {
            xa_be_x64_leaf_all_flags()
        } else {
            vec!["cf", "pf", "zf", "sf"]
        }
    } else if al_truthy(&(xa_be_x64_leaf_in_p(op, vec![37, 77]))) {
        vec!["cf", "of"]
    } else if al_truthy(&(xa_be_x64_leaf_in_p(op, vec![78, 139]))) {
        vec!["zf"]
    } else if (((op == 137) || (op == 183)) && numberp(nth(2, ins))) {
        let c = (nth(2, ins) & (if (op == 137) { 31 } else { 63 }));
        if (c == 0) {
            None
        } else if (c == 1) {
            vec!["cf", "of"]
        } else {
            vec!["cf"]
        }
    } else {
        None
    }
}

/// Return the elements of xs that are not in ys.
pub fn xa_be_x64_leaf_minus(xs: Val, ys: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else if al_truthy(&(xa_be_x64_leaf_in_p(head(xs), ys))) {
        xa_be_x64_leaf_minus(tail(xs), ys, acc)
    } else {
        xa_be_x64_leaf_minus(tail(xs), ys, cons(head(xs), acc))
    }
}

/// Map each label of a body to the instructions that follow it, where a jump to it continues.
pub fn xa_be_x64_leaf_label_tails(xs: Val, m: Val) -> Val {
    if xs.is_none() {
        m
    } else if (pairp(head(xs)) && (head(head(xs)) == 0)) {
        xa_be_x64_leaf_label_tails(tail(xs), map_put(m, nth(1, head(xs)), tail(xs)))
    } else {
        xa_be_x64_leaf_label_tails(tail(xs), m)
    }
}

/// Report whether the flags a dropped check left (live) are dead at the head of xs. Walk the one path execution takes
/// (fall through labels, follow jmp via tails, never revisit a label in seen), clearing each flag an instruction is
/// guaranteed to define; succeed once none is left or at ret. A flags reader first (every jcc is one, so the path
/// never forks), a jump outside the body or revisit, an unmodelled op or the end of the body fails.
pub fn xa_be_x64_leaf_flags_dead_p(xs: Val, live: Val, tails: Val, seen: Val) -> Val {
    if live.is_none() {
        true
    } else if (xs.is_none() || (!pairp(head(xs)))) {
        None
    } else if (head(head(xs)) == 21) {
        true
    } else if (head(head(xs)) == 0) {
        if seen.contains_key(nth(1, head(xs))) {
            None
        } else {
            xa_be_x64_leaf_flags_dead_p(tail(xs), live, tails, map_put(seen, nth(1, head(xs)), true))
        }
    } else if al_truthy(&(xa_be_x64_leaf_in_p(head(head(xs)), vec![7, 8]))) {
        if ((!(tails.contains_key(nth(1, head(xs))))) || seen.contains_key(nth(1, head(xs)))) {
            None
        } else {
            xa_be_x64_leaf_flags_dead_p(tails.get(nth(1, head(xs))), live, tails, map_put(seen, nth(1, head(xs)), true))
        }
    } else if al_truthy(&(xa_be_x64_leaf_flags_use_p(head(xs)))) {
        None
    } else if al_truthy(&(xa_be_x64_leaf_in_p(head(head(xs)), vec![
        1,
        4,
        10,
        11,
        12,
        13,
        14,
        16,
        22,
        23,
        24,
        25,
        26,
        27,
        28,
        263,
        31,
        32,
        33,
        34,
        35,
        36,
        37,
        51,
        191,
        56,
        57,
        58,
        61,
        62,
        67,
        69,
        77,
        78,
        79,
        80,
        83,
        86,
        87,
        88,
        89,
        90,
        91,
        92,
        94,
        152,
        168,
        184,
        185,
        189,
        195,
        137,
        183,
        138,
        207,
        139,
        141,
        145,
        148,
        163
    ]))) {
        xa_be_x64_leaf_flags_dead_p(tail(xs), xa_be_x64_leaf_minus(live, xa_be_x64_leaf_flags_def(head(xs)), None), tails, seen)
    } else {
        None
    }
}

/// Report whether clone instruction ins may read register r: sources of moves, loads, stores, lea, movsx, mul/div;
/// every register operand of read-modify-write ALU ops, cmov and setcc; rcx for shifts by cl; implicit return regs
/// (rax/rcx/rdx/r8) on ret (op 21). Unknown opcodes fail closed (return t).
pub fn xa_be_x64_leaf_reads_reg_p(ins: Val, r: Val) -> Val {
    let op = (if pairp(ins) { head(ins) } else { None });
    if (!numberp(op)) {
        true
    } else if (op == 21) {
        xa_be_x64_leaf_in_p(r, vec![0, 1, 2, 8])
    } else if al_truthy(&(xa_be_x64_leaf_in_p(op, vec![
        0,
        4,
        5,
        6,
        7,
        8,
        16,
        51,
        80,
        83,
        86,
        87,
        88,
        89,
        90,
        91,
        94,
        116,
        117,
        152,
        168,
        184,
        185,
        191,
        195
    ]))) {
        None
    } else if al_truthy(&(xa_be_x64_leaf_in_p(op, vec![1, 2, 14, 38, 56, 77, 79, 92, 95, 114, 135, 143, 245, 261]))) {
        (nth(2, ins) == r)
    } else if al_truthy(&(xa_be_x64_leaf_in_p(op, vec![3, 39, 136, 144]))) {
        ((nth(1, ins) == r) || (nth(3, ins) == r))
    } else if al_truthy(&(xa_be_x64_leaf_in_p(op, vec![96, 115, 142]))) {
        (nth(1, ins) == r)
    } else if al_truthy(&(xa_be_x64_leaf_in_p(op, vec![40, 42, 44, 120, 148, 187, 196, 197, 246, 247]))) {
        ((nth(2, ins) == r) || (nth(3, ins) == r))
    } else if al_truthy(&(xa_be_x64_leaf_in_p(op, vec![41, 43, 45, 188, 248]))) {
        ((nth(1, ins) == r) || ((nth(2, ins) == r) || (nth(3, ins) == r)))
    } else if (op == 52) {
        (r == 0)
    } else if al_truthy(&(xa_be_x64_leaf_in_p(op, vec![63, 64]))) {
        ((nth(1, ins) == r) || (r == 0))
    } else if al_truthy(&(xa_be_x64_leaf_in_p(op, vec![65, 66]))) {
        ((nth(1, ins) == r) || ((r == 0) || (r == 2)))
    } else if (op == 145) {
        (nth(3, ins) == r)
    } else if al_truthy(&(xa_be_x64_leaf_in_p(op, vec![76, 140]))) {
        xa_be_x64_leaf_in_p(r, tail(tail(ins)))
    } else if al_truthy(&(xa_be_x64_leaf_in_p(op, vec![57, 58, 67]))) {
        ((nth(1, ins) == r) || (r == 1))
    } else if al_truthy(&(xa_be_x64_leaf_in_p(op, vec![10, 11, 12, 13, 31, 32, 33, 34, 35, 36, 61, 62, 137, 183, 138, 207, 141]))) {
        (nth(1, ins) == r)
    } else if al_truthy(&(xa_be_x64_leaf_in_p(op, vec![22, 23, 24, 25, 26, 27, 28, 29, 30, 37, 69, 78, 139, 163, 189, 263]))) {
        ((nth(1, ins) == r) || (nth(2, ins) == r))
    } else {
        true
    }
}

/// Report whether any instruction of xs may read register r.
pub fn xa_be_x64_leaf_any_reads_p(xs: Val, r: Val) -> Val {
    if xs.is_none() {
        None
    } else if (pairp(head(xs)) && al_truthy(&(xa_be_x64_leaf_reads_reg_p(head(xs), r)))) {
        true
    } else {
        xa_be_x64_leaf_any_reads_p(tail(xs), r)
    }
}

/// Report whether xs starts with the entry stack-overflow guard mov r11, gs:[504]; cmp rsp, r11; jbe rt_sb_stack_err.
pub fn xa_be_x64_leaf_stack_chk_p(xs: Val) -> Val {
    (
        pairp(xs) &&
        (
            pairp(tail(xs)) &&
            (
                pairp(tail(tail(xs))) &&
                (
                    (head(xs) == vec![70, 11, 504]) &&
                    ((nth(1, xs) == vec![22, 4, 11]) && (nth(2, xs) == vec![5, "be", "rt_sb_stack_err"]))
                )
            )
        )
    )
}

/// Report whether xs starts with a fixnum tag check test r, 7; jne L of a register in fixr: its low 3 bits are known
/// zero, so the branch is never taken.
pub fn xa_be_x64_leaf_tag_chk_p(xs: Val, fixr: Val) -> Val {
    if pairp(xs) {
        if pairp(tail(xs)) {
            if pairp(head(xs)) {
                if pairp(nth(1, xs)) {
                    if (head(head(xs)) == 13) {
                        if (nth(2, head(xs)) == 7) {
                            if al_truthy(&(xa_be_x64_leaf_in_p(nth(1, head(xs)), fixr))) {
                                if al_truthy(&(xa_be_x64_leaf_in_p(head(nth(1, xs)), vec![5, 6]))) {
                                    (nth(1, nth(1, xs)) == "ne")
                                } else {
                                    None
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
}

/// Remove register r from the register list xs.
pub fn xa_be_x64_leaf_drop_reg(r: Val, xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else if (head(xs) == r) {
        xa_be_x64_leaf_drop_reg(r, tail(xs), acc)
    } else {
        xa_be_x64_leaf_drop_reg(r, tail(xs), cons(head(xs), acc))
    }
}

/// Drop the provably dead checks from the straight-line head of a clone body (before its first label or any other
/// instruction): the stack guard only at function entry, before any kept instruction (the clone never touches the
/// stack), and tag checks of registers in fixr. A dropped check needs its flags dead (xa-be-x64-leaf-flags-dead-p over
/// the body's label tails). Register copies are kept and update fixr. Returns (stack-guard-dropped-p . body), or 'fail.
pub fn xa_be_x64_leaf_strip_head(xs: Val, fixr: Val, acc: Val, sd: Val, tails: Val) -> Val {
    if (acc.is_none() && al_truthy(&(xa_be_x64_leaf_stack_chk_p(xs)))) {
        let rest = tail(tail(tail(xs)));
        if al_truthy(&(xa_be_x64_leaf_flags_dead_p(rest, xa_be_x64_leaf_all_flags(), tails, HashMap::new()))) {
            xa_be_x64_leaf_strip_head(rest, xa_be_x64_leaf_drop_reg(11, fixr, None), acc, true, tails)
        } else {
            sym("fail")
        }
    } else if al_truthy(&(xa_be_x64_leaf_tag_chk_p(xs, fixr))) {
        let rest = tail(tail(xs));
        if al_truthy(&(xa_be_x64_leaf_flags_dead_p(rest, xa_be_x64_leaf_all_flags(), tails, HashMap::new()))) {
            xa_be_x64_leaf_strip_head(rest, fixr, acc, sd, tails)
        } else {
            sym("fail")
        }
    } else if (pairp(xs) && pairp(head(xs)) && (head(head(xs)) == 1)) {
        let fx2 = xa_be_x64_leaf_drop_reg(nth(1, head(xs)), fixr, None);
        xa_be_x64_leaf_strip_head(tail(xs), if al_truthy(&(xa_be_x64_leaf_in_p(nth(2, head(xs)), fixr))) {
            cons(nth(1, head(xs)), fx2)
        } else {
            fx2
        }, cons(head(xs), acc), sd, tails)
    } else {
        cons(sd, xa_rev_prepend(acc, xs))
    }
}

/// Remove zero-byte `-g` DWARF statement labels `(0 "xdbg_*")` before cloning so `-g` and non-`-g` produce
/// byte-identical `.text`; any branch to a stripped label fails closed in `xa-be-x64-leaf-reach`.
pub fn xa_be_x64_leaf_strip_dbg(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else if (pairp(head(xs)) &&
        (head(head(xs)) == 0) &&
        stringp(nth(1, head(xs))) &&
        ((nth(1, head(xs))).len() >= 5) &&
        al_truthy(&(string_eq_at(nth(1, head(xs)), 0, "xdbg_")))) {
        xa_be_x64_leaf_strip_dbg(tail(xs), acc)
    } else {
        xa_be_x64_leaf_strip_dbg(tail(xs), cons(head(xs), acc))
    }
}

/// Remove every `mov qword gs:[224], 0` multi-value-count reset (TC state the C caller never reads).
pub fn xa_be_x64_leaf_strip_gs224(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else if (head(xs) == vec![150, 224, 0]) {
        xa_be_x64_leaf_strip_gs224(tail(xs), acc)
    } else {
        xa_be_x64_leaf_strip_gs224(tail(xs), cons(head(xs), acc))
    }
}

/// Map every internal label of a function body to its clone label pfx<label>; 'fail on a nil label, a second
/// definition of the entry label flbl, or a duplicate, judged on the emitted label string (used) so an integer label 9
/// and a string label "9" can never share one clone label.
pub fn xa_be_x64_leaf_label_map(xs: Val, flbl: Val, pfx: Val, lm: Val, used: Val) -> Val {
    if xs.is_none() {
        lm
    } else if (pairp(head(xs)) && (head(head(xs)) == 0)) {
        let l = nth(1, head(xs));
        let nl = (if l.is_none() { "" } else { concat(pfx, l.to_string()) });
        if (l.is_none() || (l == flbl) || lm.contains_key(l) || used.contains_key(nl)) {
            sym("fail")
        } else {
            xa_be_x64_leaf_label_map(tail(xs), flbl, pfx, map_put(lm, l, nl), map_put(used, nl, true))
        }
    } else {
        xa_be_x64_leaf_label_map(tail(xs), flbl, pfx, lm, used)
    }
}

/// Report whether a non-label instruction of xs names label l (a branch, call or address of the function entry).
pub fn xa_be_x64_leaf_refs_p(xs: Val, l: Val) -> Val {
    if xs.is_none() {
        None
    } else if (pairp(head(xs)) &&
        (!(head(head(xs)) == 0)) &&
        al_truthy(&(xa_be_x64_leaf_in_p(l, tail(head(xs)))))) {
        true
    } else {
        xa_be_x64_leaf_refs_p(tail(xs), l)
    }
}

/// Split a body into layout-ordered blocks (label . instructions); the first block is labelled cur.
pub fn xa_be_x64_leaf_split(xs: Val, cur: Val, insts: Val, blks: Val) -> Val {
    if xs.is_none() {
        reverse(cons(cons(cur, reverse(insts)), blks))
    } else if (pairp(head(xs)) && (head(head(xs)) == 0)) {
        xa_be_x64_leaf_split(tail(xs), nth(1, head(xs)), None, cons(cons(cur, reverse(insts)), blks))
    } else {
        xa_be_x64_leaf_split(tail(xs), cur, cons(head(xs), insts), blks)
    }
}

/// Index blocks by label: label -> instructions.
pub fn xa_be_x64_leaf_blk_map(blks: Val, bm: Val) -> Val {
    if blks.is_none() {
        bm
    } else {
        xa_be_x64_leaf_blk_map(tail(blks), map_put(bm, head(head(blks)), tail(head(blks))))
    }
}

/// Map each block label to the label of the next block in layout order (its fallthrough successor).
pub fn xa_be_x64_leaf_next_map(blks: Val, nm: Val) -> Val {
    if (blks.is_none() || tail(blks).is_none()) {
        nm
    } else {
        xa_be_x64_leaf_next_map(tail(blks), map_put(nm, head(head(blks)), head(head(tail(blks)))))
    }
}

/// Scan one block up to its first ret/jmp, returning (successor labels . falls-through-p), or 'fail on a branch to a
/// label outside the clone (lm).
pub fn xa_be_x64_leaf_blk_succs(xs: Val, lm: Val, acc: Val) -> Val {
    if xs.is_none() {
        cons(acc, true)
    } else {
        let ins = head(xs);
        let op = (if pairp(ins) { head(ins) } else { None });
        if (op == 21) {
            cons(acc, None)
        } else if ((op == 7) || (op == 8)) {
            if lm.contains_key(nth(1, ins)) {
                cons(cons(nth(1, ins), acc), None)
            } else {
                sym("fail")
            }
        } else if ((op == 5) || (op == 6)) {
            if lm.contains_key(nth(2, ins)) {
                xa_be_x64_leaf_blk_succs(tail(xs), lm, cons(nth(2, ins), acc))
            } else {
                sym("fail")
            }
        } else {
            xa_be_x64_leaf_blk_succs(tail(xs), lm, acc)
        }
    }
}

/// Mark every block reachable from the worklist wl in seen, following branches and fallthrough (nxt); 'fail when a
/// reachable block falls off the end of the function or branches outside the clone.
pub fn xa_be_x64_leaf_reach(wl: Val, bm: Val, nxt: Val, lm: Val, seen: Val) -> Val {
    if wl.is_none() {
        seen
    } else if al_truthy(&(seen.get(head(wl)))) {
        xa_be_x64_leaf_reach(tail(wl), bm, nxt, lm, seen)
    } else {
        let sr = xa_be_x64_leaf_blk_succs(bm.get(head(wl)), lm, None);
        if al_eq(sr, sym("fail")) {
            sym("fail")
        } else if (al_truthy(&(tail(sr))) && (!nxt.contains_key(head(wl)))) {
            sym("fail")
        } else {
            xa_be_x64_leaf_reach(xa_rev_prepend(
                head(sr),
                (if al_truthy(&(tail(sr))) { cons(nxt.get(head(wl)), tail(wl)) } else { tail(wl) })
            ), bm, nxt, lm, map_put(seen, head(wl), true))
        }
    }
}

/// Return the C return conversion placed before each clone ret: untag an i64/int fixnum (sar rax, 3) or map a bool to
/// 0/1 (cmp rax, nil; setne al; movzx eax, al) exactly as the general trampoline unmarshals; void needs none.
pub fn xa_be_x64_leaf_ret_conv(ret_ty: Val) -> Val {
    if ((ret_ty == "i64") || (ret_ty == "int")) {
        vec![vec![36, 0, 3]]
    } else if (ret_ty == "bool") {
        vec![vec![10, 0, 7], vec![140, "ne", 0], vec![141, 0]]
    } else {
        None
    }
}

/// Copy one reachable block's instructions onto the reversed clone acc up to its first ret or jmp (later ones are dead;
/// align16 padding is kept), renaming branch targets through lm with short branches widened to rel32 and conv placed
/// before each ret. Returns 'fail when an instruction fails xa-be-x64-leaf-mins-ok-p-opts.
pub fn xa_be_x64_leaf_emit_insts(xs: Val, lm: Val, conv: Val, dead: Val, win64_p: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else {
        let ins = head(xs);
        let op = (if pairp(ins) { head(ins) } else { None });
        if al_truthy(&(dead)) {
            xa_be_x64_leaf_emit_insts(tail(xs), lm, conv, true, win64_p, (if ((ins == vec![51]) || (ins == vec![191])) { cons(ins, acc) } else { acc }))
        } else if (!(al_truthy(&(xa_be_x64_leaf_mins_ok_p_opts(ins, lm, win64_p))))) {
            sym("fail")
        } else if (op == 21) {
            let acc1 = if ((conv == vec![vec![36, 0, 3]]) && pairp(acc)) {
                {
                    let prev = head(acc);
                    if ((prev == vec![27, 0, 0]) || (prev == vec![163, 0, 0])) {
                        acc
                    } else if (pairp(prev) &&
                        (head(prev) == 4) &&
                        (nth(1, prev) == 0) &&
                        numberp(nth(2, prev)) &&
                        ((nth(2, prev) & 7) == 0)) {
                        cons(vec![4, 0, al_div(nth(2, prev), 8)], tail(acc))
                    } else {
                        xa_rev_prepend(conv, acc)
                    }
                }
            } else {
                xa_rev_prepend(conv, acc)
            };
            xa_be_x64_leaf_emit_insts(tail(xs), lm, conv, true, win64_p, cons(ins, acc1))
        } else if ((op == 7) || (op == 8)) {
            xa_be_x64_leaf_emit_insts(tail(xs), lm, conv, true, win64_p, cons(vec![7, lm.get(nth(1, ins))], acc))
        } else if ((op == 5) || (op == 6)) {
            xa_be_x64_leaf_emit_insts(tail(xs), lm, conv, None, win64_p, cons(vec![5, nth(1, ins), lm.get(nth(2, ins))], acc))
        } else {
            xa_be_x64_leaf_emit_insts(tail(xs), lm, conv, None, win64_p, cons(ins, acc))
        }
    }
}

/// Emit the reachable blocks of blks (layout order) onto the reversed clone acc under their clone labels (lm also maps
/// the entry to the clone entry label); 'fail on a whitelist failure.
pub fn xa_be_x64_leaf_emit_blks(blks: Val, seen: Val, lm: Val, conv: Val, win64_p: Val, acc: Val) -> Val {
    if blks.is_none() {
        acc
    } else if seen.get(head(head(blks))).is_none() {
        xa_be_x64_leaf_emit_blks(tail(blks), seen, lm, conv, win64_p, acc)
    } else {
        let r = xa_be_x64_leaf_emit_insts(tail(head(blks)), lm, conv, None, win64_p, cons(vec![0, lm.get(head(head(blks)))], acc));
        if al_eq(r, sym("fail")) {
            sym("fail")
        } else {
            xa_be_x64_leaf_emit_blks(tail(blks), seen, lm, conv, win64_p, r)
        }
    }
}

/// Report whether the reversed clone racc ends (past trailing align16 padding) in a ret or jmp, so it can never run
/// into the general trampoline laid out after it.
pub fn xa_be_x64_leaf_ends_p(racc: Val) -> Val {
    if racc.is_none() {
        None
    } else if ((head(racc) == vec![51]) || (head(racc) == vec![191])) {
        xa_be_x64_leaf_ends_p(tail(racc))
    } else {
        (pairp(head(racc)) && ((head(head(racc)) == 21) || (head(head(racc)) == 7)))
    }
}

/// Machine-level half of the leaf proof with Win64 volatile-register enforcement when `win64-p` is set.
pub fn xa_be_x64_leaf_clone_ir_opts(u_ir: Val, flbl: Val, leaf_lbl: Val, pfx: Val, fixr: Val, ret_ty: Val, win64_p: Val) -> Val {
    let ir = xa_norm_insts(u_ir);
    let body0 = if (pairp(ir) && (head(ir) == vec![0, flbl])) {
        xa_be_x64_leaf_strip_gs224(xa_be_x64_leaf_strip_dbg(tail(ir), None), None)
    } else {
        sym("fail")
    };
    let lm = if al_eq(body0, sym("fail")) {
        sym("fail")
    } else {
        xa_be_x64_leaf_label_map(body0, flbl, pfx, HashMap::new(), HashMap::new())
    };
    let sh = if (al_eq(lm, sym("fail")) || al_truthy(&(xa_be_x64_leaf_refs_p(body0, flbl)))) {
        sym("fail")
    } else {
        xa_be_x64_leaf_strip_head(body0, fixr, None, None, xa_be_x64_leaf_label_tails(body0, HashMap::new()))
    };
    let body = (if al_eq(sh, sym("fail")) { sym("fail") } else { tail(sh) });
    let blks = (if al_eq(body, sym("fail")) { None } else { xa_be_x64_leaf_split(body, flbl, None, None) });
    let seen = if al_eq(body, sym("fail")) {
        sym("fail")
    } else {
        xa_be_x64_leaf_reach(vec![flbl], xa_be_x64_leaf_blk_map(blks, HashMap::new()), xa_be_x64_leaf_next_map(blks, HashMap::new()), lm, HashMap::new())
    };
    let r = if al_eq(seen, sym("fail")) {
        sym("fail")
    } else {
        xa_be_x64_leaf_emit_blks(blks, seen, map_put(lm, flbl, leaf_lbl), xa_be_x64_leaf_ret_conv(ret_ty), win64_p, None)
    };
    let fwd = (if al_eq(r, sym("fail")) { None } else { reverse(r) });
    if ((!(al_eq(r, sym("fail")))) &&
        al_truthy(&(xa_be_x64_leaf_ends_p(r))) &&
        ((!al_truthy(&(head(sh)))) ||
            al_truthy(&(xa_be_x64_leaf_r11_dead_p(fwd, 11, xa_be_x64_leaf_label_tails(fwd, HashMap::new()), HashMap::new()))))) {
        fwd
    } else {
        None
    }
}

/// SysV wrapper for `xa-be-x64-leaf-clone-ir-opts`.
pub fn xa_be_x64_leaf_clone_ir(u_ir: Val, flbl: Val, leaf_lbl: Val, pfx: Val, fixr: Val, ret_ty: Val) -> Val {
    xa_be_x64_leaf_clone_ir_opts(u_ir, flbl, leaf_lbl, pfx, fixr, ret_ty, None)
}

/// Emit a SysV x86-64 --lib export-c trampoline with explicit `:on-error` sentinel that tries the leaf path first.
pub fn xa_be_x64_emit_export_c_tramp_leaf_err(c_sym: Val, alien_fn: Val, params: Val, ret_ty: Val, on_err: Val, clone: Val) -> Val {
    xa_be_x64_leaf_emit_tramp_td(c_sym, alien_fn, params, ret_ty, on_err, clone, None)
}

/// Emit a SysV x86-64 --lib export-c leaf-entry trampoline with default zero error sentinel.
pub fn xa_be_x64_emit_export_c_tramp_leaf(c_sym: Val, alien_fn: Val, params: Val, ret_ty: Val, clone: Val) -> Val {
    xa_be_x64_emit_export_c_tramp_leaf_err(c_sym, alien_fn, params, ret_ty, 0, clone)
}

/// Report whether target descriptor td takes the leaf entry: all x86-64 --lib targets (Linux SysV, Android tc-r15, Win64).
pub fn xa_be_x64_leaf_target_p(td: Val) -> Val {
    (if td.is_none() { true } else { xa_tgt_x64_p(td) })
}

/// Leading entry label of compiled x86-64 IR list `ir` (skipping any leading alignment directives before `(0 lbl)`).
pub fn xa_be_x64_leaf_first_lbl(ir: Val) -> Val {
    if ir.is_none() {
        None
    } else if (pairp(head(ir)) && (head(head(ir)) == 0) && stringp(nth(1, head(ir)))) {
        nth(1, head(ir))
    } else if (pairp(head(ir)) && al_truthy(&(xa_be_x64_leaf_in_p(head(head(ir)), vec![50, 51, 191])))) {
        xa_be_x64_leaf_first_lbl(tail(ir))
    } else {
        None
    }
}

/// Index compiled user function IR lists by entry label, pairing each with its AIR-L function: label -> (fn . ir).
pub fn xa_be_x64_leaf_index(funcs: Val, irs: Val, m: Val) -> Val {
    if (funcs.is_none() || irs.is_none()) {
        m
    } else {
        let ir = head(irs);
        let lbl = xa_be_x64_leaf_first_lbl(ir);
        xa_be_x64_leaf_index(tail(funcs), tail(irs), (if stringp(lbl) { map_put(m, lbl, cons(head(funcs), ir)) } else { m }))
    }
}

/// Tail-recursively emit each export's trampoline, emitting shared cold TC/gs helpers only when at least one declined
/// export actually references them (`used-out-p`).
pub fn xa_be_x64_emit_export_c_tramps_loop_opt(exps: Val, lib_pfx: Val, td: Val, fn_lbl_map: Val, idx: Val, out_p: Val, acc: Val) -> Val {
    xa_be_x64_emit_export_c_tramps_loop_opt2(exps, lib_pfx, td, fn_lbl_map, idx, out_p, None, acc)
}

pub fn xa_be_x64_emit_export_c_tramps_loop_opt2(exps: Val, lib_pfx: Val, td: Val, fn_lbl_map: Val, idx: Val, out_p: Val, used_out_p: Val, acc: Val) -> Val {
    if exps.is_none() {
        let base = xa_obj_flatten_irs_rev(reverse(acc), None);
        if (al_truthy(&(out_p)) && al_truthy(&(used_out_p))) {
            xa_append_fast(
                base,
                xa_be_x64_tramp_shared_helpers((if (!td.is_none()) { xa_tgt_tc_r15_p(td) } else { None }))
            )
        } else {
            base
        }
    } else {
        let d = head(exps);
        let flbl = xa_obj_resolve_fn_lbl(xa_ffi_exp_alien_fn(d), fn_lbl_map);
        let lir = (if idx.is_none() { None } else { xa_ffi_cstr_leaf_or_scalar(d, flbl, fn_lbl_map, idx, td) });
        let tir = if lir.is_none() {
            xa_be_x64_emit_export_c_tramp_lbl_td_opt(d, lib_pfx, flbl, td, out_p)
        } else {
            lir
        };
        xa_be_x64_emit_export_c_tramps_loop_opt2(tail(exps), lib_pfx, td, fn_lbl_map, idx, out_p, (if al_truthy(&(used_out_p)) { used_out_p } else { lir.is_none() }), cons(tir, acc))
    }
}

/// Legacy wrapper for `xa-be-x64-emit-export-c-tramps-loop-opt`.
pub fn xa_be_x64_emit_export_c_tramps_loop(exps: Val, lib_pfx: Val, td: Val, fn_lbl_map: Val, idx: Val, acc: Val) -> Val {
    xa_be_x64_emit_export_c_tramps_loop_opt(exps, lib_pfx, td, fn_lbl_map, idx, None, acc)
}

/// Emit the export-c trampolines of an x86-64 relocatable object for target td: on x86-64 Linux --lib objects every
/// qualifying export gets the TC-free leaf entry in front of its general trampoline, and non-Win64 objects share
/// outlined cold TC save/restore and `gs:` restore helpers across exports.
pub fn xa_be_x64_emit_export_c_tramps_td_data(exps: Val, lib_pfx: Val, td: Val, fn_lbl_map: Val, lib_p: Val, funcs: Val, irs: Val, mod_data: Val) -> Val {
    let out_p = (pairp(exps) && (!((!td.is_none()) && al_truthy(&(xa_tgt_win64_abi_p(td))))));
    let idx0 = if (al_truthy(&(lib_p)) && al_truthy(&(xa_be_x64_leaf_target_p(td)))) {
        xa_be_x64_leaf_index(funcs, irs, HashMap::new())
    } else {
        None
    };
    let md = if (al_truthy(&(idx0)) && pairp(mod_data)) {
        xa_be_leaf_mod_data_pack(mod_data)
    } else {
        None
    };
    let idx = if (al_truthy(&(idx0)) && al_truthy(&(md))) {
        map_put(idx0, sym("xa-leaf-mod-data"), md)
    } else {
        idx0
    };
    xa_be_x64_emit_export_c_tramps_loop_opt(exps, lib_pfx, td, fn_lbl_map, idx, out_p, None)
}

pub fn xa_be_x64_emit_export_c_tramps_td(exps: Val, lib_pfx: Val, td: Val, fn_lbl_map: Val, lib_p: Val, funcs: Val, irs: Val) -> Val {
    xa_be_x64_emit_export_c_tramps_td_data(exps, lib_pfx, td, fn_lbl_map, lib_p, funcs, irs, None)
}

/// Run the machine-level leaf clone of the self-test function "f" (clone label .Lleaf_t) with tagged registers fixr.
pub fn xa_be_x64_leaf_st_clone(ir: Val, fixr: Val, ret_ty: Val) -> Val {
    xa_be_x64_leaf_clone_ir(ir, "f", ".Lleaf_t", ".Llf_t_", fixr, ret_ty)
}

/// Run the AIR-L leaf proof on the first function of AIR module text src for FFI params and return type ret-ty.
pub fn xa_be_x64_leaf_st_air(src: Val, params: Val, ret_ty: Val) -> Val {
    let pr = xa_air_parse_str(src);
    if al_truthy(&(xa_air_err_p(pr))) {
        panic!("{}", concat("xa-be-x64-leaf-selftest: AIR parse failed: ", tail(pr).to_string()));
    } else {
        xa_be_x64_leaf_air_ok_p(head(xa_air_mod_funcs(tail(pr))), params, ret_ty)
    }
}

/// Self-test machine IR: the entry fixnum tag check of rdi, the body mid, then the cold trap block it guards.
pub fn xa_be_x64_leaf_st_ir(mid: Val) -> Val {
    xa_append_fast(
        vec![vec![0, "f"], vec![13, 7, 7], vec![5, "ne", 9]],
        xa_append_fast(
            mid,
            vec![
                vec![0, 9],
                vec![1, 6, 7],
                vec![70, 11, 504],
                vec![22, 4, 11],
                vec![5, "be", "rt_sb_stack_err"],
                vec![18, 5],
                vec![1, 5, 4],
                vec![9, "rt_err_i64_val"],
                vec![75]
            ]
        )
    )
}

/// Self-test AIR-L text: a two-parameter counted loop whose header parameters come from entry-args and step-tail.
pub fn xa_be_x64_leaf_st_loop_src(step_tail: Val, entry_args: Val) -> Val {
    concat("(air-module m (func f ((n val) (a val)) -> (val) (block entry ((n val) (a val)) (jump hd ", concat(entry_args, concat(")) (block hd ((bn val) (ba val)) (= (w i64) (l.val.bits bn)) (= (c b1) (l.le w (i 0))) (br c done step))", concat(" (block step () (= (w2 i64) (l.sub w (i 8))) (= (n2 val) (l.fix.word w2)) ", concat(step_tail, ") (block done () (ret ba))))")))))
}

/// Self-test AIR-L function record defining w twice (the AIR parser already rejects that text, so build it directly).
pub fn xa_be_x64_leaf_st_redef_fn() -> Val {
    xa_air_mk_fn(
        "f",
        vec![vec!["x", "val", None]],
        vec!["val"],
        0,
        0,
        vec![
            xa_air_mk_blk(
                0,
                "entry",
                vec![vec!["x", "val", None]],
                vec![
                    xa_air_mk_inst(vec![vec!["w", "i64"]], "l.val.bits", vec![vec![sym("var"), "x"]], None, None, None),
                    xa_air_mk_inst(
                        vec![vec!["w", "i64"]],
                        "l.add",
                        vec![vec![sym("var"), "w"], vec![sym("imm-i"), 8]],
                        None,
                        None,
                        None
                    ),
                    xa_air_mk_inst(vec![vec!["v", "val"]], "l.fix.word", vec![vec![sym("var"), "w"]], None, None, None)
                ],
                xa_air_mk_term("ret", vec![vec![sym("var"), "v"]], None, None),
                None
            )
        ],
        None,
        None,
        None,
        None
    )
}

/// Self-test AIR-L function record with two blocks named b1 (also built directly): entry jumps to b1 with its fixnum
/// argument; the first b1 traps, the second takes one parameter and returns it.
pub fn xa_be_x64_leaf_st_dup_blk_fn() -> Val {
    xa_air_mk_fn(
        "f",
        vec![vec!["x", "val", None]],
        vec!["val"],
        0,
        0,
        vec![
            xa_air_mk_blk(
                0,
                "entry",
                vec![vec!["x", "val", None]],
                None,
                xa_air_mk_term("jump", vec![vec![sym("blk-ref"), "b1", vec![vec![sym("var"), "x"]]]], None, None),
                None
            ),
            xa_air_mk_blk(
                1,
                "b1",
                None,
                None,
                xa_air_mk_term("trap", vec![vec![sym("imm-sym"), "i64"], vec![sym("var"), "x"]], None, None),
                None
            ),
            xa_air_mk_blk(
                2,
                "b1",
                vec![vec!["q", "val", None]],
                None,
                xa_air_mk_term("ret", vec![vec![sym("var"), "q"]], None, None),
                None
            )
        ],
        None,
        None,
        None,
        None
    )
}

/// Check each self-test case (name actual expected), raising on the first mismatch; returns the number checked.
pub fn xa_be_x64_leaf_st_loop(cases: Val, n: Val) -> Val {
    if cases.is_none() {
        n
    } else if (nth(1, head(cases)) == nth(2, head(cases))) {
        xa_be_x64_leaf_st_loop(tail(cases), al_wrap((n + 1)))
    } else {
        panic!("{}", concat("xa-be-x64-leaf-selftest: case ", concat(nth(0, head(cases)), concat(" got ", (nth(1, head(cases))).to_string()))));
    }
}

/// Built-in self-test of both leaf proofs on hand-built hostile inputs the backend never emits for real exports
/// (stores, calls, gs:, callee-saved or stack registers, external or entry branches, live traps, flags a dropped check
/// left that a later reader could see, a dropped stack guard's r11, colliding labels, raw immediates into val
/// parameters, non-val signatures, duplicate blocks, non-fixnum returns). Returns "OK <n>" or raises.
pub fn xa_be_x64_leaf_selftest() -> Val {
    let trap = vec![
        vec![0, 9],
        vec![1, 6, 7],
        vec![70, 11, 504],
        vec![22, 4, 11],
        vec![5, "be", "rt_sb_stack_err"],
        vec![18, 5],
        vec![1, 5, 4],
        vec![9, "rt_err_i64_val"],
        vec![75]
    ];
    let head_2 = vec![vec![0, "f"], vec![13, 7, 7], vec![5, "ne", 9]];
    let good = xa_be_x64_leaf_st_ir(vec![vec![14, 0, 7, 8], vec![150, 224, 0], vec![21]]);
    let exp_good = vec![vec![0, ".Lleaf_t"], vec![14, 0, 7, 8], vec![36, 0, 3], vec![21]];
    let i64p = vec![cons("x", "i64")];
    let add1 = concat("(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (= (l_0 i64) (l.val.bits x))", concat(" (= (l_1 i64) (l.and l_0 (i 7))) (= (l_2 b1) (l.eq l_1 (i 0))) (br l_2 body_0 lb_1))", concat(" (block lb_1 () (trap (sym i64) x)) (block body_0 () (= (l_4 i64) (l.add l_0 (i 8)))", " (= (v3 val) (l.fix.word l_4)) (ret v3))))")));
    let retnil = concat("(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (= (v3 val) (h.const nil))", " (ret v3))))");
    let rett = concat("(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (= (v3 val) (h.const t))", " (ret v3))))");
    let ii = vec![cons("n", "i64"), cons("a", "i64")];
    let ib = vec![cons("n", "i64"), cons("a", "bool")];
    let cases = xa_append_fast(
        xa_be_x64_leaf_selftest_cases_m(good, exp_good, trap, head_2),
        xa_be_x64_leaf_selftest_cases_a(add1, retnil, rett, i64p, ii, ib)
    );
    concat("OK ", (xa_be_x64_leaf_st_loop(cases, 0)).to_string())
}

/// Machine-IR leaf-clone test cases for `xa-be-x64-leaf-selftest` (names starting with `M-`).
pub fn xa_be_x64_leaf_selftest_cases_m(good: Val, exp_good: Val, trap: Val, head_2: Val) -> Val {
    vec![
        vec!["M-ok", xa_be_x64_leaf_st_clone(good, vec![7], "i64"), exp_good],
        vec![
            "M-ok-bool-ret",
            xa_be_x64_leaf_st_clone(xa_be_x64_leaf_st_ir(vec![vec![1, 0, 7], vec![21]]), vec![7], "bool"),
            vec![vec![0, ".Lleaf_t"], vec![1, 0, 7], vec![10, 0, 7], vec![140, "ne", 0], vec![141, 0], vec![21]]
        ],
        vec![
            "M-store",
            xa_be_x64_leaf_st_clone(xa_be_x64_leaf_st_ir(vec![vec![10, 7, 0], vec![3, 4, 0, 7], vec![14, 0, 7, 8], vec![21]]), vec![7], "i64"),
            None
        ],
        vec![
            "M-call",
            xa_be_x64_leaf_st_clone(xa_be_x64_leaf_st_ir(vec![vec![10, 7, 0], vec![9, "rt_x"], vec![21]]), vec![7], "i64"),
            None
        ],
        vec![
            "M-gs-load",
            xa_be_x64_leaf_st_clone(xa_be_x64_leaf_st_ir(vec![vec![10, 7, 0], vec![70, 0, 8], vec![21]]), vec![7], "i64"),
            None
        ],
        vec![
            "M-gs-store",
            xa_be_x64_leaf_st_clone(xa_be_x64_leaf_st_ir(vec![vec![10, 7, 0], vec![150, 216, 0], vec![21]]), vec![7], "i64"),
            None
        ],
        vec![
            "M-rbx-write",
            xa_be_x64_leaf_st_clone(xa_be_x64_leaf_st_ir(vec![vec![1, 3, 7], vec![21]]), vec![7], "i64"),
            None
        ],
        vec![
            "M-r12-read",
            xa_be_x64_leaf_st_clone(xa_be_x64_leaf_st_ir(vec![vec![1, 0, 12], vec![21]]), vec![7], "i64"),
            None
        ],
        vec![
            "M-rsp",
            xa_be_x64_leaf_st_clone(xa_be_x64_leaf_st_ir(vec![vec![12, 4, 8], vec![21]]), vec![7], "i64"),
            None
        ],
        vec![
            "M-push",
            xa_be_x64_leaf_st_clone(xa_be_x64_leaf_st_ir(vec![vec![10, 7, 0], vec![18, 7], vec![21]]), vec![7], "i64"),
            None
        ],
        vec![
            "M-ext-jcc",
            xa_be_x64_leaf_st_clone(xa_be_x64_leaf_st_ir(vec![vec![10, 7, 0], vec![5, "e", "rt_foo"], vec![21]]), vec![7], "i64"),
            None
        ],
        vec![
            "M-entry-loop",
            xa_be_x64_leaf_st_clone(xa_be_x64_leaf_st_ir(vec![vec![7, "f"]]), vec![7], "i64"),
            None
        ],
        vec!["M-live-trap", xa_be_x64_leaf_st_clone(good, None, "i64"), None],
        vec![
            "M-flags-after-drop",
            xa_be_x64_leaf_st_clone(xa_be_x64_leaf_st_ir(vec![vec![76, "e", 0, 1], vec![21]]), vec![7], "i64"),
            None
        ],
        vec![
            "M-fall-off",
            xa_be_x64_leaf_st_clone(xa_append_fast(head_2, vec![vec![14, 0, 7, 8]]), vec![7], "i64"),
            None
        ],
        vec![
            "M-idiv",
            xa_be_x64_leaf_st_clone(xa_be_x64_leaf_st_ir(vec![vec![10, 7, 0], vec![66, 1], vec![21]]), vec![7], "i64"),
            None
        ],
        vec![
            "M-sse",
            xa_be_x64_leaf_st_clone(xa_be_x64_leaf_st_ir(vec![vec![10, 7, 0], vec![95, 0, 7, 0], vec![21]]), vec![7], "i64"),
            None
        ],
        vec![
            "M-other-rip",
            xa_be_x64_leaf_st_clone(xa_be_x64_leaf_st_ir(vec![vec![16, 0, "rt_other"], vec![21]]), vec![7], "i64"),
            None
        ],
        vec![
            "M-rt-val-t",
            xa_be_x64_leaf_st_clone(xa_be_x64_leaf_st_ir(vec![vec![16, 0, "rt_val_t"], vec![21]]), vec![7], "i64"),
            vec![vec![0, ".Lleaf_t"], vec![16, 0, "rt_val_t"], vec![36, 0, 3], vec![21]]
        ],
        vec![
            "M-short-jmp",
            xa_be_x64_leaf_st_clone(xa_be_x64_leaf_st_ir(vec![vec![10, 7, 0], vec![8, 20], vec![0, 20], vec![14, 0, 7, 8], vec![21]]), vec![7], "i64"),
            vec![
                vec![0, ".Lleaf_t"],
                vec![10, 7, 0],
                vec![7, ".Llf_t_20"],
                vec![0, ".Llf_t_20"],
                vec![14, 0, 7, 8],
                vec![36, 0, 3],
                vec![21]
            ]
        ],
        vec![
            "M-stack-guard",
            xa_be_x64_leaf_st_clone(xa_append_fast(
                vec![
                    vec![0, "f"],
                    vec![70, 11, 504],
                    vec![22, 4, 11],
                    vec![5, "be", "rt_sb_stack_err"],
                    vec![13, 7, 7],
                    vec![5, "ne", 9],
                    vec![14, 0, 7, 8],
                    vec![21]
                ],
                trap
            ), vec![7], "i64"),
            exp_good
        ],
        vec![
            "M-copy-check",
            xa_be_x64_leaf_st_clone(xa_append_fast(
                vec![vec![0, "f"], vec![1, 0, 7], vec![13, 0, 7], vec![5, "ne", 9], vec![14, 0, 0, 8], vec![21]],
                trap
            ), vec![7], "i64"),
            vec![vec![0, ".Lleaf_t"], vec![1, 0, 7], vec![14, 0, 0, 8], vec![36, 0, 3], vec![21]]
        ],
        vec![
            "M-killed-copy",
            xa_be_x64_leaf_st_clone(xa_append_fast(
                vec![vec![0, "f"], vec![1, 7, 6], vec![13, 7, 7], vec![5, "ne", 9], vec![14, 0, 7, 8], vec![21]],
                trap
            ), vec![7], "i64"),
            None
        ],
        vec![
            "M-r11-guard",
            xa_be_x64_leaf_st_clone(xa_append_fast(
                vec![
                    vec![0, "f"],
                    vec![1, 11, 7],
                    vec![70, 11, 504],
                    vec![22, 4, 11],
                    vec![5, "be", "rt_sb_stack_err"],
                    vec![13, 11, 7],
                    vec![5, "ne", 9],
                    vec![14, 0, 7, 8],
                    vec![21]
                ],
                trap
            ), vec![7], "i64"),
            None
        ],
        vec![
            "M-dup-label",
            xa_be_x64_leaf_st_clone(xa_append_fast(good, vec![vec![0, 9], vec![21]]), vec![7], "i64"),
            None
        ],
        vec!["M-wrong-entry", xa_be_x64_leaf_st_clone(cons(vec![0, "g"], tail(good)), vec![7], "i64"), None],
        vec![
            "M-dead-after-ret",
            xa_be_x64_leaf_st_clone(xa_be_x64_leaf_st_ir(vec![vec![14, 0, 7, 8], vec![21], vec![9, "rt_x"], vec![51], vec![0, 30], vec![21]]), vec![7], "i64"),
            vec![vec![0, ".Lleaf_t"], vec![14, 0, 7, 8], vec![36, 0, 3], vec![21], vec![51]]
        ],
        vec![
            "M-flags-after-mov",
            xa_be_x64_leaf_st_clone(xa_be_x64_leaf_st_ir(vec![vec![1, 0, 7], vec![76, "e", 0, 1], vec![21]]), vec![7], "i64"),
            None
        ],
        vec![
            "M-flags-after-lea",
            xa_be_x64_leaf_st_clone(xa_be_x64_leaf_st_ir(vec![vec![14, 0, 7, 8], vec![140, "e", 0], vec![21]]), vec![7], "i64"),
            None
        ],
        vec![
            "M-flags-after-lbl",
            xa_be_x64_leaf_st_clone(xa_be_x64_leaf_st_ir(vec![vec![0, 20], vec![76, "e", 0, 1], vec![21]]), vec![7], "i64"),
            None
        ],
        vec![
            "M-flags-varshift",
            xa_be_x64_leaf_st_clone(xa_be_x64_leaf_st_ir(vec![vec![57, 0], vec![76, "e", 0, 1], vec![21]]), vec![7], "i64"),
            None
        ],
        vec![
            "M-flags-shift-of-live",
            xa_be_x64_leaf_st_clone(xa_be_x64_leaf_st_ir(vec![vec![36, 7, 3], vec![76, "o", 0, 1], vec![21]]), vec![7], "i64"),
            None
        ],
        vec![
            "M-flags-shift-count0",
            xa_be_x64_leaf_st_clone(xa_be_x64_leaf_st_ir(vec![vec![36, 7, 64], vec![140, "e", 0], vec![21]]), vec![7], "i64"),
            None
        ],
        vec![
            "M-flags-ror-partial",
            xa_be_x64_leaf_st_clone(xa_be_x64_leaf_st_ir(vec![vec![137, 0, 3], vec![140, "e", 0], vec![21]]), vec![7], "i64"),
            None
        ],
        vec![
            "M-flags-killed-ok",
            xa_be_x64_leaf_st_clone(xa_be_x64_leaf_st_ir(vec![vec![1, 0, 7], vec![22, 0, 1], vec![76, "e", 0, 1], vec![21]]), vec![7], "i64"),
            vec![
                vec![0, ".Lleaf_t"],
                vec![1, 0, 7],
                vec![22, 0, 1],
                vec![76, "e", 0, 1],
                vec![36, 0, 3],
                vec![21]
            ]
        ],
        vec![
            "M-flags-sar-imul-ok",
            xa_be_x64_leaf_st_clone(xa_be_x64_leaf_st_ir(vec![vec![36, 7, 3], vec![37, 7, 6], vec![14, 0, 7, 8], vec![21]]), vec![7], "i64"),
            vec![
                vec![0, ".Lleaf_t"],
                vec![36, 7, 3],
                vec![37, 7, 6],
                vec![14, 0, 7, 8],
                vec![36, 0, 3],
                vec![21]
            ]
        ],
        vec![
            "M-flags-jmp-ok",
            xa_be_x64_leaf_st_clone(xa_be_x64_leaf_st_ir(vec![
                vec![1, 0, 7],
                vec![7, 20],
                vec![51],
                vec![0, 20],
                vec![28, 7, 7],
                vec![76, "e", 0, 1],
                vec![21]
            ]), vec![7], "i64"),
            vec![
                vec![0, ".Lleaf_t"],
                vec![1, 0, 7],
                vec![7, ".Llf_t_20"],
                vec![51],
                vec![0, ".Llf_t_20"],
                vec![28, 7, 7],
                vec![76, "e", 0, 1],
                vec![36, 0, 3],
                vec![21]
            ]
        ],
        vec![
            "M-flags-jmp-reader",
            xa_be_x64_leaf_st_clone(xa_be_x64_leaf_st_ir(vec![vec![1, 0, 7], vec![7, 20], vec![0, 20], vec![76, "e", 0, 1], vec![21]]), vec![7], "i64"),
            None
        ],
        vec![
            "M-flags-jmp-cycle",
            xa_be_x64_leaf_st_clone(xa_be_x64_leaf_st_ir(vec![vec![7, 20], vec![0, 20], vec![1, 0, 7], vec![7, 20]]), vec![7], "i64"),
            None
        ],
        vec![
            "M-flags-jmp-out",
            xa_be_x64_leaf_st_clone(xa_be_x64_leaf_st_ir(vec![vec![7, "rt_x"]]), vec![7], "i64"),
            None
        ],
        vec![
            "M-stack-after-mov",
            xa_be_x64_leaf_st_clone(xa_append_fast(
                vec![
                    vec![0, "f"],
                    vec![1, 11, 7],
                    vec![70, 11, 504],
                    vec![22, 4, 11],
                    vec![5, "be", "rt_sb_stack_err"],
                    vec![1, 0, 11],
                    vec![21]
                ],
                trap
            ), vec![7], "i64"),
            None
        ],
        vec![
            "M-stack-r11-read",
            xa_be_x64_leaf_st_clone(xa_append_fast(
                vec![
                    vec![0, "f"],
                    vec![70, 11, 504],
                    vec![22, 4, 11],
                    vec![5, "be", "rt_sb_stack_err"],
                    vec![1, 0, 11],
                    vec![21]
                ],
                trap
            ), vec![7], "i64"),
            None
        ],
        vec![
            "M-mixed-label",
            xa_be_x64_leaf_st_clone(xa_be_x64_leaf_st_ir(vec![vec![10, 7, 0], vec![5, "e", "9"], vec![14, 0, 7, 8], vec![21], vec![0, "9"], vec![21]]), vec![7], "i64"),
            None
        ],
        vec![
            "M-sse-reg-ok",
            xa_be_x64_leaf_st_clone(vec![vec![0, "f"], vec![86, 0, 1], vec![21]], None, "f64"),
            vec![vec![0, ".Lleaf_t"], vec![86, 0, 1], vec![21]]
        ],
        vec![
            "M-win64-rdi-bad",
            xa_be_x64_leaf_clone_ir_opts(vec![vec![0, "f"], vec![1, 0, 7], vec![21]], "f", ".Lleaf_t", ".Llf_t_", None, "i64", true),
            None
        ],
        vec![
            "M-win64-xmm6-bad",
            xa_be_x64_leaf_clone_ir_opts(vec![vec![0, "f"], vec![86, 0, 6], vec![21]], "f", ".Lleaf_t", ".Llf_t_", None, "f64", true),
            None
        ],
        vec![
            "M-win64-ok",
            xa_be_x64_leaf_clone_ir_opts(vec![vec![0, "f"], vec![86, 0, 1], vec![21]], "f", ".Lleaf_t", ".Llf_t_", None, "f64", true),
            vec![vec![0, ".Lleaf_t"], vec![86, 0, 1], vec![21]]
        ],
        vec![
            "M-dbg-transparent",
            xa_be_x64_leaf_st_clone(xa_append_fast(
                vec![
                    vec![0, "f"],
                    vec![0, "xdbg_f_0"],
                    vec![13, 7, 7],
                    vec![5, "ne", 9],
                    vec![0, "xdbg_f_1"],
                    vec![14, 0, 7, 8],
                    vec![21]
                ],
                trap
            ), vec![7], "i64"),
            exp_good
        ],
        vec![
            "M-stack-r11-def-ok",
            xa_be_x64_leaf_st_clone(xa_append_fast(
                vec![
                    vec![0, "f"],
                    vec![70, 11, 504],
                    vec![22, 4, 11],
                    vec![5, "be", "rt_sb_stack_err"],
                    vec![4, 11, 0],
                    vec![79, 0, 11],
                    vec![21]
                ],
                trap
            ), None, "f64"),
            vec![vec![0, ".Lleaf_t"], vec![4, 11, 0], vec![79, 0, 11], vec![21]]
        ]
    ]
}

/// AIR-source leaf-verifier test cases for `xa-be-x64-leaf-selftest` (names starting with `A-`).
pub fn xa_be_x64_leaf_selftest_cases_a(add1: Val, retnil: Val, rett: Val, i64p: Val, ii: Val, ib: Val) -> Val {
    vec![
        vec!["A-add1", xa_be_x64_leaf_st_air(add1, i64p, "i64"), true],
        vec![
            "A-param-not-val",
            xa_be_x64_leaf_st_air(concat("(air-module m (func f ((x i64)) -> (val) (block entry ((x i64)) (= (v val) (l.fix.word x))", " (ret v))))"), i64p, "i64"),
            None
        ],
        vec![
            "A-ret-not-val",
            xa_be_x64_leaf_st_air(concat("(air-module m (func f ((x val)) -> (i64) (block entry ((x val)) (= (w i64) (l.val.bits x))", " (ret w))))"), i64p, "bool"),
            None
        ],
        vec!["A-dup-block", xa_be_x64_leaf_air_ok_p(xa_be_x64_leaf_st_dup_blk_fn(), i64p, "i64"), None],
        vec!["A-nil-ret-i64", xa_be_x64_leaf_st_air(retnil, i64p, "i64"), None],
        vec!["A-nil-ret-bool", xa_be_x64_leaf_st_air(retnil, i64p, "bool"), true],
        vec!["A-t-ret-bool", xa_be_x64_leaf_st_air(rett, i64p, "bool"), true],
        vec![
            "A-loop-fixpoint",
            xa_be_x64_leaf_st_air(xa_be_x64_leaf_st_loop_src("(jump hd n2 ba)", "n a"), ii, "i64"),
            true
        ],
        vec![
            "A-loop-bool-src",
            xa_be_x64_leaf_st_air(xa_be_x64_leaf_st_loop_src("(jump hd n2 ba)", "n a"), ib, "i64"),
            None
        ],
        vec![
            "A-raw-imm-src",
            xa_be_x64_leaf_st_air(xa_be_x64_leaf_st_loop_src("(jump hd n2 ba)", "n (i 5)"), ii, "i64"),
            None
        ],
        vec![
            "A-entry-edge",
            xa_be_x64_leaf_st_air(xa_be_x64_leaf_st_loop_src("(jump entry n2 ba)", "n a"), ii, "i64"),
            None
        ],
        vec!["A-arity", xa_be_x64_leaf_st_air(add1, ii, "i64"), None],
        vec![
            "A-call",
            xa_be_x64_leaf_st_air(concat("(air-module m (func f ((x val)) -> (val) (block entry ((x val))", " (= (r val) (call.rt (sym rt_add2) x x)) (ret r))))"), i64p, "bool"),
            None
        ],
        vec![
            "A-div",
            xa_be_x64_leaf_st_air(concat("(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (= (w i64) (l.val.bits x))", " (= (q i64) (l.sdiv w (i 16))) (= (v val) (l.fix.word q)) (ret v))))"), i64p, "i64"),
            None
        ],
        vec!["A-ssa-redef", xa_be_x64_leaf_air_ok_p(xa_be_x64_leaf_st_redef_fn(), i64p, "i64"), None]
    ]
}

/// Emit a Win64 C-ABI 0-arg lifecycle wrapper saving all Win64 nonvol GPRs + xmm6..15 around call target and
/// preserving the caller's GetLastError value across the runtime call (design 5.2: every C-callable entrypoint).
pub fn xa_be_x64_win64_life_wrap0(c_sym: Val, rt_sym: Val) -> Val {
    let a0 = xa_be_x64_win64_save_xmms(
        6,
        vec![
            vec![12, 4, 216],
            vec![18, 15],
            vec![18, 14],
            vec![18, 13],
            vec![18, 12],
            vec![18, 6],
            vec![18, 7],
            vec![18, 5],
            vec![18, 3],
            vec![0, c_sym]
        ]
    );
    let a1 = {
        let __th_1 = a0;
        let __th_2 = cons(vec![9, "GetLastError"], __th_1);
        let __th_3 = cons(vec![3, 4, 192, 0], __th_2);
        let __th_4 = cons(vec![9, rt_sym], __th_3);
        let __th_5 = cons(vec![3, 4, 200, 0], __th_4);
        let __th_6 = cons(vec![2, 1, 4, 192], __th_5);
        let __th_7 = cons(vec![9, "SetLastError"], __th_6);
        cons(vec![2, 0, 4, 200], __th_7)
    };
    let a2 = xa_be_x64_win64_restore_xmms(6, a1);
    let a3 = {
        let __th_1 = a2;
        let __th_2 = cons(vec![11, 4, 216], __th_1);
        let __th_3 = cons(vec![19, 15], __th_2);
        let __th_4 = cons(vec![19, 14], __th_3);
        let __th_5 = cons(vec![19, 13], __th_4);
        let __th_6 = cons(vec![19, 12], __th_5);
        let __th_7 = cons(vec![19, 6], __th_6);
        let __th_8 = cons(vec![19, 7], __th_7);
        let __th_9 = cons(vec![19, 5], __th_8);
        let __th_10 = cons(vec![19, 3], __th_9);
        cons(vec![21], __th_10)
    };
    reverse(a3)
}

/// Emit POSIX tc-r15 internal rt_lib_enter and rt_lib_run_init_on_tc (zero gs:/rdgsbase/wrgsbase/arch_prctl).
pub fn xa_be_x64_emit_tc_r15_lib_helpers() -> Val {
    xa_be_x64_emit_posix_r15_lib_helpers()
}

/// Emit x86-64 library lifecycle wrappers for target descriptor td with optional R2 ext-bytes exports (`eb-p`).
pub fn xa_be_x64_emit_lib_lifecycle_wrappers_td_opt(lib_pfx: Val, td: Val, eb_p: Val) -> Val {
    let pfx = (if stringp(lib_pfx) { lib_pfx } else { "" });
    let win64_p = (if (!td.is_none()) { xa_tgt_win64_abi_p(td) } else { None });
    let tc_r15_p = (if (!td.is_none()) { xa_tgt_tc_r15_p(td) } else { None });
    if al_truthy(&(win64_p)) {
        xa_append_fast(
            vec![vec![0, concat(pfx, "alien_abi_version")], vec![4, 0, 1], vec![21]],
            xa_append_fast(
                xa_be_x64_win64_life_wrap0(concat(pfx, "alien_lib_init"), "rt_lib_init"),
                xa_append_fast(
                    xa_be_x64_win64_life_wrap0(concat(pfx, "alien_lib_thread_detach"), "rt_lib_thread_detach"),
                    xa_append_fast(
                        xa_be_x64_win64_life_wrap0(concat(pfx, "alien_lib_shutdown"), "rt_lib_shutdown"),
                        xa_append_fast(
                            xa_be_x64_win64_life_wrap0(concat(pfx, "alien_last_error"), "rt_lib_last_error"),
                            xa_be_x64_emit_win64_lib_helpers()
                        )
                    )
                )
            )
        )
    } else if al_truthy(&(tc_r15_p)) {
        xa_append_fast(
            xa_append_fast(
                (if al_truthy(&(eb_p)) { xa_be_x64_emit_eb_lifecycle_wrappers(pfx) } else { None }),
                vec![
                    vec![0, concat(pfx, "alien_abi_version")],
                    vec![4, 0, 1],
                    vec![21],
                    vec![0, concat(pfx, "alien_lib_init")],
                    vec![7, "rt_lib_init"],
                    vec![0, concat(pfx, "alien_lib_thread_detach")],
                    vec![7, "rt_lib_thread_detach"],
                    vec![0, concat(pfx, "alien_lib_shutdown")],
                    vec![7, "rt_lib_shutdown"],
                    vec![0, concat(pfx, "alien_last_error")],
                    vec![7, "rt_lib_last_error"]
                ]
            ),
            xa_be_x64_emit_posix_r15_lib_helpers()
        )
    } else {
        xa_be_x64_emit_lib_lifecycle_wrappers_opt(lib_pfx, eb_p)
    }
}

/// Emit x86-64 library lifecycle wrappers for target descriptor td (SysV, Android-x64 tc-r15, Win64).
pub fn xa_be_x64_emit_lib_lifecycle_wrappers_td(lib_pfx: Val, td: Val) -> Val {
    xa_be_x64_emit_lib_lifecycle_wrappers_td_opt(lib_pfx, td, true)
}

/// Emit x86-64 standalone C main wrapper for target descriptor td (SysV, Android-x64 tc-r15, Win64).
pub fn xa_be_x64_emit_x64_c_main_td(entry_fn_lbl: Val, td: Val, nursery_bytes: Val) -> Val {
    let win64_p = (if (!td.is_none()) { xa_tgt_win64_abi_p(td) } else { None });
    let tc_r15_p = (if (!td.is_none()) { xa_tgt_tc_r15_p(td) } else { None });
    if al_truthy(&(win64_p)) {
        let pro = xa_be_x64_win64_save_xmms(
            6,
            vec![
                vec![12, 4, 216],
                vec![18, 15],
                vec![18, 14],
                vec![18, 13],
                vec![18, 12],
                vec![18, 6],
                vec![18, 7],
                vec![18, 5],
                vec![18, 3],
                vec![0, "main"]
            ]
        );
        let a0 = xa_append_fast(
            reverse(pro),
            vec![
                vec![1, 5, 4],
                vec![3, 4, 192, 1],
                vec![3, 4, 200, 2],
                vec![4, 7, 131072],
                vec![9, "rt_pal_mmap_anon_raw"],
                vec![10, 0, 0],
                vec![5, "le", ".Lx64_cmain_fail"],
                vec![1, 15, 0],
                vec![3, 15, 0, 15],
                vec![9, "rt_pal_stack_limit_raw"],
                vec![71, 504, 0],
                vec![2, 7, 4, 192],
                vec![2, 6, 4, 200],
                vec![4, 2, nursery_bytes],
                vec![9, "rt_init_main_tc"],
                vec![70, 12, 70016],
                vec![70, 13, 70024],
                vec![4, 3, 7],
                vec![4, 14, 7],
                vec![4, 11, 0],
                vec![3, 4, 0, 11],
                vec![20, 0],
                vec![20, 0],
                vec![9, "xa_init_program"]
            ]
        );
        let a1 = if (stringp(entry_fn_lbl) && (entry_fn_lbl.len() > 0)) {
            xa_append_fast(a0, vec![vec![9, "rt_freeze_const_globals"], vec![9, entry_fn_lbl]])
        } else {
            xa_append_fast(a0, vec![vec![163, 0, 0]])
        };
        let epi_ok = reverse(xa_be_x64_win64_restore_xmms(6, None));
        let epi_fl = reverse(xa_be_x64_win64_restore_xmms(6, None));
        let a2 = xa_append_fast(
            vec![
                vec![1, 11, 0],
                vec![31, 11, 7],
                vec![10, 11, 0],
                vec![5, "ne", ".Lx64_cmain_zret"],
                vec![36, 0, 3],
                vec![7, ".Lx64_cmain_ret"],
                vec![0, ".Lx64_cmain_zret"],
                vec![163, 0, 0],
                vec![0, ".Lx64_cmain_ret"],
                vec![11, 4, 16]
            ],
            xa_append_fast(
                epi_ok,
                xa_append_fast(
                    vec![
                        vec![11, 4, 216],
                        vec![19, 15],
                        vec![19, 14],
                        vec![19, 13],
                        vec![19, 12],
                        vec![19, 6],
                        vec![19, 7],
                        vec![19, 5],
                        vec![19, 3],
                        vec![21],
                        vec![0, ".Lx64_cmain_fail"],
                        vec![4, 0, 1]
                    ],
                    xa_append_fast(
                        epi_fl,
                        vec![
                            vec![11, 4, 216],
                            vec![19, 15],
                            vec![19, 14],
                            vec![19, 13],
                            vec![19, 12],
                            vec![19, 6],
                            vec![19, 7],
                            vec![19, 5],
                            vec![19, 3],
                            vec![21]
                        ]
                    )
                )
            )
        );
        xa_append_fast(a1, a2)
    } else if al_truthy(&(tc_r15_p)) {
        let a0 = vec![
            vec![0, "main"],
            vec![18, 3],
            vec![18, 5],
            vec![18, 12],
            vec![18, 13],
            vec![18, 14],
            vec![18, 15],
            vec![12, 4, 24],
            vec![3, 4, 0, 7],
            vec![3, 4, 8, 6],
            vec![4, 7, 131072],
            vec![9, "rt_pal_mmap_anon_raw"],
            vec![10, 0, 0],
            vec![5, "le", ".Lx64_cmain_fail"],
            vec![1, 15, 0],
            vec![3, 15, 0, 15],
            vec![1, 0, 4],
            vec![12, 0, 6291456],
            vec![71, 504, 0],
            vec![2, 7, 4, 0],
            vec![2, 6, 4, 8],
            vec![4, 2, nursery_bytes],
            vec![9, "rt_init_main_tc"],
            vec![70, 12, 70016],
            vec![70, 13, 70024],
            vec![4, 3, 7],
            vec![4, 14, 7],
            vec![20, 0],
            vec![1, 5, 4],
            vec![20, 0],
            vec![9, "xa_init_program"]
        ];
        let a1 = if (stringp(entry_fn_lbl) && (entry_fn_lbl.len() > 0)) {
            xa_append_fast(a0, vec![vec![9, "rt_freeze_const_globals"], vec![9, entry_fn_lbl]])
        } else {
            xa_append_fast(a0, vec![vec![163, 0, 0]])
        };
        let a2 = vec![
            vec![1, 11, 0],
            vec![31, 11, 7],
            vec![10, 11, 0],
            vec![5, "ne", ".Lx64_cmain_zret"],
            vec![36, 0, 3],
            vec![7, ".Lx64_cmain_ret"],
            vec![0, ".Lx64_cmain_zret"],
            vec![163, 0, 0],
            vec![0, ".Lx64_cmain_ret"],
            vec![11, 4, 40],
            vec![19, 15],
            vec![19, 14],
            vec![19, 13],
            vec![19, 12],
            vec![19, 5],
            vec![19, 3],
            vec![21],
            vec![0, ".Lx64_cmain_fail"],
            vec![4, 0, 1],
            vec![11, 4, 24],
            vec![19, 15],
            vec![19, 14],
            vec![19, 13],
            vec![19, 12],
            vec![19, 5],
            vec![19, 3],
            vec![21]
        ];
        xa_append_fast(a1, a2)
    } else {
        xa_be_x64_emit_x64_c_main(entry_fn_lbl, nursery_bytes)
    }
}

/// Resolve an Alien function name to its AIR label string using fn-lbl-map (with xfn_ fallback).
pub fn xa_be_x64_resolve_cb_lbl(fn_name: Val, fn_lbl_map: Val) -> Val {
    let s = fn_name.to_string();
    let h1 = (if fn_lbl_map.is_none() { None } else { xa_sb_get(s, fn_lbl_map) });
    if (!h1.is_none()) {
        head(tail(h1))
    } else {
        let s2 = concat("xfn_", s);
        let h2 = (if fn_lbl_map.is_none() { None } else { xa_sb_get(s2, fn_lbl_map) });
        if (!h2.is_none()) {
            head(tail(h2))
        } else {
            s2
        }
    }
}

/// Normalize frozen ffi-callback params shaped (name ty) or (name . ty) into (name . ty) pairs for every marshaller.
pub fn xa_be_x64_cb_norm_params(params: Val, acc: Val) -> Val {
    if params.is_none() {
        reverse(acc)
    } else {
        let p = head(params);
        xa_be_x64_cb_norm_params(tail(params), cons((if pairp(p) { cons(head(p), string_to_symbol(xa_be_x64_param_fty(p))) } else { p }), acc))
    }
}

/// Emit x86-64 static C-ABI callback trampolines for ffi-callback descriptors ((cb-label alien-fn params ret-ty) ...).
pub fn xa_be_x64_emit_callback_tramps_loop(cbs: Val, tgt_desc: Val, fn_lbl_map: Val, acc: Val) -> Val {
    if cbs.is_none() {
        reverse(acc)
    } else {
        let cb = head(cbs);
        let cb_lbl = (nth(0, cb)).to_string();
        let afn = nth(1, cb);
        let params = xa_be_x64_cb_norm_params(nth(2, cb), None);
        let ret_ty = (nth(3, cb)).to_string();
        let flbl = xa_be_x64_resolve_cb_lbl(afn, fn_lbl_map);
        let decl = vec![sym("export-c"), cb_lbl, afn, params, ret_ty];
        let tir = xa_be_x64_emit_export_c_tramp_lbl_td(decl, "", flbl, tgt_desc);
        xa_be_x64_emit_callback_tramps_loop(tail(cbs), tgt_desc, fn_lbl_map, xa_rev_prepend(tir, acc))
    }
}

/// Emit x86-64 static C-ABI callback trampolines for ffi-callback descriptors.
pub fn xa_be_x64_emit_callback_tramps(cbs: Val, tgt_desc: Val, fn_lbl_map: Val) -> Val {
    if cbs.is_none() {
        None
    } else {
        xa_be_x64_emit_callback_tramps_loop(cbs, tgt_desc, fn_lbl_map, None)
    }
}

/// Opcode of a 16-byte baseline SSE/SSE2 register-register vector binop, or nil when handled by a multi-op helper.
pub fn xa_be_x64_v_binop_opc_16(opstr: Val, ety: Val) -> Val {
    if (opstr == "v.add") {
        if (ety == "f64") {
            99
        } else if (ety == "f32") {
            169
        } else if (ety == "i32") {
            154
        } else if (ety == "i64") {
            192
        } else if (ety == "i8") {
            179
        } else {
            None
        }
    } else if (opstr == "v.sub") {
        if (ety == "f64") {
            194
        } else if (ety == "f32") {
            198
        } else if (ety == "i32") {
            199
        } else if (ety == "i64") {
            193
        } else {
            None
        }
    } else if (opstr == "v.mul") {
        if (ety == "f64") {
            100
        } else if (ety == "f32") {
            170
        } else {
            None
        }
    } else if (opstr == "v.div") {
        if (ety == "f64") {
            208
        } else {
            None
        }
    } else if (opstr == "v.min") {
        if (ety == "f32") {
            200
        } else if (ety == "f64") {
            201
        } else {
            None
        }
    } else if (opstr == "v.max") {
        if (ety == "f32") {
            202
        } else if (ety == "f64") {
            203
        } else {
            None
        }
    } else if (opstr == "v.cmpeq") {
        if (ety == "i8") {
            82
        } else {
            None
        }
    } else if (opstr == "v.cmpgt") {
        if (ety == "i8") {
            181
        } else if (ety == "i32") {
            204
        } else {
            None
        }
    } else if (opstr == "v.or") {
        83
    } else if (opstr == "v.and") {
        195
    } else if (opstr == "v.xor") {
        168
    } else {
        None
    }
}

/// Register-resident `v.sqrt` of a `(vec f64 2)` or `(vec f64 4)`: one `sqrtpd dst, src` (16 bytes) or AVX `vsqrtpd
/// ymm_dst, ymm_src` (32 bytes, MIR 214), whose destination is write-only, so every register pair (aliased or not) is
/// exact; nil when either side is spilled.
pub fn xa_be_x64_v_fast_sqrt(src_op: Val, d0_xloc: Val, d0_ty: Val, loc_map: Val, vmap: Val, fr: Val, st: Val) -> Val {
    let dx = xa_be_x64_op_xmm_id(d0_xloc);
    let sx = xa_be_x64_v_op_xid(src_op, loc_map, vmap, fr);
    let tb = xa_be_x64_v_bytes(d0_ty);
    if ((dx < 0) || (sx < 0)) {
        None
    } else if (tb == 16) {
        xa_be_x64_emit(vec![209, dx, sx], st)
    } else if ((tb == 32) && (nth(0, xa_be_x64_vec_info(d0_ty)) == "f64")) {
        xa_be_x64_emit(vec![214, dx, sx], st)
    } else {
        None
    }
}

/// Memory-staged `v.sqrt` of a `(vec f64 2)` in any location: the source loads all 128 bits into the destination
/// register (a spilled destination borrows a saved XMM temporary), `sqrtpd` runs in place and the result is stored.
pub fn xa_be_x64_emit_v_sqrt_mem(d0_xloc: Val, src_op: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let dx = xa_be_x64_op_xmm_id(d0_xloc);
    let tx = (if (dx >= 0) { dx } else { xa_be_x64_pick_xmm_temp(fr, None) });
    let tmp0 = xa_be_x64_fr_tmp0(fr);
    let s0 = (if (dx < 0) { xa_be_x64_emit_xmm_tmp_save_op(fr, 98, tmp0, tx, st) } else { st });
    let s1 = {
        let __th_1 = s0;
        let __th_2 = xa_be_x64_load_op_xmm(src_op, tx, loc_map, vmap, fr, data_map, __th_1);
        let __th_3 = xa_be_x64_emit(vec![209, tx, tx], __th_2);
        xa_be_x64_store_xmm(d0_xloc, tx, fr, __th_3)
    };
    if (dx < 0) {
        xa_be_x64_emit_xmm_tmp_rest_op(fr, 97, tx, tmp0, s1)
    } else {
        s1
    }
}

/// Address form of `base + off + disp` for a register-resident v.load / v.store from the base and offset GPR ids `bg`
/// / `og` (-1 outside the general registers), whether the base is a variable (`b-var`), the offset's operand tag
/// `otag`, the immediate offset with the tail displacement folded in (`oimm`, nil unless `otag` is 'imm-i) and that
/// displacement `d0`: 'imm (GPR base + disp) or 'imm-r11 (spilled base loaded into r11), 'sib or 'sib-swap (GPR base and
/// index, swapped for an rsp index), 'b11 or 'b11-swap (spilled base in r11 beside a GPR index), 'o11 (spilled offset in
/// r11 as the index), or nil when no form applies. The emitter (xa-be-x64-v-mem-addr) and the AVX2 dual-width check
/// (xa-be-x64-wide-unlowered-p) share this decision, so they cannot disagree.
pub fn xa_be_x64_v_mem_form(bg: i64, og: i64, b_var: Val, otag: Val, oimm: Val, d0: Val) -> Val {
    if (!oimm.is_none()) {
        if (!al_truthy(&(xa_be_x64_i32_fits(oimm)))) {
            None
        } else if (bg >= 0) {
            sym("imm")
        } else if al_truthy(&(b_var)) {
            sym("imm-r11")
        } else {
            None
        }
    } else if (!(al_eq(otag, sym("var")) && al_truthy(&(xa_be_x64_i32_fits(d0))))) {
        None
    } else if ((bg >= 0) && (og >= 0)) {
        if (!(og == 4)) {
            sym("sib")
        } else if (!(bg == 4)) {
            sym("sib-swap")
        } else {
            None
        }
    } else if ((og >= 0) && al_truthy(&(b_var))) {
        if (og == 4) {
            sym("b11-swap")
        } else {
            sym("b11")
        }
    } else if (bg >= 0) {
        sym("o11")
    } else {
        None
    }
}

/// Address `base + off + disp` of a register-resident v.load / v.store (`ext`: nil or the `((imm-i disp))` tail
/// xa-be-x64-vsib-fold-fn appends) as `(list base idx disp sc st)` in the form xa-be-x64-v-mem-form picks: an immediate
/// offset folds into disp (idx -1, a base+disp access), a GPR offset is the SIB index (an rsp index trades places with
/// the base), and one spilled base or offset loads into scratch r11 first. nil when neither form applies (the
/// memory-staged lowering takes over).
pub fn xa_be_x64_v_mem_addr(op_base: Val, op_off: Val, ext: Val, loc_map: Val, vmap: Val, fr: Val, st: Val) -> Val {
    let d0 = xa_be_x64_v_ext_disp(ext);
    let bg = xa_be_x64_sel_op_gpr(op_base, loc_map, vmap, fr);
    let og = xa_be_x64_sel_op_gpr(op_off, loc_map, vmap, fr);
    let oimm = if al_eq(xa_air_v_op_tag(op_off), sym("imm-i")) {
        (d0 + xa_air_v_op_arg1(op_off))
    } else {
        None
    };
    let form = xa_be_x64_v_mem_form(bg, og, al_eq(xa_air_v_op_tag(op_base), sym("var")), xa_air_v_op_tag(op_off), oimm, d0);
    if form.is_none() {
        None
    } else if al_eq(form, sym("imm")) {
        vec![bg, -1, oimm, 0, st]
    } else if al_eq(form, sym("imm-r11")) {
        vec![11, -1, oimm, 0, xa_be_x64_load_op_gpr(op_base, 11, loc_map, vmap, fr, None, None, st)]
    } else if al_eq(form, sym("sib")) {
        vec![bg, og, d0, 0, st]
    } else if al_eq(form, sym("sib-swap")) {
        vec![og, bg, d0, 0, st]
    } else if al_eq(form, sym("b11")) {
        vec![11, og, d0, 0, xa_be_x64_load_op_gpr(op_base, 11, loc_map, vmap, fr, None, None, st)]
    } else if al_eq(form, sym("b11-swap")) {
        vec![og, 11, d0, 0, xa_be_x64_load_op_gpr(op_base, 11, loc_map, vmap, fr, None, None, st)]
    } else {
        vec![bg, 11, d0, 0, xa_be_x64_load_op_gpr(op_off, 11, loc_map, vmap, fr, None, None, st)]
    }
}

/// GPR id of operand `op` under an allocation (`vmap`: AIR name -> vreg id, `loc-map`: vreg id -> location), -1 for a
/// constant or a value outside the general registers: xa-be-x64-sel-op-gpr before the frame exists.
pub fn xa_be_x64_ra_op_gpr(op: Val, vmap: Val, loc_map: Val) -> Val {
    if al_eq(xa_air_v_op_tag(op), sym("var")) {
        let vid = xa_air_ra_vmap_get(vmap, xa_air_v_op_arg1(op));
        let loc = (if vid.is_none() { None } else { loc_map.get(vid) });
        if stringp(loc) {
            xa_be_x64_gpr_id(loc)
        } else {
            -1
        }
    } else {
        -1
    }
}

/// XMM id of operand `op` under an allocation (as xa-be-x64-ra-op-gpr): -1 for a constant or a value placed outside
/// the vector registers, -2 for a variable with no location at all.
pub fn xa_be_x64_ra_op_xmm(op: Val, vmap: Val, loc_map: Val) -> Val {
    if al_eq(xa_air_v_op_tag(op), sym("var")) {
        let vid = xa_air_ra_vmap_get(vmap, xa_air_v_op_arg1(op));
        let loc = (if vid.is_none() { None } else { loc_map.get(vid) });
        if loc.is_none() {
            -2
        } else if stringp(loc) {
            xa_be_x64_xmm_id(loc)
        } else {
            -1
        }
    } else {
        -1
    }
}

/// True when 256-bit instruction `ins` of AIR-L function data `valtbl` has no register-resident lowering under the
/// allocation (`vmap`, `loc-map`), mirroring the fast path's failure tests (xa-be-x64-emit-v-fast): a vector operand or
/// result outside the vector registers, a v.load / v.store without an address form (xa-be-x64-v-mem-form: both its
/// base and its variable offset outside the general registers, say), an add / sub / mul / div / xor / or without a VEX
/// form for its lane type, a broadcast without a register-resident form (xa-be-x64-wide-bcast-bad-p), or any other
/// 256-bit op (none occurs in a dual-width arm, so it fails safe). Non-256-bit instructions are never reported.
pub fn xa_be_x64_wide_inst_bad_p(ins: Val, valtbl: Val, vmap: Val, loc_map: Val) -> Val {
    let opstr = xa_air_inst_op(ins).to_string();
    let args = xa_air_inst_args(ins);
    let ds = xa_air_inst_dsts(ins);
    let d0_ty = (if pairp(ds) { xa_air_v_dst_type(head(ds)) } else { None });
    let has_ty = (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")));
    let rem = (if al_truthy(&(has_ty)) { tail(args) } else { args });
    if (!((opstr.len() > 2) && (al_at(opstr, 0) == 118) && (al_at(opstr, 1) == 46))) {
        None
    } else if (!(al_truthy(&(xa_be_x64_v_wide_inst_p(opstr, args, d0_ty, valtbl))))) {
        None
    } else if ((opstr == "v.extract") &&
        pairp(d0_ty) &&
        al_eq(head(d0_ty), sym("vec")) &&
        (xa_be_x64_v_bytes(d0_ty) == 16)) {
        let k = (if (pairp(rem) && pairp(tail(rem))) { xa_air_v_op_arg1(nth(1, rem)) } else { -1 });
        (
            (!pairp(rem)) ||
            ((xa_be_x64_ra_op_xmm(head(rem), vmap, loc_map) < 0) || (!((k == 0) || (k == 1))))
        )
    } else if (opstr == "v.movemask") {
        if (!pairp(rem)) {
            true
        } else {
            if (xa_be_x64_ra_op_xmm(head(rem), vmap, loc_map) < 0) {
                true
            } else {
                {
                    let ety = nth(0, xa_be_x64_vec_info(xa_air_v_op_type(head(rem), valtbl)));
                    (!((ety == "i8") || (ety == "i32") || (ety == "f64")))
                }
            }
        }
    } else if (pairp(ds) &&
        (xa_be_x64_ra_op_xmm(vec![sym("var"), xa_air_v_dst_name(head(ds))], vmap, loc_map) == -1)) {
        true
    } else if (opstr == "v.load") {
        xa_be_x64_wide_mem_bad_p(rem, tail(tail(rem)), vmap, loc_map)
    } else if (opstr == "v.store") {
        if (!pairp(tail(tail(rem)))) {
            true
        } else {
            if (xa_be_x64_ra_op_xmm(nth(2, rem), vmap, loc_map) < 0) {
                true
            } else {
                xa_be_x64_wide_mem_bad_p(rem, tail(tail(tail(rem))), vmap, loc_map)
            }
        }
    } else if ((opstr == "v.add") ||
        (opstr == "v.sub") ||
        (opstr == "v.mul") ||
        (opstr == "v.div") ||
        (opstr == "v.cmpeq") ||
        (opstr == "v.cmpgt") ||
        (opstr == "v.xor") ||
        (opstr == "v.or")) {
        (
            (!pairp(tail(args))) ||
            (
                (xa_be_x64_ra_op_xmm(nth(0, args), vmap, loc_map) < 0) ||
                (
                    (xa_be_x64_ra_op_xmm(nth(1, args), vmap, loc_map) < 0) ||
                    (xa_be_x64_v_binop_opc(opstr, nth(0, xa_be_x64_vec_info(d0_ty)), 32)).is_none()
                )
            )
        )
    } else if (opstr == "v.fma") {
        (
            (!pairp(tail(tail(args)))) ||
            (
                (xa_be_x64_ra_op_xmm(nth(0, args), vmap, loc_map) < 0) ||
                (
                    (xa_be_x64_ra_op_xmm(nth(1, args), vmap, loc_map) < 0) ||
                    (
                        (xa_be_x64_ra_op_xmm(nth(2, args), vmap, loc_map) < 0) ||
                        (!((nth(0, xa_be_x64_vec_info(d0_ty)) == "f64") || (nth(0, xa_be_x64_vec_info(d0_ty)) == "f32")))
                    )
                )
            )
        )
    } else if (opstr == "v.sqrt") {
        ((!pairp(rem)) || (xa_be_x64_ra_op_xmm(head(rem), vmap, loc_map) < 0))
    } else if (opstr == "v.pack") {
        (
            (!pairp(tail(rem))) ||
            (
                (xa_be_x64_ra_op_xmm(nth(0, rem), vmap, loc_map) < 0) ||
                (xa_be_x64_ra_op_xmm(nth(1, rem), vmap, loc_map) < 0)
            )
        )
    } else if (opstr == "v.extract") {
        ((!pairp(rem)) || (xa_be_x64_ra_op_xmm(head(rem), vmap, loc_map) < 0))
    } else if (opstr == "v.broadcast") {
        xa_be_x64_wide_bcast_bad_p(rem, d0_ty, vmap, loc_map)
    } else {
        true
    }
}

/// True when a 256-bit `v.broadcast` of the scalar operand `(car rem)` into `d0-ty` has no register-resident lowering
/// under the allocation, mirroring the 32-byte cases of xa-be-x64-v-fast-broadcast: a zero splat always lowers, an
/// `f64` lane takes a variable (in a register or a slot) or a literal, an `f32` lane a variable, an `i32` / `i64` lane a
/// variable or an integer literal (through r11 when not in a general register), and an `i8` lane only a scalar held in a
/// general register.
pub fn xa_be_x64_wide_bcast_bad_p(rem: Val, d0_ty: Val, vmap: Val, loc_map: Val) -> Val {
    if (!pairp(rem)) {
        true
    } else {
        let src = head(rem);
        let tag = xa_air_v_op_tag(src);
        let ety = nth(0, xa_be_x64_vec_info(d0_ty));
        if ((al_eq(tag, sym("imm-i")) && (xa_air_v_op_arg1(src) == 0)) ||
            (al_eq(tag, sym("imm-f")) && (xa_air_v_op_arg1(src) == "0.0"))) {
            None
        } else if (ety == "f64") {
            (!(al_eq(tag, sym("var")) || al_eq(tag, sym("imm-f"))))
        } else if (ety == "f32") {
            (!(al_eq(tag, sym("var"))))
        } else if ((ety == "i32") || (ety == "i64")) {
            (!(al_eq(tag, sym("var")) || al_eq(tag, sym("imm-i"))))
        } else if (ety == "i8") {
            (xa_be_x64_ra_op_gpr(src, vmap, loc_map) < 0)
        } else {
            true
        }
    }
}

/// True when the base and offset `rem` (then tail `ext`) of a 256-bit v.load / v.store have no address form
/// (xa-be-x64-v-mem-form) under the allocation.
pub fn xa_be_x64_wide_mem_bad_p(rem: Val, ext: Val, vmap: Val, loc_map: Val) -> Val {
    if (!(pairp(rem) && pairp(tail(rem)))) {
        true
    } else {
        let ob = nth(0, rem);
        let oo = nth(1, rem);
        let d0 = xa_be_x64_v_ext_disp(ext);
        let oimm = (if al_eq(xa_air_v_op_tag(oo), sym("imm-i")) { (d0 + xa_air_v_op_arg1(oo)) } else { None });
        (xa_be_x64_v_mem_form(xa_be_x64_ra_op_gpr(ob, vmap, loc_map), xa_be_x64_ra_op_gpr(oo, vmap, loc_map), al_eq(xa_air_v_op_tag(ob), sym("var")), xa_air_v_op_tag(oo), oimm, d0)).is_none()
    }
}

/// True when some 256-bit value of AIR-L function `air-fn` (a block parameter included, which moves on edges as a
/// "ymmN" register) is placed outside the vector registers, or some 256-bit instruction has no register-resident
/// lowering (xa-be-x64-wide-inst-bad-p), under the allocation (`vmap`, `loc-map`): a dual-width AVX2 function must then
/// drop its 256-bit arms (xa-be-x64-ra-remat-ipra) instead of failing to compile.
pub fn xa_be_x64_wide_unlowered_p(air_fn: Val, vmap: Val, loc_map: Val) -> Val {
    let blocks = xa_air_fn_blocks(air_fn);
    let valtbl = xa_air_fn_valtbl(air_fn);
    al_or(
        xa_be_x64_wide_spill_loop((if valtbl.is_none() { None } else { map_keys(valtbl) }), valtbl, vmap, loc_map),
        || xa_be_x64_wide_unlowered_blks(blocks, 0, blocks.len(), valtbl, vmap, loc_map)
    )
}

/// True when a 256-bit value among the names `ns` has a location outside the vector registers.
pub fn xa_be_x64_wide_spill_loop(ns: Val, valtbl: Val, vmap: Val, loc_map: Val) -> Val {
    if ns.is_none() {
        None
    } else if (al_truthy(&(xa_be_x64_wide_ty_p(xa_air_v_val_type(head(ns), valtbl)))) &&
        (xa_be_x64_ra_op_xmm(vec![sym("var"), head(ns)], vmap, loc_map) == -1)) {
        true
    } else {
        xa_be_x64_wide_spill_loop(tail(ns), valtbl, vmap, loc_map)
    }
}

/// Scan of xa-be-x64-wide-unlowered-p over blocks b..nb-1.
pub fn xa_be_x64_wide_unlowered_blks(blocks: Val, b: i64, nb: i64, valtbl: Val, vmap: Val, loc_map: Val) -> Val {
    if (b >= nb) {
        None
    } else if al_truthy(&(xa_be_x64_wide_unlowered_insts(xa_air_blk_insts(al_vec_ref(blocks, b)), 0, valtbl, vmap, loc_map))) {
        true
    } else {
        xa_be_x64_wide_unlowered_blks(blocks, al_wrap((b + 1)), nb, valtbl, vmap, loc_map)
    }
}

/// Scan of xa-be-x64-wide-unlowered-p over the instructions i.. of one block.
pub fn xa_be_x64_wide_unlowered_insts(insts: Val, i: i64, valtbl: Val, vmap: Val, loc_map: Val) -> Val {
    if (i >= insts.len()) {
        None
    } else if al_truthy(&(xa_be_x64_wide_inst_bad_p(al_vec_ref(insts, i), valtbl, vmap, loc_map))) {
        true
    } else {
        xa_be_x64_wide_unlowered_insts(insts, al_wrap((i + 1)), valtbl, vmap, loc_map)
    }
}

/// SIB vector move kind (xa-enc-vsib-raw) of a `tb`-byte vector with float lanes `fl`: 0 movupd, 1 movdqu, 2 vmovupd,
/// 3 vmovdqu.
pub fn xa_be_x64_v_kind(tb: Val, fl: Val) -> Val {
    al_wrap(((if (tb == 32) { 2 } else { 0 }) + (if al_truthy(&(fl)) { 0 } else { 1 })))
}

/// Displacement of a folded vector address tail (nil or `((imm-i disp))`, see xa-be-x64-vsib-fold-fn), else 0.
pub fn xa_be_x64_v_ext_disp(ext: Val) -> Val {
    if pairp(ext) {
        xa_air_v_op_arg1(head(ext))
    } else {
        0
    }
}

/// Emit a vector move of XMM/YMM register `x` for address `ad` (xa-be-x64-v-mem-addr): the base+disp opcode `opc`, or
/// the SIB form of kind `k` (210 load, or 211 store when `st-p`; xa-enc-vsib-raw). nil when there is no address.
pub fn xa_be_x64_v_mem_emit(ad: Val, opc: Val, x: Val, k: Val, st_p: Val) -> Val {
    if ad.is_none() {
        None
    } else if (nth(1, ad) < 0) {
        xa_be_x64_emit(
            if al_truthy(&(st_p)) {
                vec![opc, nth(0, ad), nth(2, ad), x]
            } else {
                vec![opc, x, nth(0, ad), nth(2, ad)]
            },
            nth(4, ad)
        )
    } else if al_truthy(&(st_p)) {
        xa_be_x64_emit(vec![211, nth(0, ad), nth(1, ad), x, nth(2, ad), nth(3, ad), k], nth(4, ad))
    } else {
        xa_be_x64_emit(vec![210, x, nth(0, ad), nth(1, ad), nth(2, ad), nth(3, ad), k], nth(4, ad))
    }
}

/// Resolve a register-resident SIMD address (xa-be-x64-v-mem-addr) to `(list base-reg disp st)` for an op with only a
/// base+disp memory form (the widening loads): a SIB address is first summed into scratch r11 with one lea.
pub fn xa_be_x64_v_addr(op_base: Val, op_off: Val, ext: Val, loc_map: Val, vmap: Val, fr: Val, st: Val) -> Val {
    let ad = xa_be_x64_v_mem_addr(op_base, op_off, ext, loc_map, vmap, fr, st);
    if ad.is_none() {
        None
    } else if (nth(1, ad) < 0) {
        vec![nth(0, ad), nth(2, ad), nth(4, ad)]
    } else {
        vec![
            11,
            0,
            xa_be_x64_emit(vec![148, 11, nth(0, ad), nth(1, ad), nth(3, ad), nth(2, ad)], nth(4, ad))
        ]
    }
}

/// Baseline SSE2 4-wide `i32` multiply (pmuludq + pshufd + punpckldq, zero SSE4.1): dx = ax * bx (mod 2^32).
/// Uses `dx` as the second working register when `dx` aliases neither input, so only `xmm15` (free scratch) is needed.
pub fn xa_be_x64_v_fast_i32_mul(dx: Val, ax: Val, bx: Val, fr: Val, st: Val) -> Val {
    let reuse_dx = ((!(dx == ax)) && (!(dx == bx)));
    let t0 = xa_be_x64_pick_xmm_temp(fr, vec![dx, ax, bx]);
    let t1 = (if al_truthy(&(reuse_dx)) { dx } else { xa_be_x64_pick_xmm_temp(fr, vec![dx, ax, bx, t0]) });
    let tmp0 = xa_be_x64_fr_tmp0(fr);
    let tmp1 = xa_be_x64_fr_tmp1(fr);
    let s0 = xa_be_x64_emit_xmm_tmp_save(fr, 5, tmp0, t0, st);
    let s1 = (if al_truthy(&(reuse_dx)) { s0 } else { xa_be_x64_emit_xmm_tmp_save(fr, 5, tmp1, t1, s0) });
    let s2 = {
        let __th_1 = s1;
        let __th_2 = xa_be_x64_emit(vec![155, t0, ax, 245], __th_1);
        let __th_3 = xa_be_x64_emit(vec![155, t1, bx, 245], __th_2);
        let __th_4 = xa_be_x64_emit(vec![205, t0, t1], __th_3);
        let __th_5 = xa_be_x64_emit(vec![152, t1, ax], __th_4);
        let __th_6 = xa_be_x64_emit(vec![205, t1, bx], __th_5);
        let __th_7 = xa_be_x64_emit(vec![155, t1, t1, 8], __th_6);
        let __th_8 = xa_be_x64_emit(vec![155, t0, t0, 8], __th_7);
        xa_be_x64_emit(vec![206, t1, t0], __th_8)
    };
    let s3 = if al_truthy(&(reuse_dx)) {
        s2
    } else {
        {
            let __th_1 = s2;
            let __th_2 = xa_be_x64_emit(vec![152, dx, t1], __th_1);
            xa_be_x64_emit_xmm_tmp_rest(fr, t1, 5, tmp1, __th_2)
        }
    };
    xa_be_x64_emit_xmm_tmp_rest(fr, t0, 5, tmp0, s3)
}

/// Baseline SSE2 4-wide signed `i32` min (`min-p = t`) or max (`min-p = nil`) via pcmpgtd + pxor + pand (zero SSE4.1).
/// Commutes operands when `dx == bx` so only a single scratch register (`xmm15`, free) is needed with zero spills.
pub fn xa_be_x64_v_fast_i32_minmax(min_p: Val, dx: Val, ax: Val, bx: Val, fr: Val, st: Val) -> Val {
    if (ax == bx) {
        if (dx == ax) {
            st
        } else {
            xa_be_x64_emit(vec![152, dx, ax], st)
        }
    } else {
        let a = (if (dx == bx) { bx } else { ax });
        let b = (if (dx == bx) { ax } else { bx });
        let t0 = xa_be_x64_pick_xmm_temp(fr, vec![dx, a, b]);
        let tmp0 = xa_be_x64_fr_tmp0(fr);
        let s0 = xa_be_x64_emit_xmm_tmp_save(fr, 5, tmp0, t0, st);
        let s1 = if al_truthy(&(min_p)) {
            {
                let __th_1 = s0;
                let __th_2 = xa_be_x64_emit(vec![152, t0, b], __th_1);
                xa_be_x64_emit(vec![204, t0, a], __th_2)
            }
        } else {
            {
                let __th_1 = s0;
                let __th_2 = xa_be_x64_emit(vec![152, t0, a], __th_1);
                xa_be_x64_emit(vec![204, t0, b], __th_2)
            }
        };
        let s2 = (if (dx == a) { s1 } else { xa_be_x64_emit(vec![152, dx, a], s1) });
        let s3 = {
            let __th_1 = s2;
            let __th_2 = xa_be_x64_emit(vec![168, dx, b], __th_1);
            let __th_3 = xa_be_x64_emit(vec![195, dx, t0], __th_2);
            xa_be_x64_emit(vec![168, dx, b], __th_3)
        };
        xa_be_x64_emit_xmm_tmp_rest(fr, t0, 5, tmp0, s3)
    }
}

/// Register-resident 16-byte `v.broadcast` for i8, i32, i64, f32, and f64 using baseline SSE2 instructions.
pub fn xa_be_x64_v_fast_broadcast_16(ety: Val, src_op: Val, dx: Val, loc_map: Val, vmap: Val, fr: Val, st: Val) -> Val {
    let tag = xa_air_v_op_tag(src_op);
    if (ety == "i8") {
        let sg = xa_be_x64_sel_op_gpr(src_op, loc_map, vmap, fr);
        if (sg < 0) {
            None
        } else {
            let __th_1 = st;
            let __th_2 = xa_be_x64_emit(vec![1, 11, sg], __th_1);
            let __th_3 = xa_be_x64_emit(vec![31, 11, 255], __th_2);
            let __th_4 = xa_be_x64_emit(vec![77, 11, 11, 16843009], __th_3);
            let __th_5 = xa_be_x64_emit(vec![79, dx, 11], __th_4);
            xa_be_x64_emit(vec![155, dx, dx, 0], __th_5)
        }
    } else if ((ety == "i32") || (ety == "i64")) {
        let sg = xa_be_x64_sel_op_gpr(src_op, loc_map, vmap, fr);
        let shuf = (if (ety == "i32") { 0 } else { 68 });
        if (sg >= 0) {
            let __th_1 = st;
            let __th_2 = xa_be_x64_emit(vec![79, dx, sg], __th_1);
            xa_be_x64_emit(vec![155, dx, dx, shuf], __th_2)
        } else if (al_eq(tag, sym("var")) || al_eq(tag, sym("imm-i"))) {
            let __th_1 = st;
            let __th_2 = xa_be_x64_load_op_gpr(src_op, 11, loc_map, vmap, fr, None, None, __th_1);
            let __th_3 = xa_be_x64_emit(vec![79, dx, 11], __th_2);
            xa_be_x64_emit(vec![155, dx, dx, shuf], __th_3)
        } else {
            None
        }
    } else if (ety == "f64") {
        let sx = xa_be_x64_v_op_xid(src_op, loc_map, vmap, fr);
        if (sx >= 0) {
            if (sx == dx) {
                xa_be_x64_emit(vec![101, dx, dx], st)
            } else {
                let __th_1 = st;
                let __th_2 = xa_be_x64_emit(vec![152, dx, sx], __th_1);
                xa_be_x64_emit(vec![101, dx, dx], __th_2)
            }
        } else if al_eq(tag, sym("var")) {
            let __th_1 = st;
            let __th_2 = xa_be_x64_load_op_xmm(src_op, dx, loc_map, vmap, fr, None, __th_1);
            xa_be_x64_emit(vec![101, dx, dx], __th_2)
        } else {
            None
        }
    } else if (ety == "f32") {
        let sx = xa_be_x64_v_op_xid(src_op, loc_map, vmap, fr);
        if (sx >= 0) {
            xa_be_x64_emit(vec![155, dx, sx, 0], st)
        } else if al_eq(tag, sym("var")) {
            let __th_1 = st;
            let __th_2 = xa_be_x64_load_op_xmm_typed(src_op, "f32", dx, loc_map, vmap, fr, None, __th_1);
            xa_be_x64_emit(vec![155, dx, dx, 0], __th_2)
        } else {
            None
        }
    } else {
        None
    }
}

/// Scalar lane emulation step for `v.min`/`v.max` on integer lanes (`rax`, `r11`) when a vector is spilled, 64-bit or
/// narrower than 16 bytes: i8 / i16 / i32 lanes arrive zero-extended, so both are sign-extended first and the compare
/// is signed like NEON `smin`/`smax`, wasm `min_s`/`max_s` and alien-air-eval.
pub fn xa_be_x64_simd_int_minmax(opstr: Val, ety: Val, st: Val) -> Val {
    let w = (if (ety == "i8") { 8 } else { (if (ety == "i16") { 16 } else { (if (ety == "i32") { 32 } else { 0 }) }) });
    let s0 = if (w > 0) {
        {
            let __th_1 = st;
            let __th_2 = xa_be_x64_emit(vec![145, w, 0, 0], __th_1);
            xa_be_x64_emit(vec![145, w, 11, 11], __th_2)
        }
    } else {
        st
    };
    let cc = (if (opstr == "v.min") { "g" } else { "l" });
    let __th_1 = s0;
    let __th_2 = xa_be_x64_emit(vec![22, 0, 11], __th_1);
    xa_be_x64_emit(vec![76, cc, 0, 11], __th_2)
}

/// SSE opcode of one emulated f32 (`addss`, `mulss`, or packed `subps`/`minps`/`maxps`, exact on a `movss`-loaded lane
/// whose upper lanes are zero) or f64 (`addsd`/`subsd`/`mulsd`/`minsd`/`maxsd`) lane of `v.add`/`v.sub`/`v.mul`/
/// `v.min`/`v.max`, or nil.
pub fn xa_be_x64_simd_flt_lane_opc(opstr: Val, ety: Val) -> Val {
    let k = (if (opstr == "v.add") { 0 } else { (if (opstr == "v.sub") { 1 } else { (if (opstr == "v.mul") { 2 } else { (if (opstr == "v.min") { 3 } else { (if (opstr == "v.max") { 4 } else { -1 }) }) }) }) });
    if (k < 0) {
        None
    } else if (ety == "f32") {
        nth(k, vec![118, 198, 119, 200, 202])
    } else if (ety == "f64") {
        nth(k, vec![86, 87, 88, 184, 185])
    } else {
        None
    }
}

/// One emulated f32/f64 lane `a op b` (opcode `opc`, operand order kept so NaN payloads and min/max selection match the
/// native packed op): loads lane a at [rbp + d-a] into `tx` and lane b at [rbp + d-b] into `t2`, stores the result to d-a.
pub fn xa_be_x64_simd_flt_lane_binop(opc: Val, ety: Val, d_a: Val, d_b: Val, tx: Val, t2: Val, st: Val) -> Val {
    let f32_p = (ety == "f32");
    let __th_1 = st;
    let __th_2 = xa_be_x64_emit(vec![(if al_truthy(&(f32_p)) { 114 } else { 95 }), tx, 5, d_a], __th_1);
    let __th_3 = xa_be_x64_emit(vec![(if al_truthy(&(f32_p)) { 114 } else { 95 }), t2, 5, d_b], __th_2);
    let __th_4 = xa_be_x64_emit(vec![opc, tx, t2], __th_3);
    xa_be_x64_emit(vec![(if al_truthy(&(f32_p)) { 115 } else { 96 }), 5, d_a, tx], __th_4)
}

/// Zero-alloc pre-check: true iff `insts[i..n)` contains any `v.load` or `v.store` instruction.
// local
fn xa_be_x64_vsf_insts_vmem_p(insts: Vec<Val>, i: i64, n: i64) -> bool {
    if (i >= n) {
        None
    } else {
        let op0 = xa_air_inst_op(al_vec_ref(insts, i));
        let op = (if stringp(op0) { op0 } else { op0.to_string() });
        if ((op.len() >= 6) && (al_at(op, 0) == 118) && ((op == "v.load") || (op == "v.store"))) {
            true
        } else {
            xa_be_x64_vsf_insts_vmem_p(insts, al_wrap((i + 1)), n)
        }
    }
}

/// Zero-alloc pre-check across `blocks[b..nb)`: skips use-count map and pick passes on non-SIMD functions.
// local
fn xa_be_x64_vsf_has_vmem_p(blocks: Vec<Val>, b: i64, nb: i64) -> bool {
    if (b >= nb) {
        None
    } else if al_truthy(&({
        let is = xa_air_blk_insts(al_vec_ref(blocks, b));
        xa_be_x64_vsf_insts_vmem_p(is, 0, is.len())
    })) {
        true
    } else {
        xa_be_x64_vsf_has_vmem_p(blocks, al_wrap((b + 1)), nb)
    }
}

/// Fold every `o = l.add x (i c)` (either operand order) or `o = l.sub x (i c)`, with o and x i64, into the v.load /
/// v.store ops that take o as their byte offset when those are all of o's uses and sit in o's block: each then reads
/// `[base + x + c]` (operands `base x (i c)`, a store's value before the tail; xa-be-x64-v-mem-addr) and o's add is
/// gone. x is a raw word, never a GC root, and its live range only grows over o's, which disappears, so register
/// pressure never rises. Runs right before MIR construction; the rebuilt value table keeps later def positions exact.
pub fn xa_be_x64_vsib_fold_fn(fn_: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = xa_air_v_nblks(blocks);
    if ((nb == 0) || (!(al_truthy(&(xa_be_x64_vsf_has_vmem_p(blocks, 0, nb)))))) {
        fn_
    } else {
        let nbs = xa_be_x64_vsf_blks(blocks, 0, nb, xa_air_fn_valtbl(fn_), xa_be_x64_count_fn_uses(blocks, nb, None, 0), None, None);
        if nbs.is_none() {
            fn_
        } else {
            xa_air_opt_rebuild_fn_bi(fn_, nbs, xa_air_fn_blkidx(fn_))
        }
    }
}

/// Blocks `blocks[b..)` with their vector addresses folded onto `acc`; nil when no block changed.
pub fn xa_be_x64_vsf_blks(blocks: Val, b: Val, nb: Val, valtbl: Val, ucm: Val, acc: Val, chg: Val) -> Val {
    if (b >= nb) {
        if al_truthy(&(chg)) {
            xa_air_list_to_vec(reverse(acc))
        } else {
            None
        }
    } else {
        let blk = xa_air_v_blk_at(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let n = xa_air_v_ninsts(insts);
        let fm = xa_be_x64_vsf_pick(insts, 0, n, valtbl, ucm, HashMap::new(), HashMap::new());
        let ni = if (fm.len() == 0) {
            None
        } else {
            xa_air_list_to_vec(xa_be_x64_vsf_insts(insts, 0, n, fm, None))
        };
        xa_be_x64_vsf_blks(blocks, al_wrap((b + 1)), nb, valtbl, ucm, cons(
            if ni.is_none() {
                blk
            } else {
                xa_air_mk_blk(
                    xa_air_blk_id(blk),
                    xa_air_blk_name(blk),
                    xa_air_blk_params(blk),
                    ni,
                    xa_air_blk_term(blk),
                    xa_air_blk_attrs(blk)
                )
            },
            acc
        ), (if al_truthy(&(chg)) { chg } else { (!ni.is_none()) }))
    }
}

/// Fold candidate of `ins` as `(o x . c)`: `o = l.add x (i c)` (either order) or `o = l.sub x (i c)` (c negated)
/// with o and x i64 and c within i32; nil for anything else.
pub fn xa_be_x64_vsf_cand(ins: Val, valtbl: Val) -> Val {
    let op = xa_air_inst_op(ins).to_string();
    let dsts = xa_air_inst_dsts(ins);
    let a = xa_air_inst_args(ins);
    if (!(((op == "l.add") || (op == "l.sub")) &&
        pairp(dsts) &&
        tail(dsts).is_none() &&
        (xa_air_v_dst_type(head(dsts)).to_string() == "i64") &&
        pairp(a) &&
        pairp(tail(a)) &&
        tail(tail(a)).is_none())) {
        None
    } else {
        let swap = ((op == "l.add") && al_eq(xa_air_v_op_tag(head(a)), sym("imm-i")));
        let xo = (if al_truthy(&(swap)) { nth(1, a) } else { head(a) });
        let co = (if al_truthy(&(swap)) { head(a) } else { nth(1, a) });
        let c = (if al_eq(xa_air_v_op_tag(co), sym("imm-i")) { xa_air_v_op_arg1(co) } else { None });
        let d = (if (!numberp(c)) { None } else { (if (op == "l.sub") { (0 - c) } else { c }) });
        if ((!d.is_none()) &&
            al_eq(xa_air_v_op_tag(xo), sym("var")) &&
            al_truthy(&(xa_be_x64_i32_fits(d))) &&
            ((xa_air_v_val_type(xa_air_v_op_arg1(xo), valtbl)).to_string() == "i64")) {
            cons(xa_air_v_dst_name(head(dsts)), cons(xa_air_v_op_arg1(xo), d))
        } else {
            None
        }
    }
}

/// The offset variable of a v.load `((type T)) base off` or v.store `((type T)) base off val` with no folded
/// displacement yet, or nil.
pub fn xa_be_x64_vsf_off_var(ins: Val) -> Val {
    let op = xa_air_inst_op(ins).to_string();
    let a = xa_air_inst_args(ins);
    let rem = (if (pairp(a) && al_eq(xa_air_v_op_tag(head(a)), sym("imm-type"))) { tail(a) } else { a });
    let k = (if (op == "v.load") { 2 } else { (if (op == "v.store") { 3 } else { 0 }) });
    if ((k > 0) && (xa_list_len(rem) == k) && al_eq(xa_air_v_op_tag(nth(1, rem)), sym("var"))) {
        xa_air_v_op_arg1(nth(1, rem))
    } else {
        None
    }
}

/// Scan insts[i..n) collecting fold candidates `cm` (o -> (x . c)) and their vector-offset use counts `km`, then keep
/// the candidates (map o -> (x . c)) whose every use (function-wide count `ucm`) is such an offset in this block.
pub fn xa_be_x64_vsf_pick(insts: Val, i: Val, n: Val, valtbl: Val, ucm: Val, cm: Val, km: Val) -> Val {
    if (i >= n) {
        xa_be_x64_vsf_keep(map_keys(cm), cm, km, ucm, HashMap::new())
    } else {
        let ins = xa_air_v_inst_at(insts, i);
        let cd = xa_be_x64_vsf_cand(ins, valtbl);
        let ov = xa_be_x64_vsf_off_var(ins);
        xa_be_x64_vsf_pick(insts, al_wrap((i + 1)), n, valtbl, ucm, (if cd.is_none() { cm } else { map_put(cm, head(cd), tail(cd)) }), if ((!ov.is_none()) && cm.contains_key(ov)) {
            map_put(km, ov, al_wrap((1 + (if km.contains_key(ov) { km.get(ov) } else { 0 }))))
        } else {
            km
        })
    }
}

/// The candidates of `ks` whose vector-offset use count in `km` equals their whole use count in `ucm`.
pub fn xa_be_x64_vsf_keep(ks: Val, cm: Val, km: Val, ucm: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else if (km.contains_key(head(ks)) && (km.get(head(ks)) == xa_be_x64_use_cnt(ucm, head(ks)))) {
        xa_be_x64_vsf_keep(tail(ks), cm, km, ucm, map_put(acc, head(ks), cm.get(head(ks))))
    } else {
        xa_be_x64_vsf_keep(tail(ks), cm, km, ucm, acc)
    }
}

/// insts[i..n) as a list with the folded offsets `fm` applied: their defs dropped, each vector use rewritten to
/// `base x ... (i c)`.
pub fn xa_be_x64_vsf_insts(insts: Val, i: Val, n: Val, fm: Val, acc: Val) -> Val {
    if (i >= n) {
        reverse(acc)
    } else {
        let ins = xa_air_v_inst_at(insts, i);
        let ds = xa_air_inst_dsts(ins);
        let ov = xa_be_x64_vsf_off_var(ins);
        if (pairp(ds) && tail(ds).is_none() && fm.contains_key(xa_air_v_dst_name(head(ds)))) {
            xa_be_x64_vsf_insts(insts, al_wrap((i + 1)), n, fm, acc)
        } else if ((!ov.is_none()) && fm.contains_key(ov)) {
            let xc = fm.get(ov);
            let a = xa_air_inst_args(ins);
            let ty_p = al_eq(xa_air_v_op_tag(head(a)), sym("imm-type"));
            let rem = (if al_truthy(&(ty_p)) { tail(a) } else { a });
            let nrem = cons(
                head(rem),
                cons(vec![sym("var"), head(xc)], append(tail(tail(rem)), vec![vec![sym("imm-i"), tail(xc)]]))
            );
            xa_be_x64_vsf_insts(insts, al_wrap((i + 1)), n, fm, cons(
                xa_air_mk_inst(
                    ds,
                    xa_air_inst_op(ins),
                    (if al_truthy(&(ty_p)) { cons(head(a), nrem) } else { nrem }),
                    xa_air_inst_facts(ins),
                    xa_air_inst_src(ins),
                    xa_air_inst_attrs(ins)
                ),
                acc
            ))
        } else {
            xa_be_x64_vsf_insts(insts, al_wrap((i + 1)), n, fm, cons(ins, acc))
        }
    }
}

/// Maximum Tier-2 outgoing slot count across all instructions of block `insts` from `i` to `n`.
pub fn xa_be_x64_tier2_max_insts(insts: Val, i: Val, n: Val, tgt: Val, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let m = if ((op == "call") || (op == "call.u")) {
            xa_air_int_tier2_count(xa_air_int_call_layout(ins, tgt))
        } else {
            0
        };
        xa_be_x64_tier2_max_insts(insts, al_wrap((i + 1)), n, tgt, (if (m > acc) { m } else { acc }))
    }
}

/// Maximum Tier-2 outgoing slot count across all blocks of `blks` from `b` to `nb`.
pub fn xa_be_x64_tier2_max_blks(blks: Val, b: Val, nb: Val, tgt: Val, acc: Val) -> Val {
    if (b >= nb) {
        acc
    } else {
        let insts = xa_air_blk_insts(al_vec_ref(blks, b));
        let acc1 = xa_be_x64_tier2_max_insts(insts, 0, insts.len(), tgt, acc);
        xa_be_x64_tier2_max_blks(blks, al_wrap((b + 1)), nb, tgt, acc1)
    }
}

/// Bytes of the outgoing Tier-2 argument area reserved at the bottom of the frame of AIR function `x` under `tgt`.
pub fn xa_be_x64_tier2_out_bytes_tgt(x: Val, tgt: Val) -> Val {
    if ((!(pairp(x) && al_eq(head(x), sym("air-fn")))) || al_truthy(&(xa_air_int_win64_p(tgt)))) {
        0
    } else {
        let blks = xa_air_fn_blocks(x);
        xa_air_int_tier2_bytes(xa_be_x64_tier2_max_blks(blks, 0, blks.len(), tgt, 0))
    }
}

/// Bytes of the outgoing Tier-2 argument area reserved at the bottom of the frame of AIR function `x`: the 16-byte
/// rounded maximum over its Tier-2 call sites, stored in the frame record (`fr-tier2-out-bytes`).
pub fn xa_be_x64_tier2_out_bytes(x: Val) -> Val {
    if (pairp(x) &&
        al_eq(head(x), sym("air-fn")) &&
        al_truthy(&(xa_air_w13b_ends_with_p(xa_air_fn_name(x), "_rmv6")))) {
        0
    } else {
        xa_be_x64_tier2_out_bytes_tgt(x, xa_air_ra_target_x64())
    }
}

/// True when x86-64 MIR list `xs` loads any incoming Tier-2 parameter from `[rbp + disp]` (`disp >= 16`).
pub fn xa_be_x64_ir_has_tier2_in_p(xs: Val) -> Val {
    if xs.is_none() {
        None
    } else {
        let ins = head(xs);
        let op = (if pairp(ins) { head(ins) } else { -1 });
        if (((op == 2) || (op == 95)) &&
            pairp(tail(ins)) &&
            pairp(tail(tail(ins))) &&
            pairp(tail(tail(tail(ins)))) &&
            (nth(2, ins) == 5) &&
            (nth(3, ins) >= 16)) {
            true
        } else {
            xa_be_x64_ir_has_tier2_in_p(tail(xs))
        }
    }
}

/// True when `x` (an AIR function or its MIR list) has incoming Tier-2 parameters under `tgt` and must stay framed.
pub fn xa_be_x64_tier2_in_p_tgt(x: Val, tgt: Val) -> Val {
    if (pairp(x) && al_eq(head(x), sym("air-fn"))) {
        (
            (!al_truthy(&(xa_air_int_win64_p(tgt)))) &&
            (xa_air_int_tier2_count(xa_air_int_fn_layout(x, tgt)) > 0)
        )
    } else if pairp(x) {
        xa_be_x64_ir_has_tier2_in_p(x)
    } else {
        None
    }
}

/// True when `x` (an AIR function or its MIR list) has incoming Tier-2 parameters and so must stay framed.
pub fn xa_be_x64_tier2_in_p(x: Val) -> Val {
    if (pairp(x) &&
        al_eq(head(x), sym("air-fn")) &&
        al_truthy(&(xa_air_w13b_ends_with_p(xa_air_fn_name(x), "_rmv6")))) {
        None
    } else {
        xa_be_x64_tier2_in_p_tgt(x, xa_air_ra_target_x64())
    }
}

/// Split entry parameters under a `raw-f64-v2` layout `lay` into `(reg-pairs extras has-extra-p t2-loads)`.
pub fn xa_be_x64_entry_split_v2(params: Val, pos: Val, lay: Val, loc_map: Val, vmap: Val, live_m: Val, target: Val, reg_pairs: Val, extras: Val, t2_loads: Val, has_ex: Val) -> Val {
    if params.is_none() {
        vec![reverse(reg_pairs), reverse(extras), has_ex, reverse(t2_loads)]
    } else {
        let p = head(params);
        let pname = xa_air_v_param_name(p);
        let vid0 = xa_air_ra_vmap_get(vmap, pname);
        let vid = (if vid0.is_none() { -1 } else { vid0 });
        let live_p = (if (vid >= 0) { xa_be_x64_live_vid_p(live_m, vid) } else { None });
        let loc = (if al_truthy(&(live_p)) { loc_map.get(vid) } else { None });
        let slot = xa_air_int_arg_slot(lay, pos);
        let kind = head(slot);
        let targs = xa_air_ra_tgt_args(target);
        if al_eq(kind, sym("gpr")) {
            xa_be_x64_entry_split_v2(tail(params), al_wrap((pos + 1)), lay, loc_map, vmap, live_m, target, (if loc.is_none() { reg_pairs } else { cons(cons(loc, nth(nth(1, slot), targs)), reg_pairs) }), extras, t2_loads, has_ex)
        } else if al_eq(kind, sym("fp")) {
            xa_be_x64_entry_split_v2(tail(params), al_wrap((pos + 1)), lay, loc_map, vmap, live_m, target, (if loc.is_none() { reg_pairs } else { cons(cons(loc, nth(1, slot)), reg_pairs) }), extras, t2_loads, has_ex)
        } else if al_eq(kind, sym("tier2")) {
            xa_be_x64_entry_split_v2(tail(params), al_wrap((pos + 1)), lay, loc_map, vmap, live_m, target, reg_pairs, extras, (if loc.is_none() { t2_loads } else { cons(cons(nth(1, slot), loc), t2_loads) }), has_ex)
        } else if al_eq(kind, sym("extra")) {
            xa_be_x64_entry_split_v2(tail(params), al_wrap((pos + 1)), lay, loc_map, vmap, live_m, target, reg_pairs, (if loc.is_none() { extras } else { cons(vec![nth(1, slot), nth(2, slot), loc], extras) }), t2_loads, true)
        } else {
            xa_be_x64_entry_split_v2(tail(params), al_wrap((pos + 1)), lay, loc_map, vmap, live_m, target, reg_pairs, extras, t2_loads, has_ex)
        }
    }
}

/// Emit loads for incoming Tier-2 stack parameters from `[rbp + 16 + 8*j]` into their RA locations.
pub fn xa_be_x64_load_tier2_params(t2_loads: Val, fr: Val, st: Val) -> Val {
    if t2_loads.is_none() {
        st
    } else {
        let it = head(t2_loads);
        let j = head(it);
        let xloc = xa_be_x64_resolve_loc(tail(it), fr);
        let disp = al_wrap((16 + al_wrap((8 * j))));
        let st1 = (if al_eq(head(xloc), sym("xmm")) { xa_be_x64_emit(vec![95, tail(xloc), 5, disp], st) } else { (if al_eq(head(xloc), sym("gpr")) { xa_be_x64_emit(vec![2, tail(xloc), 5, disp], st) } else { {
            let __th_1 = st;
            let __th_2 = xa_be_x64_emit(vec![2, 11, 5, disp], __th_1);
            xa_be_x64_store_gpr(xloc, 11, __th_2)
        } }) });
        xa_be_x64_load_tier2_params(tail(t2_loads), fr, st1)
    }
}

/// Emit entry parameter copies for a `raw-f64-v2` function (Tier-1 XMM8..14 + Tier-2 `[rbp + 16 + 8*j]`).
pub fn xa_be_x64_emit_entry_params_v2(air_fn: Val, ra_res: Val, loc_map: Val, vmap: Val, fr: Val, target: Val, clo_self_vids: Val, st: Val) -> Val {
    let params = xa_air_fn_params(air_fn);
    let live_m = xa_be_x64_fr_live_m(fr);
    let lay = xa_air_int_fn_layout(air_fn, target);
    let sp = xa_be_x64_entry_split_v2(params, 0, lay, loc_map, vmap, live_m, target, None, None, None, None);
    let clo_pairs = xa_be_x64_clo_self_pairs(clo_self_vids, loc_map, live_m, None);
    let reg_pairs = xa_append_fast(nth(0, sp), clo_pairs);
    let extras = nth(1, sp);
    let has_extra_p = nth(2, sp);
    let t2_loads = nth(3, sp);
    let movs = (if reg_pairs.is_none() { None } else { xa_be_x64_resolve_parcopy_fr(reg_pairs, fr) });
    if (pairp(movs) && al_eq(head(movs), sym("err"))) {
        panic!("{}", concat("Entry v2 parcopy error: ", nth(1, movs)));
    } else {
        let __th_1 = st;
        let __th_2 = xa_be_x64_emit_parcopy_movs(movs, fr, __th_1);
        let __th_3 = xa_be_x64_load_extra_params(has_extra_p, extras, fr, __th_2);
        xa_be_x64_load_tier2_params(t2_loads, fr, __th_3)
    }
}

/// Split call arguments `args` under layout `lay` into `(reg-pairs imm-regs extras n-extra-qwords t2-stores)`.
pub fn xa_be_x64_split_call_args_lay(args: Val, pos: Val, lay: Val, vmap: Val, loc_map: Val, target: Val, reg_pairs: Val, imm_regs: Val, extras: Val, max_e: Val, t2_stores: Val) -> Val {
    if args.is_none() {
        vec![reverse(reg_pairs), reverse(imm_regs), reverse(extras), max_e, reverse(t2_stores)]
    } else {
        let op = head(args);
        let tag = xa_air_v_op_tag(op);
        let slot = xa_air_int_arg_slot(lay, pos);
        let kind = head(slot);
        let targs = xa_air_ra_tgt_args(target);
        if (al_eq(kind, sym("gpr")) || al_eq(kind, sym("fp"))) {
            let dst_reg = (if al_eq(kind, sym("gpr")) { nth(nth(1, slot), targs) } else { nth(1, slot) });
            if al_eq(tag, sym("var")) {
                let loc = loc_map.get(xa_air_ra_vmap_get(vmap, xa_air_v_op_arg1(op)));
                xa_be_x64_split_call_args_lay(tail(args), al_wrap((pos + 1)), lay, vmap, loc_map, target, cons(cons(dst_reg, loc), reg_pairs), imm_regs, extras, max_e, t2_stores)
            } else {
                xa_be_x64_split_call_args_lay(tail(args), al_wrap((pos + 1)), lay, vmap, loc_map, target, reg_pairs, cons(cons(dst_reg, op), imm_regs), extras, max_e, t2_stores)
            }
        } else if al_eq(kind, sym("tier2")) {
            xa_be_x64_split_call_args_lay(tail(args), al_wrap((pos + 1)), lay, vmap, loc_map, target, reg_pairs, imm_regs, extras, max_e, cons(cons(nth(1, slot), op), t2_stores))
        } else if al_eq(kind, sym("extra")) {
            let ei = nth(1, slot);
            let rk = nth(2, slot);
            let ne = al_wrap((ei + (if al_eq(rk, sym("simd")) { 2 } else { 1 })));
            xa_be_x64_split_call_args_lay(tail(args), al_wrap((pos + 1)), lay, vmap, loc_map, target, reg_pairs, imm_regs, cons(vec![ei, rk, op], extras), (if (ne > max_e) { ne } else { max_e }), t2_stores)
        } else {
            xa_be_x64_split_call_args_lay(tail(args), al_wrap((pos + 1)), lay, vmap, loc_map, target, reg_pairs, imm_regs, extras, max_e, t2_stores)
        }
    }
}

/// Store Tier-2 call arguments into `[rsp + 8*j]` using only scratch `r11` (before Tier-1/ABI register parcopy).
pub fn xa_be_x64_store_tier2_args(t2_stores: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    if t2_stores.is_none() {
        st
    } else {
        let it = head(t2_stores);
        let j = head(it);
        let op = tail(it);
        let disp = al_wrap((8 * j));
        let var_p = al_eq(xa_air_v_op_tag(op), sym("var"));
        let xloc = if al_truthy(&(var_p)) {
            xa_be_x64_vreg_loc(xa_air_v_op_arg1(op), loc_map, vmap, fr)
        } else {
            None
        };
        let st1 = (if (al_truthy(&(var_p)) && al_eq(head(xloc), sym("xmm"))) { xa_be_x64_emit(vec![96, 4, disp, tail(xloc)], st) } else { (if (al_truthy(&(var_p)) && al_eq(head(xloc), sym("mem"))) { {
            let __th_1 = st;
            let __th_2 = xa_be_x64_emit(vec![2, 11, 5, tail(xloc)], __th_1);
            xa_be_x64_emit(vec![3, 4, disp, 11], __th_2)
        } } else { (if (al_truthy(&(var_p)) && al_eq(head(xloc), sym("gpr"))) { xa_be_x64_emit(vec![3, 4, disp, tail(xloc)], st) } else { {
            let __th_1 = st;
            let __th_2 = xa_be_x64_load_op_gpr(op, 11, loc_map, vmap, fr, None, data_map, __th_1);
            xa_be_x64_emit(vec![3, 4, disp, 11], __th_2)
        } }) }) });
        xa_be_x64_store_tier2_args(tail(t2_stores), loc_map, vmap, fr, data_map, st1)
    }
}

/// Set up arguments for a direct call or tailcall carrying `(attr abi ...)`: extras -> Tier-2 `[rsp+8j]` -> parcopy.
pub fn xa_be_x64_emit_abi_args_setup(ins: Val, args: Val, extra_pairs: Val, valtbl: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, td: Val, is_tail_p: Val, st: Val) -> Val {
    let target = xa_air_ra_target_for_x64_td(td);
    let lay = xa_air_int_call_layout(ins, target);
    if lay.is_none() {
        xa_be_x64_emit_fixed_args_setup(args, extra_pairs, valtbl, loc_map, vmap, fr, data_map, st)
    } else {
        let _chk = if (al_truthy(&(is_tail_p)) && (xa_air_int_tier2_count(lay) > 0)) {
            panic!("{}", "x64 Tier-2 tailcall is forbidden (must demote)")
        } else {
            None
        };
        let sp = xa_be_x64_split_call_args_lay(args, 0, lay, vmap, loc_map, target, None, None, None, 0, None);
        let reg_pairs = xa_append_fast(nth(0, sp), extra_pairs);
        let imm_regs = nth(1, sp);
        let extras = nth(2, sp);
        let n_qwords = nth(3, sp);
        let t2_stores = nth(4, sp);
        let st1 = {
            let __th_1 = st;
            let __th_2 = xa_be_x64_store_extra_call_args(extras, n_qwords, loc_map, vmap, fr, data_map, __th_1);
            xa_be_x64_store_tier2_args(t2_stores, loc_map, vmap, fr, data_map, __th_2)
        };
        let movs = (if reg_pairs.is_none() { None } else { xa_be_x64_resolve_parcopy_fr(reg_pairs, fr) });
        if (pairp(movs) && al_eq(head(movs), sym("err"))) {
            panic!("{}", concat("ABI call parcopy error: ", nth(1, movs)));
        } else {
            let __th_1 = st1;
            let __th_2 = xa_be_x64_emit_parcopy_movs(movs, fr, __th_1);
            xa_be_x64_load_imm_call_args(imm_regs, loc_map, vmap, fr, data_map, __th_2)
        }
    }
}

/// Receive `raw-mv` call results directly from `xmm0..xmm7` and `rax/rdx/rcx/r8` via parallel copies (zero TC access,
/// zero `mv-roots`, zero `gs:[224]` clear).
pub fn xa_be_x64_emit_recv_raw_mv(dsts: Val, loc_map: Val, vmap: Val, fr: Val, st: Val) -> Val {
    let sp = xa_be_x64_split_recv_dsts(dsts, loc_map, vmap, fr, 0, None, None, None, None);
    let gpr_ra = nth(0, sp);
    let gpr_live = nth(2, sp);
    let fp_pairs = nth(3, sp);
    let fp_movs = (if fp_pairs.is_none() { None } else { xa_be_x64_resolve_parcopy_fr(fp_pairs, fr) });
    let st1 = if (pairp(fp_movs) && al_eq(head(fp_movs), sym("err"))) {
        panic!("{}", concat("raw-mv recv FP parcopy error: ", nth(1, fp_movs)))
    } else {
        xa_be_x64_emit_parcopy_movs(fp_movs, fr, st)
    };
    let pairs = xa_be_x64_mv_build_parcopy_123(gpr_ra, gpr_live, 0, None);
    let movs = (if pairs.is_none() { None } else { xa_air_ra_resolve_parcopy(pairs, "r11") });
    if (pairp(movs) && al_eq(head(movs), sym("err"))) {
        panic!("{}", concat("raw-mv recv GPR parcopy error: ", nth(1, movs)));
    } else {
        xa_be_x64_emit_parcopy_movs(movs, fr, st1)
    }
}

/// Lower a direct `call` / `call.u` instruction carrying `(attr abi ...)` (`raw-f64-v2` and/or `raw-mv`).
pub fn xa_be_x64_lower_abi_call(ins: Val, ctx: Val, st: Val, args: Val, dsts: Val, data_map: Val, loc_map: Val, vmap: Val, fr: Val, valtbl: Val) -> Val {
    let rdsts = xa_be_x64_mv_live_dsts(dsts, ctx[8]);
    let cname = xa_air_v_callee_name(args);
    let flbl = xa_be_x64_fn_lbl(cname, ctx[0]);
    let td = (if (ctx.len() > 13) { ctx[13] } else { None });
    let rmv_p = xa_air_int_call_raw_mv_p(ins);
    let exact_p = (
        (!al_truthy(&(rmv_p))) &&
        (
            (xa_list_len(rdsts) > 1) &&
            (!((xa_air_v_get_attr(xa_air_inst_attrs(ins), "mv-exact")).is_none()))
        )
    );
    let st0 = if ((xa_list_len(rdsts) > 1) && (!al_truthy(&(rmv_p))) && (!al_truthy(&(exact_p)))) {
        xa_be_x64_emit(vec![150, 224, 0], st)
    } else {
        st
    };
    let st1 = {
        let __th_1 = st0;
        let __th_2 = xa_be_x64_emit_abi_args_setup(ins, tail(args), None, valtbl, loc_map, vmap, fr, data_map, td, None, __th_1);
        xa_be_x64_emit(vec![9, flbl], __th_2)
    };
    if al_truthy(&(rmv_p)) {
        xa_be_x64_emit_recv_raw_mv(rdsts, loc_map, vmap, fr, st1)
    } else if al_truthy(&(exact_p)) {
        xa_be_x64_emit_recv_exact(rdsts, loc_map, vmap, fr, st1)
    } else {
        xa_be_x64_mv_post_clear(dsts, rdsts, xa_be_x64_emit_recv_results(rdsts, loc_map, vmap, fr, st1))
    }
}

/// Win64-aware FP return register ceiling for `raw-mv`: 6 on Win64 (`xmm0..xmm5`), 8 on SysV/Android.
pub fn xa_be_x64_raw_mv_fp_limit(win64_p: Val) -> Val {
    if al_truthy(&(win64_p)) {
        6
    } else {
        8
    }
}

/// Root symbol of x86-64 MIR dumps: versioned `-v2` with mandatory `(ev 1 (air-fn ...) (tier2-v1 ...))` evidence.
pub fn xa_be_x64_mir_dump_root() -> Val {
    "xa-air-mir-dump-v2"
}

/// Format a list of strings/symbols separated by spaces.
pub fn xa_be_x64_t2_join(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else {
        xa_be_x64_t2_join(tail(xs), (if (acc == "") { head(xs) } else { concat(acc, concat(" ", head(xs))) }))
    }
}

/// Format `(POS REP CLASS LOC)` entries of layout `lay` for parameter reps `preps`.
pub fn xa_be_x64_t2_fmt_layout(preps: Val, lay: Val, pos: Val, acc: Val) -> Val {
    if preps.is_none() {
        xa_be_x64_t2_join(reverse(acc), "")
    } else {
        let slot = xa_air_int_arg_slot(lay, pos);
        let cls = head(slot).to_string();
        let loc = (if al_eq(head(slot), sym("extra")) { concat("(", concat((nth(1, slot)).to_string(), concat(" ", concat((nth(2, slot)).to_string(), ")")))) } else { (if pairp(tail(slot)) { (nth(1, slot)).to_string() } else { "nil" }) });
        let item = concat("(", concat(pos.to_string(), concat(" ", concat(head(preps).to_string(), concat(" ", concat(cls, concat(" ", concat(loc, ")"))))))));
        xa_be_x64_t2_fmt_layout(tail(preps), lay, al_wrap((pos + 1)), cons(item, acc))
    }
}

/// Scan x86-64 MIR `ninsts` before the first call for `[rbp + 16 + 8*j]` Tier-2 entry loads: `(start end (j idx) ...)`.
pub fn xa_be_x64_t2_scan_entry(xs: Val, idx: Val, start: Val, end: Val, acc: Val) -> Val {
    if xs.is_none() {
        vec![start, end, reverse(acc)]
    } else {
        let ins = head(xs);
        let op = (if pairp(ins) { head(ins) } else { -1 });
        if ((op == 9) || (op == 59)) {
            vec![start, end, reverse(acc)]
        } else if (((op == 2) || (op == 95)) &&
            pairp(tail(tail(tail(ins)))) &&
            (nth(2, ins) == 5) &&
            (nth(3, ins) >= 16) &&
            (al_mod(al_wrap((nth(3, ins) - 16)), 8) == 0)) {
            let j = al_wrap(al_div(al_wrap((nth(3, ins) - 16)), 8));
            xa_be_x64_t2_scan_entry(tail(xs), al_wrap((idx + 1)), (if (start < 0) { idx } else { start }), al_wrap((idx + 1)), cons(vec![j, idx, nth(1, ins)], acc))
        } else {
            xa_be_x64_t2_scan_entry(tail(xs), al_wrap((idx + 1)), start, end, acc)
        }
    }
}

/// Scan x86-64 MIR `ninsts` for Tier-2 call sites: `(call-idx callee (j store-idx) ...)`.
pub fn xa_be_x64_t2_scan_calls(xs: Val, idx: Val, cur_stores: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let ins = head(xs);
        let op = (if pairp(ins) { head(ins) } else { -1 });
        if (((op == 3) || (op == 96)) &&
            pairp(tail(tail(ins))) &&
            (nth(1, ins) == 4) &&
            (nth(2, ins) >= 0) &&
            (al_mod(nth(2, ins), 8) == 0)) {
            let j = al_wrap(al_div(nth(2, ins), 8));
            xa_be_x64_t2_scan_calls(tail(xs), al_wrap((idx + 1)), cons(cons(j, idx), cur_stores), acc)
        } else if ((op == 9) && pairp(tail(ins))) {
            xa_be_x64_t2_scan_calls(tail(xs), al_wrap((idx + 1)), None, if cur_stores.is_none() {
                acc
            } else {
                cons(vec![idx, (nth(1, ins)).to_string(), reverse(cur_stores)], acc)
            })
        } else if ((op == 0) || (op == 5) || (op == 7) || (op == 21) || (op == 59) || (op == 60)) {
            xa_be_x64_t2_scan_calls(tail(xs), al_wrap((idx + 1)), None, acc)
        } else {
            xa_be_x64_t2_scan_calls(tail(xs), al_wrap((idx + 1)), cur_stores, acc)
        }
    }
}

/// Build map `j -> param-name` for incoming Tier-2 slots of `afn` under layout `lay`.
pub fn xa_be_t2_in_vid_map(params: Val, lay: Val, pos: Val, acc: Val) -> Val {
    if params.is_none() {
        acc
    } else {
        let slot = xa_air_int_arg_slot(lay, pos);
        xa_be_t2_in_vid_map(tail(params), lay, al_wrap((pos + 1)), if (pairp(slot) && al_eq(head(slot), sym("tier2"))) {
            map_put(acc, nth(1, slot), xa_air_v_param_name(head(params)).to_string())
        } else {
            acc
        })
    }
}

/// Printable AIR operand identifier (`var` name or `"_imm"` for immediates) for `tier2-v1` call slot bindings.
pub fn xa_be_t2_op_vid(op: Val) -> Val {
    if al_eq(xa_air_v_op_tag(op), sym("var")) {
        xa_air_v_op_arg1(op).to_string()
    } else {
        "_imm"
    }
}

/// Build map `j -> air-vid` for outgoing Tier-2 argument slots of call args `args` under layout `lay`.
pub fn xa_be_t2_call_vid_map(args: Val, lay: Val, pos: Val, acc: Val) -> Val {
    if args.is_none() {
        acc
    } else {
        let slot = xa_air_int_arg_slot(lay, pos);
        xa_be_t2_call_vid_map(tail(args), lay, al_wrap((pos + 1)), if (pairp(slot) && al_eq(head(slot), sym("tier2"))) {
            map_put(acc, nth(1, slot), xa_be_t2_op_vid(head(args)))
        } else {
            acc
        })
    }
}

/// Collect ordered list of Tier-2 call `j -> air-vid` maps across all blocks of `afn` under `tgt`.
pub fn xa_be_t2_collect_air_calls(blks: Val, b: Val, nb: Val, tgt: Val, acc: Val) -> Val {
    if (b >= nb) {
        reverse(acc)
    } else {
        let insts = xa_air_blk_insts(al_vec_ref(blks, b));
        let acc1 = xa_be_t2_collect_air_calls_i(insts, 0, insts.len(), tgt, acc);
        xa_be_t2_collect_air_calls(blks, al_wrap((b + 1)), nb, tgt, acc1)
    }
}

/// Helper for xa-be-t2-collect-air-calls over one block's instructions.
pub fn xa_be_t2_collect_air_calls_i(insts: Val, i: Val, n: Val, tgt: Val, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let lay = (if ((op == "call") || (op == "call.u")) { xa_air_int_call_layout(ins, tgt) } else { None });
        xa_be_t2_collect_air_calls_i(insts, al_wrap((i + 1)), n, tgt, if ((!lay.is_none()) && (xa_air_int_tier2_count(lay) > 0)) {
            cons(xa_be_t2_call_vid_map(tail(xa_air_inst_args(ins)), lay, 0, HashMap::new()), acc)
        } else {
            acc
        })
    }
}

/// Format `(entry-copy START END (J AIR-VID MACH-IDX LOC) ...)` rows from entry-scan output and `in-vmap`.
pub fn xa_be_x64_t2_fmt_entry_rows(rows: Val, in_vmap: Val, acc: Val) -> Val {
    if rows.is_none() {
        xa_be_x64_t2_join(reverse(acc), "")
    } else {
        let r = head(rows);
        let j = nth(0, r);
        let vid = (if in_vmap.contains_key(j) { in_vmap.get(j) } else { "_" });
        xa_be_x64_t2_fmt_entry_rows(tail(rows), in_vmap, cons(
            concat("(", concat(j.to_string(), concat(" ", concat(xa_ir_sexp_esc(vid), concat(" ", concat((nth(1, r)).to_string(), concat(" ", concat((nth(2, r)).to_string(), ")")))))))),
            acc
        ))
    }
}

/// Format `(J AIR-VID MACH-IDX)` slot entries of one call using `cvmap`.
pub fn xa_be_x64_t2_fmt_call_slots(ss: Val, cvmap: Val, acc: Val) -> Val {
    if ss.is_none() {
        xa_be_x64_t2_join(reverse(acc), "")
    } else {
        let s = head(ss);
        let j = head(s);
        let vid = (if ((!cvmap.is_none()) && cvmap.contains_key(j)) { cvmap.get(j) } else { "_" });
        xa_be_x64_t2_fmt_call_slots(tail(ss), cvmap, cons(
            concat("(", concat(j.to_string(), concat(" ", concat(xa_ir_sexp_esc(vid), concat(" ", concat(tail(s).to_string(), ")")))))),
            acc
        ))
    }
}

/// Format call list entries `(BL-INDEX CALLEE M-CALL (J AIR-VID MACH-IDX) ...)` for `tier2-v1`.
pub fn xa_be_x64_t2_fmt_calls(cs: Val, air_cs: Val, acc: Val) -> Val {
    if cs.is_none() {
        xa_be_x64_t2_join(reverse(acc), "")
    } else {
        let c = head(cs);
        let ss = nth(2, c);
        let cvmap = (if pairp(air_cs) { head(air_cs) } else { None });
        let sstr = xa_be_x64_t2_fmt_call_slots(ss, cvmap, None);
        let item = concat("(", concat((nth(0, c)).to_string(), concat(" \"", concat(nth(1, c), concat("\" ", concat(xa_list_len(ss).to_string(), (if (sstr == "") { ")" } else { concat(" ", concat(sstr, ")")) })))))));
        xa_be_x64_t2_fmt_calls(tail(cs), (if pairp(air_cs) { tail(air_cs) } else { None }), cons(item, acc))
    }
}

/// Build `(tier2-v1 ...)` text for AIR function `afn`, target `tgt`, out-bytes `ob`, entry-scan `ec` and call-scan `cs`.
pub fn xa_be_t2_fmt_section(afn: Val, tgt: Val, ob: Val, ec: Val, cs: Val) -> Val {
    let preps = reverse(xa_air_int_param_types(xa_air_fn_params(afn), None));
    let rreps = xa_air_fn_rets(afn);
    let conv = xa_air_int_fn_conv(xa_air_fn_attrs(afn));
    let lay = xa_air_int_fn_layout(afn, tgt);
    let m_in = xa_air_int_tier2_count(lay);
    let in_vmap = if (m_in > 0) {
        xa_be_t2_in_vid_map(xa_air_fn_params(afn), lay, 0, HashMap::new())
    } else {
        HashMap::new()
    };
    let blks = xa_air_fn_blocks(afn);
    let air_cs = (if (ob > 0) { xa_be_t2_collect_air_calls(blks, 0, blks.len(), tgt, None) } else { None });
    let pstr = xa_be_x64_t2_join(xa_be_t2_str_list(preps, None), "");
    let rstr = xa_be_x64_t2_join(xa_be_t2_str_list(rreps, None), "");
    let lstr = xa_be_x64_t2_fmt_layout(preps, lay, 0, None);
    let s0 = (if (nth(0, ec) < 0) { 0 } else { nth(0, ec) });
    let e0 = nth(1, ec);
    let erows = xa_be_x64_t2_fmt_entry_rows(nth(2, ec), in_vmap, None);
    let crows = xa_be_x64_t2_fmt_calls(cs, air_cs, None);
    concat("(tier2-v1 (sig (params", concat((if (pstr == "") { "" } else { concat(" ", pstr) }), concat(") (rets", concat((if (rstr == "") { "" } else { concat(" ", rstr) }), concat(") ", concat(xa_std_format_sexp(conv), concat(") (layout", concat((if (lstr == "") { "" } else { concat(" ", lstr) }), concat(") ", concat(m_in.to_string(), concat(" ", concat(ob.to_string(), concat(" (entry-copy ", concat(s0.to_string(), concat(" ", concat(e0.to_string(), concat((if (erows == "") { "" } else { concat(" ", erows) }), concat(") (calls", concat((if (crows == "") { "" } else { concat(" ", crows) }), "))")))))))))))))))))))
}

/// Convert rep list `xs` into printable strings.
pub fn xa_be_t2_str_list(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        xa_be_t2_str_list(tail(xs), cons(xa_air_fmt_type(head(xs)), acc))
    }
}

/// Collect all RIP-relative rodata labels referenced by `movdqu xmm, [rip+lbl]` (op 180) in `ninsts`.
pub fn xa_be_x64_t2_collect_ro_lbls(insts: Val, acc: Val) -> Val {
    if insts.is_none() {
        acc
    } else {
        let ins = head(insts);
        xa_be_x64_t2_collect_ro_lbls(tail(insts), if (pairp(ins) &&
                (head(ins) == 180) &&
                pairp(tail(ins)) &&
                pairp(tail(tail(ins))) &&
                stringp(nth(2, ins))) {
            map_put(acc, nth(2, ins), true)
        } else {
            acc
        })
    }
}

/// Scan reversed `xcmdata` for immutable 16B rodata pool entries `(50) (0 lbl) (46 lo) (46 hi)` whose `lbl` is in `want`.
pub fn xa_be_x64_t2_rodata_scan(xs: Val, want: Val, seen: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else {
        let d0 = head(xs);
        let r1 = tail(xs);
        if (pairp(d0) &&
            al_eq(head(d0), 46) &&
            pairp(r1) &&
            pairp(head(r1)) &&
            al_eq(head(head(r1)), 46) &&
            numberp(head(tail(head(r1))))) {
            let r2 = tail(r1);
            if (pairp(r2) &&
                pairp(head(r2)) &&
                al_eq(head(head(r2)), 0) &&
                stringp(head(tail(head(r2)))) &&
                want.contains_key(head(tail(head(r2)))) &&
                (!seen.contains_key(head(tail(head(r2))))) &&
                pairp(tail(r2)) &&
                (head(tail(r2)) == vec![50])) {
                let lbl = head(tail(head(r2)));
                let lo = head(tail(head(r1)));
                let row = concat(" (", concat(xa_ir_sexp_esc(lbl), concat(" ", concat(lo.to_string(), ")"))));
                xa_be_x64_t2_rodata_scan(tail(r2), want, map_put(seen, lbl, true), concat(row, acc))
            } else {
                xa_be_x64_t2_rodata_scan(r1, want, seen, acc)
            }
        } else {
            xa_be_x64_t2_rodata_scan(r1, want, seen, acc)
        }
    }
}

/// Format optional ` (rodata (LBL BITS) ...)` evidence section for rodata constants referenced in `ninsts`.
pub fn xa_be_x64_t2_fmt_rodata(ninsts: Val, xcmdata: Val) -> Val {
    if xcmdata.is_none() {
        ""
    } else {
        let want = xa_be_x64_t2_collect_ro_lbls(ninsts, HashMap::new());
        if (want.len() == 0) {
            ""
        } else {
            let rows = xa_be_x64_t2_rodata_scan(xcmdata, want, HashMap::new(), "");
            if (rows == "") {
                ""
            } else {
                concat(" (rodata", concat(rows, ")"))
            }
        }
    }
}

/// Text of the evidence element of one x86-64 `-v2` dump entry for AIR function `afn`, MIR `ninsts`, target `tgt`,
/// and optional `xcmdata` for exact rodata constant pool resolution.
pub fn xa_be_x64_tier2_dump_ev_tgt_data(afn: Val, ninsts: Val, tgt: Val, xcmdata: Val) -> Val {
    let ob = xa_be_x64_tier2_out_bytes_tgt(afn, tgt);
    let m_in = xa_air_int_tier2_count(xa_air_int_fn_layout(afn, tgt));
    let ec = (if (m_in > 0) { xa_be_x64_t2_scan_entry(ninsts, 0, -1, 0, None) } else { vec![0, 0, None] });
    let cs = (if (ob > 0) { xa_be_x64_t2_scan_calls(ninsts, 0, None, None) } else { None });
    let afn_sec = concat("(air-fn ", concat(xa_ir_sexp_esc(xa_air_fn_name(afn)), ") "));
    let ro_sec = (if (ob > 0) { xa_be_x64_t2_fmt_rodata(ninsts, xcmdata) } else { "" });
    concat(" (ev 1 ", concat(afn_sec, concat(xa_be_t2_fmt_section(afn, tgt, ob, ec, cs), concat(ro_sec, ")"))))
}

/// Text of the evidence element of one x86-64 `-v2` dump entry for AIR function `afn`, MIR `ninsts` and target `tgt`.
pub fn xa_be_x64_tier2_dump_ev_tgt(afn: Val, ninsts: Val, tgt: Val) -> Val {
    xa_be_x64_tier2_dump_ev_tgt_data(afn, ninsts, tgt, None)
}

/// Text of the evidence element of one x86-64 dump entry for AIR function `afn`, final MIR `ninsts` and `xcmdata`.
pub fn xa_be_x64_tier2_dump_ev_data(afn: Val, ninsts: Val, xcmdata: Val) -> Val {
    xa_be_x64_tier2_dump_ev_tgt_data(afn, ninsts, xa_air_ra_target_x64(), xcmdata)
}

/// Text of the evidence element of one x86-64 dump entry for AIR function `afn` and its final MIR `ninsts`.
pub fn xa_be_x64_tier2_dump_ev(afn: Val, ninsts: Val) -> Val {
    xa_be_x64_tier2_dump_ev_tgt_data(afn, ninsts, xa_air_ra_target_x64(), None)
}

/// Resolves the `i`-th destination `xloc` of a multi-dst `l.isa` instruction.
// local
fn xa_be_x64_isa_dst_xloc(dsts: Val, i: Val, loc_map: Val, vmap: Val, fr: Val) -> Val {
    xa_be_x64_vreg_loc(xa_air_v_dst_name(nth(i, dsts)), loc_map, vmap, fr)
}

/// Lowers x86-64 port I/O (`in8/16/32`, `out8/16/32`) and MSR (`rdmsr`, `wrmsr`) `l.isa` ops.
// local
fn xa_be_x64_lower_isa_io(kind: Val, dsts: Val, args: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    if ((kind == "x64-in8") || (kind == "x64-in16") || (kind == "x64-in32")) {
        let d0 = xa_be_x64_isa_dst_xloc(dsts, 0, loc_map, vmap, fr);
        let op = (if (kind == "x64-in8") { 227 } else { (if (kind == "x64-in16") { 228 } else { 229 }) });
        let s1 = xa_be_x64_load_op_gpr(nth(0, args), 2, loc_map, vmap, fr, None, data_map, st);
        let s2 = (if (op == 229) { s1 } else { xa_be_x64_emit(vec![163, 0, 0], s1) });
        let __th_1 = s2;
        let __th_2 = xa_be_x64_emit(vec![op], __th_1);
        xa_be_x64_store_gpr(d0, 0, __th_2)
    } else if ((kind == "x64-out8") || (kind == "x64-out16") || (kind == "x64-out32")) {
        let op = (if (kind == "x64-out8") { 230 } else { (if (kind == "x64-out16") { 231 } else { 232 }) });
        let __th_1 = st;
        let __th_2 = xa_be_x64_load_op_gpr(nth(1, args), 11, loc_map, vmap, fr, None, data_map, __th_1);
        let __th_3 = xa_be_x64_load_op_gpr(nth(0, args), 2, loc_map, vmap, fr, None, data_map, __th_2);
        let __th_4 = xa_be_x64_emit(vec![1, 0, 11], __th_3);
        xa_be_x64_emit(vec![op], __th_4)
    } else if (kind == "x64-rdmsr") {
        let d0 = xa_be_x64_isa_dst_xloc(dsts, 0, loc_map, vmap, fr);
        let __th_1 = st;
        let __th_2 = xa_be_x64_load_op_gpr(nth(0, args), 1, loc_map, vmap, fr, None, data_map, __th_1);
        let __th_3 = xa_be_x64_emit(vec![233], __th_2);
        let __th_4 = xa_be_x64_emit(vec![34, 2, 32], __th_3);
        let __th_5 = xa_be_x64_emit(vec![25, 0, 2], __th_4);
        xa_be_x64_store_gpr(d0, 0, __th_5)
    } else {
        let __th_1 = st;
        let __th_2 = xa_be_x64_load_op_gpr(nth(1, args), 11, loc_map, vmap, fr, None, data_map, __th_1);
        let __th_3 = xa_be_x64_load_op_gpr(nth(0, args), 1, loc_map, vmap, fr, None, data_map, __th_2);
        let __th_4 = xa_be_x64_emit(vec![1, 0, 11], __th_3);
        let __th_5 = xa_be_x64_emit(vec![1, 2, 11], __th_4);
        let __th_6 = xa_be_x64_emit(vec![35, 2, 32], __th_5);
        xa_be_x64_emit(vec![234], __th_6)
    }
}

/// Lowers privileged & ISA x86-64 `l.isa` instructions (`in/out`, `rdmsr/wrmsr`, `cpuid`, `rdtsc`, `rdrand/rdseed`, `hlt`);
/// fails closed on any non-x86-64 or unknown ISA kind.
pub fn xa_be_x64_lower_isa(ins: Val, dsts: Val, args: Val, loc_map: Val, vmap: Val, fr: Val, data_map: Val, st: Val) -> Val {
    let ka = xa_air_v_get_attr(xa_air_inst_attrs(ins), "isa");
    let kind = (if ((!ka.is_none()) && stringp(tail(ka))) { tail(ka) } else { "" });
    if ((kind == "x64-in8") ||
        (kind == "x64-in16") ||
        (kind == "x64-in32") ||
        (kind == "x64-out8") ||
        (kind == "x64-out16") ||
        (kind == "x64-out32") ||
        (kind == "x64-rdmsr") ||
        (kind == "x64-wrmsr")) {
        xa_be_x64_lower_isa_io(kind, dsts, args, loc_map, vmap, fr, data_map, st)
    } else if (kind == "x64-rdtsc") {
        let d0 = xa_be_x64_isa_dst_xloc(dsts, 0, loc_map, vmap, fr);
        let __th_1 = st;
        let __th_2 = xa_be_x64_emit(vec![68], __th_1);
        let __th_3 = xa_be_x64_emit(vec![34, 2, 32], __th_2);
        let __th_4 = xa_be_x64_emit(vec![25, 0, 2], __th_3);
        xa_be_x64_store_gpr(d0, 0, __th_4)
    } else if ((kind == "x64-rdrand") || (kind == "x64-rdseed")) {
        let d0 = xa_be_x64_isa_dst_xloc(dsts, 0, loc_map, vmap, fr);
        let d1 = xa_be_x64_isa_dst_xloc(dsts, 1, loc_map, vmap, fr);
        let op = (if (kind == "x64-rdrand") { 235 } else { 236 });
        let __th_1 = st;
        let __th_2 = xa_be_x64_emit(vec![op, 0], __th_1);
        let __th_3 = xa_be_x64_emit(vec![140, "b", 2], __th_2);
        let __th_4 = xa_be_x64_emit(vec![141, 2], __th_3);
        let __th_5 = xa_be_x64_emit(vec![1, 11, 2], __th_4);
        let __th_6 = xa_be_x64_emit(vec![61, 11], __th_5);
        let __th_7 = xa_be_x64_emit(vec![26, 0, 11], __th_6);
        let __th_8 = xa_be_x64_emit(vec![1, 11, 2], __th_7);
        let __th_9 = xa_be_x64_store_gpr(d0, 0, __th_8);
        xa_be_x64_store_gpr(d1, 11, __th_9)
    } else if (kind == "x64-cpuid") {
        let d0 = xa_be_x64_isa_dst_xloc(dsts, 0, loc_map, vmap, fr);
        let d1 = xa_be_x64_isa_dst_xloc(dsts, 1, loc_map, vmap, fr);
        let d2 = xa_be_x64_isa_dst_xloc(dsts, 2, loc_map, vmap, fr);
        let d3 = xa_be_x64_isa_dst_xloc(dsts, 3, loc_map, vmap, fr);
        let t0 = xa_be_x64_fr_tmp0(fr);
        let t1 = xa_be_x64_fr_tmp1(fr);
        let t2 = xa_be_x64_fr_tmp2(fr);
        let __th_1 = st;
        let __th_2 = xa_be_x64_load_op_gpr(nth(1, args), 11, loc_map, vmap, fr, None, data_map, __th_1);
        let __th_3 = xa_be_x64_load_op_gpr(nth(0, args), 0, loc_map, vmap, fr, None, data_map, __th_2);
        let __th_4 = xa_be_x64_emit(vec![1, 1, 11], __th_3);
        let __th_5 = xa_be_x64_emit(vec![3, 5, t0, 3], __th_4);
        let __th_6 = xa_be_x64_emit(vec![103], __th_5);
        let __th_7 = xa_be_x64_emit(vec![1, 11, 3], __th_6);
        let __th_8 = xa_be_x64_emit(vec![2, 3, 5, t0], __th_7);
        let __th_9 = xa_be_x64_emit(vec![3, 5, t2, 11], __th_8);
        let __th_10 = xa_be_x64_emit(vec![3, 5, t0, 1], __th_9);
        let __th_11 = xa_be_x64_emit(vec![3, 5, t1, 2], __th_10);
        let __th_12 = xa_be_x64_store_gpr(d0, 0, __th_11);
        let __th_13 = xa_be_x64_emit(vec![2, 11, 5, t2], __th_12);
        let __th_14 = xa_be_x64_store_gpr(d1, 11, __th_13);
        let __th_15 = xa_be_x64_emit(vec![2, 11, 5, t0], __th_14);
        let __th_16 = xa_be_x64_store_gpr(d2, 11, __th_15);
        let __th_17 = xa_be_x64_emit(vec![2, 11, 5, t1], __th_16);
        xa_be_x64_store_gpr(d3, 11, __th_17)
    } else if (kind == "x64-hlt") {
        xa_be_x64_emit(vec![237], st)
    } else {
        panic!("{}", concat("xa_be_x64: unsupported or wrong-arch l.isa kind: ", kind));
    }
}

/// Concatenate a list of raw byte integers into a binary string for `(ascii ...)`.
// local
fn xa_md_bytes_loop(bs: Val, acc: Val) -> Val {
    if bs.is_none() {
        bytes_concat(reverse(acc))
    } else {
        xa_md_bytes_loop(tail(bs), cons(bytes_byte(head(bs)), acc))
    }
}

/// Emit raw x86-64 instruction bytes onto an xa-asm accumulator.
// local
fn xa_md_emit_bytes(acc: Val, bs: Val) -> Val {
    xa_asm(acc, ascii(xa_md_bytes_loop(bs, None)))
}

/// Store a list of 32-bit little-endian words to `[rsp + off]` using scratch GPR `tmp`.
// local
fn xa_md_store_u32s(acc: Val, tmp: Val, off: Val, ws: Val) -> Val {
    if ws.is_none() {
        acc
    } else {
        xa_md_store_u32s(xa_asm(acc, mov_ri(tmp, head(ws)), mov_mr32(4, off, tmp)), tmp, (off + 4), tail(ws))
    }
}

/// Materialize a 128-bit constant via instructions into `[rsp + off]` and load into `xmm` (clobbers `tmp`).
// local
fn xa_md_load_xmm128(acc: Val, xmm: Val, tmp: Val, off: Val, ws: Val) -> Val {
    xa_asm(xa_md_store_u32s(acc, tmp, off, ws), movdqu_xm(xmm, 4, off))
}

/// Materialize a 256-bit constant via instructions into `[rsp + off]` and load into `ymm` (clobbers `tmp`).
// local
fn xa_md_load_ymm256(acc: Val, ymm: Val, tmp: Val, off: Val, ws: Val) -> Val {
    xa_asm(xa_md_store_u32s(acc, tmp, off, ws), vmovdqu_ym(ymm, 4, off))
}

/// Compute optional REX prefix (0 when unnecessary) for two register indices (reg, rm).
// local
fn xa_md_rex(reg: Val, rm: Val) -> Val {
    let r = (if (reg >= 8) { 4 } else { 0 });
    let b = (if (rm >= 8) { 1 } else { 0 });
    if ((r == 0) && (b == 0)) {
        0
    } else {
        (64 + r + b)
    }
}

/// Compute register-to-register ModRM byte (`11 reg[2:0] rm[2:0]`).
// local
fn xa_md_modrm(reg: Val, rm: Val) -> Val {
    (192 + (al_mod(reg, 8) * 8) + al_mod(rm, 8))
}

/// Emit `66 [REX] 0F opc2 ModRM` (pand=0xDB, pmaddwd=0xF5, psadbw=0xF6).
// local
fn xa_md_sse2(acc: Val, opc2: Val, dst: Val, src: Val) -> Val {
    let rex = xa_md_rex(dst, src);
    let m = xa_md_modrm(dst, src);
    xa_md_emit_bytes(acc, (if (rex == 0) { vec![102, 15, opc2, m] } else { vec![102, rex, 15, opc2, m] }))
}

/// Emit `66 [REX] 0F 38 opc3 ModRM` (pmaddubsw=0x04).
// local
fn xa_md_sse38(acc: Val, opc3: Val, dst: Val, src: Val) -> Val {
    let rex = xa_md_rex(dst, src);
    let m = xa_md_modrm(dst, src);
    xa_md_emit_bytes(acc, (if (rex == 0) { vec![102, 15, 56, opc3, m] } else { vec![102, rex, 15, 56, opc3, m] }))
}

/// Emit `pclmulqdq dst, src, imm8` (`66 [REX] 0F 3A 44 ModRM imm8`).
// local
fn xa_md_pclmul(acc: Val, dst: Val, src: Val, imm: Val) -> Val {
    let rex = xa_md_rex(dst, src);
    let m = xa_md_modrm(dst, src);
    xa_md_emit_bytes(acc, (if (rex == 0) { vec![102, 15, 58, 68, m, imm] } else { vec![102, rex, 15, 58, 68, m, imm] }))
}

/// Emit `66 [REX.B] 0F opc /ext dst, imm8` (pslld=0x72/6, psrldq=0x73/3).
// local
fn xa_md_sse_shift(acc: Val, opc: Val, ext: Val, dst: Val, imm: Val) -> Val {
    let rex = xa_md_rex(0, dst);
    let m = xa_md_modrm(ext, dst);
    xa_md_emit_bytes(acc, (if (rex == 0) { vec![102, 15, opc, m, imm] } else { vec![102, rex, 15, opc, m, imm] }))
}

/// Emit a 3-byte VEX instruction (pp=66) with explicit W, L, map (1=0F, 2=0F38, 3=0F3A), vvvv, opcode, reg, rm,
/// and optional trailing imm8 (`imm < 0` omits imm8).
// local
fn xa_md_vex(acc: Val, mmmmm: Val, w: Val, l: Val, vvvv: Val, opc: Val, reg: Val, rm: Val, imm: Val) -> Val {
    let r_inv = (if (reg >= 8) { 0 } else { 128 });
    let b_inv = (if (rm >= 8) { 0 } else { 32 });
    let b1 = (r_inv + 64 + b_inv + mmmmm);
    let b2 = ((w * 128) + ((15 - vvvv) * 8) + (l * 4) + 1);
    let m = xa_md_modrm(reg, rm);
    xa_md_emit_bytes(acc, (if (imm < 0) { vec![196, b1, b2, opc, m] } else { vec![196, b1, b2, opc, m, imm] }))
}

/// Emit `rt_media_hw_probe(rdi=envp) -> rax`: bit 0 = 1 (probed), bit 1 = PCLMULQDQ, bit 2 = AVX2, bit 3 = SSSE3,
/// bit 4 = VPCLMULQDQ (+ AVX2 + OSXSAVE YMM + PCLMULQDQ). `ALIEN_NO_HW_MEDIA=1` forces 1 (portable fallback only);
/// `=2` clears AVX2 + VPCLMULQDQ (bits 2, 4) for SSE-only paths; `=3` clears VPCLMULQDQ (bit 4) only.
// local
fn xa_rt_media_probe_x64_ir() -> Val {
    reverse(
        xa_asm(
            None,
            label("rt_media_hw_probe"),
            mov_ri(6, -1),
            cmp_ri(7, 0),
            jcc("e", 5),
            sub_ri(4, 24),
            mov_ri(0, 1162431553),
            mov_mr32(4, 0, 0),
            mov_ri(0, 1330536270),
            mov_mr32(4, 4, 0),
            mov_ri(0, 1599555679),
            mov_mr32(4, 8, 0),
            mov_ri(0, 1229210957),
            mov_mr32(4, 12, 0),
            mov_ri(0, 65),
            mov_mr8(4, 16, 0),
            mov_ri(0, 61),
            mov_mr8(4, 17, 0),
            mov_rr(8, 7),
            label(1),
            mov_rm(9, 8, 0),
            cmp_ri(9, 0),
            jcc("e", 4),
            add_ri(8, 8),
            mov_rr(10, 4),
            mov_ri(11, 18),
            label(2),
            cmp_ri(11, 0),
            jcc("e", 3),
            movzx_rm8(0, 9, 0),
            movzx_rm8(2, 10, 0),
            cmp_rr(0, 2),
            jcc("ne", 1),
            add_ri(9, 1),
            add_ri(10, 1),
            sub_ri(11, 1),
            jmp(2),
            label(3),
            movzx_rm8(0, 9, 0),
            cmp_ri(0, 0),
            jcc("e", 1),
            movzx_rm8(2, 9, 1),
            cmp_ri(2, 0),
            jcc("ne", 1),
            cmp_ri(0, 49),
            jcc("e", 9),
            cmp_ri(0, 50),
            jcc("e", 10),
            cmp_ri(0, 51),
            jcc("ne", 1),
            mov_ri(6, -17),
            jmp(4),
            label(10),
            mov_ri(6, -21),
            jmp(4),
            label(9),
            add_ri(4, 24),
            mov_ri(0, 1),
            ret(),
            label(4),
            add_ri(4, 24),
            label(5),
            push(3),
            mov_ri(8, 1),
            xor_rr(0, 0),
            cpuid(),
            mov_rr(11, 0),
            cmp_ri(11, 1),
            jcc("b", 8),
            mov_ri(0, 1),
            xor_rr(1, 1),
            cpuid(),
            mov_rr(9, 1),
            test_ri(9, 2),
            jcc("e", 6),
            or_ri(8, 2),
            label(6),
            test_ri(9, 512),
            jcc("e", 7),
            or_ri(8, 8),
            label(7),
            cmp_ri(11, 7),
            jcc("b", 8),
            mov_rr(10, 9),
            and_ri(10, 402653184),
            cmp_ri(10, 402653184),
            jcc("ne", 8),
            xor_rr(1, 1),
            xgetbv(),
            and_ri(0, 6),
            cmp_ri(0, 6),
            jcc("ne", 8),
            mov_ri(0, 7),
            xor_rr(1, 1),
            cpuid(),
            test_ri(3, 32),
            jcc("e", 8),
            or_ri(8, 4),
            test_ri(1, 1024),
            jcc("e", 8),
            test_ri(8, 2),
            jcc("e", 8),
            or_ri(8, 16),
            label(8),
            and_rr(8, 6),
            pop(3),
            mov_rr(0, 8),
            ret()
        )
    )
}

/// Horizontally reduce 8x u32 lanes of `ymm` (0 or 1) into zero-extended 32-bit GPR `dst` (8 or 9) via VEX ops.
// local
fn xa_md_adler_avx_hsum(acc: Val, ymm: Val, dst: Val) -> Val {
    let a0 = xa_md_vex(acc, 3, 0, 1, 0, 57, ymm, 7, 1);
    let a1 = xa_md_vex(a0, 1, 0, 0, ymm, 254, ymm, 7, -1);
    let a2 = xa_md_vex(a1, 1, 0, 0, 0, 112, 7, ymm, 238);
    let a3 = xa_md_vex(a2, 1, 0, 0, ymm, 254, ymm, 7, -1);
    let a4 = xa_md_vex(a3, 1, 0, 0, 0, 112, 7, ymm, 85);
    let a5 = xa_md_vex(a4, 1, 0, 0, ymm, 254, ymm, 7, -1);
    xa_md_vex(a5, 1, 0, 0, 0, 126, ymm, dst, -1)
}

/// Emit the AVX2 32-byte/iter body of `rt_adler32_hw` (r8=a, r9=b, rsi=ptr, rdx=len32 > 0); jumps to label 9 on exit.
// local
fn xa_md_adler_avx_onto(acc: Val) -> Val {
    let a0 = xa_md_load_ymm256(acc, 4, 0, 0, vec![488513312, 421141276, 353769240, 286397204, 219025168, 151653132, 84281096, 16909060]);
    let a1 = xa_md_load_ymm256(a0, 5, 0, 0, vec![65537, 65537, 65537, 65537, 65537, 65537, 65537, 65537]);
    let a2 = xa_asm(
        a1,
        vpxor_yyy(6, 6, 6),
        label(1),
        mov_rr(10, 2),
        shr_ri(10, 5),
        mov_ri(11, 128),
        cmp_rr(10, 11),
        cmovcc("a", 10, 11),
        mov_rr(11, 10),
        shl_ri(11, 5),
        sub_rr(2, 11)
    );
    let a3 = xa_asm(
        xa_md_vex(xa_md_vex(a2, 1, 1, 0, 0, 110, 0, 8, -1), 1, 1, 0, 0, 110, 1, 9, -1),
        vpxor_yyy(2, 2, 2),
        label(2),
        vmovdqu_ym(3, 6, 0),
        vpaddd_yyy(2, 2, 0)
    );
    let a4 = xa_md_vex(a3, 1, 0, 1, 3, 246, 7, 6, -1);
    let a5 = xa_md_vex(xa_md_vex(xa_asm(a4, vpaddd_yyy(0, 0, 7)), 2, 0, 1, 3, 4, 3, 4, -1), 1, 0, 1, 3, 245, 3, 5, -1);
    let a6 = xa_asm(a5, vpaddd_yyy(1, 1, 3), add_ri(6, 32), sub_ri(10, 1), jcc("ne", 2));
    let a7 = xa_asm(xa_md_vex(a6, 1, 0, 1, 2, 114, 6, 2, 5), vpaddd_yyy(1, 1, 2));
    let a8 = xa_md_adler_avx_hsum(xa_md_adler_avx_hsum(a7, 0, 8), 1, 9);
    xa_asm(
        a8,
        mov_rr(1, 2),
        mov_ri(11, 65521),
        mov_rr(0, 8),
        xor_rr(2, 2),
        div_r(11),
        mov_rr(8, 2),
        mov_rr(0, 9),
        xor_rr(2, 2),
        div_r(11),
        mov_rr(9, 2),
        mov_rr(2, 1),
        cmp_ri(2, 0),
        jcc("ne", 1),
        vzeroupper(),
        jmp(9)
    )
}

/// Emit the SSSE3 16-byte/iter body of `rt_adler32_hw` (label 5 entry, r8=a, r9=b, rsi=ptr, rdx=len16 > 0).
// local
fn xa_md_adler_ssse3_onto(acc: Val) -> Val {
    let a0 = xa_md_load_xmm128(xa_asm(acc, label(5)), 4, 0, 0, vec![219025168, 151653132, 84281096, 16909060]);
    let a1 = xa_md_load_xmm128(a0, 5, 0, 0, vec![65537, 65537, 65537, 65537]);
    let a2 = xa_asm(
        a1,
        pxor_xx(6, 6),
        label(6),
        mov_rr(10, 2),
        shr_ri(10, 4),
        mov_ri(11, 128),
        cmp_rr(10, 11),
        cmovcc("a", 10, 11),
        mov_rr(11, 10),
        shl_ri(11, 4),
        sub_rr(2, 11),
        movq_xr(0, 8),
        movq_xr(1, 9),
        pxor_xx(2, 2),
        label(7),
        movdqu_xm(3, 6, 0),
        paddd_xx(2, 0),
        movdqa_xx(7, 3)
    );
    let a3 = xa_md_sse2(xa_md_sse38(xa_asm(xa_md_sse2(a2, 246, 7, 6), paddd_xx(0, 7)), 4, 3, 4), 245, 3, 5);
    let a4 = xa_asm(
        xa_md_sse_shift(xa_asm(a3, paddd_xx(1, 3), add_ri(6, 16), sub_ri(10, 1), jcc("ne", 7)), 114, 6, 2, 4),
        paddd_xx(1, 2),
        pshufd_xxi(7, 0, 238),
        paddd_xx(0, 7),
        pshufd_xxi(7, 0, 85),
        paddd_xx(0, 7)
    );
    let a5 = xa_md_emit_bytes(a4, vec![102, 65, 15, 126, 192]);
    let a6 = xa_asm(a5, pshufd_xxi(7, 1, 238), paddd_xx(1, 7), pshufd_xxi(7, 1, 85), paddd_xx(1, 7));
    let a7 = xa_md_emit_bytes(a6, vec![102, 65, 15, 126, 201]);
    xa_asm(
        a7,
        mov_rr(1, 2),
        mov_ri(11, 65521),
        mov_rr(0, 8),
        xor_rr(2, 2),
        div_r(11),
        mov_rr(8, 2),
        mov_rr(0, 9),
        xor_rr(2, 2),
        div_r(11),
        mov_rr(9, 2),
        mov_rr(2, 1),
        cmp_ri(2, 0),
        jcc("ne", 6)
    )
}

/// Emit `rt_adler32_hw(rdi=state_u32, rsi=ptr, rdx=len, rcx=mode) -> rax=state_u32`.
/// mode == 2 runs AVX2 32B/iter (len % 32 == 0, len >= 32); mode == 1 runs SSSE3 16B/iter (len % 16 == 0, len >= 16).
// local
fn xa_rt_adler32_x64_ir() -> Val {
    let a0 = xa_asm(
        None,
        label("rt_adler32_hw"),
        sub_ri(4, 40),
        mov_rr(8, 7),
        and_ri(8, 65535),
        mov_rr(9, 7),
        shr_ri(9, 16),
        and_ri(9, 65535),
        cmp_ri(1, 2),
        jcc("ne", 5)
    );
    let a1 = xa_md_adler_ssse3_onto(xa_md_adler_avx_onto(a0));
    reverse(xa_asm(a1, label(9), shl_ri(9, 16), or_rr(9, 8), mov_rr(0, 9), add_ri(4, 40), ret()))
}

/// Dispatch hand-assembled x86-64 SysV `x64-hw-leaf` runtime leaves by routine name.
pub fn xa_x64_media_leaf_ir(fname: Val) -> Val {
    let r4 = xa_x64_r4_media_leaf_ir(fname);
    if (!r4.is_none()) {
        r4
    } else if (fname == "rt_media_hw_probe") {
        xa_rt_media_probe_x64_ir()
    } else if (fname == "rt_crc32_ieee_hw") {
        xa_x64_crc32_ieee_ir()
    } else if (fname == "rt_adler32_hw") {
        xa_rt_adler32_x64_ir()
    } else {
        panic!("{}", concat("xa-x64-media-leaf-ir: unknown x64-hw-leaf ", fname));
    }
}

/// Shift every numeric local label (0=label, 5=jcc, 7=jmp) in a media leaf IR by `base` so labels stay unique across chunks.
// local
fn xa_md_rebase_lbls(ir: Val, base: Val, acc: Val) -> Val {
    if ir.is_none() {
        reverse(acc)
    } else {
        let ins = head(ir);
        let op = head(ins);
        let ni = (if (((op == 0) || (op == 7)) && numberp(nth(1, ins))) { vec![op, al_wrap((base + nth(1, ins)))] } else { (if ((op == 5) && numberp(nth(2, ins))) { vec![op, nth(1, ins), al_wrap((base + nth(2, ins)))] } else { ins }) });
        xa_md_rebase_lbls(tail(ir), base, cons(ni, acc))
    }
}

/// Compile one `x64-hw-leaf` media routine, reserving 2048 unique numeric labels in `cmod` so XAO and .o bundles never collide.
pub fn xa_x64_compile_media_leaf(fname: Val, cmod: Val) -> Val {
    let bl = xa_be_x64_reserve_blk_lbls(2048, cmod);
    let base = head(bl);
    let cmod2 = tail(bl);
    let cmod3 = (if (fname == "rt_r5_vp8_lpf_hw") { xa_r5x_vp8_p4_shuf_data(cmod2) } else { cmod2 });
    let ir = xa_md_rebase_lbls(xa_x64_media_leaf_ir(fname), base, None);
    xa_air_ok(vec![ir, cmod3, vec![0, 0, 0, sym("fast"), vec![None, 0, true, 0]]])
}

/// Emit one 4-round Intel SHA-NI SHA-1 group g (0..19) with interleaved message-schedule expansion onto reversed acc.
// local
fn xa_be_x64_sha1_group(g: Val, acc: Val) -> Val {
    let m0 = (3 + (g & 3));
    let m1 = (3 + ((g + 1) & 3));
    let m2 = (3 + ((g + 2) & 3));
    let m3 = (3 + ((g + 3) & 3));
    let e_cur = (if ((g & 1) == 0) { 1 } else { 2 });
    let e_nxt = (if ((g & 1) == 0) { 2 } else { 1 });
    let imm = al_div(g, 5);
    let a1 = (if (g < 4) { cons(vec![156, m0, 9], cons(vec![81, m0, 6, (g * 16)], acc)) } else { acc });
    let a2 = (if (g == 0) { cons(vec![154, 1, 3], a1) } else { cons(vec![240, e_cur, m0], a1) });
    let a3 = cons(vec![152, e_nxt, 0], a2);
    let a4 = (if ((g >= 3) && (g <= 18)) { cons(vec![242, m1, m0], a3) } else { a3 });
    let a5 = cons(vec![239, 0, e_cur, imm], a4);
    let a6 = (if ((g >= 1) && (g <= 16)) { cons(vec![241, m3, m0], a5) } else { a5 });
    if ((g >= 2) && (g <= 17)) {
        cons(vec![168, m2, m0], a6)
    } else {
        a6
    }
}

/// Tail-recursively emit all 20 4-round SHA-NI SHA-1 groups (rounds 0..79).
// local
fn xa_be_x64_sha1_groups(g: Val, acc: Val) -> Val {
    if (g >= 20) {
        acc
    } else {
        xa_be_x64_sha1_groups((g + 1), xa_be_x64_sha1_group(g, acc))
    }
}

/// Emit the frameless x86-64 SHA-NI multi-block SHA-1 leaf `rt_sha1_blocks_shani(rdi=st_u32x5, rsi=msg, rdx=nblks)`;
/// preserves all callee-saved registers and zeroes rax and xmm0..xmm9 before returning.
pub fn xa_be_x64_sha1_hw_ir(lbl: Val, l_lp: Val, l_ret: Val) -> Val {
    let __th_1 = vec![
        vec![152, 8, 1],
        vec![152, 7, 0],
        vec![0, l_lp],
        vec![155, 9, 9, 27],
        vec![180, 9, "m4b_shani_shuf"],
        vec![155, 1, 1, 21],
        vec![79, 1, 0],
        vec![135, 0, 7, 16],
        vec![155, 0, 0, 27],
        vec![81, 0, 7, 0],
        vec![5, "le", l_ret],
        vec![10, 2, 0],
        vec![0, lbl]
    ];
    let __th_2 = xa_be_x64_sha1_groups(0, __th_1);
    let __th_3 = xa_rev_prepend(
        vec![
            vec![240, 1, 8],
            vec![154, 0, 7],
            vec![11, 6, 64],
            vec![12, 2, 1],
            vec![5, "ne", l_lp],
            vec![155, 0, 0, 27],
            vec![151, 7, 0, 0],
            vec![155, 1, 1, 27],
            vec![80, 0, 1],
            vec![136, 7, 16, 0],
            vec![163, 0, 0],
            vec![168, 0, 0],
            vec![168, 1, 1],
            vec![168, 2, 2],
            vec![168, 3, 3],
            vec![168, 4, 4],
            vec![168, 5, 5],
            vec![168, 6, 6],
            vec![168, 7, 7],
            vec![168, 8, 8],
            vec![168, 9, 9],
            vec![0, l_ret],
            vec![21]
        ],
        __th_2
    );
    reverse(__th_3)
}

/// Materialize the exact fallback as a normal ABI call, not an instruction-selection side effect.
// local
fn xa_be_x64_fpx_cold(ins: Val, ds: Val, ptr: Val, raw: Val, ret: Val) -> Val {
    let op = xa_air_inst_op(ins);
    let ty = xa_air_v_dst_type(head(ds));
    let packed = xa_air_v_vec_type_p(ty);
    let nm = xa_air_fpx_soft_helper(
        op,
        (if al_truthy(&(packed)) { (nth(1, ty)).to_string() } else { ty.to_string() }),
        (if al_truthy(&(packed)) { nth(2, ty) } else { 1 })
    );
    let _ok = if al_truthy(&(nm)) {
        true
    } else {
        panic!("{}", concat("no x64 FP software helper for ", op))
    };
    if al_truthy(&(packed)) {
        xa_be_x64_fpx_scratch(ins, ds, ptr, raw, ret, nm)
    } else {
        vec![
            xa_air_mk_inst(
                ds,
                "call.rt",
                cons(vec![sym("imm-sym"), nm], xa_air_inst_args(ins)),
                None,
                xa_air_inst_src(ins),
                vec![vec!["nogc", true]]
            )
        ]
    }
}

/// Pass a dispatch-arm result to the original SSA destination, now a parameter of the join block.
// local
fn xa_be_x64_fpx_jump(join: Val, value: Val) -> Val {
    xa_air_mk_term("jump", vec![vec![sym("blk-ref"), join, vec![vec![sym("var"), value]]]], None, None)
}

/// Append the guard and two arms, retaining the original block's entry identity and its handler/cold metadata. The
/// guard reads `feature`'s cached flag right before its test, so no call separates them (byte-grounded guard dataflow).
// local
fn xa_be_x64_fpx_split(ins: Val, marker: Val, fn_: Val, n: Val, blk: Val, rev: Val, out: Val, feature: Val) -> Val {
    let r = xa_be_x64_fpx_fresh("w13f_", n, fn_);
    let h = xa_be_x64_fpx_fresh("w13h_", tail(r), fn_);
    let c = xa_be_x64_fpx_fresh("w13c_", tail(h), fn_);
    let j = xa_be_x64_fpx_fresh("w13j_", tail(c), fn_);
    let hv = xa_be_x64_fpx_fresh("w13hv_", tail(j), fn_);
    let cv = xa_be_x64_fpx_fresh("w13cv_", tail(hv), fn_);
    let p = xa_be_x64_fpx_fresh("w13p_", tail(cv), fn_);
    let raw = xa_be_x64_fpx_fresh("w13raw_", tail(p), fn_);
    let g = xa_be_x64_fpx_fresh("w13g_", tail(raw), fn_);
    let q = xa_be_x64_fpx_fresh("w13q_", tail(g), fn_);
    let qp = xa_be_x64_fpx_fresh("w13qp_", tail(q), fn_);
    let n1 = tail(qp);
    let ds = xa_air_inst_dsts(ins);
    let ty = xa_air_v_dst_type(head(ds));
    let ha = vec![vec![head(hv), ty]];
    let ca = vec![vec![head(cv), ty]];
    let src = xa_air_inst_src(ins);
    let attrs = xa_air_blk_attrs(blk);
    let test = xa_air_mk_inst(
        vec![vec![head(r), "b1"]],
        "l.ne",
        vec![vec![sym("var"), head(g)], vec![sym("imm-i"), 0]],
        None,
        None,
        None
    );
    let tm = xa_air_mk_term(
        "br",
        vec![
            vec![sym("var"), head(r)],
            vec![sym("blk-ref"), head(h), None],
            vec![sym("blk-ref"), head(c), None]
        ],
        src,
        None
    );
    let entry = xa_air_mk_blk(
        -1,
        xa_air_blk_name(blk),
        xa_air_blk_params(blk),
        xa_air_list_to_vec(reverse(cons(test, cons(xa_be_x64_fpx_read(head(g), feature), rev)))),
        tm,
        attrs
    );
    let hot = xa_air_mk_blk(
        -1,
        head(h),
        None,
        vec![xa_air_mk_inst(ha, xa_air_inst_op(ins), xa_air_inst_args(ins), None, src, vec![vec![marker]])],
        xa_be_x64_fpx_jump(head(j), head(hv)),
        None
    );
    let cold = xa_air_mk_blk(
        -1,
        head(c),
        None,
        xa_air_list_to_vec(xa_be_x64_fpx_cold(ins, ca, head(p), head(raw), cons(head(q), head(qp)))),
        xa_be_x64_fpx_jump(head(j), head(cv)),
        vec!["cold"]
    );
    let join = xa_air_mk_blk(
        -1,
        head(j),
        ds,
        None,
        xa_air_blk_term(blk),
        (if al_truthy(&(xa_air_v_has_attr_p(attrs, "cold"))) { vec!["cold"] } else { None })
    );
    vec![join, n1, cons(cold, cons(hot, cons(entry, out)))]
}

/// Scalarize sub-128-bit FP vectors, exposing each fused lane to legalization: `(vec n lane-insts stores)`, reversed.
// local
fn xa_be_x64_fpx_lanes(ins: Val, fn_: Val, lane: Val, ety: Val, nb: Val, p: Val, n: Val, rev: Val, stores: Val) -> Val {
    if (al_wrap((lane * nb)) >= xa_be_x64_fpx_width(ins)) {
        vec![n, rev, stores]
    } else {
        let a = xa_be_x64_fpx_fresh("w13a_", n, fn_);
        let b = xa_be_x64_fpx_fresh("w13b_", tail(a), fn_);
        let c = xa_be_x64_fpx_fresh("w13d_", tail(b), fn_);
        let r = xa_be_x64_fpx_fresh("w13r_", tail(c), fn_);
        let args = xa_air_inst_args(ins);
        let ty = vec![sym("imm-type"), ety];
        let idx = vec![sym("imm-i"), lane];
        let ia = xa_air_mk_inst(vec![vec![head(a), ety]], "v.extract", vec![ty, head(args), idx], None, None, None);
        let ib = xa_air_mk_inst(vec![vec![head(b), ety]], "v.extract", vec![ty, nth(1, args), idx], None, None, None);
        let ic = xa_air_mk_inst(vec![vec![head(c), ety]], "v.extract", vec![ty, nth(2, args), idx], None, None, None);
        let rv = vec![sym("var"), head(r)];
        let f = xa_air_mk_inst(
            vec![vec![head(r), ety]],
            "l.fma",
            vec![vec![sym("var"), head(a)], vec![sym("var"), head(b)], vec![sym("var"), head(c)]],
            None,
            xa_air_inst_src(ins),
            None
        );
        let s = xa_air_mk_inst(
            None,
            "l.store",
            vec![ty, p, vec![sym("imm-i"), al_wrap((lane * nb))], rv],
            None,
            None,
            None
        );
        xa_be_x64_fpx_lanes(ins, fn_, al_wrap((lane + 1)), ety, nb, p, tail(r), cons(f, cons(ic, cons(ib, cons(ia, rev)))), cons(s, stores))
    }
}

/// Reserve a new stack slot per scalarized vector so the final reload can recover the original vector result. The slot
/// is taken after every lane is fused, so its address never lives across a lane's software fallback call.
// local
fn xa_be_x64_fpx_scalarize(ins: Val, fn_: Val, n: Val) -> Val {
    let ds = xa_air_inst_dsts(ins);
    let ty = xa_air_v_dst_type(head(ds));
    let ety = (nth(1, ty)).to_string();
    let p = xa_be_x64_fpx_fresh("w13p_", n, fn_);
    let v = vec![sym("var"), head(p)];
    let alloc = xa_air_mk_inst(
        vec![vec![head(p), "ptr"]],
        "l.alloca",
        vec![vec![sym("imm-i"), 16]],
        None,
        None,
        None
    );
    let r = xa_be_x64_fpx_lanes(ins, fn_, 0, ety, (if (ety == "f32") { 4 } else { 8 }), v, tail(p), None, None);
    let ld = xa_air_mk_inst(
        ds,
        "v.load",
        vec![vec![sym("imm-type"), ty], v, vec![sym("imm-i"), 0]],
        None,
        None,
        None
    );
    cons(
        al_at(r, 0),
        xa_append_fast(reverse(al_at(r, 1)), cons(alloc, xa_append_fast(reverse(al_at(r, 2)), vec![ld])))
    )
}

/// Consume one original block's instructions, splicing in cold calls and SSA joins as necessary.
// local
fn xa_be_x64_fpx_rewrite(is: Val, fn_: Val, blk: Val, flags: Val, n: Val, rev: Val, out: Val) -> Val {
    if is.is_none() {
        vec![
            n,
            cons(
                xa_air_mk_blk(
                    -1,
                    xa_air_blk_name(blk),
                    xa_air_blk_params(blk),
                    xa_air_list_to_vec(reverse(rev)),
                    xa_air_blk_term(blk),
                    xa_air_blk_attrs(blk)
                ),
                out
            )
        ]
    } else {
        let ins = head(is);
        let op = xa_air_inst_op(ins);
        let w = xa_be_x64_fpx_width(ins);
        let marker = xa_be_x64_fpx_marker(op, w);
        if al_truthy(&(marker)) {
            let r = xa_be_x64_fpx_split(ins, marker, fn_, n, blk, rev, out, al_at(flags, (if (marker == "f16c") { 1 } else { (if (marker == "sse41") { 2 } else { 0 }) })));
            xa_be_x64_fpx_rewrite(tail(is), fn_, al_at(r, 0), flags, al_at(r, 1), None, al_at(r, 2))
        } else if ((w > 0) && (w < 16)) {
            let r = xa_be_x64_fpx_scalarize(ins, fn_, n);
            xa_be_x64_fpx_rewrite(xa_append_fast(tail(r), tail(is)), fn_, blk, flags, head(r), rev, out)
        } else if ((w > 0) && (!(w == 32))) {
            panic!("{}", "x64 FP FMA vector width is not representable");
        } else {
            xa_be_x64_fpx_rewrite(tail(is), fn_, blk, flags, n, cons(ins, rev), out)
        }
    }
}

/// Cache definitions needed to recognize both direct CPU queries and compares with a folded offset-zero load.
// local
fn xa_be_x64_fpx_defs(bs: Val, b: Val, i: Val, defs: Val, mask: Val) -> Val {
    if (b >= xa_air_v_nblks(bs)) {
        cons(defs, mask)
    } else {
        let is = xa_air_blk_insts(xa_air_v_blk_at(bs, b));
        if (i >= xa_air_v_ninsts(is)) {
            xa_be_x64_fpx_defs(bs, al_wrap((b + 1)), 0, defs, mask)
        } else {
            let in_ = xa_air_v_inst_at(is, i);
            let op = xa_air_inst_op(in_);
            let w = xa_be_x64_fpx_width(in_);
            let marker = xa_be_x64_fpx_marker(op, w);
            let d = if ((op == "l.ne") || (op == "l.eq") || (op == "l.cpu.has")) {
                xa_sb_put(xa_air_v_dst_name(head(xa_air_inst_dsts(in_))), in_, defs)
            } else {
                defs
            };
            let bit = (if (marker == "f16c") { 2 } else { (if (marker == "sse41") { 8 } else { (if (al_truthy(&(marker)) || ((w > 0) && (w < 16))) { 1 } else { (if ((op == "l.cpu.has") && al_truthy(&(xa_be_x64_cpu_has_flag_p(xa_air_inst_args(in_))))) { 4 } else { 0 }) }) }) });
            xa_be_x64_fpx_defs(bs, b, al_wrap((i + 1)), d, (mask | (bit & (mask | 15))))
        }
    }
}

/// Is this SSA operand the result of the canonical AVX2/FMA flag read?
// local
fn xa_be_x64_fpx_avx_read_p(a: Val, defs: Val) -> Val {
    let v = xa_be_x64_fpx_var(a);
    if v.is_none() {
        None
    } else {
        let in_ = xa_sb_get_val(v, defs);
        if al_truthy(&(in_)) {
            if (xa_air_inst_op(in_) == "l.cpu.has") {
                {
                    let f = xa_air_v_op_arg1(head(xa_air_inst_args(in_)));
                    (stringp(f) && (string_downcase(f) == "avx2-fma"))
                }
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Return the proven edge's position in a branch, allowing either operand order in the zero comparison.
// local
fn xa_be_x64_fpx_guard_edge(tm: Val, defs: Val) -> Val {
    let a = xa_air_term_args(tm);
    let v = xa_be_x64_fpx_var(head(a));
    if (v.is_none() || (!(xa_air_term_op(tm) == "br"))) {
        None
    } else {
        let in_ = xa_sb_get_val(v, defs);
        let op = (if al_truthy(&(in_)) { xa_air_inst_op(in_) } else { None });
        let as_ = (if al_truthy(&(in_)) { xa_air_inst_args(in_) } else { None });
        if al_truthy(&(xa_be_x64_fpx_avx_read_p(head(a), defs))) {
            1
        } else if (((op == "l.eq") || (op == "l.ne")) &&
            (((head(as_) == vec![sym("imm-i"), 0]) &&
                    al_truthy(&(xa_be_x64_fpx_avx_read_p(nth(1, as_), defs)))) ||
                ((nth(1, as_) == vec![sym("imm-i"), 0]) &&
                    al_truthy(&(xa_be_x64_fpx_avx_read_p(head(as_), defs)))))) {
            if (op == "l.ne") {
                1
            } else {
                2
            }
        } else {
            None
        }
    }
}

/// Compute reachability after removing feature-true edges. Handler entries are independent conservative roots.
// local
fn xa_be_x64_fpx_unproven(wl: Val, seen: Val, bs: Val, bi: Val, defs: Val) -> Val {
    if wl.is_none() {
        seen
    } else {
        let b = head(wl);
        if al_truthy(&(xa_sb_get_val(b, seen))) {
            xa_be_x64_fpx_unproven(tail(wl), seen, bs, bi, defs)
        } else {
            let blk = xa_air_v_blk_at(bs, b);
            let tm = xa_air_blk_term(blk);
            let edge = xa_be_x64_fpx_guard_edge(tm, defs);
            let succ = if al_truthy(&(edge)) {
                {
                    let r = nth(al_wrap((3 - edge)), xa_air_term_args(tm));
                    let k = xa_sb_get_val(xa_air_v_op_arg1(r), bi);
                    let is = xa_air_blk_insts(blk);
                    let old = (if k.is_none() { None } else { vec![k] });
                    xa_air_opt_blk_succs_insts(
                        is,
                        0,
                        xa_air_v_ninsts(is),
                        bi,
                        old,
                        None,
                        (if al_truthy(&(old)) { 1 } else { 0 })
                    )
                }
            } else {
                xa_air_opt_blk_succs(blk, bi)
            };
            xa_be_x64_fpx_unproven(xa_append_fast(succ, tail(wl)), xa_sb_put(b, true, seen), bs, bi, defs)
        }
    }
}

/// Seed all exceptional entries, even if their only normal predecessor holds a proof.
// local
fn xa_be_x64_fpx_entries(bs: Val, b: Val, rev: Val) -> Val {
    if (b >= xa_air_v_nblks(bs)) {
        rev
    } else {
        xa_be_x64_fpx_entries(bs, al_wrap((b + 1)), if al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(xa_air_v_blk_at(bs, b)), "handler"))) {
            cons(b, rev)
        } else {
            rev
        })
    }
}

/// Record potential address references, independent of guard dominance.
// local
fn xa_be_x64_fpx_symbol_refs(a: Val, rev: Val) -> Val {
    if a.is_none() {
        rev
    } else {
        let o = head(a);
        let tag = xa_air_v_op_tag(o);
        if (al_eq(tag, sym("imm-sym")) || al_eq(tag, sym("imm-data"))) {
            xa_be_x64_fpx_symbol_refs(tail(a), cons(xa_air_v_op_arg1(o), rev))
        } else if al_eq(tag, sym("blk-ref")) {
            xa_be_x64_fpx_symbol_refs(xa_append_fast(xa_air_v_op_arg2(o), tail(a)), rev)
        } else if al_eq(tag, sym("sw-arm")) {
            xa_be_x64_fpx_symbol_refs(cons(xa_air_v_op_arg2(o), tail(a)), rev)
        } else {
            xa_be_x64_fpx_symbol_refs(tail(a), rev)
        }
    }
}

/// Byte width of an AIR `(vec elem n)` type, or 0 for non-vector types.
// local
fn xa_be_x64_fpx_vec_bytes(ty: Val) -> Val {
    if (!al_truthy(&(xa_air_v_vec_type_p(ty)))) {
        0
    } else {
        let e = (nth(1, ty)).to_string();
        let n = nth(2, ty);
        al_wrap((n * (if ((e == "f64") || (e == "i64") || (e == "u64")) { 8 } else { (if ((e == "f32") || (e == "i32") || (e == "u32")) { 4 } else { (if ((e == "i16") || (e == "u16") || (e == "f16")) { 2 } else { (if ((e == "i8") || (e == "u8")) { 1 } else { 0 }) }) }) })))
    }
}

/// True when a runtime AIR instruction uses a 256-bit (32-byte) vector type (AVX2 YMM), requiring `avx2-fma`.
// local
fn xa_be_x64_fpx_avx2_seed_p(ins: Val) -> Val {
    let op = xa_air_inst_op(ins);
    if stringp(op) {
        if (op.len() >= 2) {
            if (al_at(op, 0) == 118) {
                if (al_at(op, 1) == 46) {
                    {
                        let ds = xa_air_inst_dsts(ins);
                        let as_ = xa_air_inst_args(ins);
                        (
                            (pairp(ds) && (xa_be_x64_fpx_vec_bytes(xa_air_v_dst_type(head(ds))) == 32)) ||
                            (
                                pairp(as_) &&
                                (
                                    al_eq(xa_air_v_op_tag(head(as_)), sym("imm-type")) &&
                                    (xa_be_x64_fpx_vec_bytes(xa_air_v_op_arg1(head(as_))) == 32)
                                )
                            )
                        )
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

/// Collect seeds, unproven direct calls, and forbidden address references from one program point.
// local
fn xa_be_x64_fpx_summary_op(op: Val, a: Val, ins: Val, unproven: Val, runtime: Val, r: Val) -> Val {
    let rt = ((op == "call.rt") || (op == "tailcall.rt"));
    let direct = if al_truthy(&(rt)) {
        rt
    } else {
        ((op == "call") || ((op == "call.u") || ((op == "tailcall") || (op == "tailcall.u"))))
    };
    let target = (if al_truthy(&(direct)) { xa_air_v_callee_name(a) } else { None });
    let seed = if al_truthy(&(unproven)) {
        if al_truthy(&(ins)) {
            if (xa_be_x64_fpx_width(ins) == 32) {
                true
            } else {
                (if al_truthy(&(runtime)) { xa_be_x64_fpx_avx2_seed_p(ins) } else { None })
            }
        } else {
            None
        }
    } else {
        None
    };
    let cl = if al_truthy(&(unproven)) {
        (if al_truthy(&((if al_truthy(&(rt)) { rt } else { runtime }))) { target } else { None })
    } else {
        None
    };
    let refs = xa_be_x64_fpx_symbol_refs((if al_truthy(&(target)) { tail(a) } else { a }), al_at(r, 2));
    if (al_truthy(&(seed)) || al_truthy(&(cl)) || (!(al_eq(refs, al_at(r, 2))))) {
        vec![
            al_or(al_at(r, 0), || seed),
            (if al_truthy(&(cl)) { cons(target, al_at(r, 1)) } else { al_at(r, 1) }),
            refs
        ]
    } else {
        r
    }
}

/// Build the precondition summary without trusting labels, routine suffixes or already attached fpre attributes.
// local
fn xa_be_x64_fpx_summary_walk(bs: Val, b: Val, i: Val, unproven: Val, reachable: Val, runtime: Val, r: Val) -> Val {
    if (b >= xa_air_v_nblks(bs)) {
        r
    } else {
        let blk = xa_air_v_blk_at(bs, b);
        let is = xa_air_blk_insts(blk);
        let u = if reachable.is_none() {
            true
        } else {
            al_or(xa_sb_get_val(b, unproven), || (!(al_truthy(&(xa_sb_get_val(b, reachable))))))
        };
        if (i >= xa_air_v_ninsts(is)) {
            let tm = xa_air_blk_term(blk);
            xa_be_x64_fpx_summary_walk(bs, al_wrap((b + 1)), 0, unproven, reachable, runtime, xa_be_x64_fpx_summary_op(xa_air_term_op(tm), xa_air_term_args(tm), None, u, runtime, r))
        } else {
            let in_ = xa_air_v_inst_at(is, i);
            xa_be_x64_fpx_summary_walk(bs, b, al_wrap((i + 1)), unproven, reachable, runtime, xa_be_x64_fpx_summary_op(xa_air_inst_op(in_), xa_air_inst_args(in_), in_, u, runtime, r))
        }
    }
}

/// Derive a conservative feature requirement even for dead code, which is still selected and may be emitted.
// local
fn xa_be_x64_fpx_summary(fn_: Val, info: Val, runtime: Val) -> Val {
    let bs = xa_air_fn_blocks(fn_);
    let initial = vec![None, None, None];
    if ((tail(info) & 4) == 0) {
        xa_be_x64_fpx_summary_walk(bs, 0, 0, None, None, runtime, initial)
    } else {
        let bi = xa_air_fn_blkidx(fn_);
        let entries = xa_be_x64_fpx_entries(bs, 0, vec![0]);
        let reachable = xa_be_x64_fpx_unproven(entries, HashMap::new(), bs, bi, None);
        let u = xa_be_x64_fpx_unproven(entries, HashMap::new(), bs, bi, head(info));
        xa_be_x64_fpx_summary_walk(bs, 0, 0, u, reachable, runtime, initial)
    }
}

/// Summarize all internal runtime bodies before computing the backwards closure of unguarded calls.
// local
fn xa_be_x64_fpx_summaries(fns: Val, rev: Val) -> Val {
    if fns.is_none() {
        rev
    } else {
        let orig = head(fns);
        let fn_ = xa_be_x64_fpx_fold(orig);
        let info = xa_be_x64_fpx_defs(xa_air_fn_blocks(fn_), 0, 0, None, 0);
        xa_be_x64_fpx_summaries(tail(fns), cons(cons(orig, xa_be_x64_fpx_summary(fn_, info, true)), rev))
    }
}

/// Find a referenced member of the current closure, or nil.
// local
fn xa_be_x64_fpx_member(xs: Val, members: Val) -> Val {
    if xs.is_none() {
        None
    } else if al_truthy(&(xa_sb_get_val(head(xs), members))) {
        head(xs)
    } else {
        xa_be_x64_fpx_member(tail(xs), members)
    }
}

/// One monotone pass adds direct FMA seeds and callers whose unproven paths already reach a seed.
// local
fn xa_be_x64_fpx_grow(rows: Val, p: Val) -> Val {
    if rows.is_none() {
        p
    } else {
        let r = tail(head(rows));
        let nm = xa_air_fn_name(head(head(rows)));
        xa_be_x64_fpx_grow(tail(rows), if (al_truthy(&(al_at(r, 0))) || al_truthy(&(xa_be_x64_fpx_member(al_at(r, 1), p)))) {
            xa_sb_put(nm, true, p)
        } else {
            p
        })
    }
}

/// Finish the closure; an address use or alternate/external entry invalidates a computed precondition.
// local
fn xa_be_x64_fpx_close(rows: Val, p: Val) -> Val {
    let next = xa_be_x64_fpx_grow(rows, p);
    if (p.len() == next.len()) {
        next
    } else {
        xa_be_x64_fpx_close(rows, next)
    }
}

/// Refuse any address reference to a restricted entry, including pointers held in runtime data.
// local
fn xa_be_x64_fpx_data_check(tree: Val, p: Val, stk: Val) -> Val {
    if pairp(tree) {
        xa_be_x64_fpx_data_check(head(tree), p, cons(tail(tree), stk))
    } else if ((stringp(tree) || symbolp(tree)) && al_truthy(&(xa_sb_get_val(tree.to_string(), p)))) {
        panic!("{}", concat("address taken for restricted x64 runtime entry: ", tree.to_string()));
    } else if stk.is_none() {
        true
    } else {
        xa_be_x64_fpx_data_check(head(stk), p, tail(stk))
    }
}

/// Public entry families are ineligible for a caller-only proof, even if not currently referenced by a wrapper.
// local
fn xa_be_x64_fpx_private_label_p(nm: Val) -> Val {
    if stringp(nm) {
        if al_truthy(&(string_eq_at(nm, 0, "rt_"))) {
            (!(al_truthy(&(string_eq_at(nm, 0, "rt_b_"))) ||
                al_truthy(&(string_eq_at(nm, 0, "rt_fbip_"))) ||
                al_truthy(&(string_eq_at(nm, 0, "rt_lib_"))) ||
                al_truthy(&(string_eq_at(nm, 0, "rt_clo_")))))
        } else {
            None
        }
    } else {
        None
    }
}

/// Delay whole-runtime lookup for user functions that cannot reference any eligible internal label.
// local
fn xa_be_x64_fpx_any_private_p(xs: Val) -> Val {
    if pairp(xs) {
        al_or(xa_be_x64_fpx_private_label_p(head(xs)), || xa_be_x64_fpx_any_private_p(tail(xs)))
    } else {
        None
    }
}

/// Check alternate entry aliases and all references that could bypass the proven direct-call closure.
// local
fn xa_be_x64_fpx_check_rows(rows: Val, p: Val) -> Val {
    if rows.is_none() {
        true
    } else {
        let fn_ = head(head(rows));
        let r = tail(head(rows));
        let attrs = xa_air_fn_attrs(fn_);
        let nm = xa_air_fn_name(fn_);
        let bad = xa_be_x64_fpx_member(al_at(r, 2), p);
        if (al_truthy(&(bad)) ||
            (al_truthy(&(xa_sb_get_val(nm, p))) &&
                (al_truthy(&(xa_air_v_has_attr_p(attrs, "entry"))) ||
                    al_truthy(&(xa_air_v_has_attr_p(attrs, "export"))) ||
                    al_truthy(&(xa_air_v_has_attr_p(attrs, "export-c"))) ||
                    (!al_truthy(&(xa_be_x64_fpx_private_label_p(nm))))))) {
            panic!("{}", concat("external or address-taken restricted x64 runtime entry: ", (if al_truthy(&(bad)) { bad } else { nm })));
        } else {
            xa_be_x64_fpx_check_rows(tail(rows), p)
        }
    }
}

/// Compute allowed internal preconditions once over the complete lowered runtime, never one template at a time.
pub fn xa_be_x64_fpx_preconds(rt_mod: Val) -> Val {
    let rows = xa_be_x64_fpx_summaries(xa_air_mod_funcs(rt_mod), None);
    let p = xa_be_x64_fpx_close(rows, HashMap::new());
    let root = xa_be_x64_fpx_member(xa_append_fast(xa_air_rt_shake_core_roots(), xa_air_rt_compact_lib_core_roots()), p);
    let _r = if al_truthy(&(root)) {
        panic!("{}", concat("unguarded x64 runtime root: ", root))
    } else {
        xa_be_x64_fpx_check_rows(rows, p)
    };
    let _d = xa_be_x64_fpx_data_check(xa_air_mod_data(rt_mod), p, None);
    p
}

/// Re-coalesce newly split block fragments `cur` back to `prev` so no alloc-batch span crosses an FPX split/call.
// local
fn xa_be_x64_fpx_fix_batches(cur: Val, prev: Val, acc: Val) -> Val {
    if al_eq(cur, prev) {
        xa_rev_prepend(acc, prev)
    } else {
        xa_be_x64_fpx_fix_batches(tail(cur), prev, cons(head(xa_air_opt_l_coalesce_blk(head(cur))), acc))
    }
}

/// Rebuild split blocks in original order; `flags` names the feature each dispatch kind reads at its own guard.
// local
fn xa_be_x64_fpx_rewrite_blocks(bs: Val, b: Val, fn_: Val, flags: Val, n: Val, rev: Val) -> Val {
    if (b >= xa_air_v_nblks(bs)) {
        xa_air_list_to_vec(reverse(rev))
    } else {
        let blk = xa_air_v_blk_at(bs, b);
        let is = xa_air_blk_insts(blk);
        let r = xa_be_x64_fpx_rewrite(xa_be_x64_vec_to_list(is), fn_, blk, flags, n, None, rev);
        let rev1 = al_at(r, 1);
        let rev2 = if (pairp(rev1) &&
                (!(al_eq(tail(rev1), rev))) &&
                al_truthy(&(xa_air_opt_l_has_batch_attr_p(is, 0, is.len())))) {
            xa_be_x64_fpx_fix_batches(rev1, rev, None)
        } else {
            rev1
        };
        xa_be_x64_fpx_rewrite_blocks(bs, al_wrap((b + 1)), fn_, flags, al_at(r, 0), rev2)
    }
}

/// Generate a canonical RIP read, in an internal selector shared with the folded runtime reads.
// local
fn xa_be_x64_fpx_read(dst: Val, feature: Val) -> Val {
    xa_air_mk_inst(
        vec![vec![dst, "i64"]],
        "l.cpu.has",
        vec![vec![sym("imm-sym"), feature]],
        None,
        None,
        None
    )
}

/// Reuse the checked whole-runtime result embedded in generated shards; a template-free build derives it live.
pub fn xa_be_x64_fpx_user_table() -> Val {
    let p = xa_air_m4b_tmpl_fpre_only(xa_air_m4b_tmpl_texts(), HashMap::new());
    if (p.len() == 0) {
        xa_air_rt_fpre_table()
    } else {
        p
    }
}

/// Zero-alloc tail-recursive operand scan: true iff any operand (including blk-ref/sw-arm) names a private `rt_*` symbol.
// local
fn xa_be_x64_fpx_args_priv_p(args: Val, rem: Val) -> bool {
    if (!pairp(args)) {
        if rem.is_none() {
            None
        } else {
            xa_be_x64_fpx_args_priv_p(head(rem), tail(rem))
        }
    } else {
        let o = head(args);
        let tag = (if pairp(o) { head(o) } else { None });
        if (al_eq(tag, sym("imm-sym")) || al_eq(tag, sym("imm-data"))) {
            let nm = xa_air_v_op_arg1(o);
            if al_truthy(&(xa_be_x64_fpx_private_label_p((if stringp(nm) { nm } else { nm.to_string() })))) {
                true
            } else {
                xa_be_x64_fpx_args_priv_p(tail(args), rem)
            }
        } else if al_eq(tag, sym("blk-ref")) {
            let a2 = xa_air_v_op_arg2(o);
            if pairp(a2) {
                xa_be_x64_fpx_args_priv_p(a2, (if pairp(tail(args)) { cons(tail(args), rem) } else { rem }))
            } else {
                xa_be_x64_fpx_args_priv_p(tail(args), rem)
            }
        } else if al_eq(tag, sym("sw-arm")) {
            let br = xa_air_v_op_arg2(o);
            let a2 = (if (pairp(br) && al_eq(head(br), sym("blk-ref"))) { xa_air_v_op_arg2(br) } else { None });
            if pairp(a2) {
                xa_be_x64_fpx_args_priv_p(a2, (if pairp(tail(args)) { cons(tail(args), rem) } else { rem }))
            } else {
                xa_be_x64_fpx_args_priv_p(tail(args), rem)
            }
        } else {
            xa_be_x64_fpx_args_priv_p(tail(args), rem)
        }
    }
}

/// True when `op` can trigger FP feature legalization or cached-flag folding.
// local
fn xa_be_x64_fpx_op_interesting_p(op0: Val) -> Val {
    let op = (if stringp(op0) { op0 } else { op0.to_string() });
    if (op.len() >= 5) {
        {
            let c0 = al_at(op, 0);
            let c2 = al_at(op, 2);
            (
                (
                    (c0 == 118) &&
                    ((c2 == 102) && ((op == "v.fma") || ((op == "v.f16.widen") || (op == "v.f16.narrow"))))
                ) ||
                (
                    (c0 == 108) &&
                    (
                        (
                            (c2 == 102) &&
                            (
                                (op == "l.fma") ||
                                (
                                    (op == "l.fmsub") ||
                                    (
                                        (op == "l.f16.widen") ||
                                        ((op == "l.f16.narrow") || ((op == "l.ffloor") || ((op == "l.fceil") || (op == "l.ftrunc"))))
                                    )
                                )
                            )
                        ) ||
                        (((c2 == 99) && (op == "l.cpu.has")) || ((c2 == 115) && (op == "l.sym.addr")))
                    )
                )
            )
        }
    } else {
        None
    }
}

/// One-pass zero-alloc gate for non-runtime user functions: returns t only when an FPX op or private `rt_*` symbol exists.
// local
fn xa_be_x64_fpx_user_needs_p(bs: Val, b: i64, nb: i64, is: Val, i: i64, ni: i64) -> bool {
    if (i < ni) {
        let in_ = al_vec_ref(is, i);
        let op = xa_air_inst_op(in_);
        if (al_truthy(&(xa_be_x64_fpx_op_interesting_p(op))) ||
            al_truthy(&(xa_be_x64_fpx_args_priv_p(xa_air_inst_args(in_), None)))) {
            true
        } else {
            xa_be_x64_fpx_user_needs_p(bs, b, nb, is, al_wrap((i + 1)), ni)
        }
    } else if (b >= nb) {
        None
    } else {
        let blk = al_vec_ref(bs, b);
        let tm = xa_air_blk_term(blk);
        if ((!tm.is_none()) && al_truthy(&(xa_be_x64_fpx_args_priv_p(xa_air_term_args(tm), None)))) {
            true
        } else {
            let nis = xa_air_blk_insts(blk);
            xa_be_x64_fpx_user_needs_p(bs, al_wrap((b + 1)), nb, nis, 0, nis.len())
        }
    }
}

/// Legalize final x86 AIR before MIR. Only trusted runtime compilation can inherit a computed precondition.
pub fn xa_be_x64_legalize_fpx(orig: Val, p: Val, runtime: Val) -> Val {
    let bs0 = xa_air_fn_blocks(orig);
    if (runtime.is_none() &&
        p.is_none() &&
        (!(al_truthy(&(xa_be_x64_fpx_user_needs_p(bs0, 0, xa_air_v_nblks(bs0), None, 0, 0)))))) {
        orig
    } else {
        let fn_ = xa_be_x64_fpx_fold(orig);
        let bs = xa_air_fn_blocks(fn_);
        let d = xa_be_x64_fpx_defs(bs, 0, 0, None, 0);
        let mask = (tail(d) & 11);
        let r = xa_be_x64_fpx_summary(fn_, d, runtime);
        let nm = xa_air_fn_name(fn_);
        let fp = (if (al_truthy(&(p)) || al_truthy(&(runtime))) { p } else { (if (al_truthy(&(xa_be_x64_fpx_any_private_p(al_at(r, 1)))) ||
            al_truthy(&(xa_be_x64_fpx_any_private_p(al_at(r, 2))))) { xa_be_x64_fpx_user_table() } else { None }) });
        let own = if al_truthy(&(runtime)) {
            (if al_truthy(&(fp)) { xa_sb_get_val(nm, fp) } else { None })
        } else {
            None
        };
        let bad = (if al_truthy(&(fp)) { xa_be_x64_fpx_member(al_at(r, 2), fp) } else { None });
        let need = al_or(
            al_at(r, 0),
            || (if al_truthy(&(fp)) { xa_be_x64_fpx_member(al_at(r, 1), fp) } else { None })
        );
        let _check = if (al_truthy(&(bad)) || (al_truthy(&(need)) && (!al_truthy(&(own))))) {
            panic!("{}", concat("unproven x64 FP feature in ", nm))
        } else {
            true
        };
        let marked = if al_truthy(&(own)) {
            xa_air_mk_fn(
                nm,
                xa_air_fn_params(fn_),
                xa_air_fn_rets(fn_),
                xa_air_fn_effects(fn_),
                xa_air_fn_caps(fn_),
                bs,
                xa_air_fn_valtbl(fn_),
                xa_air_fn_valord(fn_),
                xa_air_fn_blkidx(fn_),
                cons(vec!["fpre", "avx2-fma"], xa_air_fn_attrs(fn_))
            )
        } else {
            fn_
        };
        if (mask == 0) {
            marked
        } else {
            xa_air_opt_rebuild_fn(
                marked,
                xa_be_x64_fpx_rewrite_blocks(bs, 0, fn_, vec!["avx2-fma", "f16c", "sse41"], 1, None)
            )
        }
    }
}

/// Lower a scalar `l.fma` / `l.fmsub` instruction `ins` (the lower-blk-insts fast path), with the block codegen
/// context `ctx` (data map, loc map, vmap, frame), onto codegen state `st`.
pub fn xa_be_x64_lower_fma_op(ins: Val, opstr: Val, ctx: Val, st: Val) -> Val {
    let args = xa_air_inst_args(ins);
    let d0 = head(xa_air_inst_dsts(ins));
    let d0_xloc = xa_be_x64_vreg_loc(xa_air_v_dst_name(d0), al_at(ctx, 2), al_at(ctx, 3), al_at(ctx, 4));
    xa_be_x64_fpx_require(ins, "fma3");
    xa_be_x64_emit_hw_fma_ex(
        None,
        (opstr == "l.fmsub"),
        xa_air_v_dst_type(d0).to_string(),
        d0_xloc,
        head(args),
        nth(1, args),
        nth(2, args),
        al_at(ctx, 2),
        al_at(ctx, 3),
        al_at(ctx, 4),
        al_at(ctx, 1),
        st
    )
}

/// Fail closed if a native op reaches isel without the backend's dispatch marker.
pub fn xa_be_x64_fpx_require(ins: Val, marker: Val) -> Val {
    if al_truthy(&(xa_air_v_has_attr_p(xa_air_inst_attrs(ins), marker))) {
        true
    } else {
        panic!("{}", concat("unlegalized x64 FP operation: ", xa_air_inst_op(ins)));
    }
}

/// Widen a half of the signed-byte inputs in SSE2, then sum adjacent pairs as wrapping i32 lanes.
// local
fn xa_be_x64_sdot_i8_half(unpack: Val, a: Val, b: Val, st: Val) -> Val {
    let __th_1 = st;
    let __th_2 = xa_be_x64_emit(vec![unpack, a, a], __th_1);
    let __th_3 = xa_be_x64_emit(vec![unpack, b, b], __th_2);
    let __th_4 = xa_be_x64_emit(vec![220, a, 8], __th_3);
    let __th_5 = xa_be_x64_emit(vec![220, b, 8], __th_4);
    xa_be_x64_emit(vec![217, a, b], __th_5)
}

/// Regroup four signed-byte products per output lane using two cross-register shuffles.
// local
fn xa_be_x64_sdot_i8(a: Val, b: Val, hi_a: Val, hi_b: Val, st: Val) -> Val {
    let __th_1 = st;
    let __th_2 = xa_be_x64_emit(vec![152, hi_a, a], __th_1);
    let __th_3 = xa_be_x64_emit(vec![152, hi_b, b], __th_2);
    let __th_4 = xa_be_x64_sdot_i8_half(218, a, b, __th_3);
    let __th_5 = xa_be_x64_sdot_i8_half(219, hi_a, hi_b, __th_4);
    let __th_6 = xa_be_x64_emit(vec![152, b, a], __th_5);
    let __th_7 = xa_be_x64_emit(vec![221, b, hi_a, 136], __th_6);
    let __th_8 = xa_be_x64_emit(vec![221, a, hi_a, 221], __th_7);
    xa_be_x64_emit(vec![154, a, b], __th_8)
}

/// Preserve the low 128 bits of borrowed registers; legacy SSE instructions preserve their high halves.
// local
fn xa_be_x64_sdot_save(xs: Val, off: Val, store_p: Val, st: Val) -> Val {
    if xs.is_none() {
        st
    } else {
        xa_be_x64_sdot_save(tail(xs), al_wrap((off + 16)), store_p, xa_be_x64_emit(
            (if al_truthy(&(store_p)) { vec![98, 4, off, head(xs)] } else { vec![97, head(xs), 4, off] }),
            st
        ))
    }
}

/// Four dot temporaries may need to avoid four live XMM locations, so use a wider pool than ordinary isel. Public:
/// the FP16 narrowing in src/xa_be_x64_isel_b.aln shares it, and a per-module (XAO) build links the two modules.
pub fn xa_be_x64_sdot_temp(avoid: Val) -> Val {
    xa_be_x64_pick_temp_loop(vec![15, 14, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13], avoid)
}

/// Bitmask of XMM/YMM registers assigned to any vreg in frame xloc vector `xm`, or 65535 when `xm` is not a vector.
// local
fn xa_be_x64_sdot_used_xmms(xm: Val, i: i64, n: i64, mask: i64) -> Val {
    if (!vecp(xm)) {
        65535
    } else if (i >= n) {
        mask
    } else {
        let xl = al_vec_ref(xm, i);
        xa_be_x64_sdot_used_xmms(xm, al_wrap((i + 1)), n, if (pairp(xl) && (al_eq(head(xl), sym("xmm")) || al_eq(head(xl), sym("ymm")))) {
            (mask | al_wrap((1 << (tail(xl) & 63))))
        } else {
            mask
        })
    }
}

/// Pick an unused XMM temp outside `avoid` when `free15` holds, falling back to `xa-be-x64-sdot-temp`.
// local
fn xa_be_x64_sdot_pick(pool: Val, avoid: Val, used: i64) -> Val {
    if pool.is_none() {
        xa_be_x64_sdot_temp(avoid)
    } else if ((!(al_truthy(&(xa_be_x64_in_list_p(head(pool), avoid))))) &&
        ((head(pool) == 15) || ((used & al_wrap((1 << (head(pool) & 63)))) == 0))) {
        head(pool)
    } else {
        xa_be_x64_sdot_pick(tail(pool), avoid, used)
    }
}

/// Subset of `temps` that may hold a live or callee-saved XMM value and must be preserved across `v.sdot`.
// local
fn xa_be_x64_sdot_saves(temps: Val, free15: Val, used: i64, acc: Val) -> Val {
    if temps.is_none() {
        reverse(acc)
    } else {
        let r = head(temps);
        xa_be_x64_sdot_saves(tail(temps), free15, used, if (al_truthy(&(free15)) && ((r == 15) || ((used & al_wrap((1 << (r & 63)))) == 0))) {
            acc
        } else {
            cons(r, acc)
        })
    }
}

/// Lower a signed dot without clobbering a live input, even when the destination aliases the accumulator.
/// On SysV/Android (`xmm15` free, all XMMs caller-saved), picks unallocated XMM temps first to avoid stack spills.
pub fn xa_be_x64_emit_vsdot(dst: Val, args: Val, valtbl: Val, lm: Val, vm: Val, fr: Val, dm: Val, st: Val) -> Val {
    let acc = head(args);
    let a = nth(1, args);
    let b = nth(2, args);
    let i8_p = (nth(0, xa_be_x64_vec_info(xa_air_v_op_type(a, valtbl))) == "i8");
    let avoid = vec![
        xa_be_x64_op_xmm_id(dst),
        xa_be_x64_v_op_xid(acc, lm, vm, fr),
        xa_be_x64_v_op_xid(a, lm, vm, fr),
        xa_be_x64_v_op_xid(b, lm, vm, fr)
    ];
    let free15 = xa_be_x64_xmm_free_p(fr, 15);
    let xm = al_at(fr, 25);
    let used = if al_truthy(&(free15)) {
        xa_be_x64_sdot_used_xmms(xm, 0, (if vecp(xm) { xm.len() } else { 0 }), 0)
    } else {
        65535
    };
    let pool = vec![15, 14, 13, 12, 11, 10, 9, 8, 7, 6, 5, 4, 3, 2, 1, 0];
    let ra = xa_be_x64_sdot_pick(pool, avoid, used);
    let rb = xa_be_x64_sdot_pick(pool, cons(ra, avoid), used);
    let ha = if al_truthy(&(i8_p)) {
        xa_be_x64_sdot_pick(pool, cons(rb, cons(ra, avoid)), used)
    } else {
        None
    };
    let hb = if al_truthy(&(i8_p)) {
        xa_be_x64_sdot_pick(pool, cons(ha, cons(rb, cons(ra, avoid))), used)
    } else {
        None
    };
    let temps = (if al_truthy(&(i8_p)) { vec![ra, rb, ha, hb] } else { vec![ra, rb] });
    let saves = xa_be_x64_sdot_saves(temps, free15, used, None);
    let nb = al_wrap((xa_list_len(saves) * 16));
    let s00 = if (nb > 0) {
        {
            let __th_1 = st;
            let __th_2 = xa_be_x64_emit(vec![12, 4, nb], __th_1);
            xa_be_x64_sdot_save(saves, 0, true, __th_2)
        }
    } else {
        st
    };
    let s0 = {
        let __th_1 = s00;
        let __th_2 = xa_be_x64_load_op_xmm(a, ra, lm, vm, fr, dm, __th_1);
        xa_be_x64_load_op_xmm(b, rb, lm, vm, fr, dm, __th_2)
    };
    let s1 = if al_truthy(&(i8_p)) {
        xa_be_x64_sdot_i8(ra, rb, ha, hb, s0)
    } else {
        xa_be_x64_emit(vec![217, ra, rb], s0)
    };
    let s2 = {
        let __th_1 = s1;
        let __th_2 = xa_be_x64_load_op_xmm(acc, rb, lm, vm, fr, dm, __th_1);
        let __th_3 = xa_be_x64_emit(vec![154, ra, rb], __th_2);
        xa_be_x64_store_xmm(dst, ra, fr, __th_3)
    };
    if (nb > 0) {
        let __th_1 = s2;
        let __th_2 = xa_be_x64_sdot_save(saves, 0, None, __th_1);
        xa_be_x64_emit(vec![11, 4, nb], __th_2)
    } else {
        s2
    }
}

/// Text of `(rt-air-v1 ...)` appended to an x86-64 MIR dump, or "" for dump-only mode without a linked image.
pub fn xa_be_x64_mir_dump_rt_air(lmod: Val) -> Val {
    if (vecp(lmod) && (lmod.len() > 0) && al_eq(al_at(lmod, 0), sym("rt-air-ctx"))) {
        xa_m4b_build_rt_air_v1(lmod)
    } else {
        ""
    }
}

