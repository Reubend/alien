// [Alien pure view (rust) | 94 fns, 0 structs | 0 effectful]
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

/// True for the length index of a length-indexed `(vec E N)`: an integer literal, a length variable symbol, or a
/// compound linear length expression headed by `+`, `-` or `*`.
pub fn xa_ref_len_idx_p(x: Val) -> Val {
    if (numberp(x) && (!f64p(x))) {
        true
    } else {
        if (symbolp(x) && (!x.is_none())) {
            true
        } else {
            if pairp(x) {
                if al_truthy(&(xa_asm_proper_list_p(x))) {
                    if symbolp(head(x)) {
                        (if (!head(x).is_none()) { xa_str_in(head(x).to_string(), "+", "-", "*") } else { None })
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
}

/// Splits a container annotation whose element types may carry refinements into `(kind key-type elem-type)`:
/// `(list E)`, `(vec E)`, `(vec E N)`, `(&vec E)`, `(&vec E N)`, `(pvec E)` give a nil key type and `(map K V)` /
/// `(&map K V)` give both; a unique `(!vec E)` / `(!vec E N)` / `(!map K V)` reports kind `"uniq"`. Nil for every
/// other type, including a head the unit declares itself.
pub fn xa_ref_ctr_parts(rawt: Val, tnames: Val) -> Val {
    if (pairp(rawt) &&
        al_truthy(&(xa_asm_proper_list_p(rawt))) &&
        symbolp(head(rawt)) &&
        (!head(rawt).is_none())) {
        let h = xa_ref_low(head(rawt));
        let n = xa_list_len(rawt);
        if (!((xa_sb_has_p(h, tnames)).is_none())) {
            None
        } else if ((n == 2) && al_truthy(&(xa_str_in(h, "list", "vec", "pvec")))) {
            vec![h, None, nth(1, rawt)]
        } else if ((n == 2) && al_truthy(&(xa_str_in(h, "vector", "&vec")))) {
            vec!["vec", None, nth(1, rawt)]
        } else if ((n == 3) &&
            al_truthy(&(xa_str_in(h, "vec", "vector", "&vec"))) &&
            al_truthy(&(xa_ref_len_idx_p(nth(2, rawt))))) {
            vec!["vec", None, nth(1, rawt)]
        } else if ((n == 3) && al_truthy(&(xa_str_in(h, "map", "&map")))) {
            vec!["map", nth(1, rawt), nth(2, rawt)]
        } else if ((n == 2) && (h == "!vec")) {
            vec!["uniq", None, nth(1, rawt)]
        } else if ((n == 3) && (h == "!vec") && al_truthy(&(xa_ref_len_idx_p(nth(2, rawt))))) {
            vec!["uniq", None, nth(1, rawt)]
        } else if ((n == 3) && (h == "!map")) {
            vec!["uniq", nth(1, rawt), nth(2, rawt)]
        } else {
            None
        }
    } else {
        None
    }
}

/// True for an alias target the container-alias table follows: a non-borrow container form (whose head the unit does
/// not redeclare), a nullable `(? T)`, or another alias name (`(type MorePorts Ports)`).
pub fn xa_ref_talias_target_p(tgt: Val, tnames: Val) -> Val {
    if xa_bor_type_p(tgt).is_none() {
        if (!((xa_ref_ctr_parts(tgt, tnames)).is_none())) {
            true
        } else {
            if (symbolp(tgt) && (!tgt.is_none()) && (!(al_eq(tgt, true)))) {
                true
            } else {
                if pairp(tgt) {
                    if al_truthy(&(xa_asm_proper_list_p(tgt))) {
                        (if (xa_list_len(tgt) == 2) { xa_rec_sym_is_p(head(tgt), "?") } else { None })
                    } else {
                        None
                    }
                } else {
                    None
                }
            }
        }
    } else {
        None
    }
}

/// Container-alias table entry of a 0-arity `(type Name T)` whose target `xa-ref-talias-target-p` accepts.
pub fn xa_ref_ctr_alias_entry(f: Val, tnames: Val, acc: Val) -> Val {
    if (pairp(f) &&
        symbolp(head(f)) &&
        (xa_ref_low(head(f)) == "type") &&
        al_truthy(&(xa_asm_proper_list_p(f))) &&
        (xa_list_len(f) == 3) &&
        symbolp(nth(1, f)) &&
        (!((nth(1, f)).is_none())) &&
        al_truthy(&(xa_ref_talias_target_p(nth(2, f), tnames)))) {
        xa_avl_put(xa_ref_low(nth(1, f)), nth(2, f), acc)
    } else {
        acc
    }
}

/// Collects the unit's container-valued aliases (`(type Ports (vec Port))`) so a parameter typed by the alias
/// name carries the element refinement of its target.
pub fn xa_ref_collect_ctr_aliases(forms: Val, tnames: Val, acc: Val) -> Val {
    if forms.is_none() {
        acc
    } else {
        xa_ref_collect_ctr_aliases(tail(forms), tnames, xa_ref_ctr_alias_entry(head(forms), tnames, acc))
    }
}

/// True when expanding the container alias named `nm` (a key of `ctab`) never re-enters an alias on its own expansion
/// path, so the element-predicate recursion through `xa-ref-type-pred` and `xa-ref-ctr-alias-pred` is finite. The walk
/// reads the types that recursion reads (`xa-ref-ctr-acyc-type`), never a predicate, which is code: a binder `p` of
/// `(type P (vec (i64 p (> p 0))))` names no alias.
pub fn xa_ref_ctr_acyclic_p(nm: Val, ctab: Val, ratab: Val, tnames: Val) -> Val {
    xa_ref_ctr_acyc_walk(vec![cons(0, string_to_symbol(nm))], ctab, ratab, tnames, None, 0)
}

/// Depth-first worker of `xa-ref-ctr-acyclic-p` over `(tag . x)` items: tag 0 enters type `x`, tag 1 leaves alias `x`.
/// `st` maps each alias on the current path to 1 and each finished one to 2, so an alias two paths share (`X` of
/// `(type A (map X X))`) is walked once and is no cycle. The starting name used to be a string the walk never matched,
/// so nothing was ever pruned and `(type A (map str A))` overflowed the compiler's stack. Past its node budget the walk
/// fails closed instead of dropping the alias's element checks.
pub fn xa_ref_ctr_acyc_walk(stk: Val, ctab: Val, ratab: Val, tnames: Val, st: Val, n: Val) -> Val {
    if stk.is_none() {
        true
    } else if (n > 65536) {
        panic!("{}", "Type error: container type alias expansion too large to check for cycles");
    } else if (head(head(stk)) == 1) {
        xa_ref_ctr_acyc_walk(tail(stk), ctab, ratab, tnames, xa_avl_put(tail(head(stk)), 2, st), (n + 1))
    } else {
        xa_ref_ctr_acyc_type(head(xa_ref_unwrap_opt(tail(head(stk)), 0)), tail(stk), ctab, ratab, tnames, st, (n + 1))
    }
}

/// One tag-0 item of `xa-ref-ctr-acyc-walk`, its `(? ...)` wrappers peeled: a container alias name, or a record alias
/// name (`xa-rec-refine-target`), is entered unless it is on the path (a cycle) or finished, and any other type pushes
/// the types inside it (`xa-ref-type-kids`).
pub fn xa_ref_ctr_acyc_type(u: Val, rem: Val, ctab: Val, ratab: Val, tnames: Val, st: Val, n: Val) -> Val {
    let nm = (if (symbolp(u) && (!u.is_none())) { xa_ref_low(u) } else { "" });
    let tgt = (if (nm == "") { None } else { (if (!((xa_sb_get_val(nm, ctab)).is_none())) { xa_sb_get_val(nm, ctab) } else { xa_rec_refine_target(u, ratab) }) });
    let s = (if tgt.is_none() { None } else { xa_sb_get_val(nm, st) });
    if (s == 1) {
        None
    } else if (s == 2) {
        xa_ref_ctr_acyc_walk(rem, ctab, ratab, tnames, st, n)
    } else if (!tgt.is_none()) {
        xa_ref_ctr_acyc_walk(cons(cons(0, tgt), cons(cons(1, nm), rem)), ctab, ratab, tnames, xa_avl_put(nm, 1, st), n)
    } else {
        xa_ref_ctr_acyc_walk(xa_ref_ctr_acyc_push(xa_ref_type_kids(u, tnames), rem), ctab, ratab, tnames, st, n)
    }
}

/// Pushes each type of `ts` onto the worklist of `xa-ref-ctr-acyc-walk` as a tag-0 item.
pub fn xa_ref_ctr_acyc_push(ts: Val, stk: Val) -> Val {
    if ts.is_none() {
        stk
    } else {
        xa_ref_ctr_acyc_push(tail(ts), cons(cons(0, head(ts)), stk))
    }
}

/// Keeps only the container aliases whose expansion is acyclic (`xa-ref-ctr-acyclic-p`); a cyclic one is left for the
/// type-alias expander to reject with its own diagnostic.
pub fn xa_ref_ctr_prune(names: Val, ctab: Val, ratab: Val, tnames: Val, acc: Val) -> Val {
    if names.is_none() {
        acc
    } else {
        xa_ref_ctr_prune(tail(names), ctab, ratab, tnames, if al_truthy(&(xa_ref_ctr_acyclic_p(head(names), ctab, ratab, tnames))) {
            xa_avl_put(head(names), xa_sb_get_val(head(names), ctab), acc)
        } else {
            acc
        })
    }
}

/// The types directly inside a type the refinement checks read through, its `(? ...)` wrappers already peeled: the
/// field types of an inline record (`xa-ref-rec-leaves`) or the key and element types of a container
/// (`xa-ref-ctr-elems`); nil for any other type.
pub fn xa_ref_type_kids(u: Val, tnames: Val) -> Val {
    if al_truthy(&(xa_rec_type_p(u))) {
        xa_ref_rec_leaves(vec![u], None)
    } else {
        xa_ref_ctr_elems(u, tnames)
    }
}

/// The leaf types of a worklist of types read through `(? ...)` wrappers, inline record field types and container key
/// and element types (`xa-ref-type-kids`): the positions whose refinement specs a record or element check runs.
pub fn xa_ref_spec_leaves(stk: Val, tnames: Val, acc: Val) -> Val {
    if stk.is_none() {
        acc
    } else {
        let u = head(xa_ref_unwrap_opt(head(stk), 0));
        let ks = xa_ref_type_kids(u, tnames);
        if ks.is_none() {
            xa_ref_spec_leaves(tail(stk), tnames, cons(u, acc))
        } else {
            xa_ref_spec_leaves(xa_append_fast(ks, tail(stk)), tnames, acc)
        }
    }
}

/// Element variable of the generated element-check `lambda`; each nesting level rebinds the same reserved name,
/// and the reserved `__xa_` namespace keeps user code from capturing it.
pub fn xa_ref_el_var() -> Val {
    sym("__xa_re")
}

/// `(lambda ((__xa_re any)) pred)` checking one element against `etype`, or nil when the element type is
/// unrefined. The binder is typed `any` (the container's own guard already checks element kinds), so
/// `--strict-types` accepts the lambda and no alias inside a generated predicate needs expanding.
pub fn xa_ref_el_lam(etype: Val, rtab: Val, tnames: Val, tpset: Val, ctx: Val) -> Val {
    if etype.is_none() {
        None
    } else {
        let r = xa_ref_type_pred(etype, xa_ref_el_var(), rtab, tnames, tpset, ctx);
        if r.is_none() {
            None
        } else {
            vec![sym("lambda"), vec![vec![xa_ref_el_var(), sym("any")]], tail(r)]
        }
    }
}

/// Rejects an element refinement inside a unique `!vec` / `!map`: the generated all-elements check would read a
/// linear value outside its single owner, so it fails closed rather than dropping the predicate.
pub fn xa_ref_ctr_uniq_chk(lk: Val, lv: Val, ctx: Val) -> Val {
    if (lk.is_none() && lv.is_none()) {
        true
    } else {
        panic!("{}", concat("Type error: refined element type in a unique container is not supported in ", concat(ctx, "; use (vec T) / (map K V)")));
    }
}

/// All-elements predicate over `to` of a container split by `xa-ref-ctr-parts`: a call of the shadow-proof,
/// tail-recursive `__xa_ref_all_<kind>` loop the desugaring appends to the unit, or nil when no element (or map
/// key) type is refined.
pub fn xa_ref_ctr_pred(parts: Val, to: Val, rtab: Val, tnames: Val, tpset: Val, ctx: Val) -> Val {
    let kind = nth(0, parts);
    let lk = xa_ref_el_lam(nth(1, parts), rtab, tnames, tpset, ctx);
    let lv = xa_ref_el_lam(nth(2, parts), rtab, tnames, tpset, ctx);
    if (kind == "uniq") {
        let _u = xa_ref_ctr_uniq_chk(lk, lv, ctx);
        None
    } else if (lk.is_none() && lv.is_none()) {
        None
    } else if (kind == "list") {
        vec![sym("__xa_ref_all_list"), to, lv]
    } else if (kind == "vec") {
        vec![sym("__xa_ref_all_vec"), to, lv, 0, vec![sym("__xa_b_len"), to]]
    } else if (kind == "pvec") {
        vec![sym("__xa_ref_all_pvec"), to, lv]
    } else {
        vec![sym("__xa_ref_all_map"), to, vec![sym("__xa_b_map-keys"), to], lk, lv]
    }
}

/// `(base . pred)` of a container annotation with a refined element type, the base keeping its spelling with inline
/// element refinements stripped (`xa-rec-strip-ref`); nil when nothing inside is refined.
pub fn xa_ref_ctr_type_pred(rawt: Val, to: Val, rtab: Val, tnames: Val, tpset: Val, ctx: Val) -> Val {
    let parts = xa_ref_ctr_parts(rawt, tnames);
    if parts.is_none() {
        None
    } else {
        let p = xa_ref_ctr_pred(parts, to, rtab, tnames, tpset, ctx);
        if p.is_none() {
            None
        } else {
            cons(xa_rec_strip_ref(rawt, tnames, tpset), p)
        }
    }
}

/// `(Name . pred)` for an alias name of the container-alias table (`Ports` from `(type Ports (vec Port))`, a chained
/// `(type MorePorts Ports)`, a nullable `(type OptPorts (? (vec Port)))`), or nil. The table is pruned acyclic, so
/// the recursion through `xa-ref-type-pred` is finite.
pub fn xa_ref_ctr_alias_pred(rawt: Val, to: Val, rtab: Val, tnames: Val, tpset: Val, ctx: Val) -> Val {
    let tgt = xa_sb_get_val(xa_ref_low(rawt), xa_sb_get_val(" ?ctralias", rtab));
    if tgt.is_none() {
        None
    } else {
        let r = xa_ref_type_pred(tgt, to, rtab, tnames, tpset, ctx);
        if r.is_none() {
            None
        } else {
            cons(rawt, tail(r))
        }
    }
}

/// Final non-alias target of a container-alias chain from `t0` (following alias names and peeling `(? ...)`),
/// bounded by 32 hops; `t0` itself when it is no alias.
pub fn xa_ref_ctab_final(t0: Val, rtab: Val, n: Val) -> Val {
    let t1 = head(xa_ref_unwrap_opt(t0, 0));
    if (symbolp(t1) && (!t1.is_none()) && (n < 32)) {
        let tgt = xa_sb_get_val(xa_ref_low(t1), xa_sb_get_val(" ?ctralias", rtab));
        if tgt.is_none() {
            t1
        } else {
            xa_ref_ctab_final(tgt, rtab, (n + 1))
        }
    } else {
        t1
    }
}

/// Strips inline element refinements out of a container annotation (`(vec (i64 p (> p 0)))` -> `(vec i64)`) at
/// any depth, through `xa-rec-strip-ref` so records nested in elements and containers nested in record fields agree.
pub fn xa_ref_ctr_strip(rawt: Val, tnames: Val, tpset: Val) -> Val {
    cons(head(rawt), xa_ref_ctr_strip_items(tail(rawt), tnames, tpset, None))
}

/// Strips each type argument of a container annotation.
pub fn xa_ref_ctr_strip_items(xs: Val, tnames: Val, tpset: Val, acc: Val) -> Val {
    if pairp(xs).is_none() {
        reverse(acc)
    } else {
        xa_ref_ctr_strip_items(tail(xs), tnames, tpset, cons(xa_rec_strip_ref(head(xs), tnames, tpset), acc))
    }
}

/// True when a type nests a list of 3+ items inside a container element position (also under `(? ...)` and
/// record fields), the shallow signal that an inline element refinement may be present.
pub fn xa_ref_ctr_scan_p(typ: Val) -> Val {
    xa_ref_ctr_scan_loop(vec![cons(typ, None)], 0)
}

/// Worklist worker of `xa-ref-ctr-scan-p`; each item is `(type . inside-element-p)`.
pub fn xa_ref_ctr_scan_loop(stk: Val, n: Val) -> Val {
    if (stk.is_none() || (n > 4096)) {
        None
    } else {
        let x = head(head(stk));
        let inel = tail(head(stk));
        let rem = tail(stk);
        let parts = xa_ref_ctr_parts(x, None);
        if (!parts.is_none()) {
            xa_ref_ctr_scan_loop(cons(cons(nth(2, parts), true), cons(cons(nth(1, parts), true), rem)), (n + 1))
        } else if (if pairp(x) { xa_asm_proper_list_p(x) } else { None }).is_none() {
            xa_ref_ctr_scan_loop(rem, (n + 1))
        } else if ((xa_list_len(x) == 2) && al_truthy(&(xa_rec_sym_is_p(head(x), "?")))) {
            xa_ref_ctr_scan_loop(cons(cons(nth(1, x), inel), rem), (n + 1))
        } else if al_truthy(&(xa_rec_type_p(x))) {
            xa_ref_ctr_scan_loop(xa_ref_ctr_scan_rec(tail(x), rem), (n + 1))
        } else if (al_truthy(&(inel)) && al_truthy(&(xa_ref_spec_maybe_p(x)))) {
            true
        } else {
            xa_ref_ctr_scan_loop(rem, (n + 1))
        }
    }
}

/// Pushes the field types of a record's items onto the container scan worklist (not as element positions).
pub fn xa_ref_ctr_scan_rec(items: Val, stk: Val) -> Val {
    if pairp(items).is_none() {
        stk
    } else if (pairp(head(items)) &&
        al_truthy(&(xa_asm_proper_list_p(head(items)))) &&
        (xa_list_len(head(items)) >= 2)) {
        xa_ref_ctr_scan_rec(tail(items), cons(cons(head(reverse(head(items))), None), stk))
    } else {
        xa_ref_ctr_scan_rec(tail(items), stk)
    }
}

/// Collects, as a lookup set, every generated `__xa_ref_all_<kind>` loop name the worklist `stk` of rewritten forms
/// mentions outside quoted data.
pub fn xa_ref_ctr_used(stk: Val, acc: Val) -> Val {
    if stk.is_none() {
        acc
    } else if pairp(head(stk)) {
        let x = head(stk);
        if (symbolp(head(x)) && al_truthy(&(xa_str_in(xa_ref_low(head(x)), "quote", "quasiquote")))) {
            xa_ref_ctr_used(tail(stk), acc)
        } else {
            xa_ref_ctr_used(cons(head(x), cons(tail(x), tail(stk))), acc)
        }
    } else if (symbolp(head(stk)) &&
        (!head(stk).is_none()) &&
        al_truthy(&(xa_ref_prefix_p(head(stk).to_string(), "__xa_ref_all_")))) {
        xa_ref_ctr_used(tail(stk), xa_avl_put(head(stk).to_string(), true, acc))
    } else {
        xa_ref_ctr_used(tail(stk), acc)
    }
}

/// Generated all-elements loop of one container kind: tail recursive, element reads through the shadow-proof
/// `__xa_b_` builtins (a `pvec` through the private stdlib readers `xa-pvec-len` / `xa-pvec-ref`, which no user
/// definition may replace, read inside the top-level helper so no local binding can shadow them either), and a map
/// checks each key and value test that is present.
pub fn xa_ref_ctr_helper(nm: Val) -> Val {
    if (nm == "__xa_ref_all_list") {
        vec![
            sym("def-"),
            sym("__xa_ref_all_list"),
            vec![sym("xs"), sym("f")],
            vec![
                sym("if"),
                vec![sym("__xa_b_pairp"), sym("xs")],
                vec![
                    sym("if"),
                    vec![sym("__xa_b_funcall"), sym("f"), vec![sym("__xa_b_car"), sym("xs")]],
                    vec![sym("__xa_ref_all_list"), vec![sym("__xa_b_cdr"), sym("xs")], sym("f")],
                    None
                ],
                true
            ]
        ]
    } else if (nm == "__xa_ref_all_vec") {
        vec![
            sym("def-"),
            sym("__xa_ref_all_vec"),
            vec![vec![sym("v"), string_to_symbol("&vec")], sym("f"), sym("i"), sym("n")],
            vec![
                sym("if"),
                vec![sym("__xa_b_fx<"), sym("i"), sym("n")],
                vec![
                    sym("if"),
                    vec![sym("__xa_b_funcall"), sym("f"), vec![sym("__xa_b_at"), sym("v"), sym("i")]],
                    vec![sym("__xa_ref_all_vec"), sym("v"), sym("f"), vec![sym("__xa_b_fx+"), sym("i"), 1], sym("n")],
                    None
                ],
                true
            ]
        ]
    } else if (nm == "__xa_ref_all_pvec") {
        vec![
            sym("def-"),
            sym("__xa_ref_all_pvec"),
            vec![sym("v"), sym("f")],
            vec![sym("__xa_ref_all_pvec_l"), sym("v"), sym("f"), 0, vec![sym("xa-pvec-len"), sym("v")]]
        ]
    } else if (nm == "__xa_ref_all_pvec_l") {
        vec![
            sym("def-"),
            sym("__xa_ref_all_pvec_l"),
            vec![sym("v"), sym("f"), sym("i"), sym("n")],
            vec![
                sym("if"),
                vec![sym("__xa_b_fx<"), sym("i"), sym("n")],
                vec![
                    sym("if"),
                    vec![sym("__xa_b_funcall"), sym("f"), vec![sym("xa-pvec-ref"), sym("v"), sym("i")]],
                    vec![sym("__xa_ref_all_pvec_l"), sym("v"), sym("f"), vec![sym("__xa_b_fx+"), sym("i"), 1], sym("n")],
                    None
                ],
                true
            ]
        ]
    } else {
        vec![
            sym("def-"),
            sym("__xa_ref_all_map"),
            vec![vec![sym("m"), string_to_symbol("&map")], sym("ks"), sym("kf"), sym("vf")],
            vec![
                sym("if"),
                vec![sym("__xa_b_pairp"), sym("ks")],
                vec![
                    sym("if"),
                    vec![
                        sym("if"),
                        vec![sym("__xa_b_null"), sym("kf")],
                        true,
                        vec![sym("__xa_b_funcall"), sym("kf"), vec![sym("__xa_b_car"), sym("ks")]]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("if"),
                            vec![sym("__xa_b_null"), sym("vf")],
                            true,
                            vec![
                                sym("__xa_b_funcall"),
                                sym("vf"),
                                vec![sym("__xa_b_map-get"), sym("m"), vec![sym("__xa_b_car"), sym("ks")]]
                            ]
                        ],
                        vec![sym("__xa_ref_all_map"), sym("m"), vec![sym("__xa_b_cdr"), sym("ks")], sym("kf"), sym("vf")],
                        None
                    ],
                    None
                ],
                true
            ]
        ]
    }
}

/// True when the unit already defines `nm` at top level (a second desugaring run over its own output).
pub fn xa_ref_defines_p(forms: Val, nm: Val) -> Val {
    if forms.is_none() {
        None
    } else if (pairp(head(forms)) &&
        pairp(tail(head(forms))) &&
        symbolp(nth(1, head(forms))) &&
        ((nth(1, head(forms))).to_string() == nm)) {
        true
    } else {
        xa_ref_defines_p(tail(forms), nm)
    }
}

/// Appends the generated loop of every container kind the rewritten unit references and does not define yet.
pub fn xa_ref_ctr_add_helpers(forms: Val) -> Val {
    let used = xa_ref_ctr_used(forms, None);
    if used.is_none() {
        forms
    } else {
        xa_append_fast(
            forms,
            xa_ref_ctr_helpers_for(vec![
                "__xa_ref_all_list",
                "__xa_ref_all_vec",
                "__xa_ref_all_pvec",
                "__xa_ref_all_pvec_l",
                "__xa_ref_all_map"
            ], used, forms, None)
        )
    }
}

/// Helper definitions for the used, not yet defined loop names of `nms`.
pub fn xa_ref_ctr_helpers_for(nms: Val, used: Val, forms: Val, acc: Val) -> Val {
    if nms.is_none() {
        reverse(acc)
    } else if (((!((xa_sb_has_p(head(nms), used)).is_none())) ||
            ((head(nms) == "__xa_ref_all_pvec_l") &&
                (!((xa_sb_has_p("__xa_ref_all_pvec", used)).is_none())))) &&
        (xa_ref_defines_p(forms, head(nms))).is_none()) {
        xa_ref_ctr_helpers_for(tail(nms), used, forms, cons(xa_ref_ctr_helper(head(nms)), acc))
    } else {
        xa_ref_ctr_helpers_for(tail(nms), used, forms, acc)
    }
}

/// Value variable of a generated write check; reserved, so user code can neither bind nor capture it.
pub fn xa_ref_wr_var() -> Val {
    sym("__xa_rv")
}

/// Container parts `(kind key-type elem-type)` a declared binder type denotes, peeling `(? ...)` and following
/// container-alias chains; nil when the type is no container.
pub fn xa_ref_wr_parts(rawt: Val, rtab: Val, tnames: Val) -> Val {
    xa_ref_ctr_parts(xa_ref_ctab_final(rawt, rtab, 0), tnames)
}

/// Name a `let` / `let*` binding, `lambda` parameter or `bind` variable entry introduces (`x`, `(x T)`, `(x init)`,
/// `((x T) init)`), with its declared type when the entry carries one: `(name . type-or-nil)`, or nil.
pub fn xa_ref_wr_bnd(b: Val, let_p: Val) -> Val {
    if (symbolp(b) && (!b.is_none())) {
        cons(b, None)
    } else if pairp(b).is_none() {
        None
    } else if (pairp(head(b)) && symbolp(head(head(b))) && pairp(tail(head(b)))) {
        cons(head(head(b)), nth(1, head(b)))
    } else if (symbolp(head(b)) && al_truthy(&(let_p))) {
        cons(head(b), None)
    } else if (symbolp(head(b)) && pairp(tail(b))) {
        cons(head(b), nth(1, b))
    } else if symbolp(head(b)) {
        cons(head(b), None)
    } else {
        None
    }
}

/// Extends the write-check scope with one binder: a typed binder records its declared type, an untyped one
/// shadows any outer tracked binder of the same name.
pub fn xa_ref_wr_env_add(env: Val, nb: Val) -> Val {
    if (nb.is_none() || head(nb).is_none()) {
        env
    } else {
        xa_avl_put(xa_ref_low(head(nb)), (if tail(nb).is_none() { " ?sh" } else { tail(nb) }), env)
    }
}

/// Receiver a write or alias names, seen through `(progn ... last)` wrappers: the symbol or the original form.
pub fn xa_ref_wr_recv(c: Val) -> Val {
    if (pairp(c) &&
        symbolp(head(c)) &&
        (xa_ref_low(head(c)) == "progn") &&
        pairp(tail(c)) &&
        al_truthy(&(xa_asm_proper_list_p(c)))) {
        xa_ref_wr_recv(head(reverse(c)))
    } else {
        c
    }
}

/// One `let` binding `(nm init)` as a scope entry: an untyped binding whose initializer names a tracked binder of
/// `oenv` (directly or through `progn`) inherits that binder's declared type, so `(let ((ys xs)) ...)` keeps the
/// write check; every other entry goes through `xa-ref-wr-bnd`.
pub fn xa_ref_wr_let_bnd(b: Val, oenv: Val) -> Val {
    let init = if (pairp(b) && symbolp(head(b)) && pairp(tail(b)) && tail(tail(b)).is_none()) {
        xa_ref_wr_recv(nth(1, b))
    } else {
        None
    };
    let ty = if (symbolp(init) && (!init.is_none())) {
        xa_sb_get_val(xa_ref_low(init), oenv)
    } else {
        None
    };
    if (ty.is_none() || (ty == " ?sh")) {
        xa_ref_wr_bnd(b, true)
    } else {
        cons(head(b), ty)
    }
}

/// Extends `env` with every binding of a parallel `let` list, initializers read in the outer scope `oenv`.
pub fn xa_ref_wr_env_lets(env: Val, bs: Val, oenv: Val) -> Val {
    if pairp(bs).is_none() {
        env
    } else {
        xa_ref_wr_env_lets(xa_ref_wr_env_add(env, xa_ref_wr_let_bnd(head(bs), oenv)), tail(bs), oenv)
    }
}

/// Extends the scope with every entry of a binding or parameter list.
pub fn xa_ref_wr_env_adds(env: Val, bs: Val, let_p: Val) -> Val {
    if pairp(bs).is_none() {
        env
    } else {
        xa_ref_wr_env_adds(xa_ref_wr_env_add(env, xa_ref_wr_bnd(head(bs), let_p)), tail(bs), let_p)
    }
}

/// Shadows every variable a pattern (a `match`/`recv-match`/`if-match`/`when-match` pattern or loop spec) binds,
/// handling `record` puns/sub-patterns and `(: pat T)` type patterns without shadowing default expressions or types.
pub fn xa_ref_wr_env_shadow(stk: Val, env: Val) -> Val {
    if stk.is_none() {
        env
    } else if pairp(head(stk)) {
        let p = head(stk);
        let hn = (if symbolp(head(p)) { xa_ref_low(head(p)) } else { "" });
        if al_truthy(&(xa_str_in(hn, "quote", "__xa_vec_lit"))) {
            xa_ref_wr_env_shadow(tail(stk), env)
        } else if (hn == "record") {
            xa_ref_wr_env_shadow(xa_ref_fv_push_rec_items(tail(p), tail(stk)), env)
        } else if ((hn == ":") && al_truthy(&(xa_asm_proper_list_p(p))) && (xa_list_len(p) == 3)) {
            xa_ref_wr_env_shadow(cons(nth(1, p), tail(stk)), env)
        } else {
            xa_ref_wr_env_shadow(cons(head(p), cons(tail(p), tail(stk))), env)
        }
    } else if (symbolp(head(stk)) && (!head(stk).is_none())) {
        xa_ref_wr_env_shadow(tail(stk), xa_avl_put(xa_ref_low(head(stk)), " ?sh", env))
    } else {
        xa_ref_wr_env_shadow(tail(stk), env)
    }
}

/// Plan items walking every element of `xs` as an expression under `env` (an improper tail stays verbatim).
pub fn xa_ref_wr_items(xs: Val, env: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else if pairp(xs).is_none() {
        xa_rev_prepend(acc, vec![cons(sym("tail"), xs)])
    } else {
        xa_ref_wr_items(tail(xs), env, cons(vec![sym("e"), head(xs), env], acc))
    }
}

/// Plan items of a parallel `let` binding list: each initializer under the outer scope.
pub fn xa_ref_wr_let_items(bs: Val, env: Val, acc: Val) -> Val {
    if bs.is_none() {
        reverse(acc)
    } else if pairp(bs).is_none() {
        xa_rev_prepend(acc, vec![cons(sym("tail"), bs)])
    } else if (pairp(head(bs)) &&
        al_truthy(&(xa_asm_proper_list_p(head(bs)))) &&
        (xa_list_len(head(bs)) == 2)) {
        xa_ref_wr_let_items(tail(bs), env, cons(
            vec![sym("s"), vec![cons(sym("r"), head(head(bs))), vec![sym("e"), nth(1, head(bs)), env]]],
            acc
        ))
    } else {
        xa_ref_wr_let_items(tail(bs), env, cons(cons(sym("r"), head(bs)), acc))
    }
}

/// Plan items of a sequential `let*` binding list: each initializer under the scope its predecessors extend;
/// returns `(items . body-env)`.
pub fn xa_ref_wr_letstar_items(bs: Val, env: Val, acc: Val) -> Val {
    if bs.is_none() {
        cons(reverse(acc), env)
    } else if pairp(bs).is_none() {
        cons(xa_rev_prepend(acc, vec![cons(sym("tail"), bs)]), env)
    } else if (pairp(head(bs)) &&
        al_truthy(&(xa_asm_proper_list_p(head(bs)))) &&
        (xa_list_len(head(bs)) == 2)) {
        xa_ref_wr_letstar_items(tail(bs), xa_ref_wr_env_add(env, xa_ref_wr_let_bnd(head(bs), env)), cons(
            vec![sym("s"), vec![cons(sym("r"), head(head(bs))), vec![sym("e"), nth(1, head(bs)), env]]],
            acc
        ))
    } else {
        xa_ref_wr_letstar_items(tail(bs), xa_ref_wr_env_add(env, xa_ref_wr_bnd(head(bs), true)), cons(cons(sym("r"), head(bs)), acc))
    }
}

/// Plan items of `match` / `case` / `recv-match` clauses: a `match`/`recv-match` pattern walks record default
/// expressions under `env` and shadows its bound variables for the guard and body; `case` keys stay verbatim.
pub fn xa_ref_wr_clause_items(cls: Val, env: Val, pat_p: Val, acc: Val) -> Val {
    if cls.is_none() {
        reverse(acc)
    } else if pairp(cls).is_none() {
        xa_rev_prepend(acc, vec![cons(sym("tail"), cls)])
    } else if (pairp(head(cls)) && al_truthy(&(xa_asm_proper_list_p(head(cls))))) {
        let cenv = (if al_truthy(&(pat_p)) { xa_ref_wr_env_shadow(vec![head(head(cls))], env) } else { env });
        let hitem = if al_truthy(&(pat_p)) {
            vec![sym("p"), head(head(cls)), env]
        } else {
            cons(sym("r"), head(head(cls)))
        };
        xa_ref_wr_clause_items(tail(cls), env, pat_p, cons(vec![sym("s"), cons(hitem, xa_ref_wr_items(tail(head(cls)), cenv, None))], acc))
    } else {
        xa_ref_wr_clause_items(tail(cls), env, pat_p, cons(cons(sym("r"), head(cls)), acc))
    }
}

/// Plan items of `cond` clauses: every element of a clause (test and body) is walked as an expression, but the
/// clause list itself is never a call, so `(cond (vec-set xs 0 0) ...)` is not mistaken for a write.
pub fn xa_ref_wr_cond_items(cls: Val, env: Val, acc: Val) -> Val {
    if cls.is_none() {
        reverse(acc)
    } else if pairp(cls).is_none() {
        xa_rev_prepend(acc, vec![cons(sym("tail"), cls)])
    } else if pairp(head(cls)) {
        xa_ref_wr_cond_items(tail(cls), env, cons(vec![sym("s"), xa_ref_wr_items(head(cls), env, None)], acc))
    } else {
        xa_ref_wr_cond_items(tail(cls), env, cons(cons(sym("r"), head(cls)), acc))
    }
}

/// Plan items of a `lambda`: parameters and an optional `-> T` stay verbatim, the body is walked under the
/// parameters' scope (a typed refined-container parameter is tracked).
pub fn xa_ref_wr_lam_items(x: Val, env: Val) -> Val {
    let benv = xa_ref_wr_env_adds(env, nth(1, x), None);
    let rest = tail(tail(x));
    let arrow = (
        pairp(rest) &&
        (symbolp(head(rest)) && ((xa_ref_low(head(rest)) == "->") && pairp(tail(rest))))
    );
    cons(
        cons(sym("r"), head(x)),
        cons(
            cons(sym("r"), nth(1, x)),
            if al_truthy(&(arrow)) {
                cons(
                    cons(sym("r"), head(rest)),
                    cons(cons(sym("r"), nth(1, rest)), xa_ref_wr_items(tail(tail(rest)), benv, None))
                )
            } else {
                xa_ref_wr_items(rest, benv, None)
            }
        )
    )
}

/// Plan of the binding forms (`let`, `let*`, `par-let`, `lambda`, `bind`, `mv-let`) for the write-check walk.
pub fn xa_ref_wr_plan_bind(x: Val, hs: Val, env: Val) -> Val {
    if (hs == "lambda") {
        xa_ref_wr_lam_items(x, env)
    } else if al_truthy(&(xa_str_in(hs, "let", "par-let"))) {
        cons(
            cons(sym("r"), head(x)),
            cons(
                vec![sym("s"), xa_ref_wr_let_items(nth(1, x), env, None)],
                xa_ref_wr_items(tail(tail(x)), xa_ref_wr_env_lets(env, nth(1, x), env), None)
            )
        )
    } else if (hs == "let*") {
        let r = xa_ref_wr_letstar_items(nth(1, x), env, None);
        cons(
            cons(sym("r"), head(x)),
            cons(vec![sym("s"), head(r)], xa_ref_wr_items(tail(tail(x)), tail(r), None))
        )
    } else {
        cons(
            cons(sym("r"), head(x)),
            cons(
                cons(sym("r"), nth(1, x)),
                cons(
                    vec![sym("e"), nth(2, x), env],
                    xa_ref_wr_items(tail(tail(tail(x))), xa_ref_wr_env_adds(env, nth(1, x), None), None)
                )
            )
        )
    }
}

/// Plan of `if-some` / `when-some` for the write-check walk: tracks typed refined-container bindings in the
/// then-branch while keeping the else-branch under the outer scope `env`.
pub fn xa_ref_wr_plan_some(x: Val, hs: Val, env: Val) -> Val {
    let bs0 = nth(1, x);
    let rest = tail(tail(x));
    let is_if = (hs == "if-some");
    let then_es = (if al_truthy(&(is_if)) { (if pairp(rest) { vec![head(rest)] } else { None }) } else { rest });
    let else_es = (if (al_truthy(&(is_if)) && pairp(rest)) { tail(rest) } else { None });
    if (pairp(bs0) &&
        symbolp(head(bs0)) &&
        al_truthy(&(xa_asm_proper_list_p(bs0))) &&
        (xa_list_len(bs0) == 2)) {
        let benv = xa_ref_wr_env_add(env, xa_ref_wr_let_bnd(bs0, env));
        cons(
            cons(sym("r"), head(x)),
            cons(
                vec![sym("s"), vec![cons(sym("r"), head(bs0)), vec![sym("e"), nth(1, bs0), env]]],
                xa_append_fast(xa_ref_wr_items(then_es, benv, None), xa_ref_wr_items(else_es, env, None))
            )
        )
    } else if pairp(bs0) {
        let r = xa_ref_wr_letstar_items(bs0, env, None);
        cons(
            cons(sym("r"), head(x)),
            cons(
                vec![sym("s"), head(r)],
                xa_append_fast(xa_ref_wr_items(then_es, tail(r), None), xa_ref_wr_items(else_es, env, None))
            )
        )
    } else {
        xa_ref_wr_items(x, env, None)
    }
}

/// Plan of `if-match` / `when-match` for the write-check walk: walks record pattern defaults and the scrutinee
/// under `env`, shadows pattern binders in the then-branch, and keeps any else-branch under `env`.
pub fn xa_ref_wr_plan_ifm(x: Val, hs: Val, env: Val) -> Val {
    let pat = nth(1, x);
    let scrut = nth(2, x);
    let rest = tail(tail(tail(x)));
    let is_if = (hs == "if-match");
    let penv = xa_ref_wr_env_shadow(vec![pat], env);
    let then_es = (if al_truthy(&(is_if)) { (if pairp(rest) { vec![head(rest)] } else { None }) } else { rest });
    let else_es = (if (al_truthy(&(is_if)) && pairp(rest)) { tail(rest) } else { None });
    cons(
        cons(sym("r"), head(x)),
        cons(
            vec![sym("p"), pat, env],
            cons(
                vec![sym("e"), scrut, env],
                xa_append_fast(xa_ref_wr_items(then_es, penv, None), xa_ref_wr_items(else_es, env, None))
            )
        )
    )
}

/// Plan items of one pair node: how each element is rebuilt (`r` verbatim, `e` walked under a scope, `p` pattern
/// walked for record defaults, `s` a nested list of items, `tail` an improper tail). Quoted data is never walked.
pub fn xa_ref_wr_plan(x: Val, env: Val) -> Val {
    let hs = (if symbolp(head(x)) { xa_ref_low(head(x)) } else { "" });
    if xa_asm_proper_list_p(x).is_none() {
        xa_ref_wr_items(x, env, None)
    } else if al_truthy(&(xa_str_in(hs, "quote", "quasiquote"))) {
        None
    } else if (al_truthy(&(xa_str_in(hs, "let", "let*", "par-let", "lambda"))) &&
        pairp(tail(x)) &&
        pairp(tail(tail(x)))) {
        xa_ref_wr_plan_bind(x, hs, env)
    } else if (al_truthy(&(xa_str_in(hs, "bind", "mv-let"))) && (xa_list_len(x) >= 3)) {
        xa_ref_wr_plan_bind(x, hs, env)
    } else if (al_truthy(&(xa_str_in(hs, "if-some", "when-some"))) && (xa_list_len(x) >= 3)) {
        xa_ref_wr_plan_some(x, hs, env)
    } else if (al_truthy(&(xa_str_in(hs, "if-match", "when-match"))) && (xa_list_len(x) >= 4)) {
        xa_ref_wr_plan_ifm(x, hs, env)
    } else if (al_truthy(&(xa_str_in(hs, "match", "case"))) && pairp(tail(x))) {
        cons(
            cons(sym("r"), head(x)),
            cons(
                vec![sym("e"), nth(1, x), env],
                xa_ref_wr_clause_items(tail(tail(x)), env, (hs == "match"), None)
            )
        )
    } else if (hs == "recv-match") {
        cons(cons(sym("r"), head(x)), xa_ref_wr_clause_items(tail(x), env, true, None))
    } else if (hs == "cond") {
        cons(cons(sym("r"), head(x)), xa_ref_wr_cond_items(tail(x), env, None))
    } else if (al_truthy(&(xa_str_in(hs, "for", "dolist", "dotimes", "do"))) && pairp(tail(x))) {
        let benv = xa_ref_wr_env_shadow(vec![nth(1, x)], env);
        cons(
            cons(sym("r"), head(x)),
            cons(cons(sym("r"), nth(1, x)), xa_ref_wr_items(tail(tail(x)), benv, None))
        )
    } else {
        xa_ref_wr_items(x, env, None)
    }
}

/// Wraps a written element `expr` in the `__xa_contract_check` marker testing it against `etype` (lowered to an
/// active check under `--check-contracts`, to `expr` itself otherwise); unchanged when `etype` is unrefined.
pub fn xa_ref_wr_wrap(expr: Val, etype: Val, cx: Val, hs: Val, nm: Val) -> Val {
    let p = if etype.is_none() {
        None
    } else {
        xa_ref_type_pred(etype, xa_ref_wr_var(), nth(0, cx), nth(1, cx), nth(2, cx), nth(3, cx))
    };
    if p.is_none() {
        expr
    } else {
        vec![
            sym("__xa_contract_check"),
            expr,
            xa_ref_wr_var(),
            tail(p),
            concat("Contract violation: ", concat(hs, concat(" element written into ", concat(nm.to_string(), " failed refinement check"))))
        ]
    }
}

/// Rewrites one rebuilt write `(vec-set c i v)`, `(vec-push c v)`, `(vec-append c other)`, `(put c k v)`,
/// `(map-put m k v)`, `(pvec-set c i v)`, `(pvec-push c v)` or `(map-merge m other)`, also called through
/// `(funcall vec-set ...)`, whose container is a binder in scope with a refined-element container type, so the written
/// key and element are checked; every other node is returned unchanged.
pub fn xa_ref_wr_fix(node: Val, env: Val, cx: Val) -> Val {
    let hs = (if (pairp(node) && symbolp(head(node))) { xa_ref_low(head(node)) } else { "" });
    if ((hs == "funcall") &&
        pairp(tail(node)) &&
        symbolp(nth(1, node)) &&
        (!((nth(1, node)).is_none())) &&
        (xa_sb_get_val("funcall", env)).is_none()) {
        cons(head(node), xa_ref_wr_fix_direct(tail(node), env, cx))
    } else {
        xa_ref_wr_fix_direct(node, env, cx)
    }
}

/// Looks up the container parts `(kind key-type elem-type)` of receiver expression `c` in scope `env`, or nil.
pub fn xa_ref_wr_recv_parts(c: Val, hs: Val, env: Val, cx: Val) -> Val {
    let rc = xa_ref_wr_recv(c);
    let ty = if (symbolp(rc) && (!rc.is_none()) && (xa_sb_get_val(hs, env)).is_none()) {
        xa_sb_get_val(xa_ref_low(rc), env)
    } else {
        None
    };
    if (ty.is_none() || (ty == " ?sh")) {
        None
    } else {
        cons(rc, xa_ref_wr_parts(ty, nth(0, cx), nth(1, cx)))
    }
}

/// Rewrites a 2-container merge/append `(vec-append a b)` or `(map-merge a b)` checking whichever operand joins a
/// refined binder of matching container kind `want` (`"vec"` or `"map"`).
pub fn xa_ref_wr_merge_fix(node: Val, hs: Val, want: Val, env: Val, cx: Val) -> Val {
    let a = nth(1, node);
    let b = nth(2, node);
    let pa = xa_ref_wr_recv_parts(a, hs, env, cx);
    let pb = xa_ref_wr_recv_parts(b, hs, env, cx);
    let a_ok = ((!pa.is_none()) && ((!tail(pa).is_none()) && (nth(0, tail(pa)) == want)));
    let b_ok = ((!pb.is_none()) && ((!tail(pb).is_none()) && (nth(0, tail(pb)) == want)));
    if (al_truthy(&(a_ok)) && al_truthy(&(b_ok))) {
        vec![
            head(node),
            xa_ref_wr_wrap_all(a, tail(pb), cx, hs, head(pb)),
            xa_ref_wr_wrap_all(b, tail(pa), cx, hs, head(pa))
        ]
    } else if al_truthy(&(a_ok)) {
        vec![head(node), a, xa_ref_wr_wrap_all(b, tail(pa), cx, hs, head(pa))]
    } else if al_truthy(&(b_ok)) {
        vec![head(node), xa_ref_wr_wrap_all(a, tail(pb), cx, hs, head(pb)), b]
    } else {
        node
    }
}

/// `xa-ref-wr-fix` of a direct call node (also the callee-and-arguments tail of `(funcall vec-set ...)`): the
/// container is a refined binder in scope, named directly or through `progn` (and an untyped `let` alias of one,
/// see `xa-ref-wr-let-bnd`). `(map-merge a b)` and `(vec-append a b)` check entries joined into a refined binder.
pub fn xa_ref_wr_fix_direct(node: Val, env: Val, cx: Val) -> Val {
    let hs = (if (pairp(node) && symbolp(head(node))) { xa_ref_low(head(node)) } else { "" });
    let n = if al_truthy(&(xa_str_in(
            hs,
            "vec-set",
            "vec-push",
            "vec-append",
            "put",
            "map-put",
            "pvec-set",
            "pvec-push",
            "map-merge"
        ))) {
        xa_list_len(node)
    } else {
        0
    };
    if ((n == 3) && (hs == "vec-append")) {
        xa_ref_wr_merge_fix(node, hs, "vec", env, cx)
    } else if ((n == 3) && (hs == "map-merge")) {
        xa_ref_wr_merge_fix(node, hs, "map", env, cx)
    } else if (n <= 2) {
        node
    } else {
        let c = nth(1, node);
        let rp = xa_ref_wr_recv_parts(c, hs, env, cx);
        let rc = (if rp.is_none() { None } else { head(rp) });
        let parts = (if rp.is_none() { None } else { tail(rp) });
        let kind = (if parts.is_none() { "" } else { nth(0, parts) });
        if ((n == 4) && (kind == "vec") && al_truthy(&(xa_str_in(hs, "vec-set", "put")))) {
            vec![head(node), c, nth(2, node), xa_ref_wr_wrap(nth(3, node), nth(2, parts), cx, hs, rc)]
        } else if ((n == 3) && (kind == "vec") && (hs == "vec-push")) {
            vec![head(node), c, xa_ref_wr_wrap(nth(2, node), nth(2, parts), cx, hs, rc)]
        } else if ((n == 4) && (kind == "map") && al_truthy(&(xa_str_in(hs, "put", "map-put")))) {
            vec![
                head(node),
                c,
                xa_ref_wr_wrap(nth(2, node), nth(1, parts), cx, hs, rc),
                xa_ref_wr_wrap(nth(3, node), nth(2, parts), cx, hs, rc)
            ]
        } else if ((n == 4) && (kind == "pvec") && (hs == "pvec-set")) {
            vec![head(node), c, nth(2, node), xa_ref_wr_wrap(nth(3, node), nth(2, parts), cx, hs, rc)]
        } else if ((n == 3) && (kind == "pvec") && (hs == "pvec-push")) {
            vec![head(node), c, xa_ref_wr_wrap(nth(2, node), nth(2, parts), cx, hs, rc)]
        } else {
            node
        }
    }
}

/// Wraps a whole merged-in map `expr` in a `__xa_contract_check` of the refined map's all-entries predicate.
pub fn xa_ref_wr_wrap_all(expr: Val, parts: Val, cx: Val, hs: Val, nm: Val) -> Val {
    let p = xa_ref_ctr_pred(parts, xa_ref_wr_var(), nth(0, cx), nth(1, cx), nth(2, cx), nth(3, cx));
    if p.is_none() {
        expr
    } else {
        vec![
            sym("__xa_contract_check"),
            expr,
            xa_ref_wr_var(),
            p,
            concat("Contract violation: ", concat(hs, concat(" entries merged into ", concat(nm.to_string(), " failed refinement check"))))
        ]
    }
}

/// Starts walking expression `x` under scope `env`: a leaf or quoted datum is a finished value, a pair pushes a
/// node frame `(n items acc env tail)` holding its rebuild plan.
pub fn xa_ref_wr_eval(x: Val, env: Val, cx: Val, kstk: Val) -> Val {
    if pairp(x).is_none() {
        xa_ref_wr_cont(x, cx, kstk)
    } else if (symbolp(head(x)) && al_truthy(&(xa_str_in(xa_ref_low(head(x)), "quote", "quasiquote")))) {
        xa_ref_wr_cont(x, cx, kstk)
    } else {
        xa_ref_wr_step(cx, cons(vec![sym("n"), xa_ref_wr_plan(x, env), None, env, None], kstk))
    }
}

/// Plan items walking sub-patterns of a compound pattern for nested record default expressions.
pub fn xa_ref_wr_pat_items(xs: Val, env: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else if pairp(xs).is_none() {
        xa_rev_prepend(acc, vec![cons(sym("tail"), xs)])
    } else {
        xa_ref_wr_pat_items(tail(xs), env, cons(vec![sym("p"), head(xs), env], acc))
    }
}

/// Plan items walking `(record ...)` field items: default expressions (`n = 4`) are walked as code under `env`,
/// nested sub-patterns (`n = 2` / `n = 3`) are walked as patterns, and keys/puns/`&open` stay verbatim.
pub fn xa_ref_wr_pat_rec_items(its: Val, env: Val, acc: Val) -> Val {
    if its.is_none() {
        reverse(acc)
    } else if pairp(its).is_none() {
        xa_rev_prepend(acc, vec![cons(sym("tail"), its)])
    } else if (pairp(head(its)).is_none() || xa_asm_proper_list_p(head(its)).is_none()) {
        xa_ref_wr_pat_rec_items(tail(its), env, cons(cons(sym("r"), head(its)), acc))
    } else {
        let it = head(its);
        let n = xa_list_len(it);
        let item = (if (n == 4) { vec![
            sym("s"),
            vec![
                cons(sym("r"), nth(0, it)),
                cons(sym("r"), nth(1, it)),
                cons(sym("r"), nth(2, it)),
                vec![sym("e"), nth(3, it), env]
            ]
        ] } else { (if (n == 3) { vec![
            sym("s"),
            vec![cons(sym("r"), nth(0, it)), cons(sym("r"), nth(1, it)), vec![sym("p"), nth(2, it), env]]
        ] } else { (if (n == 2) { vec![sym("s"), vec![cons(sym("r"), nth(0, it)), vec![sym("p"), nth(1, it), env]]] } else { cons(sym("r"), it) }) }) });
        xa_ref_wr_pat_rec_items(tail(its), env, cons(item, acc))
    }
}

/// Walks a pattern `p` for record default expressions under `env`, skipping patterns with no record/type slots.
pub fn xa_ref_wr_pat(p: Val, env: Val, cx: Val, kstk: Val) -> Val {
    if (pairp(p).is_none() || xa_mpat_pslots_p(p).is_none()) {
        xa_ref_wr_cont(p, cx, kstk)
    } else {
        let hn = xa_mpat_hn(p);
        if (hn == "record") {
            xa_ref_wr_step(cx, cons(
                vec![
                    sym("s"),
                    cons(cons(sym("r"), head(p)), xa_ref_wr_pat_rec_items(tail(p), env, None)),
                    None,
                    None,
                    None
                ],
                kstk
            ))
        } else if ((hn == ":") && al_truthy(&(xa_asm_proper_list_p(p))) && (xa_list_len(p) == 3)) {
            xa_ref_wr_step(cx, cons(
                vec![
                    sym("s"),
                    vec![cons(sym("r"), head(p)), vec![sym("p"), nth(1, p), env], cons(sym("r"), nth(2, p))],
                    None,
                    None,
                    None
                ],
                kstk
            ))
        } else {
            xa_ref_wr_step(cx, cons(
                vec![
                    sym("s"),
                    cons(cons(sym("r"), head(p)), xa_ref_wr_pat_items(tail(p), env, None)),
                    None,
                    None,
                    None
                ],
                kstk
            ))
        }
    }
}

/// Advances the top frame by one plan item; a finished node frame is rebuilt and passed through
/// `xa-ref-wr-fix`, a finished nested list frame is rebuilt as is.
pub fn xa_ref_wr_step(cx: Val, kstk: Val) -> Val {
    let fr = head(kstk);
    let items = nth(1, fr);
    let acc = nth(2, fr);
    let rem = tail(kstk);
    if items.is_none() {
        let v = xa_rev_prepend(acc, nth(4, fr));
        xa_ref_wr_cont((if al_eq(head(fr), sym("n")) { xa_ref_wr_fix(v, nth(3, fr), cx) } else { v }), cx, rem)
    } else {
        let it = head(items);
        let nfr = vec![head(fr), tail(items), acc, nth(3, fr), nth(4, fr)];
        if al_eq(head(it), sym("r")) {
            xa_ref_wr_step(cx, cons(vec![head(fr), tail(items), cons(tail(it), acc), nth(3, fr), nth(4, fr)], rem))
        } else if al_eq(head(it), sym("tail")) {
            xa_ref_wr_step(cx, cons(vec![head(fr), tail(items), acc, nth(3, fr), tail(it)], rem))
        } else if al_eq(head(it), sym("s")) {
            xa_ref_wr_step(cx, cons(vec![sym("s"), nth(1, it), None, None, None], cons(nfr, rem)))
        } else if al_eq(head(it), sym("p")) {
            xa_ref_wr_pat(nth(1, it), nth(2, it), cx, cons(nfr, rem))
        } else {
            xa_ref_wr_eval(nth(1, it), nth(2, it), cx, cons(nfr, rem))
        }
    }
}

/// Hands a finished value to the frame below it (or returns it when the stack is empty).
pub fn xa_ref_wr_cont(v: Val, cx: Val, kstk: Val) -> Val {
    if kstk.is_none() {
        v
    } else {
        let fr = head(kstk);
        xa_ref_wr_step(cx, cons(vec![head(fr), nth(1, fr), cons(v, nth(2, fr)), nth(3, fr), nth(4, fr)], tail(kstk)))
    }
}

/// True when a definition's parameters declare a container type, the cheap gate for the write-check walk.
pub fn xa_ref_wr_any_ctr_p(ps: Val, rtab: Val, tnames: Val) -> Val {
    if pairp(ps).is_none() {
        None
    } else if (pairp(head(ps)) &&
        pairp(tail(head(ps))) &&
        (!((xa_ref_wr_parts(nth(1, head(ps)), rtab, tnames)).is_none()))) {
        true
    } else {
        xa_ref_wr_any_ctr_p(tail(ps), rtab, tnames)
    }
}

/// True when a body mentions a lambda or typed binder that may declare a container (a cheap textual gate: any
/// `lambda`, `let`, `let*`, `par-let`, `bind`, `mv-let`, `if-some` or `when-some` head outside quoted data).
pub fn xa_ref_wr_binders_p(stk: Val, n: Val) -> Val {
    if (stk.is_none() || (n > 200000)) {
        (n > 200000)
    } else if pairp(head(stk)) {
        let x = head(stk);
        if (symbolp(head(x)) && al_truthy(&(xa_str_in(xa_ref_low(head(x)), "quote", "quasiquote")))) {
            xa_ref_wr_binders_p(tail(stk), (n + 1))
        } else if (symbolp(head(x)) &&
            al_truthy(&(xa_str_in(
                xa_ref_low(head(x)),
                "lambda",
                "let",
                "let*",
                "par-let",
                "bind",
                "mv-let",
                "if-some",
                "when-some"
            )))) {
            true
        } else {
            xa_ref_wr_binders_p(cons(head(x), cons(tail(x), tail(stk))), (n + 1))
        }
    } else {
        xa_ref_wr_binders_p(tail(stk), (n + 1))
    }
}

/// Write-check walk of one definition body (a list of forms) under the scope of its raw parameter list `ps`.
pub fn xa_ref_wr_body(body: Val, ps: Val, rtab: Val, tnames: Val, tpset: Val, ctx: Val) -> Val {
    if ((xa_ref_wr_any_ctr_p(ps, rtab, tnames)).is_none() &&
        (xa_ref_wr_binders_p(vec![body], 0)).is_none()) {
        body
    } else {
        xa_ref_wr_eval(body, xa_ref_wr_env_adds(None, ps, None), vec![rtab, tnames, tpset, ctx], None)
    }
}

/// Node budget of one serialized refinement mark, so a hostile interface record cannot make validation loop.
pub fn xa_ref_mark_lim() -> Val {
    4096
}

/// True when the worklist `stk` holds no symbol in the reserved `__xa_` namespace and fits the node budget.
pub fn xa_ref_mark_clean_p(stk: Val, n: Val) -> Val {
    if stk.is_none() {
        true
    } else if (n > xa_ref_mark_lim()) {
        None
    } else if pairp(head(stk)) {
        xa_ref_mark_clean_p(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), (n + 1))
    } else if (symbolp(head(stk)) &&
        (!head(stk).is_none()) &&
        al_truthy(&(xa_ref_prefix_p(xa_ref_low(head(stk)), "__xa_")))) {
        None
    } else {
        xa_ref_mark_clean_p(tail(stk), (n + 1))
    }
}

/// Fails closed on a malformed refinement mark of foreign alias `nm`.
pub fn xa_ref_mark_err(nm: Val) -> Val {
    panic!("{}", concat("Type error: malformed refinement predicate in __xa_type_meta record for ", nm));
}

/// Validates one serialized chain level `(binder pred ...)` of foreign alias `nm` exactly as a local refined alias
/// is validated (binder shape, predicate grammar, free variables, and the frontend's internal-op scan).
pub fn xa_ref_chk_level(lv: Val, nm: Val) -> Val {
    if (if pairp(lv) {
        if al_truthy(&(xa_asm_proper_list_p(lv))) {
            if (xa_list_len(lv) >= 2) {
                if al_truthy(&(xa_ref_binder_sym_p(head(lv)))) {
                    xa_ref_preds_shape_p(tail(lv))
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    }).is_none() {
        xa_ref_mark_err(nm)
    } else {
        let _fv = xa_ref_fv_chk_preds(tail(lv), head(lv), concat("type ", nm), None);
        let _fe = xa_fe_scan_forms_opts(tail(lv), None);
        true
    }
}

/// Validates every chain level of a `(refine lv ...)` mark.
pub fn xa_ref_chk_levels(lvs: Val, nm: Val) -> Val {
    if lvs.is_none() {
        true
    } else if pairp(lvs).is_none() {
        xa_ref_mark_err(nm)
    } else {
        let _l = xa_ref_chk_level(head(lvs), nm);
        xa_ref_chk_levels(tail(lvs), nm)
    }
}

/// Validates slot 5 of a foreign `__xa_type_meta`: `(refine lv ...)` (a refined alias with its base-first chain
/// levels) or `(ctr T)` (a container alias whose raw target carries element refinements); returns the mark.
pub fn xa_ref_chk_mark(nm: Val, mark: Val) -> Val {
    if (if pairp(mark) {
        if al_truthy(&(xa_asm_proper_list_p(mark))) {
            (if pairp(tail(mark)) { xa_ref_mark_clean_p(vec![mark], 0) } else { None })
        } else {
            None
        }
    } else {
        None
    }).is_none() {
        xa_ref_mark_err(nm)
    } else if (symbolp(head(mark)) && (xa_ref_low(head(mark)) == "refine")) {
        let _c = xa_ref_chk_levels(tail(mark), nm);
        mark
    } else if (symbolp(head(mark)) &&
        (xa_ref_low(head(mark)) == "ctr") &&
        tail(tail(mark)).is_none() &&
        al_truthy(&(xa_ref_mark_top_type_p(nth(1, mark))))) {
        let _t = xa_ref_chk_type_mark(vec![nth(1, mark)], nm, 0);
        mark
    } else {
        xa_ref_mark_err(nm)
    }
}

/// True for the top of a `(ctr T)` mark: a non-borrow container, a nullable `(? container)` or `(? Name)`, or a record form.
pub fn xa_ref_mark_top_type_p(x: Val) -> Val {
    let uw = xa_ref_unwrap_opt(x, 0);
    let t0 = head(uw);
    if xa_bor_type_p(t0).is_none() {
        al_or(
            xa_rec_type_p(t0),
            || (
                ((tail(uw) > 0) && (symbolp(t0) && ((!t0.is_none()) && (!(al_eq(t0, true)))))) ||
                ((!((xa_ref_ctr_parts(t0, None)).is_none())) && (!(head(xa_ref_ctr_parts(t0, None)) == "uniq")))
            )
        )
    } else {
        None
    }
}

/// Validates every type node of a `(ctr T)` mark: names, length indices, containers (never unique or borrow), `(? T)`,
/// record forms and inline refinement specs, each spec's predicates checked like a `(refine ...)` level.
pub fn xa_ref_chk_type_mark(stk: Val, nm: Val, n: Val) -> Val {
    if stk.is_none() {
        true
    } else {
        let x = head(stk);
        let rem = tail(stk);
        if (n > xa_ref_mark_lim()) {
            xa_ref_mark_err(nm)
        } else if al_truthy(&(xa_bor_type_p(x))) {
            xa_ref_mark_err(nm)
        } else if (symbolp(x) || al_truthy(&(xa_ref_len_idx_p(x)))) {
            xa_ref_chk_type_mark(rem, nm, (n + 1))
        } else if (if pairp(x) { xa_asm_proper_list_p(x) } else { None }).is_none() {
            xa_ref_mark_err(nm)
        } else if (!((xa_ref_ctr_parts(x, None)).is_none())) {
            if (head(xa_ref_ctr_parts(x, None)) == "uniq") {
                xa_ref_mark_err(nm)
            } else {
                xa_ref_chk_type_mark(xa_append_fast(tail(x), rem), nm, (n + 1))
            }
        } else if ((xa_list_len(x) == 2) && al_truthy(&(xa_rec_sym_is_p(head(x), "?")))) {
            xa_ref_chk_type_mark(cons(nth(1, x), rem), nm, (n + 1))
        } else if al_truthy(&(xa_rec_type_p(x))) {
            xa_ref_chk_type_mark(xa_rec_ref_scan_items(tail(x), rem), nm, (n + 1))
        } else if (xa_ref_spec_kind(x, None, None) == 2) {
            let _l = xa_ref_chk_level(cons(nth(1, x), tail(tail(x))), nm);
            xa_ref_chk_type_mark(cons(head(x), rem), nm, (n + 1))
        } else {
            xa_ref_mark_err(nm)
        }
    }
}

/// Shallow shape of a slot-5 refinement mark, the interface-reader check (`xa-ta-valid-meta-p`); the full
/// validation runs when a unit's refinement pass seeds itself from the record (`xa-ref-chk-mark`).
pub fn xa_ref_mark_shape_p(mark: Val) -> Val {
    if pairp(mark) {
        if al_truthy(&(xa_asm_proper_list_p(mark))) {
            if symbolp(head(mark)) {
                (if pairp(tail(mark)) { xa_str_in(xa_ref_low(head(mark)), "refine", "ctr") } else { None })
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

/// Raw foreign alias tables `(alias-table . container-table)` read from the sibling interface metas `ifm`: every
/// `__xa_type_meta` maps to `(own-levels . target)` (own levels from a validated `(refine ...)` mark, else nil), and a
/// validated `(ctr T)` mark maps the alias to its raw container target.
pub fn xa_ref_foreign_raw(ifm: Val, at: Val, ct: Val) -> Val {
    if pairp(ifm).is_none() {
        cons(at, ct)
    } else {
        let m = head(ifm);
        if (pairp(m) &&
            symbolp(head(m)) &&
            (xa_ref_low(head(m)) == "__xa_type_meta") &&
            al_truthy(&(xa_asm_proper_list_p(m))) &&
            (xa_list_len(m) >= 5) &&
            stringp(nth(1, m))) {
            let nm = string_downcase(nth(1, m));
            let mark = if ((xa_list_len(m) == 6) && pairp(nth(5, m))) {
                xa_ref_chk_mark(nm, nth(5, m))
            } else {
                None
            };
            let refp = ((!mark.is_none()) && (xa_ref_low(head(mark)) == "refine"));
            let at1 = xa_avl_put(nm, cons((if al_truthy(&(refp)) { tail(mark) } else { None }), nth(4, m)), at);
            let ctgt = (if al_truthy(&(refp)) { None } else { (if (!mark.is_none()) { nth(1, mark) } else { xa_ref_plain_ctr_target(nth(4, m)) }) });
            xa_ref_foreign_raw(tail(ifm), at1, (if ctgt.is_none() { ct } else { xa_avl_put(nm, ctgt, ct) }))
        } else {
            xa_ref_foreign_raw(tail(ifm), at, ct)
        }
    }
}

/// Container-alias table target an UNMARKED foreign alias contributes: its target when it is an alias name, a
/// nullable, container or record form carrying no inline refinement spec (an interface written before a sibling's
/// refined element alias was known keeps that name, so the importer still resolves it); else nil.
pub fn xa_ref_plain_ctr_target(tgt: Val) -> Val {
    if (symbolp(tgt) && (!tgt.is_none()) && (!(al_eq(tgt, true)))) {
        tgt
    } else if (xa_ref_mark_top_type_p(tgt).is_none() ||
        al_truthy(&(xa_ref_ctr_scan_p(tgt))) ||
        al_truthy(&(xa_rec_ref_scan_p(tgt)))) {
        None
    } else if (xa_ref_mark_clean_p(vec![tgt], 0)).is_none() {
        None
    } else {
        tgt
    }
}

/// Base-first refinement levels of foreign alias `nm`: its own serialized levels after those of the foreign alias
/// its target names, followed through plain and refined foreign aliases alike (an interface written before its
/// siblings were known keeps a chained base unexpanded); a cycle stops the walk for the alias validator to reject.
pub fn xa_ref_foreign_resolve(nm: Val, at: Val, seen: Val, acc: Val) -> Val {
    let e = xa_sb_get_val(nm, at);
    if (e.is_none() || (!((xa_sb_has_p(nm, seen)).is_none()))) {
        acc
    } else {
        let acc1 = xa_append_fast(head(e), acc);
        let tg = tail(e);
        if (symbolp(tg) && (!tg.is_none())) {
            xa_ref_foreign_resolve(xa_ref_low(tg), at, xa_avl_put(nm, true, seen), acc1)
        } else {
            acc1
        }
    }
}

/// Resolved foreign levels table over every name of the raw alias table, keeping the refined ones.
pub fn xa_ref_foreign_levels(names: Val, at: Val, acc: Val) -> Val {
    if names.is_none() {
        acc
    } else {
        let lvs = xa_ref_foreign_resolve(head(names), at, None, None);
        xa_ref_foreign_levels(tail(names), at, (if lvs.is_none() { acc } else { xa_avl_put(head(names), lvs, acc) }))
    }
}

/// Foreign refinement tables `(levels-table . container-table)` seeded from the sibling interface metas `ifm`,
/// validating every serialized mark; nil tables when no sibling publishes a refinement.
pub fn xa_ref_foreign_tabs(ifm: Val, lt: Val, ct: Val) -> Val {
    let raw = xa_ref_foreign_raw(ifm, None, ct);
    let at = head(raw);
    cons(
        (if at.is_none() { lt } else { xa_ref_foreign_levels(xa_avl_keys_stk(vec![at], None), at, lt) }),
        tail(raw)
    )
}

/// Type names (with arities) the sibling metas `ifm` declare, so the pass reads a foreign `Score` as a whole-program
/// compile would: unseen, `(struct Wrap (x Score))` was spliced as two bare fields ("make-wrap expects 2 arguments").
pub fn xa_ref_foreign_tnames(ifm: Val, acc: Val) -> Val {
    if pairp(ifm).is_none() {
        acc
    } else {
        let m = head(ifm);
        let hd = if (pairp(m) && symbolp(head(m)) && pairp(tail(m)) && stringp(nth(1, m))) {
            xa_ref_low(head(m))
        } else {
            ""
        };
        let ar = (if al_truthy(&(xa_str_in(hd, "__xa_type_meta", "__xa_newtype_meta"))) { xa_nth_safe(2, m) } else { (if al_truthy(&(xa_str_in(hd, "__xa_struct_meta", "__xa_data_meta"))) { (if numberp(xa_nth_safe(4, m)) { nth(4, m) } else { 0 }) } else { None }) });
        xa_ref_foreign_tnames(tail(ifm), (if numberp(ar) { xa_avl_put(string_downcase(nth(1, m)), ar, acc) } else { acc }))
    }
}

/// Copies every foreign alias's levels into the resolved table unless the unit resolved that name itself.
pub fn xa_ref_add_foreign(names: Val, lt: Val, rtab: Val) -> Val {
    if names.is_none() {
        rtab
    } else {
        xa_ref_add_foreign(tail(names), lt, if (xa_sb_has_p(head(names), rtab)).is_none() {
            xa_avl_put(head(names), xa_sb_get_val(head(names), lt), rtab)
        } else {
            rtab
        })
    }
}

/// Foreign container-alias table entries (every non-record target of the foreign table `ct`).
pub fn xa_ref_foreign_ctr_aliases(ct: Val, tnames: Val) -> Val {
    xa_ref_foreign_split(xa_avl_keys_stk(vec![ct], None), ct, None, tnames, None)
}

/// Record alias table seeded with the record-form targets of the foreign table `ct`.
pub fn xa_ref_foreign_rec_aliases(ct: Val, ratab: Val) -> Val {
    xa_ref_foreign_split(xa_avl_keys_stk(vec![ct], None), ct, true, None, ratab)
}

/// Worker of the two foreign splits: copies the record-form targets when `rec-p`, every other accepted target
/// otherwise, keeping an entry the unit already declares.
pub fn xa_ref_foreign_split(names: Val, ct: Val, rec_p: Val, tnames: Val, acc: Val) -> Val {
    if names.is_none() {
        acc
    } else {
        let tg = xa_sb_get_val(head(names), ct);
        let isrec = xa_rec_type_p(tg);
        let take = if (xa_sb_has_p(head(names), acc)).is_none() {
            if al_truthy(&(rec_p)) {
                isrec
            } else {
                (if isrec.is_none() { xa_ref_talias_target_p(tg, tnames) } else { None })
            }
        } else {
            None
        };
        xa_ref_foreign_split(tail(names), ct, rec_p, tnames, (if al_truthy(&(take)) { xa_avl_put(head(names), tg, acc) } else { acc }))
    }
}

/// Builds `(rtab tnames rtabl tnr raw)` for a unit seeded with the foreign tables `ft`: local refined aliases (a local
/// alias whose chain reaches a foreign refined alias inherits its levels) and foreign refined aliases, their predicates'
/// `lambda`s and typed binders lowered (`xa-ref-lower-lams`), record aliases, and local plus foreign container aliases.
/// The alias audits run first: a refined alias's predicate may name no refined, record or container alias
/// (`xa-ref-chk-no-self`; `(let (((v Evens) ...)) t)` there was never lowered, so a `let` or `lambda` binder typed with
/// such an alias dropped the container check), a record alias's field specs no record alias and no container alias that
/// reaches one (`xa-ref-chk-rec-self`), a container alias's element specs neither (`xa-ref-chk-ctr-self`), and record
/// alias declarations and exported aliases take the hygiene, type-parameter and private-helper checks. Those bans layer
/// the lowering: refined aliases first, then container alias targets over them (`xa-ref-lower-ctab`), then record alias
/// field specs over both (`xa-ref-lower-ratab`), so `rtabl`, `rtab` with the lowered container and record tables, holds
/// every nested refined `let`, `bind` and `lambda` already lowered for the lambda pass, which never walks the checks it
/// synthesizes. `tnr` is the type names carrying the raw record and container alias tables for the use-site hygiene walk
/// (`xa-ref-hy-push-recal`), and `raw` the table with every predicate as written, which the unit's interface marks
/// publish (`xa-ref-export-marks`). `ftn` seeds the type names with the sibling units' (`xa-ref-foreign-tnames`).
pub fn xa_ref_build_tabs(forms: Val, ft: Val, ftn: Val) -> Val {
    let tnames = xa_ref_collect_vars(forms, xa_ref_collect_tnames(forms, ftn));
    let col = xa_ref_collect_refs(forms, tnames, None, None, None);
    let lt = head(ft);
    let tab = (if lt.is_none() { nth(0, col) } else { xa_avl_put(" ?foreign", lt, nth(0, col)) });
    let rtab00 = xa_ref_resolve_all(nth(2, col), tab, nth(1, col), None);
    let rtab0 = if lt.is_none() {
        rtab00
    } else {
        xa_ref_add_foreign(xa_avl_keys_stk(vec![lt], None), lt, rtab00)
    };
    let ratab = xa_ref_foreign_rec_aliases(tail(ft), xa_rec_collect_aliases(forms, None));
    let ctab0 = xa_ref_collect_ctr_aliases(forms, tnames, xa_ref_foreign_ctr_aliases(tail(ft), tnames));
    let cks = xa_avl_keys_stk(vec![ctab0], None);
    let ctab = (if ctab0.is_none() { None } else { xa_ref_ctr_prune(cks, ctab0, ratab, tnames, None) });
    let rset = xa_ref_rec_alias_set(forms, xa_avl_keys_stk(vec![ratab], None));
    let _self = xa_ref_chk_no_self(
        nth(2, col),
        rtab0,
        xa_str_list_to_avl(cks, xa_str_list_to_avl(xa_avl_keys_stk(vec![rset], None), rtab0))
    );
    let _rself = xa_ref_chk_rec_self(forms, xa_ref_ctr_rec_set(cks, ctab0, rset, ratab, tnames), tnames);
    let _cself = xa_ref_chk_ctr_self(forms, ctab0, xa_str_list_to_avl(cks, rset), tnames);
    let rtab1 = xa_ref_lower_lams(
        xa_append_fast(nth(2, col), xa_avl_keys_stk(vec![lt], None)),
        rtab0,
        tnames,
        rtab0
    );
    let ctabl = if ctab.is_none() {
        None
    } else {
        xa_ref_lower_ctab(xa_avl_keys_stk(vec![ctab], None), ctab, rtab1, tnames, None)
    };
    let rtab2 = (if ratab.is_none() { rtab1 } else { xa_avl_put(" ?recalias", ratab, rtab1) });
    let rtab = (if ctab.is_none() { rtab2 } else { xa_avl_put(" ?ctralias", ctab, rtab2) });
    let raw2 = (if ratab.is_none() { rtab0 } else { xa_avl_put(" ?recalias", ratab, rtab0) });
    let raw = (if ctab.is_none() { raw2 } else { xa_avl_put(" ?ctralias", ctab, raw2) });
    let tnr0 = (if ratab.is_none() { tnames } else { xa_avl_put(" ?recalias", ratab, tnames) });
    let tnr = (if ctab.is_none() { tnr0 } else { xa_avl_put(" ?ctralias", ctab, tnr0) });
    let _rcyc = xa_ref_chk_rec_cycles(forms, ratab, ctab0, tnames);
    let _tfv = xa_ref_fv_chk_type_forms(forms, tnames);
    let _dec = xa_ref_chk_rec_decls(forms, rtab, tnames);
    let _exp = xa_ref_chk_exported(forms, nth(2, col), rtab, tnames);
    let rtabc = (if ctabl.is_none() { rtab1 } else { xa_avl_put(" ?ctralias", ctabl, rtab1) });
    let rtabl0 = (if ctabl.is_none() { rtab } else { xa_avl_put(" ?ctralias", ctabl, rtab) });
    let rtabl = if ratab.is_none() {
        rtabl0
    } else {
        xa_avl_put(
            " ?recalias",
            xa_ref_lower_ratab(xa_avl_keys_stk(vec![ratab], None), ratab, rtabc, tnames, None),
            rtabl0
        )
    };
    vec![rtab, tnames, rtabl, tnr, raw]
}

/// The container alias table with every target's inline element specs lowered by the lambda pass under `rtab1`, the
/// lowered refined aliases (`xa-ref-lower-rec`), as `xa-ref-lower-ratab` lowers a record alias's field specs: a `let` or
/// `lambda` binder typed `(type Vs (vec (i64 p (let (((z Even) p)) t))))` got an element check whose `z` binder was never
/// lowered, so `Even` was silently dropped. Those specs name no container or record alias (`xa-ref-chk-ctr-self`).
pub fn xa_ref_lower_ctab(ks: Val, ctab: Val, rtab1: Val, tnames: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        xa_ref_lower_ctab(tail(ks), ctab, rtab1, tnames, xa_avl_put(head(ks), xa_ref_lower_rec(xa_sb_get_val(head(ks), ctab), rtab1, tnames, None), acc))
    }
}

/// `rset` with every container alias of `ks` (keys of `ctab`) added whose expansion reaches a record alias
/// (`xa-ref-ctr-reaches-p`): its use expands that record's field contracts, so a record alias's field spec may not name it
/// (`xa-ref-chk-rec-self`) any more than the record alias itself, or `(type Rs (vec Rec))` let `Rec` re-enter itself.
pub fn xa_ref_ctr_rec_set(ks: Val, ctab: Val, rset: Val, ratab: Val, tnames: Val) -> Val {
    if ks.is_none() {
        rset
    } else if al_truthy(&(xa_ref_ctr_reaches_p(vec![xa_sb_get_val(head(ks), ctab)], ctab, ratab, tnames, None, 0))) {
        xa_ref_ctr_rec_set(tail(ks), ctab, xa_avl_put(head(ks), true, rset), ratab, tnames)
    } else {
        xa_ref_ctr_rec_set(tail(ks), ctab, rset, ratab, tnames)
    }
}

/// True when a type on the worklist names a record (a record alias name or application, `xa-rec-refine-target`),
/// directly or through `(? ...)`, container key and element types, inline record field types and container alias names,
/// each alias followed once (at most 4096 steps).
pub fn xa_ref_ctr_reaches_p(stk: Val, ctab: Val, ratab: Val, tnames: Val, seen: Val, n: Val) -> Val {
    if (stk.is_none() || (n > 4096)) {
        None
    } else {
        let u = head(xa_ref_unwrap_opt(head(stk), 0));
        let nm = (if (symbolp(u) && (!u.is_none())) { xa_ref_low(u) } else { "" });
        let ct = if ((nm == "") || (!((xa_sb_has_p(nm, seen)).is_none()))) {
            None
        } else {
            xa_sb_get_val(nm, ctab)
        };
        if (xa_rec_type_p(u).is_none() && (!((xa_rec_refine_target(u, ratab)).is_none()))) {
            true
        } else if (!ct.is_none()) {
            xa_ref_ctr_reaches_p(cons(ct, tail(stk)), ctab, ratab, tnames, xa_avl_put(nm, true, seen), (n + 1))
        } else {
            xa_ref_ctr_reaches_p(xa_append_fast(xa_ref_type_kids(u, tnames), tail(stk)), ctab, ratab, tnames, seen, (n + 1))
        }
    }
}

/// Rejects a container alias whose inline element specs (through `(? ...)`, nested containers and inline records) name a
/// container or record alias (`ban`), itself included: the element specs are lowered once, over the refined aliases only
/// (`xa-ref-lower-ctab`), so a nested alias check there would go unlowered or re-enter the alias, as `(type Vs (vec (i64
/// p (let (((w Vs) (vec p))) t))))` does. A refined alias stays nameable, as in a record alias's field spec.
pub fn xa_ref_chk_ctr_self(forms: Val, ctab: Val, ban: Val, tn: Val) -> Val {
    if (forms.is_none() || ctab.is_none()) {
        true
    } else if (pairp(head(forms)) &&
        symbolp(head(head(forms))) &&
        (xa_ref_low2(head(head(forms))) == "type") &&
        al_truthy(&(xa_asm_proper_list_p(head(forms)))) &&
        (xa_list_len(head(forms)) == 3) &&
        symbolp(nth(1, head(forms))) &&
        pairp(nth(2, head(forms))) &&
        (!((xa_sb_has_p(xa_ref_low2(nth(1, head(forms))), ctab)).is_none()))) {
        let hit = xa_ref_rec_self_hit(xa_ref_spec_leaves(vec![nth(2, head(forms))], tn, None), ban, tn, None);
        if hit.is_none() {
            xa_ref_chk_ctr_self(tail(forms), ctab, ban, tn)
        } else {
            panic!("{}", concat("Type error: refinement predicate of ", concat(xa_ref_low(nth(1, head(forms))), concat(" may not name the refined type alias ", hit))));
        }
    } else {
        xa_ref_chk_ctr_self(tail(forms), ctab, ban, tn)
    }
}

/// Runs the free-variable check over the inline refinement specs nested inside every compound `(type Name T)` target
/// (container elements, `(? ...)`, record fields): an alias is expanded at every use site, so such a predicate may
/// name only its own binder and functions, exactly like a top-level refined alias.
pub fn xa_ref_fv_chk_type_forms(forms: Val, tnames: Val) -> Val {
    if forms.is_none() {
        true
    } else if (pairp(head(forms)) &&
        symbolp(head(head(forms))) &&
        (xa_ref_low(head(head(forms))) == "type") &&
        al_truthy(&(xa_asm_proper_list_p(head(forms)))) &&
        (xa_list_len(head(forms)) == 3) &&
        pairp(nth(2, head(forms))) &&
        (!(xa_ref_spec_kind(nth(2, head(forms)), tnames, None) == 2))) {
        let _c = xa_ref_fv_chk_type(vec![nth(2, head(forms))], tnames, concat("type ", (nth(1, head(forms))).to_string()), 0);
        xa_ref_fv_chk_type_forms(tail(forms), tnames)
    } else {
        xa_ref_fv_chk_type_forms(tail(forms), tnames)
    }
}

/// Worklist worker of `xa-ref-fv-chk-type-forms` over one target's type nodes, bounded by a node budget.
pub fn xa_ref_fv_chk_type(stk: Val, tnames: Val, ctx: Val, n: Val) -> Val {
    if (stk.is_none() || (n > 4096)) {
        true
    } else {
        let x = head(stk);
        let rem = tail(stk);
        if (if pairp(x) { xa_asm_proper_list_p(x) } else { None }).is_none() {
            xa_ref_fv_chk_type(rem, tnames, ctx, (n + 1))
        } else if (!((xa_ref_ctr_parts(x, tnames)).is_none())) {
            xa_ref_fv_chk_type(xa_append_fast(tail(x), rem), tnames, ctx, (n + 1))
        } else if ((xa_list_len(x) == 2) && al_truthy(&(xa_rec_sym_is_p(head(x), "?")))) {
            xa_ref_fv_chk_type(cons(nth(1, x), rem), tnames, ctx, (n + 1))
        } else if al_truthy(&(xa_rec_type_p(x))) {
            xa_ref_fv_chk_type(xa_rec_ref_scan_items(tail(x), rem), tnames, ctx, (n + 1))
        } else if (xa_ref_spec_kind(x, tnames, None) == 2) {
            let _f = xa_ref_fv_chk_preds(tail(tail(x)), nth(1, x), ctx, tnames);
            xa_ref_fv_chk_type(rem, tnames, ctx, (n + 1))
        } else {
            xa_ref_fv_chk_type(rem, tnames, ctx, (n + 1))
        }
    }
}

/// Slot-5 mark the unit publishes for its own alias `nm`: `(refine lv ...)` when it resolves to refinement levels
/// (refined, chained, or a plain alias of a refined one), `(ctr T)` with `T` the raw container (or `(? container)`)
/// a container-alias chain ends at, or the raw record form of a record alias, when it carries a refinement; else nil.
pub fn xa_ref_own_mark(nm: Val, rtab: Val, tnames: Val) -> Val {
    let lvs = xa_sb_get_val(nm, rtab);
    let ctgt = xa_sb_get_val(nm, xa_sb_get_val(" ?ctralias", rtab));
    let cfin = (if ctgt.is_none() { None } else { xa_ref_ctr_final_form(ctgt, rtab) });
    let rtgt = xa_rec_refine_target(string_to_symbol(nm), xa_sb_get_val(" ?recalias", rtab));
    if (!lvs.is_none()) {
        cons(sym("refine"), lvs)
    } else if ((!cfin.is_none()) &&
        (!(head(xa_ref_ctr_parts(head(xa_ref_unwrap_opt(cfin, 0)), tnames)) == "uniq")) &&
        (!((xa_ref_type_pred(cfin, sym("__xa_re"), rtab, tnames, None, concat("type ", nm))).is_none()))) {
        vec![sym("ctr"), cfin]
    } else if ((!rtgt.is_none()) &&
        (!((xa_rec_refine_pred(
            rtgt,
            sym("__xa_re"),
            rtab,
            tnames,
            None,
            concat("type ", nm),
            xa_sb_get_val(" ?recalias", rtab)
        )).is_none()))) {
        vec![sym("ctr"), rtgt]
    } else {
        None
    }
}

/// Raw form a container-alias chain ends at, keeping one `(? ...)` wrapper when any link is nullable: the container
/// form, `(? container)` or `(? Name)` (a nullable refined alias) a `(ctr T)` mark publishes, or nil otherwise.
pub fn xa_ref_ctr_final_form(tgt: Val, rtab: Val) -> Val {
    let fin = xa_ref_ctab_final(tgt, rtab, 0);
    let opt = xa_ref_ctab_opt_p(tgt, rtab, 0);
    if (al_truthy(&(opt)) && symbolp(fin) && (!fin.is_none())) {
        vec![sym("?"), fin]
    } else if (xa_ref_ctr_parts(fin, None)).is_none() {
        None
    } else if al_truthy(&(opt)) {
        vec![sym("?"), fin]
    } else {
        fin
    }
}

/// True when some link of a container-alias chain from `t0` is a nullable `(? ...)`.
pub fn xa_ref_ctab_opt_p(t0: Val, rtab: Val, n: Val) -> Val {
    if (n > 32) {
        None
    } else if (tail(xa_ref_unwrap_opt(t0, 0)) > 0) {
        true
    } else if (symbolp(t0) && (!t0.is_none())) {
        let tgt = xa_sb_get_val(xa_ref_low(t0), xa_sb_get_val(" ?ctralias", rtab));
        if tgt.is_none() {
            None
        } else {
            xa_ref_ctab_opt_p(tgt, rtab, (n + 1))
        }
    } else {
        None
    }
}

/// Marks of the unit's own `(type Name ...)` aliases as a table name -> mark, read from the RAW forms (the
/// desugaring rewrites refined aliases into plain ones) under the foreign tables of `ifm`.
pub fn xa_ref_export_marks(forms0: Val, ifm: Val) -> Val {
    let ft = xa_ref_foreign_tabs(ifm, None, None);
    if (head(ft).is_none() &&
        tail(ft).is_none() &&
        xa_ref_needs_top_p(forms0).is_none() &&
        (xa_ref_collect_ctr_aliases(forms0, None, None)).is_none()) {
        None
    } else {
        let bt = xa_ref_build_tabs(forms0, ft, xa_ref_foreign_tnames(ifm, None));
        xa_ref_export_loop(forms0, nth(4, bt), nth(1, bt), None)
    }
}

/// Worker of `xa-ref-export-marks`.
pub fn xa_ref_export_loop(forms: Val, rtab: Val, tnames: Val, acc: Val) -> Val {
    if forms.is_none() {
        acc
    } else {
        let f = head(forms);
        if (pairp(f) &&
            symbolp(head(f)) &&
            (xa_ref_low(head(f)) == "type") &&
            al_truthy(&(xa_asm_proper_list_p(f))) &&
            (xa_list_len(f) == 3)) {
            let nm = string_downcase(nth(0, xa_parse_type_hdr(nth(1, f), "Type error")));
            let mk = xa_ref_own_mark(nm, rtab, tnames);
            xa_ref_export_loop(tail(forms), rtab, tnames, (if mk.is_none() { acc } else { xa_avl_put(nm, mk, acc) }))
        } else {
            xa_ref_export_loop(tail(forms), rtab, tnames, acc)
        }
    }
}

