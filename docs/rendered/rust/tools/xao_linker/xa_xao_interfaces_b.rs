// [Alien pure view (rust) | 126 fns, 0 structs | 8 effectful]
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
fn al_mod(a: i64, b: i64) -> i64 { let m = a % b; if m != 0 && ((m < 0) != (b < 0)) { m + b } else { m } } // floored
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// True when string `s` is in list `xs`.
pub fn xal_xif_rec_seen_p(s: String, xs: Val) -> bool {
    if xs.is_none() {
        None
    } else if (head(xs) == s) {
        true
    } else {
        xal_xif_rec_seen_p(s, tail(xs))
    }
}

/// Validates the items of one record form: fields, then an optional `&open [row]` tail, with no duplicate key.
pub fn xal_xif_rec_items_ok_p(items: Val, seen: Val) -> bool {
    if items.is_none() {
        true
    } else if (!pairp(items)) {
        None
    } else if (symbolp(head(items)) &&
        (!head(items).is_none()) &&
        (string_downcase(head(items).to_string()) == "&open")) {
        (
            tail(items).is_none() ||
            (
                pairp(tail(items)) &&
                (
                    tail(tail(items)).is_none() &&
                    (
                        symbolp(head(tail(items))) &&
                        (
                            (!head(tail(items)).is_none()) &&
                            (
                                (!(al_eq(head(tail(items)), true))) &&
                                (
                                    (!(al_at(head(tail(items)).to_string(), 0) == 33)) &&
                                    (!al_truthy(&(xal_xif_rec_kw_p(head(tail(items))))))
                                )
                            )
                        )
                    )
                )
            )
        )
    } else {
        let it = head(items);
        if pairp(it) {
            if al_truthy(&(xal_xif_proper_list_p(it))) {
                if al_truthy(&(xal_xif_rec_kw_p(head(it)))) {
                    if ((xal_list_len(it) == 2) ||
                            ((xal_list_len(it) == 3) &&
                                symbolp(nth(1, it)) &&
                                (!((nth(1, it)).is_none())) &&
                                (string_downcase((nth(1, it)).to_string()) == ":opt"))) {
                        if (!(al_truthy(&(xal_xif_rec_seen_p(head(it).to_string(), seen))))) {
                            xal_xif_rec_items_ok_p(tail(items), cons(head(it).to_string(), seen))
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

/// Pushes the field types of a (validated) record form's items onto the walk stack, so nested records are checked.
pub fn xal_xif_rec_push_types(items: Val, rem: Val) -> Val {
    if (!pairp(items)) {
        rem
    } else if (pairp(head(items)) && pairp(tail(head(items)))) {
        xal_xif_rec_push_types(tail(items), cons((if pairp(tail(tail(head(items)))) { nth(2, head(items)) } else { nth(1, head(items)) }), rem))
    } else {
        xal_xif_rec_push_types(tail(items), rem)
    }
}

/// Validate that an unescaped XIF1 'S' stub parses as one plain or generic/effect-poly def/defun matching the declared name with proper parameter list.
pub fn xal_xif_valid_stub_p(name: String, stub: String) -> bool {
    xal_xif_valid_stub_ar_p(name, -1, stub)
}

/// S line body "name arity stub": returns (vec name arity stub-text) or nil
pub fn xal_xif_parse_sig(body: String) -> Val {
    let n = body.len();
    let s1 = string_find(body, " ", 0);
    if (s1 <= 0) {
        None
    } else {
        let s2 = string_find(body, " ", al_wrap((s1 + 1)));
        if (s2 <= al_wrap((s1 + 1))) {
            None
        } else if (!(al_truthy(&(xal_is_int_slice(body, al_wrap((s1 + 1)), s2))))) {
            None
        } else {
            let nm = xal_unesc_slice(body, 0, s1);
            let stub = xal_xif_unesc_line(body, al_wrap((s2 + 1)), n);
            if (nm.is_none() || stub.is_none()) {
                None
            } else {
                let (ar, ok) = xal_parse_int_slice(body, al_wrap((s1 + 1)), s2);
                if (al_truthy(&(ok)) && (ar >= 0) && al_truthy(&(xal_xif_valid_stub_ar_p(nm, ar, stub)))) {
                    vec![nm, ar, stub]
                } else {
                    None
                }
            }
        }
    }
}

/// Parses interface text -> (values (vec trigs metas sigs) err). metas: sexp texts, sigs: (vec name ar stub) in order.
pub fn xal_xif_parse_loop(text: String, pos: i64, n: i64, seen_t: bool, trigs: XalStrlist, metas: XalStrlist, sigs: XalVeclist) -> Val {
    if (pos >= n) {
        if (!al_truthy(&(xal_t18_iface_meta_ok_p(metas)))) {
            (None, "Malformed interface metadata line")
        } else if (!(al_truthy(&(xal_t21_iface_ok_p(metas, sigs))))) {
            (None, "cross-unit interface of unit uses Wave-T21 records without the t21 marker")
        } else {
            (vec![trigs, reverse(metas), reverse(sigs)], None)
        }
    } else {
        let e = xal_xif_line_end(text, pos, n);
        let nxt = al_wrap((e + 1));
        if (e == pos) {
            xal_xif_parse_loop(text, nxt, n, seen_t, trigs, metas, sigs)
        } else {
            let c = al_at(text, pos);
            if ((al_wrap((e - pos)) > 1) && (al_at(text, al_wrap((pos + 1))) == 32)) {
                if (c == 84) {
                    if al_truthy(&(seen_t)) {
                        (None, "Duplicate interface trigger line")
                    } else {
                        let (ts, terr) = xal_xif_split_sp(text, al_wrap((pos + 2)), e, al_wrap((pos + 2)), None);
                        if al_truthy(&(terr)) {
                            (None, terr)
                        } else {
                            xal_xif_parse_loop(text, nxt, n, true, ts, metas, sigs)
                        }
                    }
                } else if (c == 77) {
                    let m = xal_xif_unesc_line(text, al_wrap((pos + 2)), e);
                    if (al_truthy(&(m)) && al_truthy(&(xal_xif_valid_meta_p(m)))) {
                        xal_xif_parse_loop(text, nxt, n, seen_t, trigs, cons(m, metas), sigs)
                    } else {
                        (None, "Malformed interface metadata line")
                    }
                } else if (c == 83) {
                    let sg = xal_xif_parse_sig((&text[al_wrap((pos + 2))..e] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
                    if al_truthy(&(sg)) {
                        xal_xif_parse_loop(text, nxt, n, seen_t, trigs, metas, cons(sg, sigs))
                    } else {
                        (None, "Malformed interface signature line")
                    }
                } else {
                    (None, "Unknown interface line")
                }
            } else if ((c == 84) && (al_wrap((e - pos)) == 1)) {
                if al_truthy(&(seen_t)) {
                    (None, "Duplicate interface trigger line")
                } else {
                    xal_xif_parse_loop(text, nxt, n, true, None, metas, sigs)
                }
            } else {
                (None, "Unknown interface line")
            }
        }
    }
}

/// Validate the 'XIF1\n' header and parse a cached module interface into triggers, metas, and typed signatures; the
/// W13-C shard (xa-xao-abi-entry-check) vets the interface's `abi-entry` records first.
pub fn xal_xif_parse(text: String) -> Val {
    if (!(al_truthy(&(string_eq_at(text, 0, "XIF1\n"))))) {
        (None, "Invalid interface header")
    } else if (!al_truthy(&(xa_xao_abi_entry_check(text)))) {
        (None, "Invalid interface abi-entry record")
    } else {
        xal_xif_parse_loop(text, 5, text.len(), None, None, None, None)
    }
}

/// Compute the content-addressed cache filename ('xif_<hash>.xif') for a unit's interface file.
pub fn xal_xif_path(cache_dir: String, comp_key: String, h16: String) -> String {
    xal_path_join(cache_dir, concat("xif_", xal_hash16_multi(vec![comp_key, "xif5", h16]), ".xif"))
}

/// Check whether a byte is a true parse-lisp delimiter (whitespace 9/10/13/32 or syntax delimiters).
pub fn xal_prescan_delim_p(c: i64) -> bool {
    (
        (c == 32) ||
        (
            (c == 10) ||
            (
                (c == 9) ||
                (
                    (c == 13) ||
                    (
                        (c == 40) ||
                        ((c == 41) || ((c == 59) || ((c == 34) || ((c == 39) || ((c == 44) || (c == 96))))))
                    )
                )
            )
        )
    )
}

/// Scan end index of an unescaped Lisp atom token starting at i, stopping on true parse-lisp delimiters, escapes, or non-WS control bytes.
pub fn xal_prescan_atom_end(s: String, i: i64, n: i64) -> i64 {
    if (i >= n) {
        i
    } else {
        let c = al_at(s, i);
        if (al_truthy(&(xal_prescan_delim_p(c))) || (c < 32) || (c == 124) || (c == 92)) {
            i
        } else {
            xal_prescan_atom_end(s, al_wrap((i + 1)), n)
        }
    }
}

/// Test whether a top-level form head keyword requires XIF1 interface extraction.
pub fn xal_iface_head_kw_p(tok: String) -> bool {
    (
        (tok == "defmacro") ||
        (
            (tok == "module") ||
            (
                (tok == "struct") ||
                (
                    (tok == "defstruct") ||
                    (
                        (tok == "newtype") ||
                        (
                            (tok == "data") ||
                            (
                                (tok == "trait") ||
                                ((tok == "impl") || ((tok == "type") || ((tok == "extern-c") || (tok == "export-c"))))
                            )
                        )
                    )
                )
            )
        )
    )
}

/// Conservatively scan source text to test whether xa-xao-iface could emit any non-empty triggers, metas, or sigs.
pub fn xal_unit_may_have_iface_loop(s: String, i: i64, n: i64, depth: i64, hst: i64) -> bool {
    if (i >= n) {
        (!(depth == 0))
    } else {
        let c = al_at(s, i);
        if ((c == 32) || (c == 10) || (c == 9) || (c == 13)) {
            xal_unit_may_have_iface_loop(s, bytes_skip_ws(s, al_wrap((i + 1))), n, depth, hst)
        } else if (c < 32) {
            true
        } else if (c == 59) {
            let nl = bytes_find_byte(s, al_wrap((i + 1)), 10);
            xal_unit_may_have_iface_loop(s, (if (nl < 0) { n } else { al_wrap((nl + 1)) }), n, depth, hst)
        } else if (c == 34) {
            if ((hst >= 1) && (hst <= 4)) {
                true
            } else {
                xal_unit_may_have_iface_loop(s, xal_mac_skip_str(s, al_wrap((i + 1)), n), n, depth, (if ((hst == 5) || (hst == 6)) { 0 } else { hst }))
            }
        } else if (c == 124) {
            if ((hst >= 1) && (hst <= 6)) {
                true
            } else {
                let res = xal_mac_scan_bar(s, al_wrap((i + 1)), n, 0, true);
                if al_truthy(&(head(res))) {
                    true
                } else {
                    xal_unit_may_have_iface_loop(s, tail(res), n, depth, 0)
                }
            }
        } else if (c == 92) {
            if ((hst >= 1) && (hst <= 6)) {
                true
            } else {
                xal_unit_may_have_iface_loop(s, bytes_scan_atom(s, al_wrap((i + 1))), n, depth, 0)
            }
        } else if ((c == 39) || (c == 96) || (c == 44)) {
            if ((hst >= 1) && (hst <= 4)) {
                true
            } else {
                xal_unit_may_have_iface_loop(s, al_wrap((i + 1)), n, depth, 0)
            }
        } else if ((c == 35) && (al_wrap((i + 1)) < n) && (al_at(s, al_wrap((i + 1))) == 40)) {
            if ((hst >= 1) && (hst <= 4)) {
                true
            } else {
                xal_unit_may_have_iface_loop(s, al_wrap((i + 1)), n, depth, 0)
            }
        } else if (c == 40) {
            if (depth == 0) {
                xal_unit_may_have_iface_loop(s, al_wrap((i + 1)), n, 1, 1)
            } else if (hst == 1) {
                true
            } else if (hst == 2) {
                true
            } else if (hst == 3) {
                xal_unit_may_have_iface_loop(s, al_wrap((i + 1)), n, al_wrap((depth + 1)), 4)
            } else if (hst == 4) {
                true
            } else if (hst == 5) {
                xal_unit_may_have_iface_loop(s, al_wrap((i + 1)), n, al_wrap((depth + 1)), 6)
            } else {
                xal_unit_may_have_iface_loop(s, al_wrap((i + 1)), n, al_wrap((depth + 1)), 0)
            }
        } else if (c == 41) {
            if (depth <= 0) {
                true
            } else if ((depth == 2) && (hst == 4)) {
                xal_unit_may_have_iface_loop(s, al_wrap((i + 1)), n, 1, 5)
            } else if (depth == 1) {
                xal_unit_may_have_iface_loop(s, al_wrap((i + 1)), n, 0, 0)
            } else {
                xal_unit_may_have_iface_loop(s, al_wrap((i + 1)), n, al_wrap((depth - 1)), 0)
            }
        } else {
            let e = bytes_scan_atom(s, al_wrap((i + 1)));
            if (((c == 100) || (c == 68)) && al_truthy(&(xal_mac_match_at_p(s, i, n)))) {
                true
            } else if ((al_wrap((e - i)) == 6) &&
                ((c == 118) || (c == 86)) &&
                (string_downcase((&s[i..e] /* approximate: byte-string sub, panics off a UTF-8 boundary */)) == "values")) {
                true
            } else if (hst == 1) {
                let tok = string_downcase((&s[i..e] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
                if al_truthy(&(xal_iface_head_kw_p(tok))) {
                    true
                } else if ((tok == "def") || (tok == "defun")) {
                    xal_unit_may_have_iface_loop(s, e, n, depth, 2)
                } else {
                    xal_unit_may_have_iface_loop(s, e, n, depth, 0)
                }
            } else if (hst == 2) {
                xal_unit_may_have_iface_loop(s, e, n, depth, 3)
            } else if (hst == 3) {
                if (string_downcase((&s[i..e] /* approximate: byte-string sub, panics off a UTF-8 boundary */)) == "nil") {
                    xal_unit_may_have_iface_loop(s, e, n, depth, 5)
                } else {
                    true
                }
            } else if (hst == 4) {
                if (c == 33) {
                    true
                } else {
                    xal_unit_may_have_iface_loop(s, e, n, depth, 4)
                }
            } else if (hst == 5) {
                if (((al_wrap((e - i)) == 2) && (c == 45) && (al_at(s, al_wrap((i + 1))) == 62)) ||
                    ((c == 33) && (al_wrap((e - i)) >= 2))) {
                    true
                } else {
                    xal_unit_may_have_iface_loop(s, e, n, depth, 0)
                }
            } else if (hst == 6) {
                if ((c == 33) && (al_wrap((e - i)) >= 2)) {
                    true
                } else {
                    xal_unit_may_have_iface_loop(s, e, n, depth, 0)
                }
            } else {
                xal_unit_may_have_iface_loop(s, e, n, depth, 0)
            }
        }
    }
}

/// Conservative fast check deciding whether a unit's source may have a non-empty XIF1 interface.
pub fn xal_unit_may_have_iface_p(src: Val) -> bool {
    if src.is_none() {
        true
    } else {
        let n = src.len();
        xal_unit_may_have_iface_loop(src, xal_skip_shebang(src, n), n, 0, 0)
    }
}

/// Append a length-prefixed token onto the XIF header fingerprint accumulator.
pub fn xal_xif_push_tok(acc: Val, tok: Val) -> Val {
    cons(tok, cons(bytes_u32(tok.len()), acc))
}

/// Advance the interface header state at a list opener.
// local
fn xal_iface_hdr_open(s: String, i: i64, n: i64, depth: i64, bdepth: i64, mode: i64, may_if: bool, acc: Vec<String>) -> Val {
    if (depth == bdepth) {
        xal_iface_hdr_loop(s, al_wrap((i + 1)), n, al_wrap((depth + 1)), bdepth, 1, may_if, acc)
    } else if ((mode == 1) || (mode == 3) || (mode == 12) || (mode == 13)) {
        (None, true)
    } else if (mode == 4) {
        xal_iface_hdr_loop(s, al_wrap((i + 1)), n, al_wrap((depth + 1)), bdepth, 12, true, xal_xif_push_tok(acc, "("))
    } else if (mode == 2) {
        xal_iface_hdr_loop(s, al_wrap((i + 1)), n, al_wrap((depth + 1)), bdepth, 2, may_if, xal_xif_push_tok(acc, "("))
    } else if (mode == 5) {
        xal_iface_hdr_loop(s, al_wrap((i + 1)), n, al_wrap((depth + 1)), bdepth, 6, may_if, xal_xif_push_tok(acc, "("))
    } else if (mode == 6) {
        xal_iface_hdr_loop(s, al_wrap((i + 1)), n, al_wrap((depth + 1)), bdepth, 6, true, xal_xif_push_tok(acc, "("))
    } else if ((mode == 7) || (mode == 10)) {
        xal_iface_hdr_loop(s, al_wrap((i + 1)), n, al_wrap((depth + 1)), bdepth, 11, may_if, acc)
    } else if ((mode == 8) || (mode == 9)) {
        xal_iface_hdr_loop(s, al_wrap((i + 1)), n, al_wrap((depth + 1)), bdepth, 9, true, xal_xif_push_tok(acc, "("))
    } else {
        xal_iface_hdr_loop(s, al_wrap((i + 1)), n, al_wrap((depth + 1)), bdepth, 0, may_if, acc)
    }
}

/// Close a list and finalize completed module, type or capability header tokens.
// local
fn xal_iface_hdr_close(s: String, i: i64, n: i64, depth: i64, bdepth: i64, mode: i64, may_if: bool, acc: Vec<String>) -> Val {
    if (depth <= 0) {
        (None, true)
    } else if ((depth == 1) && (bdepth == 1)) {
        xal_iface_hdr_loop(s, al_wrap((i + 1)), n, 0, 0, 0, may_if, xal_xif_push_tok(acc, ")mod"))
    } else if ((mode == 1) || (mode == 3) || (mode == 4) || (mode == 5) || (mode == 8)) {
        (None, true)
    } else if (mode == 12) {
        let nd = al_wrap((depth - 1));
        if (nd == al_wrap((bdepth + 1))) {
            xal_iface_hdr_loop(s, al_wrap((i + 1)), n, nd, bdepth, 5, true, xal_xif_push_tok(acc, ")"))
        } else {
            (None, true)
        }
    } else if (mode == 13) {
        let nd = al_wrap((depth - 1));
        if (nd == al_wrap((bdepth + 1))) {
            xal_iface_hdr_loop(s, al_wrap((i + 1)), n, nd, bdepth, 0, true, xal_xif_push_tok(acc, ")!cap"))
        } else {
            (None, true)
        }
    } else if (mode == 2) {
        let nd = al_wrap((depth - 1));
        xal_iface_hdr_loop(s, al_wrap((i + 1)), n, nd, bdepth, (if (nd == bdepth) { 0 } else { 2 }), may_if, xal_xif_push_tok(acc, ")"))
    } else if (mode == 6) {
        let nd = al_wrap((depth - 1));
        if (nd == al_wrap((bdepth + 1))) {
            xal_iface_hdr_loop(s, al_wrap((i + 1)), n, nd, bdepth, 7, may_if, xal_xif_push_tok(acc, ")"))
        } else {
            xal_iface_hdr_loop(s, al_wrap((i + 1)), n, nd, bdepth, 6, may_if, xal_xif_push_tok(acc, ")"))
        }
    } else if (mode == 9) {
        let nd = al_wrap((depth - 1));
        if (nd == al_wrap((bdepth + 1))) {
            xal_iface_hdr_loop(s, al_wrap((i + 1)), n, nd, bdepth, 10, may_if, xal_xif_push_tok(acc, ")"))
        } else {
            xal_iface_hdr_loop(s, al_wrap((i + 1)), n, nd, bdepth, 9, may_if, xal_xif_push_tok(acc, ")"))
        }
    } else {
        xal_iface_hdr_loop(s, al_wrap((i + 1)), n, al_wrap((depth - 1)), bdepth, 0, may_if, acc)
    }
}

/// Record interface-relevant atoms, or give up the fast key when a token needs the full reader.
// local
fn xal_iface_hdr_atom(s: String, i: i64, n: i64, depth: i64, bdepth: i64, mode: i64, may_if: bool, acc: Vec<String>, c: i64) -> Val {
    let e = xal_prescan_atom_end(s, i, n);
    if ((e < n) &&
        ((al_at(s, e) == 124) ||
            (al_at(s, e) == 92) ||
            ((al_at(s, e) < 32) && (!((al_at(s, e) == 9) || (al_at(s, e) == 10) || (al_at(s, e) == 13)))))) {
        (None, true)
    } else if (((c == 100) || (c == 68)) && al_truthy(&(xal_mac_match_at_p(s, i, n)))) {
        (None, true)
    } else if ((al_wrap((e - i)) == 6) &&
        ((c == 118) || (c == 86)) &&
        (string_downcase((&s[i..e] /* approximate: byte-string sub, panics off a UTF-8 boundary */)) == "values")) {
        (None, true)
    } else if (depth == bdepth) {
        xal_iface_hdr_loop(s, e, n, depth, bdepth, 0, may_if, acc)
    } else if (mode == 1) {
        let tok = string_downcase((&s[i..e] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
        if (tok == "defmacro") {
            (None, true)
        } else if ((tok == "struct") ||
            (tok == "defstruct") ||
            (tok == "newtype") ||
            (tok == "data") ||
            (tok == "type") ||
            (tok == "export") ||
            (tok == "import") ||
            (tok == "extern-c") ||
            (tok == "export-c") ||
            (tok == "trait") ||
            (tok == "impl")) {
            xal_iface_hdr_loop(s, e, n, depth, bdepth, 2, true, xal_xif_push_tok(xal_xif_push_tok(acc, "("), tok))
        } else if (tok == "module") {
            if (bdepth > 0) {
                (None, true)
            } else {
                xal_iface_hdr_loop(s, e, n, depth, bdepth, 3, true, xal_xif_push_tok(xal_xif_push_tok(acc, "("), tok))
            }
        } else if ((tok == "def") || (tok == "defun")) {
            xal_iface_hdr_loop(s, e, n, depth, bdepth, 4, may_if, xal_xif_push_tok(xal_xif_push_tok(acc, "("), "def"))
        } else {
            xal_iface_hdr_loop(s, e, n, depth, bdepth, 0, may_if, acc)
        }
    } else if (mode == 2) {
        xal_iface_hdr_loop(s, e, n, depth, bdepth, 2, may_if, xal_xif_push_tok(acc, string_downcase((&s[i..e] /* approximate: byte-string sub, panics off a UTF-8 boundary */))))
    } else if (mode == 3) {
        xal_iface_hdr_loop(s, e, n, depth, 1, 0, true, xal_xif_push_tok(acc, string_downcase((&s[i..e] /* approximate: byte-string sub, panics off a UTF-8 boundary */))))
    } else if (mode == 4) {
        xal_iface_hdr_loop(s, e, n, depth, bdepth, 5, may_if, xal_xif_push_tok(acc, string_downcase((&s[i..e] /* approximate: byte-string sub, panics off a UTF-8 boundary */))))
    } else if (mode == 5) {
        let tok = string_downcase((&s[i..e] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
        if (tok == "nil") {
            xal_iface_hdr_loop(s, e, n, depth, bdepth, 7, may_if, xal_xif_push_tok(acc, "nil"))
        } else {
            (None, true)
        }
    } else if (mode == 6) {
        let ptok = string_downcase((&s[i..e] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
        xal_iface_hdr_loop(s, e, n, depth, bdepth, 6, (if al_truthy(&(may_if)) { may_if } else { ((c == 33) || (ptok == "&rest")) }), xal_xif_push_tok(acc, ptok))
    } else if (mode == 7) {
        if ((al_wrap((e - i)) == 2) && (c == 45) && (al_at(s, al_wrap((i + 1))) == 62)) {
            xal_iface_hdr_loop(s, e, n, depth, bdepth, 8, true, xal_xif_push_tok(acc, "->"))
        } else if ((c == 33) && (al_wrap((e - i)) >= 2)) {
            xal_iface_hdr_loop(s, e, n, depth, bdepth, 0, true, xal_xif_push_tok(acc, concat("!cap:", string_downcase((&s[i..e] /* approximate: byte-string sub, panics off a UTF-8 boundary */)))))
        } else {
            xal_iface_hdr_loop(s, e, n, depth, bdepth, 0, may_if, acc)
        }
    } else if (mode == 8) {
        xal_iface_hdr_loop(s, e, n, depth, bdepth, 10, true, xal_xif_push_tok(acc, string_downcase((&s[i..e] /* approximate: byte-string sub, panics off a UTF-8 boundary */))))
    } else if (mode == 9) {
        xal_iface_hdr_loop(s, e, n, depth, bdepth, 9, true, xal_xif_push_tok(acc, string_downcase((&s[i..e] /* approximate: byte-string sub, panics off a UTF-8 boundary */))))
    } else if (mode == 10) {
        if ((c == 33) && (al_wrap((e - i)) >= 2)) {
            xal_iface_hdr_loop(s, e, n, depth, bdepth, 0, true, xal_xif_push_tok(acc, concat("!cap:", string_downcase((&s[i..e] /* approximate: byte-string sub, panics off a UTF-8 boundary */)))))
        } else {
            xal_iface_hdr_loop(s, e, n, depth, bdepth, 0, may_if, acc)
        }
    } else if (mode == 11) {
        if ((c == 33) && (al_wrap((e - i)) >= 2)) {
            xal_iface_hdr_loop(s, e, n, depth, bdepth, 13, true, xal_xif_push_tok(xal_xif_push_tok(acc, "(!cap"), string_downcase((&s[i..e] /* approximate: byte-string sub, panics off a UTF-8 boundary */))))
        } else {
            xal_iface_hdr_loop(s, e, n, depth, bdepth, 0, may_if, acc)
        }
    } else if (mode == 12) {
        xal_iface_hdr_loop(s, e, n, depth, bdepth, 12, true, xal_xif_push_tok(acc, string_downcase((&s[i..e] /* approximate: byte-string sub, panics off a UTF-8 boundary */))))
    } else if (mode == 13) {
        xal_iface_hdr_loop(s, e, n, depth, bdepth, 13, true, xal_xif_push_tok(acc, string_downcase((&s[i..e] /* approximate: byte-string sub, panics off a UTF-8 boundary */))))
    } else {
        xal_iface_hdr_loop(s, e, n, depth, bdepth, 0, may_if, acc)
    }
}

/// Single-pass conservative scanner hashing only XIF-relevant forms (struct/defstruct/data/type/module/export/import + def/defun headers & caps),
/// skipping function bodies and comments while failing closed to full-h16 on defmacro, |...|, escapes, control bytes, or unusual syntax.
/// A bare `&rest` parameter marker counts as interface, even with no typed parameter and no return type: the
/// marker is what tells a dependent unit to pack its call sites, so a unit that gains or loses one must
/// produce a different header key instead of being written off as interface-free.
/// Modes: 0=skip body, 1=form head at bdepth+1, 2=record full decl form, 3=module name, 4=def header start, 5=def params start,
/// 6=def params body, 7=after def params (expect -> or !cap or skip), 8=return-type start, 9=return-type list body,
/// 10=after return-type (expect !cap or skip), 11=tentative cap list start, 12=generic def header body, 13=cap list body.
pub fn xal_iface_hdr_loop(s: Val, i: Val, n: Val, depth: Val, bdepth: Val, mode: Val, may_if: Val, acc: Val) -> Val {
    if (i >= n) {
        if ((depth == 0) && (bdepth == 0)) {
            ((if al_truthy(&(may_if)) { xal_hash16(bytes_concat(reverse(acc))) } else { "" }), may_if)
        } else {
            (None, true)
        }
    } else {
        let c = al_at(s, i);
        if ((c == 32) || (c == 10) || (c == 9) || (c == 13)) {
            xal_iface_hdr_loop(s, bytes_skip_ws(s, al_wrap((i + 1))), n, depth, bdepth, mode, may_if, acc)
        } else if (c < 32) {
            (None, true)
        } else if (c == 59) {
            let nl = bytes_find_byte(s, al_wrap((i + 1)), 10);
            xal_iface_hdr_loop(s, (if (nl < 0) { n } else { al_wrap((nl + 1)) }), n, depth, bdepth, mode, may_if, acc)
        } else if ((c == 124) || (c == 92)) {
            (None, true)
        } else if (c == 34) {
            let ni = xal_mac_skip_str(s, al_wrap((i + 1)), n);
            if (depth == bdepth) {
                (None, true)
            } else if ((mode == 1) || (mode == 3) || (mode == 4) || (mode == 5) || (mode == 12) || (mode == 13)) {
                (None, true)
            } else if ((mode == 2) || (mode == 6) || (mode == 9)) {
                xal_iface_hdr_loop(s, ni, n, depth, bdepth, mode, may_if, xal_xif_push_tok(acc, (&s[i..ni] /* approximate: byte-string sub, panics off a UTF-8 boundary */)))
            } else if (mode == 8) {
                xal_iface_hdr_loop(s, ni, n, depth, bdepth, 10, true, xal_xif_push_tok(acc, (&s[i..ni] /* approximate: byte-string sub, panics off a UTF-8 boundary */)))
            } else {
                xal_iface_hdr_loop(s, ni, n, depth, bdepth, 0, may_if, acc)
            }
        } else if ((c == 39) || (c == 96) || (c == 44)) {
            if (depth == bdepth) {
                (None, true)
            } else if ((mode == 1) ||
                (mode == 3) ||
                (mode == 4) ||
                (mode == 5) ||
                (mode == 8) ||
                (mode == 12) ||
                (mode == 13)) {
                (None, true)
            } else if ((mode == 2) || (mode == 6) || (mode == 9)) {
                let ni = if ((c == 44) && (al_wrap((i + 1)) < n) && (al_at(s, al_wrap((i + 1))) == 64)) {
                    al_wrap((i + 2))
                } else {
                    al_wrap((i + 1))
                };
                xal_iface_hdr_loop(s, ni, n, depth, bdepth, mode, may_if, xal_xif_push_tok(acc, (&s[i..ni] /* approximate: byte-string sub, panics off a UTF-8 boundary */)))
            } else {
                xal_iface_hdr_loop(s, al_wrap((i + 1)), n, depth, bdepth, 0, may_if, acc)
            }
        } else if ((c == 35) && (al_wrap((i + 1)) < n) && (al_at(s, al_wrap((i + 1))) == 40)) {
            if ((depth == bdepth) ||
                (mode == 1) ||
                (mode == 2) ||
                (mode == 3) ||
                (mode == 4) ||
                (mode == 5) ||
                (mode == 6) ||
                (mode == 8) ||
                (mode == 9) ||
                (mode == 12) ||
                (mode == 13)) {
                (None, true)
            } else {
                xal_iface_hdr_loop(s, al_wrap((i + 1)), n, depth, bdepth, 0, may_if, acc)
            }
        } else if (c == 40) {
            xal_iface_hdr_open(s, i, n, depth, bdepth, mode, may_if, acc)
        } else if (c == 41) {
            xal_iface_hdr_close(s, i, n, depth, bdepth, mode, may_if, acc)
        } else {
            xal_iface_hdr_atom(s, i, n, depth, bdepth, mode, may_if, acc, c)
        }
    }
}

/// Compute a conservative XIF1 header cache key (falling back to full-h16 on defmacro/escapes) plus may-have-iface flag.
pub fn xal_iface_header_key(src: Val, full_h16: Val) -> Val {
    if src.is_none() {
        (full_h16, true)
    } else {
        let n = src.len();
        let (hdr_h16, may_if) = xal_iface_hdr_loop(src, xal_skip_shebang(src, n), n, 0, 0, 0, None, None);
        if (!al_truthy(&(may_if))) {
            ("", None)
        } else if hdr_h16.is_none() {
            (full_h16, true)
        } else {
            (hdr_h16, true)
        }
    }
}

/// Probe HMAC-authenticated .xif interface files (using header-key to skip body-only edits and keeping hit bytes) and enqueue 'iface' jobs for misses.
// !caps: (!fs-ro !try)
pub fn xal_xif_collect_loop_with(orig_paths: Val, paths: Val, hashes: Val, sizes: Val, idx: Val, comp_key: Val, cache_dir: Val, compiler_bin: Val, secret: Val, src_map: Val, jobs_rev: Val, out_rev: Val) -> Val {
    if paths.is_none() {
        (reverse(jobs_rev), reverse(out_rev))
    } else {
        let p = head(paths);
        let h16 = head(hashes);
        let cached_src = (if al_truthy(&(src_map)) { src_map.get(idx) } else { None });
        let src = (if al_truthy(&(cached_src)) { cached_src } else { xal_read_matching_source(p, h16) });
        let (xif_key, may_if) = xal_iface_header_key(src, h16);
        if ((!src.is_none()) && (!al_truthy(&(may_if)))) {
            xal_xif_collect_loop_with(tail(orig_paths), tail(paths), tail(hashes), tail(sizes), al_wrap((idx + 1)), comp_key, cache_dir, compiler_bin, secret, src_map, jobs_rev, cons(None, out_rev))
        } else {
            let xp = xal_xif_path(cache_dir, comp_key, xif_key);
            let txt = xal_read_authentic(secret, xp);
            if al_truthy(&(txt)) {
                xal_xif_collect_loop_with(tail(orig_paths), tail(paths), tail(hashes), tail(sizes), al_wrap((idx + 1)), comp_key, cache_dir, compiler_bin, secret, src_map, jobs_rev, cons(cons(sym("hit"), txt), out_rev))
            } else {
                let job = vec![
                    sym("iface"),
                    compiler_bin,
                    p,
                    None,
                    vec![cache_dir, idx, h16, head(orig_paths)],
                    xp,
                    head(sizes),
                    secret
                ];
                xal_xif_collect_loop_with(tail(orig_paths), tail(paths), tail(hashes), tail(sizes), al_wrap((idx + 1)), comp_key, cache_dir, compiler_bin, secret, src_map, cons(job, jobs_rev), cons(cons(sym("miss"), xp), out_rev))
            }
        }
    }
}

/// Authenticate and parse every unit's .xif interface file (reusing already-authenticated hit bytes) into an index->interface map.
// !caps: (!fs-ro !try)
pub fn xal_xif_load_all(xps: Val, secret: Val, idx: Val, acc: Val) -> Val {
    if xps.is_none() {
        (acc, None)
    } else {
        let xp = head(xps);
        if xp.is_none() {
            xal_xif_load_all(tail(xps), secret, al_wrap((idx + 1)), map_put(acc, idx, vec![None, None, None]))
        } else if (pairp(xp) && al_eq(head(xp), sym("hit"))) {
            let (rec, perr) = xal_xif_parse(tail(xp));
            if al_truthy(&(perr)) {
                (None, concat(perr, ": cached interface"))
            } else {
                xal_xif_load_all(tail(xps), secret, al_wrap((idx + 1)), map_put(acc, idx, rec))
            }
        } else {
            let path = (if pairp(xp) { tail(xp) } else { xp });
            let txt = xal_read_authentic(secret, path);
            if txt.is_none() {
                (None, concat("Cannot read module interface: ", path))
            } else {
                let (rec, perr) = xal_xif_parse(txt);
                if al_truthy(&(perr)) {
                    (None, concat(perr, ": ", path))
                } else {
                    xal_xif_load_all(tail(xps), secret, al_wrap((idx + 1)), map_put(acc, idx, rec))
                }
            }
        }
    }
}

/// Test whether `s` occurs in a list of strings (used to skip a generic struct/data's own type parameters).
pub fn xal_xif_str_in_list(s: String, xs: Val) -> bool {
    if (!pairp(xs)) {
        None
    } else if (stringp(head(xs)) && (s == head(xs))) {
        true
    } else {
        xal_xif_str_in_list(s, tail(xs))
    }
}

/// Test whether trigger owner list `idxs` includes any sibling unit index other than `self`.
pub fn xal_xif_has_sib_idx(idxs: XalIntlist, self_: i64) -> bool {
    if idxs.is_none() {
        None
    } else if (!(head(idxs) == self_)) {
        true
    } else {
        xal_xif_has_sib_idx(tail(idxs), self_)
    }
}

/// Test whether any non-type-parameter symbol in `syms` triggers a sibling unit's metas in `tmap`.
pub fn xal_xif_syms_hit_sib(syms: XalStrlist, tparams: Val, self_: i64, tmap: HashMap<String, XalIntlist>) -> bool {
    if syms.is_none() {
        None
    } else {
        let tok = head(syms);
        if ((!(al_truthy(&(xal_xif_str_in_list(tok, tparams))))) &&
            al_truthy(&(xal_xif_has_sib_idx(xal_xif_trig_idxs(tok, tmap), self_)))) {
            true
        } else {
            xal_xif_syms_hit_sib(tail(syms), tparams, self_, tmap)
        }
    }
}

/// Find the byte index of the last `/` in `s` (or -1 when absent) to derive generated constructor names.
pub fn xal_xif_last_slash(s: String, i: i64, n: i64, last: i64) -> i64 {
    if (i >= n) {
        last
    } else {
        xal_xif_last_slash(s, al_wrap((i + 1)), n, (if (al_at(s, i) == 47) { i } else { last }))
    }
}

/// Derive the generated constructor name (`make-<s>` or `<mod>/make-<s>`) for struct name `nstr`.
pub fn xal_xif_struct_ctor_name(nstr: String) -> String {
    let sl = xal_xif_last_slash(nstr, 0, nstr.len(), -1);
    if (sl < 0) {
        concat("make-", nstr)
    } else {
        concat((&nstr[0..al_wrap((sl + 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */), "make-", (&nstr[al_wrap((sl + 1))..nstr.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
    }
}

/// Find the 2-arity constructor stub text for `ctor` in a unit's parsed XIF1 `S` records, or nil.
pub fn xal_xif_find_ctor2_stub(sigs: XalVeclist, ctor: String) -> Val {
    if sigs.is_none() {
        None
    } else {
        let sg = head(sigs);
        if ((al_at(sg, 0) == ctor) && (al_at(sg, 1) == 2)) {
            al_at(sg, 2)
        } else {
            xal_xif_find_ctor2_stub(tail(sigs), ctor)
        }
    }
}

/// Detect a 1-field struct `(struct S (x T))` that phase 1 misparsed as 2 untyped fields because `T` is a sibling type:
/// its generated 2-arg constructor stub `(def make-s (x t) ...)` carries the candidate type name `t` as its 2nd param.
pub fn xal_xif_one_field_hit_sib(nstr: String, sigs: XalVeclist, tparams: Val, self_: i64, tmap: HashMap<String, XalIntlist>) -> bool {
    let stub = xal_xif_find_ctor2_stub(sigs, xal_xif_struct_ctor_name(nstr));
    if stub.is_none() {
        None
    } else {
        let r = try_parse_lisp(stub);
        if (!(al_eq(al_at(r, 0), sym("ok")))) {
            None
        } else {
            let fs = al_at(r, 1);
            let f = (if pairp(fs) { head(fs) } else { None });
            let ps = (if (pairp(f) && pairp(tail(f)) && pairp(tail(tail(f)))) { nth(2, f) } else { None });
            let p2 = (if (pairp(ps) && pairp(tail(ps))) { head(tail(ps)) } else { None });
            if (symbolp(p2) && (!p2.is_none())) {
                let tok = string_downcase(p2.to_string());
                if (!(al_truthy(&(xal_xif_str_in_list(tok, tparams))))) {
                    xal_xif_has_sib_idx(xal_xif_trig_idxs(tok, tmap), self_)
                } else {
                    None
                }
            } else {
                None
            }
        }
    }
}

/// Test whether one `__xa_struct_meta` or `__xa_data_meta` string references any sibling meta trigger in `tmap`.
pub fn xal_xif_sd_meta_needs_p(m: String, sigs: XalVeclist, self_: i64, tmap: HashMap<String, XalIntlist>) -> bool {
    if al_truthy(&(string_eq_at(m, 0, "(__xa_struct_meta"))) {
        let r = try_parse_lisp(m);
        if (!(al_eq(al_at(r, 0), sym("ok")))) {
            true
        } else {
            let fs = al_at(r, 1);
            let f = (if pairp(fs) { head(fs) } else { None });
            let nstr = (if (pairp(f) && pairp(tail(f)) && stringp(nth(1, f))) { nth(1, f) } else { "" });
            let nf = (if (pairp(f) && pairp(tail(tail(f))) && numberp(nth(2, f))) { nth(2, f) } else { 0 });
            let ftypes = (if (pairp(f) && pairp(tail(tail(tail(f))))) { nth(3, f) } else { None });
            let rawftypes = (if (pairp(f) && pairp(tail(tail(tail(tail(tail(f))))))) { nth(5, f) } else { None });
            let tparams = (if (pairp(f) && pairp(tail(tail(tail(tail(tail(tail(f)))))))) { nth(6, f) } else { None });
            if al_truthy(&(xal_xif_syms_hit_sib(xal_xif_syms_loop(vec![rawftypes], None), tparams, self_, tmap))) {
                true
            } else {
                if (nf == 2) {
                    if (ftypes == vec![0, 0]) {
                        if (rawftypes == vec![0, 0]) {
                            xal_xif_one_field_hit_sib(nstr, sigs, tparams, self_, tmap)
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
    } else if al_truthy(&(string_eq_at(m, 0, "(__xa_data_meta"))) {
        let r = try_parse_lisp(m);
        if (!(al_eq(al_at(r, 0), sym("ok")))) {
            true
        } else {
            let fs = al_at(r, 1);
            let f = (if pairp(fs) { head(fs) } else { None });
            let tparams = (if (pairp(f) && pairp(tail(tail(tail(tail(tail(f))))))) { nth(5, f) } else { None });
            let rawvars = (if (pairp(f) && pairp(tail(tail(tail(tail(tail(tail(f)))))))) { nth(6, f) } else { None });
            xal_xif_syms_hit_sib(xal_xif_syms_loop(vec![rawvars], None), tparams, self_, tmap)
        }
    } else {
        None
    }
}

/// Scan a unit's phase-1 metas to decide whether any own struct/data meta depends on a sibling meta trigger.
pub fn xal_xif_sd_needs_refine_loop(metas: XalStrlist, sigs: XalVeclist, self_: i64, tmap: HashMap<String, XalIntlist>) -> bool {
    if metas.is_none() {
        None
    } else if al_truthy(&(xal_xif_sd_meta_needs_p(head(metas), sigs, self_, tmap))) {
        true
    } else {
        xal_xif_sd_needs_refine_loop(tail(metas), sigs, self_, tmap)
    }
}

/// Gate interface phase 2: true only when unit `self` defines a struct/data whose field types mention a sibling trigger.
pub fn xal_xif_sd_needs_refine_p(self_: i64, rec: Vec<Val>, ictx: Vec<Val>) -> bool {
    xal_xif_sd_needs_refine_loop(al_at(rec, 1), al_at(rec, 2), self_, al_at(ictx, 1))
}

/// Polynomial ADT name hash mod 100000 seeded with 7, mirroring the compiler's xa-data-str-hash over the name bytes.
pub fn xal_dbase_hash(s: String, i: i64, n: i64, acc: i64) -> i64 {
    if (i >= n) {
        acc
    } else {
        xal_dbase_hash(s, al_wrap((i + 1)), n, al_mod(al_wrap((al_wrap((acc * 31)) + al_at(s, i))), 100000))
    }
}

/// First free 64-tag slot base at or after hash slot `h` (wrapping), mirroring xa-data-alloc-base-loop; -1 if exhausted.
pub fn xal_dbase_alloc(h: i64, cnt: i64, taken: XalIdxset) -> i64 {
    if (cnt >= 100000) {
        -1
    } else {
        let base = al_wrap((1000 + al_wrap((h * 64))));
        if taken.contains_key(base) {
            xal_dbase_alloc(al_mod(al_wrap((h + 1)), 100000), al_wrap((cnt + 1)), taken)
        } else {
            base
        }
    }
}

/// (name . base) of an XIF1 `__xa_data_meta` or private `__xa_data_base` metadata text, or nil for any other meta.
pub fn xal_dbase_meta_nb(m: String) -> Val {
    if (!(al_truthy(&(string_eq_at(m, 0, "(__xa_data_meta"))) ||
        al_truthy(&(string_eq_at(m, 0, "(__xa_data_base"))))) {
        None
    } else {
        let r = try_parse_lisp(m);
        if (!(al_eq(al_at(r, 0), sym("ok")))) {
            None
        } else {
            let fs = al_at(r, 1);
            let f = (if pairp(fs) { head(fs) } else { None });
            if (pairp(f) && pairp(tail(f)) && pairp(tail(tail(f))) && stringp(nth(1, f)) && numberp(nth(2, f))) {
                cons(nth(1, f), nth(2, f))
            } else {
                None
            }
        }
    }
}

/// Allocate one unit's data metas (declaration order) against the bases already taken; returns
/// (vec taken pin-items-rev mismatch) where mismatch is true when any allocated base differs from the interface's.
pub fn xal_dbase_unit(metas: XalStrlist, taken: XalIdxset, items: XalStrlist, mismatch: bool) -> Vec<Val> {
    if metas.is_none() {
        vec![taken, items, mismatch]
    } else {
        let nb = xal_dbase_meta_nb(head(metas));
        if nb.is_none() {
            xal_dbase_unit(tail(metas), taken, items, mismatch)
        } else {
            let nm = string_downcase(head(nb));
            let cb = xal_dbase_alloc(xal_dbase_hash(nm, 0, nm.len(), 7), 0, taken);
            xal_dbase_unit(tail(metas), map_put(taken, cb, true), cons(concat("(xif-meta (__xa_data_base ", format_sexp(nm), " ", cb.to_string(), "))"), items), (if al_truthy(&(mismatch)) { mismatch } else { (!(cb == tail(nb))) }))
        }
    }
}

/// Replay the whole-program tag-base allocation over units 0..n-1 in manifest order; a unit whose isolated interface
/// bases differ gets pins for ALL its data types.
pub fn xal_dbase_pins_loop(i: i64, n: i64, imap: XalIdxvecmap, taken: XalIdxset, pins: XalIdxstrmap) -> XalIdxstrmap {
    if (i >= n) {
        pins
    } else {
        let rec = imap.get(i);
        let r = xal_dbase_unit((if rec.is_none() { None } else { al_at(rec, 1) }), taken, None, None);
        xal_dbase_pins_loop(al_wrap((i + 1)), n, imap, al_at(r, 0), if al_truthy(&(al_at(r, 2))) {
            map_put(pins, i, string_join(reverse(al_at(r, 1)), " "))
        } else {
            pins
        })
    }
}

/// Unit index -> space-joined `(xif-meta (__xa_data_base ...))` pin items for every unit whose phase-1 interface bases
/// are not the whole-program ones (empty map in the common no-collision case).
pub fn xal_dbase_pins(imap: XalIdxvecmap, n: i64) -> XalIdxstrmap {
    xal_dbase_pins_loop(0, n, imap, HashMap::new(), HashMap::new())
}

/// Splice pin items into a "(item ...)\n" interface item list (creating the list when it is empty).
pub fn xal_xif_items_with_pins(txt: String, pin: String) -> String {
    if (pin.len() == 0) {
        txt
    } else if (txt.len() == 0) {
        concat("(", pin, ")\n")
    } else {
        concat((&txt[0..al_wrap((txt.len() - 2))] /* approximate: byte-string sub, panics off a UTF-8 boundary */), " ", pin, ")\n")
    }
}

/// Interface context extended with the unit index -> pin items map (slot 5) for object compiles.
pub fn xal_xif_with_pins(ictx: Vec<Val>, pins: XalIdxstrmap) -> Vec<Val> {
    vec![
        al_at(ictx, 0),
        al_at(ictx, 1),
        al_at(ictx, 2),
        al_at(ictx, 3),
        al_at(ictx, 4),
        pins,
        al_vec_get_or(ictx, 6, None)
    ]
}

/// Pin items of unit `idx` from an interface context ("" when the context carries none).
pub fn xal_xif_pin_for(ictx: Vec<Val>, idx: i64) -> String {
    let pm = al_vec_get_or(ictx, 5, None);
    if pm.is_none() {
        ""
    } else {
        al_map_get_or(pm, idx, "")
    }
}

/// Plan one interface re-derivation round. Mode 'pin re-derives every pinned unit from its pins alone (its isolated
/// phase-1 interface with whole-program ADT tag bases, never sibling metas); mode 'rest re-derives every unit whose
/// struct/data metas reference a sibling trigger or that imports sibling modules and publishes an interface, skipping
/// units whose effective item string is unchanged from `prev-items`. Returns (values jobs plan next-prev-items).
// !caps: (!fs-ro !try)
pub fn xal_xif_refine_plan(idx: Val, mode: Val, pins: Val, imap: Val, ictx: Val, sums: Val, orig_paths: Val, paths: Val, hashes: Val, sizes: Val, comp_key: Val, cache_dir: Val, compiler_bin: Val, secret: Val, src_map: Val, prev_items: Val, jobs: Val, plan: Val) -> Val {
    if paths.is_none() {
        (reverse(jobs), reverse(plan), prev_items)
    } else {
        let rec = imap.get(idx);
        let sum_2 = head(sums);
        let pin = al_map_get_or(pins, idx, "");
        let has_iface = if al_truthy(&(rec)) {
            ((!((al_at(rec, 1)).is_none())) || (!((al_at(rec, 2)).is_none())))
        } else {
            None
        };
        let needs_sib = if (!(al_eq(mode, sym("pin")))) {
            if al_truthy(&(rec)) {
                al_or(
                    xal_xif_sd_needs_refine_p(idx, rec, ictx),
                    || al_or(
                        xal_t21a_needs_refine_p(idx, rec, ictx),
                        || al_or(
                            (if al_truthy(&(has_iface)) { ((al_at(sum_2, 6)).len() > 0) } else { None }),
                            || xal_xif_tgen_retry_p(al_at(rec, 1))
                        )
                    )
                )
            } else {
                None
            }
        } else {
            None
        };
        let sib = if al_truthy(&(needs_sib)) {
            xal_xif_meta_text_refine(idx, al_at(sum_2, 5), al_at(sum_2, 10), al_at(sum_2, 6), ictx)
        } else {
            ""
        };
        let items = (if al_eq(mode, sym("pin")) { xal_xif_items_with_pins("", pin) } else { (if (sib.len() == 0) { "" } else { xal_xif_items_with_pins(sib, pin) }) });
        let unchanged = (
            (!(al_eq(mode, sym("pin")))) &&
            ((items.len() > 0) && (al_map_get_or(prev_items, idx, "") == items))
        );
        if ((items.len() == 0) || al_truthy(&(unchanged))) {
            xal_xif_refine_plan(al_wrap((idx + 1)), mode, pins, imap, ictx, tail(sums), tail(orig_paths), tail(paths), tail(hashes), tail(sizes), comp_key, cache_dir, compiler_bin, secret, src_map, prev_items, jobs, plan)
        } else {
            let p = head(paths);
            let h16 = head(hashes);
            let cached_src = (if al_truthy(&(src_map)) { src_map.get(idx) } else { None });
            let src = (if al_truthy(&(cached_src)) { cached_src } else { xal_read_matching_source(p, h16) });
            let nprev = (if al_eq(mode, sym("pin")) { prev_items } else { map_put(prev_items, idx, items) });
            let (hkey, _may) = xal_iface_header_key(src, h16);
            let xp = xal_xif_path(cache_dir, comp_key, xal_hash16_multi(vec!["xifr3", hkey, items]));
            let txt = xal_read_authentic(secret, xp);
            if al_truthy(&(txt)) {
                xal_xif_refine_plan(al_wrap((idx + 1)), mode, pins, imap, ictx, tail(sums), tail(orig_paths), tail(paths), tail(hashes), tail(sizes), comp_key, cache_dir, compiler_bin, secret, src_map, nprev, jobs, cons(cons(idx, cons(sym("hit"), txt)), plan))
            } else {
                xal_xif_refine_plan(al_wrap((idx + 1)), mode, pins, imap, ictx, tail(sums), tail(orig_paths), tail(paths), tail(hashes), tail(sizes), comp_key, cache_dir, compiler_bin, secret, src_map, nprev, cons(
                    vec![
                        sym("iface"),
                        compiler_bin,
                        p,
                        items,
                        vec![cache_dir, idx, h16, head(orig_paths)],
                        xp,
                        head(sizes),
                        secret
                    ],
                    jobs
                ), cons(cons(idx, cons(sym("miss"), xp)), plan))
            }
        }
    }
}

/// Whether a unit's interface carries the Wave-T14 `(__xa_tgen_retry)` marker: its templates could not expand without
/// sibling metas, so its interface is re-derived with them like any other sibling-dependent unit.
pub fn xal_xif_tgen_retry_p(metas: XalStrlist) -> bool {
    if metas.is_none() {
        None
    } else if al_truthy(&(string_eq_at(head(metas), 0, "(__xa_tgen_retry"))) {
        true
    } else {
        xal_xif_tgen_retry_p(tail(metas))
    }
}

/// Parse every planned refined interface (authenticating misses just written) into the index->interface map,
/// tracking whether any unit's parsed interface changed.
// !caps: (!fs-ro !try)
pub fn xal_xif_refine_load(plan: Val, imap: Val, secret: Val, changed: Val) -> Val {
    if plan.is_none() {
        (imap, None, changed)
    } else {
        let idx = head(head(plan));
        let ent = tail(head(plan));
        let txt = (if al_eq(head(ent), sym("hit")) { tail(ent) } else { xal_read_authentic(secret, tail(ent)) });
        if txt.is_none() {
            (None, concat("Cannot read refined module interface: ", tail(ent)), None)
        } else {
            let (rec, perr) = xal_xif_parse(txt);
            if al_truthy(&(perr)) {
                (None, concat(perr, ": refined interface"), None)
            } else {
                let old = imap.get(idx);
                xal_xif_refine_load(tail(plan), map_put(imap, idx, rec), secret, (if al_truthy(&(changed)) { changed } else { (!(old == rec)) }))
            }
        }
    }
}

/// Run one planned interface re-derivation round (`mode` 'pin or 'rest) and load its interfaces into `imap`.
// !caps: (!io !fs !exec !actors !try)
pub fn xal_xif_refine_round(mode: Val, pins: Val, imap: Val, ictx: Val, sums: Val, orig_paths: Val, paths: Val, hashes: Val, sizes: Val, comp_key: Val, cache_dir: Val, compiler_bin: Val, secret: Val, src_map: Val, prev_items: Val, nw: Val) -> Val {
    let (jobs, plan, nprev) = xal_xif_refine_plan(0, mode, pins, imap, ictx, sums, orig_paths, paths, hashes, sizes, comp_key, cache_dir, compiler_bin, secret, src_map, prev_items, None, None);
    if plan.is_none() {
        (imap, None, None, nprev)
    } else {
        let jerr = xal_run_compile_jobs(jobs, nw);
        if al_truthy(&(jerr)) {
            (None, jerr, None, nprev)
        } else {
            let (imap2, lerr, changed) = xal_xif_refine_load(plan, imap, secret, None);
            (imap2, lerr, changed, nprev)
        }
    }
}

/// Fixed-point sibling-interface refinement loop converging multi-hop cross-unit imports and alias chains; fails closed if max-rounds is reached while still changing.
// !caps: (!io !fs !exec !actors !try)
pub fn xal_xif_refine_fp(round: Val, max_rounds: Val, pins: Val, imap: Val, ictx: Val, sums: Val, orig_paths: Val, paths: Val, hashes: Val, sizes: Val, comp_key: Val, cache_dir: Val, compiler_bin: Val, secret: Val, src_map: Val, prev_items: Val, nw: Val) -> Val {
    if (round >= max_rounds) {
        (None, concat("Link error: XIF1 interface refinement did not converge within ", max_rounds.to_string(), " rounds"))
    } else {
        let (imap1, err, changed, nprev) = xal_xif_refine_round(sym("rest"), pins, imap, ictx, sums, orig_paths, paths, hashes, sizes, comp_key, cache_dir, compiler_bin, secret, src_map, prev_items, nw);
        if al_truthy(&(err)) {
            (None, err)
        } else if (!al_truthy(&(changed))) {
            (imap1, None)
        } else {
            xal_xif_refine_fp(al_wrap((round + 1)), max_rounds, pins, imap1, xal_xif_context(imap1, xal_list_len(paths), HashMap::new()), sums, orig_paths, paths, hashes, sizes, comp_key, cache_dir, compiler_bin, secret, src_map, nprev, nw)
        }
    }
}

/// Interface phase 2 (N-01/N-02): a unit's isolated interface parses its struct/data fields and sibling imports without
/// sibling `type` aliases, struct names, or module interfaces, while its compile sees them; re-derive such interfaces to
/// a fixed point with exactly the sibling metas the unit's compile receives so dependents get the same raw-f64/raw-i64
/// layout, single-field arity, and qualified imported types. When some unit's isolated ADT tag bases are not the
/// whole-program ones, a pins-only round first gives every unit its whole-program bases, so refinement never collides.
// !caps: (!io !fs !exec !actors !try)
pub fn xal_xif_refine(imap: Val, ictx: Val, sums: Val, orig_paths: Val, paths: Val, hashes: Val, sizes: Val, comp_key: Val, cache_dir: Val, compiler_bin: Val, secret: Val, src_map: Val, nw: Val) -> Val {
    let n = xal_list_len(paths);
    let max_rounds = (if (n < 8) { 12 } else { al_wrap((n + 4)) });
    let pins = xal_dbase_pins(imap, n);
    if (pins.len() == 0) {
        xal_xif_refine_fp(0, max_rounds, pins, imap, ictx, sums, orig_paths, paths, hashes, sizes, comp_key, cache_dir, compiler_bin, secret, src_map, HashMap::new(), nw)
    } else {
        let (imap1, perr, _ch, _np) = xal_xif_refine_round(sym("pin"), pins, imap, ictx, sums, orig_paths, paths, hashes, sizes, comp_key, cache_dir, compiler_bin, secret, src_map, HashMap::new(), nw);
        if al_truthy(&(perr)) {
            (None, perr)
        } else {
            xal_xif_refine_fp(0, max_rounds, pins, imap1, xal_xif_context(imap1, n, HashMap::new()), sums, orig_paths, paths, hashes, sizes, comp_key, cache_dir, compiler_bin, secret, src_map, HashMap::new(), nw)
        }
    }
}

/// A struct/data type name may be defined by exactly one module: two modules
/// defining the same name with different layouts would silently share the type
/// tag and confuse every cross-module accessor. Modules that only USE a type
/// carry no meta for it, so they are unaffected.
/// Unescape the first double-quoted string literal in an XIF1 'M' metadata S-expression.
pub fn xal_xif_meta_name_loop(m: String, i: i64, n: i64, start: i64, acc: XalStrlist) -> Val {
    if (i >= n) {
        None
    } else if (al_at(m, i) == 34) {
        bytes_concat(reverse(cons((&m[start..i] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc)))
    } else if (al_at(m, i) == 92) {
        if (al_wrap((i + 1)) >= n) {
            None
        } else {
            let c = al_at(m, al_wrap((i + 1)));
            let rep = (if (c == 110) { "\n" } else { (if (c == 116) { "\t" } else { (if (c == 114) { "\r" } else { (if (c == 34) { "\"" } else { (if (c == 92) { "\\" } else { (&m[al_wrap((i + 1))..al_wrap((i + 2))] /* approximate: byte-string sub, panics off a UTF-8 boundary */) }) }) }) }) });
            xal_xif_meta_name_loop(m, al_wrap((i + 2)), n, al_wrap((i + 2)), cons(rep, cons((&m[start..i] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc)))
        }
    } else {
        xal_xif_meta_name_loop(m, al_wrap((i + 1)), n, start, acc)
    }
}

/// Extract the double-quoted struct/data type name from an XIF1 'M' metadata S-expression.
pub fn xal_xif_meta_name(m: String) -> Val {
    let q1 = string_find(m, "\"", 0);
    if (q1 >= 0) {
        xal_xif_meta_name_loop(m, al_wrap((q1 + 1)), m.len(), al_wrap((q1 + 1)), None)
    } else {
        None
    }
}

/// Duplicate-detection kind and display name of one XIF1 'M' metadata record: a module, a struct/data/trait type
/// name, or a (trait, type) impl pair, which two units must never both provide.
pub fn xal_xif_meta_dup_key(m: String) -> Val {
    if al_truthy(&(xal_t15_member_p(xal_t15_meta_head(m), vec!["__xa_impl_meta2", "__xa_xif_feat"]))) {
        None
    } else if (xal_t15_meta_head(m) == "__xa_newtype_meta") {
        xal_t21a_dup_key(m)
    } else if al_truthy(&(xal_xu_head_p(xal_t15_meta_head(m)))) {
        xal_xu_dup_key(m)
    } else {
        xal_xif_meta_dup_key_1(m)
    }
}

/// Duplicate key of a Wave-T11 record (`xal-xif-meta-dup-key`; a meta2 impl is covered by the overlap pass).
pub fn xal_xif_meta_dup_key_1(m: String) -> Val {
    if (xal_t15_meta_head(m) == "__xa_impl_meta") {
        let r = try_parse_lisp(m);
        if (!(al_eq(al_at(r, 0), sym("ok")))) {
            None
        } else {
            let fs = al_at(r, 1);
            if (!pairp(fs)) {
                None
            } else {
                let f = head(fs);
                if (pairp(f) && (xal_list_len(f) >= 3) && stringp(nth(1, f)) && stringp(nth(2, f))) {
                    cons("impl", concat(nth(1, f), " for ", nth(2, f)))
                } else {
                    None
                }
            }
        }
    } else {
        let nm = xal_xif_meta_name(m);
        if nm.is_none() {
            None
        } else if (al_truthy(&(string_eq_at(m, 0, "(__xa_tgen_meta"))) ||
            al_truthy(&(string_eq_at(m, 0, "(__xa_tgen_none")))) {
            cons("tgen", nm)
        } else {
            cons((if al_truthy(&(string_eq_at(m, 0, "(__xa_mod_meta"))) { "mod" } else { "typ" }), nm)
        }
    }
}

/// Message prefix naming what a cross-unit metadata collision duplicates.
pub fn xal_xif_dup_kind_msg(kind: String) -> String {
    if (kind == "mod") {
        "Link error: duplicate module "
    } else if (kind == "impl") {
        "Link error: duplicate impl of trait "
    } else if (kind == "tgen") {
        "Link error: duplicate constrained generic template "
    } else if (kind == "pimpl") {
        "Link error: duplicate parameterized impl template transport of trait "
    } else if (kind == "tdef") {
        "Link error: duplicate default method template of trait "
    } else {
        "Link error: duplicate struct/data type "
    }
}

/// Check one unit's module, struct/data/trait type, and impl metadata entries against previously seen owners to
/// reject cross-file module, type, or (trait, type) impl collisions.
pub fn xal_xif_dup_metas(ms: XalStrlist, idx: i64, paths: XalStrlist, seen: HashMap<String, Val>) -> (Val, HashMap<String, Val>) {
    if ms.is_none() {
        cons(None, seen)
    } else {
        let m = head(ms);
        let kn = xal_xif_meta_dup_key(m);
        if kn.is_none() {
            xal_xif_dup_metas(tail(ms), idx, paths, seen)
        } else {
            let r = xal_t21a_dup_step(m, kn, idx, paths, seen);
            if al_truthy(&(head(r))) {
                r
            } else {
                xal_xif_dup_metas(tail(ms), idx, paths, tail(r))
            }
        }
    }
}

/// `((method . trait) ...)` of every method the `__xa_trait_meta` records of one unit declare.
pub fn xal_xif_trait_methods_of(ms: XalStrlist, acc: Vec<Val>) -> Vec<Val> {
    if ms.is_none() {
        acc
    } else {
        let m = head(ms);
        let h = xal_t15_meta_head(m);
        let r = if al_truthy(&(xal_t15_member_p(h, vec!["__xa_trait_meta", "__xa_trait_meta2"]))) {
            try_parse_lisp(m)
        } else {
            None
        };
        let f = if ((!r.is_none()) && al_eq(al_at(r, 0), sym("ok")) && pairp(al_at(r, 1))) {
            head(al_at(r, 1))
        } else {
            None
        };
        xal_xif_trait_methods_of(tail(ms), (if (h == "__xa_trait_meta2") { xal_t15_trait2_members(f, acc) } else { (if (pairp(f) && (xal_list_len(f) == 5) && stringp(nth(1, f))) { xal_t15_assoc_names(nth(4, f), nth(1, f), acc) } else { acc }) }))
    }
}

/// Names of a unit's packed public top-level definitions (an XSG8 summary's u32-length-prefixed name and u32 arity
/// pairs), untyped functions included.
pub fn xal_top_ord_names(tbin: String, pos: i64, n: i64, acc: XalStrlist) -> XalStrlist {
    if (pos >= n) {
        acc
    } else {
        let (nm, p1) = xal_read_str_at(tbin, pos);
        xal_top_ord_names(tbin, al_wrap((p1 + 4)), n, cons(nm, acc))
    }
}

/// Records unit `idx` as an owner of every name in `names`.
pub fn xal_xif_add_owners(names: XalStrlist, idx: i64, owners: HashMap<String, XalIntlist>) -> HashMap<String, XalIntlist> {
    if names.is_none() {
        owners
    } else {
        xal_xif_add_owners(tail(names), idx, map_put(owners, head(names), cons(idx, al_map_get_or(owners, head(names), None))))
    }
}

/// Names of the XIF1 `S` signatures of one unit: its typed functions and the generated struct / ADT helpers
/// (`make-foo`, `foo-p`, `foo-x`, `foo-with-x`, constructors and accessors).
pub fn xal_xif_sig_names(sigs: XalVeclist, acc: XalStrlist) -> XalStrlist {
    if sigs.is_none() {
        acc
    } else {
        xal_xif_sig_names(tail(sigs), cons(al_at(head(sigs), 0), acc))
    }
}

/// Owner map of every name some unit defines for its siblings: XIF1 `S` signatures and, from the XSG8 summaries,
/// every public top-level definition.
pub fn xal_xif_owner_map(i: i64, n: i64, imap: XalIdxvecmap, sums: XalVeclist, owners: HashMap<String, XalIntlist>) -> Val {
    if (i >= n) {
        owners
    } else {
        let o1 = xal_xif_add_owners(xal_xif_sig_names(al_at(imap.get(i), 2), None), i, owners);
        let tbin = (if pairp(sums) { al_at(head(sums), 4) } else { "" });
        let o2 = if (tbin.len() == 0) {
            o1
        } else {
            xal_xif_add_owners(xal_top_ord_names(tbin, 0, tbin.len(), None), i, o1)
        };
        xal_xif_owner_map(al_wrap((i + 1)), n, imap, (if pairp(sums) { tail(sums) } else { None }), o2)
    }
}

/// First owner of `nm` other than unit `self`, or -1.
pub fn xal_xif_other_owner(ixs: XalIntlist, self_: i64) -> i64 {
    if ixs.is_none() {
        -1
    } else if (!(head(ixs) == self_)) {
        head(ixs)
    } else {
        xal_xif_other_owner(tail(ixs), self_)
    }
}

/// Checks the trait methods of unit `i` against every definition of the other units, every user macro (macros
/// expand across all units through the shared macro prelude and per-unit wave expansion), every unqualified
/// top-level import (`iowners`, which binds a module member in unqualified call position and captures the method),
/// and every binding a module body takes and calls (`sowners`, `xal-scope-owner-map`).
pub fn xal_xif_trait_collide_unit(ms: Vec<Val>, i: i64, owners: HashMap<String, XalIntlist>, mowners: HashMap<String, i64>, iowners: HashMap<String, i64>, sowners: HashMap<String, Val>, paths: XalStrlist) -> Val {
    if ms.is_none() {
        None
    } else {
        let m = head(head(ms));
        let k = al_map_get_or(mowners, m, -1);
        let q = al_map_get_or(iowners, m, -1);
        let s = al_map_get_or(sowners, m, None);
        let j = xal_xif_other_owner(al_map_get_or(owners, m, None), i);
        if (k >= 0) {
            concat("Link error: trait method ", m, " of trait ", tail(head(ms)), " (in ", nth(i, paths), ") collides with the definition of macro ", m, " in ", nth(k, paths))
        } else if (q >= 0) {
            concat("Link error: trait method ", m, " of trait ", tail(head(ms)), " (in ", nth(i, paths), ") collides with imported name ", m, " in ", nth(q, paths))
        } else if pairp(s) {
            concat("Link error: trait method ", m, " of trait ", tail(head(ms)), " (in ", nth(i, paths), ") collides with ", tail(s), " in ", nth(head(s), paths))
        } else if (j >= 0) {
            concat("Link error: trait method ", m, " of trait ", tail(head(ms)), " (in ", nth(i, paths), ") collides with the definition of ", m, " in ", nth(j, paths))
        } else {
            xal_xif_trait_collide_unit(tail(ms), i, owners, mowners, iowners, sowners, paths)
        }
    }
}

/// Trait methods resolve by head name in every unit that sees the trait, so a method named like a function another
/// unit defines (a struct or ADT helper, a typed or untyped public function), like a user macro of any wave in any
/// unit (`mowners`), like an unqualified top-level import (`iowners`) or like a module-scope binding a module body
/// calls (`sowners`) would capture calls. Rejects every such pair across the whole manifest, independent of which
/// interfaces each unit pulls.
pub fn xal_xif_trait_collide_check_with(imap: XalIdxvecmap, sums: XalVeclist, n: i64, paths: XalStrlist, mowners: HashMap<String, i64>, iowners: HashMap<String, i64>, sowners: HashMap<String, Val>) -> Val {
    let owners = xal_xif_owner_map(0, n, imap, sums, HashMap::new());
    xal_xif_trait_collide_loop(0, n, imap, owners, mowners, iowners, sowners, paths)
}

/// Wrapper for `xal-xif-trait-collide-check-with` with no unqualified import or module-scope owners.
pub fn xal_xif_trait_collide_check(imap: XalIdxvecmap, sums: XalVeclist, n: i64, paths: XalStrlist, mowners: HashMap<String, i64>) -> Val {
    xal_xif_trait_collide_check_with(imap, sums, n, paths, mowners, HashMap::new(), HashMap::new())
}

/// Walks every unit's trait records for `xal-xif-trait-collide-check-with`.
pub fn xal_xif_trait_collide_loop(i: i64, n: i64, imap: XalIdxvecmap, owners: HashMap<String, XalIntlist>, mowners: HashMap<String, i64>, iowners: HashMap<String, i64>, sowners: HashMap<String, Val>, paths: XalStrlist) -> Val {
    if (i >= n) {
        None
    } else {
        let e = xal_xif_trait_collide_unit(xal_xif_trait_methods_of(al_at(imap.get(i), 1), None), i, owners, mowners, iowners, sowners, paths);
        if al_truthy(&(e)) {
            e
        } else {
            xal_xif_trait_collide_loop(al_wrap((i + 1)), n, imap, owners, mowners, iowners, sowners, paths)
        }
    }
}

/// Tests whether any unit's interface declares a trait.
pub fn xal_xif_any_trait_p(i: i64, n: i64, imap: XalIdxvecmap) -> bool {
    if (i >= n) {
        None
    } else if (!((xal_xif_trait_methods_of(al_at(imap.get(i), 1), None)).is_none())) {
        true
    } else {
        xal_xif_any_trait_p(al_wrap((i + 1)), n, imap)
    }
}

/// Lowercase names of the top-level `defmacro` forms of parsed source forms.
pub fn xal_macro_names_loop(forms: Vec<Val>, acc: XalStrlist) -> XalStrlist {
    if (!pairp(forms)) {
        acc
    } else if (pairp(head(forms)) &&
        symbolp(head(head(forms))) &&
        (!head(head(forms)).is_none()) &&
        (string_downcase(head(head(forms)).to_string()) == "defmacro") &&
        pairp(tail(head(forms))) &&
        symbolp(head(tail(head(forms)))) &&
        (!head(tail(head(forms))).is_none())) {
        xal_macro_names_loop(tail(forms), cons(string_downcase(head(tail(head(forms))).to_string()), acc))
    } else {
        xal_macro_names_loop(tail(forms), acc)
    }
}

/// Top-level `defmacro` names of one unit source (nil when it mentions none or does not parse: its compile reports
/// that), after any `#!` line; uses `xal-may-have-defmacro-p` so uppercase and `|...|`-escaped spellings are caught.
pub fn xal_src_macro_names(src: String) -> XalStrlist {
    if (!al_truthy(&(xal_may_have_defmacro_p(src)))) {
        None
    } else {
        let n = src.len();
        let r = try_parse_lisp((&src[xal_skip_shebang(src, n)..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
        if al_eq(al_at(r, 0), sym("ok")) {
            xal_macro_names_loop(al_at(r, 1), None)
        } else {
            None
        }
    }
}

/// Merges all `(name -> unit-idx)` entries from `src` into `dst`.
pub fn xal_merge_owner_map(src: HashMap<String, i64>, dst: HashMap<String, i64>) -> HashMap<String, i64> {
    if (src.len() == 0) {
        dst
    } else {
        xal_merge_owner_keys(map_keys(src), src, dst)
    }
}

/// Parses the authenticated leading `;; xao-xme-meta: ((macs...) (imps...))` line of an `.xme` file, returning
/// `(macs . imps)` or `nil` when missing or malformed.
pub fn xal_parse_xme_meta(txt: String) -> Val {
    if (!(al_truthy(&(string_eq_at(txt, 0, ";; xao-xme-meta: "))))) {
        None
    } else {
        let nl = bytes_find_byte(txt, 17, 10);
        if (nl < 0) {
            None
        } else {
            let r = try_parse_lisp((&txt[17..nl] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
            if (al_eq(al_at(r, 0), sym("ok")) && pairp(al_at(r, 1)) && (tail(al_at(r, 1))).is_none()) {
                let hdr = head(al_at(r, 1));
                if (pairp(hdr) &&
                    pairp(tail(hdr)) &&
                    tail(tail(hdr)).is_none() &&
                    al_truthy(&(xal_xif_str_list_p(head(hdr)))) &&
                    al_truthy(&(xal_xif_str_list_p(head(tail(hdr)))))) {
                    cons(head(hdr), head(tail(hdr)))
                } else {
                    None
                }
            } else {
                None
            }
        }
    }
}

/// Records each `(xao-pre-item <uid> (defmacro <name> ...))` of a parsed macro prelude into `acc`.
pub fn xal_prelude_macro_owners_loop(items: Vec<Val>, n_units: i64, acc: HashMap<String, i64>) -> HashMap<String, i64> {
    if (!pairp(items)) {
        acc
    } else {
        let it = head(items);
        if (pairp(it) &&
            symbolp(head(it)) &&
            (!head(it).is_none()) &&
            (string_downcase(head(it).to_string()) == "xao-pre-item") &&
            pairp(tail(it)) &&
            numberp(head(tail(it))) &&
            (head(tail(it)) >= 0) &&
            (head(tail(it)) < n_units) &&
            pairp(tail(tail(it))) &&
            tail(tail(tail(it))).is_none()) {
            let form = nth(2, it);
            if (pairp(form) &&
                symbolp(head(form)) &&
                (!head(form).is_none()) &&
                (string_downcase(head(form).to_string()) == "defmacro") &&
                pairp(tail(form)) &&
                symbolp(nth(1, form)) &&
                (!((nth(1, form)).is_none()))) {
                xal_prelude_macro_owners_loop(tail(items), n_units, map_put(acc, string_downcase((nth(1, form)).to_string()), head(tail(it))))
            } else {
                xal_prelude_macro_owners_loop(tail(items), n_units, acc)
            }
        } else {
            xal_prelude_macro_owners_loop(tail(items), n_units, acc)
        }
    }
}

/// Adds every macro from the extracted manifest prelude `pre-txt` (wave-generated macros included) to `acc`.
pub fn xal_prelude_macro_owners(pre_txt: String, n_units: i64, acc: HashMap<String, i64>) -> HashMap<String, i64> {
    if (pre_txt.len() == 0) {
        acc
    } else {
        let r = try_parse_lisp(pre_txt);
        if al_eq(al_at(r, 0), sym("ok")) {
            xal_prelude_macro_owners_loop(al_at(r, 1), n_units, acc)
        } else {
            acc
        }
    }
}

/// Macro owner map of the unit sources: each top-level `defmacro` name to the index of a unit defining it. Read only
/// when some unit declares a trait.
// !caps: (!fs-ro !try)
pub fn xal_macro_owner_map(paths: XalStrlist, i: i64, acc: HashMap<String, i64>) -> Val {
    if paths.is_none() {
        acc
    } else {
        let src = xal_read_input(head(paths));
        xal_macro_owner_map(tail(paths), al_wrap((i + 1)), (if stringp(src) { xal_put_owner(xal_src_macro_names(src), i, acc) } else { acc }))
    }
}

/// Records every `(__xa_mod_meta mname exps ...)` export list from one unit's XIF1 metas into `acc`.
pub fn xal_xif_mod_exps_of(ms: XalStrlist, acc: HashMap<String, XalStrlist>) -> HashMap<String, XalStrlist> {
    if ms.is_none() {
        acc
    } else {
        let m = head(ms);
        let r = (if al_truthy(&(string_eq_at(m, 0, "(__xa_mod_meta"))) { try_parse_lisp(m) } else { None });
        let f = if ((!r.is_none()) && al_eq(al_at(r, 0), sym("ok")) && pairp(al_at(r, 1))) {
            head(al_at(r, 1))
        } else {
            None
        };
        xal_xif_mod_exps_of(tail(ms), if (pairp(f) &&
                (xal_list_len(f) == 6) &&
                stringp(nth(1, f)) &&
                al_truthy(&(xal_xif_str_list_p(nth(2, f))))) {
            map_put(acc, string_downcase(nth(1, f)), nth(2, f))
        } else {
            acc
        })
    }
}

/// Collects `module-name -> exported-names` from all units' XIF1 metas in `imap`.
pub fn xal_imap_mod_exports(i: i64, n: i64, imap: XalIdxvecmap, acc: HashMap<String, XalStrlist>) -> HashMap<String, XalStrlist> {
    if (i >= n) {
        acc
    } else {
        xal_imap_mod_exports(al_wrap((i + 1)), n, imap, xal_xif_mod_exps_of(al_at(imap.get(i), 1), acc))
    }
}

/// Records every `(mname exps ...)` entry of `(xao-pre-mods (...))` into `acc`.
pub fn xal_pre_mod_entries(ents: Vec<Val>, acc: HashMap<String, XalStrlist>) -> HashMap<String, XalStrlist> {
    if (!pairp(ents)) {
        acc
    } else {
        let e = head(ents);
        xal_pre_mod_entries(tail(ents), if (pairp(e) &&
                (xal_list_len(e) == 5) &&
                stringp(nth(0, e)) &&
                al_truthy(&(xal_xif_str_list_p(nth(1, e))))) {
            map_put(acc, string_downcase(nth(0, e)), nth(1, e))
        } else {
            acc
        })
    }
}

/// Adds module export lists carried in `(xao-pre-mods ...)` of a parsed macro prelude into `acc`.
pub fn xal_prelude_mod_exports_loop(items: Vec<Val>, acc: HashMap<String, XalStrlist>) -> HashMap<String, XalStrlist> {
    if (!pairp(items)) {
        acc
    } else {
        let it = head(items);
        if (pairp(it) &&
            symbolp(head(it)) &&
            (!head(it).is_none()) &&
            (string_downcase(head(it).to_string()) == "xao-pre-mods") &&
            pairp(tail(it)) &&
            tail(tail(it)).is_none() &&
            pairp(head(tail(it)))) {
            xal_prelude_mod_exports_loop(tail(items), xal_pre_mod_entries(head(tail(it)), acc))
        } else {
            xal_prelude_mod_exports_loop(tail(items), acc)
        }
    }
}

/// Collects module export lists from `pre-txt` (covering macro-only modules omitted from `.xme` XIFs).
pub fn xal_prelude_mod_exports(pre_txt: String, acc: HashMap<String, XalStrlist>) -> HashMap<String, XalStrlist> {
    if (pre_txt.len() == 0) {
        acc
    } else {
        let r = try_parse_lisp(pre_txt);
        if al_eq(al_at(r, 0), sym("ok")) {
            xal_prelude_mod_exports_loop(al_at(r, 1), acc)
        } else {
            acc
        }
    }
}

/// Lowercases symbol elements of an `(import m :only (...))` list onto `acc`.
pub fn xal_sym_names_lower(xs: Vec<Val>, acc: XalStrlist) -> XalStrlist {
    if (!pairp(xs)) {
        acc
    } else if (symbolp(head(xs)) && (!head(xs).is_none())) {
        xal_sym_names_lower(tail(xs), cons(string_downcase(head(xs).to_string()), acc))
    } else {
        xal_sym_names_lower(tail(xs), acc)
    }
}

/// Prepends all elements of `xs` onto `acc`.
pub fn xal_str_prepend(xs: XalStrlist, acc: XalStrlist) -> XalStrlist {
    if xs.is_none() {
        acc
    } else {
        xal_str_prepend(tail(xs), cons(head(xs), acc))
    }
}

/// Scans `(import <mod> ...)` options, returning `(has-as has-only . only-syms)`.
pub fn xal_import_opts(opts: Vec<Val>, has_as: bool, has_only: bool, only_syms: Vec<Val>) -> Val {
    if (!pairp(opts)) {
        cons(has_as, cons(has_only, only_syms))
    } else if (symbolp(head(opts)) && (!head(opts).is_none()) && pairp(tail(opts))) {
        let k = string_downcase(head(opts).to_string());
        if (k == ":as") {
            xal_import_opts(tail(tail(opts)), true, has_only, only_syms)
        } else if (k == ":only") {
            xal_import_opts(tail(tail(opts)), has_as, true, head(tail(opts)))
        } else {
            xal_import_opts(tail(opts), has_as, has_only, only_syms)
        }
    } else {
        xal_import_opts(tail(opts), has_as, has_only, only_syms)
    }
}

/// `(name . "imported <mod>/<name>")` of each name the unqualified `(import ...)` clauses of a module body bind.
pub fn xal_mod_import_names(body: Vec<Val>, mod_exps: HashMap<String, XalStrlist>, acc: Vec<Val>) -> Vec<Val> {
    if (!pairp(body)) {
        acc
    } else {
        let f = head(body);
        xal_mod_import_names(tail(body), mod_exps, if ((xal_form_head(f) == "import") &&
                pairp(tail(f)) &&
                symbolp(head(tail(f))) &&
                (!head(tail(f)).is_none())) {
            {
                let tname = string_downcase(head(tail(f)).to_string());
                let op = xal_import_opts(tail(tail(f)), None, None, None);
                let names = (if al_truthy(&(head(op))) { None } else { (if al_truthy(&(head(tail(op)))) { xal_sym_names_lower(tail(tail(op)), None) } else { al_map_get_or(mod_exps, tname, None) }) });
                xal_imported_descs(names, tname, acc)
            }
        } else {
            acc
        })
    }
}

/// Pairs each name of `names` with its `imported <mod>/<name>` description.
pub fn xal_imported_descs(names: XalStrlist, tname: String, acc: Vec<Val>) -> Vec<Val> {
    if names.is_none() {
        acc
    } else {
        xal_imported_descs(tail(names), tname, cons(cons(head(names), concat("imported ", tname, "/", head(names))), acc))
    }
}

/// Enforce that every module and struct/data/type name across the manifest is defined by at most one unit.
pub fn xal_xif_dup_check(i: i64, n: i64, imap: XalIdxvecmap, paths: XalStrlist, seen: HashMap<String, Val>) -> Val {
    if (i >= n) {
        xal_xu_coherence(n, imap, paths)
    } else {
        let r = xal_xif_dup_metas(al_at(imap.get(i), 1), i, paths, seen);
        if al_truthy(&(head(r))) {
            head(r)
        } else {
            xal_xif_dup_check(al_wrap((i + 1)), n, imap, paths, tail(r))
        }
    }
}

/// Index XIF1 trigger tokens to the list of unit indices that provide matching struct/data metadata.
pub fn xal_xif_index_trigs(trigs: XalStrlist, idx: i64, tmap: HashMap<String, XalIntlist>) -> HashMap<String, XalIntlist> {
    if trigs.is_none() {
        tmap
    } else {
        xal_xif_index_trigs(tail(trigs), idx, map_put(tmap, head(trigs), cons(idx, al_map_get_or(tmap, head(trigs), None))))
    }
}

/// Index XIF1 typed/unique function signatures by full name and by module prefix (supporting hierarchical modules a/b/fn).
pub fn xal_xif_index_sigs(sigs: XalVeclist, idx: i64, smap: XalVecmap, msmap: HashMap<String, XalStrlist>) -> Vec<Val> {
    if sigs.is_none() {
        vec![smap, msmap]
    } else {
        let sg = head(sigs);
        let nm = al_at(sg, 0);
        let sl = xal_xif_last_slash(nm, 0, nm.len(), -1);
        let nms = if (sl > 0) {
            map_put(msmap, (&nm[0..sl] /* approximate: byte-string sub, panics off a UTF-8 boundary */), cons(
                nm,
                al_map_get_or(msmap, (&nm[0..sl] /* approximate: byte-string sub, panics off a UTF-8 boundary */), None)
            ))
        } else {
            msmap
        };
        xal_xif_index_sigs(tail(sigs), idx, map_put(smap, nm, vec![idx, al_at(sg, 1), al_at(sg, 2)]), nms)
    }
}

/// Build the cross-module trigger, signature, and module-prefix maps across all loaded XIF1 interfaces.
pub fn xal_xif_index_loop(i: i64, n: i64, imap: XalIdxvecmap, tmap: HashMap<String, XalIntlist>, smap: XalVecmap, msmap: HashMap<String, XalStrlist>) -> Vec<Val> {
    if (i >= n) {
        vec![tmap, smap, msmap]
    } else {
        let rec = imap.get(i);
        let tm2 = xal_xif_index_trigs(al_at(rec, 0), i, tmap);
        let sm = xal_xif_index_sigs(al_at(rec, 2), i, smap, msmap);
        xal_xif_index_loop(al_wrap((i + 1)), n, imap, tm2, al_at(sm, 0), al_at(sm, 1))
    }
}

/// Interface context vec: 0:imap 1:trig-map 2:sig-map 3:module-prefix sig-name map 4:stdlib-override set 5:pins 6:t21-info
pub fn xal_xif_context(imap: XalIdxvecmap, n: i64, ovr: XalStrset) -> Vec<Val> {
    let ix = xal_xif_index_loop(0, n, imap, HashMap::new(), HashMap::new(), HashMap::new());
    vec![imap, al_at(ix, 0), al_at(ix, 1), al_at(ix, 2), ovr, None, xal_t21a_build_info(imap)]
}

/// Lowercased user top-level definition names that shadow a stdlib export (`std` = gmap0 keys), so callers in
/// other units stop treating them as the read-only builtin borrows (`xif-ustd` items, U4).
pub fn xal_stdlib_overrides(sums: XalVeclist, std: XalIntmap, acc: XalStrset) -> XalStrset {
    if sums.is_none() {
        acc
    } else {
        let tbin = al_at(head(sums), 4);
        xal_stdlib_overrides(tail(sums), std, xal_stdlib_overrides_bin(tbin, 0, tbin.len(), std, acc))
    }
}

/// Add every name of one packed `top-ord` table (u32-length name + u32 arity) that is also a stdlib export.
pub fn xal_stdlib_overrides_bin(tbin: String, pos: i64, n: i64, std: XalIntmap, acc: XalStrset) -> XalStrset {
    if (pos >= n) {
        acc
    } else {
        let (nm, p1) = xal_read_str_at(tbin, pos);
        let low = string_downcase(nm);
        xal_stdlib_overrides_bin(tbin, al_wrap((p1 + 4)), n, std, (if std.contains_key(low) { map_put(acc, low, true) } else { acc }))
    }
}

/// Arity map of generated/typed names so unqualified siblings resolve as externs
pub fn xal_xif_seed_gmap(names: XalStrlist, smap: XalVecmap, gmap: XalIntmap) -> XalIntmap {
    if names.is_none() {
        gmap
    } else {
        let nm = head(names);
        xal_xif_seed_gmap(tail(names), smap, (if gmap.contains_key(nm) { gmap } else { map_put(gmap, nm, al_at(smap.get(nm), 1)) }))
    }
}

/// Collect the set of signature names defined by the current unit so it never imports its own XIF stubs.
pub fn xal_xif_self_names(sigs: XalVeclist, acc: XalStrset) -> XalStrset {
    if sigs.is_none() {
        acc
    } else {
        xal_xif_self_names(tail(sigs), map_put(acc, al_at(head(sigs), 0), true))
    }
}

/// Record all sibling unit indices (excluding self) triggered by a referenced symbol.
pub fn xal_xif_add_idxs(idxs: XalIntlist, self_: i64, mods: XalIdxset) -> XalIdxset {
    if idxs.is_none() {
        mods
    } else {
        xal_xif_add_idxs(tail(idxs), self_, (if (head(idxs) == self_) { mods } else { map_put(mods, head(idxs), true) }))
    }
}

/// Record a referenced sibling XIF1 signature name when owned by a different unit, validating its producer's t21 marker.
pub fn xal_xif_add_sig(nm: String, self_: i64, ictx: Vec<Val>, sigs: XalStrset) -> XalStrset {
    let rec = (al_at(ictx, 2)).get(nm);
    if (al_truthy(&(rec)) && (!(al_at(rec, 0) == self_))) {
        xal_t21a_chk_producer(al_at(rec, 0), ictx);
        map_put(sigs, nm, true)
    } else {
        sigs
    }
}

/// Record all sibling XIF1 signature names exported by an imported module.
pub fn xal_xif_add_sig_names(names: XalStrlist, self_: i64, ictx: Vec<Val>, sigs: XalStrset) -> XalStrset {
    if names.is_none() {
        sigs
    } else {
        xal_xif_add_sig_names(tail(names), self_, ictx, xal_xif_add_sig(head(names), self_, ictx, sigs))
    }
}

/// Look up unit indices triggered by `tok` (also matching the base type name when `tok` carries a `!` or `&` prefix).
pub fn xal_xif_trig_idxs(tok: String, tmap: HashMap<String, XalIntlist>) -> XalIntlist {
    let hit = al_map_get_or(tmap, tok, None);
    if (hit.is_none() && (tok.len() > 1) && ((al_at(tok, 0) == 33) || (al_at(tok, 0) == 38))) {
        al_map_get_or(tmap, (&tok[1..tok.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */), None)
    } else {
        hit
    }
}

/// Scan a unit's external candidate tokens to find which sibling XIF1 metas and typed signatures it depends on.
pub fn xal_xif_scan_cands(cbin: String, pos: i64, n: i64, self_: i64, ictx: Vec<Val>, mods: XalIdxset, sigs: XalStrset) -> Vec<Val> {
    if (pos >= n) {
        vec![mods, sigs]
    } else {
        let (tok, np) = xal_read_str_at(cbin, pos);
        xal_xif_scan_cands(cbin, np, n, self_, ictx, xal_xif_add_idxs(xal_xif_trig_idxs(tok, al_at(ictx, 1)), self_, mods), xal_xif_add_sig(tok, self_, ictx, sigs))
    }
}

/// Scan locally-defined symbol tokens against the XIF1 trigger map only so sibling type/struct/data metas stay visible.
pub fn xal_xif_scan_meta_trigs(pbin: String, pos: i64, n: i64, self_: i64, tmap: HashMap<String, XalIntlist>, mods: XalIdxset) -> XalIdxset {
    if (pos >= n) {
        mods
    } else {
        let (tok, np) = xal_read_str_at(pbin, pos);
        xal_xif_scan_meta_trigs(pbin, np, n, self_, tmap, xal_xif_add_idxs(xal_xif_trig_idxs(tok, tmap), self_, mods))
    }
}

/// Scan a unit's imported module names to include their 'mod:<m>' metadata triggers and exported XIF1 signatures.
pub fn xal_xif_scan_imports(ibin: String, pos: i64, n: i64, self_: i64, ictx: Vec<Val>, mods: XalIdxset, sigs: XalStrset) -> Vec<Val> {
    if (pos >= n) {
        vec![mods, sigs]
    } else {
        let (m, np) = xal_read_str_at(ibin, pos);
        xal_xif_scan_imports(ibin, np, n, self_, ictx, xal_xif_add_idxs(al_map_get_or(al_at(ictx, 1), concat("mod:", m), None), self_, mods), xal_xif_add_sig_names(al_map_get_or(al_at(ictx, 3), m, None), self_, ictx, sigs))
    }
}

/// Format all referenced sibling units' metadata S-expressions into (xif-meta ...) entries, validating each producer.
pub fn xal_xif_meta_items(idxs: XalIntlist, ictx: Vec<Val>, acc: XalStrlist) -> XalStrlist {
    if idxs.is_none() {
        acc
    } else {
        xal_t21a_chk_producer(head(idxs), ictx);
        xal_xif_meta_items(tail(idxs), ictx, xal_xif_meta_items_one(al_at((al_at(ictx, 0)).get(head(idxs)), 1), acc))
    }
}

/// Wrap each public raw metadata S-expression from one sibling unit in an '(xif-meta ...)' form, skipping linker-only private __xa_data_base
/// reservations and the Wave-T14 __xa_tgen_retry marker.
pub fn xal_xif_meta_items_one(metas: XalStrlist, acc: XalStrlist) -> XalStrlist {
    if metas.is_none() {
        acc
    } else if (al_truthy(&(string_eq_at(head(metas), 0, "(__xa_data_base"))) ||
        al_truthy(&(string_eq_at(head(metas), 0, "(__xa_tgen_retry")))) {
        xal_xif_meta_items_one(tail(metas), acc)
    } else {
        xal_xif_meta_items_one(tail(metas), cons(concat("(xif-meta ", head(metas), ")\n"), acc))
    }
}

/// Format sorted referenced sibling signatures into '(xif-sig "<name>" <arity> <stub>)' entries with escaped string literals.
pub fn xal_xif_sig_items(names: XalStrlist, smap: XalVecmap, acc: XalStrlist) -> XalStrlist {
    if names.is_none() {
        acc
    } else {
        let r = smap.get(head(names));
        xal_xif_sig_items(tail(names), smap, cons(
            bytes_concat(vec!["(xif-sig ", format_sexp(head(names)), " ", (al_at(r, 1)).to_string(), " ", al_at(r, 2), ")\n"]),
            acc
        ))
    }
}

/// Pair each fixnum unit index with a dummy value so xal-sort-by-car-fx can sort indices.
pub fn xal_xif_pairs(xs: XalIntlist, acc: Vec<XalIntpair>) -> Vec<XalIntpair> {
    if xs.is_none() {
        acc
    } else {
        xal_xif_pairs(tail(xs), cons(cons(head(xs), 0), acc))
    }
}

/// Extract the sorted fixnum unit indices back out of dummy-paired tuples.
pub fn xal_xif_cars<A, B>(xs: Vec<(A, B)>, acc: Vec<A>) -> Vec<A> {
    if xs.is_none() {
        reverse(acc)
    } else {
        xal_xif_cars(tail(xs), cons(head(head(xs)), acc))
    }
}

/// Sort a list of unit indices ascending for deterministic XIF1 metadata ordering and cache keys.
pub fn xal_xif_sort_fx(xs: XalIntlist) -> XalIntlist {
    xal_xif_cars(xal_sort_by_car_fx(xal_xif_pairs(xs, None)), None)
}

/// Explicit-stack walk collecting the lowercased names of every non-nil symbol in a parsed S-expression.
pub fn xal_xif_syms_loop(stk: Val, acc: XalStrlist) -> XalStrlist {
    if stk.is_none() {
        acc
    } else {
        let x = head(stk);
        if pairp(x) {
            xal_xif_syms_loop(cons(head(x), cons(tail(x), tail(stk))), acc)
        } else if (symbolp(x) && (!x.is_none())) {
            xal_xif_syms_loop(tail(stk), cons(string_downcase(x.to_string()), acc))
        } else {
            xal_xif_syms_loop(tail(stk), acc)
        }
    }
}

/// The same walk, also taking string atoms as names. A Wave-T9C trait or impl record spells its trait, its
/// target type and its methods as strings, and they are exactly the triggers of every unit that declares or
/// implements that trait, so pulling one of those records must pull all of them: a unit that sees only some
/// of the program's impls would dispatch differently depending on manifest order.
pub fn xal_xif_syms_str_loop(stk: Val, acc: XalStrlist) -> XalStrlist {
    if stk.is_none() {
        acc
    } else {
        let x = head(stk);
        if pairp(x) {
            xal_xif_syms_str_loop(cons(head(x), cons(tail(x), tail(stk))), acc)
        } else if (symbolp(x) && (!x.is_none())) {
            xal_xif_syms_str_loop(tail(stk), cons(string_downcase(x.to_string()), acc))
        } else if (stringp(x) && (x.len() > 0)) {
            xal_xif_syms_str_loop(tail(stk), cons(string_downcase(x), acc))
        } else {
            xal_xif_syms_str_loop(tail(stk), acc)
        }
    }
}

/// Trigger tokens of one pulled metadata or stub text: symbols everywhere, and the string-spelled names of a
/// Wave-T9C trait or impl record as well.
pub fn xal_xif_meta_trig_syms(txt: String) -> XalStrlist {
    let r = try_parse_lisp(txt);
    if (!(al_eq(al_at(r, 0), sym("ok")))) {
        None
    } else if (al_truthy(&(string_eq_at(txt, 0, "(__xa_trait_meta"))) ||
        al_truthy(&(string_eq_at(txt, 0, "(__xa_impl_meta")))) {
        xal_xif_syms_str_loop(vec![al_at(r, 1)], None)
    } else {
        xal_xif_syms_loop(vec![al_at(r, 1)], None)
    }
}

/// Seed the transitive meta closure with the stub text of every pulled sibling signature and the metas of
/// every sibling unit a direct trigger already pulled.
pub fn xal_xif_closure_seed(snames: XalStrlist, smap: XalVecmap, idxs: XalIntlist, imap: XalIdxvecmap, acc: XalStrlist) -> XalStrlist {
    if (!snames.is_none()) {
        xal_xif_closure_seed(tail(snames), smap, idxs, imap, cons(al_at(smap.get(head(snames)), 2), acc))
    } else if (!idxs.is_none()) {
        xal_xif_closure_seed(None, smap, tail(idxs), imap, append(al_at(imap.get(head(idxs)), 1), acc))
    } else {
        acc
    }
}

/// Pull each not-yet-pulled sibling unit (never self) providing a trigger, queueing its metas; returns (mods . texts).
pub fn xal_xif_closure_idxs(idxs: XalIntlist, self_: i64, imap: XalIdxvecmap, mods: XalIdxset, texts: XalStrlist) -> Val {
    if idxs.is_none() {
        cons(mods, texts)
    } else if ((head(idxs) == self_) || mods.contains_key(head(idxs))) {
        xal_xif_closure_idxs(tail(idxs), self_, imap, mods, texts)
    } else {
        xal_xif_closure_idxs(tail(idxs), self_, imap, map_put(mods, head(idxs), true), append(al_at(imap.get(head(idxs)), 1), texts))
    }
}

/// Resolve every symbol token against the trigger map, pulling the units that define them; returns (mods . texts).
pub fn xal_xif_closure_add(toks: XalStrlist, self_: i64, ictx: Vec<Val>, mods: XalIdxset, texts: XalStrlist) -> Val {
    if toks.is_none() {
        cons(mods, texts)
    } else {
        let r = xal_xif_closure_idxs(xal_xif_trig_idxs(head(toks), al_at(ictx, 1)), self_, al_at(ictx, 0), mods, texts);
        xal_xif_closure_add(tail(toks), self_, ictx, head(r), tail(r))
    }
}

/// Worklist closure: a type alias, struct, or data name mentioned by a pulled stub or meta pulls its defining
/// unit's metas too, so a `!T` alias defined in a third unit still expands in the caller's stubs (U7).
pub fn xal_xif_meta_closure(texts: XalStrlist, self_: i64, ictx: Vec<Val>, mods: XalIdxset) -> XalIdxset {
    if texts.is_none() {
        mods
    } else {
        let r = xal_xif_closure_add(xal_xif_meta_trig_syms(head(texts)), self_, ictx, mods, tail(texts));
        xal_xif_meta_closure(tail(r), self_, ictx, head(r))
    }
}

/// Collect the caller's external references that some user unit defines over a stdlib export (U4).
pub fn xal_xif_ustd_scan(cbin: String, pos: i64, n: i64, ovr: XalStrset, acc: XalStrset) -> XalStrset {
    if (pos >= n) {
        acc
    } else {
        let (tok, np) = xal_read_str_at(cbin, pos);
        xal_xif_ustd_scan(cbin, np, n, ovr, (if ovr.contains_key(string_downcase(tok)) { map_put(acc, tok, true) } else { acc }))
    }
}

/// Format `(xif-ustd "<name>")` items: the named stdlib function is a sibling unit's user definition.
pub fn xal_xif_ustd_items(names: XalStrlist, acc: XalStrlist) -> XalStrlist {
    if names.is_none() {
        acc
    } else {
        xal_xif_ustd_items(tail(names), cons(bytes_concat(vec!["(xif-ustd ", format_sexp(head(names)), ")\n"]), acc))
    }
}

/// Metadata texts of a set of pulled sibling units, in index order.
pub fn xal_xif_mods_metas(idxs: XalIntlist, imap: XalIdxvecmap, acc: XalStrlist) -> XalStrlist {
    if idxs.is_none() {
        acc
    } else {
        xal_xif_mods_metas(tail(idxs), imap, append(al_at(imap.get(head(idxs)), 1), acc))
    }
}

/// Add the mangled impl-helper names of one `__xa_impl_meta` text that some sibling unit actually defines.
pub fn xal_xif_impl_names_of(m: String, smap: XalVecmap, acc: XalStrset) -> XalStrset {
    let r = try_parse_lisp(m);
    if (!(al_eq(al_at(r, 0), sym("ok")))) {
        acc
    } else {
        let fs = al_at(r, 1);
        let f = (if pairp(fs) { head(fs) } else { None });
        if (pairp(f) && (xal_list_len(f) >= 4)) {
            xal_xif_impl_names_loop(nth(3, f), smap, acc)
        } else {
            acc
        }
    }
}

/// Collect each `("<method>" "<mangled>")` pair's mangled name that the manifest's signature map knows.
pub fn xal_xif_impl_names_loop(ps: Val, smap: XalVecmap, acc: XalStrset) -> XalStrset {
    if (!pairp(ps)) {
        acc
    } else {
        let p = head(ps);
        let nm = (if (pairp(p) && pairp(tail(p)) && stringp(nth(1, p))) { nth(1, p) } else { None });
        xal_xif_impl_names_loop(tail(ps), smap, (if (al_truthy(&(nm)) && smap.contains_key(nm)) { map_put(acc, nm, true) } else { acc }))
    }
}

/// Fold every `__xa_impl_meta` of the pulled sibling units into the set of mangled impl-helper names.
pub fn xal_xif_impl_names(metas: XalStrlist, smap: XalVecmap, acc: XalStrset) -> XalStrset {
    if metas.is_none() {
        acc
    } else {
        xal_xif_impl_names(tail(metas), smap, if al_truthy(&(string_eq_at(head(metas), 0, "(__xa_impl_meta"))) {
            xal_xif_impl_names_of(head(metas), smap, acc)
        } else {
            acc
        })
    }
}

/// Encode a sorted name list the way a unit's candidate-reference binary does (u32 length, then bytes).
pub fn xal_xif_names_bin(names: XalStrlist, acc: XalStrlist) -> String {
    if names.is_none() {
        bytes_concat(reverse(acc))
    } else {
        xal_xif_names_bin(tail(names), cons(concat(bytes_u32(head(names).len()), head(names)), acc))
    }
}

/// Sibling units whose metas module `self` pulls (direct triggers from external and locally-pruned tokens, imports, and
/// the transitive meta closure), the sorted sibling signature names it references, the mangled Wave-T9C impl-helper
/// names those units publish plus every name a pulled Wave-T14 template mentions or a pulled refinement mark calls
/// (Wave-T18D), and the externs its link lists declare: `(vec mods snames extra-ref-bin link-map)`. A unit that calls a trait method never spells an impl
/// helper, because Pass B rewrites the call to one only after the linker has fixed the unit's externs and stubs, so
/// those names are added here or the direct dispatch would reach an undeclared symbol.
pub fn xal_xif_mods_for(self_: i64, cbin: String, pbin: String, ibin: String, ictx: Vec<Val>) -> Vec<Val> {
    let r1 = xal_xif_scan_cands(cbin, 0, cbin.len(), self_, ictx, HashMap::new(), HashMap::new());
    let m1 = if (pbin.len() == 0) {
        al_at(r1, 0)
    } else {
        xal_xif_scan_meta_trigs(pbin, 0, pbin.len(), self_, al_at(ictx, 1), al_at(r1, 0))
    };
    let r2 = if (ibin.len() == 0) {
        vec![m1, al_at(r1, 1)]
    } else {
        xal_xif_scan_imports(ibin, 0, ibin.len(), self_, ictx, m1, al_at(r1, 1))
    };
    let snames = xal_sort_str_list(map_keys(al_at(r2, 1)));
    let seed = xal_xif_closure_seed(snames, al_at(ictx, 2), map_keys(al_at(r2, 0)), al_at(ictx, 0), None);
    let tg = xal_tgen_extend(
        self_,
        ictx,
        xal_xif_meta_closure(seed, self_, ictx, al_at(r2, 0)),
        al_at(r2, 1),
        HashMap::new(),
        0,
        xal_tgen_bin_names(pbin, 0, pbin.len(), HashMap::new())
    );
    let mods = al_at(tg, 0);
    let mk = xal_xif_mark_sig_names(xal_xif_mods_metas(xal_xif_sort_fx(map_keys(mods)), al_at(ictx, 0), None), al_at(ictx, 2), HashMap::new());
    let snames2 = xal_sort_str_list(map_keys(xal_xif_union_keys(map_keys(mk), al_at(tg, 1))));
    let impls = xal_sort_str_list(map_keys(xal_xif_impl_names(xal_xif_mods_metas(xal_xif_sort_fx(map_keys(mods)), al_at(ictx, 0), None), al_at(ictx, 2), HashMap::new())));
    let xnames = xal_sort_str_list(map_keys(xal_xif_union_keys(impls, xal_xif_union_keys(map_keys(mk), al_at(tg, 2)))));
    vec![
        mods,
        (if impls.is_none() { snames2 } else { xal_sort_str_list(append(impls, snames2)) }),
        (if xnames.is_none() { "" } else { xal_xif_names_bin(xnames, None) }),
        xal_tgen_link_map(al_at(tg, 3), HashMap::new())
    ]
}

/// Adds to `acc` every sibling signature name (a key of `smap`) that the slot-5 refinement predicate of a pulled
/// `__xa_type_meta` calls, so a unit importing a refined alias whose predicate calls a helper of the declaring
/// unit also receives that helper's stub.
pub fn xal_xif_mark_sig_names(metas: XalStrlist, smap: XalVecmap, acc: XalStrset) -> XalStrset {
    if metas.is_none() {
        acc
    } else {
        xal_xif_mark_sig_names(tail(metas), smap, if al_truthy(&(string_eq_at(head(metas), 0, "(__xa_type_meta"))) {
            {
                let r = try_parse_lisp(head(metas));
                if (al_eq(al_at(r, 0), sym("ok")) &&
                    pairp(al_at(r, 1)) &&
                    pairp(head(al_at(r, 1))) &&
                    (xal_list_len(head(al_at(r, 1))) == 6) &&
                    pairp(nth(5, head(al_at(r, 1))))) {
                    xal_xif_mark_syms(vec![nth(5, head(al_at(r, 1)))], smap, acc, 0)
                } else {
                    acc
                }
            }
        } else {
            acc
        })
    }
}

/// Worklist worker of `xal-xif-mark-sig-names` over one mark's nodes (bounded by the mark node budget).
// local
fn xal_xif_mark_syms(stk: Vec<Val>, smap: XalVecmap, acc: XalStrset, n: i64) -> XalStrset {
    if (stk.is_none() || (n > 4096)) {
        acc
    } else if pairp(head(stk)) {
        xal_xif_mark_syms(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), smap, acc, al_wrap((n + 1)))
    } else if (symbolp(head(stk)) && (!head(stk).is_none()) && smap.contains_key(head(stk).to_string())) {
        xal_xif_mark_syms(tail(stk), smap, map_put(acc, head(stk).to_string(), true), al_wrap((n + 1)))
    } else {
        xal_xif_mark_syms(tail(stk), smap, acc, al_wrap((n + 1)))
    }
}

/// A name set holding a list's names and a set's keys.
pub fn xal_xif_union_keys(xs: XalStrlist, set_2: XalStrset) -> XalStrset {
    if xs.is_none() {
        set_2
    } else {
        xal_xif_union_keys(tail(xs), map_put(set_2, head(xs), true))
    }
}

/// Only the `(xif-meta ...)` items module `self`'s compile receives grouped by producer (or "" when none), the input of interface phase 2.
pub fn xal_xif_meta_text_for(self_: i64, cbin: String, pbin: String, ibin: String, ictx: Vec<Val>) -> String {
    xal_t21a_meta_text_for(al_at(xal_xif_mods_for(self_, cbin, pbin, ibin, ictx), 0), ictx)
}

/// Phase-2 sibling items for module `self`. While some unit's isolated interface still names a sibling newtype without
/// the t21 marker only its own phase-2 re-derivation adds (`xal-t21a-any-pending-p`), those producers' groups are
/// marked as this build's own (`xal-t21a-relax-pending`), so mutually dependent units refine in the same round; the
/// strict producer check still runs on the final interfaces every object compile reads (fail closed).
pub fn xal_xif_meta_text_refine(self_: i64, cbin: String, pbin: String, ibin: String, ictx: Vec<Val>) -> String {
    xal_xif_meta_text_for(self_, cbin, pbin, ibin, (if al_truthy(&(xal_t21a_any_pending_p(ictx))) { xal_t21a_relax_pending(ictx) } else { ictx }))
}

/// Interface item text for module `self` (or "" when it references no sibling interface names)
pub fn xal_xif_text_for(self_: i64, cbin: String, pbin: String, ibin: String, ictx: Vec<Val>) -> String {
    xal_xif_text_of(xal_xif_mods_for(self_, cbin, pbin, ibin, ictx), cbin, ictx)
}

/// Interface item text grouped by producer with `(xif-unit ...)` boundaries, from an already computed `xal-xif-mods-for` result.
pub fn xal_xif_text_of(ms: Vec<Val>, cbin: String, ictx: Vec<Val>) -> String {
    let mods = al_at(ms, 0);
    let snames = al_at(ms, 1);
    let ustd = xal_xif_ustd_scan(cbin, 0, cbin.len(), al_at(ictx, 4), HashMap::new());
    if ((xal_list_len(map_keys(mods)) == 0) && snames.is_none() && (xal_list_len(map_keys(ustd)) == 0)) {
        ""
    } else {
        xal_t21a_text_of(mods, snames, ustd, ictx)
    }
}

/// Drop extern entries shadowed by a unit's own XIF1-declared generated or typed definitions.
pub fn xal_xif_drop_self<V>(exts: Vec<(String, V)>, self_names: XalStrset, acc: Vec<(String, V)>) -> Vec<(String, V)> {
    if exts.is_none() {
        reverse(acc)
    } else {
        xal_xif_drop_self(tail(exts), self_names, (if self_names.contains_key(head(head(exts))) { acc } else { cons(head(exts), acc) }))
    }
}

/// Combine per-unit structural declaration hashes into one manifest-wide hash for cache coherence.
pub fn xal_collect_global_decls_h16(sums: XalVeclist, has_any: bool, acc: XalStrlist) -> String {
    if sums.is_none() {
        if al_truthy(&(has_any)) {
            xal_hash16_multi(reverse(acc))
        } else {
            ""
        }
    } else {
        let dbin = al_at(head(sums), 7);
        xal_collect_global_decls_h16(tail(sums), (if al_truthy(&(has_any)) { has_any } else { (dbin.len() > 0) }), cons(dbin, acc))
    }
}

