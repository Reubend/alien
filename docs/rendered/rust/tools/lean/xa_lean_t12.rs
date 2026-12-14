// [Alien pure view (rust) | 102 fns, 0 structs | 0 effectful]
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

/// Byte-wise `<` on two strings, used to canonicalize symbol-union member lists so
/// two spellings of one closed union produce the identical internal kind.
// local
fn xal_t12_str_lt_loop(a: String, b: String, i: i64, na: i64, nb: i64) -> bool {
    if (i >= na) {
        (nb > na)
    } else if (i >= nb) {
        None
    } else {
        let ca = al_at(a, i);
        let cb = al_at(b, i);
        if (ca < cb) {
            true
        } else if (ca > cb) {
            None
        } else {
            xal_t12_str_lt_loop(a, b, al_wrap((i + 1)), na, nb)
        }
    }
}

/// Total order on member names; `xal-t12-sort-strs` relies on it for a canonical kind.
// local
fn xal_t12_str_lt_p(a: String, b: String) -> bool {
    xal_t12_str_lt_loop(a, b, 0, a.len(), b.len())
}

/// Inserts one name into an already sorted list, keeping the ascending order.
// local
fn xal_t12_insert_str(x: String, xs: Vec<String>, acc: Vec<String>) -> Vec<String> {
    if xs.is_none() {
        xal_rev_append(acc, vec![x])
    } else if al_truthy(&(xal_t12_str_lt_p(x, head(xs)))) {
        xal_rev_append(acc, cons(x, xs))
    } else {
        xal_t12_insert_str(x, tail(xs), cons(head(xs), acc))
    }
}

/// Insertion-sorts member names; unions are tiny, so the quadratic cost is irrelevant.
// local
fn xal_t12_sort_strs(xs: Vec<String>, acc: Vec<String>) -> Vec<String> {
    if xs.is_none() {
        acc
    } else {
        xal_t12_sort_strs(tail(xs), xal_t12_insert_str(head(xs), acc, None))
    }
}

/// Reports the first name repeated in a sorted list, so a duplicate union arm is rejected
/// instead of being silently de-duplicated.
// local
fn xal_t12_sorted_dup(xs: Vec<String>) -> Option<String> {
    if xs.is_none() {
        None
    } else if tail(xs).is_none() {
        None
    } else if (head(xs) == head(tail(xs))) {
        head(xs)
    } else {
        xal_t12_sorted_dup(tail(xs))
    }
}

/// A singleton symbol literal names a REAL symbol: `'nil`, `'t` and an empty name are not types.
// local
fn xal_t12_sym_ok_p(s: Val) -> bool {
    (symbolp(s) && ((!s.is_none()) && ((!(al_eq(s, true))) && (s.to_string().len() > 0))))
}

/// Recognizes the reader form of `'x`, whatever the quoted datum turns out to be.
// local
fn xal_t12_quote_form_p(ty: Val) -> bool {
    if pairp(ty) {
        if al_truthy(&(xal_proper_list_p(ty))) {
            ((xal_proper_list_len(ty) == 2) && al_eq(head(ty), sym("quote")))
        } else {
            None
        }
    } else {
        None
    }
}

/// Interned name of a valid singleton symbol literal type, or nil when the quoted datum is
/// not a real symbol (`'nil`, `'t`, `'(a b)`, `'"s"`, `'3` all yield nil).
pub fn xal_t12_symlit_name(ty: Val) -> Option<String> {
    if (al_truthy(&(xal_t12_quote_form_p(ty))) && al_truthy(&(xal_t12_sym_ok_p(head(tail(ty)))))) {
        head(tail(ty)).to_string()
    } else {
        None
    }
}

/// Collects member names of a union whose arms are ALL singleton symbol literals;
/// nil as soon as one arm is an ordinary type, which marks the union as mixed, not closed.
// local
fn xal_t12_union_names(xs: Val, acc: Vec<String>) -> Option<Vec<String>> {
    if xs.is_none() {
        reverse(acc)
    } else if (!pairp(xs)) {
        None
    } else {
        let nm = xal_t12_symlit_name(head(xs));
        if nm.is_none() {
            None
        } else {
            xal_t12_union_names(tail(xs), cons(nm, acc))
        }
    }
}

/// Is this type expression an `(or ...)` head, under any accepted spelling?
// local
fn xal_t12_or_head_p(ty: Val) -> bool {
    if pairp(ty) {
        if al_truthy(&(xal_proper_list_p(ty))) {
            (
                symbolp(head(ty)) &&
                (
                    (!head(ty).is_none()) &&
                    ((!(al_eq(head(ty), true))) && (string_downcase(head(ty).to_string()) == "or"))
                )
            )
        } else {
            None
        }
    } else {
        None
    }
}

/// Raw (unsorted, possibly duplicated) member names of a closed singleton symbol union,
/// covering both the one-member spelling `'ok` and `(or 'get 'post)`.
// local
fn xal_t12_raw_symset(ty: Val) -> Option<Vec<String>> {
    let one = xal_t12_symlit_name(ty);
    if (!one.is_none()) {
        vec![one]
    } else if al_truthy(&(xal_t12_or_head_p(ty))) {
        xal_t12_union_names(tail(ty), None)
    } else {
        None
    }
}

/// Drops repeated names from an already sorted list, so the canonical kind really is duplicate
/// free (the duplicate-preserving sort is what `xal-t12-symtype-error` needs to REPORT them).
// local
fn xal_t12_dedup_sorted(xs: Vec<String>, acc: Vec<String>) -> Vec<String> {
    if xs.is_none() {
        reverse(acc)
    } else if (pairp(acc) && (head(xs) == head(acc))) {
        xal_t12_dedup_sorted(tail(xs), acc)
    } else {
        xal_t12_dedup_sorted(tail(xs), cons(head(xs), acc))
    }
}

/// Cross-tool parity caps from the shared SPEC: at most 512 arms in a closed symbol union and at
/// most 64 predicates in a refinement, so no tool can be driven past another's limit.
pub fn xal_t12_max_union_arms() -> i64 {
    512
}

/// Predicate-count cap of one refinement, shared with `alien-verify` and `alien-opt`.
pub fn xal_t12_max_preds() -> i64 {
    64
}

/// Canonical internal kind `(symset "a" "b" ...)` of a closed singleton symbol union, with
/// members sorted and de-duplicated; nil for every other type expression (a mixed union
/// included, since only a closed union drives `case` exhaustiveness).
pub fn xal_t12_symset_kind(ty: Val) -> Val {
    let raw = xal_t12_raw_symset(ty);
    if raw.is_none() {
        None
    } else {
        cons(sym("symset"), xal_t12_dedup_sorted(xal_t12_sort_strs(raw, None), None))
    }
}

/// Does this internal kind descriptor carry a closed singleton symbol union?
pub fn xal_t12_symset_kind_p(k: Val) -> bool {
    if pairp(k) {
        if al_truthy(&(xal_proper_list_p(k))) {
            (al_eq(head(k), sym("symset")) && pairp(tail(k)))
        } else {
            None
        }
    } else {
        None
    }
}

/// Member name list of a `(symset ...)` kind.
pub fn xal_t12_symset_members(k: Val) -> Vec<String> {
    if al_truthy(&(xal_t12_symset_kind_p(k))) {
        tail(k)
    } else {
        None
    }
}

/// Is `x` one of the member names? Membership drives both `case` reachability and subkinding.
pub fn xal_t12_member_p(x: String, xs: Vec<String>) -> bool {
    if xs.is_none() {
        None
    } else if (x == head(xs)) {
        true
    } else {
        xal_t12_member_p(x, tail(xs))
    }
}

/// Keeps a typed call site that passes a symbol literal (or a branch over several) to a
/// closed-symbol-union position on the typed lane instead of dropping the caller to the AVal
/// model. Every receiving position of a closed union carries its membership as a kernel-checked
/// obligation (a parameter as `_h_reqN`, a return or a constructor field as a `_spec` conjunct),
/// so a member argument is discharged and a non-member such as `'delete` is REFUTED by the Lean
/// kernel rather than silently skipped. Membership is deliberately not pre-filtered here: the
/// kernel, not this classifier, is what decides it.
pub fn xal_t12_symset_flow_ok_p(actual: Val, expected: Val) -> bool {
    if al_truthy(&(xal_t12_symset_kind_p(actual))) {
        xal_t12_symset_kind_p(expected)
    } else {
        None
    }
}

/// Least upper bound of two closed-symbol-union kinds at a control-flow merge, so
/// `(if c 'get 'post)` is kinded `(symset "get" "post")` rather than failing to join two
/// one-member kinds; members stay sorted and de-duplicated to keep kinds comparable with `equal`.
pub fn xal_t12_symset_join(a: Val, b: Val) -> Val {
    if (!(al_truthy(&(xal_t12_symset_kind_p(a))) && al_truthy(&(xal_t12_symset_kind_p(b))))) {
        None
    } else {
        cons(
            sym("symset"),
            xal_t12_dedup_sorted(xal_t12_sort_strs(xal_append_fast(xal_t12_symset_members(a), xal_t12_symset_members(b)), None), None)
        )
    }
}

/// Rejects the malformed singleton-symbol spellings with a precise message; nil when the type
/// expression is either a well-formed closed union or simply not a symbol-literal type at all.
pub fn xal_t12_symtype_error(ty: Val) -> Option<String> {
    if (al_truthy(&(xal_t12_quote_form_p(ty))) && xal_t12_symlit_name(ty).is_none()) {
        concat("Type error: singleton symbol literal type must quote a real symbol, not ", format_sexp(head(tail(ty))))
    } else if (al_truthy(&(xal_t12_or_head_p(ty))) &&
        (xal_proper_list_len(tail(ty)) > xal_t12_max_union_arms())) {
        concat("Type error: singleton symbol union exceeds the ", xal_t12_max_union_arms().to_string(), " arm cap")
    } else if (!al_truthy(&(xal_t12_or_head_p(ty)))) {
        None
    } else if (al_truthy(&(xal_t12_union_has_nested_or_p(tail(ty)))) &&
        al_truthy(&(xal_t12_mentions_symlit_p(ty)))) {
        concat("Type error: nested union ", format_sexp(ty), " may not carry singleton symbol literals; write one flat (or ...)")
    } else if (!xal_t12_union_dup_error(ty).is_none()) {
        xal_t12_union_dup_error(ty)
    } else {
        let raw = xal_t12_raw_symset(ty);
        if raw.is_none() {
            None
        } else if (xal_proper_list_len(raw) == 1) {
            concat("Type error: one-arm singleton symbol union ", format_sexp(ty), " is not a union; write ", format_sexp(head(tail(ty))))
        } else {
            let dup = xal_t12_sorted_dup(xal_t12_sort_strs(raw, None));
            if dup.is_none() {
                None
            } else {
                concat("Type error: duplicate member '", dup, " in singleton symbol union ", format_sexp(ty))
            }
        }
    }
}

/// Message naming a symbol-literal arm repeated in a union, whether or not the union is closed.
// local
fn xal_t12_union_dup_error(ty: Val) -> Option<String> {
    let dup = xal_t12_sorted_dup(xal_t12_sort_strs(xal_t12_union_symlits(tail(ty), None), None));
    if dup.is_none() {
        None
    } else {
        concat("Type error: duplicate member '", dup, " in singleton symbol union ", format_sexp(ty))
    }
}

/// Member names of the singleton symbol arms of a union, ordinary type arms skipped.  A duplicate
/// among them is rejected whether or not the union is closed.
// local
fn xal_t12_union_symlits(xs: Val, acc: Vec<String>) -> Vec<String> {
    if (!pairp(xs)) {
        reverse(acc)
    } else {
        let nm = xal_t12_symlit_name(head(xs));
        xal_t12_union_symlits(tail(xs), (if nm.is_none() { acc } else { cons(nm, acc) }))
    }
}

/// Is one of this union's arms itself an `(or ...)`?  A nested union carrying symbol literals is
/// rejected rather than flattened, so both tools read one flat member list.
// local
fn xal_t12_union_has_nested_or_p(xs: Val) -> bool {
    if (!pairp(xs)) {
        None
    } else if al_truthy(&(xal_t12_or_head_p(head(xs)))) {
        true
    } else {
        xal_t12_union_has_nested_or_p(tail(xs))
    }
}

/// Does a type expression mention a singleton symbol literal anywhere?
// local
fn xal_t12_mentions_symlit_p(ty: Val) -> bool {
    if (!xal_t12_symlit_name(ty).is_none()) {
        true
    } else if (!pairp(ty)) {
        None
    } else if (!al_truthy(&(xal_proper_list_p(ty)))) {
        None
    } else {
        xal_t12_mentions_symlit_list(tail(ty))
    }
}

/// Scans a type-argument list for a singleton symbol literal.
// local
fn xal_t12_mentions_symlit_list(xs: Val) -> bool {
    if (!pairp(xs)) {
        None
    } else if al_truthy(&(xal_t12_mentions_symlit_p(head(xs)))) {
        true
    } else {
        xal_t12_mentions_symlit_list(tail(xs))
    }
}

/// Does any nested position of a type expression hold a quoted symbol? A singleton symbol type
/// is only valid in parameter, return, field and alias-target position, so a nested one is rejected.
pub fn xal_t12_nested_symlit_p(ty: Val, top_p: bool) -> bool {
    if al_truthy(&(xal_t12_quote_form_p(ty))) {
        (!al_truthy(&(top_p)))
    } else if (!pairp(ty)) {
        None
    } else if (!al_truthy(&(xal_proper_list_p(ty)))) {
        None
    } else if (al_truthy(&(top_p)) && al_truthy(&(xal_t12_or_head_p(ty)))) {
        xal_t12_nested_symlit_top_list(tail(ty))
    } else {
        xal_t12_nested_symlit_list(tail(ty))
    }
}

/// Applies the nested-position test to union arms, which inherit the union's own position.
pub fn xal_t12_nested_symlit_top_list(xs: Val) -> bool {
    if (!pairp(xs)) {
        None
    } else if al_truthy(&(xal_t12_nested_symlit_p(head(xs), true))) {
        true
    } else {
        xal_t12_nested_symlit_top_list(tail(xs))
    }
}

/// Scans a type-argument list for a quoted symbol in a position nothing can discharge.
pub fn xal_t12_nested_symlit_list(xs: Val) -> bool {
    if (!pairp(xs)) {
        None
    } else if al_truthy(&(xal_t12_nested_symlit_p(head(xs), None))) {
        true
    } else {
        xal_t12_nested_symlit_list(tail(xs))
    }
}

/// A binder must be a real symbol that is not a builtin type name.  It deliberately does NOT have
/// to differ from a declared type name: Alien folds symbol case, so `(type P (i64 p ...))` reads as
/// `(type p (i64 p ...))`, and there the binder SHADOWS the alias inside the predicate.  The base is
/// constrained separately by `xal-t12-atomic-base-p`, so nothing is confused by allowing this.
// local
fn xal_t12_binder_ok_p(b: Val, tmap: Val) -> bool {
    (
        symbolp(b) &&
        (
            (!b.is_none()) &&
            (
                (!(al_eq(b, true))) &&
                (
                    (!(al_eq(b, sym("_")))) &&
                    (
                        (b.to_string().len() > 0) &&
                        ((!al_truthy(&(xal_known_type_sym_p(b)))) && (true || tmap.is_none()))
                    )
                )
            )
        )
    )
}

/// Binder hygiene: a refinement binder may not shadow a declared type, struct, ADT or variant name,
/// nor a builtin operation.  The alias's OWN name is the one exemption, because Alien folds symbol
/// case and module flattening qualifies a binder and its alias to the same symbol, so
/// `(type P (i64 p (>= p 1)))` is a legitimate shadow of the alias inside its own predicate.
pub fn xal_t12_binder_hygiene_error(b: Val, blocked: HashMap<Val, bool>, self_: Val) -> Option<String> {
    if ((!self_.is_none()) && al_eq(b, self_)) {
        None
    } else if blocked.contains_key(b) {
        concat("Type error: refinement binder ", b.to_string(), " shadows a declared type, struct, ADT or variant name")
    } else if (al_truthy(&(xal_pure_builtin_p(b))) || al_truthy(&(xal_impure_op_p(b)))) {
        concat("Type error: refinement binder ", b.to_string(), " shadows the builtin operation ", b.to_string())
    } else {
        None
    }
}

/// Reports a refinement that declares more predicates than the shared cross-tool cap allows.
pub fn xal_t12_pred_cap_error(ty: Val) -> Option<String> {
    if (xal_proper_list_len(tail(tail(ty))) <= xal_t12_max_preds()) {
        None
    } else {
        concat("Type error: refinement ", format_sexp(head(ty)), " exceeds the ", xal_t12_max_preds().to_string(), " predicate cap")
    }
}

/// A refinement base must name an ATOMIC type: a builtin scalar, or a declared 0-arity user type or
/// refinement alias.  Container and length-indexed heads are excluded, so `(i64-vec N)` and
/// `(map a (> a 1))` keep their ordinary readings instead of being parsed as refinements.
// local
fn xal_t12_atomic_base_p(b: Val, tmap: Val) -> bool {
    if (!(symbolp(b) && (!b.is_none()) && (!(al_eq(b, true))))) {
        None
    } else {
        let s = string_downcase(b.to_string());
        if (s == "i64") {
            true
        } else {
            if (s == "int") {
                true
            } else {
                if (s == "integer") {
                    true
                } else {
                    if (s == "fixnum") {
                        true
                    } else {
                        if (s == "f64") {
                            true
                        } else {
                            if (s == "float") {
                                true
                            } else {
                                if (s == "bool") {
                                    true
                                } else {
                                    if (s == "boolean") {
                                        true
                                    } else {
                                        if (s == "str") {
                                            true
                                        } else {
                                            if (s == "string") {
                                                true
                                            } else {
                                                if (s == "sym") {
                                                    true
                                                } else {
                                                    if (s == "symbol") {
                                                        true
                                                    } else {
                                                        if (s == "num") {
                                                            true
                                                        } else {
                                                            if (s == "number") {
                                                                true
                                                            } else {
                                                                if (!al_truthy(&(xal_known_type_sym_p(b)))) {
                                                                    if (!tmap.is_none()) {
                                                                        (if tmap.contains_key(b) { xal_tmap_entry_is_zero_p(tmap.get(b)) } else { None })
                                                                    } else {
                                                                        None
                                                                    }
                                                                } else {
                                                                    None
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

/// Recognizes the GRAMMAR-LOCKed refinement shape: a proper list of length >= 3 whose head is a
/// symbol naming a base type, whose second element is a fresh binder and whose remaining
/// elements are all pairs (pure boolean contract expressions over the binder).
pub fn xal_t12_refine_form_p(ty: Val, tmap: Val) -> bool {
    if pairp(ty) {
        if al_truthy(&(xal_proper_list_p(ty))) {
            if (xal_proper_list_len(ty) >= 3) {
                if al_truthy(&(xal_t12_atomic_base_p(head(ty), tmap))) {
                    if al_truthy(&(xal_t12_binder_ok_p(head(tail(ty)), tmap))) {
                        xal_t12_all_pairs_p(tail(tail(ty)))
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

/// Every predicate of a refinement must be a compound form; a bare symbol or literal is not one.
pub fn xal_t12_all_pairs_p(xs: Val) -> bool {
    if xs.is_none() {
        true
    } else if (!pairp(xs)) {
        None
    } else if (!pairp(head(xs))) {
        None
    } else {
        xal_t12_all_pairs_p(tail(xs))
    }
}

/// Flags the length-2 spelling `(i64 p)`, which carries no predicate and is therefore rejected
/// rather than silently treated as an ordinary alias with a stray binder.
pub fn xal_t12_refine_zero_pred_p(ty: Val, tmap: Val) -> bool {
    if pairp(ty) {
        if al_truthy(&(xal_proper_list_p(ty))) {
            if (xal_proper_list_len(ty) == 2) {
                if al_truthy(&(xal_t12_atomic_base_p(head(ty), tmap))) {
                    xal_t12_binder_ok_p(head(tail(ty)), tmap)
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

/// Collects every symbol occurring anywhere in a form, used to build the parameter and
/// lexically-bound name sets the pass compares against.
pub fn xal_t12_syms_loop(work: Vec<Val>, acc: HashMap<Val, bool>) -> HashMap<Val, bool> {
    if work.is_none() {
        acc
    } else {
        let e = head(work);
        let rem = tail(work);
        if (symbolp(e) && (!e.is_none()) && (!(al_eq(e, true)))) {
            xal_t12_syms_loop(rem, map_put(acc, e, true))
        } else if pairp(e) {
            xal_t12_syms_loop(cons(head(e), cons(tail(e), rem)), acc)
        } else {
            xal_t12_syms_loop(rem, acc)
        }
    }
}

/// Is every value position of a refinement predicate the binder, a literal or a name a predicate `let` binds
/// (Wave-T21 Section 5.5; such names are renamed fresh before substitution)? Any other name is REJECTED:
/// substituting the subject for the binder would capture it and yield a vacuous hypothesis such as `x < x`.
pub fn xal_t12_pred_closed_p(e: Val, binder: Val) -> bool {
    xal_t21_pred_closed_p(e, binder)
}

/// Applies the closed-predicate test across an argument or predicate list.
pub fn xal_t12_pred_closed_list(xs: Val, binder: Val) -> bool {
    if (!pairp(xs)) {
        true
    } else if al_truthy(&(xal_t12_pred_closed_p(head(xs), binder))) {
        xal_t12_pred_closed_list(tail(xs), binder)
    } else {
        None
    }
}

/// Reports the refinement whose predicates are not closed over their own binder, naming the
/// offending type so the author can see which predicate leaks a free name.
pub fn xal_t12_refine_open_error(ty: Val) -> Option<String> {
    if al_truthy(&(xal_t12_pred_closed_list(tail(tail(ty)), head(tail(ty))))) {
        None
    } else {
        concat("Type error: refinement predicate in ", format_sexp(ty), " mentions a name other than its ", "binder ", head(tail(ty)).to_string(), "; a refinement predicate must be closed over its binder")
    }
}

/// Rewrites every occurrence of the refinement binder to the concrete subject expression.
/// Quoted data is rewritten too only when it is not a `quote` form, so `'p` keeps its meaning.
pub fn xal_t12_subst(e: Val, from: Val, to: Val) -> Val {
    if al_eq(e, from) {
        to
    } else if al_truthy(&(xal_t12_quote_form_p(e))) {
        e
    } else if pairp(e) {
        cons(xal_t12_subst(head(e), from, to), xal_t12_subst(tail(e), from, to))
    } else {
        e
    }
}

/// Substitutes the binder across a whole predicate list.
pub fn xal_t12_subst_list(xs: Val, from: Val, to: Val, acc: Vec<Val>) -> Vec<Val> {
    if (!pairp(xs)) {
        reverse(acc)
    } else {
        xal_t12_subst_list(tail(xs), from, to, cons(xal_t12_subst(head(xs), from, to), acc))
    }
}

/// Folds a predicate list into one contract expression: a single predicate stays as written and
/// several become the implicit conjunction the grammar lock prescribes.
pub fn xal_t12_conj(preds: Val) -> Val {
    if (!pairp(preds)) {
        None
    } else if tail(preds).is_none() {
        head(preds)
    } else {
        cons(sym("and"), preds)
    }
}

/// The six Wave-T9B length-indexed families and nothing else: `(vec T N)` plus the five packed
/// lanes.  Returns the canonical family name for a type head, or nil.
pub fn xal_t12_vec_family(hd: Val) -> Option<String> {
    if (!symbolp(hd)) {
        None
    } else {
        let s = xal_unbang_type_str(hd);
        if ((s == "vec") || (s == "vector")) {
            "vec"
        } else if (s == "i64-vec") {
            "i64-vec"
        } else if (s == "i32-vec") {
            "i32-vec"
        } else if (s == "u8-vec") {
            "u8-vec"
        } else if (s == "f32-vec") {
            "f32-vec"
        } else if (s == "f64-vec") {
            "f64-vec"
        } else {
            None
        }
    }
}

/// Length operator the verifier MODELS for a family; nil for the two float lanes, whose length
/// is unmodelled and therefore contributes neither an assumption nor an obligation.
pub fn xal_t12_family_lenop(fam: String) -> Option<Symbol> {
    if (fam == "vec") {
        sym("vec-len")
    } else if (fam == "i64-vec") {
        sym("i64-vec-len")
    } else if (fam == "i32-vec") {
        sym("i32-vec-len")
    } else if (fam == "u8-vec") {
        sym("u8-vec-len")
    } else {
        None
    }
}

/// Index position of the length slot for a family: `(vec T N)` carries it second, the packed
/// lanes first.  Returns -1 when the arity does not match a length-indexed spelling.
// local
fn xal_t12_len_slot(fam: String, nargs: i64) -> i64 {
    if ((fam == "vec") && (nargs == 2)) {
        1
    } else if ((!(fam == "vec")) && (nargs == 1)) {
        0
    } else {
        -1
    }
}

/// Splits a top-level length-indexed vector type into `(family . length-expression)`, or nil when
/// the type is not one of the six families applied with a length slot.
pub fn xal_t12_vec_type_parts(ty: Val) -> Val {
    if (!(pairp(ty) && al_truthy(&(xal_proper_list_p(ty))) && symbolp(head(ty)))) {
        None
    } else {
        let fam = xal_t12_vec_family(head(ty));
        let args = tail(ty);
        let n = xal_proper_list_len(args);
        if fam.is_none() {
            None
        } else {
            let slot = xal_t12_len_slot(fam, n);
            if (slot < 0) {
                None
            } else {
                cons(fam, nth(slot, args))
            }
        }
    }
}

/// Length variable carried at the top level of a type, when that symbol is bound by the enclosing
/// generic header.  A literal length, an unbound symbol and a non-vector type all yield nil.
pub fn xal_t12_type_lenvar(ty: Val, tparams: Val) -> Option<Symbol> {
    let parts = xal_t12_vec_type_parts(ty);
    if parts.is_none() {
        None
    } else {
        let lv = tail(parts);
        if (symbolp(lv) && (!lv.is_none()) && (!(al_eq(lv, true))) && (!((member(lv, tparams)).is_none()))) {
            lv
        } else {
            None
        }
    }
}

/// A length slot holding a symbol the enclosing header does NOT bind is a free length variable and
/// must be rejected fail closed rather than read as an element type or ignored.
pub fn xal_t12_free_lenvar(ty: Val, tparams: Val) -> Option<Symbol> {
    let parts = xal_t12_vec_type_parts(ty);
    if parts.is_none() {
        None
    } else {
        let lv = tail(parts);
        if (symbolp(lv) &&
            (!lv.is_none()) &&
            (!(al_eq(lv, true))) &&
            (!(al_eq(lv, sym("_")))) &&
            (member(lv, tparams)).is_none() &&
            xal_vec_len_lit_p(lv).is_none()) {
            lv
        } else {
            None
        }
    }
}

/// Type arguments of a length-indexed type with its LENGTH slot removed, so a length variable can
/// be looked for in every other position of the same type.
// local
fn xal_t12_vec_nonlen_args(ty: Val, idx: i64, slot: i64, acc: Vec<Val>) -> Vec<Val> {
    if (!pairp(ty)) {
        reverse(acc)
    } else {
        xal_t12_vec_nonlen_args(tail(ty), al_wrap((idx + 1)), slot, (if (idx == slot) { acc } else { cons(head(ty), acc) }))
    }
}

/// Does a type mention `lv` anywhere OTHER than in its own top-level length slot?  A header
/// parameter is either a length variable or an element type variable, never both, so any such
/// mention is a clash and is rejected fail closed.
pub fn xal_t12_ty_nonlen_mentions_p(ty: Val, lv: Val) -> bool {
    if al_eq(ty, lv) {
        true
    } else if (!pairp(ty)) {
        None
    } else if (!al_truthy(&(xal_proper_list_p(ty)))) {
        None
    } else {
        let parts = xal_t12_vec_type_parts(ty);
        if parts.is_none() {
            xal_t12_ty_nonlen_list(tail(ty), lv)
        } else {
            xal_t12_ty_nonlen_list(xal_t12_vec_nonlen_args(tail(ty), 0, xal_t12_len_slot_of(ty), None), lv)
        }
    }
}

/// Scans a type-argument list for a non-length mention of a length variable.
pub fn xal_t12_ty_nonlen_list(xs: Val, lv: Val) -> bool {
    if (!pairp(xs)) {
        None
    } else if al_truthy(&(xal_t12_ty_nonlen_mentions_p(head(xs), lv))) {
        true
    } else {
        xal_t12_ty_nonlen_list(tail(xs), lv)
    }
}

/// Argument index of the length slot of a length-indexed type (`-1` when it has none).
pub fn xal_t12_len_slot_of(ty: Val) -> i64 {
    if (!(pairp(ty) && al_truthy(&(xal_proper_list_p(ty))) && symbolp(head(ty)))) {
        -1
    } else {
        let fam = xal_t12_vec_family(head(ty));
        if fam.is_none() {
            -1
        } else {
            xal_t12_len_slot(fam, xal_proper_list_len(tail(ty)))
        }
    }
}

/// Builds the modelled length term `(<lenop> subject)` for a length-indexed type, or nil on an
/// unmodelled float lane.
pub fn xal_t12_len_term(ty: Val, subject: Val) -> Val {
    let parts = xal_t12_vec_type_parts(ty);
    if parts.is_none() {
        None
    } else {
        let op = xal_t12_family_lenop(head(parts));
        if op.is_none() {
            None
        } else {
            vec![op, subject]
        }
    }
}

/// Could this length slot hold a symbolic length variable? Used where the enclosing header is not
/// available; the signature audit still rejects a symbol the header does not bind.
pub fn xal_t12_len_sym_p(n: Val) -> bool {
    (
        symbolp(n) &&
        (
            (!n.is_none()) &&
            ((!(al_eq(n, true))) && ((!(al_eq(n, sym("_")))) && (!al_truthy(&(xal_known_type_sym_p(n))))))
        )
    )
}

/// Accepts a length slot that is either a literal within the existing cap or a symbol the type
/// environment binds as a 0-arity parameter, so a genuinely free symbol stays rejected.
pub fn xal_t12_vlen_slot_ok_p(n: Val, tmap: Val) -> bool {
    if (!xal_vec_len_lit_p(n).is_none()) {
        true
    } else {
        al_or(
            if al_truthy(&(xal_t12_len_sym_p(n))) {
                if (!tmap.is_none()) {
                    (if tmap.contains_key(n) { xal_tmap_entry_is_zero_p(tmap.get(n)) } else { None })
                } else {
                    None
                }
            } else {
                None
            },
            || xal_t21c_lin_slot_ok_p(n, tmap)
        )
    }
}

/// Is this internal kind a symbol-valued one? Both plain `sym` and a closed `(symset ...)` are
/// `AVal` in Lean, so equality between them is ordinary AVal equality.
pub fn xal_t12_symish_p(k: Val) -> bool {
    (if al_eq(k, sym("sym")) { true } else { xal_t12_symset_kind_p(k) })
}

/// Are two operand kinds admissible for `eq` / `equal` as symbol values? `AVal` has decidable
/// equality in the prelude and the runtime compares interned symbols by value, so the model agrees.
pub fn xal_t12_sym_cmp_ok_p(a: Val, b: Val) -> bool {
    (if al_truthy(&(xal_t12_symish_p(a))) { xal_t12_symish_p(b) } else { None })
}

/// Every bare-symbol key of one `case` arm, or nil when the arm carries a key the closed-union
/// translation cannot turn into an `AVal.sym` test.
// local
fn xal_t12_arm_key_names(ks: Val, acc: Vec<String>) -> Option<Vec<String>> {
    if (!pairp(ks)) {
        reverse(acc)
    } else if al_truthy(&(xal_t12_sym_ok_p(head(ks)))) {
        xal_t12_arm_key_names(tail(ks), cons(head(ks).to_string(), acc))
    } else {
        None
    }
}

/// Accumulates the member names an arm list covers; nil as soon as an arm is a catch-all or carries
/// a key that is not a bare symbol, since neither case needs the last-arm rewrite.
// local
fn xal_t12_cover_loop(cls: Val, acc: HashMap<String, bool>) -> Option<HashMap<String, bool>> {
    if (!pairp(cls)) {
        acc
    } else {
        let cl = head(cls);
        if (!(pairp(cl) && pairp(tail(cl)))) {
            None
        } else if (al_eq(head(cl), true) || al_eq(head(cl), sym("else"))) {
            None
        } else {
            let keys = head(cl);
            let nms = xal_t12_arm_key_names((if (pairp(keys) && al_truthy(&(xal_proper_list_p(keys)))) { keys } else { vec![keys] }), None);
            if nms.is_none() {
                None
            } else {
                xal_t12_cover_loop(tail(cls), xal_t12_put_names(nms, acc))
            }
        }
    }
}

/// Adds a list of covered member names to the coverage set.
// local
fn xal_t12_put_names(nms: Vec<String>, acc: HashMap<String, bool>) -> HashMap<String, bool> {
    if nms.is_none() {
        acc
    } else {
        xal_t12_put_names(tail(nms), map_put(acc, head(nms), true))
    }
}

/// Is every member of the closed union covered by the accumulated arm keys?
// local
fn xal_t12_covers_all_p(members: Vec<String>, seen: HashMap<String, bool>) -> bool {
    if members.is_none() {
        true
    } else if seen.contains_key(head(members)) {
        xal_t12_covers_all_p(tail(members), seen)
    } else {
        None
    }
}

/// Replaces the key list of the final clause with `else`.
// local
fn xal_t12_last_as_else(cls: Val, acc: Vec<Val>) -> Val {
    if (!pairp(cls)) {
        reverse(acc)
    } else if tail(cls).is_none() {
        xal_rev_append(acc, vec![cons(sym("else"), tail(head(cls)))])
    } else {
        xal_t12_last_as_else(tail(cls), cons(head(cls), acc))
    }
}

/// Drops one member name from a sorted singleton-symbol member list, used by false-branch `(eq x 's)` narrowing.
pub fn xal_t12_drop_member(nm: String, xs: Vec<String>, acc: Vec<String>) -> Vec<String> {
    if xs.is_none() {
        reverse(acc)
    } else if (head(xs) == nm) {
        xal_t12_drop_member(nm, tail(xs), acc)
    } else {
        xal_t12_drop_member(nm, tail(xs), cons(head(xs), acc))
    }
}

/// Narrows a `(symset ...)` or `sym` variable in `vt` under an `(eq x 's)` / `(equal 's x)` test and polarity.
pub fn xal_t12_vt_narrow_sym_eq(a: Val, b: Val, truth: bool, vt: HashMap<Val, Val>) -> HashMap<Val, Val> {
    let an = xal_t12_symlit_name(a);
    let bn = xal_t12_symlit_name(b);
    let v = (if (symbolp(a) && (!bn.is_none())) { a } else { (if (symbolp(b) && (!an.is_none())) { b } else { None }) });
    let nm = (if an.is_none() { bn } else { an });
    if (v.is_none() || nm.is_none() || (!vt.contains_key(v))) {
        vt
    } else {
        let k = vt.get(v);
        if al_truthy(&(xal_t12_symset_kind_p(k))) {
            let ms = xal_t12_symset_members(k);
            if al_truthy(&(truth)) {
                if al_truthy(&(xal_t12_member_p(nm, ms))) {
                    map_put(vt, v, vec![sym("symset"), nm])
                } else {
                    vt
                }
            } else {
                let rest = xal_t12_drop_member(nm, ms, None);
                if rest.is_none() {
                    vt
                } else {
                    map_put(vt, v, cons(sym("symset"), rest))
                }
            }
        } else if (al_truthy(&(truth)) && al_eq(k, sym("sym"))) {
            map_put(vt, v, vec![sym("symset"), nm])
        } else {
            vt
        }
    }
}

/// Turns the LAST arm of a `case` that is exhaustive over a closed singleton symbol union into the
/// final `else` branch.  Sound only because the audit pass statically enforces exhaustiveness and
/// the entry membership disjunction is a hypothesis on every theorem about the definition; the
/// clause list is returned unchanged whenever either condition is not met, which fails closed.
pub fn xal_t12_case_exhaustive_else(clauses: Val, sk: Val) -> Val {
    if (!al_truthy(&(xal_t12_symset_kind_p(sk)))) {
        clauses
    } else {
        let seen = xal_t12_cover_loop(clauses, HashMap::new());
        if ((!seen.is_none()) && al_truthy(&(xal_t12_covers_all_p(xal_t12_symset_members(sk), seen)))) {
            xal_t12_last_as_else(clauses, None)
        } else {
            clauses
        }
    }
}

/// Private type node; the raw-source reserved-name check excludes it before desugaring.
pub fn xal_t14_ref_type(base: Val, binder: Symbol, preds: Vec<Val>) -> Val {
    cons(sym("__xat_match_field"), cons(base, cons(binder, preds)))
}

/// Recognizes proof-carrying type nodes produced by field and ADT argument lowering.
pub fn xal_t14_ref_type_p(ty: Val) -> bool {
    (pairp(ty) && al_eq(head(ty), sym("__xat_match_field")))
}

/// Turns a closed union in a stored ADT position into a representation with a membership proof.
pub fn xal_t14_store_symset(ty: Val) -> Val {
    let k = xal_t12_symset_kind(ty);
    let b = sym("__xal_t12_fv");
    if k.is_none() {
        ty
    } else {
        xal_t14_ref_type(ty, b, vec![xal_t14_member_prop(xal_t12_symset_members(k), b, None)])
    }
}

/// Builds the membership predicate in the existing contract expression language.
// local
fn xal_t14_member_prop(members: Vec<String>, binder: Symbol, acc: Vec<Val>) -> Val {
    if members.is_none() {
        if tail(acc).is_none() {
            head(acc)
        } else {
            cons(sym("or"), reverse(acc))
        }
    } else {
        xal_t14_member_prop(tail(members), binder, cons(vec![sym("eq"), binder, vec![sym("quote"), xal_sym_perm(head(members))]], acc))
    }
}

/// Identifies a Lean subtype kind, distinct from the kind of its underlying Alien value.
pub fn xal_t14_ref_kind_p(k: Val) -> bool {
    (pairp(k) && al_eq(head(k), sym("t14-ref")))
}

/// Builds a subtype using the same kernel-level predicate as the ordinary requires emitter.
pub fn xal_t14_ref_kind(ty: Val, tp_env: Val, smap: Val, dmap: Val) -> Val {
    let base = xal_type_kind_in(head(tail(ty)), tp_env, smap, dmap, None);
    let binder = head(tail(tail(ty)));
    let vt = if (al_eq(base, sym("int")) ||
            al_eq(base, sym("str")) ||
            al_truthy(&(xal_t12_symish_p(base))) ||
            al_truthy(&(xal_t21a_nt_kind_p(base, smap)))) {
        map_put(HashMap::new(), binder, base)
    } else {
        None
    };
    let pred = if vt.is_none() {
        None
    } else {
        xal_contract_prop(
            xal_t12_conj(tail(tail(tail(ty)))),
            vt,
            HashMap::new(),
            xal_t21a_ref_tenv(base, smap, dmap)
        )
    };
    if pred.is_none() {
        None
    } else {
        vec![sym("t14-ref"), base, concat("(fun ", xal_lean_var(binder), " => ", pred, ")")]
    }
}

/// Packages a constructor argument only after Lean proves the stored predicate at that value.
pub fn xal_t14_pack(rk: Val, term: String) -> String {
    if al_truthy(&(xal_t14_ref_kind_p(rk))) {
        concat("(⟨", term, ", by first | rfl | decide | omega | (simp_all; done) | (simp_all; omega)⟩ : ", xal_kind_lean_type(rk), ")")
    } else {
        term
    }
}

/// Unwraps stored values at source value positions, leaving compound type arguments intact.
pub fn xal_t14_value_kind(k: Val) -> Val {
    if al_truthy(&(xal_t14_ref_kind_p(k))) {
        head(tail(k))
    } else {
        k
    }
}

/// Resolves a refined pattern into its value and an actual proof bound by the Lean subtype constructor.
pub fn xal_t14_subpat(p: Val, fk: Val, vt: Val, tenv: Val) -> (bool, Val) {
    if (!al_truthy(&(xal_t14_ref_kind_p(fk)))) {
        xal_typed_match_pat(p, xal_utd_kind(fk), vt, tenv, None, None)
    } else if al_eq(p, sym("_")) {
        cons(true, vec!["_", vt])
    } else if (symbolp(p) &&
        (!p.is_none()) &&
        (!(al_eq(p, true))) &&
        (!(al_truthy(&(xal_t14_nullary_ctor_p(p, tenv)))))) {
        let pstr = xal_lean_var(p);
        cons(
            true,
            vec![concat("⟨", pstr, ", _h_t14", pstr, "⟩"), xal_vt_put_var(vt, p, xal_t14_value_kind(fk))]
        )
    } else {
        cons(None, None)
    }
}

/// A nullary constructor name is a literal pattern, not a refined scalar binder.
// local
fn xal_t14_nullary_ctor_p(p: Symbol, tenv: Val) -> bool {
    let vmap = xal_tenv_vmap(tenv);
    let v = (if vmap.is_none() { None } else { vmap.get(p) });
    ((!v.is_none()) && (al_at(v, 2)).is_none())
}

/// Indexes already flattened ADT names to distinguish stored type args from ordinary containers.
pub fn xal_t14_data_names(forms: Val, acc: HashMap<Val, bool>) -> HashMap<Val, bool> {
    if forms.is_none() {
        acc
    } else {
        let f = head(forms);
        let h = if (pairp(f) && al_eq(head(f), sym("data")) && pairp(tail(f))) {
            xal_parse_type_header(head(tail(f)))
        } else {
            None
        };
        xal_t14_data_names(tail(forms), (if h.is_none() { acc } else { map_put(acc, al_at(h, 0), true) }))
    }
}

/// Only a resolved application of a declared ADT may turn a union type argument into stored evidence.
pub fn xal_t14_store_adt_args(head_2: Symbol, args: Vec<Val>, amap: Val) -> Vec<Val> {
    let names = (if amap.is_none() { None } else { amap.get(0) });
    if ((!names.is_none()) && names.contains_key(head_2)) {
        xal_list_map(
            (|ty| {
                xal_t14_store_symset(ty)
            }),
            args
        )
    } else {
        args
    }
}

/// Collects variant field types for the typed-only signature check.
// local
fn xal_t14_field_types(vs: Vec<Val>, work: Vec<Val>) -> Vec<Val> {
    if vs.is_none() {
        work
    } else {
        xal_t14_field_types(tail(vs), xal_rev_append(al_at(head(vs), 2), work))
    }
}

/// Finds a stored proof in a type or any of its declared fields, following recursive types once.
// local
fn xal_t14_type_proof_p(work: Vec<Val>, seen: HashMap<Val, bool>, tenv: Val) -> bool {
    if work.is_none() {
        None
    } else {
        let ty = head(work);
        let rem = tail(work);
        let name = (if pairp(ty) { head(ty) } else { ty });
        let args = (if (pairp(ty) && al_truthy(&(xal_proper_list_p(ty)))) { tail(ty) } else { None });
        if al_truthy(&(xal_t14_ref_type_p(ty))) {
            true
        } else if ((!symbolp(name)) || name.is_none() || al_eq(name, true) || seen.contains_key(name)) {
            xal_t14_type_proof_p(xal_rev_append(args, rem), seen, tenv)
        } else {
            let s = xal_tenv_smap(tenv).get(name);
            let d = xal_tenv_dmap(tenv).get(name);
            let fs = (if (!d.is_none()) { xal_t14_field_types(al_at(d, 1), rem) } else { (if (!s.is_none()) { xal_rev_append(al_at(s, 2), rem) } else { rem }) });
            let visited = (if ((!d.is_none()) || (!s.is_none())) { map_put(seen, name, true) } else { seen });
            xal_t14_type_proof_p(xal_rev_append(args, fs), visited, tenv)
        }
    }
}

/// Proof-backed types cannot be consumed or produced through the untyped AVal companion.
pub fn xal_t14_signature_proof_p(d: Val, tenv: Val) -> bool {
    xal_t14_type_proof_p(cons(al_at(d, 4), al_at(d, 3)), HashMap::new(), tenv)
}

/// True when a declared field type stores a proof anywhere, including inside generic type arguments.
// local
fn xal_t14_ftypes_proof_p(ftypes: Val) -> bool {
    xal_has_sym_loop(vec![ftypes], sym("__xat_match_field"))
}

/// Adds each constructor, struct maker or struct updater whose stored fields carry a proof.
// local
fn xal_t14_ctor_loop(ks: Vec<Val>, m: Val, acc: HashMap<Val, bool>) -> HashMap<Val, bool> {
    if ks.is_none() {
        acc
    } else {
        let e = m.get(head(ks));
        let hit = (if (!vecp(e)) { None } else { (if ((e.len() >= 4) && symbolp(al_at(e, 0)) && (!((al_at(e, 0)).is_none()))) { (if al_eq(al_at(e, 0), sym("make")) { xal_t14_ftypes_proof_p(al_at(e, 3)) } else { (if al_eq(al_at(e, 0), sym("set")) { xal_t14_ftypes_proof_p(al_at(e, 3)) } else { (if al_eq(al_at(e, 0), sym("get")) { None } else { xal_t14_ftypes_proof_p(al_at(e, 3)) }) }) }) } else { None }) });
        xal_t14_ctor_loop(tail(ks), m, (if al_truthy(&(hit)) { map_put(acc, head(ks), true) } else { acc }))
    }
}

/// Names whose untyped use could build a value with a stored field invariant that no proof checked: constructors,
/// makers and updaters with proof-carrying fields, and every constructor of a generic ADT that some signature or
/// field instantiates with a proof-carrying type argument (`(Good (- 0 5))` for a `(Result Port str)` consumer).
pub fn xal_t14_proof_ctor_names(tenv: Val, defuns: Vec<Val>) -> HashMap<Val, bool> {
    let vmap = xal_tenv_vmap(tenv);
    let sop = xal_tenv_sop(tenv);
    let a1 = if vmap.is_none() {
        HashMap::new()
    } else {
        xal_t14_ctor_loop(map_keys(vmap), vmap, HashMap::new())
    };
    let a2 = (if sop.is_none() { a1 } else { xal_t14_ctor_loop(map_keys(sop), sop, a1) });
    let gen = xal_t14_proof_generic_adts(xal_t14_sig_and_field_types(defuns, vmap, sop), tenv, HashMap::new());
    if (vmap.is_none() || (gen.len() == 0)) {
        a2
    } else {
        xal_t14_generic_ctors(map_keys(vmap), vmap, gen, a2)
    }
}

/// Every declared parameter and return type, constructor field type and struct-op field type of the program.
// local
fn xal_t14_sig_and_field_types(defuns: Vec<Val>, vmap: Val, sop: Val) -> Vec<Val> {
    let a0 = xal_t14_defun_types(defuns, None);
    xal_t14_entry_types((if sop.is_none() { None } else { map_keys(sop) }), sop, xal_t14_entry_types((if vmap.is_none() { None } else { map_keys(vmap) }), vmap, a0))
}

/// Signature types of each function record.
// local
fn xal_t14_defun_types(defuns: Vec<Val>, acc: Vec<Val>) -> Vec<Val> {
    if defuns.is_none() {
        acc
    } else {
        xal_t14_defun_types(tail(defuns), cons(al_at(head(defuns), 4), cons(al_at(head(defuns), 3), acc)))
    }
}

/// Field types of each constructor or struct-op table entry.
// local
fn xal_t14_entry_types(ks: Vec<Val>, m: Val, acc: Vec<Val>) -> Vec<Val> {
    if ks.is_none() {
        acc
    } else {
        let e = m.get(head(ks));
        xal_t14_entry_types(tail(ks), m, (if (vecp(e) && (e.len() >= 4)) { cons(al_at(e, 3), acc) } else { acc }))
    }
}

/// Generic ADT names applied anywhere in the type worklist to an argument that stores a proof.
// local
fn xal_t14_proof_generic_adts(stk: Vec<Val>, tenv: Val, acc: HashMap<Val, bool>) -> HashMap<Val, bool> {
    if stk.is_none() {
        acc
    } else {
        let ty = head(stk);
        if (!pairp(ty)) {
            xal_t14_proof_generic_adts(tail(stk), tenv, acc)
        } else if (symbolp(head(ty)) &&
            (!head(ty).is_none()) &&
            (!xal_tenv_dmap(tenv).get(head(ty)).is_none()) &&
            al_truthy(&(xal_proper_list_p(ty))) &&
            al_truthy(&(xal_has_sym_loop(vec![tail(ty)], sym("__xat_match_field"))))) {
            xal_t14_proof_generic_adts(xal_rev_append(ty, tail(stk)), tenv, map_put(acc, head(ty), true))
        } else {
            xal_t14_proof_generic_adts(cons(head(ty), cons(tail(ty), tail(stk))), tenv, acc)
        }
    }
}

/// Adds every constructor of a flagged generic ADT.
// local
fn xal_t14_generic_ctors(ks: Vec<Val>, vmap: Val, gen: HashMap<Val, bool>, acc: HashMap<Val, bool>) -> HashMap<Val, bool> {
    if ks.is_none() {
        acc
    } else {
        let e = vmap.get(head(ks));
        xal_t14_generic_ctors(tail(ks), vmap, gen, (if (vecp(e) && gen.contains_key(al_at(e, 0))) { map_put(acc, head(ks), true) } else { acc }))
    }
}

/// Functions whose signature carries a stored proof, so every caller must supply checked values.
// local
fn xal_t14_proof_fn_names(defuns: Vec<Val>, tenv: Val, acc: HashMap<Val, bool>) -> HashMap<Val, bool> {
    if defuns.is_none() {
        acc
    } else {
        xal_t14_proof_fn_names(tail(defuns), tenv, if al_truthy(&(xal_t14_signature_proof_p(head(defuns), tenv))) {
            map_put(acc, al_at(head(defuns), 0), true)
        } else {
            acc
        })
    }
}

/// Merges the second name set into the first.
pub fn xal_t14_union_names(a: HashMap<Val, bool>, b: HashMap<Val, bool>) -> HashMap<Val, bool> {
    xal_t14_union_loop(map_keys(b), a)
}

/// Folds a key list into a name set.
// local
fn xal_t14_union_loop(ks: Vec<Val>, acc: HashMap<Val, bool>) -> HashMap<Val, bool> {
    if ks.is_none() {
        acc
    } else {
        xal_t14_union_loop(tail(ks), map_put(acc, head(ks), true))
    }
}

/// Bodies the Lean model never extracts: top-level expressions and effectful functions.
// local
fn xal_t14_unextracted(parsed: Vec<Val>, top_other: Vec<Val>, acc: Vec<Val>) -> Vec<Val> {
    if parsed.is_none() {
        xal_t14_drop_types(top_other, acc)
    } else {
        let it = head(parsed);
        xal_t14_unextracted(tail(parsed), top_other, if (al_eq(al_at(it, 0), sym("defun")) && al_eq(al_at(al_at(it, 2), 9), sym("effect"))) {
            cons(al_at(al_at(it, 2), 2), acc)
        } else {
            acc
        })
    }
}

/// Appends the top-level expressions to the worklist, skipping alias declarations, which name no values.
// local
fn xal_t14_drop_types(fs: Vec<Val>, acc: Vec<Val>) -> Vec<Val> {
    if fs.is_none() {
        acc
    } else if (pairp(head(fs)) && al_truthy(&(xaln_tag_p(head(fs), sym("type"))))) {
        xal_t14_drop_types(tail(fs), acc)
    } else {
        xal_t14_drop_types(tail(fs), cons(head(fs), acc))
    }
}

/// First name from the set used as a value or call, skipping `match` patterns, which only inspect values.
pub fn xal_t14_find_mention(stk: Vec<Val>, names: HashMap<Val, bool>) -> Val {
    if stk.is_none() {
        None
    } else {
        let e = head(stk);
        if symbolp(e) {
            if ((!e.is_none()) && names.contains_key(e)) {
                e
            } else {
                xal_t14_find_mention(tail(stk), names)
            }
        } else if (pairp(e) &&
            (al_eq(head(e), sym("match")) || al_eq(head(e), sym("recv-match"))) &&
            pairp(tail(e))) {
            xal_t14_find_mention(cons(head(tail(e)), xal_t14_clause_bodies(tail(tail(e)), tail(stk))), names)
        } else if pairp(e) {
            xal_t14_find_mention(cons(head(e), cons(tail(e), tail(stk))), names)
        } else {
            xal_t14_find_mention(tail(stk), names)
        }
    }
}

/// Pushes each match clause's guard and body, dropping its pattern; a malformed clause is scanned whole.
// local
fn xal_t14_clause_bodies(cls: Val, stk: Vec<Val>) -> Vec<Val> {
    if (!pairp(cls)) {
        cons(cls, stk)
    } else if (pairp(head(cls)) && al_truthy(&(xal_t14_after_pat_p(caar(cls))))) {
        xal_t14_clause_bodies(tail(cls), cons(caar(cls), cons(cdar(cls), stk)))
    } else if pairp(head(cls)) {
        xal_t14_clause_bodies(tail(cls), cons(cdar(cls), stk))
    } else {
        xal_t14_clause_bodies(tail(cls), cons(head(cls), stk))
    }
}

/// A `recv-match` timeout head `(:after expr)` is code, not a pattern: its expression runs when the clause fires.
// local
fn xal_t14_after_pat_p(p: Val) -> bool {
    (
        pairp(p) &&
        (
            symbolp(head(p)) &&
            ((!head(p).is_none()) && (string_downcase(head(p).to_string()) == ":after"))
        )
    )
}

/// Rejects a top-level expression or an effectful function that names a proof-carrying constructor or
/// function: the Lean model never sees that code, so a value it builds could break a stored invariant.
pub fn xal_t14_check_unextracted(parsed: Vec<Val>, top_other: Vec<Val>, defuns: Vec<Val>, tenv: Val, crefs: HashMap<Val, bool>) -> (bool, Val) {
    let ctors = xal_t14_union_names(xal_t14_proof_ctor_names(tenv, defuns), crefs);
    let fns = xal_collect_req_names(defuns, tenv, xal_t14_proof_fn_names(defuns, tenv, HashMap::new()));
    let u0 = xal_t14_union_names(ctors, fns);
    let names0 = xal_t14_with_writes(u0, ctors);
    let names = if al_truthy(&(xal_t18_has_refined_types_p(defuns, xal_tenv_rmap(tenv)))) {
        map_put(map_put(map_put(names0, sym("vec-set"), true), sym("put"), true), sym("map-put"), true)
    } else {
        names0
    };
    if (names.len() == 0) {
        cons(true, None)
    } else {
        let hit = xal_t14_find_mention(xal_t14_unextracted(parsed, top_other, None), names);
        if hit.is_none() {
            cons(true, None)
        } else {
            cons(
                None,
                concat("Lean verify error: a top-level expression or effectful function uses '", hit.to_string(), "', which builds, rewrites or assumes a refined ADT, record, container or struct field, or has a precondition", " the Lean model assumes; move the code into a typed pure function so it is proved")
            )
        }
    }
}

/// Adds the raw positional writes `vec-set` and `put` once any constructor stores a proof: applied to such a value
/// outside the typed model, either would forge a payload no constructor proof checked.
pub fn xal_t14_with_writes(names: HashMap<Val, bool>, ctors: HashMap<Val, bool>) -> HashMap<Val, bool> {
    if (ctors.len() == 0) {
        names
    } else {
        map_put(map_put(names, sym("vec-set"), true), sym("put"), true)
    }
}

/// Rejects an untyped function that builds a value with proof-carrying fields: its AVal model checks no
/// constructor argument, so the value could break the invariant that typed `match` binders assume.
pub fn xal_t14_check_untyped_ctors(defuns: Vec<Val>, tsigs: Val, tenv: Val) -> (bool, Val) {
    let ctors = xal_t14_proof_ctor_names(tenv, defuns);
    let names0 = xal_t14_with_writes(ctors, ctors);
    let names = if al_truthy(&(xal_t18_has_refined_types_p(defuns, xal_tenv_rmap(tenv)))) {
        map_put(map_put(map_put(names0, sym("vec-set"), true), sym("put"), true), sym("map-put"), true)
    } else {
        names0
    };
    if (names.len() == 0) {
        xal_t14_check_typed_proof_sigs(defuns, tsigs, tenv)
    } else {
        xal_let_ok(
            (_u(xal_t14_untyped_ctor_loop(defuns, tsigs, names)))(),
            xal_t14_check_typed_proof_sigs(defuns, tsigs, tenv)
        )
    }
}

/// Rejects a function whose return type carries a stored proof but whose typed model could not be extracted: its AVal
/// companion would build such a value unchecked while callers' theorems still assume the proof.
// local
fn xal_t14_check_typed_proof_sigs(defuns: Vec<Val>, tsigs: Val, tenv: Val) -> (bool, Val) {
    if defuns.is_none() {
        cons(true, None)
    } else if (tsigs.contains_key(al_at(head(defuns), 0)) ||
        (!(al_truthy(&(xal_t14_type_proof_p(vec![al_at(head(defuns), 4)], HashMap::new(), tenv)))))) {
        xal_t14_check_typed_proof_sigs(tail(defuns), tsigs, tenv)
    } else {
        cons(
            None,
            concat("Lean verify error: function '", (al_at(head(defuns), 0)).to_string(), "' returns a type carrying a refined", " ADT payload but no typed Lean model could be extracted for its body; it fails closed", " instead of building that payload unchecked")
        )
    }
}

/// Scans each untyped function body for a proof-carrying constructor used as a value.
// local
fn xal_t14_untyped_ctor_loop(defuns: Vec<Val>, tsigs: Val, names: HashMap<Val, bool>) -> (bool, Val) {
    if defuns.is_none() {
        cons(true, None)
    } else if tsigs.contains_key(al_at(head(defuns), 0)) {
        xal_t14_untyped_ctor_loop(tail(defuns), tsigs, names)
    } else {
        let hit = xal_t14_find_mention(al_at(head(defuns), 2), names);
        if hit.is_none() {
            xal_t14_untyped_ctor_loop(tail(defuns), tsigs, names)
        } else {
            cons(
                None,
                concat("Lean verify error: untyped function '", (al_at(head(defuns), 0)).to_string(), "' uses '", hit.to_string(), "', which builds or rewrites a value whose fields carry a refinement the Lean model", " assumes; add type annotations so its constructor arguments are proved")
            )
        }
    }
}

