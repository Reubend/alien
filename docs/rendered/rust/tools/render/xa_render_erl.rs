// [Alien pure view (rust) | 146 fns, 0 structs | 0 effectful]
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
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Erlang reserved keywords (OTP 27+, including maybe/else)
pub fn xar_erl_kw() -> HashMap<Val, Val> {
    xar_list_to_set(
        vec![
            "after",
            "and",
            "andalso",
            "band",
            "begin",
            "bnot",
            "bor",
            "bsl",
            "bsr",
            "bxor",
            "case",
            "catch",
            "cond",
            "div",
            "end",
            "fun",
            "if",
            "let",
            "not",
            "of",
            "or",
            "orelse",
            "receive",
            "rem",
            "try",
            "when",
            "xor",
            "maybe",
            "else"
        ]
    )
}

/// Auto-imported Erlang BIFs that user-defined top-level functions must not shadow
pub fn xar_erl_bifs() -> Val {
    xar_list_to_set(
        vec![
            "abs",
            "apply",
            "atom_to_binary",
            "atom_to_list",
            "binary_part",
            "binary_to_atom",
            "binary_to_existing_atom",
            "binary_to_float",
            "binary_to_integer",
            "binary_to_list",
            "binary_to_term",
            "bit_size",
            "bitstring_to_list",
            "byte_size",
            "ceil",
            "date",
            "demonitor",
            "element",
            "erase",
            "error",
            "exit",
            "float",
            "float_to_binary",
            "float_to_list",
            "floor",
            "garbage_collect",
            "get",
            "get_keys",
            "group_leader",
            "halt",
            "hd",
            "integer_to_binary",
            "integer_to_list",
            "iolist_size",
            "iolist_to_binary",
            "is_alive",
            "is_atom",
            "is_binary",
            "is_bitstring",
            "is_boolean",
            "is_float",
            "is_function",
            "is_integer",
            "is_list",
            "is_map",
            "is_map_key",
            "is_number",
            "is_pid",
            "is_port",
            "is_process_alive",
            "is_record",
            "is_reference",
            "is_tuple",
            "length",
            "link",
            "list_to_atom",
            "list_to_binary",
            "list_to_bitstring",
            "list_to_existing_atom",
            "list_to_float",
            "list_to_integer",
            "list_to_pid",
            "list_to_port",
            "list_to_ref",
            "list_to_tuple",
            "make_ref",
            "map_get",
            "map_size",
            "max",
            "min",
            "monitor",
            "monitor_node",
            "node",
            "nodes",
            "now",
            "open_port",
            "pid_to_list",
            "port_close",
            "port_command",
            "port_connect",
            "port_control",
            "pre_loaded",
            "process_flag",
            "process_info",
            "processes",
            "purge_module",
            "put",
            "register",
            "registered",
            "round",
            "self",
            "setelement",
            "size",
            "spawn",
            "spawn_link",
            "spawn_monitor",
            "spawn_opt",
            "split_binary",
            "statistics",
            "term_to_binary",
            "throw",
            "time",
            "tl",
            "trunc",
            "tuple_size",
            "tuple_to_list",
            "unlink",
            "unregister",
            "whereis"
        ]
    )
}

/// Reserved helper names emitted by this renderer
pub fn xar_erl_helper_names() -> Val {
    vec![
        "al_truthy",
        "al_assert",
        "al_div",
        "al_mod",
        "al_wrap",
        "al_equal",
        "al_eq",
        "al_vec",
        "al_at",
        "al_map_get_or",
        "al_map_fold",
        "al_vec_get_or",
        "al_list_head_or",
        "al_try_parse_lisp",
        "al_put",
        "al_len",
        "al_sub",
        "al_nth",
        "al_cons",
        "al_car",
        "al_cdr",
        "al_str",
        "al_int",
        "al_f64",
        "al_f64_trunc",
        "al_sym",
        "al_vec_sum",
        "al_apply",
        "al_future",
        "al_force",
        "al_try",
        "al_while",
        "al_pairp",
        "al_null",
        "al_vecp",
        "al_futurep",
        "al_toplevel"
    ]
}

/// Check whether an ASCII byte is a lowercase letter `a`..`z` for Erlang atom/variable classification.
pub fn xar_erl_is_lower(cc: Val) -> Val {
    ((cc >= 97) && (cc <= 122))
}

/// Check whether an ASCII byte is an uppercase letter `A`..`Z` for Erlang variable classification.
pub fn xar_erl_is_upper(cc: Val) -> Val {
    ((cc >= 65) && (cc <= 90))
}

/// Check whether an ASCII byte is an ASCII digit `0`..`9`.
pub fn xar_erl_is_digit(cc: Val) -> Val {
    ((cc >= 48) && (cc <= 57))
}

/// Lowercase an ASCII uppercase byte and return it as a 1-byte string for Erlang atom sanitization.
pub fn xar_erl_low_cc(cc: Val) -> Val {
    if al_truthy(&(xar_erl_is_upper(cc))) {
        bytes_byte(al_wrap((cc + 32)))
    } else {
        bytes_byte(cc)
    }
}

/// Format a byte as an Erlang `\x{NN}` escape for control characters or non-UTF-8 raw bytes.
pub fn xar_erl_hex_esc(cc: Val) -> Val {
    concat("\\x{", xar_hex_nibble(((cc >> 4) & 15)), xar_hex_nibble((cc & 15)), "}")
}

/// Valid Erlang string / single-quoted atom escaper (handles UTF-8 and raw bytes)
pub fn xar_erl_escape_quoted_loop(s: Val, i: Val, n: Val, qcc: Val, seg: Val, acc: Val) -> Val {
    if (i >= n) {
        let acc2 = xar_cge_flush(s, seg, i, acc);
        let qstr = bytes_byte(qcc);
        bytes_concat(cons(qstr, reverse(cons(qstr, acc2))))
    } else {
        let cc = al_at(s, i);
        if ((cc == qcc) || (cc == 92) || (cc < 32) || (cc == 127)) {
            let acc2 = xar_cge_flush(s, seg, i, acc);
            let rep = (if (cc == 10) { "\\n" } else { (if (cc == 13) { "\\r" } else { (if (cc == 9) { "\\t" } else { (if (cc == 92) { "\\\\" } else { (if (cc == 34) { "\\\"" } else { (if (cc == 39) { "\\'" } else { xar_erl_hex_esc(cc) }) }) }) }) }) });
            xar_erl_escape_quoted_loop(s, al_wrap((i + 1)), n, qcc, al_wrap((i + 1)), cons(rep, acc2))
        } else if (cc >= 128) {
            let k = xar_utf8_seq_len(s, i, n);
            if (k > 0) {
                xar_erl_escape_quoted_loop(s, al_wrap((i + k)), n, qcc, seg, acc)
            } else {
                xar_erl_escape_quoted_loop(s, al_wrap((i + 1)), n, qcc, al_wrap((i + 1)), cons(xar_erl_hex_esc(cc), xar_cge_flush(s, seg, i, acc)))
            }
        } else {
            xar_erl_escape_quoted_loop(s, al_wrap((i + 1)), n, qcc, seg, acc)
        }
    }
}

/// Wrap a byte string as a double-quoted Erlang string literal with lossless UTF-8 and raw-byte escaping.
pub fn xar_erl_escape_str(s: Val) -> Val {
    xar_erl_escape_quoted_loop(s, 0, s.len(), 34, 0, None)
}

/// Wrap a raw symbol string as a single-quoted Erlang atom literal with lossless escaping.
pub fn xar_erl_escape_atom_q(s: Val) -> Val {
    xar_erl_escape_quoted_loop(s, 0, s.len(), 39, 0, None)
}

/// Check if raw string is a valid bare unquoted Erlang atom
pub fn xar_erl_bare_atom_chars_p(s: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        true
    } else {
        let cc = al_at(s, i);
        if (al_truthy(&(xar_erl_is_lower(cc))) || al_truthy(&(xar_erl_is_digit(cc))) || (cc == 95)) {
            xar_erl_bare_atom_chars_p(s, al_wrap((i + 1)), n)
        } else {
            None
        }
    }
}

/// Check whether a raw string is a valid unquoted Erlang atom that does not collide with Erlang keywords.
pub fn xar_erl_bare_atom_p(s: Val, kw: Val) -> Val {
    let n = s.len();
    if (n > 0) {
        if al_truthy(&(xar_erl_is_lower(al_at(s, 0)))) {
            (if al_truthy(&(xar_erl_bare_atom_chars_p(s, 1, n))) { (!kw.contains_key(s)) } else { None })
        } else {
            None
        }
    } else {
        None
    }
}

/// Compute a deterministic 32-bit FNV-1a hash of byte string `s` using 61-bit fixnum arithmetic.
pub fn xar_fnv1a_loop(s: Val, i: Val, n: Val, h: Val) -> Val {
    if (i >= n) {
        h
    } else {
        xar_fnv1a_loop(s, al_wrap((i + 1)), n, (al_wrap(((h ^ al_at(s, i)) * 16777619)) & 4294967295))
    }
}

/// Format a 32-bit FNV-1a hash as 8 lowercase hexadecimal digits for deterministic long-atom suffixes.
pub fn xar_hash_hex8(s: Val) -> Val {
    let h = xar_fnv1a_loop(s, 0, s.len(), 2166136261);
    concat(xar_hex_nibble(((h >> 28) & 15)), xar_hex_nibble(((h >> 24) & 15)), xar_hex_nibble(((h >> 20) & 15)), xar_hex_nibble(((h >> 16) & 15)), xar_hex_nibble(((h >> 12) & 15)), xar_hex_nibble(((h >> 8) & 15)), xar_hex_nibble(((h >> 4) & 15)), xar_hex_nibble((h & 15)))
}

/// Measure the BEAM UTF-8 byte length of an escaped Erlang atom (valid UTF-8 sequences keep their
/// byte length; ill-formed bytes `>= 128` escape to `\x{XX}` which occupies 2 UTF-8 bytes in BEAM).
pub fn xar_erl_atom_utf8_len(s: Val, i: Val, n: Val, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        let cc = al_at(s, i);
        if (cc < 128) {
            xar_erl_atom_utf8_len(s, al_wrap((i + 1)), n, al_wrap((acc + 1)))
        } else {
            let k = xar_utf8_seq_len(s, i, n);
            if (k > 0) {
                xar_erl_atom_utf8_len(s, al_wrap((i + k)), n, al_wrap((acc + k)))
            } else {
                xar_erl_atom_utf8_len(s, al_wrap((i + 1)), n, al_wrap((acc + 2)))
            }
        }
    }
}

/// Find the largest raw byte prefix offset of `s` whose BEAM UTF-8 atom length does not exceed `lim`,
/// never splitting a valid multi-byte UTF-8 sequence.
pub fn xar_erl_atom_utf8_cut(s: Val, i: Val, n: Val, lim: Val, acc: Val) -> Val {
    if (i >= n) {
        i
    } else {
        let cc = al_at(s, i);
        if (cc < 128) {
            if (al_wrap((acc + 1)) > lim) {
                i
            } else {
                xar_erl_atom_utf8_cut(s, al_wrap((i + 1)), n, lim, al_wrap((acc + 1)))
            }
        } else {
            let k = xar_utf8_seq_len(s, i, n);
            if (k > 0) {
                if (al_wrap((acc + k)) > lim) {
                    i
                } else {
                    xar_erl_atom_utf8_cut(s, al_wrap((i + k)), n, lim, al_wrap((acc + k)))
                }
            } else if (al_wrap((acc + 2)) > lim) {
                i
            } else {
                xar_erl_atom_utf8_cut(s, al_wrap((i + 1)), n, lim, al_wrap((acc + 2)))
            }
        }
    }
}

/// Cap an Erlang atom or identifier string to `max-len` BEAM UTF-8 bytes (below BEAM's 255-byte hard
/// limit) by keeping a sequence-safe prefix plus a deterministic `_h<8hex>` suffix.
pub fn xar_erl_cap_atom(s: Val, max_len: Val) -> Val {
    let n = s.len();
    if (xar_erl_atom_utf8_len(s, 0, n, 0) <= max_len) {
        s
    } else {
        let cut = xar_erl_atom_utf8_cut(s, 0, n, al_wrap((max_len - 10)), 0);
        concat((&s[0..cut] /* approximate: byte-string sub, panics off a UTF-8 boundary */), "_h", xar_hash_hex8(s))
    }
}

/// Render an Alien symbol as a bare Erlang atom when valid, or a single-quoted Erlang atom otherwise,
/// capping BEAM UTF-8 atom length safely below BEAM's 255-byte limit.
pub fn xar_erl_atom_lit(raw: Val, kw: Val) -> Val {
    let r = xar_erl_cap_atom(xar_t18_erl_symbol_spelling(raw), 240);
    if al_truthy(&(xar_erl_bare_atom_p(r, kw))) {
        r
    } else {
        xar_erl_escape_atom_q(r)
    }
}

/// Sanitize raw Alien identifier to lowercase unquoted Erlang atom base
pub fn xar_erl_san_atom_loop(s: Val, i: Val, n: Val, acc: Val) -> Val {
    if (i >= n) {
        bytes_concat(reverse(acc))
    } else {
        let cc = al_at(s, i);
        if ((cc == 45) && (al_wrap((i + 1)) < n) && (al_at(s, al_wrap((i + 1))) == 62)) {
            xar_erl_san_atom_loop(s, al_wrap((i + 2)), n, cons("_to_", acc))
        } else if (cc == 45) {
            xar_erl_san_atom_loop(s, al_wrap((i + 1)), n, cons("_", acc))
        } else if (al_truthy(&(xar_erl_is_lower(cc))) || al_truthy(&(xar_erl_is_digit(cc))) || (cc == 95)) {
            xar_erl_san_atom_loop(s, al_wrap((i + 1)), n, cons(bytes_byte(cc), acc))
        } else if al_truthy(&(xar_erl_is_upper(cc))) {
            xar_erl_san_atom_loop(s, al_wrap((i + 1)), n, cons(xar_erl_low_cc(cc), acc))
        } else {
            let tok = xar_san_special(cc, None, (!acc.is_none()));
            xar_erl_san_atom_loop(s, al_wrap((i + 1)), n, cons(tok, acc))
        }
    }
}

/// Ensure a sanitized Erlang atom starts with a lowercase letter (prefixing `a_`), stays safely below
/// BEAM's 255-char atom cap, and avoids Erlang keywords by appending `_`.
pub fn xar_erl_fix_atom_head(s: Val, kw: Val) -> Val {
    let s1 = (if (s.len() == 0) { "a_sym" } else { s });
    let c0 = al_at(s1, 0);
    let s2 = (if al_truthy(&(xar_erl_is_lower(c0))) { s1 } else { concat("a_", s1) });
    let s3 = xar_erl_cap_atom(s2, 220);
    if kw.contains_key(s3) {
        concat(s3, "_")
    } else {
        s3
    }
}

/// Compute the base lowercase unquoted Erlang atom name for an Alien identifier, mapping `_` to `a_wild`.
pub fn xar_erl_san_atom_base(raw: Val, kw: Val) -> Val {
    if (raw == "_") {
        "a_wild"
    } else {
        xar_erl_fix_atom_head(xar_erl_san_atom_loop(raw, 0, raw.len(), None), kw)
    }
}

/// Sanitize and `_`-join dot-separated module path segments into a single lowercase Erlang atom.
pub fn xar_erl_mod_segs_loop(segs: Val, kw: Val, acc: Val) -> Val {
    if segs.is_none() {
        xar_erl_fix_atom_head(string_join(reverse(acc), "_"), kw)
    } else {
        xar_erl_mod_segs_loop(tail(segs), kw, cons(xar_erl_san_atom_base(head(segs), kw), acc))
    }
}

/// Convert a dotted Alien module name into a valid unquoted Erlang module atom.
pub fn xar_erl_mod_atom(mraw: Val, kw: Val) -> Val {
    let segs = xar_split_dot_loop(mraw, 0, mraw.len(), 0, None);
    xar_erl_mod_segs_loop(segs, kw, None)
}

/// Precompute base Erlang atom identifiers and a raw-to-base map in one pass so collision assignment avoids re-sanitizing symbols.
pub fn xar_erl_mangle_bases_and_map(names: Val, kw: Val, bases: Val, bmap: Val) -> Val {
    if names.is_none() {
        (bases, bmap)
    } else {
        let raw = head(names);
        let b = xar_erl_san_atom_base(raw, kw);
        xar_erl_mangle_bases_and_map(tail(names), kw, map_put(bases, b, true), map_put(bmap, raw, b))
    }
}

/// Assign unique Erlang atom identifiers across all symbols while populating the `scache` memo table.
pub fn xar_erl_mangle_assign2(names: Val, kw: Val, bases: Val, bmap: Val, taken: Val, ov: Val, scache: Val, udefs: Val) -> Val {
    if names.is_none() {
        (taken, ov, scache)
    } else {
        let raw = head(names);
        let b = bmap.get(raw);
        let hit = taken.get(b);
        let bif_ok = ((hit == sym("bif")) && udefs.get(raw).is_none());
        if ((raw == "_") || hit.is_none() || al_truthy(&(bif_ok))) {
            xar_erl_mangle_assign2(tail(names), kw, bases, bmap, map_put(taken, b, raw), ov, map_put(scache, raw, b), udefs)
        } else {
            let cand = xar_mangle_fresh(b, 2, taken, bases);
            xar_erl_mangle_assign2(tail(names), kw, bases, bmap, map_put(taken, cand, raw), map_put(ov, concat("mg: ", raw), cand), map_put(scache, raw, cand), udefs)
        }
    }
}

/// Seed the Erlang mangling table with auto-imported BIF names marked `'bif` so only user-defined functions of the same name get suffixed.
pub fn xar_erl_mark_bifs(ks: Val, taken: Val) -> Val {
    if ks.is_none() {
        taken
    } else {
        xar_erl_mark_bifs(tail(ks), map_put(taken, head(ks), sym("bif")))
    }
}

/// Collect user-defined function, macro, and `defvar` names across top-level and module forms to protect Erlang BIFs and helpers.
pub fn xar_erl_collect_all_udefs(stk: Val, acc: Val) -> Val {
    if stk.is_none() {
        acc
    } else {
        let f = head(stk);
        let rest = tail(stk);
        if (!(pairp(f) && symbolp(head(f)))) {
            xar_erl_collect_all_udefs(rest, acc)
        } else if ((al_eq(head(f), sym("def")) ||
                al_eq(head(f), sym("defun")) ||
                al_eq(head(f), sym("def-")) ||
                al_eq(head(f), sym("defun-local"))) &&
            pairp(tail(f)) &&
            al_truthy(&(xar_fn_hdr_p(head(tail(f)))))) {
            let (_fsym, fraw, _tps) = xar_split_fn_hdr(head(tail(f)));
            xar_erl_collect_all_udefs(rest, map_put(acc, fraw, true))
        } else if ((al_eq(head(f), sym("defmacro")) || al_eq(head(f), sym("defvar"))) &&
            pairp(tail(f)) &&
            symbolp(head(tail(f)))) {
            xar_erl_collect_all_udefs(rest, map_put(acc, head(tail(f)).to_string(), true))
        } else if (al_eq(head(f), sym("module")) && pairp(tail(f))) {
            xar_erl_collect_all_udefs(xar_append_fast(tail(tail(f)), rest), acc)
        } else {
            xar_erl_collect_all_udefs(rest, acc)
        }
    }
}

/// Build the per-program Erlang keyword, `scache`, and injective atom mangling map preventing symbol, BIF, and `al_*` helper collisions.
pub fn xar_erl_build_mangle(forms: Val, stbl: Val) -> Val {
    let kw00 = map_put(xar_erl_kw(), "qm-on", true);
    let kw0 = xar_top_slash_marks(stbl, xar_merge_map(kw00, xar_qual_mods_loop(forms, HashMap::new())));
    let names = xar_collect_syms(forms, None, HashMap::new(), None);
    let udefs = xar_erl_collect_all_udefs(forms, HashMap::new());
    let bifs = xar_erl_bifs();
    let taken0 = xar_erl_mark_bifs(map_keys(bifs), xar_list_to_set(xar_erl_helper_names()));
    let (bases, bmap) = xar_erl_mangle_bases_and_map(names, kw0, HashMap::new(), HashMap::new());
    let (taken, ov, scache) = xar_erl_mangle_assign2(names, kw0, bases, bmap, taken0, HashMap::new(), HashMap::new(), udefs);
    map_put(xar_mangle_marks(map_keys(taken), xar_merge_map(kw0, ov)), sym("scache"), scache)
}

/// Look up the injective mangled Erlang atom via `scache` fast path, `mg:` override, or base atom sanitization.
pub fn xar_erl_atom_ident(raw: Val, kw: Val) -> Val {
    let sc = kw.get(sym("scache"));
    let shit = (if sc.is_none() { None } else { sc.get(raw) });
    if (!shit.is_none()) {
        shit
    } else {
        let hit = kw.get(concat("mg: ", raw));
        if (!hit.is_none()) {
            hit
        } else {
            xar_erl_san_atom_base(raw, kw)
        }
    }
}

/// Sanitize Alien variable name to valid Erlang variable ([A-Z_][A-Za-z0-9_]*)
pub fn xar_erl_var_loop(s: Val, i: Val, n: Val, cap_next: Val, acc: Val) -> Val {
    if (i >= n) {
        bytes_concat(reverse(acc))
    } else {
        let cc = al_at(s, i);
        if ((cc == 45) && (al_wrap((i + 1)) < n) && (al_at(s, al_wrap((i + 1))) == 62)) {
            xar_erl_var_loop(s, al_wrap((i + 2)), n, true, cons("To", acc))
        } else if ((cc == 45) || (cc == 95)) {
            xar_erl_var_loop(s, al_wrap((i + 1)), n, true, acc)
        } else if (al_truthy(&(xar_erl_is_lower(cc))) ||
            al_truthy(&(xar_erl_is_upper(cc))) ||
            al_truthy(&(xar_erl_is_digit(cc)))) {
            let ch = if (al_truthy(&(cap_next)) && al_truthy(&(xar_erl_is_lower(cc)))) {
                xar_cap_cc(cc)
            } else {
                bytes_byte(cc)
            };
            xar_erl_var_loop(s, al_wrap((i + 1)), n, None, cons(ch, acc))
        } else {
            let tok = xar_san_special(cc, true, (!acc.is_none()));
            xar_erl_var_loop(s, al_wrap((i + 1)), n, true, cons(tok, acc))
        }
    }
}

/// Convert an Alien variable name into a valid Erlang variable base matching `[A-Z_][A-Za-z0-9_]*`,
/// capping length safely below BEAM's 255-char limit.
pub fn xar_erl_var_base(raw: Val) -> Val {
    let res = (if (raw == "_") { "_" } else { (if (raw.len() == 0) { "V" } else { (if (al_at(raw, 0) == 95) { {
        let rest = xar_erl_var_loop(raw, 1, raw.len(), true, None);
        if (rest.len() == 0) {
            "_V"
        } else {
            concat("_", rest)
        }
    } } else { {
        let b = xar_erl_var_loop(raw, 0, raw.len(), true, None);
        if (b.len() == 0) {
            "V"
        } else if al_truthy(&(xar_erl_is_upper(al_at(b, 0)))) {
            b
        } else if al_truthy(&(xar_erl_is_lower(al_at(b, 0)))) {
            concat(xar_cap_cc(al_at(b, 0)), (&b[1..b.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
        } else {
            concat("V", b)
        }
    } }) }) });
    if (res.len() > 220) {
        xar_erl_cap_atom(res, 220)
    } else {
        res
    }
}

/// Erlang env: (vec rmap used kw curmod aliases unqual funs vars)
pub fn xar_erl_env_make(rmap: Val, used: Val, kw: Val, curmod: Val, aliases: Val, unqual: Val, funs: Val, vars: Val) -> Val {
    vec![rmap, used, kw, curmod, aliases, unqual, funs, vars]
}

/// Read the local variable rename map slot from an Erlang renderer environment vector.
pub fn xar_erl_env_rmap(e: Val) -> Val {
    al_at(e, 0)
}

/// Read the set of already-allocated Erlang variable names from an Erlang environment vector.
pub fn xar_erl_env_used(e: Val) -> Val {
    al_at(e, 1)
}

/// Read the keyword and injective mangling map slot from an Erlang environment vector.
pub fn xar_erl_env_kw(e: Val) -> Val {
    al_at(e, 2)
}

/// Read the enclosing lowercase module name (or nil at top level) from an Erlang environment vector.
pub fn xar_erl_env_curmod(e: Val) -> Val {
    al_at(e, 3)
}

/// Read the imported module alias map slot from an Erlang environment vector.
pub fn xar_erl_env_aliases(e: Val) -> Val {
    al_at(e, 4)
}

/// Read the unqualified-import lookup map slot from an Erlang environment vector.
pub fn xar_erl_env_unqual(e: Val) -> Val {
    al_at(e, 5)
}

/// Read the prescanned function name/arity table slot from an Erlang environment vector.
pub fn xar_erl_env_funs(e: Val) -> Val {
    al_at(e, 6)
}

/// Read the prescanned zero-arity `defvar` thunk table slot from an Erlang environment vector.
pub fn xar_erl_env_vars(e: Val) -> Val {
    al_at(e, 7)
}

/// Return a copy of an Erlang environment with an updated set of allocated variable names, reusing `e` when unchanged.
pub fn xar_erl_env_with_used(e: Val, used: Val) -> Val {
    if al_eq(xar_erl_env_used(e), used) {
        e
    } else {
        xar_erl_env_make(xar_erl_env_rmap(e), used, xar_erl_env_kw(e), xar_erl_env_curmod(e), xar_erl_env_aliases(e), xar_erl_env_unqual(e), xar_erl_env_funs(e), xar_erl_env_vars(e))
    }
}

/// Return a copy of an Erlang environment with updated current module, import aliases, and unqualified imports.
pub fn xar_erl_env_with_mod(e: Val, curmod: Val, aliases: Val, unqual: Val) -> Val {
    xar_erl_env_make(xar_erl_env_rmap(e), xar_erl_env_used(e), xar_erl_env_kw(e), curmod, aliases, unqual, xar_erl_env_funs(e), xar_erl_env_vars(e))
}

/// Allocate a fresh single-assignment Erlang variable for a binding (keeping `_` blank) and record it in the scope.
pub fn xar_erl_alloc_var(raw_sym: Val, env: Val) -> Val {
    let raw = (if symbolp(raw_sym) { raw_sym.to_string() } else { "_v" });
    if (raw == "_") {
        ("_", env)
    } else {
        let base = xar_erl_var_base(raw);
        let used = xar_erl_env_used(env);
        let chosen = (if used.contains_key(base) { xar_ts_fresh_imp_id(base, 1, used) } else { base });
        let nrmap = map_put(xar_erl_env_rmap(env), raw, chosen);
        let nused = map_put(used, chosen, true);
        (chosen, xar_erl_env_make(nrmap, nused, xar_erl_env_kw(env), xar_erl_env_curmod(env), xar_erl_env_aliases(env), xar_erl_env_unqual(env), xar_erl_env_funs(env), xar_erl_env_vars(env)))
    }
}

/// Allocate a fresh synthetic Erlang temporary variable (e.g. `AlCond_1`, `Result_1`) and mark it used.
pub fn xar_erl_fresh_tmp(pfx: Val, env: Val) -> Val {
    let used = xar_erl_env_used(env);
    let chosen = xar_ts_fresh_imp_id(pfx, 1, used);
    (chosen, xar_erl_env_with_used(env, map_put(used, chosen, true)))
}

/// Float literal normalizer (Erlang requires digits on both sides of '.', no NaN/Inf literals)
pub fn xar_erl_find_char_loop(s: Val, i: Val, n: Val, cc: Val) -> Val {
    if (i >= n) {
        -1
    } else if (al_at(s, i) == cc) {
        i
    } else {
        xar_erl_find_char_loop(s, al_wrap((i + 1)), n, cc)
    }
}

/// Normalize numeric string syntax to satisfy Erlang's strict float grammar requiring digits on both sides of `.`.
pub fn xar_erl_fix_float_str(s: Val) -> Val {
    let n = s.len();
    let dot = xar_erl_find_char_loop(s, 0, n, 46);
    let el = xar_erl_find_char_loop(s, 0, n, 101);
    let eu = xar_erl_find_char_loop(s, 0, n, 69);
    let epos = (if (el >= 0) { el } else { eu });
    if ((dot < 0) && (epos >= 0)) {
        concat((&s[0..epos] /* approximate: byte-string sub, panics off a UTF-8 boundary */), ".0", (&s[epos..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
    } else if (dot < 0) {
        concat(s, ".0")
    } else if (dot == 0) {
        concat("0", s)
    } else if ((dot == 1) && (al_at(s, 0) == 45)) {
        concat("-0", (&s[1..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
    } else if (al_wrap((dot + 1)) == n) {
        concat(s, "0")
    } else if ((epos >= 0) && (al_wrap((dot + 1)) == epos)) {
        concat((&s[0..al_wrap((dot + 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */), "0", (&s[epos..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
    } else {
        s
    }
}

/// Render an f64 literal for Erlang, mapping NaN and +/-Inf to atoms (`al_nan`, `al_inf`, `al_neg_inf`) since BEAM rejects non-finite floats.
pub fn xar_erl_f64_lit(x: Val) -> Val {
    let t0 = x.to_string();
    if (!(x == x)) {
        "al_nan"
    } else if (t0 == "inf") {
        "al_inf"
    } else if (t0 == "-inf") {
        "al_neg_inf"
    } else {
        xar_erl_fix_float_str(t0)
    }
}

/// Render a compacted single-line `% Alien: (...)` source annotation comment for `--annotate` mode.
pub fn xar_erl_annotate_line(form: Val) -> Val {
    if al_truthy(&(xar_t11_synth_def_p(form))) {
        ""
    } else {
        let raw = format_sexp(xar_t11_src_view(form));
        let cmp = xar_compact_str_loop(raw, 0, raw.len(), 0, None, None);
        concat("% Alien: ", cmp, "\n")
    }
}

/// Verify whether a file contains exactly one top-level `(module ...)` form and no sibling top-level forms.
pub fn xar_erl_detect_single_mod_loop(forms: Val, found: Val) -> Val {
    if forms.is_none() {
        found
    } else {
        let f = head(forms);
        if (pairp(f) &&
            symbolp(head(f)) &&
            al_eq(head(f), sym("module")) &&
            pairp(tail(f)) &&
            symbolp(head(tail(f))) &&
            found.is_none()) {
            xar_erl_detect_single_mod_loop(tail(forms), string_downcase(head(tail(f)).to_string()))
        } else {
            None
        }
    }
}

/// Return the lowercased name of the sole top-level `(module ...)` form, or nil if the file has multiple/other top-level forms.
pub fn xar_erl_single_mod(forms: Val) -> Val {
    xar_erl_detect_single_mod_loop(forms, None)
}

/// Check whether a module name is the file's sole top-level module so its definitions omit redundant `mod__` prefixes.
pub fn xar_erl_is_single_mod_p(mlow: Val, stbl: Val) -> Val {
    ((!mlow.is_none()) && ((!stbl.is_none()) && (stbl.get("__erl_single_mod") == mlow)))
}

/// Compute a function or record's Erlang atom name, prefixing `mod__` when multiple modules share one Erlang module.
pub fn xar_erl_flat_fn_name(raw: Val, curmod: Val, kw: Val, stbl: Val) -> Val {
    let base = xar_erl_atom_ident(raw, kw);
    if (curmod.is_none() || al_truthy(&(xar_erl_is_single_mod_p(curmod, stbl)))) {
        base
    } else {
        xar_erl_fix_atom_head(concat(xar_erl_mod_atom(curmod, kw), "__", base), kw)
    }
}

/// Compute a function's Erlang arity from its parameter list, skipping the `&rest` marker itself so a
/// variadic tail counts as the single list argument callers pack it into.
pub fn xar_erl_count_params_loop(ps: Val, is_macro: Val, acc: Val) -> Val {
    if ps.is_none() {
        acc
    } else if pairp(ps) {
        if (symbolp(head(ps)) && (string_downcase(head(ps).to_string()) == "&rest")) {
            xar_erl_count_params_loop(tail(ps), is_macro, acc)
        } else {
            xar_erl_count_params_loop(tail(ps), is_macro, al_wrap((acc + 1)))
        }
    } else if symbolp(ps) {
        al_wrap((acc + 1))
    } else {
        acc
    }
}

/// Return the number of fixed leading parameters of a variadic function or `defmacro`, or -1 when the
/// parameter list is fixed-arity. A dotted tail `(a . xs)` counts as variadic only for `defmacro`, so
/// ordinary dotted-tail functions keep the same shape Python, JS, TS, Rust, and Go give them.
pub fn xar_fn_fixed_arity(ps: Val, allow_dot: Val, acc: Val) -> Val {
    if ps.is_none() {
        -1
    } else if pairp(ps) {
        if (symbolp(head(ps)) && (string_downcase(head(ps).to_string()) == "&rest")) {
            if pairp(tail(ps)) {
                acc
            } else {
                -1
            }
        } else {
            xar_fn_fixed_arity(tail(ps), allow_dot, al_wrap((acc + 1)))
        }
    } else if symbolp(ps) {
        if al_truthy(&(allow_dot)) {
            acc
        } else {
            -1
        }
    } else {
        -1
    }
}

/// Bind function or lambda parameters to fresh Erlang variables while collecting `-spec` types,
/// refinement predicates, and `!unique` notes (skipping the `&rest` marker itself).
pub fn xar_erl_bind_params_ex(ps: Val, is_macro: Val, env: Val, stbl: Val, acc_n: Val, acc_t: Val, acc_p: Val, acc_u: Val) -> Val {
    if ps.is_none() {
        (reverse(acc_n), reverse(acc_t), reverse(acc_p), reverse(acc_u), env)
    } else if pairp(ps) {
        if (symbolp(head(ps)) && (string_downcase(head(ps).to_string()) == "&rest")) {
            xar_erl_bind_params_ex(tail(ps), is_macro, env, stbl, acc_n, acc_t, acc_p, acc_u)
        } else {
            let (sym_2, has_ty, ty, has_pred, pred) = xar_split_typed_param(head(ps));
            let (nm, env2) = xar_erl_alloc_var(sym_2, env);
            let tys = if al_truthy(&(has_ty)) {
                xar_erl_render_type(xar_t21_bor_erase(ty), env, stbl, None)
            } else {
                None
            };
            let nacc_p = (if al_truthy(&(has_pred)) { cons(pred, acc_p) } else { acc_p });
            let nacc_u = if (al_truthy(&(has_ty)) && al_truthy(&(xar_ty_is_unique_p(ty)))) {
                cons(concat(nm, ": ", ty.to_string()), acc_u)
            } else {
                acc_u
            };
            xar_erl_bind_params_ex(tail(ps), is_macro, env2, stbl, cons(nm, acc_n), cons(tys, acc_t), nacc_p, nacc_u)
        }
    } else if symbolp(ps) {
        let (nm, env2) = xar_erl_alloc_var(ps, env);
        (reverse(cons(nm, acc_n)), reverse(cons(None, acc_t)), reverse(acc_p), reverse(acc_u), env2)
    } else {
        (reverse(acc_n), reverse(acc_t), reverse(acc_p), reverse(acc_u), env)
    }
}

/// Render a list of Alien type expressions into Erlang `-type`/`-spec` syntax strings.
pub fn xar_erl_render_type_list(tys: Val, env: Val, stbl: Val, tpset: Val, acc: Val) -> Val {
    if (!pairp(tys)) {
        reverse(acc)
    } else {
        xar_erl_render_type_list(tail(tys), env, stbl, tpset, cons(xar_erl_render_type(head(tys), env, stbl, tpset), acc))
    }
}

/// Resolve a user type reference in Erlang across module-qualified, module-local, and imported scopes,
/// returning `(values rendered-name is-remote)`.
pub fn xar_erl_resolve_type_atom(raw: Val, env: Val, stbl: Val) -> Val {
    let kw = (if env.is_none() { HashMap::new() } else { xar_erl_env_kw(env) });
    let low = string_downcase(raw);
    let cm = (if env.is_none() { None } else { xar_erl_env_curmod(env) });
    if ((!cm.is_none()) && al_truthy(&(xar_mod_has_type_p(cm, low, stbl)))) {
        (xar_erl_flat_fn_name(raw, cm, kw, stbl), None)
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
            let pfx = string_downcase((&raw[0..sl] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
            let mem = (&raw[al_wrap((sl + 1))..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
            let al = xar_erl_env_aliases(env);
            let tm = (if al.is_none() { pfx } else { al_map_get_or(al, pfx, pfx) });
            if al_truthy(&(xar_inline_mod_p(tm, stbl))) {
                (xar_erl_flat_fn_name(mem, tm, kw, stbl), None)
            } else {
                (concat(xar_erl_mod_atom(tm, kw), ":", xar_erl_atom_ident(mem, kw)), true)
            }
        } else if al_truthy(&({
            let uq = xar_erl_env_unqual(env);
            let tm = (if uq.is_none() { None } else { uq.get(low) });
            if (!tm.is_none()) {
                if al_truthy(&(xar_inline_mod_p(tm, stbl))) {
                    xar_mod_has_type_p(tm, low, stbl)
                } else {
                    None
                }
            } else {
                None
            }
        })) {
            (xar_erl_flat_fn_name(raw, xar_erl_env_unqual(env).get(low), kw, stbl), None)
        } else {
            (xar_erl_atom_ident(low, kw), None)
        }
    }
}

/// Convert a type parameter name to a valid Erlang type variable, mapping bare `_` to `_V` so `erlc` never rejects `-type t(_)`.
pub fn xar_erl_tvar_name(tp: Val) -> Val {
    let v = xar_erl_var_base(tp);
    if (v == "_") {
        "_V"
    } else {
        v
    }
}

/// Translate an Alien gradual type expression into idiomatic Erlang Dialyzer type syntax (`integer()`, `list(...)`, `fun(...)`, etc.).
pub fn xar_erl_render_type(ty0: Val, env: Val, stbl: Val, tpset: Val) -> Val {
    let ty = xar_canon_or_nil_ty(ty0);
    let eff_tp = xar_eff_tpset(tpset, stbl);
    let kw = (if env.is_none() { HashMap::new() } else { xar_erl_env_kw(env) });
    if al_truthy(&(xar_t12_sym_lit_p(ty))) {
        xar_t12_sym_union_erl(vec![xar_t12_sym_lit_name(ty)], kw, None)
    } else if al_truthy(&(xar_t12_refine_p(ty, stbl, xar_env_to_mod_ctx(env)))) {
        xar_erl_render_type(xar_t12_refine_base(ty), env, stbl, tpset)
    } else if al_truthy(&(xar_t15_record_p(ty))) {
        xar_t15_render_record(ty, "erl", kw, env, stbl, eff_tp)
    } else if al_truthy(&(xar_t18b_dyn_type_p(ty))) {
        xar_t18b_render_dyn_type(ty, "erl", kw, env, stbl, eff_tp)
    } else if al_truthy(&(xar_t15_projection_trait(ty, stbl))) {
        "term()"
    } else if symbolp(ty) {
        let (isb, nm) = xar_strip_bang(string_downcase(ty.to_string()));
        let raw_sym = if al_truthy(&(isb)) {
            (&ty.to_string()[1..ty.to_string().len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        } else {
            ty.to_string()
        };
        if ((!eff_tp.is_none()) && eff_tp.contains_key(nm)) {
            xar_erl_tvar_name(nm)
        } else if ((nm == "i64") || (nm == "int") || (nm == "fixnum")) {
            "integer()"
        } else if al_truthy(&(xar_str_eq2(nm, "num", "number"))) {
            "number()"
        } else if al_truthy(&(xar_str_eq2(nm, "f64", "float"))) {
            "float()"
        } else if al_truthy(&(xar_str_eq2(nm, "bool", "boolean"))) {
            "boolean()"
        } else if ((nm == "str") || (nm == "string") || (nm == "slice")) {
            "string()"
        } else if al_truthy(&(xar_str_eq2(nm, "sym", "symbol"))) {
            "atom()"
        } else if (nm == "pid") {
            "pid()"
        } else if ((nm == "any") || (nm == "val") || (nm == "t")) {
            "any()"
        } else if ((nm == "f64-vec") || (nm == "f32-vec")) {
            "list(float())"
        } else if ((nm == "i64-vec") || (nm == "i32-vec") || (nm == "u8-vec")) {
            "list(integer())"
        } else if ((nm == "list") || (nm == "vec") || (nm == "vector") || (nm == "pvec")) {
            "list()"
        } else if (nm == "map") {
            "map()"
        } else if (nm == "pair") {
            "{any(), any()}"
        } else if (nm == "tuple") {
            "tuple()"
        } else if (nm == "future") {
            "any()"
        } else {
            let (tatom, _rem) = xar_erl_resolve_type_atom(raw_sym, env, stbl);
            concat(tatom, "()")
        }
    } else if (pairp(ty) && symbolp(head(ty))) {
        let (isb, hn) = xar_strip_bang(string_downcase(head(ty).to_string()));
        let args = xar_strip_eff_type_args(tail(ty), hn, stbl, xar_env_to_mod_ctx(env));
        let raw_hd = if al_truthy(&(isb)) {
            (&head(ty).to_string()[1..head(ty).to_string().len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        } else {
            head(ty).to_string()
        };
        if (hn == "?") {
            let el = (if pairp(args) { xar_erl_render_type(head(args), env, stbl, eff_tp) } else { "any()" });
            concat(el, " | nil")
        } else if (hn == "tuple") {
            let ts = xar_erl_render_type_list(args, env, stbl, eff_tp, None);
            concat("{", string_join(ts, ", "), "}")
        } else if (hn == "future") {
            "any()"
        } else if ((hn == "list") || (hn == "vec") || (hn == "pvec")) {
            let el = (if pairp(args) { xar_erl_render_type(head(args), env, stbl, eff_tp) } else { "any()" });
            concat("list(", el, ")")
        } else if al_truthy(&(xar_prim_vec_head_p(hn))) {
            if (xar_prim_vec_len(args) < 0) {
                xar_erl_render_type(head(ty), env, stbl, eff_tp)
            } else {
                concat("list(", xar_erl_prim_vec_elem(hn), ")")
            }
        } else if (hn == "map") {
            let kt = (if pairp(args) { xar_erl_render_type(head(args), env, stbl, eff_tp) } else { "any()" });
            let vt = if (pairp(args) && pairp(tail(args))) {
                xar_erl_render_type(head(tail(args)), env, stbl, eff_tp)
            } else {
                "any()"
            };
            concat("#{", kt, " => ", vt, "}")
        } else if (hn == "pair") {
            let at = (if pairp(args) { xar_erl_render_type(head(args), env, stbl, eff_tp) } else { "any()" });
            let bt = if (pairp(args) && pairp(tail(args))) {
                xar_erl_render_type(head(tail(args)), env, stbl, eff_tp)
            } else {
                "any()"
            };
            concat("{", at, ", ", bt, "}")
        } else if (hn == "values") {
            let ts = xar_erl_render_type_list(args, env, stbl, eff_tp, None);
            if ts.is_none() {
                "{}"
            } else if tail(ts).is_none() {
                head(ts)
            } else {
                concat("{", string_join(ts, ", "), "}")
            }
        } else if al_truthy(&(xar_str_eq2(hn, "fn", "function"))) {
            let ps = if (pairp(args) && al_truthy(&(xar_proper_list_p(head(args))))) {
                xar_erl_render_type_list(head(args), env, stbl, eff_tp, None)
            } else {
                None
            };
            let rt = if (pairp(args) && pairp(tail(args))) {
                xar_erl_render_type(head(tail(args)), env, stbl, eff_tp)
            } else {
                "any()"
            };
            concat("fun((", string_join(ps, ", "), ") -> ", rt, ")")
        } else if (hn == "struct") {
            if (pairp(args) && tail(args).is_none()) {
                xar_erl_render_type(head(args), env, stbl, eff_tp)
            } else {
                "any()"
            }
        } else if (hn == "or") {
            let sn = xar_t12_sym_union_names(xar_flatten_or_args(args));
            if (!sn.is_none()) {
                xar_t12_sym_union_erl(sn, kw, None)
            } else {
                let ts = xar_dedup_strs(xar_erl_render_type_list(xar_flatten_or_args(args), env, stbl, eff_tp, None));
                if ts.is_none() {
                    "any()"
                } else {
                    string_join(ts, " | ")
                }
            }
        } else if (hn == "pid") {
            "pid()"
        } else {
            let (tatom, _rem) = xar_erl_resolve_type_atom(raw_hd, env, stbl);
            let ts = xar_erl_render_type_list(args, env, stbl, eff_tp, None);
            concat(tatom, "(", string_join(ts, ", "), ")")
        }
    } else {
        "any()"
    }
}

/// Prescan all top-level and module declarations to build function arity tables, `defvar` thunk tables, and the deduplicated `-export([...])` list.
pub fn xar_erl_collect_funs_loop(forms: Val, curmod: Val, mod_ctx: Val, kw: Val, stbl: Val, funs: Val, vars: Val, exps: Val, exp_seen: Val) -> Val {
    if forms.is_none() {
        (funs, vars, reverse(exps))
    } else {
        let f = head(forms);
        let rem = tail(forms);
        if (!(pairp(f) && symbolp(head(f)))) {
            xar_erl_collect_funs_loop(rem, curmod, mod_ctx, kw, stbl, funs, vars, exps, exp_seen)
        } else {
            let hn = head(f).to_string();
            let flen = xar_proper_list_len(f);
            if (hn == "import") {
                xar_erl_collect_funs_loop(rem, curmod, xar_mod_ctx_apply_import(mod_ctx, f, stbl), kw, stbl, funs, vars, exps, exp_seen)
            } else if ((hn == "module") && (flen >= 2) && symbolp(head(tail(f)))) {
                let mlow = string_downcase(head(tail(f)).to_string());
                let (f1, v1, e1) = xar_erl_collect_funs_loop(tail(tail(f)), mlow, xar_mod_ctx_empty(mlow), kw, stbl, funs, vars, None, exp_seen);
                let exps2 = xar_rev_append(e1, exps);
                let seen2 = xar_erl_add_seen_list(e1, exp_seen);
                xar_erl_collect_funs_loop(rem, curmod, mod_ctx, kw, stbl, f1, v1, exps2, seen2)
            } else if al_truthy(&(xar_impl_form_p(f))) {
                let (traw, _ty) = xar_impl_hdr(f);
                let tkey = xar_resolve_trait_key_ctx(traw, mod_ctx, stbl);
                let tmod = xar_trait_key_mod(tkey, stbl);
                let (mems, fwds) = if al_truthy(&(xar_t15_impl_p(f, None, stbl))) {
    xar_t15_erl_collect_impl_funs(f, tkey, curmod, kw, stbl)
} else {
    xar_impl_expansion_parts_in(f, tkey, curmod, stbl)
};
                let (f1, v1, e1) = xar_erl_collect_funs_loop(mems, curmod, mod_ctx, kw, stbl, funs, vars, None, exp_seen);
                let exps1 = xar_rev_append(e1, exps);
                let seen1 = xar_erl_add_seen_list(e1, exp_seen);
                if fwds.is_none() {
                    xar_erl_collect_funs_loop(rem, curmod, mod_ctx, kw, stbl, f1, v1, exps1, seen1)
                } else {
                    let (f2, v2, e2) = xar_erl_collect_funs_loop(fwds, tmod, xar_mod_ctx_empty(tmod), kw, stbl, f1, v1, None, seen1);
                    xar_erl_collect_funs_loop(rem, curmod, mod_ctx, kw, stbl, f2, v2, xar_rev_append(e2, exps1), xar_erl_add_seen_list(e2, seen1))
                }
            } else if ((flen >= 3) &&
                ((((hn == "def") || (hn == "defun") || (hn == "def-") || (hn == "defun-local")) &&
                        al_truthy(&(xar_fn_hdr_p(head(tail(f)))))) ||
                    ((hn == "defmacro") && symbolp(head(tail(f)))))) {
                let (_fsym, raw, _tps) = xar_split_fn_hdr(head(tail(f)));
                let low = string_downcase(raw);
                let is_mac = (hn == "defmacro");
                let plist = head(tail(tail(f)));
                let dar = (if al_truthy(&(is_mac)) { 0 } else { xar_t15_erl_where_arity(head(tail(f))) });
                let arity = al_wrap((dar + xar_erl_count_params_loop(plist, is_mac, 0)));
                let fix_k0 = xar_fn_fixed_arity(plist, is_mac, 0);
                let fix_k = (if (fix_k0 >= 0) { al_wrap((dar + fix_k0)) } else { fix_k0 });
                let ename = xar_erl_flat_fn_name(raw, curmod, kw, stbl);
                let key = (if curmod.is_none() { low } else { concat(curmod, "/", low) });
                let ea_key = concat(ename, "/", arity.to_string());
                let funs0 = map_put(map_put(funs, key, cons(ename, arity)), concat("__def_", ea_key), true);
                let funs1 = (if (fix_k >= 0) { map_put(funs0, concat("__var_macro_", key), fix_k) } else { funs0 });
                let is_pub = xar_str_eq2(hn, "def", "defun");
                let add_exp = (if al_truthy(&(is_pub)) { (!exp_seen.contains_key(ea_key)) } else { None });
                xar_erl_collect_funs_loop(rem, curmod, mod_ctx, kw, stbl, funs1, vars, (if al_truthy(&(add_exp)) { cons(ea_key, exps) } else { exps }), (if al_truthy(&(add_exp)) { map_put(exp_seen, ea_key, true) } else { exp_seen }))
            } else if ((hn == "defvar") && (flen >= 2) && symbolp(head(tail(f)))) {
                let raw = head(tail(f)).to_string();
                let low = string_downcase(raw);
                let ename = xar_erl_flat_fn_name(raw, curmod, kw, stbl);
                let key = (if curmod.is_none() { low } else { concat(curmod, "/", low) });
                let ea_key = concat(ename, "/0");
                let funs1 = map_put(funs, concat("__def_", ea_key), true);
                let vars1 = map_put(vars, key, ename);
                xar_erl_collect_funs_loop(rem, curmod, mod_ctx, kw, stbl, funs1, vars1, exps, exp_seen)
            } else {
                xar_erl_collect_funs_loop(rem, curmod, mod_ctx, kw, stbl, funs, vars, exps, exp_seen)
            }
        }
    }
}

/// Insert a list of exported `name/arity` keys into the export deduplication map.
pub fn xar_erl_add_seen_list(xs: Val, m: Val) -> Val {
    if xs.is_none() {
        m
    } else {
        xar_erl_add_seen_list(tail(xs), map_put(m, head(xs), true))
    }
}

/// Resolve a symbol call target to an Erlang local function, flattened inline-module function, or remote `mod:fn` call.
pub fn xar_erl_resolve_call_target(raw: Val, env: Val, stbl: Val) -> Val {
    let kw = xar_erl_env_kw(env);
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
        )))) {
        let pfx = string_downcase((&raw[0..sl] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
        let mem = (&raw[al_wrap((sl + 1))..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
        let al = xar_erl_env_aliases(env);
        let tm = (if al.is_none() { pfx } else { al_map_get_or(al, pfx, pfx) });
        if al_truthy(&(xar_inline_mod_p(tm, stbl))) {
            xar_erl_flat_fn_name(mem, tm, kw, stbl)
        } else {
            concat(xar_erl_mod_atom(tm, kw), ":", xar_erl_atom_ident(mem, kw))
        }
    } else {
        let low = string_downcase(raw);
        let cm = xar_erl_env_curmod(env);
        if ((!cm.is_none()) &&
            (al_truthy(&(xar_mod_has_def_p(cm, low, stbl))) ||
                xar_erl_env_funs(env).contains_key(concat(cm, "/", low)))) {
            xar_erl_flat_fn_name(raw, cm, kw, stbl)
        } else if al_truthy(&({
            let uq = xar_erl_env_unqual(env);
            if (!uq.is_none()) {
                (if (!uq.get(low).is_none()) { xar_inline_mod_p(uq.get(low), stbl) } else { None })
            } else {
                None
            }
        })) {
            xar_erl_flat_fn_name(raw, xar_erl_env_unqual(env).get(low), kw, stbl)
        } else {
            xar_erl_atom_ident(raw, kw)
        }
    }
}

/// Look up a function's prescanned `(erlang-name . arity)` pair so bare function-value references emit `fun name/arity`.
pub fn xar_erl_lookup_fun_entry(raw: Val, env: Val, stbl: Val) -> Val {
    let funs = xar_erl_env_funs(env);
    let kw = xar_erl_env_kw(env);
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
        )))) {
        let pfx = string_downcase((&raw[0..sl] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
        let meml = string_downcase((&raw[al_wrap((sl + 1))..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
        let al = xar_erl_env_aliases(env);
        let tm = (if al.is_none() { pfx } else { al_map_get_or(al, pfx, pfx) });
        funs.get(concat(tm, "/", meml))
    } else {
        let low = string_downcase(raw);
        let cm = xar_erl_env_curmod(env);
        let hit_cm = (if cm.is_none() { None } else { funs.get(concat(cm, "/", low)) });
        if (!hit_cm.is_none()) {
            hit_cm
        } else {
            let uq = xar_erl_env_unqual(env);
            let tm = (if uq.is_none() { None } else { uq.get(low) });
            let hit_uq = (if tm.is_none() { None } else { funs.get(concat(tm, "/", low)) });
            if (!hit_uq.is_none()) {
                hit_uq
            } else {
                funs.get(low)
            }
        }
    }
}

/// Look up the fixed leading parameter count of a variadic function or `defmacro` (`&rest` or dotted
/// tail) in scope, returning nil for fixed-arity callees.
pub fn xar_erl_lookup_var_macro(raw: Val, env: Val, stbl: Val) -> Val {
    let funs = xar_erl_env_funs(env);
    let kw = xar_erl_env_kw(env);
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
        )))) {
        let pfx = string_downcase((&raw[0..sl] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
        let meml = string_downcase((&raw[al_wrap((sl + 1))..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
        let al = xar_erl_env_aliases(env);
        let tm = (if al.is_none() { pfx } else { al_map_get_or(al, pfx, pfx) });
        funs.get(concat("__var_macro_", tm, "/", meml))
    } else {
        let low = string_downcase(raw);
        let cm = xar_erl_env_curmod(env);
        let hit_cm = (if cm.is_none() { None } else { funs.get(concat("__var_macro_", cm, "/", low)) });
        if (!hit_cm.is_none()) {
            hit_cm
        } else {
            let uq = xar_erl_env_unqual(env);
            let tm = (if uq.is_none() { None } else { uq.get(low) });
            let hit_uq = (if tm.is_none() { None } else { funs.get(concat("__var_macro_", tm, "/", low)) });
            if (!hit_uq.is_none()) {
                hit_uq
            } else {
                funs.get(concat("__var_macro_", low))
            }
        }
    }
}

/// Split rendered call arguments into `k` fixed leading arguments (padding with `nil` if short) plus
/// one Erlang list packing all remaining variadic arguments for a `&rest` macro call.
pub fn xar_erl_pack_var_args(avals: Val, k: Val, acc: Val) -> Val {
    if (k <= 0) {
        reverse(cons(concat("[", string_join(avals, ", "), "]"), acc))
    } else if avals.is_none() {
        xar_erl_pack_var_args(None, al_wrap((k - 1)), cons("nil", acc))
    } else {
        xar_erl_pack_var_args(tail(avals), al_wrap((k - 1)), cons(head(avals), acc))
    }
}

/// Pack an Erlang call's trailing arguments into one list after `k` fixed leading arguments, leaving
/// a fixed-arity callee and an under-applied call untouched.
pub fn xar_erl_pack_rest_args(avals: Val, k: Val) -> Val {
    if ((k < 0) || (xar_proper_list_len(avals) < k)) {
        avals
    } else {
        xar_erl_pack_var_args(avals, k, None)
    }
}

/// Look up a `defvar` binding in scope so value references emit a zero-arity thunk call `var()`.
pub fn xar_erl_lookup_var_def(raw: Val, env: Val) -> Val {
    let vars = xar_erl_env_vars(env);
    let low = string_downcase(raw);
    let cm = xar_erl_env_curmod(env);
    let hit_cm = (if cm.is_none() { None } else { vars.get(concat(cm, "/", low)) });
    if (!hit_cm.is_none()) {
        hit_cm
    } else {
        vars.get(low)
    }
}

/// Resolve ADT variant tag atom (clean idiomatic lowercase atom: None -> none, WorkResult -> work_result)
pub fn xar_erl_adt_tag(vmem: Val, kw: Val) -> Val {
    xar_erl_atom_ident(vmem, kw)
}

/// Resolve struct record name atom, keeping a top-level name whose own text contains a slash
/// (`|S/a|` -> `s_div_a`) intact instead of reading it as a `module/member` record.
pub fn xar_erl_struct_rec_name(raw: Val, env: Val, stbl: Val) -> Val {
    let kw = xar_erl_env_kw(env);
    let key = xar_stbl_resolve_key(raw, env, stbl);
    if key.is_none() {
        xar_erl_atom_ident(raw, kw)
    } else {
        let sl = xar_last_slash_loop(key, 0, key.len(), -1);
        if ((sl > 0) &&
            (al_wrap((sl + 1)) < key.len()) &&
            al_truthy(&(xar_mod_has_type_p(
                (&key[0..sl] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
                (&key[al_wrap((sl + 1))..key.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
                stbl
            )))) {
            let tm = (&key[0..sl] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
            let mem = (&key[al_wrap((sl + 1))..key.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
            xar_erl_flat_fn_name(mem, tm, kw, stbl)
        } else {
            xar_erl_atom_ident((if (string_downcase(raw) == key) { raw } else { key }), kw)
        }
    }
}

/// Render a quoted list as an Erlang `[...]` list literal, using `[... | Tail]` syntax on improper/dotted tails.
pub fn xar_erl_quote_list(xs: Val, kw: Val, acc: Val) -> Val {
    if xs.is_none() {
        xar_fmt_delim("[", "]", reverse(acc), "    ", None, 100)
    } else if (pairp(xs) && (!(symbolp(head(xs)) && al_eq(head(xs), sym("__xa_vec_lit"))))) {
        xar_erl_quote_list(tail(xs), kw, cons(xar_erl_render_quote(head(xs), kw), acc))
    } else {
        let tail_s = xar_erl_render_quote(xs, kw);
        concat("[", string_join(reverse(acc), ", "), " | ", tail_s, "]")
    }
}

/// Render a scalar quoted Alien datum into Erlang syntax.
// local
fn xar_erl_render_quote_atom(q: Val, kw: Val) -> String {
    if q.is_none() {
        "nil"
    } else if al_eq(q, true) {
        "true"
    } else if numberp(q) {
        q.to_string()
    } else if f64p(q) {
        xar_erl_f64_lit(q)
    } else if stringp(q) {
        xar_erl_escape_str(q)
    } else if symbolp(q) {
        xar_erl_atom_lit(q.to_string(), kw)
    } else {
        xar_erl_escape_str(format_sexp(q))
    }
}

/// Render quoted Alien data into Erlang literals iteratively without stack overflow or O(D^3) indentation blowup.
pub fn xar_erl_render_quote(q: Val, kw: Val) -> Val {
    let cfg = vec!["[", "]", "{al_vec, [", "]}", "[]", sym("erl-bar"), "[", " | ", "]"];
    xar_render_quote_iter(
        q,
        (|a| {
            xar_erl_render_quote_atom(a, kw)
        }),
        (|items, is_vec| {
            let s = xar_fmt_delim("[", "]", items, "    ", None, 100);
            if al_truthy(&(is_vec)) {
                concat("{al_vec, ", s, "}")
            } else {
                s
            }
        }),
        cfg
    )
}

/// Quasiquote renderer: tracks nesting depth so (unquote x) and (unquote-splicing xs) evaluate only at depth 1.
pub fn xar_erl_qq_list_has_splice_p(xs: Val) -> Val {
    if (!pairp(xs)) {
        None
    } else if (pairp(head(xs)) && symbolp(head(head(xs))) && al_eq(head(head(xs)), sym("unquote-splicing"))) {
        true
    } else {
        xar_erl_qq_list_has_splice_p(tail(xs))
    }
}

/// Render a splice-free quasiquoted list as an Erlang `[...]` (or `[... | Tail]`) list expression while
/// threading quasiquote nesting depth.
pub fn xar_erl_qq_plain_list(xs: Val, env: Val, stbl: Val, depth: Val, acc: Val) -> Val {
    if xs.is_none() {
        (concat("[", string_join(reverse(acc), ", "), "]"), xar_erl_env_used(env))
    } else if pairp(xs) {
        let (s, u1) = xar_erl_render_qq_depth(head(xs), env, stbl, depth);
        xar_erl_qq_plain_list(tail(xs), xar_erl_env_with_used(env, u1), stbl, depth, cons(s, acc))
    } else {
        let (ts, u1) = xar_erl_render_qq_depth(xs, env, stbl, depth);
        (concat("[", string_join(reverse(acc), ", "), " | ", ts, "]"), u1)
    }
}

/// Render a depth-1 quasiquoted list containing `unquote-splicing` by concatenating singleton lists and
/// spliced subexpressions with `++`.
pub fn xar_erl_qq_splice_parts(xs: Val, env: Val, stbl: Val, depth: Val, acc: Val) -> Val {
    if xs.is_none() {
        (concat("(", string_join(reverse(acc), " ++ "), ")"), xar_erl_env_used(env))
    } else if pairp(xs) {
        let it = head(xs);
        if ((depth == 1) &&
            pairp(it) &&
            symbolp(head(it)) &&
            al_eq(head(it), sym("unquote-splicing")) &&
            pairp(tail(it))) {
            let (s, u1) = xar_erl_expr(head(tail(it)), env, stbl, None, 0);
            xar_erl_qq_splice_parts(tail(xs), xar_erl_env_with_used(env, u1), stbl, depth, cons(s, acc))
        } else {
            let (s, u1) = xar_erl_render_qq_depth(it, env, stbl, depth);
            xar_erl_qq_splice_parts(tail(xs), xar_erl_env_with_used(env, u1), stbl, depth, cons(concat("[", s, "]"), acc))
        }
    } else {
        let (ts, u1) = xar_erl_render_qq_depth(xs, env, stbl, depth);
        (concat("(", string_join(reverse(cons(ts, acc)), " ++ "), ")"), u1)
    }
}

/// Render a quasiquoted template into Erlang expressions while tracking nesting depth so nested
/// quasiquotes emit `[quasiquote, ...]` / `[unquote, ...]` data rather than undefined calls.
pub fn xar_erl_render_qq_depth(q: Val, env: Val, stbl: Val, depth: Val) -> Val {
    let kw = xar_erl_env_kw(env);
    let u = xar_erl_env_used(env);
    if q.is_none() {
        ("nil", u)
    } else if al_eq(q, true) {
        ("true", u)
    } else if numberp(q) {
        (q.to_string(), u)
    } else if f64p(q) {
        (xar_erl_f64_lit(q), u)
    } else if stringp(q) {
        (xar_erl_escape_str(q), u)
    } else if symbolp(q) {
        (xar_erl_atom_lit(q.to_string(), kw), u)
    } else if vecp(q) {
        let (ls, u1) = xar_erl_qq_plain_list(xar_vec_to_list(q), env, stbl, depth, None);
        (concat("al_vec(", ls, ")"), u1)
    } else if pairp(q) {
        if (symbolp(head(q)) && al_eq(head(q), sym("unquote")) && pairp(tail(q))) {
            if (depth == 1) {
                xar_erl_expr(head(tail(q)), env, stbl, None, 0)
            } else {
                let (inner, u1) = xar_erl_render_qq_depth(head(tail(q)), env, stbl, al_wrap((depth - 1)));
                (concat("[unquote, ", inner, "]"), u1)
            }
        } else if (symbolp(head(q)) && al_eq(head(q), sym("unquote-splicing")) && pairp(tail(q))) {
            if (depth == 1) {
                xar_erl_expr(head(tail(q)), env, stbl, None, 0)
            } else {
                let (inner, u1) = xar_erl_render_qq_depth(head(tail(q)), env, stbl, al_wrap((depth - 1)));
                (concat("['unquote-splicing', ", inner, "]"), u1)
            }
        } else if (symbolp(head(q)) && al_eq(head(q), sym("quasiquote")) && pairp(tail(q))) {
            let (inner, u1) = xar_erl_render_qq_depth(head(tail(q)), env, stbl, al_wrap((depth + 1)));
            (concat("[quasiquote, ", inner, "]"), u1)
        } else if (symbolp(head(q)) && al_eq(head(q), sym("__xa_vec_lit"))) {
            let (ls, u1) = xar_erl_qq_plain_list(tail(q), env, stbl, depth, None);
            (concat("al_vec(", ls, ")"), u1)
        } else if ((depth == 1) && al_truthy(&(xar_erl_qq_list_has_splice_p(q)))) {
            xar_erl_qq_splice_parts(q, env, stbl, depth, None)
        } else {
            xar_erl_qq_plain_list(q, env, stbl, depth, None)
        }
    } else {
        (xar_erl_escape_str(format_sexp(q)), u)
    }
}

/// Render a top-level quasiquoted template (starting at nesting depth 1) into Erlang expressions.
pub fn xar_erl_render_qq(q: Val, env: Val, stbl: Val) -> Val {
    xar_erl_render_qq_depth(q, env, stbl, 1)
}

/// Zero-allocation check whether an Alien head name is guaranteed to evaluate to an Erlang boolean.
// local
fn xar_erl_bool_head_p(hn: String) -> bool {
    if (hn.len() == 0) {
        None
    } else {
        match al_at(hn, 0) {
            60 => {
                ((hn == "<") || (hn == "<="))
            }
            62 => {
                ((hn == ">") || (hn == ">="))
            }
            61 => {
                (hn == "=")
            }
            102 => {
                (
                    (hn == "fx<") ||
                    (
                        (hn == "fx<=") ||
                        (
                            (hn == "fx>") ||
                            (
                                (hn == "fx>=") ||
                                (
                                    (hn == "fx=") ||
                                    (
                                        (hn == "f64<") ||
                                        (
                                            (hn == "f64>") ||
                                            (
                                                (hn == "f64<=") ||
                                                (
                                                    (hn == "f64>=") ||
                                                    (
                                                        (hn == "f64=") ||
                                                        ((hn == "f64p") || ((hn == "futurep") || ((hn == "f64-vecp") || (hn == "f32-vecp"))))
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
            101 => {
                ((hn == "eq") || (hn == "equal"))
            }
            110 => {
                ((hn == "null") || ((hn == "not") || (hn == "numberp")))
            }
            112 => {
                ((hn == "pairp") || (hn == "pidp"))
            }
            115 => {
                ((hn == "symbolp") || (hn == "stringp"))
            }
            118 => {
                (hn == "vecp")
            }
            109 => {
                ((hn == "mapp") || (hn == "map-has"))
            }
            104 => {
                (hn == "has")
            }
            105 => {
                ((hn == "i64-vecp") || (hn == "i32-vecp"))
            }
            117 => {
                (hn == "u8-vecp")
            }
            _ => {
                None
            }
        }
    }
}

/// Determine whether an expression statically produces an Erlang boolean so `al_truthy(...)` wrapping can be omitted.
pub fn xar_erl_static_bool_p(expr: Val, env: Val) -> Val {
    if al_eq(expr, true) {
        xar_erl_env_rmap(env).get("t").is_none()
    } else if (!pairp(expr)) {
        None
    } else if (!symbolp(head(expr))) {
        None
    } else {
        let hn = head(expr).to_string();
        if (!xar_erl_env_rmap(env).get(hn).is_none()) {
            None
        } else if al_truthy(&(xar_str_eq2(hn, "and", "or"))) {
            if al_truthy(&(xar_proper_list_p(tail(expr)))) {
                xar_erl_all_static_bool_p(tail(expr), env)
            } else {
                None
            }
        } else {
            xar_erl_bool_head_p(hn)
        }
    }
}

/// Check that every operand in an `and`/`or` argument list is statically boolean so Erlang `andalso`/`orelse` suffices.
pub fn xar_erl_all_static_bool_p(xs: Val, env: Val) -> Val {
    if xs.is_none() {
        true
    } else if al_truthy(&(xar_erl_static_bool_p(head(xs), env))) {
        xar_erl_all_static_bool_p(tail(xs), env)
    } else {
        None
    }
}

/// Zero-allocation check whether an Alien operator lowers to a legal Erlang `when` guard expression in value position.
// local
fn xar_erl_guard_op_p(hn: String) -> bool {
    if (hn.len() == 0) {
        None
    } else {
        match al_at(hn, 0) {
            60 => {
                ((hn == "<") || (hn == "<="))
            }
            62 => {
                ((hn == ">") || (hn == ">="))
            }
            61 => {
                (hn == "=")
            }
            43 => {
                (hn == "+")
            }
            45 => {
                (hn == "-")
            }
            42 => {
                (hn == "*")
            }
            101 => {
                ((hn == "eq") || (hn == "equal"))
            }
            102 => {
                (
                    (hn == "fx<") ||
                    (
                        (hn == "fx<=") ||
                        (
                            (hn == "fx>") ||
                            (
                                (hn == "fx>=") ||
                                (
                                    (hn == "fx=") ||
                                    (
                                        (hn == "f64<") ||
                                        (
                                            (hn == "f64>") ||
                                            (
                                                (hn == "f64<=") ||
                                                ((hn == "f64>=") || ((hn == "f64=") || ((hn == "f64+") || ((hn == "f64-") || (hn == "f64*")))))
                                            )
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            }
            _ => {
                None
            }
        }
    }
}

/// Zero-allocation check whether a unary predicate head maps directly to a 1-arg Erlang guard BIF.
// local
fn xar_erl_guard_unary_pred_p(hn: String) -> bool {
    (
        (hn == "numberp") ||
        (
            (hn == "f64p") ||
            ((hn == "symbolp") || ((hn == "mapp") || ((hn == "pidp") || (hn == "stringp"))))
        )
    )
}

/// Recursively verify that every argument to a candidate Erlang guard operation is itself guard-safe
/// under the requested boolean-vs-value guard context.
pub fn xar_erl_guard_args_safe_in_p(xs: Val, env: Val, bool_ctx: Val) -> Val {
    if xs.is_none() {
        true
    } else if pairp(xs) {
        if al_truthy(&(xar_erl_guard_safe_in_p(head(xs), env, bool_ctx))) {
            xar_erl_guard_args_safe_in_p(tail(xs), env, bool_ctx)
        } else {
            None
        }
    } else {
        None
    }
}

/// Check whether an expression is safe in an Erlang `when` guard under `bool-ctx` (`t` for top-level
/// boolean guard position where `not`/`and`/`or` lower directly; `nil` for value position).
pub fn xar_erl_guard_safe_in_p(expr: Val, env: Val, bool_ctx: Val) -> Val {
    if (expr.is_none() || al_eq(expr, true) || numberp(expr) || f64p(expr) || stringp(expr)) {
        true
    } else if symbolp(expr) {
        (!xar_erl_env_rmap(env).get(expr.to_string()).is_none())
    } else if (pairp(expr) && symbolp(head(expr))) {
        let hn = head(expr).to_string();
        let args = tail(expr);
        if (hn == "quote") {
            true
        } else if (!xar_erl_env_rmap(env).get(hn).is_none()) {
            None
        } else if (hn == "not") {
            if al_truthy(&(bool_ctx)) {
                if (xar_proper_list_len(args) == 1) {
                    xar_erl_guard_safe_in_p(head(args), env, true)
                } else {
                    None
                }
            } else {
                None
            }
        } else if al_truthy(&(xar_str_eq2(hn, "and", "or"))) {
            if al_truthy(&(bool_ctx)) {
                if al_truthy(&(xar_proper_list_p(args))) {
                    xar_erl_guard_args_safe_in_p(args, env, true)
                } else {
                    None
                }
            } else {
                None
            }
        } else if ((hn == "null") || (hn == "pairp") || (hn == "vecp")) {
            if (xar_proper_list_len(args) == 1) {
                if al_truthy(&(xar_atom_expr_p(head(args)))) {
                    xar_erl_guard_safe_in_p(head(args), env, None)
                } else {
                    None
                }
            } else {
                None
            }
        } else if al_truthy(&(xar_erl_guard_unary_pred_p(hn))) {
            if (xar_proper_list_len(args) == 1) {
                xar_erl_guard_safe_in_p(head(args), env, None)
            } else {
                None
            }
        } else if (al_truthy(&(xar_erl_guard_op_p(hn))) && al_truthy(&(xar_proper_list_p(args)))) {
            xar_erl_guard_args_safe_in_p(args, env, None)
        } else {
            None
        }
    } else {
        None
    }
}

/// Check whether a `:when` guard expression can be emitted directly in an Erlang `when` clause without
/// violating BEAM guard restrictions.
pub fn xar_erl_guard_safe_p(expr: Val, env: Val) -> Val {
    xar_erl_guard_safe_in_p(expr, env, true)
}

/// Render a boolean condition expression (always evaluates to true/false)
pub fn xar_erl_cond_list(xs: Val, env: Val, stbl: Val, acc: Val) -> Val {
    if xs.is_none() {
        (reverse(acc), xar_erl_env_used(env))
    } else {
        let (s, u1) = xar_erl_cond(head(xs), env, stbl);
        xar_erl_cond_list(tail(xs), xar_erl_env_with_used(env, u1), stbl, cons(s, acc))
    }
}

/// Render an expression in Erlang boolean context using `not`/`andalso`/`orelse` and wrapping non-booleans in `al_truthy(...)`.
pub fn xar_erl_cond(expr: Val, env: Val, stbl: Val) -> Val {
    let hn = (if (pairp(expr) && symbolp(head(expr))) { head(expr).to_string() } else { "" });
    let local = (!xar_erl_env_rmap(env).get(hn).is_none());
    let args = (if pairp(expr) { tail(expr) } else { None });
    let n = xar_proper_list_len(args);
    if al_truthy(&(xar_t18_predicate_p(expr))) {
        xar_erl_expr(expr, env, stbl, None, 0)
    } else if ((!al_truthy(&(local))) && (hn == "not") && (n == 1)) {
        let (s, u1) = xar_erl_cond(head(args), env, stbl);
        (concat("(not ", s, ")"), u1)
    } else if ((!al_truthy(&(local))) && al_truthy(&(xar_str_eq2(hn, "and", "or"))) && (n >= 2)) {
        let (parts, u1) = xar_erl_cond_list(args, env, stbl, None);
        let op = (if (hn == "and") { "andalso" } else { "orelse" });
        (xar_fmt_bin_chain(parts, op, "    ", 96), u1)
    } else {
        let (s, u1) = xar_erl_expr(expr, env, stbl, None, 0);
        if al_truthy(&(xar_erl_static_bool_p(expr, env))) {
            (s, u1)
        } else {
            (concat("al_truthy(", s, ")"), u1)
        }
    }
}

/// Render each operand of an `and`/`or` guard list in BEAM-legal Erlang `when` guard context.
pub fn xar_erl_guard_expr_list(xs: Val, env: Val, stbl: Val, acc: Val) -> Val {
    if xs.is_none() {
        (reverse(acc), xar_erl_env_used(env))
    } else {
        let (s, u1) = xar_erl_guard_expr(head(xs), env, stbl);
        xar_erl_guard_expr_list(tail(xs), xar_erl_env_with_used(env, u1), stbl, cons(s, acc))
    }
}

/// Render a guard-safe expression in Erlang `when` context without ever calling local `al_truthy(...)`,
/// using inline `((X =/= nil) andalso (X =/= false))` for non-statically-boolean subexpressions.
pub fn xar_erl_guard_expr(expr: Val, env: Val, stbl: Val) -> Val {
    let hn = (if (pairp(expr) && symbolp(head(expr))) { head(expr).to_string() } else { "" });
    let local = (!xar_erl_env_rmap(env).get(hn).is_none());
    let args = (if pairp(expr) { tail(expr) } else { None });
    let n = xar_proper_list_len(args);
    if ((!al_truthy(&(local))) && (hn == "not") && (n == 1)) {
        let (s, u1) = xar_erl_guard_expr(head(args), env, stbl);
        (concat("(not ", s, ")"), u1)
    } else if ((!al_truthy(&(local))) && (hn == "and") && (n == 0)) {
        ("true", xar_erl_env_used(env))
    } else if ((!al_truthy(&(local))) && (hn == "or") && (n == 0)) {
        ("false", xar_erl_env_used(env))
    } else if ((!al_truthy(&(local))) && al_truthy(&(xar_str_eq2(hn, "and", "or"))) && (n == 1)) {
        xar_erl_guard_expr(head(args), env, stbl)
    } else if ((!al_truthy(&(local))) && al_truthy(&(xar_str_eq2(hn, "and", "or"))) && (n >= 2)) {
        let (parts, u1) = xar_erl_guard_expr_list(args, env, stbl, None);
        let op = (if (hn == "and") { " andalso " } else { " orelse " });
        (concat("(", string_join(parts, op), ")"), u1)
    } else {
        let (s, u1) = xar_erl_expr(expr, env, stbl, None, 0);
        if al_truthy(&(xar_erl_static_bool_p(expr, env))) {
            (s, u1)
        } else {
            (concat("((", s, " =/= nil) andalso (", s, " =/= false))"), u1)
        }
    }
}

/// Compute the Cartesian expansion of a pattern argument list so nested `(or ...)` patterns flatten into separate Erlang clauses.
pub fn xar_erl_pat_expand_list(pats: Val, acc: Val) -> Val {
    if (!pairp(pats)) {
        vec![reverse(acc)]
    } else {
        let alts = xar_erl_expand_or_pat(head(pats));
        xar_erl_pat_expand_list_alts(alts, tail(pats), acc, None)
    }
}

/// Helper folding each alternative of a head sub-pattern across the expanded tails of the remaining pattern arguments.
pub fn xar_erl_pat_expand_list_alts(alts: Val, rem: Val, acc: Val, out: Val) -> Val {
    if alts.is_none() {
        out
    } else {
        let sub = xar_erl_pat_expand_list(rem, cons(head(alts), acc));
        xar_erl_pat_expand_list_alts(tail(alts), rem, acc, xar_append_fast(out, sub))
    }
}

/// Flatten all branches of an `(or p1 p2 ...)` pattern into a single list of expanded alternative patterns.
pub fn xar_erl_expand_or_list(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else {
        xar_erl_expand_or_list(tail(xs), xar_append_fast(acc, xar_erl_expand_or_pat(head(xs))))
    }
}

/// Expand any `(or ...)` sub-patterns inside an Alien pattern into a list of concrete patterns Erlang `case`/`receive` accepts.
pub fn xar_erl_expand_or_pat(pat: Val) -> Val {
    if (!pairp(pat)) {
        vec![pat]
    } else if (symbolp(head(pat)) &&
        (al_eq(head(pat), sym("quote")) || al_eq(head(pat), sym("__xa_vec_lit")))) {
        vec![pat]
    } else if (symbolp(head(pat)) &&
        al_eq(head(pat), sym("or")) &&
        al_truthy(&(xar_proper_list_p(tail(pat))))) {
        if tail(pat).is_none() {
            vec![sym("_")]
        } else {
            xar_erl_expand_or_list(tail(pat), None)
        }
    } else if (symbolp(head(pat)) && al_truthy(&(xar_proper_list_p(tail(pat))))) {
        let arg_lists = xar_erl_pat_expand_list(tail(pat), None);
        xar_erl_prepend_head(head(pat), arg_lists, None)
    } else {
        vec![pat]
    }
}

/// Re-attach a constructor head symbol to each expanded argument tuple produced by `(or ...)` pattern expansion.
pub fn xar_erl_prepend_head(hd: Val, arg_lists: Val, acc: Val) -> Val {
    if arg_lists.is_none() {
        reverse(acc)
    } else {
        xar_erl_prepend_head(hd, tail(arg_lists), cons(cons(hd, head(arg_lists)), acc))
    }
}

/// Render a sequence of sub-patterns into Erlang patterns while threading pattern-local variable bindings for non-linear checks.
pub fn xar_erl_pat_list(pats: Val, env: Val, stbl: Val, is_adt: Val, pvars: Val, acc: Val) -> Val {
    if (!pairp(pats)) {
        (reverse(acc), env, pvars)
    } else {
        let (ps, env1, pv1) = xar_erl_render_pat(head(pats), env, stbl, is_adt, pvars);
        xar_erl_pat_list(tail(pats), env1, stbl, is_adt, pv1, cons(ps, acc))
    }
}

/// Render struct pattern fields as Erlang `#rec{field = Pat}` matches, omitting wildcard `_` slots.
pub fn xar_erl_pat_struct_fields(fields: Val, args: Val, env: Val, stbl: Val, is_adt: Val, pvars: Val, kw: Val, acc: Val) -> Val {
    if ((!pairp(fields)) || (!pairp(args))) {
        (reverse(acc), env, pvars)
    } else {
        let fname = xar_erl_atom_ident(head(fields).to_string(), kw);
        let apat = head(args);
        if (symbolp(apat) && (apat.to_string() == "_")) {
            xar_erl_pat_struct_fields(tail(fields), tail(args), env, stbl, is_adt, pvars, kw, acc)
        } else {
            let (ps, env1, pv1) = xar_erl_render_pat(apat, env, stbl, is_adt, pvars);
            xar_erl_pat_struct_fields(tail(fields), tail(args), env1, stbl, is_adt, pv1, kw, cons(concat(fname, " = ", ps), acc))
        }
    }
}

/// Render an Alien pattern (literals, variables, cons/list/vec, ADT tagged tuples, or `#record{}`) into native Erlang pattern syntax.
pub fn xar_erl_render_pat(pat: Val, env: Val, stbl: Val, is_adt: Val, pvars: Val) -> Val {
    let kw = xar_erl_env_kw(env);
    if pat.is_none() {
        ("nil", env, pvars)
    } else if al_eq(pat, true) {
        ((if al_truthy(&(is_adt)) { "_" } else { "true" }), env, pvars)
    } else if numberp(pat) {
        (pat.to_string(), env, pvars)
    } else if f64p(pat) {
        (xar_erl_f64_lit(pat), env, pvars)
    } else if stringp(pat) {
        (xar_erl_escape_str(pat), env, pvars)
    } else if symbolp(pat) {
        let nm = pat.to_string();
        if (nm == "_") {
            ("_", env, pvars)
        } else if (nm == "nil") {
            ("nil", env, pvars)
        } else if (nm == "t") {
            ((if al_truthy(&(is_adt)) { "_" } else { "true" }), env, pvars)
        } else if al_truthy(&(xar_adt_zero_field_in_p(pat, env, stbl))) {
            let (_ak, _bk, vmem, _tm) = xar_resolve_adt_var(nm, env, stbl);
            (concat("{", xar_erl_adt_tag(vmem, kw), "}"), env, pvars)
        } else if (!pvars.get(nm).is_none()) {
            (pvars.get(nm), env, pvars)
        } else {
            let (vnm, env1) = xar_erl_alloc_var(pat, env);
            (vnm, env1, map_put(pvars, nm, vnm))
        }
    } else if (!pairp(pat)) {
        ("_", env, pvars)
    } else if (symbolp(head(pat)) && al_eq(head(pat), sym("quote"))) {
        (xar_erl_render_quote((if pairp(tail(pat)) { head(tail(pat)) } else { None }), kw), env, pvars)
    } else if (symbolp(head(pat)) && al_eq(head(pat), sym("__xa_vec_lit"))) {
        let (els, env1, pv1) = xar_erl_pat_list(tail(pat), env, stbl, is_adt, pvars, None);
        (concat("{al_vec, [", string_join(els, ", "), "]}"), env1, pv1)
    } else if symbolp(head(pat)) {
        let hn = head(pat).to_string();
        let args = tail(pat);
        if ((hn == "cons") && (xar_proper_list_len(args) == 2)) {
            let (hs, env1, pv1) = xar_erl_render_pat(head(args), env, stbl, is_adt, pvars);
            let (ts, env2, pv2) = xar_erl_render_pat(head(tail(args)), env1, stbl, is_adt, pv1);
            (concat("[", hs, " | ", ts, "]"), env2, pv2)
        } else if (hn == "list") {
            let (els, env1, pv1) = xar_erl_pat_list(args, env, stbl, is_adt, pvars, None);
            (concat("[", string_join(els, ", "), "]"), env1, pv1)
        } else if (hn == "vec") {
            let (els, env1, pv1) = xar_erl_pat_list(args, env, stbl, is_adt, pvars, None);
            (concat("{al_vec, [", string_join(els, ", "), "]}"), env1, pv1)
        } else if al_truthy(&(xar_adt_ctor_head_p(hn, env, stbl))) {
            let (_ak, _bk, vmem, _tm) = xar_resolve_adt_var(hn, env, stbl);
            let (els, env1, pv1) = xar_erl_pat_list(args, env, stbl, is_adt, pvars, None);
            let tag = xar_erl_adt_tag(vmem, kw);
            if els.is_none() {
                (concat("{", tag, "}"), env1, pv1)
            } else {
                (concat("{", tag, ", ", string_join(els, ", "), "}"), env1, pv1)
            }
        } else if al_truthy(&(xar_stbl_has_in_p(hn, env, stbl))) {
            let rname = xar_erl_struct_rec_name(hn, env, stbl);
            let fields = xar_stbl_get_fields_in(hn, env, stbl);
            let (fls, env1, pv1) = xar_erl_pat_struct_fields(fields, args, env, stbl, is_adt, pvars, kw, None);
            (concat("#", rname, "{", string_join(fls, ", "), "}"), env1, pv1)
        } else {
            ("_", env, pvars)
        }
    } else {
        ("_", env, pvars)
    }
}

/// Render a list of argument expressions into Erlang expression strings while threading the used-variable set.
pub fn xar_erl_expr_list(xs: Val, env: Val, stbl: Val, acc: Val) -> Val {
    if xs.is_none() {
        (reverse(acc), xar_erl_env_used(env))
    } else if pairp(xs) {
        let (s, u1) = xar_erl_expr(head(xs), env, stbl, None, 0);
        xar_erl_expr_list(tail(xs), xar_erl_env_with_used(env, u1), stbl, cons(s, acc))
    } else {
        let (s, u1) = xar_erl_expr(xs, env, stbl, None, 0);
        (reverse(cons(s, acc)), u1)
    }
}

/// Left-fold rendered operands with an Erlang binary infix operator, parenthesizing each step to preserve Lisp precedence.
pub fn xar_erl_fold_bin(op: Val, vals: Val, acc: Val) -> Val {
    if vals.is_none() {
        acc
    } else {
        xar_erl_fold_bin(op, tail(vals), concat("(", acc, " ", op, " ", head(vals), ")"))
    }
}

/// Expand 2+ comparison operands into pairwise Erlang `andalso`-chained comparisons.
pub fn xar_erl_fold_cmp(op: Val, vals: Val, acc: Val) -> Val {
    if (vals.is_none() || tail(vals).is_none()) {
        if acc.is_none() {
            "true"
        } else if tail(acc).is_none() {
            head(acc)
        } else {
            concat("(", string_join(reverse(acc), " andalso "), ")")
        }
    } else {
        xar_erl_fold_cmp(op, tail(vals), cons(concat("(", head(vals), " ", op, " ", head(tail(vals)), ")"), acc))
    }
}

/// Map Alien arithmetic and bitwise primitives to Erlang infix operators (`+`, `-`, `*`, `/`, `band`, `bor`, `bxor`, `bsl`, `bsr`).
pub fn xar_erl_infix_op(hn: Val) -> Val {
    if ((hn == "+") || (hn == "fx+") || (hn == "f64+")) {
        "+"
    } else if ((hn == "-") || (hn == "fx-") || (hn == "f64-")) {
        "-"
    } else if ((hn == "*") || (hn == "fx*") || (hn == "f64*")) {
        "*"
    } else if (hn == "f64/") {
        "/"
    } else if (hn == "fxand") {
        "band"
    } else if (hn == "fxor") {
        "bor"
    } else if (hn == "fxxor") {
        "bxor"
    } else if (hn == "fxshl") {
        "bsl"
    } else if (hn == "fxshr") {
        "bsr"
    } else {
        None
    }
}

/// Map Alien ordering and equality primitives to Erlang comparison operators (`<`, `=<`, `>`, `>=`, `==`, `=:=`).
pub fn xar_erl_cmp_op(hn: Val) -> Val {
    if ((hn == "<") || (hn == "fx<") || (hn == "f64<")) {
        "<"
    } else if ((hn == "<=") || (hn == "fx<=") || (hn == "f64<=")) {
        "=<"
    } else if ((hn == ">") || (hn == "fx>") || (hn == "f64>")) {
        ">"
    } else if ((hn == ">=") || (hn == "fx>=") || (hn == "f64>=")) {
        ">="
    } else if ((hn == "=") || (hn == "f64=")) {
        "=="
    } else if ((hn == "fx=") || (hn == "eq") || (hn == "equal")) {
        "=:="
    } else {
        None
    }
}

/// Render sequence of expressions (progn / body). If in-seq is nil and >1 expr, wrap in begin..end.
pub fn xar_erl_render_seq_items(exprs: Val, env: Val, stbl: Val, lvl: Val, acc: Val) -> Val {
    if (!pairp(exprs)) {
        (reverse(acc), xar_erl_env_used(env))
    } else {
        let is_last = (!pairp(tail(exprs)));
        let (s, u1) = xar_erl_expr(head(exprs), env, stbl, is_last, lvl);
        xar_erl_render_seq_items(tail(exprs), xar_erl_env_with_used(env, u1), stbl, lvl, cons(s, acc))
    }
}

/// Render a sequence of expressions as comma-separated Erlang statements, wrapping multi-expression bodies in `begin ... end` when needed.
pub fn xar_erl_render_body(exprs: Val, env: Val, stbl: Val, in_seq: Val, lvl: Val) -> Val {
    let pad = xar_indent(lvl);
    if (!pairp(exprs)) {
        ("nil", xar_erl_env_used(env))
    } else if (!pairp(tail(exprs))) {
        xar_erl_expr(head(exprs), env, stbl, in_seq, lvl)
    } else {
        let (items, u1) = xar_erl_render_seq_items(exprs, env, stbl, (if al_truthy(&(in_seq)) { lvl } else { al_wrap((lvl + 1)) }), None);
        let sep = concat(",\n", xar_indent((if al_truthy(&(in_seq)) { lvl } else { al_wrap((lvl + 1)) })));
        if al_truthy(&(in_seq)) {
            (string_join(items, sep), u1)
        } else {
            (concat("begin\n", xar_indent(al_wrap((lvl + 1))), string_join(items, sep), "\n", pad, "end"), u1)
        }
    }
}

/// let / par-let (parallel RHS evaluation in outer-env, fresh LHS vars)
pub fn xar_erl_let_prep(bnds: Val, outer_env: Val, bind_env: Val, stbl: Val, lvl: Val, acc: Val) -> Val {
    if bnds.is_none() {
        (reverse(acc), bind_env)
    } else {
        let b = head(bnds);
        let lhs = (if pairp(b) { head(b) } else { b });
        let rhs = (if (pairp(b) && pairp(tail(b))) { head(tail(b)) } else { None });
        let (rstr, u1) = xar_erl_expr(rhs, xar_erl_env_with_used(outer_env, xar_erl_env_used(bind_env)), stbl, None, lvl);
        let benv1 = xar_erl_env_with_used(bind_env, u1);
        let (sym_2, _ht, _ty) = xar_split_let_lhs(lhs);
        let (nm, benv2) = xar_erl_alloc_var(sym_2, benv1);
        xar_erl_let_prep(tail(bnds), outer_env, benv2, stbl, lvl, cons(concat(nm, " = ", rstr), acc))
    }
}

/// Render `(let ...)` / `(par-let ...)` in Erlang by evaluating RHS forms in the outer scope before binding fresh LHS variables.
pub fn xar_erl_render_let(bnds: Val, body: Val, is_par: Val, env: Val, stbl: Val, in_seq: Val, lvl: Val) -> Val {
    if (bnds.is_none() || (!al_truthy(&(xar_proper_list_p(bnds))))) {
        xar_erl_render_body(body, env, stbl, in_seq, lvl)
    } else {
        let ilvl = (if al_truthy(&(in_seq)) { lvl } else { al_wrap((lvl + 1)) });
        let (assigns, env2) = xar_erl_let_prep(bnds, env, env, stbl, ilvl, None);
        let (bstr, u2) = xar_erl_render_body(body, env2, stbl, true, ilvl);
        let pad = xar_indent(ilvl);
        let sep = concat(",\n", pad);
        let cmt = (if al_truthy(&(is_par)) { concat("% par-let\n", pad) } else { "" });
        let seq = concat(cmt, string_join(assigns, sep), sep, bstr);
        if al_truthy(&(in_seq)) {
            (seq, u2)
        } else {
            (concat("begin\n", pad, seq, "\n", xar_indent(lvl), "end"), u2)
        }
    }
}

/// let* (sequential bindings)
pub fn xar_erl_letstar_loop(bnds: Val, env: Val, stbl: Val, lvl: Val, acc: Val) -> Val {
    if bnds.is_none() {
        (reverse(acc), env)
    } else {
        let b = head(bnds);
        let lhs = (if pairp(b) { head(b) } else { b });
        let rhs = (if (pairp(b) && pairp(tail(b))) { head(tail(b)) } else { None });
        let (rstr, u1) = xar_erl_expr(rhs, env, stbl, None, lvl);
        let env1 = xar_erl_env_with_used(env, u1);
        let (sym_2, _ht, _ty) = xar_split_let_lhs(lhs);
        let (nm, env2) = xar_erl_alloc_var(sym_2, env1);
        xar_erl_letstar_loop(tail(bnds), env2, stbl, lvl, cons(concat(nm, " = ", rstr), acc))
    }
}

/// Render sequential `(let* ...)` bindings in Erlang, wrapping in `begin ... end` when outside a statement sequence.
pub fn xar_erl_render_letstar(bnds: Val, body: Val, env: Val, stbl: Val, in_seq: Val, lvl: Val) -> Val {
    if (bnds.is_none() || (!al_truthy(&(xar_proper_list_p(bnds))))) {
        xar_erl_render_body(body, env, stbl, in_seq, lvl)
    } else {
        let ilvl = (if al_truthy(&(in_seq)) { lvl } else { al_wrap((lvl + 1)) });
        let (assigns, env2) = xar_erl_letstar_loop(bnds, env, stbl, ilvl, None);
        let (bstr, u2) = xar_erl_render_body(body, env2, stbl, true, ilvl);
        let pad = xar_indent(ilvl);
        let sep = concat(",\n", pad);
        let seq = concat(string_join(assigns, sep), sep, bstr);
        if al_truthy(&(in_seq)) {
            (seq, u2)
        } else {
            (concat("begin\n", pad, seq, "\n", xar_indent(lvl), "end"), u2)
        }
    }
}

/// bind / mv-let (multiple values via {values, A, B, ...})
pub fn xar_erl_bind_vars_loop(vars: Val, env: Val, acc: Val) -> Val {
    if vars.is_none() {
        (reverse(acc), env)
    } else {
        let (sym_2, _ht, _ty) = xar_split_let_lhs(head(vars));
        let (nm, env1) = xar_erl_alloc_var(sym_2, env);
        xar_erl_bind_vars_loop(tail(vars), env1, cons(nm, acc))
    }
}

/// Render `(mv-let ...)` / `(bind ...)` in Erlang by pattern-matching single results or `{values, ...}` tuples.
pub fn xar_erl_render_mvlet(vars: Val, prod: Val, body: Val, env: Val, stbl: Val, in_seq: Val, lvl: Val) -> Val {
    let ilvl = (if al_truthy(&(in_seq)) { lvl } else { al_wrap((lvl + 1)) });
    let (pstr, u1) = xar_erl_expr(prod, env, stbl, None, ilvl);
    let env1 = xar_erl_env_with_used(env, u1);
    if (vars.is_none() || (!al_truthy(&(xar_proper_list_p(vars))))) {
        let (bstr, u2) = xar_erl_render_body(body, env1, stbl, true, ilvl);
        let pad = xar_indent(ilvl);
        let seq = concat("_ = ", pstr, ",\n", pad, bstr);
        if al_truthy(&(in_seq)) {
            (seq, u2)
        } else {
            (concat("begin\n", pad, seq, "\n", xar_indent(lvl), "end"), u2)
        }
    } else {
        let (vnames, env2) = xar_erl_bind_vars_loop(vars, env1, None);
        let (bstr, u2) = xar_erl_render_body(body, env2, stbl, true, ilvl);
        let pad = xar_indent(ilvl);
        let lhs = if tail(vnames).is_none() {
            head(vnames)
        } else {
            concat("{values, ", string_join(vnames, ", "), "}")
        };
        let seq = concat(lhs, " = ", pstr, ",\n", pad, bstr);
        if al_truthy(&(in_seq)) {
            (seq, u2)
        } else {
            (concat("begin\n", pad, seq, "\n", xar_indent(lvl), "end"), u2)
        }
    }
}

/// if / cond (using case ... of true -> ...; false -> ... end so ANY expression is valid!)
/// Cap Erlang nested-case indentation at 200 levels (800 spaces, above all real files) to prevent O(N^2) space DoS.
// local
fn xar_erl_indent(lvl: i64) -> String {
    xar_indent((if (lvl > 200) { 200 } else { lvl }))
}

/// Tail-recursively prepend elements of REVS in reverse order onto TAIL.
// local
fn xar_erl_rev_append(revs: XarStrlist, tail_2: XarStrlist) -> XarStrlist {
    if revs.is_none() {
        tail_2
    } else {
        xar_erl_rev_append(tail(revs), cons(head(revs), tail_2))
    }
}

pub fn xar_erl_fmt_branch(cpad: Val, head_2: Val, bstr: Val, blvl: Val) -> Val {
    if al_truthy(&(xar_str_contains_p(bstr, "\n"))) {
        concat(cpad, head_2, " ->\n", xar_erl_indent(blvl), bstr)
    } else {
        concat(cpad, head_2, " -> ", bstr)
    }
}

/// True when `(cond . cls)` is guaranteed to emit a multi-line `case ... of\n...\nend` expression.
// local
fn xar_erl_cond_multiline_p(cls: Val, env: Val) -> bool {
    if (!pairp(cls)) {
        None
    } else if (!pairp(head(cls))) {
        xar_erl_cond_multiline_p(tail(cls), env)
    } else {
        let tst = head(head(cls));
        (!((al_eq(tst, true) && xar_erl_env_rmap(env).get("t").is_none()) ||
            (al_eq(tst, sym("else")) && xar_erl_env_rmap(env).get("else").is_none()) ||
            (pairp(tst) && al_eq(head(tst), sym("quote")) && al_eq(head(tail(tst)), true))))
    }
}

/// Push an Erlang `if` branch (`true`/`false`), unpacking nested `if`/multiline `cond` in O(1) stack.
// local
fn xar_erl_push_if_branch(cpad: String, head_2: String, expr: Val, blvl: i64, env: Val, rest: Val) -> Val {
    let ip = xar_if_parts(expr);
    if (!ip.is_none()) {
        cons(
            vec![sym("raw"), concat(cpad, head_2, " ->\n", xar_erl_indent(blvl))],
            cons(vec![sym("if-node"), al_at(ip, 0), al_at(ip, 1), al_at(ip, 2), blvl], rest)
        )
    } else if (pairp(expr) &&
        symbolp(head(expr)) &&
        al_eq(head(expr), sym("cond")) &&
        al_truthy(&(xar_erl_cond_multiline_p(tail(expr), env)))) {
        cons(
            vec![sym("raw"), concat(cpad, head_2, " ->\n", xar_erl_indent(blvl))],
            cons(vec![sym("cond-node"), tail(expr), blvl], rest)
        )
    } else {
        cons(vec![sym("branch"), cpad, head_2, expr, blvl], rest)
    }
}

/// Tail-recursively render arbitrarily deep nested Erlang `if`/`cond` expressions in O(1) stack and O(N) time.
// local
fn xar_erl_ifcond_loop(work: Val, env: Val, stbl: Val, acc: Val) -> Val {
    if work.is_none() {
        (bytes_concat(reverse(acc)), xar_erl_env_used(env))
    } else {
        let fr = head(work);
        let rem = tail(work);
        let tag = al_at(fr, 0);
        if al_eq(tag, sym("raw")) {
            xar_erl_ifcond_loop(rem, env, stbl, cons(al_at(fr, 1), acc))
        } else if al_eq(tag, sym("branch")) {
            let (bstr, u1) = xar_erl_expr(al_at(fr, 3), env, stbl, true, al_at(fr, 4));
            xar_erl_ifcond_loop(rem, xar_erl_env_with_used(env, u1), stbl, cons(xar_erl_fmt_branch(al_at(fr, 1), al_at(fr, 2), bstr, al_at(fr, 4)), acc))
        } else if al_eq(tag, sym("body")) {
            let es = al_at(fr, 1);
            let lvl = al_at(fr, 2);
            if (pairp(es) && tail(es).is_none()) {
                let e = head(es);
                let ip = xar_if_parts(e);
                if (!ip.is_none()) {
                    xar_erl_ifcond_loop(cons(vec![sym("if-node"), al_at(ip, 0), al_at(ip, 1), al_at(ip, 2), lvl], rem), env, stbl, acc)
                } else if (pairp(e) && symbolp(head(e)) && al_eq(head(e), sym("cond"))) {
                    xar_erl_ifcond_loop(cons(vec![sym("cond-node"), tail(e), lvl], rem), env, stbl, acc)
                } else {
                    let (bstr, u1) = xar_erl_render_body(es, env, stbl, true, lvl);
                    xar_erl_ifcond_loop(rem, xar_erl_env_with_used(env, u1), stbl, cons(bstr, acc))
                }
            } else {
                let (bstr, u1) = xar_erl_render_body(es, env, stbl, true, lvl);
                xar_erl_ifcond_loop(rem, xar_erl_env_with_used(env, u1), stbl, cons(bstr, acc))
            }
        } else if al_eq(tag, sym("if-node")) {
            let tst = al_at(fr, 1);
            let thn = al_at(fr, 2);
            let els = al_at(fr, 3);
            let lvl = al_at(fr, 4);
            let (cstr, u1) = xar_erl_cond(tst, env, stbl);
            let env1 = xar_erl_env_with_used(env, u1);
            let blvl = al_wrap((lvl + 2));
            let pad = xar_erl_indent(lvl);
            let cpad = xar_erl_indent(al_wrap((lvl + 1)));
            let w1 = xar_erl_push_if_branch(cpad, "false", els, blvl, env1, cons(vec![sym("raw"), concat("\n", pad, "end")], rem));
            let w2 = xar_erl_push_if_branch(cpad, "true", thn, blvl, env1, cons(vec![sym("raw"), ";\n"], w1));
            xar_erl_ifcond_loop(w2, env1, stbl, cons(concat("case ", xar_indent_cont(cstr, pad), " of\n"), acc))
        } else {
            let clauses = al_at(fr, 1);
            let lvl = al_at(fr, 2);
            if (!pairp(clauses)) {
                xar_erl_ifcond_loop(rem, env, stbl, cons("nil", acc))
            } else {
                let cl = head(clauses);
                let crem = tail(clauses);
                if (!pairp(cl)) {
                    xar_erl_ifcond_loop(cons(vec![sym("cond-node"), crem, lvl], rem), env, stbl, acc)
                } else {
                    let test = head(cl);
                    let body = tail(cl);
                    if ((al_eq(test, true) && xar_erl_env_rmap(env).get("t").is_none()) ||
                        (al_eq(test, sym("else")) && xar_erl_env_rmap(env).get("else").is_none()) ||
                        (pairp(test) && al_eq(head(test), sym("quote")) && al_eq(head(tail(test)), true))) {
                        if body.is_none() {
                            xar_erl_ifcond_loop(rem, env, stbl, cons("true", acc))
                        } else {
                            xar_erl_ifcond_loop(cons(vec![sym("body"), body, lvl], rem), env, stbl, acc)
                        }
                    } else if body.is_none() {
                        let (ts, u1) = xar_erl_expr(test, env, stbl, None, 0);
                        let (vnm, env1) = xar_erl_fresh_tmp("AlCond", xar_erl_env_with_used(env, u1));
                        let pad = xar_erl_indent(lvl);
                        let cpad = xar_erl_indent(al_wrap((lvl + 1)));
                        xar_erl_ifcond_loop(cons(
                            vec![sym("cond-node"), crem, al_wrap((lvl + 1))],
                            cons(vec![sym("raw"), concat("\n", pad, "end")], rem)
                        ), env1, stbl, cons(
                            concat("case ", ts, " of\n", cpad, vnm, " when ", vnm, " =/= nil, ", vnm, " =/= false -> ", vnm, ";\n", cpad, "_ -> "),
                            acc
                        ))
                    } else {
                        let (cstr, u1) = xar_erl_cond(test, env, stbl);
                        let env1 = xar_erl_env_with_used(env, u1);
                        let clvl = al_wrap((lvl + 1));
                        let pad = xar_erl_indent(lvl);
                        let cpad = xar_erl_indent(al_wrap((lvl + 1)));
                        xar_erl_ifcond_loop(cons(
                            vec![sym("body"), body, clvl],
                            cons(
                                vec![sym("raw"), concat(";\n", cpad, "false -> ")],
                                cons(vec![sym("cond-node"), crem, clvl], cons(vec![sym("raw"), concat("\n", pad, "end")], rem))
                            )
                        ), env1, stbl, cons(concat("case ", xar_indent_cont(cstr, pad), " of\n", cpad, "true -> "), acc))
                    }
                }
            }
        }
    }
}

/// Render `(if ...)` as an Erlang `case <cond> of true -> ...; false -> ... end` in O(1) stack and O(N) time.
pub fn xar_erl_render_if(tst: Val, thn: Val, els: Val, env: Val, stbl: Val, lvl: Val) -> Val {
    xar_erl_ifcond_loop(vec![vec![sym("if-node"), tst, thn, els, lvl]], env, stbl, None)
}

/// Render `(cond ...)` clauses as nested Erlang `case` expressions in O(1) stack and O(N) time.
pub fn xar_erl_render_cond_loop(clauses: Val, env: Val, stbl: Val, lvl: Val) -> Val {
    xar_erl_ifcond_loop(vec![vec![sym("cond-node"), clauses, lvl]], env, stbl, None)
}

/// Format an Erlang delimited list or argument list (never emitting a trailing comma) aligned to indent LVL.
pub fn xar_erl_fmt_delim(open: String, close: String, items: XarStrlist, lvl: i64, limit: i64) -> String {
    xar_indent_cont(xar_fmt_delim(open, close, items, "    ", None, limit), xar_erl_indent(lvl))
}

/// Find the index right after the last non-static-bool operand in an `and`/`or` list (O(N), tail-recursive).
// local
fn xar_erl_bool_tail_start(xs: Val, env: Val, idx: i64, last_nb: i64) -> i64 {
    if (!pairp(xs)) {
        al_wrap((last_nb + 1))
    } else {
        let nxt = (if al_truthy(&(xar_erl_static_bool_p(head(xs), env))) { last_nb } else { idx });
        xar_erl_bool_tail_start(tail(xs), env, al_wrap((idx + 1)), nxt)
    }
}

/// Assemble outer multiline `and`/`or` frames in O(N) using prefix/reversed-suffix lists and one bytes-concat.
// local
fn xar_erl_andor_ml_fold(frames: Val, mid: String, pfxs: XarStrlist, rev_sfxs: XarStrlist) -> String {
    if frames.is_none() {
        bytes_concat(append(pfxs, cons(mid, reverse(rev_sfxs))))
    } else {
        let fr = head(frames);
        let kind = fr[0];
        let a = fr[1];
        let b = fr[2];
        let pad = fr[3];
        let cpad = fr[4];
        let bpad = fr[5];
        if al_eq(kind, sym("and")) {
            xar_erl_andor_ml_fold(tail(frames), mid, cons(concat("case ", xar_indent_cont(a, pad), " of\n", cpad, "true ->\n", bpad), pfxs), cons(concat(";\n", cpad, "false -> nil\n", pad, "end"), rev_sfxs))
        } else {
            xar_erl_andor_ml_fold(tail(frames), mid, cons(
                concat("case ", a, " of\n", cpad, b, " when ", b, " =/= nil, ", b, " =/= false -> ", b, ";\n", cpad, "_ ->\n", bpad),
                pfxs
            ), cons(concat("\n", pad, "end"), rev_sfxs))
        }
    }
}

/// Tail-recursively fold inner `and`/`or` frames inline while <= 96 chars with no newline, then switch to O(N) multiline assembly.
// local
fn xar_erl_andor_fold(frames: Val, acc: String) -> String {
    if frames.is_none() {
        acc
    } else {
        let fr = head(frames);
        let kind = fr[0];
        let a = fr[1];
        let b = fr[2];
        let pad = fr[3];
        let cpad = fr[4];
        let bpad = fr[5];
        let can_inline = ((acc.len() <= 96) && (string_find(acc, "\n", 0) < 0));
        let inline = if al_truthy(&(can_inline)) {
            if al_eq(kind, sym("and")) {
                concat("case ", a, " of true -> ", acc, "; false -> nil end")
            } else {
                concat("case ", a, " of ", b, " when ", b, " =/= nil, ", b, " =/= false -> ", b, "; _ -> ", acc, " end")
            }
        } else {
            ""
        };
        if (al_truthy(&(can_inline)) && (inline.len() <= 96) && (string_find(inline, "\n", 0) < 0)) {
            xar_erl_andor_fold(tail(frames), inline)
        } else {
            let pfx = if al_eq(kind, sym("and")) {
                concat("case ", xar_indent_cont(a, pad), " of\n", cpad, "true ->\n", bpad)
            } else {
                concat("case ", a, " of\n", cpad, b, " when ", b, " =/= nil, ", b, " =/= false -> ", b, ";\n", cpad, "_ ->\n", bpad)
            };
            let sfx = if al_eq(kind, sym("and")) {
                concat(";\n", cpad, "false -> nil\n", pad, "end")
            } else {
                concat("\n", pad, "end")
            };
            xar_erl_andor_ml_fold(tail(frames), acc, vec![pfx], vec![sfx])
        }
    }
}

/// Tail-recursively evaluate `and`/`or` operands left-to-right and collect wrapper frames.
// local
fn xar_erl_andor_fwd(hn: String, args: Val, env: Val, stbl: Val, lvl: i64, idx: i64, bt_start: i64, frames: Val) -> Val {
    let pad = xar_erl_indent(lvl);
    let cpad = xar_erl_indent(al_wrap((lvl + 1)));
    let bpad = xar_erl_indent(al_wrap((lvl + 2)));
    if (!pairp(args)) {
        (xar_erl_andor_fold(frames, (if (hn == "and") { "true" } else { "nil" })), xar_erl_env_used(env))
    } else if (!pairp(tail(args))) {
        let (s, u1) = xar_erl_expr(head(args), env, stbl, None, lvl);
        (xar_erl_andor_fold(frames, s), u1)
    } else if (idx >= bt_start) {
        let (parts, u1) = xar_erl_expr_list(args, env, stbl, None);
        let op = (if (hn == "and") { "andalso" } else { "orelse" });
        let s = xar_indent_cont(xar_fmt_bin_chain(parts, op, "    ", 96), pad);
        (xar_erl_andor_fold(frames, s), u1)
    } else if (hn == "and") {
        let (cstr, u1) = xar_erl_cond(head(args), env, stbl);
        xar_erl_andor_fwd(hn, tail(args), xar_erl_env_with_used(env, u1), stbl, al_wrap((lvl + 2)), al_wrap((idx + 1)), bt_start, cons(vec![sym("and"), cstr, "", pad, cpad, bpad], frames))
    } else {
        let (fstr, u1) = xar_erl_expr(head(args), env, stbl, None, lvl);
        let (vnm, env1) = xar_erl_fresh_tmp("AlOr", xar_erl_env_with_used(env, u1));
        xar_erl_andor_fwd(hn, tail(args), env1, stbl, al_wrap((lvl + 2)), al_wrap((idx + 1)), bt_start, cons(vec![sym("or"), fstr, vnm, pad, cpad, bpad], frames))
    }
}

/// and / or in value position (preserves Alien deciding-operand semantics)
pub fn xar_erl_render_andor(hn: Val, args: Val, env: Val, stbl: Val, lvl: Val) -> Val {
    let fargs = xar_flatten_andor_args(hn, args, env);
    let bt_start = xar_erl_bool_tail_start(fargs, env, 0, -1);
    xar_erl_andor_fwd(hn, fargs, env, stbl, lvl, 0, bt_start, None)
}

/// case (Alien multi-key equality dispatch)
pub fn xar_erl_case_guard_list(vnm: Val, keys: Val, kw: Val, acc: Val) -> Val {
    if (!pairp(keys)) {
        string_join(reverse(acc), "; ")
    } else {
        xar_erl_case_guard_list(vnm, tail(keys), kw, cons(concat(vnm, " =:= ", xar_erl_render_quote(head(keys), kw)), acc))
    }
}

/// Render `(case ...)` datum arms into Erlang `case` clauses, using `when V =:= ...` guards for multi-key clauses and stopping at defaults.
pub fn xar_erl_render_case_clauses(clauses: Val, env: Val, stbl: Val, lvl: Val, has_def: Val, acc: Val) -> Val {
    if ((!pairp(clauses)) || al_truthy(&(has_def))) {
        let cpad = xar_indent(al_wrap((lvl + 1)));
        let final_acc = (if al_truthy(&(has_def)) { acc } else { cons(concat(cpad, "_ -> nil"), acc) });
        (reverse(final_acc), xar_erl_env_used(env))
    } else {
        let cl = head(clauses);
        let rem = tail(clauses);
        if (!pairp(cl)) {
            xar_erl_render_case_clauses(rem, env, stbl, lvl, has_def, acc)
        } else {
            let kpat = head(cl);
            let body = (if tail(cl).is_none() { vec![None] } else { tail(cl) });
            let cpad = xar_indent(al_wrap((lvl + 1)));
            let kw = xar_erl_env_kw(env);
            if al_truthy(&(xar_case_default_p(kpat))) {
                let (bstr, u1) = xar_erl_render_body(body, env, stbl, true, al_wrap((lvl + 1)));
                xar_erl_render_case_clauses(None, xar_erl_env_with_used(env, u1), stbl, lvl, true, cons(concat(cpad, "_ -> ", bstr), acc))
            } else if xar_case_keys(kpat).is_none() {
                xar_erl_render_case_clauses(rem, env, stbl, lvl, None, acc)
            } else {
                let keys = xar_case_keys(kpat);
                if tail(keys).is_none() {
                    let klit = xar_erl_render_quote(head(keys), kw);
                    let (bstr, u1) = xar_erl_render_body(body, env, stbl, true, al_wrap((lvl + 1)));
                    xar_erl_render_case_clauses(rem, xar_erl_env_with_used(env, u1), stbl, lvl, None, cons(concat(cpad, klit, " -> ", bstr), acc))
                } else {
                    let (vnm, env1) = xar_erl_fresh_tmp("AlCase", env);
                    let grd = xar_erl_case_guard_list(vnm, keys, kw, None);
                    let (bstr, u1) = xar_erl_render_body(body, env1, stbl, true, al_wrap((lvl + 1)));
                    xar_erl_render_case_clauses(rem, xar_erl_env_with_used(env1, u1), stbl, lvl, None, cons(concat(cpad, vnm, " when ", grd, " -> ", bstr), acc))
                }
            }
        }
    }
}

/// Render `(case ...)` as an Erlang `case <scrut> of ... end` expression, falling back to `nil` when clauses are empty.
pub fn xar_erl_render_case(scrut: Val, clauses: Val, env: Val, stbl: Val, lvl: Val) -> Val {
    let (sstr, u1) = xar_erl_expr(scrut, env, stbl, None, 0);
    let env1 = xar_erl_env_with_used(env, u1);
    let pad = xar_indent(lvl);
    if clauses.is_none() {
        (concat("begin _ = ", sstr, ", nil end"), u1)
    } else {
        let (cls, u2) = xar_erl_render_case_clauses(clauses, env1, stbl, lvl, None, None);
        (concat("case ", sstr, " of\n", string_join(cls, ";\n"), "\n", pad, "end"), u2)
    }
}

/// match (Alien structural/ADT pattern matching with :when guards and or-patterns)
pub fn xar_erl_pat_is_wild_p(pat: Val, env: Val, stbl: Val, is_adt: Val) -> Val {
    if al_eq(pat, sym("_")) {
        true
    } else if al_eq(pat, sym("else")) {
        true
    } else if (al_truthy(&(is_adt)) && al_eq(pat, true)) {
        true
    } else if symbolp(pat) {
        let nm = pat.to_string();
        (
            (!(nm == "nil")) &&
            ((!(nm == "t")) && (!(al_truthy(&(xar_adt_zero_field_in_p(pat, env, stbl))))))
        )
    } else {
        None
    }
}

/// Emit Erlang `case` clauses for each expanded pattern alternative, placing guard-safe `:when` tests in `when` and user-call guards in body fallbacks.
pub fn xar_erl_render_match_alts(alts: Val, has_g: Val, guard: Val, body: Val, rem_clauses: Val, env: Val, stbl: Val, is_adt: Val, lvl: Val, acc: Val) -> Val {
    if alts.is_none() {
        (acc, xar_erl_env_used(env))
    } else {
        let pat = head(alts);
        let cpad = xar_indent(al_wrap((lvl + 1)));
        let (pstr, env1, _pv) = xar_erl_render_pat(pat, env, stbl, is_adt, HashMap::new());
        if (!al_truthy(&(has_g))) {
            let (bstr, u2) = xar_erl_render_body(body, env1, stbl, true, al_wrap((lvl + 1)));
            xar_erl_render_match_alts(tail(alts), has_g, guard, body, rem_clauses, xar_erl_env_with_used(env, u2), stbl, is_adt, lvl, cons(concat(cpad, pstr, " -> ", bstr), acc))
        } else if al_truthy(&(xar_erl_guard_safe_p(guard, env1))) {
            let (gstr, u2) = xar_erl_guard_expr(guard, env1, stbl);
            let (bstr, u3) = xar_erl_render_body(body, xar_erl_env_with_used(env1, u2), stbl, true, al_wrap((lvl + 1)));
            xar_erl_render_match_alts(tail(alts), has_g, guard, body, rem_clauses, xar_erl_env_with_used(env, u3), stbl, is_adt, lvl, cons(concat(cpad, pstr, " when ", gstr, " -> ", bstr), acc))
        } else {
            let (gstr, u2) = xar_erl_cond(guard, env1, stbl);
            let env2 = xar_erl_env_with_used(env1, u2);
            let (bstr, u3) = xar_erl_render_body(body, env2, stbl, true, al_wrap((lvl + 2)));
            let (vnm, env3) = xar_erl_fresh_tmp("AlVal", xar_erl_env_with_used(env, u3));
            let (fstr, u4) = if rem_clauses.is_none() {
    ("nil", xar_erl_env_used(env3))
} else {
    xar_erl_render_match_on_var(vnm, rem_clauses, env3, stbl, is_adt, al_wrap((lvl + 2)))
};
            let pbind = (if (pstr == "_") { vnm } else { concat(pstr, " = ", vnm) });
            let bpad = xar_indent(al_wrap((lvl + 2)));
            let cl_s = concat(cpad, pbind, " ->\n", bpad, "case ", gstr, " of\n", bpad, "    true -> ", bstr, ";\n", bpad, "    false -> ", fstr, "\n", bpad, "end");
            xar_erl_render_match_alts(tail(alts), has_g, guard, body, rem_clauses, xar_erl_env_with_used(env, u4), stbl, is_adt, lvl, cons(cl_s, acc))
        }
    }
}

/// Walk `(match ...)` clauses expanding `(or ...)` patterns, stopping after an unguarded wildcard, and appending `_ -> nil` if non-exhaustive.
pub fn xar_erl_render_match_clauses(clauses: Val, env: Val, stbl: Val, is_adt: Val, lvl: Val, has_wild: Val, acc: Val) -> Val {
    if ((!pairp(clauses)) || al_truthy(&(has_wild))) {
        let cpad = xar_indent(al_wrap((lvl + 1)));
        let final_acc = (if al_truthy(&(has_wild)) { acc } else { cons(concat(cpad, "_ -> nil"), acc) });
        (reverse(final_acc), xar_erl_env_used(env))
    } else {
        let cl = head(clauses);
        let rem = tail(clauses);
        if (!pairp(cl)) {
            xar_erl_render_match_clauses(rem, env, stbl, is_adt, lvl, has_wild, acc)
        } else {
            let (pat, has_g, guard, raw_body) = xar_split_match_clause(cl);
            let body = (if raw_body.is_none() { vec![None] } else { raw_body });
            let alts = xar_erl_expand_or_pat(pat);
            let wild_now = (if (!al_truthy(&(has_g))) { xar_erl_pat_is_wild_p(pat, env, stbl, is_adt) } else { None });
            let (acc1, u1) = xar_erl_render_match_alts(alts, has_g, guard, body, rem, env, stbl, is_adt, lvl, acc);
            xar_erl_render_match_clauses((if al_truthy(&(wild_now)) { None } else { rem }), xar_erl_env_with_used(env, u1), stbl, is_adt, lvl, wild_now, acc1)
        }
    }
}

/// Emit a fallback `case Var of ... end` over remaining match clauses when a non-guard-safe `:when` predicate evaluates false.
pub fn xar_erl_render_match_on_var(vnm: Val, clauses: Val, env: Val, stbl: Val, is_adt: Val, lvl: Val) -> Val {
    let pad = xar_indent(lvl);
    let (cls, u1) = xar_erl_render_match_clauses(clauses, env, stbl, is_adt, lvl, None, None);
    (concat("case ", vnm, " of\n", string_join(cls, ";\n"), "\n", pad, "end"), u1)
}

/// Render `(match ...)` as a native Erlang `case` expression with ADT-aware pattern matching and `:when` guards.
pub fn xar_erl_render_match(scrut: Val, clauses: Val, env: Val, stbl: Val, lvl: Val) -> Val {
    let (sstr, u1) = xar_erl_expr(scrut, env, stbl, None, 0);
    let env1 = xar_erl_env_with_used(env, u1);
    let pad = xar_indent(lvl);
    if clauses.is_none() {
        (concat("begin _ = ", sstr, ", nil end"), u1)
    } else {
        let is_adt = xar_match_adt_in_p(clauses, env1, stbl);
        let (cls, u2) = xar_erl_render_match_clauses(clauses, env1, stbl, is_adt, lvl, None, None);
        (concat("case ", sstr, " of\n", string_join(cls, ";\n"), "\n", pad, "end"), u2)
    }
}

/// recv-match -> native Erlang `receive ... after ... end`!
pub fn xar_erl_find_wild_clause(clauses: Val, env: Val, stbl: Val, is_adt: Val) -> Val {
    if (!pairp(clauses)) {
        None
    } else {
        let cl = head(clauses);
        if pairp(cl) {
            let (pat, has_g, _g, raw_body) = xar_split_match_clause(cl);
            if ((!al_truthy(&(has_g))) && al_truthy(&(xar_erl_pat_is_wild_p(pat, env, stbl, is_adt)))) {
                if raw_body.is_none() {
                    vec![None]
                } else {
                    raw_body
                }
            } else {
                xar_erl_find_wild_clause(tail(clauses), env, stbl, is_adt)
            }
        } else {
            xar_erl_find_wild_clause(tail(clauses), env, stbl, is_adt)
        }
    }
}

/// Emit Erlang `receive` clauses for expanded `recv-match` patterns, falling back to a body check when a `:when` guard calls user functions.
pub fn xar_erl_render_recv_alts(alts: Val, has_g: Val, guard: Val, body: Val, wild_body: Val, env: Val, stbl: Val, is_adt: Val, lvl: Val, acc: Val) -> Val {
    if alts.is_none() {
        (acc, xar_erl_env_used(env))
    } else {
        let pat = head(alts);
        let cpad = xar_indent(al_wrap((lvl + 1)));
        let (pstr, env1, _pv) = xar_erl_render_pat(pat, env, stbl, is_adt, HashMap::new());
        if (!al_truthy(&(has_g))) {
            let (bstr, u2) = xar_erl_render_body(body, env1, stbl, true, al_wrap((lvl + 1)));
            xar_erl_render_recv_alts(tail(alts), has_g, guard, body, wild_body, xar_erl_env_with_used(env, u2), stbl, is_adt, lvl, cons(concat(cpad, pstr, " -> ", bstr), acc))
        } else if al_truthy(&(xar_erl_guard_safe_p(guard, env1))) {
            let (gstr, u2) = xar_erl_guard_expr(guard, env1, stbl);
            let (bstr, u3) = xar_erl_render_body(body, xar_erl_env_with_used(env1, u2), stbl, true, al_wrap((lvl + 1)));
            xar_erl_render_recv_alts(tail(alts), has_g, guard, body, wild_body, xar_erl_env_with_used(env, u3), stbl, is_adt, lvl, cons(concat(cpad, pstr, " when ", gstr, " -> ", bstr), acc))
        } else {
            let (gstr, u2) = xar_erl_cond(guard, env1, stbl);
            let env2 = xar_erl_env_with_used(env1, u2);
            let (bstr, u3) = xar_erl_render_body(body, env2, stbl, true, al_wrap((lvl + 2)));
            let (fstr, u4) = if (!wild_body.is_none()) {
    xar_erl_render_body(wild_body, xar_erl_env_with_used(env, u3), stbl, true, al_wrap((lvl + 2)))
} else {
    ("error(invalid_message)", u3)
};
            let bpad = xar_indent(al_wrap((lvl + 2)));
            let cl_s = concat(cpad, pstr, " ->\n", bpad, "case ", gstr, " of\n", bpad, "    true -> ", bstr, ";\n", bpad, "    false -> ", fstr, "\n", bpad, "end");
            xar_erl_render_recv_alts(tail(alts), has_g, guard, body, wild_body, xar_erl_env_with_used(env, u4), stbl, is_adt, lvl, cons(cl_s, acc))
        }
    }
}

/// Walk `recv-match` pattern clauses, expanding `(or ...)` patterns and rendering each into Erlang `receive` arms.
pub fn xar_erl_render_recv_clauses(clauses: Val, wild_body: Val, env: Val, stbl: Val, is_adt: Val, lvl: Val, acc: Val) -> Val {
    if (!pairp(clauses)) {
        (reverse(acc), xar_erl_env_used(env))
    } else {
        let cl = head(clauses);
        let rem = tail(clauses);
        if (!pairp(cl)) {
            xar_erl_render_recv_clauses(rem, wild_body, env, stbl, is_adt, lvl, acc)
        } else {
            let (pat, has_g, guard, raw_body) = xar_split_match_clause(cl);
            let body = (if raw_body.is_none() { vec![None] } else { raw_body });
            let alts = xar_erl_expand_or_pat(pat);
            let (acc1, u1) = xar_erl_render_recv_alts(alts, has_g, guard, body, wild_body, env, stbl, is_adt, lvl, acc);
            xar_erl_render_recv_clauses(rem, wild_body, xar_erl_env_with_used(env, u1), stbl, is_adt, lvl, acc1)
        }
    }
}

/// Render `(recv-match ...)` as a native Erlang `receive ... [after Timeout -> ...] end` block.
pub fn xar_erl_render_recv_match(args: Val, env: Val, stbl: Val, lvl: Val) -> Val {
    let (pcls, has_after, to_e, abody) = xar_split_recv_clauses(args, None);
    if (pcls.is_none() && (!al_truthy(&(has_after)))) {
        ("nil", xar_erl_env_used(env))
    } else {
        let is_adt = xar_match_adt_in_p(pcls, env, stbl);
        let wild_body = xar_erl_find_wild_clause(pcls, env, stbl, is_adt);
        let pad = xar_indent(lvl);
        let cpad = xar_indent(al_wrap((lvl + 1)));
        let (cls, u1) = xar_erl_render_recv_clauses(pcls, wild_body, env, stbl, is_adt, lvl, None);
        let env1 = xar_erl_env_with_used(env, u1);
        let pstr = (if cls.is_none() { "" } else { concat("\n", string_join(cls, ";\n")) });
        if (!al_truthy(&(has_after))) {
            (concat("receive", pstr, "\n", pad, "end"), u1)
        } else {
            let (tstr, u2) = xar_erl_expr(to_e, env1, stbl, None, 0);
            let (astr, u3) = xar_erl_render_body(abody, xar_erl_env_with_used(env1, u2), stbl, true, al_wrap((lvl + 1)));
            (concat("receive", pstr, "\n", pad, "after ", tstr, " ->\n", cpad, astr, "\n", pad, "end"), u3)
        }
    }
}

/// Pair alternating key/value expressions into `K => V` entries for an Erlang `#{...}` map literal.
pub fn xar_erl_map_pairs(vals: XarStrlist, acc: XarStrlist) -> XarStrlist {
    if vals.is_none() {
        reverse(acc)
    } else {
        let k = head(vals);
        let v = al_list_head_or(tail(vals), "nil");
        let rem = (if pairp(tail(vals)) { tail(tail(vals)) } else { None });
        xar_erl_map_pairs(rem, cons(concat(k, " => ", v), acc))
    }
}

/// Render `(spawn fn [args])` as an Erlang `spawn(fun() -> ... end)` expression, unboxing literal `(list ...)` arg lists directly.
pub fn xar_erl_render_spawn(args: Val, env: Val, stbl: Val) -> Val {
    let n = xar_proper_list_len(args);
    if (n == 0) {
        ("spawn(fun() -> nil end)", xar_erl_env_used(env))
    } else if (n == 1) {
        let fn_e = head(args);
        if (symbolp(fn_e) && xar_erl_env_rmap(env).get(fn_e.to_string()).is_none()) {
            (concat("spawn(fun() -> ", xar_erl_resolve_call_target(fn_e.to_string(), env, stbl), "() end)"), xar_erl_env_used(env))
        } else {
            let (fs, u1) = xar_erl_expr(fn_e, env, stbl, None, 0);
            (concat("spawn(fun() -> (", fs, ")() end)"), u1)
        }
    } else {
        let fn_e = head(args);
        let alst = head(tail(args));
        if (pairp(alst) &&
            symbolp(head(alst)) &&
            al_eq(head(alst), sym("list")) &&
            al_truthy(&(xar_proper_list_p(tail(alst))))) {
            let (avals, u1) = xar_erl_expr_list(tail(alst), env, stbl, None);
            if (symbolp(fn_e) && xar_erl_env_rmap(env).get(fn_e.to_string()).is_none()) {
                (concat("spawn(fun() -> ", xar_erl_resolve_call_target(fn_e.to_string(), env, stbl), "(", string_join(avals, ", "), ") end)"), u1)
            } else {
                let (fs, u2) = xar_erl_expr(fn_e, xar_erl_env_with_used(env, u1), stbl, None, 0);
                (concat("spawn(fun() -> (", fs, ")(", string_join(avals, ", "), ") end)"), u2)
            }
        } else {
            let (fs, u1) = xar_erl_expr(fn_e, env, stbl, None, 0);
            let (as_, u2) = xar_erl_expr(alst, xar_erl_env_with_used(env, u1), stbl, None, 0);
            (concat("spawn(fun() -> al_apply(", fs, ", ", as_, ") end)"), u2)
        }
    }
}

/// Render any Alien expression to Erlang syntax (atoms, vars, zero-field ADTs, `defvar` thunks, `fun f/n` refs, higher-order calls) threading used vars.
pub fn xar_erl_expr(expr: Val, env: Val, stbl: Val, in_seq: Val, lvl: Val) -> Val {
    let kw = xar_erl_env_kw(env);
    let u = xar_erl_env_used(env);
    if al_truthy(&(xar_t18_marker_p(expr))) {
        (xar_t18_expr(expr, env, stbl, "erl"), u)
    } else if expr.is_none() {
        ("nil", u)
    } else if (al_eq(expr, true) && xar_erl_env_rmap(env).get("t").is_none()) {
        ("true", u)
    } else if numberp(expr) {
        (expr.to_string(), u)
    } else if f64p(expr) {
        (xar_erl_f64_lit(expr), u)
    } else if stringp(expr) {
        (xar_erl_escape_str(expr), u)
    } else if symbolp(expr) {
        let raw = expr.to_string();
        let lhit = xar_erl_env_rmap(env).get(raw);
        if (!lhit.is_none()) {
            (lhit, u)
        } else if (raw == "nil") {
            ("nil", u)
        } else if (raw == "t") {
            ("true", u)
        } else if al_truthy(&(xar_adt_zero_field_in_p(expr, env, stbl))) {
            let (_ak, _bk, vmem, _tm) = xar_resolve_adt_var(raw, env, stbl);
            (concat("{", xar_erl_adt_tag(vmem, kw), "}"), u)
        } else if (!((xar_erl_lookup_var_def(raw, env)).is_none())) {
            (concat(xar_erl_lookup_var_def(raw, env), "()"), u)
        } else if (!((xar_erl_lookup_fun_entry(raw, env, stbl)).is_none())) {
            let fe = xar_erl_lookup_fun_entry(raw, env, stbl);
            (concat("fun ", head(fe), "/", tail(fe).to_string()), u)
        } else {
            (xar_erl_atom_lit(raw, kw), u)
        }
    } else if (!pairp(expr)) {
        (xar_erl_escape_str(format_sexp(expr)), u)
    } else if (!symbolp(head(expr))) {
        let (fs, u1) = xar_erl_expr(head(expr), env, stbl, None, 0);
        let (avals, u2) = xar_erl_expr_list(tail(expr), xar_erl_env_with_used(env, u1), stbl, None);
        (concat("(", fs, ")(", string_join(avals, ", "), ")"), u2)
    } else {
        xar_erl_call_expr(expr, env, stbl, in_seq, lvl)
    }
}

/// Render one `xar-cge-m-cond` dispatch row as `pre` + comma-joined Erlang arguments + `suf`, threading used vars.
// local
fn xar_erl_m_call(pre: Val, suf: Val, args: Val, env: Val, stbl: Val) -> Val {
    let (avals, u1) = xar_erl_expr_list(args, env, stbl, None);
    (concat(pre, string_join(avals, ", "), suf), u1)
}

/// Render actor, higher-order and control calls while threading used variables.
// local
fn xar_erl_render_control_call(hn: String, args: Val, n: i64, env: Val, stbl: Val, lvl: i64, kw: Val, u: Val) -> Val {
    xar_cge_m_cond(
        hn,
        n,
        xar_erl_m_call(args, env, stbl),
        "self"(0, "self"),
        (hn == "spawn")(xar_erl_render_spawn(args, env, stbl)),
        (("erlang:monitor(process, ")(")"))(1, "monitor"),
        "erlang:demonitor"(1, "demonitor"),
        ((hn == "send") && (n == 2))(
            {
                let (p, u1) = xar_erl_expr(head(args), env, stbl, None, 0);
                let (m, u2) = xar_erl_expr(head(tail(args)), xar_erl_env_with_used(env, u1), stbl, None, 0);
                (concat("(", p, " ! ", m, ")"), u2)
            }
        ),
        ((hn == "recv") && (n == 0))(
            {
                let (mv, env1) = xar_erl_fresh_tmp("AlMsg", env);
                (concat("receive ", mv, " -> ", mv, " end"), xar_erl_env_used(env1))
            }
        ),
        ((hn == "recv-timeout") && (n == 1))(
            {
                let (ms, u1) = xar_erl_expr(head(args), env, stbl, None, 0);
                let (mv, env1) = xar_erl_fresh_tmp("AlMsg", xar_erl_env_with_used(env, u1));
                (concat("receive ", mv, " -> ", mv, " after ", ms, " -> nil end"), xar_erl_env_used(env1))
            }
        ),
        (hn == "recv-match")(xar_erl_render_recv_match(args, env, stbl, lvl)),
        (hn == "lambda")(
            {
                let params = (if pairp(args) { head(args) } else { None });
                let rest = (if (pairp(args) && pairp(tail(args))) { tail(args) } else { vec![None] });
                let (_has_ret, _ret_ty, body) = xar_split_defun_body(rest);
                let (pnames, _pt, _pr, _pu, env1) = xar_erl_bind_params_ex(params, None, env, stbl, None, None, None, None);
                let (bstr, u1) = xar_erl_render_body(body, env1, stbl, true, al_wrap((lvl + 1)));
                (concat("fun(", string_join(pnames, ", "), ") -> ", bstr, " end"), u1)
            }
        ),
        ((hn == "funcall") && (n >= 1))(
            {
                let (fs, u1) = xar_erl_expr(head(args), env, stbl, None, 0);
                let (avals0, u2) = xar_erl_expr_list(tail(args), xar_erl_env_with_used(env, u1), stbl, None);
                let fcall = if (symbolp(head(args)) && (!xar_erl_env_rmap(env).get(head(args).to_string()).is_none())) {
                    fs
                } else {
                    concat("(", fs, ")")
                };
                let avals = xar_erl_pack_rest_args(avals0, xar_lamvar_call_k(head(args), stbl));
                (concat(fcall, "(", string_join(avals, ", "), ")"), u2)
            }
        ),
        "al_apply"(2, "apply"),
        (hn == "values")(
            {
                let (avals, u1) = xar_erl_expr_list(args, env, stbl, None);
                if avals.is_none() {
                    ("{values}", u1)
                } else if tail(avals).is_none() {
                    (head(avals), u1)
                } else {
                    (concat("{values, ", string_join(avals, ", "), "}"), u1)
                }
            }
        ),
        (hn == "error")(
            {
                let (avals, u1) = xar_erl_expr_list(args, env, stbl, None);
                if avals.is_none() {
                    ("error(alien_error)", u1)
                } else if tail(avals).is_none() {
                    (concat("error(", head(avals), ")"), u1)
                } else {
                    (concat("error({", string_join(avals, ", "), "})"), u1)
                }
            }
        ),
        (hn == "catch-return")(
            {
                let cbody = (if args.is_none() { vec![None] } else { args });
                let (bstr, u1) = xar_erl_render_body(cbody, env, stbl, true, al_wrap((lvl + 1)));
                let (rv, env1) = xar_erl_fresh_tmp("AlRv", xar_erl_env_with_used(env, u1));
                let pad = xar_indent(lvl);
                let cpad = xar_indent(al_wrap((lvl + 1)));
                (concat("try\n", cpad, bstr, "\n", pad, "catch\n", cpad, "throw:{al_return, ", rv, "} -> ", rv, "\n", pad, "end"), xar_erl_env_used(env1))
            }
        ),
        (hn == "return-val")(
            {
                let (vstr, u1) = (if args.is_none() { ("nil", u) } else { xar_erl_expr(head(args), env, stbl, None, 0) });
                (concat("throw({al_return, ", vstr, "})"), u1)
            }
        ),
        ((hn == "future") && (n >= 1))(
            {
                let (bstr, u1) = xar_erl_render_body(args, env, stbl, true, al_wrap((lvl + 1)));
                (concat("al_future(fun() -> ", bstr, " end)"), u1)
            }
        ),
        "al_force"(1, "force"),
        ((hn == "futurep") && (n == 1))(
            {
                let (xs, u1) = xar_erl_expr(head(args), env, stbl, None, 0);
                if al_truthy(&(xar_atom_expr_p(head(args)))) {
                    (concat("(is_tuple(", xs, ") andalso element(1, ", xs, ") =:= al_future)"), u1)
                } else {
                    (concat("al_futurep(", xs, ")"), u1)
                }
            }
        ),
        "al_try"(1, "xa-try"),
        ((hn == "setq") && ((n == 2) && symbolp(head(args))))(
            {
                let katom = xar_erl_atom_lit(head(args).to_string(), kw);
                let (vs, u1) = xar_erl_expr(head(tail(args)), env, stbl, None, 0);
                let (tv, env1) = xar_erl_fresh_tmp("AlSet", xar_erl_env_with_used(env, u1));
                (concat("begin ", tv, " = ", vs, ", _ = put(", katom, ", ", tv, "), ", tv, " end"), xar_erl_env_used(env1))
            }
        ),
        ((hn == "while") && (n >= 1))(
            {
                let (cs, u1) = xar_erl_cond(head(args), env, stbl);
                let (bs, u2) = xar_erl_render_body((if tail(args).is_none() { vec![None] } else { tail(args) }), xar_erl_env_with_used(env, u1), stbl, true, al_wrap((lvl + 1)));
                (concat("al_while(fun() -> ", cs, " end, fun() -> ", bs, " end)"), u2)
            }
        ),
        t(xar_erl_render_numeric_call(hn, args, n, env, stbl, lvl, kw, u))
    )
}

/// Render arithmetic and predicates before considering collections and user calls.
// local
fn xar_erl_render_numeric_call(hn: String, args: Val, n: i64, env: Val, stbl: Val, lvl: i64, kw: Val, u: Val) -> Val {
    xar_cge_m_cond(
        hn,
        n,
        xar_erl_m_call(args, env, stbl),
        (if al_truthy(&(xar_str_eq2(hn, "/", "fx/"))) { (n >= 2) } else { None })(
            {
                let (avals, u1) = xar_erl_expr_list(args, env, stbl, None);
                let res = xar_render_helper_fold("al_div", tail(avals), head(avals));
                ((if (hn == "fx/") { concat("al_wrap(", res, ")") } else { res }), u1)
            }
        ),
        (if al_truthy(&(xar_str_eq2(hn, "mod", "fxmod"))) { (n >= 2) } else { None })(
            {
                let (avals, u1) = xar_erl_expr_list(args, env, stbl, None);
                (xar_render_helper_fold("al_mod", tail(avals), head(avals)), u1)
            }
        ),
        (!xar_erl_infix_op(hn).is_none())(
            {
                let op = xar_erl_infix_op(hn);
                let wrap = xar_fx_wrap_op_p(hn);
                if (n == 0) {
                    if ((hn == "+") || (hn == "fx+") || (hn == "f64+")) {
                        ("0", u)
                    } else if ((hn == "*") || (hn == "fx*") || (hn == "f64*")) {
                        ("1", u)
                    } else {
                        ("0", u)
                    }
                } else if (n == 1) {
                    let (a0, u1) = xar_erl_expr(head(args), env, stbl, None, 0);
                    if ((hn == "-") || (hn == "fx-") || (hn == "f64-")) {
                        let r = concat("(-", xar_wrap_recv(a0), ")");
                        ((if al_truthy(&(wrap)) { concat("al_wrap(", r, ")") } else { r }), u1)
                    } else {
                        (a0, u1)
                    }
                } else if (al_truthy(&(xar_str_eq2(hn, "fxshl", "fxshr"))) && (n == 2)) {
                    let (a0, u1) = xar_erl_expr(head(args), env, stbl, None, 0);
                    let a1_ast = head(tail(args));
                    let (a1, u2) = xar_erl_expr(a1_ast, xar_erl_env_with_used(env, u1), stbl, None, 0);
                    let rhs = if (numberp(a1_ast) && (a1_ast >= 0) && (a1_ast <= 63)) {
                        a1
                    } else {
                        concat("(", a1, " band 63)")
                    };
                    let r = concat("(", a0, " ", op, " ", rhs, ")");
                    ((if al_truthy(&(wrap)) { concat("al_wrap(", r, ")") } else { r }), u2)
                } else {
                    let (avals, u1) = xar_erl_expr_list(args, env, stbl, None);
                    let r = xar_erl_fold_bin(op, tail(avals), head(avals));
                    ((if al_truthy(&(wrap)) { concat("al_wrap(", r, ")") } else { r }), u1)
                }
            }
        ),
        (!xar_erl_cmp_op(hn).is_none())(
            {
                let op = xar_erl_cmp_op(hn);
                if (n < 2) {
                    ("true", u)
                } else {
                    let (avals, u1) = xar_erl_expr_list(args, env, stbl, None);
                    (xar_erl_fold_cmp(op, avals, None), u1)
                }
            }
        ),
        ((hn == "null") && (n == 1))(
            {
                let (a0, u1) = xar_erl_expr(head(args), env, stbl, None, 0);
                if al_truthy(&(xar_atom_expr_p(head(args)))) {
                    (concat("(", a0, " =:= nil orelse ", a0, " =:= [])"), u1)
                } else {
                    (concat("al_null(", a0, ")"), u1)
                }
            }
        ),
        ((hn == "pairp") && (n == 1))(
            {
                let (a0, u1) = xar_erl_expr(head(args), env, stbl, None, 0);
                if al_truthy(&(xar_atom_expr_p(head(args)))) {
                    (concat("(is_list(", a0, ") andalso ", a0, " =/= [])"), u1)
                } else {
                    (concat("al_pairp(", a0, ")"), u1)
                }
            }
        ),
        "is_number"(1, "numberp"),
        "is_float"(1, "f64p"),
        "is_atom"(1, "symbolp"),
        "is_list"(1, "stringp"),
        "is_map"(1, "mapp"),
        "is_pid"(1, "pidp"),
        "al_vecp"(1, "pvecp"),
        (
            (
                (hn == "vecp") ||
                (
                    (hn == "i64-vecp") ||
                    ((hn == "f64-vecp") || ((hn == "f32-vecp") || ((hn == "i32-vecp") || (hn == "u8-vecp"))))
                )
            ) &&
            (n == 1)
        )(
            {
                let (a0, u1) = xar_erl_expr(head(args), env, stbl, None, 0);
                if al_truthy(&(xar_atom_expr_p(head(args)))) {
                    (concat("(is_tuple(", a0, ") andalso element(1, ", a0, ") =:= al_vec)"), u1)
                } else {
                    (concat("al_vecp(", a0, ")"), u1)
                }
            }
        ),
        t(xar_erl_render_collection_call(hn, args, n, env, stbl, lvl, kw, u))
    )
}

/// Render collections, conversions, ADT constructors and the final scoped call fallback.
// local
fn xar_erl_render_collection_call(hn: String, args: Val, n: i64, env: Val, stbl: Val, lvl: i64, kw: Val, u: Val) -> Val {
    xar_cge_m_cond(
        hn,
        n,
        xar_erl_m_call(args, env, stbl),
        ((hn == "cons") && (n == 2))(
            {
                let (cnt, hs, tail_2) = xar_peel_cons_chain(cons(sym("cons"), args), env, None, 0);
                if (cnt >= 16) {
                    let (hstrs, u1) = xar_erl_expr_list(hs, env, stbl, None);
                    if (tail_2.is_none() ||
                        (pairp(tail_2) &&
                            symbolp(head(tail_2)) &&
                            al_eq(head(tail_2), sym("quote")) &&
                            head(tail(tail_2)).is_none())) {
                        (concat("[", string_join(hstrs, ", "), "]"), u1)
                    } else {
                        let (tl, u2) = xar_erl_expr(tail_2, xar_erl_env_with_used(env, u1), stbl, None, 0);
                        (xar_wrap_cons_chain("al_cons(", ", ", ")", hstrs, tl), u2)
                    }
                } else {
                    let (h, u1) = xar_erl_expr(head(args), env, stbl, None, 0);
                    let tl_ast = head(tail(args));
                    if (tl_ast.is_none() ||
                        (pairp(tl_ast) &&
                            symbolp(head(tl_ast)) &&
                            al_eq(head(tl_ast), sym("quote")) &&
                            head(tail(tl_ast)).is_none())) {
                        (concat("[", h, "]"), u1)
                    } else if (pairp(tl_ast) &&
                        symbolp(head(tl_ast)) &&
                        al_truthy(&(xar_str_eq2(head(tl_ast).to_string(), "list", "cons")))) {
                        let (tl, u2) = xar_erl_expr(tl_ast, xar_erl_env_with_used(env, u1), stbl, None, 0);
                        (concat("[", h, " | ", tl, "]"), u2)
                    } else {
                        let (tl, u2) = xar_erl_expr(tl_ast, xar_erl_env_with_used(env, u1), stbl, None, 0);
                        (concat("al_cons(", h, ", ", tl, ")"), u2)
                    }
                }
            }
        ),
        "al_car"(1, "car"),
        "al_cdr"(1, "cdr"),
        "al_car(al_cdr("("))")(1, "cadr"),
        "al_cdr(al_cdr("("))")(1, "cddr"),
        (hn == "list")(
            {
                let (avals, u1) = xar_erl_expr_list(args, env, stbl, None);
                (xar_erl_fmt_delim("[", "]", avals, lvl, 100), u1)
            }
        ),
        (hn == "vec")(
            {
                let (avals, u1) = xar_erl_expr_list(args, env, stbl, None);
                (xar_erl_fmt_delim("al_vec([", "])", avals, lvl, 100), u1)
            }
        ),
        "al_nth"(2, "nth"),
        "lists:reverse"(1, "reverse"),
        ((hn == "append") && (n == 2))(
            {
                let (a, u1) = xar_erl_expr(head(args), env, stbl, None, 0);
                let (b, u2) = xar_erl_expr(head(tail(args)), xar_erl_env_with_used(env, u1), stbl, None, 0);
                (concat("(", a, " ++ ", b, ")"), u2)
            }
        ),
        ((hn == "make-map") && (n == 0))(("#{}", u)),
        (hn == "map")(
            if args.is_none() {
                ("#{}", u)
            } else {
                {
                    let (avals, u1) = xar_erl_expr_list(args, env, stbl, None);
                    (concat("#{", string_join(xar_erl_map_pairs(avals, None), ", "), "}"), u1)
                }
            }
        ),
        (if al_truthy(&(xar_str_eq2(hn, "map-get", "get"))) { (n == 2) } else { None })(
            {
                let (m, u1) = xar_erl_expr(head(args), env, stbl, None, 0);
                let (k, u2) = xar_erl_expr(head(tail(args)), xar_erl_env_with_used(env, u1), stbl, None, 0);
                (concat("maps:get(", k, ", ", m, ", nil)"), u2)
            }
        ),
        "al_map_get_or"(3, "map-get-or", "get-or"),
        "al_map_fold"(3, "map-fold"),
        "al_vec_get_or"(3, "vec-get-or", "pvec-get-or"),
        "al_list_head_or"(2, "list-head-or"),
        "al_try_parse_lisp"(1, "try-parse-lisp"),
        (if al_truthy(&(xar_str_eq2(hn, "map-has", "has"))) { (n == 2) } else { None })(
            {
                let (m, u1) = xar_erl_expr(head(args), env, stbl, None, 0);
                let (k, u2) = xar_erl_expr(head(tail(args)), xar_erl_env_with_used(env, u1), stbl, None, 0);
                (concat("maps:is_key(", k, ", ", m, ")"), u2)
            }
        ),
        ((hn == "map-put") && (n == 3))(
            {
                let (avals, u1) = xar_erl_expr_list(args, env, stbl, None);
                (concat("maps:put(", head(tail(avals)), ", ", head(tail(tail(avals))), ", ", head(avals), ")"), u1)
            }
        ),
        "al_put"(3, "put"),
        (if al_truthy(&(xar_str_eq2(hn, "map-del", "del"))) { (n == 2) } else { None })(
            {
                let (m, u1) = xar_erl_expr(head(args), env, stbl, None, 0);
                let (k, u2) = xar_erl_expr(head(tail(args)), xar_erl_env_with_used(env, u1), stbl, None, 0);
                (concat("maps:remove(", k, ", ", m, ")"), u2)
            }
        ),
        "maps:keys"(1, "map-keys"),
        (xar_str_eq2(hn, "string-append", "cat"))(
            {
                let (avals, u1) = xar_erl_expr_list(args, env, stbl, None);
                if avals.is_none() {
                    ("\"\"", u1)
                } else if tail(avals).is_none() {
                    (head(avals), u1)
                } else {
                    (concat("(", string_join(avals, " ++ "), ")"), u1)
                }
            }
        ),
        "al_str"(1, "str", "number-to-string", "symbol-to-string"),
        "al_int"(1, "int", "string-to-number"),
        ((hn == "f64") && (n == 1))(
            {
                let a0_ast = head(args);
                if (numberp(a0_ast) && (a0_ast >= -9223372036854775808) && (a0_ast <= 9223372036854775807)) {
                    (concat(a0_ast.to_string(), ".0"), u)
                } else {
                    let (a0, u1) = xar_erl_expr(a0_ast, env, stbl, None, 0);
                    (concat("al_f64(", a0, ")"), u1)
                }
            }
        ),
        "trunc"(1, "f64->int"),
        "math:floor"(1, "f64-floor"),
        "math:ceil"(1, "f64-ceil"),
        "al_f64_trunc"(1, "f64-trunc"),
        "al_str"(1, "f64->str"),
        "al_sym"(1, "string-to-symbol", "sym"),
        "string:lowercase"(1, "string-downcase"),
        "al_len"(
            1,
            "string-length",
            "vec-len",
            "pvec-len",
            "map-len",
            "length",
            "slice-len",
            "i64-vec-len",
            "f64-vec-len",
            "f32-vec-len",
            "i32-vec-len",
            "u8-vec-len",
            "len"
        ),
        "al_at"(
            2,
            "at",
            "vec-ref",
            "pvec-ref",
            "char-code-at",
            "byte",
            "i64-vec-ref",
            "f64-vec-ref",
            "f32-vec-ref",
            "i32-vec-ref",
            "u8-vec-ref"
        ),
        "al_sub"(3, "sub", "slice", "substring"),
        "al_vec"(
            1,
            "i64-vec-from-list",
            "f64-vec-from-list",
            "f32-vec-from-list",
            "i32-vec-from-list",
            "u8-vec-from-list"
        ),
        "al_vec(lists:duplicate("("))")(
            2,
            "vec-make",
            "i64-vec-make",
            "f64-vec-make",
            "f32-vec-make",
            "i32-vec-make",
            "u8-vec-make"
        ),
        "al_vec_sum"(1, "i64-vec-sum", "f64-vec-sum", "f32-vec-sum", "i32-vec-sum", "u8-vec-sum"),
        (xar_t21a_erl_call_p(hn, env, stbl))(xar_t21a_erl_call(hn, args, env, stbl)),
        (xar_adt_ctor_head_p(hn, env, stbl))(
            {
                let (_ak, _bk, vmem, _tm) = xar_resolve_adt_var(hn, env, stbl);
                let (avals, u1) = xar_erl_expr_list(args, env, stbl, None);
                let tag = xar_erl_adt_tag(vmem, kw);
                if avals.is_none() {
                    (concat("{", tag, "}"), u1)
                } else {
                    (concat("{", tag, ", ", string_join(avals, ", "), "}"), u1)
                }
            }
        ),
        t(
            {
                let target = xar_erl_resolve_call_target(hn, env, stbl);
                let vk = xar_erl_lookup_var_macro(hn, env, stbl);
                let (avals, u1) = xar_erl_expr_list(args, env, stbl, None);
                let fvals = (if vk.is_none() { avals } else { xar_erl_pack_var_args(avals, vk, None) });
                (xar_erl_fmt_delim(concat(target, "("), ")", fvals, lvl, 100), u1)
            }
        )
    )
}

/// Resolve Erlang local call shadowing and syntactic forms before runtime calls.
pub fn xar_erl_call_expr(expr: Val, env: Val, stbl: Val, in_seq: Val, lvl: Val) -> Val {
    let hd = head(expr);
    let args = tail(expr);
    let hn = hd.to_string();
    let n = xar_proper_list_len(args);
    let kw = xar_erl_env_kw(env);
    let u = xar_erl_env_used(env);
    let lhit = xar_erl_env_rmap(env).get(hn);
    xar_cge_m_cond(
        hn,
        n,
        xar_erl_m_call(args, env, stbl),
        (hn == "__xar_t15_call")(xar_t15_erl_render_call(args, env, stbl, lvl)),
        (hn == "__xar_t15_generic")(xar_t15_erl_render_generic(args, env, stbl, lvl)),
        (hn == "__xar_t18b_dyn_pack")(xar_t18b_erl_dyn_pack(args, env, stbl)),
        (hn == "__xar_t18b_dyn_call")(xar_t18b_erl_dyn_call(args, env, stbl)),
        (hn == "__xar_t21_vecop")(xar_t21_render_erl(args, env, stbl)),
        ((!al_truthy(&(xar_special_head_p(hn)))) && (!lhit.is_none()))(
            {
                let (avals0, u1) = xar_erl_expr_list(args, env, stbl, None);
                let avals = xar_erl_pack_rest_args(avals0, xar_lamvar_call_k(hd, stbl));
                (concat(lhit, "(", string_join(avals, ", "), ")"), u1)
            }
        ),
        (hn == "quote")(
            (if pairp(args) {
                xar_indent_cont(xar_erl_render_quote(head(args), kw), xar_indent(lvl))
            } else {
                "nil"
            }, u)
        ),
        (hn == "quasiquote")((if pairp(args) { xar_erl_render_qq(head(args), env, stbl) } else { ("nil", u) })),
        (hn == "__xa_vec_lit")(
            {
                let (cnt, inner) = xar_peel_singleton_vec(expr, 0);
                if (cnt >= 2) {
                    let (is, u1) = xar_erl_expr(inner, env, stbl, None, 0);
                    (xar_repeat_wrap("al_vec([", "])", cnt, is), u1)
                } else {
                    let (avals, u1) = xar_erl_expr_list(args, env, stbl, None);
                    (xar_erl_fmt_delim("al_vec([", "])", avals, lvl, 100), u1)
                }
            }
        ),
        (hn == "->>")(xar_erl_expr(xar_desugar_thread(args, env), env, stbl, in_seq, lvl)),
        (hn == "if")(
            if (n < 2) {
                ("nil", u)
            } else {
                xar_erl_render_if(head(args), head(tail(args)), (if (n >= 3) { head(tail(tail(args))) } else { None }), env, stbl, lvl)
            }
        ),
        (hn == "cond")(xar_erl_render_cond_loop(args, env, stbl, lvl)),
        (xar_str_eq2(hn, "and", "or"))(xar_erl_render_andor(hn, args, env, stbl, lvl)),
        ((hn == "not") && (n == 1))(
            {
                let (s, u1) = xar_erl_cond(head(args), env, stbl);
                (concat("(not ", s, ")"), u1)
            }
        ),
        (xar_str_eq2(hn, "let", "par-let"))(
            if (!pairp(args)) {
                ("nil", u)
            } else {
                xar_erl_render_let(head(args), (if tail(args).is_none() { vec![None] } else { tail(args) }), (hn == "par-let"), env, stbl, in_seq, lvl)
            }
        ),
        (hn == "let*")(
            if (!pairp(args)) {
                ("nil", u)
            } else {
                xar_erl_render_letstar(head(args), (if tail(args).is_none() { vec![None] } else { tail(args) }), env, stbl, in_seq, lvl)
            }
        ),
        (xar_str_eq2(hn, "bind", "mv-let"))(
            if (n < 2) {
                ("nil", u)
            } else {
                xar_erl_render_mvlet(head(args), head(tail(args)), (if tail(tail(args)).is_none() { vec![None] } else { tail(tail(args)) }), env, stbl, in_seq, lvl)
            }
        ),
        (hn == "progn")(xar_erl_render_body(args, env, stbl, in_seq, lvl)),
        (hn == "with-arena")(
            {
                let ilvl = (if al_truthy(&(in_seq)) { lvl } else { al_wrap((lvl + 1)) });
                let (bstr, u1) = xar_erl_render_body(args, env, stbl, true, ilvl);
                if al_truthy(&(in_seq)) {
                    (concat("% with-arena\n", xar_indent(ilvl), bstr), u1)
                } else {
                    (concat("begin\n", xar_indent(ilvl), "% with-arena\n", xar_indent(ilvl), bstr, "\n", xar_indent(lvl), "end"), u1)
                }
            }
        ),
        (hn == "case")(
            if (!pairp(args)) {
                ("nil", u)
            } else {
                xar_erl_render_case(head(args), tail(args), env, stbl, lvl)
            }
        ),
        (hn == "match")(
            if (!pairp(args)) {
                ("nil", u)
            } else {
                xar_erl_render_match(head(args), tail(args), env, stbl, lvl)
            }
        ),
        t(xar_erl_render_control_call(hn, args, n, env, stbl, lvl, kw, u))
    )
}

/// Render `requires` or `ensures` contract predicates as indented `al_assert(..., kind)` Erlang expressions.
pub fn xar_erl_render_asserts(exprs: Val, kind: Val, env: Val, stbl: Val, acc: Val) -> Val {
    if exprs.is_none() {
        (reverse(acc), xar_erl_env_used(env))
    } else {
        let (cs, u1) = xar_erl_cond(head(exprs), env, stbl);
        xar_erl_render_asserts(tail(exprs), kind, xar_erl_env_with_used(env, u1), stbl, cons(concat("    al_assert(", cs, ", \"", kind, "\")"), acc))
    }
}

