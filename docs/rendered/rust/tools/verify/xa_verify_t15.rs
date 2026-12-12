// [Alien pure view (rust) | 332 fns, 0 structs | 0 effectful]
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
fn xan_t15_is(x: Val, name: String) -> bool {
    (symbolp(x) && ((!x.is_none()) && (string_downcase(x.to_string()) == name)))
}

/// Keyword symbol (`:host`, `:where`, `:type`, `:opt`).
pub fn xan_t15_kw_p(x: Val) -> bool {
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
pub fn xan_t15_space_sym_p(x: Val) -> bool {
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
fn xan_t15_space_err(x: Val) -> Val {
    cons(
        None,
        concat("Type error: type name |", x.to_string(), "| is reserved: names may not start with a space")
    )
}

/// Prefix of every synthesized record struct; user source may never spell it.
pub fn xan_t15_rec_pfx() -> Val {
    "__xan_rec_"
}

/// Hex digit of a nibble.
// local
fn xan_t15_hexd(v: i64) -> String {
    (&"0123456789abcdef"[v..al_wrap((v + 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
}

/// FNV-1a-32 of a string, over its bytes.
// local
fn xan_t15_fnv_loop(s: String, i: i64, h: i64) -> i64 {
    if (i >= s.len()) {
        h
    } else {
        xan_t15_fnv_loop(s, al_wrap((i + 1)), (al_wrap(((h ^ al_at(s, i)) * 16777619)) & 4294967295))
    }
}

/// Eight lowercase hex digits of FNV-1a-32 (the design's content-derived record name).
pub fn xan_t15_fnv32_hex(s: String) -> String {
    xan_t15_hex8(xan_t15_fnv_loop(s, 0, 2166136261), 7, "")
}

/// Format the low 32 bits of `h` as eight hex digits.
// local
fn xan_t15_hex8(h: i64, i: i64, acc: String) -> String {
    if (i < 0) {
        acc
    } else {
        xan_t15_hex8((h >> 4), al_wrap((i - 1)), concat(xan_t15_hexd((h & 15)), acc))
    }
}

/// Shallow walk: does any subterm satisfy a symbol predicate keyed by name? Quoted data is skipped.
// local
fn xan_t15_find_sym(stk: Val, needle: String) -> Val {
    if stk.is_none() {
        None
    } else if pairp(head(stk)) {
        if al_eq(head(head(stk)), sym("quote")) {
            xan_t15_find_sym(tail(stk), needle)
        } else {
            xan_t15_find_sym(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), needle)
        }
    } else if (symbolp(head(stk)) &&
        (!head(stk).is_none()) &&
        al_truthy(&(xan_str_contains_p(string_downcase(head(stk).to_string()), needle)))) {
        head(stk)
    } else {
        xan_t15_find_sym(tail(stk), needle)
    }
}

/// Recognize a `(record ...)` / `(!record ...)` type form.
pub fn xan_t15_rec_form_p(x: Val) -> bool {
    if pairp(x) {
        if al_truthy(&(xan_proper_list_p(x))) {
            al_or(xan_t15_is(head(x), "record"), || xan_t15_is(head(x), "!record"))
        } else {
            None
        }
    } else {
        None
    }
}

/// Most record types one annotation may nest (design 4.1).
// local
fn xan_t15_rec_depth_cap() -> Val {
    16
}

/// Record context: #(ralias reg canon refs aliases defs) where `ralias` maps a record alias to its struct name,
/// `reg` a struct name to its record info, `canon` a canonical text to its struct name, `refs` a refined alias to
/// `(base binder preds)`, `aliases` every plain alias to its body and `defs` the names the program defines.
// local
fn xan_t15_rctx(ralias: Val, reg: Val, canon: Val, refs: Val, aliases: Val, defs: Val) -> Val {
    vec![ralias, reg, canon, refs, aliases, defs]
}

/// Record info: #(sname closed fields) with fields `#(key-lc req type idx nullable preds)` sorted by key.
// local
fn xan_t15_rinfo(sname: Val, closed: Val, fields: Val) -> Val {
    vec![sname, closed, fields]
}

/// Value-field name of record field `idx`.
// local
fn xan_t15_kfield(idx: i64) -> String {
    concat("k", idx.to_string())
}

/// Presence-flag field name of optional record field `idx`.
// local
fn xan_t15_hfield(idx: i64) -> String {
    concat("h", idx.to_string())
}

/// Accessor or updater symbol of a synthesized record struct.
pub fn xan_t15_rec_op(sname: String, op: String) -> Val {
    string_to_symbol(concat(string_downcase(sname), "-", op))
}

/// Refinement shape of a type: `(Base binder pred ...)` with a symbol binder, returned as `(base binder preds)`.
// local
fn xan_t15_refine_shape(ty: Val) -> Val {
    if (pairp(ty) &&
        al_truthy(&(xan_proper_list_p(ty))) &&
        (xan_proper_list_len(ty) >= 3) &&
        symbolp(head(ty)) &&
        al_truthy(&(xan_name_sym_p(head(tail(ty))))) &&
        (!al_truthy(&(xan_t15_kw_p(head(tail(ty)))))) &&
        pairp(nth(2, ty))) {
        vec![head(ty), head(tail(ty)), tail(tail(ty))]
    } else {
        None
    }
}

/// Resolve a field type to `(base preds)` through refined aliases (chains included, depth-capped); preds are
/// already instantiated over the binder symbol `p` returned alongside: `(base binder preds)`.
// local
fn xan_t15_field_refine(ty: Val, refs: Val, aliases: Val, depth: i64) -> Val {
    if (depth > 32) {
        None
    } else if (symbolp(ty) && (!ty.is_none()) && aliases.contains_key(string_downcase(ty.to_string()))) {
        let r = xan_t18_rec_follow_refine(ty, aliases, 0);
        if r.is_none() {
            None
        } else {
            xan_t15_refine_merge(r, refs, aliases, depth)
        }
    } else {
        let r = xan_t15_refine_shape(ty);
        if r.is_none() {
            None
        } else {
            xan_t15_refine_merge(r, refs, aliases, depth)
        }
    }
}

/// Combine one refinement layer with the layers of its base alias, renaming the base's binder to ours.
// local
fn xan_t15_refine_merge(r: Val, refs: Val, aliases: Val, depth: i64) -> Val {
    let inner = xan_t15_field_refine(head(r), refs, aliases, al_wrap((depth + 1)));
    if inner.is_none() {
        r
    } else {
        vec![
            head(inner),
            head(tail(r)),
            xan_append_fast(xan_t15_subst_sym_list(nth(2, inner), head(tail(inner)), head(tail(r))), nth(2, r))
        ]
    }
}

/// Substitute a symbol by a term in every form of a list (quoted data untouched).
pub fn xan_t15_subst_sym_list(xs: Val, from: Val, to: Val) -> Val {
    if (!pairp(xs)) {
        xs
    } else {
        cons(xan_t15_subst_sym(head(xs), from, to), xan_t15_subst_sym_list(tail(xs), from, to))
    }
}

/// Substitute a symbol by a term in one form, leaving quoted data and shadowed `let`/`let*` scopes untouched.
pub fn xan_t15_subst_sym(e: Val, from: Val, to: Val) -> Val {
    xan_t12_subst_pred(e, from, to)
}

/// True when a type (through plain aliases) contains a record anywhere below a container head (a quoted singleton
/// symbol `'circle` is a literal, never a type reference, even when it case-folds to an alias name).
// local
fn xan_t15_nested_rec_p(ty: Val, rc: Val, top: bool, depth: i64) -> bool {
    if (depth > 64) {
        true
    } else if al_truthy(&(xan_t15_rec_form_p(ty))) {
        (!al_truthy(&(top)))
    } else if (symbolp(ty) && (!ty.is_none())) {
        let s = string_downcase(ty.to_string());
        if ((!al_truthy(&(top))) && (al_at(rc, 0)).contains_key(s)) {
            true
        } else {
            (if (!al_truthy(&(top))) { string_eq_at(s, 0, xan_t15_rec_pfx()) } else { None })
        }
    } else if (pairp(ty) && al_eq(head(ty), sym("quote"))) {
        None
    } else if (pairp(ty) && al_truthy(&(xan_proper_list_p(ty)))) {
        xan_t15_nested_rec_list_p(tail(ty), rc, depth)
    } else {
        None
    }
}

/// xan-t15-nested-rec-p over the arguments of a container type.
// local
fn xan_t15_nested_rec_list_p(xs: Val, rc: Val, depth: i64) -> bool {
    if (!pairp(xs)) {
        None
    } else if al_truthy(&(xan_t15_nested_rec_p(head(xs), rc, None, al_wrap((depth + 1))))) {
        true
    } else {
        xan_t15_nested_rec_list_p(tail(xs), rc, depth)
    }
}

/// Wave-T12 features below a container inside a record field (refined aliases, singleton unions, length variables)
/// are beyond the direct-field boundary of design 4.7 and fail closed.
// local
fn xan_t15_nested_t12_p(ty: Val, aliases: Val, top: bool, depth: i64) -> bool {
    if (depth > 64) {
        true
    } else if (symbolp(ty) && (!ty.is_none())) {
        ((!al_truthy(&(top))) && (!((xan_t18_rec_follow_refine(ty, aliases, 0)).is_none())))
    } else if (!(pairp(ty) && al_truthy(&(xan_proper_list_p(ty))))) {
        None
    } else if al_eq(head(ty), sym("quote")) {
        (!al_truthy(&(top)))
    } else if ((!al_truthy(&(top))) && (!xan_t15_refine_shape(ty).is_none())) {
        true
    } else if (al_truthy(&(xan_t15_is(head(ty), "vec"))) &&
        (xan_proper_list_len(ty) == 3) &&
        symbolp(nth(2, ty))) {
        true
    } else if al_truthy(&(xan_t15_is(head(ty), "or"))) {
        xan_t15_nested_t12_list_p(tail(ty), aliases, top, depth)
    } else {
        xan_t15_nested_t12_list_p(tail(ty), aliases, None, depth)
    }
}

/// xan-t15-nested-t12-p over a list of type arguments.
// local
fn xan_t15_nested_t12_list_p(xs: Val, aliases: Val, top: bool, depth: i64) -> bool {
    if (!pairp(xs)) {
        None
    } else if al_truthy(&(xan_t15_nested_t12_p(head(xs), aliases, top, al_wrap((depth + 1))))) {
        true
    } else {
        xan_t15_nested_t12_list_p(tail(xs), aliases, top, depth)
    }
}

/// Parse the fields of a record form into `#(key-lc req raw-type)` triples plus the openness flag, or an error.
// local
fn xan_t15_parse_fields(fs: Val, seen: HashMap<String, bool>, acc: Val) -> Val {
    if fs.is_none() {
        cons(true, cons(true, reverse(acc)))
    } else if al_truthy(&(xan_t15_is(head(fs), "&open"))) {
        if tail(fs).is_none() {
            cons(true, cons(None, reverse(acc)))
        } else if (pairp(tail(fs)) &&
            tail(tail(fs)).is_none() &&
            symbolp(head(tail(fs))) &&
            (!al_truthy(&(xan_t15_kw_p(head(tail(fs))))))) {
            cons(None, concat("Unmodelled record operation: row variable ", head(tail(fs)).to_string()))
        } else {
            cons(None, "Type error: &open must end a record type")
        }
    } else {
        let f = head(fs);
        if (!(pairp(f) && al_truthy(&(xan_proper_list_p(f))))) {
            cons(
                None,
                concat("Type error: malformed record field ", format_sexp(f), ", expected (:key T) or (:key :opt T)")
            )
        } else if (!al_truthy(&(xan_t15_kw_p(head(f))))) {
            cons(None, concat("Type error: record key must be a keyword symbol, got ", format_sexp(head(f))))
        } else if (!(((xan_proper_list_len(f) == 2) && (!al_truthy(&(xan_t15_kw_p(head(tail(f))))))) ||
            ((xan_proper_list_len(f) == 3) &&
                al_truthy(&(xan_t15_is(head(tail(f)), ":opt"))) &&
                (!(al_truthy(&(xan_t15_kw_p(nth(2, f))))))))) {
            cons(
                None,
                concat("Type error: malformed record field ", format_sexp(f), ", expected (:key T) or (:key :opt T)")
            )
        } else if seen.contains_key(string_downcase(head(f).to_string())) {
            cons(None, concat("Type error: duplicate record key ", string_downcase(head(f).to_string())))
        } else {
            xan_t15_parse_fields(tail(fs), map_put(seen, string_downcase(head(f).to_string()), true), cons(
                vec![
                    string_downcase(head(f).to_string()),
                    (xan_proper_list_len(f) == 2),
                    (if (xan_proper_list_len(f) == 2) { head(tail(f)) } else { nth(2, f) })
                ],
                acc
            ))
        }
    }
}

/// Insert one parsed field into a key-sorted list.
// local
fn xan_t15_ins_field(f: Val, xs: Val) -> Val {
    if xs.is_none() {
        vec![f]
    } else if al_truthy(&(xan_t15_str_lt(al_at(f, 0), al_at(head(xs), 0), 0))) {
        cons(f, xs)
    } else {
        cons(head(xs), xan_t15_ins_field(f, tail(xs)))
    }
}

/// Bytewise string order (shorter prefix first), the canonical key order.
pub fn xan_t15_str_lt(a: String, b: String, i: i64) -> bool {
    if (i >= b.len()) {
        None
    } else if (i >= a.len()) {
        true
    } else if (al_at(a, i) < al_at(b, i)) {
        true
    } else if (al_at(a, i) > al_at(b, i)) {
        None
    } else {
        xan_t15_str_lt(a, b, al_wrap((i + 1)))
    }
}

/// Sort parsed fields by key.
// local
fn xan_t15_sort_fields(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else {
        xan_t15_sort_fields(tail(xs), xan_t15_ins_field(head(xs), acc))
    }
}

/// True when a type admits nil, so an optional key of that type needs its presence flag to tell absent from nil.
// local
fn xan_t15_nullable_p(ty: Val) -> bool {
    if ty.is_none() {
        true
    } else {
        al_or(
            xan_t15_is(ty, "any"),
            || al_or(
                xan_t15_is(ty, "nil"),
                || if pairp(ty) {
                    al_or(
                        xan_t15_is(head(ty), "?"),
                        || if al_truthy(&(xan_t15_is(head(ty), "or"))) {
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
pub fn xan_t15_canon_rec(r: Val, rc: Val, depth: i64) -> Val {
    if (depth > xan_t15_rec_depth_cap()) {
        vec![None, "Type error: record type nests deeper than 16 levels", rc]
    } else {
        let pf = xan_t15_parse_fields(tail(r), HashMap::new(), None);
        if head(pf).is_none() {
            vec![None, tail(pf), rc]
        } else {
            let fr = xan_t15_canon_fields(xan_t15_sort_fields(tail(tail(pf)), None), rc, depth, 0, None);
            if (al_at(fr, 0)).is_none() {
                fr
            } else {
                xan_t15_register(head(tail(pf)), al_at(fr, 1), al_at(fr, 2))
            }
        }
    }
}

/// True when a canonical field type names a registered record shape any of whose fields (recursively) is refined.
pub fn xan_t15_refined_rec_p(ty: Val, rc: Val) -> bool {
    let ri = if (symbolp(ty) && (!ty.is_none())) {
        al_map_get_or(al_at(rc, 1), string_downcase(ty.to_string()), None)
    } else {
        None
    };
    (if (!ri.is_none()) { xan_t15_refined_fields_p(al_at(ri, 2), rc) } else { None })
}

/// True when some field carries refinement predicates or is itself a refined nested record.
// local
fn xan_t15_refined_fields_p(fs: Val, rc: Val) -> bool {
    if fs.is_none() {
        None
    } else if (!((al_at(head(fs), 5)).is_none())) {
        true
    } else if al_truthy(&(xan_t15_refined_rec_p(al_at(head(fs), 2), rc))) {
        true
    } else {
        xan_t15_refined_fields_p(tail(fs), rc)
    }
}

/// Canonicalize each sorted field: nested records become their struct names, refined field types are reduced to
/// their base with the predicates kept, and fail-closed shapes are rejected. Returns `(vec ok fields-or-err rc)`.
// local
fn xan_t15_canon_fields(fs: Val, rc: Val, depth: i64, idx: i64, acc: Val) -> Val {
    if fs.is_none() {
        vec![true, reverse(acc), rc]
    } else {
        let f = head(fs);
        let raw = al_at(f, 2);
        let aliases = al_at(rc, 4);
        let rr = xan_t15_canon_ftype(raw, rc, depth);
        if (al_at(rr, 0)).is_none() {
            rr
        } else if al_truthy(&(xan_t15_nested_rec_p(al_at(rr, 1), al_at(rr, 2), true, 0))) {
            vec![
                None,
                concat("Unmodelled record operation: record nested inside a container in field ", al_at(f, 0)),
                rc
            ]
        } else if al_truthy(&(xan_t15_nested_t12_p(raw, aliases, true, 0))) {
            vec![
                None,
                concat("Unmodelled record operation: Wave-T12 type nested inside record field ", al_at(f, 0)),
                rc
            ]
        } else if al_truthy(&(xan_t15_refined_rec_p(al_at(rr, 1), al_at(rr, 2)))) {
            vec![
                None,
                concat("Unmodelled record operation: record with refined fields nested in record field ", al_at(f, 0)),
                rc
            ]
        } else {
            let ref_ = xan_t15_field_refine(raw, al_at(rc, 3), aliases, 0);
            let ty = (if ref_.is_none() { al_at(rr, 1) } else { head(ref_) });
            let preds = if ref_.is_none() {
                None
            } else {
                xan_t15_subst_sym_list(nth(2, ref_), head(tail(ref_)), sym("__xan_fld"))
            };
            xan_t15_canon_fields(tail(fs), al_at(rr, 2), depth, al_wrap((idx + 1)), cons(vec![al_at(f, 0), al_at(f, 1), ty, idx, xan_t15_nullable_p(ty), preds], acc))
        }
    }
}

/// Canonicalize one field type: a direct record form or record alias becomes its struct name.
// local
fn xan_t15_canon_ftype(raw: Val, rc: Val, depth: i64) -> Val {
    if al_truthy(&(xan_t15_rec_form_p(raw))) {
        xan_t15_canon_rec(raw, rc, al_wrap((depth + 1)))
    } else if (symbolp(raw) &&
        (!raw.is_none()) &&
        (al_at(rc, 0)).contains_key(string_downcase(raw.to_string()))) {
        vec![true, string_to_symbol((al_at(rc, 0)).get(string_downcase(raw.to_string()))), rc]
    } else if (pairp(raw) &&
        al_truthy(&(xan_proper_list_p(raw))) &&
        al_truthy(&(xan_t15_find_rec_form(vec![raw])))) {
        vec![None, "Unmodelled record operation: record nested inside a container", rc]
    } else {
        vec![true, raw, rc]
    }
}

/// True when a record form occurs anywhere inside a type.
// local
fn xan_t15_find_rec_form(stk: Val) -> bool {
    if stk.is_none() {
        None
    } else if al_truthy(&(xan_t15_rec_form_p(head(stk)))) {
        true
    } else if pairp(head(stk)) {
        xan_t15_find_rec_form(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))))
    } else {
        xan_t15_find_rec_form(tail(stk))
    }
}

/// Canonical text of a canonicalized field list (keys sorted, base types, refinement predicates included).
// local
fn xan_t15_canon_text(closed: bool, fs: Val) -> String {
    format_sexp(
        cons(
            sym("record"),
            xan_t15_canon_text_fields(fs, (if al_truthy(&(closed)) { None } else { vec![sym("&open")] }))
        )
    )
}

/// Field part of xan-t15-canon-text.
// local
fn xan_t15_canon_text_fields(fs: Val, tail_2: Val) -> Val {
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
            xan_t15_canon_text_fields(tail(fs), tail_2)
        )
    }
}

/// Register a canonical shape under its content-derived struct name (a `_N` suffix resolves hash collisions).
// local
fn xan_t15_register(closed: bool, fs: Val, rc: Val) -> Val {
    let txt = xan_t15_canon_text(closed, fs);
    if (al_at(rc, 2)).contains_key(txt) {
        vec![true, (al_at(rc, 2)).get(txt), rc]
    } else {
        let nm = xan_t15_fresh_name(concat(xan_t15_rec_pfx(), xan_t15_fnv32_hex(txt)), al_at(rc, 1), 1);
        vec![
            true,
            nm,
            xan_t15_rctx(al_at(rc, 0), map_put(al_at(rc, 1), nm, xan_t15_rinfo(nm, closed, fs)), map_put(al_at(rc, 2), txt, nm), al_at(rc, 3), al_at(rc, 4), al_at(rc, 5))
        ]
    }
}

/// First free struct name for a hash (the base, then `_2`, `_3`, ...).
// local
fn xan_t15_fresh_name(base: String, reg: Val, n: i64) -> String {
    let nm = (if (n == 1) { base } else { concat(base, "_", n.to_string()) });
    if reg.contains_key(nm) {
        xan_t15_fresh_name(base, reg, al_wrap((n + 1)))
    } else {
        nm
    }
}

/// Collect plain aliases and record aliases (`(type Name (record ...))`, possibly through other aliases).
// local
fn xan_t15_collect_aliases(forms: Val, aliases: Val) -> Val {
    if forms.is_none() {
        aliases
    } else if (pairp(head(forms)) &&
        al_eq(head(head(forms)), sym("type")) &&
        al_truthy(&(xan_proper_list_p(head(forms)))) &&
        (xan_proper_list_len(head(forms)) == 3) &&
        symbolp(head(tail(head(forms))))) {
        xan_t15_collect_aliases(tail(forms), map_put(aliases, string_downcase(head(tail(head(forms))).to_string()), nth(2, head(forms))))
    } else {
        xan_t15_collect_aliases(tail(forms), aliases)
    }
}

/// Register every record alias, following alias-of-alias chains; generic record aliases fail closed.
// local
fn xan_t15_reg_aliases(ks: Val, rc: Val) -> Val {
    if ks.is_none() {
        vec![true, None, rc]
    } else {
        let r = xan_t15_alias_rec(head(ks), rc, 0);
        if (al_at(r, 0)).is_none() {
            r
        } else {
            xan_t15_reg_aliases(tail(ks), al_at(r, 2))
        }
    }
}

/// Resolve one alias: when it reaches a record, register the shape and map the alias to the struct.
// local
fn xan_t15_alias_rec(k: String, rc: Val, depth: i64) -> Val {
    let body = (al_at(rc, 4)).get(k);
    if (depth > 32) {
        vec![true, None, rc]
    } else if (al_at(rc, 0)).contains_key(k) {
        vec![true, (al_at(rc, 0)).get(k), rc]
    } else if al_truthy(&(xan_t15_rec_form_p(body))) {
        let r = xan_t15_canon_rec(body, rc, 0);
        if (al_at(r, 0)).is_none() {
            r
        } else {
            let rc2 = al_at(r, 2);
            vec![
                true,
                al_at(r, 1),
                xan_t15_rctx(map_put(al_at(rc2, 0), k, al_at(r, 1)), al_at(rc2, 1), al_at(rc2, 2), al_at(rc2, 3), al_at(rc2, 4), al_at(rc2, 5))
            ]
        }
    } else if (symbolp(body) &&
        (!body.is_none()) &&
        (al_at(rc, 4)).contains_key(string_downcase(body.to_string()))) {
        let r = xan_t15_alias_rec(string_downcase(body.to_string()), rc, al_wrap((depth + 1)));
        if ((al_at(r, 0)).is_none() || (al_at(r, 1)).is_none()) {
            r
        } else {
            let rc2 = al_at(r, 2);
            vec![
                true,
                al_at(r, 1),
                xan_t15_rctx(map_put(al_at(rc2, 0), k, al_at(r, 1)), al_at(rc2, 1), al_at(rc2, 2), al_at(rc2, 3), al_at(rc2, 4), al_at(rc2, 5))
            ]
        }
    } else {
        vec![true, None, rc]
    }
}

/// Generic record aliases `(type (Box a) (record ...))` are outside the modelled subset.
// local
fn xan_t15_generic_rec_alias(forms: Val) -> Val {
    if forms.is_none() {
        None
    } else if (pairp(head(forms)) &&
        al_eq(head(head(forms)), sym("type")) &&
        pairp(tail(head(forms))) &&
        pairp(head(tail(head(forms)))) &&
        al_truthy(&(xan_t15_find_rec_form(tail(tail(head(forms))))))) {
        head(head(tail(head(forms))))
    } else {
        xan_t15_generic_rec_alias(tail(forms))
    }
}

/// Rewrite every record type form of a program into its struct name (quoted data untouched). Returns
/// `(vec ok form-or-err rc)`.
pub fn xan_t15_rw_types(e: Val, rc: Val) -> Val {
    if al_truthy(&(xan_t15_rec_form_p(e))) {
        let r = xan_t15_canon_rec(e, rc, 0);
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
        let a = xan_t15_rw_types(head(e), rc);
        if (al_at(a, 0)).is_none() {
            a
        } else {
            let d = xan_t15_rw_types(tail(e), al_at(a, 2));
            if (al_at(d, 0)).is_none() {
                d
            } else {
                vec![true, cons(al_at(a, 1), al_at(d, 1)), al_at(d, 2)]
            }
        }
    }
}

/// Struct declaration of one record shape: a value field per key and a presence flag per optional key.
// local
fn xan_t15_struct_decl(ri: Val) -> Val {
    cons(
        sym("struct"),
        cons(
            string_to_symbol(al_at(ri, 0)),
            xan_t18_rec_open_struct_fields(ri, xan_t15_struct_fields(al_at(ri, 2), None))
        )
    )
}

/// Field list of xan-t15-struct-decl.
// local
fn xan_t15_struct_fields(fs: Val, acc: Val) -> Val {
    if fs.is_none() {
        reverse(acc)
    } else {
        let f = head(fs);
        let ty = if (al_truthy(&(al_at(f, 1))) || al_truthy(&(al_at(f, 4)))) {
            al_at(f, 2)
        } else {
            vec![sym("?"), al_at(f, 2)]
        };
        let a1 = cons(vec![string_to_symbol(xan_t15_kfield(al_at(f, 3))), ty], acc);
        xan_t15_struct_fields(tail(fs), if al_truthy(&(al_at(f, 1))) {
            a1
        } else {
            cons(vec![string_to_symbol(xan_t15_hfield(al_at(f, 3))), sym("bool")], a1)
        })
    }
}

/// Struct declarations of every registered shape, dependencies (nested shapes) first.
// local
fn xan_t15_struct_decls(rc: Val) -> Val {
    xan_t15_struct_decls_loop(map_keys(al_at(rc, 1)), rc, HashMap::new(), None)
}

/// Depth-first emission of shapes so a nested shape is declared before its container.
// local
fn xan_t15_struct_decls_loop(ks: Val, rc: Val, done: Val, acc: Val) -> Val {
    if ks.is_none() {
        reverse(acc)
    } else {
        let r = xan_t15_emit_shape(head(ks), rc, done, acc);
        xan_t15_struct_decls_loop(tail(ks), rc, head(r), tail(r))
    }
}

/// Emit one shape after the shapes its fields name.
// local
fn xan_t15_emit_shape(nm: String, rc: Val, done: Val, acc: Val) -> Val {
    if done.contains_key(nm) {
        cons(done, acc)
    } else {
        let ri = (al_at(rc, 1)).get(nm);
        let r = xan_t15_emit_deps(al_at(ri, 2), rc, map_put(done, nm, true), acc);
        cons(head(r), cons(xan_t15_struct_decl(ri), tail(r)))
    }
}

/// Emit the shapes named by a field list.
// local
fn xan_t15_emit_deps(fs: Val, rc: Val, done: Val, acc: Val) -> Val {
    if fs.is_none() {
        cons(done, acc)
    } else {
        let ty = al_at(head(fs), 2);
        if (symbolp(ty) && (!ty.is_none()) && (al_at(rc, 1)).contains_key(ty.to_string())) {
            let r = xan_t15_emit_shape(ty.to_string(), rc, done, acc);
            xan_t15_emit_deps(tail(fs), rc, head(r), tail(r))
        } else {
            xan_t15_emit_deps(tail(fs), rc, done, acc)
        }
    }
}

/// Struct name a (rewritten) type denotes when it is exactly a record, following record aliases.
pub fn xan_t15_ty_rec(ty: Val, rc: Val) -> Val {
    if (!(symbolp(ty) && (!ty.is_none()))) {
        None
    } else if (al_at(rc, 1)).contains_key(ty.to_string()) {
        ty.to_string()
    } else if (al_at(rc, 0)).contains_key(string_downcase(ty.to_string())) {
        (al_at(rc, 0)).get(string_downcase(ty.to_string()))
    } else {
        None
    }
}

/// Walker environment: #(vars rc sigs) where `vars` maps a bound name to its record kind (`'none` when bound but
/// not a record, `'clo` when bound to a closure result) and `sigs` maps a def or constructor name to
/// `(param-types ret-type)`.
// local
fn xan_t15_wenv(vars: Val, rc: Val, sigs: Val) -> Val {
    vec![vars, rc, sigs]
}

/// Look up a field of a record by key.
// local
fn xan_t15_field_of(ri: Val, k: String) -> Val {
    xan_t15_field_of_loop(al_at(ri, 2), k)
}

/// Loop of xan-t15-field-of.
// local
fn xan_t15_field_of_loop(fs: Val, k: String) -> Val {
    if fs.is_none() {
        None
    } else if (al_at(head(fs), 0) == k) {
        head(fs)
    } else {
        xan_t15_field_of_loop(tail(fs), k)
    }
}

/// Literal record key `(quote :k)`, case-folded, or nil.
// local
fn xan_t15_lit_key(k: Val) -> Val {
    if (pairp(k) &&
        al_eq(head(k), sym("quote")) &&
        pairp(tail(k)) &&
        tail(tail(k)).is_none() &&
        al_truthy(&(xan_t15_kw_p(head(tail(k)))))) {
        string_downcase(head(tail(k)).to_string())
    } else {
        None
    }
}

/// Walk result constructors: success `(vec t expr kind)` or failure `(vec nil msg nil)`.
// local
fn xan_t15_ok(e: Val, k: Val) -> Val {
    vec![true, e, k]
}

/// Failure result of the record walker.
// local
fn xan_t15_bad(msg: String) -> Val {
    vec![None, msg, None]
}

/// Rewrite a list of argument forms, each with no record context, returning `(vec ok exprs kinds)`.
// local
fn xan_t15_rw_args(xs: Val, wenv: Val, acc: Val, kacc: Val) -> Val {
    if (!pairp(xs)) {
        vec![true, reverse(acc), reverse(kacc)]
    } else {
        let r = xan_t15_rw_expr(head(xs), wenv, None);
        if (al_at(r, 0)).is_none() {
            r
        } else {
            xan_t15_rw_args(tail(xs), wenv, cons(al_at(r, 1), acc), cons(al_at(r, 2), kacc))
        }
    }
}

/// True when any kind in a list is a record (a record value escaping into an unmodelled position).
// local
fn xan_t15_any_rec_k(ks: Val) -> bool {
    if ks.is_none() {
        None
    } else if stringp(head(ks)) {
        true
    } else {
        xan_t15_any_rec_k(tail(ks))
    }
}

/// A map literal `(map ':k v ...)` with literal keyword keys.
// local
fn xan_t15_map_lit_p(e: Val) -> bool {
    if pairp(e) {
        if al_truthy(&(xan_proper_list_p(e))) {
            (if al_eq(head(e), sym("map")) { xan_t15_lit_pairs_p(tail(e)) } else { None })
        } else {
            None
        }
    } else {
        None
    }
}

/// Even list whose keys are literal keywords.
// local
fn xan_t15_lit_pairs_p(xs: Val) -> bool {
    if xs.is_none() {
        true
    } else if (pairp(xs) && pairp(tail(xs)) && (!xan_t15_lit_key(head(xs)).is_none())) {
        xan_t15_lit_pairs_p(tail(tail(xs)))
    } else {
        None
    }
}

/// Rewrite an expression expected to produce record `want` (a struct name or nil): a literal map becomes a checked
/// struct construction, anything else is rewritten normally.
pub fn xan_t15_rw_expr(e: Val, wenv: Val, want: Val) -> Val {
    if (stringp(want) && al_truthy(&(xan_t15_map_lit_p(e)))) {
        xan_t15_rw_lit(e, wenv, want)
    } else if symbolp(e) {
        let k = if ((!e.is_none()) && (al_at(wenv, 0)).contains_key(e)) {
            (al_at(wenv, 0)).get(e)
        } else {
            None
        };
        xan_t15_ok(e, (if (stringp(k) || al_eq(k, sym("clo"))) { k } else { None }))
    } else if (!(pairp(e) && al_truthy(&(xan_proper_list_p(e))))) {
        xan_t15_ok(e, None)
    } else if (!symbolp(head(e))) {
        let r = xan_t15_rw_args(e, wenv, None, None);
        if (al_at(r, 0)).is_none() {
            r
        } else if al_truthy(&(xan_t15_any_rec_k(al_at(r, 2)))) {
            xan_t15_bad("Unmodelled record operation: record value in a dynamic call")
        } else {
            xan_t15_ok(al_at(r, 1), None)
        }
    } else if al_eq(head(e), sym("quote")) {
        xan_t15_ok(e, None)
    } else {
        xan_t15_rw_form(e, wenv, want)
    }
}

/// Dispatch a symbol-headed form: binders, control flow, record operations, known calls and everything else.
// local
fn xan_t15_rw_form(e: Val, wenv: Val, want: Val) -> Val {
    let hd = head(e);
    if (al_at(wenv, 0)).contains_key(hd) {
        xan_t15_rw_generic(e, wenv)
    } else if al_truthy(&(member(hd, vec![sym("let"), sym("let*"), sym("par-let")]))) {
        xan_t15_rw_let(e, wenv, want)
    } else if al_truthy(&(member(hd, vec![sym("bind"), sym("mv-let"), sym("match"), sym("case")]))) {
        xan_t15_rw_scoped(e, wenv, want)
    } else if al_eq(hd, sym("lambda")) {
        xan_t15_rw_lambda(e, wenv)
    } else if al_truthy(&(member(hd, vec![sym("if"), sym("progn"), sym("when"), sym("unless")]))) {
        xan_t15_rw_ctl(e, wenv, want)
    } else if al_eq(hd, sym("cond")) {
        xan_t15_rw_cond(e, wenv, want)
    } else if al_truthy(&(member(hd, vec![sym("funcall"), sym("apply")]))) {
        let r = xan_t15_rw_generic(e, wenv);
        if (al_at(r, 0)).is_none() {
            r
        } else {
            xan_t15_ok(al_at(r, 1), sym("clo"))
        }
    } else if (al_truthy(&(xan_t15_rec_op_name_p(hd))) &&
        (!((al_at(wenv, 2)).contains_key(string_downcase(hd.to_string()))))) {
        xan_t15_rw_recop(e, wenv)
    } else if (al_at(wenv, 2)).contains_key(string_downcase(hd.to_string())) {
        xan_t15_rw_call(e, wenv)
    } else {
        xan_t15_rw_generic(e, wenv)
    }
}

/// Every name a binding pattern introduces (quoted data excluded); keywords, `t` and `nil` bind nothing.
pub fn xan_t15_pat_syms(p: Val, acc: Val) -> Val {
    if (symbolp(p) && (!p.is_none()) && (!(al_eq(p, true))) && (!al_truthy(&(xan_t15_kw_p(p))))) {
        cons(p, acc)
    } else if (!pairp(p)) {
        acc
    } else if al_eq(head(p), sym("quote")) {
        acc
    } else {
        xan_t15_pat_syms(tail(p), xan_t15_pat_syms(head(p), acc))
    }
}

/// Shadow every listed name (bound to a non-record local).
pub fn xan_t15_env_none(syms: Val, env: Val) -> Val {
    if syms.is_none() {
        env
    } else {
        xan_t15_env_none(tail(syms), map_put(env, head(syms), sym("none")))
    }
}

/// `bind` / `mv-let` / `match` / `case`: the producer or scrutinee keeps the outer scope, the names a binder or
/// pattern introduces shadow outer bindings in the bodies, and `case` datums are never rewritten.
// local
fn xan_t15_rw_scoped(e: Val, wenv: Val, want: Val) -> Val {
    if (!(pairp(tail(e)) && pairp(tail(tail(e))))) {
        xan_t15_rw_generic(e, wenv)
    } else if al_truthy(&(member(head(e), vec![sym("bind"), sym("mv-let")]))) {
        let pr = xan_t15_rw_expr(nth(2, e), wenv, None);
        if (al_at(pr, 0)).is_none() {
            pr
        } else if al_truthy(&(xan_t15_reck_p(al_at(pr, 2)))) {
            xan_t15_bad("Unmodelled record operation: record value in a bind producer")
        } else {
            let w2 = xan_t15_wenv(xan_t15_env_none(xan_t15_pat_syms(head(tail(e)), None), al_at(wenv, 0)), al_at(wenv, 1), al_at(wenv, 2));
            let r = xan_t15_rw_tails(tail(tail(tail(e))), w2, want, None, None, None);
            if (al_at(r, 0)).is_none() {
                r
            } else {
                xan_t15_ok(cons(head(e), cons(head(tail(e)), cons(al_at(pr, 1), al_at(r, 1)))), al_at(r, 2))
            }
        }
    } else {
        let sr = xan_t15_rw_expr(head(tail(e)), wenv, None);
        if (al_at(sr, 0)).is_none() {
            sr
        } else if (al_eq(head(e), sym("match")) &&
            stringp(al_at(sr, 2)) &&
            al_truthy(&(xan_t18a_t15_arms_p(tail(tail(e)))))) {
            xan_t18a_t15_match(e, sr, wenv, want)
        } else if al_truthy(&(xan_t15_reck_p(al_at(sr, 2)))) {
            xan_t15_bad("Unmodelled record operation: record value as a match or case scrutinee")
        } else {
            let r = xan_t15_rw_arms(tail(tail(e)), wenv, want, al_eq(head(e), sym("match")), None, None);
            if (al_at(r, 0)).is_none() {
                r
            } else {
                xan_t15_ok(cons(head(e), cons(al_at(sr, 1), al_at(r, 1))), xan_t15_join_kinds(al_at(r, 2)))
            }
        }
    }
}

/// Clauses of `match` (pattern names shadow) or `case` (datums kept verbatim); every body is a tail.
// local
fn xan_t15_rw_arms(cls: Val, wenv: Val, want: Val, pat: bool, acc: Val, ks: Val) -> Val {
    if (!pairp(cls)) {
        vec![true, reverse(acc), ks]
    } else {
        let cl = head(cls);
        if (!(pairp(cl) && al_truthy(&(xan_proper_list_p(cl))))) {
            xan_t15_bad("Unmodelled record operation: malformed match or case clause")
        } else {
            let w2 = if al_truthy(&(pat)) {
                xan_t15_wenv(xan_t15_env_none(xan_t15_pat_syms(head(cl), None), al_at(wenv, 0)), al_at(wenv, 1), al_at(wenv, 2))
            } else {
                wenv
            };
            let br = xan_t15_rw_tails(tail(cl), w2, want, None, None, None);
            if (al_at(br, 0)).is_none() {
                br
            } else {
                xan_t15_rw_arms(tail(cls), wenv, want, pat, cons(cons(head(cl), al_at(br, 1)), acc), cons(al_at(br, 2), ks))
            }
        }
    }
}

/// Builtins that read or update maps: the record operations of design 4.4.
// local
fn xan_t15_rec_op_name_p(hd: Val) -> bool {
    (!((member(
        hd,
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
            sym("map-merge"),
            sym("map-keys"),
            sym("map-vals")
        ]
    )).is_none()))
}

/// An ordinary form: rewrite the arguments; a record argument here would escape the model, so it fails closed.
// local
fn xan_t15_rw_generic(e: Val, wenv: Val) -> Val {
    let r = xan_t15_rw_args(tail(e), wenv, None, None);
    if (al_at(r, 0)).is_none() {
        r
    } else if al_truthy(&(xan_t15_any_rec_k(al_at(r, 2)))) {
        xan_t15_bad(concat("Unmodelled record operation: record value passed to ", head(e).to_string()))
    } else {
        xan_t15_ok(cons(head(e), al_at(r, 1)), None)
    }
}

/// `if` / `progn` / `when` / `unless`: tails inherit the expected record and must agree on their record kind.
// local
fn xan_t15_rw_ctl(e: Val, wenv: Val, want: Val) -> Val {
    let n = xan_proper_list_len(e);
    if (n < 2) {
        xan_t15_ok(e, None)
    } else {
        let c = (if al_eq(head(e), sym("progn")) { None } else { xan_t15_rw_expr(head(tail(e)), wenv, None) });
        if ((!c.is_none()) && (al_at(c, 0)).is_none()) {
            c
        } else {
            let head_2 = (if al_eq(head(e), sym("progn")) { vec![sym("progn")] } else { vec![head(e), al_at(c, 1)] });
            let rest = (if al_eq(head(e), sym("progn")) { tail(e) } else { tail(tail(e)) });
            let r = xan_t15_rw_tails(rest, wenv, want, al_eq(head(e), sym("if")), None, None);
            let implicit_nil = al_or(
                member(head(e), vec![sym("when"), sym("unless")]),
                || (al_eq(head(e), sym("if")) && (n == 3))
            );
            if (al_at(r, 0)).is_none() {
                r
            } else {
                xan_t15_ok(xan_append_fast(head_2, al_at(r, 1)), if al_truthy(&(implicit_nil)) {
                    xan_t15_join_kinds(vec![al_at(r, 2), None])
                } else {
                    al_at(r, 2)
                })
            }
        }
    }
}

/// Rewrite body forms: non-final forms of a sequence carry no record context; for `if` every branch is a tail.
/// Returns `(vec ok exprs kind)`; tails that disagree on their record kind yield no kind.
// local
fn xan_t15_rw_tails(xs: Val, wenv: Val, want: Val, all_tails: bool, acc: Val, ks: Val) -> Val {
    if (!pairp(xs)) {
        vec![true, reverse(acc), xan_t15_join_kinds(ks)]
    } else {
        let tail_p = (if al_truthy(&(all_tails)) { all_tails } else { tail(xs).is_none() });
        let r0 = xan_t15_rw_expr(head(xs), wenv, (if al_truthy(&(tail_p)) { want } else { None }));
        let co = if (al_truthy(&(tail_p)) &&
                al_truthy(&(al_at(r0, 0))) &&
                stringp(want) &&
                stringp(al_at(r0, 2)) &&
                (!(al_at(r0, 2) == want))) {
            xan_t18_rec_coerce_open(al_at(r0, 1), al_at(r0, 2), want, al_at(wenv, 1))
        } else {
            None
        };
        let r = (if co.is_none() { r0 } else { co });
        if (al_at(r, 0)).is_none() {
            r
        } else if ((!al_truthy(&(tail_p))) && stringp(al_at(r, 2))) {
            xan_t15_bad("Unmodelled record operation: discarded record value")
        } else {
            xan_t15_rw_tails(tail(xs), wenv, want, all_tails, cons(al_at(r, 1), acc), (if al_truthy(&(tail_p)) { cons(al_at(r, 2), ks) } else { ks }))
        }
    }
}

/// One record kind when every tail agrees on it, else nil (the caller then treats the value as unmodelled).
// local
fn xan_t15_join_kinds(ks: Val) -> Val {
    if ks.is_none() {
        None
    } else if (!stringp(head(ks))) {
        if al_truthy(&(xan_t15_any_rec_k(ks))) {
            sym("mixed")
        } else {
            None
        }
    } else if tail(ks).is_none() {
        head(ks)
    } else if (head(ks) == xan_t15_join_kinds(tail(ks))) {
        head(ks)
    } else {
        sym("mixed")
    }
}

/// `cond` clauses: tests carry no record context, bodies are tails.
// local
fn xan_t15_rw_cond(e: Val, wenv: Val, want: Val) -> Val {
    let r = xan_t15_rw_clauses(tail(e), wenv, want, None, None);
    if (al_at(r, 0)).is_none() {
        r
    } else {
        xan_t15_ok(cons(sym("cond"), al_at(r, 1)), xan_t15_join_kinds(al_at(r, 2)))
    }
}

/// Loop of xan-t15-rw-cond.
// local
fn xan_t15_rw_clauses(cls: Val, wenv: Val, want: Val, acc: Val, ks: Val) -> Val {
    if (!pairp(cls)) {
        vec![true, reverse(acc), ks]
    } else {
        let cl = head(cls);
        if (!(pairp(cl) && al_truthy(&(xan_proper_list_p(cl))))) {
            xan_t15_rw_clauses(tail(cls), wenv, want, cons(cl, acc), ks)
        } else {
            let tr = if (al_eq(head(cl), true) || al_truthy(&(xan_t15_is(head(cl), "else")))) {
                xan_t15_ok(head(cl), None)
            } else {
                xan_t15_rw_expr(head(cl), wenv, None)
            };
            if (al_at(tr, 0)).is_none() {
                tr
            } else {
                let br = xan_t15_rw_tails(tail(cl), wenv, want, None, None, None);
                if (al_at(br, 0)).is_none() {
                    br
                } else {
                    xan_t15_rw_clauses(tail(cls), wenv, want, cons(cons(al_at(tr, 1), al_at(br, 1)), acc), cons(al_at(br, 2), ks))
                }
            }
        }
    }
}

/// True for a kind that carries a record (a struct name, or tails disagreeing on one).
// local
fn xan_t15_reck_p(k: Val) -> bool {
    (stringp(k) || al_eq(k, sym("mixed")))
}

/// Bind one let binder (`x` or `(x T)`) given its rewritten initializer's kind, enforcing the no-cast rule.
// local
fn xan_t15_bind_one(b: Val, wenv: Val, init_r: Val) -> Val {
    let typed = pairp(head(b));
    let nm = (if al_truthy(&(typed)) { head(head(b)) } else { head(b) });
    let want = (if al_truthy(&(typed)) { xan_t15_ty_rec(head(tail(head(b))), al_at(wenv, 1)) } else { None });
    let co = if (stringp(want) && stringp(al_at(init_r, 2)) && (!(want == al_at(init_r, 2)))) {
        xan_t18_rec_coerce_open(al_at(init_r, 1), al_at(init_r, 2), want, al_at(wenv, 1))
    } else {
        None
    };
    let ir = (if co.is_none() { init_r } else { co });
    let k = al_at(ir, 2);
    if (al_at(ir, 0)).is_none() {
        ir
    } else if al_eq(k, sym("mixed")) {
        xan_t15_bad("Unmodelled record operation: record value with an ambiguous shape")
    } else if (stringp(want) && (!(want == k))) {
        xan_t15_bad(concat("Type error: cannot cast an untyped value into (record ...) at a let binder; pass it", " through a typed function parameter"))
    } else if (al_truthy(&(typed)) && stringp(k) && (!(want == k))) {
        xan_t15_bad(concat("Unmodelled record operation: record bound to ", nm.to_string(), " at another type"))
    } else {
        xan_t15_ok(vec![head(b), al_at(ir, 1)], (if stringp(k) { k } else { (if al_eq(k, sym("clo")) { sym("clo") } else { sym("none") }) }))
    }
}

/// Rewrite let/let* bindings: `seq` threads the environment through the initializers (let*), otherwise every
/// initializer sees the outer environment. Returns `(vec ok binds vars)`.
// local
fn xan_t15_rw_binds(bs: Val, wenv: Val, seq: bool, vars: Val, acc: Val) -> Val {
    if (!pairp(bs)) {
        vec![true, reverse(acc), vars]
    } else {
        let b = head(bs);
        if (!(pairp(b) && pairp(tail(b)) && tail(tail(b)).is_none())) {
            xan_t15_rw_binds(tail(bs), wenv, seq, vars, cons(b, acc))
        } else {
            let ienv = (if al_truthy(&(seq)) { xan_t15_wenv(vars, al_at(wenv, 1), al_at(wenv, 2)) } else { wenv });
            let want = (if pairp(head(b)) { xan_t15_ty_rec(head(tail(head(b))), al_at(wenv, 1)) } else { None });
            let ir = xan_t15_rw_expr(head(tail(b)), ienv, want);
            if (al_at(ir, 0)).is_none() {
                ir
            } else {
                let br = xan_t15_bind_one(b, wenv, ir);
                if (al_at(br, 0)).is_none() {
                    br
                } else {
                    let nm = (if pairp(head(b)) { head(head(b)) } else { head(b) });
                    xan_t15_rw_binds(tail(bs), wenv, seq, (if symbolp(nm) { map_put(vars, nm, al_at(br, 2)) } else { vars }), cons(al_at(br, 1), acc))
                }
            }
        }
    }
}

/// `let` / `let*`: bind, then rewrite the body with the record expectation on its tail.
// local
fn xan_t15_rw_let(e: Val, wenv: Val, want: Val) -> Val {
    if (!(pairp(tail(e)) && al_truthy(&(xan_proper_list_p(head(tail(e))))))) {
        xan_t15_rw_generic(e, wenv)
    } else {
        let br = xan_t15_rw_binds(head(tail(e)), wenv, al_eq(head(e), sym("let*")), al_at(wenv, 0), None);
        if (al_at(br, 0)).is_none() {
            br
        } else {
            let r = xan_t15_rw_tails(tail(tail(e)), xan_t15_wenv(al_at(br, 2), al_at(wenv, 1), al_at(wenv, 2)), want, None, None, None);
            if (al_at(r, 0)).is_none() {
                r
            } else {
                xan_t15_ok(cons(head(e), cons(al_at(br, 1), al_at(r, 1))), al_at(r, 2))
            }
        }
    }
}

/// Bind a parameter list: a parameter of record type carries its record kind (guarded at the boundary), every other
/// parameter shadows outer bindings of its name.
// local
fn xan_t15_bind_params(ps: Val, rc: Val, vars: Val) -> Val {
    if (!pairp(ps)) {
        vars
    } else if symbolp(head(ps)) {
        xan_t15_bind_params(tail(ps), rc, (if head(ps).is_none() { vars } else { map_put(vars, head(ps), sym("none")) }))
    } else if (pairp(head(ps)) && symbolp(head(head(ps))) && pairp(tail(head(ps)))) {
        let k = xan_t15_ty_rec(head(tail(head(ps))), rc);
        xan_t15_bind_params(tail(ps), rc, map_put(vars, head(head(ps)), (if stringp(k) { k } else { sym("none") })))
    } else {
        xan_t15_bind_params(tail(ps), rc, vars)
    }
}

/// `lambda`: parameters bind, an annotated record return is the body's expectation; the closure itself is no record.
// local
fn xan_t15_rw_lambda(e: Val, wenv: Val) -> Val {
    if (!(pairp(tail(e)) && al_truthy(&(xan_proper_list_p(head(tail(e))))))) {
        xan_t15_rw_generic(e, wenv)
    } else {
        let has_ret = if pairp(tail(tail(e))) {
            (if al_truthy(&(xan_arrow_sym_p(nth(2, e)))) { pairp(tail(tail(tail(e)))) } else { None })
        } else {
            None
        };
        let want = (if al_truthy(&(has_ret)) { xan_t15_ty_rec(nth(3, e), al_at(wenv, 1)) } else { None });
        let head_2 = if al_truthy(&(has_ret)) {
            vec![sym("lambda"), head(tail(e)), nth(2, e), nth(3, e)]
        } else {
            vec![sym("lambda"), head(tail(e))]
        };
        let body = (if al_truthy(&(has_ret)) { tail(tail(tail(tail(e)))) } else { tail(tail(e)) });
        let r = xan_t15_rw_tails(body, xan_t15_wenv(xan_t15_bind_params(head(tail(e)), al_at(wenv, 1), al_at(wenv, 0)), al_at(wenv, 1), al_at(wenv, 2)), want, None, None, None);
        if (al_at(r, 0)).is_none() {
            r
        } else {
            xan_t15_ok(xan_append_fast(head_2, al_at(r, 1)), None)
        }
    }
}

/// A call to a known def, constructor, accessor or updater: each argument meets its parameter's record type, a
/// record never flows into a non-record parameter, and the result carries the declared return's record kind.
// local
fn xan_t15_rw_call(e: Val, wenv: Val) -> Val {
    let sig = (al_at(wenv, 2)).get(string_downcase(head(e).to_string()));
    let pts = head(sig);
    if ((!(xan_proper_list_len(pts) == xan_proper_list_len(tail(e)))) ||
        (!((member(sym("&rest"), pts)).is_none()))) {
        xan_t15_rw_generic(e, wenv)
    } else {
        let r = xan_t15_rw_call_args(tail(e), pts, wenv, head(e), 1, None);
        if (al_at(r, 0)).is_none() {
            r
        } else {
            xan_t15_ok(cons(head(e), al_at(r, 1)), xan_t15_ty_rec(head(tail(sig)), al_at(wenv, 1)))
        }
    }
}

/// Loop of xan-t15-rw-call over arguments and parameter types.
// local
fn xan_t15_rw_call_args(as_: Val, pts: Val, wenv: Val, f: Val, i: i64, acc: Val) -> Val {
    if (!pairp(as_)) {
        vec![true, reverse(acc), None]
    } else {
        let want = xan_t15_ty_rec(head(pts), al_at(wenv, 1));
        let r0 = xan_t15_rw_expr(head(as_), wenv, want);
        let co = if (al_truthy(&(al_at(r0, 0))) &&
                stringp(want) &&
                stringp(al_at(r0, 2)) &&
                (!(al_at(r0, 2) == want))) {
            xan_t18_rec_coerce_open(al_at(r0, 1), al_at(r0, 2), want, al_at(wenv, 1))
        } else {
            None
        };
        let r = (if co.is_none() { r0 } else { co });
        let k = al_at(r, 2);
        if (al_at(r, 0)).is_none() {
            r
        } else if (al_truthy(&(xan_t15_reck_p(k))) && (!(k == want))) {
            xan_t15_bad(concat("Unmodelled record operation: record value passed as argument ", i.to_string(), " of ", f.to_string(), (if stringp(want) { " at another record shape" } else { "" })))
        } else if (stringp(want) && al_eq(k, sym("clo"))) {
            xan_t15_bad(concat("Unmodelled record operation: record obtained from a closure result (argument ", i.to_string(), " of ", f.to_string(), ")"))
        } else {
            xan_t15_rw_call_args(tail(as_), tail(pts), wenv, f, al_wrap((i + 1)), cons(al_at(r, 1), acc))
        }
    }
}

/// Check a literal record construction against its declared shape and build it in source evaluation order.
// local
fn xan_t15_rw_lit(e: Val, wenv: Val, want: String) -> Val {
    let ri = (al_at(al_at(wenv, 1), 1)).get(want);
    xan_t15_lit_loop(tail(e), ri, wenv, 0, None, None, HashMap::new())
}

/// Bind every literal value to a temporary in source order, then construct the struct from the bound fields.
// local
fn xan_t15_lit_loop(xs: Val, ri: Val, wenv: Val, i: i64, binds: Val, got: Val, seen: HashMap<String, bool>) -> Val {
    if xs.is_none() {
        xan_t15_lit_finish(ri, reverse(binds), got)
    } else {
        let k = xan_t15_lit_key(head(xs));
        let f = xan_t15_field_of(ri, k);
        if seen.contains_key(k) {
            xan_t15_bad(concat("Type error: duplicate record key ", k))
        } else if (f.is_none() && al_truthy(&(al_at(ri, 1)))) {
            xan_t15_bad(concat("Type error: closed record does not accept key ", k))
        } else if f.is_none() {
            let r = xan_t15_rw_expr(head(tail(xs)), wenv, None);
            let tmp = string_to_symbol(concat("__xan_m", i.to_string()));
            if (al_at(r, 0)).is_none() {
                r
            } else if al_truthy(&(xan_t15_reck_p(al_at(r, 2)))) {
                xan_t15_bad(concat("Unmodelled record operation: record value in extra key ", k))
            } else {
                xan_t15_lit_loop(tail(tail(xs)), ri, wenv, al_wrap((i + 1)), cons(vec![tmp, al_at(r, 1)], binds), got, map_put(seen, k, true))
            }
        } else {
            let want = xan_t15_ty_rec(al_at(f, 2), al_at(wenv, 1));
            let r = xan_t15_rw_expr(head(tail(xs)), wenv, want);
            let tmp = string_to_symbol(concat("__xan_m", i.to_string()));
            if (al_at(r, 0)).is_none() {
                r
            } else if (al_truthy(&(xan_t15_reck_p(al_at(r, 2)))) && (!(al_at(r, 2) == want))) {
                xan_t15_bad(concat("Unmodelled record operation: record value in field ", k))
            } else {
                xan_t15_lit_loop(tail(tail(xs)), ri, wenv, al_wrap((i + 1)), cons(
                    vec![tmp, (if al_truthy(&(al_at(f, 1))) { al_at(r, 1) } else { xan_t15_opt_val(f, al_at(r, 1)) })],
                    binds
                ), map_put((if got.is_none() { HashMap::new() } else { got }), k, tmp), map_put(seen, k, true))
            }
        }
    }
}

/// Constructor call over the bound temporaries; a missing required key is the design's checked-literal error.
// local
fn xan_t15_lit_finish(ri: Val, binds: Val, got: Val) -> Val {
    let args = xan_t15_lit_args(al_at(ri, 2), (if got.is_none() { HashMap::new() } else { got }), None);
    if stringp(args) {
        xan_t15_bad(concat("Type error: record is missing required key ", args))
    } else {
        xan_t15_ok(vec![
            sym("let*"),
            binds,
            cons(
                string_to_symbol(concat("make-", string_downcase(al_at(ri, 0)))),
                xan_t18_rec_open_lit_args(ri, args)
            )
        ], al_at(ri, 0))
    }
}

/// Constructor arguments in struct field order: a required key's temporary, an optional key's temporary and `t`
/// when present or `nil nil` when absent; the first missing required key is returned as a string instead.
// local
fn xan_t15_lit_args(fs: Val, got: Val, acc: Val) -> Val {
    if fs.is_none() {
        reverse(acc)
    } else if got.contains_key(al_at(head(fs), 0)) {
        let v = got.get(al_at(head(fs), 0));
        xan_t15_lit_args(tail(fs), got, (if al_truthy(&(al_at(head(fs), 1))) { cons(v, acc) } else { cons(true, cons(v, acc)) }))
    } else if al_truthy(&(al_at(head(fs), 1))) {
        al_at(head(fs), 0)
    } else {
        xan_t15_lit_args(tail(fs), got, cons(None, cons(None, acc)))
    }
}

/// Rewrite a record operation whose receiver is a validated record; any other receiver keeps the plain map
/// operation (which the kernel does not model, so it still fails closed downstream).
// local
fn xan_t15_rw_recop(e: Val, wenv: Val) -> Val {
    let r0 = if pairp(tail(e)) {
        xan_t15_rw_expr(head(tail(e)), wenv, None)
    } else {
        xan_t15_ok(None, None)
    };
    if (al_at(r0, 0)).is_none() {
        r0
    } else if al_eq(al_at(r0, 2), sym("clo")) {
        xan_t15_bad(concat("Unmodelled record operation: record obtained from a closure result in ", head(e).to_string()))
    } else if al_eq(al_at(r0, 2), sym("mixed")) {
        xan_t15_bad("Unmodelled record operation: record value with an ambiguous shape")
    } else if (!(stringp(al_at(r0, 2)))) {
        xan_t15_rw_generic(e, wenv)
    } else {
        xan_t15_recop_on(head(e), al_at(r0, 1), (al_at(al_at(wenv, 1), 1)).get(al_at(r0, 2)), tail(tail(e)), wenv)
    }
}

/// Dispatch one record operation by its (case-folded) builtin name.
// local
fn xan_t15_recop_on(op: Val, rx: Val, ri: Val, rest: Val, wenv: Val) -> Val {
    let s = string_downcase(op.to_string());
    if al_truthy(&(member(op, vec![sym("map-merge")]))) {
        xan_t15_op_merge(rx, ri, rest, wenv)
    } else if al_truthy(&(member(op, vec![sym("len"), sym("map-len")]))) {
        xan_t15_op_len(rx, ri, rest)
    } else if al_truthy(&(member(op, vec![sym("map-keys"), sym("map-vals")]))) {
        xan_t15_bad(concat("Unmodelled record operation: ", s, " of a record"))
    } else if (!(pairp(rest) && (!xan_t15_lit_key(head(rest)).is_none()))) {
        xan_t15_bad(concat("Unmodelled record operation: dynamic key in ", s))
    } else {
        let k = xan_t15_lit_key(head(rest));
        let f = xan_t15_field_of(ri, k);
        if (f.is_none() &&
            (!(al_truthy(&(al_at(ri, 1))))) &&
            (!(al_truthy(&(member(op, vec![sym("put"), sym("map-put")])))))) {
            xan_t15_bad(concat("Unmodelled record operation: undeclared key ", k, " of an open record in ", s))
        } else if al_truthy(&(member(op, vec![sym("get"), sym("map-get")]))) {
            xan_t15_op_get(rx, ri, f, k, tail(rest))
        } else if al_truthy(&(member(op, vec![sym("get-or"), sym("map-get-or")]))) {
            xan_t15_op_get_or(rx, ri, f, k, tail(rest), wenv)
        } else if al_truthy(&(member(op, vec![sym("has"), sym("map-has")]))) {
            xan_t15_op_has(rx, ri, f, tail(rest))
        } else if al_truthy(&(member(op, vec![sym("put"), sym("map-put")]))) {
            xan_t15_op_put(rx, ri, f, k, tail(rest), wenv)
        } else {
            xan_t15_op_del(rx, ri, f, k, tail(rest))
        }
    }
}

/// The declared keys of a record, for the unknown-key diagnostic.
// local
fn xan_t15_keys_text(fs: Val, acc: String) -> String {
    if fs.is_none() {
        acc
    } else {
        xan_t15_keys_text(tail(fs), (if (acc == "") { al_at(head(fs), 0) } else { concat(acc, ", ", al_at(head(fs), 0)) }))
    }
}

/// Unknown-key diagnostic of design 4.8.
// local
fn xan_t15_no_key(ri: Val, k: String) -> Val {
    xan_t15_bad(concat("Type error: record has no key ", k, " (declared keys: ", xan_t15_keys_text(al_at(ri, 2), ""), ")"))
}

/// Struct name of a canonicalized field type that is itself a record, else nil.
// local
fn xan_t15_sname_of(ty: Val) -> Val {
    if (symbolp(ty) &&
        (!ty.is_none()) &&
        al_truthy(&(string_eq_at(ty.to_string(), 0, xan_t15_rec_pfx())))) {
        ty.to_string()
    } else {
        None
    }
}

/// Value accessor of a field.
// local
fn xan_t15_kacc(ri: Val, f: Val) -> Val {
    xan_t15_rec_op(al_at(ri, 0), xan_t15_kfield(al_at(f, 3)))
}

/// Presence accessor of an optional field.
// local
fn xan_t15_hacc(ri: Val, f: Val) -> Val {
    xan_t15_rec_op(al_at(ri, 0), xan_t15_hfield(al_at(f, 3)))
}

/// `(get r 'k)`: the field (nil when absent, which the struct holds for an absent optional key). A required nested
/// record field stays a validated record.
// local
fn xan_t15_op_get(rx: Val, ri: Val, f: Val, k: String, more: Val) -> Val {
    if (!more.is_none()) {
        xan_t15_bad("Unmodelled record operation: get with extra arguments")
    } else if f.is_none() {
        xan_t15_no_key(ri, k)
    } else {
        xan_t15_ok(vec![xan_t15_kacc(ri, f), rx], (if al_truthy(&(al_at(f, 1))) { xan_t15_sname_of(al_at(f, 2)) } else { None }))
    }
}

/// `(get-or r 'k d)`: every argument is evaluated once, left to right; presence decides the result.
// local
fn xan_t15_op_get_or(rx: Val, ri: Val, f: Val, k: String, more: Val, wenv: Val) -> Val {
    if (!(pairp(more) && tail(more).is_none())) {
        xan_t15_bad("Unmodelled record operation: get-or needs exactly one default")
    } else {
        let dr = xan_t15_rw_expr(head(more), wenv, None);
        if (al_at(dr, 0)).is_none() {
            dr
        } else if al_truthy(&(xan_t15_reck_p(al_at(dr, 2)))) {
            xan_t15_bad("Unmodelled record operation: record value as a get-or default")
        } else if f.is_none() {
            xan_t15_no_key(ri, k)
        } else if al_truthy(&(al_at(f, 1))) {
            xan_t15_ok(vec![
                sym("let"),
                vec![vec![sym("__xan_r"), rx], vec![sym("__xan_d"), al_at(dr, 1)]],
                vec![xan_t15_kacc(ri, f), sym("__xan_r")]
            ], xan_t15_sname_of(al_at(f, 2)))
        } else if al_truthy(&(xan_t15_nonnil_ty_p(al_at(f, 2)))) {
            xan_t15_ok(vec![
                sym("let"),
                vec![vec![sym("__xan_r"), rx], vec![sym("__xan_d"), al_at(dr, 1)]],
                vec![
                    sym("let"),
                    vec![vec![sym("__xan_v"), vec![xan_t15_kacc(ri, f), sym("__xan_r")]]],
                    vec![sym("if"), vec![sym("null"), sym("__xan_v")], sym("__xan_d"), sym("__xan_v")]
                ]
            ], None)
        } else {
            xan_t15_ok(vec![
                sym("let"),
                vec![vec![sym("__xan_r"), rx], vec![sym("__xan_d"), al_at(dr, 1)]],
                vec![
                    sym("if"),
                    vec![xan_t15_hacc(ri, f), sym("__xan_r")],
                    vec![xan_t15_kacc(ri, f), sym("__xan_r")],
                    sym("__xan_d")
                ]
            ], None)
        }
    }
}

/// Field types whose values are never nil (`false`, `'()` and nullable types all are, or may be, nil).
// local
fn xan_t15_nonnil_ty_p(ty: Val) -> bool {
    (
        symbolp(ty) &&
        (
            (!ty.is_none()) &&
            (!((member(
                string_downcase(ty.to_string()),
                vec!["i64", "fixnum", "int", "integer", "num", "number", "f64", "str", "string", "sym", "symbol"]
            )).is_none()))
        )
    )
}

/// `(has r 'k)`: a required key is always present, an optional key reads its flag, an undeclared key of a closed
/// record is never present.
// local
fn xan_t15_op_has(rx: Val, ri: Val, f: Val, more: Val) -> Val {
    if (!more.is_none()) {
        xan_t15_bad("Unmodelled record operation: has with extra arguments")
    } else if f.is_none() {
        xan_t15_ok(vec![sym("progn"), rx, None], None)
    } else if al_truthy(&(al_at(f, 1))) {
        xan_t15_ok(vec![sym("progn"), rx, true], None)
    } else {
        xan_t15_ok(vec![sym("if"), vec![xan_t15_hacc(ri, f), rx], true, None], None)
    }
}

/// `(put r 'k v)`: a declared key only; the value meets the field type through the struct updater (whose kind
/// check is the verifier's), and an optional key becomes present. Refinement facts of the field are not carried.
// local
fn xan_t15_op_put(rx: Val, ri: Val, f: Val, k: String, more: Val, wenv: Val) -> Val {
    if (!(pairp(more) && tail(more).is_none())) {
        xan_t15_bad("Unmodelled record operation: put needs exactly one value")
    } else if f.is_none() {
        if al_truthy(&(al_at(ri, 1))) {
            xan_t15_no_key(ri, k)
        } else {
            xan_t15_bad(concat("Type error: record has no key ", k, " (an open record's row may hold it at another type)"))
        }
    } else {
        let want = xan_t15_ty_rec(al_at(f, 2), al_at(wenv, 1));
        let vr = xan_t15_rw_expr(head(more), wenv, want);
        let upd_k = xan_t15_rec_op(al_at(ri, 0), concat("with-", xan_t15_kfield(al_at(f, 3))));
        if (al_at(vr, 0)).is_none() {
            vr
        } else if (al_truthy(&(xan_t15_reck_p(al_at(vr, 2)))) && (!(al_at(vr, 2) == want))) {
            xan_t15_bad(concat("Type error: record key ", k, " expects ", format_sexp(al_at(f, 2)), ", got a record"))
        } else if (stringp(want) && (!(al_at(vr, 2) == want))) {
            xan_t15_bad(concat("Unmodelled record operation: unvalidated value stored in record field ", k))
        } else if al_truthy(&(al_at(f, 1))) {
            xan_t15_ok(vec![upd_k, rx, al_at(vr, 1)], al_at(ri, 0))
        } else {
            xan_t15_ok(vec![
                xan_t15_rec_op(al_at(ri, 0), concat("with-", xan_t15_hfield(al_at(f, 3)))),
                vec![upd_k, rx, xan_t15_opt_val(f, al_at(vr, 1))],
                true
            ], al_at(ri, 0))
        }
    }
}

/// A value stored under a present optional key meets the declared field type itself (the struct slot is widened
/// to `(? T)` only so an absent key can hold nil), so `nil` is rejected for a non-nullable optional field.
// local
fn xan_t15_opt_val(f: Val, v: Val) -> Val {
    if al_truthy(&(al_at(f, 4))) {
        v
    } else {
        vec![sym("let"), vec![vec![vec![sym("__xan_ov"), al_at(f, 2)], v]], sym("__xan_ov")]
    }
}

/// `(del r 'k)`: deleting a required or undeclared key is rejected (design 4.4); an optional key becomes absent.
// local
fn xan_t15_op_del(rx: Val, ri: Val, f: Val, k: String, more: Val) -> Val {
    if (!more.is_none()) {
        xan_t15_bad("Unmodelled record operation: del with extra arguments")
    } else if f.is_none() {
        xan_t15_bad(concat("Type error: record has no key ", k, " to delete"))
    } else if al_truthy(&(al_at(f, 1))) {
        xan_t15_bad(concat("Type error: cannot delete required record key ", k))
    } else {
        xan_t15_ok(vec![
            xan_t15_rec_op(al_at(ri, 0), concat("with-", xan_t15_hfield(al_at(f, 3)))),
            vec![xan_t15_rec_op(al_at(ri, 0), concat("with-", xan_t15_kfield(al_at(f, 3)))), rx, None],
            None
        ], al_at(ri, 0))
    }
}

/// `(len r)` of a closed record: its required key count plus one per present optional key.
// local
fn xan_t15_op_len(rx: Val, ri: Val, rest: Val) -> Val {
    if (!rest.is_none()) {
        xan_t15_bad("Unmodelled record operation: len with extra arguments")
    } else if (!(al_truthy(&(al_at(ri, 1))))) {
        xan_t15_bad("Unmodelled record operation: len of an open record")
    } else {
        xan_t15_ok(vec![
            sym("let"),
            vec![vec![sym("__xan_r"), rx]],
            xan_t15_len_sum(al_at(ri, 2), ri, xan_t15_count_req(al_at(ri, 2), 0))
        ], None)
    }
}

/// Number of required fields.
// local
fn xan_t15_count_req(fs: Val, n: i64) -> i64 {
    if fs.is_none() {
        n
    } else if al_truthy(&(al_at(head(fs), 1))) {
        xan_t15_count_req(tail(fs), al_wrap((n + 1)))
    } else {
        xan_t15_count_req(tail(fs), n)
    }
}

/// Sum term adding one per present optional field to the required count.
// local
fn xan_t15_len_sum(fs: Val, ri: Val, acc: Val) -> Val {
    if fs.is_none() {
        acc
    } else if al_truthy(&(al_at(head(fs), 1))) {
        xan_t15_len_sum(tail(fs), ri, acc)
    } else {
        xan_t15_len_sum(tail(fs), ri, vec![sym("+"), acc, vec![sym("if"), vec![xan_t15_hacc(ri, head(fs)), sym("__xan_r")], 1, 0]])
    }
}

/// `(map-merge r1 r2)` of two closed records: per key, a right required field wins, a right optional field falls
/// back to the left one (both must have one type), and the result shape must be a declared record shape.
// local
fn xan_t15_op_merge(rx: Val, ri: Val, rest: Val, wenv: Val) -> Val {
    if (!(pairp(rest) && tail(rest).is_none())) {
        xan_t15_bad("Unmodelled record operation: map-merge needs two records")
    } else {
        let r2 = xan_t15_rw_expr(head(rest), wenv, None);
        if (al_at(r2, 0)).is_none() {
            r2
        } else if (!(stringp(al_at(r2, 2)))) {
            xan_t15_bad("Unmodelled record operation: map-merge of a record and an unvalidated map")
        } else {
            let rj = (al_at(al_at(wenv, 1), 1)).get(al_at(r2, 2));
            if (!(al_truthy(&(al_at(ri, 1))) && al_truthy(&(al_at(rj, 1))))) {
                xan_t15_bad("Unmodelled record operation: map-merge of an open record")
            } else {
                xan_t15_merge_build(rx, al_at(r2, 1), ri, rj, al_at(wenv, 1))
            }
        }
    }
}

/// Compute the merged shape, look it up among the declared shapes and emit its construction.
// local
fn xan_t15_merge_build(ra: Val, rb: Val, ri: Val, rj: Val, rc: Val) -> Val {
    let mf = xan_t15_merge_fields(al_at(ri, 2), al_at(rj, 2), None);
    if stringp(mf) {
        xan_t15_bad(mf)
    } else {
        let fs = xan_t15_renumber(xan_t15_sort_fields(mf, None), 0, None);
        let txt = xan_t15_canon_text(true, fs);
        if (!((al_at(rc, 2)).contains_key(txt))) {
            xan_t15_bad(concat("Unmodelled record operation: map-merge result shape ", txt, " is not a declared record type"))
        } else {
            let nm = (al_at(rc, 2)).get(txt);
            xan_t15_ok(vec![
                sym("let"),
                vec![vec![sym("__xan_a"), ra], vec![sym("__xan_b"), rb]],
                cons(string_to_symbol(concat("make-", string_downcase(nm))), xan_t15_merge_args(fs, ri, rj, None))
            ], nm)
        }
    }
}

/// Merged field records `#(key req type idx nullable preds)` (indices assigned later), or an error string.
// local
fn xan_t15_merge_fields(fa: Val, fb: Val, acc: Val) -> Val {
    if fa.is_none() {
        xan_append_fast(reverse(acc), xan_t15_only_fields(fb, None))
    } else {
        let f = head(fa);
        let g = xan_t15_field_of_loop(fb, al_at(f, 0));
        if g.is_none() {
            xan_t15_merge_fields(tail(fa), fb, cons(f, acc))
        } else if al_truthy(&(al_at(g, 1))) {
            xan_t15_merge_fields(tail(fa), xan_t15_drop_key(fb, al_at(f, 0)), cons(g, acc))
        } else if (!((al_at(f, 2) == al_at(g, 2)) && (al_at(f, 5) == al_at(g, 5)))) {
            concat("Unmodelled record operation: map-merge joins key ", al_at(f, 0), " at two types")
        } else {
            xan_t15_merge_fields(tail(fa), xan_t15_drop_key(fb, al_at(f, 0)), cons(vec![al_at(f, 0), al_at(f, 1), al_at(f, 2), 0, al_at(f, 4), al_at(f, 5)], acc))
        }
    }
}

/// Copy of a field list.
// local
fn xan_t15_only_fields(fs: Val, acc: Val) -> Val {
    if fs.is_none() {
        reverse(acc)
    } else {
        xan_t15_only_fields(tail(fs), cons(head(fs), acc))
    }
}

/// A field list without one key.
// local
fn xan_t15_drop_key(fs: Val, k: String) -> Val {
    if fs.is_none() {
        None
    } else if (al_at(head(fs), 0) == k) {
        tail(fs)
    } else {
        cons(head(fs), xan_t15_drop_key(tail(fs), k))
    }
}

/// Reassign field indices in key order.
// local
fn xan_t15_renumber(fs: Val, i: i64, acc: Val) -> Val {
    if fs.is_none() {
        reverse(acc)
    } else {
        let f = head(fs);
        xan_t15_renumber(tail(fs), al_wrap((i + 1)), cons(vec![al_at(f, 0), al_at(f, 1), al_at(f, 2), i, al_at(f, 4), al_at(f, 5)], acc))
    }
}

/// Constructor arguments of a merge, in the merged struct's field order.
// local
fn xan_t15_merge_args(fs: Val, ri: Val, rj: Val, acc: Val) -> Val {
    if fs.is_none() {
        reverse(acc)
    } else {
        let k = al_at(head(fs), 0);
        let fa = xan_t15_field_of(ri, k);
        let fb = xan_t15_field_of(rj, k);
        let va = (if fa.is_none() { None } else { vec![xan_t15_kacc(ri, fa), sym("__xan_a")] });
        let vb = (if fb.is_none() { None } else { vec![xan_t15_kacc(rj, fb), sym("__xan_b")] });
        let ha = if (fa.is_none() || al_truthy(&(al_at(fa, 1)))) {
            (!fa.is_none())
        } else {
            vec![xan_t15_hacc(ri, fa), sym("__xan_a")]
        };
        let hb = if (fb.is_none() || al_truthy(&(al_at(fb, 1)))) {
            (!fb.is_none())
        } else {
            vec![xan_t15_hacc(rj, fb), sym("__xan_b")]
        };
        let v = (if fb.is_none() { va } else { (if fa.is_none() { vb } else { (if al_truthy(&(al_at(fb, 1))) { vb } else { vec![sym("if"), hb, vb, va] }) }) });
        let h = (if fb.is_none() { ha } else { (if fa.is_none() { hb } else { (if al_truthy(&(al_at(fb, 1))) { true } else { vec![sym("if"), vec![sym("or"), hb, ha], true, None] }) }) });
        xan_t15_merge_args(tail(fs), ri, rj, (if al_truthy(&(al_at(head(fs), 1))) { cons(v, acc) } else { cons(h, cons(v, acc)) }))
    }
}

/// Contract clauses binding a refined record field at a boundary (design 4.7): for each refined field of `subj`'s
/// record, its predicates over the field read, guarded by the presence flag for an optional key.
// local
fn xan_t15_ref_clauses(head_2: Val, ri: Val, subj: Val, acc: Val) -> Val {
    xan_t18_rec_ref_clauses(head_2, ri, subj, acc)
}

/// `requires` clauses for every record parameter with refined fields.
// local
fn xan_t15_param_ref_reqs(ps: Val, rc: Val, acc: Val) -> Val {
    if (!pairp(ps)) {
        acc
    } else if (pairp(head(ps)) &&
        symbolp(head(head(ps))) &&
        pairp(tail(head(ps))) &&
        stringp(xan_t15_ty_rec(head(tail(head(ps))), rc))) {
        xan_t15_param_ref_reqs(tail(ps), rc, xan_t15_ref_clauses(sym("requires"), (al_at(rc, 1)).get(xan_t15_ty_rec(head(tail(head(ps))), rc)), head(head(ps)), acc))
    } else {
        xan_t15_param_ref_reqs(tail(ps), rc, acc)
    }
}

/// Split a def tail into `(prefix . rest)`: the `-> R` spec and capability form stay in the prefix.
// local
fn xan_t15_split_tail(tail_2: Val) -> Val {
    let has_ret = if pairp(tail_2) {
        (if al_truthy(&(xan_arrow_sym_p(head(tail_2)))) { pairp(tail(tail_2)) } else { None })
    } else {
        None
    };
    let r1 = (if al_truthy(&(has_ret)) { tail(tail(tail_2)) } else { tail_2 });
    let has_cap = if pairp(r1) {
        (if al_truthy(&(xan_cap_form_p(head(r1)))) { pairp(tail(r1)) } else { None })
    } else {
        None
    };
    cons(
        xan_append_fast(
            (if al_truthy(&(has_ret)) { vec![head(tail_2), head(tail(tail_2))] } else { None }),
            (if al_truthy(&(has_cap)) { vec![head(r1)] } else { None })
        ),
        (if al_truthy(&(has_cap)) { tail(r1) } else { r1 })
    )
}

/// True for a contract clause head.
// local
fn xan_t15_contract_p(x: Val) -> bool {
    (
        pairp(x) &&
        (!((member(head(x), vec![sym("requires"), sym("ensures"), sym("decreases")])).is_none()))
    )
}

/// Rewrite leading contract clauses (with `result` bound to the return's record kind in `ensures`).
// local
fn xan_t15_rw_contracts(xs: Val, wenv: Val, rk: Val, acc: Val) -> Val {
    if (!(pairp(xs) && al_truthy(&(xan_t15_contract_p(head(xs)))) && pairp(tail(xs)))) {
        vec![true, reverse(acc), xs]
    } else {
        let cl = head(xs);
        let env2 = if al_eq(head(cl), sym("ensures")) {
            xan_t15_wenv(map_put(al_at(wenv, 0), sym("result"), (if stringp(rk) { rk } else { sym("none") })), al_at(wenv, 1), al_at(wenv, 2))
        } else {
            wenv
        };
        let r = xan_t15_rw_args(tail(cl), env2, None, None);
        if (al_at(r, 0)).is_none() {
            r
        } else if al_truthy(&(xan_t15_any_rec_k(al_at(r, 2)))) {
            xan_t15_bad("Unmodelled record operation: record value as a contract")
        } else {
            xan_t15_rw_contracts(tail(xs), wenv, rk, cons(cons(head(cl), al_at(r, 1)), acc))
        }
    }
}

/// Rewrite one def: bind its parameters, rewrite contracts and body, add the refinement contracts of record
/// parameters and of a record return, and keep every record value inside record-typed positions.
pub fn xan_t15_rec_def(f: Val, rc: Val, sigs: Val) -> Val {
    if (!(al_truthy(&(xan_proper_list_p(f))) &&
        (xan_proper_list_len(f) >= 4) &&
        al_truthy(&(xan_proper_list_p(nth(2, f)))))) {
        xan_t15_ok(f, None)
    } else {
        let ps = nth(2, f);
        let sp = xan_t15_split_tail(tail(tail(tail(f))));
        let rt = if (pairp(head(sp)) && al_truthy(&(xan_arrow_sym_p(head(head(sp)))))) {
            head(tail(head(sp)))
        } else {
            None
        };
        let rk = xan_t15_ty_rec(rt, rc);
        let wenv = xan_t15_wenv(xan_t15_bind_params(ps, rc, HashMap::new()), rc, sigs);
        let cr = xan_t15_rw_contracts(tail(sp), wenv, rk, None);
        if (al_at(cr, 0)).is_none() {
            cr
        } else {
            let br = xan_t15_rw_tails(al_at(cr, 2), wenv, rk, None, None, None);
            if (al_at(br, 0)).is_none() {
                br
            } else if (al_truthy(&(xan_t15_reck_p(al_at(br, 2)))) && (!(al_at(br, 2) == rk))) {
                xan_t15_bad(concat("Unmodelled record operation: record value returned by ", format_sexp(head(tail(f)))))
            } else if (stringp(rk) && al_eq(al_at(br, 2), sym("clo"))) {
                xan_t15_bad(concat("Unmodelled record operation: record obtained from a closure result returned by ", format_sexp(head(tail(f)))))
            } else {
                let extra = xan_t15_param_ref_reqs(ps, rc, if stringp(rk) {
                    xan_t15_ref_clauses(sym("ensures"), (al_at(rc, 1)).get(rk), sym("result"), None)
                } else {
                    None
                });
                xan_t15_ok(xan_append_fast(
                    vec![head(f), head(tail(f)), ps],
                    xan_append_fast(
                        head(sp),
                        xan_append_fast(reverse(extra), xan_append_fast(al_at(cr, 1), al_at(br, 1)))
                    )
                ), None)
            }
        }
    }
}

/// Declared type of a parameter spec (`x`, `(x T)`, `(x T pred)`), or nil.
// local
fn xan_t15_param_ty(p: Val) -> Val {
    if (pairp(p) && pairp(tail(p))) {
        head(tail(p))
    } else {
        None
    }
}

/// Parameter types of a parameter list (`&rest` kept so callers can refuse variadic signatures).
// local
fn xan_t15_param_tys(ps: Val, acc: Val) -> Val {
    if (!pairp(ps)) {
        reverse(acc)
    } else if al_truthy(&(xan_t15_is(head(ps), "&rest"))) {
        reverse(cons(sym("&rest"), acc))
    } else {
        xan_t15_param_tys(tail(ps), cons(xan_t15_param_ty(head(ps)), acc))
    }
}

/// Signatures of a struct declaration's constructor, accessors and functional updaters.
// local
fn xan_t15_struct_sigs(nm: Val, fields: Val, sigs: Val) -> Val {
    let ns = string_downcase(nm.to_string());
    let ftys = xan_t15_field_tys(fields, None);
    xan_t15_struct_acc_sigs(ns, nm, fields, map_put(sigs, concat("make-", ns), vec![ftys, nm]))
}

/// Field types of struct field specs.
// local
fn xan_t15_field_tys(fs: Val, acc: Val) -> Val {
    if (!pairp(fs)) {
        reverse(acc)
    } else if (pairp(head(fs)) && pairp(tail(head(fs)))) {
        xan_t15_field_tys(tail(fs), cons(head(tail(head(fs))), acc))
    } else {
        xan_t15_field_tys(tail(fs), cons(None, acc))
    }
}

/// Accessor and updater signatures of each struct field.
// local
fn xan_t15_struct_acc_sigs(ns: String, nm: Val, fields: Val, sigs: Val) -> Val {
    if (!pairp(fields)) {
        sigs
    } else if (pairp(head(fields)) && symbolp(head(head(fields))) && pairp(tail(head(fields)))) {
        let fnm = string_downcase(head(head(fields)).to_string());
        let fty = head(tail(head(fields)));
        xan_t15_struct_acc_sigs(ns, nm, tail(fields), map_put(map_put(sigs, concat(ns, "-", fnm), vec![vec![nm], fty]), concat(ns, "-with-", fnm), vec![vec![nm, fty], nm]))
    } else {
        xan_t15_struct_acc_sigs(ns, nm, tail(fields), sigs)
    }
}

/// Signatures of every top-level def and struct (records already rewritten to their structs).
// local
fn xan_t15_collect_sigs(forms: Val, sigs: Val) -> Val {
    if forms.is_none() {
        sigs
    } else {
        let f = head(forms);
        if (pairp(f) &&
            al_truthy(&(xan_def_head_p(head(f)))) &&
            (xan_proper_list_len(f) >= 4) &&
            al_truthy(&(xan_proper_list_p(nth(2, f))))) {
            let hdr = head(tail(f));
            let nm = (if pairp(hdr) { head(hdr) } else { hdr });
            let sp = xan_t15_split_tail(tail(tail(tail(f))));
            let rt = if (pairp(head(sp)) && al_truthy(&(xan_arrow_sym_p(head(head(sp)))))) {
                head(tail(head(sp)))
            } else {
                None
            };
            xan_t15_collect_sigs(tail(forms), if symbolp(nm) {
                map_put(sigs, string_downcase(nm.to_string()), vec![xan_t15_param_tys(nth(2, f), None), rt])
            } else {
                sigs
            })
        } else if (pairp(f) &&
            al_truthy(&(member(head(f), vec![sym("struct"), sym("defstruct")]))) &&
            pairp(tail(f)) &&
            symbolp(head(tail(f)))) {
            xan_t15_collect_sigs(tail(forms), xan_t15_struct_sigs(head(tail(f)), tail(tail(f)), sigs))
        } else {
            xan_t15_collect_sigs(tail(forms), sigs)
        }
    }
}

/// Rewrite the defs of a member list (impl bodies, trait default methods), leaving other entries alone.
// local
fn xan_t15_rec_members(ms: Val, rc: Val, sigs: Val, acc: Val) -> Val {
    if (!pairp(ms)) {
        vec![true, reverse(acc), None]
    } else {
        let m = head(ms);
        if (pairp(m) && al_truthy(&(xan_def_head_p(head(m))))) {
            let r = xan_t15_rec_def(m, rc, sigs);
            if (al_at(r, 0)).is_none() {
                r
            } else {
                xan_t15_rec_members(tail(ms), rc, sigs, cons(al_at(r, 1), acc))
            }
        } else {
            xan_t15_rec_members(tail(ms), rc, sigs, cons(m, acc))
        }
    }
}

/// Rewrite every def of a program, impl members and trait default methods included.
// local
fn xan_t15_rec_forms(forms: Val, rc: Val, sigs: Val, acc: Val) -> Val {
    if forms.is_none() {
        vec![true, reverse(acc), None]
    } else {
        let f = head(forms);
        if (pairp(f) && al_truthy(&(xan_def_head_p(head(f))))) {
            let r = xan_t15_rec_def(f, rc, sigs);
            if (al_at(r, 0)).is_none() {
                r
            } else {
                xan_t15_rec_forms(tail(forms), rc, sigs, cons(al_at(r, 1), acc))
            }
        } else if (pairp(f) && al_truthy(&(member(head(f), vec![sym("impl"), sym("trait")]))) && pairp(tail(f))) {
            let skip = if (al_eq(head(f), sym("impl")) &&
                    pairp(tail(tail(f))) &&
                    pairp(nth(2, f)) &&
                    (!(al_truthy(&(xan_def_head_p(head(nth(2, f))))))) &&
                    (!(al_truthy(&(xan_t15_kw_p(head(nth(2, f)))))))) {
                3
            } else {
                2
            };
            let r = xan_t15_rec_members(xan_t15_dropn(f, skip), rc, sigs, None);
            if (al_at(r, 0)).is_none() {
                r
            } else {
                xan_t15_rec_forms(tail(forms), rc, sigs, cons(xan_append_fast(xan_t15_taken(f, skip), al_at(r, 1)), acc))
            }
        } else {
            xan_t15_rec_forms(tail(forms), rc, sigs, cons(f, acc))
        }
    }
}

/// First `n` elements of a list.
pub fn xan_t15_taken(xs: Val, n: i64) -> Val {
    if ((n <= 0) || (!pairp(xs))) {
        None
    } else {
        cons(head(xs), xan_t15_taken(tail(xs), al_wrap((n - 1))))
    }
}

/// The list after its first `n` elements.
pub fn xan_t15_dropn(xs: Val, n: i64) -> Val {
    if ((n <= 0) || (!pairp(xs))) {
        xs
    } else {
        xan_t15_dropn(tail(xs), al_wrap((n - 1)))
    }
}

/// A struct field whose record carries refinement predicates is beyond the direct-field boundary (design 4.7).
// local
fn xan_t15_struct_ref_rec(forms: Val, rc: Val) -> Val {
    if forms.is_none() {
        None
    } else if (pairp(head(forms)) &&
        al_truthy(&(member(head(head(forms)), vec![sym("struct"), sym("defstruct"), sym("data")])))) {
        let bad = xan_t15_ref_rec_in(tail(tail(head(forms))), rc);
        if bad.is_none() {
            xan_t15_struct_ref_rec(tail(forms), rc)
        } else {
            bad
        }
    } else {
        xan_t15_struct_ref_rec(tail(forms), rc)
    }
}

/// First record struct name with refined fields mentioned in a declaration body.
// local
fn xan_t15_ref_rec_in(stk: Val, rc: Val) -> Val {
    if stk.is_none() {
        None
    } else if pairp(head(stk)) {
        xan_t15_ref_rec_in(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), rc)
    } else if (stringp(xan_t15_ty_rec(head(stk), rc)) &&
        al_truthy(&(xan_t15_has_preds(al_at((al_at(rc, 1)).get(xan_t15_ty_rec(head(stk), rc)), 2))))) {
        head(stk).to_string()
    } else {
        xan_t15_ref_rec_in(tail(stk), rc)
    }
}

/// True when a field list carries any refinement predicate.
// local
fn xan_t15_has_preds(fs: Val) -> bool {
    if fs.is_none() {
        None
    } else if (!((al_at(head(fs), 5)).is_none())) {
        true
    } else {
        xan_t15_has_preds(tail(fs))
    }
}

/// True when a program mentions a record type at all (a record form or a record alias), so other programs take the
/// untouched fast path.
// local
fn xan_t15_records_present_p(forms: Val) -> bool {
    xan_t15_find_rec_form(xan_t15_strip_quotes(forms))
}

/// A program with quoted data removed (quoted lists are values, never types).
// local
fn xan_t15_strip_quotes(e: Val) -> Val {
    if (!pairp(e)) {
        e
    } else if al_eq(head(e), sym("quote")) {
        None
    } else {
        cons(xan_t15_strip_quotes(head(e)), xan_t15_strip_quotes(tail(e)))
    }
}

/// True when the program defines a function named `record`, whose calls a type rewrite could not tell apart.
// local
fn xan_t15_defines_record_p(forms: Val) -> bool {
    if forms.is_none() {
        None
    } else if (pairp(head(forms)) &&
        al_truthy(&(xan_def_head_p(head(head(forms))))) &&
        pairp(tail(head(forms))) &&
        al_truthy(&(xan_t15_is(if pairp(head(tail(head(forms)))) {
            head(head(tail(head(forms))))
        } else {
            head(tail(head(forms)))
        }, "record")))) {
        true
    } else {
        xan_t15_defines_record_p(tail(forms))
    }
}

/// Wave-T15 record pass: canonicalize every record type into a synthesized struct, rewrite record operations onto
/// it with the presence and refinement facts of design 4.7, and fail closed outside the modelled subset.
pub fn xan_t15_records(forms: Val) -> Val {
    if (!al_truthy(&(xan_t15_records_present_p(forms)))) {
        cons(true, forms)
    } else if (!((xan_t15_find_sym(vec![forms], "__xan_")).is_none())) {
        cons(
            None,
            concat("Reserved verifier name is not allowed in source: ", (xan_t15_find_sym(vec![forms], "__xan_")).to_string())
        )
    } else if al_truthy(&(xan_t15_defines_record_p(forms))) {
        cons(None, "Unmodelled record operation: a function named record shadows the record type head")
    } else if (!xan_t15_generic_rec_alias(forms).is_none()) {
        cons(
            None,
            concat("Unmodelled record operation: generic record alias ", xan_t15_generic_rec_alias(forms).to_string())
        )
    } else {
        let aliases = xan_t15_collect_aliases(forms, HashMap::new());
        let ra = xan_t15_reg_aliases(map_keys(aliases), xan_t15_rctx(HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new(), aliases, None));
        if (al_at(ra, 0)).is_none() {
            cons(None, al_at(ra, 1))
        } else {
            let tr = xan_t15_rw_types(forms, al_at(ra, 2));
            if (al_at(tr, 0)).is_none() {
                cons(None, al_at(tr, 1))
            } else {
                let rc = al_at(tr, 2);
                let bad = xan_t15_struct_ref_rec(al_at(tr, 1), rc);
                if (!bad.is_none()) {
                    cons(
                        None,
                        concat("Unmodelled record operation: refined record fields inside struct field type ", bad)
                    )
                } else {
                    let wr = xan_t15_rec_forms(al_at(tr, 1), rc, xan_t15_collect_sigs(al_at(tr, 1), HashMap::new()), None);
                    if (al_at(wr, 0)).is_none() {
                        cons(None, al_at(wr, 1))
                    } else {
                        cons(true, xan_append_fast(xan_t15_struct_decls(rc), al_at(wr, 1)))
                    }
                }
            }
        }
    }
}

/// First space-led symbol anywhere in a declaration header (names, type parameters, impl targets, assoc names).
// local
fn xan_t15_space_in(stk: Val) -> Val {
    if stk.is_none() {
        None
    } else if pairp(head(stk)) {
        xan_t15_space_in(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))))
    } else if al_truthy(&(xan_t15_space_sym_p(head(stk)))) {
        head(stk)
    } else {
        xan_t15_space_in(tail(stk))
    }
}

/// Declared names may never start with a space (design 4.3): scan every declaration header, trait bodies'
/// associated type names included.
// local
fn xan_t15_space_decls(forms: Val) -> Val {
    if forms.is_none() {
        None
    } else if (!(pairp(head(forms)) && pairp(tail(head(forms))))) {
        xan_t15_space_decls(tail(forms))
    } else {
        let f = head(forms);
        let hit = (if al_truthy(&(member(head(f), vec![sym("struct"), sym("defstruct"), sym("data"), sym("type"), sym("newtype")]))) { xan_t15_space_in(vec![head(tail(f))]) } else { (if al_eq(head(f), sym("trait")) { xan_t15_space_in(vec![head(tail(f)), xan_t15_assoc_names(tail(tail(f)))]) } else { (if al_eq(head(f), sym("impl")) { xan_t15_space_in(vec![head(tail(f)), (if pairp(tail(tail(f))) { nth(2, f) } else { None })]) } else { (if al_truthy(&(xan_def_head_p(head(f)))) { (if pairp(head(tail(f))) { xan_t15_space_in(vec![tail(head(tail(f)))]) } else { None }) } else { None }) }) }) });
        if hit.is_none() {
            xan_t15_space_decls(tail(forms))
        } else {
            hit
        }
    }
}

/// Associated type names declared in a trait body.
// local
fn xan_t15_assoc_names(ms: Val) -> Val {
    if (!pairp(ms)) {
        None
    } else if (pairp(head(ms)) && al_truthy(&(xan_t15_is(head(head(ms)), ":type"))) && pairp(tail(head(ms)))) {
        cons(head(tail(head(ms))), xan_t15_assoc_names(tail(ms)))
    } else {
        xan_t15_assoc_names(tail(ms))
    }
}

/// Wave-T15 A+B: a structural record written as an impl target position fails with the compiler's diagnostic,
/// for single-parameter (Wave-T9C) traits as well as Wave-T15 ones, before any trait pass reads the impl.
pub fn xan_t15_rec_impl_err(forms: Val) -> Val {
    if (!pairp(forms)) {
        None
    } else if (pairp(head(forms)) && al_eq(head(head(forms)), sym("impl")) && pairp(tail(head(forms)))) {
        let f = head(forms);
        let hdr = (if al_truthy(&(xan_t15_pimpl_p(f))) { nth(2, f) } else { head(tail(f)) });
        if (pairp(hdr) && al_truthy(&(xan_t15_rec_target_p(tail(hdr))))) {
            "Impl error: a structural record type cannot be an impl target; wrap it in a struct"
        } else {
            xan_t15_rec_impl_err(tail(forms))
        }
    } else {
        xan_t15_rec_impl_err(tail(forms))
    }
}

/// True when some position of an impl target tuple is a `(record ...)` / `(!record ...)` form.
// local
fn xan_t15_rec_target_p(ts: Val) -> bool {
    if (!pairp(ts)) {
        None
    } else if al_truthy(&(xan_t15_rec_form_p(head(ts)))) {
        true
    } else {
        xan_t15_rec_target_p(tail(ts))
    }
}

/// Wave-T15 desugar run before the Wave-T9C one: reserved-name checks, then traits (so record arguments reach plain
/// monomorphic defs), then records.
pub fn xan_t15_desugar(forms: Val) -> Val {
    let sp = xan_t15_space_decls(forms);
    let rs = xan_t15_find_sym(vec![forms], "__xt15_");
    if (!sp.is_none()) {
        xan_t15_space_err(sp)
    } else if (!rs.is_none()) {
        cons(None, concat("Trait error: symbol ", rs.to_string(), " uses the reserved __xt15_ namespace"))
    } else if (!xan_t15_rec_impl_err(forms).is_none()) {
        cons(None, xan_t15_rec_impl_err(forms))
    } else {
        xan_let_ok(tf(xan_t15_traits(forms))(), xan_t15_records(tf))
    }
}

/// Canonical key of a type expression (the reader already case-folds symbols).
// local
fn xan_t15_tkey(ty: Val) -> String {
    format_sexp(ty)
}

/// Trait-pass context: #(traits mmap insts pimpls gens legacy assocs sigs) where `traits` maps a Wave-T15 trait to
/// `#(name tps assocs methods supers)`, `mmap` a method to its trait, `insts` a trait to its instances
/// `#(trait tuple defs bindings origin)`, `pimpls` a trait to its parameterized impls, `gens` a constrained generic
/// to `#(name vars constraints form instances)`, `legacy` a single-parameter trait to its concrete impl type keys,
/// `assocs` an associated type to `(trait . index)` and `sigs` a plain def to `(tvars params ret)`.
// local
fn xan_t15_gt(traits: Val, mmap: Val, insts: Val, pimpls: Val, gens: Val, legacy: Val, assocs: Val, sigs: Val) -> Val {
    vec![traits, mmap, insts, pimpls, gens, legacy, assocs, sigs]
}

/// Header type parameters of a trait form, or nil.
// local
fn xan_t15_trait_tps(f: Val) -> Val {
    if (pairp(tail(f)) && pairp(head(tail(f))) && al_truthy(&(xan_proper_list_p(head(tail(f)))))) {
        tail(head(tail(f)))
    } else {
        None
    }
}

/// True when a trait body declares an associated type.
// local
fn xan_t15_has_assoc_p(ms: Val) -> bool {
    if (!pairp(ms)) {
        None
    } else if (pairp(head(ms)) && al_truthy(&(xan_t15_is(head(head(ms)), ":type")))) {
        true
    } else {
        xan_t15_has_assoc_p(tail(ms))
    }
}

/// A Wave-T15 trait: two or more parameters, or associated types.
pub fn xan_t15_trait_p(f: Val) -> bool {
    if pairp(f) {
        if al_eq(head(f), sym("trait")) {
            if al_truthy(&(xan_proper_list_p(f))) {
                if (xan_proper_list_len(xan_t15_trait_tps(f)) >= 2) {
                    true
                } else {
                    xan_t15_has_assoc_p(tail(tail(f)))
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
fn xan_t15_where_hdr_p(hdr: Val) -> bool {
    if pairp(hdr) {
        if al_truthy(&(xan_proper_list_p(hdr))) {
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
fn xan_t15_traits_present_p(forms: Val) -> bool {
    if forms.is_none() {
        None
    } else if al_truthy(&(xan_t15_trait_p(head(forms)))) {
        true
    } else if (pairp(head(forms)) &&
        al_truthy(&(xan_def_head_p(head(head(forms))))) &&
        pairp(tail(head(forms))) &&
        al_truthy(&(xan_t15_where_hdr_p(head(tail(head(forms))))))) {
        true
    } else {
        xan_t15_traits_present_p(tail(forms))
    }
}

/// Shared parameterized-impl rule (design 2.2).
pub fn xan_t15_pimpl_p(f: Val) -> bool {
    if pairp(f) {
        if al_eq(head(f), sym("impl")) {
            if al_truthy(&(xan_proper_list_p(f))) {
                if (xan_proper_list_len(f) >= 3) {
                    {
                        let y = nth(2, f);
                        if pairp(y) {
                            if al_truthy(&(xan_proper_list_p(y))) {
                                (
                                    symbolp(head(y)) &&
                                    (
                                        (!head(y).is_none()) &&
                                        ((!al_truthy(&(xan_def_head_p(head(y))))) && (!al_truthy(&(xan_t15_kw_p(head(y))))))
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
fn xan_t15_chk_tvars(xs: Val, seen: HashMap<String, bool>, what: String) -> Val {
    if xs.is_none() {
        cons(true, None)
    } else if (!(symbolp(head(xs)) && (!head(xs).is_none()))) {
        cons(None, concat("Type error: malformed type parameter in ", what))
    } else if al_truthy(&(xan_t15_space_sym_p(head(xs)))) {
        xan_t15_space_err(head(xs))
    } else if al_truthy(&(xan_t15_kw_p(head(xs)))) {
        cons(None, concat("Type error: keyword ", head(xs).to_string(), " is not a type parameter"))
    } else if seen.contains_key(head(xs).to_string()) {
        cons(
            None,
            concat("Trait error: ", what, " declares type parameter ", head(xs).to_string(), " twice")
        )
    } else {
        xan_t15_chk_tvars(tail(xs), map_put(seen, head(xs).to_string(), true), what)
    }
}

/// True when a symbol occurs in a type outside every projection argument.
// local
fn xan_t15_mentions_p(ty: Val, v: String, assocs: Val) -> bool {
    if (symbolp(ty) && (!ty.is_none())) {
        (ty.to_string() == v)
    } else if (!pairp(ty)) {
        None
    } else if (symbolp(head(ty)) && assocs.contains_key(head(ty).to_string())) {
        None
    } else {
        xan_t15_mentions_list_p(tail(ty), v, assocs)
    }
}

/// xan-t15-mentions-p over a list of types.
// local
fn xan_t15_mentions_list_p(xs: Val, v: String, assocs: Val) -> bool {
    if (!pairp(xs)) {
        None
    } else if al_truthy(&(xan_t15_mentions_p(head(xs), v, assocs))) {
        true
    } else {
        xan_t15_mentions_list_p(tail(xs), v, assocs)
    }
}

/// Parse a method spec `(m ((x T) ...) -> R ...)` or default `(def m ((x T) ...) -> R body...)` into
/// `#(name params ret tail default)`.
// local
fn xan_t15_parse_method(m: Val) -> Val {
    let is_def = xan_def_head_p(head(m));
    let nm = (if al_truthy(&(is_def)) { head(tail(m)) } else { head(m) });
    let ps = (if al_truthy(&(is_def)) { nth(2, m) } else { head(tail(m)) });
    let rest = (if al_truthy(&(is_def)) { tail(tail(tail(m))) } else { tail(tail(m)) });
    let rt = if (pairp(rest) && al_truthy(&(xan_arrow_sym_p(head(rest)))) && pairp(tail(rest))) {
        head(tail(rest))
    } else {
        None
    };
    vec![string_downcase(nm.to_string()), ps, rt, rest, (if al_truthy(&(is_def)) { m } else { None })]
}

/// Collect one Wave-T15 trait: parameters, associated types, methods (each mentioning every parameter) and
/// supertrait index maps.
// local
fn xan_t15_add_trait(f: Val, gt: Val) -> Val {
    let nm = string_downcase(head(head(tail(f))).to_string());
    let tps = xan_t15_trait_tps(f);
    xan_let_ok(
        (_n(
            if al_truthy(&(xan_t15_space_sym_p(head(head(tail(f)))))) {
                xan_t15_space_err(head(head(tail(f))))
            } else {
                cons(true, None)
            }
        ))(
            _p_2(xan_t15_chk_tvars(tps, HashMap::new(), concat("trait ", nm))),
            body(xan_t15_trait_body(tail(tail(f)), HashMap::new(), None, None, None))
        ),
        {
            let assocs = al_at(body, 0);
            let methods = al_at(body, 1);
            let supers = al_at(body, 2);
            xan_let_ok(
                (_m(xan_t15_chk_methods(methods, tps, assocs, nm)))(
                    _s(xan_t15_chk_supers(supers, tps, nm)),
                    _c(
                        {
                            let mc = xan_t15_name_clash(xan_t15_mnames(methods, None), al_at(gt, 1));
                            let ac = xan_t15_name_clash(map_keys(assocs), al_at(gt, 6));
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
                    xan_t15_gt(map_put(al_at(gt, 0), nm, vec![nm, xan_t15_strs(tps), assocs, methods, supers]), xan_t15_reg_methods(methods, nm, al_at(gt, 1)), al_at(gt, 2), al_at(gt, 3), al_at(gt, 4), al_at(gt, 5), xan_t15_reg_assocs(map_keys(assocs), nm, al_at(gt, 6)), al_at(gt, 7))
                )
            )
        }
    )
}

/// Names of a symbol list as strings.
// local
fn xan_t15_strs(xs: Val) -> Val {
    if (!pairp(xs)) {
        None
    } else {
        cons(head(xs).to_string(), xan_t15_strs(tail(xs)))
    }
}

/// Parse a trait body into `(vec assocs methods supers)` (assocs: name -> bounds).
// local
fn xan_t15_trait_body(ms: Val, assocs: Val, methods: Val, supers: Val, err: Val) -> Val {
    if (!pairp(ms)) {
        cons(true, vec![assocs, reverse(methods), supers])
    } else if al_truthy(&(xan_t15_is(head(ms), ":super"))) {
        if (!pairp(tail(ms))) {
            cons(None, "Trait error: :super needs a supertrait")
        } else {
            xan_t15_trait_body(tail(tail(ms)), assocs, methods, xan_t15_super_list(head(tail(ms))), err)
        }
    } else if (pairp(head(ms)) && al_truthy(&(xan_t15_is(head(head(ms)), ":type")))) {
        let d = head(ms);
        if (!(pairp(tail(d)) && symbolp(head(tail(d))) && (!head(tail(d)).is_none()))) {
            cons(None, "Trait error: malformed associated type")
        } else if al_truthy(&(xan_t15_space_sym_p(head(tail(d))))) {
            xan_t15_space_err(head(tail(d)))
        } else if assocs.contains_key(head(tail(d)).to_string()) {
            cons(None, concat("Trait error: associated type ", head(tail(d)).to_string(), " declared twice"))
        } else {
            xan_t15_trait_body(tail(ms), map_put(assocs, head(tail(d)).to_string(), xan_t15_strs(tail(tail(d)))), methods, supers, err)
        }
    } else if (pairp(head(ms)) && symbolp(head(head(ms))) && al_truthy(&(xan_proper_list_p(head(ms))))) {
        xan_t15_trait_body(tail(ms), assocs, cons(xan_t15_parse_method(head(ms)), methods), supers, err)
    } else {
        cons(None, "Trait error: malformed trait entry")
    }
}

/// Normalize a `:super` spec to a list of `(Super tp ...)` forms.
// local
fn xan_t15_super_list(sv: Val) -> Val {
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
fn xan_t15_chk_methods(ms: Val, tps: Val, assocs: Val, tn: String) -> Val {
    if ms.is_none() {
        cons(true, None)
    } else if al_truthy(&(xan_t9c_reserved_name_p(string_to_symbol(al_at(head(ms), 0))))) {
        cons(None, concat("Trait error: method name ", al_at(head(ms), 0), " is reserved"))
    } else {
        let miss = xan_t15_first_unmentioned(tps, head(ms), assocs);
        if miss.is_none() {
            xan_t15_chk_methods(tail(ms), tps, assocs, tn)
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
fn xan_t15_first_unmentioned(tps: Val, m: Val, assocs: Val) -> Val {
    if tps.is_none() {
        None
    } else if (al_truthy(&(xan_t15_mentions_list_p(xan_t15_param_tys(al_at(m, 1), None), head(tps).to_string(), assocs))) ||
        al_truthy(&(xan_t15_mentions_p(al_at(m, 2), head(tps).to_string(), assocs)))) {
        xan_t15_first_unmentioned(tail(tps), m, assocs)
    } else {
        head(tps).to_string()
    }
}

/// Every supertrait argument is one of the declaring trait's parameters.
// local
fn xan_t15_chk_supers(ss: Val, tps: Val, tn: String) -> Val {
    if ss.is_none() {
        cons(true, None)
    } else if (!(pairp(head(ss)) &&
        symbolp(head(head(ss))) &&
        al_truthy(&(xan_t15_all_in(tail(head(ss)), tps))))) {
        cons(None, concat("Trait error: malformed supertrait of ", tn))
    } else {
        xan_t15_chk_supers(tail(ss), tps, tn)
    }
}

/// True when every element of `xs` is a member of `ys`.
// local
fn xan_t15_all_in(xs: Val, ys: Val) -> bool {
    if xs.is_none() {
        true
    } else if al_truthy(&(member(head(xs), ys))) {
        xan_t15_all_in(tail(xs), ys)
    } else {
        None
    }
}

/// Register a trait's method names.
// local
fn xan_t15_reg_methods(ms: Val, tn: String, mmap: Val) -> Val {
    if ms.is_none() {
        mmap
    } else {
        xan_t15_reg_methods(tail(ms), tn, map_put(mmap, al_at(head(ms), 0), tn))
    }
}

/// First name already registered by another trait (methods and associated types share one namespace per kind).
// local
fn xan_t15_name_clash(names: Val, m: HashMap<String, String>) -> Val {
    if names.is_none() {
        None
    } else if m.contains_key(head(names)) {
        head(names)
    } else {
        xan_t15_name_clash(tail(names), m)
    }
}

/// Method names of a method record list.
// local
fn xan_t15_mnames(ms: Val, acc: Val) -> Val {
    if ms.is_none() {
        reverse(acc)
    } else {
        xan_t15_mnames(tail(ms), cons(al_at(head(ms), 0), acc))
    }
}

/// Register a trait's associated type names.
// local
fn xan_t15_reg_assocs(ks: Val, tn: String, amap: Val) -> Val {
    if ks.is_none() {
        amap
    } else {
        xan_t15_reg_assocs(tail(ks), tn, map_put(amap, head(ks), tn))
    }
}

/// Substitute type variables (a string-keyed map to types) in a type.
pub fn xan_t15_tsubst(ty: Val, bm: Val) -> Val {
    if (symbolp(ty) && (!ty.is_none()) && bm.contains_key(ty.to_string())) {
        bm.get(ty.to_string())
    } else if (!pairp(ty)) {
        ty
    } else if al_eq(head(ty), sym("quote")) {
        ty
    } else {
        cons(xan_t15_tsubst(head(ty), bm), xan_t15_tsubst_list(tail(ty), bm))
    }
}

/// xan-t15-tsubst over a list.
// local
fn xan_t15_tsubst_list(xs: Val, bm: Val) -> Val {
    if (!pairp(xs)) {
        xs
    } else {
        cons(xan_t15_tsubst(head(xs), bm), xan_t15_tsubst_list(tail(xs), bm))
    }
}

/// An imprecise inferred type that binds nothing and contradicts nothing (design 2.6.1).
// local
fn xan_t15_wild_p(aty: Val) -> bool {
    (if aty.is_none() { true } else { al_or(xan_t15_is(aty, "any"), || al_eq(aty, 0)) })
}

/// Checked matcher: match a declared type over `vars` against an inferred type, extending `bm`. Fails on a
/// constructor or arity mismatch or a conflicting binding; projections are skipped (matched after the rest).
pub fn xan_t15_match(pty: Val, aty: Val, vars: Val, bm: Val, assocs: Val) -> Val {
    if al_truthy(&(xan_t15_wild_p(aty))) {
        cons(true, bm)
    } else if (symbolp(pty) && (!pty.is_none()) && al_truthy(&(member(pty.to_string(), vars)))) {
        if (!bm.contains_key(pty.to_string())) {
            cons(true, map_put(bm, pty.to_string(), aty))
        } else if (xan_t15_tkey(bm.get(pty.to_string())) == xan_t15_tkey(aty)) {
            cons(true, bm)
        } else {
            cons(None, bm)
        }
    } else if (pairp(pty) && symbolp(head(pty)) && assocs.contains_key(head(pty).to_string())) {
        cons(true, bm)
    } else if (symbolp(pty) && (!pty.is_none()) && assocs.contains_key(pty.to_string())) {
        cons(true, bm)
    } else if (!pairp(pty)) {
        cons((xan_t15_tkey(pty) == xan_t15_tkey(aty)), bm)
    } else if (symbolp(aty) && al_truthy(&(xan_t15_is(aty, string_downcase(head(pty).to_string()))))) {
        cons(true, bm)
    } else if (!(pairp(aty) &&
        al_truthy(&(xan_proper_list_p(aty))) &&
        al_eq(head(aty), head(pty)) &&
        (xan_proper_list_len(aty) == xan_proper_list_len(pty)))) {
        cons(None, bm)
    } else {
        xan_t15_match_list(tail(pty), tail(aty), vars, bm, assocs)
    }
}

/// xan-t15-match over two equal-length lists.
// local
fn xan_t15_match_list(ps: Val, as_: Val, vars: Val, bm: Val, assocs: Val) -> Val {
    if (!pairp(ps)) {
        cons(true, bm)
    } else {
        let r = xan_t15_match(head(ps), head(as_), vars, bm, assocs);
        if head(r).is_none() {
            r
        } else {
            xan_t15_match_list(tail(ps), tail(as_), vars, tail(r), assocs)
        }
    }
}

/// Most normalization steps one top-level form may spend (design 2.6 step 7).
// local
fn xan_t15_budget() -> Val {
    4096
}

/// Normalize every projection in a concrete type through the instance table; returns `(cons ok ty-or-err)`.
/// Unresolvable projections fail closed; the step budget bounds cyclic bindings.
pub fn xan_t15_norm(ty: Val, gt: Val, fuel: i64) -> Val {
    if (fuel <= 0) {
        cons(None, "Type error: trait resolution exceeded its work budget")
    } else if (!pairp(ty)) {
        cons(true, ty)
    } else if al_eq(head(ty), sym("quote")) {
        cons(true, ty)
    } else {
        let args = xan_t15_norm_list(tail(ty), gt, al_wrap((fuel - 1)), None);
        if head(args).is_none() {
            args
        } else if (symbolp(head(ty)) && (al_at(gt, 6)).contains_key(head(ty).to_string())) {
            let b = xan_t15_proj_binding(head(ty).to_string(), tail(args), gt);
            if head(b).is_none() {
                b
            } else {
                xan_t15_norm(tail(b), gt, al_wrap((fuel - 8)))
            }
        } else {
            cons(true, cons(head(ty), tail(args)))
        }
    }
}

/// xan-t15-norm over a list of types.
// local
fn xan_t15_norm_list(xs: Val, gt: Val, fuel: i64, acc: Val) -> Val {
    if (!pairp(xs)) {
        cons(true, reverse(acc))
    } else {
        let r = xan_t15_norm(head(xs), gt, fuel);
        if head(r).is_none() {
            r
        } else {
            xan_t15_norm_list(tail(xs), gt, fuel, cons(tail(r), acc))
        }
    }
}

/// The binding of associated type `a` at a concrete tuple, through the instance table.
// local
fn xan_t15_proj_binding(a: String, tuple_2: Val, gt: Val) -> Val {
    let tn = (al_at(gt, 6)).get(a);
    let inst = xan_t15_find_inst(tn, tuple_2, gt);
    if inst.is_none() {
        cons(None, concat("Type error: projection (", a, " ", xan_t15_tuple_text(tuple_2), ") has no impl"))
    } else {
        cons(true, al_map_get_or(al_at(inst, 3), a, None))
    }
}

/// Space-separated type keys of a tuple.
// local
fn xan_t15_tuple_text(tuple_2: Val) -> String {
    if tuple_2.is_none() {
        ""
    } else if tail(tuple_2).is_none() {
        xan_t15_tkey(head(tuple_2))
    } else {
        concat(xan_t15_tkey(head(tuple_2)), " ", xan_t15_tuple_text(tail(tuple_2)))
    }
}

/// Instance of trait `tn` at an exact tuple, or nil.
pub fn xan_t15_find_inst(tn: String, tuple_2: Val, gt: Val) -> Val {
    xan_t15_find_inst_loop(al_map_get_or(al_at(gt, 2), tn, None), xan_t15_tkey(tuple_2))
}

/// Loop of xan-t15-find-inst.
// local
fn xan_t15_find_inst_loop(is: Val, k: String) -> Val {
    if is.is_none() {
        None
    } else if (xan_t15_tkey(al_at(head(is), 1)) == k) {
        head(is)
    } else {
        xan_t15_find_inst_loop(tail(is), k)
    }
}

/// Split impl members into `(vec defs bindings)` (method name -> def form, associated type -> bound type).
// local
fn xan_t15_impl_members(ms: Val, defs: Val, binds: Val, tn: String) -> Val {
    if (!pairp(ms)) {
        cons(true, vec![defs, binds])
    } else if (pairp(head(ms)) &&
        al_truthy(&(xan_def_head_p(head(head(ms))))) &&
        pairp(tail(head(ms))) &&
        symbolp(head(tail(head(ms))))) {
        let mn = string_downcase(head(tail(head(ms))).to_string());
        if defs.contains_key(mn) {
            cons(None, concat("Impl error: method ", mn, " defined twice in an impl of ", tn))
        } else {
            xan_t15_impl_members(tail(ms), map_put(defs, mn, head(ms)), binds, tn)
        }
    } else if (pairp(head(ms)) &&
        al_truthy(&(xan_t15_is(head(head(ms)), ":type"))) &&
        (xan_proper_list_len(head(ms)) == 3) &&
        symbolp(head(tail(head(ms))))) {
        let an = head(tail(head(ms))).to_string();
        if binds.contains_key(an) {
            cons(None, concat("Impl error: associated type ", an, " bound twice in an impl of ", tn))
        } else {
            xan_t15_impl_members(tail(ms), defs, map_put(binds, an, nth(2, head(ms))), tn)
        }
    } else {
        cons(None, concat("Impl error: malformed impl member in an impl of ", tn))
    }
}

/// Every method is defined or defaulted, every defined name is a method, and every associated type is bound once.
// local
fn xan_t15_chk_impl(tr: Val, defs: Val, binds: Val, what: String) -> Val {
    let missing = xan_t15_missing_method(al_at(tr, 3), defs);
    let unknown = xan_t15_unknown_key(map_keys(defs), xan_t15_method_names(al_at(tr, 3), HashMap::new()));
    let unbound = xan_t15_unknown_key(map_keys(al_at(tr, 2)), binds);
    let stray = xan_t15_unknown_key(map_keys(binds), al_at(tr, 2));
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
fn xan_t15_missing_method(ms: Val, defs: Val) -> Val {
    if ms.is_none() {
        None
    } else if (defs.contains_key(al_at(head(ms), 0)) || (!((al_at(head(ms), 4)).is_none()))) {
        xan_t15_missing_method(tail(ms), defs)
    } else {
        al_at(head(ms), 0)
    }
}

/// Method names as a set.
// local
fn xan_t15_method_names(ms: Val, acc: Val) -> Val {
    if ms.is_none() {
        acc
    } else {
        xan_t15_method_names(tail(ms), map_put(acc, al_at(head(ms), 0), true))
    }
}

/// First key absent from a map.
// local
fn xan_t15_unknown_key(ks: Val, m: Val) -> Val {
    if ks.is_none() {
        None
    } else if m.contains_key(head(ks)) {
        xan_t15_unknown_key(tail(ks), m)
    } else {
        head(ks)
    }
}

/// An impl target: a non-space type name or a symbol-headed type, never a structural record.
// local
fn xan_t15_target_bad(ts: Val) -> Val {
    if (!pairp(ts)) {
        None
    } else if al_truthy(&(xan_t15_space_sym_p(head(ts)))) {
        concat("Type error: type name |", head(ts).to_string(), "| is reserved: names may not start with a space")
    } else if al_truthy(&(xan_t15_rec_form_p(head(ts)))) {
        "Impl error: a structural record type cannot be an impl target; wrap it in a struct"
    } else if (!((symbolp(head(ts)) && (!head(ts).is_none()) && (!al_truthy(&(xan_t15_kw_p(head(ts)))))) ||
        (pairp(head(ts)) && al_truthy(&(xan_proper_list_p(head(ts)))) && symbolp(head(head(ts)))))) {
        "Impl error: malformed impl target"
    } else {
        xan_t15_target_bad(tail(ts))
    }
}

/// Collect one concrete impl of a Wave-T15 trait as an instance.
// local
fn xan_t15_add_cimpl(f: Val, gt: Val) -> Val {
    let tn = string_downcase(head(head(tail(f))).to_string());
    let tr = (al_at(gt, 0)).get(tn);
    let tuple_2 = tail(head(tail(f)));
    if (!(xan_proper_list_len(tuple_2) == xan_proper_list_len(al_at(tr, 1)))) {
        cons(
            None,
            concat("Type error: trait ", tn, " expects ", (xan_proper_list_len(al_at(tr, 1))).to_string(), " type arguments, got ", xan_proper_list_len(tuple_2).to_string())
        )
    } else if (!xan_t15_target_bad(tuple_2).is_none()) {
        cons(None, xan_t15_target_bad(tuple_2))
    } else {
        xan_let_ok(
            (mb(xan_t15_impl_members(tail(tail(f)), HashMap::new(), HashMap::new(), tn)))(_c(xan_t15_chk_impl(tr, al_at(mb, 0), al_at(mb, 1), xan_t15_tuple_text(tuple_2)))),
            cons(
                true,
                xan_t15_gt(al_at(gt, 0), al_at(gt, 1), map_put(al_at(gt, 2), tn, xan_append_fast(
                    al_map_get_or(al_at(gt, 2), tn, None),
                    vec![vec![tn, tuple_2, al_at(mb, 0), al_at(mb, 1), sym("concrete")]]
                )), al_at(gt, 3), al_at(gt, 4), al_at(gt, 5), al_at(gt, 6), al_at(gt, 7))
            )
        )
    }
}

/// Variables of a parameterized impl's declarations, with their single-parameter bounds: `((var bound ...) ...)`.
// local
fn xan_t15_pdecls(ds: Val, acc: Val) -> Val {
    if (!pairp(ds)) {
        reverse(acc)
    } else if pairp(head(ds)) {
        xan_t15_pdecls(tail(ds), cons(xan_t15_strs(head(ds)), acc))
    } else {
        xan_t15_pdecls(tail(ds), cons(vec![head(ds).to_string()], acc))
    }
}

/// Every impl variable occurring in a pattern list, in order (so repeats are visible).
// local
fn xan_t15_pat_vars(ps: Val, vars: Val, acc: Val) -> Val {
    if (!pairp(ps)) {
        acc
    } else if (symbolp(head(ps)) && (!head(ps).is_none()) && al_truthy(&(member(head(ps).to_string(), vars)))) {
        xan_t15_pat_vars(tail(ps), vars, cons(head(ps).to_string(), acc))
    } else if pairp(head(ps)) {
        xan_t15_pat_vars(tail(ps), vars, xan_t15_pat_vars(tail(head(ps)), vars, acc))
    } else {
        xan_t15_pat_vars(tail(ps), vars, acc)
    }
}

/// First repeated element of a list.
// local
fn xan_t15_first_dup(xs: Val, seen: HashMap<String, bool>) -> Val {
    if xs.is_none() {
        None
    } else if seen.contains_key(head(xs)) {
        head(xs)
    } else {
        xan_t15_first_dup(tail(xs), map_put(seen, head(xs), true))
    }
}

/// True when some pattern position is not a bare impl variable.
// local
fn xan_t15_anchored_p(ps: Val, vars: Val) -> bool {
    if (!pairp(ps)) {
        None
    } else if (symbolp(head(ps)) && al_truthy(&(member(head(ps).to_string(), vars)))) {
        xan_t15_anchored_p(tail(ps), vars)
    } else {
        true
    }
}

/// Collect one parameterized impl of a Wave-T15 trait: linear anchored patterns over its declared variables.
// local
fn xan_t15_add_pimpl(f: Val, gt: Val) -> Val {
    let head_2 = nth(2, f);
    let tn = string_downcase(head(head_2).to_string());
    let tr = (al_at(gt, 0)).get(tn);
    let decls = xan_t15_pdecls(head(tail(f)), None);
    let vars = xan_t15_map_car(decls);
    let pats = tail(head_2);
    xan_let_ok(
        (_v(xan_t15_chk_tvars(xan_t15_syms(vars), HashMap::new(), concat("an impl of ", tn))))(mb(xan_t15_impl_members(xan_t15_dropn(f, 3), HashMap::new(), HashMap::new(), tn))),
        (if (!(xan_proper_list_len(pats) == xan_proper_list_len(al_at(tr, 1)))) { cons(
            None,
            concat("Type error: trait ", tn, " expects ", (xan_proper_list_len(al_at(tr, 1))).to_string(), " type arguments, got ", xan_proper_list_len(pats).to_string())
        ) } else { (if (!xan_t15_target_bad(pats).is_none()) { cons(None, xan_t15_target_bad(pats)) } else { (if (!((xan_t15_first_dup(xan_t15_pat_vars(pats, vars, None), HashMap::new())).is_none())) { cons(
            None,
            concat("Impl error: impl variable ", xan_t15_first_dup(xan_t15_pat_vars(pats, vars, None), HashMap::new()), " occurs twice in the target of trait ", tn)
        ) } else { (if (!(al_truthy(&(xan_t15_anchored_p(pats, vars))))) { cons(None, concat("Impl error: impl of ", tn, " must anchor at least one position")) } else { xan_let_ok(
            (_c(xan_t15_chk_impl(tr, al_at(mb, 0), al_at(mb, 1), xan_t15_tuple_text(pats))))(),
            cons(
                true,
                xan_t15_gt(al_at(gt, 0), al_at(gt, 1), al_at(gt, 2), map_put(al_at(gt, 3), tn, cons(vec![tn, decls, pats, al_at(mb, 0), al_at(mb, 1)], al_map_get_or(al_at(gt, 3), tn, None))), al_at(gt, 4), al_at(gt, 5), al_at(gt, 6), al_at(gt, 7))
            )
        ) }) }) }) })
    )
}

/// First elements of a list of lists.
// local
fn xan_t15_map_car(xs: Val) -> Val {
    if (!pairp(xs)) {
        None
    } else {
        cons(head(head(xs)), xan_t15_map_car(tail(xs)))
    }
}

/// Strings as symbols.
// local
fn xan_t15_syms(xs: Val) -> Val {
    if (!pairp(xs)) {
        None
    } else {
        cons(string_to_symbol(head(xs)), xan_t15_syms(tail(xs)))
    }
}

/// Instantiate a parameterized impl at a concrete tuple when its patterns match and its variable bounds hold.
// local
fn xan_t15_pimpl_try(pi: Val, tuple_2: Val, gt: Val) -> Val {
    let vars = xan_t15_map_car(al_at(pi, 1));
    let m = xan_t15_match_list(al_at(pi, 2), tuple_2, vars, HashMap::new(), HashMap::new());
    if (head(m).is_none() ||
        (!(al_truthy(&(xan_t15_all_bound(vars, tail(m)))))) ||
        (!(al_truthy(&(xan_t15_bounds_ok(al_at(pi, 1), tail(m), gt)))))) {
        None
    } else {
        vec![
            al_at(pi, 0),
            tuple_2,
            xan_t15_subst_defs(map_keys(al_at(pi, 3)), al_at(pi, 3), tail(m), HashMap::new()),
            xan_t15_subst_binds(map_keys(al_at(pi, 4)), al_at(pi, 4), tail(m), HashMap::new()),
            sym("param")
        ]
    }
}

/// True when every variable is bound.
// local
fn xan_t15_all_bound(vars: Val, bm: Val) -> bool {
    if vars.is_none() {
        true
    } else if bm.contains_key(head(vars)) {
        xan_t15_all_bound(tail(vars), bm)
    } else {
        None
    }
}

/// Single-parameter bounds of impl variables, checked against legacy impls and Wave-T15 instances.
// local
fn xan_t15_bounds_ok(decls: Val, bm: Val, gt: Val) -> bool {
    if decls.is_none() {
        true
    } else if al_truthy(&(xan_t15_has_all(tail(head(decls)), bm.get(head(head(decls))), gt))) {
        xan_t15_bounds_ok(tail(decls), bm, gt)
    } else {
        None
    }
}

/// True when a type implements every listed single-parameter trait.
// local
fn xan_t15_has_all(trs: Val, ty: Val, gt: Val) -> bool {
    if trs.is_none() {
        true
    } else if al_truthy(&(xan_t15_has_impl1(head(trs), ty, gt))) {
        xan_t15_has_all(tail(trs), ty, gt)
    } else {
        None
    }
}

/// True when a type implements a single-parameter trait: a legacy concrete impl or a Wave-T15 instance. A legacy
/// parameterized impl never counts here (its element bounds are not re-checked), so such a bound fails closed.
pub fn xan_t15_has_impl1(tn: String, ty: Val, gt: Val) -> bool {
    (
        (!((member(xan_t15_tkey(ty), al_map_get_or(al_at(gt, 5), tn, None))).is_none())) ||
        (!((xan_t15_find_inst(tn, vec![ty], gt)).is_none()))
    )
}

/// Substitute impl variables in the parameter and return annotations of every member def.
// local
fn xan_t15_subst_defs(ks: Val, defs: Val, bm: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        xan_t15_subst_defs(tail(ks), defs, bm, map_put(acc, head(ks), xan_t15_subst_def(defs.get(head(ks)), bm)))
    }
}

/// Substitute impl variables in the bound types of associated types.
// local
fn xan_t15_subst_binds(ks: Val, binds: Val, bm: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        xan_t15_subst_binds(tail(ks), binds, bm, map_put(acc, head(ks), xan_t15_tsubst(binds.get(head(ks)), bm)))
    }
}

/// Substitute type variables in a def's annotations (value symbols of the same spelling are untouched).
pub fn xan_t15_subst_def(d: Val, bm: Val) -> Val {
    xan_t15_map_annots(d, (|ty| {
        xan_t15_tsubst(ty, bm)
    }))
}

/// Apply a type function to every annotation of a def: parameter types, the return type, typed let binders and
/// lambda parameters and returns in the body.
pub fn xan_t15_map_annots(d: Val, fn_: Val) -> Val {
    let sp = xan_t15_split_tail(tail(tail(tail(d))));
    xan_append_fast(
        vec![head(d), head(tail(d)), xan_t15_ma_params(nth(2, d), fn_)],
        xan_append_fast(xan_t15_ma_prefix(head(sp), fn_), xan_t15_ma_body_list(tail(sp), fn_))
    )
}

/// Map the `-> R` part of a def prefix.
// local
fn xan_t15_ma_prefix(pre: Val, fn_: Val) -> Val {
    if (pairp(pre) && al_truthy(&(xan_arrow_sym_p(head(pre)))) && pairp(tail(pre))) {
        cons(head(pre), cons(fn_(head(tail(pre))), tail(tail(pre))))
    } else {
        pre
    }
}

/// Map the types of a parameter list.
// local
fn xan_t15_ma_params(ps: Val, fn_: Val) -> Val {
    if (!pairp(ps)) {
        ps
    } else if (pairp(head(ps)) && pairp(tail(head(ps)))) {
        cons(
            cons(head(head(ps)), cons(fn_(head(tail(head(ps)))), tail(tail(head(ps))))),
            xan_t15_ma_params(tail(ps), fn_)
        )
    } else {
        cons(head(ps), xan_t15_ma_params(tail(ps), fn_))
    }
}

/// Map the annotations of a list of body forms.
// local
fn xan_t15_ma_body_list(xs: Val, fn_: Val) -> Val {
    if (!pairp(xs)) {
        xs
    } else {
        cons(xan_t15_ma_body(head(xs), fn_), xan_t15_ma_body_list(tail(xs), fn_))
    }
}

/// Map the annotations of one body form.
// local
fn xan_t15_ma_body(e: Val, fn_: Val) -> Val {
    if (!(pairp(e) && al_truthy(&(xan_proper_list_p(e))))) {
        e
    } else if al_eq(head(e), sym("quote")) {
        e
    } else if (al_truthy(&(member(head(e), vec![sym("let"), sym("let*")]))) &&
        pairp(tail(e)) &&
        al_truthy(&(xan_proper_list_p(head(tail(e)))))) {
        cons(
            head(e),
            cons(xan_t15_ma_binders(head(tail(e)), fn_), xan_t15_ma_body_list(tail(tail(e)), fn_))
        )
    } else if (al_eq(head(e), sym("lambda")) &&
        pairp(tail(e)) &&
        al_truthy(&(xan_proper_list_p(head(tail(e)))))) {
        cons(
            sym("lambda"),
            cons(
                xan_t15_ma_params(head(tail(e)), fn_),
                if (pairp(tail(tail(e))) && al_truthy(&(xan_arrow_sym_p(nth(2, e)))) && pairp(tail(tail(tail(e))))) {
                    cons(nth(2, e), cons(fn_(nth(3, e)), xan_t15_ma_body_list(tail(tail(tail(tail(e)))), fn_)))
                } else {
                    xan_t15_ma_body_list(tail(tail(e)), fn_)
                }
            )
        )
    } else {
        cons(head(e), xan_t15_ma_body_list(tail(e), fn_))
    }
}

/// Map typed let binders.
// local
fn xan_t15_ma_binders(bs: Val, fn_: Val) -> Val {
    if (!pairp(bs)) {
        bs
    } else if (pairp(head(bs)) && pairp(head(head(bs))) && pairp(tail(head(head(bs))))) {
        cons(
            cons(
                vec![head(head(head(bs))), fn_(head(tail(head(head(bs)))))],
                xan_t15_ma_body_list(tail(head(bs)), fn_)
            ),
            xan_t15_ma_binders(tail(bs), fn_)
        )
    } else {
        cons(xan_t15_ma_body_list(head(bs), fn_), xan_t15_ma_binders(tail(bs), fn_))
    }
}

/// Two impl target positions unify (a bare impl variable unifies with anything).
// local
fn xan_t15_unify_pos(p: Val, q: Val, vp: Val, vq: Val) -> bool {
    if (symbolp(p) && (!p.is_none()) && al_truthy(&(member(p.to_string(), vp)))) {
        true
    } else if (symbolp(q) && (!q.is_none()) && al_truthy(&(member(q.to_string(), vq)))) {
        true
    } else if (pairp(p) &&
        pairp(q) &&
        al_eq(head(p), head(q)) &&
        (xan_proper_list_len(p) == xan_proper_list_len(q))) {
        xan_t15_unify_list(tail(p), tail(q), vp, vq)
    } else {
        (xan_t15_tkey(p) == xan_t15_tkey(q))
    }
}

/// xan-t15-unify-pos over two equal-length position lists.
// local
fn xan_t15_unify_list(ps: Val, qs: Val, vp: Val, vq: Val) -> bool {
    if (!pairp(ps)) {
        true
    } else if al_truthy(&(xan_t15_unify_pos(head(ps), head(qs), vp, vq))) {
        xan_t15_unify_list(tail(ps), tail(qs), vp, vq)
    } else {
        None
    }
}

/// Coherence (design 2.5): no two impls of one trait may have unifying target tuples.
// local
fn xan_t15_chk_overlap(tns: Val, gt: Val) -> Val {
    if tns.is_none() {
        cons(true, None)
    } else {
        let tn = head(tns);
        let pats = xan_append_fast(
            xan_t15_inst_pats(al_map_get_or(al_at(gt, 2), tn, None), None),
            xan_t15_pimpl_pats(al_map_get_or(al_at(gt, 3), tn, None), None)
        );
        let bad = xan_t15_first_overlap(pats);
        if bad.is_none() {
            xan_t15_chk_overlap(tail(tns), gt)
        } else {
            cons(None, concat("Impl error: overlapping impls of trait ", tn, " for ", bad))
        }
    }
}

/// Concrete impl targets as `(tuple . vars)` (instances made from parameterized impls are covered by their pattern).
// local
fn xan_t15_inst_pats(is: Val, acc: Val) -> Val {
    if is.is_none() {
        acc
    } else if al_eq(al_at(head(is), 4), sym("concrete")) {
        xan_t15_inst_pats(tail(is), cons(cons(al_at(head(is), 1), None), acc))
    } else {
        xan_t15_inst_pats(tail(is), acc)
    }
}

/// Parameterized impl targets as `(patterns . vars)`.
// local
fn xan_t15_pimpl_pats(ps: Val, acc: Val) -> Val {
    if ps.is_none() {
        acc
    } else {
        xan_t15_pimpl_pats(tail(ps), cons(cons(al_at(head(ps), 2), xan_t15_map_car(al_at(head(ps), 1))), acc))
    }
}

/// First overlapping pair, described as `<t1> and <t2>`.
// local
fn xan_t15_first_overlap(pats: Val) -> Val {
    if pats.is_none() {
        None
    } else {
        let hit = xan_t15_overlap_with(head(pats), tail(pats));
        if hit.is_none() {
            xan_t15_first_overlap(tail(pats))
        } else {
            hit
        }
    }
}

/// Overlap of one target with any later one.
// local
fn xan_t15_overlap_with(p: Val, qs: Val) -> Val {
    if qs.is_none() {
        None
    } else if al_truthy(&(xan_t15_unify_list(head(p), head(head(qs)), tail(p), tail(head(qs))))) {
        concat("(", xan_t15_tuple_text(head(p)), ") and (", xan_t15_tuple_text(head(head(qs))), ")")
    } else {
        xan_t15_overlap_with(p, tail(qs))
    }
}

/// A bound associated type must be a modelled type: no function types, no uniqueness and no unresolved projection.
// local
fn xan_t15_modelled_ty_p(ty: Val) -> bool {
    if symbolp(ty) {
        (!(al_truthy(&(xan_sym_bang_p(ty))) || al_truthy(&(xan_t15_is(ty, "fn")))))
    } else if (!(pairp(ty) && al_truthy(&(xan_proper_list_p(ty))) && symbolp(head(ty)))) {
        None
    } else if (al_truthy(&(xan_t15_is(head(ty), "fn"))) ||
        al_truthy(&(xan_sym_bang_p(head(ty)))) ||
        al_eq(head(ty), sym("quote"))) {
        None
    } else {
        xan_t15_modelled_list_p(tail(ty))
    }
}

/// xan-t15-modelled-ty-p over type arguments.
// local
fn xan_t15_modelled_list_p(xs: Val) -> bool {
    if (!pairp(xs)) {
        true
    } else if al_truthy(&(xan_t15_modelled_ty_p(head(xs)))) {
        xan_t15_modelled_list_p(tail(xs))
    } else {
        None
    }
}

/// Per-instance checks: supertrait obligations (through their index maps) and associated type bindings (normalized,
/// modelled and meeting their declared bounds).
// local
fn xan_t15_chk_insts(is: Val, gt: Val) -> Val {
    if is.is_none() {
        cons(true, None)
    } else {
        let inst = head(is);
        let tr = (al_at(gt, 0)).get(al_at(inst, 0));
        xan_let_ok(
            (_s(xan_t15_chk_inst_supers(al_at(tr, 4), tr, inst, gt)))(_b(xan_t15_chk_inst_binds(map_keys(al_at(tr, 2)), tr, inst, gt))),
            xan_t15_chk_insts(tail(is), gt)
        )
    }
}

/// Supertrait obligations of one instance.
// local
fn xan_t15_chk_inst_supers(ss: Val, tr: Val, inst: Val, gt: Val) -> Val {
    if ss.is_none() {
        cons(true, None)
    } else {
        let sup = string_downcase(head(head(ss)).to_string());
        let bm = xan_t15_zip_map(al_at(tr, 1), al_at(inst, 1), HashMap::new());
        let tup = xan_t15_tsubst_list(tail(head(ss)), bm);
        let ok = if (al_at(gt, 0)).contains_key(sup) {
            (!((xan_t15_find_inst(sup, tup, gt)).is_none()))
        } else {
            (if (xan_proper_list_len(tup) == 1) { xan_t15_has_impl1(sup, head(tup), gt) } else { None })
        };
        if al_truthy(&(ok)) {
            xan_t15_chk_inst_supers(tail(ss), tr, inst, gt)
        } else {
            cons(
                None,
                concat("Type error: types (", xan_t15_tuple_text(tup), ") do not implement trait ", sup, " required by the impl of ", al_at(tr, 0), " for (", xan_t15_tuple_text(al_at(inst, 1)), ")")
            )
        }
    }
}

/// Map from names to values, pairwise.
pub fn xan_t15_zip_map(ks: Val, vs: Val, acc: Val) -> Val {
    if ((!pairp(ks)) || (!pairp(vs))) {
        acc
    } else {
        xan_t15_zip_map(tail(ks), tail(vs), map_put(acc, head(ks), head(vs)))
    }
}

/// Associated type bindings of one instance.
// local
fn xan_t15_chk_inst_binds(as_: Val, tr: Val, inst: Val, gt: Val) -> Val {
    if as_.is_none() {
        cons(true, None)
    } else {
        let a = head(as_);
        let n = xan_t15_norm(al_map_get_or(al_at(inst, 3), a, None), gt, xan_t15_budget());
        if head(n).is_none() {
            n
        } else if (!al_truthy(&(xan_t15_modelled_ty_p(tail(n))))) {
            cons(
                None,
                concat("Unmodelled associated type binding: ", a, " = ", xan_t15_tkey(tail(n)), " in the impl of ", al_at(tr, 0), " for (", xan_t15_tuple_text(al_at(inst, 1)), ")")
            )
        } else if (!(al_truthy(&(xan_t15_has_all((al_at(tr, 2)).get(a), tail(n), gt))))) {
            cons(
                None,
                concat("Type error: associated type ", a, " = ", xan_t15_tkey(tail(n)), " does not meet its bounds")
            )
        } else {
            xan_t15_chk_inst_binds(tail(as_), tr, inst, gt)
        }
    }
}

/// Split a generic header tail at `:where` into `(cons pre post)`; `post` is `'none` without `:where`.
// local
fn xan_t15_split_where(xs: Val, acc: Val) -> Val {
    if (!pairp(xs)) {
        cons(reverse(acc), sym("none"))
    } else if al_eq(head(xs), sym(":where")) {
        cons(reverse(acc), tail(xs))
    } else {
        xan_t15_split_where(tail(xs), cons(head(xs), acc))
    }
}

/// Variables and shorthand constraints of a header's pre-`:where` part: `(cons vars constraints)`.
// local
fn xan_t15_pre_vars(ps: Val, vars: Val, cs: Val) -> Val {
    if (!pairp(ps)) {
        cons(reverse(vars), reverse(cs))
    } else if (pairp(head(ps)) && symbolp(head(head(ps)))) {
        xan_t15_pre_vars(tail(ps), cons(head(head(ps)).to_string(), vars), xan_t15_shorthand(tail(head(ps)), head(head(ps)), cs))
    } else if (symbolp(head(ps)) &&
        (!head(ps).is_none()) &&
        (!al_truthy(&(xan_sym_bang_p(head(ps))))) &&
        (!numberp(head(ps)))) {
        xan_t15_pre_vars(tail(ps), cons(head(ps).to_string(), vars), cs)
    } else {
        xan_t15_pre_vars(tail(ps), vars, cs)
    }
}

/// `(a Ord Eq)` means `(Ord a) (Eq a)`.
// local
fn xan_t15_shorthand(trs: Val, v: Val, cs: Val) -> Val {
    if (!pairp(trs)) {
        cs
    } else {
        xan_t15_shorthand(tail(trs), v, cons(vec![head(trs), v], cs))
    }
}

/// True when a header (shorthand or `:where`) involves a Wave-T15 trait, so the generic is monomorphized here.
// local
fn xan_t15_gen_p(hdr: Val, gt: Val) -> bool {
    if pairp(hdr) {
        if al_truthy(&(xan_proper_list_p(hdr))) {
            {
                let sw = xan_t15_split_where(tail(hdr), None);
                if (!(al_eq(tail(sw), sym("none")))) {
                    true
                } else {
                    xan_t15_cs_t15_p(tail(xan_t15_pre_vars(head(sw), None, None)), gt)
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
fn xan_t15_cs_t15_p(cs: Val, gt: Val) -> bool {
    if (!pairp(cs)) {
        None
    } else if (pairp(head(cs)) &&
        symbolp(head(head(cs))) &&
        (al_at(gt, 0)).contains_key(string_downcase(head(head(cs)).to_string()))) {
        true
    } else {
        xan_t15_cs_t15_p(tail(cs), gt)
    }
}

/// True when every constraint is a single-parameter legacy trait over a header variable (left to Wave-T9C).
// local
fn xan_t15_legacy_only_p(cs: Val, vars: Val, gt: Val) -> bool {
    if (!pairp(cs)) {
        true
    } else if (pairp(head(cs)) &&
        (xan_proper_list_len(head(cs)) == 2) &&
        symbolp(head(head(cs))) &&
        (!(al_eq(head(head(cs)), sym("=")))) &&
        (!((al_at(gt, 0)).contains_key(string_downcase(head(head(cs)).to_string())))) &&
        symbolp(head(tail(head(cs)))) &&
        al_truthy(&(member(head(tail(head(cs))).to_string(), vars)))) {
        xan_t15_legacy_only_p(tail(cs), vars, gt)
    } else {
        None
    }
}

/// Rewrite a legacy-only `:where` header into the Wave-T9C shorthand `(f (a Ord Eq) ...)`.
// local
fn xan_t15_to_shorthand(hdr: Val, cs: Val) -> Val {
    cons(head(hdr), xan_t15_shorthand_params(head(xan_t15_split_where(tail(hdr), None)), cs))
}

/// Attach every constraint on a variable to its header entry.
// local
fn xan_t15_shorthand_params(ps: Val, cs: Val) -> Val {
    if (!pairp(ps)) {
        None
    } else {
        let p = head(ps);
        let v = (if pairp(p) { head(p) } else { p });
        let old = (if pairp(p) { tail(p) } else { None });
        let more = xan_t15_traits_on(v, cs);
        cons(
            (if (old.is_none() && more.is_none()) { p } else { cons(v, xan_append_fast(old, more)) }),
            xan_t15_shorthand_params(tail(ps), cs)
        )
    }
}

/// Trait names constraining one variable.
// local
fn xan_t15_traits_on(v: Val, cs: Val) -> Val {
    if (!pairp(cs)) {
        None
    } else if (pairp(head(cs)) && al_eq(head(tail(head(cs))), v)) {
        cons(head(head(cs)), xan_t15_traits_on(v, tail(cs)))
    } else {
        xan_t15_traits_on(v, tail(cs))
    }
}

/// Validate every constraint: known trait at its arity, or an equality over a projection; an empty `:where` and
/// malformed entries are rejected.
// local
fn xan_t15_chk_cs(cs: Val, gt: Val, g: String) -> Val {
    if cs.is_none() {
        cons(true, None)
    } else if (!(pairp(head(cs)) && al_truthy(&(xan_proper_list_p(head(cs)))) && symbolp(head(head(cs))))) {
        cons(None, concat("Type error: malformed constraint in ", g))
    } else if al_eq(head(head(cs)), sym("=")) {
        if ((xan_proper_list_len(head(cs)) == 3) &&
            pairp(head(tail(head(cs)))) &&
            symbolp(head(head(tail(head(cs))))) &&
            (al_at(gt, 6)).contains_key(head(head(tail(head(cs)))).to_string())) {
            xan_t15_chk_cs(tail(cs), gt, g)
        } else {
            cons(None, concat("Type error: malformed equality constraint in ", g))
        }
    } else if (al_at(gt, 0)).contains_key(string_downcase(head(head(cs)).to_string())) {
        let n = xan_proper_list_len(al_at((al_at(gt, 0)).get(string_downcase(head(head(cs)).to_string())), 1));
        if (n == xan_proper_list_len(tail(head(cs)))) {
            xan_t15_chk_cs(tail(cs), gt, g)
        } else {
            cons(
                None,
                concat("Type error: trait ", string_downcase(head(head(cs)).to_string()), " expects ", n.to_string(), " type arguments, got ", xan_proper_list_len(tail(head(cs))).to_string())
            )
        }
    } else if (xan_proper_list_len(head(cs)) == 2) {
        xan_t15_chk_cs(tail(cs), gt, g)
    } else {
        cons(None, concat("Type error: constraint ", format_sexp(head(cs)), " names no known trait"))
    }
}

/// First header variable that occurs in no parameter type and no return type outside projections (design A10).
// local
fn xan_t15_undetermined(vars: Val, ptys: Val, rt: Val, assocs: Val) -> Val {
    if vars.is_none() {
        None
    } else if (al_truthy(&(xan_t15_mentions_list_p(ptys, head(vars), assocs))) ||
        al_truthy(&(xan_t15_mentions_p(rt, head(vars), assocs)))) {
        xan_t15_undetermined(tail(vars), ptys, rt, assocs)
    } else {
        head(vars)
    }
}

/// Projections in a list of types: `((assoc . args) ...)`.
// local
fn xan_t15_projs(stk: Val, assocs: Val, acc: Val) -> Val {
    if stk.is_none() {
        acc
    } else if (!pairp(head(stk))) {
        xan_t15_projs(tail(stk), assocs, acc)
    } else if (symbolp(head(head(stk))) && assocs.contains_key(head(head(stk)).to_string())) {
        xan_t15_projs(tail(stk), assocs, cons(head(stk), acc))
    } else {
        xan_t15_projs(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), assocs, acc)
    }
}

/// Every projection in a signature is entailed by a constraint naming its trait (design 3.4).
// local
fn xan_t15_chk_entail(prs: Val, cs: Val, gt: Val) -> Val {
    if prs.is_none() {
        cons(true, None)
    } else if al_truthy(&(xan_t15_entailed_p((al_at(gt, 6)).get(head(head(prs)).to_string()), tail(head(prs)), cs))) {
        xan_t15_chk_entail(tail(prs), cs, gt)
    } else {
        cons(
            None,
            concat("Type error: projection ", format_sexp(head(prs)), " requires a (", (al_at(gt, 6)).get(head(head(prs)).to_string()), " ", xan_t15_tuple_text(tail(head(prs))), ") constraint")
        )
    }
}

/// True when some constraint is exactly `(Trait args...)`.
// local
fn xan_t15_entailed_p(tn: String, args: Val, cs: Val) -> bool {
    if cs.is_none() {
        None
    } else if (pairp(head(cs)) &&
        symbolp(head(head(cs))) &&
        (string_downcase(head(head(cs)).to_string()) == tn) &&
        (xan_t15_tkey(tail(head(cs))) == xan_t15_tkey(args))) {
        true
    } else {
        xan_t15_entailed_p(tn, args, tail(cs))
    }
}

/// Most instances one generic may have (closed-world enumeration cap, as Wave-T9C).
// local
fn xan_t15_inst_cap() -> Val {
    64
}

/// Closed-world solutions of a constraint list: bindings of header variables under which every Wave-T15
/// constraint has an instance, every legacy bound holds and every equality constraint normalizes equal.
// local
fn xan_t15_solve(cs: Val, vars: Val, sols: Val, gt: Val) -> Val {
    if sols.is_none() {
        None
    } else if cs.is_none() {
        sols
    } else if (xan_proper_list_len(sols) > xan_t15_inst_cap()) {
        sols
    } else {
        xan_t15_solve(tail(cs), vars, xan_t15_solve_one(head(cs), vars, sols, gt, None), gt)
    }
}

/// Extend or filter every solution by one constraint.
// local
fn xan_t15_solve_one(c: Val, vars: Val, sols: Val, gt: Val, acc: Val) -> Val {
    if sols.is_none() {
        acc
    } else {
        xan_t15_solve_one(c, vars, tail(sols), gt, xan_append_fast(xan_t15_extend(c, vars, head(sols), gt), acc))
    }
}

/// All extensions of one solution by one constraint.
// local
fn xan_t15_extend(c: Val, vars: Val, s: Val, gt: Val) -> Val {
    let tn = string_downcase(head(c).to_string());
    if al_eq(head(c), sym("=")) {
        if al_truthy(&(xan_t15_eq_holds(head(tail(c)), nth(2, c), s, gt))) {
            vec![s]
        } else {
            None
        }
    } else if (al_at(gt, 0)).contains_key(tn) {
        xan_t15_ext_insts(tail(c), vars, s, al_map_get_or(al_at(gt, 2), tn, None), None)
    } else if (symbolp(head(tail(c))) && s.contains_key(head(tail(c)).to_string())) {
        if al_truthy(&(xan_t15_has_impl1(tn, s.get(head(tail(c)).to_string()), gt))) {
            vec![s]
        } else {
            None
        }
    } else if symbolp(head(tail(c))) {
        xan_t15_ext_legacy(head(tail(c)).to_string(), s, al_map_get_or(al_at(gt, 5), tn, None), None)
    } else {
        None
    }
}

/// Extensions of a solution through every instance of a Wave-T15 trait.
// local
fn xan_t15_ext_insts(args: Val, vars: Val, s: Val, is: Val, acc: Val) -> Val {
    if is.is_none() {
        acc
    } else {
        let m = xan_t15_match_list(args, al_at(head(is), 1), vars, s, HashMap::new());
        xan_t15_ext_insts(args, vars, s, tail(is), (if al_truthy(&(head(m))) { cons(tail(m), acc) } else { acc }))
    }
}

/// Extensions of a solution through every concrete legacy impl type of a single-parameter trait.
// local
fn xan_t15_ext_legacy(v: String, s: Val, keys: Val, acc: Val) -> Val {
    if keys.is_none() {
        acc
    } else if al_truthy(&(string_eq_at(head(keys), 0, "ctor:"))) {
        xan_t15_ext_legacy(v, s, tail(keys), acc)
    } else {
        let pr = try_parse_lisp(head(keys));
        xan_t15_ext_legacy(v, s, tail(keys), (if al_eq(al_at(pr, 0), sym("ok")) { cons(map_put(s, v, al_at(pr, 1)), acc) } else { acc }))
    }
}

/// An equality constraint holds under a solution when both sides normalize to one type.
// local
fn xan_t15_eq_holds(lhs: Val, rhs: Val, s: Val, gt: Val) -> bool {
    let a = xan_t15_norm(xan_t15_tsubst(lhs, s), gt, xan_t15_budget());
    let b = xan_t15_norm(xan_t15_tsubst(rhs, s), gt, xan_t15_budget());
    if al_truthy(&(head(a))) {
        (if al_truthy(&(head(b))) { (xan_t15_tkey(tail(a)) == xan_t15_tkey(tail(b))) } else { None })
    } else {
        None
    }
}

/// Variables a constraint list mentions (they must all be bound by every solution).
// local
fn xan_t15_cs_vars(cs: Val, vars: Val, acc: Val) -> Val {
    if cs.is_none() {
        acc
    } else {
        xan_t15_cs_vars(tail(cs), vars, xan_t15_vars_in(vec![head(cs)], vars, acc))
    }
}

/// Header variables occurring in a form list.
// local
fn xan_t15_vars_in(stk: Val, vars: Val, acc: Val) -> Val {
    if stk.is_none() {
        acc
    } else if pairp(head(stk)) {
        xan_t15_vars_in(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), vars, acc)
    } else if (symbolp(head(stk)) &&
        (!head(stk).is_none()) &&
        al_truthy(&(member(head(stk).to_string(), vars))) &&
        (!(al_truthy(&(member(head(stk).to_string(), acc)))))) {
        xan_t15_vars_in(tail(stk), vars, cons(head(stk).to_string(), acc))
    } else {
        xan_t15_vars_in(tail(stk), vars, acc)
    }
}

/// Parse and solve one constrained generic: `(vec name vars cvars constraints form sols)`, failing on a header
/// variable no call could determine, an unentailed projection, or zero instances (design 6.1: every requested
/// target must check at least one instance).
// local
fn xan_t15_parse_gen(f: Val, gt: Val) -> Val {
    let hdr = head(tail(f));
    let g = string_downcase(head(hdr).to_string());
    let sw = xan_t15_split_where(tail(hdr), None);
    let pv = xan_t15_pre_vars(head(sw), None, None);
    let vars = head(pv);
    let cs = xan_append_fast(tail(pv), (if al_eq(tail(sw), sym("none")) { None } else { tail(sw) }));
    let sp = xan_t15_split_tail(tail(tail(tail(f))));
    let rt = if (pairp(head(sp)) && al_truthy(&(xan_arrow_sym_p(head(head(sp)))))) {
        head(tail(head(sp)))
    } else {
        None
    };
    let ptys = xan_t15_param_tys(nth(2, f), None);
    xan_let_ok(
        (_v(xan_t15_chk_tvars(xan_t15_syms(vars), HashMap::new(), concat("generic ", g))))(
            _e(
                if ((!(al_eq(tail(sw), sym("none")))) && tail(sw).is_none()) {
                    cons(None, "Type error: :where needs at least one constraint")
                } else {
                    cons(true, None)
                }
            ),
            _c(xan_t15_chk_cs(cs, gt, g)),
            _d(
                {
                    let u = xan_t15_undetermined(vars, ptys, rt, al_at(gt, 6));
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
            _n(xan_t15_chk_entail(xan_t15_projs(cons(rt, ptys), al_at(gt, 6), None), cs, gt))
        ),
        {
            let cvars = xan_t15_cs_vars(cs, vars, None);
            let sols = xan_t15_full_sols(xan_t15_solve(cs, vars, vec![HashMap::new()], gt), cvars, None);
            if (xan_proper_list_len(sols) > xan_t15_inst_cap()) {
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
fn xan_t15_full_sols(sols: Val, cvars: Val, acc: Val) -> Val {
    if sols.is_none() {
        reverse(acc)
    } else if (!(al_truthy(&(xan_t15_all_bound(cvars, head(sols)))))) {
        xan_t15_full_sols(tail(sols), cvars, acc)
    } else if al_truthy(&(xan_t15_sol_member(xan_t15_sol_key(head(sols), cvars), acc, cvars))) {
        xan_t15_full_sols(tail(sols), cvars, acc)
    } else {
        xan_t15_full_sols(tail(sols), cvars, cons(head(sols), acc))
    }
}

/// Binding key of a solution over the constrained variables.
// local
fn xan_t15_sol_key(s: Val, cvars: Val) -> String {
    xan_t15_tkey(xan_t15_sol_tuple(s, cvars))
}

/// Bound types of the constrained variables, in order.
// local
fn xan_t15_sol_tuple(s: Val, cvars: Val) -> Val {
    if cvars.is_none() {
        None
    } else {
        cons(s.get(head(cvars)), xan_t15_sol_tuple(s, tail(cvars)))
    }
}

/// True when a solution with this key is already present.
// local
fn xan_t15_sol_member(k: String, sols: Val, cvars: Val) -> bool {
    if sols.is_none() {
        None
    } else if (xan_t15_sol_key(head(sols), cvars) == k) {
        true
    } else {
        xan_t15_sol_member(k, tail(sols), cvars)
    }
}

/// Lowered name of a method at an instance (design 2.7 naming contract; components are z-encoded type keys).
pub fn xan_t15_impl_name(tn: String, tuple_2: Val, m: String) -> Val {
    string_to_symbol(concat("__xt15_impl_", xan_t9c_zenc(tn), "_", xan_t15_comps(tuple_2), "_", xan_t9c_zenc(m)))
}

/// Tuple components joined by `__`.
// local
fn xan_t15_comps(tuple_2: Val) -> String {
    if tail(tuple_2).is_none() {
        xan_t9c_zenc(xan_t15_tkey(head(tuple_2)))
    } else {
        concat(xan_t9c_zenc(xan_t15_tkey(head(tuple_2))), "__", xan_t15_comps(tail(tuple_2)))
    }
}

/// Name of a generic's instance at a solution tuple.
pub fn xan_t15_gen_inst_name(g: String, tuple_2: Val) -> Val {
    string_to_symbol(concat(g, "__xt15_", (if tuple_2.is_none() { "unit" } else { xan_t15_comps(tuple_2) })))
}

/// Walker results: `(vec t expr type nil)`, or `(vec nil msg nil need)` where `need` names a missing instance
/// `(trait . tuple)` a parameterized impl may still supply.
// local
fn xan_t15_wok(e: Val, ty: Val) -> Val {
    vec![true, e, ty, None]
}

/// Failure result of the trait walker.
// local
fn xan_t15_wbad(msg: String, need: Val) -> Val {
    vec![None, msg, None, need]
}

/// Substitution of a trait's parameters by a tuple plus each bare associated type name by its projection.
// local
fn xan_t15_trait_bm(tr: Val, tuple_2: Val) -> Val {
    xan_t15_assoc_bm(map_keys(al_at(tr, 2)), tuple_2, xan_t15_zip_map(al_at(tr, 1), tuple_2, HashMap::new()))
}

/// Add `a -> (a t1 ... tn)` for every associated type name.
// local
fn xan_t15_assoc_bm(as_: Val, tuple_2: Val, bm: Val) -> Val {
    if as_.is_none() {
        bm
    } else {
        xan_t15_assoc_bm(tail(as_), tuple_2, map_put(bm, head(as_), cons(string_to_symbol(head(as_)), tuple_2)))
    }
}

/// Normalized type or nil (resolution failures read as unknown, which only weakens inference).
// local
fn xan_t15_norm_or_nil(ty: Val, gt: Val) -> Val {
    let r = xan_t15_norm(ty, gt, xan_t15_budget());
    if al_truthy(&(head(r))) {
        tail(r)
    } else {
        None
    }
}

/// Resolve a trait method call from its argument types and the expected type (design 2.6): checked matching, the
/// expected result type, projection arguments checked last, no unique-impl fallback.
// local
fn xan_t15_res_method(tr: Val, mrec: Val, atys: Val, want: Val, gt: Val) -> Val {
    let tps = al_at(tr, 1);
    let ptys = xan_t15_param_tys(al_at(mrec, 1), None);
    let m1 = xan_t15_match_list(ptys, atys, tps, HashMap::new(), al_at(gt, 6));
    let m2 = if (al_truthy(&(head(m1))) && (!want.is_none()) && (!((al_at(mrec, 2)).is_none()))) {
        xan_t15_match(al_at(mrec, 2), want, tps, tail(m1), al_at(gt, 6))
    } else {
        m1
    };
    if head(m1).is_none() {
        xan_t15_wbad(concat("Type error: arguments of trait method ", al_at(mrec, 0), " do not match its declared types"), None)
    } else if head(m2).is_none() {
        xan_t15_wbad(concat("Type error: result of trait method ", al_at(mrec, 0), " does not match the expected type"), None)
    } else if (!(al_truthy(&(xan_t15_all_bound(tps, tail(m2)))))) {
        xan_t15_wbad(concat("Type error: cannot determine type parameter ", xan_t15_first_unbound(tps, tail(m2)), " of trait ", al_at(tr, 0), " at call to ", al_at(mrec, 0), "; annotate the expected result type"), None)
    } else {
        let tuple_2 = xan_t15_sol_tuple(tail(m2), tps);
        let inst = xan_t15_find_inst(al_at(tr, 0), tuple_2, gt);
        let bm = xan_t15_trait_bm(tr, tuple_2);
        if inst.is_none() {
            xan_t15_wbad(concat("Type error: types (", xan_t15_tuple_text(tuple_2), ") do not implement trait ", al_at(tr, 0)), cons(al_at(tr, 0), tuple_2))
        } else if (!(al_truthy(&(xan_t15_proj_args_ok(ptys, atys, bm, gt))))) {
            xan_t15_wbad(concat("Type error: an argument of trait method ", al_at(mrec, 0), " does not match its associated type"), None)
        } else {
            xan_t15_wok(xan_t15_impl_name(al_at(tr, 0), tuple_2, al_at(mrec, 0)), xan_t15_norm_or_nil(xan_t15_tsubst(al_at(mrec, 2), bm), gt))
        }
    }
}

/// First unbound variable.
// local
fn xan_t15_first_unbound(vars: Val, bm: Val) -> Val {
    if vars.is_none() {
        "?"
    } else if bm.contains_key(head(vars)) {
        xan_t15_first_unbound(tail(vars), bm)
    } else {
        head(vars)
    }
}

/// Projection-typed parameters, normalized under the resolved tuple, agree with the argument types that are known.
// local
fn xan_t15_proj_args_ok(ptys: Val, atys: Val, bm: Val, gt: Val) -> bool {
    if (!pairp(ptys)) {
        true
    } else if (al_truthy(&(xan_t15_wild_p(head(atys)))) ||
        (xan_t15_projs(vec![head(ptys)], al_at(gt, 6), None)).is_none() ||
        (symbolp(head(ptys)) && (!((al_at(gt, 6)).contains_key(head(ptys).to_string()))))) {
        xan_t15_proj_args_ok(tail(ptys), tail(atys), bm, gt)
    } else {
        let n = xan_t15_norm_or_nil(xan_t15_tsubst(head(ptys), bm), gt);
        if (!n.is_none()) {
            if (xan_t15_tkey(n) == xan_t15_tkey(head(atys))) {
                xan_t15_proj_args_ok(tail(ptys), tail(atys), bm, gt)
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
fn xan_t15_res_gen(gr: Val, atys: Val, want: Val, gt: Val) -> Val {
    let f = al_at(gr, 4);
    let ptys = xan_t15_param_tys(nth(2, f), None);
    let sp = xan_t15_split_tail(tail(tail(tail(f))));
    let rt = if (pairp(head(sp)) && al_truthy(&(xan_arrow_sym_p(head(head(sp)))))) {
        head(tail(head(sp)))
    } else {
        None
    };
    let m1 = xan_t15_match_list(ptys, atys, al_at(gr, 1), HashMap::new(), al_at(gt, 6));
    let m2 = if (al_truthy(&(head(m1))) && (!want.is_none()) && (!rt.is_none())) {
        xan_t15_match(rt, want, al_at(gr, 1), tail(m1), al_at(gt, 6))
    } else {
        m1
    };
    if (!(al_truthy(&(head(m1))) && al_truthy(&(head(m2))))) {
        xan_t15_wbad(concat("Type error: arguments of ", al_at(gr, 0), " do not match its declared types"), None)
    } else if (!(al_truthy(&(xan_t15_all_bound(al_at(gr, 2), tail(m2)))))) {
        xan_t15_wbad(concat("Type error: cannot determine type parameter ", xan_t15_first_unbound(al_at(gr, 2), tail(m2)), " of ", al_at(gr, 0), " at this call; annotate the expected result type"), None)
    } else {
        let tuple_2 = xan_t15_sol_tuple(tail(m2), al_at(gr, 2));
        let sol = xan_t15_find_sol(al_at(gr, 5), xan_t15_tkey(tuple_2), al_at(gr, 2));
        if sol.is_none() {
            xan_t15_wbad(xan_t15_gen_miss(gr, tail(m2), gt), None)
        } else {
            xan_t15_wok(xan_t15_gen_inst_name(al_at(gr, 0), tuple_2), xan_t15_norm_or_nil(xan_t15_tsubst(rt, tail(m2)), gt))
        }
    }
}

/// Solution with a given binding key.
// local
fn xan_t15_find_sol(sols: Val, k: String, cvars: Val) -> Val {
    if sols.is_none() {
        None
    } else if (xan_t15_sol_key(head(sols), cvars) == k) {
        head(sols)
    } else {
        xan_t15_find_sol(tail(sols), k, cvars)
    }
}

/// Diagnostic for a call whose binding is not an instance: the failing equality constraint when there is one.
// local
fn xan_t15_gen_miss(gr: Val, bm: Val, gt: Val) -> String {
    let eqc = xan_t15_failing_eq(al_at(gr, 3), bm, gt);
    if eqc.is_none() {
        concat("Type error: types (", xan_t15_tuple_text(xan_t15_sol_tuple(bm, al_at(gr, 2))), ") do not satisfy the constraints of ", al_at(gr, 0))
    } else {
        concat("Type error: ", format_sexp(xan_t15_tsubst(head(tail(eqc)), bm)), " is ", {
            let n = xan_t15_norm_or_nil(xan_t15_tsubst(head(tail(eqc)), bm), gt);
            if n.is_none() {
                "unresolved"
            } else {
                xan_t15_tkey(n)
            }
        }, ", but ", al_at(gr, 0), " requires ", xan_t15_tkey(nth(2, eqc)))
    }
}

/// First equality constraint that fails under a binding.
// local
fn xan_t15_failing_eq(cs: Val, bm: Val, gt: Val) -> Val {
    if cs.is_none() {
        None
    } else if (al_eq(head(head(cs)), sym("=")) &&
        (!(al_truthy(&(xan_t15_eq_holds(head(tail(head(cs))), nth(2, head(cs)), bm, gt)))))) {
        head(cs)
    } else {
        xan_t15_failing_eq(tail(cs), bm, gt)
    }
}

/// Type of a builtin call from the verifier's own operator tables (nil when unknown).
// local
fn xan_t15_builtin_ty(hd: Val, atys: Val) -> Val {
    let s = string_downcase(hd.to_string());
    if al_truthy(&(xan_t9c_bool_op_p(s))) {
        sym("bool")
    } else if al_truthy(&(xan_t9c_int_op_p(s))) {
        sym("i64")
    } else if al_truthy(&(xan_t9c_str_op_p(s))) {
        sym("str")
    } else if (al_truthy(&(xan_t9c_ring_op_p(s))) &&
        pairp(atys) &&
        al_truthy(&(xan_t15_all_ty(atys, sym("i64"))))) {
        sym("i64")
    } else if ((s == "car") && pairp(atys)) {
        xan_t9c_car_ty(head(atys))
    } else if ((s == "cdr") && pairp(atys)) {
        xan_t9c_cdr_ty(head(atys))
    } else if ((s == "cons") &&
        (xan_proper_list_len(atys) == 2) &&
        (!head(atys).is_none()) &&
        (!head(tail(atys)).is_none())) {
        if (pairp(head(tail(atys))) &&
            al_eq(head(head(tail(atys))), sym("list")) &&
            (xan_t15_tkey(head(tail(head(tail(atys))))) == xan_t15_tkey(head(atys)))) {
            head(tail(atys))
        } else {
            vec![sym("pair"), head(atys), head(tail(atys))]
        }
    } else if ((s == "list") &&
        pairp(atys) &&
        (!head(atys).is_none()) &&
        al_truthy(&(xan_t15_all_ty(atys, head(atys))))) {
        vec![sym("list"), head(atys)]
    } else {
        None
    }
}

/// True when every type of a list has the key of `ty`.
// local
fn xan_t15_all_ty(tys: Val, ty: Val) -> bool {
    if tys.is_none() {
        true
    } else if ((!head(tys).is_none()) && (xan_t15_tkey(head(tys)) == xan_t15_tkey(ty))) {
        xan_t15_all_ty(tail(tys), ty)
    } else {
        None
    }
}

/// Rewrite arguments with per-argument expected types, returning `(vec ok exprs types need)`.
// local
fn xan_t15_tw_args(xs: Val, wants: Val, env: Val, gt: Val, acc: Val, tacc: Val) -> Val {
    if (!pairp(xs)) {
        vec![true, reverse(acc), reverse(tacc), None]
    } else {
        let r = xan_t15_tw(head(xs), env, (if pairp(wants) { head(wants) } else { None }), gt);
        if (al_at(r, 0)).is_none() {
            r
        } else {
            xan_t15_tw_args(tail(xs), (if pairp(wants) { tail(wants) } else { None }), env, gt, cons(al_at(r, 1), acc), cons(al_at(r, 2), tacc))
        }
    }
}

/// Expected types for a call's arguments: the declared parameter types that mention no type variable.
// local
fn xan_t15_closed_wants(ptys: Val, vars: Val, assocs: Val) -> Val {
    if (!pairp(ptys)) {
        None
    } else if (head(ptys).is_none() ||
        (!((xan_t15_vars_in(vec![head(ptys)], vars, None)).is_none())) ||
        (!((xan_t15_projs(vec![head(ptys)], assocs, None)).is_none()))) {
        cons(None, xan_t15_closed_wants(tail(ptys), vars, assocs))
    } else {
        cons(head(ptys), xan_t15_closed_wants(tail(ptys), vars, assocs))
    }
}

/// Rewrite one expression: resolve every Wave-T15 trait method and constrained generic call (from argument types
/// and the expected type `want`) into its monomorphic instance, threading local types through binders.
pub fn xan_t15_tw(e: Val, env: Val, want: Val, gt: Val) -> Val {
    if numberp(e) {
        xan_t15_wok(e, (if al_truthy(&(xan_bigint_lit_p(e))) { sym("int") } else { sym("i64") }))
    } else if stringp(e) {
        xan_t15_wok(e, sym("str"))
    } else if al_eq(e, true) {
        xan_t15_wok(e, sym("bool"))
    } else if symbolp(e) {
        xan_t15_wok(e, if ((!e.is_none()) && env.contains_key(e) && (!(al_eq(env.get(e), sym("none"))))) {
            env.get(e)
        } else {
            None
        })
    } else if (!(pairp(e) && al_truthy(&(xan_proper_list_p(e))))) {
        xan_t15_wok(e, None)
    } else if al_eq(head(e), sym("quote")) {
        xan_t15_wok(e, (if (pairp(tail(e)) && symbolp(head(tail(e)))) { sym("sym") } else { None }))
    } else if (!symbolp(head(e))) {
        let r = xan_t15_tw_args(e, None, env, gt, None, None);
        if (al_at(r, 0)).is_none() {
            r
        } else {
            xan_t15_wok(al_at(r, 1), None)
        }
    } else if env.contains_key(head(e)) {
        xan_t15_tw_plain(e, env, gt)
    } else if al_truthy(&(member(head(e), vec![sym("let"), sym("let*"), sym("par-let")]))) {
        xan_t15_tw_let(e, env, want, gt)
    } else if al_truthy(&(member(head(e), vec![sym("bind"), sym("mv-let"), sym("match"), sym("case")]))) {
        xan_t15_tw_scoped(e, env, gt)
    } else if al_eq(head(e), sym("lambda")) {
        xan_t15_tw_lambda(e, env, gt)
    } else if al_truthy(&(member(head(e), vec![sym("if"), sym("progn"), sym("when"), sym("unless")]))) {
        xan_t15_tw_ctl(e, env, want, gt)
    } else if al_eq(head(e), sym("cond")) {
        xan_t15_tw_cond(e, env, want, gt)
    } else {
        xan_t15_tw_call(e, env, want, gt)
    }
}

/// `bind` / `mv-let` / `match` / `case` for the trait walker: the producer or scrutinee keeps the outer scope,
/// binder and pattern names shadow in the bodies, `case` datums and patterns are kept verbatim; the type is unknown.
// local
fn xan_t15_tw_scoped(e: Val, env: Val, gt: Val) -> Val {
    if (!(pairp(tail(e)) && pairp(tail(tail(e))))) {
        xan_t15_tw_plain(e, env, gt)
    } else {
        let bind_p = member(head(e), vec![sym("bind"), sym("mv-let")]);
        let pr = xan_t15_tw((if al_truthy(&(bind_p)) { nth(2, e) } else { head(tail(e)) }), env, None, gt);
        if (al_at(pr, 0)).is_none() {
            pr
        } else if al_truthy(&(bind_p)) {
            let r = xan_t15_tw_tails(tail(tail(tail(e))), xan_t15_env_none(xan_t15_pat_syms(head(tail(e)), None), env), None, gt, None, None);
            if (al_at(r, 0)).is_none() {
                r
            } else {
                xan_t15_wok(cons(head(e), cons(head(tail(e)), cons(al_at(pr, 1), al_at(r, 1)))), None)
            }
        } else {
            let r = xan_t15_tw_arms(tail(tail(e)), env, al_eq(head(e), sym("match")), gt, None);
            if (al_at(r, 0)).is_none() {
                r
            } else {
                xan_t15_wok(cons(head(e), cons(al_at(pr, 1), al_at(r, 1))), None)
            }
        }
    }
}

/// Clauses of `match` / `case` for the trait walker.
// local
fn xan_t15_tw_arms(cls: Val, env: Val, pat: bool, gt: Val, acc: Val) -> Val {
    if (!pairp(cls)) {
        vec![true, reverse(acc), None, None]
    } else {
        let cl = head(cls);
        if (!(pairp(cl) && al_truthy(&(xan_proper_list_p(cl))))) {
            vec![None, "Trait error: malformed match or case clause"]
        } else {
            let r = xan_t15_tw_tails(tail(cl), (if al_truthy(&(pat)) { xan_t15_env_none(xan_t15_pat_syms(head(cl), None), env) } else { env }), None, gt, None, None);
            if (al_at(r, 0)).is_none() {
                r
            } else {
                xan_t15_tw_arms(tail(cls), env, pat, gt, cons(cons(head(cl), al_at(r, 1)), acc))
            }
        }
    }
}

/// A call with no Wave-T15 meaning: rewrite its arguments; its type comes from the builtin tables.
// local
fn xan_t15_tw_plain(e: Val, env: Val, gt: Val) -> Val {
    let r = xan_t15_tw_args(tail(e), None, env, gt, None, None);
    if (al_at(r, 0)).is_none() {
        r
    } else {
        xan_t15_wok(cons(head(e), al_at(r, 1)), (if env.contains_key(head(e)) { None } else { xan_t15_builtin_ty(head(e), al_at(r, 2)) }))
    }
}

/// Calls: Wave-T15 trait methods, constrained generics, known plain defs, everything else.
// local
fn xan_t15_tw_call(e: Val, env: Val, want: Val, gt: Val) -> Val {
    let h = string_downcase(head(e).to_string());
    if (al_at(gt, 1)).contains_key(h) {
        let tr = (al_at(gt, 0)).get((al_at(gt, 1)).get(h));
        let mrec = xan_t15_find_mrec(al_at(tr, 3), h);
        let r = xan_t15_tw_args(tail(e), xan_t15_closed_wants(xan_t15_param_tys(al_at(mrec, 1), None), al_at(tr, 1), al_at(gt, 6)), env, gt, None, None);
        if (al_at(r, 0)).is_none() {
            r
        } else {
            let rr = xan_t15_res_method(tr, mrec, al_at(r, 2), want, gt);
            if (al_at(rr, 0)).is_none() {
                rr
            } else {
                xan_t15_wok(cons(al_at(rr, 1), al_at(r, 1)), al_at(rr, 2))
            }
        }
    } else if (al_at(gt, 4)).contains_key(h) {
        let gr = (al_at(gt, 4)).get(h);
        let r = xan_t15_tw_args(tail(e), xan_t15_closed_wants(xan_t15_param_tys(nth(2, al_at(gr, 4)), None), al_at(gr, 1), al_at(gt, 6)), env, gt, None, None);
        if (al_at(r, 0)).is_none() {
            r
        } else {
            let rr = xan_t15_res_gen(gr, al_at(r, 2), want, gt);
            if (al_at(rr, 0)).is_none() {
                rr
            } else {
                xan_t15_wok(cons(al_at(rr, 1), al_at(r, 1)), al_at(rr, 2))
            }
        }
    } else if (al_at(gt, 7)).contains_key(h) {
        let sig = (al_at(gt, 7)).get(h);
        let r = xan_t15_tw_args(tail(e), xan_t15_closed_wants(head(tail(sig)), head(sig), al_at(gt, 6)), env, gt, None, None);
        if (al_at(r, 0)).is_none() {
            r
        } else {
            xan_t15_wok(cons(head(e), al_at(r, 1)), if ((!((nth(2, sig)).is_none())) &&
                    (xan_t15_vars_in(vec![nth(2, sig)], head(sig), None)).is_none()) {
                nth(2, sig)
            } else {
                None
            })
        }
    } else {
        xan_t15_tw_plain(e, env, gt)
    }
}

/// Method record by name.
// local
fn xan_t15_find_mrec(ms: Val, h: String) -> Val {
    if ms.is_none() {
        None
    } else if (al_at(head(ms), 0) == h) {
        head(ms)
    } else {
        xan_t15_find_mrec(tail(ms), h)
    }
}

/// let / let*: typed binders give their initializer an expected type; untyped binders take the inferred one.
// local
fn xan_t15_tw_let(e: Val, env: Val, want: Val, gt: Val) -> Val {
    if (!(pairp(tail(e)) && al_truthy(&(xan_proper_list_p(head(tail(e))))))) {
        xan_t15_tw_plain(e, env, gt)
    } else {
        let br = xan_t15_tw_binds(head(tail(e)), env, al_eq(head(e), sym("let*")), env, gt, None);
        if (al_at(br, 0)).is_none() {
            br
        } else {
            let r = xan_t15_tw_tails(tail(tail(e)), al_at(br, 2), want, gt, None, None);
            if (al_at(r, 0)).is_none() {
                r
            } else {
                xan_t15_wok(cons(head(e), cons(al_at(br, 1), al_at(r, 1))), al_at(r, 2))
            }
        }
    }
}

/// Rewrite bindings; returns `(vec ok binds env need)`.
// local
fn xan_t15_tw_binds(bs: Val, env: Val, seq: bool, outer: Val, gt: Val, acc: Val) -> Val {
    if (!pairp(bs)) {
        vec![true, reverse(acc), env, None]
    } else {
        let b = head(bs);
        if (!(pairp(b) && pairp(tail(b)) && tail(tail(b)).is_none())) {
            xan_t15_tw_binds(tail(bs), env, seq, outer, gt, cons(b, acc))
        } else {
            let typed = pairp(head(b));
            let nm = (if al_truthy(&(typed)) { head(head(b)) } else { head(b) });
            let ty = (if al_truthy(&(typed)) { head(tail(head(b))) } else { None });
            let r = xan_t15_tw(head(tail(b)), (if al_truthy(&(seq)) { env } else { outer }), ty, gt);
            if (al_at(r, 0)).is_none() {
                r
            } else {
                xan_t15_tw_binds(tail(bs), if symbolp(nm) {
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
fn xan_t15_tw_tails(xs: Val, env: Val, want: Val, gt: Val, acc: Val, ty: Val) -> Val {
    if (!pairp(xs)) {
        vec![true, reverse(acc), ty, None]
    } else {
        let r = xan_t15_tw(head(xs), env, (if tail(xs).is_none() { want } else { None }), gt);
        if (al_at(r, 0)).is_none() {
            r
        } else {
            xan_t15_tw_tails(tail(xs), env, want, gt, cons(al_at(r, 1), acc), al_at(r, 2))
        }
    }
}

/// if / progn / when / unless.
// local
fn xan_t15_tw_ctl(e: Val, env: Val, want: Val, gt: Val) -> Val {
    if al_eq(head(e), sym("progn")) {
        let r = xan_t15_tw_tails(tail(e), env, want, gt, None, None);
        if (al_at(r, 0)).is_none() {
            r
        } else {
            xan_t15_wok(cons(sym("progn"), al_at(r, 1)), al_at(r, 2))
        }
    } else if (!pairp(tail(e))) {
        xan_t15_wok(e, None)
    } else {
        let c = xan_t15_tw(head(tail(e)), env, None, gt);
        if (al_at(c, 0)).is_none() {
            c
        } else {
            let r = xan_t15_tw_branches(tail(tail(e)), env, want, gt, None, None, al_eq(head(e), sym("if")));
            if (al_at(r, 0)).is_none() {
                r
            } else {
                xan_t15_wok(cons(head(e), cons(al_at(c, 1), al_at(r, 1))), al_at(r, 2))
            }
        }
    }
}

/// Branches of an `if` (each a tail; agreeing types survive) or the body of `when` / `unless`.
// local
fn xan_t15_tw_branches(xs: Val, env: Val, want: Val, gt: Val, acc: Val, tys: Val, all: bool) -> Val {
    if (!pairp(xs)) {
        vec![
            true,
            reverse(acc),
            (if (al_truthy(&(all)) && pairp(tys) && al_truthy(&(xan_t15_all_ty(tys, head(tys))))) { head(tys) } else { (if al_truthy(&(all)) { None } else { (if pairp(tys) { head(tys) } else { None }) }) }),
            None
        ]
    } else {
        let r = xan_t15_tw(head(xs), env, (if (al_truthy(&(all)) || tail(xs).is_none()) { want } else { None }), gt);
        if (al_at(r, 0)).is_none() {
            r
        } else {
            xan_t15_tw_branches(tail(xs), env, want, gt, cons(al_at(r, 1), acc), cons(al_at(r, 2), tys), all)
        }
    }
}

/// cond.
// local
fn xan_t15_tw_cond(e: Val, env: Val, want: Val, gt: Val) -> Val {
    let r = xan_t15_tw_cls(tail(e), env, want, gt, None);
    if (al_at(r, 0)).is_none() {
        r
    } else {
        xan_t15_wok(cons(sym("cond"), al_at(r, 1)), None)
    }
}

/// Loop of xan-t15-tw-cond.
// local
fn xan_t15_tw_cls(cls: Val, env: Val, want: Val, gt: Val, acc: Val) -> Val {
    if (!pairp(cls)) {
        vec![true, reverse(acc), None, None]
    } else {
        let cl = head(cls);
        if (!(pairp(cl) && al_truthy(&(xan_proper_list_p(cl))))) {
            xan_t15_tw_cls(tail(cls), env, want, gt, cons(cl, acc))
        } else {
            let r = xan_t15_tw_args(cl, cons(None, xan_t15_last_want(tail(cl), want)), env, gt, None, None);
            if (al_at(r, 0)).is_none() {
                r
            } else {
                xan_t15_tw_cls(tail(cls), env, want, gt, cons(al_at(r, 1), acc))
            }
        }
    }
}

/// Expected types for a clause body: only its last form inherits.
// local
fn xan_t15_last_want(xs: Val, want: Val) -> Val {
    if (!pairp(xs)) {
        None
    } else if tail(xs).is_none() {
        vec![want]
    } else {
        cons(None, xan_t15_last_want(tail(xs), want))
    }
}

/// Bind typed parameters to their types and shadow untyped ones.
// local
fn xan_t15_param_env(ps: Val, env: Val) -> Val {
    if (!pairp(ps)) {
        env
    } else if (symbolp(head(ps)) && (!head(ps).is_none())) {
        xan_t15_param_env(tail(ps), map_put(env, head(ps), sym("none")))
    } else if (pairp(head(ps)) && symbolp(head(head(ps))) && pairp(tail(head(ps)))) {
        xan_t15_param_env(tail(ps), map_put(env, head(head(ps)), head(tail(head(ps)))))
    } else {
        xan_t15_param_env(tail(ps), env)
    }
}

/// lambda.
// local
fn xan_t15_tw_lambda(e: Val, env: Val, gt: Val) -> Val {
    if (!(pairp(tail(e)) && al_truthy(&(xan_proper_list_p(head(tail(e))))))) {
        xan_t15_tw_plain(e, env, gt)
    } else {
        let has_ret = if pairp(tail(tail(e))) {
            (if al_truthy(&(xan_arrow_sym_p(nth(2, e)))) { pairp(tail(tail(tail(e)))) } else { None })
        } else {
            None
        };
        let head_2 = if al_truthy(&(has_ret)) {
            vec![sym("lambda"), head(tail(e)), nth(2, e), nth(3, e)]
        } else {
            vec![sym("lambda"), head(tail(e))]
        };
        let body = (if al_truthy(&(has_ret)) { tail(tail(tail(tail(e)))) } else { tail(tail(e)) });
        let r = xan_t15_tw_tails(body, xan_t15_param_env(head(tail(e)), env), (if al_truthy(&(has_ret)) { nth(3, e) } else { None }), gt, None, None);
        if (al_at(r, 0)).is_none() {
            r
        } else {
            xan_t15_wok(xan_append_fast(head_2, al_at(r, 1)), None)
        }
    }
}

/// Rewrite one def's contracts and body under its parameter types, the return type being the body's expectation.
pub fn xan_t15_tw_def(d: Val, gt: Val) -> Val {
    if (!(al_truthy(&(xan_proper_list_p(d))) &&
        (xan_proper_list_len(d) >= 4) &&
        al_truthy(&(xan_proper_list_p(nth(2, d)))))) {
        xan_t15_wok(d, None)
    } else {
        let sp = xan_t15_split_tail(tail(tail(tail(d))));
        let rt = if (pairp(head(sp)) && al_truthy(&(xan_arrow_sym_p(head(head(sp)))))) {
            head(tail(head(sp)))
        } else {
            None
        };
        let env = xan_t15_param_env(nth(2, d), HashMap::new());
        let r = xan_t15_tw_tails(tail(sp), env, rt, gt, None, None);
        if (al_at(r, 0)).is_none() {
            r
        } else {
            xan_t15_wok(xan_append_fast(vec![head(d), head(tail(d)), nth(2, d)], xan_append_fast(head(sp), al_at(r, 1))), None)
        }
    }
}

/// Normalize every annotation of a def; an unresolvable projection becomes a marker the caller rejects.
// local
fn xan_t15_norm_def(d: Val, gt: Val) -> Val {
    xan_t15_map_annots(d, (|ty| {
        let r = xan_t15_norm(ty, gt, xan_t15_budget());
        if al_truthy(&(head(r))) {
            tail(r)
        } else {
            sym("__xan_unresolved")
        }
    }))
}

/// Finish an emitted def: normalize, reject unresolved projections, rewrite its calls.
// local
fn xan_t15_finish_def(d: Val, gt: Val) -> Val {
    let nd = xan_t15_norm_def(d, gt);
    if (!((xan_t15_find_sym(vec![nd], "__xan_unresolved")).is_none())) {
        xan_t15_wbad(concat("Unmodelled associated type binding: unresolved projection in ", format_sexp(head(tail(d)))), None)
    } else {
        xan_t15_tw_def(nd, gt)
    }
}

/// Emit every method of one instance as a monomorphic def.
// local
fn xan_t15_emit_inst(inst: Val, gt: Val, acc: Val) -> Val {
    let tr = (al_at(gt, 0)).get(al_at(inst, 0));
    xan_t15_emit_methods(al_at(tr, 3), tr, inst, gt, acc)
}

/// Loop of xan-t15-emit-inst over the trait's methods (impl definitions first, then defaults).
// local
fn xan_t15_emit_methods(ms: Val, tr: Val, inst: Val, gt: Val, acc: Val) -> Val {
    if ms.is_none() {
        vec![true, acc, None, None]
    } else {
        let m = head(ms);
        let own = al_map_get_or(al_at(inst, 2), al_at(m, 0), None);
        let bm = xan_t15_bind_assocs(map_keys(al_at(tr, 2)), inst, if own.is_none() {
            xan_t15_zip_map(al_at(tr, 1), al_at(inst, 1), HashMap::new())
        } else {
            HashMap::new()
        });
        let d = xan_t15_subst_def((if own.is_none() { al_at(m, 4) } else { own }), bm);
        let r = xan_t15_finish_def(cons(head(d), cons(xan_t15_impl_name(al_at(tr, 0), al_at(inst, 1), al_at(m, 0)), tail(tail(d)))), gt);
        if (al_at(r, 0)).is_none() {
            r
        } else {
            xan_t15_emit_methods(tail(ms), tr, inst, gt, cons(al_at(r, 1), acc))
        }
    }
}

/// Map each bare associated type name to the instance's binding.
// local
fn xan_t15_bind_assocs(as_: Val, inst: Val, bm: Val) -> Val {
    if as_.is_none() {
        bm
    } else {
        xan_t15_bind_assocs(tail(as_), inst, map_put(bm, head(as_), al_map_get_or(al_at(inst, 3), head(as_), None)))
    }
}

/// Emit every instance of one constrained generic.
// local
fn xan_t15_emit_gen(gr: Val, sols: Val, gt: Val, acc: Val) -> Val {
    if sols.is_none() {
        vec![true, acc, None, None]
    } else {
        let f = al_at(gr, 4);
        let tuple_2 = xan_t15_sol_tuple(head(sols), al_at(gr, 2));
        let free = xan_t15_free_vars(al_at(gr, 1), al_at(gr, 2));
        let nm = xan_t15_gen_inst_name(al_at(gr, 0), tuple_2);
        let d = xan_t15_subst_def(f, head(sols));
        let r = xan_t15_finish_def(cons(head(d), cons((if free.is_none() { nm } else { cons(nm, xan_t15_syms(free)) }), tail(tail(d)))), gt);
        if (al_at(r, 0)).is_none() {
            r
        } else {
            xan_t15_emit_gen(gr, tail(sols), gt, cons(al_at(r, 1), acc))
        }
    }
}

/// Header variables no constraint binds (they stay ordinary type parameters of every instance).
// local
fn xan_t15_free_vars(vars: Val, cvars: Val) -> Val {
    if vars.is_none() {
        None
    } else if al_truthy(&(member(head(vars), cvars))) {
        xan_t15_free_vars(tail(vars), cvars)
    } else {
        cons(head(vars), xan_t15_free_vars(tail(vars), cvars))
    }
}

/// True for an impl form of a Wave-T15 trait (either shape).
// local
fn xan_t15_t15_impl_p(f: Val, gt: Val) -> bool {
    if pairp(f) {
        if al_eq(head(f), sym("impl")) {
            if al_truthy(&(xan_proper_list_p(f))) {
                if (xan_proper_list_len(f) >= 2) {
                    {
                        let h = (if al_truthy(&(xan_t15_pimpl_p(f))) { nth(2, f) } else { head(tail(f)) });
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
fn xan_t15_emit_form(f: Val, gt: Val) -> Val {
    if (!pairp(f)) {
        xan_t15_wok(vec![f], None)
    } else if al_truthy(&(xan_t15_trait_p(f))) {
        xan_t15_wok(None, None)
    } else if al_truthy(&(xan_t15_t15_impl_p(f, gt))) {
        xan_t15_wok(None, None)
    } else if (al_truthy(&(xan_def_head_p(head(f)))) &&
        pairp(tail(f)) &&
        pairp(head(tail(f))) &&
        (al_at(gt, 4)).contains_key(string_downcase(head(head(tail(f))).to_string()))) {
        xan_t15_wok(None, None)
    } else if (al_truthy(&(xan_def_head_p(head(f)))) &&
        pairp(tail(f)) &&
        al_truthy(&(xan_t15_where_hdr_p(head(tail(f)))))) {
        let sw = xan_t15_split_where(tail(head(tail(f))), None);
        let r = xan_t15_tw_def(cons(head(f), cons(xan_t15_to_shorthand(head(tail(f)), tail(sw)), tail(tail(f)))), gt);
        if (al_at(r, 0)).is_none() {
            r
        } else {
            xan_t15_wok(vec![al_at(r, 1)], None)
        }
    } else if al_truthy(&(xan_def_head_p(head(f)))) {
        let r = xan_t15_tw_def(f, gt);
        if (al_at(r, 0)).is_none() {
            r
        } else {
            xan_t15_wok(vec![al_at(r, 1)], None)
        }
    } else if (al_truthy(&(member(head(f), vec![sym("impl"), sym("trait")]))) &&
        al_truthy(&(xan_proper_list_p(f)))) {
        let r = xan_t15_tw_members(tail(f), gt, None);
        if (al_at(r, 0)).is_none() {
            r
        } else {
            xan_t15_wok(vec![cons(head(f), al_at(r, 1))], None)
        }
    } else {
        xan_t15_wok(vec![f], None)
    }
}

/// Rewrite the defs among legacy impl and trait members.
// local
fn xan_t15_tw_members(ms: Val, gt: Val, acc: Val) -> Val {
    if (!pairp(ms)) {
        vec![true, reverse(acc), None, None]
    } else if (pairp(head(ms)) && al_truthy(&(xan_def_head_p(head(head(ms)))))) {
        let r = xan_t15_tw_def(head(ms), gt);
        if (al_at(r, 0)).is_none() {
            r
        } else {
            xan_t15_tw_members(tail(ms), gt, cons(al_at(r, 1), acc))
        }
    } else {
        xan_t15_tw_members(tail(ms), gt, cons(head(ms), acc))
    }
}

/// Emit a whole program for one instance universe.
// local
fn xan_t15_emit_all(forms: Val, gt: Val, acc: Val) -> Val {
    if forms.is_none() {
        vec![true, reverse(acc), None, None]
    } else {
        let r = xan_t15_emit_form(head(forms), gt);
        if (al_at(r, 0)).is_none() {
            r
        } else {
            xan_t15_emit_all(tail(forms), gt, xan_rev_append(al_at(r, 1), acc))
        }
    }
}

/// Emit every Wave-T15 instance method and generic instance.
// local
fn xan_t15_emit_generated(gt: Val) -> Val {
    let r = xan_t15_emit_insts_of(map_keys(al_at(gt, 2)), gt, None);
    if (al_at(r, 0)).is_none() {
        r
    } else {
        xan_t15_emit_gens_of(map_keys(al_at(gt, 4)), gt, al_at(r, 1))
    }
}

/// Instances of every trait.
// local
fn xan_t15_emit_insts_of(tns: Val, gt: Val, acc: Val) -> Val {
    if tns.is_none() {
        vec![true, acc, None, None]
    } else {
        let r = xan_t15_emit_inst_list((al_at(gt, 2)).get(head(tns)), gt, acc);
        if (al_at(r, 0)).is_none() {
            r
        } else {
            xan_t15_emit_insts_of(tail(tns), gt, al_at(r, 1))
        }
    }
}

/// Instances of one trait.
// local
fn xan_t15_emit_inst_list(is: Val, gt: Val, acc: Val) -> Val {
    if is.is_none() {
        vec![true, acc, None, None]
    } else {
        let r = xan_t15_emit_inst(head(is), gt, acc);
        if (al_at(r, 0)).is_none() {
            r
        } else {
            xan_t15_emit_inst_list(tail(is), gt, al_at(r, 1))
        }
    }
}

/// Instances of every generic.
// local
fn xan_t15_emit_gens_of(gns: Val, gt: Val, acc: Val) -> Val {
    if gns.is_none() {
        vec![true, acc, None, None]
    } else {
        let gr = (al_at(gt, 4)).get(head(gns));
        let r = xan_t15_emit_gen(gr, al_at(gr, 5), gt, acc);
        if (al_at(r, 0)).is_none() {
            r
        } else {
            xan_t15_emit_gens_of(tail(gns), gt, al_at(r, 1))
        }
    }
}

/// Collect every Wave-T15 trait.
// local
fn xan_t15_collect_traits(forms: Val, gt: Val) -> Val {
    if forms.is_none() {
        cons(true, gt)
    } else if al_truthy(&(xan_t15_trait_p(head(forms)))) {
        xan_let_ok((g2(xan_t15_add_trait(head(forms), gt)))(), xan_t15_collect_traits(tail(forms), g2))
    } else {
        xan_t15_collect_traits(tail(forms), gt)
    }
}

/// Legacy single-parameter impl targets: concrete type keys, and `ctor:<head>` for constructor-pattern impls.
// local
fn xan_t15_collect_legacy(forms: Val, gt: Val) -> Val {
    if forms.is_none() {
        gt
    } else if (pairp(head(forms)) &&
        al_eq(head(head(forms)), sym("impl")) &&
        al_truthy(&(xan_proper_list_p(head(forms)))) &&
        (xan_proper_list_len(head(forms)) >= 2) &&
        (!(al_truthy(&(xan_t15_t15_impl_p(head(forms), gt)))))) {
        let f = head(forms);
        let pi = xan_t15_pimpl_p(f);
        let h = (if al_truthy(&(pi)) { nth(2, f) } else { head(tail(f)) });
        if (pairp(h) && symbolp(head(h)) && pairp(tail(h))) {
            let tn = string_downcase(head(h).to_string());
            let k = if (al_truthy(&(pi)) && pairp(head(tail(h)))) {
                concat("ctor:", string_downcase(head(head(tail(h))).to_string()))
            } else {
                xan_t15_tkey(head(tail(h)))
            };
            xan_t15_collect_legacy(tail(forms), xan_t15_gt(al_at(gt, 0), al_at(gt, 1), al_at(gt, 2), al_at(gt, 3), al_at(gt, 4), map_put(al_at(gt, 5), tn, cons(k, al_map_get_or(al_at(gt, 5), tn, None))), al_at(gt, 6), al_at(gt, 7)))
        } else {
            xan_t15_collect_legacy(tail(forms), gt)
        }
    } else {
        xan_t15_collect_legacy(tail(forms), gt)
    }
}

/// Collect every impl of a Wave-T15 trait.
// local
fn xan_t15_collect_impls(forms: Val, gt: Val) -> Val {
    if forms.is_none() {
        cons(true, gt)
    } else if al_truthy(&(xan_t15_t15_impl_p(head(forms), gt))) {
        xan_let_ok(
            (g2(
                if al_truthy(&(xan_t15_pimpl_p(head(forms)))) {
                    xan_t15_add_pimpl(head(forms), gt)
                } else {
                    xan_t15_add_cimpl(head(forms), gt)
                }
            ))(),
            xan_t15_collect_impls(tail(forms), g2)
        )
    } else {
        xan_t15_collect_impls(tail(forms), gt)
    }
}

/// Signatures of plain (unconstrained) defs: `(tvars param-types ret)`.
// local
fn xan_t15_collect_psigs(forms: Val, gt: Val, sigs: Val) -> Val {
    if forms.is_none() {
        sigs
    } else if (pairp(head(forms)) &&
        al_truthy(&(xan_def_head_p(head(head(forms))))) &&
        (xan_proper_list_len(head(forms)) >= 4) &&
        al_truthy(&(xan_proper_list_p(nth(2, head(forms))))) &&
        (!(al_truthy(&(xan_t15_gen_p(head(tail(head(forms))), gt)))))) {
        let f = head(forms);
        let hdr = head(tail(f));
        let nm = (if pairp(hdr) { head(hdr) } else { hdr });
        let sp = xan_t15_split_tail(tail(tail(tail(f))));
        let rt = if (pairp(head(sp)) && al_truthy(&(xan_arrow_sym_p(head(head(sp)))))) {
            head(tail(head(sp)))
        } else {
            None
        };
        xan_t15_collect_psigs(tail(forms), gt, if symbolp(nm) {
            map_put(sigs, string_downcase(nm.to_string()), vec![
                (if pairp(hdr) { head(xan_t15_pre_vars(tail(hdr), None, None)) } else { None }),
                xan_t15_param_tys(nth(2, f), None),
                rt
            ])
        } else {
            sigs
        })
    } else {
        xan_t15_collect_psigs(tail(forms), gt, sigs)
    }
}

/// Parse every Wave-T15 constrained generic (solutions over the current instance universe).
// local
fn xan_t15_collect_gens(forms: Val, gt: Val, gens: Val) -> Val {
    if forms.is_none() {
        cons(true, gens)
    } else if (pairp(head(forms)) &&
        al_truthy(&(xan_def_head_p(head(head(forms))))) &&
        pairp(tail(head(forms))) &&
        pairp(head(tail(head(forms)))) &&
        al_truthy(&(xan_t15_gen_p(head(tail(head(forms))), gt))) &&
        al_truthy(&({
            let sw = xan_t15_split_where(tail(head(tail(head(forms)))), None);
            (!(pairp(tail(sw)) &&
                al_truthy(&(xan_t15_legacy_only_p(tail(sw), head(xan_t15_pre_vars(head(sw), None, None)), gt))) &&
                al_truthy(&(xan_t15_legacy_only_p(tail(xan_t15_pre_vars(head(sw), None, None)), head(xan_t15_pre_vars(head(sw), None, None)), gt))) &&
                (xan_t15_projs(tail(head(forms)), al_at(gt, 6), None)).is_none()))
        }))) {
        xan_let_ok(
            (gr(xan_t15_parse_gen(head(forms), gt)))(),
            xan_t15_collect_gens(tail(forms), gt, map_put(gens, al_at(gr, 0), gr))
        )
    } else {
        xan_t15_collect_gens(tail(forms), gt, gens)
    }
}

/// Closed annotation types of plain defs (and all their subterms): the demand that instantiates parameterized impls.
// local
fn xan_t15_demand(forms: Val, acc: Val) -> Val {
    if forms.is_none() {
        acc
    } else if (pairp(head(forms)) &&
        al_truthy(&(xan_def_head_p(head(head(forms))))) &&
        pairp(tail(head(forms))) &&
        symbolp(head(tail(head(forms)))) &&
        (xan_proper_list_len(head(forms)) >= 4)) {
        let d = head(forms);
        let sp = xan_t15_split_tail(tail(tail(tail(d))));
        let rt = if (pairp(head(sp)) && al_truthy(&(xan_arrow_sym_p(head(head(sp)))))) {
            vec![head(tail(head(sp)))]
        } else {
            None
        };
        xan_t15_demand(tail(forms), xan_t15_subterms(xan_append_fast(
            xan_t15_param_tys(nth(2, d), None),
            xan_append_fast(rt, xan_t15_body_annots(tail(sp), None))
        ), acc))
    } else {
        xan_t15_demand(tail(forms), acc)
    }
}

/// Types annotated on let binders and lambda parameters inside body forms.
// local
fn xan_t15_body_annots(stk: Val, acc: Val) -> Val {
    if stk.is_none() {
        acc
    } else if (!(pairp(head(stk)) && al_truthy(&(xan_proper_list_p(head(stk)))))) {
        xan_t15_body_annots(tail(stk), acc)
    } else if al_eq(head(head(stk)), sym("quote")) {
        xan_t15_body_annots(tail(stk), acc)
    } else if (al_truthy(&(member(head(head(stk)), vec![sym("let"), sym("let*")]))) && pairp(tail(head(stk)))) {
        xan_t15_body_annots(xan_append_fast(tail(tail(head(stk))), tail(stk)), xan_t15_binder_tys(head(tail(head(stk))), acc))
    } else if (al_eq(head(head(stk)), sym("lambda")) && pairp(tail(head(stk)))) {
        xan_t15_body_annots(xan_append_fast(tail(tail(head(stk))), tail(stk)), xan_append_fast(xan_t15_param_tys(head(tail(head(stk))), None), acc))
    } else {
        xan_t15_body_annots(xan_append_fast(tail(head(stk)), tail(stk)), acc)
    }
}

/// Binder types of a let binding list (initializers are scanned as body forms by the caller only through nesting).
// local
fn xan_t15_binder_tys(bs: Val, acc: Val) -> Val {
    if (!pairp(bs)) {
        acc
    } else if (pairp(head(bs)) && pairp(head(head(bs))) && pairp(tail(head(head(bs))))) {
        xan_t15_binder_tys(tail(bs), cons(head(tail(head(head(bs)))), acc))
    } else {
        xan_t15_binder_tys(tail(bs), acc)
    }
}

/// Every subterm of a list of types that is a type (symbols and symbol-headed lists), de-duplicated by key.
// local
fn xan_t15_subterms(stk: Val, acc: Val) -> Val {
    if stk.is_none() {
        acc
    } else if (pairp(head(stk)) && al_truthy(&(xan_proper_list_p(head(stk)))) && symbolp(head(head(stk)))) {
        xan_t15_subterms(xan_append_fast(tail(head(stk)), tail(stk)), xan_t15_add_ty(head(stk), acc))
    } else if (symbolp(head(stk)) && (!head(stk).is_none()) && (!al_truthy(&(xan_t15_kw_p(head(stk)))))) {
        xan_t15_subterms(tail(stk), xan_t15_add_ty(head(stk), acc))
    } else {
        xan_t15_subterms(tail(stk), acc)
    }
}

/// Add a type to a key-deduplicated list.
// local
fn xan_t15_add_ty(ty: Val, acc: Val) -> Val {
    if al_truthy(&(xan_t15_ty_member(xan_t15_tkey(ty), acc))) {
        acc
    } else {
        cons(ty, acc)
    }
}

/// True when a type with this key is present.
// local
fn xan_t15_ty_member(k: String, tys: Val) -> bool {
    if tys.is_none() {
        None
    } else if (xan_t15_tkey(head(tys)) == k) {
        true
    } else {
        xan_t15_ty_member(k, tail(tys))
    }
}

/// Candidate tuples of a parameterized impl over the demand: each position ranges over its matching demanded types.
// local
fn xan_t15_pimpl_cands(pats: Val, vars: Val, dem: Val) -> Val {
    if pats.is_none() {
        vec![None]
    } else {
        let rest = xan_t15_pimpl_cands(tail(pats), vars, dem);
        let here = xan_t15_pos_cands(head(pats), vars, dem, None);
        xan_t15_cross(here, rest, None)
    }
}

/// Demanded types matching one pattern position.
// local
fn xan_t15_pos_cands(p: Val, vars: Val, dem: Val, acc: Val) -> Val {
    if dem.is_none() {
        acc
    } else if al_truthy(&(head(xan_t15_match(p, head(dem), vars, HashMap::new(), HashMap::new())))) {
        xan_t15_pos_cands(p, vars, tail(dem), cons(head(dem), acc))
    } else {
        xan_t15_pos_cands(p, vars, tail(dem), acc)
    }
}

/// Cartesian product step, capped.
// local
fn xan_t15_cross(xs: Val, rest: Val, acc: Val) -> Val {
    if (xs.is_none() || (xan_proper_list_len(acc) > 256)) {
        acc
    } else {
        xan_t15_cross(tail(xs), rest, xan_append_fast(xan_t15_cons_each(head(xs), rest, None), acc))
    }
}

/// Prefix one element onto each tuple.
// local
fn xan_t15_cons_each(x: Val, ts: Val, acc: Val) -> Val {
    if ts.is_none() {
        acc
    } else {
        xan_t15_cons_each(x, tail(ts), cons(cons(x, head(ts)), acc))
    }
}

/// Add an instance unless its tuple is already present.
// local
fn xan_t15_add_inst(inst: Val, gt: Val) -> Val {
    if (inst.is_none() || (!((xan_t15_find_inst(al_at(inst, 0), al_at(inst, 1), gt)).is_none()))) {
        gt
    } else {
        xan_t15_gt(al_at(gt, 0), al_at(gt, 1), map_put(al_at(gt, 2), al_at(inst, 0), xan_append_fast(al_map_get_or(al_at(gt, 2), al_at(inst, 0), None), vec![inst])), al_at(gt, 3), al_at(gt, 4), al_at(gt, 5), al_at(gt, 6), al_at(gt, 7))
    }
}

/// Instantiate every parameterized impl at every demanded tuple its patterns and bounds accept.
// local
fn xan_t15_instantiate(tns: Val, dem: Val, gt: Val) -> Val {
    if tns.is_none() {
        gt
    } else {
        xan_t15_instantiate(tail(tns), dem, xan_t15_inst_pimpls((al_at(gt, 3)).get(head(tns)), dem, gt))
    }
}

/// Loop of xan-t15-instantiate over one trait's parameterized impls.
// local
fn xan_t15_inst_pimpls(pis: Val, dem: Val, gt: Val) -> Val {
    if pis.is_none() {
        gt
    } else {
        xan_t15_inst_pimpls(tail(pis), dem, xan_t15_inst_tuples(al_at(head(pis), 0), head(pis), xan_t15_pimpl_cands(al_at(head(pis), 2), xan_t15_map_car(al_at(head(pis), 1)), dem), gt))
    }
}

/// Add the instances of one parameterized impl at candidate tuples.
// local
fn xan_t15_inst_tuples(tn: String, pi: Val, tuples: Val, gt: Val) -> Val {
    if tuples.is_none() {
        gt
    } else {
        xan_t15_inst_tuples(tn, pi, tail(tuples), xan_t15_add_inst(xan_t15_pimpl_try(pi, head(tuples), gt), gt))
    }
}

/// A missing instance request served by a parameterized impl, or nil.
// local
fn xan_t15_serve_need(need: Val, gt: Val) -> Val {
    xan_t15_serve_loop(al_map_get_or(al_at(gt, 3), head(need), None), tail(need), gt)
}

/// Loop of xan-t15-serve-need.
// local
fn xan_t15_serve_loop(pis: Val, tuple_2: Val, gt: Val) -> Val {
    if pis.is_none() {
        None
    } else {
        let i = xan_t15_pimpl_try(head(pis), tuple_2, gt);
        if i.is_none() {
            xan_t15_serve_loop(tail(pis), tuple_2, gt)
        } else {
            i
        }
    }
}

/// Every parameterized impl has at least one checked instance (design 6.1 per-target rule).
// local
fn xan_t15_chk_pimpl_used(tns: Val, gt: Val) -> Val {
    if tns.is_none() {
        cons(true, None)
    } else {
        let bad = xan_t15_unused_pimpl((al_at(gt, 3)).get(head(tns)), al_map_get_or(al_at(gt, 2), head(tns), None));
        if bad.is_none() {
            xan_t15_chk_pimpl_used(tail(tns), gt)
        } else {
            cons(
                None,
                concat("Verification target impl of ", head(tns), " for (", xan_t15_tuple_text(al_at(bad, 2)), ") has zero checked instances")
            )
        }
    }
}

/// A trait whose default methods no instance ever instantiates is a target with zero checked instances.
// local
fn xan_t15_chk_default_used(tns: Val, gt: Val) -> Val {
    if tns.is_none() {
        cons(true, None)
    } else if (!((xan_t15_unused_default(al_at((al_at(gt, 0)).get(head(tns)), 3), al_map_get_or(al_at(gt, 2), head(tns), None))).is_none())) {
        cons(
            None,
            concat("Verification target default method ", xan_t15_unused_default(al_at((al_at(gt, 0)).get(head(tns)), 3), al_map_get_or(al_at(gt, 2), head(tns), None)), " of trait ", head(tns), " has zero checked instances (every instance overrides it)")
        )
    } else {
        xan_t15_chk_default_used(tail(tns), gt)
    }
}

/// True when some method carries a default body.
// local
fn xan_t15_has_default(ms: Val) -> bool {
    if ms.is_none() {
        None
    } else if (!((al_at(head(ms), 4)).is_none())) {
        true
    } else {
        xan_t15_has_default(tail(ms))
    }
}

/// First default method that no instance inherits (each instance overrides it, or there is none), or nil.
// local
fn xan_t15_unused_default(ms: Val, is: Val) -> Val {
    if ms.is_none() {
        None
    } else if ((!((al_at(head(ms), 4)).is_none())) &&
        (!(al_truthy(&(xan_t15_inherits_p(al_at(head(ms), 0), is)))))) {
        al_at(head(ms), 0)
    } else {
        xan_t15_unused_default(tail(ms), is)
    }
}

/// True when some instance does not override method `m`.
// local
fn xan_t15_inherits_p(m: String, is: Val) -> bool {
    if is.is_none() {
        None
    } else if (!((al_at(head(is), 2)).contains_key(m))) {
        true
    } else {
        xan_t15_inherits_p(m, tail(is))
    }
}

/// First parameterized impl no instance came from.
// local
fn xan_t15_unused_pimpl(pis: Val, is: Val) -> Val {
    if pis.is_none() {
        None
    } else if al_truthy(&(xan_t15_some_inst_of(head(pis), is))) {
        xan_t15_unused_pimpl(tail(pis), is)
    } else {
        head(pis)
    }
}

/// True when some parameterized-impl instance matches this impl's patterns.
// local
fn xan_t15_some_inst_of(pi: Val, is: Val) -> bool {
    if is.is_none() {
        None
    } else if (al_eq(al_at(head(is), 4), sym("param")) &&
        al_truthy(&(head(xan_t15_match_list(al_at(pi, 2), al_at(head(is), 1), xan_t15_map_car(al_at(pi, 1)), HashMap::new(), HashMap::new()))))) {
        true
    } else {
        xan_t15_some_inst_of(pi, tail(is))
    }
}

/// One emission round over the current universe; a missing instance a parameterized impl can supply triggers
/// another round (bounded).
// local
fn xan_t15_rounds(forms: Val, gt: Val, n: i64) -> Val {
    xan_let_ok(
        (_o(xan_t15_chk_overlap(map_keys(al_at(gt, 0)), gt)))(
            _i(xan_t15_chk_all_insts(map_keys(al_at(gt, 2)), gt)),
            gens(xan_t15_collect_gens(forms, gt, HashMap::new())),
            _a((if (n == 0) { xat9_audit_t15_gens(forms, gens) } else { cons(true, None) }))
        ),
        {
            let gt2 = xan_t15_gt(al_at(gt, 0), al_at(gt, 1), al_at(gt, 2), al_at(gt, 3), gens, al_at(gt, 5), al_at(gt, 6), al_at(gt, 7));
            let r = xan_t15_emit_all(forms, gt2, None);
            let g = (if al_truthy(&(al_at(r, 0))) { xan_t15_emit_generated(gt2) } else { r });
            if (al_truthy(&(al_at(r, 0))) && al_truthy(&(al_at(g, 0)))) {
                xan_let_ok(
                    (_u(xan_t15_chk_pimpl_used(map_keys(al_at(gt, 3)), gt2)))(_d(xan_t15_chk_default_used(map_keys(al_at(gt, 0)), gt2))),
                    cons(true, xan_append_fast(al_at(r, 1), reverse(al_at(g, 1))))
                )
            } else if ((!((al_at(g, 3)).is_none())) &&
                (n < 8) &&
                (!((xan_t15_serve_need(al_at(g, 3), gt)).is_none()))) {
                xan_t15_rounds(forms, xan_t15_add_inst(xan_t15_serve_need(al_at(g, 3), gt), gt), al_wrap((n + 1)))
            } else {
                cons(None, al_at(g, 1))
            }
        }
    )
}

/// Per-instance checks over every trait.
// local
fn xan_t15_chk_all_insts(tns: Val, gt: Val) -> Val {
    if tns.is_none() {
        cons(true, None)
    } else {
        xan_let_ok(
            (_c(xan_t15_chk_insts((al_at(gt, 2)).get(head(tns)), gt)))(),
            xan_t15_chk_all_insts(tail(tns), gt)
        )
    }
}

/// Lowercased names of top-level type aliases (`(type Name T)` and generic `(type (Name a) T)`).
pub fn xan_t15_alias_names(forms: Val, acc: Val) -> Val {
    if forms.is_none() {
        acc
    } else if (pairp(head(forms)) && al_eq(head(head(forms)), sym("type")) && pairp(tail(head(forms)))) {
        let h = if pairp(head(tail(head(forms)))) {
            head(head(tail(head(forms))))
        } else {
            head(tail(head(forms)))
        };
        xan_t15_alias_names(tail(forms), if (symbolp(h) && (!h.is_none())) {
            map_put(acc, string_downcase(h.to_string()), true)
        } else {
            acc
        })
    } else {
        xan_t15_alias_names(tail(forms), acc)
    }
}

/// Lowercased names of every declared trait (Wave-T15 and legacy).
pub fn xan_t15_trait_names(forms: Val, acc: Val) -> Val {
    if forms.is_none() {
        acc
    } else if (pairp(head(forms)) && al_eq(head(head(forms)), sym("trait")) && pairp(tail(head(forms)))) {
        let h = if pairp(head(tail(head(forms)))) {
            head(head(tail(head(forms))))
        } else {
            head(tail(head(forms)))
        };
        xan_t15_trait_names(tail(forms), if (symbolp(h) && (!h.is_none())) {
            map_put(acc, string_downcase(h.to_string()), true)
        } else {
            acc
        })
    } else {
        xan_t15_trait_names(tail(forms), acc)
    }
}

/// True when a type expression mentions a type alias name.
pub fn xan_t15_mentions_alias_p(ty: Val, aliases: Val) -> bool {
    if (symbolp(ty) && (!ty.is_none())) {
        aliases.contains_key(string_downcase(ty.to_string()))
    } else if pairp(ty) {
        al_or(
            xan_t15_mentions_alias_p(head(ty), aliases),
            || xan_t15_mentions_alias_p(tail(ty), aliases)
        )
    } else {
        None
    }
}

/// Impl targets naming a type alias fail closed: coherence and instance matching compare spelled types, so an
/// alias could hide an overlap.
pub fn xan_t15_alias_targets(forms: Val, aliases: Val, tnames: Val) -> Val {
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
        if (pairp(app) && al_truthy(&(xan_t15_mentions_alias_p(tail(app), aliases)))) {
            cons(
                None,
                concat("Unmodelled trait: impl target ", format_sexp(app), " names a type alias; write the aliased type (coherence is checked on spelled types)")
            )
        } else {
            xan_t15_alias_targets(tail(forms), aliases, tnames)
        }
    } else {
        xan_t15_alias_targets(tail(forms), aliases, tnames)
    }
}

/// Wave-T15 trait pass: collect traits and impls, build the instance universe, monomorphize every method and
/// constrained generic, and rewrite every call site; programs without Wave-T15 trait forms pass through untouched.
pub fn xan_t15_traits(forms: Val) -> Val {
    if (!al_truthy(&(xan_t15_traits_present_p(forms)))) {
        cons(true, forms)
    } else {
        xan_let_ok(
            (_a(xan_t15_alias_targets(forms, xan_t15_alias_names(forms, HashMap::new()), xan_t15_trait_names(forms, HashMap::new()))))(g1(xan_t15_collect_traits(forms, xan_t15_gt(HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new())))),
            {
                let g2 = xan_t15_collect_legacy(forms, g1);
                xan_let_ok(
                    (g3(xan_t15_collect_impls(forms, g2)))(),
                    {
                        let g4 = xan_t15_gt(al_at(g3, 0), al_at(g3, 1), al_at(g3, 2), al_at(g3, 3), al_at(g3, 4), al_at(g3, 5), al_at(g3, 6), xan_t15_collect_psigs(forms, g3, HashMap::new()));
                        let g5 = xan_t15_instantiate(map_keys(al_at(g4, 3)), xan_t15_demand(forms, None), g4);
                        xan_t15_rounds(forms, g5, 0)
                    }
                )
            }
        )
    }
}

