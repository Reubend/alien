// [Alien pure view (rust) | 250 fns, 0 structs | 0 effectful]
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
fn al_vec_ref<T: Clone>(v: impl AsRef<[T]>, i: i64) -> T { let s = v.as_ref(); let k = if i < 0 { (s.len() as i64) + i } else { i }; s[k as usize].clone() }
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// True for a reserved record term name (`" rec:<shape>"`).
pub fn xa_gtrec_name_p(nm: Val) -> Val {
    if stringp(nm) {
        (if (nm.len() >= 6) { string_eq_at(nm, 0, " rec:") } else { None })
    } else {
        None
    }
}

/// True for a record term `("g" " rec:<shape>" args)`.
pub fn xa_gtrec_term_p(t0: Val) -> Val {
    if pairp(t0) {
        if (head(t0) == "g") {
            (if pairp(tail(t0)) { xa_gtrec_name_p(nth(1, t0)) } else { None })
        } else {
            None
        }
    } else {
        None
    }
}

/// Mode leaf of a record built from an annotation (rigid: unknown keys are errors).
pub fn xa_gtrec_rigid() -> Val {
    " rec-rigid"
}

/// Mode leaf of a record inferred from a literal (growable by `put`).
pub fn xa_gtrec_lit() -> Val {
    " rec-lit"
}

/// Appends the `:<len>:<key>:<r|o>` segment of every sorted field to the shape string `acc`.
pub fn xa_gtrec_shape_loop(fields: Val, acc: Val) -> Val {
    if fields.is_none() {
        acc
    } else {
        let k = head(head(fields));
        xa_gtrec_shape_loop(tail(fields), concat(acc, concat(":", concat(k.len().to_string(), concat(":", concat(k, xa_gtrec_req_tag(nth(1, head(fields)))))))))
    }
}

/// Shape tag of a field's requiredness: `:r` required, `:h` required only by `has` narrowing (still deletable),
/// `:o` optional.
pub fn xa_gtrec_req_tag(rq: Val) -> Val {
    if al_eq(rq, sym("has")) {
        ":h"
    } else if al_truthy(&(rq)) {
        ":r"
    } else {
        ":o"
    }
}

/// Injective shape name of a record: open flag, then each sorted key length-prefixed with its requiredness.
pub fn xa_gtrec_shape(fields: Val, open_p: Val) -> Val {
    xa_gtrec_shape_loop(fields, concat(" rec:", (if al_truthy(&(open_p)) { "o" } else { "c" })))
}

/// Field types of a field list, in order.
pub fn xa_gtrec_field_types(fields: Val, acc: Val) -> Val {
    if fields.is_none() {
        reverse(acc)
    } else {
        xa_gtrec_field_types(tail(fields), cons(nth(2, head(fields)), acc))
    }
}

/// Builds a record term from sorted fields `((key req type) ...)`, the open flag, the row (nil when none) and
/// the mode leaf. A row variable makes the record open.
pub fn xa_gtrec_mk(fields: Val, open_p: Val, row: Val, mode: Val) -> Val {
    vec![
        "g",
        xa_gtrec_shape(fields, (if al_truthy(&(open_p)) { open_p } else { (!row.is_none()) })),
        xa_append_fast(
            xa_gtrec_field_types(fields, None),
            vec![(if row.is_none() { " rec-nil" } else { row }), mode]
        )
    ]
}

/// Parses the `:<len>:<key>:<r|o>` segments of a shape name from index `i` into `((key req) ...)`.
pub fn xa_gtrec_shape_fields(nm: Val, i: Val, acc: Val) -> Val {
    if (i >= nm.len()) {
        reverse(acc)
    } else {
        let j = string_find(nm, ":", (i + 1));
        let kl = xa_parse_uint_str(
            (&nm[(i + 1)..j] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
            0,
            0
        );
        let k = (&nm[(j + 1)..(j + (1 + kl))] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
        let rq = al_at(nm, (j + (2 + kl)));
        xa_gtrec_shape_fields(nm, (j + (3 + kl)), cons(vec![k, (if (rq == 114) { true } else { (if (rq == 104) { sym("has") } else { None }) })], acc))
    }
}

/// Zips parsed `(key req)` pairs with their argument types into fields; returns `(fields . rest-args)`.
pub fn xa_gtrec_zip(krs: Val, args: Val, acc: Val) -> Val {
    if krs.is_none() {
        cons(reverse(acc), args)
    } else {
        xa_gtrec_zip(tail(krs), tail(args), cons(vec![head(head(krs)), nth(1, head(krs)), head(args)], acc))
    }
}

/// Unflattened view `(fields open-p row mode)` of a record term (`row` nil when the slot holds `" rec-nil"`).
pub fn xa_gtrec_view(t0: Val) -> Val {
    let nm = nth(1, t0);
    let z = xa_gtrec_zip(xa_gtrec_shape_fields(nm, 6, None), nth(2, t0), None);
    let rest = tail(z);
    let row = (if pairp(rest) { head(rest) } else { None });
    let mode = (if (pairp(rest) && pairp(tail(rest))) { nth(1, rest) } else { xa_gtrec_rigid() });
    vec![head(z), (al_at(nm, 5) == 111), (if (row == " rec-nil") { None } else { row }), mode]
}

/// Display name of a row variable term for diagnostics.
pub fn xa_gtrec_row_name(row: Val) -> Val {
    if (pairp(row) && (head(row) == "tp")) {
        (nth(1, row)).to_string()
    } else {
        "r"
    }
}

/// Inserts field `f` into sorted fields `xs`, raising the row-label clash when the key is already present.
pub fn xa_gtrec_merge_one(f: Val, xs: Val, pre: Val, row: Val) -> Val {
    if xs.is_none() {
        xa_rev_prepend(pre, vec![f])
    } else if (head(f) == head(head(xs))) {
        panic!("{}", concat("Type error: row ", concat(xa_gtrec_row_name(row), concat(" already lacks key ", head(f)))));
    } else if al_truthy(&(xa_rec_str_lt(head(f), head(head(xs))))) {
        xa_rev_prepend(pre, cons(f, xs))
    } else {
        xa_gtrec_merge_one(f, tail(xs), cons(head(xs), pre), row)
    }
}

/// Merges the fields a bound row contributes into the outer fields (duplicate labels rejected).
pub fn xa_gtrec_merge_fields(fields: Val, extra: Val, row: Val) -> Val {
    if extra.is_none() {
        fields
    } else {
        xa_gtrec_merge_fields(xa_gtrec_merge_one(head(extra), fields, None, row), tail(extra), row)
    }
}

/// Flattening worker: follows bound rows, merging their fields, until an unbound row variable, a rigid row, an
/// anonymous open tail (`any`), or the end of a closed record.
pub fn xa_gtrec_flat_loop(fields: Val, open_p: Val, row: Val, mode: Val, subst: Val, n: Val) -> Val {
    if row.is_none() {
        vec![fields, open_p, None, mode]
    } else {
        let d = xa_gtyp_deref(row, subst);
        if (n > 64) {
            panic!("{}", "Type error: record row chain exceeds the type size budget");
        } else if al_truthy(&(xa_gtrec_term_p(d))) {
            let v = xa_gtrec_view(d);
            xa_gtrec_flat_loop(xa_gtrec_merge_fields(fields, nth(0, v), row), nth(1, v), nth(2, v), mode, subst, (n + 1))
        } else if (d.is_none() || stringp(d)) {
            vec![fields, true, None, mode]
        } else {
            vec![fields, true, d, mode]
        }
    }
}

/// Flattened view `(fields open-p row mode)` of a record term under `subst`: bound rows are merged in, so `row` is
/// nil (closed or anonymous open) or an unbound / rigid row variable.
pub fn xa_gtrec_flat(t0: Val, subst: Val) -> Val {
    let v = xa_gtrec_view(t0);
    xa_gtrec_flat_loop(nth(0, v), nth(1, v), nth(2, v), nth(3, v), subst, 0)
}

/// Fields of a flattened view.
pub fn xa_gtrec_f_fields(fv: Val) -> Val {
    nth(0, fv)
}

/// True when a flattened view is open (an anonymous tail or a row variable).
pub fn xa_gtrec_f_open(fv: Val) -> Val {
    al_or(nth(1, fv), || (!((nth(2, fv)).is_none())))
}

/// Row variable of a flattened view, or nil.
pub fn xa_gtrec_f_row(fv: Val) -> Val {
    nth(2, fv)
}

/// True when a flattened view comes from an annotation (rigid mode).
pub fn xa_gtrec_f_rigid_p(fv: Val) -> Val {
    (!(nth(3, fv) == " rec-lit"))
}

/// Rebuilds a term from a flattened view.
pub fn xa_gtrec_of_flat(fv: Val) -> Val {
    xa_gtrec_mk(nth(0, fv), nth(1, fv), nth(2, fv), nth(3, fv))
}

/// Normalizes a resolved record term (every row already substituted) into one flat term, so `xa-gtyp-resolve-eval`
/// never leaves a record nested in another's row slot; any other term is returned unchanged.
pub fn xa_gtrec_resolved_fix(t0: Val) -> Val {
    if (al_truthy(&(xa_gtrec_term_p(t0))) && al_truthy(&(xa_gtrec_term_p(nth(2, xa_gtrec_view(t0)))))) {
        xa_gtrec_of_flat(xa_gtrec_flat(t0, None))
    } else {
        t0
    }
}

/// Fields with the entry of key `k` replaced (or inserted) by `(k req tp)`.
pub fn xa_gtrec_field_put(fields: Val, k: Val, req: Val, tp: Val, pre: Val) -> Val {
    if fields.is_none() {
        xa_rev_prepend(pre, vec![vec![k, req, tp]])
    } else if (head(head(fields)) == k) {
        xa_rev_prepend(pre, cons(vec![k, req, tp], tail(fields)))
    } else if al_truthy(&(xa_rec_str_lt(k, head(head(fields))))) {
        xa_rev_prepend(pre, cons(vec![k, req, tp], fields))
    } else {
        xa_gtrec_field_put(tail(fields), k, req, tp, cons(head(fields), pre))
    }
}

/// Fields without key `k`.
pub fn xa_gtrec_field_del(fields: Val, k: Val, acc: Val) -> Val {
    if fields.is_none() {
        reverse(acc)
    } else if (head(head(fields)) == k) {
        xa_rev_prepend(acc, tail(fields))
    } else {
        xa_gtrec_field_del(tail(fields), k, cons(head(fields), acc))
    }
}

/// Row term of a raw row variable name: its binding in `tmap` (an instantiated variable at a call site, a skolem in
/// its own body, `xa-gtyp-lr-get`), else a rigid `("tp" r)` when it is a declared type parameter, else nil (anonymous).
pub fn xa_gtrec_raw_row(rv: Val, tmap: Val, st0: Val) -> Val {
    if rv.is_none() {
        None
    } else {
        let hit = xa_gtyp_lr_get(rv, tmap);
        if (!hit.is_none()) {
            tail(hit)
        } else if al_truthy(&(xa_sb_has_p(rv, xa_sb_get_val(" ?all_tparams", st0)))) {
            vec!["tp", rv]
        } else {
            None
        }
    }
}

/// Starts evaluating a raw record annotation: parses it, then evaluates each field type through the raw
/// evaluator's frame kind 11 (`xa-gtrec-raw-cont`), building `("g" " rec:<shape>" ...)` in rigid mode.
pub fn xa_gtrec_raw_start(rawt: Val, tmap: Val, st0: Val, kstk: Val) -> Val {
    let pr = xa_rec_parse(rawt);
    let fields = xa_rec_p_fields(pr);
    let row = xa_gtrec_raw_row(xa_rec_p_row(pr), tmap, st0);
    let open_p = xa_rec_p_open(pr);
    if fields.is_none() {
        xa_gtyp_raw_cont(xa_gtrec_mk(None, open_p, row, xa_gtrec_rigid()), tmap, st0, kstk)
    } else {
        xa_gtyp_raw_eval(
            nth(2, head(fields)),
            tmap,
            st0,
            cons(vec![11, fields, None, tail(fields), open_p, row], kstk)
        )
    }
}

/// Frame kind 11 of `xa-gtyp-raw-cont`: records the evaluated type of the current field and either evaluates the
/// next field type or assembles the record term.
pub fn xa_gtrec_raw_cont(val: Val, tmap: Val, st0: Val, fr: Val, rem: Val) -> Val {
    let done = cons(val, nth(2, fr));
    let todo = nth(3, fr);
    if todo.is_none() {
        xa_gtyp_raw_cont(
            xa_gtrec_mk(xa_gtrec_zip_types(nth(1, fr), reverse(done), None), nth(4, fr), nth(5, fr), xa_gtrec_rigid()),
            tmap,
            st0,
            rem
        )
    } else {
        xa_gtyp_raw_eval(
            nth(2, head(todo)),
            tmap,
            st0,
            cons(vec![11, nth(1, fr), done, tail(todo), nth(4, fr), nth(5, fr)], rem)
        )
    }
}

/// Pairs parsed raw fields `(key req rawT)` with their evaluated types.
pub fn xa_gtrec_zip_types(fields: Val, ts: Val, acc: Val) -> Val {
    if fields.is_none() {
        reverse(acc)
    } else {
        xa_gtrec_zip_types(tail(fields), tail(ts), cons(vec![head(head(fields)), nth(1, head(fields)), head(ts)], acc))
    }
}

/// Generic term of a record mono code (`"rec:<canon>"`), for signatures the checker reads from the mono table.
pub fn xa_gtrec_from_code(c: Val) -> Val {
    xa_gtyp_raw_eval(xa_rec_code_tree(c), None, None, None)
}

/// Walks two sorted field lists (actual `as`, expected `es`) into `(ok pairs extra-actual missing-expected)`;
/// `ok` turns nil when an expected required key is only optional in the actual.
pub fn xa_gtrec_cmp(as_: Val, es: Val, ok: Val, pairs: Val, extra: Val, missing: Val) -> Val {
    if (as_.is_none() && es.is_none()) {
        vec![ok, pairs, reverse(extra), reverse(missing)]
    } else if (es.is_none() ||
        ((!as_.is_none()) && al_truthy(&(xa_rec_str_lt(head(head(as_)), head(head(es))))))) {
        xa_gtrec_cmp(tail(as_), es, ok, pairs, cons(head(as_), extra), missing)
    } else if (as_.is_none() || al_truthy(&(xa_rec_str_lt(head(head(es)), head(head(as_)))))) {
        xa_gtrec_cmp(as_, tail(es), ok, pairs, extra, cons(head(es), missing))
    } else {
        let a = head(as_);
        let e = head(es);
        xa_gtrec_cmp(tail(as_), tail(es), (if al_truthy(&(ok)) { (if (nth(1, e)).is_none() { true } else { nth(1, a) }) } else { None }), cons(cons(nth(2, a), nth(2, e)), pairs), extra, missing)
    }
}

/// True when every field of `fs` is optional.
pub fn xa_gtrec_all_opt_p(fs: Val) -> Val {
    if fs.is_none() {
        true
    } else if al_truthy(&(nth(1, head(fs)))) {
        None
    } else {
        xa_gtrec_all_opt_p(tail(fs))
    }
}

/// True when unbound row variable `rv` occurs in the actual's field types or row.
pub fn xa_gtrec_row_occurs_p(rv: Val, fa: Val, subst: Val) -> Val {
    if pairp(rv) {
        if (head(rv) == "uv") {
            xa_gtyp_occurs_p(
                nth(1, rv),
                cons(
                    (if xa_gtrec_f_row(fa).is_none() { " rec-nil" } else { xa_gtrec_f_row(fa) }),
                    xa_gtrec_field_types(xa_gtrec_f_fields(fa), None)
                ),
                subst
            )
        } else {
            None
        }
    } else {
        None
    }
}

/// Record-against-record subtyping (Section 4.3): width rules for closed / open / row-polymorphic expected
/// records, optional-key rules, row binding (a rigid row absorbs no label), then covariant field pairs. An extra
/// actual field owing a negative effect claim is never forgotten: neither an anonymous `&open` tail nor a row
/// variable (whose generic body may widen it to a map) may absorb it, so the tail of every open record owes none.
pub fn xa_gtrec_unify_rr(fa: Val, fe: Val, rem: Val, subst: Val, n: Val) -> Val {
    let c = xa_gtrec_cmp(xa_gtrec_f_fields(fa), xa_gtrec_f_fields(fe), true, None, None, None);
    let extra = nth(2, c);
    let missing = nth(3, c);
    let a_open = xa_gtrec_f_open(fa);
    let erow = xa_gtrec_f_row(fe);
    let arow = xa_gtrec_f_row(fa);
    if (nth(0, c)).is_none() {
        cons(None, subst)
    } else if xa_gtrec_all_opt_p(missing).is_none() {
        cons(None, subst)
    } else if ((!missing.is_none()) && al_truthy(&(a_open))) {
        cons(None, subst)
    } else if (xa_gtrec_f_open(fe).is_none() && (al_truthy(&(a_open)) || (!extra.is_none()))) {
        cons(None, subst)
    } else if al_truthy(&(xa_gtrec_neg_claim_p(extra, subst))) {
        cons(None, subst)
    } else if erow.is_none() {
        xa_gtyp_unify_loop_n(xa_obj_wasm_bs(nth(1, c), rem), subst, n)
    } else if (head(erow) == "uv") {
        if al_truthy(&(xa_gtrec_row_occurs_p(erow, fa, subst))) {
            cons(None, subst)
        } else {
            xa_gtyp_unify_loop_n(
                xa_obj_wasm_bs(nth(1, c), rem),
                xa_avl_put(xa_gtyp_uv_key(nth(1, erow)), xa_gtrec_mk(extra, nth(1, fa), arow, nth(3, fa)), subst),
                n
            )
        }
    } else if (extra.is_none() && (!arow.is_none()) && (xa_gtyp_deref(arow, subst) == erow)) {
        xa_gtyp_unify_loop_n(xa_obj_wasm_bs(nth(1, c), rem), subst, n)
    } else {
        cons(None, subst)
    }
}

/// True when some field type of a record makes a NEGATIVE effect claim, which widening to a map would erase.
pub fn xa_gtrec_neg_claim_p(fields: Val, subst: Val) -> Val {
    if fields.is_none() {
        None
    } else if al_truthy(&(xa_gtyp_eff_claim_neg_p(nth(2, head(fields)), subst))) {
        true
    } else {
        xa_gtrec_neg_claim_p(tail(fields), subst)
    }
}

/// Common type of all field types when they are equal, closing heterogeneous closed records carrying typed `(pid M)`
/// protocols to `(or ...)` so widening to `(map sym V)` cannot erase them, else nil (gradual `any`).
pub fn xa_gtrec_common_type(fields: Val, subst: Val, acc: Val) -> Val {
    if fields.is_none() {
        acc
    } else if al_eq(acc, sym("none")) {
        xa_gtrec_common_type_close(fields, subst)
    } else {
        xa_gtrec_common_type_loop(fields, subst, acc)
    }
}

/// Pushes `(field-type . v)` for every field.
pub fn xa_gtrec_push_to_one(fields: Val, v: Val, rem: Val) -> Val {
    if fields.is_none() {
        rem
    } else {
        xa_gtrec_push_to_one(tail(fields), v, cons(cons(nth(2, head(fields)), v), rem))
    }
}

/// True when a type is unknown or an unbound unification variable.
pub fn xa_gtrec_open_or_any_p(d: Val) -> Val {
    (d.is_none() || (pairp(d) && (head(d) == "uv")))
}

/// Record actual against a non-record expected type: widening to bare `map` (and `any`), to `(map K V)` for closed
/// records (`sym <: K`, fields `<: V`), to `(map any any)` only for open ones, never when a field makes a negative
/// effect claim.
pub fn xa_gtrec_unify_rm(t1: Val, t2: Val, rem: Val, subst: Val, n: Val) -> Val {
    let fa = xa_gtrec_flat(t1, subst);
    let fs = xa_gtrec_f_fields(fa);
    if al_truthy(&(xa_gtrec_neg_claim_p(fs, subst))) {
        cons(None, subst)
    } else if (t2 == "map") {
        xa_gtyp_unify_loop_n(rem, subst, n)
    } else if (pairp(t2) &&
        ((head(t2) == "g") || (head(t2) == "m")) &&
        (nth(1, t2) == "map") &&
        (xa_list_len(nth(2, t2)) == 2)) {
        let dk = xa_gtyp_deref(nth(0, nth(2, t2)), subst);
        let dv = xa_gtyp_deref(nth(1, nth(2, t2)), subst);
        if al_truthy(&(xa_gtrec_f_open(fa))) {
            if (al_truthy(&(xa_gtrec_open_or_any_p(dk))) && al_truthy(&(xa_gtrec_open_or_any_p(dv)))) {
                xa_gtyp_unify_loop_n(cons(cons(None, dk), cons(cons(None, dv), rem)), subst, n)
            } else {
                cons(None, subst)
            }
        } else if (pairp(dv) && (head(dv) == "uv")) {
            let ct = xa_gtrec_common_type(fs, subst, sym("none"));
            xa_gtyp_unify_loop_n(
                cons(cons("sym", dk), rem),
                xa_avl_put(xa_gtyp_uv_key(nth(1, dv)), (if al_eq(ct, sym("none")) { None } else { ct }), subst),
                n
            )
        } else {
            xa_gtyp_unify_loop_n(cons(cons("sym", dk), xa_gtrec_push_to_one(fs, dv, rem)), subst, n)
        }
    } else {
        cons(None, subst)
    }
}

/// True for an empty inferred map builder `("m" "map" (uv uv))` (a fresh `(make-map)`), which is exactly the
/// closed empty record.
pub fn xa_gtrec_empty_builder_p(t1: Val, subst: Val) -> Val {
    if pairp(t1) {
        if (head(t1) == "m") {
            if (nth(1, t1) == "map") {
                if (xa_list_len(nth(2, t1)) == 2) {
                    if al_truthy(&(xa_gtrec_open_or_any_p(xa_gtyp_deref(nth(0, nth(2, t1)), subst)))) {
                        xa_gtrec_open_or_any_p(xa_gtyp_deref(nth(1, nth(2, t1)), subst))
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

/// Non-record actual against an expected record nested inside a type: an empty builder is the closed empty record;
/// anything else (a bare or typed map) proves no key and is rejected. A bare `map` is accepted only at a top-level
/// guarded boundary (`xa-gtrec-map-boundary-p`, from `xa-gtyp-unify-one`).
pub fn xa_gtrec_unify_mr(t1: Val, t2: Val, rem: Val, subst: Val, n: Val) -> Val {
    if al_truthy(&(xa_gtrec_empty_builder_p(t1, subst))) {
        xa_gtrec_unify_rr(vec![None, None, None, " rec-lit"], xa_gtrec_flat(t2, subst), rem, subst, n)
    } else {
        cons(None, subst)
    }
}

/// Entry of `xa-gtyp-unify-loop-n` when either side is a record (`t1` actual, `t2` expected, both dereferenced).
pub fn xa_gtrec_unify(t1: Val, t2: Val, rem: Val, subst: Val, n: Val) -> Val {
    if (al_truthy(&(xa_gtrec_term_p(t1))) && al_truthy(&(xa_gtrec_term_p(t2)))) {
        xa_gtrec_unify_rr(xa_gtrec_flat(t1, subst), xa_gtrec_flat(t2, subst), rem, subst, n)
    } else if al_truthy(&(xa_gtrec_term_p(t1))) {
        xa_gtrec_unify_rm(t1, t2, rem, subst, n)
    } else {
        xa_gtrec_unify_mr(t1, t2, rem, subst, n)
    }
}

/// Key-paired children of two record terms for the any-against-claim walk (`xa-gtyp-any-claim-push`): records of
/// different shapes pair field types by key, never by position, and share their row slots.
pub fn xa_gtrec_claim_pairs(a: Val, b: Val, rem: Val) -> Val {
    let va = xa_gtrec_view(a);
    let vb = xa_gtrec_view(b);
    let c = xa_gtrec_cmp(nth(0, va), nth(0, vb), true, None, None, None);
    let rows = if ((!((nth(2, va)).is_none())) && (!((nth(2, vb)).is_none()))) {
        cons(cons(nth(2, va), nth(2, vb)), rem)
    } else {
        rem
    };
    xa_obj_wasm_bs(nth(1, c), rows)
}

/// Invariant (`(pid ...)`) equality of two records: same keys, requiredness and openness, identical row, field
/// types compared pairwise; returns the extended worklist or `'fail`. The mode leaf is ignored, so a literal record
/// meets the same declared record.
pub fn xa_gtrec_inv_eq_push(a: Val, b: Val, subst: Val, rem: Val) -> Val {
    let fa = xa_gtrec_flat(a, subst);
    let fb = xa_gtrec_flat(b, subst);
    let c = xa_gtrec_cmp(xa_gtrec_f_fields(fa), xa_gtrec_f_fields(fb), true, None, None, None);
    let ra = xa_gtrec_f_row(fa);
    let rb = xa_gtrec_f_row(fb);
    if (al_truthy(&(nth(0, c))) &&
        (nth(2, c)).is_none() &&
        (nth(3, c)).is_none() &&
        (xa_gtrec_f_open(fa) == xa_gtrec_f_open(fb)) &&
        al_truthy(&(xa_gtrec_req_eq_p(xa_gtrec_f_fields(fa), xa_gtrec_f_fields(fb)))) &&
        ((ra == rb) || (pairp(ra) && (head(ra) == "uv")) || (pairp(rb) && (head(rb) == "uv")))) {
        xa_obj_wasm_bs(nth(1, c), rem)
    } else {
        sym("fail")
    }
}

/// True when two key-equal sorted field lists agree on requiredness.
pub fn xa_gtrec_req_eq_p(as_: Val, bs: Val) -> Val {
    if (as_.is_none() || bs.is_none()) {
        true
    } else if (!((nth(1, head(as_))).is_none() == (nth(1, head(bs))).is_none())) {
        None
    } else {
        xa_gtrec_req_eq_p(tail(as_), tail(bs))
    }
}

/// Explicit-stack test that a type holds a record somewhere an unchecked value would forge it: a record with a
/// named row (at any depth, even directly at a guarded boundary), or any record nested inside a container (whose
/// shallow guard never checks elements, length-indexed vectors included) or returned by a function type (a `functionp`
/// guard never checks results). `(? record)` at the top keeps the boundary guard and is allowed, and a `(pid M)` holds
/// no message value (its senders are checked), so it is not a container here.
pub fn xa_gtrec_cast_bad_loop(stk: Val, subst: Val, n: Val) -> Val {
    if (stk.is_none() || (n > 4096)) {
        None
    } else {
        let t0 = xa_gtyp_deref(head(head(stk)), subst);
        let inside = tail(head(stk));
        let rem = tail(stk);
        if al_truthy(&(xa_gtrec_term_p(t0))) {
            let fv = xa_gtrec_flat(t0, subst);
            if (al_truthy(&(inside)) ||
                al_truthy(&(xa_gtrec_row_var_p(nth(2, xa_gtrec_view(t0))))) ||
                (!xa_gtrec_f_row(fv).is_none())) {
                true
            } else {
                xa_gtrec_cast_bad_loop(xa_nt_gref_push_pol(xa_gtrec_field_types(xa_gtrec_f_fields(fv), None), None, rem), subst, (n + 1))
            }
        } else if (pairp(t0) && (head(t0) == "?")) {
            xa_gtrec_cast_bad_loop(cons(cons(nth(1, t0), inside), rem), subst, (n + 1))
        } else if (pairp(t0) && (head(t0) == "g") && (nth(1, t0) == "pid")) {
            xa_gtrec_cast_bad_loop(rem, subst, (n + 1))
        } else if (pairp(t0) && (head(t0) == "vn")) {
            xa_gtrec_cast_bad_loop(cons(cons(nth(2, t0), true), rem), subst, (n + 1))
        } else if (pairp(t0) && (head(t0) == "fn")) {
            xa_gtrec_cast_bad_loop(cons(cons(nth(2, t0), true), rem), subst, (n + 1))
        } else if (pairp(t0) && ((head(t0) == "g") || (head(t0) == "m") || (head(t0) == "h"))) {
            xa_gtrec_cast_bad_loop(xa_nt_gref_push_pol((if (head(t0) == "h") { xa_gtyp_het_elems(t0) } else { nth(2, t0) }), true, rem), subst, (n + 1))
        } else if (pairp(t0) && ((head(t0) == "or") || (head(t0) == "values"))) {
            xa_gtrec_cast_bad_loop(xa_nt_gref_push_pol(nth(1, t0), inside, rem), subst, (n + 1))
        } else {
            xa_gtrec_cast_bad_loop(rem, subst, (n + 1))
        }
    }
}

/// True when a record's row slot holds a row variable term (instantiated or rigid), whatever it is bound to: the
/// cast checks run after an unknown actual already bound open variables to `any`.
pub fn xa_gtrec_row_var_p(row: Val) -> Val {
    (pairp(row) && ((head(row) == "uv") || (head(row) == "tp")))
}

/// True when no unknown value may be cast to `t2` even at a guarded boundary (a named row, or a record nested in
/// a container); joined into `xa-gtyp-eff-cast-bad-p`.
pub fn xa_gtrec_cast_bad_p(t2: Val, subst: Val) -> Val {
    xa_gtrec_cast_bad_loop(vec![cons(t2, None)], subst, 0)
}

/// True when a declared type holds a record at the top (directly, nullable, or as a union member), the binder
/// positions that reject an implicit cast.
pub fn xa_gtrec_top_rec_p(declt: Val, subst: Val) -> Val {
    xa_gtrec_top_any_p(vec![declt], subst, sym("rec"), 0)
}

/// Explicit-stack test that some member of the types in `stk`, looking through `?` and `or`, is a record (`what`
/// `'rec`) or an unchecked map-like actual (`'unchecked`: unknown, bare `map`, or a typed/inferred map).
pub fn xa_gtrec_top_any_p(stk: Val, subst: Val, what: Val, n: Val) -> Val {
    if (stk.is_none() || (n > 256)) {
        None
    } else {
        let d = xa_gtyp_deref(head(stk), subst);
        if (al_eq(what, sym("rec")) && al_truthy(&(xa_gtrec_term_p(d)))) {
            true
        } else if (al_eq(what, sym("unchecked")) &&
            (d.is_none() ||
                (d == "map") ||
                (pairp(d) && ((head(d) == "g") || (head(d) == "m")) && (nth(1, d) == "map")))) {
            true
        } else if (pairp(d) && (head(d) == "?")) {
            xa_gtrec_top_any_p(cons(nth(1, d), tail(stk)), subst, what, (n + 1))
        } else if al_truthy(&(xa_gtyp_or_p(d))) {
            xa_gtrec_top_any_p(xa_append_fast(nth(1, d), tail(stk)), subst, what, (n + 1))
        } else {
            xa_gtrec_top_any_p(tail(stk), subst, what, (n + 1))
        }
    }
}

/// True when a bare `map` (or `(? map)`) actual meets a record (or `(? record)`) at a top-level guarded boundary
/// (parameter, return or struct field): the runtime predicate checks it, so the gradual cast is allowed there.
pub fn xa_gtrec_map_boundary_p(t1: Val, t2: Val, subst: Val) -> Val {
    let d1 = xa_gtyp_deref(t1, subst);
    let d2 = xa_gtyp_deref(t2, subst);
    if ((d1 == "map") ||
            (pairp(d1) && (head(d1) == "?") && (xa_gtyp_deref(nth(1, d1), subst) == "map"))) {
        if al_truthy(&(al_or(
                xa_gtrec_term_p(d2),
                || if pairp(d2) {
                    (if (head(d2) == "?") { xa_gtrec_term_p(xa_gtyp_deref(nth(1, d2), subst)) } else { None })
                } else {
                    None
                }
            ))) {
            (xa_gtyp_eff_cast_bad_p(d2, subst)).is_none()
        } else {
            None
        }
    } else {
        None
    }
}

/// True for an actual a record binder cannot accept without a runtime guard: unknown, a bare `map`, or a typed or
/// inferred non-record map, also as a nullable or union member.
pub fn xa_gtrec_uncheck_actual_p(cval: Val, subst: Val) -> Val {
    if (xa_gtyp_deref(cval, subst)).is_none() {
        true
    } else {
        xa_gtrec_top_any_p(vec![cval], subst, sym("unchecked"), 0)
    }
}

/// Rejects an implicit cast of an unchecked value into a record at an unguarded binder (`let`, `bind`, `setq`):
/// only parameters, returns and struct fields carry the runtime guard a cast needs.
pub fn xa_gtrec_chk_binder_cast(cval: Val, declt: Val, subst: Val, what: Val) -> Val {
    if (al_truthy(&(xa_gtrec_top_rec_p(declt, subst))) &&
        al_truthy(&(xa_gtrec_uncheck_actual_p(cval, subst)))) {
        panic!("{}", concat("Type error: cannot cast an untyped value into (record ...) at a ", concat(what, "; pass it through a typed function parameter")));
    } else {
        true
    }
}

/// Joins the fields of two closed records: union of keys, a key on one side only (or optional on either) optional,
/// field types joined. Returns `(fields . dyn)`.
pub fn xa_gtrec_join_closed(as_: Val, bs: Val, dyn_: Val, strict_p: Val, acc: Val) -> Val {
    if (as_.is_none() && bs.is_none()) {
        cons(reverse(acc), dyn_)
    } else if (bs.is_none() ||
        ((!as_.is_none()) && al_truthy(&(xa_rec_str_lt(head(head(as_)), head(head(bs))))))) {
        xa_gtrec_join_closed(tail(as_), bs, dyn_, strict_p, cons(vec![head(head(as_)), None, nth(2, head(as_))], acc))
    } else if (as_.is_none() || al_truthy(&(xa_rec_str_lt(head(head(bs)), head(head(as_)))))) {
        xa_gtrec_join_closed(as_, tail(bs), dyn_, strict_p, cons(vec![head(head(bs)), None, nth(2, head(bs))], acc))
    } else {
        let jr = xa_gtyp_join2_strict(nth(2, head(as_)), nth(2, head(bs)), dyn_, strict_p);
        xa_gtrec_join_closed(tail(as_), tail(bs), tail(jr), strict_p, cons(
            vec![
                head(head(as_)),
                (if (al_truthy(&(nth(1, head(as_)))) && al_truthy(&(nth(1, head(bs))))) { true } else { None }),
                head(jr)
            ],
            acc
        ))
    }
}

/// Joins the common explicit keys of two records with an open side (keys on one side only drop into the open tail).
pub fn xa_gtrec_join_common(as_: Val, bs: Val, dyn_: Val, strict_p: Val, acc: Val) -> Val {
    if (as_.is_none() || bs.is_none()) {
        cons(reverse(acc), dyn_)
    } else if al_truthy(&(xa_rec_str_lt(head(head(as_)), head(head(bs))))) {
        xa_gtrec_join_common(tail(as_), bs, dyn_, strict_p, acc)
    } else if al_truthy(&(xa_rec_str_lt(head(head(bs)), head(head(as_))))) {
        xa_gtrec_join_common(as_, tail(bs), dyn_, strict_p, acc)
    } else {
        let jr = xa_gtyp_join2_strict(nth(2, head(as_)), nth(2, head(bs)), dyn_, strict_p);
        xa_gtrec_join_common(tail(as_), tail(bs), tail(jr), strict_p, cons(
            vec![
                head(head(as_)),
                (if (al_truthy(&(nth(1, head(as_)))) && al_truthy(&(nth(1, head(bs))))) { true } else { None }),
                head(jr)
            ],
            acc
        ))
    }
}

/// Join of two records (Section 4.3): closed with closed over the union of keys; with an open side over the common
/// keys, keeping a row only when both rows are the same variable and no key was dropped (a dropped key would let the
/// shared row later claim it at another type). Mode is rigid iff both are rigid. Never fails.
pub fn xa_gtrec_join_rr(d1: Val, d2: Val, dyn_: Val, strict_p: Val) -> Val {
    let f1 = xa_gtrec_flat(d1, head(dyn_));
    let f2 = xa_gtrec_flat(d2, head(dyn_));
    let mode = if (al_truthy(&(xa_gtrec_f_rigid_p(f1))) && al_truthy(&(xa_gtrec_f_rigid_p(f2)))) {
        xa_gtrec_rigid()
    } else {
        xa_gtrec_lit()
    };
    if (xa_gtrec_f_open(f1).is_none() && xa_gtrec_f_open(f2).is_none()) {
        let jr = xa_gtrec_join_closed(xa_gtrec_f_fields(f1), xa_gtrec_f_fields(f2), dyn_, strict_p, None);
        cons(xa_gtrec_mk(head(jr), None, None, mode), tail(jr))
    } else {
        let jr = xa_gtrec_join_common(xa_gtrec_f_fields(f1), xa_gtrec_f_fields(f2), dyn_, strict_p, None);
        let r1 = xa_gtrec_f_row(f1);
        let nj = xa_list_len(head(jr));
        let row = if ((!r1.is_none()) &&
                (r1 == xa_gtrec_f_row(f2)) &&
                (nj == xa_list_len(xa_gtrec_f_fields(f1))) &&
                (nj == xa_list_len(xa_gtrec_f_fields(f2)))) {
            r1
        } else {
            None
        };
        cons(xa_gtrec_mk(head(jr), true, row, mode), tail(jr))
    }
}

/// Join of a record with any other type: two records join structurally; a record with a map widens to bare `map`;
/// with a closed union it joins into the union (as does a record whose fields make a negative effect claim, which
/// widening would erase); anything else is gradual `any`, exactly as the map literal a record
/// literal replaces joined before Wave-T15 (so `(if c 'streamed (map ':streamed t))` keeps compiling).
pub fn xa_gtrec_join(d1: Val, d2: Val, dyn_: Val, strict_p: Val) -> Val {
    if (al_truthy(&(xa_gtrec_term_p(d1))) && al_truthy(&(xa_gtrec_term_p(d2)))) {
        xa_gtrec_join_rr(d1, d2, dyn_, strict_p)
    } else if al_truthy(&(xa_gtrec_neg_claim_p(xa_gtrec_f_fields(xa_gtrec_flat((if al_truthy(&(xa_gtrec_term_p(d1))) { d1 } else { d2 }), head(dyn_))), head(dyn_)))) {
        cons(xa_gtyp_mk_or_in(vec![d1, d2], head(dyn_)), dyn_)
    } else if ((d1 == "map") || (d2 == "map")) {
        cons("map", dyn_)
    } else if ((pairp(d1) && ((head(d1) == "g") || (head(d1) == "m")) && (nth(1, d1) == "map")) ||
        (pairp(d2) && ((head(d2) == "g") || (head(d2) == "m")) && (nth(1, d2) == "map"))) {
        cons("map", dyn_)
    } else if (al_truthy(&(xa_gtyp_or_p(d1))) || al_truthy(&(xa_gtyp_or_p(d2)))) {
        cons(xa_gtyp_mk_or_in(vec![d1, d2], head(dyn_)), dyn_)
    } else {
        cons(None, dyn_)
    }
}

/// Record operation a (builtin-resolved) call name denotes, or nil.
pub fn xa_gtrec_op_name(hn: Val) -> Val {
    if al_truthy(&(xa_str_in(hn, "get", "map-get"))) {
        "get"
    } else if al_truthy(&(xa_str_in(hn, "get-or", "map-get-or"))) {
        "get-or"
    } else if al_truthy(&(xa_str_in(hn, "has", "map-has"))) {
        "has"
    } else if al_truthy(&(xa_str_in(hn, "put", "map-put"))) {
        "put"
    } else if al_truthy(&(xa_str_in(hn, "del", "map-del"))) {
        "del"
    } else if al_truthy(&(xa_str_in(hn, "len", "map-len"))) {
        "len"
    } else if (hn == "map-keys") {
        "keys"
    } else if (hn == "map-merge") {
        "merge"
    } else {
        None
    }
}

/// Arity each record operation takes.
pub fn xa_gtrec_op_arity(op: Val) -> Val {
    if al_truthy(&(xa_str_in(op, "get", "has", "del", "merge"))) {
        2
    } else if al_truthy(&(xa_str_in(op, "get-or", "put"))) {
        3
    } else {
        1
    }
}

/// Keyword name a key's type pins (`"sym::host"` -> `":host"`), else nil.
pub fn xa_gtrec_key_lit(kt: Val, subst: Val) -> Val {
    let d = xa_gtyp_deref(kt, subst);
    if (al_truthy(&(xa_sym_lit_p(d))) &&
        (xa_sym_lit_name(d).len() > 1) &&
        (al_at(xa_sym_lit_name(d), 0) == 58)) {
        xa_sym_lit_name(d)
    } else {
        None
    }
}

/// True for an empty map literal `(make-map)` / `(map)` (unshadowed spelling), the start of a literal chain.
pub fn xa_gtrec_empty_map_expr_p(e: Val) -> Val {
    if pairp(e) {
        if tail(e).is_none() {
            if symbolp(head(e)) {
                xa_str_in(xa_bi_name(head(e).to_string()), "make-map", "map")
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

/// True when a call is a record operation site: a record operation of the right arity whose map argument is a
/// record, or the first `put` of a keyword-key literal chain. `user-p` marks a user definition of the name.
pub fn xa_gtrec_op_site_p(hn: Val, argc: Val, args_orig: Val, arg_vals: Val, user_p: Val, subst: Val) -> Val {
    let op = xa_gtrec_op_name(xa_bi_name(hn));
    if (!op.is_none()) {
        if user_p.is_none() {
            if (argc == xa_gtrec_op_arity(op)) {
                al_or(
                    xa_gtrec_term_p(xa_gtyp_deref(head(arg_vals), subst)),
                    || al_or(
                        (if (op == "merge") { xa_gtrec_term_p(xa_gtyp_deref(nth(1, arg_vals), subst)) } else { None }),
                        || if (op == "put") {
                            if pairp(args_orig) {
                                if al_truthy(&(xa_gtrec_empty_map_expr_p(head(args_orig)))) {
                                    (!((xa_gtrec_key_lit(nth(1, arg_vals), subst)).is_none()))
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

/// Raises a record diagnostic inside function `fn`.
pub fn xa_gtrec_err(state: Val, msg: Val) -> Val {
    panic!("{}", concat("Type error in ", concat(state[0], concat(": ", msg))));
}

/// `record has no key :k (declared keys: ...)`.
pub fn xa_gtrec_no_key(state: Val, k: Val, fields: Val) -> Val {
    xa_gtrec_err(state, concat("record has no key ", concat(k, concat(" (declared keys: ", concat(xa_rec_join_keys(xa_air_wproof_term_idxs(fields, None), ""), ")")))))
}

/// Value type of a field read: the field type, nullable when the key is optional.
pub fn xa_gtrec_read_type(f: Val) -> Val {
    if al_truthy(&(nth(1, f))) {
        nth(2, f)
    } else {
        xa_gtyp_mk_opt(nth(2, f))
    }
}

/// Join of every field's read type plus `acc` (`'none` when nothing joined yet); returns `(type . dyn)`.
pub fn xa_gtrec_join_all(fields: Val, acc: Val, dyn_: Val, strict_p: Val) -> Val {
    if fields.is_none() {
        cons((if al_eq(acc, sym("none")) { "nil" } else { acc }), dyn_)
    } else if al_eq(acc, sym("none")) {
        xa_gtrec_join_all(tail(fields), nth(2, head(fields)), dyn_, strict_p)
    } else {
        let jr = xa_gtyp_join2_strict(acc, nth(2, head(fields)), dyn_, strict_p);
        xa_gtrec_join_all(tail(fields), head(jr), tail(jr), strict_p)
    }
}

/// Keyword names of a closed union of keyword singletons (`(or ':a ':b)`), else nil.
pub fn xa_gtrec_key_union(kt: Val, subst: Val) -> Val {
    let d = xa_gtyp_deref(kt, subst);
    let ms = xa_sym_members_gen(d);
    if (al_truthy(&(xa_gtyp_or_p(d))) && pairp(ms)) {
        xa_gtrec_lit_names(ms, None)
    } else {
        None
    }
}

/// Names of singleton members.
pub fn xa_gtrec_lit_names(ms: Val, acc: Val) -> Val {
    if ms.is_none() {
        reverse(acc)
    } else {
        xa_gtrec_lit_names(tail(ms), cons(xa_sym_lit_name(head(ms)), acc))
    }
}

/// `get` over a union of keys: the join of the named fields' read types; an undeclared member is an error on a
/// rigid record and contributes `nil` on a literal one.
pub fn xa_gtrec_get_union(ks: Val, fv: Val, acc: Val, state: Val, dyn_: Val) -> Val {
    if ks.is_none() {
        cons((if al_eq(acc, sym("none")) { "nil" } else { acc }), dyn_)
    } else {
        let f = xa_air_opt_bw_head_group(xa_gtrec_f_fields(fv), head(ks));
        let tp = (if (!f.is_none()) { xa_gtrec_read_type(f) } else { (if al_truthy(&(xa_gtrec_f_rigid_p(fv))) { xa_gtrec_no_key(state, head(ks), xa_gtrec_f_fields(fv)) } else { "nil" }) });
        let jr = if al_eq(acc, sym("none")) {
            cons(tp, dyn_)
        } else {
            xa_gtyp_join2_strict(acc, tp, dyn_, true)
        };
        xa_gtrec_get_union(tail(ks), fv, head(jr), state, tail(jr))
    }
}

/// Types `(get r k)` (Section 4.4).
pub fn xa_gtrec_op_get(fv: Val, kt: Val, state: Val, dyn_: Val) -> Val {
    let k = xa_gtrec_key_lit(kt, head(dyn_));
    let ks = (if k.is_none() { xa_gtrec_key_union(kt, head(dyn_)) } else { None });
    let fs = xa_gtrec_f_fields(fv);
    if (!k.is_none()) {
        let f = xa_air_opt_bw_head_group(fs, k);
        if (!f.is_none()) {
            cons(xa_gtrec_read_type(f), dyn_)
        } else if al_truthy(&(xa_gtrec_f_rigid_p(fv))) {
            xa_gtrec_no_key(state, k, fs)
        } else {
            cons("nil", dyn_)
        }
    } else if (!ks.is_none()) {
        xa_gtrec_get_union(ks, fv, sym("none"), state, dyn_)
    } else if (al_truthy(&(xa_gtrec_f_open(fv))) && al_truthy(&(state[10]))) {
        xa_gtrec_err(state, "dynamic-key read of an open record is any, rejected under --strict-types")
    } else if al_truthy(&(xa_gtrec_f_open(fv))) {
        cons(None, dyn_)
    } else {
        let jr = xa_gtrec_join_all(fs, sym("none"), dyn_, state[10]);
        cons(xa_gtyp_mk_opt(head(jr)), tail(jr))
    }
}

/// Checks that a value of type `vt` fits field type `ft`, returning the updated dyn or nil. `put` and `get-or` carry
/// no runtime guard, so an unchecked value never fits a record-typed field, and an unknown one never fits a type
/// making an effect claim, a named row or a record inside a container (`xa-gtyp-eff-cast-bad-p`).
pub fn xa_gtrec_fits(vt: Val, ft: Val, dyn_: Val) -> Val {
    let d = xa_gtyp_deref(vt, head(dyn_));
    if (d == "__err__") {
        dyn_
    } else if (al_truthy(&(xa_gtrec_top_rec_p(ft, head(dyn_)))) &&
        al_truthy(&(xa_gtrec_uncheck_actual_p(vt, head(dyn_))))) {
        None
    } else if d.is_none() {
        if al_truthy(&(xa_gtyp_eff_cast_bad_p(ft, head(dyn_)))) {
            None
        } else {
            dyn_
        }
    } else {
        let ur = xa_gtyp_compat_one(vt, ft, dyn_);
        if al_truthy(&(head(ur))) {
            tail(ur)
        } else {
            None
        }
    }
}

/// Types `(get-or r k d)` (Section 4.4): presence-based, the default must fit the field's type on a declared record;
/// on an inferred literal record (pre-Wave-T15 map code such as a `'not-found` sentinel) the two types join.
pub fn xa_gtrec_op_get_or(fv: Val, kt: Val, dt: Val, state: Val, dyn_: Val) -> Val {
    let k = xa_gtrec_key_lit(kt, head(dyn_));
    let fs = xa_gtrec_f_fields(fv);
    let dd = xa_gtyp_deref(dt, head(dyn_));
    let sp = state[10];
    if (k.is_none() && al_truthy(&(xa_gtrec_f_open(fv))) && al_truthy(&(sp))) {
        xa_gtrec_err(state, "dynamic-key read of an open record is any, rejected under --strict-types")
    } else if k.is_none() {
        if al_truthy(&(xa_gtrec_f_open(fv))) {
            cons(None, dyn_)
        } else {
            xa_gtrec_join_all(fs, dt, dyn_, sp)
        }
    } else if (xa_air_opt_bw_head_group(fs, k)).is_none() {
        if al_truthy(&(xa_gtrec_f_rigid_p(fv))) {
            xa_gtrec_no_key(state, k, fs)
        } else {
            cons(dt, dyn_)
        }
    } else {
        let f = xa_air_opt_bw_head_group(fs, k);
        let ft = nth(2, f);
        let fit = (if (dd == "nil") { dyn_ } else { xa_gtrec_fits(dt, ft, dyn_) });
        if ((nth(1, f)).is_none() && al_truthy(&(xa_gtyp_ja_wash_p(dt, ft, head(dyn_))))) {
            xa_gtyp_join2_strict(xa_gtrec_read_type(f), dt, dyn_, sp)
        } else if (fit.is_none() &&
            xa_gtrec_f_rigid_p(fv).is_none() &&
            (xa_gtyp_eff_cast_bad_p(ft, head(dyn_))).is_none()) {
            xa_gtyp_join2_strict(xa_gtrec_read_type(f), dt, dyn_, sp)
        } else if fit.is_none() {
            xa_gtrec_err(state, concat("default for record key ", concat(k, concat(" expects ", concat(xa_gtyp_fmt_eval(ft, head(dyn_), None), concat(", got ", xa_gtyp_fmt_eval(dt, head(dyn_), None)))))))
        } else if ((dd == "nil") && (nth(1, f)).is_none()) {
            cons(xa_gtyp_mk_opt(ft), fit)
        } else {
            cons(ft, fit)
        }
    }
}

/// `record key :k expects T, got V`.
pub fn xa_gtrec_bad_val(state: Val, k: Val, ft: Val, vt: Val, subst: Val) -> Val {
    xa_gtrec_err(state, concat("record key ", concat(k, concat(" expects ", concat(xa_gtyp_fmt_eval(ft, subst, None), concat(", got ", xa_gtyp_fmt_eval(vt, subst, None)))))))
}

/// Checks `put` of value type `vt` into every named key of a rigid record (a literal or a union key).
pub fn xa_gtrec_put_rigid_keys(ks: Val, fv: Val, vt: Val, state: Val, dyn_: Val) -> Val {
    if ks.is_none() {
        dyn_
    } else {
        let f = xa_air_opt_bw_head_group(xa_gtrec_f_fields(fv), head(ks));
        if f.is_none() {
            xa_gtrec_no_key(state, head(ks), xa_gtrec_f_fields(fv))
        } else {
            let d1 = xa_gtrec_fits(vt, nth(2, f), dyn_);
            if d1.is_none() {
                xa_gtrec_bad_val(state, head(ks), nth(2, f), vt, head(dyn_))
            } else {
                xa_gtrec_put_rigid_keys(tail(ks), fv, vt, state, d1)
            }
        }
    }
}

/// Map type a literal record widens to once a non-literal key is written: `(map (K join sym) (V join fields))`.
pub fn xa_gtrec_widen_map(fs: Val, kt: Val, vt: Val, dyn_: Val, strict_p: Val) -> Val {
    if al_truthy(&(xa_gtrec_neg_claim_p(fs, head(dyn_)))) {
        panic!("{}", "Type error: a record whose fields make a negative effect claim cannot widen to a map");
    } else {
        let jk = xa_gtyp_join2_strict(kt, "sym", dyn_, strict_p);
        let jv = if al_eq(vt, sym("none")) {
            xa_gtrec_join_all(fs, sym("none"), tail(jk), strict_p)
        } else {
            xa_gtrec_join_all(fs, vt, tail(jk), strict_p)
        };
        cons(vec!["g", "map", vec![head(jk), head(jv)]], tail(jv))
    }
}

/// Types `(put r k v)` (Section 4.4): rigid records keep their type and check the value; literal records grow or
/// replace the field; a non-literal key widens a literal record to a map.
pub fn xa_gtrec_op_put(t0: Val, fv: Val, kt: Val, vt: Val, state: Val, dyn_: Val) -> Val {
    let k = xa_gtrec_key_lit(kt, head(dyn_));
    let ks = (if k.is_none() { xa_gtrec_key_union(kt, head(dyn_)) } else { vec![k] });
    let pv = xa_gtyp_primary_type(vt, head(dyn_));
    if al_truthy(&(xa_gtrec_f_rigid_p(fv))) {
        if ks.is_none() {
            xa_gtrec_err(state, concat("put on a record needs a declared key, got ", xa_gtyp_fmt_eval(kt, head(dyn_), None)))
        } else {
            cons(xa_gtyp_resolve_eval(t0, head(dyn_), None), xa_gtrec_put_rigid_keys(ks, fv, pv, state, dyn_))
        }
    } else if (!k.is_none()) {
        cons(
            xa_gtrec_mk(xa_gtrec_field_put(xa_gtrec_f_fields(fv), k, true, pv, None), nth(1, fv), nth(2, fv), nth(3, fv)),
            dyn_
        )
    } else {
        xa_gtrec_widen_map(xa_gtrec_f_fields(fv), kt, pv, dyn_, state[10])
    }
}

/// Types `(del r k)` (Section 4.4): a rigid record may drop only an optional declared key; a literal record removes
/// the field functionally.
pub fn xa_gtrec_op_del(t0: Val, fv: Val, kt: Val, state: Val, dyn_: Val) -> Val {
    let k = xa_gtrec_key_lit(kt, head(dyn_));
    let fs = xa_gtrec_f_fields(fv);
    let f = (if k.is_none() { None } else { xa_air_opt_bw_head_group(fs, k) });
    if (k.is_none() && al_truthy(&(xa_gtrec_f_rigid_p(fv)))) {
        xa_gtrec_err(state, concat("del on a record needs a declared key, got ", xa_gtyp_fmt_eval(kt, head(dyn_), None)))
    } else if k.is_none() {
        xa_gtrec_widen_map(fs, kt, sym("none"), dyn_, state[10])
    } else if (f.is_none() && al_truthy(&(xa_gtrec_f_rigid_p(fv)))) {
        xa_gtrec_no_key(state, k, fs)
    } else if f.is_none() {
        cons(t0, dyn_)
    } else if (al_truthy(&(xa_gtrec_f_rigid_p(fv))) && al_eq(nth(1, f), sym("has"))) {
        cons(
            xa_gtrec_mk(xa_gtrec_field_put(fs, k, None, nth(2, f), None), nth(1, fv), nth(2, fv), nth(3, fv)),
            dyn_
        )
    } else if al_truthy(&(xa_gtrec_f_rigid_p(fv))) {
        if al_truthy(&(nth(1, f))) {
            xa_gtrec_err(state, concat("cannot delete required record key ", k))
        } else {
            cons(xa_gtyp_resolve_eval(t0, head(dyn_), None), dyn_)
        }
    } else {
        cons(xa_gtrec_mk(xa_gtrec_field_del(fs, k, None), nth(1, fv), nth(2, fv), nth(3, fv)), dyn_)
    }
}

/// Singleton key types of a field list.
pub fn xa_gtrec_key_types(fields: Val, acc: Val) -> Val {
    if fields.is_none() {
        reverse(acc)
    } else {
        xa_gtrec_key_types(tail(fields), cons(xa_sym_mk(head(head(fields))), acc))
    }
}

/// Types `(map-keys r)`: a closed record lists the closed union of its keys (marked inferred for a literal record,
/// so the Wave-T12 open-dispatch rule applies under a catch-all); an open record lists `any`.
pub fn xa_gtrec_op_keys(fv: Val, dyn_: Val) -> Val {
    if al_truthy(&(xa_gtrec_f_open(fv))) {
        cons(vec!["g", "list", vec![None]], dyn_)
    } else if xa_gtrec_f_fields(fv).is_none() {
        cons("nil", dyn_)
    } else {
        cons(
            vec![
                "g",
                "list",
                vec![
                    xa_gtyp_mk_or_k(
                        xa_gtrec_key_types(xa_gtrec_f_fields(fv), None),
                        (if al_truthy(&(xa_gtrec_f_rigid_p(fv))) { None } else { sym("inf") })
                    )
                ]
            ],
            dyn_
        )
    }
}

/// Merges two closed records' fields (Section 4.4): a key in one side keeps that side's field; in both with a
/// required right field takes the right field; with an optional right field joins both value types and is
/// required iff it is required in either input.
pub fn xa_gtrec_merge_closed(as_: Val, bs: Val, dyn_: Val, acc: Val) -> Val {
    if (as_.is_none() && bs.is_none()) {
        cons(reverse(acc), dyn_)
    } else if (bs.is_none() ||
        ((!as_.is_none()) && al_truthy(&(xa_rec_str_lt(head(head(as_)), head(head(bs))))))) {
        xa_gtrec_merge_closed(tail(as_), bs, dyn_, cons(head(as_), acc))
    } else if (as_.is_none() || al_truthy(&(xa_rec_str_lt(head(head(bs)), head(head(as_)))))) {
        xa_gtrec_merge_closed(as_, tail(bs), dyn_, cons(head(bs), acc))
    } else if al_truthy(&(nth(1, head(bs)))) {
        xa_gtrec_merge_closed(tail(as_), tail(bs), dyn_, cons(head(bs), acc))
    } else {
        let jr = xa_gtyp_join2_strict(nth(2, head(as_)), nth(2, head(bs)), dyn_, true);
        xa_gtrec_merge_closed(tail(as_), tail(bs), tail(jr), cons(vec![head(head(as_)), nth(1, head(as_)), head(jr)], acc))
    }
}

/// True when every optional key of `bs` is already declared in `as` (so merging closed `bs` onto open `as`
/// cannot expose an untyped extra key from `as` under an optional field of `bs`).
pub fn xa_gtrec_opt_in_fields_p(bs: Val, as_: Val) -> Val {
    if bs.is_none() {
        true
    } else if (al_truthy(&(nth(1, head(bs)))) ||
        (!((xa_air_opt_bw_head_group(as_, head(head(bs)))).is_none()))) {
        xa_gtrec_opt_in_fields_p(tail(bs), as_)
    } else {
        None
    }
}

/// Types `(map-merge r1 r2)`: two closed records merge per key; an open left record merged with a closed right
/// record (whose optional keys are all declared on the left) stays an open record; otherwise delegates to
/// `xa-gtrec-merge-widen`.
pub fn xa_gtrec_op_merge(t1: Val, t2: Val, state: Val, dyn_: Val) -> Val {
    let d1 = xa_gtyp_deref(t1, head(dyn_));
    let d2 = xa_gtyp_deref(t2, head(dyn_));
    if (al_truthy(&(xa_gtrec_term_p(d1))) && al_truthy(&(xa_gtrec_term_p(d2)))) {
        let f1 = xa_gtrec_flat(d1, head(dyn_));
        let f2 = xa_gtrec_flat(d2, head(dyn_));
        let o1 = xa_gtrec_f_open(f1);
        let o2 = xa_gtrec_f_open(f2);
        if (o1.is_none() && o2.is_none()) {
            let mr = xa_gtrec_merge_closed(xa_gtrec_f_fields(f1), xa_gtrec_f_fields(f2), dyn_, None);
            cons(
                xa_gtrec_mk(head(mr), None, None, if (al_truthy(&(xa_gtrec_f_rigid_p(f1))) && al_truthy(&(xa_gtrec_f_rigid_p(f2)))) {
                    xa_gtrec_rigid()
                } else {
                    xa_gtrec_lit()
                }),
                tail(mr)
            )
        } else if (o2.is_none() &&
            al_truthy(&(xa_gtrec_opt_in_fields_p(xa_gtrec_f_fields(f2), xa_gtrec_f_fields(f1))))) {
            let mr = xa_gtrec_merge_closed(xa_gtrec_f_fields(f1), xa_gtrec_f_fields(f2), dyn_, None);
            cons(xa_gtrec_mk(head(mr), true, None, xa_gtrec_rigid()), tail(mr))
        } else {
            xa_gtrec_merge_widen(d1, d2, state, dyn_)
        }
    } else {
        xa_gtrec_merge_widen(d1, d2, state, dyn_)
    }
}

/// `map-merge` fallback when operands are not a closed-record merge: merges a closed record with a typed/inferred
/// map cleanly, preserves negative-claim checks, and forbids widening records to untyped `map` under `--strict-types`.
pub fn xa_gtrec_merge_widen(d1: Val, d2: Val, state: Val, dyn_: Val) -> Val {
    let strict_p = state[10];
    if ((al_truthy(&(xa_gtrec_term_p(d1))) &&
            al_truthy(&(xa_gtrec_neg_claim_p(xa_gtrec_f_fields(xa_gtrec_flat(d1, head(dyn_))), head(dyn_))))) ||
        (al_truthy(&(xa_gtrec_term_p(d2))) &&
            al_truthy(&(xa_gtrec_neg_claim_p(xa_gtrec_f_fields(xa_gtrec_flat(d2, head(dyn_))), head(dyn_)))))) {
        panic!("{}", "Type error: a record whose fields make a negative effect claim cannot widen to a map");
    } else if (al_truthy(&(xa_gtrec_term_p(d1))) &&
        pairp(d2) &&
        al_truthy(&(xa_str_in(head(d2), "g", "m"))) &&
        (nth(1, d2) == "map") &&
        (xa_list_len(nth(2, d2)) == 2)) {
        let rm = xa_gtyp_rec_merge_map(d1, d2, dyn_, strict_p);
        if (!rm.is_none()) {
            rm
        } else if al_truthy(&(strict_p)) {
            panic!("{}", concat("Type error in ", concat(state[0], ": map-merge cannot widen open record to untyped map under --strict-types")));
        } else {
            cons("map", dyn_)
        }
    } else if (al_truthy(&(xa_gtrec_term_p(d2))) &&
        pairp(d1) &&
        al_truthy(&(xa_str_in(head(d1), "g", "m"))) &&
        (nth(1, d1) == "map") &&
        (xa_list_len(nth(2, d1)) == 2)) {
        let rm = xa_gtyp_rec_merge_map(d2, d1, dyn_, strict_p);
        if (!rm.is_none()) {
            rm
        } else if al_truthy(&(strict_p)) {
            panic!("{}", concat("Type error in ", concat(state[0], ": map-merge cannot widen open record to untyped map under --strict-types")));
        } else {
            cons("map", dyn_)
        }
    } else if al_truthy(&(strict_p)) {
        panic!("{}", concat("Type error in ", concat(state[0], ": map-merge cannot widen open record to untyped map under --strict-types")));
    } else {
        cons("map", dyn_)
    }
}

/// Type a unification variable binds to for actual `t1`: a closed literal record (inferred from `(map ':k v ...)`)
/// widens to `(map sym V)` like the map literal it replaces, so generic code over keyword maps (`(pick (map ':a 1)
/// (map ':b 2))`, a fold accumulator) keeps typing as before Wave-T15; declared records and negative claims stay.
pub fn xa_gtrec_bind_widen(t1: Val, subst: Val) -> Val {
    if xa_gtrec_term_p(t1).is_none() {
        t1
    } else {
        let fv = xa_gtrec_flat(t1, subst);
        if (al_truthy(&(xa_gtrec_f_rigid_p(fv))) ||
            al_truthy(&(xa_gtrec_f_open(fv))) ||
            al_truthy(&(xa_gtrec_neg_claim_p(xa_gtrec_f_fields(fv), subst)))) {
            t1
        } else {
            let ct = xa_gtrec_common_type(xa_gtrec_f_fields(fv), subst, sym("none"));
            vec!["g", "map", vec!["sym", (if al_eq(ct, sym("none")) { None } else { ct })]]
        }
    }
}

/// Types a record operation site (`xa-gtrec-op-site-p`); returns `(type . dyn)`. The first `put` of a literal
/// chain `(map ':k v ...)` starts a closed literal record.
pub fn xa_gtrec_op(hn: Val, args_orig: Val, arg_vals: Val, state: Val, dyn_: Val) -> Val {
    let op = xa_gtrec_op_name(xa_bi_name(hn));
    let t0 = xa_gtyp_deref(head(arg_vals), head(dyn_));
    if (op == "merge") {
        xa_gtrec_op_merge(nth(0, arg_vals), nth(1, arg_vals), state, dyn_)
    } else if ((op == "put") && xa_gtrec_term_p(t0).is_none()) {
        cons(
            xa_gtrec_mk(vec![
                vec![
                    xa_gtrec_key_lit(nth(1, arg_vals), head(dyn_)),
                    true,
                    xa_gtyp_primary_type(nth(2, arg_vals), head(dyn_))
                ]
            ], None, None, xa_gtrec_lit()),
            dyn_
        )
    } else {
        let fv = xa_gtrec_flat(t0, head(dyn_));
        if (op == "get") {
            xa_gtrec_op_get(fv, nth(1, arg_vals), state, dyn_)
        } else if (op == "get-or") {
            xa_gtrec_op_get_or(fv, nth(1, arg_vals), nth(2, arg_vals), state, dyn_)
        } else if (op == "has") {
            cons("bool", dyn_)
        } else if (op == "put") {
            xa_gtrec_op_put(t0, fv, nth(1, arg_vals), nth(2, arg_vals), state, dyn_)
        } else if (op == "del") {
            xa_gtrec_op_del(t0, fv, nth(1, arg_vals), state, dyn_)
        } else if (op == "len") {
            cons("i64", dyn_)
        } else {
            xa_gtrec_op_keys(fv, dyn_)
        }
    }
}

/// `has` narrowing (Section 4.4.1): in the true branch of `(has r ':k)` on a local record `r`, an optional `:k`
/// becomes required (tagged `'has`, so `del` may still drop it). Returns the narrowed type, or nil when nothing narrows.
pub fn xa_gtrec_narrow_has(cur: Val, k: Val, subst: Val) -> Val {
    let d = xa_gtyp_deref(cur, subst);
    if xa_gtrec_term_p(d).is_none() {
        None
    } else {
        let fv = xa_gtrec_flat(d, subst);
        let f = xa_air_opt_bw_head_group(xa_gtrec_f_fields(fv), k);
        if (f.is_none() || al_truthy(&(nth(1, f)))) {
            None
        } else {
            xa_gtrec_mk(xa_gtrec_field_put(xa_gtrec_f_fields(fv), k, sym("has"), nth(2, f), None), nth(1, fv), nth(2, fv), nth(3, fv))
        }
    }
}

/// Formats the fields of a record for diagnostics (`(:host str) (:timeout :opt i64)`).
pub fn xa_gtrec_fmt_fields(fields: Val, subst: Val, acc: Val) -> Val {
    if fields.is_none() {
        acc
    } else {
        let f = head(fields);
        let s = concat("(", concat(head(f), concat((if al_truthy(&(nth(1, f))) { " " } else { " :opt " }), concat(xa_gtyp_fmt_eval(nth(2, f), subst, None), ")"))));
        xa_gtrec_fmt_fields(tail(fields), subst, (if (acc == "") { s } else { concat(acc, concat(" ", s)) }))
    }
}

/// Surface spelling of a record term (`(record (:host str) (:port i64) &open)`).
pub fn xa_gtrec_fmt(t0: Val, subst: Val) -> Val {
    let fv = xa_gtrec_flat(t0, subst);
    let body = xa_gtrec_fmt_fields(xa_gtrec_f_fields(fv), subst, "");
    let tail_2 = (if (!xa_gtrec_f_row(fv).is_none()) { concat("&open ", xa_gtrec_row_name(xa_gtrec_f_row(fv))) } else { (if al_truthy(&(xa_gtrec_f_open(fv))) { "&open" } else { "" }) });
    concat("(record", concat((if (body == "") { "" } else { concat(" ", body) }), concat((if (tail_2 == "") { "" } else { concat(" ", tail_2) }), ")")))
}

/// First field type mismatch between paired actual/expected field types, as a `record key :k expects ...` message.
pub fn xa_gtrec_why_pairs(as_: Val, es: Val, subst: Val) -> Val {
    if (as_.is_none() || es.is_none()) {
        None
    } else if al_truthy(&(xa_rec_str_lt(head(head(as_)), head(head(es))))) {
        xa_gtrec_why_pairs(tail(as_), es, subst)
    } else if al_truthy(&(xa_rec_str_lt(head(head(es)), head(head(as_))))) {
        xa_gtrec_why_pairs(as_, tail(es), subst)
    } else if (head(xa_gtyp_unify_loop(vec![cons(nth(2, head(as_)), nth(2, head(es)))], subst))).is_none() {
        al_or(
            xa_gtrec_why(nth(2, head(as_)), nth(2, head(es)), subst),
            || concat("record key ", concat(head(head(es)), concat(" expects ", concat(xa_gtyp_fmt_eval(nth(2, head(es)), subst, None), concat(", got ", xa_gtyp_fmt_eval(nth(2, head(as_)), subst, None))))))
        )
    } else {
        xa_gtrec_why_pairs(tail(as_), tail(es), subst)
    }
}

/// First required expected field missing from the actual, or an optional one an open actual cannot rule out.
pub fn xa_gtrec_why_missing(missing: Val, a_open: Val) -> Val {
    if missing.is_none() {
        None
    } else if al_truthy(&(nth(1, head(missing)))) {
        concat("record is missing required key ", head(head(missing)))
    } else if al_truthy(&(a_open)) {
        concat("open record may hold key ", concat(head(head(missing)), " at another type"))
    } else {
        xa_gtrec_why_missing(tail(missing), a_open)
    }
}

/// First expected required key that is only optional in the actual.
pub fn xa_gtrec_why_optreq(as_: Val, es: Val) -> Val {
    if (as_.is_none() || es.is_none()) {
        None
    } else if al_truthy(&(xa_rec_str_lt(head(head(as_)), head(head(es))))) {
        xa_gtrec_why_optreq(tail(as_), es)
    } else if al_truthy(&(xa_rec_str_lt(head(head(es)), head(head(as_))))) {
        xa_gtrec_why_optreq(as_, tail(es))
    } else if (al_truthy(&(nth(1, head(es)))) && (nth(1, head(as_))).is_none()) {
        concat("optional record key ", concat(head(head(as_)), concat(" cannot satisfy required key ", head(head(es)))))
    } else {
        xa_gtrec_why_optreq(tail(as_), tail(es))
    }
}

/// Explanation of why actual record `fa` does not fit expected record `fe`, or nil.
pub fn xa_gtrec_why_rr(fa: Val, fe: Val, subst: Val) -> Val {
    let c = xa_gtrec_cmp(xa_gtrec_f_fields(fa), xa_gtrec_f_fields(fe), true, None, None, None);
    let a_open = xa_gtrec_f_open(fa);
    al_or(
        xa_gtrec_why_optreq(xa_gtrec_f_fields(fa), xa_gtrec_f_fields(fe)),
        || al_or(
            xa_gtrec_why_missing(nth(3, c), a_open),
            || al_or(
                if (xa_gtrec_f_open(fe).is_none() && pairp(nth(2, c))) {
                    concat("closed record does not accept key ", head(head(nth(2, c))))
                } else {
                    None
                },
                || al_or(
                    if (xa_gtrec_f_open(fe).is_none() && al_truthy(&(a_open))) {
                        concat("open record ", concat(xa_gtrec_fmt(xa_gtrec_of_flat(fa), subst), " does not fit a closed record"))
                    } else {
                        None
                    },
                    || al_or(
                        if (pairp(xa_gtrec_f_row(fe)) && (head(xa_gtrec_f_row(fe)) == "tp") && pairp(nth(2, c))) {
                            concat("row ", concat(xa_gtrec_row_name(xa_gtrec_f_row(fe)), concat(" is rigid and absorbs no key; got ", head(head(nth(2, c))))))
                        } else {
                            None
                        },
                        || al_or(
                            xa_gtrec_why_neg_extra(nth(2, c), subst),
                            || xa_gtrec_why_pairs(xa_gtrec_f_fields(fa), xa_gtrec_f_fields(fe), subst)
                        )
                    )
                )
            )
        )
    )
}

/// First extra actual field owing a negative effect claim, which an open expected record or row would forget.
pub fn xa_gtrec_why_neg_extra(extra: Val, subst: Val) -> Val {
    if extra.is_none() {
        None
    } else if al_truthy(&(xa_gtyp_eff_claim_neg_p(nth(2, head(extra)), subst))) {
        concat("record key ", concat(head(head(extra)), " carries a negative effect claim and cannot be forgotten by an open record or row"))
    } else {
        xa_gtrec_why_neg_extra(tail(extra), subst)
    }
}

/// Explanation of a record-related mismatch between an actual and an expected type (or nil when neither side is a
/// record): missing / extra / optional keys, wrong field types, and maps that prove no record key.
pub fn xa_gtrec_why(ta: Val, te: Val, subst: Val) -> Val {
    let a = xa_gtyp_deref(ta, subst);
    let e = xa_gtyp_deref(te, subst);
    if (pairp(e) && (head(e) == "?") && al_truthy(&(xa_gtrec_term_p(xa_gtyp_deref(nth(1, e), subst))))) {
        xa_gtrec_why(a, nth(1, e), subst)
    } else if (al_truthy(&(xa_gtrec_term_p(a))) && al_truthy(&(xa_gtrec_term_p(e)))) {
        xa_gtrec_why_rr(xa_gtrec_flat(a, subst), xa_gtrec_flat(e, subst), subst)
    } else if (al_truthy(&(xa_gtrec_term_p(e))) &&
        pairp(a) &&
        ((head(a) == "g") || (head(a) == "m")) &&
        (nth(1, a) == "map")) {
        concat(xa_gtyp_fmt_eval(a, subst, None), concat(" does not prove the keys of ", xa_gtrec_fmt(e, subst)))
    } else if (al_truthy(&(xa_gtrec_term_p(a))) &&
        al_truthy(&(xa_gtrec_neg_claim_p(xa_gtrec_f_fields(xa_gtrec_flat(a, subst)), subst)))) {
        concat("record ", concat(xa_gtrec_fmt(a, subst), " carries a negative effect claim and cannot widen to a map"))
    } else {
        None
    }
}

/// Raises the precise record mismatch message for an actual/expected pair when one applies (prefixed by the
/// checker's usual `Type error in <fn>:`), else returns nil so the caller raises its generic mismatch.
pub fn xa_gtrec_raise_why(state: Val, ta: Val, te: Val, subst: Val) -> Val {
    let w = xa_gtrec_why(ta, te, subst);
    if w.is_none() {
        None
    } else {
        xa_gtrec_err(state, w)
    }
}

/// Rebinds local `vnm` to its `has`-narrowed record type in `env` (unchanged when nothing narrows).
pub fn xa_gtrec_narrow_has_env(vnm: Val, k: Val, env: Val, dyn_: Val) -> Val {
    let hit = xa_avl_get(vnm, head(env));
    if hit.is_none() {
        env
    } else {
        let nt = xa_gtrec_narrow_has(tail(hit), k, head(dyn_));
        if nt.is_none() {
            env
        } else {
            xa_gtyp_env_put(vnm, nt, env)
        }
    }
}

/// True when `fs` does not statically rule out a tag-5 PTW packed-vector / strbuf container.
// local
fn xa_air_ptw_param_facts_ok_p(fs: Val) -> Val {
    if fs.is_none() {
        true
    } else {
        let f = head(fs);
        if ((f.to_string() == "fix") || (f.to_string() == "non-ptr")) {
            None
        } else if (pairp(f) && (head(f).to_string() == "tag") && pairp(tail(f)) && (!(nth(1, f) == 5))) {
            None
        } else if (pairp(f) && (head(f).to_string() == "kind") && pairp(tail(f))) {
            let k = (nth(1, f)).to_string();
            if ((k == "f64-vec") ||
                (k == "f32-vec") ||
                (k == "i64-vec") ||
                (k == "i32-vec") ||
                (k == "u8-vec") ||
                (k == "strbuf")) {
                xa_air_ptw_param_facts_ok_p(tail(fs))
            } else {
                None
            }
        } else {
            xa_air_ptw_param_facts_ok_p(tail(fs))
        }
    }
}

/// True when fact list `fs` carries an explicit packed-vector `(kind ...)` fact.
// local
fn xa_air_ptw_param_has_pvec_kind_p(fs: Val) -> Val {
    if fs.is_none() {
        None
    } else if (pairp(head(fs)) && (head(head(fs)).to_string() == "kind") && pairp(tail(head(fs)))) {
        let k = (nth(1, head(fs))).to_string();
        (
            (k == "f64-vec") ||
            (
                (k == "f32-vec") ||
                ((k == "i64-vec") || ((k == "i32-vec") || ((k == "u8-vec") || (k == "strbuf"))))
            )
        )
    } else {
        xa_air_ptw_param_has_pvec_kind_p(tail(fs))
    }
}

/// Partition eligible `val` params into `(kind-annotated-rev . unannotated-rev)` in parameter order.
// local
fn xa_air_ptw_pick_part(params: Val, idx: i64, kacc: Val, uacc: Val) -> Val {
    if params.is_none() {
        cons(reverse(kacc), reverse(uacc))
    } else {
        let p = head(params);
        let fs = xa_air_v_param_facts(p);
        let ok = if (xa_air_v_param_type(p).to_string() == "val") {
            xa_air_ptw_param_facts_ok_p(fs)
        } else {
            None
        };
        if (!al_truthy(&(ok))) {
            xa_air_ptw_pick_part(tail(params), al_wrap((idx + 1)), kacc, uacc)
        } else {
            let ent = cons(idx, xa_air_v_param_name(p));
            if al_truthy(&(xa_air_ptw_param_has_pvec_kind_p(fs))) {
                xa_air_ptw_pick_part(tail(params), al_wrap((idx + 1)), cons(ent, kacc), uacc)
            } else {
                xa_air_ptw_pick_part(tail(params), al_wrap((idx + 1)), kacc, cons(ent, uacc))
            }
        }
    }
}

/// Merge two ascending-by-index param lists `a` and `b` in ascending parameter-index order.
// local
fn xa_air_ptw_pick_merge(a: Val, b: Val, acc: Val) -> Val {
    if a.is_none() {
        xa_rev_prepend(acc, b)
    } else if b.is_none() {
        xa_rev_prepend(acc, a)
    } else if (head(head(a)) < head(head(b))) {
        xa_air_ptw_pick_merge(tail(a), b, cons(head(a), acc))
    } else {
        xa_air_ptw_pick_merge(a, tail(b), cons(head(b), acc))
    }
}

/// Multi-param PTW param picker: prioritizes explicit packed-vector `(kind ...)` params over unannotated `val` params
/// (such as `bool`) before applying `limit`, keeping the selected list in ascending parameter-index order.
pub fn xa_air_ptw_pick_params(params: Val, idx: Val, limit: Val, acc: Val) -> Val {
    let _ = acc;
    let pr = xa_air_ptw_pick_part(params, idx, None, None);
    let ks = xa_air_ptw_take_n(head(pr), limit, None);
    let rem = al_wrap((limit - xa_list_len(ks)));
    let us = (if (rem > 0) { xa_air_ptw_take_n(tail(pr), rem, None) } else { None });
    xa_air_ptw_pick_merge(ks, us, None)
}

/// Extract kind symbol and object-provenance root from a PTW state entry `(kind . root)` (or nil).
pub fn xa_air_ptw_vk(v: Val) -> Val {
    if pairp(v) {
        head(v)
    } else {
        v
    }
}

pub fn xa_air_ptw_vroot(v: Val) -> Val {
    if pairp(v) {
        tail(v)
    } else {
        None
    }
}

/// Lattice meet of two PTW entries `(kind . root)`: keeps kind when equal, and keeps root only when equal & non-nil.
pub fn xa_air_ptw_meet_val(v1: Val, v2: Val) -> Val {
    let k1 = xa_air_ptw_vk(v1);
    let k2 = xa_air_ptw_vk(v2);
    if (k1.is_none() || (!(al_eq(k1, k2)))) {
        None
    } else {
        let r1 = xa_air_ptw_vroot(v1);
        let r2 = xa_air_ptw_vroot(v2);
        cons(k1, (if ((!r1.is_none()) && (r1 == r2)) { r1 } else { None }))
    }
}

/// Resolve the required PTW kind symbol for param index `pidx` from either a single kind symbol or a `pidx -> kind` map.
pub fn xa_air_ptw_param_kind(sk: Val, pidx: Val) -> Val {
    if sk.is_none() {
        None
    } else if (symbolp(sk) && al_truthy(&(xa_air_ptw_kind_ok_p(sk)))) {
        sk
    } else if mapp(sk) {
        sk.get(pidx)
    } else {
        None
    }
}

/// Seed entry PTW state `pnm -> (kind . pnm)` for each `(pidx . pnm)` in `plist` using per-param kind `sk`.
pub fn xa_air_ptw_seed_est(plist: Val, sk: Val, acc: Val) -> Val {
    if plist.is_none() {
        acc
    } else {
        let p = head(plist);
        let pk = xa_air_ptw_param_kind(sk, head(p));
        xa_air_ptw_seed_est(tail(plist), sk, (if pk.is_none() { acc } else { map_put(acc, tail(p), cons(pk, tail(p))) }))
    }
}

// local
fn xa_air_ptw_local_xfer(insts: Val, i: Val, n: Val, st: Val) -> Val {
    if (i >= n) {
        st
    } else {
        let ins = xa_air_v_inst_at(insts, i);
        let op = xa_air_pwf_op(ins);
        let args = xa_air_inst_args(ins);
        let dst = xa_air_pwf_dst(ins);
        if ((op == "l.copy") || (op == "h.refine")) {
            let v = (if pairp(args) { xa_air_pwf_var(head(args)) } else { None });
            let vk = (if v.is_none() { None } else { st.get(v) });
            let st1 = (if dst.is_none() { st } else { (if vk.is_none() { xa_air_pwf_kill(st, dst) } else { map_put(st, dst, vk) }) });
            xa_air_ptw_local_xfer(insts, al_wrap((i + 1)), n, st1)
        } else if ((op == "l.select") && (xa_list_len(args) == 3) && (!dst.is_none())) {
            let va = xa_air_pwf_var(nth(1, args));
            let vb = xa_air_pwf_var(nth(2, args));
            let mv = if (va.is_none() || vb.is_none()) {
                None
            } else {
                xa_air_ptw_meet_val(st.get(va), st.get(vb))
            };
            let st1 = (if mv.is_none() { xa_air_pwf_kill(st, dst) } else { map_put(st, dst, mv) });
            xa_air_ptw_local_xfer(insts, al_wrap((i + 1)), n, st1)
        } else if ((op == "call.rt") && al_truthy(&(xa_air_ptw_fbip_rt_p(xa_air_v_callee_name(args))))) {
            let fk = xa_air_pwf_rt_kind(xa_air_v_callee_name(args));
            let v = (if (pairp(args) && pairp(tail(args))) { xa_air_pwf_var(nth(1, args)) } else { None });
            let ve = (if v.is_none() { None } else { st.get(v) });
            let st1 = if ((!v.is_none()) && al_eq(xa_air_ptw_vk(ve), fk) && (!dst.is_none())) {
                map_put(st, dst, ve)
            } else {
                xa_air_ptw_kill_dsts(xa_air_inst_dsts(ins), st)
            };
            xa_air_ptw_local_xfer(insts, al_wrap((i + 1)), n, st1)
        } else {
            xa_air_ptw_local_xfer(insts, al_wrap((i + 1)), n, xa_air_ptw_kill_dsts(xa_air_inst_dsts(ins), st))
        }
    }
}

// local
fn xa_air_ptw_local_pass(rpo: Val, blocks: Val, preds: Val, deadf: Val, exits: Val, entry_st: Val, strict_p: Val) -> Val {
    if rpo.is_none() {
        exits
    } else {
        let b = head(rpo);
        if deadf.contains_key(b) {
            xa_air_ptw_local_pass(tail(rpo), blocks, preds, deadf, exits, entry_st, strict_p)
        } else {
            let blk = al_vec_ref(blocks, b);
            let es = preds.get(b);
            let bps = xa_air_blk_params(blk);
            let st0 = (if ((b == 0) && es.is_none()) { entry_st } else { (if (b == 0) { tail(xa_air_ptw_join_edges(es, exits, bps, entry_st, HashMap::new(), None, strict_p, deadf)) } else { {
                let jr = xa_air_ptw_join_edges(es, exits, bps, HashMap::new(), HashMap::new(), true, strict_p, deadf);
                xa_air_r2m_merge_map(map_keys(tail(jr)), tail(jr), xa_air_ptw_kill_params(bps, head(jr)))
            } }) });
            let insts = xa_air_blk_insts(blk);
            let st1 = xa_air_ptw_local_xfer(insts, 0, xa_air_v_ninsts(insts), st0);
            xa_air_ptw_local_pass(tail(rpo), blocks, preds, deadf, map_put(exits, b, st1), entry_st, strict_p)
        }
    }
}

// local
fn xa_air_ptw_local_fp(rpo: Val, blocks: Val, preds: Val, deadf: Val, est: Val, exits: Val, prev: Val, rounds: Val) -> Val {
    if (rounds <= 0) {
        None
    } else {
        let nex = xa_air_ptw_local_pass(rpo, blocks, preds, deadf, exits, est, (!prev.is_none()));
        if ((!prev.is_none()) && (nex == prev)) {
            nex
        } else {
            xa_air_ptw_local_fp(rpo, blocks, preds, deadf, est, nex, nex, al_wrap((rounds - 1)))
        }
    }
}

pub fn xa_air_ptw_local_sites_ok_p(rpo: Val, blocks: Val, preds: Val, deadf: Val, sites: Val, plist: Val, sk: Val) -> Val {
    let est = xa_air_ptw_seed_est(plist, sk, HashMap::new());
    let ex = xa_air_ptw_local_fp(rpo, blocks, preds, deadf, est, HashMap::new(), None, 8);
    (if (!ex.is_none()) { xa_air_ptw_sites_ok_p(sites, ex) } else { None })
}

/// Append pairwise pointer-disjointness checks `v-vb != ptw_vb[_j]` for all `0 <= j < k`; returns `(final-cond . rev-insts)`.
// local
fn xa_air_ptw_wrap_disj_ins(v_vb: Val, cur_c: Val, ks: Val, k: i64, j: i64, acc: Val) -> Val {
    if (j >= k) {
        cons(cur_c, reverse(acc))
    } else {
        let js = (if (j == 0) { "" } else { concat("_", j.to_string()) });
        let vj = concat("ptw_vb", js);
        let v_dx = concat("ptw_dx", concat(ks, js));
        let v_ds = concat("ptw_ds", concat(ks, js));
        let v_td = concat("ptw_td", concat(ks, js));
        let i0 = xa_air_mk_inst(
            vec![vec![v_dx, "i64"]],
            "l.xor",
            vec![vec![sym("var"), v_vb], vec![sym("var"), vj]],
            None,
            None,
            None
        );
        let i1 = xa_air_mk_inst(
            vec![vec![v_ds, "i64"]],
            "l.select",
            vec![vec![sym("var"), cur_c], vec![sym("var"), v_dx], vec![sym("imm-i"), 0]],
            None,
            None,
            None
        );
        let i2 = xa_air_mk_inst(
            vec![vec![v_td, "b1"]],
            "l.ne",
            vec![vec![sym("var"), v_ds], vec![sym("imm-i"), 0]],
            None,
            None,
            None
        );
        xa_air_ptw_wrap_disj_ins(v_vb, v_td, ks, k, al_wrap((j + 1)), cons(i2, cons(i1, cons(i0, acc))))
    }
}

/// Emit chained `(tag==5, pairwise disjoint, subtag==sub_k, rt_w1d_vec_writable)` guard blocks for each `(pidx . _)` in `plist`.
pub fn xa_air_ptw_wrap_checks(plist: Val, k: Val, bid: Val, wvs: Val, sk: Val, fbref: Val, acc: Val) -> Val {
    if plist.is_none() {
        reverse(acc)
    } else {
        let pidx = head(head(plist));
        let sub = xa_air_pwf_subtag(xa_air_ptw_param_kind(sk, pidx));
        let vp = nth(pidx, wvs);
        let ks = (if (k == 0) { "" } else { concat("_", k.to_string()) });
        let nxt = if tail(plist).is_none() {
            "ptw_go"
        } else {
            concat("ptw_tg_", (al_wrap((k + 1))).to_string())
        };
        let v_vb = concat("ptw_vb", ks);
        let v_t = concat("ptw_t", ks);
        let v_tc = concat("ptw_tc", ks);
        let v_h = concat("ptw_h", ks);
        let v_st = concat("ptw_st", ks);
        let v_hc = concat("ptw_hc", ks);
        let v_ob = concat("ptw_ob", ks);
        let v_ow = concat("ptw_ow", ks);
        let v_oc = concat("ptw_oc", ks);
        let tg_base = vec![
            xa_air_mk_inst(vec![vec![v_vb, "i64"]], "l.val.bits", vec![vp], None, None, None),
            xa_air_mk_inst(
                vec![vec![v_t, "i64"]],
                "l.and",
                vec![vec![sym("var"), v_vb], vec![sym("imm-i"), 7]],
                None,
                None,
                None
            ),
            xa_air_mk_inst(
                vec![vec![v_tc, "b1"]],
                "l.eq",
                vec![vec![sym("var"), v_t], vec![sym("imm-i"), 5]],
                None,
                None,
                None
            )
        ];
        let dj = (if (k == 0) { cons(v_tc, None) } else { xa_air_ptw_wrap_disj_ins(v_vb, v_tc, ks, k, 0, None) });
        let tg_ins = (if (k == 0) { tg_base } else { xa_append_fast(tg_base, tail(dj)) });
        let tg_c = head(dj);
        let b_tg = xa_air_mk_blk(
            bid,
            concat("ptw_tg", ks),
            None,
            xa_air_list_to_vec(tg_ins),
            xa_air_mk_term(
                "br",
                vec![vec![sym("var"), tg_c], vec![sym("blk-ref"), concat("ptw_hd", ks), None], fbref],
                None,
                None
            ),
            None
        );
        let b_hd = xa_air_mk_blk(
            al_wrap((bid + 1)),
            concat("ptw_hd", ks),
            None,
            xa_air_list_to_vec(
                vec![
                    xa_air_mk_inst(
                        vec![vec![v_h, "i64"]],
                        "l.load",
                        vec![vec![sym("imm-type"), "i64"], vp, vec![sym("imm-i"), -5]],
                        None,
                        None,
                        None
                    ),
                    xa_air_mk_inst(
                        vec![vec![v_st, "i64"]],
                        "l.and",
                        vec![vec![sym("var"), v_h], vec![sym("imm-i"), 248]],
                        None,
                        None,
                        None
                    ),
                    xa_air_mk_inst(
                        vec![vec![v_hc, "b1"]],
                        "l.eq",
                        vec![vec![sym("var"), v_st], vec![sym("imm-i"), sub]],
                        None,
                        None,
                        None
                    )
                ]
            ),
            xa_air_mk_term(
                "br",
                vec![vec![sym("var"), v_hc], vec![sym("blk-ref"), concat("ptw_ow", ks), None], fbref],
                None,
                None
            ),
            None
        );
        let b_ow = xa_air_mk_blk(
            al_wrap((bid + 2)),
            concat("ptw_ow", ks),
            None,
            xa_air_list_to_vec(
                vec![
                    xa_air_mk_inst(
                        vec![vec![v_ob, "i64"]],
                        "l.sub",
                        vec![vec![sym("var"), v_vb], vec![sym("imm-i"), 5]],
                        None,
                        None,
                        None
                    ),
                    xa_air_mk_inst(
                        vec![vec![v_ow, "i64"]],
                        "call.rt",
                        vec![vec![sym("imm-sym"), "rt_w1d_vec_writable"], vec![sym("var"), v_ob]],
                        None,
                        None,
                        None
                    ),
                    xa_air_mk_inst(
                        vec![vec![v_oc, "b1"]],
                        "l.ne",
                        vec![vec![sym("var"), v_ow], vec![sym("imm-i"), 0]],
                        None,
                        None,
                        None
                    )
                ]
            ),
            xa_air_mk_term(
                "br",
                vec![vec![sym("var"), v_oc], vec![sym("blk-ref"), nxt, None], fbref],
                None,
                None
            ),
            None
        );
        xa_air_ptw_wrap_checks(tail(plist), al_wrap((k + 1)), al_wrap((bid + 3)), wvs, sk, fbref, cons(b_ow, cons(b_hd, cons(b_tg, acc))))
    }
}

/// True when any callee in `cs` is an external tailcall or reaches a candidate already in `ext-tc`.
// local
fn xa_air_ptw_has_ext_tc_p(cs: Val, cands: Val, ro_fns: Val, ext_tc: Val) -> Val {
    if cs.is_none() {
        None
    } else {
        let c = head(cs);
        let tag = head(c);
        let cn = head(tail(c));
        if (ext_tc.contains_key(cn) ||
            (al_eq(tag, sym("tc")) && (!cands.contains_key(cn)) && (!ro_fns.contains_key(cn)))) {
            true
        } else {
            xa_air_ptw_has_ext_tc_p(tail(cs), cands, ro_fns, ext_tc)
        }
    }
}

/// One fixpoint pass marking candidates in `ks` that can exit via an external `tailcall`.
// local
fn xa_air_ptw_ext_tc_step(ks: Val, cands: Val, ro_fns: Val, ext_tc: Val, chg: Val) -> Val {
    if ks.is_none() {
        cons(ext_tc, chg)
    } else {
        let nm = head(ks);
        if ext_tc.contains_key(nm) {
            xa_air_ptw_ext_tc_step(tail(ks), cands, ro_fns, ext_tc, chg)
        } else {
            let r = cands.get(nm);
            if al_truthy(&(xa_air_ptw_has_ext_tc_p(r[5], cands, ro_fns, ext_tc))) {
                xa_air_ptw_ext_tc_step(tail(ks), cands, ro_fns, map_put(ext_tc, nm, true), true)
            } else {
                xa_air_ptw_ext_tc_step(tail(ks), cands, ro_fns, ext_tc, chg)
            }
        }
    }
}

/// Compute the closed set of candidates in `cands` that may transitively exit via an external `tailcall` (fails closed).
pub fn xa_air_ptw_ext_tc_set(cands: Val, ro_fns: Val, ext_tc: Val, rounds: Val) -> Val {
    if (rounds <= 0) {
        cands
    } else {
        let pr = xa_air_ptw_ext_tc_step(map_keys(cands), cands, ro_fns, ext_tc, None);
        if al_truthy(&(tail(pr))) {
            xa_air_ptw_ext_tc_set(cands, ro_fns, head(pr), al_wrap((rounds - 1)))
        } else {
            head(pr)
        }
    }
}

/// Collect all parameter and instruction destination names in `blocks` into map `taken` for fresh SSA naming.
// local
fn xa_air_brs_taken_insts(insts: Val, i: i64, n: i64, taken: Val) -> Val {
    if (i >= n) {
        taken
    } else {
        let ds = xa_air_inst_dsts(xa_air_v_inst_at(insts, i));
        xa_air_brs_taken_insts(insts, al_wrap((i + 1)), n, (if pairp(ds) { xa_air_pwf_gc_def_dsts(ds, taken) } else { taken }))
    }
}

/// Collect all block parameter and instruction destination names across `blocks[i..nb-1]`.
// local
fn xa_air_brs_taken_blks(blocks: Val, i: i64, nb: i64, taken: Val) -> Val {
    if (i >= nb) {
        taken
    } else {
        let blk = al_vec_ref(blocks, i);
        let t1 = xa_air_pwf_gc_def_dsts(xa_air_blk_params(blk), taken);
        let insts = xa_air_blk_insts(blk);
        xa_air_brs_taken_blks(blocks, al_wrap((i + 1)), nb, xa_air_brs_taken_insts(insts, 0, xa_air_v_ninsts(insts), t1))
    }
}

/// Build a map from block name to block vector for `blocks[i..nb-1]`.
// local
fn xa_air_brs_blk_map(blocks: Val, i: i64, nb: i64, m: Val) -> Val {
    if (i >= nb) {
        m
    } else {
        let blk = al_vec_ref(blocks, i);
        xa_air_brs_blk_map(blocks, al_wrap((i + 1)), nb, map_put(m, xa_air_blk_name(blk), blk))
    }
}

/// Pick a fresh SSA name `brc_<k>` not in `taken`: returns `(name k1 taken1)`.
// local
fn xa_air_brs_fresh(k: i64, taken: Val) -> Val {
    let nm = concat("brc_", number_to_string(k));
    if taken.contains_key(nm) {
        xa_air_brs_fresh(al_wrap((k + 1)), taken)
    } else {
        vec![nm, al_wrap((k + 1)), map_put(taken, nm, true)]
    }
}

/// True when `op` is a valid typed operand for an `l.select` arm of type `ty` (`val` or `i64`).
// local
fn xa_air_brs_arm_ok_p(op: Val, ty: Val) -> Val {
    let tag = xa_air_v_op_tag(op);
    if al_eq(tag, sym("var")) {
        true
    } else if (ty == "i64") {
        al_eq(tag, sym("imm-i"))
    } else if (ty == "val") {
        (al_eq(tag, sym("imm-nil")) || al_eq(tag, sym("imm-t")))
    } else {
        None
    }
}

/// True when `ins` is a pure zero-effect scalar `h.const` (`(i N)`, `nil`, or `t`) safe to hoist into a dominating `br`.
// local
fn xa_air_brs_simple_const_p(ins: Val) -> Val {
    let op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
    let dsts = xa_air_inst_dsts(ins);
    let args = xa_air_inst_args(ins);
    if (op == "h.const") {
        if xa_air_inst_attrs(ins).is_none() {
            if pairp(dsts) {
                if tail(dsts).is_none() {
                    if pairp(args) {
                        if tail(args).is_none() {
                            {
                                let tag = xa_air_v_op_tag(head(args));
                                (al_eq(tag, sym("imm-i")) || (al_eq(tag, sym("imm-nil")) || al_eq(tag, sym("imm-t"))))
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
    } else {
        None
    }
}

/// Replace occurrences of `(var old-nm)` with `(var new-nm)` across jump argument list `args`.
// local
fn xa_air_brs_subst_args(args: Val, old_nm: Val, new_nm: Val, acc: Val) -> Val {
    if args.is_none() {
        reverse(acc)
    } else {
        let a = head(args);
        xa_air_brs_subst_args(tail(args), old_nm, new_nm, cons(
            if (al_truthy(&(xa_air_opt_licm_var_p(a))) && (xa_air_v_op_arg1(a) == old_nm)) {
                vec![sym("var"), new_nm]
            } else {
                a
            },
            acc
        ))
    }
}

/// Count occurrences of `(var nm)` inside operand list `ops` (Stage-0 tail-only worklist).
// local
fn xa_air_brs_count_in_ops(ops: Val, nm: Val, acc: i64) -> i64 {
    if ops.is_none() {
        acc
    } else {
        let a = head(ops);
        let t0 = xa_air_v_op_tag(a);
        if (al_eq(t0, sym("var")) && (xa_air_v_op_arg1(a) == nm)) {
            xa_air_brs_count_in_ops(tail(ops), nm, al_wrap((acc + 1)))
        } else if al_eq(t0, sym("blk-ref")) {
            xa_air_brs_count_in_ops(xa_append_fast(nth(2, a), tail(ops)), nm, acc)
        } else if al_eq(t0, sym("sw-arm")) {
            xa_air_brs_count_in_ops(cons(nth(2, a), tail(ops)), nm, acc)
        } else {
            xa_air_brs_count_in_ops(tail(ops), nm, acc)
        }
    }
}

/// Accumulate SSA variable uses across instructions `insts[i..n-1]`.
// local
fn xa_air_brs_add_uses_insts(insts: Val, i: i64, n: i64, uses_m: Val) -> Val {
    if (i >= n) {
        uses_m
    } else {
        xa_air_brs_add_uses_insts(insts, al_wrap((i + 1)), n, xa_air_r2u64_ucnt_ops(xa_air_inst_args(xa_air_v_inst_at(insts, i)), uses_m))
    }
}

/// Build a function-wide map from SSA variable name to total use count across `blocks[i..nb-1]`.
// local
fn xa_air_brs_count_uses_blks(blocks: Val, i: i64, nb: i64, uses_m: Val) -> Val {
    if (i >= nb) {
        uses_m
    } else {
        let blk = al_vec_ref(blocks, i);
        let insts = xa_air_blk_insts(blk);
        let u1 = xa_air_brs_add_uses_insts(insts, 0, xa_air_v_ninsts(insts), uses_m);
        let tm = xa_air_blk_term(blk);
        xa_air_brs_count_uses_blks(blocks, al_wrap((i + 1)), nb, (if tm.is_none() { u1 } else { xa_air_r2u64_ucnt_ops(xa_air_term_args(tm), u1) }))
    }
}

/// Resolve branch target `bref` through at most one 0-param non-handler empty or 1-const `(jump J ...)` block,
/// refusing to bypass any 1-const block whose defined SSA value is referenced outside its own jump args.
/// Returns `(target-name hoisted-insts jump-args k1 taken1)`.
// local
fn xa_air_brs_resolve_arm(bref: Val, blk_name: Val, bmap: Val, uses_m: Val, k: i64, taken: Val) -> Val {
    let tgt = nth(1, bref);
    let args = nth(2, bref);
    let b = (if (args.is_none() && (!(tgt == blk_name))) { bmap.get(tgt) } else { None });
    let tm = (if b.is_none() { None } else { xa_air_blk_term(b) });
    let tas = (if tm.is_none() { None } else { xa_air_term_args(tm) });
    if ((!b.is_none()) &&
        xa_air_blk_params(b).is_none() &&
        (!(al_truthy(&(xa_air_opt_tags_has_p(xa_air_blk_attrs(b), "handler"))))) &&
        (!tm.is_none()) &&
        (xa_air_opt_licm_opstr(xa_air_term_op(tm)) == "jump") &&
        pairp(tas) &&
        tail(tas).is_none() &&
        pairp(head(tas)) &&
        al_eq(head(head(tas)), sym("blk-ref")) &&
        (!(nth(1, head(tas)) == tgt)) &&
        (!(nth(1, head(tas)) == blk_name))) {
        let jref = head(tas);
        let jnm = nth(1, jref);
        let jargs = nth(2, jref);
        let insts = xa_air_blk_insts(b);
        let ni = xa_air_v_ninsts(insts);
        if (ni == 0) {
            vec![jnm, None, jargs, k, taken]
        } else if ((ni == 1) && al_truthy(&(xa_air_brs_simple_const_p(xa_air_v_inst_at(insts, 0))))) {
            let ins0 = xa_air_v_inst_at(insts, 0);
            let d0 = head(xa_air_inst_dsts(ins0));
            let old_nm = xa_air_v_dst_name(d0);
            let tot_u = {
                let u = uses_m.get(old_nm);
                if u.is_none() {
                    0
                } else {
                    u
                }
            };
            let j_u = xa_air_brs_count_in_ops(jargs, old_nm, 0);
            if (!(tot_u == j_u)) {
                vec![tgt, None, args, k, taken]
            } else {
                let fr = xa_air_brs_fresh(k, taken);
                let nm = nth(0, fr);
                let cins = xa_air_mk_inst(
                    vec![cons(nm, tail(d0))],
                    "h.const",
                    xa_air_inst_args(ins0),
                    xa_air_inst_facts(ins0),
                    xa_air_inst_src(ins0),
                    None
                );
                let nargs = xa_air_brs_subst_args(jargs, old_nm, nm, None);
                vec![jnm, vec![cins], nargs, nth(1, fr), nth(2, fr)]
            }
        } else {
            vec![tgt, None, args, k, taken]
        }
    } else {
        vec![tgt, None, args, k, taken]
    }
}

/// True when `fs` is a single `fix` fact list (`'(fix)` or `'("fix")`).
// local
fn xa_air_brs_fix_only_p(fs: Val) -> Val {
    (pairp(fs) && (tail(fs).is_none() && (head(fs).to_string() == "fix")))
}

/// True when `op` is a `var` in `fix-m` (freshly hoisted `h.const (i N)` with `fix` fact).
// local
fn xa_air_brs_is_fix_op_p(op: Val, fix_m: Val) -> Val {
    if al_truthy(&(xa_air_opt_licm_var_p(op))) {
        fix_m.contains_key(xa_air_v_op_arg1(op))
    } else {
        None
    }
}

/// Record hoisted `(h.const (i N))` var names into `fix-m` so `l.select` safely preserves `(facts fix)`.
// local
fn xa_air_brs_mark_fix(cinsts: Val, fix_m: Val) -> Val {
    if cinsts.is_none() {
        fix_m
    } else {
        let ins = head(cinsts);
        let a0 = head(xa_air_inst_args(ins));
        let nm = xa_air_v_dst_name(head(xa_air_inst_dsts(ins)));
        xa_air_brs_mark_fix(tail(cinsts), if (al_eq(xa_air_v_op_tag(a0), sym("imm-i")) &&
                al_truthy(&(xa_air_v_has_fact_p(xa_air_inst_facts(ins), "fix")))) {
            map_put(fix_m, nm, true)
        } else {
            fix_m
        })
    }
}

/// Match `(tps, targs, fargs)` of a same-target `br cond (T targs) (T fargs)` into `(sels rargs k taken)` or nil.
// local
fn xa_air_brs_match(cond_op: Val, tps: Val, targs: Val, fargs: Val, ndiff: i64, k: i64, taken: Val, fix_m: Val, sels: Val, rargs: Val) -> Val {
    if (tps.is_none() && targs.is_none() && fargs.is_none()) {
        vec![reverse(sels), reverse(rargs), k, taken]
    } else if (tps.is_none() || targs.is_none() || fargs.is_none()) {
        None
    } else if (head(targs) == head(fargs)) {
        xa_air_brs_match(cond_op, tail(tps), tail(targs), tail(fargs), ndiff, k, taken, fix_m, sels, cons(head(targs), rargs))
    } else if (ndiff >= 2) {
        None
    } else {
        let p = head(tps);
        let ty = xa_air_opt_licm_opstr(nth(1, p));
        let pfs = (if (xa_list_len(p) >= 3) { nth(2, p) } else { None });
        let ta = head(targs);
        let fa = head(fargs);
        let both_fix = if (ty == "val") {
            if al_truthy(&(xa_air_brs_is_fix_op_p(ta, fix_m))) {
                xa_air_brs_is_fix_op_p(fa, fix_m)
            } else {
                None
            }
        } else {
            None
        };
        let facts_ok = if pfs.is_none() {
            true
        } else {
            (if al_truthy(&(both_fix)) { xa_air_brs_fix_only_p(pfs) } else { None })
        };
        if (al_truthy(&(facts_ok)) &&
            ((ty == "val") || (ty == "i64")) &&
            al_truthy(&(xa_air_brs_arm_ok_p(ta, ty))) &&
            al_truthy(&(xa_air_brs_arm_ok_p(fa, ty)))) {
            let fr = xa_air_brs_fresh(k, taken);
            let nm = nth(0, fr);
            let sfs = (if al_truthy(&(both_fix)) { vec!["fix"] } else { None });
            let ins = xa_air_mk_inst(vec![vec![nm, ty]], "l.select", vec![cond_op, ta, fa], sfs, None, None);
            xa_air_brs_match(cond_op, tail(tps), tail(targs), tail(fargs), al_wrap((ndiff + 1)), nth(1, fr), nth(2, fr), fix_m, cons(ins, sels), cons(vec![sym("var"), nm], rargs))
        } else {
            None
        }
    }
}

/// Append a small list of `h.const`/`l.select` instructions onto `insts` (vector).
// local
fn xa_air_brs_append_insts(insts: Val, extra: Val) -> Val {
    if extra.is_none() {
        insts
    } else {
        let n = xa_air_v_ninsts(insts);
        let lst = xa_air_brs_insts_to_list(insts, 0, n, None);
        xa_air_list_to_vec(xa_append_fast(lst, extra))
    }
}

/// Convert instruction vector `insts[i..n-1]` into a list.
// local
fn xa_air_brs_insts_to_list(insts: Val, i: i64, n: i64, acc: Val) -> Val {
    if (i >= n) {
        reverse(acc)
    } else {
        xa_air_brs_insts_to_list(insts, al_wrap((i + 1)), n, cons(xa_air_v_inst_at(insts, i), acc))
    }
}

/// Rewrite same-target and 1-const-diamond `(br c T E)` blocks in `blocks[i..nb-1]` to `l.select` + `(jump (J r...))`.
/// Same-target `(br c T T)` folds directly to `T` without bypassing `T` (preserving SSA defs inside `T`).
// local
fn xa_air_brs_rewrite_blks(blocks: Val, i: i64, nb: i64, bmap: Val, uses_m: Val, k: i64, taken: Val, acc: Val, changed: Val) -> Val {
    if (i >= nb) {
        cons(changed, xa_air_list_to_vec(reverse(acc)))
    } else {
        let blk = al_vec_ref(blocks, i);
        let bnm = xa_air_blk_name(blk);
        let term = xa_air_blk_term(blk);
        let targs = (if term.is_none() { None } else { xa_air_term_args(term) });
        let is_br = if (!term.is_none()) {
            if (xa_air_opt_licm_opstr(xa_air_term_op(term)) == "br") {
                if (xa_list_len(targs) == 3) {
                    if al_truthy(&(xa_air_opt_licm_var_p(nth(0, targs)))) {
                        (
                            pairp(nth(1, targs)) &&
                            (
                                al_eq(head(nth(1, targs)), sym("blk-ref")) &&
                                (pairp(nth(2, targs)) && al_eq(head(nth(2, targs)), sym("blk-ref")))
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
        } else {
            None
        };
        let raw_same = (if al_truthy(&(is_br)) { (nth(1, nth(1, targs)) == nth(1, nth(2, targs))) } else { None });
        let r1 = (if (!al_truthy(&(is_br))) { None } else { (if al_truthy(&(raw_same)) { vec![nth(1, nth(1, targs)), None, nth(2, nth(1, targs)), k, taken] } else { xa_air_brs_resolve_arm(nth(1, targs), bnm, bmap, uses_m, k, taken) }) });
        let r2 = (if (!al_truthy(&(is_br))) { None } else { (if al_truthy(&(raw_same)) { vec![nth(1, nth(2, targs)), None, nth(2, nth(2, targs)), k, taken] } else { xa_air_brs_resolve_arm(nth(2, targs), bnm, bmap, uses_m, nth(3, r1), nth(4, r1)) }) });
        let same_j = if al_truthy(&(is_br)) {
            ((nth(0, r1) == nth(0, r2)) && (!(nth(0, r1) == bnm)))
        } else {
            None
        };
        let tblk = (if al_truthy(&(same_j)) { bmap.get(nth(0, r1)) } else { None });
        let tblk_ok = (
            (!tblk.is_none()) &&
            (!(al_truthy(&(xa_air_opt_tags_has_p(xa_air_blk_attrs(tblk), "handler")))))
        );
        let fix_m = if (!al_truthy(&(tblk_ok))) {
            HashMap::new()
        } else {
            xa_air_brs_mark_fix(nth(1, r2), xa_air_brs_mark_fix(nth(1, r1), HashMap::new()))
        };
        let m = if (!al_truthy(&(tblk_ok))) {
            None
        } else {
            xa_air_brs_match(nth(0, targs), xa_air_blk_params(tblk), nth(2, r1), nth(2, r2), 0, nth(3, r2), nth(4, r2), fix_m, None, None)
        };
        if m.is_none() {
            xa_air_brs_rewrite_blks(blocks, al_wrap((i + 1)), nb, bmap, uses_m, k, taken, cons(blk, acc), changed)
        } else {
            let extra = xa_append_fast(nth(1, r1), xa_append_fast(nth(1, r2), nth(0, m)));
            let ninsts = xa_air_brs_append_insts(xa_air_blk_insts(blk), extra);
            let nterm = xa_air_mk_term(
                "jump",
                vec![vec![sym("blk-ref"), nth(0, r1), nth(1, m)]],
                xa_air_term_src(term),
                None
            );
            let nblk = xa_air_mk_blk(xa_air_blk_id(blk), bnm, xa_air_blk_params(blk), ninsts, nterm, xa_air_blk_attrs(blk));
            xa_air_brs_rewrite_blks(blocks, al_wrap((i + 1)), nb, bmap, uses_m, nth(2, m), nth(3, m), cons(nblk, acc), true)
        }
    }
}

/// Fast O(nb) zero-allocation pre-check: true iff `blocks[i..nb-1]` contains at least one `br` terminator.
// local
fn xa_air_brs_has_br_p(blocks: Val, i: i64, nb: i64) -> bool {
    if (i >= nb) {
        None
    } else {
        let tm = xa_air_blk_term(al_vec_ref(blocks, i));
        if ((!tm.is_none()) && (xa_air_opt_licm_opstr(xa_air_term_op(tm)) == "br")) {
            true
        } else {
            xa_air_brs_has_br_p(blocks, al_wrap((i + 1)), nb)
        }
    }
}

/// Bounded fixpoint driver collapsing cascading same-target and 1-const-diamond branches to `l.select` + `jump`.
// local
fn xa_air_opt_br_select_loop(fn_: Val, rem: i64, any_chg: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = blocks.len();
    if ((rem <= 0) || (nb < 2) || (!(al_truthy(&(xa_air_brs_has_br_p(blocks, 0, nb)))))) {
        cons(any_chg, fn_)
    } else {
        let bmap = xa_air_brs_blk_map(blocks, 0, nb, HashMap::new());
        let uses_m = xa_air_brs_count_uses_blks(blocks, 0, nb, HashMap::new());
        let taken = xa_air_brs_taken_blks(blocks, 0, nb, xa_air_pwf_gc_def_dsts(xa_air_fn_params(fn_), HashMap::new()));
        let res = xa_air_brs_rewrite_blks(blocks, 0, nb, bmap, uses_m, 0, taken, None, None);
        if al_truthy(&(head(res))) {
            xa_air_opt_br_select_loop(xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(fn_, tail(res))), al_wrap((rem - 1)), true)
        } else {
            cons(any_chg, fn_)
        }
    }
}

/// Same-target and 1-const-diamond `br` -> `l.select` + `jump` if-conversion so `cmp + l.select` fuses to `cmovcc`/`csel`/`select`.
pub fn xa_air_opt_br_select_fn(fn_: Val) -> Val {
    let r1 = xa_air_opt_br_select_loop(fn_, 6, None);
    if (!al_truthy(&(head(r1)))) {
        tail(r1)
    } else {
        tail(xa_air_opt_br_select_loop(xa_air_opt_l_fn_core(tail(r1)), 2, None))
    }
}

/// Stage-0 predicate: true when `x` is a 61-bit signed fixnum safe for `fx*` operations.
pub fn xa_air_s3_fixnum_p(x: Val) -> Val {
    (numberp(x) && ((!f64p(x)) && ((x >= -1152921504606846976) && (x <= 1152921504606846975))))
}

/// True when `nm` is a parameter of the function entry block (guaranteed to dominate every block including `eb`).
// local
fn xa_air_usv_in_params_p(ps: Val, nm: Val) -> Val {
    if ps.is_none() {
        None
    } else if (xa_air_v_dst_name(head(ps)) == nm) {
        true
    } else {
        xa_air_usv_in_params_p(tail(ps), nm)
    }
}

/// Scan all cloned blocks `cblks` to verify raw-IV unboxing of `(ivp val (fix))` -> `(sar0 i64)` is 100% closed.
// local
fn xa_air_usv_check(cblks: Val, fh: Val, pidx: i64, ivp: Val, ivx: Val, sar0: Val, c: i64, valtbl: Val, eps: Val) -> Val {
    let fblk = xa_air_opt_loop_find_named(cblks, fh);
    let fi = (if fblk.is_none() { None } else { xa_air_blk_insts(fblk) });
    let cmp_r = (if fi.is_none() { None } else { xa_air_usv_find_hdr_cmp(fi, 0, fi.len(), ivx, valtbl, eps) });
    let m0 = if cmp_r.is_none() {
        None
    } else {
        xa_air_usv_collect_roles(cblks, ivp, c, map_put(HashMap::new(), ivx, true), HashMap::new(), HashMap::new())
    };
    if (cmp_r.is_none() || m0.is_none()) {
        None
    } else {
        let bm = nth(0, m0);
        let am = nth(1, m0);
        let fm = nth(2, m0);
        let cid = nth(0, cmp_r);
        if al_truthy(&(xa_air_usv_all_uses_ok_p(cblks, fh, pidx, ivp, ivx, sar0, cid, bm, am, fm))) {
            vec![bm, am, fm, cid, nth(1, cmp_r), nth(2, cmp_r), nth(3, cmp_r)]
        } else {
            None
        }
    }
}

/// Find `(l.ge|gt|lt|le ivx lim)` in header `fi` where `lim` is `(i 8*K)` or `(l.val.bits lim_src)` with `lim_src` entry fix param.
// local
fn xa_air_usv_find_hdr_cmp(fi: Vec<Val>, i: i64, n: i64, ivx: Val, valtbl: Val, eps: Val) -> Val {
    if (i >= n) {
        None
    } else {
        let ins = al_vec_ref(fi, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let ds = xa_air_inst_dsts(ins);
        if (((op == "l.ge") || (op == "l.gt") || (op == "l.lt") || (op == "l.le")) &&
            pairp(ds) &&
            tail(ds).is_none() &&
            (xa_list_len(as_) == 2)) {
            let a0 = nth(0, as_);
            let a1 = nth(1, as_);
            let sw = (if (al_eq(xa_air_v_op_tag(a0), sym("var")) && (xa_air_v_op_arg1(a0) == ivx)) { None } else { (if (al_eq(xa_air_v_op_tag(a1), sym("var")) && (xa_air_v_op_arg1(a1) == ivx)) { true } else { sym("no") }) });
            let lo = (if al_eq(sw, sym("no")) { None } else { (if al_truthy(&(sw)) { a0 } else { a1 }) });
            if al_eq(sw, sym("no")) {
                xa_air_usv_find_hdr_cmp(fi, al_wrap((i + 1)), n, ivx, valtbl, eps)
            } else if (al_eq(xa_air_v_op_tag(lo), sym("imm-i")) &&
                al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(lo)))) &&
                ((xa_air_v_op_arg1(lo) & 7) == 0)) {
                vec![xa_air_v_dst_name(head(ds)), vec![sym("imm"), (xa_air_v_op_arg1(lo) >> 3)], sw, op]
            } else if al_eq(xa_air_v_op_tag(lo), sym("var")) {
                let ls = xa_air_usv_find_vbits(fi, 0, i, xa_air_v_op_arg1(lo), valtbl, eps);
                if ls.is_none() {
                    xa_air_usv_find_hdr_cmp(fi, al_wrap((i + 1)), n, ivx, valtbl, eps)
                } else {
                    vec![xa_air_v_dst_name(head(ds)), vec![sym("val"), ls], sw, op]
                }
            } else {
                xa_air_usv_find_hdr_cmp(fi, al_wrap((i + 1)), n, ivx, valtbl, eps)
            }
        } else {
            xa_air_usv_find_hdr_cmp(fi, al_wrap((i + 1)), n, ivx, valtbl, eps)
        }
    }
}

/// Find `(= (ln i64) (l.val.bits src))` in `fi[0..lim)` where `src` is a function-entry `fix` param.
// local
fn xa_air_usv_find_vbits(fi: Vec<Val>, i: i64, lim: i64, ln: Val, valtbl: Val, eps: Val) -> Val {
    if (i >= lim) {
        None
    } else {
        let ins = al_vec_ref(fi, i);
        let ds = xa_air_inst_dsts(ins);
        let as_ = xa_air_inst_args(ins);
        if ((xa_air_inst_op(ins).to_string() == "l.val.bits") &&
            pairp(ds) &&
            (xa_air_v_dst_name(head(ds)) == ln) &&
            pairp(as_) &&
            tail(as_).is_none() &&
            al_eq(xa_air_v_op_tag(head(as_)), sym("var")) &&
            al_truthy(&(xa_air_usv_in_params_p(eps, xa_air_v_op_arg1(head(as_))))) &&
            al_truthy(&(xa_air_opt_licm_tag_p(xa_air_v_val_facts(xa_air_v_op_arg1(head(as_)), valtbl), "fix")))) {
            xa_air_v_op_arg1(head(as_))
        } else {
            xa_air_usv_find_vbits(fi, al_wrap((i + 1)), lim, ln, valtbl, eps)
        }
    }
}

/// Collect `bits-m` (`l.val.bits ivp`), `add-m` (`l.add b (i c)`), `fix-m` (`l.fix.word n` -> `n`) across `cblks`.
// local
fn xa_air_usv_collect_roles(cblks: Val, ivp: Val, c: i64, bm: Val, am: Val, fm: Val) -> Val {
    if cblks.is_none() {
        vec![bm, am, fm]
    } else {
        let insts = xa_air_blk_insts(head(cblks));
        let r = xa_air_usv_col_insts(insts, 0, insts.len(), ivp, c, bm, am, fm);
        xa_air_usv_collect_roles(tail(cblks), ivp, c, nth(0, r), nth(1, r), nth(2, r))
    }
}

// local
fn xa_air_usv_col_insts(insts: Vec<Val>, i: i64, n: i64, ivp: Val, c: i64, bm: Val, am: Val, fm: Val) -> Val {
    if (i >= n) {
        vec![bm, am, fm]
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let ds = xa_air_inst_dsts(ins);
        let as_ = xa_air_inst_args(ins);
        let d0 = (if (pairp(ds) && tail(ds).is_none()) { xa_air_v_dst_name(head(ds)) } else { None });
        if ((!d0.is_none()) &&
            (op == "l.val.bits") &&
            pairp(as_) &&
            tail(as_).is_none() &&
            al_eq(xa_air_v_op_tag(head(as_)), sym("var")) &&
            (xa_air_v_op_arg1(head(as_)) == ivp)) {
            xa_air_usv_col_insts(insts, al_wrap((i + 1)), n, ivp, c, map_put(bm, d0, true), am, fm)
        } else if ((!d0.is_none()) &&
            (op == "l.add") &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            bm.contains_key(xa_air_v_op_arg1(nth(0, as_))) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
            (xa_air_v_op_arg1(nth(1, as_)) == c)) {
            xa_air_usv_col_insts(insts, al_wrap((i + 1)), n, ivp, c, bm, map_put(am, d0, true), fm)
        } else if ((!d0.is_none()) &&
            (op == "l.fix.word") &&
            pairp(as_) &&
            tail(as_).is_none() &&
            al_eq(xa_air_v_op_tag(head(as_)), sym("var")) &&
            am.contains_key(xa_air_v_op_arg1(head(as_)))) {
            xa_air_usv_col_insts(insts, al_wrap((i + 1)), n, ivp, c, bm, am, map_put(fm, d0, xa_air_v_op_arg1(head(as_))))
        } else {
            xa_air_usv_col_insts(insts, al_wrap((i + 1)), n, ivp, c, bm, am, fm)
        }
    }
}

/// Verify every use of `ivp`, `bm`, `am`, `fm` in `cblks` is strictly inside allowed IV-unboxing roles.
// local
fn xa_air_usv_all_uses_ok_p(cblks: Val, fh: Val, pidx: i64, ivp: Val, ivx: Val, sar0: Val, cid: Val, bm: Val, am: Val, fm: Val) -> Val {
    if cblks.is_none() {
        true
    } else {
        let blk = head(cblks);
        let insts = xa_air_blk_insts(blk);
        let tm = xa_air_blk_term(blk);
        if (al_truthy(&(xa_air_usv_insts_ok_p(insts, 0, insts.len(), ivp, sar0, cid, bm, am, fm))) &&
            al_truthy(&(xa_air_usv_term_ok_p(tm, fh, pidx, ivp, bm, am, fm)))) {
            xa_air_usv_all_uses_ok_p(tail(cblks), fh, pidx, ivp, ivx, sar0, cid, bm, am, fm)
        } else {
            None
        }
    }
}

// local
fn xa_air_usv_insts_ok_p(insts: Vec<Val>, i: i64, n: i64, ivp: Val, sar0: Val, cid: Val, bm: Val, am: Val, fm: Val) -> Val {
    if (i >= n) {
        true
    } else {
        let ins = al_vec_ref(insts, i);
        let ds = xa_air_inst_dsts(ins);
        let d0 = (if (pairp(ds) && tail(ds).is_none()) { xa_air_v_dst_name(head(ds)) } else { None });
        let ok = (if ((!d0.is_none()) &&
            (bm.contains_key(d0) ||
                am.contains_key(d0) ||
                fm.contains_key(d0) ||
                (d0 == sar0) ||
                (d0 == cid))) { true } else { xa_air_usv_ops_free_p(xa_air_inst_args(ins), ivp, bm, am, fm) });
        if al_truthy(&(ok)) {
            xa_air_usv_insts_ok_p(insts, al_wrap((i + 1)), n, ivp, sar0, cid, bm, am, fm)
        } else {
            None
        }
    }
}

// local
fn xa_air_usv_bref_free_p(as_: Val, ivp: Val, bm: Val, am: Val, fm: Val) -> Val {
    if as_.is_none() {
        true
    } else if (al_eq(xa_air_v_op_tag(head(as_)), sym("var")) &&
        al_truthy(&({
            let v = xa_air_v_op_arg1(head(as_));
            ((v == ivp) || (bm.contains_key(v) || (am.contains_key(v) || fm.contains_key(v))))
        }))) {
        None
    } else {
        xa_air_usv_bref_free_p(tail(as_), ivp, bm, am, fm)
    }
}

// local
fn xa_air_usv_ops_free_p(as_: Val, ivp: Val, bm: Val, am: Val, fm: Val) -> Val {
    if as_.is_none() {
        true
    } else if (al_eq(xa_air_v_op_tag(head(as_)), sym("var")) &&
        al_truthy(&({
            let v = xa_air_v_op_arg1(head(as_));
            ((v == ivp) || (bm.contains_key(v) || (am.contains_key(v) || fm.contains_key(v))))
        }))) {
        None
    } else if (al_eq(xa_air_v_op_tag(head(as_)), sym("blk-ref")) &&
        (!(al_truthy(&(xa_air_usv_bref_free_p(xa_air_v_op_arg2(head(as_)), ivp, bm, am, fm)))))) {
        None
    } else if (al_eq(xa_air_v_op_tag(head(as_)), sym("sw-arm")) &&
        al_truthy(&({
            let bref = xa_air_v_op_arg2(head(as_));
            (!(al_eq(xa_air_v_op_tag(bref), sym("blk-ref")) &&
                al_truthy(&(xa_air_usv_bref_free_p(xa_air_v_op_arg2(bref), ivp, bm, am, fm)))))
        }))) {
        None
    } else {
        xa_air_usv_ops_free_p(tail(as_), ivp, bm, am, fm)
    }
}

// local
fn xa_air_usv_term_ok_p(tm: Val, fh: Val, pidx: i64, ivp: Val, bm: Val, am: Val, fm: Val) -> Val {
    if tm.is_none() {
        true
    } else {
        let top = xa_air_term_op(tm).to_string();
        let tas = xa_air_term_args(tm);
        if ((top == "jump") &&
            pairp(tas) &&
            tail(tas).is_none() &&
            al_eq(xa_air_v_op_tag(head(tas)), sym("blk-ref")) &&
            (xa_air_v_op_arg1(head(tas)) == fh)) {
            let jargs = xa_air_v_op_arg2(head(tas));
            if (pidx < xa_list_len(jargs)) {
                if al_eq(xa_air_v_op_tag(nth(pidx, jargs)), sym("var")) {
                    if fm.contains_key(xa_air_v_op_arg1(nth(pidx, jargs))) {
                        xa_air_usv_ops_free_p(xa_word_ziv_list_set(jargs, pidx, vec![sym("imm-i"), 0], None), ivp, bm, am, fm)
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
            xa_air_usv_ops_free_p(tas, ivp, bm, am, fm)
        }
    }
}

/// Rewrite cloned loop blocks `cblks` to carry raw `(sar0 i64)` instead of tagged `(ivp val (fix))`.
// local
fn xa_air_usv_rw_blks(cblks: Val, fh: Val, pidx: i64, sar0: Val, cu: i64, cid: Val, lm_op: Val, sw: Val, cmp_op: Val, bm: Val, am: Val, fm: Val, acc: Val) -> Val {
    if cblks.is_none() {
        reverse(acc)
    } else {
        let blk = head(cblks);
        let bn = xa_air_blk_name(blk);
        let is_h = (bn == fh);
        let ps = if al_truthy(&(is_h)) {
            xa_word_ziv_list_set(xa_air_blk_params(blk), pidx, vec![sar0, "i64"], None)
        } else {
            xa_air_blk_params(blk)
        };
        let insts = xa_air_blk_insts(blk);
        let ni = xa_air_usv_rw_insts(insts, 0, insts.len(), sar0, cu, cid, lm_op, sw, cmp_op, bm, am, fm, None);
        let tm = xa_air_blk_term(blk);
        let ntm = if ((!tm.is_none()) &&
                (xa_air_term_op(tm).to_string() == "jump") &&
                al_truthy(&({
                    let tas = xa_air_term_args(tm);
                    (
                        pairp(tas) &&
                        (
                            tail(tas).is_none() &&
                            (al_eq(xa_air_v_op_tag(head(tas)), sym("blk-ref")) && (xa_air_v_op_arg1(head(tas)) == fh))
                        )
                    )
                }))) {
            {
                let jref = head(xa_air_term_args(tm));
                let jargs = xa_air_v_op_arg2(jref);
                let fv = xa_air_v_op_arg1(nth(pidx, jargs));
                xa_air_mk_term(
                    "jump",
                    vec![vec![sym("blk-ref"), fh, xa_word_ziv_list_set(jargs, pidx, vec![sym("var"), fm.get(fv)], None)]],
                    xa_air_term_src(tm),
                    xa_air_term_attrs(tm)
                )
            }
        } else {
            tm
        };
        xa_air_usv_rw_blks(tail(cblks), fh, pidx, sar0, cu, cid, lm_op, sw, cmp_op, bm, am, fm, cons(xa_air_mk_blk(xa_air_blk_id(blk), bn, ps, ni, ntm, xa_air_blk_attrs(blk)), acc))
    }
}

// local
fn xa_air_usv_rw_insts(insts: Vec<Val>, i: i64, n: i64, sar0: Val, cu: i64, cid: Val, lm_op: Val, sw: Val, cmp_op: Val, bm: Val, am: Val, fm: Val, acc: Val) -> Val {
    if (i >= n) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let ins = al_vec_ref(insts, i);
        let ds = xa_air_inst_dsts(ins);
        let d0 = (if (pairp(ds) && tail(ds).is_none()) { xa_air_v_dst_name(head(ds)) } else { None });
        if ((!d0.is_none()) && (bm.contains_key(d0) || fm.contains_key(d0) || (d0 == sar0))) {
            xa_air_usv_rw_insts(insts, al_wrap((i + 1)), n, sar0, cu, cid, lm_op, sw, cmp_op, bm, am, fm, acc)
        } else if ((!d0.is_none()) && am.contains_key(d0)) {
            xa_air_usv_rw_insts(insts, al_wrap((i + 1)), n, sar0, cu, cid, lm_op, sw, cmp_op, bm, am, fm, cons(
                xa_air_mk_inst(
                    ds,
                    "l.add",
                    vec![vec![sym("var"), sar0], vec![sym("imm-i"), cu]],
                    None,
                    xa_air_inst_src(ins),
                    None
                ),
                acc
            ))
        } else if ((!d0.is_none()) && (d0 == cid)) {
            let na = if al_truthy(&(sw)) {
                vec![lm_op, vec![sym("var"), sar0]]
            } else {
                vec![vec![sym("var"), sar0], lm_op]
            };
            xa_air_usv_rw_insts(insts, al_wrap((i + 1)), n, sar0, cu, cid, lm_op, sw, cmp_op, bm, am, fm, cons(xa_air_mk_inst(ds, cmp_op, na, xa_air_inst_facts(ins), xa_air_inst_src(ins), None), acc))
        } else {
            xa_air_usv_rw_insts(insts, al_wrap((i + 1)), n, sar0, cu, cid, lm_op, sw, cmp_op, bm, am, fm, cons(ins, acc))
        }
    }
}

// local
fn xa_air_usv_find_sar0(fi: Vec<Val>, i: i64, n: i64, ivx: Val) -> Val {
    if (i >= n) {
        None
    } else {
        let ins = al_vec_ref(fi, i);
        let ds = xa_air_inst_dsts(ins);
        let as_ = xa_air_inst_args(ins);
        if ((xa_air_inst_op(ins).to_string() == "l.sar") &&
            pairp(ds) &&
            tail(ds).is_none() &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            (xa_air_v_op_arg1(nth(0, as_)) == ivx) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
            (xa_air_v_op_arg1(nth(1, as_)) == 3)) {
            xa_air_v_dst_name(head(ds))
        } else {
            xa_air_usv_find_sar0(fi, al_wrap((i + 1)), n, ivx)
        }
    }
}

/// Replace `xa-air-opt-loop-unbox-iv-sar` with post-DCE whole-function `xa-air-opt-unbox-sar-fn` that scans every
/// `loop-header` block carrying `(ivp val (fix))` with a hoisted `sar0 = (l.sar (l.val.bits ivp) 3)` and single
/// dominating entry edge (e.g. BCE fast clone `entry_lf0`), unboxing `(ivp val)` -> `(sar0 i64)` with zero dead-block interference.
// local
fn xa_air_usv_collect_preds(blocks: Vec<Val>, b: i64, nb: i64, hnm: Val, ent_acc: Val, back_acc: Val) -> Val {
    if (b >= nb) {
        cons(ent_acc, back_acc)
    } else {
        let blk = al_vec_ref(blocks, b);
        let tm = xa_air_blk_term(blk);
        let tas = (if tm.is_none() { None } else { xa_air_term_args(tm) });
        let hits = xa_air_usv_brefs_to(tas, hnm, 0, None);
        if hits.is_none() {
            xa_air_usv_collect_preds(blocks, al_wrap((b + 1)), nb, hnm, ent_acc, back_acc)
        } else if ((xa_air_term_op(tm).to_string() == "jump") && (xa_list_len(hits) == 1)) {
            xa_air_usv_collect_preds(blocks, al_wrap((b + 1)), nb, hnm, ent_acc, cons(cons(b, head(hits)), back_acc))
        } else {
            xa_air_usv_collect_preds(blocks, al_wrap((b + 1)), nb, hnm, cons(cons(b, hits), ent_acc), back_acc)
        }
    }
}

/// Collect all incoming edges targeting `hnm`, including nested `sw-arm` targets (which mark `'sw` so the pass rejects).
// local
fn xa_air_usv_brefs_to(tas: Val, hnm: Val, idx: i64, acc: Val) -> Val {
    if tas.is_none() {
        reverse(acc)
    } else {
        let a = head(tas);
        let tg = xa_air_v_op_tag(a);
        if (al_eq(tg, sym("blk-ref")) && (xa_air_v_op_arg1(a) == hnm)) {
            xa_air_usv_brefs_to(tail(tas), hnm, al_wrap((idx + 1)), cons(cons(idx, xa_air_v_op_arg2(a)), acc))
        } else if al_eq(tg, sym("sw-arm")) {
            let bref = xa_air_v_op_arg2(a);
            xa_air_usv_brefs_to(tail(tas), hnm, al_wrap((idx + 1)), if ((!(al_eq(xa_air_v_op_tag(bref), sym("blk-ref")))) || (xa_air_v_op_arg1(bref) == hnm)) {
                cons(cons(-1, None), acc)
            } else {
                acc
            })
        } else {
            xa_air_usv_brefs_to(tail(tas), hnm, al_wrap((idx + 1)), acc)
        }
    }
}

/// Infer constant positive multiple-of-8 stride `c` across all back-edge jump args at `pidx`, else -1.
// local
fn xa_air_usv_infer_stride(backs: Val, blocks: Vec<Val>, pidx: i64, ivp: Val, c: i64) -> i64 {
    if backs.is_none() {
        c
    } else {
        let b = head(head(backs));
        let jargs = tail(tail(head(backs)));
        let arg = (if (pidx < xa_list_len(jargs)) { nth(pidx, jargs) } else { None });
        if (arg.is_none() || (!(al_eq(xa_air_v_op_tag(arg), sym("var"))))) {
            -1
        } else {
            let st = xa_air_usv_back_step(xa_air_blk_insts(al_vec_ref(blocks, b)), xa_air_v_op_arg1(arg), ivp);
            if ((st <= 8) || (!((st & 7) == 0))) {
                -1
            } else if ((c > 0) && (!(st == c))) {
                -1
            } else {
                xa_air_usv_infer_stride(tail(backs), blocks, pidx, ivp, st)
            }
        }
    }
}

// local
fn xa_air_usv_back_step(insts: Vec<Val>, fv: Val, ivp: Val) -> i64 {
    let n = insts.len();
    let fi = xa_word_l_find_def(insts, 0, n, fv);
    let fop = (if fi.is_none() { "" } else { xa_air_inst_op(fi).to_string() });
    let fas = (if fi.is_none() { None } else { xa_air_inst_args(fi) });
    if (!((fop == "l.fix.word") &&
        pairp(fas) &&
        tail(fas).is_none() &&
        al_eq(xa_air_v_op_tag(head(fas)), sym("var")))) {
        -1
    } else {
        let ai = xa_word_l_find_def(insts, 0, n, xa_air_v_op_arg1(head(fas)));
        let aop = (if ai.is_none() { "" } else { xa_air_inst_op(ai).to_string() });
        let aas = (if ai.is_none() { None } else { xa_air_inst_args(ai) });
        if (!((aop == "l.add") &&
            (xa_list_len(aas) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, aas)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(1, aas)), sym("imm-i")) &&
            al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, aas))))))) {
            -1
        } else {
            let bi = xa_word_l_find_def(insts, 0, n, xa_air_v_op_arg1(nth(0, aas)));
            let bop = (if bi.is_none() { "" } else { xa_air_inst_op(bi).to_string() });
            let bas = (if bi.is_none() { None } else { xa_air_inst_args(bi) });
            if ((bop == "l.val.bits") &&
                pairp(bas) &&
                tail(bas).is_none() &&
                al_eq(xa_air_v_op_tag(head(bas)), sym("var")) &&
                (xa_air_v_op_arg1(head(bas)) == ivp)) {
                xa_air_v_op_arg1(nth(1, aas))
            } else {
                -1
            }
        }
    }
}

/// Scan all `loop-header` blocks post-DCE and unbox `(ivp val (fix))` -> `(sar0 i64)` when safe.
// local
fn xa_air_usv_try_hdr(blocks: Vec<Val>, h: i64, nb: i64, blkidx: Val, valtbl: Val) -> Val {
    let hblk = al_vec_ref(blocks, h);
    let hnm = xa_air_blk_name(hblk);
    let hps = xa_air_blk_params(hblk);
    let hi = xa_air_blk_insts(hblk);
    xa_air_usv_try_params(blocks, h, nb, hnm, hps, 0, hi, blkidx, valtbl)
}

/// True when block `enm` terminates immediately (`ret` / `tailcall*`) and cannot reach `hnm`.
// local
fn xa_air_usv_exit_blk_p(blocks: Vec<Val>, blkidx: Val, enm: Val) -> Val {
    let bid = blkidx.get(enm);
    let tm = (if bid.is_none() { None } else { xa_air_blk_term(al_vec_ref(blocks, bid)) });
    let op = (if tm.is_none() { "" } else { xa_air_term_op(tm).to_string() });
    ((op == "ret") || ((op == "tailcall") || ((op == "tailcall.u") || (op == "tailcall.rt"))))
}

/// True when `lv` is defined in `blocks` as `(l.val.bits ls)` (matching `lspec = ('val ls)`).
// local
fn xa_air_usv_lv_matches_p(blocks: Vec<Val>, b: i64, nb: i64, lv: Val, lspec: Val) -> Val {
    if al_eq(head(lspec), sym("imm")) {
        None
    } else if (b >= nb) {
        None
    } else {
        let insts = xa_air_blk_insts(al_vec_ref(blocks, b));
        let di = xa_word_l_find_def(insts, 0, insts.len(), lv);
        if di.is_none() {
            xa_air_usv_lv_matches_p(blocks, al_wrap((b + 1)), nb, lv, lspec)
        } else {
            let as_ = xa_air_inst_args(di);
            (
                (xa_air_inst_op(di).to_string() == "l.val.bits") &&
                (
                    pairp(as_) &&
                    (
                        tail(as_).is_none() &&
                        (
                            al_eq(xa_air_v_op_tag(head(as_)), sym("var")) &&
                            (xa_air_v_op_arg1(head(as_)) == nth(1, lspec))
                        )
                    )
                )
            )
        }
    }
}

/// Compute the set of `i64`/`b1` vars in `einsts` whose non-zero/true value is required by `ok` being true
/// (unwraps `ok = (l.ne a 0)`, `a = (l.and x y)`, `z = (l.zext i64 b)` in a bounded tail-recursive worklist).
// local
fn xa_air_usv_req_set(einsts: Vec<Val>, n: i64, wl: Val, seen: Val, fuel: i64) -> Val {
    if (wl.is_none() || (fuel <= 0)) {
        seen
    } else {
        let v = head(wl);
        if seen.contains_key(v) {
            xa_air_usv_req_set(einsts, n, tail(wl), seen, fuel)
        } else {
            let seen1 = map_put(seen, v, true);
            let ins = xa_word_l_find_def(einsts, 0, n, v);
            let op = (if ins.is_none() { "" } else { xa_air_inst_op(ins).to_string() });
            let as_ = (if ins.is_none() { None } else { xa_air_inst_args(ins) });
            let wl1 = (if ((op == "l.ne") &&
                (xa_list_len(as_) == 2) &&
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
                (xa_air_v_op_arg1(nth(1, as_)) == 0)) { cons(xa_air_v_op_arg1(nth(0, as_)), tail(wl)) } else { (if ((op == "l.zext") && (xa_list_len(as_) == 2) && al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var"))) { cons(xa_air_v_op_arg1(nth(1, as_)), tail(wl)) } else { (if ((op == "l.and") && (xa_list_len(as_) == 2)) { {
                let w0 = if al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) {
                    cons(xa_air_v_op_arg1(nth(0, as_)), tail(wl))
                } else {
                    tail(wl)
                };
                let w1 = if al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) {
                    cons(xa_air_v_op_arg1(nth(1, as_)), w0)
                } else {
                    w0
                };
                w1
            } } else { tail(wl) }) }) });
            xa_air_usv_req_set(einsts, n, wl1, seen1, al_wrap((fuel - 1)))
        }
    }
}

/// Verify `hblk` carries `"lv-bce-fh"`, its header branch exits immediately on `iv >= lim` (`ret`/`tailcall*`),
/// and `eblk`'s true-arm `br` condition strictly requires `lc = (l.add lv (i c)); cg = (l.gt lc lv)` on the exact
/// same `lspec` limit — proving `iv < lim <= INT64_MAX - c`, so tagged `iv + c` can NEVER wrap signed `i64`.
// local
fn xa_air_usv_no_ovf_p(blocks: Vec<Val>, blkidx: Val, hblk: Val, eblk: Val, earg_idx: i64, cid: Val, lspec: Val, cmp_op: Val, sw: Val, c: i64) -> Val {
    let htm = xa_air_blk_term(hblk);
    let etm = xa_air_blk_term(eblk);
    let htas = (if htm.is_none() { None } else { xa_air_term_args(htm) });
    let etas = (if etm.is_none() { None } else { xa_air_term_args(etm) });
    let ex_arm = (if ((!al_truthy(&(sw))) && (cmp_op == "l.ge")) { 1 } else { (if ((!al_truthy(&(sw))) && (cmp_op == "l.lt")) { 2 } else { (if (al_truthy(&(sw)) && (cmp_op == "l.le")) { 1 } else { (if (al_truthy(&(sw)) && (cmp_op == "l.gt")) { 2 } else { -1 }) }) }) });
    let cmp_ok = if (ex_arm > 0) {
        if (!htm.is_none()) {
            if (xa_air_term_op(htm).to_string() == "br") {
                if (xa_list_len(htas) == 3) {
                    if al_eq(xa_air_v_op_tag(nth(0, htas)), sym("var")) {
                        if (xa_air_v_op_arg1(nth(0, htas)) == cid) {
                            if al_eq(xa_air_v_op_tag(nth(ex_arm, htas)), sym("blk-ref")) {
                                xa_air_usv_exit_blk_p(blocks, blkidx, xa_air_v_op_arg1(nth(ex_arm, htas)))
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
        } else {
            None
        }
    } else {
        None
    };
    let einsts = xa_air_blk_insts(eblk);
    let en = einsts.len();
    let ok_v = if ((!etm.is_none()) &&
            (xa_air_term_op(etm).to_string() == "br") &&
            (earg_idx == 1) &&
            (xa_list_len(etas) == 3) &&
            al_eq(xa_air_v_op_tag(nth(0, etas)), sym("var"))) {
        xa_air_v_op_arg1(nth(0, etas))
    } else {
        None
    };
    let req = if ok_v.is_none() {
        None
    } else {
        xa_air_usv_req_set(einsts, en, vec![ok_v], HashMap::new(), 64)
    };
    let eb_ok = if (!req.is_none()) {
        xa_air_usv_eb_has_ovf_chk_p(blocks, einsts, 0, en, c, lspec, req)
    } else {
        None
    };
    if al_truthy(&(xa_air_opt_licm_tag_p(xa_air_blk_attrs(hblk), "lv-bce-fh"))) {
        (if al_truthy(&(cmp_ok)) { eb_ok } else { None })
    } else {
        None
    }
}

/// True when `einsts` contains `lc = (l.add lv (i c))` followed by `cg = (l.gt lc lv)` with `cg` in `req` and `lv` == `lspec`.
// local
fn xa_air_usv_eb_has_ovf_chk_p(blocks: Vec<Val>, einsts: Vec<Val>, i: i64, n: i64, c: i64, lspec: Val, req: Val) -> Val {
    if (i >= n) {
        None
    } else {
        let ins = al_vec_ref(einsts, i);
        let ds = xa_air_inst_dsts(ins);
        let as_ = xa_air_inst_args(ins);
        if ((xa_air_inst_op(ins).to_string() == "l.add") &&
            pairp(ds) &&
            tail(ds).is_none() &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
            (xa_air_v_op_arg1(nth(1, as_)) == c) &&
            al_truthy(&(xa_air_usv_lv_matches_p(blocks, 0, blocks.len(), xa_air_v_op_arg1(nth(0, as_)), lspec))) &&
            al_truthy(&(xa_air_usv_eb_has_gt_p(einsts, al_wrap((i + 1)), n, xa_air_v_dst_name(head(ds)), xa_air_v_op_arg1(nth(0, as_)), req)))) {
            true
        } else {
            xa_air_usv_eb_has_ovf_chk_p(blocks, einsts, al_wrap((i + 1)), n, c, lspec, req)
        }
    }
}

// local
fn xa_air_usv_eb_has_gt_p(einsts: Vec<Val>, i: i64, n: i64, lc: Val, lv: Val, req: Val) -> Val {
    if (i >= n) {
        None
    } else {
        let ins = al_vec_ref(einsts, i);
        let ds = xa_air_inst_dsts(ins);
        let as_ = xa_air_inst_args(ins);
        if ((xa_air_inst_op(ins).to_string() == "l.gt") &&
            pairp(ds) &&
            tail(ds).is_none() &&
            req.contains_key(xa_air_v_dst_name(head(ds))) &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            (xa_air_v_op_arg1(nth(0, as_)) == lc) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
            (xa_air_v_op_arg1(nth(1, as_)) == lv)) {
            true
        } else {
            xa_air_usv_eb_has_gt_p(einsts, al_wrap((i + 1)), n, lc, lv, req)
        }
    }
}

// local
fn xa_air_usv_try_params(blocks: Vec<Val>, h: i64, nb: i64, hnm: Val, ps: Val, pidx: i64, hi: Vec<Val>, blkidx: Val, valtbl: Val) -> Val {
    if ps.is_none() {
        None
    } else {
        let p = head(ps);
        let ivp = xa_air_v_dst_name(p);
        let is_fix = if (xa_air_v_param_type(p).to_string() == "val") {
            xa_air_opt_licm_tag_p(xa_air_v_param_facts(p), "fix")
        } else {
            None
        };
        let ivx = (if al_truthy(&(is_fix)) { xa_air_opt_loop_find_ivx(hi, 0, hi.len(), ivp) } else { None });
        let sar0 = (if ivx.is_none() { None } else { xa_air_usv_find_sar0(hi, 0, hi.len(), ivx) });
        if (sar0.is_none() ||
            (!(al_truthy(&(xa_air_opt_licm_tag_p(xa_air_blk_attrs(al_vec_ref(blocks, h)), "lv-bce-fh")))))) {
            xa_air_usv_try_params(blocks, h, nb, hnm, tail(ps), al_wrap((pidx + 1)), hi, blkidx, valtbl)
        } else {
            let pr = xa_air_usv_collect_preds(blocks, 0, nb, hnm, None, None);
            let ents = head(pr);
            let backs = tail(pr);
            let c = if ((xa_list_len(ents) == 1) &&
                    (xa_list_len(tail(head(ents))) == 1) &&
                    (head(head(tail(head(ents)))) >= 0) &&
                    pairp(backs)) {
                xa_air_usv_infer_stride(backs, blocks, pidx, ivp, 0)
            } else {
                -1
            };
            if (c <= 8) {
                xa_air_usv_try_params(blocks, h, nb, hnm, tail(ps), al_wrap((pidx + 1)), hi, blkidx, valtbl)
            } else {
                let eb = head(head(ents));
                let ehit = head(tail(head(ents)));
                let earg_idx = head(ehit);
                let edps = tail(ehit);
                let eblk = al_vec_ref(blocks, eb);
                let blist = xa_air_usv_vec_to_list(blocks, 0, nb, eb, None);
                let ck = xa_air_usv_check(blist, hnm, pidx, ivp, ivx, sar0, c, valtbl, xa_air_blk_params(blocks[0]));
                if (ck.is_none() ||
                    (!(al_truthy(&(xa_air_usv_no_ovf_p(blocks, blkidx, al_vec_ref(blocks, h), eblk, earg_idx, nth(3, ck), nth(4, ck), nth(6, ck), nth(5, ck), c))))) ||
                    (!(al_truthy(&(xa_air_usv_ops_free_p(xa_air_blk_insts_args_all(eblk), ivp, nth(0, ck), nth(1, ck), nth(2, ck))))))) {
                    xa_air_usv_try_params(blocks, h, nb, hnm, tail(ps), al_wrap((pidx + 1)), hi, blkidx, valtbl)
                } else {
                    let b0_b = xa_air_opt_loop_fresh_blk("lv_ub", "", 0, valtbl, HashMap::new());
                    let b0_u = xa_air_opt_loop_fresh_blk("lv_u0", "", 0, valtbl, map_put(HashMap::new(), b0_b, true));
                    let tk1 = map_put(map_put(HashMap::new(), b0_b, true), b0_u, true);
                    let init_op = nth(pidx, edps);
                    let i0 = xa_air_mk_inst(vec![vec![b0_b, "i64"]], "l.val.bits", vec![init_op], None, None, None);
                    let i1 = xa_air_mk_inst(
                        vec![vec![b0_u, "i64"]],
                        "l.sar",
                        vec![vec![sym("var"), b0_b], vec![sym("imm-i"), 3]],
                        None,
                        None,
                        None
                    );
                    let lspec = nth(4, ck);
                    let lm_r = if al_eq(head(lspec), sym("imm")) {
                        vec![vec![sym("imm-i"), nth(1, lspec)], vec![i0, i1]]
                    } else {
                        {
                            let lb = xa_air_opt_loop_fresh_blk("lv_lb", "", 0, valtbl, tk1);
                            let lu = xa_air_opt_loop_fresh_blk("lv_lu", "", 0, valtbl, map_put(tk1, lb, true));
                            vec![
                                vec![sym("var"), lu],
                                vec![
                                    i0,
                                    i1,
                                    xa_air_mk_inst(
                                        vec![vec![lb, "i64"]],
                                        "l.val.bits",
                                        vec![vec![sym("var"), nth(1, lspec)]],
                                        None,
                                        None,
                                        None
                                    ),
                                    xa_air_mk_inst(
                                        vec![vec![lu, "i64"]],
                                        "l.sar",
                                        vec![vec![sym("var"), lb], vec![sym("imm-i"), 3]],
                                        None,
                                        None,
                                        None
                                    )
                                ]
                            ]
                        }
                    };
                    let etm = xa_air_blk_term(eblk);
                    let etas = xa_word_ziv_list_set(
                        xa_air_term_args(etm),
                        earg_idx,
                        vec![sym("blk-ref"), hnm, xa_word_ziv_list_set(edps, pidx, vec![sym("var"), b0_u], None)],
                        None
                    );
                    let neblk = xa_air_mk_blk(
                        eb,
                        xa_air_blk_name(eblk),
                        xa_air_blk_params(eblk),
                        xa_air_list_to_vec(
                            append(
                                reverse(xa_air_opt_gvn_prefix(xa_air_blk_insts(eblk), 0, xa_air_blk_insts(eblk).len(), None)),
                                nth(1, lm_r)
                            )
                        ),
                        xa_air_mk_term(xa_air_term_op(etm), etas, xa_air_term_src(etm), xa_air_term_attrs(etm)),
                        xa_air_blk_attrs(eblk)
                    );
                    let rblks = xa_air_usv_rw_blks(blist, hnm, pidx, sar0, (c >> 3), nth(3, ck), nth(0, lm_r), nth(5, ck), nth(6, ck), nth(0, ck), nth(1, ck), nth(2, ck), None);
                    xa_air_usv_repack_blks(rblks, eb, neblk, 0, nb, None)
                }
            }
        }
    }
}

// local
fn xa_air_usv_vec_to_list(blocks: Vec<Val>, i: i64, nb: i64, skip: i64, acc: Val) -> Val {
    if (i >= nb) {
        reverse(acc)
    } else {
        xa_air_usv_vec_to_list(blocks, al_wrap((i + 1)), nb, skip, (if (i == skip) { acc } else { cons(al_vec_ref(blocks, i), acc) }))
    }
}

// local
fn xa_air_usv_repack_blks(rblks: Val, eb: i64, neblk: Val, i: i64, nb: i64, acc: Val) -> Val {
    if (i >= nb) {
        xa_air_list_to_vec(reverse(acc))
    } else if (i == eb) {
        xa_air_usv_repack_blks(rblks, eb, neblk, al_wrap((i + 1)), nb, cons(neblk, acc))
    } else {
        xa_air_usv_repack_blks(tail(rblks), eb, neblk, al_wrap((i + 1)), nb, cons(head(rblks), acc))
    }
}

// local
fn xa_air_blk_insts_args_all(blk: Val) -> Val {
    xa_air_usv_insts_args_loop(xa_air_blk_insts(blk), 0, xa_air_blk_insts(blk).len(), None)
}

// local
fn xa_air_usv_insts_args_loop(insts: Vec<Val>, i: i64, n: i64, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        xa_air_usv_insts_args_loop(insts, al_wrap((i + 1)), n, xa_rev_prepend(xa_air_inst_args(al_vec_ref(insts, i)), acc))
    }
}

/// Public entry: Post-DCE raw-IV unboxing for BCE fast-clone loop headers with hoisted `lv_s* = (l.sar iv 3)`.
pub fn xa_air_opt_unbox_sar_fn(fn_: Val) -> Val {
    if (!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) {
        fn_
    } else {
        let blocks = xa_air_fn_blocks(fn_);
        let nb = blocks.len();
        let blkidx = xa_air_fn_blkidx(fn_);
        let vt = xa_air_fn_valtbl(fn_);
        let nb2 = xa_air_usv_scan_hdrs(blocks, 0, nb, blkidx, vt);
        if nb2.is_none() {
            fn_
        } else {
            xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(fn_, nb2))
        }
    }
}

// local
fn xa_air_usv_scan_hdrs(blocks: Vec<Val>, b: i64, nb: i64, blkidx: Val, vt: Val) -> Val {
    if (b >= nb) {
        None
    } else {
        let blk = al_vec_ref(blocks, b);
        let hit = if al_truthy(&(xa_air_opt_licm_tag_p(xa_air_blk_attrs(blk), "loop-header"))) {
            xa_air_usv_try_hdr(blocks, b, nb, blkidx, vt)
        } else {
            None
        };
        if (!hit.is_none()) {
            hit
        } else {
            xa_air_usv_scan_hdrs(blocks, al_wrap((b + 1)), nb, blkidx, vt)
        }
    }
}

/// True when no block outside `bset` uses any variable in `dset` (traverses `var`, `blk-ref`, and `sw-arm`).
pub fn xa_air_sbb_no_escape_p(blocks: Vec<Val>, b: i64, nb: i64, bset: Val, dset: Val) -> Val {
    if (b >= nb) {
        true
    } else if bset.contains_key(b) {
        xa_air_sbb_no_escape_p(blocks, al_wrap((b + 1)), nb, bset, dset)
    } else {
        let blk = al_vec_ref(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let tm = xa_air_blk_term(blk);
        if (al_truthy(&(xa_air_sbb_insts_uses_any_p(insts, 0, insts.len(), dset))) ||
            ((!tm.is_none()) && al_truthy(&(xa_air_sbb_ops_uses_any_p(xa_air_term_args(tm), dset))))) {
            None
        } else {
            xa_air_sbb_no_escape_p(blocks, al_wrap((b + 1)), nb, bset, dset)
        }
    }
}

// local
fn xa_air_sbb_ops_uses_any_p(as_: Val, dset: Val) -> Val {
    if as_.is_none() {
        None
    } else if (al_eq(xa_air_v_op_tag(head(as_)), sym("var")) &&
        dset.contains_key(xa_air_v_op_arg1(head(as_)))) {
        true
    } else if (al_eq(xa_air_v_op_tag(head(as_)), sym("blk-ref")) &&
        al_truthy(&(xa_air_opt_shl3_any_watched_flat_p(xa_air_v_op_arg2(head(as_)), dset)))) {
        true
    } else if (al_eq(xa_air_v_op_tag(head(as_)), sym("sw-arm")) &&
        al_truthy(&({
            let bref = xa_air_v_op_arg2(head(as_));
            if (!(al_eq(xa_air_v_op_tag(bref), sym("blk-ref")))) {
                true
            } else {
                xa_air_opt_shl3_any_watched_flat_p(xa_air_v_op_arg2(bref), dset)
            }
        }))) {
        true
    } else {
        xa_air_sbb_ops_uses_any_p(tail(as_), dset)
    }
}

pub fn xa_air_sbb_insts_uses_any_p(insts: Vec<Val>, i: i64, n: i64, dset: Val) -> Val {
    if (i >= n) {
        None
    } else if al_truthy(&(xa_air_sbb_ops_uses_any_p(xa_air_inst_args(al_vec_ref(insts, i)), dset))) {
        true
    } else {
        xa_air_sbb_insts_uses_any_p(insts, al_wrap((i + 1)), n, dset)
    }
}

/// Count distinct `(data sym)` LUTs among optional `dconst` moves in `us`.
pub fn xa_air_opt_licm_cnt_opt_dconst(us: Val, opt: Val, seen: Val) -> i64 {
    if us.is_none() {
        seen.len()
    } else {
        let ins = head(us);
        let ds = xa_air_inst_dsts(ins);
        let dn = (if pairp(ds) { nth(0, head(ds)) } else { None });
        xa_air_opt_licm_cnt_opt_dconst(tail(us), opt, if ((!dn.is_none()) && opt.contains_key(dn) && al_truthy(&(xa_air_opt_licm_dconst_p(ins)))) {
            map_put(seen, xa_air_v_op_arg1(head(xa_air_inst_args(ins))), true)
        } else {
            seen
        })
    }
}

/// Drop optional `dconst` instructions when a safepoint-bearing loop has > 2 distinct LUTs.
pub fn xa_air_opt_licm_drop_opt_dconst(us: Val, opt: Val, dropped: Val, acc: Val) -> Val {
    if us.is_none() {
        reverse(acc)
    } else {
        let ins = head(us);
        let dn = nth(0, head(xa_air_inst_dsts(ins)));
        let drop = al_or(
            (if opt.contains_key(dn) { xa_air_opt_licm_dconst_p(ins) } else { None }),
            || xa_air_opt_licm_uses_dropped_p(ins, dropped)
        );
        xa_air_opt_licm_drop_opt_dconst(tail(us), opt, (if al_truthy(&(drop)) { map_put(dropped, dn, true) } else { dropped }), (if al_truthy(&(drop)) { acc } else { cons(ins, acc) }))
    }
}

/// Depth-0 leaf `(l.sar opnd (i 3))` rewrite: `(i K)`, `(l.shl x 3)` when `fits60(x)`, `(l.shl x K)` when `uw+K <= 63`,
/// or safe constant `l.add`/`l.sub` of `(l.shl x 3)` (`uw <= 55`, `|K| <= 2^20`, `(K & 7) == 0`).
// local
fn xa_air_s3_try_op0(opnd: Val, def_m: Val, uw_m: Val, valtbl: Val) -> Val {
    if al_eq(xa_air_v_op_tag(opnd), sym("imm-i")) {
        let k = xa_air_v_op_arg1(opnd);
        if al_truthy(&(xa_air_s3_fixnum_p(k))) {
            vec![sym("imm"), (k >> 3)]
        } else {
            None
        }
    } else if al_eq(xa_air_v_op_tag(opnd), sym("var")) {
        let v = xa_air_v_op_arg1(opnd);
        let r0 = xa_air_s3_try_rw(v, def_m, uw_m, valtbl);
        if (!r0.is_none()) {
            r0
        } else {
            let ins = def_m.get(v);
            if ins.is_none() {
                None
            } else {
                let op = xa_air_inst_op(ins).to_string();
                let as_ = xa_air_inst_args(ins);
                if (((op == "l.add") || (op == "l.sub")) &&
                    pairp(as_) &&
                    pairp(tail(as_)) &&
                    tail(tail(as_)).is_none() &&
                    al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
                    al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
                    al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_))))) &&
                    ((xa_air_v_op_arg1(nth(1, as_)) & 7) == 0) &&
                    (xa_air_v_op_arg1(nth(1, as_)) >= -1048576) &&
                    (xa_air_v_op_arg1(nth(1, as_)) <= 1048576)) {
                    let x = xa_air_s3_shl3_fit(xa_air_v_op_arg1(nth(0, as_)), def_m, uw_m, valtbl);
                    let ux = (if x.is_none() { None } else { uw_m.get(x) });
                    if ((!ux.is_none()) && (ux <= 55)) {
                        vec![sym("bw"), op, vec![sym("copy"), x], vec![sym("imm"), (xa_air_v_op_arg1(nth(1, as_)) >> 3)]]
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

// local
fn xa_air_s3_try_op1(opnd: Val, def_m: Val, uw_m: Val, valtbl: Val) -> Val {
    let r0 = xa_air_s3_try_op0(opnd, def_m, uw_m, valtbl);
    if (!r0.is_none()) {
        r0
    } else if (!(al_eq(xa_air_v_op_tag(opnd), sym("var")))) {
        None
    } else {
        let ins = def_m.get(xa_air_v_op_arg1(opnd));
        if ins.is_none() {
            None
        } else {
            let op = xa_air_inst_op(ins).to_string();
            let as_ = xa_air_inst_args(ins);
            if (((op == "l.or") || (op == "l.and") || (op == "l.xor")) &&
                pairp(as_) &&
                pairp(tail(as_)) &&
                tail(tail(as_)).is_none()) {
                let ra = xa_air_s3_try_op0(nth(0, as_), def_m, uw_m, valtbl);
                if ra.is_none() {
                    None
                } else {
                    let rb = xa_air_s3_try_op0(nth(1, as_), def_m, uw_m, valtbl);
                    if rb.is_none() {
                        None
                    } else {
                        vec![sym("bw"), op, ra, rb]
                    }
                }
            } else {
                None
            }
        }
    }
}

/// Depth-2 non-recursive `(l.sar opnd (i 3))` rewriter.
pub fn xa_air_s3_try_op(opnd: Val, def_m: Val, uw_m: Val, valtbl: Val, depth: i64) -> Val {
    let r0 = if (depth <= 1) {
        xa_air_s3_try_op1(opnd, def_m, uw_m, valtbl)
    } else {
        xa_air_s3_try_op0(opnd, def_m, uw_m, valtbl)
    };
    if ((!r0.is_none()) || (depth <= 1) || (!(al_eq(xa_air_v_op_tag(opnd), sym("var"))))) {
        r0
    } else {
        let ins = def_m.get(xa_air_v_op_arg1(opnd));
        if ins.is_none() {
            None
        } else {
            let op = xa_air_inst_op(ins).to_string();
            let as_ = xa_air_inst_args(ins);
            if (((op == "l.or") || (op == "l.and") || (op == "l.xor")) &&
                pairp(as_) &&
                pairp(tail(as_)) &&
                tail(tail(as_)).is_none()) {
                let ra = xa_air_s3_try_op1(nth(0, as_), def_m, uw_m, valtbl);
                if ra.is_none() {
                    None
                } else {
                    let rb = xa_air_s3_try_op1(nth(1, as_), def_m, uw_m, valtbl);
                    if rb.is_none() {
                        None
                    } else {
                        vec![sym("bw"), op, ra, rb]
                    }
                }
            } else {
                None
            }
        }
    }
}

/// Non-recursive depth-2 emitter for rewritten `(l.sar _ 3)` operand `r`.
// local
fn xa_air_s3_emit_r0(r: Val, pfx: Val, valtbl: Val, taken: Val, acc: Val) -> Val {
    if al_eq(head(r), sym("copy")) {
        vec![vec![sym("var"), nth(1, r)], acc, taken]
    } else if al_eq(head(r), sym("imm")) {
        vec![vec![sym("imm-i"), nth(1, r)], acc, taken]
    } else if al_eq(head(r), sym("shl")) {
        let t0 = xa_air_opt_loop_fresh_blk(pfx, "_s", 0, valtbl, taken);
        let i0 = xa_air_mk_inst(
            vec![vec![t0, "i64"]],
            "l.shl",
            vec![vec![sym("var"), nth(1, r)], vec![sym("imm-i"), nth(2, r)]],
            None,
            None,
            None
        );
        vec![vec![sym("var"), t0], cons(i0, acc), map_put(taken, t0, true)]
    } else {
        None
    }
}

// local
fn xa_air_s3_emit_r1(r: Val, pfx: Val, valtbl: Val, taken: Val, acc: Val) -> Val {
    if (!(al_eq(head(r), sym("bw")))) {
        xa_air_s3_emit_r0(r, pfx, valtbl, taken, acc)
    } else {
        let ea = xa_air_s3_emit_r0(nth(2, r), concat(pfx, "l"), valtbl, taken, acc);
        let eb = xa_air_s3_emit_r0(nth(3, r), concat(pfx, "r"), valtbl, nth(2, ea), nth(1, ea));
        let t0 = xa_air_opt_loop_fresh_blk(pfx, "_b", 0, valtbl, nth(2, eb));
        let i0 = xa_air_mk_inst(vec![vec![t0, "i64"]], nth(1, r), vec![nth(0, ea), nth(0, eb)], None, None, None);
        vec![vec![sym("var"), t0], cons(i0, nth(1, eb)), map_put(nth(2, eb), t0, true)]
    }
}

pub fn xa_air_s3_emit_r(r: Val, pfx: Val, valtbl: Val, taken: Val, acc: Val) -> Val {
    if (!(al_eq(head(r), sym("bw")))) {
        xa_air_s3_emit_r0(r, pfx, valtbl, taken, acc)
    } else {
        let ea = xa_air_s3_emit_r1(nth(2, r), concat(pfx, "l"), valtbl, taken, acc);
        let eb = xa_air_s3_emit_r1(nth(3, r), concat(pfx, "r"), valtbl, nth(2, ea), nth(1, ea));
        let t0 = xa_air_opt_loop_fresh_blk(pfx, "_b", 0, valtbl, nth(2, eb));
        let i0 = xa_air_mk_inst(vec![vec![t0, "i64"]], nth(1, r), vec![nth(0, ea), nth(0, eb)], None, None, None);
        vec![vec![sym("var"), t0], cons(i0, nth(1, eb)), map_put(nth(2, eb), t0, true)]
    }
}

/// Non-recursive depth-2 `shl 3`-cancelled operand tree builder & emitter for `xa-air-s3-try-cmp`.
// local
fn xa_air_s3_cmp_tree0(v: Val, def_m: Val, uw_m: Val, valtbl: Val) -> Val {
    let s0 = xa_air_s3_shl3_fit(v, def_m, uw_m, valtbl);
    if (!s0.is_none()) {
        vec![sym("var"), s0]
    } else {
        None
    }
}

// local
fn xa_air_s3_cmp_tree1(v: Val, def_m: Val, uw_m: Val, valtbl: Val) -> Val {
    let s0 = xa_air_s3_cmp_tree0(v, def_m, uw_m, valtbl);
    if (!s0.is_none()) {
        s0
    } else {
        let ins = def_m.get(v);
        if ins.is_none() {
            None
        } else {
            let op = xa_air_inst_op(ins).to_string();
            let as_ = xa_air_inst_args(ins);
            if (((op == "l.or") || (op == "l.and") || (op == "l.xor")) &&
                pairp(as_) &&
                pairp(tail(as_)) &&
                tail(tail(as_)).is_none() &&
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var"))) {
                let ra = xa_air_s3_cmp_tree0(xa_air_v_op_arg1(nth(0, as_)), def_m, uw_m, valtbl);
                if ra.is_none() {
                    None
                } else {
                    let rb = xa_air_s3_cmp_tree0(xa_air_v_op_arg1(nth(1, as_)), def_m, uw_m, valtbl);
                    if rb.is_none() {
                        None
                    } else {
                        vec![sym("bw"), op, ra, rb]
                    }
                }
            } else {
                None
            }
        }
    }
}

// local
fn xa_air_s3_cmp_tree(v: Val, def_m: Val, uw_m: Val, valtbl: Val, depth: i64) -> Val {
    let s0 = if (depth <= 1) {
        xa_air_s3_cmp_tree1(v, def_m, uw_m, valtbl)
    } else {
        xa_air_s3_cmp_tree0(v, def_m, uw_m, valtbl)
    };
    if ((!s0.is_none()) || (depth <= 1)) {
        s0
    } else {
        let ins = def_m.get(v);
        if ins.is_none() {
            None
        } else {
            let op = xa_air_inst_op(ins).to_string();
            let as_ = xa_air_inst_args(ins);
            if (((op == "l.or") || (op == "l.and") || (op == "l.xor")) &&
                pairp(as_) &&
                pairp(tail(as_)) &&
                tail(tail(as_)).is_none() &&
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var"))) {
                let ra = xa_air_s3_cmp_tree1(xa_air_v_op_arg1(nth(0, as_)), def_m, uw_m, valtbl);
                if ra.is_none() {
                    None
                } else {
                    let rb = xa_air_s3_cmp_tree1(xa_air_v_op_arg1(nth(1, as_)), def_m, uw_m, valtbl);
                    if rb.is_none() {
                        None
                    } else {
                        vec![sym("bw"), op, ra, rb]
                    }
                }
            } else {
                None
            }
        }
    }
}

// local
fn xa_air_s3_emit_ct1(ct: Val, pfx: Val, valtbl: Val, taken: Val, acc: Val) -> Val {
    if al_eq(head(ct), sym("var")) {
        vec![ct, acc, taken]
    } else {
        let t0 = xa_air_opt_loop_fresh_blk(pfx, "_c", 0, valtbl, taken);
        let i0 = xa_air_mk_inst(vec![vec![t0, "i64"]], nth(1, ct), vec![nth(2, ct), nth(3, ct)], None, None, None);
        vec![vec![sym("var"), t0], cons(i0, acc), map_put(taken, t0, true)]
    }
}

// local
fn xa_air_s3_emit_ct(ct: Val, pfx: Val, valtbl: Val, taken: Val, acc: Val) -> Val {
    if al_eq(head(ct), sym("var")) {
        vec![ct, acc, taken]
    } else {
        let ea = xa_air_s3_emit_ct1(nth(2, ct), concat(pfx, "l"), valtbl, taken, acc);
        let eb = xa_air_s3_emit_ct1(nth(3, ct), concat(pfx, "r"), valtbl, nth(2, ea), nth(1, ea));
        let t0 = xa_air_opt_loop_fresh_blk(pfx, "_c", 0, valtbl, nth(2, eb));
        let i0 = xa_air_mk_inst(vec![vec![t0, "i64"]], nth(1, ct), vec![nth(0, ea), nth(0, eb)], None, None, None);
        vec![vec![sym("var"), t0], cons(i0, nth(1, eb)), map_put(nth(2, eb), t0, true)]
    }
}

/// Try bit-exact `shl 3` cancellation on a `b1` comparison `(l.eq/ne/lt/le/gt/ge a b)`.
pub fn xa_air_s3_try_cmp(ins: Val, op: Val, ds: Val, as_: Val, def_m: Val, uw_m: Val, valtbl: Val, pfx: Val, taken: Val, acc: Val) -> Val {
    if (!(al_truthy(&(xa_air_s3_cmp_op_p(op))) &&
        pairp(ds) &&
        tail(ds).is_none() &&
        (xa_air_v_param_type(head(ds)).to_string() == "b1") &&
        pairp(as_) &&
        pairp(tail(as_)) &&
        tail(tail(as_)).is_none())) {
        None
    } else {
        let a0 = nth(0, as_);
        let a1 = nth(1, as_);
        let t0 = xa_air_v_op_tag(a0);
        let t1 = xa_air_v_op_tag(a1);
        let s0 = if al_eq(t0, sym("var")) {
            xa_air_s3_shl3_fit(xa_air_v_op_arg1(a0), def_m, uw_m, valtbl)
        } else {
            None
        };
        let s1 = if al_eq(t1, sym("var")) {
            xa_air_s3_shl3_fit(xa_air_v_op_arg1(a1), def_m, uw_m, valtbl)
        } else {
            None
        };
        if ((!s0.is_none()) && (!s1.is_none())) {
            vec![
                cons(
                    xa_air_mk_inst(
                        ds,
                        op,
                        vec![vec![sym("var"), s0], vec![sym("var"), s1]],
                        xa_air_inst_facts(ins),
                        xa_air_inst_src(ins),
                        None
                    ),
                    acc
                ),
                taken
            ]
        } else if ((!s0.is_none()) &&
            al_eq(t1, sym("imm-i")) &&
            al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(a1)))) &&
            ((xa_air_v_op_arg1(a1) & 7) == 0)) {
            vec![
                cons(
                    xa_air_mk_inst(
                        ds,
                        op,
                        vec![vec![sym("var"), s0], vec![sym("imm-i"), (xa_air_v_op_arg1(a1) >> 3)]],
                        xa_air_inst_facts(ins),
                        xa_air_inst_src(ins),
                        None
                    ),
                    acc
                ),
                taken
            ]
        } else if ((!s1.is_none()) &&
            al_eq(t0, sym("imm-i")) &&
            al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(a0)))) &&
            ((xa_air_v_op_arg1(a0) & 7) == 0)) {
            vec![
                cons(
                    xa_air_mk_inst(
                        ds,
                        op,
                        vec![vec![sym("imm-i"), (xa_air_v_op_arg1(a0) >> 3)], vec![sym("var"), s1]],
                        xa_air_inst_facts(ins),
                        xa_air_inst_src(ins),
                        None
                    ),
                    acc
                ),
                taken
            ]
        } else if (al_eq(t0, sym("var")) &&
            al_eq(t1, sym("imm-i")) &&
            al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(a1)))) &&
            (xa_air_v_op_arg1(a1) >= 0) &&
            ((xa_air_v_op_arg1(a1) & 7) == 0)) {
            let ap = xa_air_s3_and_shl3(xa_air_v_op_arg1(a0), def_m);
            if (!ap.is_none()) {
                let ta = xa_air_opt_loop_fresh_blk(pfx, "_m", 0, valtbl, taken);
                let ia = xa_air_mk_inst(
                    vec![vec![ta, "i64"]],
                    "l.and",
                    vec![vec![sym("var"), head(ap)], vec![sym("imm-i"), tail(ap)]],
                    None,
                    None,
                    None
                );
                let ic = xa_air_mk_inst(
                    ds,
                    op,
                    vec![vec![sym("var"), ta], vec![sym("imm-i"), (xa_air_v_op_arg1(a1) >> 3)]],
                    xa_air_inst_facts(ins),
                    xa_air_inst_src(ins),
                    None
                );
                vec![cons(ic, cons(ia, acc)), map_put(taken, ta, true)]
            } else {
                let ct = xa_air_s3_cmp_tree(xa_air_v_op_arg1(a0), def_m, uw_m, valtbl, 2);
                if ct.is_none() {
                    None
                } else {
                    let ec = xa_air_s3_emit_ct(ct, pfx, valtbl, taken, acc);
                    let ic = xa_air_mk_inst(
                        ds,
                        op,
                        vec![nth(0, ec), vec![sym("imm-i"), (xa_air_v_op_arg1(a1) >> 3)]],
                        xa_air_inst_facts(ins),
                        xa_air_inst_src(ins),
                        None
                    );
                    vec![cons(ic, nth(1, ec)), nth(2, ec)]
                }
            }
        } else {
            None
        }
    }
}

/// Map every proven immutable object-length load `(l.load i64 base 3/6)` (guaranteed `0 <= len < 2^56`) to its defining block index `b`.
pub fn xa_air_bp_objlen_def_blk(blocks: Vec<Val>, b: i64, nb: i64, valtbl: Val, m: Val) -> Val {
    if (b >= nb) {
        m
    } else {
        let insts = xa_air_blk_insts(al_vec_ref(blocks, b));
        xa_air_bp_objlen_def_blk(blocks, al_wrap((b + 1)), nb, valtbl, xa_air_bp_objlen_insts(insts, 0, insts.len(), b, valtbl, m))
    }
}

// local
fn xa_air_bp_objlen_insts(insts: Vec<Val>, i: i64, n: i64, b: i64, valtbl: Val, m: Val) -> Val {
    if (i >= n) {
        m
    } else {
        let ins = al_vec_ref(insts, i);
        let ds = xa_air_inst_dsts(ins);
        let as_ = xa_air_inst_args(ins);
        let ok = if (xa_air_inst_op(ins).to_string() == "l.load") {
            if pairp(ds) {
                if tail(ds).is_none() {
                    if (xa_air_v_param_type(head(ds)).to_string() == "i64") {
                        xa_air_opt_licm_vec_len_args_p(as_, valtbl)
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
        };
        xa_air_bp_objlen_insts(insts, al_wrap((i + 1)), n, b, valtbl, (if al_truthy(&(ok)) { map_put(m, xa_air_v_dst_name(head(ds)), b) } else { m }))
    }
}

/// Match single-pred `B2` with no params and exactly `(x2 = l.add x K; c2 = l.ult x2 ln; br c2 B3 Trap)` (`1 <= K <= 16`).
// local
fn xa_air_bp_match_b2(blk: Val, x: Val, ln: Val, trap: Val) -> Val {
    let ps = xa_air_blk_params(blk);
    let insts = xa_air_blk_insts(blk);
    let tm = xa_air_blk_term(blk);
    if (pairp(ps) ||
        (!(insts.len() == 2)) ||
        tm.is_none() ||
        (!(xa_air_term_op(tm).to_string() == "br"))) {
        None
    } else {
        let i0 = insts[0];
        let i1 = insts[1];
        let d0 = xa_air_inst_dsts(i0);
        let d1 = xa_air_inst_dsts(i1);
        let a0 = xa_air_inst_args(i0);
        let a1 = xa_air_inst_args(i1);
        let tas = xa_air_term_args(tm);
        if ((xa_air_inst_op(i0).to_string() == "l.add") &&
            pairp(d0) &&
            tail(d0).is_none() &&
            (xa_list_len(a0) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, a0)), sym("var")) &&
            (xa_air_v_op_arg1(nth(0, a0)) == x) &&
            al_eq(xa_air_v_op_tag(nth(1, a0)), sym("imm-i")) &&
            al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, a0))))) &&
            (xa_air_v_op_arg1(nth(1, a0)) >= 1) &&
            (xa_air_v_op_arg1(nth(1, a0)) <= 16) &&
            (xa_air_inst_op(i1).to_string() == "l.ult") &&
            pairp(d1) &&
            tail(d1).is_none() &&
            (xa_list_len(a1) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, a1)), sym("var")) &&
            (xa_air_v_op_arg1(nth(0, a1)) == xa_air_v_dst_name(head(d0))) &&
            al_eq(xa_air_v_op_tag(nth(1, a1)), sym("var")) &&
            (xa_air_v_op_arg1(nth(1, a1)) == ln) &&
            (xa_list_len(tas) == 3) &&
            al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var")) &&
            (xa_air_v_op_arg1(nth(0, tas)) == xa_air_v_dst_name(head(d1))) &&
            al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref")) &&
            (xa_air_v_op_arg2(nth(1, tas))).is_none() &&
            al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref")) &&
            (xa_air_v_op_arg2(nth(2, tas))).is_none() &&
            (xa_air_v_op_arg1(nth(2, tas)) == trap)) {
            vec![
                xa_air_v_op_arg1(nth(1, a0)),
                xa_air_v_dst_name(head(d0)),
                xa_air_v_dst_name(head(d1)),
                xa_air_v_op_arg1(nth(1, tas))
            ]
        } else {
            None
        }
    }
}

/// Insert forward-ordered `extras` (`(list ge dm lm)`) right after `ln`'s definition inside `insts`.
// local
fn xa_air_bp_ins_after(insts: Vec<Val>, i: i64, n: i64, ln: Val, extras: Val, acc: Val) -> Val {
    if (i >= n) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let ins = al_vec_ref(insts, i);
        let ds = xa_air_inst_dsts(ins);
        let hit = (pairp(ds) && (tail(ds).is_none() && (xa_air_v_dst_name(head(ds)) == ln)));
        xa_air_bp_ins_after(insts, al_wrap((i + 1)), n, ln, extras, (if al_truthy(&(hit)) { xa_rev_prepend(extras, cons(ins, acc)) } else { cons(ins, acc) }))
    }
}

/// Merge `(x <u len) && (x+K <u len)` same-trap checks (`len` from proven object-length load) into `(x <u max(len-K,0))`.
// local
fn xa_air_bp_scan(blocks: Vec<Val>, b: i64, nb: i64, blkidx: Val, pred_cnt: Val, len_m: Val, valtbl: Val, taken: Val, lim_m: Val, ins_m: Val, edits: Val, chg: Val) -> Val {
    if (b >= nb) {
        vec![edits, ins_m, chg]
    } else {
        let blk = al_vec_ref(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let n = insts.len();
        let tm = xa_air_blk_term(blk);
        if ((n < 1) || tm.is_none() || (!(xa_air_term_op(tm).to_string() == "br"))) {
            xa_air_bp_scan(blocks, al_wrap((b + 1)), nb, blkidx, pred_cnt, len_m, valtbl, taken, lim_m, ins_m, edits, chg)
        } else {
            let last = al_vec_ref(insts, al_wrap((n - 1)));
            let ld = xa_air_inst_dsts(last);
            let la = xa_air_inst_args(last);
            let tas = xa_air_term_args(tm);
            let ok1 = (
                (xa_air_inst_op(last).to_string() == "l.ult") &&
                (
                    pairp(ld) &&
                    (
                        tail(ld).is_none() &&
                        (
                            (xa_list_len(la) == 2) &&
                            (
                                al_eq(xa_air_v_op_tag(nth(0, la)), sym("var")) &&
                                (
                                    al_eq(xa_air_v_op_tag(nth(1, la)), sym("var")) &&
                                    (
                                        len_m.contains_key(xa_air_v_op_arg1(nth(1, la))) &&
                                        (
                                            (xa_list_len(tas) == 3) &&
                                            (
                                                al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var")) &&
                                                (
                                                    (xa_air_v_op_arg1(nth(0, tas)) == xa_air_v_dst_name(head(ld))) &&
                                                    (
                                                        al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref")) &&
                                                        (
                                                            (xa_air_v_op_arg2(nth(1, tas))).is_none() &&
                                                            (
                                                                al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref")) &&
                                                                (xa_air_v_op_arg2(nth(2, tas))).is_none()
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
            let b2id = (if al_truthy(&(ok1)) { blkidx.get(xa_air_v_op_arg1(nth(1, tas))) } else { None });
            let x = (if al_truthy(&(ok1)) { xa_air_v_op_arg1(nth(0, la)) } else { None });
            let ln = (if al_truthy(&(ok1)) { xa_air_v_op_arg1(nth(1, la)) } else { None });
            let trap = (if al_truthy(&(ok1)) { xa_air_v_op_arg1(nth(2, tas)) } else { None });
            let m2 = if ((!b2id.is_none()) && (!(b2id == b)) && (pred_cnt.get(b2id) == 1)) {
                xa_air_bp_match_b2(al_vec_ref(blocks, b2id), x, ln, trap)
            } else {
                None
            };
            if (m2.is_none() ||
                (!(al_truthy(&(xa_air_sbb_no_escape_p(blocks, 0, nb, map_put(HashMap::new(), b2id, true), map_put(map_put(HashMap::new(), nth(1, m2), true), nth(2, m2), true))))))) {
                xa_air_bp_scan(blocks, al_wrap((b + 1)), nb, blkidx, pred_cnt, len_m, valtbl, taken, lim_m, ins_m, edits, chg)
            } else {
                let k = nth(0, m2);
                let b3nm = nth(3, m2);
                let lkey = concat(ln, ":", number_to_string(k));
                let hit = lim_m.get(lkey);
                let lm_nm = if (!hit.is_none()) {
                    hit
                } else {
                    xa_air_opt_loop_fresh_blk(concat("_bpl_", ln, "_"), "", k, valtbl, taken)
                };
                let ge_nm = if (!hit.is_none()) {
                    None
                } else {
                    xa_air_opt_loop_fresh_blk(concat("_bpg_", ln, "_"), "", k, valtbl, map_put(taken, lm_nm, true))
                };
                let dm_nm = if (!hit.is_none()) {
                    None
                } else {
                    xa_air_opt_loop_fresh_blk(
                        concat("_bpd_", ln, "_"),
                        "",
                        k,
                        valtbl,
                        map_put(map_put(taken, lm_nm, true), ge_nm, true)
                    )
                };
                let tk0 = if (!hit.is_none()) {
                    taken
                } else {
                    map_put(map_put(map_put(taken, lm_nm, true), ge_nm, true), dm_nm, true)
                };
                let nc_nm = xa_air_opt_loop_fresh_blk(concat("_bpc_", number_to_string(b), "_"), "", k, valtbl, tk0);
                let tk1 = map_put(tk0, nc_nm, true);
                let ex = if (!hit.is_none()) {
                    None
                } else {
                    vec![
                        xa_air_mk_inst(
                            vec![vec![ge_nm, "b1"]],
                            "l.uge",
                            vec![vec![sym("var"), ln], vec![sym("imm-i"), k]],
                            None,
                            None,
                            None
                        ),
                        xa_air_mk_inst(
                            vec![vec![dm_nm, "i64"]],
                            "l.sub",
                            vec![vec![sym("var"), ln], vec![sym("imm-i"), k]],
                            None,
                            None,
                            None
                        ),
                        xa_air_mk_inst(
                            vec![vec![lm_nm, "i64"]],
                            "l.select",
                            vec![vec![sym("var"), ge_nm], vec![sym("var"), dm_nm], vec![sym("imm-i"), 0]],
                            None,
                            None,
                            None
                        )
                    ]
                };
                let db = len_m.get(ln);
                let ins_m1 = (if ex.is_none() { ins_m } else { map_put(ins_m, db, cons(cons(ln, ex), ins_m.get(db))) });
                let nlast = xa_air_mk_inst(
                    vec![vec![nc_nm, "b1"]],
                    "l.ult",
                    vec![vec![sym("var"), x], vec![sym("var"), lm_nm]],
                    xa_air_inst_facts(last),
                    xa_air_inst_src(last),
                    xa_air_inst_attrs(last)
                );
                let ninsts = xa_air_list_to_vec(reverse(cons(nlast, xa_air_opt_gvn_prefix(insts, 0, al_wrap((n - 1)), None))));
                let ntm = xa_air_mk_term(
                    "br",
                    vec![vec![sym("var"), nc_nm], vec![sym("blk-ref"), b3nm, None], nth(2, tas)],
                    xa_air_term_src(tm),
                    xa_air_term_attrs(tm)
                );
                let nblk = xa_air_mk_blk(b, xa_air_blk_name(blk), xa_air_blk_params(blk), ninsts, ntm, xa_air_blk_attrs(blk));
                xa_air_bp_scan(blocks, al_wrap((b + 1)), nb, blkidx, pred_cnt, len_m, valtbl, tk1, (if hit.is_none() { map_put(lim_m, lkey, lm_nm) } else { lim_m }), ins_m1, map_put(edits, b, nblk), true)
            }
        }
    }
}

pub fn xa_air_bp_apply_ins(insts: Val, pairs: Val) -> Val {
    if pairs.is_none() {
        insts
    } else {
        xa_air_bp_apply_ins(xa_air_bp_ins_after(insts, 0, insts.len(), head(head(pairs)), tail(head(pairs)), None), tail(pairs))
    }
}

// local
fn xa_air_bp_merge(blocks: Vec<Val>, b: i64, nb: i64, edits: Val, ins_m: Val, acc: Val) -> Val {
    if (b >= nb) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let b0 = (if edits.contains_key(b) { edits.get(b) } else { al_vec_ref(blocks, b) });
        let ps = ins_m.get(b);
        let b1 = if ps.is_none() {
            b0
        } else {
            xa_air_mk_blk(
                xa_air_blk_id(b0),
                xa_air_blk_name(b0),
                xa_air_blk_params(b0),
                xa_air_bp_apply_ins(xa_air_blk_insts(b0), ps),
                xa_air_blk_term(b0),
                xa_air_blk_attrs(b0)
            )
        };
        xa_air_bp_merge(blocks, al_wrap((b + 1)), nb, edits, ins_m, cons(b1, acc))
    }
}

/// Public entry: Merge consecutive `(x <u len) && (x+K <u len)` same-trap bounds checks on `-O2` functions.
pub fn xa_air_opt_bce_pair_fn(fn_: Val) -> Val {
    if (!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) {
        fn_
    } else {
        let blocks = xa_air_fn_blocks(fn_);
        let nb = blocks.len();
        if (nb < 3) {
            fn_
        } else {
            let blkidx = xa_air_fn_blkidx(fn_);
            let vt = xa_air_fn_valtbl(fn_);
            let len_m = xa_air_bp_objlen_def_blk(blocks, 0, nb, vt, HashMap::new());
            if (len_m.len() == 0) {
                fn_
            } else {
                let pred_cnt = xa_air_opt_l_dp_pred_counts(blocks, 0, nb, blkidx, HashMap::new());
                let r = xa_air_bp_scan(blocks, 0, nb, blkidx, pred_cnt, len_m, vt, HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new(), None);
                if (!(al_truthy(&(nth(2, r))))) {
                    fn_
                } else {
                    xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(fn_, xa_air_bp_merge(blocks, 0, nb, nth(0, r), nth(1, r), None)))
                }
            }
        }
    }
}

/// Also expose `xa-air-r1-dom-p`, `xa-air-r1-pure-sink-op-p`, `xa-air-r1-no-val-args-p` for `xa_comp_mod_m4b_b.aln`.
pub fn xa_air_r1_dom_p(a: i64, b: i64, idom: Val, fuel: i64) -> Val {
    if (a == b) {
        true
    } else if ((fuel <= 0) || (b <= 0)) {
        None
    } else {
        let p = idom.get(b);
        if (p.is_none() || (p == b)) {
            None
        } else {
            xa_air_r1_dom_p(a, p, idom, al_wrap((fuel - 1)))
        }
    }
}

/// Minimum signed bit-width `w` (`1..61`) such that `k` lies in `[-2^(w-1), 2^(w-1)-1]` (requires fixnum `k`).
// local
fn xa_air_r1_ubits(u: i64, w: i64) -> i64 {
    if ((u <= 0) || (w >= 62)) {
        w
    } else {
        xa_air_r1_ubits((u >> 1), al_wrap((w + 1)))
    }
}

// local
fn xa_air_r1_imm_sw(k: i64) -> i64 {
    if (k == 0) {
        1
    } else if (k > 0) {
        al_wrap((xa_air_r1_ubits(k, 0) + 1))
    } else if (k == -1) {
        1
    } else {
        al_wrap((xa_air_r1_ubits(al_wrap((-1 - k)), 0) + 1))
    }
}

/// Operand signed bit-width (`1..63`, or `64` if unknown/unbounded).
// local
fn xa_air_r1_op_sw(opnd: Val, sw_m: Val) -> i64 {
    if al_eq(xa_air_v_op_tag(opnd), sym("imm-i")) {
        let k = xa_air_v_op_arg1(opnd);
        if al_truthy(&(xa_air_s3_fixnum_p(k))) {
            xa_air_r1_imm_sw(k)
        } else {
            64
        }
    } else if al_eq(xa_air_v_op_tag(opnd), sym("var")) {
        let w = sw_m.get(xa_air_v_op_arg1(opnd));
        if w.is_none() {
            64
        } else {
            w
        }
    } else {
        64
    }
}

/// True when operand is a proven multiple of 8 (`(val & 7) == 0`).
// local
fn xa_air_r1_op_m8_p(opnd: Val, m8_m: Val) -> Val {
    if al_eq(xa_air_v_op_tag(opnd), sym("imm-i")) {
        let k = xa_air_v_op_arg1(opnd);
        (if al_truthy(&(xa_air_s3_fixnum_p(k))) { ((k & 7) == 0) } else { None })
    } else if al_eq(xa_air_v_op_tag(opnd), sym("var")) {
        m8_m.contains_key(xa_air_v_op_arg1(opnd))
    } else {
        None
    }
}

/// Collect single-dst defs (`def-m`), `(blk . idx)` (`dpos-m`), existing `(l.sar v 3)` lists (`s3e-m`), and shifted
/// `(l.sar (l.add b 8*K) 3)` lists (`s3a-m`: `b -> (list (dn K blk idx) ...)`).
// local
fn xa_air_r1_scan_blk(insts: Vec<Val>, i: i64, n: i64, b: i64, def_m: Val, dpos_m: Val, s3e_m: Val, s3a_m: Val) -> Val {
    if (i >= n) {
        vec![def_m, dpos_m, s3e_m, s3a_m]
    } else {
        let ins = al_vec_ref(insts, i);
        let ds = xa_air_inst_dsts(ins);
        let as_ = xa_air_inst_args(ins);
        if (!(pairp(ds) && tail(ds).is_none())) {
            xa_air_r1_scan_blk(insts, al_wrap((i + 1)), n, b, def_m, dpos_m, s3e_m, s3a_m)
        } else {
            let dn = xa_air_v_dst_name(head(ds));
            let op = xa_air_inst_op(ins).to_string();
            let is_s3 = (
                (op == "l.sar") &&
                (
                    (xa_list_len(as_) == 2) &&
                    (
                        al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
                        (al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) && (xa_air_v_op_arg1(nth(1, as_)) == 3))
                    )
                )
            );
            let v0 = (if al_truthy(&(is_s3)) { xa_air_v_op_arg1(nth(0, as_)) } else { None });
            let s3e1 = if al_truthy(&(is_s3)) {
                map_put(s3e_m, v0, cons(vec![dn, b, i], s3e_m.get(v0)))
            } else {
                s3e_m
            };
            let ai = (if al_truthy(&(is_s3)) { def_m.get(v0) } else { None });
            let aas = if ((!ai.is_none()) && (xa_air_inst_op(ai).to_string() == "l.add")) {
                xa_air_inst_args(ai)
            } else {
                None
            };
            let s3a1 = if ((xa_list_len(aas) == 2) &&
                    al_eq(xa_air_v_op_tag(nth(0, aas)), sym("var")) &&
                    al_eq(xa_air_v_op_tag(nth(1, aas)), sym("imm-i")) &&
                    al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, aas))))) &&
                    ((xa_air_v_op_arg1(nth(1, aas)) & 7) == 0) &&
                    (xa_air_v_op_arg1(nth(1, aas)) >= -1024) &&
                    (xa_air_v_op_arg1(nth(1, aas)) <= 1024)) {
                {
                    let bv = xa_air_v_op_arg1(nth(0, aas));
                    map_put(s3a_m, bv, cons(vec![dn, (xa_air_v_op_arg1(nth(1, aas)) >> 3), b, i], s3a_m.get(bv)))
                }
            } else {
                s3a_m
            };
            xa_air_r1_scan_blk(insts, al_wrap((i + 1)), n, b, map_put(def_m, dn, ins), map_put(dpos_m, dn, cons(b, i)), s3e1, s3a1)
        }
    }
}

pub fn xa_air_r1_scan_blks(blocks: Vec<Val>, b: i64, nb: i64, def_m: Val, dpos_m: Val, s3e_m: Val, s3a_m: Val) -> Val {
    if (b >= nb) {
        vec![def_m, dpos_m, s3e_m, s3a_m]
    } else {
        let insts = xa_air_blk_insts(al_vec_ref(blocks, b));
        let r = xa_air_r1_scan_blk(insts, 0, insts.len(), b, def_m, dpos_m, s3e_m, s3a_m);
        xa_air_r1_scan_blks(blocks, al_wrap((b + 1)), nb, nth(0, r), nth(1, r), nth(2, r), nth(3, r))
    }
}

/// Compute signed bit-width `sw` (`1..63`, else `64`) and `m8` flag for one `i64` instruction.
// local
fn xa_air_r1_inst_sw_m8(op: Val, as_: Val, sw_m: Val, m8_m: Val, vt: Val) -> Val {
    let na = xa_list_len(as_);
    if ((op == "l.sext") && (na == 2) && al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var"))) {
        let ty = (xa_air_v_val_type(xa_air_v_op_arg1(nth(1, as_)), vt)).to_string();
        cons(
            (if (ty == "i32") { 32 } else { (if (ty == "i16") { 16 } else { (if (ty == "i8") { 8 } else { 64 }) }) }),
            None
        )
    } else if ((op == "l.zext") && (na == 2) && al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var"))) {
        let ty = (xa_air_v_val_type(xa_air_v_op_arg1(nth(1, as_)), vt)).to_string();
        cons(
            (if (ty == "i32") { 33 } else { (if (ty == "i16") { 17 } else { (if (ty == "i8") { 9 } else { (if (ty == "b1") { 2 } else { 64 }) }) }) }),
            None
        )
    } else if ((op == "l.sar") &&
        (na == 2) &&
        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
        al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_)))))) {
        let k = xa_air_v_op_arg1(nth(1, as_));
        let w0 = xa_air_r1_op_sw(nth(0, as_), sw_m);
        cons(
            if ((k >= 1) && (k <= 63)) {
                {
                    let w1 = al_wrap((w0 - k));
                    if (w1 < 1) {
                        1
                    } else {
                        w1
                    }
                }
            } else {
                64
            },
            None
        )
    } else if ((op == "l.shr") &&
        (na == 2) &&
        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
        al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_)))))) {
        let k = xa_air_v_op_arg1(nth(1, as_));
        cons((if ((k >= 2) && (k <= 63)) { al_wrap((65 - k)) } else { 64 }), None)
    } else if ((op == "l.val.bits") && (na == 1) && al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var"))) {
        let fs = xa_air_v_val_facts(xa_air_v_op_arg1(nth(0, as_)), vt);
        let is_fix = xa_air_opt_tags_has_p(fs, "fix");
        let rg = (if al_truthy(&(is_fix)) { xa_air_opt_bw_range_fact(fs) } else { None });
        let sw = if ((!rg.is_none()) &&
                al_truthy(&(xa_air_s3_fixnum_p(head(rg)))) &&
                al_truthy(&(xa_air_s3_fixnum_p(tail(rg)))) &&
                (head(rg) >= -1000000000000) &&
                (tail(rg) <= 1000000000000)) {
            {
                let wa = xa_air_r1_imm_sw(al_wrap((head(rg) * 8)));
                let wb = xa_air_r1_imm_sw(al_wrap((tail(rg) * 8)));
                if (wa >= wb) {
                    wa
                } else {
                    wb
                }
            }
        } else {
            64
        };
        cons(sw, is_fix)
    } else if ((op == "l.mul") &&
        (na == 2) &&
        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
        al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_)))))) {
        let k = xa_air_v_op_arg1(nth(1, as_));
        let wk = xa_air_r1_imm_sw(k);
        let wa = xa_air_r1_op_sw(nth(0, as_), sw_m);
        cons(
            (if ((wa <= 62) && (al_wrap((wa + wk)) <= 63)) { al_wrap((wa + wk)) } else { 64 }),
            (if ((k & 7) == 0) { true } else { xa_air_r1_op_m8_p(nth(0, as_), m8_m) })
        )
    } else if (((op == "l.rem") || (op == "l.urem")) &&
        (na == 2) &&
        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
        al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_)))))) {
        let d = xa_air_v_op_arg1(nth(1, as_));
        cons((if ((d >= 1) && (d <= 1073741823)) { xa_air_r1_imm_sw(d) } else { 64 }), None)
    } else if ((op == "l.select") && (na == 3)) {
        let wa = xa_air_r1_op_sw(nth(1, as_), sw_m);
        let wb = xa_air_r1_op_sw(nth(2, as_), sw_m);
        let m8 = if al_truthy(&(xa_air_r1_op_m8_p(nth(1, as_), m8_m))) {
            xa_air_r1_op_m8_p(nth(2, as_), m8_m)
        } else {
            None
        };
        cons((if ((wa <= 63) && (wb <= 63)) { (if (wa >= wb) { wa } else { wb }) } else { 64 }), m8)
    } else if ((op == "l.shl") &&
        (na == 2) &&
        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
        al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_)))))) {
        let k = xa_air_v_op_arg1(nth(1, as_));
        let w0 = xa_air_r1_op_sw(nth(0, as_), sw_m);
        cons(
            (if ((k >= 1) && (k <= 30) && (al_wrap((w0 + k)) <= 63)) { al_wrap((w0 + k)) } else { 64 }),
            ((k >= 3) && (k <= 63))
        )
    } else if ((op == "l.and") && (na == 2)) {
        let m8 = al_or(xa_air_r1_op_m8_p(nth(0, as_), m8_m), || xa_air_r1_op_m8_p(nth(1, as_), m8_m));
        let k1 = if (al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
                al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_)))))) {
            xa_air_v_op_arg1(nth(1, as_))
        } else {
            -1
        };
        let w = if (k1 >= 0) {
            xa_air_r1_imm_sw(k1)
        } else {
            {
                let wa = xa_air_r1_op_sw(nth(0, as_), sw_m);
                let wb = xa_air_r1_op_sw(nth(1, as_), sw_m);
                if ((wa <= 63) && (wb <= 63)) {
                    if (wa >= wb) {
                        wa
                    } else {
                        wb
                    }
                } else {
                    64
                }
            }
        };
        cons(w, m8)
    } else if (((op == "l.or") || (op == "l.xor")) && (na == 2)) {
        let wa = xa_air_r1_op_sw(nth(0, as_), sw_m);
        let wb = xa_air_r1_op_sw(nth(1, as_), sw_m);
        let m8 = if al_truthy(&(xa_air_r1_op_m8_p(nth(0, as_), m8_m))) {
            xa_air_r1_op_m8_p(nth(1, as_), m8_m)
        } else {
            None
        };
        cons((if ((wa <= 63) && (wb <= 63)) { (if (wa >= wb) { wa } else { wb }) } else { 64 }), m8)
    } else if (((op == "l.add") || (op == "l.sub")) && (na == 2)) {
        let wa = xa_air_r1_op_sw(nth(0, as_), sw_m);
        let wb = xa_air_r1_op_sw(nth(1, as_), sw_m);
        let m8 = if al_truthy(&(xa_air_r1_op_m8_p(nth(0, as_), m8_m))) {
            xa_air_r1_op_m8_p(nth(1, as_), m8_m)
        } else {
            None
        };
        cons(
            if ((wa <= 61) && (wb <= 61)) {
                al_wrap(((if (wa >= wb) { wa } else { wb }) + 1))
            } else {
                64
            },
            m8
        )
    } else {
        cons(64, None)
    }
}

// local
fn xa_air_r1_prop_blk(insts: Vec<Val>, i: i64, n: i64, sw_m: Val, m8_m: Val, vt: Val) -> Val {
    if (i >= n) {
        cons(sw_m, m8_m)
    } else {
        let ins = al_vec_ref(insts, i);
        let ds = xa_air_inst_dsts(ins);
        if (!(pairp(ds) && tail(ds).is_none() && (xa_air_v_param_type(head(ds)).to_string() == "i64"))) {
            xa_air_r1_prop_blk(insts, al_wrap((i + 1)), n, sw_m, m8_m, vt)
        } else {
            let dn = xa_air_v_dst_name(head(ds));
            let r = xa_air_r1_inst_sw_m8(xa_air_inst_op(ins).to_string(), xa_air_inst_args(ins), sw_m, m8_m, vt);
            let w = head(r);
            let m8 = tail(r);
            let old = sw_m.get(dn);
            let sw1 = (if ((w < 64) && (old.is_none() || (w < old))) { map_put(sw_m, dn, w) } else { sw_m });
            let m81 = (if al_truthy(&(m8)) { map_put(m8_m, dn, true) } else { m8_m });
            xa_air_r1_prop_blk(insts, al_wrap((i + 1)), n, sw1, m81, vt)
        }
    }
}

pub fn xa_air_r1_prop_blks(blocks: Vec<Val>, b: i64, nb: i64, sw_m: Val, m8_m: Val, vt: Val) -> Val {
    if (b >= nb) {
        cons(sw_m, m8_m)
    } else {
        let insts = xa_air_blk_insts(al_vec_ref(blocks, b));
        let r = xa_air_r1_prop_blk(insts, 0, insts.len(), sw_m, m8_m, vt);
        xa_air_r1_prop_blks(blocks, al_wrap((b + 1)), nb, head(r), tail(r), vt)
    }
}

/// Collect per-block incoming `blk-ref` edge arg lists (`in-m`: `bid -> (list args ...)`), marking `'sw` if `sw-arm`.
// local
fn xa_air_r1_in_ops(tas: Val, blkidx: Val, in_m: Val) -> Val {
    if tas.is_none() {
        in_m
    } else {
        let a = head(tas);
        let tg = xa_air_v_op_tag(a);
        if al_eq(tg, sym("blk-ref")) {
            let tid = blkidx.get(xa_air_v_op_arg1(a));
            xa_air_r1_in_ops(tail(tas), blkidx, if (tid.is_none() || al_eq(in_m.get(tid), sym("sw"))) {
                in_m
            } else {
                map_put(in_m, tid, cons(xa_air_v_op_arg2(a), in_m.get(tid)))
            })
        } else if al_eq(tg, sym("sw-arm")) {
            let br = xa_air_v_op_arg2(a);
            let tid = if al_eq(xa_air_v_op_tag(br), sym("blk-ref")) {
                blkidx.get(xa_air_v_op_arg1(br))
            } else {
                None
            };
            xa_air_r1_in_ops(tail(tas), blkidx, (if tid.is_none() { in_m } else { map_put(in_m, tid, sym("sw")) }))
        } else {
            xa_air_r1_in_ops(tail(tas), blkidx, in_m)
        }
    }
}

pub fn xa_air_r1_collect_in(blocks: Vec<Val>, b: i64, nb: i64, blkidx: Val, in_m: Val) -> Val {
    if (b >= nb) {
        in_m
    } else {
        let tm = xa_air_blk_term(al_vec_ref(blocks, b));
        xa_air_r1_collect_in(blocks, al_wrap((b + 1)), nb, blkidx, (if tm.is_none() { in_m } else { xa_air_r1_in_ops(xa_air_term_args(tm), blkidx, in_m) }))
    }
}

/// Compute max signed width across all incoming edge args at param index `pi` (ignoring self-loops `arg == pnm`).
// local
fn xa_air_r1_bparam_sw(edges: Val, pi: i64, pnm: Val, sw_m: Val, mx: i64) -> i64 {
    if edges.is_none() {
        mx
    } else {
        let as_ = head(edges);
        let a = (if (pi < xa_list_len(as_)) { nth(pi, as_) } else { None });
        if a.is_none() {
            64
        } else if (al_eq(xa_air_v_op_tag(a), sym("var")) && (xa_air_v_op_arg1(a) == pnm)) {
            xa_air_r1_bparam_sw(tail(edges), pi, pnm, sw_m, mx)
        } else {
            let w = xa_air_r1_op_sw(a, sw_m);
            if (w >= 64) {
                64
            } else {
                xa_air_r1_bparam_sw(tail(edges), pi, pnm, sw_m, (if (w > mx) { w } else { mx }))
            }
        }
    }
}

// local
fn xa_air_r1_prop_bps_one(ps: Val, pi: i64, edges: Val, sw_m: Val) -> Val {
    if ps.is_none() {
        sw_m
    } else {
        let p = head(ps);
        let pnm = xa_air_v_dst_name(p);
        let pty = xa_air_v_param_type(p).to_string();
        if (!(pty == "i64")) {
            xa_air_r1_prop_bps_one(tail(ps), al_wrap((pi + 1)), edges, sw_m)
        } else {
            let w = xa_air_r1_bparam_sw(edges, pi, pnm, sw_m, 0);
            xa_air_r1_prop_bps_one(tail(ps), al_wrap((pi + 1)), edges, (if ((w >= 1) && (w <= 63)) { map_put(sw_m, pnm, w) } else { sw_m }))
        }
    }
}

pub fn xa_air_r1_prop_bparams(blocks: Vec<Val>, b: i64, nb: i64, in_m: Val, sw_m: Val) -> Val {
    if (b >= nb) {
        sw_m
    } else {
        let ps = xa_air_blk_params(al_vec_ref(blocks, b));
        let es = in_m.get(b);
        if ((b == 0) || ps.is_none() || es.is_none() || al_eq(es, sym("sw"))) {
            xa_air_r1_prop_bparams(blocks, al_wrap((b + 1)), nb, in_m, sw_m)
        } else {
            xa_air_r1_prop_bparams(blocks, al_wrap((b + 1)), nb, in_m, xa_air_r1_prop_bps_one(ps, 0, es, sw_m))
        }
    }
}

/// Count total var uses (`1` vs `2` = multi-use) and per-block var use sets (`buse-m`: `bid -> map(var -> t)`).
// local
fn xa_air_r1_ucnt_bargs(as_: Val, ucnt: Val, bm: Val) -> Val {
    if as_.is_none() {
        cons(ucnt, bm)
    } else {
        let a = head(as_);
        if al_eq(xa_air_v_op_tag(a), sym("var")) {
            let v = xa_air_v_op_arg1(a);
            let c = ucnt.get(v);
            xa_air_r1_ucnt_bargs(tail(as_), map_put(ucnt, v, (if c.is_none() { 1 } else { 2 })), map_put(bm, v, true))
        } else {
            xa_air_r1_ucnt_bargs(tail(as_), ucnt, bm)
        }
    }
}

// local
fn xa_air_r1_ucnt_ops(as_: Val, ucnt: Val, bm: Val) -> Val {
    if as_.is_none() {
        cons(ucnt, bm)
    } else {
        let a = head(as_);
        let tg = xa_air_v_op_tag(a);
        if al_eq(tg, sym("var")) {
            let v = xa_air_v_op_arg1(a);
            let c = ucnt.get(v);
            xa_air_r1_ucnt_ops(tail(as_), map_put(ucnt, v, (if c.is_none() { 1 } else { 2 })), map_put(bm, v, true))
        } else if al_eq(tg, sym("blk-ref")) {
            let r = xa_air_r1_ucnt_bargs(xa_air_v_op_arg2(a), ucnt, bm);
            xa_air_r1_ucnt_ops(tail(as_), head(r), tail(r))
        } else if al_eq(tg, sym("sw-arm")) {
            let br = xa_air_v_op_arg2(a);
            let r = if al_eq(xa_air_v_op_tag(br), sym("blk-ref")) {
                xa_air_r1_ucnt_bargs(xa_air_v_op_arg2(br), ucnt, bm)
            } else {
                cons(ucnt, bm)
            };
            xa_air_r1_ucnt_ops(tail(as_), head(r), tail(r))
        } else {
            xa_air_r1_ucnt_ops(tail(as_), ucnt, bm)
        }
    }
}

// local
fn xa_air_r1_ucnt_insts(insts: Vec<Val>, i: i64, n: i64, ucnt: Val, bm: Val) -> Val {
    if (i >= n) {
        cons(ucnt, bm)
    } else {
        let r = xa_air_r1_ucnt_ops(xa_air_inst_args(al_vec_ref(insts, i)), ucnt, bm);
        xa_air_r1_ucnt_insts(insts, al_wrap((i + 1)), n, head(r), tail(r))
    }
}

pub fn xa_air_r1_ucnt_blks(blocks: Vec<Val>, b: i64, nb: i64, ucnt: Val, buse_m: Val) -> Val {
    if (b >= nb) {
        cons(ucnt, buse_m)
    } else {
        let blk = al_vec_ref(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let tm = xa_air_blk_term(blk);
        let r0 = xa_air_r1_ucnt_insts(insts, 0, insts.len(), ucnt, HashMap::new());
        let r1 = (if tm.is_none() { r0 } else { xa_air_r1_ucnt_ops(xa_air_term_args(tm), head(r0), tail(r0)) });
        xa_air_r1_ucnt_blks(blocks, al_wrap((b + 1)), nb, head(r1), map_put(buse_m, b, tail(r1)))
    }
}

/// Map `var -> single-pred true-branch block id` for `(br (l.ult var L) T F)` where `0 < L < 2^56` (`len-m` or imm).
/// NOTE: `ult-m` is used strictly to prove `0 <= var < 2^56` (no 64-bit signed overflow on small `+k`), NEVER as an object bound!
// local
fn xa_air_r1_collect_ult(blocks: Vec<Val>, b: i64, nb: i64, blkidx: Val, pred_cnt: Val, len_m: Val, ult_m: Val) -> Val {
    if (b >= nb) {
        ult_m
    } else {
        let blk = al_vec_ref(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let n = insts.len();
        let tm = xa_air_blk_term(blk);
        if ((n < 1) || tm.is_none() || (!(xa_air_term_op(tm).to_string() == "br"))) {
            xa_air_r1_collect_ult(blocks, al_wrap((b + 1)), nb, blkidx, pred_cnt, len_m, ult_m)
        } else {
            let last = al_vec_ref(insts, al_wrap((n - 1)));
            let ld = xa_air_inst_dsts(last);
            let la = xa_air_inst_args(last);
            let tas = xa_air_term_args(tm);
            let lim_ok = if (xa_list_len(la) == 2) {
                if (al_eq(xa_air_v_op_tag(nth(1, la)), sym("var")) &&
                        len_m.contains_key(xa_air_v_op_arg1(nth(1, la)))) {
                    true
                } else {
                    if al_eq(xa_air_v_op_tag(nth(1, la)), sym("imm-i")) {
                        if al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, la))))) {
                            ((xa_air_v_op_arg1(nth(1, la)) > 0) && (xa_air_v_op_arg1(nth(1, la)) < 72057594037927936))
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                }
            } else {
                None
            };
            let ok = if (xa_air_inst_op(last).to_string() == "l.ult") {
                if pairp(ld) {
                    if tail(ld).is_none() {
                        if (xa_list_len(la) == 2) {
                            if al_eq(xa_air_v_op_tag(nth(0, la)), sym("var")) {
                                if al_truthy(&(lim_ok)) {
                                    (
                                        (xa_list_len(tas) == 3) &&
                                        (
                                            al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var")) &&
                                            (
                                                (xa_air_v_op_arg1(nth(0, tas)) == xa_air_v_dst_name(head(ld))) &&
                                                al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref"))
                                            )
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
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            };
            let tid = (if al_truthy(&(ok)) { blkidx.get(xa_air_v_op_arg1(nth(1, tas))) } else { None });
            let vx = (if al_truthy(&(ok)) { xa_air_v_op_arg1(nth(0, la)) } else { None });
            let ult1 = if ((!tid.is_none()) && (pred_cnt.get(tid) == 1) && (!ult_m.contains_key(vx))) {
                map_put(ult_m, vx, tid)
            } else {
                ult_m
            };
            xa_air_r1_collect_ult(blocks, al_wrap((b + 1)), nb, blkidx, pred_cnt, len_m, ult1)
        }
    }
}

/// True when `v` is proven `0 <= v < obj_len < 2^56` at block `b` via a dominating single-pred `l.ult` true branch.
// local
fn xa_air_r1_ult_dom_p(v: Val, b: i64, ult_m: Val, idom: Val, nb: i64) -> Val {
    let tb = ult_m.get(v);
    (if (!tb.is_none()) { xa_air_r1_dom_p(tb, b, idom, nb) } else { None })
}

/// Look up an existing dominating `(l.sar v 3)` result before `(b, idx)` without extending live ranges across unrelated blocks.
// local
fn xa_air_r1_dom_s3_list(es: Val, b: i64, idx: i64, self_dn: Val, ctx: Val) -> Val {
    if es.is_none() {
        None
    } else {
        let e = head(es);
        let dn = nth(0, e);
        let db = nth(1, e);
        let di = nth(2, e);
        let idom = ctx[4];
        let nb = ctx[6];
        let buse_m = ctx[8];
        let pred_cnt = ctx[9];
        let dom_ok = if (!(dn == self_dn)) {
            (if (db == b) { (di < idx) } else { xa_air_r1_dom_p(db, b, idom, nb) })
        } else {
            None
        };
        let near_ok = (
            (db == b) ||
            (
                (db == 0) ||
                (buse_m.get(b).contains_key(dn) || ((idom.get(b) == db) && (pred_cnt.get(b) == 1)))
            )
        );
        if (al_truthy(&(dom_ok)) && al_truthy(&(near_ok))) {
            dn
        } else {
            xa_air_r1_dom_s3_list(tail(es), b, idx, self_dn, ctx)
        }
    }
}

// local
fn xa_air_r1_dom_s3(v: Val, b: i64, idx: i64, self_dn: Val, ctx: Val) -> Val {
    xa_air_r1_dom_s3_list(ctx[3].get(v), b, idx, self_dn, ctx)
}

// local
fn xa_air_r1_dom_s3a_list(es: Val, k: i64, b: i64, idx: i64, self_dn: Val, ctx: Val) -> Val {
    if es.is_none() {
        None
    } else {
        let e = head(es);
        let s1 = nth(0, e);
        let k1 = nth(1, e);
        let db = nth(2, e);
        let di = nth(3, e);
        let dk = al_wrap((k - k1));
        let dom_ok = if (!(s1 == self_dn)) {
            (if (db == b) { (di < idx) } else { xa_air_r1_dom_p(db, b, ctx[4], ctx[6]) })
        } else {
            None
        };
        if (al_truthy(&(dom_ok)) &&
            (dk >= 1) &&
            (dk <= 16) &&
            al_truthy(&(xa_air_r1_ult_dom_p(s1, b, ctx[5], ctx[4], ctx[6])))) {
            vec![sym("bin"), "l.add", vec![sym("var"), s1], vec![sym("imm"), dk]]
        } else {
            xa_air_r1_dom_s3a_list(tail(es), k, b, idx, self_dn, ctx)
        }
    }
}

/// Non-recursive depth-3 `(l.sar opnd 3)` planner (`ctx = [def-m sw-m m8-m s3e-m idom ult-m nb ucnt buse-m pred-cnt]`).
// local
fn xa_air_r1_plan0(opnd: Val, b: i64, idx: i64, self_dn: Val, ctx: Val, allow_dom: i64) -> Val {
    if al_eq(xa_air_v_op_tag(opnd), sym("imm-i")) {
        let k = xa_air_v_op_arg1(opnd);
        if al_truthy(&(xa_air_s3_fixnum_p(k))) {
            vec![sym("imm"), (k >> 3)]
        } else {
            None
        }
    } else if al_eq(xa_air_v_op_tag(opnd), sym("var")) {
        let v = xa_air_v_op_arg1(opnd);
        let def_m = ctx[0];
        let sw_m = ctx[1];
        let ins = def_m.get(v);
        let op = (if ins.is_none() { "" } else { xa_air_inst_op(ins).to_string() });
        let as_ = (if ins.is_none() { None } else { xa_air_inst_args(ins) });
        if ((op == "l.shl") &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
            al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_)))))) {
            let x = xa_air_v_op_arg1(nth(0, as_));
            let k = xa_air_v_op_arg1(nth(1, as_));
            let wx = xa_air_r1_op_sw(nth(0, as_), sw_m);
            if ((k == 3) && (wx <= 61)) {
                vec![sym("var"), x]
            } else if ((k > 3) && (k <= 60) && (al_wrap((wx + k)) <= 64)) {
                vec![sym("shl"), x, al_wrap((k - 3))]
            } else {
                None
            }
        } else if (((op == "l.add") || (op == "l.sub")) &&
            (xa_list_len(as_) == 2) &&
            (ctx[7].get(v) == 1) &&
            ((al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
                    al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i"))) ||
                ((op == "l.add") &&
                    al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-i")) &&
                    al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var"))))) {
            let swp = al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-i"));
            let vop = (if al_truthy(&(swp)) { nth(1, as_) } else { nth(0, as_) });
            let iop = (if al_truthy(&(swp)) { nth(0, as_) } else { nth(1, as_) });
            let ik = xa_air_v_op_arg1(iop);
            if (!(al_truthy(&(xa_air_s3_fixnum_p(ik))) && ((ik & 7) == 0) && (ik >= -8388608) && (ik <= 8388608))) {
                None
            } else {
                let bv = xa_air_v_op_arg1(vop);
                let k = (ik >> 3);
                let s = xa_air_r1_dom_s3(bv, b, idx, self_dn, ctx);
                let narrow_ok = (ctx[2].contains_key(bv) && (xa_air_r1_op_sw(vop, ctx[1]) <= 61));
                if ((!s.is_none()) &&
                    (al_truthy(&(narrow_ok)) || al_truthy(&(xa_air_r1_ult_dom_p(s, b, ctx[5], ctx[4], ctx[6]))))) {
                    vec![sym("bin"), op, vec![sym("var"), s], vec![sym("imm"), k]]
                } else if (op == "l.add") {
                    xa_air_r1_dom_s3a_list(ctx[10].get(bv), k, b, idx, self_dn, ctx)
                } else {
                    None
                }
            }
        } else if (allow_dom == 1) {
            let s = xa_air_r1_dom_s3(v, b, idx, self_dn, ctx);
            if s.is_none() {
                None
            } else {
                vec![sym("var"), s]
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// Allow 1-op bitwise `l.and`/`l.or`/`l.xor` of `(l.shl x 3)` + `(i 8*M)` unconditionally (even multi-use: same cost
/// as `l.sar` and kills `l.shl`/`l.and` once all `l.sar`s fold!); multi-op / arithmetic trees require single-use `ucnt == 1`.
// local
fn xa_air_r1_cheap_bw_p(op: Val, as_: Val, ctx: Val) -> Val {
    if ((op == "l.and") || (op == "l.or") || (op == "l.xor")) {
        if (xa_list_len(as_) == 2) {
            if al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) {
                if al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_))))) {
                    (!((xa_air_r1_shl3_var(nth(0, as_), ctx[0], ctx[1])).is_none()))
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

// local
fn xa_air_r1_bin_ok_p(v: Val, op: Val, as_: Val, ctx: Val) -> Val {
    let u = ctx[7].get(v);
    if (xa_list_len(as_) == 2) {
        al_or(
            xa_air_r1_cheap_bw_p(op, as_, ctx),
            || al_or(
                if (!u.is_none()) {
                    (if (u <= 4) { xa_air_r1_shl_imm_add_p(op, as_, ctx) } else { None })
                } else {
                    None
                },
                || if ((!u.is_none()) &&
                        (u <= 4) &&
                        ((op == "l.add") || (op == "l.sub")) &&
                        (!((xa_air_r1_shl3_var(nth(0, as_), ctx[0], ctx[1])).is_none())) &&
                        (!((xa_air_r1_shl3_var(nth(1, as_), ctx[0], ctx[1])).is_none())) &&
                        (xa_air_r1_op_sw(nth(0, as_), ctx[1]) <= 62) &&
                        (xa_air_r1_op_sw(nth(1, as_), ctx[1]) <= 62)) {
                    true
                } else {
                    if (u == 1) {
                        if (op == "l.and") {
                            true
                        } else {
                            if (op == "l.or") {
                                true
                            } else {
                                if (op == "l.xor") {
                                    true
                                } else {
                                    if ((op == "l.add") || (op == "l.sub")) {
                                        if al_truthy(&(xa_air_r1_op_m8_p(nth(0, as_), ctx[2]))) {
                                            if al_truthy(&(xa_air_r1_op_m8_p(nth(1, as_), ctx[2]))) {
                                                ((xa_air_r1_op_sw(nth(0, as_), ctx[1]) <= 62) && (xa_air_r1_op_sw(nth(1, as_), ctx[1]) <= 62))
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
                    } else {
                        None
                    }
                }
            )
        )
    } else {
        None
    }
}

// local
fn xa_air_r1_plan1(opnd: Val, b: i64, idx: i64, self_dn: Val, ctx: Val, allow_dom: i64) -> Val {
    let p0 = xa_air_r1_plan0(opnd, b, idx, self_dn, ctx, allow_dom);
    if ((!p0.is_none()) || (!(al_eq(xa_air_v_op_tag(opnd), sym("var"))))) {
        p0
    } else {
        let v = xa_air_v_op_arg1(opnd);
        let ins = ctx[0].get(v);
        if ins.is_none() {
            None
        } else {
            let op = xa_air_inst_op(ins).to_string();
            let as_ = xa_air_inst_args(ins);
            if (!(al_truthy(&(xa_air_r1_bin_ok_p(v, op, as_, ctx))))) {
                None
            } else {
                let pa = xa_air_r1_plan0(nth(0, as_), b, idx, self_dn, ctx, 1);
                if pa.is_none() {
                    None
                } else {
                    let pb = xa_air_r1_plan0(nth(1, as_), b, idx, self_dn, ctx, 1);
                    if pb.is_none() {
                        None
                    } else {
                        vec![sym("bin"), op, pa, pb]
                    }
                }
            }
        }
    }
}

// local
fn xa_air_r1_plan2(opnd: Val, b: i64, idx: i64, self_dn: Val, ctx: Val, allow_dom: i64) -> Val {
    let p0 = xa_air_r1_plan1(opnd, b, idx, self_dn, ctx, allow_dom);
    if ((!p0.is_none()) || (!(al_eq(xa_air_v_op_tag(opnd), sym("var"))))) {
        p0
    } else {
        let v = xa_air_v_op_arg1(opnd);
        let ins = ctx[0].get(v);
        if ins.is_none() {
            None
        } else {
            let op = xa_air_inst_op(ins).to_string();
            let as_ = xa_air_inst_args(ins);
            if (!(al_truthy(&(xa_air_r1_bin_ok_p(v, op, as_, ctx))))) {
                None
            } else {
                let pa = xa_air_r1_plan1(nth(0, as_), b, idx, self_dn, ctx, 1);
                if pa.is_none() {
                    None
                } else {
                    let pb = xa_air_r1_plan1(nth(1, as_), b, idx, self_dn, ctx, 1);
                    if pb.is_none() {
                        None
                    } else {
                        vec![sym("bin"), op, pa, pb]
                    }
                }
            }
        }
    }
}

// local
fn xa_air_r1_plan3(opnd: Val, b: i64, idx: i64, self_dn: Val, ctx: Val) -> Val {
    let p0 = xa_air_r1_plan2(opnd, b, idx, self_dn, ctx, 0);
    if ((!p0.is_none()) || (!(al_eq(xa_air_v_op_tag(opnd), sym("var"))))) {
        p0
    } else {
        let v = xa_air_v_op_arg1(opnd);
        let ins = ctx[0].get(v);
        if ins.is_none() {
            None
        } else {
            let op = xa_air_inst_op(ins).to_string();
            let as_ = xa_air_inst_args(ins);
            if (!(al_truthy(&(xa_air_r1_bin_ok_p(v, op, as_, ctx))))) {
                None
            } else {
                let pa = xa_air_r1_plan2(nth(0, as_), b, idx, self_dn, ctx, 1);
                if pa.is_none() {
                    None
                } else {
                    let pb = xa_air_r1_plan2(nth(1, as_), b, idx, self_dn, ctx, 1);
                    if pb.is_none() {
                        None
                    } else {
                        vec![sym("bin"), op, pa, pb]
                    }
                }
            }
        }
    }
}

/// Non-recursive depth-3 plan emitter.
// local
fn xa_air_r1_emit0(p: Val, pfx: Val, vt: Val, taken: Val, acc: Val) -> Val {
    if al_eq(head(p), sym("var")) {
        vec![vec![sym("var"), nth(1, p)], acc, taken]
    } else if al_eq(head(p), sym("imm")) {
        vec![vec![sym("imm-i"), nth(1, p)], acc, taken]
    } else if al_eq(head(p), sym("shl")) {
        let t0 = xa_air_opt_loop_fresh_blk(pfx, "_s", 0, vt, taken);
        let i0 = xa_air_mk_inst(
            vec![vec![t0, "i64"]],
            "l.shl",
            vec![vec![sym("var"), nth(1, p)], vec![sym("imm-i"), nth(2, p)]],
            None,
            None,
            None
        );
        vec![vec![sym("var"), t0], cons(i0, acc), map_put(taken, t0, true)]
    } else {
        None
    }
}

// local
fn xa_air_r1_emit1(p: Val, pfx: Val, vt: Val, taken: Val, acc: Val) -> Val {
    if (!(al_eq(head(p), sym("bin")))) {
        xa_air_r1_emit0(p, pfx, vt, taken, acc)
    } else {
        let ea = xa_air_r1_emit0(nth(2, p), concat(pfx, "a"), vt, taken, acc);
        let eb = xa_air_r1_emit0(nth(3, p), concat(pfx, "b"), vt, nth(2, ea), nth(1, ea));
        let t0 = xa_air_opt_loop_fresh_blk(pfx, "_r", 0, vt, nth(2, eb));
        let i0 = xa_air_mk_inst(vec![vec![t0, "i64"]], nth(1, p), vec![nth(0, ea), nth(0, eb)], None, None, None);
        vec![vec![sym("var"), t0], cons(i0, nth(1, eb)), map_put(nth(2, eb), t0, true)]
    }
}

// local
fn xa_air_r1_emit2(p: Val, pfx: Val, vt: Val, taken: Val, acc: Val) -> Val {
    if (!(al_eq(head(p), sym("bin")))) {
        xa_air_r1_emit0(p, pfx, vt, taken, acc)
    } else {
        let ea = xa_air_r1_emit1(nth(2, p), concat(pfx, "a"), vt, taken, acc);
        let eb = xa_air_r1_emit1(nth(3, p), concat(pfx, "b"), vt, nth(2, ea), nth(1, ea));
        let t0 = xa_air_opt_loop_fresh_blk(pfx, "_r", 0, vt, nth(2, eb));
        let i0 = xa_air_mk_inst(vec![vec![t0, "i64"]], nth(1, p), vec![nth(0, ea), nth(0, eb)], None, None, None);
        vec![vec![sym("var"), t0], cons(i0, nth(1, eb)), map_put(nth(2, eb), t0, true)]
    }
}

// local
fn xa_air_r1_emit3(p: Val, pfx: Val, vt: Val, taken: Val, acc: Val) -> Val {
    if (!(al_eq(head(p), sym("bin")))) {
        xa_air_r1_emit0(p, pfx, vt, taken, acc)
    } else {
        let ea = xa_air_r1_emit2(nth(2, p), concat(pfx, "a"), vt, taken, acc);
        let eb = xa_air_r1_emit2(nth(3, p), concat(pfx, "b"), vt, nth(2, ea), nth(1, ea));
        let t0 = xa_air_opt_loop_fresh_blk(pfx, "_r", 0, vt, nth(2, eb));
        let i0 = xa_air_mk_inst(vec![vec![t0, "i64"]], nth(1, p), vec![nth(0, ea), nth(0, eb)], None, None, None);
        vec![vec![sym("var"), t0], cons(i0, nth(1, eb)), map_put(nth(2, eb), t0, true)]
    }
}

/// Emit top-level plan (up to 4 binary levels matching `plan3` wrapping `plan0`'s 1-level `bin`) into `ds`.
// local
fn xa_air_r1_emit_top(p: Val, ds: Val, ins: Val, pfx: Val, vt: Val, taken: Val, acc: Val) -> Val {
    if al_eq(head(p), sym("var")) {
        vec![
            cons(
                xa_air_mk_inst(
                    ds,
                    "l.add",
                    vec![vec![sym("var"), nth(1, p)], vec![sym("imm-i"), 0]],
                    xa_air_inst_facts(ins),
                    xa_air_inst_src(ins),
                    xa_air_inst_attrs(ins)
                ),
                acc
            ),
            taken
        ]
    } else if al_eq(head(p), sym("imm")) {
        vec![
            cons(
                xa_air_mk_inst(
                    ds,
                    "l.add",
                    vec![vec![sym("imm-i"), nth(1, p)], vec![sym("imm-i"), 0]],
                    xa_air_inst_facts(ins),
                    xa_air_inst_src(ins),
                    xa_air_inst_attrs(ins)
                ),
                acc
            ),
            taken
        ]
    } else if al_eq(head(p), sym("shl")) {
        vec![
            cons(
                xa_air_mk_inst(
                    ds,
                    "l.shl",
                    vec![vec![sym("var"), nth(1, p)], vec![sym("imm-i"), nth(2, p)]],
                    xa_air_inst_facts(ins),
                    xa_air_inst_src(ins),
                    xa_air_inst_attrs(ins)
                ),
                acc
            ),
            taken
        ]
    } else if al_eq(head(p), sym("bin")) {
        let ea = xa_air_r1_emit3(nth(2, p), concat(pfx, "a"), vt, taken, acc);
        let eb = xa_air_r1_emit3(nth(3, p), concat(pfx, "b"), vt, nth(2, ea), nth(1, ea));
        let i0 = xa_air_mk_inst(
            ds,
            nth(1, p),
            vec![nth(0, ea), nth(0, eb)],
            xa_air_inst_facts(ins),
            xa_air_inst_src(ins),
            xa_air_inst_attrs(ins)
        );
        vec![cons(i0, nth(1, eb)), nth(2, eb)]
    } else {
        None
    }
}

/// Match `v = (l.shl x (i 3))` where `sw(x) <= 61`, returning `x` else nil.
pub fn xa_air_r1_shl3_var(opnd: Val, def_m: Val, sw_m: Val) -> Val {
    if (!(al_eq(xa_air_v_op_tag(opnd), sym("var")))) {
        None
    } else {
        let ins = def_m.get(xa_air_v_op_arg1(opnd));
        if ins.is_none() {
            None
        } else {
            let as_ = xa_air_inst_args(ins);
            if ((xa_air_inst_op(ins).to_string() == "l.shl") &&
                (xa_list_len(as_) == 2) &&
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
                (xa_air_v_op_arg1(nth(1, as_)) == 3) &&
                (xa_air_r1_op_sw(nth(0, as_), sw_m) <= 61)) {
                xa_air_v_op_arg1(nth(0, as_))
            } else {
                None
            }
        }
    }
}

/// Try folding constant positive index offset `(l.add x (i K))` into `l.loadx`/`l.storex` `disp` (`0 <= disp+S*K <= 255`).
// local
fn xa_air_r1_try_memdisp(ins: Val, op: Val, as_: Val, b: i64, ctx: Val) -> Val {
    let is_ld = (op == "l.loadx");
    let is_st = (op == "l.storex");
    let na = xa_list_len(as_);
    if (!((al_truthy(&(is_ld)) && (na == 5)) || (al_truthy(&(is_st)) && (na == 6)))) {
        None
    } else {
        let idx = nth(2, as_);
        let sc = nth(3, as_);
        let dp = nth(4, as_);
        if (!(al_eq(xa_air_v_op_tag(idx), sym("var")) &&
            al_eq(xa_air_v_op_tag(sc), sym("imm-i")) &&
            al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(sc)))) &&
            al_eq(xa_air_v_op_tag(dp), sym("imm-i")) &&
            al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(dp)))))) {
            None
        } else {
            let s = xa_air_v_op_arg1(sc);
            let d0 = xa_air_v_op_arg1(dp);
            let dins = ctx[0].get(xa_air_v_op_arg1(idx));
            let dop = (if dins.is_none() { "" } else { xa_air_inst_op(dins).to_string() });
            if (dins.is_none() ||
                (!((dop == "l.add") || (dop == "l.sub"))) ||
                (!((s == 1) || (s == 2) || (s == 4) || (s == 8))) ||
                (d0 < 0)) {
                None
            } else {
                let das = xa_air_inst_args(dins);
                if (!((xa_list_len(das) == 2) &&
                    ((al_eq(xa_air_v_op_tag(nth(0, das)), sym("var")) &&
                            al_eq(xa_air_v_op_tag(nth(1, das)), sym("imm-i")) &&
                            al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, das)))))) ||
                        ((dop == "l.add") &&
                            al_eq(xa_air_v_op_tag(nth(0, das)), sym("imm-i")) &&
                            al_eq(xa_air_v_op_tag(nth(1, das)), sym("var")) &&
                            al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(0, das))))))))) {
                    None
                } else {
                    let swp = al_eq(xa_air_v_op_tag(nth(0, das)), sym("imm-i"));
                    let x = xa_air_v_op_arg1((if al_truthy(&(swp)) { nth(1, das) } else { nth(0, das) }));
                    let kraw = xa_air_v_op_arg1((if al_truthy(&(swp)) { nth(0, das) } else { nth(1, das) }));
                    let k = (if (dop == "l.sub") { al_wrap((0 - kraw)) } else { kraw });
                    let d1 = al_wrap((d0 + al_wrap((s * k))));
                    if ((k >= -64) &&
                        (k <= 128) &&
                        (!(k == 0)) &&
                        (d1 >= 0) &&
                        (d1 <= 255) &&
                        ((xa_air_r1_op_sw(vec![sym("var"), x], ctx[1]) <= 61) ||
                            al_truthy(&(xa_air_r1_ult_dom_p(x, b, ctx[5], ctx[4], ctx[6]))))) {
                        xa_air_mk_inst(
                            xa_air_inst_dsts(ins),
                            op,
                            if al_truthy(&(is_ld)) {
                                vec![nth(0, as_), nth(1, as_), vec![sym("var"), x], sc, vec![sym("imm-i"), d1]]
                            } else {
                                vec![nth(0, as_), nth(1, as_), vec![sym("var"), x], sc, vec![sym("imm-i"), d1], nth(5, as_)]
                            },
                            xa_air_inst_facts(ins),
                            xa_air_inst_src(ins),
                            xa_air_inst_attrs(ins)
                        )
                    } else {
                        None
                    }
                }
            }
        }
    }
}

/// Match `(l.shl x (i 3))` for ANY `i64` var `x` (mod-2^64 factor-of-8 extraction; no width guard needed when
/// the outer `(l.shl ... 3)` + `(l.sar ... 3)` preserves exact 61-bit signed wrap).
// local
fn xa_air_r1_raw_shl3(opnd: Val, def_m: Val) -> Val {
    if (!(al_eq(xa_air_v_op_tag(opnd), sym("var")))) {
        None
    } else {
        let ins = def_m.get(xa_air_v_op_arg1(opnd));
        if (ins.is_none() || (!(xa_air_inst_op(ins).to_string() == "l.shl"))) {
            None
        } else {
            let as_ = xa_air_inst_args(ins);
            if ((xa_list_len(as_) == 2) &&
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
                (xa_air_v_op_arg1(nth(1, as_)) == 3)) {
                nth(0, as_)
            } else {
                None
            }
        }
    }
}

/// Match single-use `(l.mul p (l.shl b 3))` or `(l.mul (l.shl b 3) p)` -> `(cons p b)`, else nil.
// local
fn xa_air_r1_mul_shl3(opnd: Val, def_m: Val, ucnt: Val) -> Val {
    if (!(al_eq(xa_air_v_op_tag(opnd), sym("var")))) {
        None
    } else {
        let v = xa_air_v_op_arg1(opnd);
        let ins = (if (ucnt.get(v) == 1) { def_m.get(v) } else { None });
        if (ins.is_none() || (!(xa_air_inst_op(ins).to_string() == "l.mul"))) {
            None
        } else {
            let as_ = xa_air_inst_args(ins);
            if (!(xa_list_len(as_) == 2)) {
                None
            } else {
                let s1 = xa_air_r1_raw_shl3(nth(1, as_), def_m);
                let s0 = xa_air_r1_raw_shl3(nth(0, as_), def_m);
                if (!s1.is_none()) {
                    cons(nth(0, as_), s1)
                } else if (!s0.is_none()) {
                    cons(nth(1, as_), s0)
                } else {
                    None
                }
            }
        }
    }
}

/// True when every reference to `v` in `blocks` is `(l.sar (var v) (i 3))` (so rewriting every `(l.sar v 3)` kills `v`).
// local
fn xa_air_r1_op_uses_v_p(ops: Val, v: Val) -> bool {
    if ops.is_none() {
        None
    } else {
        let o = head(ops);
        let tg = xa_air_v_op_tag(o);
        if (al_eq(tg, sym("var")) && (xa_air_v_op_arg1(o) == v)) {
            true
        } else if al_eq(tg, sym("blk-ref")) {
            xa_air_r1_op_uses_v_p(xa_append_fast(xa_air_v_op_arg2(o), tail(ops)), v)
        } else if al_eq(tg, sym("sw-arm")) {
            xa_air_r1_op_uses_v_p(cons(xa_air_v_op_arg2(o), tail(ops)), v)
        } else {
            xa_air_r1_op_uses_v_p(tail(ops), v)
        }
    }
}

// local
fn xa_air_r1_all_sar3_iv(iv: Vec<Val>, i: i64, n: i64, v: Val) -> bool {
    if (i >= n) {
        true
    } else {
        let ins = al_vec_ref(iv, i);
        let as_ = xa_air_inst_args(ins);
        if (!(al_truthy(&(xa_air_r1_op_uses_v_p(as_, v))))) {
            xa_air_r1_all_sar3_iv(iv, al_wrap((i + 1)), n, v)
        } else if ((xa_air_inst_op(ins).to_string() == "l.sar") &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            (xa_air_v_op_arg1(nth(0, as_)) == v) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
            (xa_air_v_op_arg1(nth(1, as_)) == 3)) {
            xa_air_r1_all_sar3_iv(iv, al_wrap((i + 1)), n, v)
        } else {
            None
        }
    }
}

// local
fn xa_air_r1_all_sar3_blks(blocks: Vec<Val>, b: i64, nb: i64, v: Val, buse_m: Val) -> bool {
    if (b >= nb) {
        true
    } else {
        let bm = buse_m.get(b);
        if (bm.is_none() || (!bm.contains_key(v))) {
            xa_air_r1_all_sar3_blks(blocks, al_wrap((b + 1)), nb, v, buse_m)
        } else {
            let blk = al_vec_ref(blocks, b);
            let iv = xa_air_blk_insts(blk);
            let tm = xa_air_blk_term(blk);
            if (al_truthy(&(xa_air_r1_all_sar3_iv(iv, 0, iv.len(), v))) &&
                (tm.is_none() || (!(al_truthy(&(xa_air_r1_op_uses_v_p(xa_air_term_args(tm), v))))))) {
                xa_air_r1_all_sar3_blks(blocks, al_wrap((b + 1)), nb, v, buse_m)
            } else {
                None
            }
        }
    }
}

/// Factor `(l.add/l.sub (l.mul p (l.shl b 3)) (l.shl c 3))` IN PLACE into `(l.shl (l.add/l.sub (l.mul p b) c) 3)`
/// whenever every use of the destination is `(l.sar v 3)`. Unconditionally bit-exact mod 2^64, keeps `b`/`c` live
/// ranges local (zero added register pressure across blocks!), and eliminates both inner `l.shl 3`s.
// local
fn xa_air_r1_try_fma_shl3(op: Val, as_: Val, ds: Val, ins: Val, pfx: Val, blocks: Vec<Val>, ctx: Val, vt: Val, taken: Val, acc: Val) -> Val {
    if (!(((op == "l.add") || (op == "l.sub")) &&
        (xa_list_len(as_) == 2) &&
        pairp(ds) &&
        tail(ds).is_none() &&
        xa_air_inst_facts(ins).is_none())) {
        None
    } else {
        let def_m = ctx[0];
        let ucnt = ctx[7];
        let v = xa_air_v_dst_name(head(ds));
        let m0 = xa_air_r1_mul_shl3(nth(0, as_), def_m, ucnt);
        let c1 = (if (!m0.is_none()) { xa_air_r1_raw_shl3(nth(1, as_), def_m) } else { None });
        let m1 = if (c1.is_none() && (op == "l.add")) {
            xa_air_r1_mul_shl3(nth(1, as_), def_m, ucnt)
        } else {
            None
        };
        let c0 = (if (!m1.is_none()) { xa_air_r1_raw_shl3(nth(0, as_), def_m) } else { None });
        let m = (if (!c1.is_none()) { m0 } else { m1 });
        let c = (if (!c1.is_none()) { c1 } else { c0 });
        if (c.is_none() || (!(al_truthy(&(xa_air_r1_all_sar3_blks(blocks, 0, ctx[6], v, ctx[8])))))) {
            None
        } else {
            let tm = xa_air_opt_loop_fresh_blk(pfx, "_fm", 0, vt, taken);
            let t1 = map_put(taken, tm, true);
            let ta = xa_air_opt_loop_fresh_blk(pfx, "_fa", 0, vt, t1);
            let t2 = map_put(t1, ta, true);
            let im = xa_air_mk_inst(vec![vec![tm, "i64"]], "l.mul", vec![head(m), tail(m)], None, None, None);
            let ia = xa_air_mk_inst(vec![vec![ta, "i64"]], op, vec![vec![sym("var"), tm], c], None, None, None);
            let is = xa_air_mk_inst(
                ds,
                "l.shl",
                vec![vec![sym("var"), ta], vec![sym("imm-i"), 3]],
                xa_air_inst_facts(ins),
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            );
            vec![cons(is, cons(ia, cons(im, acc))), t2]
        }
    }
}

/// Rewrite instructions of one block for R1-A (`sar3`, `fma-shl3`, `cmp-shl3`, `loadx/storex` disp fold).
// local
fn xa_air_r1_rw_insts(insts: Vec<Val>, i: i64, n: i64, b: i64, blocks: Vec<Val>, ctx: Val, vt: Val, taken: Val, sub_m: Val, acc: Val, chg: Val) -> Val {
    if (i >= n) {
        vec![xa_air_list_to_vec(reverse(acc)), taken, sub_m, chg]
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let ds = xa_air_inst_dsts(ins);
        let as_ = xa_air_inst_args(ins);
        let md = xa_air_r1_try_memdisp(ins, op, as_, b, ctx);
        if (!md.is_none()) {
            xa_air_r1_rw_insts(insts, al_wrap((i + 1)), n, b, blocks, ctx, vt, taken, sub_m, cons(md, acc), true)
        } else if (((op == "l.add") || (op == "l.sub")) &&
            pairp(ds) &&
            tail(ds).is_none() &&
            (xa_list_len(as_) == 2)) {
            let fma = xa_air_r1_try_fma_shl3(op, as_, ds, ins, concat("_r1f_", number_to_string(b), "_", number_to_string(i)), blocks, ctx, vt, taken, acc);
            if fma.is_none() {
                xa_air_r1_rw_insts(insts, al_wrap((i + 1)), n, b, blocks, ctx, vt, taken, sub_m, cons(ins, acc), chg)
            } else {
                xa_air_r1_rw_insts(insts, al_wrap((i + 1)), n, b, blocks, ctx, vt, nth(1, fma), sub_m, nth(0, fma), true)
            }
        } else if ((op == "l.sar") &&
            pairp(ds) &&
            tail(ds).is_none() &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
            (xa_air_v_op_arg1(nth(1, as_)) == 3)) {
            let plan = xa_air_r1_plan3(nth(0, as_), b, i, xa_air_v_dst_name(head(ds)), ctx);
            if plan.is_none() {
                xa_air_r1_rw_insts(insts, al_wrap((i + 1)), n, b, blocks, ctx, vt, taken, sub_m, cons(ins, acc), chg)
            } else {
                let em = xa_air_r1_emit_top(plan, ds, ins, concat("_r1s_", number_to_string(b), "_", number_to_string(i)), vt, taken, acc);
                let sm1 = if al_eq(head(plan), sym("var")) {
                    map_put(sub_m, xa_air_v_dst_name(head(ds)), vec![sym("var"), nth(1, plan)])
                } else {
                    sub_m
                };
                xa_air_r1_rw_insts(insts, al_wrap((i + 1)), n, b, blocks, ctx, vt, nth(1, em), sm1, nth(0, em), true)
            }
        } else if (al_truthy(&(xa_air_s3_cmp_op_p(op))) &&
            pairp(ds) &&
            tail(ds).is_none() &&
            (xa_list_len(as_) == 2)) {
            let a0 = nth(0, as_);
            let a1 = nth(1, as_);
            let def_m = ctx[0];
            let sw_m = ctx[1];
            let m8_m = ctx[2];
            let s0 = xa_air_r1_shl3_var(a0, def_m, sw_m);
            let s1 = xa_air_r1_shl3_var(a1, def_m, sw_m);
            let d1 = if ((!s0.is_none()) &&
                    s1.is_none() &&
                    al_eq(xa_air_v_op_tag(a1), sym("var")) &&
                    m8_m.contains_key(xa_air_v_op_arg1(a1))) {
                xa_air_r1_dom_s3(xa_air_v_op_arg1(a1), b, i, "", ctx)
            } else {
                None
            };
            let d0 = if ((!s1.is_none()) &&
                    s0.is_none() &&
                    al_eq(xa_air_v_op_tag(a0), sym("var")) &&
                    m8_m.contains_key(xa_air_v_op_arg1(a0))) {
                xa_air_r1_dom_s3(xa_air_v_op_arg1(a0), b, i, "", ctx)
            } else {
                None
            };
            let nins = (if ((!s0.is_none()) && (!s1.is_none())) { xa_air_mk_inst(
                ds,
                op,
                vec![vec![sym("var"), s0], vec![sym("var"), s1]],
                xa_air_inst_facts(ins),
                xa_air_inst_src(ins),
                None
            ) } else { (if (!d1.is_none()) { xa_air_mk_inst(
                ds,
                op,
                vec![vec![sym("var"), s0], vec![sym("var"), d1]],
                xa_air_inst_facts(ins),
                xa_air_inst_src(ins),
                None
            ) } else { (if (!d0.is_none()) { xa_air_mk_inst(
                ds,
                op,
                vec![vec![sym("var"), d0], vec![sym("var"), s1]],
                xa_air_inst_facts(ins),
                xa_air_inst_src(ins),
                None
            ) } else { (if ((!s0.is_none()) &&
                al_eq(xa_air_v_op_tag(a1), sym("imm-i")) &&
                al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(a1)))) &&
                ((xa_air_v_op_arg1(a1) & 7) == 0)) { xa_air_mk_inst(
                ds,
                op,
                vec![vec![sym("var"), s0], vec![sym("imm-i"), (xa_air_v_op_arg1(a1) >> 3)]],
                xa_air_inst_facts(ins),
                xa_air_inst_src(ins),
                None
            ) } else { (if ((!s1.is_none()) &&
                al_eq(xa_air_v_op_tag(a0), sym("imm-i")) &&
                al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(a0)))) &&
                ((xa_air_v_op_arg1(a0) & 7) == 0)) { xa_air_mk_inst(
                ds,
                op,
                vec![vec![sym("imm-i"), (xa_air_v_op_arg1(a0) >> 3)], vec![sym("var"), s1]],
                xa_air_inst_facts(ins),
                xa_air_inst_src(ins),
                None
            ) } else { None }) }) }) }) });
            if nins.is_none() {
                xa_air_r1_rw_insts(insts, al_wrap((i + 1)), n, b, blocks, ctx, vt, taken, sub_m, cons(ins, acc), chg)
            } else {
                xa_air_r1_rw_insts(insts, al_wrap((i + 1)), n, b, blocks, ctx, vt, taken, sub_m, cons(nins, acc), true)
            }
        } else {
            xa_air_r1_rw_insts(insts, al_wrap((i + 1)), n, b, blocks, ctx, vt, taken, sub_m, cons(ins, acc), chg)
        }
    }
}

// local
fn xa_air_r1_rw_blks(blocks: Vec<Val>, b: i64, nb: i64, ctx: Val, vt: Val, taken: Val, sub_m: Val, acc: Val, chg: Val) -> Val {
    if (b >= nb) {
        vec![xa_air_list_to_vec(reverse(acc)), sub_m, chg]
    } else {
        let blk = al_vec_ref(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let r = xa_air_r1_rw_insts(insts, 0, insts.len(), b, blocks, ctx, vt, taken, sub_m, None, None);
        let nblk = if al_truthy(&(nth(3, r))) {
            xa_air_mk_blk(
                b,
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                nth(0, r),
                xa_air_blk_term(blk),
                xa_air_blk_attrs(blk)
            )
        } else {
            blk
        };
        xa_air_r1_rw_blks(blocks, al_wrap((b + 1)), nb, ctx, vt, nth(1, r), nth(2, r), cons(nblk, acc), (if al_truthy(&(chg)) { chg } else { nth(3, r) }))
    }
}

/// Public entry R1-A: Signed-width-aware depth-3 sar3/shl3/cmp/loadx-disp optimizer (2 rounds to expose disp folds).
// local
fn xa_air_opt_r1_sar3_once(fn_: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = blocks.len();
    let blkidx = xa_air_fn_blkidx(fn_);
    let vt = xa_air_fn_valtbl(fn_);
    let pri = if (nb <= 1) {
        vec![HashMap::new(), vec![0], map_put(HashMap::new(), 0, 0)]
    } else {
        xa_air_opt_blks_pri(blocks, blkidx)
    };
    let idom = nth(2, pri);
    let sc = xa_air_r1_scan_blks(blocks, 0, nb, HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new());
    let in_m = xa_air_r1_collect_in(blocks, 0, nb, blkidx, HashMap::new());
    let p1 = xa_air_r1_prop_blks(blocks, 0, nb, HashMap::new(), HashMap::new(), vt);
    let sw1b = xa_air_r1_prop_bparams(blocks, 0, nb, in_m, head(p1));
    let p2 = xa_air_r1_prop_blks(blocks, 0, nb, sw1b, tail(p1), vt);
    let sw2b = xa_air_r1_prop_bparams(blocks, 0, nb, in_m, head(p2));
    let len_m = xa_air_bp_objlen_def_blk(blocks, 0, nb, vt, HashMap::new());
    let pred_cnt = xa_air_opt_l_dp_pred_counts(blocks, 0, nb, blkidx, HashMap::new());
    let ult_m = xa_air_r1_collect_ult(blocks, 0, nb, blkidx, pred_cnt, len_m, HashMap::new());
    let ur = xa_air_r1_ucnt_blks(blocks, 0, nb, HashMap::new(), HashMap::new());
    let ctx = vec![
        nth(0, sc),
        sw2b,
        tail(p2),
        nth(2, sc),
        idom,
        ult_m,
        nb,
        head(ur),
        tail(ur),
        pred_cnt,
        nth(3, sc)
    ];
    let res = xa_air_r1_rw_blks(blocks, 0, nb, ctx, vt, HashMap::new(), HashMap::new(), None, None);
    if (!(al_truthy(&(nth(2, res))))) {
        fn_
    } else {
        let blks1 = nth(0, res);
        let sm = nth(1, res);
        let blks2 = (if (sm.len() == 0) { blks1 } else { xa_air_opt_apply_subst_blks(blks1, 0, nb, sm, None) });
        xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(fn_, blks2))
    }
}

/// Factor `(l.sar (l.add/l.sub v (i 8*K)) 3)` when `sw(v) <= 61` and `m8(v)` and `v` has `>= 2` such shifted uses
/// and no dominating `(l.sar v 3)` yet: insert ONE `(= _r2s_v (l.sar v 3))` right after `v`'s definition so R1-A
/// immediately collapses every `lea + sar` into constant `l.loadx`/`l.storex` displacements!
// local
fn xa_air_r2_s3f_in_blk_p(es: Val, db: Val) -> Val {
    if (es.is_none() || db.is_none()) {
        None
    } else if (nth(1, head(es)) == db) {
        true
    } else {
        xa_air_r2_s3f_in_blk_p(tail(es), db)
    }
}

// local
fn xa_air_r2_s3f_count(blocks: Vec<Val>, b: i64, nb: i64, def_m: Val, sw_m: Val, m8_m: Val, s3e_m: Val, defb_m: Val, post_p: Val, cnt_m: Val) -> Val {
    if (b >= nb) {
        cnt_m
    } else {
        xa_air_r2_s3f_count(blocks, al_wrap((b + 1)), nb, def_m, sw_m, m8_m, s3e_m, defb_m, post_p, xa_air_r2_s3f_cinsts(xa_air_blk_insts(al_vec_ref(blocks, b)), 0, (xa_air_blk_insts(al_vec_ref(blocks, b))).len(), def_m, sw_m, m8_m, s3e_m, defb_m, post_p, cnt_m))
    }
}

// local
fn xa_air_r2_s3f_cmp_var(op: Val, as_: Val, def_m: Val, sw_m: Val, m8_m: Val) -> Val {
    if (!(al_truthy(&(xa_air_s3_cmp_op_p(op))) && (xa_list_len(as_) == 2))) {
        None
    } else {
        let a0 = nth(0, as_);
        let a1 = nth(1, as_);
        if ((!((xa_air_r1_shl3_var(a0, def_m, sw_m)).is_none())) &&
            al_eq(xa_air_v_op_tag(a1), sym("var")) &&
            m8_m.contains_key(xa_air_v_op_arg1(a1)) &&
            al_truthy(&({
                let di = def_m.get(xa_air_v_op_arg1(a1));
                ((!di.is_none()) && (xa_air_inst_op(di).to_string() == "l.val.bits"))
            }))) {
            xa_air_v_op_arg1(a1)
        } else if ((!((xa_air_r1_shl3_var(a1, def_m, sw_m)).is_none())) &&
            al_eq(xa_air_v_op_tag(a0), sym("var")) &&
            m8_m.contains_key(xa_air_v_op_arg1(a0)) &&
            al_truthy(&({
                let di = def_m.get(xa_air_v_op_arg1(a0));
                ((!di.is_none()) && (xa_air_inst_op(di).to_string() == "l.val.bits"))
            }))) {
            xa_air_v_op_arg1(a0)
        } else {
            None
        }
    }
}

// local
fn xa_air_r2_s3f_cinsts(insts: Vec<Val>, i: i64, n: i64, def_m: Val, sw_m: Val, m8_m: Val, s3e_m: Val, defb_m: Val, post_p: Val, cnt_m: Val) -> Val {
    if (i >= n) {
        cnt_m
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let ok = (
            (op == "l.sar") &&
            (
                (xa_list_len(as_) == 2) &&
                (
                    al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
                    (al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) && (xa_air_v_op_arg1(nth(1, as_)) == 3))
                )
            )
        );
        let di = (if al_truthy(&(ok)) { def_m.get(xa_air_v_op_arg1(nth(0, as_))) } else { None });
        let dop = (if di.is_none() { "" } else { xa_air_inst_op(di).to_string() });
        let das = (if di.is_none() { None } else { xa_air_inst_args(di) });
        let bv = (if (((dop == "l.add") || (dop == "l.sub")) &&
            (xa_list_len(das) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, das)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(1, das)), sym("imm-i")) &&
            al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, das))))) &&
            ((xa_air_v_op_arg1(nth(1, das)) & 7) == 0)) { xa_air_v_op_arg1(nth(0, das)) } else { (if ((dop == "l.add") &&
            (xa_list_len(das) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, das)), sym("imm-i")) &&
            al_eq(xa_air_v_op_tag(nth(1, das)), sym("var")) &&
            al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(0, das))))) &&
            ((xa_air_v_op_arg1(nth(0, das)) & 7) == 0)) { xa_air_v_op_arg1(nth(1, das)) } else { None }) });
        let bv2 = if (bv.is_none() && ((dop == "l.add") || (dop == "l.sub")) && (xa_list_len(das) == 2)) {
            (if (al_eq(xa_air_v_op_tag(nth(0, das)), sym("var")) &&
                (!((xa_air_r1_shl3_var(nth(1, das), def_m, sw_m)).is_none())) &&
                al_truthy(&({
                    let bi = def_m.get(xa_air_v_op_arg1(nth(0, das)));
                    ((!bi.is_none()) && (xa_air_inst_op(bi).to_string() == "l.val.bits"))
                }))) { xa_air_v_op_arg1(nth(0, das)) } else { (if ((dop == "l.add") &&
                al_eq(xa_air_v_op_tag(nth(1, das)), sym("var")) &&
                (!((xa_air_r1_shl3_var(nth(0, das), def_m, sw_m)).is_none())) &&
                al_truthy(&({
                    let bi = def_m.get(xa_air_v_op_arg1(nth(1, das)));
                    ((!bi.is_none()) && (xa_air_inst_op(bi).to_string() == "l.val.bits"))
                }))) { xa_air_v_op_arg1(nth(1, das)) } else { None }) })
        } else {
            None
        };
        let cv = if (bv.is_none() && bv2.is_none()) {
            xa_air_r2_s3f_cmp_var(op, as_, def_m, sw_m, m8_m)
        } else {
            None
        };
        let tv = (if (!bv.is_none()) { bv } else { (if (!bv2.is_none()) { bv2 } else { cv }) });
        let dp = (if tv.is_none() { None } else { defb_m.get(tv) });
        let no_s3 = if al_truthy(&(post_p)) {
            (pairp(dp) && (!(al_truthy(&(xa_air_r2_s3f_in_blk_p(s3e_m.get(tv), head(dp)))))))
        } else {
            s3e_m.get(tv).is_none()
        };
        let good = if (!tv.is_none()) {
            if al_truthy(&(no_s3)) {
                (
                    m8_m.contains_key(tv) &&
                    ((!cv.is_none()) || (xa_air_r1_op_sw(vec![sym("var"), tv], sw_m) <= 61))
                )
            } else {
                None
            }
        } else {
            None
        };
        let w = (if bv.is_none() { 2 } else { 1 });
        let c1 = if al_truthy(&(good)) {
            {
                let old = cnt_m.get(tv);
                map_put(cnt_m, tv, (if old.is_none() { w } else { al_wrap((old + w)) }))
            }
        } else {
            cnt_m
        };
        xa_air_r2_s3f_cinsts(insts, al_wrap((i + 1)), n, def_m, sw_m, m8_m, s3e_m, defb_m, post_p, c1)
    }
}

// local
fn xa_air_r2_s3f_ins_blk(insts: Vec<Val>, i: i64, n: i64, want_m: Val, vt: Val, acc: Val, chg: Val) -> Val {
    if (i >= n) {
        cons((if al_truthy(&(chg)) { xa_air_list_to_vec(reverse(acc)) } else { insts }), chg)
    } else {
        let ins = al_vec_ref(insts, i);
        let ds = xa_air_inst_dsts(ins);
        let dn = (if (pairp(ds) && tail(ds).is_none()) { xa_air_v_dst_name(head(ds)) } else { None });
        let hit = ((!dn.is_none()) && want_m.contains_key(dn));
        if (!al_truthy(&(hit))) {
            xa_air_r2_s3f_ins_blk(insts, al_wrap((i + 1)), n, want_m, vt, cons(ins, acc), chg)
        } else {
            let snm = want_m.get(dn);
            let sins = xa_air_mk_inst(
                vec![vec![snm, "i64"]],
                "l.sar",
                vec![vec![sym("var"), dn], vec![sym("imm-i"), 3]],
                None,
                None,
                None
            );
            xa_air_r2_s3f_ins_blk(insts, al_wrap((i + 1)), n, want_m, vt, cons(sins, cons(ins, acc)), true)
        }
    }
}

// local
fn xa_air_r2_s3f_blks(blocks: Vec<Val>, b: i64, nb: i64, want_m: Val, vt: Val, acc: Val, chg: Val) -> Val {
    if (b >= nb) {
        cons(xa_air_list_to_vec(reverse(acc)), chg)
    } else {
        let blk = al_vec_ref(blocks, b);
        let r = xa_air_r2_s3f_ins_blk(xa_air_blk_insts(blk), 0, xa_air_blk_insts(blk).len(), want_m, vt, None, None);
        let nbk = if al_truthy(&(tail(r))) {
            xa_air_mk_blk(
                b,
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                head(r),
                xa_air_blk_term(blk),
                xa_air_blk_attrs(blk)
            )
        } else {
            blk
        };
        xa_air_r2_s3f_blks(blocks, al_wrap((b + 1)), nb, want_m, vt, cons(nbk, acc), (if al_truthy(&(chg)) { chg } else { tail(r) }))
    }
}

// local
fn xa_air_r2_s3f_want(ks: Val, cnt_m: Val, vt: Val, taken: Val, m: Val) -> Val {
    if ks.is_none() {
        m
    } else {
        let k = head(ks);
        if (cnt_m.get(k) >= 2) {
            let snm = xa_air_opt_loop_fresh_blk(concat("_r2s_", k), "", 0, vt, taken);
            xa_air_r2_s3f_want(tail(ks), cnt_m, vt, map_put(taken, snm, true), map_put(m, k, snm))
        } else {
            xa_air_r2_s3f_want(tail(ks), cnt_m, vt, taken, m)
        }
    }
}

// local
fn xa_air_r2_s3_factor_fn(fn_: Val, post_p: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = blocks.len();
    let vt = xa_air_fn_valtbl(fn_);
    let sc = xa_air_r1_scan_blks(blocks, 0, nb, HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new());
    let p1 = xa_air_r1_prop_blks(blocks, 0, nb, HashMap::new(), HashMap::new(), vt);
    let cnt_m = xa_air_r2_s3f_count(blocks, 0, nb, nth(0, sc), head(p1), tail(p1), nth(2, sc), nth(1, sc), post_p, HashMap::new());
    let want_m = xa_air_r2_s3f_want(map_keys(cnt_m), cnt_m, vt, HashMap::new(), HashMap::new());
    if (want_m.len() == 0) {
        fn_
    } else {
        let r = xa_air_r2_s3f_blks(blocks, 0, nb, want_m, vt, None, None);
        if al_truthy(&(tail(r))) {
            xa_air_opt_rebuild_fn(fn_, head(r))
        } else {
            fn_
        }
    }
}

pub fn xa_air_opt_r1_sar3_fn_ex(fn_: Val, post_p: Val) -> Val {
    if (!al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) {
        fn_
    } else {
        let f0 = xa_air_r2_s3_factor_fn(fn_, post_p);
        let f1 = xa_air_opt_r1_sar3_once(f0);
        if (al_eq(f1, f0) && al_eq(f0, fn_)) {
            fn_
        } else {
            xa_air_opt_r1_sar3_once(f1)
        }
    }
}

pub fn xa_air_opt_r1_sar3_fn(fn_: Val) -> Val {
    xa_air_opt_r1_sar3_fn_ex(fn_, None)
}

