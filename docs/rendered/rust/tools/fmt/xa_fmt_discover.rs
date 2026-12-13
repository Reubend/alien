// [Alien pure view (rust) | 120 fns, 0 structs | 2 effectful]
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
fn al_div(a: i64, b: i64) -> i64 { let q = a / b; if a % b != 0 && ((a < 0) != (b < 0)) { q - 1 } else { q } } // floored
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Lexicographically compare two strings byte-by-byte for deterministic candidate tie-breaking.
pub fn xaf_disc_str_cmp_loop(a: String, b: String, i: i64, na: i64, nb: i64) -> i64 {
    if ((i >= na) && (i >= nb)) {
        0
    } else if (i >= na) {
        -1
    } else if (i >= nb) {
        1
    } else {
        let ca = al_at(a, i);
        let cb = al_at(b, i);
        if (ca < cb) {
            -1
        } else if (ca > cb) {
            1
        } else {
            xaf_disc_str_cmp_loop(a, b, al_wrap((i + 1)), na, nb)
        }
    }
}

/// Compare two canonical template strings to guarantee deterministic MDL ranking order.
pub fn xaf_disc_str_cmp(a: String, b: String) -> i64 {
    xaf_disc_str_cmp_loop(a, b, 0, a.len(), b.len())
}

/// Check that a CLI argument consists solely of ASCII decimal digits.
pub fn xaf_disc_all_digits_p(s: String, i: i64, n: i64) -> bool {
    if (i >= n) {
        true
    } else {
        let c = al_at(s, i);
        if ((c >= 48) && (c <= 57)) {
            xaf_disc_all_digits_p(s, al_wrap((i + 1)), n)
        } else {
            None
        }
    }
}

/// Parse a bounded non-negative CLI integer (<= 9 digits, rejecting BigInt overflow).
pub fn xaf_disc_parse_nonneg_int(s: Val) -> Val {
    let n = s.len();
    if ((n > 0) && (n <= 9) && al_truthy(&(xaf_disc_all_digits_p(s, 0, n)))) {
        (true, (s as i64))
    } else {
        (None, 0)
    }
}

/// Verify that a `--discover-prefix` string contains only printable non-delimiter, non-slash ASCII bytes.
pub fn xaf_disc_valid_prefix_chars_p(s: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        true
    } else {
        let c = al_at(s, i);
        if ((c > 32) && (c < 127) && (!al_truthy(&(xaf_delim_p(c)))) && (!(c == 47))) {
            xaf_disc_valid_prefix_chars_p(s, al_wrap((i + 1)), n)
        } else {
            None
        }
    }
}

/// Validate `--discover-prefix` so generated macro names are legal, non-reserved, non-gensym identifiers.
pub fn xaf_disc_valid_prefix_p(pfx: Val) -> Val {
    let n = pfx.len();
    if ((n == 0) || (!(al_truthy(&(xaf_disc_valid_prefix_chars_p(pfx, 0, n)))))) {
        None
    } else {
        let sample = concat(pfx, "1");
        let low = string_downcase(sample);
        if (!al_truthy(&(xaf_atom_is_num_p(sample)))) {
            if al_truthy(&(xaf_valid_macro_binder_p(low))) {
                ((!al_truthy(&(xaf_t2_reserved_name_p(low)))) && (!al_truthy(&(xaf_is_gs_sym_p(low)))))
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Explicit-stack node counter that stops early once a subtree exceeds the size cap.
pub fn xaf_disc_node_count_loop(stk: Val, acc: Val, cap: Val) -> Val {
    if stk.is_none() {
        acc
    } else if (acc > cap) {
        acc
    } else {
        let nd = head(stk);
        let rem = tail(stk);
        let k = al_at(nd, 0);
        let acc1 = al_wrap((acc + 1));
        if al_eq(k, sym("atom")) {
            xaf_disc_node_count_loop(rem, acc1, cap)
        } else if al_eq(k, sym("quote")) {
            xaf_disc_node_count_loop(cons(xaf_item_node(al_at(nd, 2)), rem), acc1, cap)
        } else if (al_eq(k, sym("list")) || al_eq(k, sym("vec"))) {
            xaf_disc_node_count_loop(xaf_push_item_nodes(al_at(nd, 1), rem), acc1, cap)
        } else if al_eq(k, sym("dot")) {
            xaf_disc_node_count_loop(cons(xaf_item_node(al_at(nd, 2)), xaf_push_item_nodes(al_at(nd, 1), rem)), acc1, cap)
        } else {
            xaf_disc_node_count_loop(rem, acc1, cap)
        }
    }
}

/// Measure AST node count up to a cap to filter out tiny or oversized discovery sites quickly.
pub fn xaf_disc_node_count_capped(nd: Val, cap: Val) -> Val {
    xaf_disc_node_count_loop(vec![nd], 0, cap)
}

/// Strip source spans and trivia from a list of CST items.
pub fn xaf_disc_strip_spans_items(items: Val, acc: Val) -> Val {
    if items.is_none() {
        reverse(acc)
    } else {
        let nd2 = xaf_disc_strip_spans(xaf_item_node(head(items)));
        xaf_disc_strip_spans_items(tail(items), cons(xaf_mk_item(None, nd2, ""), acc))
    }
}

/// Remove original source spans and comments from a CST node to produce a clean synthetic template.
pub fn xaf_disc_strip_spans(nd: Val) -> Val {
    let k = al_at(nd, 0);
    if al_eq(k, sym("atom")) {
        vec![sym("atom"), al_at(nd, 1), al_at(nd, 2), -1, -1, -1, al_at(nd, 6)]
    } else if al_eq(k, sym("quote")) {
        vec![
            sym("quote"),
            al_at(nd, 1),
            xaf_mk_item(None, xaf_disc_strip_spans(xaf_item_node(al_at(nd, 2))), ""),
            -1,
            -1,
            -1
        ]
    } else if al_eq(k, sym("list")) {
        xaf_mk_list_node(xaf_disc_strip_spans_items(al_at(nd, 1), None), None)
    } else if al_eq(k, sym("vec")) {
        vec![sym("vec"), xaf_disc_strip_spans_items(al_at(nd, 1), None), None, -1, -1, -1]
    } else if al_eq(k, sym("dot")) {
        vec![
            sym("dot"),
            xaf_disc_strip_spans_items(al_at(nd, 1), None),
            xaf_mk_item(None, xaf_disc_strip_spans(xaf_item_node(al_at(nd, 2))), ""),
            None,
            -1,
            -1,
            -1
        ]
    } else {
        nd
    }
}

/// Render list items into a canonical single-spaced string for template deduplication.
pub fn xaf_disc_canon_items(items: Val, acc: Val) -> Val {
    if items.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let s = xaf_disc_canon_str(xaf_item_node(head(items)));
        let acc2 = (if acc.is_none() { vec![s] } else { cons(s, cons(" ", acc)) });
        xaf_disc_canon_items(tail(items), acc2)
    }
}

/// Serialize a normalized AST/template into a canonical string key for dedup and tie-breaking.
pub fn xaf_disc_canon_str(nd: Val) -> Val {
    let k = al_at(nd, 0);
    if al_eq(k, sym("atom")) {
        al_at(nd, 1)
    } else if al_eq(k, sym("quote")) {
        concat(al_at(nd, 1), xaf_disc_canon_str(xaf_item_node(al_at(nd, 2))))
    } else if al_eq(k, sym("list")) {
        concat("(", xaf_disc_canon_items(al_at(nd, 1), None), ")")
    } else if al_eq(k, sym("vec")) {
        concat("#(", xaf_disc_canon_items(al_at(nd, 1), None), ")")
    } else if al_eq(k, sym("dot")) {
        concat("(", xaf_disc_canon_items(al_at(nd, 1), None), " . ", xaf_disc_canon_str(xaf_item_node(al_at(nd, 2))), ")")
    } else {
        ""
    }
}

/// Remove a shadowed symbol from an alpha-renaming map if present.
pub fn xaf_disc_del_if_has(m: Val, k: Val) -> Val {
    if ((!k.is_none()) && m.contains_key(k)) {
        map_del(m, k)
    } else {
        m
    }
}

/// Check whether a local binder node can be safely alpha-renamed to a fresh `vN#` auto-gensym.
pub fn xaf_disc_fresh_binder_p(nd: Val, used: Val) -> Val {
    if al_truthy(&(xaf_is_sym_node(nd))) {
        if al_truthy(&(xaf_valid_macro_binder_p(al_at(nd, 2)))) {
            (
                (!(al_truthy(&(xaf_is_core_sym_p(al_at(nd, 2)))))) &&
                ((!al_truthy(&(xaf_is_gs_node_p(nd)))) && (!(used.contains_key(al_at(nd, 2)))))
            )
        } else {
            None
        }
    } else {
        None
    }
}

/// Alpha-normalize `lambda`/`bind` parameter lists (renaming binders when scoped discovery is active).
pub fn xaf_disc_alpha_params(pitems: Val, rmap: Val, used: Val, gcnt: Val, acc: Val) -> Val {
    if pitems.is_none() {
        (xaf_mk_list_node(reverse(acc), None), rmap, used, gcnt)
    } else {
        let pn = xaf_item_node(head(pitems));
        let nm = xaf_param_lhs_sym(pn);
        if (rmap.contains_key(sym("scoped-binders")) && al_truthy(&(xaf_disc_fresh_binder_p(pn, used)))) {
            let gs = concat("v", gcnt.to_string(), "#");
            xaf_disc_alpha_params(tail(pitems), map_put(rmap, nm, gs), map_put(used, nm, true), al_wrap((gcnt + 1)), cons(xaf_mk_sym_item(gs), acc))
        } else {
            xaf_disc_alpha_params(tail(pitems), xaf_disc_del_if_has(rmap, nm), used, gcnt, cons(xaf_mk_item(None, xaf_disc_strip_spans(pn), ""), acc))
        }
    }
}

/// Drop pattern-bound symbols across a list of sub-patterns from the alpha-renaming map.
pub fn xaf_disc_del_pat_vars_items(items: Val, rmap: Val) -> Val {
    if items.is_none() {
        rmap
    } else {
        xaf_disc_del_pat_vars_items(tail(items), xaf_disc_del_pat_vars(xaf_item_node(head(items)), rmap))
    }
}

/// Remove `match` pattern binders from the alpha-renaming map so inner references stay unrenamed.
pub fn xaf_disc_del_pat_vars(pat_nd: Val, rmap: Val) -> Val {
    let k = al_at(pat_nd, 0);
    if al_eq(k, sym("atom")) {
        if al_truthy(&(xaf_is_sym_node(pat_nd))) {
            let low = al_at(pat_nd, 2);
            if ((low == "_") || (low == "nil") || ((low.len() > 0) && (al_at(low, 0) == 58))) {
                rmap
            } else {
                xaf_disc_del_if_has(rmap, low)
            }
        } else {
            rmap
        }
    } else if al_eq(k, sym("quote")) {
        rmap
    } else if al_eq(k, sym("vec")) {
        xaf_disc_del_pat_vars_items(al_at(pat_nd, 1), rmap)
    } else if al_eq(k, sym("dot")) {
        xaf_disc_del_pat_vars(xaf_item_node(al_at(pat_nd, 2)), xaf_disc_del_pat_vars_items(al_at(pat_nd, 1), rmap))
    } else if al_eq(k, sym("list")) {
        let items = al_at(pat_nd, 1);
        if items.is_none() {
            rmap
        } else {
            let hn = xaf_sym_low(xaf_item_node(head(items)));
            if (hn == "quote") {
                rmap
            } else if ((hn == ":") && pairp(tail(items))) {
                xaf_disc_del_pat_vars(xaf_item_node(head(tail(items))), rmap)
            } else if (hn == "record") {
                xaf_t18_del_rec_pat_vars(tail(items), rmap)
            } else {
                xaf_disc_del_pat_vars_items(tail(items), rmap)
            }
        }
    } else {
        rmap
    }
}

/// Alpha-rename fresh `let`/`let*` binders to canonical `v0#`, `v1#`, ... auto-gensyms.
pub fn xaf_disc_alpha_let_bnds(bitems: Val, outer_rmap: Val, cur_rmap: Val, used_orig: Val, gcnt: Val, seq_p: Val, acc: Val) -> Val {
    if bitems.is_none() {
        (reverse(acc), cur_rmap, used_orig, gcnt)
    } else {
        let bi = head(bitems);
        let bnd = xaf_item_node(bi);
        if (al_eq(al_at(bnd, 0), sym("list")) && (xaf_list_len(al_at(bnd, 1)) == 2)) {
            let lhs = xaf_item_node(head(al_at(bnd, 1)));
            let rhs = xaf_item_node(head(tail(al_at(bnd, 1))));
            let eval_rmap = (if al_truthy(&(seq_p)) { cur_rmap } else { outer_rmap });
            let (rhs2, u1, g1) = xaf_disc_alpha_node(rhs, eval_rmap, used_orig, gcnt);
            if al_truthy(&(xaf_disc_fresh_binder_p(lhs, u1))) {
                let sym_2 = al_at(lhs, 2);
                let gs = concat("v", g1.to_string(), "#");
                let lhs2 = vec![sym("atom"), gs, gs, -1, -1, -1, true];
                let nbnd = xaf_mk_list_node(vec![xaf_mk_item(None, lhs2, ""), xaf_mk_item(None, rhs2, "")], None);
                xaf_disc_alpha_let_bnds(tail(bitems), outer_rmap, map_put(cur_rmap, sym_2, gs), map_put(u1, sym_2, true), al_wrap((g1 + 1)), seq_p, cons(xaf_mk_item(None, nbnd, ""), acc))
            } else {
                let nm = xaf_bnd_lhs_sym(bnd);
                let lhs2 = xaf_disc_strip_spans(lhs);
                let nbnd = xaf_mk_list_node(vec![xaf_mk_item(None, lhs2, ""), xaf_mk_item(None, rhs2, "")], None);
                xaf_disc_alpha_let_bnds(tail(bitems), outer_rmap, xaf_disc_del_if_has(cur_rmap, nm), u1, g1, seq_p, cons(xaf_mk_item(None, nbnd, ""), acc))
            }
        } else {
            xaf_disc_alpha_let_bnds(tail(bitems), outer_rmap, cur_rmap, used_orig, gcnt, seq_p, cons(xaf_mk_item(None, xaf_disc_strip_spans(bnd), ""), acc))
        }
    }
}

/// Alpha-normalize every item in a list, threading the fresh-gensym counter.
pub fn xaf_disc_alpha_items(items: Val, rmap: Val, used_orig: Val, gcnt: Val, acc: Val) -> Val {
    if items.is_none() {
        (reverse(acc), used_orig, gcnt)
    } else {
        let (nd2, u1, g1) = xaf_disc_alpha_node(xaf_item_node(head(items)), rmap, used_orig, gcnt);
        xaf_disc_alpha_items(tail(items), rmap, u1, g1, cons(xaf_mk_item(None, nd2, ""), acc))
    }
}

/// Alpha-normalize `case` clause bodies while preserving literal datum keys verbatim.
pub fn xaf_disc_alpha_case_cls(cls: Val, rmap: Val, used_orig: Val, gcnt: Val, acc: Val) -> Val {
    if cls.is_none() {
        (reverse(acc), used_orig, gcnt)
    } else {
        let cnd = xaf_item_node(head(cls));
        if (al_eq(al_at(cnd, 0), sym("list")) && pairp(al_at(cnd, 1))) {
            let k2 = xaf_disc_strip_spans(xaf_item_node(head(al_at(cnd, 1))));
            let (b2, u1, g1) = xaf_disc_alpha_items(tail(al_at(cnd, 1)), rmap, used_orig, gcnt, None);
            let nc = xaf_mk_list_node(cons(xaf_mk_item(None, k2, ""), b2), None);
            xaf_disc_alpha_case_cls(tail(cls), rmap, u1, g1, cons(xaf_mk_item(None, nc, ""), acc))
        } else {
            xaf_disc_alpha_case_cls(tail(cls), rmap, used_orig, gcnt, cons(xaf_mk_item(None, xaf_disc_strip_spans(cnd), ""), acc))
        }
    }
}

/// Alpha-normalize `match`/`recv-match` clause guards and bodies while respecting pattern shadowing.
pub fn xaf_disc_alpha_match_cls(cls: Val, rmap: Val, used_orig: Val, gcnt: Val, acc: Val) -> Val {
    if cls.is_none() {
        (reverse(acc), used_orig, gcnt)
    } else {
        let cnd = xaf_item_node(head(cls));
        if (al_eq(al_at(cnd, 0), sym("list")) && pairp(al_at(cnd, 1)) && pairp(tail(al_at(cnd, 1)))) {
            let pat = xaf_item_node(head(al_at(cnd, 1)));
            let rmap2 = xaf_disc_del_pat_vars(pat, rmap);
            let rest = tail(al_at(cnd, 1));
            let (pat2, u0, gc0) = xaf_t18_disc_alpha_pat(pat, rmap, used_orig, gcnt);
            if ((xaf_sym_low(xaf_item_node(head(rest))) == ":when") &&
                pairp(tail(rest)) &&
                pairp(tail(tail(rest)))) {
                let (g2, u1, gc1) = xaf_disc_alpha_node(xaf_item_node(head(tail(rest))), rmap2, u0, gc0);
                let (bd2, u2, gc2) = xaf_disc_alpha_items(tail(tail(rest)), rmap2, u1, gc1, None);
                let nc = xaf_mk_list_node(
                    cons(
                        xaf_mk_item(None, pat2, ""),
                        cons(xaf_mk_sym_item(":when"), cons(xaf_mk_item(None, g2, ""), bd2))
                    ),
                    None
                );
                xaf_disc_alpha_match_cls(tail(cls), rmap, u2, gc2, cons(xaf_mk_item(None, nc, ""), acc))
            } else {
                let (bd2, u1, gc1) = xaf_disc_alpha_items(rest, rmap2, u0, gc0, None);
                let nc = xaf_mk_list_node(cons(xaf_mk_item(None, pat2, ""), bd2), None);
                xaf_disc_alpha_match_cls(tail(cls), rmap, u1, gc1, cons(xaf_mk_item(None, nc, ""), acc))
            }
        } else {
            xaf_disc_alpha_match_cls(tail(cls), rmap, used_orig, gcnt, cons(xaf_mk_item(None, xaf_disc_strip_spans(cnd), ""), acc))
        }
    }
}

/// Normalize local binders to canonical `vN#` names so structurally identical expressions cluster together.
pub fn xaf_disc_alpha_node(nd: Val, rmap: Val, used_orig: Val, gcnt: Val) -> Val {
    let k = al_at(nd, 0);
    if al_eq(k, sym("atom")) {
        if (al_truthy(&(xaf_is_sym_node(nd))) && rmap.contains_key(al_at(nd, 2))) {
            let gs = rmap.get(al_at(nd, 2));
            (vec![sym("atom"), gs, gs, -1, -1, -1, true], used_orig, gcnt)
        } else {
            (vec![sym("atom"), al_at(nd, 1), al_at(nd, 2), -1, -1, -1, al_at(nd, 6)], used_orig, gcnt)
        }
    } else if al_eq(k, sym("quote")) {
        (xaf_disc_strip_spans(nd), used_orig, gcnt)
    } else if al_eq(k, sym("list")) {
        let items = al_at(nd, 1);
        if items.is_none() {
            (xaf_mk_list_node(None, None), used_orig, gcnt)
        } else {
            let hn = xaf_sym_low(xaf_item_node(head(items)));
            if (hn == "quote") {
                (xaf_disc_strip_spans(nd), used_orig, gcnt)
            } else if (((hn == "let") || (hn == "let*") || (hn == "par-let")) &&
                (xaf_list_len(items) >= 3) &&
                al_eq(al_at(xaf_item_node(head(tail(items))), 0), sym("list"))) {
                let (b2, r2, u1, g1) = xaf_disc_alpha_let_bnds(al_at(xaf_item_node(head(tail(items))), 1), rmap, rmap, used_orig, gcnt, (hn == "let*"), None);
                let (bd2, u2, g2) = xaf_disc_alpha_items(tail(tail(items)), r2, u1, g1, None);
                (xaf_mk_list_node(
                    cons(
                        xaf_mk_item(None, xaf_disc_strip_spans(xaf_item_node(head(items))), ""),
                        cons(xaf_mk_item(None, xaf_mk_list_node(b2, None), ""), bd2)
                    ),
                    None
                ), u2, g2)
            } else if ((hn == "lambda") &&
                (xaf_list_len(items) >= 3) &&
                al_eq(al_at(xaf_item_node(head(tail(items))), 0), sym("list"))) {
                let (ps2, rmap2, u1, g1) = xaf_disc_alpha_params(al_at(xaf_item_node(head(tail(items))), 1), rmap, used_orig, gcnt, None);
                let (lhdr, lbody) = xaf_skip_lambda_header(tail(tail(items)));
                let lhdr2 = xaf_disc_strip_spans_items(lhdr, None);
                let (bd2, u2, g2) = xaf_disc_alpha_items(lbody, rmap2, u1, g1, None);
                (xaf_mk_list_node(
                    cons(
                        xaf_mk_item(None, xaf_disc_strip_spans(xaf_item_node(head(items))), ""),
                        cons(xaf_mk_item(None, ps2, ""), xaf_append(lhdr2, bd2))
                    ),
                    None
                ), u2, g2)
            } else if (((hn == "mv-let") || (hn == "bind")) &&
                (xaf_list_len(items) >= 4) &&
                al_eq(al_at(xaf_item_node(head(tail(items))), 0), sym("list"))) {
                let (p2, u1, g1) = xaf_disc_alpha_node(xaf_item_node(nth(2, items)), rmap, used_orig, gcnt);
                let (vs2, rmap2, u2, g2) = xaf_disc_alpha_params(al_at(xaf_item_node(head(tail(items))), 1), rmap, u1, g1, None);
                let (bd2, u3, g3) = xaf_disc_alpha_items(tail(tail(tail(items))), rmap2, u2, g2, None);
                (xaf_mk_list_node(
                    cons(
                        xaf_mk_item(None, xaf_disc_strip_spans(xaf_item_node(head(items))), ""),
                        cons(xaf_mk_item(None, vs2, ""), cons(xaf_mk_item(None, p2, ""), bd2))
                    ),
                    None
                ), u3, g3)
            } else if ((hn == "case") && (xaf_list_len(items) >= 2)) {
                let (k2, u1, g1) = xaf_disc_alpha_node(xaf_item_node(head(tail(items))), rmap, used_orig, gcnt);
                let (c2, u2, g2) = xaf_disc_alpha_case_cls(tail(tail(items)), rmap, u1, g1, None);
                (xaf_mk_list_node(
                    cons(
                        xaf_mk_item(None, xaf_disc_strip_spans(xaf_item_node(head(items))), ""),
                        cons(xaf_mk_item(None, k2, ""), c2)
                    ),
                    None
                ), u2, g2)
            } else if ((hn == "match") && (xaf_list_len(items) >= 2)) {
                let (s2, u1, g1) = xaf_disc_alpha_node(xaf_item_node(head(tail(items))), rmap, used_orig, gcnt);
                let (c2, u2, g2) = xaf_disc_alpha_match_cls(tail(tail(items)), rmap, u1, g1, None);
                (xaf_mk_list_node(
                    cons(
                        xaf_mk_item(None, xaf_disc_strip_spans(xaf_item_node(head(items))), ""),
                        cons(xaf_mk_item(None, s2, ""), c2)
                    ),
                    None
                ), u2, g2)
            } else if (hn == "recv-match") {
                let (c2, u1, g1) = xaf_disc_alpha_match_cls(tail(items), rmap, used_orig, gcnt, None);
                (xaf_mk_list_node(
                    cons(xaf_mk_item(None, xaf_disc_strip_spans(xaf_item_node(head(items))), ""), c2),
                    None
                ), u1, g1)
            } else if ((hn == "if-some") || (hn == "when-some") || (hn == "if-match") || (hn == "when-match")) {
                xaf_t18_disc_alpha_form(hn, items, rmap, used_orig, gcnt)
            } else {
                let (xs2, u1, g1) = xaf_disc_alpha_items(items, rmap, used_orig, gcnt, None);
                (xaf_mk_list_node(xs2, None), u1, g1)
            }
        }
    } else {
        (xaf_disc_strip_spans(nd), used_orig, gcnt)
    }
}

/// Entry point for alpha-normalizing a candidate site (optionally renaming lambda/bind parameters in scoped mode).
pub fn xaf_disc_alpha_norm(nd: Val, scoped_p: Val) -> Val {
    let (nd2, u, g) = xaf_disc_alpha_node(nd, if al_truthy(&(scoped_p)) {
    map_put(HashMap::new(), sym("scoped-binders"), true)
} else {
    HashMap::new()
}, HashMap::new(), 0);
    nd2
}

/// Push reversed items as `'enter` frames onto the discovery DFS stack in source order.
pub fn xaf_disc_push_rev_frames(ritems: Val, bound: Val, fctx: Val, stk: Val) -> Val {
    if ritems.is_none() {
        stk
    } else {
        xaf_disc_push_rev_frames(tail(ritems), bound, fctx, cons(vec![sym("enter"), xaf_item_node(head(ritems)), bound, fctx], stk))
    }
}

/// Schedule a list of expression items for left-to-right preorder DFS site extraction.
pub fn xaf_disc_push_items(items: Val, bound: Val, fctx: Val, stk: Val) -> Val {
    xaf_disc_push_rev_frames(reverse(items), bound, fctx, stk)
}

/// Collect `(rhs . eval-bound)` pairs and the body scope for `let`/`let*`/`par-let` during site extraction.
pub fn xaf_disc_prep_let_bnds(bitems: Val, eval_bound: Val, cur_bound: Val, seq_p: Val, acc: Val) -> Val {
    if bitems.is_none() {
        (reverse(acc), cur_bound)
    } else {
        let bnd = xaf_item_node(head(bitems));
        if (al_eq(al_at(bnd, 0), sym("list")) && (xaf_list_len(al_at(bnd, 1)) == 2)) {
            let lhs_it = head(al_at(bnd, 1));
            let rhs_nd = xaf_item_node(head(tail(al_at(bnd, 1))));
            let nm = xaf_bnd_lhs_sym(bnd);
            let tag = if al_truthy(&(xaf_lhs_is_uniq_p(xaf_item_node(lhs_it), cur_bound))) {
                sym("uniq")
            } else {
                true
            };
            let eb = (if al_truthy(&(seq_p)) { cur_bound } else { eval_bound });
            let nb = (if nm.is_none() { cur_bound } else { map_put(cur_bound, nm, tag) });
            xaf_disc_prep_let_bnds(tail(bitems), eval_bound, nb, seq_p, cons(cons(rhs_nd, eb), acc))
        } else {
            xaf_disc_prep_let_bnds(tail(bitems), eval_bound, cur_bound, seq_p, acc)
        }
    }
}

/// Push reversed `(node . bound)` pairs onto the discovery DFS stack.
pub fn xaf_disc_push_pairs_rev(rpairs: Val, fctx: Val, stk: Val) -> Val {
    if rpairs.is_none() {
        stk
    } else {
        let p = head(rpairs);
        xaf_disc_push_pairs_rev(tail(rpairs), fctx, cons(vec![sym("enter"), head(p), tail(p), fctx], stk))
    }
}

/// Schedule `case` clause body expressions onto the discovery DFS stack.
pub fn xaf_disc_push_case_cls(rcls: Val, bound: Val, fctx: Val, stk: Val) -> Val {
    if rcls.is_none() {
        stk
    } else {
        let cnd = xaf_item_node(head(rcls));
        if (al_eq(al_at(cnd, 0), sym("list")) && pairp(al_at(cnd, 1))) {
            xaf_disc_push_case_cls(tail(rcls), bound, fctx, xaf_disc_push_items(tail(al_at(cnd, 1)), bound, fctx, stk))
        } else {
            xaf_disc_push_case_cls(tail(rcls), bound, fctx, stk)
        }
    }
}

/// Schedule `match`/`recv-match` clause guards and bodies with pattern variables bound.
pub fn xaf_disc_push_match_cls(rcls: Val, bound: Val, fctx: Val, stk: Val) -> Val {
    if rcls.is_none() {
        stk
    } else {
        let cnd = xaf_item_node(head(rcls));
        if (al_eq(al_at(cnd, 0), sym("list")) && pairp(al_at(cnd, 1)) && pairp(tail(al_at(cnd, 1)))) {
            let pat_nd = xaf_item_node(head(al_at(cnd, 1)));
            let b1 = xaf_bind_pat_specials(pat_nd, bound);
            let b2 = xaf_bind_pat_vars(pat_nd, b1);
            let dflts = reverse(xaf_t18_pat_dflt_items(pat_nd, None));
            let rest = tail(al_at(cnd, 1));
            if ((xaf_sym_low(xaf_item_node(head(rest))) == ":when") &&
                pairp(tail(rest)) &&
                pairp(tail(tail(rest)))) {
                let __th_1 = stk;
                let __th_2 = xaf_disc_push_items(tail(tail(rest)), b2, fctx, __th_1);
                let __th_3 = cons(vec![sym("enter"), xaf_item_node(head(tail(rest))), b2, fctx], __th_2);
                let __th_4 = xaf_disc_push_items(dflts, bound, fctx, __th_3);
                xaf_disc_push_match_cls(tail(rcls), bound, fctx, __th_4)
            } else {
                xaf_disc_push_match_cls(tail(rcls), bound, fctx, xaf_disc_push_items(dflts, bound, fctx, xaf_disc_push_items(rest, b2, fctx, stk)))
            }
        } else {
            xaf_disc_push_match_cls(tail(rcls), bound, fctx, stk)
        }
    }
}

/// Schedule all test and body expressions of `cond` clauses onto the discovery DFS stack.
pub fn xaf_disc_push_cond_cls(rcls: Val, bound: Val, fctx: Val, stk: Val) -> Val {
    if rcls.is_none() {
        stk
    } else {
        let cnd = xaf_item_node(head(rcls));
        if al_eq(al_at(cnd, 0), sym("list")) {
            xaf_disc_push_cond_cls(tail(rcls), bound, fctx, xaf_disc_push_items(al_at(cnd, 1), bound, fctx, stk))
        } else {
            xaf_disc_push_cond_cls(tail(rcls), bound, fctx, stk)
        }
    }
}

/// ->> steps: the expander never macro-expands a symbol step head, so never record
/// the step node itself as a fold site; only its argument subtrees.
pub fn xaf_disc_push_thread_steps(rsteps: Val, bound: Val, fctx: Val, stk: Val) -> Val {
    if rsteps.is_none() {
        stk
    } else {
        let snd = xaf_item_node(head(rsteps));
        if (al_eq(al_at(snd, 0), sym("list")) &&
            pairp(al_at(snd, 1)) &&
            al_truthy(&(xaf_is_sym_node(xaf_item_node(head(al_at(snd, 1))))))) {
            xaf_disc_push_thread_steps(tail(rsteps), bound, fctx, xaf_disc_push_items(tail(al_at(snd, 1)), bound, fctx, stk))
        } else if al_eq(al_at(snd, 0), sym("list")) {
            xaf_disc_push_thread_steps(tail(rsteps), bound, fctx, cons(vec![sym("enter"), snd, bound, fctx], stk))
        } else {
            xaf_disc_push_thread_steps(tail(rsteps), bound, fctx, stk)
        }
    }
}

/// Skip non-expression forms, quotes, contracts, defs, trait/impl declarations, and user/Tier-1 macros during discovery site extraction.
pub fn xaf_disc_skip_form_p(hn: Val, bound: Val) -> Val {
    if (hn == "quote") {
        true
    } else {
        if (hn == "quasiquote") {
            true
        } else {
            if (hn == "unquote") {
                true
            } else {
                if (hn == "unquote-splicing") {
                    true
                } else {
                    if (hn == "defmacro") {
                        true
                    } else {
                        if (hn == "__xa_vec_lit") {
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
                                        if (hn == "export") {
                                            true
                                        } else {
                                            if (hn == "import") {
                                                true
                                            } else {
                                                if (hn == "extern-c") {
                                                    true
                                                } else {
                                                    if (hn == "export-c") {
                                                        true
                                                    } else {
                                                        if (hn == "law") {
                                                            true
                                                        } else {
                                                            if (hn == "bidi-law") {
                                                                true
                                                            } else {
                                                                if (hn == "verify-theorem") {
                                                                    true
                                                                } else {
                                                                    if (hn == "requires") {
                                                                        true
                                                                    } else {
                                                                        if (hn == "ensures") {
                                                                            true
                                                                        } else {
                                                                            if (hn == "decreases") {
                                                                                true
                                                                            } else {
                                                                                if (hn == "invariant") {
                                                                                    true
                                                                                } else {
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
                                                                                                    al_or(
                                                                                                        (if al_truthy(&(xaf_trait_impl_head_p(hn))) { bound.get(hn).is_none() } else { None }),
                                                                                                        || al_or(xaf_is_user_mac_p(hn, bound), || xaf_is_t1_active_head_p(hn, bound))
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
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

/// Explicit-stack DFS over expressions inside a file.
/// Records raw sites #(file-idx in-id nd bound fctx fn-has-cmts file-has-int) in sites-rev and out-id in out-map[in-id].
pub fn xaf_disc_walk_loop(stk: Val, file_idx: Val, fn_has_cmts: Val, file_has_int: Val, seq: Val, sites_rev: Val, out_map: Val) -> Val {
    if stk.is_none() {
        (seq, sites_rev, out_map)
    } else {
        let fr = head(stk);
        let rem = tail(stk);
        let tag = al_at(fr, 0);
        if al_eq(tag, sym("exit")) {
            xaf_disc_walk_loop(rem, file_idx, fn_has_cmts, file_has_int, seq, sites_rev, map_put(out_map, al_at(fr, 1), seq))
        } else {
            let nd = al_at(fr, 1);
            let bound = al_at(fr, 2);
            let fctx = al_at(fr, 3);
            let k = al_at(nd, 0);
            if (!(al_eq(k, sym("list")))) {
                xaf_disc_walk_loop(rem, file_idx, fn_has_cmts, file_has_int, seq, sites_rev, out_map)
            } else {
                let items = al_at(nd, 1);
                if items.is_none() {
                    xaf_disc_walk_loop(rem, file_idx, fn_has_cmts, file_has_int, seq, sites_rev, out_map)
                } else {
                    let hd = xaf_item_node(head(items));
                    let hn = xaf_sym_low(hd);
                    if al_truthy(&(xaf_disc_skip_form_p(hn, bound))) {
                        xaf_disc_walk_loop(rem, file_idx, fn_has_cmts, file_has_int, seq, sites_rev, out_map)
                    } else {
                        let in_id = al_wrap((seq + 1));
                        let rec_ok = ((!hn.is_none()) && (!al_truthy(&(xaf_t2_bad_tmpl_head_p(hd)))));
                        let sites2 = if al_truthy(&(rec_ok)) {
                            cons(vec![file_idx, in_id, nd, bound, fctx, fn_has_cmts, file_has_int], sites_rev)
                        } else {
                            sites_rev
                        };
                        let rem1 = cons(vec![sym("exit"), in_id], rem);
                        let stk2 = (if (((hn == "let") || (hn == "let*") || (hn == "par-let")) &&
                            (xaf_list_len(items) >= 3) &&
                            al_eq(al_at(xaf_item_node(head(tail(items))), 0), sym("list"))) { {
                            let (rhs_pairs, nb) = xaf_disc_prep_let_bnds(al_at(xaf_item_node(head(tail(items))), 1), bound, bound, (hn == "let*"), None);
                            let s1 = xaf_disc_push_items(tail(tail(items)), nb, fctx, rem1);
                            xaf_disc_push_pairs_rev(reverse(rhs_pairs), fctx, s1)
                        } } else { (if (((hn == "mv-let") || (hn == "bind")) &&
                            (xaf_list_len(items) >= 4) &&
                            al_eq(al_at(xaf_item_node(head(tail(items))), 0), sym("list"))) { {
                            let b2 = xaf_bind_params_map(al_at(xaf_item_node(head(tail(items))), 1), bound);
                            let s1 = xaf_disc_push_items(tail(tail(tail(items))), b2, fctx, rem1);
                            cons(vec![sym("enter"), xaf_item_node(nth(2, items)), bound, fctx], s1)
                        } } else { (if ((hn == "lambda") &&
                            (xaf_list_len(items) >= 3) &&
                            al_truthy(&(xaf_param_spec_node_p(xaf_item_node(head(tail(items))))))) { {
                            let b2 = xaf_bind_param_spec(xaf_item_node(head(tail(items))), bound);
                            let (_lhdr, lbody) = xaf_skip_lambda_header(tail(tail(items)));
                            xaf_disc_push_items(lbody, b2, fctx, rem1)
                        } } else { (if ((hn == "case") && (xaf_list_len(items) >= 2)) { {
                            let s1 = xaf_disc_push_case_cls(reverse(tail(tail(items))), bound, fctx, rem1);
                            cons(vec![sym("enter"), xaf_item_node(head(tail(items))), bound, fctx], s1)
                        } } else { (if ((hn == "match") && (xaf_list_len(items) >= 2)) { {
                            let s1 = xaf_disc_push_match_cls(reverse(tail(tail(items))), bound, fctx, rem1);
                            cons(vec![sym("enter"), xaf_item_node(head(tail(items))), bound, fctx], s1)
                        } } else { (if (hn == "recv-match") { xaf_disc_push_match_cls(reverse(tail(items)), bound, fctx, rem1) } else { (if ((hn == "if-some") || (hn == "when-some") || (hn == "if-match") || (hn == "when-match")) { xaf_t18_disc_push_form(hn, items, bound, fctx, rem1) } else { (if (hn == "cond") { xaf_disc_push_cond_cls(reverse(tail(items)), bound, fctx, rem1) } else { (if ((hn == "->>") && pairp(tail(items))) { {
                            let s1 = xaf_disc_push_thread_steps(reverse(tail(tail(items))), bound, fctx, rem1);
                            cons(vec![sym("enter"), xaf_item_node(head(tail(items))), bound, fctx], s1)
                        } } else { xaf_disc_push_items((if hn.is_none() { items } else { tail(items) }), bound, fctx, rem1) }) }) }) }) }) }) }) }) });
                        xaf_disc_walk_loop(stk2, file_idx, fn_has_cmts, file_has_int, in_id, sites2, out_map)
                    }
                }
            }
        }
    }
}

/// Attach each site's DFS exit timestamp (`out-id`) for O(1) non-overlapping match skipping.
pub fn xaf_disc_finalize_sites(raw_sites: Val, out_map: Val, acc: Val) -> Val {
    if raw_sites.is_none() {
        acc
    } else {
        let s = head(raw_sites);
        let in_id = al_at(s, 1);
        let out_id = out_map.get(in_id);
        xaf_disc_finalize_sites(tail(raw_sites), out_map, cons(
            vec![
                al_at(s, 0),
                in_id,
                (if out_id.is_none() { in_id } else { out_id }),
                al_at(s, 2),
                al_at(s, 3),
                al_at(s, 4),
                al_at(s, 5),
                al_at(s, 6),
                0
            ],
            acc
        ))
    }
}

/// Collect every symbol occurring anywhere in a file so generated macro names never collide.
pub fn xaf_disc_collect_syms_loop(stk: Val, used: Val) -> Val {
    if stk.is_none() {
        used
    } else {
        let nd = head(stk);
        let rem = tail(stk);
        let k = al_at(nd, 0);
        if al_eq(k, sym("atom")) {
            if al_truthy(&(xaf_is_sym_node(nd))) {
                xaf_disc_collect_syms_loop(rem, map_put(used, al_at(nd, 2), true))
            } else {
                xaf_disc_collect_syms_loop(rem, used)
            }
        } else if al_eq(k, sym("quote")) {
            xaf_disc_collect_syms_loop(cons(xaf_item_node(al_at(nd, 2)), rem), used)
        } else if (al_eq(k, sym("list")) || al_eq(k, sym("vec"))) {
            xaf_disc_collect_syms_loop(xaf_push_item_nodes(al_at(nd, 1), rem), used)
        } else if al_eq(k, sym("dot")) {
            xaf_disc_collect_syms_loop(xaf_push_item_nodes(al_at(nd, 1), cons(xaf_item_node(al_at(nd, 2)), rem)), used)
        } else {
            xaf_disc_collect_syms_loop(rem, used)
        }
    }
}

/// Walk top-level definitions in a file, updating import fold contexts and extracting expression sites from function bodies.
pub fn xaf_disc_collect_top_forms(items: Val, bound: Val, fctx: Val, mmods: Val, mexports: Val, aconf: Val, file_idx: Val, seq: Val, sites_rev: Val, out_map: Val) -> Val {
    if items.is_none() {
        (seq, sites_rev, out_map)
    } else {
        let nd = xaf_item_node(head(items));
        if (al_eq(al_at(nd, 0), sym("list")) && pairp(al_at(nd, 1))) {
            let xs = al_at(nd, 1);
            let hn = xaf_sym_low(xaf_item_node(head(xs)));
            if (hn == "import") {
                let fctx2 = xaf_apply_import_to_fctx(nd, fctx, mmods, mexports, aconf);
                let b2 = map_put(bound, "__xaf_fold_ctx__", fctx2);
                xaf_disc_collect_top_forms(tail(items), b2, fctx2, mmods, mexports, aconf, file_idx, seq, sites_rev, out_map)
            } else if (al_truthy(&(xaf_defun_head_p(hn))) &&
                (xaf_list_len(xs) >= 4) &&
                al_truthy(&(xaf_param_spec_node_p(xaf_item_node(nth(2, xs)))))) {
                let hdr_nd = xaf_item_node(head(tail(xs)));
                let p_nd = xaf_item_node(nth(2, xs));
                let b1 = if al_eq(al_at(hdr_nd, 0), sym("list")) {
                    map_put(bound, "__xaf_fn_tparams__", xaf_type_hdr_tparams(hdr_nd))
                } else {
                    bound
                };
                let b2 = xaf_bind_param_spec(p_nd, b1);
                let fn_has_cmts = xaf_cst_has_cmts_p(nd);
                let fn_has_int = xaf_has_internal_sym_loop(vec![nd]);
                let (hdr, rest1) = xaf_skip_defun_header(tail(tail(tail(xs))));
                let (ctrs, body) = xaf_skip_defun_contracts(rest1, None);
                let stk0 = xaf_disc_push_items(body, b2, fctx, None);
                let (seq2, sites2, om2) = xaf_disc_walk_loop(stk0, file_idx, fn_has_cmts, fn_has_int, seq, sites_rev, out_map);
                xaf_disc_collect_top_forms(tail(items), bound, fctx, mmods, mexports, aconf, file_idx, seq2, sites2, om2)
            } else {
                xaf_disc_collect_top_forms(tail(items), bound, fctx, mmods, mexports, aconf, file_idx, seq, sites_rev, out_map)
            }
        } else {
            xaf_disc_collect_top_forms(tail(items), bound, fctx, mmods, mexports, aconf, file_idx, seq, sites_rev, out_map)
        }
    }
}

/// Parse all input files, extract expression sites with lexical contexts, and collect all used symbol names.
pub fn xaf_disc_parse_all_files(src_pairs: Val, file_idx: Val, acc_sites: Val, used: Val) -> Val {
    if src_pairs.is_none() {
        (true, reverse(acc_sites), used)
    } else {
        let pair = head(src_pairs);
        let path = head(pair);
        let src = tail(pair);
        let (ok, items, trail) = xaf_parse_cst(src);
        if ok.is_none() {
            (None, concat("alien-fmt parse error in ", path, ": ", items), used)
        } else {
            let has_uq = xaf_items_have_uq_or_imp_loop(items, None);
            let init_b = if al_truthy(&(has_uq)) {
                map_put(HashMap::new(), "__xaf_uq_file__", true)
            } else {
                HashMap::new()
            };
            let (b0, mmods, mexports) = xaf_collect_macros_with_mods(items, init_b);
            let fctx0 = xaf_build_fold_ctx_init(items, None, None);
            let aconf = xaf_collect_alias_conflicts(items, mmods, HashMap::new());
            let b1 = map_put(map_put(map_put(map_put(b0, "__xaf_mmods__", mmods), "__xaf_mexports__", mexports), "__xaf_file_topdefs__", al_at(fctx0, 2)), "__xaf_fold_ctx__", fctx0);
            let u1 = xaf_put_str_list(
                map_keys(al_at(fctx0, 2)),
                xaf_put_str_list(map_keys(al_at(fctx0, 3)), xaf_put_str_list(map_keys(mmods), used))
            );
            let u2 = xaf_disc_collect_syms_loop(xaf_push_item_nodes(items, None), u1);
            let (seq, sites_rev, out_map) = xaf_disc_collect_top_forms(items, b1, fctx0, mmods, mexports, aconf, file_idx, 0, None, HashMap::new());
            let fsites = xaf_disc_finalize_sites(sites_rev, out_map, None);
            let acc2 = xaf_rev_append(fsites, acc_sites);
            xaf_disc_parse_all_files(tail(src_pairs), al_wrap((file_idx + 1)), acc2, u2)
        }
    }
}

/// Produce the skeleton token for an atom (preserving gensyms, booleans, keywords, and optionally short literals).
pub fn xaf_disc_skel_atom(nd: Val, exact_lit_p: Val) -> Val {
    let raw = al_at(nd, 1);
    let low = al_at(nd, 2);
    if al_truthy(&(xaf_is_gs_node_p(nd))) {
        low
    } else if ((low == "nil") || (low == "t")) {
        low
    } else if ((raw.len() > 0) && (al_at(raw, 0) == 58)) {
        low
    } else if ((raw.len() > 0) && (al_at(raw, 0) == 34)) {
        if (al_truthy(&(exact_lit_p)) && (raw.len() <= 18)) {
            raw
        } else {
            "$S"
        }
    } else if al_truthy(&(xaf_atom_is_num_p(raw))) {
        if al_truthy(&(exact_lit_p)) {
            raw
        } else {
            "$N"
        }
    } else {
        "_"
    }
}

/// Build the skeleton string for a `let`/`let*` binding header.
pub fn xaf_disc_skel_let_bnds(bitems: Val, d: Val, exact_lit_p: Val, mask_rhs_p: Val, acc: Val) -> Val {
    if bitems.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let bnd = xaf_item_node(head(bitems));
        let s = if (al_eq(al_at(bnd, 0), sym("list")) && (xaf_list_len(al_at(bnd, 1)) == 2)) {
            {
                let lhs = xaf_item_node(head(al_at(bnd, 1)));
                let rhs = xaf_item_node(head(tail(al_at(bnd, 1))));
                let ls = (if al_truthy(&(xaf_is_gs_node_p(lhs))) { al_at(lhs, 2) } else { "_" });
                let rs = (if al_truthy(&(mask_rhs_p)) { "_" } else { xaf_disc_skel(rhs, al_wrap((d - 1)), exact_lit_p) });
                concat("(", ls, " ", rs, ")")
            }
        } else {
            "_"
        };
        let acc2 = (if acc.is_none() { vec![s] } else { cons(s, cons(" ", acc)) });
        xaf_disc_skel_let_bnds(tail(bitems), d, exact_lit_p, mask_rhs_p, acc2)
    }
}

/// Build the skeleton string for `cond` clauses at a bounded depth.
pub fn xaf_disc_skel_cond_cls(cls: Val, d: Val, exact_lit_p: Val, acc: Val) -> Val {
    if cls.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let cnd = xaf_item_node(head(cls));
        let s = if al_eq(al_at(cnd, 0), sym("list")) {
            concat("(", xaf_disc_skel_items(al_at(cnd, 1), al_wrap((d - 1)), exact_lit_p, None), ")")
        } else {
            "_"
        };
        let acc2 = (if acc.is_none() { vec![s] } else { cons(s, cons(" ", acc)) });
        xaf_disc_skel_cond_cls(tail(cls), d, exact_lit_p, acc2)
    }
}

/// Build the space-separated skeleton string for a sequence of CST items.
pub fn xaf_disc_skel_items(items: Val, d: Val, exact_lit_p: Val, acc: Val) -> Val {
    if items.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let s = xaf_disc_skel(xaf_item_node(head(items)), d, exact_lit_p);
        let acc2 = (if acc.is_none() { vec![s] } else { cons(s, cons(" ", acc)) });
        xaf_disc_skel_items(tail(items), d, exact_lit_p, acc2)
    }
}

/// Compute a depth-bounded structural skeleton key to bucket potentially anti-unifiable sites.
pub fn xaf_disc_skel(nd: Val, d: Val, exact_lit_p: Val) -> Val {
    let k = al_at(nd, 0);
    if (d <= 0) {
        if al_eq(k, sym("atom")) {
            let low = al_at(nd, 2);
            if (al_truthy(&(xaf_is_gs_node_p(nd))) || (low == "nil") || (low == "t")) {
                low
            } else {
                "_"
            }
        } else if (al_eq(k, sym("quote")) && (al_at(nd, 1) == "'")) {
            "'_"
        } else {
            "_"
        }
    } else if al_eq(k, sym("atom")) {
        xaf_disc_skel_atom(nd, exact_lit_p)
    } else if al_eq(k, sym("quote")) {
        if (al_at(nd, 1) == "'") {
            let in_ = xaf_item_node(al_at(nd, 2));
            if (al_eq(al_at(in_, 0), sym("atom")) && (al_truthy(&(exact_lit_p)) || (d >= 2))) {
                concat("'", al_at(in_, 1))
            } else {
                "'_"
            }
        } else {
            "_"
        }
    } else if al_eq(k, sym("list")) {
        let items = al_at(nd, 1);
        if items.is_none() {
            "()"
        } else {
            let hd = xaf_item_node(head(items));
            let hn = xaf_sym_low(hd);
            if (hn == "quote") {
                if ((xaf_list_len(items) == 2) && al_eq(al_at(xaf_item_node(head(tail(items))), 0), sym("atom"))) {
                    concat("'", al_at(xaf_item_node(head(tail(items))), 1))
                } else {
                    "'_"
                }
            } else if (((hn == "let") || (hn == "let*") || (hn == "par-let")) &&
                (xaf_list_len(items) >= 3) &&
                al_eq(al_at(xaf_item_node(head(tail(items))), 0), sym("list"))) {
                let bs = xaf_disc_skel_let_bnds(al_at(xaf_item_node(head(tail(items))), 1), d, exact_lit_p, None, None);
                let bds = xaf_disc_skel_items(tail(tail(items)), al_wrap((d - 1)), exact_lit_p, None);
                concat("(", hn, " (", bs, ") ", bds, ")")
            } else if ((hn == "cond") && pairp(tail(items))) {
                concat("(cond ", xaf_disc_skel_cond_cls(tail(items), d, exact_lit_p, None), ")")
            } else {
                let hs = (if hn.is_none() { xaf_disc_skel(hd, al_wrap((d - 1)), exact_lit_p) } else { al_at(hd, 1) });
                let as_ = if tail(items).is_none() {
                    ""
                } else {
                    concat(" ", xaf_disc_skel_items(tail(items), al_wrap((d - 1)), exact_lit_p, None))
                };
                concat("(", hs, as_, ")")
            }
        }
    } else {
        "_"
    }
}

/// Coarse skeleton focusing on let-body or first-child/if-guard shape.
pub fn xaf_disc_skel_coarse(nd: Val) -> Val {
    let items = al_at(nd, 1);
    let hd = xaf_item_node(head(items));
    let hn = xaf_sym_low(hd);
    let n = xaf_list_len(items);
    if (((hn == "let") || (hn == "let*") || (hn == "par-let")) &&
        (n >= 3) &&
        al_eq(al_at(xaf_item_node(head(tail(items))), 0), sym("list"))) {
        let bs = xaf_disc_skel_let_bnds(al_at(xaf_item_node(head(tail(items))), 1), 1, None, true, None);
        let bds = xaf_disc_skel_items(tail(tail(items)), 2, None, None);
        concat("1:(", hn, " (", bs, ") ", bds, ")")
    } else if ((hn == "if") && (n == 4)) {
        let ts = xaf_disc_skel(xaf_item_node(head(tail(items))), 1, None);
        let s1 = xaf_disc_skel(xaf_item_node(nth(2, items)), 0, None);
        let s2 = xaf_disc_skel(xaf_item_node(nth(3, items)), 0, None);
        concat("1:(if ", ts, " ", s1, " ", s2, ")")
    } else if (n >= 2) {
        let a0 = xaf_disc_skel(xaf_item_node(head(tail(items))), 1, None);
        concat("1:(", al_at(hd, 1), "/", n.to_string(), " ", a0, ")")
    } else {
        None
    }
}

/// Compute an extra shallow skeleton key capturing `let`/`let*` shape and `if`-with-nil/t idioms.
pub fn xaf_disc_skel_extra(nd: Val) -> Val {
    let items = al_at(nd, 1);
    let hd = xaf_item_node(head(items));
    let hn = xaf_sym_low(hd);
    let n = xaf_list_len(items);
    if (((hn == "let") || (hn == "let*") || (hn == "par-let")) &&
        (n >= 3) &&
        al_eq(al_at(xaf_item_node(head(tail(items))), 0), sym("list"))) {
        let bs = xaf_disc_skel_let_bnds(al_at(xaf_item_node(head(tail(items))), 1), 1, None, true, None);
        let bds = xaf_disc_skel_items(tail(tail(items)), 1, None, None);
        concat("4:(", hn, " (", bs, ") ", bds, ")")
    } else if ((hn == "if") && (n == 4)) {
        let s1 = xaf_disc_skel(xaf_item_node(nth(2, items)), 0, None);
        let s2 = xaf_disc_skel(xaf_item_node(nth(3, items)), 0, None);
        if ((s1 == "nil") || (s2 == "nil") || (s1 == "t") || (s2 == "t")) {
            concat("4:(if _ ", s1, " ", s2, ")")
        } else {
            None
        }
    } else {
        None
    }
}

/// Repeated-arg equality-class key for lists with 2..6 args (catches (* e e) etc.).
/// Find the earliest index of a structurally equal argument to assign repetition equivalence classes.
pub fn xaf_disc_find_eq_arg(nd: Val, seen: Val, idx: Val) -> Val {
    if seen.is_none() {
        -1
    } else if al_truthy(&(xaf_node_struct_eq(nd, head(seen)))) {
        idx
    } else {
        xaf_disc_find_eq_arg(nd, tail(seen), al_wrap((idx + 1)))
    }
}

/// Encode repeated-argument positions (e.g., `0,0`) for calls with 2-6 arguments, or nil if none repeat.
pub fn xaf_disc_rep_classes(args: Val, seen: Val, next_c: Val, has_dup: Val, acc: Val) -> Val {
    if args.is_none() {
        if al_truthy(&(has_dup)) {
            bytes_concat(reverse(acc))
        } else {
            None
        }
    } else {
        let nd = xaf_item_node(head(args));
        let found = xaf_disc_find_eq_arg(nd, seen, 0);
        let sep = (if acc.is_none() { "" } else { "," });
        if (found >= 0) {
            xaf_disc_rep_classes(tail(args), seen, next_c, true, cons(concat(sep, found.to_string()), acc))
        } else {
            xaf_disc_rep_classes(tail(args), xaf_append(seen, vec![nd]), al_wrap((next_c + 1)), has_dup, cons(concat(sep, next_c.to_string()), acc))
        }
    }
}

/// Build a repeated-argument bucket key (catching patterns like `(* e e)` across distinct subtrees).
pub fn xaf_disc_skel_rep(nd: Val) -> Val {
    let items = al_at(nd, 1);
    let n = xaf_list_len(items);
    if ((n >= 3) && (n <= 7)) {
        let cls = xaf_disc_rep_classes(tail(items), None, 0, None, None);
        if cls.is_none() {
            None
        } else {
            concat("R:", al_at(xaf_item_node(head(items)), 1), "/", n.to_string(), ":", cls)
        }
    } else {
        None
    }
}

/// Insert an expression instance into a skeleton bucket while preserving first-seen key order.
pub fn xaf_disc_add_bucket(bmap: Val, bkeys: Val, key: Val, inst: Val) -> Val {
    if key.is_none() {
        (bmap, bkeys)
    } else if bmap.contains_key(key) {
        (map_put(bmap, key, cons(inst, bmap.get(key))), bkeys)
    } else {
        (map_put(bmap, key, vec![inst]), cons(key, bkeys))
    }
}

/// Build a `head#arity` index key to narrow whole-program match counting to compatible sites.
pub fn xaf_disc_head_arity_key(nd: Val) -> Val {
    let items = al_at(nd, 1);
    let hn = xaf_sym_low(xaf_item_node(head(items)));
    concat(hn, "#", xaf_list_len(items).to_string())
}

/// Reverse each accumulated candidate-site list into source order and prepend its count for O(1) bucket pruning during discovery.
pub fn xaf_disc_finalize_site_idx(ks: Val, site_idx: Val) -> Val {
    if ks.is_none() {
        site_idx
    } else {
        let k = head(ks);
        let rs = site_idx.get(k);
        let fs = reverse(rs);
        xaf_disc_finalize_site_idx(tail(ks), map_put(site_idx, k, cons(xaf_list_len(fs), fs)))
    }
}

/// Secondary exact index key for sites whose child-1 is a non-empty list with symbol head or an atom.
pub fn xaf_disc_site_subkey(hak: Val, nd: Val) -> Val {
    let its = al_at(nd, 1);
    if (!pairp(tail(its))) {
        None
    } else {
        let c1 = xaf_item_node(head(tail(its)));
        let k = al_at(c1, 0);
        if al_eq(k, sym("atom")) {
            concat(hak, ":A:", al_at(c1, 2))
        } else if (al_eq(k, sym("list")) && pairp(al_at(c1, 1))) {
            let hd = xaf_item_node(head(al_at(c1, 1)));
            if al_truthy(&(xaf_is_sym_node(hd))) {
                concat(hak, ":L:", (xaf_list_len(al_at(c1, 1))).to_string(), ":", al_at(hd, 2))
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Index extracted sites by `head#arity` and assign medium-sized sites to multi-depth skeleton buckets.
pub fn xaf_disc_index_sites(sites: Val, scoped_p: Val, site_idx: Val, bmap: Val, bkeys: Val) -> Val {
    if sites.is_none() {
        (xaf_disc_finalize_site_idx(map_keys(site_idx), site_idx), bmap, reverse(bkeys))
    } else {
        let s = head(sites);
        let nd = al_at(s, 3);
        let bound = al_at(s, 4);
        let fctx = al_at(s, 5);
        let sz = xaf_disc_node_count_capped(nd, 81);
        let s2 = if (sz <= 80) {
            vec![al_at(s, 0), al_at(s, 1), al_at(s, 2), nd, bound, fctx, al_at(s, 6), al_at(s, 7), sz]
        } else {
            s
        };
        let hak = xaf_disc_head_arity_key(nd);
        let site_idx1 = map_put(site_idx, hak, cons(s2, al_map_get_or(site_idx, hak, None)));
        let subk = xaf_disc_site_subkey(hak, nd);
        let site_idx2 = if subk.is_none() {
            site_idx1
        } else {
            map_put(site_idx1, subk, cons(s2, al_map_get_or(site_idx1, subk, None)))
        };
        if ((sz < 5) || (sz > 80)) {
            xaf_disc_index_sites(tail(sites), scoped_p, site_idx2, bmap, bkeys)
        } else {
            let anorm = xaf_disc_alpha_norm(nd, scoped_p);
            let inst = vec![anorm, bound, fctx];
            let k1 = xaf_disc_skel_coarse(anorm);
            let k2 = concat("2:", xaf_disc_skel(anorm, 2, None));
            let k3 = concat("3:", xaf_disc_skel(anorm, 3, true));
            let k4 = xaf_disc_skel_extra(anorm);
            let kr = xaf_disc_skel_rep(anorm);
            let (bm1, bk1) = xaf_disc_add_bucket(bmap, bkeys, k1, inst);
            let (bm2, bk2) = xaf_disc_add_bucket(bm1, bk1, k2, inst);
            let (bm3, bk3) = xaf_disc_add_bucket(bm2, bk2, k3, inst);
            let (bm4, bk4) = xaf_disc_add_bucket(bm3, bk3, k4, inst);
            let (bm5, bk5) = xaf_disc_add_bucket(bm4, bk4, kr, inst);
            xaf_disc_index_sites(tail(sites), scoped_p, site_idx2, bm5, bk5)
        }
    }
}

/// Compare two item lists for exact raw-text and structure equality during LGG computation.
pub fn xaf_disc_exact_eq_list(xs: Val, ys: Val) -> Val {
    if (xs.is_none() && ys.is_none()) {
        true
    } else if (xs.is_none() || ys.is_none()) {
        None
    } else if al_truthy(&(xaf_disc_exact_eq(xaf_item_node(head(xs)), xaf_item_node(head(ys))))) {
        xaf_disc_exact_eq_list(tail(xs), tail(ys))
    } else {
        None
    }
}

/// Compare two CST nodes for exact raw-text and tag equality (stricter than case-insensitive structural equality).
pub fn xaf_disc_exact_eq(a: Val, b: Val) -> Val {
    let ka = al_at(a, 0);
    let kb = al_at(b, 0);
    if (!(al_eq(ka, kb))) {
        None
    } else if al_eq(ka, sym("atom")) {
        (al_eq(xaf_is_sym_node(a), xaf_is_sym_node(b)) && (al_at(a, 1) == al_at(b, 1)))
    } else if al_eq(ka, sym("quote")) {
        if (al_at(a, 1) == al_at(b, 1)) {
            xaf_disc_exact_eq(xaf_item_node(al_at(a, 2)), xaf_item_node(al_at(b, 2)))
        } else {
            None
        }
    } else if (al_eq(ka, sym("list")) || al_eq(ka, sym("vec"))) {
        xaf_disc_exact_eq_list(al_at(a, 1), al_at(b, 1))
    } else if al_eq(ka, sym("dot")) {
        if al_truthy(&(xaf_disc_exact_eq_list(al_at(a, 1), al_at(b, 1)))) {
            xaf_disc_exact_eq(xaf_item_node(al_at(a, 2)), xaf_item_node(al_at(b, 2)))
        } else {
            None
        }
    } else {
        None
    }
}

/// Check whether a generalized LGG node is a placeholder `hole`.
pub fn xaf_disc_is_hole_p(nd: Val) -> Val {
    al_eq(al_at(nd, 0), sym("hole"))
}

/// Identify AST nodes (vectors, dotted pairs, quotes/unquotes) that cannot appear literally inside a template.
pub fn xaf_disc_non_tmpl_node_p(nd: Val) -> Val {
    let k = al_at(nd, 0);
    if al_eq(k, sym("vec")) {
        true
    } else {
        if al_eq(k, sym("dot")) {
            true
        } else {
            al_or(
                xaf_is_any_qq_p(nd),
                || al_or(
                    xaf_is_unq_splice_p(nd),
                    || (
                        (!xaf_unq_inner(nd).is_none()) ||
                        (
                            al_eq(k, sym("quote")) &&
                            (!((al_at(nd, 1) == "'") && al_truthy(&(xaf_t2_quote_literal_ok_p(nd)))))
                        )
                    )
                )
            )
        }
    }
}

/// Sanitize a list of CST items by replacing non-template nodes with holes.
pub fn xaf_disc_sanitize_items(items: Val, hcnt: Val, acc: Val) -> Val {
    if items.is_none() {
        (reverse(acc), hcnt)
    } else {
        let (nd2, hc2) = xaf_disc_sanitize_init(xaf_item_node(head(items)), hcnt);
        xaf_disc_sanitize_items(tail(items), hc2, cons(xaf_mk_item(None, nd2, ""), acc))
    }
}

/// Sanitize `let`/`let*` bindings before starting LGG folding, failing on non-template LHS nodes.
pub fn xaf_disc_sanitize_let_bnds(bitems: Val, hcnt: Val, acc: Val) -> Val {
    if bitems.is_none() {
        (true, reverse(acc), hcnt)
    } else {
        let bnd = xaf_item_node(head(bitems));
        if (al_eq(al_at(bnd, 0), sym("list")) && (xaf_list_len(al_at(bnd, 1)) == 2)) {
            let lhs = xaf_item_node(head(al_at(bnd, 1)));
            let rhs = xaf_item_node(head(tail(al_at(bnd, 1))));
            if al_truthy(&(xaf_disc_non_tmpl_node_p(lhs))) {
                (None, None, hcnt)
            } else {
                let (rhs2, hc2) = xaf_disc_sanitize_init(rhs, hcnt);
                let nb = xaf_mk_list_node(
                    vec![xaf_mk_item(None, xaf_disc_strip_spans(lhs), ""), xaf_mk_item(None, rhs2, "")],
                    None
                );
                xaf_disc_sanitize_let_bnds(tail(bitems), hc2, cons(xaf_mk_item(None, nb, ""), acc))
            }
        } else {
            (None, None, hcnt)
        }
    }
}

/// Convert a bucket's first instance into an initial LGG template with non-template subtrees replaced by holes.
pub fn xaf_disc_sanitize_init(nd: Val, hcnt: Val) -> Val {
    if al_truthy(&(xaf_disc_non_tmpl_node_p(nd))) {
        (vec![sym("hole"), hcnt], al_wrap((hcnt + 1)))
    } else if al_eq(al_at(nd, 0), sym("atom")) {
        (vec![sym("atom"), al_at(nd, 1), al_at(nd, 2), -1, -1, -1, al_at(nd, 6)], hcnt)
    } else if al_eq(al_at(nd, 0), sym("quote")) {
        (xaf_disc_strip_spans(nd), hcnt)
    } else if al_eq(al_at(nd, 0), sym("list")) {
        let items = al_at(nd, 1);
        if items.is_none() {
            (xaf_mk_list_node(None, None), hcnt)
        } else {
            let hn = xaf_sym_low(xaf_item_node(head(items)));
            if (hn == "quote") {
                if ((xaf_list_len(items) == 2) &&
                    al_truthy(&(xaf_t2_quote_literal_ok_p(xaf_item_node(head(tail(items))))))) {
                    (xaf_disc_strip_spans(nd), hcnt)
                } else {
                    (vec![sym("hole"), hcnt], al_wrap((hcnt + 1)))
                }
            } else if (((hn == "let") || (hn == "let*") || (hn == "par-let")) &&
                (xaf_list_len(items) >= 3) &&
                al_eq(al_at(xaf_item_node(head(tail(items))), 0), sym("list"))) {
                let (okb, b2, hc1) = xaf_disc_sanitize_let_bnds(al_at(xaf_item_node(head(tail(items))), 1), hcnt, None);
                if okb.is_none() {
                    (vec![sym("hole"), hcnt], al_wrap((hcnt + 1)))
                } else {
                    let (bd2, hc2) = xaf_disc_sanitize_items(tail(tail(items)), hc1, None);
                    (xaf_mk_list_node(
                        cons(
                            xaf_mk_item(None, xaf_disc_strip_spans(xaf_item_node(head(items))), ""),
                            cons(xaf_mk_item(None, xaf_mk_list_node(b2, None), ""), bd2)
                        ),
                        None
                    ), hc2)
                }
            } else {
                let (xs2, hc1) = xaf_disc_sanitize_items(items, hcnt, None);
                (xaf_mk_list_node(xs2, None), hc1)
            }
        }
    } else {
        (vec![sym("hole"), hcnt], al_wrap((hcnt + 1)))
    }
}

/// Compute pairwise LGG across two equal-length item lists, aborting if holes exceed 16.
pub fn xaf_disc_lgg_items(aitems: Val, bitems: Val, hcnt: Val, acc: Val) -> Val {
    if (hcnt > 16) {
        (None, None, hcnt)
    } else if (aitems.is_none() && bitems.is_none()) {
        (true, reverse(acc), hcnt)
    } else if (aitems.is_none() || bitems.is_none()) {
        (None, None, hcnt)
    } else {
        let (n2, hc2) = xaf_disc_lgg_pair(xaf_item_node(head(aitems)), xaf_item_node(head(bitems)), hcnt);
        if (hc2 > 16) {
            (None, None, hc2)
        } else {
            xaf_disc_lgg_items(tail(aitems), tail(bitems), hc2, cons(xaf_mk_item(None, n2, ""), acc))
        }
    }
}

/// Compute pairwise LGG across `let`/`let*` bindings, requiring identical binder symbols on the LHS.
pub fn xaf_disc_lgg_let_bnds(aitems: Val, bitems: Val, hcnt: Val, acc: Val) -> Val {
    if (hcnt > 16) {
        (None, None, hcnt)
    } else if (aitems.is_none() && bitems.is_none()) {
        (true, reverse(acc), hcnt)
    } else if (aitems.is_none() || bitems.is_none()) {
        (None, None, hcnt)
    } else {
        let ab = xaf_item_node(head(aitems));
        let bb = xaf_item_node(head(bitems));
        if ((!(al_eq(al_at(ab, 0), sym("list")))) ||
            (!(al_eq(al_at(bb, 0), sym("list")))) ||
            (!(xaf_list_len(al_at(ab, 1)) == 2)) ||
            (!(xaf_list_len(al_at(bb, 1)) == 2))) {
            (None, None, hcnt)
        } else {
            let alhs = xaf_item_node(head(al_at(ab, 1)));
            let arhs = xaf_item_node(head(tail(al_at(ab, 1))));
            let blhs = xaf_item_node(head(al_at(bb, 1)));
            let brhs = xaf_item_node(head(tail(al_at(bb, 1))));
            if (!(al_eq(al_at(alhs, 0), sym("atom")) &&
                al_eq(al_at(blhs, 0), sym("atom")) &&
                al_eq(xaf_is_sym_node(alhs), xaf_is_sym_node(blhs)) &&
                (al_at(alhs, 1) == al_at(blhs, 1)))) {
                (None, None, hcnt)
            } else {
                let (rhs2, hc2) = xaf_disc_lgg_pair(arhs, brhs, hcnt);
                if (hc2 > 16) {
                    (None, None, hc2)
                } else {
                    let nb = xaf_mk_list_node(
                        vec![
                            xaf_mk_item(None, vec![sym("atom"), al_at(alhs, 1), al_at(alhs, 2), -1, -1, -1, al_at(alhs, 6)], ""),
                            xaf_mk_item(None, rhs2, "")
                        ],
                        None
                    );
                    xaf_disc_lgg_let_bnds(tail(aitems), tail(bitems), hc2, cons(xaf_mk_item(None, nb, ""), acc))
                }
            }
        }
    }
}

/// Compute pairwise LGG across `cond` clauses of matching length.
pub fn xaf_disc_lgg_cond_cls(acls: Val, bcls: Val, hcnt: Val, acc: Val) -> Val {
    if (hcnt > 16) {
        (None, None, hcnt)
    } else if (acls.is_none() && bcls.is_none()) {
        (true, reverse(acc), hcnt)
    } else if (acls.is_none() || bcls.is_none()) {
        (None, None, hcnt)
    } else {
        let ac = xaf_item_node(head(acls));
        let bc = xaf_item_node(head(bcls));
        if ((!(al_eq(al_at(ac, 0), sym("list")))) ||
            (!(al_eq(al_at(bc, 0), sym("list")))) ||
            (!(xaf_list_len(al_at(ac, 1)) == xaf_list_len(al_at(bc, 1))))) {
            (None, None, hcnt)
        } else {
            let (okc, xs2, hc2) = xaf_disc_lgg_items(al_at(ac, 1), al_at(bc, 1), hcnt, None);
            if okc.is_none() {
                (None, None, hc2)
            } else {
                xaf_disc_lgg_cond_cls(tail(acls), tail(bcls), hc2, cons(xaf_mk_item(None, xaf_mk_list_node(xs2, None), ""), acc))
            }
        }
    }
}

/// Compute pairwise LGG across `case` clauses, requiring identical datum keys.
pub fn xaf_disc_lgg_case_cls(acls: Val, bcls: Val, hcnt: Val, acc: Val) -> Val {
    if (hcnt > 16) {
        (None, None, hcnt)
    } else if (acls.is_none() && bcls.is_none()) {
        (true, reverse(acc), hcnt)
    } else if (acls.is_none() || bcls.is_none()) {
        (None, None, hcnt)
    } else {
        let ac = xaf_item_node(head(acls));
        let bc = xaf_item_node(head(bcls));
        if ((!(al_eq(al_at(ac, 0), sym("list")))) ||
            (!(al_eq(al_at(bc, 0), sym("list")))) ||
            (!(xaf_list_len(al_at(ac, 1)) == xaf_list_len(al_at(bc, 1)))) ||
            (al_at(ac, 1)).is_none() ||
            (!(al_truthy(&(xaf_disc_exact_eq(xaf_item_node(head(al_at(ac, 1))), xaf_item_node(head(al_at(bc, 1))))))))) {
            (None, None, hcnt)
        } else {
            let (okb, b2, hc2) = xaf_disc_lgg_items(tail(al_at(ac, 1)), tail(al_at(bc, 1)), hcnt, None);
            if okb.is_none() {
                (None, None, hc2)
            } else {
                let nc = xaf_mk_list_node(cons(head(al_at(ac, 1)), b2), None);
                xaf_disc_lgg_case_cls(tail(acls), tail(bcls), hc2, cons(xaf_mk_item(None, nc, ""), acc))
            }
        }
    }
}

/// Compute Plotkin's least general generalization (anti-unification) of two AST nodes with a 16-hole cap.
pub fn xaf_disc_lgg_pair(a: Val, b: Val, hcnt: Val) -> Val {
    if al_truthy(&(xaf_disc_is_hole_p(a))) {
        (a, hcnt)
    } else if (al_truthy(&(xaf_disc_non_tmpl_node_p(a))) || al_truthy(&(xaf_disc_non_tmpl_node_p(b)))) {
        (vec![sym("hole"), hcnt], al_wrap((hcnt + 1)))
    } else if (!(al_eq(al_at(a, 0), al_at(b, 0)))) {
        (vec![sym("hole"), hcnt], al_wrap((hcnt + 1)))
    } else if al_eq(al_at(a, 0), sym("atom")) {
        if (al_eq(xaf_is_sym_node(a), xaf_is_sym_node(b)) && (al_at(a, 1) == al_at(b, 1))) {
            (vec![sym("atom"), al_at(a, 1), al_at(a, 2), -1, -1, -1, al_at(a, 6)], hcnt)
        } else {
            (vec![sym("hole"), hcnt], al_wrap((hcnt + 1)))
        }
    } else if al_eq(al_at(a, 0), sym("quote")) {
        if ((al_at(a, 1) == "'") &&
            (al_at(b, 1) == "'") &&
            al_truthy(&(xaf_t2_quote_literal_ok_p(a))) &&
            al_truthy(&(xaf_disc_exact_eq(a, b)))) {
            (xaf_disc_strip_spans(a), hcnt)
        } else {
            (vec![sym("hole"), hcnt], al_wrap((hcnt + 1)))
        }
    } else if al_eq(al_at(a, 0), sym("list")) {
        let aitems = al_at(a, 1);
        let bitems = al_at(b, 1);
        if (aitems.is_none() && bitems.is_none()) {
            (xaf_mk_list_node(None, None), hcnt)
        } else if (aitems.is_none() || bitems.is_none() || (!(xaf_list_len(aitems) == xaf_list_len(bitems)))) {
            (vec![sym("hole"), hcnt], al_wrap((hcnt + 1)))
        } else {
            let ahd = xaf_item_node(head(aitems));
            let bhd = xaf_item_node(head(bitems));
            let ahn = xaf_sym_low(ahd);
            let bhn = xaf_sym_low(bhd);
            if (ahn.is_none() || bhn.is_none() || (!(al_at(ahd, 1) == al_at(bhd, 1)))) {
                (vec![sym("hole"), hcnt], al_wrap((hcnt + 1)))
            } else if (ahn == "quote") {
                if ((xaf_list_len(aitems) == 2) &&
                    al_truthy(&(xaf_t2_quote_literal_ok_p(xaf_item_node(head(tail(aitems)))))) &&
                    al_truthy(&(xaf_disc_exact_eq(a, b)))) {
                    (xaf_disc_strip_spans(a), hcnt)
                } else {
                    (vec![sym("hole"), hcnt], al_wrap((hcnt + 1)))
                }
            } else if (((ahn == "let") || (ahn == "let*") || (ahn == "par-let")) &&
                (xaf_list_len(aitems) >= 3) &&
                al_eq(al_at(xaf_item_node(head(tail(aitems))), 0), sym("list")) &&
                al_eq(al_at(xaf_item_node(head(tail(bitems))), 0), sym("list"))) {
                let (okb, b2, hc1) = xaf_disc_lgg_let_bnds(al_at(xaf_item_node(head(tail(aitems))), 1), al_at(xaf_item_node(head(tail(bitems))), 1), hcnt, None);
                if okb.is_none() {
                    (vec![sym("hole"), hcnt], al_wrap((hcnt + 1)))
                } else {
                    let (okbd, bd2, hc2) = xaf_disc_lgg_items(tail(tail(aitems)), tail(tail(bitems)), hc1, None);
                    if okbd.is_none() {
                        (vec![sym("hole"), hcnt], al_wrap((hcnt + 1)))
                    } else {
                        (xaf_mk_list_node(
                            cons(
                                xaf_mk_item(None, vec![sym("atom"), al_at(ahd, 1), ahn, -1, -1, -1, true], ""),
                                cons(xaf_mk_item(None, xaf_mk_list_node(b2, None), ""), bd2)
                            ),
                            None
                        ), hc2)
                    }
                }
            } else if ((ahn == "cond") && pairp(tail(aitems))) {
                let (okc, c2, hc1) = xaf_disc_lgg_cond_cls(tail(aitems), tail(bitems), hcnt, None);
                if okc.is_none() {
                    (vec![sym("hole"), hcnt], al_wrap((hcnt + 1)))
                } else {
                    (xaf_mk_list_node(
                        cons(xaf_mk_item(None, vec![sym("atom"), al_at(ahd, 1), ahn, -1, -1, -1, true], ""), c2),
                        None
                    ), hc1)
                }
            } else if ((ahn == "lambda") &&
                (xaf_list_len(aitems) >= 3) &&
                al_truthy(&(xaf_disc_exact_eq(xaf_item_node(head(tail(aitems))), xaf_item_node(head(tail(bitems))))))) {
                let (lhdr_a, lbody_a) = xaf_skip_lambda_header(tail(tail(aitems)));
                let (lhdr_b, lbody_b) = xaf_skip_lambda_header(tail(tail(bitems)));
                if (!(al_truthy(&(xaf_disc_exact_eq_list(lhdr_a, lhdr_b))))) {
                    (vec![sym("hole"), hcnt], al_wrap((hcnt + 1)))
                } else {
                    let (okbd, bd2, hc1) = xaf_disc_lgg_items(lbody_a, lbody_b, hcnt, None);
                    if okbd.is_none() {
                        (vec![sym("hole"), hcnt], al_wrap((hcnt + 1)))
                    } else {
                        (xaf_mk_list_node(
                            cons(
                                xaf_mk_item(None, vec![sym("atom"), al_at(ahd, 1), ahn, -1, -1, -1, true], ""),
                                cons(head(tail(aitems)), xaf_append(lhdr_a, bd2))
                            ),
                            None
                        ), hc1)
                    }
                }
            } else if (((ahn == "mv-let") || (ahn == "bind")) &&
                (xaf_list_len(aitems) >= 4) &&
                al_truthy(&(xaf_disc_exact_eq(xaf_item_node(head(tail(aitems))), xaf_item_node(head(tail(bitems))))))) {
                let (p2, hc1) = xaf_disc_lgg_pair(xaf_item_node(nth(2, aitems)), xaf_item_node(nth(2, bitems)), hcnt);
                if (hc1 > 16) {
                    (vec![sym("hole"), hcnt], al_wrap((hcnt + 1)))
                } else {
                    let (okbd, bd2, hc2) = xaf_disc_lgg_items(tail(tail(tail(aitems))), tail(tail(tail(bitems))), hc1, None);
                    if okbd.is_none() {
                        (vec![sym("hole"), hcnt], al_wrap((hcnt + 1)))
                    } else {
                        (xaf_mk_list_node(
                            cons(
                                xaf_mk_item(None, vec![sym("atom"), al_at(ahd, 1), ahn, -1, -1, -1, true], ""),
                                cons(head(tail(aitems)), cons(xaf_mk_item(None, p2, ""), bd2))
                            ),
                            None
                        ), hc2)
                    }
                }
            } else if (((ahn == "case") || (ahn == "match")) && (xaf_list_len(aitems) >= 2)) {
                let (k2, hc1) = xaf_disc_lgg_pair(xaf_item_node(head(tail(aitems))), xaf_item_node(head(tail(bitems))), hcnt);
                if (hc1 > 16) {
                    (vec![sym("hole"), hcnt], al_wrap((hcnt + 1)))
                } else {
                    let (okc, c2, hc2) = xaf_disc_lgg_case_cls(tail(tail(aitems)), tail(tail(bitems)), hc1, None);
                    if okc.is_none() {
                        (vec![sym("hole"), hcnt], al_wrap((hcnt + 1)))
                    } else {
                        (xaf_mk_list_node(
                            cons(
                                xaf_mk_item(None, vec![sym("atom"), al_at(ahd, 1), ahn, -1, -1, -1, true], ""),
                                cons(xaf_mk_item(None, k2, ""), c2)
                            ),
                            None
                        ), hc2)
                    }
                }
            } else if ((ahn == "lambda") ||
                (ahn == "mv-let") ||
                (ahn == "bind") ||
                (ahn == "case") ||
                (ahn == "match") ||
                (ahn == "recv-match")) {
                (vec![sym("hole"), hcnt], al_wrap((hcnt + 1)))
            } else {
                let (oka, as2, hc1) = xaf_disc_lgg_items(tail(aitems), tail(bitems), hcnt, None);
                if oka.is_none() {
                    (vec![sym("hole"), hcnt], al_wrap((hcnt + 1)))
                } else {
                    (xaf_mk_list_node(
                        cons(xaf_mk_item(None, vec![sym("atom"), al_at(ahd, 1), ahn, -1, -1, -1, true], ""), as2),
                        None
                    ), hc1)
                }
            }
        }
    } else {
        (vec![sym("hole"), hcnt], al_wrap((hcnt + 1)))
    }
}

/// Re-index holes in deterministic left-to-right DFS order so hole IDs are contiguous 0..H-1.
pub fn xaf_disc_reindex_holes_items(items: Val, hcnt: Val, acc: Val) -> Val {
    if items.is_none() {
        (reverse(acc), hcnt)
    } else {
        let (nd2, hc2) = xaf_disc_reindex_holes(xaf_item_node(head(items)), hcnt);
        xaf_disc_reindex_holes_items(tail(items), hc2, cons(xaf_mk_item(None, nd2, ""), acc))
    }
}

/// Relabel LGG holes sequentially (0..H-1) in deterministic left-to-right DFS order.
pub fn xaf_disc_reindex_holes(nd: Val, hcnt: Val) -> Val {
    if al_truthy(&(xaf_disc_is_hole_p(nd))) {
        (vec![sym("hole"), hcnt], al_wrap((hcnt + 1)))
    } else if al_eq(al_at(nd, 0), sym("list")) {
        let (xs2, hc2) = xaf_disc_reindex_holes_items(al_at(nd, 1), hcnt, None);
        (xaf_mk_list_node(xs2, None), hc2)
    } else {
        (nd, hcnt)
    }
}

/// Fold pairwise LGG over all instances in a bucket and reindex the resulting holes.
pub fn xaf_disc_lgg_fold(cur: Val, rest: Val, hcnt: Val) -> Val {
    if (al_truthy(&(xaf_disc_is_hole_p(cur))) || (hcnt > 16)) {
        (None, None, 0)
    } else if rest.is_none() {
        let (cur2, hc2) = xaf_disc_reindex_holes(cur, 0);
        if ((hc2 >= 1) && (hc2 <= 16) && al_eq(al_at(cur2, 0), sym("list")) && pairp(al_at(cur2, 1))) {
            (true, cur2, hc2)
        } else {
            (None, None, 0)
        }
    } else {
        let (nxt, hc2) = xaf_disc_lgg_pair(cur, al_at(head(rest), 0), hcnt);
        xaf_disc_lgg_fold(nxt, tail(rest), hc2)
    }
}

/// Generalize a bucket of alpha-normalized instances into a single hole-bearing template.
pub fn xaf_disc_lgg_bucket(insts: Val) -> Val {
    let (t0, hc0) = xaf_disc_sanitize_init(al_at(head(insts), 0), 0);
    xaf_disc_lgg_fold(t0, tail(insts), hc0)
}

/// Track enclosing binding dependencies and exact lexical scope for purity checks.
/// Extract hole values and track enclosing gensym/lexical scopes across `let`/`let*` bindings.
pub fn xaf_disc_extract_let_bnds(titems: Val, nitems: Val, gs_map: Val, outer_b: Val, cur_b: Val, seq_p: Val, new_gs: Val, hmap: Val) -> Val {
    if (titems.is_none() && nitems.is_none()) {
        (true, hmap, (if al_truthy(&(seq_p)) { gs_map } else { new_gs }), cur_b)
    } else if (titems.is_none() || nitems.is_none()) {
        (None, None, None, None)
    } else {
        let tb = xaf_item_node(head(titems));
        let nb = xaf_item_node(head(nitems));
        if ((!(al_eq(al_at(tb, 0), sym("list")))) ||
            (!(al_eq(al_at(nb, 0), sym("list")))) ||
            (!(xaf_list_len(al_at(tb, 1)) == 2)) ||
            (!(xaf_list_len(al_at(nb, 1)) == 2))) {
            (None, None, None, None)
        } else {
            let tlhs = xaf_item_node(head(al_at(tb, 1)));
            let trhs = xaf_item_node(head(tail(al_at(tb, 1))));
            let nrhs = xaf_item_node(head(tail(al_at(nb, 1))));
            let eval_b = (if al_truthy(&(seq_p)) { cur_b } else { outer_b });
            let bnm = xaf_bnd_lhs_sym(nb);
            let cur_b2 = (if bnm.is_none() { cur_b } else { map_put(cur_b, bnm, true) });
            let (ok1, hm1) = xaf_disc_extract_holes(trhs, nrhs, gs_map, eval_b, hmap);
            if ok1.is_none() {
                (None, None, None, None)
            } else if al_truthy(&(xaf_is_gs_node_p(tlhs))) {
                let gs = al_at(tlhs, 2);
                xaf_disc_extract_let_bnds(tail(titems), tail(nitems), (if al_truthy(&(seq_p)) { map_put(gs_map, gs, true) } else { gs_map }), outer_b, cur_b2, seq_p, map_put(new_gs, gs, true), hm1)
            } else {
                xaf_disc_extract_let_bnds(tail(titems), tail(nitems), gs_map, outer_b, cur_b2, seq_p, new_gs, hm1)
            }
        }
    }
}

/// Recursively extract concrete hole expressions across parallel template and instance item lists.
pub fn xaf_disc_extract_items(titems: Val, nitems: Val, gs_map: Val, cur_b: Val, hmap: Val) -> Val {
    if (titems.is_none() && nitems.is_none()) {
        (true, hmap)
    } else if (titems.is_none() || nitems.is_none()) {
        (None, None)
    } else {
        let (ok1, hm1) = xaf_disc_extract_holes(xaf_item_node(head(titems)), xaf_item_node(head(nitems)), gs_map, cur_b, hmap);
        if ok1.is_none() {
            (None, None)
        } else {
            xaf_disc_extract_items(tail(titems), tail(nitems), gs_map, cur_b, hm1)
        }
    }
}

/// Record auto-gensym parameter names from a template `lambda`/`bind` header into the active gensym map.
pub fn xaf_disc_param_gensyms(items: Val, gs_map: Val) -> Val {
    if items.is_none() {
        gs_map
    } else {
        let param = xaf_item_node(head(items));
        xaf_disc_param_gensyms(tail(items), if al_truthy(&(xaf_is_gs_node_p(param))) {
            map_put(gs_map, al_at(param, 2), true)
        } else {
            gs_map
        })
    }
}

/// Record any enclosing template gensym symbols referenced inside a hole's concrete expression.
pub fn xaf_disc_note_captures(names: Val, nd: Val, captures: Val) -> Val {
    if names.is_none() {
        captures
    } else {
        let name = head(names);
        xaf_disc_note_captures(tail(names), nd, if (captures.contains_key(name) || (!(al_truthy(&(xaf_mentions_sym(nd, name)))))) {
            captures
        } else {
            map_put(captures, name, true)
        })
    }
}

/// Extract concrete hole expressions across `match` clauses while extending lexical scope with pattern variables.
pub fn xaf_disc_extract_match_cls(tcls: Val, ncls: Val, gs_map: Val, cur_b: Val, hmap: Val) -> Val {
    if (tcls.is_none() && ncls.is_none()) {
        (true, hmap)
    } else if (tcls.is_none() || ncls.is_none()) {
        (None, None)
    } else {
        let tc = xaf_item_node(head(tcls));
        let nc = xaf_item_node(head(ncls));
        if ((!(al_eq(al_at(tc, 0), sym("list")))) ||
            (!(al_eq(al_at(nc, 0), sym("list")))) ||
            (al_at(tc, 1)).is_none() ||
            (al_at(nc, 1)).is_none() ||
            (!(xaf_list_len(al_at(tc, 1)) == xaf_list_len(al_at(nc, 1))))) {
            (None, None)
        } else {
            let tpat = xaf_item_node(head(al_at(tc, 1)));
            let npat = xaf_item_node(head(al_at(nc, 1)));
            let b2 = xaf_bind_pat_vars(npat, cur_b);
            let (ok0, hm0) = xaf_t18_disc_extract_pat(tpat, npat, gs_map, cur_b, hmap);
            if ok0.is_none() {
                (None, None)
            } else {
                let (ok1, hm1) = xaf_disc_extract_items(tail(al_at(tc, 1)), tail(al_at(nc, 1)), gs_map, b2, hm0);
                if ok1.is_none() {
                    (None, None)
                } else {
                    xaf_disc_extract_match_cls(tail(tcls), tail(ncls), gs_map, cur_b, hm1)
                }
            }
        }
    }
}

/// Map each template hole ID to its concrete subtree and lexical bound map, recording any captured template gensyms.
pub fn xaf_disc_extract_holes(tnd: Val, nd: Val, gs_map: Val, cur_b: Val, hmap: Val) -> Val {
    if al_truthy(&(xaf_disc_is_hole_p(tnd))) {
        let next = map_put(hmap, al_at(tnd, 1), cons(nd, cur_b));
        let captures = hmap.get(sym("captures"));
        (true, if al_truthy(&(xaf_mentions_any(nd, gs_map))) {
            map_put(next, sym("captures"), xaf_disc_note_captures(map_keys(gs_map), nd, captures))
        } else {
            next
        })
    } else if (al_eq(al_at(tnd, 0), sym("list")) && al_eq(al_at(nd, 0), sym("list"))) {
        let tits = al_at(tnd, 1);
        let nits = al_at(nd, 1);
        if (tits.is_none() || (!(xaf_list_len(tits) == xaf_list_len(nits)))) {
            if (tits.is_none() && nits.is_none()) {
                (true, hmap)
            } else {
                (None, None)
            }
        } else {
            let thn = xaf_sym_low(xaf_item_node(head(tits)));
            if (thn == "quote") {
                (true, hmap)
            } else if (((thn == "let") || (thn == "let*") || (thn == "par-let")) &&
                (xaf_list_len(tits) >= 3) &&
                al_eq(al_at(xaf_item_node(head(tail(tits))), 0), sym("list")) &&
                al_eq(al_at(xaf_item_node(head(tail(nits))), 0), sym("list"))) {
                let (okb, hm1, gs2, b2) = xaf_disc_extract_let_bnds(al_at(xaf_item_node(head(tail(tits))), 1), al_at(xaf_item_node(head(tail(nits))), 1), gs_map, cur_b, cur_b, (thn == "let*"), gs_map, hmap);
                if okb.is_none() {
                    (None, None)
                } else {
                    xaf_disc_extract_items(tail(tail(tits)), tail(tail(nits)), gs2, b2, hm1)
                }
            } else if ((thn == "lambda") &&
                (xaf_list_len(tits) >= 3) &&
                al_eq(al_at(xaf_item_node(head(tail(nits))), 0), sym("list"))) {
                let b2 = xaf_bind_params_map(al_at(xaf_item_node(head(tail(nits))), 1), cur_b);
                let gs2 = xaf_disc_param_gensyms(al_at(xaf_item_node(head(tail(tits))), 1), gs_map);
                let (_lhdr_t, lbody_t) = xaf_skip_lambda_header(tail(tail(tits)));
                let (_lhdr_n, lbody_n) = xaf_skip_lambda_header(tail(tail(nits)));
                xaf_disc_extract_items(lbody_t, lbody_n, gs2, b2, hmap)
            } else if (((thn == "mv-let") || (thn == "bind")) &&
                (xaf_list_len(tits) >= 4) &&
                al_eq(al_at(xaf_item_node(head(tail(nits))), 0), sym("list"))) {
                let (okp, hm1) = xaf_disc_extract_holes(xaf_item_node(nth(2, tits)), xaf_item_node(nth(2, nits)), gs_map, cur_b, hmap);
                if okp.is_none() {
                    (None, None)
                } else {
                    let b2 = xaf_bind_params_map(al_at(xaf_item_node(head(tail(nits))), 1), cur_b);
                    let gs2 = xaf_disc_param_gensyms(al_at(xaf_item_node(head(tail(tits))), 1), gs_map);
                    xaf_disc_extract_items(tail(tail(tail(tits))), tail(tail(tail(nits))), gs2, b2, hm1)
                }
            } else if ((thn == "match") && (xaf_list_len(tits) >= 2)) {
                let (ok1, hm1) = xaf_disc_extract_holes(xaf_item_node(head(tail(tits))), xaf_item_node(head(tail(nits))), gs_map, cur_b, hmap);
                if ok1.is_none() {
                    (None, None)
                } else {
                    xaf_disc_extract_match_cls(tail(tail(tits)), tail(tail(nits)), gs_map, cur_b, hm1)
                }
            } else if ((thn == "if-some") || (thn == "when-some") || (thn == "if-match") || (thn == "when-match")) {
                xaf_t18_disc_extract_form(thn, tits, nits, gs_map, cur_b, hmap)
            } else {
                xaf_disc_extract_items(tits, nits, gs_map, cur_b, hmap)
            }
        }
    } else {
        (true, hmap)
    }
}

/// Purity-safe repeated-param collapsing across all instances in the bucket.
/// Intersect hole purity flags across instances so only holes pure at every site can be merged.
pub fn xaf_disc_update_purity(i: Val, hcnt: Val, hmap: Val, fctx: Val, pmap: Val) -> Val {
    if (i >= hcnt) {
        pmap
    } else {
        let prev = pmap.get(i);
        let ent = hmap.get(i);
        let keep = (if al_truthy(&(prev)) { xaf_expr_pure_p(head(ent), tail(ent), fctx) } else { None });
        xaf_disc_update_purity(al_wrap((i + 1)), hcnt, hmap, fctx, map_put(pmap, i, keep))
    }
}

/// Initialize all hole purity flags to `t` before intersecting across bucket instances.
// !unique: pmap: (!map i64 bool), -> (!map i64 bool)
pub fn xaf_disc_init_pure_map(i: i64, hcnt: i64, pmap: HashMap<i64, bool>) -> HashMap<i64, bool> {
    if (i >= hcnt) {
        pmap
    } else {
        xaf_disc_init_pure_map(al_wrap((i + 1)), hcnt, map_put(pmap, i, true))
    }
}

/// Seed candidate mergeable hole pairs `(i . j)` from the first instance where both holes are pure and identical.
pub fn xaf_disc_init_pairs_inner(i: Val, j: Val, hcnt: Val, hmap: Val, pmap: Val, acc: Val) -> Val {
    if (j >= hcnt) {
        acc
    } else {
        let ok = if al_truthy(&(pmap.get(i))) {
            if al_truthy(&(pmap.get(j))) {
                xaf_disc_exact_eq(head(hmap.get(i)), head(hmap.get(j)))
            } else {
                None
            }
        } else {
            None
        };
        xaf_disc_init_pairs_inner(i, al_wrap((j + 1)), hcnt, hmap, pmap, (if al_truthy(&(ok)) { cons(cons(i, j), acc) } else { acc }))
    }
}

/// Collect all initial pure identical hole pairs `(i . j)` across `0 <= i < j < hcnt`.
pub fn xaf_disc_init_pairs_outer(i: Val, hcnt: Val, hmap: Val, pmap: Val, acc: Val) -> Val {
    if (i >= hcnt) {
        reverse(acc)
    } else {
        xaf_disc_init_pairs_outer(al_wrap((i + 1)), hcnt, hmap, pmap, xaf_disc_init_pairs_inner(i, al_wrap((i + 1)), hcnt, hmap, pmap, acc))
    }
}

/// Retain only hole pairs that remain pure and structurally identical in the current instance.
pub fn xaf_disc_filter_pairs(pairs: Val, hmap: Val, pmap: Val, acc: Val) -> Val {
    if pairs.is_none() {
        reverse(acc)
    } else {
        let pr = head(pairs);
        let h1 = head(pr);
        let h2 = tail(pr);
        let keep = if al_truthy(&(pmap.get(h1))) {
            if al_truthy(&(pmap.get(h2))) {
                xaf_disc_exact_eq(head(hmap.get(h1)), head(hmap.get(h2)))
            } else {
                None
            }
        } else {
            None
        };
        xaf_disc_filter_pairs(tail(pairs), hmap, pmap, (if al_truthy(&(keep)) { cons(pr, acc) } else { acc }))
    }
}

/// Extract holes across every bucket instance to compute mergeable pure pairs and captured binders.
pub fn xaf_disc_check_bucket_loop(tnd: Val, insts: Val, hcnt: Val, first_p: Val, pmap: Val, pairs: Val, captures: Val, scoped_p: Val) -> Val {
    if insts.is_none() {
        (true, pairs, captures)
    } else {
        let inst = head(insts);
        let nd = al_at(inst, 0);
        let bound = al_at(inst, 1);
        let fctx = al_at(inst, 2);
        let (ok, hmap) = xaf_disc_extract_holes(tnd, nd, HashMap::new(), bound, map_put(HashMap::new(), sym("captures"), captures));
        if (ok.is_none() ||
            ((!al_truthy(&(scoped_p))) && (!map_keys(hmap.get(sym("captures"))).is_none()))) {
            (None, None, None)
        } else {
            let pmap2 = xaf_disc_update_purity(0, hcnt, hmap, fctx, pmap);
            let pairs2 = if al_truthy(&(first_p)) {
                xaf_disc_init_pairs_outer(0, hcnt, hmap, pmap2, None)
            } else {
                xaf_disc_filter_pairs(pairs, hmap, pmap2, None)
            };
            xaf_disc_check_bucket_loop(tnd, tail(insts), hcnt, None, pmap2, pairs2, hmap.get(sym("captures")), scoped_p)
        }
    }
}

/// Find the earliest canonical hole ID that a repeated pure hole merges into, or -1 if distinct.
pub fn xaf_disc_find_merge_parent(h: Val, pairs: Val) -> Val {
    if pairs.is_none() {
        -1
    } else if (tail(head(pairs)) == h) {
        head(head(pairs))
    } else {
        xaf_disc_find_merge_parent(h, tail(pairs))
    }
}

/// Assign parameter names `p0..p5` to unique/merged holes, rejecting templates outside 1..6 parameters.
pub fn xaf_disc_assign_params_loop(h: Val, hcnt: Val, pairs: Val, h_to_p: Val, pcnt: Val, params_rev: Val) -> Val {
    if (h >= hcnt) {
        if ((pcnt >= 1) && (pcnt <= 6)) {
            (true, h_to_p, reverse(params_rev))
        } else {
            (None, None, None)
        }
    } else {
        let par = xaf_disc_find_merge_parent(h, pairs);
        if (par >= 0) {
            xaf_disc_assign_params_loop(al_wrap((h + 1)), hcnt, pairs, map_put(h_to_p, h, h_to_p.get(par)), pcnt, params_rev)
        } else if (pcnt >= 6) {
            (None, None, None)
        } else {
            let pname = concat("p", pcnt.to_string());
            xaf_disc_assign_params_loop(al_wrap((h + 1)), hcnt, pairs, map_put(h_to_p, h, pname), al_wrap((pcnt + 1)), cons(pname, params_rev))
        }
    }
}

/// Expose a binder as a syntax argument only when a hole uses it. The macro
/// reuses the caller's binder and splices its dependent fragment verbatim.
pub fn xaf_disc_binder_params(names: Val, idx: Val, lifted: Val, params: Val) -> Val {
    if names.is_none() {
        (lifted, params)
    } else {
        let pname = concat("b", idx.to_string());
        xaf_disc_binder_params(tail(names), al_wrap((idx + 1)), map_put(lifted, head(names), pname), cons(pname, params))
    }
}

/// Build a synthetic `,param` unquote node for inserting a macro parameter into a quasiquote template.
pub fn xaf_disc_unquote_param(name: Val) -> Val {
    vec![sym("quote"), ",", xaf_mk_sym_item(name), -1, -1, -1]
}

/// Replace holes and lifted binders with unquoted parameters across a list of template items.
pub fn xaf_disc_fill_holes_items(items: Val, h_to_p: Val, lifted: Val, acc: Val) -> Val {
    if items.is_none() {
        reverse(acc)
    } else {
        let nd2 = xaf_disc_fill_holes(xaf_item_node(head(items)), h_to_p, lifted);
        xaf_disc_fill_holes_items(tail(items), h_to_p, lifted, cons(xaf_mk_item(None, nd2, ""), acc))
    }
}

/// Substitute LGG holes and captured scoped binders with `,pN` / `,bN` unquotes to form a macro template.
pub fn xaf_disc_fill_holes(nd: Val, h_to_p: Val, lifted: Val) -> Val {
    if al_truthy(&(xaf_disc_is_hole_p(nd))) {
        xaf_disc_unquote_param(h_to_p.get(al_at(nd, 1)))
    } else if (al_truthy(&(xaf_is_gs_node_p(nd))) && lifted.contains_key(al_at(nd, 2))) {
        xaf_disc_unquote_param(lifted.get(al_at(nd, 2)))
    } else if (al_eq(al_at(nd, 0), sym("list")) && (!(xaf_list_head_low(nd) == "quote"))) {
        xaf_mk_list_node(xaf_disc_fill_holes_items(al_at(nd, 1), h_to_p, lifted, None), None)
    } else {
        nd
    }
}

/// Canonical renumbering of surviving auto-gensyms to v0#, v1#, ...
/// Renumber surviving auto-gensym binders inside `let`/`let*` headers to canonical `v0#`, `v1#`, ... order.
pub fn xaf_disc_renum_let_bnds(bitems: Val, outer_ren: Val, cur_ren: Val, gcnt: Val, seq_p: Val, acc: Val) -> Val {
    if bitems.is_none() {
        (reverse(acc), cur_ren, gcnt)
    } else {
        let bnd = xaf_item_node(head(bitems));
        if (al_eq(al_at(bnd, 0), sym("list")) && (xaf_list_len(al_at(bnd, 1)) == 2)) {
            let lhs = xaf_item_node(head(al_at(bnd, 1)));
            let rhs = xaf_item_node(head(tail(al_at(bnd, 1))));
            let eval_ren = (if al_truthy(&(seq_p)) { cur_ren } else { outer_ren });
            let (rhs2, g1) = xaf_disc_renum_gs(rhs, eval_ren, gcnt);
            if al_truthy(&(xaf_is_gs_node_p(lhs))) {
                let old = al_at(lhs, 2);
                let ngs = concat("v", g1.to_string(), "#");
                let lhs2 = vec![sym("atom"), ngs, ngs, -1, -1, -1, true];
                let nb = xaf_mk_list_node(vec![xaf_mk_item(None, lhs2, ""), xaf_mk_item(None, rhs2, "")], None);
                xaf_disc_renum_let_bnds(tail(bitems), outer_ren, map_put(cur_ren, old, ngs), al_wrap((g1 + 1)), seq_p, cons(xaf_mk_item(None, nb, ""), acc))
            } else {
                let nb = xaf_mk_list_node(vec![xaf_mk_item(None, lhs, ""), xaf_mk_item(None, rhs2, "")], None);
                xaf_disc_renum_let_bnds(tail(bitems), outer_ren, cur_ren, g1, seq_p, cons(xaf_mk_item(None, nb, ""), acc))
            }
        } else {
            xaf_disc_renum_let_bnds(tail(bitems), outer_ren, cur_ren, gcnt, seq_p, cons(head(bitems), acc))
        }
    }
}

/// Apply canonical auto-gensym renumbering across a list of template items.
pub fn xaf_disc_renum_items(items: Val, ren: Val, gcnt: Val, acc: Val) -> Val {
    if items.is_none() {
        (reverse(acc), gcnt)
    } else {
        let (nd2, g1) = xaf_disc_renum_gs(xaf_item_node(head(items)), ren, gcnt);
        xaf_disc_renum_items(tail(items), ren, g1, cons(xaf_mk_item(None, nd2, ""), acc))
    }
}

/// Renumber surviving auto-gensym parameters in `lambda`/`bind` headers to canonical `vN#` names.
pub fn xaf_disc_renum_params(items: Val, ren: Val, gcnt: Val, acc: Val) -> Val {
    if items.is_none() {
        (xaf_mk_list_node(reverse(acc), None), ren, gcnt)
    } else {
        let param = xaf_item_node(head(items));
        if al_truthy(&(xaf_is_gs_node_p(param))) {
            let gs = concat("v", gcnt.to_string(), "#");
            xaf_disc_renum_params(tail(items), map_put(ren, al_at(param, 2), gs), al_wrap((gcnt + 1)), cons(xaf_mk_sym_item(gs), acc))
        } else {
            xaf_disc_renum_params(tail(items), ren, gcnt, cons(head(items), acc))
        }
    }
}

/// Walk a template to canonically renumber remaining auto-gensyms in deterministic DFS order.
pub fn xaf_disc_renum_gs(nd: Val, ren: Val, gcnt: Val) -> Val {
    if (!xaf_unq_inner(nd).is_none()) {
        (nd, gcnt)
    } else if al_eq(al_at(nd, 0), sym("atom")) {
        if (al_truthy(&(xaf_is_gs_node_p(nd))) && ren.contains_key(al_at(nd, 2))) {
            let ngs = ren.get(al_at(nd, 2));
            (vec![sym("atom"), ngs, ngs, -1, -1, -1, true], gcnt)
        } else {
            (nd, gcnt)
        }
    } else if al_eq(al_at(nd, 0), sym("quote")) {
        (nd, gcnt)
    } else if al_eq(al_at(nd, 0), sym("list")) {
        let items = al_at(nd, 1);
        if items.is_none() {
            (nd, gcnt)
        } else {
            let hn = xaf_sym_low(xaf_item_node(head(items)));
            if (hn == "quote") {
                (nd, gcnt)
            } else if (((hn == "let") || (hn == "let*") || (hn == "par-let")) &&
                (xaf_list_len(items) >= 3) &&
                al_eq(al_at(xaf_item_node(head(tail(items))), 0), sym("list"))) {
                let (b2, ren2, g1) = xaf_disc_renum_let_bnds(al_at(xaf_item_node(head(tail(items))), 1), ren, ren, gcnt, (hn == "let*"), None);
                let (bd2, g2) = xaf_disc_renum_items(tail(tail(items)), ren2, g1, None);
                (xaf_mk_list_node(
                    cons(head(items), cons(xaf_mk_item(None, xaf_mk_list_node(b2, None), ""), bd2)),
                    None
                ), g2)
            } else if ((hn == "lambda") &&
                (xaf_list_len(items) >= 3) &&
                al_eq(al_at(xaf_item_node(head(tail(items))), 0), sym("list"))) {
                let (params, ren2, g1) = xaf_disc_renum_params(al_at(xaf_item_node(head(tail(items))), 1), ren, gcnt, None);
                let (lhdr, lbody) = xaf_skip_lambda_header(tail(tail(items)));
                let (body, g2) = xaf_disc_renum_items(lbody, ren2, g1, None);
                (xaf_mk_list_node(
                    cons(head(items), cons(xaf_mk_item(None, params, ""), xaf_append(lhdr, body))),
                    None
                ), g2)
            } else if (((hn == "mv-let") || (hn == "bind")) &&
                (xaf_list_len(items) >= 4) &&
                al_eq(al_at(xaf_item_node(head(tail(items))), 0), sym("list"))) {
                let (producer, g1) = xaf_disc_renum_gs(xaf_item_node(nth(2, items)), ren, gcnt);
                let (params, ren2, g2) = xaf_disc_renum_params(al_at(xaf_item_node(head(tail(items))), 1), ren, g1, None);
                let (body, g3) = xaf_disc_renum_items(tail(tail(tail(items))), ren2, g2, None);
                (xaf_mk_list_node(
                    cons(head(items), cons(xaf_mk_item(None, params, ""), cons(xaf_mk_item(None, producer, ""), body))),
                    None
                ), g3)
            } else {
                let (xs2, g1) = xaf_disc_renum_items(items, ren, gcnt, None);
                (xaf_mk_list_node(xs2, None), g1)
            }
        }
    } else {
        (nd, gcnt)
    }
}

/// Build a lookup map of a candidate template's declared parameter names.
pub fn xaf_disc_make_pset(params: Val, acc: Val) -> Val {
    if params.is_none() {
        acc
    } else {
        xaf_disc_make_pset(tail(params), map_put(acc, head(params), true))
    }
}

/// Certify a discovered `(params, tmpl)` pair using the same Tier 2 validator used by `--fold-macros`.
pub fn xaf_disc_validate_cand(params: Val, tmpl: Val) -> Val {
    let k = xaf_list_len(params);
    if ((k < 1) ||
        (k > 6) ||
        (!(al_eq(al_at(tmpl, 0), sym("list")))) ||
        (al_at(tmpl, 1)).is_none() ||
        al_truthy(&(xaf_t2_bad_tmpl_head_p(xaf_item_node(head(al_at(tmpl, 1))))))) {
        None
    } else {
        let pset = xaf_disc_make_pset(params, HashMap::new());
        let fctx0 = vec![
            HashMap::new(),
            None,
            HashMap::new(),
            HashMap::new(),
            None,
            HashMap::new(),
            HashMap::new(),
            None,
            HashMap::new()
        ];
        let (okt, used) = xaf_t2_validate_tmpl(tmpl, pset, None, HashMap::new(), fctx0);
        (if al_truthy(&(okt)) { xaf_t2_all_params_used_p(params, used) } else { None })
    }
}

/// Collect free literal symbols in a candidate template (for non-anaphoric check)
/// Collect free literal symbols from `let`/`let*` binding RHSs while adding LHS binders to template-local scope.
pub fn xaf_disc_tmpl_free_let_bnds(bitems: Val, outer_l: Val, cur_l: Val, seq_p: Val, acc: Val) -> Val {
    if bitems.is_none() {
        (cur_l, acc)
    } else {
        let bnd = xaf_item_node(head(bitems));
        if (al_eq(al_at(bnd, 0), sym("list")) && (xaf_list_len(al_at(bnd, 1)) == 2)) {
            let lhs = xaf_item_node(head(al_at(bnd, 1)));
            let rhs = xaf_item_node(head(tail(al_at(bnd, 1))));
            let acc1 = xaf_disc_tmpl_free_syms(rhs, (if al_truthy(&(seq_p)) { cur_l } else { outer_l }), acc);
            let bnm = xaf_bnd_lhs_sym(bnd);
            let cur_l2 = (if bnm.is_none() { cur_l } else { map_put(cur_l, bnm, true) });
            xaf_disc_tmpl_free_let_bnds(tail(bitems), outer_l, cur_l2, seq_p, acc1)
        } else {
            xaf_disc_tmpl_free_let_bnds(tail(bitems), outer_l, cur_l, seq_p, acc)
        }
    }
}

/// Accumulate free literal symbols across a list of template items.
pub fn xaf_disc_tmpl_free_items(items: Val, tloc: Val, acc: Val) -> Val {
    if items.is_none() {
        acc
    } else {
        xaf_disc_tmpl_free_items(tail(items), tloc, xaf_disc_tmpl_free_syms(xaf_item_node(head(items)), tloc, acc))
    }
}

/// Collect all free literal symbols in a candidate template to filter out anaphoric captures.
pub fn xaf_disc_tmpl_free_syms(nd: Val, tloc: Val, acc: Val) -> Val {
    if (!xaf_unq_inner(nd).is_none()) {
        acc
    } else if al_eq(al_at(nd, 0), sym("quote")) {
        acc
    } else if al_eq(al_at(nd, 0), sym("atom")) {
        if (al_truthy(&(xaf_is_sym_node(nd))) && (!al_truthy(&(xaf_is_gs_node_p(nd))))) {
            let low = al_at(nd, 2);
            if ((low == "nil") ||
                (low == "t") ||
                (al_at(low, 0) == 58) ||
                (al_at(low, 0) == 33) ||
                tloc.contains_key(low)) {
                acc
            } else {
                cons(low, acc)
            }
        } else {
            acc
        }
    } else if al_eq(al_at(nd, 0), sym("list")) {
        let items = al_at(nd, 1);
        if items.is_none() {
            acc
        } else {
            let hn = xaf_sym_low(xaf_item_node(head(items)));
            if (hn == "quote") {
                acc
            } else if (((hn == "let") || (hn == "let*") || (hn == "par-let")) &&
                (xaf_list_len(items) >= 3) &&
                al_eq(al_at(xaf_item_node(head(tail(items))), 0), sym("list"))) {
                let (tloc2, acc1) = xaf_disc_tmpl_free_let_bnds(al_at(xaf_item_node(head(tail(items))), 1), tloc, tloc, (hn == "let*"), acc);
                xaf_disc_tmpl_free_items(tail(tail(items)), tloc2, acc1)
            } else if ((hn == "lambda") &&
                (xaf_list_len(items) >= 3) &&
                al_eq(al_at(xaf_item_node(head(tail(items))), 0), sym("list"))) {
                let (_lhdr, lbody) = xaf_skip_lambda_header(tail(tail(items)));
                xaf_disc_tmpl_free_items(lbody, xaf_bind_params_map(al_at(xaf_item_node(head(tail(items))), 1), tloc), acc)
            } else if (((hn == "mv-let") || (hn == "bind")) &&
                (xaf_list_len(items) >= 4) &&
                al_eq(al_at(xaf_item_node(head(tail(items))), 0), sym("list"))) {
                let acc1 = xaf_disc_tmpl_free_syms(xaf_item_node(nth(2, items)), tloc, acc);
                xaf_disc_tmpl_free_items(tail(tail(tail(items))), xaf_bind_params_map(al_at(xaf_item_node(head(tail(items))), 1), tloc), acc1)
            } else {
                xaf_disc_tmpl_free_items(items, tloc, acc)
            }
        }
    } else {
        acc
    }
}

/// Test whether any free literal symbol in a template is shadowed by a site's lexical bindings.
pub fn xaf_disc_captures_bound_p(fsyms: Val, bound: Val) -> Val {
    if fsyms.is_none() {
        None
    } else if bound.contains_key(head(fsyms)) {
        true
    } else {
        xaf_disc_captures_bound_p(tail(fsyms), bound)
    }
}

/// Exact O(1) structural pre-filter on child 1 & child 2 of a template list.
/// Returns nil (wildcard) or #(list len head-low) / #(list-len len) / #(atom low).
pub fn xaf_disc_child_flt(tc: Val) -> Val {
    if (!xaf_unq_inner(tc).is_none()) {
        None
    } else if al_eq(al_at(tc, 0), sym("atom")) {
        if al_truthy(&(xaf_is_gs_node_p(tc))) {
            None
        } else {
            vec![sym("atom"), al_at(tc, 2)]
        }
    } else if al_eq(al_at(tc, 0), sym("list")) {
        let its = al_at(tc, 1);
        if its.is_none() {
            vec![sym("list-len"), 0]
        } else {
            let hd = xaf_item_node(head(its));
            if (xaf_unq_inner(hd).is_none() &&
                al_truthy(&(xaf_is_sym_node(hd))) &&
                (!al_truthy(&(xaf_is_gs_node_p(hd))))) {
                vec![sym("list"), xaf_list_len(its), al_at(hd, 2)]
            } else {
                vec![sym("list-len"), xaf_list_len(its)]
            }
        }
    } else {
        None
    }
}

/// Evaluate a precomputed O(1) structural child filter (`'atom`, `'list`, or `'list-len`) against a candidate CST child node.
pub fn xaf_disc_child_match_p(flt: Val, nc: Val) -> Val {
    if flt.is_none() {
        true
    } else {
        let fk = al_at(flt, 0);
        if al_eq(fk, sym("atom")) {
            (al_eq(al_at(nc, 0), sym("atom")) && (al_at(nc, 2) == al_at(flt, 1)))
        } else if al_eq(fk, sym("list")) {
            if al_eq(al_at(nc, 0), sym("list")) {
                {
                    let its = al_at(nc, 1);
                    if pairp(its) {
                        {
                            let hd = xaf_item_node(head(its));
                            if al_truthy(&(xaf_is_sym_node(hd))) {
                                ((al_at(hd, 2) == al_at(flt, 2)) && (xaf_list_len(its) == al_at(flt, 1)))
                            } else {
                                None
                            }
                        }
                    } else {
                        None
                    }
                }
            } else {
                None
            }
        } else {
            (al_eq(al_at(nc, 0), sym("list")) && (xaf_list_len(al_at(nc, 1)) == al_at(flt, 1)))
        }
    }
}

/// Apply child-1 and child-2 structural pre-filters to reject non-matching macro sites before running the full Tier 2 matcher.
pub fn xaf_disc_node_flt_ok(f1: Val, f2: Val, nd: Val) -> Val {
    let its = al_at(nd, 1);
    if al_truthy(&((if f1.is_none() { true } else { xaf_disc_child_match_p(f1, xaf_item_node(head(tail(its)))) }))) {
        (if f2.is_none() { true } else { xaf_disc_child_match_p(f2, xaf_item_node(nth(2, its))) })
    } else {
        None
    }
}

/// Count non-overlapping Tier 2 foldable matches and exact AST node savings across candidate sites.
pub fn xaf_disc_count_matches_loop(spec: Val, fsyms: Val, f1: Val, f2: Val, sites: Val, rem_cnt: Val, min_need: Val, cur_file: Val, skip_until: Val, cnt: Val, savings: Val) -> Val {
    if sites.is_none() {
        (cnt, savings)
    } else if (al_wrap((cnt + rem_cnt)) < min_need) {
        (0, 0)
    } else {
        let s = head(sites);
        let fidx = al_at(s, 0);
        let in_id = al_at(s, 1);
        let out_id = al_at(s, 2);
        let nd = al_at(s, 3);
        let bound = al_at(s, 4);
        let fctx = al_at(s, 5);
        let sk = (if (fidx == cur_file) { skip_until } else { -1 });
        if ((in_id <= sk) ||
            (!(al_truthy(&(xaf_disc_node_flt_ok(f1, f2, nd))))) ||
            al_truthy(&(xaf_disc_captures_bound_p(fsyms, bound)))) {
            xaf_disc_count_matches_loop(spec, fsyms, f1, f2, tail(sites), al_wrap((rem_cnt - 1)), min_need, fidx, sk, cnt, savings)
        } else {
            let (ok, call_nd, ncnt) = xaf_try_one_t2_core(spec, nd, bound, fctx, true, al_at(s, 7), al_at(s, 6), al_at(s, 8));
            if al_truthy(&(ok)) {
                let old_sz = (if (al_at(s, 8) > 0) { al_at(s, 8) } else { xaf_ast_node_count(nd) });
                xaf_disc_count_matches_loop(spec, fsyms, f1, f2, tail(sites), al_wrap((rem_cnt - 1)), min_need, fidx, out_id, al_wrap((cnt + 1)), al_wrap((savings + al_wrap((old_sz - ncnt)))))
            } else {
                xaf_disc_count_matches_loop(spec, fsyms, f1, f2, tail(sites), al_wrap((rem_cnt - 1)), min_need, fidx, sk, cnt, savings)
            }
        }
    }
}

/// Build the secondary site-index key (`:A:<atom>` or `:L:<len>:<head>`) from a template's child-1 filter to narrow candidate site lookups.
pub fn xaf_disc_tmpl_subkey(hak: Val, f1: Val) -> Val {
    if f1.is_none() {
        None
    } else if al_eq(al_at(f1, 0), sym("atom")) {
        concat(hak, ":A:", al_at(f1, 1))
    } else if al_eq(al_at(f1, 0), sym("list")) {
        concat(hak, ":L:", (al_at(f1, 1)).to_string(), ":", al_at(f1, 2))
    } else {
        None
    }
}

/// Measure true non-overlapping match count and AST savings for a candidate template using the Tier 2 matcher.
pub fn xaf_disc_count_matches(params: Val, tmpl: Val, site_idx: Val, min_need: Val) -> Val {
    let hak = xaf_disc_head_arity_key(tmpl);
    let tits = al_at(tmpl, 1);
    let f1 = (if pairp(tail(tits)) { xaf_disc_child_flt(xaf_item_node(head(tail(tits)))) } else { None });
    let subk = xaf_disc_tmpl_subkey(hak, f1);
    let ent = site_idx.get((if subk.is_none() { hak } else { subk }));
    if (ent.is_none() || (head(ent) < min_need) || al_truthy(&(xaf_has_internal_sym_loop(vec![tmpl])))) {
        (0, 0)
    } else {
        let tot = head(ent);
        let sites = tail(ent);
        let f1_chk = (if subk.is_none() { f1 } else { None });
        let f2 = if (pairp(tail(tits)) && pairp(tail(tail(tits)))) {
            xaf_disc_child_flt(xaf_item_node(nth(2, tits)))
        } else {
            None
        };
        let fsyms = xaf_disc_tmpl_free_syms(tmpl, HashMap::new(), None);
        let spec = vec!["__xaf_disc_cand__", "__xaf_disc_cand__", params, tmpl];
        xaf_disc_count_matches_loop(spec, fsyms, f1_chk, f2, sites, tot, min_need, -1, -1, 0, 0)
    }
}

/// Validate, deduplicate, and score a candidate template by MDL net node gain (`savings - def_overhead`).
pub fn xaf_disc_score_template(params: Val, tmpl: Val, site_idx: Val, min_gain: Val, scoped_p: Val, seen: Val, cands: Val) -> Val {
    if (!(al_truthy(&(xaf_disc_validate_cand(params, tmpl))))) {
        (seen, cands)
    } else {
        let canon = xaf_disc_canon_str(tmpl);
        if seen.contains_key(canon) {
            (seen, cands)
        } else {
            let seen2 = map_put(seen, canon, true);
            let arity = xaf_list_len(params);
            let tmpl_sz = xaf_ast_node_count(tmpl);
            let unit_savings = al_wrap((tmpl_sz - al_wrap((1 + arity))));
            let def_ov = al_wrap(((if al_truthy(&(scoped_p)) { 5 } else { 4 }) + al_wrap((arity + tmpl_sz))));
            if ((!al_truthy(&(scoped_p))) && (unit_savings <= 0)) {
                (seen2, cands)
            } else {
                let need_gain = al_wrap((min_gain + def_ov));
                let min_need = if (al_truthy(&(scoped_p)) || (need_gain <= 0)) {
                    3
                } else {
                    {
                        let ceil_m = al_wrap(al_div(al_wrap((need_gain + al_wrap((unit_savings - 1)))), unit_savings));
                        if (ceil_m > 3) {
                            ceil_m
                        } else {
                            3
                        }
                    }
                };
                let (matches, savings) = xaf_disc_count_matches(params, tmpl, site_idx, min_need);
                let gain = al_wrap(((if al_truthy(&(scoped_p)) { savings } else { al_wrap((matches * unit_savings)) }) - def_ov));
                if ((matches >= 3) && (gain >= min_gain)) {
                    (seen2, cons(vec![gain, matches, arity, tmpl_sz, canon, params, tmpl], cands))
                } else {
                    (seen2, cands)
                }
            }
        }
    }
}

/// Generalize a family of instances via LGG, collapse pure repeated holes, renumber gensyms, and score the candidate.
pub fn xaf_disc_eval_family(insts: Val, site_idx: Val, min_gain: Val, scoped_p: Val, seen: Val, cands: Val) -> Val {
    let (okl, tnd, hcnt) = xaf_disc_lgg_bucket(insts);
    if okl.is_none() {
        (seen, cands)
    } else {
        let (okp, pairs, captures) = xaf_disc_check_bucket_loop(tnd, insts, hcnt, true, xaf_disc_init_pure_map(0, hcnt, HashMap::new()), None, HashMap::new(), scoped_p);
        if okp.is_none() {
            (seen, cands)
        } else {
            let (oka, h_to_p, params) = xaf_disc_assign_params_loop(0, hcnt, pairs, HashMap::new(), 0, None);
            if oka.is_none() {
                (seen, cands)
            } else {
                let (lifted, binders) = xaf_disc_binder_params(map_keys(captures), 0, HashMap::new(), None);
                let tmpl0 = xaf_disc_fill_holes(tnd, h_to_p, lifted);
                let all_params = xaf_rev_append(binders, params);
                let (tmpl, gfin) = xaf_disc_renum_gs(tmpl0, HashMap::new(), 0);
                xaf_disc_score_template(all_params, tmpl, site_idx, min_gain, scoped_p, seen, cands)
            }
        }
    }
}

/// Use at most five evenly spaced seeds, including the endpoints. Each pair
/// proposes a template whose support is checked against all eligible sites.
pub fn xaf_disc_sample_seeds(insts: Val, last: Val, pos: Val, picked: Val, acc: Val) -> Val {
    if (picked == 5) {
        reverse(acc)
    } else if (pos == al_wrap(al_div(al_wrap((last * picked)), 4))) {
        xaf_disc_sample_seeds(tail(insts), last, al_wrap((pos + 1)), al_wrap((picked + 1)), cons(head(insts), acc))
    } else {
        xaf_disc_sample_seeds(tail(insts), last, al_wrap((pos + 1)), picked, acc)
    }
}

/// Propose pairwise higher-order templates between one seed and remaining seeds to overcome noisy buckets.
pub fn xaf_disc_eval_seed_pairs(seed: Val, rest: Val, site_idx: Val, min_gain: Val, seen: Val, cands: Val) -> Val {
    if rest.is_none() {
        (seen, cands)
    } else {
        let (seen2, cands2) = xaf_disc_eval_family(vec![seed, head(rest)], site_idx, min_gain, true, seen, cands);
        xaf_disc_eval_seed_pairs(seed, tail(rest), site_idx, min_gain, seen2, cands2)
    }
}

/// Evaluate all unordered pairs of sampled bucket seeds in higher-order discovery mode.
pub fn xaf_disc_eval_seeds(seeds: Val, site_idx: Val, min_gain: Val, seen: Val, cands: Val) -> Val {
    if tail(seeds).is_none() {
        (seen, cands)
    } else {
        let (seen2, cands2) = xaf_disc_eval_seed_pairs(head(seeds), tail(seeds), site_idx, min_gain, seen, cands);
        xaf_disc_eval_seeds(tail(seeds), site_idx, min_gain, seen2, cands2)
    }
}

/// Run template generalization and scoring over every skeleton bucket with at least 3 instances.
pub fn xaf_disc_eval_buckets(bkeys: Val, bmap: Val, site_idx: Val, min_gain: Val, scoped_p: Val, seen: Val, cands: Val) -> Val {
    if bkeys.is_none() {
        cands
    } else {
        let rinsts = bmap.get(head(bkeys));
        if (rinsts.is_none() || tail(rinsts).is_none() || tail(tail(rinsts)).is_none()) {
            xaf_disc_eval_buckets(tail(bkeys), bmap, site_idx, min_gain, scoped_p, seen, cands)
        } else {
            let insts = reverse(rinsts);
            let (seen2, cands2) = xaf_disc_eval_family(insts, site_idx, min_gain, scoped_p, seen, cands);
            if (al_truthy(&(scoped_p)) && pairp(tail(tail(tail(insts))))) {
                let size = xaf_list_len(insts);
                let seeds = if (size <= 5) {
                    insts
                } else {
                    xaf_disc_sample_seeds(insts, al_wrap((size - 1)), 0, 0, None)
                };
                let (seen3, cands3) = xaf_disc_eval_seeds(seeds, site_idx, min_gain, seen2, cands2);
                xaf_disc_eval_buckets(tail(bkeys), bmap, site_idx, min_gain, scoped_p, seen3, cands3)
            } else {
                xaf_disc_eval_buckets(tail(bkeys), bmap, site_idx, min_gain, scoped_p, seen2, cands2)
            }
        }
    }
}

/// Total order comparator ranking candidates by MDL gain DESC, match count DESC, then canonical string ASC.
pub fn xaf_disc_cand_better_p(a: Vec<Val>, b: Vec<Val>) -> bool {
    let ga = al_at(a, 0);
    let gb = al_at(b, 0);
    if (ga > gb) {
        true
    } else if (ga < gb) {
        None
    } else {
        let ma = al_at(a, 1);
        let mb = al_at(b, 1);
        if (ma > mb) {
            true
        } else if (ma < mb) {
            None
        } else {
            (xaf_disc_str_cmp(al_at(a, 4), al_at(b, 4)) < 0)
        }
    }
}

/// Split a list into two alternating halves for deterministic merge sort.
pub fn xaf_disc_split_loop<A>(xs: Vec<A>, left: Vec<A>, right: Vec<A>, toggle: bool) -> Val {
    if xs.is_none() {
        (left, right)
    } else if al_truthy(&(toggle)) {
        xaf_disc_split_loop(tail(xs), cons(head(xs), left), right, None)
    } else {
        xaf_disc_split_loop(tail(xs), left, cons(head(xs), right), true)
    }
}

/// Merge two sorted lists under a checked binary comparator.
pub fn xaf_disc_merge_loop<A>(xs: Vec<A>, ys: Vec<A>, cmp: XafCmp<A>, acc: Vec<A>) -> Vec<A> {
    if xs.is_none() {
        xaf_rev_append(acc, ys)
    } else if ys.is_none() {
        xaf_rev_append(acc, xs)
    } else if al_truthy(&(cmp(head(xs), head(ys)))) {
        xaf_disc_merge_loop(tail(xs), ys, cmp, cons(head(xs), acc))
    } else {
        xaf_disc_merge_loop(xs, tail(ys), cmp, cons(head(ys), acc))
    }
}

/// Generic deterministic merge sort parameterized by a checked binary comparator.
pub fn xaf_disc_merge_sort<A>(xs: Vec<A>, cmp: XafCmp<A>) -> Vec<A> {
    if (xs.is_none() || tail(xs).is_none()) {
        xs
    } else {
        let (l, r) = xaf_disc_split_loop(xs, None, None, true);
        xaf_disc_merge_loop(xaf_disc_merge_sort(l, cmp), xaf_disc_merge_sort(r, cmp), cmp, None)
    }
}

/// Deterministically merge-sort discovered macro candidates.
pub fn xaf_disc_sort_cands(xs: Vec<Vec<Val>>) -> Vec<Vec<Val>> {
    xaf_disc_merge_sort(xs, xaf_disc_cand_better_p)
}

/// Take the top-N highest-ranked items from a list.
pub fn xaf_disc_take_loop<A>(xs: Vec<A>, n: i64, acc: Vec<A>) -> Vec<A> {
    if (xs.is_none() || (n <= 0)) {
        reverse(acc)
    } else {
        xaf_disc_take_loop(tail(xs), al_wrap((n - 1)), cons(head(xs), acc))
    }
}

/// Format a macro parameter list as space-separated names.
pub fn xaf_disc_join_params(params: XafStrlist, acc: XafStrlist) -> String {
    if params.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let acc2 = (if acc.is_none() { vec![head(params)] } else { cons(head(params), cons(" ", acc)) });
        xaf_disc_join_params(tail(params), acc2)
    }
}

/// Allocate the next `<prefix><idx>` macro name unused anywhere in the input files.
pub fn xaf_disc_next_free_name(prefix: String, idx: i64, used: XafStrset) -> Val {
    let cand = concat(prefix, idx.to_string());
    let low = string_downcase(cand);
    if used.contains_key(low) {
        xaf_disc_next_free_name(prefix, al_wrap((idx + 1)), used)
    } else {
        (cand, al_wrap((idx + 1)), map_put(used, low, true))
    }
}

/// Pretty-print ranked macro candidates as ready-to-paste `(defmacro ...)` blocks with MDL stats.
pub fn xaf_disc_format_cands(cands: Val, prefix: Val, rank: Val, name_idx: Val, used: Val, acc: Val) -> Val {
    if cands.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let c = head(cands);
        let gain = al_at(c, 0);
        let matches = al_at(c, 1);
        let arity = al_at(c, 2);
        let tmpl_sz = al_at(c, 3);
        let params = al_at(c, 5);
        let tmpl = al_at(c, 6);
        let (mname, next_idx, used2) = xaf_disc_next_free_name(prefix, name_idx, used);
        let pstr = xaf_disc_join_params(params, None);
        let qq_nd = vec![sym("quote"), "`", xaf_mk_item(None, tmpl, ""), -1, -1, -1];
        let body_s = xaf_emit_node("", qq_nd, 2);
        let block = concat("\n\n;; [", rank.to_string(), "] gain=", gain.to_string(), " matches=", matches.to_string(), " arity=", arity.to_string(), " tmpl_nodes=", tmpl_sz.to_string(), "\n(defmacro ", mname, " (", pstr, ")\n  ", body_s, ")");
        xaf_disc_format_cands(tail(cands), prefix, al_wrap((rank + 1)), next_idx, used2, cons(block, acc))
    }
}

/// End-to-end macro discovery pipeline over `(path . src)` pairs returning formatted `defmacro` suggestions.
pub fn xaf_discover_sources(src_pairs: Vec<(String, String)>, dcfg: Vec<Val>) -> Val {
    let prefix = al_vec_get_or(dcfg, 1, "auto-mac-");
    let min_gain = al_vec_get_or(dcfg, 2, 25);
    let max_cnt = al_vec_get_or(dcfg, 3, 15);
    let scoped_p = al_vec_get_or(dcfg, 4, None);
    if (!al_truthy(&(xaf_disc_valid_prefix_p(prefix)))) {
        (None, concat("alien-fmt: invalid --discover-prefix: ", prefix), None)
    } else {
        let (ok, sites, used) = xaf_disc_parse_all_files(src_pairs, 0, None, HashMap::new());
        if ok.is_none() {
            (None, sites, None)
        } else {
            let (site_idx, bmap, bkeys) = xaf_disc_index_sites(sites, scoped_p, HashMap::new(), HashMap::new(), None);
            let raw_cands = xaf_disc_eval_buckets(bkeys, bmap, site_idx, min_gain, scoped_p, HashMap::new(), None);
            let sorted = xaf_disc_sort_cands(raw_cands);
            let top = xaf_disc_take_loop(sorted, max_cnt, None);
            let mode = (if al_truthy(&(scoped_p)) { "--discover-higher-order" } else { "--discover-macros" });
            let hdr = concat(";; alien-fmt ", mode, ": ", xaf_list_len(top).to_string(), " candidate(s) (files=", xaf_list_len(src_pairs).to_string(), " min_gain=", min_gain.to_string(), " max=", max_cnt.to_string(), ")");
            let out = concat(hdr, xaf_disc_format_cands(top, prefix, 1, 1, used, None));
            (true, out, top)
        }
    }
}

/// Read all input file paths into `(path . content)` pairs for multi-file macro discovery, failing cleanly on I/O errors.
// !caps: (!fs-ro !try)
pub fn xaf_disc_read_files(files: XafStrlist, acc: Vec<(String, String)>) -> Val {
    if files.is_none() {
        (true, reverse(acc))
    } else {
        let path = head(files);
        let (rok, src) = xaf_read_source_safe(path);
        if rok.is_none() {
            (None, src)
        } else {
            xaf_disc_read_files(tail(files), cons(cons(path, src), acc))
        }
    }
}

/// CLI runner for `--discover-macros` / `--discover-higher-order` that reads files and prints candidates.
// !caps: (!io !fs-ro !try)
pub fn xaf_discover_files(files: XafStrlist, dcfg: Vec<Val>) -> i64 {
    let (rok, src_pairs) = xaf_disc_read_files(files, None);
    if rok.is_none() {
        print_err(concat("alien-fmt: ", src_pairs));
        1
    } else {
        let (ok, out, top) = xaf_discover_sources(src_pairs, dcfg);
        if ok.is_none() {
            print_err(out);
            1
        } else {
            print(out);
            0
        }
    }
}

