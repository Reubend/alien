// [Alien pure view (rust) | 144 fns, 0 structs | 49 effectful]
// effects: sys-exec=7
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
fn al_div(a: i64, b: i64) -> i64 { let q = a / b; if a % b != 0 && ((a < 0) != (b < 0)) { q - 1 } else { q } } // floored
fn al_mod(a: i64, b: i64) -> i64 { let m = a % b; if m != 0 && ((m < 0) != (b < 0)) { m + b } else { m } } // floored
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Fold an ASCII uppercase byte to lowercase during fast defmacro prescanning.
pub fn xal_mac_tolower(c: i64) -> i64 {
    if ((c >= 65) && (c <= 90)) {
        al_wrap((c + 32))
    } else {
        c
    }
}

/// Check whether a byte terminates a Lisp symbol token during defmacro prescanning.
pub fn xal_mac_delim_p(c: i64) -> bool {
    (
        (c <= 32) ||
        (
            (c == 40) ||
            ((c == 41) || ((c == 59) || ((c == 34) || ((c == 39) || ((c == 44) || (c == 96))))))
        )
    )
}

/// Skip from ';' to the end of the line during defmacro prescanning using vectorized byte search.
pub fn xal_mac_skip_cmt(s: String, i: i64, n: i64) -> i64 {
    let nl = bytes_find_byte(s, i, 10);
    if (nl < 0) {
        n
    } else {
        nl
    }
}

/// Skip a double-quoted string literal (respecting backslash escapes) during defmacro prescanning.
pub fn xal_mac_skip_str(s: String, i: i64, n: i64) -> i64 {
    if (i >= n) {
        n
    } else {
        let c = al_at(s, i);
        if (c == 34) {
            al_wrap((i + 1))
        } else if ((c == 92) && (al_wrap((i + 1)) < n)) {
            xal_mac_skip_str(s, al_wrap((i + 2)), n)
        } else {
            xal_mac_skip_str(s, al_wrap((i + 1)), n)
        }
    }
}

/// Test whether index i begins a delimiter-terminated case-insensitive 'defmacro' keyword.
pub fn xal_mac_match_at_p(s: String, i: i64, n: i64) -> bool {
    if (al_wrap((i + 8)) <= n) {
        if (xal_mac_tolower(al_at(s, i)) == 100) {
            if (xal_mac_tolower(al_at(s, al_wrap((i + 1)))) == 101) {
                if (xal_mac_tolower(al_at(s, al_wrap((i + 2)))) == 102) {
                    if (xal_mac_tolower(al_at(s, al_wrap((i + 3)))) == 109) {
                        if (xal_mac_tolower(al_at(s, al_wrap((i + 4)))) == 97) {
                            if (xal_mac_tolower(al_at(s, al_wrap((i + 5)))) == 99) {
                                if (xal_mac_tolower(al_at(s, al_wrap((i + 6)))) == 114) {
                                    if (xal_mac_tolower(al_at(s, al_wrap((i + 7)))) == 111) {
                                        (if (al_wrap((i + 8)) == n) { true } else { xal_mac_delim_p(al_at(s, al_wrap((i + 8)))) })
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
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// Decode a backslash escape inside a '|...|' escaped symbol during defmacro prescanning.
pub fn xal_mac_bar_unesc(c: i64) -> i64 {
    if (c == 110) {
        10
    } else if (c == 116) {
        9
    } else if (c == 114) {
        13
    } else if (c == 34) {
        34
    } else if (c == 92) {
        92
    } else {
        c
    }
}

/// Return the expected lowercase ASCII byte at offset pos of 'defmacro'.
pub fn xal_mac_defmacro_byte(pos: i64) -> i64 {
    if (pos == 0) {
        100
    } else if (pos == 1) {
        101
    } else if (pos == 2) {
        102
    } else if (pos == 3) {
        109
    } else if (pos == 4) {
        97
    } else if (pos == 5) {
        99
    } else if (pos == 6) {
        114
    } else if (pos == 7) {
        111
    } else {
        -1
    }
}

/// Scan a '|...|' escaped symbol token to test whether its unescaped spelling is 'defmacro'.
pub fn xal_mac_scan_bar(s: String, idx: i64, n: i64, pos: i64, ok: bool) -> (bool, i64) {
    if (idx >= n) {
        cons(None, n)
    } else {
        let c = al_at(s, idx);
        if (c == 124) {
            cons((if al_truthy(&(ok)) { (pos == 8) } else { None }), al_wrap((idx + 1)))
        } else if (c == 92) {
            if (al_wrap((idx + 1)) >= n) {
                cons(None, n)
            } else {
                let uc = xal_mac_bar_unesc(al_at(s, al_wrap((idx + 1))));
                let nok = if al_truthy(&(ok)) {
                    ((pos < 8) && (xal_mac_tolower(uc) == xal_mac_defmacro_byte(pos)))
                } else {
                    None
                };
                xal_mac_scan_bar(s, al_wrap((idx + 2)), n, al_wrap((pos + 1)), nok)
            }
        } else {
            let nok = if al_truthy(&(ok)) {
                ((pos < 8) && (xal_mac_tolower(c) == xal_mac_defmacro_byte(pos)))
            } else {
                None
            };
            xal_mac_scan_bar(s, al_wrap((idx + 1)), n, al_wrap((pos + 1)), nok)
        }
    }
}

/// Lexically scan source text (skipping comments and strings) for any plain or '|...|'-escaped defmacro.
pub fn xal_may_have_defmacro_loop(s: String, i: i64, n: i64, prev_delim: bool) -> bool {
    if (i >= n) {
        None
    } else {
        let c = al_at(s, i);
        if (c == 59) {
            xal_may_have_defmacro_loop(s, xal_mac_skip_cmt(s, al_wrap((i + 1)), n), n, true)
        } else if (c == 34) {
            xal_may_have_defmacro_loop(s, xal_mac_skip_str(s, al_wrap((i + 1)), n), n, true)
        } else if (al_truthy(&(prev_delim)) && (c == 124)) {
            let res = xal_mac_scan_bar(s, al_wrap((i + 1)), n, 0, true);
            if al_truthy(&(head(res))) {
                true
            } else {
                xal_may_have_defmacro_loop(s, tail(res), n, true)
            }
        } else if al_truthy(&(xal_mac_delim_p(c))) {
            xal_may_have_defmacro_loop(s, al_wrap((i + 1)), n, true)
        } else if (al_truthy(&(prev_delim)) && al_truthy(&(xal_mac_match_at_p(s, i, n)))) {
            true
        } else {
            xal_may_have_defmacro_loop(s, al_wrap((i + 1)), n, None)
        }
    }
}

/// Rule out ordinary macro-free units with native byte search before the exact lexical scan.
/// A vertical bar keeps the slow path: escapes can spell defmacro without that byte substring.
// local
fn xal_may_have_defmacro_p(s: Option<String>) -> bool {
    if al_truthy(&(s)) {
        if ((bytes_find_byte(s, 0, 124) >= 0) || (string_find(string_downcase(s), "defmacro", 0) >= 0)) {
            {
                let n = s.len();
                xal_may_have_defmacro_loop(s, xal_skip_shebang(s, n), n, true)
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// Check all TOCTOU-verified manifest sources (reusing in-memory src-map when present) to see if any unit contains a defmacro.
// !caps: (!fs-ro !try)
pub fn xal_any_has_defmacro_loop_with(fstats: Val, src_map: Val) -> Val {
    if fstats.is_none() {
        (None, None)
    } else {
        let fs = head(fstats);
        let idx = al_at(fs, 0);
        let p = al_at(fs, 1);
        let h16 = al_at(fs, 4);
        let cached = (if al_truthy(&(src_map)) { src_map.get(idx) } else { None });
        let src = (if al_truthy(&(cached)) { cached } else { xal_read_matching_source(p, h16) });
        if src.is_none() {
            (None, concat("Source changed during XAO build: ", p))
        } else if al_truthy(&(xal_may_have_defmacro_p(src))) {
            (true, None)
        } else {
            xal_any_has_defmacro_loop_with(tail(fstats), src_map)
        }
    }
}

/// Read every manifest unit source (reusing in-memory src-map when present, verified against scan-time SHA-256), returning digests and sources in order.
// !caps: (!fs-ro !try)
pub fn xal_package_unit_srcs_loop_with(fstats: XalVeclist, src_map: Val, shas_rev: XalStrlist, srcs_rev: XalStrlist) -> Val {
    if fstats.is_none() {
        (reverse(shas_rev), reverse(srcs_rev), None)
    } else {
        let fs = head(fstats);
        let idx = al_at(fs, 0);
        let p = al_at(fs, 1);
        let h16 = al_at(fs, 4);
        let cached = (if al_truthy(&(src_map)) { src_map.get(idx) } else { None });
        let src = (if al_truthy(&(cached)) { cached } else { xal_read_matching_source(p, h16) });
        if src.is_none() {
            (None, None, concat("Source changed during XAO build: ", p))
        } else {
            xal_package_unit_srcs_loop_with(tail(fstats), src_map, cons(h16, shas_rev), cons(src, srcs_rev))
        }
    }
}

/// Read every manifest unit source (verified against its scan-time SHA-256), returning the digests and sources in order.
// !caps: (!fs-ro !try)
pub fn xal_package_unit_srcs_loop(fstats: XalVeclist, shas_rev: XalStrlist, srcs_rev: XalStrlist) -> Val {
    xal_package_unit_srcs_loop_with(fstats, None, shas_rev, srcs_rev)
}

/// Extract all lowercase macro names defined inside parsed XAO macro prelude items, returning nil on non-standard items.
pub fn xal_prelude_macro_names_loop(items: Val, acc: Val) -> Val {
    if items.is_none() {
        acc
    } else {
        let it = head(items);
        if (pairp(it) && symbolp(head(it))) {
            let tag = string_downcase(head(it).to_string());
            if ((tag == "xao-pre-item") &&
                pairp(tail(it)) &&
                pairp(tail(tail(it))) &&
                tail(tail(tail(it))).is_none()) {
                let form = nth(2, it);
                if (pairp(form) &&
                    symbolp(head(form)) &&
                    (string_downcase(head(form).to_string()) == "defmacro") &&
                    pairp(tail(form)) &&
                    symbolp(nth(1, form))) {
                    xal_prelude_macro_names_loop(tail(items), map_put(acc, string_downcase((nth(1, form)).to_string()), true))
                } else {
                    xal_prelude_macro_names_loop(tail(items), acc)
                }
            } else if ((tag == "xao-pre-alias") ||
                ((tag == "xao-pre-types") && pairp(tail(it)) && tail(tail(it)).is_none()) ||
                ((tag == "xao-pre-mods") && pairp(tail(it)) && tail(tail(it)).is_none())) {
                xal_prelude_macro_names_loop(tail(items), acc)
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Parse cached macro prelude text into a lowercase macro-name set, or return nil to force conservative full expansion.
// !caps: !try
pub fn xal_prelude_macro_names(pre_txt: Val) -> Val {
    let pr = xal_dup_parse(pre_txt);
    if al_truthy(&(head(pr))) {
        xal_prelude_macro_names_loop(tail(pr), HashMap::new())
    } else {
        None
    }
}

/// Conservatively scan a unit's source for defmacro/module/import/__xam_*/escapes/control bytes or any macro name in pmset.
pub fn xal_unit_needs_mexp_loop(s: Val, i: Val, n: Val, pmset: Val) -> Val {
    if (i >= n) {
        None
    } else {
        let c = al_at(s, i);
        if ((c == 32) || (c == 10) || (c == 9) || (c == 13)) {
            xal_unit_needs_mexp_loop(s, bytes_skip_ws(s, al_wrap((i + 1))), n, pmset)
        } else if (c < 32) {
            true
        } else if (c == 59) {
            xal_unit_needs_mexp_loop(s, xal_mac_skip_cmt(s, al_wrap((i + 1)), n), n, pmset)
        } else if (c == 34) {
            xal_unit_needs_mexp_loop(s, xal_mac_skip_str(s, al_wrap((i + 1)), n), n, pmset)
        } else if ((c == 124) || (c == 92)) {
            true
        } else if al_truthy(&(xal_prescan_delim_p(c))) {
            xal_unit_needs_mexp_loop(s, al_wrap((i + 1)), n, pmset)
        } else {
            let e = xal_prescan_atom_end(s, i, n);
            if ((e < n) &&
                ((al_at(s, e) == 124) ||
                    (al_at(s, e) == 92) ||
                    ((al_at(s, e) < 32) && (!((al_at(s, e) == 9) || (al_at(s, e) == 10) || (al_at(s, e) == 13)))))) {
                true
            } else {
                let tok = string_downcase((&s[i..e] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
                let tl = tok.len();
                if ((tok == "defmacro") || (tok == "module") || (tok == "import")) {
                    true
                } else if ((tl >= 6) && al_truthy(&(string_eq_at(tok, 0, "__xam_")))) {
                    true
                } else if pmset.contains_key(tok) {
                    true
                } else {
                    xal_unit_needs_mexp_loop(s, e, n, pmset)
                }
            }
        }
    }
}

/// Return true if a unit may require xa-xao-expand-unit against prelude macro set pmset (nil pmset forces conservative true).
pub fn xal_unit_needs_mexp_p(src: Val, pmset: Val) -> Val {
    if (pmset.is_none() || src.is_none()) {
        true
    } else {
        let n = src.len();
        xal_unit_needs_mexp_loop(src, xal_skip_shebang(src, n), n, pmset)
    }
}

/// Compute the content-addressed cache path ('xme_<sha256>.xme') for one macro-expanded unit using narrow keys.
pub fn xal_xme_path_narrow(cache_dir: String, comp_key: String, idx: i64, src_sha: String, types_sha: String, mac_sha: String, mods_sha: String) -> String {
    xal_path_join(
        cache_dir,
        concat("xme_", xal_sha256_multi_hex(vec![comp_key, "xme6", idx.to_string(), src_sha, types_sha, mac_sha, mods_sha]), ".xme")
    )
}

/// Index `(mname exps typs nullaries macs)` entries of `(xao-pre-mods (...))` into `lowercase-mname -> formatted-entry`.
pub fn xal_index_pre_mod_entries(ents: Val, acc: Val) -> Val {
    if (!pairp(ents)) {
        acc
    } else {
        let e = head(ents);
        xal_index_pre_mod_entries(tail(ents), if (pairp(e) && stringp(head(e))) {
            map_put(acc, string_downcase(head(e)), format_sexp(e))
        } else {
            acc
        })
    }
}

/// Partition parsed macro prelude forms into `(types-sha mod-map all-mods-sha mac-items-sha)` for narrow `.xme` keys.
pub fn xal_split_prelude_parts(items: Val, types_sha: Val, mod_map: Val, all_mods_sha: Val, mac_acc: Val) -> Val {
    if (!pairp(items)) {
        vec![types_sha, mod_map, all_mods_sha, xal_sha256_multi_hex(reverse(mac_acc))]
    } else {
        let it = head(items);
        if (pairp(it) && symbolp(head(it))) {
            let tag = string_downcase(head(it).to_string());
            if ((tag == "xao-pre-types") && pairp(tail(it)) && tail(tail(it)).is_none()) {
                xal_split_prelude_parts(tail(items), xal_sha256_hex(format_sexp(it)), mod_map, all_mods_sha, mac_acc)
            } else if ((tag == "xao-pre-mods") && pairp(tail(it)) && tail(tail(it)).is_none()) {
                xal_split_prelude_parts(tail(items), types_sha, xal_index_pre_mod_entries(head(tail(it)), mod_map), xal_sha256_hex(format_sexp(it)), mac_acc)
            } else {
                xal_split_prelude_parts(tail(items), types_sha, mod_map, all_mods_sha, cons(format_sexp(it), mac_acc))
            }
        } else {
            xal_split_prelude_parts(tail(items), types_sha, mod_map, all_mods_sha, cons(format_sexp(it), mac_acc))
        }
    }
}

/// Parse `pre-txt` into its narrow-key prelude components; falls back cleanly to hashing full `pre-txt` if unparsable.
// !caps: !try
pub fn xal_split_prelude(pre_txt: String, pre_sha: String) -> Vec<Val> {
    let pr = xal_dup_parse(pre_txt);
    if al_truthy(&(head(pr))) {
        xal_split_prelude_parts(tail(pr), "", HashMap::new(), "", None)
    } else {
        vec![pre_sha, HashMap::new(), pre_sha, pre_sha]
    }
}

/// Scan a unit's source for `(module ...)`, `(import M ...)`, and `M/...` references to modules in `mod-map`.
/// Returns `(values has-mod-imp ref-set conservative-p)`.
pub fn xal_unit_mod_refs_loop(s: String, i: i64, n: i64, mod_map: HashMap<String, String>, after_lp: bool, want_imp: bool, has_mi: bool, refs: XalStrset) -> Val {
    if (i >= n) {
        (has_mi, refs, None)
    } else {
        let c = al_at(s, i);
        if ((c == 32) || (c == 10) || (c == 9) || (c == 13)) {
            xal_unit_mod_refs_loop(s, bytes_skip_ws(s, al_wrap((i + 1))), n, mod_map, after_lp, want_imp, has_mi, refs)
        } else if (c < 32) {
            (true, refs, true)
        } else if (c == 59) {
            xal_unit_mod_refs_loop(s, xal_mac_skip_cmt(s, al_wrap((i + 1)), n), n, mod_map, after_lp, want_imp, has_mi, refs)
        } else if (c == 34) {
            xal_unit_mod_refs_loop(s, xal_mac_skip_str(s, al_wrap((i + 1)), n), n, mod_map, None, None, has_mi, refs)
        } else if ((c == 124) || (c == 92)) {
            (true, refs, true)
        } else if (c == 40) {
            xal_unit_mod_refs_loop(s, al_wrap((i + 1)), n, mod_map, true, None, has_mi, refs)
        } else if al_truthy(&(xal_prescan_delim_p(c))) {
            xal_unit_mod_refs_loop(s, al_wrap((i + 1)), n, mod_map, None, None, has_mi, refs)
        } else {
            let e = xal_prescan_atom_end(s, i, n);
            if ((e < n) &&
                ((al_at(s, e) == 124) ||
                    (al_at(s, e) == 92) ||
                    ((al_at(s, e) < 32) && (!((al_at(s, e) == 9) || (al_at(s, e) == 10) || (al_at(s, e) == 13)))))) {
                (true, refs, true)
            } else {
                let tok = string_downcase((&s[i..e] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
                let sl = string_find(tok, "/", 0);
                let pfx = if (sl > 0) {
                    (&tok[0..sl] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
                } else {
                    ""
                };
                let refs1 = (if al_truthy(&(want_imp)) { map_put(refs, tok, true) } else { refs });
                let refs2 = (if ((sl > 0) && mod_map.contains_key(pfx)) { map_put(refs1, pfx, true) } else { refs1 });
                let is_imp = (if al_truthy(&(after_lp)) { (tok == "import") } else { None });
                let is_mod = (if al_truthy(&(after_lp)) { (tok == "module") } else { None });
                xal_unit_mod_refs_loop(s, e, n, mod_map, None, is_imp, if al_truthy(&(has_mi)) {
                    has_mi
                } else {
                    (if al_truthy(&(is_imp)) { is_imp } else { is_mod })
                }, refs2)
            }
        }
    }
}

/// Compute narrow `(values unit-types-sha unit-mods-sha)` for one unit against `pre-parts`.
pub fn xal_unit_narrow_pre_shas(src: String, pre_parts: Vec<Val>) -> Val {
    let types_sha = al_at(pre_parts, 0);
    let mod_map = al_at(pre_parts, 1);
    let all_mods_sha = al_at(pre_parts, 2);
    let n = src.len();
    let (has_mi, refs, cons_p) = xal_unit_mod_refs_loop(src, xal_skip_shebang(src, n), n, mod_map, None, None, None, HashMap::new());
    if (!al_truthy(&(has_mi))) {
        ("", "")
    } else if al_truthy(&(cons_p)) {
        (types_sha, all_mods_sha)
    } else {
        let ks = xal_sort_str_list(map_keys(refs));
        let ms = xal_ref_mod_entries_loop(ks, mod_map, None);
        (types_sha, (if ms.is_none() { "" } else { xal_sha256_multi_hex(ms) }))
    }
}

/// Collect deterministic `"mname:entry"` strings for sorted referenced module names `ks`.
pub fn xal_ref_mod_entries_loop(ks: XalStrlist, mod_map: HashMap<String, String>, acc: XalStrlist) -> XalStrlist {
    if ks.is_none() {
        reverse(acc)
    } else {
        let k = head(ks);
        xal_ref_mod_entries_loop(tail(ks), mod_map, cons(concat(k, ":", al_map_get_or(mod_map, k, "")), acc))
    }
}

/// Return the index of the first `/` byte in `s[i..n)`, or -1 if absent.
// local
fn xal_first_slash(s: String, i: i64, n: i64) -> i64 {
    if (i >= n) {
        -1
    } else if (al_at(s, i) == 47) {
        i
    } else {
        xal_first_slash(s, al_wrap((i + 1)), n)
    }
}

/// Insert lowercased macro name `nm` plus its suffixes after the first and last `/` (if qualified) into `acc`.
// local
fn xal_pre_add_mac_name(nm: String, acc: XalStrset) -> XalStrset {
    let low = string_downcase(nm);
    let n = low.len();
    let a1 = map_put(acc, low, true);
    let sf = xal_first_slash(low, 0, n);
    let a2 = if ((sf > 0) && (al_wrap((sf + 1)) < n)) {
        map_put(a1, (&low[al_wrap((sf + 1))..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */), true)
    } else {
        a1
    };
    let sl = xal_xif_last_slash(low, 0, n, -1);
    if ((sl > 0) && (al_wrap((sl + 1)) < n) && (!(sl == sf))) {
        map_put(a2, (&low[al_wrap((sl + 1))..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */), true)
    } else {
        a2
    }
}

/// Insert all exported macro names of one module `mnm` into `acc` (both `mnm/mac` and bare `mac`).
// local
fn xal_pre_add_mod_macs(mnm: String, macs: Val, acc: XalStrset) -> XalStrset {
    if (!pairp(macs)) {
        acc
    } else {
        let m = head(macs);
        xal_pre_add_mod_macs(mnm, tail(macs), (if stringp(m) { xal_pre_add_mac_name(concat(mnm, "/", m), acc) } else { acc }))
    }
}

/// Collect all exported macro names from `(xao-pre-mods (...))` entries into `acc`.
// local
fn xal_pre_collect_mods_macs(ms: Val, acc: XalStrset) -> XalStrset {
    if (!pairp(ms)) {
        acc
    } else {
        let e = head(ms);
        let mnm = (if (pairp(e) && stringp(head(e))) { string_downcase(head(e)) } else { "" });
        let macs = (if (pairp(e) && (xal_list_len(e) >= 5)) { nth(4, e) } else { None });
        xal_pre_collect_mods_macs(tail(ms), (if ((mnm.len() > 0) && pairp(macs)) { xal_pre_add_mod_macs(mnm, macs, acc) } else { acc }))
    }
}

/// Scan parsed prelude forms to build a header-only prelude `(xao-pre-types + xao-pre-mods)` and the complete set of
/// prelude macro names (qualified and bare); fails closed returning nil on `xao-pre-alias`, non-`__xam_` helper defs,
/// or any unrecognized prelude form.
// local
fn xal_pre_hdr_scan(items: Val, hdr_rev: Val, mnames: XalStrset, has_items: bool) -> Val {
    if items.is_none() {
        if (al_truthy(&(has_items)) && (!hdr_rev.is_none())) {
            vec![xal_format_sexp_lines(reverse(hdr_rev), None), mnames]
        } else {
            None
        }
    } else {
        let it = head(items);
        if (pairp(it) && symbolp(head(it))) {
            let tag = string_downcase(head(it).to_string());
            if ((tag == "xao-pre-types") && pairp(tail(it)) && tail(tail(it)).is_none()) {
                xal_pre_hdr_scan(tail(items), cons(it, hdr_rev), mnames, has_items)
            } else if ((tag == "xao-pre-mods") && pairp(tail(it)) && tail(tail(it)).is_none()) {
                xal_pre_hdr_scan(tail(items), cons(it, hdr_rev), xal_pre_collect_mods_macs(head(tail(it)), mnames), has_items)
            } else if ((tag == "xao-pre-item") &&
                pairp(tail(it)) &&
                pairp(tail(tail(it))) &&
                tail(tail(tail(it))).is_none()) {
                let fm = nth(2, it);
                if (pairp(fm) && symbolp(head(fm)) && pairp(tail(fm)) && symbolp(nth(1, fm))) {
                    let ft = string_downcase(head(fm).to_string());
                    let fn_ = string_downcase((nth(1, fm)).to_string());
                    if (ft == "defmacro") {
                        xal_pre_hdr_scan(tail(items), hdr_rev, xal_pre_add_mac_name(fn_, mnames), true)
                    } else if (((ft == "def") || (ft == "def-") || (ft == "defun")) &&
                        (fn_.len() >= 6) &&
                        al_truthy(&(string_eq_at(fn_, 0, "__xam_")))) {
                        xal_pre_hdr_scan(tail(items), hdr_rev, mnames, true)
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

/// Build `#(hdr-pre-txt mnames)` for macro-free unit fast-path expansion, or nil to stay on the full prelude.
// local
// !caps: !try
fn xal_pre_hdr_info(pre_txt: String) -> Val {
    let pr = xal_dup_parse(pre_txt);
    if al_truthy(&(head(pr))) {
        xal_pre_hdr_scan(tail(pr), None, HashMap::new(), None)
    } else {
        None
    }
}

/// Return true when `tok` (or its suffix after its first or last `/`) matches a prelude macro name in `mnames`.
// local
fn xal_tok_hits_mac_p(tok: String, tl: i64, mnames: XalStrset) -> bool {
    if mnames.contains_key(tok) {
        true
    } else {
        let sf = xal_first_slash(tok, 0, tl);
        if (sf <= 0) {
            None
        } else {
            if ((al_wrap((sf + 1)) < tl) &&
                    mnames.contains_key((&tok[al_wrap((sf + 1))..tl] /* approximate: byte-string sub, panics off a UTF-8 boundary */))) {
                true
            } else {
                {
                    let sl = xal_xif_last_slash(tok, 0, tl, -1);
                    (
                        (sl > sf) &&
                        (
                            (al_wrap((sl + 1)) < tl) &&
                            mnames.contains_key((&tok[al_wrap((sl + 1))..tl] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
                        )
                    )
                }
            }
        }
    }
}

/// Fail-closed lexical scan testing whether a unit may invoke any prelude macro in `mnames` in head position `(<mac> ...)`
/// (or in any position if the unit uses `(->> ...)` or `(progn ...)`), or contains `defmacro`, `macroexpand`,
/// `load`/`include`/`require`, `__xam_*`, `|...|`, `#|`, `\`, or control bytes. Non-head tokens like return-type `->`
/// never trigger false positives unless `(->> ...)` or `(progn ...)` also appears.
// local
fn xal_unit_uses_pre_macros_loop(s: String, i: i64, n: i64, mnames: XalStrset, after_lp: bool, has_thr: bool, any_hit: bool) -> bool {
    if (i >= n) {
        (if al_truthy(&(has_thr)) { any_hit } else { None })
    } else {
        let c = al_at(s, i);
        if ((c == 32) || (c == 10) || (c == 9) || (c == 13)) {
            xal_unit_uses_pre_macros_loop(s, bytes_skip_ws(s, al_wrap((i + 1))), n, mnames, after_lp, has_thr, any_hit)
        } else if (c < 32) {
            true
        } else if (c == 59) {
            xal_unit_uses_pre_macros_loop(s, xal_mac_skip_cmt(s, al_wrap((i + 1)), n), n, mnames, after_lp, has_thr, any_hit)
        } else if (c == 34) {
            xal_unit_uses_pre_macros_loop(s, xal_mac_skip_str(s, al_wrap((i + 1)), n), n, mnames, None, has_thr, any_hit)
        } else if ((c == 35) && (al_wrap((i + 1)) < n) && (al_at(s, al_wrap((i + 1))) == 124)) {
            true
        } else if ((c == 124) || (c == 92)) {
            true
        } else if ((c == 44) && (al_wrap((i + 1)) < n) && (al_at(s, al_wrap((i + 1))) == 64)) {
            xal_unit_uses_pre_macros_loop(s, al_wrap((i + 2)), n, mnames, None, has_thr, any_hit)
        } else if (c == 40) {
            xal_unit_uses_pre_macros_loop(s, al_wrap((i + 1)), n, mnames, true, has_thr, any_hit)
        } else if al_truthy(&(xal_prescan_delim_p(c))) {
            xal_unit_uses_pre_macros_loop(s, al_wrap((i + 1)), n, mnames, None, has_thr, any_hit)
        } else {
            let e = xal_prescan_atom_end(s, i, n);
            if ((e < n) &&
                ((al_at(s, e) == 124) ||
                    (al_at(s, e) == 92) ||
                    ((al_at(s, e) < 32) && (!((al_at(s, e) == 9) || (al_at(s, e) == 10) || (al_at(s, e) == 13)))))) {
                true
            } else {
                let tok = string_downcase((&s[i..e] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
                let tl = tok.len();
                let mhit = xal_tok_hits_mac_p(tok, tl, mnames);
                if ((tok == "defmacro") || (tok == "macroexpand")) {
                    true
                } else if (al_truthy(&(after_lp)) && ((tok == "load") || (tok == "include") || (tok == "require"))) {
                    true
                } else if ((tl >= 6) && al_truthy(&(string_eq_at(tok, 0, "__xam_")))) {
                    true
                } else if (al_truthy(&(mhit)) && (al_truthy(&(after_lp)) || al_truthy(&(has_thr)))) {
                    true
                } else if (al_truthy(&(after_lp)) && ((tok == "->>") || (tok == "progn"))) {
                    if al_truthy(&(any_hit)) {
                        true
                    } else {
                        xal_unit_uses_pre_macros_loop(s, e, n, mnames, None, true, None)
                    }
                } else {
                    xal_unit_uses_pre_macros_loop(s, e, n, mnames, None, has_thr, (if al_truthy(&(any_hit)) { any_hit } else { mhit }))
                }
            }
        }
    }
}

/// Return true if `src` may reference any macro in `mnames` (nil `mnames` forces conservative true).
// local
fn xal_unit_uses_pre_macros_p(src: Val, mnames: Val) -> bool {
    if (mnames.is_none() || src.is_none()) {
        true
    } else {
        let n = src.len();
        xal_unit_uses_pre_macros_loop(src, xal_skip_shebang(src, n), n, mnames, None, None, None)
    }
}

/// Probe HMAC-authenticated .xme expanded units (keyed narrowly on imported module sigs + macro items, using the
/// header-only prelude `hdr-ctx` for provably macro-free units to avoid JIT-compiling unused prelude macros) and enqueue parallel 'mexp' jobs for misses.
// !caps: (!fs-ro !try)
pub fn xal_xme_collect_loop_ex(fstats: XalVeclist, src_shas: XalStrlist, srcs: XalStrlist, pmset: Val, pre_path: String, pre_sha: String, pre_parts: Vec<Val>, hdr_ctx: Val, comp_key: String, cache_dir: String, compiler_bin: String, secret: String, queued: XalStrset, jobs_rev: XalVeclist, entries_rev: Vec<Val>, need_hdr: bool) -> Val {
    if fstats.is_none() {
        (reverse(jobs_rev), reverse(entries_rev), need_hdr)
    } else {
        let fs = head(fstats);
        let idx = al_at(fs, 0);
        let p = al_at(fs, 1);
        let sz = al_at(fs, 2);
        let h16 = al_at(fs, 4);
        let src_sha = head(src_shas);
        let src = head(srcs);
        if (!(al_truthy(&(xal_unit_needs_mexp_p(src, pmset))))) {
            xal_xme_collect_loop_ex(tail(fstats), tail(src_shas), tail(srcs), pmset, pre_path, pre_sha, pre_parts, hdr_ctx, comp_key, cache_dir, compiler_bin, secret, queued, jobs_rev, cons(cons(None, fs), entries_rev), need_hdr)
        } else {
            let (u_types_sha, u_mods_sha) = xal_unit_narrow_pre_shas(src, pre_parts);
            let use_hdr = ((!hdr_ctx.is_none()) && (!(al_truthy(&(xal_unit_uses_pre_macros_p(src, al_at(hdr_ctx, 2)))))));
            let eff_mac_sha = (if al_truthy(&(use_hdr)) { "nomac" } else { al_at(pre_parts, 3) });
            let eff_pre_path = (if al_truthy(&(use_hdr)) { al_at(hdr_ctx, 0) } else { pre_path });
            let eff_pre_sha = (if al_truthy(&(use_hdr)) { al_at(hdr_ctx, 1) } else { pre_sha });
            let xp = xal_xme_path_narrow(cache_dir, comp_key, idx, src_sha, u_types_sha, eff_mac_sha, u_mods_sha);
            let need = ((!queued.contains_key(xp)) && (!(al_truthy(&(xal_authentic_p(secret, xp))))));
            let queued2 = (if al_truthy(&(need)) { map_put(queued, xp, true) } else { queued });
            let jobs2 = if al_truthy(&(need)) {
                cons(
                    vec![
                        sym("mexp"),
                        compiler_bin,
                        p,
                        eff_pre_path,
                        vec![cache_dir, idx, h16, src_sha, eff_pre_sha, comp_key],
                        xp,
                        sz,
                        secret
                    ],
                    jobs_rev
                )
            } else {
                jobs_rev
            };
            xal_xme_collect_loop_ex(tail(fstats), tail(src_shas), tail(srcs), pmset, pre_path, pre_sha, pre_parts, hdr_ctx, comp_key, cache_dir, compiler_bin, secret, queued2, jobs2, cons(cons(true, xp), entries_rev), if al_truthy(&(need_hdr)) {
                need_hdr
            } else {
                (if al_truthy(&(need)) { use_hdr } else { None })
            })
        }
    }
}

/// Probe HMAC-authenticated .xme expanded units (compatibility wrapper without header-only prelude fast path).
// !caps: (!fs-ro !try)
pub fn xal_xme_collect_loop(fstats: XalVeclist, src_shas: XalStrlist, srcs: XalStrlist, pmset: Val, pre_path: String, pre_sha: String, pre_parts: Vec<Val>, comp_key: String, cache_dir: String, compiler_bin: String, secret: String, queued: XalStrset, jobs_rev: XalVeclist, entries_rev: Vec<Val>) -> Val {
    let (jobs, entries, _nh) = xal_xme_collect_loop_ex(fstats, src_shas, srcs, pmset, pre_path, pre_sha, pre_parts, None, comp_key, cache_dir, compiler_bin, secret, queued, jobs_rev, entries_rev, None);
    (jobs, entries)
}

/// Authenticate and hash cached .xme expanded units while collecting per-unit wave-defined macro and unqualified
/// import owners from each authenticated `.xme` header and passing skipped no-op unit fstats through directly.
// !caps: (!fs-ro !try)
pub fn xal_xme_load_fstats(entries: Vec<Val>, secret: String, idx: i64, paths_rev: XalStrlist, fstats_rev: XalVeclist, mowners: HashMap<String, i64>, iowners: HashMap<String, i64>) -> Val {
    if entries.is_none() {
        (reverse(paths_rev), reverse(fstats_rev), mowners, iowners, None)
    } else {
        let ent = head(entries);
        if head(ent).is_none() {
            let fs = tail(ent);
            xal_xme_load_fstats(tail(entries), secret, al_wrap((idx + 1)), cons(al_at(fs, 1), paths_rev), cons(fs, fstats_rev), mowners, iowners)
        } else {
            let xp = tail(ent);
            let txt = xal_read_authentic(secret, xp);
            if txt.is_none() {
                (None, None, HashMap::new(), HashMap::new(), concat("Cannot read cached macro expansion: ", xp))
            } else {
                let meta = xal_parse_xme_meta(txt);
                if meta.is_none() {
                    (None, None, HashMap::new(), HashMap::new(), concat("Malformed cached macro expansion metadata: ", xp))
                } else {
                    xal_xme_load_fstats(tail(entries), secret, al_wrap((idx + 1)), cons(xp, paths_rev), cons(vec![idx, xp, txt.len(), 0, xal_hash16(txt)], fstats_rev), xal_put_owner(head(meta), idx, mowners), xal_put_owner(tail(meta), idx, iowners))
                }
            }
        }
    }
}

/// Compute the per-unit prelude slice cache path (`xpu_<sha256>.xpu`), mixing unit index only when `defmacro` may appear.
pub fn xal_upre_path(cache_dir: String, comp_key: String, idx: i64, src_sha: String, may_mac: bool) -> String {
    let parts = if al_truthy(&(may_mac)) {
        vec![comp_key, "xpu4", idx.to_string(), src_sha]
    } else {
        vec![comp_key, "xpu4", src_sha]
    };
    xal_path_join(cache_dir, concat("xpu_", xal_sha256_multi_hex(parts), ".xpu"))
}

/// Validate and parse one cached `(xao-unit-pre types mods has-exp self-items need-full pub-defs ext-refs)` record.
// !caps: !try
pub fn xal_parse_upre(txt: String) -> Val {
    let r = try_parse_lisp(txt);
    if (al_eq(al_at(r, 0), sym("ok")) && pairp(al_at(r, 1)) && (tail(al_at(r, 1))).is_none()) {
        let f = head(al_at(r, 1));
        if (pairp(f) &&
            al_truthy(&(xal_xif_proper_list_p(f))) &&
            (xal_list_len(f) == 8) &&
            symbolp(head(f)) &&
            (string_downcase(head(f).to_string()) == "xao-unit-pre")) {
            f
        } else {
            None
        }
    } else {
        None
    }
}

/// Clean up temporary files created by a failed or aborted `'upre` job.
// !caps: !fs
pub fn xal_cleanup_upre_tmps(job: Vec<Val>, ts: String) -> Val {
    let meta = al_at(job, 4);
    let cdir = al_at(meta, 0);
    let idx = al_at(meta, 1);
    let suffix = concat("p", idx.to_string(), "_", ts, ".aln");
    sys_unlink(xal_path_join(cdir, concat(".tmp_upresrc_", suffix)));
    sys_unlink(xal_path_join(cdir, concat(".tmp_upreout_", suffix)));
    xal_cleanup_atomic_tmps(al_at(job, 5), concat("upre", idx.to_string()), ts)
}

/// Execute a `'upre` job: verify source, run `xa-xao-unit-prelude-slice`, validate, and HMAC-cache `.xpu`.
// !caps: (!io !fs !exec)
pub fn xal_exec_upre_job_nt(job: Vec<Val>, ts: String) -> Val {
    let comp = al_at(job, 1);
    let src_path = al_at(job, 2);
    let meta = al_at(job, 4);
    let out = al_at(job, 5);
    let secret = al_at(job, 7);
    let cdir = al_at(meta, 0);
    let idx = al_at(meta, 1);
    let src_h16 = al_at(meta, 2);
    let src_sha = al_at(meta, 3);
    let source = xal_read_matching_source_notry(src_path, src_h16);
    let suffix = concat("p", idx.to_string(), "_", ts, ".aln");
    let src_tmp = xal_path_join(cdir, concat(".tmp_upresrc_", suffix));
    let out_tmp = xal_path_join(cdir, concat(".tmp_upreout_", suffix));
    if (source.is_none() || (!(xal_sha256_hex(source) == src_sha))) {
        concat("Source changed during XAO build: ", src_path)
    } else {
        bytes_write_file(source, src_tmp, 420);
        let res = sys_exec(
            vec![
                comp,
                "--call",
                "xa-xao-unit-prelude-slice",
                "--aln-file-arg",
                src_tmp,
                "--arg",
                idx.to_string(),
                "--format-program",
                "--out",
                out_tmp
            ],
            ""
        );
        let rc = head(res);
        sys_unlink(src_tmp);
        if (!(rc == 0)) {
            sys_unlink(out_tmp);
            if al_truthy(&(xal_xao6_missing_err_p(head(tail(res)), nth(2, res)))) {
                "__xal_upre_unsupported__"
            } else {
                bytes_concat(
                    vec![
                        "Compiler failed for ",
                        src_path,
                        " (prelude slice, rc=",
                        rc.to_string(),
                        "):\nstdout: ",
                        xal_tail_str(head(tail(res)), 800),
                        "\nstderr: ",
                        xal_tail_str(nth(2, res), 800)
                    ]
                )
            }
        } else {
            let st = sys_stat(out_tmp);
            if (st.is_none() || (head(st) <= 0)) {
                sys_unlink(out_tmp);
                concat("Compiler produced empty prelude slice for ", src_path)
            } else {
                let txt = read_file(out_tmp);
                sys_unlink(out_tmp);
                if xal_parse_upre(txt).is_none() {
                    concat("Compiler produced malformed prelude slice for ", src_path)
                } else if al_truthy(&(xal_atomic_write_auth_ts(secret, txt, out, 420, concat("upre", idx.to_string()), ts))) {
                    None
                } else {
                    concat("Failed writing prelude slice for ", src_path)
                }
            }
        }
    }
}

/// Probe cached per-unit `.xpu` slices and queue parallel `'upre` jobs for misses.
// !caps: (!fs-ro !try)
pub fn xal_upre_collect_loop(fstats: XalVeclist, src_shas: XalStrlist, srcs: XalStrlist, comp_key: String, cache_dir: String, compiler_bin: String, secret: String, queued: XalStrset, jobs_rev: XalVeclist, entries_rev: Vec<Val>) -> Val {
    if fstats.is_none() {
        (reverse(jobs_rev), reverse(entries_rev))
    } else {
        let fs = head(fstats);
        let idx = al_at(fs, 0);
        let p = al_at(fs, 1);
        let sz = al_at(fs, 2);
        let h16 = al_at(fs, 4);
        let src_sha = head(src_shas);
        let src = head(srcs);
        let xp = xal_upre_path(cache_dir, comp_key, idx, src_sha, xal_may_have_defmacro_p(src));
        let hit = xal_read_authentic(secret, xp);
        if al_truthy(&(hit)) {
            xal_upre_collect_loop(tail(fstats), tail(src_shas), tail(srcs), comp_key, cache_dir, compiler_bin, secret, queued, jobs_rev, cons(cons(sym("hit"), hit), entries_rev))
        } else {
            let need = (!queued.contains_key(xp));
            let queued2 = (if al_truthy(&(need)) { map_put(queued, xp, true) } else { queued });
            let jobs2 = if al_truthy(&(need)) {
                cons(
                    vec![sym("upre"), compiler_bin, p, None, vec![cache_dir, idx, h16, src_sha], xp, sz, secret],
                    jobs_rev
                )
            } else {
                jobs_rev
            };
            xal_upre_collect_loop(tail(fstats), tail(src_shas), tail(srcs), comp_key, cache_dir, compiler_bin, secret, queued2, jobs2, cons(cons(sym("miss"), xp), entries_rev))
        }
    }
}

/// Merge `(name arity)` type pairs into `tmap` (last definition wins, matching `xa-xao-prescan-types`).
pub fn xal_upre_merge_types(ts: Val, tmap: Val) -> Val {
    if (!pairp(ts)) {
        tmap
    } else {
        let e = head(ts);
        let nm = (if (pairp(e) && stringp(head(e))) { string_downcase(head(e)) } else { "" });
        xal_upre_merge_types(tail(ts), (if (nm.len() == 0) { tmap } else { map_put(tmap, nm, e) }))
    }
}

/// Convert a merged type-entry map into a deterministically sorted list of `(name arity)` pairs.
pub fn xal_upre_types_list(ks: XalStrlist, tmap: Val, acc: Val) -> Val {
    if ks.is_none() {
        reverse(acc)
    } else {
        xal_upre_types_list(tail(ks), tmap, cons(tmap.get(head(ks)), acc))
    }
}

/// Insert a list of lowercase symbol names into a set map.
pub fn xal_upre_put_strs(xs: Val, acc: Val) -> Val {
    if (!pairp(xs)) {
        acc
    } else {
        xal_upre_put_strs(tail(xs), (if stringp(head(xs)) { map_put(acc, string_downcase(head(xs)), true) } else { acc }))
    }
}

/// Insert qualified `mname/exp` names for each module's export list into `pub-set`.
pub fn xal_upre_put_mod_pubs(ms: Val, pub_set: Val) -> Val {
    if (!pairp(ms)) {
        pub_set
    } else {
        let e = head(ms);
        let mnm = (if (pairp(e) && stringp(head(e))) { string_downcase(head(e)) } else { "" });
        let exps = (if (pairp(e) && pairp(tail(e))) { head(tail(e)) } else { None });
        xal_upre_put_mod_pubs(tail(ms), (if (mnm.len() == 0) { pub_set } else { xal_upre_put_mod_exps(mnm, exps, pub_set) }))
    }
}

/// Insert `mnm/exp` and `@t:mnm/exp` entries for one module's export list into `pub-set`.
pub fn xal_upre_put_mod_exps(mnm: String, exps: Val, pub_set: Val) -> Val {
    if (!pairp(exps)) {
        pub_set
    } else {
        xal_upre_put_mod_exps(mnm, tail(exps), if stringp(head(exps)) {
            {
                let q = concat(mnm, "/", string_downcase(head(exps)));
                map_put(map_put(pub_set, q, true), concat("@t:", q), true)
            }
        } else {
            pub_set
        })
    }
}

/// Return true if any external macro reference in `refs` matches a public definition in `pub-set`.
pub fn xal_upre_refs_hit_pub_p(refs: XalStrlist, pub_set: Val) -> bool {
    if refs.is_none() {
        None
    } else if pub_set.contains_key(head(refs)) {
        true
    } else {
        xal_upre_refs_hit_pub_p(tail(refs), pub_set)
    }
}

/// Merge `(mname exps typs nullaries macs)` entries from one unit slice, rejecting duplicate module names.
pub fn xal_upre_merge_mods(ms: Val, seen: Val, acc_rev: Val) -> Val {
    if (!pairp(ms)) {
        (seen, acc_rev, None)
    } else {
        let e = head(ms);
        let nm = (if (pairp(e) && stringp(head(e))) { string_downcase(head(e)) } else { "" });
        if (nm.len() == 0) {
            xal_upre_merge_mods(tail(ms), seen, acc_rev)
        } else if seen.contains_key(nm) {
            (seen, acc_rev, concat("Module error: duplicate module ", nm))
        } else {
            xal_upre_merge_mods(tail(ms), map_put(seen, nm, true), cons(e, acc_rev))
        }
    }
}

/// Merge self-contained `xao-pre-item`/`xao-pre-alias` items, flagging duplicate exported macro names as `dup-p`.
pub fn xal_upre_merge_items(items: Val, mseen: Val, acc_rev: Val, dup_p: Val) -> Val {
    if (!pairp(items)) {
        (mseen, acc_rev, dup_p)
    } else {
        let it = head(items);
        let is_mac = if pairp(it) {
            if symbolp(head(it)) {
                if (string_downcase(head(it).to_string()) == "xao-pre-item") {
                    if pairp(tail(it)) {
                        if pairp(tail(tail(it))) {
                            {
                                let fm = nth(2, it);
                                (
                                    pairp(fm) &&
                                    (
                                        symbolp(head(fm)) &&
                                        (
                                            (string_downcase(head(fm).to_string()) == "defmacro") &&
                                            (pairp(tail(fm)) && symbolp(nth(1, fm)))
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
            } else {
                None
            }
        } else {
            None
        };
        let mnm = (if al_truthy(&(is_mac)) { string_downcase((nth(1, nth(2, it))).to_string()) } else { "" });
        if (al_truthy(&(is_mac)) && mseen.contains_key(mnm)) {
            xal_upre_merge_items(tail(items), mseen, cons(it, acc_rev), true)
        } else {
            xal_upre_merge_items(tail(items), (if al_truthy(&(is_mac)) { map_put(mseen, mnm, true) } else { mseen }), cons(it, acc_rev), dup_p)
        }
    }
}

/// Format a list of S-expressions separated by newlines.
pub fn xal_format_sexp_lines(xs: Val, acc: Val) -> String {
    if xs.is_none() {
        bytes_concat(reverse(acc))
    } else {
        xal_format_sexp_lines(tail(xs), cons("\n", cons(format_sexp(head(xs)), acc)))
    }
}

/// Load and merge all cached `.xpu` slices; returns `(values status pre-txt err upres-info)` where `upres-info` is
/// `#(upres-list types-list mods-list)` when `status` is `'full`, else nil.
// local
// !caps: (!fs-ro !try)
fn xal_upre_load_merge_ex(entries: Val, secret: Val, tmap: Val, mseen: Val, mods_rev: Val, macseen: Val, items_rev: Val, pub_set: Val, ext_set: Val, has_exp: Val, need_full: Val, upres_rev: Val) -> Val {
    if entries.is_none() {
        let types_list = if (tmap.len() == 0) {
            None
        } else {
            xal_upre_types_list(xal_sort_str_list(map_keys(tmap)), tmap, None)
        };
        let mods_list = reverse(mods_rev);
        let hit_pub = xal_upre_refs_hit_pub_p(map_keys(ext_set), pub_set);
        if (al_truthy(&(need_full)) || al_truthy(&(hit_pub))) {
            (sym("full"), "", None, vec![reverse(upres_rev), types_list, mods_list])
        } else if (!al_truthy(&(has_exp))) {
            let i1 = (if mods_list.is_none() { None } else { vec![vec![sym("xao-pre-mods"), mods_list]] });
            let i2 = (if types_list.is_none() { i1 } else { cons(vec![sym("xao-pre-types"), types_list], i1) });
            if i2.is_none() {
                (sym("empty"), "", None, None)
            } else {
                (sym("priv-only"), xal_format_sexp_lines(i2, None), None, None)
            }
        } else {
            let i0 = reverse(items_rev);
            let i1 = (if mods_list.is_none() { i0 } else { cons(vec![sym("xao-pre-mods"), mods_list], i0) });
            let i2 = (if types_list.is_none() { i1 } else { cons(vec![sym("xao-pre-types"), types_list], i1) });
            (sym("ok"), xal_format_sexp_lines(i2, None), None, None)
        }
    } else {
        let ent = head(entries);
        let txt = (if al_eq(head(ent), sym("hit")) { tail(ent) } else { xal_read_authentic(secret, tail(ent)) });
        if txt.is_none() {
            (sym("full"), "", concat("Cannot read cached prelude slice: ", (if al_eq(head(ent), sym("hit")) { "<hit>" } else { tail(ent) })), None)
        } else {
            let f = xal_parse_upre(txt);
            if f.is_none() {
                (sym("full"), "", "Malformed cached prelude slice", None)
            } else {
                let tmap2 = xal_upre_merge_types(nth(1, f), tmap);
                let (mseen2, mods2, merr) = xal_upre_merge_mods(nth(2, f), mseen, mods_rev);
                if al_truthy(&(merr)) {
                    (sym("full"), "", merr, None)
                } else {
                    let (macseen2, items2, dup_p) = xal_upre_merge_items(nth(4, f), macseen, items_rev, None);
                    let pub2 = xal_upre_put_mod_pubs(nth(2, f), xal_upre_put_strs(nth(6, f), pub_set));
                    let ext2 = xal_upre_put_strs(nth(7, f), ext_set);
                    xal_upre_load_merge_ex(tail(entries), secret, tmap2, mseen2, mods2, macseen2, items2, pub2, ext2, (if al_truthy(&(has_exp)) { has_exp } else { (!((nth(3, f)).is_none())) }), if al_truthy(&(need_full)) {
                        need_full
                    } else {
                        (if (!((nth(5, f)).is_none())) { true } else { dup_p })
                    }, cons(f, upres_rev))
                }
            }
        }
    }
}

/// Insert a lowercased token (plus `@t:` and slash-split components for `mod/sym`) into `tok-set`.
// local
fn xal_pre_add_tok(tok: String, tok_set: XalStrset) -> XalStrset {
    let low = string_downcase(tok);
    let s1 = map_put(map_put(tok_set, low, true), concat("@t:", low), true);
    let sl = string_find(low, "/", 0);
    if ((sl > 0) && (al_wrap((sl + 1)) < low.len())) {
        let mod_ = (&low[0..sl] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
        let mem = (&low[al_wrap((sl + 1))..low.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
        map_put(map_put(map_put(s1, mod_, true), mem, true), concat("@t:", mem), true)
    } else {
        s1
    }
}

/// Linearly scan all symbol tokens in Alien source `s` (skipping comments and string literals) into `tok-set`.
// local
fn xal_pre_scan_toks(s: String, i: i64, n: i64, tok_set: XalStrset) -> XalStrset {
    if (i >= n) {
        tok_set
    } else {
        let c = al_at(s, i);
        if al_truthy(&(xal_is_lisp_ws(c))) {
            xal_pre_scan_toks(s, bytes_skip_ws(s, i), n, tok_set)
        } else if (c == 59) {
            let nl = bytes_find_byte(s, al_wrap((i + 1)), 10);
            if (nl < 0) {
                tok_set
            } else {
                xal_pre_scan_toks(s, al_wrap((nl + 1)), n, tok_set)
            }
        } else if (c == 34) {
            xal_pre_scan_toks(s, xal_skip_lisp_str(s, al_wrap((i + 1)), n), n, tok_set)
        } else if (c == 124) {
            let e = xal_skip_bar_sym(s, al_wrap((i + 1)), n);
            let raw = (&s[i..e] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
            let nm = xal_bar_name(raw);
            xal_pre_scan_toks(s, e, n, (if (nm.len() > 0) { xal_pre_add_tok(nm, tok_set) } else { tok_set }))
        } else if ((c == 44) && (al_wrap((i + 1)) < n) && (al_at(s, al_wrap((i + 1))) == 64)) {
            xal_pre_scan_toks(s, al_wrap((i + 2)), n, tok_set)
        } else if al_truthy(&(xal_is_lisp_delim(c))) {
            xal_pre_scan_toks(s, al_wrap((i + 1)), n, tok_set)
        } else {
            let (e, has_up) = xal_scan_lisp_atom(s, i, n, None);
            let tok = (&s[i..e] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
            xal_pre_scan_toks(s, e, n, if (tok.len() > 0) {
                xal_pre_add_tok((if al_truthy(&(has_up)) { string_downcase(tok) } else { tok }), tok_set)
            } else {
                tok_set
            })
        }
    }
}

/// Return true if any symbol in AST worklist `stk` equals `target` (case-insensitively).
// local
fn xal_pre_ast_has_sym_p(stk: Vec<Val>, target: String) -> bool {
    if stk.is_none() {
        None
    } else {
        let x = head(stk);
        let rem = tail(stk);
        if (symbolp(x) && (!x.is_none()) && (string_downcase(x.to_string()) == target)) {
            true
        } else if pairp(x) {
            xal_pre_ast_has_sym_p(cons(head(x), cons(tail(x), rem)), target)
        } else if vecp(x) {
            xal_pre_ast_has_sym_p(xal_pre_push_vec(x, 0, x.len(), rem), target)
        } else {
            xal_pre_ast_has_sym_p(rem, target)
        }
    }
}

/// Push vector elements onto an iterative AST worklist.
// local
fn xal_pre_push_vec(v: Vec<Val>, i: i64, n: i64, stk: Vec<Val>) -> Vec<Val> {
    if (i >= n) {
        stk
    } else {
        xal_pre_push_vec(v, al_wrap((i + 1)), n, cons(al_at(v, i), stk))
    }
}

/// Collect exported names of a `(module ...)` body from its `(export ...)` clauses (`'*` sentinel if wildcard).
// local
fn xal_pre_mod_exp_set(body: Val, acc: Val) -> Val {
    if (!pairp(body)) {
        acc
    } else {
        let f = head(body);
        if (pairp(f) && symbolp(head(f)) && (string_downcase(head(f).to_string()) == "export")) {
            let syms = tail(f);
            if (pairp(syms) && symbolp(head(syms)) && (head(syms).to_string() == "*")) {
                sym("star")
            } else {
                xal_pre_mod_exp_set(tail(body), xal_pre_put_syms(syms, acc))
            }
        } else {
            xal_pre_mod_exp_set(tail(body), acc)
        }
    }
}

/// Insert lowercased symbols from `syms` into `acc`.
// local
fn xal_pre_put_syms(syms: Val, acc: Val) -> Val {
    if (!pairp(syms)) {
        acc
    } else {
        let s = head(syms);
        xal_pre_put_syms(tail(syms), if (symbolp(s) && (!s.is_none())) {
            map_put(acc, string_downcase(s.to_string()), true)
        } else {
            acc
        })
    }
}

/// Push elements of proper or dotted list `xs` onto AST worklist `stk` without treating list tails as call heads.
// local
fn xal_pre_push_list(xs: Val, stk: Vec<Val>) -> Vec<Val> {
    if xs.is_none() {
        stk
    } else if pairp(xs) {
        xal_pre_push_list(tail(xs), cons(head(xs), stk))
    } else {
        cons(xs, stk)
    }
}

/// True when lowercased call head `hn` can dynamically synthesize symbols from strings at macro-expand time.
// local
fn xal_pre_dyn_sym_fn_p(hn: String) -> bool {
    (
        (hn == "sym") ||
        ((hn == "string-to-symbol") || ((hn == "parse-lisp") || (hn == "try-parse-lisp")))
    )
}

/// Return true if AST worklist `stk` calls `sym`/`string-to-symbol`/`parse-lisp`/`try-parse-lisp`
/// (or passes any of them to `apply`/`funcall`), ignoring `sym` in type positions like `((name sym))` or `(list sym)`.
// local
fn xal_pre_ast_calls_sym_p(stk: Vec<Val>) -> bool {
    if stk.is_none() {
        None
    } else {
        let x = head(stk);
        let rem = tail(stk);
        if pairp(x) {
            let hd = head(x);
            if (symbolp(hd) && (!hd.is_none())) {
                let hn = string_downcase(hd.to_string());
                if al_truthy(&(xal_pre_dyn_sym_fn_p(hn))) {
                    true
                } else if ((hn == "funcall") || (hn == "apply")) {
                    if (pairp(tail(x)) &&
                        symbolp(head(tail(x))) &&
                        (!head(tail(x)).is_none()) &&
                        al_truthy(&(xal_pre_dyn_sym_fn_p(string_downcase(head(tail(x)).to_string()))))) {
                        true
                    } else {
                        xal_pre_ast_calls_sym_p(xal_pre_push_list(tail(x), rem))
                    }
                } else {
                    xal_pre_ast_calls_sym_p(xal_pre_push_list(tail(x), rem))
                }
            } else {
                xal_pre_ast_calls_sym_p(cons(hd, xal_pre_push_list(tail(x), rem)))
            }
        } else if vecp(x) {
            xal_pre_ast_calls_sym_p(xal_pre_push_vec(x, 0, x.len(), rem))
        } else {
            xal_pre_ast_calls_sym_p(rem)
        }
    }
}

/// Verify a macro-bearing unit has no macro-generating `defmacro` and track `(has-priv . has-sym)` across top-level & `(module ...)` forms.
// local
fn xal_pre_forms_safe_p(forms: Val, exp_set: Val, in_mod: bool, has_priv: bool, has_sym: bool) -> (bool, (bool, bool)) {
    if (!pairp(forms)) {
        cons((!(al_truthy(&(has_priv)) && al_truthy(&(has_sym)))), cons(has_priv, has_sym))
    } else {
        let f = head(forms);
        if (!(pairp(f) && symbolp(head(f)))) {
            xal_pre_forms_safe_p(tail(forms), exp_set, in_mod, has_priv, (if al_truthy(&(has_sym)) { has_sym } else { xal_pre_ast_calls_sym_p(vec![f]) }))
        } else {
            let hn = string_downcase(head(f).to_string());
            if ((hn == "module") && pairp(tail(f))) {
                let es = xal_pre_mod_exp_set(tail(tail(f)), HashMap::new());
                let sub = xal_pre_forms_safe_p(tail(tail(f)), es, true, None, None);
                let hp2 = (if al_truthy(&(has_priv)) { has_priv } else { head(tail(sub)) });
                let hs2 = (if al_truthy(&(has_sym)) { has_sym } else { tail(tail(sub)) });
                if ((!al_truthy(&(head(sub)))) || (al_truthy(&(hp2)) && al_truthy(&(hs2)))) {
                    cons(None, cons(true, true))
                } else {
                    xal_pre_forms_safe_p(tail(forms), exp_set, in_mod, hp2, hs2)
                }
            } else if (hn == "defmacro") {
                let body = (if (pairp(tail(f)) && pairp(tail(tail(f)))) { tail(tail(tail(f))) } else { None });
                let mn = if (pairp(tail(f)) && symbolp(head(tail(f))) && (!head(tail(f)).is_none())) {
                    string_downcase(head(tail(f)).to_string())
                } else {
                    ""
                };
                let is_priv = if al_truthy(&(in_mod)) {
                    ((!(al_eq(exp_set, sym("star")))) && (!exp_set.contains_key(mn)))
                } else {
                    None
                };
                let hp2 = (if al_truthy(&(has_priv)) { has_priv } else { is_priv });
                let hs2 = (if al_truthy(&(has_sym)) { has_sym } else { xal_pre_ast_calls_sym_p(vec![body]) });
                if (al_truthy(&(xal_pre_ast_has_sym_p(vec![body], "defmacro"))) ||
                    (al_truthy(&(hp2)) && al_truthy(&(hs2)))) {
                    cons(None, cons(true, true))
                } else {
                    xal_pre_forms_safe_p(tail(forms), exp_set, in_mod, hp2, hs2)
                }
            } else {
                let hs2 = (if al_truthy(&(has_sym)) { has_sym } else { xal_pre_ast_calls_sym_p(vec![f]) });
                if (al_truthy(&(has_priv)) && al_truthy(&(hs2))) {
                    cons(None, cons(true, true))
                } else {
                    xal_pre_forms_safe_p(tail(forms), exp_set, in_mod, has_priv, hs2)
                }
            }
        }
    }
}

/// Classify unit source `src` for filtered prelude extraction: returns `(cons safe-p (cons has-priv has-sym))`.
// local
fn xal_unit_pre_safety(src: String) -> (bool, (bool, bool)) {
    if al_truthy(&(xal_may_have_defmacro_p(src))) {
        let pr = try_parse_lisp(src);
        if al_eq(al_at(pr, 0), sym("ok")) {
            xal_pre_forms_safe_p(al_at(pr, 1), sym("star"), None, None, None)
        } else {
            cons(None, cons(true, true))
        }
    } else {
        let low = string_downcase(src);
        if ((string_find(low, "sym", 0) < 0) && (string_find(low, "parse-lisp", 0) < 0)) {
            cons(true, cons(None, None))
        } else {
            let pr = try_parse_lisp(src);
            if al_eq(al_at(pr, 0), sym("ok")) {
                cons(true, cons(None, xal_pre_ast_calls_sym_p(al_at(pr, 1))))
            } else {
                cons(None, cons(true, true))
            }
        }
    }
}

/// True when any `(name arity)` pair in `types` matches `tok-set`.
// local
fn xal_pre_types_hit_p(ts: Val, tok_set: XalStrset) -> bool {
    if (!pairp(ts)) {
        None
    } else if (pairp(head(ts)) &&
        stringp(head(head(ts))) &&
        al_truthy(&({
            let nm = string_downcase(head(head(ts)));
            (tok_set.contains_key(nm) || tok_set.contains_key(concat("@t:", nm)))
        }))) {
        true
    } else {
        xal_pre_types_hit_p(tail(ts), tok_set)
    }
}

/// True when any module name or exported member in `mods` matches `tok-set`.
// local
fn xal_pre_mods_hit_p(ms: Val, tok_set: XalStrset) -> bool {
    if (!pairp(ms)) {
        None
    } else {
        let e = head(ms);
        let mnm = (if (pairp(e) && stringp(head(e))) { string_downcase(head(e)) } else { "" });
        let exps = (if (pairp(e) && pairp(tail(e))) { head(tail(e)) } else { None });
        if (((mnm.len() > 0) && tok_set.contains_key(mnm)) ||
            al_truthy(&(xal_pre_mod_exps_hit_p(mnm, exps, tok_set)))) {
            true
        } else {
            xal_pre_mods_hit_p(tail(ms), tok_set)
        }
    }
}

/// True when any exported symbol name in `exps` (bare or `mnm/exp`) hits `tok-set`.
// local
fn xal_pre_mod_exps_hit_p(mnm: String, exps: Val, tok_set: XalStrset) -> bool {
    if (!pairp(exps)) {
        None
    } else if (stringp(head(exps)) &&
        al_truthy(&({
            let nm = string_downcase(head(exps));
            (
                tok_set.contains_key(nm) ||
                (
                    tok_set.contains_key(concat(mnm, "/", nm)) ||
                    tok_set.contains_key(concat("@t:", mnm, "/", nm))
                )
            )
        }))) {
        true
    } else {
        xal_pre_mod_exps_hit_p(mnm, tail(exps), tok_set)
    }
}

/// True when any public definition name in `pdefs` hits `tok-set`.
// local
fn xal_pre_pdefs_hit_p(pdefs: Val, tok_set: XalStrset) -> bool {
    if (!pairp(pdefs)) {
        None
    } else if (stringp(head(pdefs)) && tok_set.contains_key(string_downcase(head(pdefs)))) {
        true
    } else {
        xal_pre_pdefs_hit_p(tail(pdefs), tok_set)
    }
}

/// True when cached `.xpu` record `u` exposes any type, module, or public definition referenced in `tok-set`.
// local
fn xal_upre_hits_toks_p(u: Val, tok_set: XalStrset) -> bool {
    al_or(
        xal_pre_types_hit_p(nth(1, u), tok_set),
        || al_or(xal_pre_mods_hit_p(nth(2, u), tok_set), || xal_pre_pdefs_hit_p(nth(6, u), tok_set))
    )
}

/// Build index map `idx -> (cons src upre)` and seed initial macro-active unit indices from verified `.xpu` slices.
// local
fn xal_pre_seed_active(srcs: XalStrlist, upres: Vec<Val>, idx: i64, umap: HashMap<i64, Val>, rset: HashMap<i64, bool>, wl: XalIntlist) -> Vec<Val> {
    if (srcs.is_none() || upres.is_none()) {
        vec![umap, rset, wl, idx]
    } else {
        let s = head(srcs);
        let u = head(upres);
        let act = (
            (!((nth(3, u)).is_none())) ||
            (pairp(nth(4, u)) || ((!((nth(5, u)).is_none())) || pairp(nth(7, u))))
        );
        let umap1 = map_put(umap, idx, cons(s, u));
        let rset1 = (if al_truthy(&(act)) { map_put(rset, idx, true) } else { rset });
        let wl1 = (if al_truthy(&(act)) { cons(idx, wl) } else { wl });
        xal_pre_seed_active(tail(srcs), tail(upres), al_wrap((idx + 1)), umap1, rset1, wl1)
    }
}

/// Add exact compiler-computed `ext-refs` from a `need-full = nil` `.xpu` slice into `tok-set`.
// local
fn xal_pre_add_ext_refs(refs: Val, tok_set: XalStrset) -> XalStrset {
    if (!pairp(refs)) {
        tok_set
    } else {
        xal_pre_add_ext_refs(tail(refs), (if stringp(head(refs)) { xal_pre_add_tok(head(refs), tok_set) } else { tok_set }))
    }
}

/// Add every symbol occurring anywhere in AST worklist `stk` (including inside quotes, matching `xa-xao-reach-all-ext` line 996) into `tok-set`.
// local
fn xal_pre_add_ast_syms(stk: Vec<Val>, tok_set: XalStrset) -> XalStrset {
    if stk.is_none() {
        tok_set
    } else {
        let x = head(stk);
        let rem = tail(stk);
        if (symbolp(x) && (!x.is_none())) {
            xal_pre_add_ast_syms(rem, xal_pre_add_tok(x.to_string(), tok_set))
        } else if pairp(x) {
            xal_pre_add_ast_syms(cons(head(x), cons(tail(x), rem)), tok_set)
        } else if vecp(x) {
            xal_pre_add_ast_syms(xal_pre_push_vec(x, 0, x.len(), rem), tok_set)
        } else {
            xal_pre_add_ast_syms(rem, tok_set)
        }
    }
}

/// Collect imported module names and all symbols inside every `(defmacro ...)` body (for cross-unit macro chains) into `tok-set`.
// local
fn xal_pre_add_form_imps_macs(forms: Val, tok_set: XalStrset) -> XalStrset {
    if (!pairp(forms)) {
        tok_set
    } else {
        let f = head(forms);
        if (pairp(f) && symbolp(head(f)) && pairp(tail(f))) {
            let hn = string_downcase(head(f).to_string());
            if ((hn == "import") && symbolp(head(tail(f))) && (!head(tail(f)).is_none())) {
                xal_pre_add_form_imps_macs(tail(forms), map_put(tok_set, string_downcase(head(tail(f)).to_string()), true))
            } else if (hn == "module") {
                xal_pre_add_form_imps_macs(tail(forms), xal_pre_add_form_imps_macs(tail(tail(f)), tok_set))
            } else if ((hn == "defmacro") && pairp(tail(tail(f)))) {
                xal_pre_add_form_imps_macs(tail(forms), xal_pre_add_ast_syms(vec![tail(tail(tail(f)))], tok_set))
            } else {
                xal_pre_add_form_imps_macs(tail(forms), tok_set)
            }
        } else {
            xal_pre_add_form_imps_macs(tail(forms), tok_set)
        }
    }
}

/// Collect `(import <mod> ...)` names and `defmacro` body symbols of `s` into `tok-set`.
// local
fn xal_pre_add_src_imps(s: String, tok_set: XalStrset) -> XalStrset {
    let pr = try_parse_lisp(s);
    if al_eq(al_at(pr, 0), sym("ok")) {
        xal_pre_add_form_imps_macs(al_at(pr, 1), tok_set)
    } else {
        tok_set
    }
}

/// Scan tokens of every unit index in `wl` into `tok-set` and check cross-unit filtered-prelude safety `(has-priv, has-sym)`.
/// Units with a complete `.xpu` slice (`need-full = nil`) contribute their exact compiler-computed `ext-refs`
/// plus their imported module names instead of blindly scanning quoted datums (e.g. HTML5 tag lists containing `'main`).
// local
fn xal_pre_scan_wl(wl: XalIntlist, umap: HashMap<i64, Val>, tok_set: XalStrset, seed_p: bool, has_priv: bool, has_sym: bool) -> Vec<Val> {
    if wl.is_none() {
        vec![true, tok_set, has_priv, has_sym]
    } else {
        let ent = umap.get(head(wl));
        let s = head(ent);
        let u = tail(ent);
        let sf = xal_unit_pre_safety(s);
        let hp2 = (if al_truthy(&(has_priv)) { has_priv } else { head(tail(sf)) });
        let hs2 = (if al_truthy(&(has_sym)) { has_sym } else { tail(tail(sf)) });
        if ((!al_truthy(&(head(sf)))) || (al_truthy(&(hp2)) && al_truthy(&(hs2)))) {
            vec![None, tok_set, true, true]
        } else {
            let ts1 = if (al_truthy(&(seed_p)) && (nth(5, u)).is_none()) {
                xal_pre_add_src_imps(s, xal_pre_add_ext_refs(nth(7, u), tok_set))
            } else {
                xal_pre_scan_toks(s, xal_skip_shebang(s, s.len()), s.len(), tok_set)
            };
            xal_pre_scan_wl(tail(wl), umap, ts1, seed_p, hp2, hs2)
        }
    }
}

/// Pull any non-`rset` unit `i..n-1` whose `.xpu` intersects `tok-set` into `rset` and `new-wl`.
// local
fn xal_pre_pull_deps(i: i64, n: i64, umap: HashMap<i64, Val>, tok_set: XalStrset, rset: HashMap<i64, bool>, new_wl: XalIntlist) -> (HashMap<i64, bool>, XalIntlist) {
    if (i >= n) {
        cons(rset, new_wl)
    } else if rset.contains_key(i) {
        xal_pre_pull_deps(al_wrap((i + 1)), n, umap, tok_set, rset, new_wl)
    } else {
        let u = tail(umap.get(i));
        if al_truthy(&(xal_upre_hits_toks_p(u, tok_set))) {
            xal_pre_pull_deps(al_wrap((i + 1)), n, umap, tok_set, map_put(rset, i, true), cons(i, new_wl))
        } else {
            xal_pre_pull_deps(al_wrap((i + 1)), n, umap, tok_set, rset, new_wl)
        }
    }
}

/// Compute the exact fixed-point syntactic token closure `rset`, or nil when all units are relevant or a macro-generator/dynamic-sym is present.
// local
fn xal_pre_closure_loop(wl: XalIntlist, n: i64, umap: HashMap<i64, Val>, tok_set: XalStrset, rset: HashMap<i64, bool>, seed_p: bool, has_priv: bool, has_sym: bool) -> Val {
    if wl.is_none() {
        if (rset.len() < n) {
            rset
        } else {
            None
        }
    } else {
        let sc = xal_pre_scan_wl(wl, umap, tok_set, seed_p, has_priv, has_sym);
        if (!(al_truthy(&(al_at(sc, 0))))) {
            None
        } else {
            let pr = xal_pre_pull_deps(0, n, umap, al_at(sc, 1), rset, None);
            xal_pre_closure_loop(tail(pr), n, umap, al_at(sc, 1), head(pr), None, al_at(sc, 2), al_at(sc, 3))
        }
    }
}

/// Skip one balanced S-expression starting at `(` at index `i`, returning index after matching `)` or -1.
// local
fn xal_pre_skip_balanced(s: String, i: i64, n: i64, depth: i64) -> i64 {
    if (i >= n) {
        -1
    } else {
        let c = al_at(s, i);
        if al_truthy(&(xal_is_lisp_ws(c))) {
            xal_pre_skip_balanced(s, bytes_skip_ws(s, i), n, depth)
        } else if (c == 59) {
            let nl = bytes_find_byte(s, al_wrap((i + 1)), 10);
            if (nl < 0) {
                -1
            } else {
                xal_pre_skip_balanced(s, al_wrap((nl + 1)), n, depth)
            }
        } else if (c == 34) {
            xal_pre_skip_balanced(s, xal_skip_lisp_str(s, al_wrap((i + 1)), n), n, depth)
        } else if (c == 124) {
            xal_pre_skip_balanced(s, xal_skip_bar_sym(s, al_wrap((i + 1)), n), n, depth)
        } else if (c == 40) {
            xal_pre_skip_balanced(s, al_wrap((i + 1)), n, al_wrap((depth + 1)))
        } else if (c == 41) {
            if (depth <= 1) {
                al_wrap((i + 1))
            } else {
                xal_pre_skip_balanced(s, al_wrap((i + 1)), n, al_wrap((depth - 1)))
            }
        } else if ((c == 44) && (al_wrap((i + 1)) < n) && (al_at(s, al_wrap((i + 1))) == 64)) {
            xal_pre_skip_balanced(s, al_wrap((i + 2)), n, depth)
        } else if al_truthy(&(xal_is_lisp_delim(c))) {
            xal_pre_skip_balanced(s, al_wrap((i + 1)), n, depth)
        } else {
            let (e, _up) = xal_scan_lisp_atom(s, i, n, None);
            xal_pre_skip_balanced(s, (if (e > i) { e } else { al_wrap((i + 1)) }), n, depth)
        }
    }
}

/// Strip leading `(xao-pre-types ...)` and `(xao-pre-mods ...)` forms from `raw-pre`, returning remaining `items0` text or nil on parse issue.
// local
fn xal_pre_strip_hdrs(s: String, i: i64, n: i64) -> Val {
    let p = bytes_skip_ws(s, i);
    if (p >= n) {
        ""
    } else if (((al_wrap((p + 15)) <= n) && al_truthy(&(string_eq_at(s, p, "(xao-pre-types ")))) ||
        ((al_wrap((p + 14)) <= n) && al_truthy(&(string_eq_at(s, p, "(xao-pre-mods "))))) {
        let end = xal_pre_skip_balanced(s, al_wrap((p + 1)), n, 1);
        if (end < 0) {
            None
        } else {
            xal_pre_strip_hdrs(s, end, n)
        }
    } else {
        (&s[p..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    }
}

/// Build filtered source list (`src_k` when `k` is in `rset`, `""` otherwise) and narrow memo key parts.
// local
fn xal_pre_filter_inputs(srcs: XalStrlist, shas: XalStrlist, idx: i64, rset: HashMap<i64, bool>, fsrcs_rev: XalStrlist, kparts_rev: XalStrlist) -> (XalStrlist, XalStrlist) {
    if srcs.is_none() {
        cons(reverse(fsrcs_rev), reverse(kparts_rev))
    } else if rset.contains_key(idx) {
        xal_pre_filter_inputs(tail(srcs), tail(shas), al_wrap((idx + 1)), rset, cons(head(srcs), fsrcs_rev), cons(concat(idx.to_string(), ":", head(shas)), kparts_rev))
    } else {
        xal_pre_filter_inputs(tail(srcs), tail(shas), al_wrap((idx + 1)), rset, cons("", fsrcs_rev), kparts_rev)
    }
}

/// Extract or reuse the filtered macro prelude memo over relevant subset `rset`, then splice full `.xpu` types/mods headers.
// local
// !caps: (!io !fs !exec !actors !try)
fn xal_prepare_macro_fstats_filtered(rset: HashMap<i64, bool>, all_types: Vec<Val>, all_mods: Vec<Val>, user_paths: XalStrlist, fstats: XalVeclist, src_shas: XalStrlist, srcs: XalStrlist, comp_key: String, cache_dir: String, compiler_bin: String, secret: String, nw: i64, ts: String) -> Val {
    let fi = xal_pre_filter_inputs(srcs, src_shas, 0, rset, None, None);
    let fsrcs = head(fi);
    let memo_path = xal_path_join(
        cache_dir,
        concat("xmq_", xal_sha256_multi_hex(cons(comp_key, cons("xmpq2", cons(xal_list_len(srcs).to_string(), tail(fi))))), ".xmq")
    );
    let memo = xal_read_authentic(secret, memo_path);
    let (raw_pre, perr) = if (!memo.is_none()) {
    (memo, None)
} else {
    {
        let (pt, err) = xal_extract_macro_prelude(fsrcs, compiler_bin, cache_dir, ts);
        if al_truthy(&(err)) {
            (None, err)
        } else {
            let mw = xa_try(
                (|| {
                    xal_atomic_write_auth_ts(secret, pt, memo_path, 420, "xmq", ts)
                })
            );
            if (al_eq(al_at(mw, 0), sym("ok")) && al_truthy(&(al_at(mw, 1)))) {
                None;
            } else {
                xal_cleanup_atomic_tmps(memo_path, "xmq", ts);
            }
            (pt, None)
        }
    }
};
    if al_truthy(&(perr)) {
        (None, None, "", HashMap::new(), HashMap::new(), perr)
    } else if (raw_pre.len() == 0) {
        xal_macro_fstats_from_prelude("", user_paths, fstats, src_shas, srcs, comp_key, cache_dir, compiler_bin, secret, nw, ts)
    } else {
        let items_txt = xal_pre_strip_hdrs(raw_pre, 0, raw_pre.len());
        if items_txt.is_none() {
            xal_prepare_macro_fstats_full(user_paths, fstats, src_shas, srcs, comp_key, cache_dir, compiler_bin, secret, nw, ts)
        } else if (items_txt.len() == 0) {
            xal_macro_fstats_from_prelude("", user_paths, fstats, src_shas, srcs, comp_key, cache_dir, compiler_bin, secret, nw, ts)
        } else {
            let t_hdr = if all_types.is_none() {
                ""
            } else {
                concat(format_sexp(vec![sym("xao-pre-types"), all_types]), "\n")
            };
            let m_hdr = if all_mods.is_none() {
                ""
            } else {
                concat(format_sexp(vec![sym("xao-pre-mods"), all_mods]), "\n")
            };
            let pre_txt = bytes_concat(vec![t_hdr, m_hdr, items_txt]);
            xal_macro_fstats_from_prelude(pre_txt, user_paths, fstats, src_shas, srcs, comp_key, cache_dir, compiler_bin, secret, nw, ts)
        }
    }
}

/// When any manifest file has a defmacro, build or assemble the prelude from cached per-unit slices (falling back to
/// filtered or whole-manifest extraction only when exported macros reference manifest-defined helpers/overrides or macro generators)
/// and expand affected units in parallel (.xme).
// !caps: (!io !fs !exec !actors !try)
pub fn xal_prepare_macro_fstats_with(user_paths: Val, fstats: Val, src_map: Val, comp_key: Val, cache_dir: Val, compiler_bin: Val, secret: Val, nw: Val) -> Val {
    let (has_mac, herr) = xal_any_has_defmacro_loop_with(fstats, src_map);
    if al_truthy(&(herr)) {
        (None, None, None, "", HashMap::new(), HashMap::new(), herr)
    } else if has_mac.is_none() {
        (user_paths, fstats, src_map, "", HashMap::new(), HashMap::new(), None)
    } else {
        let (src_shas, srcs, cerr) = xal_package_unit_srcs_loop_with(fstats, src_map, None, None);
        if al_truthy(&(cerr)) {
            (None, None, None, "", HashMap::new(), HashMap::new(), cerr)
        } else {
            let ts = sys_time_ns().to_string();
            let (ujobs, uentries) = xal_upre_collect_loop(fstats, src_shas, srcs, comp_key, cache_dir, compiler_bin, secret, HashMap::new(), None, None);
            let uerr = xal_run_compile_jobs(ujobs, nw);
            if (al_truthy(&(uerr)) && (uerr == "__xal_upre_unsupported__")) {
                let (eff_p, eff_f, pre_txt, xme_m, xme_i, err) = xal_prepare_macro_fstats_full(user_paths, fstats, src_shas, srcs, comp_key, cache_dir, compiler_bin, secret, nw, ts);
                (eff_p, eff_f, (if (pre_txt.len() == 0) { src_map } else { None }), pre_txt, xme_m, xme_i, err)
            } else if al_truthy(&(uerr)) {
                (None, None, None, "", HashMap::new(), HashMap::new(), uerr)
            } else {
                let (ust, pre_txt, merr, uinfo) = xal_upre_load_merge_ex(uentries, secret, HashMap::new(), HashMap::new(), None, HashMap::new(), None, HashMap::new(), HashMap::new(), None, None, None);
                if al_truthy(&(merr)) {
                    (None, None, None, "", HashMap::new(), HashMap::new(), merr)
                } else if al_eq(ust, sym("empty")) {
                    (user_paths, fstats, src_map, "", HashMap::new(), HashMap::new(), None)
                } else if (al_eq(ust, sym("ok")) || al_eq(ust, sym("priv-only"))) {
                    let (eff_p, eff_f, pt, xme_m, xme_i, err) = xal_macro_fstats_from_prelude(pre_txt, user_paths, fstats, src_shas, srcs, comp_key, cache_dir, compiler_bin, secret, nw, ts);
                    (eff_p, eff_f, None, pt, xme_m, xme_i, err)
                } else {
                    let seed = if al_truthy(&(uinfo)) {
                        xal_pre_seed_active(srcs, al_at(uinfo, 0), 0, HashMap::new(), HashMap::new(), None)
                    } else {
                        None
                    };
                    let rset = if al_truthy(&(seed)) {
                        xal_pre_closure_loop(al_at(seed, 2), al_at(seed, 3), al_at(seed, 0), HashMap::new(), al_at(seed, 1), true, None, None)
                    } else {
                        None
                    };
                    let (eff_p, eff_f, pt, xme_m, xme_i, err) = if al_truthy(&(rset)) {
    xal_prepare_macro_fstats_filtered(rset, al_at(uinfo, 1), al_at(uinfo, 2), user_paths, fstats, src_shas, srcs, comp_key, cache_dir, compiler_bin, secret, nw, ts)
} else {
    xal_prepare_macro_fstats_full(user_paths, fstats, src_shas, srcs, comp_key, cache_dir, compiler_bin, secret, nw, ts)
};
                    (eff_p, eff_f, (if (pt.len() == 0) { src_map } else { None }), pt, xme_m, xme_i, err)
                }
            }
        }
    }
}

/// Path of the authenticated memo of the macro prelude extracted from one exact ordered list of unit sources: the
/// extraction is a pure function of the compiler and those sources, so a plan miss over unchanged sources (warm objects)
/// skips re-parsing every unit in a compiler process.
pub fn xal_prelude_memo_path(cache_dir: String, comp_key: String, src_shas: XalStrlist) -> String {
    xal_path_join(
        cache_dir,
        concat("xmq_", xal_sha256_multi_hex(cons(comp_key, cons("xmpq1", src_shas))), ".xmq")
    )
}

/// Package the unit sources (one quoted string per unit, in manifest order) as the macro-prelude extractor's input.
pub fn xal_package_all_src(srcs: XalStrlist, acc: XalStrlist) -> String {
    if srcs.is_none() {
        bytes_concat(reverse(acc))
    } else {
        xal_package_all_src(tail(srcs), cons("\n", cons(format_sexp(head(srcs)), acc)))
    }
}

/// Run the compiler's whole-manifest macro-prelude extraction over the packaged unit sources, returning
/// (values prelude-text nil) or (values nil error).
// !caps: (!fs !exec !try)
pub fn xal_extract_macro_prelude(srcs: XalStrlist, compiler_bin: String, cache_dir: String, ts: String) -> Val {
    let all_tmp = xal_path_join(cache_dir, concat(".tmp_mall_", ts, ".aln"));
    let pre_tmp = xal_path_join(cache_dir, concat(".tmp_mpre_out_", ts, ".aln"));
    let wr = xa_try(
        (|| {
            bytes_write_file(xal_package_all_src(srcs, None), all_tmp, 420)
        })
    );
    if (!(al_eq(al_at(wr, 0), sym("ok")))) {
        sys_unlink(all_tmp);
        (None, concat("Failed writing macro prelude input: ", al_at(wr, 1)))
    } else {
        let res = sys_exec(
            vec![
                compiler_bin,
                "--call",
                "xa-xao-macro-prelude-srcs",
                "--aln-file-arg",
                all_tmp,
                "--format-program",
                "--out",
                pre_tmp
            ],
            ""
        );
        let rc = head(res);
        sys_unlink(all_tmp);
        if (!(rc == 0)) {
            sys_unlink(pre_tmp);
            (None, bytes_concat(
                vec![
                    "Compiler failed extracting manifest macro prelude (rc=",
                    rc.to_string(),
                    "):\nstdout: ",
                    xal_tail_str(head(tail(res)), 800),
                    "\nstderr: ",
                    xal_tail_str(nth(2, res), 800)
                ]
            ))
        } else {
            let st = sys_stat(pre_tmp);
            if (st.is_none() || (head(st) < 0)) {
                sys_unlink(pre_tmp);
                (None, "Compiler produced no macro prelude output")
            } else {
                let rd = if (head(st) == 0) {
                    vec![sym("ok"), ""]
                } else {
                    xa_try(
                        (|| {
                            read_file(pre_tmp)
                        })
                    )
                };
                sys_unlink(pre_tmp);
                if (!(al_eq(al_at(rd, 0), sym("ok")))) {
                    (None, concat("Failed reading macro prelude output: ", al_at(rd, 1)))
                } else if (!(al_eq(al_at(try_parse_lisp(al_at(rd, 1)), 0), sym("ok")))) {
                    (None, "Compiler produced malformed manifest macro prelude")
                } else {
                    (al_at(rd, 1), None)
                }
            }
        }
    }
}

/// Cache the extracted prelude (.xmp) and expand only the units that use its macros (.xme), in parallel, using narrow per-unit keys.
// !caps: (!io !fs !exec !actors !try)
pub fn xal_macro_fstats_from_prelude(pre_txt: String, user_paths: XalStrlist, fstats: XalVeclist, src_shas: XalStrlist, srcs: XalStrlist, comp_key: String, cache_dir: String, compiler_bin: String, secret: String, nw: i64, ts: String) -> Val {
    if (pre_txt.len() == 0) {
        (user_paths, fstats, "", HashMap::new(), HashMap::new(), None)
    } else {
        let pre_sha = xal_sha256_multi_hex(vec![comp_key, "xmac2", pre_txt]);
        let pre_path = xal_path_join(cache_dir, concat("xmp_", pre_sha, ".xmp"));
        let existing_pre = xal_read_authentic(secret, pre_path);
        let pre_res = if ((!existing_pre.is_none()) && (existing_pre == pre_txt)) {
            vec![sym("ok"), true]
        } else {
            xa_try(
                (|| {
                    xal_atomic_write_auth_ts(secret, pre_txt, pre_path, 420, "xmp", ts)
                })
            )
        };
        if (!(al_eq(al_at(pre_res, 0), sym("ok")))) {
            xal_cleanup_atomic_tmps(pre_path, "xmp", ts);
            (None, None, "", HashMap::new(), HashMap::new(), concat("Failed writing macro prelude cache: ", pre_path, " (", al_at(pre_res, 1), ")"))
        } else if (!(al_truthy(&(al_at(pre_res, 1))))) {
            (None, None, "", HashMap::new(), HashMap::new(), concat("Failed writing macro prelude cache: ", pre_path))
        } else {
            let pmset = xal_prelude_macro_names(pre_txt);
            let pre_parts = xal_split_prelude(pre_txt, pre_sha);
            let hinfo = xal_pre_hdr_info(pre_txt);
            let hdr_ctx = if hinfo.is_none() {
                None
            } else {
                {
                    let htxt = al_at(hinfo, 0);
                    let hsha = xal_sha256_multi_hex(vec![comp_key, "xmac2", htxt]);
                    let hpath = xal_path_join(cache_dir, concat("xmp_", hsha, ".xmp"));
                    vec![hpath, hsha, al_at(hinfo, 1), htxt]
                }
            };
            let (jobs, entries, need_hdr) = xal_xme_collect_loop_ex(fstats, src_shas, srcs, pmset, pre_path, pre_sha, pre_parts, hdr_ctx, comp_key, cache_dir, compiler_bin, secret, HashMap::new(), None, None, None);
            let hres = if (al_truthy(&(need_hdr)) && (!hdr_ctx.is_none())) {
                {
                    let hpath = al_at(hdr_ctx, 0);
                    let htxt = al_at(hdr_ctx, 3);
                    let ex_h = xal_read_authentic(secret, hpath);
                    if ((!ex_h.is_none()) && (ex_h == htxt)) {
                        vec![sym("ok"), true]
                    } else {
                        xa_try(
                            (|| {
                                xal_atomic_write_auth_ts(secret, htxt, hpath, 420, "xmh", ts)
                            })
                        )
                    }
                }
            } else {
                vec![sym("ok"), true]
            };
            if ((!(al_eq(al_at(hres, 0), sym("ok")))) || (!(al_truthy(&(al_at(hres, 1)))))) {
                if al_truthy(&(hdr_ctx)) {
                    xal_cleanup_atomic_tmps(al_at(hdr_ctx, 0), "xmh", ts);
                }
                (None, None, "", HashMap::new(), HashMap::new(), "Failed writing header-only macro prelude cache")
            } else {
                let jerr = xal_run_compile_jobs(jobs, nw);
                if al_truthy(&(jerr)) {
                    (None, None, "", HashMap::new(), HashMap::new(), jerr)
                } else {
                    let (eff_paths, eff_fstats, xme_m, xme_i, lerr) = xal_xme_load_fstats(entries, secret, 0, None, None, HashMap::new(), HashMap::new());
                    if al_truthy(&(lerr)) {
                        (None, None, "", HashMap::new(), HashMap::new(), lerr)
                    } else {
                        (eff_paths, eff_fstats, pre_txt, xme_m, xme_i, None)
                    }
                }
            }
        }
    }
}

/// Fallback whole-manifest prelude extraction (used only when a unit has cross-unit macro helpers/generators).
// !caps: (!io !fs !exec !actors !try)
pub fn xal_prepare_macro_fstats_full(user_paths: XalStrlist, fstats: XalVeclist, src_shas: XalStrlist, srcs: XalStrlist, comp_key: String, cache_dir: String, compiler_bin: String, secret: String, nw: i64, ts: String) -> Val {
    let memo_path = xal_prelude_memo_path(cache_dir, comp_key, src_shas);
    let memo = xal_read_authentic(secret, memo_path);
    if (!memo.is_none()) {
        xal_macro_fstats_from_prelude(memo, user_paths, fstats, src_shas, srcs, comp_key, cache_dir, compiler_bin, secret, nw, ts)
    } else {
        let (pre_txt, perr) = xal_extract_macro_prelude(srcs, compiler_bin, cache_dir, ts);
        if al_truthy(&(perr)) {
            (None, None, "", HashMap::new(), HashMap::new(), perr)
        } else {
            let mw = xa_try(
                (|| {
                    xal_atomic_write_auth_ts(secret, pre_txt, memo_path, 420, "xmq", ts)
                })
            );
            if (al_eq(al_at(mw, 0), sym("ok")) && al_truthy(&(al_at(mw, 1)))) {
                None;
            } else {
                xal_cleanup_atomic_tmps(memo_path, "xmq", ts);
            }
            xal_macro_fstats_from_prelude(pre_txt, user_paths, fstats, src_shas, srcs, comp_key, cache_dir, compiler_bin, secret, nw, ts)
        }
    }
}

/// When any manifest file has a defmacro, extract (or reuse per-unit slices) shared macro prelude (.xmp) and expand only
/// affected units in parallel (.xme).
// !caps: (!io !fs !exec !actors !try)
pub fn xal_prepare_macro_fstats(user_paths: XalStrlist, fstats: XalVeclist, comp_key: String, cache_dir: String, compiler_bin: String, secret: String, nw: i64) -> Val {
    let (eff_p, eff_f, _sm, pre_txt, xme_m, xme_i, err) = xal_prepare_macro_fstats_with(user_paths, fstats, None, comp_key, cache_dir, compiler_bin, secret, nw);
    (eff_p, eff_f, pre_txt, xme_m, xme_i, err)
}

/// Compute each unit's obj-id, externs + XIF1 slice, and content cache key, keeping authenticated hit .xao2 bytes in raws-map and queuing parallel 'user' compile jobs for misses.
// !caps: (!fs-ro !try)
pub fn xal_plan_user_objs(orig_paths: Val, paths: Val, hashes: Val, sizes: Val, sums: Val, idx: Val, compiler_bin: Val, compiler_key: Val, cache_dir: Val, secret: Val, gmap: Val, umap: Val, cmap: Val, mod_sig_map: Val, global_decls_h16: Val, ictx: Val, tgt_tag: Val, used_ids: Val, x2paths_rev: Val, jobs_rev: Val, uhits: Val, umisses: Val, raws_map: Val) -> Val {
    if paths.is_none() {
        vec![reverse(x2paths_rev), reverse(jobs_rev), uhits, umisses, raws_map]
    } else {
        let orig_path = head(orig_paths);
        let src_path = head(paths);
        let src_h16 = head(hashes);
        let src_sz = head(sizes);
        let sum_2 = head(sums);
        let base_id = concat("o", xal_hash8(orig_path), "_");
        let obj_id = (if used_ids.contains_key(base_id) { concat(base_id, idx.to_string(), "_") } else { base_id });
        let nused = map_put(used_ids, obj_id, true);
        let cbin = al_at(sum_2, 5);
        let pbin = al_at(sum_2, 10);
        let ibin = al_at(sum_2, 6);
        let xms = xal_xif_mods_for(idx, cbin, pbin, ibin, ictx);
        let xcbin = (if ((al_at(xms, 2)).len() == 0) { cbin } else { concat(cbin, al_at(xms, 2)) });
        let exts_raw = if (ibin.len() == 0) {
            xal_collect_externs_bin(xcbin, 0, xcbin.len(), gmap, umap, cmap, None)
        } else {
            {
                let self_sigs = xal_collect_tbin_set(al_at(sum_2, 4), 0, (al_at(sum_2, 4)).len(), HashMap::new());
                let em0: XalUniqanymap = xal_collect_externs_map(xcbin, 0, xcbin.len(), gmap, umap, cmap, HashMap::new());
                let em1 = xal_collect_import_externs(ibin, 0, ibin.len(), mod_sig_map, self_sigs, em0);
                xal_map_to_alist(map_keys(em1), em1, None)
            }
        };
        let selfrec = (al_at(ictx, 0)).get(idx);
        let exts = xal_sort_by_car_str(
            xal_xif_drop_self(
                xal_tgen_add_externs(exts_raw, al_at(xms, 3)),
                xal_xif_self_names(al_at(selfrec, 2), HashMap::new()),
                None
            )
        );
        let ext_bytes = concat(xal_format_externs(exts), xal_xif_items_with_pins(xal_xif_text_of(xms, xcbin, ictx), xal_xif_pin_for(ictx, idx)));
        let key_parts = if (global_decls_h16.len() == 0) {
            vec![compiler_key, "xif5", obj_id, src_h16, ext_bytes]
        } else {
            vec![compiler_key, "xif5", obj_id, src_h16, ext_bytes, global_decls_h16]
        };
        let key16 = xal_hash16_multi(key_parts);
        let raw_stem = xal_strip_ext(xal_path_basename(orig_path));
        let stem = xal_safe_stem(raw_stem, concat("eng", idx.to_string()));
        let x2path = xal_path_join(cache_dir, concat(stem, "_", key16, ".xao2"));
        let raw_hit = xal_read_authentic(secret, x2path);
        if al_truthy(&(raw_hit)) {
            xal_plan_user_objs(tail(orig_paths), tail(paths), tail(hashes), tail(sizes), tail(sums), al_wrap((idx + 1)), compiler_bin, compiler_key, cache_dir, secret, gmap, umap, cmap, mod_sig_map, global_decls_h16, ictx, tgt_tag, nused, cons(x2path, x2paths_rev), jobs_rev, al_wrap((uhits + 1)), umisses, map_put(raws_map, x2path, raw_hit))
        } else {
            let tc_mode = (if pairp(tgt_tag) { tail(tgt_tag) } else { "" });
            let real_tgt = (if pairp(tgt_tag) { head(tgt_tag) } else { tgt_tag });
            let job = vec![
                sym("user"),
                compiler_bin,
                src_path,
                obj_id,
                vec![stem, ext_bytes, cache_dir, idx, src_h16, orig_path, real_tgt, tc_mode],
                x2path,
                src_sz,
                secret
            ];
            xal_plan_user_objs(tail(orig_paths), tail(paths), tail(hashes), tail(sizes), tail(sums), al_wrap((idx + 1)), compiler_bin, compiler_key, cache_dir, secret, gmap, umap, cmap, mod_sig_map, global_decls_h16, ictx, tgt_tag, nused, cons(x2path, x2paths_rev), cons(job, jobs_rev), uhits, al_wrap((umisses + 1)), raws_map)
        }
    }
}

/// Plan all manifest user .xao2 objects using merged signatures, module index, global decl hash, and XIF1 context, returning hit raw bytes in raws-map.
// !caps: (!fs-ro !try)
pub fn xal_plan_all_objs(orig_paths: Val, paths: Val, hashes: Val, sizes: Val, sums: Val, cfg: Val, raws_map: Val) -> Val {
    let gmap = al_at(cfg, 3);
    let umap = al_at(cfg, 4);
    let cmap = al_at(cfg, 5);
    let tgt_tag = al_vec_get_or(cfg, 8, None);
    let mod_sig_map = xal_build_mod_sig_map(sums, gmap, umap, cmap);
    let gdecls = xal_collect_global_decls_h16(sums, None, None);
    let r = xal_plan_user_objs(orig_paths, paths, hashes, sizes, sums, 0, al_at(cfg, 0), al_at(cfg, 1), al_at(cfg, 2), al_at(cfg, 6), gmap, umap, cmap, mod_sig_map, gdecls, al_at(cfg, 7), tgt_tag, HashMap::new(), None, None, 0, 0, raws_map);
    (al_at(r, 0), al_at(r, 1), al_at(r, 2), al_at(r, 3), al_at(r, 4))
}

/// Convert nanoseconds to rounded tenths of a millisecond for build timing summaries.
pub fn xal_ns_to_ms10(ns: i64) -> i64 {
    al_wrap(al_div(al_wrap((ns + 50000)), 100000))
}

/// Format tenths of a millisecond as '<whole>.<frac>'.
pub fn xal_fmt_ms10(ms10: i64) -> String {
    concat((al_wrap(al_div(ms10, 10))).to_string(), ".", (al_mod(ms10, 10)).to_string())
}

/// Clean up an unused preflight staging directory when a build aborts before ELF publication.
// !caps: !exec
pub fn xal_cleanup_stage_info(stage_info: Val) -> Val {
    if (al_truthy(&(stage_info)) && al_eq(al_at(stage_info, 0), sym("stage"))) {
        xal_rm_empty_stage(al_at(stage_info, 1))
    } else {
        None
    }
}

/// Abort a build: drop the preflight staging dir (if any) and return `(values nil err)`.
// local
// !caps: !exec
fn xal_fail_staged(stage_info: Val, err: Val) -> Val {
    xal_cleanup_stage_info(stage_info);
    (None, err)
}

/// Shared load+link tail for both plan-hit fast path and full incremental build path
// !caps: (!io !fs !exec !actors !try)
pub fn xal_finish_build_staged(all_x2s: Val, verified_raws: Val, raws_map: Val, meta: Val, t_tot0: Val, scan_ns: Val, comp_ns: Val, stage_info: Val) -> Val {
    let out_elf = al_at(meta, 0);
    let manifest_path = al_at(meta, 1);
    let compiler_bin = al_at(meta, 2);
    let cache_dir = al_at(meta, 3);
    let n_user = al_at(meta, 4);
    let include_stdlib = al_at(meta, 5);
    let hits = al_at(meta, 6);
    let misses_tot = al_at(meta, 7);
    let uhits = al_at(meta, 8);
    let umisses = al_at(meta, 9);
    let rt_hit = al_at(meta, 10);
    let std_hit = al_at(meta, 11);
    let nw = al_at(meta, 12);
    let bss_size = al_at(meta, 13);
    let t_load0 = sys_time_ns();
    let eff_stage = if (al_truthy(&(stage_info)) && al_eq(al_at(stage_info, 0), sym("priv"))) {
        vec![sym("priv"), al_at(stage_info, 1), sys_time_ns().to_string()]
    } else {
        stage_info
    };
    let (loaded, lerr) = xal_load_xao2_seq_map(al_at(meta, 14), all_x2s, verified_raws, raws_map, None);
    if al_truthy(&(lerr)) {
        xal_fail_staged(stage_info, lerr)
    } else {
        let rt_obj = map_put(head(loaded), 2, true);
        let all_objs = cons(rt_obj, tail(loaded));
        let load_ns = al_wrap((sys_time_ns() - t_load0));
        let t_link0 = sys_time_ns();
        let (lstats, lkerr) = xal_link_xao_objects_staged(all_objs, out_elf, bss_size, nw, eff_stage);
        if al_truthy(&(lkerr)) {
            xal_fail_staged(stage_info, lkerr)
        } else {
            let link_ns = al_wrap((sys_time_ns() - t_link0));
            let tot_ns = al_wrap((sys_time_ns() - t_tot0));
            (vec![
                out_elf,
                manifest_path,
                compiler_bin,
                cache_dir,
                xal_list_len(all_objs),
                n_user,
                include_stdlib,
                hits,
                misses_tot,
                uhits,
                umisses,
                rt_hit,
                std_hit,
                xal_ns_to_ms10(scan_ns),
                xal_ns_to_ms10(comp_ns),
                xal_ns_to_ms10(load_ns),
                xal_ns_to_ms10(link_ns),
                xal_ns_to_ms10(tot_ns),
                al_at(lstats, 1),
                al_at(lstats, 2),
                al_at(lstats, 3),
                al_at(lstats, 5),
                al_at(lstats, 6),
                al_at(lstats, 7),
                al_at(lstats, 8)
            ], None)
        }
    }
}

/// Main incremental build entry: returns (values stats-vec err-or-nil)
/// Reap temp files orphaned by a killed link: ONLY regular, user-owned, non-symlink files named
/// `.tmp_*` directly inside the validated cache dir and older than ALIEN_XAO_TMP_AGE_MIN minutes
/// (default 60; a non-numeric value falls back to 60). Live links keep their temps younger than that.
pub fn xal_reap_stale_tmps_script() -> String {
    concat("age=${ALIEN_XAO_TMP_AGE_MIN:-60}; case \"$age\" in ''|*[!0-9]*) age=60;; esac; ", "if xp_bsd; then (cd -P -- \"$directory\" && /usr/bin/find . ! -name . -prune -type f -user \"$me\" ", "-name '.tmp_*' -mmin \"+$age\" -exec /bin/rm -f -- {} +) 2>/dev/null || true; else ", "/usr/bin/find \"$directory\" -ignore_readdir_race -mindepth 1 -maxdepth 1 -type f -user \"$me\" ", "-name '.tmp_*' -mmin \"+$age\" -delete 2>/dev/null || true; fi; ")
}

/// Remove cache files of the pre-SHA-256 formats (exact names this tool used to generate, never produced by
/// the current formats): `_sigs_v1..v5.bin`, `_plan_v1.bin`, `<stem>_<16 hex>.xao2` (current objects carry a 64-hex
/// key, so the last `_` is followed by 64 hex digits and cannot match), `xif_<16 hex>.xif`, `xme_<16 hex>.xme`.
/// Every file this tool ever wrote carries an HMAC sidecar `<file>.mac`, so a name match alone is not enough: an
/// old-format file is removed ONLY together with its regular, user-owned, non-symlink sidecar (look-alike user files
/// without a sidecar stay), and an old-format sidecar whose data file is gone is removed as an orphan.
/// Regular, user-owned, non-symlink files directly inside the validated cache dir only.
pub fn xal_reap_old_format_script() -> String {
    concat("(if xp_bsd; then cd -P -- \"$directory\" || exit 1; set -- -E . ! -name . -prune -type f -user \"$me\"; else ", "set -- \"$directory\" -ignore_readdir_race -mindepth 1 -maxdepth 1 -type f -user \"$me\" -regextype posix-extended; fi; ", "/usr/bin/find \"$@\" -regex '.*/(_sigs_v[1-5][.]bin|_plan_v1[.]bin|[^/]+_[0-9a-f]{16}[.]xao2|xif_[0-9a-f]{16}[.]xif|xme_[0-9a-f]{16}[.]xme)([.]mac)?' ", "-exec /bin/sh -c 'for f; do case \"$f\" in ", "*.mac) d=${f%.mac}; if [ ! -e \"$d\" ] && [ ! -L \"$d\" ]; then /bin/rm -f -- \"$f\"; fi;; ", "*) m=\"$f.mac\"; if [ -f \"$m\" ] && [ ! -L \"$m\" ] && [ -O \"$m\" ]; then /bin/rm -f -- \"$f\" \"$m\"; fi;; ", "esac; done' _ {} +) 2>/dev/null || true; ")
}

/// Return true if string `s` contains `rem` consecutive lowercase hex bytes starting at `i`.
pub fn xal_hex_run_p(s: Val, i: Val, rem: Val) -> Val {
    if (rem <= 0) {
        true
    } else {
        let b = al_at(s, i);
        if (((b >= 48) && (b <= 57)) || ((b >= 97) && (b <= 102))) {
            xal_hex_run_p(s, al_wrap((i + 1)), al_wrap((rem - 1)))
        } else {
            None
        }
    }
}

/// Return true if `s` has `_<16 lowercase hex>` immediately before `end` (matching legacy 16-hex cache keys, not 64-hex SHA-256 keys).
pub fn xal_legacy_hex16_before_p(s: Val, end: Val) -> Val {
    if (end >= 18) {
        if (al_at(s, al_wrap((end - 17))) == 95) {
            xal_hex_run_p(s, al_wrap((end - 16)), 16)
        } else {
            None
        }
    } else {
        None
    }
}

/// Test whether a filename matches a pre-SHA-256 legacy cache file (_sigs_v1..5, _plan_v1, or _<16 hex>.{xao2,xif,xme}[.mac]).
pub fn xal_may_be_legacy_entry_p(name: Val) -> Val {
    let n = name.len();
    if ((n >= 12) &&
        al_truthy(&(string_eq_at(name, 0, "_sigs_v"))) &&
        (al_at(name, 7) >= 49) &&
        (al_at(name, 7) <= 53)) {
        true
    } else if ((n >= 12) && al_truthy(&(string_eq_at(name, 0, "_plan_v1.bin")))) {
        true
    } else if ((n >= 23) && al_truthy(&(string_eq_at(name, al_wrap((n - 5)), ".xao2")))) {
        xal_legacy_hex16_before_p(name, al_wrap((n - 5)))
    } else if ((n >= 27) && al_truthy(&(string_eq_at(name, al_wrap((n - 9)), ".xao2.mac")))) {
        xal_legacy_hex16_before_p(name, al_wrap((n - 9)))
    } else if ((n >= 22) && al_truthy(&(string_eq_at(name, al_wrap((n - 4)), ".xif")))) {
        xal_legacy_hex16_before_p(name, al_wrap((n - 4)))
    } else if ((n >= 26) && al_truthy(&(string_eq_at(name, al_wrap((n - 8)), ".xif.mac")))) {
        xal_legacy_hex16_before_p(name, al_wrap((n - 8)))
    } else if ((n >= 22) && al_truthy(&(string_eq_at(name, al_wrap((n - 4)), ".xme")))) {
        xal_legacy_hex16_before_p(name, al_wrap((n - 4)))
    } else if ((n >= 26) && al_truthy(&(string_eq_at(name, al_wrap((n - 8)), ".xme.mac")))) {
        xal_legacy_hex16_before_p(name, al_wrap((n - 8)))
    } else {
        None
    }
}

/// Scan sys-readdir entries of a cache directory to decide whether stale-.tmp_ or legacy-format reaping is needed.
pub fn xal_scan_reap_needs_loop(ents: Val, need_tmp: Val, need_old: Val) -> Val {
    if (ents.is_none() || (al_truthy(&(need_tmp)) && al_truthy(&(need_old)))) {
        (need_tmp, need_old)
    } else {
        let nm = head(ents);
        let nt = if al_truthy(&(need_tmp)) {
            need_tmp
        } else {
            (if (nm.len() >= 5) { string_eq_at(nm, 0, ".tmp_") } else { None })
        };
        let no = (if al_truthy(&(need_old)) { need_old } else { xal_may_be_legacy_entry_p(nm) });
        xal_scan_reap_needs_loop(tail(ents), nt, no)
    }
}

/// Inspect a directory natively with sys-readdir to skip unnecessary reap find subprocesses on clean caches.
// !caps: (!fs-ro !try)
pub fn xal_cache_reap_needs(dir: Val) -> Val {
    let rd = xa_try(
        (|| {
            sys_readdir(dir)
        })
    );
    if al_eq(al_at(rd, 0), sym("ok")) {
        xal_scan_reap_needs_loop(al_at(rd, 1), None, None)
    } else {
        (true, true)
    }
}

/// POSIX shell snippet verifying every direct child of $directory is a regular, user-owned, non-group/world-writable, nlink==1 file
/// using one batched stat call (<=200 entries) with automatic /usr/bin/find fallback for large directories or concurrent races.
pub fn xal_check_cache_entries_script() -> Val {
    concat("_ce_find() { if xp_bsd; then for _ce in \"$directory\"/* \"$directory\"/.[!.]* \"$directory\"/..?*; do ", "[ -e \"$_ce\" ] || [ -L \"$_ce\" ] || continue; _cs=$(st '%u %a %h %F' \"$_ce\") || return 1; _ce_check || return 1; done; return 0; fi; ", "bad=$(/usr/bin/find \"$directory\" -ignore_readdir_race -mindepth 1 -maxdepth 1 \\( ! -type f -o ! -uid \"$me\" -o -perm /022 -o -links +1 \\) -print -quit); [ -z \"$bad\" ]; }; ", "_ce_check() ( _nl=$(printf '\\n_'); _nl=${_nl%_}; ", "set -f; IFS=$_nl; for _ln in $_cs; do ", "_eu=${_ln%% *}; _r=${_ln#* }; _ea=${_r%% *}; _r=${_r#* }; _eh=${_r%% *}; _ef=${_r#* }; ", "[ \"$_eu\" = \"$me\" ] && [ $((0$_ea & 022)) -eq 0 ] && [ \"$_eh\" = 1 ] && ", "{ [ \"$_ef\" = 'regular file' ] || [ \"$_ef\" = 'regular empty file' ]; } || exit 1; ", "done; ); ", "set --; _cnt=0; _over=0; for _e in \"$directory\"/* \"$directory\"/.[!.]* \"$directory\"/..?*; do ", "[ -e \"$_e\" ] || [ -L \"$_e\" ] || continue; _cnt=$((_cnt+1)); if [ \"$_cnt\" -gt 200 ]; then _over=1; break; fi; ", "set -- \"$@\" \"$_e\"; done; if [ \"$_over\" -eq 1 ]; then _ce_find; elif [ $# -gt 0 ]; then ", "if _cs=$(st '%u %a %h %F' \"$@\" 2>/dev/null); then _ce_check; else _ce_find; fi; fi; ")
}

/// Tail-recursively scan a string for disallowed ASCII control bytes (NUL..US or DEL).
pub fn xal_has_bad_ctrl_loop(s: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        None
    } else if ((al_at(s, i) < 32) || (al_at(s, i) == 127)) {
        true
    } else {
        xal_has_bad_ctrl_loop(s, al_wrap((i + 1)), n)
    }
}

/// Return true if a path contains unsafe ASCII control bytes.
pub fn xal_has_bad_ctrl_p(s: Val) -> Val {
    if s.is_none() {
        None
    } else {
        xal_has_bad_ctrl_loop(s, 0, s.len())
    }
}

/// Check whether a path is non-empty and begins with '/'.
pub fn xal_abs_path_p(p: Val) -> Val {
    ((!p.is_none()) && ((p.len() > 0) && (al_at(p, 0) == 47)))
}

/// Check whether a path segment list contains "." or ".." dot segments.
pub fn xal_has_dot_seg_p(segs: Val) -> Val {
    if segs.is_none() {
        None
    } else if ((head(segs) == ".") || (head(segs) == "..")) {
        true
    } else {
        xal_has_dot_seg_p(tail(segs))
    }
}

/// Check via sys-lstat whether a path entry itself is a symbolic link (S_IFLNK); an entry that cannot be probed
/// (EACCES, ENOTDIR, ELOOP) counts as one, so prefix walks over user-supplied cache paths fail closed.
// !caps: (!fs-ro !try)
pub fn xal_lstat_symlink_p(p: Val) -> Val {
    let st = xal_lstat_or_err(p);
    (al_eq(st, sym("err")) || ((!st.is_none()) && ((nth(2, st) & 61440) == 40960)))
}

/// Check via sys-stat whether a path exists and resolves to a directory.
// !caps: (!fs-ro !try)
pub fn xal_dir_p(p: Val) -> Val {
    let st = xal_stat_quiet(p);
    ((!st.is_none()) && (!((nth(3, st)).is_none())))
}

/// Compare needle bytes against haystack starting at byte offset pos.
pub fn xal_match_at_loop(hay: Val, pos: Val, needle: Val, j: Val, nlen: Val) -> Val {
    if (j >= nlen) {
        true
    } else if (al_at(hay, al_wrap((pos + j))) == al_at(needle, j)) {
        xal_match_at_loop(hay, pos, needle, al_wrap((j + 1)), nlen)
    } else {
        None
    }
}

/// Scan NUL-delimited KEY=VAL entries in /proc/self/environ for an exact variable name match.
pub fn xal_proc_env_find_loop(buf: Val, pos: Val, n: Val, name: Val, nlen: Val) -> Val {
    if (pos >= n) {
        None
    } else {
        let nul = bytes_find_byte(buf, pos, 0);
        let end = (if (nul < 0) { n } else { nul });
        let elen = al_wrap((end - pos));
        if ((elen > nlen) &&
            (al_at(buf, al_wrap((pos + nlen))) == 61) &&
            al_truthy(&(xal_match_at_loop(buf, pos, name, 0, nlen)))) {
            cons(
                true,
                (&buf[al_wrap((pos + al_wrap((nlen + 1))))..end] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
            )
        } else {
            xal_proc_env_find_loop(buf, al_wrap((end + 1)), n, name, nlen)
        }
    }
}

/// Look up an environment variable via /proc/self/environ without forking, falling back to /bin/sh if procfs is absent.
// !caps: (!fs-ro !exec !try)
pub fn xal_getenv(name: Val) -> Val {
    let pr = xa_try(
        (|| {
            read_file("/proc/self/environ")
        })
    );
    if al_eq(al_at(pr, 0), sym("ok")) {
        let buf = al_at(pr, 1);
        let hit = xal_proc_env_find_loop(buf, 0, buf.len(), name, name.len());
        if hit.is_none() {
            None
        } else {
            tail(hit)
        }
    } else {
        let sh_cmd = "case \"$1\" in ''|[!A-Za-z_]*|*[!A-Za-z0-9_]*) exit 2;; esac; eval \"if [ \\\"\\${$1+x}\\\" = x ]; then printf '%s' \\\"\\$$1\\\"; exit 0; else exit 1; fi\"";
        let ex = sys_exec(vec!["/bin/sh", "-c", sh_cmd, "_", name], "");
        if (nth(0, ex) == 0) {
            nth(1, ex)
        } else {
            None
        }
    }
}

/// Read physical current working directory via sys-getcwd under xa-try, returning nil on failure.
// !caps: (!fs-ro !try)
pub fn xal_current_dir() -> Val {
    let r = xa_try(
        (|| {
            sys_getcwd()
        })
    );
    if (al_eq(al_at(r, 0), sym("ok")) && al_truthy(&(xal_abs_path_p(al_at(r, 1))))) {
        al_at(r, 1)
    } else {
        None
    }
}

/// Iteratively resolve path segments via sys-lstat and sys-readlink up to 40 symlink hops (matching readlink -f);
/// a component that cannot be probed resolves to nil like a missing one.
// !caps: (!fs-ro !try)
pub fn xal_realpath_f_loop(cur: Val, segs: Val, hops: Val, want_dir: Val) -> Val {
    if (hops > 40) {
        None
    } else if segs.is_none() {
        if (al_truthy(&(want_dir)) &&
            al_truthy(&({
                let st = xal_lstat_quiet(cur);
                (st.is_none() || (nth(3, st)).is_none())
            }))) {
            None
        } else {
            cur
        }
    } else {
        let seg = head(segs);
        let rem = tail(segs);
        if ((seg == "") || (seg == ".")) {
            xal_realpath_f_loop(cur, rem, hops, want_dir)
        } else if (seg == "..") {
            let cst = xal_lstat_quiet(cur);
            if (cst.is_none() || (nth(3, cst)).is_none()) {
                None
            } else {
                xal_realpath_f_loop(xal_abs_parent(cur), rem, hops, want_dir)
            }
        } else {
            let next = (if (cur == "/") { concat("/", seg) } else { concat(cur, "/", seg) });
            let st = xal_lstat_quiet(next);
            if ((!st.is_none()) && ((nth(2, st) & 61440) == 40960)) {
                let tgt = xal_readlink_quiet(next);
                if (tgt.is_none() || (tgt.len() == 0) || al_truthy(&(xal_has_bad_ctrl_p(tgt)))) {
                    None
                } else {
                    let ttrail = ((tgt.len() > 1) && (al_at(tgt, al_wrap((tgt.len() - 1))) == 47));
                    let nwant = if rem.is_none() {
                        (if al_truthy(&(want_dir)) { want_dir } else { ttrail })
                    } else {
                        want_dir
                    };
                    let tsegs = xal_split_segs(tgt);
                    let base = (if al_truthy(&(xal_abs_path_p(tgt))) { "/" } else { cur });
                    xal_realpath_f_loop(base, append(tsegs, rem), al_wrap((hops + 1)), nwant)
                }
            } else if rem.is_none() {
                if (al_truthy(&(want_dir)) && (st.is_none() || (nth(3, st)).is_none())) {
                    None
                } else {
                    next
                }
            } else if ((!st.is_none()) && (!((nth(3, st)).is_none()))) {
                xal_realpath_f_loop(next, rem, hops, want_dir)
            } else {
                None
            }
        }
    }
}

/// Resolve canonical absolute path via native syscalls without forking, or return nil on failure.
// !caps: (!fs-ro !try)
pub fn xal_realpath_f(path: Val) -> Val {
    if (path.is_none() || (path.len() == 0) || al_truthy(&(xal_has_bad_ctrl_p(path)))) {
        None
    } else {
        let want_dir = ((path.len() > 1) && (al_at(path, al_wrap((path.len() - 1))) == 47));
        let abs_p = if al_truthy(&(xal_abs_path_p(path))) {
            path
        } else {
            {
                let cwd = xal_current_dir();
                if cwd.is_none() {
                    None
                } else {
                    xal_path_join(cwd, path)
                }
            }
        };
        if abs_p.is_none() {
            None
        } else {
            xal_realpath_f_loop("/", xal_split_segs(abs_p), 0, want_dir)
        }
    }
}

/// Return POSIX logical CWD ($PWD when valid existing dir resolving to physical CWD, else physical CWD) or nil.
// !caps: (!fs-ro !exec !try)
pub fn xal_logical_cwd() -> Val {
    let phys = xal_current_dir();
    if phys.is_none() {
        None
    } else {
        let pwd_raw = xal_getenv("PWD");
        if ((!pwd_raw.is_none()) &&
            al_truthy(&(xal_abs_path_p(pwd_raw))) &&
            (!al_truthy(&(xal_has_bad_ctrl_p(pwd_raw))))) {
            let pwd_clean = xal_strip_trail_slashes(pwd_raw);
            if ((!al_truthy(&(xal_has_dot_seg_p(xal_split_segs(pwd_clean))))) &&
                al_truthy(&(xal_dir_p(pwd_clean))) &&
                (xal_realpath_f(pwd_clean) == phys)) {
                pwd_clean
            } else {
                phys
            }
        } else {
            phys
        }
    }
}

/// Only the protected Apple /tmp and /var aliases can be crossed by a writable cache path.
// local
// !caps: !exec
fn xal_os_link_p(path: String) -> bool {
    (
        ((path == "/tmp") || (path == "/var")) &&
        (head(sys_exec(vec!["/bin/sh", "-c", concat(xal_bsd_host_script(), "os_lnk \"$1\""), "_", path], "")) == 0)
    )
}

/// Incrementally walk an absolute path's segments with a normalized prefix stack, lstat-checking every pushed component before any '..' can pop it.
// !caps: (!fs-ro !exec !try)
pub fn xal_walk_abs_symlink_stack(segs: Val, stk: Val) -> Val {
    if segs.is_none() {
        None
    } else {
        let seg = head(segs);
        let rem = tail(segs);
        if ((seg == "") || (seg == ".")) {
            xal_walk_abs_symlink_stack(rem, stk)
        } else if (seg == "..") {
            xal_walk_abs_symlink_stack(rem, (if stk.is_none() { None } else { tail(stk) }))
        } else {
            let next = (if stk.is_none() { concat("/", seg) } else { concat(head(stk), "/", seg) });
            if (!al_truthy(&(xal_lstat_symlink_p(next)))) {
                xal_walk_abs_symlink_stack(rem, cons(next, stk))
            } else if al_truthy(&(xal_os_link_p(next))) {
                xal_walk_abs_symlink_stack(rem, vec![concat("/private", next), "/private"])
            } else {
                next
            }
        }
    }
}

/// Check every incrementally-pushed prefix of an absolute path so ghost/../sym/.. traversal cannot bypass symlink checks.
// !caps: (!fs-ro !exec !try)
pub fn xal_check_abs_symlink_hit(abs_path: Val) -> Val {
    xal_walk_abs_symlink_stack(xal_split_segs(abs_path), None)
}

/// Walk every prefix of a writable cache path (expanding logical $PWD for relative paths) and return the first symlink found.
// !caps: (!fs-ro !exec !try)
pub fn xal_path_symlink_hit(path: Val) -> Val {
    if (path.is_none() || (path.len() == 0)) {
        None
    } else if al_truthy(&(xal_has_bad_ctrl_p(path))) {
        path
    } else {
        let p = xal_strip_trail_slashes(path);
        if al_truthy(&(xal_abs_path_p(p))) {
            xal_check_abs_symlink_hit(p)
        } else {
            let lcwd = xal_logical_cwd();
            if lcwd.is_none() {
                path
            } else {
                xal_check_abs_symlink_hit(xal_path_join(lcwd, p))
            }
        }
    }
}

/// Verify symlink-free prefixes, ancestor ownership/permissions, and 0700 private cache directory integrity, then reap stale temps and legacy cache files.
// !caps: (!fs-ro !exec !try)
pub fn xal_prepare_cache_dir(path: Val) -> Val {
    if (path.is_none() ||
        (path.len() == 0) ||
        al_truthy(&(xal_has_bad_ctrl_p(path))) ||
        (!xal_path_symlink_hit(path).is_none())) {
        None
    } else {
        let cpath = xal_strip_trail_slashes(path);
        let lst = xal_lstat_or_err(cpath);
        if (al_eq(lst, sym("err")) || (al_truthy(&(lst)) && ((nth(2, lst) & 61440) == 40960))) {
            None
        } else {
            let (need_tmp, need_old) = if (al_truthy(&(lst)) && al_truthy(&(nth(3, lst)))) {
    xal_cache_reap_needs(cpath)
} else {
    (None, None)
};
            let check = concat("set -eu; umask 077; LC_ALL=C; export LC_ALL; ", xal_bsd_host_script(), xal_bsd_stat_script(), xal_bsd_realpath_script(), xal_chk_pfx_script(), "chk_pfx \"$1\"; [ ! -L \"$1\" ]; directory=$(_rp_m \"$1\"); chk_pfx \"$directory\"; ", xal_sh_me_script(), xal_check_ancestors_script(), "[ -d \"$directory\" ] || _mkdir \"$directory\"; chk_pfx \"$directory\"; [ ! -L \"$directory\" ]; ", "_ds=$(st '%u %a' \"$directory\"); set -- $_ds; [ \"$1\" = \"$me\" ]; { [ \"$2\" = 700 ] || [ \"$2\" = 2700 ]; }; ", xal_check_cache_entries_script(), (if al_truthy(&(need_tmp)) { xal_reap_stale_tmps_script() } else { "" }), (if al_truthy(&(need_old)) { xal_reap_old_format_script() } else { "" }), "printf %s \"$directory\"");
            let res = sys_exec(vec!["/bin/sh", "-c", check, "_", cpath], "");
            if (head(res) == 0) {
                head(tail(res))
            } else {
                None
            }
        }
    }
}

/// Strip trailing '/' bytes from a non-root path.
pub fn xal_strip_trail_slashes_loop(p: Val, hi: Val) -> Val {
    if ((hi > 1) && (al_at(p, al_wrap((hi - 1))) == 47)) {
        xal_strip_trail_slashes_loop(p, al_wrap((hi - 1)))
    } else {
        (&p[0..hi] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    }
}

/// Return path with redundant trailing '/' characters removed while preserving "/".
pub fn xal_strip_trail_slashes(p: Val) -> Val {
    let n = p.len();
    if (n <= 1) {
        p
    } else {
        xal_strip_trail_slashes_loop(p, n)
    }
}

/// Tail-recursively split a POSIX path string on '/' into non-empty segments.
pub fn xal_split_segs_loop(s: Val, i: Val, n: Val, start: Val, acc: Val) -> Val {
    if (i >= n) {
        reverse(
            if (i > start) {
                cons((&s[start..i] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc)
            } else {
                acc
            }
        )
    } else if (al_at(s, i) == 47) {
        let acc2 = if (i > start) {
            cons((&s[start..i] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc)
        } else {
            acc
        };
        xal_split_segs_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), acc2)
    } else {
        xal_split_segs_loop(s, al_wrap((i + 1)), n, start, acc)
    }
}

/// Split a POSIX path on '/' into non-empty components.
pub fn xal_split_segs(s: Val) -> Val {
    xal_split_segs_loop(s, 0, s.len(), 0, None)
}

/// Pop the last segment of an absolute canonical path, clamping at "/".
pub fn xal_abs_parent(cur: Val) -> Val {
    let n = cur.len();
    if (n <= 1) {
        "/"
    } else {
        let idx = xal_rfind_byte(cur, 47, al_wrap((n - 1)));
        if (idx <= 0) {
            "/"
        } else {
            (&cur[0..idx] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        }
    }
}

/// Walk canonical path segments via sys-lstat and sys-readlink (up to 40 symlink hops), matching realpath -m; a
/// component that cannot be probed (EACCES, ENOTDIR, ELOOP) yields nil, so callers take the /bin/sh fallback.
// !caps: (!fs-ro !try)
pub fn xal_realpath_m_loop(cur: Val, segs: Val, hops: Val) -> Val {
    if (hops > 40) {
        None
    } else if segs.is_none() {
        cur
    } else {
        let seg = head(segs);
        let rem = tail(segs);
        if ((seg == "") || (seg == ".")) {
            xal_realpath_m_loop(cur, rem, hops)
        } else if (seg == "..") {
            xal_realpath_m_loop(xal_abs_parent(cur), rem, hops)
        } else {
            let next_p = (if (cur == "/") { concat("/", seg) } else { concat(cur, "/", seg) });
            let st = xal_lstat_or_err(next_p);
            if al_eq(st, sym("err")) {
                None
            } else if ((!st.is_none()) && ((nth(2, st) & 61440) == 40960)) {
                let target = xal_readlink_quiet(next_p);
                if (target.is_none() ||
                    (target.len() == 0) ||
                    al_truthy(&(xal_has_nul_p(target, 0, target.len())))) {
                    None
                } else {
                    let base = (if (al_at(target, 0) == 47) { "/" } else { cur });
                    xal_realpath_m_loop(base, append(xal_split_segs(target), rem), al_wrap((hops + 1)))
                }
            } else {
                xal_realpath_m_loop(next_p, rem, hops)
            }
        }
    }
}

/// Canonicalize path using native syscalls without forking (matching realpath -m), returning nil on symlink loop, NUL,
/// an unreadable working directory, or a component that cannot be probed.
// !caps: (!fs-ro !try)
pub fn xal_realpath_missing(path: Val) -> Val {
    if (path.is_none() || (path.len() == 0) || al_truthy(&(xal_has_nul_p(path, 0, path.len())))) {
        None
    } else {
        let abs_p = if (al_at(path, 0) == 47) {
            path
        } else {
            {
                let cwd = xal_current_dir();
                if (cwd.is_none() || (cwd.len() == 0)) {
                    None
                } else if (cwd == "/") {
                    concat("/", path)
                } else {
                    concat(cwd, "/", path)
                }
            }
        };
        if abs_p.is_none() {
            None
        } else {
            xal_realpath_m_loop("/", xal_split_segs(abs_p), 0)
        }
    }
}

/// Natively compute (values out_r out_p out_d) matching xal-sh-resolve-out-script without forking.
// !caps: (!fs-ro !try)
pub fn xal_resolve_out_native(out: Val) -> Val {
    if (out.is_none() || (out.len() == 0)) {
        (None, None, None)
    } else {
        let out_r = xal_realpath_missing(out);
        if out_r.is_none() {
            (None, None, None)
        } else {
            let tpath = xal_strip_trail_slashes(out);
            let tn = tpath.len();
            let sl = xal_rfind_byte(tpath, 47, al_wrap((tn - 1)));
            if (tpath == "/") {
                (out_r, "/", "/")
            } else if (sl >= 0) {
                let d = if (sl == 0) {
                    "/"
                } else {
                    (&tpath[0..sl] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
                };
                let b = (&tpath[al_wrap((sl + 1))..tn] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
                let out_p = xal_realpath_missing(d);
                if out_p.is_none() {
                    (None, None, None)
                } else {
                    let out_d = (if ((b.len() == 0) || (b == ".")) { out_p } else { (if (b == "..") { xal_realpath_missing(concat(out_p, "/..")) } else { (if (out_p == "/") { concat("/", b) } else { concat(out_p, "/", b) }) }) });
                    if out_d.is_none() {
                        (None, None, None)
                    } else {
                        (out_r, out_p, out_d)
                    }
                }
            } else if ((tpath == ".") || (tpath == "..")) {
                let out_p = xal_realpath_missing(".");
                if out_p.is_none() {
                    (None, None, None)
                } else {
                    (out_r, out_p, out_r)
                }
            } else {
                let out_p = xal_realpath_missing(".");
                if out_p.is_none() {
                    (None, None, None)
                } else {
                    (out_r, out_p, (if (out_p == "/") { concat("/", tpath) } else { concat(out_p, "/", tpath) }))
                }
            }
        }
    }
}

/// Check whether canonical path a equals or lies inside canonical directory b.
pub fn xal_in_dir_p(a: Val, b: Val) -> Val {
    let la = a.len();
    let lb = b.len();
    if (a == b) {
        true
    } else if (b == "/") {
        true
    } else if ((la > lb) && al_truthy(&(string_eq_at(a, 0, b))) && (al_at(a, lb) == 47)) {
        true
    } else {
        None
    }
}

/// Return true only if both stat records exist and match on size, mtime, mode, and is-dir (necessary condition for hardlink -ef).
pub fn xal_stat_may_be_ef_p(st1: Val, st2: Val) -> Val {
    (
        (!st1.is_none()) &&
        (
            (!st2.is_none()) &&
            (
                (head(st1) == head(st2)) &&
                (
                    (head(tail(st1)) == head(tail(st2))) &&
                    ((nth(2, st1) == nth(2, st2)) && (nth(3, st1) == nth(3, st2)))
                )
            )
        )
    )
}

/// Read /proc/self/environ under xa-try, returning the raw NUL-delimited buffer or nil.
// !caps: (!fs-ro !try)
pub fn xal_read_proc_env() -> Val {
    let r = xa_try(
        (|| {
            read_file("/proc/self/environ")
        })
    );
    if al_eq(al_at(r, 0), sym("ok")) {
        al_at(r, 1)
    } else {
        None
    }
}

/// Scan a NUL-delimited /proc/self/environ buffer for 'KEY=' and return its value or nil.
pub fn xal_env_get_loop(buf: Val, pos: Val, n: Val, pfx: Val, plen: Val) -> Val {
    if (pos >= n) {
        None
    } else {
        let nul = bytes_find_byte(buf, pos, 0);
        let end = (if (nul < 0) { n } else { nul });
        let nxt = (if (nul < 0) { n } else { al_wrap((nul + 1)) });
        if ((al_wrap((end - pos)) >= plen) && al_truthy(&(string_eq_at(buf, pos, pfx)))) {
            (&buf[al_wrap((pos + plen))..end] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        } else {
            xal_env_get_loop(buf, nxt, n, pfx, plen)
        }
    }
}

/// Look up an environment variable name in a /proc/self/environ buffer, returning nil if absent.
pub fn xal_env_get(env_buf: Val, name: Val) -> Val {
    if env_buf.is_none() {
        None
    } else {
        let pfx = concat(name, "=");
        xal_env_get_loop(env_buf, 0, env_buf.len(), pfx, pfx.len())
    }
}

/// Derive (values key-file-path explicit-p) from /proc/self/environ matching xal-cache-secret-script.
pub fn xal_default_key_from_env(env_buf: Val) -> Val {
    let akf = xal_env_get(env_buf, "ALIEN_XAO_KEY_FILE");
    if (al_truthy(&(akf)) && (akf.len() > 0)) {
        (akf, true)
    } else {
        let xdg = xal_env_get(env_buf, "XDG_CONFIG_HOME");
        if (al_truthy(&(xdg)) && (xdg.len() > 0)) {
            (concat(xdg, "/alien/xao-cache.key"), None)
        } else {
            let hm = xal_env_get(env_buf, "HOME");
            if (al_truthy(&(hm)) && (hm.len() > 0)) {
                (concat(hm, "/.config/alien/xao-cache.key"), None)
            } else {
                (None, None)
            }
        }
    }
}

/// Strip trailing LF bytes from a key file read natively so it matches POSIX $(cat -- "$kf").
pub fn xal_trim_trail_lf(s: Val, hi: Val) -> Val {
    if ((hi > 0) && (al_at(s, al_wrap((hi - 1))) == 10)) {
        xal_trim_trail_lf(s, al_wrap((hi - 1)))
    } else {
        (&s[0..hi] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    }
}

/// Return the POSIX shell snippet canonicalizing --out-elf into target realpath (out_r), parent realpath (out_p), and symlink-preserving path (out_d).
pub fn xal_sh_resolve_out_script() -> String {
    concat(xal_bsd_host_script(), xal_bsd_realpath_script(), "[ -n \"$out\" ] || exit 2; ", "out_r=$(_rp_m \"$out\") || exit 2; t=$out; while [ \"${t%/}\" != \"$t\" ] && [ \"$t\" != \"/\" ]; do t=${t%/}; done; ", "case \"$t\" in /) out_p=/; out_d=/ ;; */*) d=${t%/*}; d=${d:-/}; b=${t##*/}; out_p=$(_rp_m \"$d\") || exit 2; ", "case \"$b\" in ''|.) out_d=$out_p ;; ..) out_d=$(_rp_m \"$out_p/..\") || exit 2 ;; *) out_d=${out_p%/}/$b ;; esac ;; ", ".|..) out_p=$(_rp_m .) || exit 2; out_d=$out_r ;; *) out_p=$(_rp_m .) || exit 2; out_d=${out_p%/}/$t ;; esac; ")
}

/// Turn a tagged cache-alias probe result (key:/plan:/cache:/stage:) into a clear error message.
pub fn xal_format_cache_alias(raw: String) -> String {
    if ((raw.len() >= 4) &&
        ((&raw[0..4] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "key:")) {
        concat("XAO output aliases the XAO cache key file: ", (&raw[4..raw.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
    } else if ((raw.len() >= 5) &&
        ((&raw[0..5] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "plan:")) {
        concat("XAO output aliases the XAO cache plan file: ", (&raw[5..raw.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
    } else if ((raw.len() >= 6) &&
        ((&raw[0..6] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "cache:")) {
        concat("XAO output aliases the XAO cache directory or a file inside it: ", (&raw[6..raw.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
    } else if ((raw.len() >= 6) &&
        ((&raw[0..6] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "stage:")) {
        concat("XAO output aliases the XAO private staging directory: ", (&raw[6..raw.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
    } else {
        concat("XAO output aliases an XAO cache path: ", raw)
    }
}

/// Shell fallback for xal-output-cache-alias used only on symlink loops, missing /proc/self/environ, or hardlink stat collisions.
// !caps: !exec
pub fn xal_output_cache_alias_sh(output: Val, cache_dir: Val, key_path: Val, plan_path: Val, staging_dir: Val) -> Val {
    let check = concat("out=$1; cdir=$2; kf=$3; pf=$4; sdir=$5; ", xal_sh_resolve_out_script(), "in_dir() { [ \"$1\" = \"$2\" ] && return 0; case \"$2\" in /) return 0;; *) case \"$1\" in \"$2\"/*) return 0;; esac;; esac; return 1; }; ", "same_p() { [ \"$out\" -ef \"$1\" ] && return 0; r=$(_rp_m \"$1\") || exit 2; [ \"$out_r\" = \"$r\" ] || [ \"$out_d\" = \"$r\" ]; }; ", "if [ -z \"$kf\" ]; then ", "if [ -n \"${ALIEN_XAO_KEY_FILE:-}\" ]; then kf=$ALIEN_XAO_KEY_FILE; ", "elif [ -n \"${XDG_CONFIG_HOME:-}\" ]; then kf=$XDG_CONFIG_HOME/alien/xao-cache.key; ", "elif [ -n \"${HOME:-}\" ]; then kf=$HOME/.config/alien/xao-cache.key; fi; fi; ", "if [ -n \"$kf\" ] && same_p \"$kf\"; then printf 'key:%s' \"$kf\" || exit 2; exit 0; fi; ", "if [ -n \"$pf\" ] && same_p \"$pf\"; then printf 'plan:%s' \"$pf\" || exit 2; exit 0; fi; ", "if [ -n \"$cdir\" ]; then cr=$(_rp_m \"$cdir\") || exit 2; ", "if [ \"$out\" -ef \"$cdir\" ] || in_dir \"$out_r\" \"$cr\" || in_dir \"$out_d\" \"$cr\" || in_dir \"$out_p\" \"$cr\"; then printf 'cache:%s' \"$cr\" || exit 2; exit 0; fi; fi; ", "if [ -n \"$sdir\" ]; then sr=$(_rp_m \"$sdir\") || exit 2; ", "if [ \"$out\" -ef \"$sdir\" ] || in_dir \"$out_r\" \"$sr\" || in_dir \"$out_d\" \"$sr\" || in_dir \"$out_p\" \"$sr\"; then printf 'stage:%s' \"$sr\" || exit 2; exit 0; fi; fi; ", "exit 1");
    let res = sys_exec(
        vec![
            "/bin/sh",
            "-c",
            check,
            "_",
            output,
            (if cache_dir.is_none() { "" } else { cache_dir }),
            (if key_path.is_none() { "" } else { key_path }),
            (if plan_path.is_none() { "" } else { plan_path }),
            (if staging_dir.is_none() { "" } else { staging_dir })
        ],
        ""
    );
    if (head(res) == 0) {
        (xal_format_cache_alias(head(tail(res))), None)
    } else if (head(res) == 1) {
        (None, None)
    } else {
        (None, "Cannot check XAO output against XAO cache paths")
    }
}

/// Check whether a single target path aliases output natively (returns 'yes, 'no, or 'fallback for hardlink/symlink-loop).
// !caps: (!fs-ro !try)
pub fn xal_native_same_p(out_r: Val, out_d: Val, out_st: Val, target: Val) -> Val {
    let tr = xal_realpath_missing(target);
    if tr.is_none() {
        sym("fallback")
    } else if ((out_r == tr) || (out_d == tr)) {
        sym("yes")
    } else if (al_truthy(&(out_st)) && al_truthy(&(xal_stat_may_be_ef_p(out_st, xal_stat_quiet(target))))) {
        sym("fallback")
    } else {
        sym("no")
    }
}

/// Check whether a directory target aliases or encloses output natively (returns (values 'yes|'no|'fallback canon-dir)).
// !caps: (!fs-ro !try)
pub fn xal_native_in_dir_p(out_r: Val, out_p: Val, out_d: Val, out_st: Val, dir: Val) -> Val {
    let dr = xal_realpath_missing(dir);
    if dr.is_none() {
        (sym("fallback"), None)
    } else if (al_truthy(&(xal_in_dir_p(out_r, dr))) ||
        al_truthy(&(xal_in_dir_p(out_d, dr))) ||
        al_truthy(&(xal_in_dir_p(out_p, dr)))) {
        (sym("yes"), dr)
    } else if (al_truthy(&(out_st)) && al_truthy(&(xal_stat_may_be_ef_p(out_st, xal_stat_quiet(dir))))) {
        (sym("fallback"), dr)
    } else {
        (sym("no"), dr)
    }
}

/// Refuse --out-elf aliasing the cache key file, plan file, cache dir (or any path inside it),
/// or the private staging dir: natively with zero forks, falling back to /bin/sh only on symlink loops or hardlink stat collisions.
// !caps: (!fs-ro !exec !try)
pub fn xal_output_cache_alias(output: Val, cache_dir: Val, key_path: Val, plan_path: Val, staging_dir: Val) -> Val {
    let (out_r, out_p, out_d) = xal_resolve_out_native(output);
    if out_r.is_none() {
        xal_output_cache_alias_sh(output, cache_dir, key_path, plan_path, staging_dir)
    } else {
        let env_buf = (if (key_path.is_none() || (key_path.len() == 0)) { xal_read_proc_env() } else { None });
        let kf = (if (al_truthy(&(key_path)) && (key_path.len() > 0)) { key_path } else { (if env_buf.is_none() { None } else { {
            let (dkf, _exp) = xal_default_key_from_env(env_buf);
            (if al_truthy(&(dkf)) { dkf } else { "" })
        } }) });
        if kf.is_none() {
            xal_output_cache_alias_sh(output, cache_dir, key_path, plan_path, staging_dir)
        } else {
            let out_st = xal_stat_quiet(output);
            let kres = (if (kf.len() > 0) { xal_native_same_p(out_r, out_d, out_st, kf) } else { sym("no") });
            if al_eq(kres, sym("yes")) {
                (xal_format_cache_alias(concat("key:", kf)), None)
            } else if al_eq(kres, sym("fallback")) {
                xal_output_cache_alias_sh(output, cache_dir, key_path, plan_path, staging_dir)
            } else {
                let pres = if (al_truthy(&(plan_path)) && (plan_path.len() > 0)) {
                    xal_native_same_p(out_r, out_d, out_st, plan_path)
                } else {
                    sym("no")
                };
                if al_eq(pres, sym("yes")) {
                    (xal_format_cache_alias(concat("plan:", plan_path)), None)
                } else if al_eq(pres, sym("fallback")) {
                    xal_output_cache_alias_sh(output, cache_dir, key_path, plan_path, staging_dir)
                } else {
                    let (cres, cr) = if (al_truthy(&(cache_dir)) && (cache_dir.len() > 0)) {
    xal_native_in_dir_p(out_r, out_p, out_d, out_st, cache_dir)
} else {
    (sym("no"), None)
};
                    if al_eq(cres, sym("yes")) {
                        (xal_format_cache_alias(concat("cache:", cr)), None)
                    } else if al_eq(cres, sym("fallback")) {
                        xal_output_cache_alias_sh(output, cache_dir, key_path, plan_path, staging_dir)
                    } else {
                        let (sres, sr) = if (al_truthy(&(staging_dir)) && (staging_dir.len() > 0)) {
    xal_native_in_dir_p(out_r, out_p, out_d, out_st, staging_dir)
} else {
    (sym("no"), None)
};
                        if al_eq(sres, sym("yes")) {
                            (xal_format_cache_alias(concat("stage:", sr)), None)
                        } else if al_eq(sres, sym("fallback")) {
                            xal_output_cache_alias_sh(output, cache_dir, key_path, plan_path, staging_dir)
                        } else {
                            (None, None)
                        }
                    }
                }
            }
        }
    }
}

/// Check in bounded argv batches (falling back to size 1 on E2BIG) whether --out-elf aliases any build input file.
// !caps: !exec
pub fn xal_output_input_alias_loop(output: String, inputs: XalStrlist, batch_size: i64) -> Val {
    if inputs.is_none() {
        (None, None)
    } else {
        let (batch, remaining) = xal_split_prefix(inputs, batch_size, None);
        let check = concat("out=$1; shift; ", xal_sh_resolve_out_script(), if pairp(tail(batch)) {
            concat("check_batch() { resolved=$(_rp_m \"$@\" && printf .) || return; ", "nl='\n'; alias=; for input do case $resolved in *\"$nl\"*) ;; *) return;; esac; ", "in_r=${resolved%%\"$nl\"*}; resolved=${resolved#*\"$nl\"}; ", "if [ -z \"$alias\" ] && { [ \"$out\" -ef \"$input\" ] || [ \"$out_r\" = \"$in_r\" ] || [ \"$out_d\" = \"$in_r\" ]; }; then alias=$input; fi; ", "done; [ \"$resolved\" = . ] || return; [ -n \"$alias\" ] || exit 1; printf %s \"$alias\" || exit 2; exit 0; }; ", "check_batch \"$@\"; ")
        } else {
            ""
        }, "for input do if [ \"$out\" -ef \"$input\" ]; then printf %s \"$input\" || exit 2; exit 0; fi; ", "in_r=$(_rp_m \"$input\") || exit 2; if [ \"$out_r\" = \"$in_r\" ] || [ \"$out_d\" = \"$in_r\" ]; then printf %s \"$input\" || exit 2; exit 0; fi; done; exit 1");
        let res = sys_exec(cons("/bin/sh", cons("-c", cons(check, cons("_", cons(output, batch))))), "");
        if (head(res) == 0) {
            (head(tail(res)), None)
        } else if (head(res) == 1) {
            xal_output_input_alias_loop(output, remaining, batch_size)
        } else if pairp(tail(batch)) {
            xal_output_input_alias_loop(output, inputs, 1)
        } else {
            (None, "Cannot check XAO output against build inputs")
        }
    }
}

/// Scan input paths natively against resolved output path, collecting only hardlink stat-collision candidates for shell -ef verification.
// !caps: (!fs-ro !try)
pub fn xal_output_input_alias_native_loop(inputs: Val, out_r: Val, out_d: Val, out_st: Val, need_ef: Val) -> Val {
    if inputs.is_none() {
        (None, reverse(need_ef), None)
    } else {
        let inp = head(inputs);
        let in_r = xal_realpath_missing(inp);
        if in_r.is_none() {
            (None, inputs, true)
        } else if ((out_r == in_r) || (out_d == in_r)) {
            (inp, None, None)
        } else if (al_truthy(&(out_st)) && al_truthy(&(xal_stat_may_be_ef_p(out_st, xal_stat_quiet(inp))))) {
            xal_output_input_alias_native_loop(tail(inputs), out_r, out_d, out_st, cons(inp, need_ef))
        } else {
            xal_output_input_alias_native_loop(tail(inputs), out_r, out_d, out_st, need_ef)
        }
    }
}

/// Verify --out-elf does not alias the compiler binary, manifest, or any manifest source file (zero forks unless hardlink stat match or symlink loop).
// !caps: (!fs-ro !exec !try)
pub fn xal_output_input_alias(output: Val, inputs: Val) -> Val {
    let (out_r, _out_p, out_d) = xal_resolve_out_native(output);
    if out_r.is_none() {
        xal_output_input_alias_loop(output, inputs, 16)
    } else {
        let (hit, need_ef, full_fb) = xal_output_input_alias_native_loop(inputs, out_r, out_d, xal_stat_quiet(output), None);
        if al_truthy(&(hit)) {
            (hit, None)
        } else if al_truthy(&(full_fb)) {
            xal_output_input_alias_loop(output, inputs, 16)
        } else if need_ef.is_none() {
            (None, None)
        } else {
            xal_output_input_alias_loop(output, inputs, 16)
        }
    }
}

/// Normalize target triples (x86_64-linux, aarch64-linux, aarch64-apple-darwin, aarch64-apple-ios,
/// aarch64-apple-ios-sim, x86_64-pc-windows-msvc) or return nil on invalid targets.
pub fn xal_norm_target(tgt: String) -> Val {
    if ((tgt == "x86_64-linux") || (tgt == "x86-64-linux")) {
        "x86_64-linux"
    } else if ((tgt == "aarch64-linux") || (tgt == "arm64-linux") || (tgt == "aarch64") || (tgt == "arm64")) {
        "aarch64-linux"
    } else if ((tgt == "aarch64-apple-darwin") ||
        (tgt == "arm64-darwin") ||
        (tgt == "macos-arm64") ||
        (tgt == "arm64-apple-darwin")) {
        "aarch64-apple-darwin"
    } else if ((tgt == "aarch64-apple-ios") || (tgt == "arm64-ios") || (tgt == "arm64-apple-ios")) {
        "aarch64-apple-ios"
    } else if ((tgt == "aarch64-apple-ios-sim") || (tgt == "arm64-ios-sim") || (tgt == "arm64-apple-ios-sim")) {
        "aarch64-apple-ios-sim"
    } else if ((tgt == "x86_64-pc-windows-msvc") ||
        (tgt == "x86-64-pc-windows-msvc") ||
        (tgt == "x86-64-windows") ||
        (tgt == "x86_64-windows") ||
        (tgt == "win64")) {
        "x86_64-pc-windows-msvc"
    } else {
        None
    }
}

