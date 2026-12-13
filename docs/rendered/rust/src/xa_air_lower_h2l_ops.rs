// [Alien pure view (rust) | 146 fns, 0 structs | 0 effectful]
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
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Chase the `h.refine`/`h.check` substitution map up to 64 hops to find the underlying SSA value name.
pub fn xa_air_h2l_resolve_var(vn: Val, subst: Val, steps: Val) -> Val {
    if (steps >= 64) {
        vn
    } else {
        let nv = xa_sb_get_val(vn, subst);
        if nv.is_none() {
            vn
        } else {
            xa_air_h2l_resolve_var(nv, subst, al_wrap((steps + 1)))
        }
    }
}

/// Rewrite SSA variable arguments inside a `blk-ref` operand through the substitution map.
pub fn xa_air_h2l_subst_blkref(opnd: Val, subst: Val) -> Val {
    if (pairp(opnd) && al_eq(head(opnd), sym("blk-ref"))) {
        let args = nth(2, opnd);
        let next = xa_air_h2l_subst_ops(args, subst);
        if al_eq(args, next) {
            opnd
        } else {
            vec![sym("blk-ref"), nth(1, opnd), next]
        }
    } else {
        opnd
    }
}

/// Rewrite a single AIR operand, keeping the original record when an alias does not change it.
pub fn xa_air_h2l_subst_op(opnd: Val, subst: Val) -> Val {
    if (!pairp(opnd)) {
        opnd
    } else {
        let tag = head(opnd);
        if al_eq(tag, sym("var")) {
            let v = head(tail(opnd));
            let root = xa_air_h2l_resolve_var(v, subst, 0);
            if al_eq(v, root) {
                opnd
            } else {
                vec![sym("var"), root]
            }
        } else if al_eq(tag, sym("blk-ref")) {
            xa_air_h2l_subst_blkref(opnd, subst)
        } else if al_eq(tag, sym("sw-arm")) {
            let ref_ = nth(2, opnd);
            let next = xa_air_h2l_subst_blkref(ref_, subst);
            if al_eq(ref_, next) {
                opnd
            } else {
                vec![sym("sw-arm"), nth(1, opnd), next]
            }
        } else {
            opnd
        }
    }
}

/// Copy the checked prefix only after finding a changed operand.
// local
fn xa_air_h2l_subst_prefix(ops: Val, stop: Val, acc: Val) -> Val {
    if al_eq(ops, stop) {
        acc
    } else {
        xa_air_h2l_subst_prefix(tail(ops), stop, cons(head(ops), acc))
    }
}

/// Rewrite the suffix once the first alias is found.
// local
fn xa_air_h2l_subst_tail(ops: Val, subst: Val, acc: Val) -> Val {
    if ops.is_none() {
        reverse(acc)
    } else {
        xa_air_h2l_subst_tail(tail(ops), subst, cons(xa_air_h2l_subst_op(head(ops), subst), acc))
    }
}

/// Find the first changed operand, returning the input list without allocation if nothing changes.
// local
fn xa_air_h2l_subst_scan(ops: Val, orig: Val, subst: Val) -> Val {
    if ops.is_none() {
        orig
    } else {
        let next = xa_air_h2l_subst_op(head(ops), subst);
        if al_eq(next, head(ops)) {
            xa_air_h2l_subst_scan(tail(ops), orig, subst)
        } else {
            xa_air_h2l_subst_tail(tail(ops), subst, cons(next, xa_air_h2l_subst_prefix(orig, ops, None)))
        }
    }
}

/// Reuse the original operand list unless the refine/check map actually rewrites it.
pub fn xa_air_h2l_subst_ops(ops: Val, subst: Val) -> Val {
    if (ops.is_none() || (subst.len() == 0)) {
        ops
    } else {
        xa_air_h2l_subst_scan(ops, ops, subst)
    }
}

/// Direct runtime-mapped H ops (fallback for larger vec.new or ops without inline fast paths)
pub fn xa_air_h2l_rt_op_name(op: Val, args: Val) -> Val {
    if (op == "h.div") {
        "rt_div2"
    } else if (op == "h.mod") {
        "rt_mod2"
    } else if (op == "h.vec.len") {
        "rt_b_vec_len"
    } else if (op == "h.vec.new") {
        "rt_b_vec"
    } else if (op == "h.vec.ref") {
        "rt_b_vec_ref"
    } else if (op == "h.vec.set") {
        "rt_b_vec_set"
    } else if (op == "h.vec.set.reuse") {
        "rt_fbip_vec_set"
    } else if (op == "h.str.len") {
        "rt_b_string_length"
    } else if (op == "h.str.byte") {
        "rt_b_char_code_at"
    } else if (op == "h.str.cat") {
        if (xa_list_len(args) == 2) {
            "rt_str_append2"
        } else {
            "rt_b_string_append"
        }
    } else if (op == "h.map.get") {
        "rt_b_map_get"
    } else if (op == "h.map.put") {
        "rt_b_map_put"
    } else if (op == "h.map.put.reuse") {
        "rt_fbip_map_put"
    } else if (op == "h.rev.reuse") {
        "rt_fbip_reverse"
    } else if (op == "h.f64.box") {
        "rt_f64_box"
    } else if (op == "h.f64.unbox") {
        "rt_f64_unbox"
    } else if (op == "h.fuel") {
        "rt_sandbox_tick"
    } else {
        None
    }
}

/// Pair alloc / car / cdr
/// Lower `h.cons` into a 24-byte `l.alloc` (header 6152), car/cdr stores at offsets 8 and 16, and tag-1
/// pointer tagging.
pub fn xa_air_h2l_emit_cons(a_op: Val, b_op: Val, dst: Val, facts: Val, attrs: Val, st: Val) -> Val {
    let pr = xa_air_h2l_emit_fresh("ptr", "l.alloc", vec![vec![sym("imm-i"), 24], vec![sym("imm-i"), 6152]], st);
    let p = head(pr);
    let __th_1 = xa_air_h2l_emit(
        None,
        "l.store",
        vec![vec![sym("imm-type"), "val"], vec![sym("var"), p], vec![sym("imm-i"), 8], a_op],
        None,
        tail(pr)
    );
    let __th_2 = xa_air_h2l_emit(
        None,
        "l.store",
        vec![vec![sym("imm-type"), "val"], vec![sym("var"), p], vec![sym("imm-i"), 16], b_op],
        None,
        __th_1
    );
    xa_air_h2l_emit_facts(
        vec![vec![dst, "val"]],
        "l.tag",
        vec![vec![sym("var"), p], vec![sym("imm-i"), 1]],
        facts,
        attrs,
        __th_2
    )
}

/// Lower `h.car`/`h.cdr` into a direct `l.load` when known-pair, a tag-1 trap-pair check when proven
/// non-nil, otherwise check tag 1, return `nil` on `nil` (word 7), or trap `pair`.
pub fn xa_air_h2l_emit_car_cdr(off: Val, x_op: Val, dst: Val, known_pair: Val, non_nil_p: Val, st: Val) -> Val {
    if al_truthy(&(known_pair)) {
        xa_air_h2l_emit_dst(
            dst,
            "val",
            "l.load",
            vec![vec![sym("imm-type"), "val"], x_op, vec![sym("imm-i"), off]],
            None,
            st
        )
    } else if al_truthy(&(non_nil_p)) {
        let src = xa_air_h2l_st_src(st);
        let wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", vec![x_op], st);
        let tgr = xa_air_h2l_emit_fresh(
            "i64",
            "l.and",
            vec![vec![sym("var"), head(wr)], vec![sym("imm-i"), 7]],
            tail(wr)
        );
        let ipr = xa_air_h2l_emit_fresh(
            "b1",
            "l.eq",
            vec![vec![sym("var"), head(tgr)], vec![sym("imm-i"), 1]],
            tail(tgr)
        );
        let brp = xa_air_h2l_fresh_blk(tail(ipr));
        let pblk = head(brp);
        let brt = xa_air_h2l_ensure_type_trap_blk("pair", src, tail(brp));
        let tblk = head(brt);
        let __th_1 = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(ipr), pblk, None, tblk, None, src), tail(brt));
        let __th_2 = xa_air_h2l_finish_local_trap_blk("pair", tblk, src, __th_1);
        let __th_3 = xa_air_h2l_open_blk(pblk, None, None, __th_2);
        xa_air_h2l_emit_dst(
            dst,
            "val",
            "l.load",
            vec![vec![sym("imm-type"), "val"], x_op, vec![sym("imm-i"), off]],
            None,
            __th_3
        )
    } else {
        let src = xa_air_h2l_st_src(st);
        let wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", vec![x_op], st);
        let w = head(wr);
        let tgr = xa_air_h2l_emit_fresh("i64", "l.and", vec![vec![sym("var"), w], vec![sym("imm-i"), 7]], tail(wr));
        let ipr = xa_air_h2l_emit_fresh(
            "b1",
            "l.eq",
            vec![vec![sym("var"), head(tgr)], vec![sym("imm-i"), 1]],
            tail(tgr)
        );
        let brp = xa_air_h2l_fresh_blk(tail(ipr));
        let pblk = head(brp);
        let brc = xa_air_h2l_fresh_blk(tail(brp));
        let cblk = head(brc);
        let brn = xa_air_h2l_fresh_blk(tail(brc));
        let nblk = head(brn);
        let brt = xa_air_h2l_ensure_type_trap_blk("pair", src, tail(brn));
        let tblk = head(brt);
        let brj = xa_air_h2l_fresh_blk(tail(brt));
        let jblk = head(brj);
        let st1 = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(ipr), pblk, None, cblk, None, src), tail(brj));
        let st2 = xa_air_h2l_open_blk(pblk, None, None, st1);
        let lr = xa_air_h2l_emit_fresh(
            "val",
            "l.load",
            vec![vec![sym("imm-type"), "val"], x_op, vec![sym("imm-i"), off]],
            st2
        );
        let st3 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, vec![head(lr)], src), tail(lr));
        let st4 = xa_air_h2l_open_blk(cblk, None, vec!["cold"], st3);
        let inr = xa_air_h2l_emit_fresh("b1", "l.eq", vec![vec![sym("var"), w], vec![sym("imm-i"), 7]], st4);
        let st5 = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(inr), nblk, None, tblk, None, src), tail(inr));
        let st5b = xa_air_h2l_finish_local_trap_blk("pair", tblk, src, st5);
        let st6 = xa_air_h2l_open_blk(nblk, None, vec!["cold"], st5b);
        let rnr = xa_air_h2l_emit_fresh("val", "h.const", vec![vec![sym("imm-nil")]], st6);
        let __th_1 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, vec![head(rnr)], src), tail(rnr));
        xa_air_h2l_open_blk(jblk, vec![vec![dst, "val", None]], None, __th_1)
    }
}

/// For a proven pair-or-nil, branch on nil alone and retain the nil result without touching memory.
pub fn xa_air_h2l_emit_list_field(off: Val, x_op: Val, dst: Val, st: Val) -> Val {
    let src = xa_air_h2l_st_src(st);
    let wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", vec![x_op], st);
    let nr = xa_air_h2l_emit_fresh(
        "b1",
        "l.eq",
        vec![vec![sym("var"), head(wr)], vec![sym("imm-i"), 7]],
        tail(wr)
    );
    let p = xa_air_h2l_fresh_blk(tail(nr));
    let n = xa_air_h2l_fresh_blk(tail(p));
    let j = xa_air_h2l_fresh_blk(tail(n));
    let ps = {
        let __th_1 = tail(j);
        let __th_2 = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(nr), head(n), None, head(p), None, src), __th_1);
        xa_air_h2l_open_blk(head(p), None, None, __th_2)
    };
    let lr = xa_air_h2l_emit_fresh(
        "val",
        "l.load",
        vec![vec![sym("imm-type"), "val"], x_op, vec![sym("imm-i"), off]],
        ps
    );
    let ns = {
        let __th_1 = tail(lr);
        let __th_2 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(head(j), vec![head(lr)], src), __th_1);
        xa_air_h2l_open_blk(head(n), None, vec!["cold"], __th_2)
    };
    let nv = xa_air_h2l_emit_fresh("val", "h.const", vec![vec![sym("imm-nil")]], ns);
    let __th_1 = tail(nv);
    let __th_2 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(head(j), vec![head(nv)], src), __th_1);
    xa_air_h2l_open_blk(head(j), vec![vec![dst, "val", None]], None, __th_2)
}

/// Lower pair access without computing arithmetic metadata, selecting the weakest check needed by the operand facts.
pub fn xa_air_h2l_lower_car_cdr(op: Val, dsts: Val, orig_args: Val, args: Val, attrs: Val, valtbl: Val, blocks: Val, st: Val) -> Val {
    let x = head(args);
    let o = head(orig_args);
    let kmap = xa_air_h2l_st_kmap(st);
    let k = xa_air_v_get_attr(attrs, "k0");
    let nn = (!((xa_air_v_get_attr(attrs, "non-nil")).is_none()));
    let dst = (if pairp(dsts) { head(head(dsts)) } else { None });
    let off = (if (op == "h.car") { 7 } else { 15 });
    let xk = xa_air_h2l_op_known_kind(x, kmap, valtbl, blocks);
    let kp = if (tail(k) == "pair") {
        true
    } else {
        al_or(xa_air_h2l_op_is_kind_p(o, kmap, "pair"), || xa_air_h2l_op_is_kind_p(x, kmap, "pair"))
    };
    let kl = if (!al_truthy(&(kp))) {
        if (tail(k) == "list") {
            true
        } else {
            al_or(xa_air_h2l_op_is_kind_p(o, kmap, "list"), || xa_air_h2l_op_is_kind_p(x, kmap, "list"))
        }
    } else {
        None
    };
    if ((!al_truthy(&(kp))) &&
        (!al_truthy(&(kl))) &&
        (!(al_truthy(&(xa_air_h2l_kind_may_be_p(xk, "pair")))))) {
        if (xk == "nil") {
            xa_air_h2l_emit_dst(dst, "val", "h.const", vec![vec![sym("imm-nil")]], None, st)
        } else {
            xa_air_h2l_emit_facts(
                dsts,
                "call.rt",
                vec![vec![sym("imm-sym"), (if (op == "h.car") { "rt_b_car" } else { "rt_b_cdr" })], x],
                None,
                attrs,
                st
            )
        }
    } else if (al_truthy(&(kl)) && (!al_truthy(&(nn)))) {
        xa_air_h2l_emit_list_field(off, x, dst, st)
    } else {
        xa_air_h2l_emit_car_cdr(off, x, dst, (if al_truthy(&(kp)) { kp } else { (if al_truthy(&(kl)) { nn } else { None }) }), nn, st)
    }
}

/// Lower `(at x i)` of unknown kind: a plain vector (tag 5, subtag 104) with a fixnum 0 <= i < len loads inline; any
/// other value or index takes a cold `rt_b_at` call, so results and errors are unchanged.
pub fn xa_air_h2l_emit_at_fast(x_op: Val, i_op: Val, const_k: Val, known_fix: Val, dst: Val, st: Val) -> Val {
    let src = xa_air_h2l_st_src(st);
    let brs = xa_air_h2l_fresh_blk(st);
    let sblk = head(brs);
    let brj = xa_air_h2l_fresh_blk(tail(brs));
    let jblk = head(brj);
    let wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", vec![x_op], tail(brj));
    let tgr = xa_air_h2l_emit_fresh(
        "i64",
        "l.and",
        vec![vec![sym("var"), head(wr)], vec![sym("imm-i"), 7]],
        tail(wr)
    );
    let i5r = xa_air_h2l_emit_fresh(
        "b1",
        "l.eq",
        vec![vec![sym("var"), head(tgr)], vec![sym("imm-i"), 5]],
        tail(tgr)
    );
    let brh = xa_air_h2l_fresh_blk(tail(i5r));
    let st1 = {
        let __th_1 = tail(brh);
        let __th_2 = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(i5r), head(brh), None, sblk, None, src), __th_1);
        xa_air_h2l_open_blk(head(brh), None, None, __th_2)
    };
    let hdrr = xa_air_h2l_emit_fresh(
        "i64",
        "l.load",
        vec![vec![sym("imm-type"), "i64"], x_op, vec![sym("imm-i"), -5]],
        st1
    );
    let subr = xa_air_h2l_emit_fresh(
        "i64",
        "l.and",
        vec![vec![sym("var"), head(hdrr)], vec![sym("imm-i"), 248]],
        tail(hdrr)
    );
    let isr = xa_air_h2l_emit_fresh(
        "b1",
        "l.eq",
        vec![vec![sym("var"), head(subr)], vec![sym("imm-i"), 104]],
        tail(subr)
    );
    let brl = xa_air_h2l_fresh_blk(tail(isr));
    let st2 = {
        let __th_1 = tail(brl);
        let __th_2 = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(isr), head(brl), None, sblk, None, src), __th_1);
        xa_air_h2l_open_blk(head(brl), None, None, __th_2)
    };
    let st3 = if ((!const_k.is_none()) || al_truthy(&(known_fix))) {
        st2
    } else {
        {
            let wir = xa_air_h2l_emit_fresh("i64", "l.val.bits", vec![i_op], st2);
            let itr = xa_air_h2l_emit_fresh(
                "i64",
                "l.and",
                vec![vec![sym("var"), head(wir)], vec![sym("imm-i"), 7]],
                tail(wir)
            );
            let ifr = xa_air_h2l_emit_fresh(
                "b1",
                "l.eq",
                vec![vec![sym("var"), head(itr)], vec![sym("imm-i"), 0]],
                tail(itr)
            );
            let bri = xa_air_h2l_fresh_blk(tail(ifr));
            let __th_1 = tail(bri);
            let __th_2 = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(ifr), head(bri), None, sblk, None, src), __th_1);
            xa_air_h2l_open_blk(head(bri), None, None, __th_2)
        }
    };
    let uir = if (!const_k.is_none()) {
        cons(vec![sym("imm-i"), const_k], st3)
    } else {
        {
            let wir = xa_air_h2l_emit_fresh("i64", "l.val.bits", vec![i_op], st3);
            let sr = xa_air_h2l_emit_fresh(
                "i64",
                "l.sar",
                vec![vec![sym("var"), head(wir)], vec![sym("imm-i"), 3]],
                tail(wir)
            );
            cons(vec![sym("var"), head(sr)], tail(sr))
        }
    };
    let ui_op = head(uir);
    let lr = xa_air_h2l_emit_fresh(
        "i64",
        "l.load",
        vec![vec![sym("imm-type"), "i64"], x_op, vec![sym("imm-i"), 3]],
        tail(uir)
    );
    let bndr = xa_air_h2l_emit_fresh("b1", "l.ult", vec![ui_op, vec![sym("var"), head(lr)]], tail(lr));
    let brf = xa_air_h2l_fresh_blk(tail(bndr));
    let st4 = {
        let __th_1 = tail(brf);
        let __th_2 = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(bndr), head(brf), None, sblk, None, src), __th_1);
        xa_air_h2l_open_blk(head(brf), None, None, __th_2)
    };
    let er = if (!const_k.is_none()) {
        xa_air_h2l_emit_fresh(
            "val",
            "l.load",
            vec![vec![sym("imm-type"), "val"], x_op, vec![sym("imm-i"), (11 + (8 * const_k))]],
            st4
        )
    } else {
        xa_air_h2l_emit_fresh(
            "val",
            "l.loadx",
            vec![vec![sym("imm-type"), "val"], x_op, ui_op, vec![sym("imm-i"), 8], vec![sym("imm-i"), 11]],
            st4
        )
    };
    let st5 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, vec![head(er)], src), tail(er));
    let st6 = xa_air_h2l_open_blk(sblk, None, vec!["cold"], st5);
    let svr = xa_air_h2l_emit_fresh("val", "call.rt", vec![vec![sym("imm-sym"), "rt_b_at"], x_op, i_op], st6);
    let st7 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, vec![head(svr)], src), tail(svr));
    xa_air_h2l_open_blk(jblk, vec![vec![dst, "val", None]], None, st7)
}

/// Emit the tag-5 and header-subtag `sub` checks on `x-op`, branching to `fail-blk` on a mismatch; returns the state
/// positioned in the block where both checks passed.
pub fn xa_air_h2l_emit_subtag_guard(x_op: Val, sub: Val, fail_blk: Val, src: Val, st: Val) -> Val {
    let wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", vec![x_op], st);
    let tgr = xa_air_h2l_emit_fresh(
        "i64",
        "l.and",
        vec![vec![sym("var"), head(wr)], vec![sym("imm-i"), 7]],
        tail(wr)
    );
    let i5r = xa_air_h2l_emit_fresh(
        "b1",
        "l.eq",
        vec![vec![sym("var"), head(tgr)], vec![sym("imm-i"), 5]],
        tail(tgr)
    );
    let brh = xa_air_h2l_fresh_blk(tail(i5r));
    let st1 = {
        let __th_1 = tail(brh);
        let __th_2 = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(i5r), head(brh), None, fail_blk, None, src), __th_1);
        xa_air_h2l_open_blk(head(brh), None, None, __th_2)
    };
    let hdrr = xa_air_h2l_emit_fresh(
        "i64",
        "l.load",
        vec![vec![sym("imm-type"), "i64"], x_op, vec![sym("imm-i"), -5]],
        st1
    );
    let subr = xa_air_h2l_emit_fresh(
        "i64",
        "l.and",
        vec![vec![sym("var"), head(hdrr)], vec![sym("imm-i"), 248]],
        tail(hdrr)
    );
    let isr = xa_air_h2l_emit_fresh(
        "b1",
        "l.eq",
        vec![vec![sym("var"), head(subr)], vec![sym("imm-i"), sub]],
        tail(subr)
    );
    let brl = xa_air_h2l_fresh_blk(tail(isr));
    let __th_1 = tail(brl);
    let __th_2 = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(isr), head(brl), None, fail_blk, None, src), __th_1);
    xa_air_h2l_open_blk(head(brl), None, None, __th_2)
}

/// Emit the fixnum-tag check on `i-op`, branching to `fail-blk` otherwise; returns the state positioned in the block
/// where it passed.
pub fn xa_air_h2l_emit_fix_guard(i_op: Val, fail_blk: Val, src: Val, st: Val) -> Val {
    let wir = xa_air_h2l_emit_fresh("i64", "l.val.bits", vec![i_op], st);
    let itr = xa_air_h2l_emit_fresh(
        "i64",
        "l.and",
        vec![vec![sym("var"), head(wir)], vec![sym("imm-i"), 7]],
        tail(wir)
    );
    let ifr = xa_air_h2l_emit_fresh(
        "b1",
        "l.eq",
        vec![vec![sym("var"), head(itr)], vec![sym("imm-i"), 0]],
        tail(itr)
    );
    let bri = xa_air_h2l_fresh_blk(tail(ifr));
    let __th_1 = tail(bri);
    let __th_2 = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(ifr), head(bri), None, fail_blk, None, src), __th_1);
    xa_air_h2l_open_blk(head(bri), None, None, __th_2)
}

/// Continue in a fresh block after a successful runtime guard, or branch to the shared fallback.
pub fn xa_air_h2l_guard(cmp: Val, args: Val, fail: Val, src: Val, st: Val) -> Val {
    let test = xa_air_h2l_emit_fresh("b1", cmp, args, st);
    let next = xa_air_h2l_fresh_blk(tail(test));
    let __th_1 = tail(next);
    let __th_2 = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(test), head(next), None, fail, None, src), __th_1);
    xa_air_h2l_open_blk(head(next), None, None, __th_2)
}

/// Guard an inline FFI base pointer (and optional byte offset) as fixnums with `wp > 0` (and `wp + wo > 0`),
/// branching to `fail` on any edge case and returning `(cons ptr-var st)` in the open fast block.
// local
fn xa_air_h2l_emit_ffi_ptr_guard(p_op: Val, off_op: Val, kp: Val, koff: Val, fail: Val, src: Val, st: Val) -> Val {
    let s0 = (if al_truthy(&(kp)) { st } else { xa_air_h2l_emit_fix_guard(p_op, fail, src, st) });
    let wpr = xa_air_h2l_emit_fresh("i64", "l.val.bits", vec![p_op], s0);
    let s1 = xa_air_h2l_guard("l.gt", vec![vec![sym("var"), head(wpr)], vec![sym("imm-i"), 0]], fail, src, tail(wpr));
    if off_op.is_none() {
        let sr = xa_air_h2l_emit_fresh("i64", "l.shr", vec![vec![sym("var"), head(wpr)], vec![sym("imm-i"), 3]], s1);
        xa_air_h2l_emit_fresh_attrs(
            "ptr",
            "l.i64.to.ptr",
            vec![vec![sym("var"), head(sr)]],
            vec![vec!["cap", "ffi"]],
            tail(sr)
        )
    } else {
        let s2 = (if al_truthy(&(koff)) { s1 } else { xa_air_h2l_emit_fix_guard(off_op, fail, src, s1) });
        let wor = xa_air_h2l_emit_fresh("i64", "l.val.bits", vec![off_op], s2);
        let sumr = xa_air_h2l_emit_fresh(
            "i64",
            "l.add",
            vec![vec![sym("var"), head(wpr)], vec![sym("var"), head(wor)]],
            tail(wor)
        );
        let s3 = xa_air_h2l_guard("l.gt", vec![vec![sym("var"), head(sumr)], vec![sym("imm-i"), 0]], fail, src, tail(sumr));
        let sr = xa_air_h2l_emit_fresh("i64", "l.shr", vec![vec![sym("var"), head(sumr)], vec![sym("imm-i"), 3]], s3);
        xa_air_h2l_emit_fresh_attrs(
            "ptr",
            "l.i64.to.ptr",
            vec![vec![sym("var"), head(sr)]],
            vec![vec!["cap", "ffi"]],
            tail(sr)
        )
    }
}

/// Guard inline FFI base pointer and byte offset as fixnums with `wp > 0` and `wp + wo > 0`, returning
/// `(list base-ptr off-i64 st)` in the open fast block so LICM hoists `base-ptr` and `l.loadx`/`l.storex` fold constants.
// local
fn xa_air_h2l_emit_ffi_base_off(p_op: Val, off_op: Val, kp: Val, koff: Val, fail: Val, src: Val, st: Val) -> Val {
    let s0 = (if al_truthy(&(kp)) { st } else { xa_air_h2l_emit_fix_guard(p_op, fail, src, st) });
    let wpr = xa_air_h2l_emit_fresh("i64", "l.val.bits", vec![p_op], s0);
    let s1 = xa_air_h2l_guard("l.gt", vec![vec![sym("var"), head(wpr)], vec![sym("imm-i"), 0]], fail, src, tail(wpr));
    let s2 = (if al_truthy(&(koff)) { s1 } else { xa_air_h2l_emit_fix_guard(off_op, fail, src, s1) });
    let wor = xa_air_h2l_emit_fresh("i64", "l.val.bits", vec![off_op], s2);
    let sumr = xa_air_h2l_emit_fresh(
        "i64",
        "l.add",
        vec![vec![sym("var"), head(wpr)], vec![sym("var"), head(wor)]],
        tail(wor)
    );
    let s3 = xa_air_h2l_guard("l.gt", vec![vec![sym("var"), head(sumr)], vec![sym("imm-i"), 0]], fail, src, tail(sumr));
    let br = xa_air_h2l_emit_fresh("i64", "l.shr", vec![vec![sym("var"), head(wpr)], vec![sym("imm-i"), 3]], s3);
    let pr = xa_air_h2l_emit_fresh_attrs(
        "ptr",
        "l.i64.to.ptr",
        vec![vec![sym("var"), head(br)]],
        vec![vec!["cap", "ffi"]],
        tail(br)
    );
    let or1 = xa_air_h2l_emit_fresh(
        "i64",
        "l.sar",
        vec![vec![sym("var"), head(wor)], vec![sym("imm-i"), 3]],
        tail(pr)
    );
    vec![head(pr), head(or1), tail(or1)]
}

/// True for an `ffi-read-f64` / `ffi-read-f32` call lowered inline to an unboxed `f64` join.
pub fn xa_air_h2l_ffi_f64_read_p(cname: Val, args: Val, valtbl: Val) -> Val {
    (
        ((cname == "rt_ffi_read_f64") || (cname == "rt_ffi_read_f32")) &&
        (
            (xa_list_len(args) == 3) &&
            (
                (xa_air_v_op_type(nth(1, args), valtbl) == "val") &&
                (xa_air_v_op_type(nth(2, args), valtbl) == "val")
            )
        )
    )
}

/// True for an `ffi-write-f64` / `ffi-write-f32` call lowered inline as an unboxed `f64` consumer.
pub fn xa_air_h2l_ffi_f64_write_p(cname: Val, args: Val, valtbl: Val) -> Val {
    (
        ((cname == "rt_ffi_write_f64") || (cname == "rt_ffi_write_f32")) &&
        (
            (xa_list_len(args) == 4) &&
            (
                (xa_air_v_op_type(nth(1, args), valtbl) == "val") &&
                (
                    (xa_air_v_op_type(nth(2, args), valtbl) == "val") &&
                    (xa_air_v_op_type(nth(3, args), valtbl) == "val")
                )
            )
        )
    )
}

/// True for an `ffi-f64-dot-ptr` call lowered through `rt_ffi_f64_dot_ptr_u` to an unboxed `f64`.
pub fn xa_air_h2l_ffi_f64_dot_p(cname: Val, args: Val, dst: Val, valtbl: Val) -> Val {
    (
        (!dst.is_none()) &&
        (
            (cname == "rt_ffi_f64_dot_ptr") &&
            (
                (xa_list_len(args) == 4) &&
                (
                    (xa_air_v_op_type(nth(1, args), valtbl) == "val") &&
                    (
                        (xa_air_v_op_type(nth(2, args), valtbl) == "val") &&
                        (xa_air_v_op_type(nth(3, args), valtbl) == "val")
                    )
                )
            )
        )
    )
}

/// Lower `(ffi-read-f64 p off)` / `(ffi-read-f32 p off)` inline with canonical sandbox/address guards into an
/// unboxed `f64` join (`cvtss2sd`/`fcvt` widens f32), eliding heap boxing for f64 consumers.
// local
fn xa_air_h2l_emit_ffi_f64_read(f32_p: Val, args: Val, orig_args: Val, valtbl: Val, blocks: Val, kmap: Val, dst: Val, facts: Val, attrs: Val, st0: Val) -> Val {
    let src = xa_air_h2l_st_src(st0);
    let slow = xa_air_h2l_fresh_blk(st0);
    let fail = head(slow);
    let join = xa_air_h2l_fresh_blk(tail(slow));
    let sbm = xa_air_h2l_emit_fresh(
        "i64",
        "l.tc.load",
        vec![vec![sym("imm-type"), "i64"], vec![sym("imm-sym"), "sandbox"]],
        tail(join)
    );
    let sbc = xa_air_h2l_emit_fresh(
        "b1",
        "l.eq",
        vec![vec![sym("var"), head(sbm)], vec![sym("imm-i"), 2]],
        tail(sbm)
    );
    let sbo = xa_air_h2l_fresh_blk(tail(sbc));
    let s0 = {
        let __th_1 = tail(sbo);
        let __th_2 = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(sbc), fail, None, head(sbo), None, src), __th_1);
        xa_air_h2l_open_blk(head(sbo), None, None, __th_2)
    };
    let kp = xa_air_h2l_arg_fix_p(1, None, orig_args, args, kmap, valtbl, blocks);
    let koff = xa_air_h2l_arg_fix_p(2, None, orig_args, args, kmap, valtbl, blocks);
    let bo = xa_air_h2l_emit_ffi_base_off(nth(1, args), nth(2, args), kp, koff, fail, src, s0);
    let mty = (if al_truthy(&(f32_p)) { "f32" } else { "f64" });
    let lr = xa_air_h2l_emit_fresh(
        mty,
        "l.loadx",
        vec![
            vec![sym("imm-type"), mty],
            vec![sym("var"), nth(0, bo)],
            vec![sym("var"), nth(1, bo)],
            vec![sym("imm-i"), 1],
            vec![sym("imm-i"), 0]
        ],
        nth(2, bo)
    );
    let fr = if al_truthy(&(f32_p)) {
        xa_air_h2l_emit_fresh("f64", "l.cvt.f64.f32", vec![vec![sym("var"), head(lr)]], tail(lr))
    } else {
        lr
    };
    let s1 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(head(join), vec![head(fr)], src), tail(fr));
    let s2 = xa_air_h2l_open_blk(fail, None, vec!["cold"], s1);
    let cattrs = (if attrs.is_none() { vec![vec!["cap", "ffi"]] } else { attrs });
    let cv = xa_air_h2l_emit_fresh_attrs("val", "call.rt", args, cattrs, s2);
    let uv = xa_air_h2l_emit_fresh(
        "f64",
        "call.rt",
        vec![vec![sym("imm-sym"), "rt_f64_unbox"], vec![sym("var"), head(cv)]],
        tail(cv)
    );
    let s3 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(head(join), vec![head(uv)], src), tail(uv));
    let fvr = xa_air_h2l_fresh_val(s3);
    let s4 = xa_air_h2l_open_blk(head(join), vec![vec![head(fvr), "f64", None]], None, tail(fvr));
    tail(xa_air_h2l_box_f64_to(head(fvr), dst, facts, None, s4))
}

/// Lower `(ffi-write-f64 p off v)` / `(ffi-write-f32 p off v)` inline, reading unboxed `f64` directly from
/// `f64-unbox-map` (re-boxing only on the cold fallback for sandbox/OOB/BigInt/non-f64 values).
// local
fn xa_air_h2l_emit_ffi_f64_write(f32_p: Val, args: Val, orig_args: Val, valtbl: Val, blocks: Val, kmap: Val, dst: Val, attrs: Val, st0: Val) -> Val {
    let x_op = nth(3, args);
    let uv_x = xa_air_h2l_lookup_unboxed_f64(x_op, st0);
    let src = xa_air_h2l_st_src(st0);
    let slow = xa_air_h2l_fresh_blk(st0);
    let fail = head(slow);
    let join = xa_air_h2l_fresh_blk(tail(slow));
    let sbm = xa_air_h2l_emit_fresh(
        "i64",
        "l.tc.load",
        vec![vec![sym("imm-type"), "i64"], vec![sym("imm-sym"), "sandbox"]],
        tail(join)
    );
    let sbc = xa_air_h2l_emit_fresh(
        "b1",
        "l.eq",
        vec![vec![sym("var"), head(sbm)], vec![sym("imm-i"), 2]],
        tail(sbm)
    );
    let sbo = xa_air_h2l_fresh_blk(tail(sbc));
    let s0 = {
        let __th_1 = tail(sbo);
        let __th_2 = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(sbc), fail, None, head(sbo), None, src), __th_1);
        xa_air_h2l_open_blk(head(sbo), None, None, __th_2)
    };
    let kp = xa_air_h2l_arg_fix_p(1, None, orig_args, args, kmap, valtbl, blocks);
    let koff = xa_air_h2l_arg_fix_p(2, None, orig_args, args, kmap, valtbl, blocks);
    let bo = xa_air_h2l_emit_ffi_base_off(nth(1, args), nth(2, args), kp, koff, fail, src, s0);
    let kx = if (!uv_x.is_none()) {
        true
    } else {
        xa_air_h2l_arg_kind_p(3, None, orig_args, args, kmap, "f64")
    };
    let fr = xa_air_h2l_unbox_f64_chk(x_op, kx, fail, src, nth(2, bo));
    let lane = if al_truthy(&(f32_p)) {
        xa_air_h2l_emit_fresh("f32", "l.cvt.f32.f64", vec![vec![sym("var"), head(fr)]], tail(fr))
    } else {
        fr
    };
    let mty = (if al_truthy(&(f32_p)) { "f32" } else { "f64" });
    let s1 = xa_air_h2l_emit_facts(
        None,
        "l.storex",
        vec![
            vec![sym("imm-type"), mty],
            vec![sym("var"), nth(0, bo)],
            vec![sym("var"), nth(1, bo)],
            vec![sym("imm-i"), 1],
            vec![sym("imm-i"), 0],
            vec![sym("var"), head(lane)]
        ],
        None,
        None,
        tail(lane)
    );
    let nr = xa_air_h2l_emit_fresh("val", "h.const", vec![vec![sym("imm-nil")]], s1);
    let s2 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(head(join), vec![head(nr)], src), tail(nr));
    let s3 = xa_air_h2l_open_blk(fail, None, vec!["cold"], s2);
    let cattrs = (if attrs.is_none() { vec![vec!["cap", "ffi"]] } else { attrs });
    let ret = if (!uv_x.is_none()) {
        {
            let bx = xa_air_h2l_box_f64_to(uv_x, None, None, None, s3);
            xa_air_h2l_emit_fresh_attrs(
                "val",
                "call.rt",
                vec![nth(0, args), nth(1, args), nth(2, args), vec![sym("var"), head(bx)]],
                cattrs,
                tail(bx)
            )
        }
    } else {
        xa_air_h2l_emit_fresh_attrs("val", "call.rt", args, cattrs, s3)
    };
    let s4 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(head(join), vec![head(ret)], src), tail(ret));
    xa_air_h2l_open_blk(head(join), vec![vec![dst, "val", None]], None, s4)
}

/// Lower `(ffi-f64-dot-ptr a b n)` through its zero-alloc raw-f64 entry `rt_ffi_f64_dot_ptr_u`.
// local
fn xa_air_h2l_emit_ffi_f64_dot(args: Val, dst: Val, facts: Val, attrs: Val, st: Val) -> Val {
    let cattrs = (if attrs.is_none() { vec![vec!["cap", "ffi"]] } else { attrs });
    let ur = xa_air_h2l_emit_fresh_attrs(
        "f64",
        "call.rt",
        cons(vec![sym("imm-sym"), "rt_ffi_f64_dot_ptr_u"], tail(args)),
        cattrs,
        st
    );
    tail(xa_air_h2l_box_f64_to(head(ur), dst, facts, None, tail(ur)))
}

/// Inline constant-length (`0 <= klen <= 64`) `ffi-memcpy` / `ffi-copy-at` into `l.memcpy` with canonical
/// `(tc.load sandbox == 2)` and address guards, falling back to the cold runtime routine on edge cases.
// local
fn xa_air_h2l_emit_ffi_copy(copy_at_p: Val, args: Val, orig_args: Val, klen: Val, valtbl: Val, blocks: Val, kmap: Val, dst: Val, attrs: Val, st0: Val) -> Val {
    let src = xa_air_h2l_st_src(st0);
    let slow = xa_air_h2l_fresh_blk(st0);
    let fail = head(slow);
    let join = xa_air_h2l_fresh_blk(tail(slow));
    let sbm = xa_air_h2l_emit_fresh(
        "i64",
        "l.tc.load",
        vec![vec![sym("imm-type"), "i64"], vec![sym("imm-sym"), "sandbox"]],
        tail(join)
    );
    let sbc = xa_air_h2l_emit_fresh(
        "b1",
        "l.eq",
        vec![vec![sym("var"), head(sbm)], vec![sym("imm-i"), 2]],
        tail(sbm)
    );
    let sbo = xa_air_h2l_fresh_blk(tail(sbc));
    let s0 = {
        let __th_1 = tail(sbo);
        let __th_2 = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(sbc), fail, None, head(sbo), None, src), __th_1);
        xa_air_h2l_open_blk(head(sbo), None, None, __th_2)
    };
    let kd = xa_air_h2l_arg_fix_p(1, None, orig_args, args, kmap, valtbl, blocks);
    let kdo = if al_truthy(&(copy_at_p)) {
        xa_air_h2l_arg_fix_p(2, None, orig_args, args, kmap, valtbl, blocks)
    } else {
        None
    };
    let ks = xa_air_h2l_arg_fix_p((if al_truthy(&(copy_at_p)) { 3 } else { 2 }), None, orig_args, args, kmap, valtbl, blocks);
    let kso = if al_truthy(&(copy_at_p)) {
        xa_air_h2l_arg_fix_p(4, None, orig_args, args, kmap, valtbl, blocks)
    } else {
        None
    };
    let dr = xa_air_h2l_emit_ffi_ptr_guard(nth(1, args), (if al_truthy(&(copy_at_p)) { nth(2, args) } else { None }), kd, kdo, fail, src, s0);
    let sr = xa_air_h2l_emit_ffi_ptr_guard(nth((if al_truthy(&(copy_at_p)) { 3 } else { 2 }), args), (if al_truthy(&(copy_at_p)) { nth(4, args) } else { None }), ks, kso, fail, src, tail(dr));
    let s1 = if (klen > 0) {
        xa_air_h2l_emit_facts(
            None,
            "l.memcpy",
            vec![vec![sym("var"), head(dr)], vec![sym("var"), head(sr)], vec![sym("imm-i"), klen]],
            None,
            None,
            tail(sr)
        )
    } else {
        tail(sr)
    };
    let res = xa_air_h2l_emit_fresh("val", "h.const", vec![vec![sym("imm-i"), klen]], s1);
    let s2 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(head(join), vec![head(res)], src), tail(res));
    let s3 = xa_air_h2l_open_blk(fail, None, vec!["cold"], s2);
    let ret = xa_air_h2l_emit_fresh_attrs(
        "val",
        "call.rt",
        args,
        (if attrs.is_none() { vec![vec!["cap", "ffi"]] } else { attrs }),
        s3
    );
    let s4 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(head(join), vec![head(ret)], src), tail(ret));
    xa_air_h2l_open_blk(head(join), vec![vec![dst, "val", None]], None, s4)
}

/// Inline certified affine `strbuf-push-byte!` updates for writable builders with spare capacity (the nursery or
/// current arena, or old space outside arenas: `xa-air-h2l-word-owner-guard`, the test the runtime appends apply).
/// Frozen, full, sandboxed, and ill-typed calls branch to the cold `rt_fbip_strbuf_push_byte` slow path. The byte's
/// fixnum check (skipped when `kf` proves it) comes first and the builder's tag and subtag guards are skipped when
/// `ksb` proves it a builder, so the sandbox check heads the checks the writable-flag pass (xa-air-opt-pwf-fn) elides.
// local
fn xa_air_h2l_emit_strbuf_push_byte(args: Val, kf: Val, ksb: Val, dst: Val, st: Val) -> Val {
    let sb_op = nth(1, args);
    let b_op = nth(2, args);
    let src = xa_air_h2l_st_src(st);
    let slow = xa_air_h2l_fresh_blk(st);
    let fail = head(slow);
    let join = xa_air_h2l_fresh_blk(tail(slow));
    let sf = if al_truthy(&(kf)) {
        tail(join)
    } else {
        xa_air_h2l_emit_fix_guard(b_op, fail, src, tail(join))
    };
    let sbm = xa_air_h2l_emit_fresh(
        "i64",
        "l.tc.load",
        vec![vec![sym("imm-type"), "i64"], vec![sym("imm-sym"), "sandbox"]],
        sf
    );
    let s0 = xa_air_h2l_guard("l.ne", vec![vec![sym("var"), head(sbm)], vec![sym("imm-i"), 2]], fail, src, tail(sbm));
    let s2 = (if al_truthy(&(ksb)) { s0 } else { xa_air_h2l_emit_subtag_guard(sb_op, 208, fail, src, s0) });
    let s3 = xa_air_h2l_word_owner_guard(sb_op, fail, src, s2);
    let nr = xa_air_h2l_emit_fresh(
        "i64",
        "l.load",
        vec![vec![sym("imm-type"), "i64"], sb_op, vec![sym("imm-i"), 3]],
        s3
    );
    let capr = xa_air_h2l_emit_fresh(
        "i64",
        "l.load",
        vec![vec![sym("imm-type"), "i64"], sb_op, vec![sym("imm-i"), 11]],
        tail(nr)
    );
    let s4 = xa_air_h2l_guard("l.ult", vec![vec![sym("var"), head(nr)], vec![sym("var"), head(capr)]], fail, src, tail(capr));
    let bw = xa_air_h2l_emit_fresh("i64", "l.val.bits", vec![b_op], s4);
    let raw = xa_air_h2l_emit_fresh(
        "i64",
        "l.sar",
        vec![vec![sym("var"), head(bw)], vec![sym("imm-i"), 3]],
        tail(bw)
    );
    let b8 = xa_air_h2l_emit_fresh(
        "i8",
        "l.trunc",
        vec![vec![sym("imm-type"), "i8"], vec![sym("var"), head(raw)]],
        tail(raw)
    );
    let s5 = xa_air_h2l_emit_facts(
        None,
        "l.storex",
        vec![
            vec![sym("imm-type"), "i8"],
            sb_op,
            vec![sym("var"), head(nr)],
            vec![sym("imm-i"), 1],
            vec![sym("imm-i"), 19],
            vec![sym("var"), head(b8)]
        ],
        None,
        None,
        tail(b8)
    );
    let n1 = xa_air_h2l_emit_fresh("i64", "l.add", vec![vec![sym("var"), head(nr)], vec![sym("imm-i"), 1]], s5);
    let s6 = xa_air_h2l_emit_facts(
        None,
        "l.store",
        vec![vec![sym("imm-type"), "i64"], sb_op, vec![sym("imm-i"), 3], vec![sym("var"), head(n1)]],
        None,
        None,
        tail(n1)
    );
    let s7 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(head(join), vec![xa_air_v_op_arg1(sb_op)], src), s6);
    let s8 = xa_air_h2l_open_blk(fail, None, vec!["cold"], s7);
    let ret = xa_air_h2l_emit_fresh("val", "call.rt", args, s8);
    let s9 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(head(join), vec![head(ret)], src), tail(ret));
    xa_air_h2l_open_blk(head(join), vec![vec![dst, "val", None]], None, s9)
}

/// Lower a length read whose exact value a dominating fact proved (a `len == N` guard edge, or an
/// `h.vec.new` of `N` elements) as that fixnum constant: no header load at all. Alien vectors never change
/// length, so the fact holds for every later read of the same value.
pub fn xa_air_h2l_emit_const_len(nlen: Val, dst: Val, st: Val) -> Val {
    xa_air_h2l_emit_dst(dst, "val", "h.const", vec![vec![sym("imm-i"), nlen]], None, st)
}

/// Lower the length of a typed vector or map (`rt_b_len` on a known one, `rt_b_i64_vec_len`, `rt_b_f64_vec_len`) inline
/// as the element count at +3, the runtime's own formula. Unless `known`, the tag-5/subtag-`sub` check comes first and a
/// mismatch calls `rtn` (cold) for its result or error.
pub fn xa_air_h2l_emit_tvec_len(x_op: Val, sub: Val, known: Val, rtn: Val, dst: Val, st: Val) -> Val {
    if al_truthy(&(known)) {
        let lr = xa_air_h2l_emit_fresh(
            "i64",
            "l.load",
            vec![vec![sym("imm-type"), "i64"], x_op, vec![sym("imm-i"), 3]],
            st
        );
        let shr = xa_air_h2l_emit_fresh(
            "i64",
            "l.shl",
            vec![vec![sym("var"), head(lr)], vec![sym("imm-i"), 3]],
            tail(lr)
        );
        xa_air_h2l_emit_dst(
            dst,
            "val",
            "l.fix.word",
            vec![vec![sym("var"), head(shr)]],
            vec![vec!["tag0", true]],
            tail(shr)
        )
    } else {
        let src = xa_air_h2l_st_src(st);
        let brs = xa_air_h2l_fresh_blk(st);
        let sblk = head(brs);
        let brj = xa_air_h2l_fresh_blk(tail(brs));
        let jblk = head(brj);
        let st1 = xa_air_h2l_emit_subtag_guard(x_op, sub, sblk, src, tail(brj));
        let lr = xa_air_h2l_emit_fresh(
            "i64",
            "l.load",
            vec![vec![sym("imm-type"), "i64"], x_op, vec![sym("imm-i"), 3]],
            st1
        );
        let shr = xa_air_h2l_emit_fresh(
            "i64",
            "l.shl",
            vec![vec![sym("var"), head(lr)], vec![sym("imm-i"), 3]],
            tail(lr)
        );
        let fwr = xa_air_h2l_emit_fresh_attrs(
            "val",
            "l.fix.word",
            vec![vec![sym("var"), head(shr)]],
            vec![vec!["tag0", true]],
            tail(shr)
        );
        let st2 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, vec![head(fwr)], src), tail(fwr));
        let st3 = xa_air_h2l_open_blk(sblk, None, vec!["cold"], st2);
        let svr = xa_air_h2l_emit_fresh("val", "call.rt", vec![vec![sym("imm-sym"), rtn], x_op], st3);
        let st4 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, vec![head(svr)], src), tail(svr));
        xa_air_h2l_open_blk(jblk, vec![vec![dst, "val", None]], None, st4)
    }
}

/// True when argument `j` of an instruction is known to have `kind`: its `kJ` attribute value `ak`, or the kind map
/// entry of the operand before or after substitution.
pub fn xa_air_h2l_arg_kind_p(j: Val, ak: Val, orig_args: Val, args: Val, kmap: Val, kind: Val) -> Val {
    if (ak == kind) {
        true
    } else {
        al_or(
            if (j < xa_list_len(orig_args)) {
                xa_air_h2l_op_is_kind_p(nth(j, orig_args), kmap, kind)
            } else {
                None
            },
            || (if (j < xa_list_len(args)) { xa_air_h2l_op_is_kind_p(nth(j, args), kmap, kind) } else { None })
        )
    }
}

/// Header subtag of a typed vector or map kind whose length `rt_b_len` reads at +3, else nil.
pub fn xa_air_h2l_tlen_subtag(k: Val) -> Val {
    if (k == "i64-vec") {
        136
    } else if (k == "f64-vec") {
        56
    } else if (k == "f32-vec") {
        88
    } else if (k == "i32-vec") {
        184
    } else if (k == "u8-vec") {
        248
    } else if (k == "map") {
        168
    } else {
        None
    }
}

/// Proven typed vector or map kind (`xa-air-h2l-tlen-subtag`) of argument `j`, else nil.
pub fn xa_air_h2l_arg_tlen_kind(j: Val, ak: Val, orig_args: Val, args: Val, kmap: Val) -> Val {
    let oa = (if (j < xa_list_len(orig_args)) { nth(j, orig_args) } else { None });
    let a = (if (j < xa_list_len(args)) { nth(j, args) } else { None });
    let ko = if ((!oa.is_none()) && al_eq(xa_air_v_op_tag(oa), sym("var"))) {
        xa_sb_get_val(xa_air_v_op_arg1(oa), kmap)
    } else {
        None
    };
    let ka = if ((!a.is_none()) && al_eq(xa_air_v_op_tag(a), sym("var"))) {
        xa_sb_get_val(xa_air_v_op_arg1(a), kmap)
    } else {
        None
    };
    if (!xa_air_h2l_tlen_subtag(ak).is_none()) {
        ak
    } else if (!xa_air_h2l_tlen_subtag(ko).is_none()) {
        ko
    } else if (!xa_air_h2l_tlen_subtag(ka).is_none()) {
        ka
    } else {
        None
    }
}

/// Lower `(nth k lst)` for a constant 0 <= k <= 3 inline: k pair-guarded cdr steps then a pair-guarded car, any
/// non-pair yielding nil, exactly rt_b_nth's walk for a non-negative fixnum index; no allocation or call.
pub fn xa_air_h2l_emit_nth(k: Val, lst_op: Val, dst: Val, st: Val) -> Val {
    let src = xa_air_h2l_st_src(st);
    let brn = xa_air_h2l_fresh_blk(st);
    let nblk = head(brn);
    let brj = xa_air_h2l_fresh_blk(tail(brn));
    let jblk = head(brj);
    let r = xa_air_h2l_nth_steps(k, lst_op, nblk, src, tail(brj));
    let lr = xa_air_h2l_emit_fresh(
        "val",
        "l.load",
        vec![vec![sym("imm-type"), "val"], head(r), vec![sym("imm-i"), 7]],
        tail(r)
    );
    let st1 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, vec![head(lr)], src), tail(lr));
    let st2 = xa_air_h2l_open_blk(nblk, None, None, st1);
    let rnr = xa_air_h2l_emit_fresh("val", "h.const", vec![vec![sym("imm-nil")]], st2);
    let __th_1 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, vec![head(rnr)], src), tail(rnr));
    xa_air_h2l_open_blk(jblk, vec![vec![dst, "val", None]], None, __th_1)
}

/// Emit the pair guard on `cur-op` (a non-pair jumps to `nblk`) and, while `k` > 0, a cdr step; returns the operand
/// known to be a pair, with the state positioned after its guard.
pub fn xa_air_h2l_nth_steps(k: Val, cur_op: Val, nblk: Val, src: Val, st: Val) -> Val {
    let wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", vec![cur_op], st);
    let tgr = xa_air_h2l_emit_fresh(
        "i64",
        "l.and",
        vec![vec![sym("var"), head(wr)], vec![sym("imm-i"), 7]],
        tail(wr)
    );
    let ipr = xa_air_h2l_emit_fresh(
        "b1",
        "l.eq",
        vec![vec![sym("var"), head(tgr)], vec![sym("imm-i"), 1]],
        tail(tgr)
    );
    let brp = xa_air_h2l_fresh_blk(tail(ipr));
    let st1 = {
        let __th_1 = tail(brp);
        let __th_2 = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(ipr), head(brp), None, nblk, None, src), __th_1);
        xa_air_h2l_open_blk(head(brp), None, None, __th_2)
    };
    if (k == 0) {
        cons(cur_op, st1)
    } else {
        let dr = xa_air_h2l_emit_fresh(
            "val",
            "l.load",
            vec![vec![sym("imm-type"), "val"], cur_op, vec![sym("imm-i"), 15]],
            st1
        );
        xa_air_h2l_nth_steps(al_wrap((k - 1)), vec![sym("var"), head(dr)], nblk, src, tail(dr))
    }
}

/// Inline vec.new / vec.len / vec.ref / str.len / str.byte
/// Emit sequential `l.store` instructions writing vector element operands at byte offsets `16 + 8*i`.
pub fn xa_air_h2l_store_vec_elems(p: Val, elems: Val, idx: Val, st: Val) -> Val {
    if elems.is_none() {
        st
    } else {
        let st1 = xa_air_h2l_emit(
            None,
            "l.store",
            vec![
                vec![sym("imm-type"), "val"],
                vec![sym("var"), p],
                vec![sym("imm-i"), al_wrap((16 + al_wrap((idx * 8))))],
                head(elems)
            ],
            None,
            st
        );
        xa_air_h2l_store_vec_elems(p, tail(elems), al_wrap((idx + 1)), st1)
    }
}

/// Lower small `h.vec.new` (<= 12 elems) inline via `l.alloc` (subtag 104), length store at offset 8,
/// element stores, and tag 5.
pub fn xa_air_h2l_emit_vec_new(args: Val, dst: Val, facts: Val, attrs: Val, st: Val) -> Val {
    let n = xa_list_len(args);
    let totb = al_wrap((16 + al_wrap((n * 8))));
    let hdr = al_wrap((al_wrap((totb * 256)) + 104));
    let pr = xa_air_h2l_emit_fresh("ptr", "l.alloc", vec![vec![sym("imm-i"), totb], vec![sym("imm-i"), hdr]], st);
    let p = head(pr);
    let __th_1 = xa_air_h2l_emit(
        None,
        "l.store",
        vec![
            vec![sym("imm-type"), "i64"],
            vec![sym("var"), p],
            vec![sym("imm-i"), 8],
            vec![sym("imm-i"), n]
        ],
        None,
        tail(pr)
    );
    let __th_2 = xa_air_h2l_store_vec_elems(p, args, 0, __th_1);
    xa_air_h2l_emit_facts(
        vec![vec![dst, "val"]],
        "l.tag",
        vec![vec![sym("var"), p], vec![sym("imm-i"), 5]],
        facts,
        attrs,
        __th_2
    )
}

/// Lower `rt_b_numberp` inline as `(tag == 0 || tag == 6)` (fixnum or bigint, excluding f64) into a
/// boolean `val` via `l.select` so AIR-L jump-threading eliminates the select in branch positions.
pub fn xa_air_h2l_emit_numberp(x_op: Val, dst: Val, st: Val) -> Val {
    let src = xa_air_h2l_st_src(st);
    let wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", vec![x_op], st);
    let tr = xa_air_h2l_emit_fresh(
        "i64",
        "l.and",
        vec![vec![sym("var"), head(wr)], vec![sym("imm-i"), 7]],
        tail(wr)
    );
    let tg = head(tr);
    let f0r = xa_air_h2l_emit_fresh("b1", "l.eq", vec![vec![sym("var"), tg], vec![sym("imm-i"), 0]], tail(tr));
    let is0 = head(f0r);
    let br6 = xa_air_h2l_fresh_blk(tail(f0r));
    let b6 = head(br6);
    let brj = xa_air_h2l_fresh_blk(tail(br6));
    let jblk = head(brj);
    let st1 = xa_air_h2l_close_blk(xa_air_h2l_br_term(is0, jblk, vec![is0], b6, None, src), tail(brj));
    let st2 = xa_air_h2l_open_blk(b6, None, None, st1);
    let f6r = xa_air_h2l_emit_fresh("b1", "l.eq", vec![vec![sym("var"), tg], vec![sym("imm-i"), 6]], st2);
    let st3 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, vec![head(f6r)], src), tail(f6r));
    let vr = xa_air_h2l_fresh_val(st3);
    let rv = head(vr);
    let st4 = xa_air_h2l_open_blk(jblk, vec![vec![rv, "b1", None]], None, tail(vr));
    let tvr = xa_air_h2l_emit_fresh("val", "h.const", vec![vec![sym("imm-t")]], st4);
    let nvr = xa_air_h2l_emit_fresh("val", "h.const", vec![vec![sym("imm-nil")]], tail(tvr));
    xa_air_h2l_emit_dst(
        dst,
        "val",
        "l.select",
        vec![vec![sym("var"), rv], vec![sym("var"), head(tvr)], vec![sym("var"), head(nvr)]],
        None,
        tail(nvr)
    )
}

/// Lower `h.vec.len` inline for known `h.vec.new` (direct load), known `vec` (subtag 104 vs raw-struct
/// 120/152 with zero runtime fallback), or general values falling back to `rt_b_vec_len`. A raw struct's length is its
/// header size minus 8 (a multiple of 8, so already the tagged fixnum), but only the backend's `and -8` of an untagged
/// `l.fix.word` shows that to the MIR verifier (no `tag0`): kept in a callee-saved GC root across a call, a
/// `tag0`-trusted size fails R1 there (a newtype over a vector reaches these paths).
pub fn xa_air_h2l_emit_vec_len(v_op: Val, dst: Val, known_vec_new: Val, known_vec: Val, st: Val) -> Val {
    if al_truthy(&(known_vec_new)) {
        let lr = xa_air_h2l_emit_fresh(
            "i64",
            "l.load",
            vec![vec![sym("imm-type"), "i64"], v_op, vec![sym("imm-i"), 3]],
            st
        );
        let shr = xa_air_h2l_emit_fresh(
            "i64",
            "l.shl",
            vec![vec![sym("var"), head(lr)], vec![sym("imm-i"), 3]],
            tail(lr)
        );
        xa_air_h2l_emit_dst(
            dst,
            "val",
            "l.fix.word",
            vec![vec![sym("var"), head(shr)]],
            vec![vec!["tag0", true]],
            tail(shr)
        )
    } else if al_truthy(&(known_vec)) {
        let src = xa_air_h2l_st_src(st);
        let hr = xa_air_h2l_vs_hdr(v_op, st);
        let isr = xa_air_h2l_emit_fresh(
            "b1",
            "l.eq",
            vec![vec![sym("var"), head(hr)], vec![sym("imm-i"), 104]],
            tail(hr)
        );
        let brf = xa_air_h2l_fresh_blk(tail(isr));
        let fblk = head(brf);
        let brrb = xa_air_h2l_fresh_blk(tail(brf));
        let rblk = head(brrb);
        let brj = xa_air_h2l_fresh_blk(tail(brrb));
        let jblk = head(brj);
        let st1 = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(isr), fblk, None, rblk, None, src), tail(brj));
        let st2 = xa_air_h2l_open_blk(fblk, None, None, st1);
        let lr = xa_air_h2l_emit_fresh(
            "i64",
            "l.load",
            vec![vec![sym("imm-type"), "i64"], v_op, vec![sym("imm-i"), 3]],
            st2
        );
        let shr = xa_air_h2l_emit_fresh(
            "i64",
            "l.shl",
            vec![vec![sym("var"), head(lr)], vec![sym("imm-i"), 3]],
            tail(lr)
        );
        let fwr = xa_air_h2l_emit_fresh_attrs(
            "val",
            "l.fix.word",
            vec![vec![sym("var"), head(shr)]],
            vec![vec!["tag0", true]],
            tail(shr)
        );
        let st3 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, vec![head(fwr)], src), tail(fwr));
        let st4 = xa_air_h2l_open_blk(rblk, None, vec!["cold"], st3);
        let hdrr = xa_air_h2l_emit_fresh(
            "i64",
            "l.load",
            vec![vec![sym("imm-type"), "i64"], v_op, vec![sym("imm-i"), -5]],
            st4
        );
        let szr = xa_air_h2l_emit_fresh(
            "i64",
            "l.shr",
            vec![vec![sym("var"), head(hdrr)], vec![sym("imm-i"), 8]],
            tail(hdrr)
        );
        let sub8 = xa_air_h2l_emit_fresh(
            "i64",
            "l.sub",
            vec![vec![sym("var"), head(szr)], vec![sym("imm-i"), 8]],
            tail(szr)
        );
        let fwr0 = xa_air_h2l_emit_fresh("val", "l.fix.word", vec![vec![sym("var"), head(sub8)]], tail(sub8));
        let st5 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, vec![head(fwr0)], src), tail(fwr0));
        xa_air_h2l_open_blk(jblk, vec![vec![dst, "val", None]], None, st5)
    } else {
        let src = xa_air_h2l_st_src(st);
        let wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", vec![v_op], st);
        let tgr = xa_air_h2l_emit_fresh(
            "i64",
            "l.and",
            vec![vec![sym("var"), head(wr)], vec![sym("imm-i"), 7]],
            tail(wr)
        );
        let i5r = xa_air_h2l_emit_fresh(
            "b1",
            "l.eq",
            vec![vec![sym("var"), head(tgr)], vec![sym("imm-i"), 5]],
            tail(tgr)
        );
        let brh = xa_air_h2l_fresh_blk(tail(i5r));
        let hblk = head(brh);
        let brr = xa_air_h2l_fresh_blk(tail(brh));
        let rcblk = head(brr);
        let brr2 = xa_air_h2l_fresh_blk(tail(brr));
        let rc2blk = head(brr2);
        let brrb = xa_air_h2l_fresh_blk(tail(brr2));
        let rblk = head(brrb);
        let brf = xa_air_h2l_fresh_blk(tail(brrb));
        let fblk = head(brf);
        let brs = xa_air_h2l_fresh_blk(tail(brf));
        let sblk = head(brs);
        let brj = xa_air_h2l_fresh_blk(tail(brs));
        let jblk = head(brj);
        let st1 = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(i5r), hblk, None, sblk, None, src), tail(brj));
        let st2 = xa_air_h2l_open_blk(hblk, None, None, st1);
        let hdrr = xa_air_h2l_emit_fresh(
            "i64",
            "l.load",
            vec![vec![sym("imm-type"), "i64"], v_op, vec![sym("imm-i"), -5]],
            st2
        );
        let subr = xa_air_h2l_emit_fresh(
            "i64",
            "l.and",
            vec![vec![sym("var"), head(hdrr)], vec![sym("imm-i"), 248]],
            tail(hdrr)
        );
        let isr = xa_air_h2l_emit_fresh(
            "b1",
            "l.eq",
            vec![vec![sym("var"), head(subr)], vec![sym("imm-i"), 104]],
            tail(subr)
        );
        let st2a = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(isr), fblk, None, rcblk, None, src), tail(isr));
        let st2b = xa_air_h2l_open_blk(rcblk, None, None, st2a);
        let i120r = xa_air_h2l_emit_fresh(
            "b1",
            "l.eq",
            vec![vec![sym("var"), head(subr)], vec![sym("imm-i"), 120]],
            st2b
        );
        let st2b2 = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(i120r), rblk, None, rc2blk, None, src), tail(i120r));
        let st2b3 = xa_air_h2l_open_blk(rc2blk, None, None, st2b2);
        let i152r = xa_air_h2l_emit_fresh(
            "b1",
            "l.eq",
            vec![vec![sym("var"), head(subr)], vec![sym("imm-i"), 152]],
            st2b3
        );
        let st2c = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(i152r), rblk, None, sblk, None, src), tail(i152r));
        let st2d = xa_air_h2l_open_blk(rblk, None, None, st2c);
        let szr = xa_air_h2l_emit_fresh(
            "i64",
            "l.shr",
            vec![vec![sym("var"), head(hdrr)], vec![sym("imm-i"), 8]],
            st2d
        );
        let sub8 = xa_air_h2l_emit_fresh(
            "i64",
            "l.sub",
            vec![vec![sym("var"), head(szr)], vec![sym("imm-i"), 8]],
            tail(szr)
        );
        let fwr0 = xa_air_h2l_emit_fresh("val", "l.fix.word", vec![vec![sym("var"), head(sub8)]], tail(sub8));
        let st3 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, vec![head(fwr0)], src), tail(fwr0));
        let st4 = xa_air_h2l_open_blk(fblk, None, None, st3);
        let lr = xa_air_h2l_emit_fresh(
            "i64",
            "l.load",
            vec![vec![sym("imm-type"), "i64"], v_op, vec![sym("imm-i"), 3]],
            st4
        );
        let shr = xa_air_h2l_emit_fresh(
            "i64",
            "l.shl",
            vec![vec![sym("var"), head(lr)], vec![sym("imm-i"), 3]],
            tail(lr)
        );
        let fwr = xa_air_h2l_emit_fresh_attrs(
            "val",
            "l.fix.word",
            vec![vec![sym("var"), head(shr)]],
            vec![vec!["tag0", true]],
            tail(shr)
        );
        let st5 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, vec![head(fwr)], src), tail(fwr));
        let st6 = xa_air_h2l_open_blk(sblk, None, vec!["cold"], st5);
        let svr = xa_air_h2l_emit_fresh("val", "call.rt", vec![vec![sym("imm-sym"), "rt_b_vec_len"], v_op], st6);
        let st7 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, vec![head(svr)], src), tail(svr));
        xa_air_h2l_open_blk(jblk, vec![vec![dst, "val", None]], None, st7)
    }
}

/// Re-box an unboxed `i64` index operand as a tagged fixnum `val` for slow-path runtime calls, clamping
/// overflowing indices out of bounds.
pub fn xa_air_h2l_box_i64_idx(idx_op: Val, st: Val) -> Val {
    if al_eq(xa_air_v_op_tag(idx_op), sym("imm-i")) {
        let n = xa_air_v_op_arg1(idx_op);
        let sn = if (numberp(n) && (!f64p(n)) && al_truthy(&(xa_air_l_fixnum_fits(n)))) {
            n
        } else {
            1152921504606846975
        };
        let cr = xa_air_h2l_emit_fresh("val", "h.const", vec![vec![sym("imm-i"), sn]], st);
        cons(vec![sym("var"), head(cr)], tail(cr))
    } else {
        let shvr = xa_air_h2l_fresh_val(st);
        let ovvr = xa_air_h2l_fresh_val(tail(shvr));
        let st1 = xa_air_h2l_emit(
            vec![vec![head(shvr), "i64"], vec![head(ovvr), "b1"]],
            "l.mul.ovf",
            vec![idx_op, vec![sym("imm-i"), 8]],
            None,
            tail(ovvr)
        );
        let selr = xa_air_h2l_emit_fresh(
            "i64",
            "l.select",
            vec![
                vec![sym("var"), head(ovvr)],
                vec![sym("imm-i"), 9223372036854775800],
                vec![sym("var"), head(shvr)]
            ],
            st1
        );
        let fwr = xa_air_h2l_emit_fresh_attrs(
            "val",
            "l.fix.word",
            vec![vec![sym("var"), head(selr)]],
            vec![vec!["tag0", true]],
            tail(selr)
        );
        cons(vec![sym("var"), head(fwr)], tail(fwr))
    }
}

/// True when `idx-op` is a proven non-negative fixnum (constant `>= 0` or `(range lo hi)` fact with `lo >= 0`),
/// so any OOB `vec-ref` on plain subtag-104 `vec` is always a fatal `bounds` trap with zero `rt_b_vec_ref` call.
// local
fn xa_air_h2l_facts_nonneg_p(fs: Val) -> Val {
    if fs.is_none() {
        None
    } else if (pairp(head(fs)) &&
        (head(head(fs)).to_string() == "range") &&
        pairp(tail(head(fs))) &&
        numberp(nth(1, head(fs))) &&
        (!(f64p(nth(1, head(fs))))) &&
        (nth(1, head(fs)) >= 0)) {
        true
    } else {
        xa_air_h2l_facts_nonneg_p(tail(fs))
    }
}

/// If `v-op` is defined by `(h.const (data NAME))` referencing a static subtag-104 `vec` literal in `data-map`,
/// returns `(cons vlen all-fix-p)`, else nil.
// local
fn xa_air_h2l_const_vec_info(v_op: Val, valtbl: Val, blocks: Val, st: Val) -> Val {
    if (!(al_eq(xa_air_v_op_tag(v_op), sym("var")))) {
        None
    } else {
        let ve = xa_air_v_val_entry(xa_air_v_op_arg1(v_op), valtbl);
        if (ve.is_none() || (!((nth(5, ve)).to_string() == "h.const"))) {
            None
        } else {
            let ins = xa_air_v_inst_at(xa_air_blk_insts(al_vec_ref(blocks, nth(3, ve))), nth(4, ve));
            let args = xa_air_inst_args(ins);
            if (!(pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-data")))) {
                None
            } else {
                let dn = xa_air_v_op_arg1(head(args)).to_string();
                let dm = xa_air_h2l_st_dkmap(st);
                let vl = xa_sb_get_val(concat("$vl:", dn), dm);
                if vl.is_none() {
                    None
                } else {
                    cons(vl, (!((xa_sb_get_val(concat("$vf:", dn), dm)).is_none())))
                }
            }
        }
    }
}

/// True when `idx-op` is produced by `h.str.byte` (always a fixnum byte in `0..255`).
// local
fn xa_air_h2l_str_byte_idx_p(idx_op: Val, valtbl: Val) -> Val {
    if al_eq(xa_air_v_op_tag(idx_op), sym("var")) {
        {
            let ve = xa_air_v_val_entry(xa_air_v_op_arg1(idx_op), valtbl);
            ((!ve.is_none()) && ((nth(5, ve)).to_string() == "h.str.byte"))
        }
    } else {
        None
    }
}

/// True when `idx-op` carries a proven non-negative range fact, is produced by `h.str.byte`, or is a non-negative const.
// local
fn xa_air_h2l_idx_nonneg_p(idx_op: Val, const_k: Val, valtbl: Val) -> Val {
    if (!const_k.is_none()) {
        true
    } else {
        al_or(
            xa_air_h2l_str_byte_idx_p(idx_op, valtbl),
            || if al_eq(xa_air_v_op_tag(idx_op), sym("var")) {
                xa_air_h2l_facts_nonneg_p(xa_air_v_val_facts(xa_air_v_op_arg1(idx_op), valtbl))
            } else {
                None
            }
        )
    }
}

/// Lower `h.vec.ref` into inline tag/subtag/bounds checks and `l.load`/`l.loadx` (emitting a single `l.load`/`l.loadx`
/// with zero extra blocks when known plain subtag-104 vec + proven in-bounds index, skipping tag-5 checks when
/// `known-vec`, trapping `bounds` directly for proven non-negative OOB, and omitting cold `rt_b_vec_ref` when unreachable).
pub fn xa_air_h2l_emit_vec_ref(v_op: Val, idx_op: Val, is_i64_idx: Val, known_fix_idx: Val, nonneg_idx: Val, known_vec_new: Val, known_vec: Val, const_k: Val, cvi_inb: Val, cvi_fix: Val, dst: Val, st: Val) -> Val {
    let inb = if al_truthy(&(cvi_inb)) {
        cvi_inb
    } else {
        if ((!const_k.is_none()) || (!al_truthy(&(is_i64_idx)))) {
            xa_air_h2l_vs_inb_p(dst, st)
        } else {
            None
        }
    };
    let efacts = (if al_truthy(&(cvi_fix)) { vec!["fix"] } else { None });
    if (al_truthy(&(known_vec_new)) && al_truthy(&(inb)) && (!const_k.is_none())) {
        xa_air_h2l_emit_facts(
            vec![vec![dst, "val"]],
            "l.load",
            vec![vec![sym("imm-type"), "val"], v_op, vec![sym("imm-i"), (11 + (8 * const_k))]],
            efacts,
            None,
            st
        )
    } else if (al_truthy(&(known_vec_new)) &&
        al_truthy(&(inb)) &&
        (al_truthy(&(is_i64_idx)) || al_truthy(&(known_fix_idx)))) {
        let uir = if al_truthy(&(is_i64_idx)) {
            cons(idx_op, st)
        } else {
            {
                let wir = xa_air_h2l_emit_fresh("i64", "l.val.bits", vec![idx_op], st);
                cons(vec![sym("var"), head(wir)], tail(wir))
            }
        };
        xa_air_h2l_emit_facts(
            vec![vec![dst, "val"]],
            "l.loadx",
            vec![
                vec![sym("imm-type"), "val"],
                v_op,
                head(uir),
                vec![sym("imm-i"), (if al_truthy(&(is_i64_idx)) { 8 } else { 1 })],
                vec![sym("imm-i"), 11]
            ],
            efacts,
            None,
            tail(uir)
        )
    } else {
        let src = xa_air_h2l_st_src(st);
        let has_const_k = (!const_k.is_none());
        let idx_known = if al_truthy(&(is_i64_idx)) {
            is_i64_idx
        } else {
            (if al_truthy(&(known_fix_idx)) { known_fix_idx } else { has_const_k })
        };
        let nn_trap = (if al_truthy(&(nonneg_idx)) { idx_known } else { None });
        let no_sblk = al_or(
            (if al_truthy(&(known_vec_new)) { nn_trap } else { None }),
            || if al_truthy(&(known_vec)) {
                (if al_truthy(&(has_const_k)) { (const_k == 0) } else { None })
            } else {
                None
            }
        );
        let brf = xa_air_h2l_fresh_blk(st);
        let fblk = head(brf);
        let brs = (if al_truthy(&(no_sblk)) { cons(None, tail(brf)) } else { xa_air_h2l_fresh_blk(tail(brf)) });
        let sblk = head(brs);
        let brj = xa_air_h2l_fresh_blk(tail(brs));
        let jblk = head(brj);
        let st1 = tail(brj);
        let st4 = (if al_truthy(&(known_vec_new)) { if al_truthy(&(idx_known)) {
            st1
        } else {
            {
                let brl = xa_air_h2l_fresh_blk(st1);
                let lblk = head(brl);
                let wir = xa_air_h2l_emit_fresh("i64", "l.val.bits", vec![idx_op], tail(brl));
                let itr = xa_air_h2l_emit_fresh(
                    "i64",
                    "l.and",
                    vec![vec![sym("var"), head(wir)], vec![sym("imm-i"), 7]],
                    tail(wir)
                );
                let ifr = xa_air_h2l_emit_fresh(
                    "b1",
                    "l.eq",
                    vec![vec![sym("var"), head(itr)], vec![sym("imm-i"), 0]],
                    tail(itr)
                );
                let s0 = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(ifr), lblk, None, sblk, None, src), tail(ifr));
                xa_air_h2l_open_blk(lblk, None, None, s0)
            }
        } } else { (if al_truthy(&(known_vec)) { {
            let brl = xa_air_h2l_fresh_blk(st1);
            let lblk = head(brl);
            let hr = xa_air_h2l_vs_hdr(v_op, tail(brl));
            let isr = xa_air_h2l_emit_fresh(
                "b1",
                "l.eq",
                vec![vec![sym("var"), head(hr)], vec![sym("imm-i"), 104]],
                tail(hr)
            );
            let s2 = (if (al_truthy(&(has_const_k)) && (const_k == 0)) { {
                let br0 = xa_air_h2l_fresh_blk(tail(isr));
                let r0blk = head(br0);
                let s2a = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(isr), lblk, None, r0blk, None, src), tail(br0));
                let s2d = xa_air_h2l_open_blk(r0blk, None, vec!["cold"], s2a);
                let er0 = xa_air_h2l_emit_fresh(
                    "val",
                    "l.load",
                    vec![vec![sym("imm-type"), "val"], v_op, vec![sym("imm-i"), 3]],
                    s2d
                );
                xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, vec![head(er0)], src), tail(er0))
            } } else { (if al_truthy(&(idx_known)) { xa_air_h2l_close_blk(xa_air_h2l_br_term(head(isr), lblk, None, sblk, None, src), tail(isr)) } else { {
                let brix = xa_air_h2l_fresh_blk(tail(isr));
                let ixblk = head(brix);
                let s2a = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(isr), ixblk, None, sblk, None, src), tail(brix));
                let s2b = xa_air_h2l_open_blk(ixblk, None, None, s2a);
                let wir = xa_air_h2l_emit_fresh("i64", "l.val.bits", vec![idx_op], s2b);
                let itr = xa_air_h2l_emit_fresh(
                    "i64",
                    "l.and",
                    vec![vec![sym("var"), head(wir)], vec![sym("imm-i"), 7]],
                    tail(wir)
                );
                let ifr = xa_air_h2l_emit_fresh(
                    "b1",
                    "l.eq",
                    vec![vec![sym("var"), head(itr)], vec![sym("imm-i"), 0]],
                    tail(itr)
                );
                xa_air_h2l_close_blk(xa_air_h2l_br_term(head(ifr), lblk, None, sblk, None, src), tail(ifr))
            } }) });
            xa_air_h2l_open_blk(lblk, None, None, s2)
        } } else { {
            let wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", vec![v_op], st1);
            let tgr = xa_air_h2l_emit_fresh(
                "i64",
                "l.and",
                vec![vec![sym("var"), head(wr)], vec![sym("imm-i"), 7]],
                tail(wr)
            );
            let i5r = xa_air_h2l_emit_fresh(
                "b1",
                "l.eq",
                vec![vec![sym("var"), head(tgr)], vec![sym("imm-i"), 5]],
                tail(tgr)
            );
            let brh = xa_air_h2l_fresh_blk(tail(i5r));
            let hblk = head(brh);
            let brl = xa_air_h2l_fresh_blk(tail(brh));
            let lblk = head(brl);
            let s0 = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(i5r), hblk, None, sblk, None, src), tail(brl));
            let s1 = xa_air_h2l_open_blk(hblk, None, None, s0);
            let hdrr = xa_air_h2l_emit_fresh(
                "i64",
                "l.load",
                vec![vec![sym("imm-type"), "i64"], v_op, vec![sym("imm-i"), -5]],
                s1
            );
            let subr = xa_air_h2l_emit_fresh(
                "i64",
                "l.and",
                vec![vec![sym("var"), head(hdrr)], vec![sym("imm-i"), 248]],
                tail(hdrr)
            );
            let isr = xa_air_h2l_emit_fresh(
                "b1",
                "l.eq",
                vec![vec![sym("var"), head(subr)], vec![sym("imm-i"), 104]],
                tail(subr)
            );
            let s2 = (if (al_truthy(&(has_const_k)) && (const_k == 0)) { {
                let brr = xa_air_h2l_fresh_blk(tail(isr));
                let rchk_blk = head(brr);
                let brr2 = xa_air_h2l_fresh_blk(tail(brr));
                let rchk2_blk = head(brr2);
                let br0 = xa_air_h2l_fresh_blk(tail(brr2));
                let r0blk = head(br0);
                let s2a = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(isr), lblk, None, rchk_blk, None, src), tail(br0));
                let s2b = xa_air_h2l_open_blk(rchk_blk, None, None, s2a);
                let i120r = xa_air_h2l_emit_fresh(
                    "b1",
                    "l.eq",
                    vec![vec![sym("var"), head(subr)], vec![sym("imm-i"), 120]],
                    s2b
                );
                let s2b2 = xa_air_h2l_close_blk(
                    xa_air_h2l_br_term(head(i120r), r0blk, None, rchk2_blk, None, src),
                    tail(i120r)
                );
                let s2b3 = xa_air_h2l_open_blk(rchk2_blk, None, None, s2b2);
                let i152r = xa_air_h2l_emit_fresh(
                    "b1",
                    "l.eq",
                    vec![vec![sym("var"), head(subr)], vec![sym("imm-i"), 152]],
                    s2b3
                );
                let s2c = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(i152r), r0blk, None, sblk, None, src), tail(i152r));
                let s2d = xa_air_h2l_open_blk(r0blk, None, None, s2c);
                let er0 = xa_air_h2l_emit_fresh(
                    "val",
                    "l.load",
                    vec![vec![sym("imm-type"), "val"], v_op, vec![sym("imm-i"), 3]],
                    s2d
                );
                xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, vec![head(er0)], src), tail(er0))
            } } else { (if al_truthy(&(idx_known)) { xa_air_h2l_close_blk(xa_air_h2l_br_term(head(isr), lblk, None, sblk, None, src), tail(isr)) } else { {
                let brix = xa_air_h2l_fresh_blk(tail(isr));
                let ixblk = head(brix);
                let s2a = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(isr), ixblk, None, sblk, None, src), tail(brix));
                let s2b = xa_air_h2l_open_blk(ixblk, None, None, s2a);
                let wir = xa_air_h2l_emit_fresh("i64", "l.val.bits", vec![idx_op], s2b);
                let itr = xa_air_h2l_emit_fresh(
                    "i64",
                    "l.and",
                    vec![vec![sym("var"), head(wir)], vec![sym("imm-i"), 7]],
                    tail(wir)
                );
                let ifr = xa_air_h2l_emit_fresh(
                    "b1",
                    "l.eq",
                    vec![vec![sym("var"), head(itr)], vec![sym("imm-i"), 0]],
                    tail(itr)
                );
                xa_air_h2l_close_blk(xa_air_h2l_br_term(head(ifr), lblk, None, sblk, None, src), tail(ifr))
            } }) });
            xa_air_h2l_open_blk(lblk, None, None, s2)
        } }) });
        let uir = (if al_truthy(&(has_const_k)) { cons(vec![sym("imm-i"), const_k], st4) } else { (if al_truthy(&(is_i64_idx)) { cons(idx_op, st4) } else { {
            let wir = xa_air_h2l_emit_fresh("i64", "l.val.bits", vec![idx_op], st4);
            cons(vec![sym("var"), head(wir)], tail(wir))
        } }) });
        let ui_op = head(uir);
        let bits_p = (!(al_truthy(&(has_const_k)) || al_truthy(&(is_i64_idx))));
        let st6 = if al_truthy(&(inb)) {
            tail(uir)
        } else {
            {
                let lr0 = xa_air_h2l_emit_fresh(
                    "i64",
                    "l.load",
                    vec![vec![sym("imm-type"), "i64"], v_op, vec![sym("imm-i"), 3]],
                    tail(uir)
                );
                let lr = if al_truthy(&(bits_p)) {
                    xa_air_h2l_emit_fresh(
                        "i64",
                        "l.shl",
                        vec![vec![sym("var"), head(lr0)], vec![sym("imm-i"), 3]],
                        tail(lr0)
                    )
                } else {
                    lr0
                };
                let bndr = xa_air_h2l_emit_fresh("b1", "l.ult", vec![ui_op, vec![sym("var"), head(lr)]], tail(lr));
                let st5 = if al_truthy(&(nn_trap)) {
                    {
                        let brt = xa_air_h2l_ensure_type_trap_blk("bounds", src, tail(bndr));
                        let tblk = head(brt);
                        let __th_1 = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(bndr), fblk, None, tblk, None, src), tail(brt));
                        xa_air_h2l_finish_local_trap_blk("bounds", tblk, src, __th_1)
                    }
                } else {
                    xa_air_h2l_close_blk(xa_air_h2l_br_term(head(bndr), fblk, None, sblk, None, src), tail(bndr))
                };
                xa_air_h2l_open_blk(fblk, None, None, st5)
            }
        };
        let er = if al_truthy(&(has_const_k)) {
            xa_air_h2l_emit_fresh(
                "val",
                "l.load",
                vec![vec![sym("imm-type"), "val"], v_op, vec![sym("imm-i"), (11 + (8 * const_k))]],
                st6
            )
        } else {
            xa_air_h2l_emit_fresh(
                "val",
                "l.loadx",
                vec![
                    vec![sym("imm-type"), "val"],
                    v_op,
                    ui_op,
                    vec![sym("imm-i"), (if al_truthy(&(bits_p)) { 1 } else { 8 })],
                    vec![sym("imm-i"), 11]
                ],
                st6
            )
        };
        let st7 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, vec![head(er)], src), tail(er));
        let st9 = if al_truthy(&(no_sblk)) {
            st7
        } else {
            {
                let st8 = xa_air_h2l_open_blk(sblk, None, vec!["cold"], st7);
                let boxr = (if al_truthy(&(is_i64_idx)) { xa_air_h2l_box_i64_idx(idx_op, st8) } else { cons(idx_op, st8) });
                let svr = xa_air_h2l_emit_fresh(
                    "val",
                    "call.rt",
                    vec![vec![sym("imm-sym"), "rt_b_vec_ref"], v_op, head(boxr)],
                    tail(boxr)
                );
                xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, vec![head(svr)], src), tail(svr))
            }
        };
        xa_air_h2l_open_blk(jblk, vec![vec![dst, "val", efacts]], None, st9)
    }
}

/// Lower `h.str.len` into a direct offset-6 length load shifted to fixnum when known-string, or tag-2
/// check with cold `rt_b_string_length` fallback.
pub fn xa_air_h2l_emit_str_len(s_op: Val, dst: Val, known_str: Val, st: Val) -> Val {
    if al_truthy(&(known_str)) {
        let lr = xa_air_h2l_emit_fresh(
            "i64",
            "l.load",
            vec![vec![sym("imm-type"), "i64"], s_op, vec![sym("imm-i"), 6]],
            st
        );
        let shr = xa_air_h2l_emit_fresh(
            "i64",
            "l.shl",
            vec![vec![sym("var"), head(lr)], vec![sym("imm-i"), 3]],
            tail(lr)
        );
        xa_air_h2l_emit_dst(
            dst,
            "val",
            "l.fix.word",
            vec![vec![sym("var"), head(shr)]],
            vec![vec!["tag0", true]],
            tail(shr)
        )
    } else {
        let src = xa_air_h2l_st_src(st);
        let wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", vec![s_op], st);
        let tgr = xa_air_h2l_emit_fresh(
            "i64",
            "l.and",
            vec![vec![sym("var"), head(wr)], vec![sym("imm-i"), 7]],
            tail(wr)
        );
        let i2r = xa_air_h2l_emit_fresh(
            "b1",
            "l.eq",
            vec![vec![sym("var"), head(tgr)], vec![sym("imm-i"), 2]],
            tail(tgr)
        );
        let brf = xa_air_h2l_fresh_blk(tail(i2r));
        let fblk = head(brf);
        let brs = xa_air_h2l_fresh_blk(tail(brf));
        let sblk = head(brs);
        let brj = xa_air_h2l_fresh_blk(tail(brs));
        let jblk = head(brj);
        let st1 = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(i2r), fblk, None, sblk, None, src), tail(brj));
        let st2 = xa_air_h2l_open_blk(fblk, None, None, st1);
        let lr = xa_air_h2l_emit_fresh(
            "i64",
            "l.load",
            vec![vec![sym("imm-type"), "i64"], s_op, vec![sym("imm-i"), 6]],
            st2
        );
        let shr = xa_air_h2l_emit_fresh(
            "i64",
            "l.shl",
            vec![vec![sym("var"), head(lr)], vec![sym("imm-i"), 3]],
            tail(lr)
        );
        let fwr = xa_air_h2l_emit_fresh_attrs(
            "val",
            "l.fix.word",
            vec![vec![sym("var"), head(shr)]],
            vec![vec!["tag0", true]],
            tail(shr)
        );
        let st3 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, vec![head(fwr)], src), tail(fwr));
        let st4 = xa_air_h2l_open_blk(sblk, None, vec!["cold"], st3);
        let svr = xa_air_h2l_emit_fresh("val", "call.rt", vec![vec![sym("imm-sym"), "rt_b_string_length"], s_op], st4);
        let st5 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, vec![head(svr)], src), tail(svr));
        xa_air_h2l_open_blk(jblk, vec![vec![dst, "val", None]], None, st5)
    }
}

/// Inline a checked byte read, preserving char-code-at as the cold fallback.
pub fn xa_air_h2l_emit_str_byte(s_op: Val, idx_op: Val, is_i64_idx: Val, known_str: Val, known_fix_idx: Val, const_k: Val, dst: Val, st: Val) -> Val {
    xa_air_h2l_emit_str_word(
        s_op,
        idx_op,
        is_i64_idx,
        known_str,
        known_fix_idx,
        const_k,
        "i8",
        "rt_b_char_code_at",
        dst,
        st
    )
}

/// Tagged bits of an `h.const` fixnum or nil operand, or nil: `equal` against such a value is word identity, since
/// rt_equal_bool treats equal words as equal for these kinds and differing words (any tag) as unequal.
pub fn xa_air_h2l_eqv_imm_bits(opnd: Val, valtbl: Val, blocks: Val) -> Val {
    if (!(al_eq(xa_air_v_op_tag(opnd), sym("var")))) {
        None
    } else {
        let c = xa_air_h2l_const_fixnum(opnd, valtbl, blocks);
        if pairp(c) {
            (tail(c) * 8)
        } else {
            let ve = xa_air_v_val_entry(xa_air_v_op_arg1(opnd), valtbl);
            if (ve.is_none() ||
                (!((nth(5, ve)).to_string() == "h.const")) ||
                (!(numberp(nth(3, ve)))) ||
                (!(numberp(nth(4, ve)))) ||
                (nth(3, ve) < 0) ||
                (nth(4, ve) < 0)) {
                None
            } else {
                let iargs = xa_air_inst_args(xa_air_v_inst_at(xa_air_blk_insts(xa_air_v_blk_at(blocks, nth(3, ve))), nth(4, ve)));
                if (pairp(iargs) && al_eq(xa_air_v_op_tag(head(iargs)), sym("imm-nil"))) {
                    7
                } else {
                    None
                }
            }
        }
    }
}

/// The payload of a short ASCII string constant operand (a var defined by `h.const` of string data kept in the
/// data-kind map, see xa-air-h2l-build-data-kinds), or nil.
pub fn xa_air_h2l_short_str_const(opnd: Val, valtbl: Val, blocks: Val, dkmap: Val) -> Val {
    if (!(al_eq(xa_air_v_op_tag(opnd), sym("var")))) {
        None
    } else {
        let ve = xa_air_v_val_entry(xa_air_v_op_arg1(opnd), valtbl);
        if (ve.is_none() ||
            (!((nth(5, ve)).to_string() == "h.const")) ||
            (!(numberp(nth(3, ve)))) ||
            (!(numberp(nth(4, ve)))) ||
            (nth(3, ve) < 0) ||
            (nth(4, ve) < 0)) {
            None
        } else {
            let inst = xa_air_v_inst_at(xa_air_blk_insts(xa_air_v_blk_at(blocks, nth(3, ve))), nth(4, ve));
            let iargs = xa_air_inst_args(inst);
            let s = if (pairp(iargs) && al_eq(xa_air_v_op_tag(head(iargs)), sym("imm-data"))) {
                xa_sb_get_val(concat("$s:", xa_air_v_op_arg1(head(iargs)).to_string()), dkmap)
            } else {
                None
            };
            if (stringp(s) && al_truthy(&(xa_air_h2l_ascii_p(s, 0, s.len())))) {
                s
            } else {
                None
            }
        }
    }
}

/// True when every byte of `s` from index `i` is 7-bit ASCII.
pub fn xa_air_h2l_ascii_p(s: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        true
    } else if (al_at(s, i) >= 128) {
        None
    } else {
        xa_air_h2l_ascii_p(s, al_wrap((i + 1)), n)
    }
}

/// Little-endian word of the bytes of `s` from `off` (at most 8, fewer at the end; `mul` = 256^k); ASCII keeps it
/// below 2^63.
pub fn xa_air_h2l_str_word(s: Val, off: Val, k: Val, n: Val, mul: Val, acc: Val) -> Val {
    if ((k >= 8) || (al_wrap((off + k)) >= n)) {
        acc
    } else {
        xa_air_h2l_str_word(s, off, al_wrap((k + 1)), n, (mul * 256), (acc + (al_at(s, al_wrap((off + k))) * mul)))
    }
}

/// Lower `(equal x "lit")` (short ASCII literal) inline as rt_equal_bool's string case: tag 2, equal length, equal data
/// words (last one masked); each failing check passes its false condition to the join. No allocation or call.
pub fn xa_air_h2l_emit_equal_str(x_op: Val, s: Val, dst: Val, st: Val) -> Val {
    let src = xa_air_h2l_st_src(st);
    let brj = xa_air_h2l_fresh_blk(st);
    let jblk = head(brj);
    let wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", vec![x_op], tail(brj));
    let tr = xa_air_h2l_emit_fresh(
        "i64",
        "l.and",
        vec![vec![sym("var"), head(wr)], vec![sym("imm-i"), 7]],
        tail(wr)
    );
    let cr = xa_air_h2l_emit_fresh(
        "b1",
        "l.eq",
        vec![vec![sym("var"), head(tr)], vec![sym("imm-i"), 2]],
        tail(tr)
    );
    let brl = xa_air_h2l_fresh_blk(tail(cr));
    let st1 = {
        let __th_1 = tail(brl);
        let __th_2 = xa_air_h2l_close_blk(
            xa_air_h2l_br_term(head(cr), head(brl), None, jblk, vec![head(cr)], src),
            __th_1
        );
        xa_air_h2l_open_blk(head(brl), None, None, __th_2)
    };
    let lr = xa_air_h2l_emit_fresh(
        "i64",
        "l.load",
        vec![vec![sym("imm-type"), "i64"], x_op, vec![sym("imm-i"), 6]],
        st1
    );
    let n = s.len();
    let er = xa_air_h2l_emit_fresh(
        "b1",
        "l.eq",
        vec![vec![sym("var"), head(lr)], vec![sym("imm-i"), n]],
        tail(lr)
    );
    let st2 = xa_air_h2l_equal_str_words(x_op, s, 0, n, head(er), jblk, src, tail(er));
    xa_air_h2l_open_blk(jblk, vec![vec![dst, "b1", None]], None, st2)
}

/// Emit the word compares of xa-air-h2l-emit-equal-str from byte `off`; `cv` is the previous check's condition.
pub fn xa_air_h2l_equal_str_words(x_op: Val, s: Val, off: Val, n: Val, cv: Val, jblk: Val, src: Val, st: Val) -> Val {
    if (off >= n) {
        xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, vec![cv], src), st)
    } else {
        let brw = xa_air_h2l_fresh_blk(st);
        let st1 = {
            let __th_1 = tail(brw);
            let __th_2 = xa_air_h2l_close_blk(xa_air_h2l_br_term(cv, head(brw), None, jblk, vec![cv], src), __th_1);
            xa_air_h2l_open_blk(head(brw), None, None, __th_2)
        };
        let rem = al_wrap((n - off));
        let wr = xa_air_h2l_emit_fresh(
            "i64",
            "l.load",
            vec![vec![sym("imm-type"), "i64"], x_op, vec![sym("imm-i"), al_wrap((14 + off))]],
            st1
        );
        let mr = if (rem >= 8) {
            wr
        } else {
            xa_air_h2l_emit_fresh(
                "i64",
                "l.and",
                vec![
                    vec![sym("var"), head(wr)],
                    vec![sym("imm-i"), al_wrap((al_wrap((1 << (al_wrap((8 * rem)) & 63))) - 1))]
                ],
                tail(wr)
            )
        };
        let er = xa_air_h2l_emit_fresh(
            "b1",
            "l.eq",
            vec![vec![sym("var"), head(mr)], vec![sym("imm-i"), xa_air_h2l_str_word(s, off, 0, n, 1, 0)]],
            tail(mr)
        );
        xa_air_h2l_equal_str_words(x_op, s, al_wrap((off + 8)), n, head(er), jblk, src, tail(er))
    }
}

/// Lower `bytes-skip-ws` inline for token boundaries (byte at idx > 32 -> idx; one space then > 32 -> idx + 1).
/// In sandbox mode 2 use the cold runtime call even at a token boundary; it accounts for fuel as well as scanning.
pub fn xa_air_h2l_emit_skip_ws(s_op: Val, i_op: Val, known_str: Val, known_fix: Val, dst: Val, st: Val) -> Val {
    let src = xa_air_h2l_st_src(st);
    let i_nm = xa_air_v_op_arg1(i_op);
    let brs = xa_air_h2l_fresh_blk(st);
    let sblk = head(brs);
    let brj = xa_air_h2l_fresh_blk(tail(brs));
    let jblk = head(brj);
    let brf = xa_air_h2l_fresh_blk(tail(brj));
    let fblk = head(brf);
    let sbr = xa_air_h2l_emit_fresh(
        "i64",
        "l.tc.load",
        vec![vec![sym("imm-type"), "i64"], vec![sym("imm-sym"), "sandbox"]],
        tail(brf)
    );
    let scr = xa_air_h2l_emit_fresh(
        "b1",
        "l.eq",
        vec![vec![sym("var"), head(sbr)], vec![sym("imm-i"), 2]],
        tail(sbr)
    );
    let stf = {
        let __th_1 = tail(scr);
        let __th_2 = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(scr), sblk, None, fblk, None, src), __th_1);
        xa_air_h2l_open_blk(fblk, None, None, __th_2)
    };
    let st1 = if al_truthy(&(known_str)) {
        stf
    } else {
        {
            let brn = xa_air_h2l_fresh_blk(stf);
            let wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", vec![s_op], tail(brn));
            let tr = xa_air_h2l_emit_fresh(
                "i64",
                "l.and",
                vec![vec![sym("var"), head(wr)], vec![sym("imm-i"), 7]],
                tail(wr)
            );
            let cr = xa_air_h2l_emit_fresh(
                "b1",
                "l.eq",
                vec![vec![sym("var"), head(tr)], vec![sym("imm-i"), 2]],
                tail(tr)
            );
            let __th_1 = tail(cr);
            let __th_2 = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(cr), head(brn), None, sblk, None, src), __th_1);
            xa_air_h2l_open_blk(head(brn), None, None, __th_2)
        }
    };
    let wir = xa_air_h2l_emit_fresh("i64", "l.val.bits", vec![i_op], st1);
    let wi_op = vec![sym("var"), head(wir)];
    let st2 = if al_truthy(&(known_fix)) {
        tail(wir)
    } else {
        {
            let brn = xa_air_h2l_fresh_blk(tail(wir));
            let tr = xa_air_h2l_emit_fresh("i64", "l.and", vec![wi_op, vec![sym("imm-i"), 7]], tail(brn));
            let cr = xa_air_h2l_emit_fresh(
                "b1",
                "l.eq",
                vec![vec![sym("var"), head(tr)], vec![sym("imm-i"), 0]],
                tail(tr)
            );
            let __th_1 = tail(cr);
            let __th_2 = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(cr), head(brn), None, sblk, None, src), __th_1);
            xa_air_h2l_open_blk(head(brn), None, None, __th_2)
        }
    };
    let posr = xa_air_h2l_emit_fresh("i64", "l.sar", vec![wi_op, vec![sym("imm-i"), 3]], st2);
    let pos_op = vec![sym("var"), head(posr)];
    let lenr = xa_air_h2l_emit_fresh(
        "i64",
        "l.load",
        vec![vec![sym("imm-type"), "i64"], s_op, vec![sym("imm-i"), 6]],
        tail(posr)
    );
    let len_op = vec![sym("var"), head(lenr)];
    let in0r = xa_air_h2l_emit_fresh("b1", "l.ult", vec![pos_op, len_op], tail(lenr));
    let br0 = xa_air_h2l_fresh_blk(tail(in0r));
    let b0blk = head(br0);
    let st3 = {
        let __th_1 = tail(br0);
        let __th_2 = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(in0r), b0blk, None, sblk, None, src), __th_1);
        xa_air_h2l_open_blk(b0blk, None, None, __th_2)
    };
    let c0r = xa_air_h2l_emit_fresh(
        "i8",
        "l.loadx",
        vec![vec![sym("imm-type"), "i8"], s_op, pos_op, vec![sym("imm-i"), 1], vec![sym("imm-i"), 14]],
        st3
    );
    let z0r = xa_air_h2l_emit_fresh(
        "i64",
        "l.zext",
        vec![vec![sym("imm-type"), "i64"], vec![sym("var"), head(c0r)]],
        tail(c0r)
    );
    let z0_op = vec![sym("var"), head(z0r)];
    let g0r = xa_air_h2l_emit_fresh("b1", "l.gt", vec![z0_op, vec![sym("imm-i"), 32]], tail(z0r));
    let brsp = xa_air_h2l_fresh_blk(tail(g0r));
    let spblk = head(brsp);
    let st4 = {
        let __th_1 = tail(brsp);
        let __th_2 = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(g0r), jblk, vec![i_nm], spblk, None, src), __th_1);
        xa_air_h2l_open_blk(spblk, None, None, __th_2)
    };
    let e0r = xa_air_h2l_emit_fresh("b1", "l.eq", vec![z0_op, vec![sym("imm-i"), 32]], st4);
    let brn1 = xa_air_h2l_fresh_blk(tail(e0r));
    let n1blk = head(brn1);
    let st5 = {
        let __th_1 = tail(brn1);
        let __th_2 = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(e0r), n1blk, None, sblk, None, src), __th_1);
        xa_air_h2l_open_blk(n1blk, None, None, __th_2)
    };
    let p1r = xa_air_h2l_emit_fresh("i64", "l.add", vec![pos_op, vec![sym("imm-i"), 1]], st5);
    let p1_op = vec![sym("var"), head(p1r)];
    let in1r = xa_air_h2l_emit_fresh("b1", "l.ult", vec![p1_op, len_op], tail(p1r));
    let br1 = xa_air_h2l_fresh_blk(tail(in1r));
    let b1blk = head(br1);
    let st6 = {
        let __th_1 = tail(br1);
        let __th_2 = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(in1r), b1blk, None, sblk, None, src), __th_1);
        xa_air_h2l_open_blk(b1blk, None, None, __th_2)
    };
    let c1r = xa_air_h2l_emit_fresh(
        "i8",
        "l.loadx",
        vec![vec![sym("imm-type"), "i8"], s_op, p1_op, vec![sym("imm-i"), 1], vec![sym("imm-i"), 14]],
        st6
    );
    let z1r = xa_air_h2l_emit_fresh(
        "i64",
        "l.zext",
        vec![vec![sym("imm-type"), "i64"], vec![sym("var"), head(c1r)]],
        tail(c1r)
    );
    let g1r = xa_air_h2l_emit_fresh(
        "b1",
        "l.gt",
        vec![vec![sym("var"), head(z1r)], vec![sym("imm-i"), 32]],
        tail(z1r)
    );
    let bra = xa_air_h2l_fresh_blk(tail(g1r));
    let ablk = head(bra);
    let st7 = {
        let __th_1 = tail(bra);
        let __th_2 = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(g1r), ablk, None, sblk, None, src), __th_1);
        xa_air_h2l_open_blk(ablk, None, None, __th_2)
    };
    let w8r = xa_air_h2l_emit_fresh("i64", "l.add", vec![wi_op, vec![sym("imm-i"), 8]], st7);
    let fwr = xa_air_h2l_emit_fresh_attrs(
        "val",
        "l.fix.word",
        vec![vec![sym("var"), head(w8r)]],
        vec![vec!["tag0", true]],
        tail(w8r)
    );
    let st8 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, vec![head(fwr)], src), tail(fwr));
    let st9 = xa_air_h2l_open_blk(sblk, None, vec!["cold"], st8);
    let svr = xa_air_h2l_emit_fresh(
        "val",
        "call.rt",
        vec![vec![sym("imm-sym"), "rt_b_bytes_skip_ws"], s_op, i_op],
        st9
    );
    let st10 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, vec![head(svr)], src), tail(svr));
    xa_air_h2l_open_blk(jblk, vec![vec![dst, "val", None]], None, st10)
}

/// Inline empty-root fast path for h.map.get when map kind is known and key is statically known non-symbol.
pub fn xa_air_h2l_emit_map_get_raw(m_op: Val, k_op: Val, dst: Val, st: Val) -> Val {
    let src = xa_air_h2l_st_src(st);
    let bre = xa_air_h2l_fresh_blk(st);
    let eblk = head(bre);
    let brs = xa_air_h2l_fresh_blk(tail(bre));
    let sblk = head(brs);
    let brj = xa_air_h2l_fresh_blk(tail(brs));
    let jblk = head(brj);
    let rootr = xa_air_h2l_emit_fresh(
        "val",
        "l.load",
        vec![vec![sym("imm-type"), "val"], m_op, vec![sym("imm-i"), 11]],
        tail(brj)
    );
    let rwr = xa_air_h2l_emit_fresh("i64", "l.val.bits", vec![vec![sym("var"), head(rootr)]], tail(rootr));
    let ier = xa_air_h2l_emit_fresh(
        "b1",
        "l.eq",
        vec![vec![sym("var"), head(rwr)], vec![sym("imm-i"), 7]],
        tail(rwr)
    );
    let st1 = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(ier), eblk, None, sblk, None, src), tail(ier));
    let st2 = xa_air_h2l_open_blk(eblk, None, None, st1);
    let nilr = xa_air_h2l_emit_fresh("val", "h.const", vec![vec![sym("imm-nil")]], st2);
    let st3 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, vec![head(nilr)], src), tail(nilr));
    let st4 = xa_air_h2l_open_blk(sblk, None, None, st3);
    let rvr = xa_air_h2l_emit_fresh(
        "val",
        "call.rt",
        vec![vec![sym("imm-sym"), "rt_b_map_get_raw"], m_op, k_op],
        st4
    );
    let st5 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, vec![head(rvr)], src), tail(rvr));
    xa_air_h2l_open_blk(jblk, vec![vec![dst, "val", None]], None, st5)
}

/// Keyed splitmix64 hash of tagged immediate/fixnum key `k-op` matching `rt_w1d_mix_i64`: `(h-var . st)`.
// local
fn xa_air_h2l_emit_fix_hash(k_op: Val, st: Val) -> Val {
    let kwr = xa_air_h2l_emit_fresh("i64", "l.val.bits", vec![k_op], st);
    let sr = xa_air_h2l_emit_fresh("i64", "call.rt", vec![vec![sym("imm-sym"), "rt_w1d_hash_seed"]], tail(kwr));
    let xr = xa_air_h2l_emit_fresh(
        "i64",
        "l.xor",
        vec![vec![sym("var"), head(kwr)], vec![sym("var"), head(sr)]],
        tail(sr)
    );
    let x1 = xa_air_h2l_emit_fresh(
        "i64",
        "l.shr",
        vec![vec![sym("var"), head(xr)], vec![sym("imm-i"), 30]],
        tail(xr)
    );
    let x2 = xa_air_h2l_emit_fresh(
        "i64",
        "l.xor",
        vec![vec![sym("var"), head(xr)], vec![sym("var"), head(x1)]],
        tail(x1)
    );
    let yr = xa_air_h2l_emit_fresh(
        "i64",
        "l.mul",
        vec![vec![sym("var"), head(x2)], vec![sym("imm-i"), -4658895280553007687]],
        tail(x2)
    );
    let y1 = xa_air_h2l_emit_fresh(
        "i64",
        "l.shr",
        vec![vec![sym("var"), head(yr)], vec![sym("imm-i"), 27]],
        tail(yr)
    );
    let y2 = xa_air_h2l_emit_fresh(
        "i64",
        "l.xor",
        vec![vec![sym("var"), head(yr)], vec![sym("var"), head(y1)]],
        tail(y1)
    );
    let zr = xa_air_h2l_emit_fresh(
        "i64",
        "l.mul",
        vec![vec![sym("var"), head(y2)], vec![sym("imm-i"), -7723592293110705685]],
        tail(y2)
    );
    let z1 = xa_air_h2l_emit_fresh(
        "i64",
        "l.shr",
        vec![vec![sym("var"), head(zr)], vec![sym("imm-i"), 31]],
        tail(zr)
    );
    xa_air_h2l_emit_fresh(
        "i64",
        "l.xor",
        vec![vec![sym("var"), head(zr)], vec![sym("var"), head(z1)]],
        tail(z1)
    )
}

/// 128-bit wymix step `(a * b) ^ umulh(a, b)` matching `rt_w1d_map_get_str`: `(h-var . st)`.
// local
fn xa_air_h2l_emit_wymix(a_op: Val, b_op: Val, st: Val) -> Val {
    let lo = xa_air_h2l_emit_fresh("i64", "l.mul", vec![a_op, b_op], st);
    let hi = xa_air_h2l_emit_fresh("i64", "l.umulh", vec![a_op, b_op], tail(lo));
    xa_air_h2l_emit_fresh(
        "i64",
        "l.xor",
        vec![vec![sym("var"), head(lo)], vec![sym("var"), head(hi)]],
        tail(hi)
    )
}

/// Keyed wymix hash of string key `k-op` of length `slen` in `0..16` (matching `rt_w1d_map_get_str`), opening a join
/// block carrying `(h-var i64)` and returning `(h-var . st)`.
// local
fn xa_air_h2l_emit_str_hash16(k_op: Val, slen: Val, src: Val, st: Val) -> Val {
    let br8 = xa_air_h2l_fresh_blk(st);
    let brlt8 = xa_air_h2l_fresh_blk(tail(br8));
    let br4 = xa_air_h2l_fresh_blk(tail(brlt8));
    let brlt4 = xa_air_h2l_fresh_blk(tail(br4));
    let br1 = xa_air_h2l_fresh_blk(tail(brlt4));
    let br0 = xa_air_h2l_fresh_blk(tail(br1));
    let brhj = xa_air_h2l_fresh_blk(tail(br0));
    let hvr = xa_air_h2l_fresh_val(tail(brhj));
    let hj = head(brhj);
    let sdr = xa_air_h2l_emit_fresh("i64", "call.rt", vec![vec![sym("imm-sym"), "rt_w1d_hash_seed"]], tail(hvr));
    let sd = vec![sym("var"), head(sdr)];
    let sx = xa_air_h2l_emit_fresh("i64", "l.xor", vec![sd, vec![sym("var"), slen]], tail(sdr));
    let snr = xa_air_h2l_emit_fresh(
        "i64",
        "l.mul",
        vec![vec![sym("var"), head(sx)], vec![sym("imm-i"), -1800455987208640293]],
        tail(sx)
    );
    let sn = vec![sym("var"), head(snr)];
    let c8 = xa_air_h2l_emit_fresh("b1", "l.ge", vec![vec![sym("var"), slen], vec![sym("imm-i"), 8]], tail(snr));
    let s0 = {
        let __th_1 = tail(c8);
        let __th_2 = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(c8), head(br8), None, head(brlt8), None, src), __th_1);
        xa_air_h2l_open_blk(head(br8), None, None, __th_2)
    };
    let l8a = xa_air_h2l_emit_fresh(
        "i64",
        "l.load",
        vec![vec![sym("imm-type"), "i64"], k_op, vec![sym("imm-i"), 14]],
        s0
    );
    let a8 = xa_air_h2l_emit_fresh("i64", "l.xor", vec![vec![sym("var"), head(l8a)], sd], tail(l8a));
    let l8b = xa_air_h2l_emit_fresh(
        "i64",
        "l.loadx",
        vec![
            vec![sym("imm-type"), "i64"],
            k_op,
            vec![sym("var"), slen],
            vec![sym("imm-i"), 1],
            vec![sym("imm-i"), 6]
        ],
        tail(a8)
    );
    let b8 = xa_air_h2l_emit_fresh("i64", "l.xor", vec![vec![sym("var"), head(l8b)], sn], tail(l8b));
    let h8 = xa_air_h2l_emit_wymix(vec![sym("var"), head(a8)], vec![sym("var"), head(b8)], tail(b8));
    let s1 = {
        let __th_1 = tail(h8);
        let __th_2 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(hj, vec![head(h8)], src), __th_1);
        xa_air_h2l_open_blk(head(brlt8), None, None, __th_2)
    };
    let c4 = xa_air_h2l_emit_fresh("b1", "l.ge", vec![vec![sym("var"), slen], vec![sym("imm-i"), 4]], s1);
    let s2 = {
        let __th_1 = tail(c4);
        let __th_2 = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(c4), head(br4), None, head(brlt4), None, src), __th_1);
        xa_air_h2l_open_blk(head(br4), None, None, __th_2)
    };
    let l4a = xa_air_h2l_emit_fresh(
        "i32",
        "l.load",
        vec![vec![sym("imm-type"), "i32"], k_op, vec![sym("imm-i"), 14]],
        s2
    );
    let z4a = xa_air_h2l_emit_fresh(
        "i64",
        "l.zext",
        vec![vec![sym("imm-type"), "i64"], vec![sym("var"), head(l4a)]],
        tail(l4a)
    );
    let a4 = xa_air_h2l_emit_fresh("i64", "l.xor", vec![vec![sym("var"), head(z4a)], sd], tail(z4a));
    let l4b = xa_air_h2l_emit_fresh(
        "i32",
        "l.loadx",
        vec![
            vec![sym("imm-type"), "i32"],
            k_op,
            vec![sym("var"), slen],
            vec![sym("imm-i"), 1],
            vec![sym("imm-i"), 10]
        ],
        tail(a4)
    );
    let z4b = xa_air_h2l_emit_fresh(
        "i64",
        "l.zext",
        vec![vec![sym("imm-type"), "i64"], vec![sym("var"), head(l4b)]],
        tail(l4b)
    );
    let b4 = xa_air_h2l_emit_fresh("i64", "l.xor", vec![vec![sym("var"), head(z4b)], sn], tail(z4b));
    let h4 = xa_air_h2l_emit_wymix(vec![sym("var"), head(a4)], vec![sym("var"), head(b4)], tail(b4));
    let s3 = {
        let __th_1 = tail(h4);
        let __th_2 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(hj, vec![head(h4)], src), __th_1);
        xa_air_h2l_open_blk(head(brlt4), None, None, __th_2)
    };
    let c1 = xa_air_h2l_emit_fresh("b1", "l.gt", vec![vec![sym("var"), slen], vec![sym("imm-i"), 0]], s3);
    let s4 = {
        let __th_1 = tail(c1);
        let __th_2 = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(c1), head(br1), None, head(br0), None, src), __th_1);
        xa_air_h2l_open_blk(head(br1), None, None, __th_2)
    };
    let b0r = xa_air_h2l_emit_fresh(
        "i8",
        "l.load",
        vec![vec![sym("imm-type"), "i8"], k_op, vec![sym("imm-i"), 14]],
        s4
    );
    let z0r = xa_air_h2l_emit_fresh(
        "i64",
        "l.zext",
        vec![vec![sym("imm-type"), "i64"], vec![sym("var"), head(b0r)]],
        tail(b0r)
    );
    let mdr = xa_air_h2l_emit_fresh(
        "i64",
        "l.shr",
        vec![vec![sym("var"), slen], vec![sym("imm-i"), 1]],
        tail(z0r)
    );
    let bmr = xa_air_h2l_emit_fresh(
        "i8",
        "l.loadx",
        vec![
            vec![sym("imm-type"), "i8"],
            k_op,
            vec![sym("var"), head(mdr)],
            vec![sym("imm-i"), 1],
            vec![sym("imm-i"), 14]
        ],
        tail(mdr)
    );
    let zmr = xa_air_h2l_emit_fresh(
        "i64",
        "l.zext",
        vec![vec![sym("imm-type"), "i64"], vec![sym("var"), head(bmr)]],
        tail(bmr)
    );
    let smr = xa_air_h2l_emit_fresh(
        "i64",
        "l.shl",
        vec![vec![sym("var"), head(zmr)], vec![sym("imm-i"), 8]],
        tail(zmr)
    );
    let blr = xa_air_h2l_emit_fresh(
        "i8",
        "l.loadx",
        vec![
            vec![sym("imm-type"), "i8"],
            k_op,
            vec![sym("var"), slen],
            vec![sym("imm-i"), 1],
            vec![sym("imm-i"), 13]
        ],
        tail(smr)
    );
    let zlr = xa_air_h2l_emit_fresh(
        "i64",
        "l.zext",
        vec![vec![sym("imm-type"), "i64"], vec![sym("var"), head(blr)]],
        tail(blr)
    );
    let slr = xa_air_h2l_emit_fresh(
        "i64",
        "l.shl",
        vec![vec![sym("var"), head(zlr)], vec![sym("imm-i"), 16]],
        tail(zlr)
    );
    let w1r = xa_air_h2l_emit_fresh(
        "i64",
        "l.or",
        vec![vec![sym("var"), head(smr)], vec![sym("var"), head(slr)]],
        tail(slr)
    );
    let w2r = xa_air_h2l_emit_fresh(
        "i64",
        "l.or",
        vec![vec![sym("var"), head(z0r)], vec![sym("var"), head(w1r)]],
        tail(w1r)
    );
    let a1 = xa_air_h2l_emit_fresh("i64", "l.xor", vec![vec![sym("var"), head(w2r)], sd], tail(w2r));
    let h1 = xa_air_h2l_emit_wymix(vec![sym("var"), head(a1)], sn, tail(a1));
    let s5 = {
        let __th_1 = tail(h1);
        let __th_2 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(hj, vec![head(h1)], src), __th_1);
        xa_air_h2l_open_blk(head(br0), None, None, __th_2)
    };
    let h0 = xa_air_h2l_emit_wymix(sd, sn, s5);
    let s6 = {
        let __th_1 = tail(h0);
        let __th_2 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(hj, vec![head(h0)], src), __th_1);
        xa_air_h2l_open_blk(hj, vec![vec![head(hvr), "i64", None]], None, __th_2)
    };
    cons(head(hvr), s6)
}

/// Compare leaf key `ek` against string `k-op` of length `slen` (0..16), branching to `hit` or `miss`.
// local
fn xa_air_h2l_emit_str_eq16(ek: Val, k_op: Val, slen: Val, hit: Val, miss: Val, src: Val, st: Val) -> Val {
    let brt = xa_air_h2l_fresh_blk(st);
    let br8 = xa_air_h2l_fresh_blk(tail(brt));
    let brlt8 = xa_air_h2l_fresh_blk(tail(br8));
    let br4 = xa_air_h2l_fresh_blk(tail(brlt8));
    let brlt4 = xa_air_h2l_fresh_blk(tail(br4));
    let br1 = xa_air_h2l_fresh_blk(tail(brlt4));
    let ekwr = xa_air_h2l_emit_fresh("i64", "l.val.bits", vec![vec![sym("var"), ek]], tail(br1));
    let kwr = xa_air_h2l_emit_fresh("i64", "l.val.bits", vec![k_op], tail(ekwr));
    let peq = xa_air_h2l_emit_fresh(
        "b1",
        "l.eq",
        vec![vec![sym("var"), head(ekwr)], vec![sym("var"), head(kwr)]],
        tail(kwr)
    );
    let s0 = {
        let __th_1 = tail(peq);
        let __th_2 = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(peq), hit, None, head(brt), None, src), __th_1);
        xa_air_h2l_open_blk(head(brt), None, None, __th_2)
    };
    let etg = xa_air_h2l_emit_fresh("i64", "l.and", vec![vec![sym("var"), head(ekwr)], vec![sym("imm-i"), 7]], s0);
    let s1 = xa_air_h2l_guard("l.eq", vec![vec![sym("var"), head(etg)], vec![sym("imm-i"), 2]], miss, src, tail(etg));
    let elr = xa_air_h2l_emit_fresh(
        "i64",
        "l.load",
        vec![vec![sym("imm-type"), "i64"], vec![sym("var"), ek], vec![sym("imm-i"), 6]],
        s1
    );
    let s2 = xa_air_h2l_guard("l.eq", vec![vec![sym("var"), head(elr)], vec![sym("var"), slen]], miss, src, tail(elr));
    let c8 = xa_air_h2l_emit_fresh("b1", "l.ge", vec![vec![sym("var"), slen], vec![sym("imm-i"), 8]], s2);
    let s3 = {
        let __th_1 = tail(c8);
        let __th_2 = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(c8), head(br8), None, head(brlt8), None, src), __th_1);
        xa_air_h2l_open_blk(head(br8), None, None, __th_2)
    };
    let a0 = xa_air_h2l_emit_fresh(
        "i64",
        "l.load",
        vec![vec![sym("imm-type"), "i64"], vec![sym("var"), ek], vec![sym("imm-i"), 14]],
        s3
    );
    let b0 = xa_air_h2l_emit_fresh(
        "i64",
        "l.load",
        vec![vec![sym("imm-type"), "i64"], k_op, vec![sym("imm-i"), 14]],
        tail(a0)
    );
    let x0 = xa_air_h2l_emit_fresh(
        "i64",
        "l.xor",
        vec![vec![sym("var"), head(a0)], vec![sym("var"), head(b0)]],
        tail(b0)
    );
    let a1 = xa_air_h2l_emit_fresh(
        "i64",
        "l.loadx",
        vec![
            vec![sym("imm-type"), "i64"],
            vec![sym("var"), ek],
            vec![sym("var"), slen],
            vec![sym("imm-i"), 1],
            vec![sym("imm-i"), 6]
        ],
        tail(x0)
    );
    let b1 = xa_air_h2l_emit_fresh(
        "i64",
        "l.loadx",
        vec![
            vec![sym("imm-type"), "i64"],
            k_op,
            vec![sym("var"), slen],
            vec![sym("imm-i"), 1],
            vec![sym("imm-i"), 6]
        ],
        tail(a1)
    );
    let x1 = xa_air_h2l_emit_fresh(
        "i64",
        "l.xor",
        vec![vec![sym("var"), head(a1)], vec![sym("var"), head(b1)]],
        tail(b1)
    );
    let d8 = xa_air_h2l_emit_fresh(
        "i64",
        "l.or",
        vec![vec![sym("var"), head(x0)], vec![sym("var"), head(x1)]],
        tail(x1)
    );
    let q8 = xa_air_h2l_emit_fresh(
        "b1",
        "l.eq",
        vec![vec![sym("var"), head(d8)], vec![sym("imm-i"), 0]],
        tail(d8)
    );
    let s4 = {
        let __th_1 = tail(q8);
        let __th_2 = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(q8), hit, None, miss, None, src), __th_1);
        xa_air_h2l_open_blk(head(brlt8), None, None, __th_2)
    };
    let c4 = xa_air_h2l_emit_fresh("b1", "l.ge", vec![vec![sym("var"), slen], vec![sym("imm-i"), 4]], s4);
    let s5 = {
        let __th_1 = tail(c4);
        let __th_2 = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(c4), head(br4), None, head(brlt4), None, src), __th_1);
        xa_air_h2l_open_blk(head(br4), None, None, __th_2)
    };
    let p0 = xa_air_h2l_emit_fresh(
        "i32",
        "l.load",
        vec![vec![sym("imm-type"), "i32"], vec![sym("var"), ek], vec![sym("imm-i"), 14]],
        s5
    );
    let p0z = xa_air_h2l_emit_fresh(
        "i64",
        "l.zext",
        vec![vec![sym("imm-type"), "i64"], vec![sym("var"), head(p0)]],
        tail(p0)
    );
    let q0 = xa_air_h2l_emit_fresh(
        "i32",
        "l.load",
        vec![vec![sym("imm-type"), "i32"], k_op, vec![sym("imm-i"), 14]],
        tail(p0z)
    );
    let q0z = xa_air_h2l_emit_fresh(
        "i64",
        "l.zext",
        vec![vec![sym("imm-type"), "i64"], vec![sym("var"), head(q0)]],
        tail(q0)
    );
    let y0 = xa_air_h2l_emit_fresh(
        "i64",
        "l.xor",
        vec![vec![sym("var"), head(p0z)], vec![sym("var"), head(q0z)]],
        tail(q0z)
    );
    let p1 = xa_air_h2l_emit_fresh(
        "i32",
        "l.loadx",
        vec![
            vec![sym("imm-type"), "i32"],
            vec![sym("var"), ek],
            vec![sym("var"), slen],
            vec![sym("imm-i"), 1],
            vec![sym("imm-i"), 10]
        ],
        tail(y0)
    );
    let p1z = xa_air_h2l_emit_fresh(
        "i64",
        "l.zext",
        vec![vec![sym("imm-type"), "i64"], vec![sym("var"), head(p1)]],
        tail(p1)
    );
    let q1 = xa_air_h2l_emit_fresh(
        "i32",
        "l.loadx",
        vec![
            vec![sym("imm-type"), "i32"],
            k_op,
            vec![sym("var"), slen],
            vec![sym("imm-i"), 1],
            vec![sym("imm-i"), 10]
        ],
        tail(p1z)
    );
    let q1z = xa_air_h2l_emit_fresh(
        "i64",
        "l.zext",
        vec![vec![sym("imm-type"), "i64"], vec![sym("var"), head(q1)]],
        tail(q1)
    );
    let y1 = xa_air_h2l_emit_fresh(
        "i64",
        "l.xor",
        vec![vec![sym("var"), head(p1z)], vec![sym("var"), head(q1z)]],
        tail(q1z)
    );
    let d4 = xa_air_h2l_emit_fresh(
        "i64",
        "l.or",
        vec![vec![sym("var"), head(y0)], vec![sym("var"), head(y1)]],
        tail(y1)
    );
    let eq4 = xa_air_h2l_emit_fresh(
        "b1",
        "l.eq",
        vec![vec![sym("var"), head(d4)], vec![sym("imm-i"), 0]],
        tail(d4)
    );
    let s6 = {
        let __th_1 = tail(eq4);
        let __th_2 = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(eq4), hit, None, miss, None, src), __th_1);
        xa_air_h2l_open_blk(head(brlt4), None, None, __th_2)
    };
    let c0 = xa_air_h2l_emit_fresh("b1", "l.eq", vec![vec![sym("var"), slen], vec![sym("imm-i"), 0]], s6);
    let s7 = {
        let __th_1 = tail(c0);
        let __th_2 = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(c0), hit, None, head(br1), None, src), __th_1);
        xa_air_h2l_open_blk(head(br1), None, None, __th_2)
    };
    let e0 = xa_air_h2l_emit_fresh(
        "i8",
        "l.load",
        vec![vec![sym("imm-type"), "i8"], vec![sym("var"), ek], vec![sym("imm-i"), 14]],
        s7
    );
    let e0z = xa_air_h2l_emit_fresh(
        "i64",
        "l.zext",
        vec![vec![sym("imm-type"), "i64"], vec![sym("var"), head(e0)]],
        tail(e0)
    );
    let k0 = xa_air_h2l_emit_fresh(
        "i8",
        "l.load",
        vec![vec![sym("imm-type"), "i8"], k_op, vec![sym("imm-i"), 14]],
        tail(e0z)
    );
    let k0z = xa_air_h2l_emit_fresh(
        "i64",
        "l.zext",
        vec![vec![sym("imm-type"), "i64"], vec![sym("var"), head(k0)]],
        tail(k0)
    );
    let u0 = xa_air_h2l_emit_fresh(
        "i64",
        "l.xor",
        vec![vec![sym("var"), head(e0z)], vec![sym("var"), head(k0z)]],
        tail(k0z)
    );
    let e1 = xa_air_h2l_emit_fresh(
        "i8",
        "l.loadx",
        vec![
            vec![sym("imm-type"), "i8"],
            vec![sym("var"), ek],
            vec![sym("var"), slen],
            vec![sym("imm-i"), 1],
            vec![sym("imm-i"), 13]
        ],
        tail(u0)
    );
    let e1z = xa_air_h2l_emit_fresh(
        "i64",
        "l.zext",
        vec![vec![sym("imm-type"), "i64"], vec![sym("var"), head(e1)]],
        tail(e1)
    );
    let k1 = xa_air_h2l_emit_fresh(
        "i8",
        "l.loadx",
        vec![
            vec![sym("imm-type"), "i8"],
            k_op,
            vec![sym("var"), slen],
            vec![sym("imm-i"), 1],
            vec![sym("imm-i"), 13]
        ],
        tail(e1z)
    );
    let k1z = xa_air_h2l_emit_fresh(
        "i64",
        "l.zext",
        vec![vec![sym("imm-type"), "i64"], vec![sym("var"), head(k1)]],
        tail(k1)
    );
    let u1 = xa_air_h2l_emit_fresh(
        "i64",
        "l.xor",
        vec![vec![sym("var"), head(e1z)], vec![sym("var"), head(k1z)]],
        tail(k1z)
    );
    let mr = xa_air_h2l_emit_fresh("i64", "l.shr", vec![vec![sym("var"), slen], vec![sym("imm-i"), 1]], tail(u1));
    let em = xa_air_h2l_emit_fresh(
        "i8",
        "l.loadx",
        vec![
            vec![sym("imm-type"), "i8"],
            vec![sym("var"), ek],
            vec![sym("var"), head(mr)],
            vec![sym("imm-i"), 1],
            vec![sym("imm-i"), 14]
        ],
        tail(mr)
    );
    let emz = xa_air_h2l_emit_fresh(
        "i64",
        "l.zext",
        vec![vec![sym("imm-type"), "i64"], vec![sym("var"), head(em)]],
        tail(em)
    );
    let km = xa_air_h2l_emit_fresh(
        "i8",
        "l.loadx",
        vec![
            vec![sym("imm-type"), "i8"],
            k_op,
            vec![sym("var"), head(mr)],
            vec![sym("imm-i"), 1],
            vec![sym("imm-i"), 14]
        ],
        tail(emz)
    );
    let kmz = xa_air_h2l_emit_fresh(
        "i64",
        "l.zext",
        vec![vec![sym("imm-type"), "i64"], vec![sym("var"), head(km)]],
        tail(km)
    );
    let um = xa_air_h2l_emit_fresh(
        "i64",
        "l.xor",
        vec![vec![sym("var"), head(emz)], vec![sym("var"), head(kmz)]],
        tail(kmz)
    );
    let d1a = xa_air_h2l_emit_fresh(
        "i64",
        "l.or",
        vec![vec![sym("var"), head(u0)], vec![sym("var"), head(u1)]],
        tail(um)
    );
    let d1b = xa_air_h2l_emit_fresh(
        "i64",
        "l.or",
        vec![vec![sym("var"), head(d1a)], vec![sym("var"), head(um)]],
        tail(d1a)
    );
    let eq1 = xa_air_h2l_emit_fresh(
        "b1",
        "l.eq",
        vec![vec![sym("var"), head(d1b)], vec![sym("imm-i"), 0]],
        tail(d1b)
    );
    xa_air_h2l_close_blk(xa_air_h2l_br_term(head(eq1), hit, None, miss, None, src), tail(eq1))
}

/// Probe one HAMT root slot for hash `h-var` in `root`, with a direct full-node fast path (`bm == 0xffffffff`):
/// branches to `miss` on absent bit, `cold` on root collision, and `sub` (carrying `(subnode val)`) directly from
/// both full and sparse arms when bit 2 is set; returns `(leaf-entry-var . st)` in an open leaf block (tag-1 pair).
// local
fn xa_air_h2l_hamt_probe_slot(root: Val, h_var: Val, miss: Val, sub: Val, cold: Val, src: Val, st: Val) -> Val {
    let brfl = xa_air_h2l_fresh_blk(st);
    let brsp = xa_air_h2l_fresh_blk(tail(brfl));
    let brlf = xa_air_h2l_fresh_blk(tail(brsp));
    let evr = xa_air_h2l_fresh_val(tail(brlf));
    let flblk = head(brfl);
    let spblk = head(brsp);
    let lfblk = head(brlf);
    let ev = head(evr);
    let bmr = xa_air_h2l_emit_fresh(
        "i64",
        "l.load",
        vec![vec![sym("imm-type"), "i64"], vec![sym("var"), root], vec![sym("imm-i"), 3]],
        tail(evr)
    );
    let idx5 = xa_air_h2l_emit_fresh(
        "i64",
        "l.and",
        vec![vec![sym("var"), h_var], vec![sym("imm-i"), 31]],
        tail(bmr)
    );
    let fulp = xa_air_h2l_emit_fresh(
        "b1",
        "l.eq",
        vec![vec![sym("var"), head(bmr)], vec![sym("imm-i"), 4294967295]],
        tail(idx5)
    );
    let s0 = {
        let __th_1 = tail(fulp);
        let __th_2 = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(fulp), flblk, None, spblk, None, src), __th_1);
        xa_air_h2l_open_blk(flblk, None, None, __th_2)
    };
    let fent = xa_air_h2l_emit_fresh(
        "val",
        "l.loadx",
        vec![
            vec![sym("imm-type"), "val"],
            vec![sym("var"), root],
            vec![sym("var"), head(idx5)],
            vec![sym("imm-i"), 8],
            vec![sym("imm-i"), 11]
        ],
        s0
    );
    let few = xa_air_h2l_emit_fresh("i64", "l.val.bits", vec![vec![sym("var"), head(fent)]], tail(fent));
    let fsub = xa_air_h2l_emit_fresh(
        "i64",
        "l.and",
        vec![vec![sym("var"), head(few)], vec![sym("imm-i"), 4]],
        tail(few)
    );
    let fiss = xa_air_h2l_emit_fresh(
        "b1",
        "l.ne",
        vec![vec![sym("var"), head(fsub)], vec![sym("imm-i"), 0]],
        tail(fsub)
    );
    let s1 = {
        let __th_1 = tail(fiss);
        let __th_2 = xa_air_h2l_close_blk(
            xa_air_h2l_br_term(head(fiss), sub, vec![head(fent)], lfblk, vec![head(fent)], src),
            __th_1
        );
        xa_air_h2l_open_blk(spblk, None, None, __th_2)
    };
    let colr = xa_air_h2l_emit_fresh(
        "i64",
        "l.and",
        vec![vec![sym("var"), head(bmr)], vec![sym("imm-i"), 4294967296]],
        s1
    );
    let s2 = xa_air_h2l_guard("l.eq", vec![vec![sym("var"), head(colr)], vec![sym("imm-i"), 0]], cold, src, tail(colr));
    let bitr = xa_air_h2l_emit_fresh("i64", "l.shl", vec![vec![sym("imm-i"), 1], vec![sym("var"), head(idx5)]], s2);
    let pres = xa_air_h2l_emit_fresh(
        "i64",
        "l.and",
        vec![vec![sym("var"), head(bmr)], vec![sym("var"), head(bitr)]],
        tail(bitr)
    );
    let s3 = xa_air_h2l_guard("l.ne", vec![vec![sym("var"), head(pres)], vec![sym("imm-i"), 0]], miss, src, tail(pres));
    let msk = xa_air_h2l_emit_fresh("i64", "l.sub", vec![vec![sym("var"), head(bitr)], vec![sym("imm-i"), 1]], s3);
    let msd = xa_air_h2l_emit_fresh(
        "i64",
        "l.and",
        vec![vec![sym("var"), head(bmr)], vec![sym("var"), head(msk)]],
        tail(msk)
    );
    let slr = xa_air_h2l_emit_fresh("i64", "l.popcnt", vec![vec![sym("var"), head(msd)]], tail(msd));
    let sent = xa_air_h2l_emit_fresh(
        "val",
        "l.loadx",
        vec![
            vec![sym("imm-type"), "val"],
            vec![sym("var"), root],
            vec![sym("var"), head(slr)],
            vec![sym("imm-i"), 8],
            vec![sym("imm-i"), 11]
        ],
        tail(slr)
    );
    let sew = xa_air_h2l_emit_fresh("i64", "l.val.bits", vec![vec![sym("var"), head(sent)]], tail(sent));
    let ssub = xa_air_h2l_emit_fresh(
        "i64",
        "l.and",
        vec![vec![sym("var"), head(sew)], vec![sym("imm-i"), 4]],
        tail(sew)
    );
    let sislf = xa_air_h2l_emit_fresh(
        "b1",
        "l.eq",
        vec![vec![sym("var"), head(ssub)], vec![sym("imm-i"), 0]],
        tail(ssub)
    );
    let s4 = {
        let __th_1 = tail(sislf);
        let __th_2 = xa_air_h2l_close_blk(
            xa_air_h2l_br_term(head(sislf), lfblk, vec![head(sent)], sub, vec![head(sent)], src),
            __th_1
        );
        xa_air_h2l_open_blk(lfblk, vec![vec![ev, "val", None]], None, __th_2)
    };
    cons(ev, s4)
}

/// Close block `blk` with a runtime call `rtn args...` (cold when `cold-p`) rejoining `jblk` with its result.
// local
fn xa_air_h2l_call_join(blk: Val, rtn: Val, args: Val, cold_p: Val, jblk: Val, src: Val, st: Val) -> Val {
    let cr = xa_air_h2l_emit_fresh(
        "val",
        "call.rt",
        cons(vec![sym("imm-sym"), rtn], args),
        xa_air_h2l_open_blk(blk, None, (if al_truthy(&(cold_p)) { vec!["cold"] } else { None }), st)
    );
    xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, vec![head(cr)], src), tail(cr))
}

/// Close a non-cold sub-node continuation block `blk` (taking one `val` sub-node parameter) calling `rtn` with
/// `(subnode k-op h-var)` and jumping to `jblk` with its result.
// local
fn xa_air_h2l_sub_call_join(blk: Val, rtn: Val, k_op: Val, h_var: Val, jblk: Val, src: Val, st: Val) -> Val {
    let nvr = xa_air_h2l_fresh_val(st);
    let nv = head(nvr);
    let s0 = xa_air_h2l_open_blk(blk, vec![vec![nv, "val", None]], None, tail(nvr));
    let cr = xa_air_h2l_emit_fresh(
        "val",
        "call.rt",
        vec![vec![sym("imm-sym"), rtn], vec![sym("var"), nv], k_op, vec![sym("var"), h_var]],
        s0
    );
    xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, vec![head(cr)], src), tail(cr))
}

/// Inline 1-level HAMT root lookup for `h.map.get` with statically proven fixnum (`i64`) key, handing sub-nodes
/// directly to non-cold `rt_b_map_get_id_sub` with the already-computed hash.
pub fn xa_air_h2l_emit_map_get_fix(m_op: Val, k_op: Val, dst: Val, st: Val) -> Val {
    let src = xa_air_h2l_st_src(st);
    let bre = xa_air_h2l_fresh_blk(st);
    let brsub = xa_air_h2l_fresh_blk(tail(bre));
    let brs = xa_air_h2l_fresh_blk(tail(brsub));
    let brj = xa_air_h2l_fresh_blk(tail(brs));
    let eblk = head(bre);
    let subblk = head(brsub);
    let sblk = head(brs);
    let jblk = head(brj);
    let rootr = xa_air_h2l_emit_fresh(
        "val",
        "l.load",
        vec![vec![sym("imm-type"), "val"], m_op, vec![sym("imm-i"), 11]],
        tail(brj)
    );
    let rwr = xa_air_h2l_emit_fresh("i64", "l.val.bits", vec![vec![sym("var"), head(rootr)]], tail(rootr));
    let s0 = xa_air_h2l_guard("l.ne", vec![vec![sym("var"), head(rwr)], vec![sym("imm-i"), 7]], eblk, src, tail(rwr));
    let hr = xa_air_h2l_emit_fix_hash(k_op, s0);
    let pr = xa_air_h2l_hamt_probe_slot(head(rootr), head(hr), eblk, subblk, sblk, src, tail(hr));
    let ekr = xa_air_h2l_emit_fresh(
        "val",
        "l.load",
        vec![vec![sym("imm-type"), "val"], vec![sym("var"), head(pr)], vec![sym("imm-i"), 7]],
        tail(pr)
    );
    let ekwr = xa_air_h2l_emit_fresh("i64", "l.val.bits", vec![vec![sym("var"), head(ekr)]], tail(ekr));
    let kwr = xa_air_h2l_emit_fresh("i64", "l.val.bits", vec![k_op], tail(ekwr));
    let s1 = xa_air_h2l_guard("l.eq", vec![vec![sym("var"), head(ekwr)], vec![sym("var"), head(kwr)]], eblk, src, tail(kwr));
    let vr = xa_air_h2l_emit_fresh(
        "val",
        "l.load",
        vec![vec![sym("imm-type"), "val"], vec![sym("var"), head(pr)], vec![sym("imm-i"), 15]],
        s1
    );
    let s2 = {
        let __th_1 = tail(vr);
        let __th_2 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, vec![head(vr)], src), __th_1);
        let __th_3 = xa_air_h2l_const_join(eblk, vec![sym("imm-nil")], jblk, src, __th_2);
        let __th_4 = xa_air_h2l_sub_call_join(subblk, "rt_b_map_get_id_sub", k_op, head(hr), jblk, src, __th_3);
        xa_air_h2l_cold_call_join(sblk, "rt_b_map_get_raw", vec![m_op, k_op], jblk, src, __th_4)
    };
    xa_air_h2l_open_blk(jblk, vec![vec![dst, "val", None]], None, s2)
}

/// Inline 1-level HAMT root lookup for `h.map.get` with statically proven string key (short strings `<= 16B`,
/// unsandboxed); sub-nodes continue non-cold via `rt_b_map_get_str_sub` reusing the computed hash, while `> 16B`,
/// sandbox mode 2 and root collisions delegate cold to `rt_b_map_get_raw`.
pub fn xa_air_h2l_emit_map_get_str(m_op: Val, k_op: Val, dst: Val, st: Val) -> Val {
    let src = xa_air_h2l_st_src(st);
    let bre = xa_air_h2l_fresh_blk(st);
    let brsub = xa_air_h2l_fresh_blk(tail(bre));
    let brs = xa_air_h2l_fresh_blk(tail(brsub));
    let brv = xa_air_h2l_fresh_blk(tail(brs));
    let brj = xa_air_h2l_fresh_blk(tail(brv));
    let eblk = head(bre);
    let subblk = head(brsub);
    let sblk = head(brs);
    let vblk = head(brv);
    let jblk = head(brj);
    let rootr = xa_air_h2l_emit_fresh(
        "val",
        "l.load",
        vec![vec![sym("imm-type"), "val"], m_op, vec![sym("imm-i"), 11]],
        tail(brj)
    );
    let rwr = xa_air_h2l_emit_fresh("i64", "l.val.bits", vec![vec![sym("var"), head(rootr)]], tail(rootr));
    let s0 = xa_air_h2l_guard("l.ne", vec![vec![sym("var"), head(rwr)], vec![sym("imm-i"), 7]], eblk, src, tail(rwr));
    let sbm = xa_air_h2l_emit_fresh(
        "i64",
        "l.tc.load",
        vec![vec![sym("imm-type"), "i64"], vec![sym("imm-sym"), "sandbox"]],
        s0
    );
    let s1 = xa_air_h2l_guard("l.ne", vec![vec![sym("var"), head(sbm)], vec![sym("imm-i"), 2]], sblk, src, tail(sbm));
    let slr = xa_air_h2l_emit_fresh(
        "i64",
        "l.load",
        vec![vec![sym("imm-type"), "i64"], k_op, vec![sym("imm-i"), 6]],
        s1
    );
    let s2 = xa_air_h2l_guard("l.ule", vec![vec![sym("var"), head(slr)], vec![sym("imm-i"), 16]], sblk, src, tail(slr));
    let hr = xa_air_h2l_emit_str_hash16(k_op, head(slr), src, s2);
    let pr = xa_air_h2l_hamt_probe_slot(head(rootr), head(hr), eblk, subblk, sblk, src, tail(hr));
    let ekr = xa_air_h2l_emit_fresh(
        "val",
        "l.load",
        vec![vec![sym("imm-type"), "val"], vec![sym("var"), head(pr)], vec![sym("imm-i"), 7]],
        tail(pr)
    );
    let s3 = xa_air_h2l_emit_str_eq16(head(ekr), k_op, head(slr), vblk, eblk, src, tail(ekr));
    let s4 = xa_air_h2l_open_blk(vblk, None, None, s3);
    let vr = xa_air_h2l_emit_fresh(
        "val",
        "l.load",
        vec![vec![sym("imm-type"), "val"], vec![sym("var"), head(pr)], vec![sym("imm-i"), 15]],
        s4
    );
    let s5 = {
        let __th_1 = tail(vr);
        let __th_2 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, vec![head(vr)], src), __th_1);
        let __th_3 = xa_air_h2l_const_join(eblk, vec![sym("imm-nil")], jblk, src, __th_2);
        let __th_4 = xa_air_h2l_sub_call_join(subblk, "rt_b_map_get_str_sub", k_op, head(hr), jblk, src, __th_3);
        xa_air_h2l_cold_call_join(sblk, "rt_b_map_get_raw", vec![m_op, k_op], jblk, src, __th_4)
    };
    xa_air_h2l_open_blk(jblk, vec![vec![dst, "val", None]], None, s5)
}

/// Inline 1-level HAMT root lookup for `h.map.get` when map kind is known: symbol-only when `known-sym`, else
/// dispatches both tag-3 symbol and tag-0 fixnum keys into the shared 1-level probe; sub-nodes continue non-cold
/// via `rt_b_map_get_id_sub` reusing the computed hash.
pub fn xa_air_h2l_emit_map_get(m_op: Val, k_op: Val, known_sym: Val, dst: Val, st: Val) -> Val {
    let src = xa_air_h2l_st_src(st);
    let bre = xa_air_h2l_fresh_blk(st);
    let brh = xa_air_h2l_fresh_blk(tail(bre));
    let brsub = xa_air_h2l_fresh_blk(tail(brh));
    let brs = xa_air_h2l_fresh_blk(tail(brsub));
    let brj = xa_air_h2l_fresh_blk(tail(brs));
    let eblk = head(bre);
    let hblk = head(brh);
    let subblk = head(brsub);
    let sblk = head(brs);
    let jblk = head(brj);
    let hvr = (if al_truthy(&(known_sym)) { cons(None, tail(brj)) } else { xa_air_h2l_fresh_val(tail(brj)) });
    let rootr = xa_air_h2l_emit_fresh(
        "val",
        "l.load",
        vec![vec![sym("imm-type"), "val"], m_op, vec![sym("imm-i"), 11]],
        tail(hvr)
    );
    let root = head(rootr);
    let rwr = xa_air_h2l_emit_fresh("i64", "l.val.bits", vec![vec![sym("var"), root]], tail(rootr));
    let ier = xa_air_h2l_emit_fresh(
        "b1",
        "l.eq",
        vec![vec![sym("var"), head(rwr)], vec![sym("imm-i"), 7]],
        tail(rwr)
    );
    let st1 = if al_truthy(&(known_sym)) {
        xa_air_h2l_close_blk(xa_air_h2l_br_term(head(ier), eblk, None, hblk, None, src), tail(ier))
    } else {
        {
            let brc = xa_air_h2l_fresh_blk(tail(ier));
            let brsy = xa_air_h2l_fresh_blk(tail(brc));
            let brf = xa_air_h2l_fresh_blk(tail(brsy));
            let brf2 = xa_air_h2l_fresh_blk(tail(brf));
            let s0 = {
                let __th_1 = tail(brf2);
                let __th_2 = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(ier), eblk, None, head(brc), None, src), __th_1);
                xa_air_h2l_open_blk(head(brc), None, None, __th_2)
            };
            let kwr = xa_air_h2l_emit_fresh("i64", "l.val.bits", vec![k_op], s0);
            let ktg = xa_air_h2l_emit_fresh(
                "i64",
                "l.and",
                vec![vec![sym("var"), head(kwr)], vec![sym("imm-i"), 7]],
                tail(kwr)
            );
            let isr = xa_air_h2l_emit_fresh(
                "b1",
                "l.eq",
                vec![vec![sym("var"), head(ktg)], vec![sym("imm-i"), 3]],
                tail(ktg)
            );
            let s1 = {
                let __th_1 = tail(isr);
                let __th_2 = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(isr), head(brsy), None, head(brf), None, src), __th_1);
                xa_air_h2l_open_blk(head(brsy), None, None, __th_2)
            };
            let sh = xa_air_h2l_emit_fresh(
                "i64",
                "l.load",
                vec![vec![sym("imm-type"), "i64"], k_op, vec![sym("imm-i"), 13]],
                s1
            );
            let s2 = {
                let __th_1 = tail(sh);
                let __th_2 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(hblk, vec![head(sh)], src), __th_1);
                xa_air_h2l_open_blk(head(brf), None, None, __th_2)
            };
            let ifr = xa_air_h2l_emit_fresh("b1", "l.eq", vec![vec![sym("var"), head(ktg)], vec![sym("imm-i"), 0]], s2);
            let s3 = {
                let __th_1 = tail(ifr);
                let __th_2 = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(ifr), head(brf2), None, sblk, None, src), __th_1);
                xa_air_h2l_open_blk(head(brf2), None, None, __th_2)
            };
            let fh = xa_air_h2l_emit_fix_hash(k_op, s3);
            xa_air_h2l_close_blk(xa_air_h2l_jump_term(hblk, vec![head(fh)], src), tail(fh))
        }
    };
    let st2 = xa_air_h2l_open_blk(
        hblk,
        (if al_truthy(&(known_sym)) { None } else { vec![vec![head(hvr), "i64", None]] }),
        None,
        st1
    );
    let hr = if al_truthy(&(known_sym)) {
        xa_air_h2l_emit_fresh(
            "i64",
            "l.load",
            vec![vec![sym("imm-type"), "i64"], k_op, vec![sym("imm-i"), 13]],
            st2
        )
    } else {
        cons(head(hvr), st2)
    };
    let pr = xa_air_h2l_hamt_probe_slot(root, head(hr), eblk, subblk, sblk, src, tail(hr));
    let ekr = xa_air_h2l_emit_fresh(
        "val",
        "l.load",
        vec![vec![sym("imm-type"), "val"], vec![sym("var"), head(pr)], vec![sym("imm-i"), 7]],
        tail(pr)
    );
    let ekwr = xa_air_h2l_emit_fresh("i64", "l.val.bits", vec![vec![sym("var"), head(ekr)]], tail(ekr));
    let kwr2 = xa_air_h2l_emit_fresh("i64", "l.val.bits", vec![k_op], tail(ekwr));
    let st3 = xa_air_h2l_guard("l.eq", vec![vec![sym("var"), head(ekwr)], vec![sym("var"), head(kwr2)]], eblk, src, tail(kwr2));
    let vr = xa_air_h2l_emit_fresh(
        "val",
        "l.load",
        vec![vec![sym("imm-type"), "val"], vec![sym("var"), head(pr)], vec![sym("imm-i"), 15]],
        st3
    );
    let st4 = {
        let __th_1 = tail(vr);
        let __th_2 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, vec![head(vr)], src), __th_1);
        let __th_3 = xa_air_h2l_const_join(eblk, vec![sym("imm-nil")], jblk, src, __th_2);
        let __th_4 = xa_air_h2l_sub_call_join(subblk, "rt_b_map_get_id_sub", k_op, head(hr), jblk, src, __th_3);
        xa_air_h2l_call_join(sblk, (if al_truthy(&(known_sym)) { "rt_b_map_get_sym_raw" } else { "rt_b_map_get_raw" }), vec![m_op, k_op], known_sym, jblk, src, __th_4)
    };
    xa_air_h2l_open_blk(jblk, vec![vec![dst, "val", None]], None, st4)
}

/// Probe one HAMT level inline for symbol key `k-op` in the non-empty root node `root` (the `h.map.get` fast path): a
/// collision node or a sub-node entry branches to `cold`, an absent bitmap bit or a different leaf key to `miss`. On a
/// hit the block stays open and the result is `(leaf-entry-var . st)`.
// local
fn xa_air_h2l_hamt_probe1(root: Val, k_op: Val, miss: Val, cold: Val, src: Val, st: Val) -> Val {
    let hr = xa_air_h2l_emit_fresh(
        "i64",
        "l.load",
        vec![vec![sym("imm-type"), "i64"], k_op, vec![sym("imm-i"), 13]],
        st
    );
    let bmr = xa_air_h2l_emit_fresh(
        "i64",
        "l.load",
        vec![vec![sym("imm-type"), "i64"], vec![sym("var"), root], vec![sym("imm-i"), 3]],
        tail(hr)
    );
    let colr = xa_air_h2l_emit_fresh(
        "i64",
        "l.and",
        vec![vec![sym("var"), head(bmr)], vec![sym("imm-i"), 4294967296]],
        tail(bmr)
    );
    let s1 = xa_air_h2l_guard("l.eq", vec![vec![sym("var"), head(colr)], vec![sym("imm-i"), 0]], cold, src, tail(colr));
    let idx5r = xa_air_h2l_emit_fresh("i64", "l.and", vec![vec![sym("var"), head(hr)], vec![sym("imm-i"), 31]], s1);
    let bitr = xa_air_h2l_emit_fresh(
        "i64",
        "l.shl",
        vec![vec![sym("imm-i"), 1], vec![sym("var"), head(idx5r)]],
        tail(idx5r)
    );
    let presr = xa_air_h2l_emit_fresh(
        "i64",
        "l.and",
        vec![vec![sym("var"), head(bmr)], vec![sym("var"), head(bitr)]],
        tail(bitr)
    );
    let s2 = xa_air_h2l_guard("l.ne", vec![vec![sym("var"), head(presr)], vec![sym("imm-i"), 0]], miss, src, tail(presr));
    let maskr = xa_air_h2l_emit_fresh("i64", "l.sub", vec![vec![sym("var"), head(bitr)], vec![sym("imm-i"), 1]], s2);
    let maskedr = xa_air_h2l_emit_fresh(
        "i64",
        "l.and",
        vec![vec![sym("var"), head(bmr)], vec![sym("var"), head(maskr)]],
        tail(maskr)
    );
    let slotr = xa_air_h2l_emit_fresh("i64", "l.popcnt", vec![vec![sym("var"), head(maskedr)]], tail(maskedr));
    let entr = xa_air_h2l_emit_fresh(
        "val",
        "l.loadx",
        vec![
            vec![sym("imm-type"), "val"],
            vec![sym("var"), root],
            vec![sym("var"), head(slotr)],
            vec![sym("imm-i"), 8],
            vec![sym("imm-i"), 11]
        ],
        tail(slotr)
    );
    let ewr = xa_air_h2l_emit_fresh("i64", "l.val.bits", vec![vec![sym("var"), head(entr)]], tail(entr));
    let etgr = xa_air_h2l_emit_fresh(
        "i64",
        "l.and",
        vec![vec![sym("var"), head(ewr)], vec![sym("imm-i"), 7]],
        tail(ewr)
    );
    let s3 = xa_air_h2l_guard("l.eq", vec![vec![sym("var"), head(etgr)], vec![sym("imm-i"), 1]], cold, src, tail(etgr));
    let ekr = xa_air_h2l_emit_fresh(
        "val",
        "l.load",
        vec![vec![sym("imm-type"), "val"], vec![sym("var"), head(entr)], vec![sym("imm-i"), 7]],
        s3
    );
    let ekwr = xa_air_h2l_emit_fresh("i64", "l.val.bits", vec![vec![sym("var"), head(ekr)]], tail(ekr));
    let kwr = xa_air_h2l_emit_fresh("i64", "l.val.bits", vec![k_op], tail(ekwr));
    let s4 = xa_air_h2l_guard("l.eq", vec![vec![sym("var"), head(ekwr)], vec![sym("var"), head(kwr)]], miss, src, tail(kwr));
    cons(head(entr), s4)
}

/// Enter the inline map probe: unless proven, guard the map receiver (tag 5, subtag 168) and the symbol key (tag 3)
/// into `full`; an empty root goes to `miss`. Returns `(root-var . st)` with the probe block open.
// local
fn xa_air_h2l_hamt_enter(m_op: Val, k_op: Val, known_map: Val, known_sym: Val, miss: Val, full: Val, src: Val, st: Val) -> Val {
    let s1 = if al_truthy(&(known_map)) {
        st
    } else {
        xa_air_h2l_emit_subtag_guard(m_op, 168, full, src, st)
    };
    let s2 = if al_truthy(&(known_sym)) {
        s1
    } else {
        {
            let kwr = xa_air_h2l_emit_fresh("i64", "l.val.bits", vec![k_op], s1);
            let ktr = xa_air_h2l_emit_fresh(
                "i64",
                "l.and",
                vec![vec![sym("var"), head(kwr)], vec![sym("imm-i"), 7]],
                tail(kwr)
            );
            xa_air_h2l_guard("l.eq", vec![vec![sym("var"), head(ktr)], vec![sym("imm-i"), 3]], full, src, tail(ktr))
        }
    };
    let rootr = xa_air_h2l_emit_fresh(
        "val",
        "l.load",
        vec![vec![sym("imm-type"), "val"], m_op, vec![sym("imm-i"), 11]],
        s2
    );
    let rwr = xa_air_h2l_emit_fresh("i64", "l.val.bits", vec![vec![sym("var"), head(rootr)]], tail(rootr));
    let s3 = xa_air_h2l_guard("l.ne", vec![vec![sym("var"), head(rwr)], vec![sym("imm-i"), 7]], miss, src, tail(rwr));
    cons(head(rootr), s3)
}

/// Close the open block with a cold runtime call `rtn args...` that rejoins `jblk` with its result.
// local
fn xa_air_h2l_cold_call_join(blk: Val, rtn: Val, args: Val, jblk: Val, src: Val, st: Val) -> Val {
    let cr = xa_air_h2l_emit_fresh(
        "val",
        "call.rt",
        cons(vec![sym("imm-sym"), rtn], args),
        xa_air_h2l_open_blk(blk, None, vec!["cold"], st)
    );
    xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, vec![head(cr)], src), tail(cr))
}

/// Open `blk`, emit `h.const` operand `cop` and jump to `jblk` with it.
// local
fn xa_air_h2l_const_join(blk: Val, cop: Val, jblk: Val, src: Val, st: Val) -> Val {
    let cr = xa_air_h2l_emit_fresh("val", "h.const", vec![cop], xa_air_h2l_open_blk(blk, None, None, st));
    xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, vec![head(cr)], src), tail(cr))
}

/// Lower `has`/`map-has` (`call.rt rt_b_map_has m k`) inline with the one-level HAMT probe of `h.map.get`: t on a leaf
/// hit, nil for an empty map, an absent bit or another leaf key. An unproven non-map receiver or non-symbol key re-runs
/// `rt_b_map_has` cold (its exact result or error); a collision node or deeper level takes `rt_b_map_has_sym_raw`.
pub fn xa_air_h2l_emit_map_has(m_op: Val, k_op: Val, known_map: Val, known_sym: Val, dst: Val, st: Val) -> Val {
    let src = xa_air_h2l_st_src(st);
    let brn = xa_air_h2l_fresh_blk(st);
    let brc = xa_air_h2l_fresh_blk(tail(brn));
    let brf = if (al_truthy(&(known_map)) && al_truthy(&(known_sym))) {
        cons(None, tail(brc))
    } else {
        xa_air_h2l_fresh_blk(tail(brc))
    };
    let brj = xa_air_h2l_fresh_blk(tail(brf));
    let jblk = head(brj);
    let er = xa_air_h2l_hamt_enter(m_op, k_op, known_map, known_sym, head(brn), head(brf), src, tail(brj));
    let pr = xa_air_h2l_hamt_probe1(head(er), k_op, head(brn), head(brc), src, tail(er));
    let tr = xa_air_h2l_emit_fresh("val", "h.const", vec![vec![sym("imm-t")]], tail(pr));
    let st1 = {
        let __th_1 = tail(tr);
        let __th_2 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, vec![head(tr)], src), __th_1);
        let __th_3 = xa_air_h2l_const_join(head(brn), vec![sym("imm-nil")], jblk, src, __th_2);
        xa_air_h2l_cold_call_join(head(brc), "rt_b_map_has_sym_raw", vec![m_op, k_op], jblk, src, __th_3)
    };
    let st2 = if head(brf).is_none() {
        st1
    } else {
        xa_air_h2l_cold_call_join(head(brf), "rt_b_map_has", vec![m_op, k_op], jblk, src, st1)
    };
    xa_air_h2l_open_blk(jblk, vec![vec![dst, "val", None]], None, st2)
}

/// Lower a call to the embedded stdlib `get-or`/`map-get-or` (marked `std-getor` by `xa-air-l-std-getor-p`) inline: the
/// default is already evaluated, a one-level leaf hit returns its stored value (a present nil stays nil) and an empty
/// map, absent bit or other leaf key returns the default. A collision node or deeper level takes the cold
/// `rt_b_map_get_sym_raw` and keeps a non-nil result; an unproven receiver or key, or a nil deep result (absent or
/// present-nil), re-runs the original call, so errors keep the callee's exact behavior.
pub fn xa_air_h2l_emit_get_or(callee: Val, m_op: Val, k_op: Val, d_op: Val, known_map: Val, known_sym: Val, dst: Val, attrs: Val, st: Val) -> Val {
    let src = xa_air_h2l_st_src(st);
    let brm = xa_air_h2l_fresh_blk(st);
    let brd = xa_air_h2l_fresh_blk(tail(brm));
    let brc = xa_air_h2l_fresh_blk(tail(brd));
    let brj = xa_air_h2l_fresh_blk(tail(brc));
    let jblk = head(brj);
    let er = xa_air_h2l_hamt_enter(m_op, k_op, known_map, known_sym, head(brm), head(brc), src, tail(brj));
    let pr = xa_air_h2l_hamt_probe1(head(er), k_op, head(brm), head(brd), src, tail(er));
    let vr = xa_air_h2l_emit_fresh(
        "val",
        "l.load",
        vec![vec![sym("imm-type"), "val"], vec![sym("var"), head(pr)], vec![sym("imm-i"), 15]],
        tail(pr)
    );
    let st1 = {
        let __th_1 = tail(vr);
        let __th_2 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, vec![head(vr)], src), __th_1);
        let __th_3 = xa_air_h2l_open_blk(head(brm), None, None, __th_2);
        let __th_4 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, vec![xa_air_v_op_arg1(d_op)], src), __th_3);
        xa_air_h2l_open_blk(head(brd), None, vec!["cold"], __th_4)
    };
    let dr = xa_air_h2l_emit_fresh(
        "val",
        "call.rt",
        vec![vec![sym("imm-sym"), "rt_b_map_get_sym_raw"], m_op, k_op],
        st1
    );
    let dwr = xa_air_h2l_emit_fresh("i64", "l.val.bits", vec![vec![sym("var"), head(dr)]], tail(dr));
    let dnr = xa_air_h2l_emit_fresh(
        "b1",
        "l.ne",
        vec![vec![sym("var"), head(dwr)], vec![sym("imm-i"), 7]],
        tail(dwr)
    );
    let st2 = {
        let __th_1 = tail(dnr);
        let __th_2 = xa_air_h2l_close_blk(
            xa_air_h2l_br_term(head(dnr), jblk, vec![head(dr)], head(brc), None, src),
            __th_1
        );
        xa_air_h2l_open_blk(head(brc), None, vec!["cold"], __th_2)
    };
    let cv = xa_air_h2l_fresh_val(st2);
    let __th_1 = xa_air_h2l_emit(
        vec![vec![head(cv), "val"]],
        "call",
        vec![vec![sym("imm-sym"), callee], m_op, k_op, d_op],
        xa_air_h2l_drop_attr(attrs, "std-getor"),
        tail(cv)
    );
    let __th_2 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, vec![head(cv)], src), __th_1);
    xa_air_h2l_open_blk(jblk, vec![vec![dst, "val", None]], None, __th_2)
}

/// `attrs` without the entries keyed `k` (order kept).
pub fn xa_air_h2l_drop_attr(attrs: Val, k: Val) -> Val {
    xa_air_h2l_drop_attr_loop(attrs, k, None)
}

/// Tail-recursive worker of `xa-air-h2l-drop-attr`, accumulating kept entries in reverse.
pub fn xa_air_h2l_drop_attr_loop(attrs: Val, k: Val, acc: Val) -> Val {
    if attrs.is_none() {
        reverse(acc)
    } else if (pairp(head(attrs)) && (head(head(attrs)) == k)) {
        xa_air_h2l_drop_attr_loop(tail(attrs), k, acc)
    } else {
        xa_air_h2l_drop_attr_loop(tail(attrs), k, cons(head(attrs), acc))
    }
}

/// Callee name of a `call` the stdlib `get-or` fast path can lower (three variable `val` arguments, one `val` result,
/// the `std-getor` attribute AST lowering puts on calls to the unshadowed stdlib body, a receiver/key that may be a
/// map/symbol), else nil.
pub fn xa_air_h2l_getor_callee(args: Val, dsts: Val, attrs: Val, valtbl: Val, blocks: Val, st: Val) -> Val {
    let cn = if (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym"))) {
        xa_air_v_op_arg1(head(args)).to_string()
    } else {
        ""
    };
    if (((cn == "get-or") || (cn == "map-get-or")) &&
        (xa_list_len(args) == 4) &&
        pairp(dsts) &&
        tail(dsts).is_none() &&
        (xa_air_v_dst_type(head(dsts)).is_none() || (xa_air_v_dst_type(head(dsts)) == "val")) &&
        al_eq(xa_air_v_op_tag(nth(1, args)), sym("var")) &&
        al_eq(xa_air_v_op_tag(nth(2, args)), sym("var")) &&
        al_eq(xa_air_v_op_tag(nth(3, args)), sym("var")) &&
        (xa_air_v_op_type(nth(1, args), valtbl) == "val") &&
        (xa_air_v_op_type(nth(2, args), valtbl) == "val") &&
        (xa_air_v_op_type(nth(3, args), valtbl) == "val") &&
        (!((xa_air_v_get_attr(attrs, "std-getor")).is_none())) &&
        al_truthy(&(xa_air_h2l_op_may_be_kind_p(nth(1, args), xa_air_h2l_st_kmap(st), valtbl, blocks, "map"))) &&
        al_truthy(&(xa_air_h2l_op_may_be_kind_p(nth(2, args), xa_air_h2l_st_kmap(st), valtbl, blocks, "symbol")))) {
        cn
    } else {
        None
    }
}

/// Resolve receiver/key facts for a stdlib `get-or` call and lower it with `xa-air-h2l-emit-get-or`.
pub fn xa_air_h2l_lower_get_or(cn: Val, dsts: Val, args: Val, attrs: Val, st: Val) -> Val {
    let kmap = xa_air_h2l_st_kmap(st);
    let km = xa_air_h2l_op_is_kind_p(nth(1, args), kmap, "map");
    let ks = al_or(
        xa_air_h2l_op_is_kind_p(nth(2, args), kmap, "symbol"),
        || xa_air_h2l_op_is_kind_p(nth(2, args), kmap, "sym")
    );
    xa_air_h2l_emit_get_or(cn, nth(1, args), nth(2, args), nth(3, args), km, ks, nth(0, head(dsts)), attrs, st)
}

/// Inline f64 math, comparisons & box/unbox
/// Map binary f64 runtime builtin names (`rt_b_f64_{add,sub,mul,div}`) to their AIR-L floating-point opcodes.
pub fn xa_air_h2l_f64_bin_lop(rtn: Val) -> Val {
    if (rtn == "rt_b_f64_add") {
        "l.fadd"
    } else if (rtn == "rt_b_f64_sub") {
        "l.fsub"
    } else if (rtn == "rt_b_f64_mul") {
        "l.fmul"
    } else if (rtn == "rt_b_f64_div") {
        "l.fdiv"
    } else {
        None
    }
}

/// Find a contractible product used exactly once, counting edge arguments and terminators too.
pub fn xa_air_h2l_contract_mul(a: Val, uses: Val, fn_: Val) -> Val {
    if (al_eq(xa_air_v_op_tag(a), sym("var")) && (uses.get(nth(1, a)) == 1)) {
        let site = xa_air_opt_licm_site(nth(1, a), xa_air_fn_valtbl(fn_), xa_air_fn_blocks(fn_));
        let ins = nth(1, site);
        if (al_truthy(&(ins)) && (xa_air_inst_op(ins).to_string() == "l.fmul")) {
            xa_air_inst_args(ins)
        } else {
            None
        }
    } else {
        None
    }
}

/// Replace only add or subtract of a single-use product. FMSUB is c - a*b, never a*b - c.
pub fn xa_air_h2l_contract_inst(ins: Val, uses: Val, fn_: Val) -> Val {
    let op = xa_air_inst_op(ins).to_string();
    if ((op == "l.fadd") || (op == "l.fsub")) {
        let as_ = xa_air_inst_args(ins);
        let a = head(as_);
        let b = nth(1, as_);
        let left = (if (op == "l.fadd") { xa_air_h2l_contract_mul(a, uses, fn_) } else { None });
        let right = (if al_truthy(&(left)) { None } else { xa_air_h2l_contract_mul(b, uses, fn_) });
        let mp = (if al_truthy(&(left)) { left } else { right });
        if al_truthy(&(mp)) {
            xa_air_mk_inst(
                xa_air_inst_dsts(ins),
                (if (op == "l.fadd") { "l.fma" } else { "l.fmsub" }),
                vec![nth(0, mp), nth(1, mp), (if al_truthy(&(left)) { b } else { a })],
                xa_air_inst_facts(ins),
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            )
        } else {
            ins
        }
    } else {
        ins
    }
}

/// Rewrite arithmetic sites in one block using the original SSA graph and use counts.
pub fn xa_air_h2l_contract_insts(is: Val, i: i64, n: i64, uses: Val, fn_: Val, acc: Val) -> Val {
    if (i == n) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        xa_air_h2l_contract_insts(is, al_wrap((i + 1)), n, uses, fn_, cons(xa_air_h2l_contract_inst(al_vec_ref(is, i), uses, fn_), acc))
    }
}

/// Keep CFG and block parameters unchanged while contracting arithmetic sites.
pub fn xa_air_h2l_contract_blks(bs: Val, i: i64, n: i64, uses: Val, fn_: Val, acc: Val) -> Val {
    if (i == n) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let b = al_vec_ref(bs, i);
        let is = xa_air_blk_insts(b);
        xa_air_h2l_contract_blks(bs, al_wrap((i + 1)), n, uses, fn_, cons(
            xa_air_mk_blk(
                i,
                xa_air_blk_name(b),
                xa_air_blk_params(b),
                xa_air_h2l_contract_insts(is, 0, is.len(), uses, fn_, None),
                xa_air_blk_term(b),
                xa_air_blk_attrs(b)
            ),
            acc
        ))
    }
}

/// Contract before AIR-L optimization, so the scalar remainder and optimized vector lanes agree.
pub fn xa_air_h2l_contract_fn(fn_: Val) -> Val {
    if al_truthy(&(xa_air_v_has_attr_p(xa_air_fn_attrs(fn_), "fp-contract-fast"))) {
        let bs = xa_air_fn_blocks(fn_);
        let n = bs.len();
        let uses = xa_air_opt_count_uses_blks(bs, 0, n, HashMap::new());
        xa_air_opt_rebuild_fn_bi(
            fn_,
            xa_air_h2l_contract_blks(bs, 0, n, uses, fn_, None),
            xa_air_fn_blkidx(fn_)
        )
    } else {
        fn_
    }
}

/// A typed FMA call can inline without changing runtime coercions or type errors.
pub fn xa_air_h2l_fma_inline_p(cname: Val, args: Val, orig: Val, kmap: Val) -> Val {
    if ((cname == "rt_b_f64_fma") || (cname == "rt_b_f32_fma")) {
        if (xa_list_len(args) == 4) {
            xa_air_h2l_fma_known_p(tail(args), tail(orig), kmap)
        } else {
            None
        }
    } else {
        None
    }
}

/// Check both the original and substituted names for the f64 proofs used by the raw FMA path.
pub fn xa_air_h2l_fma_known_p(args: Val, orig: Val, kmap: Val) -> Val {
    if args.is_none() {
        true
    } else {
        if al_truthy(&(al_or(
                xa_air_h2l_op_is_kind_p(head(orig), kmap, "f64"),
                || xa_air_h2l_op_is_kind_p(head(args), kmap, "f64")
            ))) {
            xa_air_h2l_fma_known_p(tail(args), tail(orig), kmap)
        } else {
            None
        }
    }
}

/// Let each proven float input reach an inline FMA unboxed where its raw definition dominates.
pub fn xa_air_h2l_mark_fma_args(args: Val, orig: Val, b: Val, def_blk: Val, kmap: Val, pbox: Val, must_box: Val) -> Val {
    if args.is_none() {
        must_box
    } else {
        xa_air_h2l_mark_fma_args(tail(args), tail(orig), b, def_blk, kmap, pbox, xa_air_h2l_mark_f64_arg(head(args), head(orig), b, None, None, None, def_blk, kmap, pbox, must_box))
    }
}

/// Map f64 comparison runtime builtin names (`rt_b_f64_{lt,gt,eq}`) to ordered `l.fcmp` predicates
/// (`olt`/`ogt`/`oeq`).
pub fn xa_air_h2l_f64_cmp_pred(rtn: Val) -> Val {
    if (rtn == "rt_b_f64_lt") {
        "olt"
    } else if (rtn == "rt_b_f64_gt") {
        "ogt"
    } else if (rtn == "rt_b_f64_eq") {
        "oeq"
    } else {
        None
    }
}

/// Look up whether a boxed `val` operand has an already-live unboxed `f64` SSA register in the current
/// block's `f64-unbox-map`.
pub fn xa_air_h2l_lookup_unboxed_f64(x_op: Val, st: Val) -> Val {
    if al_eq(xa_air_v_op_tag(x_op), sym("var")) {
        xa_sb_get_val(xa_air_v_op_arg1(x_op), xa_air_h2l_st_f64map(st))
    } else {
        None
    }
}

/// Obtain an unboxed `f64` SSA value by reusing `f64-unbox-map`, directly loading offset 3 if known-f64,
/// or checking tag 5 / subtag 216 before loading.
pub fn xa_air_h2l_unbox_f64_chk(x_op: Val, known_f64: Val, fail_blk: Val, src: Val, st: Val) -> Val {
    let uv = xa_air_h2l_lookup_unboxed_f64(x_op, st);
    if (!uv.is_none()) {
        cons(uv, st)
    } else if al_truthy(&(known_f64)) {
        xa_air_h2l_emit_fresh(
            "f64",
            "l.load",
            vec![vec![sym("imm-type"), "f64"], x_op, vec![sym("imm-i"), 3]],
            st
        )
    } else {
        let wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", vec![x_op], st);
        let tgr = xa_air_h2l_emit_fresh(
            "i64",
            "l.and",
            vec![vec![sym("var"), head(wr)], vec![sym("imm-i"), 7]],
            tail(wr)
        );
        let i5r = xa_air_h2l_emit_fresh(
            "b1",
            "l.eq",
            vec![vec![sym("var"), head(tgr)], vec![sym("imm-i"), 5]],
            tail(tgr)
        );
        let brh = xa_air_h2l_fresh_blk(tail(i5r));
        let hblk = head(brh);
        let bro = xa_air_h2l_fresh_blk(tail(brh));
        let oblk = head(bro);
        let st1 = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(i5r), hblk, None, fail_blk, None, src), tail(bro));
        let st2 = xa_air_h2l_open_blk(hblk, None, None, st1);
        let hdrr = xa_air_h2l_emit_fresh(
            "i64",
            "l.load",
            vec![vec![sym("imm-type"), "i64"], x_op, vec![sym("imm-i"), -5]],
            st2
        );
        let subr = xa_air_h2l_emit_fresh(
            "i64",
            "l.and",
            vec![vec![sym("var"), head(hdrr)], vec![sym("imm-i"), 248]],
            tail(hdrr)
        );
        let isr = xa_air_h2l_emit_fresh(
            "b1",
            "l.eq",
            vec![vec![sym("var"), head(subr)], vec![sym("imm-i"), 216]],
            tail(subr)
        );
        let __th_1 = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(isr), oblk, None, fail_blk, None, src), tail(isr));
        let __th_2 = xa_air_h2l_open_blk(oblk, None, None, __th_1);
        xa_air_h2l_emit_fresh(
            "f64",
            "l.load",
            vec![vec![sym("imm-type"), "f64"], x_op, vec![sym("imm-i"), 3]],
            __th_2
        )
    }
}

/// Box an `f64` SSA value into a 16-byte tag-5/header-4312 heap object, recording it in `f64-unbox-map`
/// and skipping allocation when in `elide-box-set`.
pub fn xa_air_h2l_box_f64_to(fvar: Val, dst: Val, facts: Val, attrs: Val, st: Val) -> Val {
    if dst.is_none() {
        let pr = xa_air_h2l_emit_fresh("ptr", "l.alloc", vec![vec![sym("imm-i"), 16], vec![sym("imm-i"), 4312]], st);
        let p = head(pr);
        let st1 = xa_air_h2l_emit(
            None,
            "l.store",
            vec![
                vec![sym("imm-type"), "f64"],
                vec![sym("var"), p],
                vec![sym("imm-i"), 8],
                vec![sym("var"), fvar]
            ],
            None,
            tail(pr)
        );
        xa_air_h2l_emit_fresh("val", "l.tag", vec![vec![sym("var"), p], vec![sym("imm-i"), 5]], st1)
    } else {
        let st_rec = xa_air_h2l_st_set_f64map(st, xa_sb_put(dst, fvar, xa_air_h2l_st_f64map(st)));
        if al_truthy(&(xa_sb_has_p(dst, xa_air_h2l_st_elidebox(st_rec)))) {
            cons(dst, st_rec)
        } else {
            let pr = xa_air_h2l_emit_fresh(
                "ptr",
                "l.alloc",
                vec![vec![sym("imm-i"), 16], vec![sym("imm-i"), 4312]],
                st_rec
            );
            let p = head(pr);
            let st1 = xa_air_h2l_emit(
                None,
                "l.store",
                vec![
                    vec![sym("imm-type"), "f64"],
                    vec![sym("var"), p],
                    vec![sym("imm-i"), 8],
                    vec![sym("var"), fvar]
                ],
                None,
                tail(pr)
            );
            cons(
                dst,
                xa_air_h2l_emit_facts(
                    vec![vec![dst, "val"]],
                    "l.tag",
                    vec![vec![sym("var"), p], vec![sym("imm-i"), 5]],
                    facts,
                    attrs,
                    st1
                )
            )
        }
    }
}

/// Lower `(f64 x)` on a known fixnum via `l.cvt.f64.i64` followed by (potentially elided) f64 boxing.
pub fn xa_air_h2l_emit_f64_from_fix(x_op: Val, a_const: Val, dst: Val, facts: Val, attrs: Val, st: Val) -> Val {
    let fr = if (!a_const.is_none()) {
        xa_air_h2l_emit_fresh("f64", "l.cvt.f64.i64", vec![vec![sym("imm-i"), tail(a_const)]], st)
    } else {
        {
            let wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", vec![x_op], st);
            let sr = xa_air_h2l_emit_fresh(
                "i64",
                "l.sar",
                vec![vec![sym("var"), head(wr)], vec![sym("imm-i"), 3]],
                tail(wr)
            );
            xa_air_h2l_emit_fresh("f64", "l.cvt.f64.i64", vec![vec![sym("var"), head(sr)]], tail(sr))
        }
    };
    tail(xa_air_h2l_box_f64_to(head(fr), dst, facts, attrs, tail(fr)))
}

/// Selects the `f64->int` (`rt_b_f64_to_int`) and `int` (`rt_b_int`) sites the H-to-L lowering may take inline (one
/// tagged operand and a destination). The box-elision scan applies the same test, so such a site reads its operand
/// from `f64-unbox-map` when the producer's box was elided (`int` inlines only a proven or unboxed f64 operand).
pub fn xa_air_h2l_f2i_p(cname: Val, args: Val, valtbl: Val, dst: Val) -> Val {
    (
        ((cname == "rt_b_f64_to_int") || (cname == "rt_b_int")) &&
        (
            (xa_list_len(args) == 2) &&
            ((!dst.is_none()) && (xa_air_v_op_type(nth(1, args), valtbl) == "val"))
        )
    )
}

/// Lowers `(f64->int x)` (or `(int x)` on an f64) inline with no allocation: the unboxed f64 (an elided box's value,
/// a proven f64's payload or a checked box) truncated by `l.cvt.i64.f64` and tagged in place when it round-trips the
/// 3-bit tag shift (|x| < 2^60; NaN, infinities and |x| >= 2^63 truncate to INT64_MIN, which never does). Anything
/// else joins from a cold `rtn` call on the original operand or a re-box of an elided one, so a BigInt from 2^60 up,
/// the range error and a non-f64 operand stay exactly the runtime's.
pub fn xa_air_h2l_emit_f64_to_int(rtn: Val, x_op: Val, kf: Val, dst: Val, st: Val) -> Val {
    let uv = xa_air_h2l_lookup_unboxed_f64(x_op, st);
    let src = xa_air_h2l_st_src(st);
    let brs = xa_air_h2l_fresh_blk(st);
    let sblk = head(brs);
    let brj = xa_air_h2l_fresh_blk(tail(brs));
    let jblk = head(brj);
    let fr = xa_air_h2l_unbox_f64_chk(x_op, kf, sblk, src, tail(brj));
    let ir = xa_air_h2l_emit_fresh("i64", "l.cvt.i64.f64", vec![vec![sym("var"), head(fr)]], tail(fr));
    let shr = xa_air_h2l_emit_fresh(
        "i64",
        "l.shl",
        vec![vec![sym("var"), head(ir)], vec![sym("imm-i"), 3]],
        tail(ir)
    );
    let bkr = xa_air_h2l_emit_fresh(
        "i64",
        "l.sar",
        vec![vec![sym("var"), head(shr)], vec![sym("imm-i"), 3]],
        tail(shr)
    );
    let st1 = xa_air_h2l_word_guard(
        "l.eq",
        vec![vec![sym("var"), head(bkr)], vec![sym("var"), head(ir)]],
        sblk,
        src,
        tail(bkr)
    );
    let wr = xa_air_h2l_emit_fresh_attrs(
        "val",
        "l.fix.word",
        vec![vec![sym("var"), head(shr)]],
        vec![vec!["tag0", true]],
        st1
    );
    let st2 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, vec![head(wr)], src), tail(wr));
    let st3 = xa_air_h2l_open_blk(sblk, None, vec!["cold"], st2);
    let ar = if uv.is_none() {
        cons(x_op, st3)
    } else {
        {
            let bx = xa_air_h2l_box_f64_to(uv, None, None, None, st3);
            cons(vec![sym("var"), head(bx)], tail(bx))
        }
    };
    let cr = xa_air_h2l_emit_fresh("val", "call.rt", vec![vec![sym("imm-sym"), rtn], head(ar)], tail(ar));
    let st4 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, vec![head(cr)], src), tail(cr));
    xa_air_h2l_open_blk(jblk, vec![vec![dst, "val", None]], None, st4)
}

/// Lower `(f64 x)` on a value proven non-string (`int`, `bigint`, `f64`, `number`, etc.) via inline fixnum
/// conversion + cold `rt_b_f64_i64` (preserving `eq` on existing `f64` boxes with zero string-parser pull-in),
/// delegating to unboxed lowering when `elidebox` hits.
pub fn xa_air_h2l_emit_f64_num(num_op: Val, dst: Val, facts: Val, attrs: Val, st: Val) -> Val {
    if ((!dst.is_none()) && al_truthy(&(xa_sb_has_p(dst, xa_air_h2l_st_elidebox(st))))) {
        xa_air_h2l_emit_f64_dyn_unboxed_ex(num_op, dst, true, st)
    } else {
        let src = xa_air_h2l_st_src(st);
        let wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", vec![num_op], st);
        let w = head(wr);
        let tgr = xa_air_h2l_emit_fresh("i64", "l.and", vec![vec![sym("var"), w], vec![sym("imm-i"), 7]], tail(wr));
        let ifr = xa_air_h2l_emit_fresh(
            "b1",
            "l.eq",
            vec![vec![sym("var"), head(tgr)], vec![sym("imm-i"), 0]],
            tail(tgr)
        );
        let brf = xa_air_h2l_fresh_blk(tail(ifr));
        let fblk = head(brf);
        let brs = xa_air_h2l_fresh_blk(tail(brf));
        let sblk = head(brs);
        let brj = xa_air_h2l_fresh_blk(tail(brs));
        let jblk = head(brj);
        let rvr = (if dst.is_none() { xa_air_h2l_fresh_val(tail(brj)) } else { cons(dst, tail(brj)) });
        let r_dst = head(rvr);
        let st1 = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(ifr), fblk, None, sblk, None, src), tail(rvr));
        let st2 = xa_air_h2l_open_blk(fblk, None, None, st1);
        let sr = xa_air_h2l_emit_fresh("i64", "l.sar", vec![vec![sym("var"), w], vec![sym("imm-i"), 3]], st2);
        let cvr = xa_air_h2l_emit_fresh("f64", "l.cvt.f64.i64", vec![vec![sym("var"), head(sr)]], tail(sr));
        let bxr = xa_air_h2l_box_f64_to(head(cvr), None, None, None, tail(cvr));
        let st3 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, vec![head(bxr)], src), tail(bxr));
        let st4 = xa_air_h2l_open_blk(sblk, None, vec!["cold"], st3);
        let cr = xa_air_h2l_emit_fresh("val", "call.rt", vec![vec![sym("imm-sym"), "rt_b_f64_i64"], num_op], st4);
        let st5 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, vec![head(cr)], src), tail(cr));
        xa_air_h2l_open_blk(jblk, vec![vec![r_dst, "val", None]], None, st5)
    }
}

/// Lower an elided-box `(f64 x)` on a dynamic value directly into an unboxed `f64` join value (inline
/// fixnum convert or cold `rt_f64_from_i64_u` when `num-only-p`, else cold `rt_b_f64` + `rt_f64_unbox`).
pub fn xa_air_h2l_emit_f64_dyn_unboxed_ex(num_op: Val, dst: Val, num_only_p: Val, st: Val) -> Val {
    let src = xa_air_h2l_st_src(st);
    let wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", vec![num_op], st);
    let w = head(wr);
    let tgr = xa_air_h2l_emit_fresh("i64", "l.and", vec![vec![sym("var"), w], vec![sym("imm-i"), 7]], tail(wr));
    let ifr = xa_air_h2l_emit_fresh(
        "b1",
        "l.eq",
        vec![vec![sym("var"), head(tgr)], vec![sym("imm-i"), 0]],
        tail(tgr)
    );
    let brf = xa_air_h2l_fresh_blk(tail(ifr));
    let fblk = head(brf);
    let brs = xa_air_h2l_fresh_blk(tail(brf));
    let sblk = head(brs);
    let brj = xa_air_h2l_fresh_blk(tail(brs));
    let jblk = head(brj);
    let fvr = xa_air_h2l_fresh_val(tail(brj));
    let f_res = head(fvr);
    let st1 = xa_air_h2l_close_blk(xa_air_h2l_br_term(head(ifr), fblk, None, sblk, None, src), tail(fvr));
    let st2 = xa_air_h2l_open_blk(fblk, None, None, st1);
    let sr = xa_air_h2l_emit_fresh("i64", "l.sar", vec![vec![sym("var"), w], vec![sym("imm-i"), 3]], st2);
    let cvr = xa_air_h2l_emit_fresh("f64", "l.cvt.f64.i64", vec![vec![sym("var"), head(sr)]], tail(sr));
    let st3 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, vec![head(cvr)], src), tail(cvr));
    let st4 = xa_air_h2l_open_blk(sblk, None, vec!["cold"], st3);
    let uvr = if al_truthy(&(num_only_p)) {
        xa_air_h2l_emit_fresh(
            "f64",
            "call.rt",
            vec![vec![sym("imm-sym"), "rt_f64_from_i64_u"], num_op],
            st4
        )
    } else {
        {
            let bvr = xa_air_h2l_emit_fresh("val", "call.rt", vec![vec![sym("imm-sym"), "rt_b_f64"], num_op], st4);
            xa_air_h2l_emit_fresh(
                "f64",
                "call.rt",
                vec![vec![sym("imm-sym"), "rt_f64_unbox"], vec![sym("var"), head(bvr)]],
                tail(bvr)
            )
        }
    };
    let st5 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, vec![head(uvr)], src), tail(uvr));
    let st6 = xa_air_h2l_open_blk(jblk, vec![vec![f_res, "f64", None]], None, st5);
    xa_air_h2l_st_set_f64map(st6, xa_sb_put(dst, f_res, xa_air_h2l_st_f64map(st6)))
}

/// Legacy wrapper for `xa-air-h2l-emit-f64-dyn-unboxed-ex` using general `rt_b_f64`.
pub fn xa_air_h2l_emit_f64_dyn_unboxed(num_op: Val, dst: Val, st: Val) -> Val {
    xa_air_h2l_emit_f64_dyn_unboxed_ex(num_op, dst, None, st)
}

/// True when `call.rt` target `rtn` always produces an integer or f64 value (never a string), so `(f64 x)` can use
/// `rt_b_f64_i64` / `rt_f64_from_i64_u` without pulling `rt_f64_parse_str` into the binary.
// local
fn xa_air_h2l_rt_num_ret_p(rtn: Val) -> Val {
    if (rtn == "rt_add2") {
        true
    } else {
        if (rtn == "rt_sub2") {
            true
        } else {
            if (rtn == "rt_mul2") {
                true
            } else {
                if (rtn == "rt_div2") {
                    true
                } else {
                    if (rtn == "rt_mod2") {
                        true
                    } else {
                        if (rtn == "rt_neg") {
                            true
                        } else {
                            if (rtn == "rt_i64_to_val") {
                                true
                            } else {
                                if (rtn == "rt_u64_to_val") {
                                    true
                                } else {
                                    if (rtn == "rt_w1d_i64_to_val") {
                                        true
                                    } else {
                                        if (rtn == "rt_w1d_u64_to_val") {
                                            true
                                        } else {
                                            if (rtn == "rt_b_i64_vec_ref") {
                                                true
                                            } else {
                                                if (rtn == "rt_b_i32_vec_ref") {
                                                    true
                                                } else {
                                                    if (rtn == "rt_b_u8_vec_ref") {
                                                        true
                                                    } else {
                                                        if (rtn == "rt_b_f64_vec_ref") {
                                                            true
                                                        } else {
                                                            if (rtn == "rt_b_f32_vec_ref") {
                                                                true
                                                            } else {
                                                                if (rtn == "rt_b_int") {
                                                                    true
                                                                } else {
                                                                    if (rtn == "rt_b_f64_to_int") {
                                                                        true
                                                                    } else {
                                                                        if (rtn == "rt_b_f64") {
                                                                            true
                                                                        } else {
                                                                            if (rtn == "rt_b_f64_i64") {
                                                                                true
                                                                            } else {
                                                                                if (rtn == "rt_b_f64_add") {
                                                                                    true
                                                                                } else {
                                                                                    if (rtn == "rt_b_f64_sub") {
                                                                                        true
                                                                                    } else {
                                                                                        if (rtn == "rt_b_f64_mul") {
                                                                                            true
                                                                                        } else {
                                                                                            if (rtn == "rt_b_f64_div") {
                                                                                                true
                                                                                            } else {
                                                                                                if (rtn == "rt_b_f64_sqrt") {
                                                                                                    true
                                                                                                } else {
                                                                                                    if (rtn == "rt_b_f64_floor") {
                                                                                                        true
                                                                                                    } else {
                                                                                                        if (rtn == "rt_b_f64_ceil") {
                                                                                                            true
                                                                                                        } else {
                                                                                                            if (rtn == "rt_b_f64_trunc") {
                                                                                                                true
                                                                                                            } else {
                                                                                                                if (rtn == "rt_b_f64_vec_sum") {
                                                                                                                    true
                                                                                                                } else {
                                                                                                                    if (rtn == "rt_b_f64_vec_dot") {
                                                                                                                        true
                                                                                                                    } else {
                                                                                                                        if (rtn == "rt_b_i64_vec_sum") {
                                                                                                                            true
                                                                                                                        } else {
                                                                                                                            if (rtn == "rt_b_i32_vec_sum") {
                                                                                                                                true
                                                                                                                            } else {
                                                                                                                                if (rtn == "rt_b_u8_vec_sum") {
                                                                                                                                    true
                                                                                                                                } else {
                                                                                                                                    if (rtn == "rt_b_bytes_byte") {
                                                                                                                                        true
                                                                                                                                    } else {
                                                                                                                                        if (rtn == "rt_b_bytes_u16_at") {
                                                                                                                                            true
                                                                                                                                        } else {
                                                                                                                                            if (rtn == "rt_b_bytes_u32_at") {
                                                                                                                                                true
                                                                                                                                            } else {
                                                                                                                                                if (rtn == "rt_b_bytes_u56_at") {
                                                                                                                                                    true
                                                                                                                                                } else {
                                                                                                                                                    if (rtn == "rt_b_bytes_u64_at") {
                                                                                                                                                        true
                                                                                                                                                    } else {
                                                                                                                                                        if (rtn == "rt_b_bytes_i64_at") {
                                                                                                                                                            true
                                                                                                                                                        } else {
                                                                                                                                                            if (rtn == "rt_b_length") {
                                                                                                                                                                true
                                                                                                                                                            } else {
                                                                                                                                                                if (rtn == "rt_b_len") {
                                                                                                                                                                    true
                                                                                                                                                                } else {
                                                                                                                                                                    if (rtn == "rt_b_string_length") {
                                                                                                                                                                        true
                                                                                                                                                                    } else {
                                                                                                                                                                        if (rtn == "rt_b_vec_len") {
                                                                                                                                                                            true
                                                                                                                                                                        } else {
                                                                                                                                                                            if (rtn == "rt_b_map_len") {
                                                                                                                                                                                true
                                                                                                                                                                            } else {
                                                                                                                                                                                if (rtn == "rt_b_slice_len") {
                                                                                                                                                                                    true
                                                                                                                                                                                } else {
                                                                                                                                                                                    if (rtn == "rt_b_char_code") {
                                                                                                                                                                                        true
                                                                                                                                                                                    } else {
                                                                                                                                                                                        if (rtn == "rt_b_char_code_at") {
                                                                                                                                                                                            true
                                                                                                                                                                                        } else {
                                                                                                                                                                                            if (rtn == "rt_b_i64_popcnt") {
                                                                                                                                                                                                true
                                                                                                                                                                                            } else {
                                                                                                                                                                                                if (rtn == "rt_b_i64_ctz") {
                                                                                                                                                                                                    true
                                                                                                                                                                                                } else {
                                                                                                                                                                                                    if (rtn == "rt_b_i64_clz") {
                                                                                                                                                                                                        true
                                                                                                                                                                                                    } else {
                                                                                                                                                                                                        al_or(string_eq_at(rtn, 0, "rt_b_fx"), || string_eq_at(rtn, 0, "rt_b_u64"))
                                                                                                                                                                                                    }
                                                                                                                                                                                                }
                                                                                                                                                                                            }
                                                                                                                                                                                        }
                                                                                                                                                                                    }
                                                                                                                                                                                }
                                                                                                                                                                            }
                                                                                                                                                                        }
                                                                                                                                                                    }
                                                                                                                                                                }
                                                                                                                                                            }
                                                                                                                                                        }
                                                                                                                                                    }
                                                                                                                                                }
                                                                                                                                            }
                                                                                                                                        }
                                                                                                                                    }
                                                                                                                                }
                                                                                                                            }
                                                                                                                        }
                                                                                                                    }
                                                                                                                }
                                                                                                            }
                                                                                                        }
                                                                                                    }
                                                                                                }
                                                                                            }
                                                                                        }
                                                                                    }
                                                                                }
                                                                            }
                                                                        }
                                                                    }
                                                                }
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

/// Check whether every incoming edge argument at parameter index `pos` of block `bname` is numeric (`xa-air-h2l-op-is-num-p`).
// local
fn xa_air_h2l_phi_edges_num_p(ops: Val, bname: Val, pos: Val, valtbl: Val, blocks: Val, kmap: Val, fuel: Val, seen_any: Val) -> Val {
    if ops.is_none() {
        seen_any
    } else if (al_eq(xa_air_v_op_tag(head(ops)), sym("blk-ref")) && (xa_air_v_op_arg1(head(ops)) == bname)) {
        let ea = xa_air_v_op_arg2(head(ops));
        if ((pos < xa_list_len(ea)) &&
            al_truthy(&(xa_air_h2l_op_is_num_p(nth(pos, ea), valtbl, blocks, kmap, fuel)))) {
            xa_air_h2l_phi_edges_num_p(tail(ops), bname, pos, valtbl, blocks, kmap, fuel, true)
        } else {
            sym("fail")
        }
    } else if al_eq(xa_air_v_op_tag(head(ops)), sym("sw-arm")) {
        xa_air_h2l_phi_edges_num_p(cons(nth(2, head(ops)), tail(ops)), bname, pos, valtbl, blocks, kmap, fuel, seen_any)
    } else {
        xa_air_h2l_phi_edges_num_p(tail(ops), bname, pos, valtbl, blocks, kmap, fuel, seen_any)
    }
}

/// Scan blocks `b..nb-1` checking that every incoming edge to block `bname` passes a numeric arg at `pos`.
// local
fn xa_air_h2l_phi_blks_num_p(blocks: Val, b: Val, nb: Val, bname: Val, pos: Val, valtbl: Val, kmap: Val, fuel: Val, seen_any: Val) -> Val {
    if (b >= nb) {
        seen_any
    } else {
        let tm = xa_air_blk_term(al_vec_ref(blocks, b));
        let r = if tm.is_none() {
            seen_any
        } else {
            xa_air_h2l_phi_edges_num_p(xa_air_term_args(tm), bname, pos, valtbl, blocks, kmap, fuel, seen_any)
        };
        if al_eq(r, sym("fail")) {
            None
        } else {
            xa_air_h2l_phi_blks_num_p(blocks, al_wrap((b + 1)), nb, bname, pos, valtbl, kmap, fuel, r)
        }
    }
}

/// Return 0-based index of parameter `vn` in `bparams`, or -1 if absent.
// local
fn xa_air_h2l_bparam_pos(bparams: Val, vn: Val, i: Val) -> Val {
    if bparams.is_none() {
        -1
    } else if (xa_air_v_param_name(head(bparams)) == vn) {
        i
    } else {
        xa_air_h2l_bparam_pos(tail(bparams), vn, al_wrap((i + 1)))
    }
}

/// True when AIR-H operand `opnd` is statically guaranteed to be an integer or f64 (never a string).
// local
fn xa_air_h2l_op_is_num_p(opnd: Val, valtbl: Val, blocks: Val, kmap: Val, fuel: Val) -> Val {
    let tg = xa_air_v_op_tag(opnd);
    if (al_eq(tg, sym("imm-i")) || al_eq(tg, sym("imm-f"))) {
        true
    } else if (!(al_eq(tg, sym("var")))) {
        None
    } else {
        let vn = xa_air_v_op_arg1(opnd);
        let km = (if kmap.is_none() { None } else { kmap.get(vn) });
        let ve = xa_air_v_val_entry(vn, valtbl);
        if ((km == "fix") || (km == "f64") || (km == "bigint")) {
            true
        } else if ve.is_none() {
            None
        } else if al_truthy(&({
            let kk = xa_air_h2l_op_known_kind(opnd, kmap, valtbl, blocks);
            if (kk == "fix") {
                true
            } else {
                if (kk == "f64") {
                    true
                } else {
                    (if (kk == "bigint") { true } else { xa_air_v_has_fact_p(nth(2, ve), "fix") })
                }
            }
        })) {
            true
        } else if (numberp(nth(3, ve)) &&
            (nth(3, ve) >= 0) &&
            numberp(nth(4, ve)) &&
            (nth(4, ve) >= 0) &&
            (!blocks.is_none()) &&
            (nth(3, ve) < blocks.len())) {
            let ins = al_vec_ref(xa_air_blk_insts(al_vec_ref(blocks, nth(3, ve))), nth(4, ve));
            let op = xa_air_inst_op(ins).to_string();
            let ias = xa_air_inst_args(ins);
            if ((op == "h.add") ||
                (op == "h.sub") ||
                (op == "h.mul") ||
                (op == "h.div") ||
                (op == "h.mod") ||
                (op == "h.f64.box") ||
                (op == "l.fix.word") ||
                al_truthy(&(string_eq_at(op, 0, "h.fx.")))) {
                true
            } else if ((op == "h.const") &&
                pairp(ias) &&
                (al_eq(xa_air_v_op_tag(head(ias)), sym("imm-i")) ||
                    al_eq(xa_air_v_op_tag(head(ias)), sym("imm-f")))) {
                true
            } else if ((op == "call.rt") && pairp(ias) && al_eq(xa_air_v_op_tag(head(ias)), sym("imm-sym"))) {
                xa_air_h2l_rt_num_ret_p(xa_air_v_op_arg1(head(ias)).to_string())
            } else if ((op == "l.select") && (fuel > 0) && (xa_list_len(ias) == 3)) {
                xa_air_h2l_select_num_p(nth(1, ias), nth(2, ias), valtbl, blocks, kmap, al_wrap((fuel - 1)))
            } else if (((op == "h.refine") || (op == "h.check")) && (fuel > 0) && pairp(ias)) {
                xa_air_h2l_op_is_num_p((if (op == "h.check") { nth(1, ias) } else { nth(0, ias) }), valtbl, blocks, kmap, al_wrap((fuel - 1)))
            } else {
                None
            }
        } else if ((fuel > 0) &&
            numberp(nth(3, ve)) &&
            (nth(3, ve) > 0) &&
            (nth(4, ve) < 0) &&
            (!blocks.is_none()) &&
            (nth(3, ve) < blocks.len())) {
            let blk = al_vec_ref(blocks, nth(3, ve));
            let pos = xa_air_h2l_bparam_pos(xa_air_blk_params(blk), vn, 0);
            if (!(al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"))))) {
                if (pos >= 0) {
                    xa_air_h2l_phi_blks_num_p(blocks, 0, blocks.len(), xa_air_blk_name(blk), pos, valtbl, kmap, al_wrap((fuel - 1)), None)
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
}

/// Non-self-recursive helper checking both arms of `l.select` are numeric (keeps `xa-air-h2l-op-is-num-p` Stage-0 tail-only).
// local
fn xa_air_h2l_select_num_p(a: Val, b: Val, valtbl: Val, blocks: Val, kmap: Val, fuel: Val) -> Val {
    if al_truthy(&(xa_air_h2l_op_is_num_p(a, valtbl, blocks, kmap, fuel))) {
        xa_air_h2l_op_is_num_p(b, valtbl, blocks, kmap, fuel)
    } else {
        None
    }
}

/// Lower `rt_b_f64_{add,sub,mul,div}` into inline unbox + `l.fadd/fsub/fmul/fdiv` + box (eliding
/// guards/boxing when proven safe), with cold runtime fallback.
pub fn xa_air_h2l_emit_f64_bin(lop: Val, rtn: Val, a_op: Val, b_op: Val, ka: Val, kb: Val, dst: Val, facts: Val, attrs: Val, st: Val) -> Val {
    let ka1 = (if al_truthy(&(ka)) { ka } else { (!((xa_air_h2l_lookup_unboxed_f64(a_op, st)).is_none())) });
    let kb1 = (if al_truthy(&(kb)) { kb } else { (!((xa_air_h2l_lookup_unboxed_f64(b_op, st)).is_none())) });
    if (al_truthy(&(ka1)) && al_truthy(&(kb1))) {
        let src = xa_air_h2l_st_src(st);
        let ar = xa_air_h2l_unbox_f64_chk(a_op, true, None, src, st);
        let br = xa_air_h2l_unbox_f64_chk(b_op, true, None, src, tail(ar));
        let vr = xa_air_h2l_emit_fresh(
            "f64",
            lop,
            vec![vec![sym("var"), head(ar)], vec![sym("var"), head(br)]],
            tail(br)
        );
        tail(xa_air_h2l_box_f64_to(head(vr), dst, facts, attrs, tail(vr)))
    } else {
        let src = xa_air_h2l_st_src(st);
        let brs = xa_air_h2l_fresh_blk(st);
        let sblk = head(brs);
        let brj = xa_air_h2l_fresh_blk(tail(brs));
        let jblk = head(brj);
        let ar = xa_air_h2l_unbox_f64_chk(a_op, ka1, sblk, src, tail(brj));
        let br = xa_air_h2l_unbox_f64_chk(b_op, kb1, sblk, src, tail(ar));
        let vr = xa_air_h2l_emit_fresh(
            "f64",
            lop,
            vec![vec![sym("var"), head(ar)], vec![sym("var"), head(br)]],
            tail(br)
        );
        let bxr = xa_air_h2l_box_f64_to(head(vr), None, None, None, tail(vr));
        let st1 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, vec![head(bxr)], src), tail(bxr));
        let st2 = xa_air_h2l_open_blk(sblk, None, vec!["cold"], st1);
        let svr = xa_air_h2l_emit_fresh("val", "call.rt", vec![vec![sym("imm-sym"), rtn], a_op, b_op], st2);
        let st3 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, vec![head(svr)], src), tail(svr));
        xa_air_h2l_open_blk(jblk, vec![vec![dst, "val", None]], None, st3)
    }
}

/// Map unary boxed f64 runtime builtin name to its AIR-L opcode, or nil.
pub fn xa_air_h2l_f64_un_lop(rtn: Val) -> Val {
    if (rtn == "rt_b_f64_sqrt") {
        "l.fsqrt"
    } else if (rtn == "rt_b_f64_floor") {
        "l.ffloor"
    } else if (rtn == "rt_b_f64_ceil") {
        "l.fceil"
    } else if (rtn == "rt_b_f64_trunc") {
        "l.ftrunc"
    } else {
        None
    }
}

/// Lower unary f64 builtins (`rt_b_f64_{sqrt,floor,ceil,trunc}`) into inline unbox + AIR-L op + box with fallback.
pub fn xa_air_h2l_emit_f64_unop(lop: Val, rtn: Val, a_op: Val, ka: Val, dst: Val, facts: Val, attrs: Val, st: Val) -> Val {
    let ka1 = (if al_truthy(&(ka)) { ka } else { (!((xa_air_h2l_lookup_unboxed_f64(a_op, st)).is_none())) });
    if al_truthy(&(ka1)) {
        let ar = xa_air_h2l_unbox_f64_chk(a_op, true, None, xa_air_h2l_st_src(st), st);
        let vr = xa_air_h2l_emit_fresh("f64", lop, vec![vec![sym("var"), head(ar)]], tail(ar));
        tail(xa_air_h2l_box_f64_to(head(vr), dst, facts, attrs, tail(vr)))
    } else {
        let src = xa_air_h2l_st_src(st);
        let brs = xa_air_h2l_fresh_blk(st);
        let sblk = head(brs);
        let brj = xa_air_h2l_fresh_blk(tail(brs));
        let jblk = head(brj);
        let ar = xa_air_h2l_unbox_f64_chk(a_op, None, sblk, src, tail(brj));
        let vr = xa_air_h2l_emit_fresh("f64", lop, vec![vec![sym("var"), head(ar)]], tail(ar));
        let bxr = xa_air_h2l_box_f64_to(head(vr), None, None, None, tail(vr));
        let st1 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, vec![head(bxr)], src), tail(bxr));
        let st2 = xa_air_h2l_open_blk(sblk, None, vec!["cold"], st1);
        let svr = xa_air_h2l_emit_fresh("val", "call.rt", vec![vec![sym("imm-sym"), rtn], a_op], st2);
        let st3 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, vec![head(svr)], src), tail(svr));
        xa_air_h2l_open_blk(jblk, vec![vec![dst, "val", None]], None, st3)
    }
}

/// Lower `rt_b_f64_{lt,gt,eq}` into inline unbox + `l.fcmp` + `l.select` of `t`/`nil`, with cold runtime
/// fallback on non-f64 inputs.
pub fn xa_air_h2l_emit_f64_cmp(pred: Val, rtn: Val, a_op: Val, b_op: Val, ka: Val, kb: Val, dst: Val, st: Val) -> Val {
    let ka1 = (if al_truthy(&(ka)) { ka } else { (!((xa_air_h2l_lookup_unboxed_f64(a_op, st)).is_none())) });
    let kb1 = (if al_truthy(&(kb)) { kb } else { (!((xa_air_h2l_lookup_unboxed_f64(b_op, st)).is_none())) });
    if (al_truthy(&(ka1)) && al_truthy(&(kb1))) {
        let src = xa_air_h2l_st_src(st);
        let ar = xa_air_h2l_unbox_f64_chk(a_op, true, None, src, st);
        let br = xa_air_h2l_unbox_f64_chk(b_op, true, None, src, tail(ar));
        let cr = xa_air_h2l_emit_fresh(
            "b1",
            "l.fcmp",
            vec![vec![sym("imm-sym"), pred], vec![sym("var"), head(ar)], vec![sym("var"), head(br)]],
            tail(br)
        );
        let tvr = xa_air_h2l_emit_fresh("val", "h.const", vec![vec![sym("imm-t")]], tail(cr));
        let nvr = xa_air_h2l_emit_fresh("val", "h.const", vec![vec![sym("imm-nil")]], tail(tvr));
        xa_air_h2l_emit_dst(
            dst,
            "val",
            "l.select",
            vec![vec![sym("var"), head(cr)], vec![sym("var"), head(tvr)], vec![sym("var"), head(nvr)]],
            None,
            tail(nvr)
        )
    } else {
        let src = xa_air_h2l_st_src(st);
        let brs = xa_air_h2l_fresh_blk(st);
        let sblk = head(brs);
        let brj = xa_air_h2l_fresh_blk(tail(brs));
        let jblk = head(brj);
        let ar = xa_air_h2l_unbox_f64_chk(a_op, ka1, sblk, src, tail(brj));
        let br = xa_air_h2l_unbox_f64_chk(b_op, kb1, sblk, src, tail(ar));
        let cr = xa_air_h2l_emit_fresh(
            "b1",
            "l.fcmp",
            vec![vec![sym("imm-sym"), pred], vec![sym("var"), head(ar)], vec![sym("var"), head(br)]],
            tail(br)
        );
        let tvr = xa_air_h2l_emit_fresh("val", "h.const", vec![vec![sym("imm-t")]], tail(cr));
        let nvr = xa_air_h2l_emit_fresh("val", "h.const", vec![vec![sym("imm-nil")]], tail(tvr));
        let selr = xa_air_h2l_emit_fresh(
            "val",
            "l.select",
            vec![vec![sym("var"), head(cr)], vec![sym("var"), head(tvr)], vec![sym("var"), head(nvr)]],
            tail(nvr)
        );
        let st1 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, vec![head(selr)], src), tail(selr));
        let st2 = xa_air_h2l_open_blk(sblk, None, vec!["cold"], st1);
        let svr = xa_air_h2l_emit_fresh("val", "call.rt", vec![vec![sym("imm-sym"), rtn], a_op, b_op], st2);
        let st3 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, vec![head(svr)], src), tail(svr));
        xa_air_h2l_open_blk(jblk, vec![vec![dst, "val", None]], None, st3)
    }
}

/// Lower `h.f64.unbox` by forwarding a cached unboxed `f64`, loading offset 3 for known f64, or guarding
/// with cold `rt_f64_unbox` fallback.
pub fn xa_air_h2l_emit_f64_unbox(x_op: Val, known_f64: Val, dst: Val, st: Val) -> Val {
    let uv = xa_air_h2l_lookup_unboxed_f64(x_op, st);
    if ((!uv.is_none()) &&
        (!dst.is_none()) &&
        al_truthy(&(xa_sb_has_p(dst, xa_air_h2l_st_localf(st))))) {
        xa_air_h2l_st_set_subst(st, xa_sb_put(dst, uv, xa_air_h2l_st_subst(st)))
    } else if (!uv.is_none()) {
        xa_air_h2l_emit_dst(
            dst,
            "f64",
            "l.fsub",
            vec![vec![sym("var"), uv], vec![sym("imm-f"), "0.0"]],
            None,
            st
        )
    } else if al_truthy(&(known_f64)) {
        xa_air_h2l_emit_dst(
            dst,
            "f64",
            "l.load",
            vec![vec![sym("imm-type"), "f64"], x_op, vec![sym("imm-i"), 3]],
            None,
            st
        )
    } else {
        let src = xa_air_h2l_st_src(st);
        let brs = xa_air_h2l_fresh_blk(st);
        let sblk = head(brs);
        let brj = xa_air_h2l_fresh_blk(tail(brs));
        let jblk = head(brj);
        let fr = xa_air_h2l_unbox_f64_chk(x_op, None, sblk, src, tail(brj));
        let st1 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, vec![head(fr)], src), tail(fr));
        let st2 = xa_air_h2l_open_blk(sblk, None, vec!["cold"], st1);
        let svr = xa_air_h2l_emit_fresh("f64", "call.rt", vec![vec![sym("imm-sym"), "rt_f64_unbox"], x_op], st2);
        let st3 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, vec![head(svr)], src), tail(svr));
        xa_air_h2l_open_blk(jblk, vec![vec![dst, "f64", None]], None, st3)
    }
}

/// Re-box an `i64` index operand back to `val` before lowering container ops (`h.vec.ref`/`set`,
/// `h.str.byte`) to runtime fallback calls.
pub fn xa_air_h2l_box_i64_idx_op(op: Val, args: Val, valtbl: Val, st: Val) -> Val {
    if (((op == "h.vec.ref") ||
            (op == "h.vec.set") ||
            (op == "h.vec.set.reuse") ||
            (op == "h.str.byte")) &&
        pairp(args) &&
        pairp(tail(args)) &&
        (xa_air_v_op_type(nth(1, args), valtbl) == "i64")) {
        let br = xa_air_h2l_box_i64_idx(nth(1, args), st);
        let vop = head(br);
        let nargs = if pairp(tail(tail(args))) {
            cons(nth(0, args), cons(vop, tail(tail(args))))
        } else {
            vec![nth(0, args), vop]
        };
        cons(nargs, tail(br))
    } else {
        cons(args, st)
    }
}

/// Ensure FBIP in-place reuse ops (`*.reuse`) retain a `("reuse" t)` attribute when lowered to `call.rt`.
pub fn xa_air_h2l_reuse_attrs(op: Val, attrs: Val) -> Val {
    if (((op == "h.vec.set.reuse") || (op == "h.map.put.reuse") || (op == "h.rev.reuse")) &&
        (xa_air_v_get_attr(attrs, "reuse")).is_none() &&
        (!(al_truthy(&(xa_air_v_in_list_p("reuse", attrs)))))) {
        cons(vec!["reuse", true], attrs)
    } else {
        attrs
    }
}

/// Extract a compile-time non-negative index within `[0, max-k]` from an `i64` immediate or constant
/// fixnum for direct-offset loads.
pub fn xa_air_h2l_const_nonneg_idx(idx_op: Val, is_i64: Val, b_const: Val, max_k: Val) -> Val {
    if al_truthy(&(is_i64)) {
        if al_eq(xa_air_v_op_tag(idx_op), sym("imm-i")) {
            let k = xa_air_v_op_arg1(idx_op);
            if (numberp(k) && (!f64p(k)) && (k >= 0) && (k <= max_k)) {
                k
            } else {
                None
            }
        } else {
            None
        }
    } else if ((!b_const.is_none()) && (tail(b_const) >= 0) && (tail(b_const) <= max_k)) {
        tail(b_const)
    } else {
        None
    }
}

/// Lower `rt_b_f64_to_str` to `rt_f64_to_str_raw` when the input is an unboxed/known f64 or known fixnum,
/// avoiding intermediate boxing.
pub fn xa_air_h2l_emit_f64_to_str(ins: Val, args: Val, orig_args: Val, dsts: Val, facts: Val, attrs: Val, kmap: Val, kfix1: Val, b_const: Val, src: Val, st: Val) -> Val {
    let a0 = nth(1, args);
    let oa0 = (if (pairp(orig_args) && pairp(tail(orig_args))) { nth(1, orig_args) } else { a0 });
    let uv = xa_air_h2l_lookup_unboxed_f64(a0, st);
    let kf = al_or(xa_air_h2l_op_is_kind_p(oa0, kmap, "f64"), || xa_air_h2l_op_is_kind_p(a0, kmap, "f64"));
    if (!uv.is_none()) {
        xa_air_h2l_emit_facts(
            dsts,
            "call.rt",
            vec![vec![sym("imm-sym"), "rt_f64_to_str_raw"], vec![sym("var"), uv]],
            facts,
            attrs,
            st
        )
    } else if al_truthy(&(kf)) {
        let fr = xa_air_h2l_emit_fresh(
            "f64",
            "l.load",
            vec![vec![sym("imm-type"), "f64"], a0, vec![sym("imm-i"), 3]],
            st
        );
        xa_air_h2l_emit_facts(
            dsts,
            "call.rt",
            vec![vec![sym("imm-sym"), "rt_f64_to_str_raw"], vec![sym("var"), head(fr)]],
            facts,
            attrs,
            tail(fr)
        )
    } else if al_truthy(&(kfix1)) {
        let fr = if (!b_const.is_none()) {
            xa_air_h2l_emit_fresh("f64", "l.cvt.f64.i64", vec![vec![sym("imm-i"), tail(b_const)]], st)
        } else {
            {
                let wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", vec![a0], st);
                let sr = xa_air_h2l_emit_fresh(
                    "i64",
                    "l.sar",
                    vec![vec![sym("var"), head(wr)], vec![sym("imm-i"), 3]],
                    tail(wr)
                );
                xa_air_h2l_emit_fresh("f64", "l.cvt.f64.i64", vec![vec![sym("var"), head(sr)]], tail(sr))
            }
        };
        xa_air_h2l_emit_facts(
            dsts,
            "call.rt",
            vec![vec![sym("imm-sym"), "rt_f64_to_str_raw"], vec![sym("var"), head(fr)]],
            facts,
            attrs,
            tail(fr)
        )
    } else {
        xa_air_h2l_emit_inst(xa_air_mk_inst(dsts, xa_air_inst_op(ins), args, facts, src, attrs), st)
    }
}

/// True when the H->L kind map proves variable `x-op` is an `f64` or a fixnum, the exact kinds a `h.check` of that kind
/// tests (its result is already substituted by its source): the same map licenses every consumer's unchecked fast path,
/// and an inlined `f64` helper's parameter guard on a typed-vector element read is the case AIR-H facts cannot see.
pub fn xa_air_h2l_check_known_p(kind: Val, x_op: Val, kmap: Val) -> Val {
    (
        al_eq(xa_air_v_op_tag(x_op), sym("var")) &&
        (((kind == "f64") || (kind == "fix")) && (xa_sb_get_val(xa_air_v_op_arg1(x_op), kmap) == kind))
    )
}

/// Dispatch one AIR-H instruction via O(1) flat-vector field reads; forward unchanged instructions verbatim.
pub fn xa_air_h2l_inst(ins: Val, valtbl: Val, blocks: Val, st: Val) -> Val {
    let isv = vecp(ins);
    let dsts = (if al_truthy(&(isv)) { ins[1] } else { xa_air_inst_dsts(ins) });
    let op0 = (if al_truthy(&(isv)) { ins[2] } else { xa_air_inst_op(ins) });
    let op = (if stringp(op0) { op0 } else { op0.to_string() });
    let src = (if al_truthy(&(isv)) { ins[5] } else { xa_air_inst_src(ins) });
    let c0st = st[5];
    let st0 = (if al_eq(c0st[3], src) { st } else { xa_air_h2l_st_set_src(st, src) });
    let vs = xa_air_h2l_st_vs(st0);
    let action = (if vs.is_none() { None } else { xa_air_h2l_vs_action(dsts, vs) });
    if al_eq(action, sym("skip")) {
        st0
    } else if (!action.is_none()) {
        xa_air_h2l_emit_dst(
            head(head(dsts)),
            "b1",
            "l.eq",
            vec![vec![sym("imm-i"), 0], vec![sym("imm-i"), (if al_eq(action, true) { 0 } else { 1 })]],
            None,
            st0
        )
    } else {
        let orig_args = (if al_truthy(&(isv)) { ins[3] } else { xa_air_inst_args(ins) });
        let subst = st0[5][2];
        let args = if (orig_args.is_none() || (subst.len() == 0)) {
            orig_args
        } else {
            xa_air_h2l_subst_scan(orig_args, orig_args, subst)
        };
        let c0 = (if (op.len() > 0) { al_at(op, 0) } else { 0 });
        if ((c0 == 104) && (op == "h.const")) {
            let st1 = xa_air_h2l_emit_inst(ins, st0);
            if (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-data"))) {
                xa_air_h2l_f64_const_raw(dsts, args, st1)
            } else {
                st1
            }
        } else if ((c0 == 99) && (op == "call")) {
            let a0 = (if al_truthy(&(isv)) { ins[6] } else { xa_air_inst_attrs(ins) });
            let gc = xa_air_h2l_getor_callee(args, dsts, a0, valtbl, blocks, st0);
            if (!gc.is_none()) {
                xa_air_h2l_lower_get_or(gc, dsts, args, a0, st0)
            } else {
                let a1 = if ((!a0.is_none()) && (!((xa_air_v_get_attr(a0, "bmask")).is_none()))) {
                    xa_air_h2l_drop_attr(a0, "bmask")
                } else {
                    a0
                };
                xa_air_h2l_emit_inst(
                    if (al_eq(args, orig_args) && al_eq(a1, a0)) {
                        ins
                    } else {
                        xa_air_mk_inst(
                            dsts,
                            op0,
                            args,
                            (if al_truthy(&(isv)) { ins[4] } else { xa_air_inst_facts(ins) }),
                            src,
                            a1
                        )
                    },
                    st0
                )
            }
        } else if (((c0 == 108) && al_truthy(&(string_eq_at(op, 0, "l.")))) || ((c0 == 99) && (op == "call.clo"))) {
            xa_air_h2l_emit_inst(
                if al_eq(args, orig_args) {
                    ins
                } else {
                    xa_air_mk_inst(
                        dsts,
                        op0,
                        args,
                        (if al_truthy(&(isv)) { ins[4] } else { xa_air_inst_facts(ins) }),
                        src,
                        (if al_truthy(&(isv)) { ins[6] } else { xa_air_inst_attrs(ins) })
                    )
                },
                st0
            )
        } else {
            xa_air_h2l_inst_h(ins, op0, op, dsts, orig_args, args, (if al_truthy(&(isv)) { ins[4] } else { xa_air_inst_facts(ins) }), src, (if al_truthy(&(isv)) { ins[6] } else { xa_air_inst_attrs(ins) }), subst, valtbl, blocks, st0)
        }
    }
}

/// After an `h.const` of an interned `f64` datum, materialize its raw IEEE-754 bits once with an `l.bitcast` of the
/// exact pattern (`-0.0` keeps its sign bit; a NaN keeps the load) and record them in `f64-unbox-map`: every inline f64
/// consumer the definition dominates uses that register instead of loading through the boxed constant, which DCE then
/// drops when nothing needs the box.
pub fn xa_air_h2l_f64_const_raw(dsts: Val, args: Val, st: Val) -> Val {
    let a = (if pairp(args) { head(args) } else { None });
    let fv = if (al_eq(xa_air_v_op_tag(a), sym("imm-data")) && pairp(dsts) && tail(dsts).is_none()) {
        xa_sb_get_val(concat("$f:", xa_air_v_op_arg1(a).to_string()), xa_air_h2l_st_dkmap(st))
    } else {
        None
    };
    if ((!f64p(fv)) || (!(fv == fv))) {
        st
    } else {
        let r = xa_air_h2l_emit_fresh(
            "f64",
            "l.bitcast",
            vec![vec![sym("imm-type"), "f64"], vec![sym("imm-i"), xa_be_a64_f64_to_bits(fv)]],
            st
        );
        xa_air_h2l_st_set_f64map(
            tail(r),
            xa_sb_put(head(head(dsts)), head(r), xa_air_h2l_st_f64map(tail(r)))
        )
    }
}

/// Lower simple H-ops before handing arithmetic and runtime specializations to the slow dispatch.
// local
fn xa_air_h2l_inst_h(ins: Val, op0: Val, op: Val, dsts: Val, orig_args: Val, args: Val, facts: Val, src: Val, attrs: Val, subst: Val, valtbl: Val, blocks: Val, st0: Val) -> Val {
    if (op == "h.refine") {
        let a0 = nth(0, args);
        if (al_eq(xa_air_v_op_tag(a0), sym("var")) &&
            pairp(dsts) &&
            (xa_sb_get_val(head(head(dsts)), subst)).is_none()) {
            xa_air_h2l_emit_inst(
                (if al_eq(args, orig_args) { ins } else { xa_air_mk_inst(dsts, op0, args, facts, src, attrs) }),
                st0
            )
        } else if al_eq(xa_air_v_op_tag(a0), sym("var")) {
            st0
        } else {
            let d0ty = (if pairp(dsts) { xa_air_v_dst_type(head(dsts)) } else { None });
            let ty = (if d0ty.is_none() { "val" } else { d0ty });
            if (ty == "i64") {
                xa_air_h2l_emit_facts(dsts, "l.add", vec![a0, vec![sym("imm-i"), 0]], facts, attrs, st0)
            } else {
                xa_air_h2l_emit_facts(dsts, "h.const", vec![a0], facts, attrs, st0)
            }
        }
    } else if ((op == "h.check") &&
        al_truthy(&(xa_air_h2l_check_known_p(xa_air_v_op_arg1(nth(0, args)), nth(1, args), xa_air_h2l_st_kmap(st0))))) {
        st0
    } else if (op == "h.check") {
        let kind = xa_air_v_op_arg1(nth(0, args));
        let x_op = nth(1, args);
        let is_var = al_eq(xa_air_v_op_tag(x_op), sym("var"));
        let imr = if al_truthy(&(is_var)) {
            cons(None, st0)
        } else {
            xa_air_h2l_emit_fresh("val", "h.const", vec![x_op], st0)
        };
        let chk_op = (if al_truthy(&(is_var)) { x_op } else { vec![sym("var"), head(imr)] });
        let ir = xa_air_h2l_emit_is(kind, chk_op, None, tail(imr));
        let cvar = head(ir);
        let bro = xa_air_h2l_fresh_blk(tail(ir));
        let oblk = head(bro);
        let i64_p = (kind == "fix");
        let brt = if al_truthy(&(i64_p)) {
            xa_air_h2l_fresh_blk(tail(bro))
        } else {
            xa_air_h2l_ensure_type_trap_blk("type", src, tail(bro))
        };
        let tblk = head(brt);
        let st1 = if al_truthy(&(i64_p)) {
            {
                let __th_1 = xa_air_h2l_close_blk(xa_air_h2l_br_term(cvar, oblk, None, tblk, None, src), tail(brt));
                let __th_2 = xa_air_h2l_emit_trap_blk_val(tblk, "i64", chk_op, src, __th_1);
                xa_air_h2l_open_blk(oblk, None, None, __th_2)
            }
        } else {
            {
                let __th_1 = xa_air_h2l_close_blk(xa_air_h2l_br_term(cvar, oblk, None, tblk, None, src), tail(brt));
                let __th_2 = xa_air_h2l_finish_local_trap_blk("type", tblk, src, __th_1);
                xa_air_h2l_open_blk(oblk, None, None, __th_2)
            }
        };
        if al_truthy(&(is_var)) {
            st1
        } else {
            xa_air_h2l_emit_facts(dsts, "h.const", vec![x_op], facts, attrs, st1)
        }
    } else if (op == "h.null?") {
        let dst = (if pairp(dsts) { nth(0, head(dsts)) } else { None });
        let wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", vec![nth(0, args)], st0);
        xa_air_h2l_emit_dst(
            dst,
            "b1",
            "l.eq",
            vec![vec![sym("var"), head(wr)], vec![sym("imm-i"), 7]],
            attrs,
            tail(wr)
        )
    } else if ((op == "h.eq") || (op == "h.ne")) {
        let dst = (if pairp(dsts) { nth(0, head(dsts)) } else { None });
        let lcmp = (if (op == "h.eq") { "l.eq" } else { "l.ne" });
        let ar = xa_air_h2l_emit_fresh("i64", "l.val.bits", vec![nth(0, args)], st0);
        let br = xa_air_h2l_emit_fresh("i64", "l.val.bits", vec![nth(1, args)], tail(ar));
        xa_air_h2l_emit_dst(
            dst,
            "b1",
            lcmp,
            vec![vec![sym("var"), head(ar)], vec![sym("var"), head(br)]],
            attrs,
            tail(br)
        )
    } else if (op == "h.is") {
        let dst = (if pairp(dsts) { nth(0, head(dsts)) } else { None });
        let kind = xa_air_v_op_arg1(nth(0, args));
        let x_op = nth(1, args);
        tail(xa_air_h2l_emit_is(kind, x_op, dst, st0))
    } else if (op == "h.cons") {
        xa_air_h2l_emit_cons(nth(0, args), nth(1, args), (if pairp(dsts) { nth(0, head(dsts)) } else { None }), facts, attrs, st0)
    } else if (op == "h.equal") {
        let dst = (if pairp(dsts) { nth(0, head(dsts)) } else { None });
        let has_a0 = pairp(args);
        let has_a1 = (if al_truthy(&(has_a0)) { pairp(tail(args)) } else { None });
        let dkm = xa_air_h2l_st_dkmap(st0);
        let kb1 = if al_truthy(&(has_a1)) {
            xa_air_h2l_eqv_imm_bits(nth(1, args), valtbl, blocks)
        } else {
            None
        };
        let kb0 = if (kb1.is_none() && al_truthy(&(has_a0))) {
            xa_air_h2l_eqv_imm_bits(nth(0, args), valtbl, blocks)
        } else {
            None
        };
        let s1 = if al_truthy(&(has_a1)) {
            xa_air_h2l_short_str_const(nth(1, args), valtbl, blocks, dkm)
        } else {
            None
        };
        let s0 = if (s1.is_none() && al_truthy(&(has_a0))) {
            xa_air_h2l_short_str_const(nth(0, args), valtbl, blocks, dkm)
        } else {
            None
        };
        if ((!kb1.is_none()) && al_truthy(&(has_a0)) && al_eq(xa_air_v_op_tag(nth(0, args)), sym("var"))) {
            let wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", vec![nth(0, args)], st0);
            xa_air_h2l_emit_dst(
                dst,
                "b1",
                "l.eq",
                vec![vec![sym("var"), head(wr)], vec![sym("imm-i"), kb1]],
                attrs,
                tail(wr)
            )
        } else if ((!kb0.is_none()) && al_truthy(&(has_a1)) && al_eq(xa_air_v_op_tag(nth(1, args)), sym("var"))) {
            let wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", vec![nth(1, args)], st0);
            xa_air_h2l_emit_dst(
                dst,
                "b1",
                "l.eq",
                vec![vec![sym("var"), head(wr)], vec![sym("imm-i"), kb0]],
                attrs,
                tail(wr)
            )
        } else if ((!s1.is_none()) &&
            al_truthy(&(has_a0)) &&
            al_eq(xa_air_v_op_tag(nth(0, args)), sym("var")) &&
            al_truthy(&(xa_air_h2l_op_may_be_kind_p(nth(0, args), xa_air_h2l_st_kmap(st0), valtbl, blocks, "string")))) {
            xa_air_h2l_emit_equal_str(nth(0, args), s1, dst, st0)
        } else if ((!s0.is_none()) &&
            al_truthy(&(has_a1)) &&
            al_eq(xa_air_v_op_tag(nth(1, args)), sym("var")) &&
            al_truthy(&(xa_air_h2l_op_may_be_kind_p(nth(1, args), xa_air_h2l_st_kmap(st0), valtbl, blocks, "string")))) {
            xa_air_h2l_emit_equal_str(nth(1, args), s0, dst, st0)
        } else {
            let srr = xa_air_h2l_emit_fresh("val", "call.rt", cons(vec![sym("imm-sym"), "rt_b_equal"], args), st0);
            let swr = xa_air_h2l_emit_fresh("i64", "l.val.bits", vec![vec![sym("var"), head(srr)]], tail(srr));
            xa_air_h2l_emit_dst(
                dst,
                "b1",
                "l.ne",
                vec![vec![sym("var"), head(swr)], vec![sym("imm-i"), 7]],
                attrs,
                tail(swr)
            )
        }
    } else if ((op == "h.car") || (op == "h.cdr")) {
        xa_air_h2l_lower_car_cdr(op, dsts, orig_args, args, attrs, valtbl, blocks, st0)
    } else if ((op == "h.vec.new") && (xa_list_len(args) <= 12)) {
        xa_air_h2l_emit_vec_new(args, (if pairp(dsts) { nth(0, head(dsts)) } else { None }), facts, attrs, st0)
    } else {
        xa_air_h2l_inst_slow(ins, op, dsts, orig_args, args, facts, src, attrs, valtbl, blocks, st0)
    }
}

/// Check the kind attribute and the operand's aliases before looking up its defining AIR instruction.
pub fn xa_air_h2l_arg_fix_p(j: Val, ak: Val, orig_args: Val, args: Val, kmap: Val, valtbl: Val, blocks: Val) -> Val {
    if (ak == "fix") {
        true
    } else {
        al_or(
            xa_air_h2l_op_is_kind_p(nth(j, orig_args), kmap, "fix"),
            || {
                let a = nth(j, args);
                al_or(xa_air_h2l_op_is_kind_p(a, kmap, "fix"), || xa_air_h2l_op_known_fix_p(a, valtbl, blocks))
            }
        )
    }
}

/// Choose the vector length fast path from known allocation, kind, or a published header.
// local
fn xa_air_h2l_lower_vec_len_op(orig_args: Val, args: Val, valtbl: Val, st0: Val, kmap: Val, dst: Val, has_a0: Val, ak0: Val) -> Val {
    let kvn = al_or(xa_air_h2l_known_vec_new_p(nth(0, args), valtbl), || xa_air_h2l_vs_plain_p(dst, st0));
    let kv = if al_truthy(&(kvn)) {
        kvn
    } else {
        if (ak0 == "vec") {
            true
        } else {
            al_or(
                (if pairp(orig_args) { xa_air_h2l_op_is_kind_p(nth(0, orig_args), kmap, "vec") } else { None }),
                || al_or(
                    (if al_truthy(&(has_a0)) { xa_air_h2l_op_is_kind_p(nth(0, args), kmap, "vec") } else { None }),
                    || if al_truthy(&(has_a0)) {
                        (!((xa_air_h2l_vs_hdr_get(nth(0, args), st0)).is_none()))
                    } else {
                        None
                    }
                )
            )
        }
    };
    xa_air_h2l_emit_vec_len(nth(0, args), dst, kvn, kv, st0)
}

/// Resolve the vector and index facts, including normalized negative constant indices.
// local
fn xa_air_h2l_lower_vec_ref_op(orig_args: Val, args: Val, valtbl: Val, blocks: Val, st0: Val, kmap: Val, dst: Val, has_a0: Val, ak0: Val, ak1: Val) -> Val {
    let is_i64 = (xa_air_v_op_type(nth(1, args), valtbl) == "i64");
    let b_const = if al_truthy(&(is_i64)) {
        None
    } else {
        xa_air_h2l_const_fixnum(nth(1, args), valtbl, blocks)
    };
    let kfix1 = if (!b_const.is_none()) {
        true
    } else {
        xa_air_h2l_arg_fix_p(1, ak1, orig_args, args, kmap, valtbl, blocks)
    };
    let cvi = xa_air_h2l_const_vec_info(nth(0, args), valtbl, blocks, st0);
    let kvn = if (!cvi.is_none()) {
        true
    } else {
        al_or(xa_air_h2l_known_vec_new_p(nth(0, args), valtbl), || xa_air_h2l_vs_plain_p(dst, st0))
    };
    let kv = if al_truthy(&(kvn)) {
        kvn
    } else {
        if (ak0 == "vec") {
            true
        } else {
            al_or(
                (if pairp(orig_args) { xa_air_h2l_op_is_kind_p(nth(0, orig_args), kmap, "vec") } else { None }),
                || al_or(
                    (if al_truthy(&(has_a0)) { xa_air_h2l_op_is_kind_p(nth(0, args), kmap, "vec") } else { None }),
                    || if al_truthy(&(has_a0)) {
                        (!((xa_air_h2l_vs_hdr_get(nth(0, args), st0)).is_none()))
                    } else {
                        None
                    }
                )
            )
        }
    };
    let ck0 = xa_air_h2l_const_nonneg_idx(nth(1, args), is_i64, b_const, 268435454);
    let ck = (if ck0.is_none() { xa_air_h2l_vs_negk(dst, st0) } else { ck0 });
    let nn = xa_air_h2l_idx_nonneg_p(nth(1, args), ck, valtbl);
    let cvi_inb = if (!cvi.is_none()) {
        if ((!ck.is_none()) && (ck < head(cvi))) {
            true
        } else {
            if al_truthy(&(xa_air_h2l_str_byte_idx_p(nth(1, args), valtbl))) {
                (head(cvi) >= 256)
            } else {
                None
            }
        }
    } else {
        None
    };
    let cvi_fix = (if (!cvi.is_none()) { tail(cvi) } else { None });
    xa_air_h2l_emit_vec_ref(nth(0, args), nth(1, args), is_i64, kfix1, nn, kvn, kv, ck, cvi_inb, cvi_fix, dst, st0)
}

/// Use a known string kind to omit the redundant length guard.
// local
fn xa_air_h2l_lower_str_len_op(orig_args: Val, args: Val, st0: Val, kmap: Val, dst: Val, has_a0: Val, ak0: Val) -> Val {
    let ks = if (ak0 == "string") {
        true
    } else {
        al_or(
            if pairp(orig_args) {
                xa_air_h2l_op_is_kind_p(nth(0, orig_args), kmap, "string")
            } else {
                None
            },
            || if al_truthy(&(has_a0)) {
                xa_air_h2l_op_is_kind_p(nth(0, args), kmap, "string")
            } else {
                None
            }
        )
    };
    xa_air_h2l_emit_str_len(nth(0, args), dst, ks, st0)
}

/// Resolve string and byte-index facts before emitting the guarded byte load.
// local
fn xa_air_h2l_lower_str_byte_op(orig_args: Val, args: Val, valtbl: Val, blocks: Val, st0: Val, kmap: Val, dst: Val, has_a0: Val, ak0: Val, ak1: Val) -> Val {
    let ks = if (ak0 == "string") {
        true
    } else {
        al_or(
            if pairp(orig_args) {
                xa_air_h2l_op_is_kind_p(nth(0, orig_args), kmap, "string")
            } else {
                None
            },
            || if al_truthy(&(has_a0)) {
                xa_air_h2l_op_is_kind_p(nth(0, args), kmap, "string")
            } else {
                None
            }
        )
    };
    let is_i64 = (xa_air_v_op_type(nth(1, args), valtbl) == "i64");
    let b_const = if al_truthy(&(is_i64)) {
        None
    } else {
        xa_air_h2l_const_fixnum(nth(1, args), valtbl, blocks)
    };
    let kfix1 = if (!b_const.is_none()) {
        true
    } else {
        xa_air_h2l_arg_fix_p(1, ak1, orig_args, args, kmap, valtbl, blocks)
    };
    let ck = xa_air_h2l_const_nonneg_idx(nth(1, args), is_i64, b_const, 2147483600);
    xa_air_h2l_emit_str_byte(nth(0, args), nth(1, args), is_i64, ks, kfix1, ck, dst, st0)
}

/// Dispatch `h.map.get` to its specialized 1-level inline HAMT fast path (`-O2` non-compact: symbol, fixnum,
/// short-string, or dynamic; `-O1`/`--wasm-compact`: symbol-only inline, delegating other keys to `rt_b_map_get_raw`).
// local
fn xa_air_h2l_lower_map_get_op(orig_args: Val, args: Val, valtbl: Val, blocks: Val, st0: Val, kmap: Val, dst: Val, has_a1: Val, ak1: Val) -> Val {
    let a1 = (if al_truthy(&(has_a1)) { nth(1, args) } else { None });
    let oa1 = (if (pairp(orig_args) && pairp(tail(orig_args))) { nth(1, orig_args) } else { None });
    let o2_p = xa_air_h2l_st_o2_p(st0);
    let ksym = if (ak1 == "symbol") {
        true
    } else {
        if (ak1 == "sym") {
            true
        } else {
            al_or(
                if (!oa1.is_none()) {
                    al_or(
                        xa_air_h2l_op_is_kind_p(oa1, kmap, "symbol"),
                        || xa_air_h2l_op_is_kind_p(oa1, kmap, "sym")
                    )
                } else {
                    None
                },
                || if al_truthy(&(has_a1)) {
                    al_or(xa_air_h2l_op_is_kind_p(a1, kmap, "symbol"), || xa_air_h2l_op_is_kind_p(a1, kmap, "sym"))
                } else {
                    None
                }
            )
        }
    };
    let kfix = if al_truthy(&(o2_p)) {
        if (!al_truthy(&(ksym))) {
            if al_truthy(&(has_a1)) {
                if (ak1 == "fix") {
                    true
                } else {
                    if (!((xa_air_h2l_const_fixnum(a1, valtbl, blocks)).is_none())) {
                        true
                    } else {
                        xa_air_h2l_arg_fix_p(1, ak1, orig_args, args, kmap, valtbl, blocks)
                    }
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
    let kstr = if al_truthy(&(o2_p)) {
        if (!al_truthy(&(ksym))) {
            if (!al_truthy(&(kfix))) {
                if al_truthy(&(has_a1)) {
                    if (ak1 == "string") {
                        true
                    } else {
                        if (ak1 == "str") {
                            true
                        } else {
                            al_or(
                                if (!oa1.is_none()) {
                                    al_or(
                                        xa_air_h2l_op_is_kind_p(oa1, kmap, "string"),
                                        || xa_air_h2l_op_is_kind_p(oa1, kmap, "str")
                                    )
                                } else {
                                    None
                                },
                                || al_or(xa_air_h2l_op_is_kind_p(a1, kmap, "string"), || xa_air_h2l_op_is_kind_p(a1, kmap, "str"))
                            )
                        }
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
    let may_id = if al_truthy(&(o2_p)) {
        if (!al_truthy(&(has_a1))) {
            true
        } else {
            al_or(
                xa_air_h2l_op_may_be_kind_p(a1, kmap, valtbl, blocks, "symbol"),
                || xa_air_h2l_op_may_be_kind_p(a1, kmap, valtbl, blocks, "fix")
            )
        }
    } else {
        None
    };
    if al_truthy(&(ksym)) {
        xa_air_h2l_emit_map_get(nth(0, args), a1, true, dst, st0)
    } else if al_truthy(&(kfix)) {
        xa_air_h2l_emit_map_get_fix(nth(0, args), a1, dst, st0)
    } else if al_truthy(&(kstr)) {
        xa_air_h2l_emit_map_get_str(nth(0, args), a1, dst, st0)
    } else if al_truthy(&(may_id)) {
        xa_air_h2l_emit_map_get(nth(0, args), a1, None, dst, st0)
    } else {
        xa_air_h2l_emit_map_get_raw(nth(0, args), a1, dst, st0)
    }
}

/// Resolve the map receiver and symbol key facts of a runtime `has` call and lower it inline.
// local
fn xa_air_h2l_lower_map_has_op(orig_args: Val, args: Val, st0: Val, kmap: Val, dst: Val, ak1: Val, ak2: Val) -> Val {
    let oa = (if (pairp(orig_args) && (xa_list_len(orig_args) == 3)) { orig_args } else { args });
    let km = if (ak1 == "map") {
        true
    } else {
        al_or(
            xa_air_h2l_op_is_kind_p(nth(1, oa), kmap, "map"),
            || xa_air_h2l_op_is_kind_p(nth(1, args), kmap, "map")
        )
    };
    let ks = if (ak2 == "symbol") {
        true
    } else {
        if (ak2 == "sym") {
            true
        } else {
            al_or(
                xa_air_h2l_op_is_kind_p(nth(2, oa), kmap, "symbol"),
                || al_or(
                    xa_air_h2l_op_is_kind_p(nth(2, oa), kmap, "sym"),
                    || al_or(
                        xa_air_h2l_op_is_kind_p(nth(2, args), kmap, "symbol"),
                        || xa_air_h2l_op_is_kind_p(nth(2, args), kmap, "sym")
                    )
                )
            )
        }
    };
    xa_air_h2l_emit_map_has(nth(1, args), nth(2, args), km, ks, dst, st0)
}

/// Reuse the raw f64 SSA value when it is a variable, otherwise call the boxer.
// local
fn xa_air_h2l_lower_f64_box_op(dsts: Val, args: Val, facts: Val, attrs: Val, st0: Val, dst: Val) -> Val {
    let fv = if al_eq(xa_air_v_op_tag(nth(0, args)), sym("var")) {
        xa_air_v_op_arg1(nth(0, args))
    } else {
        None
    };
    if fv.is_none() {
        xa_air_h2l_emit_facts(
            dsts,
            "call.rt",
            cons(vec![sym("imm-sym"), "rt_f64_box"], args),
            facts,
            attrs,
            st0
        )
    } else {
        tail(xa_air_h2l_box_f64_to(fv, dst, facts, attrs, st0))
    }
}

/// Pass the proven f64 kind to the unbox emitter when a redundant check can be skipped.
// local
fn xa_air_h2l_lower_f64_unbox_op(orig_args: Val, args: Val, st0: Val, kmap: Val, dst: Val, has_a0: Val, ak0: Val) -> Val {
    let kf = if (ak0 == "f64") {
        true
    } else {
        al_or(
            (if pairp(orig_args) { xa_air_h2l_op_is_kind_p(nth(0, orig_args), kmap, "f64") } else { None }),
            || (if al_truthy(&(has_a0)) { xa_air_h2l_op_is_kind_p(nth(0, args), kmap, "f64") } else { None })
        )
    };
    xa_air_h2l_emit_f64_unbox(nth(0, args), kf, dst, st0)
}

/// Resolve an exact typed vector kind and lower its runtime length call.
// local
fn xa_air_h2l_lower_rt_tvec_len(orig_args: Val, args: Val, st0: Val, kmap: Val, dst: Val, ak1: Val, cname: Val) -> Val {
    let kd = xa_air_h2l_tvec_len_kind(cname);
    xa_air_h2l_emit_tvec_len(nth(1, args), xa_air_h2l_tlen_subtag(kd), xa_air_h2l_arg_kind_p(1, ak1, orig_args, args, kmap, kd), cname, dst, st0)
}

/// Use kind, index, and bounds facts to lower a runtime typed vector read.
// local
fn xa_air_h2l_lower_rt_tvec_ref(orig_args: Val, args: Val, facts: Val, attrs: Val, valtbl: Val, blocks: Val, st0: Val, kmap: Val, dst: Val, ak1: Val, ak2: Val, cname: Val, tvk: Val, tvk0: Val) -> Val {
    let a1 = nth(2, args);
    let c2 = xa_air_h2l_const_fixnum(a1, valtbl, blocks);
    let kf2 = if (ak2 == "fix") {
        true
    } else {
        if (!c2.is_none()) {
            true
        } else {
            al_or(
                xa_air_h2l_op_is_kind_p(a1, kmap, "fix"),
                || xa_air_h2l_op_known_fix_p(a1, valtbl, blocks)
            )
        }
    };
    let ck1 = xa_air_h2l_const_nonneg_idx(a1, None, c2, 268435454);
    let ck = (if ck1.is_none() { xa_air_h2l_vs_negk(dst, st0) } else { ck1 });
    let known = if (cname == "rt_b_at") {
        (!tvk0.is_none())
    } else {
        xa_air_h2l_arg_kind_p(1, ak1, orig_args, args, kmap, xa_air_h2l_tvec_kind_str(tvk))
    };
    let vinb = xa_air_h2l_vs_inb_p(dst, st0);
    let inb = (if (!ck.is_none()) { vinb } else { (if al_truthy(&(vinb)) { sym("var") } else { None }) });
    xa_air_h2l_emit_tvec_ref(tvk, cname, nth(1, args), a1, known, ck, kf2, inb, dst, facts, attrs, st0)
}

/// Dispatch polymorphic len using known string, vector, or typed-vector facts.
// local
fn xa_air_h2l_lower_rt_len(ins: Val, dsts: Val, orig_args: Val, args: Val, facts: Val, src: Val, attrs: Val, valtbl: Val, st0: Val, kmap: Val, dst: Val, ak1: Val, cname: Val) -> Val {
    let a0 = nth(1, args);
    let oa0 = (if (pairp(orig_args) && pairp(tail(orig_args))) { nth(1, orig_args) } else { a0 });
    let ks = if (ak1 == "string") {
        true
    } else {
        al_or(
            xa_air_h2l_op_is_kind_p(oa0, kmap, "string"),
            || al_or(
                xa_air_h2l_op_is_kind_p(oa0, kmap, "str"),
                || al_or(xa_air_h2l_op_is_kind_p(a0, kmap, "string"), || xa_air_h2l_op_is_kind_p(a0, kmap, "str"))
            )
        )
    };
    let kvn = al_or(xa_air_h2l_known_vec_new_p(a0, valtbl), || xa_air_h2l_vs_plain_p(dst, st0));
    let kv = if al_truthy(&(kvn)) {
        kvn
    } else {
        if (ak1 == "vec") {
            true
        } else {
            al_or(
                xa_air_h2l_op_is_kind_p(oa0, kmap, "vec"),
                || al_or(
                    xa_air_h2l_op_is_kind_p(a0, kmap, "vec"),
                    || (!((xa_air_h2l_vs_hdr_get(a0, st0)).is_none()))
                )
            )
        }
    };
    let tl = xa_air_h2l_arg_tlen_kind(1, ak1, orig_args, args, kmap);
    if al_truthy(&(ks)) {
        xa_air_h2l_emit_str_len(a0, dst, true, st0)
    } else if al_truthy(&(kv)) {
        xa_air_h2l_emit_vec_len(a0, dst, kvn, true, st0)
    } else if ((!tl.is_none()) && (!dst.is_none())) {
        xa_air_h2l_emit_tvec_len(a0, xa_air_h2l_tlen_subtag(tl), true, cname, dst, st0)
    } else {
        xa_air_h2l_emit_inst(xa_air_mk_inst(dsts, xa_air_inst_op(ins), args, facts, src, attrs), st0)
    }
}

/// Dispatch polymorphic at to the best known string or vector path, or keep the call.
// local
fn xa_air_h2l_lower_rt_at(ins: Val, dsts: Val, orig_args: Val, args: Val, facts: Val, src: Val, attrs: Val, valtbl: Val, blocks: Val, st0: Val, kmap: Val, dst: Val, ak1: Val, ak2: Val) -> Val {
    let a0 = nth(1, args);
    let a1 = nth(2, args);
    let oa0 = (if (pairp(orig_args) && pairp(tail(orig_args))) { nth(1, orig_args) } else { a0 });
    let ks = if (ak1 == "string") {
        true
    } else {
        al_or(
            xa_air_h2l_op_is_kind_p(oa0, kmap, "string"),
            || al_or(
                xa_air_h2l_op_is_kind_p(oa0, kmap, "str"),
                || al_or(xa_air_h2l_op_is_kind_p(a0, kmap, "string"), || xa_air_h2l_op_is_kind_p(a0, kmap, "str"))
            )
        )
    };
    let kvn = al_or(xa_air_h2l_known_vec_new_p(a0, valtbl), || xa_air_h2l_vs_plain_p(dst, st0));
    let kv = if al_truthy(&(kvn)) {
        kvn
    } else {
        if (ak1 == "vec") {
            true
        } else {
            al_or(
                xa_air_h2l_op_is_kind_p(oa0, kmap, "vec"),
                || al_or(
                    xa_air_h2l_op_is_kind_p(a0, kmap, "vec"),
                    || (!((xa_air_h2l_vs_hdr_get(a0, st0)).is_none()))
                )
            )
        }
    };
    let c2 = xa_air_h2l_const_fixnum(a1, valtbl, blocks);
    let kf2 = if (ak2 == "fix") {
        true
    } else {
        if (!c2.is_none()) {
            true
        } else {
            al_or(
                xa_air_h2l_op_is_kind_p(a1, kmap, "fix"),
                || xa_air_h2l_op_known_fix_p(a1, valtbl, blocks)
            )
        }
    };
    let ck = xa_air_h2l_const_nonneg_idx(a1, None, c2, 268435454);
    if al_truthy(&(ks)) {
        xa_air_h2l_emit_str_byte(a0, a1, None, true, kf2, ck, dst, st0)
    } else if al_truthy(&(kv)) {
        let cvi = xa_air_h2l_const_vec_info(a0, valtbl, blocks, st0);
        let kvn1 = (if al_truthy(&(kvn)) { kvn } else { (!cvi.is_none()) });
        let cvi_inb = if (!cvi.is_none()) {
            if ((!ck.is_none()) && (ck < head(cvi))) {
                true
            } else {
                (if al_truthy(&(xa_air_h2l_str_byte_idx_p(a1, valtbl))) { (head(cvi) >= 256) } else { None })
            }
        } else {
            None
        };
        let cvi_fix = (if (!cvi.is_none()) { tail(cvi) } else { None });
        xa_air_h2l_emit_vec_ref(a0, a1, None, kf2, xa_air_h2l_idx_nonneg_p(a1, ck, valtbl), kvn1, true, ck, cvi_inb, cvi_fix, dst, st0)
    } else if (al_eq(xa_air_v_op_tag(a0), sym("var")) &&
        al_eq(xa_air_v_op_tag(a1), sym("var")) &&
        (!dst.is_none()) &&
        al_truthy(&(xa_air_h2l_op_may_be_kind_p(a0, kmap, valtbl, blocks, "vec")))) {
        xa_air_h2l_emit_at_fast(a0, a1, ck, kf2, dst, st0)
    } else {
        xa_air_h2l_emit_inst(xa_air_mk_inst(dsts, xa_air_inst_op(ins), args, facts, src, attrs), st0)
    }
}

/// Skip integer validation for the buffer mutation when the byte is a known fixnum, and the builder guards when a
/// dominating fact proves the builder.
// local
fn xa_air_h2l_lower_rt_push_byte(orig_args: Val, args: Val, valtbl: Val, blocks: Val, st0: Val, kmap: Val, dst: Val, ak1: Val, ak2: Val) -> Val {
    let b_op = nth(2, args);
    let kf = if (ak2 == "fix") {
        true
    } else {
        al_or(
            xa_air_h2l_op_is_kind_p(b_op, kmap, "fix"),
            || xa_air_h2l_op_known_fix_p(b_op, valtbl, blocks)
        )
    };
    xa_air_h2l_emit_strbuf_push_byte(args, kf, xa_air_h2l_arg_kind_p(1, ak1, orig_args, args, kmap, "strbuf"), dst, st0)
}

/// Resolve string and fixnum kind facts before entering the inline whitespace scan.
// local
fn xa_air_h2l_lower_rt_skip_ws(orig_args: Val, args: Val, valtbl: Val, blocks: Val, st0: Val, kmap: Val, dst: Val, ak1: Val, ak2: Val) -> Val {
    let a0 = nth(1, args);
    let a1 = nth(2, args);
    let oa0 = (if (pairp(orig_args) && pairp(tail(orig_args))) { nth(1, orig_args) } else { a0 });
    let oa1 = if (pairp(orig_args) && pairp(tail(orig_args)) && pairp(tail(tail(orig_args)))) {
        nth(2, orig_args)
    } else {
        a1
    };
    let ks = if (ak1 == "string") {
        true
    } else {
        al_or(
            xa_air_h2l_op_is_kind_p(oa0, kmap, "string"),
            || al_or(
                xa_air_h2l_op_is_kind_p(oa0, kmap, "str"),
                || al_or(xa_air_h2l_op_is_kind_p(a0, kmap, "string"), || xa_air_h2l_op_is_kind_p(a0, kmap, "str"))
            )
        )
    };
    let kf = if (ak2 == "fix") {
        true
    } else {
        al_or(
            xa_air_h2l_op_is_kind_p(oa1, kmap, "fix"),
            || al_or(
                xa_air_h2l_op_is_kind_p(a1, kmap, "fix"),
                || xa_air_h2l_op_known_fix_p(a1, valtbl, blocks)
            )
        )
    };
    xa_air_h2l_emit_skip_ws(a0, a1, ks, kf, dst, st0)
}

/// Unbox an explicit FP operation's operand, retaining the checked runtime conversion for unknown numeric values.
// local
fn xa_air_h2l_fpx_arg(op: Val, single: Val, orig: Val, kmap: Val, st: Val) -> Val {
    let known = al_or(
        xa_air_h2l_op_is_kind_p(op, kmap, "f64"),
        || al_or(
            xa_air_h2l_op_is_kind_p(orig, kmap, "f64"),
            || (!((xa_air_h2l_lookup_unboxed_f64(op, st)).is_none()))
        )
    );
    let raw = if al_truthy(&(known)) {
        xa_air_h2l_unbox_f64_chk(op, true, None, xa_air_h2l_st_src(st), st)
    } else {
        xa_air_h2l_emit_fresh("f64", "call.rt", vec![vec![sym("imm-sym"), "rt_f64_unbox"], op], st)
    };
    if al_truthy(&(single)) {
        xa_air_h2l_emit_fresh("f32", "l.cvt.f32.f64", vec![vec![sym("var"), head(raw)]], tail(raw))
    } else {
        raw
    }
}

/// Emit one explicitly fused operation; binary32 rounds operands first and widens only the result for boxing.
// local
fn xa_air_h2l_fpx_fma(single: Val, args: Val, orig: Val, kmap: Val, dst: Val, facts: Val, attrs: Val, st: Val) -> Val {
    let a = xa_air_h2l_fpx_arg(nth(1, args), single, nth(1, orig), kmap, st);
    let b = xa_air_h2l_fpx_arg(nth(2, args), single, nth(2, orig), kmap, tail(a));
    let c = xa_air_h2l_fpx_arg(nth(3, args), single, nth(3, orig), kmap, tail(b));
    let f = xa_air_h2l_emit_fresh(
        (if al_truthy(&(single)) { "f32" } else { "f64" }),
        "l.fma",
        vec![vec![sym("var"), head(a)], vec![sym("var"), head(b)], vec![sym("var"), head(c)]],
        tail(c)
    );
    let r = if al_truthy(&(single)) {
        xa_air_h2l_emit_fresh("f64", "l.cvt.f64.f32", vec![vec![sym("var"), head(f)]], tail(f))
    } else {
        f
    };
    tail(xa_air_h2l_box_f64_to(head(r), dst, facts, attrs, tail(r)))
}

/// Convert a checked integer's low 16 bits and box the widened result without intervening arithmetic.
// local
fn xa_air_h2l_fpx_widen(op: Val, known: Val, dst: Val, facts: Val, attrs: Val, st: Val) -> Val {
    let w = if al_truthy(&(known)) {
        xa_air_h2l_emit_fresh("i64", "l.val.bits", vec![op], st)
    } else {
        xa_air_h2l_emit_fresh("i64", "call.rt", vec![vec![sym("imm-sym"), "rt_val_to_i64"], op], st)
    };
    let i = if al_truthy(&(known)) {
        xa_air_h2l_emit_fresh(
            "i64",
            "l.sar",
            vec![vec![sym("var"), head(w)], vec![sym("imm-i"), 3]],
            tail(w)
        )
    } else {
        w
    };
    let f = xa_air_h2l_emit_fresh("f32", "l.f16.widen", vec![vec![sym("var"), head(i)]], tail(i));
    let r = xa_air_h2l_emit_fresh("f64", "l.cvt.f64.f32", vec![vec![sym("var"), head(f)]], tail(f));
    tail(xa_air_h2l_box_f64_to(head(r), dst, facts, attrs, tail(r)))
}

/// The narrowed unsigned 16-bit pattern always fits in a fixnum, so no integer allocation is needed.
// local
fn xa_air_h2l_fpx_narrow(op: Val, orig: Val, kmap: Val, dst: Val, st: Val) -> Val {
    let f = xa_air_h2l_fpx_arg(op, true, orig, kmap, st);
    let h = xa_air_h2l_emit_fresh("i64", "l.f16.narrow", vec![vec![sym("var"), head(f)]], tail(f));
    let w = xa_air_h2l_emit_fresh(
        "i64",
        "l.shl",
        vec![vec![sym("var"), head(h)], vec![sym("imm-i"), 3]],
        tail(h)
    );
    xa_air_h2l_emit_dst(
        dst,
        "val",
        "l.fix.word",
        vec![vec![sym("var"), head(w)]],
        vec![vec!["tag0", true]],
        tail(w)
    )
}

/// Specialize numeric runtime calls when operand facts justify a fast path.
/// Otherwise preserve the original call with its rewritten operands.
// local
fn xa_air_h2l_lower_rt_number(ins: Val, dsts: Val, orig_args: Val, args: Val, facts: Val, src: Val, attrs: Val, valtbl: Val, blocks: Val, st0: Val, kmap: Val, dst: Val, ak1: Val, cname: Val, blop: Val, cpred: Val) -> Val {
    if (al_truthy(&(dst)) &&
        ((cname == "rt_b_f64_fma") || (cname == "rt_b_f32_fma")) &&
        (xa_list_len(args) == 4)) {
        xa_air_h2l_fpx_fma((cname == "rt_b_f32_fma"), args, orig_args, kmap, dst, facts, attrs, st0)
    } else if (al_truthy(&(dst)) && (cname == "rt_b_f16_bits_to_f32") && (xa_list_len(args) == 2)) {
        xa_air_h2l_fpx_widen(nth(1, args), xa_air_h2l_arg_fix_p(1, ak1, orig_args, args, kmap, valtbl, blocks), dst, facts, attrs, st0)
    } else if (al_truthy(&(dst)) && (cname == "rt_b_f32_to_f16_bits") && (xa_list_len(args) == 2)) {
        xa_air_h2l_fpx_narrow(nth(1, args), nth(1, orig_args), kmap, dst, st0)
    } else if (al_truthy(&(xa_air_h2l_f2i_p(cname, args, valtbl, dst))) &&
        ((cname == "rt_b_f64_to_int") ||
            (!((xa_air_h2l_lookup_unboxed_f64(nth(1, args), st0)).is_none())) ||
            al_truthy(&(xa_air_h2l_arg_kind_p(1, ak1, orig_args, args, kmap, "f64"))))) {
        xa_air_h2l_emit_f64_to_int(cname, nth(1, args), xa_air_h2l_arg_kind_p(1, ak1, orig_args, args, kmap, "f64"), dst, st0)
    } else if (((cname == "rt_b_f64") || (cname == "rt_b_f64_i64")) &&
        (xa_list_len(args) == 2) &&
        (xa_air_v_op_type(nth(1, args), valtbl) == "val")) {
        let b_const = xa_air_h2l_const_fixnum(nth(1, args), valtbl, blocks);
        let kfix1 = if (!b_const.is_none()) {
            true
        } else {
            xa_air_h2l_arg_fix_p(1, ak1, orig_args, args, kmap, valtbl, blocks)
        };
        let uvf = xa_air_h2l_lookup_unboxed_f64(nth(1, args), st0);
        let kf64 = if (!uvf.is_none()) {
            true
        } else {
            xa_air_h2l_arg_kind_p(1, ak1, orig_args, args, kmap, "f64")
        };
        let non_str = (
            (!(al_truthy(&(xa_air_h2l_op_may_be_kind_p(nth(1, orig_args), kmap, valtbl, blocks, "string"))))) ||
            (!(al_truthy(&(xa_air_h2l_op_may_be_kind_p(nth(1, args), kmap, valtbl, blocks, "string")))))
        );
        let num_p = if (cname == "rt_b_f64_i64") {
            true
        } else {
            if al_truthy(&(non_str)) {
                non_str
            } else {
                al_or(
                    xa_air_h2l_op_is_num_p(nth(1, orig_args), valtbl, blocks, kmap, 3),
                    || xa_air_h2l_op_is_num_p(nth(1, args), valtbl, blocks, kmap, 3)
                )
            }
        };
        if al_truthy(&(kfix1)) {
            xa_air_h2l_emit_f64_from_fix(nth(1, args), b_const, dst, facts, attrs, st0)
        } else if al_truthy(&(kf64)) {
            let a1 = nth(1, args);
            let elide_d = (if (!dst.is_none()) { xa_sb_has_p(dst, xa_air_h2l_st_elidebox(st0)) } else { None });
            let is_var = al_eq(xa_air_v_op_tag(a1), sym("var"));
            let elide_s = if al_truthy(&(is_var)) {
                xa_sb_has_p(xa_air_v_op_arg1(a1), xa_air_h2l_st_elidebox(st0))
            } else {
                None
            };
            if dst.is_none() {
                st0
            } else if (al_truthy(&(is_var)) && (!al_truthy(&(elide_d))) && (!al_truthy(&(elide_s)))) {
                let brj = xa_air_h2l_fresh_blk(st0);
                let jblk = head(brj);
                let st1 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(jblk, vec![xa_air_v_op_arg1(a1)], src), tail(brj));
                let st2 = xa_air_h2l_open_blk(jblk, vec![vec![dst, "val", None]], None, st1);
                if uvf.is_none() {
                    st2
                } else {
                    xa_air_h2l_st_set_f64map(st2, xa_sb_put(dst, uvf, xa_air_h2l_st_f64map(st2)))
                }
            } else {
                let fr = xa_air_h2l_unbox_f64_chk(a1, true, None, src, st0);
                tail(xa_air_h2l_box_f64_to(head(fr), dst, facts, attrs, tail(fr)))
            }
        } else if ((!dst.is_none()) && al_truthy(&(xa_sb_has_p(dst, xa_air_h2l_st_elidebox(st0))))) {
            xa_air_h2l_emit_f64_dyn_unboxed_ex(nth(1, args), dst, num_p, st0)
        } else if al_truthy(&(num_p)) {
            xa_air_h2l_emit_f64_num(nth(1, args), dst, facts, attrs, st0)
        } else {
            xa_air_h2l_emit_inst(xa_air_mk_inst(dsts, xa_air_inst_op(ins), args, facts, src, attrs), st0)
        }
    } else if ((cname == "rt_b_f64_to_str") &&
        (xa_list_len(args) == 2) &&
        (xa_air_v_op_type(nth(1, args), valtbl) == "val")) {
        let b_const = xa_air_h2l_const_fixnum(nth(1, args), valtbl, blocks);
        let kfix1 = if (!b_const.is_none()) {
            true
        } else {
            xa_air_h2l_arg_fix_p(1, ak1, orig_args, args, kmap, valtbl, blocks)
        };
        xa_air_h2l_emit_f64_to_str(ins, args, orig_args, dsts, facts, attrs, kmap, kfix1, b_const, src, st0)
    } else if ((!blop.is_none()) &&
        (xa_list_len(args) == 3) &&
        (xa_air_v_op_type(nth(1, args), valtbl) == "val") &&
        (xa_air_v_op_type(nth(2, args), valtbl) == "val") &&
        al_truthy(&(xa_air_h2l_op_may_be_kind_p(nth(1, args), kmap, valtbl, blocks, "f64"))) &&
        al_truthy(&(xa_air_h2l_op_may_be_kind_p(nth(2, args), kmap, valtbl, blocks, "f64")))) {
        let ka = al_or(
            xa_air_h2l_op_is_kind_p(nth(1, orig_args), kmap, "f64"),
            || xa_air_h2l_op_is_kind_p(nth(1, args), kmap, "f64")
        );
        let kb = al_or(
            xa_air_h2l_op_is_kind_p(nth(2, orig_args), kmap, "f64"),
            || xa_air_h2l_op_is_kind_p(nth(2, args), kmap, "f64")
        );
        xa_air_h2l_emit_f64_bin(blop, cname, nth(1, args), nth(2, args), ka, kb, dst, facts, attrs, st0)
    } else if ((!xa_air_h2l_f64_un_lop(cname).is_none()) &&
        (xa_list_len(args) == 2) &&
        (xa_air_v_op_type(nth(1, args), valtbl) == "val") &&
        al_truthy(&(xa_air_h2l_op_may_be_kind_p(nth(1, args), kmap, valtbl, blocks, "f64")))) {
        let ka = al_or(
            xa_air_h2l_op_is_kind_p(nth(1, orig_args), kmap, "f64"),
            || xa_air_h2l_op_is_kind_p(nth(1, args), kmap, "f64")
        );
        xa_air_h2l_emit_f64_unop(xa_air_h2l_f64_un_lop(cname), cname, nth(1, args), ka, dst, facts, attrs, st0)
    } else if ((!cpred.is_none()) &&
        (xa_list_len(args) == 3) &&
        (xa_air_v_op_type(nth(1, args), valtbl) == "val") &&
        (xa_air_v_op_type(nth(2, args), valtbl) == "val") &&
        al_truthy(&(xa_air_h2l_op_may_be_kind_p(nth(1, args), kmap, valtbl, blocks, "f64"))) &&
        al_truthy(&(xa_air_h2l_op_may_be_kind_p(nth(2, args), kmap, valtbl, blocks, "f64")))) {
        let ka = al_or(
            xa_air_h2l_op_is_kind_p(nth(1, orig_args), kmap, "f64"),
            || xa_air_h2l_op_is_kind_p(nth(1, args), kmap, "f64")
        );
        let kb = al_or(
            xa_air_h2l_op_is_kind_p(nth(2, orig_args), kmap, "f64"),
            || xa_air_h2l_op_is_kind_p(nth(2, args), kmap, "f64")
        );
        xa_air_h2l_emit_f64_cmp(cpred, cname, nth(1, args), nth(2, args), ka, kb, dst, st0)
    } else {
        xa_air_h2l_emit_inst(xa_air_mk_inst(dsts, xa_air_inst_op(ins), args, facts, src, attrs), st0)
    }
}

/// True for an `f64-vec-sum` / `f64-vec-dot` runtime call with a destination and val operands: it lowers through the
/// raw-f64 entry (`xa-air-h2l-emit-f64v-red`), and the box-elision scan treats its result as an f64 box candidate.
pub fn xa_air_h2l_f64v_red_p(cname: Val, args: Val, dst: Val, valtbl: Val) -> Val {
    if (!dst.is_none()) {
        if ((cname == "rt_b_f64_vec_sum") &&
                (xa_list_len(args) == 2) &&
                (xa_air_v_op_type(nth(1, args), valtbl) == "val")) {
            true
        } else {
            if ((cname == "rt_b_f64_vec_dot") &&
                    (xa_list_len(args) == 3) &&
                    (xa_air_v_op_type(nth(1, args), valtbl) == "val") &&
                    (xa_air_v_op_type(nth(2, args), valtbl) == "val")) {
                true
            } else {
                if ((cname == "rt_ext_bytes_f32_dot_at") || (cname == "rt_ext_bytes_f32_l2_at")) {
                    (if (xa_list_len(args) == 5) { xa_air_h2l_all_val_ops_p(tail(args), valtbl) } else { None })
                } else {
                    None
                }
            }
        }
    } else {
        None
    }
}

/// Lower `f64-vec-sum` / `f64-vec-dot` through its raw-f64 runtime entry (`rt_b_f64_vec_sum_u` / `_dot_u`, the same
/// checks and charges): the result joins `f64-unbox-map`, and its box is built only when a boxed use remains.
pub fn xa_air_h2l_emit_f64v_red(cname: Val, args: Val, dst: Val, facts: Val, attrs: Val, st: Val) -> Val {
    let ur = xa_air_h2l_emit_fresh(
        "f64",
        "call.rt",
        cons(vec![sym("imm-sym"), concat(cname, "_u")], tail(args)),
        st
    );
    tail(xa_air_h2l_box_f64_to(head(ur), dst, facts, attrs, tail(ur)))
}

/// `(kind . entry)` for an `f64-vec-axpy` (allocating or in-place) or `f64-vec-scale` runtime call with a destination
/// and val operands: kind 'f64-sc1 (the scalar is operand 1, axpy) or 'f64-sc2 (operand 2, scale) and the raw-scalar
/// runtime entry `xa-air-h2l-emit-f64v-sc` lowers it through, else nil. The box-elision scans treat the scalar
/// operand as an unboxed f64 consumer and the vector operands as boxed uses.
pub fn xa_air_h2l_f64v_sc_site(cname: Val, args: Val, dst: Val, valtbl: Val) -> Val {
    let n = xa_list_len(args);
    if (dst.is_none() ||
        (n < 3) ||
        (n > 4) ||
        (!(al_truthy(&(xa_air_h2l_all_val_ops_p(tail(args), valtbl)))))) {
        None
    } else if ((n == 4) && (cname == "rt_b_f64_vec_axpy")) {
        cons(sym("f64-sc1"), "rt_b_f64_vec_axpy_u")
    } else if ((n == 4) && (cname == "rt_fbip_f64_vec_axpy")) {
        cons(sym("f64-sc1"), "rt_fbip_f64_vec_axpy_u")
    } else if ((n == 3) && (cname == "rt_b_f64_vec_scale")) {
        cons(sym("f64-sc2"), "rt_b_f64_vec_scale_u")
    } else {
        None
    }
}

/// True when every operand in `ops` has type `val`.
pub fn xa_air_h2l_all_val_ops_p(ops: Val, valtbl: Val) -> Val {
    if ops.is_none() {
        true
    } else if (!(xa_air_v_op_type(head(ops), valtbl) == "val")) {
        None
    } else {
        xa_air_h2l_all_val_ops_p(tail(ops), valtbl)
    }
}

/// Operand index of the f64 scalar of an `xa-air-h2l-f64v-sc-site` kind.
pub fn xa_air_h2l_f64v_sc_idx(kind: Val) -> Val {
    if al_eq(kind, sym("f64-sc1")) {
        1
    } else {
        2
    }
}

/// The vector operands (all but the callee symbol and the scalar) of an `xa-air-h2l-f64v-sc-site` call.
pub fn xa_air_h2l_f64v_sc_rest(kind: Val, args: Val) -> Val {
    if al_eq(kind, sym("f64-sc1")) {
        vec![nth(2, args), nth(3, args)]
    } else {
        vec![nth(1, args)]
    }
}

/// Lower an `xa-air-h2l-f64v-sc-site` call through its raw-scalar entry when the scalar is unboxed in `f64-unbox-map`
/// (its box may be elided) or proven `f64` (its payload is read directly), so neither the caller nor the runtime boxes
/// or re-checks it; any other scalar keeps the boxed call, whose scalar check raises "expected an f64 value".
pub fn xa_air_h2l_emit_f64v_sc(site: Val, ins: Val, dsts: Val, orig_args: Val, args: Val, facts: Val, src: Val, attrs: Val, kmap: Val, st: Val) -> Val {
    let si = xa_air_h2l_f64v_sc_idx(head(site));
    let sc_op = nth(si, args);
    let uv = xa_air_h2l_lookup_unboxed_f64(sc_op, st);
    if (uv.is_none() &&
        (!(al_truthy(&(xa_air_h2l_arg_kind_p(si, None, orig_args, args, kmap, "f64")))))) {
        xa_air_h2l_emit_inst(xa_air_mk_inst(dsts, xa_air_inst_op(ins), args, facts, src, attrs), st)
    } else {
        let fr = if uv.is_none() {
            xa_air_h2l_emit_fresh(
                "f64",
                "l.load",
                vec![vec![sym("imm-type"), "f64"], sc_op, vec![sym("imm-i"), 3]],
                st
            )
        } else {
            cons(uv, st)
        };
        let rv = vec![sym("var"), head(fr)];
        let uargs = if (si == 1) {
            vec![vec![sym("imm-sym"), tail(site)], rv, nth(2, args), nth(3, args)]
        } else {
            vec![vec![sym("imm-sym"), tail(site)], nth(1, args), rv]
        };
        xa_air_h2l_emit_inst(xa_air_mk_inst(dsts, "call.rt", uargs, facts, src, attrs), tail(fr))
    }
}

/// Specialize runtime container and byte operations before trying the numeric paths.
// local
fn xa_air_h2l_lower_rt_access(ins: Val, dsts: Val, orig_args: Val, args: Val, facts: Val, src: Val, attrs: Val, valtbl: Val, blocks: Val, st0: Val, kmap: Val, dst: Val, ak1: Val, ak2: Val, cname: Val, tvk: Val, tvk0: Val, blop: Val, cpred: Val) -> Val {
    if al_truthy(&(xa_air_h2l_f64v_red_p(cname, args, dst, valtbl))) {
        xa_air_h2l_emit_f64v_red(cname, args, dst, facts, attrs, st0)
    } else if (!((xa_air_h2l_f64v_sc_site(cname, args, dst, valtbl)).is_none())) {
        xa_air_h2l_emit_f64v_sc(xa_air_h2l_f64v_sc_site(cname, args, dst, valtbl), ins, dsts, orig_args, args, facts, src, attrs, kmap, st0)
    } else if ((cname == "rt_b_map_has") &&
        (xa_list_len(args) == 3) &&
        (!dst.is_none()) &&
        al_eq(xa_air_v_op_tag(nth(1, args)), sym("var")) &&
        al_eq(xa_air_v_op_tag(nth(2, args)), sym("var")) &&
        (xa_air_v_op_type(nth(1, args), valtbl) == "val") &&
        (xa_air_v_op_type(nth(2, args), valtbl) == "val") &&
        al_truthy(&(xa_air_h2l_op_may_be_kind_p(nth(1, args), kmap, valtbl, blocks, "map"))) &&
        al_truthy(&(xa_air_h2l_op_may_be_kind_p(nth(2, args), kmap, valtbl, blocks, "symbol")))) {
        xa_air_h2l_lower_map_has_op(orig_args, args, st0, kmap, dst, ak1, ak2)
    } else if ((cname == "rt_b_numberp") &&
        (xa_list_len(args) == 2) &&
        (xa_air_v_op_type(nth(1, args), valtbl) == "val")) {
        if al_truthy(&(xa_air_h2l_arg_fix_p(1, ak1, orig_args, args, kmap, valtbl, blocks))) {
            xa_air_h2l_emit_dst(dst, "val", "h.const", vec![vec![sym("imm-t")]], None, st0)
        } else {
            xa_air_h2l_emit_numberp(nth(1, args), dst, st0)
        }
    } else if ((!dst.is_none()) &&
        (!((xa_air_h2l_vs_len_known(dst, st0)).is_none())) &&
        (al_truthy(&(xa_air_h2l_vs_tlen_rt_p(cname))) || (cname == "rt_b_len")) &&
        (xa_list_len(args) == 2)) {
        xa_air_h2l_emit_const_len(xa_air_h2l_vs_len_known(dst, st0), dst, st0)
    } else if ((!xa_air_h2l_tvec_len_kind(cname).is_none()) &&
        (xa_list_len(args) == 2) &&
        al_eq(xa_air_v_op_tag(nth(1, args)), sym("var")) &&
        (xa_air_v_op_type(nth(1, args), valtbl) == "val") &&
        (!dst.is_none()) &&
        al_truthy(&(xa_air_h2l_op_may_be_kind_p(nth(1, args), kmap, valtbl, blocks, xa_air_h2l_tvec_len_kind(cname))))) {
        xa_air_h2l_lower_rt_tvec_len(orig_args, args, st0, kmap, dst, ak1, cname)
    } else if ((!tvk.is_none()) &&
        (((!dst.is_none()) && al_truthy(&(xa_sb_has_p(dst, xa_air_h2l_st_elidebox(st0))))) ||
            al_truthy(&(xa_air_h2l_op_may_be_kind_p(nth(1, args), kmap, valtbl, blocks, xa_air_h2l_tvec_kind_str(tvk)))))) {
        xa_air_h2l_lower_rt_tvec_ref(orig_args, args, facts, attrs, valtbl, blocks, st0, kmap, dst, ak1, ak2, cname, tvk, tvk0)
    } else if ((cname == "rt_b_len") &&
        (xa_list_len(args) == 2) &&
        (xa_air_v_op_type(nth(1, args), valtbl) == "val")) {
        xa_air_h2l_lower_rt_len(ins, dsts, orig_args, args, facts, src, attrs, valtbl, st0, kmap, dst, ak1, cname)
    } else if ((cname == "rt_b_nth") &&
        (xa_list_len(args) == 3) &&
        al_eq(xa_air_v_op_tag(nth(2, args)), sym("var")) &&
        (xa_air_v_op_type(nth(2, args), valtbl) == "val") &&
        al_truthy(&(xa_air_h2l_op_may_be_kind_p(nth(2, args), kmap, valtbl, blocks, "pair"))) &&
        al_truthy(&({
            let c = xa_air_h2l_const_fixnum(nth(1, args), valtbl, blocks);
            (pairp(c) && ((tail(c) >= 0) && (tail(c) <= 3)))
        }))) {
        xa_air_h2l_emit_nth(tail(xa_air_h2l_const_fixnum(nth(1, args), valtbl, blocks)), nth(2, args), dst, st0)
    } else if ((cname == "rt_b_at") &&
        (xa_list_len(args) == 3) &&
        (xa_air_v_op_type(nth(1, args), valtbl) == "val") &&
        (xa_air_v_op_type(nth(2, args), valtbl) == "val")) {
        xa_air_h2l_lower_rt_at(ins, dsts, orig_args, args, facts, src, attrs, valtbl, blocks, st0, kmap, dst, ak1, ak2)
    } else if ((!dst.is_none()) &&
        (!xa_air_h2l_packed_set_kind(cname).is_none()) &&
        (xa_list_len(args) == 4) &&
        al_eq(xa_air_v_op_tag(nth(1, args)), sym("var")) &&
        (xa_air_v_op_type(nth(1, args), valtbl) == "val") &&
        (xa_air_v_op_type(nth(2, args), valtbl) == "val") &&
        (xa_air_v_op_type(nth(3, args), valtbl) == "val")) {
        let ek = xa_air_h2l_packed_set_kind(cname);
        let kv = xa_air_h2l_arg_kind_p(1, ak1, orig_args, args, kmap, xa_air_h2l_tvec_kind_str(ek));
        let ki = xa_air_h2l_arg_fix_p(2, ak2, orig_args, args, kmap, valtbl, blocks);
        let kx = if al_truthy(&(xa_air_h2l_tvec_float_p(ek))) {
            xa_air_h2l_arg_kind_p(3, None, orig_args, args, kmap, "f64")
        } else {
            xa_air_h2l_arg_fix_p(3, None, orig_args, args, kmap, valtbl, blocks)
        };
        xa_air_h2l_emit_packed_set(ek, args, kv, ki, kx, dst, st0)
    } else if ((!dst.is_none()) &&
        (xa_word_u8set_width(cname) > 0) &&
        (xa_list_len(args) == 4) &&
        al_eq(xa_air_v_op_tag(nth(1, args)), sym("var")) &&
        (xa_air_v_op_type(nth(1, args), valtbl) == "val") &&
        (xa_air_v_op_type(nth(2, args), valtbl) == "val") &&
        (xa_air_v_op_type(nth(3, args), valtbl) == "val")) {
        let w = xa_word_u8set_width(cname);
        let kv = xa_air_h2l_arg_kind_p(1, ak1, orig_args, args, kmap, "u8-vec");
        let ck = xa_air_h2l_const_nonneg_idx(nth(2, args), None, xa_air_h2l_const_fixnum(nth(2, args), valtbl, blocks), 268435450);
        let ki = if (!ck.is_none()) {
            true
        } else {
            xa_air_h2l_arg_fix_p(2, ak2, orig_args, args, kmap, valtbl, blocks)
        };
        let kx = xa_air_h2l_arg_fix_p(3, None, orig_args, args, kmap, valtbl, blocks);
        xa_air_h2l_word_emit_u8set(w, args, kv, ki, kx, ck, dst, st0)
    } else if ((cname == "rt_fbip_strbuf_push_byte") &&
        (!dst.is_none()) &&
        (xa_list_len(args) == 3) &&
        al_eq(xa_air_v_op_tag(nth(1, args)), sym("var")) &&
        (xa_air_v_op_type(nth(1, args), valtbl) == "val") &&
        (xa_air_v_op_type(nth(2, args), valtbl) == "val")) {
        xa_air_h2l_lower_rt_push_byte(orig_args, args, valtbl, blocks, st0, kmap, dst, ak1, ak2)
    } else if al_truthy(&(xa_air_h2l_word_f2b_p(cname, args, valtbl, dst))) {
        xa_air_h2l_word_emit_f2b(
            nth(1, args),
            xa_air_h2l_arg_kind_p(1, ak1, orig_args, args, kmap, "f64"),
            dst,
            st0
        )
    } else if al_truthy(&(xa_air_h2l_word_bitop_p(cname, args, valtbl, dst))) {
        xa_air_h2l_word_emit_bitop(
            cname,
            nth(1, args),
            xa_air_h2l_arg_fix_p(1, ak1, orig_args, args, kmap, valtbl, blocks),
            dst,
            st0
        )
    } else if al_truthy(&(xa_air_h2l_word_b2f_p(cname, args, valtbl))) {
        xa_air_h2l_word_emit_b2f(
            nth(1, args),
            xa_air_h2l_arg_fix_p(1, ak1, orig_args, args, kmap, valtbl, blocks),
            dst,
            facts,
            attrs,
            st0
        )
    } else if al_truthy(&(xa_air_h2l_word_f64_p(cname, args, valtbl))) {
        xa_air_h2l_word_emit_f64(
            cname,
            args,
            orig_args,
            ak1,
            ak2,
            kmap,
            valtbl,
            blocks,
            dst,
            facts,
            attrs,
            st0
        )
    } else if al_truthy(&(xa_air_h2l_word_p(cname, args, orig_args, ak1, kmap, valtbl, dst))) {
        xa_air_h2l_word_emit(cname, args, orig_args, ak1, ak2, kmap, valtbl, blocks, dst, st0)
    } else if al_truthy(&(xa_word_u64_call_p(cname, args, dst, valtbl))) {
        xa_word_u64_emit(cname, args, orig_args, kmap, valtbl, blocks, dst, st0)
    } else if ((cname == "rt_b_bytes_skip_ws") &&
        (xa_list_len(args) == 3) &&
        al_eq(xa_air_v_op_tag(nth(1, args)), sym("var")) &&
        al_eq(xa_air_v_op_tag(nth(2, args)), sym("var")) &&
        (xa_air_v_op_type(nth(1, args), valtbl) == "val") &&
        (xa_air_v_op_type(nth(2, args), valtbl) == "val") &&
        al_truthy(&(xa_air_h2l_op_may_be_kind_p(nth(1, args), kmap, valtbl, blocks, "string")))) {
        xa_air_h2l_lower_rt_skip_ws(orig_args, args, valtbl, blocks, st0, kmap, dst, ak1, ak2)
    } else {
        xa_air_h2l_lower_rt_number(ins, dsts, orig_args, args, facts, src, attrs, valtbl, blocks, st0, kmap, dst, ak1, cname, blop, cpred)
    }
}

/// Resolve the eligible runtime callee and carry its kind and unboxed-f64 hints into specialization.
// local
fn xa_air_h2l_lower_rt_call(ins: Val, dsts: Val, orig_args: Val, args: Val, facts: Val, src: Val, attrs: Val, valtbl: Val, blocks: Val, st0: Val, kmap: Val, dst: Val, ak1: Val, ak2: Val) -> Val {
    let cname = (xa_air_v_op_arg1(nth(0, args))).to_string();
    let f64_name = string_eq_at(cname, 0, "rt_b_f64_");
    let blop = (if al_truthy(&(f64_name)) { xa_air_h2l_f64_bin_lop(cname) } else { None });
    let cpred = (if al_truthy(&(f64_name)) { xa_air_h2l_f64_cmp_pred(cname) } else { None });
    let tvk0 = xa_air_h2l_tvec_ref_kind(cname, args, orig_args, dsts, attrs, kmap, valtbl);
    let tvk = if (tvk0.is_none() &&
            (!dst.is_none()) &&
            (xa_list_len(args) == 3) &&
            ((cname == "rt_b_at") || (cname == "rt_b_f64_vec_ref")) &&
            al_truthy(&(xa_sb_has_p(dst, xa_air_h2l_st_elidebox(st0))))) {
        sym("f64")
    } else {
        tvk0
    };
    xa_air_h2l_lower_rt_access(ins, dsts, orig_args, args, facts, src, attrs, valtbl, blocks, st0, kmap, dst, ak1, ak2, cname, tvk, tvk0, blop, cpred)
}

/// Specialize arithmetic and comparisons, or emit the runtime or unchanged instruction fallback.
// local
fn xa_air_h2l_lower_arith_or_rt(ins: Val, op: Val, dsts: Val, orig_args: Val, args: Val, facts: Val, src: Val, attrs: Val, valtbl: Val, blocks: Val, st0: Val, kmap: Val, dst: Val, has_a0: Val, has_a1: Val, ak0: Val, ak1: Val) -> Val {
    let fx_p = string_eq_at(op, 0, "h.fx.");
    let gai = (if al_truthy(&(fx_p)) { None } else { xa_air_h2l_gen_arith_info_attrs(op, attrs) });
    let gci = (if al_truthy(&(fx_p)) { None } else { xa_air_h2l_gen_cmp_info(op) });
    if ((al_truthy(&(fx_p)) &&
            ((!xa_air_h2l_fx_bin_l_op(op).is_none()) ||
                (!xa_air_h2l_fx_cmp_l_op(op).is_none()) ||
                (op == "h.fx.mul") ||
                (op == "h.fx.shl") ||
                (op == "h.fx.shr") ||
                (op == "h.fx.div") ||
                (op == "h.fx.mod"))) ||
        (!gai.is_none()) ||
        (!gci.is_none()) ||
        (op == "h.div") ||
        (op == "h.mod")) {
        let a_const = if al_truthy(&(has_a0)) {
            xa_air_h2l_const_fixnum(nth(0, args), valtbl, blocks)
        } else {
            None
        };
        let b_const = if al_truthy(&(has_a1)) {
            xa_air_h2l_const_fixnum(nth(1, args), valtbl, blocks)
        } else {
            None
        };
        let kfix0 = if (!a_const.is_none()) {
            true
        } else {
            xa_air_h2l_arg_fix_p(0, ak0, orig_args, args, kmap, valtbl, blocks)
        };
        let kfix1 = if (!b_const.is_none()) {
            true
        } else {
            xa_air_h2l_arg_fix_p(1, ak1, orig_args, args, kmap, valtbl, blocks)
        };
        let dvp = if ((op == "h.fx.eq") && (!dst.is_none())) {
            xa_air_h2l_fx_eq0_mod(orig_args, args, a_const, b_const, valtbl, blocks, xa_air_h2l_st_subst(st0))
        } else {
            None
        };
        if (!dvp.is_none()) {
            xa_air_h2l_emit_fx_divisible(head(dvp), tail(dvp), dst, st0)
        } else if (!gai.is_none()) {
            xa_air_h2l_emit_gen_arith(gai, nth(0, args), nth(1, args), dst, kfix0, kfix1, a_const, b_const, st0)
        } else if (!gci.is_none()) {
            xa_air_h2l_emit_gen_cmp(gci, nth(0, args), nth(1, args), dst, kfix0, kfix1, a_const, b_const, st0)
        } else if ((op == "h.div") || (op == "h.mod")) {
            xa_air_h2l_emit_gen_divmod(
                (op == "h.div"),
                nth(0, args),
                nth(1, args),
                dst,
                kfix0,
                kfix1,
                a_const,
                b_const,
                st0
            )
        } else {
            xa_air_h2l_emit_fx(op, nth(0, args), nth(1, args), dst, attrs, kfix0, kfix1, a_const, b_const, st0)
        }
    } else {
        let rtn = xa_air_h2l_rt_op_name(op, args);
        if rtn.is_none() {
            xa_air_h2l_emit_inst(
                if al_eq(args, orig_args) {
                    ins
                } else {
                    xa_air_mk_inst(dsts, xa_air_inst_op(ins), args, facts, src, attrs)
                },
                st0
            )
        } else {
            let br = xa_air_h2l_box_i64_idx_op(op, args, valtbl, st0);
            let rargs = head(br);
            let st1 = tail(br);
            let rattrs = xa_air_h2l_reuse_attrs(op, attrs);
            xa_air_h2l_emit_facts(dsts, "call.rt", cons(vec![sym("imm-sym"), rtn], rargs), facts, rattrs, st1)
        }
    }
}

/// Legalize container reads and f64 boxing, then dispatch runtime calls and arithmetic.
pub fn xa_air_h2l_inst_slow(ins: Val, op: Val, dsts: Val, orig_args: Val, args: Val, facts: Val, src: Val, attrs: Val, valtbl: Val, blocks: Val, st0: Val) -> Val {
    let kmap = xa_air_h2l_st_kmap(st0);
    let dst = (if pairp(dsts) { nth(0, head(dsts)) } else { None });
    let d0ty = (if pairp(dsts) { xa_air_v_dst_type(head(dsts)) } else { None });
    let has_a0 = pairp(args);
    let has_a1 = (if al_truthy(&(has_a0)) { pairp(tail(args)) } else { None });
    let ak0 = (if attrs.is_none() { None } else { tail(xa_air_v_get_attr(attrs, "k0")) });
    let ak1 = (if attrs.is_none() { None } else { tail(xa_air_v_get_attr(attrs, "k1")) });
    let ak2 = (if attrs.is_none() { None } else { tail(xa_air_v_get_attr(attrs, "k2")) });
    if ((op == "h.vec.len") && (!((xa_air_h2l_vs_len_known(dst, st0)).is_none()))) {
        xa_air_h2l_emit_const_len(xa_air_h2l_vs_len_known(dst, st0), dst, st0)
    } else if ((op == "h.vec.len") &&
        al_truthy(&(has_a0)) &&
        al_truthy(&(xa_air_h2l_op_may_be_kind_p(nth(0, args), kmap, valtbl, blocks, "vec")))) {
        xa_air_h2l_lower_vec_len_op(orig_args, args, valtbl, st0, kmap, dst, has_a0, ak0)
    } else if ((op == "h.vec.ref") &&
        al_truthy(&(has_a0)) &&
        al_truthy(&(xa_air_h2l_op_may_be_kind_p(nth(0, args), kmap, valtbl, blocks, "vec")))) {
        xa_air_h2l_lower_vec_ref_op(orig_args, args, valtbl, blocks, st0, kmap, dst, has_a0, ak0, ak1)
    } else if ((op == "h.str.len") &&
        al_truthy(&(has_a0)) &&
        al_truthy(&(xa_air_h2l_op_may_be_kind_p(nth(0, args), kmap, valtbl, blocks, "string")))) {
        xa_air_h2l_lower_str_len_op(orig_args, args, st0, kmap, dst, has_a0, ak0)
    } else if ((op == "h.str.byte") &&
        al_truthy(&(has_a0)) &&
        al_truthy(&(xa_air_h2l_op_may_be_kind_p(nth(0, args), kmap, valtbl, blocks, "string")))) {
        xa_air_h2l_lower_str_byte_op(orig_args, args, valtbl, blocks, st0, kmap, dst, has_a0, ak0, ak1)
    } else if ((op == "h.map.get") &&
        ((ak0 == "map") ||
            (pairp(orig_args) && al_truthy(&(xa_air_h2l_op_is_kind_p(nth(0, orig_args), kmap, "map")))) ||
            (al_truthy(&(has_a0)) && al_truthy(&(xa_air_h2l_op_is_kind_p(nth(0, args), kmap, "map")))))) {
        xa_air_h2l_lower_map_get_op(orig_args, args, valtbl, blocks, st0, kmap, dst, has_a1, ak1)
    } else if ((op == "h.f64.box") &&
        (xa_list_len(args) == 1) &&
        (xa_air_v_op_type(nth(0, args), valtbl) == "f64") &&
        (d0ty.is_none() || (d0ty == "val"))) {
        xa_air_h2l_lower_f64_box_op(dsts, args, facts, attrs, st0, dst)
    } else if ((op == "h.f64.unbox") &&
        (xa_list_len(args) == 1) &&
        (xa_air_v_op_type(nth(0, args), valtbl) == "val") &&
        (d0ty == "f64") &&
        al_truthy(&(xa_air_h2l_op_may_be_kind_p(nth(0, args), kmap, valtbl, blocks, "f64")))) {
        xa_air_h2l_lower_f64_unbox_op(orig_args, args, st0, kmap, dst, has_a0, ak0)
    } else if ((op == "call.rt") &&
        pairp(dsts) &&
        tail(dsts).is_none() &&
        (d0ty.is_none() || (d0ty == "val")) &&
        pairp(args) &&
        al_eq(xa_air_v_op_tag(nth(0, args)), sym("imm-sym")) &&
        al_truthy(&({
            let cn = (xa_air_v_op_arg1(nth(0, args))).to_string();
            let ca = xa_air_v_get_attr(attrs, "cap");
            if (ca.is_none() || (tail(ca).to_string() == "ffi")) {
                al_or(
                    xa_air_h2l_ffi_f64_read_p(cn, args, valtbl),
                    || al_or(
                        xa_air_h2l_ffi_f64_write_p(cn, args, valtbl),
                        || xa_air_h2l_ffi_f64_dot_p(cn, args, dst, valtbl)
                    )
                )
            } else {
                None
            }
        }))) {
        let cn = (xa_air_v_op_arg1(nth(0, args))).to_string();
        if al_truthy(&(xa_air_h2l_ffi_f64_read_p(cn, args, valtbl))) {
            xa_air_h2l_emit_ffi_f64_read((cn == "rt_ffi_read_f32"), args, orig_args, valtbl, blocks, kmap, dst, facts, attrs, st0)
        } else if al_truthy(&(xa_air_h2l_ffi_f64_write_p(cn, args, valtbl))) {
            xa_air_h2l_emit_ffi_f64_write((cn == "rt_ffi_write_f32"), args, orig_args, valtbl, blocks, kmap, dst, attrs, st0)
        } else {
            xa_air_h2l_emit_ffi_f64_dot(args, dst, facts, attrs, st0)
        }
    } else if ((op == "call.rt") &&
        pairp(dsts) &&
        tail(dsts).is_none() &&
        (d0ty.is_none() || (d0ty == "val")) &&
        pairp(args) &&
        al_eq(xa_air_v_op_tag(nth(0, args)), sym("imm-sym")) &&
        al_truthy(&({
            let cn = (xa_air_v_op_arg1(nth(0, args))).to_string();
            al_or(
                if (cn == "rt_ffi_memcpy") {
                    if (xa_list_len(args) == 4) {
                        {
                            let kc = xa_air_h2l_const_fixnum(nth(3, args), valtbl, blocks);
                            ((!kc.is_none()) && ((tail(kc) >= 0) && (tail(kc) <= 64)))
                        }
                    } else {
                        None
                    }
                } else {
                    None
                },
                || if (cn == "rt_ffi_copy_at") {
                    if (xa_list_len(args) == 6) {
                        {
                            let kc = xa_air_h2l_const_fixnum(nth(5, args), valtbl, blocks);
                            ((!kc.is_none()) && ((tail(kc) >= 0) && (tail(kc) <= 64)))
                        }
                    } else {
                        None
                    }
                } else {
                    None
                }
            )
        }))) {
        let cat_p = ((xa_air_v_op_arg1(nth(0, args))).to_string() == "rt_ffi_copy_at");
        xa_air_h2l_emit_ffi_copy(cat_p, args, orig_args, tail(xa_air_h2l_const_fixnum(nth((if al_truthy(&(cat_p)) { 5 } else { 3 }), args), valtbl, blocks)), valtbl, blocks, kmap, dst, attrs, st0)
    } else if ((op == "call.rt") &&
        (dsts.is_none() || (tail(dsts).is_none() && (d0ty.is_none() || (d0ty == "val")))) &&
        pairp(args) &&
        (xa_list_len(args) == 2) &&
        al_eq(xa_air_v_op_tag(nth(0, args)), sym("imm-sym")) &&
        al_truthy(&({
            let cn = (xa_air_v_op_arg1(nth(0, args))).to_string();
            ((cn == "rt_b_print") || (cn == "rt_b_print_err"))
        })) &&
        al_truthy(&(xa_air_h2l_arg_kind_p(1, ak1, orig_args, args, kmap, "string")))) {
        let cn = if ((xa_air_v_op_arg1(nth(0, args))).to_string() == "rt_b_print") {
            "rt_b_print_str"
        } else {
            "rt_b_print_err_str"
        };
        xa_air_h2l_emit_inst(
            xa_air_mk_inst(dsts, "call.rt", vec![vec![sym("imm-sym"), cn], nth(1, args)], facts, src, attrs),
            st0
        )
    } else if ((op == "call.rt") &&
        pairp(dsts) &&
        tail(dsts).is_none() &&
        (d0ty.is_none() || (d0ty == "val")) &&
        (xa_air_v_get_attr(attrs, "cap")).is_none() &&
        pairp(args) &&
        al_eq(xa_air_v_op_tag(nth(0, args)), sym("imm-sym"))) {
        xa_air_h2l_lower_rt_call(ins, dsts, orig_args, args, facts, src, attrs, valtbl, blocks, st0, kmap, dst, ak1, ak2)
    } else {
        xa_air_h2l_lower_arith_or_rt(ins, op, dsts, orig_args, args, facts, src, attrs, valtbl, blocks, st0, kmap, dst, has_a0, has_a1, ak0, ak1)
    }
}

/// Skip a read replaced by a dominating one, fold a decided length comparison ('t / 'f), or lower normally (nil).
// local
fn xa_air_h2l_vs_action(dsts: Val, vs: Val) -> Val {
    if ((!vs.is_none()) && pairp(dsts) && tail(dsts).is_none()) {
        let dst = head(head(dsts));
        if al_truthy(&(xa_sb_has_p(dst, vs[0]))) {
            sym("skip")
        } else {
            xa_sb_get_val(dst, vs[5])
        }
    } else {
        None
    }
}

/// True when operand list `args` references SSA variable `vn`.
// local
fn xa_air_h2l_args_has_var_p(args: Val, vn: Val) -> Val {
    if args.is_none() {
        None
    } else if (al_eq(xa_air_v_op_tag(head(args)), sym("var")) && (xa_air_v_op_arg1(head(args)) == vn)) {
        true
    } else {
        xa_air_h2l_args_has_var_p(tail(args), vn)
    }
}

/// True when `insts[j..lim)` reaches an `h.fx.*` instruction consuming `dst` after only pure non-trapping `h.const`/`copy` ops.
// local
fn xa_air_h2l_fx_next_p(insts: Val, j: Val, lim: Val, dst: Val) -> Val {
    if (j >= lim) {
        None
    } else {
        let ni = al_vec_ref(insts, j);
        let nop = xa_air_inst_op(ni).to_string();
        if ((nop == "h.const") || (nop == "h.copy") || (nop == "l.copy")) {
            xa_air_h2l_fx_next_p(insts, al_wrap((j + 1)), lim, dst)
        } else if (al_truthy(&(string_eq_at(nop, 0, "h.fx."))) &&
            ((!xa_air_h2l_fx_bin_l_op(nop).is_none()) ||
                (!xa_air_h2l_fx_cmp_l_op(nop).is_none()) ||
                (nop == "h.fx.mul") ||
                (nop == "h.fx.shl") ||
                (nop == "h.fx.shr") ||
                (nop == "h.fx.div") ||
                (nop == "h.fx.mod")) &&
            al_truthy(&(xa_air_h2l_args_has_var_p(xa_air_inst_args(ni), dst)))) {
            true
        } else {
            None
        }
    }
}

/// Tag an `rt_b_i64_vec_ref` call with transient `fxuse` when its result is immediately consumed by `h.fx.*`
/// (after only pure constants/copies) and the receiver may be an `i64-vec`, so out-of-range lanes trap `int` directly.
pub fn xa_air_h2l_maybe_fxuse_inst(ins: Val, insts: Val, i: Val, n: Val, valtbl: Val, blocks: Val, st: Val) -> Val {
    let op = xa_air_inst_op(ins).to_string();
    let dsts = xa_air_inst_dsts(ins);
    let args = xa_air_inst_args(ins);
    if ((op == "call.rt") &&
        pairp(dsts) &&
        tail(dsts).is_none() &&
        (!((nth(0, head(dsts))).is_none())) &&
        (xa_list_len(args) == 3) &&
        al_eq(xa_air_v_op_tag(nth(0, args)), sym("imm-sym")) &&
        ((xa_air_v_op_arg1(nth(0, args))).to_string() == "rt_b_i64_vec_ref") &&
        al_eq(xa_air_v_op_tag(nth(1, args)), sym("var")) &&
        (xa_air_v_op_type(nth(1, args), valtbl) == "val") &&
        (xa_air_v_op_type(nth(2, args), valtbl) == "val") &&
        al_truthy(&(xa_air_h2l_op_may_be_kind_p(
            xa_air_h2l_subst_op(nth(1, args), xa_air_h2l_st_subst(st)),
            xa_air_h2l_st_kmap(st),
            valtbl,
            blocks,
            "i64-vec"
        ))) &&
        al_truthy(&(xa_air_h2l_fx_next_p(insts, al_wrap((i + 1)), (if (al_wrap((i + 6)) < n) { al_wrap((i + 6)) } else { n }), nth(0, head(dsts)))))) {
        xa_air_mk_inst(
            dsts,
            xa_air_inst_op(ins),
            args,
            xa_air_inst_facts(ins),
            xa_air_inst_src(ins),
            cons(vec!["fxuse", true], xa_air_inst_attrs(ins))
        )
    } else {
        ins
    }
}

