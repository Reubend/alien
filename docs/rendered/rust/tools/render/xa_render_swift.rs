// [Alien pure view (rust) | 77 fns, 0 structs | 0 effectful]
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

/// Return 4-space indentation for a Swift nesting level, fast-pathing depths 0..6.
pub fn xar_sw_indent(lvl: i64) -> String {
    xar_indent(lvl)
}

/// Format a byte as a Swift `\u{NN}` scalar escape for ASCII control bytes or invalid UTF-8 bytes.
// local
fn xar_sw_u_byte(cc: i64) -> String {
    concat("\\u{", xar_hex_nibble(((cc >> 4) & 15)), xar_hex_nibble((cc & 15)), "}")
}

/// Map ASCII control characters, quotes, and backslashes to canonical Swift string escapes.
// local
fn xar_sw_esc_ascii(cc: i64) -> String {
    match cc {
        0 => {
            "\\0"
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
        92 => {
            "\\\\"
        }
        _ => {
            xar_sw_u_byte(cc)
        }
    }
}

/// Tail-recursively build a Swift double-quoted string literal preserving valid UTF-8 and escaping control/raw bytes.
// local
fn xar_sw_escape_str_loop(s: String, i: i64, n: i64, seg: i64, acc: Val) -> String {
    if (i >= n) {
        bytes_concat(cons("\"", reverse(cons("\"", xar_cge_flush(s, seg, i, acc)))))
    } else {
        let cc = al_at(s, i);
        if (cc < 128) {
            if ((cc == 34) || (cc == 92) || (cc < 32) || (cc == 127)) {
                xar_sw_escape_str_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), cons(xar_sw_esc_ascii(cc), xar_cge_flush(s, seg, i, acc)))
            } else {
                xar_sw_escape_str_loop(s, al_wrap((i + 1)), n, seg, acc)
            }
        } else {
            let k = xar_utf8_seq_len(s, i, n);
            if (k > 0) {
                xar_sw_escape_str_loop(s, al_wrap((i + k)), n, seg, acc)
            } else {
                xar_sw_escape_str_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), cons(xar_sw_u_byte(cc), xar_cge_flush(s, seg, i, acc)))
            }
        }
    }
}

/// Wrap a byte string in a Swift double-quoted string literal safe against interpolation and raw bytes.
pub fn xar_sw_escape_str(s: String) -> String {
    xar_sw_escape_str_loop(s, 0, s.len(), 0, None)
}

/// Neutralize both `*/` and `/*` (plus NUL/newlines/bad UTF-8) inside nested Swift/Kotlin block comments.
// local
fn xar_sk_sanitize_blk_loop(s: String, i: i64, n: i64, seg: i64, acc: Val) -> String {
    if (i >= n) {
        if (acc.is_none() && (seg == 0)) {
            s
        } else {
            bytes_concat(reverse(xar_cge_flush(s, seg, i, acc)))
        }
    } else {
        let cc = al_at(s, i);
        if ((cc == 0) || (cc == 10) || (cc == 13)) {
            xar_sk_sanitize_blk_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), cons(" ", xar_cge_flush(s, seg, i, acc)))
        } else if ((al_wrap((i + 1)) < n) &&
            al_truthy(&({
                let d = al_at(s, al_wrap((i + 1)));
                (((cc == 42) && (d == 47)) || ((cc == 47) && (d == 42)))
            }))) {
            xar_sk_sanitize_blk_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), cons(" ", xar_cge_flush(s, seg, al_wrap((i + 1)), acc)))
        } else if al_truthy(&(xar_core_m_ls_ps_p(s, i, n, cc))) {
            xar_sk_sanitize_blk_loop(s, al_wrap((i + 3)), n, al_wrap((i + 3)), cons(" ", xar_cge_flush(s, seg, i, acc)))
        } else if (cc >= 128) {
            let bk = xar_cpp_bidi_len(s, i, n);
            if (bk > 0) {
                xar_sk_sanitize_blk_loop(s, al_wrap((i + bk)), n, al_wrap((i + bk)), cons("?", xar_cge_flush(s, seg, i, acc)))
            } else {
                let k = xar_utf8_seq_len(s, i, n);
                if (k > 0) {
                    xar_sk_sanitize_blk_loop(s, al_wrap((i + k)), n, seg, acc)
                } else {
                    xar_sk_sanitize_blk_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), cons("?", xar_cge_flush(s, seg, i, acc)))
                }
            }
        } else {
            xar_sk_sanitize_blk_loop(s, al_wrap((i + 1)), n, seg, acc)
        }
    }
}

/// Make text safe inside a Swift or Kotlin block comment (where `/*` nests).
pub fn xar_sk_sanitize_blk_cmt(s: String) -> String {
    xar_sk_sanitize_blk_loop(s, 0, s.len(), 0, None)
}

/// Skip a Swift/Kotlin nested `/* ... */` block comment starting right after its opening `/*`.
// local
fn xar_sk_skip_blk_cmt(s: String, i: i64, n: i64, cdepth: i64) -> i64 {
    if ((cdepth <= 0) || (i >= n)) {
        i
    } else if ((al_wrap((i + 2)) <= n) && al_truthy(&(string_eq_at(s, i, "/*")))) {
        xar_sk_skip_blk_cmt(s, al_wrap((i + 2)), n, al_wrap((cdepth + 1)))
    } else if ((al_wrap((i + 2)) <= n) && al_truthy(&(string_eq_at(s, i, "*/")))) {
        xar_sk_skip_blk_cmt(s, al_wrap((i + 2)), n, al_wrap((cdepth - 1)))
    } else {
        xar_sk_skip_blk_cmt(s, al_wrap((i + 1)), n, cdepth)
    }
}

/// Index of the first top-level ` /* ` trailing comment outside every `[...]`, `<...>`, and `(...)`
/// of rendered Swift/Kotlin type `s` (ignoring `->` and nested `/* ... */`), or -1.
// local
fn xar_sk_top_cmt(s: String, i: i64, n: i64, depth: i64) -> i64 {
    if (i >= n) {
        -1
    } else if ((depth == 0) && (al_wrap((i + 4)) <= n) && al_truthy(&(string_eq_at(s, i, " /* ")))) {
        i
    } else if ((al_wrap((i + 2)) <= n) && al_truthy(&(string_eq_at(s, i, "/*")))) {
        xar_sk_top_cmt(s, xar_sk_skip_blk_cmt(s, al_wrap((i + 2)), n, 1), n, depth)
    } else if ((al_wrap((i + 2)) <= n) && al_truthy(&(string_eq_at(s, i, "->")))) {
        xar_sk_top_cmt(s, al_wrap((i + 2)), n, depth)
    } else if al_truthy(&({
        let c = al_at(s, i);
        ((c == 91) || ((c == 60) || (c == 40)))
    })) {
        xar_sk_top_cmt(s, al_wrap((i + 1)), n, al_wrap((depth + 1)))
    } else if al_truthy(&({
        let c = al_at(s, i);
        ((c == 93) || ((c == 62) || (c == 41)))
    })) {
        xar_sk_top_cmt(s, al_wrap((i + 1)), n, (if (depth > 0) { al_wrap((depth - 1)) } else { 0 }))
    } else {
        xar_sk_top_cmt(s, al_wrap((i + 1)), n, depth)
    }
}

/// True when `->` appears at top level (outside `[...]`, `<...>`, `(...)`, and `/* ... */`) in Swift/Kotlin type `s`.
// local
fn xar_sk_top_arrow_p(s: String, i: i64, n: i64, depth: i64) -> bool {
    if (i >= n) {
        None
    } else if ((al_wrap((i + 2)) <= n) && al_truthy(&(string_eq_at(s, i, "/*")))) {
        xar_sk_top_arrow_p(s, xar_sk_skip_blk_cmt(s, al_wrap((i + 2)), n, 1), n, depth)
    } else if ((al_wrap((i + 2)) <= n) && al_truthy(&(string_eq_at(s, i, "->")))) {
        if (depth == 0) {
            true
        } else {
            xar_sk_top_arrow_p(s, al_wrap((i + 2)), n, depth)
        }
    } else if al_truthy(&({
        let c = al_at(s, i);
        ((c == 91) || ((c == 60) || (c == 40)))
    })) {
        xar_sk_top_arrow_p(s, al_wrap((i + 1)), n, al_wrap((depth + 1)))
    } else if al_truthy(&({
        let c = al_at(s, i);
        ((c == 93) || ((c == 62) || (c == 41)))
    })) {
        xar_sk_top_arrow_p(s, al_wrap((i + 1)), n, (if (depth > 0) { al_wrap((depth - 1)) } else { 0 }))
    } else {
        xar_sk_top_arrow_p(s, al_wrap((i + 1)), n, depth)
    }
}

/// Insert `?` on a rendered Swift/Kotlin type before any top-level trailing ` /* ... */` comment, avoiding `??`.
pub fn xar_sk_make_optional(inner: String) -> String {
    let n = inner.len();
    let cp = xar_sk_top_cmt(inner, 0, n, 0);
    let base = if (cp >= 0) {
        (&inner[0..cp] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    } else {
        inner
    };
    let tail_2 = if (cp >= 0) {
        (&inner[cp..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    } else {
        ""
    };
    let blen = base.len();
    let opt = (if al_truthy(&(xar_sk_top_arrow_p(base, 0, blen, 0))) { concat("(", base, ")?") } else { (if ((blen > 0) && (al_at(base, al_wrap((blen - 1))) == 63)) { base } else { concat(base, "?") }) });
    concat(opt, tail_2)
}

/// Format a Swift/Kotlin `/* 'a | 'b */` singleton symbol comment with nested `/*` and `*/` neutralized.
pub fn xar_sk_sym_cmt(names: Val) -> String {
    let joined = string_join(
        xar_map_list(
            names,
            (|n| {
                concat("'", n)
            })
        ),
        " | "
    );
    concat(" /* ", xar_sk_sanitize_blk_cmt(joined), " */")
}

/// Pre-scan an AST form list to collect every `(setq sym ...)` target symbol string into a map for mutability checks.
pub fn xar_sk_collect_muts(forms: Val, acc: Val) -> HashMap<Val, Val> {
    if (!pairp(forms)) {
        acc
    } else {
        let a = head(forms);
        if symbolp(a) {
            if al_eq(a, sym("quote")) {
                acc
            } else if (al_eq(a, sym("setq")) && pairp(tail(forms)) && symbolp(head(tail(forms)))) {
                let s = head(tail(forms)).to_string();
                let acc1 = (if acc.contains_key(s) { acc } else { map_put(acc, s, true) });
                xar_sk_collect_muts(tail(tail(forms)), acc1)
            } else {
                xar_sk_collect_muts(tail(forms), acc)
            }
        } else if pairp(a) {
            xar_sk_collect_muts(tail(forms), xar_sk_collect_muts(a, acc))
        } else {
            xar_sk_collect_muts(tail(forms), acc)
        }
    }
}

/// Check whether a local symbol is mutated by `setq` in `scope-forms`, using `stbl[key]` as an O(1) fast-path filter.
pub fn xar_sk_sym_mut_p(sym_2: Val, scope_forms: Val, key: String, stbl: Val) -> bool {
    if (!symbolp(sym_2)) {
        None
    } else {
        let m = (if stbl.is_none() { None } else { stbl.get(key) });
        if m.is_none() {
            (xar_sk_collect_muts(scope_forms, HashMap::new())).contains_key(sym_2.to_string())
        } else {
            (
                m.contains_key(sym_2.to_string()) &&
                (xar_sk_collect_muts(scope_forms, HashMap::new())).contains_key(sym_2.to_string())
            )
        }
    }
}

/// Return the set of Swift reserved keywords escaped with backticks when used as identifiers.
pub fn xar_sw_kw_map() -> HashMap<Val, Val> {
    xar_list_to_set(
        vec![
            "associatedtype",
            "await",
            "class",
            "deinit",
            "enum",
            "extension",
            "fileprivate",
            "func",
            "import",
            "init",
            "inout",
            "internal",
            "let",
            "open",
            "operator",
            "private",
            "precedencegroup",
            "protocol",
            "public",
            "rethrows",
            "static",
            "struct",
            "subscript",
            "typealias",
            "var",
            "break",
            "case",
            "catch",
            "continue",
            "default",
            "defer",
            "do",
            "else",
            "fallthrough",
            "for",
            "guard",
            "if",
            "in",
            "repeat",
            "return",
            "throw",
            "switch",
            "where",
            "while",
            "Any",
            "as",
            "false",
            "is",
            "nil",
            "self",
            "Self",
            "super",
            "throws",
            "true",
            "try"
        ]
    )
}

/// Ensure a Swift identifier is non-empty, not underscore-only, does not start with a digit, and backtick-escapes keywords.
// local
fn xar_sw_fix_head(s: String, kw: Val) -> String {
    let s1 = (if ((s.len() == 0) || al_truthy(&(xar_go_all_under_p(s, 0, s.len())))) { "v_" } else { s });
    let c0 = al_at(s1, 0);
    let s2 = (if ((c0 >= 48) && (c0 <= 57)) { concat("_", s1) } else { s1 });
    if kw.contains_key(s2) {
        concat("`", s2, "`")
    } else {
        s2
    }
}

/// Sanitize each dot-separated segment of a module path into Swift PascalCase namespace segments.
// local
fn xar_sw_mod_pascal_segs(segs: Val, kw: Val, acc: Val) -> String {
    if segs.is_none() {
        bytes_concat(reverse(acc))
    } else {
        xar_sw_mod_pascal_segs(tail(segs), kw, cons(xar_sw_pascal_ident(head(segs), kw), acc))
    }
}

/// Convert a dotted Alien module name into its Swift PascalCase enum namespace identifier.
pub fn xar_sw_mod_ns(mlow: String, kw: Val) -> String {
    xar_sw_mod_pascal_segs(xar_split_dot_loop(mlow, 0, mlow.len(), 0, None), kw, None)
}

/// Compute the base lowerCamelCase Swift identifier for a raw symbol, preserving qualified `mod/member` paths.
// local
fn xar_sw_sanitize_ident_base(raw: String, kw: Val) -> String {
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
            concat(xar_sw_mod_ns(string_downcase(pfx), kw), ".", xar_sw_sanitize_ident(mem, kw))
        } else {
            xar_sw_fix_head(xar_go_san_loop(raw, 0, n, None, None), kw)
        }
    }
}

/// Look up the injective mangled Swift identifier via `scache`, `mg:` override, or base camelCase sanitization.
pub fn xar_sw_sanitize_ident(raw: String, kw: Val) -> String {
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
                xar_sw_sanitize_ident_base(raw, kw)
            }
        }
    }
}

/// Convert a raw Alien name into a keyword-safe PascalCase Swift type or generic parameter name.
pub fn xar_sw_pascal_ident(raw: String, kw: Val) -> String {
    xar_sw_fix_head(xar_pascal_loop(raw, 0, raw.len(), true, None), kw)
}

/// Convert a raw Alien identifier into a clean lowerCamelCase Swift enum case or field name.
pub fn xar_sw_member_ident(raw: String, kw: Val) -> String {
    let s = xar_go_san_loop(string_downcase(raw), 0, raw.len(), None, None);
    xar_sw_fix_head(s, kw)
}

/// Strip surrounding backticks from a Swift identifier before appending a numeric disambiguation suffix.
// local
fn xar_sw_unquote_ident(s: String) -> String {
    let n = s.len();
    if ((n >= 2) && (al_at(s, 0) == 96) && (al_at(s, al_wrap((n - 1))) == 96)) {
        (&s[1..al_wrap((n - 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    } else {
        s
    }
}

/// Precompute base Swift identifiers and a raw-to-base map in one pass for collision assignment.
// local
fn xar_sw_mangle_bases(names: Val, kw: Val, bases: Val, bmap: Val) -> Val {
    if names.is_none() {
        (bases, bmap)
    } else {
        let raw = head(names);
        let b = xar_sw_sanitize_ident_base(raw, kw);
        xar_sw_mangle_bases(tail(names), kw, map_put(bases, b, true), map_put(bmap, raw, b))
    }
}

/// Assign unique Swift identifiers across all program symbols while populating the `scache` memo table.
// local
fn xar_sw_mangle_assign(names: Val, kw: Val, bases: Val, bmap: Val, taken: Val, ov: Val, scache: Val) -> Val {
    if names.is_none() {
        (taken, ov, scache)
    } else {
        let raw = head(names);
        let b = bmap.get(raw);
        let cacheable = (bytes_find_byte(raw, 0, 47) < 0);
        if ((raw == "_") || (!taken.contains_key(b))) {
            xar_sw_mangle_assign(tail(names), kw, bases, bmap, map_put(taken, b, raw), ov, (if al_truthy(&(cacheable)) { map_put(scache, raw, b) } else { scache }))
        } else {
            let stem = xar_sw_unquote_ident(b);
            let cand = xar_mangle_fresh(stem, 2, taken, bases);
            xar_sw_mangle_assign(tail(names), kw, bases, bmap, map_put(taken, cand, raw), map_put(ov, concat("mg: ", raw), cand), (if al_truthy(&(cacheable)) { map_put(scache, raw, cand) } else { scache }))
        }
    }
}

/// Build the per-program Swift keyword, `scache`, and injective mangling table.
pub fn xar_sw_build_mangle(forms: Val, stbl: Val) -> HashMap<Val, Val> {
    let kw00 = map_put(xar_sw_kw_map(), "qm-on", true);
    let kw0 = xar_top_slash_marks(stbl, xar_merge_map(kw00, xar_qual_mods_loop(forms, HashMap::new())));
    let names = xar_collect_syms(forms, None, HashMap::new(), None);
    let taken0 = map_put(HashMap::new(), "_", true);
    let (bases, bmap) = xar_sw_mangle_bases(names, kw0, HashMap::new(), HashMap::new());
    let (taken, ov, scache) = xar_sw_mangle_assign(names, kw0, bases, bmap, taken0, HashMap::new(), HashMap::new());
    map_put(xar_mangle_marks(map_keys(taken), xar_merge_map(kw0, ov)), sym("scache"), scache)
}

/// Fetch the prebuilt Swift mangling/keyword table from `stbl`, falling back to the base keyword set.
pub fn xar_sw_stbl_kw(stbl: Val) -> HashMap<Val, Val> {
    let k = (if stbl.is_none() { None } else { stbl.get("__kw_swift") });
    if k.is_none() {
        xar_sw_kw_map()
    } else {
        k
    }
}

/// Create a fresh Swift lexical scope environment backed by the symbol table's mangling map.
pub fn xar_sw_env_empty(stbl: Val) -> Val {
    vec![HashMap::new(), HashMap::new(), xar_sw_stbl_kw(stbl), None, HashMap::new(), HashMap::new()]
}

/// Allocate a collision-free Swift local variable name, appending numeric suffixes on shadowing collisions.
pub fn xar_sw_env_alloc(raw_sym: Val, env: Val) -> Val {
    let raw = (if symbolp(raw_sym) { raw_sym.to_string() } else { "_v" });
    let kw = xar_env_kw(env);
    let base = xar_sw_sanitize_ident(raw, kw);
    let rmap = xar_env_rmap(env);
    let used = xar_env_used(env);
    let chosen = if used.contains_key(base) {
        xar_env_fresh_loop(xar_sw_unquote_ident(base), 2, used, kw)
    } else {
        base
    };
    let nrmap = map_put(rmap, raw, chosen);
    let nused = map_put(used, chosen, true);
    (chosen, vec![nrmap, nused, kw, xar_env_curmod(env), xar_env_aliases(env), xar_env_unqual(env)])
}

/// Allocate a fresh Swift local name while preserving `_` as the discard wildcard.
pub fn xar_sw_env_alloc_wild(raw_sym: Val, env: Val) -> Val {
    let raw = (if symbolp(raw_sym) { raw_sym.to_string() } else { "_" });
    if (raw == "_") {
        ("_", env)
    } else {
        xar_sw_env_alloc(raw_sym, env)
    }
}

/// Mark sanitized imported symbol names as used in the Swift scope environment.
// local
fn xar_sw_add_used_idents(ks: Val, kw: Val, used: Val) -> Val {
    if ks.is_none() {
        used
    } else {
        xar_sw_add_used_idents(tail(ks), kw, map_put(used, xar_sw_sanitize_ident(head(ks), kw), true))
    }
}

/// Update Swift scope aliases and unqualified imports from an `(import ...)` form.
pub fn xar_sw_env_apply_import(env: Val, f: Val, stbl: Val) -> Val {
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
        let u1 = xar_sw_add_used_idents(map_keys(uq1), kw, xar_env_used(env));
        xar_env_with_mod(xar_env_with_used(env, u1), xar_env_curmod(env), al1, uq1)
    }
}

/// Seed top-level or module-local function names into the Swift rename map so calls resolve cleanly.
// local
fn xar_sw_seed_def_names(forms: Val, rmap: Val, kw: Val) -> Val {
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
            xar_sw_seed_def_names(tail(forms), map_put(rmap, raw, xar_sw_sanitize_ident(raw, kw)), kw)
        } else {
            xar_sw_seed_def_names(tail(forms), rmap, kw)
        }
    }
}

/// Seed a Swift scope environment with definition names in the current top-level or module scope.
pub fn xar_sw_env_seed_top_defs(forms: Val, env: Val, stbl: Val) -> Val {
    let kw = xar_env_kw(env);
    let rm = xar_sw_seed_def_names(forms, xar_env_rmap(env), kw);
    vec![rm, xar_env_used(env), kw, xar_env_curmod(env), xar_env_aliases(env), xar_env_unqual(env)]
}

/// Resolve a type or ADT name to its Swift PascalCase identifier, qualifying cross-module references with `ModNs.`.
pub fn xar_sw_lookup_pascal(raw: String, env: Val, stbl: Val, kw: Val) -> String {
    let (tmod, mem) = xar_resolve_mod_sym(raw, true, env, stbl);
    if (!tmod.is_none()) {
        let qlow = concat(tmod, "/", string_downcase(mem));
        let hit = (if stbl.is_none() { None } else { stbl.get(concat("__pascal_", qlow)) });
        let mbase = xar_sw_fix_head((if hit.is_none() { xar_pascal_loop(mem, 0, mem.len(), true, None) } else { hit }), kw);
        let cm = xar_env_curmod(env);
        if ((!cm.is_none()) && (cm == tmod)) {
            mbase
        } else {
            concat(xar_sw_mod_ns(tmod, kw), ".", mbase)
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
            let mbase = xar_sw_fix_head((if hit.is_none() { xar_pascal_loop(mem_2, 0, mem_2.len(), true, None) } else { hit }), kw);
            concat(xar_sw_mod_ns(string_downcase(pfx), kw), ".", mbase)
        } else {
            let low = string_downcase(raw);
            let hit = (if stbl.is_none() { None } else { stbl.get(concat("__pascal_", low)) });
            let base = (if hit.is_none() { xar_pascal_loop(raw, 0, raw.len(), true, None) } else { hit });
            xar_sw_fix_head(base, kw)
        }
    }
}

/// Resolve a value/function symbol reference in Swift, honoring locals, module qualifiers, and mangling.
pub fn xar_sw_env_lookup(raw: String, env: Val, stbl: Val) -> String {
    let hit = xar_env_rmap(env).get(raw);
    if al_truthy(&(hit)) {
        hit
    } else {
        let kw = xar_env_kw(env);
        let cm = xar_env_curmod(env);
        let (tmod, mem) = xar_resolve_mod_sym(raw, None, env, stbl);
        if (!tmod.is_none()) {
            if ((!cm.is_none()) && (cm == tmod)) {
                xar_sw_sanitize_ident(mem, kw)
            } else {
                concat(xar_sw_mod_ns(tmod, kw), ".", xar_sw_sanitize_ident(mem, kw))
            }
        } else {
            xar_sw_sanitize_ident(raw, kw)
        }
    }
}

/// Map a packed Alien primitive vector head name to its Swift element type.
// local
fn xar_sw_prim_vec_elem(hn: String) -> String {
    if (hn == "f64-vec") {
        "Double"
    } else if (hn == "i64-vec") {
        "Int64"
    } else if (hn == "f32-vec") {
        "Float"
    } else if (hn == "i32-vec") {
        "Int32"
    } else if (hn == "u8-vec") {
        "UInt8"
    } else {
        "Any"
    }
}

/// Translate a list of Alien type expressions into Swift type strings.
pub fn xar_sw_render_type_list(tys: Val, kw: Val, env: Val, stbl: Val, tpset: Val, acc: Val) -> Val {
    if (!pairp(tys)) {
        reverse(acc)
    } else {
        xar_sw_render_type_list(tail(tys), kw, env, stbl, tpset, cons(xar_sw_render_type_tp(head(tys), kw, env, stbl, tpset), acc))
    }
}

/// Translate an atomic Alien type symbol into its idiomatic Swift type spelling.
// local
fn xar_sw_render_atom_type(ty: Val, kw: Val, env: Val, stbl: Val, eff_tp: Val) -> String {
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
            xar_sw_pascal_ident(nm, kw)
        }
    } else if al_truthy(&(xar_str_eq2(nm, "i64", "fixnum"))) {
        "Int64"
    } else if (nm == "int") {
        "Int"
    } else if al_truthy(&(xar_str_eq2(nm, "f64", "float"))) {
        "Double"
    } else if (nm == "f32") {
        "Float"
    } else if al_truthy(&(xar_str_eq2(nm, "bool", "boolean"))) {
        "Bool"
    } else if ((nm == "str") || (nm == "string") || (nm == "slice")) {
        "String"
    } else if al_truthy(&(xar_str_eq2(nm, "sym", "symbol"))) {
        "String"
    } else if (nm == "f64-vec") {
        "[Double]"
    } else if (nm == "i64-vec") {
        "[Int64]"
    } else if (nm == "f32-vec") {
        "[Float]"
    } else if (nm == "i32-vec") {
        "[Int32]"
    } else if (nm == "u8-vec") {
        "[UInt8]"
    } else if ((nm == "any") || (nm == "val") || (nm == "t") || (nm == "num") || (nm == "number")) {
        "Any"
    } else if ((nm == "list") || (nm == "vec") || (nm == "vector") || (nm == "pvec") || (nm == "tuple")) {
        "[Any]"
    } else if (nm == "map") {
        "[AnyHashable: Any]"
    } else if (nm == "pair") {
        "(Any, Any)"
    } else if (nm == "pid") {
        "Any /* pid */"
    } else if (nm == "future") {
        "Any /* future */"
    } else {
        xar_sw_lookup_pascal(raw_sym, env, stbl, kw)
    }
}

/// Return true when any rendered Swift union arm is optional (ends with `?`).
// local
fn xar_sw_any_opt_p(ts: XarStrlist) -> bool {
    if ts.is_none() {
        None
    } else if al_truthy(&({
        let s = head(ts);
        ((s.len() > 0) && (al_at(s, al_wrap((s.len() - 1))) == 63))
    })) {
        true
    } else {
        xar_sw_any_opt_p(tail(ts))
    }
}

/// Translate a compound Alien type form (optional, array, dictionary, tuple, function, union, generic) into Swift.
// local
fn xar_sw_render_compound_type(ty: Val, kw: Val, env: Val, stbl: Val, tpset: Val, eff_tp: Val) -> String {
    let (_isb, hn) = xar_strip_bang(string_downcase(head(ty).to_string()));
    let args = xar_strip_eff_type_args(tail(ty), hn, stbl, xar_env_to_mod_ctx(env));
    if (hn == "?") {
        let inner = (if pairp(args) { xar_sw_render_type_tp(head(args), kw, env, stbl, tpset) } else { "Any?" });
        xar_sk_make_optional(inner)
    } else if ((hn == "list") || (hn == "vec") || (hn == "pvec")) {
        let elem = (if pairp(args) { xar_sw_render_type_tp(head(args), kw, env, stbl, tpset) } else { "Any" });
        let vlen = (if (hn == "list") { -1 } else { xar_vec_tail_len(args) });
        let slen = xar_t12_len_ident(
            (if (hn == "list") { "" } else { xar_t12_vec_tail_len_sym(args, stbl, eff_tp) }),
            kw
        );
        if (slen.len() > 0) {
            concat("[", elem, "]", xar_t12_len_cmt_s(slen))
        } else if (vlen < 0) {
            concat("[", elem, "]")
        } else {
            concat("[", elem, "]", xar_len_cmt(vlen))
        }
    } else if al_truthy(&(xar_prim_vec_head_p(hn))) {
        let vlen = xar_prim_vec_len(args);
        let slen = xar_t12_len_ident(xar_t12_prim_vec_len_sym(args, stbl, eff_tp), kw);
        if (slen.len() > 0) {
            concat("[", xar_sw_prim_vec_elem(hn), "]", xar_t12_len_cmt_s(slen))
        } else if (vlen < 0) {
            concat("[", xar_sw_prim_vec_elem(hn), "]")
        } else {
            concat("[", xar_sw_prim_vec_elem(hn), "]", xar_len_cmt(vlen))
        }
    } else if (hn == "map") {
        let kt = if pairp(args) {
            xar_sw_render_type_tp(head(args), kw, env, stbl, tpset)
        } else {
            "AnyHashable"
        };
        let vt = if (pairp(args) && pairp(tail(args))) {
            xar_sw_render_type_tp(head(tail(args)), kw, env, stbl, tpset)
        } else {
            "Any"
        };
        concat("[", kt, ": ", vt, "]")
    } else if (hn == "pair") {
        let at = (if pairp(args) { xar_sw_render_type_tp(head(args), kw, env, stbl, tpset) } else { "Any" });
        let bt = if (pairp(args) && pairp(tail(args))) {
            xar_sw_render_type_tp(head(tail(args)), kw, env, stbl, tpset)
        } else {
            "Any"
        };
        concat("(", at, ", ", bt, ")")
    } else if ((hn == "tuple") || (hn == "values")) {
        let ts = xar_sw_render_type_list(args, kw, env, stbl, tpset, None);
        if ts.is_none() {
            "Void"
        } else if tail(ts).is_none() {
            head(ts)
        } else {
            concat("(", string_join(ts, ", "), ")")
        }
    } else if al_truthy(&(xar_str_eq2(hn, "fn", "function"))) {
        let ps = if (pairp(args) && al_truthy(&(xar_proper_list_p(head(args))))) {
            xar_sw_render_type_list(head(args), kw, env, stbl, tpset, None)
        } else {
            None
        };
        let rt = if (pairp(args) && pairp(tail(args))) {
            xar_sw_render_type_tp(head(tail(args)), kw, env, stbl, tpset)
        } else {
            "Any"
        };
        concat("(", string_join(ps, ", "), ") -> ", rt)
    } else if (hn == "or") {
        let sn = xar_t12_sym_union_names(xar_flatten_or_args(args));
        if (!sn.is_none()) {
            concat("String", xar_sk_sym_cmt(sn))
        } else {
            let ts = xar_dedup_strs(
                xar_strip_blk_cmts_list(
                    xar_sw_render_type_list(xar_flatten_or_args(args), kw, env, stbl, tpset, None),
                    None
                )
            );
            if ts.is_none() {
                "Any?"
            } else if tail(ts).is_none() {
                head(ts)
            } else {
                concat((if al_truthy(&(xar_sw_any_opt_p(ts))) { "Any? /* " } else { "Any /* " }), xar_sk_sanitize_blk_cmt(string_join(ts, " | ")), " */")
            }
        }
    } else if (hn == "struct") {
        if (pairp(args) && tail(args).is_none()) {
            xar_sw_render_type_tp(head(args), kw, env, stbl, tpset)
        } else {
            "Any?"
        }
    } else if al_truthy(&(xar_str_eq2(hn, "pid", "future"))) {
        if pairp(args) {
            let inner = xar_sk_sanitize_blk_cmt(xar_strip_blk_cmts(xar_sw_render_type_tp(head(args), kw, env, stbl, tpset)));
            concat("Any /* ", hn, "<", inner, "> */")
        } else {
            concat("Any /* ", hn, " */")
        }
    } else {
        let cname = xar_sw_lookup_pascal(head(ty).to_string(), env, stbl, kw);
        let ts = xar_sw_render_type_list(args, kw, env, stbl, eff_tp, None);
        if ts.is_none() {
            cname
        } else {
            concat(cname, "<", string_join(ts, ", "), ">")
        }
    }
}

/// Translate any Alien gradual type expression into Swift type syntax, preserving Wave-T12/T15 refinements, singletons, records, and projections.
pub fn xar_sw_render_type_tp(ty0: Val, kw: Val, env: Val, stbl: Val, tpset: Val) -> String {
    let ty = xar_canon_or_nil_ty(ty0);
    let eff_tp = xar_eff_tpset(tpset, stbl);
    if al_truthy(&(xar_t15_record_p(ty))) {
        xar_t15_render_record(ty, "swift", kw, env, stbl, eff_tp)
    } else if al_truthy(&(xar_t18b_dyn_type_p(ty))) {
        xar_t18b_render_dyn_type(ty, "swift", kw, env, stbl, eff_tp)
    } else if al_truthy(&(xar_t15_projection_trait(ty, stbl))) {
        xar_t15_sw_render_projection(ty, kw, env, stbl, eff_tp)
    } else if al_truthy(&(xar_t12_sym_lit_p(ty))) {
        concat("String", xar_sk_sym_cmt(vec![xar_t12_sym_lit_name(ty)]))
    } else if al_truthy(&(xar_t12_refine_p(ty, stbl, xar_env_to_mod_ctx(env)))) {
        concat(xar_sw_render_type_tp(xar_t12_refine_base(ty), kw, env, stbl, tpset), " /* ", xar_sk_sanitize_blk_cmt(xar_t12_refine_note(ty)), " */")
    } else if symbolp(ty) {
        xar_sw_render_atom_type(ty, kw, env, stbl, eff_tp)
    } else if (pairp(ty) && symbolp(head(ty))) {
        xar_sw_render_compound_type(ty, kw, env, stbl, tpset, eff_tp)
    } else {
        "Any?"
    }
}

/// Translate an Alien type expression into Swift without active generic type parameters.
pub fn xar_sw_render_type(ty: Val, kw: Val, env: Val, stbl: Val) -> String {
    xar_sw_render_type_tp(ty, kw, env, stbl, None)
}

/// Render a Swift integer literal, preserving large values with a comment when outside 64-bit signed range.
pub fn xar_sw_int_lit(q: Val) -> String {
    if ((q > 9223372036854775807) || (q < -9223372036854775808)) {
        concat("\"", q.to_string(), "\" /* BigInt */")
    } else {
        q.to_string()
    }
}

/// Render a Swift floating-point literal, mapping NaN and +/-Inf to standard Swift `Double` properties.
pub fn xar_sw_f64_lit(x: Val) -> String {
    let t0 = x.to_string();
    if (!(x == x)) {
        "Double.nan"
    } else if (t0 == "inf") {
        "Double.infinity"
    } else if (t0 == "-inf") {
        "-Double.infinity"
    } else {
        t0
    }
}

/// Fold reversed element expressions into nested Swift 2-tuples for dotted quoted lists.
// local
fn xar_sw_fold_cons(ritems: Val, tail_str: Val) -> String {
    if ritems.is_none() {
        tail_str
    } else {
        xar_sw_fold_cons(tail(ritems), concat("(", head(ritems), ", ", tail_str, ")"))
    }
}

/// Render a quoted list as a Swift array literal `[...]`, falling back to nested tuples on dotted tails.
// local
fn xar_sw_render_quote_list(xs: Val, acc: Val) -> String {
    if xs.is_none() {
        xar_fmt_delim("[", "]", reverse(acc), "    ", None, 96)
    } else if (pairp(xs) && (!(symbolp(head(xs)) && al_eq(head(xs), sym("__xa_vec_lit"))))) {
        xar_sw_render_quote_list(tail(xs), cons(xar_sw_render_quote(head(xs)), acc))
    } else {
        xar_sw_fold_cons(acc, xar_sw_render_quote(xs))
    }
}

/// Render a scalar quoted Alien datum into Swift syntax.
// local
fn xar_sw_render_quote_atom(q: Val) -> String {
    if q.is_none() {
        "nil"
    } else if al_eq(q, true) {
        "true"
    } else if numberp(q) {
        xar_sw_int_lit(q)
    } else if f64p(q) {
        xar_sw_f64_lit(q)
    } else if stringp(q) {
        xar_sw_escape_str(q)
    } else if symbolp(q) {
        xar_sw_escape_str(q.to_string())
    } else {
        xar_sw_escape_str(format_sexp(q))
    }
}

/// Render quoted Alien data into idiomatic Swift literals iteratively without stack overflow or O(D^3) blowup.
pub fn xar_sw_render_quote(q: Val) -> String {
    let cfg = vec!["[", "]", "[", "]", "[]", sym("cons"), "(", ", ", ")"];
    xar_render_quote_iter(
        q,
        xar_sw_render_quote_atom,
        (|items, _is_vec| {
            xar_fmt_delim("[", "]", items, "    ", None, 96)
        }),
        cfg
    )
}

/// Parenthesize a Swift subexpression when spaces or a leading unary minus could change operator precedence.
pub fn xar_sw_wrap_recv(s: String) -> String {
    let n = s.len();
    if (n == 0) {
        "nil"
    } else {
        let c0 = al_at(s, 0);
        if ((c0 == 45) ||
            (al_truthy(&(xar_str_contains_p(s, " "))) &&
                (!(al_truthy(&(xar_balanced_wrap_p(s, 40, 41))))) &&
                (!(al_truthy(&(xar_balanced_wrap_p(s, 91, 93))))))) {
            concat("(", s, ")")
        } else {
            s
        }
    }
}

/// Render a list of expressions into Swift expression strings.
pub fn xar_sw_render_expr_list(xs: Val, env: Val, stbl: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else if pairp(xs) {
        xar_sw_render_expr_list(tail(xs), env, stbl, cons(xar_sw_render_expr(head(xs), env, stbl), acc))
    } else {
        reverse(cons(xar_sw_render_expr(xs, env, stbl), acc))
    }
}

/// Render each operand of a Swift boolean condition chain.
// local
fn xar_sw_render_cond_list(xs: Val, env: Val, stbl: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        xar_sw_render_cond_list(tail(xs), env, stbl, cons(xar_sw_render_cond(head(xs), env, stbl), acc))
    }
}

/// Check whether an expression statically produces a Swift `Bool` (so conditions avoid bogus `!= nil`).
pub fn xar_sw_bool_expr_p(expr: Val, env: Val, stbl: Val) -> bool {
    if al_truthy(&(xar_static_bool_p(expr, env))) {
        true
    } else if symbolp(expr) {
        if (!stbl.is_none()) {
            {
                let bm = stbl.get("__sw_lbools");
                ((!bm.is_none()) && bm.contains_key(xar_sw_env_lookup(expr.to_string(), env, stbl)))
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
            (if pairp(args) { xar_sw_bool_expr_p(xar_list_last(args), env, stbl) } else { None })
        } else if (((hn == "let") || (hn == "let*") || (hn == "par-let")) && pairp(args) && pairp(tail(args))) {
            xar_sw_bool_expr_p(xar_list_last(tail(args)), env, stbl)
        } else if (al_truthy(&(xar_str_eq2(hn, "mv-let", "bind"))) &&
            pairp(args) &&
            pairp(tail(args)) &&
            pairp(tail(tail(args)))) {
            xar_sw_bool_expr_p(xar_list_last(tail(tail(args))), env, stbl)
        } else if ((hn == "if") && (xar_proper_list_len(args) >= 3)) {
            if al_truthy(&(xar_sw_bool_expr_p(head(tail(args)), env, stbl))) {
                xar_sw_bool_expr_p(head(tail(tail(args))), env, stbl)
            } else {
                None
            }
        } else if ((xar_proper_list_len(args) == 1) &&
            (!((xar_sw_prescan_lookup("__sw_preds", hn, env, stbl)).is_none()))) {
            true
        } else if (!((xar_sw_prescan_lookup("__sw_bfns", hn, env, stbl)).is_none())) {
            true
        } else {
            None
        }
    } else {
        None
    }
}

/// Render an expression in Swift boolean context using native `!`, `&&`, `||`, and `!= nil` only for non-booleans.
pub fn xar_sw_render_cond(expr: Val, env: Val, stbl: Val) -> String {
    let hn = (if (pairp(expr) && symbolp(head(expr))) { head(expr).to_string() } else { "" });
    let local = (!xar_env_rmap(env).get(hn).is_none());
    let args = (if pairp(expr) { tail(expr) } else { None });
    let n = xar_proper_list_len(args);
    if al_truthy(&(xar_t18_predicate_p(expr))) {
        xar_t18_expr(expr, env, stbl, "swift")
    } else if ((!al_truthy(&(local))) && (hn == "not") && (n == 1)) {
        let inner = head(args);
        if (pairp(inner) &&
            symbolp(head(inner)) &&
            (head(inner).to_string() == "null") &&
            (xar_proper_list_len(tail(inner)) == 1) &&
            xar_env_rmap(env).get("null").is_none()) {
            concat(xar_sw_wrap_recv(xar_sw_render_expr(head(tail(inner)), env, stbl)), " != nil")
        } else {
            concat("!", xar_sw_wrap_recv(xar_sw_render_cond(inner, env, stbl)))
        }
    } else if ((!al_truthy(&(local))) && al_truthy(&(xar_str_eq2(hn, "and", "or"))) && (n >= 2)) {
        xar_fmt_bin_chain(
            xar_sw_render_cond_list(xar_flatten_andor_args(hn, args, env), env, stbl, None),
            (if (hn == "and") { "&&" } else { "||" }),
            "    ",
            96
        )
    } else {
        let s = xar_sw_render_expr(expr, env, stbl);
        if al_truthy(&(xar_sw_bool_expr_p(expr, env, stbl))) {
            s
        } else {
            concat(xar_sw_wrap_recv(s), " != nil")
        }
    }
}

/// Map Alien arithmetic, bitwise, and comparison primitives to Swift infix operators.
// local
fn xar_sw_infix_op(hn: String) -> Val {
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
        "&"
    } else if (hn == "fxor") {
        "|"
    } else if (hn == "fxxor") {
        "^"
    } else if (hn == "fxshl") {
        "<<"
    } else if (hn == "fxshr") {
        ">>"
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

/// Check whether a Swift infix operator is a comparison requiring chained `&&` for 3+ operands.
// local
fn xar_sw_cmp_op_p(op: String) -> bool {
    ((op == "<") || ((op == "<=") || ((op == ">") || ((op == ">=") || (op == "==")))))
}

/// Expand variadic comparisons into pairwise Swift `&&` conjunctions.
// local
fn xar_sw_render_cmp_chain(op: String, vals: Val, acc: Val) -> String {
    if (vals.is_none() || tail(vals).is_none()) {
        string_join(reverse(acc), " && ")
    } else {
        xar_sw_render_cmp_chain(op, tail(vals), cons(concat(head(vals), " ", op, " ", head(tail(vals))), acc))
    }
}

/// Render an infix operand in Swift, parenthesizing nested binary or ternary subexpressions for safe precedence.
// local
fn xar_sw_render_infix_arg(arg: Val, env: Val, stbl: Val) -> String {
    let s = xar_sw_render_expr(arg, env, stbl);
    if (pairp(arg) &&
        symbolp(head(arg)) &&
        al_truthy(&({
            let h = head(arg).to_string();
            if (!xar_sw_infix_op(h).is_none()) {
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

/// Render a list of infix operands in Swift with precedence-safe parenthesization.
// local
fn xar_sw_render_infix_args(xs: Val, env: Val, stbl: Val, acc: Val) -> Val {
    if (!pairp(xs)) {
        reverse(acc)
    } else {
        xar_sw_render_infix_args(tail(xs), env, stbl, cons(xar_sw_render_infix_arg(head(xs), env, stbl), acc))
    }
}

/// Render an Alien infix call in Swift, handling 0-ary identities, unary negation, and comparison chains.
// local
fn xar_sw_render_infix(hn: String, args: Val, env: Val, stbl: Val) -> String {
    let op = xar_sw_infix_op(hn);
    let n = xar_proper_list_len(args);
    if (n == 0) {
        if ((hn == "+") || (hn == "fx+") || (hn == "f64+")) {
            "0"
        } else if ((hn == "*") || (hn == "fx*") || (hn == "f64*")) {
            "1"
        } else {
            concat(xar_sw_sanitize_ident(hn, xar_env_kw(env)), "()")
        }
    } else if (n == 1) {
        let a0 = xar_sw_render_expr(head(args), env, stbl);
        if ((hn == "-") || (hn == "fx-") || (hn == "f64-")) {
            concat("-", xar_sw_wrap_recv(a0))
        } else if ((hn == "+") ||
            (hn == "fx+") ||
            (hn == "f64+") ||
            (hn == "*") ||
            (hn == "fx*") ||
            (hn == "f64*")) {
            a0
        } else {
            concat(xar_sw_sanitize_ident(hn, xar_env_kw(env)), "(", a0, ")")
        }
    } else if (al_truthy(&(xar_sw_cmp_op_p(op))) && (n >= 3)) {
        xar_sw_render_cmp_chain(op, xar_sw_render_infix_args(args, env, stbl, None), None)
    } else {
        let vals = xar_sw_render_infix_args(args, env, stbl, None);
        string_join(vals, concat(" ", op, " "))
    }
}

/// Pair alternating key/value expressions into Swift `k: v` dictionary literal entries, boxing `nil` for `[AnyHashable: Any]`.
// local
fn xar_sw_map_pairs(vals: Val, acc: Val) -> Val {
    if vals.is_none() {
        reverse(acc)
    } else {
        let k = head(vals);
        let v0 = al_list_head_or(tail(vals), "nil");
        let v = (if (v0 == "nil") { "Optional<Any>.none as Any" } else { v0 });
        let rem = (if pairp(tail(vals)) { tail(tail(vals)) } else { None });
        xar_sw_map_pairs(rem, cons(concat(k, ": ", v), acc))
    }
}

/// Render `(map k1 v1 ...)` as a Swift dictionary literal `[:]` or `[k1: v1, ...]`.
// local
fn xar_sw_render_map_expr(args: Val, env: Val, stbl: Val) -> String {
    if args.is_none() {
        "[:]"
    } else {
        xar_fmt_delim(
            "[",
            "]",
            xar_sw_map_pairs(xar_sw_render_expr_list(args, env, stbl, None), None),
            "    ",
            None,
            96
        )
    }
}

/// Format labeled Swift memberwise struct initializer arguments (`field: value`).
// local
fn xar_sw_labeled_args(fnames: Val, vals: Val, acc: Val) -> String {
    if (fnames.is_none() || vals.is_none()) {
        string_join(reverse(acc), ", ")
    } else {
        xar_sw_labeled_args(tail(fnames), tail(vals), cons(concat(head(fnames), ": ", head(vals)), acc))
    }
}

/// Build a Swift struct constructor call replacing a single field for `S-with-field` pure updates.
// local
fn xar_sw_updater_args(fnames: Val, recv: String, target: String, new_val: String, acc: Val) -> String {
    if fnames.is_none() {
        string_join(reverse(acc), ", ")
    } else {
        let fn_ = head(fnames);
        let v = (if (fn_ == target) { new_val } else { concat(recv, ".", fn_) });
        xar_sw_updater_args(tail(fnames), recv, target, new_val, cons(concat(fn_, ": ", v), acc))
    }
}

/// Look up a prescanned Swift helper table entry using both module-resolved and bare lowercase keys.
pub fn xar_sw_prescan_lookup(tbl: String, hn: String, env: Val, stbl: Val) -> Val {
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

/// Qualify a prescanned Swift type name with its module enum prefix when referenced from outside that module.
pub fn xar_sw_qual_type(owner_mod: Val, tname: String, env: Val, kw: Val) -> String {
    let cm = xar_env_curmod(env);
    if (owner_mod.is_none() || ((!cm.is_none()) && (cm == owner_mod))) {
        tname
    } else {
        concat(xar_sw_mod_ns(owner_mod, kw), ".", tname)
    }
}

/// Try rendering a prescanned struct constructor, field accessor, updater, predicate, or ADT constructor in Swift.
// local
fn xar_sw_try_struct_or_adt_call(hn: String, args: Val, n: i64, env: Val, stbl: Val) -> Val {
    let kw = xar_env_kw(env);
    let ctor = xar_sw_prescan_lookup("__sw_ctors", hn, env, stbl);
    let acc = if (ctor.is_none() && (n == 1)) {
        xar_sw_prescan_lookup("__sw_accs", hn, env, stbl)
    } else {
        None
    };
    let upd = if (ctor.is_none() && acc.is_none() && (n == 2)) {
        xar_sw_prescan_lookup("__sw_upds", hn, env, stbl)
    } else {
        None
    };
    let pred = if (ctor.is_none() && acc.is_none() && upd.is_none() && (n == 1)) {
        xar_sw_prescan_lookup("__sw_preds", hn, env, stbl)
    } else {
        None
    };
    let vinfo = if (ctor.is_none() && acc.is_none() && upd.is_none() && pred.is_none()) {
        xar_sw_prescan_lookup("__sw_adts", hn, env, stbl)
    } else {
        None
    };
    if (!ctor.is_none()) {
        let sname = xar_sw_qual_type(al_at(ctor, 0), al_at(ctor, 1), env, kw);
        let fnames = al_at(ctor, 2);
        let vals = xar_sw_render_expr_list(args, env, stbl, None);
        if (xar_proper_list_len(vals) == xar_proper_list_len(fnames)) {
            concat(sname, "(", xar_sw_labeled_args(fnames, vals, None), ")")
        } else {
            concat(sname, "(", string_join(vals, ", "), ")")
        }
    } else if (!acc.is_none()) {
        concat(xar_sw_wrap_recv(xar_sw_render_expr(head(args), env, stbl)), ".", acc)
    } else if (!upd.is_none()) {
        let sname = xar_sw_qual_type(al_at(upd, 0), al_at(upd, 1), env, kw);
        let fnames = al_at(upd, 2);
        let target = al_at(upd, 3);
        let recv = xar_sw_render_expr(head(args), env, stbl);
        let nval = xar_sw_render_expr(head(tail(args)), env, stbl);
        if (symbolp(head(args)) && (xar_proper_list_len(fnames) <= 4)) {
            concat(sname, "(", xar_sw_updater_args(fnames, xar_sw_wrap_recv(recv), target, nval, None), ")")
        } else {
            concat(xar_sw_env_lookup(hn, env, stbl), "(", recv, ", ", nval, ")")
        }
    } else if (!pred.is_none()) {
        concat("(", xar_sw_wrap_recv(xar_sw_render_expr(head(args), env, stbl)), " is ", xar_sw_qual_type(al_at(pred, 0), al_at(pred, 1), env, kw), ")")
    } else if (!vinfo.is_none()) {
        let owner = xar_sw_qual_type(al_at(vinfo, 0), al_at(vinfo, 1), env, kw);
        let cname = al_at(vinfo, 2);
        let vals = xar_sw_render_expr_list(args, env, stbl, None);
        if vals.is_none() {
            concat(owner, ".", cname)
        } else {
            concat(owner, ".", cname, "(", string_join(vals, ", "), ")")
        }
    } else {
        None
    }
}

/// Render a quasiquoted list into a Swift array literal or tuple chain while threading quasiquote depth.
// local
fn xar_sw_render_qq_list(xs: Val, env: Val, stbl: Val, depth: i64, acc: Val) -> String {
    if xs.is_none() {
        xar_fmt_delim("[", "]", reverse(acc), "    ", None, 96)
    } else if pairp(xs) {
        xar_sw_render_qq_list(tail(xs), env, stbl, depth, cons(xar_sw_render_qq(head(xs), env, stbl, depth), acc))
    } else {
        xar_sw_fold_cons(acc, xar_sw_render_qq(xs, env, stbl, depth))
    }
}

/// Render a quasiquoted template into Swift data expressions, evaluating `,x` / `,@x` only at depth 1.
pub fn xar_sw_render_qq(q: Val, env: Val, stbl: Val, depth: i64) -> String {
    if q.is_none() {
        "nil"
    } else if al_eq(q, true) {
        "true"
    } else if numberp(q) {
        xar_sw_int_lit(q)
    } else if f64p(q) {
        xar_sw_f64_lit(q)
    } else if stringp(q) {
        xar_sw_escape_str(q)
    } else if symbolp(q) {
        xar_sw_escape_str(q.to_string())
    } else if vecp(q) {
        xar_sw_render_qq_list(xar_vec_to_list(q), env, stbl, depth, None)
    } else if pairp(q) {
        if (symbolp(head(q)) && al_eq(head(q), sym("unquote")) && pairp(tail(q))) {
            if (depth == 1) {
                xar_sw_render_expr(head(tail(q)), env, stbl)
            } else {
                concat("[\"unquote\", ", xar_sw_render_qq(head(tail(q)), env, stbl, al_wrap((depth - 1))), "]")
            }
        } else if (symbolp(head(q)) && al_eq(head(q), sym("unquote-splicing")) && pairp(tail(q))) {
            if (depth == 1) {
                concat("alUnquoteSplice(", xar_sw_render_expr(head(tail(q)), env, stbl), ")")
            } else {
                concat("[\"unquote-splicing\", ", xar_sw_render_qq(head(tail(q)), env, stbl, al_wrap((depth - 1))), "]")
            }
        } else if (symbolp(head(q)) && al_eq(head(q), sym("quasiquote")) && pairp(tail(q))) {
            concat("[\"quasiquote\", ", xar_sw_render_qq(head(tail(q)), env, stbl, al_wrap((depth + 1))), "]")
        } else if (symbolp(head(q)) && al_eq(head(q), sym("__xa_vec_lit"))) {
            xar_sw_render_qq_list(tail(q), env, stbl, depth, None)
        } else {
            xar_sw_render_qq_list(q, env, stbl, depth, None)
        }
    } else {
        xar_sw_escape_str(format_sexp(q))
    }
}

/// Wrap a statement-oriented Alien form in a parenthesized Swift immediately invoked closure `({ ... }())`.
pub fn xar_sw_render_iife(expr: Val, env: Val, stbl: Val) -> String {
    let bstr = xar_sw_render_stmts(vec![expr], "ret", 1, env, stbl, None);
    concat("({\n", bstr, "}())")
}

/// Render a Swift closure expression `{ (params) -> Ret in ... }`, keeping simple 1-expression lambdas inline.
// local
fn xar_sw_render_lambda_expr(params: Val, rest: Val, env: Val, stbl: Val) -> String {
    let (has_ret, raw_ret, body) = xar_split_defun_body(rest);
    let (pnames, ptypes, _hr, _preqs, _uniqs, env2) = xar_sw_bind_params(params, None, env, stbl);
    let (ret_ty_expr, _hrp, _rpred) = if al_truthy(&(has_ret)) {
    xar_split_ret_refinement_tp(raw_ret, stbl, xar_eff_tpset(None, stbl), xar_env_to_mod_ctx(env))
} else {
    (None, None, None)
};
    let kw = xar_env_kw(env);
    let pstr = xar_sw_fmt_closure_params(pnames, ptypes, None);
    let ret_s = if al_truthy(&(has_ret)) {
        concat(" -> ", xar_sw_render_type(ret_ty_expr, kw, env2, stbl))
    } else {
        ""
    };
    let hdr = if (pnames.is_none() && (ret_s.len() == 0)) {
        ""
    } else {
        concat("(", pstr, ")", ret_s, " in")
    };
    let b1 = (if body.is_none() { vec![None] } else { body });
    if (tail(b1).is_none() && (!al_truthy(&(xar_go_compound_form_p(head(b1)))))) {
        let es = xar_sw_render_expr(head(b1), env2, stbl);
        if ((string_find(es, "\n", 0) < 0) && (al_wrap((hdr.len() + es.len())) <= 84)) {
            if (hdr.len() == 0) {
                concat("{ ", es, " }")
            } else {
                concat("{ ", hdr, " ", es, " }")
            }
        } else {
            concat("{", (if (hdr.len() == 0) { "" } else { concat(" ", hdr) }), "\n", "    return ", xar_indent_cont(es, "    "), "\n}")
        }
    } else {
        concat("{", (if (hdr.len() == 0) { "" } else { concat(" ", hdr) }), "\n", xar_sw_render_stmts(b1, "ret", 1, env2, stbl, None), "}")
    }
}

/// Format closure parameter signatures for Swift (`x: Int64, y: String` or bare `x, y` when all untyped).
// local
fn xar_sw_fmt_closure_params(pnames: Val, ptypes: Val, acc: Val) -> String {
    if pnames.is_none() {
        string_join(reverse(acc), ", ")
    } else {
        let nm = head(pnames);
        let ty = head(ptypes);
        let entry = (if ((ty == "Any") || (ty == "Any?")) { nm } else { concat(nm, ": ", ty) });
        xar_sw_fmt_closure_params(tail(pnames), tail(ptypes), cons(entry, acc))
    }
}

/// Render a Swift array index expression as `Int` (bare integer literal or `Int(expr)`).
// local
fn xar_sw_render_idx_expr(e: Val, env: Val, stbl: Val) -> String {
    if numberp(e) {
        e.to_string()
    } else {
        concat("Int(", xar_sw_render_expr(e, env, stbl), ")")
    }
}

/// Render a typed-vector or generic `vec-make` call as an idiomatic Swift repeating array initializer.
// local
fn xar_sw_render_vec_make(hn: String, cnt: Val, fill: Val, env: Val, stbl: Val) -> String {
    let nstr = xar_sw_render_idx_expr(cnt, env, stbl);
    let fstr = xar_sw_render_expr(fill, env, stbl);
    if (hn == "i64-vec-make") {
        concat("[Int64](repeating: ", fstr, ", count: ", nstr, ")")
    } else if (hn == "f64-vec-make") {
        concat("[Double](repeating: ", fstr, ", count: ", nstr, ")")
    } else if (hn == "i32-vec-make") {
        concat("[Int32](repeating: ", (if numberp(fill) { fstr } else { concat("Int32(", fstr, ")") }), ", count: ", nstr, ")")
    } else if (hn == "f32-vec-make") {
        concat("[Float](repeating: ", (if f64p(fill) { fstr } else { concat("Float(", fstr, ")") }), ", count: ", nstr, ")")
    } else if (hn == "u8-vec-make") {
        concat("[UInt8](repeating: ", (if numberp(fill) { fstr } else { concat("UInt8(", fstr, ")") }), ", count: ", nstr, ")")
    } else {
        concat("Array(repeating: ", fstr, ", count: ", nstr, ")")
    }
}

/// Render Swift collection, string, and conversion builtin expressions, returning nil if unhandled.
// local
fn xar_sw_render_std_builtin(hn: String, args: Val, n: i64, env: Val, stbl: Val) -> Val {
    if al_truthy(&(xar_str_eq2(hn, "and", "or"))) {
        let fargs = xar_flatten_andor_args(hn, args, env);
        if (!pairp(fargs)) {
            if (hn == "and") {
                "true"
            } else {
                "false"
            }
        } else if (!pairp(tail(fargs))) {
            xar_sw_render_expr(head(fargs), env, stbl)
        } else {
            xar_fmt_bin_chain(
                xar_sw_render_cond_list(fargs, env, stbl, None),
                (if (hn == "and") { "&&" } else { "||" }),
                "    ",
                96
            )
        }
    } else if ((hn == "not") && (n == 1)) {
        xar_sw_render_cond(cons(sym("not"), args), env, stbl)
    } else if ((hn == "null") && (n == 1)) {
        concat(xar_sw_wrap_recv(xar_sw_render_expr(head(args), env, stbl)), " == nil")
    } else if ((hn == "string-append") || (hn == "cat") || (hn == "str-cat")) {
        if (!pairp(args)) {
            "\"\""
        } else if (!pairp(tail(args))) {
            xar_sw_render_expr(head(args), env, stbl)
        } else {
            string_join(xar_sw_render_infix_args(args, env, stbl, None), " + ")
        }
    } else if (((hn == "str") || (hn == "int->str") || (hn == "number-to-string")) && (n == 1)) {
        concat("String(", xar_sw_render_expr(head(args), env, stbl), ")")
    } else if ((hn == "string-to-number") && (n == 1)) {
        concat("(Int64(", xar_sw_render_expr(head(args), env, stbl), ") ?? 0)")
    } else if ((hn == "int") && (n == 1)) {
        concat("Int64(", xar_sw_render_expr(head(args), env, stbl), ")")
    } else if ((hn == "f64") && (n == 1)) {
        concat("Double(", xar_sw_render_expr(head(args), env, stbl), ")")
    } else if ((hn == "f64-floor") && (n == 1)) {
        concat(xar_sw_wrap_recv(xar_sw_render_expr(head(args), env, stbl)), ".rounded(.down)")
    } else if ((hn == "f64-ceil") && (n == 1)) {
        concat(xar_sw_wrap_recv(xar_sw_render_expr(head(args), env, stbl)), ".rounded(.up)")
    } else if ((hn == "f64-trunc") && (n == 1)) {
        concat(xar_sw_wrap_recv(xar_sw_render_expr(head(args), env, stbl)), ".rounded(.towardZero)")
    } else if ((hn == "cons") && (n == 2)) {
        let (cnt, hs, tail_2) = xar_peel_cons_chain(cons(sym("cons"), args), env, None, 0);
        if (cnt >= 16) {
            xar_wrap_cons_chain(
                "(",
                ", ",
                ")",
                xar_sw_render_expr_list(hs, env, stbl, None),
                xar_sw_render_expr(tail_2, env, stbl)
            )
        } else {
            concat("(", xar_sw_render_expr(head(args), env, stbl), ", ", xar_sw_render_expr(head(tail(args)), env, stbl), ")")
        }
    } else if ((hn == "car") && (n == 1)) {
        concat(xar_sw_wrap_recv(xar_sw_render_expr(head(args), env, stbl)), ".0")
    } else if ((hn == "cdr") && (n == 1)) {
        concat(xar_sw_wrap_recv(xar_sw_render_expr(head(args), env, stbl)), ".1")
    } else if ((hn == "list") && (n == 0)) {
        "[]"
    } else if (hn == "__xa_vec_lit") {
        let (cnt, inner) = xar_peel_singleton_vec(cons(sym("__xa_vec_lit"), args), 0);
        if (cnt >= 2) {
            xar_repeat_wrap("[", "]", cnt, xar_sw_render_expr(inner, env, stbl))
        } else {
            xar_fmt_delim("[", "]", xar_sw_render_expr_list(args, env, stbl, None), "    ", None, 96)
        }
    } else if ((hn == "list") || (hn == "vec")) {
        xar_fmt_delim("[", "]", xar_sw_render_expr_list(args, env, stbl, None), "    ", None, 96)
    } else if ((hn == "make-map") && (n == 0)) {
        "[:]"
    } else if (hn == "map") {
        xar_sw_render_map_expr(args, env, stbl)
    } else if (((hn == "vec-make") ||
            (hn == "i64-vec-make") ||
            (hn == "f64-vec-make") ||
            (hn == "i32-vec-make") ||
            (hn == "f32-vec-make") ||
            (hn == "u8-vec-make")) &&
        (n == 2)) {
        xar_sw_render_vec_make(hn, head(args), head(tail(args)), env, stbl)
    } else if (((hn == "vec-ref") ||
            (hn == "at") ||
            (hn == "i64-vec-ref") ||
            (hn == "f64-vec-ref") ||
            (hn == "i32-vec-ref") ||
            (hn == "f32-vec-ref") ||
            (hn == "u8-vec-ref")) &&
        (n == 2)) {
        concat(xar_sw_wrap_recv(xar_sw_render_expr(head(args), env, stbl)), "[", xar_sw_render_idx_expr(head(tail(args)), env, stbl), "]")
    } else if (((hn == "map-get") || (hn == "get")) && (n == 2)) {
        al_or(
            xar_t15_sw_record_get(head(args), head(tail(args)), env, stbl),
            || concat(xar_sw_wrap_recv(xar_sw_render_expr(head(args), env, stbl)), "[", xar_sw_render_expr(head(tail(args)), env, stbl), "]")
        )
    } else if (((hn == "map-get-or") || (hn == "get-or")) && (n == 3)) {
        al_or(
            xar_t15_sw_record_get_or(head(args), head(tail(args)), head(tail(tail(args))), env, stbl),
            || concat(xar_sw_wrap_recv(xar_sw_render_expr(head(args), env, stbl)), "[", xar_sw_render_expr(head(tail(args)), env, stbl), ", default: ", xar_sw_render_expr(head(tail(tail(args))), env, stbl), "]")
        )
    } else if (al_truthy(&(xar_str_eq2(hn, "has", "map-has"))) && (n == 2)) {
        concat("(", xar_sw_wrap_recv(xar_sw_render_expr(head(args), env, stbl)), ".index(forKey: ", xar_sw_render_expr(head(tail(args)), env, stbl), ") != nil)")
    } else if (al_truthy(&(xar_str_eq2(hn, "put", "map-put"))) && (n == 3)) {
        let v0 = xar_sw_render_expr(head(tail(tail(args))), env, stbl);
        let v = (if (v0 == "nil") { "Optional<Any>.none as Any" } else { v0 });
        concat(xar_sw_wrap_recv(xar_sw_render_expr(head(args), env, stbl)), ".merging([", xar_sw_render_expr(head(tail(args)), env, stbl), ": ", v, "]) { _, new in new }")
    } else if (al_truthy(&(xar_str_eq2(hn, "del", "map-del"))) && (n == 2)) {
        concat(xar_sw_wrap_recv(xar_sw_render_expr(head(args), env, stbl)), ".filter { $0.key != ", xar_sw_render_expr(head(tail(args)), env, stbl), " }")
    } else if ((hn == "map-fold") && (n == 3)) {
        let (fn_nm, e1) = xar_sw_env_alloc(sym("mf_fn"), env);
        let (init_nm, e2) = xar_sw_env_alloc(sym("mf_init"), e1);
        let (map_nm, e3) = xar_sw_env_alloc(sym("mf_map"), e2);
        let (acc_nm, e4) = xar_sw_env_alloc(sym("mf_acc"), e3);
        let (kv_nm, _e5) = xar_sw_env_alloc(sym("mf_kv"), e4);
        concat("({ let ", fn_nm, " = ", xar_sw_render_expr(head(args), env, stbl), "; let ", init_nm, " = ", xar_sw_render_expr(head(tail(args)), env, stbl), "; let ", map_nm, " = ", xar_sw_render_expr(head(tail(tail(args))), env, stbl), "; return ", map_nm, ".reduce(", init_nm, ") { ", acc_nm, ", ", kv_nm, " in ", fn_nm, "(", acc_nm, ", ", kv_nm, ".key, ", kv_nm, ".value) } }())")
    } else if (((hn == "string-length") ||
            (hn == "vec-len") ||
            (hn == "map-len") ||
            (hn == "length") ||
            (hn == "i64-vec-len") ||
            (hn == "f64-vec-len") ||
            (hn == "i32-vec-len") ||
            (hn == "f32-vec-len") ||
            (hn == "u8-vec-len") ||
            (hn == "len")) &&
        (n == 1)) {
        concat("Int64(", xar_sw_wrap_recv(xar_sw_render_expr(head(args), env, stbl)), ".count)")
    } else if ((hn == "print") && (n >= 1)) {
        concat("print(", string_join(xar_sw_render_expr_list(args, env, stbl, None), ", "), ")")
    } else {
        None
    }
}

/// Dispatch symbol-headed call expressions to Swift special forms, builtins, struct/ADT ops, or user calls.
// local
fn xar_sw_render_builtin_expr(expr: Val, env: Val, stbl: Val) -> String {
    let hd = head(expr);
    let args = tail(expr);
    let hn = hd.to_string();
    let n = xar_proper_list_len(args);
    if (hn == "__xar_t15_call") {
        xar_t15_sw_render_call(args, env, stbl)
    } else if (hn == "__xar_t15_generic") {
        xar_t15_sw_render_generic_call(args, env, stbl)
    } else if (hn == "__xar_t18b_dyn_pack") {
        xar_t18b_sw_dyn_pack(args, env, stbl)
    } else if (hn == "__xar_t18b_dyn_call") {
        xar_t18b_sw_dyn_call(args, env, stbl)
    } else if (hn == "__xar_t21_vecop") {
        xar_t21_render_swift(args, env, stbl)
    } else if ((!al_truthy(&(xar_go_special_head_p(hn)))) && (!xar_env_rmap(env).get(hn).is_none())) {
        xar_fmt_delim(
            concat(xar_sw_env_lookup(hn, env, stbl), "("),
            ")",
            xar_sw_render_expr_list(args, env, stbl, None),
            "    ",
            None,
            96
        )
    } else if (hn == "quote") {
        if pairp(args) {
            xar_sw_render_quote(head(args))
        } else {
            "nil"
        }
    } else if (hn == "quasiquote") {
        if pairp(args) {
            xar_sw_render_qq(head(args), env, stbl, 1)
        } else {
            "nil"
        }
    } else if ((hn == "unquote") && (n == 1)) {
        xar_sw_render_expr(head(args), env, stbl)
    } else if ((hn == "unquote-splicing") && (n == 1)) {
        concat("alUnquoteSplice(", xar_sw_render_expr(head(args), env, stbl), ")")
    } else if (hn == "catch-return") {
        concat("alCatchReturn({\n", xar_sw_render_stmts((if args.is_none() { vec![None] } else { args }), "ret", 1, env, stbl, None), "})")
    } else if (hn == "return-val") {
        concat("alReturnVal(", (if args.is_none() { "nil" } else { xar_sw_render_expr(head(args), env, stbl) }), ")")
    } else if (hn == "->>") {
        xar_sw_render_expr(xar_desugar_thread(args, env), env, stbl)
    } else if al_truthy(&(xar_sw_infix_op(hn))) {
        xar_sw_render_infix(hn, args, env, stbl)
    } else if ((hn == "if") && (n >= 2)) {
        let c = xar_sw_render_cond(head(args), env, stbl);
        let th = xar_sw_render_expr(head(tail(args)), env, stbl);
        let el = (if (n >= 3) { xar_sw_render_expr(head(tail(tail(args))), env, stbl) } else { "nil" });
        if (al_truthy(&(xar_str_contains_p(c, "\n"))) ||
            al_truthy(&(xar_str_contains_p(th, "\n"))) ||
            al_truthy(&(xar_str_contains_p(el, "\n")))) {
            xar_sw_render_iife(expr, env, stbl)
        } else {
            concat("(", c, " ? ", th, " : ", el, ")")
        }
    } else if ((hn == "funcall") && (n >= 1)) {
        concat(xar_sw_wrap_recv(xar_sw_render_expr(head(args), env, stbl)), "(", string_join(xar_sw_render_expr_list(tail(args), env, stbl, None), ", "), ")")
    } else if (hn == "values") {
        let vals = xar_sw_render_expr_list(args, env, stbl, None);
        if vals.is_none() {
            "()"
        } else if tail(vals).is_none() {
            head(vals)
        } else {
            concat("(", string_join(vals, ", "), ")")
        }
    } else if (hn == "lambda") {
        if pairp(args) {
            xar_sw_render_lambda_expr(head(args), tail(args), env, stbl)
        } else {
            xar_sw_render_lambda_expr(None, None, env, stbl)
        }
    } else if (hn == "error") {
        let vals = xar_sw_render_expr_list(args, env, stbl, None);
        concat("fatalError(", al_list_head_or(vals, "\"error\""), ")")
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
        xar_sw_render_iife(expr, env, stbl)
    } else {
        let std = xar_sw_render_std_builtin(hn, args, n, env, stbl);
        if (!std.is_none()) {
            std
        } else if al_truthy(&(xar_t21a_call_p(hn, env, stbl))) {
            xar_t21a_sw_call(hn, args, env, stbl)
        } else {
            let sa = xar_sw_try_struct_or_adt_call(hn, args, n, env, stbl);
            if (!sa.is_none()) {
                sa
            } else {
                xar_fmt_delim(
                    concat(xar_sw_env_lookup(hn, env, stbl), "("),
                    ")",
                    xar_sw_render_expr_list(args, env, stbl, None),
                    "    ",
                    None,
                    96
                )
            }
        }
    }
}

/// Render any Alien expression in value position to an idiomatic Swift expression string.
pub fn xar_sw_render_expr(expr: Val, env: Val, stbl: Val) -> String {
    if al_truthy(&(xar_t18_marker_p(expr))) {
        xar_t18_expr(expr, env, stbl, "swift")
    } else if expr.is_none() {
        "nil"
    } else if (al_eq(expr, true) && xar_env_rmap(env).get("t").is_none()) {
        "true"
    } else if numberp(expr) {
        xar_sw_int_lit(expr)
    } else if f64p(expr) {
        xar_sw_f64_lit(expr)
    } else if stringp(expr) {
        xar_sw_escape_str(expr)
    } else if symbolp(expr) {
        let raw = expr.to_string();
        if xar_env_rmap(env).get(raw).is_none() {
            let vinfo = xar_sw_prescan_lookup("__sw_adts", raw, env, stbl);
            if ((!vinfo.is_none()) && al_truthy(&(al_at(vinfo, 3)))) {
                concat(xar_sw_qual_type(al_at(vinfo, 0), al_at(vinfo, 1), env, xar_env_kw(env)), ".", al_at(vinfo, 2))
            } else {
                xar_sw_env_lookup(raw, env, stbl)
            }
        } else {
            xar_sw_env_lookup(raw, env, stbl)
        }
    } else if vecp(expr) {
        let (cnt, inner) = xar_peel_singleton_vec(expr, 0);
        if (cnt >= 2) {
            xar_repeat_wrap("[", "]", cnt, xar_sw_render_expr(inner, env, stbl))
        } else {
            xar_fmt_delim(
                "[",
                "]",
                xar_sw_render_expr_list(xar_vec_to_list(expr), env, stbl, None),
                "    ",
                None,
                96
            )
        }
    } else if pairp(expr) {
        if symbolp(head(expr)) {
            xar_sw_render_builtin_expr(expr, env, stbl)
        } else {
            xar_fmt_delim(
                concat(xar_sw_wrap_recv(xar_sw_render_expr(head(expr), env, stbl)), "("),
                ")",
                xar_sw_render_expr_list(tail(expr), env, stbl, None),
                "    ",
                None,
                96
            )
        }
    } else {
        "nil"
    }
}

