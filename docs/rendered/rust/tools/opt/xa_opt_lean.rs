// [Alien pure view (rust) | 67 fns, 0 structs | 0 effectful]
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

/// Search byte strings with the native scanner rather than walking candidate offsets in Alien.
pub fn xao_str_contains_p(hay: String, needle: String) -> bool {
    ((needle.len() == 0) || (string_find(hay, needle, 0) >= 0))
}

/// Test a literal prefix without slicing or walking its bytes in Alien.
pub fn xao_str_starts_with_p(s: String, pfx: String) -> bool {
    string_eq_at(s, 0, pfx)
}

/// Concatenate certificate fragments with the native separator-aware builder.
pub fn xao_join(items: XaoStrList, sep: String) -> String {
    string_join(items, sep)
}

/// Identify Lean 4 reserved keywords and forbidden proof tokens (sorry, axiom, native_decide) for identifier escaping.
pub fn xao_lean_keyword_p(s: Val) -> Val {
    (
        (s == "def") ||
        (
            (s == "end") ||
            (
                (s == "if") ||
                (
                    (s == "then") ||
                    (
                        (s == "else") ||
                        (
                            (s == "match") ||
                            (
                                (s == "with") ||
                                (
                                    (s == "let") ||
                                    (
                                        (s == "in") ||
                                        (
                                            (s == "do") ||
                                            (
                                                (s == "fun") ||
                                                (
                                                    (s == "by") ||
                                                    (
                                                        (s == "where") ||
                                                        (
                                                            (s == "import") ||
                                                            (
                                                                (s == "namespace") ||
                                                                (
                                                                    (s == "theorem") ||
                                                                    (
                                                                        (s == "lemma") ||
                                                                        (
                                                                            (s == "inductive") ||
                                                                            (
                                                                                (s == "structure") ||
                                                                                (
                                                                                    (s == "class") ||
                                                                                    (
                                                                                        (s == "instance") ||
                                                                                        (
                                                                                            (s == "return") ||
                                                                                            (
                                                                                                (s == "for") ||
                                                                                                (
                                                                                                    (s == "partial") ||
                                                                                                    (
                                                                                                        (s == "mutual") ||
                                                                                                        (
                                                                                                            (s == "open") ||
                                                                                                            (
                                                                                                                (s == "variable") ||
                                                                                                                (
                                                                                                                    (s == "section") ||
                                                                                                                    (
                                                                                                                        (s == "private") ||
                                                                                                                        (
                                                                                                                            (s == "protected") ||
                                                                                                                            (
                                                                                                                                (s == "abbrev") ||
                                                                                                                                (
                                                                                                                                    (s == "axiom") ||
                                                                                                                                    (
                                                                                                                                        (s == "opaque") ||
                                                                                                                                        (
                                                                                                                                            (s == "example") ||
                                                                                                                                            (
                                                                                                                                                (s == "have") ||
                                                                                                                                                (
                                                                                                                                                    (s == "show") ||
                                                                                                                                                    (
                                                                                                                                                        (s == "from") ||
                                                                                                                                                        (
                                                                                                                                                            (s == "calc") ||
                                                                                                                                                            (
                                                                                                                                                                (s == "try") ||
                                                                                                                                                                (
                                                                                                                                                                    (s == "deriving") ||
                                                                                                                                                                    (
                                                                                                                                                                        (s == "extends") ||
                                                                                                                                                                        (
                                                                                                                                                                            (s == "true") ||
                                                                                                                                                                            (
                                                                                                                                                                                (s == "false") ||
                                                                                                                                                                                (
                                                                                                                                                                                    (s == "type") ||
                                                                                                                                                                                    (
                                                                                                                                                                                        (s == "prop") ||
                                                                                                                                                                                        (
                                                                                                                                                                                            (s == "at") ||
                                                                                                                                                                                            (
                                                                                                                                                                                                (s == "of") ||
                                                                                                                                                                                                (
                                                                                                                                                                                                    (s == "to") ||
                                                                                                                                                                                                    (
                                                                                                                                                                                                        (s == "is") ||
                                                                                                                                                                                                        (
                                                                                                                                                                                                            (s == "as") ||
                                                                                                                                                                                                            (
                                                                                                                                                                                                                (s == "noncomputable") ||
                                                                                                                                                                                                                (
                                                                                                                                                                                                                    (s == "forall") ||
                                                                                                                                                                                                                    (
                                                                                                                                                                                                                        (s == "exists") ||
                                                                                                                                                                                                                        (
                                                                                                                                                                                                                            (s == "sorry") ||
                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                (s == "admit") ||
                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                    (s == "sorryAx") ||
                                                                                                                                                                                                                                    ((s == "unsafe") || ((s == "extern") || ((s == "implemented_by") || (s == "native_decide"))))
                                                                                                                                                                                                                                )
                                                                                                                                                                                                                            )
                                                                                                                                                                                                                        )
                                                                                                                                                                                                                    )
                                                                                                                                                                                                                )
                                                                                                                                                                                                            )
                                                                                                                                                                                                        )
                                                                                                                                                                                                    )
                                                                                                                                                                                                )
                                                                                                                                                                                            )
                                                                                                                                                                                        )
                                                                                                                                                                                    )
                                                                                                                                                                                )
                                                                                                                                                                            )
                                                                                                                                                                        )
                                                                                                                                                                    )
                                                                                                                                                                )
                                                                                                                                                            )
                                                                                                                                                        )
                                                                                                                                                    )
                                                                                                                                                )
                                                                                                                                            )
                                                                                                                                        )
                                                                                                                                    )
                                                                                                                                )
                                                                                                                            )
                                                                                                                        )
                                                                                                                    )
                                                                                                                )
                                                                                                            )
                                                                                                        )
                                                                                                    )
                                                                                                )
                                                                                            )
                                                                                        )
                                                                                    )
                                                                                )
                                                                            )
                                                                        )
                                                                    )
                                                                )
                                                            )
                                                        )
                                                    )
                                                )
                                            )
                                        )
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

/// Check whether a byte is valid in an ASCII Lean 4 identifier (letter, digit, or underscore).
pub fn xao_lean_ident_char_p(c: Val) -> Val {
    (
        ((c >= 97) && (c <= 122)) ||
        (((c >= 65) && (c <= 90)) || (((c >= 48) && (c <= 57)) || (c == 95)))
    )
}

/// Map non-identifier Alien symbol punctuation to readable, injective Lean 4 identifier suffixes.
pub fn xao_lean_san_char(c: Val) -> Val {
    if (c == 45) {
        "_"
    } else if (c == 63) {
        "_p"
    } else if (c == 33) {
        "_bang"
    } else if (c == 43) {
        "_plus"
    } else if (c == 42) {
        "_star"
    } else if (c == 47) {
        "_slash"
    } else if (c == 61) {
        "_eq"
    } else if (c == 60) {
        "_lt"
    } else if (c == 62) {
        "_gt"
    } else {
        concat("_c", c.to_string(), "_")
    }
}

/// Sanitize every character of an Alien symbol into valid Lean 4 identifier syntax.
pub fn xao_lean_san_loop(s: Val, i: Val, n: Val, start: Val, acc: Val) -> Val {
    if (i >= n) {
        if (acc.is_none() && (start == 0)) {
            s
        } else {
            let acc1 = if (start < n) {
                cons((&s[start..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc)
            } else {
                acc
            };
            bytes_concat(reverse(acc1))
        }
    } else {
        let c = al_at(s, i);
        if al_truthy(&(xao_lean_ident_char_p(c))) {
            xao_lean_san_loop(s, al_wrap((i + 1)), n, start, acc)
        } else {
            let acc1 = if (i > start) {
                cons((&s[start..i] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc)
            } else {
                acc
            };
            xao_lean_san_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), cons(xao_lean_san_char(c), acc1))
        }
    }
}

/// Convert an Alien symbol into a hygienic Lean 4 identifier avoiding keywords and internal _lv_/_xa_ prefixes.
pub fn xao_lean_ident(sym_2: Val) -> Val {
    let raw = (if symbolp(sym_2) { sym_2.to_string() } else { sym_2 });
    let san = xao_lean_san_loop(raw, 0, raw.len(), 0, None);
    let san1 = (if (san.len() == 0) { "v_empty" } else { san });
    let c0 = al_at(san1, 0);
    let san2 = (if ((c0 >= 48) && (c0 <= 57)) { concat("v_", san1) } else { san1 });
    let san3 = if (al_truthy(&(xao_str_starts_with_p(san2, "_lv_"))) ||
            al_truthy(&(xao_str_starts_with_p(san2, "_hlv_"))) ||
            al_truthy(&(xao_str_starts_with_p(san2, "_xa_")))) {
        concat("u", san2)
    } else {
        san2
    };
    if al_truthy(&(xao_lean_keyword_p(san3))) {
        concat(san3, "_v")
    } else {
        san3
    }
}

/// Sanitize a built-in law name to match its theorem name (law_<name>_sound) in alien_opt_rules.lean.
pub fn xao_lean_law_ident(sym_2: Val) -> Val {
    let s = sym_2.to_string();
    xao_lean_san_loop(s, 0, s.len(), 0, None)
}

/// Format an integer literal for Lean 4, parenthesizing negative values.
pub fn xao_lean_int(n: Val) -> Val {
    if (n < 0) {
        concat("(", n.to_string(), ")")
    } else {
        n.to_string()
    }
}

/// Escape quotes, backslashes, and control characters for Lean 4 string literals.
pub fn xao_lean_esc_loop(s: Val, i: Val, n: Val, start: Val, acc: Val) -> Val {
    if (i >= n) {
        if (acc.is_none() && (start == 0)) {
            s
        } else {
            let acc1 = if (start < n) {
                cons((&s[start..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc)
            } else {
                acc
            };
            bytes_concat(reverse(acc1))
        }
    } else {
        let c = al_at(s, i);
        let esc = {
            match c {
                34 => {
                    "\\\""
                }
                92 => {
                    "\\\\"
                }
                10 => {
                    "\\n"
                }
                13 => {
                    "\\r"
                }
                9 => {
                    "\\t"
                }
                _ => {
                    None
                }
            }
        };
        if esc.is_none() {
            xao_lean_esc_loop(s, al_wrap((i + 1)), n, start, acc)
        } else {
            let acc1 = if (i > start) {
                cons((&s[start..i] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc)
            } else {
                acc
            };
            xao_lean_esc_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), cons(esc, acc1))
        }
    }
}

/// Format a string as a double-quoted Lean 4 literal.
pub fn xao_lean_str(s: Val) -> Val {
    concat("\"", xao_lean_esc_loop(s, 0, s.len(), 0, None), "\"")
}

/// Prepend a string to a list only if not already present (preserving manifest uniqueness).
pub fn xao_add_uniq_str(s: String, xs: XaoStrList) -> XaoStrList {
    xao_add_uniq_elem(s, xs)
}

/// Collect distinct law names and step rule names referenced in a rewrite step chain.
pub fn xao_collect_steps_rules(steps: Val, laws_acc: Val, steps_acc: Val) -> Val {
    if steps.is_none() {
        (laws_acc, steps_acc)
    } else {
        let st = head(steps);
        let rname = nth(2, st);
        let rs = rname.to_string();
        let sacc1 = xao_add_uniq_str(rs, steps_acc);
        let lacc1 = (if al_eq(rname, sym("const-fold")) { laws_acc } else { xao_add_uniq_str(rs, laws_acc) });
        xao_collect_steps_rules(tail(steps), lacc1, sacc1)
    }
}

/// Collect used law and step names across a list of structured proof certificates.
pub fn xao_pcert_list_collect_rules(pcs: Val, laws_acc: Val, steps_acc: Val) -> Val {
    if pcs.is_none() {
        (laws_acc, steps_acc)
    } else {
        let (l1, s1) = xao_pcert_collect_rules(head(pcs), laws_acc, steps_acc);
        xao_pcert_list_collect_rules(tail(pcs), l1, s1)
    }
}

/// Collect used law and step names from per-binding proof certificates.
pub fn xao_bcerts_collect_rules(bcerts: Val, laws_acc: Val, steps_acc: Val) -> Val {
    if bcerts.is_none() {
        (laws_acc, steps_acc)
    } else {
        let bc = head(bcerts);
        if bc.is_none() {
            xao_bcerts_collect_rules(tail(bcerts), laws_acc, steps_acc)
        } else {
            let (l1, s1) = xao_pcert_collect_rules(al_at(bc, 3), laws_acc, steps_acc);
            xao_bcerts_collect_rules(tail(bcerts), l1, s1)
        }
    }
}

/// Recursively traverse a structured proof certificate (steps, let, let*, app, opaque) to list used rules.
pub fn xao_pcert_collect_rules(pc: Val, laws_acc: Val, steps_acc: Val) -> Val {
    if pc.is_none() {
        (laws_acc, steps_acc)
    } else {
        let tag = al_at(pc, 0);
        if al_eq(tag, sym("steps")) {
            xao_collect_steps_rules(al_at(pc, 1), laws_acc, steps_acc)
        } else if (al_eq(tag, sym("let*")) || al_eq(tag, sym("let"))) {
            let (l1, s1) = xao_bcerts_collect_rules(al_at(pc, 1), laws_acc, steps_acc);
            xao_pcert_collect_rules(al_at(pc, 2), l1, s1)
        } else if al_eq(tag, sym("app")) {
            let (l1, s1) = xao_pcert_list_collect_rules(al_at(pc, 4), laws_acc, steps_acc);
            xao_collect_steps_rules(al_at(pc, 5), l1, s1)
        } else if al_eq(tag, sym("opaque")) {
            xao_pcert_list_collect_rules(al_at(pc, 1), laws_acc, steps_acc)
        } else {
            (laws_acc, steps_acc)
        }
    }
}

/// Aggregate all law and step names used across every certified defun record for the Lean 4 manifest.
pub fn xao_collect_crecs_rules(crecs: Val, laws_acc: Val, steps_acc: Val) -> Val {
    if crecs.is_none() {
        (reverse(laws_acc), reverse(steps_acc))
    } else {
        let rec = head(crecs);
        let (l1, s1) = xao_pcert_list_collect_rules(al_at(rec, 5), laws_acc, steps_acc);
        xao_collect_crecs_rules(tail(crecs), l1, s1)
    }
}

/// Insert the declared built-in law names into a linear lookup map.
pub fn xao_builtin_law_names_map_loop(names: XaoSymList, m: XaoUniqSymSet) -> XaoUniqSymSet {
    if names.is_none() {
        m
    } else {
        xao_builtin_law_names_map_loop(tail(names), map_put(m, head(names), true))
    }
}

/// Build the membership map of kernel-certified built-in law names without recompiling the law suite.
pub fn xao_builtin_law_names_map() -> XaoSymSet {
    xao_builtin_law_names_map_loop(xao_builtin_law_names(), HashMap::new())
}

/// Map each Alien operator supported by AlienOptRules to its arity and Lean 4 evaluator function name.
pub fn xao_cert_op_info(op: Val) -> Val {
    let __xar_case_k = op;
    if __xar_case_k == sym("+") {
        cons(2, "evalAdd")
    } else if __xar_case_k == sym("-") {
        cons(2, "evalSub")
    } else if __xar_case_k == sym("*") {
        cons(2, "evalMul")
    } else if __xar_case_k == sym("fx+") {
        cons(2, "evalFxAdd")
    } else if __xar_case_k == sym("fx-") {
        cons(2, "evalFxSub")
    } else if __xar_case_k == sym("fx*") {
        cons(2, "evalFxMul")
    } else if __xar_case_k == sym("fxand") {
        cons(2, "evalFxAnd")
    } else if __xar_case_k == sym("fxor") {
        cons(2, "evalFxOr")
    } else if __xar_case_k == sym("fxxor") {
        cons(2, "evalFxXor")
    } else if __xar_case_k == sym("fxshl") {
        cons(2, "evalFxShl")
    } else if __xar_case_k == sym("fxshr") {
        cons(2, "evalFxShr")
    } else if __xar_case_k == sym("fx<") {
        cons(2, "evalFxLt")
    } else if __xar_case_k == sym("fx>") {
        cons(2, "evalFxGt")
    } else if __xar_case_k == sym("fx<=") {
        cons(2, "evalFxLe")
    } else if __xar_case_k == sym("fx>=") {
        cons(2, "evalFxGe")
    } else if __xar_case_k == sym("fx=") {
        cons(2, "evalFxEq")
    } else if __xar_case_k == sym("<") {
        cons(2, "evalLt")
    } else if __xar_case_k == sym(">") {
        cons(2, "evalGt")
    } else if __xar_case_k == sym("<=") {
        cons(2, "evalLe")
    } else if __xar_case_k == sym(">=") {
        cons(2, "evalGe")
    } else if __xar_case_k == sym("=") {
        cons(2, "evalNumEq")
    } else if __xar_case_k == sym("equal") {
        cons(2, "evalEqual")
    } else if __xar_case_k == sym("not") {
        cons(1, "evalNot")
    } else if __xar_case_k == sym("null") {
        cons(1, "evalNull")
    } else if __xar_case_k == sym("pairp") {
        cons(1, "evalPairp")
    } else if __xar_case_k == sym("numberp") {
        cons(1, "evalNumberp")
    } else if __xar_case_k == sym("car") {
        cons(1, "evalCar")
    } else if __xar_case_k == sym("cdr") {
        cons(1, "evalCdr")
    } else if __xar_case_k == sym("reverse") {
        cons(1, "evalReverse")
    } else if __xar_case_k == sym("cons") {
        cons(2, "evalCons")
    } else if __xar_case_k == sym("append") {
        cons(2, "evalAppend")
    } else if __xar_case_k == sym("and") {
        cons(2, "evalAnd")
    } else if __xar_case_k == sym("or") {
        cons(2, "evalOr")
    } else if __xar_case_k == sym("if") {
        cons(3, "evalIf")
    } else {
        None
    }
}

/// Verify that every argument expression lies within the Lean 4 certificateable fragment.
pub fn xao_cert_expr_list_ok_p(args: Val, vmap: Val, shadow: Val) -> Val {
    if args.is_none() {
        true
    } else if al_truthy(&(xao_cert_expr_ok_p(head(args), vmap, shadow))) {
        xao_cert_expr_list_ok_p(tail(args), vmap, shadow)
    } else {
        None
    }
}

/// Validate let/let* bindings for Lean 4 certificate emission while updating bound-variable and shadow maps.
pub fn xao_cert_let_binds_ok_p(binds: Val, vmap: Val, shadow: Val, seq_p: Val, vmap_out: Val, shadow_out: Val) -> Val {
    if binds.is_none() {
        (true, vmap_out, shadow_out)
    } else {
        let b = head(binds);
        if (!(pairp(b) && al_truthy(&(xao_list_len_eq(b, 2))))) {
            (None, vmap_out, shadow_out)
        } else {
            let vs = xao_bind_var_sym(b);
            if (vs.is_none() ||
                al_eq(vs, sym("__xa_nil_sym")) ||
                (!(al_truthy(&(xao_cert_expr_ok_p(head(tail(b)), vmap, shadow)))))) {
                (None, vmap_out, shadow_out)
            } else {
                let vm1 = map_put(vmap_out, vs, true);
                let sh1 = map_put(shadow_out, vs, true);
                if al_truthy(&(seq_p)) {
                    xao_cert_let_binds_ok_p(tail(binds), vm1, sh1, true, vm1, sh1)
                } else {
                    xao_cert_let_binds_ok_p(tail(binds), vmap, shadow, None, vm1, sh1)
                }
            }
        }
    }
}

/// Check whether an expression can be faithfully translated into AlienOptRules Lean 4 terms.
pub fn xao_cert_expr_ok_p(expr: Val, vmap: Val, shadow: Val) -> Val {
    if expr.is_none() {
        (!shadow.contains_key(sym("__xa_nil_sym")))
    } else if al_eq(expr, true) {
        (!shadow.contains_key(true))
    } else if al_truthy(&(xao_int_lit_p(expr))) {
        true
    } else if symbolp(expr) {
        vmap.contains_key(expr)
    } else if (!(pairp(expr) && al_truthy(&(xao_proper_list_p(expr))) && symbolp(head(expr)))) {
        None
    } else {
        let hd = head(expr);
        let args = tail(expr);
        if ((al_eq(hd, sym("let")) || al_eq(hd, sym("let*"))) &&
            al_truthy(&(xao_list_len_eq(expr, 3))) &&
            al_truthy(&(xao_proper_list_p(head(tail(expr)))))) {
            let (ok, vm2, sh2) = xao_cert_let_binds_ok_p(head(tail(expr)), vmap, shadow, al_eq(hd, sym("let*")), vmap, shadow);
            (if al_truthy(&(ok)) { xao_cert_expr_ok_p(nth(2, expr), vm2, sh2) } else { None })
        } else if shadow.contains_key(hd) {
            None
        } else if al_eq(hd, sym("list")) {
            xao_cert_expr_list_ok_p(args, vmap, shadow)
        } else {
            let info = xao_cert_op_info(hd);
            if (!info.is_none()) {
                if al_truthy(&(xao_list_len_eq(args, head(info)))) {
                    xao_cert_expr_list_ok_p(args, vmap, shadow)
                } else {
                    None
                }
            } else {
                None
            }
        }
    }
}

/// Check that a single Lean certificate rewrite step replays cleanly at root or via valid single-argument congruence under `tctx`.
// local
fn xao_cert_one_step_replays_p(sfrom: Val, sto: Val, srule: Val, sdir: Val, vmap: Val, shadow: Val, int_vars: Val, law_map: Val, tctx: Val) -> bool {
    let vshadow = xao_shadow_add_syms(map_keys(vmap), shadow);
    if (sfrom == sto) {
        true
    } else if ((!law_map.is_none()) &&
        al_truthy(&(xao_verify_root_step_k_ctx(
            sfrom,
            sto,
            srule,
            sdir,
            law_map,
            None,
            vshadow,
            int_vars,
            sym("untyped"),
            tctx
        )))) {
        true
    } else if (!(pairp(sfrom) &&
        pairp(sto) &&
        symbolp(head(sfrom)) &&
        al_eq(head(sfrom), head(sto)) &&
        al_truthy(&(xao_proper_list_p(tail(sfrom)))) &&
        al_truthy(&(xao_proper_list_p(tail(sto)))) &&
        (xao_proper_list_len(tail(sfrom)) == xao_proper_list_len(tail(sto))))) {
        None
    } else {
        let a1 = tail(sfrom);
        let a2 = tail(sto);
        let sdiff = xao_find_single_diff_loop(a1, a2, None);
        if sdiff.is_none() {
            None
        } else {
            let didx = xao_find_diff_idx_loop(a1, a2, 0);
            if (didx < 0) {
                None
            } else {
                xao_cert_one_step_replays_p(nth(didx, a1), nth(didx, a2), srule, sdir, vmap, vshadow, int_vars, law_map, tctx)
            }
        }
    }
}

/// Verify that every step in a proof chain uses only built-in/const-fold rules, certificateable terms, and replays under `tctx`.
// local
fn xao_cert_steps_ok_p_ctx(steps: Val, vmap: Val, shadow: Val, int_vars: Val, law_map: Val, bmap: Val, tctx: Val) -> Val {
    if steps.is_none() {
        true
    } else {
        let st = head(steps);
        let sfrom = nth(0, st);
        let sto = nth(1, st);
        let srule = nth(2, st);
        let sdir = nth(3, st);
        if ((al_eq(srule, sym("const-fold")) || bmap.contains_key(srule)) &&
            al_truthy(&(xao_cert_expr_ok_p(sfrom, vmap, shadow))) &&
            al_truthy(&(xao_cert_expr_ok_p(sto, vmap, shadow))) &&
            (law_map.is_none() ||
                al_truthy(&(xao_cert_one_step_replays_p(sfrom, sto, srule, sdir, vmap, shadow, int_vars, law_map, tctx))))) {
            xao_cert_steps_ok_p_ctx(tail(steps), vmap, shadow, int_vars, law_map, bmap, tctx)
        } else {
            None
        }
    }
}

/// Verify per-argument proof certificates for a bottom-up optimized operator application under `tctx`.
// local
fn xao_cert_arg_pcerts_ok_p_ctx(origs: Val, opts: Val, pcs: Val, vmap: Val, shadow: Val, int_vars: Val, law_map: Val, bmap: Val, tctx: Val) -> Val {
    if (origs.is_none() && opts.is_none() && pcs.is_none()) {
        true
    } else if (origs.is_none() || opts.is_none() || pcs.is_none()) {
        None
    } else {
        if al_truthy(&(xao_cert_pcert_ok_p_ctx(head(origs), head(opts), head(pcs), vmap, shadow, int_vars, law_map, bmap, tctx))) {
            xao_cert_arg_pcerts_ok_p_ctx(tail(origs), tail(opts), tail(pcs), vmap, shadow, int_vars, law_map, bmap, tctx)
        } else {
            None
        }
    }
}

/// Verify binding RHS proof certificates for a let or let* form under `tctx`, tracking `int-vars` for step replay.
// local
fn xao_cert_bcerts_ok_p_ctx(bcerts: Val, vmap: Val, shadow: Val, eval_iv: Val, seq_p: Val, vmap_out: Val, shadow_out: Val, iv_out: Val, law_map: Val, bmap: Val, tctx: Val) -> Val {
    if bcerts.is_none() {
        (true, vmap_out, shadow_out, iv_out)
    } else {
        let bc = head(bcerts);
        if bc.is_none() {
            (None, vmap_out, shadow_out, iv_out)
        } else {
            let vs = al_at(bc, 0);
            let ro = al_at(bc, 1);
            let rn = al_at(bc, 2);
            let rp = al_at(bc, 3);
            if (vs.is_none() ||
                al_eq(vs, sym("__xa_nil_sym")) ||
                (!(al_truthy(&(xao_cert_pcert_ok_p_ctx(ro, rn, rp, vmap, shadow, eval_iv, law_map, bmap, tctx)))))) {
                (None, vmap_out, shadow_out, iv_out)
            } else {
                let vm1 = map_put(vmap_out, vs, true);
                let sh1 = map_put(shadow_out, vs, true);
                let blhs = al_vec_get_or(bc, 4, vs);
                let iv1 = (if eval_iv.is_none() { iv_out } else { (if al_truthy(&(seq_p)) { xao_bind_update_intvars_ctx(vec![blhs, rn], shadow, eval_iv, tctx) } else { xao_bind_update_intvars_into_ctx(vec![blhs, rn], shadow, eval_iv, iv_out, tctx) }) });
                if al_truthy(&(seq_p)) {
                    xao_cert_bcerts_ok_p_ctx(tail(bcerts), vm1, sh1, iv1, true, vm1, sh1, iv1, law_map, bmap, tctx)
                } else {
                    xao_cert_bcerts_ok_p_ctx(tail(bcerts), vmap, shadow, eval_iv, None, vm1, sh1, iv1, law_map, bmap, tctx)
                }
            }
        }
    }
}

/// Decide whether a structured proof certificate can be emitted as a complete sorry-free Lean 4 proof under `tctx`.
// local
fn xao_cert_pcert_ok_p_ctx(orig: Val, opt: Val, pcert: Val, vmap: Val, shadow: Val, int_vars: Val, law_map: Val, bmap: Val, tctx: Val) -> Val {
    if pcert.is_none() {
        (if (orig == opt) { xao_cert_expr_ok_p(orig, vmap, shadow) } else { None })
    } else {
        let tag = al_at(pcert, 0);
        if al_eq(tag, sym("steps")) {
            if al_truthy(&(xao_cert_expr_ok_p(orig, vmap, shadow))) {
                if al_truthy(&(xao_cert_expr_ok_p(opt, vmap, shadow))) {
                    xao_cert_steps_ok_p_ctx(al_at(pcert, 1), vmap, shadow, int_vars, law_map, bmap, tctx)
                } else {
                    None
                }
            } else {
                None
            }
        } else if (al_eq(tag, sym("let*")) || al_eq(tag, sym("let"))) {
            if pairp(orig) {
                if pairp(opt) {
                    if al_truthy(&(xao_list_len_eq(orig, 3))) {
                        if al_truthy(&(xao_list_len_eq(opt, 3))) {
                            {
                                let (ok, vm2, sh2, iv2) = xao_cert_bcerts_ok_p_ctx(al_at(pcert, 1), vmap, shadow, int_vars, al_eq(tag, sym("let*")), vmap, shadow, int_vars, law_map, bmap, tctx);
                                if al_truthy(&(ok)) {
                                    xao_cert_pcert_ok_p_ctx(nth(2, orig), nth(2, opt), al_at(pcert, 2), vm2, sh2, iv2, law_map, bmap, tctx)
                                } else {
                                    None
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
            }
        } else if al_eq(tag, sym("app")) {
            if al_truthy(&(xao_cert_expr_ok_p(orig, vmap, shadow))) {
                if al_truthy(&(xao_cert_expr_ok_p(opt, vmap, shadow))) {
                    if al_truthy(&(xao_cert_arg_pcerts_ok_p_ctx(al_at(pcert, 2), al_at(pcert, 3), al_at(pcert, 4), vmap, shadow, int_vars, law_map, bmap, tctx))) {
                        xao_cert_steps_ok_p_ctx(al_at(pcert, 5), vmap, shadow, int_vars, law_map, bmap, tctx)
                    } else {
                        None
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
}

/// Return true if an inferred Lean 4 semantic predicate guarantees trap-free totality.
pub fn xao_pred_is_total_p(pk: Val) -> Val {
    (
        al_eq(pk, sym("tfix")) ||
        (al_eq(pk, sym("tint")) || (al_eq(pk, sym("tlist")) || al_eq(pk, sym("total"))))
    )
}

/// Return true if an inferred Lean 4 semantic predicate guarantees an integer result when ok.
pub fn xao_pred_is_int_p(pk: Val) -> Val {
    (
        al_eq(pk, sym("tfix")) ||
        (al_eq(pk, sym("tint")) || (al_eq(pk, sym("fix")) || al_eq(pk, sym("int"))))
    )
}

/// Return true if an inferred Lean 4 semantic predicate guarantees a total integer result.
pub fn xao_pred_is_tint_p(pk: Val) -> Val {
    (al_eq(pk, sym("tfix")) || al_eq(pk, sym("tint")))
}

/// Return true if an inferred Lean 4 semantic predicate guarantees a 61-bit fixnum result when ok.
pub fn xao_pred_is_fix_p(pk: Val) -> Val {
    (al_eq(pk, sym("tfix")) || al_eq(pk, sym("fix")))
}

/// Return true if an inferred Lean 4 semantic predicate guarantees a list result when ok.
pub fn xao_pred_is_list_p(pk: Val) -> Val {
    (al_eq(pk, sym("tlist")) || al_eq(pk, sym("list")))
}

/// Join two branch predicates across an if-expression, preserving totality only when condition and both branches are total.
pub fn xao_pred_join(p1: Val, p2: Val, c_total: Val) -> Val {
    if (al_truthy(&(c_total)) && al_eq(p1, sym("tfix")) && al_eq(p2, sym("tfix"))) {
        sym("tfix")
    } else if (al_truthy(&(xao_pred_is_fix_p(p1))) && al_truthy(&(xao_pred_is_fix_p(p2)))) {
        sym("fix")
    } else if (al_truthy(&(c_total)) &&
        al_truthy(&(xao_pred_is_tint_p(p1))) &&
        al_truthy(&(xao_pred_is_tint_p(p2)))) {
        sym("tint")
    } else if (al_truthy(&(xao_pred_is_int_p(p1))) && al_truthy(&(xao_pred_is_int_p(p2)))) {
        sym("int")
    } else if (al_truthy(&(c_total)) && al_eq(p1, sym("tlist")) && al_eq(p2, sym("tlist"))) {
        sym("tlist")
    } else if (al_truthy(&(xao_pred_is_list_p(p1))) && al_truthy(&(xao_pred_is_list_p(p2)))) {
        sym("list")
    } else if (al_truthy(&(c_total)) &&
        al_truthy(&(xao_pred_is_total_p(p1))) &&
        al_truthy(&(xao_pred_is_total_p(p2)))) {
        sym("total")
    } else {
        None
    }
}

/// Check that every argument expression infers a total Lean 4 semantic predicate.
pub fn xao_cert_all_total_p(args: Val, pmap: Val, shadow: Val) -> Val {
    if args.is_none() {
        true
    } else if al_truthy(&(xao_pred_is_total_p(xao_cert_infer_pred(head(args), pmap, shadow)))) {
        xao_cert_all_total_p(tail(args), pmap, shadow)
    } else {
        None
    }
}

/// Infer the strongest AlienOptRules result predicate (tfix/fix/tint/int/tlist/list/total) for let-binding proof hygiene.
pub fn xao_cert_infer_pred(expr: Val, pmap: XaoSymAnyMap, shadow: XaoShadowSet) -> Val {
    if expr.is_none() {
        if shadow.contains_key(sym("__xa_nil_sym")) {
            None
        } else {
            sym("tlist")
        }
    } else if al_eq(expr, true) {
        if shadow.contains_key(true) {
            None
        } else {
            sym("total")
        }
    } else if al_truthy(&(xao_int_lit_p(expr))) {
        if al_truthy(&(xao_fixnum_fits(expr))) {
            sym("tfix")
        } else {
            sym("tint")
        }
    } else if symbolp(expr) {
        al_map_get_or(pmap, expr, None)
    } else if (!(pairp(expr) && al_truthy(&(xao_proper_list_p(expr))) && symbolp(head(expr)))) {
        None
    } else {
        let op = head(expr);
        let args = tail(expr);
        if shadow.contains_key(op) {
            None
        } else if al_truthy(&(xao_fix_op_p(op))) {
            if al_truthy(&(xao_list_len_eq(args, 2))) {
                if (al_eq(xao_cert_infer_pred(nth(0, args), pmap, shadow), sym("tfix")) &&
                    al_eq(xao_cert_infer_pred(nth(1, args), pmap, shadow), sym("tfix"))) {
                    sym("tfix")
                } else {
                    sym("fix")
                }
            } else {
                None
            }
        } else if (al_eq(op, sym("+")) || al_eq(op, sym("-")) || al_eq(op, sym("*"))) {
            if al_truthy(&(xao_list_len_eq(args, 2))) {
                let p0 = xao_cert_infer_pred(nth(0, args), pmap, shadow);
                let p1 = xao_cert_infer_pred(nth(1, args), pmap, shadow);
                if (al_truthy(&(xao_pred_is_tint_p(p0))) && al_truthy(&(xao_pred_is_tint_p(p1)))) {
                    sym("tint")
                } else if (al_truthy(&(xao_pred_is_int_p(p0))) && al_truthy(&(xao_pred_is_int_p(p1)))) {
                    sym("int")
                } else {
                    None
                }
            } else {
                None
            }
        } else if al_eq(op, sym("list")) {
            if al_truthy(&(xao_cert_all_total_p(args, pmap, shadow))) {
                sym("tlist")
            } else {
                sym("list")
            }
        } else if (al_eq(op, sym("cons")) && al_truthy(&(xao_list_len_eq(args, 2)))) {
            let pa = xao_cert_infer_pred(nth(0, args), pmap, shadow);
            let pd = xao_cert_infer_pred(nth(1, args), pmap, shadow);
            if (al_truthy(&(xao_pred_is_total_p(pa))) && al_eq(pd, sym("tlist"))) {
                sym("tlist")
            } else if al_truthy(&(xao_pred_is_list_p(pd))) {
                sym("list")
            } else if (al_truthy(&(xao_pred_is_total_p(pa))) && al_truthy(&(xao_pred_is_total_p(pd)))) {
                sym("total")
            } else {
                None
            }
        } else if (al_eq(op, sym("reverse")) && al_truthy(&(xao_list_len_eq(args, 1)))) {
            if al_truthy(&(xao_pred_is_total_p(xao_cert_infer_pred(nth(0, args), pmap, shadow)))) {
                sym("tlist")
            } else {
                sym("list")
            }
        } else if (al_eq(op, sym("append")) && al_truthy(&(xao_list_len_eq(args, 2)))) {
            let pa = xao_cert_infer_pred(nth(0, args), pmap, shadow);
            let pb = xao_cert_infer_pred(nth(1, args), pmap, shadow);
            if (al_truthy(&(xao_pred_is_total_p(pa))) && al_eq(pb, sym("tlist"))) {
                sym("tlist")
            } else if al_truthy(&(xao_pred_is_list_p(pb))) {
                sym("list")
            } else if (al_truthy(&(xao_pred_is_total_p(pa))) && al_truthy(&(xao_pred_is_total_p(pb)))) {
                sym("total")
            } else {
                None
            }
        } else if (al_eq(op, sym("if")) && al_truthy(&(xao_list_len_eq(args, 3)))) {
            xao_pred_join(xao_cert_infer_pred(nth(1, args), pmap, shadow), xao_cert_infer_pred(nth(2, args), pmap, shadow), xao_pred_is_total_p(xao_cert_infer_pred(nth(0, args), pmap, shadow)))
        } else if ((al_eq(op, sym("not")) ||
                al_eq(op, sym("null")) ||
                al_eq(op, sym("pairp")) ||
                al_eq(op, sym("numberp"))) &&
            al_truthy(&(xao_list_len_eq(args, 1)))) {
            if al_truthy(&(xao_pred_is_total_p(xao_cert_infer_pred(nth(0, args), pmap, shadow)))) {
                sym("total")
            } else {
                None
            }
        } else if ((al_eq(op, sym("and")) || al_eq(op, sym("or")) || al_eq(op, sym("equal"))) &&
            al_truthy(&(xao_list_len_eq(args, 2)))) {
            if (al_truthy(&(xao_pred_is_total_p(xao_cert_infer_pred(nth(0, args), pmap, shadow)))) &&
                al_truthy(&(xao_pred_is_total_p(xao_cert_infer_pred(nth(1, args), pmap, shadow))))) {
                sym("total")
            } else {
                None
            }
        } else if (al_truthy(&(xao_total_cmp_fix_op_p(op))) && al_truthy(&(xao_list_len_eq(args, 2)))) {
            if (al_eq(xao_cert_infer_pred(nth(0, args), pmap, shadow), sym("tfix")) &&
                al_eq(xao_cert_infer_pred(nth(1, args), pmap, shadow), sym("tfix"))) {
                sym("total")
            } else {
                None
            }
        } else if (al_truthy(&(xao_total_cmp_int_op_p(op))) && al_truthy(&(xao_list_len_eq(args, 2)))) {
            if (al_truthy(&(xao_pred_is_tint_p(xao_cert_infer_pred(nth(0, args), pmap, shadow)))) &&
                al_truthy(&(xao_pred_is_tint_p(xao_cert_infer_pred(nth(1, args), pmap, shadow))))) {
                sym("total")
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Map an internal semantic predicate tag to its Lean 4 predicate name in AlienOptRules.
pub fn xao_cert_pred_lean_name(pk: Val) -> Val {
    let __xar_case_k = pk;
    if __xar_case_k == sym("tfix") {
        "isTotalFixRes"
    } else if __xar_case_k == sym("fix") {
        "isFixRes"
    } else if __xar_case_k == sym("tint") {
        "isTotalIntRes"
    } else if __xar_case_k == sym("int") {
        "isIntRes"
    } else if __xar_case_k == sym("tlist") {
        "isTotalListRes"
    } else if __xar_case_k == sym("list") {
        "isListRes"
    } else if __xar_case_k == sym("total") {
        "isTotalRes"
    } else {
        None
    }
}

/// Emit Lean 4 AlienOptRules evaluation terms for a list of call arguments.
pub fn xao_emit_cert_args(args: Vec<Val>, vmap: XaoSymStrMap, ctr: i64, acc: XaoStrList) -> (XaoStrList, i64) {
    if args.is_none() {
        (reverse(acc), ctr)
    } else {
        let (s, c1) = xao_emit_cert_expr(head(args), vmap, ctr);
        xao_emit_cert_args(tail(args), vmap, c1, cons(s, acc))
    }
}

/// Emit nested evalCons / (.ok .nil) Lean 4 terms for a (list ...) expression.
pub fn xao_emit_cert_list_elems(elems: Vec<Val>, vmap: XaoSymStrMap, ctr: i64) -> (String, i64) {
    if elems.is_none() {
        ("(.ok .nil)", ctr)
    } else {
        let (sh, c1) = xao_emit_cert_expr(head(elems), vmap, ctr);
        let (st, c2) = xao_emit_cert_list_elems(tail(elems), vmap, c1);
        (concat("(evalCons ", sh, " ", st, ")"), c2)
    }
}

/// Emit nested evalLet Lean 4 terms for sequential let* bindings with fresh _lv_ binders.
pub fn xao_emit_cert_letstar(binds: Vec<Val>, body: Val, vmap: XaoSymStrMap, ctr: i64) -> (String, i64) {
    if binds.is_none() {
        xao_emit_cert_expr(body, vmap, ctr)
    } else {
        let b = head(binds);
        let vs = xao_bind_var_sym(b);
        let lid = concat("_lv_", ctr.to_string());
        let (rs, c1) = xao_emit_cert_expr(head(tail(b)), vmap, al_wrap((ctr + 1)));
        let (bs, c2) = xao_emit_cert_letstar(tail(binds), body, map_put(vmap, vs, concat("(.ok ", lid, ")")), c1);
        (concat("(evalLet ", rs, " (fun ", lid, " => ", bs, "))"), c2)
    }
}

/// Emit nested evalLet Lean 4 terms for parallel let bindings evaluating all RHSes in the outer env.
pub fn xao_emit_cert_let(binds: Vec<Val>, body: Val, eval_vmap: XaoSymStrMap, body_vmap: XaoSymStrMap, ctr: i64) -> (String, i64) {
    if binds.is_none() {
        xao_emit_cert_expr(body, body_vmap, ctr)
    } else {
        let b = head(binds);
        let vs = xao_bind_var_sym(b);
        let lid = concat("_lv_", ctr.to_string());
        let (rs, c1) = xao_emit_cert_expr(head(tail(b)), eval_vmap, al_wrap((ctr + 1)));
        let (bs, c2) = xao_emit_cert_let(tail(binds), body, eval_vmap, map_put(body_vmap, vs, concat("(.ok ", lid, ")")), c1);
        (concat("(evalLet ", rs, " (fun ", lid, " => ", bs, "))"), c2)
    }
}

/// Translate a certificateable Alien expression into its AlienOptRules Lean 4 evaluation term.
pub fn xao_emit_cert_expr(expr: Val, vmap: XaoSymStrMap, ctr: i64) -> (String, i64) {
    if expr.is_none() {
        ("(.ok .nil)", ctr)
    } else if al_eq(expr, true) {
        ("(.ok .tVal)", ctr)
    } else if al_truthy(&(xao_int_lit_p(expr))) {
        if al_truthy(&(xao_fixnum_fits(expr))) {
            (concat("(.ok (ofFix ", xao_lean_int(expr), "))"), ctr)
        } else {
            (concat("(.ok (ofInt ", xao_lean_int(expr), "))"), ctr)
        }
    } else if symbolp(expr) {
        (vmap.get(expr), ctr)
    } else if pairp(expr) {
        let hd = head(expr);
        let args = tail(expr);
        if al_eq(hd, sym("let*")) {
            xao_emit_cert_letstar(head(args), head(tail(args)), vmap, ctr)
        } else if al_eq(hd, sym("let")) {
            xao_emit_cert_let(head(args), head(tail(args)), vmap, vmap, ctr)
        } else if al_eq(hd, sym("list")) {
            xao_emit_cert_list_elems(args, vmap, ctr)
        } else {
            let info = xao_cert_op_info(hd);
            let (astrs, c1) = xao_emit_cert_args(args, vmap, ctr, None);
            (concat("(", tail(info), " ", xao_join(astrs, " "), ")"), c1)
        }
    } else {
        ("(.ok .nil)", ctr)
    }
}

/// Emit the Lean 4 tactic proving one root rewrite step (decide for const-fold, or apply law_*_sound).
pub fn xao_emit_cert_root_step(srule: Symbol, sdir: Symbol, law_map: XaoLawMap) -> String {
    if al_eq(srule, sym("const-fold")) {
        "decide"
    } else {
        let law = law_map.get(srule);
        let thm = concat("law_", xao_lean_law_ident(srule), "_sound");
        let reqs = (if al_eq(sdir, sym("bwd")) { xao_law_bwd_reqs(law) } else { xao_law_fwd_reqs(law) });
        let pfx = (if al_eq(sdir, sym("bwd")) { "symm; apply " } else { "apply " });
        if reqs.is_none() {
            concat(pfx, thm)
        } else {
            concat(pfx, thm, " <;> opt_guard")
        }
    }
}

/// Return the 0-based index of the first differing element between two lists, or -1 if identical.
pub fn xao_find_diff_idx_loop<A>(xs: Vec<A>, ys: Vec<A>, idx: i64) -> i64 {
    if (xs.is_none() || ys.is_none()) {
        -1
    } else if (head(xs) == head(ys)) {
        xao_find_diff_idx_loop(tail(xs), tail(ys), al_wrap((idx + 1)))
    } else {
        idx
    }
}

/// Emit Lean 4 call arguments with a single argument slot replaced by a congruence hole variable.
pub fn xao_emit_cert_args_with_hole(args: Val, idx: Val, cur: Val, hole_str: Val, vmap: Val, ctr: Val, acc: Val) -> Val {
    if args.is_none() {
        (reverse(acc), ctr)
    } else if (cur == idx) {
        xao_emit_cert_args_with_hole(tail(args), idx, al_wrap((cur + 1)), hole_str, vmap, ctr, cons(hole_str, acc))
    } else {
        let (s, c1) = xao_emit_cert_expr(head(args), vmap, ctr);
        xao_emit_cert_args_with_hole(tail(args), idx, al_wrap((cur + 1)), hole_str, vmap, c1, cons(s, acc))
    }
}

/// Emit nested evalCons Lean 4 terms with one list element replaced by a congruence hole variable.
pub fn xao_emit_cert_list_with_hole(args: Val, idx: Val, cur: Val, hole_str: Val, vmap: Val, ctr: Val) -> Val {
    if args.is_none() {
        ("(.ok .nil)", ctr)
    } else if (cur == idx) {
        let (st, c1) = xao_emit_cert_list_with_hole(tail(args), idx, al_wrap((cur + 1)), hole_str, vmap, ctr);
        (concat("(evalCons ", hole_str, " ", st, ")"), c1)
    } else {
        let (sh, c1) = xao_emit_cert_expr(head(args), vmap, ctr);
        let (st, c2) = xao_emit_cert_list_with_hole(tail(args), idx, al_wrap((cur + 1)), hole_str, vmap, c1);
        (concat("(evalCons ", sh, " ", st, ")"), c2)
    }
}

/// Emit the single-hole Lean 4 context lambda body for congrArg congruence lifting.
pub fn xao_emit_cert_ctx_hole(op: Val, args: Val, idx: Val, vmap: Val, ctr: Val) -> Val {
    if al_eq(op, sym("list")) {
        xao_emit_cert_list_with_hole(args, idx, 0, "_xa_hole", vmap, ctr)
    } else {
        let info = xao_cert_op_info(op);
        let (astrs, c1) = xao_emit_cert_args_with_hole(args, idx, 0, "_xa_hole", vmap, ctr, None);
        (concat("(", tail(info), " ", xao_join(astrs, " "), ")"), c1)
    }
}

/// Emit a Lean 4 tactic proof for one equational rewrite step under `tctx`, wrapping single-arg nested edits in congrArg.
// local
fn xao_emit_cert_one_step_ctx(sfrom: Val, sto: Val, srule: Val, sdir: Val, vmap: Val, shadow: Val, int_vars: Val, law_map: Val, tctx: Val, ctr: Val) -> Val {
    let vshadow = xao_shadow_add_syms(map_keys(vmap), shadow);
    if (sfrom == sto) {
        ("rfl", ctr)
    } else if al_truthy(&(xao_verify_root_step_k_ctx(
        sfrom,
        sto,
        srule,
        sdir,
        law_map,
        None,
        vshadow,
        int_vars,
        sym("untyped"),
        tctx
    ))) {
        (xao_emit_cert_root_step(srule, sdir, law_map), ctr)
    } else if (!(pairp(sfrom) && pairp(sto) && symbolp(head(sfrom)) && al_eq(head(sfrom), head(sto)))) {
        ("rfl", ctr)
    } else {
        let op = head(sfrom);
        let a1 = tail(sfrom);
        let a2 = tail(sto);
        let didx = xao_find_diff_idx_loop(a1, a2, 0);
        if (didx < 0) {
            ("rfl", ctr)
        } else {
            let (ctx_s, c1) = xao_emit_cert_ctx_hole(op, a1, didx, vmap, ctr);
            let (sub_t, c2) = xao_emit_cert_one_step_ctx(nth(didx, a1), nth(didx, a2), srule, sdir, vmap, vshadow, int_vars, law_map, tctx, c1);
            (concat("exact congrArg (fun _xa_hole => ", ctx_s, ") (by ", sub_t, ")"), c2)
        }
    }
}

/// Accumulate Eq.trans prefixes in order under `tctx`, sharing one closing parenthesis per preceding step.
// local
fn xao_emit_cert_step_chain_loop_ctx(steps: Val, vmap: Val, shadow: Val, int_vars: Val, law_map: Val, tctx: Val, ctr: Val, prefix: XaoStrList, suffix: XaoStrList) -> Val {
    let st = head(steps);
    let from = head(st);
    let to = head(tail(st));
    let rule = head(tail(tail(st)));
    let dir = head(tail(tail(tail(st))));
    if tail(steps).is_none() {
        let (last, c1) = xao_emit_cert_one_step_ctx(from, to, rule, dir, vmap, shadow, int_vars, law_map, tctx, ctr);
        ((if prefix.is_none() { last } else { bytes_concat(xao_rev_append(prefix, cons(last, suffix))) }), c1)
    } else {
        let (mid_s, c1) = xao_emit_cert_expr(to, vmap, ctr);
        let (proof, c2) = xao_emit_cert_one_step_ctx(from, to, rule, dir, vmap, shadow, int_vars, law_map, tctx, c1);
        xao_emit_cert_step_chain_loop_ctx(tail(steps), vmap, shadow, int_vars, law_map, tctx, c2, cons(") (by ", cons(proof, cons(") (by ", cons(mid_s, cons("exact Eq.trans (b := ", prefix))))), cons(")", suffix))
    }
}

/// Chain Lean rewrite steps in one pass under `tctx` without repeatedly copying the remaining proof string.
// local
fn xao_emit_cert_step_chain_ctx(steps: Val, vmap: Val, shadow: Val, int_vars: Val, law_map: Val, tctx: Val, ctr: Val) -> Val {
    if steps.is_none() {
        ("rfl", ctr)
    } else {
        xao_emit_cert_step_chain_loop_ctx(steps, vmap, shadow, int_vars, law_map, tctx, ctr, None, None)
    }
}

/// Replace the nth element of a list (used to step arguments one by one during app congruence proof emission).
pub fn xao_replace_nth_loop<A>(xs: Vec<A>, idx: i64, val: A, cur: i64, acc: Vec<A>) -> Vec<A> {
    if xs.is_none() {
        reverse(acc)
    } else {
        xao_replace_nth_loop(tail(xs), idx, val, al_wrap((cur + 1)), cons((if (cur == idx) { val } else { head(xs) }), acc))
    }
}

/// Emit sequential congrArg + Eq.trans proofs under `tctx` for optimized call arguments followed by outer e-graph steps.
// local
fn xao_emit_cert_app_args_ctx(op: Val, cur_args: Val, arg_opts: Val, arg_pcs: Val, idx: Val, vmap: Val, pmap: Val, shadow: Val, int_vars: Val, law_map: Val, outer_steps: Val, tctx: Val, ctr: Val) -> Val {
    if arg_pcs.is_none() {
        if outer_steps.is_none() {
            ("rfl", ctr)
        } else {
            xao_emit_cert_step_chain_ctx(outer_steps, vmap, shadow, int_vars, law_map, tctx, ctr)
        }
    } else {
        let a_old = nth(idx, cur_args);
        let a_new = head(arg_opts);
        let apc = head(arg_pcs);
        if (a_old == a_new) {
            xao_emit_cert_app_args_ctx(op, cur_args, tail(arg_opts), tail(arg_pcs), al_wrap((idx + 1)), vmap, pmap, shadow, int_vars, law_map, outer_steps, tctx, ctr)
        } else {
            let next_args = xao_replace_nth_loop(cur_args, idx, a_new, 0, None);
            let (ctx_s, c1) = xao_emit_cert_ctx_hole(op, cur_args, idx, vmap, ctr);
            let (sub_t, c2) = xao_emit_cert_proof_ctx(a_old, a_new, apc, vmap, pmap, shadow, int_vars, law_map, tctx, c1);
            let step_t = concat("exact congrArg (fun _xa_hole => ", ctx_s, ") (by ", sub_t, ")");
            let (rest_t, c3) = xao_emit_cert_app_args_ctx(op, next_args, tail(arg_opts), tail(arg_pcs), al_wrap((idx + 1)), vmap, pmap, shadow, int_vars, law_map, outer_steps, tctx, c2);
            if (rest_t == "rfl") {
                (step_t, c3)
            } else {
                let (mid_s, c4) = xao_emit_cert_expr(cons(op, next_args), vmap, c3);
                (concat("exact Eq.trans (b := ", mid_s, ") (by ", step_t, ") (by ", rest_t, ")"), c4)
            }
        }
    }
}

/// Unconditional AlienOptRules closure lemma for a partial fix (fx ops) or int (generic + - *) predicate, or nil.
pub fn xao_cert_closure_lemma(pk: Val, op: Val) -> Val {
    if al_eq(pk, sym("fix")) {
        let __xar_case_k = op;
        if __xar_case_k == sym("fx+") {
            "isFixRes_evalFxAdd"
        } else if __xar_case_k == sym("fx-") {
            "isFixRes_evalFxSub"
        } else if __xar_case_k == sym("fx*") {
            "isFixRes_evalFxMul"
        } else if __xar_case_k == sym("fxand") {
            "isFixRes_evalFxAnd"
        } else if __xar_case_k == sym("fxor") {
            "isFixRes_evalFxOr"
        } else if __xar_case_k == sym("fxxor") {
            "isFixRes_evalFxXor"
        } else if __xar_case_k == sym("fxshl") {
            "isFixRes_evalFxShl"
        } else if __xar_case_k == sym("fxshr") {
            "isFixRes_evalFxShr"
        } else {
            None
        }
    } else if al_eq(pk, sym("int")) {
        let __xar_case_k = op;
        if __xar_case_k == sym("+") {
            "isIntRes_evalAdd"
        } else if __xar_case_k == sym("-") {
            "isIntRes_evalSub"
        } else if __xar_case_k == sym("*") {
            "isIntRes_evalMul"
        } else {
            None
        }
    } else {
        None
    }
}

/// Tactic proving a let binding's predicate on its optimized RHS: a partial fix/int predicate of a binary fx or generic
/// op uses its unconditional closure lemma directly (opt_guard's depth-first search can time out there).
pub fn xao_cert_let_guard_tactic(pk: Val, rn: Val, shadow: Val) -> String {
    let lem = if (pairp(rn) &&
            symbolp(head(rn)) &&
            al_truthy(&(xao_list_len_eq(rn, 3))) &&
            (!shadow.contains_key(head(rn)))) {
        xao_cert_closure_lemma(pk, head(rn))
    } else {
        None
    };
    if lem.is_none() {
        "opt_guard"
    } else {
        concat("exact ", lem, " _ _")
    }
}

/// Promote a binding RHS predicate to its total counterpart inside evalLet_congr_pred once evaluation succeeds.
pub fn xao_cert_promote_let_pred(pk: Val) -> Val {
    let __xar_case_k = pk;
    if __xar_case_k == sym("tfix") {
        sym("tfix")
    } else if __xar_case_k == sym("fix") {
        sym("tfix")
    } else if __xar_case_k == sym("tint") {
        sym("tint")
    } else if __xar_case_k == sym("int") {
        sym("tint")
    } else if __xar_case_k == sym("tlist") {
        sym("tlist")
    } else if __xar_case_k == sym("list") {
        sym("tlist")
    } else {
        sym("total")
    }
}

/// Emit nested evalLet_congr / evalLet_congr_pred Lean 4 proofs for a sequential let* expression under `tctx`.
// local
fn xao_emit_cert_letstar_proof_ctx(bcerts: Val, orig_body: Val, opt_body: Val, body_pc: Val, vmap: Val, pmap: Val, shadow: Val, int_vars: Val, law_map: Val, tctx: Val, ctr: Val) -> Val {
    if bcerts.is_none() {
        xao_emit_cert_proof_ctx(orig_body, opt_body, body_pc, vmap, pmap, shadow, int_vars, law_map, tctx, ctr)
    } else {
        let bc = head(bcerts);
        let vs = al_at(bc, 0);
        let ro = al_at(bc, 1);
        let rn = al_at(bc, 2);
        let rp = al_at(bc, 3);
        let lid = concat("_lv_", ctr.to_string());
        let hid = concat("_hlv_", ctr.to_string());
        let (rhs_t, c1) = xao_emit_cert_proof_ctx(ro, rn, rp, vmap, pmap, shadow, int_vars, law_map, tctx, al_wrap((ctr + 1)));
        let pk = xao_cert_infer_pred(rn, pmap, shadow);
        let pname = xao_cert_pred_lean_name(pk);
        let vm1 = map_put(vmap, vs, concat("(.ok ", lid, ")"));
        let pm1 = map_put(pmap, vs, xao_cert_promote_let_pred(pk));
        let sh1 = map_put(shadow, vs, true);
        let blhs = al_vec_get_or(bc, 4, vs);
        let iv1 = xao_bind_update_intvars_ctx(vec![blhs, rn], shadow, int_vars, tctx);
        let (rest_t, c2) = xao_emit_cert_letstar_proof_ctx(tail(bcerts), orig_body, opt_body, body_pc, vm1, pm1, sh1, iv1, law_map, tctx, c1);
        if (!pname.is_none()) {
            (concat("exact evalLet_congr_pred (P := ", pname, ") (by ", rhs_t, ") (by ", xao_cert_let_guard_tactic(pk, rn, shadow), ") (fun ", lid, " ", hid, " => by ", rest_t, ")"), c2)
        } else {
            (concat("exact evalLet_congr (by ", rhs_t, ") (fun ", lid, " => by ", rest_t, ")"), c2)
        }
    }
}

/// Emit nested evalLet_congr / evalLet_congr_pred Lean 4 proofs for a parallel let expression under `tctx`.
// local
fn xao_emit_cert_let_proof_ctx(bcerts: Val, orig_body: Val, opt_body: Val, body_pc: Val, eval_vm: Val, eval_pm: Val, eval_sh: Val, eval_iv: Val, body_vm: Val, body_pm: Val, body_sh: Val, body_iv: Val, law_map: Val, tctx: Val, ctr: Val) -> Val {
    if bcerts.is_none() {
        xao_emit_cert_proof_ctx(orig_body, opt_body, body_pc, body_vm, body_pm, body_sh, body_iv, law_map, tctx, ctr)
    } else {
        let bc = head(bcerts);
        let vs = al_at(bc, 0);
        let ro = al_at(bc, 1);
        let rn = al_at(bc, 2);
        let rp = al_at(bc, 3);
        let lid = concat("_lv_", ctr.to_string());
        let hid = concat("_hlv_", ctr.to_string());
        let (rhs_t, c1) = xao_emit_cert_proof_ctx(ro, rn, rp, eval_vm, eval_pm, eval_sh, eval_iv, law_map, tctx, al_wrap((ctr + 1)));
        let pk = xao_cert_infer_pred(rn, eval_pm, eval_sh);
        let pname = xao_cert_pred_lean_name(pk);
        let bvm1 = map_put(body_vm, vs, concat("(.ok ", lid, ")"));
        let bpm1 = map_put(body_pm, vs, xao_cert_promote_let_pred(pk));
        let bsh1 = map_put(body_sh, vs, true);
        let blhs = al_vec_get_or(bc, 4, vs);
        let biv1 = xao_bind_update_intvars_into_ctx(vec![blhs, rn], eval_sh, eval_iv, body_iv, tctx);
        let (rest_t, c2) = xao_emit_cert_let_proof_ctx(tail(bcerts), orig_body, opt_body, body_pc, eval_vm, eval_pm, eval_sh, eval_iv, bvm1, bpm1, bsh1, biv1, law_map, tctx, c1);
        if (!pname.is_none()) {
            (concat("exact evalLet_congr_pred (P := ", pname, ") (by ", rhs_t, ") (by ", xao_cert_let_guard_tactic(pk, rn, eval_sh), ") (fun ", lid, " ", hid, " => by ", rest_t, ")"), c2)
        } else {
            (concat("exact evalLet_congr (by ", rhs_t, ") (fun ", lid, " => by ", rest_t, ")"), c2)
        }
    }
}

/// Dispatch Lean 4 tactic proof generation over structured proof certificates under `tctx`.
// local
fn xao_emit_cert_proof_ctx(orig: Val, opt: Val, pcert: Val, vmap: Val, pmap: Val, shadow: Val, int_vars: Val, law_map: Val, tctx: Val, ctr: Val) -> Val {
    if ((orig == opt) || pcert.is_none()) {
        ("rfl", ctr)
    } else {
        let tag = al_at(pcert, 0);
        if al_eq(tag, sym("steps")) {
            xao_emit_cert_step_chain_ctx(al_at(pcert, 1), vmap, shadow, int_vars, law_map, tctx, ctr)
        } else if al_eq(tag, sym("let*")) {
            xao_emit_cert_letstar_proof_ctx(al_at(pcert, 1), nth(2, orig), nth(2, opt), al_at(pcert, 2), vmap, pmap, shadow, int_vars, law_map, tctx, ctr)
        } else if al_eq(tag, sym("let")) {
            xao_emit_cert_let_proof_ctx(al_at(pcert, 1), nth(2, orig), nth(2, opt), al_at(pcert, 2), vmap, pmap, shadow, int_vars, vmap, pmap, shadow, int_vars, law_map, tctx, ctr)
        } else if al_eq(tag, sym("app")) {
            xao_emit_cert_app_args_ctx(al_at(pcert, 1), al_at(pcert, 2), al_at(pcert, 3), al_at(pcert, 4), 0, vmap, pmap, shadow, int_vars, law_map, al_at(pcert, 5), tctx, ctr)
        } else {
            ("rfl", ctr)
        }
    }
}

/// Build Lean 4 theorem parameter binders, value mappings, and initial semantic predicates for a defun (skipping valid `&rest`).
/// Only an i64/fixnum parameter outside a BigInt-capable scope gets the `BitVec 61` fix61 binder; an exact `int`
/// parameter is modelled as a mathematical `Int`, and a `num` parameter stays an opaque total `OptVal`.
pub fn xao_build_param_cert_envs(params: Vec<Val>, allow_big: bool, seen_lids: XaoStrSet, binders: XaoStrList, vmap: XaoSymStrMap, pmap: XaoSymAnyMap) -> (bool, XaoStrList, XaoSymStrMap, XaoSymAnyMap) {
    if params.is_none() {
        (true, reverse(binders), vmap, pmap)
    } else {
        let p = head(params);
        if al_truthy(&(xao_rest_kw_p(p))) {
            if (pairp(tail(params)) &&
                tail(tail(params)).is_none() &&
                (!al_truthy(&(xao_rest_kw_p(head(tail(params))))))) {
                xao_build_param_cert_envs(tail(params), allow_big, seen_lids, binders, vmap, pmap)
            } else {
                (None, None, vmap, pmap)
            }
        } else {
            let ps = xao_param_sym(p);
            let pt = xao_param_type(p);
            if (ps.is_none() || al_eq(ps, sym("__xa_nil_sym"))) {
                (None, None, vmap, pmap)
            } else {
                let lid = concat("p_", xao_lean_ident(ps));
                if (seen_lids.contains_key(lid) || vmap.contains_key(ps)) {
                    (None, None, vmap, pmap)
                } else {
                    let is_int = xao_int_type_p(pt);
                    let is_fix = (if al_truthy(&(xao_i64_type_p(pt))) { allow_big.is_none() } else { None });
                    let bstr = (if al_truthy(&(is_fix)) { concat("(", lid, " : BitVec 61)") } else { (if al_truthy(&(is_int)) { concat("(", lid, " : Int)") } else { concat("(", lid, " : OptVal)") }) });
                    let vexpr = (if al_truthy(&(is_fix)) { concat("(.ok (.fix ", lid, "))") } else { (if al_truthy(&(is_int)) { concat("(.ok (ofInt ", lid, "))") } else { concat("(.ok ", lid, ")") }) });
                    let pk = (if al_truthy(&(is_fix)) { sym("tfix") } else { (if al_truthy(&(is_int)) { sym("tint") } else { sym("total") }) });
                    xao_build_param_cert_envs(tail(params), allow_big, map_put(seen_lids, lid, true), cons(bstr, binders), map_put(vmap, ps, vexpr), map_put(pmap, ps, pk))
                }
            }
        }
    }
}

/// Disambiguate colliding Lean 4 theorem names by appending a numeric suffix.
pub fn xao_pick_unique_thm_name_loop(base: String, idx: i64, seen: XaoStrSet) -> String {
    let cand = (if (idx == 0) { base } else { concat(base, "_", idx.to_string()) });
    if seen.contains_key(cand) {
        xao_pick_unique_thm_name_loop(base, al_wrap((idx + 1)), seen)
    } else {
        cand
    }
}

/// Emit one Lean 4 equivalence theorem and `#print axioms` check inside a scratch arena under `tctx`.
// local
fn xao_emit_defun_cert_body_ctx(tname: String, bstr: String, e_orig: Val, e_opt: Val, pc: Val, vmap: XaoSymStrMap, pmap: XaoSymAnyMap, psh: XaoShadowSet, piv: XaoSymAnyMap, law_map: XaoLawMap, tctx: Val) -> String {
    {
        // with-arena
        let (s_orig, _c1) = xao_emit_cert_expr(e_orig, vmap, 0);
        let (s_opt, _c2) = xao_emit_cert_expr(e_opt, vmap, 0);
        let (s_proof, _c3) = xao_emit_cert_proof_ctx(e_orig, e_opt, pc, vmap, pmap, psh, piv, law_map, tctx, 0);
        concat("theorem ", tname, bstr, " :\n", "    ", s_orig, " =\n", "    ", s_opt, " := by\n", "  ", s_proof, "\n", "#print axioms ", tname, "\n\n")
    }
}

/// Emit one complete Lean 4 soundness theorem and #print axioms check for a rewritten defun.
pub fn xao_emit_defun_cert(rec: Vec<Val>, law_map: XaoLawMap, bmap: XaoSymSet, seen_thms: XaoStrSet) -> (String, XaoStrSet) {
    let fname = al_at(rec, 0);
    let params = al_at(rec, 1);
    let allow_big = al_at(rec, 2);
    let orig_body = al_at(rec, 3);
    let opt_body = al_at(rec, 4);
    let body_certs = al_at(rec, 5);
    let chg = al_at(rec, 6);
    let ok = al_at(rec, 7);
    let psh = al_at(rec, 8);
    let piv = al_at(rec, 9);
    let tctx = (if (rec.len() > 10) { al_at(rec, 10) } else { None });
    if (chg.is_none() ||
        ok.is_none() ||
        (!(al_truthy(&(xao_list_len_eq_fast(orig_body, 1))))) ||
        (!(al_truthy(&(xao_list_len_eq_fast(opt_body, 1))))) ||
        (!(al_truthy(&(xao_list_len_eq_fast(body_certs, 1)))))) {
        ("", seen_thms)
    } else {
        let (pok, binders, vmap, pmap) = xao_build_param_cert_envs(params, allow_big, HashMap::new(), None, HashMap::new(), HashMap::new());
        if pok.is_none() {
            ("", seen_thms)
        } else {
            let e_orig = head(orig_body);
            let e_opt = head(opt_body);
            let pc = head(body_certs);
            if ((e_orig == e_opt) ||
                (!(al_truthy(&(xao_cert_pcert_ok_p_ctx(e_orig, e_opt, pc, vmap, psh, piv, law_map, bmap, tctx)))))) {
                ("", seen_thms)
            } else {
                let base_thm = concat("opt_", xao_lean_ident(fname), "_sound");
                let tname = xao_pick_unique_thm_name_loop(base_thm, 0, seen_thms);
                let bstr = (if binders.is_none() { "" } else { concat(" ", xao_join(binders, " ")) });
                (xao_emit_defun_cert_body_ctx(tname, bstr, e_orig, e_opt, pc, vmap, pmap, psh, piv, law_map, tctx), map_put(seen_thms, tname, true))
            }
        }
    }
}

/// Emit Lean 4 soundness theorems for all certified defun records in a program.
pub fn xao_emit_defun_certs_loop(crecs: Vec<Vec<Val>>, law_map: XaoLawMap, bmap: XaoSymSet, seen_thms: XaoStrSet, acc: XaoStrList) -> String {
    if crecs.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let (txt, seen2) = xao_emit_defun_cert(head(crecs), law_map, bmap, seen_thms);
        xao_emit_defun_certs_loop(tail(crecs), law_map, bmap, seen2, (if (txt.len() == 0) { acc } else { cons(txt, acc) }))
    }
}

/// Format a list of strings as a Lean 4 list literal for the usedLaws / usedSteps manifest.
pub fn xao_lean_str_list(xs: XaoStrList, acc: XaoStrList) -> String {
    if xs.is_none() {
        concat("[", xao_join(reverse(acc), ", "), "]")
    } else {
        xao_lean_str_list(tail(xs), cons(xao_lean_str(head(xs)), acc))
    }
}

/// Assemble the full AlienOptCert Lean 4 certificate file with manifest decide-theorems and per-defun proofs.
pub fn xao_emit_lean_proof_text_core(crecs: Val, laws: Val) -> Val {
    let law_map = xao_build_law_map(laws);
    let bmap = xao_builtin_law_names_map();
    let (used_laws, used_steps) = xao_collect_crecs_rules(crecs, None, None);
    let init_seen = map_put(map_put(HashMap::new(), "opt_cert_laws_certified", true), "opt_cert_steps_certified", true);
    let thms_txt = xao_emit_defun_certs_loop(crecs, law_map, bmap, init_seen, None);
    bytes_concat(
        vec![
            "-- Mechanically generated proof-carrying optimization certificate by alien-opt\n",
            "-- Kernel-checked in Lean 4 against AlienOptRules (complete proof, Init only).\n",
            "import alien_opt_rules\n",
            "open AlienOptRules\n\n",
            "set_option linter.unusedVariables false\n\n",
            "namespace AlienOptCert\n\n",
            "def usedLaws : List String :=\n",
            "  ",
            xao_lean_str_list(used_laws, None),
            "\n\n",
            "def usedSteps : List String :=\n",
            "  ",
            xao_lean_str_list(used_steps, None),
            "\n\n",
            "theorem opt_cert_laws_certified : allLawsCertified usedLaws = true := by\n",
            "  decide\n",
            "#print axioms opt_cert_laws_certified\n\n",
            "theorem opt_cert_steps_certified : allStepsCertified usedSteps = true := by\n",
            "  decide\n",
            "#print axioms opt_cert_steps_certified\n\n",
            thms_txt,
            "end AlienOptCert\n"
        ]
    )
}

/// Generate the complete Lean 4 optimization certificate inside a temporary allocation arena.
pub fn xao_emit_lean_proof_text(crecs: Val, laws: Val) -> Val {
    xao_emit_lean_proof_text_core(crecs, laws)
}

