// [Alien pure view (rust) | 143 fns, 0 structs | 0 effectful]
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

/// Report a representational gap instead of printing a call or pattern that cannot work.
pub fn xar_t18_unsupported(construct: String, lang: String) -> Val {
    panic!("{}", concat("render: ", construct, " is not supported in ", lang));
}

/// Recognize the new binding special forms in syntax and thread-step validation.
pub fn xar_t18_binding_p(h: Val) -> bool {
    (
        al_eq(h, sym("if-some")) ||
        (al_eq(h, sym("when-some")) || (al_eq(h, sym("if-match")) || al_eq(h, sym("when-match"))))
    )
}

/// Distinguish new pattern heads from ordinary calls and literals.
// local
fn xar_t18_head_p(p: Val) -> bool {
    (pairp(p) && (al_eq(head(p), sym("record")) || al_eq(head(p), sym(":"))))
}

/// Detect a new pattern even under an existing pattern constructor, excluding quoted data.
// local
fn xar_t18_pattern_p(p: Val) -> bool {
    if pairp(p) {
        if (!(al_eq(head(p), sym("quote")))) {
            al_or(xar_t18_head_p(p), || xar_t18_pattern_list_p(tail(p)))
        } else {
            None
        }
    } else {
        None
    }
}

/// Scan the children of a legacy compound pattern, never scanning quoted literals.
// local
fn xar_t18_pattern_list_p(ps: Val) -> bool {
    if pairp(ps) {
        al_or(xar_t18_pattern_p(head(ps)), || xar_t18_pattern_list_p(tail(ps)))
    } else {
        None
    }
}

/// Select the new lowering only for matches that use the new syntax.
// local
fn xar_t18_clauses_p(cs: Val) -> bool {
    if pairp(cs) {
        al_or(
            (if pairp(head(cs)) { xar_t18_pattern_p(caar(cs)) } else { None }),
            || xar_t18_clauses_p(tail(cs))
        )
    } else {
        None
    }
}

/// Check pattern heads, not arbitrary expression subtrees inside a clause.
// local
fn xar_t18_top_p(cs: Val) -> bool {
    if pairp(cs) {
        al_or(
            (if pairp(head(cs)) { xar_t18_head_p(caar(cs)) } else { None }),
            || xar_t18_top_p(tail(cs))
        )
    } else {
        None
    }
}

/// Index variant owners as well as nominal members so typed matches can mix declarations.
// local
fn xar_t18_variants(vs: Val, owner: Val, index: HashMap<Val, Val>, acc: Val) -> HashMap<Val, Val> {
    if (!pairp(vs)) {
        map_put(index, concat("data:", owner.to_string()), reverse(acc))
    } else {
        let name = (if pairp(head(vs)) { caar(vs) } else { head(vs) });
        xar_t18_variants(tail(vs), owner, map_put(index, concat("variant:", name.to_string()), owner), cons(name, acc))
    }
}

/// Drop prior declaration keys for a type name when an inner module or generic header shadows it.
// local
fn xar_t18_clear_type_keys(acc: HashMap<Val, Val>, name: Symbol) -> HashMap<Val, Val> {
    let ns = name.to_string();
    map_del(map_del(map_del(map_del(acc, name), concat("newtype:", ns)), concat("struct:", ns)), concat("data:", ns))
}

/// Keep raw aliases, newtypes, and nominal declarations available before target erasure; parameterized `data`
/// and `struct` headers index under their constructor name, while parameterized `type` and `newtype` clear keys.
// local
fn xar_t18_aliases(forms: Val, acc: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if (!pairp(forms)) {
        acc
    } else {
        let f = head(forms);
        let h = (if pairp(f) { head(f) } else { None });
        let raw = (if (pairp(f) && pairp(tail(f))) { head(tail(f)) } else { None });
        let name = if (pairp(raw) &&
                (!(al_eq(h, sym("type")))) &&
                (!(al_eq(h, sym("newtype")))) &&
                symbolp(head(raw))) {
            head(raw)
        } else {
            raw
        };
        xar_t18_aliases(tail(forms), (if (al_eq(h, sym("type")) && symbolp(name) && pairp(tail(tail(f)))) { map_put(xar_t18_clear_type_keys(acc, name), name, nth(2, f)) } else { (if (al_eq(h, sym("type")) && pairp(raw) && symbolp(head(raw))) { xar_t18_clear_type_keys(acc, head(raw)) } else { (if (al_eq(h, sym("newtype")) && symbolp(name) && pairp(tail(tail(f)))) { map_put(xar_t18_clear_type_keys(acc, name), concat("newtype:", name.to_string()), nth(2, f)) } else { (if (al_eq(h, sym("newtype")) && pairp(raw) && symbolp(head(raw))) { xar_t18_clear_type_keys(acc, head(raw)) } else { (if ((al_eq(h, sym("data")) || al_eq(h, sym("deftype"))) && symbolp(name)) { xar_t18_variants(tail(tail(f)), name, xar_t18_clear_type_keys(acc, name), None) } else { (if ((al_eq(h, sym("struct")) || al_eq(h, sym("defstruct"))) && symbolp(name)) { map_put(xar_t18_clear_type_keys(acc, name), concat("struct:", name.to_string()), true) } else { acc }) }) }) }) }) }))
    }
}

/// Detect typed fallthrough even when there is no new explicit pattern head.
// local
fn xar_t18_mixed_p(cs: Val, index: HashMap<Val, Val>, owner: Val, has_nil: Val) -> bool {
    if (!pairp(cs)) {
        (if al_truthy(&(owner)) { has_nil } else { None })
    } else {
        let pat = (if pairp(head(cs)) { caar(cs) } else { sym("_") });
        let name = (if pairp(pat) { head(pat) } else { pat });
        let hit = (if symbolp(name) { index.get(concat("variant:", name.to_string())) } else { None });
        al_or(
            if al_truthy(&(owner)) {
                (if al_truthy(&(hit)) { (!(al_eq(owner, hit))) } else { None })
            } else {
                None
            },
            || xar_t18_mixed_p(tail(cs), index, (if al_truthy(&(owner)) { owner } else { hit }), (if al_truthy(&(has_nil)) { has_nil } else { pat.is_none() }))
        )
    }
}

/// Decide the fallthrough independently of whether nested syntax needs a new emitter.
// local
fn xar_t18_typed_p(cs: Val, index: HashMap<Val, Val>) -> bool {
    al_or(xar_t18_top_p(cs), || xar_t18_mixed_p(cs, index, None, None))
}

/// Trigger lowering for new nested patterns and mixed ADT dispatch.
// local
fn xar_t18_match_p(e: Val, index: HashMap<Val, Val>) -> bool {
    if al_eq(head(e), sym("match")) {
        al_or(xar_t18_clauses_p(tail(tail(e))), || xar_t18_mixed_p(tail(tail(e)), index, None, None))
    } else {
        None
    }
}

/// Reserve source spellings when allocating generated bindings.
// local
fn xar_t18_fresh(used: HashMap<Val, Val>) -> Symbol {
    string_to_symbol(xar_t15_sk_fresh_num("__xar_t18_tmp", used.len(), used))
}

/// Assemble an Alien conditional, eliding only compile-time-constant tests.
// local
fn xar_t18_if(test: Val, yes: Val, no: Val) -> Val {
    if al_eq(test, true) {
        yes
    } else if test.is_none() {
        no
    } else {
        vec![sym("if"), test, yes, no]
    }
}

/// Preserve lexical scope with the existing let emitters, without empty host blocks.
// local
fn xar_t18_let(bs: Val, body: Val) -> Val {
    if bs.is_none() {
        body
    } else {
        vec![sym("let"), bs, body]
    }
}

/// Preserve multi-expression bodies and their final value.
// local
fn xar_t18_body(xs: Val) -> Val {
    if xs.is_none() {
        None
    } else if tail(xs).is_none() {
        head(xs)
    } else {
        cons(sym("progn"), xs)
    }
}

/// Seal internal forms with a raw map, which the source reader never inserts as an AST argument.
// local
fn xar_t18_seal(head_2: Val, operands: Val) -> Val {
    cons(head_2, xar_append_fast(operands, vec![HashMap::new()]))
}

/// Keep marker operands in the same positions as the target dispatcher expects.
// local
fn xar_t18_op(head_2: Val, operands: Val) -> Val {
    xar_t18_seal(head_2, operands)
}

/// A source spelling alone is never sufficient to identify an internal renderer operation.
// local
fn xar_t18_sealed_p(args: Val) -> bool {
    if pairp(args) {
        (if tail(args).is_none() { mapp(head(args)) } else { xar_t18_sealed_p(tail(args)) })
    } else {
        None
    }
}

/// Keep kind checks separate from ordinary user calls and host truthiness.
// local
fn xar_t18_kind(ty: Val, v: Val) -> Val {
    xar_t18_op(sym("__xar_t18_kind"), vec![ty, v])
}

/// Build an ordered nominal union from the target-visible declared variant headers.
// local
fn xar_t18_nominal_any(names: Val, v: Val, acc: Val) -> Val {
    if names.is_none() {
        if acc.is_none() {
            None
        } else if tail(acc).is_none() {
            head(acc)
        } else {
            cons(sym("or"), reverse(acc))
        }
    } else {
        xar_t18_nominal_any(tail(names), v, cons(xar_t18_op(sym("__xar_t18_nominal"), vec![head(names), v]), acc))
    }
}

/// Drop a constant true from a structural conjunction without reordering its real tests.
// local
fn xar_t18_real_tests(tests: Val, acc: Val) -> Val {
    if tests.is_none() {
        reverse(acc)
    } else if al_eq(head(tests), true) {
        xar_t18_real_tests(tail(tests), acc)
    } else {
        xar_t18_real_tests(tail(tests), cons(head(tests), acc))
    }
}

/// Combine short-circuit structural tests without emitting unary or redundant logical operators.
// local
fn xar_t18_all(tests: Val) -> Val {
    let xs = xar_t18_real_tests(tests, None);
    if xs.is_none() {
        true
    } else if tail(xs).is_none() {
        head(xs)
    } else {
        cons(sym("and"), xs)
    }
}

/// Match a sequence of alternative type predicates, preserving their short-circuit order.
// local
fn xar_t18_type_any(ts: Val, v: Val, aliases: Val, seen: Val, lang: String, acc: Val) -> Val {
    if ts.is_none() {
        if acc.is_none() {
            None
        } else if tail(acc).is_none() {
            head(acc)
        } else {
            cons(sym("or"), reverse(acc))
        }
    } else {
        xar_t18_type_any(tail(ts), v, aliases, seen, lang, cons(xar_t18_type_test(head(ts), v, aliases, seen, lang), acc))
    }
}

/// Emit a closed-record size check using presence rather than the truth value of fields.
// local
fn xar_t18_size_test(v: Val, ps: Val) -> Val {
    xar_t18_seal(sym("__xar_t18_exact"), cons(v, ps))
}

/// Structural equality must not call a user definition named equal.
// local
fn xar_t18_equal(a: Val, b: Val) -> Val {
    xar_t18_op(sym("__xar_t18_equal"), vec![a, b])
}

/// Validate/translate a record type's fields, only testing present optional fields.
// local
fn xar_t18_record_type(fs: Val, v: Val, aliases: Val, seen: Val, lang: String, checks: Val, counts: Val) -> Val {
    if (!pairp(fs)) {
        xar_t18_all(reverse(cons(xar_t18_size_test(v, counts), checks)))
    } else if al_eq(head(fs), sym("&open")) {
        xar_t18_all(reverse(checks))
    } else if (!(pairp(head(fs)) && pairp(tail(head(fs))))) {
        xar_t18_record_type(tail(fs), v, aliases, seen, lang, checks, counts)
    } else {
        let f = head(fs);
        let key = vec![sym("quote"), head(f)];
        let opt = (al_eq(head(tail(f)), sym(":opt")) && pairp(tail(tail(f))));
        let has = xar_t18_op(sym("__xar_t18_map_has"), vec![v, key]);
        let ty = (if al_truthy(&(opt)) { nth(2, f) } else { head(tail(f)) });
        let test = xar_t18_type_test(ty, xar_t18_op(sym("__xar_t18_map_get"), vec![v, key]), aliases, seen, lang);
        xar_t18_record_type(tail(fs), v, aliases, seen, lang, cons(
            if al_truthy(&(opt)) {
                vec![sym("or"), vec![sym("not"), has], test]
            } else {
                vec![sym("and"), has, test]
            },
            checks
        ), cons((if al_truthy(&(opt)) { vec![sym("if"), has, 1, 0] } else { 1 }), counts))
    }
}

/// True when a normalized primitive type name is provably disjoint from `str`/`string`/`slice` and `bool`/`boolean`.
// local
fn xar_t18_str_disjoint_prim_p(nm: String) -> bool {
    (
        (nm == "nil") ||
        (
            (nm == "i64") ||
            (
                (nm == "fixnum") ||
                (
                    (nm == "int") ||
                    (
                        (nm == "f64") ||
                        (
                            (nm == "float") ||
                            (
                                (nm == "f32") ||
                                (
                                    (nm == "num") ||
                                    (
                                        (nm == "number") ||
                                        (
                                            (nm == "sym") ||
                                            (
                                                (nm == "symbol") ||
                                                (
                                                    (nm == "i64-vec") ||
                                                    (
                                                        (nm == "f64-vec") ||
                                                        (
                                                            (nm == "f32-vec") ||
                                                            (
                                                                (nm == "i32-vec") ||
                                                                (
                                                                    (nm == "u8-vec") ||
                                                                    (
                                                                        (nm == "map") ||
                                                                        (
                                                                            (nm == "vec") ||
                                                                            (
                                                                                (nm == "vector") ||
                                                                                (
                                                                                    (nm == "pvec") ||
                                                                                    (
                                                                                        (nm == "list") ||
                                                                                        ((nm == "pair") || ((nm == "tuple") || ((nm == "fn") || ((nm == "pid") || (nm == "future")))))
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

/// True when a compound type head always builds a non-string runtime representation.
// local
fn xar_t18_str_disjoint_head_p(hn: String) -> bool {
    (
        (hn == "record") ||
        (
            (hn == "map") ||
            (
                (hn == "vec") ||
                (
                    (hn == "vector") ||
                    (
                        (hn == "pvec") ||
                        (
                            (hn == "list") ||
                            ((hn == "pair") || ((hn == "tuple") || ((hn == "fn") || ((hn == "pid") || (hn == "future")))))
                        )
                    )
                )
            )
        )
    )
}

/// Verify every alternative in a union type is provably disjoint from `str`.
// local
fn xar_t18_str_disjoint_all_p(ts: Val, aliases: HashMap<Val, Val>, fuel: i64) -> bool {
    if ts.is_none() {
        true
    } else if (!pairp(ts)) {
        None
    } else if al_truthy(&(xar_t18_str_disjoint_p(head(ts), aliases, fuel))) {
        xar_t18_str_disjoint_all_p(tail(ts), aliases, fuel)
    } else {
        None
    }
}

/// Return `t` only when every runtime value in `raw-ty` provably cannot be a `str`/`string`/`slice`;
/// fails closed (`nil`) on `str`, `any`, unknown type variables, fuel exhaustion, or unrecognized forms.
// local
fn xar_t18_str_disjoint_p(raw_ty: Val, aliases: HashMap<Val, Val>, fuel: i64) -> bool {
    if (fuel <= 0) {
        None
    } else if raw_ty.is_none() {
        true
    } else if symbolp(raw_ty) {
        let ns = raw_ty.to_string();
        if aliases.contains_key(raw_ty) {
            xar_t18_str_disjoint_p(aliases.get(raw_ty), aliases, al_wrap((fuel - 1)))
        } else if aliases.contains_key(concat("newtype:", ns)) {
            xar_t18_str_disjoint_p(aliases.get(concat("newtype:", ns)), aliases, al_wrap((fuel - 1)))
        } else if (aliases.contains_key(concat("struct:", ns)) || aliases.contains_key(concat("data:", ns))) {
            true
        } else {
            xar_t18_str_disjoint_prim_p(xar_t18_st_ty_name(raw_ty))
        }
    } else if pairp(raw_ty) {
        let hd = head(raw_ty);
        if al_eq(hd, sym("quote")) {
            (pairp(tail(raw_ty)) && (tail(tail(raw_ty)).is_none() && (!stringp(head(tail(raw_ty))))))
        } else if al_eq(hd, sym("?")) {
            if pairp(tail(raw_ty)) {
                if tail(tail(raw_ty)).is_none() {
                    xar_t18_str_disjoint_p(head(tail(raw_ty)), aliases, al_wrap((fuel - 1)))
                } else {
                    None
                }
            } else {
                None
            }
        } else if al_eq(hd, sym("or")) {
            if pairp(tail(raw_ty)) {
                xar_t18_str_disjoint_all_p(tail(raw_ty), aliases, al_wrap((fuel - 1)))
            } else {
                None
            }
        } else if (symbolp(hd) &&
            (aliases.contains_key(concat("struct:", hd.to_string())) ||
                aliases.contains_key(concat("data:", hd.to_string())))) {
            true
        } else if (symbolp(hd) && al_truthy(&(xar_t18_str_disjoint_head_p(xar_t18_st_ty_name(hd))))) {
            true
        } else {
            None
        }
    } else {
        None
    }
}

/// True when expression `v` has a known static type in `aliases` that is provably disjoint from `str`.
// local
fn xar_t18_value_str_disjoint_p(v: Val, aliases: HashMap<Val, Val>) -> bool {
    let raw_ty = xar_t18_value_type(v, aliases);
    (if (!raw_ty.is_none()) { xar_t18_str_disjoint_p(raw_ty, aliases, 24) } else { None })
}

/// True when Swift or Kotlin tests `sym`/`symbol` on a value whose static type excludes `str`.
// local
fn xar_t18_sk_sym_disjoint_p(ty: Val, v: Val, aliases: HashMap<Val, Val>, lang: String) -> bool {
    if ((lang == "swift") || (lang == "kotlin")) {
        if al_truthy(&(xar_str_eq2(xar_t18_st_ty_name(ty), "sym", "symbol"))) {
            xar_t18_value_str_disjoint_p(v, aliases)
        } else {
            None
        }
    } else {
        None
    }
}

/// Expand aliases and composite predicates before sending runtime kinds to target emitters.
// local
fn xar_t18_type_test(ty: Val, v: Val, aliases: HashMap<Val, Val>, seen: HashMap<Val, Val>, lang: String) -> Val {
    if al_eq(ty, sym("any")) {
        true
    } else if (symbolp(ty) && aliases.contains_key(ty)) {
        if seen.contains_key(ty) {
            xar_t18_unsupported("recursive record type pattern", lang)
        } else {
            xar_t18_type_test(aliases.get(ty), v, aliases, map_put(seen, ty, true), lang)
        }
    } else if (symbolp(ty) && aliases.contains_key(concat("data:", ty.to_string()))) {
        xar_t18_nominal_any(aliases.get(concat("data:", ty.to_string())), v, None)
    } else if (symbolp(ty) && aliases.contains_key(concat("struct:", ty.to_string()))) {
        xar_t18_op(sym("__xar_t18_nominal"), vec![ty, v])
    } else if (!pairp(ty)) {
        if al_truthy(&(xar_t18_sk_sym_disjoint_p(ty, v, aliases, lang))) {
            xar_t18_op(sym("__xar_t18_sym_kind"), vec![v])
        } else {
            xar_t18_kind(ty, v)
        }
    } else if al_eq(head(ty), sym("quote")) {
        xar_t18_equal(v, ty)
    } else if (symbolp(head(ty)) && aliases.contains_key(concat("data:", head(ty).to_string()))) {
        xar_t18_nominal_any(aliases.get(concat("data:", head(ty).to_string())), v, None)
    } else if (symbolp(head(ty)) && aliases.contains_key(concat("struct:", head(ty).to_string()))) {
        xar_t18_op(sym("__xar_t18_nominal"), vec![head(ty), v])
    } else if al_eq(head(ty), sym("?")) {
        vec![sym("or"), xar_t18_kind(None, v), xar_t18_type_test(head(tail(ty)), v, aliases, seen, lang)]
    } else if al_eq(head(ty), sym("or")) {
        xar_t18_type_any(tail(ty), v, aliases, seen, lang, None)
    } else if al_eq(head(ty), sym("record")) {
        xar_t18_record_type(tail(ty), v, aliases, seen, lang, vec![xar_t18_kind(sym("map"), v)], None)
    } else if al_eq(head(ty), sym("tuple")) {
        xar_t18_kind(sym("vec"), v)
    } else if (al_eq(head(ty), sym("map")) ||
        al_eq(head(ty), sym("vec")) ||
        al_eq(head(ty), sym("list")) ||
        al_eq(head(ty), sym("fn")) ||
        al_eq(head(ty), sym("pid")) ||
        al_eq(head(ty), sym("future"))) {
        xar_t18_kind(head(ty), v)
    } else {
        xar_t18_unsupported(concat("type pattern ", format_sexp(ty)), lang)
    }
}

/// Narrow a plain binder to a host representation only after the successful predicate.
// local
fn xar_t18_narrow(ty: Val, v: Val) -> Val {
    if (al_eq(ty, sym("i64")) ||
        al_eq(ty, sym("fixnum")) ||
        al_eq(ty, sym("int")) ||
        al_eq(ty, sym("f64")) ||
        al_eq(ty, sym("str"))) {
        xar_t18_op(sym("__xar_t18_as"), vec![ty, v])
    } else {
        v
    }
}

/// Narrow a typed-pattern binder, emitting the str-disjoint symbol narrow for Swift and Kotlin only on plain binders.
// local
fn xar_t18_narrow_for(pat: Val, ty: Val, v: Val, aliases: HashMap<Val, Val>, lang: String) -> Val {
    let base = xar_t18_base_type(ty, aliases, 24);
    if (symbolp(pat) &&
        (!pat.is_none()) &&
        (!(al_eq(pat, true))) &&
        (!(al_eq(pat, sym("_")))) &&
        al_truthy(&(xar_t18_sk_sym_disjoint_p(base, v, aliases, lang)))) {
        xar_t18_op(sym("__xar_t18_sym_as"), vec![v])
    } else {
        xar_t18_narrow(ty, v)
    }
}

/// Match records and types recursively; each plan carries a pure test and ordered bindings.
// local
fn xar_t18_plan(p: Val, v: Val, aliases: Val, lang: String) -> Val {
    if al_eq(p, sym("_")) {
        vec![true, None]
    } else if p.is_none() {
        vec![xar_t18_kind(None, v), None]
    } else if al_eq(p, true) {
        vec![xar_t18_equal(v, true), None]
    } else if symbolp(p) {
        vec![true, vec![vec![p, v]]]
    } else if (!pairp(p)) {
        vec![xar_t18_equal(v, p), None]
    } else if al_eq(head(p), sym("quote")) {
        vec![xar_t18_equal(v, p), None]
    } else if al_eq(head(p), sym(":")) {
        if (!(xar_proper_list_len(p) == 3)) {
            panic!("{}", concat("Match error: type pattern expects (: pattern type), got ", format_sexp(p)));
        } else {
            let ty = nth(2, p);
            let sub = xar_t18_plan(head(tail(p)), xar_t18_narrow_for(head(tail(p)), ty, v, aliases, lang), aliases, lang);
            vec![
                xar_t18_all(vec![xar_t18_type_test(ty, v, aliases, HashMap::new(), lang), al_at(sub, 0)]),
                al_at(sub, 1)
            ]
        }
    } else if al_eq(head(p), sym("record")) {
        xar_t18_record_plan(tail(p), v, aliases, lang, HashMap::new(), vec![xar_t18_kind(sym("map"), v)], None, None)
    } else if al_eq(head(p), sym("or")) {
        xar_t18_or_plan(tail(p), v, aliases, lang, None)
    } else {
        xar_t18_unsupported(concat("nested pattern ", format_sexp(p)), lang)
    }
}

/// A default belongs to the whole arm and has no defined order inside an alternative.
// local
fn xar_t18_default_binds_p(bs: Val) -> bool {
    (if pairp(bs) { al_or(nth(2, head(bs)), || xar_t18_default_binds_p(tail(bs))) } else { None })
}

/// Match refutable alternatives that bind nothing; binding alternatives need a selection slot.
// local
fn xar_t18_or_plan(ps: Val, v: Val, aliases: Val, lang: String, ts: Val) -> Val {
    if ps.is_none() {
        if ts.is_none() {
            panic!("{}", "Match error: invalid or-pattern");
        } else {
            vec![cons(sym("or"), reverse(ts)), None]
        }
    } else if (!pairp(ps)) {
        panic!("{}", "Match error: invalid or-pattern");
    } else {
        let p = xar_t18_plan(head(ps), v, aliases, lang);
        let bs = al_at(p, 1);
        if al_truthy(&(xar_t18_default_binds_p(bs))) {
            panic!("{}", "Match error: record pattern defaults are not allowed inside an or pattern");
        } else if (!bs.is_none()) {
            xar_t18_unsupported("binding or pattern within a typed arm", lang)
        } else {
            xar_t18_or_plan(tail(ps), v, aliases, lang, cons(al_at(p, 0), ts))
        }
    }
}

/// Decode a field without treating keys, type expressions, or defaults as pattern binders.
// local
fn xar_t18_field(f: Val) -> Val {
    let n = xar_proper_list_len(f);
    let k = (if pairp(f) { head(f) } else { None });
    let ks = (if symbolp(k) { k.to_string() } else { "" });
    let opt = (pairp(f) && (pairp(tail(f)) && al_eq(head(tail(f)), sym(":opt"))));
    if ((!pairp(f)) ||
        (n < 1) ||
        (n > 4) ||
        (al_truthy(&(opt)) && (n < 3)) ||
        ((!al_truthy(&(opt))) && (n > 2))) {
        panic!("{}", concat("Match error: malformed record field pattern ", format_sexp(f), ", expected (:k), (:k p), (:k :opt p) or (:k :opt binder default)"));
    } else if (!((ks.len() > 1) && al_truthy(&(string_eq_at(ks, 0, ":"))))) {
        panic!("{}", concat("Match error: record pattern key must be a keyword symbol, got ", format_sexp(k)));
    } else {
        let dflt = (n == 4);
        let pat = (if (n == 1) { string_to_symbol((&ks[1..ks.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)) } else { (if al_truthy(&(opt)) { nth(2, f) } else { head(tail(f)) }) });
        if (al_truthy(&(dflt)) && (!(pat.is_none() || symbolp(pat)))) {
            panic!("{}", concat("Match error: record pattern default for ", ks, " needs a binder or _ (a refutable pattern cannot follow a default)"));
        } else if ((al_truthy(&(dflt)) || (n == 1)) &&
            (al_eq(pat, true) || pat.is_none() || (symbolp(pat) && (pat.to_string() == "nil")))) {
            panic!("{}", concat("Match error: record pattern pun ", format_sexp(f), " cannot bind ", (if pat.is_none() { "nil" } else { pat.to_string() }), "; write (", ks, " name)"));
        } else {
            vec![k, pat, opt, dflt, (if al_truthy(&(dflt)) { nth(3, f) } else { None })]
        }
    }
}

/// Retain local parameter annotations for native fields that would otherwise erase to host `any`.
// local
fn xar_t18_parameters(ps: Val, index: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if (!pairp(ps)) {
        index
    } else {
        let p = head(ps);
        xar_t18_parameters(tail(ps), (if (pairp(p) && symbolp(head(p))) { map_put(index, concat("value:", head(p).to_string()), head(tail(p))) } else { (if symbolp(p) { map_put(index, concat("value:", p.to_string()), None) } else { index }) }))
    }
}

/// Chase raw aliases independently of the types rendered into host signatures.
// local
fn xar_t18_base_type(ty: Val, index: HashMap<Val, Val>, fuel: i64) -> Val {
    if ((fuel > 0) && symbolp(ty) && index.contains_key(ty)) {
        xar_t18_base_type(index.get(ty), index, al_wrap((fuel - 1)))
    } else {
        ty
    }
}

/// Find a declared field type; `any` means that the declaration cannot narrow this key.
// local
fn xar_t18_field_type(raw: Val, key: Val, index: HashMap<Val, Val>) -> Val {
    let ty = xar_t18_base_type(raw, index, 24);
    if (pairp(ty) && al_eq(head(ty), sym("record"))) {
        xar_t18_field_type_loop(tail(ty), key)
    } else if (pairp(ty) && al_eq(head(ty), sym("map"))) {
        nth(2, ty)
    } else if (pairp(ty) && al_eq(head(ty), sym("?"))) {
        xar_t18_field_type(head(tail(ty)), key, index)
    } else if (pairp(ty) && al_eq(head(ty), sym("or"))) {
        xar_t18_field_type_union(tail(ty), key, index, None)
    } else {
        sym("any")
    }
}

/// Search record fields, distinguishing impossible keys in closed records from unknown open rows.
// local
fn xar_t18_field_type_loop(fs: Val, key: Val) -> Val {
    if (!pairp(fs)) {
        None
    } else if al_eq(head(fs), sym("&open")) {
        sym("any")
    } else if (!(pairp(head(fs)) && pairp(tail(head(fs))))) {
        sym("any")
    } else if al_eq(caar(fs), key) {
        if (al_eq(head(tail(head(fs))), sym(":opt")) && pairp(tail(tail(head(fs))))) {
            nth(2, head(fs))
        } else {
            head(tail(head(fs)))
        }
    } else {
        xar_t18_field_type_loop(tail(fs), key)
    }
}

/// Keep a native field type only when all possible union projections agree on it.
// local
fn xar_t18_field_type_union(ts: Val, key: Val, index: HashMap<Val, Val>, hit: Val) -> Val {
    if (!pairp(ts)) {
        hit
    } else {
        let ty = xar_t18_field_type(head(ts), key, index);
        if ty.is_none() {
            xar_t18_field_type_union(tail(ts), key, index, hit)
        } else if (hit.is_none() || (ty == hit)) {
            xar_t18_field_type_union(tail(ts), key, index, ty)
        } else {
            sym("any")
        }
    }
}

/// Recover the raw type of the scrutinee, a narrowed/nonnil wrapper, or a nested record projection.
// local
fn xar_t18_value_type(v: Val, index: HashMap<Val, Val>) -> Val {
    if symbolp(v) {
        index.get(concat("value:", v.to_string()))
    } else if (pairp(v) && al_eq(head(v), sym("__xar_t18_map_get"))) {
        xar_t18_field_type(xar_t18_value_type(head(tail(v)), index), head(tail(nth(2, v))), index)
    } else if (pairp(v) && al_eq(head(v), sym("__xar_t18_nonnil"))) {
        let inner = xar_t18_value_type(head(tail(v)), index);
        if inner.is_none() {
            None
        } else {
            xar_t18_nonnil_type(inner, index)
        }
    } else if (pairp(v) && al_eq(head(v), sym("__xar_t18_as"))) {
        head(tail(v))
    } else if (pairp(v) && al_eq(head(v), sym("__xar_t18_sym_as"))) {
        sym("sym")
    } else {
        None
    }
}

/// Use projected scalar types only in hosts that require an explicit narrowing conversion.
// local
fn xar_t18_native_field(lang: String, key: Val, v: Val, rhs: Val, index: HashMap<Val, Val>) -> Val {
    if ((lang == "go") || (lang == "cpp") || (lang == "swift") || (lang == "kotlin")) {
        xar_t18_narrow(xar_t18_base_type(xar_t18_field_type(xar_t18_value_type(v, index), key, index), index, 24), rhs)
    } else {
        rhs
    }
}

/// Append a field's test and delayed binding, checking closed-map size after all field tests.
// local
fn xar_t18_record_plan(fs: Val, v: Val, aliases: Val, lang: String, seen: Val, tests: Val, counts: Val, bs: Val) -> Val {
    if fs.is_none() {
        vec![xar_t18_all(reverse(cons(xar_t18_size_test(v, counts), tests))), reverse(bs)]
    } else if (!pairp(fs)) {
        panic!("{}", "Match error: malformed record pattern");
    } else if al_eq(head(fs), sym("&open")) {
        if tail(fs).is_none() {
            vec![xar_t18_all(reverse(tests)), reverse(bs)]
        } else {
            panic!("{}", "Match error: &open must end a record pattern");
        }
    } else {
        let f = xar_t18_field(head(fs));
        let k = al_at(f, 0);
        let pat = al_at(f, 1);
        let opt = al_at(f, 2);
        let dflt = al_at(f, 3);
        let key = vec![sym("quote"), k];
        let has_key = xar_t18_op(sym("__xar_t18_map_has"), vec![v, key]);
        let read = xar_t18_op(if ((lang == "rust") && (al_truthy(&(dflt)) || (!al_truthy(&(opt))))) {
            sym("__xar_t18_map_get_req")
        } else {
            sym("__xar_t18_map_get")
        }, vec![v, key]);
        let can_narrow = if al_truthy(&(dflt)) {
            dflt
        } else {
            (
                (!al_truthy(&(opt))) &&
                (symbolp(pat) && ((!pat.is_none()) && ((!(al_eq(pat, true))) && (!(al_eq(pat, sym("_")))))))
            )
        };
        let sub = (if al_truthy(&(dflt)) { vec![
            true,
            vec![
                vec![
                    pat,
                    xar_t18_native_field(lang, k, v, vec![sym("if"), has_key, read, al_at(f, 4)], aliases),
                    true
                ]
            ]
        ] } else { (if al_truthy(&(can_narrow)) { xar_t18_plan(pat, xar_t18_native_field(lang, k, v, read, aliases), aliases, lang) } else { xar_t18_plan(pat, read, aliases, lang) }) });
        if seen.contains_key(k) {
            panic!("{}", concat("Match error: duplicate record pattern key ", format_sexp(k)));
        } else {
            xar_t18_record_plan(tail(fs), v, aliases, lang, map_put(seen, k, true), cons(
                (if al_truthy(&(opt)) { al_at(sub, 0) } else { xar_t18_all(vec![has_key, al_at(sub, 0)]) }),
                tests
            ), cons((if al_truthy(&(opt)) { vec![sym("if"), has_key, 1, 0] } else { 1 }), counts), xar_rev_append(al_at(sub, 1), bs))
        }
    }
}

/// Allocate temporaries for defaults before introducing user binders in guard/body scope.
// local
fn xar_t18_binds(bs: Val, used: HashMap<Val, Val>, gate: Val, observe: Val, outer: Val, local: Val) -> Val {
    if bs.is_none() {
        vec![reverse(outer), reverse(local), used]
    } else {
        let b = head(bs);
        let name = head(b);
        let rhs = head(tail(b));
        if al_truthy(&(nth(2, b))) {
            let live = (if (!(al_eq(name, sym("_")))) { xar_t18_uses_p(name, observe) } else { None });
            let tmp = (if al_truthy(&(live)) { xar_t18_fresh(used) } else { sym("_") });
            xar_t18_binds(tail(bs), (if al_truthy(&(live)) { map_put(used, tmp.to_string(), true) } else { used }), gate, observe, cons(vec![tmp, xar_t18_if(gate, rhs, None)], outer), (if al_truthy(&(live)) { cons(vec![name, tmp], local) } else { local }))
        } else {
            xar_t18_binds(tail(bs), used, gate, observe, outer, cons(b, local))
        }
    }
}

/// Find a generated source binder use when deciding whether its target needs a declaration.
// local
fn xar_t18_uses_p(x: Val, e: Val) -> bool {
    if al_eq(x, e) {
        true
    } else if (!pairp(e)) {
        None
    } else if al_eq(head(e), sym("quote")) {
        None
    } else {
        al_or(xar_t18_uses_p(x, head(e)), || xar_t18_uses_p(x, tail(e)))
    }
}

/// Preserve order and omit dead pattern locals (defaults still evaluate in their own phase).
// local
fn xar_t18_live_binds(bs: Val, e: Val) -> Val {
    if bs.is_none() {
        None
    } else if al_truthy(&(xar_t18_uses_p(caar(bs), e))) {
        cons(head(bs), xar_t18_live_binds(tail(bs), e))
    } else {
        xar_t18_live_binds(tail(bs), e)
    }
}

/// Emit one typed arm, with guards running after defaults and fallback outside every user binder.
// local
fn xar_t18_arm(p: Val, tst: Val, body: Val, guard: Val, next: Val, used: HashMap<Val, Val>) -> Val {
    if guard.is_none() {
        let bs = xar_t18_binds(p, used, true, body, None, None);
        xar_t18_if(tst, xar_t18_let(al_at(bs, 0), xar_t18_let(xar_t18_live_binds(al_at(bs, 1), body), body)), next)
    } else {
        let ok = xar_t18_fresh(used);
        let bs = xar_t18_binds(p, map_put(used, ok.to_string(), true), ok, vec![head(guard), body], None, None);
        xar_t18_let(vec![vec![ok, tst]], xar_t18_let(al_at(bs, 0), xar_t18_if(vec![sym("and"), ok, xar_t18_let(xar_t18_live_binds(al_at(bs, 1), head(guard)), head(guard))], xar_t18_let(xar_t18_live_binds(al_at(bs, 1), body), body), next)))
    }
}

/// Track the structural prefix, its private temporaries, and the delayed user bindings.
// local
fn xar_t18_probe_state(gate: Val, steps: Val, bs: Val, used: HashMap<Val, Val>) -> Vec<Val> {
    vec![gate, steps, bs, used]
}

/// Schedule a structural test behind the previous successful prefix, keeping later probes lazy.
// local
fn xar_t18_probe_test(test: Val, state: Vec<Val>) -> Vec<Val> {
    let gate = al_at(state, 0);
    xar_t18_probe_state((if al_eq(test, true) { gate } else { (if al_eq(gate, true) { test } else { vec![sym("and"), gate, test] }) }), al_at(state, 1), al_at(state, 2), al_at(state, 3))
}

/// Materialize one temporary in the phase that owns it without introducing a pattern binder.
// local
fn xar_t18_probe_slot(rhs: Val, state: Vec<Val>) -> Val {
    let used = al_at(state, 3);
    let tmp = xar_t18_fresh(used);
    (tmp, xar_t18_probe_state(al_at(state, 0), cons(vec![tmp, rhs], al_at(state, 1)), al_at(state, 2), map_put(used, tmp.to_string(), true)))
}

/// Cache a gate before its expression is shared by several subsequent structural operations.
// local
fn xar_t18_probe_gate(state: Vec<Val>) -> Vec<Val> {
    let gate = al_at(state, 0);
    if (!pairp(gate)) {
        state
    } else {
        let (g, s) = xar_t18_probe_slot(gate, state);
        xar_t18_probe_state(g, al_at(s, 1), al_at(s, 2), al_at(s, 3))
    }
}

/// Save the existing non-record plan's bindings after checking its predicate.
// local
fn xar_t18_probe_plan(plan: Vec<Val>, state: Vec<Val>) -> Vec<Val> {
    let s = xar_t18_probe_test(al_at(plan, 0), state);
    xar_t18_probe_state(al_at(s, 0), al_at(s, 1), xar_rev_append(al_at(plan, 1), al_at(s, 2)), al_at(s, 3))
}

/// Descend through a type predicate before projecting any structural children of its pattern.
// local
fn xar_t18_probe_pattern(p: Val, v: Val, aliases: Val, lang: String, state: Vec<Val>) -> Vec<Val> {
    if (pairp(p) && al_eq(head(p), sym("record"))) {
        xar_t18_probe_fields(tail(p), v, aliases, lang, xar_t18_probe_test(xar_t18_kind(sym("map"), v), state), HashMap::new(), None)
    } else if (pairp(p) && al_eq(head(p), sym(":")) && (xar_proper_list_len(p) == 3)) {
        let ty = nth(2, p);
        xar_t18_probe_pattern(head(tail(p)), xar_t18_narrow(ty, v), aliases, lang, xar_t18_probe_test(xar_t18_type_test(ty, v, aliases, HashMap::new(), lang), state))
    } else if (pairp(p) && al_truthy(&(xar_t18_known_nominal_p(head(p), aliases)))) {
        xar_t18_probe_nominal(tail(p), head(p), v, 0, aliases, lang, xar_t18_probe_test(xar_t18_op(sym("__xar_t18_nominal"), vec![head(p), v]), state))
    } else if (symbolp(p) && al_truthy(&(xar_t18_owner(p, aliases)))) {
        xar_t18_probe_test(xar_t18_op(sym("__xar_t18_nominal"), vec![p, v]), state)
    } else {
        xar_t18_probe_plan(xar_t18_plan(p, v, aliases, lang), state)
    }
}

/// Only declared structs and variants have a stable target projection.
// local
fn xar_t18_known_nominal_p(h: Val, index: HashMap<Val, Val>) -> bool {
    if symbolp(h) {
        if index.contains_key(concat("struct:", h.to_string())) {
            true
        } else {
            xar_t18_owner(h, index)
        }
    } else {
        None
    }
}

/// Descend through nominal fields in source order without executing an outer binder early.
// local
fn xar_t18_probe_nominal(ps: Val, name: Val, v: Val, i: i64, aliases: Val, lang: String, state: Vec<Val>) -> Vec<Val> {
    if (!pairp(ps)) {
        state
    } else {
        xar_t18_probe_nominal(tail(ps), name, v, al_wrap((i + 1)), aliases, lang, xar_t18_probe_pattern(head(ps), xar_t18_op(sym("__xar_t18_field"), vec![name, v, i]), aliases, lang, state))
    }
}

/// Read each field once. Presence is looked up separately only for a nil read.
// local
fn xar_t18_probe_field(f: Val, v: Val, aliases: Val, lang: String, state: Vec<Val>) -> Val {
    let s = xar_t18_probe_gate(state);
    let gate = al_at(s, 0);
    let key = vec![sym("quote"), al_at(f, 0)];
    let pat = al_at(f, 1);
    let (read, rs) = xar_t18_probe_slot(xar_t18_if(gate, xar_t18_op(sym("__xar_t18_map_get"), vec![v, key]), None), s);
    let (present, ps) = xar_t18_probe_slot(xar_t18_if(gate, vec![sym("if"), xar_t18_kind(None, read), xar_t18_op(sym("__xar_t18_map_has"), vec![v, key]), true], None), rs);
    (present, if al_truthy(&(al_at(f, 3))) {
        xar_t18_probe_state(gate, al_at(ps, 1), cons(vec![pat, vec![sym("if"), present, read, al_at(f, 4)], true], al_at(ps, 2)), al_at(ps, 3))
    } else {
        xar_t18_probe_pattern(pat, read, aliases, lang, (if al_truthy(&(al_at(f, 2))) { ps } else { xar_t18_probe_test(present, ps) }))
    })
}

/// Preserve written, depth-first structural order, with exactness checked last for closed records.
// local
fn xar_t18_probe_fields(fs: Val, v: Val, aliases: Val, lang: String, state: Vec<Val>, seen: HashMap<Val, Val>, counts: Val) -> Vec<Val> {
    if fs.is_none() {
        xar_t18_probe_test(xar_t18_size_test(v, counts), state)
    } else if (!pairp(fs)) {
        panic!("{}", "Match error: malformed record pattern");
    } else if al_eq(head(fs), sym("&open")) {
        if tail(fs).is_none() {
            state
        } else {
            panic!("{}", "Match error: &open must end a record pattern");
        }
    } else {
        let f = xar_t18_field(head(fs));
        let k = al_at(f, 0);
        if seen.contains_key(k) {
            panic!("{}", concat("Match error: duplicate record pattern key ", format_sexp(k)));
        } else {
            let (present, next) = xar_t18_probe_field(f, v, aliases, lang, state);
            xar_t18_probe_fields(tail(fs), v, aliases, lang, next, map_put(seen, k, true), cons((if al_truthy(&(al_at(f, 2))) { vec![sym("if"), present, 1, 0] } else { 1 }), counts))
        }
    }
}

/// Scope each structural slot over the next one in its source evaluation order.
// local
fn xar_t18_probe_wrap(steps: Val, body: Val) -> Val {
    if steps.is_none() {
        body
    } else {
        xar_t18_probe_wrap(tail(steps), xar_t18_let(vec![head(steps)], body))
    }
}

/// The universal dynamic views can represent cached values and their nil sentinel directly.
// local
fn xar_t18_cached_p(lang: String) -> bool {
    ((lang == "py") || ((lang == "js") || ((lang == "ts") || (lang == "erl"))))
}

/// Share the arm implementation across cached and native structural projections.
// local
fn xar_t18_arm_plan(pat: Val, v: Val, body: Val, guard: Val, next: Val, aliases: Val, used: HashMap<Val, Val>, lang: String) -> Val {
    if al_truthy(&(xar_t18_cached_p(lang))) {
        let state = xar_t18_probe_pattern(pat, v, aliases, lang, xar_t18_probe_state(true, None, None, used));
        let result = xar_t18_arm(reverse(al_at(state, 2)), al_at(state, 0), body, guard, next, al_at(state, 3));
        xar_t18_probe_wrap(al_at(state, 1), result)
    } else {
        let plan = xar_t18_plan(pat, v, aliases, lang);
        xar_t18_arm(al_at(plan, 1), al_at(plan, 0), body, guard, next, used)
    }
}

/// Look up the variant owner for either a nullary or an applied pattern.
// local
fn xar_t18_owner(pat: Val, index: HashMap<Val, Val>) -> Val {
    let name = (if pairp(pat) { head(pat) } else { pat });
    if symbolp(name) {
        index.get(concat("variant:", name.to_string()))
    } else {
        None
    }
}

/// Lower the ordered arms into one decision chain on the already bound scrutinee.
// local
fn xar_t18_arms(cs: Val, v: Val, end: Val, aliases: Val, used: HashMap<Val, Val>, lang: String) -> Val {
    if cs.is_none() {
        end
    } else {
        let (pat, has_guard, guard, body) = xar_split_match_clause(head(cs));
        let next = xar_t18_arms(tail(cs), v, end, aliases, used, lang);
        if ((!al_truthy(&(xar_t18_pattern_p(pat)))) &&
            (al_truthy(&(xar_t18_owner(pat, aliases))) ||
                (pairp(pat) && (!(al_eq(head(pat), sym("quote"))))))) {
            if (al_truthy(&(xar_t18_owner(pat, aliases))) && (lang == "rust")) {
                xar_t18_unsupported("mixed nominal match", lang)
            } else {
                vec![sym("match"), v, head(cs), vec![sym("_"), next]]
            }
        } else {
            xar_t18_arm_plan((if al_eq(pat, sym("else")) { sym("_") } else { pat }), v, xar_t18_body(body), (if al_truthy(&(has_guard)) { vec![guard] } else { None }), next, aliases, used, lang)
        }
    }
}

/// Bind the scrutinee once and distinguish typed fallthrough from an ordinary anonymous match.
// local
fn xar_t18_match(e: Val, aliases: Val, used: HashMap<Val, Val>, lang: String) -> Val {
    let v = xar_t18_fresh(used);
    let cs = tail(tail(e));
    let end = if al_truthy(&(xar_t18_typed_p(cs, aliases))) {
        if ((lang == "py") || (lang == "erl")) {
            xar_t18_op(sym("__xar_t18_failure"), vec![])
        } else {
            vec![sym("error"), "Match failure"]
        }
    } else {
        None
    };
    let scrut = head(tail(e));
    let index = map_put(aliases, concat("value:", v.to_string()), xar_t18_value_type(scrut, aliases));
    xar_t18_let(vec![vec![v, scrut]], xar_t18_arms(cs, v, end, index, map_put(used, v.to_string(), true), lang))
}

/// Recover the symbol of an optional binder without imposing its static annotation at runtime.
// local
fn xar_t18_some_name(b: Val) -> Val {
    let x = head(b);
    if pairp(x) {
        head(x)
    } else {
        x
    }
}

/// Check binding-list shape before constructing conditional let scopes.
// local
fn xar_t18_some_bindings_p(bs: Val) -> bool {
    if bs.is_none() {
        true
    } else {
        if pairp(bs) {
            if pairp(head(bs)) {
                if (xar_proper_list_len(head(bs)) == 2) {
                    if al_truthy(&({
                            let x = xar_t18_some_name(head(bs));
                            (symbolp(x) && ((!x.is_none()) && (!(al_eq(x, true)))))
                        })) {
                        if ((!pairp(caar(bs))) || (xar_proper_list_len(caar(bs)) == 2)) {
                            xar_t18_some_bindings_p(tail(bs))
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
}

/// Keep the latest optional binding when a later entry shadows the same source name.
// local
fn xar_t18_some_shadow(name: Val, bs: Val) -> Val {
    if bs.is_none() {
        None
    } else if al_eq(caar(bs), name) {
        xar_t18_some_shadow(name, tail(bs))
    } else {
        cons(head(bs), xar_t18_some_shadow(name, tail(bs)))
    }
}

/// Optional binders expose the base type after the nil check, whether or not the binder spells it.
// local
fn xar_t18_nonnil_type(ty: Val, index: HashMap<Val, Val>) -> Val {
    let base = xar_t18_base_type(ty, index, 24);
    if (pairp(base) && al_eq(head(base), sym("?"))) {
        head(tail(base))
    } else {
        base
    }
}

/// Infer only the simple numeric initializer shapes that direct native arithmetic can represent.
// local
fn xar_t18_init_type(e: Val, index: HashMap<Val, Val>) -> Val {
    if al_truthy(&(fixnump(e))) {
        sym("i64")
    } else if f64p(e) {
        sym("f64")
    } else if stringp(e) {
        sym("str")
    } else if (pairp(e) && (al_eq(head(e), sym("+")) || al_eq(head(e), sym("-")) || al_eq(head(e), sym("*")))) {
        xar_t18_arith_type(tail(e), index, None)
    } else {
        xar_t18_value_type(e, index)
    }
}

/// Native arithmetic needs one concrete representation; do not guess across erased operands.
// local
fn xar_t18_arith_type(es: Val, index: HashMap<Val, Val>, seen: Val) -> Val {
    if es.is_none() {
        (if al_truthy(&(seen)) { seen } else { sym("i64") })
    } else {
        let ty = xar_t18_nonnil_type(xar_t18_init_type(head(es), index), index);
        if ((al_eq(ty, sym("i64")) || al_eq(ty, sym("f64"))) && (seen.is_none() || al_eq(ty, seen))) {
            xar_t18_arith_type(tail(es), index, ty)
        } else {
            None
        }
    }
}

/// Each initializer sees exactly the previously successful names; the one else has outer scope.
// local
fn xar_t18_some_loop(bs: Val, yes: Val, no: Val, last: Val, names: Val, used: HashMap<Val, Val>, index: HashMap<Val, Val>, lang: String) -> Val {
    if bs.is_none() {
        xar_t18_if(xar_t18_kind(None, last), no, xar_t18_let(xar_t18_live_binds(names, yes), yes))
    } else {
        let b = head(bs);
        let g = xar_t18_fresh(used);
        let init = head(tail(b));
        let raw = xar_t18_init_type(init, index);
        let rhs0 = xar_t18_let(xar_t18_live_binds(names, init), init);
        let raw_base = xar_t18_base_type(raw, index, 24);
        let rust_opt = (if al_truthy(&(last)) { ((lang == "rust") && (!raw_base.is_none())) } else { None });
        let rhs = if (al_truthy(&(rust_opt)) && (!al_truthy(&(xar_ty_opt_p(xar_canon_or_nil_ty(raw_base)))))) {
            xar_t18_op(sym("__xar_t18_rs_some"), vec![rhs0])
        } else {
            rhs0
        };
        let val = (if last.is_none() { rhs } else { xar_t18_if(xar_t18_kind(None, last), None, rhs) });
        let name = xar_t18_some_name(b);
        let ty = (if pairp(head(b)) { head(tail(head(b))) } else { xar_t18_nonnil_type(raw, index) });
        let nn = xar_t18_op(sym("__xar_t18_nonnil"), vec![g]);
        let bound = if (pairp(head(b)) || (al_truthy(&(last)) && (lang == "go"))) {
            xar_t18_narrow(ty, nn)
        } else {
            nn
        };
        if (((lang == "go") || (lang == "swift") || (lang == "kotlin")) &&
            pairp(init) &&
            (al_eq(head(init), sym("+")) || al_eq(head(init), sym("-")) || al_eq(head(init), sym("*"))) &&
            raw.is_none()) {
            xar_t18_unsupported("optional binding with erased numeric operands", lang)
        } else {
            let lhs = (if al_truthy(&(rust_opt)) { vec![
                g,
                if al_truthy(&(xar_ty_opt_p(xar_canon_or_nil_ty(raw_base)))) {
                    raw_base
                } else {
                    vec![sym("?"), raw_base]
                }
            ] } else { (if (val.is_none() && (lang == "go")) { vec![g, sym("any")] } else { g }) });
            xar_t18_let(vec![vec![lhs, val]], xar_t18_some_loop(tail(bs), yes, no, g, cons(vec![name, bound], xar_t18_some_shadow(name, names)), map_put(used, g.to_string(), true), map_put(index, concat("value:", name.to_string()), ty), lang))
        }
    }
}

/// Translate optional binding and match binding before ordinary renderer analysis.
// local
fn xar_t18_binding(e: Val, aliases: Val, used: HashMap<Val, Val>, lang: String) -> Val {
    let h = head(e);
    let n = xar_proper_list_len(e);
    let if_p = (al_eq(h, sym("if-match")) || al_eq(h, sym("if-some")));
    if (al_eq(h, sym("if-match")) || al_eq(h, sym("when-match"))) {
        if ((n < 4) || (al_truthy(&(if_p)) && (n > 5))) {
            panic!("{}", if al_truthy(&(if_p)) {
    "if-match: expected (if-match pattern expr then [else])"
} else {
    "when-match: expected (when-match pattern expr body ...)"
});
        } else {
            let yes = (if al_truthy(&(if_p)) { nth(3, e) } else { xar_t18_body(tail(tail(tail(e)))) });
            let no = (if (al_truthy(&(if_p)) && (n == 5)) { nth(4, e) } else { None });
            let m = vec![sym("match"), nth(2, e), vec![head(tail(e)), yes], vec![sym("_"), no]];
            if al_truthy(&(xar_t18_clauses_p(tail(tail(m))))) {
                xar_t18_match(m, aliases, used, lang)
            } else {
                m
            }
        }
    } else {
        let arg = head(tail(e));
        let bs = (if (pairp(arg) && pairp(head(arg))) { arg } else { vec![arg] });
        if ((n < 3) || (!al_truthy(&(xar_t18_some_bindings_p(bs))))) {
            panic!("{}", concat(h.to_string(), ": expected (var expr) or ((var expr) ...) with valid variable symbols"));
        } else if (al_truthy(&(if_p)) && (n > 4)) {
            panic!("{}", "if-some: expected at most 1 else expression");
        } else {
            xar_t18_some_loop(bs, (if al_truthy(&(if_p)) { nth(2, e) } else { xar_t18_body(tail(tail(e))) }), (if (al_truthy(&(if_p)) && (n == 4)) { nth(3, e) } else { None }), None, None, used, aliases, lang)
        }
    }
}

/// Detect a rewrite opportunity without allocating new list spines for existing programs.
// local
fn xar_t18_present_p(e: Val, index: HashMap<Val, Val>) -> bool {
    if pairp(e) {
        if (!(al_eq(head(e), sym("quote")) || al_eq(head(e), sym("quasiquote")))) {
            al_or(
                xar_t18_binding_p(head(e)),
                || al_or(
                    xar_t18_match_p(e, index),
                    || al_or(
                        (if al_eq(head(e), sym("recv-match")) { xar_t18_clauses_p(tail(e)) } else { None }),
                        || al_or(xar_t18_present_p(head(e), index), || xar_t18_present_p(tail(e), index))
                    )
                )
            )
        } else {
            None
        }
    } else {
        None
    }
}

/// Recognize source shadowing before a native record field is assigned a host type.
// local
fn xar_t18_let_types(bs: Val, outer: HashMap<Val, Val>, index: HashMap<Val, Val>, sequential: Val) -> HashMap<Val, Val> {
    if (!pairp(bs)) {
        index
    } else {
        let b = head(bs);
        let lhs = (if pairp(b) { head(b) } else { b });
        let name = (if pairp(lhs) { head(lhs) } else { lhs });
        let rhs = (if pairp(b) { head(tail(b)) } else { None });
        let ty = (if pairp(lhs) { head(tail(lhs)) } else { xar_t18_value_type(rhs, outer) });
        let next = (if symbolp(name) { map_put(index, concat("value:", name.to_string()), ty) } else { index });
        xar_t18_let_types(tail(bs), (if al_truthy(&(sequential)) { next } else { outer }), next, sequential)
    }
}

/// Walk an argument or form sequence without interpreting its spine as a call.
// local
fn xar_t18_walk_list(xs: Val, index: HashMap<Val, Val>, used: HashMap<Val, Val>, lang: String) -> Val {
    if (!pairp(xs)) {
        xs
    } else {
        let hd = xar_t18_walk(head(xs), index, used, lang);
        let tl = xar_t18_walk_list(tail(xs), index, used, lang);
        if (al_eq(hd, head(xs)) && al_eq(tl, tail(xs))) {
            xs
        } else {
            cons(hd, tl)
        }
    }
}

/// Only the expression side of a let binder may contain a Wave-T18 call; thread sequential types for let*.
// local
fn xar_t18_walk_bindings(bs: Val, index: HashMap<Val, Val>, used: HashMap<Val, Val>, lang: String, sequential: Val) -> Val {
    if (!pairp(bs)) {
        bs
    } else {
        let b = head(bs);
        let wb = (if pairp(b) { cons(head(b), xar_t18_walk_list(tail(b), index, used, lang)) } else { b });
        let next = (if al_truthy(&(sequential)) { xar_t18_let_types(vec![b], index, index, true) } else { index });
        cons(wb, xar_t18_walk_bindings(tail(bs), next, used, lang, sequential))
    }
}

/// Clear outer type declarations shadowed by a generic function, trait, or parameterized impl's type parameters.
// local
fn xar_t18_clear_tparams(tps: Val, index: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if ((!pairp(tps)) || al_eq(head(tps), sym(":where"))) {
        index
    } else {
        let tp = head(tps);
        let tn = (if pairp(tp) { head(tp) } else { tp });
        xar_t18_clear_tparams(tail(tps), if (symbolp(tn) && (!tn.is_none()) && (!(al_truthy(&(string_eq_at(tn.to_string(), 0, "!")))))) {
            xar_t18_clear_type_keys(index, tn)
        } else {
            index
        })
    }
}

/// Clear outer value-type bindings shadowed by a list of match sub-patterns, including dotted tails.
// local
fn xar_t18_clear_pat_list(ps: Val, index: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if ps.is_none() {
        index
    } else if pairp(ps) {
        xar_t18_clear_pat_list(tail(ps), xar_t18_clear_pat_binders(head(ps), index))
    } else {
        xar_t18_clear_pat_binders(ps, index)
    }
}

/// Clear outer value-type bindings shadowed by `(record ...)` pattern fields (puns, required, and optional).
// local
fn xar_t18_clear_rec_binders(fs: Val, index: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if (!pairp(fs)) {
        index
    } else {
        let f = head(fs);
        xar_t18_clear_rec_binders(tail(fs), (if al_eq(f, sym("&open")) { index } else { (if (symbolp(f) && (f.to_string().len() > 1) && al_truthy(&(string_eq_at(f.to_string(), 0, ":")))) { xar_t18_clear_pat_binders(string_to_symbol((&f.to_string()[1..f.to_string().len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)), index) } else { (if pairp(f) { {
            let n = xar_proper_list_len(f);
            let k = head(f);
            let ks = (if symbolp(k) { k.to_string() } else { "" });
            let opt = (pairp(tail(f)) && al_eq(head(tail(f)), sym(":opt")));
            if ((n == 1) && (ks.len() > 1) && al_truthy(&(string_eq_at(ks, 0, ":")))) {
                xar_t18_clear_pat_binders(string_to_symbol((&ks[1..ks.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)), index)
            } else if (al_truthy(&(opt)) && pairp(tail(tail(f)))) {
                xar_t18_clear_pat_binders(nth(2, f), index)
            } else if ((!al_truthy(&(opt))) && pairp(tail(f))) {
                xar_t18_clear_pat_binders(head(tail(f)), index)
            } else {
                index
            }
        } } else { index }) }) }))
    }
}

/// Clear outer value-type bindings shadowed by any variable binder introduced in match pattern `pat`.
// local
fn xar_t18_clear_pat_binders(pat: Val, index: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if (pat.is_none() || al_eq(pat, true) || numberp(pat) || f64p(pat) || stringp(pat)) {
        index
    } else if symbolp(pat) {
        let s = pat.to_string();
        if ((s == "_") ||
            (s == "else") ||
            (s == "nil") ||
            (s == "t") ||
            (s == "&rest") ||
            (s == "&open") ||
            al_truthy(&(string_eq_at(s, 0, ":")))) {
            index
        } else {
            map_put(index, concat("value:", s), None)
        }
    } else if (!pairp(pat)) {
        index
    } else if symbolp(head(pat)) {
        let h = head(pat);
        if (al_eq(h, sym("quote")) || al_eq(h, sym("quasiquote"))) {
            index
        } else if al_eq(h, sym(":")) {
            if pairp(tail(pat)) {
                xar_t18_clear_pat_binders(head(tail(pat)), index)
            } else {
                index
            }
        } else if al_eq(h, sym("record")) {
            xar_t18_clear_rec_binders(tail(pat), index)
        } else {
            xar_t18_clear_pat_list(tail(pat), index)
        }
    } else {
        xar_t18_clear_pat_list(pat, index)
    }
}

/// Walk match/case/recv-match clauses; clear pattern binders before guard/body except for datum `case`.
// local
fn xar_t18_walk_clauses(cs: Val, index: HashMap<Val, Val>, used: HashMap<Val, Val>, lang: String, bind_p: bool) -> Val {
    if (!pairp(cs)) {
        cs
    } else {
        let c = head(cs);
        cons(
            if pairp(c) {
                {
                    let inner = (if al_truthy(&(bind_p)) { xar_t18_clear_pat_binders(head(c), index) } else { index });
                    cons(head(c), xar_t18_walk_list(tail(c), inner, used, lang))
                }
            } else {
                c
            },
            xar_t18_walk_clauses(tail(cs), index, used, lang, bind_p)
        )
    }
}

/// Reattach two fixed syntax fields in front of an already-walked tail.
// local
fn xar_t18_list2(a: Val, b: Val, tail_2: Val) -> Val {
    cons(a, cons(b, tail_2))
}

/// Reattach a function's head, name and parameter list without interpreting declarations as calls.
// local
fn xar_t18_list3(a: Val, b: Val, c: Val, tail_2: Val) -> Val {
    cons(a, cons(b, cons(c, tail_2)))
}

/// Validate original thread steps before lowering a reserved binding head to an ordinary let.
// local
fn xar_t18_check_thread(steps: Val) -> Val {
    if (!pairp(steps)) {
        true
    } else {
        let s = head(steps);
        let head_2 = (if pairp(s) { head(s) } else { s });
        if al_truthy(&(xar_t18_binding_p(head_2))) {
            panic!("{}", concat("Invalid ->> step: ", format_sexp(s)));
        } else {
            xar_t18_check_thread(tail(steps))
        }
    }
}

/// Rewrite actual expression positions and preserve untouched quoting, signatures and patterns.
// local
fn xar_t18_walk(e: Val, index: HashMap<Val, Val>, used: HashMap<Val, Val>, lang: String) -> Val {
    if (!(al_truthy(&(xar_t18_present_p(e, index))))) {
        e
    } else {
        let h = head(e);
        if al_truthy(&(xar_t18_binding_p(h))) {
            xar_t18_walk(xar_t18_binding(e, index, used, lang), index, used, lang)
        } else if al_truthy(&(xar_t18_match_p(e, index))) {
            xar_t18_walk(xar_t18_match(e, index, used, lang), index, used, lang)
        } else if (al_eq(h, sym("recv-match")) && al_truthy(&(xar_t18_clauses_p(tail(e))))) {
            xar_t18_unsupported("Wave-T18 recv-match pattern", lang)
        } else if al_eq(h, sym("->>")) {
            xar_t18_check_thread(tail(tail(e)));
            xar_t18_walk_list(e, index, used, lang)
        } else if al_eq(h, sym("recv-match")) {
            cons(h, xar_t18_walk_clauses(tail(e), index, used, lang, true))
        } else if al_eq(h, sym("match")) {
            xar_t18_list2(h, xar_t18_walk(head(tail(e)), index, used, lang), xar_t18_walk_clauses(tail(tail(e)), index, used, lang, true))
        } else if al_eq(h, sym("case")) {
            xar_t18_list2(h, xar_t18_walk(head(tail(e)), index, used, lang), xar_t18_walk_clauses(tail(tail(e)), index, used, lang, None))
        } else if al_eq(h, sym("module")) {
            let inside = xar_t18_aliases(tail(tail(e)), index);
            xar_t18_list2(h, head(tail(e)), xar_t18_walk_list(tail(tail(e)), inside, used, lang))
        } else if al_eq(h, sym("impl")) {
            if al_truthy(&(xar_t15_param_impl_p(e))) {
                let scoped = xar_t18_clear_tparams(xar_impl_cons(e), index);
                xar_t18_list3(h, head(tail(e)), nth(2, e), xar_t18_walk_list(tail(tail(tail(e))), scoped, used, lang))
            } else {
                xar_t18_list2(h, head(tail(e)), xar_t18_walk_list(tail(tail(e)), index, used, lang))
            }
        } else if al_eq(h, sym("trait")) {
            let hdr = head(tail(e));
            let scoped = (if pairp(hdr) { xar_t18_clear_tparams(tail(hdr), index) } else { index });
            xar_t18_list2(h, hdr, xar_t18_walk_list(tail(tail(e)), scoped, used, lang))
        } else if (al_eq(h, sym("type")) ||
            al_eq(h, sym("struct")) ||
            al_eq(h, sym("defstruct")) ||
            al_eq(h, sym("data")) ||
            al_eq(h, sym("newtype")) ||
            al_eq(h, sym("import")) ||
            al_eq(h, sym("export"))) {
            e
        } else if (al_eq(h, sym("def")) ||
            al_eq(h, sym("def-")) ||
            al_eq(h, sym("defun")) ||
            al_eq(h, sym("defun-local")) ||
            al_eq(h, sym("defmacro"))) {
            let hdr = head(tail(e));
            let params = nth(2, e);
            let scoped = (if pairp(hdr) { xar_t18_clear_tparams(tail(hdr), index) } else { index });
            xar_t18_list3(h, hdr, params, xar_t18_walk_list(tail(tail(tail(e))), xar_t18_parameters(params, scoped), used, lang))
        } else if al_eq(h, sym("lambda")) {
            xar_t18_list2(h, head(tail(e)), xar_t18_walk_list(tail(tail(e)), xar_t18_parameters(head(tail(e)), index), used, lang))
        } else if (al_eq(h, sym("let")) || al_eq(h, sym("let*")) || al_eq(h, sym("par-let"))) {
            let bs = head(tail(e));
            let star = al_eq(h, sym("let*"));
            let inner = xar_t18_let_types(bs, index, index, star);
            xar_t18_list2(h, xar_t18_walk_bindings(bs, index, used, lang, star), xar_t18_walk_list(tail(tail(e)), inner, used, lang))
        } else if (al_eq(h, sym("mv-let")) || al_eq(h, sym("bind"))) {
            xar_t18_list3(h, head(tail(e)), xar_t18_walk(nth(2, e), index, used, lang), xar_t18_walk_list(tail(tail(tail(e))), xar_t18_parameters(head(tail(e)), index), used, lang))
        } else {
            xar_t18_walk_list(e, index, used, lang)
        }
    }
}

/// Lower Wave-T18 forms before the established match and target-specific analyses.
pub fn xar_t18_forms(forms: Val, lang: String) -> Val {
    if (lang == "compact") {
        forms
    } else {
        let index = xar_t18_aliases(forms, HashMap::new());
        if (!(al_truthy(&(xar_t18_present_p(forms, index))))) {
            forms
        } else {
            xar_t18_walk_list(forms, index, xar_thread_used_loop(vec![forms], HashMap::new()), lang)
        }
    }
}

/// Identify internal-only target operations emitted by match lowering.
pub fn xar_t18_marker_p(e: Val) -> bool {
    if pairp(e) {
        {
            let h = head(e);
            if (al_eq(h, sym("__xar_t18_kind")) ||
                    al_eq(h, sym("__xar_t18_as")) ||
                    al_eq(h, sym("__xar_t18_sym_kind")) ||
                    al_eq(h, sym("__xar_t18_sym_as")) ||
                    al_eq(h, sym("__xar_t18_map_has")) ||
                    al_eq(h, sym("__xar_t18_map_get")) ||
                    al_eq(h, sym("__xar_t18_map_get_req")) ||
                    al_eq(h, sym("__xar_t18_map_size")) ||
                    al_eq(h, sym("__xar_t18_failure")) ||
                    al_eq(h, sym("__xar_t18_nominal")) ||
                    al_eq(h, sym("__xar_t18_field")) ||
                    al_eq(h, sym("__xar_t18_equal")) ||
                    al_eq(h, sym("__xar_t18_exact")) ||
                    al_eq(h, sym("__xar_t18_nonnil")) ||
                    al_eq(h, sym("__xar_t18_rs_some"))) {
                xar_t18_sealed_p(tail(e))
            } else {
                None
            }
        }
    } else {
        None
    }
}

/// Let host condition emitters consume raw predicates without Alien truth conversion.
pub fn xar_t18_predicate_p(e: Val) -> bool {
    if al_truthy(&(xar_t18_marker_p(e))) {
        (
            al_eq(head(e), sym("__xar_t18_kind")) ||
            (
                al_eq(head(e), sym("__xar_t18_sym_kind")) ||
                (
                    al_eq(head(e), sym("__xar_t18_map_has")) ||
                    (
                        al_eq(head(e), sym("__xar_t18_nominal")) ||
                        (al_eq(head(e), sym("__xar_t18_equal")) || al_eq(head(e), sym("__xar_t18_exact")))
                    )
                )
            )
        )
    } else {
        None
    }
}

/// Dispatch subexpressions through the target's existing lexical and type environment.
pub fn xar_t18_render_operand(expr: Val, env: Val, stbl: Val, lang: String) -> String {
    if (lang == "go") {
        xar_go_render_expr(expr, env, stbl)
    } else if (lang == "cpp") {
        xar_cpp_render_expr(expr, env, stbl)
    } else if (lang == "swift") {
        xar_sw_render_expr(expr, env, stbl)
    } else if (lang == "kotlin") {
        xar_kt_render_expr(expr, env, stbl)
    } else if (lang == "erl") {
        let (s, _used) = xar_erl_expr(expr, env, stbl, None, 0);
        s
    } else {
        xar_render_expr(expr, env, stbl, lang)
    }
}

/// Emit Python kind tests, never confusing the host bool subclass with Alien integers.
// local
fn xar_t18_py_kind(ty: Val, v: String) -> String {
    if ty.is_none() {
        concat("(", v, " is None)")
    } else if (al_eq(ty, sym("i64")) || al_eq(ty, sym("fixnum"))) {
        concat("(type(", v, ") is int and -(1 << 60) <= ", v, " < (1 << 60))")
    } else if al_eq(ty, sym("int")) {
        concat("(type(", v, ") is int)")
    } else if al_eq(ty, sym("f64")) {
        concat("(type(", v, ") is float)")
    } else if al_eq(ty, sym("num")) {
        concat("(type(", v, ") in (int, float))")
    } else if al_eq(ty, sym("str")) {
        concat("(isinstance(", v, ", str))")
    } else if al_eq(ty, sym("bool")) {
        concat("(", v, " is True or ", v, " is None)")
    } else if al_eq(ty, sym("sym")) {
        concat("(", v, " is True or type(", v, ") is type(sym(\"t\")))")
    } else if al_eq(ty, sym("map")) {
        concat("(isinstance(", v, ", dict))")
    } else if al_eq(ty, sym("fn")) {
        concat("callable(", v, ")")
    } else {
        xar_t18_unsupported(concat("type pattern ", format_sexp(ty)), "py")
    }
}

/// Emit JS and TS kind tests using their exact BigInt representation.
// local
fn xar_t18_js_kind(ty: Val, v: String, lang: String) -> String {
    if ty.is_none() {
        concat("(", v, " === null)")
    } else if (al_eq(ty, sym("i64")) || al_eq(ty, sym("fixnum"))) {
        concat("(typeof ", v, " === \"bigint\" && ", v, " >= -(1n << 60n) && ", v, " < (1n << 60n))")
    } else if al_eq(ty, sym("int")) {
        concat("(typeof ", v, " === \"bigint\")")
    } else if al_eq(ty, sym("f64")) {
        concat("(typeof ", v, " === \"number\")")
    } else if al_eq(ty, sym("num")) {
        concat("(typeof ", v, " === \"bigint\" || typeof ", v, " === \"number\")")
    } else if al_eq(ty, sym("str")) {
        concat("(typeof ", v, " === \"string\")")
    } else if al_eq(ty, sym("sym")) {
        concat("(", v, " === true || typeof ", v, " === \"symbol\")")
    } else if al_eq(ty, sym("bool")) {
        concat("(", v, " === true || ", v, " === null)")
    } else if al_eq(ty, sym("map")) {
        concat("(", v, " instanceof Map)")
    } else if al_eq(ty, sym("fn")) {
        concat("(typeof ", v, " === \"function\")")
    } else {
        xar_t18_unsupported(concat("type pattern ", format_sexp(ty)), lang)
    }
}

/// Keep ordinary Alien symbols named true/false disjoint from BEAM's boolean atoms.
pub fn xar_t18_erl_symbol_spelling(raw: String) -> String {
    let prefix = "$alien:sym:";
    if ((raw == "true") || (raw == "false") || al_truthy(&(string_eq_at(raw, 0, prefix)))) {
        concat(prefix, raw)
    } else {
        raw
    }
}

/// Emit BEAM predicates, keeping nil separate from strict symbols and integers.
// local
fn xar_t18_erl_kind(ty: Val, v: String) -> String {
    if ty.is_none() {
        concat("(", v, " =:= nil orelse ", v, " =:= false)")
    } else if (al_eq(ty, sym("i64")) || al_eq(ty, sym("fixnum"))) {
        concat("(is_integer(", v, ") andalso ", v, " >= -(1 bsl 60) andalso ", v, " < (1 bsl 60))")
    } else if al_eq(ty, sym("int")) {
        concat("is_integer(", v, ")")
    } else if al_eq(ty, sym("f64")) {
        concat("is_float(", v, ")")
    } else if al_eq(ty, sym("num")) {
        concat("is_number(", v, ")")
    } else if al_eq(ty, sym("sym")) {
        concat("(is_atom(", v, ") andalso ", v, " =/= nil andalso ", v, " =/= false)")
    } else if al_eq(ty, sym("bool")) {
        concat("(", v, " =:= nil orelse ", v, " =:= false orelse ", v, " =:= true)")
    } else if al_eq(ty, sym("map")) {
        concat("is_map(", v, ")")
    } else if al_eq(ty, sym("fn")) {
        concat("is_function(", v, ")")
    } else if al_eq(ty, sym("pid")) {
        concat("is_pid(", v, ")")
    } else {
        xar_t18_unsupported(concat("type pattern ", format_sexp(ty)), "erl")
    }
}

/// Render primitive operations on a dynamic host value, using membership independently of nil.
// local
fn xar_t18_dynamic_expr(e: Val, env: Val, stbl: Val, lang: String) -> String {
    let h = head(e);
    let py = (lang == "py");
    let erl = (lang == "erl");
    let kind = (al_eq(h, sym("__xar_t18_kind")) || al_eq(h, sym("__xar_t18_as")));
    let v = xar_t18_render_operand((if al_truthy(&(kind)) { nth(2, e) } else { head(tail(e)) }), env, stbl, lang);
    if al_eq(h, sym("__xar_t18_failure")) {
        if al_truthy(&(py)) {
            "raise_err(\"Match failure\")"
        } else if al_truthy(&(erl)) {
            "erlang:error(match_failure)"
        } else {
            "(() => { throw new Error(\"Match failure\"); })()"
        }
    } else if al_eq(h, sym("__xar_t18_as")) {
        if (lang == "ts") {
            let ty = head(tail(e));
            concat("(", v, " as ", (if al_eq(ty, sym("str")) { "string" } else { (if al_eq(ty, sym("f64")) { "number" } else { "bigint" }) }), ")")
        } else {
            v
        }
    } else if al_eq(h, sym("__xar_t18_kind")) {
        if al_truthy(&(py)) {
            xar_t18_py_kind(head(tail(e)), v)
        } else if al_truthy(&(erl)) {
            xar_t18_erl_kind(head(tail(e)), v)
        } else {
            xar_t18_js_kind(head(tail(e)), v, lang)
        }
    } else if al_eq(h, sym("__xar_t18_map_size")) {
        if al_truthy(&(py)) {
            concat("len(", v, ")")
        } else if al_truthy(&(erl)) {
            concat("map_size(", v, ")")
        } else {
            concat("BigInt((", v, ").size)")
        }
    } else {
        let k = xar_t18_render_operand(nth(2, e), env, stbl, lang);
        if al_eq(h, sym("__xar_t18_map_has")) {
            if al_truthy(&(py)) {
                concat("(", k, " in ", v, ")")
            } else if al_truthy(&(erl)) {
                concat("is_map_key(", k, ", ", v, ")")
            } else {
                concat("(", v, ").has(", k, ")")
            }
        } else if al_truthy(&(py)) {
            concat("(", v, ").get(", k, ")")
        } else if al_truthy(&(erl)) {
            concat("maps:get(", k, ", ", v, ", nil)")
        } else {
            concat("((", v, ").get(", k, ") ?? null)")
        }
    }
}

/// Check a nominal constructor using the same tag/header representation as the existing match emitter.
// local
fn xar_t18_nominal_expr(e: Val, env: Val, stbl: Val, lang: String) -> String {
    let name = head(tail(e)).to_string();
    let v = xar_t18_render_operand(nth(2, e), env, stbl, lang);
    if (lang == "erl") {
        let (ak, _bk, member, _mod) = xar_resolve_adt_var(name, env, stbl);
        if al_truthy(&(ak)) {
            concat("(is_tuple(", v, ") andalso tuple_size(", v, ") > 0 andalso element(1, ", v, ") =:= ", xar_erl_adt_tag(member, xar_erl_env_kw(env)), ")")
        } else {
            concat("is_record(", v, ", ", xar_erl_struct_rec_name(name, env, stbl), ", ", (al_wrap((1 + xar_proper_list_len(xar_stbl_get_fields_in(name, env, stbl))))).to_string(), ")")
        }
    } else if ((lang == "py") || (lang == "js") || (lang == "ts")) {
        xar_pjtr_m_pat_struct_in(name, None, None, v, env, stbl, lang)
    } else {
        xar_t18_unsupported(concat("nominal type pattern ", name), lang)
    }
}

/// Select a known nominal field only after the enclosing header predicate has succeeded.
// local
fn xar_t18_field_expr(e: Val, env: Val, stbl: Val, lang: String) -> String {
    let name = head(tail(e)).to_string();
    let v = xar_t18_render_operand(nth(2, e), env, stbl, lang);
    let i = nth(3, e);
    let fs = xar_stbl_get_fields_in(name, env, stbl);
    if ((!al_truthy(&(fixnump(i)))) || (i < 0) || (i >= xar_proper_list_len(fs))) {
        xar_t18_unsupported(concat("nominal pattern field of ", name), lang)
    } else if (lang == "erl") {
        concat("element(", (al_wrap((i + 2))).to_string(), ", ", v, ")")
    } else if ((lang == "py") || (lang == "js") || (lang == "ts")) {
        let f = xar_sanitize_ident((nth(i, fs)).to_string(), lang, xar_stbl_kw(stbl, lang));
        concat("(", (if (lang == "ts") { concat("(", v, " as any)") } else { v }), ").", f)
    } else {
        xar_t18_unsupported(concat("nested nominal pattern ", name), lang)
    }
}

/// Render structural equality directly, avoiding lexical shadowing by source names.
// local
fn xar_t18_equal_expr(e: Val, env: Val, stbl: Val, lang: String) -> String {
    let a = xar_t18_render_operand(head(tail(e)), env, stbl, lang);
    let b = xar_t18_render_operand(nth(2, e), env, stbl, lang);
    if (lang == "py") {
        concat("(al_equal(", a, ", ", b, ") is True)")
    } else if ((lang == "js") || (lang == "ts")) {
        concat("(al_equal(", a, ", ", b, ") === true)")
    } else if (lang == "erl") {
        concat("(", a, " =:= ", b, ")")
    } else if (lang == "go") {
        if al_truthy(&(fixnump(nth(2, e)))) {
            concat("func(v any) bool { switch n := v.(type) { case int64: return n == int64(", b, "); ", "case int: return int64(n) == int64(", b, "); case *int64: return n != nil && *n == int64(", b, "); ", "default: return false } }(", a, ")")
        } else {
            concat("alEqual(", a, ", ", b, ")")
        }
    } else if (lang == "cpp") {
        concat("al_equal(", a, ", ", b, ")")
    } else if (lang == "kotlin") {
        concat("((", a, " as Any?) == (", b, " as Any?))")
    } else if (lang == "swift") {
        concat("({ (x: Any?, y: Any?) -> Bool in ", "guard let x = x, let y = y else { return x == nil && y == nil }; ", "func integer(_ v: Any) -> Int64? { if type(of: v) == Int64.self { return v as? Int64 }; ", "if type(of: v) == Int.self, let i = v as? Int { return Int64(i) }; return nil }; ", "if let a = integer(x), let b = integer(y) { return a == b }; ", "guard type(of: x) == type(of: y), let a = x as? AnyHashable, let b = y as? AnyHashable ", "else { return false }; return a == b })(", a, ", ", b, ")")
    } else if (lang == "rust") {
        let cls = xar_t18_st_rs_classify(xar_t18_st_rs_infer_op(head(tail(e)), env, stbl), env, stbl);
        if al_eq(al_at(cls, 0), sym("opt")) {
            concat("(", a, ").as_ref().map_or(false, |v| *v == ", b, ")")
        } else {
            concat("(", a, " == ", b, ")")
        }
    } else {
        concat("(", a, " == ", b, ")")
    }
}

/// Compute closedness using native size and host integer counts, not source operators.
// local
fn xar_t18_exact_expr(e: Val, env: Val, stbl: Val, lang: String) -> String {
    let size = xar_t18_expr(xar_t18_op(sym("__xar_t18_map_size"), vec![head(tail(e))]), env, stbl, lang);
    let parts = xar_t18_exact_parts(tail(tail(e)), env, stbl, lang, None);
    let zero = (if ((lang == "js") || (lang == "ts")) { "0n" } else { (if (lang == "kotlin") { "0L" } else { "0" }) });
    concat("(", size, (if (lang == "erl") { " =:= " } else { (if ((lang == "js") || (lang == "ts")) { " === " } else { " == " }) }), (if parts.is_none() { zero } else { concat("(", string_join(parts, " + "), ")") }), ")")
}

/// Render one count contribution in the same host integer type as the map size.
// local
fn xar_t18_exact_part(x: Val, env: Val, stbl: Val, lang: String) -> String {
    if ((lang == "go") && pairp(x) && al_eq(head(x), sym("if"))) {
        concat("func() int { if ", xar_go_render_cond(head(tail(x)), env, stbl), " { return 1 }; return 0 }()")
    } else if (lang == "erl") {
        concat("(", xar_t18_render_operand(x, env, stbl, lang), ")")
    } else {
        concat("(", xar_t18_render_operand(x, env, stbl, lang), ")")
    }
}

/// Render the count contributions (each exactly zero or one) in the host numeral convention.
// local
fn xar_t18_exact_parts(xs: Val, env: Val, stbl: Val, lang: String, acc: Val) -> Val {
    if (xs.is_none() || mapp(head(xs))) {
        reverse(acc)
    } else {
        xar_t18_exact_parts(tail(xs), env, stbl, lang, cons(xar_t18_exact_part(head(xs), env, stbl, lang), acc))
    }
}

/// Remember source types inherited by generated Go lets so pointer-backed optionals can be unwrapped.
pub fn xar_t18_go_let_type(name: Val, rhs: Val, env: Val, stbl: Val) -> Val {
    if (symbolp(name) &&
        al_truthy(&(string_eq_at(name.to_string(), 0, "__xar_t18_tmp"))) &&
        symbolp(rhs) &&
        (!stbl.is_none())) {
        stbl.get(concat("__go_ltype_", xar_go_env_lookup(rhs.to_string(), env, stbl)))
    } else {
        None
    }
}

/// Emit Swift's typed optional projection only for generated bodies that use it.
pub fn xar_t18_swift_prelude(body: String) -> String {
    if al_truthy(&(xar_str_contains_p(body, "__alienT18Unwrap("))) {
        "private func __alienT18Unwrap<T>(_ value: T?) -> T { value! }\n\n"
    } else {
        ""
    }
}

/// Seed Rust host types for T18 projections, leaving unchanged functions on their existing path.
pub fn xar_t18_rust_fn_types(lang: String, body: Val, bounds: Val, stbl: Val, params: Val) -> Val {
    if (lang == "rust") {
        if al_truthy(&(xar_t18_marker_tree_p(body))) {
            xar_stbl_with_param_tys(map_put(stbl, "__xar_t18_rust_scope", true), params)
        } else if al_truthy(&(bounds)) {
            xar_stbl_with_param_tys(stbl, params)
        } else {
            stbl
        }
    } else {
        stbl
    }
}

/// Scope type tracking only to functions containing the lowered syntax.
// local
fn xar_t18_marker_tree_p(e: Val) -> bool {
    if pairp(e) {
        if (!(al_eq(head(e), sym("quote")))) {
            al_or(
                xar_t18_marker_p(e),
                || al_or(xar_t18_marker_tree_p(head(e)), || xar_t18_marker_tree_p(tail(e)))
            )
        } else {
            None
        }
    } else {
        None
    }
}

/// Remove the host nullable wrapper, not the Alien value, once its nonnil test has succeeded.
// local
fn xar_t18_nonnil_expr(e: Val, env: Val, stbl: Val, lang: String) -> String {
    let arg = head(tail(e));
    let v = xar_t18_render_operand(arg, env, stbl, lang);
    if ((lang == "go") && symbolp(arg) && (!stbl.is_none())) {
        let tgt = stbl.get(concat("__go_ltype_", v));
        if (stringp(tgt) && al_truthy(&(string_eq_at(tgt, 0, "*")))) {
            concat("(*", v, ")")
        } else {
            v
        }
    } else if (lang == "cpp") {
        concat("([]<typename T>(const T& x) { if constexpr (requires { x.has_value(); *x; }) return *x; else return x; })(", v, ")")
    } else if (lang == "swift") {
        concat("__alienT18Unwrap(", v, ")")
    } else if (lang == "kotlin") {
        concat("(", v, "!!)")
    } else if (lang == "rust") {
        let c = xar_t18_st_rs_classify(xar_t18_st_rs_infer_op(arg, env, stbl), env, stbl);
        if al_eq(al_at(c, 0), sym("opt")) {
            concat("(", v, ").as_ref().expect(\"non-nil binding\").clone()")
        } else {
            v
        }
    } else {
        v
    }
}

/// Central marker dispatch keeps target expression emitters limited to a single thin arm.
pub fn xar_t18_expr(e: Val, env: Val, stbl: Val, lang: String) -> String {
    if al_eq(head(e), sym("__xar_t18_rs_some")) {
        concat("Some(", xar_t18_render_operand(head(tail(e)), env, stbl, lang), ")")
    } else if al_eq(head(e), sym("__xar_t18_nonnil")) {
        xar_t18_nonnil_expr(e, env, stbl, lang)
    } else if al_eq(head(e), sym("__xar_t18_equal")) {
        xar_t18_equal_expr(e, env, stbl, lang)
    } else if al_eq(head(e), sym("__xar_t18_exact")) {
        xar_t18_exact_expr(e, env, stbl, lang)
    } else if al_eq(head(e), sym("__xar_t18_nominal")) {
        xar_t18_nominal_expr(e, env, stbl, lang)
    } else if al_eq(head(e), sym("__xar_t18_field")) {
        xar_t18_field_expr(e, env, stbl, lang)
    } else if ((lang == "py") || (lang == "js") || (lang == "ts") || (lang == "erl")) {
        xar_t18_dynamic_expr(e, env, stbl, lang)
    } else {
        xar_t18_static_expr(e, env, stbl, lang)
    }
}

/// Normalize a type symbol to lowercase with any leading uniqueness sigil stripped, or "nil"/"".
// local
fn xar_t18_st_ty_name(ty: Val) -> String {
    if ty.is_none() {
        "nil"
    } else if symbolp(ty) {
        let (_b, nm) = xar_strip_bang(string_downcase(ty.to_string()));
        nm
    } else {
        ""
    }
}

/// Expand bare non-refinement type aliases before classifying a kind or narrow target.
// local
fn xar_t18_st_resolve_ty(ty: Val, env: Val, stbl: Val) -> Val {
    if (symbolp(ty) && (!ty.is_none()) && (!stbl.is_none())) {
        xar_expand_ty_alias(ty, env, stbl, 8)
    } else {
        ty
    }
}

/// Return the canonical stbl key when `ty` names a monomorphic user struct or ADT, else nil.
// local
fn xar_t18_st_mono_nominal_key(ty: Val, env: Val, stbl: Val) -> Val {
    if (stbl.is_none() || (!symbolp(ty)) || ty.is_none()) {
        None
    } else {
        let raw = ty.to_string();
        let (tmod, mem) = xar_resolve_mod_sym(raw, true, env, stbl);
        let key = (if (!tmod.is_none()) { concat(tmod, "/", string_downcase(mem)) } else { string_downcase(raw) });
        if ((stbl.contains_key(concat("__is_struct_", key)) ||
                stbl.contains_key(concat("__adt_dtag_", key))) &&
            (!(stbl.contains_key(concat("__type_tparams_", key))))) {
            key
        } else {
            None
        }
    }
}

/// Map a packed vector Alien type name to its concrete target spelling, or nil if not packed.
// local
fn xar_t18_st_packed_vec_type(nm: String, lang: String) -> Val {
    if (lang == "go") {
        if (nm == "i64-vec") {
            "[]int64"
        } else if (nm == "f64-vec") {
            "[]float64"
        } else if (nm == "f32-vec") {
            "[]float32"
        } else if (nm == "i32-vec") {
            "[]int32"
        } else if (nm == "u8-vec") {
            "[]uint8"
        } else {
            None
        }
    } else if (lang == "cpp") {
        if (nm == "i64-vec") {
            "std::vector<int64_t>"
        } else if (nm == "f64-vec") {
            "std::vector<double>"
        } else if (nm == "f32-vec") {
            "std::vector<float>"
        } else if (nm == "i32-vec") {
            "std::vector<int32_t>"
        } else if (nm == "u8-vec") {
            "std::vector<uint8_t>"
        } else {
            None
        }
    } else if (lang == "swift") {
        if (nm == "i64-vec") {
            "[Int64]"
        } else if (nm == "f64-vec") {
            "[Double]"
        } else if (nm == "f32-vec") {
            "[Float]"
        } else if (nm == "i32-vec") {
            "[Int32]"
        } else if (nm == "u8-vec") {
            "[UInt8]"
        } else {
            None
        }
    } else if (lang == "kotlin") {
        if (nm == "i64-vec") {
            "LongArray"
        } else if (nm == "f64-vec") {
            "DoubleArray"
        } else if (nm == "f32-vec") {
            "FloatArray"
        } else if (nm == "i32-vec") {
            "IntArray"
        } else if (nm == "u8-vec") {
            "ByteArray"
        } else {
            None
        }
    } else if (lang == "rust") {
        if (nm == "i64-vec") {
            "Vec<i64>"
        } else if (nm == "f64-vec") {
            "Vec<f64>"
        } else if (nm == "f32-vec") {
            "Vec<f32>"
        } else if (nm == "i32-vec") {
            "Vec<i32>"
        } else if (nm == "u8-vec") {
            "Vec<u8>"
        } else {
            None
        }
    } else {
        None
    }
}

/// Look up the static Go local type recorded in `stbl` when `op-expr` is a tracked variable.
// local
fn xar_t18_st_go_ltype(op_expr: Val, env: Val, stbl: Val) -> Val {
    if (symbolp(op_expr) && (!stbl.is_none())) {
        let lt = stbl.get(concat("__go_ltype_", xar_go_env_lookup(op_expr.to_string(), env, stbl)));
        if stringp(lt) {
            xar_strip_blk_cmts(lt)
        } else {
            None
        }
    } else {
        None
    }
}

/// Emit a Go `nil` test handling both untyped `any` values and typed pointer optionals `*T`.
// local
fn xar_t18_st_go_nil_kind(op_expr: Val, v: String, env: Val, stbl: Val) -> String {
    let lt = xar_t18_st_go_ltype(op_expr, env, stbl);
    if (stringp(lt) && (lt.len() > 1) && (al_at(lt, 0) == 42)) {
        if (lt == "*bool") {
            concat("(", v, " == nil || !*", v, ")")
        } else {
            concat("(", v, " == nil)")
        }
    } else {
        concat("func(x any) bool { switch p := x.(type) { ", "case nil: return true; case bool: return !p; ", "case *int64: return p == nil; case *int: return p == nil; ", "case *float64: return p == nil; case *string: return p == nil; ", "case *bool: return p == nil || !*p; case *AlSym: return p == nil; ", "case *map[any]any: return p == nil; default: return false } }(", v, ")")
    }
}

/// Emit a Go host-bool kind guard enforcing strict bool, fix61 range, and distinct `AlSym`.
// local
fn xar_t18_st_go_kind(ty0: Val, op_expr: Val, v: String, env: Val, stbl: Val) -> String {
    let ty = xar_t18_st_resolve_ty(ty0, env, stbl);
    let nm = xar_t18_st_ty_name(ty);
    let lt = xar_t18_st_go_ltype(op_expr, env, stbl);
    let pv = xar_t18_st_packed_vec_type(nm, "go");
    let nom = xar_t18_st_mono_nominal_key(ty, env, stbl);
    if (nm == "nil") {
        xar_t18_st_go_nil_kind(op_expr, v, env, stbl)
    } else if al_truthy(&(xar_str_eq2(nm, "i64", "fixnum"))) {
        concat("func(x any) bool { switch n := x.(type) { ", "case int64: return n >= -(int64(1)<<60) && n < (int64(1)<<60); ", "case int: m := int64(n); return m >= -(int64(1)<<60) && m < (int64(1)<<60); ", "case *int64: return n != nil && *n >= -(int64(1)<<60) && *n < (int64(1)<<60); ", "default: return false } }(", v, ")")
    } else if (nm == "int") {
        concat("func(x any) bool { switch n := x.(type) { ", "case int64, int: return true; case *int64: return n != nil; default: return false } }(", v, ")")
    } else if al_truthy(&(xar_str_eq2(nm, "f64", "float"))) {
        concat("func(x any) bool { switch n := x.(type) { ", "case float64: return true; case *float64: return n != nil; default: return false } }(", v, ")")
    } else if al_truthy(&(xar_str_eq2(nm, "num", "number"))) {
        concat("func(x any) bool { switch n := x.(type) { ", "case int64, int, float64: return true; case *int64: return n != nil; ", "case *float64: return n != nil; default: return false } }(", v, ")")
    } else if ((nm == "str") || (nm == "string")) {
        concat("func(x any) bool { switch s := x.(type) { ", "case string: return true; case *string: return s != nil; default: return false } }(", v, ")")
    } else if al_truthy(&(xar_str_eq2(nm, "sym", "symbol"))) {
        concat("func(x any) bool { switch s := x.(type) { ", "case AlSym: return true; case *AlSym: return s != nil; ", "case bool: return s; case *bool: return s != nil && *s; default: return false } }(", v, ")")
    } else if al_truthy(&(xar_str_eq2(nm, "bool", "boolean"))) {
        concat("func(x any) bool { switch p := x.(type) { ", "case nil, bool, *bool: return true; ", "case *int64: return p == nil; case *int: return p == nil; ", "case *float64: return p == nil; case *string: return p == nil; ", "case *AlSym: return p == nil; case *map[any]any: return p == nil; ", "default: return false } }(", v, ")")
    } else if (nm == "map") {
        xar_t18_st_go_map_kind(lt, v)
    } else if (nm == "pair") {
        concat("func(x any) bool { switch p := x.(type) { ", "case AlPair: return true; case *AlPair: return p != nil; default: return false } }(", v, ")")
    } else if (!pv.is_none()) {
        concat("func(x any) bool { _, ok := x.(", pv, "); return ok }(", v, ")")
    } else if (!nom.is_none()) {
        let tn = xar_go_lookup_pascal(ty.to_string(), env, stbl, xar_go_stbl_kw(stbl));
        concat("func(x any) bool { switch p := x.(type) { case ", tn, ": return true; case *", tn, ": return p != nil; default: return false } }(", v, ")")
    } else {
        xar_t18_unsupported(concat("type pattern ", format_sexp(ty0)), "go")
    }
}

/// Emit a Go narrowing conversion after a successful type guard, unwrapping pointer optionals.
// local
fn xar_t18_st_go_as(ty0: Val, v: String, env: Val, stbl: Val) -> String {
    let ty = xar_t18_st_resolve_ty(ty0, env, stbl);
    let nm = xar_t18_st_ty_name(ty);
    let pv = xar_t18_st_packed_vec_type(nm, "go");
    let nom = xar_t18_st_mono_nominal_key(ty, env, stbl);
    if ((nm == "i64") || (nm == "fixnum") || (nm == "int")) {
        concat("alNarrow[int64](", v, ")")
    } else if al_truthy(&(xar_str_eq2(nm, "f64", "float"))) {
        concat("func(x any) float64 { if p, ok := x.(*float64); ok && p != nil { return *p }; return x.(float64) }(", v, ")")
    } else if ((nm == "str") || (nm == "string") || (nm == "slice")) {
        concat("func(x any) string { if p, ok := x.(*string); ok && p != nil { return *p }; return x.(string) }(", v, ")")
    } else if al_truthy(&(xar_str_eq2(nm, "bool", "boolean"))) {
        concat("func(x any) bool { switch b := x.(type) { case bool: return b; case *bool: return b != nil && *b; default: return false } }(", v, ")")
    } else if al_truthy(&(xar_str_eq2(nm, "sym", "symbol"))) {
        concat("func(x any) AlSym { switch s := x.(type) { case AlSym: return s; case *AlSym: if s != nil { return *s }; case bool: if s { return alSym(\"t\") } }; return x.(AlSym) }(", v, ")")
    } else if ((nm == "map") || al_truthy(&(xar_t15_record_p(ty)))) {
        concat("func(x any) map[any]any { if p, ok := x.(*map[any]any); ok && p != nil { return *p }; return x.(map[any]any) }(", v, ")")
    } else if ((nm == "num") || (nm == "number") || (nm == "any") || (nm == "val")) {
        concat("any(", v, ")")
    } else if (nm == "nil") {
        "nil"
    } else if (nm == "pair") {
        concat("func(x any) AlPair { if p, ok := x.(*AlPair); ok && p != nil { return *p }; return x.(AlPair) }(", v, ")")
    } else if (!pv.is_none()) {
        concat("func(x any) ", pv, " { return x.(", pv, ") }(", v, ")")
    } else if (!nom.is_none()) {
        let tn = xar_go_lookup_pascal(ty.to_string(), env, stbl, xar_go_stbl_kw(stbl));
        concat("func(x any) ", tn, " { if p, ok := x.(*", tn, "); ok && p != nil { return *p }; return x.(", tn, ") }(", v, ")")
    } else {
        xar_t18_unsupported(concat("type narrow ", format_sexp(ty0)), "go")
    }
}

/// Emit a Go map-kind guard handling `map[any]any`, `map[AlSym]any`, pointer optionals, and typed maps.
// local
fn xar_t18_st_go_map_kind(lt: Val, v: String) -> String {
    if (stringp(lt) && al_truthy(&(string_eq_at(lt, 0, "map[")))) {
        concat("(", v, " != nil)")
    } else {
        concat("func(x any) bool { switch m := x.(type) { ", "case map[any]any: return m != nil; ", "case *map[any]any: return m != nil && *m != nil; ", "case map[AlSym]any: return m != nil; ", "case *map[AlSym]any: return m != nil && *m != nil; ", "default: return false } }(", v, ")")
    }
}

/// True when a Go local type string is a typed map whose key type accepts `AlSym` (`map[AlSym]...`).
// local
fn xar_t18_st_go_alsym_map_p(lt: Val) -> bool {
    (if stringp(lt) { string_eq_at(lt, 0, "map[AlSym]") } else { None })
}

/// True when a Go local type string is a typed map with a non-`any`, non-`AlSym` key type.
// local
fn xar_t18_st_go_other_map_p(lt: Val) -> bool {
    if stringp(lt) {
        if al_truthy(&(string_eq_at(lt, 0, "map["))) {
            (
                (!(al_truthy(&(string_eq_at(lt, 0, "map[any]"))))) &&
                (!(al_truthy(&(string_eq_at(lt, 0, "map[AlSym]")))))
            )
        } else {
            None
        }
    } else {
        None
    }
}

/// Dispatch all Wave-T18 internal markers for Go.
// local
fn xar_t18_st_go_expr(expr: Val, env: Val, stbl: Val) -> String {
    let h = head(expr);
    if al_eq(h, sym("__xar_t18_failure")) {
        "func() any { panic(\"Match failure\") }()"
    } else if al_eq(h, sym("__xar_t18_kind")) {
        xar_t18_st_go_kind(head(tail(expr)), nth(2, expr), xar_t18_render_operand(nth(2, expr), env, stbl, "go"), env, stbl)
    } else if al_eq(h, sym("__xar_t18_as")) {
        xar_t18_st_go_as(head(tail(expr)), xar_t18_render_operand(nth(2, expr), env, stbl, "go"), env, stbl)
    } else if al_eq(h, sym("__xar_t18_map_has")) {
        let mop = head(tail(expr));
        let lt = xar_t18_st_go_ltype(mop, env, stbl);
        let m = xar_t18_render_operand(mop, env, stbl, "go");
        let k = xar_t18_render_operand(nth(2, expr), env, stbl, "go");
        if al_truthy(&(xar_t18_st_go_alsym_map_p(lt))) {
            concat("func() bool { if ", m, " == nil { return false }; _, ok := ", m, "[", k, "]; return ok }()")
        } else if al_truthy(&(xar_t18_st_go_other_map_p(lt))) {
            "false"
        } else {
            concat("func(m any, k any) bool { switch mp := m.(type) { ", "case map[any]any: _, ok := mp[k]; return ok; ", "case *map[any]any: if mp == nil || *mp == nil { return false }; _, ok := (*mp)[k]; return ok; ", "case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return false }; _, ok = mp[ks]; return ok; ", "case *map[AlSym]any: if mp == nil || *mp == nil { return false }; ks, ok := k.(AlSym); if !ok { return false }; _, ok = (*mp)[ks]; return ok; ", "default: return false } }(", m, ", ", k, ")")
        }
    } else if al_eq(h, sym("__xar_t18_map_get")) {
        let mop = head(tail(expr));
        let lt = xar_t18_st_go_ltype(mop, env, stbl);
        let m = xar_t18_render_operand(mop, env, stbl, "go");
        let k = xar_t18_render_operand(nth(2, expr), env, stbl, "go");
        if al_truthy(&(xar_t18_st_go_alsym_map_p(lt))) {
            concat("func() any { if ", m, " == nil { return nil }; v, ok := ", m, "[", k, "]; if !ok { return nil }; return v }()")
        } else if al_truthy(&(xar_t18_st_go_other_map_p(lt))) {
            "nil"
        } else {
            concat("func(m any, k any) any { switch mp := m.(type) { ", "case map[any]any: return mp[k]; ", "case *map[any]any: if mp == nil || *mp == nil { return nil }; return (*mp)[k]; ", "case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return nil }; return mp[ks]; ", "case *map[AlSym]any: if mp == nil || *mp == nil { return nil }; ks, ok := k.(AlSym); if !ok { return nil }; return (*mp)[ks]; ", "default: return nil } }(", m, ", ", k, ")")
        }
    } else if al_eq(h, sym("__xar_t18_map_size")) {
        let mop = head(tail(expr));
        let lt = xar_t18_st_go_ltype(mop, env, stbl);
        let m = xar_t18_render_operand(mop, env, stbl, "go");
        if (stringp(lt) && al_truthy(&(string_eq_at(lt, 0, "map[")))) {
            concat("func() int { if ", m, " == nil { return -1 }; return len(", m, ") }()")
        } else {
            concat("func(m any) int { switch mp := m.(type) { ", "case map[any]any: return len(mp); ", "case *map[any]any: if mp == nil || *mp == nil { return -1 }; return len(*mp); ", "case map[AlSym]any: return len(mp); ", "case *map[AlSym]any: if mp == nil || *mp == nil { return -1 }; return len(*mp); ", "default: return -1 } }(", m, ")")
        }
    } else {
        xar_t18_unsupported(concat("marker ", format_sexp(h)), "go")
    }
}

/// Emit a C++20 host-bool kind guard handling `AlVal`, `std::optional`, and concrete types cleanly.
// local
fn xar_t18_st_cpp_kind(ty0: Val, v: String, env: Val, stbl: Val) -> String {
    let ty = xar_t18_st_resolve_ty(ty0, env, stbl);
    let nm = xar_t18_st_ty_name(ty);
    let pv = xar_t18_st_packed_vec_type(nm, "cpp");
    let nom = xar_t18_st_mono_nominal_key(ty, env, stbl);
    if (nm == "nil") {
        concat("al_is_null(", v, ")")
    } else if al_truthy(&(xar_str_eq2(nm, "i64", "fixnum"))) {
        concat("([&](const auto& _x) -> bool { using _D = std::decay_t<decltype(_x)>; ", "if constexpr (std::is_integral_v<_D> && !std::is_same_v<_D, bool>) { ", "const int64_t _n = static_cast<int64_t>(_x); return _n >= -(int64_t{1} << 60) && _n < (int64_t{1} << 60); } ", "else if constexpr (std::is_same_v<_D, AlVal>) { ", "return _x.is_int() && _x.iv >= -(int64_t{1} << 60) && _x.iv < (int64_t{1} << 60); } ", "else if constexpr (requires { _x.has_value(); *_x; }) { if (!_x.has_value()) return false; ", "const AlVal _v(*_x); return _v.is_int() && _v.iv >= -(int64_t{1} << 60) && _v.iv < (int64_t{1} << 60); } ", "else { (void)_x; return false; } }(", v, "))")
    } else if (nm == "int") {
        concat("al_is_int(", v, ")")
    } else if al_truthy(&(xar_str_eq2(nm, "f64", "float"))) {
        concat("al_is_f64(", v, ")")
    } else if al_truthy(&(xar_str_eq2(nm, "num", "number"))) {
        concat("([&](const auto& _x) -> bool { return al_is_int(_x) || al_is_f64(_x); }(", v, "))")
    } else if ((nm == "str") || (nm == "string")) {
        concat("al_is_str(", v, ")")
    } else if al_truthy(&(xar_str_eq2(nm, "sym", "symbol"))) {
        concat("([&](const auto& _x) -> bool { using _D = std::decay_t<decltype(_x)>; ", "if constexpr (std::is_same_v<_D, bool>) return _x; ", "else if constexpr (std::is_same_v<_D, AlVal>) return _x.is_sym() || _x.kind == AlVal::Kind::Bool; ", "else if constexpr (requires { _x.name; requires std::is_same_v<std::decay_t<decltype(_x.name)>, std::string>; }) { (void)_x; return true; } ", "else if constexpr (requires { _x.has_value(); *_x; }) { if (!_x.has_value()) return false; ", "const AlVal _v(*_x); return _v.is_sym() || _v.kind == AlVal::Kind::Bool; } ", "else { (void)_x; return false; } }(", v, "))")
    } else if al_truthy(&(xar_str_eq2(nm, "bool", "boolean"))) {
        concat("([&](const auto& _x) -> bool { using _D = std::decay_t<decltype(_x)>; ", "if constexpr (std::is_same_v<_D, bool> || std::is_same_v<_D, std::nullptr_t>) { (void)_x; return true; } ", "else if constexpr (std::is_same_v<_D, AlVal>) return _x.kind == AlVal::Kind::Nil || _x.kind == AlVal::Kind::Bool; ", "else if constexpr (requires { _x.has_value(); *_x; }) { if (!_x.has_value()) return true; ", "const AlVal _v(*_x); return _v.kind == AlVal::Kind::Nil || _v.kind == AlVal::Kind::Bool; } ", "else { (void)_x; return false; } }(", v, "))")
    } else if (nm == "map") {
        concat("([&](const auto& _x) -> bool { using _D = std::decay_t<decltype(_x)>; ", "if constexpr (requires { typename _D::mapped_type; }) { (void)_x; return true; } ", "else if constexpr (std::is_same_v<_D, AlVal>) return _x.template try_as<AlMap>() != nullptr; ", "else if constexpr (requires { _x.has_value(); *_x; }) { if (!_x.has_value()) return false; ", "using _E = std::decay_t<decltype(*_x)>; ", "if constexpr (requires { typename _E::mapped_type; }) return true; ", "else if constexpr (std::is_same_v<_E, AlVal>) return _x->template try_as<AlMap>() != nullptr; ", "else return false; } ", "else { (void)_x; return false; } }(", v, "))")
    } else if (nm == "pair") {
        concat("([&](const auto& _x) -> bool { using _D = std::decay_t<decltype(_x)>; ", "if constexpr (std::is_same_v<_D, AlPair> || requires { _x.first; _x.second; }) { (void)_x; return true; } ", "else if constexpr (std::is_same_v<_D, AlVal>) return _x.template try_as<AlPair>() != nullptr; ", "else if constexpr (requires { _x.has_value(); *_x; }) return _x.has_value() && al_is_pair(*_x); ", "else { (void)_x; return false; } }(", v, "))")
    } else if (!pv.is_none()) {
        concat("([&](const auto& _x) -> bool { if constexpr (requires { _x.has_value(); *_x; }) return _x.has_value() && al_is<", pv, ">(*_x); else return al_is<", pv, ">(_x); }(", v, "))")
    } else if (!nom.is_none()) {
        let tn = xar_cpp_lookup_pascal(ty.to_string(), env, stbl, xar_cpp_stbl_kw(stbl));
        concat("([&](const auto& _x) -> bool { if constexpr (requires { _x.has_value(); *_x; }) return _x.has_value() && al_is<", tn, ">(*_x); else return al_is<", tn, ">(_x); }(", v, "))")
    } else {
        xar_t18_unsupported(concat("type pattern ", format_sexp(ty0)), "cpp")
    }
}

/// Emit a C++20 narrowing conversion through `al_narrow<T>`, keeping `AlSym` handling for `true`.
// local
fn xar_t18_st_cpp_as(ty0: Val, v: String, env: Val, stbl: Val) -> String {
    let ty = xar_t18_st_resolve_ty(ty0, env, stbl);
    let nm = xar_t18_st_ty_name(ty);
    let pv = xar_t18_st_packed_vec_type(nm, "cpp");
    let nom = xar_t18_st_mono_nominal_key(ty, env, stbl);
    if ((nm == "i64") || (nm == "fixnum") || (nm == "int")) {
        concat("al_narrow<int64_t>(", v, ")")
    } else if al_truthy(&(xar_str_eq2(nm, "f64", "float"))) {
        concat("al_narrow<double>(", v, ")")
    } else if ((nm == "str") || (nm == "string") || (nm == "slice")) {
        concat("al_narrow<std::string>(", v, ")")
    } else if al_truthy(&(xar_str_eq2(nm, "bool", "boolean"))) {
        concat("al_narrow<bool>(", v, ")")
    } else if al_truthy(&(xar_str_eq2(nm, "sym", "symbol"))) {
        concat("([&](const auto& _x) -> AlSym { using _D = std::decay_t<decltype(_x)>; ", "if constexpr (std::is_same_v<_D, bool>) return al_sym(_x ? \"t\" : \"nil\"); ", "else if constexpr (std::is_same_v<_D, AlVal>) return _x.kind == AlVal::Kind::Bool ? al_sym(\"t\") : AlSym{_x.sv}; ", "else return al_narrow<AlSym>(_x); }(", v, "))")
    } else if ((nm == "map") || al_truthy(&(xar_t15_record_p(ty)))) {
        concat("al_narrow<AlMap>(", v, ")")
    } else if ((nm == "num") || (nm == "number") || (nm == "any") || (nm == "val")) {
        concat("AlVal(", v, ")")
    } else if (nm == "nil") {
        "nullptr"
    } else if (nm == "pair") {
        concat("al_narrow<AlPair>(", v, ")")
    } else if (!pv.is_none()) {
        concat("al_narrow<", pv, ">(", v, ")")
    } else if (!nom.is_none()) {
        concat("al_narrow<", xar_cpp_lookup_pascal(ty.to_string(), env, stbl, xar_cpp_stbl_kw(stbl)), ">(", v, ")")
    } else {
        xar_t18_unsupported(concat("type narrow ", format_sexp(ty0)), "cpp")
    }
}

/// Dispatch all Wave-T18 internal markers for C++20.
// local
fn xar_t18_st_cpp_expr(expr: Val, env: Val, stbl: Val) -> String {
    let h = head(expr);
    if al_eq(h, sym("__xar_t18_failure")) {
        "al_error(\"Match failure\")"
    } else if al_eq(h, sym("__xar_t18_kind")) {
        xar_t18_st_cpp_kind(head(tail(expr)), xar_t18_render_operand(nth(2, expr), env, stbl, "cpp"), env, stbl)
    } else if al_eq(h, sym("__xar_t18_as")) {
        xar_t18_st_cpp_as(head(tail(expr)), xar_t18_render_operand(nth(2, expr), env, stbl, "cpp"), env, stbl)
    } else if al_eq(h, sym("__xar_t18_map_has")) {
        let m = xar_t18_render_operand(head(tail(expr)), env, stbl, "cpp");
        let k = xar_t18_render_operand(nth(2, expr), env, stbl, "cpp");
        concat("([&](const auto& _m, const auto& _k) -> bool { ", "if constexpr (requires { _m.has_value(); *_m; }) return _m.has_value() && al_has(*_m, _k); ", "else return al_has(_m, _k); }(", m, ", ", k, "))")
    } else if al_eq(h, sym("__xar_t18_map_get")) {
        let m = xar_t18_render_operand(head(tail(expr)), env, stbl, "cpp");
        let k = xar_t18_render_operand(nth(2, expr), env, stbl, "cpp");
        concat("([&](const auto& _m, const auto& _k) -> AlVal { ", "if constexpr (requires { _m.has_value(); *_m; }) return (_m.has_value() && al_has(*_m, _k)) ? AlVal(al_get(*_m, _k)) : AlVal{}; ", "else return al_has(_m, _k) ? AlVal(al_get(_m, _k)) : AlVal{}; }(", m, ", ", k, "))")
    } else if al_eq(h, sym("__xar_t18_map_size")) {
        let m = xar_t18_render_operand(head(tail(expr)), env, stbl, "cpp");
        concat("([&](const auto& _m) -> int64_t { using _D = std::decay_t<decltype(_m)>; ", "if constexpr (requires { typename _D::mapped_type; _m.size(); }) return static_cast<int64_t>(_m.size()); ", "else if constexpr (std::is_same_v<_D, AlVal>) { if (const auto* _mp = _m.template try_as<AlMap>()) return static_cast<int64_t>(_mp->size()); return -1; } ", "else if constexpr (requires { _m.has_value(); *_m; }) { if (!_m.has_value()) return -1; ", "using _E = std::decay_t<decltype(*_m)>; ", "if constexpr (requires { typename _E::mapped_type; _m->size(); }) return static_cast<int64_t>(_m->size()); ", "else if constexpr (std::is_same_v<_E, AlVal>) { if (const auto* _mp = _m->template try_as<AlMap>()) return static_cast<int64_t>(_mp->size()); return -1; } ", "else return -1; } else { (void)_m; return -1; } }(", m, "))")
    } else {
        xar_t18_unsupported(concat("marker ", format_sexp(h)), "cpp")
    }
}

/// Emit a Swift host-Bool kind guard; fails closed on `sym` since Swift erases symbols to `String`.
// local
fn xar_t18_st_sw_kind(ty0: Val, v: String, env: Val, stbl: Val) -> String {
    let ty = xar_t18_st_resolve_ty(ty0, env, stbl);
    let nm = xar_t18_st_ty_name(ty);
    let pv = xar_t18_st_packed_vec_type(nm, "swift");
    let nom = xar_t18_st_mono_nominal_key(ty, env, stbl);
    if (nm == "nil") {
        concat("({ (_ x: Any?) -> Bool in guard let v = x else { return true }; ", "if let b = v as? Bool { return !b }; ", "if case Optional<Any>.none = v { return true }; return false }(", v, "))")
    } else if al_truthy(&(xar_str_eq2(nm, "i64", "fixnum"))) {
        concat("({ (_ x: Any?) -> Bool in guard let v = x else { return false }; ", "if let n = v as? Int64 { return n >= -(Int64(1) << 60) && n < (Int64(1) << 60) }; ", "if let n = v as? Int { let m = Int64(n); return m >= -(Int64(1) << 60) && m < (Int64(1) << 60) }; ", "return false }(", v, "))")
    } else if (nm == "int") {
        concat("({ (_ x: Any?) -> Bool in guard let v = x else { return false }; return (v is Int64) || (v is Int) }(", v, "))")
    } else if al_truthy(&(xar_str_eq2(nm, "f64", "float"))) {
        concat("({ (_ x: Any?) -> Bool in guard let v = x else { return false }; return v is Double }(", v, "))")
    } else if al_truthy(&(xar_str_eq2(nm, "num", "number"))) {
        concat("({ (_ x: Any?) -> Bool in guard let v = x else { return false }; return (v is Int64) || (v is Int) || (v is Double) }(", v, "))")
    } else if ((nm == "str") || (nm == "string") || (nm == "slice")) {
        concat("({ (_ x: Any?) -> Bool in guard let v = x else { return false }; return v is String }(", v, "))")
    } else if al_truthy(&(xar_str_eq2(nm, "bool", "boolean"))) {
        concat("({ (_ x: Any?) -> Bool in guard let v = x else { return true }; ", "if v is Bool { return true }; if case Optional<Any>.none = v { return true }; return false }(", v, "))")
    } else if (nm == "map") {
        concat("({ (_ x: Any?) -> Bool in guard let v = x else { return false }; return v is [AnyHashable: Any] }(", v, "))")
    } else if (!pv.is_none()) {
        concat("({ (_ x: Any?) -> Bool in guard let v = x else { return false }; return v is ", pv, " }(", v, "))")
    } else if (!nom.is_none()) {
        let tn = xar_sw_lookup_pascal(ty.to_string(), env, stbl, xar_sw_stbl_kw(stbl));
        concat("({ (_ x: Any?) -> Bool in guard let v = x else { return false }; return v is ", tn, " }(", v, "))")
    } else {
        xar_t18_unsupported(concat("type pattern ", format_sexp(ty0)), "swift")
    }
}

/// Emit a Swift narrowing conversion that accepts both `Any`/`T` and `Any?`/`T?` without cast warnings.
// local
fn xar_t18_st_sw_as(ty0: Val, v: String, env: Val, stbl: Val) -> String {
    let ty = xar_t18_st_resolve_ty(ty0, env, stbl);
    let nm = xar_t18_st_ty_name(ty);
    let pv = xar_t18_st_packed_vec_type(nm, "swift");
    let nom = xar_t18_st_mono_nominal_key(ty, env, stbl);
    if al_truthy(&(xar_str_eq2(nm, "i64", "fixnum"))) {
        concat("({ (_ x: Any?) -> Int64 in if let n = x as? Int64 { return n }; ", "if let n = x as? Int { return Int64(n) }; fatalError(\"Match narrow failed\") }(", v, "))")
    } else if (nm == "int") {
        concat("({ (_ x: Any?) -> Int in if let n = x as? Int { return n }; ", "if let n = x as? Int64 { return Int(n) }; fatalError(\"Match narrow failed\") }(", v, "))")
    } else if al_truthy(&(xar_str_eq2(nm, "f64", "float"))) {
        concat("({ (_ x: Any?) -> Double in x as! Double }(", v, "))")
    } else if ((nm == "str") || (nm == "string") || (nm == "slice")) {
        concat("({ (_ x: Any?) -> String in x as! String }(", v, "))")
    } else if al_truthy(&(xar_str_eq2(nm, "bool", "boolean"))) {
        concat("({ (_ x: Any?) -> Bool in (x as? Bool) ?? false }(", v, "))")
    } else if ((nm == "map") || al_truthy(&(xar_t15_record_p(ty)))) {
        concat("({ (_ x: Any?) -> [AnyHashable: Any] in x as! [AnyHashable: Any] }(", v, "))")
    } else if ((nm == "num") || (nm == "number") || (nm == "any") || (nm == "val")) {
        concat("(", v, ")")
    } else if (nm == "nil") {
        "nil"
    } else if (!pv.is_none()) {
        concat("({ (_ x: Any?) -> ", pv, " in x as! ", pv, " }(", v, "))")
    } else if (!nom.is_none()) {
        let tn = xar_sw_lookup_pascal(ty.to_string(), env, stbl, xar_sw_stbl_kw(stbl));
        concat("({ (_ x: Any?) -> ", tn, " in x as! ", tn, " }(", v, "))")
    } else {
        xar_t18_unsupported(concat("type narrow ", format_sexp(ty0)), "swift")
    }
}

/// Dispatch all Wave-T18 internal markers for Swift, unwrapping boxed `Optional<Any>.none` on reads.
// local
fn xar_t18_st_sw_expr(expr: Val, env: Val, stbl: Val) -> String {
    let h = head(expr);
    if al_eq(h, sym("__xar_t18_failure")) {
        "fatalError(\"Match failure\")"
    } else if al_eq(h, sym("__xar_t18_kind")) {
        xar_t18_st_sw_kind(head(tail(expr)), xar_t18_render_operand(nth(2, expr), env, stbl, "swift"), env, stbl)
    } else if al_eq(h, sym("__xar_t18_as")) {
        xar_t18_st_sw_as(head(tail(expr)), xar_t18_render_operand(nth(2, expr), env, stbl, "swift"), env, stbl)
    } else if al_eq(h, sym("__xar_t18_sym_kind")) {
        let v = xar_t18_render_operand(head(tail(expr)), env, stbl, "swift");
        concat("({ (_ x: Any?) -> Bool in guard let v = x else { return false }; ", "if v is String { return true }; if let b = v as? Bool { return b }; return false }(", v, "))")
    } else if al_eq(h, sym("__xar_t18_sym_as")) {
        let v = xar_t18_render_operand(head(tail(expr)), env, stbl, "swift");
        concat("({ (_ x: Any?) -> String in if let s = x as? String { return s }; ", "if let b = x as? Bool, b { return \"t\" }; fatalError(\"Match narrow failed\") }(", v, "))")
    } else if al_eq(h, sym("__xar_t18_map_has")) {
        let m = xar_t18_render_operand(head(tail(expr)), env, stbl, "swift");
        let k = xar_t18_render_operand(nth(2, expr), env, stbl, "swift");
        concat("({ (_ m: Any?, _ k: AnyHashable) -> Bool in ", "guard let d = m as? [AnyHashable: Any] else { return false }; ", "return d.index(forKey: k) != nil }(", m, ", ", k, "))")
    } else if al_eq(h, sym("__xar_t18_map_get")) {
        let m = xar_t18_render_operand(head(tail(expr)), env, stbl, "swift");
        let k = xar_t18_render_operand(nth(2, expr), env, stbl, "swift");
        concat("({ (_ m: Any?, _ k: AnyHashable) -> Any? in ", "guard let d = m as? [AnyHashable: Any], let v = d[k] else { return nil }; ", "if case Optional<Any>.none = v { return nil }; return v }(", m, ", ", k, "))")
    } else if al_eq(h, sym("__xar_t18_map_size")) {
        let m = xar_t18_render_operand(head(tail(expr)), env, stbl, "swift");
        concat("({ (_ m: Any?) -> Int64 in ", "guard let d = m as? [AnyHashable: Any] else { return -1 }; ", "return Int64(d.count) }(", m, "))")
    } else {
        xar_t18_unsupported(concat("marker ", format_sexp(h)), "swift")
    }
}

/// Emit a Kotlin host-Boolean kind guard; fails closed on `sym` since Kotlin erases symbols to `String`.
// local
fn xar_t18_st_kt_kind(ty0: Val, v: String, env: Val, stbl: Val) -> String {
    let ty = xar_t18_st_resolve_ty(ty0, env, stbl);
    let nm = xar_t18_st_ty_name(ty);
    let pv = xar_t18_st_packed_vec_type(nm, "kotlin");
    let nom = xar_t18_st_mono_nominal_key(ty, env, stbl);
    if (nm == "nil") {
        concat("((", v, " as Any?).let { _x -> _x == null || _x == false })")
    } else if al_truthy(&(xar_str_eq2(nm, "i64", "fixnum"))) {
        concat("((", v, " as Any?).let { _x -> when (_x) { ", "is Long -> _x >= -(1L shl 60) && _x < (1L shl 60); ", "is Int -> true; else -> false } })")
    } else if (nm == "int") {
        concat("((", v, " as Any?).let { _x -> _x is Long || _x is Int || _x is java.math.BigInteger })")
    } else if al_truthy(&(xar_str_eq2(nm, "f64", "float"))) {
        concat("((", v, " as Any?) is Double)")
    } else if al_truthy(&(xar_str_eq2(nm, "num", "number"))) {
        concat("((", v, " as Any?).let { _x -> _x is Long || _x is Int || _x is java.math.BigInteger || _x is Double })")
    } else if ((nm == "str") || (nm == "string") || (nm == "slice")) {
        concat("((", v, " as Any?) is String)")
    } else if al_truthy(&(xar_str_eq2(nm, "bool", "boolean"))) {
        concat("((", v, " as Any?).let { _x -> _x == null || _x is Boolean })")
    } else if (nm == "map") {
        concat("((", v, " as Any?) is Map<*, *>)")
    } else if (nm == "pair") {
        concat("((", v, " as Any?) is Pair<*, *>)")
    } else if (nm == "fn") {
        concat("((", v, " as Any?) is Function<*>)")
    } else if (!pv.is_none()) {
        concat("((", v, " as Any?) is ", pv, ")")
    } else if (!nom.is_none()) {
        concat("((", v, " as Any?) is ", xar_kt_lookup_pascal(ty.to_string(), env, stbl, xar_kt_stbl_kw(stbl)), ")")
    } else {
        xar_t18_unsupported(concat("type pattern ", format_sexp(ty0)), "kotlin")
    }
}

/// Emit a Kotlin narrowing cast after a successful type guard, widening `Int` to `Long` when needed.
// local
fn xar_t18_st_kt_as(ty0: Val, v: String, env: Val, stbl: Val) -> String {
    let ty = xar_t18_st_resolve_ty(ty0, env, stbl);
    let nm = xar_t18_st_ty_name(ty);
    let pv = xar_t18_st_packed_vec_type(nm, "kotlin");
    let nom = xar_t18_st_mono_nominal_key(ty, env, stbl);
    if ((nm == "i64") || (nm == "fixnum") || (nm == "int")) {
        concat("((", v, " as Any?).let { _x -> when (_x) { is Long -> _x; is Int -> _x.toLong(); else -> _x as Long } })")
    } else if al_truthy(&(xar_str_eq2(nm, "f64", "float"))) {
        concat("((", v, " as Any?) as Double)")
    } else if ((nm == "str") || (nm == "string") || (nm == "slice")) {
        concat("((", v, " as Any?) as String)")
    } else if al_truthy(&(xar_str_eq2(nm, "bool", "boolean"))) {
        concat("((", v, " as Any?).let { _x -> (_x as? Boolean) ?: false })")
    } else if ((nm == "map") || al_truthy(&(xar_t15_record_p(ty)))) {
        concat("((", v, " as Any?) as Map<Any?, Any?>)")
    } else if ((nm == "num") || (nm == "number") || (nm == "any") || (nm == "val")) {
        concat("(", v, " as Any?)")
    } else if (nm == "nil") {
        "null"
    } else if (nm == "pair") {
        concat("((", v, " as Any?) as Pair<Any?, Any?>)")
    } else if (!pv.is_none()) {
        concat("((", v, " as Any?) as ", pv, ")")
    } else if (!nom.is_none()) {
        concat("((", v, " as Any?) as ", xar_kt_lookup_pascal(ty.to_string(), env, stbl, xar_kt_stbl_kw(stbl)), ")")
    } else {
        xar_t18_unsupported(concat("type narrow ", format_sexp(ty0)), "kotlin")
    }
}

/// Dispatch all Wave-T18 internal markers for Kotlin.
// local
fn xar_t18_st_kt_expr(expr: Val, env: Val, stbl: Val) -> String {
    let h = head(expr);
    if al_eq(h, sym("__xar_t18_failure")) {
        "error(\"Match failure\")"
    } else if al_eq(h, sym("__xar_t18_kind")) {
        xar_t18_st_kt_kind(head(tail(expr)), xar_t18_render_operand(nth(2, expr), env, stbl, "kotlin"), env, stbl)
    } else if al_eq(h, sym("__xar_t18_as")) {
        xar_t18_st_kt_as(head(tail(expr)), xar_t18_render_operand(nth(2, expr), env, stbl, "kotlin"), env, stbl)
    } else if al_eq(h, sym("__xar_t18_sym_kind")) {
        let v = xar_t18_render_operand(head(tail(expr)), env, stbl, "kotlin");
        concat("((", v, " as Any?).let { _x -> _x is String || _x == true })")
    } else if al_eq(h, sym("__xar_t18_sym_as")) {
        let v = xar_t18_render_operand(head(tail(expr)), env, stbl, "kotlin");
        concat("((", v, " as Any?).let { _x -> when (_x) { is String -> _x; true -> \"t\"; else -> _x as String } })")
    } else if al_eq(h, sym("__xar_t18_map_has")) {
        let m = xar_t18_render_operand(head(tail(expr)), env, stbl, "kotlin");
        let k = xar_t18_render_operand(nth(2, expr), env, stbl, "kotlin");
        concat("((", m, " as Any?).let { _m -> _m is Map<*, *> && _m.containsKey(", k, ") })")
    } else if al_eq(h, sym("__xar_t18_map_get")) {
        let m = xar_t18_render_operand(head(tail(expr)), env, stbl, "kotlin");
        let k = xar_t18_render_operand(nth(2, expr), env, stbl, "kotlin");
        concat("((", m, " as Any?).let { _m -> if (_m is Map<*, *>) _m[", k, "] else null })")
    } else if al_eq(h, sym("__xar_t18_map_size")) {
        let m = xar_t18_render_operand(head(tail(expr)), env, stbl, "kotlin");
        concat("((", m, " as Any?).let { _m -> if (_m is Map<*, *>) _m.size.toLong() else -1L })")
    } else {
        xar_t18_unsupported(concat("marker ", format_sexp(h)), "kotlin")
    }
}

/// True when every alternative of a flattened `(or ...)` union resolves to a structural record.
// local
fn xar_t18_st_rs_all_records_p(ms: Val, env: Val, stbl: Val) -> bool {
    if ms.is_none() {
        true
    } else if al_truthy(&(xar_t15_record_p(xar_t18_st_resolve_ty(head(ms), env, stbl)))) {
        xar_t18_st_rs_all_records_p(tail(ms), env, stbl)
    } else {
        None
    }
}

/// Infer the raw Alien type of an operand expression in Rust, looking through T18 internal wrappers.
// local
fn xar_t18_st_rs_infer_op(op_expr: Val, env: Val, stbl: Val) -> Val {
    if (pairp(op_expr) && al_eq(head(op_expr), sym("__xar_t18_nonnil"))) {
        let raw = xar_t18_st_rs_infer_op(head(tail(op_expr)), env, stbl);
        let cls = xar_t18_st_rs_classify(raw, env, stbl);
        if al_eq(al_at(cls, 0), sym("opt")) {
            al_at(cls, 1)
        } else {
            raw
        }
    } else if (pairp(op_expr) && al_eq(head(op_expr), sym("__xar_t18_as"))) {
        head(tail(op_expr))
    } else if (pairp(op_expr) &&
        (al_eq(head(op_expr), sym("__xar_t18_map_get")) ||
            al_eq(head(op_expr), sym("__xar_t18_map_get_req")))) {
        let mc0 = xar_t18_st_rs_classify(xar_t18_st_rs_infer_op(head(tail(op_expr)), env, stbl), env, stbl);
        let mc = if al_eq(al_at(mc0, 0), sym("opt")) {
            xar_t18_st_rs_classify(al_at(mc0, 1), env, stbl)
        } else {
            mc0
        };
        let vty = al_at(mc, 1);
        if (!(al_eq(al_at(mc, 0), sym("hmap")))) {
            sym("any")
        } else if (al_eq(head(op_expr), sym("__xar_t18_map_get_req")) ||
            al_truthy(&(xar_ty_opt_p(xar_canon_or_nil_ty(vty))))) {
            vty
        } else {
            vec![sym("?"), vty]
        }
    } else {
        xar_infer_arg_ty(op_expr, stbl)
    }
}

/// Classify a resolved Alien type into `(vec tag detail)` describing its concrete Rust representation.
// local
fn xar_t18_st_rs_classify(raw_ty: Val, env: Val, stbl: Val) -> Vec<Val> {
    let ty = xar_canon_or_nil_ty(xar_t18_st_resolve_ty(raw_ty, env, stbl));
    if ty.is_none() {
        vec![sym("dyn"), None]
    } else if al_truthy(&(xar_t15_record_p(ty))) {
        vec![sym("umap"), None]
    } else if symbolp(ty) {
        let nm = xar_t18_st_ty_name(ty);
        let nom = xar_t18_st_mono_nominal_key(ty, env, stbl);
        if al_truthy(&(xar_str_eq2(nm, "i64", "fixnum"))) {
            vec![sym("i64"), None]
        } else if (nm == "int") {
            vec![sym("int"), None]
        } else if al_truthy(&(xar_str_eq2(nm, "f64", "float"))) {
            vec![sym("f64"), None]
        } else if al_truthy(&(xar_str_eq2(nm, "num", "number"))) {
            vec![sym("num"), None]
        } else if al_truthy(&(xar_str_eq2(nm, "bool", "boolean"))) {
            vec![sym("bool"), None]
        } else if ((nm == "str") || (nm == "string") || (nm == "slice")) {
            vec![sym("str"), None]
        } else if al_truthy(&(xar_str_eq2(nm, "sym", "symbol"))) {
            vec![sym("sym"), None]
        } else if (nm == "map") {
            vec![sym("umap"), None]
        } else if (!((xar_t18_st_packed_vec_type(nm, "rust")).is_none())) {
            vec![sym("pvec"), nm]
        } else if (!nom.is_none()) {
            vec![sym("nom"), nom]
        } else {
            vec![sym("dyn"), None]
        }
    } else if (pairp(ty) && symbolp(head(ty))) {
        let (_b, hn) = xar_strip_bang(string_downcase(head(ty).to_string()));
        if ((hn == "?") && pairp(tail(ty))) {
            vec![sym("opt"), head(tail(ty))]
        } else if (hn == "map") {
            let vt = (if (pairp(tail(ty)) && pairp(tail(tail(ty)))) { nth(2, ty) } else { sym("any") });
            let vc = xar_t18_st_rs_classify(vt, env, stbl);
            if al_eq(al_at(vc, 0), sym("dyn")) {
                vec![sym("umap"), None]
            } else {
                vec![sym("hmap"), vt]
            }
        } else if ((hn == "or") &&
            pairp(tail(ty)) &&
            al_truthy(&(xar_t18_st_rs_all_records_p(xar_flatten_or_args(tail(ty)), env, stbl)))) {
            vec![sym("umap"), None]
        } else {
            vec![sym("dyn"), None]
        }
    } else {
        vec![sym("dyn"), None]
    }
}

/// True when `ty` names a concrete Rust-decidable kind (used to return `false` on disjoint concrete values).
// local
fn xar_t18_st_rs_known_kind_p(nm: String, ty: Val, env: Val, stbl: Val) -> bool {
    if (nm == "nil") {
        true
    } else {
        al_or(
            xar_str_eq2(nm, "i64", "fixnum"),
            || if (nm == "int") {
                true
            } else {
                al_or(
                    xar_str_eq2(nm, "f64", "float"),
                    || al_or(
                        xar_str_eq2(nm, "num", "number"),
                        || al_or(
                            xar_str_eq2(nm, "bool", "boolean"),
                            || if (nm == "str") {
                                true
                            } else {
                                if (nm == "string") {
                                    true
                                } else {
                                    if (nm == "slice") {
                                        true
                                    } else {
                                        al_or(
                                            xar_str_eq2(nm, "sym", "symbol"),
                                            || (
                                                (nm == "map") ||
                                                (
                                                    (!((xar_t18_st_packed_vec_type(nm, "rust")).is_none())) ||
                                                    (!((xar_t18_st_mono_nominal_key(ty, env, stbl)).is_none()))
                                                )
                                            )
                                        )
                                    }
                                }
                            }
                        )
                    )
                )
            }
        )
    }
}

/// Emit a Rust kind test on a known non-`Option` concrete type, failing closed on unknown kinds.
// local
fn xar_t18_st_rs_kind_concrete(cls: Vec<Val>, ty0: Val, ty: Val, nm: String, v: String, env: Val, stbl: Val) -> String {
    let tag = al_at(cls, 0);
    let det = al_at(cls, 1);
    let nname = xar_t11_num_name(stbl);
    let nom = xar_t18_st_mono_nominal_key(ty, env, stbl);
    if (!(al_truthy(&(xar_t18_st_rs_known_kind_p(nm, ty, env, stbl))))) {
        xar_t18_unsupported(concat("type pattern ", format_sexp(ty0)), "rust")
    } else if al_eq(tag, sym("i64")) {
        if al_truthy(&(xar_str_eq2(nm, "i64", "fixnum"))) {
            concat("((", v, ") >= -(1_i64 << 60) && (", v, ") < (1_i64 << 60))")
        } else if ((nm == "int") || al_truthy(&(xar_str_eq2(nm, "num", "number")))) {
            "true"
        } else {
            "false"
        }
    } else if al_eq(tag, sym("int")) {
        if al_truthy(&(xar_str_eq2(nm, "i64", "fixnum"))) {
            concat("((", v, ") >= -(1_i128 << 60) && (", v, ") < (1_i128 << 60))")
        } else if ((nm == "int") || al_truthy(&(xar_str_eq2(nm, "num", "number")))) {
            "true"
        } else {
            "false"
        }
    } else if al_eq(tag, sym("num")) {
        if al_truthy(&(xar_str_eq2(nm, "i64", "fixnum"))) {
            concat("matches!(", v, ", ", nname, "::Int(__n) if __n >= -(1_i128 << 60) && __n < (1_i128 << 60))")
        } else if (nm == "int") {
            concat("matches!(", v, ", ", nname, "::Int(_))")
        } else if al_truthy(&(xar_str_eq2(nm, "f64", "float"))) {
            concat("matches!(", v, ", ", nname, "::F64(_))")
        } else if al_truthy(&(xar_str_eq2(nm, "num", "number"))) {
            "true"
        } else {
            "false"
        }
    } else if al_eq(tag, sym("f64")) {
        if (al_truthy(&(xar_str_eq2(nm, "f64", "float"))) ||
            al_truthy(&(xar_str_eq2(nm, "num", "number")))) {
            "true"
        } else {
            "false"
        }
    } else if al_eq(tag, sym("bool")) {
        if (nm == "nil") {
            concat("(!(", v, "))")
        } else if al_truthy(&(xar_str_eq2(nm, "bool", "boolean"))) {
            "true"
        } else if al_truthy(&(xar_str_eq2(nm, "sym", "symbol"))) {
            concat("(", v, ")")
        } else {
            "false"
        }
    } else if al_eq(tag, sym("str")) {
        if ((nm == "str") || (nm == "string") || (nm == "slice")) {
            "true"
        } else {
            "false"
        }
    } else if al_eq(tag, sym("sym")) {
        if al_truthy(&(xar_str_eq2(nm, "sym", "symbol"))) {
            "true"
        } else {
            "false"
        }
    } else if (al_eq(tag, sym("hmap")) || al_eq(tag, sym("umap"))) {
        if (nm == "map") {
            "true"
        } else {
            "false"
        }
    } else if al_eq(tag, sym("pvec")) {
        if (det == nm) {
            "true"
        } else {
            "false"
        }
    } else if al_eq(tag, sym("nom")) {
        if ((!nom.is_none()) && (det == nom)) {
            "true"
        } else {
            "false"
        }
    } else {
        xar_t18_unsupported(concat("type pattern ", format_sexp(ty0)), "rust")
    }
}

/// Emit a Rust view-mode kind predicate on a universal value (matching `xa_render_py_js_ts_rust_expr` predicates).
// local
fn xar_t18_st_rs_kind_dyn(nm: String, v: String) -> String {
    if (nm == "nil") {
        concat("(", v, ").is_none()")
    } else if (nm == "map") {
        concat("mapp(", v, ")")
    } else if al_truthy(&(xar_str_eq2(nm, "i64", "fixnum"))) {
        concat("fixnump(", v, ")")
    } else if (nm == "int") {
        concat("intp(", v, ")")
    } else if al_truthy(&(xar_str_eq2(nm, "f64", "float"))) {
        concat("f64p(", v, ")")
    } else if al_truthy(&(xar_str_eq2(nm, "num", "number"))) {
        concat("numberp(", v, ")")
    } else if al_truthy(&(xar_str_eq2(nm, "bool", "boolean"))) {
        concat("boolp(", v, ")")
    } else if ((nm == "str") || (nm == "string") || (nm == "slice")) {
        concat("stringp(", v, ")")
    } else if al_truthy(&(xar_str_eq2(nm, "sym", "symbol"))) {
        concat("symbolp(", v, ")")
    } else if (nm == "vec") {
        concat("vecp(", v, ")")
    } else if (nm == "list") {
        concat("listp(", v, ")")
    } else {
        concat("al_is_", xar_sanitize_ident(nm, "rust", HashMap::new()), "(", v, ")")
    }
}

/// Emit a Rust kind test on `Option<Inner>`, preserving fix61, strict bool, and `Some(false)` nil.
// local
fn xar_t18_st_rs_kind_opt(inner_ty: Val, ty0: Val, ty: Val, nm: String, v: String, env: Val, stbl: Val) -> String {
    let ic = xar_t18_st_rs_classify(inner_ty, env, stbl);
    let itag = al_at(ic, 0);
    let idet = al_at(ic, 1);
    let nname = xar_t11_num_name(stbl);
    let nom = xar_t18_st_mono_nominal_key(ty, env, stbl);
    if al_eq(itag, sym("dyn")) {
        if (nm == "nil") {
            concat("(", v, ").is_none()")
        } else {
            concat("(", v, ").as_ref().map_or(false, |__v| ", xar_t18_st_rs_kind_dyn(nm, "__v"), ")")
        }
    } else if (!(al_truthy(&(xar_t18_st_rs_known_kind_p(nm, ty, env, stbl))))) {
        xar_t18_unsupported(concat("type pattern ", format_sexp(ty0)), "rust")
    } else if (nm == "nil") {
        if al_eq(itag, sym("bool")) {
            concat("(", v, ").map_or(true, |__b| !__b)")
        } else {
            concat("(", v, ").is_none()")
        }
    } else if al_truthy(&(xar_str_eq2(nm, "bool", "boolean"))) {
        if al_eq(itag, sym("bool")) {
            "true"
        } else {
            concat("(", v, ").is_none()")
        }
    } else if al_eq(itag, sym("i64")) {
        if al_truthy(&(xar_str_eq2(nm, "i64", "fixnum"))) {
            concat("(", v, ").map_or(false, |__n| __n >= -(1_i64 << 60) && __n < (1_i64 << 60))")
        } else if ((nm == "int") || al_truthy(&(xar_str_eq2(nm, "num", "number")))) {
            concat("(", v, ").is_some()")
        } else {
            "false"
        }
    } else if al_eq(itag, sym("int")) {
        if al_truthy(&(xar_str_eq2(nm, "i64", "fixnum"))) {
            concat("(", v, ").map_or(false, |__n| __n >= -(1_i128 << 60) && __n < (1_i128 << 60))")
        } else if ((nm == "int") || al_truthy(&(xar_str_eq2(nm, "num", "number")))) {
            concat("(", v, ").is_some()")
        } else {
            "false"
        }
    } else if al_eq(itag, sym("num")) {
        if al_truthy(&(xar_str_eq2(nm, "i64", "fixnum"))) {
            concat("(", v, ").as_ref().map_or(false, |__v| matches!(__v, ", nname, "::Int(__n) if *__n >= -(1_i128 << 60) && *__n < (1_i128 << 60)))")
        } else if (nm == "int") {
            concat("(", v, ").as_ref().map_or(false, |__v| matches!(__v, ", nname, "::Int(_)))")
        } else if al_truthy(&(xar_str_eq2(nm, "f64", "float"))) {
            concat("(", v, ").as_ref().map_or(false, |__v| matches!(__v, ", nname, "::F64(_)))")
        } else if al_truthy(&(xar_str_eq2(nm, "num", "number"))) {
            concat("(", v, ").is_some()")
        } else {
            "false"
        }
    } else if al_eq(itag, sym("bool")) {
        if al_truthy(&(xar_str_eq2(nm, "sym", "symbol"))) {
            concat("(", v, ").unwrap_or(false)")
        } else {
            "false"
        }
    } else if al_eq(itag, sym("f64")) {
        if (al_truthy(&(xar_str_eq2(nm, "f64", "float"))) ||
            al_truthy(&(xar_str_eq2(nm, "num", "number")))) {
            concat("(", v, ").is_some()")
        } else {
            "false"
        }
    } else if al_eq(itag, sym("str")) {
        if ((nm == "str") || (nm == "string") || (nm == "slice")) {
            concat("(", v, ").is_some()")
        } else {
            "false"
        }
    } else if al_eq(itag, sym("sym")) {
        if al_truthy(&(xar_str_eq2(nm, "sym", "symbol"))) {
            concat("(", v, ").is_some()")
        } else {
            "false"
        }
    } else if (al_eq(itag, sym("hmap")) || al_eq(itag, sym("umap"))) {
        if (nm == "map") {
            concat("(", v, ").is_some()")
        } else {
            "false"
        }
    } else if al_eq(itag, sym("pvec")) {
        if (idet == nm) {
            concat("(", v, ").is_some()")
        } else {
            "false"
        }
    } else if al_eq(itag, sym("nom")) {
        if ((!nom.is_none()) && (idet == nom)) {
            concat("(", v, ").is_some()")
        } else {
            "false"
        }
    } else {
        xar_t18_unsupported(concat("type pattern ", format_sexp(ty0)), "rust")
    }
}

/// Emit a Rust narrowing expression for `Option<Inner>` without moving out of a reused scrutinee.
// local
fn xar_t18_st_rs_as_opt(inner_ty: Val, ty0: Val, ty: Val, nm: String, v: String, env: Val, stbl: Val) -> String {
    let ic = xar_t18_st_rs_classify(inner_ty, env, stbl);
    let itag = al_at(ic, 0);
    let idet = al_at(ic, 1);
    let nname = xar_t11_num_name(stbl);
    let nom = xar_t18_st_mono_nominal_key(ty, env, stbl);
    if (al_eq(itag, sym("i64")) && al_truthy(&(xar_str_eq2(nm, "i64", "fixnum")))) {
        concat("((", v, ").as_ref().unwrap().clone())")
    } else if (al_eq(itag, sym("i64")) && (nm == "int")) {
        concat("(*((", v, ").as_ref().unwrap()) as i128)")
    } else if (al_eq(itag, sym("int")) && al_truthy(&(xar_str_eq2(nm, "i64", "fixnum")))) {
        concat("(*((", v, ").as_ref().unwrap()) as i64)")
    } else if (al_eq(itag, sym("int")) && (nm == "int")) {
        concat("((", v, ").as_ref().unwrap().clone())")
    } else if (al_eq(itag, sym("num")) && al_truthy(&(xar_str_eq2(nm, "i64", "fixnum")))) {
        concat("(match (", v, ").as_ref().unwrap() { ", nname, "::Int(__n) => *__n as i64, _ => panic!(\"Match narrow failed\") })")
    } else if (al_eq(itag, sym("num")) && (nm == "int")) {
        concat("(match (", v, ").as_ref().unwrap() { ", nname, "::Int(__n) => *__n, _ => panic!(\"Match narrow failed\") })")
    } else if (al_eq(itag, sym("num")) && al_truthy(&(xar_str_eq2(nm, "f64", "float")))) {
        concat("(match (", v, ").as_ref().unwrap() { ", nname, "::F64(__f) => *__f, _ => panic!(\"Match narrow failed\") })")
    } else if (al_eq(itag, sym("bool")) && al_truthy(&(xar_str_eq2(nm, "bool", "boolean")))) {
        concat("((", v, ").unwrap_or(false))")
    } else if ((al_eq(itag, sym("f64")) && al_truthy(&(xar_str_eq2(nm, "f64", "float")))) ||
        (al_eq(itag, sym("str")) && ((nm == "str") || (nm == "string") || (nm == "slice"))) ||
        (al_eq(itag, sym("sym")) && al_truthy(&(xar_str_eq2(nm, "sym", "symbol")))) ||
        ((al_eq(itag, sym("hmap")) || al_eq(itag, sym("umap"))) &&
            ((nm == "map") || al_truthy(&(xar_t15_record_p(ty))))) ||
        (al_eq(itag, sym("pvec")) && (idet == nm)) ||
        (al_eq(itag, sym("nom")) && (!nom.is_none()) && (idet == nom))) {
        concat("((", v, ").as_ref().unwrap().clone())")
    } else {
        xar_t18_unsupported(concat("type narrow ", format_sexp(ty0), " on optional"), "rust")
    }
}

/// Emit a Rust narrowing expression on a statically known concrete value, failing closed on `Val`.
// local
fn xar_t18_st_rs_as(ty0: Val, op_expr: Val, v: String, env: Val, stbl: Val) -> String {
    let ty = xar_t18_st_resolve_ty(ty0, env, stbl);
    let nm = xar_t18_st_ty_name(ty);
    let cls = xar_t18_st_rs_classify(xar_t18_st_rs_infer_op(op_expr, env, stbl), env, stbl);
    let tag = al_at(cls, 0);
    let det = al_at(cls, 1);
    let nname = xar_t11_num_name(stbl);
    let nom = xar_t18_st_mono_nominal_key(ty, env, stbl);
    if al_eq(tag, sym("opt")) {
        xar_t18_st_rs_as_opt(det, ty0, ty, nm, v, env, stbl)
    } else if al_eq(tag, sym("dyn")) {
        concat("((", v, ").clone())")
    } else if (al_eq(tag, sym("i64")) && al_truthy(&(xar_str_eq2(nm, "i64", "fixnum")))) {
        v
    } else if (al_eq(tag, sym("i64")) && (nm == "int")) {
        concat("((", v, ") as i128)")
    } else if (al_eq(tag, sym("int")) && al_truthy(&(xar_str_eq2(nm, "i64", "fixnum")))) {
        concat("((", v, ") as i64)")
    } else if (al_eq(tag, sym("int")) && (nm == "int")) {
        v
    } else if (al_eq(tag, sym("num")) && al_truthy(&(xar_str_eq2(nm, "i64", "fixnum")))) {
        concat("(match (", v, ") { ", nname, "::Int(__n) => __n as i64, _ => panic!(\"Match narrow failed\") })")
    } else if (al_eq(tag, sym("num")) && (nm == "int")) {
        concat("(match (", v, ") { ", nname, "::Int(__n) => __n, _ => panic!(\"Match narrow failed\") })")
    } else if (al_eq(tag, sym("num")) && al_truthy(&(xar_str_eq2(nm, "f64", "float")))) {
        concat("(match (", v, ") { ", nname, "::F64(__f) => __f, _ => panic!(\"Match narrow failed\") })")
    } else if (al_eq(tag, sym("num")) && al_truthy(&(xar_str_eq2(nm, "num", "number")))) {
        v
    } else if ((al_eq(tag, sym("f64")) && al_truthy(&(xar_str_eq2(nm, "f64", "float")))) ||
        (al_eq(tag, sym("bool")) && al_truthy(&(xar_str_eq2(nm, "bool", "boolean"))))) {
        v
    } else if ((al_eq(tag, sym("str")) && ((nm == "str") || (nm == "string") || (nm == "slice"))) ||
        (al_eq(tag, sym("sym")) && al_truthy(&(xar_str_eq2(nm, "sym", "symbol")))) ||
        ((al_eq(tag, sym("hmap")) || al_eq(tag, sym("umap"))) &&
            ((nm == "map") || al_truthy(&(xar_t15_record_p(ty))))) ||
        (al_eq(tag, sym("pvec")) && (det == nm)) ||
        (al_eq(tag, sym("nom")) && (!nom.is_none()) && (det == nom))) {
        concat("((", v, ").clone())")
    } else {
        xar_t18_unsupported(concat("type narrow ", format_sexp(ty0)), "rust")
    }
}

/// Dispatch all Wave-T18 internal markers for Rust, failing closed on ambient `Val`/`AlienVal`.
// local
fn xar_t18_st_rs_expr(expr: Val, env: Val, stbl: Val) -> String {
    let h = head(expr);
    if al_eq(h, sym("__xar_t18_failure")) {
        "panic!(\"Match failure\")"
    } else if al_eq(h, sym("__xar_t18_kind")) {
        let ty0 = head(tail(expr));
        let ty = xar_t18_st_resolve_ty(ty0, env, stbl);
        let nm = xar_t18_st_ty_name(ty);
        let op = nth(2, expr);
        let v = xar_t18_render_operand(op, env, stbl, "rust");
        let cls = xar_t18_st_rs_classify(xar_t18_st_rs_infer_op(op, env, stbl), env, stbl);
        if al_eq(al_at(cls, 0), sym("opt")) {
            xar_t18_st_rs_kind_opt(al_at(cls, 1), ty0, ty, nm, v, env, stbl)
        } else if al_eq(al_at(cls, 0), sym("dyn")) {
            xar_t18_st_rs_kind_dyn(nm, v)
        } else {
            xar_t18_st_rs_kind_concrete(cls, ty0, ty, nm, v, env, stbl)
        }
    } else if al_eq(h, sym("__xar_t18_as")) {
        xar_t18_st_rs_as(head(tail(expr)), nth(2, expr), xar_t18_render_operand(nth(2, expr), env, stbl, "rust"), env, stbl)
    } else if (al_eq(h, sym("__xar_t18_map_has")) ||
        al_eq(h, sym("__xar_t18_map_get")) ||
        al_eq(h, sym("__xar_t18_map_get_req")) ||
        al_eq(h, sym("__xar_t18_map_size"))) {
        let m_op = head(tail(expr));
        let ms = xar_t18_render_operand(m_op, env, stbl, "rust");
        let mc = xar_t18_st_rs_classify(xar_t18_st_rs_infer_op(m_op, env, stbl), env, stbl);
        let tag = al_at(mc, 0);
        let inner = (if al_eq(tag, sym("opt")) { xar_t18_st_rs_classify(al_at(mc, 1), env, stbl) } else { mc });
        let opt_hmap = (
            al_eq(tag, sym("opt")) &&
            (
                al_eq(al_at(inner, 0), sym("hmap")) ||
                (al_eq(al_at(inner, 0), sym("umap")) || al_eq(al_at(inner, 0), sym("dyn")))
            )
        );
        let val_opt = if al_eq(al_at(inner, 0), sym("hmap")) {
            xar_ty_opt_p(xar_canon_or_nil_ty(al_at(inner, 1)))
        } else {
            None
        };
        if (!(al_eq(tag, sym("hmap")) ||
            al_eq(tag, sym("umap")) ||
            al_eq(tag, sym("dyn")) ||
            al_truthy(&(opt_hmap)))) {
            xar_t18_unsupported("record pattern on universal map", "rust")
        } else if al_eq(h, sym("__xar_t18_map_size")) {
            if al_truthy(&(opt_hmap)) {
                concat("(", ms, ").as_ref().map_or(-1_i64, |__m| __m.len() as i64)")
            } else {
                concat("(((", ms, ").len()) as i64)")
            }
        } else {
            let ks = xar_t18_render_operand(nth(2, expr), env, stbl, "rust");
            if al_eq(h, sym("__xar_t18_map_has")) {
                if al_truthy(&(opt_hmap)) {
                    concat("(", ms, ").as_ref().map_or(false, |__m| __m.contains_key(&(", ks, ")))")
                } else {
                    concat("((", ms, ").contains_key(&(", ks, ")))")
                }
            } else {
                let lookup = if al_truthy(&(opt_hmap)) {
                    concat("(", ms, ").as_ref().and_then(|__m| __m.get(&(", ks, ")).cloned())")
                } else {
                    concat("((", ms, ").get(&(", ks, ")).cloned())")
                };
                if al_eq(h, sym("__xar_t18_map_get_req")) {
                    concat(lookup, ".expect(\"record key present\")")
                } else if al_truthy(&(val_opt)) {
                    concat(lookup, ".flatten()")
                } else {
                    lookup
                }
            }
        }
    } else {
        xar_t18_unsupported(concat("marker ", format_sexp(h)), "rust")
    }
}

/// Render a Wave-T18 internal marker expression for Rust, Go, C++20, Swift, or Kotlin.
pub fn xar_t18_static_expr(expr: Val, env: Val, stbl: Val, lang: String) -> String {
    if (lang == "go") {
        xar_t18_st_go_expr(expr, env, stbl)
    } else if (lang == "cpp") {
        xar_t18_st_cpp_expr(expr, env, stbl)
    } else if (lang == "swift") {
        xar_t18_st_sw_expr(expr, env, stbl)
    } else if (lang == "kotlin") {
        xar_t18_st_kt_expr(expr, env, stbl)
    } else if (lang == "rust") {
        xar_t18_st_rs_expr(expr, env, stbl)
    } else {
        xar_t18_unsupported(concat("marker ", format_sexp(head(expr))), lang)
    }
}

