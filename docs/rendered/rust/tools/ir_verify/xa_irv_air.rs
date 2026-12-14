// [Alien pure view (rust) | 173 fns, 0 structs | 0 effectful]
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
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Normalize symbol/string identifier to lowercase string (nil for non-ident)
pub fn xav_air_id(x: Val) -> Val {
    if symbolp(x) {
        x.to_string()
    } else if stringp(x) {
        string_downcase(x)
    } else {
        None
    }
}

/// Recognized AIR block terminators
pub fn xav_air_term_op_p(op: Val) -> bool {
    (
        stringp(op) &&
        (
            (op == "jump") ||
            (
                (op == "br") ||
                (
                    (op == "switch") ||
                    (
                        (op == "ret") ||
                        (
                            (op == "tailcall") ||
                            (
                                (op == "tailcall.u") ||
                                (
                                    (op == "tailcall.clo") ||
                                    ((op == "tailcall.rt") || ((op == "h.catch-ret") || ((op == "trap") || (op == "unreachable"))))
                                )
                            )
                        )
                    )
                )
            )
        )
    )
}

/// Tail clauses emitted at end of instructions / terminators by xa-air-print-mod
pub fn xav_air_tail_clause_p(x: Val) -> bool {
    if pairp(x) {
        {
            let h = xav_air_id(head(x));
            (
                (!h.is_none()) &&
                (
                    (h == "facts") ||
                    (
                        (h == "src") ||
                        (
                            (h == "ord") ||
                            ((h == "reuse") || ((h == "cap") || ((h == "eff") || ((h == "attr") || (h == "attrs")))))
                        )
                    )
                )
            )
        }
    } else {
        None
    }
}

/// Verify every element of a list of AIR clauses or subforms is either atomic or a proper list.
pub fn xav_air_clauses_proper_p(cls: Val) -> bool {
    if cls.is_none() {
        true
    } else if (!pairp(cls)) {
        None
    } else if (pairp(head(cls)) && (xav_list_len(head(cls)) < 0)) {
        None
    } else {
        xav_air_clauses_proper_p(tail(cls))
    }
}

/// Strip trailing (facts ...) / (src ...) / (attr ...) clauses, returning (values ok-p core-args clauses err).
pub fn xav_air_split_clauses_loop(xs: Val, args: Vec<Val>, cls: Vec<Val>) -> Val {
    if xs.is_none() {
        (true, reverse(args), reverse(cls), None)
    } else if (!pairp(xs)) {
        (None, None, None, "malformed AIR instruction (dotted tail)")
    } else {
        let x = head(xs);
        if al_truthy(&(xav_air_tail_clause_p(x))) {
            if ((xav_list_len(x) < 1) || (!al_truthy(&(xav_air_clauses_proper_p(tail(x)))))) {
                (None, None, None, "malformed AIR tail clause (dotted tail)")
            } else {
                xav_air_split_clauses_loop(tail(xs), args, cons(x, cls))
            }
        } else if (pairp(x) &&
            ((xav_air_id(head(x)) == "blk") || (xav_air_id(head(x)) == "default")) &&
            (xav_list_len(x) < 2)) {
            (None, None, None, "malformed AIR block/default operand (dotted tail)")
        } else {
            xav_air_split_clauses_loop(tail(xs), cons(x, args), cls)
        }
    }
}

/// Check whether clause list contains (attr key val) or bare key inside (attrs ...).
pub fn xav_air_clauses_has_attr_p(cls: Val, key: String) -> bool {
    if (!pairp(cls)) {
        None
    } else {
        let c = head(cls);
        let h = (if pairp(c) { xav_air_id(head(c)) } else { None });
        if ((h == "attr") && pairp(tail(c)) && (xav_air_id(nth(1, c)) == key)) {
            if pairp(tail(tail(c))) {
                (!((nth(2, c)).is_none()))
            } else {
                true
            }
        } else if ((h == "attrs") && pairp(tail(c))) {
            if al_truthy(&(xav_air_list_has_id_p(tail(c), key))) {
                true
            } else {
                xav_air_clauses_has_attr_p(tail(cls), key)
            }
        } else {
            xav_air_clauses_has_attr_p(tail(cls), key)
        }
    }
}

/// Check whether an AIR attribute list contains `key` as a bare flag or as a truthy `(key val)` pair.
pub fn xav_air_list_has_id_p(xs: Val, key: String) -> bool {
    if (!pairp(xs)) {
        None
    } else if (xav_air_id(head(xs)) == key) {
        true
    } else if (pairp(head(xs)) && (xav_air_id(head(head(xs))) == key)) {
        if pairp(tail(head(xs))) {
            (!((nth(1, head(xs))).is_none()))
        } else {
            true
        }
    } else {
        xav_air_list_has_id_p(tail(xs), key)
    }
}

/// Extract effect names from function attrs list ((effects ...) ...).
pub fn xav_air_fn_has_alloc_eff_p(attrs: Val) -> bool {
    if (!pairp(attrs)) {
        None
    } else {
        let a = head(attrs);
        let h = (if pairp(a) { xav_air_id(head(a)) } else { None });
        if (h == "effects") {
            al_or(
                xav_air_list_has_id_p(tail(a), "alloc"),
                || al_or(xav_air_list_has_id_p(tail(a), "move"), || xav_air_list_has_id_p(tail(a), "hp"))
            )
        } else {
            xav_air_fn_has_alloc_eff_p(tail(attrs))
        }
    }
}

/// Parse type forms, preserving lane type and count for vector operations with mixed shapes.
pub fn xav_air_type_str(ty: Val) -> String {
    if (symbolp(ty) || stringp(ty)) {
        let s = (if symbolp(ty) { ty.to_string() } else { string_downcase(ty) });
        if al_truthy(&(xav_air_vec_ty_p(s))) {
            "unknown"
        } else {
            s
        }
    } else if (pairp(ty) &&
        (xav_list_len(ty) == 3) &&
        ((xav_air_id(head(ty)) == "v") || (xav_air_id(head(ty)) == "vec")) &&
        al_truthy(&(xav_air_ty_in_p(xav_air_id(nth(1, ty)), "scalar"))) &&
        al_truthy(&(fixnump(nth(2, ty)))) &&
        (nth(2, ty) > 0)) {
        concat("vec:", xav_air_id(nth(1, ty)), ":", (nth(2, ty)).to_string())
    } else {
        "unknown"
    }
}

/// Parse parameter list ((name ty ...) ...) -> (values ok-p ((name . ty-str) ...) err)
pub fn xav_air_parse_params_loop(ps: Val, acc: XaiStrPairList) -> Val {
    if ps.is_none() {
        (true, reverse(acc), None)
    } else if (!pairp(ps)) {
        (None, None, "malformed AIR parameter list (dotted tail)")
    } else {
        let p = head(ps);
        if (symbolp(p) && (!p.is_none()) && (!(al_eq(p, true)))) {
            xav_air_parse_params_loop(tail(ps), cons(cons(p.to_string(), "val"), acc))
        } else if (pairp(p) && (xav_list_len(p) >= 2)) {
            let nm = xav_air_id(nth(0, p));
            if (nm.is_none() || (nm == "t")) {
                (None, None, "invalid AIR parameter name")
            } else {
                xav_air_parse_params_loop(tail(ps), cons(cons(nm, xav_air_type_str(nth(1, p))), acc))
            }
        } else {
            (None, None, "malformed AIR parameter")
        }
    }
}

/// Parse instruction destination spec: either (v ty ...) or ((v1 t1 ...) (v2 t2 ...) ...)
pub fn xav_air_parse_dsts(dspec: Val) -> Val {
    if (!pairp(dspec)) {
        (None, None, "malformed '=' destination")
    } else if pairp(head(dspec)) {
        xav_air_parse_params_loop(dspec, None)
    } else {
        if (xav_list_len(dspec) < 2) {
            (None, None, "malformed single '=' destination")
        } else {
            let nm = xav_air_id(nth(0, dspec));
            if (nm.is_none() || (nm == "t")) {
                (None, None, "invalid '=' destination name")
            } else {
                (true, vec![cons(nm, xav_air_type_str(nth(1, dspec)))], None)
            }
        }
    }
}

/// Validate the 2 leading metadata operands `(sym C_NAME) (i nfixed)` for `call.ext` and `call.ext.raw`.
pub fn xav_air_check_call_ext_args(op: Val, args: Val) -> Val {
    if (!((op == "call.ext") || (op == "call.ext.raw"))) {
        None
    } else if (xav_list_len(args) < 2) {
        concat(op, " requires at least 2 metadata operands: (sym C_NAME) (i nfixed)")
    } else {
        let a0 = nth(0, args);
        let a1 = nth(1, args);
        if (!(pairp(a0) &&
            (xav_air_id(head(a0)) == "sym") &&
            pairp(tail(a0)) &&
            tail(tail(a0)).is_none() &&
            (symbolp(nth(1, a0)) || stringp(nth(1, a0))))) {
            concat(op, " operand 0 must be (sym C_NAME)")
        } else if (!(pairp(a1) &&
            (xav_air_id(head(a1)) == "i") &&
            pairp(tail(a1)) &&
            tail(tail(a1)).is_none() &&
            numberp(nth(1, a1)) &&
            (nth(1, a1) >= 0))) {
            concat(op, " operand 1 must be non-negative (i nfixed)")
        } else {
            None
        }
    }
}

/// Parse a single AIR instruction form -> (values ok-p (list dsts op args clauses) err)
pub fn xav_air_parse_inst(form: Val) -> Val {
    if ((!pairp(form)) || (xav_list_len(form) < 1)) {
        (None, None, "AIR instruction is not a proper list")
    } else {
        let hd = xav_air_id(head(form));
        if (hd == "=") {
            if (xav_list_len(form) < 3) {
                (None, None, "malformed '=' instruction")
            } else {
                let (ok_d, dsts, err_d) = xav_air_parse_dsts(nth(1, form));
                if ok_d.is_none() {
                    (None, None, err_d)
                } else {
                    let rhs = nth(2, form);
                    let tcls = tail(tail(tail(form)));
                    if ((!pairp(rhs)) || (xav_list_len(rhs) < 1)) {
                        (None, None, "malformed '=' RHS")
                    } else if (!al_truthy(&(xav_air_clauses_proper_p(tcls)))) {
                        (None, None, "malformed '=' trailing clause (dotted tail)")
                    } else {
                        let op = xav_air_id(head(rhs));
                        if op.is_none() {
                            (None, None, "missing op in '=' RHS")
                        } else {
                            let (ok_s, args, cls0, err_s) = xav_air_split_clauses_loop(tail(rhs), None, None);
                            if ok_s.is_none() {
                                (None, None, err_s)
                            } else {
                                let ce_err = xav_air_check_call_ext_args(op, args);
                                if (!ce_err.is_none()) {
                                    (None, None, ce_err)
                                } else {
                                    (true, vec![dsts, op, args, xav_append_fast(cls0, tcls)], None)
                                }
                            }
                        }
                    }
                }
            }
        } else if hd.is_none() {
            (None, None, "missing op in AIR instruction")
        } else {
            let (ok_s, args, cls, err_s) = xav_air_split_clauses_loop(tail(form), None, None);
            if ok_s.is_none() {
                (None, None, err_s)
            } else {
                let ce_err = xav_air_check_call_ext_args(hd, args);
                if (!ce_err.is_none()) {
                    (None, None, ce_err)
                } else {
                    (true, vec![None, hd, args, cls], None)
                }
            }
        }
    }
}

/// Parse block-ref in br/switch: bare sym or (bname arg...) -> (values ok-p (cons bname args) err)
pub fn xav_air_parse_blk_ref(x: Val) -> Val {
    if (symbolp(x) && (!x.is_none()) && (!(al_eq(x, true)))) {
        (true, cons(x.to_string(), None), None)
    } else if (pairp(x) && (xav_list_len(x) >= 1) && (!xav_air_id(head(x)).is_none())) {
        (true, cons(xav_air_id(head(x)), tail(x)), None)
    } else {
        (None, None, "malformed block reference")
    }
}

/// Extract all SSA variable names (strings) referenced by a single AIR operand
pub fn xav_air_opnd_vars(x: Val, acc: XaiStrList) -> XaiStrList {
    if (x.is_none() || al_eq(x, true) || numberp(x) || stringp(x)) {
        acc
    } else if symbolp(x) {
        cons(x.to_string(), acc)
    } else if pairp(x) {
        let h = xav_air_id(head(x));
        if ((h == "i") ||
            (h == "f") ||
            (h == "sym") ||
            (h == "str") ||
            (h == "data") ||
            (h == "type") ||
            (h == "kind") ||
            (h == "fact") ||
            (h == "facts") ||
            (h == "src") ||
            (h == "ord") ||
            (h == "reuse") ||
            (h == "cap") ||
            (h == "eff") ||
            (h == "attr") ||
            (h == "attrs")) {
            acc
        } else if (h == "blk") {
            if (pairp(tail(x)) && pairp(tail(tail(x)))) {
                xav_air_opnds_vars_loop(tail(tail(x)), acc)
            } else {
                acc
            }
        } else if (h == "default") {
            if (pairp(tail(x)) && pairp(nth(1, x))) {
                xav_air_opnds_vars_loop(tail(nth(1, x)), acc)
            } else {
                acc
            }
        } else {
            acc
        }
    } else {
        acc
    }
}

/// Collect all SSA value-variable names referenced across a list of AIR instruction operands into `acc`.
pub fn xav_air_opnds_vars_loop(xs: Val, acc: XaiStrList) -> XaiStrList {
    if (!pairp(xs)) {
        acc
    } else {
        xav_air_opnds_vars_loop(tail(xs), xav_air_opnd_vars(head(xs), acc))
    }
}

/// Extract all (blk bname arg...) handler/branch block refs embedded in instruction args
pub fn xav_air_collect_blk_opnds_loop(args: Val, acc: Vec<(String, Vec<Val>)>) -> Vec<(String, Vec<Val>)> {
    if (!pairp(args)) {
        reverse(acc)
    } else {
        let x = head(args);
        if (pairp(x) && (xav_air_id(head(x)) == "blk") && (xav_list_len(x) >= 2)) {
            let bn = xav_air_id(nth(1, x));
            xav_air_collect_blk_opnds_loop(tail(args), (if bn.is_none() { acc } else { cons(cons(bn, tail(tail(x))), acc) }))
        } else {
            xav_air_collect_blk_opnds_loop(tail(args), acc)
        }
    }
}

/// Extract switch arm targets: ((k1 tgt1) ...) -> (values ok-p ((bname . args) ...) err)
pub fn xav_air_parse_sw_arms(arms: Val, acc: Val) -> Val {
    if arms.is_none() {
        (true, reverse(acc), None)
    } else if (!pairp(arms)) {
        (None, None, "malformed switch arms list (dotted tail)")
    } else {
        let a = head(arms);
        if (!(pairp(a) && (xav_list_len(a) == 2))) {
            (None, None, "malformed switch arm")
        } else {
            let (ok_r, bref, err_r) = xav_air_parse_blk_ref(nth(1, a));
            if ok_r.is_none() {
                (None, None, err_r)
            } else {
                xav_air_parse_sw_arms(tail(arms), cons(bref, acc))
            }
        }
    }
}

/// Extract terminator CFG targets and value operands:
/// Returns (values ok-p targets-list val-vars err)
/// where targets-list is list of (cons bname arg-list)
pub fn xav_air_term_info(term: Val) -> Val {
    let op = nth(1, term);
    let args = nth(2, term);
    if (op == "jump") {
        if args.is_none() {
            (None, None, None, "jump missing target block")
        } else {
            let bn = xav_air_id(head(args));
            let bargs = tail(args);
            if bn.is_none() {
                (None, None, None, "jump target must be block name")
            } else {
                (true, vec![cons(bn, bargs)], xav_air_opnds_vars_loop(bargs, None), None)
            }
        }
    } else if (op == "br") {
        if (!(xav_list_len(args) == 3)) {
            (None, None, None, "br requires (br cond then-tgt else-tgt)")
        } else {
            let (ok1, r1, e1) = xav_air_parse_blk_ref(nth(1, args));
            if ok1.is_none() {
                (None, None, None, concat("br then target: ", e1))
            } else {
                let (ok2, r2, e2) = xav_air_parse_blk_ref(nth(2, args));
                if ok2.is_none() {
                    (None, None, None, concat("br else target: ", e2))
                } else {
                    let v0 = xav_air_opnd_vars(nth(0, args), None);
                    let v1 = xav_air_opnds_vars_loop(tail(r1), v0);
                    let v2 = xav_air_opnds_vars_loop(tail(r2), v1);
                    (true, vec![r1, r2], v2, None)
                }
            }
        }
    } else if (op == "switch") {
        if (xav_list_len(args) < 3) {
            (None, None, None, "switch requires val, arms, and default")
        } else {
            let val_op = nth(0, args);
            let arms_form = nth(1, args);
            let def_form = nth(2, args);
            if (!(pairp(def_form) && (xav_air_id(head(def_form)) == "default") && pairp(tail(def_form)))) {
                (None, None, None, "switch missing (default <blk>)")
            } else {
                let (ok_a, arefs, err_a) = (if arms_form.is_none() { (true, None, None) } else { xav_air_parse_sw_arms(arms_form, None) });
                if ok_a.is_none() {
                    (None, None, None, err_a)
                } else {
                    let (ok_d, dref, err_d) = xav_air_parse_blk_ref(nth(1, def_form));
                    if ok_d.is_none() {
                        (None, None, None, concat("switch default target: ", err_d))
                    } else {
                        let tgts = cons(dref, arefs);
                        let v0 = xav_air_opnd_vars(val_op, None);
                        let vs = xav_air_collect_tgts_vars(tgts, v0);
                        (true, tgts, vs, None)
                    }
                }
            }
        }
    } else if ((op == "ret") ||
        (op == "tailcall") ||
        (op == "tailcall.u") ||
        (op == "tailcall.clo") ||
        (op == "tailcall.rt") ||
        (op == "h.catch-ret") ||
        (op == "trap") ||
        (op == "unreachable")) {
        (true, None, xav_air_opnds_vars_loop(args, None), None)
    } else {
        (None, None, None, concat("invalid terminator op: ", op))
    }
}

/// Collect all SSA argument variables passed along a terminator's list of `(target-block . args)` jump edges.
pub fn xav_air_collect_tgts_vars(tgts: Vec<(String, Vec<Val>)>, acc: XaiStrList) -> XaiStrList {
    if tgts.is_none() {
        acc
    } else {
        xav_air_collect_tgts_vars(tail(tgts), xav_air_opnds_vars_loop(tail(head(tgts)), acc))
    }
}

/// Parse all blocks of a function:
/// Returns (values ok-p blks-list bname->id bname->arity err)
/// Each parsed block is: (list bid bname bparams insts-list term)
pub fn xav_air_parse_blk_body(forms: Val, insts_acc: Vec<Val>, fn_name: String, bname: String) -> Val {
    if forms.is_none() {
        (None, None, None, concat(fn_name, "/", bname, ": empty block missing terminator"))
    } else if (!pairp(forms)) {
        (None, None, None, concat(fn_name, "/", bname, ": malformed block body (dotted tail)"))
    } else {
        let f = head(forms);
        let rem = tail(forms);
        let (ok_i, pi, err_i) = xav_air_parse_inst(f);
        if ok_i.is_none() {
            (None, None, None, concat(fn_name, "/", bname, ": ", err_i))
        } else {
            let op = nth(1, pi);
            let has_dsts = (!((nth(0, pi)).is_none()));
            if rem.is_none() {
                if (al_truthy(&(has_dsts)) || (!al_truthy(&(xav_air_term_op_p(op))))) {
                    (None, None, None, concat(fn_name, "/", bname, ": block does not end in a valid terminator (got ", op, ")"))
                } else {
                    (true, reverse(insts_acc), pi, None)
                }
            } else if (!pairp(rem)) {
                (None, None, None, concat(fn_name, "/", bname, ": malformed block body (dotted tail)"))
            } else if ((!al_truthy(&(has_dsts))) && al_truthy(&(xav_air_term_op_p(op)))) {
                (None, None, None, concat(fn_name, "/", bname, ": terminator '", op, "' in middle of block"))
            } else {
                xav_air_parse_blk_body(rem, cons(pi, insts_acc), fn_name, bname)
            }
        }
    }
}

/// Return true when a block's `(attrs ...)` clause list contains the `handler` attribute.
pub fn xav_air_battrs_has_handler_p(xs: Vec<Val>) -> bool {
    if xs.is_none() {
        None
    } else if al_truthy(&({
        let a = head(xs);
        ((xav_air_id(a) == "handler") || (pairp(a) && (xav_air_id(head(a)) == "handler")))
    })) {
        true
    } else {
        xav_air_battrs_has_handler_p(tail(xs))
    }
}

/// Return true when every parsed block parameter `(name . ty-str)` has type `"val"`.
pub fn xav_air_all_val_params_p(ps: XaiStrPairList) -> bool {
    if ps.is_none() {
        true
    } else if (tail(head(ps)) == "val") {
        xav_air_all_val_params_p(tail(ps))
    } else {
        None
    }
}

/// Parse an AIR function's `(block <name> (<params>...) ...)` list, rejecting duplicate names or empty functions
/// while populating block ID, arity, and `(is-handler . all-val-p)` metadata maps.
pub fn xav_air_parse_blocks_loop(forms: Val, bid: i64, blks: Vec<Val>, b2i: XaiStrIntMap, b2a: XaiStrIntMap, b2h: XaiBlkMetaMap, fn_name: String) -> Val {
    if forms.is_none() {
        if (bid == 0) {
            (None, None, None, None, None, concat(fn_name, ": function has zero blocks"))
        } else {
            (true, reverse(blks), b2i, b2a, b2h, None)
        }
    } else if (!pairp(forms)) {
        (None, None, None, None, None, concat(fn_name, ": malformed block list (dotted tail)"))
    } else {
        let f = head(forms);
        if (!(pairp(f) && (xav_air_id(head(f)) == "block") && pairp(tail(f)) && pairp(tail(tail(f))))) {
            (None, None, None, None, None, concat(fn_name, ": expected (block <name> (<params>...) ...)"))
        } else {
            let bname = xav_air_id(nth(1, f));
            let pform = nth(2, f);
            let body0 = tail(tail(tail(f)));
            if bname.is_none() {
                (None, None, None, None, None, concat(fn_name, ": invalid block name"))
            } else if b2i.contains_key(bname) {
                (None, None, None, None, None, concat(fn_name, ": duplicate block name ", bname))
            } else {
                let (ok_p, bparams, err_p) = (if pform.is_none() { (true, None, None) } else { xav_air_parse_params_loop(pform, None) });
                if ok_p.is_none() {
                    (None, None, None, None, None, concat(fn_name, "/", bname, ": ", err_p))
                } else {
                    let has_battrs = (pairp(body0) && (pairp(head(body0)) && (xav_air_id(head(head(body0))) == "attrs")));
                    if (al_truthy(&(has_battrs)) &&
                        ((xav_list_len(head(body0)) < 1) ||
                            (!al_truthy(&(xav_air_clauses_proper_p(tail(head(body0)))))))) {
                        (None, None, None, None, None, concat(fn_name, "/", bname, ": malformed block (attrs ...)"))
                    } else {
                        let is_hnd = (if al_truthy(&(has_battrs)) { xav_air_battrs_has_handler_p(tail(head(body0))) } else { None });
                        let all_val = xav_air_all_val_params_p(bparams);
                        let body = (if al_truthy(&(has_battrs)) { tail(body0) } else { body0 });
                        let (ok_b, insts, term, err_b) = xav_air_parse_blk_body(body, None, fn_name, bname);
                        if ok_b.is_none() {
                            (None, None, None, None, None, err_b)
                        } else {
                            xav_air_parse_blocks_loop(tail(forms), al_wrap((bid + 1)), cons(vec![bid, bname, bparams, insts, term], blks), map_put(b2i, bname, bid), map_put(b2a, bname, xav_list_len(bparams)), map_put(b2h, bname, cons(is_hnd, all_val)), fn_name)
                        }
                    }
                }
            }
        }
    }
}

/// Check all block targets in a block (terminator or embedded `(blk ...)` ops) & build succs/preds.
/// When `allow-omit-p` is true (`h.catch.enter` handler targets), the target must carry `(attrs handler)`
/// and an empty argument list is accepted only when every target block parameter has type `val`.
pub fn xav_air_check_tgt_list(tgts: Vec<(String, Vec<Val>)>, b2i: XaiStrIntMap, b2a: XaiStrIntMap, b2h: XaiBlkMetaMap, fn_name: String, bname: String, allow_omit_p: bool, succs_acc: XaiIntList) -> Val {
    if tgts.is_none() {
        (true, reverse(succs_acc), None)
    } else {
        let t1 = head(tgts);
        let tn = head(t1);
        let targs = tail(t1);
        if (!b2i.contains_key(tn)) {
            (None, None, concat(fn_name, "/", bname, ": branch/jump to non-existent block '", tn, "'"))
        } else {
            let hm = al_map_get_or(b2h, tn, cons(None, None));
            if (al_truthy(&(allow_omit_p)) && (!al_truthy(&(head(hm))))) {
                (None, None, concat(fn_name, "/", bname, ": h.catch.enter target '", tn, "' must carry (attrs handler)"))
            } else if ((!(al_truthy(&(allow_omit_p)) && targs.is_none() && al_truthy(&(tail(hm))))) &&
                (!(xav_list_len(targs) == b2a.get(tn)))) {
                (None, None, concat(fn_name, "/", bname, ": block arg arity mismatch to '", tn, "' (got ", xav_list_len(targs).to_string(), ", want ", b2a.get(tn).to_string(), ")"))
            } else {
                xav_air_check_tgt_list(tail(tgts), b2i, b2a, b2h, fn_name, bname, allow_omit_p, cons(b2i.get(tn), succs_acc))
            }
        }
    }
}

/// Extract all block-reference operands (e.g. exception/catch handler targets) embedded inside a block's non-terminator instructions.
pub fn xav_air_collect_inst_blk_refs(insts: Vec<Val>, acc: Vec<(String, Vec<Val>)>) -> Vec<(String, Vec<Val>)> {
    if insts.is_none() {
        acc
    } else {
        xav_air_collect_inst_blk_refs(tail(insts), xav_append_fast(xav_air_collect_blk_opnds_loop(nth(2, head(insts)), None), acc))
    }
}

/// Partition embedded `(blk ...)` operands in non-terminator instructions into `(catch-targets . other-targets)`.
pub fn xav_air_partition_inst_blk_refs(insts: Vec<Val>, hacc: Vec<(String, Vec<Val>)>, oacc: Vec<(String, Vec<Val>)>) -> (Vec<(String, Vec<Val>)>, Vec<(String, Vec<Val>)>) {
    if insts.is_none() {
        cons(hacc, oacc)
    } else {
        let ins = head(insts);
        let op = nth(1, ins);
        let refs = xav_air_collect_blk_opnds_loop(nth(2, ins), None);
        if (op == "h.catch.enter") {
            xav_air_partition_inst_blk_refs(tail(insts), xav_append_fast(refs, hacc), oacc)
        } else {
            xav_air_partition_inst_blk_refs(tail(insts), hacc, xav_append_fast(refs, oacc))
        }
    }
}

/// Validate every block's terminator and instruction block-references against `b2i`/`b2a`/`b2h` and build the CFG successor and predecessor maps.
pub fn xav_air_build_cfg_loop(blks: Vec<Val>, b2i: XaiStrIntMap, b2a: XaiStrIntMap, b2h: XaiBlkMetaMap, fn_name: String, succs_m: XaiIntListMap, preds_m: XaiIntListMap) -> Val {
    if blks.is_none() {
        (true, succs_m, preds_m, None)
    } else {
        let blk = head(blks);
        let bid = nth(0, blk);
        let bname = nth(1, blk);
        let insts = nth(3, blk);
        let term = nth(4, blk);
        let (ok_t, ttgts, _tv, err_t) = xav_air_term_info(term);
        if ok_t.is_none() {
            (None, succs_m, preds_m, concat(fn_name, "/", bname, ": ", err_t))
        } else {
            let irefs = xav_air_partition_inst_blk_refs(insts, None, None);
            let htgts = head(irefs);
            let otgts = tail(irefs);
            let (ok_s, sids1, err_s) = xav_air_check_tgt_list(xav_append_fast(ttgts, otgts), b2i, b2a, b2h, fn_name, bname, None, None);
            if ok_s.is_none() {
                (None, succs_m, preds_m, err_s)
            } else {
                let (ok_h, sids2, err_h) = xav_air_check_tgt_list(htgts, b2i, b2a, b2h, fn_name, bname, true, None);
                if ok_h.is_none() {
                    (None, succs_m, preds_m, err_h)
                } else {
                    let sids = xav_append_fast(sids1, sids2);
                    let pm2 = xav_air_add_preds(sids, bid, preds_m);
                    xav_air_build_cfg_loop(tail(blks), b2i, b2a, b2h, fn_name, map_put(succs_m, bid, sids), pm2)
                }
            }
        }
    }
}

/// Record `from-b` as a CFG predecessor for each successor block ID in `sids`.
pub fn xav_air_add_preds(sids: XaiIntList, from_b: i64, preds_m: XaiIntListMap) -> XaiIntListMap {
    if sids.is_none() {
        preds_m
    } else {
        let sb = head(sids);
        let cur = al_map_get_or(preds_m, sb, None);
        xav_air_add_preds(tail(sids), from_b, map_put(preds_m, sb, cons(from_b, cur)))
    }
}

/// `small` minus the keys absent from the other dominator set `big`, reusing unchanged trie nodes: an unordered
/// zero-allocation traversal (map-fold), since a set intersection does not depend on the visiting order.
// local
fn xav_air_inter_set(small: XaiIntSet, big: XaiIntSet) -> XaiIntSet {
    al_map_fold((|acc: XaiIntSet, k: i64, _v| -> XaiIntSet {
        if big.contains_key(k) {
            acc
        } else {
            map_del(acc, k)
        }
    }), small, small)
}

/// Intersect the smaller dominator set with the larger one without rebuilding it.
pub fn xav_air_map_inter(a: XaiIntSet, b: XaiIntSet) -> XaiIntSet {
    if al_eq(a, b) {
        a
    } else if (a.len() <= b.len()) {
        xav_air_inter_set(a, b)
    } else {
        xav_air_inter_set(b, a)
    }
}

/// Initialize dominator sets for iterative dataflow: `{0}` for the entry block and the full reachable block set for all other blocks.
pub fn xav_air_init_dom_loop(rblks: XaiIntList, all_reach: XaiIntSet, dom_m: XaiDomMap) -> XaiDomMap {
    if rblks.is_none() {
        dom_m
    } else {
        let b = head(rblks);
        xav_air_init_dom_loop(tail(rblks), all_reach, map_put(dom_m, b, (if (b == 0) { map_put(HashMap::new(), 0, true) } else { all_reach })))
    }
}

/// Intersect the current dominator sets of all reachable predecessors of a block during dominator analysis.
pub fn xav_air_inter_preds(preds: XaiIntList, reach: XaiIntSet, dom_m: XaiDomMap, acc: Val) -> Val {
    if preds.is_none() {
        acc
    } else {
        let p = head(preds);
        if (!reach.contains_key(p)) {
            xav_air_inter_preds(tail(preds), reach, dom_m, acc)
        } else {
            let dp = dom_m.get(p);
            xav_air_inter_preds(tail(preds), reach, dom_m, (if acc.is_none() { dp } else { xav_air_map_inter(acc, dp) }))
        }
    }
}

/// Run one iterative dominator update pass over reachable blocks in RPO order and report whether any block's dominator set shrank.
pub fn xav_air_dom_pass(rblks: XaiIntList, reach: XaiIntSet, preds_m: XaiIntListMap, dom_m: XaiDomMap, changed: bool) -> Val {
    if rblks.is_none() {
        (dom_m, changed)
    } else {
        let b = head(rblks);
        if (b == 0) {
            xav_air_dom_pass(tail(rblks), reach, preds_m, dom_m, changed)
        } else {
            let inter = xav_air_inter_preds(al_map_get_or(preds_m, b, None), reach, dom_m, None);
            let nd = map_put((if inter.is_none() { HashMap::new() } else { inter }), b, true);
            let od = dom_m.get(b);
            if al_truthy(&(xav_set_eq_p(od, nd))) {
                xav_air_dom_pass(tail(rblks), reach, preds_m, dom_m, changed)
            } else {
                xav_air_dom_pass(tail(rblks), reach, preds_m, map_put(dom_m, b, nd), true)
            }
        }
    }
}

/// Iterative DFS to compute Reverse Postorder (RPO) over reachable blocks from entry 0.
/// Stack frame: (cons bid succs-rem). Returns (values rpo-list reach-map).
pub fn xav_air_rpo_loop(stk: Vec<XaiRpoFrame>, succs_m: XaiIntListMap, vis: XaiIntSet, po: XaiIntList) -> Val {
    if stk.is_none() {
        (po, vis)
    } else {
        let top = head(stk);
        let b = head(top);
        let srem = tail(top);
        if srem.is_none() {
            xav_air_rpo_loop(tail(stk), succs_m, vis, cons(b, po))
        } else {
            let s = head(srem);
            let stk1 = cons(cons(b, tail(srem)), tail(stk));
            if vis.contains_key(s) {
                xav_air_rpo_loop(stk1, succs_m, vis, po)
            } else {
                xav_air_rpo_loop(cons(cons(s, al_map_get_or(succs_m, s, None)), stk1), succs_m, map_put(vis, s, true), po)
            }
        }
    }
}

/// Iterate `xav-air-dom-pass` until the AIR CFG dominator sets converge or fail closed if the iteration bound is exhausted.
pub fn xav_air_dom_fixpt(rpo: XaiIntList, reach: XaiIntSet, preds_m: XaiIntListMap, dom_m: XaiDomMap, iters: i64, fn_name: String) -> Val {
    if (iters <= 0) {
        (None, dom_m, concat(fn_name, ": AIR dominator fixed-point did not converge"))
    } else {
        let (dm2, ch) = xav_air_dom_pass(rpo, reach, preds_m, dom_m, None);
        if ch.is_none() {
            (true, dm2, None)
        } else {
            xav_air_dom_fixpt(rpo, reach, preds_m, dm2, al_wrap((iters - 1)), fn_name)
        }
    }
}

/// Collect SSA defs across the function & reject duplicate defs.
/// Entry block params may mirror function params (exact same names).
/// Returns (values ok-p def-blk def-pos val-ty err)
pub fn xav_air_reg_defs_loop(defs: XaiStrPairList, bid: i64, pos: i64, def_blk: XaiStrIntMap, def_pos: XaiStrIntMap, val_ty: XaiStrStrMap, fn_name: String, allow_dup_m: XaiStrSet) -> Val {
    if defs.is_none() {
        (true, def_blk, def_pos, val_ty, None)
    } else {
        let d = head(defs);
        let nm = head(d);
        let ty = tail(d);
        if (def_blk.contains_key(nm) && (!allow_dup_m.contains_key(nm))) {
            (None, def_blk, def_pos, val_ty, concat(fn_name, ": duplicate SSA definition of '", nm, "'"))
        } else {
            xav_air_reg_defs_loop(tail(defs), bid, pos, map_put(def_blk, nm, bid), map_put(def_pos, nm, pos), map_put(val_ty, nm, ty), fn_name, allow_dup_m)
        }
    }
}

/// Register every instruction destination in a block into the SSA definition block/position/type maps, rejecting duplicate SSA definitions.
pub fn xav_air_reg_insts_defs(insts: Vec<Val>, bid: i64, idx: i64, def_blk: XaiStrIntMap, def_pos: XaiStrIntMap, val_ty: XaiStrStrMap, fn_name: String) -> Val {
    if insts.is_none() {
        (true, def_blk, def_pos, val_ty, None)
    } else {
        let dsts = nth(0, head(insts));
        let (ok, db, dp, vt, err) = xav_air_reg_defs_loop(dsts, bid, idx, def_blk, def_pos, val_ty, fn_name, HashMap::new());
        if ok.is_none() {
            (None, db, dp, vt, err)
        } else {
            xav_air_reg_insts_defs(tail(insts), bid, al_wrap((idx + 1)), db, dp, vt, fn_name)
        }
    }
}

/// Register all block-parameter and instruction SSA definitions across a function (allowing entry block params to match function params).
pub fn xav_air_collect_all_defs(blks: Vec<Val>, fn_params_m: XaiStrSet, def_blk: XaiStrIntMap, def_pos: XaiStrIntMap, val_ty: XaiStrStrMap, fn_name: String) -> Val {
    if blks.is_none() {
        (true, def_blk, def_pos, val_ty, None)
    } else {
        let blk = head(blks);
        let bid = nth(0, blk);
        let bparams = nth(2, blk);
        let insts = nth(3, blk);
        let allow_m = (if (bid == 0) { fn_params_m } else { HashMap::new() });
        let (ok1, db1, dp1, vt1, e1) = xav_air_reg_defs_loop(bparams, bid, -1, def_blk, def_pos, val_ty, fn_name, allow_m);
        if ok1.is_none() {
            (None, db1, dp1, vt1, e1)
        } else {
            let (ok2, db2, dp2, vt2, e2) = xav_air_reg_insts_defs(insts, bid, 0, db1, dp1, vt1, fn_name);
            if ok2.is_none() {
                (None, db2, dp2, vt2, e2)
            } else {
                xav_air_collect_all_defs(tail(blks), fn_params_m, db2, dp2, vt2, fn_name)
            }
        }
    }
}

/// Check strict dominance of every SSA variable use in reachable blocks
pub fn xav_air_check_uses_list(vars: XaiStrList, bid: i64, pos: i64, dom_b: XaiIntSet, def_blk: XaiStrIntMap, def_pos: XaiStrIntMap, fn_name: String, bname: String) -> Val {
    if vars.is_none() {
        None
    } else {
        let v = head(vars);
        if (!def_blk.contains_key(v)) {
            concat(fn_name, "/", bname, ": use of undefined SSA value '", v, "'")
        } else {
            let db = def_blk.get(v);
            let dp = def_pos.get(v);
            if ((db == bid) && (dp < pos)) {
                xav_air_check_uses_list(tail(vars), bid, pos, dom_b, def_blk, def_pos, fn_name, bname)
            } else if ((!(db == bid)) && dom_b.contains_key(db)) {
                xav_air_check_uses_list(tail(vars), bid, pos, dom_b, def_blk, def_pos, fn_name, bname)
            } else {
                concat(fn_name, "/", bname, ": non-dominating SSA use of '", v, "' (defined in blk#", db.to_string(), ")")
            }
        }
    }
}

/// Verify that every SSA variable used by each instruction in a block is strictly dominated by its definition.
pub fn xav_air_check_blk_dom_insts(insts: Vec<Val>, bid: i64, idx: i64, dom_b: XaiIntSet, def_blk: XaiStrIntMap, def_pos: XaiStrIntMap, fn_name: String, bname: String) -> Val {
    if insts.is_none() {
        None
    } else {
        let ins = head(insts);
        let uvs = (if (nth(1, ins) == "l.fence") { None } else { xav_air_opnds_vars_loop(nth(2, ins), None) });
        let e1 = xav_air_check_uses_list(uvs, bid, idx, dom_b, def_blk, def_pos, fn_name, bname);
        if (!e1.is_none()) {
            e1
        } else {
            xav_air_check_blk_dom_insts(tail(insts), bid, al_wrap((idx + 1)), dom_b, def_blk, def_pos, fn_name, bname)
        }
    }
}

/// Verify strict SSA dominance for all instruction and terminator uses across every reachable block in an AIR function.
pub fn xav_air_check_all_dom(blks: Vec<Val>, reach: XaiIntSet, dom_m: XaiDomMap, def_blk: XaiStrIntMap, def_pos: XaiStrIntMap, fn_name: String) -> Val {
    if blks.is_none() {
        None
    } else {
        let blk = head(blks);
        let bid = nth(0, blk);
        let bname = nth(1, blk);
        let insts = nth(3, blk);
        let term = nth(4, blk);
        if (!reach.contains_key(bid)) {
            xav_air_check_all_dom(tail(blks), reach, dom_m, def_blk, def_pos, fn_name)
        } else {
            let dom_b = dom_m.get(bid);
            let e1 = xav_air_check_blk_dom_insts(insts, bid, 0, dom_b, def_blk, def_pos, fn_name, bname);
            if (!e1.is_none()) {
                e1
            } else {
                let (_ok, _tgts, tvs, _et) = xav_air_term_info(term);
                let e2 = xav_air_check_uses_list(tvs, bid, 1000000, dom_b, def_blk, def_pos, fn_name, bname);
                if (!e2.is_none()) {
                    e2
                } else {
                    xav_air_check_all_dom(tail(blks), reach, dom_m, def_blk, def_pos, fn_name)
                }
            }
        }
    }
}

/// These operations safepoint independently of their operands, attributes and callees.
// local
fn xav_air_op_always_sp_p(op: String) -> bool {
    (
        (op == "call.clo") ||
        (
            (op == "h.mv.call") ||
            (
                (op == "tailcall.clo") ||
                (
                    (op == "call.ext") ||
                    (
                        (op == "l.alloc") ||
                        (
                            (op == "l.alloc.fill") ||
                            (
                                (op == "h.cons") ||
                                (
                                    (op == "h.clo.new") ||
                                    (
                                        (op == "h.add") ||
                                        (
                                            (op == "h.sub") ||
                                            (
                                                (op == "h.mul") ||
                                                (
                                                    (op == "h.div") ||
                                                    (
                                                        (op == "h.mod") ||
                                                        (
                                                            (op == "h.f64.box") ||
                                                            (
                                                                (op == "h.map.put") ||
                                                                (
                                                                    (op == "h.map.put.reuse") ||
                                                                    (
                                                                        (op == "h.rev.reuse") ||
                                                                        (
                                                                            (op == "h.str.cat") ||
                                                                            (
                                                                                (op == "h.struct.new") ||
                                                                                (
                                                                                    (op == "h.vec.new") ||
                                                                                    (
                                                                                        (op == "h.vec.set") ||
                                                                                        ((op == "h.vec.set.reuse") || ((op == "h.arena.exit") || (op == "h.catch.exit")))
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
}

/// Classify safepointing AIR instructions (matches src/xa_air.aln xa-air-v-is-safepoint-p for the unprivileged modules
/// alien-ir-verify accepts: a `nogc` attribute is honored only in privileged modules, so every call.rt is a safepoint).
pub fn xav_air_inst_is_safepoint_p(ins: Vec<Val>, fn_eff_map: XaiStrSet) -> bool {
    let op = nth(1, ins);
    let args = nth(2, ins);
    let cls = nth(3, ins);
    if ((op == "call") || (op == "call.u")) {
        let c0 = al_list_head_or(args, None);
        if (pairp(c0) && (xav_air_id(head(c0)) == "sym") && pairp(tail(c0))) {
            let cn = xav_air_id(nth(1, c0));
            if ((!cn.is_none()) && fn_eff_map.contains_key(cn)) {
                al_or(fn_eff_map.get(cn), || xav_air_clauses_has_attr_p(cls, "safepoint"))
            } else {
                true
            }
        } else {
            true
        }
    } else if ((op == "call.clo") || (op == "h.mv.call") || (op == "call.rt") || (op == "call.ext")) {
        true
    } else if (op == "call.ext.raw") {
        None
    } else {
        xav_air_op_always_sp_p(op)
    }
}

/// Return true when an AIR opcode is any call instruction (`call`, `call.u`, `call.clo`, `call.rt`, `call.ext`, `call.ext.raw`, `h.mv.call`) subject to Rule P1 call-argument checks.
pub fn xav_air_is_any_call_p(op: String) -> bool {
    (
        (op == "call") ||
        (
            (op == "call.u") ||
            (
                (op == "call.clo") ||
                ((op == "call.rt") || ((op == "call.ext") || ((op == "call.ext.raw") || (op == "h.mv.call"))))
            )
        )
    )
}

/// Rule P1 + Alloc->Init->Tag Forward CFG Dataflow
/// State at each block: (list defd-ptrs poisoned-ptrs untagged-allocs)
pub fn xav_air_p1_check_poisoned(vars: XaiStrList, pois: XaiStrSet, fn_name: String, bname: String) -> Val {
    if vars.is_none() {
        None
    } else if pois.contains_key(head(vars)) {
        concat(fn_name, "/", bname, ": Rule P1 violation: derived ptr '", head(vars), "' used after safepoint")
    } else {
        xav_air_p1_check_poisoned(tail(vars), pois, fn_name, bname)
    }
}

/// Enforce Rule P1 by rejecting any live raw heap `ptr` passed directly as an argument to a safepointing call or tailcall.
pub fn xav_air_p1_check_call_args(vars: XaiStrList, defd: XaiStrSet, op: String, fn_name: String, bname: String) -> Val {
    if vars.is_none() {
        None
    } else if defd.contains_key(head(vars)) {
        concat(fn_name, "/", bname, ": Rule P1 violation: live heap ptr '", head(vars), "' passed to safepointing ", op)
    } else {
        xav_air_p1_check_call_args(tail(vars), defd, op, fn_name, bname)
    }
}

/// Record newly defined heap `ptr` results (excluding stack `l.alloca`) in `defd` and mark `l.alloc`/`l.alloc.fill` pointers as untagged until `l.tag`.
pub fn xav_air_p1_add_dsts(dsts: XaiStrPairList, op: String, defd: XaiStrSet, untag: XaiStrSet) -> (XaiStrSet, XaiStrSet) {
    if dsts.is_none() {
        cons(defd, untag)
    } else {
        let d = head(dsts);
        let nm = head(d);
        let ty = tail(d);
        let is_ptr = ((ty == "ptr") && (!(op == "l.alloca")));
        let is_alloc = ((op == "l.alloc") || (op == "l.alloc.fill"));
        xav_air_p1_add_dsts(tail(dsts), op, (if al_truthy(&(is_ptr)) { map_put(defd, nm, true) } else { defd }), if (al_truthy(&(is_ptr)) && al_truthy(&(is_alloc))) {
            map_put(untag, nm, true)
        } else {
            untag
        })
    }
}

/// Abstractly step a block's instructions for Rule P1 and Alloc-Init-Tag: reject poisoned ptr uses, ptr call args, and untagged allocs at safepoints, poisoning live ptrs on GC.
pub fn xav_air_p1_step_insts(insts: Vec<Val>, defd: XaiStrSet, pois: XaiStrSet, untag: XaiStrSet, fn_eff_map: XaiStrSet, fn_name: String, bname: String) -> Val {
    if insts.is_none() {
        (true, vec![defd, pois, untag], None)
    } else {
        let ins = head(insts);
        let dsts = nth(0, ins);
        let op = nth(1, ins);
        let args = nth(2, ins);
        let sp_p = if ((defd.len() > 0) || (untag.len() > 0)) {
            xav_air_inst_is_safepoint_p(ins, fn_eff_map)
        } else {
            None
        };
        let check_call = if al_truthy(&(sp_p)) {
            (if al_truthy(&(xav_air_is_any_call_p(op))) { (defd.len() > 0) } else { None })
        } else {
            None
        };
        let uvs = if (al_truthy(&(check_call)) || (pois.len() > 0)) {
            xav_air_opnds_vars_loop(args, None)
        } else {
            None
        };
        let e1 = xav_air_p1_check_poisoned(uvs, pois, fn_name, bname);
        if (!e1.is_none()) {
            (None, None, e1)
        } else {
            let e2 = if al_truthy(&(check_call)) {
                xav_air_p1_check_call_args(uvs, defd, op, fn_name, bname)
            } else {
                None
            };
            if (!e2.is_none()) {
                (None, None, e2)
            } else if (al_truthy(&(sp_p)) && (untag.len() > 0)) {
                (None, None, concat(fn_name, "/", bname, ": Alloc-Init-Tag violation: untagged l.alloc ptr '", head(map_keys(untag)), "' live at safepoint ", op))
            } else {
                let untag1 = if ((op == "l.tag") && pairp(args) && symbolp(head(args))) {
                    {
                        let vn = head(args).to_string();
                        if untag.contains_key(vn) {
                            map_del(untag, vn)
                        } else {
                            untag
                        }
                    }
                } else {
                    untag
                };
                let pois1 = (if al_truthy(&(sp_p)) { xav_map_union(pois, defd) } else { pois });
                let pois2 = xav_air_p1_del_dsts(dsts, pois1);
                let defd1 = (if al_truthy(&(sp_p)) { HashMap::new() } else { defd });
                let du2 = xav_air_p1_add_dsts(dsts, op, defd1, untag1);
                xav_air_p1_step_insts(tail(insts), head(du2), pois2, tail(du2), fn_eff_map, fn_name, bname)
            }
        }
    }
}

/// Clear poison bits for SSA names being freshly (re)defined by an instruction or block parameter list.
pub fn xav_air_p1_del_dsts(dsts: XaiStrPairList, pois: XaiStrSet) -> XaiStrSet {
    if dsts.is_none() {
        pois
    } else {
        let nm = head(head(dsts));
        xav_air_p1_del_dsts(tail(dsts), (if pois.contains_key(nm) { map_del(pois, nm) } else { pois }))
    }
}

/// Join two Rule P1 abstract states at a CFG merge by unioning their live-ptr, poisoned-ptr, and untagged-alloc sets.
pub fn xav_air_p1_st_merge(s1: XaiP1State, s2: XaiP1State) -> XaiP1State {
    vec![
        xav_map_union(nth(0, s1), nth(0, s2)),
        xav_map_union(nth(1, s1), nth(1, s2)),
        xav_map_union(nth(2, s1), nth(2, s2))
    ]
}

/// Check exact equality of two Rule P1 3-set abstract states to detect fixed-point convergence.
pub fn xav_air_p1_st_eq_p(s1: XaiP1State, s2: XaiP1State) -> bool {
    if al_truthy(&(xav_set_eq_p(nth(0, s1), nth(0, s2)))) {
        if al_truthy(&(xav_set_eq_p(nth(1, s1), nth(1, s2)))) {
            xav_set_eq_p(nth(2, s1), nth(2, s2))
        } else {
            None
        }
    } else {
        None
    }
}

/// Insert any `ptr`-typed block parameters into the active live-heap-pointer set at block entry.
pub fn xav_air_p1_add_param_ptrs(bparams: XaiStrPairList, defd: XaiStrSet) -> XaiStrSet {
    if bparams.is_none() {
        defd
    } else {
        let p = head(bparams);
        xav_air_p1_add_param_ptrs(tail(bparams), (if (tail(p) == "ptr") { map_put(defd, head(p), true) } else { defd }))
    }
}

/// Propagate a block's Rule P1 exit state into successor blocks (poisoning live ptrs along exception-handler edges) and enqueue changed successors.
pub fn xav_air_p1_prop_succs(sids: XaiIntList, out_st: XaiP1State, is_handler_p: bool, in_m: XaiP1StateMap, wl: XaiIntList) -> Val {
    if sids.is_none() {
        (in_m, wl)
    } else {
        let sb = head(sids);
        let est = if al_truthy(&(is_handler_p)) {
            vec![HashMap::new(), xav_map_union(nth(1, out_st), nth(0, out_st)), nth(2, out_st)]
        } else {
            out_st
        };
        if (!in_m.contains_key(sb)) {
            xav_air_p1_prop_succs(tail(sids), out_st, is_handler_p, map_put(in_m, sb, est), cons(sb, wl))
        } else {
            let old = in_m.get(sb);
            let mrg = xav_air_p1_st_merge(old, est);
            if al_truthy(&(xav_air_p1_st_eq_p(old, mrg))) {
                xav_air_p1_prop_succs(tail(sids), out_st, is_handler_p, in_m, wl)
            } else {
                xav_air_p1_prop_succs(tail(sids), out_st, is_handler_p, map_put(in_m, sb, mrg), cons(sb, wl))
            }
        }
    }
}

/// Determine whether an AIR terminator (`tailcall*`) can trigger GC using transitive callee effects and explicit
/// `safepoint` attributes; as for call.rt, a `nogc` tailcall.rt still safepoints in an unprivileged module.
pub fn xav_air_term_is_safepoint_p(term: Vec<Val>, fn_eff_map: XaiStrSet) -> bool {
    let op = nth(1, term);
    let args = nth(2, term);
    let cls = nth(3, term);
    if ((op == "tailcall") || (op == "tailcall.u")) {
        let c0 = al_list_head_or(args, None);
        if (pairp(c0) && (xav_air_id(head(c0)) == "sym") && pairp(tail(c0))) {
            let cn = xav_air_id(nth(1, c0));
            if ((!cn.is_none()) && fn_eff_map.contains_key(cn)) {
                al_or(fn_eff_map.get(cn), || xav_air_clauses_has_attr_p(cls, "safepoint"))
            } else {
                true
            }
        } else {
            true
        }
    } else if ((op == "tailcall.clo") || (op == "tailcall.rt")) {
        true
    } else {
        None
    }
}

/// Worklist step budget for the Rule P1 dataflow of an `nblks`-block function holding `nptr` ptr-typed values. The
/// union lattice is monotone (a block's in-state grows at most 3 x `nptr` times), so the budget only guards against
/// runaway input: per block, the larger of 64 visits (a 1047-block recv-match-heavy `xa-cli-main` converges in about
/// 25k) and 2 + 3 x `nptr`, instead of a flat 20000 that falsely rejected valid large functions.
pub fn xav_air_p1_step_bound(nblks: i64, nptr: i64) -> i64 {
    let per = al_wrap((2 + al_wrap((3 * nptr))));
    al_wrap((20000 + al_wrap((nblks * (if (per > 64) { per } else { 64 })))))
}

/// Worklist dataflow driver verifying Rule P1 and Alloc-Init-Tag across all reachable blocks, terminators, and handler edges of an AIR function.
pub fn xav_air_p1_wl_loop(wl: XaiIntList, blk_m: XaiInstMap, b2i: XaiStrIntMap, fn_eff_map: XaiStrSet, in_m: XaiP1StateMap, fn_name: String, steps: i64) -> Val {
    if wl.is_none() {
        None
    } else if (steps <= 0) {
        concat(fn_name, ": AIR P1 fixed-point exceeded iteration bound")
    } else {
        let bid = head(wl);
        let rem = tail(wl);
        let blk = blk_m.get(bid);
        let bname = nth(1, blk);
        let bparams = nth(2, blk);
        let insts = nth(3, blk);
        let term = nth(4, blk);
        let ist = in_m.get(bid);
        let defd0 = xav_air_p1_add_param_ptrs(bparams, nth(0, ist));
        let pois0 = xav_air_p1_del_dsts(bparams, nth(1, ist));
        let (ok_s, out_st, err_s) = xav_air_p1_step_insts(insts, defd0, pois0, nth(2, ist), fn_eff_map, fn_name, bname);
        if ok_s.is_none() {
            err_s
        } else {
            let (_ok, ttgts, tvs, _et) = xav_air_term_info(term);
            let e_tv = xav_air_p1_check_poisoned(tvs, nth(1, out_st), fn_name, bname);
            let t_sp = xav_air_term_is_safepoint_p(term, fn_eff_map);
            let e_tc = (if (!e_tv.is_none()) { e_tv } else { (if (!al_truthy(&(t_sp))) { None } else { (if (!((xav_air_p1_check_call_args(tvs, nth(0, out_st), nth(1, term), fn_name, bname)).is_none())) { xav_air_p1_check_call_args(tvs, nth(0, out_st), nth(1, term), fn_name, bname) } else { (if ((nth(2, out_st)).len() > 0) { concat(fn_name, "/", bname, ": Alloc-Init-Tag violation: untagged l.alloc ptr '", head(map_keys(nth(2, out_st))), "' live at safepointing ", nth(1, term)) } else { None }) }) }) });
            if (!e_tc.is_none()) {
                e_tc
            } else {
                let tsids = xav_air_tgts_to_ids(ttgts, b2i, None);
                let hsids = xav_air_tgts_to_ids(xav_air_collect_inst_blk_refs(insts, None), b2i, None);
                let (im1, wl1) = xav_air_p1_prop_succs(tsids, out_st, None, in_m, rem);
                let (im2, wl2) = xav_air_p1_prop_succs(hsids, out_st, true, im1, wl1);
                xav_air_p1_wl_loop(wl2, blk_m, b2i, fn_eff_map, im2, fn_name, al_wrap((steps - 1)))
            }
        }
    }
}

/// Map a list of `(block-name . args)` edge targets to their numeric block IDs via `b2i`.
pub fn xav_air_tgts_to_ids(tgts: Vec<(String, Vec<Val>)>, b2i: XaiStrIntMap, acc: XaiIntList) -> XaiIntList {
    if tgts.is_none() {
        reverse(acc)
    } else {
        xav_air_tgts_to_ids(tail(tgts), b2i, cons(b2i.get(head(head(tgts))), acc))
    }
}

/// Build a block-ID-to-block-record lookup map for O(1) block access during worklist verification.
pub fn xav_air_index_blks_m(blks: Vec<Val>, m: XaiInstMap) -> XaiInstMap {
    if blks.is_none() {
        m
    } else {
        xav_air_index_blks_m(tail(blks), map_put(m, nth(0, head(blks)), head(blks)))
    }
}

/// Count the SSA values declared `ptr` (an unordered map-fold: a count needs no sorted key list). The P1 merge only
/// unions the live, poisoned and untagged sets (all ptr names), so each block's in-state grows at most 3x this many
/// times: the worklist budget scales with it.
pub fn xav_air_count_ptr_vals(val_ty: XaiStrStrMap) -> i64 {
    al_map_fold((|acc: i64, _k, v| -> i64 {
        if (v == "ptr") {
            al_wrap((acc + 1))
        } else {
            acc
        }
    }), 0, val_ty)
}

/// AIR op table mirrored from xa-air-op-info (src/xa_air.aln): (name min-args max-args privileged-p); max -1 = unbounded.
/// One deliberate difference: the C calls call.ext and call.ext.raw (privileged in the compiler, whose FFI lowering
/// marks its module privileged) are admitted with the C callee trusted, typed by xav-air-ext-call-typing-err.
pub fn xav_air_op_rows() -> Vec<Val> {
    vec![
        vec!["h.fx.add", 2, 2, None],
        vec!["h.fx.sub", 2, 2, None],
        vec!["h.fx.mul", 2, 2, None],
        vec!["h.fx.div", 2, 2, None],
        vec!["h.fx.mod", 2, 2, None],
        vec!["h.fx.and", 2, 2, None],
        vec!["h.fx.or", 2, 2, None],
        vec!["h.fx.xor", 2, 2, None],
        vec!["h.fx.shl", 2, 2, None],
        vec!["h.fx.shr", 2, 2, None],
        vec!["h.fx.eq", 2, 2, None],
        vec!["h.fx.lt", 2, 2, None],
        vec!["h.fx.le", 2, 2, None],
        vec!["h.fx.gt", 2, 2, None],
        vec!["h.fx.ge", 2, 2, None],
        vec!["h.const", 1, 1, None],
        vec!["h.check", 2, 2, None],
        vec!["h.cons", 2, 2, None],
        vec!["h.car", 1, 1, None],
        vec!["h.cdr", 1, 1, None],
        vec!["h.clo.new", 1, -1, None],
        vec!["h.catch.enter", 1, 1, None],
        vec!["h.catch.exit", 0, -1, None],
        vec!["h.catch-ret", 0, -1, None],
        vec!["h.case", 2, -1, None],
        vec!["h.add", 2, 2, None],
        vec!["h.arena.enter", 0, 0, None],
        vec!["h.arena.exit", 1, -1, None],
        vec!["h.div", 2, 2, None],
        vec!["h.eq", 2, 2, None],
        vec!["h.equal", 2, 2, None],
        vec!["h.f64.box", 1, 1, None],
        vec!["h.f64.unbox", 1, 1, None],
        vec!["h.fuel", 0, 1, None],
        vec!["h.ge", 2, 2, None],
        vec!["h.gt", 2, 2, None],
        vec!["h.is", 2, 2, None],
        vec!["h.le", 2, 2, None],
        vec!["h.lt", 2, 2, None],
        vec!["h.mul", 2, 2, None],
        vec!["h.mod", 2, 2, None],
        vec!["h.map.get", 2, 2, None],
        vec!["h.map.put", 3, 3, None],
        vec!["h.map.put.reuse", 3, 3, None],
        vec!["h.mv.call", 1, -1, None],
        vec!["h.null?", 1, 1, None],
        vec!["h.num.eq", 2, 2, None],
        vec!["h.ne", 2, 2, None],
        vec!["h.refine", 2, 2, None],
        vec!["h.rev.reuse", 1, 2, None],
        vec!["h.sub", 2, 2, None],
        vec!["h.str.len", 1, 1, None],
        vec!["h.str.byte", 2, 2, None],
        vec!["h.str.cat", 2, -1, None],
        vec!["h.struct.new", 1, -1, None],
        vec!["h.struct.get", 2, 3, None],
        vec!["h.vec.new", 0, -1, None],
        vec!["h.vec.ref", 2, 2, None],
        vec!["h.vec.len", 1, 1, None],
        vec!["h.vec.set", 3, 3, None],
        vec!["h.vec.set.reuse", 3, 3, None],
        vec!["l.add", 2, 2, None],
        vec!["l.add.ovf", 2, 2, None],
        vec!["l.add.c", 2, 2, None],
        vec!["l.and", 2, 2, None],
        vec!["l.alloc", 2, 2, None],
        vec!["l.alloc.fill", 3, 3, None],
        vec!["l.addr", 1, 1, None],
        vec!["l.alloca", 1, 1, true],
        vec!["l.bitcast", 1, 2, None],
        vec!["l.bswap", 1, 1, None],
        vec!["l.cas", 5, 5, None],
        vec!["l.clz", 1, 1, None],
        vec!["l.ctz", 1, 1, None],
        vec!["l.cycles", 0, 0, None],
        vec!["l.clo.self", 0, 0, None],
        vec!["l.cpu.has", 1, 1, None],
        vec!["l.cvt.i64.f64", 1, 1, None],
        vec!["l.cvt.f64.i64", 1, 1, None],
        vec!["l.cvt.f32.f64", 1, 1, None],
        vec!["l.cvt.f64.f32", 1, 1, None],
        vec!["l.eq", 2, 2, None],
        vec!["l.fadd", 2, 2, None],
        vec!["l.fsub", 2, 2, None],
        vec!["l.fmul", 2, 2, None],
        vec!["l.fdiv", 2, 2, None],
        vec!["l.fsqrt", 1, 1, None],
        vec!["l.ffloor", 1, 1, None],
        vec!["l.fceil", 1, 1, None],
        vec!["l.ftrunc", 1, 1, None],
        vec!["l.fma", 3, 3, None],
        vec!["l.fmsub", 3, 3, None],
        vec!["l.fmin", 2, 2, None],
        vec!["l.fmax", 2, 2, None],
        vec!["l.fcmp", 2, 3, None],
        vec!["l.fence", 0, 1, None],
        vec!["l.fp.get", 0, 0, true],
        vec!["l.fix.word", 1, 1, None],
        vec!["l.ge", 2, 2, None],
        vec!["l.gt", 2, 2, None],
        vec!["l.hp.get", 0, 0, true],
        vec!["l.hp.set", 1, 1, true],
        vec!["l.hl.get", 0, 0, true],
        vec!["l.hl.set", 1, 1, true],
        vec!["l.i64.to.ptr", 1, 1, true],
        vec!["l.icache.flush", 2, 2, true],
        vec!["l.isa", 0, 4, true],
        vec!["l.le", 2, 2, None],
        vec!["l.lt", 2, 2, None],
        vec!["l.load", 3, 3, None],
        vec!["l.load.imm", 3, 3, None],
        vec!["l.load.vol", 3, 3, None],
        vec!["l.loadx", 4, 5, None],
        vec!["l.load.acq", 3, 3, None],
        vec!["l.load.sc", 3, 3, None],
        vec!["l.memcpy", 3, 3, None],
        vec!["l.memset", 3, 3, None],
        vec!["l.mul", 2, 2, None],
        vec!["l.mul.ovf", 2, 2, None],
        vec!["l.mulh", 2, 2, None],
        vec!["l.ne", 2, 2, None],
        vec!["l.neg", 1, 1, None],
        vec!["l.not", 1, 1, None],
        vec!["l.or", 2, 2, None],
        vec!["l.popcnt", 1, 1, None],
        vec!["l.ptr.to.i64", 1, 1, true],
        vec!["l.ptr.add", 2, 2, true],
        vec!["l.rotr32", 2, 2, None],
        vec!["l.sar", 2, 2, None],
        vec!["l.sdiv", 2, 2, None],
        vec!["l.select", 3, 3, None],
        vec!["l.sext", 1, 2, None],
        vec!["l.shl", 2, 2, None],
        vec!["l.shr", 2, 2, None],
        vec!["l.spin-hint", 0, 0, None],
        vec!["l.srem", 2, 2, None],
        vec!["l.store", 4, 4, None],
        vec!["l.storex", 5, 6, None],
        vec!["l.store.wb", 3, 4, None],
        vec!["l.store.rel", 4, 4, None],
        vec!["l.store.sc", 4, 4, None],
        vec!["l.store.vol", 4, 4, None],
        vec!["l.sub", 2, 2, None],
        vec!["l.sub.ovf", 2, 2, None],
        vec!["l.sub.c", 2, 2, None],
        vec!["l.sym.addr", 1, 1, true],
        vec!["l.sys", 1, 7, None],
        vec!["l.tag", 2, 2, None],
        vec!["l.tc.load", 1, 3, None],
        vec!["l.tc.store", 2, 4, None],
        vec!["l.trunc", 1, 2, None],
        vec!["l.udiv", 2, 2, None],
        vec!["l.uge", 2, 2, None],
        vec!["l.ugt", 2, 2, None],
        vec!["l.ule", 2, 2, None],
        vec!["l.ult", 2, 2, None],
        vec!["l.umulh", 2, 2, None],
        vec!["l.urem", 2, 2, None],
        vec!["l.val.bits", 1, 1, None],
        vec!["l.val.from.i64", 1, 1, true],
        vec!["l.xadd", 4, 4, None],
        vec!["l.xchg", 4, 4, None],
        vec!["l.xor", 2, 2, None],
        vec!["l.zext", 1, 2, None],
        vec!["v.load", 3, 3, None],
        vec!["v.store", 4, 4, None],
        vec!["v.add", 2, 2, None],
        vec!["v.sub", 2, 2, None],
        vec!["v.mul", 2, 2, None],
        vec!["v.min", 2, 2, None],
        vec!["v.max", 2, 2, None],
        vec!["v.div", 2, 2, None],
        vec!["v.sqrt", 1, 1, None],
        vec!["v.sdot", 3, 3, None],
        vec!["v.f16.widen", 2, 2, None],
        vec!["v.f16.narrow", 2, 2, None],
        vec!["l.f16.widen", 1, 1, None],
        vec!["l.f16.narrow", 1, 1, None],
        vec!["v.or", 2, 2, None],
        vec!["v.and", 2, 2, None],
        vec!["v.xor", 2, 2, None],
        vec!["v.fma", 3, 3, None],
        vec!["v.broadcast", 1, 2, None],
        vec!["v.pack", 3, 3, None],
        vec!["v.packh", 3, 3, None],
        vec!["v.cmpeq", 2, 2, None],
        vec!["v.cmpgt", 2, 2, None],
        vec!["v.movemask", 1, 2, None],
        vec!["v.reduce", 1, 3, None],
        vec!["v.widen", 1, 2, None],
        vec!["v.extract", 3, 3, None],
        vec!["v.zeroupper", 0, 0, None],
        vec!["call", 1, -1, None],
        vec!["call.u", 1, -1, None],
        vec!["call.clo", 1, -1, None],
        vec!["call.rt", 1, -1, None],
        vec!["call.ext", 2, -1, None],
        vec!["call.ext.raw", 2, -1, None],
        vec!["jump", 1, -1, None],
        vec!["br", 3, 3, None],
        vec!["switch", 2, -1, None],
        vec!["ret", 0, -1, None],
        vec!["tailcall", 1, -1, None],
        vec!["tailcall.u", 1, -1, None],
        vec!["tailcall.clo", 1, -1, None],
        vec!["tailcall.rt", 1, -1, None],
        vec!["trap", 1, -1, None],
        vec!["unreachable", 0, 0, None]
    ]
}

/// Build the op-name -> (vec min-args max-args privileged-p) lookup map used by the type-discipline pass.
pub fn xav_air_build_op_map(rows: Vec<Val>, m: HashMap<String, Vec<Val>>) -> HashMap<String, Vec<Val>> {
    if rows.is_none() {
        m
    } else {
        let r = head(rows);
        xav_air_build_op_map(tail(rows), map_put(m, head(r), vec![nth(1, r), nth(2, r), nth(3, r)]))
    }
}

/// TC slot table mirrored from xa-air-tc-slot-info, xa-air-tc-slot-qwords and xa-air-tc-slot-public-p
/// (src/xa_air.aln): (name gc-scanned-p qwords public-p).
pub fn xav_air_tc_slot_rows() -> Vec<Val> {
    vec![
        vec!["arena-base", None, 1, None],
        vec!["arena-depth", None, 1, None],
        vec!["arena-epoch", None, 1, None],
        vec!["arena-epoch-gen", None, 1, None],
        vec!["arena-epochs", None, 64, None],
        vec!["arena-stack", None, 256, None],
        vec!["base", None, 1, None],
        vec!["caps-mask", None, 1, None],
        vec!["catch-records", None, 6836, None],
        vec!["catch-top", None, 1, None],
        vec!["efw", None, 8, None],
        vec!["equal-depth", None, 1, None],
        vec!["errbuf", None, 128, None],
        vec!["extra-argc", None, 1, true],
        vec!["extra-args", true, 1024, true],
        vec!["ffi-cleanup-top", None, 1, None],
        vec!["ffi-depth", None, 1, None],
        vec!["ffi-host-gs", None, 1, None],
        vec!["ffi-last-err", None, 1, None],
        vec!["ffi-saved-fp", None, 1, None],
        vec!["ffi-saved-hl", None, 1, None],
        vec!["ffi-saved-hp", None, 1, None],
        vec!["ffi-tramp-prev", None, 1, None],
        vec!["fmt-depth", None, 1, None],
        vec!["gc-bytes-alloc", None, 1, None],
        vec!["gc-bytes-live", None, 1, None],
        vec!["gc-major-cnt", None, 1, None],
        vec!["gc-minor-cnt", None, 1, None],
        vec!["is-major", None, 1, None],
        vec!["jit-chain", true, 1, None],
        vec!["jit-roots", true, 2, None],
        vec!["mv-count", None, 1, true],
        vec!["mv-marker", None, 1, true],
        vec!["mv-roots", true, 4, true],
        vec!["non-main", None, 1, None],
        vec!["nursery-end", None, 1, None],
        vec!["nursery-size", None, 1, None],
        vec!["nursery-start", None, 1, None],
        vec!["old-alt-end", None, 1, None],
        vec!["old-alt-start", None, 1, None],
        vec!["old-bump", None, 1, None],
        vec!["old-end", None, 1, None],
        vec!["old-start", None, 1, None],
        vec!["remset-buf", None, 1, None],
        vec!["remset-cap", None, 1, None],
        vec!["remset-count", None, 1, None],
        vec!["root-stash", true, 1, None],
        vec!["sandbox", None, 10, None],
        vec!["sb-stack-limit", None, 1, None],
        vec!["semi-size", None, 1, None],
        vec!["stack-limit", None, 1, None],
        vec!["thread-kind", None, 1, None],
        vec!["weak-sym-dirty", None, 1, None],
        vec!["weak-sym-head", None, 1, None]
    ]
}

/// Find the TC slot row named `name` in `rows`, or nil for an unknown slot.
pub fn xav_air_tc_slot_row(name: String, rows: Vec<Val>) -> Val {
    if rows.is_none() {
        None
    } else if (head(head(rows)) == name) {
        head(rows)
    } else {
        xav_air_tc_slot_row(name, tail(rows))
    }
}

/// Static builtin closure names, covering every xa-builtin-info entry (src/xa_comp_mac.aln) whose closure label
/// xa-air-rt-bclo-table (src/xa_air_rt_link.aln) defines, plus the xa-air-l-builtin-sym-p helper tables
/// (src/xa_air_lower.aln); every entry is a 0-capture runtime closure taking and returning tagged vals.
pub fn xav_air_builtin_clo_names() -> XaiStrList {
    vec![
        "*",
        "+",
        "-",
        "/",
        "<",
        "<=",
        "=",
        ">",
        ">=",
        "__xa_contract_fail",
        "__xa_contract_nonnegative",
        "__xa_fixp",
        "__xa_future",
        "__xa_map_get_str_range",
        "__xa_par_ref",
        "__xa_par_run",
        "__xa_par_vec",
        "__xa_recv_deadline",
        "__xa_recv_mbox_raw",
        "__xa_recv_stash_put",
        "__xa_recv_stash_take",
        "__xa_slice_chk",
        "__xa_str_range_eq",
        "__xa_str_range_to_str",
        "__xa_str_range_to_sym",
        "adler32-combine",
        "adler32-update",
        "append",
        "append-file",
        "apply",
        "assoc",
        "at",
        "bits->f64",
        "byte",
        "bytes-ascii-downcase",
        "bytes-ascii-upcase",
        "bytes-byte",
        "bytes-concat",
        "bytes-f32-at",
        "bytes-f64-at",
        "bytes-f64be-at",
        "bytes-find-byte",
        "bytes-find-byte-in",
        "bytes-find-html-special",
        "bytes-find-json-special",
        "bytes-find-non-ascii",
        "bytes-i64-at",
        "bytes-patch-u32",
        "bytes-scan-atom",
        "bytes-sha256-from-midstate",
        "bytes-sha256-midstate",
        "bytes-sha256-slice",
        "bytes-skip-json-ws",
        "bytes-skip-ws",
        "bytes-span-eq",
        "bytes-u16-at",
        "bytes-u16be-at",
        "bytes-u32",
        "bytes-u32-at",
        "bytes-u32be-at",
        "bytes-u56-at",
        "bytes-u64",
        "bytes-u64-at",
        "bytes-write-file",
        "bytes-xxh32",
        "bytes-xxh64",
        "bytes-xxh64-low",
        "caar",
        "cadr",
        "car",
        "cat",
        "cdar",
        "cddr",
        "cdr",
        "char-code",
        "char-code-at",
        "cli-args",
        "cons",
        "crc32-ieee-str",
        "crc32-ieee-u8-vec",
        "crc32c-str",
        "crc32c-u8-vec",
        "del",
        "elt",
        "eq",
        "equal",
        "error",
        "f16-bits->f32",
        "f32->f16-bits",
        "f32-fma",
        "f32-vec-add",
        "f32-vec-dot",
        "f32-vec-from-list",
        "f32-vec-len",
        "f32-vec-make",
        "f32-vec-ref",
        "f32-vec-scale",
        "f32-vec-set",
        "f32-vec-sum",
        "f32-vecp",
        "f64",
        "f64*",
        "f64+",
        "f64-",
        "f64->bits",
        "f64->int",
        "f64->str",
        "f64-fma",
        "f64-vec-add",
        "f64-vec-axpy",
        "f64-vec-dot",
        "f64-vec-from-list",
        "f64-vec-len",
        "f64-vec-make",
        "f64-vec-mul",
        "f64-vec-ref",
        "f64-vec-scale",
        "f64-vec-set",
        "f64-vec-sum",
        "f64-vecp",
        "f64/",
        "f64<",
        "f64=",
        "f64>",
        "f64p",
        "f64sqrt",
        "f64-floor",
        "f64-ceil",
        "f64-trunc",
        "fd-close",
        "fd-fallocate",
        "fd-fallocate-keep-size",
        "fd-fdatasync",
        "fd-flock",
        "fd-fsync-dir",
        "fd-ftruncate",
        "fd-mmap-len",
        "fd-mmap-read-f64-vec",
        "fd-mmap-read-i64",
        "fd-mmap-read-i64-vec",
        "fd-mmap-read-u8",
        "fd-mmap-ro",
        "fd-munmap",
        "fd-open",
        "fd-pread",
        "fd-pread-u8",
        "fd-pwrite",
        "fd-pwrite-u8",
        "fd-pwrite-u8-slice",
        "fd-size",
        "fd-write-append",
        "ffi-alloc-buf",
        "ffi-copy-at",
        "ffi-f64-dot-norm-ptr",
        "ffi-f64-dot-ptr",
        "ffi-find-json-special",
        "ffi-free-buf",
        "ffi-handle-free",
        "ffi-handle-get",
        "ffi-handle-new",
        "ffi-handle-poison",
        "ffi-handle-put",
        "ffi-handle-set",
        "ffi-handle-take",
        "ffi-handle-valid-p",
        "ext-bytes-cmp-str-range",
        "ext-bytes-crc32c",
        "ext-bytes-eq",
        "ext-bytes-eq-str-at",
        "ext-bytes-f32-beam-search",
        "ext-bytes-f32-certify-slab",
        "ext-bytes-f32-dot-at",
        "ext-bytes-f32-dot-batch",
        "ext-bytes-f32-l2-at",
        "ext-bytes-from-str",
        "ext-bytes-i64-at",
        "ext-bytes-len",
        "ext-bytes-p",
        "ext-bytes-slice",
        "ext-bytes-to-str",
        "ext-bytes-u16-at",
        "ext-bytes-u32-at",
        "ext-bytes-u64-at",
        "ext-bytes-u8-at",
        "ffi-ext-bytes-wrap",
        "mut-bytes-color-conv!",
        "mut-bytes-copy-from!",
        "mut-bytes-fill!",
        "mut-bytes-i64-at",
        "mut-bytes-len",
        "mut-bytes-p",
        "mut-bytes-png-unfilter-row!",
        "mut-bytes-set-i64!",
        "mut-bytes-set-u16!",
        "mut-bytes-set-u32!",
        "mut-bytes-set-u8!",
        "mut-bytes-swizzle4!",
        "mut-bytes-u16-at",
        "mut-bytes-u32-at",
        "mut-bytes-u8-at",
        "mut-bytes-yuv420-to-rgba!",
        "ffi-memcpy",
        "ffi-memeq",
        "ffi-memset",
        "ffi-parse-f64-to",
        "ffi-parse-i64-to",
        "ffi-read-i32",
        "ffi-read-i64-fx",
        "ffi-read-leb128-to",
        "ffi-read-u32",
        "ffi-read-zigzag-array",
        "ffi-read-zigzag-to",
        "ffi-scan-copy-json-str",
        "ffi-secret-alloc",
        "ffi-skip-json-ws",
        "ffi-span-eq",
        "ffi-state-get",
        "ffi-state-set",
        "ffi-write-i32",
        "ffi-write-i64-dec",
        "ffi-write-leb128",
        "ffi-write-zigzag",
        "ffi-write-zigzag-array",
        "ffi-write-zigzag-from",
        "ffi-null-ptr",
        "ffi-ptr-add",
        "ffi-ptr-null?",
        "ffi-read-bytes",
        "ffi-read-cstr",
        "ffi-read-f32",
        "ffi-read-f64",
        "ffi-read-f64-vec",
        "ffi-read-f64-vec-into!",
        "ffi-read-i64",
        "ffi-read-i64-vec",
        "ffi-read-str",
        "ffi-read-u32-be",
        "ffi-read-u64-be",
        "ffi-read-u8",
        "ffi-write-bytes",
        "ffi-write-f32",
        "ffi-write-f64",
        "ffi-write-f64-vec",
        "ffi-write-i64",
        "ffi-write-i64-vec",
        "ffi-write-u32-be",
        "ffi-write-u64-be",
        "ffi-write-u8",
        "ffi-zeroize!",
        "ffi-aes128-gcm-seal",
        "ffi-aes128-gcm-open",
        "ffi-aes256-gcm-seal",
        "ffi-aes256-gcm-open",
        "ffi-chacha20-poly1305-seal",
        "ffi-chacha20-poly1305-open",
        "ffi-sha256",
        "ffi-hmac-sha256",
        "force",
        "format-program",
        "format-sexp",
        "funcall",
        "functionp",
        "futurep",
        "fx*",
        "fx+",
        "fx-",
        "fx/",
        "fx<",
        "fx<=",
        "fx=",
        "fx>",
        "fx>=",
        "fxand",
        "fxmod",
        "fxmulhi",
        "fxor",
        "fxshl",
        "fxshr",
        "fxxor",
        "get",
        "has",
        "hmac-sha256",
        "i32-vec-add",
        "i32-vec-dot",
        "i32-vec-from-list",
        "i32-vec-jpeg-idct8x8",
        "i32-vec-len",
        "i32-vec-make",
        "i32-vec-ref",
        "i32-vec-set",
        "i32-vec-sum",
        "i32-vec-vp8l-xform",
        "i32-vecp",
        "i64-clz",
        "i64-ctz",
        "i64-popcnt",
        "i64-vec-from-list",
        "i64-vec-jpeg-fdct8x8",
        "i64-vec-len",
        "i64-vec-make",
        "i64-vec-ref",
        "i64-vec-set",
        "i64-vec-sum",
        "i64-vecp",
        "int",
        "integerp",
        "len",
        "length",
        "list",
        "make-map",
        "make-pid",
        "map",
        "map-del",
        "map-fold",
        "map-from-pairs",
        "map-get",
        "map-has",
        "map-keys",
        "map-len",
        "map-merge",
        "map-put",
        "mapp",
        "member",
        "mmap-file",
        "mod",
        "monitor",
        "node-connect",
        "node-listen",
        "not",
        "nth",
        "null",
        "number-to-string",
        "numberp",
        "pairp",
        "parse-lisp",
        "pfold",
        "pidp",
        "pmap",
        "pmap-vec",
        "print",
        "print-err",
        "proc-read-line",
        "proc-spawn",
        "proc-wait",
        "proc-write",
        "put",
        "read-file",
        "read-line",
        "recv",
        "recv-timeout",
        "reverse",
        "secret-slot-from-ffi",
        "self",
        "send",
        "sha256",
        "shm-ring-attach",
        "shm-ring-call",
        "shm-ring-close",
        "slice",
        "slice-eq",
        "slice-len",
        "slice-ref",
        "slice-to-string",
        "slice-to-symbol",
        "slicep",
        "spawn",
        "str",
        "strbuf-clear!",
        "strbuf-len",
        "strbuf-new",
        "strbuf-push-backref!",
        "strbuf-push-byte!",
        "strbuf-push-f32!",
        "strbuf-push-f64!",
        "strbuf-push-i64!",
        "strbuf-push-slice!",
        "strbuf-push-str!",
        "strbuf-push-u16!",
        "strbuf-push-u32!",
        "strbuf-push-u56!",
        "strbuf-push-u64!",
        "strbuf-to-str",
        "strbufp",
        "string-append",
        "string-downcase",
        "string-eq-at",
        "string-find",
        "string-join",
        "string-length",
        "string-ref",
        "string-to-number",
        "string-to-symbol",
        "stringp",
        "sub",
        "substring",
        "sym",
        "symbol-to-string",
        "symbolp",
        "sys-argv",
        "sys-exec",
        "sys-fd-read-bytes",
        "sys-fd-read-exact-ptr",
        "sys-fd-read-ptr",
        "sys-fd-write-bytes",
        "sys-fd-write-ptr",
        "sys-getcwd",
        "sys-lstat",
        "sys-mkdir",
        "sys-readdir",
        "sys-readlink",
        "sys-rename",
        "sys-stat",
        "sys-time-ns",
        "sys-unlink",
        "sys-wall-seconds",
        "u8-vec-byte-op",
        "u8-vec-copy-str",
        "u8-vec-deinterleave",
        "u8-vec-find",
        "u8-vec-from-list",
        "u8-vec-interleave",
        "u8-vec-len",
        "u8-vec-lut256",
        "u8-vec-macc-u8",
        "u8-vec-make",
        "u8-vec-png-unfilter-row",
        "u8-vec-ref",
        "u8-vec-resample-h",
        "u8-vec-resample-v16",
        "u8-vec-swizzle4",
        "u8-vec-vp8-lpf",
        "u8-vec-set",
        "u8-vec-sum",
        "u8-vecp",
        "unix-accept",
        "unix-close",
        "unix-connect",
        "unix-listen",
        "unix-read-line",
        "unix-read-line-bounded",
        "unix-write",
        "unix-write-bounded",
        "uring-batch-pread-u8",
        "uring-batch-pwrite-sync",
        "uring-probe",
        "vec",
        "vec-len",
        "vec-make",
        "vec-ref",
        "vec-set",
        "vecp",
        "write-file",
        "write-stdout",
        "xa-jit-call",
        "xa-jit-sandbox",
        "xa-jit-sandbox-isolated",
        "xa-jit-sandbox-stats",
        "xa-try",
        "xa-write-elf-raw",
        "bytes-aes128-cbc-mac",
        "bytes-aes128-ctr32be",
        "bytes-aes128-ecb-block",
        "bytes-aes128-ecb-decrypt-block",
        "bytes-aes256-ecb-block",
        "bytes-aes256-ecb-decrypt-block",
        "bytes-crc32c",
        "bytes-from-tvec",
        "bytes-to-f32-vec",
        "bytes-to-f64-vec",
        "bytes-to-i32-vec",
        "bytes-to-i64-vec",
        "f16-bits->f32",
        "f32->f16-bits",
        "f32-fma",
        "f64-fma",
        "f32-beam-search",
        "f32-beam-step",
        "f32-vec-dot-at",
        "f32-vec-dot-batch",
        "f32-vec-dot-rows",
        "f32-vec-rng-select",
        "f64-beam-merge",
        "f64-beam-pop",
        "f64-beam-reset",
        "f64-beam-sort",
        "f64-vec-dot-sel",
        "f64-vec-filter-sel",
        "f64-vec-mask-dot",
        "f64-vec-mask-filter",
        "f64-vec-mul-add1",
        "f64-vec-scatter-add",
        "f64-vec-scatter-add2",
        "fd-mmap-read-f32-vec",
        "fd-mmap-read-i32-vec",
        "i32-vec-filter-range",
        "i32-vec-filter-sel",
        "i32-vec-hist",
        "i32-vec-mask-range",
        "i32-vec-pack-cond",
        "i32-vec-argon2-fill-block",
        "i64-vec-count-distinct-sel",
        "i64-vec-ecc",
        "i64-vec-hash-sum",
        "i64-vec-ntt",
        "i64-vec-pqmul",
        "i64-vec-radix-part8",
        "u8-vec-adc-rows",
        "u8-vec-blit-2d",
        "u8-vec-copy",
        "u8-vec-copy-str-2d",
        "u8-vec-fill",
        "u8-vec-eq-range",
        "u8-vec-hamming-rows",
        "u8-vec-set-u16",
        "u8-vec-set-u32",
        "u8-vec-set-u56",
        "secret-slot-aead-seal-into",
        "secret-slot-aead-open-into",
        "secret-slot-quic-1rtt-seal-into",
        "secret-slot-quic-1rtt-open-into",
        "u64",
        "u64->i64",
        "u64-not",
        "u64-bswap",
        "u64+",
        "u64-",
        "u64*",
        "u64-mulhi",
        "u64-div",
        "u64-rem",
        "u64-add-carry",
        "u64-sub-borrow",
        "u64-and",
        "u64-or",
        "u64-xor",
        "u64-shl",
        "u64-shr",
        "u64-sar",
        "u64-rotl",
        "u64-rotr",
        "u64=",
        "u64<",
        "u64<=",
        "u64>",
        "u64>=",
        "u8-vec-u16-at",
        "u8-vec-u32-at",
        "u8-vec-u56-at",
        "i32-vec-jpeg-idct8x8",
        "i32-vec-vp8l-xform",
        "i64-vec-jpeg-fdct8x8",
        "u8-vec-png-unfilter-row",
        "u8-vec-vp8-lpf",
        "ext-bytes-f32-dot-at",
        "ext-bytes-f32-dot-batch",
        "ext-bytes-f32-l2-at",
        "uring-close",
        "uring-open",
        "uring-ring-pread-u8",
        "uring-ring-pwrite-sync",
        "vec-append",
        "vec-drop",
        "vec-push",
        "vec-sub",
        "vec-tail",
        "vec-take"
    ]
}

/// Build a string lookup set from a list of names.
pub fn xav_air_build_str_set(xs: XaiStrList, m: XaiStrSet) -> XaiStrSet {
    if xs.is_none() {
        m
    } else {
        xav_air_build_str_set(tail(xs), map_put(m, head(xs), true))
    }
}

/// Tests whether `cn` uses the `__xa_b_` builtin-closure alias prefix.
pub fn xav_air_bi_alias_p(cn: String) -> bool {
    (
        (cn.len() >= 7) &&
        ((&cn[0..7] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "__xa_b_")
    )
}

/// Tests whether an AIR operand names an SSA variable (a non-nil, non-t symbol).
pub fn xav_air_var_opnd_p(x: Val) -> bool {
    (symbolp(x) && ((!x.is_none()) && (!(al_eq(x, true)))))
}

/// Recognize canonical lane-typed vectors, excluding malformed vector type forms.
// local
fn xav_air_vec_ty_p(ty: Val) -> bool {
    (if stringp(ty) { xav_str_starts_with_p(ty, "vec:") } else { None })
}

/// Canonical AIR value types: scalar machine types, boxed values, pointers and lane-typed vectors.
pub fn xav_air_valid_ty_p(ty: Val) -> bool {
    if stringp(ty) {
        if (ty == "val") {
            true
        } else {
            if (ty == "ptr") {
                true
            } else {
                if (ty == "i64") {
                    true
                } else {
                    if (ty == "i32") {
                        true
                    } else {
                        if (ty == "i16") {
                            true
                        } else {
                            if (ty == "i8") {
                                true
                            } else {
                                if (ty == "b1") {
                                    true
                                } else {
                                    (if (ty == "f64") { true } else { (if (ty == "f32") { true } else { xav_air_vec_ty_p(ty) }) })
                                }
                            }
                        }
                    }
                }
            }
        }
    } else {
        None
    }
}

/// Unboxed raw integer types i8..i64 (xa-air-v-raw-int-type-p).
pub fn xav_air_raw_int_ty_p(ty: Val) -> bool {
    ((ty == "i64") || ((ty == "i32") || ((ty == "i16") || (ty == "i8"))))
}

/// Byte width of a type that l.bitcast may reinterpret (i8..i64, f32, f64), or -1 for val, ptr, b1, vec and unknowns.
pub fn xav_air_bitcast_bytes(ty: Val) -> i64 {
    if ((ty == "i64") || (ty == "f64")) {
        8
    } else if ((ty == "i32") || (ty == "f32")) {
        4
    } else if (ty == "i16") {
        2
    } else if (ty == "i8") {
        1
    } else {
        -1
    }
}

/// Whether type `ty` is in class `cls`: an exact type name, or "raw-int" (i8..i64), "float" (f32/f64), "scalar" (a raw
/// integer or float), "mem-base" (val/ptr), "int-or-ptr", "i64-or-ptr", "val-or-i64", "val-or-raw-int",
/// "b1-or-raw-int" or "i64-or-i8".
pub fn xav_air_ty_in_p(ty: Val, cls: String) -> bool {
    if (!stringp(ty)) {
        None
    } else if (cls == "vec") {
        xav_air_vec_ty_p(ty)
    } else if (cls == "raw-int") {
        xav_air_raw_int_ty_p(ty)
    } else if (cls == "float") {
        ((ty == "f64") || (ty == "f32"))
    } else if (cls == "scalar") {
        al_or(xav_air_raw_int_ty_p(ty), || ((ty == "f64") || (ty == "f32")))
    } else if (cls == "mem-base") {
        ((ty == "val") || (ty == "ptr"))
    } else if (cls == "int-or-ptr") {
        al_or(xav_air_raw_int_ty_p(ty), || (ty == "ptr"))
    } else if (cls == "i64-or-ptr") {
        ((ty == "i64") || (ty == "ptr"))
    } else if (cls == "val-or-i64") {
        ((ty == "val") || (ty == "i64"))
    } else if (cls == "val-or-raw-int") {
        (if (ty == "val") { true } else { xav_air_raw_int_ty_p(ty) })
    } else if (cls == "b1-or-raw-int") {
        (if (ty == "b1") { true } else { xav_air_raw_int_ty_p(ty) })
    } else if (cls == "i64-or-i8") {
        ((ty == "i64") || (ty == "i8"))
    } else {
        (ty == cls)
    }
}

/// Printable name of a possibly missing type.
pub fn xav_air_ty_name(ty: Val) -> String {
    if stringp(ty) {
        ty
    } else {
        "none"
    }
}

/// Type of an operand as xa-air-v-op-type infers it: an SSA variable's declared type, i64 for (i N), f64 for (f X),
/// val for nil, t, (sym S), (str S), (data D) and string literals, and nil for non-value forms ((type T), blocks).
pub fn xav_air_opnd_ty(x: Val, val_ty: XaiStrStrMap) -> Option<String> {
    if al_truthy(&(xav_air_var_opnd_p(x))) {
        al_map_get_or(val_ty, x.to_string(), None)
    } else if (x.is_none() || al_eq(x, true) || stringp(x)) {
        "val"
    } else if f64p(x) {
        "f64"
    } else if numberp(x) {
        "i64"
    } else if pairp(x) {
        let h = xav_air_id(head(x));
        if (h == "i") {
            "i64"
        } else if (h == "f") {
            "f64"
        } else if ((h == "sym") || (h == "str") || (h == "data")) {
            "val"
        } else {
            None
        }
    } else {
        None
    }
}

/// The i-th operand of `xs`, or an empty-vector placeholder (typed nil by xav-air-opnd-ty) when `xs` is too short, so a
/// missing operand is never mistaken for the nil literal, which is a val.
pub fn xav_air_nth_opnd(xs: Val, i: i64) -> Val {
    if (!pairp(xs)) {
        vec![]
    } else if (i <= 0) {
        head(xs)
    } else {
        xav_air_nth_opnd(tail(xs), al_wrap((i - 1)))
    }
}

/// Error unless operand `x` (described by `what`) has a type in class `cls`.
pub fn xav_air_opnd_in_err(x: Val, cls: String, val_ty: XaiStrStrMap, what: String) -> Option<String> {
    let ty = xav_air_opnd_ty(x, val_ty);
    if al_truthy(&(xav_air_ty_in_p(ty, cls))) {
        None
    } else {
        concat(what, " must be ", cls, " (got ", xav_air_ty_name(ty), ")")
    }
}

/// Error for the first operand of `xs` (numbered from `i`) whose type is outside class `cls`, or nil.
pub fn xav_air_opnds_in_err(xs: Val, cls: String, val_ty: XaiStrStrMap, op: String, i: i64) -> Option<String> {
    if (!pairp(xs)) {
        None
    } else if al_truthy(&(xav_air_ty_in_p(xav_air_opnd_ty(head(xs), val_ty), cls))) {
        xav_air_opnds_in_err(tail(xs), cls, val_ty, op, al_wrap((i + 1)))
    } else {
        xav_air_opnd_in_err(head(xs), cls, val_ty, concat(op, " operand ", i.to_string()))
    }
}

/// Error unless the instruction has exactly one destination and its type is in class `cls`.
pub fn xav_air_dst1_err(dsts: XaiStrPairList, cls: String, op: String) -> Option<String> {
    if (pairp(dsts) && tail(dsts).is_none() && al_truthy(&(xav_air_ty_in_p(tail(head(dsts)), cls)))) {
        None
    } else {
        concat(op, " must produce exactly 1 ", cls, " destination")
    }
}

/// Error for the first destination whose declared type is outside class `cls`, or nil.
pub fn xav_air_dsts_in_err(dsts: XaiStrPairList, cls: String, op: String) -> Option<String> {
    if dsts.is_none() {
        None
    } else if al_truthy(&(xav_air_ty_in_p(tail(head(dsts)), cls))) {
        xav_air_dsts_in_err(tail(dsts), cls, op)
    } else {
        concat(op, " destination '", head(head(dsts)), "' must be ", cls, " (got ", tail(head(dsts)), ")")
    }
}

/// Error unless the instruction has no destinations.
pub fn xav_air_no_dst_err(dsts: XaiStrPairList, op: String) -> Option<String> {
    if dsts.is_none() {
        None
    } else {
        concat(op, " cannot have destinations")
    }
}

/// Error for the first destination whose declared type is not a valid AIR type, or nil.
pub fn xav_air_dsts_valid_err(dsts: XaiStrPairList, op: String) -> Option<String> {
    if dsts.is_none() {
        None
    } else if al_truthy(&(xav_air_valid_ty_p(tail(head(dsts))))) {
        xav_air_dsts_valid_err(tail(dsts), op)
    } else {
        concat(op, " destination '", head(head(dsts)), "' has invalid AIR type ", tail(head(dsts)))
    }
}

/// Tests whether any parsed `(name . type)` destination has type `ptr`.
pub fn xav_air_has_ptr_dst_p(dsts: XaiStrPairList) -> bool {
    if dsts.is_none() {
        None
    } else if (tail(head(dsts)) == "ptr") {
        true
    } else {
        xav_air_has_ptr_dst_p(tail(dsts))
    }
}

/// The type of a leading (type T) operand (canonicalized by xav-air-type-str), or nil when there is none.
pub fn xav_air_lead_ty(args: Val) -> Option<String> {
    if (pairp(args) &&
        pairp(head(args)) &&
        (xav_air_id(head(head(args))) == "type") &&
        pairp(tail(head(args)))) {
        xav_air_type_str(nth(1, head(args)))
    } else {
        None
    }
}

/// The operands that follow an optional leading (type T).
pub fn xav_air_after_ty(args: Val) -> Val {
    if xav_air_lead_ty(args).is_none() {
        args
    } else {
        tail(args)
    }
}

/// Tests whether an operand is a (kind K) guard-kind immediate (the optional first operand of h.is and h.check).
pub fn xav_air_kind_opnd_p(x: Val) -> bool {
    (pairp(x) && (xav_air_id(head(x)) == "kind"))
}

/// Extract an optional leading struct kind from `(kind K)` or a bare kind symbol not bound as an SSA variable.
pub fn xav_air_struct_kind(x: Val, val_ty: XaiStrStrMap) -> Option<String> {
    if (al_truthy(&(xav_air_kind_opnd_p(x))) && pairp(tail(x))) {
        xav_air_id(nth(1, x))
    } else if (symbolp(x) && (!x.is_none()) && (!(al_eq(x, true))) && (!val_ty.contains_key(x.to_string()))) {
        let k = x.to_string();
        if ((k == "raw-i64-struct") || (k == "raw-f64-struct") || (k == "vec") || (k == "struct")) {
            k
        } else {
            None
        }
    } else {
        None
    }
}

/// Tests whether an operand is a (sym S) immediate.
pub fn xav_air_sym_opnd_p(x: Val) -> bool {
    (pairp(x) && ((xav_air_id(head(x)) == "sym") && pairp(tail(x))))
}

/// Tests whether an operand is an integer (i N) immediate.
pub fn xav_air_int_imm_p(x: Val) -> bool {
    (
        pairp(x) &&
        (
            (xav_air_id(head(x)) == "i") &&
            (pairp(tail(x)) && (numberp(nth(1, x)) && (!(f64p(nth(1, x))))))
        )
    )
}

/// Tests whether `op` starts with the two-character family prefix `pfx` ("h." or "v.").
pub fn xav_air_op_family_p(op: String, pfx: String) -> bool {
    (
        (op.len() >= 2) &&
        ((&op[0..2] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == pfx)
    )
}

/// Memory and atomic ops whose first operand is a mandatory (type T) (xa-air-op-takes-type0-p).
pub fn xav_air_type0_op_p(op: String) -> bool {
    (
        (op == "l.load") ||
        (
            (op == "l.load.imm") ||
            (
                (op == "l.load.vol") ||
                (
                    (op == "l.loadx") ||
                    (
                        (op == "l.store") ||
                        (
                            (op == "l.store.vol") ||
                            (
                                (op == "l.storex") ||
                                (
                                    (op == "l.load.acq") ||
                                    (
                                        (op == "l.load.sc") ||
                                        (
                                            (op == "l.store.rel") ||
                                            (
                                                (op == "l.store.sc") ||
                                                (
                                                    (op == "l.cas") ||
                                                    ((op == "l.xchg") || ((op == "l.xadd") || ((op == "v.load") || (op == "v.store"))))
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
}

/// Load ops whose first operand after the (type T) is the memory base.
pub fn xav_air_mem_load_op_p(op: String) -> bool {
    (
        (op == "l.load") ||
        (
            (op == "l.load.imm") ||
            (
                (op == "l.load.vol") ||
                ((op == "l.load.acq") || ((op == "l.load.sc") || ((op == "l.loadx") || (op == "v.load"))))
            )
        )
    )
}

/// Memory ops (loads, stores and atomics) whose base operand must be a `val` or `ptr`.
pub fn xav_air_mem_base_op_p(op: String) -> bool {
    al_or(
        xav_air_mem_load_op_p(op),
        || (
            (op == "l.store") ||
            (
                (op == "l.store.vol") ||
                (
                    (op == "l.storex") ||
                    (
                        (op == "l.store.wb") ||
                        (
                            (op == "l.store.rel") ||
                            (
                                (op == "l.store.sc") ||
                                ((op == "l.cas") || ((op == "l.xadd") || ((op == "l.xchg") || (op == "v.store"))))
                            )
                        )
                    )
                )
            )
        )
    )
}

/// Raw-integer ALU ops taking and producing i8..i64 only (never a val or ptr, so neither can be laundered).
pub fn xav_air_raw_int_op_p(op: String) -> bool {
    (
        (op == "l.add") ||
        (
            (op == "l.sub") ||
            (
                (op == "l.mul") ||
                (
                    (op == "l.and") ||
                    (
                        (op == "l.or") ||
                        (
                            (op == "l.xor") ||
                            (
                                (op == "l.shl") ||
                                (
                                    (op == "l.shr") ||
                                    (
                                        (op == "l.sar") ||
                                        (
                                            (op == "l.sdiv") ||
                                            (
                                                (op == "l.udiv") ||
                                                (
                                                    (op == "l.srem") ||
                                                    (
                                                        (op == "l.urem") ||
                                                        (
                                                            (op == "l.mulh") ||
                                                            (
                                                                (op == "l.umulh") ||
                                                                (
                                                                    (op == "l.not") ||
                                                                    (
                                                                        (op == "l.neg") ||
                                                                        (
                                                                            (op == "l.popcnt") ||
                                                                            ((op == "l.clz") || ((op == "l.ctz") || ((op == "l.bswap") || (op == "l.rotr32"))))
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
}

/// Overflow and carry ops producing (i64 b1) from i64 operands.
pub fn xav_air_ovf_op_p(op: String) -> bool {
    (
        (op == "l.add.ovf") ||
        ((op == "l.sub.ovf") || ((op == "l.mul.ovf") || ((op == "l.add.c") || (op == "l.sub.c"))))
    )
}

/// Integer and pointer comparisons producing a b1.
pub fn xav_air_int_cmp_op_p(op: String) -> bool {
    (
        (op == "l.eq") ||
        (
            (op == "l.ne") ||
            (
                (op == "l.lt") ||
                (
                    (op == "l.le") ||
                    (
                        (op == "l.gt") ||
                        (
                            (op == "l.ge") ||
                            ((op == "l.ult") || ((op == "l.ule") || ((op == "l.ugt") || (op == "l.uge"))))
                        )
                    )
                )
            )
        )
    )
}

/// AIR-H predicates producing a b1 from val operands.
pub fn xav_air_h_pred_op_p(op: String) -> bool {
    (
        (op == "h.is") ||
        (
            (op == "h.null?") ||
            (
                (op == "h.fx.eq") ||
                (
                    (op == "h.fx.lt") ||
                    (
                        (op == "h.fx.le") ||
                        (
                            (op == "h.fx.gt") ||
                            (
                                (op == "h.fx.ge") ||
                                (
                                    (op == "h.num.eq") ||
                                    (
                                        (op == "h.lt") ||
                                        (
                                            (op == "h.le") ||
                                            (
                                                (op == "h.gt") ||
                                                ((op == "h.ge") || ((op == "h.eq") || ((op == "h.ne") || (op == "h.equal"))))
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
}

/// AIR-H value ops producing one val from val operands.
pub fn xav_air_h_val_op_p(op: String) -> bool {
    (
        (op == "h.check") ||
        (
            (op == "h.add") ||
            (
                (op == "h.sub") ||
                (
                    (op == "h.mul") ||
                    (
                        (op == "h.div") ||
                        (
                            (op == "h.mod") ||
                            (
                                (op == "h.fx.add") ||
                                (
                                    (op == "h.fx.sub") ||
                                    (
                                        (op == "h.fx.mul") ||
                                        (
                                            (op == "h.fx.div") ||
                                            (
                                                (op == "h.fx.mod") ||
                                                (
                                                    (op == "h.fx.and") ||
                                                    (
                                                        (op == "h.fx.or") ||
                                                        (
                                                            (op == "h.fx.xor") ||
                                                            (
                                                                (op == "h.fx.shl") ||
                                                                (
                                                                    (op == "h.fx.shr") ||
                                                                    (
                                                                        (op == "h.cons") ||
                                                                        (
                                                                            (op == "h.car") ||
                                                                            (
                                                                                (op == "h.cdr") ||
                                                                                (
                                                                                    (op == "h.vec.new") ||
                                                                                    (
                                                                                        (op == "h.vec.len") ||
                                                                                        (
                                                                                            (op == "h.str.len") ||
                                                                                            (
                                                                                                (op == "h.str.cat") ||
                                                                                                (
                                                                                                    (op == "h.map.get") ||
                                                                                                    ((op == "h.map.put") || ((op == "h.map.put.reuse") || (op == "h.rev.reuse")))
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
}

/// Tests whether an instruction carries a `(type ptr)` operand: a raw pointer stored to and reloaded from memory or
/// the TC block leaves SSA, so Rule P1 could not see it cross a safepoint.
pub fn xav_air_has_ptr_type_arg_p(args: Val) -> bool {
    if (!pairp(args)) {
        None
    } else if (pairp(head(args)) &&
        (xav_air_id(head(head(args))) == "type") &&
        pairp(tail(head(args))) &&
        (xav_air_type_str(nth(1, head(args))) == "ptr")) {
        true
    } else {
        xav_air_has_ptr_type_arg_p(tail(args))
    }
}

/// Destination and stored-value typing of a memory op (xa-air-v-check-inst-typing) given its (type T) name `mty`
/// ("none" if absent) and the operands `rem` after it: loads and l.xchg/l.xadd define exactly one value of type T,
/// stores define nothing and store a T value (a val for l.store.wb, a vector for v.store), and l.cas swaps T values.
pub fn xav_air_mem_value_err(dsts: XaiStrPairList, op: String, mty: String, rem: Val, val_ty: XaiStrStrMap) -> Option<String> {
    let d0 = (if pairp(dsts) { tail(head(dsts)) } else { None });
    if al_truthy(&(xav_air_mem_load_op_p(op))) {
        if (!(pairp(dsts) && tail(dsts).is_none())) {
            concat(op, " requires exactly 1 destination")
        } else if ((op == "v.load") && (!al_truthy(&(xav_air_vec_ty_p(d0))))) {
            "v.load must produce a vec destination"
        } else if (!(d0 == mty)) {
            concat(op, " destination type ", xav_air_ty_name(d0), " mismatches (type ", mty, ")")
        } else {
            None
        }
    } else if ((op == "l.store") || (op == "l.store.vol") || (op == "l.store.rel") || (op == "l.store.sc")) {
        al_or(
            xav_air_no_dst_err(dsts, op),
            || xav_air_opnd_in_err(xav_air_nth_opnd(rem, 2), mty, val_ty, concat(op, " stored value"))
        )
    } else if (op == "l.storex") {
        al_or(
            xav_air_no_dst_err(dsts, op),
            || xav_air_opnd_in_err(xav_air_nth_opnd(rem, al_wrap((xav_list_len(rem) - 1))), mty, val_ty, "l.storex stored value")
        )
    } else if (op == "l.store.wb") {
        if (!dsts.is_none()) {
            "l.store.wb cannot have destinations"
        } else if (!((mty == "none") || (mty == "val"))) {
            "l.store.wb (type T) must be val"
        } else if (!(xav_list_len(rem) == 3)) {
            "l.store.wb expects base, offset and value operands"
        } else {
            xav_air_opnd_in_err(xav_air_nth_opnd(rem, 2), "val", val_ty, "l.store.wb value")
        }
    } else if (op == "v.store") {
        al_or(
            xav_air_no_dst_err(dsts, op),
            || al_or(
                if al_truthy(&(xav_air_vec_ty_p(mty))) {
                    None
                } else {
                    "v.store (type T) must be a vector type"
                },
                || xav_air_opnd_in_err(xav_air_nth_opnd(rem, 2), "vec", val_ty, "v.store value")
            )
        )
    } else if (op == "l.cas") {
        if (!((xav_list_len(dsts) == 1) || (xav_list_len(dsts) == 2))) {
            "l.cas must have 1 or 2 destinations"
        } else if (!(d0 == mty)) {
            "l.cas old-value destination must match its (type T)"
        } else if (pairp(tail(dsts)) && (!(al_truthy(&(xav_air_ty_in_p(tail(nth(1, dsts)), "b1-or-raw-int")))))) {
            "l.cas success destination must be b1 or a raw integer"
        } else {
            al_or(
                xav_air_opnd_in_err(xav_air_nth_opnd(rem, 2), mty, val_ty, "l.cas expected value"),
                || xav_air_opnd_in_err(xav_air_nth_opnd(rem, 3), mty, val_ty, "l.cas new value")
            )
        }
    } else if ((op == "l.xchg") || (op == "l.xadd")) {
        if (pairp(dsts) && tail(dsts).is_none() && (d0 == mty)) {
            xav_air_opnd_in_err(xav_air_nth_opnd(rem, 2), mty, val_ty, concat(op, " value"))
        } else {
            concat(op, " must produce exactly 1 destination of its (type T)")
        }
    } else {
        None
    }
}

/// True when `op` writes memory (store or atomic RMW), forbidding static read-only `(data ...)` as its base.
// local
fn xav_air_mem_write_op_p(op: String) -> bool {
    (
        (op == "l.store") ||
        (
            (op == "l.store.vol") ||
            (
                (op == "l.store.rel") ||
                (
                    (op == "l.store.sc") ||
                    (
                        (op == "l.storex") ||
                        (
                            (op == "l.store.wb") ||
                            ((op == "v.store") || ((op == "l.cas") || ((op == "l.xchg") || (op == "l.xadd"))))
                        )
                    )
                )
            )
        )
    )
}

/// True when `x` is a static `(data ...)` operand.
// local
fn xav_air_data_opnd_p(x: Val) -> bool {
    (pairp(x) && (xav_air_id(head(x)) == "data"))
}

/// Validate optional `scale` and `off` operands of `l.loadx` / `l.storex` are i64.
// local
fn xav_air_idx_tail_err(op: String, rem: Val, val_ty: XaiStrStrMap) -> Option<String> {
    let st_p = (op == "l.storex");
    let nrem = xav_list_len(rem);
    let sc_err = if (nrem >= (if al_truthy(&(st_p)) { 4 } else { 3 })) {
        xav_air_opnd_in_err(xav_air_nth_opnd(rem, 2), "i64", val_ty, concat(op, " scale"))
    } else {
        None
    };
    if al_truthy(&(sc_err)) {
        sc_err
    } else {
        if (nrem >= (if al_truthy(&(st_p)) { 5 } else { 4 })) {
            xav_air_opnd_in_err(xav_air_nth_opnd(rem, 3), "i64", val_ty, concat(op, " offset"))
        } else {
            None
        }
    }
}

/// Typing of memory and atomic ops (xa-air-v-check-inst-typing): a valid leading (type T) on every typed access (never
/// ptr: a raw pointer that leaves SSA escapes Rule P1), T equal to the loaded or stored value type, a val/ptr base
/// (never immutable `(data ...)` on writes), and i64 offset/index/scale operands.
pub fn xav_air_mem_typing_err(dsts: XaiStrPairList, op: String, args: Val, val_ty: XaiStrStrMap) -> Option<String> {
    let mty = xav_air_lead_ty(args);
    let rem = xav_air_after_ty(args);
    let base_op = xav_air_nth_opnd(rem, 0);
    if (al_truthy(&(xav_air_type0_op_p(op))) && mty.is_none()) {
        concat(op, " requires a leading (type T) operand")
    } else if ((!mty.is_none()) && (!al_truthy(&(xav_air_valid_ty_p(mty))))) {
        concat(op, " has an invalid (type ", mty, ")")
    } else if (al_truthy(&(xav_air_mem_write_op_p(op))) && al_truthy(&(xav_air_data_opnd_p(base_op)))) {
        concat(op, " illegal on immutable static data base")
    } else {
        al_or(
            xav_air_opnd_in_err(base_op, "mem-base", val_ty, concat(op, " memory base")),
            || al_or(
                xav_air_opnd_in_err(xav_air_nth_opnd(rem, 1), "i64", val_ty, concat(op, (if ((op == "l.loadx") || (op == "l.storex")) { " index" } else { " offset" }))),
                || al_or(
                    if ((op == "l.loadx") || (op == "l.storex")) {
                        xav_air_idx_tail_err(op, rem, val_ty)
                    } else {
                        None
                    },
                    || xav_air_mem_value_err(dsts, op, xav_air_ty_name(mty), rem, val_ty)
                )
            )
        )
    }
}

/// The slot name a TC operand denotes ((sym S), (str S), (kind K) or a string literal, as xa-air-v-tc-slot-name).
pub fn xav_air_tc_slot_name(x: Val) -> Option<String> {
    if stringp(x) {
        x
    } else if (pairp(x) &&
        pairp(tail(x)) &&
        ((xav_air_id(head(x)) == "sym") ||
            (xav_air_id(head(x)) == "str") ||
            (xav_air_id(head(x)) == "kind"))) {
        let v = nth(1, x);
        if symbolp(v) {
            v.to_string()
        } else if stringp(v) {
            v
        } else {
            None
        }
    } else {
        None
    }
}

/// Index check of an indexed TC access in an unprivileged module (xa-air-v-check-tc-idx): an i64 immediate (a dynamic
/// index needs a privileged module) within an array slot of `qwords` words.
pub fn xav_air_tc_idx_err(x: Val, op: String, sname: String, qwords: i64, val_ty: XaiStrStrMap) -> Option<String> {
    if (!(xav_air_opnd_ty(x, val_ty) == "i64")) {
        concat(op, " index must have type i64")
    } else if (qwords == 1) {
        concat(op, " indexed form not allowed on scalar slot ", sname)
    } else if (!al_truthy(&(xav_air_int_imm_p(x)))) {
        concat(op, " dynamic TC index requires privileged module")
    } else if ((nth(1, x) < 0) || (nth(1, x) >= qwords)) {
        concat(op, " index out of bounds for TC slot ", sname, ": ", (nth(1, x)).to_string())
    } else {
        None
    }
}

/// Typing of l.tc.store's value operand `vx`: a (type T) match, never a raw ptr, and a val for a GC-scanned slot.
pub fn xav_air_tc_store_val_err(vx: Val, mty: Option<String>, scanned_p: bool, sname: String, val_ty: XaiStrStrMap) -> Option<String> {
    let vty = xav_air_opnd_ty(vx, val_ty);
    if (vty.is_none() || ((!mty.is_none()) && (!(vty == mty)))) {
        "l.tc.store value type mismatches (type T)"
    } else if (vty == "ptr") {
        "l.tc.store cannot store a raw ptr (it would leave SSA and escape Rule P1)"
    } else if (al_truthy(&(scanned_p)) && (!(vty == "val"))) {
        concat("Cannot store non-val type ", vty, " into GC-scanned TC slot ", sname)
    } else {
        None
    }
}

/// TC op typing in an unprivileged module (xa-air-v-check-tc-op): a known slot, public unless reading the sandbox mode
/// into one i64, a (type T) matching the loaded or stored value, val values for GC-scanned slots, in-range immediate
/// indices on array slots only, and never a raw ptr in or out of the TC block.
pub fn xav_air_tc_typing_err(dsts: XaiStrPairList, op: String, args: Val, val_ty: XaiStrStrMap) -> Option<String> {
    let mty = xav_air_lead_ty(args);
    let rem = xav_air_after_ty(args);
    let nrem = xav_list_len(rem);
    let sname = xav_air_ty_name(xav_air_tc_slot_name(xav_air_nth_opnd(rem, 0)));
    let row = xav_air_tc_slot_row(sname, xav_air_tc_slot_rows());
    let load_p = (op == "l.tc.load");
    let d0 = (if pairp(dsts) { tail(head(dsts)) } else { None });
    if ((!mty.is_none()) && (!al_truthy(&(xav_air_valid_ty_p(mty))))) {
        concat(op, " has an invalid (type ", mty, ")")
    } else if row.is_none() {
        concat("Unknown or invalid TC slot in ", op)
    } else if ((!(al_truthy(&(nth(3, row))))) &&
        (!(al_truthy(&(load_p)) &&
            (sname == "sandbox") &&
            (nrem == 1) &&
            pairp(dsts) &&
            tail(dsts).is_none() &&
            (d0 == "i64")))) {
        concat(op, " on privileged TC slot requires privileged module: ", sname)
    } else if al_truthy(&(load_p)) {
        if (!(pairp(dsts) && tail(dsts).is_none())) {
            "l.tc.load must have 1 destination"
        } else if ((!mty.is_none()) && (!(d0 == mty))) {
            "l.tc.load destination type mismatches (type T)"
        } else if (d0 == "ptr") {
            "l.tc.load cannot define a ptr destination (a raw ptr never crosses the TC block)"
        } else if (al_truthy(&(nth(1, row))) && (!(d0 == "val"))) {
            concat("GC-scanned TC slot ", sname, " requires a val destination")
        } else if (nrem == 1) {
            None
        } else if (nrem == 2) {
            xav_air_tc_idx_err(nth(1, rem), op, sname, nth(2, row), val_ty)
        } else {
            "Malformed l.tc.load operands"
        }
    } else if (!dsts.is_none()) {
        "l.tc.store cannot have destinations"
    } else if (nrem == 2) {
        xav_air_tc_store_val_err(nth(1, rem), mty, nth(1, row), sname, val_ty)
    } else if (nrem == 3) {
        al_or(
            xav_air_tc_idx_err(nth(1, rem), op, sname, nth(2, row), val_ty),
            || xav_air_tc_store_val_err(nth(2, rem), mty, nth(1, row), sname, val_ty)
        )
    } else {
        "Malformed l.tc.store operands"
    }
}

/// Typing of the AIR-L conversion ops l.zext/l.sext/l.trunc and l.bitcast (xa-air-v-check-inst-typing): integer
/// widening and narrowing stays among raw integers (b1 may be zero-extended), and l.bitcast reinterprets only between
/// equal-width i8..i64/f32/f64 types, never a val, ptr, b1 or vector.
pub fn xav_air_conv_typing_err(dsts: XaiStrPairList, op: String, args: Val, val_ty: XaiStrStrMap) -> Option<String> {
    let mty = xav_air_lead_ty(args);
    let d0 = (if pairp(dsts) { tail(head(dsts)) } else { None });
    let sty = xav_air_opnd_ty(xav_air_nth_opnd(xav_air_after_ty(args), 0), val_ty);
    if (!(pairp(dsts) && tail(dsts).is_none())) {
        concat(op, " requires exactly 1 destination")
    } else if ((!mty.is_none()) && (!(d0 == mty))) {
        concat(op, " destination type mismatches (type ", mty, ")")
    } else if (op == "l.bitcast") {
        if ((xav_air_bitcast_bytes(d0) > 0) && (xav_air_bitcast_bytes(d0) == xav_air_bitcast_bytes(sty))) {
            None
        } else {
            concat("Illegal l.bitcast between ", xav_air_ty_name(sty), " and ", xav_air_ty_name(d0))
        }
    } else if (!al_truthy(&(xav_air_raw_int_ty_p(d0)))) {
        concat(op, " must produce exactly 1 raw-int destination")
    } else if (al_truthy(&(xav_air_raw_int_ty_p(sty))) || ((op == "l.zext") && (sty == "b1"))) {
        None
    } else {
        concat(op, " invalid source type ", xav_air_ty_name(sty))
    }
}

/// Typing of the AIR-L float, select, pointer and system ops (xa-air-v-check-inst-typing), plus fixed raw
/// destinations for l.cycles and l.cpu.has, which the compiler leaves unchecked.
pub fn xav_air_l_misc_typing_err(dsts: XaiStrPairList, op: String, args: Val, val_ty: XaiStrStrMap) -> Option<String> {
    let d0 = (if pairp(dsts) { tail(head(dsts)) } else { None });
    let a0 = xav_air_nth_opnd(args, 0);
    let a1 = xav_air_nth_opnd(args, 1);
    let a2 = xav_air_nth_opnd(args, 2);
    if (op == "l.select") {
        if (!(pairp(dsts) && tail(dsts).is_none())) {
            "l.select requires exactly 1 destination"
        } else if (!(xav_air_opnd_ty(a0, val_ty) == "b1")) {
            "l.select condition must be b1"
        } else if ((xav_air_opnd_ty(a1, val_ty) == d0) && (xav_air_opnd_ty(a2, val_ty) == d0)) {
            None
        } else {
            "l.select arm types must match its destination type"
        }
    } else if (op == "l.fcmp") {
        let has_p = xav_air_sym_opnd_p(a0);
        let rem = (if al_truthy(&(has_p)) { tail(args) } else { args });
        let p0 = (if al_truthy(&(has_p)) { string_downcase((nth(1, a0)).to_string()) } else { "eq" });
        let pok = (
            (p0 == "eq") ||
            (
                (p0 == "ne") ||
                (
                    (p0 == "lt") ||
                    (
                        (p0 == "le") ||
                        (
                            (p0 == "gt") ||
                            (
                                (p0 == "ge") ||
                                (
                                    (p0 == "oeq") ||
                                    (
                                        (p0 == "one") ||
                                        (
                                            (p0 == "olt") ||
                                            (
                                                (p0 == "ole") ||
                                                (
                                                    (p0 == "ogt") ||
                                                    (
                                                        (p0 == "oge") ||
                                                        (
                                                            (p0 == "ueq") ||
                                                            (
                                                                (p0 == "une") ||
                                                                (
                                                                    (p0 == "ult") ||
                                                                    (
                                                                        (p0 == "ule") ||
                                                                        (
                                                                            (p0 == "ugt") ||
                                                                            (
                                                                                (p0 == "uge") ||
                                                                                (
                                                                                    (p0 == "ord") ||
                                                                                    (
                                                                                        (p0 == "uno") ||
                                                                                        (
                                                                                            (p0 == "==") ||
                                                                                            ((p0 == "!=") || ((p0 == "<") || ((p0 == "<=") || ((p0 == ">") || (p0 == ">=")))))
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
        let t0 = xav_air_opnd_ty(xav_air_nth_opnd(rem, 0), val_ty);
        let t1 = xav_air_opnd_ty(xav_air_nth_opnd(rem, 1), val_ty);
        al_or(
            (if al_truthy(&(pok)) { None } else { concat("l.fcmp unknown predicate: ", p0) }),
            || al_or(
                xav_air_dst1_err(dsts, "b1", op),
                || if (al_truthy(&(xav_air_ty_in_p(t0, "float"))) && (t0 == t1)) {
                    None
                } else {
                    "l.fcmp expects matching float operands"
                }
            )
        )
    } else if ((op == "l.fadd") ||
        (op == "l.fsub") ||
        (op == "l.fmul") ||
        (op == "l.fdiv") ||
        (op == "l.fsqrt") ||
        (op == "l.fma") ||
        (op == "l.fmsub")) {
        al_or(xav_air_dst1_err(dsts, "float", op), || xav_air_opnds_in_err(args, d0, val_ty, op, 0))
    } else if ((op == "l.fmin") ||
        (op == "l.fmax") ||
        (op == "l.ffloor") ||
        (op == "l.fceil") ||
        (op == "l.ftrunc")) {
        al_or(xav_air_dst1_err(dsts, "f64", op), || xav_air_opnds_in_err(args, "f64", val_ty, op, 0))
    } else if (op == "l.cvt.i64.f64") {
        al_or(xav_air_dst1_err(dsts, "i64", op), || xav_air_opnds_in_err(args, "f64", val_ty, op, 0))
    } else if (op == "l.cvt.f64.i64") {
        al_or(xav_air_dst1_err(dsts, "f64", op), || xav_air_opnds_in_err(args, "i64", val_ty, op, 0))
    } else if (op == "l.cvt.f32.f64") {
        al_or(xav_air_dst1_err(dsts, "f32", op), || xav_air_opnds_in_err(args, "f64", val_ty, op, 0))
    } else if (op == "l.cvt.f64.f32") {
        al_or(xav_air_dst1_err(dsts, "f64", op), || xav_air_opnds_in_err(args, "f32", val_ty, op, 0))
    } else if (op == "l.val.bits") {
        al_or(
            xav_air_dst1_err(dsts, "i64", op),
            || xav_air_opnd_in_err(a0, "val", val_ty, "l.val.bits operand")
        )
    } else if (op == "l.fix.word") {
        al_or(
            xav_air_dst1_err(dsts, "val", op),
            || xav_air_opnd_in_err(a0, "i64", val_ty, "l.fix.word operand")
        )
    } else if (op == "l.addr") {
        al_or(
            xav_air_dst1_err(dsts, "ptr", op),
            || xav_air_opnd_in_err(a0, "val", val_ty, "l.addr operand")
        )
    } else if (op == "l.i64.to.ptr") {
        al_or(
            xav_air_dst1_err(dsts, "ptr", op),
            || xav_air_opnd_in_err(a0, "i64", val_ty, "l.i64.to.ptr operand")
        )
    } else if (op == "l.ptr.to.i64") {
        al_or(
            xav_air_dst1_err(dsts, "i64", op),
            || xav_air_opnd_in_err(a0, "ptr", val_ty, "l.ptr.to.i64 operand")
        )
    } else if (op == "l.ptr.add") {
        al_or(
            xav_air_dst1_err(dsts, "ptr", op),
            || al_or(
                xav_air_opnd_in_err(a0, "ptr", val_ty, "l.ptr.add base"),
                || xav_air_opnd_in_err(a1, "i64", val_ty, "l.ptr.add offset")
            )
        )
    } else if (op == "l.alloca") {
        al_or(
            xav_air_dst1_err(dsts, "ptr", op),
            || if (al_truthy(&(xav_air_int_imm_p(a0))) && (nth(1, a0) >= 1) && (nth(1, a0) <= 65536)) {
                None
            } else {
                "l.alloca size must be (i N) in 1..65536"
            }
        )
    } else if (op == "l.sym.addr") {
        al_or(
            xav_air_dst1_err(dsts, "i64", op),
            || (if al_truthy(&(xav_air_sym_opnd_p(a0))) { None } else { "l.sym.addr expects a (sym NAME)" })
        )
    } else if ((op == "l.alloc") || (op == "l.alloc.fill")) {
        al_or(
            xav_air_dst1_err(dsts, "ptr", op),
            || al_or(
                xav_air_opnd_in_err(a0, "i64", val_ty, concat(op, " size")),
                || al_or(
                    xav_air_opnd_in_err(a1, "i64", val_ty, concat(op, " header")),
                    || if ((op == "l.alloc.fill") &&
                            (!(al_truthy(&(xav_air_ty_in_p(xav_air_opnd_ty(a2, val_ty), "scalar"))) ||
                                (xav_air_opnd_ty(a2, val_ty) == "val") ||
                                (xav_air_opnd_ty(a2, val_ty) == "b1")))) {
                        "l.alloc.fill fill operand must be a non-ptr scalar or val"
                    } else {
                        None
                    }
                )
            )
        )
    } else if (op == "l.tag") {
        al_or(
            xav_air_dst1_err(dsts, "val", op),
            || al_or(
                xav_air_opnd_in_err(a0, "ptr", val_ty, "l.tag operand"),
                || if (al_truthy(&(xav_air_int_imm_p(a1))) && (nth(1, a1) >= 1) && (nth(1, a1) <= 6)) {
                    None
                } else {
                    "l.tag tag must be an (i N) in 1..6"
                }
            )
        )
    } else if (op == "l.clo.self") {
        xav_air_dst1_err(dsts, "val", op)
    } else if (op == "l.cycles") {
        xav_air_dst1_err(dsts, "i64", op)
    } else if (op == "l.cpu.has") {
        al_or(
            xav_air_dst1_err(dsts, "b1-or-raw-int", op),
            || (if al_truthy(&(xav_air_sym_opnd_p(a0))) { None } else { "l.cpu.has expects a (sym FEATURE)" })
        )
    } else if (op == "l.sys") {
        al_or(
            xav_air_dst1_err(dsts, "i64", op),
            || al_or(
                if al_truthy(&(xav_air_sym_opnd_p(a0))) {
                    None
                } else {
                    "l.sys operand 0 must be a (sym SYSCALL)"
                },
                || xav_air_opnds_in_err(tail(args), "i64-or-ptr", val_ty, op, 1)
            )
        )
    } else if (op == "l.memcpy") {
        al_or(
            xav_air_no_dst_err(dsts, op),
            || al_or(
                xav_air_opnd_in_err(a0, "ptr", val_ty, "l.memcpy destination"),
                || al_or(
                    xav_air_opnd_in_err(a1, "ptr", val_ty, "l.memcpy source"),
                    || xav_air_opnd_in_err(a2, "i64", val_ty, "l.memcpy size")
                )
            )
        )
    } else if (op == "l.memset") {
        al_or(
            xav_air_no_dst_err(dsts, op),
            || al_or(
                xav_air_opnd_in_err(a0, "ptr", val_ty, "l.memset destination"),
                || al_or(
                    xav_air_opnd_in_err(a1, "i64-or-i8", val_ty, "l.memset byte"),
                    || xav_air_opnd_in_err(a2, "i64", val_ty, "l.memset size")
                )
            )
        )
    } else if ((op == "l.fence") || (op == "l.spin-hint")) {
        xav_air_no_dst_err(dsts, op)
    } else {
        None
    }
}

/// Typing of the AIR-L integer ops (xa-air-v-check-inst-typing): raw-integer ALU ops, (i64 b1) overflow and carry ops
/// on i64 operands, and b1 integer/pointer comparisons; the remaining AIR-L ops dispatch to the conversion and misc
/// rules.
pub fn xav_air_l_typing_err(dsts: XaiStrPairList, op: String, args: Val, val_ty: XaiStrStrMap) -> Option<String> {
    if al_truthy(&(xav_air_raw_int_op_p(op))) {
        al_or(
            xav_air_dst1_err(dsts, "raw-int", op),
            || xav_air_opnds_in_err(args, "raw-int", val_ty, op, 0)
        )
    } else if al_truthy(&(xav_air_ovf_op_p(op))) {
        if (pairp(dsts) &&
            pairp(tail(dsts)) &&
            tail(tail(dsts)).is_none() &&
            (tail(head(dsts)) == "i64") &&
            (tail(nth(1, dsts)) == "b1")) {
            xav_air_opnds_in_err(args, "i64", val_ty, op, 0)
        } else {
            concat(op, " must have destinations (i64 b1)")
        }
    } else if al_truthy(&(xav_air_int_cmp_op_p(op))) {
        al_or(
            xav_air_dst1_err(dsts, "b1", op),
            || xav_air_opnds_in_err(args, "int-or-ptr", val_ty, op, 0)
        )
    } else if ((op == "l.zext") || (op == "l.sext") || (op == "l.trunc") || (op == "l.bitcast")) {
        xav_air_conv_typing_err(dsts, op, args, val_ty)
    } else {
        xav_air_l_misc_typing_err(dsts, op, args, val_ty)
    }
}

/// Typing of AIR-H ops (xa-air-v-check-inst-typing): val operands and destinations for the generic value ops, b1 for
/// predicates, the f64 box/unbox pair, refine preserving its input type, val/i64 indices, arena exits passing vals
/// through both operands and destinations, typed struct construction/field access, val h.case dispatch, a (blk HANDLER)
/// catch entry, a val result for h.clo.new, and no result for the void catch, arena-entry and fuel ops.
pub fn xav_air_h_typing_err(dsts: XaiStrPairList, op: String, args: Val, val_ty: XaiStrStrMap) -> Option<String> {
    let d0 = (if pairp(dsts) { tail(head(dsts)) } else { None });
    if (op == "h.refine") {
        if (pairp(dsts) &&
            tail(dsts).is_none() &&
            stringp(d0) &&
            (d0 == xav_air_opnd_ty(xav_air_nth_opnd(args, 0), val_ty))) {
            None
        } else {
            "h.refine destination type must match its input type"
        }
    } else if (op == "h.f64.unbox") {
        al_or(xav_air_dst1_err(dsts, "f64", op), || xav_air_opnds_in_err(args, "val", val_ty, op, 0))
    } else if (op == "h.f64.box") {
        al_or(xav_air_dst1_err(dsts, "val", op), || xav_air_opnds_in_err(args, "f64", val_ty, op, 0))
    } else if al_truthy(&(xav_air_h_pred_op_p(op))) {
        al_or(
            xav_air_dst1_err(dsts, "b1", op),
            || xav_air_opnds_in_err(if ((op == "h.is") && al_truthy(&(xav_air_kind_opnd_p(head(args))))) {
                tail(args)
            } else {
                args
            }, "val", val_ty, op, 0)
        )
    } else if (op == "h.const") {
        xav_air_dst1_err(dsts, "val", op)
    } else if al_truthy(&(xav_air_h_val_op_p(op))) {
        al_or(
            xav_air_dst1_err(dsts, "val", op),
            || xav_air_opnds_in_err(if ((op == "h.check") && al_truthy(&(xav_air_kind_opnd_p(head(args))))) {
                tail(args)
            } else {
                args
            }, "val", val_ty, op, 0)
        )
    } else if ((op == "h.vec.ref") ||
        (op == "h.vec.set") ||
        (op == "h.vec.set.reuse") ||
        (op == "h.str.byte")) {
        al_or(
            xav_air_dst1_err(dsts, "val", op),
            || al_or(
                xav_air_opnd_in_err(xav_air_nth_opnd(args, 0), "val", val_ty, concat(op, " operand 0")),
                || al_or(
                    xav_air_opnd_in_err(xav_air_nth_opnd(args, 1), "val-or-i64", val_ty, concat(op, " index")),
                    || if ((op == "h.vec.set") || (op == "h.vec.set.reuse")) {
                        xav_air_opnd_in_err(xav_air_nth_opnd(args, 2), "val", val_ty, concat(op, " element"))
                    } else {
                        None
                    }
                )
            )
        )
    } else if (op == "h.arena.exit") {
        if (xav_list_len(dsts) == xav_list_len(args)) {
            al_or(xav_air_dsts_in_err(dsts, "val", op), || xav_air_opnds_in_err(args, "val", val_ty, op, 0))
        } else {
            "h.arena.exit destination count must equal its operand count"
        }
    } else if (op == "h.clo.new") {
        xav_air_dst1_err(dsts, "val", op)
    } else if (op == "h.struct.new") {
        let k = (if pairp(args) { xav_air_struct_kind(head(args), val_ty) } else { None });
        let rem = (if k.is_none() { args } else { tail(args) });
        let fcls = (if (k == "raw-i64-struct") { "i64" } else { (if (k == "raw-f64-struct") { "f64" } else { "val" }) });
        al_or(
            xav_air_dst1_err(dsts, "val", op),
            || xav_air_opnds_in_err(rem, fcls, val_ty, op, (if k.is_none() { 0 } else { 1 }))
        )
    } else if (op == "h.struct.get") {
        let nargs = xav_list_len(args);
        let k = (if (nargs == 3) { xav_air_struct_kind(head(args), val_ty) } else { None });
        let rem = (if (nargs == 3) { tail(args) } else { args });
        let dcls = (if (k == "raw-i64-struct") { "i64" } else { (if (k == "raw-f64-struct") { "f64" } else { "val" }) });
        if ((nargs == 3) && k.is_none()) {
            "h.struct.get 3-operand form requires a valid struct kind"
        } else {
            al_or(
                xav_air_dst1_err(dsts, dcls, op),
                || al_or(
                    xav_air_opnd_in_err(xav_air_nth_opnd(rem, 0), "val", val_ty, "h.struct.get struct"),
                    || xav_air_opnd_in_err(xav_air_nth_opnd(rem, 1), "val-or-i64", val_ty, "h.struct.get index")
                )
            )
        }
    } else if (op == "h.case") {
        al_or(
            xav_air_dsts_in_err(dsts, "val", op),
            || xav_air_opnd_in_err(xav_air_nth_opnd(args, 0), "val", val_ty, "h.case scrutinee")
        )
    } else if (op == "h.catch.enter") {
        al_or(
            xav_air_no_dst_err(dsts, op),
            || if (pairp(args) &&
                    tail(args).is_none() &&
                    pairp(head(args)) &&
                    (xav_air_id(head(head(args))) == "blk")) {
                None
            } else {
                "h.catch.enter requires exactly 1 (blk HANDLER) argument"
            }
        )
    } else if ((op == "h.catch.exit") || (op == "h.arena.enter") || (op == "h.fuel")) {
        xav_air_no_dst_err(dsts, op)
    } else {
        None
    }
}

/// Check the mixed-shape signed dot and binary16 forms without relying on a compiler-side type check.
// local
fn xav_air_fpx_typing_err(dsts: XaiStrPairList, op: String, args: Val, val_ty: XaiStrStrMap) -> Option<String> {
    let a = xav_air_nth_opnd(args, 0);
    let b = xav_air_nth_opnd(args, 1);
    let ty = xav_air_opnd_ty(b, val_ty);
    if (op == "l.f16.widen") {
        al_or(xav_air_dst1_err(dsts, "f32", op), || xav_air_opnd_in_err(a, "i64", val_ty, op))
    } else if (op == "l.f16.narrow") {
        al_or(xav_air_dst1_err(dsts, "i64", op), || xav_air_opnd_in_err(a, "f32", val_ty, op))
    } else if (op == "v.f16.widen") {
        al_or(
            xav_air_dst1_err(dsts, "vec:f32:4", op),
            || al_or(
                xav_air_opnd_in_err(a, "vec:i16:8", val_ty, op),
                || if (al_truthy(&(xav_air_int_imm_p(b))) &&
                        (xav_list_len(b) == 2) &&
                        ((nth(1, b) == 0) || (nth(1, b) == 1))) {
                    None
                } else {
                    "v.f16.widen requires an (i 0) or (i 1) half selector"
                }
            )
        )
    } else if (op == "v.f16.narrow") {
        al_or(
            xav_air_dst1_err(dsts, "vec:i16:8", op),
            || xav_air_opnds_in_err(args, "vec:f32:4", val_ty, op, 0)
        )
    } else {
        al_or(
            xav_air_dst1_err(dsts, "vec:i32:4", op),
            || al_or(
                xav_air_opnd_in_err(a, "vec:i32:4", val_ty, op),
                || if (((ty == "vec:i16:8") || (ty == "vec:i8:16")) &&
                        (ty == xav_air_opnd_ty(xav_air_nth_opnd(args, 2), val_ty))) {
                    None
                } else {
                    "v.sdot requires matching i8x16 or i16x8 operands"
                }
            )
        )
    }
}

/// Typing of the SIMD ops: vector operands and destinations, scalar lanes in and out, and an i64 movemask.
pub fn xav_air_v_typing_err(dsts: XaiStrPairList, op: String, args: Val, val_ty: XaiStrStrMap) -> Option<String> {
    let mty = xav_air_lead_ty(args);
    let rem = xav_air_after_ty(args);
    let d0 = (if pairp(dsts) { tail(head(dsts)) } else { None });
    if ((op == "v.add") ||
        (op == "v.sub") ||
        (op == "v.mul") ||
        (op == "v.min") ||
        (op == "v.max") ||
        (op == "v.fma") ||
        (op == "v.cmpeq") ||
        (op == "v.cmpgt") ||
        (op == "v.or") ||
        (op == "v.and") ||
        (op == "v.xor") ||
        (op == "v.div") ||
        (op == "v.sqrt")) {
        al_or(xav_air_dst1_err(dsts, "vec", op), || xav_air_opnds_in_err(args, "vec", val_ty, op, 0))
    } else if (op == "v.broadcast") {
        al_or(
            xav_air_dst1_err(dsts, "vec", op),
            || xav_air_opnd_in_err(xav_air_nth_opnd(rem, 0), "scalar", val_ty, "v.broadcast lane")
        )
    } else if ((op == "v.pack") || (op == "v.packh")) {
        let t0 = xav_air_opnd_ty(xav_air_nth_opnd(rem, 0), val_ty);
        let t1 = xav_air_opnd_ty(xav_air_nth_opnd(rem, 1), val_ty);
        if (!(stringp(mty) && ((mty == "vec:f64:2") || ((op == "v.pack") && (mty == "vec:f64:4"))))) {
            concat(op, " needs a leading (type (vec f64 2|4))")
        } else if (!(pairp(dsts) && tail(dsts).is_none() && (d0 == mty))) {
            concat(op, " needs one destination matching its (type T)")
        } else if ((op == "v.packh") || (mty == "vec:f64:4")) {
            if ((t0 == "vec:f64:2") && (t1 == "vec:f64:2")) {
                None
            } else {
                concat(op, " requires two (vec f64 2) operands")
            }
        } else {
            if (((t0 == "f64") && (t1 == "f64")) || ((t0 == "vec:f64:2") && (t1 == "vec:f64:2"))) {
                None
            } else {
                "v.pack (vec f64 2) requires two f64 or two (vec f64 2) operands"
            }
        }
    } else if (op == "v.widen") {
        al_or(
            xav_air_dst1_err(dsts, "vec", op),
            || xav_air_opnd_in_err(xav_air_nth_opnd(rem, 0), "vec", val_ty, "v.widen operand")
        )
    } else if (op == "v.movemask") {
        al_or(
            xav_air_dst1_err(dsts, "i64", op),
            || xav_air_opnd_in_err(xav_air_nth_opnd(rem, 0), "vec", val_ty, "v.movemask operand")
        )
    } else if (op == "v.extract") {
        if (!(stringp(mty) &&
            (al_truthy(&(xav_air_vec_ty_p(mty))) || al_truthy(&(xav_air_ty_in_p(mty, "scalar")))))) {
            "v.extract needs a leading lane or vector (type T)"
        } else if (!(pairp(dsts) && tail(dsts).is_none() && (d0 == mty))) {
            "v.extract needs one destination of its (type T)"
        } else if (!(al_truthy(&(xav_air_int_imm_p(xav_air_nth_opnd(rem, 1)))) &&
            (nth(1, xav_air_nth_opnd(rem, 1)) >= 0))) {
            "v.extract expects a vector and an immediate index"
        } else {
            xav_air_opnd_in_err(xav_air_nth_opnd(rem, 0), "vec", val_ty, "v.extract operand")
        }
    } else if (op == "v.reduce") {
        let r1 = (if al_truthy(&(xav_air_sym_opnd_p(head(args)))) { tail(args) } else { args });
        let r2 = xav_air_after_ty(r1);
        al_or(
            xav_air_dst1_err(dsts, "scalar", op),
            || xav_air_opnd_in_err(xav_air_nth_opnd(r2, 0), "vec", val_ty, "v.reduce operand")
        )
    } else if (op == "v.zeroupper") {
        if (dsts.is_none() && args.is_none()) {
            None
        } else {
            "v.zeroupper takes no operands and no destinations"
        }
    } else {
        None
    }
}

/// Check a list of operands against expected types for a call, edge or return, also requiring equal counts (a
/// `var-results` return may stop early, as in xa-air-v-check-ret-types).
pub fn xav_air_opnds_match_err(xs: Val, tys: XaiStrList, val_ty: XaiStrStrMap, what: String, i: i64, short_ok: bool) -> Option<String> {
    if (xs.is_none() && (al_truthy(&(short_ok)) || tys.is_none())) {
        None
    } else if (xs.is_none() || tys.is_none()) {
        concat(what, " operand count mismatch")
    } else {
        al_or(
            xav_air_opnd_in_err(head(xs), head(tys), val_ty, concat(what, " operand ", i.to_string())),
            || xav_air_opnds_match_err(tail(xs), tail(tys), val_ty, what, al_wrap((i + 1)), short_ok)
        )
    }
}

/// Check call destinations against a callee's declared result types (count and order).
pub fn xav_air_dsts_match_err(dsts: XaiStrPairList, tys: XaiStrList, what: String) -> Option<String> {
    if (dsts.is_none() && tys.is_none()) {
        None
    } else if (dsts.is_none() || tys.is_none()) {
        concat(what, " result count mismatch")
    } else if (!(tail(head(dsts)) == head(tys))) {
        concat(what, " result '", head(head(dsts)), "' must have type ", head(tys), " (got ", tail(head(dsts)), ")")
    } else {
        xav_air_dsts_match_err(tail(dsts), tail(tys), what)
    }
}

/// The callee name of a call or tail call whose first operand is (sym F) or a string, or nil.
pub fn xav_air_callee_name(args: Val) -> Option<String> {
    let c0 = xav_air_nth_opnd(args, 0);
    if stringp(c0) {
        c0
    } else if al_truthy(&(xav_air_sym_opnd_p(c0))) {
        xav_air_id(nth(1, c0))
    } else {
        None
    }
}

/// Resolve the module signature `(param-types . result-types)` of a direct call or tail call callee, or nil.
pub fn xav_air_direct_sig(op: Val, args: Val, sigm: HashMap<String, Val>) -> Val {
    if ((op == "call") || (op == "call.u") || (op == "tailcall") || (op == "tailcall.u")) {
        let cn = xav_air_callee_name(args);
        if cn.is_none() {
            None
        } else {
            al_map_get_or(sigm, cn, None)
        }
    } else {
        None
    }
}

/// Tests whether every type of a type list is val.
pub fn xav_air_all_val_tys_p(tys: XaiStrList) -> bool {
    if tys.is_none() {
        true
    } else if (head(tys) == "val") {
        xav_air_all_val_tys_p(tail(tys))
    } else {
        None
    }
}

/// Check call.ext C arguments from index `i`: raw i64, ptr, f64 or f32 only (never a val), and no f32 at or past
/// `nfixed` when `nfixed` > 0 (variadic arguments are promoted), as xa-air-v-check-ext-args.
pub fn xav_air_ext_args_err(xs: Val, i: i64, nfixed: i64, op: String, val_ty: XaiStrStrMap) -> Option<String> {
    if (!pairp(xs)) {
        None
    } else {
        let ty = xav_air_opnd_ty(head(xs), val_ty);
        if (!((ty == "i64") || (ty == "ptr") || (ty == "f64") || (ty == "f32"))) {
            concat(op, " C argument ", i.to_string(), " must be raw i64/ptr/f64/f32 (got ", xav_air_ty_name(ty), ")")
        } else if ((nfixed > 0) && (i >= nfixed) && (ty == "f32")) {
            concat(op, " variadic C argument ", i.to_string(), " must be promoted to i64/ptr/f64 (got f32)")
        } else {
            xav_air_ext_args_err(tail(xs), al_wrap((i + 1)), nfixed, op, val_ty)
        }
    }
}

/// Typing of call.ext / call.ext.raw after the `(sym C_NAME) (i nfixed)` metadata the parser checks
/// (xa-air-v-check-ext-call): raw C arguments and at most one raw i64, f64 or f32 result. Unlike the compiler, no ptr
/// result: a C return value is unchecked, so a ptr (and through l.tag a val) minted from it would forge provenance.
pub fn xav_air_ext_call_typing_err(dsts: XaiStrPairList, op: String, args: Val, val_ty: XaiStrStrMap) -> Option<String> {
    let nf = xav_air_nth_opnd(args, 1);
    let nfixed = (if al_truthy(&(xav_air_int_imm_p(nf))) { nth(1, nf) } else { 0 });
    let d0 = (if pairp(dsts) { tail(head(dsts)) } else { None });
    if (pairp(dsts) && pairp(tail(dsts))) {
        concat(op, " supports at most 1 return value")
    } else if (d0 == "ptr") {
        concat(op, " cannot define a ptr destination (a C result is unchecked)")
    } else if (pairp(dsts) && (!((d0 == "i64") || (d0 == "f64") || (d0 == "f32")))) {
        concat(op, " return must be raw i64/f64/f32 (got ", xav_air_ty_name(d0), ")")
    } else {
        xav_air_ext_args_err((if (pairp(args) && pairp(tail(args))) { tail(tail(args)) } else { None }), 0, nfixed, op, val_ty)
    }
}

/// Typing of calls: a direct call must name a module function and match its signature (xa-air-v-check-call-sig-*),
/// closure calls (call.clo and h.mv.call) take val callee/arguments and define only val destinations, C calls follow
/// xav-air-ext-call-typing-err, and no call.rt whose result types are unchecked may define a raw ptr.
pub fn xav_air_call_typing_err(dsts: XaiStrPairList, op: String, args: Val, val_ty: XaiStrStrMap, sigm: HashMap<String, Val>) -> Option<String> {
    if ((op == "call.ext") || (op == "call.ext.raw")) {
        xav_air_ext_call_typing_err(dsts, op, args, val_ty)
    } else if ((op == "call") || (op == "call.u")) {
        let sig = xav_air_direct_sig(op, args, sigm);
        if sig.is_none() {
            concat(op, " target must be a function of this module (got ", xav_air_ty_name(xav_air_callee_name(args)), ")")
        } else {
            al_or(
                xav_air_opnds_match_err(tail(args), head(sig), val_ty, concat(op, " argument"), 0, None),
                || xav_air_dsts_match_err(dsts, tail(sig), op)
            )
        }
    } else if ((op == "call.clo") || (op == "h.mv.call")) {
        al_or(xav_air_dsts_in_err(dsts, "val", op), || xav_air_opnds_in_err(args, "val", val_ty, op, 0))
    } else if al_truthy(&(xav_air_has_ptr_dst_p(dsts))) {
        concat(op, " cannot define a ptr destination (its result types are unchecked)")
    } else {
        None
    }
}

/// The ptr provenance and closure rules for h.clo.new: the target must be a module function whose parameters and
/// results are all val or (with zero captures) a known static builtin closure (matching xa-be-x64-clo-lbl), and
/// every captured env operand must be a val so no raw word or ptr enters the GC-scanned closure env.
pub fn xav_air_clo_new_err(args: Val, val_ty: XaiStrStrMap, sigm: HashMap<String, Val>, bclos: XaiStrSet) -> Option<String> {
    let cn = xav_air_callee_name(args);
    let caps = (if pairp(args) { tail(args) } else { None });
    let sig = (if cn.is_none() { None } else { al_map_get_or(sigm, cn, None) });
    if cn.is_none() {
        "h.clo.new target must be a (sym FN)"
    } else if al_truthy(&(xav_air_bi_alias_p(cn))) {
        if (caps.is_none() &&
            bclos.contains_key((&cn[7..cn.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))) {
            None
        } else {
            concat("h.clo.new target must be a module function or 0-capture builtin closure (got ", cn, ")")
        }
    } else if (!sig.is_none()) {
        if (al_truthy(&(xav_air_all_val_tys_p(head(sig)))) &&
            al_truthy(&(xav_air_all_val_tys_p(tail(sig))))) {
            xav_air_opnds_in_err(caps, "val", val_ty, "h.clo.new", 1)
        } else {
            concat("h.clo.new target ", cn, " must have an all-val signature (closure calls are untyped)")
        }
    } else if (caps.is_none() && bclos.contains_key(cn)) {
        None
    } else {
        concat("h.clo.new target must be a module function or 0-capture builtin closure (got ", cn, ")")
    }
}

/// Per-op typing dispatch (memory/atomic, TC, call, SIMD, AIR-H, AIR-L), or nil for ops with no typing rule.
pub fn xav_air_op_typing_err(dsts: XaiStrPairList, op: String, args: Val, val_ty: XaiStrStrMap, sigm: HashMap<String, Val>, bclos: XaiStrSet) -> Option<String> {
    if al_truthy(&(xav_air_mem_base_op_p(op))) {
        xav_air_mem_typing_err(dsts, op, args, val_ty)
    } else if ((op == "l.tc.load") || (op == "l.tc.store")) {
        xav_air_tc_typing_err(dsts, op, args, val_ty)
    } else if al_truthy(&(xav_air_is_any_call_p(op))) {
        xav_air_call_typing_err(dsts, op, args, val_ty, sigm)
    } else if (op == "h.clo.new") {
        al_or(
            xav_air_h_typing_err(dsts, op, args, val_ty),
            || xav_air_clo_new_err(args, val_ty, sigm, bclos)
        )
    } else if ((op == "v.sdot") ||
        (op == "v.f16.widen") ||
        (op == "v.f16.narrow") ||
        (op == "l.f16.widen") ||
        (op == "l.f16.narrow")) {
        xav_air_fpx_typing_err(dsts, op, args, val_ty)
    } else if al_truthy(&(xav_air_op_family_p(op, "v."))) {
        xav_air_v_typing_err(dsts, op, args, val_ty)
    } else if al_truthy(&(xav_air_op_family_p(op, "h."))) {
        xav_air_h_typing_err(dsts, op, args, val_ty)
    } else {
        xav_air_l_typing_err(dsts, op, args, val_ty)
    }
}

/// Whether operand position `i` of `op` may hold a raw ptr: a memory base, the l.tag, l.memcpy and l.memset pointer
/// operands, a comparison, a select arm, refine, an l.sys argument, or a call argument (typed by the callee signature,
/// or refused at the call's safepoint by Rule P1).
pub fn xav_air_ptr_opnd_pos_ok_p(op: String, args: Val, i: i64) -> bool {
    if al_truthy(&(xav_air_mem_base_op_p(op))) {
        (i == (if xav_air_lead_ty(args).is_none() { 0 } else { 1 }))
    } else if ((op == "l.tag") ||
        (op == "l.memset") ||
        (op == "h.refine") ||
        (op == "l.ptr.to.i64") ||
        (op == "l.ptr.add")) {
        (i == 0)
    } else if (op == "l.memcpy") {
        (i < 2)
    } else if al_truthy(&(xav_air_int_cmp_op_p(op))) {
        true
    } else if (op == "l.select") {
        (i > 0)
    } else if ((op == "l.sys") || al_truthy(&(xav_air_is_any_call_p(op)))) {
        (i > 0)
    } else {
        None
    }
}

/// Error for the first ptr-typed SSA operand of `xs` (numbered from `i`) at a position that cannot hold a raw ptr.
pub fn xav_air_ptr_opnds_err(op: String, args: Val, xs: Val, val_ty: XaiStrStrMap, i: i64) -> Option<String> {
    if (!pairp(xs)) {
        None
    } else if (al_truthy(&(xav_air_var_opnd_p(head(xs)))) &&
        (al_map_get_or(val_ty, head(xs).to_string(), None) == "ptr") &&
        (!(al_truthy(&(xav_air_ptr_opnd_pos_ok_p(op, args, i)))))) {
        concat(op, " operand ", i.to_string(), " cannot be a raw ptr ('", head(xs).to_string(), "' would escape Rule P1 tracking)")
    } else {
        xav_air_ptr_opnds_err(op, args, tail(xs), val_ty, al_wrap((i + 1)))
    }
}

/// Ops that may define a raw ptr destination: l.addr, l.alloc and l.alloc.fill (the privileged producers never
/// verify) and a select or refine of ptrs (each typed above). No call may: xav-air-fn-sig-err bars ptr results.
pub fn xav_air_ptr_dst_ok_p(op: String, ffi_i2p_p: bool, priv_p: bool) -> bool {
    if (op == "l.addr") {
        true
    } else {
        if (op == "l.alloc") {
            true
        } else {
            if (op == "l.alloc.fill") {
                true
            } else {
                if (op == "l.select") {
                    true
                } else {
                    if (op == "h.refine") {
                        true
                    } else {
                        if al_truthy(&(ffi_i2p_p)) {
                            ffi_i2p_p
                        } else {
                            if al_truthy(&(priv_p)) {
                                ((op == "l.alloca") || ((op == "l.i64.to.ptr") || (op == "l.ptr.add")))
                            } else {
                                None
                            }
                        }
                    }
                }
            }
        }
    }
}

/// True when clause list carries `(cap ffi)` / `(cap "ffi")` / `(attr cap "ffi")` (inline FFI ptr cast).
pub fn xav_air_clauses_ffi_cap_p(cls: Val) -> bool {
    if (!pairp(cls)) {
        None
    } else {
        let c = head(cls);
        let h = (if pairp(c) { xav_air_id(head(c)) } else { None });
        if ((h == "cap") && pairp(tail(c)) && (xav_air_id(nth(1, c)) == "ffi")) {
            true
        } else if ((h == "attr") &&
            pairp(tail(c)) &&
            pairp(tail(tail(c))) &&
            (xav_air_id(nth(1, c)) == "cap") &&
            (xav_air_id(nth(2, c)) == "ffi")) {
            true
        } else if ((h == "attrs") && pairp(tail(c)) && al_truthy(&(xav_air_clauses_ffi_cap_p(tail(c))))) {
            true
        } else {
            xav_air_clauses_ffi_cap_p(tail(cls))
        }
    }
}

/// True when function attrs carry `(caps ... ffi ...)` allowing inline `(cap ffi)` `l.i64.to.ptr`.
pub fn xav_air_fn_has_ffi_cap_p(attrs: Val) -> bool {
    if (!pairp(attrs)) {
        None
    } else {
        let a = head(attrs);
        let h = (if pairp(a) { xav_air_id(head(a)) } else { None });
        if ((h == "caps") && al_truthy(&(xav_air_list_has_id_p(tail(a), "ffi")))) {
            true
        } else {
            xav_air_fn_has_ffi_cap_p(tail(attrs))
        }
    }
}

/// Check one non-terminator instruction: a known non-terminator op of the right arity needing no privilege
/// (except `(cap ffi)` `l.i64.to.ptr` inside an `ffi`-capable fn, mirroring `src/xa_air_verify.aln`), no
/// (type ptr) operand, valid destination types, its per-op typing, and the raw ptr operand and destination rules;
/// `env` is (vec op-map sig-map val-ty block-param-types fn-results var-results-p builtin-clo-set fn-ffi-p).
pub fn xav_air_check_inst_types(ins: Val, env: Vec<Val>, pfx: String) -> Option<String> {
    let dsts = nth(0, ins);
    let op = nth(1, ins);
    let args = nth(2, ins);
    let cls = nth(3, ins);
    let val_ty = al_at(env, 2);
    let info = al_map_get_or(al_at(env, 0), op, None);
    let nargs = xav_list_len(args);
    let priv_p = (if (env.len() > 8) { al_at(env, 8) } else { None });
    let ffi_i2p_p = if (op == "l.i64.to.ptr") {
        (if al_truthy(&(al_at(env, 7))) { xav_air_clauses_ffi_cap_p(cls) } else { None })
    } else {
        None
    };
    let e = (if info.is_none() { concat("unknown AIR op '", op, "'") } else { (if al_truthy(&(xav_air_term_op_p(op))) { concat("terminator '", op, "' used as an instruction") } else { (if ((nargs < al_at(info, 0)) || ((al_at(info, 1) >= 0) && (nargs > al_at(info, 1)))) { concat("AIR op '", op, "' arity mismatch (got ", nargs.to_string(), " operands)") } else { (if (al_truthy(&(al_at(info, 2))) && (!al_truthy(&(ffi_i2p_p))) && (!al_truthy(&(priv_p)))) { concat("privileged AIR op '", op, "' requires a privileged module") } else { (if al_truthy(&(xav_air_has_ptr_type_arg_p(args))) { concat(op, " moves a raw ptr through memory or the TC block, which Rule P1 cannot track") } else { al_or(
        xav_air_dsts_valid_err(dsts, op),
        || al_or(
            if (pairp(cls) || (op == "l.fence")) {
                xav_air_fence_order_err(op, args, xav_air_order_clauses(cls, None))
            } else {
                None
            },
            || al_or(
                xav_air_op_typing_err(dsts, op, args, val_ty, al_at(env, 1), al_at(env, 6)),
                || al_or(
                    xav_air_ptr_opnds_err(op, args, args, val_ty, 0),
                    || if (al_truthy(&(xav_air_has_ptr_dst_p(dsts))) &&
                            (!(al_truthy(&(xav_air_ptr_dst_ok_p(op, ffi_i2p_p, priv_p)))))) {
                        concat(op, " cannot define a ptr destination")
                    } else {
                        None
                    }
                )
            )
        )
    ) }) }) }) }) });
    if e.is_none() {
        None
    } else {
        concat(pfx, e)
    }
}

/// Check the argument list of every CFG edge against the target block's parameter types. A handler edge is entered
/// after the unwind safepoint, so its target takes no raw ptr parameter, and it may omit its arguments only when every
/// target parameter is a val (the unwinder delivers vals, as xa-air-v-check-edge-args).
pub fn xav_air_edges_types_err(tgts: Vec<(String, Vec<Val>)>, b2p: HashMap<String, Val>, allow_omit: bool, val_ty: XaiStrStrMap, pfx: String) -> Option<String> {
    if tgts.is_none() {
        None
    } else {
        let tg = head(tgts);
        let ptys = al_map_get_or(b2p, head(tg), None);
        al_or(
            (if (al_truthy(&(allow_omit)) && al_truthy(&(xav_air_has_ty_p(ptys, "ptr")))) { concat(pfx, "handler block '", head(tg), "' cannot take a raw ptr parameter (it is entered after a safepoint)") } else { (if (al_truthy(&(allow_omit)) && tail(tg).is_none()) { if al_truthy(&(xav_air_all_val_tys_p(ptys))) {
                None
            } else {
                concat(pfx, "handler edge to '", head(tg), "' omits its arguments but the target has non-val parameters")
            } } else { xav_air_opnds_match_err(tail(tg), ptys, val_ty, concat(pfx, "edge to '", head(tg), "'"), 0, None) }) }),
            || xav_air_edges_types_err(tail(tgts), b2p, allow_omit, val_ty, pfx)
        )
    }
}

/// Tests whether a type list contains `ty`.
pub fn xav_air_has_ty_p(tys: XaiStrList, ty: String) -> bool {
    if tys.is_none() {
        None
    } else if (head(tys) == ty) {
        true
    } else {
        xav_air_has_ty_p(tail(tys), ty)
    }
}

/// Tests whether a tail-call `ret-guard` kind is one the runtime guards support (xa-air-v-ret-guard-kind-valid-p).
pub fn xav_air_ret_guard_kind_p(k: Val) -> bool {
    (
        stringp(k) &&
        (
            (k == "any") ||
            (
                (k == "fix") ||
                (
                    (k == "f64") ||
                    (
                        (k == "string") ||
                        (
                            (k == "symbol") ||
                            (
                                (k == "pair") ||
                                (
                                    (k == "list") ||
                                    (
                                        (k == "vec") ||
                                        (
                                            (k == "map") ||
                                            (
                                                (k == "closure") ||
                                                (
                                                    (k == "slice") ||
                                                    (
                                                        (k == "pid") ||
                                                        (
                                                            (k == "i64-vec") ||
                                                            (
                                                                (k == "f64-vec") ||
                                                                (
                                                                    (k == "f32-vec") ||
                                                                    (
                                                                        (k == "i32-vec") ||
                                                                        (
                                                                            (k == "u8-vec") ||
                                                                            (
                                                                                (k == "number") ||
                                                                                (
                                                                                    (k == "bigint") ||
                                                                                    (
                                                                                        (k == "future") ||
                                                                                        (
                                                                                            (k == "raw-f64-struct") ||
                                                                                            ((k == "raw-i64-struct") || ((k == "ext-bytes") || (k == "mut-bytes")))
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
}

/// The value of the first `(attr KEY V)` clause as `(found-p . V)`, with V nil when the key is absent.
pub fn xav_air_clause_attr(cls: Val, key: String) -> (bool, Val) {
    if (!pairp(cls)) {
        cons(None, None)
    } else if al_truthy(&({
        let c = head(cls);
        (
            pairp(c) &&
            ((xav_air_id(head(c)) == "attr") && (pairp(tail(c)) && (xav_air_id(nth(1, c)) == key)))
        )
    })) {
        cons(true, (if pairp(tail(tail(head(cls)))) { nth(2, head(cls)) } else { None }))
    } else {
        xav_air_clause_attr(tail(cls), key)
    }
}

/// Collect explicit order clauses, preserving missing values so malformed input cannot hide duplicates.
// local
fn xav_air_order_clauses(cls: Val, acc: Val) -> Vec<Val> {
    if (!pairp(cls)) {
        acc
    } else {
        let c = head(cls);
        let hd = (if pairp(c) { xav_air_id(head(c)) } else { None });
        let k = (if ((hd == "attr") && pairp(tail(c))) { xav_air_id(nth(1, c)) } else { None });
        if ((hd == "ord") && pairp(tail(c)) && tail(tail(c)).is_none()) {
            xav_air_order_clauses(tail(cls), cons(nth(1, c), acc))
        } else if (((k == "ord") || (k == "ordering")) && pairp(tail(tail(c))) && tail(tail(tail(c))).is_none()) {
            xav_air_order_clauses(tail(cls), cons(nth(2, c), acc))
        } else if ((hd == "ord") || (k == "ord") || (k == "ordering")) {
            xav_air_order_clauses(tail(cls), cons(None, acc))
        } else {
            xav_air_order_clauses(tail(cls), acc)
        }
    }
}

/// Validate fence syntax and reserve I/O order names for fences, not atomics or plain ops.
// local
fn xav_air_fence_order_err(op: String, args: Val, orders: Vec<Val>) -> Option<String> {
    let fence_p = (op == "l.fence");
    let raw = (if pairp(orders) { head(orders) } else { (if (al_truthy(&(fence_p)) && pairp(args)) { head(args) } else { None }) });
    let ord = if (al_truthy(&(fence_p)) &&
            orders.is_none() &&
            pairp(raw) &&
            pairp(tail(raw)) &&
            tail(tail(raw)).is_none() &&
            al_truthy(&(member(xav_air_id(head(raw)), vec!["sym", "str"])))) {
        xav_air_id(nth(1, raw))
    } else {
        xav_air_id(raw)
    };
    let io_p = member(ord, vec!["io-acq", "io-rel", "io-seq"]);
    if (pairp(orders) && (pairp(tail(orders)) || (al_truthy(&(fence_p)) && pairp(args)))) {
        "multiple ordering clauses"
    } else if al_truthy(&(fence_p)) {
        if (al_truthy(&(io_p)) || al_truthy(&(member(ord, vec!["acq", "rel", "acqrel", "sc"])))) {
            None
        } else {
            "invalid or missing l.fence ordering"
        }
    } else if al_truthy(&(io_p)) {
        "I/O ordering is only valid on l.fence"
    } else if (pairp(orders) &&
        (!(al_truthy(&(member(
            op,
            vec!["l.load.acq", "l.load.sc", "l.store.rel", "l.store.sc", "l.cas", "l.xchg", "l.xadd"]
        )))))) {
        "ordering attributes are only valid on atomic ops and l.fence"
    } else {
        None
    }
}

/// Whether a tailcall.rt ret-guard target returns a tagged val (xa-air-v-rt-returns-val-p): an all-val module
/// function, rt_call_clo(_vec), or an rt_b_* builtin.
pub fn xav_air_rt_returns_val_p(cn: Option<String>, sigm: HashMap<String, Val>) -> bool {
    if cn.is_none() {
        None
    } else if sigm.contains_key(cn) {
        xav_air_all_val_tys_p(tail(sigm.get(cn)))
    } else if ((cn == "rt_call_clo") || (cn == "rt_call_clo_vec")) {
        true
    } else {
        (
            (cn.len() >= 5) &&
            ((&cn[0..5] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "rt_b_")
        )
    }
}

/// Whether a tailcall.rt target outside the module returns tagged values (xa-air-v-rt-tagged-val-name-p): a closure
/// dispatcher or an rt_b_* builtin other than rt_b_error, which never returns.
// local
fn xav_air_rt_tagged_val_name_p(cn: Option<String>) -> bool {
    (
        stringp(cn) &&
        (
            (!(cn == "rt_b_error")) &&
            (
                (cn == "rt_call_clo") ||
                (
                    (cn == "rt_call_clo_vec") ||
                    (
                        (cn.len() >= 5) &&
                        ((&cn[0..5] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "rt_b_")
                    )
                )
            )
        )
    )
}

/// Results `crets` of an unguarded tail callee (a direct or module-defined tailcall.rt target) the caller can hand back
/// unchanged (xa-air-v-check-tailcall-rets): identical types, or no more vals than an all-val caller returns.
// local
fn xav_air_tail_rets_err(op: String, cn: Val, crets: Val, frets: Val) -> Option<String> {
    if (al_truthy(&(xav_air_all_val_tys_p(crets))) &&
        al_truthy(&(xav_air_all_val_tys_p(frets))) &&
        (xav_list_len(crets) <= xav_list_len(frets))) {
        None
    } else if (crets == frets) {
        None
    } else {
        concat(op, " to ", xav_air_ty_name(cn), " return types do not match the caller's result types")
    }
}

/// Error for a closure or tagged-val runtime tail call unless the caller returns one or more vals.
// local
fn xav_air_tail_val_ret_err(head_2: String, frets: Val) -> Option<String> {
    if (pairp(frets) && al_truthy(&(xav_air_all_val_tys_p(frets)))) {
        None
    } else if frets.is_none() {
        concat(head_2, " requires an all-val caller return signature (the caller returns no values)")
    } else {
        concat(head_2, " requires an all-val caller return signature")
    }
}

/// Tail-call typing (xa-air-v-check-term-struct): a direct tail call names a module function, passes its parameter
/// types and returns the caller's result types (an all-val callee may return fewer than an all-val caller), as does an
/// unguarded tailcall.rt to a module function; a closure tail call takes val callee/arguments and needs a caller that
/// returns one or more vals, as does a tailcall.rt to a tagged-val runtime target; a `ret-guard` needs a valid kind, a
/// single-val caller and a val-returning target.
pub fn xav_air_tailcall_types_err(op: String, args: Val, cls: Val, env: Vec<Val>) -> Option<String> {
    let val_ty = al_at(env, 2);
    let frets = al_at(env, 4);
    let rg = xav_air_clause_attr(cls, "ret-guard");
    let direct_p = ((op == "tailcall") || (op == "tailcall.u"));
    let sig = xav_air_direct_sig(op, args, al_at(env, 1));
    let cn = xav_air_callee_name(args);
    let rt_sig = if ((op == "tailcall.rt") && (!cn.is_none())) {
        al_map_get_or(al_at(env, 1), cn, None)
    } else {
        None
    };
    if (al_truthy(&(head(rg))) && (!al_truthy(&(xav_air_ret_guard_kind_p(tail(rg)))))) {
        concat("Invalid ret-guard kind on ", op)
    } else if (al_truthy(&(head(rg))) &&
        (al_truthy(&(al_at(env, 5))) ||
            (!(pairp(frets) && tail(frets).is_none() && (head(frets) == "val"))))) {
        concat(op, " ret-guard requires single val return signature")
    } else if (al_truthy(&(direct_p)) && sig.is_none()) {
        concat(op, " target must be a function of this module (got ", xav_air_ty_name(cn), ")")
    } else if al_truthy(&(direct_p)) {
        al_or(
            xav_air_opnds_match_err(tail(args), head(sig), val_ty, concat(op, " argument"), 0, None),
            || if al_truthy(&(head(rg))) {
                if al_truthy(&(xav_air_all_val_tys_p(tail(sig)))) {
                    None
                } else {
                    concat(op, " to ", xav_air_ty_name(cn), " ret-guard callee must return val results")
                }
            } else {
                xav_air_tail_rets_err(op, cn, tail(sig), frets)
            }
        )
    } else if (op == "tailcall.clo") {
        al_or(
            xav_air_opnds_in_err(args, "val", val_ty, op, 0),
            || (if al_truthy(&(head(rg))) { None } else { xav_air_tail_val_ret_err(op, frets) })
        )
    } else if (al_truthy(&(head(rg))) &&
        (op == "tailcall.rt") &&
        (!(al_truthy(&(xav_air_rt_returns_val_p(cn, al_at(env, 1))))))) {
        concat("tailcall.rt ret-guard target must return tagged val: ", xav_air_ty_name(cn))
    } else if (al_truthy(&(head(rg))) || (!(op == "tailcall.rt"))) {
        None
    } else if (!rt_sig.is_none()) {
        xav_air_tail_rets_err(op, cn, tail(rt_sig), frets)
    } else if al_truthy(&(xav_air_rt_tagged_val_name_p(cn))) {
        xav_air_tail_val_ret_err(concat("tailcall.rt to ", xav_air_ty_name(cn)), frets)
    } else {
        None
    }
}

/// Normalize one trap-kind operand over every accepted spelling (bare string or symbol, `(sym k)`, `(kind k)`,
/// `(str "k")`), returning the lower-case kind string or nil.
pub fn xav_air_trap_kind_norm(a: Val) -> Option<String> {
    if (stringp(a) || symbolp(a)) {
        xav_air_id(a)
    } else if (pairp(a) &&
        pairp(tail(a)) &&
        al_truthy(&(member(xav_air_id(head(a)), vec!["sym", "kind", "str"])))) {
        let k = nth(1, a);
        if (stringp(k) || symbolp(k)) {
            xav_air_id(k)
        } else {
            None
        }
    } else {
        None
    }
}

/// alien-ir-verify never accepts the compiler-internal leaf-clone bailout trap kind `leaf_bail` (in any spelling):
/// it is legal only inside a verified backend leaf clone, never in user/module AIR (ALIEN-LEAF-CABI-DESIGN 5.1).
pub fn xav_air_leaf_bail_err(args: Val) -> Option<String> {
    if (pairp(args) && (xav_air_trap_kind_norm(head(args)) == "leaf_bail")) {
        "trap kind leaf_bail is reserved for compiler leaf clones"
    } else {
        None
    }
}

/// Function attributes reserved for privileged runtime modules: alien-ir-verify checks unprivileged modules only, so
/// `noguard` and `no-tc` are each rejected unconditionally (ALIEN-LEAF-CABI-DESIGN Section 5.1).
pub fn xav_air_fn_priv_attr_err(fn_name: String, fn_attrs: Val) -> Option<String> {
    if al_truthy(&(xav_air_list_has_id_p(fn_attrs, "noguard"))) {
        concat(fn_name, ": function attr noguard requires a privileged module")
    } else if al_truthy(&(xav_air_list_has_id_p(fn_attrs, "no-tc"))) {
        concat(fn_name, ": function attr no-tc requires a privileged module")
    } else {
        None
    }
}

/// Check a terminator (xa-air-v-check-term-struct): a known terminator op of the right arity, a b1 br condition, a val
/// or raw-integer switch scrutinee, val-only h.catch-ret values (the unwinder delivers them as vals), returns against
/// the function results (a var-results function may return fewer), tail-call typing, no raw ptr outside a typed
/// return, tail-call or jump position, and typed CFG edges.
pub fn xav_air_check_term_types(term: Val, env: Vec<Val>, pfx: String) -> Option<String> {
    let op = nth(1, term);
    let args = nth(2, term);
    let val_ty = al_at(env, 2);
    let info = al_map_get_or(al_at(env, 0), op, None);
    let nargs = xav_list_len(args);
    let e = (if info.is_none() { concat("unknown AIR terminator '", op, "'") } else { (if (pairp(nth(3, term)) && pairp(xav_air_order_clauses(nth(3, term), None))) { "ordering attributes are not valid on terminators" } else { (if ((nargs < al_at(info, 0)) || ((al_at(info, 1) >= 0) && (nargs > al_at(info, 1)))) { concat("AIR terminator '", op, "' arity mismatch (got ", nargs.to_string(), " operands)") } else { (if (op == "br") { xav_air_opnd_in_err(xav_air_nth_opnd(args, 0), "b1", val_ty, "br condition") } else { (if (op == "switch") { xav_air_opnd_in_err(xav_air_nth_opnd(args, 0), "val-or-raw-int", val_ty, "switch scrutinee") } else { (if (op == "h.catch-ret") { xav_air_opnds_in_err(args, "val", val_ty, op, 0) } else { (if (op == "ret") { xav_air_opnds_match_err(args, al_at(env, 4), val_ty, "ret", 0, al_at(env, 5)) } else { (if ((op == "tailcall") || (op == "tailcall.u") || (op == "tailcall.clo") || (op == "tailcall.rt")) { xav_air_tailcall_types_err(op, args, nth(3, term), env) } else { (if (op == "jump") { None } else { (if ((op == "trap") && (!xav_air_leaf_bail_err(args).is_none())) { xav_air_leaf_bail_err(args) } else { xav_air_ptr_opnds_err(op, args, args, val_ty, 0) }) }) }) }) }) }) }) }) }) });
    if (!e.is_none()) {
        concat(pfx, e)
    } else {
        let (ok, tgts, _vs, _e) = xav_air_term_info(term);
        if al_truthy(&(ok)) {
            xav_air_edges_types_err(tgts, al_at(env, 3), None, val_ty, pfx)
        } else {
            None
        }
    }
}

/// Check every instruction, embedded block reference and terminator of every block (including unreachable blocks, so
/// dead code cannot hide privileged ops, unknown ops, arity mismatches or type violations); first error or nil.
pub fn xav_air_check_blks_types(blks: Vec<Val>, env: Vec<Val>, fn_name: String) -> Option<String> {
    if blks.is_none() {
        None
    } else {
        let blk = head(blks);
        let pfx = concat(fn_name, "/", nth(1, blk), ": ");
        let insts = nth(3, blk);
        let irefs = xav_air_partition_inst_blk_refs(insts, None, None);
        let e1 = xav_air_check_insts_types(insts, env, pfx);
        if al_truthy(&(e1)) {
            e1
        } else {
            al_or(
                xav_air_edges_types_err(tail(irefs), al_at(env, 3), None, al_at(env, 2), pfx),
                || al_or(
                    xav_air_edges_types_err(head(irefs), al_at(env, 3), true, al_at(env, 2), pfx),
                    || al_or(
                        xav_air_check_term_types(nth(4, blk), env, pfx),
                        || xav_air_check_blks_types(tail(blks), env, fn_name)
                    )
                )
            )
        }
    }
}

/// Check each instruction of a block in order, returning the first type-discipline violation or nil.
pub fn xav_air_check_insts_types(insts: Vec<Val>, env: Vec<Val>, pfx: String) -> Option<String> {
    if insts.is_none() {
        None
    } else {
        al_or(
            xav_air_check_inst_types(head(insts), env, pfx),
            || xav_air_check_insts_types(tail(insts), env, pfx)
        )
    }
}

/// Project the type strings out of parsed `(name . type)` parameter pairs, preserving their order.
pub fn xav_air_pair_tys(ps: XaiStrPairList, acc: XaiStrList) -> XaiStrList {
    if ps.is_none() {
        reverse(acc)
    } else {
        xav_air_pair_tys(tail(ps), cons(tail(head(ps)), acc))
    }
}

/// Map every block name of a parsed function to the list of its parameter type strings.
pub fn xav_air_blk_param_tys(blks: Vec<Val>, m: HashMap<String, Val>) -> HashMap<String, Val> {
    if blks.is_none() {
        m
    } else {
        let blk = head(blks);
        xav_air_blk_param_tys(tail(blks), map_put(m, nth(1, blk), xav_air_pair_tys(nth(2, blk), None)))
    }
}

/// Parse a `(func ...)` result-type list into canonical type strings.
pub fn xav_air_result_tys(rform: Val, acc: XaiStrList) -> XaiStrList {
    if pairp(rform) {
        xav_air_result_tys(tail(rform), cons(xav_air_type_str(head(rform)), acc))
    } else {
        reverse(acc)
    }
}

pub fn xav_air_sig_tys_err_opts(tys: XaiStrList, what: String, priv_p: bool) -> Option<String> {
    if tys.is_none() {
        None
    } else if (!al_truthy(&(xav_air_valid_ty_p(head(tys))))) {
        concat(what, " has invalid AIR type ", head(tys))
    } else if ((!al_truthy(&(priv_p))) && (head(tys) == "ptr")) {
        concat(what, " cannot be a raw ptr (Rule P1 tracks ptrs within one function only)")
    } else {
        xav_air_sig_tys_err_opts(tail(tys), what, priv_p)
    }
}

/// Error for the first type of `tys` that is invalid or a raw `ptr` (a function boundary is no place for a derived
/// pointer: closure and runtime calls are untyped), naming the signature part `what`.
pub fn xav_air_sig_tys_err(tys: XaiStrList, what: String) -> Option<String> {
    xav_air_sig_tys_err_opts(tys, what, None)
}

/// Error for the first block whose parameter list holds an invalid AIR type, or nil.
pub fn xav_air_blk_params_valid_err(blks: Vec<Val>, fn_name: String) -> Option<String> {
    if blks.is_none() {
        None
    } else {
        let e = xav_air_dsts_valid_err(nth(2, head(blks)), "block parameter");
        if e.is_none() {
            xav_air_blk_params_valid_err(tail(blks), fn_name)
        } else {
            concat(fn_name, "/", nth(1, head(blks)), ": ", e)
        }
    }
}

pub fn xav_air_fn_sig_err_opts(fn_name: String, ptys: XaiStrList, frets: XaiStrList, vr_p: bool, priv_p: bool) -> Option<String> {
    let e = al_or(
        xav_air_sig_tys_err_opts(ptys, "function parameter", priv_p),
        || al_or(
            xav_air_sig_tys_err_opts(frets, "function result", priv_p),
            || if (al_truthy(&(vr_p)) &&
                    (!(frets == vec!["val", "val", "val", "val", "val", "val", "val", "val"]))) {
                "var-results requires eight val result slots"
            } else {
                None
            }
        )
    );
    if e.is_none() {
        None
    } else {
        concat(fn_name, ": ", e)
    }
}

/// Signature checks of one function: valid, ptr-free parameter and result types, and a var-results attribute only on
/// the eight-val result signature the multiple-value protocol pads (xa-air-v-verify-fn-opts).
pub fn xav_air_fn_sig_err(fn_name: String, ptys: XaiStrList, frets: XaiStrList, vr_p: bool) -> Option<String> {
    xav_air_fn_sig_err_opts(fn_name, ptys, frets, vr_p, None)
}

/// Collect each module function's `(param-types . result-types)` signature, rejecting duplicate function names.
pub fn xav_air_collect_sigs(fns: Vec<Val>, m: HashMap<String, Val>) -> (bool, HashMap<String, Val>, Option<String>) {
    if fns.is_none() {
        (true, m, None)
    } else {
        let f = head(fns);
        let nm = xav_air_id(nth(1, f));
        if nm.is_none() {
            xav_air_collect_sigs(tail(fns), m)
        } else if m.contains_key(nm) {
            (None, m, concat("duplicate AIR function '", nm, "'"))
        } else {
            let (ok, ps, _e) = if (nth(2, f)).is_none() {
    (true, None, None)
} else {
    xav_air_parse_params_loop(nth(2, f), None)
};
            if ok.is_none() {
                xav_air_collect_sigs(tail(fns), m)
            } else {
                xav_air_collect_sigs(tail(fns), map_put(m, nm, cons(xav_air_pair_tys(ps, None), xav_air_result_tys(nth(4, f), None))))
            }
        }
    }
}

/// Does any module-level `(attrs ...)` item of an air-module carry the `privileged` attribute (runtime modules only)?
pub fn xav_air_mod_privileged_p(mod_form: Val) -> bool {
    xav_air_items_privileged_p(tail(tail(mod_form)))
}

/// Scan module items for an `(attrs ... privileged ...)` item.
pub fn xav_air_items_privileged_p(items: Val) -> bool {
    if (!pairp(items)) {
        None
    } else if (pairp(head(items)) &&
        (xav_air_id(head(head(items))) == "attrs") &&
        al_truthy(&(xav_air_list_has_id_p(tail(head(items)), "privileged")))) {
        true
    } else {
        xav_air_items_privileged_p(tail(items))
    }
}

/// Verify a single parsed AIR (func ...) form; `menv` is (vec op-map sig-map builtin-clo-set) for the type-discipline pass.
pub fn xav_air_verify_fn_form(fform: Val, fn_eff_map: XaiStrSet, menv: Vec<Val>) -> Val {
    if (!(pairp(fform) &&
        (xav_air_id(head(fform)) == "func") &&
        pairp(tail(fform)) &&
        pairp(tail(tail(fform))) &&
        pairp(tail(tail(tail(fform)))) &&
        pairp(tail(tail(tail(tail(fform))))) &&
        pairp(tail(tail(tail(tail(tail(fform)))))))) {
        (None, "malformed (func ...) form")
    } else {
        let fn_name = xav_air_id(nth(1, fform));
        let pform = nth(2, fform);
        let arr = xav_air_id(nth(3, fform));
        let body0 = tail(tail(tail(tail(tail(fform)))));
        if fn_name.is_none() {
            (None, "invalid AIR function name")
        } else if (!(arr == "->")) {
            (None, concat(fn_name, ": expected '->' in func signature"))
        } else {
            let (ok_fp, fparams, err_fp) = (if pform.is_none() { (true, None, None) } else { xav_air_parse_params_loop(pform, None) });
            if ok_fp.is_none() {
                (None, concat(fn_name, ": ", err_fp))
            } else {
                let bforms = if (pairp(body0) && pairp(head(body0)) && (xav_air_id(head(head(body0))) == "attrs")) {
                    tail(body0)
                } else {
                    body0
                };
                let (ok_bs, blks, b2i, b2a, b2h, err_bs) = xav_air_parse_blocks_loop(bforms, 0, None, HashMap::new(), HashMap::new(), HashMap::new(), fn_name);
                if ok_bs.is_none() {
                    (None, err_bs)
                } else if (!((nth(2, head(blks))).is_none() || (nth(2, head(blks)) == fparams))) {
                    (None, concat(fn_name, ": entry block parameters must be empty or mirror the function parameters"))
                } else {
                    let (ok_cfg, succs_m, preds_m, err_cfg) = xav_air_build_cfg_loop(blks, b2i, b2a, b2h, fn_name, HashMap::new(), HashMap::new());
                    if ok_cfg.is_none() {
                        (None, err_cfg)
                    } else {
                        let fp_m = xav_air_p1_add_param_ptrs_all(fparams, HashMap::new());
                        let init_db = xav_air_init_fp_map(fparams, 0, HashMap::new());
                        let init_dp = xav_air_init_fp_map(fparams, -1, HashMap::new());
                        let init_vt = xav_air_init_fp_ty(fparams, HashMap::new());
                        let (ok_d, def_blk, def_pos, val_ty, err_d) = xav_air_collect_all_defs(blks, fp_m, init_db, init_dp, init_vt, fn_name);
                        if ok_d.is_none() {
                            (None, err_d)
                        } else {
                            let (rpo, reach) = xav_air_rpo_loop(vec![cons(0, al_map_get_or(succs_m, 0, None))], succs_m, map_put(HashMap::new(), 0, true), None);
                            let dom0 = xav_air_init_dom_loop(rpo, reach, HashMap::new());
                            let max_it = al_wrap((al_wrap((4 * xav_list_len(rpo))) + 64));
                            let (ok_dom, dom_m, dom_conv_err) = xav_air_dom_fixpt(rpo, reach, preds_m, dom0, max_it, fn_name);
                            if ok_dom.is_none() {
                                (None, dom_conv_err)
                            } else {
                                let dom_err = xav_air_check_all_dom(blks, reach, dom_m, def_blk, def_pos, fn_name);
                                let frets = xav_air_result_tys(nth(4, fform), None);
                                let fn_attrs = if (pairp(body0) && pairp(head(body0)) && (xav_air_id(head(head(body0))) == "attrs")) {
                                    tail(head(body0))
                                } else {
                                    None
                                };
                                let vr_p = xav_air_list_has_id_p(fn_attrs, "var-results");
                                let fn_ffi_p = xav_air_fn_has_ffi_cap_p(fn_attrs);
                                let priv_p = (if (menv.len() > 3) { al_at(menv, 3) } else { None });
                                let no_tc_p = (if al_truthy(&(priv_p)) { xav_air_list_has_id_p(fn_attrs, "no-tc") } else { None });
                                let tenv = vec![
                                    al_at(menv, 0),
                                    al_at(menv, 1),
                                    val_ty,
                                    xav_air_blk_param_tys(blks, HashMap::new()),
                                    frets,
                                    vr_p,
                                    al_at(menv, 2),
                                    fn_ffi_p,
                                    priv_p
                                ];
                                let ty_err = if dom_err.is_none() {
                                    al_or(
                                        (if al_truthy(&(priv_p)) { None } else { xav_air_fn_priv_attr_err(fn_name, fn_attrs) }),
                                        || al_or(
                                            xav_air_fn_sig_err_opts(fn_name, xav_air_pair_tys(fparams, None), frets, vr_p, priv_p),
                                            || al_or(
                                                xav_air_blk_params_valid_err(blks, fn_name),
                                                || xav_air_check_blks_types(blks, tenv, fn_name)
                                            )
                                        )
                                    )
                                } else {
                                    None
                                };
                                if (!dom_err.is_none()) {
                                    (None, dom_err)
                                } else if (!ty_err.is_none()) {
                                    (None, ty_err)
                                } else if al_truthy(&(no_tc_p)) {
                                    (true, "OK")
                                } else {
                                    let nptrs = xav_air_count_ptr_vals(val_ty);
                                    if (nptrs == 0) {
                                        (true, "OK")
                                    } else {
                                        let blk_m = xav_air_index_blks_m(blks, HashMap::new());
                                        let e_defd = xav_air_p1_add_param_ptrs(fparams, HashMap::new());
                                        let in0 = map_put(HashMap::new(), 0, vec![e_defd, HashMap::new(), HashMap::new()]);
                                        let p1_steps = xav_air_p1_step_bound(xav_list_len(blks), nptrs);
                                        let p1_err = xav_air_p1_wl_loop(vec![0], blk_m, b2i, fn_eff_map, in0, fn_name, p1_steps);
                                        if (!p1_err.is_none()) {
                                            (None, p1_err)
                                        } else {
                                            (true, "OK")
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

/// Mark every parameter name in `ps` in a lookup set (used to identify entry function parameters).
pub fn xav_air_p1_add_param_ptrs_all(ps: XaiStrPairList, m: XaiStrSet) -> XaiStrSet {
    xav_list_fold(
        (|acc: XaiStrSet, p: XaiStrPair| -> XaiStrSet {
            map_put(acc, head(p), true)
        }),
        m,
        ps
    )
}

/// Initialize an SSA metadata map (`def-blk` or `def-pos`) with a uniform value `val` for all function parameters.
pub fn xav_air_init_fp_map<K, A, V>(ps: Vec<(K, A)>, val: V, m: HashMap<K, V>) -> HashMap<K, V> {
    xav_list_fold(
        (|acc: HashMap<K, V>, p: (K, A)| -> HashMap<K, V> {
            map_put(acc, head(p), val)
        }),
        m,
        ps
    )
}

/// Seed the SSA value-type map with the declared types of all function parameters.
pub fn xav_air_init_fp_ty(ps: XaiStrPairList, m: XaiStrStrMap) -> XaiStrStrMap {
    xav_list_fold(
        (|acc: XaiStrStrMap, p: XaiStrPair| -> XaiStrStrMap {
            map_put(acc, head(p), tail(p))
        }),
        m,
        ps
    )
}

/// Collect function effect summary map (fname -> alloc/move/hp-p) and list of func forms, rejecting dotted tails.
pub fn xav_air_scan_mod_items(items: Val, fns: Vec<Val>, fn_eff_map: XaiStrSet) -> (bool, Vec<Val>, XaiStrSet, Option<String>) {
    if items.is_none() {
        (true, reverse(fns), fn_eff_map, None)
    } else if (!pairp(items)) {
        (None, None, fn_eff_map, "malformed air-module item list (dotted tail)")
    } else {
        let it = head(items);
        if (pairp(it) && (xav_air_id(head(it)) == "func")) {
            if (xav_list_len(it) < 6) {
                (None, None, fn_eff_map, "malformed (func ...) form")
            } else {
                let fn_name = xav_air_id(nth(1, it));
                let body0 = tail(tail(tail(tail(tail(it)))));
                let has_attrs = (pairp(body0) && (pairp(head(body0)) && (xav_air_id(head(head(body0))) == "attrs")));
                if fn_name.is_none() {
                    (None, None, fn_eff_map, "invalid AIR function name")
                } else if fn_eff_map.contains_key(fn_name) {
                    (None, None, fn_eff_map, concat("duplicate AIR function name: ", fn_name))
                } else if (al_truthy(&(has_attrs)) &&
                    ((xav_list_len(head(body0)) < 1) ||
                        (!al_truthy(&(xav_air_clauses_proper_p(tail(head(body0)))))))) {
                    (None, None, fn_eff_map, "malformed function (attrs ...) form")
                } else {
                    let alloc_p = (if al_truthy(&(has_attrs)) { xav_air_fn_has_alloc_eff_p(tail(head(body0))) } else { None });
                    xav_air_scan_mod_items(tail(items), cons(it, fns), map_put(fn_eff_map, fn_name, alloc_p))
                }
            }
        } else if (pairp(it) && ((xav_air_id(head(it)) == "attrs") || (xav_air_id(head(it)) == "data"))) {
            xav_air_scan_mod_items(tail(items), fns, fn_eff_map)
        } else {
            (None, None, fn_eff_map, concat("unknown air-module item: ", xav_trunc(format_sexp(it), 80)))
        }
    }
}

/// Verify every AIR `(func ...)` form in a module against `fn-eff-map`, stopping on the first failure and counting verified functions.
pub fn xav_air_verify_fns_loop(fns: Vec<Val>, fn_eff_map: XaiStrSet, cnt: i64, menv: Vec<Val>) -> (bool, String, i64) {
    if fns.is_none() {
        (true, "OK", cnt)
    } else {
        let (ok, err) = xav_air_verify_fn_form(head(fns), fn_eff_map, menv);
        if ok.is_none() {
            (None, err, cnt)
        } else {
            xav_air_verify_fns_loop(tail(fns), fn_eff_map, al_wrap((cnt + 1)), menv)
        }
    }
}

/// The effect pass only needs to parse operands and clauses for calls that may or may not safepoint.
/// The later structural pass still parses and validates every statement, including faulting shapes here.
pub fn xav_air_eff_raw_inst_sp_p(form: Val, fn_eff_map: XaiStrSet) -> bool {
    if (!pairp(form)) {
        None
    } else {
        let head_2 = xav_air_id(head(form));
        let rhs = (if (head_2 == "=") { nth(2, form) } else { None });
        let op = (if (head_2 == "=") { (if pairp(rhs) { xav_air_id(head(rhs)) } else { None }) } else { head_2 });
        if op.is_none() {
            None
        } else if al_truthy(&(xav_air_op_always_sp_p(op))) {
            true
        } else if ((op == "call") || (op == "call.u") || (op == "call.rt")) {
            let (ok, ins, _e) = xav_air_parse_inst(form);
            (if al_truthy(&(ok)) { xav_air_inst_is_safepoint_p(ins, fn_eff_map) } else { None })
        } else if ((op == "tailcall") || (op == "tailcall.u") || (op == "tailcall.rt")) {
            let (ok, ins, _e) = xav_air_parse_inst(form);
            (if al_truthy(&(ok)) { xav_air_term_is_safepoint_p(ins, fn_eff_map) } else { None })
        } else {
            None
        }
    }
}

/// Scan a block's raw statements to detect whether any instruction or terminator may reach a GC safepoint under `fn-eff-map`.
pub fn xav_air_eff_scan_stmts(stmts: Val, fn_eff_map: XaiStrSet) -> bool {
    if (!pairp(stmts)) {
        None
    } else if al_truthy(&(xav_air_eff_raw_inst_sp_p(head(stmts), fn_eff_map))) {
        true
    } else {
        xav_air_eff_scan_stmts(tail(stmts), fn_eff_map)
    }
}

/// Scan all `(block ...)` forms of a function to test whether its body contains any direct or transitive safepoint.
pub fn xav_air_eff_scan_blks(blks: Val, fn_eff_map: XaiStrSet) -> bool {
    if (!pairp(blks)) {
        None
    } else if (pairp(head(blks)) &&
        (xav_air_id(head(head(blks))) == "block") &&
        (xav_list_len(head(blks)) >= 4) &&
        al_truthy(&(xav_air_eff_scan_stmts(tail(tail(tail(head(blks)))), fn_eff_map)))) {
        true
    } else {
        xav_air_eff_scan_blks(tail(blks), fn_eff_map)
    }
}

/// Skip optional function `(attrs ...)` and check whether an AIR function's body can trigger a safepoint under the current effect map.
pub fn xav_air_eff_fn_body_sp_p(fn_form: Val, fn_eff_map: XaiStrSet) -> bool {
    if (!(pairp(fn_form) && (xav_list_len(fn_form) >= 6))) {
        None
    } else {
        let body0 = tail(tail(tail(tail(tail(fn_form)))));
        let blks = if (pairp(body0) && pairp(head(body0)) && (xav_air_id(head(head(body0))) == "attrs")) {
            tail(body0)
        } else {
            body0
        };
        xav_air_eff_scan_blks(blks, fn_eff_map)
    }
}

/// Run one monotone pass marking AIR functions as safepointing whenever their bodies call an already-marked callee or allocating op.
pub fn xav_air_eff_pass(fns: Vec<Val>, fn_eff_map: XaiStrSet, changed: bool) -> Val {
    if fns.is_none() {
        (fn_eff_map, changed)
    } else {
        let fn_form = head(fns);
        let fname = xav_air_id(nth(1, fn_form));
        if (fname.is_none() || al_truthy(&(al_map_get_or(fn_eff_map, fname, None)))) {
            xav_air_eff_pass(tail(fns), fn_eff_map, changed)
        } else if al_truthy(&(xav_air_eff_fn_body_sp_p(fn_form, fn_eff_map))) {
            xav_air_eff_pass(tail(fns), map_put(fn_eff_map, fname, true), true)
        } else {
            xav_air_eff_pass(tail(fns), fn_eff_map, changed)
        }
    }
}

/// Compute the transitive safepoint effect closure across all functions in an AIR module so callees cannot lie about `nogc`/purity.
pub fn xav_air_eff_fixpt(fns: Vec<Val>, fn_eff_map: XaiStrSet, iters: i64) -> Val {
    if (iters <= 0) {
        (None, fn_eff_map, "AIR transitive safepoint effect closure did not converge")
    } else {
        let (m2, ch) = xav_air_eff_pass(fns, fn_eff_map, None);
        if ch.is_none() {
            (true, m2, None)
        } else {
            xav_air_eff_fixpt(fns, m2, al_wrap((iters - 1)))
        }
    }
}

/// Verify a parsed (air-module ...) S-expression. Like xa-air-verify-str, only unprivileged modules verify: a module
/// declaring the `privileged` attribute could otherwise use raw pointer ops the type discipline never admits.
pub fn xav_air_verify_mod(mod_form: Val) -> Val {
    xav_air_verify_mod_opts(mod_form, None)
}

/// Verify a parsed (air-module ...) S-expression; `allow-empty` accepts zero functions and `allow-priv` (strictly
/// opt-in for `--ct-rt` runtime audits) admits privileged runtime modules while enforcing all CFG/SSA/typing checks.
pub fn xav_air_verify_mod_ex(mod_form: Val, allow_empty: bool, allow_priv: bool) -> Val {
    if ((!pairp(mod_form)) ||
        (!(xav_air_id(head(mod_form)) == "air-module")) ||
        (xav_list_len(mod_form) < 2)) {
        (None, "expected (air-module <name> ...)", 0)
    } else {
        let (ok_s, fns, fn_eff0, err_s) = xav_air_scan_mod_items(tail(tail(mod_form)), None, HashMap::new());
        if ok_s.is_none() {
            (None, err_s, 0)
        } else if ((!al_truthy(&(allow_priv))) && al_truthy(&(xav_air_mod_privileged_p(mod_form)))) {
            (None, "air-module declares the privileged attr: alien-ir-verify checks unprivileged modules only", 0)
        } else if (fns.is_none() && al_truthy(&(allow_empty))) {
            (true, "OK", 0)
        } else if fns.is_none() {
            (None, "air-module contains zero functions", 0)
        } else {
            let (ok_e, fn_eff_map, err_e) = xav_air_eff_fixpt(fns, fn_eff0, al_wrap((xav_list_len(fns) + 4)));
            if ok_e.is_none() {
                (None, err_e, 0)
            } else {
                let (ok_g, sigm, err_g) = xav_air_collect_sigs(fns, HashMap::new());
                if ok_g.is_none() {
                    (None, err_g, 0)
                } else {
                    let (ok_f, msg_f, nf) = xav_air_verify_fns_loop(fns, fn_eff_map, 0, vec![
    xav_air_build_op_map(xav_air_op_rows(), HashMap::new()),
    sigm,
    xav_air_build_str_set(xav_air_builtin_clo_names(), HashMap::new()),
    allow_priv
]);
                    if ok_f.is_none() {
                        (None, msg_f, nf)
                    } else if al_truthy(&(allow_priv)) {
                        (true, "OK", nf)
                    } else {
                        let (ok_a, msg_a) = xav_t2_check_air_abi_mod(mod_form);
                        if ok_a.is_none() {
                            (None, msg_a, nf)
                        } else {
                            (true, "OK", nf)
                        }
                    }
                }
            }
        }
    }
}

/// Verify a parsed (air-module ...) S-expression; `allow-empty` accepts a well-formed module with zero functions (a
/// macro-only source whose dump has no MIR either, so nothing is left unverified) instead of rejecting it.
pub fn xav_air_verify_mod_opts(mod_form: Val, allow_empty: bool) -> Val {
    xav_air_verify_mod_ex(mod_form, allow_empty, None)
}

