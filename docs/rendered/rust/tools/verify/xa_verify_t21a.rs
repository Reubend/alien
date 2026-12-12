// [Alien pure view (rust) | 47 fns, 0 structs | 0 effectful]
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

/// True when `f` is a raw `(newtype ...)` or `(macros/newtype ...)` declaration (or `<alias>/newtype`).
// local
fn xan_t21a_raw_head_p(f: Val, aliases: Val) -> bool {
    if pairp(f) {
        if al_truthy(&(xan_proper_list_p(f))) {
            if symbolp(head(f)) {
                if (!head(f).is_none()) {
                    {
                        let h = string_downcase(head(f).to_string());
                        (
                            (h == "newtype") ||
                            ((h == "macros/newtype") || ((!aliases.is_none()) && aliases.contains_key(h)))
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

/// True when `f` is a compiler `--macroexpand` carrier `(struct hdr (field (__xa_ntbase base)))`
/// or post-refinement-desugar carrier `(struct hdr (field (__xa_ntbase base) pred ...))`.
// local
fn xan_t21a_carrier_p(f: Val) -> bool {
    if pairp(f) {
        if al_truthy(&(xan_proper_list_p(f))) {
            if (xan_proper_list_len(f) == 3) {
                if symbolp(head(f)) {
                    if (al_eq(head(f), sym("struct")) || al_eq(head(f), sym("defstruct"))) {
                        {
                            let fld = nth(2, f);
                            if pairp(fld) {
                                if al_truthy(&(xan_proper_list_p(fld))) {
                                    if (xan_proper_list_len(fld) >= 2) {
                                        if symbolp(head(fld)) {
                                            if (!head(fld).is_none()) {
                                                {
                                                    let bt = head(tail(fld));
                                                    if pairp(bt) {
                                                        if al_truthy(&(xan_proper_list_p(bt))) {
                                                            (
                                                                (xan_proper_list_len(bt) == 2) &&
                                                                (symbolp(head(bt)) && (string_downcase(head(bt).to_string()) == "__xa_ntbase"))
                                                            )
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
        } else {
            None
        }
    } else {
        None
    }
}

/// Collects `"<alias>/newtype"` keys from `(import macros :as <alias>)` forms in the current scope.
// local
fn xan_t21a_macro_aliases(forms: Val, acc: Val) -> Val {
    if (!pairp(forms)) {
        acc
    } else {
        let f = head(forms);
        xan_t21a_macro_aliases(tail(forms), if (pairp(f) &&
                al_truthy(&(xan_proper_list_p(f))) &&
                (xan_proper_list_len(f) >= 4) &&
                symbolp(head(f)) &&
                (string_downcase(head(f).to_string()) == "import") &&
                symbolp(nth(1, f)) &&
                (string_downcase((nth(1, f)).to_string()) == "macros") &&
                symbolp(nth(2, f)) &&
                (string_downcase((nth(2, f)).to_string()) == ":as") &&
                symbolp(nth(3, f)) &&
                (!((nth(3, f)).is_none()))) {
            map_put(acc, concat(string_downcase((nth(3, f)).to_string()), "/newtype"), true)
        } else {
            acc
        })
    }
}

/// Fast-path check: true when `forms` (top-level or directly inside any `(module ...)`) contains a newtype or carrier.
pub fn xan_t21a_present_p(forms: Val, aliases: Val) -> bool {
    if (!pairp(forms)) {
        None
    } else if (al_truthy(&(xan_t21a_raw_head_p(head(forms), aliases))) ||
        al_truthy(&(xan_t21a_carrier_p(head(forms))))) {
        true
    } else if (pairp(head(forms)) &&
        al_truthy(&(xan_proper_list_p(head(forms)))) &&
        al_eq(head(head(forms)), sym("module")) &&
        pairp(tail(head(forms))) &&
        al_truthy(&({
            let mb = tail(tail(head(forms)));
            xan_t21a_present_p(mb, xan_t21a_macro_aliases(mb, aliases))
        }))) {
        true
    } else {
        xan_t21a_present_p(tail(forms), aliases)
    }
}

/// Reserved type names that a newtype declaration cannot shadow (matching Section 2.2 / lib/macros.aln).
// local
fn xan_t21a_reserved_type_p(s: String) -> bool {
    al_or(
        xan_builtin_type_name_p(s),
        || (
            (s == "or") ||
            (
                (s == "?") ||
                (
                    (s == "tuple") ||
                    (
                        (s == "fn") ||
                        (
                            (s == "function") ||
                            (
                                (s == "record") ||
                                (
                                    (s == "!record") ||
                                    (
                                        (s == "values") ||
                                        ((s == "dyn") || ((s == "t") || ((s == "nil") || ((s == "_") || (s == "newtype")))))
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

/// True for a valid newtype name symbol (plain identifier, not reserved, not keyword or `!`/`&`-prefixed).
// local
fn xan_t21a_valid_type_name_p(s: Val) -> bool {
    if symbolp(s) {
        if (!s.is_none()) {
            if (!(al_eq(s, true))) {
                {
                    let low = string_downcase(s.to_string());
                    (
                        (low.len() > 0) &&
                        (
                            (!(al_at(low, 0) == 58)) &&
                            (
                                (!(al_at(low, 0) == 33)) &&
                                ((!(al_at(low, 0) == 38)) && (!al_truthy(&(xan_t21a_reserved_type_p(low)))))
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
}

/// True for a valid newtype parameter: plain type variable `a` or effect variable `!e` (not a capability or FBIP base).
// local
fn xan_t21a_valid_tparam_p(p: Val) -> bool {
    if symbolp(p) {
        if (!p.is_none()) {
            if (!(al_eq(p, true))) {
                {
                    let low = string_downcase(p.to_string());
                    if (low.len() == 0) {
                        None
                    } else if (al_at(low, 0) == 33) {
                        let rest = (&low[1..low.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
                        (
                            (rest.len() > 0) &&
                            (
                                (!(rest == "pure")) &&
                                (
                                    (!(rest == "unique")) &&
                                    (
                                        (!al_truthy(&(xan_bang_base_p(rest)))) &&
                                        (
                                            (!(rest == "strbuf")) &&
                                            (!(al_truthy(&(member(
                                                rest,
                                                vec!["io", "fs", "fs-ro", "fs-rw", "net", "exec", "actors", "jit", "try", "dyn", "ffi"]
                                            )))))
                                        )
                                    )
                                )
                            )
                        )
                    } else {
                        (
                            (!(al_at(low, 0) == 58)) &&
                            ((!(al_at(low, 0) == 38)) && (!al_truthy(&(xan_t21a_reserved_type_p(low)))))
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
}

/// Validates a non-empty list of newtype type parameters with no duplicates.
// local
fn xan_t21a_chk_tparams(tps: Val, seen: Val) -> XanRespair {
    if tps.is_none() {
        cons(true, true)
    } else if (!pairp(tps)) {
        cons(None, "newtype: invalid type header")
    } else if (!al_truthy(&(xan_t21a_valid_tparam_p(head(tps))))) {
        cons(None, concat("newtype: invalid type parameter ", head(tps).to_string()))
    } else if seen.contains_key(string_downcase(head(tps).to_string())) {
        cons(None, concat("newtype: duplicate type parameter ", head(tps).to_string()))
    } else {
        xan_t21a_chk_tparams(tail(tps), map_put(seen, string_downcase(head(tps).to_string()), true))
    }
}

/// Validates a newtype header `Name` or `(Name tparam ...)`, returning `(cons t (cons name tparams))`.
// local
fn xan_t21a_chk_hdr(hdr: Val) -> XanRespair {
    if symbolp(hdr) {
        if al_truthy(&(xan_t21a_valid_type_name_p(hdr))) {
            cons(true, cons(hdr, None))
        } else {
            cons(None, concat("newtype: invalid type name ", hdr.to_string()))
        }
    } else if (pairp(hdr) && al_truthy(&(xan_proper_list_p(hdr)))) {
        if (!al_truthy(&(xan_t21a_valid_type_name_p(head(hdr))))) {
            cons(None, concat("newtype: invalid type name ", head(hdr).to_string()))
        } else if tail(hdr).is_none() {
            cons(
                None,
                concat("newtype: generic type header expects at least 1 type parameter ", hdr.to_string())
            )
        } else {
            xan_let_ok(
                (_ok(xan_t21a_chk_tparams(tail(hdr), HashMap::new())))(),
                cons(true, cons(head(hdr), tail(hdr)))
            )
        }
    } else {
        cons(None, concat("newtype: invalid type header ", hdr.to_string()))
    }
}

/// True for a valid `!`-prefixed atomic base type (e.g. `!vec`, `!map`, `!strbuf`, `!i64-vec`).
// local
fn xan_t21a_valid_bang_sym_p(low: String) -> bool {
    if (low.len() > 1) {
        if (al_at(low, 0) == 33) {
            {
                let rest = (&low[1..low.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
                al_or(xan_bang_base_p(rest), || ((rest == "strbuf") || (rest == "record")))
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// Validates the surface base type expression of a newtype declaration.
// local
fn xan_t21a_chk_base(base: Val) -> XanRespair {
    if (symbolp(base) && (!base.is_none()) && (!(al_eq(base, true)))) {
        let low = string_downcase(base.to_string());
        if ((al_at(low, 0) == 33) && (!al_truthy(&(xan_t21a_valid_bang_sym_p(low))))) {
            cons(None, concat("newtype: invalid base type ", base.to_string()))
        } else {
            cons(true, base)
        }
    } else if (pairp(base) && al_truthy(&(xan_proper_list_p(base))) && (!head(base).is_none())) {
        cons(true, base)
    } else {
        cons(None, concat("newtype: invalid base type ", base.to_string()))
    }
}

/// Validates the optional field name of a newtype declaration (rejecting `p`, `_`, keywords, booleans).
// local
fn xan_t21a_chk_field(fld: Val) -> XanRespair {
    if (symbolp(fld) &&
        (!fld.is_none()) &&
        (!(al_eq(fld, true))) &&
        al_truthy(&({
            let low = string_downcase(fld.to_string());
            (
                (low.len() > 0) &&
                (
                    (!(low == "p")) &&
                    (
                        (!(low == "_")) &&
                        ((!(al_at(low, 0) == 58)) && ((!(al_at(low, 0) == 33)) && (!(al_at(low, 0) == 38))))
                    )
                )
            )
        }))) {
        cons(true, fld)
    } else {
        cons(None, concat("newtype: invalid field name ", fld.to_string()))
    }
}

/// Rejects any newtype header type parameter used as a vector length index in `base` (Section 2.1, message 17).
// local
fn xan_t21a_chk_no_len_param(stk: Val, tp_set: Val) -> XanRespair {
    if stk.is_none() {
        cons(true, true)
    } else if pairp(head(stk)) {
        let e = head(stk);
        if (al_truthy(&(xan_proper_list_p(e))) && symbolp(head(e)) && (!head(e).is_none())) {
            let h = xan_unbang_type_str(head(e));
            let ln = xan_proper_list_len(e);
            if (((h == "vec") || (h == "vector")) &&
                (ln == 3) &&
                symbolp(nth(2, e)) &&
                tp_set.contains_key(string_downcase((nth(2, e)).to_string()))) {
                cons(
                    None,
                    concat("newtype: length parameter ", (nth(2, e)).to_string(), " is not supported in a newtype header")
                )
            } else if (al_truthy(&(xan_packed_vec_base_p(h))) &&
                (ln == 2) &&
                symbolp(nth(1, e)) &&
                tp_set.contains_key(string_downcase((nth(1, e)).to_string()))) {
                cons(
                    None,
                    concat("newtype: length parameter ", (nth(1, e)).to_string(), " is not supported in a newtype header")
                )
            } else {
                xan_t21a_chk_no_len_param(xan_append_fast(tail(e), tail(stk)), tp_set)
            }
        } else {
            xan_t21a_chk_no_len_param(cons(head(e), cons(tail(e), tail(stk))), tp_set)
        }
    } else {
        xan_t21a_chk_no_len_param(tail(stk), tp_set)
    }
}

/// Builds a lowercase string set from a list of parameter symbols.
// local
fn xan_t21a_sym_set(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else {
        xan_t21a_sym_set(tail(xs), map_put(acc, string_downcase(head(xs).to_string()), true))
    }
}

/// Parses either a raw `(newtype hdr base [field])` or carrier `(struct hdr (field (__xa_ntbase base)))`
/// into `(cons t (vec name tparams hdr base field))`, or `(cons nil err)`.
// local
fn xan_t21a_parse_decl(f: Val) -> XanRespair {
    let is_car = xan_t21a_carrier_p(f);
    let ln = xan_proper_list_len(f);
    if ((!al_truthy(&(is_car))) && (!((ln == 3) || (ln == 4)))) {
        cons(None, "newtype: expected (newtype Name BaseType [field-name])")
    } else {
        let hdr = nth(1, f);
        let cfld = (if al_truthy(&(is_car)) { nth(2, f) } else { None });
        let base = if al_truthy(&(is_car)) {
            {
                let inner = head(tail(head(tail(cfld))));
                if (xan_proper_list_len(cfld) == 2) {
                    inner
                } else {
                    let rr = xan_t12_refine_facts(
                        vec![head(cfld), tail(tail(cfld))],
                        sym("nt-b"),
                        concat("newtype ", hdr.to_string()),
                        None
                    );
                    cons(
                        inner,
                        cons(
                            sym("nt-b"),
                            if al_truthy(&(head(rr))) {
                                tail(rr)
                            } else {
                                xan_t12_subst_pred_list(tail(tail(cfld)), head(cfld), sym("nt-b"), None)
                            }
                        )
                    )
                }
            }
        } else {
            nth(2, f)
        };
        let fld = (if al_truthy(&(is_car)) { head(cfld) } else { (if (ln == 4) { nth(3, f) } else { sym("val") }) });
        xan_let_ok(
            hp(xan_t21a_chk_hdr(hdr))(
                _b(xan_t21a_chk_base(base)),
                _f(xan_t21a_chk_field(fld)),
                _l(xan_t21a_chk_no_len_param(vec![base], xan_t21a_sym_set(tail(hp), HashMap::new())))
            ),
            cons(true, vec![head(hp), tail(hp), hdr, base, fld])
        )
    }
}

/// Extracts the unrefined base type head from `base` (stripping `(Base binder pred ...)` if refined).
// local
fn xan_t21a_unrefine(base: Val) -> Val {
    if al_truthy(&(xan_t12_refine_shape_p(base, None))) {
        head(base)
    } else {
        base
    }
}

/// True when `base` is an affine `!` container type (`!vec`, `(!vec T)`, `!map`, `!strbuf`, packed `!*-vec`).
// local
fn xan_t21a_direct_affine_p(base: Val) -> bool {
    let u = xan_t21a_unrefine(base);
    if (symbolp(u) && (!u.is_none())) {
        let s = string_downcase(u.to_string());
        ((s.len() > 1) && (al_at(s, 0) == 33))
    } else if (pairp(u) && symbolp(head(u)) && (!head(u).is_none())) {
        let s = string_downcase(head(u).to_string());
        ((s.len() > 1) && (al_at(s, 0) == 33))
    } else {
        None
    }
}

/// Follows a chain of local newtype declarations to find the underlying base type, failing on any cycle.
// local
fn xan_t21a_resolve_base(nm: String, ntmap: HashMap<String, Val>, vis: Vec<String>) -> XanRespair {
    if al_truthy(&(member(nm, vis))) {
        cons(
            None,
            concat("newtype: cyclic newtype definition ", string_join(reverse(cons(nm, vis)), " -> "))
        )
    } else {
        let d = ntmap.get(nm);
        let base = xan_t21a_unrefine(al_at(d, 3));
        let bhead = (if (symbolp(base) && (!base.is_none())) { string_downcase(base.to_string()) } else { (if (pairp(base) && symbolp(head(base)) && (!head(base).is_none())) { string_downcase(head(base).to_string()) } else { "" }) });
        if ((bhead.len() > 0) && ntmap.contains_key(bhead)) {
            xan_t21a_resolve_base(bhead, ntmap, cons(nm, vis))
        } else {
            cons(true, base)
        }
    }
}

/// Validates that no declared newtype in `names` forms a cycle and builds `nm -> resolved-base`.
// local
fn xan_t21a_check_cycles(names: Val, ntmap: Val, acc: Val) -> XanRespair {
    if names.is_none() {
        cons(true, acc)
    } else {
        xan_let_ok(
            (rb(xan_t21a_resolve_base(head(names), ntmap, None)))(),
            xan_t21a_check_cycles(tail(names), ntmap, map_put(acc, head(names), rb))
        )
    }
}

/// Builds the representation-test expression for `<n>-p` over parameter `vsym` from the erased base type `rb`.
/// Returns `(cons t expr)` or fails closed with `(cons nil err)` for unmodelled bases (never falling back to `t`
/// except when `rb` is literally `any`/`val` or a type parameter in `tp-set`).
// local
fn xan_t21a_pred_expr(rb: Val, vsym: Val, tp_set: Val, sdmap: Val, amap: Val, depth: i64) -> XanRespair {
    if (depth <= 0) {
        cons(
            None,
            concat("Unmodelled newtype predicate: base type alias chain too deep for ", rb.to_string())
        )
    } else if al_truthy(&(xan_t12_symlit_p(rb))) {
        cons(true, vec![sym("and"), vec![sym("symbolp"), vsym], vec![sym("eq"), vsym, rb]])
    } else if (symbolp(rb) && (!rb.is_none())) {
        let s = string_downcase(rb.to_string());
        if (tp_set.contains_key(s) || (s == "any") || (s == "val")) {
            cons(true, true)
        } else if ((s == "i64") || (s == "fixnum")) {
            cons(true, vec![sym("fixnump"), vsym])
        } else if ((s == "int") || (s == "integer")) {
            cons(true, vec![sym("numberp"), vsym])
        } else if ((s == "f64") || (s == "float")) {
            cons(true, vec![sym("f64p"), vsym])
        } else if ((s == "num") || (s == "number")) {
            cons(true, vec![sym("or"), vec![sym("numberp"), vsym], vec![sym("f64p"), vsym]])
        } else if ((s == "str") || (s == "string")) {
            cons(true, vec![sym("stringp"), vsym])
        } else if ((s == "sym") || (s == "symbol")) {
            cons(true, vec![sym("symbolp"), vsym])
        } else if ((s == "bool") || (s == "boolean") || (s == "null") || (s == "nil") || (s == "pvec")) {
            cons(true, true)
        } else if (s == "pair") {
            cons(true, vec![sym("pairp"), vsym])
        } else if (s == "list") {
            cons(true, vec![sym("or"), vec![sym("null"), vsym], vec![sym("pairp"), vsym]])
        } else if ((s == "vec") || (s == "vector")) {
            cons(true, vec![sym("vecp"), vsym])
        } else if (s == "map") {
            cons(true, vec![sym("mapp"), vsym])
        } else if ((s == "fn") || (s == "function")) {
            cons(true, vec![sym("functionp"), vsym])
        } else if (s == "pid") {
            cons(true, vec![sym("pidp"), vsym])
        } else if (s == "slice") {
            cons(true, vec![sym("slicep"), vsym])
        } else if (s == "i64-vec") {
            cons(true, vec![sym("i64-vecp"), vsym])
        } else if (s == "i32-vec") {
            cons(true, vec![sym("i32-vecp"), vsym])
        } else if (s == "u8-vec") {
            cons(true, vec![sym("u8-vecp"), vsym])
        } else if (s == "f32-vec") {
            cons(true, vec![sym("f32-vecp"), vsym])
        } else if (s == "f64-vec") {
            cons(true, vec![sym("f64-vecp"), vsym])
        } else if sdmap.contains_key(s) {
            cons(true, vec![string_to_symbol(concat(sdmap.get(s).to_string(), "-p")), vsym])
        } else if amap.contains_key(s) {
            xan_t21a_pred_expr(xan_t21a_unrefine(amap.get(s)), vsym, tp_set, sdmap, amap, al_wrap((depth - 1)))
        } else {
            cons(None, concat("Unmodelled newtype predicate for base type ", rb.to_string()))
        }
    } else if (pairp(rb) && al_truthy(&(xan_proper_list_p(rb))) && symbolp(head(rb)) && (!head(rb).is_none())) {
        let h = string_downcase(head(rb).to_string());
        let n = xan_proper_list_len(rb);
        if ((h == "?") || (h == "or") || (h == "record") || (h == "tuple") || (h == "pvec")) {
            cons(true, true)
        } else if ((h == "vec") || (h == "vector")) {
            if (n == 3) {
                cons(true, true)
            } else {
                cons(true, vec![sym("vecp"), vsym])
            }
        } else if (h == "list") {
            cons(true, vec![sym("or"), vec![sym("null"), vsym], vec![sym("pairp"), vsym]])
        } else if (h == "pair") {
            cons(true, vec![sym("pairp"), vsym])
        } else if (h == "map") {
            cons(true, vec![sym("mapp"), vsym])
        } else if ((h == "fn") || (h == "function")) {
            cons(true, vec![sym("functionp"), vsym])
        } else if (h == "pid") {
            cons(true, vec![sym("pidp"), vsym])
        } else if ((h == "i64-vec") ||
            (h == "i32-vec") ||
            (h == "u8-vec") ||
            (h == "f32-vec") ||
            (h == "f64-vec")) {
            if (n == 2) {
                cons(true, true)
            } else {
                cons(true, vec![string_to_symbol(concat(h, "p")), vsym])
            }
        } else if sdmap.contains_key(h) {
            cons(true, vec![string_to_symbol(concat(sdmap.get(h).to_string(), "-p")), vsym])
        } else if amap.contains_key(h) {
            xan_t21a_pred_expr(xan_t21a_unrefine(amap.get(h)), vsym, tp_set, sdmap, amap, al_wrap((depth - 1)))
        } else {
            cons(None, concat("Unmodelled newtype predicate for base type ", rb.to_string()))
        }
    } else {
        cons(None, concat("Unmodelled newtype predicate for base type ", rb.to_string()))
    }
}

/// Recognizes a declared struct predicate `<S>-p` or ADT predicate `<D>-p`, returning `(cons 'struct S)` / `(cons 'data D)` or nil.
pub fn xan_t21a_nom_pred_target(hd: Val, smap: Val, dmap: Val) -> Val {
    if (!(symbolp(hd) && (!hd.is_none()))) {
        None
    } else {
        let s = string_downcase(hd.to_string());
        let n = s.len();
        if ((n > 2) &&
            ((&s[al_wrap((n - 2))..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "-p")) {
            let base = string_to_symbol((&s[0..al_wrap((n - 2))] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
            if ((!smap.is_none()) && smap.contains_key(base)) {
                cons(sym("struct"), base)
            } else if ((!dmap.is_none()) && dmap.contains_key(base)) {
                cons(sym("data"), base)
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Classifies whether one atomic kind `m` matches nominal predicate target `(cons kind-tag name)`: `'yes`, `'no`, or `'maybe`.
// local
fn xan_t21a_nom_kind_match(target: Val, m: Val) -> Val {
    let tk = head(target);
    let tn = tail(target);
    if (al_eq(m, sym("any")) || (pairp(m) && al_eq(head(m), sym("tparam")))) {
        sym("maybe")
    } else if (pairp(m) && al_eq(head(m), tk) && al_eq(head(tail(m)), tn)) {
        sym("yes")
    } else if (al_truthy(&(xan_vec_kind_p(m))) ||
        al_truthy(&(xan_tuple_kind_p(m))) ||
        al_eq(m, sym("pvec")) ||
        (pairp(m) && al_eq(head(m), sym("pvec")))) {
        sym("maybe")
    } else {
        sym("no")
    }
}

/// Filters atomic member kinds `ms` under nominal predicate `target` with branch `polarity` (`t` keeps `'yes`/`'maybe`, `nil` keeps `'no`/`'maybe`).
// local
fn xan_t21a_filter_nom_members(target: Val, polarity: Val, ms: Val, acc: Val) -> Val {
    if ms.is_none() {
        reverse(acc)
    } else {
        let m = head(ms);
        let r = xan_t21a_nom_kind_match(target, m);
        let keep = (if al_truthy(&(polarity)) { (!(al_eq(r, sym("no")))) } else { (!(al_eq(r, sym("yes")))) });
        xan_t21a_filter_nom_members(target, polarity, tail(ms), (if al_truthy(&(keep)) { cons(m, acc) } else { acc }))
    }
}

/// Evaluates a 1-arg nominal predicate `(<S>-p x)` / `(<D>-p x)` on one evaluated argument branch `(vec vid k st)`.
// local
fn xan_t21a_eval_nom_one(target: Val, hd: Val, br: Val, acc: Val) -> Val {
    let vid = al_at(br, 0);
    let k = al_at(br, 1);
    let st = al_at(br, 2);
    let root_vid = xan_vc_narrow_root_vid(vid, al_at(st, 1));
    let ar = xan_st_app(st, concat("pred:", hd.to_string()), cons(sym("pred"), hd), vec![root_vid], sym("bool"));
    let pid = head(ar);
    let s1 = tail(ar);
    let t_base = xan_st_add_tne(
        xan_st_assert_val_tag_eq(xan_st_add_tne(s1, pid, xan_st_false_id()), root_vid, 16),
        root_vid,
        xan_st_false_id()
    );
    let f_base = xan_st_add_teq(s1, pid, xan_st_false_id());
    if al_truthy(&(xan_utd_p(k))) {
        cons(
            vec![xan_st_false_id(), sym("bool"), f_base],
            cons(vec![xan_st_true_id(), sym("bool"), t_base], acc)
        )
    } else {
        let ms = xan_kind_atomic_members(k);
        let pos_ms = xan_t21a_filter_nom_members(target, true, ms, None);
        let neg_ms = xan_t21a_filter_nom_members(target, None, ms, None);
        let neg_k = (if neg_ms.is_none() { None } else { xan_make_union_kind(neg_ms) });
        let ntag = (if neg_k.is_none() { None } else { xan_kind_disjoint_tag(neg_k) });
        let f_st0 = if (neg_k.is_none() || ntag.is_none()) {
            f_base
        } else {
            xan_st_assert_val_tag_eq(f_base, root_vid, ntag)
        };
        let f_st = if al_eq(neg_k, sym("null")) {
            xan_st_add_teq(f_st0, root_vid, xan_st_false_id())
        } else {
            f_st0
        };
        let a1 = (if pos_ms.is_none() { acc } else { cons(vec![xan_st_true_id(), sym("bool"), t_base], acc) });
        if neg_ms.is_none() {
            a1
        } else {
            cons(vec![xan_st_false_id(), sym("bool"), f_st], a1)
        }
    }
}

/// Evaluates a 1-arg nominal struct/ADT predicate call across all argument evaluation branches.
// local
fn xan_t21a_eval_nom_loop(target: Val, hd: Val, brs: Val, acc: Val) -> Val {
    if brs.is_none() {
        cons(true, reverse(acc))
    } else {
        xan_t21a_eval_nom_loop(target, hd, tail(brs), xan_t21a_eval_nom_one(target, hd, head(brs), acc))
    }
}

/// Symbolic evaluator entry for `<Struct>-p` and `<Data>-p` calls reached from `xan-vc-eval-app-b`.
pub fn xan_t21a_eval_nom_pred(target: Val, hd: Val, args: Val, env: Val, st: Val, genv: Val) -> XanRespair {
    xan_let_ok(
        (brs(xan_vc_eval(head(args), env, st, genv, None)))(),
        xan_t21a_eval_nom_loop(target, hd, brs, None)
    )
}

/// True when symbol `s` (case-insensitively) occurs anywhere in type expression `ty`.
// local
fn xan_t21a_mentions_sym_p(stk: Val, target: String) -> bool {
    if stk.is_none() {
        None
    } else if (symbolp(head(stk)) &&
        (!head(stk).is_none()) &&
        (string_downcase(head(stk).to_string()) == target)) {
        true
    } else if pairp(head(stk)) {
        xan_t21a_mentions_sym_p(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), target)
    } else {
        xan_t21a_mentions_sym_p(tail(stk), target)
    }
}

/// Filters `tparams` to those actually mentioned in `base` (dropping phantom parameters for helper headers).
// local
fn xan_t21a_used_tparams(tps: Val, base: Val, acc: Val) -> Val {
    if tps.is_none() {
        reverse(acc)
    } else {
        xan_t21a_used_tparams(tail(tps), base, if al_truthy(&(xan_t21a_mentions_sym_p(vec![base], string_downcase(head(tps).to_string())))) {
            cons(head(tps), acc)
        } else {
            acc
        })
    }
}

/// Allocates a clean non-`__xa_` parameter name avoiding any symbol in `avoid`.
// local
fn xan_t21a_fresh_sym(pfx: String, k: i64, avoid: Val) -> Val {
    let cand = (if (k == 0) { pfx } else { concat(pfx, k.to_string()) });
    if avoid.contains_key(cand) {
        xan_t21a_fresh_sym(pfx, al_wrap((k + 1)), avoid)
    } else {
        string_to_symbol(cand)
    }
}

/// Wraps each substituted refinement predicate in `(requires p)`.
// local
fn xan_t21a_req_clauses(preds: Val, acc: Val) -> Val {
    if preds.is_none() {
        reverse(acc)
    } else {
        xan_t21a_req_clauses(tail(preds), cons(vec![sym("requires"), head(preds)], acc))
    }
}

/// Builds a `def` header: bare `fn-sym` when `tps` is empty, or `(fn-sym ,@tps)` when generic.
// local
fn xan_t21a_def_hdr(fn_sym: Val, tps: Val) -> Val {
    if tps.is_none() {
        fn_sym
    } else {
        cons(fn_sym, tps)
    }
}

/// Synthesizes `(type ...)`, `make-<n>`, `<n>-<field>`, `<n>-with-<field>`, and (unless affine) `<n>-p`
/// for one validated newtype declaration `d = (vec name tparams hdr base field)` with resolved base `rb`.
// local
fn xan_t21a_synth_one(d: Val, rb: Val, sdmap: Val, amap: Val) -> XanRespair {
    let name = al_at(d, 0);
    let tparams = al_at(d, 1);
    let hdr = al_at(d, 2);
    let base = al_at(d, 3);
    let fld = al_at(d, 4);
    let nlow = string_downcase(name.to_string());
    let flow = string_downcase(fld.to_string());
    let is_ref = xan_t12_refine_shape_p(base, None);
    let base_unr = (if al_truthy(&(is_ref)) { head(base) } else { base });
    let ref_b = (if al_truthy(&(is_ref)) { head(tail(base)) } else { None });
    let ref_ps = (if al_truthy(&(is_ref)) { tail(tail(base)) } else { None });
    let used_tps = xan_t21a_used_tparams(tparams, base_unr, None);
    let all_used = (xan_proper_list_len(used_tps) == xan_proper_list_len(tparams));
    let nt_ty = (if tparams.is_none() { name } else { (if al_truthy(&(all_used)) { hdr } else { base_unr }) });
    let avoid0 = xan_t21a_sym_set(tparams, map_put(map_put(HashMap::new(), nlow, true), flow, true));
    let self_s = xan_t21a_fresh_sym("nt-self", 0, avoid0);
    let new_s = xan_t21a_fresh_sym("nt-new", 0, map_put(avoid0, self_s.to_string(), true));
    let val_s = xan_t21a_fresh_sym("nt-v", 0, avoid0);
    let tp_set = xan_t21a_sym_set(tparams, HashMap::new());
    let is_bool_b = xan_t21a_bool_base_p(rb);
    let mk_body = (if al_truthy(&(is_bool_b)) { vec![sym("__xan_nt_bool_id"), fld] } else { fld });
    let acc_body = (if al_truthy(&(is_bool_b)) { vec![sym("__xan_nt_bool_id"), self_s] } else { self_s });
    let with_body = (if al_truthy(&(is_bool_b)) { vec![sym("__xan_nt_bool_id"), new_s] } else { new_s });
    let type_form = vec![sym("type"), hdr, base];
    let is_aff = xan_t21a_direct_affine_p(rb);
    let p_tvar = xan_t21a_fresh_sym("nt-t", 0, map_put(avoid0, val_s.to_string(), true));
    xan_let_ok(
        (mk_ps(
            if al_truthy(&(is_ref)) {
                xan_t12_refine_facts(vec![ref_b, ref_ps], fld, concat("newtype ", nlow), None)
            } else {
                cons(true, None)
            }
        ))(
            wi_ps(
                if al_truthy(&(is_ref)) {
                    xan_t12_refine_facts(vec![ref_b, ref_ps], new_s, concat("newtype ", nlow), None)
                } else {
                    cons(true, None)
                }
            )
        ),
        {
            let mk_reqs = (if al_truthy(&(is_ref)) { xan_t21a_req_clauses(mk_ps, None) } else { None });
            let wi_reqs = (if al_truthy(&(is_ref)) { xan_t21a_req_clauses(wi_ps, None) } else { None });
            let mk_form = cons(
                sym("def"),
                cons(
                    xan_t21a_def_hdr(string_to_symbol(concat("make-", nlow)), used_tps),
                    cons(
                        vec![vec![fld, base_unr]],
                        cons(sym("->"), cons(nt_ty, xan_append_fast(mk_reqs, vec![mk_body])))
                    )
                )
            );
            let acc_form = vec![
                sym("def"),
                xan_t21a_def_hdr(string_to_symbol(concat(nlow, "-", flow)), used_tps),
                vec![vec![self_s, nt_ty]],
                sym("->"),
                base_unr,
                acc_body
            ];
            let with_form = cons(
                sym("def"),
                cons(
                    xan_t21a_def_hdr(string_to_symbol(concat(nlow, "-with-", flow)), used_tps),
                    cons(
                        vec![vec![self_s, nt_ty], vec![new_s, base_unr]],
                        cons(sym("->"), cons(nt_ty, xan_append_fast(wi_reqs, vec![with_body])))
                    )
                )
            );
            if al_truthy(&(is_aff)) {
                cons(true, vec![type_form, mk_form, acc_form, with_form])
            } else {
                xan_let_ok(
                    (pexpr(xan_t21a_pred_expr(rb, val_s, tp_set, sdmap, amap, 32)))(),
                    {
                        let pred_form = vec![
                            sym("def"),
                            vec![string_to_symbol(concat(nlow, "-p")), p_tvar],
                            vec![vec![val_s, p_tvar]],
                            sym("->"),
                            sym("bool"),
                            pexpr
                        ];
                        cons(true, vec![type_form, mk_form, acc_form, with_form, pred_form])
                    }
                )
            }
        }
    )
}

/// Strips leading `&` or `!` from a symbol naming a declared newtype in `ntmap` (or application `(&N ...)` / `(!N ...)`).
// local
fn xan_t21a_erase_nt_type(ty: Val, ntmap: Val) -> Val {
    if (symbolp(ty) && (!ty.is_none())) {
        let s = string_downcase(ty.to_string());
        if ((s.len() > 1) &&
            ((al_at(s, 0) == 38) || (al_at(s, 0) == 33)) &&
            ntmap.contains_key((&s[1..s.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))) {
            string_to_symbol((&ty.to_string()[1..ty.to_string().len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
        } else {
            ty
        }
    } else if (pairp(ty) && al_truthy(&(xan_proper_list_p(ty)))) {
        let hd = head(ty);
        if (symbolp(hd) && (!hd.is_none())) {
            let s = string_downcase(hd.to_string());
            if ((s.len() > 1) &&
                ((al_at(s, 0) == 38) || (al_at(s, 0) == 33)) &&
                ntmap.contains_key((&s[1..s.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))) {
                cons(
                    string_to_symbol((&hd.to_string()[1..hd.to_string().len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)),
                    xan_t21a_erase_nt_types(tail(ty), ntmap, None)
                )
            } else {
                cons(hd, xan_t21a_erase_nt_types(tail(ty), ntmap, None))
            }
        } else {
            ty
        }
    } else {
        ty
    }
}

/// Maps `xan-t21a-erase-nt-type` over a list of type expressions.
// local
fn xan_t21a_erase_nt_types(xs: Val, ntmap: Val, acc: Val) -> Val {
    if (!pairp(xs)) {
        reverse(acc)
    } else {
        xan_t21a_erase_nt_types(tail(xs), ntmap, cons(xan_t21a_erase_nt_type(head(xs), ntmap), acc))
    }
}

/// Erases `&N`/`!N` on parameter type annotations of a `def`/`def-` parameter list.
// local
fn xan_t21a_erase_params(ps: Val, ntmap: Val, acc: Val) -> Val {
    if (!pairp(ps)) {
        xan_t18c_rev_tail(acc, ps)
    } else {
        let p = head(ps);
        xan_t21a_erase_params(tail(ps), ntmap, cons(
            if (pairp(p) && pairp(tail(p))) {
                cons(head(p), cons(xan_t21a_erase_nt_type(head(tail(p)), ntmap), tail(tail(p))))
            } else {
                p
            },
            acc
        ))
    }
}

/// Erases `&N`/`!N` in a `def`/`def-` return type annotation (if `-> RetType` is present).
// local
fn xan_t21a_erase_ret(rest: Val, ntmap: Val) -> Val {
    if (pairp(rest) &&
        symbolp(head(rest)) &&
        (string_downcase(head(rest).to_string()) == "->") &&
        pairp(tail(rest))) {
        cons(head(rest), cons(xan_t21a_erase_nt_type(head(tail(rest)), ntmap), tail(tail(rest))))
    } else {
        rest
    }
}

/// Applies `&N`/`!N` erasure to a single non-newtype form when declared newtypes exist in scope.
// local
fn xan_t21a_erase_form(f: Val, ntmap: Val) -> Val {
    if (ntmap.len() == 0) {
        f
    } else if (!(pairp(f) &&
        al_truthy(&(xan_proper_list_p(f))) &&
        symbolp(head(f)) &&
        (!head(f).is_none()) &&
        pairp(tail(f)))) {
        f
    } else {
        let h = string_downcase(head(f).to_string());
        if (((h == "def") || (h == "def-") || (h == "defun") || (h == "defun-local")) &&
            pairp(tail(tail(f)))) {
            cons(
                head(f),
                cons(
                    head(tail(f)),
                    cons(xan_t21a_erase_params(nth(2, f), ntmap, None), xan_t21a_erase_ret(tail(tail(tail(f))), ntmap))
                )
            )
        } else {
            f
        }
    }
}

/// Collects declared `struct`/`defstruct`/`data` names into `sdmap` (`low -> sym`) and 0-arity `type` aliases into `amap` (`low -> target`) for one scope.
// local
fn xan_t21a_collect_type_env(forms: Val, aliases: Val, sdmap: Val, amap: Val) -> Val {
    if (!pairp(forms)) {
        cons(sdmap, amap)
    } else {
        let f = head(forms);
        if (al_truthy(&(xan_t21a_raw_head_p(f, aliases))) || al_truthy(&(xan_t21a_carrier_p(f)))) {
            xan_t21a_collect_type_env(tail(forms), aliases, sdmap, amap)
        } else if (pairp(f) && al_truthy(&(xan_proper_list_p(f))) && symbolp(head(f)) && pairp(tail(f))) {
            let h = string_downcase(head(f).to_string());
            let hdr = head(tail(f));
            if ((h == "struct") || (h == "defstruct") || (h == "data")) {
                let nm = (if pairp(hdr) { head(hdr) } else { hdr });
                xan_t21a_collect_type_env(tail(forms), aliases, if (symbolp(nm) && (!nm.is_none())) {
                    map_put(sdmap, string_downcase(nm.to_string()), nm)
                } else {
                    sdmap
                }, amap)
            } else if ((h == "type") && (xan_proper_list_len(f) == 3) && symbolp(hdr) && (!hdr.is_none())) {
                xan_t21a_collect_type_env(tail(forms), aliases, sdmap, map_put(amap, string_downcase(hdr.to_string()), nth(2, f)))
            } else {
                xan_t21a_collect_type_env(tail(forms), aliases, sdmap, amap)
            }
        } else {
            xan_t21a_collect_type_env(tail(forms), aliases, sdmap, amap)
        }
    }
}

/// First pass over one scope (top-level or module body): parses and validates every newtype/carrier, returning
/// `(cons t (vec ntmap order parsed-by-pos))` where `ntmap` maps lowercase name -> parsed decl vec.
// local
fn xan_t21a_collect_scope(forms: Val, aliases: Val, ntmap: Val, order: Val) -> XanRespair {
    if (!pairp(forms)) {
        cons(true, vec![ntmap, reverse(order)])
    } else {
        let f = head(forms);
        if (al_truthy(&(xan_t21a_raw_head_p(f, aliases))) || al_truthy(&(xan_t21a_carrier_p(f)))) {
            xan_let_ok(
                d(xan_t21a_parse_decl(f))(),
                {
                    let nlow = string_downcase((al_at(d, 0)).to_string());
                    xan_t21a_collect_scope(tail(forms), aliases, map_put(ntmap, nlow, d), cons(nlow, order))
                }
            )
        } else {
            xan_t21a_collect_scope(tail(forms), aliases, ntmap, order)
        }
    }
}

/// Second pass over one scope: replaces each newtype/carrier with its synthesized `(type ...)` + helper forms,
/// erases `&N`/`!N` on sibling defs, and recursively desugars `(module ...)` bodies.
// local
fn xan_t21a_rewrite_scope(forms: Val, aliases: Val, ntmap: Val, rbmap: Val, sdmap: Val, amap: Val, acc: Val) -> XanRespair {
    if (!pairp(forms)) {
        cons(true, reverse(acc))
    } else {
        let f = head(forms);
        if (al_truthy(&(xan_t21a_raw_head_p(f, aliases))) || al_truthy(&(xan_t21a_carrier_p(f)))) {
            xan_let_ok(
                d(xan_t21a_parse_decl(f))(),
                {
                    let nlow = string_downcase((al_at(d, 0)).to_string());
                    let rb = rbmap.get(nlow);
                    xan_let_ok(
                        (emitted(xan_t21a_synth_one(d, rb, sdmap, amap)))(),
                        xan_t21a_rewrite_scope(tail(forms), aliases, ntmap, rbmap, sdmap, amap, xan_rev_append(emitted, acc))
                    )
                }
            )
        } else if (pairp(f) &&
            al_truthy(&(xan_proper_list_p(f))) &&
            al_eq(head(f), sym("module")) &&
            pairp(tail(f))) {
            xan_let_ok(
                (mb2(xan_t21a_desugar_scope(tail(tail(f)), xan_t21a_macro_aliases(tail(tail(f)), aliases))))(),
                xan_t21a_rewrite_scope(tail(forms), aliases, ntmap, rbmap, sdmap, amap, cons(cons(sym("module"), cons(head(tail(f)), mb2)), acc))
            )
        } else if (pairp(f) &&
            al_truthy(&(xan_proper_list_p(f))) &&
            symbolp(head(f)) &&
            (string_downcase(head(f).to_string()) == "__xa_newtype_meta")) {
            xan_t21a_rewrite_scope(tail(forms), aliases, ntmap, rbmap, sdmap, amap, acc)
        } else {
            xan_t21a_rewrite_scope(tail(forms), aliases, ntmap, rbmap, sdmap, amap, cons(xan_t21a_erase_form(f, ntmap), acc))
        }
    }
}

/// Desugars all newtype declarations and carriers in one scope (top-level or module body).
// local
fn xan_t21a_desugar_scope(forms: Val, aliases: Val) -> XanRespair {
    let tenv = xan_t21a_collect_type_env(forms, aliases, HashMap::new(), HashMap::new());
    xan_let_ok(
        (col(xan_t21a_collect_scope(forms, aliases, HashMap::new(), None)))(rbmap(xan_t21a_check_cycles(al_at(col, 1), al_at(col, 0), HashMap::new()))),
        xan_t21a_rewrite_scope(forms, aliases, al_at(col, 0), rbmap, head(tenv), tail(tenv), None)
    )
}

/// True when a resolved newtype base is `bool` or `(? bool)`, whose erased helpers perform no runtime validation.
// local
fn xan_t21a_bool_base_p(rb: Val) -> bool {
    if (symbolp(rb) && (!rb.is_none())) {
        let s = string_downcase(rb.to_string());
        ((s == "bool") || (s == "boolean"))
    } else if (pairp(rb) &&
        al_truthy(&(xan_proper_list_p(rb))) &&
        (xan_proper_list_len(rb) == 2) &&
        symbolp(head(rb)) &&
        (string_downcase(head(rb).to_string()) == "?") &&
        symbolp(head(tail(rb))) &&
        (!head(tail(rb)).is_none())) {
        let s = string_downcase(head(tail(rb)).to_string());
        ((s == "bool") || (s == "boolean"))
    } else {
        None
    }
}

/// True if any form in `stk` mentions the internal `__xan_nt_bool_id` marker (forbidden in user source).
// local
fn xan_t21a_uses_bool_id_p(stk: Val) -> bool {
    if stk.is_none() {
        None
    } else if al_eq(head(stk), sym("__xan_nt_bool_id")) {
        true
    } else if pairp(head(stk)) {
        xan_t21a_uses_bool_id_p(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))))
    } else {
        xan_t21a_uses_bool_id_p(tail(stk))
    }
}

/// Top-level Wave-T21 Pillar A desugar pass for alien-verify: fast-paths when no newtype or carrier is present.
pub fn xan_t21a_desugar(forms: Val) -> XanRespair {
    if al_truthy(&(xan_t21a_uses_bool_id_p(forms))) {
        cons(None, "Reserved internal form __xan_nt_bool_id is not allowed in user code")
    } else {
        let aliases = xan_t21a_macro_aliases(forms, HashMap::new());
        if (!(al_truthy(&(xan_t21a_present_p(forms, aliases))))) {
            cons(true, forms)
        } else {
            xan_t21a_desugar_scope(forms, aliases)
        }
    }
}

/// Lowercase names (module-qualified `mod/name` inside a module body) of the non-generic newtypes over a scalar the
/// trait desugar models exactly (`i64`, `int`, `bool`, `str`, refined or not). Wave-T9C admits these as impl types:
/// each keeps its own nominal receiver key, while every value stays the erased base in the verification conditions.
pub fn xan_t21a_nominal_scalars(forms: Val) -> HashMap<String, bool> {
    xan_t21a_nominal_loop(forms, xan_t21a_macro_aliases(forms, HashMap::new()), "", HashMap::new())
}

/// Scope walk of `xan-t21a-nominal-scalars`: `pfx` is `""` at top level and `"mod/"` inside a module body.
// local
fn xan_t21a_nominal_loop(forms: Val, aliases: Val, pfx: String, acc: Val) -> HashMap<String, bool> {
    if (!pairp(forms)) {
        acc
    } else {
        let f = head(forms);
        xan_t21a_nominal_loop(tail(forms), aliases, pfx, (if (al_truthy(&(xan_t21a_raw_head_p(f, aliases))) || al_truthy(&(xan_t21a_carrier_p(f)))) { {
            let r = xan_t21a_parse_decl(f);
            if (al_truthy(&(head(r))) &&
                (al_at(tail(r), 1)).is_none() &&
                al_truthy(&(xan_t21a_scalar_base_p(xan_t21a_unrefine(al_at(tail(r), 3)))))) {
                map_put(acc, concat(pfx, string_downcase((al_at(tail(r), 0)).to_string())), true)
            } else {
                acc
            }
        } } else { (if (pairp(f) &&
            al_truthy(&(xan_proper_list_p(f))) &&
            al_eq(head(f), sym("module")) &&
            pairp(tail(f)) &&
            symbolp(head(tail(f))) &&
            (!head(tail(f)).is_none())) { xan_t21a_nominal_loop(tail(tail(f)), xan_t21a_macro_aliases(tail(tail(f)), aliases), concat(string_downcase(head(tail(f)).to_string()), "/"), acc) } else { acc }) }))
    }
}

/// True for an unrefined base the trait desugar models exactly as a scalar.
// local
fn xan_t21a_scalar_base_p(b: Val) -> bool {
    if symbolp(b) {
        if (!b.is_none()) {
            {
                let s = string_downcase(b.to_string());
                (
                    (s == "i64") ||
                    (
                        (s == "int") ||
                        ((s == "fixnum") || ((s == "bool") || ((s == "boolean") || ((s == "str") || (s == "string")))))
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

