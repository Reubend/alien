// [Alien pure view (rust) | 24 fns, 0 structs | 4 effectful]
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

/// True when `hn` names a structural record type head (`record` or `!record`).
pub fn xaf_t15_record_head_p(hn: Val) -> bool {
    ((hn == "record") || (hn == "!record"))
}

/// True when `s` is a keyword symbol name (`:foo`, length >= 2).
pub fn xaf_t15_kw_sym_p(s: Val) -> bool {
    (stringp(s) && ((s.len() > 1) && (al_at(s, 0) == 58)))
}

/// True when `nd` is an associated type entry `(:type Name ...)` inside a `trait` or `impl`.
pub fn xaf_t15_assoc_entry_p(nd: Val) -> bool {
    (
        al_eq(al_at(nd, 0), sym("list")) &&
        (pairp(al_at(nd, 1)) && (xaf_sym_low(xaf_item_node(head(al_at(nd, 1)))) == ":type"))
    )
}

/// Lowercase associated type member name declared by `(:type Name ...)`, or nil.
pub fn xaf_t15_assoc_member_name(nd: Val) -> Val {
    if (al_truthy(&(xaf_t15_assoc_entry_p(nd))) && pairp(tail(al_at(nd, 1)))) {
        xaf_sym_low(xaf_item_node(head(tail(al_at(nd, 1)))))
    } else {
        None
    }
}

/// Collect bare lowercase type variable names from a list of symbol items into a map.
// local
fn xaf_t15_bare_tyvar_set(items: Val, acc: Val) -> Val {
    if items.is_none() {
        acc
    } else if al_truthy(&(xaf_impl_tyvar_sym_p(xaf_item_node(head(items))))) {
        xaf_t15_bare_tyvar_set(tail(items), map_put(acc, xaf_sym_low(xaf_item_node(head(items))), true))
    } else {
        None
    }
}

/// True when any CST node under `nd` mentions a symbol present in `vset`.
// local
fn xaf_t15_node_uses_var_p(nd: Val, vset: Val) -> bool {
    if al_truthy(&(xaf_is_sym_node(nd))) {
        vset.contains_key(al_at(nd, 2))
    } else if al_eq(al_at(nd, 0), sym("list")) {
        xaf_any_p(
            al_at(nd, 1),
            (|it| {
                xaf_t15_node_uses_var_p(xaf_item_node(it), vset)
            })
        )
    } else {
        None
    }
}

/// Shared parameterized-impl header predicate (Section 2.2): `a1` must be a list whose head is neither a
/// defun head nor a keyword (`:type`), and `a0` must be a constraint list `((a T) ...)` / `(a)` or bare
/// tyvar list `(a b ...)` whose variables appear in an N-ary trait target `a1`.
pub fn xaf_t15_pimpl_hdr_p(a0: Vec<Val>, a1: Vec<Val>) -> bool {
    if al_eq(al_at(a1, 0), sym("list")) {
        if pairp(al_at(a1, 1)) {
            if pairp(tail(al_at(a1, 1))) {
                {
                    let h1 = xaf_sym_low(xaf_item_node(head(al_at(a1, 1))));
                    if (!h1.is_none()) {
                        if (!al_truthy(&(xaf_defun_head_p(h1)))) {
                            if (!al_truthy(&(xaf_t15_kw_sym_p(h1)))) {
                                al_or(
                                    xaf_t18b_impl_prefix_p(a0),
                                    || al_or(
                                        xaf_impl_cons_shape_p(a0),
                                        || if al_eq(al_at(a0, 0), sym("list")) {
                                            if pairp(al_at(a0, 1)) {
                                                if pairp(tail(al_at(a0, 1))) {
                                                    {
                                                        let vset = xaf_t15_bare_tyvar_set(al_at(a0, 1), HashMap::new());
                                                        if (!vset.is_none()) {
                                                            xaf_any_p(
                                                                tail(al_at(a1, 1)),
                                                                (|it| {
                                                                    xaf_t15_node_uses_var_p(xaf_item_node(it), vset)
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
                                        } else {
                                            None
                                        }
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
                }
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

/// True when a trait or impl form is N-ary (>= 2 type arguments) or carries `:type` associated-type entries,
/// preventing macro folding inside its members while preserving Wave-T11 unary folding behavior.
pub fn xaf_t15_no_fold_trait_impl_p(hn: String, hdr: Vec<Vec<Val>>, members: Vec<Vec<Val>>) -> bool {
    al_or(
        xaf_any_p(
            members,
            (|it| {
                xaf_t15_assoc_entry_p(xaf_item_node(it))
            })
        ),
        || {
            let app_it = (if ((hn == "impl") && pairp(tail(hdr))) { head(tail(hdr)) } else { head(hdr) });
            let app_nd = xaf_item_node(app_it);
            (al_eq(al_at(app_nd, 0), sym("list")) && (xaf_list_len(al_at(app_nd, 1)) >= 3))
        }
    )
}

/// Return a copy of `flags` with macro folding (slots 4 and 5) disabled for protected Wave-T15 trait/impl bodies.
pub fn xaf_t15_flags_no_fold(flags: Vec<Val>) -> Vec<Val> {
    vec![al_at(flags, 0), al_at(flags, 1), al_at(flags, 2), al_at(flags, 3), None, None]
}

/// Construct a rebuilt record type CST list node tagged `'type-rec` so the emitter formats it with record layout.
// local
fn xaf_t15_mk_rec_node(items: Val, trail: Val) -> Val {
    vec![sym("list"), items, trail, -1, -1, -1, sym("type-rec")]
}

/// Construct a rebuilt generic header CST list node tagged `'t15-where-hdr` so the emitter wraps `:where` clauses.
// local
fn xaf_t15_mk_where_hdr_node(items: Val, trail: Val) -> Val {
    vec![sym("list"), items, trail, -1, -1, -1, sym("t15-where-hdr")]
}

/// Transform one field entry `(:k T)` or `(:k :opt T)` inside a `(record ...)` type node.
// local
fn xaf_t15_xform_rec_field(it: Val, bound: Val, flags: Val) -> Val {
    let nd = xaf_item_node(it);
    if (!(al_eq(al_at(nd, 0), sym("list")))) {
        (None, it)
    } else {
        let xs = al_at(nd, 1);
        if ((xaf_list_len(xs) == 2) &&
            al_truthy(&(xaf_t15_kw_sym_p(xaf_sym_low(xaf_item_node(head(xs))))))) {
            let (chg, ty2) = xaf_xform_type_node(xaf_item_node(head(tail(xs))), bound, flags);
            if al_truthy(&(chg)) {
                (true, xaf_item_with_node(
                    it,
                    xaf_mk_list_node(vec![head(xs), xaf_item_with_node(head(tail(xs)), ty2)], al_at(nd, 2))
                ))
            } else {
                (None, it)
            }
        } else if ((xaf_list_len(xs) == 3) &&
            al_truthy(&(xaf_t15_kw_sym_p(xaf_sym_low(xaf_item_node(head(xs)))))) &&
            (xaf_sym_low(xaf_item_node(head(tail(xs)))) == ":opt")) {
            let (chg, ty2) = xaf_xform_type_node(xaf_item_node(nth(2, xs)), bound, flags);
            if al_truthy(&(chg)) {
                (true, xaf_item_with_node(
                    it,
                    xaf_mk_list_node(vec![head(xs), head(tail(xs)), xaf_item_with_node(nth(2, xs), ty2)], al_at(nd, 2))
                ))
            } else {
                (None, it)
            }
        } else {
            (None, it)
        }
    }
}

/// Transform every field entry of a `(record ...)` or `(!record ...)` argument list.
// local
fn xaf_t15_xform_rec_args(args: Val, bound: Val, flags: Val, acc: Val, any_chg: Val) -> Val {
    if args.is_none() {
        (any_chg, reverse(acc))
    } else {
        let (chg, it2) = xaf_t15_xform_rec_field(head(args), bound, flags);
        xaf_t15_xform_rec_args(tail(args), bound, flags, cons(it2, acc), (if al_truthy(&(any_chg)) { any_chg } else { chg }))
    }
}

/// Transform a `(record ...)` or `(!record ...)` type node, wrapping multi-field forms that exceed 88 columns.
pub fn xaf_t15_xform_record_type(nd: Val, items: Val, bound: Val, flags: Val, src: Val) -> Val {
    let hd_it = head(items);
    let args = tail(items);
    let (chg, args2) = xaf_t15_xform_rec_args(args, bound, flags, None, None);
    let new_args = (if al_truthy(&(chg)) { args2 } else { args });
    let wrap_p = if (!al_truthy(&(chg))) {
        if pairp(args) {
            (if pairp(tail(args)) { xaf_node_over_col_p(nd, src, 88) } else { None })
        } else {
            None
        }
    } else {
        None
    };
    if (al_truthy(&(chg)) || al_truthy(&(wrap_p))) {
        (true, xaf_t15_mk_rec_node(cons(hd_it, new_args), al_at(nd, 2)))
    } else {
        (None, nd)
    }
}

/// Split a generic header item list at `:where`, returning `(values before where-it constraints)`.
pub fn xaf_t15_split_where(items: Val, acc: Val) -> Val {
    if items.is_none() {
        (reverse(acc), None, None)
    } else if (xaf_sym_low(xaf_item_node(head(items))) == ":where") {
        (reverse(acc), head(items), tail(items))
    } else {
        xaf_t15_split_where(tail(items), cons(head(items), acc))
    }
}

/// Tag a generic `def` header containing `:where` when its single-line span exceeds 80 columns so `:where` wraps.
pub fn xaf_t15_xform_where_hdr(hdr_nd: Val, bound: Val) -> Val {
    if (!(al_eq(al_at(hdr_nd, 0), sym("list")) && pairp(al_at(hdr_nd, 1)))) {
        (None, hdr_nd)
    } else {
        let (pre, w_it, ctrs) = xaf_t15_split_where(al_at(hdr_nd, 1), None);
        if (pairp(pre) &&
            (!w_it.is_none()) &&
            pairp(ctrs) &&
            (al_truthy(&(xaf_node_over_col_p(hdr_nd, bound.get("__xaf_src__"), 80))) ||
                al_truthy(&(xaf_t18b_trait_hdr_change_p(ctrs, bound))))) {
            (true, xaf_t15_mk_where_hdr_node(al_at(hdr_nd, 1), al_at(hdr_nd, 2)))
        } else {
            (None, hdr_nd)
        }
    }
}

/// Emit record field lines at `fcol`, keeping `&open` and an optional row variable `r` together on the final line.
// local
fn xaf_t15_emit_rec_lines(src: Val, args: Val, fcol: Val, acc: Val) -> Val {
    if args.is_none() {
        string_join(reverse(acc), "\n")
    } else {
        let it = head(args);
        let rem = tail(args);
        let hn = xaf_sym_low(xaf_item_node(it));
        if ((hn == "&open") &&
            pairp(rem) &&
            tail(rem).is_none() &&
            (xaf_item_eol(it).len() == 0) &&
            xaf_item_triv(head(rem)).is_none()) {
            let tr = xaf_emit_triv(xaf_item_triv(it), fcol, None);
            let a_s = xaf_emit_item_body(src, it, fcol);
            let r_s = xaf_emit_item_body(src, head(rem), al_wrap((fcol + al_wrap((a_s.len() + 1)))));
            xaf_t15_emit_rec_lines(src, None, fcol, cons(concat(tr, xaf_spaces(fcol), a_s, " ", r_s), acc))
        } else {
            let tr = xaf_emit_triv(xaf_item_triv(it), fcol, None);
            let bs = xaf_emit_item_body(src, it, fcol);
            xaf_t15_emit_rec_lines(src, rem, fcol, cons(concat(tr, xaf_spaces(fcol), bs), acc))
        }
    }
}

/// Pretty-print a `(record ...)` or `(!record ...)` node inline when <= 88 columns, else one field per line.
pub fn xaf_t15_emit_record(src: Val, nd: Val, hd_s: Val, args: Val, trail: Val, col: Val) -> Val {
    let inl = if (trail.is_none() && (!al_truthy(&(xaf_has_nl(hd_s))))) {
        xaf_try_emit_inline_args(src, args, (col + 1 + hd_s.len()), 87, None)
    } else {
        None
    };
    if ((!inl.is_none()) && ((col + 2 + hd_s.len() + inl.len()) <= 88)) {
        concat("(", hd_s, inl, ")")
    } else if args.is_none() {
        xaf_emit_close(concat("(", hd_s), trail, al_wrap((col + 2)))
    } else {
        xaf_emit_close(
            concat("(", hd_s, "\n", xaf_t15_emit_rec_lines(src, args, al_wrap((col + 2)), None)),
            trail,
            al_wrap((col + 2))
        )
    }
}

/// Emit `:where` constraints one per line aligned at `ccol`.
// local
fn xaf_t15_emit_where_ctrs(src: Val, ctrs: Val, ccol: Val, acc: Val) -> Val {
    if ctrs.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let it = head(ctrs);
        let tr = xaf_emit_triv(xaf_item_triv(it), ccol, None);
        let bs = xaf_t18b_emit_trait_hdr_item(src, it, ccol);
        xaf_t15_emit_where_ctrs(src, tail(ctrs), ccol, cons(concat("\n", tr, xaf_spaces(ccol), bs), acc))
    }
}

/// Pretty-print a generic `def` header `(name tp ... :where c1 c2 ...)` inline when <= 80 cols, else one
/// constraint per line aligned under the first constraint.
pub fn xaf_t15_emit_where_hdr(src: Val, nd: Val, col: Val) -> Val {
    let items = al_at(nd, 1);
    let trail = al_at(nd, 2);
    let flat = xaf_t18b_flat_effect_header(src, nd, col);
    let inl = if trail.is_none() {
        xaf_try_emit_inline_args(src, items, al_wrap((col + 1)), 80, None)
    } else {
        None
    };
    if ((!flat.is_none()) && (al_wrap((col + flat.len())) <= 80)) {
        flat
    } else if ((!inl.is_none()) && ((col + 1 + inl.len()) <= 80)) {
        concat("(", (&inl[1..inl.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */), ")")
    } else {
        let (pre, w_it, ctrs) = xaf_t15_split_where(items, None);
        let pre_inl = if pre.is_none() {
            None
        } else {
            xaf_try_emit_inline_args(src, pre, al_wrap((col + 1)), -1, None)
        };
        let pre_s = (if pre.is_none() { "" } else { (if ((!pre_inl.is_none()) && (pre_inl.len() > 0)) { (&pre_inl[1..pre_inl.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */) } else { xaf_emit_lines_loop(src, pre, al_wrap((col + 2)), None) }) });
        let w_s = xaf_emit_item_body(src, w_it, al_wrap((col + 2)));
        let c0 = head(ctrs);
        let on_same_col = (col + 3 + pre_s.len() + w_s.len());
        let c0_same = if ((!pre_inl.is_none()) &&
                xaf_item_triv(w_it).is_none() &&
                xaf_item_triv(c0).is_none() &&
                (xaf_item_eol(w_it).len() == 0)) {
            xaf_t18b_emit_trait_hdr_item(src, c0, on_same_col)
        } else {
            None
        };
        let same_ok = (
            (!c0_same.is_none()) &&
            ((!al_truthy(&(xaf_has_nl(c0_same)))) && (al_wrap((on_same_col + c0_same.len())) <= 80))
        );
        if al_truthy(&(same_ok)) {
            let rest_s = xaf_t15_emit_where_ctrs(src, tail(ctrs), on_same_col, None);
            xaf_emit_close(concat("(", pre_s, " ", w_s, " ", c0_same, rest_s), trail, on_same_col)
        } else {
            let wcol = al_wrap((col + 2));
            let open_p = (if (pre_inl.is_none() && (!pre.is_none())) { "(\n" } else { "(" });
            let wtr = xaf_emit_triv(xaf_item_triv(w_it), wcol, None);
            if ((xaf_item_eol(w_it).len() > 0) || (!xaf_item_triv(c0).is_none())) {
                let ccol = al_wrap((wcol + 2));
                let all_s = xaf_t15_emit_where_ctrs(src, ctrs, ccol, None);
                xaf_emit_close(concat(open_p, pre_s, "\n", wtr, xaf_spaces(wcol), w_s, all_s), trail, ccol)
            } else {
                let ccol = al_wrap((wcol + al_wrap((w_s.len() + 1))));
                let c0_s = xaf_t18b_emit_trait_hdr_item(src, c0, ccol);
                let rest_s = xaf_t15_emit_where_ctrs(src, tail(ctrs), ccol, None);
                xaf_emit_close(
                    concat(open_p, pre_s, "\n", wtr, xaf_spaces(wcol), w_s, " ", c0_s, rest_s),
                    trail,
                    ccol
                )
            }
        }
    }
}

/// Self-test part 1: multi-parameter traits, N-ary concrete and parameterized impls, `(def- ...)` concrete impl,
/// and `:where` constraints (both short inline and long wrapped) stay clean and idempotent.
// local
// !caps: (!io !fs !exec)
fn xaf_st_t15_traits() -> Val {
    let all = vec![true, true, true, true, None, None];
    let all_fold = vec![true, true, true, true, true, None];
    xaf_all_pass(
        xaf_st_unchanged(
            "t15-mp-trait-impl-where-inline",
            concat("(trait (Convert a b)\n", "  (convert ((x a)) -> b))\n", "(impl (Convert i64 str)\n", "  (def convert ((x i64)) -> str (number-to-string x)))\n", "(impl ((a Show) (b Show)) (Convert (pair a b) str)\n", "  (def convert ((x (pair a b))) -> str (cat (shw (car x)) (shw (cdr x)))))\n", "(impl (a b) (Convert (pair a b) i64)\n", "  (def convert ((x (pair a b))) -> i64 0))\n", "(impl (a b) (Show (pair a b))\n", "  (def show ((x (pair a b))) -> str \"p\"))\n", "(trait (Bijection a b) :super ((Convert a b) (Convert b a))\n", "  (def consistent-p ((x a) (y b)) -> bool\n", "    (and (equal (convert x) y) (equal (convert y) x))))\n", "(def (to-pair a b :where (Convert a b)) ((x a)) -> (pair a b)\n", "  (cons x (convert x)))\n"),
            all
        ),
        xaf_st_case(
            "t15-impl-defminus-is-concrete",
            concat("(impl (Show i64)\n", "  (def- helper ((x i64)) -> str (let ((s (number-to-string x))) (let ((t2 (cat s \"!\"))) t2)))\n", "  (def show ((x i64)) -> str (helper x)))\n"),
            concat("(impl (Show i64)\n", "  (def- helper ((x i64)) -> str\n", "    (let* ((s (number-to-string x))\n", "           (t2 (cat s \"!\")))\n", "      t2))\n", "  (def show ((x i64)) -> str (helper x)))\n"),
            all
        ),
        xaf_st_case(
            "t15-where-long-wraps-under-first",
            concat("(def (transform-seq-values a b c :where (Convert a b) (Convert b c) (Show a) (Show c)) ((x a)) -> c\n", "  (convert (convert x)))\n"),
            concat("(def (transform-seq-values a b c :where (Convert a b)\n", "                                        (Convert b c)\n", "                                        (Show a)\n", "                                        (Show c))\n", "  ((x a)) -> c\n", "  (convert (convert x)))\n"),
            all
        ),
        xaf_st_unchanged(
            "t15-where-empty-prefix-malformed-no-corrupt",
            "(def (:where (Show a) (Eq b) (Ord c) (Convert a b) (Convert b c) (Show d) (Show e) (Show f)) ((x a)) -> a x)\n",
            all
        ),
        xaf_st_unchanged(
            "t15-nary-impl-no-fold",
            concat("(defmacro inc1 (x) `(+ (* ,x 2) 1))\n", "(impl (Convert i64 i64)\n", "  (def convert ((x i64)) -> i64 (+ (* x 2) 1)))\n", "(impl ((a Show) (b Show)) (Convert (pair a b) i64)\n", "  (def convert ((x (pair a b))) -> i64 (+ (* 3 2) 1)))\n"),
            all_fold
        )
    )
}

/// Self-test part 2: associated types `(:type Elem)`, bounds, bindings, `(Elem c)` projections,
/// equality constraints, member shadowing, and no false discovery.
// local
// !caps: (!io !fs !exec)
fn xaf_st_t15_assoc() -> Val {
    let all = vec![true, true, true, true, None, None];
    let all_fold = vec![true, true, true, true, true, None];
    let dcfg_low = vec![true, "auto-mac-", 1, 15, None];
    let dcfg_ho = vec![true, "auto-mac-", 1, 15, true];
    xaf_all_pass(
        xaf_st_unchanged(
            "t15-assoc-types-and-eq-constraints",
            concat("(trait (Seq c)\n", "  (:type Elem Show)\n", "  (seq-head ((xs c)) -> (? Elem))\n", "  (seq-len ((xs c)) -> i64))\n", "(impl (a) (Seq (list a))\n", "  (:type Elem a)\n", "  (def seq-head ((xs (list a))) -> (? a) (if (null xs) nil (car xs)))\n", "  (def seq-len ((xs (list a))) -> i64 (len xs)))\n", "(impl (Seq str)\n", "  (:type Elem i64)\n", "  (def seq-head ((xs str)) -> (? i64) (if (fx= (len xs) 0) nil (byte xs 0)))\n", "  (def seq-len ((xs str)) -> i64 (len xs)))\n", "(def (first-or c :where (Seq c)) ((xs c) (d (Elem c))) -> (Elem c)\n", "  (let ((h (seq-head xs))) (if (null h) d h)))\n", "(def (sum-seq c :where (Seq c) (= (Elem c) i64)) ((xs c)) -> i64\n", "  (seq-len xs))\n"),
            all
        ),
        xaf_st_unchanged(
            "t15-assoc-no-fold-and-member-shadow",
            concat("(defmacro inc1 (x) `(+ (* ,x 2) 1))\n", "(defmacro elem (x) `(+ ,x 10))\n", "(trait (Seq c)\n", "  (:type Elem)\n", "  (seq-len ((xs c)) -> i64))\n", "(impl (Seq str)\n", "  (:type Elem i64)\n", "  (def seq-len ((xs str)) -> i64 (+ (* (len xs) 2) 1)))\n", "(def use-it ((x i64)) -> i64 (+ x 10))\n"),
            all_fold
        ),
        xaf_st_no_type_candidates(
            "t15-assoc-no-false-discover",
            "t15-assoc.aln",
            concat("(trait (Seq c)\n", "  (:type Elem Show)\n", "  (seq-head ((xs c)) -> (? Elem)))\n", "(impl (Seq str)\n", "  (:type Elem i64)\n", "  (def seq-head ((xs str)) -> (? i64) nil))\n"),
            dcfg_low,
            dcfg_ho
        )
    )
}

/// Self-test part 3: typed structural records `(record ...)` and `(!record ...)`, optional keys, `&open r`,
/// wrapping when over 88 cols, uniqueness threading safety, comment preservation, and stream-mode parity.
// local
// !caps: (!io !fs !exec)
fn xaf_st_t15_records() -> Val {
    let all = vec![true, true, true, true, None, None];
    let s_rec_inline = concat("(type Port (i64 p (and (>= p 1) (<= p 65535))))\n", "(type Config (record (:host str) (:port Port) (:tls (? bool)) (:timeout :opt i64)))\n", "(def (get-host r) ((cfg (record (:host str) &open r))) -> str (get cfg ':host))\n", "(def (with-host r) ((cfg (record (:host str) &open r)) (h str))\n", "  -> (record (:host str) &open r)\n", "  (put cfg ':host h))\n", "(def bump ((c (!record (:host str) (:port i64)))) -> (!record (:host str) (:port i64))\n", "  (put c ':port 443))\n");
    let s_rec_long = "(type BigCfg (record (:host str) (:port i64) (:tls (? bool)) (:timeout :opt i64) (:retries :opt i64) &open r))\n";
    let s_rec_long_out = concat("(type BigCfg\n", "  (record\n", "    (:host str)\n", "    (:port i64)\n", "    (:tls (? bool))\n", "    (:timeout :opt i64)\n", "    (:retries :opt i64)\n", "    &open r))\n");
    xaf_all_pass(
        xaf_st_unchanged("t15-records-inline-and-open-row", s_rec_inline, all),
        xaf_st_case("t15-records-long-wraps-with-open-last", s_rec_long, s_rec_long_out, all),
        xaf_st_thread_typing(
            "t15-record-uniq-threading-safety",
            all,
            "(import ext)\n",
            ("(def f-rec ((c (record (:k str)))) -> (record (:k str))")("c", "a", "b", None),
            ("(def f-urec ((c (!record (:k str)))) -> (!record (:k str))")("c", "a", "b", true)
        ),
        xaf_st_cmt_ok(
            "t15-records-and-where-comments-preserved",
            concat(";; Config record\n", "(type Cfg (record (:host str) ; hostname\n", "                  (:timeout :opt i64) ; ms\n", "                  &open r))\n", "(def (f a b :where (Convert a b)) ((x a)) -> b ; return-only\n", "  (let ((y (convert x))) (let ((z y)) z)))\n"),
            all
        ),
        xaf_st_cmt_ok(
            "t15-where-eol-and-c0-leading-comments-preserved",
            concat("(def (load-a s :where ; where eol\n", "  (Store s\n", "    (!io !fs))\n", "  (Show s)) ((x s)) -> str\n", "  (store-get x))\n", "(def (load-b s :where\n", "  ; c0 leading\n", "  (Show s)\n", "  (Store s\n", "    (!io !fs))) ((x s)) -> str\n", "  (store-get x))\n"),
            all
        ),
        xaf_st_case(
            "t15-where-pre-comment-breaks-after-open-paren",
            concat("(def (load-a s ; cmt\n", "  :where (Store s\n", "    (!io !fs))) ((x s)) -> str\n", "  (store-get x))\n"),
            concat("(def (\n", "       load-a\n", "       s ; cmt\n", "       :where (Store s (!io !fs)))\n", "  ((x s)) -> str\n", "  (store-get x))\n"),
            all
        ),
        {
            let pad = xaf_st_repeat(
                60,
                ";; xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx\n",
                None
            );
            let big_src = concat(pad, s_rec_long);
            let (ok1, chg1, out1) = xaf_format_source(big_src, all);
            let (ok2, chg2, out2) = xaf_format_source(out1, all);
            if (al_truthy(&(ok1)) &&
                al_truthy(&(chg1)) &&
                (out1 == concat(pad, s_rec_long_out)) &&
                al_truthy(&(ok2)) &&
                (!al_truthy(&(chg2))) &&
                (out2 == out1)) {
                print("  [PASS] t15-stream-mode-parity-and-idempotence");
                true
            } else {
                print(concat("[FAIL] t15-stream-mode-parity-and-idempotence:\n", out1));
                None
            }
        }
    )
}

/// Run all Wave-T15 formatting self-test groups.
// !caps: (!io !fs !exec)
pub fn xaf_run_wave_t15_self_tests() -> Val {
    xaf_all_pass(xaf_st_t15_traits(), xaf_st_t15_assoc(), xaf_st_t15_records())
}

