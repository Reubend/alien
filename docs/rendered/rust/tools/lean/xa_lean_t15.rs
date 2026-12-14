// [Alien pure view (rust) | 309 fns, 0 structs | 0 effectful]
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

/// Case-folded name test, the reader's symbol identity.
// local
fn xal_t15_is(x: Val, name: String) -> bool {
    (symbolp(x) && ((!x.is_none()) && (string_downcase(x.to_string()) == name)))
}

/// Keyword symbol (`:host`, `:where`, `:type`, `:opt`).
pub fn xal_t15_kw_p(x: Val) -> bool {
    if symbolp(x) {
        if (!x.is_none()) {
            {
                let s = x.to_string();
                ((s.len() > 0) && (al_at(s, 0) == 58))
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// Declared names may never start with a space (design 4.3): the checker's record encoding reserves them.
pub fn xal_t15_space_sym_p(x: Val) -> bool {
    if symbolp(x) {
        if (!x.is_none()) {
            {
                let s = x.to_string();
                ((s.len() > 0) && (al_at(s, 0) == 32))
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// The reserved-name diagnostic of design 4.3.
// local
fn xal_t15_space_err(x: Val) -> Val {
    cons(
        None,
        concat("Type error: type name |", x.to_string(), "| is reserved: names may not start with a space")
    )
}

/// Prefix of every synthesized record struct; user source may never spell it.
pub fn xal_t15_rec_pfx() -> Val {
    "__xal_rec_"
}

/// Hex digit of a nibble.
// local
fn xal_t15_hexd(v: i64) -> String {
    (&"0123456789abcdef"[v..al_wrap((v + 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
}

/// FNV-1a-32 of a string, over its bytes.
// local
fn xal_t15_fnv_loop(s: String, i: i64, h: i64) -> i64 {
    if (i >= s.len()) {
        h
    } else {
        xal_t15_fnv_loop(s, al_wrap((i + 1)), (al_wrap(((h ^ al_at(s, i)) * 16777619)) & 4294967295))
    }
}

/// Eight lowercase hex digits of FNV-1a-32 (the design's content-derived record name).
pub fn xal_t15_fnv32_hex(s: String) -> String {
    xal_t15_hex8(xal_t15_fnv_loop(s, 0, 2166136261), 7, "")
}

/// Format the low 32 bits of `h` as eight hex digits.
// local
fn xal_t15_hex8(h: i64, i: i64, acc: String) -> String {
    if (i < 0) {
        acc
    } else {
        xal_t15_hex8((h >> 4), al_wrap((i - 1)), concat(xal_t15_hexd((h & 15)), acc))
    }
}

/// Shallow walk: does any subterm satisfy a symbol predicate keyed by name? Quoted data is skipped.
// local
fn xal_t15_find_sym(stk: Val, needle: String) -> Val {
    if stk.is_none() {
        None
    } else if pairp(head(stk)) {
        if al_eq(head(head(stk)), sym("quote")) {
            xal_t15_find_sym(tail(stk), needle)
        } else {
            xal_t15_find_sym(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), needle)
        }
    } else if (symbolp(head(stk)) &&
        (!head(stk).is_none()) &&
        al_truthy(&(xal_str_contains_p(string_downcase(head(stk).to_string()), needle)))) {
        head(stk)
    } else {
        xal_t15_find_sym(tail(stk), needle)
    }
}

/// Recognize a `(record ...)` / `(!record ...)` type form.
pub fn xal_t15_rec_form_p(x: Val) -> bool {
    if pairp(x) {
        if al_truthy(&(xal_proper_list_p(x))) {
            al_or(xal_t15_is(head(x), "record"), || xal_t15_is(head(x), "!record"))
        } else {
            None
        }
    } else {
        None
    }
}

/// Most record types one annotation may nest (design 4.1).
// local
fn xal_t15_rec_depth_cap() -> Val {
    16
}

/// Record context: #(ralias reg canon refs aliases defs) where `ralias` maps a record alias to its struct name,
/// `reg` a struct name to its record info, `canon` a canonical text to its struct name, `refs` a refined alias to
/// `(base binder preds)`, `aliases` every plain alias to its body and `defs` the names the program defines.
// local
fn xal_t15_rctx(ralias: Val, reg: Val, canon: Val, refs: Val, aliases: Val, defs: Val) -> Val {
    vec![ralias, reg, canon, refs, aliases, defs]
}

/// Record info: #(sname closed fields) with fields `#(key-lc req type idx nullable preds)` sorted by key.
// local
fn xal_t15_rinfo(sname: Val, closed: Val, fields: Val) -> Val {
    vec![sname, closed, fields]
}

/// Value-field name of record field `idx`.
// local
fn xal_t15_kfield(idx: i64) -> String {
    concat("k", idx.to_string())
}

/// Presence-flag field name of optional record field `idx`.
// local
fn xal_t15_hfield(idx: i64) -> String {
    concat("h", idx.to_string())
}

/// Accessor or updater symbol of a synthesized record struct.
pub fn xal_t15_rec_op(sname: String, op: String) -> Val {
    string_to_symbol(concat(string_downcase(sname), "-", op))
}

/// Refinement shape of a type: `(Base binder pred ...)` with a symbol binder, returned as `(base binder preds)`.
// local
fn xal_t15_refine_shape(ty: Val) -> Val {
    if (pairp(ty) &&
        al_truthy(&(xal_proper_list_p(ty))) &&
        (xal_proper_list_len(ty) >= 3) &&
        symbolp(head(ty)) &&
        al_truthy(&(xal_t15c_name_sym_p(head(tail(ty))))) &&
        (!al_truthy(&(xal_t15_kw_p(head(tail(ty)))))) &&
        pairp(nth(2, ty))) {
        vec![head(ty), head(tail(ty)), tail(tail(ty))]
    } else {
        None
    }
}

/// Resolve a field type to `(base preds)` through refined aliases (chains included, depth-capped); preds are
/// already instantiated over the binder symbol `p` returned alongside: `(base binder preds)`.
// local
fn xal_t15_field_refine(ty: Val, refs: Val, aliases: Val, depth: i64) -> Val {
    if (depth > 32) {
        None
    } else if (symbolp(ty) && (!ty.is_none()) && aliases.contains_key(string_downcase(ty.to_string()))) {
        let r = xal_t15_refine_shape(aliases.get(string_downcase(ty.to_string())));
        if r.is_none() {
            None
        } else {
            xal_t15_refine_merge(r, refs, aliases, depth)
        }
    } else {
        let r = xal_t15_refine_shape(ty);
        if r.is_none() {
            None
        } else {
            xal_t15_refine_merge(r, refs, aliases, depth)
        }
    }
}

/// Combine one refinement layer with the layers of its base alias, renaming the base's binder to ours.
// local
fn xal_t15_refine_merge(r: Val, refs: Val, aliases: Val, depth: i64) -> Val {
    let inner = xal_t15_field_refine(head(r), refs, aliases, al_wrap((depth + 1)));
    if inner.is_none() {
        r
    } else {
        vec![
            head(inner),
            head(tail(r)),
            xal_append_fast(xal_t15_subst_sym_list(nth(2, inner), head(tail(inner)), head(tail(r))), nth(2, r))
        ]
    }
}

/// Substitute a symbol by a term in every form of a list (quoted data untouched).
pub fn xal_t15_subst_sym_list(xs: Val, from: Val, to: Val) -> Val {
    if (!pairp(xs)) {
        xs
    } else {
        cons(xal_t15_subst_sym(head(xs), from, to), xal_t15_subst_sym_list(tail(xs), from, to))
    }
}

/// Substitute a symbol by a term in one form (quoted data untouched).
pub fn xal_t15_subst_sym(e: Val, from: Val, to: Val) -> Val {
    if (symbolp(e) && al_eq(e, from)) {
        to
    } else if (!pairp(e)) {
        e
    } else if al_eq(head(e), sym("quote")) {
        e
    } else {
        cons(xal_t15_subst_sym(head(e), from, to), xal_t15_subst_sym_list(tail(e), from, to))
    }
}

/// True when a type (through plain aliases) contains a record anywhere below a container head (a quoted singleton
/// symbol `'circle` is a literal, never a type reference, even when it case-folds to an alias name).
// local
fn xal_t15_nested_rec_p(ty: Val, rc: Val, top: bool, depth: i64) -> bool {
    if (depth > 64) {
        true
    } else if al_truthy(&(xal_t15_rec_form_p(ty))) {
        (!al_truthy(&(top)))
    } else if (symbolp(ty) && (!ty.is_none())) {
        let s = string_downcase(ty.to_string());
        if ((!al_truthy(&(top))) && (al_at(rc, 0)).contains_key(s)) {
            true
        } else {
            (if (!al_truthy(&(top))) { string_eq_at(s, 0, xal_t15_rec_pfx()) } else { None })
        }
    } else if (pairp(ty) && al_eq(head(ty), sym("quote"))) {
        None
    } else if (pairp(ty) && al_truthy(&(xal_proper_list_p(ty)))) {
        xal_t15_nested_rec_list_p(tail(ty), rc, depth)
    } else {
        None
    }
}

/// xal-t15-nested-rec-p over the arguments of a container type.
// local
fn xal_t15_nested_rec_list_p(xs: Val, rc: Val, depth: i64) -> bool {
    if (!pairp(xs)) {
        None
    } else if al_truthy(&(xal_t15_nested_rec_p(head(xs), rc, None, al_wrap((depth + 1))))) {
        true
    } else {
        xal_t15_nested_rec_list_p(tail(xs), rc, depth)
    }
}

/// Wave-T12 features below a container inside a record field (refined aliases, singleton unions, length variables)
/// are beyond the direct-field boundary of design 4.7 and fail closed.
// local
fn xal_t15_nested_t12_p(ty: Val, aliases: Val, top: bool, depth: i64) -> bool {
    if (depth > 64) {
        true
    } else if (symbolp(ty) && (!ty.is_none())) {
        (
            (!al_truthy(&(top))) &&
            (
                aliases.contains_key(string_downcase(ty.to_string())) &&
                (!xal_t15_refine_shape(aliases.get(string_downcase(ty.to_string()))).is_none())
            )
        )
    } else if (!(pairp(ty) && al_truthy(&(xal_proper_list_p(ty))))) {
        None
    } else if al_eq(head(ty), sym("quote")) {
        (!al_truthy(&(top)))
    } else if ((!al_truthy(&(top))) && (!xal_t15_refine_shape(ty).is_none())) {
        true
    } else if (al_truthy(&(xal_t15_is(head(ty), "vec"))) &&
        (xal_proper_list_len(ty) == 3) &&
        symbolp(nth(2, ty))) {
        true
    } else if al_truthy(&(xal_t15_is(head(ty), "or"))) {
        xal_t15_nested_t12_list_p(tail(ty), aliases, top, depth)
    } else {
        xal_t15_nested_t12_list_p(tail(ty), aliases, None, depth)
    }
}

/// xal-t15-nested-t12-p over a list of type arguments.
// local
fn xal_t15_nested_t12_list_p(xs: Val, aliases: Val, top: bool, depth: i64) -> bool {
    if (!pairp(xs)) {
        None
    } else if al_truthy(&(xal_t15_nested_t12_p(head(xs), aliases, top, al_wrap((depth + 1))))) {
        true
    } else {
        xal_t15_nested_t12_list_p(tail(xs), aliases, top, depth)
    }
}

/// Parse the fields of a record form into `#(key-lc req raw-type)` triples plus the openness flag, or an error.
// local
fn xal_t15_parse_fields(fs: Val, seen: HashMap<String, bool>, acc: Val) -> Val {
    if fs.is_none() {
        cons(true, cons(true, reverse(acc)))
    } else if al_truthy(&(xal_t15_is(head(fs), "&open"))) {
        if tail(fs).is_none() {
            cons(true, cons(None, reverse(acc)))
        } else if (pairp(tail(fs)) &&
            tail(tail(fs)).is_none() &&
            symbolp(head(tail(fs))) &&
            (!al_truthy(&(xal_t15_kw_p(head(tail(fs))))))) {
            cons(None, concat("Unmodelled record operation: row variable ", head(tail(fs)).to_string()))
        } else {
            cons(None, "Type error: &open must end a record type")
        }
    } else {
        let f = head(fs);
        if (!(pairp(f) && al_truthy(&(xal_proper_list_p(f))))) {
            cons(
                None,
                concat("Type error: malformed record field ", format_sexp(f), ", expected (:key T) or (:key :opt T)")
            )
        } else if (!al_truthy(&(xal_t15_kw_p(head(f))))) {
            cons(None, concat("Type error: record key must be a keyword symbol, got ", format_sexp(head(f))))
        } else if (!(((xal_proper_list_len(f) == 2) && (!al_truthy(&(xal_t15_kw_p(head(tail(f))))))) ||
            ((xal_proper_list_len(f) == 3) &&
                al_truthy(&(xal_t15_is(head(tail(f)), ":opt"))) &&
                (!(al_truthy(&(xal_t15_kw_p(nth(2, f))))))))) {
            cons(
                None,
                concat("Type error: malformed record field ", format_sexp(f), ", expected (:key T) or (:key :opt T)")
            )
        } else if seen.contains_key(string_downcase(head(f).to_string())) {
            cons(None, concat("Type error: duplicate record key ", string_downcase(head(f).to_string())))
        } else {
            xal_t15_parse_fields(tail(fs), map_put(seen, string_downcase(head(f).to_string()), true), cons(
                vec![
                    string_downcase(head(f).to_string()),
                    (xal_proper_list_len(f) == 2),
                    (if (xal_proper_list_len(f) == 2) { head(tail(f)) } else { nth(2, f) })
                ],
                acc
            ))
        }
    }
}

/// Insert one parsed field into a key-sorted list.
// local
fn xal_t15_ins_field(f: Val, xs: Val) -> Val {
    if xs.is_none() {
        vec![f]
    } else if al_truthy(&(xal_t15_str_lt(al_at(f, 0), al_at(head(xs), 0), 0))) {
        cons(f, xs)
    } else {
        cons(head(xs), xal_t15_ins_field(f, tail(xs)))
    }
}

/// Bytewise string order (shorter prefix first), the canonical key order.
pub fn xal_t15_str_lt(a: String, b: String, i: i64) -> bool {
    if (i >= b.len()) {
        None
    } else if (i >= a.len()) {
        true
    } else if (al_at(a, i) < al_at(b, i)) {
        true
    } else if (al_at(a, i) > al_at(b, i)) {
        None
    } else {
        xal_t15_str_lt(a, b, al_wrap((i + 1)))
    }
}

/// Sort parsed fields by key.
// local
fn xal_t15_sort_fields(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else {
        xal_t15_sort_fields(tail(xs), xal_t15_ins_field(head(xs), acc))
    }
}

/// True when a type admits nil, so an optional key of that type needs its presence flag to tell absent from nil.
// local
fn xal_t15_nullable_p(ty: Val) -> bool {
    if ty.is_none() {
        true
    } else {
        al_or(
            xal_t15_is(ty, "any"),
            || al_or(
                xal_t15_is(ty, "nil"),
                || if pairp(ty) {
                    al_or(
                        xal_t15_is(head(ty), "?"),
                        || if al_truthy(&(xal_t15_is(head(ty), "or"))) {
                            (!((member(None, tail(ty))).is_none()))
                        } else {
                            None
                        }
                    )
                } else {
                    None
                }
            )
        )
    }
}

/// Canonicalize a record form, registering it (and every record nested in a field) in the context. Returns
/// `(vec ok sname-or-error rc)`.
pub fn xal_t15_canon_rec(r: Val, rc: Val, depth: i64) -> Val {
    if (depth > xal_t15_rec_depth_cap()) {
        vec![None, "Type error: record type nests deeper than 16 levels", rc]
    } else {
        let pf = xal_t15_parse_fields(tail(r), HashMap::new(), None);
        if head(pf).is_none() {
            vec![None, tail(pf), rc]
        } else {
            let fr = xal_t15_canon_fields(xal_t15_sort_fields(tail(tail(pf)), None), rc, depth, 0, None);
            if (al_at(fr, 0)).is_none() {
                fr
            } else {
                xal_t15_register(head(tail(pf)), al_at(fr, 1), al_at(fr, 2))
            }
        }
    }
}

/// True when a canonical field type names a registered record shape any of whose fields (recursively) is refined.
pub fn xal_t15_refined_rec_p(ty: Val, rc: Val) -> bool {
    let ri = if (symbolp(ty) && (!ty.is_none())) {
        al_map_get_or(al_at(rc, 1), string_downcase(ty.to_string()), None)
    } else {
        None
    };
    (if (!ri.is_none()) { xal_t15_refined_fields_p(al_at(ri, 2), rc) } else { None })
}

/// True when some field carries refinement predicates or is itself a refined nested record.
// local
fn xal_t15_refined_fields_p(fs: Val, rc: Val) -> bool {
    if fs.is_none() {
        None
    } else if (!((al_at(head(fs), 5)).is_none())) {
        true
    } else if al_truthy(&(xal_t15_refined_rec_p(al_at(head(fs), 2), rc))) {
        true
    } else {
        xal_t15_refined_fields_p(tail(fs), rc)
    }
}

/// Canonicalize each sorted field: nested records become their struct names, refined field types are reduced to
/// their base with the predicates kept, and fail-closed shapes are rejected. Returns `(vec ok fields-or-err rc)`.
// local
fn xal_t15_canon_fields(fs: Val, rc: Val, depth: i64, idx: i64, acc: Val) -> Val {
    if fs.is_none() {
        vec![true, reverse(acc), rc]
    } else {
        let f = head(fs);
        let raw = al_at(f, 2);
        let aliases = al_at(rc, 4);
        let rr = xal_t15_canon_ftype(raw, rc, depth);
        if (al_at(rr, 0)).is_none() {
            rr
        } else if al_truthy(&(xal_t15_nested_rec_p(al_at(rr, 1), al_at(rr, 2), true, 0))) {
            vec![
                None,
                concat("Unmodelled record operation: record nested inside a container in field ", al_at(f, 0)),
                rc
            ]
        } else if al_truthy(&(xal_t15_nested_t12_p(raw, aliases, true, 0))) {
            vec![
                None,
                concat("Unmodelled record operation: Wave-T12 type nested inside record field ", al_at(f, 0)),
                rc
            ]
        } else if al_truthy(&(xal_t15_refined_rec_p(al_at(rr, 1), al_at(rr, 2)))) {
            vec![
                None,
                concat("Unmodelled record operation: record with refined fields nested in record field ", al_at(f, 0)),
                rc
            ]
        } else {
            let ref_ = xal_t15_field_refine(raw, al_at(rc, 3), aliases, 0);
            let ty = (if ref_.is_none() { al_at(rr, 1) } else { head(ref_) });
            let preds = if ref_.is_none() {
                None
            } else {
                xal_t15_subst_sym_list(nth(2, ref_), head(tail(ref_)), sym("__xal_fld"))
            };
            xal_t15_canon_fields(tail(fs), al_at(rr, 2), depth, al_wrap((idx + 1)), cons(vec![al_at(f, 0), al_at(f, 1), ty, idx, xal_t15_nullable_p(ty), preds], acc))
        }
    }
}

/// Canonicalize one field type: a direct record form or record alias becomes its struct name.
// local
fn xal_t15_canon_ftype(raw: Val, rc: Val, depth: i64) -> Val {
    if al_truthy(&(xal_t15_rec_form_p(raw))) {
        xal_t15_canon_rec(raw, rc, al_wrap((depth + 1)))
    } else if (symbolp(raw) &&
        (!raw.is_none()) &&
        (al_at(rc, 0)).contains_key(string_downcase(raw.to_string()))) {
        vec![true, string_to_symbol((al_at(rc, 0)).get(string_downcase(raw.to_string()))), rc]
    } else if (pairp(raw) &&
        al_truthy(&(xal_proper_list_p(raw))) &&
        al_truthy(&(xal_t15_find_rec_form(vec![raw])))) {
        vec![None, "Unmodelled record operation: record nested inside a container", rc]
    } else {
        vec![true, raw, rc]
    }
}

/// True when a record form occurs anywhere inside a type.
// local
fn xal_t15_find_rec_form(stk: Val) -> bool {
    if stk.is_none() {
        None
    } else if al_truthy(&(xal_t15_rec_form_p(head(stk)))) {
        true
    } else if pairp(head(stk)) {
        xal_t15_find_rec_form(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))))
    } else {
        xal_t15_find_rec_form(tail(stk))
    }
}

/// Canonical text of a canonicalized field list (keys sorted, base types, refinement predicates included).
// local
fn xal_t15_canon_text(closed: bool, fs: Val) -> String {
    format_sexp(
        cons(
            sym("record"),
            xal_t15_canon_text_fields(fs, (if al_truthy(&(closed)) { None } else { vec![sym("&open")] }))
        )
    )
}

/// Field part of xal-t15-canon-text.
// local
fn xal_t15_canon_text_fields(fs: Val, tail_2: Val) -> Val {
    if fs.is_none() {
        tail_2
    } else {
        let f = head(fs);
        cons(
            vec![
                string_to_symbol(al_at(f, 0)),
                (if al_truthy(&(al_at(f, 1))) { sym(":req") } else { sym(":opt") }),
                al_at(f, 2),
                al_at(f, 5)
            ],
            xal_t15_canon_text_fields(tail(fs), tail_2)
        )
    }
}

/// Register a canonical shape under its content-derived struct name (a `_N` suffix resolves hash collisions).
// local
fn xal_t15_register(closed: bool, fs: Val, rc: Val) -> Val {
    let txt = xal_t15_canon_text(closed, fs);
    if (al_at(rc, 2)).contains_key(txt) {
        vec![true, (al_at(rc, 2)).get(txt), rc]
    } else {
        let nm = xal_t15_fresh_name(concat(xal_t15_rec_pfx(), xal_t15_fnv32_hex(txt)), al_at(rc, 1), 1);
        vec![
            true,
            nm,
            xal_t15_rctx(al_at(rc, 0), map_put(al_at(rc, 1), nm, xal_t15_rinfo(nm, closed, fs)), map_put(al_at(rc, 2), txt, nm), al_at(rc, 3), al_at(rc, 4), al_at(rc, 5))
        ]
    }
}

/// First free struct name for a hash (the base, then `_2`, `_3`, ...).
// local
fn xal_t15_fresh_name(base: String, reg: Val, n: i64) -> String {
    let nm = (if (n == 1) { base } else { concat(base, "_", n.to_string()) });
    if reg.contains_key(nm) {
        xal_t15_fresh_name(base, reg, al_wrap((n + 1)))
    } else {
        nm
    }
}

/// Collect plain aliases and record aliases (`(type Name (record ...))`, possibly through other aliases).
// local
fn xal_t15_collect_aliases(forms: Val, aliases: Val) -> Val {
    if forms.is_none() {
        aliases
    } else if (pairp(head(forms)) &&
        al_eq(head(head(forms)), sym("type")) &&
        al_truthy(&(xal_proper_list_p(head(forms)))) &&
        (xal_proper_list_len(head(forms)) == 3) &&
        symbolp(head(tail(head(forms))))) {
        xal_t15_collect_aliases(tail(forms), map_put(aliases, string_downcase(head(tail(head(forms))).to_string()), nth(2, head(forms))))
    } else {
        xal_t15_collect_aliases(tail(forms), aliases)
    }
}

/// Register every record alias, following alias-of-alias chains; generic record aliases fail closed.
// local
fn xal_t15_reg_aliases(ks: Val, rc: Val) -> Val {
    if ks.is_none() {
        vec![true, None, rc]
    } else {
        let r = xal_t15_alias_rec(head(ks), rc, 0);
        if (al_at(r, 0)).is_none() {
            r
        } else {
            xal_t15_reg_aliases(tail(ks), al_at(r, 2))
        }
    }
}

/// Resolve one alias: when it reaches a record, register the shape and map the alias to the struct.
// local
fn xal_t15_alias_rec(k: String, rc: Val, depth: i64) -> Val {
    let body = (al_at(rc, 4)).get(k);
    if (depth > 32) {
        vec![true, None, rc]
    } else if (al_at(rc, 0)).contains_key(k) {
        vec![true, (al_at(rc, 0)).get(k), rc]
    } else if al_truthy(&(xal_t15_rec_form_p(body))) {
        let r = xal_t15_canon_rec(body, rc, 0);
        if (al_at(r, 0)).is_none() {
            r
        } else {
            let rc2 = al_at(r, 2);
            vec![
                true,
                al_at(r, 1),
                xal_t15_rctx(map_put(al_at(rc2, 0), k, al_at(r, 1)), al_at(rc2, 1), al_at(rc2, 2), al_at(rc2, 3), al_at(rc2, 4), al_at(rc2, 5))
            ]
        }
    } else if (symbolp(body) &&
        (!body.is_none()) &&
        (al_at(rc, 4)).contains_key(string_downcase(body.to_string()))) {
        let r = xal_t15_alias_rec(string_downcase(body.to_string()), rc, al_wrap((depth + 1)));
        if ((al_at(r, 0)).is_none() || (al_at(r, 1)).is_none()) {
            r
        } else {
            let rc2 = al_at(r, 2);
            vec![
                true,
                al_at(r, 1),
                xal_t15_rctx(map_put(al_at(rc2, 0), k, al_at(r, 1)), al_at(rc2, 1), al_at(rc2, 2), al_at(rc2, 3), al_at(rc2, 4), al_at(rc2, 5))
            ]
        }
    } else {
        vec![true, None, rc]
    }
}

/// Generic record aliases `(type (Box a) (record ...))` are outside the modelled subset.
// local
fn xal_t15_generic_rec_alias(forms: Val) -> Val {
    if forms.is_none() {
        None
    } else if (pairp(head(forms)) &&
        al_eq(head(head(forms)), sym("type")) &&
        pairp(tail(head(forms))) &&
        pairp(head(tail(head(forms)))) &&
        al_truthy(&(xal_t15_find_rec_form(tail(tail(head(forms))))))) {
        head(head(tail(head(forms))))
    } else {
        xal_t15_generic_rec_alias(tail(forms))
    }
}

/// Rewrite every record type form of a program into its struct name (quoted data untouched). Returns
/// `(vec ok form-or-err rc)`.
pub fn xal_t15_rw_types(e: Val, rc: Val) -> Val {
    if al_truthy(&(xal_t15_rec_form_p(e))) {
        let r = xal_t15_canon_rec(e, rc, 0);
        if (al_at(r, 0)).is_none() {
            r
        } else {
            vec![true, string_to_symbol(al_at(r, 1)), al_at(r, 2)]
        }
    } else if (!pairp(e)) {
        vec![true, e, rc]
    } else if al_eq(head(e), sym("quote")) {
        vec![true, e, rc]
    } else {
        let a = xal_t15_rw_types(head(e), rc);
        if (al_at(a, 0)).is_none() {
            a
        } else {
            let d = xal_t15_rw_types(tail(e), al_at(a, 2));
            if (al_at(d, 0)).is_none() {
                d
            } else {
                vec![true, cons(al_at(a, 1), al_at(d, 1)), al_at(d, 2)]
            }
        }
    }
}

/// Every name a binding pattern introduces (quoted data excluded); keywords, `t` and `nil` bind nothing.
pub fn xal_t15_pat_syms(p: Val, acc: Val) -> Val {
    if (symbolp(p) && (!p.is_none()) && (!(al_eq(p, true))) && (!al_truthy(&(xal_t15_kw_p(p))))) {
        cons(p, acc)
    } else if (!pairp(p)) {
        acc
    } else if al_eq(head(p), sym("quote")) {
        acc
    } else {
        xal_t15_pat_syms(tail(p), xal_t15_pat_syms(head(p), acc))
    }
}

/// Shadow every listed name (bound to a non-record local).
pub fn xal_t15_env_none(syms: Val, env: Val) -> Val {
    if syms.is_none() {
        env
    } else {
        xal_t15_env_none(tail(syms), map_put(env, head(syms), sym("none")))
    }
}

/// Split a def tail into `(prefix . rest)`: the `-> R` spec and capability form stay in the prefix.
// local
fn xal_t15_split_tail(tail_2: Val) -> Val {
    let has_ret = if pairp(tail_2) {
        (if al_truthy(&(xal_arrow_sym_p(head(tail_2)))) { pairp(tail(tail_2)) } else { None })
    } else {
        None
    };
    let r1 = (if al_truthy(&(has_ret)) { tail(tail(tail_2)) } else { tail_2 });
    let has_cap = if pairp(r1) {
        (if al_truthy(&(xal_t15c_cap_form_p(head(r1)))) { pairp(tail(r1)) } else { None })
    } else {
        None
    };
    cons(
        xal_append_fast(
            (if al_truthy(&(has_ret)) { vec![head(tail_2), head(tail(tail_2))] } else { None }),
            (if al_truthy(&(has_cap)) { vec![head(r1)] } else { None })
        ),
        (if al_truthy(&(has_cap)) { tail(r1) } else { r1 })
    )
}

/// Declared type of a parameter spec (`x`, `(x T)`, `(x T pred)`), or nil.
// local
fn xal_t15_param_ty(p: Val) -> Val {
    if (pairp(p) && pairp(tail(p))) {
        head(tail(p))
    } else {
        None
    }
}

/// Parameter types of a parameter list (`&rest` kept so callers can refuse variadic signatures).
// local
fn xal_t15_param_tys(ps: Val, acc: Val) -> Val {
    if (!pairp(ps)) {
        reverse(acc)
    } else if al_truthy(&(xal_t15_is(head(ps), "&rest"))) {
        reverse(cons(sym("&rest"), acc))
    } else {
        xal_t15_param_tys(tail(ps), cons(xal_t15_param_ty(head(ps)), acc))
    }
}

/// The list after its first `n` elements.
pub fn xal_t15_dropn(xs: Val, n: i64) -> Val {
    if ((n <= 0) || (!pairp(xs))) {
        xs
    } else {
        xal_t15_dropn(tail(xs), al_wrap((n - 1)))
    }
}

/// First space-led symbol anywhere in a declaration header (names, type parameters, impl targets, assoc names).
// local
fn xal_t15_space_in(stk: Val) -> Val {
    if stk.is_none() {
        None
    } else if pairp(head(stk)) {
        xal_t15_space_in(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))))
    } else if al_truthy(&(xal_t15_space_sym_p(head(stk)))) {
        head(stk)
    } else {
        xal_t15_space_in(tail(stk))
    }
}

/// Declared names may never start with a space (design 4.3): scan every declaration header, trait bodies'
/// associated type names included.
// local
fn xal_t15_space_decls(forms: Val) -> Val {
    if forms.is_none() {
        None
    } else if (!(pairp(head(forms)) && pairp(tail(head(forms))))) {
        xal_t15_space_decls(tail(forms))
    } else {
        let f = head(forms);
        let hit = (if al_truthy(&(member(head(f), vec![sym("struct"), sym("defstruct"), sym("data"), sym("type"), sym("newtype")]))) { xal_t15_space_in(vec![head(tail(f))]) } else { (if al_eq(head(f), sym("trait")) { xal_t15_space_in(vec![head(tail(f)), xal_t15_assoc_names(tail(tail(f)))]) } else { (if al_eq(head(f), sym("impl")) { xal_t15_space_in(vec![head(tail(f)), (if pairp(tail(tail(f))) { nth(2, f) } else { None })]) } else { (if al_truthy(&(xal_t15c_def_head_p(head(f)))) { (if pairp(head(tail(f))) { xal_t15_space_in(vec![tail(head(tail(f)))]) } else { None }) } else { None }) }) }) });
        if hit.is_none() {
            xal_t15_space_decls(tail(forms))
        } else {
            hit
        }
    }
}

/// Associated type names declared in a trait body.
// local
fn xal_t15_assoc_names(ms: Val) -> Val {
    if (!pairp(ms)) {
        None
    } else if (pairp(head(ms)) && al_truthy(&(xal_t15_is(head(head(ms)), ":type"))) && pairp(tail(head(ms)))) {
        cons(head(tail(head(ms))), xal_t15_assoc_names(tail(ms)))
    } else {
        xal_t15_assoc_names(tail(ms))
    }
}

/// Canonical key of a type expression (the reader already case-folds symbols).
// local
fn xal_t15_tkey(ty: Val) -> String {
    format_sexp(ty)
}

/// Trait-pass context: #(traits mmap insts pimpls gens legacy assocs sigs) where `traits` maps a Wave-T15 trait to
/// `#(name tps assocs methods supers)`, `mmap` a method to its trait, `insts` a trait to its instances
/// `#(trait tuple defs bindings origin)`, `pimpls` a trait to its parameterized impls, `gens` a constrained generic
/// to `#(name vars constraints form instances)`, `legacy` a single-parameter trait to its concrete impl type keys,
/// `assocs` an associated type to `(trait . index)` and `sigs` a plain def to `(tvars params ret)`.
// local
fn xal_t15_gt(traits: Val, mmap: Val, insts: Val, pimpls: Val, gens: Val, legacy: Val, assocs: Val, sigs: Val) -> Val {
    vec![traits, mmap, insts, pimpls, gens, legacy, assocs, sigs]
}

/// Header type parameters of a trait form, or nil.
// local
fn xal_t15_trait_tps(f: Val) -> Val {
    if (pairp(tail(f)) && pairp(head(tail(f))) && al_truthy(&(xal_proper_list_p(head(tail(f)))))) {
        tail(head(tail(f)))
    } else {
        None
    }
}

/// True when a trait body declares an associated type.
// local
fn xal_t15_has_assoc_p(ms: Val) -> bool {
    if (!pairp(ms)) {
        None
    } else if (pairp(head(ms)) && al_truthy(&(xal_t15_is(head(head(ms)), ":type")))) {
        true
    } else {
        xal_t15_has_assoc_p(tail(ms))
    }
}

/// A Wave-T15 trait: two or more parameters, or associated types.
pub fn xal_t15_trait_p(f: Val) -> bool {
    if pairp(f) {
        if al_eq(head(f), sym("trait")) {
            if al_truthy(&(xal_proper_list_p(f))) {
                if (xal_proper_list_len(xal_t15_trait_tps(f)) >= 2) {
                    true
                } else {
                    xal_t15_has_assoc_p(tail(tail(f)))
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

/// A generic header with a `:where` tail.
// local
fn xal_t15_where_hdr_p(hdr: Val) -> bool {
    if pairp(hdr) {
        if al_truthy(&(xal_proper_list_p(hdr))) {
            (!((member(sym(":where"), tail(hdr))).is_none()))
        } else {
            None
        }
    } else {
        None
    }
}

/// Program-level presence test for the trait pass.
// local
fn xal_t15_traits_present_p(forms: Val) -> bool {
    if forms.is_none() {
        None
    } else if al_truthy(&(xal_t15_trait_p(head(forms)))) {
        true
    } else if (pairp(head(forms)) &&
        al_truthy(&(xal_t15c_def_head_p(head(head(forms))))) &&
        pairp(tail(head(forms))) &&
        al_truthy(&(xal_t15_where_hdr_p(head(tail(head(forms))))))) {
        true
    } else {
        xal_t15_traits_present_p(tail(forms))
    }
}

/// Shared parameterized-impl rule (design 2.2).
pub fn xal_t15_pimpl_p(f: Val) -> bool {
    if pairp(f) {
        if al_eq(head(f), sym("impl")) {
            if al_truthy(&(xal_proper_list_p(f))) {
                if (xal_proper_list_len(f) >= 3) {
                    {
                        let y = nth(2, f);
                        if pairp(y) {
                            if al_truthy(&(xal_proper_list_p(y))) {
                                (
                                    symbolp(head(y)) &&
                                    (
                                        (!head(y).is_none()) &&
                                        ((!al_truthy(&(xal_t15c_def_head_p(head(y))))) && (!al_truthy(&(xal_t15_kw_p(head(y))))))
                                    )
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
}

/// Validate a distinct, non-keyword, non-space type-variable list.
// local
fn xal_t15_chk_tvars(xs: Val, seen: HashMap<String, bool>, what: String) -> Val {
    if xs.is_none() {
        cons(true, None)
    } else if (!(symbolp(head(xs)) && (!head(xs).is_none()))) {
        cons(None, concat("Type error: malformed type parameter in ", what))
    } else if al_truthy(&(xal_t15_space_sym_p(head(xs)))) {
        xal_t15_space_err(head(xs))
    } else if al_truthy(&(xal_t15_kw_p(head(xs)))) {
        cons(None, concat("Type error: keyword ", head(xs).to_string(), " is not a type parameter"))
    } else if seen.contains_key(head(xs).to_string()) {
        cons(
            None,
            concat("Trait error: ", what, " declares type parameter ", head(xs).to_string(), " twice")
        )
    } else {
        xal_t15_chk_tvars(tail(xs), map_put(seen, head(xs).to_string(), true), what)
    }
}

/// True when a symbol occurs in a type outside every projection argument.
// local
fn xal_t15_mentions_p(ty: Val, v: String, assocs: Val) -> bool {
    if (symbolp(ty) && (!ty.is_none())) {
        (ty.to_string() == v)
    } else if (!pairp(ty)) {
        None
    } else if (symbolp(head(ty)) && assocs.contains_key(head(ty).to_string())) {
        None
    } else {
        xal_t15_mentions_list_p(tail(ty), v, assocs)
    }
}

/// xal-t15-mentions-p over a list of types.
// local
fn xal_t15_mentions_list_p(xs: Val, v: String, assocs: Val) -> bool {
    if (!pairp(xs)) {
        None
    } else if al_truthy(&(xal_t15_mentions_p(head(xs), v, assocs))) {
        true
    } else {
        xal_t15_mentions_list_p(tail(xs), v, assocs)
    }
}

/// Parse a method spec `(m ((x T) ...) -> R ...)` or default `(def m ((x T) ...) -> R body...)` into
/// `#(name params ret tail default)`.
// local
fn xal_t15_parse_method(m: Val) -> Val {
    let is_def = xal_t15c_def_head_p(head(m));
    let nm = (if al_truthy(&(is_def)) { head(tail(m)) } else { head(m) });
    let ps = (if al_truthy(&(is_def)) { nth(2, m) } else { head(tail(m)) });
    let rest = (if al_truthy(&(is_def)) { tail(tail(tail(m))) } else { tail(tail(m)) });
    let rt = if (pairp(rest) && al_truthy(&(xal_arrow_sym_p(head(rest)))) && pairp(tail(rest))) {
        head(tail(rest))
    } else {
        None
    };
    vec![string_downcase(nm.to_string()), ps, rt, rest, (if al_truthy(&(is_def)) { m } else { None })]
}

/// Collect one Wave-T15 trait: parameters, associated types, methods (each mentioning every parameter) and
/// supertrait index maps.
// local
fn xal_t15_add_trait(f: Val, gt: Val) -> Val {
    let nm = string_downcase(head(head(tail(f))).to_string());
    let tps = xal_t15_trait_tps(f);
    xal_let_ok(
        (_n(
            if al_truthy(&(xal_t15_space_sym_p(head(head(tail(f)))))) {
                xal_t15_space_err(head(head(tail(f))))
            } else {
                cons(true, None)
            }
        ))(
            _p(xal_t15_chk_tvars(tps, HashMap::new(), concat("trait ", nm))),
            body(xal_t15_trait_body(tail(tail(f)), HashMap::new(), None, None, None))
        ),
        {
            let assocs = al_at(body, 0);
            let methods = al_at(body, 1);
            let supers = al_at(body, 2);
            xal_let_ok(
                (_m(xal_t15_chk_methods(methods, tps, assocs, nm)))(
                    _s(xal_t15_chk_supers(supers, tps, nm)),
                    _c(
                        {
                            let mc = xal_t15_name_clash(xal_t15_mnames(methods, None), al_at(gt, 1));
                            let ac = xal_t15_name_clash(map_keys(assocs), al_at(gt, 6));
                            if (!mc.is_none()) {
                                cons(
                                    None,
                                    concat("Trait error: method ", mc, " is declared by traits ", (al_at(gt, 1)).get(mc), " and ", nm)
                                )
                            } else if (!ac.is_none()) {
                                cons(
                                    None,
                                    concat("Trait error: associated type ", ac, " is declared by traits ", (al_at(gt, 6)).get(ac), " and ", nm)
                                )
                            } else if (al_at(gt, 0)).contains_key(nm) {
                                cons(None, concat("Trait error: duplicate trait ", nm))
                            } else {
                                cons(true, None)
                            }
                        }
                    )
                ),
                cons(
                    true,
                    xal_t15_gt(map_put(al_at(gt, 0), nm, vec![nm, xal_t15_strs(tps), assocs, methods, supers]), xal_t15_reg_methods(methods, nm, al_at(gt, 1)), al_at(gt, 2), al_at(gt, 3), al_at(gt, 4), al_at(gt, 5), xal_t15_reg_assocs(map_keys(assocs), nm, al_at(gt, 6)), al_at(gt, 7))
                )
            )
        }
    )
}

/// Names of a symbol list as strings.
// local
fn xal_t15_strs(xs: Val) -> Val {
    if (!pairp(xs)) {
        None
    } else {
        cons(head(xs).to_string(), xal_t15_strs(tail(xs)))
    }
}

/// Parse a trait body into `(vec assocs methods supers)` (assocs: name -> bounds).
// local
fn xal_t15_trait_body(ms: Val, assocs: Val, methods: Val, supers: Val, err: Val) -> Val {
    if (!pairp(ms)) {
        cons(true, vec![assocs, reverse(methods), supers])
    } else if al_truthy(&(xal_t15_is(head(ms), ":super"))) {
        if (!pairp(tail(ms))) {
            cons(None, "Trait error: :super needs a supertrait")
        } else {
            xal_t15_trait_body(tail(tail(ms)), assocs, methods, xal_t15_super_list(head(tail(ms))), err)
        }
    } else if (pairp(head(ms)) && al_truthy(&(xal_t15_is(head(head(ms)), ":type")))) {
        let d = head(ms);
        if (!(pairp(tail(d)) && symbolp(head(tail(d))) && (!head(tail(d)).is_none()))) {
            cons(None, "Trait error: malformed associated type")
        } else if al_truthy(&(xal_t15_space_sym_p(head(tail(d))))) {
            xal_t15_space_err(head(tail(d)))
        } else if assocs.contains_key(head(tail(d)).to_string()) {
            cons(None, concat("Trait error: associated type ", head(tail(d)).to_string(), " declared twice"))
        } else {
            xal_t15_trait_body(tail(ms), map_put(assocs, head(tail(d)).to_string(), xal_t15_strs(tail(tail(d)))), methods, supers, err)
        }
    } else if (pairp(head(ms)) && symbolp(head(head(ms))) && al_truthy(&(xal_proper_list_p(head(ms))))) {
        xal_t15_trait_body(tail(ms), assocs, cons(xal_t15_parse_method(head(ms)), methods), supers, err)
    } else {
        cons(None, "Trait error: malformed trait entry")
    }
}

/// Normalize a `:super` spec to a list of `(Super tp ...)` forms.
// local
fn xal_t15_super_list(sv: Val) -> Val {
    if (pairp(sv) && pairp(head(sv))) {
        sv
    } else if pairp(sv) {
        vec![sv]
    } else {
        vec![vec![sv]]
    }
}

/// Every method mentions every trait parameter outside projections and carries a non-reserved name.
// local
fn xal_t15_chk_methods(ms: Val, tps: Val, assocs: Val, tn: String) -> Val {
    if ms.is_none() {
        cons(true, None)
    } else if al_truthy(&(xal_t15c_reserved_p(string_to_symbol(al_at(head(ms), 0))))) {
        cons(None, concat("Trait error: method name ", al_at(head(ms), 0), " is reserved"))
    } else {
        let miss = xal_t15_first_unmentioned(tps, head(ms), assocs);
        if miss.is_none() {
            xal_t15_chk_methods(tail(ms), tps, assocs, tn)
        } else {
            cons(
                None,
                concat("Trait error: method ", al_at(head(ms), 0), " of trait ", tn, " does not mention type parameter ", miss)
            )
        }
    }
}

/// First trait parameter a method's signature never mentions.
// local
fn xal_t15_first_unmentioned(tps: Val, m: Val, assocs: Val) -> Val {
    if tps.is_none() {
        None
    } else if (al_truthy(&(xal_t15_mentions_list_p(xal_t15_param_tys(al_at(m, 1), None), head(tps).to_string(), assocs))) ||
        al_truthy(&(xal_t15_mentions_p(al_at(m, 2), head(tps).to_string(), assocs)))) {
        xal_t15_first_unmentioned(tail(tps), m, assocs)
    } else {
        head(tps).to_string()
    }
}

/// Every supertrait argument is one of the declaring trait's parameters.
// local
fn xal_t15_chk_supers(ss: Val, tps: Val, tn: String) -> Val {
    if ss.is_none() {
        cons(true, None)
    } else if (!(pairp(head(ss)) &&
        symbolp(head(head(ss))) &&
        al_truthy(&(xal_t15_all_in(tail(head(ss)), tps))))) {
        cons(None, concat("Trait error: malformed supertrait of ", tn))
    } else {
        xal_t15_chk_supers(tail(ss), tps, tn)
    }
}

/// True when every element of `xs` is a member of `ys`.
// local
fn xal_t15_all_in(xs: Val, ys: Val) -> bool {
    if xs.is_none() {
        true
    } else if al_truthy(&(member(head(xs), ys))) {
        xal_t15_all_in(tail(xs), ys)
    } else {
        None
    }
}

/// Register a trait's method names.
// local
fn xal_t15_reg_methods(ms: Val, tn: String, mmap: Val) -> Val {
    if ms.is_none() {
        mmap
    } else {
        xal_t15_reg_methods(tail(ms), tn, map_put(mmap, al_at(head(ms), 0), tn))
    }
}

/// First name already registered by another trait (methods and associated types share one namespace per kind).
// local
fn xal_t15_name_clash(names: Val, m: HashMap<String, String>) -> Val {
    if names.is_none() {
        None
    } else if m.contains_key(head(names)) {
        head(names)
    } else {
        xal_t15_name_clash(tail(names), m)
    }
}

/// Method names of a method record list.
// local
fn xal_t15_mnames(ms: Val, acc: Val) -> Val {
    if ms.is_none() {
        reverse(acc)
    } else {
        xal_t15_mnames(tail(ms), cons(al_at(head(ms), 0), acc))
    }
}

/// Register a trait's associated type names.
// local
fn xal_t15_reg_assocs(ks: Val, tn: String, amap: Val) -> Val {
    if ks.is_none() {
        amap
    } else {
        xal_t15_reg_assocs(tail(ks), tn, map_put(amap, head(ks), tn))
    }
}

/// Substitute type variables (a string-keyed map to types) in a type.
pub fn xal_t15_tsubst(ty: Val, bm: Val) -> Val {
    if (symbolp(ty) && (!ty.is_none()) && bm.contains_key(ty.to_string())) {
        bm.get(ty.to_string())
    } else if (!pairp(ty)) {
        ty
    } else if al_eq(head(ty), sym("quote")) {
        ty
    } else {
        cons(xal_t15_tsubst(head(ty), bm), xal_t15_tsubst_list(tail(ty), bm))
    }
}

/// xal-t15-tsubst over a list.
// local
fn xal_t15_tsubst_list(xs: Val, bm: Val) -> Val {
    if (!pairp(xs)) {
        xs
    } else {
        cons(xal_t15_tsubst(head(xs), bm), xal_t15_tsubst_list(tail(xs), bm))
    }
}

/// An imprecise inferred type that binds nothing and contradicts nothing (design 2.6.1).
// local
fn xal_t15_wild_p(aty: Val) -> bool {
    (if aty.is_none() { true } else { al_or(xal_t15_is(aty, "any"), || al_eq(aty, 0)) })
}

/// Checked matcher: match a declared type over `vars` against an inferred type, extending `bm`. Fails on a
/// constructor or arity mismatch or a conflicting binding; projections are skipped (matched after the rest).
pub fn xal_t15_match(pty: Val, aty: Val, vars: Val, bm: Val, assocs: Val) -> Val {
    if al_truthy(&(xal_t15_wild_p(aty))) {
        cons(true, bm)
    } else if (symbolp(pty) && (!pty.is_none()) && al_truthy(&(member(pty.to_string(), vars)))) {
        if (!bm.contains_key(pty.to_string())) {
            cons(true, map_put(bm, pty.to_string(), aty))
        } else if (xal_t15_tkey(bm.get(pty.to_string())) == xal_t15_tkey(aty)) {
            cons(true, bm)
        } else {
            cons(None, bm)
        }
    } else if (pairp(pty) && symbolp(head(pty)) && assocs.contains_key(head(pty).to_string())) {
        cons(true, bm)
    } else if (symbolp(pty) && (!pty.is_none()) && assocs.contains_key(pty.to_string())) {
        cons(true, bm)
    } else if (!pairp(pty)) {
        cons((xal_t15_tkey(pty) == xal_t15_tkey(aty)), bm)
    } else if (symbolp(aty) && al_truthy(&(xal_t15_is(aty, string_downcase(head(pty).to_string()))))) {
        cons(true, bm)
    } else if (!(pairp(aty) &&
        al_truthy(&(xal_proper_list_p(aty))) &&
        al_eq(head(aty), head(pty)) &&
        (xal_proper_list_len(aty) == xal_proper_list_len(pty)))) {
        cons(None, bm)
    } else {
        xal_t15_match_list(tail(pty), tail(aty), vars, bm, assocs)
    }
}

/// xal-t15-match over two equal-length lists.
// local
fn xal_t15_match_list(ps: Val, as_: Val, vars: Val, bm: Val, assocs: Val) -> Val {
    if (!pairp(ps)) {
        cons(true, bm)
    } else {
        let r = xal_t15_match(head(ps), head(as_), vars, bm, assocs);
        if head(r).is_none() {
            r
        } else {
            xal_t15_match_list(tail(ps), tail(as_), vars, tail(r), assocs)
        }
    }
}

/// Most normalization steps one top-level form may spend (design 2.6 step 7).
// local
fn xal_t15_budget() -> Val {
    4096
}

/// Normalize every projection in a concrete type through the instance table; returns `(cons ok ty-or-err)`.
/// Unresolvable projections fail closed; the step budget bounds cyclic bindings.
pub fn xal_t15_norm(ty: Val, gt: Val, fuel: i64) -> Val {
    if (fuel <= 0) {
        cons(None, "Type error: trait resolution exceeded its work budget")
    } else if (!pairp(ty)) {
        cons(true, ty)
    } else if al_eq(head(ty), sym("quote")) {
        cons(true, ty)
    } else {
        let args = xal_t15_norm_list(tail(ty), gt, al_wrap((fuel - 1)), None);
        if head(args).is_none() {
            args
        } else if (symbolp(head(ty)) && (al_at(gt, 6)).contains_key(head(ty).to_string())) {
            let b = xal_t15_proj_binding(head(ty).to_string(), tail(args), gt);
            if head(b).is_none() {
                b
            } else {
                xal_t15_norm(tail(b), gt, al_wrap((fuel - 8)))
            }
        } else {
            cons(true, cons(head(ty), tail(args)))
        }
    }
}

/// xal-t15-norm over a list of types.
// local
fn xal_t15_norm_list(xs: Val, gt: Val, fuel: i64, acc: Val) -> Val {
    if (!pairp(xs)) {
        cons(true, reverse(acc))
    } else {
        let r = xal_t15_norm(head(xs), gt, fuel);
        if head(r).is_none() {
            r
        } else {
            xal_t15_norm_list(tail(xs), gt, fuel, cons(tail(r), acc))
        }
    }
}

/// The binding of associated type `a` at a concrete tuple, through the instance table.
// local
fn xal_t15_proj_binding(a: String, tuple_2: Val, gt: Val) -> Val {
    let tn = (al_at(gt, 6)).get(a);
    let inst = xal_t15_find_inst(tn, tuple_2, gt);
    if inst.is_none() {
        cons(None, concat("Type error: projection (", a, " ", xal_t15_tuple_text(tuple_2), ") has no impl"))
    } else {
        cons(true, al_map_get_or(al_at(inst, 3), a, None))
    }
}

/// Space-separated type keys of a tuple.
// local
fn xal_t15_tuple_text(tuple_2: Val) -> String {
    if tuple_2.is_none() {
        ""
    } else if tail(tuple_2).is_none() {
        xal_t15_tkey(head(tuple_2))
    } else {
        concat(xal_t15_tkey(head(tuple_2)), " ", xal_t15_tuple_text(tail(tuple_2)))
    }
}

/// Instance of trait `tn` at an exact tuple, or nil.
pub fn xal_t15_find_inst(tn: String, tuple_2: Val, gt: Val) -> Val {
    xal_t15_find_inst_loop(al_map_get_or(al_at(gt, 2), tn, None), xal_t15_tkey(tuple_2))
}

/// Loop of xal-t15-find-inst.
// local
fn xal_t15_find_inst_loop(is: Val, k: String) -> Val {
    if is.is_none() {
        None
    } else if (xal_t15_tkey(al_at(head(is), 1)) == k) {
        head(is)
    } else {
        xal_t15_find_inst_loop(tail(is), k)
    }
}

/// Split impl members into `(vec defs bindings)` (method name -> def form, associated type -> bound type).
// local
fn xal_t15_impl_members(ms: Val, defs: Val, binds: Val, tn: String) -> Val {
    if (!pairp(ms)) {
        cons(true, vec![defs, binds])
    } else if (pairp(head(ms)) &&
        al_truthy(&(xal_t15c_def_head_p(head(head(ms))))) &&
        pairp(tail(head(ms))) &&
        symbolp(head(tail(head(ms))))) {
        let mn = string_downcase(head(tail(head(ms))).to_string());
        if defs.contains_key(mn) {
            cons(None, concat("Impl error: method ", mn, " defined twice in an impl of ", tn))
        } else {
            xal_t15_impl_members(tail(ms), map_put(defs, mn, head(ms)), binds, tn)
        }
    } else if (pairp(head(ms)) &&
        al_truthy(&(xal_t15_is(head(head(ms)), ":type"))) &&
        (xal_proper_list_len(head(ms)) == 3) &&
        symbolp(head(tail(head(ms))))) {
        let an = head(tail(head(ms))).to_string();
        if binds.contains_key(an) {
            cons(None, concat("Impl error: associated type ", an, " bound twice in an impl of ", tn))
        } else {
            xal_t15_impl_members(tail(ms), defs, map_put(binds, an, nth(2, head(ms))), tn)
        }
    } else {
        cons(None, concat("Impl error: malformed impl member in an impl of ", tn))
    }
}

/// Every method is defined or defaulted, every defined name is a method, and every associated type is bound once.
// local
fn xal_t15_chk_impl(tr: Val, defs: Val, binds: Val, what: String) -> Val {
    let missing = xal_t15_missing_method(al_at(tr, 3), defs);
    let unknown = xal_t15_unknown_key(map_keys(defs), xal_t15_method_names(al_at(tr, 3), HashMap::new()));
    let unbound = xal_t15_unknown_key(map_keys(al_at(tr, 2)), binds);
    let stray = xal_t15_unknown_key(map_keys(binds), al_at(tr, 2));
    if (!missing.is_none()) {
        cons(
            None,
            concat("Impl error: impl of trait ", al_at(tr, 0), " for ", what, " does not define method ", missing)
        )
    } else if (!unknown.is_none()) {
        cons(None, concat("Impl error: ", unknown, " is not a method of trait ", al_at(tr, 0)))
    } else if (!unbound.is_none()) {
        cons(
            None,
            concat("Impl error: impl of trait ", al_at(tr, 0), " for ", what, " does not bind associated type ", unbound)
        )
    } else if (!stray.is_none()) {
        cons(None, concat("Impl error: ", stray, " is not an associated type of trait ", al_at(tr, 0)))
    } else {
        cons(true, None)
    }
}

/// First method with neither an impl definition nor a default.
// local
fn xal_t15_missing_method(ms: Val, defs: Val) -> Val {
    if ms.is_none() {
        None
    } else if (defs.contains_key(al_at(head(ms), 0)) || (!((al_at(head(ms), 4)).is_none()))) {
        xal_t15_missing_method(tail(ms), defs)
    } else {
        al_at(head(ms), 0)
    }
}

/// Method names as a set.
// local
fn xal_t15_method_names(ms: Val, acc: Val) -> Val {
    if ms.is_none() {
        acc
    } else {
        xal_t15_method_names(tail(ms), map_put(acc, al_at(head(ms), 0), true))
    }
}

/// First key absent from a map.
// local
fn xal_t15_unknown_key(ks: Val, m: Val) -> Val {
    if ks.is_none() {
        None
    } else if m.contains_key(head(ks)) {
        xal_t15_unknown_key(tail(ks), m)
    } else {
        head(ks)
    }
}

/// An impl target: a non-space type name or a symbol-headed type, never a structural record.
// local
fn xal_t15_target_bad(ts: Val) -> Val {
    if (!pairp(ts)) {
        None
    } else if al_truthy(&(xal_t15_space_sym_p(head(ts)))) {
        concat("Type error: type name |", head(ts).to_string(), "| is reserved: names may not start with a space")
    } else if al_truthy(&(xal_t15_rec_form_p(head(ts)))) {
        "Impl error: a structural record type cannot be an impl target; wrap it in a struct"
    } else if (!((symbolp(head(ts)) && (!head(ts).is_none()) && (!al_truthy(&(xal_t15_kw_p(head(ts)))))) ||
        (pairp(head(ts)) && al_truthy(&(xal_proper_list_p(head(ts)))) && symbolp(head(head(ts)))))) {
        "Impl error: malformed impl target"
    } else {
        xal_t15_target_bad(tail(ts))
    }
}

/// Collect one concrete impl of a Wave-T15 trait as an instance.
// local
fn xal_t15_add_cimpl(f: Val, gt: Val) -> Val {
    let tn = string_downcase(head(head(tail(f))).to_string());
    let tr = (al_at(gt, 0)).get(tn);
    let tuple_2 = tail(head(tail(f)));
    if (!(xal_proper_list_len(tuple_2) == xal_proper_list_len(al_at(tr, 1)))) {
        cons(
            None,
            concat("Type error: trait ", tn, " expects ", (xal_proper_list_len(al_at(tr, 1))).to_string(), " type arguments, got ", xal_proper_list_len(tuple_2).to_string())
        )
    } else if (!xal_t15_target_bad(tuple_2).is_none()) {
        cons(None, xal_t15_target_bad(tuple_2))
    } else {
        xal_let_ok(
            (mb(xal_t15_impl_members(tail(tail(f)), HashMap::new(), HashMap::new(), tn)))(_c(xal_t15_chk_impl(tr, al_at(mb, 0), al_at(mb, 1), xal_t15_tuple_text(tuple_2)))),
            cons(
                true,
                xal_t15_gt(al_at(gt, 0), al_at(gt, 1), map_put(al_at(gt, 2), tn, xal_append_fast(
                    al_map_get_or(al_at(gt, 2), tn, None),
                    vec![vec![tn, tuple_2, al_at(mb, 0), al_at(mb, 1), sym("concrete")]]
                )), al_at(gt, 3), al_at(gt, 4), al_at(gt, 5), al_at(gt, 6), al_at(gt, 7))
            )
        )
    }
}

/// Variables of a parameterized impl's declarations, with their single-parameter bounds: `((var bound ...) ...)`.
// local
fn xal_t15_pdecls(ds: Val, acc: Val) -> Val {
    if (!pairp(ds)) {
        reverse(acc)
    } else if pairp(head(ds)) {
        xal_t15_pdecls(tail(ds), cons(xal_t15_strs(head(ds)), acc))
    } else {
        xal_t15_pdecls(tail(ds), cons(vec![head(ds).to_string()], acc))
    }
}

/// Every impl variable occurring in a pattern list, in order (so repeats are visible).
// local
fn xal_t15_pat_vars(ps: Val, vars: Val, acc: Val) -> Val {
    if (!pairp(ps)) {
        acc
    } else if (symbolp(head(ps)) && (!head(ps).is_none()) && al_truthy(&(member(head(ps).to_string(), vars)))) {
        xal_t15_pat_vars(tail(ps), vars, cons(head(ps).to_string(), acc))
    } else if pairp(head(ps)) {
        xal_t15_pat_vars(tail(ps), vars, xal_t15_pat_vars(tail(head(ps)), vars, acc))
    } else {
        xal_t15_pat_vars(tail(ps), vars, acc)
    }
}

/// First repeated element of a list.
// local
fn xal_t15_first_dup(xs: Val, seen: HashMap<String, bool>) -> Val {
    if xs.is_none() {
        None
    } else if seen.contains_key(head(xs)) {
        head(xs)
    } else {
        xal_t15_first_dup(tail(xs), map_put(seen, head(xs), true))
    }
}

/// True when some pattern position is not a bare impl variable.
// local
fn xal_t15_anchored_p(ps: Val, vars: Val) -> bool {
    if (!pairp(ps)) {
        None
    } else if (symbolp(head(ps)) && al_truthy(&(member(head(ps).to_string(), vars)))) {
        xal_t15_anchored_p(tail(ps), vars)
    } else {
        true
    }
}

/// Collect one parameterized impl of a Wave-T15 trait: linear anchored patterns over its declared variables.
// local
fn xal_t15_add_pimpl(f: Val, gt: Val) -> Val {
    let head_2 = nth(2, f);
    let tn = string_downcase(head(head_2).to_string());
    let tr = (al_at(gt, 0)).get(tn);
    let decls = xal_t15_pdecls(head(tail(f)), None);
    let vars = xal_t15_map_car(decls);
    let pats = tail(head_2);
    xal_let_ok(
        (_v(xal_t15_chk_tvars(xal_t15_syms(vars), HashMap::new(), concat("an impl of ", tn))))(mb(xal_t15_impl_members(xal_t15_dropn(f, 3), HashMap::new(), HashMap::new(), tn))),
        (if (!(xal_proper_list_len(pats) == xal_proper_list_len(al_at(tr, 1)))) { cons(
            None,
            concat("Type error: trait ", tn, " expects ", (xal_proper_list_len(al_at(tr, 1))).to_string(), " type arguments, got ", xal_proper_list_len(pats).to_string())
        ) } else { (if (!xal_t15_target_bad(pats).is_none()) { cons(None, xal_t15_target_bad(pats)) } else { (if (!((xal_t15_first_dup(xal_t15_pat_vars(pats, vars, None), HashMap::new())).is_none())) { cons(
            None,
            concat("Impl error: impl variable ", xal_t15_first_dup(xal_t15_pat_vars(pats, vars, None), HashMap::new()), " occurs twice in the target of trait ", tn)
        ) } else { (if (!(al_truthy(&(xal_t15_anchored_p(pats, vars))))) { cons(None, concat("Impl error: impl of ", tn, " must anchor at least one position")) } else { xal_let_ok(
            (_c(xal_t15_chk_impl(tr, al_at(mb, 0), al_at(mb, 1), xal_t15_tuple_text(pats))))(),
            cons(
                true,
                xal_t15_gt(al_at(gt, 0), al_at(gt, 1), al_at(gt, 2), map_put(al_at(gt, 3), tn, cons(vec![tn, decls, pats, al_at(mb, 0), al_at(mb, 1)], al_map_get_or(al_at(gt, 3), tn, None))), al_at(gt, 4), al_at(gt, 5), al_at(gt, 6), al_at(gt, 7))
            )
        ) }) }) }) })
    )
}

/// First elements of a list of lists.
// local
fn xal_t15_map_car(xs: Val) -> Val {
    if (!pairp(xs)) {
        None
    } else {
        cons(head(head(xs)), xal_t15_map_car(tail(xs)))
    }
}

/// Strings as symbols.
// local
fn xal_t15_syms(xs: Val) -> Val {
    if (!pairp(xs)) {
        None
    } else {
        cons(string_to_symbol(head(xs)), xal_t15_syms(tail(xs)))
    }
}

/// Instantiate a parameterized impl at a concrete tuple when its patterns match and its variable bounds hold.
// local
fn xal_t15_pimpl_try(pi: Val, tuple_2: Val, gt: Val) -> Val {
    let vars = xal_t15_map_car(al_at(pi, 1));
    let m = xal_t15_match_list(al_at(pi, 2), tuple_2, vars, HashMap::new(), HashMap::new());
    if (head(m).is_none() ||
        (!(al_truthy(&(xal_t15_all_bound(vars, tail(m)))))) ||
        (!(al_truthy(&(xal_t15_bounds_ok(al_at(pi, 1), tail(m), gt)))))) {
        None
    } else {
        vec![
            al_at(pi, 0),
            tuple_2,
            xal_t15_subst_defs(map_keys(al_at(pi, 3)), al_at(pi, 3), tail(m), HashMap::new()),
            xal_t15_subst_binds(map_keys(al_at(pi, 4)), al_at(pi, 4), tail(m), HashMap::new()),
            sym("param")
        ]
    }
}

/// True when every variable is bound.
// local
fn xal_t15_all_bound(vars: Val, bm: Val) -> bool {
    if vars.is_none() {
        true
    } else if bm.contains_key(head(vars)) {
        xal_t15_all_bound(tail(vars), bm)
    } else {
        None
    }
}

/// Single-parameter bounds of impl variables, checked against legacy impls and Wave-T15 instances.
// local
fn xal_t15_bounds_ok(decls: Val, bm: Val, gt: Val) -> bool {
    if decls.is_none() {
        true
    } else if al_truthy(&(xal_t15_has_all(tail(head(decls)), bm.get(head(head(decls))), gt))) {
        xal_t15_bounds_ok(tail(decls), bm, gt)
    } else {
        None
    }
}

/// True when a type implements every listed single-parameter trait.
// local
fn xal_t15_has_all(trs: Val, ty: Val, gt: Val) -> bool {
    if trs.is_none() {
        true
    } else if al_truthy(&(xal_t15_has_impl1(head(trs), ty, gt))) {
        xal_t15_has_all(tail(trs), ty, gt)
    } else {
        None
    }
}

/// True when a type implements a single-parameter trait: a legacy concrete impl or a Wave-T15 instance. A legacy
/// parameterized impl never counts here (its element bounds are not re-checked), so such a bound fails closed.
pub fn xal_t15_has_impl1(tn: String, ty: Val, gt: Val) -> bool {
    (
        (!((member(xal_t15_tkey(ty), al_map_get_or(al_at(gt, 5), tn, None))).is_none())) ||
        (!((xal_t15_find_inst(tn, vec![ty], gt)).is_none()))
    )
}

/// Substitute impl variables in the parameter and return annotations of every member def.
// local
fn xal_t15_subst_defs(ks: Val, defs: Val, bm: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        xal_t15_subst_defs(tail(ks), defs, bm, map_put(acc, head(ks), xal_t15_subst_def(defs.get(head(ks)), bm)))
    }
}

/// Substitute impl variables in the bound types of associated types.
// local
fn xal_t15_subst_binds(ks: Val, binds: Val, bm: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        xal_t15_subst_binds(tail(ks), binds, bm, map_put(acc, head(ks), xal_t15_tsubst(binds.get(head(ks)), bm)))
    }
}

/// Substitute type variables in a def's annotations (value symbols of the same spelling are untouched).
pub fn xal_t15_subst_def(d: Val, bm: Val) -> Val {
    xal_t15_map_annots(d, (|ty| {
        xal_t15_tsubst(ty, bm)
    }))
}

/// Apply a type function to every annotation of a def: parameter types, the return type, typed let binders and
/// lambda parameters and returns in the body.
pub fn xal_t15_map_annots(d: Val, fn_: Val) -> Val {
    let sp = xal_t15_split_tail(tail(tail(tail(d))));
    xal_append_fast(
        vec![head(d), head(tail(d)), xal_t15_ma_params(nth(2, d), fn_)],
        xal_append_fast(xal_t15_ma_prefix(head(sp), fn_), xal_t15_ma_body_list(tail(sp), fn_))
    )
}

/// Map the `-> R` part of a def prefix.
// local
fn xal_t15_ma_prefix(pre: Val, fn_: Val) -> Val {
    if (pairp(pre) && al_truthy(&(xal_arrow_sym_p(head(pre)))) && pairp(tail(pre))) {
        cons(head(pre), cons(fn_(head(tail(pre))), tail(tail(pre))))
    } else {
        pre
    }
}

/// Map the types of a parameter list.
// local
fn xal_t15_ma_params(ps: Val, fn_: Val) -> Val {
    if (!pairp(ps)) {
        ps
    } else if (pairp(head(ps)) && pairp(tail(head(ps)))) {
        cons(
            cons(head(head(ps)), cons(fn_(head(tail(head(ps)))), tail(tail(head(ps))))),
            xal_t15_ma_params(tail(ps), fn_)
        )
    } else {
        cons(head(ps), xal_t15_ma_params(tail(ps), fn_))
    }
}

/// Map the annotations of a list of body forms.
// local
fn xal_t15_ma_body_list(xs: Val, fn_: Val) -> Val {
    if (!pairp(xs)) {
        xs
    } else {
        cons(xal_t15_ma_body(head(xs), fn_), xal_t15_ma_body_list(tail(xs), fn_))
    }
}

/// Map the annotations of one body form.
// local
fn xal_t15_ma_body(e: Val, fn_: Val) -> Val {
    if (!(pairp(e) && al_truthy(&(xal_proper_list_p(e))))) {
        e
    } else if al_eq(head(e), sym("quote")) {
        e
    } else if (al_truthy(&(member(head(e), vec![sym("let"), sym("let*")]))) &&
        pairp(tail(e)) &&
        al_truthy(&(xal_proper_list_p(head(tail(e)))))) {
        cons(
            head(e),
            cons(xal_t15_ma_binders(head(tail(e)), fn_), xal_t15_ma_body_list(tail(tail(e)), fn_))
        )
    } else if (al_eq(head(e), sym("lambda")) &&
        pairp(tail(e)) &&
        al_truthy(&(xal_proper_list_p(head(tail(e)))))) {
        cons(
            sym("lambda"),
            cons(
                xal_t15_ma_params(head(tail(e)), fn_),
                if (pairp(tail(tail(e))) && al_truthy(&(xal_arrow_sym_p(nth(2, e)))) && pairp(tail(tail(tail(e))))) {
                    cons(nth(2, e), cons(fn_(nth(3, e)), xal_t15_ma_body_list(tail(tail(tail(tail(e)))), fn_)))
                } else {
                    xal_t15_ma_body_list(tail(tail(e)), fn_)
                }
            )
        )
    } else {
        cons(head(e), xal_t15_ma_body_list(tail(e), fn_))
    }
}

/// Map typed let binders.
// local
fn xal_t15_ma_binders(bs: Val, fn_: Val) -> Val {
    if (!pairp(bs)) {
        bs
    } else if (pairp(head(bs)) && pairp(head(head(bs))) && pairp(tail(head(head(bs))))) {
        cons(
            cons(
                vec![head(head(head(bs))), fn_(head(tail(head(head(bs)))))],
                xal_t15_ma_body_list(tail(head(bs)), fn_)
            ),
            xal_t15_ma_binders(tail(bs), fn_)
        )
    } else {
        cons(xal_t15_ma_body_list(head(bs), fn_), xal_t15_ma_binders(tail(bs), fn_))
    }
}

/// Two impl target positions unify (a bare impl variable unifies with anything).
// local
fn xal_t15_unify_pos(p: Val, q: Val, vp: Val, vq: Val) -> bool {
    if (symbolp(p) && (!p.is_none()) && al_truthy(&(member(p.to_string(), vp)))) {
        true
    } else if (symbolp(q) && (!q.is_none()) && al_truthy(&(member(q.to_string(), vq)))) {
        true
    } else if (pairp(p) &&
        pairp(q) &&
        al_eq(head(p), head(q)) &&
        (xal_proper_list_len(p) == xal_proper_list_len(q))) {
        xal_t15_unify_list(tail(p), tail(q), vp, vq)
    } else {
        (xal_t15_tkey(p) == xal_t15_tkey(q))
    }
}

/// xal-t15-unify-pos over two equal-length position lists.
// local
fn xal_t15_unify_list(ps: Val, qs: Val, vp: Val, vq: Val) -> bool {
    if (!pairp(ps)) {
        true
    } else if al_truthy(&(xal_t15_unify_pos(head(ps), head(qs), vp, vq))) {
        xal_t15_unify_list(tail(ps), tail(qs), vp, vq)
    } else {
        None
    }
}

/// Coherence (design 2.5): no two impls of one trait may have unifying target tuples.
// local
fn xal_t15_chk_overlap(tns: Val, gt: Val) -> Val {
    if tns.is_none() {
        cons(true, None)
    } else {
        let tn = head(tns);
        let pats = xal_append_fast(
            xal_t15_inst_pats(al_map_get_or(al_at(gt, 2), tn, None), None),
            xal_t15_pimpl_pats(al_map_get_or(al_at(gt, 3), tn, None), None)
        );
        let bad = xal_t15_first_overlap(pats);
        if bad.is_none() {
            xal_t15_chk_overlap(tail(tns), gt)
        } else {
            cons(None, concat("Impl error: overlapping impls of trait ", tn, " for ", bad))
        }
    }
}

/// Concrete impl targets as `(tuple . vars)` (instances made from parameterized impls are covered by their pattern).
// local
fn xal_t15_inst_pats(is: Val, acc: Val) -> Val {
    if is.is_none() {
        acc
    } else if al_eq(al_at(head(is), 4), sym("concrete")) {
        xal_t15_inst_pats(tail(is), cons(cons(al_at(head(is), 1), None), acc))
    } else {
        xal_t15_inst_pats(tail(is), acc)
    }
}

/// Parameterized impl targets as `(patterns . vars)`.
// local
fn xal_t15_pimpl_pats(ps: Val, acc: Val) -> Val {
    if ps.is_none() {
        acc
    } else {
        xal_t15_pimpl_pats(tail(ps), cons(cons(al_at(head(ps), 2), xal_t15_map_car(al_at(head(ps), 1))), acc))
    }
}

/// First overlapping pair, described as `<t1> and <t2>`.
// local
fn xal_t15_first_overlap(pats: Val) -> Val {
    if pats.is_none() {
        None
    } else {
        let hit = xal_t15_overlap_with(head(pats), tail(pats));
        if hit.is_none() {
            xal_t15_first_overlap(tail(pats))
        } else {
            hit
        }
    }
}

/// Overlap of one target with any later one.
// local
fn xal_t15_overlap_with(p: Val, qs: Val) -> Val {
    if qs.is_none() {
        None
    } else if al_truthy(&(xal_t15_unify_list(head(p), head(head(qs)), tail(p), tail(head(qs))))) {
        concat("(", xal_t15_tuple_text(head(p)), ") and (", xal_t15_tuple_text(head(head(qs))), ")")
    } else {
        xal_t15_overlap_with(p, tail(qs))
    }
}

/// A bound associated type must be a modelled type: no function types, no uniqueness and no unresolved projection.
// local
fn xal_t15_modelled_ty_p(ty: Val) -> bool {
    if symbolp(ty) {
        (!(al_truthy(&(xal_sym_bang_p(ty))) || al_truthy(&(xal_t15_is(ty, "fn")))))
    } else if (!(pairp(ty) && al_truthy(&(xal_proper_list_p(ty))) && symbolp(head(ty)))) {
        None
    } else if (al_truthy(&(xal_t15_is(head(ty), "fn"))) ||
        al_truthy(&(xal_sym_bang_p(head(ty)))) ||
        al_eq(head(ty), sym("quote"))) {
        None
    } else {
        xal_t15_modelled_list_p(tail(ty))
    }
}

/// xal-t15-modelled-ty-p over type arguments.
// local
fn xal_t15_modelled_list_p(xs: Val) -> bool {
    if (!pairp(xs)) {
        true
    } else if al_truthy(&(xal_t15_modelled_ty_p(head(xs)))) {
        xal_t15_modelled_list_p(tail(xs))
    } else {
        None
    }
}

/// Per-instance checks: supertrait obligations (through their index maps) and associated type bindings (normalized,
/// modelled and meeting their declared bounds).
// local
fn xal_t15_chk_insts(is: Val, gt: Val) -> Val {
    if is.is_none() {
        cons(true, None)
    } else {
        let inst = head(is);
        let tr = (al_at(gt, 0)).get(al_at(inst, 0));
        xal_let_ok(
            (_s(xal_t15_chk_inst_supers(al_at(tr, 4), tr, inst, gt)))(_b(xal_t15_chk_inst_binds(map_keys(al_at(tr, 2)), tr, inst, gt))),
            xal_t15_chk_insts(tail(is), gt)
        )
    }
}

/// Supertrait obligations of one instance.
// local
fn xal_t15_chk_inst_supers(ss: Val, tr: Val, inst: Val, gt: Val) -> Val {
    if ss.is_none() {
        cons(true, None)
    } else {
        let sup = string_downcase(head(head(ss)).to_string());
        let bm = xal_t15_zip_map(al_at(tr, 1), al_at(inst, 1), HashMap::new());
        let tup = xal_t15_tsubst_list(tail(head(ss)), bm);
        let ok = if (al_at(gt, 0)).contains_key(sup) {
            (!((xal_t15_find_inst(sup, tup, gt)).is_none()))
        } else {
            (if (xal_proper_list_len(tup) == 1) { xal_t15_has_impl1(sup, head(tup), gt) } else { None })
        };
        if al_truthy(&(ok)) {
            xal_t15_chk_inst_supers(tail(ss), tr, inst, gt)
        } else {
            cons(
                None,
                concat("Type error: types (", xal_t15_tuple_text(tup), ") do not implement trait ", sup, " required by the impl of ", al_at(tr, 0), " for (", xal_t15_tuple_text(al_at(inst, 1)), ")")
            )
        }
    }
}

/// Map from names to values, pairwise.
pub fn xal_t15_zip_map(ks: Val, vs: Val, acc: Val) -> Val {
    if ((!pairp(ks)) || (!pairp(vs))) {
        acc
    } else {
        xal_t15_zip_map(tail(ks), tail(vs), map_put(acc, head(ks), head(vs)))
    }
}

/// Associated type bindings of one instance.
// local
fn xal_t15_chk_inst_binds(as_: Val, tr: Val, inst: Val, gt: Val) -> Val {
    if as_.is_none() {
        cons(true, None)
    } else {
        let a = head(as_);
        let n = xal_t15_norm(al_map_get_or(al_at(inst, 3), a, None), gt, xal_t15_budget());
        if head(n).is_none() {
            n
        } else if (!al_truthy(&(xal_t15_modelled_ty_p(tail(n))))) {
            cons(
                None,
                concat("Unmodelled associated type binding: ", a, " = ", xal_t15_tkey(tail(n)), " in the impl of ", al_at(tr, 0), " for (", xal_t15_tuple_text(al_at(inst, 1)), ")")
            )
        } else if (!(al_truthy(&(xal_t15_has_all((al_at(tr, 2)).get(a), tail(n), gt))))) {
            cons(
                None,
                concat("Type error: associated type ", a, " = ", xal_t15_tkey(tail(n)), " does not meet its bounds")
            )
        } else {
            xal_t15_chk_inst_binds(tail(as_), tr, inst, gt)
        }
    }
}

/// Split a generic header tail at `:where` into `(cons pre post)`; `post` is `'none` without `:where`.
// local
fn xal_t15_split_where(xs: Val, acc: Val) -> Val {
    if (!pairp(xs)) {
        cons(reverse(acc), sym("none"))
    } else if al_eq(head(xs), sym(":where")) {
        cons(reverse(acc), tail(xs))
    } else {
        xal_t15_split_where(tail(xs), cons(head(xs), acc))
    }
}

/// Variables and shorthand constraints of a header's pre-`:where` part: `(cons vars constraints)`.
// local
fn xal_t15_pre_vars(ps: Val, vars: Val, cs: Val) -> Val {
    if (!pairp(ps)) {
        cons(reverse(vars), reverse(cs))
    } else if (pairp(head(ps)) && symbolp(head(head(ps)))) {
        xal_t15_pre_vars(tail(ps), cons(head(head(ps)).to_string(), vars), xal_t15_shorthand(tail(head(ps)), head(head(ps)), cs))
    } else if (symbolp(head(ps)) &&
        (!head(ps).is_none()) &&
        (!al_truthy(&(xal_sym_bang_p(head(ps))))) &&
        (!numberp(head(ps)))) {
        xal_t15_pre_vars(tail(ps), cons(head(ps).to_string(), vars), cs)
    } else {
        xal_t15_pre_vars(tail(ps), vars, cs)
    }
}

/// `(a Ord Eq)` means `(Ord a) (Eq a)`.
// local
fn xal_t15_shorthand(trs: Val, v: Val, cs: Val) -> Val {
    if (!pairp(trs)) {
        cs
    } else {
        xal_t15_shorthand(tail(trs), v, cons(vec![head(trs), v], cs))
    }
}

/// True when a header (shorthand or `:where`) involves a Wave-T15 trait, so the generic is monomorphized here.
// local
fn xal_t15_gen_p(hdr: Val, gt: Val) -> bool {
    if pairp(hdr) {
        if al_truthy(&(xal_proper_list_p(hdr))) {
            {
                let sw = xal_t15_split_where(tail(hdr), None);
                if (!(al_eq(tail(sw), sym("none")))) {
                    true
                } else {
                    xal_t15_cs_t15_p(tail(xal_t15_pre_vars(head(sw), None, None)), gt)
                }
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// True when some constraint names a Wave-T15 trait.
// local
fn xal_t15_cs_t15_p(cs: Val, gt: Val) -> bool {
    if (!pairp(cs)) {
        None
    } else if (pairp(head(cs)) &&
        symbolp(head(head(cs))) &&
        (al_at(gt, 0)).contains_key(string_downcase(head(head(cs)).to_string()))) {
        true
    } else {
        xal_t15_cs_t15_p(tail(cs), gt)
    }
}

/// True when every constraint is a single-parameter legacy trait over a header variable (left to Wave-T9C).
// local
fn xal_t15_legacy_only_p(cs: Val, vars: Val, gt: Val) -> bool {
    if (!pairp(cs)) {
        true
    } else if (pairp(head(cs)) &&
        (xal_proper_list_len(head(cs)) == 2) &&
        symbolp(head(head(cs))) &&
        (!(al_eq(head(head(cs)), sym("=")))) &&
        (!((al_at(gt, 0)).contains_key(string_downcase(head(head(cs)).to_string())))) &&
        symbolp(head(tail(head(cs)))) &&
        al_truthy(&(member(head(tail(head(cs))).to_string(), vars)))) {
        xal_t15_legacy_only_p(tail(cs), vars, gt)
    } else {
        None
    }
}

/// Rewrite a legacy-only `:where` header into the Wave-T9C shorthand `(f (a Ord Eq) ...)`.
// local
fn xal_t15_to_shorthand(hdr: Val, cs: Val) -> Val {
    cons(head(hdr), xal_t15_shorthand_params(head(xal_t15_split_where(tail(hdr), None)), cs))
}

/// Attach every constraint on a variable to its header entry.
// local
fn xal_t15_shorthand_params(ps: Val, cs: Val) -> Val {
    if (!pairp(ps)) {
        None
    } else {
        let p = head(ps);
        let v = (if pairp(p) { head(p) } else { p });
        let old = (if pairp(p) { tail(p) } else { None });
        let more = xal_t15_traits_on(v, cs);
        cons(
            (if (old.is_none() && more.is_none()) { p } else { cons(v, xal_append_fast(old, more)) }),
            xal_t15_shorthand_params(tail(ps), cs)
        )
    }
}

/// Trait names constraining one variable.
// local
fn xal_t15_traits_on(v: Val, cs: Val) -> Val {
    if (!pairp(cs)) {
        None
    } else if (pairp(head(cs)) && al_eq(head(tail(head(cs))), v)) {
        cons(head(head(cs)), xal_t15_traits_on(v, tail(cs)))
    } else {
        xal_t15_traits_on(v, tail(cs))
    }
}

/// Validate every constraint: known trait at its arity, or an equality over a projection; an empty `:where` and
/// malformed entries are rejected.
// local
fn xal_t15_chk_cs(cs: Val, gt: Val, g: String) -> Val {
    if cs.is_none() {
        cons(true, None)
    } else if (!(pairp(head(cs)) && al_truthy(&(xal_proper_list_p(head(cs)))) && symbolp(head(head(cs))))) {
        cons(None, concat("Type error: malformed constraint in ", g))
    } else if al_eq(head(head(cs)), sym("=")) {
        if ((xal_proper_list_len(head(cs)) == 3) &&
            pairp(head(tail(head(cs)))) &&
            symbolp(head(head(tail(head(cs))))) &&
            (al_at(gt, 6)).contains_key(head(head(tail(head(cs)))).to_string())) {
            xal_t15_chk_cs(tail(cs), gt, g)
        } else {
            cons(None, concat("Type error: malformed equality constraint in ", g))
        }
    } else if (al_at(gt, 0)).contains_key(string_downcase(head(head(cs)).to_string())) {
        let n = xal_proper_list_len(al_at((al_at(gt, 0)).get(string_downcase(head(head(cs)).to_string())), 1));
        if (n == xal_proper_list_len(tail(head(cs)))) {
            xal_t15_chk_cs(tail(cs), gt, g)
        } else {
            cons(
                None,
                concat("Type error: trait ", string_downcase(head(head(cs)).to_string()), " expects ", n.to_string(), " type arguments, got ", xal_proper_list_len(tail(head(cs))).to_string())
            )
        }
    } else if (xal_proper_list_len(head(cs)) == 2) {
        xal_t15_chk_cs(tail(cs), gt, g)
    } else {
        cons(None, concat("Type error: constraint ", format_sexp(head(cs)), " names no known trait"))
    }
}

/// First header variable that occurs in no parameter type and no return type outside projections (design A10).
// local
fn xal_t15_undetermined(vars: Val, ptys: Val, rt: Val, assocs: Val) -> Val {
    if vars.is_none() {
        None
    } else if (al_truthy(&(xal_t15_mentions_list_p(ptys, head(vars), assocs))) ||
        al_truthy(&(xal_t15_mentions_p(rt, head(vars), assocs)))) {
        xal_t15_undetermined(tail(vars), ptys, rt, assocs)
    } else {
        head(vars)
    }
}

/// Projections in a list of types: `((assoc . args) ...)`.
// local
fn xal_t15_projs(stk: Val, assocs: Val, acc: Val) -> Val {
    if stk.is_none() {
        acc
    } else if (!pairp(head(stk))) {
        xal_t15_projs(tail(stk), assocs, acc)
    } else if (symbolp(head(head(stk))) && assocs.contains_key(head(head(stk)).to_string())) {
        xal_t15_projs(tail(stk), assocs, cons(head(stk), acc))
    } else {
        xal_t15_projs(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), assocs, acc)
    }
}

/// Every projection in a signature is entailed by a constraint naming its trait (design 3.4).
// local
fn xal_t15_chk_entail(prs: Val, cs: Val, gt: Val) -> Val {
    if prs.is_none() {
        cons(true, None)
    } else if al_truthy(&(xal_t15_entailed_p((al_at(gt, 6)).get(head(head(prs)).to_string()), tail(head(prs)), cs))) {
        xal_t15_chk_entail(tail(prs), cs, gt)
    } else {
        cons(
            None,
            concat("Type error: projection ", format_sexp(head(prs)), " requires a (", (al_at(gt, 6)).get(head(head(prs)).to_string()), " ", xal_t15_tuple_text(tail(head(prs))), ") constraint")
        )
    }
}

/// True when some constraint is exactly `(Trait args...)`.
// local
fn xal_t15_entailed_p(tn: String, args: Val, cs: Val) -> bool {
    if cs.is_none() {
        None
    } else if (pairp(head(cs)) &&
        symbolp(head(head(cs))) &&
        (string_downcase(head(head(cs)).to_string()) == tn) &&
        (xal_t15_tkey(tail(head(cs))) == xal_t15_tkey(args))) {
        true
    } else {
        xal_t15_entailed_p(tn, args, tail(cs))
    }
}

/// Most instances one generic may have (closed-world enumeration cap, as Wave-T9C).
// local
fn xal_t15_inst_cap() -> Val {
    64
}

/// Closed-world solutions of a constraint list: bindings of header variables under which every Wave-T15
/// constraint has an instance, every legacy bound holds and every equality constraint normalizes equal.
// local
fn xal_t15_solve(cs: Val, vars: Val, sols: Val, gt: Val) -> Val {
    if sols.is_none() {
        None
    } else if cs.is_none() {
        sols
    } else if (xal_proper_list_len(sols) > xal_t15_inst_cap()) {
        sols
    } else {
        xal_t15_solve(tail(cs), vars, xal_t15_solve_one(head(cs), vars, sols, gt, None), gt)
    }
}

/// Extend or filter every solution by one constraint.
// local
fn xal_t15_solve_one(c: Val, vars: Val, sols: Val, gt: Val, acc: Val) -> Val {
    if sols.is_none() {
        acc
    } else {
        xal_t15_solve_one(c, vars, tail(sols), gt, xal_append_fast(xal_t15_extend(c, vars, head(sols), gt), acc))
    }
}

/// All extensions of one solution by one constraint.
// local
fn xal_t15_extend(c: Val, vars: Val, s: Val, gt: Val) -> Val {
    let tn = string_downcase(head(c).to_string());
    if al_eq(head(c), sym("=")) {
        if al_truthy(&(xal_t15_eq_holds(head(tail(c)), nth(2, c), s, gt))) {
            vec![s]
        } else {
            None
        }
    } else if (al_at(gt, 0)).contains_key(tn) {
        xal_t15_ext_insts(tail(c), vars, s, al_map_get_or(al_at(gt, 2), tn, None), None)
    } else if (symbolp(head(tail(c))) && s.contains_key(head(tail(c)).to_string())) {
        if al_truthy(&(xal_t15_has_impl1(tn, s.get(head(tail(c)).to_string()), gt))) {
            vec![s]
        } else {
            None
        }
    } else if symbolp(head(tail(c))) {
        xal_t15_ext_legacy(head(tail(c)).to_string(), s, al_map_get_or(al_at(gt, 5), tn, None), None)
    } else {
        None
    }
}

/// Extensions of a solution through every instance of a Wave-T15 trait.
// local
fn xal_t15_ext_insts(args: Val, vars: Val, s: Val, is: Val, acc: Val) -> Val {
    if is.is_none() {
        acc
    } else {
        let m = xal_t15_match_list(args, al_at(head(is), 1), vars, s, HashMap::new());
        xal_t15_ext_insts(args, vars, s, tail(is), (if al_truthy(&(head(m))) { cons(tail(m), acc) } else { acc }))
    }
}

/// Extensions of a solution through every concrete legacy impl type of a single-parameter trait.
// local
fn xal_t15_ext_legacy(v: String, s: Val, keys: Val, acc: Val) -> Val {
    if keys.is_none() {
        acc
    } else if al_truthy(&(string_eq_at(head(keys), 0, "ctor:"))) {
        xal_t15_ext_legacy(v, s, tail(keys), acc)
    } else {
        let pr = try_parse_lisp(head(keys));
        xal_t15_ext_legacy(v, s, tail(keys), (if al_eq(al_at(pr, 0), sym("ok")) { cons(map_put(s, v, al_at(pr, 1)), acc) } else { acc }))
    }
}

/// An equality constraint holds under a solution when both sides normalize to one type.
// local
fn xal_t15_eq_holds(lhs: Val, rhs: Val, s: Val, gt: Val) -> bool {
    let a = xal_t15_norm(xal_t15_tsubst(lhs, s), gt, xal_t15_budget());
    let b = xal_t15_norm(xal_t15_tsubst(rhs, s), gt, xal_t15_budget());
    if al_truthy(&(head(a))) {
        (if al_truthy(&(head(b))) { (xal_t15_tkey(tail(a)) == xal_t15_tkey(tail(b))) } else { None })
    } else {
        None
    }
}

/// Variables a constraint list mentions (they must all be bound by every solution).
// local
fn xal_t15_cs_vars(cs: Val, vars: Val, acc: Val) -> Val {
    if cs.is_none() {
        acc
    } else {
        xal_t15_cs_vars(tail(cs), vars, xal_t15_vars_in(vec![head(cs)], vars, acc))
    }
}

/// Header variables occurring in a form list.
// local
fn xal_t15_vars_in(stk: Val, vars: Val, acc: Val) -> Val {
    if stk.is_none() {
        acc
    } else if pairp(head(stk)) {
        xal_t15_vars_in(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), vars, acc)
    } else if (symbolp(head(stk)) &&
        (!head(stk).is_none()) &&
        al_truthy(&(member(head(stk).to_string(), vars))) &&
        (!(al_truthy(&(member(head(stk).to_string(), acc)))))) {
        xal_t15_vars_in(tail(stk), vars, cons(head(stk).to_string(), acc))
    } else {
        xal_t15_vars_in(tail(stk), vars, acc)
    }
}

/// Parse and solve one constrained generic: `(vec name vars cvars constraints form sols)`, failing on a header
/// variable no call could determine, an unentailed projection, or zero instances (design 6.1: every requested
/// target must check at least one instance).
// local
fn xal_t15_parse_gen(f: Val, gt: Val) -> Val {
    let hdr = head(tail(f));
    let g = string_downcase(head(hdr).to_string());
    let sw = xal_t15_split_where(tail(hdr), None);
    let pv = xal_t15_pre_vars(head(sw), None, None);
    let vars = head(pv);
    let cs = xal_append_fast(tail(pv), (if al_eq(tail(sw), sym("none")) { None } else { tail(sw) }));
    let sp = xal_t15_split_tail(tail(tail(tail(f))));
    let rt = if (pairp(head(sp)) && al_truthy(&(xal_arrow_sym_p(head(head(sp)))))) {
        head(tail(head(sp)))
    } else {
        None
    };
    let ptys = xal_t15_param_tys(nth(2, f), None);
    xal_let_ok(
        (_v(xal_t15_chk_tvars(xal_t15_syms(vars), HashMap::new(), concat("generic ", g))))(
            _e(
                if ((!(al_eq(tail(sw), sym("none")))) && tail(sw).is_none()) {
                    cons(None, "Type error: :where needs at least one constraint")
                } else {
                    cons(true, None)
                }
            ),
            _c(xal_t15_chk_cs(cs, gt, g)),
            _d(
                {
                    let u = xal_t15_undetermined(vars, ptys, rt, al_at(gt, 6));
                    if u.is_none() {
                        cons(true, None)
                    } else {
                        cons(
                            None,
                            concat("Type error: type parameter ", u, " of ", g, " is not determined by its parameters or result", " (it appears only in :where or inside projections)")
                        )
                    }
                }
            ),
            _n(xal_t15_chk_entail(xal_t15_projs(cons(rt, ptys), al_at(gt, 6), None), cs, gt))
        ),
        {
            let cvars = xal_t15_cs_vars(cs, vars, None);
            let sols = xal_t15_full_sols(xal_t15_solve(cs, vars, vec![HashMap::new()], gt), cvars, None);
            if (xal_proper_list_len(sols) > xal_t15_inst_cap()) {
                cons(None, concat("Too many monomorphic instances of constrained generic ", g, " (limit 64)"))
            } else if sols.is_none() {
                cons(
                    None,
                    concat("Verification target ", g, " has zero checked instances: no impl satisfies its constraints")
                )
            } else {
                cons(true, vec![g, vars, cvars, cs, f, sols])
            }
        }
    )
}

/// Keep the solutions binding every constrained variable, de-duplicated by their binding key.
// local
fn xal_t15_full_sols(sols: Val, cvars: Val, acc: Val) -> Val {
    if sols.is_none() {
        reverse(acc)
    } else if (!(al_truthy(&(xal_t15_all_bound(cvars, head(sols)))))) {
        xal_t15_full_sols(tail(sols), cvars, acc)
    } else if al_truthy(&(xal_t15_sol_member(xal_t15_sol_key(head(sols), cvars), acc, cvars))) {
        xal_t15_full_sols(tail(sols), cvars, acc)
    } else {
        xal_t15_full_sols(tail(sols), cvars, cons(head(sols), acc))
    }
}

/// Binding key of a solution over the constrained variables.
// local
fn xal_t15_sol_key(s: Val, cvars: Val) -> String {
    xal_t15_tkey(xal_t15_sol_tuple(s, cvars))
}

/// Bound types of the constrained variables, in order.
// local
fn xal_t15_sol_tuple(s: Val, cvars: Val) -> Val {
    if cvars.is_none() {
        None
    } else {
        cons(s.get(head(cvars)), xal_t15_sol_tuple(s, tail(cvars)))
    }
}

/// True when a solution with this key is already present.
// local
fn xal_t15_sol_member(k: String, sols: Val, cvars: Val) -> bool {
    if sols.is_none() {
        None
    } else if (xal_t15_sol_key(head(sols), cvars) == k) {
        true
    } else {
        xal_t15_sol_member(k, tail(sols), cvars)
    }
}

/// Lowered name of a method at an instance (design 2.7 naming contract; components are z-encoded type keys).
pub fn xal_t15_impl_name(tn: String, tuple_2: Val, m: String) -> Val {
    string_to_symbol(concat("__xt15_impl_", xal_t15c_zenc(tn), "_", xal_t15_comps(tuple_2), "_", xal_t15c_zenc(m)))
}

/// Tuple components joined by `__`.
// local
fn xal_t15_comps(tuple_2: Val) -> String {
    if tail(tuple_2).is_none() {
        xal_t15c_zenc(xal_t15_tkey(head(tuple_2)))
    } else {
        concat(xal_t15c_zenc(xal_t15_tkey(head(tuple_2))), "__", xal_t15_comps(tail(tuple_2)))
    }
}

/// Name of a generic's instance at a solution tuple.
pub fn xal_t15_gen_inst_name(g: String, tuple_2: Val) -> Val {
    string_to_symbol(concat(g, "__xt15_", (if tuple_2.is_none() { "unit" } else { xal_t15_comps(tuple_2) })))
}

/// Walker results: `(vec t expr type nil)`, or `(vec nil msg nil need)` where `need` names a missing instance
/// `(trait . tuple)` a parameterized impl may still supply.
// local
fn xal_t15_wok(e: Val, ty: Val) -> Val {
    vec![true, e, ty, None]
}

/// Failure result of the trait walker.
// local
fn xal_t15_wbad(msg: String, need: Val) -> Val {
    vec![None, msg, None, need]
}

/// Substitution of a trait's parameters by a tuple plus each bare associated type name by its projection.
// local
fn xal_t15_trait_bm(tr: Val, tuple_2: Val) -> Val {
    xal_t15_assoc_bm(map_keys(al_at(tr, 2)), tuple_2, xal_t15_zip_map(al_at(tr, 1), tuple_2, HashMap::new()))
}

/// Add `a -> (a t1 ... tn)` for every associated type name.
// local
fn xal_t15_assoc_bm(as_: Val, tuple_2: Val, bm: Val) -> Val {
    if as_.is_none() {
        bm
    } else {
        xal_t15_assoc_bm(tail(as_), tuple_2, map_put(bm, head(as_), cons(string_to_symbol(head(as_)), tuple_2)))
    }
}

/// Normalized type or nil (resolution failures read as unknown, which only weakens inference).
// local
fn xal_t15_norm_or_nil(ty: Val, gt: Val) -> Val {
    let r = xal_t15_norm(ty, gt, xal_t15_budget());
    if al_truthy(&(head(r))) {
        tail(r)
    } else {
        None
    }
}

/// Resolve a trait method call from its argument types and the expected type (design 2.6): checked matching, the
/// expected result type, projection arguments checked last, no unique-impl fallback.
// local
fn xal_t15_res_method(tr: Val, mrec: Val, atys: Val, want: Val, gt: Val) -> Val {
    let tps = al_at(tr, 1);
    let ptys = xal_t15_param_tys(al_at(mrec, 1), None);
    let m1 = xal_t15_match_list(ptys, atys, tps, HashMap::new(), al_at(gt, 6));
    let m2 = if (al_truthy(&(head(m1))) && (!want.is_none()) && (!((al_at(mrec, 2)).is_none()))) {
        xal_t15_match(al_at(mrec, 2), want, tps, tail(m1), al_at(gt, 6))
    } else {
        m1
    };
    if head(m1).is_none() {
        xal_t15_wbad(concat("Type error: arguments of trait method ", al_at(mrec, 0), " do not match its declared types"), None)
    } else if head(m2).is_none() {
        xal_t15_wbad(concat("Type error: result of trait method ", al_at(mrec, 0), " does not match the expected type"), None)
    } else if (!(al_truthy(&(xal_t15_all_bound(tps, tail(m2)))))) {
        xal_t15_wbad(concat("Type error: cannot determine type parameter ", xal_t15_first_unbound(tps, tail(m2)), " of trait ", al_at(tr, 0), " at call to ", al_at(mrec, 0), "; annotate the expected result type"), None)
    } else {
        let tuple_2 = xal_t15_sol_tuple(tail(m2), tps);
        let inst = xal_t15_find_inst(al_at(tr, 0), tuple_2, gt);
        let bm = xal_t15_trait_bm(tr, tuple_2);
        if inst.is_none() {
            xal_t15_wbad(concat("Type error: types (", xal_t15_tuple_text(tuple_2), ") do not implement trait ", al_at(tr, 0)), cons(al_at(tr, 0), tuple_2))
        } else if (!(al_truthy(&(xal_t15_proj_args_ok(ptys, atys, bm, gt))))) {
            xal_t15_wbad(concat("Type error: an argument of trait method ", al_at(mrec, 0), " does not match its associated type"), None)
        } else {
            xal_t15_wok(xal_t15_impl_name(al_at(tr, 0), tuple_2, al_at(mrec, 0)), xal_t15_norm_or_nil(xal_t15_tsubst(al_at(mrec, 2), bm), gt))
        }
    }
}

/// First unbound variable.
// local
fn xal_t15_first_unbound(vars: Val, bm: Val) -> Val {
    if vars.is_none() {
        "?"
    } else if bm.contains_key(head(vars)) {
        xal_t15_first_unbound(tail(vars), bm)
    } else {
        head(vars)
    }
}

/// Projection-typed parameters, normalized under the resolved tuple, agree with the argument types that are known.
// local
fn xal_t15_proj_args_ok(ptys: Val, atys: Val, bm: Val, gt: Val) -> bool {
    if (!pairp(ptys)) {
        true
    } else if (al_truthy(&(xal_t15_wild_p(head(atys)))) ||
        (xal_t15_projs(vec![head(ptys)], al_at(gt, 6), None)).is_none() ||
        (symbolp(head(ptys)) && (!((al_at(gt, 6)).contains_key(head(ptys).to_string()))))) {
        xal_t15_proj_args_ok(tail(ptys), tail(atys), bm, gt)
    } else {
        let n = xal_t15_norm_or_nil(xal_t15_tsubst(head(ptys), bm), gt);
        if (!n.is_none()) {
            if (xal_t15_tkey(n) == xal_t15_tkey(head(atys))) {
                xal_t15_proj_args_ok(tail(ptys), tail(atys), bm, gt)
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Resolve a call to a constrained generic to one of its instances.
// local
fn xal_t15_res_gen(gr: Val, atys: Val, want: Val, gt: Val) -> Val {
    let f = al_at(gr, 4);
    let ptys = xal_t15_param_tys(nth(2, f), None);
    let sp = xal_t15_split_tail(tail(tail(tail(f))));
    let rt = if (pairp(head(sp)) && al_truthy(&(xal_arrow_sym_p(head(head(sp)))))) {
        head(tail(head(sp)))
    } else {
        None
    };
    let m1 = xal_t15_match_list(ptys, atys, al_at(gr, 1), HashMap::new(), al_at(gt, 6));
    let m2 = if (al_truthy(&(head(m1))) && (!want.is_none()) && (!rt.is_none())) {
        xal_t15_match(rt, want, al_at(gr, 1), tail(m1), al_at(gt, 6))
    } else {
        m1
    };
    if (!(al_truthy(&(head(m1))) && al_truthy(&(head(m2))))) {
        xal_t15_wbad(concat("Type error: arguments of ", al_at(gr, 0), " do not match its declared types"), None)
    } else if (!(al_truthy(&(xal_t15_all_bound(al_at(gr, 2), tail(m2)))))) {
        xal_t15_wbad(concat("Type error: cannot determine type parameter ", xal_t15_first_unbound(al_at(gr, 2), tail(m2)), " of ", al_at(gr, 0), " at this call; annotate the expected result type"), None)
    } else {
        let tuple_2 = xal_t15_sol_tuple(tail(m2), al_at(gr, 2));
        let sol = xal_t15_find_sol(al_at(gr, 5), xal_t15_tkey(tuple_2), al_at(gr, 2));
        if sol.is_none() {
            xal_t15_wbad(xal_t15_gen_miss(gr, tail(m2), gt), None)
        } else {
            xal_t15_wok(xal_t15_gen_inst_name(al_at(gr, 0), tuple_2), xal_t15_norm_or_nil(xal_t15_tsubst(rt, tail(m2)), gt))
        }
    }
}

/// Solution with a given binding key.
// local
fn xal_t15_find_sol(sols: Val, k: String, cvars: Val) -> Val {
    if sols.is_none() {
        None
    } else if (xal_t15_sol_key(head(sols), cvars) == k) {
        head(sols)
    } else {
        xal_t15_find_sol(tail(sols), k, cvars)
    }
}

/// Diagnostic for a call whose binding is not an instance: the failing equality constraint when there is one.
// local
fn xal_t15_gen_miss(gr: Val, bm: Val, gt: Val) -> String {
    let eqc = xal_t15_failing_eq(al_at(gr, 3), bm, gt);
    if eqc.is_none() {
        concat("Type error: types (", xal_t15_tuple_text(xal_t15_sol_tuple(bm, al_at(gr, 2))), ") do not satisfy the constraints of ", al_at(gr, 0))
    } else {
        concat("Type error: ", format_sexp(xal_t15_tsubst(head(tail(eqc)), bm)), " is ", {
            let n = xal_t15_norm_or_nil(xal_t15_tsubst(head(tail(eqc)), bm), gt);
            if n.is_none() {
                "unresolved"
            } else {
                xal_t15_tkey(n)
            }
        }, ", but ", al_at(gr, 0), " requires ", xal_t15_tkey(nth(2, eqc)))
    }
}

/// First equality constraint that fails under a binding.
// local
fn xal_t15_failing_eq(cs: Val, bm: Val, gt: Val) -> Val {
    if cs.is_none() {
        None
    } else if (al_eq(head(head(cs)), sym("=")) &&
        (!(al_truthy(&(xal_t15_eq_holds(head(tail(head(cs))), nth(2, head(cs)), bm, gt)))))) {
        head(cs)
    } else {
        xal_t15_failing_eq(tail(cs), bm, gt)
    }
}

/// Type of a builtin call from the verifier's own operator tables (nil when unknown).
// local
fn xal_t15_builtin_ty(hd: Val, atys: Val) -> Val {
    let s = string_downcase(hd.to_string());
    if al_truthy(&(xal_t15c_bool_op_p(s))) {
        sym("bool")
    } else if al_truthy(&(xal_t15c_int_op_p(s))) {
        sym("i64")
    } else if al_truthy(&(xal_t15c_str_op_p(s))) {
        sym("str")
    } else if (al_truthy(&(xal_t15c_ring_op_p(s))) &&
        pairp(atys) &&
        al_truthy(&(xal_t15_all_ty(atys, sym("i64"))))) {
        sym("i64")
    } else if ((s == "car") && pairp(atys)) {
        xal_t15c_car_ty(head(atys))
    } else if ((s == "cdr") && pairp(atys)) {
        xal_t15c_cdr_ty(head(atys))
    } else if ((s == "cons") &&
        (xal_proper_list_len(atys) == 2) &&
        (!head(atys).is_none()) &&
        (!head(tail(atys)).is_none())) {
        if (pairp(head(tail(atys))) &&
            al_eq(head(head(tail(atys))), sym("list")) &&
            (xal_t15_tkey(head(tail(head(tail(atys))))) == xal_t15_tkey(head(atys)))) {
            head(tail(atys))
        } else {
            vec![sym("pair"), head(atys), head(tail(atys))]
        }
    } else if ((s == "list") &&
        pairp(atys) &&
        (!head(atys).is_none()) &&
        al_truthy(&(xal_t15_all_ty(atys, head(atys))))) {
        vec![sym("list"), head(atys)]
    } else {
        None
    }
}

/// True when every type of a list has the key of `ty`.
// local
fn xal_t15_all_ty(tys: Val, ty: Val) -> bool {
    if tys.is_none() {
        true
    } else if ((!head(tys).is_none()) && (xal_t15_tkey(head(tys)) == xal_t15_tkey(ty))) {
        xal_t15_all_ty(tail(tys), ty)
    } else {
        None
    }
}

/// Rewrite arguments with per-argument expected types, returning `(vec ok exprs types need)`.
// local
fn xal_t15_tw_args(xs: Val, wants: Val, env: Val, gt: Val, acc: Val, tacc: Val) -> Val {
    if (!pairp(xs)) {
        vec![true, reverse(acc), reverse(tacc), None]
    } else {
        let r = xal_t15_tw(head(xs), env, (if pairp(wants) { head(wants) } else { None }), gt);
        if (al_at(r, 0)).is_none() {
            r
        } else {
            xal_t15_tw_args(tail(xs), (if pairp(wants) { tail(wants) } else { None }), env, gt, cons(al_at(r, 1), acc), cons(al_at(r, 2), tacc))
        }
    }
}

/// Expected types for a call's arguments: the declared parameter types that mention no type variable.
// local
fn xal_t15_closed_wants(ptys: Val, vars: Val, assocs: Val) -> Val {
    if (!pairp(ptys)) {
        None
    } else if (head(ptys).is_none() ||
        (!((xal_t15_vars_in(vec![head(ptys)], vars, None)).is_none())) ||
        (!((xal_t15_projs(vec![head(ptys)], assocs, None)).is_none()))) {
        cons(None, xal_t15_closed_wants(tail(ptys), vars, assocs))
    } else {
        cons(head(ptys), xal_t15_closed_wants(tail(ptys), vars, assocs))
    }
}

/// Rewrite one expression: resolve every Wave-T15 trait method and constrained generic call (from argument types
/// and the expected type `want`) into its monomorphic instance, threading local types through binders.
pub fn xal_t15_tw(e: Val, env: Val, want: Val, gt: Val) -> Val {
    if numberp(e) {
        xal_t15_wok(e, (if al_truthy(&(xal_t15c_bigint_p(e))) { sym("int") } else { sym("i64") }))
    } else if stringp(e) {
        xal_t15_wok(e, sym("str"))
    } else if al_eq(e, true) {
        xal_t15_wok(e, sym("bool"))
    } else if symbolp(e) {
        xal_t15_wok(e, if ((!e.is_none()) && env.contains_key(e) && (!(al_eq(env.get(e), sym("none"))))) {
            env.get(e)
        } else {
            None
        })
    } else if (!(pairp(e) && al_truthy(&(xal_proper_list_p(e))))) {
        xal_t15_wok(e, None)
    } else if al_eq(head(e), sym("quote")) {
        xal_t15_wok(e, (if (pairp(tail(e)) && symbolp(head(tail(e)))) { sym("sym") } else { None }))
    } else if (!symbolp(head(e))) {
        let r = xal_t15_tw_args(e, None, env, gt, None, None);
        if (al_at(r, 0)).is_none() {
            r
        } else {
            xal_t15_wok(al_at(r, 1), None)
        }
    } else if env.contains_key(head(e)) {
        xal_t15_tw_plain(e, env, gt)
    } else if al_truthy(&(member(head(e), vec![sym("let"), sym("let*"), sym("par-let")]))) {
        xal_t15_tw_let(e, env, want, gt)
    } else if al_truthy(&(member(head(e), vec![sym("bind"), sym("mv-let"), sym("match"), sym("case")]))) {
        xal_t15_tw_scoped(e, env, gt)
    } else if al_eq(head(e), sym("lambda")) {
        xal_t15_tw_lambda(e, env, gt)
    } else if al_truthy(&(member(head(e), vec![sym("if"), sym("progn"), sym("when"), sym("unless")]))) {
        xal_t15_tw_ctl(e, env, want, gt)
    } else if al_eq(head(e), sym("cond")) {
        xal_t15_tw_cond(e, env, want, gt)
    } else {
        xal_t15_tw_call(e, env, want, gt)
    }
}

/// `bind` / `mv-let` / `match` / `case` for the trait walker: the producer or scrutinee keeps the outer scope,
/// binder and pattern names shadow in the bodies, `case` datums and patterns are kept verbatim; the type is unknown.
// local
fn xal_t15_tw_scoped(e: Val, env: Val, gt: Val) -> Val {
    if (!(pairp(tail(e)) && pairp(tail(tail(e))))) {
        xal_t15_tw_plain(e, env, gt)
    } else {
        let bind_p = member(head(e), vec![sym("bind"), sym("mv-let")]);
        let pr = xal_t15_tw((if al_truthy(&(bind_p)) { nth(2, e) } else { head(tail(e)) }), env, None, gt);
        if (al_at(pr, 0)).is_none() {
            pr
        } else if al_truthy(&(bind_p)) {
            let r = xal_t15_tw_tails(tail(tail(tail(e))), xal_t15_env_none(xal_t15_pat_syms(head(tail(e)), None), env), None, gt, None, None);
            if (al_at(r, 0)).is_none() {
                r
            } else {
                xal_t15_wok(cons(head(e), cons(head(tail(e)), cons(al_at(pr, 1), al_at(r, 1)))), None)
            }
        } else {
            let r = xal_t15_tw_arms(tail(tail(e)), env, al_eq(head(e), sym("match")), gt, None);
            if (al_at(r, 0)).is_none() {
                r
            } else {
                xal_t15_wok(cons(head(e), cons(al_at(pr, 1), al_at(r, 1))), None)
            }
        }
    }
}

/// Clauses of `match` / `case` for the trait walker.
// local
fn xal_t15_tw_arms(cls: Val, env: Val, pat: bool, gt: Val, acc: Val) -> Val {
    if (!pairp(cls)) {
        vec![true, reverse(acc), None, None]
    } else {
        let cl = head(cls);
        if (!(pairp(cl) && al_truthy(&(xal_proper_list_p(cl))))) {
            vec![None, "Trait error: malformed match or case clause"]
        } else {
            let r = xal_t15_tw_tails(tail(cl), (if al_truthy(&(pat)) { xal_t15_env_none(xal_t15_pat_syms(head(cl), None), env) } else { env }), None, gt, None, None);
            if (al_at(r, 0)).is_none() {
                r
            } else {
                xal_t15_tw_arms(tail(cls), env, pat, gt, cons(cons(head(cl), al_at(r, 1)), acc))
            }
        }
    }
}

/// A call with no Wave-T15 meaning: rewrite its arguments; its type comes from the builtin tables.
// local
fn xal_t15_tw_plain(e: Val, env: Val, gt: Val) -> Val {
    let r = xal_t15_tw_args(tail(e), None, env, gt, None, None);
    if (al_at(r, 0)).is_none() {
        r
    } else {
        xal_t15_wok(cons(head(e), al_at(r, 1)), (if env.contains_key(head(e)) { None } else { xal_t15_builtin_ty(head(e), al_at(r, 2)) }))
    }
}

/// Calls: Wave-T15 trait methods, constrained generics, known plain defs, everything else.
// local
fn xal_t15_tw_call(e: Val, env: Val, want: Val, gt: Val) -> Val {
    let h = string_downcase(head(e).to_string());
    if (al_at(gt, 1)).contains_key(h) {
        let tr = (al_at(gt, 0)).get((al_at(gt, 1)).get(h));
        let mrec = xal_t15_find_mrec(al_at(tr, 3), h);
        let r = xal_t15_tw_args(tail(e), xal_t15_closed_wants(xal_t15_param_tys(al_at(mrec, 1), None), al_at(tr, 1), al_at(gt, 6)), env, gt, None, None);
        if (al_at(r, 0)).is_none() {
            r
        } else {
            let rr = xal_t15_res_method(tr, mrec, al_at(r, 2), want, gt);
            if (al_at(rr, 0)).is_none() {
                rr
            } else {
                xal_t15_wok(cons(al_at(rr, 1), al_at(r, 1)), al_at(rr, 2))
            }
        }
    } else if (al_at(gt, 4)).contains_key(h) {
        let gr = (al_at(gt, 4)).get(h);
        let r = xal_t15_tw_args(tail(e), xal_t15_closed_wants(xal_t15_param_tys(nth(2, al_at(gr, 4)), None), al_at(gr, 1), al_at(gt, 6)), env, gt, None, None);
        if (al_at(r, 0)).is_none() {
            r
        } else {
            let rr = xal_t15_res_gen(gr, al_at(r, 2), want, gt);
            if (al_at(rr, 0)).is_none() {
                rr
            } else {
                xal_t15_wok(cons(al_at(rr, 1), al_at(r, 1)), al_at(rr, 2))
            }
        }
    } else if (al_at(gt, 7)).contains_key(h) {
        let sig = (al_at(gt, 7)).get(h);
        let r = xal_t15_tw_args(tail(e), xal_t15_closed_wants(head(tail(sig)), head(sig), al_at(gt, 6)), env, gt, None, None);
        if (al_at(r, 0)).is_none() {
            r
        } else {
            xal_t15_wok(cons(head(e), al_at(r, 1)), if ((!((nth(2, sig)).is_none())) &&
                    (xal_t15_vars_in(vec![nth(2, sig)], head(sig), None)).is_none()) {
                nth(2, sig)
            } else {
                None
            })
        }
    } else {
        xal_t15_tw_plain(e, env, gt)
    }
}

/// Method record by name.
// local
fn xal_t15_find_mrec(ms: Val, h: String) -> Val {
    if ms.is_none() {
        None
    } else if (al_at(head(ms), 0) == h) {
        head(ms)
    } else {
        xal_t15_find_mrec(tail(ms), h)
    }
}

/// let / let*: typed binders give their initializer an expected type; untyped binders take the inferred one.
// local
fn xal_t15_tw_let(e: Val, env: Val, want: Val, gt: Val) -> Val {
    if (!(pairp(tail(e)) && al_truthy(&(xal_proper_list_p(head(tail(e))))))) {
        xal_t15_tw_plain(e, env, gt)
    } else {
        let br = xal_t15_tw_binds(head(tail(e)), env, al_eq(head(e), sym("let*")), env, gt, None);
        if (al_at(br, 0)).is_none() {
            br
        } else {
            let r = xal_t15_tw_tails(tail(tail(e)), al_at(br, 2), want, gt, None, None);
            if (al_at(r, 0)).is_none() {
                r
            } else {
                xal_t15_wok(cons(head(e), cons(al_at(br, 1), al_at(r, 1))), al_at(r, 2))
            }
        }
    }
}

/// Rewrite bindings; returns `(vec ok binds env need)`.
// local
fn xal_t15_tw_binds(bs: Val, env: Val, seq: bool, outer: Val, gt: Val, acc: Val) -> Val {
    if (!pairp(bs)) {
        vec![true, reverse(acc), env, None]
    } else {
        let b = head(bs);
        if (!(pairp(b) && pairp(tail(b)) && tail(tail(b)).is_none())) {
            xal_t15_tw_binds(tail(bs), env, seq, outer, gt, cons(b, acc))
        } else {
            let typed = pairp(head(b));
            let nm = (if al_truthy(&(typed)) { head(head(b)) } else { head(b) });
            let ty = (if al_truthy(&(typed)) { head(tail(head(b))) } else { None });
            let r = xal_t15_tw(head(tail(b)), (if al_truthy(&(seq)) { env } else { outer }), ty, gt);
            if (al_at(r, 0)).is_none() {
                r
            } else {
                xal_t15_tw_binds(tail(bs), if symbolp(nm) {
                    map_put(env, nm, (if al_truthy(&(typed)) { ty } else { (if (al_at(r, 2)).is_none() { sym("none") } else { al_at(r, 2) }) }))
                } else {
                    env
                }, seq, outer, gt, cons(vec![head(b), al_at(r, 1)], acc))
            }
        }
    }
}

/// Body forms; the last (or every branch of an `if`) is a tail that inherits the expected type.
// local
fn xal_t15_tw_tails(xs: Val, env: Val, want: Val, gt: Val, acc: Val, ty: Val) -> Val {
    if (!pairp(xs)) {
        vec![true, reverse(acc), ty, None]
    } else {
        let r = xal_t15_tw(head(xs), env, (if tail(xs).is_none() { want } else { None }), gt);
        if (al_at(r, 0)).is_none() {
            r
        } else {
            xal_t15_tw_tails(tail(xs), env, want, gt, cons(al_at(r, 1), acc), al_at(r, 2))
        }
    }
}

/// if / progn / when / unless.
// local
fn xal_t15_tw_ctl(e: Val, env: Val, want: Val, gt: Val) -> Val {
    if al_eq(head(e), sym("progn")) {
        let r = xal_t15_tw_tails(tail(e), env, want, gt, None, None);
        if (al_at(r, 0)).is_none() {
            r
        } else {
            xal_t15_wok(cons(sym("progn"), al_at(r, 1)), al_at(r, 2))
        }
    } else if (!pairp(tail(e))) {
        xal_t15_wok(e, None)
    } else {
        let c = xal_t15_tw(head(tail(e)), env, None, gt);
        if (al_at(c, 0)).is_none() {
            c
        } else {
            let r = xal_t15_tw_branches(tail(tail(e)), env, want, gt, None, None, al_eq(head(e), sym("if")));
            if (al_at(r, 0)).is_none() {
                r
            } else {
                xal_t15_wok(cons(head(e), cons(al_at(c, 1), al_at(r, 1))), al_at(r, 2))
            }
        }
    }
}

/// Branches of an `if` (each a tail; agreeing types survive) or the body of `when` / `unless`.
// local
fn xal_t15_tw_branches(xs: Val, env: Val, want: Val, gt: Val, acc: Val, tys: Val, all: bool) -> Val {
    if (!pairp(xs)) {
        vec![
            true,
            reverse(acc),
            (if (al_truthy(&(all)) && pairp(tys) && al_truthy(&(xal_t15_all_ty(tys, head(tys))))) { head(tys) } else { (if al_truthy(&(all)) { None } else { (if pairp(tys) { head(tys) } else { None }) }) }),
            None
        ]
    } else {
        let r = xal_t15_tw(head(xs), env, (if (al_truthy(&(all)) || tail(xs).is_none()) { want } else { None }), gt);
        if (al_at(r, 0)).is_none() {
            r
        } else {
            xal_t15_tw_branches(tail(xs), env, want, gt, cons(al_at(r, 1), acc), cons(al_at(r, 2), tys), all)
        }
    }
}

/// cond.
// local
fn xal_t15_tw_cond(e: Val, env: Val, want: Val, gt: Val) -> Val {
    let r = xal_t15_tw_cls(tail(e), env, want, gt, None);
    if (al_at(r, 0)).is_none() {
        r
    } else {
        xal_t15_wok(cons(sym("cond"), al_at(r, 1)), None)
    }
}

/// Loop of xal-t15-tw-cond.
// local
fn xal_t15_tw_cls(cls: Val, env: Val, want: Val, gt: Val, acc: Val) -> Val {
    if (!pairp(cls)) {
        vec![true, reverse(acc), None, None]
    } else {
        let cl = head(cls);
        if (!(pairp(cl) && al_truthy(&(xal_proper_list_p(cl))))) {
            xal_t15_tw_cls(tail(cls), env, want, gt, cons(cl, acc))
        } else {
            let r = xal_t15_tw_args(cl, cons(None, xal_t15_last_want(tail(cl), want)), env, gt, None, None);
            if (al_at(r, 0)).is_none() {
                r
            } else {
                xal_t15_tw_cls(tail(cls), env, want, gt, cons(al_at(r, 1), acc))
            }
        }
    }
}

/// Expected types for a clause body: only its last form inherits.
// local
fn xal_t15_last_want(xs: Val, want: Val) -> Val {
    if (!pairp(xs)) {
        None
    } else if tail(xs).is_none() {
        vec![want]
    } else {
        cons(None, xal_t15_last_want(tail(xs), want))
    }
}

/// Bind typed parameters to their types and shadow untyped ones.
// local
fn xal_t15_param_env(ps: Val, env: Val) -> Val {
    if (!pairp(ps)) {
        env
    } else if (symbolp(head(ps)) && (!head(ps).is_none())) {
        xal_t15_param_env(tail(ps), map_put(env, head(ps), sym("none")))
    } else if (pairp(head(ps)) && symbolp(head(head(ps))) && pairp(tail(head(ps)))) {
        xal_t15_param_env(tail(ps), map_put(env, head(head(ps)), head(tail(head(ps)))))
    } else {
        xal_t15_param_env(tail(ps), env)
    }
}

/// lambda.
// local
fn xal_t15_tw_lambda(e: Val, env: Val, gt: Val) -> Val {
    if (!(pairp(tail(e)) && al_truthy(&(xal_proper_list_p(head(tail(e))))))) {
        xal_t15_tw_plain(e, env, gt)
    } else {
        let has_ret = if pairp(tail(tail(e))) {
            (if al_truthy(&(xal_arrow_sym_p(nth(2, e)))) { pairp(tail(tail(tail(e)))) } else { None })
        } else {
            None
        };
        let head_2 = if al_truthy(&(has_ret)) {
            vec![sym("lambda"), head(tail(e)), nth(2, e), nth(3, e)]
        } else {
            vec![sym("lambda"), head(tail(e))]
        };
        let body = (if al_truthy(&(has_ret)) { tail(tail(tail(tail(e)))) } else { tail(tail(e)) });
        let r = xal_t15_tw_tails(body, xal_t15_param_env(head(tail(e)), env), (if al_truthy(&(has_ret)) { nth(3, e) } else { None }), gt, None, None);
        if (al_at(r, 0)).is_none() {
            r
        } else {
            xal_t15_wok(xal_append_fast(head_2, al_at(r, 1)), None)
        }
    }
}

/// Rewrite one def's contracts and body under its parameter types, the return type being the body's expectation.
pub fn xal_t15_tw_def(d: Val, gt: Val) -> Val {
    if (!(al_truthy(&(xal_proper_list_p(d))) &&
        (xal_proper_list_len(d) >= 4) &&
        al_truthy(&(xal_proper_list_p(nth(2, d)))))) {
        xal_t15_wok(d, None)
    } else {
        let sp = xal_t15_split_tail(tail(tail(tail(d))));
        let rt = if (pairp(head(sp)) && al_truthy(&(xal_arrow_sym_p(head(head(sp)))))) {
            head(tail(head(sp)))
        } else {
            None
        };
        let env = xal_t15_param_env(nth(2, d), HashMap::new());
        let r = xal_t15_tw_tails(tail(sp), env, rt, gt, None, None);
        if (al_at(r, 0)).is_none() {
            r
        } else {
            xal_t15_wok(xal_append_fast(vec![head(d), head(tail(d)), nth(2, d)], xal_append_fast(head(sp), al_at(r, 1))), None)
        }
    }
}

/// Normalize every annotation of a def; an unresolvable projection becomes a marker the caller rejects.
// local
fn xal_t15_norm_def(d: Val, gt: Val) -> Val {
    xal_t15_map_annots(d, (|ty| {
        let r = xal_t15_norm(ty, gt, xal_t15_budget());
        if al_truthy(&(head(r))) {
            tail(r)
        } else {
            sym("__xal_unresolved")
        }
    }))
}

/// Finish an emitted def: normalize, reject unresolved projections, rewrite its calls.
// local
fn xal_t15_finish_def(d: Val, gt: Val) -> Val {
    let nd = xal_t15_norm_def(d, gt);
    if (!((xal_t15_find_sym(vec![nd], "__xal_unresolved")).is_none())) {
        xal_t15_wbad(concat("Unmodelled associated type binding: unresolved projection in ", format_sexp(head(tail(d)))), None)
    } else {
        xal_t15_tw_def(nd, gt)
    }
}

/// Emit every method of one instance as a monomorphic def.
// local
fn xal_t15_emit_inst(inst: Val, gt: Val, acc: Val) -> Val {
    let tr = (al_at(gt, 0)).get(al_at(inst, 0));
    xal_t15_emit_methods(al_at(tr, 3), tr, inst, gt, acc)
}

/// Loop of xal-t15-emit-inst over the trait's methods (impl definitions first, then defaults).
// local
fn xal_t15_emit_methods(ms: Val, tr: Val, inst: Val, gt: Val, acc: Val) -> Val {
    if ms.is_none() {
        vec![true, acc, None, None]
    } else {
        let m = head(ms);
        let own = al_map_get_or(al_at(inst, 2), al_at(m, 0), None);
        let bm = xal_t15_bind_assocs(map_keys(al_at(tr, 2)), inst, if own.is_none() {
            xal_t15_zip_map(al_at(tr, 1), al_at(inst, 1), HashMap::new())
        } else {
            HashMap::new()
        });
        let d = xal_t15_subst_def((if own.is_none() { al_at(m, 4) } else { own }), bm);
        let r = xal_t15_finish_def(cons(head(d), cons(xal_t15_impl_name(al_at(tr, 0), al_at(inst, 1), al_at(m, 0)), tail(tail(d)))), gt);
        if (al_at(r, 0)).is_none() {
            r
        } else {
            xal_t15_emit_methods(tail(ms), tr, inst, gt, cons(al_at(r, 1), acc))
        }
    }
}

/// Map each bare associated type name to the instance's binding.
// local
fn xal_t15_bind_assocs(as_: Val, inst: Val, bm: Val) -> Val {
    if as_.is_none() {
        bm
    } else {
        xal_t15_bind_assocs(tail(as_), inst, map_put(bm, head(as_), al_map_get_or(al_at(inst, 3), head(as_), None)))
    }
}

/// Emit every instance of one constrained generic.
// local
fn xal_t15_emit_gen(gr: Val, sols: Val, gt: Val, acc: Val) -> Val {
    if sols.is_none() {
        vec![true, acc, None, None]
    } else {
        let f = al_at(gr, 4);
        let tuple_2 = xal_t15_sol_tuple(head(sols), al_at(gr, 2));
        let free = xal_t15_free_vars(al_at(gr, 1), al_at(gr, 2));
        let nm = xal_t15_gen_inst_name(al_at(gr, 0), tuple_2);
        let d = xal_t15_subst_def(f, head(sols));
        let r = xal_t15_finish_def(cons(head(d), cons((if free.is_none() { nm } else { cons(nm, xal_t15_syms(free)) }), tail(tail(d)))), gt);
        if (al_at(r, 0)).is_none() {
            r
        } else {
            xal_t15_emit_gen(gr, tail(sols), gt, cons(al_at(r, 1), acc))
        }
    }
}

/// Header variables no constraint binds (they stay ordinary type parameters of every instance).
// local
fn xal_t15_free_vars(vars: Val, cvars: Val) -> Val {
    if vars.is_none() {
        None
    } else if al_truthy(&(member(head(vars), cvars))) {
        xal_t15_free_vars(tail(vars), cvars)
    } else {
        cons(head(vars), xal_t15_free_vars(tail(vars), cvars))
    }
}

/// True for an impl form of a Wave-T15 trait (either shape).
// local
fn xal_t15_t15_impl_p(f: Val, gt: Val) -> bool {
    if pairp(f) {
        if al_eq(head(f), sym("impl")) {
            if al_truthy(&(xal_proper_list_p(f))) {
                if (xal_proper_list_len(f) >= 2) {
                    {
                        let h = (if al_truthy(&(xal_t15_pimpl_p(f))) { nth(2, f) } else { head(tail(f)) });
                        (
                            pairp(h) &&
                            (symbolp(head(h)) && (al_at(gt, 0)).contains_key(string_downcase(head(h).to_string())))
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

/// Rewrite one program form for emission: Wave-T15 declarations vanish (their instances are emitted separately),
/// legacy `:where` headers become Wave-T9C shorthand, and every def body is rewritten.
// local
fn xal_t15_emit_form(f: Val, gt: Val) -> Val {
    if (!pairp(f)) {
        xal_t15_wok(vec![f], None)
    } else if al_truthy(&(xal_t15_trait_p(f))) {
        xal_t15_wok(None, None)
    } else if al_truthy(&(xal_t15_t15_impl_p(f, gt))) {
        xal_t15_wok(None, None)
    } else if (al_truthy(&(xal_t15c_def_head_p(head(f)))) &&
        pairp(tail(f)) &&
        pairp(head(tail(f))) &&
        (al_at(gt, 4)).contains_key(string_downcase(head(head(tail(f))).to_string()))) {
        xal_t15_wok(None, None)
    } else if (al_truthy(&(xal_t15c_def_head_p(head(f)))) &&
        pairp(tail(f)) &&
        al_truthy(&(xal_t15_where_hdr_p(head(tail(f)))))) {
        let sw = xal_t15_split_where(tail(head(tail(f))), None);
        let r = xal_t15_tw_def(cons(head(f), cons(xal_t15_to_shorthand(head(tail(f)), tail(sw)), tail(tail(f)))), gt);
        if (al_at(r, 0)).is_none() {
            r
        } else {
            xal_t15_wok(vec![al_at(r, 1)], None)
        }
    } else if al_truthy(&(xal_t15c_def_head_p(head(f)))) {
        let r = xal_t15_tw_def(f, gt);
        if (al_at(r, 0)).is_none() {
            r
        } else {
            xal_t15_wok(vec![al_at(r, 1)], None)
        }
    } else if (al_truthy(&(member(head(f), vec![sym("impl"), sym("trait")]))) &&
        al_truthy(&(xal_proper_list_p(f)))) {
        let r = xal_t15_tw_members(tail(f), gt, None);
        if (al_at(r, 0)).is_none() {
            r
        } else {
            xal_t15_wok(vec![cons(head(f), al_at(r, 1))], None)
        }
    } else {
        xal_t15_wok(vec![f], None)
    }
}

/// Rewrite the defs among legacy impl and trait members.
// local
fn xal_t15_tw_members(ms: Val, gt: Val, acc: Val) -> Val {
    if (!pairp(ms)) {
        vec![true, reverse(acc), None, None]
    } else if (pairp(head(ms)) && al_truthy(&(xal_t15c_def_head_p(head(head(ms)))))) {
        let r = xal_t15_tw_def(head(ms), gt);
        if (al_at(r, 0)).is_none() {
            r
        } else {
            xal_t15_tw_members(tail(ms), gt, cons(al_at(r, 1), acc))
        }
    } else {
        xal_t15_tw_members(tail(ms), gt, cons(head(ms), acc))
    }
}

/// Emit a whole program for one instance universe.
// local
fn xal_t15_emit_all(forms: Val, gt: Val, acc: Val) -> Val {
    if forms.is_none() {
        vec![true, reverse(acc), None, None]
    } else {
        let r = xal_t15_emit_form(head(forms), gt);
        if (al_at(r, 0)).is_none() {
            r
        } else {
            xal_t15_emit_all(tail(forms), gt, xal_rev_append(al_at(r, 1), acc))
        }
    }
}

/// Emit every Wave-T15 instance method and generic instance.
// local
fn xal_t15_emit_generated(gt: Val) -> Val {
    let r = xal_t15_emit_insts_of(map_keys(al_at(gt, 2)), gt, None);
    if (al_at(r, 0)).is_none() {
        r
    } else {
        xal_t15_emit_gens_of(map_keys(al_at(gt, 4)), gt, al_at(r, 1))
    }
}

/// Instances of every trait.
// local
fn xal_t15_emit_insts_of(tns: Val, gt: Val, acc: Val) -> Val {
    if tns.is_none() {
        vec![true, acc, None, None]
    } else {
        let r = xal_t15_emit_inst_list((al_at(gt, 2)).get(head(tns)), gt, acc);
        if (al_at(r, 0)).is_none() {
            r
        } else {
            xal_t15_emit_insts_of(tail(tns), gt, al_at(r, 1))
        }
    }
}

/// Instances of one trait.
// local
fn xal_t15_emit_inst_list(is: Val, gt: Val, acc: Val) -> Val {
    if is.is_none() {
        vec![true, acc, None, None]
    } else {
        let r = xal_t15_emit_inst(head(is), gt, acc);
        if (al_at(r, 0)).is_none() {
            r
        } else {
            xal_t15_emit_inst_list(tail(is), gt, al_at(r, 1))
        }
    }
}

/// Instances of every generic.
// local
fn xal_t15_emit_gens_of(gns: Val, gt: Val, acc: Val) -> Val {
    if gns.is_none() {
        vec![true, acc, None, None]
    } else {
        let gr = (al_at(gt, 4)).get(head(gns));
        let r = xal_t15_emit_gen(gr, al_at(gr, 5), gt, acc);
        if (al_at(r, 0)).is_none() {
            r
        } else {
            xal_t15_emit_gens_of(tail(gns), gt, al_at(r, 1))
        }
    }
}

/// Collect every Wave-T15 trait.
// local
fn xal_t15_collect_traits(forms: Val, gt: Val) -> Val {
    if forms.is_none() {
        cons(true, gt)
    } else if al_truthy(&(xal_t15_trait_p(head(forms)))) {
        xal_let_ok((g2(xal_t15_add_trait(head(forms), gt)))(), xal_t15_collect_traits(tail(forms), g2))
    } else {
        xal_t15_collect_traits(tail(forms), gt)
    }
}

/// Legacy single-parameter impl targets: concrete type keys, and `ctor:<head>` for constructor-pattern impls.
// local
fn xal_t15_collect_legacy(forms: Val, gt: Val) -> Val {
    if forms.is_none() {
        gt
    } else if (pairp(head(forms)) &&
        al_eq(head(head(forms)), sym("impl")) &&
        al_truthy(&(xal_proper_list_p(head(forms)))) &&
        (xal_proper_list_len(head(forms)) >= 2) &&
        (!(al_truthy(&(xal_t15_t15_impl_p(head(forms), gt)))))) {
        let f = head(forms);
        let pi = xal_t15_pimpl_p(f);
        let h = (if al_truthy(&(pi)) { nth(2, f) } else { head(tail(f)) });
        if (pairp(h) && symbolp(head(h)) && pairp(tail(h))) {
            let tn = string_downcase(head(h).to_string());
            let k = if (al_truthy(&(pi)) && pairp(head(tail(h)))) {
                concat("ctor:", string_downcase(head(head(tail(h))).to_string()))
            } else {
                xal_t15_tkey(head(tail(h)))
            };
            xal_t15_collect_legacy(tail(forms), xal_t15_gt(al_at(gt, 0), al_at(gt, 1), al_at(gt, 2), al_at(gt, 3), al_at(gt, 4), map_put(al_at(gt, 5), tn, cons(k, al_map_get_or(al_at(gt, 5), tn, None))), al_at(gt, 6), al_at(gt, 7)))
        } else {
            xal_t15_collect_legacy(tail(forms), gt)
        }
    } else {
        xal_t15_collect_legacy(tail(forms), gt)
    }
}

/// Collect every impl of a Wave-T15 trait.
// local
fn xal_t15_collect_impls(forms: Val, gt: Val) -> Val {
    if forms.is_none() {
        cons(true, gt)
    } else if al_truthy(&(xal_t15_t15_impl_p(head(forms), gt))) {
        xal_let_ok(
            (g2(
                if al_truthy(&(xal_t15_pimpl_p(head(forms)))) {
                    xal_t15_add_pimpl(head(forms), gt)
                } else {
                    xal_t15_add_cimpl(head(forms), gt)
                }
            ))(),
            xal_t15_collect_impls(tail(forms), g2)
        )
    } else {
        xal_t15_collect_impls(tail(forms), gt)
    }
}

/// Signatures of plain (unconstrained) defs: `(tvars param-types ret)`.
// local
fn xal_t15_collect_psigs(forms: Val, gt: Val, sigs: Val) -> Val {
    if forms.is_none() {
        sigs
    } else if (pairp(head(forms)) &&
        al_truthy(&(xal_t15c_def_head_p(head(head(forms))))) &&
        (xal_proper_list_len(head(forms)) >= 4) &&
        al_truthy(&(xal_proper_list_p(nth(2, head(forms))))) &&
        (!(al_truthy(&(xal_t15_gen_p(head(tail(head(forms))), gt)))))) {
        let f = head(forms);
        let hdr = head(tail(f));
        let nm = (if pairp(hdr) { head(hdr) } else { hdr });
        let sp = xal_t15_split_tail(tail(tail(tail(f))));
        let rt = if (pairp(head(sp)) && al_truthy(&(xal_arrow_sym_p(head(head(sp)))))) {
            head(tail(head(sp)))
        } else {
            None
        };
        xal_t15_collect_psigs(tail(forms), gt, if symbolp(nm) {
            map_put(sigs, string_downcase(nm.to_string()), vec![
                (if pairp(hdr) { head(xal_t15_pre_vars(tail(hdr), None, None)) } else { None }),
                xal_t15_param_tys(nth(2, f), None),
                rt
            ])
        } else {
            sigs
        })
    } else {
        xal_t15_collect_psigs(tail(forms), gt, sigs)
    }
}

/// Parse every Wave-T15 constrained generic (solutions over the current instance universe).
// local
fn xal_t15_collect_gens(forms: Val, gt: Val, gens: Val) -> Val {
    if forms.is_none() {
        cons(true, gens)
    } else if (pairp(head(forms)) &&
        al_truthy(&(xal_t15c_def_head_p(head(head(forms))))) &&
        pairp(tail(head(forms))) &&
        pairp(head(tail(head(forms)))) &&
        al_truthy(&(xal_t15_gen_p(head(tail(head(forms))), gt))) &&
        al_truthy(&({
            let sw = xal_t15_split_where(tail(head(tail(head(forms)))), None);
            (!(pairp(tail(sw)) &&
                al_truthy(&(xal_t15_legacy_only_p(tail(sw), head(xal_t15_pre_vars(head(sw), None, None)), gt))) &&
                al_truthy(&(xal_t15_legacy_only_p(tail(xal_t15_pre_vars(head(sw), None, None)), head(xal_t15_pre_vars(head(sw), None, None)), gt))) &&
                (xal_t15_projs(tail(head(forms)), al_at(gt, 6), None)).is_none()))
        }))) {
        xal_let_ok(
            (gr(xal_t15_parse_gen(head(forms), gt)))(),
            xal_t15_collect_gens(tail(forms), gt, map_put(gens, al_at(gr, 0), gr))
        )
    } else {
        xal_t15_collect_gens(tail(forms), gt, gens)
    }
}

/// Closed annotation types of plain defs (and all their subterms): the demand that instantiates parameterized impls.
// local
fn xal_t15_demand(forms: Val, acc: Val) -> Val {
    if forms.is_none() {
        acc
    } else if (pairp(head(forms)) &&
        al_truthy(&(xal_t15c_def_head_p(head(head(forms))))) &&
        pairp(tail(head(forms))) &&
        symbolp(head(tail(head(forms)))) &&
        (xal_proper_list_len(head(forms)) >= 4)) {
        let d = head(forms);
        let sp = xal_t15_split_tail(tail(tail(tail(d))));
        let rt = if (pairp(head(sp)) && al_truthy(&(xal_arrow_sym_p(head(head(sp)))))) {
            vec![head(tail(head(sp)))]
        } else {
            None
        };
        xal_t15_demand(tail(forms), xal_t15_subterms(xal_append_fast(
            xal_t15_param_tys(nth(2, d), None),
            xal_append_fast(rt, xal_t15_body_annots(tail(sp), None))
        ), acc))
    } else {
        xal_t15_demand(tail(forms), acc)
    }
}

/// Types annotated on let binders and lambda parameters inside body forms.
// local
fn xal_t15_body_annots(stk: Val, acc: Val) -> Val {
    if stk.is_none() {
        acc
    } else if (!(pairp(head(stk)) && al_truthy(&(xal_proper_list_p(head(stk)))))) {
        xal_t15_body_annots(tail(stk), acc)
    } else if al_eq(head(head(stk)), sym("quote")) {
        xal_t15_body_annots(tail(stk), acc)
    } else if (al_truthy(&(member(head(head(stk)), vec![sym("let"), sym("let*")]))) && pairp(tail(head(stk)))) {
        xal_t15_body_annots(xal_append_fast(tail(tail(head(stk))), tail(stk)), xal_t15_binder_tys(head(tail(head(stk))), acc))
    } else if (al_eq(head(head(stk)), sym("lambda")) && pairp(tail(head(stk)))) {
        xal_t15_body_annots(xal_append_fast(tail(tail(head(stk))), tail(stk)), xal_append_fast(xal_t15_param_tys(head(tail(head(stk))), None), acc))
    } else {
        xal_t15_body_annots(xal_append_fast(tail(head(stk)), tail(stk)), acc)
    }
}

/// Binder types of a let binding list (initializers are scanned as body forms by the caller only through nesting).
// local
fn xal_t15_binder_tys(bs: Val, acc: Val) -> Val {
    if (!pairp(bs)) {
        acc
    } else if (pairp(head(bs)) && pairp(head(head(bs))) && pairp(tail(head(head(bs))))) {
        xal_t15_binder_tys(tail(bs), cons(head(tail(head(head(bs)))), acc))
    } else {
        xal_t15_binder_tys(tail(bs), acc)
    }
}

/// Every subterm of a list of types that is a type (symbols and symbol-headed lists), de-duplicated by key.
// local
fn xal_t15_subterms(stk: Val, acc: Val) -> Val {
    if stk.is_none() {
        acc
    } else if (pairp(head(stk)) && al_truthy(&(xal_proper_list_p(head(stk)))) && symbolp(head(head(stk)))) {
        xal_t15_subterms(xal_append_fast(tail(head(stk)), tail(stk)), xal_t15_add_ty(head(stk), acc))
    } else if (symbolp(head(stk)) && (!head(stk).is_none()) && (!al_truthy(&(xal_t15_kw_p(head(stk)))))) {
        xal_t15_subterms(tail(stk), xal_t15_add_ty(head(stk), acc))
    } else {
        xal_t15_subterms(tail(stk), acc)
    }
}

/// Add a type to a key-deduplicated list.
// local
fn xal_t15_add_ty(ty: Val, acc: Val) -> Val {
    if al_truthy(&(xal_t15_ty_member(xal_t15_tkey(ty), acc))) {
        acc
    } else {
        cons(ty, acc)
    }
}

/// True when a type with this key is present.
// local
fn xal_t15_ty_member(k: String, tys: Val) -> bool {
    if tys.is_none() {
        None
    } else if (xal_t15_tkey(head(tys)) == k) {
        true
    } else {
        xal_t15_ty_member(k, tail(tys))
    }
}

/// Candidate tuples of a parameterized impl over the demand: each position ranges over its matching demanded types.
// local
fn xal_t15_pimpl_cands(pats: Val, vars: Val, dem: Val) -> Val {
    if pats.is_none() {
        vec![None]
    } else {
        let rest = xal_t15_pimpl_cands(tail(pats), vars, dem);
        let here = xal_t15_pos_cands(head(pats), vars, dem, None);
        xal_t15_cross(here, rest, None)
    }
}

/// Demanded types matching one pattern position.
// local
fn xal_t15_pos_cands(p: Val, vars: Val, dem: Val, acc: Val) -> Val {
    if dem.is_none() {
        acc
    } else if al_truthy(&(head(xal_t15_match(p, head(dem), vars, HashMap::new(), HashMap::new())))) {
        xal_t15_pos_cands(p, vars, tail(dem), cons(head(dem), acc))
    } else {
        xal_t15_pos_cands(p, vars, tail(dem), acc)
    }
}

/// Cartesian product step, capped.
// local
fn xal_t15_cross(xs: Val, rest: Val, acc: Val) -> Val {
    if (xs.is_none() || (xal_proper_list_len(acc) > 256)) {
        acc
    } else {
        xal_t15_cross(tail(xs), rest, xal_append_fast(xal_t15_cons_each(head(xs), rest, None), acc))
    }
}

/// Prefix one element onto each tuple.
// local
fn xal_t15_cons_each(x: Val, ts: Val, acc: Val) -> Val {
    if ts.is_none() {
        acc
    } else {
        xal_t15_cons_each(x, tail(ts), cons(cons(x, head(ts)), acc))
    }
}

/// Add an instance unless its tuple is already present.
// local
fn xal_t15_add_inst(inst: Val, gt: Val) -> Val {
    if (inst.is_none() || (!((xal_t15_find_inst(al_at(inst, 0), al_at(inst, 1), gt)).is_none()))) {
        gt
    } else {
        xal_t15_gt(al_at(gt, 0), al_at(gt, 1), map_put(al_at(gt, 2), al_at(inst, 0), xal_append_fast(al_map_get_or(al_at(gt, 2), al_at(inst, 0), None), vec![inst])), al_at(gt, 3), al_at(gt, 4), al_at(gt, 5), al_at(gt, 6), al_at(gt, 7))
    }
}

/// Instantiate every parameterized impl at every demanded tuple its patterns and bounds accept.
// local
fn xal_t15_instantiate(tns: Val, dem: Val, gt: Val) -> Val {
    if tns.is_none() {
        gt
    } else {
        xal_t15_instantiate(tail(tns), dem, xal_t15_inst_pimpls((al_at(gt, 3)).get(head(tns)), dem, gt))
    }
}

/// Loop of xal-t15-instantiate over one trait's parameterized impls.
// local
fn xal_t15_inst_pimpls(pis: Val, dem: Val, gt: Val) -> Val {
    if pis.is_none() {
        gt
    } else {
        xal_t15_inst_pimpls(tail(pis), dem, xal_t15_inst_tuples(al_at(head(pis), 0), head(pis), xal_t15_pimpl_cands(al_at(head(pis), 2), xal_t15_map_car(al_at(head(pis), 1)), dem), gt))
    }
}

/// Add the instances of one parameterized impl at candidate tuples.
// local
fn xal_t15_inst_tuples(tn: String, pi: Val, tuples: Val, gt: Val) -> Val {
    if tuples.is_none() {
        gt
    } else {
        xal_t15_inst_tuples(tn, pi, tail(tuples), xal_t15_add_inst(xal_t15_pimpl_try(pi, head(tuples), gt), gt))
    }
}

/// A missing instance request served by a parameterized impl, or nil.
// local
fn xal_t15_serve_need(need: Val, gt: Val) -> Val {
    xal_t15_serve_loop(al_map_get_or(al_at(gt, 3), head(need), None), tail(need), gt)
}

/// Loop of xal-t15-serve-need.
// local
fn xal_t15_serve_loop(pis: Val, tuple_2: Val, gt: Val) -> Val {
    if pis.is_none() {
        None
    } else {
        let i = xal_t15_pimpl_try(head(pis), tuple_2, gt);
        if i.is_none() {
            xal_t15_serve_loop(tail(pis), tuple_2, gt)
        } else {
            i
        }
    }
}

/// Every parameterized impl has at least one checked instance (design 6.1 per-target rule).
// local
fn xal_t15_chk_pimpl_used(tns: Val, gt: Val) -> Val {
    if tns.is_none() {
        cons(true, None)
    } else {
        let bad = xal_t15_unused_pimpl((al_at(gt, 3)).get(head(tns)), al_map_get_or(al_at(gt, 2), head(tns), None));
        if bad.is_none() {
            xal_t15_chk_pimpl_used(tail(tns), gt)
        } else {
            cons(
                None,
                concat("Verification target impl of ", head(tns), " for (", xal_t15_tuple_text(al_at(bad, 2)), ") has zero checked instances")
            )
        }
    }
}

/// A trait whose default methods no instance ever instantiates is a target with zero checked instances.
// local
fn xal_t15_chk_default_used(tns: Val, gt: Val) -> Val {
    if tns.is_none() {
        cons(true, None)
    } else if (!((xal_t15_unused_default(al_at((al_at(gt, 0)).get(head(tns)), 3), al_map_get_or(al_at(gt, 2), head(tns), None))).is_none())) {
        cons(
            None,
            concat("Verification target default method ", xal_t15_unused_default(al_at((al_at(gt, 0)).get(head(tns)), 3), al_map_get_or(al_at(gt, 2), head(tns), None)), " of trait ", head(tns), " has zero checked instances (every instance overrides it)")
        )
    } else {
        xal_t15_chk_default_used(tail(tns), gt)
    }
}

/// True when some method carries a default body.
// local
fn xal_t15_has_default(ms: Val) -> bool {
    if ms.is_none() {
        None
    } else if (!((al_at(head(ms), 4)).is_none())) {
        true
    } else {
        xal_t15_has_default(tail(ms))
    }
}

/// First default method that no instance inherits (each instance overrides it, or there is none), or nil.
// local
fn xal_t15_unused_default(ms: Val, is: Val) -> Val {
    if ms.is_none() {
        None
    } else if ((!((al_at(head(ms), 4)).is_none())) &&
        (!(al_truthy(&(xal_t15_inherits_p(al_at(head(ms), 0), is)))))) {
        al_at(head(ms), 0)
    } else {
        xal_t15_unused_default(tail(ms), is)
    }
}

/// True when some instance does not override method `m`.
// local
fn xal_t15_inherits_p(m: String, is: Val) -> bool {
    if is.is_none() {
        None
    } else if (!((al_at(head(is), 2)).contains_key(m))) {
        true
    } else {
        xal_t15_inherits_p(m, tail(is))
    }
}

/// First parameterized impl no instance came from.
// local
fn xal_t15_unused_pimpl(pis: Val, is: Val) -> Val {
    if pis.is_none() {
        None
    } else if al_truthy(&(xal_t15_some_inst_of(head(pis), is))) {
        xal_t15_unused_pimpl(tail(pis), is)
    } else {
        head(pis)
    }
}

/// True when some parameterized-impl instance matches this impl's patterns.
// local
fn xal_t15_some_inst_of(pi: Val, is: Val) -> bool {
    if is.is_none() {
        None
    } else if (al_eq(al_at(head(is), 4), sym("param")) &&
        al_truthy(&(head(xal_t15_match_list(al_at(pi, 2), al_at(head(is), 1), xal_t15_map_car(al_at(pi, 1)), HashMap::new(), HashMap::new()))))) {
        true
    } else {
        xal_t15_some_inst_of(pi, tail(is))
    }
}

/// One emission round over the current universe; a missing instance a parameterized impl can supply triggers
/// another round (bounded).
// local
fn xal_t15_rounds(forms: Val, gt: Val, n: i64) -> Val {
    xal_let_ok(
        (_o(xal_t15_chk_overlap(map_keys(al_at(gt, 0)), gt)))(
            _i(xal_t15_chk_all_insts(map_keys(al_at(gt, 2)), gt)),
            gens(xal_t15_collect_gens(forms, gt, HashMap::new())),
            _a((if (n == 0) { xat9_audit_t15_gens(forms, gens) } else { cons(true, None) }))
        ),
        {
            let gt2 = xal_t15_gt(al_at(gt, 0), al_at(gt, 1), al_at(gt, 2), al_at(gt, 3), gens, al_at(gt, 5), al_at(gt, 6), al_at(gt, 7));
            let r = xal_t15_emit_all(forms, gt2, None);
            let g = (if al_truthy(&(al_at(r, 0))) { xal_t15_emit_generated(gt2) } else { r });
            if (al_truthy(&(al_at(r, 0))) && al_truthy(&(al_at(g, 0)))) {
                xal_let_ok(
                    (_u(xal_t15_chk_pimpl_used(map_keys(al_at(gt, 3)), gt2)))(_d(xal_t15_chk_default_used(map_keys(al_at(gt, 0)), gt2))),
                    cons(true, xal_append_fast(al_at(r, 1), reverse(al_at(g, 1))))
                )
            } else if ((!((al_at(g, 3)).is_none())) &&
                (n < 8) &&
                (!((xal_t15_serve_need(al_at(g, 3), gt)).is_none()))) {
                xal_t15_rounds(forms, xal_t15_add_inst(xal_t15_serve_need(al_at(g, 3), gt), gt), al_wrap((n + 1)))
            } else {
                cons(None, al_at(g, 1))
            }
        }
    )
}

/// Per-instance checks over every trait.
// local
fn xal_t15_chk_all_insts(tns: Val, gt: Val) -> Val {
    if tns.is_none() {
        cons(true, None)
    } else {
        xal_let_ok(
            (_c(xal_t15_chk_insts((al_at(gt, 2)).get(head(tns)), gt)))(),
            xal_t15_chk_all_insts(tail(tns), gt)
        )
    }
}

/// Lowercased names of top-level type aliases (`(type Name T)` and generic `(type (Name a) T)`).
pub fn xal_t15_alias_names(forms: Val, acc: Val) -> Val {
    if forms.is_none() {
        acc
    } else if (pairp(head(forms)) && al_eq(head(head(forms)), sym("type")) && pairp(tail(head(forms)))) {
        let h = if pairp(head(tail(head(forms)))) {
            head(head(tail(head(forms))))
        } else {
            head(tail(head(forms)))
        };
        xal_t15_alias_names(tail(forms), if (symbolp(h) && (!h.is_none())) {
            map_put(acc, string_downcase(h.to_string()), true)
        } else {
            acc
        })
    } else {
        xal_t15_alias_names(tail(forms), acc)
    }
}

/// Lowercased names of every declared trait (Wave-T15 and legacy).
pub fn xal_t15_trait_names(forms: Val, acc: Val) -> Val {
    if forms.is_none() {
        acc
    } else if (pairp(head(forms)) && al_eq(head(head(forms)), sym("trait")) && pairp(tail(head(forms)))) {
        let h = if pairp(head(tail(head(forms)))) {
            head(head(tail(head(forms))))
        } else {
            head(tail(head(forms)))
        };
        xal_t15_trait_names(tail(forms), if (symbolp(h) && (!h.is_none())) {
            map_put(acc, string_downcase(h.to_string()), true)
        } else {
            acc
        })
    } else {
        xal_t15_trait_names(tail(forms), acc)
    }
}

/// True when a type expression mentions a type alias name.
pub fn xal_t15_mentions_alias_p(ty: Val, aliases: Val) -> bool {
    if (symbolp(ty) && (!ty.is_none())) {
        aliases.contains_key(string_downcase(ty.to_string()))
    } else if pairp(ty) {
        al_or(
            xal_t15_mentions_alias_p(head(ty), aliases),
            || xal_t15_mentions_alias_p(tail(ty), aliases)
        )
    } else {
        None
    }
}

/// Impl targets naming a type alias fail closed: coherence and instance matching compare spelled types, so an
/// alias could hide an overlap.
pub fn xal_t15_alias_targets(forms: Val, aliases: Val, tnames: Val) -> Val {
    if forms.is_none() {
        cons(true, None)
    } else if (pairp(head(forms)) &&
        al_eq(head(head(forms)), sym("impl")) &&
        pairp(tail(head(forms))) &&
        pairp(head(tail(head(forms))))) {
        let f = head(forms);
        let concrete = (
            symbolp(head(head(tail(f)))) &&
            tnames.contains_key(string_downcase(head(head(tail(f))).to_string()))
        );
        let app = (if al_truthy(&(concrete)) { head(tail(f)) } else { (if pairp(tail(tail(f))) { nth(2, f) } else { None }) });
        if (pairp(app) && al_truthy(&(xal_t15_mentions_alias_p(tail(app), aliases)))) {
            cons(
                None,
                concat("Unmodelled trait: impl target ", format_sexp(app), " names a type alias; write the aliased type (coherence is checked on spelled types)")
            )
        } else {
            xal_t15_alias_targets(tail(forms), aliases, tnames)
        }
    } else {
        xal_t15_alias_targets(tail(forms), aliases, tnames)
    }
}

/// Wave-T15 trait pass: collect traits and impls, build the instance universe, monomorphize every method and
/// constrained generic, and rewrite every call site; programs without Wave-T15 trait forms pass through untouched.
pub fn xal_t15_traits(forms: Val) -> Val {
    if (!al_truthy(&(xal_t15_traits_present_p(forms)))) {
        cons(true, forms)
    } else {
        xal_let_ok(
            (_a(xal_t15_alias_targets(forms, xal_t15_alias_names(forms, HashMap::new()), xal_t15_trait_names(forms, HashMap::new()))))(g1(xal_t15_collect_traits(forms, xal_t15_gt(HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new())))),
            {
                let g2 = xal_t15_collect_legacy(forms, g1);
                xal_let_ok(
                    (g3(xal_t15_collect_impls(forms, g2)))(),
                    {
                        let g4 = xal_t15_gt(al_at(g3, 0), al_at(g3, 1), al_at(g3, 2), al_at(g3, 3), al_at(g3, 4), al_at(g3, 5), al_at(g3, 6), xal_t15_collect_psigs(forms, g3, HashMap::new()));
                        let g5 = xal_t15_instantiate(map_keys(al_at(g4, 3)), xal_t15_demand(forms, None), g4);
                        xal_t15_rounds(forms, g5, 0)
                    }
                )
            }
        )
    }
}

/// True for a generated record shape type name: `__xal_rec_` followed only by lowercase hex digits and `_`, so the
/// Lean predicate name spliced from it can never carry other Lean text.
pub fn xal_t15_rec_sym_ok_p(s: String) -> bool {
    if (s.len() > 10) {
        (if al_truthy(&(string_eq_at(s, 0, "__xal_rec_"))) { xal_t15_hexish_p(s, 10) } else { None })
    } else {
        None
    }
}

/// Loop of xal-t15-rec-sym-ok-p over the suffix bytes.
// local
fn xal_t15_hexish_p(s: String, i: i64) -> bool {
    if (i >= s.len()) {
        true
    } else if al_truthy(&({
        let c = al_at(s, i);
        (((c >= 48) && (c <= 57)) || (((c >= 97) && (c <= 102)) || (c == 95)))
    })) {
        xal_t15_hexish_p(s, al_wrap((i + 1)))
    } else {
        None
    }
}

/// Definition heads.
pub fn xal_t15c_def_head_p(hd: Val) -> bool {
    (
        al_eq(hd, sym("def")) ||
        (al_eq(hd, sym("defun")) || (al_eq(hd, sym("def-")) || al_eq(hd, sym("defun-local"))))
    )
}

/// A name symbol (non-nil, non-t).
// local
fn xal_t15c_name_sym_p(x: Val) -> bool {
    (symbolp(x) && ((!x.is_none()) && (!(al_eq(x, true)))))
}

/// A capability annotation in a def header (`!cap` or `(!cap ...)`).
// local
fn xal_t15c_cap_form_p(c0: Val) -> bool {
    al_or(xal_sym_bang_p(c0), || (if pairp(c0) { xal_sym_bang_p(head(c0)) } else { None }))
}

/// An integer literal outside the signed 64-bit range (an exact BigInt).
// local
fn xal_t15c_bigint_p(v: Val) -> bool {
    (numberp(v) && ((v > 9223372036854775807) || (v < (0 - 9223372036854775808i128))))
}

/// Hex digit of a nibble.
// local
fn xal_t15c_hex(v: Val) -> Val {
    (&"0123456789abcdef"[v..al_wrap((v + 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
}

/// Z-encode a lowercased name component exactly as the compiler's `xa-tr-zenc` (injective, never contains `_`).
pub fn xal_t15c_zenc(s: Val) -> Val {
    xal_t15c_zenc_loop(s, 0, s.len(), 0, None)
}

/// Loop of xal-t15c-zenc using O(N) chunk accumulation and `bytes-concat`.
// local
fn xal_t15c_zenc_loop(s: Val, i: Val, n: Val, seg: Val, acc: Val) -> Val {
    if (i >= n) {
        if (acc.is_none() && (seg == 0)) {
            s
        } else {
            bytes_concat(
                reverse(
                    if (seg < n) {
                        cons((&s[seg..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc)
                    } else {
                        acc
                    }
                )
            )
        }
    } else {
        let c = al_at(s, i);
        if ((!(c == 122)) && (((c >= 97) && (c <= 122)) || ((c >= 48) && (c <= 57)))) {
            xal_t15c_zenc_loop(s, al_wrap((i + 1)), n, seg, acc)
        } else {
            let acc1 = if (i > seg) {
                cons((&s[seg..i] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc)
            } else {
                acc
            };
            let esc = (if (c == 122) { "zz" } else { concat("z", xal_t15c_hex((c >> 4)), xal_t15c_hex((c & 15))) });
            xal_t15c_zenc_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), cons(esc, acc1))
        }
    }
}

/// Head name of a type application, or "".
// local
fn xal_t15c_ty_head(ty: Val) -> Val {
    if (pairp(ty) && al_truthy(&(xal_proper_list_p(ty))) && symbolp(head(ty)) && (!head(ty).is_none())) {
        string_downcase(head(ty).to_string())
    } else {
        ""
    }
}

/// Element type `car` reads from a list, pvec or pair type.
// local
fn xal_t15c_car_ty(ty: Val) -> Val {
    let h = xal_t15c_ty_head(ty);
    let n = xal_proper_list_len(ty);
    if ((n == 2) && ((h == "list") || (h == "pvec"))) {
        nth(1, ty)
    } else if ((n == 3) && (h == "pair")) {
        nth(1, ty)
    } else {
        None
    }
}

/// Type `cdr` returns from a list or pair type.
// local
fn xal_t15c_cdr_ty(ty: Val) -> Val {
    let h = xal_t15c_ty_head(ty);
    let n = xal_proper_list_len(ty);
    if ((n == 2) && (h == "list")) {
        ty
    } else if ((n == 3) && (h == "pair")) {
        nth(2, ty)
    } else {
        None
    }
}

/// Builtins whose result is a boolean.
// local
fn xal_t15c_bool_op_p(s: Val) -> bool {
    (!((member(
        s,
        vec!["not", "null", "=", "<", ">", "<=", ">=", "fx=", "fx<", "fx>", "fx<=", "fx>=", "equal", "eq"]
    )).is_none()))
}

/// Total builtins whose result is an exact integer.
// local
fn xal_t15c_int_op_p(s: Val) -> bool {
    (!((member(
        s,
        vec![
            "fx+",
            "fx-",
            "fx*",
            "fxand",
            "fxor",
            "fxxor",
            "fxshl",
            "fxshr",
            "len",
            "string-length",
            "char-code"
        ]
    )).is_none()))
}

/// Builtins whose result is a string.
// local
fn xal_t15c_str_op_p(s: Val) -> bool {
    (!((member(s, vec!["cat", "str", "string-append"])).is_none()))
}

/// Ring operators (integer-typed only when every operand is).
// local
fn xal_t15c_ring_op_p(s: Val) -> bool {
    (!((member(s, vec!["+", "-", "*"])).is_none()))
}

/// A trait method name may never take a builtin, special form or reserved-prefix name.
// local
fn xal_t15c_reserved_p(nm: Val) -> bool {
    al_or(
        xal_pure_builtin_p(nm),
        || al_or(
            xal_pure_special_p(nm),
            || al_or(
                string_eq_at(string_downcase(nm.to_string()), 0, "__"),
                || (!((member(
                    string_downcase(nm.to_string()),
                    vec!["type", "trait", "impl", "result", "t", "nil", "_", "record"]
                )).is_none()))
            )
        )
    )
}

/// Literal record key `(quote :k)`, case-folded, or nil.
// local
fn xal_t15_lit_key(k: Val) -> Val {
    if (pairp(k) &&
        al_eq(head(k), sym("quote")) &&
        pairp(tail(k)) &&
        tail(tail(k)).is_none() &&
        al_truthy(&(xal_t15_kw_p(head(tail(k)))))) {
        string_downcase(head(tail(k)).to_string())
    } else {
        None
    }
}

/// Lean guard predicate (an `AVal -> Bool` expression) of a canonicalized field type, or nil when the field type
/// has no runtime guard; `'bad` for a field type the record model does not cover (fail closed).
pub fn xal_t15_field_guard(ty: Val) -> Val {
    let s = (if symbolp(ty) { string_downcase(ty.to_string()) } else { "" });
    if ty.is_none() {
        None
    } else if (symbolp(ty) && al_truthy(&(string_eq_at(s, 0, xal_t15_rec_pfx())))) {
        concat("aIsRec_", (&s[xal_t15_rec_pfx().len()..s.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
    } else if al_truthy(&(member(s, vec!["bool", "boolean", "any", "val"]))) {
        None
    } else if al_truthy(&(member(s, vec!["i64", "fixnum"]))) {
        "aIn61"
    } else if al_truthy(&(member(s, vec!["int", "integer"]))) {
        "aIsInt"
    } else if al_truthy(&(member(s, vec!["num", "number"]))) {
        "aIsNum"
    } else if al_truthy(&(member(s, vec!["str", "string"]))) {
        "aIsStr"
    } else if al_truthy(&(member(s, vec!["sym", "symbol"]))) {
        "aIsSym"
    } else if (s == "map") {
        "aIsMap"
    } else if (s == "list") {
        "aIsList"
    } else if (s == "pair") {
        "aIsPair"
    } else if al_truthy(&(member(s, vec!["vec", "vector"]))) {
        "aIsVec"
    } else if (pairp(ty) && al_truthy(&(xal_t15_is(head(ty), "?"))) && pairp(tail(ty))) {
        let g = xal_t15_field_guard(head(tail(ty)));
        if al_eq(g, sym("bad")) {
            sym("bad")
        } else if g.is_none() {
            None
        } else {
            concat("(aIsOpt ", g, ")")
        }
    } else if (pairp(ty) && al_truthy(&(xal_t15_is(head(ty), "list")))) {
        "aIsList"
    } else if (pairp(ty) && al_truthy(&(xal_t15_is(head(ty), "map")))) {
        "aIsMap"
    } else if (pairp(ty) && al_truthy(&(xal_t15_is(head(ty), "pair")))) {
        "aIsPair"
    } else if (pairp(ty) && al_truthy(&(xal_t15_is(head(ty), "vec")))) {
        "aIsVec"
    } else {
        sym("bad")
    }
}

/// Lean text of one key literal.
// local
fn xal_t15_lean_key(k: String) -> String {
    concat("(AVal.sym \"", k, "\")")
}

/// Conjuncts of a record predicate: presence and field guard per required key, guarded field per optional key.
// local
fn xal_t15_rec_conjs(fs: Val, acc: Val) -> Val {
    if fs.is_none() {
        cons(true, reverse(acc))
    } else {
        let f = head(fs);
        let k = xal_t15_lean_key(al_at(f, 0));
        let g = xal_t15_field_guard(al_at(f, 2));
        let read = concat("(aMapGet v ", k, ")");
        if al_eq(g, sym("bad")) {
            cons(
                None,
                concat("Unmodelled record operation: field ", al_at(f, 0), " of type ", format_sexp(al_at(f, 2)))
            )
        } else if al_truthy(&(al_at(f, 1))) {
            xal_t15_rec_conjs(tail(fs), cons(
                if g.is_none() {
                    concat("aMapHasB v ", k)
                } else {
                    concat("aMapHasB v ", k, " && ", g, " ", read)
                },
                acc
            ))
        } else {
            xal_t15_rec_conjs(tail(fs), if g.is_none() {
                acc
            } else {
                cons(concat("(!aMapHasB v ", k, " || ", g, " ", read, ")"), acc)
            })
        }
    }
}

/// Exactness conjunct of a closed record: the entry count equals the required count plus the present optional keys.
// local
fn xal_t15_rec_len(fs: Val, nreq: i64, opts: String) -> String {
    if fs.is_none() {
        concat("decide (aMapLenN v = ", nreq.to_string(), opts, ")")
    } else if al_truthy(&(al_at(head(fs), 1))) {
        xal_t15_rec_len(tail(fs), al_wrap((nreq + 1)), opts)
    } else {
        xal_t15_rec_len(tail(fs), nreq, concat(opts, " + (if aMapHasB v ", xal_t15_lean_key(al_at(head(fs), 0)), " then 1 else 0)"))
    }
}

/// Lean definition of one record shape's predicate (design 6.1): map, no duplicate keys, the key conjuncts, and for
/// a closed record the exact entry count.
pub fn xal_t15_rec_pred_def(ri: Val) -> Val {
    let cj = xal_t15_rec_conjs(al_at(ri, 2), None);
    if head(cj).is_none() {
        cj
    } else {
        cons(
            true,
            concat("@[simp] def aIsRec_", (&(al_at(ri, 0))[xal_t15_rec_pfx().len()..(al_at(ri, 0)).len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */), " (v : AVal) : Bool :=\n  ", xal_join(
                xal_append_fast(
                    vec!["aIsMap v", "aMapNoDup v"],
                    xal_append_fast(
                        tail(cj),
                        (if al_truthy(&(al_at(ri, 1))) { vec![xal_t15_rec_len(al_at(ri, 2), 0, "")] } else { None })
                    )
                ),
                " && "
            ), "\n")
        )
    }
}

/// Lean Bool of one refinement predicate over the field read `rd`: comparisons of the binder with integer
/// literals combined by and/or/not; anything else is `'bad` (fail closed).
pub fn xal_t15_ref_lean(p: Val, rd: String) -> Val {
    if (pairp(p) && al_truthy(&(member(head(p), vec![sym("and"), sym("or")]))) && pairp(tail(p))) {
        xal_t15_ref_lean_join(tail(p), rd, (if al_eq(head(p), sym("and")) { " && " } else { " || " }), None)
    } else if (pairp(p) && al_eq(head(p), sym("not")) && pairp(tail(p)) && tail(tail(p)).is_none()) {
        let r = xal_t15_ref_lean(head(tail(p)), rd);
        if al_eq(r, sym("bad")) {
            sym("bad")
        } else {
            concat("(!", r, ")")
        }
    } else if (pairp(p) &&
        al_truthy(&(member(head(p), vec![sym("<"), sym("<="), sym(">"), sym(">="), sym("=")]))) &&
        (xal_proper_list_len(p) == 3) &&
        al_eq(head(tail(p)), sym("__xal_fld")) &&
        numberp(nth(2, p)) &&
        (!(f64p(nth(2, p))))) {
        concat("(match ", rd, " with | AVal.int x => decide (x ", (if al_eq(head(p), sym("=")) { "=" } else { head(p).to_string() }), " ", (nth(2, p)).to_string(), ") | _ => false)")
    } else {
        sym("bad")
    }
}

/// Join translated predicates with a Lean connective.
// local
fn xal_t15_ref_lean_join(ps: Val, rd: String, op: String, acc: Val) -> Val {
    if ps.is_none() {
        concat("(", xal_join(reverse(acc), op), ")")
    } else {
        let r = xal_t15_ref_lean(head(ps), rd);
        if al_eq(r, sym("bad")) {
            sym("bad")
        } else {
            xal_t15_ref_lean_join(tail(ps), rd, op, cons(r, acc))
        }
    }
}

/// Refinement conjuncts of a shape's fields (optional keys guarded by presence), or a diagnostic string list head.
// local
fn xal_t15_ref_conjs(fs: Val, acc: Val) -> Val {
    if fs.is_none() {
        cons(true, reverse(acc))
    } else {
        let f = head(fs);
        let k = xal_t15_lean_key(al_at(f, 0));
        let preds = al_at(f, 5);
        let rd = concat("(aMapGet v ", k, ")");
        let r = (if preds.is_none() { None } else { xal_t18_rec_field_ref_lean(al_at(f, 2), preds, rd) });
        if al_eq(r, sym("bad")) {
            cons(
                None,
                concat("Unmodelled record operation: refinement of record field ", al_at(f, 0), " is outside the modelled subset")
            )
        } else if r.is_none() {
            xal_t15_ref_conjs(tail(fs), acc)
        } else if al_truthy(&(al_at(f, 1))) {
            xal_t15_ref_conjs(tail(fs), cons(r, acc))
        } else {
            xal_t15_ref_conjs(tail(fs), cons(concat("(!aMapHasB v ", k, " || ", r, ")"), acc))
        }
    }
}

/// Translate every predicate of one field.
// local
fn xal_t15_ref_list(ps: Val, rd: String, acc: Val) -> Val {
    if ps.is_none() {
        reverse(acc)
    } else {
        let r = xal_t15_ref_lean(head(ps), rd);
        if al_eq(r, sym("bad")) {
            sym("bad")
        } else {
            xal_t15_ref_list(tail(ps), rd, cons(r, acc))
        }
    }
}

/// Refinement predicate of a shape with refined fields: the shape predicate plus its field refinements (the design
/// 4.7 binder contract as a Lean Bool, for proofs about record values; never used as a runtime guard). Nil text
/// when no field is refined.
pub fn xal_t15_rec_ref_def(ri: Val) -> Val {
    let rc = xal_t15_ref_conjs(al_at(ri, 2), None);
    let h = (&(al_at(ri, 0))[xal_t15_rec_pfx().len()..(al_at(ri, 0)).len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
    if head(rc).is_none() {
        rc
    } else if tail(rc).is_none() {
        cons(true, "")
    } else {
        cons(
            true,
            concat("@[simp] def aIsRecRef_", h, " (v : AVal) : Bool :=\n  aIsRec_", h, " v && ", xal_join(tail(rc), " && "), "\n")
        )
    }
}

/// Predicates of every registered shape, nested shapes first.
// local
fn xal_t15_rec_preds(rc: Val) -> Val {
    xal_t15_rec_preds_loop(map_keys(al_at(rc, 1)), rc, HashMap::new(), "")
}

/// Depth-first emission of shape predicates.
// local
fn xal_t15_rec_preds_loop(ks: Val, rc: Val, done: Val, acc: String) -> Val {
    if ks.is_none() {
        cons(true, acc)
    } else {
        let r = xal_t15_rec_pred_one(head(ks), rc, done, acc);
        if head(r).is_none() {
            r
        } else {
            xal_t15_rec_preds_loop(tail(ks), rc, head(tail(r)), tail(tail(r)))
        }
    }
}

/// Emit one shape's predicate after the shapes its fields name; returns `(cons ok (cons done text))`.
// local
fn xal_t15_rec_pred_one(nm: String, rc: Val, done: Val, acc: String) -> Val {
    if done.contains_key(nm) {
        cons(true, cons(done, acc))
    } else {
        let ri = (al_at(rc, 1)).get(nm);
        let dr = xal_t15_rec_pred_deps(al_at(ri, 2), rc, map_put(done, nm, true), acc);
        if head(dr).is_none() {
            dr
        } else {
            let pd = xal_t15_rec_pred_def(ri);
            let rd = xal_t15_rec_ref_def(ri);
            if head(pd).is_none() {
                pd
            } else if head(rd).is_none() {
                rd
            } else {
                cons(true, cons(head(tail(dr)), concat(tail(tail(dr)), tail(pd), tail(rd))))
            }
        }
    }
}

/// Emit the shapes a field list names.
// local
fn xal_t15_rec_pred_deps(fs: Val, rc: Val, done: Val, acc: String) -> Val {
    if fs.is_none() {
        cons(true, cons(done, acc))
    } else {
        let ty = al_at(head(fs), 2);
        if (symbolp(ty) && (!ty.is_none()) && (al_at(rc, 1)).contains_key(ty.to_string())) {
            let r = xal_t15_rec_pred_one(ty.to_string(), rc, done, acc);
            if head(r).is_none() {
                r
            } else {
                xal_t15_rec_pred_deps(tail(fs), rc, head(tail(r)), tail(tail(r)))
            }
        } else {
            xal_t15_rec_pred_deps(tail(fs), rc, done, acc)
        }
    }
}

/// Shape name a (rewritten) type denotes when it is exactly a record, following record aliases.
pub fn xal_t15_ty_rec(ty: Val, rc: Val) -> Val {
    if (!(symbolp(ty) && (!ty.is_none()))) {
        None
    } else if (al_at(rc, 1)).contains_key(string_downcase(ty.to_string())) {
        string_downcase(ty.to_string())
    } else if (al_at(rc, 0)).contains_key(string_downcase(ty.to_string())) {
        (al_at(rc, 0)).get(string_downcase(ty.to_string()))
    } else {
        None
    }
}

/// Field record of a shape by key.
// local
fn xal_t15_lfield(ri: Val, k: String) -> Val {
    xal_t15_lfield_loop(al_at(ri, 2), k)
}

/// Loop of xal-t15-lfield.
// local
fn xal_t15_lfield_loop(fs: Val, k: String) -> Val {
    if fs.is_none() {
        None
    } else if (al_at(head(fs), 0) == k) {
        head(fs)
    } else {
        xal_t15_lfield_loop(tail(fs), k)
    }
}

/// Collect declared record field key names for O(N) comma joining.
// local
fn xal_t15_lkeys_list(fs: Val, acc: Val) -> Val {
    if fs.is_none() {
        reverse(acc)
    } else {
        xal_t15_lkeys_list(tail(fs), cons(al_at(head(fs), 0), acc))
    }
}

/// Declared keys, comma separated.
// local
fn xal_t15_lkeys(fs: Val, acc: String) -> String {
    let joined = string_join(xal_t15_lkeys_list(fs, None), ", ");
    if (acc == "") {
        joined
    } else if (joined == "") {
        acc
    } else {
        concat(acc, ", ", joined)
    }
}

/// Check one record operation on a record-typed variable; nil when it is modelled, else the diagnostic.
// local
fn xal_t15_lchk_op(op: Val, ri: Val, rest: Val) -> Val {
    let s = string_downcase(op.to_string());
    if al_truthy(&(member(s, vec!["map-keys", "map-vals"]))) {
        concat("Unmodelled record operation: ", s, " of a record")
    } else if al_truthy(&(member(s, vec!["len", "map-len"]))) {
        if al_truthy(&(al_at(ri, 1))) {
            None
        } else {
            "Unmodelled record operation: len of an open record"
        }
    } else if al_truthy(&(member(s, vec!["map-merge"]))) {
        None
    } else if (!(pairp(rest) && (!xal_t15_lit_key(head(rest)).is_none()))) {
        concat("Unmodelled record operation: dynamic key in ", s)
    } else {
        let k = xal_t15_lit_key(head(rest));
        let f = xal_t15_lfield(ri, k);
        if (f.is_none() && al_truthy(&(member(s, vec!["put", "map-put"])))) {
            concat("Type error: record has no key ", k, " (declared keys: ", xal_t15_lkeys(al_at(ri, 2), ""), ")")
        } else if (f.is_none() && (!(al_truthy(&(al_at(ri, 1)))))) {
            concat("Unmodelled record operation: undeclared key ", k, " of an open record in ", s)
        } else if (f.is_none() && al_truthy(&(member(s, vec!["get", "map-get", "get-or", "map-get-or"])))) {
            concat("Type error: record has no key ", k, " (declared keys: ", xal_t15_lkeys(al_at(ri, 2), ""), ")")
        } else if ((!f.is_none()) && al_truthy(&(al_at(f, 1))) && al_truthy(&(member(s, vec!["del", "map-del"])))) {
            concat("Type error: cannot delete required record key ", k)
        } else {
            None
        }
    }
}

/// Check a map literal against a record shape (design 4.3 checked literals).
// local
fn xal_t15_lchk_lit(xs: Val, ri: Val, seen: HashMap<String, bool>) -> Val {
    if xs.is_none() {
        xal_t15_lchk_missing(al_at(ri, 2), seen)
    } else if (!(pairp(xs) && pairp(tail(xs)) && (!xal_t15_lit_key(head(xs)).is_none()))) {
        "Unmodelled record operation: record literal with a dynamic key"
    } else {
        let k = xal_t15_lit_key(head(xs));
        if seen.contains_key(k) {
            concat("Type error: duplicate record key ", k)
        } else if ((xal_t15_lfield(ri, k)).is_none() && al_truthy(&(al_at(ri, 1)))) {
            concat("Type error: closed record does not accept key ", k)
        } else {
            xal_t15_lchk_lit(tail(tail(xs)), ri, map_put(seen, k, true))
        }
    }
}

/// First required key a literal omits, as a diagnostic.
// local
fn xal_t15_lchk_missing(fs: Val, seen: Val) -> Val {
    if fs.is_none() {
        None
    } else if (al_truthy(&(al_at(head(fs), 1))) && (!(seen.contains_key(al_at(head(fs), 0))))) {
        concat("Type error: record is missing required key ", al_at(head(fs), 0))
    } else {
        xal_t15_lchk_missing(tail(fs), seen)
    }
}

/// A value bound or returned at record type `nm`: a map literal is checked; a closure result or an untyped value
/// at a typed binder is the unguarded cast of design 4.3.
// local
fn xal_t15_lchk_into(e: Val, nm: String, vars: Val, rc: Val, binder: bool) -> Val {
    if (pairp(e) && al_eq(head(e), sym("map"))) {
        xal_t15_lchk_lit(tail(e), (al_at(rc, 1)).get(nm), HashMap::new())
    } else if (pairp(e) && al_truthy(&(member(head(e), vec![sym("funcall"), sym("apply")])))) {
        concat("Unmodelled record operation: record obtained from a closure result")
    } else if (al_truthy(&(binder)) && (!(xal_t15_lkind(e, vars, rc) == nm))) {
        "Type error: cannot cast an untyped value into (record ...) at a let binder; pass it through a typed function parameter"
    } else {
        None
    }
}

/// Record shape an expression statically has, or nil: a record-typed variable, `put` / `del` of a record (the shape
/// is kept), a call to a def with a declared record return, or an `if` whose branches agree.
pub fn xal_t15_lkind(e: Val, vars: Val, rc: Val) -> Val {
    if (symbolp(e) && (!e.is_none())) {
        let k = al_map_get_or(vars, e, None);
        if stringp(k) {
            k
        } else {
            None
        }
    } else if (!(pairp(e) && al_truthy(&(xal_proper_list_p(e))) && symbolp(head(e)) && (!head(e).is_none()))) {
        None
    } else if vars.contains_key(head(e)) {
        None
    } else if (al_truthy(&(member(head(e), vec![sym("put"), sym("map-put"), sym("del"), sym("map-del")]))) &&
        pairp(tail(e))) {
        xal_t15_lkind(head(tail(e)), vars, rc)
    } else if (al_map_get_or(vars, " sigs", HashMap::new())).contains_key(string_downcase(head(e).to_string())) {
        (vars.get(" sigs")).get(string_downcase(head(e).to_string()))
    } else if (al_eq(head(e), sym("if")) && (xal_proper_list_len(e) == 4)) {
        let a = xal_t15_lkind(nth(2, e), vars, rc);
        if (stringp(a) && (a == xal_t15_lkind(nth(3, e), vars, rc))) {
            a
        } else {
            None
        }
    } else {
        None
    }
}

/// Walk an expression checking every operation on a record-typed value and every typed record binder.
pub fn xal_t15_lchk(e: Val, vars: Val, rc: Val) -> Val {
    if (!(pairp(e) && al_truthy(&(xal_proper_list_p(e))))) {
        None
    } else if al_eq(head(e), sym("quote")) {
        None
    } else if (al_truthy(&(member(head(e), vec![sym("let"), sym("let*")]))) &&
        pairp(tail(e)) &&
        al_truthy(&(xal_proper_list_p(head(tail(e)))))) {
        xal_t15_lchk_let(head(tail(e)), tail(tail(e)), vars, vars, rc, al_eq(head(e), sym("let*")))
    } else if (al_eq(head(e), sym("lambda")) &&
        pairp(tail(e)) &&
        al_truthy(&(xal_proper_list_p(head(tail(e)))))) {
        xal_t15_lchk_list(tail(tail(e)), xal_t15_lbind_params(head(tail(e)), rc, vars), rc)
    } else if (symbolp(head(e)) &&
        (!vars.contains_key(head(e))) &&
        pairp(tail(e)) &&
        stringp(xal_t15_lkind(head(tail(e)), vars, rc)) &&
        al_truthy(&(member(
            head(e),
            vec![
                sym("get"),
                sym("map-get"),
                sym("get-or"),
                sym("map-get-or"),
                sym("has"),
                sym("map-has"),
                sym("put"),
                sym("map-put"),
                sym("del"),
                sym("map-del"),
                sym("len"),
                sym("map-len"),
                sym("map-keys"),
                sym("map-vals"),
                sym("map-merge")
            ]
        )))) {
        let bad = xal_t15_lchk_op(head(e), (al_at(rc, 1)).get(xal_t15_lkind(head(tail(e)), vars, rc)), tail(tail(e)));
        if bad.is_none() {
            xal_t15_lchk_list(tail(e), vars, rc)
        } else {
            bad
        }
    } else {
        xal_t15_lchk_list(e, vars, rc)
    }
}

/// xal-t15-lchk over a list of forms.
// local
fn xal_t15_lchk_list(xs: Val, vars: Val, rc: Val) -> Val {
    if (!pairp(xs)) {
        None
    } else {
        let r = xal_t15_lchk(head(xs), vars, rc);
        if r.is_none() {
            xal_t15_lchk_list(tail(xs), vars, rc)
        } else {
            r
        }
    }
}

/// let / let*: typed record binders are checked at their initializers, then the body under the new bindings.
// local
fn xal_t15_lchk_let(bs: Val, body: Val, vars: Val, outer: Val, rc: Val, seq: bool) -> Val {
    if (!pairp(bs)) {
        xal_t15_lchk_list(body, vars, rc)
    } else {
        let b = head(bs);
        let ok_shape = (pairp(b) && pairp(tail(b)));
        let nm = (if (al_truthy(&(ok_shape)) && pairp(head(b))) { head(head(b)) } else { (if al_truthy(&(ok_shape)) { head(b) } else { None }) });
        let want = if (al_truthy(&(ok_shape)) && pairp(head(b)) && pairp(tail(head(b)))) {
            xal_t15_ty_rec(head(tail(head(b))), rc)
        } else {
            None
        };
        let ienv = (if al_truthy(&(seq)) { vars } else { outer });
        let r1 = (if al_truthy(&(ok_shape)) { xal_t15_lchk(head(tail(b)), ienv, rc) } else { None });
        let r2 = if (r1.is_none() && stringp(want)) {
            xal_t15_lchk_into(head(tail(b)), want, ienv, rc, true)
        } else {
            None
        };
        if (!r1.is_none()) {
            r1
        } else if (!r2.is_none()) {
            r2
        } else {
            xal_t15_lchk_let(tail(bs), body, if symbolp(nm) {
                map_put(vars, nm, (if stringp(want) { want } else { sym("none") }))
            } else {
                vars
            }, outer, rc, seq)
        }
    }
}

/// Bind a parameter list: record-typed parameters carry their shape (validated at the boundary).
// local
fn xal_t15_lbind_params(ps: Val, rc: Val, vars: Val) -> Val {
    if (!pairp(ps)) {
        vars
    } else if symbolp(head(ps)) {
        xal_t15_lbind_params(tail(ps), rc, (if head(ps).is_none() { vars } else { map_put(vars, head(ps), sym("none")) }))
    } else if (pairp(head(ps)) && symbolp(head(head(ps))) && pairp(tail(head(ps)))) {
        let k = xal_t15_ty_rec(head(tail(head(ps))), rc);
        xal_t15_lbind_params(tail(ps), rc, map_put(vars, head(head(ps)), (if stringp(k) { k } else { sym("none") })))
    } else {
        xal_t15_lbind_params(tail(ps), rc, vars)
    }
}

/// True when a def's header prefix carries no non-pure capability annotation.
// local
fn xal_t15_lrec_pure_p(pre: Val) -> bool {
    let rest = if (pairp(pre) && al_truthy(&(xal_arrow_sym_p(head(pre)))) && pairp(tail(pre))) {
        tail(tail(pre))
    } else {
        pre
    };
    if rest.is_none() {
        true
    } else {
        let cv = xal_parse_fn_cap_spec(head(rest));
        ((!cv.is_none()) && al_eq(al_at(cv, 0), sym("pure")))
    }
}

/// Builds implicit `(requires (__xal_t18_rec 'sname p))` clauses for refined-field record parameters.
// local
fn xal_t15_ref_rec_reqs(ps: Val, rc: Val, acc: Val) -> Val {
    if (!pairp(ps)) {
        reverse(acc)
    } else if (pairp(head(ps)) && symbolp(head(head(ps))) && pairp(tail(head(ps)))) {
        let sn = xal_t15_ty_rec(head(tail(head(ps))), rc);
        if (stringp(sn) && al_truthy(&(xal_t15_refined_fields_p(al_at((al_at(rc, 1)).get(sn), 2), rc)))) {
            xal_t15_ref_rec_reqs(tail(ps), rc, cons(
                vec![
                    sym("requires"),
                    vec![sym("__xal_t18_rec"), vec![sym("quote"), string_to_symbol(sn)], head(head(ps))]
                ],
                acc
            ))
        } else {
            xal_t15_ref_rec_reqs(tail(ps), rc, acc)
        }
    } else {
        xal_t15_ref_rec_reqs(tail(ps), rc, acc)
    }
}

/// True when a refined-field record shape appears anywhere inside `ty`.
// local
fn xal_t15_contains_ref_rec_p(ty: Val, rc: Val) -> bool {
    if symbolp(ty) {
        let sn = xal_t15_ty_rec(ty, rc);
        if stringp(sn) {
            xal_t15_refined_fields_p(al_at((al_at(rc, 1)).get(sn), 2), rc)
        } else {
            None
        }
    } else if pairp(ty) {
        al_or(xal_t15_contains_ref_rec_p(head(ty), rc), || xal_t15_contains_ref_rec_p(tail(ty), rc))
    } else {
        None
    }
}

/// Returns an error if a refined-field record appears nested inside a compound param or return type.
// local
fn xal_t15_nested_ref_rec_err(ps: Val, rt: Val, rc: Val) -> Val {
    if (pairp(rt) && al_truthy(&(xal_t15_contains_ref_rec_p(rt, rc)))) {
        concat("Unmodelled record operation: refined record nested inside compound type ", format_sexp(rt))
    } else if (!pairp(ps)) {
        None
    } else if (pairp(head(ps)) &&
        pairp(tail(head(ps))) &&
        pairp(head(tail(head(ps)))) &&
        al_truthy(&(xal_t15_contains_ref_rec_p(head(tail(head(ps))), rc)))) {
        concat("Unmodelled record operation: refined record nested inside compound type ", format_sexp(head(tail(head(ps)))))
    } else {
        xal_t15_nested_ref_rec_err(tail(ps), None, rc)
    }
}

/// Check one def's record operations and attach refined-record boundary contracts for Wave-T18D.
// local
fn xal_t15_lrec_def(f: Val, rc: Val, sigs: Val) -> Val {
    if (!(al_truthy(&(xal_proper_list_p(f))) &&
        (xal_proper_list_len(f) >= 4) &&
        al_truthy(&(xal_proper_list_p(nth(2, f)))))) {
        cons(true, f)
    } else {
        let ps = nth(2, f);
        let sp = xal_t15_split_tail(tail(tail(tail(f))));
        let rt = if (pairp(head(sp)) && al_truthy(&(xal_arrow_sym_p(head(head(sp)))))) {
            head(tail(head(sp)))
        } else {
            None
        };
        let rk = xal_t15_ty_rec(rt, rc);
        let nerr = xal_t15_nested_ref_rec_err(ps, rt, rc);
        let vars = xal_t15_lbind_params(ps, rc, map_put(HashMap::new(), " sigs", sigs));
        let bad = (if nerr.is_none() { xal_t15_lchk_list(tail(sp), vars, rc) } else { nerr });
        let tail_2 = xal_t15_last_form(tail(sp));
        let bad2 = if (bad.is_none() && stringp(rk)) {
            xal_t15_lchk_into(tail_2, rk, vars, rc, None)
        } else {
            bad
        };
        if (!bad2.is_none()) {
            cons(None, bad2)
        } else {
            let reqs = if al_truthy(&(xal_t15_lrec_pure_p(head(sp)))) {
                xal_t15_ref_rec_reqs(ps, rc, None)
            } else {
                None
            };
            let ens = if (stringp(rk) && al_truthy(&(xal_t15_refined_fields_p(al_at((al_at(rc, 1)).get(rk), 2), rc)))) {
                vec![
                    vec![
                        sym("ensures"),
                        vec![sym("__xal_t18_rec"), vec![sym("quote"), string_to_symbol(rk)], sym("result")]
                    ]
                ]
            } else {
                None
            };
            let cforms = xal_append_fast(reqs, ens);
            if cforms.is_none() {
                cons(true, f)
            } else {
                cons(
                    true,
                    xal_append_fast(
                        vec![head(f), head(tail(f)), ps],
                        xal_append_fast(head(sp), xal_append_fast(cforms, tail(sp)))
                    )
                )
            }
        }
    }
}

/// Record return shapes of every def (impl and trait members included), by lowercased name.
// local
fn xal_t15_lsigs(forms: Val, rc: Val, acc: Val) -> Val {
    if forms.is_none() {
        acc
    } else {
        let f = head(forms);
        xal_t15_lsigs(tail(forms), rc, (if (pairp(f) && al_truthy(&(xal_t15c_def_head_p(head(f))))) { xal_t15_lsig_one(f, rc, acc) } else { (if (pairp(f) &&
            al_truthy(&(member(head(f), vec![sym("impl"), sym("trait")]))) &&
            al_truthy(&(xal_proper_list_p(f)))) { xal_t15_lsigs(tail(f), rc, acc) } else { acc }) }))
    }
}

/// Record one def's return shape.
// local
fn xal_t15_lsig_one(f: Val, rc: Val, acc: Val) -> Val {
    if (!(al_truthy(&(xal_proper_list_p(f))) && (xal_proper_list_len(f) >= 4))) {
        acc
    } else {
        let sp = xal_t15_split_tail(tail(tail(tail(f))));
        let rt = if (pairp(head(sp)) && al_truthy(&(xal_arrow_sym_p(head(head(sp)))))) {
            head(tail(head(sp)))
        } else {
            None
        };
        let rk = xal_t15_ty_rec(rt, rc);
        let nm = (if pairp(head(tail(f))) { head(head(tail(f))) } else { head(tail(f)) });
        if (stringp(rk) && symbolp(nm) && (!nm.is_none())) {
            map_put(acc, string_downcase(nm.to_string()), rk)
        } else {
            acc
        }
    }
}

/// Last form of a list.
// local
fn xal_t15_last_form(xs: Val) -> Val {
    if (!pairp(xs)) {
        None
    } else if tail(xs).is_none() {
        head(xs)
    } else {
        xal_t15_last_form(tail(xs))
    }
}

/// Check and annotate every def, impl member and trait default method.
// local
fn xal_t15_lrec_forms(forms: Val, rc: Val, sigs: Val, acc: Val) -> Val {
    if forms.is_none() {
        cons(true, reverse(acc))
    } else {
        let f = head(forms);
        if (pairp(f) && al_truthy(&(xal_t15c_def_head_p(head(f))))) {
            xal_let_ok(
                (nf(xal_t15_lrec_def(f, rc, sigs)))(),
                xal_t15_lrec_forms(tail(forms), rc, sigs, cons(nf, acc))
            )
        } else if (pairp(f) &&
            al_truthy(&(member(head(f), vec![sym("impl"), sym("trait")]))) &&
            al_truthy(&(xal_proper_list_p(f)))) {
            xal_let_ok(
                (ms(xal_t15_lrec_members(tail(f), rc, sigs, None)))(),
                xal_t15_lrec_forms(tail(forms), rc, sigs, cons(cons(head(f), ms), acc))
            )
        } else if (pairp(f) &&
            al_truthy(&(member(head(f), vec![sym("struct"), sym("data"), sym("defstruct")]))) &&
            al_truthy(&(xal_proper_list_p(f))) &&
            al_truthy(&(xal_t15_contains_ref_rec_p(tail(tail(f)), rc)))) {
            cons(
                None,
                concat("Unmodelled record operation: refined record inside ", head(f).to_string(), " declaration")
            )
        } else {
            xal_t15_lrec_forms(tail(forms), rc, sigs, cons(f, acc))
        }
    }
}

/// Defs among impl or trait members.
// local
fn xal_t15_lrec_members(ms: Val, rc: Val, sigs: Val, acc: Val) -> Val {
    if (!pairp(ms)) {
        cons(true, reverse(acc))
    } else if (pairp(head(ms)) && al_truthy(&(xal_t15c_def_head_p(head(head(ms)))))) {
        xal_let_ok(
            (nf(xal_t15_lrec_def(head(ms), rc, sigs)))(),
            xal_t15_lrec_members(tail(ms), rc, sigs, cons(nf, acc))
        )
    } else {
        xal_t15_lrec_members(tail(ms), rc, sigs, cons(head(ms), acc))
    }
}

/// Program-level presence test (quoted data excluded).
// local
fn xal_t15_lrec_present_p(forms: Val) -> bool {
    xal_t15_find_rec_form(xal_t15_lstrip(forms))
}

/// A program with quoted data removed.
// local
fn xal_t15_lstrip(e: Val) -> Val {
    if (!pairp(e)) {
        e
    } else if al_eq(head(e), sym("quote")) {
        None
    } else {
        cons(xal_t15_lstrip(head(e)), xal_t15_lstrip(tail(e)))
    }
}

/// True when the program defines a function named `record`.
// local
fn xal_t15_ldefines_record_p(forms: Val) -> bool {
    if forms.is_none() {
        None
    } else if (pairp(head(forms)) &&
        al_truthy(&(xal_t15c_def_head_p(head(head(forms))))) &&
        pairp(tail(head(forms))) &&
        al_truthy(&(xal_t15_is(if pairp(head(tail(head(forms)))) {
            head(head(tail(head(forms))))
        } else {
            head(tail(head(forms)))
        }, "record")))) {
        true
    } else {
        xal_t15_ldefines_record_p(tail(forms))
    }
}

/// Wave-T15 record pass for alien-lean: canonical shapes, `__xal_rec_<h>` boundary types guarded by the emitted
/// `aIsRec_<h>` predicates, checked record operations and refinement contracts. Returns `(cons t (vec forms
/// lean-text rec-reg))`.
pub fn xal_t15_records(forms: Val) -> Val {
    if (!al_truthy(&(xal_t15_lrec_present_p(forms)))) {
        cons(true, vec![forms, "", HashMap::new()])
    } else if al_truthy(&(xal_t15_ldefines_record_p(forms))) {
        cons(None, "Unmodelled record operation: a function named record shadows the record type head")
    } else if (!((xal_t15_find_sym(vec![forms], "__xal_rec_")).is_none())) {
        cons(
            None,
            concat("Reserved extractor name is not allowed in source: ", (xal_t15_find_sym(vec![forms], "__xal_rec_")).to_string())
        )
    } else if (!xal_t15_generic_rec_alias(forms).is_none()) {
        cons(
            None,
            concat("Unmodelled record operation: generic record alias ", xal_t15_generic_rec_alias(forms).to_string())
        )
    } else {
        let aliases = xal_t15_collect_aliases(forms, HashMap::new());
        let ra = xal_t15_reg_aliases(map_keys(aliases), xal_t15_rctx(HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new(), aliases, None));
        if (al_at(ra, 0)).is_none() {
            cons(None, al_at(ra, 1))
        } else {
            let tr = xal_t15_rw_types(forms, al_at(ra, 2));
            if (al_at(tr, 0)).is_none() {
                cons(None, al_at(tr, 1))
            } else {
                xal_let_ok(
                    (nf(xal_t15_lrec_forms(al_at(tr, 1), al_at(tr, 2), xal_t15_lsigs(al_at(tr, 1), al_at(tr, 2), HashMap::new()), None)))(txt(xal_t15_rec_preds(al_at(tr, 2)))),
                    cons(true, vec![nf, txt, al_at(al_at(tr, 2), 1)])
                )
            }
        }
    }
}

/// Wave-T15 A+B: a structural record written as an impl target position fails with the compiler's diagnostic,
/// for single-parameter (Wave-T9C) traits as well as Wave-T15 ones, before any trait pass reads the impl.
pub fn xal_t15_rec_impl_err(forms: Val) -> Val {
    if (!pairp(forms)) {
        None
    } else if (pairp(head(forms)) && al_eq(head(head(forms)), sym("impl")) && pairp(tail(head(forms)))) {
        let f = head(forms);
        let hdr = (if al_truthy(&(xal_t15_pimpl_p(f))) { nth(2, f) } else { head(tail(f)) });
        if (pairp(hdr) && al_truthy(&(xal_t15_rec_target_p(tail(hdr))))) {
            "Impl error: a structural record type cannot be an impl target; wrap it in a struct"
        } else {
            xal_t15_rec_impl_err(tail(forms))
        }
    } else {
        xal_t15_rec_impl_err(tail(forms))
    }
}

/// True when some position of an impl target tuple is a `(record ...)` / `(!record ...)` form.
// local
fn xal_t15_rec_target_p(ts: Val) -> bool {
    if (!pairp(ts)) {
        None
    } else if al_truthy(&(xal_t15_rec_form_p(head(ts)))) {
        true
    } else {
        xal_t15_rec_target_p(tail(ts))
    }
}

/// Wave-T15 desugar for alien-lean, run before the Wave-T9C pass: reserved-name checks, traits, then records.
/// Returns `(cons t (cons forms record-predicate-lean-text))`.
pub fn xal_t15_desugar(forms: Val) -> Val {
    let sp = xal_t15_space_decls(forms);
    let rs = xal_t15_find_sym(vec![forms], "__xt15_");
    let rr = xal_t15_find_sym(vec![forms], "__xal_rec");
    if (!sp.is_none()) {
        xal_t15_space_err(sp)
    } else if (!rs.is_none()) {
        cons(None, concat("Trait error: symbol ", rs.to_string(), " uses the reserved __xt15_ namespace"))
    } else if (!rr.is_none()) {
        cons(None, concat("Reserved extractor name is not allowed in source: ", rr.to_string()))
    } else if (!xal_t15_rec_impl_err(forms).is_none()) {
        cons(None, xal_t15_rec_impl_err(forms))
    } else {
        xal_let_ok(tf(xal_t15_traits(forms))(), xal_t15_records(tf))
    }
}

