// [Alien pure view (rust) | 119 fns, 0 structs | 0 effectful]
// effects: pmap=1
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
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Name of one parameter spec (a symbol, or `(name type ...)`), or nil for `&`-markers and destructuring patterns.
pub fn xa_dwl_param_name(p: Val) -> Val {
    if symbolp(p) {
        let n = symbol_to_string(p);
        if ((n.len() == 0) || (al_at(n, 0) == 38)) {
            None
        } else {
            n
        }
    } else if (pairp(p) && symbolp(head(p))) {
        xa_dwl_param_name(head(p))
    } else {
        None
    }
}

/// True when a type-table parameter type is an FP/SIMD type (passed in xmm/v0..v7 rather than GPRs; aliases are
/// already resolved there; a refinement keeps the base type at its head).
pub fn xa_dwl_f64_type_p(ty: Val) -> Val {
    if stringp(ty) {
        (
            (ty == "f64") ||
            (
                (ty == "f32") ||
                (
                    (ty == "f64x2") ||
                    (
                        (ty == "f32x4") ||
                        ((ty == "i64x2") || ((ty == "i32x4") || ((ty == "i16x8") || (ty == "i8x16"))))
                    )
                )
            )
        )
    } else if symbolp(ty) {
        xa_dwl_f64_type_p(symbol_to_string(ty))
    } else if pairp(ty) {
        xa_dwl_f64_type_p(head(ty))
    } else {
        None
    }
}

/// True when function `name` has an `f64` parameter according to the type table `ftypes` (name -> `(ptypes . rtype)`).
pub fn xa_dwl_f64_fn_p(name: Val, ftypes: Val) -> Val {
    let hit = (if ftypes.is_none() { None } else { xa_sb_get(name, ftypes) });
    if pairp(hit) {
        (if pairp(tail(hit)) { xa_dwl_any_f64_p(head(tail(hit))) } else { None })
    } else {
        None
    }
}

/// True when a parameter type list holds an `f64`.
pub fn xa_dwl_any_f64_p(tys: Val) -> Val {
    if (!pairp(tys)) {
        None
    } else if al_truthy(&(xa_dwl_f64_type_p(head(tys)))) {
        true
    } else {
        xa_dwl_any_f64_p(tail(tys))
    }
}

/// Parameter names of the function table entry `rec`, or nil (none, or not describable).
pub fn xa_dwl_params(rec: Val) -> Val {
    if (pairp(rec) && pairp(tail(rec)) && pairp(tail(tail(rec)))) {
        xa_dwl_params_loop(nth(2, rec), None)
    } else {
        None
    }
}

/// Collect the names of the parameter specs `ps`; nil as soon as one cannot be described.
pub fn xa_dwl_params_loop(ps: Val, acc: Val) -> Val {
    if ps.is_none() {
        reverse(acc)
    } else if (!pairp(ps)) {
        None
    } else {
        let n = xa_dwl_param_name(head(ps));
        if n.is_none() {
            None
        } else {
            xa_dwl_params_loop(tail(ps), cons(n, acc))
        }
    }
}

/// Bitmask of bits `0..min(n,30)-1` for loop-invariant parameter tracking.
pub fn xa_dwl_inv_all_mask(n: Val) -> Val {
    let c = (if (n < 30) { n } else { 30 });
    if (c <= 0) {
        0
    } else {
        al_wrap((al_wrap((1 << (c & 63))) - 1))
    }
}

/// Index of parameter name `nm` in `pnames` starting at `k`, or -1 when absent.
pub fn xa_dwl_param_idx(nm: Val, pnames: Val, k: Val) -> Val {
    if pnames.is_none() {
        -1
    } else if (nm == head(pnames)) {
        k
    } else {
        xa_dwl_param_idx(nm, tail(pnames), al_wrap((k + 1)))
    }
}

/// Add one bound parameter/variable name from pattern `pat` into shadow map `sh`.
pub fn xa_dwl_sh_add_pat(pat: Val, sh: Val) -> Val {
    if symbolp(pat) {
        map_put(sh, symbol_to_string(pat), true)
    } else if (pairp(pat) && symbolp(head(pat))) {
        map_put(sh, symbol_to_string(head(pat)), true)
    } else {
        sh
    }
}

/// Add every bound name in parameter/variable list `ps` into shadow map `sh`.
pub fn xa_dwl_sh_add_list(ps: Val, sh: Val) -> Val {
    if (!pairp(ps)) {
        sh
    } else {
        xa_dwl_sh_add_list(tail(ps), xa_dwl_sh_add_pat(head(ps), sh))
    }
}

/// Push each expression in `es` paired with shadow map `sh` onto worklist `wl`.
pub fn xa_dwl_inv_push_exprs(es: Val, sh: Val, wl: Val) -> Val {
    if (!pairp(es)) {
        wl
    } else {
        xa_dwl_inv_push_exprs(tail(es), sh, cons(cons(head(es), sh), wl))
    }
}

/// Push `let` binding init expressions under outer `sh` and collect bound names into `sh1`: `(wl . sh1)`.
pub fn xa_dwl_inv_push_let(bnds: Val, sh: Val, wl: Val, sh1: Val) -> Val {
    if (!pairp(bnds)) {
        cons(wl, sh1)
    } else {
        let b = head(bnds);
        if pairp(b) {
            xa_dwl_inv_push_let(tail(bnds), sh, xa_dwl_inv_push_exprs(tail(b), sh, wl), xa_dwl_sh_add_pat(head(b), sh1))
        } else {
            xa_dwl_inv_push_let(tail(bnds), sh, wl, xa_dwl_sh_add_pat(b, sh1))
        }
    }
}

/// Push `let*` binding init expressions sequentially under cumulative `sh`: `(wl . sh1)`.
pub fn xa_dwl_inv_push_letstar(bnds: Val, sh: Val, wl: Val) -> Val {
    if (!pairp(bnds)) {
        cons(wl, sh)
    } else {
        let b = head(bnds);
        if pairp(b) {
            xa_dwl_inv_push_letstar(tail(bnds), xa_dwl_sh_add_pat(head(b), sh), xa_dwl_inv_push_exprs(tail(b), sh, wl))
        } else {
            xa_dwl_inv_push_letstar(tail(bnds), xa_dwl_sh_add_pat(b, sh), wl)
        }
    }
}

/// Push `case` clause bodies (skipping datum tags) under `sh` onto `wl`.
pub fn xa_dwl_inv_push_case(cls: Val, sh: Val, wl: Val) -> Val {
    if (!pairp(cls)) {
        wl
    } else {
        let c = head(cls);
        xa_dwl_inv_push_case(tail(cls), sh, (if pairp(c) { xa_dwl_inv_push_exprs(tail(c), sh, wl) } else { wl }))
    }
}

/// Push `cond` clause expressions under `sh` onto `wl`.
pub fn xa_dwl_inv_push_cond(cls: Val, sh: Val, wl: Val) -> Val {
    if (!pairp(cls)) {
        wl
    } else {
        let c = head(cls);
        xa_dwl_inv_push_cond(tail(cls), sh, (if pairp(c) { xa_dwl_inv_push_exprs(c, sh, wl) } else { wl }))
    }
}

/// Clear bit `k` in `inv` for every self-call argument that is not the unshadowed parameter `p_k` (0 on arity mismatch).
pub fn xa_dwl_inv_check_call(args: Val, pnames: Val, k: Val, sh: Val, inv: Val) -> Val {
    if (args.is_none() && pnames.is_none()) {
        inv
    } else if ((!pairp(args)) || (!pairp(pnames))) {
        0
    } else {
        let a = head(args);
        let pn = head(pnames);
        let same = (symbolp(a) && ((symbol_to_string(a) == pn) && (!sh.contains_key(pn))));
        let inv1 = (if (al_truthy(&(same)) || (k >= 30)) { inv } else { (inv & (xa_dwl_bit(k) ^ 1073741823)) });
        xa_dwl_inv_check_call(tail(args), tail(pnames), al_wrap((k + 1)), sh, inv1)
    }
}

/// Iterative tail-recursive AST walk computing `(inv-mask . mut-mask)` for function `fname` with `pnames`.
/// A parameter stays in `inv-mask` only if never `setq`'d and passed unchanged in every self-call; fails closed.
pub fn xa_dwl_inv_walk(wl: Val, fname: Val, pnames: Val, inv: Val, mut_: Val) -> Val {
    if wl.is_none() {
        cons(inv, mut_)
    } else {
        let item = head(wl);
        let expr = head(item);
        let sh = tail(item);
        let rest = tail(wl);
        if (!pairp(expr)) {
            xa_dwl_inv_walk(rest, fname, pnames, inv, mut_)
        } else if symbolp(head(expr)) {
            let hn = string_downcase(symbol_to_string(head(expr)));
            let args = tail(expr);
            if (hn == "quote") {
                xa_dwl_inv_walk(rest, fname, pnames, inv, mut_)
            } else if ((hn == "setq") || (hn == "__xa_setq")) {
                let vs = (if (pairp(args) && symbolp(head(args))) { symbol_to_string(head(args)) } else { None });
                let idx = (if ((!vs.is_none()) && (!sh.contains_key(vs))) { xa_dwl_param_idx(vs, pnames, 0) } else { -1 });
                let bit = (if ((idx >= 0) && (idx < 30)) { xa_dwl_bit(idx) } else { 0 });
                let inv1 = (inv & (bit ^ 1073741823));
                let mut1 = (mut_ | bit);
                let wl1 = (if pairp(args) { xa_dwl_inv_push_exprs(tail(args), sh, rest) } else { rest });
                xa_dwl_inv_walk(wl1, fname, pnames, inv1, mut1)
            } else if ((hn == "let") || (hn == "par-let")) {
                if pairp(args) {
                    let lr = xa_dwl_inv_push_let(head(args), sh, rest, sh);
                    let wl1 = xa_dwl_inv_push_exprs(tail(args), tail(lr), head(lr));
                    xa_dwl_inv_walk(wl1, fname, pnames, inv, mut_)
                } else {
                    xa_dwl_inv_walk(rest, fname, pnames, inv, mut_)
                }
            } else if (hn == "let*") {
                if pairp(args) {
                    let lr = xa_dwl_inv_push_letstar(head(args), sh, rest);
                    let wl1 = xa_dwl_inv_push_exprs(tail(args), tail(lr), head(lr));
                    xa_dwl_inv_walk(wl1, fname, pnames, inv, mut_)
                } else {
                    xa_dwl_inv_walk(rest, fname, pnames, inv, mut_)
                }
            } else if ((hn == "lambda") || (hn == "fn")) {
                if pairp(args) {
                    let wl1 = xa_dwl_inv_push_exprs(tail(args), xa_dwl_sh_add_list(head(args), sh), rest);
                    xa_dwl_inv_walk(wl1, fname, pnames, inv, mut_)
                } else {
                    xa_dwl_inv_walk(rest, fname, pnames, inv, mut_)
                }
            } else if ((hn == "mv-let") || (hn == "bind") || (hn == "multiple-value-bind")) {
                if (pairp(args) && pairp(tail(args))) {
                    let wl1 = cons(cons(head(tail(args)), sh), rest);
                    let wl2 = xa_dwl_inv_push_exprs(tail(tail(args)), xa_dwl_sh_add_list(head(args), sh), wl1);
                    xa_dwl_inv_walk(wl2, fname, pnames, inv, mut_)
                } else {
                    xa_dwl_inv_walk(rest, fname, pnames, inv, mut_)
                }
            } else if (hn == "case") {
                if pairp(args) {
                    xa_dwl_inv_walk(xa_dwl_inv_push_case(tail(args), sh, cons(cons(head(args), sh), rest)), fname, pnames, inv, mut_)
                } else {
                    xa_dwl_inv_walk(rest, fname, pnames, inv, mut_)
                }
            } else if (hn == "cond") {
                xa_dwl_inv_walk(xa_dwl_inv_push_cond(args, sh, rest), fname, pnames, inv, mut_)
            } else if ((hn == "funcall") || (hn == "apply")) {
                let inv1 = if (pairp(args) &&
                        symbolp(head(args)) &&
                        (string_downcase(symbol_to_string(head(args))) == fname) &&
                        (!sh.contains_key(symbol_to_string(head(args))))) {
                    0
                } else {
                    inv
                };
                xa_dwl_inv_walk(xa_dwl_inv_push_exprs(args, sh, rest), fname, pnames, inv1, mut_)
            } else {
                let inv1 = if ((hn == fname) && (!sh.contains_key(symbol_to_string(head(expr))))) {
                    xa_dwl_inv_check_call(args, pnames, 0, sh, inv)
                } else {
                    inv
                };
                xa_dwl_inv_walk(xa_dwl_inv_push_exprs(args, sh, rest), fname, pnames, inv1, mut_)
            }
        } else {
            xa_dwl_inv_walk(xa_dwl_inv_push_exprs(tail(expr), sh, cons(cons(head(expr), sh), rest)), fname, pnames, inv, mut_)
        }
    }
}

/// Compute `(inv-mask . mut-mask)` for function `fname` from its `funs` record `rec` and `pnames`; fails closed `(0 . 0)`.
pub fn xa_dwl_fn_inv(fname: Val, rec: Val, pnames: Val) -> Val {
    if (stringp(fname) &&
        pairp(rec) &&
        pairp(tail(rec)) &&
        pairp(tail(tail(rec))) &&
        pairp(tail(tail(tail(rec)))) &&
        (!((nth(3, rec)).is_none()))) {
        xa_dwl_inv_walk(vec![cons(nth(3, rec), HashMap::new())], string_downcase(fname), pnames, xa_dwl_inv_all_mask(pnames.len()), 0)
    } else {
        cons(0, 0)
    }
}

/// Mask of the x86-64 registers a call may change: rax, rcx, rdx, rsi, rdi and r8-r11 (rbx, r14 and r15 are
/// preserved, r12, r13, rbp and rsp pinned).
pub fn xa_dwl_call_mask() -> Val {
    4039
}

/// Mask of the AArch64 registers a call may change: x0..x18, x26, x27 and x30 (x19..x25, x28 and x29 survive calls).
pub fn xa_dwl_call_mask_a64() -> Val {
    1275592703
}

/// Bit of hardware register `r`.
pub fn xa_dwl_bit(r: Val) -> Val {
    al_wrap((1 << (r & 63)))
}

/// Bit of AArch64 GPR `r` (0 for xzr/sp = 31).
pub fn xa_dwl_a64_bit(r: Val) -> Val {
    if ((r < 0) || (r >= 31)) {
        0
    } else {
        al_wrap((1 << (r & 63)))
    }
}

/// Write-mask effect for a single AArch64 destination GPR `r` (xzr/sp writes no tracked register).
pub fn xa_dwl_a64_w1(r: Val) -> Val {
    vec![1, xa_dwl_a64_bit(r)]
}

/// ModRM reg field extended by REX.R.
pub fn xa_dwl_reg(m: Val, rex: Val) -> Val {
    (((m >> 3) & 7) | (if ((rex & 4) == 0) { 0 } else { 8 }))
}

/// ModRM rm field extended by REX.B.
pub fn xa_dwl_rm(m: Val, rex: Val) -> Val {
    ((m & 7) | (if ((rex & 1) == 0) { 0 } else { 8 }))
}

/// Register in the low three opcode bits, extended by REX.B.
pub fn xa_dwl_opreg(op: Val, rex: Val) -> Val {
    ((op & 7) | (if ((rex & 1) == 0) { 0 } else { 8 }))
}

/// Write effect on the rm operand: its register when the operand is a register (mod 3), nothing for memory.
pub fn xa_dwl_rm_write(m: Val, rex: Val) -> Val {
    vec![1, (if ((m >> 6) == 3) { xa_dwl_bit(xa_dwl_rm(m, rex)) } else { 0 })]
}

/// Effect of the instruction `[i, end)` of `s` (decoded length known).
pub fn xa_dwl_effect(s: Val, i: Val, end: Val) -> Val {
    xa_dwl_eff_pfx(s, i, end)
}

/// Skip legacy prefixes, then a REX byte, and classify the opcode.
pub fn xa_dwl_eff_pfx(s: Val, i: Val, end: Val) -> Val {
    if (i >= end) {
        vec![4]
    } else {
        let b = al_at(s, i);
        if al_truthy(&(xa_dwc_legacy_pfx_p(b))) {
            xa_dwl_eff_pfx(s, al_wrap((i + 1)), end)
        } else if ((b >= 64) && (b <= 79)) {
            xa_dwl_eff_op(s, al_wrap((i + 1)), end, b)
        } else {
            xa_dwl_eff_op(s, i, end, 0)
        }
    }
}

/// ALU block `00`-`3F`: rows 0-6 write their destination, `cmp` (row 7) writes nothing.
pub fn xa_dwl_eff_alu(op: Val, m: Val, rex: Val) -> Val {
    let lo = (op & 7);
    if (lo >= 6) {
        vec![4]
    } else if ((op & 56) == 56) {
        vec![1, 0]
    } else if (lo < 2) {
        xa_dwl_rm_write(m, rex)
    } else if (lo < 4) {
        vec![1, xa_dwl_bit(xa_dwl_reg(m, rex))]
    } else {
        vec![1, 1]
    }
}

/// Groups `F6`/`F7` (test, not, neg, mul/imul/div/idiv) and `FE`/`FF` (inc, dec, call, jmp, push) by ModRM reg `g`.
pub fn xa_dwl_eff_grp(op: Val, g: Val, m: Val, rex: Val) -> Val {
    if (op < 254) {
        if (g < 2) {
            vec![1, 0]
        } else if (g < 4) {
            xa_dwl_rm_write(m, rex)
        } else {
            vec![1, 5]
        }
    } else if (g < 2) {
        xa_dwl_rm_write(m, rex)
    } else if (g < 4) {
        vec![3]
    } else if (g < 6) {
        vec![0]
    } else if (g == 6) {
        vec![1, 0]
    } else {
        vec![4]
    }
}

/// One-byte opcodes `40`-`FF`.
pub fn xa_dwl_eff_1b(op: Val, m: Val, rex: Val) -> Val {
    let w = (!((rex & 8) == 0));
    let mod3 = ((m >> 6) == 3);
    let reg = xa_dwl_reg(m, rex);
    if ((op >= 80) && (op <= 87)) {
        vec![1, 0]
    } else if ((op >= 88) && (op <= 95)) {
        vec![1, xa_dwl_bit(xa_dwl_opreg(op, rex))]
    } else if ((op == 104) || (op == 106) || (op == 132) || (op == 133) || (op == 168) || (op == 169)) {
        vec![1, 0]
    } else if ((op == 105) || (op == 107) || (op == 138) || (op == 141)) {
        vec![1, xa_dwl_bit(reg)]
    } else if ((op >= 112) && (op <= 127)) {
        vec![1, 0]
    } else if ((op >= 128) && (op <= 131)) {
        if (((m >> 3) & 7) == 7) {
            vec![1, 0]
        } else {
            xa_dwl_rm_write(m, rex)
        }
    } else if ((op == 134) || (op == 135)) {
        vec![1, (xa_dwl_bit(reg) | (if al_truthy(&(mod3)) { xa_dwl_bit(xa_dwl_rm(m, rex)) } else { 0 }))]
    } else if (op == 136) {
        xa_dwl_rm_write(m, rex)
    } else if (op == 137) {
        if (al_truthy(&(mod3)) && al_truthy(&(w))) {
            vec![2, xa_dwl_rm(m, rex), reg]
        } else {
            xa_dwl_rm_write(m, rex)
        }
    } else if (op == 139) {
        if (al_truthy(&(mod3)) && al_truthy(&(w))) {
            vec![2, reg, xa_dwl_rm(m, rex)]
        } else {
            vec![1, xa_dwl_bit(reg)]
        }
    } else if ((op >= 144) && (op <= 151)) {
        let r = xa_dwl_opreg(op, rex);
        if (r == 0) {
            vec![1, 0]
        } else {
            vec![1, (1 | xa_dwl_bit(r))]
        }
    } else if (op == 152) {
        vec![1, 1]
    } else if (op == 153) {
        vec![1, 4]
    } else if ((op >= 176) && (op <= 191)) {
        vec![1, xa_dwl_bit(xa_dwl_opreg(op, rex))]
    } else if ((op == 192) || (op == 193) || ((op >= 208) && (op <= 211)) || (op == 198) || (op == 199)) {
        xa_dwl_rm_write(m, rex)
    } else if ((op == 194) || (op == 195) || (op == 204) || (op == 205) || (op == 233) || (op == 235)) {
        vec![0]
    } else if (op == 201) {
        vec![1, 48]
    } else if (op == 232) {
        vec![3]
    } else if ((op == 246) || (op == 247) || (op == 254) || (op == 255)) {
        xa_dwl_eff_grp(op, ((m >> 3) & 7), m, rex)
    } else {
        vec![4]
    }
}

/// Opcode at `i` (after prefixes and REX `rex`).
pub fn xa_dwl_eff_op(s: Val, i: Val, end: Val, rex: Val) -> Val {
    if (i >= end) {
        vec![4]
    } else {
        let op = al_at(s, i);
        let m = (if (al_wrap((i + 1)) < end) { al_at(s, al_wrap((i + 1))) } else { 0 });
        if (op == 15) {
            xa_dwl_eff_0f(s, al_wrap((i + 1)), end, rex)
        } else if (op < 64) {
            xa_dwl_eff_alu(op, m, rex)
        } else {
            xa_dwl_eff_1b(op, m, rex)
        }
    }
}

/// Two-byte opcodes `0F xx`: the general-register forms used by the code generator and the SSE forms whose only
/// destination is a vector register (or memory or flags).
pub fn xa_dwl_eff_0f(s: Val, i: Val, end: Val, rex: Val) -> Val {
    if (i >= end) {
        vec![4]
    } else {
        let op = al_at(s, i);
        let m = (if (al_wrap((i + 1)) < end) { al_at(s, al_wrap((i + 1))) } else { 0 });
        let reg = xa_dwl_reg(m, rex);
        if (op == 5) {
            vec![1, 2051]
        } else if (op == 11) {
            vec![0]
        } else if ((op == 31) || (op == 163) || ((op >= 128) && (op <= 143))) {
            vec![1, 0]
        } else if (op == 49) {
            vec![1, 5]
        } else if (op == 162) {
            vec![1, 15]
        } else if (((op >= 64) && (op <= 79)) ||
            (op == 175) ||
            (op == 182) ||
            (op == 183) ||
            (op == 190) ||
            (op == 191) ||
            (op == 188) ||
            (op == 189) ||
            (op == 184) ||
            (op == 44) ||
            (op == 45) ||
            (op == 80) ||
            (op == 197) ||
            (op == 215)) {
            vec![1, xa_dwl_bit(reg)]
        } else if (((op >= 144) && (op <= 159)) ||
            (op == 171) ||
            (op == 179) ||
            (op == 187) ||
            (op == 164) ||
            (op == 165) ||
            (op == 172) ||
            (op == 173) ||
            (op == 126)) {
            xa_dwl_rm_write(m, rex)
        } else if (op == 186) {
            if (((m >> 3) & 7) == 4) {
                vec![1, 0]
            } else {
                xa_dwl_rm_write(m, rex)
            }
        } else if ((op >= 200) && (op <= 207)) {
            vec![1, xa_dwl_bit(xa_dwl_opreg(op, rex))]
        } else if ((op == 16) ||
            (op == 17) ||
            (op == 40) ||
            (op == 41) ||
            (op == 46) ||
            (op == 47) ||
            ((op >= 81) && (op <= 95)) ||
            (op == 110) ||
            (op == 194) ||
            (op == 198) ||
            (op == 214) ||
            (op == 127) ||
            (op == 111)) {
            vec![1, 0]
        } else {
            vec![4]
        }
    }
}

/// AArch64 branch, exception and system register effects.
pub fn xa_dwl_eff_a64_br(w: Val) -> Val {
    if ((w & 4227858432) == 335544320) {
        vec![0]
    } else if ((w & 4227858432) == 2483027968) {
        vec![3]
    } else if (((w & 4278190096) == 1409286144) ||
        ((w & 2113929216) == 872415232) ||
        ((w & 2113929216) == 905969664)) {
        vec![1, 0]
    } else if ((w & 4294966303) == 3592355840) {
        vec![0]
    } else if ((w & 4294966303) == 3594452992) {
        vec![3]
    } else if ((w & 4294966303) == 3596550144) {
        vec![0]
    } else if (((w & 4292870175) == 3558866944) || ((w >> 16) == 0)) {
        vec![0]
    } else if ((((w & 4294967071) == 3573751839) && (w <= 3573751999)) ||
        ((w & 4294967103) == 3573752863) ||
        (w == 3573752479) ||
        ((w & 4294963231) == 3573755935)) {
        vec![1, 0]
    } else if ((w & 4293918720) == 3576692736) {
        xa_dwl_a64_w1((w & 31))
    } else {
        vec![4]
    }
}

/// AArch64 data-processing immediate register effects.
pub fn xa_dwl_eff_a64_imm(w: Val) -> Val {
    let rd = (w & 31);
    let rn = ((w >> 5) & 31);
    if (((w & 4294966272) == 2432696320) && (rd < 31) && (rn < 31)) {
        vec![2, rd, rn]
    } else if (((w & 520093696) == 268435456) ||
        ((w & 520093696) == 285212672) ||
        ((w & 528482304) == 301989888) ||
        ((w & 528482304) == 310378496) ||
        ((w & 528482304) == 318767104) ||
        ((w & 528482304) == 327155712)) {
        xa_dwl_a64_w1(rd)
    } else {
        vec![4]
    }
}

/// AArch64 data-processing register effects (GPR instructions).
pub fn xa_dwl_eff_a64_reg(w: Val) -> Val {
    let rd = (w & 31);
    let rm = ((w >> 16) & 31);
    if ((w & 4292935648) == 2852127712) {
        if ((rd < 31) && (rm < 31)) {
            vec![2, rd, rm]
        } else {
            xa_dwl_a64_w1(rd)
        }
    } else if ((w & 534773760) == 440401920) {
        vec![1, 0]
    } else {
        xa_dwl_a64_w1(rd)
    }
}

/// AArch64 load/store register effects (pairs, single-reg unscaled/scaled/reg-offset, literals).
pub fn xa_dwl_eff_a64_ldst(w: Val) -> Val {
    let rt = (w & 31);
    let rn = ((w >> 5) & 31);
    let rt2 = ((w >> 10) & 31);
    let v = (!((w & 67108864) == 0));
    if ((w & 973078528) == 671088640) {
        let load = (!((w & 4194304) == 0));
        let idx = ((w >> 23) & 3);
        let wb = ((idx == 1) || (idx == 3));
        let m0 = if (al_truthy(&(load)) && (!al_truthy(&(v)))) {
            (xa_dwl_a64_bit(rt) | xa_dwl_a64_bit(rt2))
        } else {
            0
        };
        vec![1, (if al_truthy(&(wb)) { (m0 | xa_dwl_a64_bit(rn)) } else { m0 })]
    } else if (((w & 991952896) == 941621248) && (!((w & 3072) == 2048))) {
        vec![4]
    } else if (((w & 989855744) == 939524096) || ((w & 989855744) == 956301312)) {
        let opc = ((w >> 22) & 3);
        let wb = ((w & 18875392) == 1024);
        let m0 = (if ((!al_truthy(&(v))) && (!(opc == 0))) { xa_dwl_a64_bit(rt) } else { 0 });
        vec![1, (if al_truthy(&(wb)) { (m0 | xa_dwl_a64_bit(rn)) } else { m0 })]
    } else if ((w & 989855744) == 402653184) {
        if al_truthy(&(v)) {
            vec![1, 0]
        } else {
            xa_dwl_a64_w1(rt)
        }
    } else {
        vec![4]
    }
}

/// AArch64 scalar FP and Advanced SIMD register effects (vector-only ops write no GPR; FP/SIMD-to-GPR writes Rd).
pub fn xa_dwl_eff_a64_fp(w: Val) -> Val {
    if (((w & 1595935744) == 505415680) ||
        ((w & 1595964416) == 505430016) ||
        ((w & 1593835520) == 520093696) ||
        ((w & 1595935744) == 505416704) ||
        ((w & 1595939840) == 505417728) ||
        ((w & 1595948032) == 505421824)) {
        vec![1, 0]
    } else if ((w & 520093696) == 234881024) {
        if (((w & 3219192832) == 234892288) || ((w & 3219192832) == 234896384)) {
            xa_dwl_a64_w1((w & 31))
        } else {
            vec![1, 0]
        }
    } else {
        xa_dwl_a64_w1((w & 31))
    }
}

/// General-register effect of one 32-bit AArch64 instruction word `w`.
pub fn xa_dwl_effect_a64(w: Val) -> Val {
    let op0 = ((w >> 25) & 15);
    if ((op0 & 14) == 10) {
        xa_dwl_eff_a64_br(w)
    } else if ((op0 & 14) == 8) {
        xa_dwl_eff_a64_imm(w)
    } else if ((op0 & 5) == 4) {
        xa_dwl_eff_a64_ldst(w)
    } else if ((op0 & 7) == 5) {
        xa_dwl_eff_a64_reg(w)
    } else if ((op0 & 7) == 7) {
        xa_dwl_eff_a64_fp(w)
    } else {
        if ((w >> 16) == 0) {
            vec![0]
        } else {
            vec![4]
        }
    }
}

/// Decode every instruction in `[i, end)` of `s` into `(ok . ascending-rel-pk-list)`.
pub fn xa_dwl_decode_all(s: Val, i: Val, end: Val, base: Val, acc: Val, a64: Val) -> Val {
    if (i >= end) {
        cons((i == end), reverse(acc))
    } else {
        let pk = (if al_truthy(&(a64)) { xa_dwa_decode(s, i, end) } else { xa_dwc_decode(s, i, end) });
        if (pk == 0) {
            cons(None, None)
        } else {
            xa_dwl_decode_all(s, al_wrap((i + xa_dwc_pk_len(pk))), end, base, cons(cons(al_wrap((i - base)), pk), acc), a64)
        }
    }
}

/// Extract exact signed displacement `disp` when x86-64 ModRM `m` at `mi` addresses `[rbp + disp]` with no index.
pub fn xa_dwl_x64_rbp_disp(s: Val, mi: Val, end: Val, m: Val, rex: Val) -> Val {
    let md = (m >> 6);
    let rm = (m & 7);
    if (!((rex & 1) == 0)) {
        None
    } else if (rm == 5) {
        if ((md == 1) && (al_wrap((mi + 1)) < end)) {
            xa_dwl_s8(al_at(s, al_wrap((mi + 1))))
        } else if ((md == 2) && (al_wrap((mi + 4)) < end)) {
            xa_dwl_s32(s, al_wrap((mi + 1)))
        } else {
            None
        }
    } else if ((rm == 4) && ((md == 1) || (md == 2)) && (al_wrap((mi + 1)) < end)) {
        let sib = al_at(s, al_wrap((mi + 1)));
        if ((!((sib & 7) == 5)) || (!((rex & 2) == 0)) || (!(((sib >> 3) & 7) == 4))) {
            None
        } else if ((md == 1) && (al_wrap((mi + 2)) < end)) {
            xa_dwl_s8(al_at(s, al_wrap((mi + 2))))
        } else if ((md == 2) && (al_wrap((mi + 5)) < end)) {
            xa_dwl_s32(s, al_wrap((mi + 2)))
        } else {
            None
        }
    } else {
        None
    }
}

/// Decode x86-64 64-bit `mov %reg, disp(%rbp)` (want-op = 137) or `mov disp(%rbp), %reg` (want-op = 139): `(reg . disp)` or nil.
pub fn xa_dwl_x64_fp_mov(s: Val, i: Val, end: Val, want_op: Val) -> Val {
    let pf = xa_dwl_x64_pfx(s, i, end, None);
    let oi = al_at(pf, 0);
    let rex = al_at(pf, 1);
    if ((al_wrap((oi + 1)) >= end) || ((rex & 8) == 0) || (!(al_at(s, oi) == want_op))) {
        None
    } else {
        let mi = al_wrap((oi + 1));
        let m = al_at(s, mi);
        let d = xa_dwl_x64_rbp_disp(s, mi, end, m, rex);
        if d.is_none() {
            None
        } else {
            cons(xa_dwl_reg(m, rex), d)
        }
    }
}

/// Decode AArch64 64-bit GPR store (`stur`/`str`/`stp`) or load (`ldur`/`ldr`/`ldp`) relative to `x29`/`x16`/`x17`:
/// returns list of `(reg . fp-off)` pairs or nil.
pub fn xa_dwl_a64_fp_mem_ops(w: Val, x16o: Val, x17o: Val, load_p: Val) -> Val {
    let rn = ((w >> 5) & 31);
    let boff = (if (rn == 29) { 0 } else { (if (rn == 16) { x16o } else { (if (rn == 17) { x17o } else { None }) }) });
    if boff.is_none() {
        None
    } else {
        let rt = (w & 31);
        let rt2 = ((w >> 10) & 31);
        if ((w & 4292873216) == (if al_truthy(&(load_p)) { 4164943872 } else { 4160749568 })) {
            let imm9 = ((w >> 12) & 511);
            let d = al_wrap((boff + (if (imm9 >= 256) { al_wrap((imm9 - 512)) } else { imm9 })));
            if ((!al_truthy(&(load_p))) || (rt < 31)) {
                vec![cons(rt, d)]
            } else {
                None
            }
        } else if ((w & 4290772992) == (if al_truthy(&(load_p)) { 4181721088 } else { 4177526784 })) {
            let d = al_wrap((boff + al_wrap((8 * ((w >> 10) & 4095)))));
            if ((!al_truthy(&(load_p))) || (rt < 31)) {
                vec![cons(rt, d)]
            } else {
                None
            }
        } else if ((w & 4290772992) == (if al_truthy(&(load_p)) { 2839543808 } else { 2835349504 })) {
            let imm7 = ((w >> 15) & 127);
            let d = al_wrap((boff + al_wrap((8 * (if (imm7 >= 64) { al_wrap((imm7 - 128)) } else { imm7 })))));
            let a1 = (if ((!al_truthy(&(load_p))) || (rt2 < 31)) { vec![cons(rt2, al_wrap((d + 8)))] } else { None });
            if ((!al_truthy(&(load_p))) || (rt < 31)) {
                cons(cons(rt, d), a1)
            } else {
                a1
            }
        } else {
            None
        }
    }
}

/// Insert integer `x` into ascending deduplicated list `xs`.
pub fn xa_dwl_slot_add(xs: Val, x: Val, acc: Val) -> Val {
    if xs.is_none() {
        xa_dwc_rev_onto(acc, vec![x])
    } else if (head(xs) == x) {
        xa_dwc_rev_onto(acc, xs)
    } else if (head(xs) > x) {
        xa_dwc_rev_onto(acc, cons(x, xs))
    } else {
        xa_dwl_slot_add(tail(xs), x, cons(head(xs), acc))
    }
}

/// Remove any slot in `xs` overlapping `[lo, hi)`.
pub fn xa_dwl_slot_kill_rng(xs: Val, lo: Val, hi: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else if ((head(xs) < hi) && (al_wrap((head(xs) + 8)) > lo)) {
        xa_dwl_slot_kill_rng(tail(xs), lo, hi, acc)
    } else {
        xa_dwl_slot_kill_rng(tail(xs), lo, hi, cons(head(xs), acc))
    }
}

/// Remove any slot in `xs` that instruction `[i, end)` / `w` may overwrite.
pub fn xa_dwl_slot_kill_inst(xs: Val, s: Val, i: Val, end: Val, w: Val, x16o: Val, x17o: Val, a64: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let sl = head(xs);
        let hit = if al_truthy(&(a64)) {
            xa_dwl_a64_fp_store_p(w, sl, x16o, x17o, None)
        } else {
            xa_dwl_x64_fp_store_p(s, i, end, sl, None)
        };
        xa_dwl_slot_kill_inst(tail(xs), s, i, end, w, x16o, x17o, a64, (if al_truthy(&(hit)) { acc } else { cons(sl, acc) }))
    }
}

/// Intersect two ascending integer lists `a` and `b`.
pub fn xa_dwl_slots_inter(a: Val, b: Val, acc: Val) -> Val {
    if (a.is_none() || b.is_none()) {
        reverse(acc)
    } else if (head(a) == head(b)) {
        xa_dwl_slots_inter(tail(a), tail(b), cons(head(a), acc))
    } else if (head(a) < head(b)) {
        xa_dwl_slots_inter(tail(a), b, acc)
    } else {
        xa_dwl_slots_inter(a, tail(b), acc)
    }
}

/// True when integer `x` occurs in ascending list `xs`.
pub fn xa_dwl_slot_has_p(xs: Val, x: Val) -> Val {
    if xs.is_none() {
        None
    } else if (head(xs) == x) {
        true
    } else if (head(xs) > x) {
        None
    } else {
        xa_dwl_slot_has_p(tail(xs), x)
    }
}

/// Build initial multi-block parameter list for `n` parameters (`(reg-mask . mem-slots)` per param),
/// dropping any parameter marked mutated by `setq` in `mut-mask`.
pub fn xa_dwl_df_init_ps(k: Val, n: Val, acc: Val, a64: Val, mut_mask: Val) -> Val {
    if (k >= n) {
        reverse(acc)
    } else {
        let mut_p = ((k < 30) && (!((mut_mask & xa_dwl_bit(k)) == 0)));
        let r = (if al_truthy(&(mut_p)) { -1 } else { (if al_truthy(&(a64)) { (if (k < 8) { k } else { -1 }) } else { (if (k < 6) { nth(k, vec![7, 6, 2, 1, 8, 9]) } else { -1 }) }) });
        xa_dwl_df_init_ps(al_wrap((k + 1)), n, cons(cons((if (r < 0) { 0 } else { xa_dwl_bit(r) }), None), acc), a64, mut_mask)
    }
}

/// Initial dataflow state `#(fp-ok x16o x17o params)` at function entry.
pub fn xa_dwl_df_init(n: Val, a64: Val, mut_mask: Val) -> Val {
    vec![None, None, None, xa_dwl_df_init_ps(0, n, None, a64, mut_mask)]
}

/// Drop entry-value homes for every parameter `k` not proven loop-invariant in `inv-mask`.
pub fn xa_dwl_ps_kill_varying(ps: Val, k: Val, inv_mask: Val, acc: Val) -> Val {
    if ps.is_none() {
        reverse(acc)
    } else {
        let keep = ((k < 30) && (!((inv_mask & xa_dwl_bit(k)) == 0)));
        xa_dwl_ps_kill_varying(tail(ps), al_wrap((k + 1)), inv_mask, cons((if al_truthy(&(keep)) { head(ps) } else { cons(0, None) }), acc))
    }
}

/// Clear non-invariant parameter homes on dataflow state `st` when crossing a backward branch edge.
pub fn xa_dwl_st_kill_varying(st: Val, inv_mask: Val) -> Val {
    if st.is_none() {
        None
    } else {
        vec![
            al_at(st, 0),
            al_at(st, 1),
            al_at(st, 2),
            xa_dwl_ps_kill_varying(al_at(st, 3), 0, inv_mask, None)
        ]
    }
}

/// Meet two parameter lists component-wise (intersection of reg-masks and, when `fp`, mem-slots).
pub fn xa_dwl_ps_meet(a: Val, b: Val, fp: Val, acc: Val) -> Val {
    if (a.is_none() || b.is_none()) {
        reverse(acc)
    } else {
        let p1 = head(a);
        let p2 = head(b);
        xa_dwl_ps_meet(tail(a), tail(b), fp, cons(
            cons(
                (head(p1) & head(p2)),
                (if al_truthy(&(fp)) { xa_dwl_slots_inter(tail(p1), tail(p2), None) } else { None })
            ),
            acc
        ))
    }
}

/// Meet two dataflow states `a` and `b` (nil is top / unreached).
pub fn xa_dwl_st_meet(a: Val, b: Val) -> Val {
    if a.is_none() {
        b
    } else if b.is_none() {
        a
    } else {
        let fp = (if al_truthy(&(al_at(a, 0))) { al_at(b, 0) } else { None });
        vec![
            fp,
            (if (al_truthy(&(fp)) && (al_at(a, 1) == al_at(b, 1))) { al_at(a, 1) } else { None }),
            (if (al_truthy(&(fp)) && (al_at(a, 2) == al_at(b, 2))) { al_at(a, 2) } else { None }),
            xa_dwl_ps_meet(al_at(a, 3), al_at(b, 3), fp, None)
        ]
    }
}

/// Apply spill pairs `spills` (`(reg . fp-off)`) to one parameter `(mask . slots)`.
pub fn xa_dwl_apply_spills(mask: Val, slots: Val, spills: Val) -> Val {
    if spills.is_none() {
        slots
    } else {
        let sp = head(spills);
        let r = head(sp);
        let d = tail(sp);
        let s1 = xa_dwl_slot_kill_rng(slots, d, al_wrap((d + 8)), None);
        let s2 = if ((r >= 0) && (r < 31) && (!((mask & xa_dwl_bit(r)) == 0))) {
            xa_dwl_slot_add(s1, d, None)
        } else {
            s1
        };
        xa_dwl_apply_spills(mask, s2, tail(spills))
    }
}

/// Apply reload pairs `loads` (`(dst . fp-off)`) to one parameter `(mask . slots)`, returning updated `mask`.
pub fn xa_dwl_apply_loads(mask: Val, slots: Val, loads: Val, a64: Val) -> Val {
    if loads.is_none() {
        mask
    } else {
        let ld = head(loads);
        let r = head(ld);
        let d = tail(ld);
        let m1 = (mask & xa_dwl_not(xa_dwl_bit(r), a64));
        let m2 = (if al_truthy(&(xa_dwl_slot_has_p(slots, d))) { (m1 | xa_dwl_bit(r)) } else { m1 });
        xa_dwl_apply_loads(m2, slots, tail(loads), a64)
    }
}

/// Transfer one parameter `(mask . slots)` through a single instruction's decoded effects.
pub fn xa_dwl_step_one_p(p: Val, eff: Val, fp_ok: Val, clear_mem: Val, spills: Val, loads: Val, s: Val, i: Val, end: Val, w: Val, x16o: Val, x17o: Val, a64: Val) -> Val {
    let m0 = head(p);
    let s0 = (if (al_truthy(&(clear_mem)) || (!al_truthy(&(fp_ok)))) { None } else { tail(p) });
    let k = head(eff);
    if (k == 4) {
        cons(0, None)
    } else {
        let s1 = (if (!al_truthy(&(fp_ok))) { None } else { (if (!spills.is_none()) { xa_dwl_apply_spills(m0, s0, spills) } else { (if s0.is_none() { None } else { xa_dwl_slot_kill_inst(s0, s, i, end, w, x16o, x17o, a64, None) }) }) });
        let m1 = (if (!loads.is_none()) { xa_dwl_apply_loads(m0, s0, loads, a64) } else { (if (k == 1) { (m0 & xa_dwl_not(head(tail(eff)), a64)) } else { (if (k == 2) { {
            let dstb = xa_dwl_bit(head(tail(eff)));
            if ((m0 & xa_dwl_bit(nth(2, eff))) == 0) {
                (m0 & xa_dwl_not(dstb, a64))
            } else {
                ((m0 & xa_dwl_not(dstb, a64)) | dstb)
            }
        } } else { (if (k == 3) { (m0 & xa_dwl_not((if al_truthy(&(a64)) { xa_dwl_call_mask_a64() } else { xa_dwl_call_mask() }), a64)) } else { m0 }) }) }) });
        cons(m1, s1)
    }
}

/// Transfer all parameters in `ps` through one instruction.
pub fn xa_dwl_step_ps(ps: Val, eff: Val, fp_ok: Val, clear_mem: Val, spills: Val, loads: Val, s: Val, i: Val, end: Val, w: Val, x16o: Val, x17o: Val, a64: Val, acc: Val) -> Val {
    if ps.is_none() {
        reverse(acc)
    } else {
        xa_dwl_step_ps(tail(ps), eff, fp_ok, clear_mem, spills, loads, s, i, end, w, x16o, x17o, a64, cons(
            xa_dwl_step_one_p(head(ps), eff, fp_ok, clear_mem, spills, loads, s, i, end, w, x16o, x17o, a64),
            acc
        ))
    }
}

/// Transfer full dataflow state `st` across instruction `[rel, nxt)` (`pk`): returns `(post-st . call-p)`.
pub fn xa_dwl_step_inst(st: Val, s: Val, off: Val, rel: Val, nxt: Val, pk: Val, a64: Val) -> Val {
    let i = al_wrap((off + rel));
    let end = al_wrap((off + nxt));
    let w = (if al_truthy(&(a64)) { xa_dwa_word(s, i) } else { 0 });
    let eff = (if al_truthy(&(a64)) { xa_dwl_effect_a64(w) } else { xa_dwl_effect(s, i, end) });
    let kind = xa_dwc_pk_kind(pk);
    let fp0 = al_at(st, 0);
    let x16o = al_at(st, 1);
    let x17o = al_at(st, 2);
    let setup_p = (kind == 5);
    let td_p = (if (!al_truthy(&(setup_p))) { xa_dwl_frame_teardown_p(pk, a64) } else { None });
    let fp1 = (if al_truthy(&(setup_p)) { true } else { (if al_truthy(&(td_p)) { None } else { fp0 }) });
    let clear_mem = if al_truthy(&(setup_p)) {
        setup_p
    } else {
        (if al_truthy(&(td_p)) { td_p } else { (!al_truthy(&(fp1))) })
    };
    let spills = if (al_truthy(&(fp0)) && (!al_truthy(&(clear_mem)))) {
        if al_truthy(&(a64)) {
            xa_dwl_a64_fp_mem_ops(w, x16o, x17o, None)
        } else {
            {
                let mv = xa_dwl_x64_fp_mov(s, i, end, 137);
                if mv.is_none() {
                    None
                } else {
                    vec![mv]
                }
            }
        }
    } else {
        None
    };
    let loads = if (al_truthy(&(fp0)) && (!al_truthy(&(clear_mem)))) {
        if al_truthy(&(a64)) {
            xa_dwl_a64_fp_mem_ops(w, x16o, x17o, true)
        } else {
            {
                let mv = xa_dwl_x64_fp_mov(s, i, end, 139);
                if mv.is_none() {
                    None
                } else {
                    vec![mv]
                }
            }
        }
    } else {
        None
    };
    let ps1 = xa_dwl_step_ps(al_at(st, 3), eff, fp1, clear_mem, spills, loads, s, i, end, w, x16o, x17o, a64, None);
    let nx = if (al_truthy(&(a64)) && al_truthy(&(fp1)) && (!al_truthy(&(setup_p)))) {
        xa_dwl_a64_track_x1617(w, eff, x16o, x17o)
    } else {
        cons(None, None)
    };
    cons(vec![fp1, head(nx), tail(nx), ps1], (head(eff) == 3))
}

/// Propagate edge state `edge` into `in-map` at target `tg`: returns `(in-map1 . changed-p)`.
pub fn xa_dwl_df_edge(in_map: Val, tg: Val, edge: Val, changed: Val) -> Val {
    let old = in_map.get(tg);
    let nv = xa_dwl_st_meet(old, edge);
    if (old == nv) {
        cons(in_map, changed)
    } else {
        cons(map_put(in_map, tg, nv), true)
    }
}

/// Propagate edge state `edge` from `rel` to every jump-table target in `tgs`, killing loop-varying parameters
/// on backward edges (`tg <= rel`): returns `(in-map1 . changed-p)`.
pub fn xa_dwl_df_edges(in_map: Val, tgs: Val, edge: Val, rel: Val, inv_mask: Val, changed: Val) -> Val {
    if tgs.is_none() {
        cons(in_map, changed)
    } else {
        let tg = head(tgs);
        let e1 = (if (tg <= rel) { xa_dwl_st_kill_varying(edge, inv_mask) } else { edge });
        let r = xa_dwl_df_edge(in_map, tg, e1, changed);
        xa_dwl_df_edges(head(r), tail(tgs), edge, rel, inv_mask, tail(r))
    }
}

/// True when x86-64 instruction at `off + rel` of length `ln` is the 2-byte `pause` (`F3 90`) trap tail.
pub fn xa_dwl_x64_pause_p(s: Val, off: Val, rel: Val, ln: Val, a64: Val) -> Val {
    (
        (!al_truthy(&(a64))) &&
        (
            (ln == 2) &&
            (
                (al_at(s, al_wrap((off + rel))) == 243) &&
                (al_at(s, al_wrap((off + al_wrap((rel + 1))))) == 144)
            )
        )
    )
}

/// One forward dataflow sweep over ascending `decs`: returns `(in-map1 . changed-p)`.
/// Any backward edge (`tg <= rel`) kills entry-value homes for parameters not proven loop-invariant in `inv-mask`.
pub fn xa_dwl_df_sweep(decs: Val, s: Val, off: Val, fnlen: Val, tgts: Val, jt_rels: Val, in_map: Val, cur: Val, prev_call: Val, changed: Val, inv_mask: Val, a64: Val) -> Val {
    if decs.is_none() {
        cons(in_map, changed)
    } else {
        let d = head(decs);
        let rel = head(d);
        let pk = tail(d);
        let ln = xa_dwc_pk_len(pk);
        let nxt = al_wrap((rel + ln));
        let tgt_p = tgts.contains_key(rel);
        let st = xa_dwl_st_meet(cur, in_map.get(rel));
        if st.is_none() {
            xa_dwl_df_sweep(tail(decs), s, off, fnlen, tgts, jt_rels, in_map, None, None, changed, inv_mask, a64)
        } else {
            let r0 = if al_truthy(&(tgt_p)) {
                xa_dwl_df_edge(in_map, rel, st, changed)
            } else {
                cons(in_map, changed)
            };
            let im0 = head(r0);
            let ch0 = tail(r0);
            let sr = xa_dwl_step_inst(st, s, off, rel, nxt, pk, a64);
            let post = head(sr);
            let kind = xa_dwc_pk_kind(pk);
            let trap_pause = if al_truthy(&(prev_call)) {
                (if (!al_truthy(&(tgt_p))) { xa_dwl_x64_pause_p(s, off, rel, ln, a64) } else { None })
            } else {
                None
            };
            let tg = (if ((kind == 9) || (kind == 10)) { xa_dwc_ev_target(d, fnlen, a64) } else { -1 });
            let r1 = (if (tg >= 0) { xa_dwl_df_edge(im0, tg, (if (tg <= rel) { xa_dwl_st_kill_varying(post, inv_mask) } else { post }), ch0) } else { (if (kind == 11) { xa_dwl_df_edges(im0, jt_rels, post, rel, inv_mask, ch0) } else { cons(im0, ch0) }) });
            let cur2 = if (al_truthy(&(trap_pause)) || (kind == 8) || (kind == 9) || (kind == 11) || (kind == 12)) {
                None
            } else {
                post
            };
            xa_dwl_df_sweep(tail(decs), s, off, fnlen, tgts, jt_rels, head(r1), cur2, (kind == 18), tail(r1), inv_mask, a64)
        }
    }
}

/// Iterate `xa-dwl-df-sweep` until fixed point (at most `left` passes); returns converged `in-map` or nil.
pub fn xa_dwl_df_fix(decs: Val, s: Val, off: Val, fnlen: Val, tgts: Val, jt_rels: Val, in_map: Val, left: Val, inv_mask: Val, a64: Val) -> Val {
    let r = xa_dwl_df_sweep(decs, s, off, fnlen, tgts, jt_rels, in_map, None, None, None, inv_mask, a64);
    if (!al_truthy(&(tail(r)))) {
        head(r)
    } else if (left <= 0) {
        None
    } else {
        xa_dwl_df_fix(decs, s, off, fnlen, tgts, jt_rels, head(r), al_wrap((left - 1)), inv_mask, a64)
    }
}

/// Lowest register of a non-zero mask.
pub fn xa_dwl_low(mask: Val, r: Val) -> Val {
    if ((mask & xa_dwl_bit(r)) == 0) {
        xa_dwl_low(mask, al_wrap((r + 1)))
    } else {
        r
    }
}

/// Complement of `x` within the target's general-purpose register bits (16 on x86-64, 31 on AArch64).
pub fn xa_dwl_not(x: Val, a64: Val) -> Val {
    let all = (if al_truthy(&(a64)) { 2147483647 } else { 65535 });
    ((x ^ all) & all)
}

/// Bitmask of preferred callee-saved GPRs for parameter home selection (`rbx/r14/r15` on x64; `x19..x25` on AArch64).
pub fn xa_dwl_cs_pref_mask(a64: Val) -> Val {
    if al_truthy(&(a64)) {
        66584576
    } else {
        49160
    }
}

/// True when `home` (integer GPR or `(mem . fp-off)`) is still valid in parameter state `p` (`(mask . slots)`).
pub fn xa_dwl_home_valid_p(home: Val, p: Val) -> Val {
    if home.is_none() {
        None
    } else if numberp(home) {
        (!((head(p) & xa_dwl_bit(home)) == 0))
    } else if (pairp(home) && al_eq(head(home), sym("mem"))) {
        xa_dwl_slot_has_p(tail(p), tail(home))
    } else {
        None
    }
}

/// Choose the best home for parameter state `p`: keep `cur-home` if still valid, else prefer callee-saved GPR,
/// else lowest GPR, else first frame slot, else nil.
pub fn xa_dwl_pick_home(cur_home: Val, p: Val, a64: Val) -> Val {
    if al_truthy(&(xa_dwl_home_valid_p(cur_home, p))) {
        cur_home
    } else {
        let m = head(p);
        let csm = (m & xa_dwl_cs_pref_mask(a64));
        if (!(csm == 0)) {
            xa_dwl_low(csm, 0)
        } else if (!(m == 0)) {
            xa_dwl_low(m, 0)
        } else if pairp(tail(p)) {
            cons(sym("mem"), head(tail(p)))
        } else {
            None
        }
    }
}

/// Update per-parameter range accumulators `#(home start end ranges)` for instruction `[rel, nxt)` with state `ps`.
/// Splits contiguous ranges at branch targets (`tgt-p`) so no single `.debug_loc` entry straddles an incoming branch.
pub fn xa_dwl_emit_step(accs: Val, ps: Val, rel: Val, nxt: Val, tgt_p: Val, a64: Val, out: Val) -> Val {
    if accs.is_none() {
        reverse(out)
    } else {
        let a = head(accs);
        let ch = al_at(a, 0);
        let cs = al_at(a, 1);
        let ce = al_at(a, 2);
        let rs = al_at(a, 3);
        let nh = (if ps.is_none() { None } else { xa_dwl_pick_home(ch, head(ps), a64) });
        let na = (if ((!nh.is_none()) && (nh == ch) && (ce == rel) && (!al_truthy(&(tgt_p)))) { vec![ch, cs, nxt, rs] } else { {
            let rs1 = (if ((!ch.is_none()) && (cs < ce)) { cons(vec![cs, ce, ch], rs) } else { rs });
            if nh.is_none() {
                vec![None, 0, 0, rs1]
            } else {
                vec![nh, rel, nxt, rs1]
            }
        } });
        xa_dwl_emit_step(tail(accs), (if ps.is_none() { None } else { tail(ps) }), rel, nxt, tgt_p, a64, cons(na, out))
    }
}

/// Build initial empty range accumulators for `n` parameters.
pub fn xa_dwl_emit_init(n: Val, acc: Val) -> Val {
    if (n <= 0) {
        acc
    } else {
        xa_dwl_emit_init(al_wrap((n - 1)), cons(vec![None, 0, 0, None], acc))
    }
}

/// Finalize per-parameter range accumulators into ascending `(begin end home)` lists.
pub fn xa_dwl_emit_finish(accs: Val, out: Val) -> Val {
    if accs.is_none() {
        reverse(out)
    } else {
        let a = head(accs);
        let rs = if ((!((al_at(a, 0)).is_none())) && (al_at(a, 1) < al_at(a, 2))) {
            cons(vec![al_at(a, 1), al_at(a, 2), al_at(a, 0)], al_at(a, 3))
        } else {
            al_at(a, 3)
        };
        xa_dwl_emit_finish(tail(accs), cons(reverse(rs), out))
    }
}

/// Single linear emission pass over `decs` using converged `in-map`, returning per-parameter range lists.
pub fn xa_dwl_emit_sweep(decs: Val, s: Val, off: Val, tgts: Val, in_map: Val, cur: Val, prev_call: Val, accs: Val, a64: Val) -> Val {
    if decs.is_none() {
        xa_dwl_emit_finish(accs, None)
    } else {
        let d = head(decs);
        let rel = head(d);
        let pk = tail(d);
        let ln = xa_dwc_pk_len(pk);
        let nxt = al_wrap((rel + ln));
        let tgt_p = tgts.contains_key(rel);
        let st = xa_dwl_st_meet(cur, in_map.get(rel));
        if st.is_none() {
            xa_dwl_emit_sweep(tail(decs), s, off, tgts, in_map, None, None, xa_dwl_emit_step(accs, None, rel, nxt, tgt_p, a64, None), a64)
        } else {
            let sr = xa_dwl_step_inst(st, s, off, rel, nxt, pk, a64);
            let eff_st = (if al_truthy(&(tail(sr))) { head(sr) } else { st });
            let accs1 = xa_dwl_emit_step(accs, al_at(eff_st, 3), rel, nxt, tgt_p, a64, None);
            let kind = xa_dwc_pk_kind(pk);
            let trap_pause = if al_truthy(&(prev_call)) {
                (if (!al_truthy(&(tgt_p))) { xa_dwl_x64_pause_p(s, off, rel, ln, a64) } else { None })
            } else {
                None
            };
            let cur2 = if (al_truthy(&(trap_pause)) || (kind == 8) || (kind == 9) || (kind == 11) || (kind == 12)) {
                None
            } else {
                head(sr)
            };
            xa_dwl_emit_sweep(tail(decs), s, off, tgts, in_map, cur2, (kind == 18), accs1, a64)
        }
    }
}

/// Collect function-relative jump-table target offsets from sorted absolute `jts` within `[flo, fhi)`.
pub fn xa_dwl_jt_rel_list(jts: Val, flo: Val, fhi: Val, acc: Val) -> Val {
    if (jts.is_none() || (head(jts) >= fhi)) {
        reverse(acc)
    } else if (head(jts) < flo) {
        xa_dwl_jt_rel_list(tail(jts), flo, fhi, acc)
    } else {
        xa_dwl_jt_rel_list(tail(jts), flo, fhi, cons(al_wrap((head(jts) - flo)), acc))
    }
}

/// Count occurrences of each internal branch target offset in `xs`.
pub fn xa_dwl_target_counts(xs: Val, m: Val) -> Val {
    if xs.is_none() {
        m
    } else {
        let k = head(xs);
        let c = m.get(k);
        xa_dwl_target_counts(tail(xs), map_put(m, k, (if c.is_none() { 1 } else { al_wrap((c + 1)) })))
    }
}

/// Per-parameter ascending `(begin end home)` ranges of `n` parameters across all basic blocks of `[off, off+fnlen)`,
/// killing non-invariant parameters on backward edges (`inv-mask`) and `setq`-mutated parameters at entry (`mut-mask`).
pub fn xa_dwl_fn_locs_jt_inv(s: Val, off: Val, fnlen: Val, n: Val, a64: Val, jt_rels: Val, inv_mask: Val, mut_mask: Val) -> Val {
    if ((n <= 0) || (fnlen <= 0)) {
        None
    } else {
        let dec = xa_dwl_decode_all(s, off, al_wrap((off + fnlen)), off, None, a64);
        if (!al_truthy(&(head(dec)))) {
            None
        } else {
            let decs = tail(dec);
            let tlist0 = xa_dwc_fn_targets(decs, fnlen, None, a64);
            let tlist = xa_dwc_dedup(xa_dwc_isort(append(tlist0, jt_rels)), -1, None);
            if (!(al_truthy(&(xa_dwc_fn_check_targets(s, off, al_wrap((off + fnlen)), off, tlist, a64))))) {
                None
            } else {
                let tgts = xa_dwl_target_counts(tlist, HashMap::new());
                let im0 = map_put(HashMap::new(), 0, xa_dwl_df_init(n, a64, mut_mask));
                let im = xa_dwl_df_fix(decs, s, off, fnlen, tgts, jt_rels, im0, 12, inv_mask, a64);
                if im.is_none() {
                    None
                } else {
                    xa_dwl_emit_sweep(decs, s, off, tgts, im, None, None, xa_dwl_emit_init(n, None), a64)
                }
            }
        }
    }
}

/// Per-parameter ascending `(begin end home)` ranges of `n` parameters across all basic blocks of `[off, off+fnlen)`
/// (fails closed on backward edges when loop invariance is unknown).
pub fn xa_dwl_fn_locs_jt(s: Val, off: Val, fnlen: Val, n: Val, a64: Val, jt_rels: Val) -> Val {
    xa_dwl_fn_locs_jt_inv(s, off, fnlen, n, a64, jt_rels, 0, 0)
}

/// Per-parameter ascending `(begin end home)` ranges (offsets in the function) of `n` parameters of the
/// function `[off, off+fnlen)` of `s`, or nil when its code does not decode.
pub fn xa_dwl_fn_locs(s: Val, off: Val, fnlen: Val, n: Val, a64: Val) -> Val {
    xa_dwl_fn_locs_jt(s, off, fnlen, n, a64, None)
}

/// DWARF register number of hardware register `r`: on AArch64 x0..x30 map directly to 0..30; on x86-64
/// rax 0, rdx 1, rcx 2, rbx 3, rsi 4, rdi 5, rbp 6, rsp 7, r8-r15.
pub fn xa_dwl_dwreg(r: Val, a64: Val) -> Val {
    if al_truthy(&(a64)) {
        r
    } else if (r >= 8) {
        r
    } else {
        nth(r, vec![0, 2, 1, 3, 7, 6, 4, 5])
    }
}

/// True when DWARF type key `ty` names a tagged heap struct/ADT pointer (`struct:*` or `data:*`).
pub fn xa_dwl_ptr_type_p(ty: Val) -> Val {
    if stringp(ty) {
        al_or(xa_dw_prefix_p(ty, "struct:"), || xa_dw_prefix_p(ty, "data:"))
    } else {
        None
    }
}

/// Location expression of a value in register `r`: the tagged word, shown untagged (`word >> 3`) when it is a fixnum
/// (low three bits clear), as a computed value.
pub fn xa_dwl_expr(r: Val, a64: Val) -> Val {
    xa_dwc_bytes(reverse(vec![al_wrap((112 + xa_dwl_dwreg(r, a64))), 0, 18, 55, 26, 40, 2, 0, 51, 38, 159]))
}

/// Location expression of a tagged heap pointer in register `r`: clears the 3-bit low heap tag (`word & ~7`)
/// before `DW_OP_stack_value` so `DW_TAG_pointer_type` dereferences (`p *p`) read the real heap object.
pub fn xa_dwl_expr_ptr(r: Val, a64: Val) -> Val {
    xa_dwc_bytes(reverse(vec![al_wrap((112 + xa_dwl_dwreg(r, a64))), 0, 55, 32, 26, 159]))
}

/// Location expression for a parameter home (`r` GPR integer or `(mem . fp-off)` frame-pointer slot).
pub fn xa_dwl_home_expr(home: Val, a64: Val, ptr_p: Val) -> Val {
    if (pairp(home) && al_eq(head(home), sym("mem"))) {
        let base = concat(xa_dw_u8((if al_truthy(&(a64)) { 141 } else { 118 })), xa_dw_sleb(tail(home)));
        if al_truthy(&(ptr_p)) {
            concat(base, xa_dwc_bytes(reverse(vec![6, 55, 32, 26, 159])))
        } else {
            concat(base, xa_dwc_bytes(reverse(vec![6, 18, 55, 26, 40, 2, 0, 51, 38, 159])))
        }
    } else if al_truthy(&(ptr_p)) {
        xa_dwl_expr_ptr(home, a64)
    } else {
        xa_dwl_expr(home, a64)
    }
}

/// Location-list bytes of ranges `rs` in a function at address `base`, terminated by the end-of-list entry.
pub fn xa_dwl_loclist(rs: Val, base: Val, acc: Val, a64: Val, ptr_p: Val) -> Val {
    if rs.is_none() {
        xa_dw_join(reverse(cons(xa_dw_join(vec![xa_dw_u64(0), xa_dw_u64(0)]), acc)))
    } else {
        let r = head(rs);
        let e = xa_dwl_home_expr(nth(2, r), a64, ptr_p);
        xa_dwl_loclist(tail(rs), base, cons(
            xa_dw_join(
                vec![
                    xa_dw_u64(al_wrap((base + nth(0, r)))),
                    xa_dw_u64(al_wrap((base + nth(1, r)))),
                    xa_dw_u16(e.len()),
                    e
                ]
            ),
            acc
        ), a64, ptr_p)
    }
}

/// Parameter entries `(name . loclist-offset-or-nil)` of one function, appending its lists to `loc` (reversed byte
/// strings, `pos` bytes so far); returns `(entries pos . loc)`.
pub fn xa_dwl_fn_params(names: Val, ranges: Val, base: Val, pos: Val, loc: Val, acc: Val, a64: Val) -> Val {
    if names.is_none() {
        cons(reverse(acc), cons(pos, loc))
    } else {
        let rs = (if pairp(ranges) { head(ranges) } else { None });
        if rs.is_none() {
            xa_dwl_fn_params(tail(names), (if pairp(ranges) { tail(ranges) } else { None }), base, pos, loc, cons(cons(head(names), None), acc), a64)
        } else {
            let ll = xa_dwl_loclist(rs, base, None, a64, None);
            xa_dwl_fn_params(tail(names), tail(ranges), base, al_wrap((pos + ll.len())), cons(ll, loc), cons(cons(head(names), pos), acc), a64)
        }
    }
}

/// Parameter information of the user records `fs` over the image `img` (mapped at `vb`), the function table `funs`
/// and the type table `ftypes`: `(start->entries . debug-loc-bytes)`.
pub fn xa_dwl_cu_params(fs: Val, funs: Val, ftypes: Val, img: Val, vb: Val, m: Val, pos: Val, loc: Val, a64: Val) -> Val {
    if fs.is_none() {
        cons(m, xa_dw_join(reverse(loc)))
    } else {
        let f = head(fs);
        let rec = if (al_truthy(&(al_at(f, 3))) &&
                (al_at(f, 6) == 0) &&
                (!(al_truthy(&(xa_dwl_f64_fn_p(al_at(f, 2), ftypes)))))) {
            xa_sb_get_val(al_at(f, 2), funs)
        } else {
            None
        };
        let names = (if rec.is_none() { None } else { xa_dwl_params(rec) });
        if names.is_none() {
            xa_dwl_cu_params(tail(fs), funs, ftypes, img, vb, m, pos, loc, a64)
        } else {
            let im = xa_dwl_fn_inv(al_at(f, 2), rec, names);
            let rngs = xa_dwl_fn_locs_jt_inv(img, al_wrap((al_at(f, 0) - vb)), al_wrap((al_at(f, 1) - al_at(f, 0))), names.len(), a64, None, head(im), tail(im));
            let r = xa_dwl_fn_params(names, rngs, al_at(f, 0), pos, loc, None, a64);
            xa_dwl_cu_params(tail(fs), funs, ftypes, img, vb, map_put(m, al_at(f, 0), head(r)), head(tail(r)), tail(tail(r)), a64)
        }
    }
}

/// DWARF 4 location expression bytes for local variable type `vty` (`"val"`, `"i64"`, `"f64"`, `"b1"`, or
/// `"struct:*"`/`"data:*"`) at resolved location `xloc` (`(gpr . r)`, `(xmm . r)`, `(fpr . r)`, or `(mem . fp-off)`).
pub fn xa_dwl_local_expr(vty: Val, xloc: Val, a64: Val) -> Val {
    let tag = head(xloc);
    let val = tail(xloc);
    let ptr_p = xa_dwl_ptr_type_p(vty);
    if al_eq(tag, sym("gpr")) {
        if al_truthy(&(ptr_p)) {
            xa_dwl_expr_ptr(val, a64)
        } else if (vty == "val") {
            xa_dwl_expr(val, a64)
        } else {
            xa_dw_u8(al_wrap((80 + xa_dwl_dwreg(val, a64))))
        }
    } else if (al_eq(tag, sym("xmm")) || al_eq(tag, sym("fpr"))) {
        let dwr = (if al_truthy(&(a64)) { al_wrap((64 + val)) } else { al_wrap((17 + val)) });
        if (dwr < 32) {
            xa_dw_u8(al_wrap((80 + dwr)))
        } else {
            concat(xa_dw_u8(144), xa_dw_uleb(dwr))
        }
    } else if al_eq(tag, sym("mem")) {
        let fb = concat(xa_dw_u8(145), xa_dw_sleb(al_wrap((val - 16))));
        if al_truthy(&(ptr_p)) {
            concat(fb, xa_dwc_bytes(reverse(vec![6, 55, 32, 26, 159])))
        } else if (vty == "val") {
            concat(fb, xa_dwc_bytes(reverse(vec![6, 18, 55, 26, 40, 2, 0, 51, 38, 159])))
        } else {
            fb
        }
    } else {
        ""
    }
}

/// Sign-extend an 8-bit unsigned byte `b`.
pub fn xa_dwl_s8(b: Val) -> Val {
    if (b >= 128) {
        al_wrap((b - 256))
    } else {
        b
    }
}

/// Read a signed 32-bit little-endian integer at byte offset `i` of `s`.
pub fn xa_dwl_s32(s: Val, i: Val) -> Val {
    let u = (al_at(s, i) | (al_wrap((al_at(s, al_wrap((i + 1))) << 8)) | (al_wrap((al_at(s, al_wrap((i + 2))) << 16)) | al_wrap((al_at(s, al_wrap((i + 3))) << 24)))));
    if (u >= 2147483648) {
        al_wrap((u - 4294967296))
    } else {
        u
    }
}

/// Skip x86-64 legacy prefixes and optional REX byte: returns `#(op-idx rex has-f2f3)`.
pub fn xa_dwl_x64_pfx(s: Val, i: Val, end: Val, f2f3: Val) -> Val {
    if (i >= end) {
        vec![i, 0, f2f3]
    } else {
        let b = al_at(s, i);
        if al_truthy(&(xa_dwc_legacy_pfx_p(b))) {
            xa_dwl_x64_pfx(s, al_wrap((i + 1)), end, (if al_truthy(&(f2f3)) { f2f3 } else { ((b == 242) || (b == 243)) }))
        } else if ((b >= 64) && (b <= 79)) {
            vec![al_wrap((i + 1)), b, f2f3]
        } else {
            vec![i, 0, f2f3]
        }
    }
}

/// True when x86-64 instruction `[i, end)` of `s` may store to frame slot `[rbp + val, rbp + val + 8)`.
/// When `def-p` is nil (clobber check), unknown/VEX/indexed stores fail closed as t; when `def-p` is t
/// (defining-store check), only proven overlapping stores to `[rbp + disp]` return t.
pub fn xa_dwl_x64_fp_store_p(s: Val, i: Val, end: Val, val: Val, def_p: Val) -> Val {
    let pf = xa_dwl_x64_pfx(s, i, end, None);
    let oi = al_at(pf, 0);
    let rex = al_at(pf, 1);
    let f2f3 = al_at(pf, 2);
    if (oi >= end) {
        None
    } else {
        let op = al_at(s, oi);
        if ((op == 196) || (op == 197)) {
            (!al_truthy(&(def_p)))
        } else if (op == 15) {
            if (al_wrap((oi + 2)) >= end) {
                None
            } else {
                let op2 = al_at(s, al_wrap((oi + 1)));
                let mi = al_wrap((oi + 2));
                let m = al_at(s, mi);
                if ((op2 == 56) || (op2 == 58)) {
                    (!al_truthy(&(def_p)))
                } else {
                    let is_w = (
                        (op2 == 17) ||
                        (
                            (op2 == 19) ||
                            (
                                (op2 == 23) ||
                                (
                                    (op2 == 41) ||
                                    (
                                        (op2 == 43) ||
                                        (
                                            (op2 == 126) ||
                                            (
                                                (op2 == 127) ||
                                                (
                                                    (op2 == 214) ||
                                                    (
                                                        (op2 == 231) ||
                                                        (
                                                            (op2 == 171) ||
                                                            (
                                                                (op2 == 179) ||
                                                                (
                                                                    (op2 == 187) ||
                                                                    (
                                                                        (op2 == 186) ||
                                                                        (
                                                                            (op2 == 164) ||
                                                                            (
                                                                                (op2 == 165) ||
                                                                                (
                                                                                    (op2 == 172) ||
                                                                                    (
                                                                                        (op2 == 173) ||
                                                                                        (
                                                                                            (op2 == 176) ||
                                                                                            (
                                                                                                (op2 == 177) ||
                                                                                                ((op2 == 192) || ((op2 == 193) || ((op2 == 199) || ((op2 >= 144) && (op2 <= 159)))))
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
                    let sz = if ((op2 == 41) ||
                            (op2 == 43) ||
                            (op2 == 127) ||
                            (op2 == 231) ||
                            ((op2 == 17) && (!al_truthy(&(f2f3))))) {
                        16
                    } else {
                        8
                    };
                    if al_truthy(&(is_w)) {
                        xa_dwl_x64_rbp_hit_p(s, mi, end, m, rex, val, sz, def_p)
                    } else {
                        None
                    }
                }
            }
        } else {
            if (al_wrap((oi + 1)) >= end) {
                None
            } else {
                let mi = al_wrap((oi + 1));
                let m = al_at(s, mi);
                let g = ((m >> 3) & 7);
                let is_w = (
                    ((op < 56) && ((op & 7) < 2)) ||
                    (
                        ((op >= 128) && ((op <= 131) && (!(g == 7)))) ||
                        (
                            (op == 134) ||
                            (
                                (op == 135) ||
                                (
                                    (op == 136) ||
                                    (
                                        (op == 137) ||
                                        (
                                            ((op == 143) && (g == 0)) ||
                                            (
                                                (op == 192) ||
                                                (
                                                    (op == 193) ||
                                                    (
                                                        (op == 198) ||
                                                        (
                                                            (op == 199) ||
                                                            (
                                                                ((op >= 208) && (op <= 211)) ||
                                                                (
                                                                    (((op == 246) || (op == 247)) && ((g == 2) || (g == 3))) ||
                                                                    (((op == 254) || (op == 255)) && (g < 2))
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
                if al_truthy(&(is_w)) {
                    xa_dwl_x64_rbp_hit_p(s, mi, end, m, rex, val, 8, def_p)
                } else {
                    None
                }
            }
        }
    }
}

/// True when ModRM `m` at `mi` targets `[rbp + disp]` overlapping `[rbp + val, rbp + val + 8)` with store width `sz`.
pub fn xa_dwl_x64_rbp_hit_p(s: Val, mi: Val, end: Val, m: Val, rex: Val, val: Val, sz: Val, def_p: Val) -> Val {
    let md = (m >> 6);
    let rm = (m & 7);
    if (!((rex & 1) == 0)) {
        None
    } else if (rm == 5) {
        if ((md == 1) && (al_wrap((mi + 1)) < end)) {
            let d = xa_dwl_s8(al_at(s, al_wrap((mi + 1))));
            ((d < al_wrap((val + 8))) && (al_wrap((d + sz)) > val))
        } else if ((md == 2) && (al_wrap((mi + 4)) < end)) {
            let d = xa_dwl_s32(s, al_wrap((mi + 1)));
            ((d < al_wrap((val + 8))) && (al_wrap((d + sz)) > val))
        } else {
            None
        }
    } else if ((rm == 4) && ((md == 1) || (md == 2)) && (al_wrap((mi + 1)) < end)) {
        let sib = al_at(s, al_wrap((mi + 1)));
        if (!((sib & 7) == 5)) {
            None
        } else if (!(((rex & 2) == 0) && (((sib >> 3) & 7) == 4))) {
            (!al_truthy(&(def_p)))
        } else if ((md == 1) && (al_wrap((mi + 2)) < end)) {
            let d = xa_dwl_s8(al_at(s, al_wrap((mi + 2))));
            ((d < al_wrap((val + 8))) && (al_wrap((d + sz)) > val))
        } else if ((md == 2) && (al_wrap((mi + 5)) < end)) {
            let d = xa_dwl_s32(s, al_wrap((mi + 2)));
            ((d < al_wrap((val + 8))) && (al_wrap((d + sz)) > val))
        } else {
            None
        }
    } else {
        None
    }
}

/// True when 32-bit AArch64 instruction `w` may store to frame slot `[x29 + val, x29 + val + 8)`.
/// Tracks `x16`/`x17` relative to `x29` via `x16o`/`x17o`; fails closed as `(not def-p)` on untracked base or writeback.
pub fn xa_dwl_a64_fp_store_p(w: Val, val: Val, x16o: Val, x17o: Val, def_p: Val) -> Val {
    let op0 = ((w >> 25) & 15);
    if (!((op0 & 5) == 4)) {
        None
    } else {
        let rn = ((w >> 5) & 31);
        let v = (!((w & 67108864) == 0));
        let has_b = ((rn == 29) || ((rn == 16) || (rn == 17)));
        let boff = (if (rn == 29) { 0 } else { (if (rn == 16) { x16o } else { (if (rn == 17) { x17o } else { None }) }) });
        if (!al_truthy(&(has_b))) {
            None
        } else if ((w & 973078528) == 671088640) {
            if (!((w & 4194304) == 0)) {
                None
            } else if boff.is_none() {
                (!al_truthy(&(def_p)))
            } else {
                let imm7 = ((w >> 15) & 127);
                let si7 = (if (imm7 >= 64) { al_wrap((imm7 - 128)) } else { imm7 });
                let opc = ((w >> 30) & 3);
                let sc = (if al_truthy(&(v)) { al_wrap((4 << (opc & 63))) } else { (if (opc == 2) { 8 } else { 4 }) });
                let d = al_wrap((boff + al_wrap((si7 * sc))));
                ((d < al_wrap((val + 8))) && (al_wrap((d + al_wrap((2 * sc)))) > val))
            }
        } else if ((w & 989855744) == 939524096) {
            let opc = ((w >> 22) & 3);
            if (!((opc == 0) || (al_truthy(&(v)) && (opc == 2)))) {
                None
            } else if (boff.is_none() || (!((w & 3072) == 0))) {
                (!al_truthy(&(def_p)))
            } else {
                let imm9 = ((w >> 12) & 511);
                let d = al_wrap((boff + (if (imm9 >= 256) { al_wrap((imm9 - 512)) } else { imm9 })));
                let sz = (if (al_truthy(&(v)) && (opc == 2)) { 16 } else { al_wrap((1 << (((w >> 30) & 3) & 63))) });
                ((d < al_wrap((val + 8))) && (al_wrap((d + sz)) > val))
            }
        } else if ((w & 989855744) == 956301312) {
            let opc = ((w >> 22) & 3);
            if (!((opc == 0) || (al_truthy(&(v)) && (opc == 2)))) {
                None
            } else if boff.is_none() {
                (!al_truthy(&(def_p)))
            } else {
                let imm12 = ((w >> 10) & 4095);
                let sz = (if (al_truthy(&(v)) && (opc == 2)) { 16 } else { al_wrap((1 << (((w >> 30) & 3) & 63))) });
                let d = al_wrap((boff + al_wrap((imm12 * sz))));
                ((d < al_wrap((val + 8))) && (al_wrap((d + sz)) > val))
            }
        } else {
            None
        }
    }
}

/// Update tracked `(x16-off . x17-off)` offsets relative to `x29` after 32-bit AArch64 instruction `w` with `eff`.
pub fn xa_dwl_a64_track_x1617(w: Val, eff: Val, x16o: Val, x17o: Val) -> Val {
    let k = head(eff);
    let wm = (if (k == 1) { head(tail(eff)) } else { (if (k == 2) { xa_dwl_a64_bit(head(tail(eff))) } else { -1 }) });
    let n16 = (if ((wm < 0) || (!((wm & 65536) == 0))) { None } else { x16o });
    let n17 = (if ((wm < 0) || (!((wm & 131072) == 0))) { None } else { x17o });
    let hi9 = (w & 4286578688);
    let is_add = (hi9 == 2432696320);
    let is_sub = (hi9 == 3506438144);
    if (!(al_truthy(&(is_add)) || al_truthy(&(is_sub)))) {
        cons(n16, n17)
    } else {
        let rd = (w & 31);
        let rn = ((w >> 5) & 31);
        if (!((rd == 16) || (rd == 17))) {
            cons(n16, n17)
        } else {
            let base = (if (rn == 29) { 0 } else { (if (rn == 16) { x16o } else { (if (rn == 17) { x17o } else { None }) }) });
            let imm12 = ((w >> 10) & 4095);
            let sh = ((w >> 22) & 1);
            let mag = (if (sh == 1) { al_wrap((imm12 << 12)) } else { imm12 });
            let nv = (if base.is_none() { None } else { (if al_truthy(&(is_add)) { al_wrap((base + mag)) } else { al_wrap((base - mag)) }) });
            if (rd == 16) {
                cons(nv, n17)
            } else {
                cons(n16, nv)
            }
        }
    }
}

/// Bitmask of XMM registers written by x86-64 instruction `[i, end)` of `s`, or -1 when unknown/VEX.
pub fn xa_dwl_fp_write_mask_x64(s: Val, i: Val, end: Val) -> Val {
    let pf = xa_dwl_x64_pfx(s, i, end, None);
    let oi = al_at(pf, 0);
    let rex = al_at(pf, 1);
    let f2f3 = al_at(pf, 2);
    if (oi >= end) {
        0
    } else {
        let op = al_at(s, oi);
        if ((op == 196) || (op == 197)) {
            -1
        } else if (!(op == 15)) {
            0
        } else if (al_wrap((oi + 2)) >= end) {
            0
        } else {
            let op2 = al_at(s, al_wrap((oi + 1)));
            let m = al_at(s, al_wrap((oi + 2)));
            let reg = xa_dwl_reg(m, rex);
            let mod3 = ((m >> 6) == 3);
            if ((op2 == 16) ||
                ((op2 >= 18) && (op2 <= 22)) ||
                (op2 == 40) ||
                (op2 == 42) ||
                ((op2 >= 81) && (op2 <= 95)) ||
                (op2 == 110) ||
                (op2 == 111) ||
                ((op2 == 126) && al_truthy(&(f2f3))) ||
                (op2 == 194) ||
                (op2 == 198) ||
                ((op2 >= 208) && (op2 <= 213)) ||
                ((op2 >= 216) && (op2 <= 255))) {
                xa_dwl_bit(reg)
            } else if ((op2 == 17) || (op2 == 41) || (op2 == 127) || (op2 == 214)) {
                if al_truthy(&(mod3)) {
                    xa_dwl_bit(xa_dwl_rm(m, rex))
                } else {
                    0
                }
            } else if (op2 == 126) {
                0
            } else if ((op2 == 46) ||
                (op2 == 47) ||
                (op2 == 44) ||
                (op2 == 45) ||
                (op2 == 80) ||
                (op2 == 197) ||
                (op2 == 215) ||
                (op2 == 5) ||
                (op2 == 11) ||
                (op2 == 31) ||
                (op2 == 49) ||
                (op2 == 162) ||
                (op2 == 163) ||
                ((op2 >= 64) && (op2 <= 79)) ||
                ((op2 >= 128) && (op2 <= 159)) ||
                (op2 == 164) ||
                (op2 == 165) ||
                (op2 == 171) ||
                (op2 == 172) ||
                (op2 == 173) ||
                (op2 == 175) ||
                (op2 == 179) ||
                (op2 == 182) ||
                (op2 == 183) ||
                (op2 == 184) ||
                (op2 == 186) ||
                (op2 == 187) ||
                (op2 == 188) ||
                (op2 == 189) ||
                (op2 == 190) ||
                (op2 == 191) ||
                ((op2 >= 200) && (op2 <= 207))) {
                0
            } else {
                -1
            }
        }
    }
}

/// Bitmask of AArch64 FP/SIMD registers `v0..v31` written by 32-bit instruction `w`, or -1 when unknown.
pub fn xa_dwl_fp_write_mask_a64(w: Val) -> Val {
    let op0 = ((w >> 25) & 15);
    if ((op0 & 7) == 7) {
        if (((w & 4280351751) == 505421824) || ((w & 4280290304) == 505414656)) {
            0
        } else {
            al_wrap((1 << ((w & 31) & 63)))
        }
    } else if ((op0 & 5) == 4) {
        if ((w & 67108864) == 0) {
            0
        } else {
            let rt = (w & 31);
            let rt2 = ((w >> 10) & 31);
            if ((w & 973078528) == 671088640) {
                if (!((w & 4194304) == 0)) {
                    (al_wrap((1 << (rt & 63))) | al_wrap((1 << (rt2 & 63))))
                } else {
                    0
                }
            } else if (((w & 989855744) == 939524096) || ((w & 989855744) == 956301312)) {
                let opc = ((w >> 22) & 3);
                if ((opc == 0) || (opc == 2)) {
                    0
                } else {
                    al_wrap((1 << (rt & 63)))
                }
            } else if ((w & 989855744) == 402653184) {
                al_wrap((1 << (rt & 63)))
            } else {
                -1
            }
        }
    } else {
        0
    }
}

/// Map each instruction's end offset `nxt` to its start offset `rel` across `[off, off + fnlen)`.
pub fn xa_dwl_prev_map(s: Val, off: Val, fnlen: Val, rel: Val, m: Val, a64: Val) -> Val {
    if (rel >= fnlen) {
        m
    } else {
        let pk = if al_truthy(&(a64)) {
            xa_dwa_decode(s, al_wrap((off + rel)), al_wrap((off + fnlen)))
        } else {
            xa_dwc_decode(s, al_wrap((off + rel)), al_wrap((off + fnlen)))
        };
        if (pk == 0) {
            m
        } else {
            let nxt = al_wrap((rel + xa_dwc_pk_len(pk)));
            xa_dwl_prev_map(s, off, fnlen, nxt, map_put(m, nxt, rel), a64)
        }
    }
}

/// True when the single machine instruction `[i, end)` of `s` writes the register in `xloc` (`gpr`/`xmm`/`fpr`),
/// or unconditionally true for `mem` locations.
pub fn xa_dwl_inst_writes_loc_p(s: Val, i: Val, end: Val, xloc: Val, a64: Val) -> Val {
    let tag = head(xloc);
    if al_eq(tag, sym("mem")) {
        true
    } else if al_eq(tag, sym("gpr")) {
        let r = tail(xloc);
        let bit = (if al_truthy(&(a64)) { xa_dwl_a64_bit(r) } else { xa_dwl_bit(r) });
        let eff = if al_truthy(&(a64)) {
            xa_dwl_effect_a64(xa_dwa_word(s, i))
        } else {
            xa_dwl_effect(s, i, end)
        };
        let k = head(eff);
        if (k == 1) {
            (!((head(tail(eff)) & bit) == 0))
        } else if (k == 2) {
            (head(tail(eff)) == r)
        } else if (k == 3) {
            (if (r == 0) { true } else { (if al_truthy(&(a64)) { (r == 1) } else { (r == 2) }) })
        } else {
            None
        }
    } else {
        let r = tail(xloc);
        let w = (if al_truthy(&(a64)) { xa_dwa_word(s, i) } else { 0 });
        let eff = (if al_truthy(&(a64)) { xa_dwl_effect_a64(w) } else { xa_dwl_effect(s, i, end) });
        let fpm = if al_truthy(&(a64)) {
            xa_dwl_fp_write_mask_a64(w)
        } else {
            xa_dwl_fp_write_mask_x64(s, i, end)
        };
        if (head(eff) == 3) {
            (r == 0)
        } else if (fpm < 0) {
            None
        } else {
            (!((fpm & al_wrap((1 << (r & 63)))) == 0))
        }
    }
}

/// Collect sorted addresses of jump-table landing labels (`xjta_`/`xjtd_`/`xjtb_`) in `tbl` within `[lo, hi)`.
pub fn xa_dwl_jt_addrs(lbls: Val, tbl: Val, lo: Val, hi: Val, acc: Val) -> Val {
    if lbls.is_none() {
        xa_dwc_isort(acc)
    } else {
        let l = head(lbls);
        if (stringp(l) &&
            (al_truthy(&(xa_dw_prefix_p(l, "xjta_"))) ||
                al_truthy(&(xa_dw_prefix_p(l, "xjtd_"))) ||
                al_truthy(&(xa_dw_prefix_p(l, "xjtb_"))))) {
            let a = xa_dw_lbl_addr(tbl.get(l));
            xa_dwl_jt_addrs(tail(lbls), tbl, lo, hi, (if (numberp(a) && (a >= lo) && (a < hi)) { cons(a, acc) } else { acc }))
        } else {
            xa_dwl_jt_addrs(tail(lbls), tbl, lo, hi, acc)
        }
    }
}

/// Mark any jump-table landing addresses in `jts` falling within `[flo, fhi)` as internal branch targets in `tcnt`.
pub fn xa_dwl_add_jt_targets(jts: Val, flo: Val, fhi: Val, tcnt: Val) -> Val {
    if (jts.is_none() || (head(jts) >= fhi)) {
        tcnt
    } else if (head(jts) < flo) {
        xa_dwl_add_jt_targets(tail(jts), flo, fhi, tcnt)
    } else {
        let rel = al_wrap((head(jts) - flo));
        xa_dwl_add_jt_targets(tail(jts), flo, fhi, map_put(tcnt, rel, al_wrap(((if tcnt.contains_key(rel) { tcnt.get(rel) } else { 0 }) + 1))))
    }
}

/// Collect offsets immediately following no-fall-through instructions in decoded list `decs` of `[off, off+fnlen)`.
pub fn xa_dwl_nofall_set(s: Val, off: Val, decs: Val, m: Val, a64: Val) -> Val {
    if decs.is_none() {
        m
    } else {
        let d = head(decs);
        let rel = head(d);
        let pk = tail(d);
        let nxt = al_wrap((rel + xa_dwc_pk_len(pk)));
        let eff = if al_truthy(&(a64)) {
            xa_dwl_effect_a64(xa_dwa_word(s, al_wrap((off + rel))))
        } else {
            xa_dwl_effect(s, al_wrap((off + rel)), al_wrap((off + nxt)))
        };
        xa_dwl_nofall_set(s, off, tail(decs), (if (head(eff) == 0) { map_put(m, nxt, true) } else { m }), a64)
    }
}

/// True when decoded instruction `pk` tears down or modifies the frame pointer (`rbp`/`x29`).
pub fn xa_dwl_frame_teardown_p(pk: Val, a64: Val) -> Val {
    let kind = xa_dwc_pk_kind(pk);
    if al_truthy(&(a64)) {
        ((kind == 5) || ((kind == 6) || ((kind == 14) || ((kind == 15) || (kind == 20)))))
    } else {
        (
            (kind == 5) ||
            (
                (kind == 6) ||
                (
                    (kind == 7) ||
                    ((kind == 14) || ((kind == 15) || ((kind == 17) || ((kind == 2) && (xa_dwc_pk_arg(pk) == 5)))))
                )
            )
        )
    }
}

/// Walk final machine code `[off + i, off + fnlen)` to find the sound end offset of a local variable at `xloc`,
/// stopping at overwrites (GPR/FPR/frame-slot), calls, frame teardown, unknown ops, terminators, and branch targets.
pub fn xa_dwl_local_end_off(s: Val, off: Val, fnlen: Val, i: Val, start_off: Val, tcnt: Val, xloc: Val, x16o: Val, x17o: Val, a64: Val) -> Val {
    if ((i >= fnlen) || ((i > start_off) && mapp(tcnt) && tcnt.contains_key(i))) {
        i
    } else {
        let pk = if al_truthy(&(a64)) {
            xa_dwa_decode(s, al_wrap((off + i)), al_wrap((off + fnlen)))
        } else {
            xa_dwc_decode(s, al_wrap((off + i)), al_wrap((off + fnlen)))
        };
        if (pk == 0) {
            i
        } else {
            let nxt = al_wrap((i + xa_dwc_pk_len(pk)));
            let tag = head(xloc);
            let w = (if al_truthy(&(a64)) { xa_dwa_word(s, al_wrap((off + i))) } else { 0 });
            let eff = if al_truthy(&(a64)) {
                xa_dwl_effect_a64(w)
            } else {
                xa_dwl_effect(s, al_wrap((off + i)), al_wrap((off + nxt)))
            };
            let k = head(eff);
            if al_eq(tag, sym("mem")) {
                let td = xa_dwl_frame_teardown_p(pk, a64);
                if (al_truthy(&(td)) || (k == 4)) {
                    i
                } else if (k == 0) {
                    nxt
                } else if al_truthy(&(if al_truthy(&(a64)) {
                    xa_dwl_a64_fp_store_p(w, tail(xloc), x16o, x17o, None)
                } else {
                    xa_dwl_x64_fp_store_p(s, al_wrap((off + i)), al_wrap((off + nxt)), tail(xloc), None)
                })) {
                    i
                } else {
                    let nx = (if al_truthy(&(a64)) { xa_dwl_a64_track_x1617(w, eff, x16o, x17o) } else { None });
                    xa_dwl_local_end_off(s, off, fnlen, nxt, start_off, tcnt, xloc, (if al_truthy(&(a64)) { head(nx) } else { None }), (if al_truthy(&(a64)) { tail(nx) } else { None }), a64)
                }
            } else if (k == 4) {
                i
            } else if (k == 0) {
                nxt
            } else if al_eq(tag, sym("gpr")) {
                let r = tail(xloc);
                let bit = (if al_truthy(&(a64)) { xa_dwl_a64_bit(r) } else { xa_dwl_bit(r) });
                let cs = xa_dws_cs_gpr_p(r, a64);
                if ((k == 3) && (!al_truthy(&(cs)))) {
                    i
                } else if ((k == 1) && (!((head(tail(eff)) & bit) == 0))) {
                    i
                } else if ((k == 2) && (head(tail(eff)) == r)) {
                    i
                } else {
                    xa_dwl_local_end_off(s, off, fnlen, nxt, start_off, tcnt, xloc, x16o, x17o, a64)
                }
            } else {
                let r = tail(xloc);
                let cs_fp = (if al_truthy(&(a64)) { ((r >= 8) && (r <= 15)) } else { None });
                let fpm = if al_truthy(&(a64)) {
                    xa_dwl_fp_write_mask_a64(w)
                } else {
                    xa_dwl_fp_write_mask_x64(s, al_wrap((off + i)), al_wrap((off + nxt)))
                };
                if ((k == 3) && (!al_truthy(&(cs_fp)))) {
                    i
                } else if ((fpm < 0) || (!((fpm & al_wrap((1 << (r & 63)))) == 0))) {
                    i
                } else {
                    xa_dwl_local_end_off(s, off, fnlen, nxt, start_off, tcnt, xloc, x16o, x17o, a64)
                }
            }
        }
    }
}

/// Recover `(x16o . x17o)` offsets relative to `x29` from up to two straight-line AArch64 instructions before `rel`.
pub fn xa_dwl_a64_prev_x1617(s: Val, off: Val, rel: Val, tcnt: Val, nofall: Val, pmap: Val) -> Val {
    let p1 = if (mapp(pmap) &&
            (!(mapp(tcnt) && tcnt.contains_key(rel))) &&
            (!(mapp(nofall) && nofall.contains_key(rel)))) {
        pmap.get(rel)
    } else {
        None
    };
    if (!numberp(p1)) {
        cons(None, None)
    } else {
        let p2 = if ((!(mapp(tcnt) && tcnt.contains_key(p1))) && (!(mapp(nofall) && nofall.contains_key(p1)))) {
            pmap.get(p1)
        } else {
            None
        };
        let st0 = if numberp(p2) {
            {
                let w2 = xa_dwa_word(s, al_wrap((off + p2)));
                xa_dwl_a64_track_x1617(w2, xa_dwl_effect_a64(w2), None, None)
            }
        } else {
            cons(None, None)
        };
        let w1 = xa_dwa_word(s, al_wrap((off + p1)));
        xa_dwl_a64_track_x1617(w1, xa_dwl_effect_a64(w1), head(st0), tail(st0))
    }
}

/// True when a proven straight-line store to frame slot `[fp + val, fp + val + 8)` precedes `cur` within `steps`
/// instructions without crossing a branch target, call, frame teardown, or unknown instruction.
pub fn xa_dwl_mem_written_p(s: Val, off: Val, fnlen: Val, cur: Val, soff: Val, val: Val, tcnt: Val, nofall: Val, pmap: Val, a64: Val, steps: Val) -> Val {
    if ((steps <= 0) ||
        ((cur < soff) &&
            ((mapp(tcnt) && tcnt.contains_key(cur)) || (mapp(nofall) && nofall.contains_key(cur))))) {
        None
    } else {
        let prel = (if mapp(pmap) { pmap.get(cur) } else { None });
        if (!numberp(prel)) {
            None
        } else {
            let pk = if al_truthy(&(a64)) {
                xa_dwa_decode(s, al_wrap((off + prel)), al_wrap((off + fnlen)))
            } else {
                xa_dwc_decode(s, al_wrap((off + prel)), al_wrap((off + fnlen)))
            };
            if ((pk == 0) || al_truthy(&(xa_dwl_frame_teardown_p(pk, a64)))) {
                None
            } else {
                let w = (if al_truthy(&(a64)) { xa_dwa_word(s, al_wrap((off + prel))) } else { 0 });
                let eff = if al_truthy(&(a64)) {
                    xa_dwl_effect_a64(w)
                } else {
                    xa_dwl_effect(s, al_wrap((off + prel)), al_wrap((off + cur)))
                };
                let k = head(eff);
                if ((k == 0) || (k == 3) || (k == 4)) {
                    None
                } else if al_truthy(&(if al_truthy(&(a64)) {
                    {
                        let xo = xa_dwl_a64_prev_x1617(s, off, prel, tcnt, nofall, pmap);
                        xa_dwl_a64_fp_store_p(w, val, head(xo), tail(xo), true)
                    }
                } else {
                    xa_dwl_x64_fp_store_p(s, al_wrap((off + prel)), al_wrap((off + cur)), val, true)
                })) {
                    true
                } else {
                    xa_dwl_mem_written_p(s, off, fnlen, prel, soff, val, tcnt, nofall, pmap, a64, al_wrap((steps - 1)))
                }
            }
        }
    }
}

/// Find the first label in `lbls` that has an entry in `m`, returning `(lbl . val)` or nil.
pub fn xa_dwl_find_fn_entry(lbls: Val, m: Val) -> Val {
    if (lbls.is_none() || (!mapp(m))) {
        None
    } else if m.contains_key(head(lbls)) {
        cons(head(lbls), m.get(head(lbls)))
    } else {
        xa_dwl_find_fn_entry(tail(lbls), m)
    }
}

/// Append one `.debug_loc` single-range list `(saddr, eaddr, expr)` at offset `pos`, returning `(bytes . relocs)`.
pub fn xa_dwl_one_loclist(saddr: Val, eaddr: Val, expr: Val, pos: Val, rel1: Val) -> Val {
    let bytes = xa_dw_join(vec![xa_dw_u64(saddr), xa_dw_u64(eaddr), xa_dw_u16(expr.len()), expr, xa_dw_u64(0), xa_dw_u64(0)]);
    let rels = (if rel1.is_none() { None } else { vec![cons(al_wrap((pos + 8)), rel1), cons(pos, rel1)] });
    cons(bytes, rels)
}

/// Validate one local record `rec` at its `xdbg_vs_*` start address, verifying branch-target, no-fall-through, and
/// preceding-instruction register/frame-slot write checks; returns `#(nm file line vty saddr eaddr expr nil)` or nil.
pub fn xa_dwl_try_one_var(rec: Val, fstarts: Val, flo: Val, fhi: Val, img: Val, vb: Val, tcnt: Val, nofall: Val, pmap: Val, a64: Val) -> Val {
    let idx = al_at(rec, 0);
    let saddr = (if mapp(fstarts) { fstarts.get(idx) } else { None });
    if ((!numberp(saddr)) || (saddr < flo) || (saddr >= fhi)) {
        None
    } else {
        let soff = al_wrap((saddr - flo));
        if ((mapp(tcnt) && tcnt.contains_key(soff)) || (mapp(nofall) && nofall.contains_key(soff))) {
            None
        } else {
            let xloc = al_at(rec, 5);
            let off = al_wrap((flo - vb));
            let fnlen = al_wrap((fhi - flo));
            let prel = (if mapp(pmap) { pmap.get(soff) } else { None });
            let w_ok = if al_eq(head(xloc), sym("mem")) {
                xa_dwl_mem_written_p(img, off, fnlen, soff, soff, tail(xloc), tcnt, nofall, pmap, a64, 4)
            } else {
                if numberp(prel) {
                    xa_dwl_inst_writes_loc_p(img, al_wrap((off + prel)), al_wrap((off + soff)), xloc, a64)
                } else {
                    None
                }
            };
            if (!al_truthy(&(w_ok))) {
                None
            } else {
                let eoff = xa_dwl_local_end_off(img, off, fnlen, soff, soff, tcnt, xloc, None, None, a64);
                let eaddr = al_wrap((flo + eoff));
                let expr = xa_dwl_local_expr(al_at(rec, 4), xloc, a64);
                if ((eaddr <= saddr) || (eaddr > fhi) || (expr.len() == 0)) {
                    None
                } else {
                    vec![al_at(rec, 1), al_at(rec, 2), al_at(rec, 3), al_at(rec, 4), saddr, eaddr, expr, None]
                }
            }
        }
    }
}

/// Collect raw local variable records for one function, falling back to the boxed `val` record (slot 7) if an
/// unboxed candidate fails machine-byte verification.
pub fn xa_dwl_collect_raw_vars(recs: Val, fstarts: Val, flo: Val, fhi: Val, img: Val, vb: Val, tcnt: Val, nofall: Val, pmap: Val, a64: Val, acc: Val) -> Val {
    if recs.is_none() {
        reverse(acc)
    } else {
        let rec = head(recs);
        let hit0 = xa_dwl_try_one_var(rec, fstarts, flo, fhi, img, vb, tcnt, nofall, pmap, a64);
        let fb = (if (hit0.is_none() && (rec.len() > 7)) { al_at(rec, 7) } else { None });
        let hit = (if (!hit0.is_none()) { hit0 } else { (if vecp(fb) { xa_dwl_try_one_var(fb, fstarts, flo, fhi, img, vb, tcnt, nofall, pmap, a64) } else { None }) });
        xa_dwl_collect_raw_vars(tail(recs), fstarts, flo, fhi, img, vb, tcnt, nofall, pmap, a64, (if hit.is_none() { acc } else { cons(hit, acc) }))
    }
}

/// Clip any earlier local record in `done` with the same name as `nm` that overlaps `[inner-s, inner-e)`.
pub fn xa_dwl_clip_outer(done: Val, nm: Val, inner_s: Val, inner_e: Val, acc: Val) -> Val {
    if done.is_none() {
        reverse(acc)
    } else {
        let it = head(done);
        if ((al_at(it, 0) == nm) && (al_at(it, 4) < inner_e) && (al_at(it, 5) > inner_s)) {
            xa_dwl_clip_outer(tail(done), nm, inner_s, inner_e, (if (al_at(it, 4) < inner_s) { cons(
                vec![
                    al_at(it, 0),
                    al_at(it, 1),
                    al_at(it, 2),
                    al_at(it, 3),
                    al_at(it, 4),
                    inner_s,
                    al_at(it, 6),
                    al_at(it, 7)
                ],
                acc
            ) } else { (if (al_at(it, 5) > inner_e) { cons(
                vec![
                    al_at(it, 0),
                    al_at(it, 1),
                    al_at(it, 2),
                    al_at(it, 3),
                    inner_e,
                    al_at(it, 5),
                    al_at(it, 6),
                    al_at(it, 7)
                ],
                acc
            ) } else { acc }) }))
        } else {
            xa_dwl_clip_outer(tail(done), nm, inner_s, inner_e, cons(it, acc))
        }
    }
}

/// Resolve shadowed `let` bindings in `raws`: mark each shadowed inner binding for `DW_TAG_lexical_block` and clip
/// any overlapping earlier binding of the same name while preserving disjoint sibling-branch bindings.
pub fn xa_dwl_resolve_shadows(raws: Val, seen: Val, done: Val) -> Val {
    if raws.is_none() {
        done
    } else {
        let it = head(raws);
        let nm = al_at(it, 0);
        if seen.contains_key(nm) {
            let done1 = xa_dwl_clip_outer(done, nm, al_at(it, 4), al_at(it, 5), None);
            let nit = vec![
                al_at(it, 0),
                al_at(it, 1),
                al_at(it, 2),
                al_at(it, 3),
                al_at(it, 4),
                al_at(it, 5),
                al_at(it, 6),
                true
            ];
            xa_dwl_resolve_shadows(tail(raws), seen, append(done1, vec![nit]))
        } else {
            xa_dwl_resolve_shadows(tail(raws), map_put(seen, nm, true), append(done, vec![it]))
        }
    }
}

/// Emit `.debug_loc` entries for shadow-resolved local records, producing
/// `#(nm file line vty loc-off expr-or-nil block-p saddr eaddr)`: `(entries pos loc rels)`.
pub fn xa_dwl_emit_var_locs(items: Val, pos: Val, loc: Val, rels: Val, rel1: Val, acc: Val) -> Val {
    if items.is_none() {
        vec![reverse(acc), pos, loc, rels]
    } else {
        let it = head(items);
        let saddr = al_at(it, 4);
        let eaddr = al_at(it, 5);
        let ll = xa_dwl_one_loclist(saddr, eaddr, al_at(it, 6), pos, rel1);
        xa_dwl_emit_var_locs(tail(items), al_wrap((pos + head(ll).len())), cons(head(ll), loc), append(tail(ll), rels), rel1, cons(
            vec![al_at(it, 0), al_at(it, 1), al_at(it, 2), al_at(it, 3), pos, None, al_at(it, 7), saddr, eaddr],
            acc
        ))
    }
}

/// Build `DW_TAG_variable` entries for one function's resolved locals using branch-target, no-fall-through, and
/// preceding-instruction write guards. Fails closed (drops locals) when instruction decoding fails.
pub fn xa_dwl_fn_vars(recs: Val, fstarts: Val, flo: Val, fhi: Val, img: Val, vb: Val, pos: Val, loc: Val, rels: Val, a64: Val, rel1: Val, jts: Val, acc: Val) -> Val {
    let off = al_wrap((flo - vb));
    let fnlen = al_wrap((fhi - flo));
    let dec = xa_dwc_fn_decode(img, off, al_wrap((off + fnlen)), off, None, a64);
    if (!al_truthy(&(head(dec)))) {
        vec![None, pos, loc, rels]
    } else {
        let decs = reverse(tail(dec));
        let tcnt0 = xa_dwl_target_counts(xa_dwc_fn_targets(decs, fnlen, None, a64), HashMap::new());
        let tcnt = xa_dwl_add_jt_targets(jts, flo, fhi, tcnt0);
        let nofall = xa_dwl_nofall_set(img, off, decs, HashMap::new(), a64);
        let pmap = xa_dwl_prev_map(img, off, fnlen, 0, HashMap::new(), a64);
        let raws = xa_dwl_collect_raw_vars(recs, fstarts, flo, fhi, img, vb, tcnt, nofall, pmap, a64, None);
        let resolved = xa_dwl_resolve_shadows(raws, HashMap::new(), None);
        xa_dwl_emit_var_locs(resolved, pos, loc, rels, rel1, acc)
    }
}

/// Parameter location-list relocations for Mach-O 64 (`rel1` non-nil) across ranges `rs` starting at `pos`.
pub fn xa_dwl_param_loc_rels(rs: Val, pos: Val, rel1: Val, a64: Val, ptr_p: Val, acc: Val) -> Val {
    if (rs.is_none() || rel1.is_none()) {
        acc
    } else {
        let r = head(rs);
        let e = xa_dwl_home_expr(nth(2, r), a64, ptr_p);
        let esz = al_wrap((18 + e.len()));
        xa_dwl_param_loc_rels(tail(rs), al_wrap((pos + esz)), rel1, a64, ptr_p, cons(cons(al_wrap((pos + 8)), rel1), cons(cons(pos, rel1), acc)))
    }
}

/// Normalize a type-table parameter type into a DWARF type-map key (`"struct:<name>"`, `"data:<name>"`, or `"val"`).
pub fn xa_dwl_param_type_key(ty: Val) -> Val {
    if stringp(ty) {
        let s = string_downcase(ty);
        if (al_truthy(&(xa_dw_prefix_p(s, "struct:"))) || al_truthy(&(xa_dw_prefix_p(s, "data:")))) {
            s
        } else {
            "val"
        }
    } else if symbolp(ty) {
        xa_dwl_param_type_key(symbol_to_string(ty))
    } else if pairp(ty) {
        xa_dwl_param_type_key(head(ty))
    } else {
        "val"
    }
}

/// Parameter type-key list for function `name` from `ftypes` (nil when unavailable).
pub fn xa_dwl_fn_ptypes(name: Val, ftypes: Val) -> Val {
    let hit = (if ftypes.is_none() { None } else { xa_sb_get(name, ftypes) });
    if (pairp(hit) && pairp(tail(hit)) && pairp(head(tail(hit)))) {
        head(tail(hit))
    } else {
        None
    }
}

/// Like `xa-dwl-fn-params`, also collecting Mach-O 64 `rel1` relocations on `.debug_loc` range entries and
/// carrying per-parameter type keys `(list name loc-off-or-nil ty-key)`.
pub fn xa_dwl_fn_params_rel(names: Val, ptys: Val, ranges: Val, base: Val, pos: Val, loc: Val, rels: Val, acc: Val, a64: Val, rel1: Val) -> Val {
    if names.is_none() {
        vec![reverse(acc), pos, loc, rels]
    } else {
        let rs = (if pairp(ranges) { head(ranges) } else { None });
        let tk = (if pairp(ptys) { xa_dwl_param_type_key(head(ptys)) } else { "val" });
        let pt1 = (if pairp(ptys) { tail(ptys) } else { None });
        if rs.is_none() {
            xa_dwl_fn_params_rel(tail(names), pt1, (if pairp(ranges) { tail(ranges) } else { None }), base, pos, loc, rels, cons(vec![head(names), None, tk], acc), a64, rel1)
        } else {
            let ptr_p = xa_dwl_ptr_type_p(tk);
            let ll = xa_dwl_loclist(rs, base, None, a64, ptr_p);
            let pr = xa_dwl_param_loc_rels(rs, pos, rel1, a64, ptr_p, rels);
            xa_dwl_fn_params_rel(tail(names), pt1, tail(ranges), base, al_wrap((pos + ll.len())), cons(ll, loc), pr, cons(vec![head(names), pos, tk], acc), a64, rel1)
        }
    }
}

/// Compute both formal parameters and local variables for all user records `fs`:
/// returns `#(param-map var-map debug-loc-bytes loc-rels)`.
pub fn xa_dwl_cu_all(fs: Val, funs: Val, ftypes: Val, img: Val, vb: Val, fn_locals_map: Val, var_starts: Val, jts: Val, a64: Val, rel1: Val, pm: Val, vm: Val, pos: Val, loc: Val, rels: Val) -> Val {
    if fs.is_none() {
        vec![pm, vm, xa_dw_join(reverse(loc)), rels]
    } else {
        let f = head(fs);
        let flo = al_at(f, 0);
        let fhi = al_at(f, 1);
        let jts1 = xa_dws_skip_below(jts, flo);
        let rec = if ((!funs.is_none()) &&
                al_truthy(&(al_at(f, 3))) &&
                (al_at(f, 6) == 0) &&
                (!(al_truthy(&(xa_dwl_f64_fn_p(al_at(f, 2), ftypes)))))) {
            xa_sb_get_val(al_at(f, 2), funs)
        } else {
            None
        };
        let pnames = (if rec.is_none() { None } else { xa_dwl_params(rec) });
        let ptys = (if pnames.is_none() { None } else { xa_dwl_fn_ptypes(al_at(f, 2), ftypes) });
        let im = (if pnames.is_none() { cons(0, 0) } else { xa_dwl_fn_inv(al_at(f, 2), rec, pnames) });
        let pr = if pnames.is_none() {
            vec![None, pos, loc, rels]
        } else {
            xa_dwl_fn_params_rel(pnames, ptys, xa_dwl_fn_locs_jt_inv(img, al_wrap((flo - vb)), al_wrap((fhi - flo)), pnames.len(), a64, xa_dwl_jt_rel_list(jts1, flo, fhi, None), head(im), tail(im)), flo, pos, loc, rels, None, a64, rel1)
        };
        let pm1 = (if (nth(0, pr)).is_none() { pm } else { map_put(pm, flo, nth(0, pr)) });
        let lhit = if (al_truthy(&(al_at(f, 3))) && mapp(fn_locals_map)) {
            xa_dwl_find_fn_entry(al_at(f, 7), fn_locals_map)
        } else {
            None
        };
        let vr = if lhit.is_none() {
            vec![None, nth(1, pr), nth(2, pr), nth(3, pr)]
        } else {
            xa_dwl_fn_vars(tail(lhit), (if mapp(var_starts) { var_starts.get(head(lhit)) } else { None }), flo, fhi, img, vb, nth(1, pr), nth(2, pr), nth(3, pr), a64, rel1, jts1, None)
        };
        let vm1 = (if (nth(0, vr)).is_none() { vm } else { map_put(vm, flo, nth(0, vr)) });
        xa_dwl_cu_all(tail(fs), funs, ftypes, img, vb, fn_locals_map, var_starts, jts1, a64, rel1, pm1, vm1, nth(1, vr), nth(2, vr), nth(3, vr))
    }
}

