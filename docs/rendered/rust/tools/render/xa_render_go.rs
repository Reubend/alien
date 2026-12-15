// [Alien pure view (rust) | 84 fns, 0 structs | 0 effectful]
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

/// Builtin dispatch `cond` shared by the Go, Erlang and C++20 shards: a row `(helper arity name...)` becomes
/// `((and <hn names> <n arity>) (call-fn pre suf call-args...))`, any other clause passes through unchanged.
// macro
pub fn xar_cge_m_cond(hn: Val, n: Val, call: Val, clauses: Val) -> Val {
    let row_p = (|c| {
        (stringp(head(c)) || (pairp(head(c)) && stringp(head(head(c)))))
    });
    let eqs = (|self_, ns, acc| {
        if ns.is_none() {
            reverse(acc)
        } else {
            self_(self_, tail(ns), cons(vec![sym("equal"), hn, head(ns)], acc))
        }
    });
    let expand = (|c| {
        if (!al_truthy(&(row_p(c)))) {
            c
        } else {
            let h = head(c);
            let k = head(tail(c));
            let ts = eqs(eqs, tail(tail(c)), None);
            let nt = (if tail(ts).is_none() { head(ts) } else { cons(sym("or"), ts) });
            let ar = (if numberp(k) { vec![sym("fx="), n, k] } else { vec![sym("fx>="), n, head(tail(k))] });
            let pre = (if stringp(h) { concat(h, "(") } else { head(h) });
            let suf = (if stringp(h) { ")" } else { head(tail(h)) });
            vec![vec![sym("and"), nt, ar], cons(head(call), cons(pre, cons(suf, tail(call))))]
        }
    });
    let walk = (|self_, cs, acc| {
        if cs.is_none() {
            reverse(acc)
        } else {
            self_(self_, tail(cs), cons(expand(head(cs)), acc))
        }
    });
    cons(sym("cond"), walk(walk, clauses, None))
}

/// Define each wrapped form twice, once per Go and C++20 backend: `xar-L-` symbols become `xar-go-` / `xar-cpp-`
/// and `(xar-L-pick go-form cpp-form)` keeps only the backend's own form, so identical helpers live once.
// macro
pub fn xar_cge_m_twin(forms: Val) -> Val {
    let walk = (|self_, x, lang, idx| {
        if (symbolp(x) && (!x.is_none())) {
            let s = x.to_string();
            if ((s.len() > 6) && al_truthy(&(string_eq_at(string_downcase(s), 0, "xar-l-")))) {
                string_to_symbol(concat("xar-", lang, "-", (&s[6..s.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)))
            } else {
                x
            }
        } else if pairp(x) {
            if al_eq(head(x), sym("xar-l-pick")) {
                self_(self_, (if (idx == 0) { head(tail(x)) } else { head(tail(tail(x))) }), lang, idx)
            } else {
                cons(self_(self_, head(x), lang, idx), self_(self_, tail(x), lang, idx))
            }
        } else {
            x
        }
    });
    let each = (|self_, fs, acc| {
        if fs.is_none() {
            reverse(acc)
        } else {
            self_(self_, tail(fs), cons(walk(walk, head(fs), "cpp", 1), cons(walk(walk, head(fs), "go", 0), acc)))
        }
    });
    cons(sym("progn"), each(each, forms, None))
}

/// Selective prelude builder shared by the Go, Erlang and C++20 shards: each `(keys snippet...)` entry emits its
/// concatenated snippet only when the `used` set has one of `keys` (a string or a list of strings).
// macro
pub fn xar_cge_m_prelude(used: Val, entries: Val) -> Val {
    let has_any = (|self_, ks, acc| {
        if ks.is_none() {
            reverse(acc)
        } else {
            self_(self_, tail(ks), cons(vec![sym("has"), used, head(ks)], acc))
        }
    });
    let entry = (|e| {
        let ks = (if stringp(head(e)) { vec![head(e)] } else { head(e) });
        let ts = has_any(has_any, ks, None);
        let test = (if tail(ts).is_none() { head(ts) } else { cons(sym("or"), ts) });
        let body = (if tail(tail(e)).is_none() { head(tail(e)) } else { cons(sym("cat"), tail(e)) });
        vec![sym("if"), test, body, ""]
    });
    let walk = (|self_, es, acc| {
        if es.is_none() {
            reverse(acc)
        } else {
            self_(self_, tail(es), cons(entry(head(es)), acc))
        }
    });
    cons(sym("cat"), walk(walk, entries, None))
}

/// Flush the pending unescaped run `s[seg..i)` onto the reversed escape-loop accumulator (shared by Go, Erlang and C++20).
// local
fn xar_cge_flush(s: Val, seg: Val, i: Val, acc: Val) -> Val {
    if (i > seg) {
        cons((&s[seg..i] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc)
    } else {
        acc
    }
}

/// Build tab indentation strings in 4-tab chunks for Go nesting depths beyond the fast-path cache.
pub fn xar_go_tabs_loop(n: Val, acc: Val) -> Val {
    if (n <= 0) {
        bytes_concat(acc)
    } else if (n >= 4) {
        xar_go_tabs_loop(al_wrap((n - 4)), cons("\t\t\t\t", acc))
    } else {
        xar_go_tabs_loop(al_wrap((n - 1)), cons("\t", acc))
    }
}

/// Return gofmt-style tab indentation for a Go nesting level, fast-pathing depths 0..6 and capping at 256 tabs.
pub fn xar_go_indent(lvl: Val) -> Val {
    let clvl = (if (lvl > 256) { 256 } else { lvl });
    match clvl {
        0 => {
            ""
        }
        1 => {
            "\t"
        }
        2 => {
            "\t\t"
        }
        3 => {
            "\t\t\t"
        }
        4 => {
            "\t\t\t\t"
        }
        5 => {
            "\t\t\t\t\t"
        }
        6 => {
            "\t\t\t\t\t\t"
        }
        _ => {
            xar_go_tabs_loop(clvl, None)
        }
    }
}

/// Format a byte as a two-digit Go `\xNN` escape for ASCII control bytes or invalid UTF-8 sequences.
pub fn xar_go_hex_byte(cc: Val) -> Val {
    concat("\\x", xar_hex_nibble(((cc >> 4) & 15)), xar_hex_nibble((cc & 15)))
}

/// Go double-quoted string literal: valid UTF-8 passes verbatim, ASCII ctrl/quote/backslash
/// and any non-UTF-8 raw byte are escaped as \n/\r/\t/\"/\\/\xNN (100% lossless in Go).
pub fn xar_go_escape_str_loop(s: Val, i: Val, n: Val, seg: Val, acc: Val) -> Val {
    if (i >= n) {
        bytes_concat(cons("\"", reverse(cons("\"", xar_cge_flush(s, seg, i, acc)))))
    } else {
        let cc = al_at(s, i);
        if (cc < 128) {
            if ((cc == 34) || (cc == 92) || (cc < 32) || (cc == 127)) {
                xar_go_escape_str_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), cons(xar_go_esc_ascii(cc), xar_cge_flush(s, seg, i, acc)))
            } else {
                xar_go_escape_str_loop(s, al_wrap((i + 1)), n, seg, acc)
            }
        } else {
            let k = xar_utf8_seq_len(s, i, n);
            if (k > 0) {
                xar_go_escape_str_loop(s, al_wrap((i + k)), n, seg, acc)
            } else {
                xar_go_escape_str_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), cons(xar_go_hex_byte(cc), xar_cge_flush(s, seg, i, acc)))
            }
        }
    }
}

/// Wrap a byte string in a lossless Go double-quoted literal, preserving valid UTF-8 and escaping raw bytes.
pub fn xar_go_escape_str(s: Val) -> Val {
    xar_go_escape_str_loop(s, 0, s.len(), 0, None)
}

/// Ensure final Go source has zero raw NUL bytes and zero invalid UTF-8 bytes anywhere
/// (including comments/docblocks/annotations).
pub fn xar_go_fix_utf8_loop(s: Val, i: Val, n: Val, seg: Val, acc: Val) -> Val {
    if (i >= n) {
        bytes_concat(
            reverse(
                if (n > seg) {
                    cons((&s[seg..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc)
                } else {
                    acc
                }
            )
        )
    } else {
        let cc = al_at(s, i);
        if (cc == 0) {
            xar_go_fix_utf8_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), cons("?", xar_cge_flush(s, seg, i, acc)))
        } else if (cc < 128) {
            xar_go_fix_utf8_loop(s, al_wrap((i + 1)), n, seg, acc)
        } else {
            let k = xar_utf8_seq_len(s, i, n);
            if (k > 0) {
                xar_go_fix_utf8_loop(s, al_wrap((i + k)), n, seg, acc)
            } else {
                xar_go_fix_utf8_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), cons("?", xar_cge_flush(s, seg, i, acc)))
            }
        }
    }
}

/// Replace NUL and invalid UTF-8 bytes in rendered Go output with `?` so `gofmt` accepts comments and annotations.
pub fn xar_go_fix_utf8(s: Val) -> Val {
    xar_go_fix_utf8_loop(s, 0, s.len(), 0, None)
}

/// Return the set of Go reserved keywords that mangled identifiers must avoid colliding with.
pub fn xar_go_kw_map() -> HashMap<Val, Val> {
    xar_list_to_set(
        vec![
            "break",
            "case",
            "chan",
            "const",
            "continue",
            "default",
            "defer",
            "else",
            "fallthrough",
            "for",
            "func",
            "go",
            "goto",
            "if",
            "import",
            "interface",
            "map",
            "package",
            "range",
            "return",
            "select",
            "struct",
            "switch",
            "type",
            "var"
        ]
    )
}

/// List all `al*` runtime helper functions that the selective Go prelude can emit on demand.
pub fn xar_go_helper_names() -> XarStrlist {
    vec![
        "alSym",
        "alTruthy",
        "alAnd",
        "alOr",
        "alEq",
        "alEqual",
        "alDiv",
        "alMod",
        "alWrap",
        "alShl",
        "alShr",
        "alAt",
        "alVecRef",
        "alVecGetOr",
        "alVecFromList",
        "alVecSum",
        "alLen",
        "alSub",
        "alInt",
        "alStr",
        "alCat",
        "alCons",
        "alHead",
        "alListHeadOr",
        "alTail",
        "alIsPair",
        "alIsVec",
        "alList",
        "alGet",
        "alMapGetOr",
        "alMapFold",
        "alPut",
        "alHas",
        "alDel",
        "alNarrow",
        "alSliceHeadOpt",
        "alApply",
        "alAssert",
        "alBigInt",
        "alNaN",
        "alInf",
        "alNegZero",
        "alCatchReturn",
        "alReturnVal",
        "alF64Fma",
        "alF32Fma",
        "alF64Floor",
        "alF64Ceil",
        "alF64Trunc",
        "alF16Widen",
        "alF16Narrow",
        "alFuture",
        "alForce",
        "alRecv",
        "alRecvTimeout",
        "alQuasiquote",
        "alUnquote",
        "alUnquoteSplice",
        "alValues"
    ]
}

/// Return Go predeclared types, constants, builtins, and renderer helpers that user definitions must not shadow.
pub fn xar_go_internal_names() -> XarStrset {
    xar_list_to_set(
        xar_append_fast(
            vec![
                "AlSym",
                "AlPid",
                "AlPair",
                "alMath",
                "any",
                "bool",
                "byte",
                "comparable",
                "complex64",
                "complex128",
                "error",
                "float32",
                "float64",
                "int",
                "int8",
                "int16",
                "int32",
                "int64",
                "rune",
                "string",
                "uint",
                "uint8",
                "uint16",
                "uint32",
                "uint64",
                "uintptr",
                "true",
                "false",
                "iota",
                "nil",
                "append",
                "cap",
                "clear",
                "close",
                "complex",
                "copy",
                "delete",
                "imag",
                "len",
                "make",
                "max",
                "min",
                "new",
                "panic",
                "print",
                "println",
                "real",
                "recover"
            ],
            xar_go_helper_names()
        )
    )
}

/// Map Lisp punctuation (`?`, `!`, `+`, `/`, etc.) to readable camelCase tokens for Go identifiers.
pub fn xar_go_san_special(cc: Val) -> Val {
    match cc {
        63 => {
            "P"
        }
        33 => {
            "Bang"
        }
        35 => {
            "Hash"
        }
        43 => {
            "Plus"
        }
        42 => {
            "Star"
        }
        47 => {
            "Div"
        }
        60 => {
            "Lt"
        }
        62 => {
            "Gt"
        }
        61 => {
            "Eq"
        }
        46 => {
            "Dot"
        }
        58 => {
            "_"
        }
        _ => {
            "_"
        }
    }
}

/// Convert raw Alien symbol bytes into lowerCamelCase Go identifier chunks, translating `->` to `to`/`To`.
pub fn xar_go_san_loop(s: Val, i: Val, n: Val, cap_next: Val, acc: Val) -> Val {
    if (i >= n) {
        bytes_concat(reverse(acc))
    } else {
        let cc = al_at(s, i);
        if ((cc == 45) && (al_wrap((i + 1)) < n) && (al_at(s, al_wrap((i + 1))) == 62)) {
            let tok = (if acc.is_none() { "to" } else { "To" });
            xar_go_san_loop(s, al_wrap((i + 2)), n, true, cons(tok, acc))
        } else if (cc == 45) {
            xar_go_san_loop(s, al_wrap((i + 1)), n, (!acc.is_none()), (if acc.is_none() { cons("_", acc) } else { acc }))
        } else if al_truthy(&(xar_is_alnum_or_under(cc))) {
            let ch = if (al_truthy(&(cap_next)) && (cc >= 97) && (cc <= 122)) {
                xar_cap_cc(cc)
            } else {
                bytes_byte(cc)
            };
            xar_go_san_loop(s, al_wrap((i + 1)), n, None, cons(ch, acc))
        } else {
            xar_go_san_loop(s, al_wrap((i + 1)), n, None, cons(xar_go_san_special(cc), acc))
        }
    }
}

/// Ensure a Go identifier is non-empty, not underscore-only, does not start with a digit, and appends `_` on keyword collisions.
pub fn xar_go_fix_head(s: Val, kw: Val) -> Val {
    let s1 = (if ((s.len() == 0) || al_truthy(&(xar_go_all_under_p(s, 0, s.len())))) { "v_" } else { s });
    let c0 = al_at(s1, 0);
    let s2 = (if ((c0 >= 48) && (c0 <= 57)) { concat("_", s1) } else { s1 });
    if kw.contains_key(s2) {
        concat(s2, "_")
    } else {
        s2
    }
}

/// Compute the base lowerCamelCase Go identifier for a raw symbol, preserving qualified `mod/member` paths when valid.
pub fn xar_go_sanitize_ident_base(raw: Val, kw: Val) -> Val {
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
            concat(xar_go_fmt_mod_path(pfx, kw), ".", xar_go_sanitize_ident(mem, kw))
        } else {
            xar_go_fix_head(xar_go_san_loop(raw, 0, n, None, None), kw)
        }
    }
}

/// Uppercase an ASCII leading lowercase letter so Go struct fields are exported.
pub fn xar_go_ucfirst(s: Val) -> Val {
    if (s.len() == 0) {
        "_"
    } else {
        let c0 = al_at(s, 0);
        if ((c0 >= 97) && (c0 <= 122)) {
            concat(bytes_byte(al_wrap((c0 - 32))), (&s[1..s.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
        } else {
            s
        }
    }
}

/// Format an Alien struct or ADT variant field name as an exported PascalCase Go field identifier.
pub fn xar_go_field_name(raw: Val, kw: Val) -> Val {
    let base = xar_go_sanitize_ident(raw, kw);
    if (base == "_") {
        "_"
    } else {
        xar_go_fix_head(xar_go_ucfirst(base), kw)
    }
}

/// Build the per-program Go keyword, `scache`, and injective mangling map preventing symbol, builtin, and helper collisions.
pub fn xar_go_build_mangle(forms: Val, stbl: Val) -> Val {
    let kw00 = map_put(xar_go_kw_map(), "qm-on", true);
    let kw0 = xar_top_slash_marks(stbl, xar_merge_map(kw00, xar_qual_mods_loop(forms, HashMap::new())));
    let names = xar_collect_syms(forms, None, HashMap::new(), None);
    let udefs = xar_user_defs_loop(forms, HashMap::new());
    let inames = xar_go_internal_names();
    let res0 = map_put(xar_list_to_set(xar_go_helper_names()), "_", true);
    let taken0 = xar_mark_internal(map_keys(inames), res0);
    let kw1 = xar_mangle_marks_pfx(map_keys(inames), "int: ", kw0);
    let (bases, bmap) = xar_go_mangle_bases_and_map(names, kw0, HashMap::new(), HashMap::new());
    let (taken, ov, scache) = xar_go_mangle_assign2(names, kw0, bases, bmap, taken0, HashMap::new(), HashMap::new(), udefs);
    map_put(xar_mangle_marks(map_keys(taken), xar_merge_map(kw1, ov)), sym("scache"), scache)
}

/// Detect when a file consists of a single top-level `(module ...)` form so its name can drive the Go `package` clause.
pub fn xar_go_detect_sole_mod(forms: Val) -> Val {
    if (pairp(forms) &&
        tail(forms).is_none() &&
        pairp(head(forms)) &&
        symbolp(head(head(forms))) &&
        (head(head(forms)).to_string() == "module") &&
        pairp(tail(head(forms))) &&
        symbolp(head(tail(head(forms))))) {
        string_downcase(head(tail(head(forms))).to_string())
    } else {
        None
    }
}

/// Return the final segment of a dot-split module name list.
pub fn xar_go_last_dot_seg(segs: Val) -> Val {
    if tail(segs).is_none() {
        head(segs)
    } else {
        xar_go_last_dot_seg(tail(segs))
    }
}

/// Filter a module segment down to lowercase ASCII letters, digits, and underscores for a valid Go package name.
pub fn xar_go_pkg_clean_loop(s: Val, i: Val, n: Val, acc: Val) -> Val {
    if (i >= n) {
        bytes_concat(reverse(acc))
    } else {
        let cc = al_at(s, i);
        if ((cc >= 97) && (cc <= 122)) {
            xar_go_pkg_clean_loop(s, al_wrap((i + 1)), n, cons(bytes_byte(cc), acc))
        } else if ((cc >= 65) && (cc <= 90)) {
            xar_go_pkg_clean_loop(s, al_wrap((i + 1)), n, cons(bytes_byte(al_wrap((cc + 32))), acc))
        } else if ((cc >= 48) && (cc <= 57)) {
            xar_go_pkg_clean_loop(s, al_wrap((i + 1)), n, cons(bytes_byte(cc), acc))
        } else if ((cc == 95) || (cc == 45)) {
            xar_go_pkg_clean_loop(s, al_wrap((i + 1)), n, cons("_", acc))
        } else {
            xar_go_pkg_clean_loop(s, al_wrap((i + 1)), n, acc)
        }
    }
}

/// Derive a valid Go `package` identifier from a sole top-level module, defaulting to `alien` when absent or invalid.
pub fn xar_go_pkg_name(sole_mod: Val, kw: Val) -> Val {
    if sole_mod.is_none() {
        "alien"
    } else {
        let segs = xar_split_dot_loop(sole_mod, 0, sole_mod.len(), 0, None);
        let last = xar_go_last_dot_seg(segs);
        let clean = xar_go_pkg_clean_loop(last, 0, last.len(), None);
        if ((clean.len() == 0) ||
            (clean == "_") ||
            ((al_at(clean, 0) >= 48) && (al_at(clean, 0) <= 57)) ||
            kw.contains_key(clean)) {
            "alien"
        } else {
            clean
        }
    }
}

/// Check whether a module name is the file's sole top-level module so its declarations omit redundant prefixes.
pub fn xar_go_sole_mod_p(mlow: Val, stbl: Val) -> Val {
    ((!mlow.is_none()) && ((!stbl.is_none()) && (mlow == stbl.get("__go_sole_mod"))))
}

/// Join sanitized dot-separated module segments with `_` for flattened multi-module Go function prefixes.
pub fn xar_go_mod_flat_segs(segs: Val, kw: Val, acc: Val) -> Val {
    if segs.is_none() {
        string_join(reverse(acc), "_")
    } else {
        xar_go_mod_flat_segs(tail(segs), kw, cons(xar_go_sanitize_ident(head(segs), kw), acc))
    }
}

/// Compute the flattened lowercase module prefix placed before `__` for Go functions outside a sole module.
pub fn xar_go_mod_flat_pfx(mlow: Val, kw: Val) -> Val {
    xar_go_mod_flat_segs(xar_split_dot_loop(mlow, 0, mlow.len(), 0, None), kw, None)
}

/// Concatenate PascalCase segments of a module path for flattened Go type prefixes.
pub fn xar_go_mod_pascal_segs(segs: Val, kw: Val, acc: Val) -> Val {
    if segs.is_none() {
        bytes_concat(reverse(acc))
    } else {
        xar_go_mod_pascal_segs(tail(segs), kw, cons(xar_go_pascal_ident(head(segs), kw), acc))
    }
}

/// Compute the flattened PascalCase module prefix placed before `__` for Go structs and ADTs outside a sole module.
pub fn xar_go_mod_pascal_pfx(mlow: Val, kw: Val) -> Val {
    xar_go_mod_pascal_segs(xar_split_dot_loop(mlow, 0, mlow.len(), 0, None), kw, None)
}

/// Resolve a type or ADT variant name to its Go PascalCase identifier, applying module prefixes and scanned source casing.
pub fn xar_go_lookup_pascal(raw: Val, env: Val, stbl: Val, kw: Val) -> Val {
    let (tmod, mem) = xar_resolve_mod_sym(raw, true, env, stbl);
    if (!tmod.is_none()) {
        let qlow = concat(tmod, "/", string_downcase(mem));
        let hit = (if stbl.is_none() { None } else { stbl.get(concat("__pascal_", qlow)) });
        let mbase = (if hit.is_none() { xar_pascal_loop(mem, 0, mem.len(), true, None) } else { hit });
        if al_truthy(&(xar_go_sole_mod_p(tmod, stbl))) {
            xar_go_fix_head(mbase, kw)
        } else {
            xar_go_fix_head(concat(xar_go_mod_pascal_pfx(tmod, kw), "__", mbase), kw)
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
            let low = string_downcase(raw);
            let hit = (if stbl.is_none() { None } else { stbl.get(concat("__pascal_", low)) });
            let mbase = (if hit.is_none() { xar_pascal_loop(mem_2, 0, mem_2.len(), true, None) } else { hit });
            concat(xar_go_fmt_mod_path(pfx, kw), ".", xar_go_fix_head(mbase, kw))
        } else {
            let low = string_downcase(raw);
            let hit = (if stbl.is_none() { None } else { stbl.get(concat("__pascal_", low)) });
            let base = (if hit.is_none() { xar_pascal_loop(raw, 0, raw.len(), true, None) } else { hit });
            xar_go_fix_head(base, kw)
        }
    }
}

/// Resolve a symbol reference in Go by checking local bindings, module-qualified targets, and injective mangling in order.
pub fn xar_go_env_lookup(raw: Val, env: Val, stbl: Val) -> Val {
    let hit = xar_env_rmap(env).get(raw);
    if al_truthy(&(hit)) {
        hit
    } else {
        let kw = xar_env_kw(env);
        let (tmod, mem) = xar_resolve_mod_sym(raw, None, env, stbl);
        if (!tmod.is_none()) {
            if al_truthy(&(xar_go_sole_mod_p(tmod, stbl))) {
                xar_go_sanitize_ident(mem, kw)
            } else {
                xar_go_fix_head(concat(xar_go_mod_flat_pfx(tmod, kw), "__", xar_go_sanitize_ident(mem, kw)), kw)
            }
        } else {
            xar_go_sanitize_ident(raw, kw)
        }
    }
}

/// Record flattened Go function names inside a `(module ...)` body as used identifiers so locals never shadow them.
pub fn xar_go_collect_mod_flat_defs(forms: Val, kw: Val, mlow: Val, stbl: Val, used: Val) -> Val {
    if forms.is_none() {
        used
    } else {
        let f = head(forms);
        let rem = tail(forms);
        if (pairp(f) &&
            symbolp(head(f)) &&
            (xar_proper_list_len(f) >= 3) &&
            (((al_eq(head(f), sym("defun")) ||
                        al_eq(head(f), sym("defun-local")) ||
                        al_eq(head(f), sym("def")) ||
                        al_eq(head(f), sym("def-"))) &&
                    al_truthy(&(xar_fn_hdr_p(head(tail(f)))))) ||
                (al_eq(head(f), sym("defmacro")) && symbolp(head(tail(f)))))) {
            let (_fsym, fraw, _tps) = xar_split_fn_hdr(head(tail(f)));
            let base_fn = xar_go_sanitize_ident(fraw, kw);
            let flat_fn = if al_truthy(&(xar_go_sole_mod_p(mlow, stbl))) {
                base_fn
            } else {
                xar_go_fix_head(concat(xar_go_mod_flat_pfx(mlow, kw), "__", base_fn), kw)
            };
            xar_go_collect_mod_flat_defs(rem, kw, mlow, stbl, map_put(used, flat_fn, true))
        } else {
            xar_go_collect_mod_flat_defs(rem, kw, mlow, stbl, used)
        }
    }
}

/// Pre-register top-level and nested module function names in the Go used-identifier set before rendering bodies.
pub fn xar_go_collect_top_defs(forms: Val, kw: Val, curmod: Val, stbl: Val, used: Val) -> Val {
    if forms.is_none() {
        used
    } else {
        let f = head(forms);
        let rem = tail(forms);
        if (!(pairp(f) && symbolp(head(f)))) {
            xar_go_collect_top_defs(rem, kw, curmod, stbl, used)
        } else {
            let hn = head(f).to_string();
            let flen = xar_proper_list_len(f);
            if ((flen >= 3) &&
                ((((hn == "defun") || (hn == "defun-local") || (hn == "def") || (hn == "def-")) &&
                        al_truthy(&(xar_fn_hdr_p(head(tail(f)))))) ||
                    ((hn == "defmacro") && symbolp(head(tail(f)))))) {
                let (_fsym, fraw, _tps) = xar_split_fn_hdr(head(tail(f)));
                let base_fn = xar_go_sanitize_ident(fraw, kw);
                let u1 = map_put(used, base_fn, true);
                let u2 = if ((!curmod.is_none()) && (!(al_truthy(&(xar_go_sole_mod_p(curmod, stbl)))))) {
                    map_put(u1, xar_go_fix_head(concat(xar_go_mod_flat_pfx(curmod, kw), "__", base_fn), kw), true)
                } else {
                    u1
                };
                xar_go_collect_top_defs(rem, kw, curmod, stbl, u2)
            } else if ((hn == "module") && (flen >= 2) && symbolp(head(tail(f)))) {
                let mlow = string_downcase(head(tail(f)).to_string());
                let u1 = xar_go_collect_mod_flat_defs(tail(tail(f)), kw, mlow, stbl, used);
                xar_go_collect_top_defs(rem, kw, curmod, stbl, u1)
            } else {
                xar_go_collect_top_defs(rem, kw, curmod, stbl, used)
            }
        }
    }
}

/// Populate the Go lexical rename map with top-level function and macro bindings for calls within the current scope.
pub fn xar_go_seed_def_names(forms: Val, rmap: Val, kw: Val, curmod: Val, stbl: Val) -> Val {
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
            let base = xar_go_sanitize_ident(raw, kw);
            let nm = if ((!curmod.is_none()) && (!(al_truthy(&(xar_go_sole_mod_p(curmod, stbl)))))) {
                xar_go_fix_head(concat(xar_go_mod_flat_pfx(curmod, kw), "__", base), kw)
            } else {
                base
            };
            xar_go_seed_def_names(tail(forms), map_put(rmap, raw, nm), kw, curmod, stbl)
        } else {
            xar_go_seed_def_names(tail(forms), rmap, kw, curmod, stbl)
        }
    }
}

/// Seed a Go scope environment with top-level definition names and used-identifier reservations before rendering.
pub fn xar_go_env_seed_top_defs(forms0: Val, env: Val, stbl: Val) -> Val {
    let forms = xar_expand_impl_forms_in(forms0, env, stbl, None);
    let kw = xar_env_kw(env);
    let cm = xar_env_curmod(env);
    let u1 = xar_go_collect_top_defs(forms, kw, cm, stbl, xar_env_used(env));
    let rm = xar_go_seed_def_names(forms, xar_env_rmap(env), kw, cm, stbl);
    vec![rm, u1, kw, cm, xar_env_aliases(env), xar_env_unqual(env)]
}

/// Translate an Alien gradual type (primitives, slices, maps, pairs, closed unions, typed actor
/// handles, funcs, generic ADTs) into Go type syntax.
pub fn xar_go_render_type_tp(ty0: Val, kw: Val, env: Val, stbl: Val, tpset: Val) -> Val {
    let ty = xar_canon_or_nil_ty(ty0);
    let eff_tp = xar_eff_tpset(tpset, stbl);
    if al_truthy(&(xar_t12_sym_lit_p(ty))) {
        xar_t12_sym_union_alsym(vec![xar_t12_sym_lit_name(ty)])
    } else if al_truthy(&(xar_t12_refine_p(ty, stbl, xar_env_to_mod_ctx(env)))) {
        xar_t12_refine_decorate(
            xar_go_render_type_tp(xar_t12_refine_base(ty), kw, env, stbl, tpset),
            xar_t12_refine_note(ty),
            "go"
        )
    } else if al_truthy(&(xar_t15_record_p(ty))) {
        xar_t15_render_record(ty, "go", kw, env, stbl, eff_tp)
    } else if al_truthy(&(xar_t18b_dyn_type_p(ty))) {
        xar_t18b_render_dyn_type(ty, "go", kw, env, stbl, eff_tp)
    } else if al_truthy(&(xar_t15_projection_trait(ty, stbl))) {
        xar_t15_go_proj_type(ty, kw, env, stbl, eff_tp)
    } else if symbolp(ty) {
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
                xar_go_pascal_ident(nm, kw)
            }
        } else if al_truthy(&(xar_str_eq2(nm, "i64", "fixnum"))) {
            "int64"
        } else if (nm == "int") {
            xar_t11_int_name(stbl, "go")
        } else if al_truthy(&(xar_str_eq2(nm, "num", "number"))) {
            "any"
        } else if al_truthy(&(xar_str_eq2(nm, "f64", "float"))) {
            "float64"
        } else if al_truthy(&(xar_str_eq2(nm, "bool", "boolean"))) {
            "bool"
        } else if ((nm == "str") || (nm == "string") || (nm == "slice")) {
            "string"
        } else if al_truthy(&(xar_str_eq2(nm, "sym", "symbol"))) {
            "AlSym"
        } else if (nm == "f64-vec") {
            "[]float64"
        } else if (nm == "i64-vec") {
            "[]int64"
        } else if (nm == "f32-vec") {
            "[]float32"
        } else if (nm == "i32-vec") {
            "[]int32"
        } else if (nm == "u8-vec") {
            "[]uint8"
        } else if (nm == "pid") {
            "AlPid[any]"
        } else if ((nm == "any") || (nm == "val") || (nm == "t")) {
            "any"
        } else if ((nm == "list") || (nm == "vec") || (nm == "vector") || (nm == "pvec")) {
            "[]any"
        } else if (nm == "map") {
            "map[any]any"
        } else if (nm == "pair") {
            "AlPair"
        } else if (nm == "tuple") {
            "[]any"
        } else if (nm == "future") {
            "any"
        } else {
            xar_go_lookup_pascal(raw_sym, env, stbl, kw)
        }
    } else if (pairp(ty) && symbolp(head(ty))) {
        let (_isb, hn) = xar_strip_bang(string_downcase(head(ty).to_string()));
        let args = xar_strip_eff_type_args(tail(ty), hn, stbl, xar_env_to_mod_ctx(env));
        if (hn == "?") {
            let inner = (if pairp(args) { xar_go_render_type_tp(head(args), kw, env, stbl, tpset) } else { "any" });
            if ((inner == "any") ||
                ((inner.len() >= 4) &&
                    ((&inner[0..4] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "any ")) ||
                ((inner.len() > 0) && (al_at(inner, 0) == 42))) {
                inner
            } else {
                concat("*", inner)
            }
        } else if (hn == "tuple") {
            "[]any"
        } else if (hn == "future") {
            "any"
        } else if ((hn == "list") || (hn == "vec") || (hn == "pvec")) {
            let elem = (if pairp(args) { xar_go_render_type_tp(head(args), kw, env, stbl, tpset) } else { "any" });
            let vlen = (if (hn == "list") { -1 } else { xar_vec_tail_len(args) });
            let slen = xar_t12_len_ident(
                (if (hn == "list") { "" } else { xar_t12_vec_tail_len_sym(args, stbl, eff_tp) }),
                kw
            );
            if (slen.len() > 0) {
                concat("[]", elem, xar_t12_len_cmt_s(slen))
            } else if (vlen < 0) {
                concat("[]", elem)
            } else if al_truthy(&(xar_str_contains_p(elem, "/* len="))) {
                concat("[]", xar_len_cmt(vlen), " ", elem)
            } else {
                concat("[]", elem, xar_len_cmt(vlen))
            }
        } else if al_truthy(&(xar_prim_vec_head_p(hn))) {
            let vlen = xar_prim_vec_len(args);
            let slen = xar_t12_len_ident(xar_t12_prim_vec_len_sym(args, stbl, eff_tp), kw);
            if (slen.len() > 0) {
                concat("[]", xar_go_prim_vec_elem(hn), xar_t12_len_cmt_s(slen))
            } else if (vlen < 0) {
                xar_go_render_type_tp(head(ty), kw, env, stbl, tpset)
            } else {
                concat("[]", xar_go_prim_vec_elem(hn), xar_len_cmt(vlen))
            }
        } else if (hn == "map") {
            let kt = (if pairp(args) { xar_go_render_type_tp(head(args), kw, env, stbl, tpset) } else { "any" });
            let vt = if (pairp(args) && pairp(tail(args))) {
                xar_go_render_type_tp(head(tail(args)), kw, env, stbl, tpset)
            } else {
                "any"
            };
            concat("map[", kt, "]", vt)
        } else if (hn == "pair") {
            let at = (if pairp(args) { xar_go_render_type_tp(head(args), kw, env, stbl, tpset) } else { "any" });
            let bt = if (pairp(args) && pairp(tail(args))) {
                xar_go_render_type_tp(head(tail(args)), kw, env, stbl, tpset)
            } else {
                "any"
            };
            concat("struct{ Head ", at, "; Tail ", bt, " }")
        } else if (hn == "values") {
            if (pairp(args) && tail(args).is_none()) {
                xar_go_render_type_tp(head(args), kw, env, stbl, tpset)
            } else {
                "[]any"
            }
        } else if al_truthy(&(xar_str_eq2(hn, "fn", "function"))) {
            let ps = if (pairp(args) && al_truthy(&(xar_proper_list_p(head(args))))) {
                xar_go_render_type_list(head(args), kw, env, stbl, tpset, None)
            } else {
                None
            };
            let rt = if (pairp(args) && pairp(tail(args))) {
                xar_go_render_ret_type_tp(head(tail(args)), kw, env, stbl, tpset)
            } else {
                "any"
            };
            if (rt.len() == 0) {
                concat("func(", string_join(ps, ", "), ")")
            } else {
                concat("func(", string_join(ps, ", "), ") ", rt)
            }
        } else if (hn == "struct") {
            if (pairp(args) && tail(args).is_none()) {
                xar_go_render_type_tp(head(args), kw, env, stbl, tpset)
            } else {
                "any"
            }
        } else if (hn == "or") {
            let sn = xar_t12_sym_union_names(xar_flatten_or_args(args));
            if (!sn.is_none()) {
                xar_t12_sym_union_alsym(sn)
            } else {
                let ts = xar_dedup_strs(
                    xar_strip_blk_cmts_list(
                        xar_go_render_type_list(xar_flatten_or_args(args), kw, env, stbl, tpset, None),
                        None
                    )
                );
                if ts.is_none() {
                    "any"
                } else if tail(ts).is_none() {
                    head(ts)
                } else {
                    concat("any /* ", string_join(ts, " | "), " */")
                }
            }
        } else if (hn == "pid") {
            if pairp(args) {
                concat("AlPid[", xar_go_render_type_tp(head(args), kw, env, stbl, tpset), "]")
            } else {
                "AlPid[any]"
            }
        } else {
            let cname = xar_go_lookup_pascal(head(ty).to_string(), env, stbl, kw);
            let ts = xar_go_render_type_list(args, kw, env, stbl, eff_tp, None);
            if ts.is_none() {
                cname
            } else {
                concat(cname, "[", string_join(ts, ", "), "]")
            }
        }
    } else {
        "any"
    }
}

/// Format a Go function return type, mapping `(values ...)` annotations to native Go multi-return tuple syntax.
pub fn xar_go_render_ret_type_tp(ty: Val, kw: Val, env: Val, stbl: Val, tpset: Val) -> Val {
    if (pairp(ty) && symbolp(head(ty)) && (string_downcase(head(ty).to_string()) == "values")) {
        let ts = xar_go_render_type_list(tail(ty), kw, env, stbl, tpset, None);
        let n = xar_proper_list_len(ts);
        if (n == 0) {
            "any"
        } else if (n == 1) {
            head(ts)
        } else {
            concat("(", string_join(ts, ", "), ")")
        }
    } else {
        xar_go_render_type_tp(ty, kw, env, stbl, tpset)
    }
}

/// Build a parenthesized Go multi-return tuple type of `any` slots for unannotated multi-value functions.
pub fn xar_go_any_tuple(n: Val, acc: Val) -> Val {
    if (n <= 0) {
        concat("(", string_join(acc, ", "), ")")
    } else {
        xar_go_any_tuple(al_wrap((n - 1)), cons("any", acc))
    }
}

/// Detect tail (values e1 e2 ...) arity for unannotated functions so Go emits multi-return.
pub fn xar_go_expr_values_arity(e: Val) -> Val {
    if (!(pairp(e) && symbolp(head(e)))) {
        0
    } else {
        let hn = head(e).to_string();
        let args = tail(e);
        if (hn == "values") {
            let k = xar_proper_list_len(args);
            if (k >= 2) {
                k
            } else {
                0
            }
        } else if ((hn == "let") || (hn == "let*") || (hn == "par-let")) {
            if (pairp(args) && pairp(tail(args))) {
                xar_go_body_values_arity(tail(args))
            } else {
                0
            }
        } else if ((hn == "mv-let") || (hn == "bind")) {
            if (pairp(args) && pairp(tail(args)) && pairp(tail(tail(args)))) {
                xar_go_body_values_arity(tail(tail(args)))
            } else {
                0
            }
        } else if ((hn == "progn") || (hn == "with-arena")) {
            xar_go_body_values_arity(args)
        } else if ((hn == "if") && (xar_proper_list_len(args) >= 2)) {
            let a1 = xar_go_expr_values_arity(head(tail(args)));
            if (a1 >= 2) {
                a1
            } else if pairp(tail(tail(args))) {
                xar_go_expr_values_arity(head(tail(tail(args))))
            } else {
                0
            }
        } else {
            0
        }
    }
}

/// Render an integer literal for Go, wrapping values outside signed 64-bit range in `alBigInt("...")`.
pub fn xar_go_int_lit(q: Val) -> Val {
    if ((q > 9223372036854775807) || (q < -9223372036854775808)) {
        concat("alBigInt(\"", q.to_string(), "\")")
    } else {
        q.to_string()
    }
}

/// Render a quoted list as a Go `[]any{...}` slice literal, falling back to `alCons` chains for dotted tails.
pub fn xar_go_render_quote_list(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        xar_fmt_delim("[]any{", "}", reverse(acc), "\t", true, 96)
    } else if (pairp(xs) && (!(symbolp(head(xs)) && al_eq(head(xs), sym("__xa_vec_lit"))))) {
        xar_go_render_quote_list(tail(xs), cons(xar_go_render_quote(head(xs)), acc))
    } else {
        xar_go_fold_cons(acc, xar_go_render_quote(xs))
    }
}

/// Render a quasiquoted list via `alList(...)` or `alCons` chains while threading quasiquote nesting depth.
pub fn xar_go_render_qq_list(xs: Val, env: Val, stbl: Val, depth: Val, acc: Val) -> Val {
    if xs.is_none() {
        concat("alList(", string_join(reverse(acc), ", "), ")")
    } else if pairp(xs) {
        xar_go_render_qq_list(tail(xs), env, stbl, depth, cons(xar_go_render_qq(head(xs), env, stbl, depth), acc))
    } else {
        xar_go_fold_cons(acc, xar_go_render_qq(xs, env, stbl, depth))
    }
}

/// Parenthesize a Go subexpression when needed so unary operators or calls bind safely.
pub fn xar_go_wrap_recv(s: Val) -> Val {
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

/// Render an expression in Go boolean context using native `!`/`&&`/`||` and wrapping non-booleans in `alTruthy(...)`.
pub fn xar_go_render_cond(expr: Val, env: Val, stbl: Val) -> Val {
    let hn = (if (pairp(expr) && symbolp(head(expr))) { head(expr).to_string() } else { "" });
    let local = (!xar_env_rmap(env).get(hn).is_none());
    let args = (if pairp(expr) { tail(expr) } else { None });
    let n = xar_proper_list_len(args);
    if al_truthy(&(xar_t18_predicate_p(expr))) {
        xar_t18_expr(expr, env, stbl, "go")
    } else if ((!al_truthy(&(local))) && (hn == "not") && (n == 1)) {
        concat("(!", xar_go_wrap_recv(xar_go_render_cond(head(args), env, stbl)), ")")
    } else if ((!al_truthy(&(local))) && al_truthy(&(xar_str_eq2(hn, "and", "or"))) && (n >= 2)) {
        xar_fmt_bin_chain(
            xar_go_render_cond_list(args, env, stbl, None),
            (if (hn == "and") { "&&" } else { "||" }),
            "\t",
            96
        )
    } else {
        let s = xar_go_render_expr(expr, env, stbl);
        if al_truthy(&(xar_static_bool_p(expr, env))) {
            s
        } else {
            concat("alTruthy(", s, ")")
        }
    }
}

/// Return capped Go tab indentation (<= 200 tabs) for chained `alAnd`/`alOr` assembly.
// local
fn xar_go_andor_pad(depth: i64) -> String {
    xar_go_indent((if (depth > 200) { 200 } else { depth }))
}

/// Assemble outer multiline Go `alAnd`/`alOr` frames in O(N) with a single `bytes-concat`.
// local
fn xar_go_andor_ml(fn_: String, frames: Val, acc: String, depth: i64, rev_pfxs: XarStrlist, sfxs: XarStrlist) -> String {
    if frames.is_none() {
        let mid = xar_indent_cont(acc, xar_go_andor_pad(depth));
        bytes_concat(xar_chain_rev_append(rev_pfxs, cons(mid, sfxs)))
    } else {
        let first_s = head(frames);
        let p0 = xar_go_andor_pad(depth);
        let p1 = xar_go_andor_pad(al_wrap((depth + 1)));
        let p2 = xar_go_andor_pad(al_wrap((depth + 2)));
        let pfx = concat(fn_, "(\n", p1, xar_indent_cont(first_s, p1), ",\n", p1, "func() any {\n", p2, "return ");
        let sfx = concat("\n", p1, "},\n", p0, ")");
        xar_go_andor_ml(fn_, tail(frames), acc, al_wrap((depth + 2)), cons(pfx, rev_pfxs), cons(sfx, sfxs))
    }
}

/// Fold inner Go `alAnd`/`alOr` frames inline while <= 96 chars with no newline, then assemble in O(N).
// local
fn xar_go_andor_fold(fn_: String, frames: Val, acc: String) -> String {
    if frames.is_none() {
        acc
    } else {
        let first_s = head(frames);
        let can_in = ((acc.len() <= 96) && (string_find(acc, "\n", 0) < 0));
        let inline = if al_truthy(&(can_in)) {
            concat(fn_, "(", first_s, ", func() any { return ", acc, " })")
        } else {
            ""
        };
        if (al_truthy(&(can_in)) && (inline.len() <= 96) && (string_find(inline, "\n", 0) < 0)) {
            xar_go_andor_fold(fn_, tail(frames), inline)
        } else {
            xar_go_andor_ml(fn_, reverse(frames), acc, 0, None, None)
        }
    }
}

/// Tail-recursively collect Go `alAnd`/`alOr` operand frames left-to-right up to any static-bool suffix.
// local
fn xar_go_andor_collect(hn: Val, fn_: String, args: Val, env: Val, stbl: Val, idx: i64, bt_start: i64, frames: Val) -> String {
    if (!pairp(tail(args))) {
        xar_go_andor_fold(fn_, frames, xar_go_render_expr(head(args), env, stbl))
    } else if (idx >= bt_start) {
        let vals = xar_go_render_expr_list(args, env, stbl, None);
        let tail_s = xar_fmt_bin_chain(vals, (if (hn == "and") { "&&" } else { "||" }), "\t", 96);
        xar_go_andor_fold(fn_, frames, tail_s)
    } else {
        let first_s = xar_go_render_expr(head(args), env, stbl);
        xar_go_andor_collect(hn, fn_, tail(args), env, stbl, al_wrap((idx + 1)), bt_start, cons(first_s, frames))
    }
}

/// Render value-producing `and`/`or` in Go, using native `&&`/`||` when statically boolean and lazy `alAnd`/`alOr` thunks otherwise.
pub fn xar_go_render_andor(hn: Val, args: Val, env: Val, stbl: Val) -> Val {
    let fargs = xar_flatten_andor_args(hn, args, env);
    if (!pairp(fargs)) {
        if (hn == "and") {
            "true"
        } else {
            "nil"
        }
    } else if (!pairp(tail(fargs))) {
        xar_go_render_expr(head(fargs), env, stbl)
    } else {
        xar_go_andor_collect(hn, (if (hn == "and") { "alAnd" } else { "alOr" }), fargs, env, stbl, 0, xar_andor_bool_tail_start(fargs, env, 0, -1), None)
    }
}

/// Map Alien arithmetic, bitwise, and comparison primitives to their corresponding Go infix operator tokens.
pub fn xar_go_infix_op(hn: Val) -> Val {
    if ((hn == "+") || (hn == "fx+") || (hn == "f64+")) {
        "+"
    } else if ((hn == "-") || (hn == "fx-") || (hn == "f64-")) {
        "-"
    } else if ((hn == "*") || (hn == "fx*") || (hn == "f64*")) {
        "*"
    } else if (hn == "f64/") {
        "/"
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
    } else if ((hn == "=") || (hn == "fx=") || (hn == "f64=")) {
        "=="
    } else {
        None
    }
}

/// Check whether a Go infix operator is a comparison requiring chained `&&` expansion for 3+ operands.
pub fn xar_go_cmp_op_p(op: Val) -> Val {
    ((op == "<") || ((op == "<=") || ((op == ">") || ((op == ">=") || (op == "==")))))
}

/// Render an Alien infix call in Go, handling 0-ary identities, unary negation, and variadic comparison chains.
pub fn xar_go_render_infix_raw(hn: Val, args: Val, env: Val, stbl: Val) -> Val {
    let op = xar_go_infix_op(hn);
    let n = xar_proper_list_len(args);
    if (n == 0) {
        if ((hn == "+") || (hn == "fx+") || (hn == "f64+")) {
            "0"
        } else if ((hn == "*") || (hn == "fx*") || (hn == "f64*")) {
            "1"
        } else {
            concat(xar_go_sanitize_ident(hn, xar_env_kw(env)), "()")
        }
    } else if (n == 1) {
        let a0 = xar_go_render_expr(head(args), env, stbl);
        if ((hn == "-") || (hn == "fx-") || (hn == "f64-")) {
            concat("(-", xar_go_wrap_recv(a0), ")")
        } else if ((hn == "+") ||
            (hn == "fx+") ||
            (hn == "f64+") ||
            (hn == "*") ||
            (hn == "fx*") ||
            (hn == "f64*")) {
            a0
        } else {
            concat(xar_go_sanitize_ident(hn, xar_env_kw(env)), "(", a0, ")")
        }
    } else if (al_truthy(&(xar_go_cmp_op_p(op))) && (n >= 3)) {
        xar_go_render_cmp_chain(op, xar_go_render_expr_list(args, env, stbl, None), None)
    } else if (al_truthy(&(xar_str_eq2(hn, "fxshl", "fxshr"))) && (n == 2)) {
        let a0 = xar_go_render_expr(head(args), env, stbl);
        let a1 = xar_go_render_expr(head(tail(args)), env, stbl);
        let fn_ = (if (hn == "fxshl") { "alShl" } else { "alShr" });
        concat(fn_, "(", a0, ", ", a1, ")")
    } else {
        let vals = xar_go_render_expr_list(args, env, stbl, None);
        concat("(", string_join(vals, concat(" ", op, " ")), ")")
    }
}

/// Render a Go infix expression, wrapping fixnum arithmetic ops in `alWrap(...)` to preserve 61-bit wrap semantics.
pub fn xar_go_render_infix(hn: Val, args: Val, env: Val, stbl: Val) -> Val {
    let s = xar_go_render_infix_raw(hn, args, env, stbl);
    if (al_truthy(&(xar_fx_wrap_op_p(hn))) && (xar_proper_list_len(args) >= 1)) {
        concat("alWrap(", s, ")")
    } else {
        s
    }
}

/// Pair alternating key/value Go expressions into `k: v` entries for a Go map literal.
pub fn xar_go_render_map_pairs(vals: XarStrlist, acc: XarStrlist) -> XarStrlist {
    if vals.is_none() {
        reverse(acc)
    } else {
        let k = head(vals);
        let v = al_list_head_or(tail(vals), "nil");
        let rem = (if pairp(tail(vals)) { tail(tail(vals)) } else { None });
        xar_go_render_map_pairs(rem, cons(concat(k, ": ", v), acc))
    }
}

/// Render `(map k1 v1 ...)` as a Go `map[any]any{...}` composite literal.
pub fn xar_go_render_map_expr(args: Val, env: Val, stbl: Val) -> Val {
    if args.is_none() {
        "map[any]any{}"
    } else {
        let vals = xar_go_render_expr_list(args, env, stbl, None);
        let pairs = xar_go_render_map_pairs(vals, None);
        xar_fmt_delim("map[any]any{", "}", pairs, "\t", true, 96)
    }
}

/// Format struct or ADT variant constructor arguments as exported `Field: val` Go composite-literal entries.
pub fn xar_go_struct_lit_fields(fnames: Val, vals: Val, kw: Val, acc: Val) -> Val {
    if (fnames.is_none() || vals.is_none()) {
        string_join(reverse(acc), ", ")
    } else {
        let fnm = xar_go_field_name(head(fnames).to_string(), kw);
        xar_go_struct_lit_fields(tail(fnames), tail(vals), kw, cons(concat(fnm, ": ", head(vals)), acc))
    }
}

/// Render an ADT variant constructor call as a Go composite struct literal, applying any multi-variant
/// rename and expected generic type-argument instantiation (e.g. `GBoxVariant[int64]`).
pub fn xar_go_render_adt_lit_ty(hn: Val, args: Val, env: Val, stbl: Val, exp_ty: Val) -> Val {
    let (ak, bk, _m, _tm) = xar_resolve_adt_var(hn, env, stbl);
    let kw = xar_env_kw(env);
    let vname0 = xar_go_adt_vname(hn, env, stbl, kw);
    let adt_tname = if ((!ak.is_none()) && (!stbl.is_none())) {
        stbl.get(concat("__go_vgeneric_", ak))
    } else {
        None
    };
    let targs = if (!adt_tname.is_none()) {
        xar_go_extract_targs(exp_ty, adt_tname)
    } else {
        xar_go_extract_targs(exp_ty, vname0)
    };
    let vname = concat(vname0, targs);
    let fnames = (if bk.is_none() { None } else { stbl.get(bk) });
    let vals = xar_go_render_expr_list(args, env, stbl, None);
    let vn = xar_proper_list_len(vals);
    let fn_ = xar_proper_list_len(fnames);
    if (vn == 0) {
        concat(vname, "{}")
    } else if (vn == fn_) {
        concat(vname, "{", xar_go_struct_lit_fields(fnames, vals, kw, None), "}")
    } else {
        concat(vname, "{", string_join(vals, ", "), "}")
    }
}

/// Render function call arguments in Go while passing expected parameter types to direct generic ADT
/// constructor calls and bare zero-field ADT constructors so Go structs receive their type instantiation.
pub fn xar_go_render_call_args(xs: Val, ptys: Val, env: Val, stbl: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else if pairp(xs) {
        let a = head(xs);
        let et = (if pairp(ptys) { head(ptys) } else { None });
        let rem_pt = (if (pairp(ptys) && pairp(tail(ptys))) { tail(ptys) } else { ptys });
        let s = (if ((!et.is_none()) &&
            pairp(a) &&
            symbolp(head(a)) &&
            al_truthy(&(xar_adt_ctor_head_p(head(a).to_string(), env, stbl)))) { xar_go_render_adt_lit_ty(head(a).to_string(), tail(a), env, stbl, xar_go_render_type(et, xar_env_kw(env), env, stbl)) } else { (if ((!et.is_none()) &&
            symbolp(a) &&
            xar_env_rmap(env).get(a.to_string()).is_none() &&
            al_truthy(&(xar_adt_zero_field_in_p(a, env, stbl)))) { xar_go_render_adt_lit_ty(a.to_string(), None, env, stbl, xar_go_render_type(et, xar_env_kw(env), env, stbl)) } else { xar_go_render_expr(a, env, stbl) }) });
        xar_go_render_call_args(tail(xs), rem_pt, env, stbl, cons(s, acc))
    } else {
        reverse(cons(xar_go_render_expr(xs, env, stbl), acc))
    }
}

/// Wrap a statement-oriented Alien form in an immediately invoked Go `func() any { ... }()` expression,
/// clearing any enclosing concrete return type so nested ADT literals are not mis-instantiated.
pub fn xar_go_render_iife(expr: Val, env: Val, stbl: Val) -> Val {
    let stbl_any = (if stbl.is_none() { None } else { map_put(stbl, "__go_cur_ret_ty", None) });
    let bstr = xar_go_render_stmts(vec![expr], "ret", 1, env, stbl_any, None, None);
    concat("func() any {\n", bstr, "}()")
}

/// Render a `(lambda ((x T) y) [-> RetType] body...)` form as a Go anonymous `func(...) RetType { ... }` literal.
pub fn xar_go_render_lambda_expr(params: Val, rest: Val, env: Val, stbl: Val) -> Val {
    let (has_ret, raw_ret, body) = xar_split_defun_body(rest);
    let (pnames, ptypes, has_rest, _preqs, _uniqs, env2) = xar_go_bind_params(params, None, env, stbl);
    let (ret_ty_expr, _hrp, _rpred) = if al_truthy(&(has_ret)) {
    xar_split_ret_refinement_tp(raw_ret, stbl, xar_eff_tpset(None, stbl), xar_env_to_mod_ctx(env))
} else {
    (None, None, None)
};
    let kw = xar_env_kw(env);
    let pstr = xar_go_fmt_params(pnames, ptypes, has_rest, None);
    let multi_ret = (if al_truthy(&(has_ret)) { xar_go_multi_ret_ty_p(ret_ty_expr) } else { None });
    let ret_ann = if al_truthy(&(has_ret)) {
        xar_go_render_ret_type_tp(ret_ty_expr, kw, env2, stbl, None)
    } else {
        "any"
    };
    let ret_mode = (if ((ret_ann == "any") || (ret_ann.len() == 0)) { "ret" } else { "ret-typed" });
    let stbl_body = (if stbl.is_none() { None } else { (if ((ret_mode == "ret-typed") && (!al_truthy(&(multi_ret)))) { map_put(stbl, "__go_cur_ret_ty", ret_ann) } else { map_put(stbl, "__go_cur_ret_ty", None) }) });
    let ret_sp = (if (ret_ann.len() == 0) { "" } else { concat(" ", ret_ann) });
    let b1 = (if body.is_none() { vec![None] } else { body });
    let bstr = xar_go_render_stmts(b1, ret_mode, 1, env2, stbl_body, multi_ret, None);
    concat("func(", pstr, ")", ret_sp, " {\n", bstr, "}")
}

/// Render a Go expression in tail return position, propagating the enclosing function's concrete
/// return type into direct and zero-field generic ADT constructors when present, and rendering a
/// value-position `and`/`or` in boolean context when the function returns `bool` (the lazy
/// `alAnd`/`alOr` thunks yield `any`, which Go will not return as a `bool`).
pub fn xar_go_render_ret_expr(expr: Val, env: Val, stbl: Val) -> Val {
    let rty = (if stbl.is_none() { None } else { stbl.get("__go_cur_ret_ty") });
    if (stringp(rty) &&
        (rty.len() > 0) &&
        pairp(expr) &&
        symbolp(head(expr)) &&
        al_truthy(&(xar_adt_ctor_head_p(head(expr).to_string(), env, stbl)))) {
        xar_go_render_adt_lit_ty(head(expr).to_string(), tail(expr), env, stbl, rty)
    } else if (stringp(rty) &&
        (rty.len() > 0) &&
        symbolp(expr) &&
        xar_env_rmap(env).get(expr.to_string()).is_none() &&
        al_truthy(&(xar_adt_zero_field_in_p(expr, env, stbl)))) {
        xar_go_render_adt_lit_ty(expr.to_string(), None, env, stbl, rty)
    } else if ((rty == "bool") &&
        pairp(expr) &&
        symbolp(head(expr)) &&
        al_truthy(&(xar_str_eq2(head(expr).to_string(), "and", "or"))) &&
        xar_env_rmap(env).get(head(expr).to_string()).is_none() &&
        al_truthy(&(xar_proper_list_p(tail(expr)))) &&
        (xar_proper_list_len(tail(expr)) >= 2) &&
        (!(al_truthy(&(xar_all_static_bool_p(tail(expr), env)))))) {
        xar_go_render_cond(expr, env, stbl)
    } else if (stringp(rty) && (rty.len() > 0)) {
        let t15_hit = xar_t15_go_render_ret_hook(expr, rty, env, stbl);
        if (!t15_hit.is_none()) {
            t15_hit
        } else {
            xar_go_render_expr(expr, env, stbl)
        }
    } else {
        xar_go_render_expr(expr, env, stbl)
    }
}

/// Render a user function call in Go, passing any prescanned parameter types so direct generic ADT
/// constructor arguments receive their expected Go type instantiation.
pub fn xar_go_render_user_call(hn: Val, args: Val, env: Val, stbl: Val) -> Val {
    let fn_ = xar_go_env_lookup(hn, env, stbl);
    let cm = xar_env_curmod(env);
    let low = string_downcase(hn);
    let ptys = if stbl.is_none() {
        None
    } else {
        {
            let h1 = (if cm.is_none() { None } else { stbl.get(concat("__go_fn_ptys_", cm, "/", low)) });
            if (!h1.is_none()) {
                h1
            } else {
                stbl.get(concat("__go_fn_ptys_", low))
            }
        }
    };
    let vals = if ptys.is_none() {
        xar_go_render_expr_list(args, env, stbl, None)
    } else {
        xar_go_render_call_args(args, ptys, env, stbl, None)
    };
    xar_fmt_delim(concat(fn_, "("), ")", vals, "\t", true, 96)
}

/// Dispatch symbol-headed call expressions to Go special forms, runtime helpers, ADT constructors, or ordinary function calls.
pub fn xar_go_render_builtin_expr(expr: Val, env: Val, stbl: Val) -> Val {
    let hd = head(expr);
    let args = tail(expr);
    let hn = hd.to_string();
    let n = xar_proper_list_len(args);
    xar_cge_m_cond(hn, n, xar_go_m_call(args, env, stbl), (hn == "__xar_t15_call")(xar_t15_go_render_call(args, env, stbl)), (hn == "__xar_t15_generic")(xar_t15_go_render_generic(args, env, stbl)), (hn == "__xar_t18b_dyn_pack")(xar_t18b_go_dyn_pack(args, env, stbl)), (hn == "__xar_t18b_dyn_call")(xar_t18b_go_dyn_call(args, env, stbl)), (hn == "__xar_t21_vecop")(xar_t21_render_go(args, env, stbl)), ((!al_truthy(&(xar_go_special_head_p(hn)))) && (!xar_env_rmap(env).get(hn).is_none()))(xar_go_render_user_call(hn, args, env, stbl)), xar_fpx_builtin_p(hn)(xar_go_m_call(concat(xar_fpx_helper(hn, n, "go"), "("), ")", args, env, stbl)), (hn == "quote")((if pairp(args) { xar_go_render_quote(head(args)) } else { "nil" })), (hn == "quasiquote")(
        if pairp(args) {
            concat("alQuasiquote(", xar_go_render_qq(head(args), env, stbl, 1), ")")
        } else {
            "nil"
        }
    ), "alUnquote"(1, "unquote"), "alUnquoteSplice"(1, "unquote-splicing"), (hn == "->>")(xar_go_render_expr(xar_desugar_thread(args, env), env, stbl)), (hn == "__xa_vec_lit")(
        {
            let (cnt, inner) = xar_peel_singleton_vec(expr, 0);
            if (cnt >= 2) {
                xar_repeat_wrap("[]any{", "}", cnt, xar_go_render_expr(inner, env, stbl))
            } else {
                xar_fmt_delim("[]any{", "}", xar_go_render_expr_list(args, env, stbl, None), "\t", true, 96)
            }
        }
    ), (xar_str_eq2(hn, "and", "or"))(xar_go_render_andor(hn, args, env, stbl)), "alEq"(2, "eq"), "alEqual"(2, "equal"), (if al_truthy(&(xar_str_eq2(hn, "/", "fx/"))) { (n >= 2) } else { None })(
        {
            let vals = xar_go_render_expr_list(args, env, stbl, None);
            let folded = xar_render_helper_fold("alDiv", tail(vals), head(vals));
            if (hn == "fx/") {
                concat("alWrap(", folded, ")")
            } else {
                folded
            }
        }
    ), (if al_truthy(&(xar_str_eq2(hn, "mod", "fxmod"))) { (n >= 2) } else { None })(
        {
            let vals = xar_go_render_expr_list(args, env, stbl, None);
            xar_render_helper_fold("alMod", tail(vals), head(vals))
        }
    ), xar_go_infix_op(hn)(xar_go_render_infix(hn, args, env, stbl)), ((hn == "not") && (n == 1))(xar_go_render_cond(expr, env, stbl)), ("("(" == nil)"))(1, "null"), ((hn == "if") && (n >= 2))(
        {
            let c = xar_go_render_cond(head(args), env, stbl);
            let th = xar_go_render_expr(head(tail(args)), env, stbl);
            let el = (if (n >= 3) { xar_go_render_expr(head(tail(tail(args))), env, stbl) } else { "nil" });
            if (al_truthy(&(xar_str_contains_p(c, "\n"))) ||
                al_truthy(&(xar_str_contains_p(th, "\n"))) ||
                al_truthy(&(xar_str_contains_p(el, "\n")))) {
                xar_go_render_iife(expr, env, stbl)
            } else {
                concat("func() any { if ", c, " { return ", th, " }; return ", el, " }()")
            }
        }
    ), "alAt"(2, "at", "char-code-at", "byte"), "alVecRef"(2, "vec-ref", "i64-vec-ref", "f64-vec-ref", "f32-vec-ref", "i32-vec-ref", "u8-vec-ref"), "alVecFromList"(
        1,
        "i64-vec-from-list",
        "f64-vec-from-list",
        "f32-vec-from-list",
        "i32-vec-from-list",
        "u8-vec-from-list"
    ), "alVecSum"(1, "i64-vec-sum", "f64-vec-sum", "f32-vec-sum", "i32-vec-sum", "u8-vec-sum"), (if al_truthy(&(xar_str_eq2(hn, "map-get", "get"))) { (n == 2) } else { None })(xar_t15_go_render_map_read(hn, args, env, stbl)), (if al_truthy(&(xar_str_eq2(hn, "map-get-or", "get-or"))) { (n == 3) } else { None })(xar_t15_go_render_map_read(hn, args, env, stbl)), "alVecGetOr"(3, "vec-get-or", "pvec-get-or"), "alListHeadOr"(2, "list-head-or"), "alHas"(2, "map-has", "has"), "alMapFold"(3, "map-fold"), "alPut"(3, "map-put", "put"), "alDel"(2, "map-del", "del"), "alSub"(3, "slice", "substring", "sub"), "alLen"(
        1,
        "string-length",
        "vec-len",
        "map-len",
        "length",
        "slice-len",
        "i64-vec-len",
        "f64-vec-len",
        "f32-vec-len",
        "i32-vec-len",
        "u8-vec-len",
        "len"
    ), (xar_str_eq2(hn, "string-append", "cat"))(
        {
            let vals = xar_go_render_expr_list(args, env, stbl, None);
            if vals.is_none() {
                "\"\""
            } else if tail(vals).is_none() {
                head(vals)
            } else {
                concat("alCat(", string_join(vals, ", "), ")")
            }
        }
    ), "alStr"(1, "str", "number-to-string", "symbol-to-string", "f64->str"), "alSym"(1, "string-to-symbol", "sym"), "alInt"(1, "int", "string-to-number", "f64->int"), ((hn == "cons") && (n == 2))(
        {
            let (cnt, hs, tail_2) = xar_peel_cons_chain(expr, env, None, 0);
            if (cnt >= 16) {
                xar_wrap_cons_chain(
                    "alCons(",
                    ", ",
                    ")",
                    xar_go_render_expr_list(hs, env, stbl, None),
                    xar_go_render_expr(tail_2, env, stbl)
                )
            } else {
                xar_go_m_call("alCons(", ")", args, env, stbl)
            }
        }
    ), ((hn == "car") && (n == 1))(
        {
            let pacc = xar_t15_go_pair_field_access(hn, head(args), env, stbl);
            if (!pacc.is_none()) {
                pacc
            } else {
                concat("alHead(", xar_go_render_expr(head(args), env, stbl), ")")
            }
        }
    ), ((hn == "cdr") && (n == 1))(
        {
            let pacc = xar_t15_go_pair_field_access(hn, head(args), env, stbl);
            if (!pacc.is_none()) {
                pacc
            } else {
                concat("alTail(", xar_go_render_expr(head(args), env, stbl), ")")
            }
        }
    ), "alHead(alTail("("))")(1, "cadr"), "alTail(alTail("("))")(1, "cddr"), ((hn == "list") && (n == 0))("nil"), (xar_str_eq2(hn, "list", "vec"))(
        {
            let de = xar_t18b_go_dyn_list_elem(args, env, stbl);
            xar_fmt_delim(
                concat("[]", (if de.is_none() { "any" } else { de }), "{"),
                "}",
                xar_go_render_expr_list(args, env, stbl, None),
                "\t",
                true,
                96
            )
        }
    ), ((hn == "make-map") && (n == 0))("map[any]any{}"), (hn == "map")(xar_go_render_map_expr(args, env, stbl)), ((hn == "funcall") && (n >= 1))(
        {
            let f = xar_go_wrap_recv(xar_go_render_expr(head(args), env, stbl));
            let rest_vals = xar_go_render_expr_list(tail(args), env, stbl, None);
            concat(f, "(", string_join(rest_vals, ", "), ")")
        }
    ), "alApply"(2, "apply"), ((hn == "future") && (n >= 1))(
        {
            let bstr = xar_go_render_stmts(args, "ret", 1, env, stbl, None, None);
            concat("alFuture(func() any {\n", bstr, "})")
        }
    ), "alForce"(1, "force"), (hn == "values")(
        {
            let vals = xar_go_render_expr_list(args, env, stbl, None);
            if vals.is_none() {
                "nil"
            } else if tail(vals).is_none() {
                head(vals)
            } else {
                concat("alValues(", string_join(vals, ", "), ")")
            }
        }
    ), (hn == "lambda")(
        if pairp(args) {
            xar_go_render_lambda_expr(head(args), tail(args), env, stbl)
        } else {
            xar_go_render_lambda_expr(None, None, env, stbl)
        }
    ), (hn == "catch-return")(
        {
            let bstr = xar_go_render_stmts(
                (if args.is_none() { vec![None] } else { args }),
                "ret",
                1,
                env,
                stbl,
                None,
                None
            );
            concat("alCatchReturn(func() any {\n", bstr, "})")
        }
    ), (hn == "return-val")(concat("alReturnVal(", (if args.is_none() { "nil" } else { xar_go_render_expr(head(args), env, stbl) }), ")")), (hn == "error")(
        {
            let vals = xar_go_render_expr_list(args, env, stbl, None);
            concat("func() any { panic(", al_list_head_or(vals, "\"error\""), ") }()")
        }
    ), (
        (hn == "let") ||
        (
            (hn == "par-let") ||
            (
                (hn == "let*") ||
                (
                    (hn == "mv-let") ||
                    (
                        (hn == "bind") ||
                        (
                            (hn == "progn") ||
                            (
                                (hn == "with-arena") ||
                                (
                                    (hn == "cond") ||
                                    (
                                        (hn == "case") ||
                                        ((hn == "match") || ((hn == "recv-match") || ((hn == "setq") || (hn == "while"))))
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )
    )(
        (if ((hn == "setq") && (!((xar_proper_list_len(args) == 2) && symbolp(head(args))))) { "nil" } else { (if (al_truthy(&(xar_str_eq2(hn, "mv-let", "bind"))) && (!(pairp(args) && pairp(tail(args))))) { "nil" } else { (if (((hn == "let") ||
                (hn == "par-let") ||
                (hn == "let*") ||
                (hn == "case") ||
                (hn == "match") ||
                (hn == "recv-match") ||
                (hn == "while")) &&
            (!pairp(args))) { "nil" } else { xar_go_render_iife(expr, env, stbl) }) }) })
    ), (xar_adt_ctor_head_p(hn, env, stbl))(xar_go_render_adt_lit(hn, args, env, stbl)), (xar_t21a_call_p(hn, env, stbl))(xar_t21a_go_call(hn, args, env, stbl)), t(xar_go_render_user_call(hn, args, env, stbl)))
}

/// Render any Alien expression in value position to a Go expression string, handling atoms, zero-field ADTs, vectors, and calls.
pub fn xar_go_render_expr(expr: Val, env: Val, stbl: Val) -> Val {
    if al_truthy(&(xar_t18_marker_p(expr))) {
        xar_t18_expr(expr, env, stbl, "go")
    } else if expr.is_none() {
        "nil"
    } else if (al_eq(expr, true) && xar_env_rmap(env).get("t").is_none()) {
        "true"
    } else if numberp(expr) {
        xar_go_int_lit(expr)
    } else if f64p(expr) {
        xar_go_f64_lit(expr)
    } else if stringp(expr) {
        xar_go_escape_str(expr)
    } else if symbolp(expr) {
        if (xar_env_rmap(env).get(expr.to_string()).is_none() &&
            al_truthy(&(xar_adt_zero_field_in_p(expr, env, stbl)))) {
            concat(xar_go_adt_vname(expr.to_string(), env, stbl, xar_env_kw(env)), "{}")
        } else {
            xar_go_env_lookup(expr.to_string(), env, stbl)
        }
    } else if vecp(expr) {
        let (cnt, inner) = xar_peel_singleton_vec(expr, 0);
        if (cnt >= 2) {
            xar_repeat_wrap("[]any{", "}", cnt, xar_go_render_expr(inner, env, stbl))
        } else {
            xar_fmt_delim(
                "[]any{",
                "}",
                xar_go_render_expr_list(xar_vec_to_list(expr), env, stbl, None),
                "\t",
                true,
                96
            )
        }
    } else if pairp(expr) {
        let hd = head(expr);
        if symbolp(hd) {
            xar_go_render_builtin_expr(expr, env, stbl)
        } else {
            let fn_ = xar_go_wrap_recv(xar_go_render_expr(hd, env, stbl));
            let vals = xar_go_render_expr_list(tail(expr), env, stbl, None);
            xar_fmt_delim(concat(fn_, "("), ")", vals, "\t", true, 96)
        }
    } else {
        "nil"
    }
}

/// Compile a fixed-length `(list ...)` match pattern into nested Go `alIsPair`/`alHead`/`alTail` checks ending in `== nil`.
pub fn xar_go_pat_list(pats: Val, scrut: Val, env: Val, stbl: Val) -> Val {
    if (!pairp(pats)) {
        concat("(", scrut, " == nil)")
    } else {
        let c0 = xar_go_pat_cond(head(pats), concat("alHead(", scrut, ")"), env, stbl);
        let c1 = xar_go_pat_list(tail(pats), concat("alTail(", scrut, ")"), env, stbl);
        let parts = if (c0 == "true") {
            vec![concat("alIsPair(", scrut, ")"), c1]
        } else {
            vec![concat("alIsPair(", scrut, ")"), c0, c1]
        };
        xar_fmt_bin_chain(parts, "&&", "\t", 96)
    }
}

/// Compile a `(vec ...)` match pattern into a Go `alIsVec` + length check conjoined with indexed element predicates.
pub fn xar_go_pat_vec(pats: Val, idx: Val, n: Val, scrut: Val, env: Val, stbl: Val, acc: Val) -> Val {
    if (!pairp(pats)) {
        let hdr = concat("alIsVec(", scrut, ") && (alLen(", scrut, ") == ", n.to_string(), ")");
        concat("(", string_join(cons(hdr, reverse(acc)), " && "), ")")
    } else {
        xar_go_pat_vec(tail(pats), al_wrap((idx + 1)), n, scrut, env, stbl, cons(
            xar_go_pat_cond(head(pats), concat("alAt(", scrut, ", ", idx.to_string(), ")"), env, stbl),
            acc
        ))
    }
}

/// Compile struct or ADT pattern sub-patterns into Go field predicates, using direct field selection
/// when the scrutinee already has the concrete struct type and type assertions otherwise.
pub fn xar_go_pat_struct_fields(sname: Val, direct: Val, wrap_any: Val, fields: Val, args: Val, scrut: Val, env: Val, stbl: Val, acc: Val) -> Val {
    if ((!pairp(fields)) || (!pairp(args))) {
        reverse(acc)
    } else {
        let f = xar_go_field_name(head(fields).to_string(), xar_go_stbl_kw(stbl));
        let facc = (if al_truthy(&(direct)) { concat(scrut, ".", f) } else { (if al_truthy(&(wrap_any)) { concat("any(", scrut, ").(", sname, ").", f) } else { concat(scrut, ".(", sname, ").", f) }) });
        let sub = xar_go_pat_cond(head(args), facc, env, stbl);
        xar_go_pat_struct_fields(sname, direct, wrap_any, tail(fields), tail(args), scrut, env, stbl, (if (sub == "true") { acc } else { cons(sub, acc) }))
    }
}

/// Compile a struct or ADT variant pattern into a zero-import Go type-assertion check (or direct match
/// when the scrutinee already holds a 1-variant concrete struct) conjoined with field predicates.
pub fn xar_go_pat_struct(hn: Val, fields: Val, args: Val, scrut: Val, env: Val, stbl: Val) -> Val {
    let kw = xar_go_stbl_kw(stbl);
    let sname = xar_go_pat_struct_name(hn, scrut, env, stbl, kw);
    let is_single = xar_go_single_adt_p(hn, env, stbl);
    let direct = (if al_truthy(&(is_single)) { xar_go_scrut_is_struct_p(scrut, sname, stbl) } else { None });
    let hdr = (if al_truthy(&(direct)) { "true" } else { (if al_truthy(&(is_single)) { concat("func() bool { _, ok := any(", scrut, ").(", sname, "); return ok }()") } else { concat("func() bool { _, ok := ", scrut, ".(", sname, "); return ok }()") }) });
    let subs = xar_go_pat_struct_fields(sname, direct, is_single, fields, args, scrut, env, stbl, None);
    if subs.is_none() {
        hdr
    } else if al_truthy(&(direct)) {
        if tail(subs).is_none() {
            head(subs)
        } else {
            concat("(", string_join(subs, " && "), ")")
        }
    } else {
        concat("(", string_join(cons(hdr, subs), " && "), ")")
    }
}

/// Compile a quoted literal pattern into a Go `==` test for scalars/symbols or `alEqual` for compound values.
pub fn xar_go_pat_quote_eq(q: Val, scrut: Val) -> Val {
    if q.is_none() {
        concat("(", scrut, " == nil)")
    } else if al_eq(q, true) {
        concat("(", scrut, " == true)")
    } else if (numberp(q) || al_truthy(&(xar_finite_f64_p(q))) || stringp(q) || symbolp(q)) {
        concat("(", scrut, " == ", xar_go_render_quote(q), ")")
    } else {
        concat("alEqual(", scrut, ", ", xar_go_render_quote(q), ")")
    }
}

/// Compile a single Alien `match` pattern into a Go boolean predicate expression over the scrutinee.
pub fn xar_go_pat_cond(pat: Val, scrut: Val, env: Val, stbl: Val) -> Val {
    if pat.is_none() {
        concat("(", scrut, " == nil)")
    } else if al_eq(pat, true) {
        concat("(", scrut, " == true)")
    } else if numberp(pat) {
        concat("(", scrut, " == ", xar_go_int_lit(pat), ")")
    } else if f64p(pat) {
        if al_truthy(&(xar_finite_f64_p(pat))) {
            concat("(", scrut, " == ", xar_go_f64_lit(pat), ")")
        } else {
            concat("alEqual(", scrut, ", ", xar_go_f64_lit(pat), ")")
        }
    } else if stringp(pat) {
        concat("(", scrut, " == ", xar_go_escape_str(pat), ")")
    } else if symbolp(pat) {
        let nm = pat.to_string();
        if (nm == "nil") {
            concat("(", scrut, " == nil)")
        } else if (nm == "t") {
            concat("(", scrut, " == true)")
        } else if al_truthy(&(xar_adt_zero_field_in_p(pat, env, stbl))) {
            xar_go_pat_struct(nm, None, None, scrut, env, stbl)
        } else {
            "true"
        }
    } else if (!pairp(pat)) {
        "true"
    } else if (symbolp(head(pat)) && al_eq(head(pat), sym("quote"))) {
        xar_go_pat_quote_eq(head(tail(pat)), scrut)
    } else if (symbolp(head(pat)) && al_eq(head(pat), sym("__xa_vec_lit"))) {
        concat("alEqual(", scrut, ", ", xar_go_render_quote(pat), ")")
    } else if symbolp(head(pat)) {
        let hn = head(pat).to_string();
        let args = tail(pat);
        if (hn == "or") {
            xar_go_pat_or(args, scrut, env, stbl, None)
        } else if (hn == "cons") {
            if (xar_proper_list_len(args) == 2) {
                concat("(alIsPair(", scrut, ") && ", xar_go_pat_cond(head(args), concat("alHead(", scrut, ")"), env, stbl), " && ", xar_go_pat_cond(head(tail(args)), concat("alTail(", scrut, ")"), env, stbl), ")")
            } else {
                "false"
            }
        } else if (hn == "list") {
            xar_go_pat_list(args, scrut, env, stbl)
        } else if (hn == "vec") {
            xar_go_pat_vec(args, 0, xar_proper_list_len(args), scrut, env, stbl, None)
        } else if al_truthy(&(xar_stbl_has_in_p(hn, env, stbl))) {
            xar_go_pat_struct(hn, xar_stbl_get_fields_in(hn, env, stbl), args, scrut, env, stbl)
        } else {
            "false"
        }
    } else {
        "false"
    }
}

/// Collect pattern variable bindings from a `(vec ...)` pattern using indexed `alAt(scrut, i)` accessors.
pub fn xar_go_pat_collect_vec_binds(pats: Val, idx: Val, access: Val, env: Val, stbl: Val, acc: Val) -> Val {
    if (!pairp(pats)) {
        acc
    } else {
        xar_go_pat_collect_vec_binds(tail(pats), al_wrap((idx + 1)), access, env, stbl, xar_go_pat_collect_binds(head(pats), concat("alAt(", access, ", ", idx.to_string(), ")"), env, stbl, acc))
    }
}

/// Collect pattern variable bindings from struct or ADT pattern fields via Go field selectors.
pub fn xar_go_pat_collect_struct_binds(sname: Val, direct: Val, wrap_any: Val, fields: Val, args: Val, access: Val, env: Val, stbl: Val, acc: Val) -> Val {
    if ((!pairp(fields)) || (!pairp(args))) {
        acc
    } else {
        let f = xar_go_field_name(head(fields).to_string(), xar_go_stbl_kw(stbl));
        let facc = (if al_truthy(&(direct)) { concat(access, ".", f) } else { (if al_truthy(&(wrap_any)) { concat("any(", access, ").(", sname, ").", f) } else { concat(access, ".(", sname, ").", f) }) });
        xar_go_pat_collect_struct_binds(sname, direct, wrap_any, tail(fields), tail(args), access, env, stbl, xar_go_pat_collect_binds(head(args), facc, env, stbl, acc))
    }
}

/// Walk a `match` pattern and accumulate `(var . access-expr)` pairs for every non-wildcard pattern variable.
pub fn xar_go_pat_collect_binds(pat: Val, access: Val, env: Val, stbl: Val, acc: Val) -> Val {
    if (pat.is_none() || al_eq(pat, true) || numberp(pat) || f64p(pat) || stringp(pat)) {
        acc
    } else if symbolp(pat) {
        let nm = pat.to_string();
        if ((nm == "_") ||
            (nm == "nil") ||
            (nm == "t") ||
            al_truthy(&(xar_adt_zero_field_in_p(pat, env, stbl)))) {
            acc
        } else {
            cons(cons(pat, access), acc)
        }
    } else if (!pairp(pat)) {
        acc
    } else if (symbolp(head(pat)) &&
        (al_eq(head(pat), sym("quote")) ||
            al_eq(head(pat), sym("__xa_vec_lit")) ||
            al_eq(head(pat), sym("or")))) {
        acc
    } else if symbolp(head(pat)) {
        let hn = head(pat).to_string();
        let args = tail(pat);
        if ((hn == "cons") && (xar_proper_list_len(args) == 2)) {
            xar_go_pat_collect_binds(head(tail(args)), concat("alTail(", access, ")"), env, stbl, xar_go_pat_collect_binds(head(args), concat("alHead(", access, ")"), env, stbl, acc))
        } else if (hn == "list") {
            xar_go_pat_collect_list_binds(args, access, env, stbl, acc)
        } else if (hn == "vec") {
            xar_go_pat_collect_vec_binds(args, 0, access, env, stbl, acc)
        } else if al_truthy(&(xar_stbl_has_in_p(hn, env, stbl))) {
            let sname = xar_go_pat_struct_name(hn, access, env, stbl, xar_go_stbl_kw(stbl));
            let is_single = xar_go_single_adt_p(hn, env, stbl);
            let direct = (if al_truthy(&(is_single)) { xar_go_scrut_is_struct_p(access, sname, stbl) } else { None });
            xar_go_pat_collect_struct_binds(sname, direct, is_single, xar_stbl_get_fields_in(hn, env, stbl), args, access, env, stbl, acc)
        } else {
            acc
        }
    } else {
        acc
    }
}

/// Collect struct sub-field predicates directly from a bound typed variable SV instead of repeating type assertions.
pub fn xar_go_pat_struct_fields_direct(fields: Val, args: Val, sv: Val, env: Val, stbl: Val, acc: Val) -> Val {
    if ((!pairp(fields)) || (!pairp(args))) {
        reverse(acc)
    } else {
        let f = xar_go_field_name(head(fields).to_string(), xar_go_stbl_kw(stbl));
        let sub = xar_go_pat_cond(head(args), concat(sv, ".", f), env, stbl);
        xar_go_pat_struct_fields_direct(tail(fields), tail(args), sv, env, stbl, (if (sub == "true") { acc } else { cons(sub, acc) }))
    }
}

/// Collect pattern variable bindings directly from a bound typed variable SV instead of repeating type assertions.
pub fn xar_go_pat_collect_struct_binds_direct(fields: Val, args: Val, sv: Val, env: Val, stbl: Val, acc: Val) -> Val {
    if ((!pairp(fields)) || (!pairp(args))) {
        acc
    } else {
        let f = xar_go_field_name(head(fields).to_string(), xar_go_stbl_kw(stbl));
        let facc = concat(sv, ".", f);
        xar_go_pat_collect_struct_binds_direct(tail(fields), tail(args), sv, env, stbl, xar_go_pat_collect_binds(head(args), facc, env, stbl, acc))
    }
}

/// Detect whether PAT is a direct struct or ADT variant pattern, returning
/// `(values t sname fields pargs is-single direct)` with generic/multi-variant resolution.
pub fn xar_go_match_struct_pat_info(pat: Val, scrut: Val, env: Val, stbl: Val) -> Val {
    let kw = xar_go_stbl_kw(stbl);
    if (symbolp(pat) && al_truthy(&(xar_adt_zero_field_in_p(pat, env, stbl)))) {
        let hn = pat.to_string();
        let sname = xar_go_pat_struct_name(hn, scrut, env, stbl, kw);
        let is_single = xar_go_single_adt_p(hn, env, stbl);
        let direct = (if al_truthy(&(is_single)) { xar_go_scrut_is_struct_p(scrut, sname, stbl) } else { None });
        (true, sname, None, None, is_single, direct)
    } else if (pairp(pat) &&
        symbolp(head(pat)) &&
        al_truthy(&(xar_stbl_has_in_p(head(pat).to_string(), env, stbl)))) {
        let hn = head(pat).to_string();
        let sname = xar_go_pat_struct_name(hn, scrut, env, stbl, kw);
        let is_single = xar_go_single_adt_p(hn, env, stbl);
        let direct = (if al_truthy(&(is_single)) { xar_go_scrut_is_struct_p(scrut, sname, stbl) } else { None });
        (true, sname, xar_stbl_get_fields_in(hn, env, stbl), tail(pat), is_single, direct)
    } else {
        (None, None, None, None, None, None)
    }
}

/// Emit Go `:=` (or `_ =`) binding statements for collected pattern variables (with `_ = nm` so unused
/// pattern binders never fail `go vet`) and return the extended lexical scope.
pub fn xar_go_emit_pat_binds(bnds: Val, lvl: Val, env: Val, acc: Val) -> Val {
    if bnds.is_none() {
        (env, bytes_concat(reverse(acc)))
    } else {
        let sym_2 = head(head(bnds));
        let aexpr = tail(head(bnds));
        let pad = xar_go_indent(lvl);
        let a2 = xar_indent_cont(aexpr, pad);
        let (nm, env2) = xar_go_env_alloc_wild(sym_2, env);
        let line = if (nm == "_") {
            concat(pad, "_ = ", a2, "\n")
        } else {
            concat(pad, nm, " := ", a2, "\n", pad, "_ = ", nm, "\n")
        };
        xar_go_emit_pat_binds(tail(bnds), lvl, env2, cons(line, acc))
    }
}

/// Build typed local `:=` binding statements (with `_ = nm` guards against unused-var errors) for
/// a zero-arg Go `:when` guard IIFE so bound pattern fields keep their static Go types.
pub fn xar_go_guard_bind_stmts(bnds: Val, env2: Val, acc: Val) -> Val {
    if bnds.is_none() {
        string_join(reverse(acc), "; ")
    } else {
        let b = head(bnds);
        let nm = xar_go_env_lookup(head(b).to_string(), env2, None);
        let ax = tail(b);
        let stmt = (if (nm == "_") { concat("_ = ", ax) } else { concat(nm, " := ", ax, "; _ = ", nm) });
        xar_go_guard_bind_stmts(tail(bnds), env2, cons(stmt, acc))
    }
}

/// Render a `:when` match guard in Go, wrapping it in a zero-arg `func() bool { ... }()` IIFE when
/// pattern variables are in scope so Go preserves concrete inferred field types.
pub fn xar_go_render_guard_with_binds(guard: Val, bnds: Val, env2: Val, stbl: Val) -> Val {
    let gstr = xar_go_render_cond(guard, env2, stbl);
    if bnds.is_none() {
        gstr
    } else {
        concat("func() bool { ", xar_go_guard_bind_stmts(bnds, env2, None), "; return ", gstr, " }()")
    }
}

/// Emit a fallback return statement for empty/non-exhaustive Go value paths (`return nil` for `any`,
/// `panic("non-exhaustive")` for concrete typed functions where `nil` is not assignable).
pub fn xar_go_emit_nil_fallback(mode: Val, lvl: Val, multi_ret: Val) -> Val {
    if (mode == "void") {
        ""
    } else if (mode == "ret-typed") {
        concat(xar_go_indent(lvl), "panic(\"non-exhaustive\")\n")
    } else {
        xar_go_emit_ret_str("nil", mode, lvl, multi_ret)
    }
}

/// Render a Go match-arm body at depth `blvl` after the `pre` bindings, nesting it under `if <guard>`
/// when the clause carries a `:when` guard.
// local
fn xar_go_guarded_body(pre: Val, has_g: Val, guard: Val, body: Val, mode: Val, blvl: Val, env: Val, stbl: Val, multi_ret: Val) -> Val {
    if al_truthy(&(has_g)) {
        let padk = xar_go_indent(blvl);
        let gstr = xar_indent_cont(xar_go_render_cond(guard, env, stbl), padk);
        let bstr = xar_go_render_stmts(body, mode, al_wrap((blvl + 1)), env, stbl, multi_ret, None);
        concat(pre, padk, "if ", gstr, " {\n", bstr, padk, "}\n")
    } else {
        concat(pre, xar_go_render_stmts(body, mode, blvl, env, stbl, multi_ret, None))
    }
}

/// Emit Go `if`/`else if` arms for expanded alternatives of a guarded `(or ...)` pattern in return
/// mode, negating prior alternative predicates before falling through to remaining clauses.
pub fn xar_go_render_ret_match_or_guarded(scrut: Val, alts: Val, guard: Val, body: Val, rem: Val, mode: Val, lvl: Val, env: Val, stbl: Val, first: Val, is_adt: Val, multi_ret: Val, prev_conds: Val, acc: Val) -> Val {
    if alts.is_none() {
        let acc2 = (if al_truthy(&(first)) { acc } else { cons(concat(xar_go_indent(lvl), "}\n"), acc) });
        xar_go_render_ret_match_clauses(scrut, rem, mode, lvl, env, stbl, is_adt, multi_ret, acc2)
    } else {
        let pat = head(alts);
        let is_wild = if al_eq(pat, sym("_")) {
            true
        } else {
            (if al_truthy(&(is_adt)) { al_eq(pat, true) } else { None })
        };
        let cond_base = (if al_truthy(&(is_wild)) { "true" } else { xar_go_pat_cond(pat, scrut, env, stbl) });
        let base_true = (cond_base == "true");
        let pad = xar_go_indent(lvl);
        let bnds = if al_truthy(&(is_wild)) {
            None
        } else {
            reverse(xar_go_pat_collect_binds(pat, scrut, env, stbl, None))
        };
        let (env2, bnd_s) = xar_go_emit_pat_binds(bnds, al_wrap((lvl + 1)), env, None);
        let gstr = xar_go_render_guard_with_binds(guard, bnds, env2, stbl);
        let c1 = (if al_truthy(&(base_true)) { gstr } else { concat(cond_base, " && ", gstr) });
        let cond_s = xar_indent_cont(xar_prepend_prev_negs(prev_conds, c1, "go"), pad);
        let bstr = xar_go_render_stmts(body, mode, al_wrap((lvl + 1)), env2, stbl, multi_ret, None);
        let hdr = concat(pad, (if al_truthy(&(first)) { "if " } else { "} else if " }), cond_s, " {\n");
        xar_go_render_ret_match_or_guarded(scrut, tail(alts), guard, body, rem, mode, lvl, env, stbl, None, is_adt, multi_ret, cons(cond_base, prev_conds), cons(bstr, cons(bnd_s, cons(hdr, acc))))
    }
}

/// Emit sequential return-mode Go `if` blocks for Alien `match` clauses using native `if v, ok := scrut.(T); ok`
/// checks, concrete 1-variant direct struct access, and `(or ...)` binding expansion.
pub fn xar_go_render_ret_match_clauses(scrut: Val, clauses: Val, mode: Val, lvl: Val, env: Val, stbl: Val, is_adt: Val, multi_ret: Val, acc: Val) -> Val {
    if (!pairp(clauses)) {
        bytes_concat(reverse(cons(xar_go_emit_nil_fallback(mode, lvl, multi_ret), acc)))
    } else {
        let cl = head(clauses);
        let rem = tail(clauses);
        if (!pairp(cl)) {
            xar_go_render_ret_match_clauses(scrut, rem, mode, lvl, env, stbl, is_adt, multi_ret, acc)
        } else {
            let (pat, has_g, guard, raw_body) = xar_split_match_clause(cl);
            let body = (if raw_body.is_none() { vec![None] } else { raw_body });
            if al_truthy(&(xar_pat_has_or_binds_in_p(pat, env, stbl))) {
                let alts = xar_pat_expand_ors_in(pat, env, stbl);
                if al_truthy(&(has_g)) {
                    xar_go_render_ret_match_or_guarded(scrut, alts, guard, body, rem, mode, lvl, env, stbl, true, is_adt, multi_ret, None, acc)
                } else {
                    xar_go_render_ret_match_clauses(scrut, xar_or_plain_clauses(alts, body, rem), mode, lvl, env, stbl, is_adt, multi_ret, acc)
                }
            } else {
                let is_wild = if al_eq(pat, sym("_")) {
                    true
                } else {
                    (if al_truthy(&(is_adt)) { al_eq(pat, true) } else { None })
                };
                let pad = xar_go_indent(lvl);
                let pad1 = xar_go_indent(al_wrap((lvl + 1)));
                let (is_sp, sname, fields, pargs, is_single, direct) = if al_truthy(&(is_wild)) {
    (None, None, None, None, None, None)
} else {
    xar_go_match_struct_pat_info(pat, scrut, env, stbl)
};
                if al_truthy(&(is_sp)) {
                    if al_truthy(&(direct)) {
                        let sub_conds = xar_go_pat_struct_fields_direct(fields, pargs, scrut, env, stbl, None);
                        let bnds = reverse(xar_go_pat_collect_struct_binds_direct(fields, pargs, scrut, env, stbl, None));
                        if (sub_conds.is_none() && (!al_truthy(&(has_g)))) {
                            let (env2, bs0) = xar_go_emit_pat_binds(bnds, lvl, env, None);
                            let b0 = xar_go_render_stmts(body, mode, lvl, env2, stbl, multi_ret, None);
                            bytes_concat(reverse(cons(b0, cons(bs0, acc))))
                        } else if sub_conds.is_none() {
                            let (env2, bnd_s) = xar_go_emit_pat_binds(bnds, al_wrap((lvl + 1)), env, None);
                            let gstr = xar_indent_cont(xar_go_render_cond(guard, env2, stbl), pad1);
                            let bstr = xar_go_render_stmts(body, mode, al_wrap((lvl + 2)), env2, stbl, multi_ret, None);
                            let blk = concat(pad, "{\n", bnd_s, pad1, "if ", gstr, " {\n", bstr, pad1, "}\n", pad, "}\n");
                            xar_go_render_ret_match_clauses(scrut, rem, mode, lvl, env, stbl, is_adt, multi_ret, cons(blk, acc))
                        } else {
                            let sub_c = if tail(sub_conds).is_none() {
                                head(sub_conds)
                            } else {
                                xar_fmt_bin_chain(sub_conds, "&&", "\t", 92)
                            };
                            let (env2, bnd_s) = xar_go_emit_pat_binds(bnds, al_wrap((lvl + 1)), env, None);
                            let inner = xar_go_guarded_body(bnd_s, has_g, guard, body, mode, al_wrap((lvl + 1)), env2, stbl, multi_ret);
                            let blk = concat(pad, "if ", xar_indent_cont(sub_c, pad), " {\n", inner, pad, "}\n");
                            xar_go_render_ret_match_clauses(scrut, rem, mode, lvl, env, stbl, is_adt, multi_ret, cons(blk, acc))
                        }
                    } else {
                        let assert_expr = if al_truthy(&(is_single)) {
                            concat("any(", scrut, ").(", sname, ")")
                        } else {
                            concat(scrut, ".(", sname, ")")
                        };
                        let (sv, env_s) = xar_go_env_alloc(sym("__xar_v"), env);
                        let sub_conds = xar_go_pat_struct_fields_direct(fields, pargs, sv, env, stbl, None);
                        let bnds = reverse(xar_go_pat_collect_struct_binds_direct(fields, pargs, sv, env, stbl, None));
                        if (sub_conds.is_none() && bnds.is_none()) {
                            let inner = xar_go_guarded_body("", has_g, guard, body, mode, al_wrap((lvl + 1)), env, stbl, multi_ret);
                            let blk = concat(pad, "if _, ok := ", assert_expr, "; ok {\n", inner, pad, "}\n");
                            xar_go_render_ret_match_clauses(scrut, rem, mode, lvl, env, stbl, is_adt, multi_ret, cons(blk, acc))
                        } else if sub_conds.is_none() {
                            let (env2, bnd_s) = xar_go_emit_pat_binds(bnds, al_wrap((lvl + 1)), env_s, None);
                            let inner = xar_go_guarded_body(bnd_s, has_g, guard, body, mode, al_wrap((lvl + 1)), env2, stbl, multi_ret);
                            let blk = concat(pad, "if ", sv, ", ok := ", assert_expr, "; ok {\n", inner, pad, "}\n");
                            xar_go_render_ret_match_clauses(scrut, rem, mode, lvl, env, stbl, is_adt, multi_ret, cons(blk, acc))
                        } else {
                            let sub_c = if tail(sub_conds).is_none() {
                                head(sub_conds)
                            } else {
                                xar_fmt_bin_chain(sub_conds, "&&", "\t", 92)
                            };
                            let sv_used = (if (!bnds.is_none()) { true } else { xar_str_contains_p(sub_c, sv) });
                            let sv_lhs = (if al_truthy(&(sv_used)) { sv } else { "_" });
                            let pad2 = xar_go_indent(al_wrap((lvl + 2)));
                            let (env2, bnd_s) = xar_go_emit_pat_binds(bnds, al_wrap((lvl + 2)), env_s, None);
                            let inner2 = xar_go_guarded_body(bnd_s, has_g, guard, body, mode, al_wrap((lvl + 2)), env2, stbl, multi_ret);
                            let blk = concat(pad, "if ", sv_lhs, ", ok := ", assert_expr, "; ok {\n", pad1, "if ", xar_indent_cont(sub_c, pad1), " {\n", inner2, pad1, "}\n", pad, "}\n");
                            xar_go_render_ret_match_clauses(scrut, rem, mode, lvl, env, stbl, is_adt, multi_ret, cons(blk, acc))
                        }
                    }
                } else {
                    let cond_base = (if al_truthy(&(is_wild)) { "true" } else { xar_go_pat_cond(pat, scrut, env, stbl) });
                    let base_true = (cond_base == "true");
                    let is_else = (if (!al_truthy(&(has_g))) { base_true } else { None });
                    let bnds = if al_truthy(&(is_wild)) {
                        None
                    } else {
                        reverse(xar_go_pat_collect_binds(pat, scrut, env, stbl, None))
                    };
                    if al_truthy(&(is_else)) {
                        let (env2, bs0) = xar_go_emit_pat_binds(bnds, lvl, env, None);
                        let b0 = xar_go_render_stmts(body, mode, lvl, env2, stbl, multi_ret, None);
                        bytes_concat(reverse(cons(b0, cons(bs0, acc))))
                    } else if (al_truthy(&(base_true)) && al_truthy(&(has_g))) {
                        if bnds.is_none() {
                            let gstr = xar_indent_cont(xar_go_render_cond(guard, env, stbl), pad);
                            let bstr = xar_go_render_stmts(body, mode, al_wrap((lvl + 1)), env, stbl, multi_ret, None);
                            let blk = concat(pad, "if ", gstr, " {\n", bstr, pad, "}\n");
                            xar_go_render_ret_match_clauses(scrut, rem, mode, lvl, env, stbl, is_adt, multi_ret, cons(blk, acc))
                        } else {
                            let (env2, bnd_s) = xar_go_emit_pat_binds(bnds, al_wrap((lvl + 1)), env, None);
                            let gstr = xar_indent_cont(xar_go_render_cond(guard, env2, stbl), pad1);
                            let bstr = xar_go_render_stmts(body, mode, al_wrap((lvl + 2)), env2, stbl, multi_ret, None);
                            let blk = concat(pad, "{\n", bnd_s, pad1, "if ", gstr, " {\n", bstr, pad1, "}\n", pad, "}\n");
                            xar_go_render_ret_match_clauses(scrut, rem, mode, lvl, env, stbl, is_adt, multi_ret, cons(blk, acc))
                        }
                    } else {
                        let (env2, bnd_s) = xar_go_emit_pat_binds(bnds, al_wrap((lvl + 1)), env, None);
                        let inner = xar_go_guarded_body(bnd_s, has_g, guard, body, mode, al_wrap((lvl + 1)), env2, stbl, multi_ret);
                        let blk = concat(pad, "if ", xar_indent_cont(cond_base, pad), " {\n", inner, pad, "}\n");
                        xar_go_render_ret_match_clauses(scrut, rem, mode, lvl, env, stbl, is_adt, multi_ret, cons(blk, acc))
                    }
                }
            }
        }
    }
}

/// Emit Go `if`/`else if` arms for expanded alternatives of a guarded `(or ...)` pattern that binds
/// variables in void/if-chain mode, negating prior alternative predicates so the first match owns the guard.
pub fn xar_go_render_match_or_guarded(scrut: Val, alts: Val, guard: Val, body: Val, rem: Val, mode: Val, lvl: Val, env: Val, stbl: Val, first: Val, is_adt: Val, multi_ret: Val, prev_conds: Val, acc: Val) -> Val {
    if alts.is_none() {
        xar_go_render_match_clauses(scrut, rem, mode, lvl, env, stbl, first, is_adt, multi_ret, acc)
    } else {
        let pat = head(alts);
        let is_wild = if al_eq(pat, sym("_")) {
            true
        } else {
            (if al_truthy(&(is_adt)) { al_eq(pat, true) } else { None })
        };
        let cond_base = (if al_truthy(&(is_wild)) { "true" } else { xar_go_pat_cond(pat, scrut, env, stbl) });
        let base_true = (cond_base == "true");
        let pad = xar_go_indent(lvl);
        let bnds = if al_truthy(&(is_wild)) {
            None
        } else {
            reverse(xar_go_pat_collect_binds(pat, scrut, env, stbl, None))
        };
        let (env2, bnd_s) = xar_go_emit_pat_binds(bnds, al_wrap((lvl + 1)), env, None);
        let gstr = xar_go_render_guard_with_binds(guard, bnds, env2, stbl);
        let c1 = (if al_truthy(&(base_true)) { gstr } else { concat(cond_base, " && ", gstr) });
        let cond_s = xar_indent_cont(xar_prepend_prev_negs(prev_conds, c1, "go"), pad);
        let bstr = xar_go_render_stmts(body, mode, al_wrap((lvl + 1)), env2, stbl, multi_ret, None);
        let hdr = concat(pad, (if al_truthy(&(first)) { "if " } else { "} else if " }), cond_s, " {\n");
        xar_go_render_match_or_guarded(scrut, tail(alts), guard, body, rem, mode, lvl, env, stbl, None, is_adt, multi_ret, cons(cond_base, prev_conds), cons(bstr, cons(bnd_s, cons(hdr, acc))))
    }
}

/// Emit an `if` / `else if` / `else` chain (or sequential `if` blocks in return mode) for Alien `match`
/// clauses with pattern predicates, bindings, `(or ...)` binding expansion, and `:when` guards.
pub fn xar_go_render_match_clauses(scrut: Val, clauses: Val, mode: Val, lvl: Val, env: Val, stbl: Val, first: Val, is_adt: Val, multi_ret: Val, acc: Val) -> Val {
    if (al_truthy(&(first)) && acc.is_none() && (!(mode == "void"))) {
        xar_go_render_ret_match_clauses(scrut, clauses, mode, lvl, env, stbl, is_adt, multi_ret, None)
    } else if (!pairp(clauses)) {
        if (!(mode == "void")) {
            let pad = xar_go_indent(lvl);
            let ret_nil = if al_truthy(&(first)) {
                xar_go_emit_nil_fallback(mode, lvl, multi_ret)
            } else {
                concat(pad, "} else {\n", xar_go_emit_nil_fallback(mode, al_wrap((lvl + 1)), multi_ret), pad, "}\n")
            };
            bytes_concat(reverse(cons(ret_nil, acc)))
        } else {
            let cls = (if (!al_truthy(&(first))) { cons(concat(xar_go_indent(lvl), "}\n"), acc) } else { acc });
            bytes_concat(reverse(cls))
        }
    } else {
        let cl = head(clauses);
        let rem = tail(clauses);
        if (!pairp(cl)) {
            xar_go_render_match_clauses(scrut, rem, mode, lvl, env, stbl, first, is_adt, multi_ret, acc)
        } else {
            let (pat, has_g, guard, raw_body) = xar_split_match_clause(cl);
            let body = (if raw_body.is_none() { vec![None] } else { raw_body });
            if al_truthy(&(xar_pat_has_or_binds_in_p(pat, env, stbl))) {
                let alts = xar_pat_expand_ors_in(pat, env, stbl);
                if al_truthy(&(has_g)) {
                    xar_go_render_match_or_guarded(scrut, alts, guard, body, rem, mode, lvl, env, stbl, first, is_adt, multi_ret, None, acc)
                } else {
                    xar_go_render_match_clauses(scrut, xar_or_plain_clauses(alts, body, rem), mode, lvl, env, stbl, first, is_adt, multi_ret, acc)
                }
            } else {
                let is_wild = if al_eq(pat, sym("_")) {
                    true
                } else {
                    (if al_truthy(&(is_adt)) { al_eq(pat, true) } else { None })
                };
                let cond_base = (if al_truthy(&(is_wild)) { "true" } else { xar_go_pat_cond(pat, scrut, env, stbl) });
                let base_true = (cond_base == "true");
                let is_else = (if (!al_truthy(&(has_g))) { base_true } else { None });
                let pad = xar_go_indent(lvl);
                let bnds = if al_truthy(&(is_wild)) {
                    None
                } else {
                    reverse(xar_go_pat_collect_binds(pat, scrut, env, stbl, None))
                };
                let (env2, bnd_s) = xar_go_emit_pat_binds(bnds, al_wrap((lvl + 1)), env, None);
                let gstr = if al_truthy(&(has_g)) {
                    xar_go_render_guard_with_binds(guard, bnds, env2, stbl)
                } else {
                    None
                };
                let cond_s = (if (!al_truthy(&(has_g))) { cond_base } else { (if al_truthy(&(base_true)) { gstr } else { xar_fmt_bin_chain(vec![cond_base, gstr], "&&", "\t", 92) }) });
                let cond_i = xar_indent_cont(cond_s, pad);
                let bstr = xar_go_render_stmts(body, mode, al_wrap((lvl + 1)), env2, stbl, multi_ret, None);
                if (al_truthy(&(first)) && al_truthy(&(is_else))) {
                    let (_e, bs0) = xar_go_emit_pat_binds(bnds, lvl, env, None);
                    let b0 = xar_go_render_stmts(body, mode, lvl, env2, stbl, multi_ret, None);
                    bytes_concat(reverse(cons(b0, cons(bs0, acc))))
                } else {
                    let hdr = (if al_truthy(&(first)) { concat(pad, "if ", cond_i, " {\n") } else { (if al_truthy(&(is_else)) { concat(pad, "} else {\n") } else { concat(pad, "} else if ", cond_i, " {\n") }) });
                    if al_truthy(&(is_else)) {
                        bytes_concat(reverse(cons(concat(pad, "}\n"), cons(bstr, cons(bnd_s, cons(hdr, acc))))))
                    } else {
                        xar_go_render_match_clauses(scrut, rem, mode, lvl, env, stbl, None, is_adt, multi_ret, cons(bstr, cons(bnd_s, cons(hdr, acc))))
                    }
                }
            }
        }
    }
}

/// True when S is a simple call expression safe as a bare void Go statement (no leading parens/ops).
pub fn xar_go_call_stmt_p(s: Val) -> Val {
    let n = s.len();
    if (n >= 3) {
        if (al_at(s, al_wrap((n - 1))) == 41) {
            if al_truthy(&({
                    let c0 = al_at(s, 0);
                    (((c0 >= 97) && (c0 <= 122)) || (((c0 >= 65) && (c0 <= 90)) || (c0 == 95)))
                })) {
                {
                    let p = string_find(s, "(", 0);
                    (
                        (p > 0) &&
                        (!(al_truthy(&(xar_str_contains_p((&s[0..p] /* approximate: byte-string sub, panics off a UTF-8 boundary */), " ")))))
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

pub fn al_toplevel() {
    xar_cge_m_twin(def(
        xar_l_esc_ascii,
        cc(),
        {
            match cc {
                10 => {
                    "\\n"
                }
                13 => {
                    "\\r"
                }
                9 => {
                    "\\t"
                }
                34 => {
                    "\\\""
                }
                92 => {
                    "\\\\"
                }
                _ => {
                    (xar_l_pick(xar_l_hex_byte, xar_l_oct_byte))(cc)
                }
            }
        }
    ));
    xar_cge_m_twin(def(
        xar_l_all_under_p,
        s(i, n),
        (if (i >= n) { true } else { (if (al_at(s, i) == 95) { xar_l_all_under_p(s, al_wrap((i + 1)), n) } else { None }) })
    ));
    xar_cge_m_twin(def(
        xar_l_fmt_mod_segs,
        segs(kw, acc),
        if segs.is_none() {
            reverse(acc)
        } else {
            xar_l_fmt_mod_segs(tail(segs), kw, cons(xar_l_sanitize_ident(head(segs), kw), acc))
        }
    ));
    xar_cge_m_twin(def(
        xar_l_fmt_mod_path,
        modraw(kw),
        {
            let segs = xar_split_dot_loop(modraw, 0, modraw.len(), 0, None);
            let fsegs = xar_l_fmt_mod_segs(segs, kw, None);
            string_join(fsegs, xar_l_pick(".", "::"))
        }
    ));
    xar_cge_m_twin(def(
        xar_l_sanitize_ident,
        raw(kw),
        if (raw == "_") {
            "_"
        } else {
            {
                let sc = kw.get(sym("scache"));
                let hit = (if sc.is_none() { None } else { sc.get(raw) });
                if (!hit.is_none()) {
                    hit
                } else {
                    let mg = kw.get(concat("mg: ", raw));
                    if (!mg.is_none()) {
                        mg
                    } else {
                        xar_l_sanitize_ident_base(raw, kw)
                    }
                }
            }
        }
    ), def(
        xar_l_pascal_ident,
        raw(kw),
        {
            let base = xar_pascal_loop(raw, 0, raw.len(), true, None);
            xar_l_fix_head(base, kw)
        }
    ));
    xar_cge_m_twin(def(
        xar_l_mangle_bases_and_map,
        names(kw, bases, bmap),
        if names.is_none() {
            (bases, bmap)
        } else {
            {
                let raw = head(names);
                let b = xar_l_sanitize_ident_base(raw, kw);
                xar_l_mangle_bases_and_map(tail(names), kw, map_put(bases, b, true), map_put(bmap, raw, b))
            }
        }
    ), def(
        xar_l_mangle_assign2,
        names(kw, bases, bmap, taken, ov, scache, udefs),
        if names.is_none() {
            (taken, ov, scache)
        } else {
            {
                let raw = head(names);
                let b = bmap.get(raw);
                let owner_ok = ((taken.get(b) == sym("internal")) && udefs.get(raw).is_none());
                let cacheable = (bytes_find_byte(raw, 0, 47) < 0);
                if ((raw == "_") || (!taken.contains_key(b)) || al_truthy(&(owner_ok))) {
                    xar_l_mangle_assign2(
                        tail(names),
                        kw,
                        bases,
                        bmap,
                        map_put(taken, b, raw),
                        ov,
                        (if al_truthy(&(cacheable)) { map_put(scache, raw, b) } else { scache }),
                        udefs
                    )
                } else {
                    let cand = xar_mangle_fresh(b, 2, taken, bases);
                    xar_l_mangle_assign2(
                        tail(names),
                        kw,
                        bases,
                        bmap,
                        map_put(taken, cand, raw),
                        map_put(ov, concat("mg: ", raw), cand),
                        (if al_truthy(&(cacheable)) { map_put(scache, raw, cand) } else { scache }),
                        udefs
                    )
                }
            }
        }
    ));
    xar_cge_m_twin(def(
        xar_l_stbl_kw,
        stbl(),
        {
            let k = (if stbl.is_none() { None } else { stbl.get(xar_l_pick("__kw_go", "__kw_cpp")) });
            if k.is_none() {
                xar_l_kw_map()
            } else {
                k
            }
        }
    ));
    xar_cge_m_twin(def(
        xar_l_env_empty,
        stbl(),
        vec![HashMap::new(), HashMap::new(), xar_l_stbl_kw(stbl), None, HashMap::new(), HashMap::new()]
    ));
    xar_cge_m_twin(def(
        xar_l_env_alloc,
        raw_sym(env),
        {
            let raw = (if symbolp(raw_sym) { raw_sym.to_string() } else { xar_l_pick("_v", "v_") });
            let kw = xar_env_kw(env);
            let base = xar_l_sanitize_ident(raw, kw);
            let rmap = xar_env_rmap(env);
            let used = xar_env_used(env);
            let need_fresh = (used.contains_key(base) || kw.contains_key(concat("int: ", base)));
            let chosen = (if al_truthy(&(need_fresh)) { xar_env_fresh_loop(base, 2, used, kw) } else { base });
            let nrmap = map_put(rmap, raw, chosen);
            let nused = map_put(used, chosen, true);
            (chosen, vec![nrmap, nused, kw, xar_env_curmod(env), xar_env_aliases(env), xar_env_unqual(env)])
        }
    ));
    xar_cge_m_twin(def(
        xar_l_env_alloc_wild,
        raw_sym(env),
        {
            let raw = (if symbolp(raw_sym) { raw_sym.to_string() } else { "_" });
            if (raw == "_") {
                ("_", env)
            } else {
                xar_l_env_alloc(raw_sym, env)
            }
        }
    ));
    xar_cge_m_twin(def(
        xar_l_add_used_idents,
        ks(kw, used),
        if ks.is_none() {
            used
        } else {
            xar_l_add_used_idents(tail(ks), kw, map_put(used, xar_l_sanitize_ident(head(ks), kw), true))
        }
    ), def(
        xar_l_env_apply_import,
        env(f, stbl),
        if (!(pairp(tail(f)) && symbolp(head(tail(f))))) {
            env
        } else {
            {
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
                let u1 = xar_l_add_used_idents(map_keys(uq1), kw, xar_env_used(env));
                let u2 = map_put(u1, xar_l_sanitize_ident(apfx, kw), true);
                xar_env_with_mod(xar_env_with_used(env, u2), xar_env_curmod(env), al1, uq1)
            }
        }
    ));
    xar_cge_m_twin(def(
        xar_l_render_type_list,
        tys(kw, env, stbl, tpset, acc),
        if (!pairp(tys)) {
            reverse(acc)
        } else {
            xar_l_render_type_list(
                tail(tys),
                kw,
                env,
                stbl,
                tpset,
                cons(xar_l_render_type_tp(head(tys), kw, env, stbl, tpset), acc)
            )
        }
    ));
    xar_cge_m_twin(def(xar_l_render_type, ty(kw, env, stbl), xar_l_render_type_tp(ty, kw, env, stbl, None)));
    xar_cge_m_twin(def(xar_l_render_ret_type, ty(kw, env, stbl), xar_l_render_ret_type_tp(ty, kw, env, stbl, None)), def(
        xar_l_multi_ret_ty_p,
        ty(),
        (
            pairp(ty) &&
            (
                symbolp(head(ty)) &&
                ((string_downcase(head(ty).to_string()) == "values") && (xar_proper_list_len(tail(ty)) >= 2))
            )
        )
    ));
    xar_cge_m_twin(def(
        xar_l_body_values_arity,
        body(),
        (if (!pairp(body)) { 0 } else { (if (!pairp(tail(body))) { xar_l_expr_values_arity(head(body)) } else { xar_l_body_values_arity(tail(body)) }) })
    ));
    xar_cge_m_twin(def(
        xar_l_f64_lit,
        x(),
        {
            let t0 = x.to_string();
            if (!(x == x)) {
                xar_l_pick("alNaN()", "al_nan()")
            } else if (t0 == "inf") {
                xar_l_pick("alInf(1)", "al_inf(1.0)")
            } else if (t0 == "-inf") {
                xar_l_pick("alInf(-1)", "al_inf(-1.0)")
            } else if (t0 == "-0.0") {
                xar_l_pick("alNegZero()", t0)
            } else {
                t0
            }
        }
    ));
    xar_cge_m_twin(def(
        xar_l_fold_cons,
        ritems(tail_str),
        if ritems.is_none() {
            tail_str
        } else {
            xar_l_fold_cons(
                tail(ritems),
                concat(xar_l_pick("alCons(", "al_cons("), head(ritems), ", ", tail_str, ")")
            )
        }
    ));
    xar_cge_m_twin(def_(
        xar_l_render_quote_atom,
        q(),
        _to_,
        str,
        (if q.is_none() { xar_l_pick("nil", "nullptr") } else { (if al_eq(q, true) { "true" } else { (if numberp(q) { xar_l_int_lit(q) } else { (if f64p(q) { xar_l_f64_lit(q) } else { (if stringp(q) { xar_l_escape_str(q) } else { (if symbolp(q) { concat(xar_l_pick("alSym(", "al_sym("), xar_l_escape_str(q.to_string()), ")") } else { xar_l_escape_str(format_sexp(q)) }) }) }) }) }) })
    ));
    xar_cge_m_twin(def(
        xar_l_render_quote,
        q(),
        {
            let opn = xar_l_pick("[]any{", "sexp(");
            let cls = xar_l_pick("}", ")");
            let u = xar_l_pick("\t", "  ");
            let tr = xar_l_pick(true, None);
            let lim = xar_l_pick(96, 88);
            let cfg = vec![
                opn,
                cls,
                opn,
                cls,
                concat(opn, cls),
                sym("cons"),
                xar_l_pick("alCons(", "al_cons("),
                ", ",
                ")"
            ];
            xar_render_quote_iter(
                q,
                xar_l_render_quote_atom,
                (|items, _is_vec| {
                    xar_fmt_delim(opn, cls, items, u, tr, lim)
                }),
                cfg
            )
        }
    ));
    xar_cge_m_twin(def(
        xar_l_render_qq,
        q(env, stbl, depth),
        (if q.is_none() { xar_l_pick("nil", "nullptr") } else { (if al_eq(q, true) { "true" } else { (if numberp(q) { xar_l_int_lit(q) } else { (if f64p(q) { xar_l_f64_lit(q) } else { (if stringp(q) { xar_l_escape_str(q) } else { (if symbolp(q) { concat(xar_l_pick("alSym(", "al_sym("), xar_l_escape_str(q.to_string()), ")") } else { (if vecp(q) { xar_l_render_qq_list(xar_vec_to_list(q), env, stbl, depth, None) } else { (if pairp(q) { (if (symbolp(head(q)) && al_eq(head(q), sym("unquote")) && pairp(tail(q))) { if (depth == 1) {
            concat(xar_l_pick("alUnquote(", "al_unquote("), xar_l_render_expr(head(tail(q)), env, stbl), ")")
        } else {
            concat(xar_l_pick("alList(alSym(\"unquote\"), ", "sexp(al_sym(\"unquote\"), "), xar_l_render_qq(head(tail(q)), env, stbl, al_wrap((depth - 1))), ")")
        } } else { (if (symbolp(head(q)) && al_eq(head(q), sym("unquote-splicing")) && pairp(tail(q))) { if (depth == 1) {
            concat(xar_l_pick("alUnquoteSplice(", "al_unquote_splice("), xar_l_render_expr(head(tail(q)), env, stbl), ")")
        } else {
            concat(xar_l_pick("alList(alSym(\"unquote-splicing\"), ", "sexp(al_sym(\"unquote-splicing\"), "), xar_l_render_qq(head(tail(q)), env, stbl, al_wrap((depth - 1))), ")")
        } } else { (if (symbolp(head(q)) && al_eq(head(q), sym("quasiquote")) && pairp(tail(q))) { concat(xar_l_pick("alList(alSym(\"quasiquote\"), ", "sexp(al_sym(\"quasiquote\"), "), xar_l_render_qq(head(tail(q)), env, stbl, al_wrap((depth + 1))), ")") } else { (if (symbolp(head(q)) && al_eq(head(q), sym("__xa_vec_lit"))) { xar_l_render_qq_list(tail(q), env, stbl, depth, None) } else { xar_l_render_qq_list(q, env, stbl, depth, None) }) }) }) }) } else { xar_l_escape_str(format_sexp(q)) }) }) }) }) }) }) }) })
    ));
    xar_cge_m_twin(def(
        xar_l_render_cond_list,
        xs(env, stbl, acc),
        if xs.is_none() {
            reverse(acc)
        } else {
            xar_l_render_cond_list(tail(xs), env, stbl, cons(xar_l_render_cond(head(xs), env, stbl), acc))
        }
    ));
    xar_cge_m_twin(def(
        xar_l_render_cmp_chain,
        op(vals, acc),
        if (vals.is_none() || tail(vals).is_none()) {
            concat("(", string_join(reverse(acc), " && "), ")")
        } else {
            xar_l_render_cmp_chain(
                op,
                tail(vals),
                cons(concat("(", head(vals), " ", op, " ", head(tail(vals)), ")"), acc)
            )
        }
    ));
    xar_cge_m_twin(def(
        xar_l_render_expr_list,
        xs(env, stbl, acc),
        (if xs.is_none() { reverse(acc) } else { (if pairp(xs) { xar_l_render_expr_list(tail(xs), env, stbl, cons(xar_l_render_expr(head(xs), env, stbl), acc)) } else { reverse(cons(xar_l_render_expr(xs, env, stbl), acc)) }) })
    ));
    xar_cge_m_twin(def(
        xar_l_adt_vname,
        hn(env, stbl, kw),
        {
            let (ak, _bk, _m, _tm) = xar_resolve_adt_var(hn, env, stbl);
            let ren = if ((!ak.is_none()) && (!stbl.is_none())) {
                stbl.get(concat(xar_l_pick("__go_vrename_", "__cpp_vrename_"), ak))
            } else {
                None
            };
            if stringp(ren) {
                ren
            } else {
                xar_l_lookup_pascal(hn, env, stbl, kw)
            }
        }
    ), def(
        xar_l_extract_targs,
        ty_str(adt_name),
        if (stringp(ty_str) &&
                stringp(adt_name) &&
                (ty_str.len() > adt_name.len()) &&
                al_truthy(&(string_eq_at(ty_str, 0, concat(adt_name, xar_l_pick("[", "<")))))) {
            (&ty_str[adt_name.len()..ty_str.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        } else {
            ""
        }
    ));
    xar_cge_m_twin(def(xar_l_render_adt_lit, hn(args, env, stbl), xar_l_render_adt_lit_ty(hn, args, env, stbl, None)));
    xar_cge_m_twin(def(
        xar_l_special_head_p,
        hn(),
        al_or(
            xar_special_head_p(hn),
            || (
                (hn == "quasiquote") ||
                (
                    (hn == "unquote") ||
                    (
                        (hn == "unquote-splicing") ||
                        ((hn == "catch-return") || ((hn == "return-val") || (hn == "values")))
                    )
                )
            )
        )
    ), def(
        xar_l_compound_form_p,
        e(),
        if pairp(e) {
            if symbolp(head(e)) {
                {
                    let hn = head(e).to_string();
                    (
                        (hn == "let") ||
                        (
                            (hn == "par-let") ||
                            (
                                (hn == "let*") ||
                                (
                                    (hn == "mv-let") ||
                                    (
                                        (hn == "bind") ||
                                        (
                                            (hn == "progn") ||
                                            (
                                                (hn == "with-arena") ||
                                                (
                                                    (hn == "if") ||
                                                    (
                                                        (hn == "cond") ||
                                                        (
                                                            (hn == "case") ||
                                                            (
                                                                (hn == "match") ||
                                                                (
                                                                    (hn == "recv-match") ||
                                                                    (
                                                                        (hn == "error") ||
                                                                        (
                                                                            (hn == "catch-return") ||
                                                                            ((hn == "return-val") || ((hn == "setq") || ((hn == "while") || (hn == "->>"))))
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
            } else {
                None
            }
        } else {
            None
        }
    ));
    xar_cge_m_twin(def_(
        xar_l_m_call,
        pre(suf, args, env, stbl),
        concat(pre, string_join(xar_l_render_expr_list(args, env, stbl, None), ", "), suf)
    ));
    xar_cge_m_twin(def(
        xar_l_pat_or,
        pats(scrut, env, stbl, acc),
        if (!pairp(pats)) {
            (if acc.is_none() { "false" } else { concat("(", string_join(reverse(acc), " || "), ")") })
        } else {
            xar_l_pat_or(tail(pats), scrut, env, stbl, cons(xar_l_pat_cond(head(pats), scrut, env, stbl), acc))
        }
    ));
    xar_cge_m_twin(def(
        xar_l_scrut_is_struct_p,
        scrut(sname, stbl),
        if stbl.is_none() {
            None
        } else {
            {
                let lt = stbl.get(concat(xar_l_pick("__go_ltype_", "__cpp_ltype_"), scrut));
                if stringp(lt) {
                    if (lt == sname) {
                        true
                    } else {
                        if (lt.len() > sname.len()) {
                            string_eq_at(lt, 0, concat(sname, xar_l_pick("[", "<")))
                        } else {
                            None
                        }
                    }
                } else {
                    None
                }
            }
        }
    ), def(
        xar_l_single_adt_p,
        hn(env, stbl),
        {
            let (ak, _bk, _m, _tm) = xar_resolve_adt_var(hn, env, stbl);
            (
                (!ak.is_none()) &&
                (
                    (!stbl.is_none()) &&
                    stbl.contains_key(concat(xar_l_pick("__go_single_", "__cpp_single_"), ak))
                )
            )
        }
    ));
    xar_cge_m_twin(def(
        xar_l_pat_struct_name,
        hn(scrut, env, stbl, kw),
        {
            let vname0 = xar_l_adt_vname(hn, env, stbl, kw);
            let (ak, _bk, _m, _tm) = xar_resolve_adt_var(hn, env, stbl);
            let adt_tname = if ((!ak.is_none()) && (!stbl.is_none())) {
                stbl.get(concat(xar_l_pick("__go_vgeneric_", "__cpp_vgeneric_"), ak))
            } else {
                None
            };
            let lt = if stbl.is_none() {
                None
            } else {
                stbl.get(concat(xar_l_pick("__go_ltype_", "__cpp_ltype_"), scrut))
            };
            let targs = if ((!adt_tname.is_none()) && stringp(lt)) {
                (xar_l_pick(xar_l_extract_targs, xar_l_extract_targs_any))(lt, adt_tname)
            } else {
                ""
            };
            concat(vname0, targs)
        }
    ));
    xar_cge_m_twin(def(
        xar_l_pat_collect_list_binds,
        pats(access, env, stbl, acc),
        if (!pairp(pats)) {
            acc
        } else {
            xar_l_pat_collect_list_binds(
                tail(pats),
                concat(xar_l_pick("alTail(", "al_tail("), access, ")"),
                env,
                stbl,
                xar_l_pat_collect_binds(
                    head(pats),
                    concat(xar_l_pick("alHead(", "al_head("), access, ")"),
                    env,
                    stbl,
                    acc
                )
            )
        }
    ));
}

