// [Alien pure view (rust) | 347 fns, 0 structs | 0 effectful]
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
fn al_mod(a: i64, b: i64) -> i64 { let m = a % b; if m != 0 && ((m < 0) != (b < 0)) { m + b } else { m } } // floored
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// xa_render_t15.aln: surface grammar, structural record types and static witness selection.
/// Identify a reserved keyword without confusing it with a type or declaration name.
// local
fn xar_t15_keyword_p(x: Val) -> bool {
    if symbolp(x) {
        (if (!x.is_none()) { string_eq_at(x.to_string(), 0, ":") } else { None })
    } else {
        None
    }
}

/// Recognize all four definition spellings, including private impl methods.
// local
fn xar_t15_def_head_p(x: Val) -> bool {
    if symbolp(x) {
        {
            let s = xar_key_base(string_downcase(x.to_string()));
            al_or(xar_str_eq2(s, "def", "def-"), || xar_str_eq2(s, "defun", "defun-local"))
        }
    } else {
        None
    }
}

/// Normalize bare impl parameters to one-element shorthand groups for unary-era render helpers.
pub fn xar_t15_impl_params(f: Val) -> Val {
    if al_truthy(&(xar_t15_param_impl_p(f))) {
        xar_map_list(
            head(tail(f)),
            (|p| {
                if pairp(p) {
                    p
                } else {
                    vec![p]
                }
            })
        )
    } else {
        None
    }
}

/// Distinguish parameterized headers from ordinary definition and associated-type entries.
pub fn xar_t15_param_impl_p(f: Val) -> bool {
    let h = nth(2, f);
    if pairp(h) {
        if al_truthy(&(xar_proper_list_p(h))) {
            (
                symbolp(head(h)) &&
                (
                    (!head(h).is_none()) &&
                    ((!al_truthy(&(xar_t15_keyword_p(head(h))))) && (!al_truthy(&(xar_t15_def_head_p(head(h))))))
                )
            )
        } else {
            None
        }
    } else {
        None
    }
}

/// Stop header parameters at the first keyword, returning the separate constraint tail.
// local
fn xar_t15_split_where(xs: Val, acc: Val) -> Val {
    if (!pairp(xs)) {
        (reverse(acc), None)
    } else if al_eq(head(xs), sym(":where")) {
        (reverse(acc), tail(xs))
    } else {
        xar_t15_split_where(tail(xs), cons(head(xs), acc))
    }
}

/// Return just the old-style type parameter declarations in a function header.
pub fn xar_t15_header_params(hdr: Val) -> Val {
    if pairp(hdr) {
        let (ps, _cs) = xar_t15_split_where(tail(hdr), None);
        ps
    } else {
        None
    }
}

/// Return explicit constraints without treating their heads as type parameters.
pub fn xar_t15_where(hdr: Val) -> Val {
    if pairp(hdr) {
        let (_ps, cs) = xar_t15_split_where(tail(hdr), None);
        cs
    } else {
        None
    }
}

/// Check the whole header, including the optional, nonempty constraint tail.
pub fn xar_t15_fn_hdr_tail_p(xs: Val) -> bool {
    if (!pairp(xs)) {
        xs.is_none()
    } else if al_eq(head(xs), sym(":where")) {
        if pairp(tail(xs)) {
            xar_all_p(
                tail(xs),
                (|c| {
                    if pairp(c) {
                        (if al_truthy(&(xar_proper_list_p(c))) { (symbolp(head(c)) && pairp(tail(c))) } else { None })
                    } else {
                        None
                    }
                })
            )
        } else {
            None
        }
    } else if al_truthy(&(xar_t15_keyword_p(head(xs)))) {
        None
    } else if (symbolp(head(xs)) || al_truthy(&(xar_tparam_constrained_p(head(xs))))) {
        xar_t15_fn_hdr_tail_p(tail(xs))
    } else {
        None
    }
}

/// Keep native AST symbols in the declaration order used by the witness tuple.
pub fn xar_t15_trait_params(f: Val) -> Val {
    if pairp(head(tail(f))) {
        tail(head(tail(f)))
    } else {
        None
    }
}

/// Keep all target positions; the legacy unary accessor exposes only the first.
pub fn xar_t15_impl_types(f: Val) -> Val {
    tail((if al_truthy(&(xar_t15_param_impl_p(f))) { nth(2, f) } else { head(tail(f)) }))
}

/// Find the trait name without throwing away the original casing.
pub fn xar_t15_impl_trait(f: Val) -> Val {
    head((if al_truthy(&(xar_t15_param_impl_p(f))) { nth(2, f) } else { head(tail(f)) }))
}

/// Recognize associated declarations and bindings independently of method headers.
pub fn xar_t15_assoc_p(x: Val) -> bool {
    (pairp(x) && (al_eq(head(x), sym(":type")) && (pairp(tail(x)) && symbolp(head(tail(x))))))
}

/// Extract associated entries in source order, preserving declaration bounds or impl types.
pub fn xar_t15_assocs(f: Val) -> Val {
    xar_filter(
        if (al_eq(head(f), sym("impl")) && al_truthy(&(xar_t15_param_impl_p(f)))) {
            tail(tail(tail(f)))
        } else {
            tail(tail(f))
        },
        xar_t15_assoc_p
    )
}

/// Select the T15 path while keeping unary traits without associated types on the old path.
pub fn xar_t15_trait_p(f: Val) -> bool {
    if al_truthy(&(xar_trait_form_p(f))) {
        (pairp(tail(xar_t15_trait_params(f))) || pairp(xar_t15_assocs(f)))
    } else {
        None
    }
}

/// Identify impls which must never use the unary dispatcher or unary mangling.
pub fn xar_t15_impl_p(f: Val, env: Val, stbl: Val) -> bool {
    if pairp(tail(xar_t15_impl_types(f))) {
        true
    } else {
        if pairp(xar_t15_assocs(f)) {
            true
        } else {
            if al_truthy(&(stbl)) {
                xar_t15_trait_p(xar_trait_form_of(xar_resolve_trait_key_env(xar_t15_impl_trait(f).to_string(), env, stbl), stbl))
            } else {
                None
            }
        }
    }
}

/// Label a constructor pattern by its head, not its local type variable names.
// local
fn xar_t15_pattern_label(ty: Val) -> String {
    xar_label_ident(string_downcase((if pairp(ty) { head(ty) } else { ty }).to_string()))
}

/// Build a stable witness stem from every impl target position.
pub fn xar_t15_witness_raw(trait_: Val, patterns: Val) -> String {
    concat(xar_label_ident(trait_.to_string()), "_", string_join(xar_map_list(patterns, xar_t15_pattern_label), "_"))
}

/// Identify record type syntax before generic application handling or uniqueness erasure.
pub fn xar_t15_record_p(ty: Val) -> bool {
    (
        pairp(ty) &&
        (
            al_eq(head(ty), sym("record")) ||
            (al_eq(head(ty), sym("!record")) || al_eq(head(ty), sym("&record")))
        )
    )
}

/// Distinguish an optional field from a required field whose value can be nil.
pub fn xar_t15_record_optional_p(f: Val) -> bool {
    al_eq(head(tail(f)), sym(":opt"))
}

/// Return the field's value type without interpreting an optional marker as a type.
pub fn xar_t15_record_field_type(f: Val) -> Val {
    if al_truthy(&(xar_t15_record_optional_p(f))) {
        nth(2, f)
    } else {
        head(tail(f))
    }
}

/// Compare keyword labels bytewise for a stable field order independent of input order.
// local
fn xar_t15_key_less_p(a: String, b: String, i: i64) -> bool {
    if (i >= a.len()) {
        (i < b.len())
    } else if (i >= b.len()) {
        None
    } else if (al_at(a, i) < al_at(b, i)) {
        true
    } else if (al_at(a, i) > al_at(b, i)) {
        None
    } else {
        xar_t15_key_less_p(a, b, al_wrap((i + 1)))
    }
}

/// Insert one field into canonical order, rejecting repeated runtime key labels.
// local
fn xar_t15_record_insert(f: Val, fields: Val, acc: Val) -> Val {
    if (!pairp(fields)) {
        xar_rev_append(acc, vec![f])
    } else {
        let a = string_downcase(head(f).to_string());
        let b = string_downcase(caar(fields).to_string());
        if (a == b) {
            panic!("{}", concat("render: duplicate record key ", a));
        } else if al_truthy(&(xar_t15_key_less_p(a, b, 0))) {
            xar_rev_append(acc, cons(f, fields))
        } else {
            xar_t15_record_insert(f, tail(fields), cons(head(fields), acc))
        }
    }
}

/// Validate field shapes and split the optional row tail away from canonical field data.
// local
fn xar_t15_record_parts(xs: Val, fields: Val, unique: Val) -> Val {
    if xs.is_none() {
        vec![fields, None, None, unique]
    } else if (!pairp(xs)) {
        panic!("{}", "render: improper record type");
    } else if al_eq(head(xs), sym("&open")) {
        if (tail(xs).is_none() || (pairp(tail(xs)) && symbolp(head(tail(xs))) && tail(tail(xs)).is_none())) {
            vec![fields, true, head(tail(xs)), unique]
        } else {
            panic!("{}", "render: &open must be the last record item, optionally followed by a row variable");
        }
    } else {
        let f = head(xs);
        let n = xar_proper_list_len(f);
        if (pairp(f) &&
            al_truthy(&(xar_t15_keyword_p(head(f)))) &&
            (head(f).to_string().len() > 1) &&
            al_truthy(&((if al_truthy(&(xar_t15_record_optional_p(f))) { (n == 3) } else { (n == 2) })))) {
            xar_t15_record_parts(tail(xs), xar_t15_record_insert(f, fields, None), unique)
        } else {
            panic!("{}", concat("render: malformed record field ", format_sexp(f)));
        }
    }
}

/// Resolve record aliases and return (sorted-fields open-p row-symbol unique-p).
pub fn xar_t15_record_info(ty: Val, env: Val, stbl: Val) -> Val {
    let rt = (if (al_truthy(&(stbl)) && symbolp(ty)) { xar_expand_ty_alias(ty, env, stbl, 8) } else { ty });
    if al_truthy(&(xar_t15_record_p(rt))) {
        xar_t15_record_parts(tail(rt), None, al_eq(head(rt), sym("!record")))
    } else {
        None
    }
}

/// Find a canonical field by its literal keyword label, or nil for a missing field.
pub fn xar_t15_record_field(info: Val, key: Val) -> Val {
    xar_t15_record_field_loop(head(info), string_downcase(key.to_string()))
}

/// Walk the canonical shape without sending labels through identifier sanitization.
// local
fn xar_t15_record_field_loop(fs: Val, key: String) -> Val {
    if (!pairp(fs)) {
        None
    } else if (string_downcase(caar(fs).to_string()) == key) {
        head(fs)
    } else {
        xar_t15_record_field_loop(tail(fs), key)
    }
}

/// Render a field value with the same type printer used for normal parameters on its target.
pub fn xar_t15_type_in(ty: Val, lang: String, kw: Val, env: Val, stbl: Val, tpset: Val) -> String {
    if (lang == "go") {
        xar_go_render_type_tp(ty, kw, env, stbl, tpset)
    } else if (lang == "cpp") {
        xar_cpp_render_type_tp(ty, kw, env, stbl, tpset)
    } else if (lang == "erl") {
        xar_erl_render_type(ty, env, stbl, tpset)
    } else if (lang == "swift") {
        xar_sw_render_type_tp(ty, kw, env, stbl, tpset)
    } else if (lang == "kotlin") {
        xar_kt_render_type_tp(ty, kw, env, stbl, tpset)
    } else {
        xar_render_type_in(ty, lang, kw, env, stbl)
    }
}

/// Keep embedded comment terminators, newlines and nested comments out of type comments.
// local
fn xar_t15_comment_safe(s: String) -> String {
    xar_cpp_sanitize_comment(xar_strip_blk_cmts(s), true)
}

/// Format one field with target-specific required/optional notation.
// local
fn xar_t15_record_field_text(f: Val, lang: String, kw: Val, env: Val, stbl: Val, tpset: Val) -> String {
    let key = head(f).to_string();
    let ty = xar_t15_record_field_type(f);
    let opt = xar_t15_record_optional_p(f);
    let rt = xar_t15_type_in(ty, lang, kw, env, stbl, tpset);
    if (lang == "ts") {
        concat(xar_escape_str(key), (if al_truthy(&(opt)) { "?: " } else { ": " }), rt, (if (al_truthy(&(opt)) && (!al_truthy(&(xar_ty_opt_p(ty))))) { " | null" } else { "" }))
    } else if (lang == "py") {
        if al_truthy(&(opt)) {
            concat(xar_escape_str(key), "?: ", rt)
        } else {
            concat(key, " ", format_sexp(ty))
        }
    } else if (lang == "erl") {
        concat(xar_erl_escape_atom_q(key), (if al_truthy(&(opt)) { " => " } else { " := " }), rt)
    } else {
        concat(xar_t15_comment_safe(key), (if al_truthy(&(opt)) { "?: " } else { (if (lang == "go") { " " } else { ": " }) }), xar_t15_comment_safe(rt))
    }
}

/// Project structural information while retaining the target's native heterogeneous map ABI.
pub fn xar_t15_render_record(ty: Val, lang: String, kw: Val, env: Val, stbl: Val, tpset: Val) -> String {
    let info = xar_t15_record_info(ty, env, stbl);
    let open = head(tail(info));
    let uq = nth(3, info);
    if (lang == "js") {
        "Map<symbol, *>"
    } else if (lang == "compact") {
        format_sexp(ty)
    } else if ((lang == "ts") && al_truthy(&(open))) {
        concat((if al_truthy(&(uq)) { "/** @unique */ " } else { "" }), "ReadonlyMap<unknown, unknown>")
    } else {
        let base = (if (lang == "go") { "map[any]any" } else { (if (lang == "rust") { "HashMap<Val, Val>" } else { (if (lang == "cpp") { "AlMap" } else { (if (lang == "swift") { "[AnyHashable: Any]" } else { "Map<Any, Any?>" }) }) }) });
        let fs = xar_map_list(
            head(info),
            (|f| {
                xar_t15_record_field_text(f, lang, kw, env, stbl, tpset)
            })
        );
        let s = string_join(fs, (if al_truthy(&(xar_str_eq2(lang, "ts", "go"))) { "; " } else { ", " }));
        if (lang == "ts") {
            concat((if al_truthy(&(uq)) { "/** @unique */ " } else { "" }), "AlRecord<{ ", s, " }>")
        } else if (lang == "erl") {
            concat("#{", s, if al_truthy(&(open)) {
                (if al_truthy(&(fs)) { ", _ => term()" } else { "_ => term()" })
            } else {
                ""
            }, "}")
        } else if (lang == "py") {
            concat("Annotated[dict[", (if al_truthy(&(open)) { "Any" } else { "_AlSym" }), ", Any], ", xar_escape_str(concat("record ", s, (if al_truthy(&(open)) { " open" } else { "" }), (if al_truthy(&(uq)) { " @unique" } else { "" }))), "]")
        } else {
            concat(base, " /* record {", s, "}", (if al_truthy(&(open)) { " open" } else { "" }), (if (al_truthy(&(uq)) && (lang == "swift")) { " inout" } else { "" }), " */")
        }
    }
}

/// Collect row variables only from record row positions, never field labels or field types.
// local
fn xar_t15_row_vars(todo: Val, acc: Val) -> Val {
    if (!pairp(todo)) {
        acc
    } else {
        let x = head(todo);
        let rest = tail(todo);
        if al_truthy(&(xar_t15_record_p(x))) {
            let info = xar_t15_record_parts(tail(x), None, al_eq(head(x), sym("!record")));
            xar_t15_row_vars(xar_rev_append(xar_map_list(head(info), xar_t15_record_field_type), rest), (if al_truthy(&(nth(2, info))) { map_put(acc, (nth(2, info)).to_string(), true) } else { acc }))
        } else if pairp(x) {
            xar_t15_row_vars(xar_push_list_rev(x, rest), acc)
        } else {
            xar_t15_row_vars(rest, acc)
        }
    }
}

/// Detect a row variable used in a value type before erasing its target-side generic.
// local
fn xar_t15_row_value_use(xs: Val, rows: Val) -> Val {
    if (!pairp(xs)) {
        None
    } else {
        let x = head(xs);
        let rest = tail(xs);
        if al_truthy(&(xar_t15_record_p(x))) {
            let fs = head(xar_t15_record_info(x, None, None));
            xar_t15_row_value_use(xar_rev_append(xar_map_list(fs, xar_t15_record_field_type), rest), rows)
        } else if pairp(x) {
            xar_t15_row_value_use(xar_push_list_rev(x, rest), rows)
        } else if (symbolp(x) && rows.contains_key(string_downcase(x.to_string()))) {
            x
        } else {
            xar_t15_row_value_use(rest, rows)
        }
    }
}

/// Remove runtime-erased row variables without reordering type variables or constraints.
// local
fn xar_t15_erase_row_header(hdr: Val, typed_forms: Val) -> Val {
    if (!pairp(hdr)) {
        hdr
    } else {
        let rows = xar_t15_row_vars(typed_forms, HashMap::new());
        let ps = xar_filter(
            xar_t15_header_params(hdr),
            (|x| {
                (!rows.contains_key(xar_tparam_elt_name(x)))
            })
        );
        let cs = xar_t15_where(hdr);
        let bad = (if pairp(map_keys(rows)) { xar_t15_row_value_use(typed_forms, rows) } else { None });
        if al_truthy(&(bad)) {
            panic!("{}", concat("render: row variable ", bad.to_string(), " also occurs as a value type"));
        } else if al_truthy(&(cs)) {
            cons(head(hdr), xar_append_fast(ps, cons(sym(":where"), cs)))
        } else if al_truthy(&(ps)) {
            cons(head(hdr), ps)
        } else {
            head(hdr)
        }
    }
}

/// Extract a shallow application head for the inference and registry passes.
// local
fn xar_t15_head(x: Val) -> String {
    if (pairp(x) && symbolp(head(x))) {
        string_downcase(head(x).to_string())
    } else {
        ""
    }
}

/// Attach the lexical module to a local declaration key without double-qualifying imports.
// local
fn xar_t15_key(scope: String, x: Val) -> String {
    let raw = string_downcase(x.to_string());
    if ((scope == "") || al_truthy(&(xar_key_mod(raw)))) {
        raw
    } else {
        concat(scope, "/", raw)
    }
}

/// Resolve the canonical declaration key through a scope's import aliases and unqualified imports.
// local
fn xar_t15_import_key(rg: Val, ns: String, x: Val, scope: String, ctx: Val) -> String {
    let raw = string_downcase(x.to_string());
    let home = xar_key_mod(raw);
    let local = xar_t15_key(scope, x);
    let member = xar_key_base(raw);
    if al_truthy(&(home)) {
        concat(al_map_get_or(ctx, concat("__al_", home), home), "/", member)
    } else if rg.contains_key(concat(ns, local)) {
        local
    } else {
        let from = ctx.get(concat("__uq_", raw));
        if (al_truthy(&(from)) && rg.contains_key(concat(ns, from, "/", raw))) {
            concat(from, "/", raw)
        } else {
            raw
        }
    }
}

/// Look up a declaration in the current scope through one common import-resolution rule.
// local
fn xar_t15_find(rg: Val, ns: String, x: Val, scope: String, ctx: Val) -> Val {
    rg.get(concat(ns, xar_t15_import_key(rg, ns, x, scope, ctx)))
}

/// Read annotated parameter types without dropping untyped entries and their argument positions.
// local
fn xar_t15_formal_types(ps: Val) -> Val {
    xar_map_list(
        xar_strip_rest_marker(ps, None),
        (|p| {
            let (_nm, _ht, ty) = xar_split_typed_item(p);
            ty
        })
    )
}

/// Read return annotations even on bodyless method forms.
// local
fn xar_t15_return(xs: Val) -> Val {
    if (pairp(xs) && al_eq(head(xs), sym("->")) && pairp(tail(xs))) {
        head(tail(xs))
    } else {
        None
    }
}

/// Find a declaration header by method's unqualified source name.
// local
fn xar_t15_method_decl(ds: Val, method: String) -> Val {
    if (!pairp(ds)) {
        None
    } else if (xar_t15_bind_key(caar(ds)) == method) {
        head(ds)
    } else {
        xar_t15_method_decl(tail(ds), method)
    }
}

/// Instantiate call parameter types for target-specific argument adaptation (pairs, optionals, records).
pub fn xar_t15_call_formal_types(info: Val, method: Val, env: Val, stbl: Val) -> Val {
    let key = xar_resolve_trait_key_env(head(info).to_string(), env, stbl);
    let tf = xar_trait_form_of(key, stbl);
    let d = xar_t15_method_decl(xar_trait_methods(tf), xar_key_base(xar_t15_bind_key(method)));
    let vars = xar_t15_zip_bindings(xar_t15_trait_params(tf), nth(2, info), HashMap::new());
    if al_truthy(&(d)) {
        xar_map_list(
            xar_t15_formal_types(head(tail(d))),
            (|ty| {
                xar_t15_subst(ty, vars)
            })
        )
    } else {
        None
    }
}

/// Find a declaration's trait methods and the owner of each associated type for late resolution.
// local
fn xar_t15_index_trait(f: Val, scope: String, rg: Val) -> Val {
    let (raw, _tp) = xar_trait_hdr(f);
    let key = xar_t15_key(scope, raw);
    let __th_1 = f;
    let __th_2 = map_put(rg, concat("trait/", key), __th_1);
    let __th_3 = xar_t15_index_methods(xar_trait_methods(f), key, scope, __th_2);
    xar_t15_index_assocs(xar_t15_assocs(f), key, scope, __th_3)
}

/// Key trait methods separately from ordinary call sites.
// local
fn xar_t15_index_methods(ds: Val, key: String, scope: String, rg: Val) -> Val {
    if (!pairp(ds)) {
        rg
    } else {
        let d = head(ds);
        xar_t15_index_methods(tail(ds), key, scope, map_put(rg, concat("method/", xar_t15_key(scope, head(d))), vec![key, d]))
    }
}

/// Key associated types in the same lexical scope as their declaring trait.
// local
fn xar_t15_index_assocs(ds: Val, key: String, scope: String, rg: Val) -> Val {
    if (!pairp(ds)) {
        rg
    } else {
        xar_t15_index_assocs(tail(ds), key, scope, map_put(rg, concat("assoc/", xar_t15_key(scope, head(tail(head(ds))))), key))
    }
}

/// Index constructor parameter types so nested calls can use the enclosing field's expected type.
// local
fn xar_t15_index_ctor(hdr: Val, fs: Val, scope: String, rg: Val) -> Val {
    let nm = (if pairp(hdr) { head(hdr) } else { hdr });
    let sig = vec![hdr, xar_t15_formal_types(fs), hdr];
    let key = xar_t15_key(scope, nm);
    let mk = xar_t15_key(scope, concat("make-", nm.to_string()));
    map_put(map_put(rg, concat("sig/", key), sig), concat("sig/", mk), sig)
}

/// Record each ADT constructor with the owner type's annotated result.
// local
fn xar_t15_index_variants(xs: Val, hdr: Val, scope: String, rg: Val) -> Val {
    if (!pairp(xs)) {
        rg
    } else {
        let v = head(xs);
        let nm = (if pairp(v) { head(v) } else { v });
        let sig = vec![hdr, (if pairp(v) { xar_t15_formal_types(tail(v)) } else { None }), hdr];
        xar_t15_index_variants(tail(xs), hdr, scope, map_put(rg, concat("sig/", xar_t15_key(scope, nm)), sig))
    }
}

/// Index one scope before rewriting expressions, so forward references resolve identically.
// local
fn xar_t15_index(forms: Val, scope: String, rg: Val) -> Val {
    if (!pairp(forms)) {
        rg
    } else {
        let f = head(forms);
        let h = xar_t15_head(f);
        let rg1 = (if ((h == "module") && symbolp(head(tail(f)))) { xar_t15_index(tail(tail(f)), xar_t15_key(scope, head(tail(f))), rg) } else { (if al_truthy(&(xar_trait_form_p(f))) { xar_t15_index_trait(f, scope, rg) } else { (if al_truthy(&(xar_impl_form_p(f))) { rg } else { (if (pairp(f) &&
            al_truthy(&(xar_t15_def_head_p(head(f)))) &&
            pairp(tail(tail(f))) &&
            al_truthy(&(xar_fn_hdr_p(head(tail(f)))))) { {
            let hdr = head(tail(f));
            let nm = (if pairp(hdr) { head(hdr) } else { hdr });
            map_put(rg, concat("sig/", xar_t15_key(scope, nm)), vec![hdr, xar_t15_formal_types(nth(2, f)), xar_t15_return(tail(tail(tail(f))))])
        } } else { (if ((h == "type") && symbolp(head(tail(f))) && pairp(tail(tail(f)))) { map_put(rg, concat("alias/", xar_t15_key(scope, head(tail(f)))), nth(2, f)) } else { (if (al_truthy(&(xar_str_eq2(h, "struct", "defstruct"))) && pairp(tail(f))) { xar_t15_index_ctor(head(tail(f)), tail(tail(f)), scope, rg) } else { (if (al_truthy(&(xar_str_eq2(h, "data", "deftype"))) && pairp(tail(f))) { xar_t15_index_variants(tail(tail(f)), head(tail(f)), scope, rg) } else { rg }) }) }) }) }) }) });
        xar_t15_index(tail(forms), scope, rg1)
    }
}

/// Build the ordinary stbl projection-owner entry during the renderer's trait prescan.
pub fn xar_t15_register_projections(f: Val, key: String, stbl: Val) -> Val {
    xar_t15_register_projections_loop(xar_t15_assocs(f), string_to_symbol(key), stbl)
}

/// Preserve raw owner names in the lookup consumed by target type printers.
// local
fn xar_t15_register_projections_loop(as_: Val, owner: Val, stbl: Val) -> Val {
    if (!pairp(as_)) {
        stbl
    } else {
        xar_t15_register_projections_loop(tail(as_), owner, {
            let name = xar_t15_bind_key(head(tail(head(as_))));
            let home = xar_key_mod(owner.to_string());
            let table = map_put(stbl, concat("__t15_assoc_", name), owner);
            if al_truthy(&(home)) {
                map_put(table, concat("__t15_assoc_", home, "/", name), owner)
            } else {
                table
            }
        })
    }
}

/// Identify a projection in a type, leaving ordinary generic constructors alone.
pub fn xar_t15_projection_trait(ty: Val, stbl: Val) -> Val {
    if (al_truthy(&(stbl)) && pairp(ty) && symbolp(head(ty))) {
        stbl.get(concat("__t15_assoc_", string_downcase(head(ty).to_string())))
    } else {
        None
    }
}

/// Spell projected types natively for Rust, as the in-scope trait assoc parameter when bound, else synthetic `ElemC`.
pub fn xar_t15_render_projection(ty: Val, lang: String, kw: Val, env: Val, stbl: Val) -> String {
    let owner = xar_t15_projection_trait(ty, stbl);
    let tpset = xar_eff_tpset(None, stbl);
    let bound = (if tpset.is_none() { None } else { tpset.get(string_downcase(head(ty).to_string())) });
    if ((lang == "rust") && pairp(tail(ty))) {
        let params = xar_render_type_list_in(tail(ty), lang, kw, env, stbl, None);
        let name = xar_trait_pascal_in(owner.to_string(), env, stbl, kw, lang);
        let suffix = (if pairp(tail(params)) { concat("<", string_join(tail(params), ", "), ">") } else { "" });
        concat("<", head(params), " as ", name, suffix, ">::", xar_pascal_ident(head(ty).to_string(), kw))
    } else if (!bound.is_none()) {
        bound
    } else {
        xar_t15_projection_param(ty)
    }
}

/// Name an unresolved abstract projection without confusing it with an application constructor.
pub fn xar_t15_projection_param(ty: Val) -> String {
    bytes_concat(
        xar_map_list(
            ty,
            (|p| {
                xar_pascal_ident(xar_ty_expr_label(p), HashMap::new())
            })
        )
    )
}

/// Infer a declared field after a literal-key read, retaining the distinction between absence and nil.
// local
fn xar_t15_infer_field(x: Val, h: String, stbl: Val) -> Val {
    let raw = xar_t15_infer(head(tail(x)), stbl);
    let info = xar_t15_record_info(raw, None, stbl);
    let k = xar_t15_quoted_key(nth(2, x));
    let f = (if (al_truthy(&(info)) && al_truthy(&(k))) { xar_t15_record_field(info, k) } else { None });
    if (!al_truthy(&(f))) {
        None
    } else {
        let ty = xar_t15_record_field_type(f);
        if (al_truthy(&(xar_str_eq2(h, "get", "map-get"))) &&
            al_truthy(&(xar_t15_record_optional_p(f))) &&
            (!al_truthy(&(xar_ty_opt_p(ty))))) {
            vec![sym("?"), ty]
        } else {
            ty
        }
    }
}

/// Read a native pair element type while preserving dynamic fallback for proper lists.
pub fn xar_t15_pair_item_type(expr: Val, i: i64, stbl: Val) -> Val {
    let ty = xar_infer_arg_ty(expr, stbl);
    if (xar_t15_head(ty) == "pair") {
        nth(al_wrap((i + 1)), ty)
    } else {
        None
    }
}

/// Read native returns and record field types for backends that need typed map operations.
pub fn xar_t15_infer(x: Val, stbl: Val) -> Val {
    let h = xar_t15_head(x);
    if (h == "__xar_t15_call") {
        nth(5, head(tail(x)))
    } else if (al_truthy(&(xar_str_eq2(h, "get", "map-get"))) ||
        al_truthy(&(xar_str_eq2(h, "get-or", "map-get-or")))) {
        xar_t15_infer_field(x, h, stbl)
    } else if (al_truthy(&(xar_str_eq2(h, "put", "map-put"))) ||
        al_truthy(&(xar_str_eq2(h, "del", "map-del")))) {
        xar_t15_infer(head(tail(x)), stbl)
    } else if (pairp(x) && symbolp(head(x))) {
        al_or(
            xar_infer_arg_ty(x, stbl),
            || (if al_truthy(&(stbl)) { stbl.get(concat("__t15_ret_", h)) } else { None })
        )
    } else {
        xar_infer_arg_ty(x, stbl)
    }
}

/// Keep known record returns available to later nested field reads.
pub fn xar_t15_register_record_return(f: Val, rt: Val, stbl: Val) -> Val {
    if (al_truthy(&(rt)) && al_truthy(&(xar_t15_record_info(rt, None, stbl)))) {
        let (_sym, raw, _tps) = xar_split_fn_hdr(head(tail(f)));
        map_put(stbl, concat("__t15_ret_", string_downcase(raw)), rt)
    } else {
        stbl
    }
}

/// Extract a declared variable name from either a bare declaration or shorthand bounds.
// local
fn xar_t15_tp_sym(x: Val) -> Val {
    if pairp(x) {
        head(x)
    } else {
        x
    }
}

/// Keep bound lookup case-insensitive while preserving source AST on reconstruction.
// local
fn xar_t15_bind_key(x: Val) -> String {
    string_downcase(x.to_string())
}

/// Treat dynamic and unparameterized container types as evidence-free, not as bindings.
// local
fn xar_t15_imprecise_p(x: Val) -> bool {
    if x.is_none() {
        true
    } else {
        if symbolp(x) {
            {
                let n = xar_t15_bind_key(x);
                al_or(
                    xar_str_eq2(n, "any", "val"),
                    || al_or(xar_str_eq2(n, "map", "vec"), || al_or(xar_str_eq2(n, "list", "pvec"), || (n == "pair")))
                )
            }
        } else {
            None
        }
    }
}

/// Canonicalize only interchangeable primitive spellings, never erase their Alien distinctions.
// local
fn xar_t15_prim_key(x: Val) -> String {
    let n = xar_t15_bind_key(x);
    if (n == "fixnum") {
        "i64"
    } else if (n == "string") {
        "str"
    } else if (n == "float") {
        "f64"
    } else if (n == "boolean") {
        "bool"
    } else if (n == "symbol") {
        "sym"
    } else {
        n
    }
}

/// Transform record fields while preserving the row tail as syntax.
// local
fn xar_t15_map_record_items(xs: Val, f: Val) -> Val {
    if ((!pairp(xs)) || al_eq(head(xs), sym("&open"))) {
        xs
    } else {
        cons(f(head(xs)), xar_t15_map_record_items(tail(xs), f))
    }
}

/// Apply an instance substitution through nested type expressions without replacing constructors.
// local
fn xar_t15_subst(ty: Val, bs: Val) -> Val {
    if symbolp(ty) {
        al_map_get_or(bs, xar_t15_bind_key(ty), ty)
    } else if al_truthy(&(xar_t15_quoted_p(ty))) {
        ty
    } else if al_truthy(&(xar_t15_record_p(ty))) {
        cons(
            head(ty),
            xar_t15_map_record_items(tail(ty), (|x| {
                xar_t15_subst(x, bs)
            }))
        )
    } else if pairp(ty) {
        cons(
            (if symbolp(head(ty)) { head(ty) } else { xar_t15_subst(head(ty), bs) }),
            xar_map_list(
                tail(ty),
                (|x| {
                    xar_t15_subst(x, bs)
                })
            )
        )
    } else {
        ty
    }
}

/// Associate equal projections with their declared equality target.
// local
fn xar_t15_equality(ty: Val, cs: Val) -> Val {
    if (!pairp(cs)) {
        None
    } else if (al_eq(caar(cs), sym("=")) && (ty == head(tail(head(cs))))) {
        nth(2, head(cs))
    } else {
        xar_t15_equality(ty, tail(cs))
    }
}

/// Normalize aliases and explicit projection equalities before matching shapes.
// local
fn xar_t15_resolve_type(ty: Val, st: Val, depth: i64) -> Val {
    if (ty.is_none() || (depth >= 16)) {
        ty
    } else {
        let rg = st.get("registry");
        let sc = st.get("scope");
        let ctx = st.get("imports");
        let alias = (if symbolp(ty) { xar_t15_find(rg, "alias/", ty, sc, ctx) } else { None });
        let eqty = (if pairp(ty) { xar_t15_equality(ty, st.get("where")) } else { None });
        let projection = if (pairp(ty) && symbolp(head(ty))) {
            xar_t15_find(rg, "assoc/", head(ty), sc, ctx)
        } else {
            None
        };
        if al_truthy(&(xar_t12_refine_p(ty, st.get("renderer-stbl"), ctx))) {
            xar_t15_resolve_type(xar_t12_refine_base(ty), st, al_wrap((depth + 1)))
        } else if al_truthy(&(eqty)) {
            xar_t15_resolve_type(eqty, st, al_wrap((depth + 1)))
        } else if al_truthy(&(alias)) {
            xar_t15_resolve_type(alias, st, al_wrap((depth + 1)))
        } else if (al_truthy(&(projection)) && (!st.contains_key("match-impl"))) {
            let fs = xar_t15_known_impls(projection, st);
            let hit = xar_t15_select_impl(fs, tail(ty), st, None);
            let binding = (if pairp(hit) { xar_t15_find_binding(xar_t15_assocs(head(hit)), head(ty)) } else { None });
            if al_truthy(&(binding)) {
                xar_t15_resolve_type(xar_t15_subst(binding, head(tail(hit))), st, al_wrap((depth + 1)))
            } else {
                ty
            }
        } else if al_truthy(&(xar_t15_record_p(ty))) {
            cons(
                head(ty),
                xar_t15_map_record_items(tail(ty), (|x| {
                    xar_t15_resolve_type(x, st, al_wrap((depth + 1)))
                }))
            )
        } else if (pairp(ty) && (!(al_eq(head(ty), sym("quote")))) && al_truthy(&(xar_proper_list_p(ty)))) {
            cons(
                if symbolp(head(ty)) {
                    head(ty)
                } else {
                    xar_t15_resolve_type(head(ty), st, al_wrap((depth + 1)))
                },
                xar_map_list(
                    tail(ty),
                    (|x| {
                        xar_t15_resolve_type(x, st, al_wrap((depth + 1)))
                    })
                )
            )
        } else {
            ty
        }
    }
}

/// Read an associated type's binding from a selected impl.
// local
fn xar_t15_find_binding(xs: Val, name: Val) -> Val {
    if (!pairp(xs)) {
        None
    } else if (xar_t15_bind_key(head(tail(head(xs)))) == xar_key_base(xar_t15_bind_key(name))) {
        nth(2, head(xs))
    } else {
        xar_t15_find_binding(tail(xs), name)
    }
}

/// True for a quoted singleton symbol type `'circle`: a literal that names no alias or type variable, even when it
/// case-folds to an alias name (matching it as a reference recursed through `(type Circle (record (:kind 'circle)))`).
// local
fn xar_t15_quoted_p(x: Val) -> bool {
    (pairp(x) && al_eq(head(x), sym("quote")))
}

/// Match checked constructor trees; nil is mismatch and a map is successful bindings.
// local
fn xar_t15_match(p: Val, actual: Val, vars: Val, bs: Val, st: Val) -> Val {
    let a = xar_t15_resolve_type(actual, st, 0);
    let p_2 = if (symbolp(p) && (!vars.contains_key(xar_t15_bind_key(p)))) {
        xar_t15_resolve_type(p, st, 0)
    } else {
        p
    };
    if bs.is_none() {
        None
    } else if (al_truthy(&(xar_t15_imprecise_p(a))) || p_2.is_none()) {
        bs
    } else if (al_truthy(&(xar_t15_quoted_p(p_2))) || al_truthy(&(xar_t15_quoted_p(a)))) {
        if (p_2 == a) {
            bs
        } else {
            None
        }
    } else if (symbolp(p_2) && vars.contains_key(xar_t15_bind_key(p_2))) {
        let k = xar_t15_bind_key(p_2);
        let old = bs.get(k);
        if old.is_none() {
            map_put(bs, k, a)
        } else {
            xar_t15_match(old, a, HashMap::new(), bs, st)
        }
    } else if (symbolp(p_2) && symbolp(a)) {
        if (xar_t15_prim_key(p_2) == xar_t15_prim_key(a)) {
            bs
        } else {
            None
        }
    } else if (al_truthy(&(xar_t15_record_p(p_2))) && al_truthy(&(xar_t15_record_p(a)))) {
        let pi = xar_t15_record_info(p_2, None, None);
        let ai = xar_t15_record_info(a, None, None);
        if (al_eq(head(tail(pi)), head(tail(ai))) && al_eq(nth(3, pi), nth(3, ai))) {
            xar_t15_match_record_fields(head(pi), head(ai), vars, bs, st)
        } else {
            None
        }
    } else if (pairp(p_2) &&
        al_truthy(&(xar_t15_find(st.get("registry"), "assoc/", head(p_2), st.get("scope"), st.get("imports"))))) {
        bs
    } else if (pairp(p_2) && pairp(a) && (xar_t15_head(p_2) == xar_t15_head(a))) {
        xar_t15_match_list(tail(p_2), tail(a), vars, bs, st)
    } else if (p_2 == a) {
        bs
    } else {
        None
    }
}

/// Match record fields canonically while ignoring the erased row and ownership metadata.
// local
fn xar_t15_match_record_fields(ps: Val, as_: Val, vars: Val, bs: Val, st: Val) -> Val {
    if bs.is_none() {
        None
    } else if (ps.is_none() && as_.is_none()) {
        bs
    } else if (pairp(ps) &&
        pairp(as_) &&
        (xar_t15_bind_key(caar(ps)) == xar_t15_bind_key(caar(as_))) &&
        al_eq(xar_t15_record_optional_p(head(ps)), xar_t15_record_optional_p(head(as_)))) {
        xar_t15_match_record_fields(tail(ps), tail(as_), vars, xar_t15_match(xar_t15_record_field_type(head(ps)), xar_t15_record_field_type(head(as_)), vars, bs, st), st)
    } else {
        None
    }
}

/// Check constructor arity and propagate repeated variable bindings across arguments.
// local
fn xar_t15_match_list(ps: Val, as_: Val, vars: Val, bs: Val, st: Val) -> Val {
    if bs.is_none() {
        None
    } else if (ps.is_none() && as_.is_none()) {
        bs
    } else if (pairp(ps) && pairp(as_)) {
        xar_t15_match_list(tail(ps), tail(as_), vars, xar_t15_match(head(ps), head(as_), vars, bs, st), st)
    } else {
        None
    }
}

/// Build the type variable set shared by checked matching and expected-type substitution.
// local
fn xar_t15_binding_set(tps: Val) -> Val {
    xar_tparam_strs_to_set(xar_tparam_strs(tps, None), HashMap::new())
}

/// Use the renderer's prescanned impl records so module imports and external impl sites agree.
// local
fn xar_t15_known_impls(key: String, st: Val) -> Val {
    xar_map_list(
        xar_trait_impl_recs(key, st.get("renderer-stbl")),
        (|r| {
            al_at(r, 0)
        })
    )
}

/// Only one checked impl may be selected for a fully determined tuple.
// local
fn xar_t15_select_impl(fs: Val, tuple_2: Val, st: Val, hit: Val) -> Val {
    if (!pairp(fs)) {
        hit
    } else {
        let f = head(fs);
        let ps = xar_t15_impl_types(f);
        let vars = xar_t15_binding_set(xar_impl_cons(f));
        let bs = xar_t15_match_list(ps, tuple_2, vars, HashMap::new(), map_put(map_put(st, "where", None), "match-impl", true));
        if (!al_truthy(&(bs))) {
            xar_t15_select_impl(tail(fs), tuple_2, st, hit)
        } else if al_truthy(&(hit)) {
            None
        } else {
            xar_t15_select_impl(tail(fs), tuple_2, st, vec![f, bs])
        }
    }
}

/// Assign deterministic witness argument names to actual trait constraints, skipping equalities.
// local
fn xar_t15_scope_constraints(xs: Val, i: i64, acc: Val) -> Val {
    if (!pairp(xs)) {
        reverse(acc)
    } else if al_eq(caar(xs), sym("=")) {
        xar_t15_scope_constraints(tail(xs), i, acc)
    } else {
        xar_t15_scope_constraints(tail(xs), al_wrap((i + 1)), cons(cons(string_to_symbol(concat("__xar_w", i.to_string())), head(xs)), acc))
    }
}

/// Find a unique scope witness by checking every known tuple position against the constraint.
// local
fn xar_t15_scope_match(xs: Val, key: String, tuple_2: Val, st: Val, hit: Val) -> Val {
    if (!pairp(xs)) {
        hit
    } else {
        let item = head(xs);
        let c = tail(item);
        if ((xar_t15_trait_key(head(c), st) == key) &&
            al_truthy(&(xar_t15_match_list(tail(c), tuple_2, HashMap::new(), HashMap::new(), st)))) {
            if al_truthy(&(hit)) {
                None
            } else {
                xar_t15_scope_match(tail(xs), key, tuple_2, st, item)
            }
        } else {
            xar_t15_scope_match(tail(xs), key, tuple_2, st, hit)
        }
    }
}

/// Resolve a selected generic impl's own bound witnesses, with a recursion cap on cyclic bounds.
// local
fn xar_t15_impl_bound_info(cs: Val, bs: Val, st: Val, acc: Val) -> Val {
    if (!pairp(cs)) {
        reverse(acc)
    } else {
        let c = head(cs);
        let k = xar_t15_trait_key(head(c), st);
        let tuple_2 = xar_map_list(
            tail(c),
            (|x| {
                xar_t15_subst(x, bs)
            })
        );
        let info = xar_t15_call_info(k, tuple_2, None, st);
        if al_truthy(&(info)) {
            xar_t15_impl_bound_info(tail(cs), bs, st, cons(info, acc))
        } else {
            xar_t15_witness_error(head(c), st)
        }
    }
}

/// Tell target emitters exactly which dictionary or specialization to name.
// local
fn xar_t15_call_info(key: String, tuple_2: Val, ret: Val, st: Val) -> Val {
    let rg = st.get("registry");
    let tf = rg.get(concat("trait/", key));
    let depth = al_map_get_or(st, "bound-depth", 0);
    let trait_ = (if (st.get("lang") == "cpp") { string_to_symbol(key) } else { (if pairp(head(tail(tf))) { head(head(tail(tf))) } else { head(tail(tf)) }) });
    let scoped = xar_t15_scope_match(st.get("dictionaries"), key, tuple_2, st, None);
    let chosen = (if al_truthy(&(scoped)) { tail(tail(scoped)) } else { tuple_2 });
    if (tf.is_none() || (depth >= 16)) {
        None
    } else if (al_truthy(&(scoped)) && al_truthy(&(head(scoped)))) {
        vec![trait_, chosen, chosen, None, head(scoped), ret, None]
    } else if al_truthy(&(xar_all_p(
        chosen,
        (|a| {
            (!al_truthy(&(xar_t15_imprecise_p(a))))
        })
    ))) {
        let hit = xar_t15_select_impl(xar_t15_known_impls(key, st), chosen, st, None);
        if al_truthy(&(hit)) {
            let f = head(hit);
            let bs = head(tail(hit));
            let ps = xar_impl_cons(f);
            let inst = xar_map_list(
                ps,
                (|p| {
                    bs.get(xar_t15_bind_key(xar_t15_tp_sym(p)))
                })
            );
            let cs = xar_t15_shorthand_where(ps, None);
            let sub = xar_t15_impl_bound_info(cs, bs, map_put(st, "bound-depth", al_wrap((depth + 1))), None);
            vec![trait_, xar_t15_impl_types(f), chosen, inst, None, ret, sub]
        } else {
            None
        }
    } else {
        None
    }
}

/// Preserve a literal keyword AST for record element selection.
// local
fn xar_t15_quoted_key(x: Val) -> Val {
    if (pairp(x) &&
        al_eq(head(x), sym("quote")) &&
        pairp(tail(x)) &&
        al_truthy(&(xar_t15_keyword_p(head(tail(x)))))) {
        head(tail(x))
    } else {
        None
    }
}

/// Supply every constructor argument's structural expected type where the syntax determines it.
// local
fn xar_t15_ctor_want(h: String, args: Val, want: Val, i: i64) -> Val {
    let want_2 = (if (al_truthy(&(xar_ty_opt_p(want))) && (!(h == "?"))) { head(tail(want)) } else { want });
    let wh = xar_t15_head(want_2);
    if ((h == "cons") && (wh == "pair")) {
        nth(al_wrap((i + 1)), want_2)
    } else if ((h == "cons") && (wh == "list")) {
        if (i == 0) {
            head(tail(want_2))
        } else {
            want_2
        }
    } else if (((h == "list") || (h == "vec") || (h == "pvec")) &&
        ((wh == "list") || (wh == "vec") || (wh == "pvec"))) {
        head(tail(want_2))
    } else if (((h == "vec") || (h == "values") || (h == "tuple")) && ((wh == "tuple") || (wh == "values"))) {
        nth(al_wrap((i + 1)), want_2)
    } else if ((h == "map") && (al_mod(i, 2) == 1) && al_truthy(&(xar_t15_record_p(want_2)))) {
        let k = xar_t15_quoted_key(nth(al_wrap((i - 1)), args));
        let f = if al_truthy(&(k)) {
            xar_t15_record_field(xar_t15_record_info(want_2, None, None), k)
        } else {
            None
        };
        if al_truthy(&(f)) {
            xar_t15_record_field_type(f)
        } else {
            None
        }
    } else if ((h == "map") && (wh == "map")) {
        nth(al_wrap((al_mod(i, 2) + 1)), want_2)
    } else if ((h == "?") && (wh == "?")) {
        head(tail(want_2))
    } else {
        None
    }
}

/// Erase a callee's unbound variables before exposing its parameter type to a nested call.
// local
fn xar_t15_want_subst(ty: Val, vars: Val, bs: Val) -> Val {
    if symbolp(ty) {
        let k = xar_t15_bind_key(ty);
        if vars.contains_key(k) {
            if mapp(bs) {
                bs.get(k)
            } else {
                None
            }
        } else {
            ty
        }
    } else if al_truthy(&(xar_t15_record_p(ty))) {
        cons(
            head(ty),
            xar_t15_map_record_items(tail(ty), (|x| {
                xar_t15_want_subst(x, vars, bs)
            }))
        )
    } else if pairp(ty) {
        cons(
            head(ty),
            xar_map_list(
                tail(ty),
                (|x| {
                    xar_t15_want_subst(x, vars, bs)
                })
            )
        )
    } else {
        ty
    }
}

/// Walk actual parameters once, checking each against the declared shape as information becomes available.
// local
fn xar_t15_walk_args(xs: Val, fs: Val, vars: Val, bs: Val, st: Val, whole: Val, want: Val, i: i64, ea: Val, ta: Val) -> Val {
    if (!pairp(xs)) {
        (reverse(ea), reverse(ta), bs)
    } else {
        let formal = (if pairp(fs) { head(fs) } else { None });
        let raw_want = if al_truthy(&(formal)) {
            xar_t15_want_subst(formal, vars, bs)
        } else {
            xar_t15_ctor_want(xar_t15_head(whole), tail(whole), want, i)
        };
        let (e, ty) = xar_t15_expr(head(xs), raw_want, st);
        let bs1 = (if al_truthy(&(formal)) { xar_t15_match(formal, ty, vars, bs, st) } else { bs });
        let bs2 = (if mapp(bs1) { bs1 } else { bs });
        xar_t15_walk_args(tail(xs), (if pairp(fs) { tail(fs) } else { None }), vars, bs2, st, whole, want, al_wrap((i + 1)), cons(e, ea), cons(ty, ta))
    }
}

/// Expose return-only errors at the renderer boundary instead of guessing from implementation count.
// local
fn xar_t15_witness_error(method: Val, st: Val) -> Val {
    panic!("{}", concat("render: return-only call to ", method.to_string(), " needs an explicit witness in ", st.get("lang")));
}

/// Rewrite bare associated names in trait signatures into full projections before inference.
// local
fn xar_t15_method_assocs(xs: Val, tps: Val, prefix: Val, acc: Val) -> Val {
    if (!pairp(xs)) {
        acc
    } else {
        let a = head(tail(head(xs)));
        let head_2 = (if al_truthy(&(prefix)) { string_to_symbol(concat(prefix, "/", a.to_string())) } else { a });
        xar_t15_method_assocs(tail(xs), tps, prefix, map_put(acc, xar_t15_bind_key(a), cons(head_2, tps)))
    }
}

/// Resolve T15 methods using argument evidence, then return evidence, then scoped constraints.
// local
fn xar_t15_walk_method(x: Val, info: Val, tf: Val, want: Val, st: Val) -> Val {
    let key = head(info);
    let d = head(tail(info));
    let tps = xar_t15_trait_params(tf);
    let prefix = (if (st.get("lang") == "cpp") { xar_key_mod(head(x).to_string()) } else { None });
    let vars = xar_t15_binding_set(tps);
    let as_ = xar_t15_method_assocs(xar_t15_assocs(tf), tps, prefix, HashMap::new());
    let r = xar_t15_subst(xar_t15_return(tail(tail(d))), as_);
    let ps = xar_map_list(
        xar_t15_formal_types(head(tail(d))),
        (|p| {
            xar_t15_subst(p, as_)
        })
    );
    let resolved_want = xar_t15_resolve_type(want, st, 0);
    let want_base = if al_truthy(&(xar_ty_opt_p(resolved_want))) {
        head(tail(resolved_want))
    } else {
        resolved_want
    };
    let expected = if ((!al_truthy(&(xar_ty_opt_p(r)))) && al_truthy(&(xar_ty_opt_p(resolved_want)))) {
        want_base
    } else {
        resolved_want
    };
    let (es, _tys, bs0) = xar_t15_walk_args(tail(x), ps, vars, HashMap::new(), st, x, None, 0, None, None);
    let bs = if (al_truthy(&(bs0)) && al_truthy(&(expected))) {
        xar_t15_match(r, expected, vars, bs0, st)
    } else {
        bs0
    };
    let tuple_2 = if al_truthy(&(bs)) {
        xar_map_list(
            tps,
            (|p| {
                bs.get(xar_t15_bind_key(p))
            })
        )
    } else {
        None
    };
    let hit = (if al_truthy(&(bs)) { xar_t15_call_info(key, tuple_2, None, st) } else { None });
    if al_truthy(&(hit)) {
        let chosen = nth(2, hit);
        let sub = xar_t15_zip_bindings(tps, chosen, HashMap::new());
        let rr = xar_t15_resolve_type(xar_t15_subst(r, sub), st, 0);
        let meta = vec![head(hit), head(tail(hit)), chosen, nth(3, hit), nth(4, hit), rr, nth(6, hit)];
        (cons(sym("__xar_t15_call"), cons(meta, cons(head(x), es))), rr)
    } else {
        xar_t15_witness_error(head(x), st)
    }
}

/// Pair declaration-order parameters with their determined argument or return types.
// local
fn xar_t15_zip_bindings(ps: Val, ts: Val, bs: Val) -> Val {
    if (pairp(ps) && pairp(ts)) {
        xar_t15_zip_bindings(tail(ps), tail(ts), map_put(bs, xar_t15_bind_key(head(ps)), head(ts)))
    } else {
        bs
    }
}

/// Determine every witness passed to a constrained generic without inventing a fallback.
// local
fn xar_t15_generic_witnesses(cs: Val, vars: Val, bs: Val, st: Val, fn_: Val, acc: Val) -> Val {
    if (!pairp(cs)) {
        reverse(acc)
    } else if al_eq(caar(cs), sym("=")) {
        xar_t15_generic_witnesses(tail(cs), vars, bs, st, fn_, acc)
    } else {
        let c = head(cs);
        let key = xar_t15_trait_key(head(c), st);
        let tuple_2 = xar_map_list(
            tail(c),
            (|v| {
                xar_t15_want_subst(v, vars, bs)
            })
        );
        let hit = xar_t15_call_info(key, tuple_2, None, st);
        if al_truthy(&(hit)) {
            xar_t15_generic_witnesses(tail(cs), vars, bs, st, fn_, cons(hit, acc))
        } else {
            xar_t15_witness_error(fn_, st)
        }
    }
}

/// Locate the owning trait key behind a local or qualified constraint head.
// local
fn xar_t15_trait_key(x: Val, st: Val) -> String {
    xar_t15_import_key(st.get("registry"), "trait/", x, st.get("scope"), st.get("imports"))
}

/// Classify backends which materialize runtime dictionary parameters on generic declarations.
// local
fn xar_t15_dictionary_target_p(lang: String) -> bool {
    (!(al_truthy(&(xar_str_eq2(lang, "rust", "cpp")))))
}

/// Infer structural values and primitive operations not covered by the old local type inferencer.
// local
fn xar_t15_application_result(x: Val, tys: Val, want: Val, st: Val) -> Val {
    let h = xar_t15_head(x);
    let cty = head(tys);
    let ch = xar_t15_head(cty);
    let ctype = xar_t15_resolve_type(cty, st, 0);
    if (h == "cons") {
        if (xar_t15_head(want) == "list") {
            want
        } else if (al_truthy(&(head(tys))) && al_truthy(&(head(tail(tys))))) {
            vec![sym("pair"), head(tys), head(tail(tys))]
        } else {
            None
        }
    } else if (h == "values") {
        cons(sym("values"), tys)
    } else if (((h == "list") || (h == "vec") || (h == "pvec")) &&
        al_truthy(&(head(tys))) &&
        al_truthy(&(xar_all_p(
            tail(tys),
            (|ty| {
                (ty == head(tys))
            })
        )))) {
        vec![string_to_symbol(h), head(tys)]
    } else if ((h == "car") && (ch == "pair")) {
        head(tail(cty))
    } else if ((h == "cdr") && (ch == "pair")) {
        nth(2, cty)
    } else if ((h == "has") || (h == "map-has") || (h == "mapp")) {
        sym("bool")
    } else if ((h == "number-to-string") || (h == "str")) {
        sym("str")
    } else if (((h == "get") || (h == "map-get") || (h == "get-or") || (h == "map-get-or")) &&
        al_truthy(&(xar_t15_record_p(ctype)))) {
        let info = xar_t15_record_info(ctype, None, None);
        let k = xar_t15_quoted_key(nth(2, x));
        let f = (if al_truthy(&(k)) { xar_t15_record_field(info, k) } else { None });
        if al_truthy(&(f)) {
            let rt = xar_t15_record_field_type(f);
            let read = xar_str_eq2(h, "get", "map-get");
            let fallback = nth(3, x);
            let dt = nth(2, tys);
            if (al_truthy(&(xar_t15_record_optional_p(f))) &&
                (!al_truthy(&(xar_ty_opt_p(rt)))) &&
                (al_truthy(&(read)) || al_truthy(&(xar_ty_nil_member_p(fallback))))) {
                vec![sym("?"), rt]
            } else if ((!al_truthy(&(read))) &&
                al_truthy(&(xar_t15_record_optional_p(f))) &&
                al_truthy(&(dt)) &&
                (!(dt == rt))) {
                vec![sym("or"), rt, dt]
            } else {
                rt
            }
        } else {
            None
        }
    } else if ((h == "map") && al_truthy(&(xar_t15_record_p(want)))) {
        want
    } else {
        xar_t15_infer(x, st)
    }
}

/// Materialize owned string literals before native deduction would infer a borrowed string type.
// local
fn xar_t15_owned_args(es: Val, formals: Val, vars: Val, bs: Val, acc: Val) -> Val {
    if (!pairp(es)) {
        reverse(acc)
    } else {
        let e = head(es);
        let formal = (if pairp(formals) { head(formals) } else { None });
        let ty = xar_t15_want_subst(formal, vars, bs);
        xar_t15_owned_args(tail(es), (if pairp(formals) { tail(formals) } else { None }), vars, bs, cons(
            if (stringp(e) && symbolp(ty) && (xar_t15_prim_key(ty) == "str")) {
                vec![sym("str"), e]
            } else {
                e
            },
            acc
        ))
    }
}

/// Keep an owned Rust value available when a later constructor argument also references it.
// local
fn xar_t15_rust_clone_constructor(x: Val, args: Val, st: Val) -> Val {
    let a = head(args);
    if ((st.get("lang") == "rust") &&
        (xar_t15_head(x) == "cons") &&
        symbolp(a) &&
        al_truthy(&(xar_t15_rust_needs_clone_p(a, head(tail(args)), st)))) {
        cons(sym("cons"), cons(vec![sym("__xar_t15_clone"), a], tail(args)))
    } else {
        cons(head(x), args)
    }
}

/// Clone only a generic receiver whose Rust where clause supplies Clone.
// local
fn xar_t15_rust_needs_clone_p(x: Val, later: Val, st: Val) -> bool {
    let ty = xar_infer_arg_ty(x, st);
    if al_truthy(&(ty)) {
        if pairp(later) {
            if (xar_t15_head(later) == "__xar_t15_call") {
                if al_truthy(&(member(x, tail(tail(tail(later)))))) {
                    xar_t15_rust_type_bounded_p(ty, st.get("where"))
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

/// Look for the receiver type in an explicit trait constraint rather than in an equality.
// local
fn xar_t15_rust_type_bounded_p(ty: Val, cs: Val) -> bool {
    if (!pairp(cs)) {
        None
    } else {
        if ((!(al_eq(caar(cs), sym("=")))) && (ty == head(tail(head(cs))))) {
            true
        } else {
            xar_t15_rust_type_bounded_p(ty, tail(cs))
        }
    }
}

/// Rewrite ordinary calls with instantiated argument expectations and optional witness arguments.
// local
fn xar_t15_walk_call(x: Val, sig: Val, want: Val, st: Val) -> Val {
    let hdr = head(sig);
    let decl = nth(2, sig);
    let vars = xar_t15_binding_set(xar_t15_header_params(hdr));
    let needed = xar_t15_resolve_type(want, st, 0);
    let constraints = xar_t15_where(hdr);
    let bs0 = al_or(
        if (al_truthy(&(decl)) && al_truthy(&(needed))) {
            xar_t15_match(decl, needed, vars, HashMap::new(), st)
        } else {
            None
        },
        || HashMap::new()
    );
    let (es, tys, bs) = xar_t15_walk_args(tail(x), head(tail(sig)), vars, bs0, st, x, needed, 0, None, None);
    let native = (if al_truthy(&(constraints)) { xar_str_eq2(st.get("lang"), "rust", "cpp") } else { None });
    let es1 = if al_truthy(&(native)) {
        xar_t15_owned_args(es, head(tail(sig)), vars, (if al_truthy(&(bs)) { bs } else { bs0 }), None)
    } else {
        es
    };
    let e = xar_t15_rust_clone_constructor(x, es1, st);
    let rt = if al_truthy(&(decl)) {
        xar_t15_resolve_type(xar_t15_subst(decl, (if al_truthy(&(bs)) { bs } else { bs0 })), st, 0)
    } else {
        xar_t15_application_result(e, tys, needed, st)
    };
    if (al_truthy(&(constraints)) && al_truthy(&(xar_t15_dictionary_target_p(st.get("lang"))))) {
        let info = xar_t15_generic_witnesses(constraints, vars, (if al_truthy(&(bs)) { bs } else { bs0 }), st, head(x), None);
        (if al_truthy(&(info)) {
            cons(sym("__xar_t15_generic"), cons(head(x), cons(info, es)))
        } else {
            e
        }, rt)
    } else {
        (e, rt)
    }
}

/// Rewrite a sequence with an expected type only at its tail position.
// local
fn xar_t15_walk_body(xs: Val, want: Val, st: Val, acc: Val) -> Val {
    if (!pairp(xs)) {
        (reverse(acc), None)
    } else if tail(xs).is_none() {
        let (e, ty) = xar_t15_expr(head(xs), want, st);
        (reverse(cons(e, acc)), ty)
    } else {
        let (e, _ty) = xar_t15_expr(head(xs), None, st);
        xar_t15_walk_body(tail(xs), want, st, cons(e, acc))
    }
}

/// Record a new binder even when its annotation and inferred type are unknown.
// local
fn xar_t15_var(st: Val, name: Val, ty: Val) -> Val {
    let vt = al_map_get_or(st, "__cur_var_tys", HashMap::new());
    map_put(st, "__cur_var_tys", map_put(vt, xar_t15_bind_key(name), ty))
}

/// Type a parallel or sequential set of let initializers and preserve their original binder syntax.
// local
fn xar_t15_walk_let(xs: Val, outer: Val, inner: Val, star: Val, acc: Val) -> Val {
    if (!pairp(xs)) {
        (reverse(acc), inner)
    } else {
        let b = head(xs);
        if (!(pairp(b) && pairp(tail(b)))) {
            xar_t15_walk_let(tail(xs), outer, inner, star, cons(b, acc))
        } else {
            let (nm, _ht, ty) = xar_split_let_lhs(head(b));
            let (e, inferred) = xar_t15_expr(head(tail(b)), ty, (if al_truthy(&(star)) { inner } else { outer }));
            xar_t15_walk_let(tail(xs), outer, xar_t15_var(inner, nm, (if al_truthy(&(ty)) { ty } else { inferred })), star, cons(vec![head(b), e], acc))
        }
    }
}

/// Project bind annotations onto the producer's result tuple without mistaking binders for expressions.
// local
fn xar_t15_bind_vars(vs: Val, tys: Val, st: Val) -> Val {
    if (!pairp(vs)) {
        st
    } else {
        let (nm, _ht, ty) = xar_split_let_lhs(head(vs));
        xar_t15_bind_vars(tail(vs), (if pairp(tys) { tail(tys) } else { None }), xar_t15_var(st, nm, (if al_truthy(&(ty)) { ty } else { head(tys) })))
    }
}

/// Keep branch patterns and case keys data while typing their body results (shadowing match pattern binders).
// local
fn xar_t15_walk_clauses(xs: Val, want: Val, st: Val, mode: String, acc: Val) -> Val {
    if (!pairp(xs)) {
        reverse(acc)
    } else {
        let c = head(xs);
        if (!pairp(c)) {
            xar_t15_walk_clauses(tail(xs), want, st, mode, cons(c, acc))
        } else {
            let (hd, _ty) = (if (mode == "cond") { xar_t15_expr(head(c), None, st) } else { (head(c), None) });
            let bst = (if (mode == "match") { xar_t15_match_pat_st(hd, st) } else { st });
            let (body, _rt) = xar_t15_walk_body(tail(c), want, bst, None);
            xar_t15_walk_clauses(tail(xs), want, st, mode, cons(cons(hd, body), acc))
        }
    }
}

/// Check lexical binding before using a global function or method with the same name.
// local
fn xar_t15_shadowed_p(x: Val, st: Val) -> bool {
    (al_map_get_or(st, "__cur_var_tys", HashMap::new())).contains_key(xar_t15_bind_key(x))
}

/// Walk a typed lambda tail under its own parameters and return annotation.
// local
fn xar_t15_lambda(x: Val, st: Val) -> Val {
    let ps = head(tail(x));
    let rest = tail(tail(x));
    let r = xar_t15_return(rest);
    let bs = (if al_truthy(&(r)) { tail(tail(rest)) } else { rest });
    let (es, rt) = xar_t15_walk_body(bs, r, xar_stbl_with_param_tys(st, ps), None);
    (cons(head(x), cons(ps, (if al_truthy(&(r)) { cons(sym("->"), cons(r, es)) } else { es }))), vec![sym("fn"), xar_t15_formal_types(ps), (if al_truthy(&(r)) { r } else { rt })])
}

/// Carry constructor and lexical expected types without letting them leak to unrelated expressions.
// local
fn xar_t15_expr(x: Val, want: Val, st: Val) -> Val {
    let h = xar_t15_head(x);
    if ((!pairp(x)) || al_truthy(&(xar_str_eq2(h, "quote", "quasiquote")))) {
        (x, xar_t15_infer(x, st))
    } else if (!al_truthy(&(xar_proper_list_p(x)))) {
        (x, None)
    } else if ((h == "let") || (h == "let*") || (h == "par-let")) {
        let (bs, inner) = xar_t15_walk_let(head(tail(x)), st, st, (h == "let*"), None);
        let (es, ty) = xar_t15_walk_body(tail(tail(x)), want, inner, None);
        (cons(head(x), cons(bs, es)), ty)
    } else if ((h == "bind") || (h == "mv-let")) {
        let vs = head(tail(x));
        let ts = xar_map_list(
            vs,
            (|v| {
                let (_n, _ht, ty) = xar_split_let_lhs(v);
                ty
            })
        );
        let wt = (if (pairp(ts) && tail(ts).is_none()) { head(ts) } else { cons(sym("values"), ts) });
        let (producer, pt) = xar_t15_expr(nth(2, x), wt, st);
        let inner = xar_t15_bind_vars(vs, (if (xar_t15_head(pt) == "values") { tail(pt) } else { vec![pt] }), st);
        let (es, ty) = xar_t15_walk_body(tail(tail(tail(x))), want, inner, None);
        (cons(head(x), cons(vs, cons(producer, es))), ty)
    } else if al_truthy(&(xar_str_eq2(h, "lambda", "fn"))) {
        xar_t15_lambda(x, st)
    } else if (h == "progn") {
        let (es, ty) = xar_t15_walk_body(tail(x), want, st, None);
        (cons(head(x), es), ty)
    } else if (h == "if") {
        let (c, _ct) = xar_t15_expr(head(tail(x)), None, st);
        let (es, ty) = xar_t15_walk_branches(tail(tail(x)), want, st, None, None);
        (cons(head(x), cons(c, es)), ty)
    } else if (h == "cond") {
        (cons(head(x), xar_t15_walk_clauses(tail(x), want, st, h, None)), want)
    } else if ((h == "case") || (h == "match")) {
        let (e, _ty) = xar_t15_expr(head(tail(x)), None, st);
        (cons(head(x), cons(e, xar_t15_walk_clauses(tail(tail(x)), want, st, h, None))), want)
    } else if al_truthy(&(xar_t18b_dyn_form_p(h))) {
        xar_t18b_walk_t15_dyn(
            x,
            (|e| {
                let (e2, _t) = xar_t15_expr(e, None, st);
                e2
            })
        )
    } else {
        xar_t15_ordinary_expr(x, want, st)
    }
}

/// Carry the same expected result into both branch values.
// local
fn xar_t15_walk_branches(xs: Val, want: Val, st: Val, acc: Val, ty: Val) -> Val {
    if (!pairp(xs)) {
        (reverse(acc), (if al_truthy(&(want)) { want } else { ty }))
    } else {
        let (e, it) = xar_t15_expr(head(xs), want, st);
        xar_t15_walk_branches(tail(xs), want, st, cons(e, acc), (if (acc.is_none() || (ty == it)) { it } else { None }))
    }
}

/// Apply trait resolution only to a known unshadowed method of a Wave-T15 declaration.
// local
fn xar_t15_ordinary_expr(x: Val, want: Val, st: Val) -> Val {
    let rg = st.get("registry");
    let scope = st.get("scope");
    let fn_ = head(x);
    let free = (symbolp(fn_) && (!(al_truthy(&(xar_t15_shadowed_p(fn_, st))))));
    let mi = if al_truthy(&(free)) {
        xar_t15_find(rg, "method/", fn_, scope, st.get("imports"))
    } else {
        None
    };
    let tf = (if al_truthy(&(mi)) { rg.get(concat("trait/", head(mi))) } else { None });
    let fs = if al_truthy(&(free)) {
        xar_t15_find(rg, "sig/", fn_, scope, st.get("imports"))
    } else {
        None
    };
    if (al_truthy(&(mi)) && al_truthy(&(xar_t15_trait_p(tf)))) {
        xar_t15_walk_method(x, mi, tf, want, st)
    } else {
        xar_t15_walk_call(x, fs, want, st)
    }
}

/// Keep the legacy path unchanged unless this file actually contains T15 syntax.
// local
fn xar_t15_active_p(todo: Val) -> bool {
    if (!pairp(todo)) {
        None
    } else {
        let x = head(todo);
        let h = xar_t15_head(x);
        if ((h == "quote") || (h == "quasiquote")) {
            xar_t15_active_p(tail(todo))
        } else if (al_truthy(&(xar_t15_record_p(x))) ||
            al_truthy(&(xar_t15_trait_p(x))) ||
            (pairp(x) &&
                al_truthy(&(xar_t15_def_head_p(head(x)))) &&
                al_truthy(&(xar_t15_where(head(tail(x))))))) {
            true
        } else if pairp(x) {
            xar_t15_active_p(xar_push_list_rev(x, tail(todo)))
        } else {
            xar_t15_active_p(tail(todo))
        }
    }
}

/// Apply a trait impl's bare associated-type aliases to annotated parameter types.
// local
fn xar_t15_annotate_params(ps: Val, aliases: Val) -> Val {
    xar_map_list(
        ps,
        (|p| {
            if (pairp(p) && pairp(tail(p))) {
                cons(head(p), cons(xar_t15_subst(head(tail(p)), aliases), tail(tail(p))))
            } else {
                p
            }
        })
    )
}

/// Index bare associated members within one impl without changing the declaration's bindings.
// local
fn xar_t15_assoc_aliases(ds: Val, out: Val) -> Val {
    if (!pairp(ds)) {
        out
    } else {
        let d = head(ds);
        xar_t15_assoc_aliases(tail(ds), map_put(out, xar_t15_bind_key(head(tail(d))), nth(2, d)))
    }
}

/// Read explicit or shorthand constraints on a parameterized impl's own variables.
// local
fn xar_t15_shorthand_where(ps: Val, acc: Val) -> Val {
    if (!pairp(ps)) {
        reverse(acc)
    } else {
        let p = head(ps);
        xar_t15_shorthand_where(tail(ps), if pairp(p) {
            xar_rev_append(
                xar_map_list(
                    tail(p),
                    (|tr| {
                        vec![tr, head(p)]
                    })
                ),
                acc
            )
        } else {
            acc
        })
    }
}

/// Collect concrete self and supertrait tuples available inside an impl/default copy.
// local
fn xar_t15_impl_scope(f: Val, tf: Val) -> Val {
    if (!al_truthy(&(xar_t15_trait_p(tf)))) {
        None
    } else {
        let ps = xar_t15_trait_params(tf);
        let ts = xar_t15_impl_types(f);
        let bs = xar_t15_zip_bindings(ps, ts, HashMap::new());
        let sup = xar_trait_supers(tf);
        cons(
            cons(None, cons(xar_t15_impl_trait(f), ts)),
            xar_map_list(
                sup,
                (|s| {
                    cons(None, xar_t15_subst(s, bs))
                })
            )
        )
    }
}

/// Rewrite definition tails with typed parameters, declared constraints and the annotated result.
// local
fn xar_t15_walk_def(f: Val, st: Val, aliases: Val, extra: Val) -> Val {
    let hdr = head(tail(f));
    let ps = xar_t15_annotate_params(nth(2, f), aliases);
    let rest = tail(tail(tail(f)));
    let rt = xar_t15_return(rest);
    let r = xar_t15_subst(rt, aliases);
    let raw_cs = xar_t15_where(hdr);
    let cs = xar_append_fast(raw_cs, extra);
    let local = xar_stbl_with_param_tys(
        map_put(map_put(st, "where", cs), "dictionaries", xar_append_fast(xar_t15_scope_constraints(raw_cs, 0, None), st.get("impl-scope"))),
        ps
    );
    let r2 = xar_t15_resolve_type(r, local, 0);
    let xs = (if al_truthy(&(rt)) { tail(tail(rest)) } else { rest });
    let hd = xar_t15_erase_row_header(hdr, cons(r, xar_t15_formal_types(ps)));
    let (es, _tr) = xar_t15_walk_body(xs, r2, local, None);
    cons(
        head(f),
        cons(hd, cons(ps, (if al_truthy(&(rt)) { cons(sym("->"), cons(r, es)) } else { es })))
    )
}

/// Specialize omitted default definitions against the concrete impl tuple before resolving their calls.
// local
fn xar_t15_fill_defaults(f: Val, tf: Val) -> Val {
    let ms = xar_map_list(
        xar_impl_members(f),
        (|d| {
            string_downcase(xar_impl_member_name(d))
        })
    );
    let sub = xar_t15_zip_bindings(xar_t15_trait_params(tf), xar_t15_impl_types(f), HashMap::new());
    let ds = xar_filter(
        xar_trait_defaults(tf),
        (|d| {
            (!(al_truthy(&(xar_str_in_list_p(xar_t15_bind_key(head(tail(d))), ms)))))
        })
    );
    xar_append_fast(
        f,
        xar_map_list(
            ds,
            (|d| {
                xar_t15_subst_default(d, sub)
            })
        )
    )
}

/// Bind type positions in a copied default without replacing unrelated variable references.
// local
fn xar_t15_subst_default(d: Val, sub: Val) -> Val {
    let ps = xar_t15_annotate_params(nth(2, d), sub);
    let rest = tail(tail(tail(d)));
    let r = xar_t15_return(rest);
    cons(
        head(d),
        cons(
            head(tail(d)),
            cons(
                ps,
                if al_truthy(&(r)) {
                    cons(sym("->"), cons(xar_t15_subst(r, sub), tail(tail(rest))))
                } else {
                    rest
                }
            )
        )
    )
}

/// Keep T15 impl grammar intact, while making method bodies and missing defaults concrete enough to render.
// local
fn xar_t15_walk_impl(f: Val, st: Val) -> Val {
    let key = xar_t15_trait_key(xar_t15_impl_trait(f), st);
    let tf = st.get("registry").get(concat("trait/", key));
    let full = (if al_truthy(&(xar_t15_trait_p(tf))) { xar_t15_fill_defaults(f, tf) } else { f });
    let aliases = xar_t15_assoc_aliases(xar_t15_assocs(f), HashMap::new());
    let extra = xar_t15_shorthand_where(xar_impl_cons(f), None);
    let inner = map_put(st, "impl-scope", xar_t15_impl_scope(f, tf));
    cons(
        head(full),
        cons(
            head(tail(full)),
            xar_map_list(
                tail(tail(full)),
                (|d| {
                    if (pairp(d) && al_truthy(&(xar_t15_def_head_p(head(d)))) && pairp(tail(tail(d)))) {
                        xar_t15_walk_def(d, inner, aliases, extra)
                    } else {
                        d
                    }
                })
            )
        )
    )
}

/// Erase row binders on data/type declaration headers while keeping full record shape annotations.
// local
fn xar_t15_walk_type_decl(f: Val) -> Val {
    cons(head(f), cons(xar_t15_erase_row_header(head(tail(f)), tail(tail(f))), tail(tail(f))))
}

/// Rewrite one top-level form without mixing a module's imports into its parent scope.
// local
fn xar_t15_walk_form(f: Val, st: Val) -> Val {
    let h = xar_t15_head(f);
    if ((h == "module") && symbolp(head(tail(f)))) {
        let scope = xar_t15_key(st.get("scope"), head(tail(f)));
        let inner = map_put(map_put(st, "scope", scope), "imports", xar_mod_ctx_empty(scope));
        cons(head(f), cons(head(tail(f)), xar_t15_walk_forms(tail(tail(f)), inner, None)))
    } else if (pairp(f) &&
        al_truthy(&(xar_t15_def_head_p(head(f)))) &&
        pairp(tail(tail(f))) &&
        al_truthy(&(xar_fn_hdr_p(head(tail(f)))))) {
        xar_t15_walk_def(f, st, HashMap::new(), None)
    } else if al_truthy(&(xar_impl_form_p(f))) {
        xar_t15_walk_impl(f, st)
    } else if (al_truthy(&(xar_str_eq2(h, "struct", "defstruct"))) ||
        al_truthy(&(xar_str_eq2(h, "data", "deftype"))) ||
        (h == "type")) {
        xar_t15_walk_type_decl(f)
    } else if (al_truthy(&(xar_trait_form_p(f))) ||
        (h == "export") ||
        (h == "newtype") ||
        (h == "defmacro") ||
        al_truthy(&(xar_str_eq2(h, "defextern", "defvar")))) {
        f
    } else {
        let (e, _ty) = xar_t15_expr(f, None, st);
        e
    }
}

/// Thread source-order imports while retaining declaration and docblock positions.
// local
fn xar_t15_walk_forms(forms: Val, st: Val, acc: Val) -> Val {
    if (!pairp(forms)) {
        reverse(acc)
    } else {
        let f = head(forms);
        if (xar_t15_head(f) == "import") {
            xar_t15_walk_forms(tail(forms), map_put(st, "imports", xar_mod_ctx_apply_import(st.get("imports"), f, st.get("renderer-stbl"))), cons(f, acc))
        } else {
            xar_t15_walk_forms(tail(forms), st, cons(xar_t15_walk_form(f, st), acc))
        }
    }
}

/// Compute language-sensitive signatures for native impls that lack explicit witness namespaces.
// local
fn xar_t15_erased_type(ty: Val, vars: Val, st: Val) -> String {
    let resolved = xar_t15_resolve_type(ty, st, 0);
    let lang = st.get("lang");
    let r = xar_t15_type_in(resolved, lang, HashMap::new(), None, xar_stbl_with_tpset(HashMap::new(), vars), vars);
    xar_strip_blk_cmts(r)
}

/// Detect erasure in the namespace the backend actually emits; named witnesses keep tuple distinctions.
// local
fn xar_t15_erased_impl_key(rec: Val, owner: String, st: Val) -> String {
    let f = xar_impl_rec_form(rec);
    let lang = st.get("lang");
    let ts = xar_t15_impl_types(f);
    let stem = xar_t15_witness_raw(owner, ts);
    if (lang == "cpp") {
        xar_cpp_erased_t15_impl_key(rec, owner, st)
    } else if (lang == "rust") {
        let vars = xar_t15_binding_set(xar_impl_cons(f));
        concat(owner, "/", string_join(
            xar_map_list(
                ts,
                (|ty| {
                    xar_t15_erased_type(ty, vars, st)
                })
            ),
            ","
        ))
    } else if ((lang == "go") || (lang == "kotlin")) {
        xar_name_norm(stem)
    } else {
        string_downcase(stem)
    }
}

/// Describe both source tuples when a target declaration would overwrite or duplicate another.
// local
fn xar_t15_erasure_error(f: Val, other: Val, owner: String, st: Val) -> Val {
    panic!("{}", concat("render: impls ", xar_t15_impl_trait(other).to_string(), " ", format_sexp(xar_t15_impl_types(other)), " and ", xar_t15_impl_trait(f).to_string(), " ", format_sexp(xar_t15_impl_types(f)), " collide after erasure in ", st.get("lang")));
}

/// Reject helper-name collisions before Python or Erlang can bind two methods to the same body.
// local
fn xar_t15_check_method_names(ds: Val, f: Val, owner: String, st: Val, seen: Val) -> Val {
    let lang = st.get("lang");
    if (pairp(ds) && (lang == "py")) {
        let raw = xar_impl_member_name(head(ds));
        let n = xar_sanitize_ident_base(raw, "py", HashMap::new());
        let previous = seen.get(n);
        if al_truthy(&(previous)) {
            panic!("{}", concat("render: impls ", owner, " ", format_sexp(xar_t15_impl_types(f)), ": helpers ", previous, " and ", raw, " collide after erasure in ", lang));
        } else {
            xar_t15_check_method_names(tail(ds), f, owner, st, map_put(seen, n, raw))
        }
    } else {
        seen
    }
}

/// Reject duplicate erased declarations before emitting code that cannot be compiled.
// local
fn xar_t15_check_impls(fs: Val, owner: String, st: Val, seen: Val) -> Val {
    if (!pairp(fs)) {
        seen
    } else {
        let f = xar_impl_rec_form(head(fs));
        let k = xar_t15_erased_impl_key(head(fs), owner, st);
        let old = seen.get(k);
        if al_truthy(&(old)) {
            xar_t15_erasure_error(f, old, owner, st)
        } else {
            let checked = xar_t15_check_method_names(xar_impl_members(f), f, owner, st, HashMap::new());
            let next = (if al_truthy(&(checked)) { map_put(seen, k, f) } else { seen });
            xar_t15_check_impls(tail(fs), owner, st, (if (st.get("lang") == "cpp") { xar_cpp_check_t15_labels(f, owner, st, next) } else { next }))
        }
    }
}

/// Check T15 impl declarations by canonical owner while preserving legacy unary behavior.
// local
fn xar_t15_check_erasure(ks: Val, st: Val, seen: Val) -> Val {
    if (!pairp(ks)) {
        seen
    } else {
        let k = head(ks);
        let rg = st.get("registry");
        if al_truthy(&(string_eq_at(k, 0, "trait/"))) {
            let owner = (&k[6..k.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
            let tf = rg.get(k);
            let fs = xar_trait_impl_recs(owner, st.get("renderer-stbl"));
            let owner_st = map_put(st, "scope", al_or(xar_key_mod(owner), || ""));
            xar_t15_check_erasure(tail(ks), st, if al_truthy(&(xar_t15_trait_p(tf))) {
                xar_t15_check_impls(fs, owner, owner_st, seen)
            } else {
                seen
            })
        } else {
            xar_t15_check_erasure(tail(ks), st, seen)
        }
    }
}

/// Resolve T15-only calls before language output; compact is intentionally not lowered.
pub fn xar_t15_prepare(forms: Val, lang: String) -> Val {
    if ((lang == "compact") || (!al_truthy(&(xar_t15_active_p(forms))))) {
        forms
    } else {
        let rg = xar_t15_index(forms, "", HashMap::new());
        let stbl = al_at(xar_prescan_with_cases(forms, HashMap::new()), 7);
        let st = map_put(map_put(map_put(map_put(map_put(HashMap::new(), "scope", ""), "registry", rg), "lang", lang), "renderer-stbl", stbl), "imports", xar_mod_ctx_empty(None));
        let checked = xar_t15_check_erasure(map_keys(rg), st, HashMap::new());
        if al_truthy(&(checked)) {
            xar_t15_walk_forms(forms, st, None)
        } else {
            forms
        }
    }
}

/// Collect `(= proj rhs)` equality constraints from a `:where` list into a `projection-param -> rhs` map.
pub fn xar_t15_nat_eq_map(cs: Val, acc: Val) -> Val {
    if (!pairp(cs)) {
        acc
    } else if (pairp(head(cs)) &&
        al_eq(head(head(cs)), sym("=")) &&
        pairp(tail(head(cs))) &&
        pairp(tail(tail(head(cs)))) &&
        pairp(head(tail(head(cs))))) {
        xar_t15_nat_eq_map(tail(cs), map_put(acc, xar_t15_projection_param(head(tail(head(cs)))), nth(2, head(cs))))
    } else {
        xar_t15_nat_eq_map(tail(cs), acc)
    }
}

/// Keep only trait constraints from a `:where` list, dropping `(= ...)` equality constraints.
pub fn xar_t15_nat_non_eq_where(cs: Val) -> Val {
    xar_filter(
        cs,
        (|c| {
            (pairp(c) && (!(al_eq(head(c), sym("=")))))
        })
    )
}

/// Resolve a trait symbol in `env`/`stbl` and return its raw trait form, or `nil` when absent.
pub fn xar_t15_nat_trait_form(trait_sym: Val, env: Val, stbl: Val) -> Val {
    if (stbl.is_none() || trait_sym.is_none()) {
        None
    } else {
        let tkey = xar_resolve_trait_key_env(trait_sym.to_string(), env, stbl);
        xar_trait_form_of(tkey, stbl)
    }
}

/// Return the raw associated-type name symbols declared in a trait or impl form in source order.
pub fn xar_t15_nat_trait_assoc_names(tf: Val) -> Val {
    if tf.is_none() {
        None
    } else {
        xar_map_list(
            xar_t15_assocs(tf),
            (|a| {
                head(tail(a))
            })
        )
    }
}

/// Look up the RHS type bound to associated type `assoc-raw` in `impl-form`, or `nil` if unbound.
pub fn xar_t15_nat_impl_assoc_binding(impl_form: Val, assoc_raw: Val) -> Val {
    let want = string_downcase(assoc_raw.to_string());
    xar_t15_nat_find_assoc_loop(xar_t15_assocs(impl_form), want)
}

/// Tail-recursive search over raw `(:type Name T)` impl entries.
// local
fn xar_t15_nat_find_assoc_loop(as_: Val, want: String) -> Val {
    if (!pairp(as_)) {
        None
    } else if (pairp(head(as_)) &&
        pairp(tail(head(as_))) &&
        pairp(tail(tail(head(as_)))) &&
        (string_downcase(head(tail(head(as_))).to_string()) == want)) {
        nth(2, head(as_))
    } else {
        xar_t15_nat_find_assoc_loop(tail(as_), want)
    }
}

/// Extract lowercased generic variable names declared on a parameterized impl in declaration order.
pub fn xar_t15_nat_impl_cons_vars(f: Val) -> Val {
    xar_map_list(
        xar_impl_cons(f),
        (|c| {
            string_downcase((if pairp(c) { head(c) } else { c }).to_string())
        })
    )
}

/// Extract shorthand trait constraints `((Show a) ...)` from a parameterized impl's variable header.
pub fn xar_t15_nat_impl_cons_where(f: Val) -> Val {
    xar_t15_nat_cons_where_loop(xar_impl_cons(f), None)
}

/// Tail-recursive collector expanding `(a Show Eq)` impl headers into `((Show a) (Eq a))`.
// local
fn xar_t15_nat_cons_where_loop(cs: Val, acc: Val) -> Val {
    if (!pairp(cs)) {
        reverse(acc)
    } else {
        let c = head(cs);
        xar_t15_nat_cons_where_loop(tail(cs), if (pairp(c) && pairp(tail(c))) {
            xar_rev_append(
                xar_map_list(
                    tail(c),
                    (|tr| {
                        vec![tr, head(c)]
                    })
                ),
                acc
            )
        } else {
            acc
        })
    }
}

/// Label one impl target position by its head identifier for witness and Erlang helper naming.
pub fn xar_t15_nat_pattern_label(ty: Val) -> String {
    xar_label_ident(string_downcase((if pairp(ty) { head(ty) } else { ty }).to_string()))
}

/// Pair lowercased variable names with replacement type ASTs into a substitution map.
pub fn xar_t15_nat_zip_subst(vars: Val, vals: Val, acc: Val) -> Val {
    if (pairp(vars) && pairp(vals)) {
        xar_t15_nat_zip_subst(tail(vars), tail(vals), map_put(acc, string_downcase(head(vars).to_string()), head(vals)))
    } else {
        acc
    }
}

/// Substitute lowercased type variable symbols throughout a raw Alien type expression.
pub fn xar_t15_nat_subst_ty(ty: Val, bs: Val) -> Val {
    if bs.is_none() {
        ty
    } else if symbolp(ty) {
        al_map_get_or(bs, string_downcase(ty.to_string()), ty)
    } else if pairp(ty) {
        cons(
            (if symbolp(head(ty)) { head(ty) } else { xar_t15_nat_subst_ty(head(ty), bs) }),
            xar_map_list(
                tail(ty),
                (|x| {
                    xar_t15_nat_subst_ty(x, bs)
                })
            )
        )
    } else {
        ty
    }
}

/// Locate the impl form matching `(trait, patterns)` in `stbl`, or `nil` when not declared locally.
pub fn xar_t15_nat_find_impl_for(trait_: Val, patterns: Val, env: Val, stbl: Val) -> Val {
    if (stbl.is_none() || trait_.is_none()) {
        None
    } else {
        let tkey = xar_resolve_trait_key_env(trait_.to_string(), env, stbl);
        let want = string_downcase(xar_t15_witness_raw(trait_, patterns));
        xar_t15_nat_find_impl_loop(xar_trait_impls(tkey, stbl), trait_, want)
    }
}

/// Tail-recursive search over a trait's impl forms by canonical witness stem.
// local
fn xar_t15_nat_find_impl_loop(impls: Val, trait_: Val, want: String) -> Val {
    if (!pairp(impls)) {
        None
    } else if (string_downcase(xar_t15_witness_raw(trait_, xar_t15_impl_types(head(impls)))) == want) {
        head(impls)
    } else {
        xar_t15_nat_find_impl_loop(tail(impls), trait_, want)
    }
}

/// Check whether an AST expression is a quoted keyword literal `':k` and return its symbol, else `nil`.
pub fn xar_t15_nat_quoted_kw(x: Val) -> Val {
    if (pairp(x) &&
        al_eq(head(x), sym("quote")) &&
        pairp(tail(x)) &&
        symbolp(head(tail(x))) &&
        (head(tail(x)).to_string().len() > 1) &&
        (al_at(head(tail(x)).to_string(), 0) == 58)) {
        head(tail(x))
    } else {
        None
    }
}

/// Render a T15 trait method name in exported Go PascalCase (`convert` -> `Convert`, `seq-head` -> `SeqHead`).
pub fn xar_t15_go_method_name(mraw: String, kw: Val) -> String {
    xar_go_field_name(mraw, kw)
}

/// Convert an underscore-separated witness stem (`Convert_i64_str`) into lowerCamelCase Go identifier (`convertI64Str`).
// local
fn xar_t15_go_camel_loop(s: String, i: i64, n: i64, cap_next: bool, acc: Val) -> String {
    if (i >= n) {
        bytes_concat(reverse(acc))
    } else {
        let cc = al_at(s, i);
        if ((cc == 95) || (cc == 45)) {
            xar_t15_go_camel_loop(s, al_wrap((i + 1)), n, (!acc.is_none()), acc)
        } else if acc.is_none() {
            let ch = (if ((cc >= 65) && (cc <= 90)) { bytes_byte(al_wrap((cc + 32))) } else { bytes_byte(cc) });
            xar_t15_go_camel_loop(s, al_wrap((i + 1)), n, None, cons(ch, acc))
        } else if (al_truthy(&(cap_next)) && (cc >= 97) && (cc <= 122)) {
            xar_t15_go_camel_loop(s, al_wrap((i + 1)), n, None, cons(xar_cap_cc(cc), acc))
        } else {
            xar_t15_go_camel_loop(s, al_wrap((i + 1)), n, None, cons(bytes_byte(cc), acc))
        }
    }
}

/// Build a collision-free Go witness struct identifier for a T15 impl (`Convert_i64_str` -> `convertI64Str`).
pub fn xar_t15_go_witness_name(trait_: Val, patterns: Val, kw: Val, stbl: Val) -> String {
    let raw = xar_t15_witness_raw(trait_, patterns);
    let cam = xar_t15_go_camel_loop(raw, 0, raw.len(), None, None);
    xar_t11_fresh(xar_go_fix_head(cam, kw), stbl)
}

/// Render a Go projection type `(Elem c)`, using in-scope trait assoc param or `:where` equality target before `ElemC`.
pub fn xar_t15_go_proj_type(ty: Val, kw: Val, env: Val, stbl: Val, tpset: Val) -> String {
    let bound = (if tpset.is_none() { None } else { tpset.get(string_downcase(head(ty).to_string())) });
    let pname = xar_t15_projection_param(ty);
    let eqm = (if stbl.is_none() { None } else { stbl.get("__t15_go_eqs") });
    let rhs = (if eqm.is_none() { None } else { eqm.get(pname) });
    if (!bound.is_none()) {
        bound
    } else if (!rhs.is_none()) {
        xar_go_render_type_tp(rhs, kw, env, stbl, tpset)
    } else {
        pname
    }
}

/// Render a Go interface constraint type `Trait[Arg1, ..., Assoc1, ...]` for a `:where` or impl bound.
pub fn xar_t15_go_constraint_type(c: Val, kw: Val, env: Val, stbl: Val, tpset: Val) -> String {
    let tr = head(c);
    let cargs = tail(c);
    let tname = xar_go_trait_name_in(tr.to_string(), env, stbl, kw);
    let rargs = xar_strip_blk_cmts_list(xar_go_render_type_list(cargs, kw, env, stbl, tpset, None), None);
    let tf = xar_t15_nat_trait_form(tr, env, stbl);
    let assocs = xar_t15_nat_trait_assoc_names(tf);
    let aparms = xar_map_list(
        assocs,
        (|a| {
            xar_t15_go_proj_type(cons(a, cargs), kw, env, stbl, tpset)
        })
    );
    let all = xar_append_fast(rargs, aparms);
    if all.is_none() {
        tname
    } else {
        concat(tname, "[", string_join(all, ", "), "]")
    }
}

/// Collect synthetic Go projection type parameters (`ElemC`, ...) introduced by `:where` constraints not fixed by `=`.
pub fn xar_t15_go_extra_proj_params(cs: Val, env: Val, stbl: Val, eqm: Val, seen: Val, acc: Val) -> Val {
    if (!pairp(cs)) {
        reverse(acc)
    } else {
        let c = head(cs);
        let tf = if (pairp(c) && (!(al_eq(head(c), sym("="))))) {
            xar_t15_nat_trait_form(head(c), env, stbl)
        } else {
            None
        };
        let assocs = xar_t15_nat_trait_assoc_names(tf);
        let (seen2, acc2) = xar_t15_go_add_proj_params(assocs, tail(c), eqm, seen, acc);
        xar_t15_go_extra_proj_params(tail(cs), env, stbl, eqm, seen2, acc2)
    }
}

/// Append unseen, non-equated projection parameter names for one trait constraint.
// local
fn xar_t15_go_add_proj_params(assocs: Val, cargs: Val, eqm: Val, seen: Val, acc: Val) -> Val {
    if (!pairp(assocs)) {
        (seen, acc)
    } else {
        let pn = xar_t15_projection_param(cons(head(assocs), cargs));
        if (eqm.contains_key(pn) || seen.contains_key(pn)) {
            xar_t15_go_add_proj_params(tail(assocs), cargs, eqm, seen, acc)
        } else {
            xar_t15_go_add_proj_params(tail(assocs), cargs, eqm, map_put(seen, pn, true), cons(pn, acc))
        }
    }
}

/// Build Go witness parameter names (`__xar_w0`, ...) and interface types for non-equality `:where` constraints.
pub fn xar_t15_go_dict_params(cs: Val, kw: Val, env: Val, stbl: Val, tpset: Val, idx: i64, acc_n: Val, acc_t: Val) -> Val {
    if (!pairp(cs)) {
        (reverse(acc_n), reverse(acc_t))
    } else {
        let c = head(cs);
        let nm = concat("__xar_w", idx.to_string());
        let ty = xar_t15_go_constraint_type(c, kw, env, stbl, tpset);
        xar_t15_go_dict_params(tail(cs), kw, env, stbl, tpset, al_wrap((idx + 1)), cons(nm, acc_n), cons(ty, acc_t))
    }
}

/// Compute extra Go projection type params, witness parameter names/types, and equality-annotated `stbl` for a `:where` header.
pub fn xar_t15_go_defun_where(hdr: Val, tvars: Val, tpset: Val, env: Val, stbl: Val) -> Val {
    let cs = xar_t15_where(hdr);
    if cs.is_none() {
        (tvars, None, None, stbl)
    } else {
        let kw = xar_env_kw(env);
        let eqm = xar_t15_nat_eq_map(cs, HashMap::new());
        let stbl1 = map_put((if stbl.is_none() { HashMap::new() } else { stbl }), "__t15_go_eqs", eqm);
        let extras = xar_t15_go_extra_proj_params(cs, env, stbl1, eqm, HashMap::new(), None);
        let all_tvars = xar_append_fast(tvars, extras);
        let tcs = xar_t15_nat_non_eq_where(cs);
        let (dnames, dtypes) = xar_t15_go_dict_params(tcs, kw, env, stbl1, tpset, 0, None, None);
        (all_tvars, dnames, dtypes, stbl1)
    }
}

/// Bind Go dictionary parameter names into an environment's local `rmap` and `used` sets.
pub fn xar_t15_go_bind_dicts_env(dnames: Val, env: Val) -> Val {
    if (!pairp(dnames)) {
        env
    } else {
        let dn = head(dnames);
        let nrm = map_put(xar_env_rmap(env), dn, dn);
        let nused = map_put(xar_env_used(env), dn, true);
        let env2 = vec![nrm, nused, xar_env_kw(env), xar_env_curmod(env), xar_env_aliases(env), xar_env_unqual(env)];
        xar_t15_go_bind_dicts_env(tail(dnames), env2)
    }
}

/// Bind Go witness struct fields (`__xar_w0` -> `__xar_self.__xar_w0`) into `env` for parameterized impl methods.
// local
fn xar_t15_go_bind_self_dicts(dnames: Val, env: Val) -> Val {
    if (!pairp(dnames)) {
        env
    } else {
        let dn = head(dnames);
        let nrm = map_put(xar_env_rmap(env), dn, concat("__xar_self.", dn));
        let env2 = vec![
            nrm,
            xar_env_used(env),
            xar_env_kw(env),
            xar_env_curmod(env),
            xar_env_aliases(env),
            xar_env_unqual(env)
        ];
        xar_t15_go_bind_self_dicts(tail(dnames), env2)
    }
}

/// Emit PascalCase method signatures for a Go Wave-T15 trait interface.
// local
fn xar_t15_go_trait_methods(ms: Val, env: Val, stbl: Val, kw: Val, tpset: Val, acc: Val) -> String {
    if ms.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let (mraw, params, has_ret, ret) = xar_trait_method_parts(head(ms));
        xar_t15_go_trait_methods(tail(ms), env, stbl, kw, tpset, cons(
            concat("\t", xar_t15_go_method_name(mraw, kw), "(", xar_go_sig_params(params, env, stbl, kw, tpset, None), ") ", if al_truthy(&(has_ret)) {
                xar_go_render_ret_type_tp(ret, kw, env, stbl, tpset)
            } else {
                "any"
            }, "\n"),
            acc
        ))
    }
}

/// Format supertrait interface embeddings for a Go T15 trait, commenting out duplicate-method embeds that Go rejects.
// local
fn xar_t15_go_trait_supers(supers: Val, env: Val, stbl: Val, kw: Val, tpset: Val, seen_ms: Val, acc: Val) -> String {
    if (!pairp(supers)) {
        bytes_concat(reverse(acc))
    } else {
        let sup = head(supers);
        let stype = xar_t15_go_constraint_type(sup, kw, env, stbl, tpset);
        let stf = xar_t15_nat_trait_form(head(sup), env, stbl);
        let mlows = if stf.is_none() {
            None
        } else {
            xar_map_list(
                xar_trait_methods(stf),
                (|m| {
                    string_downcase(head(m).to_string())
                })
            )
        };
        let clash = xar_t15_go_any_seen_p(mlows, seen_ms);
        let seen2 = (if al_truthy(&(clash)) { seen_ms } else { xar_t15_go_add_seen(mlows, seen_ms) });
        let line = if al_truthy(&(clash)) {
            concat("\t// super: ", stype, "\n")
        } else {
            concat("\t", stype, "\n")
        };
        xar_t15_go_trait_supers(tail(supers), env, stbl, kw, tpset, seen2, cons(line, acc))
    }
}

/// Check whether any method name in `ms` is already present in `seen`.
// local
fn xar_t15_go_any_seen_p(ms: Val, seen: Val) -> bool {
    if (!pairp(ms)) {
        None
    } else if seen.contains_key(head(ms)) {
        true
    } else {
        xar_t15_go_any_seen_p(tail(ms), seen)
    }
}

/// Record a list of lowercased method names into `seen`.
// local
fn xar_t15_go_add_seen(ms: Val, seen: Val) -> Val {
    if (!pairp(ms)) {
        seen
    } else {
        xar_t15_go_add_seen(tail(ms), map_put(seen, head(ms), true))
    }
}

/// Render a Wave-T15 trait (multi-param or associated-type) as a parameterized Go interface.
pub fn xar_t15_go_render_trait(f: Val, env: Val, stbl: Val) -> String {
    let (traw, _tyvar) = xar_trait_hdr(f);
    let kw = xar_env_kw(env);
    let tname = xar_go_trait_name_in(traw, env, stbl, kw);
    let tps = xar_map_list(
        xar_t15_trait_params(f),
        (|p| {
            string_downcase(p.to_string())
        })
    );
    let as_ = xar_map_list(
        xar_t15_nat_trait_assoc_names(f),
        (|a| {
            string_downcase(a.to_string())
        })
    );
    let all_raw = xar_append_fast(tps, as_);
    let (tvars, tpset) = xar_disambig_tparams(all_raw, kw, true);
    let stbl_tp = xar_stbl_with_tpset(stbl, tpset);
    let tdecl = xar_go_fmt_tparams_decl(tvars, None);
    let sups = xar_t15_go_trait_supers(xar_trait_supers(f), env, stbl_tp, kw, tpset, HashMap::new(), None);
    let body = xar_t15_go_trait_methods(xar_trait_methods(f), env, stbl_tp, kw, tpset, None);
    concat("// Alien trait ", tname, xar_go_fmt_tparams_use(tvars), "\n", "type ", tname, tdecl, " interface {\n", sups, body, "}\n\n")
}

/// Render one T15 impl member directly as a Go method on the witness struct receiver.
// local
fn xar_t15_go_render_impl_method(d: Val, recv: String, dnames: Val, env0: Val, stbl: Val) -> String {
    let kw = xar_env_kw(env0);
    let mname = xar_t15_go_method_name(xar_impl_member_name(d), kw);
    let params = head(tail(tail(d)));
    let rest = tail(tail(tail(d)));
    let mod_ctx = xar_env_to_mod_ctx(env0);
    let tpset = xar_eff_tpset(None, stbl);
    let (has_ret, raw_ret, _hc, _cs, reqs0, ens0, decs, body) = xar_split_defun_parts_ev(rest, None);
    let (ret_ty_expr, has_rpred, rpred) = if al_truthy(&(has_ret)) {
    xar_split_ret_refinement_tp(raw_ret, stbl, tpset, mod_ctx)
} else {
    (None, None, None)
};
    let (pnames, ptypes, has_rest, param_reqs, _uniq, env1_raw) = xar_go_bind_params(params, None, env0, stbl);
    let env1 = xar_t15_go_bind_self_dicts(dnames, env1_raw);
    let stbl_fn0 = xar_go_record_param_types(pnames, ptypes, stbl);
    let stbl_fn = xar_t15_go_record_param_atys(pnames, params, stbl_fn0);
    let reqs = xar_append_fast(param_reqs, reqs0);
    let ens = (if al_truthy(&(has_rpred)) { cons(rpred, ens0) } else { ens0 });
    let inferred_mv = (if al_truthy(&(has_ret)) { 0 } else { xar_go_body_values_arity(body) });
    let multi_ret = al_or(
        (if al_truthy(&(has_ret)) { xar_go_multi_ret_ty_p(ret_ty_expr) } else { None }),
        || (inferred_mv >= 2)
    );
    let ret_ann = (if al_truthy(&(has_ret)) { xar_go_render_ret_type_tp(ret_ty_expr, kw, env1, stbl_fn, tpset) } else { (if (inferred_mv >= 2) { xar_go_any_tuple(inferred_mv, None) } else { "any" }) });
    let ret_mode = (if ((ret_ann == "any") || (ret_ann.len() == 0)) { "ret" } else { "ret-typed" });
    let stbl_body = if ((ret_mode == "ret-typed") && (!al_truthy(&(multi_ret)))) {
        map_put(stbl_fn, "__go_cur_ret_ty", ret_ann)
    } else {
        map_put(stbl_fn, "__go_cur_ret_ty", None)
    };
    let ret_sp = (if (ret_ann.len() == 0) { "" } else { concat(" ", ret_ann) });
    let dec_s = xar_go_render_contract_comments(decs, "decreases", env1, stbl_fn, None);
    let req_s = xar_go_render_contract_asserts(reqs, "requires", env1, stbl_fn, None);
    let pstr = xar_go_fmt_params(pnames, ptypes, has_rest, None);
    let bstr = xar_go_render_stmts(body, ret_mode, 1, env1, stbl_body, multi_ret, None);
    concat("func (", recv, ") ", mname, "(", pstr, ")", ret_sp, " {\n", dec_s, req_s, if ens.is_none() {
        ""
    } else {
        xar_go_render_contract_comments(ens, "ensures", env1, stbl_fn, None)
    }, bstr, "}\n\n")
}

/// Render all methods of a Go T15 witness struct in declaration order.
// local
fn xar_t15_go_render_impl_methods(ds: Val, recv: String, dnames: Val, env: Val, stbl: Val, acc: Val) -> String {
    if (!pairp(ds)) {
        bytes_concat(reverse(acc))
    } else {
        xar_t15_go_render_impl_methods(tail(ds), recv, dnames, env, stbl, cons(xar_t15_go_render_impl_method(head(ds), recv, dnames, env, stbl), acc))
    }
}

/// Render `// type Elem = int64` comments for an impl's associated type bindings in Go.
// local
fn xar_t15_go_assoc_comments(as_: Val, kw: Val, env: Val, stbl: Val, tpset: Val, acc: Val) -> String {
    if (!pairp(as_)) {
        bytes_concat(reverse(acc))
    } else {
        let a = head(as_);
        let anm = xar_go_pascal_ident(head(tail(a)).to_string(), kw);
        let aty = xar_go_render_type_tp(nth(2, a), kw, env, stbl, tpset);
        xar_t15_go_assoc_comments(tail(as_), kw, env, stbl, tpset, cons(concat("// type ", anm, " = ", xar_sanitize_comment(aty, None), "\n"), acc))
    }
}

/// Format dictionary fields inside a parameterized Go witness struct.
// local
fn xar_t15_go_dict_fields(dnames: Val, dtypes: Val, acc: Val) -> String {
    if (!pairp(dnames)) {
        bytes_concat(reverse(acc))
    } else {
        xar_t15_go_dict_fields(tail(dnames), tail(dtypes), cons(concat("\t", head(dnames), " ", head(dtypes), "\n"), acc))
    }
}

/// Render a Wave-T15 impl in Go as a witness struct with methods and a compile-time interface check.
pub fn xar_t15_go_render_impl(f: Val, env: Val, stbl: Val) -> String {
    let kw = xar_env_kw(env);
    let trait_ = xar_t15_impl_trait(f);
    let patterns = xar_t15_impl_types(f);
    let tname = xar_go_trait_name_in(trait_.to_string(), env, stbl, kw);
    let wname = xar_t15_go_witness_name(trait_, patterns, kw, stbl);
    let ivars = xar_t15_nat_impl_cons_vars(f);
    let icons = xar_t15_nat_impl_cons_where(f);
    let tf = xar_t15_nat_trait_form(trait_, env, stbl);
    let (tvars0, tpset) = xar_disambig_tparams(ivars, kw, true);
    let stbl_ip = xar_stbl_with_tpset(stbl, tpset);
    let extras = xar_t15_go_extra_proj_params(icons, env, stbl_ip, HashMap::new(), HashMap::new(), None);
    let tvars = xar_append_fast(tvars0, extras);
    let (dnames, dtypes) = xar_t15_go_dict_params(icons, kw, env, stbl_ip, tpset, 0, None, None);
    let tdecl = xar_go_fmt_tparams_decl(tvars, None);
    let tuse = xar_go_fmt_tparams_use(tvars);
    let recv = (if dnames.is_none() { concat(wname, tuse) } else { concat("__xar_self ", wname, tuse) });
    let sdef = if dnames.is_none() {
        concat("type ", wname, tdecl, " struct{}\n\n")
    } else {
        concat("type ", wname, tdecl, " struct {\n", xar_t15_go_dict_fields(dnames, dtypes, None), "}\n\n")
    };
    let acmt = xar_t15_go_assoc_comments(xar_t15_assocs(f), kw, env, stbl_ip, tpset, None);
    let mcode = xar_t15_go_render_impl_methods(xar_impl_members(f), recv, dnames, env, stbl_ip, None);
    let conf = if (tf.is_none() || (!tvars.is_none())) {
        ""
    } else {
        {
            let ptys = xar_strip_blk_cmts_list(xar_go_render_type_list(patterns, kw, env, stbl_ip, tpset, None), None);
            let atys = xar_map_list(
                xar_t15_nat_trait_assoc_names(tf),
                (|a| {
                    let b = xar_t15_nat_impl_assoc_binding(f, a);
                    if b.is_none() {
                        "any"
                    } else {
                        xar_strip_blk_cmts(xar_go_render_type_tp(b, kw, env, stbl_ip, tpset))
                    }
                })
            );
            let all = xar_append_fast(ptys, atys);
            concat("var _ ", tname, "[", string_join(all, ", "), "] = ", wname, "{}\n\n")
        }
    };
    concat("// Alien impl (", tname, " ", xar_sanitize_comment(string_join(xar_map_list(patterns, xar_ty_expr_label), " "), None), ")\n", acmt, sdef, mcode, conf)
}

/// Compute the concrete Go interface type `Trait[Tuple..., Assocs...]` for wrapping a witness argument.
// local
fn xar_t15_go_iface_for_meta(meta: Val, env: Val, stbl: Val) -> String {
    let kw = xar_env_kw(env);
    let trait_ = head(meta);
    let patterns = head(tail(meta));
    let tuple_2 = nth(2, meta);
    let impl_types = nth(3, meta);
    let tname = xar_go_trait_name_in(trait_.to_string(), env, stbl, kw);
    let ttys = xar_strip_blk_cmts_list(xar_go_render_type_list(tuple_2, kw, env, stbl, None, None), None);
    let tf = xar_t15_nat_trait_form(trait_, env, stbl);
    let assocs = xar_t15_nat_trait_assoc_names(tf);
    let impl_f = (if assocs.is_none() { None } else { xar_t15_nat_find_impl_for(trait_, patterns, env, stbl) });
    let bs = if ((!impl_f.is_none()) && (!impl_types.is_none())) {
        xar_t15_nat_zip_subst(xar_t15_nat_impl_cons_vars(impl_f), impl_types, HashMap::new())
    } else {
        None
    };
    let atys = xar_map_list(
        assocs,
        (|a| {
            let b = (if impl_f.is_none() { None } else { xar_t15_nat_impl_assoc_binding(impl_f, a) });
            if b.is_none() {
                xar_t15_go_proj_type(cons(a, tuple_2), kw, env, stbl, None)
            } else {
                xar_strip_blk_cmts(xar_go_render_type_tp(xar_t15_nat_subst_ty(b, bs), kw, env, stbl, None))
            }
        })
    );
    let all = xar_append_fast(ttys, atys);
    if all.is_none() {
        tname
    } else {
        concat(tname, "[", string_join(all, ", "), "]")
    }
}

/// Render a Go witness expression from a `__xar_t15_call` / `__xar_t15_generic` metadata tuple.
pub fn xar_t15_go_witness_expr(meta: Val, env: Val, stbl: Val, wrap_iface: bool) -> String {
    let kw = xar_env_kw(env);
    let trait_ = head(meta);
    let patterns = head(tail(meta));
    let impl_types = nth(3, meta);
    let dict_2 = nth(4, meta);
    if (!dict_2.is_none()) {
        xar_go_env_lookup(dict_2.to_string(), env, stbl)
    } else {
        let tf = xar_t15_nat_trait_form(trait_, env, stbl);
        let is_t15 = al_or(xar_t15_trait_p(tf), || pairp(tail(patterns)));
        let wname = if al_truthy(&(is_t15)) {
            xar_t15_go_witness_name(trait_, patterns, kw, stbl)
        } else {
            xar_t11_fresh(
                xar_go_fix_head(
                    concat(xar_go_trait_name_in(trait_.to_string(), env, stbl, kw), xar_go_pascal_ident(xar_go_impl_ty_label(head(patterns), env, stbl), kw)),
                    kw
                ),
                stbl
            )
        };
        let targs = if impl_types.is_none() {
            ""
        } else {
            concat("[", string_join(
                xar_strip_blk_cmts_list(xar_go_render_type_list(impl_types, kw, env, stbl, None, None), None),
                ", "
            ), "]")
        };
        let wits = (if (xar_proper_list_len(meta) >= 7) { nth(6, meta) } else { None });
        let wstrs = if wits.is_none() {
            None
        } else {
            xar_map_list(
                wits,
                (|w| {
                    xar_t15_go_witness_expr(w, env, stbl, None)
                })
            )
        };
        let lit = concat(wname, targs, "{", string_join(wstrs, ", "), "}");
        if al_truthy(&(wrap_iface)) {
            concat(xar_t15_go_iface_for_meta(meta, env, stbl), "(", lit, ")")
        } else {
            lit
        }
    }
}

/// Render a Go expression adapted to an expected Go type string (`struct{ Head ... }` for `cons`, `[]T{...}` for `list`/`vec`).
pub fn xar_t15_go_render_typed_arg(arg: Val, gty: String, env: Val, stbl: Val) -> String {
    let gc = xar_strip_blk_cmts(gty);
    if (al_truthy(&(string_eq_at(gc, 0, "struct{ Head "))) &&
        pairp(arg) &&
        symbolp(head(arg)) &&
        (head(arg).to_string() == "cons") &&
        (xar_proper_list_len(tail(arg)) == 2)) {
        concat(gc, "{Head: ", xar_go_render_expr(head(tail(arg)), env, stbl), ", Tail: ", xar_go_render_expr(head(tail(tail(arg))), env, stbl), "}")
    } else if (al_truthy(&(string_eq_at(gc, 0, "[]"))) &&
        (!(gc == "[]any")) &&
        pairp(arg) &&
        symbolp(head(arg)) &&
        ((head(arg).to_string() == "list") ||
            (head(arg).to_string() == "vec") ||
            (head(arg).to_string() == "__xa_vec_lit"))) {
        let vals = xar_go_render_expr_list(tail(arg), env, stbl, None);
        xar_fmt_delim(concat(gc, "{"), "}", vals, "\t", true, 96)
    } else {
        xar_go_render_expr(arg, env, stbl)
    }
}

/// Render a list of Go call arguments against optional expected Go type strings.
// local
fn xar_t15_go_render_typed_args(args: Val, gtys: Val, env: Val, stbl: Val, acc: Val) -> Val {
    if (!pairp(args)) {
        reverse(acc)
    } else {
        let gt = (if pairp(gtys) { head(gtys) } else { None });
        let s = if (stringp(gt) && (gt.len() > 0)) {
            xar_t15_go_render_typed_arg(head(args), gt, env, stbl)
        } else {
            xar_go_render_expr(head(args), env, stbl)
        };
        xar_t15_go_render_typed_args(tail(args), (if pairp(gtys) { tail(gtys) } else { None }), env, stbl, cons(s, acc))
    }
}

/// Look up the declaring trait method's formal parameter types substituted with the call's `tuple`.
pub fn xar_t15_nat_method_formal_tys(trait_: Val, tuple_2: Val, method: Val, env: Val, stbl: Val) -> Val {
    let tf = xar_t15_nat_trait_form(trait_, env, stbl);
    let mlow = string_downcase(method.to_string());
    let decls = if tf.is_none() {
        None
    } else {
        xar_filter(
            xar_trait_methods(tf),
            (|d| {
                (string_downcase(head(d).to_string()) == mlow)
            })
        )
    };
    if decls.is_none() {
        None
    } else {
        let (_mr, params, _hr, _rt) = xar_trait_method_parts(head(decls));
        let bs = xar_t15_nat_zip_subst(xar_t15_trait_params(tf), tuple_2, HashMap::new());
        xar_map_list(
            params,
            (|p| {
                let (_ps, has_ty, ty) = xar_split_typed_item(p);
                if al_truthy(&(has_ty)) {
                    xar_t15_nat_subst_ty(ty, bs)
                } else {
                    None
                }
            })
        )
    }
}

/// Render a `(__xar_t15_call meta method arg...)` expression in Go via the resolved witness receiver.
pub fn xar_t15_go_render_call(args: Val, env: Val, stbl: Val) -> String {
    let meta = head(args);
    let method = head(tail(args));
    let cargs = tail(tail(args));
    let kw = xar_env_kw(env);
    let trait_ = head(meta);
    let patterns = head(tail(meta));
    let tuple_2 = nth(2, meta);
    let tf = xar_t15_nat_trait_form(trait_, env, stbl);
    let is_t15 = al_or(xar_t15_trait_p(tf), || pairp(tail(patterns)));
    let wexpr = xar_t15_go_witness_expr(meta, env, stbl, None);
    let mname = if al_truthy(&(is_t15)) {
        xar_t15_go_method_name(method.to_string(), kw)
    } else {
        xar_go_sanitize_ident(method.to_string(), kw)
    };
    let ftys = xar_t15_nat_method_formal_tys(trait_, tuple_2, method, env, stbl);
    let gtys = xar_map_list(
        ftys,
        (|ty| {
            if ty.is_none() {
                ""
            } else {
                xar_go_render_type_tp(ty, kw, env, stbl, None)
            }
        })
    );
    let vals = xar_t15_go_render_typed_args(cargs, gtys, env, stbl, None);
    concat(wexpr, ".", mname, "(", string_join(vals, ", "), ")")
}

/// Build a type-variable substitution map for a `:where`-constrained callee from its witness `dinfos`.
// local
fn xar_t15_nat_generic_subst(where_cs: Val, dinfos: Val, bs: Val) -> Val {
    if ((!pairp(where_cs)) || (!pairp(dinfos))) {
        bs
    } else {
        let c = head(where_cs);
        let di = head(dinfos);
        let tuple_2 = nth(2, di);
        xar_t15_nat_generic_subst(tail(where_cs), tail(dinfos), xar_t15_nat_zip_subst(tail(c), tuple_2, bs))
    }
}

/// Render a `(__xar_t15_generic fn dict-infos orig-args...)` call in Go, injecting interface-typed witnesses first.
pub fn xar_t15_go_render_generic(args: Val, env: Val, stbl: Val) -> String {
    let fn_ = head(args);
    let dinfos = head(tail(args));
    let oargs = tail(tail(args));
    let kw = xar_env_kw(env);
    let wexprs = xar_map_list(
        dinfos,
        (|di| {
            xar_t15_go_witness_expr(di, env, stbl, true)
        })
    );
    let cm = xar_env_curmod(env);
    let low = string_downcase(fn_.to_string());
    let ptys = if stbl.is_none() {
        None
    } else {
        al_or(
            (if cm.is_none() { None } else { stbl.get(concat("__go_fn_ptys_", cm, "/", low)) }),
            || stbl.get(concat("__go_fn_ptys_", low))
        )
    };
    let wcs = if stbl.is_none() {
        None
    } else {
        al_or(
            (if cm.is_none() { None } else { stbl.get(concat("__go_fn_where_", cm, "/", low)) }),
            || stbl.get(concat("__go_fn_where_", low))
        )
    };
    let bs = xar_t15_nat_generic_subst(xar_t15_nat_non_eq_where(wcs), dinfos, HashMap::new());
    let gtys = xar_map_list(
        ptys,
        (|ty| {
            if ty.is_none() {
                ""
            } else {
                xar_go_render_type_tp(xar_t15_nat_subst_ty(ty, bs), kw, env, stbl, None)
            }
        })
    );
    let vals = xar_t15_go_render_typed_args(oargs, gtys, env, stbl, None);
    let fn_str = xar_go_env_lookup(fn_.to_string(), env, stbl);
    xar_fmt_delim(concat(fn_str, "("), ")", xar_append_fast(wexprs, vals), "\t", true, 96)
}

/// Record raw Alien parameter types in `stbl` so Go record `get` / `get-or` calls know their field types.
pub fn xar_t15_go_record_param_atys(pnames: Val, raw_params: Val, stbl: Val) -> Val {
    if ((!pairp(pnames)) || (!pairp(raw_params)) || stbl.is_none()) {
        stbl
    } else if (symbolp(head(raw_params)) && (string_downcase(head(raw_params).to_string()) == "&rest")) {
        xar_t15_go_record_param_atys(pnames, tail(raw_params), stbl)
    } else {
        let (_ps, has_ty, ty, _hp, _pr) = xar_split_typed_param(head(raw_params));
        let nm = head(pnames);
        xar_t15_go_record_param_atys(tail(pnames), tail(raw_params), if (al_truthy(&(has_ty)) && (!(nm == "_"))) {
            map_put(stbl, concat("__go_aty_", nm), ty)
        } else {
            stbl
        })
    }
}

/// Infer the concrete Go type of a record `get` / `get-or` call when the receiver is a known record binding.
pub fn xar_t15_go_record_op_ty(hn: String, args: Val, env: Val, stbl: Val) -> Val {
    if (stbl.is_none() || (!pairp(args)) || (!pairp(tail(args))) || (!symbolp(head(args)))) {
        None
    } else {
        let vnm = xar_go_env_lookup(head(args).to_string(), env, stbl);
        let aty = stbl.get(concat("__go_aty_", vnm));
        let info = (if aty.is_none() { None } else { xar_t15_record_info(aty, env, stbl) });
        let kw_sym = (if info.is_none() { None } else { xar_t15_nat_quoted_kw(head(tail(args))) });
        let fld = (if kw_sym.is_none() { None } else { xar_t15_record_field(info, kw_sym) });
        if fld.is_none() {
            None
        } else {
            let ft = xar_t15_record_field_type(fld);
            let opt = xar_t15_record_optional_p(fld);
            let is_get = xar_str_eq2(hn, "get", "map-get");
            let def_nil = ((!al_truthy(&(is_get))) && (pairp(tail(tail(args))) && head(tail(tail(args))).is_none()));
            let res_ty = if (al_truthy(&(opt)) &&
                    (al_truthy(&(is_get)) || al_truthy(&(def_nil))) &&
                    (!al_truthy(&(xar_ty_opt_p(ft))))) {
                vec![sym("?"), ft]
            } else {
                ft
            };
            let gty = xar_strip_blk_cmts(xar_go_render_type_tp(res_ty, xar_env_kw(env), env, stbl, None));
            if ((gty == "any") || (gty.len() == 0)) {
                None
            } else {
                gty
            }
        }
    }
}

/// Render a Go `get` / `map-get` / `get-or` / `map-get-or` call, supporting typed `map[K]V` reads and `alNarrow[T]` for records.
pub fn xar_t15_go_render_map_read(hn: String, args: Val, env: Val, stbl: Val) -> String {
    let is_get = xar_str_eq2(hn, "get", "map-get");
    let vals = xar_go_render_expr_list(args, env, stbl, None);
    let lt = if (al_truthy(&(is_get)) && pairp(args) && symbolp(head(args)) && (!stbl.is_none())) {
        stbl.get(concat("__go_ltype_", xar_go_env_lookup(head(args).to_string(), env, stbl)))
    } else {
        None
    };
    let lt_c = (if stringp(lt) { xar_strip_blk_cmts(lt) } else { "" });
    if (al_truthy(&(string_eq_at(lt_c, 0, "map["))) && (!(lt_c == "map[any]any"))) {
        concat(head(vals), "[", head(tail(vals)), "]")
    } else {
        let helper = (if al_truthy(&(is_get)) { "alGet" } else { "alMapGetOr" });
        let base = concat(helper, "(", string_join(vals, ", "), ")");
        let gty = xar_t15_go_record_op_ty(hn, args, env, stbl);
        if gty.is_none() {
            base
        } else {
            concat("alNarrow[", gty, "](", base, ")")
        }
    }
}

/// Narrow a Go tail return expression for typed pairs, typed maps, optional pointers (`*T`), slice heads, and map ops.
pub fn xar_t15_go_render_ret_hook(expr: Val, rty: String, env: Val, stbl: Val) -> Val {
    let rty_c = xar_strip_blk_cmts(rty);
    if (al_truthy(&(string_eq_at(rty_c, 0, "struct{ Head "))) &&
        pairp(expr) &&
        symbolp(head(expr)) &&
        (head(expr).to_string() == "cons") &&
        (xar_proper_list_len(tail(expr)) == 2)) {
        concat(rty_c, "{Head: ", xar_go_render_expr(head(tail(expr)), env, stbl), ", Tail: ", xar_go_render_expr(head(tail(tail(expr))), env, stbl), "}")
    } else if (al_truthy(&(string_eq_at(rty_c, 0, "map["))) &&
        (!(rty_c == "map[any]any")) &&
        pairp(expr) &&
        symbolp(head(expr)) &&
        (head(expr).to_string() == "map")) {
        if tail(expr).is_none() {
            concat(rty_c, "{}")
        } else {
            let vals = xar_go_render_expr_list(tail(expr), env, stbl, None);
            let pairs = xar_go_render_map_pairs(vals, None);
            xar_fmt_delim(concat(rty_c, "{"), "}", pairs, "\t", true, 96)
        }
    } else if (symbolp(expr) && (!stbl.is_none())) {
        let vnm = xar_go_env_lookup(expr.to_string(), env, stbl);
        let lt = stbl.get(concat("__go_ltype_", vnm));
        if (stringp(lt) && (lt == concat("*", rty_c))) {
            concat("*", vnm)
        } else {
            None
        }
    } else if (al_truthy(&(string_eq_at(rty_c, 0, "*"))) &&
        pairp(expr) &&
        symbolp(head(expr)) &&
        (head(expr).to_string() == "car") &&
        (xar_proper_list_len(tail(expr)) == 1) &&
        symbolp(head(tail(expr))) &&
        (!stbl.is_none()) &&
        al_truthy(&({
            let lt = stbl.get(concat("__go_ltype_", xar_go_env_lookup(head(tail(expr)).to_string(), env, stbl)));
            (if stringp(lt) { string_eq_at(lt, 0, "[]") } else { None })
        }))) {
        concat("alSliceHeadOpt(", xar_go_render_expr(head(tail(expr)), env, stbl), ")")
    } else if ((rty_c.len() > 0) &&
        (!(rty_c == "any")) &&
        pairp(expr) &&
        symbolp(head(expr)) &&
        al_truthy(&({
            let hn = head(expr).to_string();
            al_or(
                xar_str_eq2(hn, "get", "map-get"),
                || al_or(
                    xar_str_eq2(hn, "get-or", "map-get-or"),
                    || al_or(
                        xar_str_eq2(hn, "put", "map-put"),
                        || al_or(
                            xar_str_eq2(hn, "del", "map-del"),
                            || if al_truthy(&(string_eq_at(rty_c, 0, "*"))) {
                                ((hn == "at") || ((hn == "byte") || (hn == "char-code-at")))
                            } else {
                                None
                            }
                        )
                    )
                )
            )
        }))) {
        let s = xar_go_render_expr(expr, env, stbl);
        if (al_truthy(&(string_eq_at(s, 0, "alNarrow["))) ||
            al_truthy(&(string_eq_at(s, 0, "alTypedGetOr("))) ||
            ((!(al_truthy(&(string_eq_at(s, 0, "alGet("))))) &&
                (!(al_truthy(&(string_eq_at(s, 0, "alMapGetOr("))))) &&
                (!(al_truthy(&(string_eq_at(s, 0, "alPut("))))) &&
                (!(al_truthy(&(string_eq_at(s, 0, "alDel("))))) &&
                (!(al_truthy(&(string_eq_at(s, 0, "alAt("))))))) {
            s
        } else {
            concat("alNarrow[", rty_c, "](", s, ")")
        }
    } else {
        None
    }
}

/// Infer the Go type string of a `let` RHS when it is a `__xar_t15_call` returning an optional type `(? T)`.
pub fn xar_t15_go_let_inferred_ty(rhs: Val, env: Val, stbl: Val) -> Val {
    if (pairp(rhs) &&
        symbolp(head(rhs)) &&
        (head(rhs).to_string() == "__xar_t15_call") &&
        pairp(tail(rhs)) &&
        pairp(head(tail(rhs)))) {
        let rt = nth(5, head(tail(rhs)));
        if rt.is_none() {
            None
        } else {
            xar_strip_blk_cmts(xar_go_render_type_tp(rt, xar_env_kw(env), env, stbl, None))
        }
    } else {
        None
    }
}

/// Render `car`/`cdr` directly as `.Head`/`.Tail` on Go typed `struct{ Head A; Tail B }` pair variables.
pub fn xar_t15_go_pair_field_access(hn: String, arg: Val, env: Val, stbl: Val) -> Val {
    if (symbolp(arg) && (!stbl.is_none())) {
        let vnm = xar_go_env_lookup(arg.to_string(), env, stbl);
        let lt = stbl.get(concat("__go_ltype_", vnm));
        if (stringp(lt) && al_truthy(&(string_eq_at(lt, 0, "struct{ Head ")))) {
            concat(vnm, (if (hn == "car") { ".Head" } else { ".Tail" }))
        } else {
            None
        }
    } else {
        None
    }
}

/// Build a collision-free injective Erlang function name `<mangled-method>_<tuple-labels>` for a T15 impl method.
pub fn xar_t15_erl_impl_fn_raw(method: Val, patterns: Val, kw: Val, stbl: Val) -> String {
    xar_t11_fresh(
        concat(xar_erl_atom_ident(method.to_string(), kw), "_", string_join(xar_map_list(patterns, xar_t15_nat_pattern_label), "_")),
        stbl
    )
}

/// Format `% where Convert(A, B), Elem(C) = integer()` comments for Erlang generic functions.
pub fn xar_t15_erl_where_comment(hdr: Val, env: Val, stbl: Val) -> String {
    let cs = xar_t15_where(hdr);
    if cs.is_none() {
        ""
    } else {
        concat("% where ", xar_sanitize_comment(
            string_join(
                xar_map_list(
                    cs,
                    (|c| {
                        xar_t15_erl_fmt_constraint(c, env, stbl, None)
                    })
                ),
                ", "
            ),
            None
        ), "\n")
    }
}

/// Format one `:where` constraint for an Erlang `% where` or `% requires` comment.
// local
fn xar_t15_erl_fmt_constraint(c: Val, env: Val, stbl: Val, tpset: Val) -> String {
    if (pairp(c) && al_eq(head(c), sym("=")) && pairp(tail(c)) && pairp(tail(tail(c)))) {
        let lhs = head(tail(c));
        let rhs = nth(2, c);
        concat(if pairp(lhs) {
            concat(xar_pascal_ident(head(lhs).to_string(), HashMap::new()), "(", string_join(
                xar_map_list(
                    tail(lhs),
                    (|x| {
                        xar_erl_render_type(x, env, stbl, tpset)
                    })
                ),
                ", "
            ), ")")
        } else {
            xar_erl_render_type(lhs, env, stbl, tpset)
        }, " = ", xar_erl_render_type(rhs, env, stbl, tpset))
    } else {
        concat(xar_pascal_ident(head(c).to_string(), HashMap::new()), "(", string_join(
            xar_map_list(
                tail(c),
                (|x| {
                    xar_erl_render_type(x, env, stbl, tpset)
                })
            ),
            ", "
        ), ")")
    }
}

/// Render a Wave-T15 trait in Erlang as `% trait Name(A, B)`, `% type Elem`, and `% -callback` comments.
pub fn xar_t15_erl_render_trait(f: Val, env: Val, stbl: Val, doc: Val, annotate: Val) -> String {
    let (traw, _tyvar) = xar_trait_hdr(f);
    let kw = xar_erl_env_kw(env);
    let cm = xar_erl_env_curmod(env);
    let tkey = xar_resolve_trait_key_raw(traw, cm, xar_erl_env_aliases(env), xar_erl_env_unqual(env), stbl);
    let tbase = al_map_get_or(stbl, concat("__trait_pascal_", tkey), xar_trait_key_base(tkey, stbl));
    let tname = if ((!cm.is_none()) && (!(al_truthy(&(xar_erl_is_single_mod_p(cm, stbl)))))) {
        concat(xar_erl_mod_atom(cm, kw), "__", tbase)
    } else {
        tbase
    };
    let tps = xar_map_list(
        xar_t15_trait_params(f),
        (|p| {
            string_downcase(p.to_string())
        })
    );
    let as_ = xar_map_list(
        xar_t15_nat_trait_assoc_names(f),
        (|a| {
            string_downcase(a.to_string())
        })
    );
    let tvs = xar_map_list(tps, xar_erl_tvar_name);
    let tpset = xar_tparam_strs_to_set(xar_append_fast(tps, as_), HashMap::new());
    let stbl_tp = xar_stbl_with_tpset(stbl, tpset);
    let ann = (if al_truthy(&(annotate)) { xar_erl_annotate_line(f) } else { "" });
    let acmt = bytes_concat(
        xar_map_list(
            xar_t15_nat_trait_assoc_names(f),
            (|a| {
                concat("% type ", xar_erl_tvar_name(string_downcase(a.to_string())), "\n")
            })
        )
    );
    concat(doc, ann, "% trait ", tname, "(", string_join(tvs, ", "), ")\n", xar_erl_trait_supers_note(f, tname, stbl), acmt, xar_erl_trait_callbacks(xar_trait_methods(f), env, stbl_tp, kw, tpset, None), "\n")
}

/// Rename every member of a T15 impl to `<mangled-method>_<tuple-labels>`, preserving impl generic vars for `-spec` formatting.
pub fn xar_t15_erl_impl_renamed_members(f: Val, kw: Val, stbl: Val) -> Val {
    let patterns = xar_t15_impl_types(f);
    let ivars = xar_map_list(xar_t15_nat_impl_cons_vars(f), sym);
    xar_map_list(
        xar_impl_members(f),
        (|d| {
            let nsym = string_to_symbol(xar_t15_erl_impl_fn_raw(xar_impl_member_name(d), patterns, kw, stbl));
            let nhdr = (if ivars.is_none() { nsym } else { cons(nsym, ivars) });
            cons(head(d), cons(nhdr, tail(tail(d))))
        })
    )
}

/// Count non-equality `:where` constraints on a function header for Erlang witness parameter arity.
pub fn xar_t15_erl_where_arity(hdr: Val) -> i64 {
    xar_proper_list_len(xar_t15_nat_non_eq_where(xar_t15_where(hdr)))
}

/// Build typed `((__xar_w0 map) ...)` Erlang witness parameters for every non-equality `:where` constraint.
pub fn xar_t15_erl_where_params(hdr: Val) -> Val {
    xar_t15_erl_where_params_loop(xar_t15_nat_non_eq_where(xar_t15_where(hdr)), 0, None)
}

/// Tail-recursive constructor for Erlang `__xar_wN` witness map parameter entries.
// local
fn xar_t15_erl_where_params_loop(cs: Val, i: i64, acc: Val) -> Val {
    if (!pairp(cs)) {
        reverse(acc)
    } else {
        xar_t15_erl_where_params_loop(tail(cs), al_wrap((i + 1)), cons(vec![string_to_symbol(concat("__xar_w", i.to_string())), sym("map")], acc))
    }
}

/// Collect T15 impl member defs for `xar-erl-collect-funs-loop` without synthesizing ambiguous bare dispatchers.
pub fn xar_t15_erl_collect_impl_funs(f: Val, _tkey: Val, _curmod: Val, kw: Val, stbl: Val) -> Val {
    (xar_t15_erl_impl_renamed_members(f, kw, stbl), None)
}

/// Render a Wave-T15 impl in Erlang with assoc/constraint comments and `<method>_<tuple>` functions.
pub fn xar_t15_erl_render_impl(f: Val, env: Val, stbl: Val, doc: Val, annotate: Val) -> String {
    let cm = xar_erl_env_curmod(env);
    let kw = xar_erl_env_kw(env);
    let trait_ = xar_t15_impl_trait(f);
    let patterns = xar_t15_impl_types(f);
    let tkey = xar_resolve_trait_key_raw(
        trait_.to_string(),
        cm,
        xar_erl_env_aliases(env),
        xar_erl_env_unqual(env),
        stbl
    );
    let tmod = xar_trait_key_mod(tkey, stbl);
    let tbase = al_map_get_or(stbl, concat("__trait_pascal_", tkey), xar_trait_key_base(tkey, stbl));
    let tname = if ((!tmod.is_none()) && (!(al_truthy(&(xar_erl_is_single_mod_p(tmod, stbl)))))) {
        concat(xar_erl_mod_atom(tmod, kw), "__", tbase)
    } else {
        tbase
    };
    let ann = (if al_truthy(&(annotate)) { xar_erl_annotate_line(f) } else { "" });
    let mems = xar_t15_erl_impl_renamed_members(f, kw, stbl);
    let ivars = xar_t15_nat_impl_cons_vars(f);
    let tpset = (if ivars.is_none() { None } else { xar_tparam_strs_to_set(ivars, HashMap::new()) });
    let icons = xar_t15_nat_impl_cons_where(f);
    let req_cmt = if icons.is_none() {
        ""
    } else {
        concat("% requires: ", xar_sanitize_comment(
            string_join(
                xar_map_list(
                    icons,
                    (|c| {
                        xar_t15_erl_fmt_constraint(c, env, stbl, tpset)
                    })
                ),
                ", "
            ),
            None
        ), "\n")
    };
    let acmt = bytes_concat(
        xar_map_list(
            xar_t15_assocs(f),
            (|a| {
                concat("% type ", xar_erl_tvar_name(string_downcase(head(tail(a)).to_string())), " = ", xar_sanitize_comment(xar_erl_render_type(nth(2, a), env, stbl, tpset), None), "\n")
            })
        )
    );
    concat(doc, ann, "% Alien impl (", tname, " ", xar_sanitize_comment(string_join(xar_map_list(patterns, xar_ty_expr_label), " "), None), ") [", string_downcase(xar_t15_witness_raw(trait_, patterns)), "]\n", req_cmt, acmt, xar_erl_render_impl_defs(mems, env, stbl, annotate, None))
}

/// Locate the impl record `(vec form mod al uq)` matching `(trait, patterns)` in `stbl`.
// local
fn xar_t15_erl_find_impl_rec(recs: Val, trait_: Val, want: String) -> Val {
    if (!pairp(recs)) {
        None
    } else if (string_downcase(xar_t15_witness_raw(trait_, xar_t15_impl_types(xar_impl_rec_form(head(recs))))) == want) {
        head(recs)
    } else {
        xar_t15_erl_find_impl_rec(tail(recs), trait_, want)
    }
}

/// Format `method => fun impl_fn/arity` map entries for an Erlang runtime witness dictionary.
// local
fn xar_t15_erl_witness_entries(ds: Val, tkey: String, imod: Val, patterns: Val, is_t15: bool, kw: Val, stbl: Val, acc: Val) -> Val {
    if (!pairp(ds)) {
        reverse(acc)
    } else {
        let d = head(ds);
        let mraw = xar_impl_member_name(d);
        let matom = xar_erl_atom_ident(mraw, kw);
        let arity = xar_erl_count_params_loop(head(tail(tail(d))), None, 0);
        let fn_raw = if al_truthy(&(is_t15)) {
            xar_t15_erl_impl_fn_raw(mraw, patterns, kw, stbl)
        } else {
            concat(xar_impl_base_raw_in(tkey, imod, head(patterns)), "-", string_downcase(mraw))
        };
        let fn_name = xar_erl_flat_fn_name(fn_raw, imod, kw, stbl);
        xar_t15_erl_witness_entries(tail(ds), tkey, imod, patterns, is_t15, kw, stbl, cons(concat(matom, " => fun ", fn_name, "/", arity.to_string()), acc))
    }
}

/// Render an Erlang runtime witness expression: scoped dict variable when forwarded, else `#{m => fun impl/N}`.
pub fn xar_t15_erl_witness_expr(meta: Val, env: Val, stbl: Val) -> String {
    let kw = xar_erl_env_kw(env);
    let cm = xar_erl_env_curmod(env);
    let trait_ = head(meta);
    let patterns = head(tail(meta));
    let dict_2 = nth(4, meta);
    if (!dict_2.is_none()) {
        let lhit = xar_erl_env_rmap(env).get(dict_2.to_string());
        if (!lhit.is_none()) {
            lhit
        } else {
            xar_erl_var_base(dict_2.to_string())
        }
    } else {
        let tkey = xar_resolve_trait_key_raw(
            trait_.to_string(),
            cm,
            xar_erl_env_aliases(env),
            xar_erl_env_unqual(env),
            stbl
        );
        let tf = xar_trait_form_of(tkey, stbl);
        let is_t15 = al_or(xar_t15_trait_p(tf), || pairp(tail(patterns)));
        let want = string_downcase(xar_t15_witness_raw(trait_, patterns));
        let rec = xar_t15_erl_find_impl_rec(xar_trait_impl_recs(tkey, stbl), trait_, want);
        let impl_f = (if rec.is_none() { None } else { xar_impl_rec_form(rec) });
        let imod = (if rec.is_none() { cm } else { xar_impl_rec_mod(rec) });
        let entries = if (!impl_f.is_none()) {
            xar_t15_erl_witness_entries(xar_impl_members(impl_f), tkey, imod, patterns, is_t15, kw, stbl, None)
        } else {
            None
        };
        concat("#{", string_join(entries, ", "), "}")
    }
}

/// Render a `(__xar_t15_call meta method arg...)` call in Erlang via concrete impl or runtime witness map dispatch.
pub fn xar_t15_erl_render_call(args: Val, env: Val, stbl: Val, lvl: Val) -> Val {
    let meta = head(args);
    let method = head(tail(args));
    let cargs = tail(tail(args));
    let kw = xar_erl_env_kw(env);
    let patterns = head(tail(meta));
    let dict_2 = nth(4, meta);
    let (avals, u1) = xar_erl_expr_list(cargs, env, stbl, None);
    if dict_2.is_none() {
        let target = xar_erl_resolve_call_target(xar_t15_erl_impl_fn_raw(method, patterns, kw, stbl), env, stbl);
        (xar_erl_fmt_delim(concat(target, "("), ")", avals, lvl, 100), u1)
    } else {
        let lhit = xar_erl_env_rmap(env).get(dict_2.to_string());
        let dvar = (if (!lhit.is_none()) { lhit } else { xar_erl_var_base(dict_2.to_string()) });
        let matom = xar_erl_atom_ident(method.to_string(), kw);
        (xar_erl_fmt_delim(concat("(maps:get(", matom, ", ", dvar, "))("), ")", avals, lvl, 100), u1)
    }
}

/// Render a `(__xar_t15_generic fn dict-infos orig-args...)` call in Erlang, prepending runtime witness maps.
pub fn xar_t15_erl_render_generic(args: Val, env: Val, stbl: Val, lvl: Val) -> Val {
    let fn_ = head(args);
    let dinfos = head(tail(args));
    let oargs = tail(tail(args));
    let wvals = xar_map_list(
        dinfos,
        (|di| {
            xar_t15_erl_witness_expr(di, env, stbl)
        })
    );
    let target = xar_erl_resolve_call_target(fn_.to_string(), env, stbl);
    let (avals, u1) = xar_erl_expr_list(oargs, env, stbl, None);
    (xar_erl_fmt_delim(concat(target, "("), ")", xar_append_fast(wvals, avals), lvl, 100), u1)
}

/// Validate that every field value type of an Alien record is `erlc`-safe inside a real Erlang `-type` attribute.
pub fn xar_t15_erl_record_safe_p(ty: Val, env: Val, stbl: Val, tpset: Val, safe_set: Val) -> bool {
    let info = xar_t15_record_info(ty, env, stbl);
    if info.is_none() {
        None
    } else {
        xar_all_p(
            head(info),
            (|f| {
                xar_erl_type_safe_p(xar_t15_record_field_type(f), env, stbl, tpset, safe_set)
            })
        )
    }
}

/// Check whether a generic type parameter appears inside any field value type of an Alien record type.
pub fn xar_t15_erl_record_tvar_used_p(tp: Val, ty: Val) -> bool {
    let info = xar_t15_record_info(ty, None, None);
    if info.is_none() {
        None
    } else {
        xar_t15_erl_any_field_uses_p(tp, head(info))
    }
}

/// Tail-recursive check over record fields for type variable usage.
// local
fn xar_t15_erl_any_field_uses_p(tp: Val, fs: Val) -> bool {
    if (!pairp(fs)) {
        None
    } else if al_truthy(&(xar_erl_tvar_used_p(tp, xar_t15_record_field_type(head(fs))))) {
        true
    } else {
        xar_t15_erl_any_field_uses_p(tp, tail(fs))
    }
}

/// Render a Wave-T15 trait in C++20 as a primary class template declaration `template <typename ...> struct Trait;`.
pub fn xar_t15_cpp_render_trait(f: Val, env: Val, stbl: Val) -> String {
    let (traw, _tyvar) = xar_trait_hdr(f);
    let kw = xar_env_kw(env);
    let cname = xar_cpp_trait_name_in(traw, env, stbl, kw);
    let tps = xar_map_list(
        xar_t15_trait_params(f),
        (|p| {
            string_downcase(p.to_string())
        })
    );
    let as_ = xar_t15_nat_trait_assoc_names(f);
    let (tvars, _tpset) = xar_cpp_disambig_tparams(tps, kw, env, stbl, vec![cname]);
    let acmt = if as_.is_none() {
        ""
    } else {
        concat(" (associated types: ", string_join(
            xar_map_list(
                as_,
                (|a| {
                    xar_cpp_pascal_ident(a.to_string(), kw)
                })
            ),
            ", "
        ), ")")
    };
    concat("// Alien trait ", cname, xar_cpp_fmt_tparams_use(tvars), acmt, "\n", xar_cpp_fmt_tparams_decl(tvars, None), "struct ", cname, ";\n\n")
}

/// Build C++20 `requires` terms for a single T15 trait constraint `(Trait arg1 ... argN)` using `std::declval`.
// local
fn xar_t15_cpp_t15_constraint_req(c: Val, tf: Val, kw: Val, env: Val, stbl: Val, tpset: Val) -> String {
    let tname = xar_cpp_trait_name_in(head(c).to_string(), env, stbl, kw);
    let cargs = tail(c);
    let rargs = xar_strip_blk_cmts_list(xar_cpp_render_type_list(cargs, kw, env, stbl, tpset, None), None);
    let spec = concat(tname, "<", string_join(rargs, ", "), ">");
    let tps = (if tf.is_none() { None } else { xar_t15_trait_params(tf) });
    let as_ = xar_t15_nat_trait_assoc_names(tf);
    let bs0 = xar_t15_nat_zip_subst(tps, cargs, HashMap::new());
    let bs = xar_t15_cpp_add_assoc_subst(as_, cargs, bs0);
    let areqs = xar_map_list(
        as_,
        (|a| {
            concat("typename ", spec, "::", xar_cpp_pascal_ident(a.to_string(), kw), ";")
        })
    );
    let mreqs = if tf.is_none() {
        None
    } else {
        xar_map_list(
            xar_trait_methods(tf),
            (|m| {
                xar_t15_cpp_method_req(spec, m, bs, kw, env, stbl, tpset)
            })
        )
    };
    let all = xar_append_fast(areqs, mreqs);
    if all.is_none() {
        concat("requires { sizeof(", spec, ") > 0; }")
    } else {
        concat("requires { ", string_join(all, " "), " }")
    }
}

/// Map bare assoc names `elem` -> `(Elem cargs...)` so trait method signatures inside `requires` resolve cleanly.
// local
fn xar_t15_cpp_add_assoc_subst(as_: Val, cargs: Val, bs: Val) -> Val {
    if (!pairp(as_)) {
        bs
    } else {
        xar_t15_cpp_add_assoc_subst(tail(as_), cargs, map_put(bs, string_downcase(head(as_).to_string()), cons(head(as_), cargs)))
    }
}

/// Format one static method call check `Spec::m(std::declval<T1>(), ...);` for a C++20 `requires` expression.
// local
fn xar_t15_cpp_method_req(spec: String, m: Val, bs: Val, kw: Val, env: Val, stbl: Val, tpset: Val) -> String {
    let (mraw, params, _hr, _rt) = xar_trait_method_parts(m);
    let mnm = xar_cpp_sanitize_ident(mraw, kw);
    let dargs = xar_map_list(
        params,
        (|p| {
            let (_ps, has_ty, ty) = xar_split_typed_item(p);
            let ct = if al_truthy(&(has_ty)) {
                xar_strip_blk_cmts(xar_cpp_render_type_tp(xar_t15_nat_subst_ty(ty, bs), kw, env, stbl, tpset))
            } else {
                "AlVal"
            };
            concat("std::declval<", ct, ">()")
        })
    );
    concat(spec, "::", mnm, "(", string_join(dargs, ", "), ");")
}

/// Render one `:where` constraint (equality or trait) into a C++20 boolean requirement term.
// local
fn xar_t15_cpp_where_term(c: Val, kw: Val, env: Val, stbl: Val, tpset: Val) -> String {
    if (pairp(c) && al_eq(head(c), sym("=")) && pairp(tail(c)) && pairp(tail(tail(c)))) {
        concat("std::same_as<", xar_strip_blk_cmts(xar_cpp_render_type_tp(head(tail(c)), kw, env, stbl, tpset)), ", ", xar_strip_blk_cmts(xar_cpp_render_type_tp(nth(2, c), kw, env, stbl, tpset)), ">")
    } else if pairp(c) {
        let tf = xar_t15_nat_trait_form(head(c), env, stbl);
        if (al_truthy(&(xar_t15_trait_p(tf))) || pairp(tail(tail(c)))) {
            xar_t15_cpp_t15_constraint_req(c, tf, kw, env, stbl, tpset)
        } else {
            concat(xar_cpp_trait_name_in(head(c).to_string(), env, stbl, kw), "<", xar_strip_blk_cmts(xar_cpp_render_type_tp(head(tail(c)), kw, env, stbl, tpset)), ">")
        }
    } else {
        "true"
    }
}

/// Format a C++20 template header with `:where` and shorthand constraints, identical for both prototype and definition.
pub fn xar_t15_cpp_tparams_decl(hdr: Val, tvars: Val, bounds: Val, env: Val, stbl: Val, kw: Val, tpset: Val) -> String {
    let cs = xar_t15_where(hdr);
    let bterms = if al_truthy(&(xar_any_bounds_p(bounds))) {
        xar_cpp_requires_terms(tvars, bounds, env, stbl, kw, None)
    } else {
        None
    };
    let wterms = xar_map_list(
        cs,
        (|c| {
            xar_t15_cpp_where_term(c, kw, env, stbl, tpset)
        })
    );
    let all_terms = xar_append_fast(bterms, wterms);
    let tdecl = xar_cpp_fmt_tparams_decl(tvars, None);
    if all_terms.is_none() {
        tdecl
    } else {
        concat(tdecl, "requires (", string_join(all_terms, " && "), ")\n")
    }
}

/// Compute shared C++20 specialization header pieces for a T15 impl declaration and its out-of-line method definitions.
// local
fn xar_t15_cpp_impl_parts(f: Val, env: Val, stbl: Val) -> Val {
    let kw = xar_env_kw(env);
    let cm = (if env.is_none() { None } else { xar_env_curmod(env) });
    let trait_ = xar_t15_impl_trait(f);
    let patterns = xar_t15_impl_types(f);
    let tkey = xar_resolve_trait_key_env(trait_.to_string(), env, stbl);
    let tmod = xar_trait_key_mod(tkey, stbl);
    let ns_wrap = (if (cm.is_none() && (!tmod.is_none())) { xar_cpp_fmt_mod_path(tmod, kw) } else { None });
    let tname = if (!ns_wrap.is_none()) {
        xar_pascal_ident(
            al_map_get_or(stbl, concat("__trait_pascal_", tkey), xar_trait_key_base(tkey, stbl)),
            kw
        )
    } else {
        xar_cpp_trait_name_in(trait_.to_string(), env, stbl, kw)
    };
    let ivars = xar_t15_nat_impl_cons_vars(f);
    let icons = xar_t15_nat_impl_cons_where(f);
    let (tvars, tpset) = xar_cpp_disambig_tparams(ivars, kw, env, stbl, vec![tname]);
    let stbl_ip = xar_stbl_with_tpset(stbl, tpset);
    let rterms = if icons.is_none() {
        None
    } else {
        xar_map_list(
            icons,
            (|c| {
                xar_t15_cpp_where_term(c, kw, env, stbl_ip, tpset)
            })
        )
    };
    let tpl_hdr = (if tvars.is_none() { "template <>\n" } else { (if rterms.is_none() { xar_cpp_fmt_tparams_decl(tvars, None) } else { concat(xar_cpp_fmt_tparams_decl(tvars, None), "requires (", string_join(rterms, " && "), ")\n") }) });
    let ptys = xar_strip_blk_cmts_list(xar_cpp_render_type_list(patterns, kw, env, stbl_ip, tpset, None), None);
    let spec_ty = concat(tname, "<", string_join(ptys, ", "), ">");
    (tpl_hdr, spec_ty, tvars, tpset, stbl_ip, ns_wrap)
}

/// Format one `[[nodiscard]] static Ret method(Params...);` prototype inside a C++20 T15 specialization struct.
// local
fn xar_t15_cpp_impl_member_proto(d: Val, env: Val, stbl: Val, tpset: Val) -> String {
    let kw = xar_env_kw(env);
    let mnm = xar_cpp_sanitize_ident(xar_impl_member_name(d), kw);
    let params = head(tail(tail(d)));
    let rest = tail(tail(tail(d)));
    let mod_ctx = xar_env_to_mod_ctx(env);
    let (has_ret, raw_ret, _hc, _cs, _rq, _en, _dc, body) = xar_split_defun_parts_ev(rest, None);
    let (ret_ty_expr, _hrp, _rpred) = if al_truthy(&(has_ret)) {
    xar_split_ret_refinement_tp(raw_ret, stbl, tpset, mod_ctx)
} else {
    (None, None, None)
};
    let (pnames, ptypes, has_rest, _pr, _up, env1) = xar_cpp_bind_params(params, None, env, stbl);
    let inferred_mv = (if al_truthy(&(has_ret)) { 0 } else { xar_cpp_body_values_arity(body) });
    let ret_ann = (if al_truthy(&(has_ret)) { xar_cpp_render_ret_type_tp(ret_ty_expr, kw, env1, stbl, tpset) } else { (if (inferred_mv >= 2) { xar_cpp_tuple_alval_loop(inferred_mv, None) } else { "AlVal" }) });
    let pstr = xar_cpp_fmt_params(pnames, ptypes, has_rest, None);
    concat("  [[nodiscard]] static ", ret_ann, " ", mnm, "(", pstr, ");\n")
}

/// Emit the C++20 specialization struct declaration (with `using Assoc = ...;` and static method prototypes) before `fn-fwds`.
pub fn xar_t15_cpp_impl_decl(f: Val, env: Val, stbl: Val) -> String {
    let kw = xar_env_kw(env);
    let (tpl_hdr, spec_ty, _tvars, tpset, stbl_ip, ns_wrap) = xar_t15_cpp_impl_parts(f, env, stbl);
    let usings = bytes_concat(
        xar_map_list(
            xar_t15_assocs(f),
            (|a| {
                concat("  using ", xar_cpp_pascal_ident(head(tail(a)).to_string(), kw), " = ", xar_cpp_render_type_tp(nth(2, a), kw, env, stbl_ip, tpset), ";\n")
            })
        )
    );
    let protos = bytes_concat(
        xar_map_list(
            xar_impl_members(f),
            (|d| {
                xar_t15_cpp_impl_member_proto(d, env, stbl_ip, tpset)
            })
        )
    );
    let blk = concat(tpl_hdr, "struct ", spec_ty, " {\n", usings, protos, "};\n\n");
    if ns_wrap.is_none() {
        blk
    } else {
        concat("namespace ", ns_wrap, " {\n\n", blk, "}  // namespace ", ns_wrap, "\n\n")
    }
}

/// Emit C++20 T15 specialization struct declarations for every T15 impl in a scope before function forward decls.
pub fn xar_t15_cpp_collect_impl_decls(forms: Val, env: Val, stbl: Val, acc: Val) -> String {
    if (!pairp(forms)) {
        bytes_concat(reverse(acc))
    } else {
        let f = head(forms);
        xar_t15_cpp_collect_impl_decls(tail(forms), env, stbl, if (al_truthy(&(xar_impl_form_p(f))) && al_truthy(&(xar_t15_impl_p(f, env, stbl)))) {
            cons(xar_t15_cpp_impl_decl(f, env, stbl), acc)
        } else {
            acc
        })
    }
}

/// Render one out-of-line static member definition `Spec::method(...) { ... }` for a C++20 T15 impl.
// local
fn xar_t15_cpp_impl_member_def(d: Val, tpl_hdr: String, spec_ty: String, is_param: bool, env0: Val, stbl: Val, tpset: Val) -> String {
    let kw = xar_env_kw(env0);
    let mnm = xar_cpp_sanitize_ident(xar_impl_member_name(d), kw);
    let params = head(tail(tail(d)));
    let rest = tail(tail(tail(d)));
    let mod_ctx = xar_env_to_mod_ctx(env0);
    let (has_ret, raw_ret, _hc, _cs, reqs0, ens0, decs, body) = xar_split_defun_parts_ev(rest, None);
    let (ret_ty_expr, has_rpred, rpred) = if al_truthy(&(has_ret)) {
    xar_split_ret_refinement_tp(raw_ret, stbl, tpset, mod_ctx)
} else {
    (None, None, None)
};
    let (pnames, ptypes, has_rest, param_reqs, _uniq, env1) = xar_cpp_bind_params(params, None, env0, stbl);
    let reqs = xar_append_fast(param_reqs, reqs0);
    let ens = (if al_truthy(&(has_rpred)) { cons(rpred, ens0) } else { ens0 });
    let want_ps = (if params.is_none() { None } else { xar_cpp_param_raw_set(params, None, HashMap::new()) });
    let (muts0, used0) = xar_cpp_collect_muts_and_used(body, want_ps, HashMap::new(), HashMap::new());
    let muts = (if (map_keys(muts0).len() == 0) { None } else { muts0 });
    let stbl_in = map_put(map_put(xar_cpp_stbl_in_fn(stbl), "__cpp_muts", muts), "__cpp_cur_ret_ty", None);
    let stbl_fn0 = xar_cpp_record_param_types(pnames, ptypes, stbl_in);
    let stbl_fn = xar_cpp_record_param_lists(pnames, params, None, env1, stbl_fn0);
    let inferred_mv = (if al_truthy(&(has_ret)) { 0 } else { xar_cpp_body_values_arity(body) });
    let multi_ret = al_or(
        (if al_truthy(&(has_ret)) { xar_cpp_multi_ret_ty_p(ret_ty_expr) } else { None }),
        || (inferred_mv >= 2)
    );
    let ret_ann = (if al_truthy(&(has_ret)) { xar_cpp_render_ret_type_tp(ret_ty_expr, kw, env1, stbl_fn, tpset) } else { (if (inferred_mv >= 2) { xar_cpp_tuple_alval_loop(inferred_mv, None) } else { "AlVal" }) });
    let ret_mode = (if ((ret_ann == "AlVal") || (ret_ann.len() == 0)) { "ret" } else { "ret-typed" });
    let stbl_body = if (ret_mode == "ret-typed") {
        map_put(stbl_fn, "__cpp_cur_ret_ty", ret_ann)
    } else {
        map_put(stbl_fn, "__cpp_cur_ret_ty", None)
    };
    let used1 = if (want_ps.is_none() || reqs.is_none()) {
        used0
    } else {
        xar_cpp_collect_form_refs_in(reqs, want_ps, used0)
    };
    let used2 = if (want_ps.is_none() || ens.is_none()) {
        used1
    } else {
        xar_cpp_collect_form_refs_in(ens, want_ps, used1)
    };
    let used_syms = if (want_ps.is_none() || decs.is_none()) {
        used2
    } else {
        xar_cpp_collect_form_refs_in(decs, want_ps, used2)
    };
    let dec_s = xar_cpp_render_contract_comments(decs, "decreases", env1, stbl_fn, None);
    let req_s = xar_cpp_render_contract_asserts(reqs, "requires", env1, stbl_fn, None);
    let pstr = xar_cpp_fmt_params_def(pnames, ptypes, params, has_rest, used_syms, None);
    let bstr = xar_cpp_render_stmts(body, ret_mode, 1, env1, stbl_body, multi_ret, None);
    let hdr_pfx = (if al_truthy(&(is_param)) { tpl_hdr } else { "" });
    concat(hdr_pfx, "[[nodiscard]] inline ", ret_ann, " ", spec_ty, "::", mnm, "(", pstr, ") {\n", dec_s, req_s, if ens.is_none() {
        ""
    } else {
        xar_cpp_render_contract_comments(ens, "ensures", env1, stbl_fn, None)
    }, bstr, "}\n\n")
}

/// Render the Pass-2 out-of-line static method definitions for a C++20 Wave-T15 impl specialization.
pub fn xar_t15_cpp_render_impl(f: Val, env: Val, stbl: Val) -> String {
    let (tpl_hdr, spec_ty, tvars, tpset, stbl_ip, ns_wrap) = xar_t15_cpp_impl_parts(f, env, stbl);
    let is_param = (!tvars.is_none());
    let defs = bytes_concat(
        xar_map_list(
            xar_impl_members(f),
            (|d| {
                xar_t15_cpp_impl_member_def(d, tpl_hdr, spec_ty, is_param, env, stbl_ip, tpset)
            })
        )
    );
    if ns_wrap.is_none() {
        defs
    } else {
        concat("namespace ", ns_wrap, " {\n\n", defs, "}  // namespace ", ns_wrap, "\n\n")
    }
}

/// Render a C++20 call argument list against expected raw Alien types when known.
// local
fn xar_t15_cpp_render_typed_args(args: Val, ftys: Val, env: Val, stbl: Val, acc: Val) -> Val {
    if (!pairp(args)) {
        reverse(acc)
    } else {
        let ft = (if pairp(ftys) { head(ftys) } else { None });
        let rty = (if ft.is_none() { None } else { xar_cpp_render_type(ft, xar_env_kw(env), env, stbl) });
        let s = if (stringp(rty) && (rty.len() > 0)) {
            xar_cpp_render_typed_expr(head(args), rty, env, stbl)
        } else {
            xar_cpp_render_expr(head(args), env, stbl)
        };
        xar_t15_cpp_render_typed_args(tail(args), (if pairp(ftys) { tail(ftys) } else { None }), env, stbl, cons(s, acc))
    }
}

/// Render a `(__xar_t15_call meta method arg...)` call in C++20 as `Trait<T1, ...>::method(args...)`.
pub fn xar_t15_cpp_render_call(args: Val, env: Val, stbl: Val) -> String {
    let meta = head(args);
    let method = head(tail(args));
    let cargs = tail(tail(args));
    let kw = xar_env_kw(env);
    let trait_ = head(meta);
    let tuple_2 = nth(2, meta);
    let tname = xar_cpp_trait_name_in(trait_.to_string(), env, stbl, kw);
    let ttys = xar_strip_blk_cmts_list(xar_cpp_render_type_list(tuple_2, kw, env, stbl, None, None), None);
    let raw = xar_key_base(method.to_string());
    let mname = xar_cpp_sanitize_ident(raw, kw);
    let ftys = xar_t15_nat_method_formal_tys(trait_, tuple_2, raw, env, stbl);
    let vals = xar_t15_cpp_render_typed_args(cargs, ftys, env, stbl, None);
    concat(tname, "<", string_join(ttys, ", "), ">::", mname, "(", string_join(vals, ", "), ")")
}

/// Match a declared return type AST against a rendered C++20 type string to bind template type variables.
// local
fn xar_t15_cpp_match_ret_ty(pat: Val, actual: String, vset: Val, bs: Val) -> Val {
    let ac = xar_strip_blk_cmts(actual);
    if (symbolp(pat) && vset.contains_key(string_downcase(pat.to_string()))) {
        map_put(bs, string_downcase(pat.to_string()), ac)
    } else if (pairp(pat) && symbolp(head(pat))) {
        let hn = string_downcase(head(pat).to_string());
        let lb = string_find(ac, "<", 0);
        if ((lb > 0) && (al_at(ac, al_wrap((ac.len() - 1))) == 62)) {
            xar_t15_cpp_match_ret_list(tail(pat), xar_cpp_split_targs((&ac[lb..ac.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)), vset, bs)
        } else {
            bs
        }
    } else {
        bs
    }
}

/// Pairwise match of return-type AST arguments against split C++20 template argument strings.
// local
fn xar_t15_cpp_match_ret_list(ps: Val, as_: Val, vset: Val, bs: Val) -> Val {
    if (pairp(ps) && pairp(as_)) {
        xar_t15_cpp_match_ret_list(tail(ps), tail(as_), vset, xar_t15_cpp_match_ret_ty(head(ps), head(as_), vset, bs))
    } else {
        bs
    }
}

/// Deduce explicit `<T1, T2>` template arguments for a C++20 call to a `:where` generic with return-only type params.
pub fn xar_t15_cpp_generic_targs(hn: String, rty_res: String, env: Val, stbl: Val) -> Val {
    if (stbl.is_none() || (!stringp(rty_res)) || (rty_res.len() == 0)) {
        None
    } else {
        let rmap = stbl.get("__cpp_fn_t15_ret");
        let cm = (if env.is_none() { None } else { xar_env_curmod(env) });
        let low = string_downcase(hn);
        let entry = if rmap.is_none() {
            None
        } else {
            al_or((if cm.is_none() { None } else { rmap.get(concat(cm, "/", low)) }), || rmap.get(low))
        };
        if entry.is_none() {
            None
        } else {
            let vtps = al_at(entry, 0);
            let ret_ast = al_at(entry, 1);
            let vset = xar_tparam_strs_to_set(vtps, HashMap::new());
            let bs = xar_t15_cpp_match_ret_ty(ret_ast, rty_res, vset, HashMap::new());
            let resolved = xar_map_list(
                vtps,
                (|v| {
                    bs.get(v)
                })
            );
            if al_truthy(&(xar_all_p(
                resolved,
                (|x| {
                    (stringp(x) && (x.len() > 0))
                })
            ))) {
                concat("<", string_join(resolved, ", "), ">")
            } else {
                None
            }
        }
    }
}

/// ---- Shared Swift/Kotlin Wave-T15 Helpers ----
/// Locate the last `.` byte in a qualified target type name, or `-1` when unqualified.
// local
fn xar_t15_sk_last_dot(s: String, i: i64, n: i64, best: i64) -> i64 {
    if (i >= n) {
        best
    } else {
        xar_t15_sk_last_dot(s, al_wrap((i + 1)), n, (if (al_at(s, i) == 46) { i } else { best }))
    }
}

/// Split a possibly module-qualified target type name into `(values "Mod." "Bare")` or `(values "" "Bare")`.
// local
fn xar_t15_sk_split_qual(s: String) -> Val {
    let n = s.len();
    let d = xar_t15_sk_last_dot(s, 0, n, -1);
    if (d < 0) {
        ("", s)
    } else {
        ((&s[0..al_wrap((d + 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */), (&s[al_wrap((d + 1))..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
    }
}

/// Join leading witness parameter declarations with an optional rendered user parameter string.
pub fn xar_t15_sk_join_params(wparams: Val, ustr: String) -> String {
    if wparams.is_none() {
        ustr
    } else if (ustr.len() == 0) {
        string_join(wparams, ", ")
    } else {
        concat(string_join(wparams, ", "), ", ", ustr)
    }
}

/// Trim one trailing blank line from a rendered method block inside a witness `enum`/`struct`/`object`/`class`.
// local
fn xar_t15_sk_trim_trail_nl(s: String) -> String {
    let n = s.len();
    if ((n >= 2) && (al_at(s, al_wrap((n - 1))) == 10) && (al_at(s, al_wrap((n - 2))) == 10)) {
        (&s[0..al_wrap((n - 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    } else {
        s
    }
}

/// Count non-equality trait constraints in a `:where` tail to size witness names cleanly.
// local
fn xar_t15_sk_count_where_traits(cs: Val, acc: i64) -> i64 {
    if (!pairp(cs)) {
        acc
    } else if al_eq(caar(cs), sym("=")) {
        xar_t15_sk_count_where_traits(tail(cs), acc)
    } else {
        xar_t15_sk_count_where_traits(tail(cs), al_wrap((acc + 1)))
    }
}

/// Collect lowercased raw parameter names of a function so witness value params never shadow them.
// local
fn xar_t15_sk_raw_param_set(params: Val, acc: Val) -> HashMap<Val, Val> {
    if (!pairp(params)) {
        acc
    } else if (symbolp(head(params)) && (string_downcase(head(params).to_string()) == "&rest")) {
        xar_t15_sk_raw_param_set(tail(params), acc)
    } else {
        let (psym, _ht, _ty, _hp, _pr) = xar_split_typed_param(head(params));
        xar_t15_sk_raw_param_set(tail(params), (if symbolp(psym) { map_put(acc, string_downcase(psym.to_string()), true) } else { acc }))
    }
}

/// Pick the first numbered candidate `<base><k>` absent from `taken`.
// local
fn xar_t15_sk_fresh_num(base: String, k: i64, taken: Val) -> String {
    let cand = concat(base, k.to_string());
    if taken.contains_key(cand) {
        xar_t15_sk_fresh_num(base, al_wrap((k + 1)), taken)
    } else {
        cand
    }
}

/// Allocate a fresh witness type or value identifier (`base` when sole constraint, else `<base><wi>`).
// local
fn xar_t15_sk_fresh_w(base: String, wi: i64, nw: i64, taken: Val) -> String {
    if ((nw == 1) && (!taken.contains_key(base))) {
        base
    } else {
        xar_t15_sk_fresh_num(base, wi, taken)
    }
}

/// Compare two raw Alien type ASTs structurally with case-insensitive symbol matching.
// local
fn xar_t15_sk_ty_eq_p(a: Val, b: Val) -> bool {
    if (symbolp(a) && symbolp(b)) {
        (string_downcase(a.to_string()) == string_downcase(b.to_string()))
    } else if (pairp(a) && pairp(b)) {
        if al_truthy(&(xar_t15_sk_ty_eq_p(head(a), head(b)))) {
            xar_t15_sk_ty_eq_p(tail(a), tail(b))
        } else {
            None
        }
    } else {
        (a == b)
    }
}

/// Collect `(= proj target)` equality pairs from a `:where` constraint list.
// local
fn xar_t15_sk_collect_eqs(cs: Val, acc: Val) -> Val {
    if (!pairp(cs)) {
        reverse(acc)
    } else if (pairp(head(cs)) && al_eq(caar(cs), sym("=")) && pairp(cdar(cs)) && pairp(tail(tail(head(cs))))) {
        xar_t15_sk_collect_eqs(tail(cs), cons(cons(head(tail(head(cs))), nth(2, head(cs))), acc))
    } else {
        xar_t15_sk_collect_eqs(tail(cs), acc)
    }
}

/// Look up an equality constraint binding for projection AST `ty`, or return `nil`.
// local
fn xar_t15_sk_find_eq(ty: Val, eqs: Val) -> Val {
    if (!pairp(eqs)) {
        None
    } else if al_truthy(&(xar_t15_sk_ty_eq_p(ty, caar(eqs)))) {
        cdar(eqs)
    } else {
        xar_t15_sk_find_eq(ty, tail(eqs))
    }
}

/// Merge an enclosing `stbl` type-parameter map with a declaration's own map (inner wins).
pub fn xar_t15_sk_merge_tpset(outer: Val, inner: Val) -> Val {
    if outer.is_none() {
        inner
    } else if inner.is_none() {
        outer
    } else {
        xar_merge_map(outer, inner)
    }
}

/// Record a `let`/`let*` binding's declared or inferred raw Alien type in `stbl["__cur_var_tys"]`.
pub fn xar_t15_sk_bind_var_ty(stbl: Val, sym_2: Val, has_ty: Val, ty: Val, rhs: Val) -> Val {
    if (stbl.is_none() || (!symbolp(sym_2)) || (sym_2.to_string() == "_")) {
        stbl
    } else {
        let ity = (if al_truthy(&(has_ty)) { ty } else { xar_t15_infer(rhs, stbl) });
        let vt = al_map_get_or(stbl, "__cur_var_tys", HashMap::new());
        map_put(stbl, "__cur_var_tys", map_put(vt, string_downcase(sym_2.to_string()), ity))
    }
}

/// Resolve the canonical record field entry for `(get m ':k)` / `(get-or m ':k d)`, expanding aliases.
pub fn xar_t15_sk_record_field_for(m_expr: Val, k_expr: Val, env: Val, stbl: Val) -> Val {
    if (!(pairp(k_expr) &&
        al_eq(head(k_expr), sym("quote")) &&
        pairp(tail(k_expr)) &&
        symbolp(head(tail(k_expr))) &&
        al_truthy(&(string_eq_at(head(tail(k_expr)).to_string(), 0, ":"))))) {
        None
    } else {
        let mty0 = xar_t15_infer(m_expr, stbl);
        let mty = if (al_truthy(&(stbl)) && symbolp(mty0)) {
            xar_expand_ty_alias(mty0, env, stbl, 8)
        } else {
            mty0
        };
        let rinfo = (if mty.is_none() { None } else { xar_t15_record_info(mty, env, stbl) });
        if rinfo.is_none() {
            None
        } else {
            xar_t15_record_field(rinfo, head(tail(k_expr)))
        }
    }
}

/// Format a single-line comment describing a T15 trait's `:super` constraints, or `""` when none exist.
// local
fn xar_t15_sk_supers_cmt(supers: Val, pad: String) -> String {
    if supers.is_none() {
        ""
    } else {
        let items = xar_map_list(
            supers,
            (|s| {
                concat(head(s).to_string(), "(", string_join(
                    xar_map_list(
                        tail(s),
                        (|x| {
                            x.to_string()
                        })
                    ),
                    ", "
                ), ")")
            })
        );
        concat(pad, "// supertraits: ", xar_sanitize_comment(string_join(items, ", "), None), "\n")
    }
}

/// Find an impl's `(:type Name T)` entry matching lowercased associated type name `alow`.
// local
fn xar_t15_sk_find_assoc_entry(alow: String, entries: Val) -> Val {
    if (!pairp(entries)) {
        None
    } else if (string_downcase(head(tail(head(entries))).to_string()) == alow) {
        head(entries)
    } else {
        xar_t15_sk_find_assoc_entry(alow, tail(entries))
    }
}

/// Order an impl's associated type bindings to match its trait's declaration order.
// local
fn xar_t15_sk_ordered_assocs(tf: Val, impl_assocs: Val) -> Val {
    let decls = (if tf.is_none() { None } else { xar_t15_assocs(tf) });
    if decls.is_none() {
        impl_assocs
    } else {
        xar_t15_sk_order_assocs_loop(decls, impl_assocs, None)
    }
}

/// Tail-recursive alignment loop for `xar-t15-sk-ordered-assocs`.
// local
fn xar_t15_sk_order_assocs_loop(decls: Val, impl_assocs: Val, acc: Val) -> Val {
    if (!pairp(decls)) {
        reverse(acc)
    } else {
        let hit = xar_t15_sk_find_assoc_entry(string_downcase(head(tail(head(decls))).to_string()), impl_assocs);
        xar_t15_sk_order_assocs_loop(tail(decls), impl_assocs, (if hit.is_none() { acc } else { cons(hit, acc) }))
    }
}

/// Seed a set map from a list of string keys.
// local
fn xar_t15_sk_str_set(xs: Val, acc: Val) -> HashMap<Val, Val> {
    if (!pairp(xs)) {
        acc
    } else {
        xar_t15_sk_str_set(tail(xs), map_put(acc, head(xs), true))
    }
}

/// Extract a module qualifier prefix from a method symbol like `m/convert` when the trait name lacked one.
// local
fn xar_t15_sk_method_mod_pfx(method: Val, lang: String, env: Val, kw: Val) -> String {
    if (!symbolp(method)) {
        ""
    } else {
        let ms = method.to_string();
        let sl = xar_last_slash_loop(ms, 0, ms.len(), -1);
        if (sl <= 0) {
            ""
        } else {
            let mlow = string_downcase((&ms[0..sl] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
            let cm = xar_env_curmod(env);
            if ((!cm.is_none()) && (cm == mlow)) {
                ""
            } else {
                concat((if (lang == "swift") { xar_sw_mod_ns(mlow, kw) } else { xar_kt_mod_ns(mlow, kw) }), ".")
            }
        }
    }
}

/// Extract the base symbol name from a raw `impl` constraint entry (`a` or `(a Show ...)`).
// local
fn xar_t15_sk_cons_sym(c: Val) -> Val {
    if pairp(c) {
        head(c)
    } else {
        c
    }
}

/// Format a `// requires: ...` note for parameterized impl shorthand bounds, or `""` when unconstrained.
// local
fn xar_t15_sk_requires_cmt(cons_list: Val, tpset: Val, pad: String) -> String {
    let parts = xar_t15_sk_req_parts(cons_list, tpset, None);
    if parts.is_none() {
        ""
    } else {
        concat(pad, "// requires: ", xar_sanitize_comment(string_join(parts, ", "), None), "\n")
    }
}

/// Collect `A: Show` constraint strings from a parameterized impl's constraint list.
// local
fn xar_t15_sk_req_parts(cs: Val, tpset: Val, acc: Val) -> Val {
    if (!pairp(cs)) {
        reverse(acc)
    } else {
        let c = head(cs);
        if (pairp(c) && pairp(tail(c))) {
            let tv = al_map_get_or(tpset, string_downcase(head(c).to_string()), head(c).to_string());
            let bs = string_join(
                xar_map_list(
                    tail(c),
                    (|b| {
                        b.to_string()
                    })
                ),
                " & "
            );
            xar_t15_sk_req_parts(tail(cs), tpset, cons(concat(tv, ": ", bs), acc))
        } else {
            xar_t15_sk_req_parts(tail(cs), tpset, acc)
        }
    }
}

/// ---- Swift Wave-T15 Support ----
/// Render a typed Swift record field read (`(c[":host"] as! String)` or `(c[":timeout"] as? Int64)`), or `nil`.
pub fn xar_t15_sw_record_get(m_expr: Val, k_expr: Val, env: Val, stbl: Val) -> Val {
    let fld = xar_t15_sk_record_field_for(m_expr, k_expr, env, stbl);
    if fld.is_none() {
        None
    } else {
        let opt = xar_t15_record_optional_p(fld);
        let fty = xar_t15_record_field_type(fld);
        let is_opt_ty = xar_ty_opt_p(fty);
        let bty = (if al_truthy(&(is_opt_ty)) { head(tail(fty)) } else { fty });
        let rty = xar_strip_blk_cmts(xar_sw_render_type_tp(bty, xar_env_kw(env), env, stbl, None));
        let recv = xar_sw_wrap_recv(xar_sw_render_expr(m_expr, env, stbl));
        let ks = xar_sw_render_expr(k_expr, env, stbl);
        let base = concat(recv, "[", ks, "]");
        if ((rty == "Any") || (rty == "Any?")) {
            base
        } else if (al_truthy(&(opt)) || al_truthy(&(is_opt_ty))) {
            concat("(", base, " as? ", rty, ")")
        } else {
            concat("(", base, " as! ", rty, ")")
        }
    }
}

/// Render a typed Swift record `get-or` read preserving presence semantics for optional nullable fields, or `nil`.
pub fn xar_t15_sw_record_get_or(m_expr: Val, k_expr: Val, d_expr: Val, env: Val, stbl: Val) -> Val {
    let fld = xar_t15_sk_record_field_for(m_expr, k_expr, env, stbl);
    if fld.is_none() {
        None
    } else {
        let fty = xar_t15_record_field_type(fld);
        let is_opt_ty = xar_ty_opt_p(fty);
        let bty = (if al_truthy(&(is_opt_ty)) { head(tail(fty)) } else { fty });
        let rty = xar_strip_blk_cmts(xar_sw_render_type_tp(bty, xar_env_kw(env), env, stbl, None));
        let recv = xar_sw_wrap_recv(xar_sw_render_expr(m_expr, env, stbl));
        let ks = xar_sw_render_expr(k_expr, env, stbl);
        let ds = xar_sw_render_expr(d_expr, env, stbl);
        if ((rty == "Any") || (rty == "Any?")) {
            None
        } else if al_truthy(&(is_opt_ty)) {
            concat("(", recv, ".index(forKey: ", ks, ") != nil ? (", recv, "[", ks, "] as? ", rty, ") : ", ds, ")")
        } else {
            concat("(", recv, "[", ks, "] as? ", rty, " ?? ", ds, ")")
        }
    }
}

/// Build the Swift witness type name (`Convert_i64_str` concrete, `ConvertPairStr` parameterized) with optional module prefix.
// local
fn xar_t15_sw_witness_name(trait_: Val, patterns: Val, is_param: bool, decl_p: bool, method: Val, env: Val, stbl: Val) -> String {
    let kw = xar_env_kw(env);
    let bare_tr = string_to_symbol(xar_key_base(trait_.to_string()));
    let tqual = xar_sw_lookup_pascal(trait_.to_string(), env, stbl, kw);
    let raw = xar_t15_witness_raw(bare_tr, patterns);
    let (mpfx0, bare) = xar_t15_sk_split_qual(tqual);
    let mpfx = (if al_truthy(&(decl_p)) { "" } else { (if (mpfx0.len() > 0) { mpfx0 } else { xar_t15_sk_method_mod_pfx(method, "swift", env, kw) }) });
    if al_truthy(&(is_param)) {
        concat(mpfx, xar_sw_pascal_ident(raw, kw))
    } else {
        let plen = xar_label_ident(bare_tr.to_string()).len();
        let suf = if (plen < raw.len()) {
            (&raw[plen..raw.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        } else {
            ""
        };
        concat(mpfx, bare, suf)
    }
}

/// Render a Swift concrete or generic witness type expression (`Convert_i64_str` or `ConvertPairStr<Int64, String>`).
// local
fn xar_t15_sw_witness_type(trait_: Val, patterns: Val, impl_types: Val, method: Val, env: Val, stbl: Val) -> String {
    let base = xar_t15_sw_witness_name(trait_, patterns, pairp(impl_types), None, method, env, stbl);
    if pairp(impl_types) {
        let targs = xar_sw_render_type_list(impl_types, xar_env_kw(env), env, stbl, None, None);
        concat(base, "<", string_join(targs, ", "), ">")
    } else {
        base
    }
}

/// Match a projection's owning trait and arguments against active Swift witness constraints in `stbl`.
// local
fn xar_t15_sw_match_witness(wlist: Val, owner: String, proj_args: Val, exact_only: Val) -> Val {
    if (!pairp(wlist)) {
        None
    } else {
        let w = head(wlist);
        let wkey = al_at(w, 1);
        let same_tr = ((wkey == owner) || (xar_key_base(wkey) == xar_key_base(owner)));
        if (al_truthy(&(same_tr)) &&
            ((!al_truthy(&(exact_only))) || al_truthy(&(xar_t15_sk_ty_eq_p(al_at(w, 2), proj_args))))) {
            al_at(w, 0)
        } else {
            xar_t15_sw_match_witness(tail(wlist), owner, proj_args, exact_only)
        }
    }
}

/// Render a Wave-T15 associated type projection in Swift (`Elem` inside its protocol, `W.Elem` in generic scope).
pub fn xar_t15_sw_render_projection(ty: Val, kw: Val, env: Val, stbl: Val, eff_tp: Val) -> String {
    let alow = xar_key_base(string_downcase(head(ty).to_string()));
    let apas = xar_sw_pascal_ident(xar_key_base(head(ty).to_string()), kw);
    if ((!eff_tp.is_none()) && eff_tp.contains_key(alow)) {
        eff_tp.get(alow)
    } else {
        let owner = xar_t15_projection_trait(ty, stbl);
        let okey = (if owner.is_none() { "" } else { string_downcase(owner.to_string()) });
        let wlist = (if stbl.is_none() { None } else { stbl.get("__sw_t15_wlist") });
        let hit = al_or(
            xar_t15_sw_match_witness(wlist, okey, tail(ty), true),
            || xar_t15_sw_match_witness(wlist, okey, tail(ty), None)
        );
        if (!hit.is_none()) {
            concat(hit, ".", apas)
        } else {
            xar_t15_projection_param(ty)
        }
    }
}

/// Emit `associatedtype` lines for a Swift T15 protocol's own type parameters.
// local
fn xar_t15_sw_tp_assoc_lines(tvars: Val, lvl: i64, acc: Val) -> String {
    if (!pairp(tvars)) {
        bytes_concat(reverse(acc))
    } else {
        xar_t15_sw_tp_assoc_lines(tail(tvars), lvl, cons(concat(xar_sw_indent(lvl), "associatedtype ", head(tvars), "\n"), acc))
    }
}

/// Emit `associatedtype` lines (with optional protocol bounds) for a trait's `(:type ...)` entries.
// local
fn xar_t15_sw_assoc_lines(assocs: Val, lvl: i64, env: Val, stbl: Val, kw: Val, acc: Val) -> String {
    if (!pairp(assocs)) {
        bytes_concat(reverse(acc))
    } else {
        let a = head(assocs);
        let aname = xar_sw_pascal_ident(head(tail(a)).to_string(), kw);
        let bs = xar_map_list(
            tail(tail(a)),
            (|b| {
                xar_sw_lookup_pascal(b.to_string(), env, stbl, kw)
            })
        );
        let bsuf = (if bs.is_none() { "" } else { concat(": ", string_join(bs, " & ")) });
        xar_t15_sw_assoc_lines(tail(assocs), lvl, env, stbl, kw, cons(concat(xar_sw_indent(lvl), "associatedtype ", aname, bsuf, "\n"), acc))
    }
}

/// Register a trait's associated type names in `tpset` so bare `Elem` resolves inside protocol method signatures.
// local
fn xar_t15_sw_bind_assocs_tp(assocs: Val, kw: Val, tpset: Val) -> HashMap<Val, Val> {
    if (!pairp(assocs)) {
        tpset
    } else {
        let nm = head(tail(head(assocs))).to_string();
        let apas = xar_sw_pascal_ident(nm, kw);
        xar_t15_sw_bind_assocs_tp(tail(assocs), kw, map_put(tpset, string_downcase(nm), apas))
    }
}

/// Render `static func` requirement lines for a Swift T15 witness protocol.
// local
fn xar_t15_sw_trait_methods(ms: Val, lvl: i64, env: Val, stbl: Val, kw: Val, tpset: Val, acc: Val) -> String {
    if ms.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let (mraw, params, has_ret, ret) = xar_trait_method_parts(head(ms));
        let (pn, pt, _hr, _pr, _uq, _e2) = xar_sw_bind_params(params, None, env, stbl);
        let rty = (if al_truthy(&(has_ret)) { xar_sw_render_type_tp(ret, kw, env, stbl, tpset) } else { "Any" });
        xar_t15_sw_trait_methods(tail(ms), lvl, env, stbl, kw, tpset, cons(
            concat(xar_sw_indent(lvl), "static func ", xar_sw_sanitize_ident(mraw, kw), "(", xar_sw_fmt_fn_params(pn, pt, None, None), ") -> ", rty, "\n"),
            acc
        ))
    }
}

/// Render a multi-parameter or associated-type `(trait ...)` as a Swift witness `protocol`.
pub fn xar_t15_sw_render_trait(f: Val, lvl: i64, env: Val, stbl: Val) -> String {
    let (traw, _tv) = xar_trait_hdr(f);
    let kw = xar_env_kw(env);
    let pad = xar_sw_indent(lvl);
    let tname = xar_sw_lookup_pascal(traw, env, stbl, kw);
    let tps = xar_tparam_strs(xar_t15_trait_params(f), None);
    let assocs = xar_t15_assocs(f);
    let scmt = xar_t15_sk_supers_cmt(xar_trait_supers(f), pad);
    let (tvars, tpset0) = xar_disambig_tparams(tps, kw, true);
    let tpset = xar_t15_sw_bind_assocs_tp(assocs, kw, (if tpset0.is_none() { HashMap::new() } else { tpset0 }));
    let stbl_tp = xar_stbl_with_tpset(stbl, tpset);
    let blvl = al_wrap((lvl + 1));
    concat(scmt, pad, "protocol ", tname, " {\n", xar_t15_sw_tp_assoc_lines(tvars, blvl, None), xar_t15_sw_assoc_lines(assocs, blvl, env, stbl, kw, None), xar_t15_sw_trait_methods(xar_trait_methods(f), blvl, env, stbl_tp, kw, tpset, None), pad, "}\n\n")
}

/// Keep only non-T15 protocol bounds for Swift generic witness struct constraints (`A: Show`).
// local
fn xar_t15_sw_filter_proto_bounds(bs: Val, env: Val, stbl: Val, kw: Val, acc: Val) -> Val {
    if (!pairp(bs)) {
        reverse(acc)
    } else {
        let braw = head(bs).to_string();
        let tf = xar_trait_form_of(xar_resolve_trait_key_env(braw, env, stbl), stbl);
        xar_t15_sw_filter_proto_bounds(tail(bs), env, stbl, kw, if ((!tf.is_none()) && al_truthy(&(xar_t15_trait_p(tf)))) {
            acc
        } else {
            cons(xar_sw_lookup_pascal(braw, env, stbl, kw), acc)
        })
    }
}

/// Build disambiguated Swift generic parameter declarations for a parameterized witness `struct`.
// local
fn xar_t15_sw_impl_tparams_loop(cs: Val, taken: Val, kw: Val, env: Val, stbl: Val, acc_d: Val, acc_tp: Val) -> Val {
    if (!pairp(cs)) {
        (reverse(acc_d), acc_tp)
    } else {
        let c = head(cs);
        let low = string_downcase(xar_t15_sk_cons_sym(c).to_string());
        let base = xar_sw_pascal_ident(low, kw);
        let tv = (if taken.contains_key(base) { xar_tparam_fresh(base, 2, taken) } else { base });
        let bs = if (pairp(c) && pairp(tail(c))) {
            xar_t15_sw_filter_proto_bounds(tail(c), env, stbl, kw, None)
        } else {
            None
        };
        let decl = (if bs.is_none() { tv } else { concat(tv, ": ", string_join(bs, " & ")) });
        xar_t15_sw_impl_tparams_loop(tail(cs), map_put(taken, tv, true), kw, env, stbl, cons(decl, acc_d), map_put(acc_tp, low, tv))
    }
}

/// Emit `typealias Name = Type` lines pairing protocol associatedtype names with impl types.
// local
fn xar_t15_sw_typealias_lines(anames: Val, tys: Val, lvl: i64, kw: Val, env: Val, stbl: Val, tpset: Val, acc: Val) -> String {
    if ((!pairp(anames)) || (!pairp(tys))) {
        bytes_concat(reverse(acc))
    } else {
        let rhs = xar_sw_render_type_tp(head(tys), kw, env, stbl, tpset);
        xar_t15_sw_typealias_lines(tail(anames), tail(tys), lvl, kw, env, stbl, tpset, cons(concat(xar_sw_indent(lvl), "typealias ", head(anames), " = ", rhs, "\n"), acc))
    }
}

/// Emit `typealias Elem = Type` lines for an impl's `(:type Name T)` bindings.
// local
fn xar_t15_sw_assoc_bindings(assocs: Val, lvl: i64, kw: Val, env: Val, stbl: Val, tpset: Val, acc: Val) -> String {
    if (!pairp(assocs)) {
        bytes_concat(reverse(acc))
    } else {
        let a = head(assocs);
        let aname = xar_sw_pascal_ident(head(tail(a)).to_string(), kw);
        let rhs = xar_sw_render_type_tp(nth(2, a), kw, env, stbl, tpset);
        xar_t15_sw_assoc_bindings(tail(assocs), lvl, kw, env, stbl, tpset, cons(concat(xar_sw_indent(lvl), "typealias ", aname, " = ", rhs, "\n"), acc))
    }
}

/// Render each method of a Swift T15 witness `enum`/`struct` as a `static func`.
// local
fn xar_t15_sw_impl_methods(ds: Val, lvl: i64, env: Val, stbl: Val, acc: Val) -> String {
    if (!pairp(ds)) {
        xar_t15_sk_trim_trail_nl(bytes_concat(reverse(acc)))
    } else {
        xar_t15_sw_impl_methods(tail(ds), lvl, env, stbl, cons(xar_sw_render_defun_env(head(ds), "pub", lvl, true, env, stbl), acc))
    }
}

/// Render a Wave-T15 `(impl ...)` as a Swift witness `enum` (concrete) or generic `struct` (parameterized).
pub fn xar_t15_sw_render_impl(f: Val, lvl: i64, env: Val, stbl: Val) -> String {
    let kw = xar_env_kw(env);
    let pad = xar_sw_indent(lvl);
    let trait_sym = xar_t15_impl_trait(f);
    let tname = xar_sw_lookup_pascal(trait_sym.to_string(), env, stbl, kw);
    let tf = xar_trait_form_of(xar_resolve_trait_key_env(trait_sym.to_string(), env, stbl), stbl);
    let impl_tys = xar_t15_impl_types(f);
    let cons_list = xar_impl_cons(f);
    let is_param = pairp(cons_list);
    let wname = xar_t15_sw_witness_name(trait_sym, impl_tys, is_param, true, None, env, stbl);
    let tf_tps = (if tf.is_none() { None } else { xar_tparam_strs(xar_t15_trait_params(tf), None) });
    let assocs = xar_t15_sk_ordered_assocs(tf, xar_t15_assocs(f));
    let blvl = al_wrap((lvl + 1));
    let (proto_tvs, _ptm) = xar_disambig_tparams(tf_tps, kw, true);
    let taken0 = xar_t15_sk_str_set(xar_append_fast(
        proto_tvs,
        xar_map_list(
            assocs,
            (|a| {
                xar_sw_pascal_ident(head(tail(a)).to_string(), kw)
            })
        )
    ), HashMap::new());
    let (idecls, impl_tp) = if al_truthy(&(is_param)) {
    xar_t15_sw_impl_tparams_loop(cons_list, taken0, kw, env, stbl, None, HashMap::new())
} else {
    (None, None)
};
    let tdecl = (if idecls.is_none() { "" } else { concat("<", string_join(idecls, ", "), ">") });
    let kw_decl = (if al_truthy(&(is_param)) { "struct " } else { "enum " });
    let stbl_im = xar_stbl_with_tpset(stbl, impl_tp);
    concat(pad, kw_decl, wname, tdecl, ": ", tname, " {\n", xar_t15_sw_typealias_lines(proto_tvs, impl_tys, blvl, kw, env, stbl_im, impl_tp, None), xar_t15_sw_assoc_bindings(assocs, blvl, kw, env, stbl_im, impl_tp, None), xar_t15_sw_impl_methods(xar_impl_members(f), blvl, env, stbl_im, None), pad, "}\n\n")
}

/// Build `W.A == A`, `W.B == B` Swift `where` equalities pairing a protocol's associatedtypes with constraint args.
// local
fn xar_t15_sw_where_trait_eqs(wname: String, proto_tvs: Val, cargs: Val, kw: Val, env: Val, stbl: Val, tpset: Val, acc: Val) -> Val {
    if ((!pairp(proto_tvs)) || (!pairp(cargs))) {
        reverse(acc)
    } else {
        let rhs = xar_sw_render_type_tp(head(cargs), kw, env, stbl, tpset);
        xar_t15_sw_where_trait_eqs(wname, tail(proto_tvs), tail(cargs), kw, env, stbl, tpset, cons(concat(wname, ".", head(proto_tvs), " == ", rhs), acc))
    }
}

/// Walk `:where` trait constraints to synthesize Swift witness type/value parameters, `where` clauses, and lookup tables.
// local
fn xar_t15_sw_prep_where_loop(cs: Val, wi: i64, nw: i64, taken_t: Val, taken_v: Val, tpset: Val, env: Val, stbl: Val, wtps: Val, wps: Val, wcls: Val, dmap: Val, wlist: Val) -> Val {
    if (!pairp(cs)) {
        (reverse(wtps), reverse(wps), reverse(wcls), dmap, reverse(wlist))
    } else {
        let c = head(cs);
        if al_eq(head(c), sym("=")) {
            xar_t15_sw_prep_where_loop(tail(cs), wi, nw, taken_t, taken_v, tpset, env, stbl, wtps, wps, wcls, dmap, wlist)
        } else {
            let kw = xar_env_kw(env);
            let traw = head(c).to_string();
            let pname = xar_sw_lookup_pascal(traw, env, stbl, kw);
            let tkey = xar_resolve_trait_key_env(traw, env, stbl);
            let tf = xar_trait_form_of(tkey, stbl);
            let wty = xar_t15_sk_fresh_w("W", wi, nw, taken_t);
            let wval = xar_t15_sk_fresh_w("w", wi, nw, taken_v);
            let tf_tps = (if tf.is_none() { None } else { xar_tparam_strs(xar_t15_trait_params(tf), None) });
            let (proto_tvs, _ptm) = xar_disambig_tparams(tf_tps, kw, true);
            let eqs = xar_t15_sw_where_trait_eqs(wty, proto_tvs, tail(c), kw, env, stbl, tpset, None);
            let wcls2 = xar_rev_append(eqs, wcls);
            let dmap2 = map_put(dmap, concat("__xar_w", wi.to_string()), vec![wty, wval]);
            let wlist2 = cons(vec![wty, tkey, tail(c)], wlist);
            xar_t15_sw_prep_where_loop(tail(cs), al_wrap((wi + 1)), nw, map_put(taken_t, wty, true), map_put(taken_v, wval, true), tpset, env, stbl, cons(concat(wty, ": ", pname), wtps), cons(concat("_ ", wval, ": ", wty, ".Type"), wps), wcls2, dmap2, wlist2)
        }
    }
}

/// Append rendered `(= proj target)` equalities (`W.Elem == Int64`) to a Swift `where` clause list.
// local
fn xar_t15_sw_eq_clauses(eqs: Val, kw: Val, env: Val, stbl: Val, tpset: Val, acc: Val) -> Val {
    if (!pairp(eqs)) {
        reverse(acc)
    } else {
        let p = head(eqs);
        let ls = xar_sw_render_type_tp(head(p), kw, env, stbl, tpset);
        let rs = xar_sw_render_type_tp(tail(p), kw, env, stbl, tpset);
        xar_t15_sw_eq_clauses(tail(eqs), kw, env, stbl, tpset, cons(concat(ls, " == ", rs), acc))
    }
}

/// Prepare Swift `:where` witness generics, leading witness parameters, `where` clause suffix, and scoped `stbl`.
pub fn xar_t15_sw_prep_where(where_cs: Val, tvars: Val, raw_params: Val, tpset: Val, env: Val, stbl: Val) -> Val {
    if where_cs.is_none() {
        (tvars, None, "", stbl)
    } else {
        let nw = xar_t15_sk_count_where_traits(where_cs, 0);
        let taken_t = xar_t15_sk_str_set(tvars, HashMap::new());
        let taken_v = xar_t15_sk_raw_param_set(raw_params, HashMap::new());
        let (wtps, wps, wcls0, dmap, wlist) = xar_t15_sw_prep_where_loop(where_cs, 0, nw, taken_t, taken_v, tpset, env, stbl, None, None, None, HashMap::new(), None);
        let stbl_w = map_put(map_put(stbl, "__sw_t15_dict_map", dmap), "__sw_t15_wlist", wlist);
        let eqs = xar_t15_sk_collect_eqs(where_cs, None);
        let eq_cls = xar_t15_sw_eq_clauses(eqs, xar_env_kw(env), env, stbl_w, tpset, None);
        let all_cls = xar_append_fast(wcls0, eq_cls);
        let wstr = (if all_cls.is_none() { "" } else { concat(" where ", string_join(all_cls, ", ")) });
        (xar_append_fast(tvars, wtps), wps, wstr, stbl_w)
    }
}

/// Render a Wave-T15 static or scoped witness method call in Swift (`Convert_i64_str.convert(x)` or `W.convert(x)`).
pub fn xar_t15_sw_render_call(args: Val, env: Val, stbl: Val) -> String {
    if (!(pairp(args) && pairp(tail(args)))) {
        "nil"
    } else {
        let info = head(args);
        let method = head(tail(args));
        let cargs = xar_sw_render_expr_list(tail(tail(args)), env, stbl, None);
        let kw = xar_env_kw(env);
        let mname = xar_sw_sanitize_ident(xar_key_base(method.to_string()), kw);
        let dict_2 = nth(4, info);
        let dmap = (if stbl.is_none() { None } else { stbl.get("__sw_t15_dict_map") });
        let recv = if (!dict_2.is_none()) {
            {
                let hit = (if dmap.is_none() { None } else { dmap.get(dict_2.to_string()) });
                if (!hit.is_none()) {
                    al_at(hit, 0)
                } else {
                    xar_sw_pascal_ident(dict_2.to_string(), kw)
                }
            }
        } else {
            xar_t15_sw_witness_type(nth(0, info), nth(1, info), nth(3, info), method, env, stbl)
        };
        xar_fmt_delim(concat(recv, ".", mname, "("), ")", cargs, "    ", None, 96)
    }
}

/// Render one Swift witness metatype argument (`Convert_i64_str.self`, `SeqList<Int64>.self`, or scoped `w`).
// local
fn xar_t15_sw_witness_arg(wi: Val, fn_: Val, env: Val, stbl: Val) -> String {
    let dict_2 = nth(4, wi);
    let dmap = (if stbl.is_none() { None } else { stbl.get("__sw_t15_dict_map") });
    if (!dict_2.is_none()) {
        let hit = (if dmap.is_none() { None } else { dmap.get(dict_2.to_string()) });
        if (!hit.is_none()) {
            al_at(hit, 1)
        } else {
            xar_sw_sanitize_ident(dict_2.to_string(), xar_env_kw(env))
        }
    } else {
        concat(xar_t15_sw_witness_type(nth(0, wi), nth(1, wi), nth(3, wi), fn_, env, stbl), ".self")
    }
}

/// Render a call to a Swift constrained generic injecting witness metatype arguments before user arguments.
pub fn xar_t15_sw_render_generic_call(args: Val, env: Val, stbl: Val) -> String {
    if (!(pairp(args) && pairp(tail(args)))) {
        "nil"
    } else {
        let fn_ = head(args);
        let infos = head(tail(args));
        let wargs = xar_map_list(
            infos,
            (|wi| {
                xar_t15_sw_witness_arg(wi, fn_, env, stbl)
            })
        );
        let uargs = xar_sw_render_expr_list(tail(tail(args)), env, stbl, None);
        let fname = xar_sw_env_lookup(fn_.to_string(), env, stbl);
        xar_fmt_delim(concat(fname, "("), ")", xar_append_fast(wargs, uargs), "    ", None, 96)
    }
}

/// ---- Kotlin Wave-T15 Support ----
/// Check whether an expression is a Kotlin `Int`-returning length call needing `.toLong()` in `Long` return position.
pub fn xar_t15_kt_len_call_p(expr: Val) -> bool {
    if pairp(expr) {
        if symbolp(head(expr)) {
            if (xar_proper_list_len(tail(expr)) == 1) {
                {
                    let hn = head(expr).to_string();
                    (
                        (hn == "len") ||
                        (
                            (hn == "string-length") ||
                            (
                                (hn == "vec-len") ||
                                (
                                    (hn == "map-len") ||
                                    (
                                        (hn == "length") ||
                                        (
                                            (hn == "i64-vec-len") ||
                                            (
                                                (hn == "f64-vec-len") ||
                                                ((hn == "i32-vec-len") || ((hn == "f32-vec-len") || (hn == "u8-vec-len")))
                                            )
                                        )
                                    )
                                )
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

/// Render a typed Kotlin record field read (`(c[":host"] as String)` or `(c[":timeout"] as? Long)`), or `nil`.
pub fn xar_t15_kt_record_get(m_expr: Val, k_expr: Val, env: Val, stbl: Val) -> Val {
    let fld = xar_t15_sk_record_field_for(m_expr, k_expr, env, stbl);
    if fld.is_none() {
        None
    } else {
        let opt = xar_t15_record_optional_p(fld);
        let fty = xar_t15_record_field_type(fld);
        let is_opt_ty = xar_ty_opt_p(fty);
        let bty = (if al_truthy(&(is_opt_ty)) { head(tail(fty)) } else { fty });
        let rty = xar_strip_blk_cmts(xar_kt_render_type_tp(bty, xar_env_kw(env), env, stbl, None));
        let recv = xar_kt_wrap_recv(xar_kt_render_expr(m_expr, env, stbl));
        let ks = xar_kt_render_expr(k_expr, env, stbl);
        let base = concat(recv, "[", ks, "]");
        if ((rty == "Any") || (rty == "Any?")) {
            base
        } else if (al_truthy(&(opt)) || al_truthy(&(is_opt_ty))) {
            concat("(", base, " as? ", rty, ")")
        } else {
            concat("(", base, " as ", rty, ")")
        }
    }
}

/// Render a typed Kotlin record `get-or` read preserving presence semantics for optional fields, or `nil`.
pub fn xar_t15_kt_record_get_or(m_expr: Val, k_expr: Val, d_expr: Val, env: Val, stbl: Val) -> Val {
    let fld = xar_t15_sk_record_field_for(m_expr, k_expr, env, stbl);
    if fld.is_none() {
        None
    } else {
        let fty = xar_t15_record_field_type(fld);
        let is_opt_ty = xar_ty_opt_p(fty);
        let bty = (if al_truthy(&(is_opt_ty)) { head(tail(fty)) } else { fty });
        let rty = xar_strip_blk_cmts(xar_kt_render_type_tp(bty, xar_env_kw(env), env, stbl, None));
        let recv = xar_kt_wrap_recv(xar_kt_render_expr(m_expr, env, stbl));
        let ks = xar_kt_render_expr(k_expr, env, stbl);
        let ds = xar_kt_render_expr(d_expr, env, stbl);
        if ((rty == "Any") || (rty == "Any?")) {
            None
        } else if al_truthy(&(is_opt_ty)) {
            concat("(if (", recv, ".containsKey(", ks, ")) (", recv, "[", ks, "] as? ", rty, ") else ", ds, ")")
        } else {
            concat("(if (", recv, ".containsKey(", ks, ")) (", recv, "[", ks, "] as ", rty, ") else ", ds, ")")
        }
    }
}

/// Build the Kotlin witness type name (`ConvertI64Str`, `ConvertPairStr`, `SeqList`) with optional module prefix.
// local
fn xar_t15_kt_witness_name(trait_: Val, patterns: Val, decl_p: bool, method: Val, env: Val, stbl: Val) -> String {
    let kw = xar_env_kw(env);
    let bare_tr = string_to_symbol(xar_key_base(trait_.to_string()));
    let tqual = xar_kt_lookup_pascal(trait_.to_string(), env, stbl, kw);
    let raw = xar_t15_witness_raw(bare_tr, patterns);
    let (mpfx0, _bare) = xar_t15_sk_split_qual(tqual);
    let mpfx = (if al_truthy(&(decl_p)) { "" } else { (if (mpfx0.len() > 0) { mpfx0 } else { xar_t15_sk_method_mod_pfx(method, "kotlin", env, kw) }) });
    concat(mpfx, xar_kt_pascal_ident(raw, kw))
}

/// Render a Kotlin witness expression (`ConvertI64Str`, `SeqList<Long>()`, or scoped `w`).
// local
fn xar_t15_kt_witness_expr(wi: Val, method: Val, env: Val, stbl: Val) -> String {
    let dict_2 = nth(4, wi);
    let kw = xar_env_kw(env);
    let dmap = (if stbl.is_none() { None } else { stbl.get("__kt_t15_dict_map") });
    if (!dict_2.is_none()) {
        let hit = (if dmap.is_none() { None } else { dmap.get(dict_2.to_string()) });
        if (!hit.is_none()) {
            hit
        } else {
            xar_kt_sanitize_ident(dict_2.to_string(), kw)
        }
    } else {
        let base = xar_t15_kt_witness_name(nth(0, wi), nth(1, wi), None, method, env, stbl);
        let ity = nth(3, wi);
        if pairp(ity) {
            let targs = xar_kt_render_type_list(ity, kw, env, stbl, None, None);
            concat(base, "<", string_join(targs, ", "), ">()")
        } else {
            base
        }
    }
}

/// Render a Wave-T15 associated type projection in Kotlin (`Elem` inside interface, target on `=`, else `ElemC`).
pub fn xar_t15_kt_render_projection(ty: Val, kw: Val, env: Val, stbl: Val, eff_tp: Val) -> String {
    let alow = xar_key_base(string_downcase(head(ty).to_string()));
    if ((!eff_tp.is_none()) && eff_tp.contains_key(alow)) {
        eff_tp.get(alow)
    } else {
        let eqs = (if stbl.is_none() { None } else { stbl.get("__kt_t15_eqs") });
        let hit = (if eqs.is_none() { None } else { xar_t15_sk_find_eq(ty, eqs) });
        if (!hit.is_none()) {
            xar_kt_render_type_tp(hit, kw, env, stbl, eff_tp)
        } else {
            xar_t15_projection_param(ty)
        }
    }
}

/// Format a comment noting any bounds declared on a trait's `(:type ...)` entries for Kotlin.
// local
fn xar_t15_kt_assoc_bounds_cmt(assocs: Val, pad: String, acc: Val) -> String {
    if (!pairp(assocs)) {
        bytes_concat(reverse(acc))
    } else {
        let a = head(assocs);
        let bs = tail(tail(a));
        xar_t15_kt_assoc_bounds_cmt(tail(assocs), pad, if bs.is_none() {
            acc
        } else {
            cons(
                concat(pad, "// assoc ", xar_sanitize_comment(head(tail(a)).to_string(), None), ": ", xar_sanitize_comment(
                    string_join(
                        xar_map_list(
                            bs,
                            (|b| {
                                b.to_string()
                            })
                        ),
                        ", "
                    ),
                    None
                ), "\n"),
                acc
            )
        })
    }
}

/// Render a multi-parameter or associated-type `(trait ...)` as a Kotlin `interface<A, B, Elem>`.
pub fn xar_t15_kt_render_trait(f: Val, lvl: i64, env: Val, stbl: Val) -> String {
    let (traw, _tv) = xar_trait_hdr(f);
    let kw = xar_env_kw(env);
    let pad = xar_kt_indent(lvl);
    let tname = xar_kt_lookup_pascal(traw, env, stbl, kw);
    let tps = xar_tparam_strs(xar_t15_trait_params(f), None);
    let assocs = xar_t15_assocs(f);
    let atps = xar_map_list(
        assocs,
        (|a| {
            string_downcase(head(tail(a)).to_string())
        })
    );
    let scmt = xar_t15_sk_supers_cmt(xar_trait_supers(f), pad);
    let acmt = xar_t15_kt_assoc_bounds_cmt(assocs, pad, None);
    let (tvars, tpset) = xar_disambig_tparams(xar_append_fast(tps, atps), kw, true);
    let stbl_tp = xar_stbl_with_tpset(stbl, tpset);
    let tdecl = (if tvars.is_none() { "" } else { concat("<", string_join(tvars, ", "), ">") });
    concat(scmt, acmt, pad, "interface ", tname, tdecl, " {\n", xar_kt_trait_methods(xar_trait_methods(f), al_wrap((lvl + 1)), env, stbl_tp, kw, tpset, None), pad, "}\n\n")
}

/// Render each method of a Kotlin T15 witness `object`/`class` as an `override fun`.
// local
fn xar_t15_kt_impl_methods(ds: Val, lvl: i64, env: Val, stbl: Val, acc: Val) -> String {
    if (!pairp(ds)) {
        xar_t15_sk_trim_trail_nl(bytes_concat(reverse(acc)))
    } else {
        xar_t15_kt_impl_methods(tail(ds), lvl, env, stbl, cons(xar_kt_render_defun_env(head(ds), "override", lvl, env, stbl), acc))
    }
}

/// Render a Wave-T15 `(impl ...)` as a Kotlin `object` (concrete) or generic `class` (parameterized).
pub fn xar_t15_kt_render_impl(f: Val, lvl: i64, env: Val, stbl: Val) -> String {
    let kw = xar_env_kw(env);
    let pad = xar_kt_indent(lvl);
    let trait_sym = xar_t15_impl_trait(f);
    let tname = xar_kt_lookup_pascal(trait_sym.to_string(), env, stbl, kw);
    let tf = xar_trait_form_of(xar_resolve_trait_key_env(trait_sym.to_string(), env, stbl), stbl);
    let impl_tys = xar_t15_impl_types(f);
    let cons_list = xar_impl_cons(f);
    let is_param = pairp(cons_list);
    let wname = xar_t15_kt_witness_name(trait_sym, impl_tys, true, None, env, stbl);
    let assocs = xar_t15_sk_ordered_assocs(tf, xar_t15_assocs(f));
    let atys = xar_map_list(
        assocs,
        (|a| {
            nth(2, a)
        })
    );
    let raw_tps = if al_truthy(&(is_param)) {
        xar_tparam_strs(xar_map_list(cons_list, xar_t15_sk_cons_sym), None)
    } else {
        None
    };
    let (tvars, impl_tp) = xar_disambig_tparams(raw_tps, kw, true);
    let stbl_im = xar_stbl_with_tpset(stbl, impl_tp);
    let iargs = xar_kt_render_type_list(xar_append_fast(impl_tys, atys), kw, env, stbl_im, impl_tp, None);
    let tdecl = (if tvars.is_none() { "" } else { concat("<", string_join(tvars, ", "), ">") });
    let rcmt = if al_truthy(&(is_param)) {
        xar_t15_sk_requires_cmt(cons_list, (if impl_tp.is_none() { HashMap::new() } else { impl_tp }), pad)
    } else {
        ""
    };
    let kw_decl = (if al_truthy(&(is_param)) { "class " } else { "object " });
    concat(rcmt, pad, kw_decl, wname, tdecl, " : ", tname, "<", string_join(iargs, ", "), "> {\n", xar_t15_kt_impl_methods(xar_impl_members(f), al_wrap((lvl + 1)), env, stbl_im, None), pad, "}\n\n")
}

/// Render a constraint's associated type arguments for Kotlin, adding unresolved projections as synthetic type params.
// local
fn xar_t15_kt_constraint_assocs(assocs: Val, cargs: Val, eqs: Val, taken_t: Val, kw: Val, env: Val, stbl: Val, tpset: Val, acc_args: Val, acc_extra: Val) -> Val {
    if (!pairp(assocs)) {
        (reverse(acc_args), reverse(acc_extra), taken_t)
    } else {
        let asym = head(tail(head(assocs)));
        let proj = cons(asym, cargs);
        let eq_hit = xar_t15_sk_find_eq(proj, eqs);
        if (!eq_hit.is_none()) {
            let ts = xar_kt_render_type_tp(eq_hit, kw, env, stbl, tpset);
            xar_t15_kt_constraint_assocs(tail(assocs), cargs, eqs, taken_t, kw, env, stbl, tpset, cons(ts, acc_args), acc_extra)
        } else {
            let sp = xar_t15_projection_param(proj);
            let add_p = (!taken_t.contains_key(sp));
            xar_t15_kt_constraint_assocs(tail(assocs), cargs, eqs, map_put(taken_t, sp, true), kw, env, stbl, tpset, cons(sp, acc_args), (if al_truthy(&(add_p)) { cons(sp, acc_extra) } else { acc_extra }))
        }
    }
}

/// Walk `:where` trait constraints to synthesize Kotlin dictionary parameters, synthetic projection type params, and dict map.
// local
fn xar_t15_kt_prep_where_loop(cs: Val, wi: i64, nw: i64, eqs: Val, taken_t: Val, taken_v: Val, tpset: Val, env: Val, stbl: Val, extra_t: Val, wps: Val, dmap: Val) -> Val {
    if (!pairp(cs)) {
        (reverse(extra_t), reverse(wps), dmap)
    } else {
        let c = head(cs);
        if al_eq(head(c), sym("=")) {
            xar_t15_kt_prep_where_loop(tail(cs), wi, nw, eqs, taken_t, taken_v, tpset, env, stbl, extra_t, wps, dmap)
        } else {
            let kw = xar_env_kw(env);
            let traw = head(c).to_string();
            let tname = xar_kt_lookup_pascal(traw, env, stbl, kw);
            let tf = xar_trait_form_of(xar_resolve_trait_key_env(traw, env, stbl), stbl);
            let assocs = (if tf.is_none() { None } else { xar_t15_assocs(tf) });
            let wval = xar_t15_sk_fresh_w("w", wi, nw, taken_v);
            let rargs = xar_kt_render_type_list(tail(c), kw, env, stbl, tpset, None);
            let (aargs, ex2, taken_t2) = xar_t15_kt_constraint_assocs(assocs, tail(c), eqs, taken_t, kw, env, stbl, tpset, None, None);
            let all_args = xar_append_fast(rargs, aargs);
            let wdecl = concat(wval, ": ", tname, "<", string_join(all_args, ", "), ">");
            let dmap2 = map_put(dmap, concat("__xar_w", wi.to_string()), wval);
            xar_t15_kt_prep_where_loop(tail(cs), al_wrap((wi + 1)), nw, eqs, taken_t2, map_put(taken_v, wval, true), tpset, env, stbl, xar_rev_append(ex2, extra_t), cons(wdecl, wps), dmap2)
        }
    }
}

/// Prepare Kotlin `:where` synthetic projection type params, leading dictionary params, and scoped `stbl`.
pub fn xar_t15_kt_prep_where(where_cs: Val, tvars: Val, raw_params: Val, tpset: Val, env: Val, stbl: Val) -> Val {
    if where_cs.is_none() {
        (tvars, None, stbl)
    } else {
        let nw = xar_t15_sk_count_where_traits(where_cs, 0);
        let eqs = xar_t15_sk_collect_eqs(where_cs, None);
        let taken_t = xar_t15_sk_str_set(tvars, HashMap::new());
        let taken_v = xar_t15_sk_raw_param_set(raw_params, HashMap::new());
        let (extra_t, wps, dmap) = xar_t15_kt_prep_where_loop(where_cs, 0, nw, eqs, taken_t, taken_v, tpset, env, stbl, None, None, HashMap::new());
        let stbl_w = map_put(map_put(stbl, "__kt_t15_dict_map", dmap), "__kt_t15_eqs", eqs);
        (xar_append_fast(tvars, extra_t), wps, stbl_w)
    }
}

/// Render a Wave-T15 static or scoped witness method call in Kotlin (`ConvertI64Str.convert(x)` or `w.convert(x)`).
pub fn xar_t15_kt_render_call(args: Val, env: Val, stbl: Val) -> String {
    if (!(pairp(args) && pairp(tail(args)))) {
        "null"
    } else {
        let info = head(args);
        let method = head(tail(args));
        let cargs = xar_kt_render_expr_list(tail(tail(args)), env, stbl, None);
        let mname = xar_kt_sanitize_ident(xar_key_base(method.to_string()), xar_env_kw(env));
        let recv = xar_t15_kt_witness_expr(info, method, env, stbl);
        xar_fmt_delim(concat(recv, ".", mname, "("), ")", cargs, "    ", None, 96)
    }
}

/// Render a call to a Kotlin constrained generic injecting witness arguments before user arguments.
pub fn xar_t15_kt_render_generic_call(args: Val, env: Val, stbl: Val) -> String {
    if (!(pairp(args) && pairp(tail(args)))) {
        "null"
    } else {
        let fn_ = head(args);
        let infos = head(tail(args));
        let wargs = xar_map_list(
            infos,
            (|wi| {
                xar_t15_kt_witness_expr(wi, fn_, env, stbl)
            })
        );
        let uargs = xar_kt_render_expr_list(tail(tail(args)), env, stbl, None);
        let fname = xar_kt_env_lookup(fn_.to_string(), env, stbl);
        xar_fmt_delim(concat(fname, "("), ")", xar_append_fast(wargs, uargs), "    ", None, 96)
    }
}

/// Extract the lowercase identifier stem of one impl pattern position (constructor head or type).
// local
fn xar_t15_pjtr_pat_label(ty: Val) -> String {
    xar_label_ident(string_downcase((if pairp(ty) { head(ty) } else { ty }).to_string()))
}

/// Build a target-cased witness name (`Convert_i64_str`, `Convert_pair_str`, `Seq_list`) preserving
/// module scoping and PascalCase trait spelling across Python, JS, and TypeScript.
pub fn xar_t15_pjtr_witness_name(traw: String, patterns: Val, env: Val, stbl: Val, kw: Val, lang: String) -> String {
    let tkey = xar_resolve_trait_key_env(traw, env, stbl);
    let tmod = xar_trait_key_mod(tkey, stbl);
    let tbase = xar_trait_key_base(tkey, stbl);
    let tname = xar_trait_pascal_in(traw, env, stbl, kw, lang);
    let stem = if ((lang == "ts") && (!tmod.is_none()) && (!(xar_env_curmod(env) == tmod))) {
        {
            let hit = (if stbl.is_none() { None } else { stbl.get(concat("__trait_pascal_", tkey)) });
            let pbase = xar_fix_ident_head(
                (if hit.is_none() { xar_pascal_loop(tbase, 0, tbase.len(), true, None) } else { hit }),
                kw
            );
            xar_fix_ident_head(concat(xar_mod_pascal_pfx(tmod, kw), "__", pbase), kw)
        }
    } else {
        tname
    };
    let psfx = string_join(xar_map_list(patterns, xar_t15_pjtr_pat_label), "_");
    xar_t11_fresh(concat(stem, "_", psfx), stbl)
}

/// Build the lowercase dashed function-name stem for a T15 impl's hoisted member helpers.
// local
fn xar_t15_pjtr_impl_fn_base(tkey: String, imod: Val, patterns: Val) -> String {
    let tmod = xar_key_mod(tkey);
    let tbase = xar_key_base(tkey);
    let tstem = (if (tmod.is_none() || (tmod == imod)) { tbase } else { xar_slash_to_dash(tkey) });
    let psfx = string_join(xar_map_list(patterns, xar_t15_pjtr_pat_label), "-");
    concat(tstem, "-", psfx)
}

/// Extract raw `:super` applications `(Super tp1 ...)` from a trait form, supporting both single
/// `(Super a b)` and list `((Super1 a b) (Super2 b a))` forms.
// local
fn xar_t15_pjtr_trait_supers_loop(xs: Val) -> Val {
    if (!pairp(xs)) {
        None
    } else if (symbolp(head(xs)) && (string_downcase(head(xs).to_string()) == ":super") && pairp(tail(xs))) {
        let s = head(tail(xs));
        if (pairp(s) && pairp(head(s))) {
            s
        } else if pairp(s) {
            vec![s]
        } else {
            None
        }
    } else {
        xar_t15_pjtr_trait_supers_loop(tail(xs))
    }
}

/// Return the list of `:super` trait applications declared on trait form `f`.
// local
fn xar_t15_pjtr_trait_supers(f: Val) -> Val {
    if pairp(tail(tail(f))) {
        xar_t15_pjtr_trait_supers_loop(tail(tail(f)))
    } else {
        None
    }
}

/// Extract the lowercased name of one impl parameter declaration (`a` or `(a Show ...)`).
// local
fn xar_t15_pjtr_impl_tp_low(c: Val) -> String {
    string_downcase((if pairp(c) { head(c) } else { c }).to_string())
}

/// Extract the lowercased constraint list of one impl parameter declaration (`nil` for bare `a`).
// local
fn xar_t15_pjtr_impl_tp_bounds(c: Val) -> Val {
    if pairp(c) {
        xar_map_list(
            tail(c),
            (|b| {
                string_downcase(b.to_string())
            })
        )
    } else {
        None
    }
}

/// Build `(values tvars bounds stbl-ip tpset)` for a T15 parameterized impl, handling bare and
/// constrained type variables uniformly.
// local
fn xar_t15_pjtr_impl_tparams(f: Val, stbl: Val, kw: Val) -> Val {
    let cs = xar_impl_cons(f);
    let tvars = xar_map_list(
        cs,
        (|c| {
            xar_pascal_ident(xar_t15_pjtr_impl_tp_low(c), kw)
        })
    );
    let bounds = xar_map_list(cs, xar_t15_pjtr_impl_tp_bounds);
    let tpset = xar_t15_pjtr_tpset_from_zip(xar_map_list(cs, xar_t15_pjtr_impl_tp_low), tvars, HashMap::new());
    (tvars, bounds, (if cs.is_none() { stbl } else { xar_stbl_with_tpset(stbl, tpset) }), tpset)
}

/// Insert paired lowercase keys and rendered type names into a `tpset` map.
// local
fn xar_t15_pjtr_tpset_from_zip(ks: Val, vs: Val, m: Val) -> Val {
    if ((!pairp(ks)) || (!pairp(vs))) {
        m
    } else {
        xar_t15_pjtr_tpset_from_zip(tail(ks), tail(vs), map_put(m, head(ks), head(vs)))
    }
}

/// Strip shorthand bounds from impl constraint entries so TS impl member functions stay assignable
/// to unconstrained generic factory signatures.
// local
fn xar_t15_pjtr_bare_cons(cs: Val) -> Val {
    xar_map_list(
        cs,
        (|c| {
            if pairp(c) {
                head(c)
            } else {
                c
            }
        })
    )
}

/// Rename a T15 impl's member functions under a collision-free tuple stem so sibling impls and user defs never collide.
// local
fn xar_t15_pjtr_renamed_members(f: Val, tkey: String, cm: Val, lang: String, kw: Val, stbl: Val) -> Val {
    let base = xar_t15_pjtr_impl_fn_base(tkey, cm, xar_t15_impl_types(f));
    let cs0 = xar_impl_cons(f);
    let cs = (if (lang == "ts") { xar_t15_pjtr_bare_cons(cs0) } else { cs0 });
    xar_map_list(
        xar_impl_members(f),
        (|d| {
            let raw = concat(base, "-", string_downcase(xar_impl_member_name(d)));
            let fnm = xar_impl_fn_name_for(raw, cm, cm, lang, kw);
            let safe = xar_t11_fresh(fnm, stbl);
            xar_impl_member_rename((if (safe == fnm) { base } else { concat(base, "-xat") }), d, cs)
        })
    )
}

/// Build the collision-free rendered helper function names corresponding to a T15 impl's members.
// local
fn xar_t15_pjtr_member_names(f: Val, tkey: String, env: Val, lang: String, kw: Val, stbl: Val) -> XarStrlist {
    let cm = (if env.is_none() { None } else { xar_env_curmod(env) });
    let base = xar_t15_pjtr_impl_fn_base(tkey, cm, xar_t15_impl_types(f));
    xar_map_list(
        xar_impl_members(f),
        (|d| {
            let mlow = string_downcase(xar_impl_member_name(d));
            let fnm = xar_impl_fn_name_for(concat(base, "-", mlow), cm, cm, lang, kw);
            let safe = xar_t11_fresh(fnm, stbl);
            if (safe == fnm) {
                fnm
            } else {
                xar_impl_fn_name_for(concat(base, "-xat-", mlow), cm, cm, lang, kw)
            }
        })
    )
}

/// Build the scoped `tpset` and rendered parameter/associated-type lists for a T15 trait body.
// local
fn xar_t15_pjtr_trait_scope(raw_tps: Val, assocs: Val, lang: String, kw: Val) -> Val {
    let is_rs = (lang == "rust");
    let tp_lows = xar_map_list(
        raw_tps,
        (|s| {
            string_downcase(s.to_string())
        })
    );
    let tvars = if (al_truthy(&(is_rs)) && pairp(tp_lows)) {
        cons(
            "Self",
            xar_map_list(
                tail(tp_lows),
                (|s| {
                    xar_pascal_ident(s, kw)
                })
            )
        )
    } else {
        xar_map_list(
            tp_lows,
            (|s| {
                xar_pascal_ident(s, kw)
            })
        )
    };
    let a_lows = xar_map_list(
        assocs,
        (|a| {
            string_downcase(head(tail(a)).to_string())
        })
    );
    let avars = xar_map_list(
        a_lows,
        (|s| {
            xar_pascal_ident(s, kw)
        })
    );
    let a_vals = if al_truthy(&(is_rs)) {
        xar_map_list(
            avars,
            (|v| {
                concat("Self::", v)
            })
        )
    } else {
        avars
    };
    let m0 = xar_t15_pjtr_tpset_from_zip(tp_lows, tvars, HashMap::new());
    let m1 = xar_t15_pjtr_tpset_from_zip(a_lows, a_vals, m0);
    (tvars, avars, m1)
}

/// Render one supertrait application `(Super a b)` for Python (`Super[A, B]`) or JS/TS (`Super<A, B>`).
// local
fn xar_t15_pjtr_render_super_app(sup: Val, env: Val, stbl_tp: Val, kw: Val, lang: String) -> String {
    let sname = xar_trait_pascal_in(head(sup).to_string(), env, stbl_tp, kw, lang);
    let args = xar_render_type_list_in(tail(sup), lang, kw, env, stbl_tp, None);
    let op = (if (lang == "py") { "[" } else { "<" });
    let cl = (if (lang == "py") { "]" } else { ">" });
    if args.is_none() {
        sname
    } else {
        concat(sname, op, string_join(args, ", "), cl)
    }
}

/// Partition Rust supertrait applications into `Self`-headed trait superbounds and `where` predicates.
// local
fn xar_t15_pjtr_rust_supers(sups: Val, env: Val, stbl_tp: Val, kw: Val, self_acc: Val, where_acc: Val) -> Val {
    if (!pairp(sups)) {
        (reverse(self_acc), reverse(where_acc))
    } else {
        let sup = head(sups);
        let sname = xar_trait_pascal_in(head(sup).to_string(), env, stbl_tp, kw, "rust");
        let args = xar_render_type_list_in(tail(sup), "rust", kw, env, stbl_tp, None);
        let a0 = (if pairp(args) { head(args) } else { "Self" });
        let arest = (if pairp(args) { tail(args) } else { None });
        let tapp = (if arest.is_none() { sname } else { concat(sname, "<", string_join(arest, ", "), ">") });
        if (a0 == "Self") {
            xar_t15_pjtr_rust_supers(tail(sups), env, stbl_tp, kw, cons(tapp, self_acc), where_acc)
        } else {
            xar_t15_pjtr_rust_supers(tail(sups), env, stbl_tp, kw, self_acc, cons(concat(a0, ": ", tapp), where_acc))
        }
    }
}

/// Filter TS supertrait applications to distinct base trait names so conflicting same-trait extends
/// (like `Bijection` extending both `Convert<A, B>` and `Convert<B, A>`) stay valid under `tsc`.
// local
fn xar_t15_pjtr_ts_distinct_supers(sups: Val, seen: Val, acc: Val) -> Val {
    if (!pairp(sups)) {
        reverse(acc)
    } else {
        let k = string_downcase(head(head(sups)).to_string());
        if seen.contains_key(k) {
            xar_t15_pjtr_ts_distinct_supers(tail(sups), seen, acc)
        } else {
            xar_t15_pjtr_ts_distinct_supers(tail(sups), map_put(seen, k, true), cons(head(sups), acc))
        }
    }
}

/// Render Rust `type Elem;` or `type Elem: Show + Eq;` items for a trait's associated types.
// local
fn xar_t15_pjtr_rust_assoc_decls(assocs: Val, env: Val, stbl: Val, kw: Val, acc: Val) -> String {
    if (!pairp(assocs)) {
        bytes_concat(reverse(acc))
    } else {
        let a = head(assocs);
        let aname = xar_pascal_ident(string_downcase(head(tail(a)).to_string()), kw);
        let bnds = xar_map_list(
            tail(tail(a)),
            (|b| {
                xar_trait_pascal_in(b.to_string(), env, stbl, kw, "rust")
            })
        );
        let line = concat("    type ", aname, (if bnds.is_none() { "" } else { concat(": ", string_join(bnds, " + ")) }), ";\n");
        xar_t15_pjtr_rust_assoc_decls(tail(assocs), env, stbl, kw, cons(line, acc))
    }
}

/// Format TypeScript trait type parameters with `= unknown` defaults on trailing associated types.
// local
fn xar_t15_pjtr_ts_trait_tparams(tvars: Val, avars: Val) -> String {
    let all = xar_append_fast(
        tvars,
        xar_map_list(
            avars,
            (|v| {
                concat(v, " = unknown")
            })
        )
    );
    if all.is_none() {
        ""
    } else {
        concat("<", string_join(all, ", "), ">")
    }
}

/// Render a Wave-T15 multi-parameter or associated-type trait across Python, JS, TypeScript, and Rust.
pub fn xar_t15_pjtr_trait(f: Val, env: Val, stbl: Val, lang: String) -> String {
    let kw = xar_env_kw(env);
    let traw = head(head(tail(f))).to_string();
    let tname = xar_trait_pascal_in(traw, env, stbl, kw, lang);
    let raw_tps = xar_t15_trait_params(f);
    let assocs = xar_t15_assocs(f);
    let ms = xar_trait_methods(f);
    let sups = xar_t15_pjtr_trait_supers(f);
    let note = xar_sanitize_comment(xar_trait_note(tname), true);
    let (tvars, avars, tpset) = xar_t15_pjtr_trait_scope(raw_tps, assocs, lang, kw);
    let stbl_tp = xar_stbl_with_tpset(stbl, tpset);
    let tp0_low = (if pairp(raw_tps) { string_downcase(head(raw_tps).to_string()) } else { "" });
    let body = xar_pjtr_m_trait_methods(ms, tp0_low, env, stbl_tp, lang, kw, None);
    let all_tvs = xar_append_fast(tvars, avars);
    if (lang == "py") {
        let sup_s = xar_map_list(
            sups,
            (|s| {
                xar_t15_pjtr_render_super_app(s, env, stbl_tp, kw, "py")
            })
        );
        let proto = concat("Protocol[", string_join(all_tvs, ", "), "]");
        let bases = string_join(xar_append_fast(sup_s, vec![proto]), ", ");
        concat("# ", note, "\nclass ", tname, "(", bases, "):\n", (if (body.len() == 0) { "    pass\n" } else { body }), "\n")
    } else if (lang == "js") {
        let sup_lines = bytes_concat(
            xar_map_list(
                sups,
                (|s| {
                    let sn = xar_trait_pascal_in(head(s).to_string(), env, stbl_tp, kw, "js");
                    let sa = xar_t15_pjtr_render_super_app(s, env, stbl_tp, kw, "js");
                    concat(" * @see ", sn, " supertrait: every ", tname, " impl also implements ", xar_sanitize_comment(sa, true), "\n")
                })
            )
        );
        concat("/**\n * ", note, "\n", (if all_tvs.is_none() { "" } else { concat(" * @template ", string_join(all_tvs, ", "), "\n") }), " * @typedef {Object} ", tname, "\n", sup_lines, body, " */\n\n")
    } else if (lang == "ts") {
        let uniq_sups = xar_t15_pjtr_ts_distinct_supers(sups, HashMap::new(), None);
        let ext_s = if uniq_sups.is_none() {
            ""
        } else {
            concat(" extends ", string_join(
                xar_map_list(
                    uniq_sups,
                    (|s| {
                        xar_t15_pjtr_render_super_app(s, env, stbl_tp, kw, "ts")
                    })
                ),
                ", "
            ))
        };
        concat("/** ", note, " */\nexport interface ", tname, xar_t15_pjtr_ts_trait_tparams(tvars, avars), ext_s, " {\n", body, "}\n\n")
    } else {
        let (rs_sups, rs_wheres) = xar_t15_pjtr_rust_supers(sups, env, stbl_tp, kw, None, None);
        let rtps = (if pairp(tvars) { tail(tvars) } else { None });
        let tgen = (if rtps.is_none() { "" } else { concat("<", string_join(rtps, ", "), ">") });
        let sup_p = (if rs_sups.is_none() { "" } else { concat(": ", string_join(rs_sups, " + ")) });
        let wh_p = (if rs_wheres.is_none() { "" } else { concat(" where ", string_join(rs_wheres, ", ")) });
        let adecls = xar_t15_pjtr_rust_assoc_decls(assocs, env, stbl_tp, kw, None);
        concat("// ", note, "\npub trait ", tname, tgen, sup_p, wh_p, " {\n", adecls, body, "}\n\n")
    }
}

/// Order an impl's associated-type bindings to match its trait's declaration order when available.
// local
fn xar_t15_pjtr_ordered_assocs(f: Val, tf: Val) -> Val {
    let iassocs = xar_t15_assocs(f);
    if tf.is_none() {
        iassocs
    } else {
        let tassocs = xar_t15_assocs(tf);
        xar_filter(
            xar_map_list(
                tassocs,
                (|ta| {
                    let want = string_downcase(head(tail(ta)).to_string());
                    head(xar_filter(
                        iassocs,
                        (|ia| {
                            (string_downcase(head(tail(ia)).to_string()) == want)
                        })
                    ))
                })
            ),
            (|x| {
                (!x.is_none())
            })
        )
    }
}

/// Render Rust `type Name = Ty;` associated-type bindings inside an `impl` block.
// local
fn xar_t15_pjtr_rust_assoc_impls(assocs: Val, env: Val, stbl: Val, kw: Val, acc: Val) -> String {
    if (!pairp(assocs)) {
        bytes_concat(reverse(acc))
    } else {
        let a = head(assocs);
        let aname = xar_pascal_ident(string_downcase(head(tail(a)).to_string()), kw);
        let ty_s = xar_render_type_in(nth(2, a), "rust", kw, env, xar_stbl_rust_dyn(stbl, "rust"));
        xar_t15_pjtr_rust_assoc_impls(tail(assocs), env, stbl, kw, cons(concat("    type ", aname, " = ", ty_s, ";\n"), acc))
    }
}

/// Render the type-argument list of a T15 impl's trait annotation (target types plus assoc bindings).
// local
fn xar_t15_pjtr_impl_targs(patterns: Val, assocs: Val, env: Val, stbl_ip: Val, kw: Val, lang: String) -> XarStrlist {
    let st = xar_stbl_rust_dyn(stbl_ip, lang);
    let tlist = xar_render_type_list_in(patterns, lang, kw, env, st, None);
    let alist = xar_map_list(
        assocs,
        (|a| {
            xar_render_type_in(nth(2, a), lang, kw, env, st)
        })
    );
    xar_append_fast(tlist, alist)
}

/// Format the human-readable comment header describing a T15 impl's full target tuple.
// local
fn xar_t15_pjtr_impl_note(tname: String, patterns: Val) -> String {
    xar_sanitize_comment(
        concat("Alien impl (", tname, " ", string_join(
            xar_map_list(
                patterns,
                (|p| {
                    format_sexp(p)
                })
            ),
            " "
        ), ")"),
        true
    )
}

/// Render a Wave-T15 impl declaration across Python, JS, TypeScript, and Rust without legacy
/// unary forwarders.
pub fn xar_t15_pjtr_impl(f: Val, env: Val, stbl: Val, lang: String) -> String {
    let kw = xar_env_kw(env);
    let cm = xar_env_curmod(env);
    let traw = xar_t15_impl_trait(f).to_string();
    let patterns = xar_t15_impl_types(f);
    let tkey = xar_resolve_trait_key_env(traw, env, stbl);
    let tf = xar_trait_form_of(tkey, stbl);
    let has_trait = (!tf.is_none());
    let tname = xar_trait_pascal_in(traw, env, stbl, kw, lang);
    let label = xar_t15_pjtr_witness_name(traw, patterns, env, stbl, kw, lang);
    let ds = xar_impl_members(f);
    let renamed = xar_t15_pjtr_renamed_members(f, tkey, cm, lang, kw, stbl);
    let nms = xar_t15_pjtr_member_names(f, tkey, env, lang, kw, stbl);
    let tbl = xar_impl_member_table(ds, nms, lang, kw, None);
    let assocs = xar_t15_pjtr_ordered_assocs(f, tf);
    let note = xar_t15_pjtr_impl_note(tname, patterns);
    let (tvars, bounds, stbl_ip, _tpset) = xar_t15_pjtr_impl_tparams(f, stbl, kw);
    let targs = xar_t15_pjtr_impl_targs(patterns, assocs, env, stbl_ip, kw, lang);
    let targs_s = string_join(targs, ", ");
    let cnote = if ((!tvars.is_none()) && al_truthy(&(xar_any_bounds_p(bounds)))) {
        concat(" requires ", xar_bounds_note_in(tvars, bounds, env, stbl, kw, lang, None))
    } else {
        ""
    };
    if (lang == "py") {
        let bodies = xar_render_impl_bodies(renamed, env, stbl, "py", None);
        let hdr = if tvars.is_none() {
            concat("class ", label, (if al_truthy(&(has_trait)) { concat("(", tname, "[", targs_s, "])") } else { "" }), ":\n")
        } else {
            concat("class ", label, xar_py_tgen(tvars, bounds, env, stbl, kw, None), ":\n")
        };
        concat(bodies, "# ", note, cnote, "\n", hdr, (if tbl.is_none() { "    pass\n" } else { xar_impl_py_binds(tbl, None) }), "\n")
    } else if (lang == "js") {
        let bodies = xar_render_impl_bodies(renamed, env, stbl, "js", None);
        let obj = concat("Object.freeze({", (if tbl.is_none() { "" } else { concat(" ", xar_impl_obj_entries(tbl, None), " ") }), "})");
        if tvars.is_none() {
            concat(bodies, "/** ", note, " @type {", tname, "<", xar_sanitize_comment(targs_s, true), ">} */\n", "const ", label, " = ", obj, ";\n\n")
        } else {
            concat(bodies, "/** ", note, xar_sanitize_comment(cnote, true), " @template ", string_join(tvars, ", "), " @returns {", tname, "<", xar_sanitize_comment(targs_s, true), ">} */\n", "const ", label, " = () => ", obj, ";\n\n")
        }
    } else if (lang == "ts") {
        let bodies = xar_render_impl_bodies(renamed, env, stbl, "ts", None);
        let ents = (if tbl.is_none() { "" } else { concat(" ", xar_impl_obj_entries(tbl, None), " ") });
        let tann = (if al_truthy(&(has_trait)) { concat(": ", tname, "<", targs_s, ">") } else { "" });
        if tvars.is_none() {
            concat(bodies, "/** ", note, " */\nexport const ", label, tann, " = {", ents, "};\n\n")
        } else {
            concat(bodies, "/** ", note, xar_sanitize_comment(cnote, true), " */\nexport const ", label, " = <", string_join(tvars, ", "), ">()", tann, " => ({", ents, "});\n\n")
        }
    } else if al_truthy(&(has_trait)) {
        let st_d = xar_stbl_rust_dyn(stbl_ip, "rust");
        let self_ty = xar_render_type_in(head(patterns), "rust", kw, env, st_d);
        let rest_tys = xar_render_type_list_in(tail(patterns), "rust", kw, env, st_d, None);
        let tapp = (if rest_tys.is_none() { tname } else { concat(tname, "<", string_join(rest_tys, ", "), ">") });
        let aitems = xar_t15_pjtr_rust_assoc_impls(assocs, env, stbl_ip, kw, None);
        let cs = xar_impl_cons(f);
        let st_m = if cs.is_none() {
            stbl
        } else {
            map_put((if stbl.is_none() { HashMap::new() } else { stbl }), "__outer_tparams", cs)
        };
        let mitems = xar_render_impl_rust_items(ds, env, st_m, None);
        concat("// ", note, "\nimpl", xar_br_tgen(tvars, bounds, env, stbl, kw, "rust", None), " ", tapp, " for ", self_ty, " {\n", aitems, xar_trim_trailing_blank(mitems), "}\n\n")
    } else {
        concat("// ", note, " (trait ", tname, " not declared in this unit)\n", xar_render_impl_bodies(renamed, env, stbl, "rust", None))
    }
}

/// Split raw `:where` constraints into trait constraints `(Trait T...)` and equality constraints
/// `(= (Assoc T...) Target)`.
// local
fn xar_t15_pjtr_split_where_cs(cs: Val, tr_acc: Val, eq_acc: Val) -> Val {
    if (!pairp(cs)) {
        (reverse(tr_acc), reverse(eq_acc))
    } else {
        let c = head(cs);
        if (pairp(c) && al_eq(head(c), sym("="))) {
            xar_t15_pjtr_split_where_cs(tail(cs), tr_acc, cons(c, eq_acc))
        } else {
            xar_t15_pjtr_split_where_cs(tail(cs), cons(c, tr_acc), eq_acc)
        }
    }
}

/// Look up an explicit `(= proj Target)` equality constraint matching projection `proj`, or `nil`.
// local
fn xar_t15_pjtr_find_eq(proj: Val, eq_cs: Val) -> Val {
    if (!pairp(eq_cs)) {
        None
    } else if (head(tail(head(eq_cs))) == proj) {
        nth(2, head(eq_cs))
    } else {
        xar_t15_pjtr_find_eq(proj, tail(eq_cs))
    }
}

/// Compute rendered associated-type arguments and synthetic type parameters for one `:where` trait
/// constraint `(Trait T1 ... Tn)` in Py/JS/TS.
// local
fn xar_t15_pjtr_dict_assocs(assocs: Val, cargs: Val, eq_cs: Val, env: Val, stbl: Val, kw: Val, lang: String, arg_acc: Val, synth_acc: Val) -> Val {
    if (!pairp(assocs)) {
        (reverse(arg_acc), reverse(synth_acc))
    } else {
        let aname = head(tail(head(assocs)));
        let proj = cons(aname, cargs);
        let eqty = xar_t15_pjtr_find_eq(proj, eq_cs);
        if al_truthy(&(eqty)) {
            xar_t15_pjtr_dict_assocs(tail(assocs), cargs, eq_cs, env, stbl, kw, lang, cons(xar_render_type_in(eqty, lang, kw, env, stbl), arg_acc), synth_acc)
        } else {
            let synth = xar_t15_projection_param(proj);
            xar_t15_pjtr_dict_assocs(tail(assocs), cargs, eq_cs, env, stbl, kw, lang, cons(synth, arg_acc), cons(synth, synth_acc))
        }
    }
}

/// Append elements of `xs` into `acc` only when not already present, preserving order.
// local
fn xar_t15_pjtr_dedup_add(xs: Val, acc: Val) -> Val {
    if (!pairp(xs)) {
        acc
    } else {
        xar_t15_pjtr_dedup_add(tail(xs), if al_truthy(&(xar_str_in_list_p(head(xs), acc))) {
            acc
        } else {
            xar_append_fast(acc, vec![head(xs)])
        })
    }
}

/// Build dictionary parameters `(__xar_w0 ...)` and synthetic projection type variables for `:where`
/// trait constraints on Py, JS, and TS.
// local
fn xar_t15_pjtr_where_dicts(tr_cs: Val, eq_cs: Val, idx: i64, env: Val, stbl: Val, kw: Val, lang: String, p_acc: Val, doc_acc: Val, synth_acc: Val) -> Val {
    if (!pairp(tr_cs)) {
        (reverse(p_acc), reverse(doc_acc), synth_acc)
    } else {
        let c = head(tr_cs);
        let traw = head(c).to_string();
        let tkey = xar_resolve_trait_key_env(traw, env, stbl);
        let tf = xar_trait_form_of(tkey, stbl);
        let tname = xar_trait_pascal_in(traw, env, stbl, kw, lang);
        let cargs = tail(c);
        let targs = xar_render_type_list_in(cargs, lang, kw, env, stbl, None);
        let assocs = (if tf.is_none() { None } else { xar_t15_assocs(tf) });
        let wname = concat("__xar_w", idx.to_string());
        let (aargs, synths) = xar_t15_pjtr_dict_assocs(assocs, cargs, eq_cs, env, stbl, kw, lang, None, None);
        let all_args = xar_append_fast(targs, aargs);
        let op = (if (lang == "py") { "[" } else { "<" });
        let cl = (if (lang == "py") { "]" } else { ">" });
        let dty = (if all_args.is_none() { tname } else { concat(tname, op, string_join(all_args, ", "), cl) });
        let param = (if (lang == "js") { wname } else { concat(wname, ": ", dty) });
        let doc = concat("@param {", dty, "} ", wname);
        xar_t15_pjtr_where_dicts(tail(tr_cs), eq_cs, al_wrap((idx + 1)), env, stbl, kw, lang, cons(param, p_acc), cons(doc, doc_acc), xar_t15_pjtr_dedup_add(synths, synth_acc))
    }
}

/// Build Rust `Elem = i64` equality bindings belonging to trait constraint `(Tr T1 ... Tn)`.
// local
fn xar_t15_pjtr_rust_eq_binds(assocs: Val, cargs: Val, eq_cs: Val, env: Val, stbl: Val, kw: Val, acc: Val) -> Val {
    if (!pairp(assocs)) {
        reverse(acc)
    } else {
        let aname = head(tail(head(assocs)));
        let eqty = xar_t15_pjtr_find_eq(cons(aname, cargs), eq_cs);
        xar_t15_pjtr_rust_eq_binds(tail(assocs), cargs, eq_cs, env, stbl, kw, if al_truthy(&(eqty)) {
            cons(
                concat(xar_pascal_ident(string_downcase(aname.to_string()), kw), " = ", xar_render_type_in(eqty, "rust", kw, env, xar_stbl_rust_dyn(stbl, "rust"))),
                acc
            )
        } else {
            acc
        })
    }
}

/// Build the Rust ` where ...` clause for `:where` trait and associated-type equality constraints.
// local
fn xar_t15_pjtr_rust_where(tr_cs: Val, eq_cs: Val, env: Val, stbl: Val, kw: Val, tpset: Val, acc: Val) -> String {
    if (!pairp(tr_cs)) {
        if acc.is_none() {
            ""
        } else {
            concat(" where ", string_join(reverse(acc), ", "))
        }
    } else {
        let c = head(tr_cs);
        let traw = head(c).to_string();
        let tkey = xar_resolve_trait_key_env(traw, env, stbl);
        let tf = xar_trait_form_of(tkey, stbl);
        let tname = xar_trait_pascal_in(traw, env, stbl, kw, "rust");
        let cargs = tail(c);
        let st_d = xar_stbl_rust_dyn(stbl, "rust");
        let a0_raw = head(cargs);
        let a0 = xar_render_type_in(a0_raw, "rust", kw, env, st_d);
        let is_tv = (
            symbolp(a0_raw) &&
            ((!tpset.is_none()) && tpset.contains_key(string_downcase(a0_raw.to_string())))
        );
        let rest_tys = xar_render_type_list_in(tail(cargs), "rust", kw, env, st_d, None);
        let eq_binds = if tf.is_none() {
            None
        } else {
            xar_t15_pjtr_rust_eq_binds(xar_t15_assocs(tf), cargs, eq_cs, env, stbl, kw, None)
        };
        let targs = xar_append_fast(rest_tys, eq_binds);
        let tapp = (if targs.is_none() { tname } else { concat(tname, "<", string_join(targs, ", "), ">") });
        let pred = concat(a0, ": ", tapp, (if al_truthy(&(is_tv)) { " + Clone" } else { "" }));
        xar_t15_pjtr_rust_where(tail(tr_cs), eq_cs, env, stbl, kw, tpset, cons(pred, acc))
    }
}

/// Append synthetic projection type parameters (`ElemC`) to an existing Python or TS generic header.
// local
fn xar_t15_pjtr_append_tgen(tgen: String, synths: Val, lang: String) -> String {
    if synths.is_none() {
        tgen
    } else {
        let op = (if (lang == "py") { "[" } else { "<" });
        let cl = (if (lang == "py") { "]" } else { ">" });
        let extra = string_join(synths, ", ");
        if (tgen.len() == 0) {
            concat(op, extra, cl)
        } else {
            concat((&tgen[0..al_wrap((tgen.len() - 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */), ", ", extra, cl)
        }
    }
}

/// Prepend dictionary parameters `w-ps` before an existing rendered parameter list `pstr`.
pub fn xar_t15_pjtr_prepend_params(w_ps: Val, pstr: String) -> String {
    if w_ps.is_none() {
        pstr
    } else {
        let ws = string_join(w_ps, ", ");
        if (pstr.len() == 0) {
            ws
        } else {
            concat(ws, ", ", pstr)
        }
    }
}

/// Return true when any parameter annotation in `params` uses a `(pair ...)` type.
// local
fn xar_t15_pjtr_params_pair_p(params: Val) -> bool {
    if (!pairp(params)) {
        None
    } else {
        let (_s, has_ty, ty) = xar_split_typed_item(head(params));
        if (al_truthy(&(has_ty)) &&
            pairp(ty) &&
            symbolp(head(ty)) &&
            (string_downcase(head(ty).to_string()) == "pair")) {
            true
        } else {
            xar_t15_pjtr_params_pair_p(tail(params))
        }
    }
}

/// Compute Wave-T15 `:where` additions for `xar-render-defun-env-ex`: updated generic parameter
/// lists, leading dictionary parameters, JS JSDoc tags, Rust `where` clause, and param-typed `stbl`.
pub fn xar_t15_pjtr_defun_where(hdr: Val, params: Val, env: Val, stbl: Val, lang: String, kw: Val, tgen_py: String, tgen_ts: String, tpset: Val) -> Val {
    let wcs = xar_t15_where(hdr);
    let stbl2 = if ((lang == "ts") ||
            (!wcs.is_none()) ||
            ((lang == "rust") && (!stbl.is_none()) && stbl.contains_key("__in_trait_impl")) ||
            al_truthy(&(xar_t15_pjtr_params_pair_p(params)))) {
        xar_stbl_with_param_tys(stbl, params)
    } else {
        stbl
    };
    if wcs.is_none() {
        (tgen_py, tgen_ts, None, None, "", stbl2)
    } else {
        let (tr_cs, eq_cs) = xar_t15_pjtr_split_where_cs(wcs, None, None);
        if (lang == "rust") {
            (tgen_py, tgen_ts, None, None, xar_t15_pjtr_rust_where(tr_cs, eq_cs, env, stbl2, kw, tpset, None), stbl2)
        } else {
            let (w_ps, w_docs, synths) = xar_t15_pjtr_where_dicts(tr_cs, eq_cs, 0, env, stbl2, kw, lang, None, None, None);
            (xar_t15_pjtr_append_tgen(tgen_py, synths, "py"), xar_t15_pjtr_append_tgen(tgen_ts, synths, "ts"), w_ps, if synths.is_none() {
                w_docs
            } else {
                cons(concat("@template ", string_join(synths, ", ")), w_docs)
            }, "", stbl2)
        }
    }
}

/// Render a witness expression for Python, JS, or TS from a 6/7-slot T15 call metadata list.
pub fn xar_t15_pjtr_witness_expr(meta: Val, env: Val, stbl: Val, lang: String) -> String {
    let trait_ = nth(0, meta);
    let patterns = nth(1, meta);
    let impl_types = nth(3, meta);
    let dict_2 = nth(4, meta);
    if (!dict_2.is_none()) {
        dict_2.to_string()
    } else {
        let kw = xar_env_kw(env);
        let wname = xar_t15_pjtr_witness_name(trait_.to_string(), patterns, env, stbl, kw, lang);
        if impl_types.is_none() {
            wname
        } else if (lang == "py") {
            wname
        } else if (lang == "js") {
            concat(wname, "()")
        } else {
            concat(wname, "<", string_join(xar_render_type_list_in(impl_types, "ts", kw, env, stbl, None), ", "), ">()")
        }
    }
}

/// Coerce Rust arguments for a T15 trait method call: `.to_string()` on string literals matching
/// `String`, and `.clone()` only on bare bounded type-parameter identifiers (not projections).
// local
fn xar_t15_pjtr_rust_call_args(raw_args: Val, vals: Val, is_scoped: bool, stbl: Val, acc: Val) -> XarStrlist {
    if (!pairp(vals)) {
        reverse(acc)
    } else {
        let v = head(vals);
        let has_r = pairp(raw_args);
        let r = (if al_truthy(&(has_r)) { head(raw_args) } else { None });
        let rty = (if al_truthy(&(has_r)) { xar_infer_arg_ty(r, stbl) } else { None });
        let tpset = xar_eff_tpset(None, stbl);
        let is_tp = (symbolp(rty) && ((!tpset.is_none()) && tpset.contains_key(string_downcase(rty.to_string()))));
        let out = (if (al_truthy(&(has_r)) && stringp(r)) { concat(v, ".to_string()") } else { (if (al_truthy(&(is_scoped)) &&
            al_truthy(&(xar_ident_like_p(v))) &&
            al_truthy(&(xar_ty_is_fn_p(rty)))) { concat("&", v) } else { (if (al_truthy(&(is_scoped)) && al_truthy(&(xar_ident_like_p(v))) && al_truthy(&(is_tp))) { concat(v, ".clone()") } else { v }) }) });
        xar_t15_pjtr_rust_call_args((if al_truthy(&(has_r)) { tail(raw_args) } else { None }), tail(vals), is_scoped, stbl, cons(out, acc))
    }
}

/// Render `(__xar_t15_call meta method arg...)` as `<Witness>.<method>(...)` in Py/JS/TS or
/// `<SelfTy as Trait<...>>::<method>(...)` in Rust.
pub fn xar_t15_pjtr_call(args: Val, env: Val, stbl: Val, lang: String) -> String {
    let meta = head(args);
    let method = head(tail(args));
    let margs = tail(tail(args));
    let kw = xar_env_kw(env);
    let mnm = xar_sanitize_ident(method.to_string(), lang, kw);
    let vals0 = xar_render_expr_list(margs, env, stbl, lang, None);
    if (lang == "rust") {
        let trait_ = nth(0, meta);
        let tuple_2 = nth(2, meta);
        let is_scoped = (!((nth(4, meta)).is_none()));
        let st_d = xar_stbl_rust_dyn(stbl, "rust");
        let t0 = xar_render_type_in(head(tuple_2), "rust", kw, env, st_d);
        let trest = xar_render_type_list_in(tail(tuple_2), "rust", kw, env, st_d, None);
        let tname = xar_trait_pascal_in(trait_.to_string(), env, stbl, kw, "rust");
        let tapp = (if trest.is_none() { tname } else { concat(tname, "<", string_join(trest, ", "), ">") });
        let vals = xar_t15_pjtr_rust_call_args(margs, vals0, is_scoped, stbl, None);
        xar_fmt_delim(
            concat("<", t0, " as ", tapp, ">::", mnm, "("),
            ")",
            vals,
            xar_lang_unit("rust"),
            None,
            100
        )
    } else {
        let wexpr = xar_t15_pjtr_witness_expr(meta, env, stbl, lang);
        xar_fmt_delim(concat(wexpr, ".", mnm, "("), ")", vals0, xar_lang_unit(lang), None, 100)
    }
}

/// Render `(__xar_t15_generic fn (meta...) arg...)` by injecting resolved witness expressions before
/// the call's original arguments.
pub fn xar_t15_pjtr_generic(args: Val, env: Val, stbl: Val, lang: String) -> String {
    let fn_sym = head(args);
    let infos = head(tail(args));
    let cargs = tail(tail(args));
    let fn_str = xar_env_lookup_in_opt(fn_sym.to_string(), env, stbl, lang, None);
    let wstrs = xar_map_list(
        infos,
        (|m| {
            xar_t15_pjtr_witness_expr(m, env, stbl, lang)
        })
    );
    let astrs = xar_render_expr_list(cargs, env, stbl, lang, None);
    xar_fmt_delim(
        concat(fn_str, "("),
        ")",
        xar_append_fast(wstrs, astrs),
        xar_lang_unit(lang),
        None,
        100
    )
}

/// Resolve a record type or alias to `(sorted-fields open-p row unique)` expanding aliases up to depth 8.
// local
fn xar_t15_pjtr_rec_info(ty: Val, env: Val, stbl: Val) -> Val {
    let rt = (if (al_truthy(&(stbl)) && symbolp(ty)) { xar_expand_ty_alias(ty, env, stbl, 8) } else { ty });
    xar_t15_record_info(rt, env, stbl)
}

/// Seed `:where`-constrained generic function names into `stbl` for Rust string-literal coercion.
pub fn xar_t15_pjtr_seed_rust_stbl(forms: Val, stbl: Val) -> Val {
    xar_t15_pjtr_seed_rust_loop(forms, "", (if stbl.is_none() { HashMap::new() } else { stbl }))
}

/// Walk top-level and module defs recording `__t15_wfn_<k>` for every `:where`-constrained function.
// local
fn xar_t15_pjtr_seed_rust_loop(forms: Val, scope: String, stbl: Val) -> Val {
    if (!pairp(forms)) {
        stbl
    } else {
        let f = head(forms);
        let hn = (if (pairp(f) && symbolp(head(f))) { string_downcase(head(f).to_string()) } else { "" });
        let st2 = (if ((hn == "module") && pairp(tail(f)) && symbolp(head(tail(f)))) { {
            let ns = if (scope == "") {
                string_downcase(head(tail(f)).to_string())
            } else {
                concat(scope, "/", string_downcase(head(tail(f)).to_string()))
            };
            xar_t15_pjtr_seed_rust_loop(tail(tail(f)), ns, stbl)
        } } else { (if ((al_truthy(&(xar_str_eq2(hn, "def", "def-"))) ||
                al_truthy(&(xar_str_eq2(hn, "defun", "defun-local")))) &&
            pairp(tail(tail(f))) &&
            al_truthy(&(xar_fn_hdr_p(head(tail(f))))) &&
            al_truthy(&(xar_t15_where(head(tail(f)))))) { {
            let nm = string_downcase(head(head(tail(f))).to_string());
            let k = (if (scope == "") { nm } else { concat(scope, "/", nm) });
            map_put(stbl, concat("__t15_wfn_", k), true)
        } } else { stbl }) });
        xar_t15_pjtr_seed_rust_loop(tail(forms), scope, st2)
    }
}

/// Return true when `raw-hd` resolves to a `:where`-constrained generic function in `stbl`.
pub fn xar_t15_pjtr_rust_where_fn_p(raw_hd: String, env: Val, stbl: Val) -> bool {
    if stbl.is_none() {
        None
    } else {
        let low = string_downcase(raw_hd);
        let cm = (if env.is_none() { None } else { xar_env_curmod(env) });
        (
            ((!cm.is_none()) && stbl.contains_key(concat("__t15_wfn_", cm, "/", low))) ||
            stbl.contains_key(concat("__t15_wfn_", low))
        )
    }
}

/// Seed function parameter and return type annotations into `stbl` for TypeScript record-type
/// inference across function calls and row-preserving updates.
pub fn xar_t15_pjtr_seed_ts_stbl(forms: Val, stbl: Val) -> Val {
    xar_t15_pjtr_seed_ts_loop(forms, "", (if stbl.is_none() { HashMap::new() } else { stbl }))
}

/// Walk top-level and inline-module definitions to record `__t15_fn_ret_<k>` and `__t15_fn_ps_<k>`.
// local
fn xar_t15_pjtr_seed_ts_loop(forms: Val, scope: String, stbl: Val) -> Val {
    if (!pairp(forms)) {
        stbl
    } else {
        let f = head(forms);
        let hn = (if (pairp(f) && symbolp(head(f))) { string_downcase(head(f).to_string()) } else { "" });
        let st2 = (if ((hn == "module") && pairp(tail(f)) && symbolp(head(tail(f)))) { {
            let ns = if (scope == "") {
                string_downcase(head(tail(f)).to_string())
            } else {
                concat(scope, "/", string_downcase(head(tail(f)).to_string()))
            };
            xar_t15_pjtr_seed_ts_loop(tail(tail(f)), ns, stbl)
        } } else { (if ((al_truthy(&(xar_str_eq2(hn, "def", "def-"))) ||
                al_truthy(&(xar_str_eq2(hn, "defun", "defun-local")))) &&
            pairp(tail(tail(f))) &&
            al_truthy(&(xar_fn_hdr_p(head(tail(f)))))) { {
            let hdr = head(tail(f));
            let nm = string_downcase((if pairp(hdr) { head(hdr) } else { hdr }).to_string());
            let k = (if (scope == "") { nm } else { concat(scope, "/", nm) });
            let ps = xar_map_list(
                xar_strip_rest_marker(nth(2, f), None),
                (|p| {
                    let (_n, _h, ty) = xar_split_typed_item(p);
                    ty
                })
            );
            let rest = tail(tail(tail(f)));
            let rt = if (pairp(rest) && al_eq(head(rest), sym("->")) && pairp(tail(rest))) {
                head(tail(rest))
            } else {
                None
            };
            if al_truthy(&(rt)) {
                map_put(map_put(stbl, concat("__t15_fn_ret_", k), rt), concat("__t15_fn_ps_", k), ps)
            } else {
                stbl
            }
        } } else { stbl }) });
        xar_t15_pjtr_seed_ts_loop(tail(forms), scope, st2)
    }
}

/// Track `let`/`let*`/`par-let` binding types in `stbl` for TypeScript (extending the Rust-only
/// `xar-stbl-let-tys` helper so record-typed locals propagate to `(get ...)` call sites).
pub fn xar_t15_pjtr_let_tys(stbl: Val, bnds: Val, is_star: bool, env: Val, lang: String) -> Val {
    if ((lang == "ts") && (!stbl.is_none())) {
        if al_truthy(&(is_star)) {
            xar_t15_pjtr_letstar_tys_loop(bnds, env, stbl)
        } else {
            let vt = al_map_get_or(stbl, "__cur_var_tys", HashMap::new());
            map_put(stbl, "__cur_var_tys", xar_t15_pjtr_let_tys_loop(bnds, env, stbl, vt))
        }
    } else {
        xar_stbl_let_tys(stbl, bnds, is_star, lang)
    }
}

/// Update `__cur_var_tys` in parallel for TS `let`/`par-let` bindings using record-aware inference.
// local
fn xar_t15_pjtr_let_tys_loop(bnds: Val, env: Val, outer_stbl: Val, acc: Val) -> Val {
    if (!pairp(bnds)) {
        acc
    } else {
        let b = head(bnds);
        let lhs = (if pairp(b) { head(b) } else { b });
        let rhs = (if (pairp(b) && pairp(tail(b))) { head(tail(b)) } else { None });
        let (sym_2, has_ty, ty) = xar_split_let_lhs(lhs);
        let ity = (if al_truthy(&(has_ty)) { ty } else { xar_t15_pjtr_infer_ty(rhs, env, outer_stbl) });
        xar_t15_pjtr_let_tys_loop(tail(bnds), env, outer_stbl, map_put(acc, string_downcase(sym_2.to_string()), ity))
    }
}

/// Update `__cur_var_tys` sequentially for TS `let*` bindings using record-aware inference.
// local
fn xar_t15_pjtr_letstar_tys_loop(bnds: Val, env: Val, stbl: Val) -> Val {
    if (!pairp(bnds)) {
        stbl
    } else {
        let b = head(bnds);
        let lhs = (if pairp(b) { head(b) } else { b });
        let rhs = (if (pairp(b) && pairp(tail(b))) { head(tail(b)) } else { None });
        let (sym_2, has_ty, ty) = xar_split_let_lhs(lhs);
        let ity = (if al_truthy(&(has_ty)) { ty } else { xar_t15_pjtr_infer_ty(rhs, env, stbl) });
        let vt = al_map_get_or(stbl, "__cur_var_tys", HashMap::new());
        let st2 = map_put(stbl, "__cur_var_tys", map_put(vt, string_downcase(sym_2.to_string()), ity));
        xar_t15_pjtr_letstar_tys_loop(tail(bnds), env, st2)
    }
}

/// Track `mv-let`/`bind` binding types in `stbl` for TypeScript alongside Rust.
pub fn xar_t15_pjtr_mvlet_tys(stbl: Val, vars: Val, prod: Val, lang: String) -> Val {
    if ((lang == "ts") && (!stbl.is_none()) && al_truthy(&(xar_proper_list_p(vars)))) {
        let vals = (if (pairp(prod) && symbolp(head(prod)) && (string_downcase(head(prod).to_string()) == "values")) { tail(prod) } else { (if (pairp(vars) && tail(vars).is_none()) { vec![prod] } else { None }) });
        let vt = al_map_get_or(stbl, "__cur_var_tys", HashMap::new());
        map_put(stbl, "__cur_var_tys", xar_stbl_mvlet_tys_loop(vars, vals, stbl, vt))
    } else {
        xar_stbl_mvlet_tys(stbl, vars, prod, lang)
    }
}

/// Track lambda parameter types in `stbl` for TypeScript alongside Rust.
pub fn xar_t15_pjtr_lambda_tys(stbl: Val, params: Val, lang: String) -> Val {
    if ((lang == "ts") && (!stbl.is_none())) {
        xar_stbl_with_param_tys(stbl, params)
    } else {
        xar_stbl_lambda_tys(stbl, params, lang)
    }
}

/// Match a row-polymorphic function return against an actual argument sharing the same row variable.
// local
fn xar_t15_pjtr_row_ret(rty: Val, formal_ps: Val, actual_args: Val, env: Val, stbl: Val) -> Val {
    let rinfo = xar_t15_pjtr_rec_info(rty, env, stbl);
    if (al_truthy(&(rinfo)) && al_truthy(&(nth(2, rinfo)))) {
        let rv = string_downcase((nth(2, rinfo)).to_string());
        xar_t15_pjtr_row_ret_loop(formal_ps, actual_args, rv, rty, env, stbl)
    } else {
        rty
    }
}

/// Scan formal/actual parameter pairs to inherit a concrete record type when row variables match.
// local
fn xar_t15_pjtr_row_ret_loop(fps: Val, args: Val, rv: String, fallback: Val, env: Val, stbl: Val) -> Val {
    if ((!pairp(fps)) || (!pairp(args))) {
        fallback
    } else {
        let pinfo = xar_t15_pjtr_rec_info(head(fps), env, stbl);
        if (al_truthy(&(pinfo)) &&
            al_truthy(&(nth(2, pinfo))) &&
            (string_downcase((nth(2, pinfo)).to_string()) == rv)) {
            let aty = xar_t15_pjtr_infer_ty(head(args), env, stbl);
            if (al_truthy(&(aty)) && al_truthy(&(xar_t15_pjtr_rec_info(aty, env, stbl)))) {
                aty
            } else {
                fallback
            }
        } else {
            xar_t15_pjtr_row_ret_loop(tail(fps), tail(args), rv, fallback, env, stbl)
        }
    }
}

/// Infer the raw Alien type of an expression for TS record accessor dispatch, handling variables,
/// seeded function returns, row-preserving calls, `put`/`del`, nested `get`, and `if`/`progn`.
// local
fn xar_t15_pjtr_infer_ty(e: Val, env: Val, stbl: Val) -> Val {
    if stbl.is_none() {
        None
    } else if (pairp(e) && symbolp(head(e))) {
        let hn = string_downcase(head(e).to_string());
        let args = tail(e);
        if (hn == "__xar_t15_call") {
            nth(5, head(tail(e)))
        } else if ((al_truthy(&(xar_str_eq2(hn, "put", "map-put"))) ||
                al_truthy(&(xar_str_eq2(hn, "del", "map-del")))) &&
            pairp(args)) {
            xar_t15_pjtr_infer_ty(head(args), env, stbl)
        } else if (al_truthy(&(xar_str_eq2(hn, "get", "map-get"))) && pairp(args) && pairp(tail(args))) {
            let mty = xar_t15_pjtr_infer_ty(head(args), env, stbl);
            let info = (if al_truthy(&(mty)) { xar_t15_pjtr_rec_info(mty, env, stbl) } else { None });
            let k = head(tail(args));
            if (al_truthy(&(info)) &&
                pairp(k) &&
                al_eq(head(k), sym("quote")) &&
                pairp(tail(k)) &&
                symbolp(head(tail(k)))) {
                let fld = xar_t15_record_field(info, head(tail(k)));
                if al_truthy(&(fld)) {
                    xar_t15_record_field_type(fld)
                } else {
                    None
                }
            } else {
                None
            }
        } else if ((hn == "if") && pairp(args) && pairp(tail(args))) {
            al_or(
                xar_t15_pjtr_infer_ty(head(tail(args)), env, stbl),
                || if pairp(tail(tail(args))) {
                    xar_t15_pjtr_infer_ty(head(tail(tail(args))), env, stbl)
                } else {
                    None
                }
            )
        } else if ((hn == "progn") && pairp(args)) {
            xar_t15_pjtr_infer_ty(xar_list_last(args), env, stbl)
        } else {
            let cm = (if env.is_none() { None } else { xar_env_curmod(env) });
            let k1 = (if cm.is_none() { hn } else { concat(cm, "/", hn) });
            let rt = al_or(stbl.get(concat("__t15_fn_ret_", k1)), || stbl.get(concat("__t15_fn_ret_", hn)));
            let ps = al_or(stbl.get(concat("__t15_fn_ps_", k1)), || stbl.get(concat("__t15_fn_ps_", hn)));
            if al_truthy(&(rt)) {
                xar_t15_pjtr_row_ret(rt, ps, args, env, stbl)
            } else {
                xar_t15_infer(e, stbl)
            }
        }
    } else {
        xar_t15_infer(e, stbl)
    }
}

/// Deterministic 8-hex FNV-1a hash used to name inline TS record accessors without collisions.
// local
fn xar_t15_pjtr_fnv_loop(s: String, i: i64, n: i64, h: i64) -> i64 {
    if (i >= n) {
        h
    } else {
        xar_t15_pjtr_fnv_loop(s, al_wrap((i + 1)), n, (al_wrap(((h ^ al_at(s, i)) * 16777619)) & 4294967295))
    }
}

/// Format one 4-bit nibble as a lowercase hex digit.
// local
fn xar_t15_pjtr_hex1(d: i64) -> String {
    (&"0123456789abcdef"[d..al_wrap((d + 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
}

/// Convert a 32-bit hash integer into an 8-character lowercase hex string.
// local
fn xar_t15_pjtr_hex8(h: i64, k: i64, acc: Val) -> String {
    if (k <= 0) {
        bytes_concat(acc)
    } else {
        xar_t15_pjtr_hex8((h >> 4), al_wrap((k - 1)), cons(xar_t15_pjtr_hex1((h & 15)), acc))
    }
}

/// Compute an 8-character lowercase hex digest for `s`.
// local
fn xar_t15_pjtr_hash8(s: String) -> String {
    xar_t15_pjtr_hex8(xar_t15_pjtr_fnv_loop(s, 0, s.len(), 2166136261), 8, None)
}

/// Test whether a raw type expression mentions any active generic type variable in `tpset`.
// local
fn xar_t15_pjtr_has_tvar_p(ty: Val, tpset: Val) -> bool {
    if tpset.is_none() {
        None
    } else if symbolp(ty) {
        tpset.contains_key(string_downcase(ty.to_string()))
    } else if pairp(ty) {
        al_or(xar_t15_pjtr_has_tvar_p(head(ty), tpset), || xar_t15_pjtr_has_tvar_p(tail(ty), tpset))
    } else {
        None
    }
}

/// Build the TS typed record accessor descriptor `#(inline-p name rec-ts key-str ret-ts nullable-p)`
/// for a `(get r ':k)` call, or `nil` when `r` is not a statically known record with declared `:k`.
// local
fn xar_t15_pjtr_ts_get_spec(args: Val, env: Val, stbl: Val) -> Val {
    if (!(pairp(args) && pairp(tail(args)))) {
        None
    } else {
        let karg = head(tail(args));
        if (!(pairp(karg) &&
            al_eq(head(karg), sym("quote")) &&
            pairp(tail(karg)) &&
            symbolp(head(tail(karg))) &&
            al_truthy(&(string_eq_at(head(tail(karg)).to_string(), 0, ":"))))) {
            None
        } else {
            let mty = xar_t15_pjtr_infer_ty(head(args), env, stbl);
            let info = (if al_truthy(&(mty)) { xar_t15_pjtr_rec_info(mty, env, stbl) } else { None });
            let ksym = head(tail(karg));
            let fld = (if al_truthy(&(info)) { xar_t15_record_field(info, ksym) } else { None });
            if fld.is_none() {
                None
            } else {
                let kw = xar_env_kw(env);
                let kstr = ksym.to_string();
                let klow = string_downcase(kstr);
                let kstem0 = xar_pascal_ident(
                    (&kstr[1..kstr.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
                    kw
                );
                let kcoll = xar_t15_kstem_coll_p(head(info), klow, kstem0, kw);
                let kstem = if al_truthy(&(kcoll)) {
                    concat(kstem0, "_", (&xar_t15_pjtr_hash8(klow)[0..4] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
                } else {
                    kstem0
                };
                let fty = xar_t15_record_field_type(fld);
                let opt = xar_t15_record_optional_p(fld);
                let is_null = (if al_truthy(&(opt)) { opt } else { xar_ty_opt_p(fty) });
                let rt0 = xar_render_type_in(fty, "ts", kw, env, stbl);
                let ret_ts = if (al_truthy(&(opt)) && (!al_truthy(&(xar_ty_opt_p(fty))))) {
                    if (al_truthy(&(xar_str_contains_p(rt0, "=>"))) && (!al_truthy(&(xar_paren_wrapped_p(rt0))))) {
                        concat("(", rt0, ") | null")
                    } else {
                        concat(rt0, " | null")
                    }
                } else {
                    rt0
                };
                let in_mod = (!xar_env_curmod(env).is_none());
                let rec_ts = if (symbolp(mty) && (!al_truthy(&(in_mod)))) {
                    xar_render_type_in(mty, "ts", kw, env, stbl)
                } else {
                    xar_t15_render_record(mty, "ts", kw, env, stbl, None)
                };
                let tpset = xar_eff_tpset(None, stbl);
                let is_gen = al_or(xar_t15_pjtr_has_tvar_p(fty, tpset), || xar_t15_pjtr_has_tvar_p(mty, tpset));
                let nm0 = if (symbolp(mty) && (!al_truthy(&(in_mod)))) {
                    concat(xar_sanitize_ident(mty.to_string(), "ts", kw), "Get", kstem)
                } else {
                    concat("alRec", xar_t15_pjtr_hash8(concat(rec_ts, "|", klow, "|", ret_ts)), "Get", kstem)
                };
                let nm = xar_t11_fresh(nm0, stbl);
                vec![is_gen, nm, rec_ts, kstr, ret_ts, is_null]
            }
        }
    }
}

/// Render `(car x)` or `(cdr x)` using tuple indexing (`.0`/`.1` in Rust, `[0]`/`[1]` in Py/JS/TS)
/// when `x` is statically typed as `(pair ...)`, preserving legacy `head(...)`/`tail(...)` otherwise.
pub fn xar_t15_pjtr_render_carcdr(hn: String, arg: Val, env: Val, stbl: Val, lang: String) -> String {
    let e = xar_render_expr(arg, env, stbl, lang);
    let ty = xar_infer_arg_ty(arg, stbl);
    let is_pair = (pairp(ty) && (symbolp(head(ty)) && (string_downcase(head(ty).to_string()) == "pair")));
    if (al_truthy(&(is_pair)) && (lang == "rust")) {
        concat(xar_wrap_recv(e), (if (hn == "car") { ".0" } else { ".1" }))
    } else if al_truthy(&(is_pair)) {
        concat(xar_wrap_recv(e), (if (hn == "car") { "[0]" } else { "[1]" }))
    } else {
        concat((if (hn == "car") { "head(" } else { "tail(" }), e, ")")
    }
}

/// Render `(get m k)` / `(map-get m k)` across Python, JS, TypeScript, and Rust: TypeScript routes
/// statically known record reads through typed accessors, and JS/TS normalize missing keys to `null`.
pub fn xar_t15_pjtr_render_get(args: Val, env: Val, stbl: Val, lang: String) -> String {
    let spec = (if (lang == "ts") { xar_t15_pjtr_ts_get_spec(args, env, stbl) } else { None });
    if (!spec.is_none()) {
        let mstr = xar_render_expr(head(args), env, stbl, "ts");
        if al_truthy(&(al_at(spec, 0))) {
            let acc_expr = concat(xar_wrap_recv(mstr), ".get(sym(", xar_escape_str(al_at(spec, 3)), "))");
            if al_truthy(&(al_at(spec, 5))) {
                concat("((", acc_expr, " ?? null) as ", al_at(spec, 4), ")")
            } else {
                concat("(", acc_expr, " as ", al_at(spec, 4), ")")
            }
        } else {
            concat(al_at(spec, 1), "(", mstr, ")")
        }
    } else if al_truthy(&(xar_str_eq2(lang, "js", "ts"))) {
        concat("(", xar_wrap_recv(xar_render_expr(head(args), env, stbl, lang)), ".get(", xar_render_expr(head(tail(args)), env, stbl, lang), ") ?? null)")
    } else {
        concat(xar_wrap_recv(xar_render_expr(head(args), env, stbl, lang)), ".get(", xar_render_expr(head(tail(args)), env, stbl, lang), ")")
    }
}

/// Emit one TypeScript typed record accessor function from its descriptor vector.
// local
fn xar_t15_pjtr_fmt_ts_accessor(spec: Vec<Val>) -> String {
    let nm = al_at(spec, 1);
    let rec_ts = al_at(spec, 2);
    let kstr = al_at(spec, 3);
    let ret_ts = al_at(spec, 4);
    let is_null = al_at(spec, 5);
    let get_e = concat("r.get(sym(", xar_escape_str(kstr), "))");
    let body = if al_truthy(&(is_null)) {
        concat("(", get_e, " ?? null) as ", ret_ts)
    } else {
        concat(get_e, " as ", ret_ts)
    };
    concat("function ", nm, "(r: ", rec_ts, "): ", ret_ts, " {\n  return ", body, ";\n}\n\n")
}

/// Walk a list of expressions collecting deduplicated TS typed record accessor descriptors.
// local
fn xar_t15_pjtr_ts_collect_list(xs: Val, env: Val, stbl: Val, seen: Val, acc: Val) -> Val {
    if (!pairp(xs)) {
        (seen, acc)
    } else {
        let (s1, a1) = xar_t15_pjtr_ts_collect_expr(head(xs), env, stbl, seen, acc);
        xar_t15_pjtr_ts_collect_list(tail(xs), env, stbl, s1, a1)
    }
}

/// Walk `let` / `let*` / `par-let` binding initializers while updating `stbl` identically to rendering.
// local
fn xar_t15_pjtr_ts_collect_let(bnds: Val, is_star: bool, env: Val, outer: Val, cur: Val, seen: Val, acc: Val) -> Val {
    if (!pairp(bnds)) {
        (cur, seen, acc)
    } else {
        let b = head(bnds);
        let rhs = (if (pairp(b) && pairp(tail(b))) { head(tail(b)) } else { None });
        let eval_st = (if al_truthy(&(is_star)) { cur } else { outer });
        let (s1, a1) = xar_t15_pjtr_ts_collect_expr(rhs, env, eval_st, seen, acc);
        let cur2 = xar_t15_pjtr_let_tys(cur, vec![b], true, env, "ts");
        xar_t15_pjtr_ts_collect_let(tail(bnds), is_star, env, outer, cur2, s1, a1)
    }
}

/// Walk `cond` / `case` / `match` clauses collecting TS record accessors from guards and bodies.
// local
fn xar_t15_pjtr_ts_collect_clauses(cls: Val, is_cond: bool, env: Val, stbl: Val, seen: Val, acc: Val) -> Val {
    if (!pairp(cls)) {
        (seen, acc)
    } else {
        let c = head(cls);
        if (!pairp(c)) {
            xar_t15_pjtr_ts_collect_clauses(tail(cls), is_cond, env, stbl, seen, acc)
        } else {
            let (s1, a1) = if al_truthy(&(is_cond)) {
    xar_t15_pjtr_ts_collect_expr(head(c), env, stbl, seen, acc)
} else {
    (seen, acc)
};
            let (s2, a2) = xar_t15_pjtr_ts_collect_list(tail(c), env, stbl, s1, a1);
            xar_t15_pjtr_ts_collect_clauses(tail(cls), is_cond, env, stbl, s2, a2)
        }
    }
}

/// Collect TS record accessor descriptors from one expression AST, matching `xar-t15-pjtr-render-get`.
// local
fn xar_t15_pjtr_ts_collect_expr(e: Val, env: Val, stbl: Val, seen: Val, acc: Val) -> Val {
    if ((!pairp(e)) || (!symbolp(head(e)))) {
        if pairp(e) {
            xar_t15_pjtr_ts_collect_list(e, env, stbl, seen, acc)
        } else {
            (seen, acc)
        }
    } else {
        let hn = string_downcase(head(e).to_string());
        let args = tail(e);
        if al_truthy(&(xar_str_eq2(hn, "quote", "quasiquote"))) {
            (seen, acc)
        } else if (al_truthy(&(xar_str_eq2(hn, "get", "map-get"))) && (xar_proper_list_len(args) == 2)) {
            let spec = xar_t15_pjtr_ts_get_spec(args, env, stbl);
            let add = if al_truthy(&(spec)) {
                ((!(al_truthy(&(al_at(spec, 0))))) && (!(seen.contains_key(al_at(spec, 1)))))
            } else {
                None
            };
            let s1 = (if al_truthy(&(add)) { map_put(seen, al_at(spec, 1), true) } else { seen });
            let a1 = (if al_truthy(&(add)) { cons(spec, acc) } else { acc });
            xar_t15_pjtr_ts_collect_list(args, env, stbl, s1, a1)
        } else if (((hn == "let") || (hn == "let*") || (hn == "par-let")) && pairp(args)) {
            let (st2, s1, a1) = xar_t15_pjtr_ts_collect_let(head(args), (hn == "let*"), env, stbl, stbl, seen, acc);
            xar_t15_pjtr_ts_collect_list(tail(args), env, st2, s1, a1)
        } else if (al_truthy(&(xar_str_eq2(hn, "bind", "mv-let"))) && pairp(args) && pairp(tail(args))) {
            let (s1, a1) = xar_t15_pjtr_ts_collect_expr(head(tail(args)), env, stbl, seen, acc);
            let st2 = xar_t15_pjtr_mvlet_tys(stbl, head(args), head(tail(args)), "ts");
            xar_t15_pjtr_ts_collect_list(tail(tail(args)), env, st2, s1, a1)
        } else if (al_truthy(&(xar_str_eq2(hn, "lambda", "fn"))) && pairp(args)) {
            let st2 = xar_t15_pjtr_lambda_tys(stbl, head(args), "ts");
            xar_t15_pjtr_ts_collect_list(tail(args), env, st2, seen, acc)
        } else if (hn == "cond") {
            xar_t15_pjtr_ts_collect_clauses(args, true, env, stbl, seen, acc)
        } else if (al_truthy(&(xar_str_eq2(hn, "case", "match"))) && pairp(args)) {
            let (s1, a1) = xar_t15_pjtr_ts_collect_expr(head(args), env, stbl, seen, acc);
            xar_t15_pjtr_ts_collect_clauses(tail(args), None, env, stbl, s1, a1)
        } else if (hn == "__xar_t15_call") {
            xar_t15_pjtr_ts_collect_list(tail(tail(args)), env, stbl, seen, acc)
        } else if (hn == "__xar_t15_generic") {
            xar_t15_pjtr_ts_collect_list(tail(tail(args)), env, stbl, seen, acc)
        } else {
            xar_t15_pjtr_ts_collect_list(args, env, stbl, seen, acc)
        }
    }
}

/// Collect TS record accessors from one `def`/`def-`/`defun`/`defun-local` body under its param types.
// local
fn xar_t15_pjtr_ts_collect_def(f: Val, env: Val, stbl: Val, seen: Val, acc: Val) -> Val {
    let (_fs, _fr, tparams0) = xar_split_fn_hdr(head(tail(f)));
    let (tparams, _ev) = xar_partition_tparams(tparams0);
    let (_tvs, tpset) = xar_disambig_tparams(tparams, xar_env_kw(env), None);
    let st1 = xar_stbl_with_param_tys(xar_stbl_with_tpset(stbl, tpset), nth(2, f));
    let rest = tail(tail(tail(f)));
    let body = if (pairp(rest) && al_eq(head(rest), sym("->")) && pairp(tail(rest))) {
        tail(tail(rest))
    } else {
        rest
    };
    xar_t15_pjtr_ts_collect_list(body, env, st1, seen, acc)
}

/// Collect TS record accessors across top-level forms, inline modules, and impl member bodies.
// local
fn xar_t15_pjtr_ts_collect_forms(forms: Val, env: Val, stbl: Val, seen: Val, acc: Val) -> Val {
    if (!pairp(forms)) {
        (seen, acc)
    } else {
        let f = head(forms);
        let hn = (if (pairp(f) && symbolp(head(f))) { string_downcase(head(f).to_string()) } else { "" });
        let (s1, a1) = (if ((hn == "module") && pairp(tail(f)) && symbolp(head(tail(f)))) { {
    let cm = xar_env_curmod(env);
    let nm = string_downcase(head(tail(f)).to_string());
    let nmod = (if cm.is_none() { nm } else { concat(cm, "/", nm) });
    let menv = xar_env_with_mod(env, nmod, xar_env_aliases(env), xar_env_unqual(env));
    xar_t15_pjtr_ts_collect_forms(tail(tail(f)), menv, stbl, seen, acc)
} } else { (if ((al_truthy(&(xar_str_eq2(hn, "def", "def-"))) ||
        al_truthy(&(xar_str_eq2(hn, "defun", "defun-local")))) &&
    pairp(tail(tail(f))) &&
    al_truthy(&(xar_fn_hdr_p(head(tail(f)))))) { xar_t15_pjtr_ts_collect_def(f, env, stbl, seen, acc) } else { (if al_truthy(&(xar_impl_form_p(f))) { xar_t15_pjtr_ts_collect_forms(xar_impl_members(f), env, stbl, seen, acc) } else { (if (al_truthy(&(xar_trait_form_p(f))) ||
    al_truthy(&(xar_str_eq2(hn, "struct", "defstruct"))) ||
    al_truthy(&(xar_str_eq2(hn, "data", "type"))) ||
    al_truthy(&(xar_str_eq2(hn, "import", "export")))) { (seen, acc) } else { xar_t15_pjtr_ts_collect_expr(f, env, stbl, seen, acc) }) }) }) });
        xar_t15_pjtr_ts_collect_forms(tail(forms), env, stbl, s1, a1)
    }
}

/// Emit all deduplicated TypeScript typed record accessor functions needed by `forms`.
pub fn xar_t15_pjtr_ts_accessors(forms: Val, env: Val, stbl: Val) -> String {
    let (_seen, specs) = xar_t15_pjtr_ts_collect_forms(forms, env, stbl, HashMap::new(), None);
    if specs.is_none() {
        ""
    } else {
        bytes_concat(xar_map_list(reverse(specs), xar_t15_pjtr_fmt_ts_accessor))
    }
}

/// Scan `body` for `Protocol[...]` clauses and collect the distinct TypeVar names they reference.
// local
fn xar_t15_pjtr_py_proto_tvars_loop(body: String, pos: i64, acc: Val) -> Val {
    let i = string_find(body, "Protocol[", pos);
    if (i < 0) {
        acc
    } else {
        let j = string_find(body, "]", al_wrap((i + 9)));
        if (j < 0) {
            acc
        } else {
            let inner = (&body[al_wrap((i + 9))..j] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
            let parts = xar_t15_pjtr_split_csv(inner, 0, inner.len(), 0, None);
            xar_t15_pjtr_py_proto_tvars_loop(body, al_wrap((j + 1)), xar_t15_pjtr_dedup_add(parts, acc))
        }
    }
}

/// Strip leading ASCII whitespace from `s` so comma-separated Python TypeVar names never start with spaces.
// local
fn xar_t15_pjtr_ltrim(s: String, i: i64, n: i64) -> String {
    if (i >= n) {
        ""
    } else if (al_at(s, i) <= 32) {
        xar_t15_pjtr_ltrim(s, al_wrap((i + 1)), n)
    } else {
        (&s[i..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    }
}

/// Split a comma-separated identifier list (`"A, B, Elem"`) trimming spaces around each entry.
// local
fn xar_t15_pjtr_split_csv(s: String, i: i64, n: i64, st: i64, acc: Val) -> Val {
    if (i >= n) {
        let tok = xar_trim(xar_t15_pjtr_ltrim((&s[st..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */), 0, al_wrap((n - st))));
        reverse((if (tok.len() > 0) { cons(tok, acc) } else { acc }))
    } else if (al_at(s, i) == 44) {
        let tok = xar_trim(xar_t15_pjtr_ltrim((&s[st..i] /* approximate: byte-string sub, panics off a UTF-8 boundary */), 0, al_wrap((i - st))));
        xar_t15_pjtr_split_csv(s, al_wrap((i + 1)), n, al_wrap((i + 1)), (if (tok.len() > 0) { cons(tok, acc) } else { acc }))
    } else {
        xar_t15_pjtr_split_csv(s, al_wrap((i + 1)), n, st, acc)
    }
}

/// Emit Python `TypeVar`, `Annotated`, `Any`, and T15 helpers only when referenced in `body`.
// local
fn xar_t15_pjtr_prelude_py(body: String) -> String {
    let tvs = xar_t15_pjtr_py_proto_tvars_loop(body, 0, None);
    let has_rec = xar_str_contains_p(body, "Annotated[dict[");
    let has_t15 = if (!tvs.is_none()) {
        true
    } else {
        (if al_truthy(&(has_rec)) { has_rec } else { xar_str_contains_p(body, "__xar_w0") })
    };
    let tv_s = if tvs.is_none() {
        ""
    } else {
        concat("from typing import TypeVar\n", bytes_concat(
            xar_map_list(
                tvs,
                (|v| {
                    concat(v, " = TypeVar(\"", v, "\")\n")
                })
            )
        ))
    };
    let ann_s = (if al_truthy(&(has_rec)) { "from typing import Annotated, Any\n" } else { "" });
    let mput = if (al_truthy(&(has_rec)) &&
            al_truthy(&(xar_str_contains_p(body, "map_put("))) &&
            (!(al_truthy(&(xar_str_contains_p(body, "def map_put(")))))) {
        "def map_put(m, k, v): return {**m, k: v}\n"
    } else {
        ""
    };
    let mdel = if (al_truthy(&(has_rec)) &&
            al_truthy(&(xar_str_contains_p(body, "map_del("))) &&
            (!(al_truthy(&(xar_str_contains_p(body, "def map_del(")))))) {
        "def map_del(m, k): return {kk: vv for kk, vv in m.items() if kk != k}\n"
    } else {
        ""
    };
    let cons_s = if (al_truthy(&(has_t15)) &&
            al_truthy(&(xar_str_contains_p(body, "cons("))) &&
            (!(al_truthy(&(xar_str_contains_p(body, "def cons(")))))) {
        "def cons(a, b): return (a, b)\n"
    } else {
        ""
    };
    concat(tv_s, ann_s, mput, mdel, cons_s)
}

/// Emit TS `AlRecord<T>` alias and JS/TS T15 record/pair helpers only when referenced.
// local
fn xar_t15_pjtr_prelude_jsts(body: String, is_ts: bool) -> String {
    let has_alrec = (if al_truthy(&(is_ts)) { xar_str_contains_p(body, "AlRecord<") } else { None });
    let has_rec = if al_truthy(&(has_alrec)) {
        has_alrec
    } else {
        al_or(
            if al_truthy(&(is_ts)) {
                xar_str_contains_p(body, "ReadonlyMap<unknown, unknown>")
            } else {
                None
            },
            || (if (!al_truthy(&(is_ts))) { xar_str_contains_p(body, "Map<symbol, *>") } else { None })
        )
    };
    let has_t15 = if al_truthy(&(has_rec)) {
        has_rec
    } else {
        al_or(
            xar_str_contains_p(body, "__xar_w0"),
            || al_or(xar_str_contains_p(body, "Object.freeze({"), || xar_str_contains_p(body, "export const "))
        )
    };
    let alrec_s = if al_truthy(&(has_alrec)) {
        "type AlRecord<T> = ReadonlyMap<symbol, T[keyof T]>;\n"
    } else {
        ""
    };
    let a = (if al_truthy(&(is_ts)) { ": any" } else { "" });
    let mput = if (al_truthy(&(has_rec)) &&
            al_truthy(&(xar_str_contains_p(body, "mapPut("))) &&
            (!(al_truthy(&(xar_str_contains_p(body, "function mapPut(")))))) {
        concat("function mapPut(m", a, ", k", a, ", v", a, ")", a, " { const out = new Map(m); out.set(k, v); return out; }\n")
    } else {
        ""
    };
    let mdel = if (al_truthy(&(has_rec)) &&
            al_truthy(&(xar_str_contains_p(body, "mapDel("))) &&
            (!(al_truthy(&(xar_str_contains_p(body, "function mapDel(")))))) {
        concat("function mapDel(m", a, ", k", a, ")", a, " { const out = new Map(m); out.delete(k); return out; }\n")
    } else {
        ""
    };
    let cons_s = if (al_truthy(&(has_t15)) &&
            al_truthy(&(xar_str_contains_p(body, "cons("))) &&
            (!(al_truthy(&(xar_str_contains_p(body, "function cons")))))) {
        if al_truthy(&(is_ts)) {
            "function cons<A, B>(a: A, b: B): [A, B] { return [a, b]; }\n"
        } else {
            "function cons(a, b) { return [a, b]; }\n"
        }
    } else {
        ""
    };
    concat(alrec_s, mput, mdel, cons_s)
}

/// Emit Rust T15 `cons` and `concat` helpers only when T15 traits/impls reference them.
// local
fn xar_t15_pjtr_prelude_rust(body: String) -> String {
    let has_t15 = al_or(
        xar_str_contains_p(body, " where "),
        || al_or(xar_str_contains_p(body, "> for "), || xar_str_contains_p(body, ">::"))
    );
    let cons_s = if (al_truthy(&(has_t15)) &&
            al_truthy(&(xar_str_contains_p(body, "cons("))) &&
            (!(al_truthy(&(xar_str_contains_p(body, "fn cons")))))) {
        "fn cons<A, B, A0: Into<A>, B0: Into<B>>(a: A0, b: B0) -> (A, B) { (a.into(), b.into()) }\n"
    } else {
        ""
    };
    let cat_s = if (al_truthy(&(has_t15)) &&
            al_truthy(&(xar_str_contains_p(body, "concat("))) &&
            (!(al_truthy(&(xar_str_contains_p(body, "fn concat")))))) {
        "fn concat(a: impl AsRef<str>, b: impl AsRef<str>) -> String { format!(\"{}{}\", a.as_ref(), b.as_ref()) }\n"
    } else {
        ""
    };
    concat(cons_s, cat_s)
}

/// Emit Wave-T15 target prelude additions needed by `body` (`AlRecord<T>`, Python `TypeVar`/`Annotated`/`Any`).
pub fn xar_t15_pjtr_prelude(body: String, lang: String) -> String {
    if (lang == "py") {
        xar_t15_pjtr_prelude_py(body)
    } else if (lang == "ts") {
        xar_t15_pjtr_prelude_jsts(body, true)
    } else if (lang == "js") {
        xar_t15_pjtr_prelude_jsts(body, None)
    } else if (lang == "rust") {
        xar_t15_pjtr_prelude_rust(body)
    } else {
        ""
    }
}

/// Format wrapped `(record ...)` / `(!record ...)` items with one field per line, keeping `&open [r]` together at the end.
// local
fn xar_t15_compact_record_items(items: Val, col: i64, sep: String, acc: Val) -> String {
    if items.is_none() {
        bytes_concat(reverse(acc))
    } else if (al_eq(head(items), sym("&open")) && pairp(tail(items))) {
        bytes_concat(reverse(cons(concat(sep, "&open ", xar_fmt_compact_flat(head(tail(items)))), acc)))
    } else {
        xar_t15_compact_record_items(tail(items), col, sep, cons(xar_fmt_compact_node(head(items), col), cons(sep, acc)))
    }
}

/// Emit the generic Go `alNarrow[T]` helper for typed record field reads and optional pointer wrapping.
// local
fn xar_t15_go_prelude_narrow(used: HashMap<Val, Val>) -> String {
    xar_cge_m_prelude(
        used,
        "alNarrow"(
            "func alNarrow[T any](x any) T {\n",
            "\tvar zero T\n",
            "\tif x == nil { return zero }\n",
            "\tif v, ok := x.(T); ok { return v }\n",
            "\tswitch any(zero).(type) {\n",
            "\tcase int64:\n",
            "\t\tif n, ok := x.(int); ok { return any(int64(n)).(T) }\n",
            "\t\tif p, ok := x.(*int64); ok && p != nil { return any(*p).(T) }\n",
            "\tcase *int64:\n",
            "\t\tswitch n := x.(type) {\n",
            "\t\tcase int64: return any(&n).(T)\n",
            "\t\tcase int: v := int64(n); return any(&v).(T)\n",
            "\t\t}\n",
            "\tcase *string:\n",
            "\t\tif s, ok := x.(string); ok { return any(&s).(T) }\n",
            "\tcase *bool:\n",
            "\t\tif b, ok := x.(bool); ok { return any(&b).(T) }\n",
            "\tcase *float64:\n",
            "\t\tif f, ok := x.(float64); ok { return any(&f).(T) }\n",
            "\t}\n",
            "\treturn x.(T)\n",
            "}\n"
        ),
        "alSliceHeadOpt"(
            "func alSliceHeadOpt[T any](xs []T) *T {\n",
            "\tif len(xs) == 0 { return nil }\n",
            "\tv := xs[0]\n",
            "\treturn &v\n",
            "}\n"
        )
    )
}

