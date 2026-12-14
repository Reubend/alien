// [Alien pure view (rust) | 69 fns, 0 structs | 0 effectful]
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

/// Return 4-space indentation for a Kotlin nesting level, fast-pathing depths 0..6.
pub fn xar_kt_indent(lvl: i64) -> String {
    xar_indent(lvl)
}

/// Format a byte as a Kotlin `\u00NN` escape for ASCII control bytes or invalid UTF-8 bytes.
// local
fn xar_kt_u_byte(cc: i64) -> String {
    concat("\\u00", xar_hex_nibble(((cc >> 4) & 15)), xar_hex_nibble((cc & 15)))
}

/// Map ASCII control characters, quotes, backslashes, and `$` to canonical Kotlin string escapes.
// local
fn xar_kt_esc_ascii(cc: i64) -> String {
    match cc {
        8 => {
            "\\b"
        }
        9 => {
            "\\t"
        }
        10 => {
            "\\n"
        }
        13 => {
            "\\r"
        }
        34 => {
            "\\\""
        }
        36 => {
            "\\$"
        }
        92 => {
            "\\\\"
        }
        _ => {
            xar_kt_u_byte(cc)
        }
    }
}

/// Tail-recursively build a Kotlin double-quoted string literal escaping `$` interpolation triggers and raw bytes.
// local
fn xar_kt_escape_str_loop(s: String, i: i64, n: i64, seg: i64, acc: Val) -> String {
    if (i >= n) {
        bytes_concat(cons("\"", reverse(cons("\"", xar_cge_flush(s, seg, i, acc)))))
    } else {
        let cc = al_at(s, i);
        if (cc < 128) {
            if ((cc == 34) || (cc == 36) || (cc == 92) || (cc < 32) || (cc == 127)) {
                xar_kt_escape_str_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), cons(xar_kt_esc_ascii(cc), xar_cge_flush(s, seg, i, acc)))
            } else {
                xar_kt_escape_str_loop(s, al_wrap((i + 1)), n, seg, acc)
            }
        } else {
            let k = xar_utf8_seq_len(s, i, n);
            if (k > 0) {
                xar_kt_escape_str_loop(s, al_wrap((i + k)), n, seg, acc)
            } else {
                xar_kt_escape_str_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), cons(xar_kt_u_byte(cc), xar_cge_flush(s, seg, i, acc)))
            }
        }
    }
}

/// Wrap a byte string in a Kotlin double-quoted string literal safe against `$` interpolation and raw bytes.
pub fn xar_kt_escape_str(s: String) -> String {
    xar_kt_escape_str_loop(s, 0, s.len(), 0, None)
}

/// Return the set of Kotlin hard reserved keywords escaped with backticks when used as identifiers.
pub fn xar_kt_kw_map() -> HashMap<Val, Val> {
    xar_list_to_set(
        vec![
            "as",
            "break",
            "class",
            "continue",
            "do",
            "else",
            "false",
            "for",
            "fun",
            "if",
            "in",
            "interface",
            "is",
            "null",
            "object",
            "package",
            "return",
            "super",
            "this",
            "throw",
            "true",
            "try",
            "typealias",
            "typeof",
            "val",
            "var",
            "when",
            "while"
        ]
    )
}

/// Ensure a Kotlin identifier is non-empty, not underscore-only, does not start with a digit, and backtick-escapes hard keywords.
// local
fn xar_kt_fix_head(s: String, kw: Val) -> String {
    let s1 = (if ((s.len() == 0) || al_truthy(&(xar_go_all_under_p(s, 0, s.len())))) { "v_" } else { s });
    let c0 = al_at(s1, 0);
    let s2 = (if ((c0 >= 48) && (c0 <= 57)) { concat("_", s1) } else { s1 });
    if kw.contains_key(s2) {
        concat("`", s2, "`")
    } else {
        s2
    }
}

/// Sanitize dot-separated module segments into a Kotlin PascalCase `object` namespace identifier.
// local
fn xar_kt_mod_pascal_segs(segs: Val, kw: Val, acc: Val) -> String {
    if segs.is_none() {
        bytes_concat(reverse(acc))
    } else {
        xar_kt_mod_pascal_segs(tail(segs), kw, cons(xar_kt_pascal_ident(head(segs), kw), acc))
    }
}

/// Convert a dotted Alien module name into its Kotlin PascalCase `object` namespace name.
pub fn xar_kt_mod_ns(mlow: String, kw: Val) -> String {
    xar_kt_mod_pascal_segs(xar_split_dot_loop(mlow, 0, mlow.len(), 0, None), kw, None)
}

/// Compute the base lowerCamelCase Kotlin identifier for a raw symbol, preserving qualified `mod/member` paths.
// local
fn xar_kt_sanitize_ident_base(raw: String, kw: Val) -> String {
    if (raw == "_") {
        "_"
    } else {
        let n = raw.len();
        let sl = if ((raw == "/") || (raw == "fx/") || (raw == "f64/") || (bytes_find_byte(raw, 0, 47) < 0)) {
            -1
        } else {
            xar_last_slash_loop(raw, 0, n, -1)
        };
        if ((sl > 0) &&
            (al_wrap((sl + 1)) < n) &&
            al_truthy(&(xar_qual_prefix_ok(
                raw,
                (&raw[0..sl] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
                kw
            )))) {
            let pfx = (&raw[0..sl] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
            let mem = (&raw[al_wrap((sl + 1))..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
            concat(xar_kt_mod_ns(string_downcase(pfx), kw), ".", xar_kt_sanitize_ident(mem, kw))
        } else {
            xar_kt_fix_head(xar_go_san_loop(raw, 0, n, None, None), kw)
        }
    }
}

/// Look up the injective mangled Kotlin identifier via `scache`, `mg:` override, or base camelCase sanitization.
pub fn xar_kt_sanitize_ident(raw: String, kw: Val) -> String {
    if (raw == "_") {
        "_"
    } else {
        let sc = kw.get(sym("scache"));
        let hit = (if sc.is_none() { None } else { sc.get(raw) });
        if (!hit.is_none()) {
            hit
        } else {
            let mg = kw.get(concat("mg: ", raw));
            if (!mg.is_none()) {
                mg
            } else {
                xar_kt_sanitize_ident_base(raw, kw)
            }
        }
    }
}

/// Convert a raw Alien name into a keyword-safe PascalCase Kotlin class, interface, or type-parameter name.
pub fn xar_kt_pascal_ident(raw: String, kw: Val) -> String {
    xar_kt_fix_head(xar_pascal_loop(raw, 0, raw.len(), true, None), kw)
}

/// Convert a raw Alien field name into a keyword-safe lowerCamelCase Kotlin property name.
pub fn xar_kt_field_ident(raw: String, kw: Val) -> String {
    xar_kt_fix_head(xar_go_san_loop(string_downcase(raw), 0, raw.len(), None, None), kw)
}

/// Strip surrounding backticks from a Kotlin identifier before appending a numeric disambiguation suffix.
// local
fn xar_kt_unquote_ident(s: String) -> String {
    let n = s.len();
    if ((n >= 2) && (al_at(s, 0) == 96) && (al_at(s, al_wrap((n - 1))) == 96)) {
        (&s[1..al_wrap((n - 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    } else {
        s
    }
}

/// Precompute base Kotlin identifiers and a raw-to-base map in one pass for collision assignment.
// local
fn xar_kt_mangle_bases(names: Val, kw: Val, bases: Val, bmap: Val) -> Val {
    if names.is_none() {
        (bases, bmap)
    } else {
        let raw = head(names);
        let b = xar_kt_sanitize_ident_base(raw, kw);
        xar_kt_mangle_bases(tail(names), kw, map_put(bases, b, true), map_put(bmap, raw, b))
    }
}

/// Assign unique Kotlin identifiers across all program symbols while populating the `scache` memo table.
// local
fn xar_kt_mangle_assign(names: Val, kw: Val, bases: Val, bmap: Val, taken: Val, ov: Val, scache: Val) -> Val {
    if names.is_none() {
        (taken, ov, scache)
    } else {
        let raw = head(names);
        let b = bmap.get(raw);
        let cacheable = (bytes_find_byte(raw, 0, 47) < 0);
        if ((raw == "_") || (!taken.contains_key(b))) {
            xar_kt_mangle_assign(tail(names), kw, bases, bmap, map_put(taken, b, raw), ov, (if al_truthy(&(cacheable)) { map_put(scache, raw, b) } else { scache }))
        } else {
            let stem = xar_kt_unquote_ident(b);
            let cand = xar_mangle_fresh(stem, 2, taken, bases);
            xar_kt_mangle_assign(tail(names), kw, bases, bmap, map_put(taken, cand, raw), map_put(ov, concat("mg: ", raw), cand), (if al_truthy(&(cacheable)) { map_put(scache, raw, cand) } else { scache }))
        }
    }
}

/// Build the per-program Kotlin keyword, `scache`, and injective mangling table.
pub fn xar_kt_build_mangle(forms: Val, stbl: Val) -> HashMap<Val, Val> {
    let kw00 = map_put(xar_kt_kw_map(), "qm-on", true);
    let kw0 = xar_top_slash_marks(stbl, xar_merge_map(kw00, xar_qual_mods_loop(forms, HashMap::new())));
    let names = xar_collect_syms(forms, None, HashMap::new(), None);
    let taken0 = map_put(HashMap::new(), "_", true);
    let (bases, bmap) = xar_kt_mangle_bases(names, kw0, HashMap::new(), HashMap::new());
    let (taken, ov, scache) = xar_kt_mangle_assign(names, kw0, bases, bmap, taken0, HashMap::new(), HashMap::new());
    map_put(xar_mangle_marks(map_keys(taken), xar_merge_map(kw0, ov)), sym("scache"), scache)
}

/// Fetch the prebuilt Kotlin mangling/keyword table from `stbl`, falling back to the base keyword set.
pub fn xar_kt_stbl_kw(stbl: Val) -> HashMap<Val, Val> {
    let k = (if stbl.is_none() { None } else { stbl.get("__kw_kotlin") });
    if k.is_none() {
        xar_kt_kw_map()
    } else {
        k
    }
}

/// Create a fresh Kotlin lexical scope environment backed by the symbol table's mangling map.
pub fn xar_kt_env_empty(stbl: Val) -> Val {
    vec![HashMap::new(), HashMap::new(), xar_kt_stbl_kw(stbl), None, HashMap::new(), HashMap::new()]
}

/// Allocate a collision-free Kotlin local variable name, appending numeric suffixes on shadowing collisions.
pub fn xar_kt_env_alloc(raw_sym: Val, env: Val) -> Val {
    let raw = (if symbolp(raw_sym) { raw_sym.to_string() } else { "_v" });
    let kw = xar_env_kw(env);
    let base = xar_kt_sanitize_ident(raw, kw);
    let rmap = xar_env_rmap(env);
    let used = xar_env_used(env);
    let chosen = if used.contains_key(base) {
        xar_env_fresh_loop(xar_kt_unquote_ident(base), 2, used, kw)
    } else {
        base
    };
    let nrmap = map_put(rmap, raw, chosen);
    let nused = map_put(used, chosen, true);
    (chosen, vec![nrmap, nused, kw, xar_env_curmod(env), xar_env_aliases(env), xar_env_unqual(env)])
}

/// Allocate a fresh Kotlin local name while keeping `_` intact for destructuring discards.
pub fn xar_kt_env_alloc_wild(raw_sym: Val, env: Val) -> Val {
    let raw = (if symbolp(raw_sym) { raw_sym.to_string() } else { "_" });
    if (raw == "_") {
        ("_", env)
    } else {
        xar_kt_env_alloc(raw_sym, env)
    }
}

/// Mark sanitized imported symbol names as used in the Kotlin scope environment.
// local
fn xar_kt_add_used_idents(ks: Val, kw: Val, used: Val) -> Val {
    if ks.is_none() {
        used
    } else {
        xar_kt_add_used_idents(tail(ks), kw, map_put(used, xar_kt_sanitize_ident(head(ks), kw), true))
    }
}

/// Update Kotlin scope aliases and unqualified imports from an `(import ...)` form.
pub fn xar_kt_env_apply_import(env: Val, f: Val, stbl: Val) -> Val {
    if (!(pairp(tail(f)) && symbolp(head(tail(f))))) {
        env
    } else {
        let tm = string_downcase(head(tail(f)).to_string());
        let (has_al, alias, has_on, onlys) = xar_parse_import_opts(tail(tail(f)), None, None, None, None);
        let apfx = (if al_truthy(&(has_al)) { string_downcase(alias.to_string()) } else { tm });
        let al0 = xar_env_aliases(env);
        let al1 = map_put((if al0.is_none() { HashMap::new() } else { al0 }), apfx, tm);
        let uq0 = {
            let m = xar_env_unqual(env);
            if m.is_none() {
                HashMap::new()
            } else {
                m
            }
        };
        let uq1 = (if (al_truthy(&(has_on)) && al_truthy(&(xar_proper_list_p(onlys)))) { xar_env_add_only(uq0, tm, onlys) } else { (if al_truthy(&(has_al)) { uq0 } else { {
            let exp_all = (if stbl.is_none() { None } else { stbl.get(concat("__mod_exp_all_", tm)) });
            let exps = (if stbl.is_none() { None } else { stbl.get(concat("__mod_exps_", tm)) });
            if ((!al_truthy(&(exp_all))) && (!exps.is_none())) {
                xar_env_add_keys(uq0, tm, map_keys(exps))
            } else {
                let defs = (if stbl.is_none() { None } else { stbl.get(concat("__mod_defs_", tm)) });
                if defs.is_none() {
                    uq0
                } else {
                    xar_env_add_keys(uq0, tm, map_keys(defs))
                }
            }
        } }) });
        let kw = xar_env_kw(env);
        let u1 = xar_kt_add_used_idents(map_keys(uq1), kw, xar_env_used(env));
        xar_env_with_mod(xar_env_with_used(env, u1), xar_env_curmod(env), al1, uq1)
    }
}

/// Seed top-level or module-local function names into the Kotlin rename map.
// local
fn xar_kt_seed_def_names(forms: Val, rmap: Val, kw: Val) -> Val {
    if forms.is_none() {
        rmap
    } else {
        let f = head(forms);
        if (pairp(f) &&
            symbolp(head(f)) &&
            (xar_proper_list_len(f) >= 3) &&
            (((al_eq(head(f), sym("def")) ||
                        al_eq(head(f), sym("defun")) ||
                        al_eq(head(f), sym("def-")) ||
                        al_eq(head(f), sym("defun-local"))) &&
                    al_truthy(&(xar_fn_hdr_p(head(tail(f)))))) ||
                (al_eq(head(f), sym("defmacro")) && symbolp(head(tail(f)))))) {
            let (_fsym, raw, _tps) = xar_split_fn_hdr(head(tail(f)));
            xar_kt_seed_def_names(tail(forms), map_put(rmap, raw, xar_kt_sanitize_ident(raw, kw)), kw)
        } else {
            xar_kt_seed_def_names(tail(forms), rmap, kw)
        }
    }
}

/// Seed a Kotlin scope environment with definition names in the current top-level or module scope.
pub fn xar_kt_env_seed_top_defs(forms: Val, env: Val, stbl: Val) -> Val {
    let kw = xar_env_kw(env);
    let rm = xar_kt_seed_def_names(forms, xar_env_rmap(env), kw);
    vec![rm, xar_env_used(env), kw, xar_env_curmod(env), xar_env_aliases(env), xar_env_unqual(env)]
}

/// Resolve a type or ADT name to its Kotlin PascalCase identifier, qualifying cross-module references with `ModNs.`.
pub fn xar_kt_lookup_pascal(raw: String, env: Val, stbl: Val, kw: Val) -> String {
    let (tmod, mem) = xar_resolve_mod_sym(raw, true, env, stbl);
    if (!tmod.is_none()) {
        let qlow = concat(tmod, "/", string_downcase(mem));
        let hit = (if stbl.is_none() { None } else { stbl.get(concat("__pascal_", qlow)) });
        let mbase = xar_kt_fix_head((if hit.is_none() { xar_pascal_loop(mem, 0, mem.len(), true, None) } else { hit }), kw);
        let cm = xar_env_curmod(env);
        if ((!cm.is_none()) && (cm == tmod)) {
            mbase
        } else {
            concat(xar_kt_mod_ns(tmod, kw), ".", mbase)
        }
    } else {
        let n = raw.len();
        let sl = if ((raw == "/") || (raw == "fx/") || (raw == "f64/")) {
            -1
        } else {
            xar_last_slash_loop(raw, 0, n, -1)
        };
        if ((sl > 0) &&
            (al_wrap((sl + 1)) < n) &&
            al_truthy(&(xar_qual_prefix_ok(
                raw,
                (&raw[0..sl] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
                kw
            ))) &&
            (!(al_truthy(&(xar_top_type_p(raw, stbl)))))) {
            let pfx = (&raw[0..sl] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
            let mem_2 = (&raw[al_wrap((sl + 1))..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
            let hit = (if stbl.is_none() { None } else { stbl.get(concat("__pascal_", string_downcase(raw))) });
            let mbase = xar_kt_fix_head((if hit.is_none() { xar_pascal_loop(mem_2, 0, mem_2.len(), true, None) } else { hit }), kw);
            concat(xar_kt_mod_ns(string_downcase(pfx), kw), ".", mbase)
        } else {
            let low = string_downcase(raw);
            let hit = (if stbl.is_none() { None } else { stbl.get(concat("__pascal_", low)) });
            let base = (if hit.is_none() { xar_pascal_loop(raw, 0, raw.len(), true, None) } else { hit });
            xar_kt_fix_head(base, kw)
        }
    }
}

/// Resolve a value/function symbol reference in Kotlin, honoring locals, module qualifiers, and mangling.
pub fn xar_kt_env_lookup(raw: String, env: Val, stbl: Val) -> String {
    let hit = xar_env_rmap(env).get(raw);
    if al_truthy(&(hit)) {
        hit
    } else {
        let kw = xar_env_kw(env);
        let cm = xar_env_curmod(env);
        let (tmod, mem) = xar_resolve_mod_sym(raw, None, env, stbl);
        if (!tmod.is_none()) {
            if ((!cm.is_none()) && (cm == tmod)) {
                xar_kt_sanitize_ident(mem, kw)
            } else {
                concat(xar_kt_mod_ns(tmod, kw), ".", xar_kt_sanitize_ident(mem, kw))
            }
        } else {
            xar_kt_sanitize_ident(raw, kw)
        }
    }
}

/// Map a packed Alien primitive vector head name to its native Kotlin primitive array type.
// local
fn xar_kt_prim_vec_type(hn: String) -> String {
    if (hn == "f64-vec") {
        "DoubleArray"
    } else if (hn == "i64-vec") {
        "LongArray"
    } else if (hn == "f32-vec") {
        "FloatArray"
    } else if (hn == "i32-vec") {
        "IntArray"
    } else if (hn == "u8-vec") {
        "ByteArray"
    } else {
        "List<Any?>"
    }
}

/// Translate a list of Alien type expressions into Kotlin type strings.
pub fn xar_kt_render_type_list(tys: Val, kw: Val, env: Val, stbl: Val, tpset: Val, acc: Val) -> Val {
    if (!pairp(tys)) {
        reverse(acc)
    } else {
        xar_kt_render_type_list(tail(tys), kw, env, stbl, tpset, cons(xar_kt_render_type_tp(head(tys), kw, env, stbl, tpset), acc))
    }
}

/// Translate an atomic Alien type symbol into its idiomatic Kotlin type spelling.
// local
fn xar_kt_render_atom_type(ty: Val, kw: Val, env: Val, stbl: Val, eff_tp: Val) -> String {
    let (isb, nm) = xar_strip_bang(string_downcase(ty.to_string()));
    let raw_sym = if al_truthy(&(isb)) {
        (&ty.to_string()[1..ty.to_string().len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    } else {
        ty.to_string()
    };
    if ((!eff_tp.is_none()) && eff_tp.contains_key(nm)) {
        let hit = eff_tp.get(nm);
        if stringp(hit) {
            hit
        } else {
            xar_kt_pascal_ident(nm, kw)
        }
    } else if ((nm == "i64") || (nm == "fixnum") || (nm == "int")) {
        "Long"
    } else if al_truthy(&(xar_str_eq2(nm, "f64", "float"))) {
        "Double"
    } else if (nm == "f32") {
        "Float"
    } else if al_truthy(&(xar_str_eq2(nm, "bool", "boolean"))) {
        "Boolean"
    } else if ((nm == "str") || (nm == "string") || (nm == "slice") || (nm == "sym") || (nm == "symbol")) {
        "String"
    } else if (nm == "f64-vec") {
        "DoubleArray"
    } else if (nm == "i64-vec") {
        "LongArray"
    } else if (nm == "f32-vec") {
        "FloatArray"
    } else if (nm == "i32-vec") {
        "IntArray"
    } else if (nm == "u8-vec") {
        "ByteArray"
    } else if ((nm == "any") || (nm == "val") || (nm == "t") || (nm == "num") || (nm == "number")) {
        "Any?"
    } else if ((nm == "list") || (nm == "vec") || (nm == "vector") || (nm == "pvec") || (nm == "tuple")) {
        "List<Any?>"
    } else if (nm == "map") {
        "Map<Any?, Any?>"
    } else if (nm == "pair") {
        "Pair<Any?, Any?>"
    } else if (nm == "pid") {
        "Any? /* pid */"
    } else if (nm == "future") {
        "Any? /* future */"
    } else {
        xar_kt_lookup_pascal(raw_sym, env, stbl, kw)
    }
}

/// Render a Kotlin tuple/values type: `Pair<A, B>` for 2, `Triple<A, B, C>` for 3, and `List<Any?>` with comment for 4+.
// local
fn xar_kt_render_tuple_type(ts: Val) -> String {
    let n = xar_proper_list_len(ts);
    if (n == 0) {
        "Unit"
    } else if (n == 1) {
        head(ts)
    } else if (n == 2) {
        concat("Pair<", head(ts), ", ", head(tail(ts)), ">")
    } else if (n == 3) {
        concat("Triple<", head(ts), ", ", head(tail(ts)), ", ", nth(2, ts), ">")
    } else {
        concat("List<Any?> /* (", xar_sk_sanitize_blk_cmt(string_join(xar_strip_blk_cmts_list(ts, None), ", ")), ") */")
    }
}

/// Translate a compound Alien type form (nullable, List, Map, Pair/Triple, function, union, generic) into Kotlin.
// local
fn xar_kt_render_compound_type(ty: Val, kw: Val, env: Val, stbl: Val, tpset: Val, eff_tp: Val) -> String {
    let (_isb, hn) = xar_strip_bang(string_downcase(head(ty).to_string()));
    let args = xar_strip_eff_type_args(tail(ty), hn, stbl, xar_env_to_mod_ctx(env));
    if (hn == "?") {
        let inner = (if pairp(args) { xar_kt_render_type_tp(head(args), kw, env, stbl, tpset) } else { "Any?" });
        xar_sk_make_optional(inner)
    } else if ((hn == "list") || (hn == "vec") || (hn == "pvec")) {
        let elem = (if pairp(args) { xar_kt_render_type_tp(head(args), kw, env, stbl, tpset) } else { "Any?" });
        let vlen = (if (hn == "list") { -1 } else { xar_vec_tail_len(args) });
        let slen = xar_t12_len_ident(
            (if (hn == "list") { "" } else { xar_t12_vec_tail_len_sym(args, stbl, eff_tp) }),
            kw
        );
        if (slen.len() > 0) {
            concat("List<", elem, ">", xar_t12_len_cmt_s(slen))
        } else if (vlen < 0) {
            concat("List<", elem, ">")
        } else {
            concat("List<", elem, ">", xar_len_cmt(vlen))
        }
    } else if al_truthy(&(xar_prim_vec_head_p(hn))) {
        let vlen = xar_prim_vec_len(args);
        let slen = xar_t12_len_ident(xar_t12_prim_vec_len_sym(args, stbl, eff_tp), kw);
        if (slen.len() > 0) {
            concat(xar_kt_prim_vec_type(hn), xar_t12_len_cmt_s(slen))
        } else if (vlen < 0) {
            xar_kt_prim_vec_type(hn)
        } else {
            concat(xar_kt_prim_vec_type(hn), xar_len_cmt(vlen))
        }
    } else if (hn == "map") {
        let kt = (if pairp(args) { xar_kt_render_type_tp(head(args), kw, env, stbl, tpset) } else { "Any?" });
        let vt = if (pairp(args) && pairp(tail(args))) {
            xar_kt_render_type_tp(head(tail(args)), kw, env, stbl, tpset)
        } else {
            "Any?"
        };
        concat("Map<", kt, ", ", vt, ">")
    } else if (hn == "pair") {
        let at = (if pairp(args) { xar_kt_render_type_tp(head(args), kw, env, stbl, tpset) } else { "Any?" });
        let bt = if (pairp(args) && pairp(tail(args))) {
            xar_kt_render_type_tp(head(tail(args)), kw, env, stbl, tpset)
        } else {
            "Any?"
        };
        concat("Pair<", at, ", ", bt, ">")
    } else if ((hn == "tuple") || (hn == "values")) {
        xar_kt_render_tuple_type(xar_kt_render_type_list(args, kw, env, stbl, tpset, None))
    } else if al_truthy(&(xar_str_eq2(hn, "fn", "function"))) {
        let ps = if (pairp(args) && al_truthy(&(xar_proper_list_p(head(args))))) {
            xar_kt_render_type_list(head(args), kw, env, stbl, tpset, None)
        } else {
            None
        };
        let rt = if (pairp(args) && pairp(tail(args))) {
            xar_kt_render_type_tp(head(tail(args)), kw, env, stbl, tpset)
        } else {
            "Any?"
        };
        concat("(", string_join(ps, ", "), ") -> ", rt)
    } else if (hn == "or") {
        let sn = xar_t12_sym_union_names(xar_flatten_or_args(args));
        if (!sn.is_none()) {
            concat("String", xar_sk_sym_cmt(sn))
        } else {
            let ts = xar_dedup_strs(
                xar_strip_blk_cmts_list(
                    xar_kt_render_type_list(xar_flatten_or_args(args), kw, env, stbl, tpset, None),
                    None
                )
            );
            if ts.is_none() {
                "Any?"
            } else if tail(ts).is_none() {
                head(ts)
            } else {
                concat("Any? /* ", xar_sk_sanitize_blk_cmt(string_join(ts, " | ")), " */")
            }
        }
    } else if (hn == "struct") {
        if (pairp(args) && tail(args).is_none()) {
            xar_kt_render_type_tp(head(args), kw, env, stbl, tpset)
        } else {
            "Any?"
        }
    } else if al_truthy(&(xar_str_eq2(hn, "pid", "future"))) {
        if pairp(args) {
            let inner = xar_sk_sanitize_blk_cmt(xar_strip_blk_cmts(xar_kt_render_type_tp(head(args), kw, env, stbl, tpset)));
            concat("Any? /* ", hn, "<", inner, "> */")
        } else {
            concat("Any? /* ", hn, " */")
        }
    } else {
        let cname = xar_kt_lookup_pascal(head(ty).to_string(), env, stbl, kw);
        let ts = xar_kt_render_type_list(args, kw, env, stbl, eff_tp, None);
        if ts.is_none() {
            cname
        } else {
            concat(cname, "<", string_join(ts, ", "), ">")
        }
    }
}

/// Translate any Alien gradual type expression into Kotlin type syntax, preserving Wave-T12/T15 refinements, singletons, records, and projections.
pub fn xar_kt_render_type_tp(ty0: Val, kw: Val, env: Val, stbl: Val, tpset: Val) -> String {
    let ty = xar_canon_or_nil_ty(ty0);
    let eff_tp = xar_eff_tpset(tpset, stbl);
    if al_truthy(&(xar_t15_record_p(ty))) {
        xar_t15_render_record(ty, "kotlin", kw, env, stbl, eff_tp)
    } else if al_truthy(&(xar_t18b_dyn_type_p(ty))) {
        xar_t18b_render_dyn_type(ty, "kotlin", kw, env, stbl, eff_tp)
    } else if al_truthy(&(xar_t15_projection_trait(ty, stbl))) {
        xar_t15_kt_render_projection(ty, kw, env, stbl, eff_tp)
    } else if al_truthy(&(xar_t12_sym_lit_p(ty))) {
        concat("String", xar_sk_sym_cmt(vec![xar_t12_sym_lit_name(ty)]))
    } else if al_truthy(&(xar_t12_refine_p(ty, stbl, xar_env_to_mod_ctx(env)))) {
        concat(xar_kt_render_type_tp(xar_t12_refine_base(ty), kw, env, stbl, tpset), " /* ", xar_sk_sanitize_blk_cmt(xar_t12_refine_note(ty)), " */")
    } else if symbolp(ty) {
        xar_kt_render_atom_type(ty, kw, env, stbl, eff_tp)
    } else if (pairp(ty) && symbolp(head(ty))) {
        xar_kt_render_compound_type(ty, kw, env, stbl, tpset, eff_tp)
    } else {
        "Any?"
    }
}

/// Translate an Alien type expression into Kotlin without active generic type parameters.
pub fn xar_kt_render_type(ty: Val, kw: Val, env: Val, stbl: Val) -> String {
    xar_kt_render_type_tp(ty, kw, env, stbl, None)
}

/// Render a Kotlin 64-bit `Long` literal (`123L`), using `BigInteger("...")` when outside signed 64-bit range.
pub fn xar_kt_int_lit(q: Val) -> String {
    if ((q > 9223372036854775807) || (q < -9223372036854775808)) {
        concat("java.math.BigInteger(\"", q.to_string(), "\")")
    } else {
        concat(q.to_string(), "L")
    }
}

/// Render a Kotlin floating-point literal, mapping NaN and +/-Inf to standard Kotlin `Double` constants.
pub fn xar_kt_f64_lit(x: Val) -> String {
    let t0 = x.to_string();
    if (!(x == x)) {
        "Double.NaN"
    } else if (t0 == "inf") {
        "Double.POSITIVE_INFINITY"
    } else if (t0 == "-inf") {
        "Double.NEGATIVE_INFINITY"
    } else {
        t0
    }
}

/// Fold reversed element expressions into nested Kotlin `Pair(...)` calls for dotted quoted lists.
// local
fn xar_kt_fold_cons(ritems: Val, tail_str: Val) -> String {
    if ritems.is_none() {
        tail_str
    } else {
        xar_kt_fold_cons(tail(ritems), concat("Pair(", head(ritems), ", ", tail_str, ")"))
    }
}

/// Render a quoted list as a Kotlin `listOf(...)` / `emptyList()` call, falling back to nested `Pair` on dotted tails.
// local
fn xar_kt_render_quote_list(xs: Val, acc: Val) -> String {
    if xs.is_none() {
        if acc.is_none() {
            "emptyList()"
        } else {
            xar_fmt_delim_packed("listOf(", ")", reverse(acc), "    ", None, 96)
        }
    } else if (pairp(xs) && (!(symbolp(head(xs)) && al_eq(head(xs), sym("__xa_vec_lit"))))) {
        xar_kt_render_quote_list(tail(xs), cons(xar_kt_render_quote(head(xs)), acc))
    } else {
        xar_kt_fold_cons(acc, xar_kt_render_quote(xs))
    }
}

/// Render quoted Alien data into idiomatic Kotlin literals (`null`, `true`, numbers, strings, `listOf`).
pub fn xar_kt_render_quote(q: Val) -> String {
    if q.is_none() {
        "null"
    } else if al_eq(q, true) {
        "true"
    } else if numberp(q) {
        xar_kt_int_lit(q)
    } else if f64p(q) {
        xar_kt_f64_lit(q)
    } else if stringp(q) {
        xar_kt_escape_str(q)
    } else if symbolp(q) {
        xar_kt_escape_str(q.to_string())
    } else if vecp(q) {
        xar_kt_render_quote_list(xar_vec_to_list(q), None)
    } else if pairp(q) {
        if (symbolp(head(q)) && al_eq(head(q), sym("__xa_vec_lit"))) {
            xar_kt_render_quote_list(tail(q), None)
        } else {
            xar_kt_render_quote_list(q, None)
        }
    } else {
        xar_kt_escape_str(format_sexp(q))
    }
}

/// Parenthesize a Kotlin receiver expression when spaces or a leading unary minus could change precedence.
pub fn xar_kt_wrap_recv(s: String) -> String {
    let n = s.len();
    if (n == 0) {
        "null"
    } else {
        let c0 = al_at(s, 0);
        if ((c0 == 45) ||
            (al_truthy(&(xar_str_contains_p(s, " "))) && (!(al_truthy(&(xar_balanced_wrap_p(s, 40, 41))))))) {
            concat("(", s, ")")
        } else {
            s
        }
    }
}

/// Render a list of expressions into Kotlin expression strings.
pub fn xar_kt_render_expr_list(xs: Val, env: Val, stbl: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else if pairp(xs) {
        xar_kt_render_expr_list(tail(xs), env, stbl, cons(xar_kt_render_expr(head(xs), env, stbl), acc))
    } else {
        reverse(cons(xar_kt_render_expr(xs, env, stbl), acc))
    }
}

/// Render each operand of a Kotlin boolean condition chain.
// local
fn xar_kt_render_cond_list(xs: Val, env: Val, stbl: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        xar_kt_render_cond_list(tail(xs), env, stbl, cons(xar_kt_render_cond(head(xs), env, stbl), acc))
    }
}

/// Check whether an expression statically produces a Kotlin `Boolean` (so conditions avoid bogus `!= null`).
pub fn xar_kt_bool_expr_p(expr: Val, env: Val, stbl: Val) -> bool {
    if al_truthy(&(xar_static_bool_p(expr, env))) {
        true
    } else if symbolp(expr) {
        if (!stbl.is_none()) {
            {
                let bm = stbl.get("__kt_lbools");
                ((!bm.is_none()) && bm.contains_key(xar_kt_env_lookup(expr.to_string(), env, stbl)))
            }
        } else {
            None
        }
    } else if (pairp(expr) && symbolp(head(expr))) {
        let hn = head(expr).to_string();
        let args = tail(expr);
        if ((hn == "__xar_t15_call") && pairp(args)) {
            let rt = nth(5, head(args));
            if symbolp(rt) {
                xar_str_eq2(string_downcase(rt.to_string()), "bool", "boolean")
            } else {
                None
            }
        } else if (al_truthy(&(xar_str_eq2(hn, "has", "map-has"))) && (xar_proper_list_len(args) == 2)) {
            true
        } else if ((hn == "progn") || (hn == "with-arena")) {
            (if pairp(args) { xar_kt_bool_expr_p(xar_list_last(args), env, stbl) } else { None })
        } else if (((hn == "let") || (hn == "let*") || (hn == "par-let")) && pairp(args) && pairp(tail(args))) {
            xar_kt_bool_expr_p(xar_list_last(tail(args)), env, stbl)
        } else if (al_truthy(&(xar_str_eq2(hn, "mv-let", "bind"))) &&
            pairp(args) &&
            pairp(tail(args)) &&
            pairp(tail(tail(args)))) {
            xar_kt_bool_expr_p(xar_list_last(tail(tail(args))), env, stbl)
        } else if ((hn == "if") && (xar_proper_list_len(args) >= 3)) {
            if al_truthy(&(xar_kt_bool_expr_p(head(tail(args)), env, stbl))) {
                xar_kt_bool_expr_p(head(tail(tail(args))), env, stbl)
            } else {
                None
            }
        } else if ((xar_proper_list_len(args) == 1) &&
            (!((xar_kt_prescan_lookup("__kt_preds", hn, env, stbl)).is_none()))) {
            true
        } else if (!((xar_kt_prescan_lookup("__kt_bfns", hn, env, stbl)).is_none())) {
            true
        } else {
            None
        }
    } else {
        None
    }
}

/// Check whether a rendered Kotlin type spelling represents a `String` (including refined or nullable strings).
pub fn xar_kt_is_string_ty_p(ty: String) -> bool {
    if (ty == "String") {
        true
    } else {
        if (ty.len() >= 7) {
            al_or(string_eq_at(ty, 0, "String "), || string_eq_at(ty, 0, "String?"))
        } else {
            None
        }
    }
}

/// Check whether a built-in Alien operation always returns a `String` in Kotlin.
// local
fn xar_kt_str_builtin_p(hn: String) -> bool {
    (
        (hn == "cat") ||
        (
            (hn == "string-append") ||
            (
                (hn == "str-cat") ||
                (
                    (hn == "str") ||
                    (
                        (hn == "sub") ||
                        (
                            (hn == "substring") ||
                            (
                                (hn == "slice") ||
                                (
                                    (hn == "string-downcase") ||
                                    (
                                        (hn == "string-upcase") ||
                                        (
                                            (hn == "int->str") ||
                                            (
                                                (hn == "f64->str") ||
                                                (
                                                    (hn == "sym->str") ||
                                                    (
                                                        (hn == "number-to-string") ||
                                                        (
                                                            (hn == "string-join") ||
                                                            (
                                                                (hn == "bytes-concat") ||
                                                                (
                                                                    (hn == "string-trim") ||
                                                                    (
                                                                        (hn == "string-replace") ||
                                                                        ((hn == "format-sexp") || ((hn == "char->str") || ((hn == "read-file") || (hn == "read-line"))))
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

/// Check whether an expression statically produces a Kotlin `String` (so `len` emits `.length` instead of `.size`).
pub fn xar_kt_str_expr_p(expr: Val, env: Val, stbl: Val) -> bool {
    if stringp(expr) {
        true
    } else if symbolp(expr) {
        if (!stbl.is_none()) {
            {
                let sm = stbl.get("__kt_lstrs");
                ((!sm.is_none()) && sm.contains_key(xar_kt_env_lookup(expr.to_string(), env, stbl)))
            }
        } else {
            None
        }
    } else if (pairp(expr) && symbolp(head(expr))) {
        let hn = head(expr).to_string();
        let args = tail(expr);
        if ((hn == "__xar_t15_call") && pairp(args)) {
            xar_kt_alien_str_ty_p(nth(5, head(args)))
        } else if (((hn == "get") || (hn == "map-get") || (hn == "get-or") || (hn == "map-get-or")) &&
            pairp(args) &&
            pairp(tail(args))) {
            let fld = xar_t15_sk_record_field_for(head(args), head(tail(args)), env, stbl);
            (if (!fld.is_none()) { xar_kt_alien_str_ty_p(xar_t15_record_field_type(fld)) } else { None })
        } else if (xar_env_rmap(env).get(hn).is_none() && al_truthy(&(xar_kt_str_builtin_p(hn)))) {
            true
        } else if ((hn == "quote") && pairp(args)) {
            (stringp(head(args)) || symbolp(head(args)))
        } else if ((hn == "progn") || (hn == "with-arena")) {
            (if pairp(args) { xar_kt_str_expr_p(xar_list_last(args), env, stbl) } else { None })
        } else if (((hn == "let") || (hn == "let*") || (hn == "par-let")) && pairp(args) && pairp(tail(args))) {
            xar_kt_str_expr_p(xar_list_last(tail(args)), env, stbl)
        } else if (al_truthy(&(xar_str_eq2(hn, "mv-let", "bind"))) &&
            pairp(args) &&
            pairp(tail(args)) &&
            pairp(tail(tail(args)))) {
            xar_kt_str_expr_p(xar_list_last(tail(tail(args))), env, stbl)
        } else if ((hn == "if") && (xar_proper_list_len(args) >= 3)) {
            if al_truthy(&(xar_kt_str_expr_p(head(tail(args)), env, stbl))) {
                xar_kt_str_expr_p(head(tail(tail(args))), env, stbl)
            } else {
                None
            }
        } else if ((xar_proper_list_len(args) == 1) &&
            (!((xar_kt_prescan_lookup("__kt_saccs", hn, env, stbl)).is_none()))) {
            true
        } else if (!((xar_kt_prescan_lookup("__kt_sfns", hn, env, stbl)).is_none())) {
            true
        } else {
            None
        }
    } else {
        None
    }
}

/// Render an expression in Kotlin boolean context using native `!`, `&&`, `||`, and `!= null` only for non-booleans.
pub fn xar_kt_render_cond(expr: Val, env: Val, stbl: Val) -> String {
    let hn = (if (pairp(expr) && symbolp(head(expr))) { head(expr).to_string() } else { "" });
    let local = (!xar_env_rmap(env).get(hn).is_none());
    let args = (if pairp(expr) { tail(expr) } else { None });
    let n = xar_proper_list_len(args);
    if al_truthy(&(xar_t18_predicate_p(expr))) {
        xar_t18_expr(expr, env, stbl, "kotlin")
    } else if ((!al_truthy(&(local))) && (hn == "not") && (n == 1)) {
        let inner = head(args);
        if (pairp(inner) &&
            symbolp(head(inner)) &&
            (head(inner).to_string() == "null") &&
            (xar_proper_list_len(tail(inner)) == 1) &&
            xar_env_rmap(env).get("null").is_none()) {
            concat(xar_kt_wrap_recv(xar_kt_render_expr(head(tail(inner)), env, stbl)), " != null")
        } else {
            concat("!", xar_kt_wrap_recv(xar_kt_render_cond(inner, env, stbl)))
        }
    } else if ((!al_truthy(&(local))) && al_truthy(&(xar_str_eq2(hn, "and", "or"))) && (n >= 2)) {
        xar_fmt_bin_chain(
            xar_kt_render_cond_list(args, env, stbl, None),
            (if (hn == "and") { "&&" } else { "||" }),
            "    ",
            96
        )
    } else {
        let s = xar_kt_render_expr(expr, env, stbl);
        if al_truthy(&(xar_kt_bool_expr_p(expr, env, stbl))) {
            s
        } else {
            concat(xar_kt_wrap_recv(s), " != null")
        }
    }
}

/// Map Alien arithmetic, bitwise, and comparison primitives to Kotlin infix operator tokens.
// local
fn xar_kt_infix_op(hn: String) -> Val {
    if ((hn == "+") || (hn == "fx+") || (hn == "f64+")) {
        "+"
    } else if ((hn == "-") || (hn == "fx-") || (hn == "f64-")) {
        "-"
    } else if ((hn == "*") || (hn == "fx*") || (hn == "f64*")) {
        "*"
    } else if ((hn == "/") || (hn == "fx/") || (hn == "f64/")) {
        "/"
    } else if ((hn == "mod") || (hn == "fxmod")) {
        "%"
    } else if (hn == "fxand") {
        "and"
    } else if (hn == "fxor") {
        "or"
    } else if (hn == "fxxor") {
        "xor"
    } else if (hn == "fxshl") {
        "shl"
    } else if (hn == "fxshr") {
        "shr"
    } else if ((hn == "<") || (hn == "fx<") || (hn == "f64<")) {
        "<"
    } else if ((hn == "<=") || (hn == "fx<=") || (hn == "f64<=")) {
        "<="
    } else if ((hn == ">") || (hn == "fx>") || (hn == "f64>")) {
        ">"
    } else if ((hn == ">=") || (hn == "fx>=") || (hn == "f64>=")) {
        ">="
    } else if ((hn == "=") || (hn == "fx=") || (hn == "f64=") || (hn == "eq") || (hn == "equal")) {
        "=="
    } else {
        None
    }
}

/// Check whether a Kotlin infix operator is a comparison requiring chained `&&` for 3+ operands.
// local
fn xar_kt_cmp_op_p(op: String) -> bool {
    ((op == "<") || ((op == "<=") || ((op == ">") || ((op == ">=") || (op == "==")))))
}

/// Expand variadic comparisons into pairwise Kotlin `&&` conjunctions.
// local
fn xar_kt_render_cmp_chain(op: String, vals: Val, acc: Val) -> String {
    if (vals.is_none() || tail(vals).is_none()) {
        string_join(reverse(acc), " && ")
    } else {
        xar_kt_render_cmp_chain(op, tail(vals), cons(concat(head(vals), " ", op, " ", head(tail(vals))), acc))
    }
}

/// Render an infix operand in Kotlin, parenthesizing nested binary or inline conditional subexpressions.
// local
fn xar_kt_render_infix_arg(arg: Val, env: Val, stbl: Val) -> String {
    let s = xar_kt_render_expr(arg, env, stbl);
    if (pairp(arg) &&
        symbolp(head(arg)) &&
        (!((s.len() >= 5) && al_truthy(&(string_eq_at(s, 0, "run {"))))) &&
        al_truthy(&({
            let h = head(arg).to_string();
            if (!xar_kt_infix_op(h).is_none()) {
                true
            } else {
                al_or(xar_str_eq2(h, "and", "or"), || ((h == "if") || (h == "null")))
            }
        }))) {
        concat("(", s, ")")
    } else {
        s
    }
}

/// Render a list of infix operands in Kotlin with precedence-safe parenthesization.
// local
fn xar_kt_render_infix_args(xs: Val, env: Val, stbl: Val, acc: Val) -> Val {
    if (!pairp(xs)) {
        reverse(acc)
    } else {
        xar_kt_render_infix_args(tail(xs), env, stbl, cons(xar_kt_render_infix_arg(head(xs), env, stbl), acc))
    }
}

/// Render an Alien infix call in Kotlin, handling 0-ary identities, unary negation, and comparison chains.
// local
fn xar_kt_render_infix(hn: String, args: Val, env: Val, stbl: Val) -> String {
    let op = xar_kt_infix_op(hn);
    let n = xar_proper_list_len(args);
    if (n == 0) {
        if ((hn == "+") || (hn == "fx+") || (hn == "f64+")) {
            "0L"
        } else if ((hn == "*") || (hn == "fx*") || (hn == "f64*")) {
            "1L"
        } else {
            concat(xar_kt_sanitize_ident(hn, xar_env_kw(env)), "()")
        }
    } else if (n == 1) {
        let a0 = xar_kt_render_expr(head(args), env, stbl);
        if ((hn == "-") || (hn == "fx-") || (hn == "f64-")) {
            concat("-", xar_kt_wrap_recv(a0))
        } else if ((hn == "+") ||
            (hn == "fx+") ||
            (hn == "f64+") ||
            (hn == "*") ||
            (hn == "fx*") ||
            (hn == "f64*")) {
            a0
        } else {
            concat(xar_kt_sanitize_ident(hn, xar_env_kw(env)), "(", a0, ")")
        }
    } else if (al_truthy(&(xar_kt_cmp_op_p(op))) && (n >= 3)) {
        xar_kt_render_cmp_chain(op, xar_kt_render_infix_args(args, env, stbl, None), None)
    } else {
        let vals = xar_kt_render_infix_args(args, env, stbl, None);
        string_join(vals, concat(" ", op, " "))
    }
}

/// Pair alternating key/value expressions into Kotlin `k to v` map entries.
// local
fn xar_kt_map_pairs(vals: Val, acc: Val) -> Val {
    if vals.is_none() {
        reverse(acc)
    } else {
        let k = head(vals);
        let v = al_list_head_or(tail(vals), "null");
        let rem = (if pairp(tail(vals)) { tail(tail(vals)) } else { None });
        xar_kt_map_pairs(rem, cons(concat(k, " to ", v), acc))
    }
}

/// Render `(map k1 v1 ...)` as Kotlin `emptyMap()` or `mapOf(k1 to v1, ...)`.
// local
fn xar_kt_render_map_expr(args: Val, env: Val, stbl: Val) -> String {
    if args.is_none() {
        "emptyMap()"
    } else {
        xar_fmt_delim(
            "mapOf(",
            ")",
            xar_kt_map_pairs(xar_kt_render_expr_list(args, env, stbl, None), None),
            "    ",
            None,
            96
        )
    }
}

/// Look up a prescanned Kotlin helper table entry using both module-resolved and bare lowercase keys.
pub fn xar_kt_prescan_lookup(tbl: String, hn: String, env: Val, stbl: Val) -> Val {
    if stbl.is_none() {
        None
    } else {
        let m = stbl.get(tbl);
        if m.is_none() {
            None
        } else {
            let (tmod, mem) = xar_resolve_mod_sym(hn, None, env, stbl);
            let k1 = (if tmod.is_none() { string_downcase(hn) } else { concat(tmod, "/", string_downcase(mem)) });
            let h1 = m.get(k1);
            if (!h1.is_none()) {
                h1
            } else {
                let cm = xar_env_curmod(env);
                let h2 = (if cm.is_none() { None } else { m.get(concat(cm, "/", string_downcase(hn))) });
                if (!h2.is_none()) {
                    h2
                } else {
                    m.get(string_downcase(hn))
                }
            }
        }
    }
}

/// Qualify a prescanned Kotlin type name with its `object` namespace when referenced from outside that module.
pub fn xar_kt_qual_type(owner_mod: Val, tname: String, env: Val, kw: Val) -> String {
    let cm = xar_env_curmod(env);
    if (owner_mod.is_none() || ((!cm.is_none()) && (cm == owner_mod))) {
        tname
    } else {
        concat(xar_kt_mod_ns(owner_mod, kw), ".", tname)
    }
}

/// Try rendering a prescanned struct constructor, property accessor, `.copy(...)` updater, predicate, or ADT constructor in Kotlin.
// local
fn xar_kt_try_struct_or_adt_call(hn: String, args: Val, n: i64, env: Val, stbl: Val) -> Val {
    let kw = xar_env_kw(env);
    let ctor = xar_kt_prescan_lookup("__kt_ctors", hn, env, stbl);
    let acc = if (ctor.is_none() && (n == 1)) {
        xar_kt_prescan_lookup("__kt_accs", hn, env, stbl)
    } else {
        None
    };
    let upd = if (ctor.is_none() && acc.is_none() && (n == 2)) {
        xar_kt_prescan_lookup("__kt_upds", hn, env, stbl)
    } else {
        None
    };
    let pred = if (ctor.is_none() && acc.is_none() && upd.is_none() && (n == 1)) {
        xar_kt_prescan_lookup("__kt_preds", hn, env, stbl)
    } else {
        None
    };
    let vinfo = if (ctor.is_none() && acc.is_none() && upd.is_none() && pred.is_none()) {
        xar_kt_prescan_lookup("__kt_adts", hn, env, stbl)
    } else {
        None
    };
    if (!ctor.is_none()) {
        let sname = xar_kt_qual_type(al_at(ctor, 0), al_at(ctor, 1), env, kw);
        let vals = xar_kt_render_expr_list(args, env, stbl, None);
        concat(sname, "(", string_join(vals, ", "), ")")
    } else if (!acc.is_none()) {
        concat(xar_kt_wrap_recv(xar_kt_render_expr(head(args), env, stbl)), ".", acc)
    } else if (!upd.is_none()) {
        concat(xar_kt_wrap_recv(xar_kt_render_expr(head(args), env, stbl)), ".copy(", upd, " = ", xar_kt_render_expr(head(tail(args)), env, stbl), ")")
    } else if (!pred.is_none()) {
        concat("(", xar_kt_wrap_recv(xar_kt_render_expr(head(args), env, stbl)), " is ", xar_kt_qual_type(al_at(pred, 0), al_at(pred, 1), env, kw), ")")
    } else if (!vinfo.is_none()) {
        let owner = xar_kt_qual_type(al_at(vinfo, 0), al_at(vinfo, 1), env, kw);
        let vcls = al_at(vinfo, 2);
        let is_obj = al_at(vinfo, 4);
        let vals = xar_kt_render_expr_list(args, env, stbl, None);
        if (vals.is_none() && al_truthy(&(is_obj))) {
            concat(owner, ".", vcls)
        } else {
            concat(owner, ".", vcls, "(", string_join(vals, ", "), ")")
        }
    } else {
        None
    }
}

/// Wrap a statement-oriented Alien form in a Kotlin `run { ... }` expression block.
pub fn xar_kt_render_iife(expr: Val, env: Val, stbl: Val) -> String {
    let bstr = xar_kt_render_stmts(vec![expr], "expr", 1, env, stbl, None);
    concat("run {\n", bstr, "}")
}

/// Format Kotlin lambda parameters (`x: Long, y: String` or bare `x, y` when untyped).
// local
fn xar_kt_fmt_lambda_params(pnames: Val, ptypes: Val, acc: Val) -> String {
    if pnames.is_none() {
        string_join(reverse(acc), ", ")
    } else {
        let nm = head(pnames);
        let ty = head(ptypes);
        let entry = (if (ty == "Any?") { nm } else { concat(nm, ": ", ty) });
        xar_kt_fmt_lambda_params(tail(pnames), tail(ptypes), cons(entry, acc))
    }
}

/// Render a Kotlin lambda expression `{ x -> ... }`, keeping simple 1-expression lambdas inline.
// local
fn xar_kt_render_lambda_expr(params: Val, rest: Val, env: Val, stbl: Val) -> String {
    let (_has_ret, _raw_ret, body) = xar_split_defun_body(rest);
    let (pnames, ptypes, _hr, _preqs, _uniqs, env2) = xar_kt_bind_params(params, None, env, stbl);
    let stbl2 = xar_kt_record_param_types(pnames, ptypes, stbl);
    let pstr = xar_kt_fmt_lambda_params(pnames, ptypes, None);
    let hdr = (if pnames.is_none() { "" } else { concat(pstr, " ->") });
    let b1 = (if body.is_none() { vec![None] } else { body });
    if (tail(b1).is_none() && (!al_truthy(&(xar_go_compound_form_p(head(b1)))))) {
        let es = xar_kt_render_expr(head(b1), env2, stbl2);
        if ((string_find(es, "\n", 0) < 0) && (al_wrap((hdr.len() + es.len())) <= 84)) {
            if (hdr.len() == 0) {
                concat("{ ", es, " }")
            } else {
                concat("{ ", hdr, " ", es, " }")
            }
        } else {
            concat("{", (if (hdr.len() == 0) { "" } else { concat(" ", hdr) }), "\n", xar_kt_render_stmts(b1, "expr", 1, env2, stbl2, None), "}")
        }
    } else {
        concat("{", (if (hdr.len() == 0) { "" } else { concat(" ", hdr) }), "\n", xar_kt_render_stmts(b1, "expr", 1, env2, stbl2, None), "}")
    }
}

/// Render a Kotlin multi-value constructor (`Pair`, `Triple`, or `listOf`).
pub fn xar_kt_render_values_expr(vals: Val) -> String {
    let n = xar_proper_list_len(vals);
    if (n == 0) {
        "Unit"
    } else if (n == 1) {
        head(vals)
    } else if (n == 2) {
        concat("Pair(", head(vals), ", ", head(tail(vals)), ")")
    } else if (n == 3) {
        concat("Triple(", head(vals), ", ", head(tail(vals)), ", ", nth(2, vals), ")")
    } else {
        xar_fmt_delim_packed("listOf(", ")", vals, "    ", None, 96)
    }
}

/// Render a Kotlin array/list index expression as `Int` (`0` for literals, `idx.toInt()` for expressions).
// local
fn xar_kt_render_idx_expr(e: Val, env: Val, stbl: Val) -> String {
    if (numberp(e) && (e >= -2147483648) && (e <= 2147483647)) {
        e.to_string()
    } else {
        concat(xar_kt_wrap_recv(xar_kt_render_expr(e, env, stbl)), ".toInt()")
    }
}

/// Render a typed-vector or generic `vec-make` call as an idiomatic Kotlin array/list constructor.
// local
fn xar_kt_render_vec_make(hn: String, cnt: Val, fill: Val, env: Val, stbl: Val) -> String {
    let nstr = xar_kt_render_idx_expr(cnt, env, stbl);
    if (hn == "i64-vec-make") {
        concat("LongArray(", nstr, ") { ", xar_kt_render_expr(fill, env, stbl), " }")
    } else if (hn == "f64-vec-make") {
        concat("DoubleArray(", nstr, ") { ", xar_kt_render_expr(fill, env, stbl), " }")
    } else if (hn == "i32-vec-make") {
        concat("IntArray(", nstr, ") { ", xar_kt_render_idx_expr(fill, env, stbl), " }")
    } else if (hn == "f32-vec-make") {
        concat("FloatArray(", nstr, ") { ", xar_kt_wrap_recv(xar_kt_render_expr(fill, env, stbl)), ".toFloat() }")
    } else if (hn == "u8-vec-make") {
        concat("ByteArray(", nstr, ") { ", xar_kt_wrap_recv(xar_kt_render_expr(fill, env, stbl)), ".toByte() }")
    } else {
        concat("List(", nstr, ") { ", xar_kt_render_expr(fill, env, stbl), " }")
    }
}

/// Render a quasiquoted list into a Kotlin `listOf(...)` or `Pair` chain while threading quasiquote depth.
// local
fn xar_kt_render_qq_list(xs: Val, env: Val, stbl: Val, depth: i64, acc: Val) -> String {
    if xs.is_none() {
        if acc.is_none() {
            "emptyList()"
        } else {
            xar_fmt_delim_packed("listOf(", ")", reverse(acc), "    ", None, 96)
        }
    } else if pairp(xs) {
        xar_kt_render_qq_list(tail(xs), env, stbl, depth, cons(xar_kt_render_qq(head(xs), env, stbl, depth), acc))
    } else {
        xar_kt_fold_cons(acc, xar_kt_render_qq(xs, env, stbl, depth))
    }
}

/// Render a quasiquoted template into Kotlin data expressions, evaluating `,x` / `,@x` only at depth 1.
pub fn xar_kt_render_qq(q: Val, env: Val, stbl: Val, depth: i64) -> String {
    if q.is_none() {
        "null"
    } else if al_eq(q, true) {
        "true"
    } else if numberp(q) {
        xar_kt_int_lit(q)
    } else if f64p(q) {
        xar_kt_f64_lit(q)
    } else if stringp(q) {
        xar_kt_escape_str(q)
    } else if symbolp(q) {
        xar_kt_escape_str(q.to_string())
    } else if vecp(q) {
        xar_kt_render_qq_list(xar_vec_to_list(q), env, stbl, depth, None)
    } else if pairp(q) {
        if (symbolp(head(q)) && al_eq(head(q), sym("unquote")) && pairp(tail(q))) {
            if (depth == 1) {
                xar_kt_render_expr(head(tail(q)), env, stbl)
            } else {
                concat("listOf(\"unquote\", ", xar_kt_render_qq(head(tail(q)), env, stbl, al_wrap((depth - 1))), ")")
            }
        } else if (symbolp(head(q)) && al_eq(head(q), sym("unquote-splicing")) && pairp(tail(q))) {
            if (depth == 1) {
                concat("alUnquoteSplice(", xar_kt_render_expr(head(tail(q)), env, stbl), ")")
            } else {
                concat("listOf(\"unquote-splicing\", ", xar_kt_render_qq(head(tail(q)), env, stbl, al_wrap((depth - 1))), ")")
            }
        } else if (symbolp(head(q)) && al_eq(head(q), sym("quasiquote")) && pairp(tail(q))) {
            concat("listOf(\"quasiquote\", ", xar_kt_render_qq(head(tail(q)), env, stbl, al_wrap((depth + 1))), ")")
        } else if (symbolp(head(q)) && al_eq(head(q), sym("__xa_vec_lit"))) {
            xar_kt_render_qq_list(tail(q), env, stbl, depth, None)
        } else {
            xar_kt_render_qq_list(q, env, stbl, depth, None)
        }
    } else {
        xar_kt_escape_str(format_sexp(q))
    }
}

/// Render Kotlin collection, string, and conversion builtin expressions, returning nil if unhandled.
// local
fn xar_kt_render_std_builtin(hn: String, args: Val, n: i64, env: Val, stbl: Val) -> Val {
    if al_truthy(&(xar_str_eq2(hn, "and", "or"))) {
        if (!pairp(args)) {
            if (hn == "and") {
                "true"
            } else {
                "false"
            }
        } else if ((n == 1) || (!pairp(tail(args)))) {
            xar_kt_render_expr(head(args), env, stbl)
        } else {
            xar_fmt_bin_chain(
                xar_kt_render_cond_list(args, env, stbl, None),
                (if (hn == "and") { "&&" } else { "||" }),
                "    ",
                96
            )
        }
    } else if ((hn == "not") && (n == 1)) {
        xar_kt_render_cond(cons(sym("not"), args), env, stbl)
    } else if ((hn == "null") && (n == 1)) {
        concat(xar_kt_wrap_recv(xar_kt_render_expr(head(args), env, stbl)), " == null")
    } else if ((hn == "string-append") || (hn == "cat") || (hn == "str-cat")) {
        if (!pairp(args)) {
            "\"\""
        } else if (!pairp(tail(args))) {
            xar_kt_render_expr(head(args), env, stbl)
        } else {
            string_join(xar_kt_render_infix_args(args, env, stbl, None), " + ")
        }
    } else if (((hn == "str") || (hn == "int->str") || (hn == "number-to-string")) && (n == 1)) {
        concat(xar_kt_wrap_recv(xar_kt_render_expr(head(args), env, stbl)), ".toString()")
    } else if ((hn == "string-to-number") && (n == 1)) {
        concat(xar_kt_wrap_recv(xar_kt_render_expr(head(args), env, stbl)), ".toLong()")
    } else if ((hn == "int") && (n == 1)) {
        concat(xar_kt_wrap_recv(xar_kt_render_expr(head(args), env, stbl)), ".toLong()")
    } else if ((hn == "f64") && (n == 1)) {
        concat(xar_kt_wrap_recv(xar_kt_render_expr(head(args), env, stbl)), ".toDouble()")
    } else if ((hn == "f64-floor") && (n == 1)) {
        concat("kotlin.math.floor(", xar_kt_render_expr(head(args), env, stbl), ")")
    } else if ((hn == "f64-ceil") && (n == 1)) {
        concat("kotlin.math.ceil(", xar_kt_render_expr(head(args), env, stbl), ")")
    } else if ((hn == "f64-trunc") && (n == 1)) {
        concat("kotlin.math.truncate(", xar_kt_render_expr(head(args), env, stbl), ")")
    } else if ((hn == "cons") && (n == 2)) {
        concat("Pair(", xar_kt_render_expr(head(args), env, stbl), ", ", xar_kt_render_expr(head(tail(args)), env, stbl), ")")
    } else if ((hn == "car") && (n == 1)) {
        concat(xar_kt_wrap_recv(xar_kt_render_expr(head(args), env, stbl)), ".first")
    } else if ((hn == "cdr") && (n == 1)) {
        concat(xar_kt_wrap_recv(xar_kt_render_expr(head(args), env, stbl)), ".second")
    } else if (((hn == "list") || (hn == "vec") || (hn == "__xa_vec_lit")) && (n == 0)) {
        "emptyList()"
    } else if ((hn == "list") || (hn == "vec") || (hn == "__xa_vec_lit")) {
        xar_fmt_delim_packed(
            "listOf(",
            ")",
            xar_kt_render_expr_list(args, env, stbl, None),
            "    ",
            None,
            96
        )
    } else if ((hn == "make-map") && (n == 0)) {
        "emptyMap()"
    } else if (hn == "map") {
        xar_kt_render_map_expr(args, env, stbl)
    } else if (((hn == "vec-make") ||
            (hn == "i64-vec-make") ||
            (hn == "f64-vec-make") ||
            (hn == "i32-vec-make") ||
            (hn == "f32-vec-make") ||
            (hn == "u8-vec-make")) &&
        (n == 2)) {
        xar_kt_render_vec_make(hn, head(args), head(tail(args)), env, stbl)
    } else if (((hn == "vec-ref") ||
            (hn == "at") ||
            (hn == "i64-vec-ref") ||
            (hn == "f64-vec-ref") ||
            (hn == "i32-vec-ref") ||
            (hn == "f32-vec-ref") ||
            (hn == "u8-vec-ref")) &&
        (n == 2)) {
        concat(xar_kt_wrap_recv(xar_kt_render_expr(head(args), env, stbl)), "[", xar_kt_render_idx_expr(head(tail(args)), env, stbl), "]")
    } else if (((hn == "map-get") || (hn == "get")) && (n == 2)) {
        al_or(
            xar_t15_kt_record_get(head(args), head(tail(args)), env, stbl),
            || concat(xar_kt_wrap_recv(xar_kt_render_expr(head(args), env, stbl)), "[", xar_kt_render_expr(head(tail(args)), env, stbl), "]")
        )
    } else if (((hn == "map-get-or") || (hn == "get-or")) && (n == 3)) {
        al_or(
            xar_t15_kt_record_get_or(head(args), head(tail(args)), head(tail(tail(args))), env, stbl),
            || concat(xar_kt_wrap_recv(xar_kt_render_expr(head(args), env, stbl)), ".getOrDefault(", xar_kt_render_expr(head(tail(args)), env, stbl), ", ", xar_kt_render_expr(head(tail(tail(args))), env, stbl), ")")
        )
    } else if (al_truthy(&(xar_str_eq2(hn, "has", "map-has"))) && (n == 2)) {
        concat(xar_kt_wrap_recv(xar_kt_render_expr(head(args), env, stbl)), ".containsKey(", xar_kt_render_expr(head(tail(args)), env, stbl), ")")
    } else if (al_truthy(&(xar_str_eq2(hn, "put", "map-put"))) && (n == 3)) {
        concat("(", xar_kt_wrap_recv(xar_kt_render_expr(head(args), env, stbl)), " + (", xar_kt_render_expr(head(tail(args)), env, stbl), " to ", xar_kt_render_expr(head(tail(tail(args))), env, stbl), "))")
    } else if (al_truthy(&(xar_str_eq2(hn, "del", "map-del"))) && (n == 2)) {
        concat("(", xar_kt_wrap_recv(xar_kt_render_expr(head(args), env, stbl)), " - ", xar_kt_render_expr(head(tail(args)), env, stbl), ")")
    } else if ((hn == "map-fold") && (n == 3)) {
        let (fn_nm, e1) = xar_kt_env_alloc(sym("mf_fn"), env);
        let (init_nm, e2) = xar_kt_env_alloc(sym("mf_init"), e1);
        let (map_nm, e3) = xar_kt_env_alloc(sym("mf_map"), e2);
        let (acc_nm, e4) = xar_kt_env_alloc(sym("mf_acc"), e3);
        let (kv_nm, _e5) = xar_kt_env_alloc(sym("mf_kv"), e4);
        concat("run { val ", fn_nm, " = ", xar_kt_render_expr(head(args), env, stbl), "; val ", init_nm, " = ", xar_kt_render_expr(head(tail(args)), env, stbl), "; val ", map_nm, " = ", xar_kt_render_expr(head(tail(tail(args))), env, stbl), "; ", map_nm, ".entries.fold(", init_nm, ") { ", acc_nm, ", ", kv_nm, " -> ", fn_nm, "(", acc_nm, ", ", kv_nm, ".key, ", kv_nm, ".value) } }")
    } else if ((hn == "string-length") && (n == 1)) {
        concat(xar_kt_wrap_recv(xar_kt_render_expr(head(args), env, stbl)), ".length")
    } else if ((hn == "len") && (n == 1)) {
        let a0 = head(args);
        concat(xar_kt_wrap_recv(xar_kt_render_expr(a0, env, stbl)), (if al_truthy(&(xar_kt_str_expr_p(a0, env, stbl))) { ".length" } else { ".size" }))
    } else if (((hn == "vec-len") ||
            (hn == "map-len") ||
            (hn == "length") ||
            (hn == "i64-vec-len") ||
            (hn == "f64-vec-len") ||
            (hn == "i32-vec-len") ||
            (hn == "f32-vec-len") ||
            (hn == "u8-vec-len")) &&
        (n == 1)) {
        concat(xar_kt_wrap_recv(xar_kt_render_expr(head(args), env, stbl)), ".size")
    } else if ((hn == "print") && (n == 1)) {
        concat("println(", xar_kt_render_expr(head(args), env, stbl), ")")
    } else if ((hn == "print") && (n > 1)) {
        concat("println(listOf(", string_join(xar_kt_render_expr_list(args, env, stbl, None), ", "), ").joinToString(\" \"))")
    } else {
        None
    }
}

/// Dispatch symbol-headed call expressions to Kotlin special forms, builtins, struct/ADT ops, or user calls.
// local
fn xar_kt_render_builtin_expr(expr: Val, env: Val, stbl: Val) -> String {
    let hd = head(expr);
    let args = tail(expr);
    let hn = hd.to_string();
    let n = xar_proper_list_len(args);
    if (hn == "__xar_t15_call") {
        xar_t15_kt_render_call(args, env, stbl)
    } else if (hn == "__xar_t15_generic") {
        xar_t15_kt_render_generic_call(args, env, stbl)
    } else if (hn == "__xar_t18b_dyn_pack") {
        xar_t18b_kt_dyn_pack(args, env, stbl)
    } else if (hn == "__xar_t18b_dyn_call") {
        xar_t18b_kt_dyn_call(args, env, stbl)
    } else if (hn == "__xar_t21_vecop") {
        xar_t21_render_kotlin(args, env, stbl)
    } else if ((!al_truthy(&(xar_go_special_head_p(hn)))) && (!xar_env_rmap(env).get(hn).is_none())) {
        xar_fmt_delim_packed(
            concat(xar_kt_env_lookup(hn, env, stbl), "("),
            ")",
            xar_kt_render_expr_list(args, env, stbl, None),
            "    ",
            None,
            96
        )
    } else if (hn == "quote") {
        if pairp(args) {
            xar_kt_render_quote(head(args))
        } else {
            "null"
        }
    } else if (hn == "quasiquote") {
        if pairp(args) {
            xar_kt_render_qq(head(args), env, stbl, 1)
        } else {
            "null"
        }
    } else if ((hn == "unquote") && (n == 1)) {
        xar_kt_render_expr(head(args), env, stbl)
    } else if ((hn == "unquote-splicing") && (n == 1)) {
        concat("alUnquoteSplice(", xar_kt_render_expr(head(args), env, stbl), ")")
    } else if (hn == "catch-return") {
        concat("alCatchReturn {\n", xar_kt_render_stmts((if args.is_none() { vec![None] } else { args }), "expr", 1, env, stbl, None), "}")
    } else if (hn == "return-val") {
        concat("alReturnVal(", (if args.is_none() { "null" } else { xar_kt_render_expr(head(args), env, stbl) }), ")")
    } else if (hn == "->>") {
        xar_kt_render_expr(xar_desugar_thread(args, env), env, stbl)
    } else if al_truthy(&(xar_kt_infix_op(hn))) {
        xar_kt_render_infix(hn, args, env, stbl)
    } else if ((hn == "if") && (n >= 2)) {
        let c = xar_kt_strip_outer_parens(xar_kt_render_cond(head(args), env, stbl));
        let th = xar_kt_render_expr(head(tail(args)), env, stbl);
        let el = (if (n >= 3) { xar_kt_render_expr(head(tail(tail(args))), env, stbl) } else { "null" });
        if (al_truthy(&(xar_str_contains_p(c, "\n"))) ||
            al_truthy(&(xar_str_contains_p(th, "\n"))) ||
            al_truthy(&(xar_str_contains_p(el, "\n")))) {
            xar_kt_render_iife(expr, env, stbl)
        } else {
            concat("if (", c, ") ", th, " else ", el)
        }
    } else if ((hn == "funcall") && (n >= 1)) {
        concat(xar_kt_wrap_recv(xar_kt_render_expr(head(args), env, stbl)), "(", string_join(xar_kt_render_expr_list(tail(args), env, stbl, None), ", "), ")")
    } else if (hn == "values") {
        xar_kt_render_values_expr(xar_kt_render_expr_list(args, env, stbl, None))
    } else if (hn == "lambda") {
        if pairp(args) {
            xar_kt_render_lambda_expr(head(args), tail(args), env, stbl)
        } else {
            xar_kt_render_lambda_expr(None, None, env, stbl)
        }
    } else if (hn == "error") {
        let vals = xar_kt_render_expr_list(args, env, stbl, None);
        concat("error(", al_list_head_or(vals, "\"error\""), ")")
    } else if ((hn == "let") ||
        (hn == "par-let") ||
        (hn == "let*") ||
        (hn == "mv-let") ||
        (hn == "bind") ||
        (hn == "progn") ||
        (hn == "with-arena") ||
        (hn == "cond") ||
        (hn == "case") ||
        (hn == "match") ||
        (hn == "recv-match") ||
        (hn == "setq") ||
        (hn == "while")) {
        xar_kt_render_iife(expr, env, stbl)
    } else {
        let std = xar_kt_render_std_builtin(hn, args, n, env, stbl);
        if (!std.is_none()) {
            std
        } else if al_truthy(&(xar_t21a_call_p(hn, env, stbl))) {
            xar_t21a_kt_call(hn, args, env, stbl)
        } else {
            let sa = xar_kt_try_struct_or_adt_call(hn, args, n, env, stbl);
            if (!sa.is_none()) {
                sa
            } else {
                xar_fmt_delim_packed(
                    concat(xar_kt_env_lookup(hn, env, stbl), "("),
                    ")",
                    xar_kt_render_expr_list(args, env, stbl, None),
                    "    ",
                    None,
                    96
                )
            }
        }
    }
}

/// Render any Alien expression in value position to an idiomatic Kotlin expression string.
pub fn xar_kt_render_expr(expr: Val, env: Val, stbl: Val) -> String {
    if al_truthy(&(xar_t18_marker_p(expr))) {
        xar_t18_expr(expr, env, stbl, "kotlin")
    } else if expr.is_none() {
        "null"
    } else if (al_eq(expr, true) && xar_env_rmap(env).get("t").is_none()) {
        "true"
    } else if numberp(expr) {
        xar_kt_int_lit(expr)
    } else if f64p(expr) {
        xar_kt_f64_lit(expr)
    } else if stringp(expr) {
        xar_kt_escape_str(expr)
    } else if symbolp(expr) {
        let raw = expr.to_string();
        if xar_env_rmap(env).get(raw).is_none() {
            let vinfo = xar_kt_prescan_lookup("__kt_adts", raw, env, stbl);
            if ((!vinfo.is_none()) && al_truthy(&(al_at(vinfo, 3)))) {
                let owner = xar_kt_qual_type(al_at(vinfo, 0), al_at(vinfo, 1), env, xar_env_kw(env));
                let vcls = al_at(vinfo, 2);
                if al_truthy(&(al_at(vinfo, 4))) {
                    concat(owner, ".", vcls)
                } else {
                    concat(owner, ".", vcls, "()")
                }
            } else {
                xar_kt_env_lookup(raw, env, stbl)
            }
        } else {
            xar_kt_env_lookup(raw, env, stbl)
        }
    } else if vecp(expr) {
        let vals = xar_kt_render_expr_list(xar_vec_to_list(expr), env, stbl, None);
        if vals.is_none() {
            "emptyList()"
        } else {
            xar_fmt_delim_packed("listOf(", ")", vals, "    ", None, 96)
        }
    } else if pairp(expr) {
        if symbolp(head(expr)) {
            xar_kt_render_builtin_expr(expr, env, stbl)
        } else {
            xar_fmt_delim_packed(
                concat(xar_kt_wrap_recv(xar_kt_render_expr(head(expr), env, stbl)), "("),
                ")",
                xar_kt_render_expr_list(tail(expr), env, stbl, None),
                "    ",
                None,
                96
            )
        }
    } else {
        "null"
    }
}

