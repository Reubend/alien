// [Alien pure view (rust) | 191 fns, 0 structs | 7 effectful]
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
fn al_mod(a: i64, b: i64) -> i64 { let m = a % b; if m != 0 && ((m < 0) != (b < 0)) { m + b } else { m } } // floored
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// One-byte string.
pub fn xa_dw_u8(v: Val) -> Val {
    bytes_byte((v & 255))
}

/// Little-endian 16-bit string.
pub fn xa_dw_u16(v: Val) -> Val {
    (&(bytes_u32((v & 65535)))[0..2] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
}

/// Little-endian 32-bit string.
pub fn xa_dw_u32(v: Val) -> Val {
    bytes_u32((v & 4294967295))
}

/// Little-endian 64-bit string of a non-negative fixnum.
pub fn xa_dw_u64(v: Val) -> Val {
    bytes_u64(v)
}

/// NUL-terminated copy of a string.
pub fn xa_dw_cstr(s: Val) -> Val {
    concat(s, bytes_byte(0))
}

/// ULEB128 encoding of a non-negative integer.
pub fn xa_dw_uleb(v: Val) -> Val {
    xa_dwc_bytes(xa_dwc_uleb(v, None))
}

/// Push the SLEB128 encoding of an integer onto a reversed byte list.
pub fn xa_dw_sleb_rev(v: Val, acc: Val) -> Val {
    let lo = (v & 127);
    let hi = (v >> 7);
    let done = (((hi == 0) && ((lo & 64) == 0)) || ((hi == -1) && (!((lo & 64) == 0))));
    if al_truthy(&(done)) {
        cons(lo, acc)
    } else {
        xa_dw_sleb_rev(hi, cons((lo | 128), acc))
    }
}

/// SLEB128 encoding of an integer.
pub fn xa_dw_sleb(v: Val) -> Val {
    xa_dwc_bytes(xa_dw_sleb_rev(v, None))
}

/// Concatenate a list of strings (the empty string for an empty list).
pub fn xa_dw_join(xs: Val) -> Val {
    if xs.is_none() {
        ""
    } else {
        bytes_concat(xs)
    }
}

/// Zero bytes that pad `n` up to a multiple of `a`.
pub fn xa_dw_pad(n: Val, a: Val) -> Val {
    let r = al_mod(n, a);
    if (r == 0) {
        ""
    } else {
        xa_dw_zeros(al_wrap((a - r)))
    }
}

/// String of `n` zero bytes.
pub fn xa_dw_zeros(n: Val) -> Val {
    if (n <= 0) {
        ""
    } else {
        xa_dw_zeros_loop(n, bytes_u64(0))
    }
}

/// Grow a zero string geometrically until it covers `n` bytes.
pub fn xa_dw_zeros_loop(n: Val, z: Val) -> Val {
    if (z.len() >= n) {
        (&z[0..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    } else {
        xa_dw_zeros_loop(n, concat(z, z))
    }
}

/// True when `s` starts with `p`.
pub fn xa_dw_prefix_p(s: Val, p: Val) -> Val {
    (if (s.len() >= p.len()) { string_eq_at(s, 0, p) } else { None })
}

/// Parse the decimal digits of `s` from `i` to the end (nil when any byte is not a digit or there are none).
pub fn xa_dw_digits(s: Val, i: Val) -> Val {
    let n = s.len();
    if (i >= n) {
        None
    } else {
        xa_dw_digits_loop(s, i, n, 0)
    }
}

/// Accumulate decimal digits of `s[i..n)` into `acc`.
pub fn xa_dw_digits_loop(s: Val, i: Val, n: Val, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        let d = al_wrap((al_at(s, i) - 48));
        if ((d >= 0) && (d <= 9)) {
            xa_dw_digits_loop(s, al_wrap((i + 1)), n, al_wrap((al_wrap((acc * 10)) + d)))
        } else {
            None
        }
    }
}

/// Skip whitespace and `;` comments from `i`.
pub fn xa_dw_skip_ws(s: Val, i: Val, n: Val) -> Val {
    let j = xa_std_skip_ws(s, i, n);
    if ((j < n) && (al_at(s, j) == 59)) {
        xa_dw_skip_ws(s, xa_std_skip_comment(s, al_wrap((j + 1)), n), n)
    } else {
        j
    }
}

/// Index just past the terminator `term` of a string or bar symbol whose body starts at `i` (escapes skip a byte).
pub fn xa_dw_skip_delim(s: Val, i: Val, n: Val, term: Val) -> Val {
    if (i >= n) {
        n
    } else if (al_at(s, i) == 92) {
        xa_dw_skip_delim(s, al_wrap((i + 2)), n, term)
    } else if (al_at(s, i) == term) {
        al_wrap((i + 1))
    } else {
        xa_dw_skip_delim(s, al_wrap((i + 1)), n, term)
    }
}

/// Index just past the complete datum that starts at or after `i` (`depth` open lists so far); n at end of text.
pub fn xa_dw_skip_datum(s: Val, i: Val, n: Val, depth: Val) -> Val {
    let j = xa_dw_skip_ws(s, i, n);
    if (j >= n) {
        n
    } else {
        let c = al_at(s, j);
        if (c == 40) {
            xa_dw_skip_datum(s, al_wrap((j + 1)), n, al_wrap((depth + 1)))
        } else if ((c == 35) && (al_wrap((j + 1)) < n) && (al_at(s, al_wrap((j + 1))) == 40)) {
            xa_dw_skip_datum(s, al_wrap((j + 2)), n, al_wrap((depth + 1)))
        } else if (c == 41) {
            if (depth <= 1) {
                al_wrap((j + 1))
            } else {
                xa_dw_skip_datum(s, al_wrap((j + 1)), n, al_wrap((depth - 1)))
            }
        } else if ((c == 39) || (c == 96)) {
            xa_dw_skip_datum(s, al_wrap((j + 1)), n, depth)
        } else if (c == 44) {
            xa_dw_skip_datum(s, if ((al_wrap((j + 1)) < n) && (al_at(s, al_wrap((j + 1))) == 64)) {
                al_wrap((j + 2))
            } else {
                al_wrap((j + 1))
            }, n, depth)
        } else if ((c == 34) || (c == 124)) {
            let e = xa_dw_skip_delim(s, al_wrap((j + 1)), n, c);
            if (depth == 0) {
                e
            } else {
                xa_dw_skip_datum(s, e, n, depth)
            }
        } else {
            let e = xa_std_scan_atom(s, al_wrap((j + 1)), n);
            if (depth == 0) {
                e
            } else {
                xa_dw_skip_datum(s, e, n, depth)
            }
        }
    }
}

/// Decode the escapes of a bar-symbol body as the reader does (`xa-std-unesc`: `\n`, `\t`, `\r`, else the byte itself).
pub fn xa_dw_unbar(s: Val, i: Val, n: Val, acc: Val) -> Val {
    if (i >= n) {
        xa_dw_join(reverse(acc))
    } else if ((al_at(s, i) == 92) && (al_wrap((i + 1)) < n)) {
        xa_dw_unbar(s, al_wrap((i + 2)), n, cons(
            xa_std_unesc((&s[al_wrap((i + 1))..al_wrap((i + 2))] /* approximate: byte-string sub, panics off a UTF-8 boundary */)),
            acc
        ))
    } else {
        xa_dw_unbar(s, al_wrap((i + 1)), n, cons((&s[i..al_wrap((i + 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc))
    }
}

/// The symbol token at or after `i` as `(downcased-text . end)`, or nil when the next datum is not a symbol.
pub fn xa_dw_read_sym(s: Val, i: Val, n: Val) -> Val {
    let j = xa_dw_skip_ws(s, i, n);
    if (j >= n) {
        None
    } else if (al_at(s, j) == 124) {
        let e = xa_dw_skip_delim(s, al_wrap((j + 1)), n, 124);
        cons(string_downcase(xa_dw_unbar(s, al_wrap((j + 1)), al_wrap((e - 1)), None)), e)
    } else if al_truthy(&(xa_std_is_delim(al_at(s, j)))) {
        None
    } else {
        let e = xa_std_scan_atom(s, al_wrap((j + 1)), n);
        cons(string_downcase((&s[j..e] /* approximate: byte-string sub, panics off a UTF-8 boundary */)), e)
    }
}

/// The name of a definition whose header follows `i`: a plain symbol, or the first symbol of a generic header list.
pub fn xa_dw_read_def_name(s: Val, i: Val, n: Val) -> Val {
    let j = xa_dw_skip_ws(s, i, n);
    if ((j < n) && (al_at(s, j) == 40)) {
        let r = xa_dw_read_sym(s, al_wrap((j + 1)), n);
        if r.is_none() {
            None
        } else {
            head(r)
        }
    } else {
        let r = xa_dw_read_sym(s, j, n);
        if r.is_none() {
            None
        } else {
            head(r)
        }
    }
}

/// True for a head that defines one compiled function named by the form's second element.
pub fn xa_dw_def_head_p(hd: Val) -> Val {
    ((hd == "def") || ((hd == "def-") || ((hd == "defun") || (hd == "defun-local"))))
}

/// True for a head that declares rather than runs code (it does not start the top-level init code).
pub fn xa_dw_decl_head_p(hd: Val) -> Val {
    al_or(
        xa_dw_def_head_p(hd),
        || (
            (hd == "defmacro") ||
            (
                (hd == "struct") ||
                (
                    (hd == "defstruct") ||
                    (
                        (hd == "data") ||
                        (
                            (hd == "type") ||
                            (
                                (hd == "module") ||
                                (
                                    (hd == "import") ||
                                    (
                                        (hd == "export") ||
                                        (
                                            (hd == "trait") ||
                                            (
                                                (hd == "impl") ||
                                                ((hd == "newtype") || ((hd == "declare") || ((hd == "extern") || (hd == "ffi-extern"))))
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

/// Generated function names of a struct with fields `fields`: constructor, predicate, accessors and updaters.
pub fn xa_dw_struct_names(nm: Val, fields: Val, acc: Val) -> Val {
    if fields.is_none() {
        cons(concat("make-", nm), cons(concat(nm, "-p"), acc))
    } else {
        let f = head(fields);
        xa_dw_struct_names(nm, tail(fields), cons(concat(nm, concat("-with-", f)), cons(concat(nm, concat("-", f)), acc)))
    }
}

/// Field names of the struct field specs from `i` up to the form's closing parenthesis.
pub fn xa_dw_struct_fields(s: Val, i: Val, n: Val, acc: Val) -> Val {
    let j = xa_dw_skip_ws(s, i, n);
    if ((j >= n) || (al_at(s, j) == 41)) {
        reverse(acc)
    } else if (al_at(s, j) == 40) {
        let r = xa_dw_read_sym(s, al_wrap((j + 1)), n);
        xa_dw_struct_fields(s, xa_dw_skip_datum(s, j, n, 0), n, (if r.is_none() { acc } else { cons(head(r), acc) }))
    } else {
        let r = xa_dw_read_sym(s, j, n);
        xa_dw_struct_fields(s, xa_dw_skip_datum(s, j, n, 0), n, (if r.is_none() { acc } else { cons(head(r), acc) }))
    }
}

/// Record `(name . off)` for every name in `names`, each qualified by `pfx`.
pub fn xa_dw_add_names(names: Val, pfx: Val, off: Val, acc: Val) -> Val {
    if names.is_none() {
        acc
    } else {
        xa_dw_add_names(tail(names), pfx, off, cons(cons(concat(pfx, head(names)), off), acc))
    }
}

/// Entries of one list form starting at `j` whose head symbol `hd` ends at `he`: a definition's name, a struct's
/// generated names, or nothing.
pub fn xa_dw_form_entries(s: Val, n: Val, j: Val, hd: Val, he: Val, pfx: Val, acc: Val) -> Val {
    if al_truthy(&(xa_dw_def_head_p(hd))) {
        let nm = xa_dw_read_def_name(s, he, n);
        if nm.is_none() {
            acc
        } else {
            cons(cons(concat(pfx, nm), j), acc)
        }
    } else if ((hd == "struct") || (hd == "defstruct")) {
        let k = xa_dw_skip_ws(s, he, n);
        let nm = xa_dw_read_def_name(s, he, n);
        let after = xa_dw_skip_datum(s, k, n, 0);
        if nm.is_none() {
            acc
        } else {
            xa_dw_add_names(xa_dw_struct_names(nm, xa_dw_struct_fields(s, after, n, None), None), pfx, j, acc)
        }
    } else if (hd == "data") {
        let k = xa_dw_skip_ws(s, he, n);
        let nm = xa_dw_read_def_name(s, he, n);
        if nm.is_none() {
            acc
        } else {
            xa_dw_add_names(cons(concat(nm, "-p"), xa_dw_data_names(s, xa_dw_skip_datum(s, k, n, 0), n, None)), pfx, j, acc)
        }
    } else if (hd == "impl") {
        xa_dw_impl_entries(s, n, he, acc)
    } else {
        acc
    }
}

/// Generated function names of the variants of a `data` form from `i` to its closing parenthesis: each variant's
/// constructor and `-p` predicate, and a `<variant>-<field>` accessor per field.
pub fn xa_dw_data_names(s: Val, i: Val, n: Val, acc: Val) -> Val {
    let j = xa_dw_skip_ws(s, i, n);
    if ((j >= n) || (al_at(s, j) == 41)) {
        acc
    } else if (al_at(s, j) == 40) {
        let r = xa_dw_read_sym(s, al_wrap((j + 1)), n);
        xa_dw_data_names(s, xa_dw_skip_datum(s, j, n, 0), n, if r.is_none() {
            acc
        } else {
            xa_dw_variant_names(head(r), xa_dw_struct_fields(s, tail(r), n, None), cons(head(r), cons(concat(head(r), "-p"), acc)))
        })
    } else {
        let r = xa_dw_read_sym(s, j, n);
        xa_dw_data_names(s, xa_dw_skip_datum(s, j, n, 0), n, (if r.is_none() { acc } else { cons(head(r), cons(concat(head(r), "-p"), acc)) }))
    }
}

/// Accessor names `<variant>-<field>` of a variant's fields.
pub fn xa_dw_variant_names(v: Val, fields: Val, acc: Val) -> Val {
    if fields.is_none() {
        acc
    } else {
        xa_dw_variant_names(v, tail(fields), cons(concat(v, concat("-", head(fields))), acc))
    }
}

/// Entries of an `(impl (Trait type) (def method ...) ...)` form whose header follows `he`: each method's
/// `__xat_impl_<trait>_<type>_<method>` helper (named by the compiler's own `xa-tr-impl-name`) at its `def`. A
/// structured target type, or any other shape, adds nothing (the unnamed-function fallback lines those helpers).
pub fn xa_dw_impl_entries(s: Val, n: Val, he: Val, acc: Val) -> Val {
    let k = xa_dw_skip_ws(s, he, n);
    if (!((k < n) && (al_at(s, k) == 40))) {
        acc
    } else {
        let tr = xa_dw_read_sym(s, al_wrap((k + 1)), n);
        let ty = (if tr.is_none() { None } else { xa_dw_read_sym(s, tail(tr), n) });
        if (tr.is_none() || ty.is_none()) {
            acc
        } else {
            xa_dw_impl_methods(s, xa_dw_skip_datum(s, k, n, 0), n, head(tr), head(ty), acc)
        }
    }
}

/// Method entries of an impl body from `i` to its closing parenthesis.
pub fn xa_dw_impl_methods(s: Val, i: Val, n: Val, tr: Val, ty: Val, acc: Val) -> Val {
    let j = xa_dw_skip_ws(s, i, n);
    if ((j >= n) || (al_at(s, j) == 41)) {
        acc
    } else if (al_at(s, j) == 40) {
        let h = xa_dw_read_sym(s, al_wrap((j + 1)), n);
        let nm = if (al_truthy(&(h)) && al_truthy(&(xa_dw_def_head_p(head(h))))) {
            xa_dw_read_def_name(s, tail(h), n)
        } else {
            None
        };
        xa_dw_impl_methods(s, xa_dw_skip_datum(s, j, n, 0), n, tr, ty, (if nm.is_none() { acc } else { cons(cons(xa_tr_impl_name(tr, ty, nm), j), acc) }))
    } else {
        xa_dw_impl_methods(s, xa_dw_skip_datum(s, j, n, 0), n, tr, ty, acc)
    }
}

/// Scan the body forms of `(module m ...)` from `i` to its closing parenthesis, qualifying names with `pfx`.
pub fn xa_dw_scan_module(s: Val, i: Val, n: Val, pfx: Val, acc: Val) -> Val {
    let j = xa_dw_skip_ws(s, i, n);
    if ((j >= n) || (al_at(s, j) == 41)) {
        acc
    } else if (al_at(s, j) == 40) {
        let h = xa_dw_read_sym(s, al_wrap((j + 1)), n);
        xa_dw_scan_module(s, xa_dw_skip_datum(s, j, n, 0), n, pfx, (if h.is_none() { acc } else { xa_dw_form_entries(s, n, j, head(h), tail(h), pfx, acc) }))
    } else {
        xa_dw_scan_module(s, xa_dw_skip_datum(s, j, n, 0), n, pfx, acc)
    }
}

/// Scan the top-level data from `i`: returns `#(entries first-init-offset forms)`, entries being reversed
/// `(name . offset)` pairs, first-init-offset the first top-level datum that is not a declaration (or -1), and
/// forms every top-level datum as reversed `(offset . declaration-p)` pairs.
pub fn xa_dw_scan_top(s: Val, i: Val, n: Val, acc: Val, init: Val, forms: Val) -> Val {
    let j = xa_dw_skip_ws(s, i, n);
    if (j >= n) {
        vec![acc, init, forms]
    } else {
        let e = xa_dw_skip_datum(s, j, n, 0);
        let h = (if (al_at(s, j) == 40) { xa_dw_read_sym(s, al_wrap((j + 1)), n) } else { None });
        let hd = (if h.is_none() { "" } else { head(h) });
        let decl = xa_dw_decl_head_p(hd);
        let init2 = (if ((init < 0) && (!al_truthy(&(decl)))) { j } else { init });
        let forms2 = cons(cons(j, decl), forms);
        if (hd == "module") {
            let m = xa_dw_read_sym(s, tail(h), n);
            xa_dw_scan_top(s, e, n, (if m.is_none() { acc } else { xa_dw_scan_module(s, tail(m), n, concat(head(m), "/"), acc) }), init2, forms2)
        } else if h.is_none() {
            xa_dw_scan_top(s, e, n, acc, init2, forms2)
        } else {
            xa_dw_scan_top(s, e, n, xa_dw_form_entries(s, n, j, hd, tail(h), "", acc), init2, forms2)
        }
    }
}

/// One-based line of each ascending byte offset in `offs` (a single forward pass over the newlines of `s`).
pub fn xa_dw_offs_lines(s: Val, offs: Val, pos: Val, line: Val, acc: Val) -> Val {
    if offs.is_none() {
        reverse(acc)
    } else {
        let nl = string_find(s, "\n", pos);
        if ((nl >= 0) && (nl < head(offs))) {
            xa_dw_offs_lines(s, offs, al_wrap((nl + 1)), al_wrap((line + 1)), acc)
        } else {
            xa_dw_offs_lines(s, tail(offs), pos, line, cons(line, acc))
        }
    }
}

/// Add each name of `names` with the matching line of `lines` to the name -> `(file . line)` map `m`. The last
/// definition of a name wins, as in the compiler, which keeps the later of two same-named definitions.
pub fn xa_dw_lines_map(names: Val, lines: Val, file: Val, m: Val) -> Val {
    if names.is_none() {
        m
    } else {
        xa_dw_lines_map(tail(names), tail(lines), file, map_put(m, head(names), cons(file, head(lines))))
    }
}

/// Scan source text `s` of file index `file` into the name -> `(file . line)` map `m`; returns
/// `#(m init-line forms)` where init-line is the line of the first top-level code form (or -1) and forms lists every
/// top-level form as ascending `(line . declaration-p)` pairs.
pub fn xa_dw_scan_source(s: Val, file: Val, m: Val) -> Val {
    let n = s.len();
    let start = if ((n >= 2) && al_truthy(&(string_eq_at(s, 0, "#!")))) {
        xa_std_tok_comment(s, 2, n)
    } else {
        0
    };
    let r = xa_dw_scan_top(s, start, n, None, -1, None);
    let ents = reverse(al_at(r, 0));
    let fofs = reverse(al_at(r, 2));
    let offs = append(xa_dw_ents_offs(ents, None), xa_dw_forms_offs(fofs, None));
    let sorted = xa_dwc_dedup(xa_dwc_isort(offs), -1, None);
    let lm = xa_dw_off_line_map(sorted, xa_dw_offs_lines(s, sorted, 0, 1, None), HashMap::new());
    vec![
        xa_dw_lines_map(xa_dw_ents_names(ents, None), xa_dw_ents_lines(ents, lm, None), file, m),
        (if (al_at(r, 1) < 0) { -1 } else { lm.get(al_at(r, 1)) }),
        xa_dw_forms_lines(fofs, lm, None)
    ]
}

/// Offsets of `(offset . declaration-p)` forms, in order.
pub fn xa_dw_forms_offs(fofs: Val, acc: Val) -> Val {
    if fofs.is_none() {
        reverse(acc)
    } else {
        xa_dw_forms_offs(tail(fofs), cons(head(head(fofs)), acc))
    }
}

/// `(line . declaration-p)` of each `(offset . declaration-p)` form, in order.
pub fn xa_dw_forms_lines(fofs: Val, lm: Val, acc: Val) -> Val {
    if fofs.is_none() {
        reverse(acc)
    } else {
        xa_dw_forms_lines(tail(fofs), lm, cons(cons(lm.get(head(head(fofs))), tail(head(fofs))), acc))
    }
}

/// Offsets of scanner entries, in order.
pub fn xa_dw_ents_offs(ents: Val, acc: Val) -> Val {
    if ents.is_none() {
        reverse(acc)
    } else {
        xa_dw_ents_offs(tail(ents), cons(tail(head(ents)), acc))
    }
}

/// Names of scanner entries, in order.
pub fn xa_dw_ents_names(ents: Val, acc: Val) -> Val {
    if ents.is_none() {
        reverse(acc)
    } else {
        xa_dw_ents_names(tail(ents), cons(head(head(ents)), acc))
    }
}

/// Lines of scanner entries, in order, through an offset -> line map.
pub fn xa_dw_ents_lines(ents: Val, lm: Val, acc: Val) -> Val {
    if ents.is_none() {
        reverse(acc)
    } else {
        xa_dw_ents_lines(tail(ents), lm, cons(lm.get(tail(head(ents))), acc))
    }
}

/// Map each offset to its line.
pub fn xa_dw_off_line_map(offs: Val, lines: Val, m: Val) -> Val {
    if offs.is_none() {
        m
    } else {
        xa_dw_off_line_map(tail(offs), tail(lines), map_put(m, head(offs), head(lines)))
    }
}

/// True for a code label that starts a function (not a local block, jump-table landing or `-g` statement label).
pub fn xa_dw_fn_label_p(lbl: Val) -> Val {
    (
        stringp(lbl) &&
        (
            (lbl.len() > 0) &&
            (
                (!(al_at(lbl, 0) == 46)) &&
                (
                    (!(al_truthy(&(xa_dw_prefix_p(lbl, "xjta_"))))) &&
                    (
                        (!(al_truthy(&(xa_dw_prefix_p(lbl, "xjtb_"))))) &&
                        (
                            (!(al_truthy(&(xa_dw_prefix_p(lbl, "xjtd_"))))) &&
                            (!(al_truthy(&(xa_dw_prefix_p(lbl, "xdbg_")))))
                        )
                    )
                )
            )
        )
    )
}

/// Address of a label-table value: a number (x86-64) or `(address . code-p)` (AArch64).
pub fn xa_dw_lbl_addr(v: Val) -> Val {
    if pairp(v) {
        head(v)
    } else {
        v
    }
}

/// Group the function labels of `lbls` whose address lies in `[lo, hi)` into an address -> labels map.
pub fn xa_dw_code_labels(lbls: Val, tbl: Val, lo: Val, hi: Val, m: Val) -> Val {
    if lbls.is_none() {
        m
    } else {
        let l = head(lbls);
        let a = (if stringp(l) { xa_dw_lbl_addr(tbl.get(l)) } else { None });
        if (numberp(a) && (a >= lo) && (a < hi) && al_truthy(&(xa_dw_fn_label_p(l)))) {
            xa_dw_code_labels(tail(lbls), tbl, lo, hi, map_put(m, a, cons(l, m.get(a))))
        } else {
            xa_dw_code_labels(tail(lbls), tbl, lo, hi, m)
        }
    }
}

/// fid -> name map inverting the module function table `funs` (name -> (fid arity ...)).
pub fn xa_dw_fid_names(names: Val, funs: Val, m: Val) -> Val {
    if names.is_none() {
        m
    } else {
        let rec = xa_sb_get_val(head(names), funs);
        xa_dw_fid_names(tail(names), funs, (if (pairp(rec) && numberp(head(rec))) { map_put(m, head(rec), head(names)) } else { m }))
    }
}

/// `(chunk-prefix . rest)` of a lifted-lambda label: the parallel lowering workers of programs with 64 or more
/// definitions prefix their lambda labels with `_c<k>_` (each numbering its lambdas from 0), else the prefix is "".
pub fn xa_dw_chunk_split(l: Val) -> Val {
    if (al_truthy(&(xa_dw_prefix_p(l, "_c"))) && (l.len() > 3)) {
        let us = string_find(l, "_", 2);
        if ((us > 2) &&
            (!((xa_dw_digits((&l[0..us] /* approximate: byte-string sub, panics off a UTF-8 boundary */), 2)).is_none()))) {
            cons(
                (&l[0..al_wrap((us + 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
                (&l[al_wrap((us + 1))..l.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
            )
        } else {
            cons("", l)
        }
    } else {
        cons("", l)
    }
}

/// Lambda key (chunk prefix and index) -> owner fid map (-1 for a top-level lambda) from the `xclo_lam_f<fid>_<idx>` /
/// `xclo_lam_t_<idx>` closure labels of the label table, chunk-prefixed or not.
pub fn xa_dw_lam_owners(lbls: Val, m: Val) -> Val {
    if lbls.is_none() {
        m
    } else {
        let l = head(lbls);
        let cs = (if stringp(l) { xa_dw_chunk_split(l) } else { cons("", "") });
        let r = tail(cs);
        if al_truthy(&(xa_dw_prefix_p(r, "xclo_lam_t_"))) {
            let idx = xa_dw_digits(r, 11);
            xa_dw_lam_owners(tail(lbls), (if idx.is_none() { m } else { map_put(m, xa_dw_lam_key(head(cs), idx), -1) }))
        } else if al_truthy(&(xa_dw_prefix_p(r, "xclo_lam_f"))) {
            let us = string_find(r, "_", 10);
            let fid = if (us < 0) {
                None
            } else {
                xa_dw_digits((&r[0..us] /* approximate: byte-string sub, panics off a UTF-8 boundary */), 10)
            };
            let idx = (if (us < 0) { None } else { xa_dw_digits(r, al_wrap((us + 1))) });
            xa_dw_lam_owners(tail(lbls), if (fid.is_none() || idx.is_none()) {
                m
            } else {
                map_put(m, xa_dw_lam_key(head(cs), idx), fid)
            })
        } else {
            xa_dw_lam_owners(tail(lbls), m)
        }
    }
}

/// Key of lambda `idx` of the lowering chunk with label prefix `pfx`.
pub fn xa_dw_lam_key(pfx: Val, idx: Val) -> Val {
    concat(pfx, number_to_string(idx))
}

/// Source name of a user-code label (`xfn_<fid>`, `[_c<k>_]xfn_lam_<idx>`, the top-level init, `xfn:<name>`), or nil
/// for any other label. Lifted lambdas are named `<owner>.lambda<idx>`, like a compiler-generated part of their owner.
pub fn xa_dw_user_name(lbl: Val, fidn: Val, lamo: Val) -> Val {
    if (lbl == "xfn___air_top_init") {
        "__air_top_init"
    } else if al_truthy(&(xa_dw_prefix_p(tail(xa_dw_chunk_split(lbl)), "xfn_lam_"))) {
        let cs = xa_dw_chunk_split(lbl);
        let idx = xa_dw_digits(tail(cs), 8);
        let ofid = (if idx.is_none() { None } else { lamo.get(xa_dw_lam_key(head(cs), idx)) });
        let owner = (if ofid.is_none() { None } else { (if (ofid < 0) { "toplevel" } else { fidn.get(ofid) }) });
        if idx.is_none() {
            None
        } else {
            concat((if owner.is_none() { "lambda" } else { owner }), concat(".lambda", number_to_string(idx)))
        }
    } else if al_truthy(&(xa_dw_prefix_p(lbl, "xfn_"))) {
        let fid = xa_dw_digits(lbl, 4);
        if fid.is_none() {
            None
        } else {
            fidn.get(fid)
        }
    } else if al_truthy(&(xa_dw_prefix_p(lbl, "xfn:"))) {
        (&lbl[4..lbl.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    } else {
        None
    }
}

/// `name` without the `.lambda<digits>` suffix `xa-dw-user-name` gives a lifted lambda: only the last `.lambda` (index
/// `best` once the scan from `i` ends, -1 when none) is cut, and only when digits alone follow it.
pub fn xa_dw_strip_lam(name: Val, i: Val, best: Val) -> Val {
    let d = string_find(name, ".lambda", i);
    if (d < 0) {
        if ((best > 0) && al_truthy(&(xa_dw_digits(name, al_wrap((best + 7)))))) {
            (&name[0..best] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        } else {
            name
        }
    } else {
        xa_dw_strip_lam(name, al_wrap((d + 1)), d)
    }
}

/// Strip IPA fixnum/PTW twin suffixes (`__fx`, `__fx_<digits>`, `__pwf`) from `name`, leaving other names unchanged.
pub fn xa_dw_strip_twin(name: Val) -> Val {
    let n = name.len();
    let fx = string_find(name, "__fx", 0);
    if ((fx > 0) &&
        ((al_wrap((fx + 4)) == n) ||
            ((al_wrap((fx + 5)) < n) &&
                (al_at(name, al_wrap((fx + 4))) == 95) &&
                al_truthy(&(xa_dw_digits(name, al_wrap((fx + 5)))))))) {
        (&name[0..fx] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    } else if ((n > 5) && al_truthy(&(string_eq_at(name, al_wrap((n - 5)), "__pwf")))) {
        (&name[0..al_wrap((n - 5))] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    } else {
        name
    }
}

/// Source owner of a user name for line lookup: a lifted lambda's owner (`xa-dw-strip-lam`), then for a trait
/// specialization (`<fn>__xat_<type>`, `<fn>__xat__chk`) or IPA twin (`__fx`, `__pwf`) its base function.
pub fn xa_dw_line_key(name: Val) -> Val {
    let base = xa_dw_strip_twin(xa_dw_strip_lam(name, 0, -1));
    let x = string_find(base, "__xat_", 0);
    if (x > 0) {
        (&base[0..x] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    } else {
        base
    }
}

/// CFI seed kind of a function whose labels are `lbls`: 2 for the process entry `_start` and the `--acr` green-stack
/// entry trampolines (no return address), 1 for the trampoline continuation labels entered inside an established rbp
/// frame, else 0.
pub fn xa_dw_seed_kind(lbls: Val) -> Val {
    if lbls.is_none() {
        0
    } else if ((head(lbls) == "_start") ||
        (head(lbls) == "rt_acr_ctx_trampoline") ||
        (head(lbls) == "rt_acr_a64_ctx_trampoline")) {
        2
    } else if ((head(lbls) == "rt_tail_guard_ret") || (head(lbls) == "rt_try_catch")) {
        1
    } else {
        xa_dw_seed_kind(tail(lbls))
    }
}

/// Preferred display label among aliases: a user-code label first, else the shortest (then alphabetically first).
pub fn xa_dw_primary_label(lbls: Val, best: Val) -> Val {
    if lbls.is_none() {
        best
    } else if best.is_none() {
        xa_dw_primary_label(tail(lbls), head(lbls))
    } else if (al_truthy(&(xa_dw_prefix_p(head(lbls), "xfn"))) &&
        (!(al_truthy(&(xa_dw_prefix_p(best, "xfn")))))) {
        xa_dw_primary_label(tail(lbls), head(lbls))
    } else if (al_truthy(&(xa_dw_prefix_p(best, "xfn"))) &&
        (!(al_truthy(&(xa_dw_prefix_p(head(lbls), "xfn")))))) {
        xa_dw_primary_label(tail(lbls), best)
    } else if (head(lbls).len() < best.len()) {
        xa_dw_primary_label(tail(lbls), head(lbls))
    } else if ((head(lbls).len() == best.len()) && al_truthy(&(xa_dw_str_less_p(head(lbls), best, 0)))) {
        xa_dw_primary_label(tail(lbls), head(lbls))
    } else {
        xa_dw_primary_label(tail(lbls), best)
    }
}

/// Byte-wise lexicographic order of two strings of equal length from index `i`.
pub fn xa_dw_str_less_p(a: Val, b: Val, i: Val) -> Val {
    if (i >= a.len()) {
        None
    } else if (al_at(a, i) < al_at(b, i)) {
        true
    } else if (al_at(a, i) > al_at(b, i)) {
        None
    } else {
        xa_dw_str_less_p(a, b, al_wrap((i + 1)))
    }
}

/// First `(file . line)` of the runtime map `m` for any of the labels `lbls`, else `(pseudo . 1)`.
pub fn xa_dw_rt_line(lbls: Val, m: Val, pseudo: Val) -> Val {
    if lbls.is_none() {
        cons(pseudo, 1)
    } else if m.contains_key(head(lbls)) {
        m.get(head(lbls))
    } else {
        xa_dw_rt_line(tail(lbls), m, pseudo)
    }
}

/// Build the function records from ascending start addresses `starts` (the last ends at `hi`). `ctx` is
/// `#(addr->labels fid->name lambda->owner name->(file . line) init-line rt-name->(file . line) rt-pseudo-file)`;
/// user records take file indices of the program's sources, runtime records those of the runtime CU.
pub fn xa_dw_fn_records(starts: Val, hi: Val, ctx: Val, acc: Val) -> Val {
    if starts.is_none() {
        reverse(acc)
    } else {
        let a = head(starts);
        let end = (if tail(starts).is_none() { hi } else { head(tail(starts)) });
        let lbls = (al_at(ctx, 0)).get(a);
        let prim = xa_dw_primary_label(lbls, None);
        let uname = xa_dw_user_name(prim, al_at(ctx, 1), al_at(ctx, 2));
        let top_p = (prim == "xfn___air_top_init");
        let kf = (if uname.is_none() { cons(None, xa_dw_rt_line(lbls, al_at(ctx, 5), al_at(ctx, 6))) } else { (if al_truthy(&(top_p)) { cons(true, (if (al_at(ctx, 4) < 0) { None } else { cons(1, al_at(ctx, 4)) })) } else { xa_dw_user_fl(uname, ctx) }) });
        let fl = tail(kf);
        xa_dw_fn_records(tail(starts), hi, ctx, cons(
            vec![
                a,
                end,
                (if uname.is_none() { prim } else { uname }),
                head(kf),
                (if fl.is_none() { 0 } else { head(fl) }),
                (if fl.is_none() { 0 } else { tail(fl) }),
                xa_dw_seed_kind(lbls),
                lbls
            ],
            acc
        ))
    }
}

/// `(kind . (file . line))` of the user-code function `uname`: its definition in the program sources (kind t), else
/// its embedded standard library definition (`pvec-push`, `get-or`, `xa-std-*`, ...) in the runtime sources (kind
/// `rt`: the runtime CU lines it, still under its source name), else kind t without a line for `xa-dw-fill-lines`.
/// The exact name goes first, so a real function named like a lifted lambda (`f.lambda0`) keeps its own definition.
pub fn xa_dw_user_fl(uname: Val, ctx: Val) -> Val {
    let key = xa_dw_line_key(uname);
    let ufl = xa_dw_get2(al_at(ctx, 3), uname, key);
    let sfl = (if ufl.is_none() { xa_dw_get2(al_at(ctx, 5), uname, key) } else { None });
    if sfl.is_none() {
        cons(true, ufl)
    } else {
        cons(sym("rt"), sfl)
    }
}

/// Value of key `a` in map `m`, else of key `b` (nil when neither is present).
pub fn xa_dw_get2(m: Val, a: Val, b: Val) -> Val {
    let v = m.get(a);
    if v.is_none() {
        m.get(b)
    } else {
        v
    }
}

/// Function id of a record's `xfn_<fid>` label, or -1.
pub fn xa_dw_rec_fid(lbls: Val) -> Val {
    if lbls.is_none() {
        -1
    } else if (al_truthy(&(xa_dw_prefix_p(head(lbls), "xfn_"))) && al_truthy(&(xa_dw_digits(head(lbls), 4)))) {
        xa_dw_digits(head(lbls), 4)
    } else {
        xa_dw_rec_fid(tail(lbls))
    }
}

/// fid -> `(file . line)` of the user records with a line.
pub fn xa_dw_known_fids(fs: Val, m: Val) -> Val {
    if fs.is_none() {
        m
    } else {
        let f = head(fs);
        let fid = xa_dw_rec_fid(al_at(f, 7));
        xa_dw_known_fids(tail(fs), if (al_eq(al_at(f, 3), true) && (al_at(f, 5) > 0) && (fid >= 0)) {
            map_put(m, fid, cons(al_at(f, 4), al_at(f, 5)))
        } else {
            m
        })
    }
}

/// Largest key of ascending `ks` below `u` (-1 when none).
pub fn xa_dw_below(ks: Val, u: Val, best: Val) -> Val {
    if (ks.is_none() || (head(ks) >= u)) {
        best
    } else {
        xa_dw_below(tail(ks), u, head(ks))
    }
}

/// Smallest key of ascending `ks` above `u` (-1 when none).
pub fn xa_dw_above(ks: Val, u: Val) -> Val {
    if ks.is_none() {
        -1
    } else if (head(ks) > u) {
        head(ks)
    } else {
        xa_dw_above(tail(ks), u)
    }
}

/// Line of the first non-declaration form strictly between lines `lo` and `hi`, or 0.
pub fn xa_dw_form_between(forms: Val, lo: Val, hi: Val) -> Val {
    if forms.is_none() {
        0
    } else if ((head(head(forms)) > lo) && (head(head(forms)) < hi) && (!al_truthy(&(tail(head(forms)))))) {
        head(head(forms))
    } else {
        xa_dw_form_between(tail(forms), lo, hi)
    }
}

/// `(file . line)` for the unnamed user function with id `u`, from the known fid map `km`, its ascending keys `ks`
/// and the file -> forms map `fm`; 1073741823 (past any source line) stands for "no upper neighbor in this file".
pub fn xa_dw_fallback_line(u: Val, km: Val, ks: Val, fm: Val) -> Val {
    let lo = xa_dw_below(ks, u, -1);
    let hi = xa_dw_above(ks, u);
    let lof = (if (lo < 0) { None } else { km.get(lo) });
    let hif = (if (hi < 0) { None } else { km.get(hi) });
    let file = (if al_truthy(&(lof)) { head(lof) } else { (if al_truthy(&(hif)) { head(hif) } else { 1 }) });
    let lol = (if (al_truthy(&(lof)) && (head(lof) == file)) { tail(lof) } else { 0 });
    let hil = (if (al_truthy(&(hif)) && (head(hif) == file)) { tail(hif) } else { 1073741823 });
    let between = xa_dw_form_between(fm.get(file), lol, hil);
    cons(
        file,
        (if (between > 0) { between } else { (if (lol > 0) { lol } else { (if (hil < 1073741823) { hil } else { {
            let fs = fm.get(file);
            if fs.is_none() {
                1
            } else {
                head(head(fs))
            }
        } }) }) })
    )
}

/// Copy of record `f` with file and line.
pub fn xa_dw_with_line(f: Val, fl: Val) -> Val {
    vec![
        al_at(f, 0),
        al_at(f, 1),
        al_at(f, 2),
        al_at(f, 3),
        head(fl),
        tail(fl),
        al_at(f, 6),
        al_at(f, 7)
    ]
}

/// Fill the lines of unnamed user records with an id (first pass) or a lambda owner (second pass, `nm` maps
/// names to `(file . line)`).
pub fn xa_dw_fill_pass(fs: Val, km: Val, ks: Val, fm: Val, nm: Val, acc: Val) -> Val {
    if fs.is_none() {
        reverse(acc)
    } else {
        let f = head(fs);
        let fid = xa_dw_rec_fid(al_at(f, 7));
        let owner = (if nm.is_none() { None } else { nm.get(xa_dw_line_key(al_at(f, 2))) });
        xa_dw_fill_pass(tail(fs), km, ks, fm, nm, cons(
            (if ((!(al_truthy(&(al_at(f, 3))))) || (al_at(f, 5) > 0)) { f } else { (if (nm.is_none() && (fid >= 0)) { xa_dw_with_line(f, xa_dw_fallback_line(fid, km, ks, fm)) } else { (if nm.is_none() { f } else { (if al_truthy(&(owner)) { xa_dw_with_line(f, owner) } else { xa_dw_with_line(f, cons(
                1,
                {
                    let fs1 = fm.get(1);
                    if fs1.is_none() {
                        1
                    } else {
                        head(head(fs1))
                    }
                }
            )) }) }) }) }),
            acc
        ))
    }
}

/// name -> `(file . line)` of the lined user records.
pub fn xa_dw_name_lines(fs: Val, m: Val) -> Val {
    if fs.is_none() {
        m
    } else {
        xa_dw_name_lines(tail(fs), if (al_eq(al_at(head(fs), 3), true) && (al_at(head(fs), 5) > 0)) {
            map_put(m, al_at(head(fs), 2), cons(al_at(head(fs), 4), al_at(head(fs), 5)))
        } else {
            m
        })
    }
}

/// Records with a line for every user function (see the section comment).
pub fn xa_dw_fill_lines(fs: Val, fm: Val) -> Val {
    let km = xa_dw_known_fids(fs, HashMap::new());
    let ks = xa_dwc_isort(map_keys(km));
    let p1 = xa_dw_fill_pass(fs, km, ks, fm, None, None);
    xa_dw_fill_pass(p1, km, ks, fm, xa_dw_name_lines(p1, HashMap::new()), None)
}

/// Scan every readable program source of `paths` (file indices from 1) into one name -> `(file . line)` map;
/// returns `#(map init-line forms)` with the init line of the first (main) source and a file -> forms map. The
/// main source is scanned last, so its definitions win over same-named ones of the files it imports.
// !caps: (!fs-ro !try)
pub fn xa_dw_scan_sources(paths: Val) -> Val {
    let r = xa_dw_scan_files(tail(paths), 2, HashMap::new(), -1, HashMap::new());
    let m = xa_dw_scan_files((if paths.is_none() { None } else { vec![head(paths)] }), 1, al_at(r, 0), -1, al_at(r, 2));
    m
}

/// Scan `paths` with file indices from `file` into the map `m` and the file -> forms map `fm`; `init` is the init
/// line found for file 1. Returns `#(map init-line forms)`.
// !caps: (!fs-ro !try)
pub fn xa_dw_scan_files(paths: Val, file: Val, m: Val, init: Val, fm: Val) -> Val {
    if paths.is_none() {
        vec![m, init, fm]
    } else {
        let r = xa_try(
            (|| {
                read_file(head(paths))
            })
        );
        let txt = (if (al_eq(al_at(r, 0), sym("ok")) && stringp(al_at(r, 1))) { al_at(r, 1) } else { None });
        let sr = (if txt.is_none() { None } else { xa_dw_scan_source(txt, file, m) });
        xa_dw_scan_files(tail(paths), al_wrap((file + 1)), (if sr.is_none() { m } else { al_at(sr, 0) }), (if (al_truthy(&(sr)) && (file == 1)) { al_at(sr, 1) } else { init }), (if sr.is_none() { fm } else { map_put(fm, file, al_at(sr, 2)) }))
    }
}

/// Earliest of two `string-find` results (-1 = absent).
pub fn xa_dw_min_pos(a: Val, b: Val) -> Val {
    if (a < 0) {
        b
    } else if (b < 0) {
        a
    } else if (a < b) {
        a
    } else {
        b
    }
}

/// Record every runtime definition site of runtime source `s` from byte `i` as `(name . offset)` entries: Alien-S
/// v2 routines (`routine "NAME"`, built literally or with `(list 'routine "NAME" ...)`), target-matching ASM labels
/// (`(label "NAME"` on x86-64; indented `(list 'lbl "NAME"` and `(cons '(lbl "NAME"` on AArch64), Typed Alien-S
/// definitions (`(def rt_NAME`) and embedded standard library functions (`(defun NAME` / `(defun-local NAME`).
pub fn xa_dw_rt_entries(s: Val, i: Val, n: Val, a64: Val, acc: Val) -> Val {
    let r = string_find(s, "routine \"", i);
    let l = (if al_truthy(&(a64)) { -1 } else { string_find(s, "(label \"", i) });
    let a = (if al_truthy(&(a64)) { string_find(s, "\n    (list 'lbl \"", i) } else { -1 });
    let c = (if al_truthy(&(a64)) { string_find(s, "(cons '(lbl \"", i) } else { -1 });
    let d = string_find(s, "(def rt_", i);
    let u = string_find(s, "(defun ", i);
    let k = string_find(s, "(defun-local ", i);
    let j = xa_dw_min_pos(xa_dw_min_pos(xa_dw_min_pos(r, l), xa_dw_min_pos(a, c)), xa_dw_min_pos(d, xa_dw_min_pos(u, k)));
    if (j < 0) {
        reverse(acc)
    } else if ((j == d) || (j == u) || (j == k)) {
        let b = al_wrap((j + (if (j == d) { 5 } else { (if (j == u) { 7 } else { 13 }) })));
        let e = (if (b < n) { xa_std_scan_atom(s, al_wrap((b + 1)), n) } else { b });
        xa_dw_rt_entries(s, e, n, a64, if ((b >= n) || al_truthy(&(xa_std_is_delim(al_at(s, b))))) {
            acc
        } else {
            cons(cons((&s[b..e] /* approximate: byte-string sub, panics off a UTF-8 boundary */), j), acc)
        })
    } else {
        let q = al_wrap((string_find(s, "\"", j) + 1));
        let e = string_find(s, "\"", q);
        let off = (if (j == a) { al_wrap((j + 1)) } else { j });
        if (e < 0) {
            reverse(acc)
        } else {
            xa_dw_rt_entries(s, al_wrap((e + 1)), n, a64, cons(cons((&s[q..e] /* approximate: byte-string sub, panics off a UTF-8 boundary */), off), acc))
        }
    }
}

/// Scan runtime source `s` of file index `file` into the name -> `(file . line)` map `m` for target `a64`
/// (a later definition of a name replaces an earlier one, as `xa-dw-lines-map` adds them).
pub fn xa_dw_scan_rt_source(s: Val, file: Val, m: Val, a64: Val) -> Val {
    let ents = xa_dw_rt_entries(s, 0, s.len(), a64, None);
    let offs = xa_dw_ents_offs(ents, None);
    let lm = xa_dw_off_line_map(offs, xa_dw_offs_lines(s, offs, 0, 1, None), HashMap::new());
    xa_dw_lines_map(xa_dw_ents_names(ents, None), xa_dw_ents_lines(ents, lm, None), file, m)
}

/// Scan every readable runtime source of `paths` (file indices from 1) into one name -> `(file . line)` map for `a64`.
// !caps: (!fs-ro !try)
pub fn xa_dw_scan_rt_sources(paths: Val, file: Val, m: Val, a64: Val) -> Val {
    if paths.is_none() {
        m
    } else {
        let r = xa_try(
            (|| {
                read_file(head(paths))
            })
        );
        let txt = (if (al_eq(al_at(r, 0), sym("ok")) && stringp(al_at(r, 1))) { al_at(r, 1) } else { None });
        xa_dw_scan_rt_sources(tail(paths), al_wrap((file + 1)), (if txt.is_none() { m } else { xa_dw_scan_rt_source(txt, file, m, a64) }), a64)
    }
}

/// Lexically normalized form of absolute path `p` (other paths unchanged): empty and `.` segments dropped, each `..`
/// removing the segment before it (never above the root), no trailing slash ("/" for the root itself).
pub fn xa_dw_norm_path(p: Val) -> Val {
    if (!(stringp(p) && (p.len() > 0) && (al_at(p, 0) == 47))) {
        p
    } else {
        let segs = xa_dw_norm_segs(p, 1, p.len(), None);
        if segs.is_none() {
            "/"
        } else {
            xa_dw_join(xa_dw_norm_join(reverse(segs), None))
        }
    }
}

/// Push the segments of `p[i..n)` onto the reversed stack `acc`, applying the `.`, empty and `..` rules.
pub fn xa_dw_norm_segs(p: Val, i: Val, n: Val, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        let j = string_find(p, "/", i);
        let e = (if (j < 0) { n } else { j });
        let seg = (&p[i..e] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
        xa_dw_norm_segs(p, al_wrap((e + 1)), n, (if ((seg.len() == 0) || (seg == ".")) { acc } else { (if (seg == "..") { (if acc.is_none() { acc } else { tail(acc) }) } else { cons(seg, acc) }) }))
    }
}

/// `("/" a "/" b ...)` from the segments `(a b ...)`.
pub fn xa_dw_norm_join(segs: Val, acc: Val) -> Val {
    if segs.is_none() {
        reverse(acc)
    } else {
        xa_dw_norm_join(tail(segs), cons(head(segs), cons("/", acc)))
    }
}

/// `xa-dw-norm-path` over a list of paths.
pub fn xa_dw_norm_all(ps: Val, acc: Val) -> Val {
    if ps.is_none() {
        reverse(acc)
    } else {
        xa_dw_norm_all(tail(ps), cons(xa_dw_norm_path(head(ps)), acc))
    }
}

/// The prefix maps with each old prefix made absolute against the compilation directory `cdir` and normalized.
pub fn xa_dw_resolve_maps(maps: Val, cdir: Val, acc: Val) -> Val {
    if maps.is_none() {
        reverse(acc)
    } else {
        let old = head(head(maps));
        let abs_2 = (if ((old.len() > 0) && (al_at(old, 0) == 47)) { old } else { concat(cdir, concat("/", old)) });
        xa_dw_resolve_maps(tail(maps), cdir, cons(cons(xa_dw_norm_path(abs_2), tail(head(maps))), acc))
    }
}

/// The first `(old . new)` of `maps` whose old is `p` itself or a directory prefix of it, or nil.
pub fn xa_dw_map_find(maps: Val, p: Val) -> Val {
    if maps.is_none() {
        None
    } else if al_truthy(&(xa_dw_dir_prefix_p(p, head(head(maps))))) {
        head(maps)
    } else {
        xa_dw_map_find(tail(maps), p)
    }
}

/// True when the non-empty `old` equals `p` or is a prefix of it ending at a `/` boundary.
pub fn xa_dw_dir_prefix_p(p: Val, old: Val) -> Val {
    let n = old.len();
    if (n > 0) {
        if al_truthy(&(xa_dw_prefix_p(p, old))) {
            ((n == p.len()) || ((al_at(old, al_wrap((n - 1))) == 47) || (al_at(p, n) == 47)))
        } else {
            None
        }
    } else {
        None
    }
}

/// `p` with the prefix of its first matching map replaced, else `p`. The remainder keeps exactly one `/` between
/// the new prefix and the rest of the path (the old prefix may be the root, the new one may end in `/`).
pub fn xa_dw_map_path(maps: Val, p: Val) -> Val {
    let m = xa_dw_map_find(maps, p);
    if m.is_none() {
        p
    } else {
        let rest0 = (&p[head(m).len()..p.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
        let rest = (if ((rest0.len() > 0) && (!(al_at(rest0, 0) == 47))) { concat("/", rest0) } else { rest0 });
        let nw = tail(m);
        let nn = nw.len();
        let nw2 = if ((nn > 0) && (al_at(nw, al_wrap((nn - 1))) == 47) && (rest.len() > 0)) {
            (&nw[0..al_wrap((nn - 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        } else {
            nw
        };
        concat(nw2, rest)
    }
}

/// `xa-dw-map-path` over a list of paths.
pub fn xa_dw_map_all(maps: Val, ps: Val, acc: Val) -> Val {
    if ps.is_none() {
        reverse(acc)
    } else {
        xa_dw_map_all(maps, tail(ps), cons(xa_dw_map_path(maps, head(ps)), acc))
    }
}

/// Paths relative to `root` (each `root/...` loses that prefix; others stay as they are).
pub fn xa_dw_rel_all(root: Val, ps: Val, acc: Val) -> Val {
    if ps.is_none() {
        reverse(acc)
    } else {
        let p = head(ps);
        let r = (if stringp(root) { concat(root, "/") } else { None });
        xa_dw_rel_all(root, tail(ps), cons(
            if (al_truthy(&(r)) && al_truthy(&(xa_dw_prefix_p(p, r)))) {
                (&p[r.len()..p.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
            } else {
                p
            },
            acc
        ))
    }
}

/// Displayed names of the `-g` source description `(comp-dir programs runtimes maps runtime-root)`:
/// `#(comp-dir programs runtime-comp-dir runtimes)`, normalized and mapped (relative map prefixes resolved against
/// comp-dir). The runtime compilation directory is the mapped checkout root when a map covers it, else "." (runtime
/// file names are then `src/...` relative to wherever the debugger runs).
pub fn xa_dw_display(dbg: Val) -> Val {
    let cdir = xa_dw_norm_path(nth(0, dbg));
    let maps = xa_dw_resolve_maps(nth(3, dbg), (if stringp(cdir) { cdir } else { "/" }), None);
    let root = (if stringp(nth(4, dbg)) { xa_dw_norm_path(nth(4, dbg)) } else { None });
    vec![
        xa_dw_map_path(maps, cdir),
        xa_dw_map_all(maps, xa_dw_norm_all(nth(1, dbg), None), None),
        if (stringp(root) && al_truthy(&(xa_dw_map_find(maps, root)))) {
            xa_dw_map_path(maps, root)
        } else {
            "."
        },
        xa_dw_rel_all(nth(4, dbg), nth(2, dbg), None)
    ]
}

/// Producer string of the compile units.
pub fn xa_dw_producer() -> Val {
    "Alien compiler (alien -g, DWARF 4 statement lines)"
}

/// DWARF language code of the CUs: the start of the user range (0x8000), so consumers treat the source as an
/// unknown language instead of applying C or assembler conventions.
pub fn xa_dw_lang() -> Val {
    32768
}

/// Initialize a deduplicated `.debug_str` builder `#(str->off chunks-rev next-off)` with the empty string at 0.
pub fn xa_dw_strtab_new() -> Val {
    vec![map_put(HashMap::new(), "", 0), vec![xa_dw_u8(0)], 1]
}

/// Intern string `s` in `.debug_str` builder `st`, returning `(offset . new-st)`.
pub fn xa_dw_strtab_add(s: Val, st: Val) -> Val {
    let m = al_at(st, 0);
    let hit = m.get(s);
    if numberp(hit) {
        cons(hit, st)
    } else {
        let off = al_at(st, 2);
        cons(
            off,
            vec![map_put(m, s, off), cons(xa_dw_cstr(s), al_at(st, 1)), al_wrap((off + al_wrap((s.len() + 1))))]
        )
    }
}

/// Finalize `.debug_str` builder `st` into one byte string.
pub fn xa_dw_strtab_bytes(st: Val) -> Val {
    xa_dw_join(reverse(al_at(st, 1)))
}

/// Module prefix up to and including the last `/` in `s`, or `""` when unqualified.
pub fn xa_dw_mod_pfx(s: Val, i: Val, last: Val) -> Val {
    if (i >= s.len()) {
        if (last < 0) {
            ""
        } else {
            (&s[0..al_wrap((last + 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        }
    } else {
        xa_dw_mod_pfx(s, al_wrap((i + 1)), (if (al_at(s, i) == 47) { i } else { last }))
    }
}

/// Resolve non-generic `(type Name Target)` alias chains up to `depth` steps (cycle-safe), honoring module prefix `pfx`.
pub fn xa_dw_resolve_alias(nm: Val, aliases: Val, pfx: Val, depth: Val) -> Val {
    if ((depth <= 0) || aliases.is_none()) {
        nm
    } else {
        let q = ((pfx.len() > 0) && (string_find(nm, "/", 0) < 0));
        let hit = (if al_truthy(&(q)) { aliases.get(concat(pfx, nm)) } else { None });
        let tgt = (if stringp(hit) { hit } else { aliases.get(nm) });
        if ((!stringp(tgt)) || (tgt == nm)) {
            nm
        } else {
            let npfx = (if (string_find(nm, "/", 0) >= 0) { xa_dw_mod_pfx(nm, 0, -1) } else { pfx });
            xa_dw_resolve_alias(tgt, aliases, npfx, al_wrap((depth - 1)))
        }
    }
}

/// Map a declared struct field type name (resolving `(type ...)` aliases) to a raw-unbox key (`"i64"`, `"f64"`, `"val"`).
pub fn xa_dw_field_ty(tname: Val, aliases: Val, pfx: Val) -> Val {
    let s = xa_dw_resolve_alias(string_downcase(tname), aliases, pfx, 16);
    if ((s == "i64") || (s == "fixnum")) {
        "i64"
    } else if ((s == "f64") || (s == "float")) {
        "f64"
    } else {
        "val"
    }
}

/// True when lowercased symbol `s` is a built-in type name or `!T` unique container type.
pub fn xa_dw_builtin_ty_p(s: Val) -> Val {
    if ((s.len() > 1) && (al_at(s, 0) == 33)) {
        xa_type_fbip_base_p((&s[1..s.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
    } else if al_truthy(&(xa_num_prim_name_p(s))) {
        true
    } else if al_truthy(&(xa_builtin_type_name_p(s))) {
        (!((s == "values") ||
            (s == "struct") ||
            (s == "data") ||
            (s == "type") ||
            (s == "module") ||
            (s == "import") ||
            (s == "t") ||
            (s == "nil") ||
            (s == "_") ||
            (s == "?") ||
            (s == "or") ||
            (s == "tuple")))
    } else {
        None
    }
}

/// True when lowercased symbol `s` is a type expression in a 2-element struct field spec `(a b)`.
/// Mirrors `xa-mac-field-texpr-p-in`: built-in type, qualified `mod/Type`, generic type param, or declared type name.
pub fn xa_dw_texpr_sym_p(s: Val, tnames: Val, tpset: Val, pfx: Val) -> Val {
    al_or(
        xa_dw_builtin_ty_p(s),
        || (
            (string_find(s, "/", 0) >= 0) ||
            (
                tpset.contains_key(s) ||
                (tnames.contains_key(s) || ((pfx.len() > 0) && tnames.contains_key(concat(pfx, s))))
            )
        )
    )
}

/// True when every `(fname . fty)` pair in `fs` has field type `want`.
pub fn xa_dw_all_field_ty_p(fs: Val, want: Val) -> Val {
    if fs.is_none() {
        true
    } else if (tail(head(fs)) == want) {
        xa_dw_all_field_ty_p(tail(fs), want)
    } else {
        None
    }
}

/// Read items inside a parenthesized list from `i` up to `)` as forward `(sym-str . is-list-p)` pairs.
pub fn xa_dw_list_items(s: Val, i: Val, n: Val, acc: Val) -> Val {
    let j = xa_dw_skip_ws(s, i, n);
    if ((j >= n) || (al_at(s, j) == 41)) {
        reverse(acc)
    } else if (al_at(s, j) == 40) {
        let r = xa_dw_read_sym(s, al_wrap((j + 1)), n);
        xa_dw_list_items(s, xa_dw_skip_datum(s, j, n, 0), n, cons(cons((if r.is_none() { "any" } else { head(r) }), true), acc))
    } else {
        let r = xa_dw_read_sym(s, j, n);
        xa_dw_list_items(s, xa_dw_skip_datum(s, j, n, 0), n, (if r.is_none() { acc } else { cons(cons(head(r), None), acc) }))
    }
}

/// Build a map of generic type parameter names from `(Name a ...)` header items `cdr-items`.
pub fn xa_dw_tparams_map(items: Val, m: Val) -> Val {
    if items.is_none() {
        m
    } else {
        xa_dw_tparams_map(tail(items), map_put(m, head(head(items)), true))
    }
}

/// Append untyped `(name . "val")` pairs for each `(sym . is-list-p)` item in `xs` onto `acc`.
pub fn xa_dw_untyped_items(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else {
        xa_dw_untyped_items(tail(xs), cons(cons(head(head(xs)), "val"), acc))
    }
}

/// Parse struct/variant field specs from `i` to `)` into ordered `(field-name . type-key)` pairs.
/// Mirrors `xa-mac-field-texpr-p-in`: a sole parenthesized form `(a b ...)` is a single typed field only when
/// its tail is empty or a refinement list and `b` is a list or recognized type name; otherwise it is a grouped
/// untyped field list `(defstruct pt (x y))`. ADT variants (`data-p` non-nil) never use grouped lists.
pub fn xa_dw_struct_field_specs(s: Val, i: Val, n: Val, data_p: Val, tnames: Val, aliases: Val, tpset: Val, pfx: Val, acc: Val) -> Val {
    let j = xa_dw_skip_ws(s, i, n);
    if ((j >= n) || (al_at(s, j) == 41)) {
        reverse(acc)
    } else if (al_at(s, j) == 40) {
        let nxt = xa_dw_skip_datum(s, j, n, 0);
        let more = {
            let k = xa_dw_skip_ws(s, nxt, n);
            ((k < n) && (!(al_at(s, k) == 41)))
        };
        let items = xa_dw_list_items(s, al_wrap((j + 1)), n, None);
        let nxs = items.len();
        let tail_ok = if (nxs == 2) {
            true
        } else {
            al_or(
                (if (nxs == 3) { tail(nth(2, items)) } else { None }),
                || ((nxs >= 3) && (head(nth(2, items)) == ":where"))
            )
        };
        let texpr_ok = if (nxs >= 2) {
            al_or(tail(nth(1, items)), || xa_dw_texpr_sym_p(head(nth(1, items)), tnames, tpset, pfx))
        } else {
            None
        };
        if items.is_none() {
            xa_dw_struct_field_specs(s, nxt, n, data_p, tnames, aliases, tpset, pfx, acc)
        } else if al_truthy(&(data_p)) {
            xa_dw_struct_field_specs(s, nxt, n, data_p, tnames, aliases, tpset, pfx, cons(cons(head(nth(0, items)), "val"), acc))
        } else if (al_truthy(&(more)) || (!acc.is_none()) || (al_truthy(&(tail_ok)) && al_truthy(&(texpr_ok)))) {
            xa_dw_struct_field_specs(s, nxt, n, data_p, tnames, aliases, tpset, pfx, cons(
                cons(
                    head(nth(0, items)),
                    (if pairp(tail(items)) { xa_dw_field_ty(head(nth(1, items)), aliases, pfx) } else { "val" })
                ),
                acc
            ))
        } else {
            xa_dw_struct_field_specs(s, nxt, n, data_p, tnames, aliases, tpset, pfx, xa_dw_untyped_items(items, acc))
        }
    } else {
        let r = xa_dw_read_sym(s, j, n);
        xa_dw_struct_field_specs(s, xa_dw_skip_datum(s, j, n, 0), n, data_p, tnames, aliases, tpset, pfx, (if r.is_none() { acc } else { cons(cons(head(r), "val"), acc) }))
    }
}

/// Convert `(fname . fty)` pairs into `#(fname fty byte-offset)` records starting at `off` (8-byte stride).
/// When `force-val` is non-nil (boxed structs and ADTs), every field has type `"val"` (`aln_value`).
pub fn xa_dw_make_field_recs(fs: Val, off: Val, force_val: Val, acc: Val) -> Val {
    if fs.is_none() {
        reverse(acc)
    } else {
        let fty = (if al_truthy(&(force_val)) { "val" } else { tail(head(fs)) });
        xa_dw_make_field_recs(tail(fs), al_wrap((off + 8)), force_val, cons(vec![head(head(fs)), fty, off], acc))
    }
}

/// Collect compound struct specs for a `data` ADT's variants from `i` to `)`.
pub fn xa_dw_data_struct_specs(s: Val, i: Val, n: Val, pfx: Val, tnames: Val, aliases: Val, acc: Val) -> Val {
    let j = xa_dw_skip_ws(s, i, n);
    if ((j >= n) || (al_at(s, j) == 41)) {
        acc
    } else if (al_at(s, j) == 40) {
        let nxt = xa_dw_skip_datum(s, j, n, 0);
        let r = xa_dw_read_sym(s, al_wrap((j + 1)), n);
        if r.is_none() {
            xa_dw_data_struct_specs(s, nxt, n, pfx, tnames, aliases, acc)
        } else {
            let vn = concat(pfx, head(r));
            let fs = xa_dw_struct_field_specs(s, tail(r), n, true, tnames, aliases, HashMap::new(), pfx, None);
            let frecs = cons(vec!["_tag", "val", 16], xa_dw_make_field_recs(fs, 24, true, None));
            let bsz = al_wrap((24 + al_wrap((8 * fs.len()))));
            xa_dw_data_struct_specs(s, nxt, n, pfx, tnames, aliases, cons(vec![vn, concat("data-var:", string_downcase(vn)), bsz, frecs], acc))
        }
    } else {
        xa_dw_data_struct_specs(s, xa_dw_skip_datum(s, j, n, 0), n, pfx, tnames, aliases, acc)
    }
}

/// Extract struct/ADT specs from one list form starting at `j` with head `hd` ending at `he`.
/// Non-generic structs with 1..6 all-`i64` or all-`f64` fields (after resolving `(type ...)` aliases) use
/// unboxed layout at offset 16; all other structs and ADTs use boxed `vec` layout at offset 24 (ADT `_tag` at 16).
pub fn xa_dw_form_structs(s: Val, n: Val, hd: Val, he: Val, pfx: Val, tnames: Val, aliases: Val, acc: Val) -> Val {
    if ((hd == "struct") || (hd == "defstruct")) {
        let k = xa_dw_skip_ws(s, he, n);
        let is_gen = ((k < n) && (al_at(s, k) == 40));
        let nm = xa_dw_read_def_name(s, he, n);
        let tpset = if al_truthy(&(is_gen)) {
            xa_dw_tparams_map(tail(xa_dw_list_items(s, al_wrap((k + 1)), n, None)), HashMap::new())
        } else {
            HashMap::new()
        };
        let after = xa_dw_skip_datum(s, k, n, 0);
        if nm.is_none() {
            acc
        } else {
            let qn = concat(pfx, nm);
            let fs = xa_dw_struct_field_specs(s, after, n, None, tnames, aliases, tpset, pfx, None);
            let nf = fs.len();
            let is_raw = if (!al_truthy(&(is_gen))) {
                if (nf >= 1) {
                    if (nf <= 6) {
                        al_or(xa_dw_all_field_ty_p(fs, "i64"), || xa_dw_all_field_ty_p(fs, "f64"))
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            };
            let frecs = if al_truthy(&(is_raw)) {
                xa_dw_make_field_recs(fs, 16, None, None)
            } else {
                xa_dw_make_field_recs(fs, 24, true, None)
            };
            let bsz = al_wrap(((if al_truthy(&(is_raw)) { 16 } else { 24 }) + al_wrap((8 * nf))));
            cons(vec![qn, concat("struct:", string_downcase(qn)), bsz, frecs], acc)
        }
    } else if (hd == "data") {
        let k = xa_dw_skip_ws(s, he, n);
        let nm = xa_dw_read_def_name(s, he, n);
        let after = xa_dw_skip_datum(s, k, n, 0);
        if nm.is_none() {
            acc
        } else {
            let qn = concat(pfx, nm);
            let base = vec![qn, concat("struct:", string_downcase(qn)), 24, vec![vec!["_tag", "val", 16]]];
            xa_dw_data_struct_specs(s, after, n, pfx, tnames, aliases, cons(base, acc))
        }
    } else {
        acc
    }
}

/// Record declared type names (`struct`/`defstruct`/`data`/`newtype`/`type`) and non-generic `(type Name Target)`
/// aliases from one list form into `(tnames . aliases)`.
pub fn xa_dw_tdecl_form(s: Val, n: Val, hd: Val, he: Val, pfx: Val, st: Val) -> Val {
    if ((hd == "struct") || (hd == "defstruct") || (hd == "data") || (hd == "newtype")) {
        let nm = xa_dw_read_def_name(s, he, n);
        if nm.is_none() {
            st
        } else {
            cons(map_put(head(st), concat(pfx, nm), true), tail(st))
        }
    } else if (hd == "type") {
        let k = xa_dw_skip_ws(s, he, n);
        let is_gen = ((k < n) && (al_at(s, k) == 40));
        let nm = xa_dw_read_def_name(s, he, n);
        if nm.is_none() {
            st
        } else {
            let qn = concat(pfx, nm);
            let tn1 = map_put(head(st), qn, true);
            let after = xa_dw_skip_datum(s, k, n, 0);
            let tgt = (if al_truthy(&(is_gen)) { None } else { xa_dw_read_def_name(s, after, n) });
            cons(tn1, (if stringp(tgt) { map_put(tail(st), qn, tgt) } else { tail(st) }))
        }
    } else {
        st
    }
}

/// Scan `(module m ...)` body forms from `i` to `)` for type declarations and aliases into `(tnames . aliases)`.
pub fn xa_dw_tdecl_mod(s: Val, i: Val, n: Val, pfx: Val, st: Val) -> Val {
    let j = xa_dw_skip_ws(s, i, n);
    if ((j >= n) || (al_at(s, j) == 41)) {
        st
    } else if (al_at(s, j) == 40) {
        let h = xa_dw_read_sym(s, al_wrap((j + 1)), n);
        xa_dw_tdecl_mod(s, xa_dw_skip_datum(s, j, n, 0), n, pfx, (if h.is_none() { st } else { xa_dw_tdecl_form(s, n, head(h), tail(h), pfx, st) }))
    } else {
        xa_dw_tdecl_mod(s, xa_dw_skip_datum(s, j, n, 0), n, pfx, st)
    }
}

/// Scan top-level forms of source text `s` from `i` for type declarations and aliases into `(tnames . aliases)`.
pub fn xa_dw_tdecl_top(s: Val, i: Val, n: Val, st: Val) -> Val {
    let j = xa_dw_skip_ws(s, i, n);
    if (j >= n) {
        st
    } else {
        let e = xa_dw_skip_datum(s, j, n, 0);
        let h = (if (al_at(s, j) == 40) { xa_dw_read_sym(s, al_wrap((j + 1)), n) } else { None });
        let hd = (if h.is_none() { "" } else { head(h) });
        if (hd == "module") {
            let m = xa_dw_read_sym(s, tail(h), n);
            xa_dw_tdecl_top(s, e, n, (if m.is_none() { st } else { xa_dw_tdecl_mod(s, tail(m), n, concat(head(m), "/"), st) }))
        } else if h.is_none() {
            xa_dw_tdecl_top(s, e, n, st)
        } else {
            xa_dw_tdecl_top(s, e, n, xa_dw_tdecl_form(s, n, hd, tail(h), "", st))
        }
    }
}

/// Scan `(module m ...)` body forms from `i` to `)` for `defstruct`/`struct`/`data` declarations.
pub fn xa_dw_scan_structs_mod(s: Val, i: Val, n: Val, pfx: Val, tnames: Val, aliases: Val, acc: Val) -> Val {
    let j = xa_dw_skip_ws(s, i, n);
    if ((j >= n) || (al_at(s, j) == 41)) {
        acc
    } else if (al_at(s, j) == 40) {
        let h = xa_dw_read_sym(s, al_wrap((j + 1)), n);
        xa_dw_scan_structs_mod(s, xa_dw_skip_datum(s, j, n, 0), n, pfx, tnames, aliases, if h.is_none() {
            acc
        } else {
            xa_dw_form_structs(s, n, head(h), tail(h), pfx, tnames, aliases, acc)
        })
    } else {
        xa_dw_scan_structs_mod(s, xa_dw_skip_datum(s, j, n, 0), n, pfx, tnames, aliases, acc)
    }
}

/// Scan top-level forms of source text `s` from `i` for `defstruct`/`struct`/`data` declarations.
pub fn xa_dw_scan_structs_top(s: Val, i: Val, n: Val, tnames: Val, aliases: Val, acc: Val) -> Val {
    let j = xa_dw_skip_ws(s, i, n);
    if (j >= n) {
        acc
    } else {
        let e = xa_dw_skip_datum(s, j, n, 0);
        let h = (if (al_at(s, j) == 40) { xa_dw_read_sym(s, al_wrap((j + 1)), n) } else { None });
        let hd = (if h.is_none() { "" } else { head(h) });
        if (hd == "module") {
            let m = xa_dw_read_sym(s, tail(h), n);
            xa_dw_scan_structs_top(s, e, n, tnames, aliases, if m.is_none() {
                acc
            } else {
                xa_dw_scan_structs_mod(s, tail(m), n, concat(head(m), "/"), tnames, aliases, acc)
            })
        } else if h.is_none() {
            xa_dw_scan_structs_top(s, e, n, tnames, aliases, acc)
        } else {
            xa_dw_scan_structs_top(s, e, n, tnames, aliases, xa_dw_form_structs(s, n, hd, tail(h), "", tnames, aliases, acc))
        }
    }
}

/// Read readable source files from `paths` into a forward list of texts.
// !caps: (!fs-ro !try)
pub fn xa_dw_read_texts(paths: Val, acc: Val) -> Val {
    if paths.is_none() {
        reverse(acc)
    } else {
        let r = xa_try(
            (|| {
                read_file(head(paths))
            })
        );
        let txt = (if (al_eq(al_at(r, 0), sym("ok")) && stringp(al_at(r, 1))) { al_at(r, 1) } else { None });
        xa_dw_read_texts(tail(paths), (if txt.is_none() { acc } else { cons(txt, acc) }))
    }
}

/// Pass 1 over source texts `txts`: collect `(tnames . aliases)`.
pub fn xa_dw_tdecl_texts(txts: Val, st: Val) -> Val {
    if txts.is_none() {
        st
    } else {
        let txt = head(txts);
        let n = txt.len();
        let s0 = if ((n >= 2) && al_truthy(&(string_eq_at(txt, 0, "#!")))) {
            xa_std_tok_comment(txt, 2, n)
        } else {
            0
        };
        xa_dw_tdecl_texts(tail(txts), xa_dw_tdecl_top(txt, s0, n, st))
    }
}

/// Pass 2 over source texts `txts`: collect reversed `#(name key byte-size fields)` struct/ADT specs.
pub fn xa_dw_scan_structs_texts(txts: Val, tnames: Val, aliases: Val, acc: Val) -> Val {
    if txts.is_none() {
        acc
    } else {
        let txt = head(txts);
        let n = txt.len();
        let s0 = if ((n >= 2) && al_truthy(&(string_eq_at(txt, 0, "#!")))) {
            xa_std_tok_comment(txt, 2, n)
        } else {
            0
        };
        xa_dw_scan_structs_texts(tail(txts), tnames, aliases, xa_dw_scan_structs_top(txt, s0, n, tnames, aliases, acc))
    }
}

/// Deduplicate reversed struct/ADT specs by key (later definition wins) and return in declaration order.
pub fn xa_dw_dedup_structs(rev: Val, seen: Val, acc: Val) -> Val {
    if rev.is_none() {
        acc
    } else {
        let sp = head(rev);
        let k = al_at(sp, 1);
        if seen.contains_key(k) {
            xa_dw_dedup_structs(tail(rev), seen, acc)
        } else {
            xa_dw_dedup_structs(tail(rev), map_put(seen, k, true), cons(sp, acc))
        }
    }
}

/// Scan all program source files `paths` for `defstruct`/`struct`/`data` specs (main source last so it wins).
// !caps: (!fs-ro !try)
pub fn xa_dw_scan_structs(paths: Val) -> Val {
    if paths.is_none() {
        None
    } else {
        let ordered = append(tail(paths), vec![head(paths)]);
        let txts = xa_dw_read_texts(ordered, None);
        let td = xa_dw_tdecl_texts(txts, cons(HashMap::new(), HashMap::new()));
        let a2 = xa_dw_scan_structs_texts(txts, head(td), tail(td), None);
        xa_dw_dedup_structs(a2, HashMap::new(), None)
    }
}

/// The abbreviation table (all string attributes use `DW_FORM_strp` = 14 into `.debug_str`):
/// 1 CU, 2 subprogram (decl, no kids), 3 subprogram (no decl, no kids), 4 subprogram (decl, frame_base, kids),
/// 5 formal_parameter (loclist), 6 formal_parameter (no loc), 7 base_type,
/// 8 variable (loclist), 9 variable (exprloc), 10 abstract subprogram (DW_INL_inlined),
/// 11 inlined_subroutine (no kids), 12 inlined_subroutine (with kids), 13 lexical_block (with kids),
/// 14 structure_type (with member kids), 15 member, 16 pointer_type.
pub fn xa_dw_abbrev() -> Val {
    xa_dwc_bytes(
        reverse(
            vec![
                1,
                17,
                1,
                37,
                14,
                19,
                5,
                3,
                14,
                27,
                14,
                17,
                1,
                85,
                23,
                16,
                23,
                0,
                0,
                2,
                46,
                0,
                3,
                14,
                58,
                15,
                59,
                15,
                17,
                1,
                18,
                6,
                0,
                0,
                3,
                46,
                0,
                3,
                14,
                17,
                1,
                18,
                6,
                0,
                0,
                4,
                46,
                1,
                3,
                14,
                58,
                15,
                59,
                15,
                17,
                1,
                18,
                6,
                64,
                24,
                0,
                0,
                5,
                5,
                0,
                3,
                14,
                73,
                19,
                2,
                23,
                0,
                0,
                6,
                5,
                0,
                3,
                14,
                73,
                19,
                0,
                0,
                7,
                36,
                0,
                3,
                14,
                62,
                11,
                11,
                11,
                0,
                0,
                8,
                52,
                0,
                3,
                14,
                58,
                15,
                59,
                15,
                73,
                19,
                2,
                23,
                0,
                0,
                9,
                52,
                0,
                3,
                14,
                58,
                15,
                59,
                15,
                73,
                19,
                2,
                24,
                0,
                0,
                10,
                46,
                0,
                3,
                14,
                58,
                15,
                59,
                15,
                32,
                11,
                0,
                0,
                11,
                29,
                0,
                49,
                19,
                17,
                1,
                18,
                6,
                88,
                15,
                89,
                15,
                0,
                0,
                12,
                29,
                1,
                49,
                19,
                17,
                1,
                18,
                6,
                88,
                15,
                89,
                15,
                0,
                0,
                13,
                11,
                1,
                17,
                1,
                18,
                6,
                0,
                0,
                14,
                19,
                1,
                3,
                14,
                11,
                15,
                0,
                0,
                15,
                13,
                0,
                3,
                14,
                73,
                19,
                56,
                15,
                0,
                0,
                16,
                15,
                0,
                11,
                11,
                73,
                19,
                0,
                0,
                0
            ]
        )
    )
}

/// Emit one DWARF 4 base type (`DW_TAG_base_type`, abbrev 7) into `st`, returning `#(bytes st1 rels1)`.
pub fn xa_dw_one_base_type(name: Val, enc: Val, sz: Val, pos: Val, st: Val, elf_rel: Val, rels: Val) -> Val {
    let sr = xa_dw_strtab_add(name, st);
    let b = xa_dw_join(vec![xa_dw_u8(7), xa_dw_u32(head(sr)), xa_dw_u8(enc), xa_dw_u8(sz)]);
    let r1 = if al_truthy(&(elf_rel)) {
        cons(vec![al_wrap((pos + 1)), 10, sym("str"), head(sr)], rels)
    } else {
        rels
    };
    vec![b, tail(sr), r1]
}

/// Emit the four Alien DWARF base types (`aln_value`, `i64`, `f64`, `b1`) starting at CU offset `off` (section
/// offset `pos`): returns `#(bytes type-key->cu-offset-map st1 rels1)`.
pub fn xa_dw_base_types_st(off: Val, pos: Val, st: Val, elf_rel: Val, rels: Val) -> Val {
    let r0 = xa_dw_one_base_type("aln_value", 5, 8, pos, st, elf_rel, rels);
    let o1 = al_wrap((off + 7));
    let p1 = al_wrap((pos + 7));
    let r1 = xa_dw_one_base_type("i64", 5, 8, p1, al_at(r0, 1), elf_rel, al_at(r0, 2));
    let o2 = al_wrap((o1 + 7));
    let p2 = al_wrap((p1 + 7));
    let r2 = xa_dw_one_base_type("f64", 4, 8, p2, al_at(r1, 1), elf_rel, al_at(r1, 2));
    let o3 = al_wrap((o2 + 7));
    let p3 = al_wrap((p2 + 7));
    let r3 = xa_dw_one_base_type("b1", 2, 1, p3, al_at(r2, 1), elf_rel, al_at(r2, 2));
    let tm = map_put(map_put(map_put(map_put(HashMap::new(), "val", off), "i64", o1), "f64", o2), "b1", o3);
    vec![
        xa_dw_join(vec![al_at(r0, 0), al_at(r1, 0), al_at(r2, 0), al_at(r3, 0)]),
        tm,
        al_at(r3, 1),
        al_at(r3, 2)
    ]
}

/// Emit `DW_TAG_member` DIEs (abbrev 15) for struct fields `fs` at section offset `pos`, returning `#(bytes st1 rels1)`.
pub fn xa_dw_struct_members(fs: Val, ty_map: Val, pos: Val, st: Val, elf_rel: Val, rels: Val, parts: Val) -> Val {
    if fs.is_none() {
        vec![xa_dw_join(reverse(parts)), st, rels]
    } else {
        let f = head(fs);
        let sr = xa_dw_strtab_add(al_at(f, 0), st);
        let t0 = ty_map.get(al_at(f, 1));
        let ty = (if numberp(t0) { t0 } else { ty_map.get("val") });
        let die = xa_dw_join(vec![xa_dw_u8(15), xa_dw_u32(head(sr)), xa_dw_u32(ty), xa_dw_uleb(al_at(f, 2))]);
        let r1 = if al_truthy(&(elf_rel)) {
            cons(vec![al_wrap((pos + 1)), 10, sym("str"), head(sr)], rels)
        } else {
            rels
        };
        xa_dw_struct_members(tail(fs), ty_map, al_wrap((pos + die.len())), tail(sr), elf_rel, r1, cons(die, parts))
    }
}

/// Emit `DW_TAG_structure_type` + `DW_TAG_member` + `DW_TAG_pointer_type` DIEs for struct/ADT specs `specs`
/// starting at CU offset `off` (section offset `pos`), updating `ty-map` with `key -> ptr-die-off`.
/// Returns `#(bytes ty-map1 st1 rels1)`.
pub fn xa_dw_struct_types_st(specs: Val, ty_map: Val, off: Val, pos: Val, ptr_sz: Val, st: Val, elf_rel: Val, rels: Val, parts: Val) -> Val {
    if specs.is_none() {
        vec![xa_dw_join(reverse(parts)), ty_map, st, rels]
    } else {
        let sp = head(specs);
        let sr = xa_dw_strtab_add(al_at(sp, 0), st);
        let head_2 = xa_dw_join(vec![xa_dw_u8(14), xa_dw_u32(head(sr)), xa_dw_uleb(al_at(sp, 2))]);
        let r1 = if al_truthy(&(elf_rel)) {
            cons(vec![al_wrap((pos + 1)), 10, sym("str"), head(sr)], rels)
        } else {
            rels
        };
        let mr = xa_dw_struct_members(al_at(sp, 3), ty_map, al_wrap((pos + head_2.len())), tail(sr), elf_rel, r1, None);
        let sdie = xa_dw_join(vec![head_2, al_at(mr, 0), xa_dw_u8(0)]);
        let slen = sdie.len();
        let poff = al_wrap((off + slen));
        let pdie = xa_dw_join(vec![xa_dw_u8(16), xa_dw_u8(ptr_sz), xa_dw_u32(off)]);
        let tlen = al_wrap((slen + pdie.len()));
        let tm1 = map_put(ty_map, al_at(sp, 1), poff);
        xa_dw_struct_types_st(tail(specs), tm1, al_wrap((off + tlen)), al_wrap((pos + tlen)), ptr_sz, al_at(mr, 1), elf_rel, al_at(mr, 2), cons(pdie, cons(sdie, parts)))
    }
}

/// Collect all distinct callee names from an inline node list (using mutual helper for nested children).
pub fn xa_dw_collect_inl_callees_kids(kids: Val, seen: Val, acc: Val) -> Val {
    if kids.is_none() {
        cons(seen, acc)
    } else {
        xa_dw_collect_inl_callees(kids, seen, acc)
    }
}

/// Collect all distinct callee names referenced by inline span nodes `nodes`.
pub fn xa_dw_collect_inl_callees(nodes: Val, seen: Val, acc: Val) -> Val {
    if nodes.is_none() {
        cons(seen, acc)
    } else {
        let nd = head(nodes);
        let nm = al_at(nd, 0);
        let s1 = (if seen.contains_key(nm) { seen } else { map_put(seen, nm, true) });
        let a1 = (if seen.contains_key(nm) { acc } else { cons(nm, acc) });
        let kr = xa_dw_collect_inl_callees_kids(al_at(nd, 5), s1, a1);
        xa_dw_collect_inl_callees(tail(nodes), head(kr), tail(kr))
    }
}

/// Collect all distinct callee names across all functions in `inl-spans` (`fn-start -> node-list`).
pub fn xa_dw_all_inl_callees(ks: Val, inl_spans: Val, seen: Val, acc: Val) -> Val {
    if ks.is_none() {
        reverse(acc)
    } else {
        let r = xa_dw_collect_inl_callees(inl_spans.get(head(ks)), seen, acc);
        xa_dw_all_inl_callees(tail(ks), inl_spans, head(r), tail(r))
    }
}

/// Emit abstract `DW_TAG_subprogram` DIEs (abbrev 10, `DW_INL_inlined`) for `callees` starting at CU offset `off`
/// (section offset `pos`): returns `#(bytes callee-name->cu-offset-map st1 rels1)`.
pub fn xa_dw_abstract_subs_st(callees: Val, lmap: Val, off: Val, pos: Val, st: Val, elf_rel: Val, rels: Val, parts: Val, m: Val) -> Val {
    if callees.is_none() {
        vec![xa_dw_join(reverse(parts)), m, st, rels]
    } else {
        let nm = head(callees);
        let fl = (if mapp(lmap) { xa_dw_get2(lmap, nm, xa_dw_line_key(nm)) } else { None });
        let file = (if pairp(fl) { head(fl) } else { 1 });
        let line = (if pairp(fl) { tail(fl) } else { 1 });
        let sr = xa_dw_strtab_add(nm, st);
        let die = xa_dw_join(vec![xa_dw_u8(10), xa_dw_u32(head(sr)), xa_dw_uleb(file), xa_dw_uleb(line), xa_dw_u8(1)]);
        let r1 = if al_truthy(&(elf_rel)) {
            cons(vec![al_wrap((pos + 1)), 10, sym("str"), head(sr)], rels)
        } else {
            rels
        };
        let dlen = die.len();
        xa_dw_abstract_subs_st(tail(callees), lmap, al_wrap((off + dlen)), al_wrap((pos + dlen)), tail(sr), elf_rel, r1, cons(die, parts), map_put(m, nm, off))
    }
}

/// Resolve a parameter entry `(list name loc-off ty-key)` or legacy `(name . loc-off)` into its CU type offset.
pub fn xa_dw_param_ty(p: Val, ty_map: Val) -> Val {
    let tk = (if (pairp(tail(p)) && pairp(tail(tail(p)))) { nth(2, p) } else { "val" });
    let hit = ty_map.get(tk);
    if numberp(hit) {
        hit
    } else {
        ty_map.get("val")
    }
}

/// Extract the optional `.debug_loc` offset from a parameter entry `(list name loc-off ty-key)` or `(name . loc-off)`.
pub fn xa_dw_param_loc(p: Val) -> Val {
    if pairp(tail(p)) {
        nth(1, p)
    } else {
        tail(p)
    }
}

/// DIEs of parameter entries `ps`, threading `.debug_str` builder `st`; returns `(bytes . st1)`.
pub fn xa_dw_param_dies(ps: Val, ty_map: Val, st: Val, acc: Val) -> Val {
    if ps.is_none() {
        cons(xa_dw_join(reverse(acc)), st)
    } else {
        let p = head(ps);
        let sr = xa_dw_strtab_add(head(p), st);
        let ty = xa_dw_param_ty(p, ty_map);
        let lo = xa_dw_param_loc(p);
        xa_dw_param_dies(tail(ps), ty_map, tail(sr), cons(
            if lo.is_none() {
                xa_dw_join(vec![xa_dw_u8(6), xa_dw_u32(head(sr)), xa_dw_u32(ty)])
            } else {
                xa_dw_join(vec![xa_dw_u8(5), xa_dw_u32(head(sr)), xa_dw_u32(ty), xa_dw_u32(lo)])
            },
            acc
        ))
    }
}

/// DIEs of local variable entries `vs`, wrapping shadowed inner bindings in `DW_TAG_lexical_block` (abbrev 13),
/// threading `.debug_str` builder `st`; returns `(bytes . st1)`.
pub fn xa_dw_var_dies(vs: Val, ty_map: Val, st: Val, acc: Val) -> Val {
    if vs.is_none() {
        cons(xa_dw_join(reverse(acc)), st)
    } else {
        let v = head(vs);
        let sr = xa_dw_strtab_add(al_at(v, 0), st);
        let ty0 = ty_map.get(al_at(v, 3));
        let ty = (if numberp(ty0) { ty0 } else { ty_map.get("val") });
        let file = (if (al_at(v, 1) > 0) { al_at(v, 1) } else { 1 });
        let line = (if (al_at(v, 2) > 0) { al_at(v, 2) } else { 1 });
        let expr = al_at(v, 5);
        let vdie = if stringp(expr) {
            xa_dw_join(vec![
                xa_dw_u8(9),
                xa_dw_u32(head(sr)),
                xa_dw_uleb(file),
                xa_dw_uleb(line),
                xa_dw_u32(ty),
                xa_dw_uleb(expr.len()),
                expr
            ])
        } else {
            xa_dw_join(vec![
                xa_dw_u8(8),
                xa_dw_u32(head(sr)),
                xa_dw_uleb(file),
                xa_dw_uleb(line),
                xa_dw_u32(ty),
                xa_dw_u32(al_at(v, 4))
            ])
        };
        let die = if ((v.len() > 8) && al_truthy(&(al_at(v, 6)))) {
            xa_dw_join(vec![
                xa_dw_u8(13),
                xa_dw_u64(al_at(v, 7)),
                xa_dw_u32(al_wrap((al_at(v, 8) - al_at(v, 7)))),
                vdie,
                xa_dw_u8(0)
            ])
        } else {
            vdie
        };
        xa_dw_var_dies(tail(vs), ty_map, tail(sr), cons(die, acc))
    }
}

/// Mutual helper for nested `DW_TAG_inlined_subroutine` children.
pub fn xa_dw_inl_dies_kids(kids: Val, abs_map: Val) -> Val {
    xa_dw_inl_dies(kids, abs_map, None)
}

/// DIEs of `DW_TAG_inlined_subroutine` nodes `#(callee call-file call-line lo hi kids)`.
pub fn xa_dw_inl_dies(nodes: Val, abs_map: Val, acc: Val) -> Val {
    if nodes.is_none() {
        xa_dw_join(reverse(acc))
    } else {
        let nd = head(nodes);
        let aoff = abs_map.get(al_at(nd, 0));
        let kids = al_at(nd, 5);
        let cf = (if (al_at(nd, 1) > 0) { al_at(nd, 1) } else { 1 });
        let cl = (if (al_at(nd, 2) > 0) { al_at(nd, 2) } else { 1 });
        let lo = al_at(nd, 3);
        let hi = al_at(nd, 4);
        if ((!numberp(aoff)) || (lo >= hi)) {
            xa_dw_inl_dies(tail(nodes), abs_map, acc)
        } else {
            xa_dw_inl_dies(tail(nodes), abs_map, cons(
                if kids.is_none() {
                    xa_dw_join(vec![
                        xa_dw_u8(11),
                        xa_dw_u32(aoff),
                        xa_dw_u64(lo),
                        xa_dw_u32(al_wrap((hi - lo))),
                        xa_dw_uleb(cf),
                        xa_dw_uleb(cl)
                    ])
                } else {
                    xa_dw_join(vec![
                        xa_dw_u8(12),
                        xa_dw_u32(aoff),
                        xa_dw_u64(lo),
                        xa_dw_u32(al_wrap((hi - lo))),
                        xa_dw_uleb(cf),
                        xa_dw_uleb(cl),
                        xa_dw_inl_dies_kids(kids, abs_map),
                        xa_dw_u8(0)
                    ])
                },
                acc
            ))
        }
    }
}

/// DIE bytes of one function record without children, threading `.debug_str` builder `st`; returns `(bytes . st1)`.
pub fn xa_dw_subprogram_die(f: Val, st: Val) -> Val {
    let sr = xa_dw_strtab_add(al_at(f, 2), st);
    cons(
        if (al_at(f, 5) > 0) {
            xa_dw_join(vec![
                xa_dw_u8(2),
                xa_dw_u32(head(sr)),
                xa_dw_uleb(al_at(f, 4)),
                xa_dw_uleb(al_at(f, 5)),
                xa_dw_u64(al_at(f, 0)),
                xa_dw_u32(al_wrap((al_at(f, 1) - al_at(f, 0))))
            ])
        } else {
            xa_dw_join(vec![
                xa_dw_u8(3),
                xa_dw_u32(head(sr)),
                xa_dw_u64(al_at(f, 0)),
                xa_dw_u32(al_wrap((al_at(f, 1) - al_at(f, 0))))
            ])
        },
        tail(sr)
    )
}

/// Collect top-level `(lo . hi)` PC intervals of inline nodes `inls`.
pub fn xa_dw_inl_ranges(inls: Val, acc: Val) -> Val {
    if inls.is_none() {
        acc
    } else {
        let nd = head(inls);
        xa_dw_inl_ranges(tail(inls), cons(cons(al_at(nd, 3), al_at(nd, 4)), acc))
    }
}

/// True when `[s, e)` overlaps any `(lo . hi)` interval in `rs`.
pub fn xa_dw_range_overlaps_p(s: Val, e: Val, rs: Val) -> Val {
    if rs.is_none() {
        None
    } else if ((s < tail(head(rs))) && (e > head(head(rs)))) {
        true
    } else {
        xa_dw_range_overlaps_p(s, e, tail(rs))
    }
}

/// Clear `block-p` on any shadowed local variable whose `[saddr, eaddr)` overlaps an inline range or an earlier
/// lexical block in the same subprogram so sibling DWARF scope ranges are strictly disjoint.
pub fn xa_dw_filter_var_blocks(vs: Val, used: Val, acc: Val) -> Val {
    if vs.is_none() {
        reverse(acc)
    } else {
        let v = head(vs);
        if ((v.len() > 8) && al_truthy(&(al_at(v, 6)))) {
            let s = al_at(v, 7);
            let e = al_at(v, 8);
            if al_truthy(&(xa_dw_range_overlaps_p(s, e, used))) {
                xa_dw_filter_var_blocks(tail(vs), used, cons(
                    vec![al_at(v, 0), al_at(v, 1), al_at(v, 2), al_at(v, 3), al_at(v, 4), al_at(v, 5), None, s, e],
                    acc
                ))
            } else {
                xa_dw_filter_var_blocks(tail(vs), cons(cons(s, e), used), cons(v, acc))
            }
        } else {
            xa_dw_filter_var_blocks(tail(vs), used, cons(v, acc))
        }
    }
}

/// DIE of a function record with children (`ps`, `vs`, `inls`), threading `.debug_str` builder `st`: `(bytes . st1)`.
pub fn xa_dw_subprogram_die_kids(f: Val, ps: Val, vs: Val, inls: Val, ty_map: Val, abs_map: Val, st: Val) -> Val {
    let vs1 = if vs.is_none() {
        None
    } else {
        xa_dw_filter_var_blocks(vs, xa_dw_inl_ranges(inls, None), None)
    };
    let sr = xa_dw_strtab_add(al_at(f, 2), st);
    let pr = (if ps.is_none() { cons("", tail(sr)) } else { xa_dw_param_dies(ps, ty_map, tail(sr), None) });
    let vr = (if vs1.is_none() { cons("", tail(pr)) } else { xa_dw_var_dies(vs1, ty_map, tail(pr), None) });
    cons(
        xa_dw_join(vec![
            xa_dw_u8(4),
            xa_dw_u32(head(sr)),
            xa_dw_uleb(al_at(f, 4)),
            xa_dw_uleb(al_at(f, 5)),
            xa_dw_u64(al_at(f, 0)),
            xa_dw_u32(al_wrap((al_at(f, 1) - al_at(f, 0)))),
            xa_dw_u8(1),
            xa_dw_u8(156),
            head(pr),
            head(vr),
            (if inls.is_none() { "" } else { xa_dw_inl_dies(inls, abs_map, None) }),
            xa_dw_u8(0)
        ]),
        tail(vr)
    )
}

/// DIE byte strings of the function records, threading `.debug_str` builder `st`: `(bytes-list . st1)`.
pub fn xa_dw_subprogram_dies(fs: Val, pm: Val, vm: Val, inlm: Val, ty_map: Val, abs_map: Val, st: Val, acc: Val) -> Val {
    if fs.is_none() {
        cons(reverse(acc), st)
    } else {
        let f = head(fs);
        let has_line = (al_at(f, 5) > 0);
        let ps = (if (al_truthy(&(has_line)) && mapp(pm)) { pm.get(al_at(f, 0)) } else { None });
        let vs = (if (al_truthy(&(has_line)) && mapp(vm)) { vm.get(al_at(f, 0)) } else { None });
        let inls = (if (al_truthy(&(has_line)) && mapp(inlm)) { inlm.get(al_at(f, 0)) } else { None });
        let r = if (ps.is_none() && vs.is_none() && inls.is_none()) {
            xa_dw_subprogram_die(f, st)
        } else {
            xa_dw_subprogram_die_kids(f, ps, vs, inls, ty_map, abs_map, st)
        };
        xa_dw_subprogram_dies(tail(fs), pm, vm, inlm, ty_map, abs_map, tail(r), cons(head(r), acc))
    }
}

/// One compile unit of `.debug_info` threading `.debug_str` builder `st`: returns `(bytes . st1)`.
/// `extra` is `#(pm vm inlm lmap loc-bytes structs)` (or nil for runtime CU).
pub fn xa_dw_cu_info(fs: Val, name: Val, comp_dir: Val, ranges_off: Val, line_off: Val, extra: Val, st: Val) -> Val {
    let sp0 = xa_dw_strtab_add(xa_dw_producer(), st);
    let sp1 = xa_dw_strtab_add(name, tail(sp0));
    let sp2 = xa_dw_strtab_add(comp_dir, tail(sp1));
    let cu = xa_dw_join(vec![
        xa_dw_u8(1),
        xa_dw_u32(head(sp0)),
        xa_dw_u16(xa_dw_lang()),
        xa_dw_u32(head(sp1)),
        xa_dw_u32(head(sp2)),
        xa_dw_u64(0),
        xa_dw_u32(ranges_off),
        xa_dw_u32(line_off)
    ]);
    let pm = (if vecp(extra) { al_at(extra, 0) } else { None });
    let vm = (if vecp(extra) { al_at(extra, 1) } else { None });
    let inlm = (if vecp(extra) { al_at(extra, 2) } else { None });
    let lmap = (if vecp(extra) { al_at(extra, 3) } else { None });
    let structs = (if (vecp(extra) && (extra.len() > 5)) { al_at(extra, 5) } else { None });
    let off0 = al_wrap((11 + cu.len()));
    let need_bt = ((!structs.is_none()) || ((mapp(pm) && (pm.len() > 0)) || (mapp(vm) && (vm.len() > 0))));
    let bt = if al_truthy(&(need_bt)) {
        xa_dw_base_types_st(off0, 0, tail(sp2), None, None)
    } else {
        vec!["", HashMap::new(), tail(sp2), None]
    };
    let off1 = al_wrap((off0 + (al_at(bt, 0)).len()));
    let st_ty = if structs.is_none() {
        vec!["", al_at(bt, 1), al_at(bt, 2), None]
    } else {
        xa_dw_struct_types_st(structs, al_at(bt, 1), off1, 0, 8, al_at(bt, 2), None, None, None)
    };
    let off2 = al_wrap((off1 + (al_at(st_ty, 0)).len()));
    let callees = if (mapp(inlm) && (inlm.len() > 0)) {
        xa_dw_all_inl_callees(xa_dwc_isort(map_keys(inlm)), inlm, HashMap::new(), None)
    } else {
        None
    };
    let ab = if callees.is_none() {
        vec!["", HashMap::new(), al_at(st_ty, 2), None]
    } else {
        xa_dw_abstract_subs_st(callees, lmap, off2, 0, al_at(st_ty, 2), None, None, None, HashMap::new())
    };
    let sr = xa_dw_subprogram_dies(fs, pm, vm, inlm, al_at(st_ty, 1), al_at(ab, 1), al_at(ab, 2), None);
    let body = xa_dw_join(cons(
        cu,
        cons(al_at(bt, 0), cons(al_at(st_ty, 0), cons(al_at(ab, 0), append(head(sr), vec![xa_dw_u8(0)]))))
    ));
    let hdr = xa_dw_join(vec![xa_dw_u16(4), xa_dw_u32(0), xa_dw_u8(8)]);
    cons(xa_dw_join(vec![xa_dw_u32(al_wrap((hdr.len() + body.len()))), hdr, body]), tail(sr))
}

/// Maximal contiguous runs `(start . end)` of the records `fs` (ascending), keeping only those passing `keep`
/// (0 = all, 1 = with a known line).
pub fn xa_dw_runs(fs: Val, keep: Val, cur: Val, acc: Val) -> Val {
    if fs.is_none() {
        reverse((if cur.is_none() { acc } else { cons(cur, acc) }))
    } else if ((keep == 1) && (al_at(head(fs), 5) == 0)) {
        xa_dw_runs(tail(fs), keep, None, (if cur.is_none() { acc } else { cons(cur, acc) }))
    } else if (pairp(cur) && (tail(cur) == al_at(head(fs), 0))) {
        xa_dw_runs(tail(fs), keep, cons(head(cur), al_at(head(fs), 1)), acc)
    } else {
        xa_dw_runs(tail(fs), keep, cons(al_at(head(fs), 0), al_at(head(fs), 1)), (if cur.is_none() { acc } else { cons(cur, acc) }))
    }
}

/// One `.debug_ranges` list: the CU's address ranges (absolute, base 0) and the end-of-list entry.
pub fn xa_dw_ranges(runs: Val, acc: Val) -> Val {
    if runs.is_none() {
        xa_dw_join(reverse(cons(xa_dw_u64(0), cons(xa_dw_u64(0), acc))))
    } else {
        xa_dw_ranges(tail(runs), cons(xa_dw_u64(tail(head(runs))), cons(xa_dw_u64(head(head(runs))), acc)))
    }
}

/// One `.debug_aranges` set for the CU at `.debug_info` offset `cu-off` (header padded to 16 bytes), its
/// `(address, length)` tuples and the terminator.
pub fn xa_dw_aranges(runs: Val, cu_off: Val) -> Val {
    let tuples = xa_dw_aranges_tuples(runs, None);
    let body = xa_dw_join(vec![
        xa_dw_u16(2),
        xa_dw_u32(cu_off),
        xa_dw_u8(8),
        xa_dw_u8(0),
        xa_dw_u32(0),
        tuples,
        xa_dw_u64(0),
        xa_dw_u64(0)
    ]);
    concat(xa_dw_u32(body.len()), body)
}

/// `(address, length)` tuple bytes of the runs.
pub fn xa_dw_aranges_tuples(runs: Val, acc: Val) -> Val {
    if runs.is_none() {
        xa_dw_join(reverse(acc))
    } else {
        xa_dw_aranges_tuples(tail(runs), cons(
            concat(xa_dw_u64(head(head(runs))), xa_dw_u64(al_wrap((tail(head(runs)) - head(head(runs)))))),
            acc
        ))
    }
}

/// Bytes closing the current line sequence `st` (`(addr file line end)`): advance to its end, end_sequence.
pub fn xa_dw_line_close(st: Val) -> Val {
    xa_dw_join(vec![
        xa_dw_u8(2),
        xa_dw_uleb(al_wrap((nth(3, st) - head(st)))),
        xa_dw_u8(0),
        xa_dw_uleb(1),
        xa_dw_u8(1)
    ])
}

/// Bytes of a row at `addr` for `file`:`line` given the open sequence `st` (nil to start one there).
pub fn xa_dw_line_row_at(addr: Val, file: Val, line: Val, st: Val) -> Val {
    let file0 = (if st.is_none() { 1 } else { nth(1, st) });
    let line0 = (if st.is_none() { 1 } else { nth(2, st) });
    xa_dw_join(vec![
        if st.is_none() {
            xa_dw_join(vec![xa_dw_u8(0), xa_dw_uleb(9), xa_dw_u8(2), xa_dw_u64(addr)])
        } else {
            concat(xa_dw_u8(2), xa_dw_uleb(al_wrap((addr - head(st)))))
        },
        (if (file0 == file) { "" } else { concat(xa_dw_u8(4), xa_dw_uleb(file)) }),
        (if (line0 == line) { "" } else { concat(xa_dw_u8(3), xa_dw_sleb(al_wrap((line - line0)))) }),
        xa_dw_u8(1)
    ])
}

/// Bytes of the row for record `f` given the open sequence `st` (nil to start one at `f`).
pub fn xa_dw_line_row(f: Val, st: Val) -> Val {
    xa_dw_line_row_at(al_at(f, 0), al_at(f, 4), al_at(f, 5), st)
}

/// Statement rows `ss` (ascending `(addr . src)`) from the first one at or after `lo`.
pub fn xa_dw_rows_from(ss: Val, lo: Val) -> Val {
    if (pairp(ss) && (head(head(ss)) < lo)) {
        xa_dw_rows_from(tail(ss), lo)
    } else {
        ss
    }
}

/// Emit the statement rows of `ss` below `end` into the open sequence `st` (one row wherever the position moves to
/// another line); returns `(remaining-rows st acc)`.
pub fn xa_dw_stmt_rows(ss: Val, end: Val, st: Val, acc: Val) -> Val {
    if (ss.is_none() || (head(head(ss)) >= end)) {
        vec![ss, st, acc]
    } else {
        let a = head(head(ss));
        let file = xa_dws_src_file(tail(head(ss)));
        let line = xa_dws_src_line(tail(head(ss)));
        if ((a <= head(st)) || ((file == nth(1, st)) && (line == nth(2, st)))) {
            xa_dw_stmt_rows(tail(ss), end, st, acc)
        } else {
            xa_dw_stmt_rows(tail(ss), end, vec![a, file, line, nth(3, st)], cons(xa_dw_line_row_at(a, file, line, st), acc))
        }
    }
}

/// Line-program rows for the records `fs` (ascending) and statement rows `ss`: one sequence per contiguous run of
/// records with a known line, each record's definition row followed by its statement rows. `st` is nil outside a
/// sequence, else `(addr file line end)`; returns the reversed list of byte strings.
pub fn xa_dw_line_rows(fs: Val, ss: Val, st: Val, acc: Val) -> Val {
    if (fs.is_none() && st.is_none()) {
        acc
    } else if (fs.is_none() ||
        (al_at(head(fs), 5) == 0) ||
        (pairp(st) && (!(nth(3, st) == al_at(head(fs), 0))))) {
        if st.is_none() {
            xa_dw_line_rows(tail(fs), ss, None, acc)
        } else {
            xa_dw_line_rows(fs, ss, None, cons(xa_dw_line_close(st), acc))
        }
    } else {
        let f = head(fs);
        let st1 = vec![al_at(f, 0), al_at(f, 4), al_at(f, 5), al_at(f, 1)];
        let r = xa_dw_stmt_rows(xa_dw_rows_from(ss, al_wrap((al_at(f, 0) + 1))), al_at(f, 1), st1, cons(xa_dw_line_row(f, st), acc));
        xa_dw_line_rows(tail(fs), head(r), head(tail(r)), nth(2, r))
    }
}

/// File-name entries of a line-program header (directory 0 = the compilation directory).
pub fn xa_dw_line_files(paths: Val, acc: Val) -> Val {
    if paths.is_none() {
        xa_dw_join(reverse(cons(xa_dw_u8(0), acc)))
    } else {
        xa_dw_line_files(tail(paths), cons(xa_dw_join(vec![xa_dw_cstr(head(paths)), xa_dw_uleb(0), xa_dw_uleb(0), xa_dw_uleb(0)]), acc))
    }
}

/// One `.debug_line` program (version 4): header with line base -5, line range 14, opcode base 13, no include
/// directories and the source files `paths`, then the rows of `fs` and the statement rows `ss`.
pub fn xa_dw_line(fs: Val, paths: Val, ss: Val) -> Val {
    let fixed = xa_dwc_bytes(reverse(vec![1, 1, 1, 251, 14, 13, 0, 1, 1, 1, 1, 0, 0, 0, 1, 0, 0, 1, 0]));
    let hrest = concat(fixed, xa_dw_line_files(paths, None));
    let prog = xa_dw_join(reverse(xa_dw_line_rows(fs, ss, None, None)));
    let after_len = xa_dw_join(vec![xa_dw_u16(4), xa_dw_u32(hrest.len()), hrest, prog]);
    concat(xa_dw_u32(after_len.len()), after_len)
}

/// The DWARF sections for the program CU (records `ufs`, statement rows `uss`, extra `#(pm vm inlm lmap loc-bytes structs)`
/// or nil, displayed sources `usrcs`, directory `comp-dir`) and the runtime CU (records `rfs`, displayed sources
/// `rsrcs`, directory `rt-comp-dir`): `#(info line ranges aranges loc str)`.
pub fn xa_dw_debug_sections(ufs: Val, uss: Val, uext: Val, usrcs: Val, rfs: Val, rsrcs: Val, comp_dir: Val, rt_comp_dir: Val) -> Val {
    let l1 = xa_dw_line(ufs, usrcs, uss);
    let l2 = xa_dw_line(rfs, rsrcs, None);
    let u_runs = xa_dw_runs(ufs, 0, None, None);
    let r_runs = xa_dw_runs(rfs, 0, None, None);
    let rg1 = xa_dw_ranges(u_runs, None);
    let i1r = xa_dw_cu_info(ufs, (if usrcs.is_none() { "<unknown>" } else { head(usrcs) }), comp_dir, 0, 0, uext, xa_dw_strtab_new());
    let i1 = head(i1r);
    let i2r = xa_dw_cu_info(rfs, "<alien-runtime>", rt_comp_dir, rg1.len(), l1.len(), None, tail(i1r));
    let i2 = head(i2r);
    vec![
        concat(i1, i2),
        concat(l1, l2),
        concat(rg1, xa_dw_ranges(r_runs, None)),
        concat(xa_dw_aranges(u_runs, 0), xa_dw_aranges(r_runs, i1.len())),
        (if vecp(uext) { al_at(uext, 4) } else { "" }),
        xa_dw_strtab_bytes(tail(i2r))
    ]
}

/// Section record constructor.
pub fn xa_dw_sec(name: Val, type_: Val, flags: Val, addr: Val, off: Val, size: Val, link: Val, info: Val, align: Val, entsize: Val, data: Val) -> Val {
    vec![name, type_, flags, addr, off, size, link, info, align, entsize, data]
}

/// `.shstrtab` bytes and the name offset of each section, in order: `(bytes . offsets)`.
pub fn xa_dw_shstrtab(secs: Val, pos: Val, parts: Val, offs: Val) -> Val {
    if secs.is_none() {
        cons(xa_dw_join(reverse(parts)), reverse(offs))
    } else {
        let nm = xa_dw_cstr(al_at(head(secs), 0));
        xa_dw_shstrtab(tail(secs), al_wrap((pos + nm.len())), cons(nm, parts), cons(pos, offs))
    }
}

/// One 64-byte section header.
pub fn xa_dw_shdr(sec: Val, name_off: Val) -> Val {
    xa_dw_join(vec![
        xa_dw_u32(name_off),
        xa_dw_u32(al_at(sec, 1)),
        xa_dw_u64(al_at(sec, 2)),
        xa_dw_u64(al_at(sec, 3)),
        xa_dw_u64(al_at(sec, 4)),
        xa_dw_u64(al_at(sec, 5)),
        xa_dw_u32(al_at(sec, 6)),
        xa_dw_u32(al_at(sec, 7)),
        xa_dw_u64(al_at(sec, 8)),
        xa_dw_u64(al_at(sec, 9))
    ])
}

/// Place the data of appended sections from file offset `pos`: returns `(blob . placed-secs)` where blob is the
/// padded bytes to append and every appended section has its final offset and size.
pub fn xa_dw_place(secs: Val, pos: Val, parts: Val, acc: Val) -> Val {
    if secs.is_none() {
        cons(xa_dw_join(reverse(parts)), reverse(acc))
    } else {
        let s = head(secs);
        if (al_at(s, 10)).is_none() {
            xa_dw_place(tail(secs), pos, parts, cons(s, acc))
        } else {
            let pad = xa_dw_pad(pos, al_at(s, 8));
            let off = al_wrap((pos + pad.len()));
            let d = al_at(s, 10);
            xa_dw_place(tail(secs), al_wrap((off + d.len())), cons(d, cons(pad, parts)), cons(
                xa_dw_sec(al_at(s, 0), al_at(s, 1), al_at(s, 2), al_at(s, 3), off, d.len(), al_at(s, 6), al_at(s, 7), al_at(s, 8), al_at(s, 9), None),
                acc
            ))
        }
    }
}

/// Section header table bytes for placed sections with their `.shstrtab` name offsets.
pub fn xa_dw_shdrs(secs: Val, offs: Val, acc: Val) -> Val {
    if secs.is_none() {
        xa_dw_join(reverse(acc))
    } else {
        xa_dw_shdrs(tail(secs), tail(offs), cons(xa_dw_shdr(head(secs), head(offs)), acc))
    }
}

/// `.symtab` and `.strtab` for local function symbols `(name addr size)` in section `shndx`: `(symtab . strtab)`.
pub fn xa_dw_symtab(syms: Val, shndx: Val, pos: Val, sparts: Val, nparts: Val) -> Val {
    if syms.is_none() {
        cons(xa_dw_join(reverse(sparts)), xa_dw_join(reverse(nparts)))
    } else {
        let s = head(syms);
        let nm = xa_dw_cstr(nth(0, s));
        let ent = xa_dw_join(vec![
            xa_dw_u32(pos),
            xa_dw_u8(2),
            xa_dw_u8(0),
            xa_dw_u16(shndx),
            xa_dw_u64(nth(1, s)),
            xa_dw_u64(nth(2, s))
        ]);
        xa_dw_symtab(tail(syms), shndx, al_wrap((pos + nm.len())), cons(ent, sparts), cons(nm, nparts))
    }
}

/// Function symbols of the records: one per label (aliases share an address), user functions named by source name.
pub fn xa_dw_fn_syms(fs: Val, acc: Val) -> Val {
    if fs.is_none() {
        reverse(acc)
    } else {
        let f = head(fs);
        xa_dw_fn_syms(tail(fs), if al_truthy(&(al_at(f, 3))) {
            cons(vec![al_at(f, 2), al_at(f, 0), al_wrap((al_at(f, 1) - al_at(f, 0)))], acc)
        } else {
            xa_dw_label_syms(al_at(f, 7), al_at(f, 0), al_wrap((al_at(f, 1) - al_at(f, 0))), acc)
        })
    }
}

/// One symbol per label of a non-user function.
pub fn xa_dw_label_syms(lbls: Val, addr: Val, size: Val, acc: Val) -> Val {
    if lbls.is_none() {
        acc
    } else {
        xa_dw_label_syms(tail(lbls), addr, size, cons(vec![head(lbls), addr, size], acc))
    }
}

/// Patch the section-table fields of the ELF header of `img` (e_shoff, e_shentsize 64, e_shnum, e_shstrndx).
pub fn xa_dw_patch_ehdr(img: Val, shoff: Val, shnum: Val, shstrndx: Val) -> Val {
    xa_dw_join(vec![
        (&img[0..40] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
        xa_dw_u64(shoff),
        (&img[48..58] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
        xa_dw_u16(64),
        xa_dw_u16(shnum),
        xa_dw_u16(shstrndx),
        (&img[64..img.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    ])
}

/// Append the sections to the image: lay out the appended data after the last image byte, the section header table
/// after it (8-aligned), and patch the ELF header to point at the table. The last section must be `.shstrtab`.
pub fn xa_dw_assemble(img: Val, secs0: Val) -> Val {
    let names = xa_dw_shstrtab(secs0, 0, None, None);
    let secs1 = append(xa_dw_butlast(secs0, None), vec![xa_dw_set_data(xa_dw_last(secs0), head(names))]);
    let pl = xa_dw_place(secs1, img.len(), None, None);
    let endpos = al_wrap((img.len() + head(pl).len()));
    let pad = xa_dw_pad(endpos, 8);
    let shoff = al_wrap((endpos + pad.len()));
    let table = xa_dw_shdrs(tail(pl), tail(names), None);
    xa_dw_join(vec![xa_dw_patch_ehdr(img, shoff, secs1.len(), al_wrap((secs1.len() - 1))), head(pl), pad, table])
}

/// All but the last element of a list.
pub fn xa_dw_butlast(xs: Val, acc: Val) -> Val {
    if (xs.is_none() || tail(xs).is_none()) {
        reverse(acc)
    } else {
        xa_dw_butlast(tail(xs), cons(head(xs), acc))
    }
}

/// Last element of a non-empty list.
pub fn xa_dw_last(xs: Val) -> Val {
    if tail(xs).is_none() {
        head(xs)
    } else {
        xa_dw_last(tail(xs))
    }
}

/// Copy of a section record with new appended data.
pub fn xa_dw_set_data(s: Val, d: Val) -> Val {
    xa_dw_sec(al_at(s, 0), al_at(s, 1), al_at(s, 2), al_at(s, 3), al_at(s, 4), al_at(s, 5), al_at(s, 6), al_at(s, 7), al_at(s, 8), al_at(s, 9), d)
}

/// Bytes of one packed scalar chunk: a raw string, a negative zero run, or a word whose top byte holds its length.
pub fn xa_dw_word_str(ch: Val) -> Val {
    if stringp(ch) {
        ch
    } else if (ch < 0) {
        xa_dw_zeros(al_wrap((0 - ch)))
    } else {
        let n = (ch >> 56);
        (&(bytes_u64((ch & 72057594037927935)))[0..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    }
}

/// Bytes of a parallel-chunk vector: its packed words with the patched relocation words spliced in index order.
pub fn xa_dw_pvec_str(pv: Val, plen: Val, rv: Val, rlen: Val, pi: Val, ri: Val, acc: Val) -> Val {
    if (pi >= plen) {
        xa_dw_join(reverse(acc))
    } else {
        let hit = ((ri < rlen) && (pi == al_vec_ref(rv, ri)));
        let w = (if al_truthy(&(hit)) { al_vec_ref(rv, al_wrap((ri + 1))) } else { al_vec_ref(pv, pi) });
        xa_dw_pvec_str(pv, plen, rv, rlen, al_wrap((pi + 1)), (if al_truthy(&(hit)) { al_wrap((ri + 2)) } else { ri }), cons(xa_dw_word_str(w), acc))
    }
}

/// Bytes of any chunk form of the packed ELF writer.
pub fn xa_dw_chunk_str(ch: Val) -> Val {
    if vecp(ch) {
        xa_dw_pvec_str(al_at(ch, 0), (al_at(ch, 0)).len(), al_at(ch, 1), (al_at(ch, 1)).len(), 0, 0, None)
    } else {
        xa_dw_word_str(ch)
    }
}

/// Flatten a forward chunk list in blocks of 1024 chunks, so no list ever holds one string per image byte.
pub fn xa_dw_flatten(chunks: Val, blk: Val, nblk: Val, done: Val) -> Val {
    if chunks.is_none() {
        xa_dw_join(reverse((if blk.is_none() { done } else { cons(xa_dw_join(reverse(blk)), done) })))
    } else if (nblk >= 1024) {
        xa_dw_flatten(chunks, None, 0, cons(xa_dw_join(reverse(blk)), done))
    } else {
        xa_dw_flatten(tail(chunks), cons(xa_dw_chunk_str(head(chunks)), blk), al_wrap((nblk + 1)), done)
    }
}

/// ELF finisher of every M4b x86-64 codegen path: an ordinary build gets `xa-stream-finish-elf-opts` unchanged; a
/// module flagged `:dbg` gets `#(xa-dwarf-capture layout funs ftypes dbg-ctx)` instead, carrying the finisher's
/// layout, function table, type table, and `:dbg` metadata up to `xa-compile-air-m4b-elf-dbg`.
pub fn xa_dwarf_finish_elf(cmod: Val, sst: Val, rtdata: Val, udata: Val, note_desc: Val) -> Val {
    if xa_cmod_xcmdbg(cmod).is_none() {
        xa_stream_finish_elf_opts(sst, rtdata, udata, 0, note_desc)
    } else {
        vec![
            sym("xa-dwarf-capture"),
            xa_stream_finish_elf_parts(sst, rtdata, udata, 0, note_desc),
            xa_cmod_xcmfuns(cmod),
            {
                let tt = xa_cmod_typtbl(cmod);
                if pairp(tt) {
                    head(tt)
                } else {
                    None
                }
            },
            xa_cmod_xcmdbg(cmod)
        ]
    }
}

/// The user-code records (`want` t) or the other records (`want` nil), in order.
pub fn xa_dw_filter_user(fs: Val, want: Val, acc: Val) -> Val {
    if fs.is_none() {
        reverse(acc)
    } else {
        xa_dw_filter_user(tail(fs), want, (if al_eq(al_eq(al_at(head(fs), 3), true), want) { cons(head(fs), acc) } else { acc }))
    }
}

/// `(code-offset length seed-kind)` CFI inputs of the records, offsets relative to the code start `lo`.
pub fn xa_dw_cfi_funcs(fs: Val, lo: Val, acc: Val) -> Val {
    if fs.is_none() {
        reverse(acc)
    } else {
        let f = head(fs);
        xa_dw_cfi_funcs(tail(fs), lo, cons(vec![al_wrap((al_at(f, 0) - lo)), al_wrap((al_at(f, 1) - al_at(f, 0))), al_at(f, 6)], acc))
    }
}

/// True when `[off + p, off + p + 10)` of `s` is `push rbx; push rbp; push r12; push r13; push r14; push r15`.
pub fn xa_dw_x64_ffi_pro_p(s: Val, off: Val, fnlen: Val, p: Val) -> Val {
    (
        (al_wrap((p + 10)) <= fnlen) &&
        (
            (al_at(s, al_wrap((off + p))) == 83) &&
            (
                (al_at(s, al_wrap((off + al_wrap((p + 1))))) == 85) &&
                (
                    (al_at(s, al_wrap((off + al_wrap((p + 2))))) == 65) &&
                    (
                        (al_at(s, al_wrap((off + al_wrap((p + 3))))) == 84) &&
                        (
                            (al_at(s, al_wrap((off + al_wrap((p + 4))))) == 65) &&
                            (
                                (al_at(s, al_wrap((off + al_wrap((p + 5))))) == 85) &&
                                (
                                    (al_at(s, al_wrap((off + al_wrap((p + 6))))) == 65) &&
                                    (
                                        (al_at(s, al_wrap((off + al_wrap((p + 7))))) == 86) &&
                                        (
                                            (al_at(s, al_wrap((off + al_wrap((p + 8))))) == 65) &&
                                            (al_at(s, al_wrap((off + al_wrap((p + 9))))) == 87)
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

/// Find the offset of the x86-64 6-push C-ABI trampoline prologue in `evs`, or -1.
pub fn xa_dw_x64_ffi_find_pro(s: Val, off: Val, fnlen: Val, evs: Val) -> Val {
    if evs.is_none() {
        -1
    } else if al_truthy(&({
        let p = head(head(evs));
        if (xa_dwc_pk_kind(tail(head(evs))) == 1) {
            xa_dw_x64_ffi_pro_p(s, off, fnlen, p)
        } else {
            None
        }
    })) {
        head(head(evs))
    } else {
        xa_dw_x64_ffi_find_pro(s, off, fnlen, tail(evs))
    }
}

/// Bit (0..4) in the 5-bit C callee-saved mask for x86-64 hardware reg `r` (`rbx/r12..r15`), or -1.
pub fn xa_dw_x64_ffi_bit(r: Val) -> Val {
    if (r == 3) {
        1
    } else if (r == 12) {
        2
    } else if (r == 13) {
        4
    } else if (r == 14) {
        8
    } else if (r == 15) {
        16
    } else {
        0
    }
}

/// Merge two `(cfa-st . cmask)` states with the same strong/weak priority as `xa-dwc-merge`.
pub fn xa_dw_x64_ffi_merge(old: Val, new: Val) -> Val {
    if old.is_none() {
        new
    } else if new.is_none() {
        old
    } else {
        let ow = xa_dwc_st_weak_p(head(old));
        let nw = xa_dwc_st_weak_p(head(new));
        if (al_truthy(&(nw)) && (!al_truthy(&(ow)))) {
            old
        } else if (al_truthy(&(ow)) && (!al_truthy(&(nw)))) {
            new
        } else {
            cons(xa_dwc_merge(head(old), head(new)), (tail(old) & tail(new)))
        }
    }
}

/// Update fallback `body` state `(cfa-st . cmask)` for unreached catch-handler blocks.
pub fn xa_dw_x64_ffi_body(in_: Val, body: Val) -> Val {
    let c = head(in_);
    if (xa_dwc_st_fp(c) < 0) {
        body
    } else if ((!(tail(body) == 0)) && (tail(in_) == 0)) {
        body
    } else if (!al_truthy(&(xa_dwc_st_weak_p(c)))) {
        cons(xa_dwc_st_strip(c), tail(in_))
    } else if (xa_dwc_st_fp(head(body)) < 0) {
        cons(xa_dwc_st_strip(c), tail(in_))
    } else {
        body
    }
}

/// Emit `DW_CFA_offset` / `DW_CFA_restore` diffs between `prev-cm` and `cur-cm` for `rbx/r12..r15`.
pub fn xa_dw_x64_ffi_emit_cm(prev_cm: Val, cur_cm: Val, specs: Val, ops: Val) -> Val {
    if specs.is_none() {
        ops
    } else {
        let sp = head(specs);
        let b = nth(0, sp);
        let was = (!((prev_cm & b) == 0));
        let now = (!((cur_cm & b) == 0));
        let ops1 = (if al_eq(was, now) { ops } else { (if al_truthy(&(now)) { xa_dwc_uleb(nth(2, sp), cons((128 | nth(1, sp)), ops)) } else { cons((192 | nth(1, sp)), ops) }) });
        xa_dw_x64_ffi_emit_cm(prev_cm, cur_cm, tail(specs), ops1)
    }
}

/// Emit CFI rule + C callee-saved register changes from `(prev-r . prev-cm)` to `(cur-r . cur-cm)`.
pub fn xa_dw_x64_ffi_emit_rule(prev_r: Val, prev_cm: Val, cur_r: Val, cur_cm: Val, ops: Val) -> Val {
    let specs = vec![vec![1, 3, 2], vec![2, 12, 4], vec![4, 13, 5], vec![8, 14, 6], vec![16, 15, 7]];
    let cm2 = (if (cur_r == 0) { 0 } else { cur_cm });
    let o1 = (if (prev_r == cur_r) { ops } else { xa_dwc_emit_rule(prev_r, cur_r, ops, None, None) });
    xa_dw_x64_ffi_emit_cm(prev_cm, cm2, specs, o1)
}

/// Record a branch edge `(cfa . cmask)` into `pending` map: `(pending1 . changed-p)`.
pub fn xa_dw_x64_ffi_edge(pending: Val, ev: Val, fnlen: Val, p: Val, out: Val) -> Val {
    let tg = xa_dwc_ev_target(ev, fnlen, None);
    if (tg < 0) {
        cons(pending, None)
    } else {
        let ov = pending.get(tg);
        let nv = xa_dw_x64_ffi_merge(ov, out);
        if (ov == nv) {
            cons(pending, None)
        } else {
            cons(map_put(pending, tg, nv), (tg <= p))
        }
    }
}

/// One forward CFI sweep over an x86-64 C-ABI FFI wrapper: `#(ops pending changed)`.
pub fn xa_dw_x64_ffi_sweep(pts: Val, evs: Val, all: Val, pending: Val, fnlen: Val, pro: Val, cur: Val, prev_r: Val, prev_cm: Val, loc: Val, body: Val, changed: Val, ops: Val) -> Val {
    if pts.is_none() {
        vec![ops, pending, changed]
    } else {
        let p = head(pts);
        let in0 = xa_dw_x64_ffi_merge(cur, pending.get(p));
        let in_ = (if in0.is_none() { cons(xa_dwc_st_weak(head(body)), tail(body)) } else { in0 });
        let rule = xa_dwc_rule(head(in_));
        let cm = (if (rule == 0) { 0 } else { tail(in_) });
        let moved = ((!(rule == prev_r)) || (!(cm == prev_cm)));
        let ops2 = if al_truthy(&(moved)) {
            xa_dw_x64_ffi_emit_rule(prev_r, prev_cm, rule, cm, xa_dwc_emit_advance(al_wrap((p - loc)), ops))
        } else {
            ops
        };
        let body2 = xa_dw_x64_ffi_body(in_, body);
        if (!(pairp(evs) && (head(head(evs)) == p))) {
            xa_dw_x64_ffi_sweep(tail(pts), evs, all, pending, fnlen, pro, in_, rule, cm, (if al_truthy(&(moved)) { p } else { loc }), body2, changed, ops2)
        } else {
            let pk = tail(head(evs));
            let kind = xa_dwc_pk_kind(pk);
            let arg = xa_dwc_pk_arg(pk);
            let cfa1 = xa_dwc_step_ev(head(in_), pk, kind, tail(evs), all, fnlen, None);
            let bit = xa_dw_x64_ffi_bit(arg);
            let exp_sp = (if (arg == 3) { 16 } else { (if (arg == 12) { 32 } else { (if (arg == 13) { 40 } else { (if (arg == 14) { 48 } else { (if (arg == 15) { 56 } else { -1 }) }) }) }) });
            let cm1 = (if ((kind == 1) &&
                (p >= pro) &&
                (p < al_wrap((pro + 10))) &&
                (!(bit == 0)) &&
                (xa_dwc_st_sp(cfa1) == exp_sp)) { (tail(in_) | bit) } else { (if ((kind == 2) && (!(bit == 0))) { (tail(in_) & (bit ^ 31)) } else { tail(in_) }) });
            let out = cons(cfa1, cm1);
            let rec = xa_dw_x64_ffi_edge(pending, head(evs), fnlen, p, out);
            let cur2 = (if al_truthy(&(xa_dwc_path_end_p(kind))) { None } else { (if (kind == 18) { cons(xa_dwc_st_weak(cfa1), cm1) } else { out }) });
            xa_dw_x64_ffi_sweep(tail(pts), tail(evs), all, head(rec), fnlen, pro, cur2, rule, cm, (if al_truthy(&(moved)) { p } else { loc }), body2, (if al_truthy(&(changed)) { changed } else { tail(rec) }), ops2)
        }
    }
}

/// Fixed-point wrapper for `xa-dw-x64-ffi-sweep` (at most `left` iterations).
pub fn xa_dw_x64_ffi_fix(pts: Val, evs: Val, pending: Val, fnlen: Val, pro: Val, seed: Val, left: Val) -> Val {
    let r = xa_dw_x64_ffi_sweep(pts, evs, evs, pending, fnlen, pro, seed, xa_dwc_rule_entry(None), 0, 0, seed, None, None);
    if (!(al_truthy(&(al_at(r, 2))))) {
        if (al_at(r, 0)).is_none() {
            vec![0]
        } else {
            al_at(r, 0)
        }
    } else if (left <= 0) {
        None
    } else {
        xa_dw_x64_ffi_fix(pts, evs, al_at(r, 1), fnlen, pro, seed, al_wrap((left - 1)))
    }
}

/// Reversed CFI instructions for an x86-64 `export-c` / `ffi-callback` wrapper `[off, off+fnlen)`, or nil if not one.
pub fn xa_dw_x64_ffi_fn_ops(s: Val, off: Val, fnlen: Val) -> Val {
    let dec = xa_dwc_fn_decode(s, off, al_wrap((off + fnlen)), off, None, None);
    let evs = (if al_truthy(&(head(dec))) { reverse(tail(dec)) } else { None });
    let pro = (if evs.is_none() { -1 } else { xa_dw_x64_ffi_find_pro(s, off, fnlen, evs) });
    if (pro < 0) {
        None
    } else {
        let tgts = xa_dwc_dedup(xa_dwc_isort(xa_dwc_fn_targets(evs, fnlen, None, None)), -1, None);
        if (!(al_truthy(&(xa_dwc_fn_check_targets(s, off, al_wrap((off + fnlen)), off, tgts, None))))) {
            None
        } else {
            let pts = xa_dwc_dedup(xa_dwc_merge_asc(cons(0, xa_dwc_ev_points(evs, fnlen, None)), tgts, None), -1, None);
            xa_dw_x64_ffi_fix(pts, evs, HashMap::new(), fnlen, pro, cons(xa_dwc_st_entry(), 0), 8)
        }
    }
}

/// Reversed CFI instructions for one function, using FFI C callee-saved CFI for `export-c` / `ffi-callback` wrappers;
/// a precomputed op list in the seed slot (a Wave 4A-1 leaf fast body's descriptor-driven CFI) is used as is.
pub fn xa_dw_fn_ops(s: Val, off: Val, fnlen: Val, seed_kind: Val, a64: Val) -> Val {
    if pairp(seed_kind) {
        seed_kind
    } else if ((seed_kind == 0) && (fnlen > 0)) {
        let ffi = if al_truthy(&(a64)) {
            xa_dwa_ffi_fn_ops(s, off, fnlen)
        } else {
            xa_dw_x64_ffi_fn_ops(s, off, fnlen)
        };
        if (!ffi.is_none()) {
            ffi
        } else {
            xa_dwc_fn_ops(s, off, fnlen, seed_kind, a64)
        }
    } else {
        xa_dwc_fn_ops(s, off, fnlen, seed_kind, a64)
    }
}

/// Build `.debug_frame` FDEs using `xa-dw-fn-ops`: `#(fde-bytes count failed relocs)`.
pub fn xa_dw_frames_loop(s: Val, base: Val, funcs: Val, pos: Val, acc: Val, rel: Val, nf: Val, nbad: Val, a64: Val) -> Val {
    if funcs.is_none() {
        vec![(if acc.is_none() { "" } else { bytes_concat(reverse(acc)) }), nf, nbad, reverse(rel)]
    } else {
        let f = head(funcs);
        let off = nth(0, f);
        let flen = nth(1, f);
        let ops = (if (flen <= 0) { None } else { xa_dw_fn_ops(s, off, flen, nth(2, f), a64) });
        if ops.is_none() {
            xa_dw_frames_loop(s, base, tail(funcs), pos, acc, rel, nf, (if (flen <= 0) { nbad } else { al_wrap((nbad + 1)) }), a64)
        } else {
            let fde = xa_dwc_fde(al_wrap((base + off)), flen, ops);
            xa_dw_frames_loop(s, base, tail(funcs), al_wrap((pos + fde.len())), cons(fde, acc), cons(cons(al_wrap((pos + 8)), off), rel), al_wrap((nf + 1)), nbad, a64)
        }
    }
}

/// Assemble `.debug_frame` (including C callee-saved CFI for FFI wrappers): `#(section fde-count failed-count loc-relocs)`.
pub fn xa_dw_debug_frame(s: Val, base: Val, funcs: Val, a64: Val) -> Val {
    let cie = xa_dwc_cie(a64);
    let r = xa_dw_frames_loop(s, base, funcs, cie.len(), None, None, 0, 0, a64);
    vec![bytes_concat(vec![cie, al_at(r, 0)]), al_at(r, 1), al_at(r, 2), al_at(r, 3)]
}

/// Assemble `.eh_frame` CIE (version 1, augmentation `"zR"`, FDE encoding `DW_EH_PE_pcrel | DW_EH_PE_sdata4` = 0x1b).
pub fn xa_dw_eh_cie(a64: Val) -> Val {
    let body = reverse(
        if al_truthy(&(a64)) {
            vec![0, 0, 0, 0, 1, 122, 82, 0, 4, 120, 30, 1, 27, 12, 31, 0, 8, 30]
        } else {
            vec![0, 0, 0, 0, 1, 122, 82, 0, 1, 120, 16, 1, 27, 12, 7, 8, 144, 1]
        }
    );
    let n = al_wrap((4 + body.len()));
    let padded = xa_dwc_pad8(n, body);
    let total = al_wrap((n + al_wrap((padded.len() - body.len()))));
    xa_dwc_bytes(append(padded, xa_dwc_uint(al_wrap((total - 4)), 4, None)))
}

/// One `.eh_frame` FDE (self-relative `cie-ptr`, 4-byte PC-relative `pc_begin` zeroed for RELA, 4-byte `flen`, aug len 0).
pub fn xa_dw_eh_fde(cie_ptr: Val, flen: Val, ops: Val) -> Val {
    let n = al_wrap((17 + ops.len()));
    let pad = (al_wrap((8 - (n & 7))) & 7);
    let hdr = xa_dwc_uint(
        0,
        1,
        xa_dwc_uint(
            flen,
            4,
            xa_dwc_uint(0, 4, xa_dwc_uint(cie_ptr, 4, xa_dwc_uint(al_wrap((al_wrap((n + pad)) - 4)), 4, None)))
        )
    );
    xa_dwc_bytes(xa_dwc_pad8(n, append(ops, hdr)))
}

/// Build `.eh_frame` FDEs using `xa-dw-fn-ops`: `#(fde-bytes count failed pc32-relocs)`.
pub fn xa_dw_eh_frames_loop(s: Val, funcs: Val, pos: Val, acc: Val, rel: Val, nf: Val, nbad: Val, a64: Val) -> Val {
    if funcs.is_none() {
        vec![(if acc.is_none() { "" } else { bytes_concat(reverse(acc)) }), nf, nbad, reverse(rel)]
    } else {
        let f = head(funcs);
        let off = nth(0, f);
        let flen = nth(1, f);
        let ops = (if (flen <= 0) { None } else { xa_dw_fn_ops(s, off, flen, nth(2, f), a64) });
        if ops.is_none() {
            xa_dw_eh_frames_loop(s, tail(funcs), pos, acc, rel, nf, (if (flen <= 0) { nbad } else { al_wrap((nbad + 1)) }), a64)
        } else {
            let fde = xa_dw_eh_fde(al_wrap((pos + 4)), flen, ops);
            xa_dw_eh_frames_loop(s, tail(funcs), al_wrap((pos + fde.len())), cons(fde, acc), cons(vec![al_wrap((pos + 8)), 2, sym("text"), off], rel), al_wrap((nf + 1)), nbad, a64)
        }
    }
}

/// Assemble `.eh_frame` for ELF64 relocatable objects (Linux and Android): `#(section fde-count failed-count pc32-relocs)`.
pub fn xa_dw_eh_frame(s: Val, funcs: Val, a64: Val) -> Val {
    let cie = xa_dw_eh_cie(a64);
    let r = xa_dw_eh_frames_loop(s, funcs, cie.len(), None, None, 0, 0, a64);
    vec![bytes_concat(vec![cie, al_at(r, 0)]), al_at(r, 1), al_at(r, 2), al_at(r, 3)]
}

/// Section list of a `-g` static ELF: headers over the image's .text/.data/.bss, then the DWARF sections `dw`
/// (`#(info line ranges aranges)`), CFI, `.symtab`/`.strtab` and `.shstrtab` (filled in by `xa-dw-assemble`).
/// `lay` is `#(code-off code-end data-off data-size data-memsize data-vaddr)`, vbase 0x400000.
pub fn xa_dw_elf_sections(lay: Val, dw: Val, fs: Val, frames: Val) -> Val {
    let codeoff = al_at(lay, 0);
    let dataoff = al_at(lay, 2);
    let datasz = al_at(lay, 3);
    let dva = al_at(lay, 5);
    let vb = 4194304;
    let syms = xa_dw_fn_syms(fs, None);
    let st = xa_dw_symtab(syms, 1, 1, vec![xa_dw_zeros(24)], vec![xa_dw_u8(0)]);
    vec![
        xa_dw_sec("", 0, 0, 0, 0, 0, 0, 0, 0, 0, None),
        xa_dw_sec(".text", 1, 6, al_wrap((vb + codeoff)), codeoff, al_wrap((al_at(lay, 1) - codeoff)), 0, 0, 32, 0, None),
        xa_dw_sec(".data", 1, 3, dva, dataoff, datasz, 0, 0, 16, 0, None),
        xa_dw_sec(".bss", 8, 3, al_wrap((dva + datasz)), al_wrap((dataoff + datasz)), al_wrap((al_at(lay, 4) - datasz)), 0, 0, 16, 0, None),
        xa_dw_sec(".debug_abbrev", 1, 0, 0, 0, 0, 0, 0, 1, 0, xa_dw_abbrev()),
        xa_dw_sec(".debug_info", 1, 0, 0, 0, 0, 0, 0, 1, 0, al_at(dw, 0)),
        xa_dw_sec(".debug_line", 1, 0, 0, 0, 0, 0, 0, 1, 0, al_at(dw, 1)),
        xa_dw_sec(".debug_ranges", 1, 0, 0, 0, 0, 0, 0, 1, 0, al_at(dw, 2)),
        xa_dw_sec(".debug_aranges", 1, 0, 0, 0, 0, 0, 0, 1, 0, al_at(dw, 3)),
        xa_dw_sec(".debug_frame", 1, 0, 0, 0, 0, 0, 0, 8, 0, frames),
        xa_dw_sec(".debug_loc", 1, 0, 0, 0, 0, 0, 0, 1, 0, al_at(dw, 4)),
        xa_dw_sec(".debug_str", 1, 48, 0, 0, 0, 0, 0, 1, 1, al_at(dw, 5)),
        xa_dw_sec(".symtab", 2, 0, 0, 0, 0, 13, al_wrap((syms.len() + 1)), 8, 24, head(st)),
        xa_dw_sec(".strtab", 3, 0, 0, 0, 0, 0, 0, 1, 0, tail(st)),
        xa_dw_sec(".shstrtab", 3, 0, 0, 0, 0, 0, 0, 1, 0, "")
    ]
}

/// Build the `-g` ELF from a capture: the unchanged image (its header's section-table fields aside) followed by the
/// debug sections. `dbg` is `(comp-dir (program-sources ...) (runtime-sources ...) ((old . new) ...) runtime-root)`,
/// main program source first (see `xa-dw-display`); `a64` selects AArch64 code (CFI decoder and registers).
// !caps: (!fs-ro !try)
pub fn xa_dwarf_elf_from_capture(cap: Val, dbg: Val, a64: Val) -> Val {
    let parts = al_at(cap, 1);
    let funs = al_at(cap, 2);
    let usrcs = nth(1, dbg);
    let rsrcs = nth(2, dbg);
    let img = xa_dw_flatten(tail(al_at(parts, 0)), None, 0, None);
    let tbl = al_at(parts, 1);
    let codeoff = (if al_truthy(&(al_at(parts, 6))) { xa_elf_air_jit_code_off() } else { xa_elf_code_off() });
    let lo = al_wrap((4194304 + codeoff));
    let hi = al_wrap((4194304 + al_at(parts, 2)));
    let lmap = xa_dw_code_labels(map_keys(tbl), tbl, lo, hi, HashMap::new());
    let sc = xa_dw_scan_sources(usrcs);
    let ctx = vec![
        lmap,
        xa_dw_fid_names((if funs.is_none() { None } else { map_keys(funs) }), funs, HashMap::new()),
        xa_dw_lam_owners(map_keys(tbl), HashMap::new()),
        al_at(sc, 0),
        al_at(sc, 1),
        xa_dw_scan_rt_sources(rsrcs, 1, HashMap::new(), a64),
        al_wrap((rsrcs.len() + 1))
    ];
    let fs = xa_dw_fill_lines(xa_dw_fn_records(xa_dwc_isort(map_keys(lmap)), hi, ctx, None), al_at(sc, 2));
    let frames = xa_dw_debug_frame((&img[codeoff..al_at(parts, 2)] /* approximate: byte-string sub, panics off a UTF-8 boundary */), lo, xa_dw_cfi_funcs(fs, lo, None), a64);
    let disp = xa_dw_display(dbg);
    let ufs = xa_dw_filter_user(fs, true, None);
    let dctx = (if (cap.len() > 4) { al_at(cap, 4) } else { None });
    let inl_map = if (vecp(dctx) && (dctx.len() > 3) && vecp(al_at(dctx, 3))) {
        al_at(al_at(dctx, 3), 1)
    } else {
        None
    };
    let fn_locs = (if (vecp(dctx) && (dctx.len() > 4)) { al_at(dctx, 4) } else { None });
    let vstarts = xa_dws_var_starts(map_keys(tbl), tbl, lo, hi, HashMap::new());
    let jts = xa_dwl_jt_addrs(map_keys(tbl), tbl, lo, hi, None);
    let inlm = xa_dws_inline_spans(tbl, inl_map, ufs, lo, hi);
    let va = xa_dwl_cu_all(
        ufs,
        funs,
        (if (cap.len() > 3) { al_at(cap, 3) } else { None }),
        img,
        4194304,
        fn_locs,
        vstarts,
        jts,
        a64,
        None,
        HashMap::new(),
        HashMap::new(),
        0,
        None,
        None
    );
    let uext = vec![al_at(va, 0), al_at(va, 1), inlm, al_at(sc, 0), al_at(va, 2), xa_dw_scan_structs(usrcs)];
    let dw = xa_dw_debug_sections(ufs, xa_dws_label_rows(tbl, lo, hi), uext, al_at(disp, 1), xa_dw_filter_user(fs, None, None), append(al_at(disp, 3), vec!["<alien-runtime>"]), al_at(disp, 0), al_at(disp, 2));
    let lay = vec![
        codeoff,
        al_at(parts, 2),
        al_at(parts, 3),
        al_at(parts, 4),
        al_at(parts, 5),
        (if (parts.len() > 7) { al_at(parts, 7) } else { al_wrap((4194304 + al_at(parts, 3))) })
    ];
    xa_dw_assemble(img, xa_dw_elf_sections(lay, dw, fs, al_at(frames, 0)))
}

/// `-g` twin of `xa-compile-air-m4b-elf-full-prof`: compiles exactly as it does, with the module flagged `:dbg`,
/// then appends DWARF 4 debug info, CFI and a symbol table to the unchanged image. `dbg` is the source description
/// of `xa-dwarf-elf-from-capture`; the result is the finished ELF as one byte string.
// !caps: (!jit !io !fs-ro !try)
pub fn xa_compile_air_m4b_elf_dbg(forms: Val, caps_str: Val, shk: Val, prof: Val, pure: Val, o2: Val, contracts: Val, trace_fn: Val, dbg: Val) -> Val {
    let hd = xa_air_prep_cmod_head(
        forms,
        caps_str,
        shk,
        prof,
        pure,
        o2,
        contracts,
        trace_fn,
        true,
        xa_air_cli_tc_mode(),
        None,
        None,
        None
    );
    let mod1c = xa_cmod_upd(al_at(hd, 0), _dbg, xa_dws_ctx(nth(1, dbg)));
    let cap = xa_air_m4b_elf_from_prep(mod1c, al_at(hd, 1), o2, prof);
    if (vecp(cap) && al_eq(al_at(cap, 0), sym("xa-dwarf-capture"))) {
        xa_dwarf_elf_from_capture(cap, dbg, None)
    } else {
        panic!("{}", "-g: internal error: the M4b pipeline dropped the debug-info request");
    }
}

