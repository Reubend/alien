// [Alien pure view (rust) | 36 fns, 0 structs | 4 effectful]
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

/// True when CST node `nd` is a `(record ...)` pattern list.
pub fn xaf_t18_rec_pat_p(nd: Val) -> bool {
    (
        al_eq(al_at(nd, 0), sym("list")) &&
        (pairp(al_at(nd, 1)) && (xaf_sym_low(xaf_item_node(head(al_at(nd, 1)))) == "record"))
    )
}

/// True when CST node `nd` is a `(: ...)` type pattern list.
pub fn xaf_t18_ty_pat_p(nd: Val) -> bool {
    (
        al_eq(al_at(nd, 0), sym("list")) &&
        (pairp(al_at(nd, 1)) && (xaf_sym_low(xaf_item_node(head(al_at(nd, 1)))) == ":"))
    )
}

/// True when CST node `nd` is the keyword symbol `:opt`.
// local
fn xaf_t18_opt_kw_p(nd: Val) -> bool {
    (xaf_sym_low(nd) == ":opt")
}

/// Lowercase variable name bound by a record pun key `:host` -> `"host"`, or nil for `:_`/`:t`/`:nil`.
pub fn xaf_t18_pun_low(nd: Val) -> Val {
    let k = xaf_sym_low(nd);
    if (!al_truthy(&(xaf_t15_kw_sym_p(k)))) {
        None
    } else {
        let b = (&k[1..k.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
        if ((b == "_") || (b == "t") || (b == "nil")) {
            None
        } else {
            b
        }
    }
}

/// True when `s` is a valid non-nil, non-t, non-keyword binder name.
// local
fn xaf_t18_valid_binder_p(s: Val) -> bool {
    (
        stringp(s) &&
        (
            (s.len() > 0) &&
            ((!(s == "_")) && ((!(s == "nil")) && ((!(s == "t")) && (!al_truthy(&(xaf_t15_kw_sym_p(s)))))))
        )
    )
}

/// Adds all variables bound by a `(record ...)` pattern's field items into `bound` (puns, subpats, default binders).
pub fn xaf_t18_bind_rec_pat_vars(args: Val, bound: Val) -> Val {
    if args.is_none() {
        bound
    } else {
        let nd = xaf_item_node(head(args));
        xaf_t18_bind_rec_pat_vars(tail(args), if (!(al_eq(al_at(nd, 0), sym("list")))) {
            bound
        } else {
            {
                let xs = al_at(nd, 1);
                let n = xaf_list_len(xs);
                if (n == 1) {
                    let p = xaf_t18_pun_low(xaf_item_node(head(xs)));
                    if p.is_none() {
                        bound
                    } else {
                        map_put(bound, p, true)
                    }
                } else if ((n == 2) && (!al_truthy(&(xaf_t18_opt_kw_p(xaf_item_node(head(tail(xs)))))))) {
                    xaf_bind_pat_vars(xaf_item_node(head(tail(xs))), bound)
                } else if ((n == 3) && al_truthy(&(xaf_t18_opt_kw_p(xaf_item_node(head(tail(xs))))))) {
                    xaf_bind_pat_vars(xaf_item_node(nth(2, xs)), bound)
                } else if ((n == 4) && al_truthy(&(xaf_t18_opt_kw_p(xaf_item_node(head(tail(xs))))))) {
                    let b = xaf_sym_low(xaf_item_node(nth(2, xs)));
                    if al_truthy(&(xaf_t18_valid_binder_p(b))) {
                        map_put(bound, b, true)
                    } else {
                        bound
                    }
                } else {
                    bound
                }
            }
        })
    }
}

/// Removes all variables bound by a `(record ...)` pattern's field items from alpha-renaming map `rmap`.
pub fn xaf_t18_del_rec_pat_vars(args: Val, rmap: Val) -> Val {
    if args.is_none() {
        rmap
    } else {
        let nd = xaf_item_node(head(args));
        xaf_t18_del_rec_pat_vars(tail(args), if (!(al_eq(al_at(nd, 0), sym("list")))) {
            rmap
        } else {
            {
                let xs = al_at(nd, 1);
                let n = xaf_list_len(xs);
                if (n == 1) {
                    let p = xaf_t18_pun_low(xaf_item_node(head(xs)));
                    if p.is_none() {
                        rmap
                    } else {
                        xaf_disc_del_if_has(rmap, p)
                    }
                } else if ((n == 2) && (!al_truthy(&(xaf_t18_opt_kw_p(xaf_item_node(head(tail(xs)))))))) {
                    xaf_disc_del_pat_vars(xaf_item_node(head(tail(xs))), rmap)
                } else if ((n == 3) && al_truthy(&(xaf_t18_opt_kw_p(xaf_item_node(head(tail(xs))))))) {
                    xaf_disc_del_pat_vars(xaf_item_node(nth(2, xs)), rmap)
                } else if ((n == 4) && al_truthy(&(xaf_t18_opt_kw_p(xaf_item_node(head(tail(xs))))))) {
                    let b = xaf_sym_low(xaf_item_node(nth(2, xs)));
                    if al_truthy(&(xaf_t18_valid_binder_p(b))) {
                        xaf_disc_del_if_has(rmap, b)
                    } else {
                        rmap
                    }
                } else {
                    rmap
                }
            }
        })
    }
}

/// Marks rewrite targets (`t`, `cond`, `and`, `or`, `->>`, `let*`) shadowed by record puns inside `pat-nd`.
pub fn xaf_t18_bind_pat_pun_specials(pat_nd: Val, bound: Val) -> Val {
    let pv = xaf_bind_pat_vars(pat_nd, HashMap::new());
    xaf_t18_copy_specials(vec!["t", "cond", "and", "or", "->>", "let*"], pv, bound)
}

/// Helper copying shadowed rewrite-target names from `pv` into `bound`.
// local
fn xaf_t18_copy_specials(names: XafStrlist, pv: Val, bound: Val) -> Val {
    if names.is_none() {
        bound
    } else {
        xaf_t18_copy_specials(tail(names), pv, (if pv.contains_key(head(names)) { map_put(bound, head(names), true) } else { bound }))
    }
}

/// Construct a rebuilt record pattern CST node tagged `'type-rec` (reuses the 88-col inline/per-field emitter).
// local
fn xaf_t18_mk_rec_pat_node(items: Val, trail: Val) -> Val {
    vec![sym("list"), items, trail, -1, -1, -1, sym("type-rec")]
}

/// Construct a rebuilt type pattern CST node tagged `'t18-ty-pat` so the emitter keeps `(: p T)` on one line.
// local
fn xaf_t18_mk_ty_pat_node(items: Val, trail: Val) -> Val {
    vec![sym("list"), items, trail, -1, -1, -1, sym("t18-ty-pat")]
}

/// Construct a rebuilt binding-form CST node tagged `'t18-bind-form`.
// local
fn xaf_t18_mk_bind_form_node(items: Val, trail: Val) -> Val {
    vec![sym("list"), items, trail, -1, -1, -1, sym("t18-bind-form")]
}

/// True when untouched CST list `nd` spans multiple lines and carries no comments or trailing trivia.
// local
fn xaf_t18_multiline_no_cmt_p(nd: Val, src: Val) -> bool {
    let st = xaf_node_start(nd);
    if (st >= 0) {
        if (!src.is_none()) {
            {
                let nl = bytes_find_byte(src, st, 10);
                (
                    (nl >= 0) &&
                    (
                        (nl < xaf_node_end(nd)) &&
                        (
                            (al_at(nd, 2)).is_none() &&
                            (!(al_truthy(&(xaf_any_p(
                                al_at(nd, 1),
                                (|it| {
                                    xaf_item_has_cmts_p(it)
                                })
                            )))))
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
}

/// Transform one field pattern item inside `(record ...)`: recurse into `(:k p)`/`(:k :opt p)` sub-patterns
/// and transform `(:k :opt x dflt)` defaults as expressions in enclosing `bound`.
// local
fn xaf_t18_xform_rec_fpat(it: Val, bound: Val, flags: Val) -> Val {
    let nd = xaf_item_node(it);
    if (!(al_eq(al_at(nd, 0), sym("list")))) {
        (None, it)
    } else {
        let xs = al_at(nd, 1);
        let n = xaf_list_len(xs);
        if ((n == 2) && (!al_truthy(&(xaf_t18_opt_kw_p(xaf_item_node(head(tail(xs)))))))) {
            let (chg, p2) = xaf_t18_xform_pat(xaf_item_node(head(tail(xs))), bound, flags);
            if al_truthy(&(chg)) {
                (true, xaf_item_with_node(
                    it,
                    xaf_mk_list_node(vec![head(xs), xaf_item_with_node(head(tail(xs)), p2)], al_at(nd, 2))
                ))
            } else {
                (None, it)
            }
        } else if ((n == 3) && al_truthy(&(xaf_t18_opt_kw_p(xaf_item_node(head(tail(xs))))))) {
            let (chg, p2) = xaf_t18_xform_pat(xaf_item_node(nth(2, xs)), bound, flags);
            if al_truthy(&(chg)) {
                (true, xaf_item_with_node(
                    it,
                    xaf_mk_list_node(vec![head(xs), head(tail(xs)), xaf_item_with_node(nth(2, xs), p2)], al_at(nd, 2))
                ))
            } else {
                (None, it)
            }
        } else if ((n == 4) && al_truthy(&(xaf_t18_opt_kw_p(xaf_item_node(head(tail(xs))))))) {
            let (chg, d2) = xaf_xform_node(xaf_item_node(nth(3, xs)), bound, flags);
            if al_truthy(&(chg)) {
                (true, xaf_item_with_node(
                    it,
                    xaf_mk_list_node(
                        vec![head(xs), head(tail(xs)), nth(2, xs), xaf_item_with_node(nth(3, xs), d2)],
                        al_at(nd, 2)
                    )
                ))
            } else {
                (None, it)
            }
        } else {
            (None, it)
        }
    }
}

/// Transform every field pattern of a `(record ...)` pattern argument list.
// local
fn xaf_t18_xform_rec_fpats(args: Val, bound: Val, flags: Val, acc: Val, any_chg: Val) -> Val {
    if args.is_none() {
        (any_chg, reverse(acc))
    } else {
        let (chg, it2) = xaf_t18_xform_rec_fpat(head(args), bound, flags);
        xaf_t18_xform_rec_fpats(tail(args), bound, flags, cons(it2, acc), (if al_truthy(&(any_chg)) { any_chg } else { chg }))
    }
}

/// Transform a sub-pattern list (for `cons`, `list`, `vec`, `or`, struct, and variant patterns).
// local
fn xaf_t18_xform_pat_items(xs: Val, bound: Val, flags: Val, acc: Val, any_chg: Val) -> Val {
    if xs.is_none() {
        (any_chg, reverse(acc))
    } else {
        let it = head(xs);
        let (chg, nd2) = xaf_t18_xform_pat(xaf_item_node(it), bound, flags);
        xaf_t18_xform_pat_items(tail(xs), bound, flags, cons((if al_truthy(&(chg)) { xaf_item_with_node(it, nd2) } else { it }), acc), (if al_truthy(&(any_chg)) { any_chg } else { chg }))
    }
}

/// Transform a match pattern CST node: wrap long `(record ...)` patterns, keep `(: p T)` on one line,
/// format types inside `(: p T)` via `xaf-xform-type-node`, and format defaults as expressions in enclosing `bound`.
pub fn xaf_t18_xform_pat(pat_nd: Val, bound: Val, flags: Val) -> Val {
    if (!(al_eq(al_at(pat_nd, 0), sym("list")))) {
        (None, pat_nd)
    } else {
        let items = al_at(pat_nd, 1);
        if items.is_none() {
            (None, pat_nd)
        } else {
            let hn = xaf_sym_low(xaf_item_node(head(items)));
            let src = bound.get("__xaf_src__");
            if ((hn == "quote") || (hn == "__xa_vec_lit")) {
                (None, pat_nd)
            } else if (hn == "record") {
                let args = tail(items);
                let (chg, args2) = xaf_t18_xform_rec_fpats(args, bound, flags, None, None);
                let wrap_p = if (!al_truthy(&(chg))) {
                    if pairp(args) {
                        (if pairp(tail(args)) { xaf_node_over_col_p(pat_nd, src, 88) } else { None })
                    } else {
                        None
                    }
                } else {
                    None
                };
                if (al_truthy(&(chg)) || al_truthy(&(wrap_p))) {
                    (true, xaf_t18_mk_rec_pat_node(cons(head(items), (if al_truthy(&(chg)) { args2 } else { args })), al_at(pat_nd, 2)))
                } else {
                    (None, pat_nd)
                }
            } else if ((hn == ":") && (xaf_list_len(items) == 3)) {
                let (chg1, p2) = xaf_t18_xform_pat(xaf_item_node(head(tail(items))), bound, flags);
                let (chg2, t2) = xaf_xform_type_node(xaf_item_node(nth(2, items)), bound, flags);
                let join_p = xaf_t18_multiline_no_cmt_p(pat_nd, src);
                if (al_truthy(&(chg1)) || al_truthy(&(chg2)) || al_truthy(&(join_p))) {
                    (true, xaf_t18_mk_ty_pat_node(vec![
                        head(items),
                        (if al_truthy(&(chg1)) { xaf_item_with_node(head(tail(items)), p2) } else { head(tail(items)) }),
                        (if al_truthy(&(chg2)) { xaf_item_with_node(nth(2, items), t2) } else { nth(2, items) })
                    ], al_at(pat_nd, 2)))
                } else {
                    (None, pat_nd)
                }
            } else {
                let (chg, subs2) = xaf_t18_xform_pat_items(tail(items), bound, flags, None, None);
                if al_truthy(&(chg)) {
                    (true, xaf_mk_list_node(cons(head(items), subs2), al_at(pat_nd, 2)))
                } else {
                    (None, pat_nd)
                }
            }
        }
    }
}

/// Transform `if-some`/`when-some` bindings sequentially, returning `(values chg new-bnds-nd final-bound)`.
// local
fn xaf_t18_xform_some_bnds(bnds_nd: Val, bound: Val, flags: Val) -> Val {
    if (!(al_eq(al_at(bnds_nd, 0), sym("list")) && pairp(al_at(bnds_nd, 1)))) {
        (None, bnds_nd, bound)
    } else {
        let xs = al_at(bnds_nd, 1);
        let first_nd = xaf_item_node(head(xs));
        if al_truthy(&(xaf_is_sym_node(first_nd))) {
            if (xaf_list_len(xs) == 2) {
                let (chg, e2) = xaf_xform_node(xaf_item_node(head(tail(xs))), bound, flags);
                let b2 = map_put(bound, al_at(first_nd, 2), true);
                if al_truthy(&(chg)) {
                    (true, xaf_mk_list_node(vec![head(xs), xaf_item_with_node(head(tail(xs)), e2)], al_at(bnds_nd, 2)), b2)
                } else {
                    (None, bnds_nd, b2)
                }
            } else {
                (None, bnds_nd, bound)
            }
        } else {
            let (chg, xs2, b2) = xaf_t18_xform_some_bnds_loop(xs, bound, flags, None, None);
            if al_truthy(&(chg)) {
                (true, xaf_mk_list_node(xs2, al_at(bnds_nd, 2)), b2)
            } else {
                (None, bnds_nd, b2)
            }
        }
    }
}

/// Helper transforming multi-binding `((x e) ((y T) e2) ...)` sequentially.
// local
fn xaf_t18_xform_some_bnds_loop(xs: Val, bound: Val, flags: Val, acc: Val, any_chg: Val) -> Val {
    if xs.is_none() {
        (any_chg, reverse(acc), bound)
    } else {
        let bi = head(xs);
        let bnd = xaf_item_node(bi);
        if (al_eq(al_at(bnd, 0), sym("list")) && (xaf_list_len(al_at(bnd, 1)) == 2)) {
            let lhs_it = head(al_at(bnd, 1));
            let rhs_it = head(tail(al_at(bnd, 1)));
            let lhs_nd = xaf_item_node(lhs_it);
            let vname = (if al_truthy(&(xaf_is_sym_node(lhs_nd))) { al_at(lhs_nd, 2) } else { (if (al_eq(al_at(lhs_nd, 0), sym("list")) && (xaf_list_len(al_at(lhs_nd, 1)) == 2)) { xaf_sym_low(xaf_item_node(head(al_at(lhs_nd, 1)))) } else { None }) });
            let (tchg, lhs2) = if (al_eq(al_at(lhs_nd, 0), sym("list")) && (xaf_list_len(al_at(lhs_nd, 1)) == 2)) {
    {
        let (tc, ty2) = xaf_xform_type_node(xaf_item_node(head(tail(al_at(lhs_nd, 1)))), bound, flags);
        if al_truthy(&(tc)) {
            (true, xaf_mk_list_node(
                vec![head(al_at(lhs_nd, 1)), xaf_item_with_node(head(tail(al_at(lhs_nd, 1))), ty2)],
                al_at(lhs_nd, 2)
            ))
        } else {
            (None, lhs_nd)
        }
    }
} else {
    (None, lhs_nd)
};
            let (echg, rhs2) = xaf_xform_node(xaf_item_node(rhs_it), bound, flags);
            let chg = (if al_truthy(&(tchg)) { tchg } else { echg });
            let bi2 = if al_truthy(&(chg)) {
                xaf_item_with_node(
                    bi,
                    xaf_mk_list_node(
                        vec![
                            (if al_truthy(&(tchg)) { xaf_item_with_node(lhs_it, lhs2) } else { lhs_it }),
                            (if al_truthy(&(echg)) { xaf_item_with_node(rhs_it, rhs2) } else { rhs_it })
                        ],
                        al_at(bnd, 2)
                    )
                )
            } else {
                bi
            };
            let b2 = (if al_truthy(&(xaf_t18_valid_binder_p(vname))) { map_put(bound, vname, true) } else { bound });
            xaf_t18_xform_some_bnds_loop(tail(xs), b2, flags, cons(bi2, acc), (if al_truthy(&(any_chg)) { any_chg } else { chg }))
        } else {
            xaf_t18_xform_some_bnds_loop(tail(xs), bound, flags, cons(bi, acc), any_chg)
        }
    }
}

/// Transform `if-some`, `when-some`, `if-match`, or `when-match` with exact binder scoping.
pub fn xaf_t18_xform_form(nd: Val, hn: String, items: Val, bound: Val, flags: Val) -> Val {
    let n = xaf_list_len(items);
    let src = bound.get("__xaf_src__");
    if (((hn == "if-some") || (hn == "when-some")) && (n >= 3)) {
        let is_if = (hn == "if-some");
        let (chg1, bnds2, b2) = xaf_t18_xform_some_bnds(xaf_item_node(head(tail(items))), bound, flags);
        if (al_truthy(&(is_if)) && (n == 4)) {
            let (chg2, t2) = xaf_xform_node(xaf_item_node(nth(2, items)), b2, flags);
            let (chg3, e2) = xaf_xform_node(xaf_item_node(nth(3, items)), bound, flags);
            let any = if al_truthy(&(chg1)) {
                chg1
            } else {
                if al_truthy(&(chg2)) {
                    chg2
                } else {
                    (if al_truthy(&(chg3)) { chg3 } else { xaf_node_over_col_p(nd, src, 80) })
                }
            };
            if al_truthy(&(any)) {
                (true, xaf_t18_mk_bind_form_node(vec![
                    head(items),
                    if al_truthy(&(chg1)) {
                        xaf_item_with_node(head(tail(items)), bnds2)
                    } else {
                        head(tail(items))
                    },
                    (if al_truthy(&(chg2)) { xaf_item_with_node(nth(2, items), t2) } else { nth(2, items) }),
                    (if al_truthy(&(chg3)) { xaf_item_with_node(nth(3, items), e2) } else { nth(3, items) })
                ], al_at(nd, 2)))
            } else {
                (None, nd)
            }
        } else {
            let (chg2, bd2) = xaf_xform_items(tail(tail(items)), b2, flags);
            let any = if al_truthy(&(chg1)) {
                chg1
            } else {
                (if al_truthy(&(chg2)) { chg2 } else { xaf_node_over_col_p(nd, src, 80) })
            };
            if al_truthy(&(any)) {
                (true, xaf_t18_mk_bind_form_node(cons(
                    head(items),
                    cons(
                        if al_truthy(&(chg1)) {
                            xaf_item_with_node(head(tail(items)), bnds2)
                        } else {
                            head(tail(items))
                        },
                        bd2
                    )
                ), al_at(nd, 2)))
            } else {
                (None, nd)
            }
        }
    } else if (((hn == "if-match") || (hn == "when-match")) && (n >= 4)) {
        let is_if = (hn == "if-match");
        let pat_it = head(tail(items));
        let pat_nd = xaf_item_node(pat_it);
        let b1 = xaf_bind_pat_specials(pat_nd, bound);
        let b2 = xaf_bind_pat_vars(pat_nd, b1);
        let (chg1, p2) = xaf_t18_xform_pat(pat_nd, bound, flags);
        let (chg2, e2) = xaf_xform_node(xaf_item_node(nth(2, items)), bound, flags);
        if (al_truthy(&(is_if)) && (n == 5)) {
            let (chg3, t2) = xaf_xform_node(xaf_item_node(nth(3, items)), b2, flags);
            let (chg4, el2) = xaf_xform_node(xaf_item_node(nth(4, items)), bound, flags);
            let any = if al_truthy(&(chg1)) {
                chg1
            } else {
                if al_truthy(&(chg2)) {
                    chg2
                } else {
                    if al_truthy(&(chg3)) {
                        chg3
                    } else {
                        (if al_truthy(&(chg4)) { chg4 } else { xaf_node_over_col_p(nd, src, 80) })
                    }
                }
            };
            if al_truthy(&(any)) {
                (true, xaf_t18_mk_bind_form_node(vec![
                    head(items),
                    (if al_truthy(&(chg1)) { xaf_item_with_node(pat_it, p2) } else { pat_it }),
                    (if al_truthy(&(chg2)) { xaf_item_with_node(nth(2, items), e2) } else { nth(2, items) }),
                    (if al_truthy(&(chg3)) { xaf_item_with_node(nth(3, items), t2) } else { nth(3, items) }),
                    (if al_truthy(&(chg4)) { xaf_item_with_node(nth(4, items), el2) } else { nth(4, items) })
                ], al_at(nd, 2)))
            } else {
                (None, nd)
            }
        } else {
            let (chg3, bd2) = xaf_xform_items(tail(tail(tail(items))), b2, flags);
            let any = if al_truthy(&(chg1)) {
                chg1
            } else {
                if al_truthy(&(chg2)) {
                    chg2
                } else {
                    (if al_truthy(&(chg3)) { chg3 } else { xaf_node_over_col_p(nd, src, 80) })
                }
            };
            if al_truthy(&(any)) {
                (true, xaf_t18_mk_bind_form_node(cons(
                    head(items),
                    cons(
                        (if al_truthy(&(chg1)) { xaf_item_with_node(pat_it, p2) } else { pat_it }),
                        cons((if al_truthy(&(chg2)) { xaf_item_with_node(nth(2, items), e2) } else { nth(2, items) }), bd2)
                    )
                ), al_at(nd, 2)))
            } else {
                (None, nd)
            }
        }
    } else {
        xaf_xform_call_default(nd, items, bound, flags)
    }
}

/// Pretty-print a `(: p T)` type pattern on one line whenever comments permit.
pub fn xaf_t18_emit_ty_pat(src: Val, nd: Val, hd_s: Val, args: Val, trail: Val, col: Val) -> Val {
    let inl = if (trail.is_none() && (!al_truthy(&(xaf_has_nl(hd_s))))) {
        xaf_try_emit_inline_args(src, args, (col + 1 + hd_s.len()), -1, None)
    } else {
        None
    };
    if (!inl.is_none()) {
        concat("(", hd_s, inl, ")")
    } else {
        xaf_emit_list_default(src, nd, hd_s, args, trail, col)
    }
}

/// Pretty-print `if-some`/`when-some`/`if-match`/`when-match`: inline if <= 80 cols, else header + indented body.
pub fn xaf_t18_emit_bind_form(src: Val, nd: Val, hd_s: Val, hn: String, args: Val, trail: Val, col: Val) -> Val {
    let inl = if (trail.is_none() && (!al_truthy(&(xaf_has_nl(hd_s))))) {
        xaf_try_emit_inline_args(src, args, (col + 1 + hd_s.len()), 79, None)
    } else {
        None
    };
    if ((!inl.is_none()) && ((col + 2 + hd_s.len() + inl.len()) <= 80)) {
        concat("(", hd_s, inl, ")")
    } else if ((hn == "if-some") || (hn == "when-some")) {
        let a0_it = head(args);
        let a0_s = if xaf_item_triv(a0_it).is_none() {
            xaf_try_emit_item_single(src, a0_it, (col + 2 + hd_s.len()), 75, true)
        } else {
            None
        };
        if ((!a0_s.is_none()) && ((col + 3 + hd_s.len() + a0_s.len()) <= 76)) {
            let rest_s = xaf_emit_lines_loop(src, tail(args), al_wrap((col + 2)), None);
            xaf_emit_close(concat("(", hd_s, " ", a0_s, "\n", rest_s), trail, al_wrap((col + 2)))
        } else {
            xaf_emit_close(
                concat("(", hd_s, "\n", xaf_emit_lines_loop(src, args, al_wrap((col + 2)), None)),
                trail,
                al_wrap((col + 2))
            )
        }
    } else {
        let p_it = head(args);
        let e_it = head(tail(args));
        let p_col = (col + 2 + hd_s.len());
        let p_s = if xaf_item_triv(p_it).is_none() {
            xaf_try_emit_item_single(src, p_it, p_col, 80, true)
        } else {
            None
        };
        let e_col = (if p_s.is_none() { 0 } else { (col + 3 + hd_s.len() + p_s.len()) });
        let e_s = if ((!p_s.is_none()) &&
                xaf_item_triv(e_it).is_none() &&
                (xaf_item_eol(p_it).len() == 0) &&
                (!al_truthy(&(xaf_has_trailing_line_cmt(p_s))))) {
            xaf_try_emit_item_single(src, e_it, e_col, 80, true)
        } else {
            None
        };
        if ((!e_s.is_none()) && (al_wrap((e_col + e_s.len())) <= 80)) {
            let rest_s = xaf_emit_lines_loop(src, tail(tail(args)), al_wrap((col + 2)), None);
            xaf_emit_close(concat("(", hd_s, " ", p_s, " ", e_s, "\n", rest_s), trail, al_wrap((col + 2)))
        } else if ((!p_s.is_none()) && ((col + 3 + hd_s.len() + p_s.len()) <= 76)) {
            xaf_emit_close(
                concat("(", hd_s, " ", p_s, "\n", xaf_emit_lines_loop(src, tail(args), al_wrap((col + 2)), None)),
                trail,
                al_wrap((col + 2))
            )
        } else {
            xaf_emit_close(
                concat("(", hd_s, "\n", xaf_emit_lines_loop(src, args, al_wrap((col + 2)), None)),
                trail,
                al_wrap((col + 2))
            )
        }
    }
}

/// Alpha-normalizes record default expressions inside `pat` under enclosing `rmap`, stripping non-default spans.
pub fn xaf_t18_disc_alpha_pat(pat: Val, rmap: Val, used_orig: Val, gcnt: Val) -> Val {
    if (!(al_eq(al_at(pat, 0), sym("list")))) {
        (xaf_disc_strip_spans(pat), used_orig, gcnt)
    } else {
        let items = al_at(pat, 1);
        if items.is_none() {
            (xaf_disc_strip_spans(pat), used_orig, gcnt)
        } else {
            let hn = xaf_sym_low(xaf_item_node(head(items)));
            if ((hn == "quote") || (hn == "__xa_vec_lit")) {
                (xaf_disc_strip_spans(pat), used_orig, gcnt)
            } else if ((hn == ":") && (xaf_list_len(items) == 3)) {
                let (p2, u1, g1) = xaf_t18_disc_alpha_pat(xaf_item_node(head(tail(items))), rmap, used_orig, gcnt);
                (xaf_mk_list_node(
                    vec![
                        xaf_mk_item(None, xaf_disc_strip_spans(xaf_item_node(head(items))), ""),
                        xaf_mk_item(None, p2, ""),
                        xaf_mk_item(None, xaf_disc_strip_spans(xaf_item_node(nth(2, items))), "")
                    ],
                    None
                ), u1, g1)
            } else if (hn == "record") {
                let (fs2, u1, g1) = xaf_t18_disc_alpha_rec_fpats(tail(items), rmap, used_orig, gcnt, None);
                (xaf_mk_list_node(
                    cons(xaf_mk_item(None, xaf_disc_strip_spans(xaf_item_node(head(items))), ""), fs2),
                    None
                ), u1, g1)
            } else {
                let (ss2, u1, g1) = xaf_t18_disc_alpha_pat_list(tail(items), rmap, used_orig, gcnt, None);
                (xaf_mk_list_node(
                    cons(xaf_mk_item(None, xaf_disc_strip_spans(xaf_item_node(head(items))), ""), ss2),
                    None
                ), u1, g1)
            }
        }
    }
}

/// Helper alpha-normalizing `(record ...)` field sub-patterns and default expressions.
// local
fn xaf_t18_disc_alpha_rec_fpats(args: Val, rmap: Val, used_orig: Val, gcnt: Val, acc: Val) -> Val {
    if args.is_none() {
        (reverse(acc), used_orig, gcnt)
    } else {
        let nd = xaf_item_node(head(args));
        if (!(al_eq(al_at(nd, 0), sym("list")))) {
            xaf_t18_disc_alpha_rec_fpats(tail(args), rmap, used_orig, gcnt, cons(xaf_mk_item(None, xaf_disc_strip_spans(nd), ""), acc))
        } else {
            let xs = al_at(nd, 1);
            let n = xaf_list_len(xs);
            if ((n == 2) && (!al_truthy(&(xaf_t18_opt_kw_p(xaf_item_node(head(tail(xs)))))))) {
                let (p2, u1, g1) = xaf_t18_disc_alpha_pat(xaf_item_node(head(tail(xs))), rmap, used_orig, gcnt);
                xaf_t18_disc_alpha_rec_fpats(tail(args), rmap, u1, g1, cons(
                    xaf_mk_item(
                        None,
                        xaf_mk_list_node(
                            vec![
                                xaf_mk_item(None, xaf_disc_strip_spans(xaf_item_node(head(xs))), ""),
                                xaf_mk_item(None, p2, "")
                            ],
                            None
                        ),
                        ""
                    ),
                    acc
                ))
            } else if ((n == 3) && al_truthy(&(xaf_t18_opt_kw_p(xaf_item_node(head(tail(xs))))))) {
                let (p2, u1, g1) = xaf_t18_disc_alpha_pat(xaf_item_node(nth(2, xs)), rmap, used_orig, gcnt);
                xaf_t18_disc_alpha_rec_fpats(tail(args), rmap, u1, g1, cons(
                    xaf_mk_item(
                        None,
                        xaf_mk_list_node(
                            vec![
                                xaf_mk_item(None, xaf_disc_strip_spans(xaf_item_node(head(xs))), ""),
                                xaf_mk_item(None, xaf_disc_strip_spans(xaf_item_node(head(tail(xs)))), ""),
                                xaf_mk_item(None, p2, "")
                            ],
                            None
                        ),
                        ""
                    ),
                    acc
                ))
            } else if ((n == 4) && al_truthy(&(xaf_t18_opt_kw_p(xaf_item_node(head(tail(xs))))))) {
                let (d2, u1, g1) = xaf_disc_alpha_node(xaf_item_node(nth(3, xs)), rmap, used_orig, gcnt);
                xaf_t18_disc_alpha_rec_fpats(tail(args), rmap, u1, g1, cons(
                    xaf_mk_item(
                        None,
                        xaf_mk_list_node(
                            vec![
                                xaf_mk_item(None, xaf_disc_strip_spans(xaf_item_node(head(xs))), ""),
                                xaf_mk_item(None, xaf_disc_strip_spans(xaf_item_node(head(tail(xs)))), ""),
                                xaf_mk_item(None, xaf_disc_strip_spans(xaf_item_node(nth(2, xs))), ""),
                                xaf_mk_item(None, d2, "")
                            ],
                            None
                        ),
                        ""
                    ),
                    acc
                ))
            } else {
                xaf_t18_disc_alpha_rec_fpats(tail(args), rmap, used_orig, gcnt, cons(xaf_mk_item(None, xaf_disc_strip_spans(nd), ""), acc))
            }
        }
    }
}

/// Helper mapping `xaf-t18-disc-alpha-pat` over a sub-pattern item list.
// local
fn xaf_t18_disc_alpha_pat_list(xs: Val, rmap: Val, used_orig: Val, gcnt: Val, acc: Val) -> Val {
    if xs.is_none() {
        (reverse(acc), used_orig, gcnt)
    } else {
        let (p2, u1, g1) = xaf_t18_disc_alpha_pat(xaf_item_node(head(xs)), rmap, used_orig, gcnt);
        xaf_t18_disc_alpha_pat_list(tail(xs), rmap, u1, g1, cons(xaf_mk_item(None, p2, ""), acc))
    }
}

/// Collects default-expression CST items inside `pat-nd` for discovery DFS pushing under enclosing `bound`.
pub fn xaf_t18_pat_dflt_items(pat_nd: Val, acc: Val) -> Val {
    if (!(al_eq(al_at(pat_nd, 0), sym("list")))) {
        acc
    } else {
        let items = al_at(pat_nd, 1);
        if items.is_none() {
            acc
        } else {
            let hn = xaf_sym_low(xaf_item_node(head(items)));
            if ((hn == "quote") || (hn == "__xa_vec_lit")) {
                acc
            } else if ((hn == ":") && (xaf_list_len(items) == 3)) {
                xaf_t18_pat_dflt_items(xaf_item_node(head(tail(items))), acc)
            } else if (hn == "record") {
                xaf_t18_rec_dflt_items(tail(items), acc)
            } else {
                xaf_t18_pat_list_dflt_items(tail(items), acc)
            }
        }
    }
}

/// Helper collecting default-expression items from `(record ...)` fields.
// local
fn xaf_t18_rec_dflt_items(args: Val, acc: Val) -> Val {
    if args.is_none() {
        acc
    } else {
        let nd = xaf_item_node(head(args));
        xaf_t18_rec_dflt_items(tail(args), if (!(al_eq(al_at(nd, 0), sym("list")))) {
            acc
        } else {
            {
                let xs = al_at(nd, 1);
                let n = xaf_list_len(xs);
                if ((n == 2) && (!al_truthy(&(xaf_t18_opt_kw_p(xaf_item_node(head(tail(xs)))))))) {
                    xaf_t18_pat_dflt_items(xaf_item_node(head(tail(xs))), acc)
                } else if ((n == 3) && al_truthy(&(xaf_t18_opt_kw_p(xaf_item_node(head(tail(xs))))))) {
                    xaf_t18_pat_dflt_items(xaf_item_node(nth(2, xs)), acc)
                } else if ((n == 4) && al_truthy(&(xaf_t18_opt_kw_p(xaf_item_node(head(tail(xs))))))) {
                    cons(nth(3, xs), acc)
                } else {
                    acc
                }
            }
        })
    }
}

/// Helper collecting default-expression items across sub-patterns.
// local
fn xaf_t18_pat_list_dflt_items(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else {
        xaf_t18_pat_list_dflt_items(tail(xs), xaf_t18_pat_dflt_items(xaf_item_node(head(xs)), acc))
    }
}

/// Extracts template holes from record default expressions inside `tpat`/`npat` under enclosing `cur-b`.
pub fn xaf_t18_disc_extract_pat(tpat: Val, npat: Val, gs_map: Val, cur_b: Val, hmap: Val) -> Val {
    let tds = reverse(xaf_t18_pat_dflt_items(tpat, None));
    let nds = reverse(xaf_t18_pat_dflt_items(npat, None));
    if (!(xaf_list_len(tds) == xaf_list_len(nds))) {
        (None, None)
    } else {
        xaf_disc_extract_items(tds, nds, gs_map, cur_b, hmap)
    }
}

/// Alpha-normalizes `if-some`/`when-some`/`if-match`/`when-match` in `xaf-disc-alpha-node`.
pub fn xaf_t18_disc_alpha_form(hn: String, items: Val, rmap: Val, used_orig: Val, gcnt: Val) -> Val {
    let n = xaf_list_len(items);
    let hd_it = xaf_mk_item(None, xaf_disc_strip_spans(xaf_item_node(head(items))), "");
    if (((hn == "if-some") || (hn == "when-some")) &&
        (n >= 3) &&
        al_eq(al_at(xaf_item_node(head(tail(items))), 0), sym("list"))) {
        let is_if = (hn == "if-some");
        let bxs = al_at(xaf_item_node(head(tail(items))), 1);
        let is_single = if pairp(bxs) {
            if al_truthy(&(xaf_is_sym_node(xaf_item_node(head(bxs))))) {
                (xaf_list_len(bxs) == 2)
            } else {
                None
            }
        } else {
            None
        };
        let norm_bxs = (if al_truthy(&(is_single)) { vec![head(tail(items))] } else { bxs });
        let (b2, r2, u1, g1) = xaf_disc_alpha_let_bnds(norm_bxs, rmap, rmap, used_orig, gcnt, true, None);
        let b_item = if al_truthy(&(is_single)) {
            head(b2)
        } else {
            xaf_mk_item(None, xaf_mk_list_node(b2, None), "")
        };
        if (al_truthy(&(is_if)) && (n == 4)) {
            let (t2, u2, g2) = xaf_disc_alpha_node(xaf_item_node(nth(2, items)), r2, u1, g1);
            let (e2, u3, g3) = xaf_disc_alpha_node(xaf_item_node(nth(3, items)), rmap, u2, g2);
            (xaf_mk_list_node(vec![hd_it, b_item, xaf_mk_item(None, t2, ""), xaf_mk_item(None, e2, "")], None), u3, g3)
        } else {
            let (bd2, u2, g2) = xaf_disc_alpha_items(tail(tail(items)), r2, u1, g1, None);
            (xaf_mk_list_node(cons(hd_it, cons(b_item, bd2)), None), u2, g2)
        }
    } else if (((hn == "if-match") || (hn == "when-match")) && (n >= 4)) {
        let is_if = (hn == "if-match");
        let pat = xaf_item_node(head(tail(items)));
        let rmap2 = xaf_disc_del_pat_vars(pat, rmap);
        let (p2, u0, g0) = xaf_t18_disc_alpha_pat(pat, rmap, used_orig, gcnt);
        let (s2, u1, g1) = xaf_disc_alpha_node(xaf_item_node(nth(2, items)), rmap, u0, g0);
        if (al_truthy(&(is_if)) && (n == 5)) {
            let (t2, u2, g2) = xaf_disc_alpha_node(xaf_item_node(nth(3, items)), rmap2, u1, g1);
            let (el2, u3, g3) = xaf_disc_alpha_node(xaf_item_node(nth(4, items)), rmap, u2, g2);
            (xaf_mk_list_node(
                vec![
                    hd_it,
                    xaf_mk_item(None, p2, ""),
                    xaf_mk_item(None, s2, ""),
                    xaf_mk_item(None, t2, ""),
                    xaf_mk_item(None, el2, "")
                ],
                None
            ), u3, g3)
        } else {
            let (bd2, u2, g2) = xaf_disc_alpha_items(tail(tail(tail(items))), rmap2, u1, g1, None);
            (xaf_mk_list_node(
                cons(hd_it, cons(xaf_mk_item(None, p2, ""), cons(xaf_mk_item(None, s2, ""), bd2))),
                None
            ), u2, g2)
        }
    } else {
        let (xs2, u1, g1) = xaf_disc_alpha_items(items, rmap, used_orig, gcnt, None);
        (xaf_mk_list_node(xs2, None), u1, g1)
    }
}

/// Pushes discovery DFS frames for `if-some`/`when-some`/`if-match`/`when-match` with exact binder scoping.
pub fn xaf_t18_disc_push_form(hn: String, items: Val, bound: Val, fctx: Val, rem1: Val) -> Val {
    let n = xaf_list_len(items);
    if (((hn == "if-some") || (hn == "when-some")) &&
        (n >= 3) &&
        al_eq(al_at(xaf_item_node(head(tail(items))), 0), sym("list"))) {
        let is_if = (hn == "if-some");
        let bxs = al_at(xaf_item_node(head(tail(items))), 1);
        let is_single = if pairp(bxs) {
            if al_truthy(&(xaf_is_sym_node(xaf_item_node(head(bxs))))) {
                (xaf_list_len(bxs) == 2)
            } else {
                None
            }
        } else {
            None
        };
        let norm_bxs = (if al_truthy(&(is_single)) { vec![head(tail(items))] } else { bxs });
        let (rhs_pairs, nb) = xaf_disc_prep_let_bnds(norm_bxs, bound, bound, true, None);
        let s0 = if (al_truthy(&(is_if)) && (n == 4)) {
            cons(vec![sym("enter"), xaf_item_node(nth(3, items)), bound, fctx], rem1)
        } else {
            rem1
        };
        let s1 = if (al_truthy(&(is_if)) && (n == 4)) {
            cons(vec![sym("enter"), xaf_item_node(nth(2, items)), nb, fctx], s0)
        } else {
            xaf_disc_push_items(tail(tail(items)), nb, fctx, s0)
        };
        xaf_disc_push_pairs_rev(reverse(rhs_pairs), fctx, s1)
    } else if (((hn == "if-match") || (hn == "when-match")) && (n >= 4)) {
        let is_if = (hn == "if-match");
        let pat_nd = xaf_item_node(head(tail(items)));
        let b1 = xaf_bind_pat_specials(pat_nd, bound);
        let b2 = xaf_bind_pat_vars(pat_nd, b1);
        let dflts = reverse(xaf_t18_pat_dflt_items(pat_nd, None));
        let s0 = if (al_truthy(&(is_if)) && (n == 5)) {
            cons(vec![sym("enter"), xaf_item_node(nth(4, items)), bound, fctx], rem1)
        } else {
            rem1
        };
        let __th_1 = if (al_truthy(&(is_if)) && (n == 5)) {
            cons(vec![sym("enter"), xaf_item_node(nth(3, items)), b2, fctx], s0)
        } else {
            xaf_disc_push_items(tail(tail(tail(items))), b2, fctx, s0)
        };
        let __th_2 = xaf_disc_push_items(dflts, bound, fctx, __th_1);
        cons(vec![sym("enter"), xaf_item_node(nth(2, items)), bound, fctx], __th_2)
    } else {
        xaf_disc_push_items(tail(items), bound, fctx, rem1)
    }
}

/// Extracts template holes for `if-some`/`when-some`/`if-match`/`when-match` in `xaf-disc-extract-holes`.
pub fn xaf_t18_disc_extract_form(thn: String, tits: Val, nits: Val, gs_map: Val, cur_b: Val, hmap: Val) -> Val {
    let n = xaf_list_len(tits);
    if (((thn == "if-some") || (thn == "when-some")) &&
        (n >= 3) &&
        al_eq(al_at(xaf_item_node(head(tail(tits))), 0), sym("list")) &&
        al_eq(al_at(xaf_item_node(head(tail(nits))), 0), sym("list"))) {
        let is_if = (thn == "if-some");
        let tbxs = al_at(xaf_item_node(head(tail(tits))), 1);
        let nbxs = al_at(xaf_item_node(head(tail(nits))), 1);
        let is_single = if pairp(nbxs) {
            if al_truthy(&(xaf_is_sym_node(xaf_item_node(head(nbxs))))) {
                (xaf_list_len(nbxs) == 2)
            } else {
                None
            }
        } else {
            None
        };
        let tn = (if al_truthy(&(is_single)) { vec![head(tail(tits))] } else { tbxs });
        let nn = (if al_truthy(&(is_single)) { vec![head(tail(nits))] } else { nbxs });
        let (okb, hm1, gs2, b2) = xaf_disc_extract_let_bnds(tn, nn, gs_map, cur_b, cur_b, true, gs_map, hmap);
        if okb.is_none() {
            (None, None)
        } else if (al_truthy(&(is_if)) && (n == 4)) {
            let (okt, hm2) = xaf_disc_extract_holes(xaf_item_node(nth(2, tits)), xaf_item_node(nth(2, nits)), gs2, b2, hm1);
            if okt.is_none() {
                (None, None)
            } else {
                xaf_disc_extract_holes(xaf_item_node(nth(3, tits)), xaf_item_node(nth(3, nits)), gs_map, cur_b, hm2)
            }
        } else {
            xaf_disc_extract_items(tail(tail(tits)), tail(tail(nits)), gs2, b2, hm1)
        }
    } else if (((thn == "if-match") || (thn == "when-match")) && (n >= 4)) {
        let is_if = (thn == "if-match");
        let tpat = xaf_item_node(head(tail(tits)));
        let npat = xaf_item_node(head(tail(nits)));
        let b2 = xaf_bind_pat_vars(npat, cur_b);
        let (okp, hm0) = xaf_t18_disc_extract_pat(tpat, npat, gs_map, cur_b, hmap);
        if okp.is_none() {
            (None, None)
        } else {
            let (oks, hm1) = xaf_disc_extract_holes(xaf_item_node(nth(2, tits)), xaf_item_node(nth(2, nits)), gs_map, cur_b, hm0);
            if oks.is_none() {
                (None, None)
            } else if (al_truthy(&(is_if)) && (n == 5)) {
                let (okt, hm2) = xaf_disc_extract_holes(xaf_item_node(nth(3, tits)), xaf_item_node(nth(3, nits)), gs_map, b2, hm1);
                if okt.is_none() {
                    (None, None)
                } else {
                    xaf_disc_extract_holes(xaf_item_node(nth(4, tits)), xaf_item_node(nth(4, nits)), gs_map, cur_b, hm2)
                }
            } else {
                xaf_disc_extract_items(tail(tail(tail(tits))), tail(tail(tail(nits))), gs_map, b2, hm1)
            }
        }
    } else {
        xaf_disc_extract_items(tits, nits, gs_map, cur_b, hmap)
    }
}

/// Self-test part 1: record patterns (inline when <= 88 cols, wrapped one field per line when long),
/// `(: p T)` kept on one line, and idempotence on Contract Section 7 examples.
// local
// !caps: (!io !fs !exec)
fn xaf_st_t18_patterns() -> Val {
    let all = vec![true, true, true, true, None, None];
    xaf_all_pass(
        xaf_st_unchanged(
            "t18-contract-examples-idempotent",
            concat("(type Req (record (:method str) (:path str) (:timeout :opt i64)))\n", "(def route ((q Req)) -> i64\n", "  (match q\n", "    ((record (:method \"GET\") (:path p) (:timeout :opt tmo 5000)) (+ (len p) tmo))\n", "    ((record (:method m) (:path _) (:timeout :opt _)) (len m))))\n", "(def describe (v)\n", "  (match v\n", "    (nil 0)\n", "    ((: n i64) n)\n", "    ((: s str) (len s))\n", "    ((record (:path p) &open) (len p))))\n"),
            all
        ),
        xaf_st_case(
            "t18-long-record-pattern-wraps-one-per-line",
            concat("(def handle (req)\n", "  (match req\n", "    ((record (:method \"POST\") (:path p) (:host) (:timeout :opt tmo 5000) (:retries :opt r 3) &open)\n", "     (list p host tmo r))))\n"),
            concat("(def handle (req)\n", "  (match req\n", "    ((record\n", "       (:method \"POST\")\n", "       (:path p)\n", "       (:host)\n", "       (:timeout :opt tmo 5000)\n", "       (:retries :opt r 3)\n", "       &open)\n", "      (list p host tmo r))))\n"),
            all
        ),
        xaf_st_case(
            "t18-type-pattern-joins-one-line",
            concat("(def classify (v)\n", "  (match v\n", "    ((:\n", "       n\n", "       i64)\n", "     n)))\n"),
            concat("(def classify (v)\n", "  (match v\n", "    ((: n i64) n)))\n"),
            all
        ),
        xaf_st_case(
            "t18-record-default-formatted-as-expr",
            concat("(def dflt-fmt (v a b c)\n", "  (match v\n", "    ((record (:a x) (:b :opt y (and (and a b) c))) (list x y))))\n"),
            concat("(def dflt-fmt (v a b c)\n", "  (match v\n", "    ((record (:a x) (:b :opt y (and a b c))) (list x y))))\n"),
            all
        ),
        xaf_st_case(
            "t18-long-if-some-and-if-match-wrap",
            concat("(def long-forms (v a b)\n", "  (if-some ((first-val (compute-first a)) (second-val (compute-second first-val b))) (combine first-val second-val) (fallback-value a b))\n", "  (if-match (record (:method \"GET\") (:path p) (:timeout :opt tmo 5000)) v (+ (len p) tmo) -1))\n"),
            concat("(def long-forms (v a b)\n", "  (if-some\n", "    ((first-val (compute-first a)) (second-val (compute-second first-val b)))\n", "    (combine first-val second-val)\n", "    (fallback-value a b))\n", "  (if-match (record (:method \"GET\") (:path p) (:timeout :opt tmo 5000)) v\n", "    (+ (len p) tmo)\n", "    -1))\n"),
            all
        )
    )
}

/// Boolean self-test assertion printing PASS/FAIL like `xaf-st-case`.
// local
// !caps: !io
fn xaf_st_t18_bool(name: String, ok: bool, msg: String) -> bool {
    if al_truthy(&(ok)) {
        print(concat("  [PASS] ", name));
        true
    } else {
        print(concat("  [FAIL] ", name, ": ", msg));
        None
    }
}

/// Self-test part 2: if-some, when-some, if-match, when-match formatting, ->> bad heads, and discovery binders.
// local
// !caps: (!io !fs !exec)
fn xaf_st_t18_forms_and_discovery() -> Val {
    let all = vec![true, true, true, true, None, None];
    xaf_all_pass(
        xaf_st_unchanged(
            "t18-binding-forms-inline-and-multiline",
            concat("(def g (v)\n", "  (if-match (record (:a (: x i64)) &open) v (* x 2) -1))\n", "(def h (a b)\n", "  (if-some ((x a) (y (+ x b))) (list x y) 'none))\n", "(def w1 (a)\n", "  (when-some (x a)\n", "    (print x)\n", "    (+ x 1)))\n", "(def w2 (v)\n", "  (when-match (record (:host) &open) v\n", "    (print host)\n", "    (len host)))\n"),
            all
        ),
        xaf_st_t18_bool("t18-thread-bad-heads-include-four-forms", if al_truthy(&(xaf_thread_bad_head_p("if-some"))) {
            if al_truthy(&(xaf_thread_bad_head_p("when-some"))) {
                if al_truthy(&(xaf_thread_bad_head_p("if-match"))) {
                    xaf_thread_bad_head_p("when-match")
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        }, "if-some/when-some/if-match/when-match rejected as ->> heads"),
        xaf_st_t18_bool("t18-binder-discovery-puns-types-defaults", {
            let (_ok1, its1, _tr1) = xaf_parse_cst("(record (:host) (:port p) (:tmo :opt tmo (+ z 1)) &open)");
            let (_ok2, its2, _tr2) = xaf_parse_cst("(: x (or i64 str))");
            let pnd = xaf_item_node(head(its1));
            let b = xaf_bind_pat_vars(pnd, HashMap::new());
            let pnd2 = xaf_item_node(head(its2));
            let b2 = xaf_bind_pat_vars(pnd2, HashMap::new());
            let dflts = xaf_t18_pat_dflt_items(pnd, None);
            (
                b.contains_key("host") &&
                (
                    b.contains_key("p") &&
                    (
                        b.contains_key("tmo") &&
                        (
                            (!b.contains_key(":host")) &&
                            (
                                (!b.contains_key("z")) &&
                                (
                                    (!b.contains_key("&open")) &&
                                    (
                                        b2.contains_key("x") &&
                                        (
                                            (!b2.contains_key("i64")) &&
                                            ((!b2.contains_key("str")) && ((!b2.contains_key("or")) && (xaf_list_len(dflts) == 1)))
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            )
        }, "record puns/binders discovered, types/keys/defaults excluded, default item found"),
        xaf_st_unchanged(
            "t18-pun-shadows-and-or-no-bogus-flatten",
            concat("(def f (v)\n", "  (match v\n", "    ((record (:and)) (and (and 1 2) 3))))\n"),
            all
        ),
        xaf_st_unchanged(
            "t18-fold-record-pun-shadows-import-blocked",
            concat("(module foo (export bar) (def bar () -> i64 999))\n", "(import foo)\n", "(defmacro match-bar (x b)\n", "  `(match ,x\n", "     ((record (:bar)) ,b)))\n", "(def main (r)\n", "  (match r\n", "    ((record (:bar)) (+ bar 1))))\n"),
            vec![true, true, true, true, true, None]
        ),
        xaf_st_cmt_ok(
            "t18-if-when-match-pattern-eol-comment-preserved",
            concat("(def f1 ((v any)) -> i64\n", "  (if-match (Some x) ; pattern comment\n", "    v\n", "    (let ((a 1)) (let ((b 2)) (+ x a b)))\n", "    0))\n", "(def f2 ((v any)) -> i64\n", "  (when-match (Some x) ; pattern comment\n", "    v\n", "    (let ((a 1)) (let ((b 2)) (+ x a b)))\n", "    99))\n"),
            all
        ),
        xaf_st_t18_bool("t18-disc-alpha-default-uses-outer-binder", {
            let (_ok, its, _tr) = xaf_parse_cst("(let ((a 1)) (match v ((record (:a) (:b :opt b (+ a 1))) (+ a b))))");
            let nd = xaf_item_node(head(its));
            let an = xaf_disc_alpha_norm(nd, None);
            let out = xaf_emit_node("", an, 0);
            (
                (!(out == "")) &&
                ((string_find(out, "(:b :opt b (+ v0# 1))", 0) >= 0) && (string_find(out, "(+ a b)", 0) >= 0))
            )
        }, "default (+ a 1) renames outer a -> v0# while body (+ a b) keeps pun-shadowed a")
    )
}

/// Master Wave-T18 self-test entry point called from `xaf-run-self-test`.
// !caps: (!io !fs !exec)
pub fn xaf_run_wave_t18_self_tests() -> Val {
    xaf_all_pass(xaf_st_t18_patterns(), xaf_st_t18_forms_and_discovery())
}

