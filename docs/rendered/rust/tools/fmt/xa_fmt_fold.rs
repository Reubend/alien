// [Alien pure view (rust) | 154 fns, 0 structs | 0 effectful]
// effects: pmap=2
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

/// Exact match with lib/macros.aln valid-binder-p on lowercased symbol name.
pub fn xaf_valid_macro_binder_p(low: Val) -> Val {
    if low.is_none() {
        None
    } else {
        let n = low.len();
        if (n == 0) {
            None
        } else if (low == "nil") {
            None
        } else if (low == "|nil") {
            None
        } else if (low == "|") {
            None
        } else if (low == "t") {
            None
        } else if (al_at(low, 0) == 58) {
            None
        } else if (al_at(low, 0) == 33) {
            None
        } else if (low == "&rest") {
            None
        } else if (low == "quote") {
            None
        } else if (low == "quasiquote") {
            None
        } else if (low == "unquote") {
            None
        } else if (low == "unquote-splicing") {
            None
        } else if ((n >= 5) &&
            ((&low[0..5] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "__xa_")) {
            None
        } else if ((n >= 6) &&
            ((&low[0..6] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "__xam_")) {
            None
        } else if ((n >= 7) &&
            ((&low[0..7] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "xa-std-")) {
            None
        } else if (bytes_find_byte(low, 0, 47) >= 0) {
            None
        } else {
            true
        }
    }
}

/// Check whether a lowercased symbol ends with `#` (auto-gensym suffix syntax).
pub fn xaf_has_trailing_hash_p(low: Val) -> Val {
    if low.is_none() {
        None
    } else {
        let n = low.len();
        ((n >= 2) && (al_at(low, al_wrap((n - 1))) == 35))
    }
}

/// Test whether a CST node is a symbol ending with `#`.
pub fn xaf_has_trailing_hash_node_p(nd: Val) -> Val {
    (if al_truthy(&(xaf_is_sym_node(nd))) { xaf_has_trailing_hash_p(al_at(nd, 2)) } else { None })
}

/// Identify valid auto-gensym names (`foo#`, excluding keywords, caps, and qualified paths).
pub fn xaf_is_gs_sym_p(low: Val) -> Val {
    if low.is_none() {
        None
    } else {
        let n = low.len();
        (
            (n >= 2) &&
            (
                (al_at(low, al_wrap((n - 1))) == 35) &&
                ((!(al_at(low, 0) == 58)) && ((!(al_at(low, 0) == 33)) && (bytes_find_byte(low, 0, 47) < 0)))
            )
        )
    }
}

/// Test whether a CST node is a valid auto-gensym symbol.
pub fn xaf_is_gs_node_p(nd: Val) -> Val {
    (if al_truthy(&(xaf_is_sym_node(nd))) { xaf_is_gs_sym_p(al_at(nd, 2)) } else { None })
}

/// Extract the parameter name from either a plain symbol or a typed `(name Type)` parameter.
pub fn xaf_param_lhs_sym(nd: Val) -> Val {
    if al_truthy(&(xaf_is_sym_node(nd))) {
        al_at(nd, 2)
    } else if (al_eq(al_at(nd, 0), sym("list")) &&
        pairp(al_at(nd, 1)) &&
        al_truthy(&(xaf_is_sym_node(xaf_item_node(head(al_at(nd, 1))))))) {
        al_at(xaf_item_node(head(al_at(nd, 1))), 2)
    } else {
        None
    }
}

/// Unwrap the template body of either `` `form `` or `(quasiquote form)`.
pub fn xaf_qq_inner(nd: Val) -> Val {
    let k = al_at(nd, 0);
    if (al_eq(k, sym("quote")) && (al_at(nd, 1) == "`")) {
        xaf_item_node(al_at(nd, 2))
    } else if (al_eq(k, sym("list")) &&
        (xaf_list_len(al_at(nd, 1)) == 2) &&
        (xaf_list_head_low(nd) == "quasiquote")) {
        xaf_item_node(head(tail(al_at(nd, 1))))
    } else {
        None
    }
}

/// Unwrap the expression inside either `,expr` or `(unquote expr)`.
pub fn xaf_unq_inner(nd: Val) -> Val {
    let k = al_at(nd, 0);
    if (al_eq(k, sym("quote")) && (al_at(nd, 1) == ",")) {
        xaf_item_node(al_at(nd, 2))
    } else if (al_eq(k, sym("list")) &&
        (xaf_list_len(al_at(nd, 1)) == 2) &&
        (xaf_list_head_low(nd) == "unquote")) {
        xaf_item_node(head(tail(al_at(nd, 1))))
    } else {
        None
    }
}

/// Detect unquote-splicing forms (`,@x` or `(unquote-splicing x)`), which Tier 2 templates forbid.
pub fn xaf_is_unq_splice_p(nd: Val) -> Val {
    let k = al_at(nd, 0);
    (
        (al_eq(k, sym("quote")) && (al_at(nd, 1) == ",@")) ||
        (al_eq(k, sym("list")) && (xaf_list_head_low(nd) == "unquote-splicing"))
    )
}

/// Detect nested quasiquote forms, which Tier 2 template validation rejects.
pub fn xaf_is_any_qq_p(nd: Val) -> Val {
    let k = al_at(nd, 0);
    (
        (al_eq(k, sym("quote")) && (al_at(nd, 1) == "`")) ||
        (al_eq(k, sym("list")) && (xaf_list_head_low(nd) == "quasiquote"))
    )
}

/// Sum AST node counts across a list of CST items for shrinkage gating.
pub fn xaf_ast_node_count_items(items: Val, acc: Val) -> Val {
    if items.is_none() {
        acc
    } else {
        xaf_ast_node_count_items(tail(items), al_wrap((acc + xaf_ast_node_count(xaf_item_node(head(items))))))
    }
}

/// Count total CST nodes in a subtree to ensure macro folds strictly reduce AST size.
pub fn xaf_ast_node_count(nd: Val) -> Val {
    let k = al_at(nd, 0);
    if al_eq(k, sym("atom")) {
        1
    } else if al_eq(k, sym("quote")) {
        al_wrap((1 + xaf_ast_node_count(xaf_item_node(al_at(nd, 2)))))
    } else if (al_eq(k, sym("list")) || al_eq(k, sym("vec"))) {
        xaf_ast_node_count_items(al_at(nd, 1), 1)
    } else if al_eq(k, sym("dot")) {
        al_wrap((xaf_ast_node_count_items(al_at(nd, 1), 1) + xaf_ast_node_count(xaf_item_node(al_at(nd, 2)))))
    } else {
        1
    }
}

/// Accumulate comment strings from a trivia list in source order.
pub fn xaf_cst_cmts_append_triv(triv: Val, acc: Val) -> Val {
    if triv.is_none() {
        acc
    } else {
        let t0 = head(triv);
        xaf_cst_cmts_append_triv(tail(triv), (if al_eq(head(t0), sym("cmt")) { cons(tail(t0), acc) } else { acc }))
    }
}

/// Collect all comments attached to a CST item (leading trivia, inner node, and EOL).
pub fn xaf_cst_item_cmts(it: Val, acc: Val) -> Val {
    let a1 = xaf_cst_cmts_append_triv(xaf_item_triv(it), acc);
    let a2 = xaf_cst_node_cmts_acc(xaf_item_node(it), a1);
    let eol = xaf_item_eol(it);
    if (eol.len() > 0) {
        cons(eol, a2)
    } else {
        a2
    }
}

/// Collect all comments across a sequence of CST items in source order.
pub fn xaf_cst_items_cmts(items: Val, acc: Val) -> Val {
    if items.is_none() {
        acc
    } else {
        xaf_cst_items_cmts(tail(items), xaf_cst_item_cmts(head(items), acc))
    }
}

/// Recursively collect every comment inside a CST node to verify lossless preservation.
pub fn xaf_cst_node_cmts_acc(nd: Val, acc: Val) -> Val {
    let k = al_at(nd, 0);
    if al_eq(k, sym("atom")) {
        acc
    } else if al_eq(k, sym("quote")) {
        xaf_cst_item_cmts(al_at(nd, 2), acc)
    } else if (al_eq(k, sym("list")) || al_eq(k, sym("vec"))) {
        xaf_cst_cmts_append_triv(al_at(nd, 2), xaf_cst_items_cmts(al_at(nd, 1), acc))
    } else if al_eq(k, sym("dot")) {
        xaf_cst_cmts_append_triv(al_at(nd, 3), xaf_cst_item_cmts(al_at(nd, 2), xaf_cst_items_cmts(al_at(nd, 1), acc)))
    } else {
        acc
    }
}

/// Fast-path check for whether a trivia list holds any `'cmt` entry so macro folding can skip comment-diffing when none exist.
pub fn xaf_triv_has_cmt_p(triv: Val) -> Val {
    if triv.is_none() {
        None
    } else if al_eq(head(head(triv)), sym("cmt")) {
        true
    } else {
        xaf_triv_has_cmt_p(tail(triv))
    }
}

/// Check whether a CST item carries leading, end-of-line, or nested comments so lossless folding can short-circuit on comment-free nodes.
pub fn xaf_cst_item_has_cmts_p(it: Val) -> Val {
    al_or(
        xaf_triv_has_cmt_p(xaf_item_triv(it)),
        || (if (xaf_item_eol(it).len() > 0) { true } else { xaf_cst_has_cmts_p(xaf_item_node(it)) })
    )
}

/// Return true on the first CST item in a list that contains any comment.
pub fn xaf_cst_items_has_cmts_p(items: Val) -> Val {
    if items.is_none() {
        None
    } else if al_truthy(&(xaf_cst_item_has_cmts_p(head(items)))) {
        true
    } else {
        xaf_cst_items_has_cmts_p(tail(items))
    }
}

/// Recursively detect whether any comment lives inside a CST node (quotes, lists, vectors, and dotted pairs).
pub fn xaf_cst_has_cmts_p(nd: Val) -> Val {
    let k = al_at(nd, 0);
    if al_eq(k, sym("atom")) {
        None
    } else if al_eq(k, sym("quote")) {
        xaf_cst_item_has_cmts_p(al_at(nd, 2))
    } else if (al_eq(k, sym("list")) || al_eq(k, sym("vec"))) {
        al_or(xaf_triv_has_cmt_p(al_at(nd, 2)), || xaf_cst_items_has_cmts_p(al_at(nd, 1)))
    } else if al_eq(k, sym("dot")) {
        al_or(
            xaf_triv_has_cmt_p(al_at(nd, 3)),
            || al_or(xaf_cst_item_has_cmts_p(al_at(nd, 2)), || xaf_cst_items_has_cmts_p(al_at(nd, 1)))
        )
    } else {
        None
    }
}

/// Return the ordered list of all comment strings inside a CST node for equality checking.
pub fn xaf_cst_node_cmts(nd: Val) -> Val {
    reverse(xaf_cst_node_cmts_acc(nd, None))
}

/// Check whether a trait method declaration or an impl member definition in this file binds a name.
/// This set only ever blocks a fold (a call to such a name resolves to the method, not to a macro);
/// it is deliberately separate from `topdefs`, which `xaf-tmpl-sym-mod-unsafe-p` also reads to permit folds.
// local
fn xaf_tim_shadowed_p(sym_2: Val, bound: Val) -> Val {
    if (sym_2.is_none() || bound.is_none()) {
        None
    } else {
        let m = bound.get("__xaf_tim_defs__");
        ((!m.is_none()) && (!m.get(sym_2).is_none()))
    }
}

/// Verify a core operator or target macro name is not shadowed by locals, top-level defs, or macros.
pub fn xaf_core_unshadowed_p(sym_2: Val, bound: Val, fctx: Val) -> Val {
    let topdefs = al_at(fctx, 2);
    let mcnts = al_at(fctx, 3);
    (
        bound.get(sym_2).is_none() &&
        (
            topdefs.get(sym_2).is_none() &&
            (
                mcnts.get(sym_2).is_none() &&
                (
                    (!(al_truthy(&(xaf_tim_shadowed_p(sym_2, bound))))) &&
                    (!(al_truthy(&(xaf_has_mac_p(sym_2, bound)))))
                )
            )
        )
    )
}

/// Whitelist side-effect-free pure operations safe to duplicate when collapsing repeated macro parameters.
pub fn xaf_pure_op_p(hn: Val) -> Val {
    (
        (hn == "+") ||
        (
            (hn == "-") ||
            (
                (hn == "*") ||
                (
                    (hn == "fx+") ||
                    (
                        (hn == "fx-") ||
                        (
                            (hn == "fx*") ||
                            (
                                (hn == "f64+") ||
                                (
                                    (hn == "f64-") ||
                                    (
                                        (hn == "f64*") ||
                                        (
                                            (hn == "bitand") ||
                                            (
                                                (hn == "bitor") ||
                                                (
                                                    (hn == "bitxor") ||
                                                    (
                                                        (hn == "shl") ||
                                                        (
                                                            (hn == "shr") ||
                                                            (
                                                                (hn == "fxand") ||
                                                                (
                                                                    (hn == "fxor") ||
                                                                    (
                                                                        (hn == "fxxor") ||
                                                                        (
                                                                            (hn == "fxshl") ||
                                                                            (
                                                                                (hn == "fxshr") ||
                                                                                (
                                                                                    (hn == "=") ||
                                                                                    (
                                                                                        (hn == "<") ||
                                                                                        (
                                                                                            (hn == ">") ||
                                                                                            (
                                                                                                (hn == "<=") ||
                                                                                                (
                                                                                                    (hn == ">=") ||
                                                                                                    (
                                                                                                        (hn == "fx=") ||
                                                                                                        (
                                                                                                            (hn == "fx<") ||
                                                                                                            (
                                                                                                                (hn == "fx>") ||
                                                                                                                (
                                                                                                                    (hn == "fx<=") ||
                                                                                                                    (
                                                                                                                        (hn == "fx>=") ||
                                                                                                                        (
                                                                                                                            (hn == "f64=") ||
                                                                                                                            (
                                                                                                                                (hn == "f64<") ||
                                                                                                                                (
                                                                                                                                    (hn == "f64>") ||
                                                                                                                                    (
                                                                                                                                        (hn == "f64<=") ||
                                                                                                                                        (
                                                                                                                                            (hn == "f64>=") ||
                                                                                                                                            (
                                                                                                                                                (hn == "eq") ||
                                                                                                                                                (
                                                                                                                                                    (hn == "equal") ||
                                                                                                                                                    (
                                                                                                                                                        (hn == "null") ||
                                                                                                                                                        (
                                                                                                                                                            (hn == "not") ||
                                                                                                                                                            (
                                                                                                                                                                (hn == "pairp") ||
                                                                                                                                                                (
                                                                                                                                                                    (hn == "symbolp") ||
                                                                                                                                                                    (
                                                                                                                                                                        (hn == "stringp") ||
                                                                                                                                                                        (
                                                                                                                                                                            (hn == "numberp") ||
                                                                                                                                                                            (
                                                                                                                                                                                (hn == "vecp") ||
                                                                                                                                                                                (
                                                                                                                                                                                    (hn == "mapp") ||
                                                                                                                                                                                    (
                                                                                                                                                                                        (hn == "cons") ||
                                                                                                                                                                                        (
                                                                                                                                                                                            (hn == "list") ||
                                                                                                                                                                                            (
                                                                                                                                                                                                (hn == "vec") ||
                                                                                                                                                                                                (
                                                                                                                                                                                                    (hn == "len") ||
                                                                                                                                                                                                    (
                                                                                                                                                                                                        (hn == "cat") ||
                                                                                                                                                                                                        (
                                                                                                                                                                                                            (hn == "str") ||
                                                                                                                                                                                                            (
                                                                                                                                                                                                                (hn == "string-downcase") ||
                                                                                                                                                                                                                (
                                                                                                                                                                                                                    (hn == "string-upcase") ||
                                                                                                                                                                                                                    ((hn == "reverse") || ((hn == "append") || ((hn == "and") || ((hn == "or") || (hn == "if")))))
                                                                                                                                                                                                                )
                                                                                                                                                                                                            )
                                                                                                                                                                                                        )
                                                                                                                                                                                                    )
                                                                                                                                                                                                )
                                                                                                                                                                                            )
                                                                                                                                                                                        )
                                                                                                                                                                                    )
                                                                                                                                                                                )
                                                                                                                                                                            )
                                                                                                                                                                        )
                                                                                                                                                                    )
                                                                                                                                                                )
                                                                                                                                                            )
                                                                                                                                                        )
                                                                                                                                                    )
                                                                                                                                                )
                                                                                                                                            )
                                                                                                                                        )
                                                                                                                                    )
                                                                                                                                )
                                                                                                                            )
                                                                                                                        )
                                                                                                                    )
                                                                                                                )
                                                                                                            )
                                                                                                        )
                                                                                                    )
                                                                                                )
                                                                                            )
                                                                                        )
                                                                                    )
                                                                                )
                                                                            )
                                                                        )
                                                                    )
                                                                )
                                                            )
                                                        )
                                                    )
                                                )
                                            )
                                        )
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

/// Identify built-in core symbols and keywords that remain safe even in scopes with opaque imports.
pub fn xaf_is_core_sym_p(s: Val) -> Val {
    if (s == "t") {
        true
    } else {
        if (s == "nil") {
            true
        } else {
            if (s == "else") {
                true
            } else {
                if (s == "otherwise") {
                    true
                } else {
                    if (s == "_") {
                        true
                    } else {
                        if ((s.len() > 0) && (al_at(s, 0) == 58)) {
                            true
                        } else {
                            al_or(
                                xaf_thread_bad_head_p(s),
                                || al_or(
                                    xaf_is_core_fn_p(s),
                                    || al_or(
                                        xaf_pure_op_p(s),
                                        || if (s == "f64/") {
                                            true
                                        } else {
                                            if (s == "bytes-concat") {
                                                true
                                            } else {
                                                if (s == "bytes-find-byte") {
                                                    true
                                                } else {
                                                    if (s == "string-find") {
                                                        true
                                                    } else {
                                                        if (s == "char-code-at") {
                                                            true
                                                        } else {
                                                            if (s == "read-file") {
                                                                true
                                                            } else {
                                                                if (s == "write-file") {
                                                                    true
                                                                } else {
                                                                    if (s == "map-keys") {
                                                                        true
                                                                    } else {
                                                                        if (s == "map-len") {
                                                                            true
                                                                        } else {
                                                                            if (s == "map-get") {
                                                                                true
                                                                            } else {
                                                                                if (s == "map-has") {
                                                                                    true
                                                                                } else {
                                                                                    if (s == "map-put") {
                                                                                        true
                                                                                    } else {
                                                                                        if (s == "map-del") {
                                                                                            true
                                                                                        } else {
                                                                                            if (s == "make-map") {
                                                                                                true
                                                                                            } else {
                                                                                                if (s == "vec-len") {
                                                                                                    true
                                                                                                } else {
                                                                                                    if (s == "vec-ref") {
                                                                                                        true
                                                                                                    } else {
                                                                                                        al_or(
                                                                                                            xaf_t21_vec_builtin_p(s),
                                                                                                            || (
                                                                                                                (s == "pvecp") ||
                                                                                                                (
                                                                                                                    (s == "pvec-empty") ||
                                                                                                                    (
                                                                                                                        (s == "pvec-len") ||
                                                                                                                        (
                                                                                                                            (s == "pvec-ref") ||
                                                                                                                            (
                                                                                                                                (s == "pvec-set") ||
                                                                                                                                (
                                                                                                                                    (s == "pvec-push") ||
                                                                                                                                    (
                                                                                                                                        (s == "i64") ||
                                                                                                                                        (
                                                                                                                                            (s == "f64") ||
                                                                                                                                            (
                                                                                                                                                (s == "num") ||
                                                                                                                                                (
                                                                                                                                                    (s == "number") ||
                                                                                                                                                    (
                                                                                                                                                        (s == "bool") ||
                                                                                                                                                        (
                                                                                                                                                            (s == "any") ||
                                                                                                                                                            (
                                                                                                                                                                (s == "pvec") ||
                                                                                                                                                                (
                                                                                                                                                                    (s == "f64-vec") ||
                                                                                                                                                                    ((s == "i64-vec") || ((s == "f32-vec") || ((s == "i32-vec") || (s == "u8-vec"))))
                                                                                                                                                                )
                                                                                                                                                            )
                                                                                                                                                        )
                                                                                                                                                    )
                                                                                                                                                )
                                                                                                                                            )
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
                                    )
                                )
                            )
                        }
                    }
                }
            }
        }
    }
}

/// Reject template symbols that module qualification or opaque imports could rebind at expansion time.
pub fn xaf_tmpl_sym_mod_unsafe_p(sym_2: Val, fctx: Val) -> Val {
    if (fctx.is_none() || sym_2.is_none()) {
        None
    } else {
        let sl = xaf_find_last_slash(sym_2, al_wrap((sym_2.len() - 1)));
        if ((sl > 0) && (!(sym_2 == "/")) && (!(sym_2 == "fx/")) && (!(sym_2 == "f64/"))) {
            (al_at(fctx, 6)).contains_key((&sym_2[0..sl] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
        } else {
            let mod_locals = al_at(fctx, 4);
            let imp_syms = al_at(fctx, 5);
            let has_opaque = al_at(fctx, 7);
            let file_topdefs = al_at(fctx, 8);
            if ((!mod_locals.is_none()) && mod_locals.contains_key(sym_2)) {
                true
            } else {
                if imp_syms.contains_key(sym_2) {
                    true
                } else {
                    if al_truthy(&(has_opaque)) {
                        ((!al_truthy(&(xaf_is_core_sym_p(sym_2)))) && (!file_topdefs.contains_key(sym_2)))
                    } else {
                        None
                    }
                }
            }
        }
    }
}

/// Reject literal binders in templates or `when-let` that would shadow module-local or imported symbols.
pub fn xaf_binder_mod_unsafe_p(v: Val, fctx: Val) -> Val {
    if (fctx.is_none() || v.is_none()) {
        None
    } else {
        let mod_locals = al_at(fctx, 4);
        let imp_syms = al_at(fctx, 5);
        let has_opaque = al_at(fctx, 7);
        if al_truthy(&(has_opaque)) {
            has_opaque
        } else {
            (((!mod_locals.is_none()) && mod_locals.contains_key(v)) || imp_syms.contains_key(v))
        }
    }
}

/// Verify a `match` pattern binds no symbol (including Wave-T18 record puns and typed patterns)
/// that collides with module-local or imported names.
pub fn xaf_pat_binders_mod_ok_p(pat_nd: Val, fctx: Val) -> Val {
    if fctx.is_none() {
        true
    } else {
        xaf_all_p(
            map_keys(xaf_bind_pat_vars(pat_nd, HashMap::new())),
            (|v| {
                ((v == "t") || (!(al_truthy(&(xaf_binder_mod_unsafe_p(v, fctx))))))
            })
        )
    }
}

/// Check that every argument item in a call is provably side-effect-free.
pub fn xaf_expr_pure_items_p(items: Val, bound: Val, fctx: Val) -> Val {
    if items.is_none() {
        true
    } else if al_truthy(&(xaf_expr_pure_p(xaf_item_node(head(items)), bound, fctx))) {
        xaf_expr_pure_items_p(tail(items), bound, fctx)
    } else {
        None
    }
}

/// Determine if an expression is provably pure so duplicating it across repeated macro parameters preserves semantics.
pub fn xaf_expr_pure_p(nd: Val, bound: Val, fctx: Val) -> Val {
    let k = al_at(nd, 0);
    if al_eq(k, sym("atom")) {
        true
    } else if al_eq(k, sym("quote")) {
        (al_at(nd, 1) == "'")
    } else if al_eq(k, sym("vec")) {
        true
    } else if al_eq(k, sym("list")) {
        let items = al_at(nd, 1);
        if items.is_none() {
            None
        } else {
            let hn = xaf_sym_low(xaf_item_node(head(items)));
            if hn.is_none() {
                None
            } else if (hn == "quote") {
                xaf_core_unshadowed_p("quote", bound, fctx)
            } else if (al_truthy(&(xaf_pure_op_p(hn))) &&
                al_truthy(&(xaf_core_unshadowed_p(hn, bound, fctx))) &&
                (!(al_truthy(&(xaf_is_user_mac_p(hn, bound)))))) {
                xaf_expr_pure_items_p(tail(items), bound, fctx)
            } else {
                None
            }
        }
    } else {
        None
    }
}

/// Add all pattern-bound variables across a list of sub-patterns to the lexical bound map.
pub fn xaf_bind_pat_vars_items(items: Val, bound: Val) -> Val {
    if items.is_none() {
        bound
    } else {
        xaf_bind_pat_vars_items(tail(items), xaf_bind_pat_vars(xaf_item_node(head(items)), bound))
    }
}

/// Collect variables bound by a `match` pattern into the lexical scope map.
pub fn xaf_bind_pat_vars(pat_nd: Val, bound: Val) -> Val {
    let k = al_at(pat_nd, 0);
    if al_eq(k, sym("atom")) {
        if al_truthy(&(xaf_is_sym_node(pat_nd))) {
            let low = al_at(pat_nd, 2);
            if ((low == "_") || (low == "nil") || ((low.len() > 0) && (al_at(low, 0) == 58))) {
                bound
            } else {
                map_put(bound, low, true)
            }
        } else {
            bound
        }
    } else if al_eq(k, sym("quote")) {
        bound
    } else if al_eq(k, sym("vec")) {
        xaf_bind_pat_vars_items(al_at(pat_nd, 1), bound)
    } else if al_eq(k, sym("dot")) {
        xaf_bind_pat_vars(xaf_item_node(al_at(pat_nd, 2)), xaf_bind_pat_vars_items(al_at(pat_nd, 1), bound))
    } else if al_eq(k, sym("list")) {
        let items = al_at(pat_nd, 1);
        if items.is_none() {
            bound
        } else {
            let hn = xaf_sym_low(xaf_item_node(head(items)));
            if (hn == "quote") {
                bound
            } else if ((hn == ":") && pairp(tail(items))) {
                xaf_bind_pat_vars(xaf_item_node(head(tail(items))), bound)
            } else if (hn == "record") {
                xaf_t18_bind_rec_pat_vars(tail(items), bound)
            } else {
                xaf_bind_pat_vars_items(tail(items), bound)
            }
        }
    } else {
        bound
    }
}

/// Scope definition & macro harvesting for Tier 1 and Tier 2
/// Extract the type or field name from either a plain symbol or parameterized `(Name T...)` header.
pub fn xaf_type_hdr_name(nd: Val) -> Val {
    if al_truthy(&(xaf_is_sym_node(nd))) {
        al_at(nd, 2)
    } else if (al_eq(al_at(nd, 0), sym("list")) && pairp(al_at(nd, 1))) {
        xaf_sym_low(xaf_item_node(head(al_at(nd, 1))))
    } else {
        None
    }
}

/// Resolve one generic header element to its type variable: bare `a` or constrained `(a Ord Show)`.
/// Returns nil for `!`-prefixed effect variables and anything that is not a type variable.
// local
fn xaf_tparam_name(pn: Val) -> Val {
    let snd = (if al_truthy(&(xaf_is_sym_node(pn))) { pn } else { (if (al_eq(al_at(pn, 0), sym("list")) && pairp(al_at(pn, 1))) { {
        let h = xaf_item_node(head(al_at(pn, 1)));
        if al_truthy(&(xaf_is_sym_node(h))) {
            h
        } else {
            None
        }
    } } else { None }) });
    if snd.is_none() {
        None
    } else {
        let s = al_at(snd, 2);
        if ((s.len() > 0) && (!(al_at(s, 0) == 33))) {
            s
        } else {
            None
        }
    }
}

/// Collect value type parameter names from a header list, stopping at `:where` and skipping `!`-prefixed effect variables.
pub fn xaf_bind_tparams_map(pitems: Val, bmap: Val) -> Val {
    if (pitems.is_none() || (xaf_sym_low(xaf_item_node(head(pitems))) == ":where")) {
        bmap
    } else {
        let nm = xaf_tparam_name(xaf_item_node(head(pitems)));
        if nm.is_none() {
            xaf_bind_tparams_map(tail(pitems), bmap)
        } else {
            xaf_bind_tparams_map(tail(pitems), map_put(bmap, nm, true))
        }
    }
}

/// Collect generic value type parameter names from a parameterized `def`/`struct`/`data` header (excluding `!e` effect vars).
pub fn xaf_type_hdr_tparams(nd: Val) -> Val {
    if (al_eq(al_at(nd, 0), sym("list")) && pairp(al_at(nd, 1)) && pairp(tail(al_at(nd, 1)))) {
        xaf_bind_tparams_map(tail(al_at(nd, 1)), HashMap::new())
    } else {
        HashMap::new()
    }
}

/// Recognize built-in, `!Type`, singleton, compound, or type-parameter annotations in struct field specs.
pub fn xaf_is_builtin_type_node_p(nd: Val, tparams: Val) -> Val {
    if al_eq(al_at(nd, 0), sym("list")) {
        true
    } else if al_truthy(&(xaf_is_singleton_type_p(nd))) {
        true
    } else if al_truthy(&(xaf_is_sym_node(nd))) {
        let s = al_at(nd, 2);
        (
            tparams.contains_key(s) ||
            (
                ((s.len() > 1) && (al_at(s, 0) == 33)) ||
                (
                    (s == "int") ||
                    (
                        (s == "i64") ||
                        (
                            (s == "f64") ||
                            (
                                (s == "num") ||
                                (
                                    (s == "number") ||
                                    (
                                        (s == "str") ||
                                        (
                                            (s == "string") ||
                                            (
                                                (s == "bool") ||
                                                (
                                                    (s == "any") ||
                                                    (
                                                        (s == "list") ||
                                                        (
                                                            (s == "vec") ||
                                                            (
                                                                (s == "pvec") ||
                                                                (
                                                                    (s == "map") ||
                                                                    (
                                                                        (s == "pair") ||
                                                                        (
                                                                            (s == "tuple") ||
                                                                            (
                                                                                (s == "future") ||
                                                                                (
                                                                                    (s == "f64-vec") ||
                                                                                    (
                                                                                        (s == "i64-vec") ||
                                                                                        (
                                                                                            (s == "f32-vec") ||
                                                                                            (
                                                                                                (s == "i32-vec") ||
                                                                                                (
                                                                                                    (s == "u8-vec") ||
                                                                                                    (
                                                                                                        (s == "bytes") ||
                                                                                                        ((s == "chan") || ((s == "pid") || ((s == "symbol") || ((s == "sym") || (s == "fn")))))
                                                                                                    )
                                                                                                )
                                                                                            )
                                                                                        )
                                                                                    )
                                                                                )
                                                                            )
                                                                        )
                                                                    )
                                                                )
                                                            )
                                                        )
                                                    )
                                                )
                                            )
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )
    } else {
        None
    }
}

/// Register generated `struct-field` accessor and `struct-with-field` updater names in topdefs.
pub fn xaf_add_struct_field(sname: Val, fn_: Val, topdefs: Val) -> Val {
    if fn_.is_none() {
        topdefs
    } else {
        map_put(map_put(topdefs, concat(sname, "-", fn_), true), concat(sname, "-with-", fn_), true)
    }
}

/// Register field accessors/updaters for every field spec in a `struct` definition.
pub fn xaf_add_struct_topdefs(sname: Val, fields: Val, topdefs: Val) -> Val {
    if fields.is_none() {
        topdefs
    } else {
        let fnd = xaf_item_node(head(fields));
        let fn_ = xaf_type_hdr_name(fnd);
        xaf_add_struct_topdefs(sname, tail(fields), xaf_add_struct_field(sname, fn_, topdefs))
    }
}

/// Register constructor, predicate, and field helpers generated by a `struct`/`defstruct` form.
pub fn xaf_add_struct_form_defs(sn: Val, hdr_nd: Val, r2: Val, topdefs: Val) -> Val {
    let t1 = map_put(map_put(map_put(topdefs, sn, true), concat("make-", sn), true), concat(sn, "-p"), true);
    if r2.is_none() {
        t1
    } else if (tail(r2).is_none() && al_eq(al_at(xaf_item_node(head(r2)), 0), sym("list"))) {
        let f0its = al_at(xaf_item_node(head(r2)), 1);
        if f0its.is_none() {
            t1
        } else if al_eq(al_at(xaf_item_node(head(f0its)), 0), sym("list")) {
            xaf_add_struct_topdefs(sn, f0its, t1)
        } else if (!(xaf_list_len(f0its) == 2)) {
            xaf_add_struct_topdefs(sn, f0its, t1)
        } else {
            let tparams = xaf_type_hdr_tparams(hdr_nd);
            let a0 = xaf_sym_low(xaf_item_node(head(f0its)));
            let b_nd = xaf_item_node(head(tail(f0its)));
            let t2 = xaf_add_struct_field(sn, a0, t1);
            if al_truthy(&(xaf_is_builtin_type_node_p(b_nd, tparams))) {
                t2
            } else {
                xaf_add_struct_field(sn, xaf_sym_low(b_nd), t2)
            }
        }
    } else {
        xaf_add_struct_topdefs(sn, r2, t1)
    }
}

/// Register field accessor names generated for an ADT variant's payload fields.
pub fn xaf_add_data_var_fields(vname: Val, fspecs: Val, topdefs: Val) -> Val {
    if fspecs.is_none() {
        topdefs
    } else {
        let fnd = xaf_item_node(head(fspecs));
        let fn_ = xaf_type_hdr_name(fnd);
        xaf_add_data_var_fields(vname, tail(fspecs), (if fn_.is_none() { topdefs } else { map_put(topdefs, concat(vname, "-", fn_), true) }))
    }
}

/// Register constructors, predicates, and field accessors for every variant of a `data` definition.
pub fn xaf_add_data_topdefs(vars: Val, topdefs: Val) -> Val {
    if vars.is_none() {
        topdefs
    } else {
        let vnd = xaf_item_node(head(vars));
        let vn = xaf_type_hdr_name(vnd);
        if vn.is_none() {
            xaf_add_data_topdefs(tail(vars), topdefs)
        } else {
            let t1 = map_put(map_put(topdefs, vn, true), concat(vn, "-p"), true);
            let t2 = if (al_eq(al_at(vnd, 0), sym("list")) && pairp(tail(al_at(vnd, 1)))) {
                xaf_add_data_var_fields(vn, tail(al_at(vnd, 1)), t1)
            } else {
                t1
            };
            xaf_add_data_topdefs(tail(vars), t2)
        }
    }
}

/// Harvest all top-level/module value definitions and macro occurrence counts for shadowing checks.
pub fn xaf_collect_scope_defs(items: Val, topdefs: Val, mcnts: Val) -> Val {
    if items.is_none() {
        (topdefs, mcnts)
    } else {
        let nd = xaf_item_node(head(items));
        if (al_eq(al_at(nd, 0), sym("list")) && pairp(al_at(nd, 1))) {
            let xs = al_at(nd, 1);
            let hn = xaf_sym_low(xaf_item_node(head(xs)));
            if ((hn == "defmacro") && pairp(tail(xs))) {
                let mn = xaf_sym_low(xaf_item_node(head(tail(xs))));
                if mn.is_none() {
                    xaf_collect_scope_defs(tail(items), topdefs, mcnts)
                } else {
                    xaf_collect_scope_defs(tail(items), topdefs, map_put(mcnts, mn, al_wrap((al_map_get_or(mcnts, mn, 0) + 1))))
                }
            } else if (al_truthy(&(xaf_defun_head_p(hn))) && pairp(tail(xs))) {
                let fn_ = xaf_type_hdr_name(xaf_item_node(head(tail(xs))));
                xaf_collect_scope_defs(tail(items), (if fn_.is_none() { topdefs } else { map_put(topdefs, fn_, true) }), mcnts)
            } else if ((hn == "defvar") && pairp(tail(xs))) {
                let fn_ = xaf_sym_low(xaf_item_node(head(tail(xs))));
                xaf_collect_scope_defs(tail(items), (if fn_.is_none() { topdefs } else { map_put(topdefs, fn_, true) }), mcnts)
            } else if (((hn == "struct") || (hn == "defstruct")) && pairp(tail(xs))) {
                let hdr_nd = xaf_item_node(head(tail(xs)));
                let sn = xaf_type_hdr_name(hdr_nd);
                let t2 = if sn.is_none() {
                    topdefs
                } else {
                    xaf_add_struct_form_defs(sn, hdr_nd, tail(tail(xs)), topdefs)
                };
                xaf_collect_scope_defs(tail(items), t2, mcnts)
            } else if ((hn == "newtype") && pairp(tail(xs))) {
                let sn = xaf_type_hdr_name(xaf_item_node(head(tail(xs))));
                let t2 = (if sn.is_none() { topdefs } else { xaf_t21a_add_newtype_defs(sn, tail(tail(xs)), topdefs) });
                xaf_collect_scope_defs(tail(items), t2, mcnts)
            } else if ((hn == "data") && pairp(tail(xs))) {
                let dn = xaf_type_hdr_name(xaf_item_node(head(tail(xs))));
                let t1 = if dn.is_none() {
                    topdefs
                } else {
                    map_put(map_put(topdefs, dn, true), concat(dn, "-p"), true)
                };
                let t2 = xaf_add_data_topdefs(tail(tail(xs)), t1);
                xaf_collect_scope_defs(tail(items), t2, mcnts)
            } else if ((hn == "type") && pairp(tail(xs))) {
                let tn = xaf_type_hdr_name(xaf_item_node(head(tail(xs))));
                xaf_collect_scope_defs(tail(items), (if tn.is_none() { topdefs } else { map_put(topdefs, tn, true) }), mcnts)
            } else {
                xaf_collect_scope_defs(tail(items), topdefs, mcnts)
            }
        } else {
            xaf_collect_scope_defs(tail(items), topdefs, mcnts)
        }
    }
}

/// Insert a list of string keys into a HAMT map with value `t`.
pub fn xaf_put_str_list(ks: XafStrlist, m: XafStrset) -> XafStrset {
    if ks.is_none() {
        m
    } else {
        xaf_put_str_list(tail(ks), map_put(m, head(ks), true))
    }
}

/// Return the canonical list of macro names exported by standard `lib/macros.aln`.
pub fn xaf_macros_exports_list() -> XafStrlist {
    vec![
        "when",
        "unless",
        "if-let",
        "when-let",
        "->",
        "doto",
        "let-ok",
        "cond-let",
        "some->",
        "as->",
        "cond->",
        "and-let*",
        "let-result",
        "let-some",
        "do-with"
    ]
}

/// Validate a module alias or `:only` symbol name (non-keyword, non-cap, unqualified).
pub fn xaf_valid_alias_sym_p(low: Val) -> Val {
    (
        (!low.is_none()) &&
        (
            (low.len() > 0) &&
            ((!(al_at(low, 0) == 58)) && ((!(al_at(low, 0) == 33)) && (bytes_find_byte(low, 0, 47) < 0)))
        )
    )
}

/// Parse the symbol list following `:only` in an `(import ...)` form.
pub fn xaf_parse_only_syms(items: Val, acc: Val, ks: Val) -> Val {
    if items.is_none() {
        (true, acc, reverse(ks))
    } else {
        let s = xaf_sym_low(xaf_item_node(head(items)));
        if ((!s.is_none()) && al_truthy(&(xaf_valid_alias_sym_p(s)))) {
            xaf_parse_only_syms(tail(items), map_put(acc, s, true), cons(s, ks))
        } else {
            (None, None, None)
        }
    }
}

/// Parse `:as` and `:only` options on an `(import ...)` form, failing closed on unknown options.
pub fn xaf_parse_macros_imp_opts(opts: Val, alias: Val, onlymap: Val, onlykeys: Val, has_only: Val) -> Val {
    if opts.is_none() {
        (true, alias, onlymap, onlykeys, has_only)
    } else {
        let kw = xaf_sym_low(xaf_item_node(head(opts)));
        if (kw == ":as") {
            if ((!alias.is_none()) || tail(opts).is_none()) {
                (None, None, None, None, None)
            } else {
                let al = xaf_sym_low(xaf_item_node(head(tail(opts))));
                if (!al_truthy(&(xaf_valid_alias_sym_p(al)))) {
                    (None, None, None, None, None)
                } else {
                    xaf_parse_macros_imp_opts(tail(tail(opts)), al, onlymap, onlykeys, has_only)
                }
            }
        } else if (kw == ":only") {
            if (al_truthy(&(has_only)) || tail(opts).is_none()) {
                (None, None, None, None, None)
            } else {
                let ond = xaf_item_node(head(tail(opts)));
                if (!(al_eq(al_at(ond, 0), sym("list")))) {
                    (None, None, None, None, None)
                } else {
                    let (ok, om, oks) = xaf_parse_only_syms(al_at(ond, 1), HashMap::new(), None);
                    if ok.is_none() {
                        (None, None, None, None, None)
                    } else {
                        xaf_parse_macros_imp_opts(tail(tail(opts)), alias, om, oks, true)
                    }
                }
            }
        } else {
            (None, None, None, None, None)
        }
    }
}

/// Extract the `:as` alias symbol from an import option list, if present.
pub fn xaf_find_imp_alias(opts: Val) -> Val {
    if opts.is_none() {
        None
    } else {
        let kw = xaf_sym_low(xaf_item_node(head(opts)));
        if ((kw == ":as") && pairp(tail(opts))) {
            xaf_sym_low(xaf_item_node(head(tail(opts))))
        } else {
            xaf_find_imp_alias(tail(opts))
        }
    }
}

/// Detect module alias collisions across imports so Tier 1 folding never emits an ambiguous prefix.
pub fn xaf_collect_alias_conflicts(items: Val, mmods: Val, amap: Val) -> Val {
    if items.is_none() {
        amap
    } else {
        let nd = xaf_item_node(head(items));
        if (al_eq(al_at(nd, 0), sym("list")) && pairp(al_at(nd, 1))) {
            let xs = al_at(nd, 1);
            let hn = xaf_sym_low(xaf_item_node(head(xs)));
            if ((hn == "import") && pairp(tail(xs))) {
                let modn = xaf_sym_low(xaf_item_node(head(tail(xs))));
                if modn.is_none() {
                    xaf_collect_alias_conflicts(tail(items), mmods, amap)
                } else {
                    let al0 = xaf_find_imp_alias(tail(tail(xs)));
                    let al = (if al0.is_none() { modn } else { al0 });
                    let prev = amap.get(al);
                    let val = (if (mmods.contains_key(al) && (!(al == modn))) { "__conflict__" } else { (if ((!prev.is_none()) && (!(prev == modn))) { "__conflict__" } else { modn }) });
                    xaf_collect_alias_conflicts(tail(items), mmods, map_put(amap, al, val))
                }
            } else {
                xaf_collect_alias_conflicts(tail(items), mmods, amap)
            }
        } else {
            xaf_collect_alias_conflicts(tail(items), mmods, amap)
        }
    }
}

/// Activate a Tier 1 macro (`when`/`unless`/`when-let`/`if-let`) in the fold table unless shadowed or filtered.
pub fn xaf_t1_put_if_allowed(t1_map: XafStrmap, cname: String, pfx: String, onlymap: Val, has_only: Val, imp_syms: XafStrset, alias: Val) -> XafStrmap {
    if (t1_map.contains_key(cname) ||
        (alias.is_none() && imp_syms.contains_key(cname)) ||
        (al_truthy(&(has_only)) && onlymap.get(cname).is_none())) {
        t1_map
    } else {
        map_put(t1_map, cname, concat(pfx, cname))
    }
}

/// Update the fold context in source order upon encountering an `(import ...)` form.
pub fn xaf_apply_import_to_fctx(nd: Val, fctx: Val, mmods: Val, mod_exports: Val, aconf: Val) -> Val {
    if (fctx.is_none() || (!(al_eq(al_at(nd, 0), sym("list"))))) {
        fctx
    } else {
        let xs = al_at(nd, 1);
        if (xs.is_none() || tail(xs).is_none() || (!(xaf_sym_low(xaf_item_node(head(xs))) == "import"))) {
            fctx
        } else {
            let t1_map = al_at(fctx, 0);
            let t2_list = al_at(fctx, 1);
            let topdefs = al_at(fctx, 2);
            let mcnts = al_at(fctx, 3);
            let mod_locals = al_at(fctx, 4);
            let imp_syms = al_at(fctx, 5);
            let imp_aliases = al_at(fctx, 6);
            let has_opaque = al_at(fctx, 7);
            let file_topdefs = al_at(fctx, 8);
            let modn = xaf_sym_low(xaf_item_node(head(tail(xs))));
            if modn.is_none() {
                vec![t1_map, t2_list, topdefs, mcnts, mod_locals, imp_syms, imp_aliases, true, file_topdefs]
            } else {
                let (ok, alias, onlymap, onlykeys, has_only) = xaf_parse_macros_imp_opts(tail(tail(xs)), None, None, None, None);
                if ok.is_none() {
                    let al0 = xaf_find_imp_alias(tail(tail(xs)));
                    let aliases2 = (if al0.is_none() { imp_aliases } else { map_put(imp_aliases, al0, true) });
                    vec![t1_map, t2_list, topdefs, mcnts, mod_locals, imp_syms, aliases2, true, file_topdefs]
                } else {
                    let aliases2 = (if alias.is_none() { imp_aliases } else { map_put(imp_aliases, alias, true) });
                    let is_local_mod = mod_exports.contains_key(modn);
                    let is_std_macros = ((modn == "macros") && ((!mmods.contains_key("macros")) && (!al_truthy(&(is_local_mod)))));
                    let t1_new = if (al_truthy(&(is_std_macros)) && (alias.is_none() || (aconf.get(alias) == "macros"))) {
                        {
                            let pfx = (if alias.is_none() { "" } else { concat(alias, "/") });
                            let m1 = xaf_t1_put_if_allowed(t1_map, "when", pfx, onlymap, has_only, imp_syms, alias);
                            let m2 = xaf_t1_put_if_allowed(m1, "unless", pfx, onlymap, has_only, imp_syms, alias);
                            let m3 = xaf_t1_put_if_allowed(m2, "when-let", pfx, onlymap, has_only, imp_syms, alias);
                            let m4 = xaf_t1_put_if_allowed(m3, "if-let", pfx, onlymap, has_only, imp_syms, alias);
                            m4
                        }
                    } else {
                        t1_map
                    };
                    if (!alias.is_none()) {
                        vec![t1_new, t2_list, topdefs, mcnts, mod_locals, imp_syms, aliases2, has_opaque, file_topdefs]
                    } else if al_truthy(&(has_only)) {
                        vec![
                            t1_new,
                            t2_list,
                            topdefs,
                            mcnts,
                            mod_locals,
                            xaf_put_str_list(onlykeys, imp_syms),
                            aliases2,
                            has_opaque,
                            file_topdefs
                        ]
                    } else if al_truthy(&(is_local_mod)) {
                        vec![
                            t1_new,
                            t2_list,
                            topdefs,
                            mcnts,
                            mod_locals,
                            xaf_put_str_list(mod_exports.get(modn), imp_syms),
                            aliases2,
                            has_opaque,
                            file_topdefs
                        ]
                    } else if al_truthy(&(is_std_macros)) {
                        vec![
                            t1_new,
                            t2_list,
                            topdefs,
                            mcnts,
                            mod_locals,
                            xaf_put_str_list(xaf_macros_exports_list(), imp_syms),
                            aliases2,
                            has_opaque,
                            file_topdefs
                        ]
                    } else {
                        vec![t1_new, t2_list, topdefs, mcnts, mod_locals, imp_syms, aliases2, true, file_topdefs]
                    }
                }
            }
        }
    }
}

/// Check whether a head symbol matches any currently active Tier 1 macro name (bare or aliased).
pub fn xaf_t1_uses_name_p(t1_map: XafStrmap, nm: String) -> bool {
    (
        (t1_map.get("when") == nm) ||
        (
            (t1_map.get("unless") == nm) ||
            ((t1_map.get("when-let") == nm) || (t1_map.get("if-let") == nm))
        )
    )
}

/// Test whether a list head is an active Tier 1 macro in the current lexical scope.
pub fn xaf_is_t1_active_head_p(hn: Val, bound: Val) -> Val {
    let fctx = bound.get("__xaf_fold_ctx__");
    if (fctx.is_none() || hn.is_none()) {
        None
    } else {
        xaf_t1_uses_name_p(al_at(fctx, 0), hn)
    }
}

/// Resolve the emitted name for a Tier 1 macro if imported and unshadowed in the current scope.
pub fn xaf_t1_target(cname: Val, bound: Val, fctx: Val) -> Val {
    let target = (al_at(fctx, 0)).get(cname);
    if target.is_none() {
        None
    } else if al_truthy(&(xaf_core_unshadowed_p(target, bound, fctx))) {
        target
    } else {
        None
    }
}

/// Tier 2 harvesting: validate pure quasiquote template macros
/// Check string membership in a list (used for gensym scope tracking).
pub fn xaf_list_mem_str(xs: XafStrlist, s: String) -> bool {
    xaf_any_p(
        xs,
        (|x| {
            (x == s)
        })
    )
}

/// Reject special forms, contracts, and proof directives as Tier 2 foldable macro names.
pub fn xaf_t2_reserved_name_p(nm: Val) -> Val {
    al_or(
        xaf_thread_bad_head_p(nm),
        || (
            (nm == "requires") ||
            (
                (nm == "ensures") ||
                (
                    (nm == "decreases") ||
                    (
                        (nm == "invariant") ||
                        (
                            (nm == "law") ||
                            ((nm == "bidi-law") || ((nm == "verify-theorem") || ((nm == "nil") || (nm == "t"))))
                        )
                    )
                )
            )
        )
    )
}

/// Validate a Tier 2 macro's parameter list (unique plain binders, no `&rest` or `#` suffix).
pub fn xaf_t2_parse_params(pitems: Val, seen: Val, acc: Val) -> Val {
    if pitems.is_none() {
        if acc.is_none() {
            (None, None, None)
        } else {
            (true, reverse(acc), seen)
        }
    } else {
        let pnd = xaf_item_node(head(pitems));
        if (!al_truthy(&(xaf_is_sym_node(pnd)))) {
            (None, None, None)
        } else {
            let low = al_at(pnd, 2);
            if ((!al_truthy(&(xaf_valid_macro_binder_p(low)))) ||
                al_truthy(&(xaf_has_trailing_hash_p(low))) ||
                seen.contains_key(low)) {
                (None, None, None)
            } else {
                xaf_t2_parse_params(tail(pitems), map_put(seen, low, true), cons(low, acc))
            }
        }
    }
}

/// Check that all items inside a quoted list literal in a template contain no unquotes or `#` symbols.
pub fn xaf_t2_quote_literal_ok_items(items: Vec<Vec<Val>>) -> bool {
    xaf_all_p(
        items,
        (|it| {
            xaf_t2_quote_literal_ok_p(xaf_item_node(it))
        })
    )
}

/// Verify a quoted datum inside a Tier 2 template is a pure constant without unquotes or gensym suffixes.
pub fn xaf_t2_quote_literal_ok_p(nd: Val) -> Val {
    let k = al_at(nd, 0);
    if al_eq(k, sym("atom")) {
        (!al_truthy(&(xaf_has_trailing_hash_node_p(nd))))
    } else if al_eq(k, sym("quote")) {
        if (al_at(nd, 1) == "'") {
            xaf_t2_quote_literal_ok_p(xaf_item_node(al_at(nd, 2)))
        } else {
            None
        }
    } else if al_eq(k, sym("list")) {
        if (!al_truthy(&(xaf_is_unq_splice_p(nd)))) {
            if (!al_truthy(&(xaf_is_any_qq_p(nd)))) {
                (if xaf_unq_inner(nd).is_none() { xaf_t2_quote_literal_ok_items(al_at(nd, 1)) } else { None })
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

/// Validate `let`/`let*` bindings in a Tier 2 template, tracking in-scope auto-gensyms and module safety.
pub fn xaf_t2_validate_let_bnds(bitems: Val, pset: Val, gs_scope: Val, seq_p: Val, used: Val, seen_lhs: Val, new_gs: Val, fctx: Val) -> Val {
    if bitems.is_none() {
        (true, used, (if al_truthy(&(seq_p)) { gs_scope } else { xaf_append(new_gs, gs_scope) }))
    } else {
        let bnd = xaf_item_node(head(bitems));
        if ((!(al_eq(al_at(bnd, 0), sym("list")))) || (!(xaf_list_len(al_at(bnd, 1)) == 2))) {
            (None, None, None)
        } else {
            let lhs = xaf_item_node(head(al_at(bnd, 1)));
            let rhs = xaf_item_node(head(tail(al_at(bnd, 1))));
            let (ok1, u1) = xaf_t2_validate_tmpl(rhs, pset, gs_scope, used, fctx);
            if ok1.is_none() {
                (None, None, None)
            } else if al_truthy(&(xaf_is_gs_node_p(lhs))) {
                let gs = al_at(lhs, 2);
                if (al_truthy(&(xaf_list_mem_str(gs_scope, gs))) || al_truthy(&(xaf_list_mem_str(seen_lhs, gs)))) {
                    (None, None, None)
                } else {
                    xaf_t2_validate_let_bnds(tail(bitems), pset, (if al_truthy(&(seq_p)) { cons(gs, gs_scope) } else { gs_scope }), seq_p, u1, cons(gs, seen_lhs), cons(gs, new_gs), fctx)
                }
            } else {
                let (ok2, u2) = xaf_t2_validate_binder_node(lhs, pset, gs_scope, u1, fctx);
                if ok2.is_none() {
                    (None, None, None)
                } else {
                    xaf_t2_validate_let_bnds(tail(bitems), pset, gs_scope, seq_p, u2, seen_lhs, new_gs, fctx)
                }
            }
        }
    }
}

/// Verify that a list of CST items inside a Tier-2 static type position is static and module-safe.
pub fn xaf_t2_static_type_items_ok_p(items: Val, fctx: Val) -> Val {
    if items.is_none() {
        true
    } else if al_truthy(&(xaf_t2_static_type_ok_p(xaf_item_node(head(items)), fctx))) {
        xaf_t2_static_type_items_ok_p(tail(items), fctx)
    } else {
        None
    }
}

/// Verify that a Tier-2 template static type CST node (lambda return type or typed binder annotation)
/// is purely static (allowing singleton `'sym` types, rejecting `,`, `,@`, `` ` ``, or `x#`) and module-safe.
pub fn xaf_t2_static_type_ok_p(nd: Val, fctx: Val) -> Val {
    if (!xaf_unq_inner(nd).is_none()) {
        None
    } else if al_truthy(&(xaf_is_unq_splice_p(nd))) {
        None
    } else if al_truthy(&(xaf_is_any_qq_p(nd))) {
        None
    } else if al_truthy(&(xaf_has_trailing_hash_node_p(nd))) {
        None
    } else if al_eq(al_at(nd, 0), sym("quote")) {
        if (al_at(nd, 1) == "'") {
            {
                let inner = xaf_item_node(al_at(nd, 2));
                if al_truthy(&(xaf_is_sym_node(inner))) {
                    (!al_truthy(&(xaf_has_trailing_hash_node_p(inner))))
                } else {
                    None
                }
            }
        } else {
            None
        }
    } else if al_eq(al_at(nd, 0), sym("atom")) {
        if al_truthy(&(xaf_is_sym_node(nd))) {
            (!(al_truthy(&(xaf_tmpl_sym_mod_unsafe_p(al_at(nd, 2), fctx)))))
        } else {
            true
        }
    } else if al_eq(al_at(nd, 0), sym("list")) {
        if (xaf_list_head_low(nd) == "quote") {
            let xs = al_at(nd, 1);
            if pairp(tail(xs)) {
                if tail(tail(xs)).is_none() {
                    {
                        let inner = xaf_item_node(head(tail(xs)));
                        if al_truthy(&(xaf_is_sym_node(inner))) {
                            (!al_truthy(&(xaf_has_trailing_hash_node_p(inner))))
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
            xaf_t2_static_type_items_ok_p(al_at(nd, 1), fctx)
        }
    } else if al_eq(al_at(nd, 0), sym("vec")) {
        xaf_t2_static_type_items_ok_p(al_at(nd, 1), fctx)
    } else if al_eq(al_at(nd, 0), sym("dot")) {
        if al_truthy(&(xaf_t2_static_type_items_ok_p(al_at(nd, 1), fctx))) {
            xaf_t2_static_type_ok_p(xaf_item_node(al_at(nd, 2)), fctx)
        } else {
            None
        }
    } else {
        None
    }
}

/// Validate a non-gensym, non-&rest Tier-2 binder (unquoted param, plain sym, or typed `(var Type)` with static type).
// local
fn xaf_t2_validate_binder_node(nd: Val, pset: Val, gs_scope: Val, used: Val, fctx: Val) -> Val {
    if (!xaf_unq_inner(nd).is_none()) {
        xaf_t2_validate_tmpl(nd, pset, gs_scope, used, fctx)
    } else if al_truthy(&(xaf_is_sym_node(nd))) {
        let bnm = al_at(nd, 2);
        if (al_truthy(&(xaf_valid_macro_binder_p(bnm))) &&
            (!al_truthy(&(xaf_has_trailing_hash_p(bnm)))) &&
            (!(al_truthy(&(xaf_binder_mod_unsafe_p(bnm, fctx))))) &&
            (!(al_truthy(&(xaf_tmpl_sym_mod_unsafe_p(bnm, fctx)))))) {
            (true, used)
        } else {
            (None, None)
        }
    } else if (al_eq(al_at(nd, 0), sym("list")) && pairp(al_at(nd, 1)) && pairp(tail(al_at(nd, 1)))) {
        let v0 = xaf_item_node(head(al_at(nd, 1)));
        if (!al_truthy(&(xaf_is_sym_node(v0)))) {
            (None, None)
        } else {
            let bnm = al_at(v0, 2);
            if (al_truthy(&(xaf_valid_macro_binder_p(bnm))) &&
                (!al_truthy(&(xaf_has_trailing_hash_p(bnm)))) &&
                (!(al_truthy(&(xaf_binder_mod_unsafe_p(bnm, fctx))))) &&
                (!(al_truthy(&(xaf_tmpl_sym_mod_unsafe_p(bnm, fctx))))) &&
                al_truthy(&(xaf_t2_static_type_items_ok_p(tail(al_at(nd, 1)), fctx)))) {
                (true, used)
            } else {
                (None, None)
            }
        }
    } else {
        (None, None)
    }
}

/// Validate `lambda`/`bind` parameter lists in a Tier 2 template for unique gensyms, static typed binders, and trailing `&rest`.
pub fn xaf_t2_validate_sym_binders(vitems: Val, pset: Val, gs_scope: Val, used: Val, seen_lhs: Val, new_gs: Val, fctx: Val, allow_rest: Val) -> Val {
    if vitems.is_none() {
        (true, used, xaf_append(new_gs, gs_scope))
    } else {
        let vnd = xaf_item_node(head(vitems));
        if (al_truthy(&(xaf_is_sym_node(vnd))) && (al_at(vnd, 2) == "&rest")) {
            if (al_truthy(&(allow_rest)) && pairp(tail(vitems)) && tail(tail(vitems)).is_none()) {
                xaf_t2_validate_sym_binders(tail(vitems), pset, gs_scope, used, seen_lhs, new_gs, fctx, None)
            } else {
                (None, None, None)
            }
        } else if al_truthy(&(xaf_is_gs_node_p(vnd))) {
            let gs = al_at(vnd, 2);
            if (al_truthy(&(xaf_list_mem_str(gs_scope, gs))) || al_truthy(&(xaf_list_mem_str(seen_lhs, gs)))) {
                (None, None, None)
            } else {
                xaf_t2_validate_sym_binders(tail(vitems), pset, gs_scope, used, cons(gs, seen_lhs), cons(gs, new_gs), fctx, allow_rest)
            }
        } else {
            let (ok1, u1) = xaf_t2_validate_binder_node(vnd, pset, gs_scope, used, fctx);
            if ok1.is_none() {
                (None, None, None)
            } else {
                xaf_t2_validate_sym_binders(tail(vitems), pset, gs_scope, u1, seen_lhs, new_gs, fctx, allow_rest)
            }
        }
    }
}

/// Validate `case` clauses in a Tier 2 template, allowing constant tags or unquoted parameter tags.
pub fn xaf_t2_validate_case_cls(cls: Val, pset: Val, gs_scope: Val, used: Val, fctx: Val) -> Val {
    if cls.is_none() {
        (true, used)
    } else {
        let cnd = xaf_item_node(head(cls));
        if ((!(al_eq(al_at(cnd, 0), sym("list")))) || (al_at(cnd, 1)).is_none()) {
            (None, None)
        } else {
            let tag = xaf_item_node(head(al_at(cnd, 1)));
            let body = tail(al_at(cnd, 1));
            if (!xaf_unq_inner(tag).is_none()) {
                let (okt, ut) = xaf_t2_validate_tmpl(tag, pset, gs_scope, used, fctx);
                if okt.is_none() {
                    (None, None)
                } else {
                    let (okb, ub) = xaf_t2_validate_items(body, pset, gs_scope, ut, fctx);
                    if okb.is_none() {
                        (None, None)
                    } else {
                        xaf_t2_validate_case_cls(tail(cls), pset, gs_scope, ub, fctx)
                    }
                }
            } else if (!al_truthy(&(xaf_t2_quote_literal_ok_p(tag)))) {
                (None, None)
            } else {
                let (okb, ub) = xaf_t2_validate_items(body, pset, gs_scope, used, fctx);
                if okb.is_none() {
                    (None, None)
                } else {
                    xaf_t2_validate_case_cls(tail(cls), pset, gs_scope, ub, fctx)
                }
            }
        }
    }
}

/// Validate `match`/`recv-match` clauses in a Tier 2 template, checking pattern binder safety.
pub fn xaf_t2_validate_match_cls(cls: Val, pset: Val, gs_scope: Val, used: Val, fctx: Val, is_recv: Val) -> Val {
    if cls.is_none() {
        (true, used)
    } else {
        let cnd = xaf_item_node(head(cls));
        if ((!(al_eq(al_at(cnd, 0), sym("list")))) ||
            (al_at(cnd, 1)).is_none() ||
            (tail(al_at(cnd, 1))).is_none()) {
            (None, None)
        } else {
            let pat = xaf_item_node(head(al_at(cnd, 1)));
            let rest = tail(al_at(cnd, 1));
            let is_after = if al_truthy(&(is_recv)) {
                (
                    al_eq(al_at(pat, 0), sym("list")) &&
                    (pairp(al_at(pat, 1)) && (xaf_sym_low(xaf_item_node(head(al_at(pat, 1)))) == ":after"))
                )
            } else {
                None
            };
            if ((!al_truthy(&(is_after))) && (!(al_truthy(&(xaf_pat_binders_mod_ok_p(pat, fctx)))))) {
                (None, None)
            } else {
                let (okp, up) = xaf_t2_validate_tmpl(pat, pset, gs_scope, used, fctx);
                if okp.is_none() {
                    (None, None)
                } else {
                    let (okb, ub) = xaf_t2_validate_items(rest, pset, gs_scope, up, fctx);
                    if okb.is_none() {
                        (None, None)
                    } else {
                        xaf_t2_validate_match_cls(tail(cls), pset, gs_scope, ub, fctx, is_recv)
                    }
                }
            }
        }
    }
}

/// Validate every item in a Tier 2 template list and accumulate which macro parameters are referenced.
pub fn xaf_t2_validate_items(items: Val, pset: Val, gs_scope: Val, used: Val, fctx: Val) -> Val {
    if items.is_none() {
        (true, used)
    } else {
        let (ok1, u1) = xaf_t2_validate_tmpl(xaf_item_node(head(items)), pset, gs_scope, used, fctx);
        if ok1.is_none() {
            (None, None)
        } else {
            xaf_t2_validate_items(tail(items), pset, gs_scope, u1, fctx)
        }
    }
}

/// Certify that a quasiquoted `defmacro` body is a pure, hygienic Tier 2 template safe for anti-unification.
pub fn xaf_t2_validate_tmpl(nd: Val, pset: Val, gs_scope: Val, used: Val, fctx: Val) -> Val {
    if (al_truthy(&(xaf_is_unq_splice_p(nd))) || al_truthy(&(xaf_is_any_qq_p(nd)))) {
        (None, None)
    } else if (!xaf_unq_inner(nd).is_none()) {
        let u = xaf_unq_inner(nd);
        if (al_truthy(&(xaf_is_sym_node(u))) && pset.contains_key(al_at(u, 2))) {
            (true, map_put(used, al_at(u, 2), true))
        } else {
            (None, None)
        }
    } else {
        let k = al_at(nd, 0);
        if al_eq(k, sym("atom")) {
            if al_truthy(&(xaf_is_gs_node_p(nd))) {
                if al_truthy(&(xaf_list_mem_str(gs_scope, al_at(nd, 2)))) {
                    (true, used)
                } else {
                    (None, None)
                }
            } else if al_truthy(&(xaf_has_trailing_hash_node_p(nd))) {
                (None, None)
            } else if (al_truthy(&(xaf_is_sym_node(nd))) &&
                al_truthy(&(xaf_tmpl_sym_mod_unsafe_p(al_at(nd, 2), fctx)))) {
                (None, None)
            } else {
                (true, used)
            }
        } else if al_eq(k, sym("quote")) {
            if ((al_at(nd, 1) == "'") && al_truthy(&(xaf_t2_quote_literal_ok_p(xaf_item_node(al_at(nd, 2)))))) {
                (true, used)
            } else {
                (None, None)
            }
        } else if al_eq(k, sym("list")) {
            let items = al_at(nd, 1);
            if items.is_none() {
                (true, used)
            } else {
                let hd = xaf_item_node(head(items));
                let hn = xaf_sym_low(hd);
                if (hn == "quote") {
                    if ((xaf_list_len(items) == 2) &&
                        al_truthy(&(xaf_t2_quote_literal_ok_p(xaf_item_node(head(tail(items))))))) {
                        (true, used)
                    } else {
                        (None, None)
                    }
                } else if (((hn == "let") ||
                        (hn == "let*") ||
                        ((hn == "par-let") &&
                            (xaf_list_len(items) >= 3) &&
                            al_eq(al_at(xaf_item_node(head(tail(items))), 0), sym("list")) &&
                            al_truthy(&(xaf_all_bnds_valid_p(al_at(xaf_item_node(head(tail(items))), 1)))))) &&
                    (xaf_list_len(items) >= 3) &&
                    al_eq(al_at(xaf_item_node(head(tail(items))), 0), sym("list"))) {
                    let (okb, ub, gs2) = xaf_t2_validate_let_bnds(al_at(xaf_item_node(head(tail(items))), 1), pset, gs_scope, (hn == "let*"), used, None, None, fctx);
                    if okb.is_none() {
                        (None, None)
                    } else {
                        xaf_t2_validate_items(tail(tail(items)), pset, gs2, ub, fctx)
                    }
                } else if ((hn == "lambda") &&
                    (xaf_list_len(items) >= 3) &&
                    al_eq(al_at(xaf_item_node(head(tail(items))), 0), sym("list"))) {
                    let (okp, up, gs2) = xaf_t2_validate_sym_binders(al_at(xaf_item_node(head(tail(items))), 1), pset, gs_scope, used, None, None, fctx, true);
                    if okp.is_none() {
                        (None, None)
                    } else {
                        let (lhdr, lbody) = xaf_skip_lambda_header(tail(tail(items)));
                        if (!(al_truthy(&(xaf_t2_static_type_items_ok_p(lhdr, fctx))))) {
                            (None, None)
                        } else {
                            xaf_t2_validate_items(lbody, pset, gs2, up, fctx)
                        }
                    }
                } else if (((hn == "mv-let") || (hn == "bind")) &&
                    (xaf_list_len(items) >= 4) &&
                    al_eq(al_at(xaf_item_node(head(tail(items))), 0), sym("list"))) {
                    let (okpr, upr) = xaf_t2_validate_tmpl(xaf_item_node(nth(2, items)), pset, gs_scope, used, fctx);
                    if okpr.is_none() {
                        (None, None)
                    } else {
                        let (okv, uv, gs2) = xaf_t2_validate_sym_binders(al_at(xaf_item_node(head(tail(items))), 1), pset, gs_scope, upr, None, None, fctx, None);
                        if okv.is_none() {
                            (None, None)
                        } else {
                            xaf_t2_validate_items(tail(tail(tail(items))), pset, gs2, uv, fctx)
                        }
                    }
                } else if ((hn == "case") && (xaf_list_len(items) >= 2)) {
                    let (okk, uk) = xaf_t2_validate_tmpl(xaf_item_node(head(tail(items))), pset, gs_scope, used, fctx);
                    if okk.is_none() {
                        (None, None)
                    } else {
                        xaf_t2_validate_case_cls(tail(tail(items)), pset, gs_scope, uk, fctx)
                    }
                } else if ((hn == "match") && (xaf_list_len(items) >= 2)) {
                    let (oks, us) = xaf_t2_validate_tmpl(xaf_item_node(head(tail(items))), pset, gs_scope, used, fctx);
                    if oks.is_none() {
                        (None, None)
                    } else {
                        xaf_t2_validate_match_cls(tail(tail(items)), pset, gs_scope, us, fctx, None)
                    }
                } else if (hn == "recv-match") {
                    xaf_t2_validate_match_cls(tail(items), pset, gs_scope, used, fctx, true)
                } else {
                    xaf_t2_validate_items(items, pset, gs_scope, used, fctx)
                }
            }
        } else {
            (None, None)
        }
    }
}

/// Ensure every declared Tier 2 macro parameter appears at least once in its template.
pub fn xaf_t2_all_params_used_p(params: Val, used: Val) -> Val {
    if params.is_none() {
        true
    } else if used.contains_key(head(params)) {
        xaf_t2_all_params_used_p(tail(params), used)
    } else {
        None
    }
}

/// Recognize a bare type-variable symbol valid in a parameterized `impl` constraint list
/// (plain non-builtin, non-keyword, non-`!`, unqualified identifier).
// local
fn xaf_impl_tyvar_sym_p(nd: Vec<Val>) -> bool {
    if al_truthy(&(xaf_is_sym_node(nd))) {
        {
            let s = al_at(nd, 2);
            (
                (s.len() > 0) &&
                (
                    (!(al_at(s, 0) == 58)) &&
                    (
                        (!(al_at(s, 0) == 33)) &&
                        ((bytes_find_byte(s, 0, 47) < 0) && (!al_truthy(&(xaf_is_builtin_type_name_p(s)))))
                    )
                )
            )
        }
    } else {
        None
    }
}

/// Recognize a trait name symbol inside a `(tyvar Trait ...)` constraint clause.
// local
fn xaf_impl_trait_sym_p(nd: Vec<Val>) -> bool {
    if al_truthy(&(xaf_is_sym_node(nd))) {
        {
            let s = al_at(nd, 2);
            ((s.len() > 0) && ((!(al_at(s, 0) == 58)) && (!(al_at(s, 0) == 33))))
        }
    } else {
        None
    }
}

/// Check whether one element of an `impl` constraint list is `(tyvar Trait ...)`, a bare tyvar, or an `!e` effect var.
// local
fn xaf_impl_cons_elem_p(it: Vec<Val>) -> bool {
    let nd = xaf_item_node(it);
    if (al_eq(al_at(nd, 0), sym("list")) && pairp(al_at(nd, 1))) {
        let xs = al_at(nd, 1);
        if al_truthy(&(xaf_impl_tyvar_sym_p(xaf_item_node(head(xs))))) {
            xaf_all_p(
                tail(xs),
                (|t_it| {
                    xaf_impl_trait_sym_p(xaf_item_node(t_it))
                })
            )
        } else {
            None
        }
    } else if al_truthy(&(xaf_impl_tyvar_sym_p(nd))) {
        true
    } else if al_truthy(&(xaf_is_sym_node(nd))) {
        let s = al_at(nd, 2);
        ((s.len() > 1) && ((al_at(s, 0) == 33) && (!al_truthy(&(xaf_cap_sym_p(s))))))
    } else {
        None
    }
}

/// Recognize the leading constraint list `((a Ord) ...)` (or single bare tyvar `(a)`) of a parameterized `impl`,
/// distinguishing it from concrete `(Trait Type ...)` headers even when the first body form is a macro call.
// local
fn xaf_impl_cons_shape_p(nd: Vec<Val>) -> bool {
    if al_eq(al_at(nd, 0), sym("list")) {
        if pairp(al_at(nd, 1)) {
            {
                let xs = al_at(nd, 1);
                let x0 = xaf_item_node(head(xs));
                if (al_eq(al_at(x0, 0), sym("list")) || tail(xs).is_none()) {
                    xaf_all_p(
                        xs,
                        (|it| {
                            xaf_impl_cons_elem_p(it)
                        })
                    )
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
}

/// Split the arguments after `trait` or `impl` into `(values hdr-items member-items)`, keeping
/// `:super <arg>` on `trait` and a leading `<constraints> <trait-app>` pair on parameterized `impl` as header.
// local
fn xaf_split_trait_impl_hdr(hn: String, args: Vec<Vec<Val>>) -> Val {
    if args.is_none() {
        (None, None)
    } else {
        let a0 = head(args);
        let rest = tail(args);
        if ((hn == "trait") &&
            pairp(rest) &&
            (xaf_sym_low(xaf_item_node(head(rest))) == ":super") &&
            pairp(tail(rest))) {
            (vec![a0, head(rest), head(tail(rest))], tail(tail(rest)))
        } else if ((hn == "impl") &&
            pairp(rest) &&
            al_truthy(&(xaf_t15_pimpl_hdr_p(xaf_item_node(a0), xaf_item_node(head(rest)))))) {
            (vec![a0, head(rest)], tail(rest))
        } else {
            (vec![a0], rest)
        }
    }
}

/// Name bound by one `trait` or `impl` member: the head of a bodyless method declaration, an associated
/// type `(:type Name ...)`, or the defined name of a `def`/`def-`/`defun`/`defun-local` member.
// local
fn xaf_trait_impl_member_name(nd: Val) -> Val {
    if (!(al_eq(al_at(nd, 0), sym("list")) && pairp(al_at(nd, 1)))) {
        None
    } else {
        let xs = al_at(nd, 1);
        let hn = xaf_sym_low(xaf_item_node(head(xs)));
        if hn.is_none() {
            None
        } else if (hn == ":type") {
            xaf_t15_assoc_member_name(nd)
        } else if al_truthy(&(xaf_defun_head_p(hn))) {
            if pairp(tail(xs)) {
                xaf_type_hdr_name(xaf_item_node(head(tail(xs))))
            } else {
                None
            }
        } else {
            hn
        }
    }
}

/// Collect the member names declared by every `trait` and defined by every `impl` in top-level and direct
/// `(module ...)` bodies (capped at one module level) so folding never emits a call those methods would capture.
// local
fn xaf_collect_trait_impl_defs_in(items: Val, acc: Val, in_mod: bool) -> Val {
    if items.is_none() {
        acc
    } else {
        let nd = xaf_item_node(head(items));
        if (!(al_eq(al_at(nd, 0), sym("list")) && pairp(al_at(nd, 1)))) {
            xaf_collect_trait_impl_defs_in(tail(items), acc, in_mod)
        } else {
            let xs = al_at(nd, 1);
            let hn = xaf_sym_low(xaf_item_node(head(xs)));
            if ((!al_truthy(&(in_mod))) && (hn == "module") && pairp(tail(xs))) {
                xaf_collect_trait_impl_defs_in(tail(items), xaf_collect_trait_impl_defs_in(tail(tail(xs)), acc, true), None)
            } else if (al_truthy(&(xaf_trait_impl_head_p(hn))) && pairp(tail(xs))) {
                let (_hdr, members) = xaf_split_trait_impl_hdr(hn, tail(xs));
                xaf_collect_trait_impl_defs_in(tail(items), xaf_collect_member_names(members, acc), in_mod)
            } else {
                xaf_collect_trait_impl_defs_in(tail(items), acc, in_mod)
            }
        }
    }
}

/// Entry point collecting trait/impl member names for fold-shadowing checks.
// local
fn xaf_collect_trait_impl_defs(items: Val, acc: Val) -> Val {
    xaf_collect_trait_impl_defs_in(items, acc, None)
}

/// Fold one trait/impl body into the shadow set, skipping members that declare no name.
// local
fn xaf_collect_member_names(members: Val, acc: Val) -> Val {
    if members.is_none() {
        acc
    } else {
        let nm = xaf_trait_impl_member_name(xaf_item_node(head(members)));
        xaf_collect_member_names(tail(members), (if nm.is_none() { acc } else { map_put(acc, nm, true) }))
    }
}

/// Recognize the `trait` and `impl` declaration heads, whose headers and method declarations
/// are never expression sites for rewriting, folding, or discovery.
// local
fn xaf_trait_impl_head_p(name: Val) -> Val {
    ((name == "trait") || (name == "impl"))
}

/// Reject top-level definition forms, quotes, and unquoted heads as Tier 2 template roots.
pub fn xaf_t2_bad_tmpl_head_p(hd: Val) -> Val {
    if (!xaf_unq_inner(hd).is_none()) {
        true
    } else {
        al_or(
            xaf_is_unq_splice_p(hd),
            || al_or(
                xaf_is_any_qq_p(hd),
                || al_or(
                    xaf_has_trailing_hash_node_p(hd),
                    || {
                        let hn = xaf_sym_low(hd);
                        if (hn == "def") {
                            true
                        } else {
                            if (hn == "defun") {
                                true
                            } else {
                                if (hn == "def-") {
                                    true
                                } else {
                                    if (hn == "defun-local") {
                                        true
                                    } else {
                                        if (hn == "defmacro") {
                                            true
                                        } else {
                                            if (hn == "defvar") {
                                                true
                                            } else {
                                                if (hn == "struct") {
                                                    true
                                                } else {
                                                    if (hn == "defstruct") {
                                                        true
                                                    } else {
                                                        if (hn == "data") {
                                                            true
                                                        } else {
                                                            if (hn == "module") {
                                                                true
                                                            } else {
                                                                if (hn == "import") {
                                                                    true
                                                                } else {
                                                                    if (hn == "export") {
                                                                        true
                                                                    } else {
                                                                        if (hn == "extern-c") {
                                                                            true
                                                                        } else {
                                                                            if (hn == "export-c") {
                                                                                true
                                                                            } else {
                                                                                al_or(
                                                                                    xaf_trait_impl_head_p(hn),
                                                                                    || (
                                                                                        (hn == "pack-dyn") ||
                                                                                        ((hn == "quote") || ((hn == "quasiquote") || ((hn == "unquote") || (hn == "unquote-splicing"))))
                                                                                    )
                                                                                )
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
                )
            )
        )
    }
}

/// Harvest unique, unshadowed pure quasiquote `defmacro` definitions in a scope as Tier 2 fold specs.
pub fn xaf_collect_t2_macros(items: Val, topdefs: Val, mcnts: Val, fctx0: Val, acc: Val) -> Val {
    if items.is_none() {
        reverse(acc)
    } else {
        let nd = xaf_item_node(head(items));
        if (al_eq(al_at(nd, 0), sym("list")) &&
            (xaf_list_len(al_at(nd, 1)) == 4) &&
            (xaf_list_head_low(nd) == "defmacro")) {
            let xs = al_at(nd, 1);
            let mnd = xaf_item_node(head(tail(xs)));
            let pnd = xaf_item_node(nth(2, xs));
            let bnd = xaf_item_node(nth(3, xs));
            let mlow = xaf_sym_low(mnd);
            if ((!mlow.is_none()) &&
                al_truthy(&(xaf_valid_macro_binder_p(mlow))) &&
                (!al_truthy(&(xaf_t2_reserved_name_p(mlow)))) &&
                (mcnts.get(mlow) == 1) &&
                topdefs.get(mlow).is_none() &&
                al_eq(al_at(pnd, 0), sym("list"))) {
                let (okp, params, pset) = xaf_t2_parse_params(al_at(pnd, 1), HashMap::new(), None);
                let tmpl = (if al_truthy(&(okp)) { xaf_qq_inner(bnd) } else { None });
                if (al_truthy(&(okp)) &&
                    (!tmpl.is_none()) &&
                    al_eq(al_at(tmpl, 0), sym("list")) &&
                    pairp(al_at(tmpl, 1)) &&
                    (!(al_truthy(&(xaf_t2_bad_tmpl_head_p(xaf_item_node(head(al_at(tmpl, 1))))))))) {
                    let (okt, used) = xaf_t2_validate_tmpl(tmpl, pset, None, HashMap::new(), fctx0);
                    if (al_truthy(&(okt)) && al_truthy(&(xaf_t2_all_params_used_p(params, used)))) {
                        xaf_collect_t2_macros(tail(items), topdefs, mcnts, fctx0, cons(
                            vec![al_at(mnd, 1), mlow, params, tmpl, xaf_disc_tmpl_free_syms(tmpl, HashMap::new(), None)],
                            acc
                        ))
                    } else {
                        xaf_collect_t2_macros(tail(items), topdefs, mcnts, fctx0, acc)
                    }
                } else {
                    xaf_collect_t2_macros(tail(items), topdefs, mcnts, fctx0, acc)
                }
            } else {
                xaf_collect_t2_macros(tail(items), topdefs, mcnts, fctx0, acc)
            }
        } else {
            xaf_collect_t2_macros(tail(items), topdefs, mcnts, fctx0, acc)
        }
    }
}

/// Initialize a scope's fold context with harvested definitions, module-local tables, and Tier 2 macro specs.
pub fn xaf_build_fold_ctx_init(items: Val, is_mod: Val, file_topdefs: Val) -> Val {
    let (topdefs, mcnts) = xaf_collect_scope_defs(items, HashMap::new(), HashMap::new());
    let mod_locals = (if al_truthy(&(is_mod)) { xaf_put_str_list(map_keys(mcnts), topdefs) } else { None });
    let ftd = (if file_topdefs.is_none() { topdefs } else { file_topdefs });
    let fctx0 = vec![HashMap::new(), None, topdefs, mcnts, mod_locals, HashMap::new(), HashMap::new(), None, ftd];
    let t2_list = xaf_collect_t2_macros(items, topdefs, mcnts, fctx0, None);
    vec![HashMap::new(), t2_list, topdefs, mcnts, mod_locals, HashMap::new(), HashMap::new(), None, ftd]
}

/// Tier 1 Folding: when, unless, when-let, if-let
/// Check whether a `(progn ...)` branch can be spliced into `when`/`unless`/`when-let` without losing comments.
pub fn xaf_progn_unwrap_ok_p(nd: Val, it: Val, nb: Val, fctx: Val) -> Val {
    if al_eq(al_at(nd, 0), sym("list")) {
        if (xaf_list_head_low(nd) == "progn") {
            if pairp(tail(al_at(nd, 1))) {
                if al_truthy(&(xaf_core_unshadowed_p("progn", nb, fctx))) {
                    (
                        (!(al_truthy(&(xaf_item_has_cmts_p(head(al_at(nd, 1))))))) &&
                        ((xaf_strip_blank_triv(al_at(nd, 2), None)).is_none() && (xaf_item_eol(it).len() == 0))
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
}

/// Tier 1 fold: rewrite `(if c body nil)` to `when` and `(if c nil body)` to `unless` with shrinkage/comment checks.
pub fn xaf_try_fold_if_t1(nd: Val, bound: Val) -> Val {
    let fctx = bound.get("__xaf_fold_ctx__");
    if (fctx.is_none() ||
        (!(al_eq(al_at(nd, 0), sym("list")))) ||
        (!(xaf_list_len(al_at(nd, 1)) == 4))) {
        (None, nd)
    } else {
        let items = al_at(nd, 1);
        let hd_it = head(items);
        let c_it = head(tail(items));
        let thn_it = nth(2, items);
        let els_it = nth(3, items);
        let thn_nd = xaf_item_node(thn_it);
        let els_nd = xaf_item_node(els_it);
        let thn_nil = (xaf_sym_low(thn_nd) == "nil");
        let els_nil = (xaf_sym_low(els_nd) == "nil");
        if ((!(xaf_sym_low(xaf_item_node(hd_it)) == "if")) ||
            al_truthy(&(xaf_item_has_cmts_p(hd_it))) ||
            (!(al_truthy(&(xaf_core_unshadowed_p("if", bound, fctx))))) ||
            (!(al_truthy(&(xaf_core_unshadowed_p("nil", bound, fctx)))))) {
            (None, nd)
        } else if (al_truthy(&(els_nil)) && (!al_truthy(&(thn_nil)))) {
            let tgt = xaf_t1_target("when", bound, fctx);
            if (tgt.is_none() || al_truthy(&(xaf_item_has_cmts_p(els_it)))) {
                (None, nd)
            } else {
                let body_its = if al_truthy(&(xaf_progn_unwrap_ok_p(thn_nd, thn_it, bound, fctx))) {
                    {
                        let pargs = tail(al_at(thn_nd, 1));
                        let plead = xaf_strip_blank_triv(xaf_item_triv(thn_it), None);
                        if plead.is_none() {
                            pargs
                        } else {
                            cons(xaf_prepend_triv_to_item(plead, head(pargs)), tail(pargs))
                        }
                    }
                } else {
                    vec![thn_it]
                };
                let res = xaf_mk_list_node(cons(xaf_mk_sym_item(tgt), cons(c_it, body_its)), al_at(nd, 2));
                if ((xaf_ast_node_count(res) < xaf_ast_node_count(nd)) &&
                    (xaf_cst_node_cmts(nd) == xaf_cst_node_cmts(res))) {
                    (true, res)
                } else {
                    (None, nd)
                }
            }
        } else if (al_truthy(&(thn_nil)) && (!al_truthy(&(els_nil)))) {
            let tgt = xaf_t1_target("unless", bound, fctx);
            if (tgt.is_none() || al_truthy(&(xaf_item_has_cmts_p(thn_it)))) {
                (None, nd)
            } else {
                let body_its = if al_truthy(&(xaf_progn_unwrap_ok_p(els_nd, els_it, bound, fctx))) {
                    {
                        let pargs = tail(al_at(els_nd, 1));
                        let plead = xaf_strip_blank_triv(xaf_item_triv(els_it), None);
                        if plead.is_none() {
                            pargs
                        } else {
                            cons(xaf_prepend_triv_to_item(plead, head(pargs)), tail(pargs))
                        }
                    }
                } else {
                    vec![els_it]
                };
                let res = xaf_mk_list_node(cons(xaf_mk_sym_item(tgt), cons(c_it, body_its)), al_at(nd, 2));
                if ((xaf_ast_node_count(res) < xaf_ast_node_count(nd)) &&
                    (xaf_cst_node_cmts(nd) == xaf_cst_node_cmts(res))) {
                    (true, res)
                } else {
                    (None, nd)
                }
            }
        } else {
            (None, nd)
        }
    }
}

/// Tier 1 fold: rewrite `(let ((v expr)) (if v then else))` to `when-let` or `if-let` when hygiene and comments hold.
pub fn xaf_try_fold_let_t1(nd: Val, bound: Val, flags: Val) -> Val {
    let fctx = bound.get("__xaf_fold_ctx__");
    if (fctx.is_none() ||
        (!(al_eq(al_at(nd, 0), sym("list")))) ||
        (!(xaf_list_len(al_at(nd, 1)) == 3))) {
        (None, nd)
    } else {
        let items = al_at(nd, 1);
        let hd_it = head(items);
        let bnds_it = head(tail(items));
        let body_it = nth(2, items);
        let bnds_nd = xaf_item_node(bnds_it);
        let body_nd = xaf_item_node(body_it);
        if ((!(xaf_sym_low(xaf_item_node(hd_it)) == "let")) ||
            (!(al_eq(al_at(bnds_nd, 0), sym("list")))) ||
            (!(xaf_list_len(al_at(bnds_nd, 1)) == 1)) ||
            (!(al_eq(al_at(body_nd, 0), sym("list")))) ||
            (!(xaf_list_len(al_at(body_nd, 1)) == 4)) ||
            (!(xaf_list_head_low(body_nd) == "if")) ||
            al_truthy(&(xaf_item_has_cmts_p(hd_it))) ||
            al_truthy(&(xaf_item_has_cmts_p(bnds_it))) ||
            (!((xaf_strip_blank_triv(al_at(bnds_nd, 2), None)).is_none())) ||
            (xaf_item_eol(body_it).len() > 0) ||
            (!((xaf_strip_blank_triv(al_at(body_nd, 2), None)).is_none())) ||
            (!(al_truthy(&(xaf_core_unshadowed_p("let", bound, fctx))))) ||
            (!(al_truthy(&(xaf_core_unshadowed_p("if", bound, fctx))))) ||
            (!(al_truthy(&(xaf_core_unshadowed_p("nil", bound, fctx)))))) {
            (None, nd)
        } else {
            let bi = head(al_at(bnds_nd, 1));
            let bnd_nd = xaf_item_node(bi);
            let v = xaf_bnd_plain_sym(bnd_nd);
            let if_its = al_at(body_nd, 1);
            let if_hd_it = head(if_its);
            let cond_it = head(tail(if_its));
            let thn_it = nth(2, if_its);
            let els_it = nth(3, if_its);
            let cond_sym = xaf_sym_low(xaf_item_node(cond_it));
            let thn_nd = xaf_item_node(thn_it);
            let els_nd = xaf_item_node(els_it);
            let thn_nil = (xaf_sym_low(thn_nd) == "nil");
            let els_nil = (xaf_sym_low(els_nd) == "nil");
            if (v.is_none() ||
                (!al_truthy(&(xaf_valid_macro_binder_p(v)))) ||
                al_truthy(&(xaf_binder_mod_unsafe_p(v, fctx))) ||
                (v == "if") ||
                (v == "let") ||
                (!(cond_sym == v)) ||
                al_truthy(&(xaf_item_has_cmts_p(if_hd_it))) ||
                al_truthy(&(xaf_item_has_cmts_p(cond_it)))) {
                (None, nd)
            } else {
                let nb = map_put(bound, v, true);
                let lhs_it = head(al_at(bnd_nd, 1));
                let rhs_it = head(tail(al_at(bnd_nd, 1)));
                let body_lead = xaf_strip_blank_triv(xaf_item_triv(body_it), None);
                if (al_truthy(&(els_nil)) && (!al_truthy(&(thn_nil)))) {
                    let tgt = xaf_t1_target("when-let", bound, fctx);
                    if (tgt.is_none() || al_truthy(&(xaf_item_has_cmts_p(els_it)))) {
                        (None, nd)
                    } else {
                        let (rchg, rhs2) = xaf_xform_node(xaf_item_node(rhs_it), bound, flags);
                        let bi2 = if al_truthy(&(rchg)) {
                            xaf_item_with_node(
                                bi,
                                xaf_mk_list_node(vec![lhs_it, xaf_item_with_node(rhs_it, rhs2)], al_at(bnd_nd, 2))
                            )
                        } else {
                            bi
                        };
                        if al_truthy(&(xaf_progn_unwrap_ok_p(thn_nd, thn_it, nb, fctx))) {
                            let (pchg, pbody2) = xaf_xform_items(tail(al_at(thn_nd, 1)), nb, flags);
                            let lead = xaf_append(body_lead, xaf_strip_blank_triv(xaf_item_triv(thn_it), None));
                            let b_its = if lead.is_none() {
                                pbody2
                            } else {
                                cons(xaf_prepend_triv_to_item(lead, head(pbody2)), tail(pbody2))
                            };
                            let res = xaf_mk_list_node(cons(xaf_mk_sym_item(tgt), cons(bi2, b_its)), al_at(nd, 2));
                            let post_cnt = al_wrap((9 + al_wrap((xaf_ast_node_count(xaf_item_node(bi2)) + xaf_ast_node_count_items(pbody2, 0)))));
                            if ((xaf_ast_node_count(res) < post_cnt) && (xaf_cst_node_cmts(nd) == xaf_cst_node_cmts(res))) {
                                (true, res)
                            } else {
                                (None, nd)
                            }
                        } else {
                            let (tchg, thn2) = xaf_xform_node(thn_nd, nb, flags);
                            let thn_it2 = xaf_prepend_triv_to_item(
                                body_lead,
                                (if al_truthy(&(tchg)) { xaf_item_with_node(thn_it, thn2) } else { thn_it })
                            );
                            let res = xaf_mk_list_node(vec![xaf_mk_sym_item(tgt), bi2, thn_it2], al_at(nd, 2));
                            let post_cnt = al_wrap((7 + al_wrap((xaf_ast_node_count(xaf_item_node(bi2)) + xaf_ast_node_count(thn2)))));
                            if ((!(xaf_sym_low(thn2) == "nil")) &&
                                (xaf_ast_node_count(res) < post_cnt) &&
                                (xaf_cst_node_cmts(nd) == xaf_cst_node_cmts(res))) {
                                (true, res)
                            } else {
                                (None, nd)
                            }
                        }
                    }
                } else if (!al_truthy(&(els_nil))) {
                    let tgt = xaf_t1_target("if-let", bound, fctx);
                    if (tgt.is_none() ||
                        al_truthy(&(xaf_mentions_sym(els_nd, v))) ||
                        al_truthy(&(xaf_has_user_mac_call_p(els_nd, bound)))) {
                        (None, nd)
                    } else {
                        let (rchg, rhs2) = xaf_xform_node(xaf_item_node(rhs_it), bound, flags);
                        let (tchg, thn2) = xaf_xform_node(thn_nd, nb, flags);
                        let (echg, els2) = xaf_xform_node(els_nd, nb, flags);
                        if ((xaf_sym_low(els2) == "nil") || al_truthy(&(xaf_mentions_sym(els2, v)))) {
                            (None, nd)
                        } else {
                            let bi2 = if al_truthy(&(rchg)) {
                                xaf_item_with_node(
                                    bi,
                                    xaf_mk_list_node(vec![lhs_it, xaf_item_with_node(rhs_it, rhs2)], al_at(bnd_nd, 2))
                                )
                            } else {
                                bi
                            };
                            let thn_it2 = xaf_prepend_triv_to_item(
                                body_lead,
                                (if al_truthy(&(tchg)) { xaf_item_with_node(thn_it, thn2) } else { thn_it })
                            );
                            let els_it2 = (if al_truthy(&(echg)) { xaf_item_with_node(els_it, els2) } else { els_it });
                            let res = xaf_mk_list_node(vec![xaf_mk_sym_item(tgt), bi2, thn_it2, els_it2], al_at(nd, 2));
                            let post_cnt = al_wrap((6 + al_wrap((xaf_ast_node_count(xaf_item_node(bi2)) + al_wrap((xaf_ast_node_count(thn2) + xaf_ast_node_count(els2)))))));
                            if ((xaf_ast_node_count(res) < post_cnt) && (xaf_cst_node_cmts(nd) == xaf_cst_node_cmts(res))) {
                                (true, res)
                            } else {
                                (None, nd)
                            }
                        }
                    }
                } else {
                    (None, nd)
                }
            }
        }
    }
}

/// Tier 2 Folding: Pure Template Macro Anti-Unification + Self-Certifying Round-Trip
/// menv = #(bound fctx gs-scope tloc)
/// mst  = #(pmap gsmap revgs)  (pmap maps param -> (cons nd bound))
/// Check whether a template literal symbol is shadowed by an in-scope auto-gensym binding.
pub fn xaf_gs_scope_collides_sym_p(sym_2: Val, gs_scope: Val, gsmap: Val) -> Val {
    if gs_scope.is_none() {
        None
    } else if (gsmap.get(head(gs_scope)) == sym_2) {
        true
    } else {
        xaf_gs_scope_collides_sym_p(sym_2, tail(gs_scope), gsmap)
    }
}

/// Check whether a matched macro argument references a local variable bound by an enclosing template gensym.
pub fn xaf_gs_scope_captured_by_arg_p(arg_nd: Val, gs_scope: Val, gsmap: Val) -> Val {
    if gs_scope.is_none() {
        None
    } else if al_truthy(&({
        let mapped = gsmap.get(head(gs_scope));
        (if (!mapped.is_none()) { xaf_mentions_sym(arg_nd, mapped) } else { None })
    })) {
        true
    } else {
        xaf_gs_scope_captured_by_arg_p(arg_nd, tail(gs_scope), gsmap)
    }
}

/// Match a template auto-gensym binder against a source symbol, enforcing a 1-to-1 bijection across bindings.
pub fn xaf_match_gs_binder(gs: Val, cand_nd: Val, gsmap: Val, revgs: Val, new_gs: Val) -> Val {
    if ((!al_truthy(&(xaf_is_sym_node(cand_nd)))) || al_truthy(&(xaf_list_mem_str(new_gs, gs)))) {
        (None, None, None, None)
    } else {
        let sym_2 = al_at(cand_nd, 2);
        if (!al_truthy(&(xaf_valid_macro_binder_p(sym_2)))) {
            (None, None, None, None)
        } else {
            let prev = gsmap.get(gs);
            if (!prev.is_none()) {
                if (prev == sym_2) {
                    (true, gsmap, revgs, cons(gs, new_gs))
                } else {
                    (None, None, None, None)
                }
            } else if revgs.contains_key(sym_2) {
                (None, None, None, None)
            } else {
                (true, map_put(gsmap, gs, sym_2), map_put(revgs, sym_2, gs), cons(gs, new_gs))
            }
        }
    }
}

/// Match a non-gensym template binder (plain, typed, or unquoted param) against a source binding LHS.
pub fn xaf_match_literal_binder_node(tlhs: Val, nlhs: Val, eval_menv: Val, mst: Val) -> Val {
    if (!xaf_unq_inner(tlhs).is_none()) {
        let name = xaf_sym_low(nlhs);
        let fctx = al_at(eval_menv, 1);
        if ((al_truthy(&(xaf_valid_macro_binder_p(name))) && (!al_truthy(&(xaf_has_trailing_hash_p(name))))) ||
            (al_eq(al_at(nlhs, 0), sym("list")) &&
                pairp(al_at(nlhs, 1)) &&
                pairp(tail(al_at(nlhs, 1))) &&
                al_truthy(&({
                    let pnm = xaf_param_lhs_sym(nlhs);
                    if al_truthy(&(xaf_valid_macro_binder_p(pnm))) {
                        (!al_truthy(&(xaf_has_trailing_hash_p(pnm))))
                    } else {
                        None
                    }
                })) &&
                al_truthy(&(xaf_t2_static_type_items_ok_p(tail(al_at(nlhs, 1)), fctx))) &&
                (al_at(fctx, 4)).is_none() &&
                (al_at(fctx, 7)).is_none() &&
                (map_keys(al_at(fctx, 5))).is_none() &&
                (map_keys(al_at(fctx, 6))).is_none())) {
            xaf_match_tmpl(tlhs, nlhs, eval_menv, mst, None)
        } else {
            None
        }
    } else if (al_eq(al_at(tlhs, 0), sym("list")) &&
        al_eq(al_at(nlhs, 0), sym("list")) &&
        pairp(al_at(tlhs, 1)) &&
        pairp(al_at(nlhs, 1)) &&
        (xaf_list_len(al_at(tlhs, 1)) == xaf_list_len(al_at(nlhs, 1)))) {
        let mst1 = xaf_match_tmpl(xaf_item_node(head(al_at(tlhs, 1))), xaf_item_node(head(al_at(nlhs, 1))), eval_menv, mst, None);
        if ((!mst1.is_none()) &&
            al_truthy(&(xaf_node_struct_eq_list(tail(al_at(tlhs, 1)), tail(al_at(nlhs, 1)))))) {
            mst1
        } else {
            None
        }
    } else {
        xaf_match_tmpl(tlhs, nlhs, eval_menv, mst, None)
    }
}

/// Unify `let`/`let*`/`par-let` binding lists between a Tier 2 template and candidate AST while updating scope.
pub fn xaf_match_let_bnds(titems: Val, nitems: Val, outer_menv: Val, cur_menv: Val, mst: Val, seq_p: Val, new_gs: Val, seen_par: Val) -> Val {
    if (titems.is_none() && nitems.is_none()) {
        let ogs = al_at(outer_menv, 2);
        let cbound = al_at(cur_menv, 0);
        let fctx = al_at(cur_menv, 1);
        let cgs = al_at(cur_menv, 2);
        let ctloc = al_at(cur_menv, 3);
        let fin_gs = (if al_truthy(&(seq_p)) { cgs } else { xaf_append(new_gs, ogs) });
        (mst, vec![cbound, fctx, fin_gs, ctloc])
    } else if (titems.is_none() || nitems.is_none()) {
        (None, None)
    } else {
        let tb = xaf_item_node(head(titems));
        let nb = xaf_item_node(head(nitems));
        if ((!(al_eq(al_at(tb, 0), sym("list")))) ||
            (!(al_eq(al_at(nb, 0), sym("list")))) ||
            (!(xaf_list_len(al_at(tb, 1)) == 2)) ||
            (!(xaf_list_len(al_at(nb, 1)) == 2))) {
            (None, None)
        } else {
            let tlhs = xaf_item_node(head(al_at(tb, 1)));
            let trhs = xaf_item_node(head(tail(al_at(tb, 1))));
            let nlhs = xaf_item_node(head(al_at(nb, 1)));
            let nrhs = xaf_item_node(head(tail(al_at(nb, 1))));
            let bnm = xaf_bnd_lhs_sym(nb);
            let fctx = al_at(cur_menv, 1);
            if ((!al_truthy(&(seq_p))) && (!bnm.is_none()) && seen_par.contains_key(bnm)) {
                (None, None)
            } else {
                let seen_par2 = (if (al_truthy(&(seq_p)) || bnm.is_none()) { seen_par } else { map_put(seen_par, bnm, true) });
                let eval_menv = (if al_truthy(&(seq_p)) { cur_menv } else { outer_menv });
                let mst1 = xaf_match_tmpl(trhs, nrhs, eval_menv, mst, None);
                if mst1.is_none() {
                    (None, None)
                } else {
                    let cbound = al_at(cur_menv, 0);
                    let cgs = al_at(cur_menv, 2);
                    let ctloc = al_at(cur_menv, 3);
                    if al_truthy(&(xaf_is_gs_node_p(tlhs))) {
                        let (ok2, g2, r2, ng2) = xaf_match_gs_binder(al_at(tlhs, 2), nlhs, al_at(mst1, 1), al_at(mst1, 2), new_gs);
                        if ok2.is_none() {
                            (None, None)
                        } else {
                            let mst2 = vec![al_at(mst1, 0), g2, r2];
                            let cbound2 = (if bnm.is_none() { cbound } else { map_put(cbound, bnm, true) });
                            let cgs2 = (if al_truthy(&(seq_p)) { cons(al_at(tlhs, 2), cgs) } else { cgs });
                            let cur2 = vec![cbound2, fctx, cgs2, ctloc];
                            xaf_match_let_bnds(tail(titems), tail(nitems), outer_menv, cur2, mst2, seq_p, ng2, seen_par2)
                        }
                    } else {
                        let tbnm = xaf_bnd_lhs_sym(tb);
                        if ((xaf_unq_inner(tlhs).is_none() &&
                                (!tbnm.is_none()) &&
                                al_truthy(&(xaf_binder_mod_unsafe_p(tbnm, fctx)))) ||
                            ((!xaf_unq_inner(tlhs).is_none()) &&
                                (!bnm.is_none()) &&
                                al_truthy(&(xaf_binder_mod_unsafe_p(bnm, fctx))))) {
                            (None, None)
                        } else {
                            let mst2 = xaf_match_literal_binder_node(tlhs, nlhs, eval_menv, mst1);
                            if mst2.is_none() {
                                (None, None)
                            } else {
                                let cbound2 = (if bnm.is_none() { cbound } else { map_put(cbound, bnm, true) });
                                let ctloc2 = if (xaf_unq_inner(tlhs).is_none() && (!tbnm.is_none())) {
                                    map_put(ctloc, tbnm, true)
                                } else {
                                    ctloc
                                };
                                let cur2 = vec![cbound2, fctx, cgs, ctloc2];
                                xaf_match_let_bnds(tail(titems), tail(nitems), outer_menv, cur2, mst2, seq_p, new_gs, seen_par2)
                            }
                        }
                    }
                }
            }
        }
    }
}

/// Unify `lambda`/`mv-let`/`bind` parameter lists between a Tier 2 template and candidate AST.
pub fn xaf_match_sym_binders(titems: Val, nitems: Val, outer_menv: Val, cur_menv: Val, mst: Val, new_gs: Val, seen_par: Val, allow_rest: Val) -> Val {
    if (titems.is_none() && nitems.is_none()) {
        let cbound = al_at(cur_menv, 0);
        let fctx = al_at(cur_menv, 1);
        let ctloc = al_at(cur_menv, 3);
        (mst, vec![cbound, fctx, xaf_append(new_gs, al_at(outer_menv, 2)), ctloc])
    } else if (titems.is_none() || nitems.is_none()) {
        (None, None)
    } else {
        let tn = xaf_item_node(head(titems));
        let nn = xaf_item_node(head(nitems));
        let t_rest = (if al_truthy(&(xaf_is_sym_node(tn))) { (al_at(tn, 2) == "&rest") } else { None });
        let n_rest = (if al_truthy(&(xaf_is_sym_node(nn))) { (al_at(nn, 2) == "&rest") } else { None });
        if (al_truthy(&(t_rest)) || al_truthy(&(n_rest))) {
            if (al_truthy(&(allow_rest)) &&
                al_truthy(&(t_rest)) &&
                al_truthy(&(n_rest)) &&
                pairp(tail(titems)) &&
                tail(tail(titems)).is_none() &&
                pairp(tail(nitems)) &&
                tail(tail(nitems)).is_none()) {
                xaf_match_sym_binders(tail(titems), tail(nitems), outer_menv, cur_menv, mst, new_gs, seen_par, None)
            } else {
                (None, None)
            }
        } else {
            let bnm = xaf_param_lhs_sym(nn);
            let cbound = al_at(cur_menv, 0);
            let fctx = al_at(cur_menv, 1);
            let cgs = al_at(cur_menv, 2);
            let ctloc = al_at(cur_menv, 3);
            if ((!bnm.is_none()) && seen_par.contains_key(bnm)) {
                (None, None)
            } else {
                let seen_par2 = (if bnm.is_none() { seen_par } else { map_put(seen_par, bnm, true) });
                if al_truthy(&(xaf_is_gs_node_p(tn))) {
                    let (ok1, g1, r1, ng1) = xaf_match_gs_binder(al_at(tn, 2), nn, al_at(mst, 1), al_at(mst, 2), new_gs);
                    if ok1.is_none() {
                        (None, None)
                    } else {
                        let mst1 = vec![al_at(mst, 0), g1, r1];
                        let cbound2 = (if bnm.is_none() { cbound } else { map_put(cbound, bnm, true) });
                        let cur2 = vec![cbound2, fctx, cgs, ctloc];
                        xaf_match_sym_binders(tail(titems), tail(nitems), outer_menv, cur2, mst1, ng1, seen_par2, allow_rest)
                    }
                } else {
                    let tbnm = xaf_param_lhs_sym(tn);
                    if ((xaf_unq_inner(tn).is_none() &&
                            (!tbnm.is_none()) &&
                            al_truthy(&(xaf_binder_mod_unsafe_p(tbnm, fctx)))) ||
                        ((!xaf_unq_inner(tn).is_none()) &&
                            (!bnm.is_none()) &&
                            al_truthy(&(xaf_binder_mod_unsafe_p(bnm, fctx))))) {
                        (None, None)
                    } else {
                        let mst1 = xaf_match_literal_binder_node(tn, nn, outer_menv, mst);
                        if mst1.is_none() {
                            (None, None)
                        } else {
                            let cbound2 = (if bnm.is_none() { cbound } else { map_put(cbound, bnm, true) });
                            let ctloc2 = if (xaf_unq_inner(tn).is_none() && (!tbnm.is_none())) {
                                map_put(ctloc, tbnm, true)
                            } else {
                                ctloc
                            };
                            let cur2 = vec![cbound2, fctx, cgs, ctloc2];
                            xaf_match_sym_binders(tail(titems), tail(nitems), outer_menv, cur2, mst1, new_gs, seen_par2, allow_rest)
                        }
                    }
                }
            }
        }
    }
}

/// Unify `case` clauses between a Tier 2 template and candidate AST.
pub fn xaf_match_case_cls(tcls: Val, ncls: Val, menv: Val, mst: Val) -> Val {
    if (tcls.is_none() && ncls.is_none()) {
        mst
    } else if (tcls.is_none() || ncls.is_none()) {
        None
    } else {
        let tc = xaf_item_node(head(tcls));
        let nc = xaf_item_node(head(ncls));
        if ((!(al_eq(al_at(tc, 0), sym("list")))) ||
            (!(al_eq(al_at(nc, 0), sym("list")))) ||
            (al_at(tc, 1)).is_none() ||
            (al_at(nc, 1)).is_none() ||
            (!(xaf_list_len(al_at(tc, 1)) == xaf_list_len(al_at(nc, 1))))) {
            None
        } else {
            let ttag = xaf_item_node(head(al_at(tc, 1)));
            let ntag = xaf_item_node(head(al_at(nc, 1)));
            let tbody = tail(al_at(tc, 1));
            let nbody = tail(al_at(nc, 1));
            let mst1 = (if (!xaf_unq_inner(ttag).is_none()) { xaf_match_tmpl(ttag, ntag, menv, mst, None) } else { (if (al_truthy(&(xaf_t2_quote_literal_ok_p(ttag))) && al_truthy(&(xaf_node_struct_eq(ttag, ntag)))) { mst } else { None }) });
            if mst1.is_none() {
                None
            } else {
                let mst2 = xaf_match_tmpl_items(tbody, nbody, menv, mst1);
                if mst2.is_none() {
                    None
                } else {
                    xaf_match_case_cls(tail(tcls), tail(ncls), menv, mst2)
                }
            }
        }
    }
}

/// Unify `match`/`recv-match` clauses between a Tier 2 template and candidate AST, binding pattern vars.
pub fn xaf_match_match_cls(tcls: Val, ncls: Val, menv: Val, mst: Val, is_recv: Val) -> Val {
    if (tcls.is_none() && ncls.is_none()) {
        mst
    } else if (tcls.is_none() || ncls.is_none()) {
        None
    } else {
        let tc = xaf_item_node(head(tcls));
        let nc = xaf_item_node(head(ncls));
        if ((!(al_eq(al_at(tc, 0), sym("list")))) ||
            (!(al_eq(al_at(nc, 0), sym("list")))) ||
            (al_at(tc, 1)).is_none() ||
            (al_at(nc, 1)).is_none() ||
            (tail(al_at(tc, 1))).is_none() ||
            (tail(al_at(nc, 1))).is_none() ||
            (!(xaf_list_len(al_at(tc, 1)) == xaf_list_len(al_at(nc, 1))))) {
            None
        } else {
            let tpat = xaf_item_node(head(al_at(tc, 1)));
            let npat = xaf_item_node(head(al_at(nc, 1)));
            let trest = tail(al_at(tc, 1));
            let nrest = tail(al_at(nc, 1));
            let fctx = al_at(menv, 1);
            let is_after = if al_truthy(&(is_recv)) {
                (
                    al_eq(al_at(tpat, 0), sym("list")) &&
                    (pairp(al_at(tpat, 1)) && (xaf_sym_low(xaf_item_node(head(al_at(tpat, 1)))) == ":after"))
                )
            } else {
                None
            };
            if ((!al_truthy(&(is_after))) &&
                ((!(al_truthy(&(xaf_pat_binders_mod_ok_p(tpat, fctx))))) ||
                    (!(al_truthy(&(xaf_pat_binders_mod_ok_p(npat, fctx))))))) {
                None
            } else {
                let mst1 = xaf_match_tmpl(tpat, npat, menv, mst, None);
                if mst1.is_none() {
                    None
                } else {
                    let bmenv = if al_truthy(&(is_after)) {
                        menv
                    } else {
                        vec![
                            xaf_bind_pat_vars(npat, al_at(menv, 0)),
                            fctx,
                            al_at(menv, 2),
                            xaf_bind_pat_vars(tpat, al_at(menv, 3))
                        ]
                    };
                    let mst2 = xaf_match_tmpl_items(trest, nrest, bmenv, mst1);
                    if mst2.is_none() {
                        None
                    } else {
                        xaf_match_match_cls(tail(tcls), tail(ncls), menv, mst2, is_recv)
                    }
                }
            }
        }
    }
}

/// Sequentially unify corresponding items of a template list and candidate list.
pub fn xaf_match_tmpl_items(titems: Val, nitems: Val, menv: Val, mst: Val) -> Val {
    if (titems.is_none() && nitems.is_none()) {
        mst
    } else if (titems.is_none() || nitems.is_none()) {
        None
    } else {
        let mst1 = xaf_match_tmpl(xaf_item_node(head(titems)), xaf_item_node(head(nitems)), menv, mst, None);
        if mst1.is_none() {
            None
        } else {
            xaf_match_tmpl_items(tail(titems), tail(nitems), menv, mst1)
        }
    }
}

/// Match an atom template node against a candidate atom node, checking gensyms, shadowing, and literals.
// local
fn xaf_match_tmpl_atom(tnd: Val, nd: Val, menv: Val, mst: Val, is_head: Val) -> Val {
    let bound = al_at(menv, 0);
    let fctx = al_at(menv, 1);
    let gs_scope = al_at(menv, 2);
    let tloc = al_at(menv, 3);
    let gsmap = al_at(mst, 1);
    if al_truthy(&(xaf_is_gs_node_p(tnd))) {
        let gs = al_at(tnd, 2);
        if (al_truthy(&(xaf_list_mem_str(gs_scope, gs))) &&
            al_truthy(&(xaf_is_sym_node(nd))) &&
            ((!al_truthy(&(is_head))) || (!(al_truthy(&(xaf_is_core_sym_p(al_at(nd, 2))))))) &&
            (al_at(nd, 2) == gsmap.get(gs))) {
            mst
        } else {
            None
        }
    } else if al_truthy(&(xaf_has_trailing_hash_node_p(tnd))) {
        None
    } else if al_truthy(&(xaf_is_sym_node(tnd))) {
        let sym_2 = al_at(tnd, 2);
        if (al_truthy(&(xaf_is_sym_node(nd))) &&
            (sym_2 == al_at(nd, 2)) &&
            (!(al_truthy(&(xaf_gs_scope_collides_sym_p(sym_2, gs_scope, gsmap))))) &&
            ((!al_truthy(&(is_head))) || bound.get(sym_2).is_none() || tloc.contains_key(sym_2)) &&
            (tloc.contains_key(sym_2) || (!(al_truthy(&(xaf_tmpl_sym_mod_unsafe_p(sym_2, fctx))))))) {
            mst
        } else {
            None
        }
    } else {
        if ((!al_truthy(&(xaf_is_sym_node(nd)))) && (al_at(tnd, 2) == al_at(nd, 2))) {
            mst
        } else {
            None
        }
    }
}

/// Match a list template node against a candidate list node, extending binder scopes on special forms.
// local
fn xaf_match_tmpl_list(tnd: Val, nd: Val, menv: Val, mst: Val) -> Val {
    let bound = al_at(menv, 0);
    let fctx = al_at(menv, 1);
    let tits = al_at(tnd, 1);
    let nits = al_at(nd, 1);
    if (tits.is_none() && nits.is_none()) {
        mst
    } else if (tits.is_none() || nits.is_none()) {
        None
    } else {
        let tlen = xaf_list_len(tits);
        if (!(tlen == xaf_list_len(nits))) {
            None
        } else {
            let thd = xaf_item_node(head(tits));
            let nhd = xaf_item_node(head(nits));
            let thn = xaf_sym_low(thd);
            if (thn == "quote") {
                if ((tlen == 2) &&
                    al_truthy(&(xaf_core_unshadowed_p("quote", bound, fctx))) &&
                    al_truthy(&(xaf_t2_quote_literal_ok_p(xaf_item_node(head(tail(tits)))))) &&
                    al_truthy(&(xaf_node_struct_eq(tnd, nd)))) {
                    mst
                } else {
                    None
                }
            } else {
                let mst1 = xaf_match_tmpl(thd, nhd, menv, mst, true);
                if mst1.is_none() {
                    None
                } else if (((thn == "let") ||
                        (thn == "let*") ||
                        ((thn == "par-let") &&
                            (tlen >= 3) &&
                            al_eq(al_at(xaf_item_node(head(tail(tits))), 0), sym("list")) &&
                            al_eq(al_at(xaf_item_node(head(tail(nits))), 0), sym("list")) &&
                            al_truthy(&(xaf_all_bnds_valid_p(al_at(xaf_item_node(head(tail(tits))), 1)))) &&
                            al_truthy(&(xaf_all_bnds_valid_p(al_at(xaf_item_node(head(tail(nits))), 1)))))) &&
                    (tlen >= 3) &&
                    al_eq(al_at(xaf_item_node(head(tail(tits))), 0), sym("list")) &&
                    al_eq(al_at(xaf_item_node(head(tail(nits))), 0), sym("list")) &&
                    al_truthy(&(xaf_core_unshadowed_p(thn, bound, fctx)))) {
                    let (mst2, bmenv) = xaf_match_let_bnds(al_at(xaf_item_node(head(tail(tits))), 1), al_at(xaf_item_node(head(tail(nits))), 1), menv, menv, mst1, (thn == "let*"), None, HashMap::new());
                    if mst2.is_none() {
                        None
                    } else {
                        xaf_match_tmpl_items(tail(tail(tits)), tail(tail(nits)), bmenv, mst2)
                    }
                } else if ((thn == "lambda") &&
                    (tlen >= 3) &&
                    al_eq(al_at(xaf_item_node(head(tail(tits))), 0), sym("list")) &&
                    al_eq(al_at(xaf_item_node(head(tail(nits))), 0), sym("list")) &&
                    al_truthy(&(xaf_core_unshadowed_p("lambda", bound, fctx)))) {
                    let (lhdr_t, lbody_t) = xaf_skip_lambda_header(tail(tail(tits)));
                    let (lhdr_n, lbody_n) = xaf_skip_lambda_header(tail(tail(nits)));
                    if (!(al_truthy(&(xaf_node_struct_eq_list(lhdr_t, lhdr_n))))) {
                        None
                    } else {
                        let (mst2, bmenv) = xaf_match_sym_binders(al_at(xaf_item_node(head(tail(tits))), 1), al_at(xaf_item_node(head(tail(nits))), 1), menv, menv, mst1, None, HashMap::new(), true);
                        if mst2.is_none() {
                            None
                        } else {
                            xaf_match_tmpl_items(lbody_t, lbody_n, bmenv, mst2)
                        }
                    }
                } else if (((thn == "mv-let") || (thn == "bind")) &&
                    (tlen >= 4) &&
                    al_eq(al_at(xaf_item_node(head(tail(tits))), 0), sym("list")) &&
                    al_eq(al_at(xaf_item_node(head(tail(nits))), 0), sym("list")) &&
                    al_truthy(&(xaf_core_unshadowed_p(thn, bound, fctx)))) {
                    let mst2 = xaf_match_tmpl(xaf_item_node(nth(2, tits)), xaf_item_node(nth(2, nits)), menv, mst1, None);
                    if mst2.is_none() {
                        None
                    } else {
                        let (mst3, bmenv) = xaf_match_sym_binders(al_at(xaf_item_node(head(tail(tits))), 1), al_at(xaf_item_node(head(tail(nits))), 1), menv, menv, mst2, None, HashMap::new(), None);
                        if mst3.is_none() {
                            None
                        } else {
                            xaf_match_tmpl_items(tail(tail(tail(tits))), tail(tail(tail(nits))), bmenv, mst3)
                        }
                    }
                } else if ((thn == "case") && (tlen >= 2) && al_truthy(&(xaf_core_unshadowed_p("case", bound, fctx)))) {
                    let mst2 = xaf_match_tmpl(xaf_item_node(head(tail(tits))), xaf_item_node(head(tail(nits))), menv, mst1, None);
                    if mst2.is_none() {
                        None
                    } else {
                        xaf_match_case_cls(tail(tail(tits)), tail(tail(nits)), menv, mst2)
                    }
                } else if ((thn == "match") && (tlen >= 2) && al_truthy(&(xaf_core_unshadowed_p("match", bound, fctx)))) {
                    let mst2 = xaf_match_tmpl(xaf_item_node(head(tail(tits))), xaf_item_node(head(tail(nits))), menv, mst1, None);
                    if mst2.is_none() {
                        None
                    } else {
                        xaf_match_match_cls(tail(tail(tits)), tail(tail(nits)), menv, mst2, None)
                    }
                } else if ((thn == "recv-match") && al_truthy(&(xaf_core_unshadowed_p("recv-match", bound, fctx)))) {
                    xaf_match_match_cls(tail(tits), tail(nits), menv, mst1, true)
                } else {
                    xaf_match_tmpl_items(tail(tits), tail(nits), menv, mst1)
                }
            }
        }
    }
}

/// Anti-unify a Tier 2 macro template against a candidate CST node with capture, purity, and shadowing guards.
pub fn xaf_match_tmpl(tnd: Val, nd: Val, menv: Val, mst: Val, is_head: Val) -> Val {
    let unq = xaf_unq_inner(tnd);
    let bound = al_at(menv, 0);
    let fctx = al_at(menv, 1);
    let gs_scope = al_at(menv, 2);
    if (!unq.is_none()) {
        let p = al_at(unq, 2);
        let pmap = al_at(mst, 0);
        let gsmap = al_at(mst, 1);
        let revgs = al_at(mst, 2);
        if (al_truthy(&(xaf_gs_scope_captured_by_arg_p(nd, gs_scope, gsmap))) ||
            ((!gs_scope.is_none()) && al_truthy(&(xaf_has_user_mac_call_p(nd, bound))))) {
            None
        } else if pmap.contains_key(p) {
            let prev = pmap.get(p);
            if (al_truthy(&(xaf_node_struct_eq(head(prev), nd))) &&
                al_truthy(&(xaf_expr_pure_p(head(prev), tail(prev), fctx))) &&
                al_truthy(&(xaf_expr_pure_p(nd, bound, fctx)))) {
                mst
            } else {
                None
            }
        } else {
            vec![map_put(pmap, p, cons(nd, bound)), gsmap, revgs]
        }
    } else {
        let tk = al_at(tnd, 0);
        let nk = al_at(nd, 0);
        if (!(al_eq(tk, nk))) {
            None
        } else if al_eq(tk, sym("atom")) {
            xaf_match_tmpl_atom(tnd, nd, menv, mst, is_head)
        } else if al_eq(tk, sym("quote")) {
            if ((al_at(tnd, 1) == "'") &&
                al_truthy(&(xaf_t2_quote_literal_ok_p(xaf_item_node(al_at(tnd, 2))))) &&
                al_truthy(&(xaf_node_struct_eq(tnd, nd)))) {
                mst
            } else {
                None
            }
        } else if al_eq(tk, sym("list")) {
            xaf_match_tmpl_list(tnd, nd, menv, mst)
        } else {
            None
        }
    }
}

/// Instantiate every item of a template list for round-trip certification.
pub fn xaf_inst_tmpl_items(titems: Val, pmap: Val, gsmap: Val, acc: Val) -> Val {
    if titems.is_none() {
        reverse(acc)
    } else {
        let nd2 = xaf_inst_tmpl(xaf_item_node(head(titems)), pmap, gsmap);
        xaf_inst_tmpl_items(tail(titems), pmap, gsmap, cons(xaf_mk_item(None, nd2, ""), acc))
    }
}

/// Re-expand a matched Tier 2 template with its captured arguments and gensyms to certify structural equality.
pub fn xaf_inst_tmpl(tnd: Val, pmap: Val, gsmap: Val) -> Val {
    let unq = xaf_unq_inner(tnd);
    if (!unq.is_none()) {
        head(pmap.get(al_at(unq, 2)))
    } else {
        let k = al_at(tnd, 0);
        if al_eq(k, sym("atom")) {
            if al_truthy(&(xaf_is_gs_node_p(tnd))) {
                let mapped = gsmap.get(al_at(tnd, 2));
                vec![sym("atom"), mapped, mapped, -1, -1, -1, true]
            } else {
                tnd
            }
        } else if al_eq(k, sym("quote")) {
            tnd
        } else if al_eq(k, sym("list")) {
            if (xaf_list_head_low(tnd) == "quote") {
                tnd
            } else {
                xaf_mk_list_node(xaf_inst_tmpl_items(al_at(tnd, 1), pmap, gsmap, None), None)
            }
        } else {
            tnd
        }
    }
}

/// Assemble the ordered macro call argument items from a matched parameter map.
pub fn xaf_build_t2_args(params: Val, pmap: Val, acc: Val) -> Val {
    if params.is_none() {
        (true, reverse(acc))
    } else {
        let p = head(params);
        if (!pmap.contains_key(p)) {
            (None, None)
        } else {
            xaf_build_t2_args(tail(params), pmap, cons(xaf_mk_item(None, head(pmap.get(p)), ""), acc))
        }
    }
}

/// Core Tier 2 macro-folding matcher that checks shadowing, opaque imports, hygiene, AST shrinkage, comment preservation, and round-trip structural equality.
pub fn xaf_try_one_t2_core(spec: Val, nd: Val, bound: Val, fctx: Val, skip_tmpl_int: Val, file_has_int: Val, site_has_cmts: Val, known_sz: Val) -> Val {
    let m_raw = al_at(spec, 0);
    let m_low = al_at(spec, 1);
    let params = al_at(spec, 2);
    let tmpl = al_at(spec, 3);
    if ((!bound.get(m_low).is_none()) ||
        al_truthy(&(xaf_tim_shadowed_p(m_low, bound))) ||
        al_truthy(&(al_at(fctx, 7))) ||
        al_truthy(&(xaf_t1_uses_name_p(al_at(fctx, 0), m_low))) ||
        (al_at(fctx, 5)).contains_key(m_low)) {
        (None, None, 0)
    } else {
        let em = HashMap::new();
        let menv0 = vec![bound, fctx, None, em];
        let mst0 = vec![em, em, em];
        let mst = xaf_match_tmpl(tmpl, nd, menv0, mst0, None);
        if (mst.is_none() ||
            al_truthy(&(xaf_has_user_mac_call_p(tmpl, bound))) ||
            ((!al_truthy(&(skip_tmpl_int))) && al_truthy(&(xaf_has_internal_sym_loop(vec![tmpl]))))) {
            (None, None, 0)
        } else {
            let pmap = al_at(mst, 0);
            let gsmap = al_at(mst, 1);
            let (oka, arg_its) = xaf_build_t2_args(params, pmap, None);
            if (oka.is_none() ||
                (al_truthy(&(file_has_int)) && al_truthy(&(xaf_items_have_internal_sym_p(arg_its))))) {
                (None, None, 0)
            } else {
                let old_cnt = (if (known_sz > 0) { known_sz } else { xaf_ast_node_count(nd) });
                let new_cnt = al_wrap((2 + xaf_ast_node_count_items(arg_its, 0)));
                if (!(new_cnt < old_cnt)) {
                    (None, None, 0)
                } else {
                    let call_nd = xaf_mk_list_node(cons(xaf_mk_sym_item(m_raw), arg_its), al_at(nd, 2));
                    if (al_truthy(&(site_has_cmts)) &&
                        al_truthy(&(xaf_cst_has_cmts_p(nd))) &&
                        (!(xaf_cst_node_cmts(nd) == xaf_cst_node_cmts(call_nd)))) {
                        (None, None, 0)
                    } else {
                        let inst = xaf_inst_tmpl(tmpl, pmap, gsmap);
                        if al_truthy(&(xaf_node_struct_eq(inst, nd))) {
                            (true, call_nd, new_cnt)
                        } else {
                            (None, None, 0)
                        }
                    }
                }
            }
        }
    }
}

/// Attempt to fold a CST node with one Tier 2 macro spec and verify round-trip equality, shrinkage, and comments.
pub fn xaf_try_one_t2(spec: Val, nd: Val, bound: Val, fctx: Val) -> Val {
    xaf_try_one_t2_core(spec, nd, bound, fctx, None, true, true, 0)
}

/// Try all candidate Tier 2 macros against a node and pick the smallest valid fold.
pub fn xaf_try_fold_t2_loop(specs: Val, nd: Val, bound: Val, fctx: Val, discovery_p: Val, best_nd: Val, best_cnt: Val) -> Val {
    if specs.is_none() {
        if best_nd.is_none() {
            (None, nd)
        } else {
            (true, best_nd)
        }
    } else {
        let spec = head(specs);
        if (al_truthy(&(discovery_p)) && al_truthy(&(xaf_disc_captures_bound_p(al_at(spec, 4), bound)))) {
            xaf_try_fold_t2_loop(tail(specs), nd, bound, fctx, discovery_p, best_nd, best_cnt)
        } else {
            let (ok, cand, cnt) = xaf_try_one_t2(spec, nd, bound, fctx);
            if (al_truthy(&(ok)) && (best_nd.is_none() || (cnt < best_cnt))) {
                xaf_try_fold_t2_loop(tail(specs), nd, bound, fctx, discovery_p, cand, cnt)
            } else {
                xaf_try_fold_t2_loop(tail(specs), nd, bound, fctx, discovery_p, best_nd, best_cnt)
            }
        }
    }
}

/// Entry point attempting Tier 2 macro folding on a list node when a fold context is active.
pub fn xaf_try_fold_t2(nd: Val, bound: Val, discovery_p: Val) -> Val {
    let fctx = bound.get("__xaf_fold_ctx__");
    if (fctx.is_none() || (!(al_eq(al_at(nd, 0), sym("list")))) || (al_at(fctx, 1)).is_none()) {
        (None, nd)
    } else {
        xaf_try_fold_t2_loop(al_at(fctx, 1), nd, bound, fctx, discovery_p, None, 0)
    }
}

/// Finalize a transformed list node and optionally run Tier 2 macro folding when enabled.
pub fn xaf_finish_list_node(chg: Val, items: Val, trail: Val, orig: Val, bound: Val, flags: Val) -> Val {
    let cur = (if al_truthy(&(chg)) { xaf_mk_list_node(items, trail) } else { orig });
    if (al_truthy(&(al_at(flags, 4))) && (!(al_truthy(&(al_at(flags, 5)))))) {
        let (fchg, fnd) = xaf_try_fold_t2(cur, bound, None);
        if al_truthy(&(fchg)) {
            (true, fnd)
        } else {
            (chg, cur)
        }
    } else {
        (chg, cur)
    }
}

/// ->> steps: a symbol-headed step is never macro-expanded by the expander, so only
/// transform its arguments, never the step node itself (no fold of the step head).
pub fn xaf_xform_thread_steps(items: Val, bound: Val, flags: Val, acc: Val, any_chg: Val) -> Val {
    if items.is_none() {
        (any_chg, reverse(acc))
    } else {
        let it = head(items);
        let snd = xaf_item_node(it);
        if (al_eq(al_at(snd, 0), sym("list")) &&
            pairp(al_at(snd, 1)) &&
            al_truthy(&(xaf_is_sym_node(xaf_item_node(head(al_at(snd, 1))))))) {
            let (chg, args2) = xaf_xform_items(tail(al_at(snd, 1)), bound, flags);
            let it2 = if al_truthy(&(chg)) {
                xaf_item_with_node(it, xaf_mk_list_node(cons(head(al_at(snd, 1)), args2), al_at(snd, 2)))
            } else {
                it
            };
            xaf_xform_thread_steps(tail(items), bound, flags, cons(it2, acc), (if al_truthy(&(any_chg)) { any_chg } else { chg }))
        } else {
            let (chg, nd2) = xaf_xform_node(snd, bound, flags);
            let it2 = (if al_truthy(&(chg)) { xaf_item_with_node(it, nd2) } else { it });
            xaf_xform_thread_steps(tail(items), bound, flags, cons(it2, acc), (if al_truthy(&(any_chg)) { any_chg } else { chg }))
        }
    }
}

/// Transform siblings bottom-up, then reverse the rebuilt list after the first edit.
// local
fn xaf_xform_items_changed(items: Vec<Vec<Val>>, bound: HashMap<Val, Val>, flags: Vec<Val>, acc: Vec<Vec<Val>>) -> Val {
    if items.is_none() {
        (true, reverse(acc))
    } else {
        let it = head(items);
        let nd = xaf_item_node(it);
        if al_eq(al_at(nd, 0), sym("list")) {
            let (chg, nd2) = xaf_xform_node(nd, bound, flags);
            xaf_xform_items_changed(tail(items), bound, flags, cons((if al_truthy(&(chg)) { xaf_item_with_node(it, nd2) } else { it }), acc))
        } else {
            xaf_xform_items_changed(tail(items), bound, flags, cons(it, acc))
        }
    }
}

/// Copy only the prefix that precedes an actual rewrite.
// local
fn xaf_xform_items_prefix(items: Vec<Vec<Val>>, n: i64, acc: Vec<Vec<Val>>) -> Vec<Vec<Val>> {
    if (n == 0) {
        acc
    } else {
        xaf_xform_items_prefix(tail(items), al_wrap((n - 1)), cons(head(items), acc))
    }
}

/// Scan unchanged siblings without allocating; only list nodes are transformable.
// local
fn xaf_xform_items_loop(items: Vec<Vec<Val>>, bound: HashMap<Val, Val>, flags: Vec<Val>, orig: Vec<Vec<Val>>, n: i64) -> Val {
    if items.is_none() {
        (None, orig)
    } else {
        let it = head(items);
        let nd = xaf_item_node(it);
        if al_eq(al_at(nd, 0), sym("list")) {
            let (chg, nd2) = if al_truthy(&(al_at(flags, 4))) {
    xaf_xform_node(nd, bound, flags)
} else {
    xaf_xform_node_inner(nd, bound, flags)
};
            if al_truthy(&(chg)) {
                xaf_xform_items_changed(tail(items), bound, flags, cons(xaf_item_with_node(it, nd2), xaf_xform_items_prefix(orig, n, None)))
            } else {
                xaf_xform_items_loop(tail(items), bound, flags, orig, al_wrap((n + 1)))
            }
        } else {
            xaf_xform_items_loop(tail(items), bound, flags, orig, al_wrap((n + 1)))
        }
    }
}

/// Transform siblings under one lexical scope, sharing the input list when no node changed.
// local
fn xaf_xform_items(items: Vec<Vec<Val>>, bound: HashMap<Val, Val>, flags: Vec<Val>) -> Val {
    xaf_xform_items_loop(items, bound, flags, items, 0)
}

/// Recognize function definition heads (`def`, `defun`, `def-`, `defun-local`).
pub fn xaf_defun_head_p(name: Val) -> Val {
    ((name == "def") || ((name == "defun") || ((name == "def-") || (name == "defun-local"))))
}

/// Mark single-line predicate list items that exceed the column budget as synthetic so the emitter wraps them.
// local
fn xaf_mark_over_col_items(items: Val, src: Val, limit: Val, acc: Val) -> Val {
    if items.is_none() {
        reverse(acc)
    } else {
        let it = head(items);
        let nd = xaf_item_node(it);
        let it2 = if (al_eq(al_at(nd, 0), sym("list")) &&
                pairp(al_at(nd, 1)) &&
                pairp(tail(al_at(nd, 1))) &&
                al_truthy(&(xaf_node_over_col_p(nd, src, limit)))) {
            xaf_item_with_node(it, xaf_mk_list_node(al_at(nd, 1), al_at(nd, 2)))
        } else {
            it
        };
        xaf_mark_over_col_items(tail(items), src, limit, cons(it2, acc))
    }
}

/// Transform predicate expressions inside a refinement type `(Base b p1 p2 ...)` using ordinary expression rules.
// local
fn xaf_xform_refinement_type(nd: Val, items: Val, bound: Val, flags: Val, src: Val) -> Val {
    let base_it = head(items);
    let b_it = head(tail(items));
    let preds = tail(tail(items));
    let bnm = al_at(xaf_item_node(b_it), 2);
    let pbound = map_put(bound, bnm, true);
    let pflags = vec![al_at(flags, 0), al_at(flags, 1), al_at(flags, 2), al_at(flags, 3), None, None];
    let (pchg, preds2) = xaf_xform_items(preds, pbound, pflags);
    let over = (if (!al_truthy(&(pchg))) { xaf_node_over_col_p(nd, src, 88) } else { None });
    if (al_truthy(&(pchg)) || al_truthy(&(over))) {
        let preds3 = (if al_truthy(&(over)) { xaf_mark_over_col_items(preds2, src, 88, None) } else { preds2 });
        (true, xaf_mk_list_node(cons(base_it, cons(b_it, preds3)), al_at(nd, 2)))
    } else {
        (None, nd)
    }
}

/// Transform a list of sibling type-expression items, preserving unchanged items verbatim.
// local
fn xaf_xform_type_items(items: Val, bound: Val, flags: Val, acc: Val, any_chg: Val) -> Val {
    if items.is_none() {
        (any_chg, reverse(acc))
    } else {
        let it = head(items);
        let nd = xaf_item_node(it);
        if al_eq(al_at(nd, 0), sym("list")) {
            let (chg, nd2) = xaf_xform_type_node(nd, bound, flags);
            let it2 = (if al_truthy(&(chg)) { xaf_item_with_node(it, nd2) } else { it });
            xaf_xform_type_items(tail(items), bound, flags, cons(it2, acc), (if al_truthy(&(any_chg)) { any_chg } else { chg }))
        } else {
            xaf_xform_type_items(tail(items), bound, flags, cons(it, acc), any_chg)
        }
    }
}

/// Transform parameter and return types inside a `(fn (A ...) R [eff])` function type.
// local
fn xaf_xform_fn_type(nd: Val, items: Val, bound: Val, flags: Val) -> Val {
    let p_it = head(tail(items));
    let p_nd = xaf_item_node(p_it);
    let rest = tail(tail(items));
    let (pchg, p_it2) = if al_eq(al_at(p_nd, 0), sym("list")) {
    {
        let (c, ps2) = xaf_xform_type_items(al_at(p_nd, 1), bound, flags, None, None);
        if al_truthy(&(c)) {
            (true, xaf_item_with_node(p_it, xaf_mk_list_node(ps2, al_at(p_nd, 2))))
        } else {
            (None, p_it)
        }
    }
} else {
    (None, p_it)
};
    let (rchg, rest2) = if pairp(rest) {
    {
        let (c, r2) = xaf_xform_type_node(xaf_item_node(head(rest)), bound, flags);
        if al_truthy(&(c)) {
            (true, cons(xaf_item_with_node(head(rest), r2), tail(rest)))
        } else {
            (None, rest)
        }
    }
} else {
    (None, rest)
};
    xaf_ret_list_if(
        (if al_truthy(&(pchg)) { pchg } else { rchg }),
        cons(head(items), cons(p_it2, rest2)),
        al_at(nd, 2),
        nd
    )
}

/// Transform a type expression: format refinement predicates and wrap over-wide singleton unions at 88 cols.
// local
fn xaf_xform_type_node(nd: Val, bound: Val, flags: Val) -> Val {
    if (al_truthy(&(al_at(flags, 5))) || (!(al_eq(al_at(nd, 0), sym("list"))))) {
        (None, nd)
    } else {
        let items = al_at(nd, 1);
        if items.is_none() {
            (None, nd)
        } else {
            let tmap = bound.get("__xaf_types__");
            let src = bound.get("__xaf_src__");
            let hd_it = head(items);
            let hn = xaf_sym_low(xaf_item_node(hd_it));
            if al_truthy(&(xaf_is_refinement_type_p(nd, tmap))) {
                xaf_xform_refinement_type(nd, items, bound, flags, src)
            } else if ((hn == "or") && pairp(tail(items))) {
                let (chg, args2) = xaf_xform_type_items(tail(items), bound, flags, None, None);
                let new_args = (if al_truthy(&(chg)) { args2 } else { tail(items) });
                let has_sing = xaf_items_have_singleton_type_p(new_args);
                let wrap_p = if (!al_truthy(&(chg))) {
                    if pairp(tail(tail(items))) {
                        (if al_truthy(&(has_sing)) { xaf_node_over_col_p(nd, src, 88) } else { None })
                    } else {
                        None
                    }
                } else {
                    None
                };
                if (al_truthy(&(chg)) || al_truthy(&(wrap_p))) {
                    (true, if al_truthy(&(has_sing)) {
                        xaf_mk_type_or_node(cons(hd_it, new_args), al_at(nd, 2))
                    } else {
                        xaf_mk_list_node(cons(hd_it, new_args), al_at(nd, 2))
                    })
                } else {
                    (None, nd)
                }
            } else if al_truthy(&(xaf_t15_record_head_p(hn))) {
                xaf_t15_xform_record_type(nd, items, bound, flags, src)
            } else if ((!hn.is_none()) && al_truthy(&(xaf_t21_vecn_head_p(hn)))) {
                xaf_t21_xform_vecn_type(nd, items, bound, flags, src)
            } else if (((hn == "fn") || (hn == "function")) && pairp(tail(items))) {
                xaf_xform_fn_type(nd, items, bound, flags)
            } else if (hn == "quote") {
                (None, nd)
            } else {
                let (chg, args2) = xaf_xform_type_items(tail(items), bound, flags, None, None);
                xaf_ret_list_if(chg, cons(hd_it, args2), al_at(nd, 2), nd)
            }
        }
    }
}

/// Transform the RHS type of a top-level or module `(type Name RHS)` alias declaration.
pub fn xaf_xform_type_decl_node(nd: Val, bound: Val, flags: Val) -> Val {
    if (al_truthy(&(al_at(flags, 5))) ||
        (!(al_eq(al_at(nd, 0), sym("list")))) ||
        (!(xaf_list_len(al_at(nd, 1)) == 3))) {
        (None, nd)
    } else {
        let items = al_at(nd, 1);
        let hdr_nd = xaf_item_node(head(tail(items)));
        let rhs_it = nth(2, items);
        let b1 = if (al_eq(al_at(hdr_nd, 0), sym("list")) &&
                pairp(al_at(hdr_nd, 1)) &&
                pairp(tail(al_at(hdr_nd, 1)))) {
            map_put(bound, "__xaf_fn_tparams__", xaf_bind_tparams_map(tail(al_at(hdr_nd, 1)), al_map_get_or(bound, "__xaf_fn_tparams__", HashMap::new())))
        } else {
            bound
        };
        let (chg, rhs2) = xaf_xform_type_node(xaf_item_node(rhs_it), b1, flags);
        xaf_ret_list_if(
            chg,
            vec![head(items), head(tail(items)), xaf_item_with_node(rhs_it, rhs2)],
            al_at(nd, 2),
            nd
        )
    }
}

/// Transform the type annotation inside a single `(var Type)` binder item when present.
// local
fn xaf_xform_typed_binder_item(it: Val, bound: Val, flags: Val) -> Val {
    let nd = xaf_item_node(it);
    if (al_eq(al_at(nd, 0), sym("list")) &&
        al_truthy(&({
            let xs = al_at(nd, 1);
            if pairp(xs) {
                if pairp(tail(xs)) {
                    (if tail(tail(xs)).is_none() { xaf_is_sym_node(xaf_item_node(head(xs))) } else { None })
                } else {
                    None
                }
            } else {
                None
            }
        }))) {
        let xs = al_at(nd, 1);
        let ty_it = head(tail(xs));
        let (chg, ty2) = xaf_xform_type_node(xaf_item_node(ty_it), bound, flags);
        if al_truthy(&(chg)) {
            (true, xaf_item_with_node(
                it,
                xaf_mk_list_node(vec![head(xs), xaf_item_with_node(ty_it, ty2)], al_at(nd, 2))
            ))
        } else {
            (None, it)
        }
    } else {
        (None, it)
    }
}

/// Transform type annotations across a list of parameter or `bind` binder items.
// local
fn xaf_xform_typed_binders_loop(items: Val, bound: Val, flags: Val, acc: Val, any_chg: Val) -> Val {
    if items.is_none() {
        (any_chg, reverse(acc))
    } else {
        let (chg, it2) = xaf_xform_typed_binder_item(head(items), bound, flags);
        xaf_xform_typed_binders_loop(tail(items), bound, flags, cons(it2, acc), (if al_truthy(&(any_chg)) { any_chg } else { chg }))
    }
}

/// Transform type annotations inside a parenthesized parameter or `bind` binder list node.
// local
fn xaf_xform_typed_binders_node(nd: Val, bound: Val, flags: Val) -> Val {
    if (!(al_eq(al_at(nd, 0), sym("list")))) {
        (None, nd)
    } else {
        let (chg, xs2) = xaf_xform_typed_binders_loop(al_at(nd, 1), bound, flags, None, None);
        xaf_ret_list_if(chg, xs2, al_at(nd, 2), nd)
    }
}

/// Detect whether a return-type CST node contains a singleton union or refinement under the active scope `tmap`.
// local
fn xaf_type_has_wrap_p(nd: Val, tmap: Val) -> Val {
    if (!(al_eq(al_at(nd, 0), sym("list")))) {
        None
    } else {
        let items = al_at(nd, 1);
        if items.is_none() {
            None
        } else {
            let hn = xaf_sym_low(xaf_item_node(head(items)));
            if ((hn == "or") &&
                pairp(tail(items)) &&
                al_truthy(&(xaf_items_have_singleton_type_p(tail(items))))) {
                true
            } else if al_truthy(&(xaf_is_refinement_type_p(nd, tmap))) {
                true
            } else if al_truthy(&(xaf_t15_record_head_p(hn))) {
                true
            } else if ((!hn.is_none()) && al_truthy(&(xaf_t21_vecn_head_p(hn)))) {
                if al_truthy(&(xaf_t21_poly_vec_head_p(hn))) {
                    if pairp(tail(items)) {
                        xaf_type_has_wrap_p(xaf_item_node(head(tail(items))), tmap)
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                xaf_any_p(
                    tail(items),
                    (|it| {
                        xaf_type_has_wrap_p(xaf_item_node(it), tmap)
                    })
                )
            }
        }
    }
}

/// Tag the `->` atom of a rebuilt `def`/`lambda` return header when its return type follows the 88-col budget.
// local
fn xaf_tag_t12_ret_hdr(hdr: Val, tmap: Val) -> Val {
    if (pairp(hdr) &&
        pairp(tail(hdr)) &&
        (xaf_sym_low(xaf_item_node(head(hdr))) == "->") &&
        al_truthy(&(xaf_type_has_wrap_p(xaf_item_node(head(tail(hdr))), tmap)))) {
        let a_it = head(hdr);
        let a_nd = xaf_item_node(a_it);
        let tagged = vec![
            sym("atom"),
            al_at(a_nd, 1),
            al_at(a_nd, 2),
            al_at(a_nd, 3),
            al_at(a_nd, 4),
            al_at(a_nd, 5),
            al_at(a_nd, 6),
            sym("t12-ret")
        ];
        cons(xaf_item_with_node(a_it, tagged), tail(hdr))
    } else {
        hdr
    }
}

/// Test whether a declaration head (`struct`/`defstruct`/`data`) is shadowed by a local binder or top-level def.
// local
fn xaf_decl_shadowed_p(hn: String, bound: HashMap<Val, Val>) -> bool {
    if (!bound.get(hn).is_none()) {
        true
    } else {
        {
            let ls = bound.get("__xaf_ldef_set__");
            ((!ls.is_none()) && ls.contains_key(hn))
        }
    }
}

/// Transform the return type inside an optional `(-> RetType [!caps])` header list.
// local
fn xaf_xform_ret_hdr(hdr: Val, bound: Val, flags: Val) -> Val {
    if (pairp(hdr) && pairp(tail(hdr)) && (xaf_sym_low(xaf_item_node(head(hdr))) == "->")) {
        let r_it = head(tail(hdr));
        let (chg, r2) = xaf_xform_type_node(xaf_item_node(r_it), bound, flags);
        if al_truthy(&(chg)) {
            (true, cons(head(hdr), cons(xaf_item_with_node(r_it, r2), tail(tail(hdr)))))
        } else {
            (None, hdr)
        }
    } else {
        (None, hdr)
    }
}

/// Transform field type annotations inside a `struct` or `data` variant field list.
// local
fn xaf_xform_struct_fields(fields: Val, bound: Val, flags: Val, acc: Val, any_chg: Val) -> Val {
    if fields.is_none() {
        (any_chg, reverse(acc))
    } else {
        let (chg, it2) = xaf_xform_typed_binder_item(head(fields), bound, flags);
        xaf_xform_struct_fields(tail(fields), bound, flags, cons(it2, acc), (if al_truthy(&(any_chg)) { any_chg } else { chg }))
    }
}

/// Transform field type annotations inside a `struct`/`defstruct` declaration without touching field names.
// local
fn xaf_xform_struct_form(nd: Val, items: Val, bound: Val, flags: Val) -> Val {
    if (tail(items).is_none() || tail(tail(items)).is_none()) {
        (None, nd)
    } else {
        let hdr_nd = xaf_item_node(head(tail(items)));
        let fields = tail(tail(items));
        let b1 = if (al_eq(al_at(hdr_nd, 0), sym("list")) &&
                pairp(al_at(hdr_nd, 1)) &&
                pairp(tail(al_at(hdr_nd, 1)))) {
            map_put(bound, "__xaf_fn_tparams__", xaf_bind_tparams_map(tail(al_at(hdr_nd, 1)), al_map_get_or(bound, "__xaf_fn_tparams__", HashMap::new())))
        } else {
            bound
        };
        if (tail(fields).is_none() &&
            al_truthy(&({
                let f0 = xaf_item_node(head(fields));
                (
                    al_eq(al_at(f0, 0), sym("list")) &&
                    (pairp(al_at(f0, 1)) && al_eq(al_at(xaf_item_node(head(al_at(f0, 1))), 0), sym("list")))
                )
            }))) {
            let f0_it = head(fields);
            let f0_nd = xaf_item_node(head(fields));
            let (chg, fs2) = xaf_xform_struct_fields(al_at(f0_nd, 1), b1, flags, None, None);
            xaf_ret_list_if(
                chg,
                vec![
                    head(items),
                    head(tail(items)),
                    xaf_item_with_node(f0_it, xaf_mk_list_node(fs2, al_at(f0_nd, 2)))
                ],
                al_at(nd, 2),
                nd
            )
        } else {
            let (chg, fs2) = xaf_xform_struct_fields(fields, b1, flags, None, None);
            xaf_ret_list_if(chg, cons(head(items), cons(head(tail(items)), fs2)), al_at(nd, 2), nd)
        }
    }
}

/// Transform payload field types across all variants of a `data` declaration.
// local
fn xaf_xform_data_variants(vars: Val, bound: Val, flags: Val, acc: Val, any_chg: Val) -> Val {
    if vars.is_none() {
        (any_chg, reverse(acc))
    } else {
        let it = head(vars);
        let vnd = xaf_item_node(it);
        if (al_eq(al_at(vnd, 0), sym("list")) && pairp(al_at(vnd, 1)) && pairp(tail(al_at(vnd, 1)))) {
            let xs = al_at(vnd, 1);
            let (chg, fs2) = xaf_xform_struct_fields(tail(xs), bound, flags, None, None);
            let it2 = if al_truthy(&(chg)) {
                xaf_item_with_node(it, xaf_mk_list_node(cons(head(xs), fs2), al_at(vnd, 2)))
            } else {
                it
            };
            xaf_xform_data_variants(tail(vars), bound, flags, cons(it2, acc), (if al_truthy(&(any_chg)) { any_chg } else { chg }))
        } else {
            xaf_xform_data_variants(tail(vars), bound, flags, cons(it, acc), any_chg)
        }
    }
}

/// Transform variant field type annotations inside a `data` ADT declaration.
// local
fn xaf_xform_data_form(nd: Val, items: Val, bound: Val, flags: Val) -> Val {
    if (tail(items).is_none() || tail(tail(items)).is_none()) {
        (None, nd)
    } else {
        let hdr_nd = xaf_item_node(head(tail(items)));
        let b1 = if (al_eq(al_at(hdr_nd, 0), sym("list")) &&
                pairp(al_at(hdr_nd, 1)) &&
                pairp(tail(al_at(hdr_nd, 1)))) {
            map_put(bound, "__xaf_fn_tparams__", xaf_bind_tparams_map(tail(al_at(hdr_nd, 1)), al_map_get_or(bound, "__xaf_fn_tparams__", HashMap::new())))
        } else {
            bound
        };
        let (chg, vs2) = xaf_xform_data_variants(tail(tail(items)), b1, flags, None, None);
        xaf_ret_list_if(chg, cons(head(items), cons(head(tail(items)), vs2)), al_at(nd, 2), nd)
    }
}

/// Transform top-level or direct `(module ...)` declaration items, formatting `(type ...)` RHS refinements and unions.
pub fn xaf_xform_decl_items(items: Val, bound: Val, flags: Val, acc: Val, any_chg: Val) -> Val {
    if items.is_none() {
        (any_chg, reverse(acc))
    } else {
        let it = head(items);
        let nd = xaf_item_node(it);
        if al_truthy(&(xaf_node_depth_gt_p(nd, 2048))) {
            xaf_xform_decl_items(tail(items), bound, flags, cons(it, acc), any_chg)
        } else if (xaf_list_head_low(nd) == "type") {
            let (chg, nd2) = xaf_xform_type_decl_node(nd, bound, flags);
            let it2 = (if al_truthy(&(chg)) { xaf_item_with_node(it, nd2) } else { it });
            xaf_xform_decl_items(tail(items), bound, flags, cons(it2, acc), (if al_truthy(&(any_chg)) { any_chg } else { chg }))
        } else {
            let (chg, nd2) = xaf_xform_node(nd, bound, flags);
            let it2 = (if al_truthy(&(chg)) { xaf_item_with_node(it, nd2) } else { it });
            xaf_xform_decl_items(tail(items), bound, flags, cons(it2, acc), (if al_truthy(&(any_chg)) { any_chg } else { chg }))
        }
    }
}

/// Transform top-level or module items in source order, updating the fold context at each `import`.
pub fn xaf_xform_scope_items(items: Val, bound: Val, flags: Val, mmods: Val, mexports: Val, aconf: Val, acc: Val, any_chg: Val) -> Val {
    if items.is_none() {
        (any_chg, reverse(acc))
    } else {
        let it = head(items);
        let nd = xaf_item_node(it);
        let name = xaf_list_head_low(nd);
        if (name == "import") {
            let fctx2 = xaf_apply_import_to_fctx(nd, bound.get("__xaf_fold_ctx__"), mmods, mexports, aconf);
            let b2 = map_put(bound, "__xaf_fold_ctx__", fctx2);
            xaf_xform_scope_items(tail(items), b2, flags, mmods, mexports, aconf, cons(it, acc), any_chg)
        } else if al_truthy(&(xaf_node_depth_gt_p(nd, 2048))) {
            xaf_xform_scope_items(tail(items), bound, flags, mmods, mexports, aconf, cons(it, acc), any_chg)
        } else if (name == "type") {
            if al_truthy(&(al_at(flags, 5))) {
                xaf_xform_scope_items(tail(items), bound, flags, mmods, mexports, aconf, cons(it, acc), any_chg)
            } else {
                let (chg, nd2) = xaf_xform_type_decl_node(nd, bound, flags);
                let it2 = (if al_truthy(&(chg)) { xaf_item_with_node(it, nd2) } else { it });
                xaf_xform_scope_items(tail(items), bound, flags, mmods, mexports, aconf, cons(it2, acc), (if al_truthy(&(any_chg)) { any_chg } else { chg }))
            }
        } else if (al_truthy(&(al_at(flags, 5))) && (!al_truthy(&(xaf_defun_head_p(name))))) {
            xaf_xform_scope_items(tail(items), bound, flags, mmods, mexports, aconf, cons(it, acc), any_chg)
        } else {
            let (chg, nd2) = xaf_xform_node(nd, bound, flags);
            let it2 = (if al_truthy(&(chg)) { xaf_item_with_node(it, nd2) } else { it });
            xaf_xform_scope_items(tail(items), bound, flags, mmods, mexports, aconf, cons(it2, acc), (if al_truthy(&(any_chg)) { any_chg } else { chg }))
        }
    }
}

/// Transform typed LHS annotations and RHS expressions of `let`/`let*`/`par-let` bindings under lexical scope.
pub fn xaf_xform_let_bnds(bitems: Val, eval_bound: Val, cur_bound: Val, seq_p: Val, flags: Val, acc: Val, any_chg: Val) -> Val {
    if bitems.is_none() {
        (any_chg, reverse(acc), cur_bound)
    } else {
        let bi = head(bitems);
        let bnd = xaf_item_node(bi);
        if (al_eq(al_at(bnd, 0), sym("list")) &&
            al_truthy(&({
                let bs = al_at(bnd, 1);
                (pairp(bs) && (pairp(tail(bs)) && tail(tail(bs)).is_none()))
            }))) {
            let bs = al_at(bnd, 1);
            let lhs_it = head(bs);
            let rhs_it = head(tail(bs));
            let lhs_nd = xaf_item_node(lhs_it);
            let rhs_nd = xaf_item_node(rhs_it);
            let nm = (if al_truthy(&(xaf_is_sym_node(lhs_nd))) { al_at(lhs_nd, 2) } else { (if (al_eq(al_at(lhs_nd, 0), sym("list")) &&
                pairp(al_at(lhs_nd, 1)) &&
                al_truthy(&(xaf_is_sym_node(xaf_item_node(head(al_at(lhs_nd, 1))))))) { al_at(xaf_item_node(head(al_at(lhs_nd, 1))), 2) } else { None }) });
            let tag = if (al_eq(al_at(lhs_nd, 0), sym("list")) && al_truthy(&(xaf_lhs_is_uniq_p(lhs_nd, cur_bound)))) {
                sym("uniq")
            } else {
                true
            };
            let eb = (if al_truthy(&(seq_p)) { cur_bound } else { eval_bound });
            let nb = (if nm.is_none() { cur_bound } else { map_put(cur_bound, nm, tag) });
            let (lchg, lhs_it2) = xaf_xform_typed_binder_item(lhs_it, eb, flags);
            let (rchg, rhs2) = if al_eq(al_at(rhs_nd, 0), sym("list")) {
    xaf_xform_node(rhs_nd, eb, flags)
} else {
    (None, rhs_nd)
};
            let chg = (if al_truthy(&(lchg)) { lchg } else { rchg });
            let bi2 = if al_truthy(&(chg)) {
                xaf_item_with_node(
                    bi,
                    xaf_mk_list_node(
                        vec![lhs_it2, (if al_truthy(&(rchg)) { xaf_item_with_node(rhs_it, rhs2) } else { rhs_it })],
                        al_at(bnd, 2)
                    )
                )
            } else {
                bi
            };
            xaf_xform_let_bnds(tail(bitems), eval_bound, nb, seq_p, flags, cons(bi2, acc), (if al_truthy(&(any_chg)) { any_chg } else { chg }))
        } else {
            xaf_xform_let_bnds(tail(bitems), eval_bound, cur_bound, seq_p, flags, cons(bi, acc), any_chg)
        }
    }
}

/// Transform clause expressions, skipping the literal key in `case` but visiting the test in `cond`.
// local
fn xaf_xform_clauses(keep_key: bool, cls: Vec<Vec<Val>>, bound: HashMap<Val, Val>, flags: Vec<Val>, acc: Vec<Vec<Val>>, any_chg: bool) -> Val {
    if cls.is_none() {
        (any_chg, reverse(acc))
    } else {
        let ci = head(cls);
        let cnd = xaf_item_node(ci);
        if (al_eq(al_at(cnd, 0), sym("list")) && ((!al_truthy(&(keep_key))) || pairp(al_at(cnd, 1)))) {
            let items = al_at(cnd, 1);
            let (chg, body) = xaf_xform_items((if al_truthy(&(keep_key)) { tail(items) } else { items }), bound, flags);
            let ci2 = if al_truthy(&(chg)) {
                xaf_item_with_node(
                    ci,
                    xaf_mk_list_node(
                        (if al_truthy(&(keep_key)) { cons(head(items), body) } else { body }),
                        al_at(cnd, 2)
                    )
                )
            } else {
                ci
            };
            xaf_xform_clauses(keep_key, tail(cls), bound, flags, cons(ci2, acc), (if al_truthy(&(any_chg)) { any_chg } else { chg }))
        } else {
            xaf_xform_clauses(keep_key, tail(cls), bound, flags, cons(ci, acc), any_chg)
        }
    }
}

/// Mark rewrite targets found in a pattern as shadowed in its clause.
// local
fn xaf_bind_pat_specials_loop(pat_nd: Val, bound: HashMap<Val, Val>, names: XafStrlist) -> HashMap<Val, Val> {
    if names.is_none() {
        bound
    } else {
        let name = head(names);
        xaf_bind_pat_specials_loop(pat_nd, (if al_truthy(&(xaf_mentions_sym(pat_nd, name))) { map_put(bound, name, true) } else { bound }), tail(names))
    }
}

/// Keep formatter-introduced special forms from capturing pattern variables (including record puns).
pub fn xaf_bind_pat_specials(pat_nd: Val, bound: Val) -> Val {
    xaf_t18_bind_pat_pun_specials(
        pat_nd,
        xaf_bind_pat_specials_loop(pat_nd, bound, vec!["t", "cond", "and", "or", "->>", "let*"])
    )
}

/// Transform `match`/`recv-match` clause patterns (record/type/defaults), guards, and bodies with pattern variables bound.
pub fn xaf_xform_match_cls(cls: Val, bound: Val, flags: Val, acc: Val, any_chg: Val) -> Val {
    if cls.is_none() {
        (any_chg, reverse(acc))
    } else {
        let ci = head(cls);
        let cnd = xaf_item_node(ci);
        if (al_eq(al_at(cnd, 0), sym("list")) && pairp(al_at(cnd, 1)) && pairp(tail(al_at(cnd, 1)))) {
            let pat_it = head(al_at(cnd, 1));
            let pat_nd = xaf_item_node(pat_it);
            let b1 = xaf_bind_pat_specials(pat_nd, bound);
            let b2 = (if al_truthy(&(al_at(flags, 4))) { xaf_bind_pat_vars(pat_nd, b1) } else { b1 });
            let rest = tail(al_at(cnd, 1));
            let (pchg, pat_nd2) = xaf_t18_xform_pat(pat_nd, bound, flags);
            let pat_it2 = (if al_truthy(&(pchg)) { xaf_item_with_node(pat_it, pat_nd2) } else { pat_it });
            if ((xaf_sym_low(xaf_item_node(head(rest))) == ":when") &&
                pairp(tail(rest)) &&
                pairp(tail(tail(rest)))) {
                let (chg1, g2) = xaf_xform_node(xaf_item_node(head(tail(rest))), b2, flags);
                let (chg2, bd2) = xaf_xform_items(tail(tail(rest)), b2, flags);
                let chg = (if al_truthy(&(pchg)) { pchg } else { (if al_truthy(&(chg1)) { chg1 } else { chg2 }) });
                let ci2 = if al_truthy(&(chg)) {
                    xaf_item_with_node(
                        ci,
                        xaf_mk_list_node(
                            cons(pat_it2, cons(head(rest), cons(xaf_item_with_node(head(tail(rest)), g2), bd2))),
                            al_at(cnd, 2)
                        )
                    )
                } else {
                    ci
                };
                xaf_xform_match_cls(tail(cls), bound, flags, cons(ci2, acc), (if al_truthy(&(any_chg)) { any_chg } else { chg }))
            } else {
                let (chg0, bd2) = xaf_xform_items(rest, b2, flags);
                let chg = (if al_truthy(&(pchg)) { pchg } else { chg0 });
                let ci2 = if al_truthy(&(chg)) {
                    xaf_item_with_node(ci, xaf_mk_list_node(cons(pat_it2, bd2), al_at(cnd, 2)))
                } else {
                    ci
                };
                xaf_xform_match_cls(tail(cls), bound, flags, cons(ci2, acc), (if al_truthy(&(any_chg)) { any_chg } else { chg }))
            }
        } else {
            xaf_xform_match_cls(tail(cls), bound, flags, cons(ci, acc), any_chg)
        }
    }
}

/// Orchestrate Tier 1 let-folding, iterative `let`/`let*` flattening, `->>` threading, and Tier 2 folding on let forms.
pub fn xaf_xform_let_form(nd: Val, hn: Val, bound: Val, flags: Val) -> Val {
    let items = al_at(nd, 1);
    let bnds_it = head(tail(items));
    let bnds_nd = xaf_item_node(bnds_it);
    let body = tail(tail(items));
    let is_star = (hn == "let*");
    if (!(al_eq(al_at(bnds_nd, 0), sym("list")))) {
        (None, nd)
    } else {
        let (lt1_chg, lt1_nd) = if (al_truthy(&(al_at(flags, 4))) && (!(al_truthy(&(al_at(flags, 5))))) && (hn == "let")) {
    xaf_try_fold_let_t1(nd, bound, flags)
} else {
    (None, nd)
};
        if al_truthy(&(lt1_chg)) {
            (true, lt1_nd)
        } else {
            let (flat_chg, fnd) = if (al_truthy(&(al_at(flags, 0))) &&
        (!bound.contains_key("let*")) &&
        ((hn == "let") || (hn == "let*"))) {
    xaf_flatten_let_loop(nd, None, None, None, bound)
} else {
    (None, nd)
};
            let fitems = al_at(fnd, 1);
            let fhn = xaf_sym_low(xaf_item_node(head(fitems)));
            let fbnds_it = head(tail(fitems));
            let fbnds_nd = xaf_item_node(fbnds_it);
            let fbody = tail(tail(fitems));
            let fstar = (fhn == "let*");
            let (bchg, b2, nb) = xaf_xform_let_bnds(al_at(fbnds_nd, 1), bound, bound, fstar, flags, None, None);
            let (bdchg, bd2) = xaf_xform_items(fbody, nb, flags);
            let any1 = if al_truthy(&(flat_chg)) {
                flat_chg
            } else {
                (if al_truthy(&(bchg)) { bchg } else { bdchg })
            };
            let cur = if al_truthy(&(any1)) {
                xaf_mk_list_node(
                    cons(
                        head(fitems),
                        cons(
                            xaf_item_with_node(
                                fbnds_it,
                                (if al_truthy(&(bchg)) { xaf_mk_list_node(b2, al_at(fbnds_nd, 2)) } else { fbnds_nd })
                            ),
                            bd2
                        )
                    ),
                    al_at(fnd, 2)
                )
            } else {
                nd
            };
            let (flat2, fnd2) = if (al_truthy(&(bdchg)) &&
        al_truthy(&(al_at(flags, 0))) &&
        (!bound.contains_key("let*")) &&
        ((fhn == "let") || (fhn == "let*"))) {
    xaf_flatten_let_loop(cur, None, None, None, bound)
} else {
    (None, cur)
};
            let any2 = (if al_truthy(&(any1)) { any1 } else { flat2 });
            let c2items = al_at(fnd2, 1);
            let c2hn = xaf_sym_low(xaf_item_node(head(c2items)));
            let c2bnds = xaf_item_node(head(tail(c2items)));
            let c2body = tail(tail(c2items));
            let (res_chg, res_nd) = if (al_truthy(&(al_at(flags, 1))) &&
        (c2hn == "let*") &&
        pairp(c2body) &&
        tail(c2body).is_none() &&
        al_eq(al_at(c2bnds, 0), sym("list"))) {
    {
        let (tchg, tnd) = xaf_try_thread_letstar(head(c2items), head(tail(c2items)), head(c2body), al_at(fnd2, 2), bound);
        if al_truthy(&(tchg)) {
            (true, tnd)
        } else {
            (any2, fnd2)
        }
    }
} else {
    (any2, fnd2)
};
            if (al_truthy(&(al_at(flags, 4))) && (!(al_truthy(&(al_at(flags, 5)))))) {
                let (m2chg, m2nd) = xaf_try_fold_t2(res_nd, bound, None);
                if al_truthy(&(m2chg)) {
                    (true, m2nd)
                } else {
                    (res_chg, res_nd)
                }
            } else {
                (res_chg, res_nd)
            }
        }
    }
}

/// Orchestrate then-guard `and` folding, else-if `cond` flattening, and Tier 1/Tier 2 folding on `if` forms.
pub fn xaf_xform_if_form(nd: Val, bound: Val, flags: Val) -> Val {
    let items = al_at(nd, 1);
    let (achg, a2) = xaf_xform_items(tail(items), bound, flags);
    let cur = (if al_truthy(&(achg)) { xaf_mk_list_node(cons(head(items), a2), al_at(nd, 2)) } else { nd });
    let (gchg, gnd) = (if al_truthy(&(al_at(flags, 3))) { xaf_try_then_guard(cur, bound) } else { (None, cur) });
    let cur2 = (if al_truthy(&(gchg)) { gnd } else { cur });
    let (cchg, cnd) = (if al_truthy(&(al_at(flags, 2))) { xaf_try_elseif_to_cond(cur2, bound) } else { (None, cur2) });
    let cur3 = (if al_truthy(&(cchg)) { cnd } else { cur2 });
    let any1 = (if al_truthy(&(achg)) { achg } else { (if al_truthy(&(gchg)) { gchg } else { cchg }) });
    if ((!(al_truthy(&(al_at(flags, 4))))) || al_truthy(&(al_at(flags, 5)))) {
        (any1, cur3)
    } else {
        let (t1chg, t1nd) = (if (xaf_list_head_low(cur3) == "if") { xaf_try_fold_if_t1(cur3, bound) } else { (None, cur3) });
        if al_truthy(&(t1chg)) {
            (true, t1nd)
        } else {
            let (t2chg, t2nd) = xaf_try_fold_t2(cur3, bound, None);
            if al_truthy(&(t2chg)) {
                (true, t2nd)
            } else {
                (any1, cur3)
            }
        }
    }
}

/// Partition optional `-> RetType` and `!cap` annotations from a function definition's body items.
pub fn xaf_skip_defun_header(rest: Val) -> Val {
    let h1 = if (pairp(rest) &&
            (xaf_sym_low(xaf_item_node(head(rest))) == "->") &&
            pairp(tail(rest)) &&
            pairp(tail(tail(rest)))) {
        vec![head(rest), head(tail(rest))]
    } else {
        None
    };
    let r1 = (if h1.is_none() { rest } else { tail(tail(rest)) });
    let c0 = (if (pairp(r1) && pairp(tail(r1))) { xaf_item_node(head(r1)) } else { None });
    let is_cap = if (!c0.is_none()) {
        al_or(
            if al_truthy(&(xaf_is_sym_node(c0))) {
                (((al_at(c0, 2)).len() > 0) && (al_at(al_at(c0, 2), 0) == 33))
            } else {
                None
            },
            || if al_eq(al_at(c0, 0), sym("list")) {
                if pairp(al_at(c0, 1)) {
                    {
                        let s = xaf_sym_low(xaf_item_node(head(al_at(c0, 1))));
                        ((!s.is_none()) && ((s.len() > 0) && (al_at(s, 0) == 33)))
                    }
                } else {
                    None
                }
            } else {
                None
            }
        )
    } else {
        None
    };
    if al_truthy(&(is_cap)) {
        (xaf_append(h1, vec![head(r1)]), tail(r1))
    } else {
        (h1, r1)
    }
}

/// Partition an optional `-> RetType` return-type annotation from a `lambda` body list.
pub fn xaf_skip_lambda_header(rest: Val) -> Val {
    if (pairp(rest) &&
        (xaf_sym_low(xaf_item_node(head(rest))) == "->") &&
        pairp(tail(rest)) &&
        pairp(tail(tail(rest)))) {
        (vec![head(rest), head(tail(rest))], tail(tail(rest)))
    } else {
        (None, rest)
    }
}

/// Separate leading `requires`/`ensures`/`decreases`/`invariant` contracts so formatting does not rewrite them.
pub fn xaf_skip_defun_contracts(rest: Val, acc: Val) -> Val {
    if (pairp(rest) && pairp(tail(rest))) {
        let hn = xaf_list_head_low(xaf_item_node(head(rest)));
        if ((hn == "requires") || (hn == "ensures") || (hn == "decreases") || (hn == "invariant")) {
            xaf_skip_defun_contracts(tail(rest), cons(head(rest), acc))
        } else {
            (reverse(acc), rest)
        }
    } else {
        (reverse(acc), rest)
    }
}

/// Transform parameter and return type annotations inside a bodyless trait method declaration.
// local
fn xaf_xform_trait_method_decl(nd: Val, bound: Val, flags: Val) -> Val {
    let xs = al_at(nd, 1);
    if (tail(xs).is_none() || (!(al_eq(al_at(xaf_item_node(head(tail(xs))), 0), sym("list"))))) {
        (None, nd)
    } else {
        let (pchg, ps2) = xaf_xform_typed_binders_node(xaf_item_node(head(tail(xs))), bound, flags);
        let (hchg, rest2) = xaf_xform_ret_hdr(tail(tail(xs)), bound, flags);
        xaf_ret_list_if(
            (if al_truthy(&(pchg)) { pchg } else { hchg }),
            cons(
                head(xs),
                cons(
                    (if al_truthy(&(pchg)) { xaf_item_with_node(head(tail(xs)), ps2) } else { head(tail(xs)) }),
                    rest2
                )
            ),
            al_at(nd, 2),
            nd
        )
    }
}

/// Transform member definitions (`def`, `def-`, `defun`, `defun-local`) and bodyless `trait` method type
/// signatures while leaving `impl` non-def forms untouched.
// local
fn xaf_xform_trait_members(items: Val, is_trait: Val, bound: Val, flags: Val, acc: Val, any_chg: Val) -> Val {
    if items.is_none() {
        (any_chg, reverse(acc))
    } else {
        let it = head(items);
        let nd = xaf_item_node(it);
        let xs = (if (al_eq(al_at(nd, 0), sym("list")) && pairp(al_at(nd, 1))) { al_at(nd, 1) } else { None });
        let defp = if (!xs.is_none()) {
            if al_truthy(&(xaf_defun_head_p(xaf_sym_low(xaf_item_node(head(xs)))))) {
                (if (xaf_list_len(xs) >= 4) { xaf_param_spec_node_p(xaf_item_node(nth(2, xs))) } else { None })
            } else {
                None
            }
        } else {
            None
        };
        if al_truthy(&(xaf_t15_assoc_entry_p(nd))) {
            xaf_xform_trait_members(tail(items), is_trait, bound, flags, cons(it, acc), any_chg)
        } else if al_truthy(&(defp)) {
            let (chg, nd2) = xaf_xform_node(nd, bound, flags);
            let it2 = (if al_truthy(&(chg)) { xaf_item_with_node(it, nd2) } else { it });
            xaf_xform_trait_members(tail(items), is_trait, bound, flags, cons(it2, acc), (if al_truthy(&(any_chg)) { any_chg } else { chg }))
        } else if (al_truthy(&(is_trait)) && (!xs.is_none())) {
            let (chg, nd2) = xaf_xform_trait_method_decl(nd, bound, flags);
            let it2 = (if al_truthy(&(chg)) { xaf_item_with_node(it, nd2) } else { it });
            xaf_xform_trait_members(tail(items), is_trait, bound, flags, cons(it2, acc), (if al_truthy(&(any_chg)) { any_chg } else { chg }))
        } else {
            xaf_xform_trait_members(tail(items), is_trait, bound, flags, cons(it, acc), any_chg)
        }
    }
}

/// Declaration-level handler for `(trait (C a) [:super ...] ...)` and `(impl [<constraints>] (C T) ...)`:
/// never rewrite or fold the form itself, its header, or a bodyless method declaration; only descend into member bodies.
// local
fn xaf_xform_trait_impl_form(nd: Val, hn: Val, items: Val, bound: Val, flags: Val) -> Val {
    let (hdr, members) = xaf_split_trait_impl_hdr(hn, tail(items));
    let h0 = xaf_item_node(head(hdr));
    let b0 = (if ((hn == "trait") &&
        al_eq(al_at(h0, 0), sym("list")) &&
        pairp(al_at(h0, 1)) &&
        pairp(tail(al_at(h0, 1)))) { map_put(bound, "__xaf_fn_tparams__", xaf_bind_tparams_map(tail(al_at(h0, 1)), al_map_get_or(bound, "__xaf_fn_tparams__", HashMap::new()))) } else { (if ((hn == "impl") && pairp(tail(hdr)) && al_eq(al_at(h0, 0), sym("list")) && pairp(al_at(h0, 1))) { map_put(bound, "__xaf_fn_tparams__", xaf_bind_tparams_map(al_at(h0, 1), al_map_get_or(bound, "__xaf_fn_tparams__", HashMap::new()))) } else { bound }) });
    let (chg, ms) = xaf_xform_trait_members(members, (hn == "trait"), b0, if al_truthy(&(xaf_t15_no_fold_trait_impl_p(hn, hdr, members))) {
    xaf_t15_flags_no_fold(flags)
} else {
    flags
}, None, None);
    xaf_ret_list_if(
        (if al_truthy(&(chg)) { chg } else { xaf_t18b_trait_hdr_change_p(hdr, bound) }),
        cons(head(items), xaf_append(hdr, ms)),
        al_at(nd, 2),
        nd
    )
}

/// Top-level CST node transformer; folds discovered templates in preorder before descending.
pub fn xaf_xform_node(nd: Val, bound: Val, flags: Val) -> Val {
    if (al_truthy(&(al_at(flags, 5))) && al_eq(al_at(nd, 0), sym("list")) && pairp(al_at(nd, 1))) {
        let head_2 = xaf_item_node(head(al_at(nd, 1)));
        let name = xaf_sym_low(head_2);
        if (name.is_none() ||
            al_truthy(&(xaf_disc_skip_form_p(name, bound))) ||
            al_truthy(&(xaf_t2_bad_tmpl_head_p(head_2)))) {
            xaf_xform_node_inner(nd, bound, flags)
        } else {
            let (folded, result) = xaf_try_fold_t2(nd, bound, true);
            if al_truthy(&(folded)) {
                (true, result)
            } else {
                xaf_xform_node_inner(nd, bound, flags)
            }
        }
    } else {
        xaf_xform_node_inner(nd, bound, flags)
    }
}

/// Check whether a head symbol belongs to the skip-untouched special/declaration forms (fast first-byte dispatch).
// local
fn xaf_skip_head_p(hn: String, c0: i64) -> bool {
    match c0 {
        113 => {
            ((hn == "quote") || (hn == "quasiquote"))
        }
        117 => {
            ((hn == "unquote") || (hn == "unquote-splicing"))
        }
        100 => {
            (hn == "defmacro")
        }
        95 => {
            (hn == "__xa_vec_lit")
        }
        101 => {
            ((hn == "export") || ((hn == "extern-c") || (hn == "export-c")))
        }
        105 => {
            (hn == "import")
        }
        108 => {
            (hn == "law")
        }
        98 => {
            (hn == "bidi-law")
        }
        118 => {
            (hn == "verify-theorem")
        }
        _ => {
            None
        }
    }
}

/// Transform a normal function-call list node, skipping head inspection and `xaf-finish-list-node` in standard mode.
// local
fn xaf_xform_call_default(nd: Val, items: Val, bound: Val, flags: Val) -> Val {
    if ((!(al_truthy(&(al_at(flags, 4))))) &&
        (!(al_eq(al_at(xaf_item_node(head(items)), 0), sym("list"))))) {
        let (chg, xs2) = xaf_xform_items(tail(items), bound, flags);
        if al_truthy(&(chg)) {
            (true, xaf_mk_list_node(cons(head(items), xs2), al_at(nd, 2)))
        } else {
            (None, nd)
        }
    } else {
        let (chg, xs2) = xaf_xform_items(items, bound, flags);
        xaf_finish_list_node(chg, xs2, al_at(nd, 2), nd, bound, flags)
    }
}

/// Recognize a `def` or `lambda` parameter-list node: a parenthesized list, `nil`, or a bare rest symbol.
// local
fn xaf_param_spec_node_p(nd: Val) -> Val {
    (if al_eq(al_at(nd, 0), sym("list")) { true } else { xaf_is_sym_node(nd) })
}

/// Extend `bmap` with all parameter names from a list, empty `nil`, or bare rest-symbol parameter spec.
// local
fn xaf_bind_param_spec(nd: Val, bmap: Val) -> Val {
    if al_eq(al_at(nd, 0), sym("list")) {
        xaf_bind_params_map(al_at(nd, 1), bmap)
    } else if al_truthy(&(xaf_is_sym_node(nd))) {
        let s = al_at(nd, 2);
        if (s == "nil") {
            bmap
        } else {
            map_put(bmap, s, true)
        }
    } else {
        bmap
    }
}

/// Transform a `def`/`def-`/`defun`/`defun-local` parameter types, return type, and body after binding tparams/params.
// local
fn xaf_xform_defun_form(nd: Val, items: Val, bound: Val, flags: Val) -> Val {
    let hdr_nd = xaf_item_node(head(tail(items)));
    let p_it = nth(2, items);
    let p_nd = xaf_item_node(p_it);
    let b1 = if (al_eq(al_at(hdr_nd, 0), sym("list")) &&
            pairp(al_at(hdr_nd, 1)) &&
            pairp(tail(al_at(hdr_nd, 1)))) {
        map_put(bound, "__xaf_fn_tparams__", xaf_bind_tparams_map(tail(al_at(hdr_nd, 1)), al_map_get_or(bound, "__xaf_fn_tparams__", HashMap::new())))
    } else {
        bound
    };
    let b2 = xaf_bind_param_spec(p_nd, b1);
    let (wchg, hdr_nd2) = xaf_t15_xform_where_hdr(hdr_nd, bound);
    let (pchg, p_nd2) = xaf_xform_typed_binders_node(p_nd, b1, flags);
    let (hdr, rest1) = xaf_skip_defun_header(tail(tail(tail(items))));
    let (hchg, hdr2) = xaf_xform_ret_hdr(hdr, b1, flags);
    let (ctrs, body) = xaf_skip_defun_contracts(rest1, None);
    let (bchg, body2) = xaf_xform_items(body, b2, flags);
    xaf_ret_list_if(
        if al_truthy(&(wchg)) {
            wchg
        } else {
            (if al_truthy(&(pchg)) { pchg } else { (if al_truthy(&(hchg)) { hchg } else { bchg }) })
        },
        cons(
            head(items),
            cons(
                if al_truthy(&(wchg)) {
                    xaf_item_with_node(head(tail(items)), hdr_nd2)
                } else {
                    head(tail(items))
                },
                cons(
                    (if al_truthy(&(pchg)) { xaf_item_with_node(p_it, p_nd2) } else { p_it }),
                    xaf_append(xaf_tag_t12_ret_hdr(hdr2, b1.get("__xaf_types__")), xaf_append(ctrs, body2))
                )
            )
        ),
        al_at(nd, 2),
        nd
    )
}

/// Transform a `(module name ...)` body with module-scoped macros, types, and optional fold context.
// local
fn xaf_xform_module_form(nd: Val, items: Val, bound: Val, flags: Val) -> Val {
    let modn = xaf_sym_low(xaf_item_node(head(tail(items))));
    let mmacs = xaf_collect_mod_macs(tail(tail(items)), None);
    let mtypes = bound.get("__xaf_mtypes__");
    let mb00 = xaf_add_mac_names(None, mmacs, bound);
    let mb0 = if ((!modn.is_none()) && (!mtypes.is_none()) && mtypes.contains_key(modn)) {
        map_put(mb00, "__xaf_types__", mtypes.get(modn))
    } else {
        mb00
    };
    if al_truthy(&(al_at(flags, 4))) {
        let mmods = bound.get("__xaf_mmods__");
        let mexports = bound.get("__xaf_mexports__");
        let ftd = bound.get("__xaf_file_topdefs__");
        let mfctx = xaf_build_fold_ctx_init(tail(tail(items)), true, ftd);
        let maconf = xaf_collect_alias_conflicts(tail(tail(items)), mmods, HashMap::new());
        let mb = map_put(mb0, "__xaf_fold_ctx__", mfctx);
        let (chg, b2) = xaf_xform_scope_items(tail(tail(items)), mb, flags, mmods, mexports, maconf, None, None);
        xaf_ret_list_if(chg, cons(head(items), cons(head(tail(items)), b2)), al_at(nd, 2), nd)
    } else {
        let (chg, b2) = xaf_xform_decl_items(tail(tail(items)), mb0, flags, None, None);
        xaf_ret_list_if(chg, cons(head(items), cons(head(tail(items)), b2)), al_at(nd, 2), nd)
    }
}

/// Transform a `(mv-let ...)` or `(bind ...)` form, formatting typed binders and extending bound for the body.
// local
fn xaf_xform_mvlet_form(nd: Val, items: Val, bound: Val, flags: Val) -> Val {
    let v_it = head(tail(items));
    let v_nd = xaf_item_node(v_it);
    let b2 = xaf_bind_params_map(al_at(v_nd, 1), bound);
    let (vchg, v_nd2) = xaf_xform_typed_binders_node(v_nd, bound, flags);
    let (chg1, p2) = xaf_xform_node(xaf_item_node(nth(2, items)), bound, flags);
    let (chg2, bd2) = xaf_xform_items(tail(tail(tail(items))), b2, flags);
    xaf_finish_list_node((if al_truthy(&(vchg)) { vchg } else { (if al_truthy(&(chg1)) { chg1 } else { chg2 }) }), cons(
        head(items),
        cons(
            (if al_truthy(&(vchg)) { xaf_item_with_node(v_it, v_nd2) } else { v_it }),
            cons((if al_truthy(&(chg1)) { xaf_item_with_node(nth(2, items), p2) } else { nth(2, items) }), bd2)
        )
    ), al_at(nd, 2), nd, bound, flags)
}

/// Dispatch lexical-scope-aware AST transformations across all Alien special forms and function calls.
pub fn xaf_xform_node_inner(nd: Val, bound: Val, flags: Val) -> Val {
    let k = al_at(nd, 0);
    if (!(al_eq(k, sym("list")))) {
        (None, nd)
    } else {
        let items = al_at(nd, 1);
        if items.is_none() {
            (None, nd)
        } else {
            let hn = xaf_sym_low(xaf_item_node(head(items)));
            if (hn.is_none() || (hn.len() == 0)) {
                xaf_xform_call_default(nd, items, bound, flags)
            } else {
                let c0 = al_at(hn, 0);
                if (al_truthy(&(xaf_skip_head_p(hn, c0))) ||
                    al_truthy(&(xaf_is_user_mac_p(hn, bound))) ||
                    (al_truthy(&(al_at(flags, 4))) &&
                        ((hn == "requires") ||
                            (hn == "ensures") ||
                            (hn == "decreases") ||
                            (hn == "invariant") ||
                            al_truthy(&(xaf_is_t1_active_head_p(hn, bound)))))) {
                    (None, nd)
                } else {
                    match c0 {
                        100 => {
                            if (al_truthy(&(xaf_defun_head_p(hn))) &&
                                (xaf_list_len(items) >= 4) &&
                                al_truthy(&(xaf_param_spec_node_p(xaf_item_node(nth(2, items)))))) {
                                xaf_xform_defun_form(nd, items, bound, flags)
                            } else if (hn == "defstruct") {
                                if al_truthy(&(xaf_decl_shadowed_p(hn, bound))) {
                                    (None, nd)
                                } else {
                                    xaf_xform_struct_form(nd, items, bound, flags)
                                }
                            } else if (hn == "data") {
                                if al_truthy(&(xaf_decl_shadowed_p(hn, bound))) {
                                    (None, nd)
                                } else {
                                    xaf_xform_data_form(nd, items, bound, flags)
                                }
                            } else {
                                xaf_xform_call_default(nd, items, bound, flags)
                            }
                        }
                        110 => {
                            if (hn == "newtype") {
                                if al_truthy(&(xaf_decl_shadowed_p(hn, bound))) {
                                    (None, nd)
                                } else {
                                    xaf_t21a_xform_newtype(nd, items, bound, flags)
                                }
                            } else {
                                xaf_xform_call_default(nd, items, bound, flags)
                            }
                        }
                        115 => {
                            if (hn == "struct") {
                                if al_truthy(&(xaf_decl_shadowed_p(hn, bound))) {
                                    (None, nd)
                                } else {
                                    xaf_xform_struct_form(nd, items, bound, flags)
                                }
                            } else {
                                xaf_xform_call_default(nd, items, bound, flags)
                            }
                        }
                        109 => {
                            if ((hn == "module") && (xaf_list_len(items) >= 3)) {
                                xaf_xform_module_form(nd, items, bound, flags)
                            } else if ((hn == "mv-let") &&
                                (xaf_list_len(items) >= 4) &&
                                al_eq(al_at(xaf_item_node(head(tail(items))), 0), sym("list"))) {
                                xaf_xform_mvlet_form(nd, items, bound, flags)
                            } else if ((hn == "match") && (xaf_list_len(items) >= 2)) {
                                let (chg1, s2) = xaf_xform_node(xaf_item_node(head(tail(items))), bound, flags);
                                let (chg2, c2) = xaf_xform_match_cls(tail(tail(items)), bound, flags, None, None);
                                xaf_finish_list_node((if al_truthy(&(chg1)) { chg1 } else { chg2 }), cons(head(items), cons(xaf_item_with_node(head(tail(items)), s2), c2)), al_at(nd, 2), nd, bound, flags)
                            } else {
                                xaf_xform_call_default(nd, items, bound, flags)
                            }
                        }
                        108 => {
                            if (((hn == "let") || (hn == "let*")) && (xaf_list_len(items) >= 3)) {
                                xaf_xform_let_form(nd, hn, bound, flags)
                            } else if ((hn == "lambda") &&
                                (xaf_list_len(items) >= 3) &&
                                al_truthy(&(xaf_param_spec_node_p(xaf_item_node(head(tail(items))))))) {
                                let p_it = head(tail(items));
                                let p_nd = xaf_item_node(p_it);
                                let b2 = xaf_bind_param_spec(p_nd, bound);
                                let (pchg, p_nd2) = xaf_xform_typed_binders_node(p_nd, bound, flags);
                                let (lhdr, lbody) = xaf_skip_lambda_header(tail(tail(items)));
                                let (hchg, lhdr2) = xaf_xform_ret_hdr(lhdr, bound, flags);
                                let (chg, bd2) = xaf_xform_items(lbody, b2, flags);
                                let any = (if al_truthy(&(pchg)) { pchg } else { (if al_truthy(&(hchg)) { hchg } else { chg }) });
                                xaf_finish_list_node(any, cons(
                                    head(items),
                                    cons(
                                        (if al_truthy(&(pchg)) { xaf_item_with_node(p_it, p_nd2) } else { p_it }),
                                        xaf_append(
                                            (if al_truthy(&(any)) { xaf_tag_t12_ret_hdr(lhdr2, bound.get("__xaf_types__")) } else { lhdr2 }),
                                            bd2
                                        )
                                    )
                                ), al_at(nd, 2), nd, bound, flags)
                            } else {
                                xaf_xform_call_default(nd, items, bound, flags)
                            }
                        }
                        112 => {
                            if (hn == "pack-dyn") {
                                xaf_t18b_xform_pack(nd, items, bound, flags)
                            } else if ((hn == "par-let") && (xaf_list_len(items) >= 3)) {
                                xaf_xform_let_form(nd, hn, bound, flags)
                            } else {
                                xaf_xform_call_default(nd, items, bound, flags)
                            }
                        }
                        98 => {
                            if ((hn == "bind") &&
                                (xaf_list_len(items) >= 4) &&
                                al_eq(al_at(xaf_item_node(head(tail(items))), 0), sym("list"))) {
                                xaf_xform_mvlet_form(nd, items, bound, flags)
                            } else {
                                xaf_xform_call_default(nd, items, bound, flags)
                            }
                        }
                        105 => {
                            if (hn == "if") {
                                xaf_xform_if_form(nd, bound, flags)
                            } else if ((hn == "if-some") || (hn == "if-match")) {
                                xaf_t18_xform_form(nd, hn, items, bound, flags)
                            } else if ((hn == "impl") && bound.get(hn).is_none() && (xaf_list_len(items) >= 2)) {
                                xaf_xform_trait_impl_form(nd, hn, items, bound, flags)
                            } else {
                                xaf_xform_call_default(nd, items, bound, flags)
                            }
                        }
                        119 => {
                            if ((hn == "when-some") || (hn == "when-match")) {
                                xaf_t18_xform_form(nd, hn, items, bound, flags)
                            } else {
                                xaf_xform_call_default(nd, items, bound, flags)
                            }
                        }
                        116 => {
                            if ((hn == "trait") && bound.get(hn).is_none() && (xaf_list_len(items) >= 2)) {
                                xaf_xform_trait_impl_form(nd, hn, items, bound, flags)
                            } else {
                                xaf_xform_call_default(nd, items, bound, flags)
                            }
                        }
                        99 => {
                            if (hn == "cond") {
                                let (chg, cls2) = xaf_xform_clauses(None, tail(items), bound, flags, None, None);
                                xaf_finish_list_node(chg, cons(head(items), cls2), al_at(nd, 2), nd, bound, flags)
                            } else if ((hn == "case") && (xaf_list_len(items) >= 2)) {
                                let (chg1, k2) = xaf_xform_node(xaf_item_node(head(tail(items))), bound, flags);
                                let (chg2, c2) = xaf_xform_clauses(true, tail(tail(items)), bound, flags, None, None);
                                xaf_finish_list_node((if al_truthy(&(chg1)) { chg1 } else { chg2 }), cons(head(items), cons(xaf_item_with_node(head(tail(items)), k2), c2)), al_at(nd, 2), nd, bound, flags)
                            } else {
                                xaf_xform_call_default(nd, items, bound, flags)
                            }
                        }
                        114 => {
                            if (hn == "recv-match") {
                                let (chg, c2) = xaf_xform_match_cls(tail(items), bound, flags, None, None);
                                xaf_finish_list_node(chg, cons(head(items), c2), al_at(nd, 2), nd, bound, flags)
                            } else {
                                xaf_xform_call_default(nd, items, bound, flags)
                            }
                        }
                        45 => {
                            if ((hn == "->>") && pairp(tail(items))) {
                                let (chg1, init2) = xaf_xform_node(xaf_item_node(head(tail(items))), bound, flags);
                                let (chg2, steps2) = xaf_xform_thread_steps(tail(tail(items)), bound, flags, None, None);
                                xaf_finish_list_node((if al_truthy(&(chg1)) { chg1 } else { chg2 }), cons(
                                    head(items),
                                    cons(
                                        if al_truthy(&(chg1)) {
                                            xaf_item_with_node(head(tail(items)), init2)
                                        } else {
                                            head(tail(items))
                                        },
                                        steps2
                                    )
                                ), al_at(nd, 2), nd, bound, flags)
                            } else {
                                xaf_xform_call_default(nd, items, bound, flags)
                            }
                        }
                        97 | 111 => {
                            if (al_truthy(&(al_at(flags, 3))) &&
                                ((hn == "and") || (hn == "or")) &&
                                (!bound.contains_key(hn)) &&
                                pairp(tail(items))) {
                                let (achg, a2) = xaf_xform_items(tail(items), bound, flags);
                                let (fchg, flat_a, ftrail) = xaf_flatten_andor_items(a2, hn, None, None, al_at(nd, 2), None);
                                xaf_finish_list_node((if al_truthy(&(achg)) { achg } else { fchg }), cons(head(items), flat_a), ftrail, nd, bound, flags)
                            } else {
                                xaf_xform_call_default(nd, items, bound, flags)
                            }
                        }
                        _ => {
                            xaf_xform_call_default(nd, items, bound, flags)
                        }
                    }
                }
            }
        }
    }
}

/// Splice nested same-operator `(and ...)` or `(or ...)` children while preserving comments and skipping 0-arg forms.
pub fn xaf_flatten_andor_items(items: Val, op: Val, acc: Val, acc_trail: Val, orig_trail: Val, chg: Val) -> Val {
    if items.is_none() {
        (chg, reverse(acc), xaf_append(acc_trail, orig_trail))
    } else {
        let it = head(items);
        let nd = xaf_item_node(it);
        if ((xaf_list_head_low(nd) == op) && pairp(tail(al_at(nd, 1)))) {
            let cargs = tail(al_at(nd, 1));
            let lead = xaf_append(xaf_strip_blank_triv(xaf_item_triv(it), None), xaf_item_extra_cmts(head(al_at(nd, 1))));
            let eol = xaf_item_eol(it);
            let cargs2 = if lead.is_none() {
                cargs
            } else {
                cons(xaf_prepend_triv_to_item(lead, head(cargs)), tail(cargs))
            };
            let ctrail0 = xaf_strip_blank_triv(al_at(nd, 2), None);
            let ctrail = (if (eol.len() > 0) { xaf_append(ctrail0, vec![cons(sym("cmt"), eol)]) } else { ctrail0 });
            let rem = tail(items);
            if (pairp(rem) && (!ctrail.is_none())) {
                xaf_flatten_andor_items(cons(xaf_prepend_triv_to_item(ctrail, head(rem)), tail(rem)), op, xaf_rev_append(cargs2, acc), acc_trail, orig_trail, true)
            } else {
                xaf_flatten_andor_items(rem, op, xaf_rev_append(cargs2, acc), xaf_append(acc_trail, ctrail), orig_trail, true)
            }
        } else {
            xaf_flatten_andor_items(tail(items), op, cons(it, acc), acc_trail, orig_trail, chg)
        }
    }
}

