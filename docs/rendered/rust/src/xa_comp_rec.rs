// [Alien pure view (rust) | 280 fns, 0 structs | 0 effectful]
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
fn al_div(a: i64, b: i64) -> i64 { let q = a / b; if a % b != 0 && ((a < 0) != (b < 0)) { q - 1 } else { q } } // floored
fn al_mod(a: i64, b: i64) -> i64 { let m = a % b; if m != 0 && ((m < 0) != (b < 0)) { m + b } else { m } } // floored
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Lowercased head name of a record type form (`"record"`, `"!record"` or the Wave-T18 borrow `"&record"`), else nil, so callers can test a raw
/// annotation without parsing it.
pub fn xa_rec_head_name(typ: Val) -> Val {
    if (pairp(typ) && symbolp(head(typ)) && (!head(typ).is_none())) {
        let s = string_downcase(head(typ).to_string());
        if ((s == "record") || (s == "!record") || (s == "&record")) {
            s
        } else {
            None
        }
    } else {
        None
    }
}

/// True when a raw type annotation is a `(record ...)`, `(!record ...)` or `(&record ...)` form.
pub fn xa_rec_type_p(typ: Val) -> Val {
    (!xa_rec_head_name(typ).is_none())
}

/// True when a raw type annotation is the unique (FBIP) record form `(!record ...)`.
pub fn xa_rec_unique_p(typ: Val) -> Val {
    (xa_rec_head_name(typ) == "!record")
}

/// True for every byte a record key may carry: printable, and none of the reader's delimiters, so a key always
/// survives the canonical `format-sexp` round trip unchanged.
pub fn xa_rec_key_byte_ok_p(c: Val) -> Val {
    (
        (c > 32) &&
        (
            (c < 127) &&
            (
                (!(c == 40)) &&
                (
                    (!(c == 41)) &&
                    (
                        (!(c == 124)) &&
                        ((!(c == 34)) && ((!(c == 39)) && ((!(c == 59)) && ((!(c == 96)) && (!(c == 92))))))
                    )
                )
            )
        )
    )
}

/// Scans the bytes of a key name from index `i`, failing on the first byte `xa-rec-key-byte-ok-p` rejects.
pub fn xa_rec_key_chars_ok_p(s: Val, i: Val) -> Val {
    if (i >= s.len()) {
        true
    } else if al_truthy(&(xa_rec_key_byte_ok_p(al_at(s, i)))) {
        xa_rec_key_chars_ok_p(s, (i + 1))
    } else {
        None
    }
}

/// Print name of a keyword symbol usable as a record key (`:host`), else nil. The reader already folded the
/// case, so the name is the exact runtime key.
pub fn xa_rec_kw_name(x: Val) -> Val {
    if (symbolp(x) && (!x.is_none()) && (!(al_eq(x, true)))) {
        let s = x.to_string();
        if ((s.len() >= 2) && (al_at(s, 0) == 58) && al_truthy(&(xa_rec_key_chars_ok_p(s, 1)))) {
            s
        } else {
            None
        }
    } else {
        None
    }
}

/// True when symbol `x` is spelled `nm` (case-insensitively), used for the `&open` and `:opt` markers.
pub fn xa_rec_sym_is_p(x: Val, nm: Val) -> Val {
    (symbolp(x) && ((!x.is_none()) && (string_downcase(x.to_string()) == nm)))
}

/// Byte-wise lexicographic `<` on strings, the canonical field order (no string comparison builtin exists in
/// Stage-0).
pub fn xa_rec_str_lt(a: Val, b: Val) -> Val {
    xa_rec_str_lt_at(a, b, 0)
}

/// Worker of `xa-rec-str-lt` comparing from byte `i`.
pub fn xa_rec_str_lt_at(a: Val, b: Val, i: Val) -> Val {
    if (i >= b.len()) {
        None
    } else if (i >= a.len()) {
        true
    } else if (al_at(a, i) < al_at(b, i)) {
        true
    } else if (al_at(a, i) > al_at(b, i)) {
        None
    } else {
        xa_rec_str_lt_at(a, b, (i + 1))
    }
}

/// Inserts field `f` (`(key req rawT)`) into the key-sorted field list `xs`, rebuilding the prefix in `pre`.
pub fn xa_rec_insert_field(f: Val, xs: Val, pre: Val) -> Val {
    if xs.is_none() {
        xa_rev_prepend(pre, vec![f])
    } else if al_truthy(&(xa_rec_str_lt(head(f), head(head(xs))))) {
        xa_rev_prepend(pre, cons(f, xs))
    } else {
        xa_rec_insert_field(f, tail(xs), cons(head(xs), pre))
    }
}

/// Raises the malformed-field diagnostic of Section 4.8 for record field item `it`.
pub fn xa_rec_malformed(it: Val) -> Val {
    panic!("{}", concat("Type error: malformed record field ", concat(format_sexp(it), ", expected (:key T) or (:key :opt T)")));
}

/// Parses one field item into `(key req rawT)`, rejecting malformed shapes and non-keyword keys.
pub fn xa_rec_parse_field(it: Val) -> Val {
    if (pairp(it).is_none() || xa_proper_list_p(it).is_none()) {
        xa_rec_malformed(it)
    } else {
        let n = xa_list_len(it);
        let k = head(it);
        if ((!(n == 2)) && (!((n == 3) && al_truthy(&(xa_rec_sym_is_p(nth(1, it), ":opt")))))) {
            xa_rec_malformed(it)
        } else if xa_rec_kw_name(k).is_none() {
            panic!("{}", concat("Type error: record key must be a keyword symbol, got ", format_sexp(k)));
        } else if (n == 2) {
            vec![xa_rec_kw_name(k), true, nth(1, it)]
        } else {
            vec![xa_rec_kw_name(k), None, nth(2, it)]
        }
    }
}

/// Validates the tail after `&open`: nothing, or one plain row-variable symbol, and nothing after it.
pub fn xa_rec_parse_open_tail(rest: Val) -> Val {
    if rest.is_none() {
        None
    } else if (tail(rest).is_none() &&
        symbolp(head(rest)) &&
        (!head(rest).is_none()) &&
        (!(al_eq(head(rest), true))) &&
        xa_rec_kw_name(head(rest)).is_none() &&
        (head(rest).to_string().len() > 0) &&
        (!(al_at(head(rest).to_string(), 0) == 38)) &&
        (!(al_at(head(rest).to_string(), 0) == 33))) {
        string_downcase(head(rest).to_string())
    } else {
        panic!("{}", "Type error: &open must end a record type");
    }
}

/// Adds field `f` to the key-descending field list `rfs`: one `cons` when its key follows every key so far (the
/// canonical, already sorted order every record code is printed in), else an insertion at its place.
pub fn xa_rec_push_field(f: Val, rfs: Val) -> Val {
    if (rfs.is_none() || al_truthy(&(xa_rec_str_lt(head(head(rfs)), head(f))))) {
        cons(f, rfs)
    } else {
        reverse(xa_rec_insert_field(f, reverse(rfs), None))
    }
}

/// Walks the items of a record form into sorted fields, rejecting duplicate keys and a misplaced `&open`;
/// returns `(fields open-p rowvar)`. `rfs` holds the fields in descending key order, so a canonical record code
/// parses in one pass instead of an insertion per field.
pub fn xa_rec_parse_items(items: Val, rfs: Val, seen: Val) -> Val {
    if items.is_none() {
        vec![reverse(rfs), None, None]
    } else if pairp(items).is_none() {
        panic!("{}", "Type error: malformed record type");
    } else if al_truthy(&(xa_rec_sym_is_p(head(items), "&open"))) {
        vec![reverse(rfs), true, xa_rec_parse_open_tail(tail(items))]
    } else {
        let f = xa_rec_parse_field(head(items));
        let k = head(f);
        if (!((xa_sb_has_p(k, seen)).is_none())) {
            panic!("{}", concat("Type error: duplicate record key ", k));
        } else {
            xa_rec_parse_items(tail(items), xa_rec_push_field(f, rfs), xa_avl_put(k, true, seen))
        }
    }
}

/// Parses a record type form into `(fields open-p rowvar unique-p)`; `fields` is sorted by key and each field is
/// `(key required-p raw-type)`.
pub fn xa_rec_parse(typ: Val) -> Val {
    let r = xa_rec_parse_items(tail(typ), None, None);
    vec![nth(0, r), nth(1, r), nth(2, r), xa_rec_unique_p(typ)]
}

/// Field list of a parsed record.
pub fn xa_rec_p_fields(pr: Val) -> Val {
    nth(0, pr)
}

/// Open flag of a parsed record.
pub fn xa_rec_p_open(pr: Val) -> Val {
    nth(1, pr)
}

/// Row variable name (lowercase) of a parsed record, or nil.
pub fn xa_rec_p_row(pr: Val) -> Val {
    nth(2, pr)
}

/// Maximum record nesting depth (Section 4.1).
pub fn xa_rec_depth_lim() -> Val {
    16
}

/// Raises the nesting-depth diagnostic once `depth` exceeds the limit.
pub fn xa_rec_chk_depth(depth: Val) -> Val {
    if (depth > xa_rec_depth_lim()) {
        panic!("{}", "Type error: record type nests deeper than 16 levels");
    } else {
        true
    }
}

/// Key names of a field list, in order.
pub fn xa_rec_field_keys(fields: Val, acc: Val) -> Val {
    if fields.is_none() {
        reverse(acc)
    } else {
        xa_rec_field_keys(tail(fields), cons(head(head(fields)), acc))
    }
}

/// Joins key names with `", "` for diagnostics (`:host, :port`).
pub fn xa_rec_join_keys(ks: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else if (acc == "") {
        xa_rec_join_keys(tail(ks), head(ks))
    } else {
        xa_rec_join_keys(tail(ks), concat(acc, concat(", ", head(ks))))
    }
}

/// Lowercased symbol of `x` (nil and `t` kept), the spelling every declaration table is keyed by.
pub fn xa_rec_low_sym(x: Val) -> Val {
    if x.is_none() {
        None
    } else if al_eq(x, true) {
        true
    } else {
        string_to_symbol(string_downcase(x.to_string()))
    }
}

/// True when a lowercase type name is a type parameter in the normalization context `tpctx`
/// (`(stbl isstypes tpset allow_alltp)`), so the canonical form erases it to `any`.
pub fn xa_rec_tparam_p(low: Val, tpctx: Val) -> Val {
    if (!tpctx.is_none()) {
        if ((!((nth(2, tpctx)).is_none())) && (!((xa_sb_has_p(low, nth(2, tpctx))).is_none()))) {
            true
        } else {
            if al_truthy(&(nth(3, tpctx))) {
                xa_all_tparams_type_p(low, nth(0, tpctx), nth(1, tpctx))
            } else {
                None
            }
        }
    } else {
        None
    }
}

/// Canonical form of a type symbol: lowercased, a type parameter erased to `any`.
pub fn xa_rec_canon_sym(x: Val, tpctx: Val) -> Val {
    if (x.is_none() || al_eq(x, true)) {
        x
    } else {
        let low = string_downcase(x.to_string());
        if al_truthy(&(xa_rec_tparam_p(low, tpctx))) {
            sym("any")
        } else {
            string_to_symbol(low)
        }
    }
}

/// Canonical form of any type expression: records canonicalized (sorted fields, row erased to `&open`),
/// symbols lowercased, `(struct X)` unwrapped, quoted singletons kept, other applications mapped.
pub fn xa_rec_canon(typ: Val, tpctx: Val, depth: Val) -> Val {
    if al_truthy(&(xa_rec_type_p(typ))) {
        xa_rec_canon_rec(typ, tpctx, (depth + 1))
    } else if symbolp(typ) {
        xa_rec_canon_sym(typ, tpctx)
    } else if (pairp(typ) &&
        symbolp(head(typ)) &&
        al_truthy(&(xa_rec_sym_is_p(head(typ), "quote"))) &&
        pairp(tail(typ))) {
        vec![sym("quote"), xa_rec_low_sym(nth(1, typ))]
    } else if (pairp(typ) &&
        al_truthy(&(xa_rec_sym_is_p(head(typ), "struct"))) &&
        pairp(tail(typ)) &&
        symbolp(nth(1, typ))) {
        xa_rec_canon_sym(nth(1, typ), tpctx)
    } else if (!xa_vecn_parse(typ).is_none()) {
        let pr = xa_vecn_parse(typ);
        if (nth(0, pr) == "vec") {
            vec![
                xa_rec_low_sym(head(typ)),
                head(xa_rec_canon_list(vec![nth(1, pr)], tpctx, depth, None)),
                xa_rec_low_sym_or(nth(2, pr))
            ]
        } else {
            vec![xa_rec_low_sym(head(typ)), xa_rec_low_sym_or(nth(2, pr))]
        }
    } else if (pairp(typ) && al_truthy(&(xa_proper_list_p(typ)))) {
        xa_rec_canon_list(typ, tpctx, depth, None)
    } else {
        typ
    }
}

/// A length argument kept verbatim (lowercased when it is a symbolic length parameter, never erased: the shared
/// length guard needs its name).
pub fn xa_rec_low_sym_or(x: Val) -> Val {
    if symbolp(x) {
        xa_rec_low_sym(x)
    } else {
        x
    }
}

/// Maps `xa-rec-canon` over the elements of a type application.
pub fn xa_rec_canon_list(xs: Val, tpctx: Val, depth: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        xa_rec_canon_list(tail(xs), tpctx, depth, cons(xa_rec_canon(head(xs), tpctx, depth), acc))
    }
}

/// Canonical field entries `(:k T)` / `(:k :opt T)` of a sorted field list.
pub fn xa_rec_canon_fields(fields: Val, tpctx: Val, depth: Val, acc: Val) -> Val {
    if fields.is_none() {
        reverse(acc)
    } else {
        let f = head(fields);
        let k = string_to_symbol(head(f));
        let ct = xa_rec_canon(nth(2, f), tpctx, depth);
        xa_rec_canon_fields(tail(fields), tpctx, depth, cons((if al_truthy(&(nth(1, f))) { vec![k, ct] } else { vec![k, sym(":opt"), ct] }), acc))
    }
}

/// Canonical form of one record type at nesting `depth`: `(record <sorted fields> [&open])`, uniqueness dropped
/// (ownership is tracked separately) and the row variable erased.
pub fn xa_rec_canon_rec(typ: Val, tpctx: Val, depth: Val) -> Val {
    let _d = xa_rec_chk_depth(depth);
    let pr = xa_rec_parse(typ);
    let fs = xa_rec_canon_fields(xa_rec_p_fields(pr), tpctx, depth, None);
    cons(
        sym("record"),
        (if al_truthy(&(xa_rec_p_open(pr))) { xa_append_fast(fs, vec![sym("&open")]) } else { fs })
    )
}

/// Mono code `"rec:<canon>"` of a record type under normalization context `tpctx`.
pub fn xa_rec_code(typ: Val, tpctx: Val) -> Val {
    concat("rec:", format_sexp(xa_rec_canon_rec(typ, tpctx, 1)))
}

/// True for a mono code naming a record (`"rec:<canon>"`).
pub fn xa_typ_rec_code_p(c: Val) -> Val {
    if stringp(c) {
        (if (c.len() >= 4) { string_eq_at(c, 0, "rec:") } else { None })
    } else {
        None
    }
}

/// True for mono codes every map operation accepts: plain `"map"` and any record code (records are maps).
pub fn xa_typ_map_like_p(c: Val) -> Val {
    (if (c == "map") { true } else { xa_typ_rec_code_p(c) })
}

/// Canonical text of a record code (the part after `"rec:"`).
pub fn xa_rec_code_canon(c: Val) -> Val {
    (&c[4..c.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
}

/// True for a byte that ends a canonical token.
pub fn xa_rec_rd_delim_p(c: Val) -> Val {
    ((c == 32) || ((c == 40) || ((c == 41) || ((c == 10) || (c == 9)))))
}

/// Index just past the token starting at `i` (a `|...|` token runs to its closing bar).
pub fn xa_rec_rd_tok_end(s: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        n
    } else if al_truthy(&(xa_rec_rd_delim_p(al_at(s, i)))) {
        i
    } else {
        xa_rec_rd_tok_end(s, (i + 1), n)
    }
}

/// Index just past the closing `|` of a barred symbol whose opening bar is at `i - 1`.
pub fn xa_rec_rd_bar_end(s: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        n
    } else if (al_at(s, i) == 124) {
        (i + 1)
    } else {
        xa_rec_rd_bar_end(s, (i + 1), n)
    }
}

/// True when token text is an optionally signed decimal integer.
pub fn xa_rec_rd_int_p(tk: Val, i: Val) -> Val {
    if (i >= tk.len()) {
        (i > (if (al_at(tk, 0) == 45) { 1 } else { 0 }))
    } else if ((i == 0) && (al_at(tk, 0) == 45)) {
        xa_rec_rd_int_p(tk, 1)
    } else if ((al_at(tk, i) >= 48) && (al_at(tk, i) <= 57)) {
        xa_rec_rd_int_p(tk, (i + 1))
    } else {
        None
    }
}

/// Datum of one canonical token: an integer, `nil`, `t`, or a symbol.
pub fn xa_rec_rd_atom(tk: Val) -> Val {
    if (tk == "nil") {
        None
    } else if (tk == "t") {
        true
    } else if al_truthy(&(xa_rec_rd_int_p(tk, 0))) {
        if (al_at(tk, 0) == 45) {
            (0 - xa_parse_uint_str(
                (&tk[1..tk.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
                0,
                0
            ))
        } else {
            xa_parse_uint_str(tk, 0, 0)
        }
    } else {
        string_to_symbol(tk)
    }
}

/// Reads the token at `i` into `(datum . next-index)`, handling `|...|` symbols.
pub fn xa_rec_rd_token(s: Val, i: Val, n: Val) -> Val {
    if (al_at(s, i) == 124) {
        let e = xa_rec_rd_bar_end(s, (i + 1), n);
        cons(
            string_to_symbol((&s[(i + 1)..(e - 1)] /* approximate: byte-string sub, panics off a UTF-8 boundary */)),
            e
        )
    } else {
        let e = xa_rec_rd_tok_end(s, i, n);
        cons(xa_rec_rd_atom((&s[i..e] /* approximate: byte-string sub, panics off a UTF-8 boundary */)), e)
    }
}

/// Explicit-stack reader of a canonical type string printed by `format-sexp` (lists, symbols, integers and
/// `'sym` singletons): `cur` is the reversed current list and `stk` the enclosing ones.
pub fn xa_rec_rd_loop(s: Val, i: Val, n: Val, cur: Val, stk: Val) -> Val {
    if (i >= n) {
        head(cur)
    } else if al_truthy(&(xa_rec_rd_delim_p(al_at(s, i)))) {
        if (al_at(s, i) == 40) {
            xa_rec_rd_loop(s, (i + 1), n, None, cons(cur, stk))
        } else if (al_at(s, i) == 41) {
            xa_rec_rd_loop(s, (i + 1), n, cons(reverse(cur), head(stk)), tail(stk))
        } else {
            xa_rec_rd_loop(s, (i + 1), n, cur, stk)
        }
    } else if (al_at(s, i) == 39) {
        let tr = xa_rec_rd_token(s, (i + 1), n);
        xa_rec_rd_loop(s, tail(tr), n, cons(vec![sym("quote"), head(tr)], cur), stk)
    } else {
        let tr = xa_rec_rd_token(s, i, n);
        xa_rec_rd_loop(s, tail(tr), n, cons(head(tr), cur), stk)
    }
}

/// Canonical record tree `(record ...)` of a record mono code.
pub fn xa_rec_code_tree(c: Val) -> Val {
    let s = xa_rec_code_canon(c);
    xa_rec_rd_loop(s, 0, s.len(), None, None)
}

/// Mono code of a canonical field type: records become their own `"rec:"` code, everything else normalizes
/// through `xa-norm-type-in` without a declaration table (canonical types carry no aliases or parameters).
pub fn xa_rec_field_code(ct: Val) -> Val {
    xa_norm_type_in(ct, None, None, xa_rec_len_names(vec![ct], None), None)
}

/// Set of the symbolic length names a canonical type mentions (every length slot of a length-indexed vector),
/// declared for `xa-norm-type-in` so a field's `(f64-vec n)` keeps its shared-length descriptor.
pub fn xa_rec_len_names(stk: Val, acc: Val) -> Val {
    if stk.is_none() {
        acc
    } else if pairp(head(stk)).is_none() {
        xa_rec_len_names(tail(stk), acc)
    } else {
        let x = head(stk);
        let pr = xa_vecn_parse(x);
        let nm = (if pr.is_none() { None } else { xa_vecn_len_sym_name(nth(2, pr)) });
        xa_rec_len_names(xa_rev_prepend_safe(x, tail(stk)), (if nm.is_none() { acc } else { xa_avl_put(nm, true, acc) }))
    }
}

/// FNV-1a 32-bit hash of string `s` from byte `i`, in pure fixnum arithmetic (no runtime hash builtin is
/// involved, so cold bootstrap is unaffected).
pub fn xa_rec_fnv32_loop(s: Val, i: Val, h: Val) -> Val {
    if (i >= s.len()) {
        h
    } else {
        xa_rec_fnv32_loop(s, (i + 1), (((h ^ al_at(s, i)) * 16777619) & 4294967295))
    }
}

/// FNV-1a 32 of `s`.
pub fn xa_rec_fnv32(s: Val) -> Val {
    xa_rec_fnv32_loop(s, 0, 2166136261)
}

/// Lowercase hex digit of nibble `d`.
pub fn xa_rec_hex_digit(d: Val) -> Val {
    if (d < 10) {
        d.to_string()
    } else {
        (&"abcdef"[(d - 10)..(d - 9)] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    }
}

/// Eight lowercase hex digits of a 32-bit value.
pub fn xa_rec_hex8(h: Val, i: Val, acc: Val) -> Val {
    if (i >= 8) {
        acc
    } else {
        xa_rec_hex8((h >> 4), (i + 1), concat(xa_rec_hex_digit((h & 15)), acc))
    }
}

/// Default unit-local predicate name `__xa_recg_<8 hex FNV-1a of canon>` of a record code.
pub fn xa_rec_default_pred_name(c: Val) -> Val {
    concat("__xa_recg_", xa_rec_hex8(xa_rec_fnv32(xa_rec_code_canon(c)), 0, ""))
}

/// Predicate name of record code `c` in this unit: the collision-resolved name `xa-rec-cmod-add-preds` recorded in
/// the struct-type table, else the default name.
pub fn xa_rec_pred_name(c: Val, cmod: Val) -> Val {
    let tt = (if cmod.is_none() { None } else { xa_cmod_typtbl(cmod) });
    let st = (if tt.is_none() { None } else { head(tail(tt)) });
    let hit = (if st.is_none() { None } else { xa_sb_get_val(concat(" ?recg:", c), st) });
    if stringp(hit) {
        hit
    } else {
        xa_rec_default_pred_name(c)
    }
}

/// Guard of one field value bound to `__air_rv`, or nil when the field type carries no runtime check. Mode
/// `'inline` (lambda guards, built before module lowering) expands nested records inline; mode `'cmod` calls the
/// unit's predicates for nested records.
pub fn xa_rec_field_guard(fc: Val, mode: Val, ctx: Val) -> Val {
    if ((fc == 0) || fc.is_none() || (fc == "bool")) {
        None
    } else if al_eq(mode, sym("inline")) {
        xa_inline_type_guard_core(sym("__air_rv"), fc, ctx)
    } else {
        al_or(
            xa_air_l_cmod_struct_guard_expr(sym("__air_rv"), fc, ctx),
            || xa_air_l_cmod_member_guard_expr(sym("__air_rv"), fc, ctx)
        )
    }
}

/// `(let ((__air_rv (__xa_b_map-get v 'k))) g)`: reads field `k` once for its value guard.
pub fn xa_rec_field_read(v: Val, qk: Val, g: Val) -> Val {
    vec![sym("let"), vec![vec![sym("__air_rv"), vec![sym("__xa_b_map-get"), v, qk]]], g]
}

/// Builds the conjuncts of a record guard over `v` for the sorted canonical fields, then the closed-record
/// exactness test; `nreq` counts required keys and `opts` collects optional quoted keys.
pub fn xa_rec_guard_fields(fields: Val, v: Val, mode: Val, ctx: Val, acc: Val, nreq: Val, opts: Val, open_p: Val) -> Val {
    if fields.is_none() {
        reverse((if al_truthy(&(open_p)) { acc } else { cons(xa_rec_exact_guard(v, nreq, opts), acc) }))
    } else {
        let f = head(fields);
        let qk = vec![sym("quote"), string_to_symbol(head(f))];
        let req = nth(1, f);
        let fc = xa_rec_field_code(nth(2, f));
        let g = xa_rec_field_guard(fc, mode, ctx);
        if al_truthy(&(req)) {
            xa_rec_guard_fields(tail(fields), v, mode, ctx, (if g.is_none() { cons(vec![sym("__xa_b_map-has"), v, qk], acc) } else { (if al_truthy(&(xa_rec_nonnil_code_p(fc))) { cons(xa_rec_field_read(v, qk, g), acc) } else { cons(xa_rec_field_read(v, qk, g), cons(vec![sym("__xa_b_map-has"), v, qk], acc)) }) }), (nreq + 1), opts, open_p)
        } else {
            xa_rec_guard_fields(tail(fields), v, mode, ctx, if g.is_none() {
                acc
            } else {
                cons(vec![sym("if"), vec![sym("__xa_b_map-has"), v, qk], xa_rec_field_read(v, qk, g), true], acc)
            }, nreq, cons(qk, opts), open_p)
        }
    }
}

/// True for a field type code whose runtime guard rejects `nil` (so a missing key, which `map-get` reads as `nil`, fails
/// it): the non-nullable primitive kinds, records, and the plain-vector shapes (structs, tuples, `pvec`, length-indexed
/// vectors), each of whose checks starts with a kind test `nil` never passes. `sym`, `list`, `bool`, `any`, symbol
/// literals, `opt:` codes and unions may accept `nil` and keep their separate `map-has` presence test.
pub fn xa_rec_nonnil_code_p(fc: Val) -> Val {
    if (fc == 1) {
        true
    } else if (!stringp(fc)) {
        None
    } else if al_truthy(&(xa_typ_rec_code_p(fc))) {
        true
    } else if (((fc.len() >= 7) && al_truthy(&(string_eq_at(fc, 0, "struct:")))) ||
        ((fc.len() >= 4) && al_truthy(&(string_eq_at(fc, 0, "tup:")))) ||
        (fc == "pvec")) {
        true
    } else if (!xa_air_l_vn_spec(fc).is_none()) {
        true
    } else {
        xa_air_l_cmod_in_str_list_p(
            fc,
            vec![
                "i64",
                "int",
                "integer",
                "num",
                "number",
                "f64",
                "str",
                "pair",
                "fn",
                "vec",
                "map",
                "slice",
                "strbuf",
                "ext-bytes",
                "mut-bytes",
                "pid",
                "future",
                "i64-vec",
                "f64-vec",
                "f32-vec",
                "i32-vec",
                "u8-vec"
            ]
        )
    }
}

/// Exactness conjunct of a closed record: the map holds exactly the required keys plus the present optional ones.
pub fn xa_rec_exact_guard(v: Val, nreq: Val, opts: Val) -> Val {
    vec![sym("__xa_b_fx="), vec![sym("__xa_b_map-len"), v], xa_rec_exact_count(v, nreq, opts)]
}

/// Expected `map-len` expression: `nreq` plus one for every present optional key.
pub fn xa_rec_exact_count(v: Val, acc: Val, opts: Val) -> Val {
    if opts.is_none() {
        acc
    } else {
        xa_rec_exact_count(v, vec![sym("__xa_b_fx+"), acc, vec![sym("if"), vec![sym("__xa_b_map-has"), v, head(opts)], 1, 0]], tail(opts))
    }
}

/// Mono-pass type of `(get r ':k)` on a record-coded `r`: the field's code when it is a required singleton symbol
/// or closed symbol union (what Wave-T12 exhaustive `case` reads), else `0`. Other field codes are not trusted
/// here, since `-O2` reads mono types and an unguarded binder could hold an unvalidated map under
/// `--no-typecheck`; symbol types enable no unchecked operation.
pub fn xa_rec_mono_get(c: Val, k: Val) -> Val {
    if xa_typ_rec_code_p(c).is_none() {
        0
    } else {
        let f = xa_rec_field_of(xa_rec_code_fields(c), k);
        if (f.is_none() || (nth(1, f)).is_none()) {
            0
        } else {
            let fc = xa_rec_field_code(nth(2, f));
            if xa_sym_members_mono(fc).is_none() {
                0
            } else {
                fc
            }
        }
    }
}

/// Field of key `k` in a parsed field list, or nil.
pub fn xa_rec_field_of(fields: Val, k: Val) -> Val {
    if fields.is_none() {
        None
    } else if (head(head(fields)) == k) {
        head(fields)
    } else {
        xa_rec_field_of(tail(fields), k)
    }
}

/// Parsed record `(fields open-p rowvar unique-p)` of a record code: one canonical read and one in-order field pass
/// (xa-rec-push-field), shared by the field, open-flag and guard readers below.
pub fn xa_rec_code_parse(c: Val) -> Val {
    xa_rec_parse(xa_rec_code_tree(c))
}

/// Parsed field list `((key req canonT) ...)` of a record code (already sorted canonically).
pub fn xa_rec_code_fields(c: Val) -> Val {
    xa_rec_p_fields(xa_rec_code_parse(c))
}

/// Open flag of a record code.
pub fn xa_rec_code_open_p(c: Val) -> Val {
    xa_rec_p_open(xa_rec_code_parse(c))
}

/// Runtime guard AST of record code `c` over variable `v` (Section 4.6): `mapp`, each required key present with
/// a valid value, each present optional key valid, and exactness for closed records. Only shadow-proof
/// `__xa_b_*` aliases and the reserved `__air_rv` temporary are referenced.
pub fn xa_rec_guard_ast(v: Val, c: Val, mode: Val, ctx: Val) -> Val {
    let pr = xa_rec_code_parse(c);
    cons(
        sym("and"),
        cons(
            vec![sym("__xa_b_mapp"), v],
            xa_rec_guard_fields(xa_rec_p_fields(pr), v, mode, ctx, None, 0, None, xa_rec_p_open(pr))
        )
    )
}

/// Parameter or field guard of record code `c` in a lowered unit: one call to the unit's predicate.
pub fn xa_rec_pred_call(v: Val, c: Val, cmod: Val) -> Val {
    vec![string_to_symbol(xa_rec_pred_name(c, cmod)), v]
}

/// Pushes every record code reachable inside a mono code (`"rec:"`, `"opt:rec:"`, unions, nullable descriptors)
/// onto worklist `stk`.
pub fn xa_rec_codes_push(c: Val, stk: Val) -> Val {
    if al_truthy(&(xa_typ_rec_code_p(c))) {
        cons(c, stk)
    } else if (stringp(c) && (c.len() >= 8) && al_truthy(&(string_eq_at(c, 0, "opt:rec:")))) {
        cons((&c[4..c.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */), stk)
    } else if (pairp(c) && (al_eq(head(c), sym("or")) || al_eq(head(c), sym("or-inf")))) {
        if al_truthy(&(xa_proper_list_p(tail(c)))) {
            xa_rec_codes_push_list(tail(c), stk)
        } else {
            stk
        }
    } else if (pairp(c) && al_eq(head(c), sym("opt"))) {
        let d = tail(c);
        if (pairp(d) && tail(d).is_none() && (!symbolp(head(d)))) {
            xa_rec_codes_push(head(d), stk)
        } else {
            xa_rec_codes_push(d, stk)
        }
    } else {
        stk
    }
}

/// `xa-rec-codes-push` over a list of mono codes.
pub fn xa_rec_codes_push_list(cs: Val, stk: Val) -> Val {
    if cs.is_none() {
        stk
    } else {
        xa_rec_codes_push_list(tail(cs), xa_rec_codes_push(head(cs), stk))
    }
}

/// Pushes the record codes of every field type of record code `c`.
pub fn xa_rec_codes_push_fields(fields: Val, stk: Val) -> Val {
    if fields.is_none() {
        stk
    } else {
        xa_rec_codes_push_fields(tail(fields), xa_rec_codes_push(xa_rec_field_code(nth(2, head(fields))), stk))
    }
}

/// Closes a worklist of record codes under nested field records, returning the distinct codes in a set.
pub fn xa_rec_codes_close(stk: Val, seen: Val) -> Val {
    if stk.is_none() {
        seen
    } else if (!((xa_sb_has_p(head(stk), seen)).is_none())) {
        xa_rec_codes_close(tail(stk), seen)
    } else {
        xa_rec_codes_close(xa_rec_codes_push_fields(xa_rec_code_fields(head(stk)), tail(stk)), xa_avl_put(head(stk), true, seen))
    }
}

/// Pushes the record codes of every signature `(ptypes . rtype)` of the named functions.
pub fn xa_rec_sig_codes(names: Val, ft: Val, stk: Val) -> Val {
    if names.is_none() {
        stk
    } else {
        let hit = xa_sb_get_val(head(names), ft);
        xa_rec_sig_codes(tail(names), ft, if pairp(hit) {
            xa_rec_codes_push(tail(hit), if al_truthy(&(xa_proper_list_p(head(hit)))) {
                xa_rec_codes_push_list(head(hit), stk)
            } else {
                stk
            })
        } else {
            stk
        })
    }
}

/// Inserts string `s` into sorted list `xs`.
pub fn xa_rec_insert_str(s: Val, xs: Val, pre: Val) -> Val {
    if xs.is_none() {
        xa_rev_prepend(pre, vec![s])
    } else if al_truthy(&(xa_rec_str_lt(s, head(xs)))) {
        xa_rev_prepend(pre, cons(s, xs))
    } else {
        xa_rec_insert_str(s, tail(xs), cons(head(xs), pre))
    }
}

/// Sorts a list of strings.
pub fn xa_rec_sort_strs(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else {
        xa_rec_sort_strs(tail(xs), xa_rec_insert_str(head(xs), acc, None))
    }
}

/// Assigns unit-local predicate names to sorted codes: the default FNV name, with a `_2`, `_3` ... suffix when an
/// earlier code (in sorted order) already took it. Returns `(name-table . names-in-order)`.
pub fn xa_rec_assign_names(codes: Val, used: Val, st: Val, acc: Val) -> Val {
    if codes.is_none() {
        cons(st, reverse(acc))
    } else {
        let base = xa_rec_default_pred_name(head(codes));
        let nm = xa_rec_unique_name(base, used, 2);
        xa_rec_assign_names(tail(codes), xa_avl_put(nm, true, used), xa_sb_put(concat(" ?recg:", head(codes)), nm, st), cons(nm, acc))
    }
}

/// First of `base`, `base_2`, `base_3` ... not yet in `used`.
pub fn xa_rec_unique_name(base: Val, used: Val, i: Val) -> Val {
    let nm = (if (i == 2) { base } else { concat(base, concat("_", (i - 1).to_string())) });
    if (xa_sb_has_p(nm, used)).is_none() {
        nm
    } else {
        xa_rec_unique_name(base, used, (i + 1))
    }
}

/// Builds the predicate function records `(id arity (v) (guard))` of the codes, keyed by name into `funs`.
pub fn xa_rec_pred_frecs(codes: Val, names: Val, cmod: Val, funs: Val, locs: Val) -> Val {
    if codes.is_none() {
        cons(funs, locs)
    } else {
        let frec = vec![0, 1, vec![sym("v")], vec![xa_rec_guard_ast(sym("v"), head(codes), sym("cmod"), cmod)]];
        xa_rec_pred_frecs(tail(codes), tail(names), cmod, xa_sb_put(head(names), frec, funs), xa_sb_put(head(names), true, locs))
    }
}

/// Adds one pure, unit-local predicate definition `__xa_recg_<h>` per distinct record code reachable from the
/// unit's function signatures (struct constructors included), so record parameter, return and nested field
/// guards are single calls. Predicates take one untyped parameter, carry no capability and are never exported.
pub fn xa_rec_cmod_add_preds(cmod: Val) -> Val {
    let tt = xa_cmod_typtbl(cmod);
    let ft = (if tt.is_none() { None } else { head(tt) });
    let names = xa_cmod_xcmfunord(cmod);
    let stk = (if ft.is_none() { None } else { xa_rec_sig_codes(names, ft, None) });
    if stk.is_none() {
        cmod
    } else {
        let set_2 = xa_rec_codes_close(stk, None);
        let codes = xa_rec_sort_strs(map_keys(set_2), None);
        let st0 = (if tt.is_none() { HashMap::new() } else { head(tail(tt)) });
        let an = xa_rec_assign_names(codes, None, (if st0.is_none() { HashMap::new() } else { st0 }), None);
        let cmod1 = xa_cmod_set_typtbl(cmod, vec![ft, head(an)]);
        let fr = xa_rec_pred_frecs(codes, tail(an), cmod1, xa_cmod_xcmfuns(cmod1), xa_cmod_xcmlocals(cmod1));
        let v = tail(tail(tail(cmod1)));
        xa_cmod_with_v(
            cmod1,
            map_put(map_put(map_put(v, 0, head(fr)), 1, xa_append_fast(names, tail(an))), 15, tail(fr))
        )
    }
}

/// Symbolic-length occurrences `(expr name nullable)` of the fields of record code `pt` read from `base` (Wave-T12
/// shared lengths across parameters and record fields). Nested records are walked with an explicit worklist; a
/// field below an optional key or a nullable record is read nil-tolerantly and is itself nullable.
pub fn xa_rec_len_occs(base: Val, pt: Val) -> Val {
    if al_truthy(&(xa_typ_rec_code_p(pt))) {
        xa_rec_len_occs_loop(vec![vec![xa_rec_code_fields(pt), base, None]], None)
    } else if (stringp(pt) && (pt.len() >= 8) && al_truthy(&(string_eq_at(pt, 0, "opt:rec:")))) {
        xa_rec_len_occs_loop(vec![
            vec![
                xa_rec_code_fields((&pt[4..pt.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)),
                base,
                true
            ]
        ], None)
    } else {
        None
    }
}

/// Worker of `xa-rec-len-occs` over `(fields base ancestor-optional)` items.
pub fn xa_rec_len_occs_loop(stk: Val, acc: Val) -> Val {
    if stk.is_none() {
        reverse(acc)
    } else if (nth(0, head(stk))).is_none() {
        xa_rec_len_occs_loop(tail(stk), acc)
    } else {
        let it = head(stk);
        let f = head(nth(0, it));
        let base = nth(1, it);
        let anc = nth(2, it);
        let qk = vec![sym("quote"), string_to_symbol(head(f))];
        let rd = if al_truthy(&(anc)) {
            vec![sym("if"), vec![sym("__xa_b_null"), base], None, vec![sym("__xa_b_map-get"), base, qk]]
        } else {
            vec![sym("__xa_b_map-get"), base, qk]
        };
        let fc = xa_rec_field_code(nth(2, f));
        let opt = if al_truthy(&(anc)) {
            anc
        } else {
            if (nth(1, f)).is_none() {
                true
            } else {
                if stringp(fc) {
                    (if (fc.len() >= 4) { string_eq_at(fc, 0, "opt:") } else { None })
                } else {
                    None
                }
            }
        };
        let rest = cons(vec![tail(nth(0, it)), base, anc], tail(stk));
        let nm = xa_vecn_ptype_sym(fc);
        if (!nm.is_none()) {
            xa_rec_len_occs_loop(rest, cons(vec![rd, nm, opt], acc))
        } else if al_truthy(&(xa_typ_rec_code_p(fc))) {
            xa_rec_len_occs_loop(cons(vec![xa_rec_code_fields(fc), rd, opt], rest), acc)
        } else if (stringp(fc) && (fc.len() >= 8) && al_truthy(&(string_eq_at(fc, 0, "opt:rec:")))) {
            xa_rec_len_occs_loop(cons(
                vec![
                    xa_rec_code_fields((&fc[4..fc.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)),
                    rd,
                    true
                ],
                rest
            ), acc)
        } else {
            xa_rec_len_occs_loop(rest, acc)
        }
    }
}

/// Pushes a record form's items onto the vecn role-scan worklist: field types as value types, the row variable after
/// `&open` tagged `'row`, so one signature cannot use a header name both as a row variable and as a type.
pub fn xa_rec_roles_push(items: Val, rem: Val) -> Val {
    if pairp(items).is_none() {
        rem
    } else if (symbolp(head(items)) &&
        (!head(items).is_none()) &&
        (string_downcase(head(items).to_string()) == "&open")) {
        if (pairp(tail(items)) && symbolp(head(tail(items)))) {
            cons(cons(head(tail(items)), sym("row")), rem)
        } else {
            rem
        }
    } else if (pairp(head(items)) && al_truthy(&(xa_proper_list_p(head(items)))) && pairp(tail(head(items)))) {
        xa_rec_roles_push(tail(items), cons(cons(xa_rec_list_last(head(items)), None), rem))
    } else {
        xa_rec_roles_push(tail(items), rem)
    }
}

/// Last element of a non-empty proper list.
pub fn xa_rec_list_last(xs: Val) -> Val {
    if tail(xs).is_none() {
        head(xs)
    } else {
        xa_rec_list_last(tail(xs))
    }
}

/// Raises when a header name is used both as a row variable (`" row:<n>"` entries of the role scan) and as a value
/// type or a vector length in one signature.
pub fn xa_rec_chk_row_roles(keys: Val, lens: Val, vals: Val, fname: Val) -> Val {
    if keys.is_none() {
        true
    } else if ((head(keys).len() >= 5) && al_truthy(&(string_eq_at(head(keys), 0, " row:")))) {
        let nm = (&head(keys)[5..head(keys).len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
        if (al_truthy(&(xa_sb_has_p(nm, vals))) || al_truthy(&(xa_sb_has_p(nm, lens)))) {
            panic!("{}", concat("Type error in ", concat(fname.to_string(), concat(": ", concat(nm, " cannot be both a row variable and a type")))));
        } else {
            xa_rec_chk_row_roles(tail(keys), lens, vals, fname)
        }
    } else {
        xa_rec_chk_row_roles(tail(keys), lens, vals, fname)
    }
}

/// Bounded scan for a `record` / `!record` head anywhere in the forms, the fast-path gate of the record hooks
/// (like `xa-ta-has-alias-p` for aliases); past the node budget it answers t, which only costs speed.
pub fn xa_rec_forms_use_p(forms: Val) -> Val {
    xa_rec_forms_use_loop(vec![forms], 0)
}

/// Worker of `xa-rec-forms-use-p`.
pub fn xa_rec_forms_use_loop(stk: Val, n: Val) -> Val {
    if stk.is_none() {
        None
    } else if (n > 2000000) {
        true
    } else {
        let x = head(stk);
        if (symbolp(x) && (!x.is_none())) {
            if al_truthy(&(xa_str_in(string_downcase(x.to_string()), "record", "!record", "&record"))) {
                true
            } else {
                xa_rec_forms_use_loop(tail(stk), (n + 1))
            }
        } else if pairp(x) {
            xa_rec_forms_use_loop(cons(head(x), cons(tail(x), tail(stk))), (n + 1))
        } else {
            xa_rec_forms_use_loop(tail(stk), (n + 1))
        }
    }
}

/// True for a quoted keyword literal `':k`, the only key spelling record literal inference accepts.
pub fn xa_rec_kw_lit_p(x: Val) -> Val {
    if pairp(x) {
        if al_truthy(&(xa_rec_sym_is_p(head(x), "quote"))) {
            (pairp(tail(x)) && (tail(tail(x)).is_none() && (!((xa_rec_kw_name(nth(1, x))).is_none()))))
        } else {
            None
        }
    } else {
        None
    }
}

/// True for an expanded keyword-key map literal step `(map-put m ':k v)` (the reader expands `(map ':k v ...)` into
/// a `map-put` chain), so the pre-scans route the unit through the generic checker that infers literal records.
pub fn xa_rec_kw_put_p(hn: Val, args: Val) -> Val {
    if (hn == "map-put") {
        if pairp(args) {
            (if pairp(tail(args)) { xa_rec_kw_lit_p(nth(1, args)) } else { None })
        } else {
            None
        }
    } else {
        None
    }
}

/// Rejects a declared type name that starts with a space: `|...|` symbols can spell one, and names starting with
/// `" rec"` are reserved for the checker's record encoding.
pub fn xa_rec_chk_decl_name(nm: Val) -> Val {
    if (stringp(nm) && (nm.len() > 0) && (al_at(nm, 0) == 32)) {
        panic!("{}", concat("Type error: type name |", concat(nm, "| is reserved: names may not start with a space")));
    } else {
        true
    }
}

/// Raw field types of a record form, in canonical order (used by the surface walkers).
pub fn xa_rec_raw_field_types(typ: Val) -> Val {
    xa_rec_raw_field_types_loop(xa_rec_p_fields(xa_rec_parse(typ)), None)
}

/// Worker of `xa-rec-raw-field-types`.
pub fn xa_rec_raw_field_types_loop(fields: Val, acc: Val) -> Val {
    if fields.is_none() {
        reverse(acc)
    } else {
        xa_rec_raw_field_types_loop(tail(fields), cons(nth(2, head(fields)), acc))
    }
}

/// Interface spelling of a raw type: every record form inside it gets its fields sorted by key (row variable and
/// field spellings kept), so reordering a record's fields in the source leaves the export interface text unchanged.
pub fn xa_rec_sort_raw(typ: Val) -> Val {
    if al_truthy(&(xa_rec_type_p(typ))) {
        let pr = xa_rec_parse(typ);
        cons(
            head(typ),
            xa_append_fast(
                xa_rec_sort_raw_fields(xa_rec_p_fields(pr), None),
                (if (!xa_rec_p_row(pr).is_none()) { vec![sym("&open"), string_to_symbol(xa_rec_p_row(pr))] } else { (if al_truthy(&(xa_rec_p_open(pr))) { vec![sym("&open")] } else { None }) })
            )
        )
    } else if (pairp(typ) &&
        al_truthy(&(xa_proper_list_p(typ))) &&
        (!(al_truthy(&(xa_rec_sym_is_p(head(typ), "quote")))))) {
        xa_rec_sort_raw_list(typ, None)
    } else {
        typ
    }
}

/// Maps `xa-rec-sort-raw` over a type application.
pub fn xa_rec_sort_raw_list(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        xa_rec_sort_raw_list(tail(xs), cons(xa_rec_sort_raw(head(xs)), acc))
    }
}

/// Sorted raw field entries of a parsed record.
pub fn xa_rec_sort_raw_fields(fields: Val, acc: Val) -> Val {
    if fields.is_none() {
        reverse(acc)
    } else {
        let f = head(fields);
        let k = string_to_symbol(head(f));
        let rt = xa_rec_sort_raw(nth(2, f));
        xa_rec_sort_raw_fields(tail(fields), cons((if al_truthy(&(nth(1, f))) { vec![k, rt] } else { vec![k, sym(":opt"), rt] }), acc))
    }
}

/// Interface parameter list with record types in sorted spelling (`xa-rec-sort-raw`); markers kept verbatim.
pub fn xa_rec_sort_raw_params(ps: Val, acc: Val) -> Val {
    if ps.is_none() {
        reverse(acc)
    } else if pairp(ps).is_none() {
        xa_rev_prepend(acc, ps)
    } else if (pairp(head(ps)) && pairp(tail(head(ps)))) {
        xa_rec_sort_raw_params(tail(ps), cons(cons(head(head(ps)), cons(xa_rec_sort_raw(nth(1, head(ps))), tail(tail(head(ps))))), acc))
    } else {
        xa_rec_sort_raw_params(tail(ps), cons(head(ps), acc))
    }
}

/// Collects the unit's record-valued aliases `(type Name (record ...))` (and plain aliases of them) into a table
/// name -> record form, so the refinement desugar can read a parameter typed `Config` as its record. A
/// parameterized alias `(type (Cfg a) T)` records `(" ?palias" params T)`, instantiated at each `(Cfg X)` use.
pub fn xa_rec_collect_aliases(forms: Val, acc: Val) -> Val {
    if forms.is_none() {
        acc
    } else {
        let f = head(forms);
        if (pairp(f) &&
            symbolp(head(f)) &&
            (string_downcase(head(f).to_string()) == "type") &&
            al_truthy(&(xa_proper_list_p(f))) &&
            (xa_list_len(f) == 3)) {
            xa_rec_collect_aliases(tail(forms), xa_rec_alias_entry(nth(1, f), nth(2, f), acc))
        } else {
            xa_rec_collect_aliases(tail(forms), acc)
        }
    }
}

/// Adds one `type` declaration (header `hdr`, target `tgt`) to the record alias table when it can denote a
/// record: a plain alias of a record form or a name, or a parameterized alias of a record form, name or application.
pub fn xa_rec_alias_entry(hdr: Val, tgt: Val, acc: Val) -> Val {
    if (symbolp(hdr) &&
        (!hdr.is_none()) &&
        (al_truthy(&(xa_rec_type_p(tgt))) || (symbolp(tgt) && (!tgt.is_none())))) {
        xa_avl_put(string_downcase(hdr.to_string()), tgt, acc)
    } else if (pairp(hdr) &&
        al_truthy(&(xa_proper_list_p(hdr))) &&
        symbolp(head(hdr)) &&
        (!head(hdr).is_none()) &&
        pairp(tail(hdr)) &&
        (al_truthy(&(xa_rec_type_p(tgt))) ||
            (symbolp(tgt) && (!tgt.is_none())) ||
            (pairp(tgt) && al_truthy(&(xa_proper_list_p(tgt)))))) {
        xa_avl_put(
            string_downcase(head(hdr).to_string()),
            vec![" ?palias", xa_rec_hdr_params(tail(hdr), None), tgt],
            acc
        )
    } else {
        acc
    }
}

/// Lowercased parameter names of a parameterized alias header (a constrained `(a Trait)` parameter by its name).
pub fn xa_rec_hdr_params(ps: Val, acc: Val) -> Val {
    if pairp(ps).is_none() {
        reverse(acc)
    } else if (pairp(head(ps)) && symbolp(head(head(ps)))) {
        xa_rec_hdr_params(tail(ps), cons(string_downcase(head(head(ps)).to_string()), acc))
    } else if symbolp(head(ps)) {
        xa_rec_hdr_params(tail(ps), cons(string_downcase(head(ps).to_string()), acc))
    } else {
        xa_rec_hdr_params(tail(ps), cons("", acc))
    }
}

/// Record form a raw annotation denotes for refinement purposes: the form itself, or the target of a
/// record-valued alias; nil otherwise.
pub fn xa_rec_refine_target(rawt: Val, ratab: Val) -> Val {
    xa_rec_refine_target_loop(rawt, ratab, 0)
}

/// Follows plain alias chains (`(type Cfg2 Cfg1)`) and parameterized alias applications (`(Cfg str)`, its
/// parameters substituted) up to 16 hops to the record form they name, else nil.
pub fn xa_rec_refine_target_loop(x: Val, ratab: Val, n: Val) -> Val {
    if al_truthy(&(xa_rec_type_p(x))) {
        x
    } else if (ratab.is_none() || (n >= 16)) {
        None
    } else if (symbolp(x) && (!x.is_none())) {
        let e = xa_sb_get_val(string_downcase(x.to_string()), ratab);
        if al_truthy(&(xa_rec_palias_p(e))) {
            None
        } else {
            xa_rec_refine_target_loop(e, ratab, (n + 1))
        }
    } else if (pairp(x) && al_truthy(&(xa_proper_list_p(x))) && symbolp(head(x)) && (!head(x).is_none())) {
        xa_rec_refine_target_loop(xa_rec_palias_app(xa_sb_get_val(string_downcase(head(x).to_string()), ratab), tail(x)), ratab, (n + 1))
    } else {
        None
    }
}

/// True for a parameterized alias entry of the record alias table.
pub fn xa_rec_palias_p(e: Val) -> Val {
    (pairp(e) && (head(e) == " ?palias"))
}

/// Body of parameterized alias entry `e` instantiated with type arguments `args`, or nil when `e` is no such
/// entry or the arity differs.
pub fn xa_rec_palias_app(e: Val, args: Val) -> Val {
    if (al_truthy(&(xa_rec_palias_p(e))) && (xa_list_len(nth(1, e)) == xa_list_len(args))) {
        xa_rec_psubst(nth(2, e), xa_rec_zip_env(nth(1, e), args, None))
    } else {
        None
    }
}

/// Lookup table parameter name -> type argument.
pub fn xa_rec_zip_env(ps: Val, args: Val, acc: Val) -> Val {
    if (ps.is_none() || args.is_none()) {
        acc
    } else {
        xa_rec_zip_env(tail(ps), tail(args), xa_avl_put(head(ps), head(args), acc))
    }
}

/// Raw type `x` with every parameter symbol bound in `env` replaced by its argument (a row name after `&open`
/// stays verbatim, so the record form always parses).
pub fn xa_rec_psubst(x: Val, env: Val) -> Val {
    if (symbolp(x) &&
        (!x.is_none()) &&
        (!(al_eq(x, true))) &&
        (!((xa_sb_has_p(string_downcase(x.to_string()), env)).is_none()))) {
        xa_sb_get_val(string_downcase(x.to_string()), env)
    } else if (pairp(x) && al_truthy(&(xa_proper_list_p(x)))) {
        xa_rec_psubst_list(x, env, None)
    } else {
        x
    }
}

/// Maps `xa-rec-psubst` over the elements of a raw type application.
pub fn xa_rec_psubst_list(xs: Val, env: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else if al_truthy(&(xa_rec_sym_is_p(head(xs), "&open"))) {
        xa_rev_prepend(acc, xs)
    } else {
        xa_rec_psubst_list(tail(xs), env, cons(xa_rec_psubst(head(xs), env), acc))
    }
}

/// Base spelling of a raw type for the record refinement lowering: an inline refinement `(i64 p (> p 0))` on a
/// record field (at any record depth, also under `(? ...)`) is replaced by its base, its predicate going to the
/// synthesized contract; every other type is kept verbatim.
pub fn xa_rec_strip_ref(typ: Val, tnames: Val, tpset: Val) -> Val {
    let uw = xa_ref_unwrap_opt(typ, 0);
    if (tail(uw) == 0) {
        xa_rec_strip_ref_core(typ, tnames, tpset)
    } else {
        xa_ref_rewrap_opt(xa_rec_strip_ref_core(head(uw), tnames, tpset), tail(uw))
    }
}

/// `xa-rec-strip-ref` of a type with its `(? ...)` wrappers already peeled.
pub fn xa_rec_strip_ref_core(typ: Val, tnames: Val, tpset: Val) -> Val {
    if al_truthy(&(xa_rec_type_p(typ))) {
        cons(head(typ), xa_rec_strip_ref_items(tail(typ), tnames, tpset, None))
    } else if (!((xa_ref_ctr_parts(typ, tnames)).is_none())) {
        xa_ref_ctr_strip(typ, tnames, tpset)
    } else if (xa_ref_spec_kind(typ, tnames, tpset) == 2) {
        head(typ)
    } else {
        typ
    }
}

/// Strips the field types of a record form's items (`(:k T)`, `(:k :opt T)`), keeping `&open` and its row.
pub fn xa_rec_strip_ref_items(items: Val, tnames: Val, tpset: Val, acc: Val) -> Val {
    if pairp(items).is_none() {
        xa_rev_prepend(acc, items)
    } else if al_truthy(&(xa_rec_sym_is_p(head(items), "&open"))) {
        xa_rev_prepend(acc, items)
    } else if (pairp(head(items)) &&
        al_truthy(&(xa_proper_list_p(head(items)))) &&
        (xa_list_len(head(items)) == 2)) {
        xa_rec_strip_ref_items(tail(items), tnames, tpset, cons(vec![head(head(items)), xa_rec_strip_ref(nth(1, head(items)), tnames, tpset)], acc))
    } else if (pairp(head(items)) &&
        al_truthy(&(xa_proper_list_p(head(items)))) &&
        (xa_list_len(head(items)) == 3)) {
        xa_rec_strip_ref_items(tail(items), tnames, tpset, cons(
            vec![head(head(items)), nth(1, head(items)), xa_rec_strip_ref(nth(2, head(items)), tnames, tpset)],
            acc
        ))
    } else {
        xa_rec_strip_ref_items(tail(items), tnames, tpset, cons(head(items), acc))
    }
}

/// Fresh local naming a field read below value `to`: distinct from every enclosing one (it extends `to`'s own
/// name), so a nested `null` / `has` test narrows a variable, never a `map-get` expression.
pub fn xa_rec_rf_var(to: Val) -> Val {
    if (symbolp(to) && (!to.is_none()) && al_truthy(&(xa_ref_prefix_p(to.to_string(), "__xa_rf")))) {
        string_to_symbol(concat(to.to_string(), "_"))
    } else {
        string_to_symbol("__xa_rf")
    }
}

/// Conjoins the field predicates of a record over local `to`. Each field is read with the shadow-proof
/// `__xa_b_map-get` into a fresh `let` local the field predicate tests; an optional field only checks when its
/// key is present (`(or (not (__xa_b_map-has to ...)) pred)`, which narrows `to`), so an absent field never traps.
pub fn xa_rec_refine_fields(fields: Val, to: Val, rtab: Val, tnames: Val, tpset: Val, ctx: Val, ratab: Val, depth: Val, acc: Val) -> Val {
    if fields.is_none() {
        acc
    } else {
        let f = head(fields);
        let qk = vec![sym("quote"), string_to_symbol(head(f))];
        let v = xa_rec_rf_var(to);
        let p0 = xa_rec_refine_one(nth(2, f), v, rtab, tnames, tpset, ctx, ratab, depth);
        let p = if p0.is_none() {
            None
        } else {
            vec![sym("let"), vec![vec![v, vec![sym("__xa_b_map-get"), to, qk]]], p0]
        };
        let gp = (if p.is_none() { None } else { (if al_truthy(&(nth(1, f))) { p } else { vec![sym("or"), vec![sym("__xa_b_not"), vec![sym("__xa_b_map-has"), to, qk]], p] }) });
        xa_rec_refine_fields(tail(fields), to, rtab, tnames, tpset, ctx, ratab, depth, xa_ref_conj(acc, gp))
    }
}

/// Predicate a field type contributes over `to`: a nested record recurses (bounded by the depth limit), any
/// other type goes through the ordinary refinement split `xa-ref-type-pred`.
pub fn xa_rec_refine_one(ftype: Val, to: Val, rtab: Val, tnames: Val, tpset: Val, ctx: Val, ratab: Val, depth: Val) -> Val {
    let rt = xa_rec_refine_target(ftype, ratab);
    if (!rt.is_none()) {
        let _d = xa_rec_chk_depth((depth + 1));
        xa_rec_refine_fields(xa_rec_p_fields(xa_rec_parse(rt)), to, rtab, tnames, tpset, ctx, ratab, (depth + 1), None)
    } else {
        let r = xa_ref_type_pred(ftype, to, rtab, tnames, tpset, ctx);
        if r.is_none() {
            None
        } else {
            tail(r)
        }
    }
}

/// Binder contract of a record-typed parameter or return (`(base . pred)`), or nil when no field is refined (or the
/// name is a generic type parameter of `tpset`, which shadows a record alias of the same spelling);
/// the base type keeps its spelling with inline field refinements stripped (`xa-rec-strip-ref`), and alias
/// expansion reduces refined field aliases to their base later.
pub fn xa_rec_refine_pred(rawt: Val, to: Val, rtab: Val, tnames: Val, tpset: Val, ctx: Val, ratab: Val) -> Val {
    let rt = xa_ref_recal_tgt(rawt, ratab, tpset);
    if rt.is_none() {
        None
    } else {
        let p = xa_rec_refine_fields(xa_rec_p_fields(xa_rec_parse(rt)), to, rtab, tnames, tpset, ctx, ratab, 1, None);
        if p.is_none() {
            None
        } else {
            cons(xa_rec_strip_ref(rawt, tnames, tpset), p)
        }
    }
}

/// True when a record type (directly, under `(? ...)`, or nested in a field) has a field type that may be an
/// inline refinement spec (a list of 3+ items), so the refinement desugar's shallow scan runs on its unit.
pub fn xa_rec_ref_scan_p(typ: Val) -> Val {
    xa_rec_ref_scan_loop(vec![typ], 0)
}

/// Worklist worker of `xa-rec-ref-scan-p`, bounded by a node budget.
pub fn xa_rec_ref_scan_loop(stk: Val, n: Val) -> Val {
    if (stk.is_none() || (n > 4096)) {
        None
    } else {
        let x = head(stk);
        if al_truthy(&(xa_rec_type_p(x))) {
            xa_rec_ref_scan_loop(xa_rec_ref_scan_items(tail(x), tail(stk)), (n + 1))
        } else if (pairp(x) &&
            al_truthy(&(xa_proper_list_p(x))) &&
            (xa_list_len(x) == 2) &&
            al_truthy(&(xa_rec_sym_is_p(head(x), "?")))) {
            xa_rec_ref_scan_loop(cons(nth(1, x), tail(stk)), (n + 1))
        } else if ((n > 0) && al_truthy(&(xa_ref_spec_maybe_p(x)))) {
            true
        } else {
            xa_rec_ref_scan_loop(tail(stk), (n + 1))
        }
    }
}

/// Pushes the field type of every `(:k T)` / `(:k :opt T)` item of a record form onto `stk`.
pub fn xa_rec_ref_scan_items(items: Val, stk: Val) -> Val {
    if pairp(items).is_none() {
        stk
    } else if (pairp(head(items)) &&
        al_truthy(&(xa_proper_list_p(head(items)))) &&
        (xa_list_len(head(items)) >= 2)) {
        xa_rec_ref_scan_items(tail(items), cons(head(reverse(head(items))), stk))
    } else {
        xa_rec_ref_scan_items(tail(items), stk)
    }
}

/// Body-wrapping guard `g` of record-typed parameter `p` prefixed by an inline `mapp` test: the predicate call proves
/// nothing to AIR lowering, while the `mapp` conjunct refines `p` to kind `map` for the whole guarded body, so every
/// `get`/`put` on the parameter takes the inline HAMT path. Any other guard is returned unchanged.
pub fn xa_rec_param_guard_refine(p: Val, pt: Val, g: Val) -> Val {
    if ((!g.is_none()) && al_truthy(&(xa_typ_rec_code_p(pt)))) {
        vec![sym("and"), vec![sym("__xa_b_mapp"), p], g]
    } else {
        g
    }
}

/// True for a closed-world record kind (see `xa-air-l-cw-*`): `(M "<canon>")` for a value that passed, or provably
/// satisfies, the record predicate of canonical text `canon`, or `(L (key . kind) ...)` for a map built by a literal
/// `(map)` / keyword `map-put` chain holding exactly those distinct keys. Both are maps; a guard is never `L`.
pub fn xa_rec_cw_k_p(k: Val) -> Val {
    (pairp(k) && (al_eq(head(k), sym("m")) || al_eq(head(k), sym("l"))))
}

/// Closed-world kind every value passing the record field guard of field type code `fc` has (mirroring
/// `xa-rec-field-guard`): `'any` when the field has no guard, the AIR kind of a primitive guard, `(M canon)` for a
/// nested record, `(O . k)` for a nullable one, and `'none` (never provable) for every other code. `num`/`number` stay
/// `'none`: a user `Num`/`Number` struct, ADT or alias may shadow them, and the field guard then checks that type.
pub fn xa_rec_cw_fkind(fc: Val) -> Val {
    if (stringp(fc) && (fc.len() >= 5) && al_truthy(&(string_eq_at(fc, 0, "opt:")))) {
        let ik = xa_rec_cw_fkind_nonopt(xa_air_l_strip_opt_pfx(fc));
        if (al_eq(ik, sym("any")) || al_eq(ik, sym("none")) || (ik == "list")) {
            ik
        } else {
            cons(sym("o"), ik)
        }
    } else {
        xa_rec_cw_fkind_nonopt(fc)
    }
}

/// `xa-rec-cw-fkind` of a code without an `opt:` prefix.
pub fn xa_rec_cw_fkind_nonopt(fc: Val) -> Val {
    if ((fc == 0) || fc.is_none() || (fc == "bool")) {
        sym("any")
    } else if (fc == 1) {
        "fix"
    } else if al_truthy(&(xa_typ_rec_code_p(fc))) {
        vec![sym("m"), xa_rec_code_canon(fc)]
    } else if (!stringp(fc)) {
        sym("none")
    } else if al_truthy(&(xa_air_l_cmod_in_str_list_p(
        fc,
        vec![
            "i64",
            "int",
            "integer",
            "f64",
            "str",
            "sym",
            "pair",
            "list",
            "map",
            "fn",
            "i64-vec",
            "f64-vec",
            "f32-vec",
            "i32-vec",
            "u8-vec"
        ]
    ))) {
        xa_air_l_guard_kind_sym(fc)
    } else {
        sym("none")
    }
}

/// Closed-world field table `(open-p (key required-p fkind) ...)` of a record's canonical text.
pub fn xa_rec_cw_fields(canon: Val) -> Val {
    let pr = xa_rec_code_parse(concat("rec:", canon));
    cons(xa_rec_p_open(pr), xa_rec_cw_fields_loop(xa_rec_p_fields(pr), None))
}

/// Worker of `xa-rec-cw-fields` over parsed `(key req canonT)` fields.
pub fn xa_rec_cw_fields_loop(fs: Val, acc: Val) -> Val {
    if fs.is_none() {
        reverse(acc)
    } else {
        let f = head(fs);
        xa_rec_cw_fields_loop(tail(fs), cons(vec![head(f), nth(1, f), xa_rec_cw_fkind(xa_rec_field_code(nth(2, f)))], acc))
    }
}

/// True when a value of kind `vk` passes a field guard of closed-world kind `fk`.
pub fn xa_rec_cw_val_ok_p(vk: Val, fk: Val) -> Val {
    if al_eq(fk, sym("any")) {
        true
    } else if al_eq(fk, sym("none")) {
        None
    } else {
        xa_air_l_cw_sat_p(vk, fk)
    }
}

/// Entry `(key . kind)` of key `k` in a literal kind's entry list, else nil.
pub fn xa_rec_cw_ent(k: Val, ents: Val) -> Val {
    if ents.is_none() {
        None
    } else if (head(head(ents)) == k) {
        head(ents)
    } else {
        xa_rec_cw_ent(k, tail(ents))
    }
}

/// Field `(key req fkind)` of key `k` in a closed-world field list, else nil.
pub fn xa_rec_cw_field(k: Val, fs: Val) -> Val {
    if fs.is_none() {
        None
    } else if (head(head(fs)) == k) {
        head(fs)
    } else {
        xa_rec_cw_field(k, tail(fs))
    }
}

/// True when the literal entries `ents` satisfy every field of `fs`: a required field present, and each present field's
/// value kind passing its guard.
pub fn xa_rec_cw_lit_fields_ok_p(fs: Val, ents: Val) -> Val {
    if fs.is_none() {
        true
    } else {
        let f = head(fs);
        let hit = xa_rec_cw_ent(head(f), ents);
        if hit.is_none() {
            if al_truthy(&(nth(1, f))) {
                None
            } else {
                xa_rec_cw_lit_fields_ok_p(tail(fs), ents)
            }
        } else if al_truthy(&(xa_rec_cw_val_ok_p(tail(hit), nth(2, f)))) {
            xa_rec_cw_lit_fields_ok_p(tail(fs), ents)
        } else {
            None
        }
    }
}

/// True when every literal key is a declared field (the exactness a closed record's predicate checks).
pub fn xa_rec_cw_lit_keys_in_p(ents: Val, fs: Val) -> Val {
    if ents.is_none() {
        true
    } else if (xa_rec_cw_field(head(head(ents)), fs)).is_none() {
        None
    } else {
        xa_rec_cw_lit_keys_in_p(tail(ents), fs)
    }
}

/// True when every map of literal kind `lk` passes the record predicate of `canon`.
pub fn xa_rec_cw_lit_sat_p(lk: Val, canon: Val) -> Val {
    let tb = xa_rec_cw_fields(canon);
    if al_truthy(&(xa_rec_cw_lit_fields_ok_p(tail(tb), tail(lk)))) {
        al_or(head(tb), || xa_rec_cw_lit_keys_in_p(tail(lk), tail(tb)))
    } else {
        None
    }
}

/// True when every value of kind `k` passes record guard kind `g` (`(M canon)`): the same canonical record, or a literal
/// satisfying it. Distinct canonical texts are never related, so any other shape keeps its guard.
pub fn xa_rec_cw_sat_p(k: Val, g: Val) -> Val {
    if (k == g) {
        true
    } else if (!(al_eq(head(g), sym("m")))) {
        None
    } else if (pairp(k) && al_eq(head(k), sym("l"))) {
        xa_rec_cw_lit_sat_p(k, nth(1, g))
    } else {
        None
    }
}

/// Upper bound of two closed-world kinds at least one of which is a record kind: a literal joins the record it
/// satisfies, and every other mix widens to plain `map` (joined on with the other side).
pub fn xa_rec_cw_join_any(a: Val, b: Val) -> Val {
    if (!al_truthy(&(xa_rec_cw_k_p(b)))) {
        xa_air_l_cw_join_nonopt("map", b)
    } else if (!al_truthy(&(xa_rec_cw_k_p(a)))) {
        xa_air_l_cw_join_nonopt(a, "map")
    } else if (a == b) {
        a
    } else if (al_eq(head(a), sym("m")) &&
        al_eq(head(b), sym("l")) &&
        al_truthy(&(xa_rec_cw_lit_sat_p(b, nth(1, a))))) {
        a
    } else if (al_eq(head(b), sym("m")) &&
        al_eq(head(a), sym("l")) &&
        al_truthy(&(xa_rec_cw_lit_sat_p(a, nth(1, b))))) {
        b
    } else {
        "map"
    }
}

/// Keyword name of a quoted keyword literal argument AST (`':k` -> `":k"`), else nil.
pub fn xa_rec_cw_qkey(x: Val) -> Val {
    if al_truthy(&(xa_rec_kw_lit_p(x))) {
        xa_rec_kw_name(nth(1, x))
    } else {
        None
    }
}

/// Closed-world frame of a builtin call: `(rput key bn)` for `put`/`map-put` with a quoted keyword key, `(rget key bn)`
/// for a 2-argument `get`/`map-get` with one, `(rlit keys)` for a keyword-keyed `map` literal (or the empty
/// `(make-map)` its sugar expands from), else `(bi bn argc)`.
pub fn xa_rec_cw_bi_frame(bn: Val, args: Val, argc: Val) -> Val {
    if ((argc == 3) &&
        ((bn == "put") || (bn == "map-put")) &&
        (!((xa_rec_cw_qkey(nth(1, args))).is_none()))) {
        vec![sym("rput"), xa_rec_cw_qkey(nth(1, args)), bn]
    } else if ((argc == 2) &&
        ((bn == "get") || (bn == "map-get")) &&
        (!((xa_rec_cw_qkey(nth(1, args))).is_none()))) {
        vec![sym("rget"), xa_rec_cw_qkey(nth(1, args)), bn]
    } else if ((argc == 0) && (bn == "make-map")) {
        vec![sym("rlit"), None]
    } else if ((bn == "map") && (!(al_eq(xa_rec_cw_lit_keys(args, None), sym("bad"))))) {
        vec![sym("rlit"), xa_rec_cw_lit_keys(args, None)]
    } else {
        let vf = xa_vlin_sv_cw_frame(bn, args, argc);
        if vf.is_none() {
            vec![sym("bi"), bn, argc]
        } else {
            vf
        }
    }
}

/// Keys of a `(map ':k1 v1 ...)` literal's argument ASTs in order, or `'bad` unless every key is a quoted keyword and
/// the arguments pair up.
pub fn xa_rec_cw_lit_keys(args: Val, acc: Val) -> Val {
    if args.is_none() {
        reverse(acc)
    } else if ((!pairp(args)) || (!pairp(tail(args))) || xa_rec_cw_qkey(head(args)).is_none()) {
        sym("bad")
    } else {
        xa_rec_cw_lit_keys(tail(tail(args)), cons(xa_rec_cw_qkey(head(args)), acc))
    }
}

/// Literal kind of the entries `keys` with value kinds at the odd positions of `kinds` (push order), inserted in order
/// like the `map-put` chain the literal lowers to, so a repeated key keeps its last value.
pub fn xa_rec_cw_lit_kind(keys: Val, kinds: Val, ents: Val) -> Val {
    if (keys.is_none() || (!pairp(kinds)) || (!pairp(tail(kinds)))) {
        cons(sym("l"), ents)
    } else {
        xa_rec_cw_lit_kind(tail(keys), tail(tail(kinds)), xa_append_fast(
            xa_rec_cw_drop_ent(head(keys), ents, None),
            vec![cons(head(keys), xa_air_l_cw_k1(nth(1, kinds)))]
        ))
    }
}

/// Kind of a keyword `put` of a value of kind `kv` under key `k` into a map of kind `k0`: a record stays itself when the
/// value passes the field's guard (or the key is an extra key of an open record), a literal records the entry, and
/// anything else takes the builtin's own result kind.
pub fn xa_rec_cw_put_kind(k: Val, bn: Val, ks: Val, ctx: Val) -> Val {
    let k0 = head(ks);
    let kv = nth(2, ks);
    if al_eq(k0, sym("bot")) {
        sym("bot")
    } else if (pairp(k0) && al_eq(head(k0), sym("m"))) {
        let tb = xa_rec_cw_fields_memo(nth(1, k0), ctx);
        let f = xa_rec_cw_field(k, tail(tb));
        if f.is_none() {
            if al_truthy(&(head(tb))) {
                k0
            } else {
                "map"
            }
        } else if al_truthy(&(xa_rec_cw_val_ok_p(kv, nth(2, f)))) {
            k0
        } else {
            "map"
        }
    } else if (pairp(k0) && al_eq(head(k0), sym("l"))) {
        cons(sym("l"), xa_append_fast(xa_rec_cw_drop_ent(k, tail(k0), None), vec![cons(k, kv)]))
    } else {
        xa_air_l_cw_bi_kind(bn, 3, ks)
    }
}

/// Literal entries without key `k`.
pub fn xa_rec_cw_drop_ent(k: Val, ents: Val, acc: Val) -> Val {
    if ents.is_none() {
        reverse(acc)
    } else if (head(head(ents)) == k) {
        xa_rec_cw_drop_ent(k, tail(ents), acc)
    } else {
        xa_rec_cw_drop_ent(k, tail(ents), cons(head(ents), acc))
    }
}

/// Kind of a keyword `get` of key `k` from a map of kind `k0`: a required record field's guard kind (nullable for an
/// optional field), a literal entry's kind (`nil` when absent), else the builtin's own result kind.
pub fn xa_rec_cw_get_kind(k: Val, bn: Val, ks: Val, ctx: Val) -> Val {
    let k0 = head(ks);
    if al_eq(k0, sym("bot")) {
        sym("bot")
    } else if (pairp(k0) && al_eq(head(k0), sym("m"))) {
        let f = xa_rec_cw_field(k, tail(xa_rec_cw_fields_memo(nth(1, k0), ctx)));
        if (f.is_none() || al_eq(nth(2, f), sym("any")) || al_eq(nth(2, f), sym("none"))) {
            sym("none")
        } else if al_truthy(&(nth(1, f))) {
            nth(2, f)
        } else {
            xa_air_l_cw_join("nil", nth(2, f))
        }
    } else if (pairp(k0) && al_eq(head(k0), sym("l"))) {
        let e = xa_rec_cw_ent(k, tail(k0));
        if e.is_none() {
            "nil"
        } else {
            tail(e)
        }
    } else {
        xa_air_l_cw_bi_kind(bn, 2, ks)
    }
}

/// Run one closed-world record frame (`rput`, `rget`, `rlit`) over kind stack `vs`, returning `(new-stack . ctx)` (the
/// context's field-table memo slot 9 is filled for the record a `put`/`get` reads).
pub fn xa_rec_cw_step(fr: Val, vs: Val, ctx: Val) -> Val {
    if al_eq(head(fr), sym("vop")) {
        xa_vlin_sv_cw_step(fr, vs, ctx)
    } else if al_eq(head(fr), sym("rlit")) {
        let pr = xa_air_l_cw_take(vs, al_wrap((2 * xa_list_len(nth(1, fr)))), None);
        cons(cons(xa_rec_cw_lit_kind(nth(1, fr), head(pr), None), tail(pr)), ctx)
    } else {
        let put_p = al_eq(head(fr), sym("rput"));
        let pr = xa_air_l_cw_take(vs, (if al_truthy(&(put_p)) { 3 } else { 2 }), None);
        let ks = xa_air_l_cw_k1_all(head(pr), None);
        let k0 = head(ks);
        let ctx1 = if (pairp(k0) && al_eq(head(k0), sym("m"))) {
            xa_rec_cw_memo_fill(nth(1, k0), ctx)
        } else {
            ctx
        };
        cons(
            cons(
                if al_truthy(&(put_p)) {
                    xa_rec_cw_put_kind(nth(1, fr), nth(2, fr), ks, ctx1)
                } else {
                    xa_rec_cw_get_kind(nth(1, fr), nth(2, fr), ks, ctx1)
                },
                tail(pr)
            ),
            ctx1
        )
    }
}

/// Closed-world field table of `canon` from the context memo (slot 9), parsing it when absent.
pub fn xa_rec_cw_fields_memo(canon: Val, ctx: Val) -> Val {
    let hit = xa_sb_get_val(canon, ctx[9]);
    if hit.is_none() {
        xa_rec_cw_fields(canon)
    } else {
        hit
    }
}

/// Context with `canon`'s closed-world field table memoized in slot 9 (field tables are never nil).
pub fn xa_rec_cw_memo_fill(canon: Val, ctx: Val) -> Val {
    if al_truthy(&(xa_sb_has_p(canon, ctx[9]))) {
        ctx
    } else {
        xa_air_l_cw_ctx_set(ctx, 9, xa_sb_put(canon, xa_rec_cw_fields(canon), ctx[9]))
    }
}

/// Struct kind of a raw struct constructor `(__xa_raw_{f64,i64}_struct 'tag f1 ... fn)`: its `n` fields and tag are
/// exactly what the struct guard checks (the plain raw kind when the tag is not a symbol).
pub fn xa_air_l_cw_raw_ctor_kind(f64_p: Val, args: Val, argc: Val) -> Val {
    let tg = (if pairp(args) { xa_air_l_unwrap_tag_sym(head(args)) } else { None });
    if (symbolp(tg) && (!tg.is_none()) && (argc >= 2)) {
        vec![
            sym("s"),
            (if al_truthy(&(f64_p)) { sym("raw-f64-struct") } else { sym("raw-i64-struct") }),
            al_wrap((argc - 1)),
            symbol_to_string(tg)
        ]
    } else if al_truthy(&(f64_p)) {
        "raw-f64-struct"
    } else {
        "raw-i64-struct"
    }
}

/// Struct/tuple kind of a builtin `(vec x0 ...)` call: boxed struct when `x0` is a quoted non-nil symbol, ADT tag range
/// with exact length when `x0` is a fixnum literal, else plain tuple `(S tup argc)`.
pub fn xa_air_l_cw_vec_lit_kind(args: Val, argc: Val) -> Val {
    let a0 = (if pairp(args) { head(args) } else { None });
    if (argc < 1) {
        vec![sym("s"), sym("tup"), 0]
    } else if (pairp(a0) &&
        al_truthy(&(xa_air_proper_list_p(a0))) &&
        (xa_list_len(a0) == 2) &&
        al_truthy(&(xa_air_l_sym_eq(head(a0), "quote"))) &&
        symbolp(nth(1, a0)) &&
        (!((nth(1, a0)).is_none()))) {
        vec![sym("s"), sym("struct"), al_wrap((argc - 1)), symbol_to_string(nth(1, a0))]
    } else if (numberp(a0) && (!f64p(a0)) && al_truthy(&(xa_air_l_fixnum_fits(a0)))) {
        vec![sym("r"), a0, a0, argc]
    } else {
        vec![sym("s"), sym("tup"), argc]
    }
}

/// The kind a verified plain-vector hypothesis assumes: a plain boxed vector of unknown length.
pub fn xa_cwh_plain_kind() -> Val {
    vec![sym("s"), sym("tup"), None]
}

/// True when every value of closed-world kind `k` is a plain tag-5 boxed vector (subtag 104): a plain vector or tuple,
/// a boxed struct, a `pvec` root, or an ADT value (`(R lo hi ...)`, which also types a vector literal whose first
/// element is a fixnum).
pub fn xa_cwh_plain_k_p(k: Val) -> Val {
    (
        pairp(k) &&
        (
            pairp(tail(k)) &&
            (
                al_eq(head(k), sym("r")) ||
                (
                    al_eq(head(k), sym("s")) &&
                    (
                        al_eq(nth(1, k), sym("tup")) ||
                        (al_eq(nth(1, k), sym("struct")) || al_eq(nth(1, k), sym("pvec")))
                    )
                )
            )
        )
    )
}

/// True when an argument of kind `k` satisfies hypothesis `h` (`'bot`, a value that never arrives, satisfies all).
pub fn xa_cwh_sat_p(k: Val, h: Val) -> Val {
    if al_eq(k, sym("bot")) {
        true
    } else if al_truthy(&(xa_cwh_plain_k_p(h))) {
        xa_cwh_plain_k_p(k)
    } else {
        xa_air_l_cw_sat_p(k, h)
    }
}

/// Hypothesis-eligible helpers: non-entry `def-` definitions that are neither hook names nor explicitly exported,
/// mapped to their def records (a name defined twice maps to `'dup` and is never eligible). A unit record predicate
/// `__xa_recg_*` never is: synthesized guards call it before their parameter's guard kind holds, which the walk (binding
/// each parameter to its guard kind throughout the body) would otherwise count as a proof.
pub fn xa_cwh_elig(defs: Val, locals: Val, exports: Val, tfn: Val, acc: Val) -> Val {
    if defs.is_none() {
        acc
    } else {
        let d = head(defs);
        let nm = nth(0, d);
        xa_cwh_elig(tail(defs), locals, exports, tfn, (if (!(stringp(nm) && al_truthy(&(xa_sb_get_val(nm, locals))))) { acc } else { (if al_truthy(&(xa_sb_has_p(nm, acc))) { xa_sb_put(nm, sym("dup"), acc) } else { (if ((!((nth(5, d)).is_none())) ||
            (nm == tfn) ||
            al_truthy(&(xa_air_l_cw_hook_name_p(nm))) ||
            al_truthy(&(xa_sb_has_p(nm, exports))) ||
            al_truthy(&(string_eq_at(nm, 0, "__xa_recg_")))) { acc } else { xa_sb_put(nm, d, acc) }) }) }))
    }
}

/// True when `nm` is a hypothesis-eligible helper of the closed-world context `ctx`.
pub fn xa_cwh_elig_p(nm: Val, ctx: Val) -> Val {
    let eh = ctx[10];
    (pairp(eh) && pairp(xa_sb_get_val(nm, head(eh))))
}

/// Guard kinds of `nm`'s parameters with each hypothesis of `nm` in force taking its slot's place.
pub fn xa_cwh_guards(nm: Val, gs: Val, ctx: Val) -> Val {
    let eh = ctx[10];
    let hs = (if pairp(eh) { xa_sb_get_val(nm, tail(eh)) } else { None });
    if hs.is_none() {
        gs
    } else {
        xa_cwh_zip_guards(hs, gs, None)
    }
}

/// Worker of `xa-cwh-guards`: a hypothesis wins over the guard kind of its slot.
pub fn xa_cwh_zip_guards(hs: Val, gs: Val, acc: Val) -> Val {
    if ((!pairp(hs)) && (!pairp(gs))) {
        reverse(acc)
    } else {
        xa_cwh_zip_guards((if pairp(hs) { tail(hs) } else { None }), (if pairp(gs) { tail(gs) } else { None }), cons(
            (if (pairp(hs) && (!head(hs).is_none())) { head(hs) } else { (if pairp(gs) { head(gs) } else { None }) }),
            acc
        ))
    }
}

/// Track one direct call of eligible helper `nm` with argument kinds `kinds` in context slot 11.
pub fn xa_cwh_note(nm: Val, kinds: Val, ctx: Val) -> Val {
    let eh = ctx[10];
    if ((!pairp(eh)) || (!(pairp(xa_sb_get_val(nm, head(eh)))))) {
        ctx
    } else {
        let tr = ctx[11];
        let old = xa_sb_get_val(nm, tr);
        let n = xa_list_len(nth(1, xa_sb_get_val(nm, head(eh))));
        xa_air_l_cw_ctx_set(
            ctx,
            11,
            xa_sb_put(
                nm,
                xa_cwh_merge(xa_air_l_nth_or_nil(old, 0), xa_air_l_nth_or_nil(old, 1), xa_air_l_nth_or_nil(old, 2), old.is_none(), kinds, xa_sb_get_val(nm, tail(eh)), n, None, None, None),
                tr
            )
        )
    }
}

/// Per-parameter call tracking `(recs plains oks)`: the record kind every call passing one passed (`'mix` for two
/// different ones), whether some call passed a plain vector, and whether every call satisfied the slot's hypothesis.
pub fn xa_cwh_merge(rs: Val, ps: Val, oks: Val, fresh: Val, ks: Val, hs: Val, n: Val, racc: Val, pacc: Val, oacc: Val) -> Val {
    if (n <= 0) {
        vec![reverse(racc), reverse(pacc), reverse(oacc)]
    } else {
        let k = (if pairp(ks) { xa_air_l_cw_k1(head(ks)) } else { sym("none") });
        let r0 = (if pairp(rs) { head(rs) } else { None });
        let h = (if pairp(hs) { head(hs) } else { None });
        let r1 = (if (!al_truthy(&(xa_rec_cw_k_p(k)))) { r0 } else { (if (r0.is_none() || (r0 == k)) { k } else { sym("mix") }) });
        let p1 = if ((pairp(ps) && al_truthy(&(head(ps)))) || al_truthy(&(xa_cwh_plain_k_p(k)))) {
            true
        } else {
            None
        };
        let o1 = if ((al_truthy(&(fresh)) || (pairp(oks) && al_truthy(&(head(oks))))) &&
                (h.is_none() || al_truthy(&(xa_cwh_sat_p(k, h))))) {
            true
        } else {
            None
        };
        xa_cwh_merge((if pairp(rs) { tail(rs) } else { None }), (if pairp(ps) { tail(ps) } else { None }), (if pairp(oks) { tail(oks) } else { None }), fresh, (if pairp(ks) { tail(ks) } else { None }), (if pairp(hs) { tail(hs) } else { None }), al_wrap((n - 1)), cons(r1, racc), cons(p1, pacc), cons(o1, oacc))
    }
}

/// One closed-world walk under hypotheses `hyps`, returning `(list sr ctx1 logs)` so `xa-cwh-solve` can reuse the base
/// pass's converged return kinds, caller graph, and logs for incremental hypothesis iterations.
// local
fn xa_cwh_pass_raw(defs: Val, sqs: Val, ir: Val, cands: Val, fn_sigs: Val, elig: Val, hyps: Val) -> Val {
    let names = tail(ir);
    let bottoms = xa_air_l_cw_bot_kinds(names, HashMap::new());
    let eh = cons(elig, hyps);
    let ctx0 = vec![
        cands,
        fn_sigs,
        HashMap::new(),
        HashMap::new(),
        bottoms,
        HashMap::new(),
        None,
        None,
        HashMap::new(),
        HashMap::new(),
        eh,
        HashMap::new(),
        HashMap::new()
    ];
    let fx = xa_air_l_cw_fix(
        names,
        bottoms,
        head(ir),
        ctx0,
        al_wrap((al_wrap((8 * xa_list_len(names))) + 64)),
        HashMap::new()
    );
    let ctx1 = head(fx);
    let sctx = vec![
        cands,
        fn_sigs,
        xa_air_l_cw_init_proofs(map_keys(cands), cands, HashMap::new()),
        HashMap::new(),
        ctx1[4],
        HashMap::new(),
        None,
        None,
        ctx1[8],
        ctx1[9],
        eh,
        HashMap::new(),
        HashMap::new()
    ];
    let sr = if tail(fx).is_none() {
        xa_air_l_cw_scan_defs(defs, sqs, sctx, HashMap::new())
    } else {
        xa_air_l_cw_scan_logged(defs, sqs, head(ir), tail(fx), sctx, HashMap::new())
    };
    vec![sr, ctx1, tail(fx)]
}

/// One closed-world walk under hypotheses `hyps` (the return-kind fixpoint, then the final scan), returning its
/// `(ctx . body-kinds)`; `ir` is xa-air-l-cw-infer-defs of `defs`.
pub fn xa_cwh_pass(defs: Val, sqs: Val, ir: Val, cands: Val, fn_sigs: Val, elig: Val, hyps: Val) -> Val {
    nth(0, xa_cwh_pass_raw(defs, sqs, ir, cands, fn_sigs, elig, hyps))
}

/// Seeds the backward BFS queue and seen set with every hypothesis target in `dm`, then runs `xa-cwh-aff-bfs`.
// local
// !unique: seen: !map
fn xa_cwh_aff_seed(ks: Val, callers: Val, dm: Val, wl: Val, seen: HashMap<Val, Val>) -> Val {
    if ks.is_none() {
        xa_cwh_aff_bfs(wl, None, callers, dm, seen, wl)
    } else {
        let nm = head(ks);
        if (al_truthy(&(xa_sb_has_p(nm, dm))) && (!seen.contains_key(nm))) {
            xa_cwh_aff_seed(tail(ks), callers, dm, cons(nm, wl), map_put(seen, nm, true))
        } else {
            xa_cwh_aff_seed(tail(ks), callers, dm, wl, seen)
        }
    }
}

/// Backward BFS over caller graph `callers`: collects every inferred def in `dm` that is in `hyps` or transitively calls
/// one, returning `(aff-list . aff-set)`.
// local
// !unique: seen: !map
fn xa_cwh_aff_bfs(wl: Val, cs_rem: Val, callers: Val, dm: Val, seen: HashMap<Val, Val>, acc: Val) -> Val {
    if pairp(cs_rem) {
        let c = head(cs_rem);
        if (al_truthy(&(xa_sb_has_p(c, dm))) && (!seen.contains_key(c))) {
            xa_cwh_aff_bfs(cons(c, wl), tail(cs_rem), callers, dm, map_put(seen, c, true), cons(c, acc))
        } else {
            xa_cwh_aff_bfs(wl, tail(cs_rem), callers, dm, seen, acc)
        }
    } else if wl.is_none() {
        cons(acc, seen)
    } else {
        let nm = head(wl);
        let cs = xa_sb_get_val(nm, callers);
        xa_cwh_aff_bfs(tail(wl), (if cs.is_none() { None } else { map_keys(cs) }), callers, dm, seen, acc)
    }
}

/// Resets return kinds of affected defs `xs` to `'bot` while leaving all unaffected entries of `rk` intact.
// local
fn xa_cwh_reset_rk(xs: Val, rk: Val) -> Val {
    if xs.is_none() {
        rk
    } else {
        xa_cwh_reset_rk(tail(xs), xa_sb_put(head(xs), sym("bot"), rk))
    }
}

/// Incremental closed-world walk under `hyps`: re-runs `xa-air-l-cw-fix` only on the backward-reachable affected subset
/// from `hyps` (reusing `base`'s converged return kinds, caller graph, memo caches, and logs for all unaffected defs).
// local
fn xa_cwh_pass_inc(defs: Val, sqs: Val, ir: Val, cands: Val, fn_sigs: Val, elig: Val, hyps: Val, base: Val) -> Val {
    let logs0 = nth(2, base);
    if logs0.is_none() {
        xa_cwh_pass(defs, sqs, ir, cands, fn_sigs, elig, hyps)
    } else {
        let dm = head(ir);
        let names = tail(ir);
        let ctx_b = nth(1, base);
        let rk0 = ctx_b[4];
        let callers0 = ctx_b[5];
        let bcache0 = ctx_b[8];
        let rcache0 = ctx_b[9];
        let aff = xa_cwh_aff_seed(map_keys(hyps), callers0, dm, None, HashMap::new());
        let aff_list = head(aff);
        let aff_set = tail(aff);
        let eh = cons(elig, hyps);
        if aff_list.is_none() {
            let sctx = vec![
                cands,
                fn_sigs,
                xa_air_l_cw_init_proofs(map_keys(cands), cands, HashMap::new()),
                HashMap::new(),
                rk0,
                HashMap::new(),
                None,
                None,
                bcache0,
                rcache0,
                eh,
                HashMap::new(),
                HashMap::new()
            ];
            xa_air_l_cw_scan_logged(defs, sqs, dm, logs0, sctx, HashMap::new())
        } else {
            let rk_seed = xa_cwh_reset_rk(aff_list, rk0);
            let ctx0 = vec![
                cands,
                fn_sigs,
                HashMap::new(),
                HashMap::new(),
                rk_seed,
                callers0,
                None,
                None,
                bcache0,
                rcache0,
                eh,
                HashMap::new(),
                HashMap::new()
            ];
            let fx = xa_air_l_cw_fix(
                aff_list,
                aff_set,
                dm,
                ctx0,
                al_wrap((al_wrap((8 * xa_list_len(names))) + 64)),
                logs0
            );
            let ctx1 = head(fx);
            let sctx = vec![
                cands,
                fn_sigs,
                xa_air_l_cw_init_proofs(map_keys(cands), cands, HashMap::new()),
                HashMap::new(),
                ctx1[4],
                HashMap::new(),
                None,
                None,
                ctx1[8],
                ctx1[9],
                eh,
                HashMap::new(),
                HashMap::new()
            ];
            if tail(fx).is_none() {
                xa_air_l_cw_scan_defs(defs, sqs, sctx, HashMap::new())
            } else {
                xa_air_l_cw_scan_logged(defs, sqs, dm, tail(fx), sctx, HashMap::new())
            }
        }
    }
}

/// Closed-world analysis with verified parameter kind hypotheses: the walk without hypotheses when no helper seeds one,
/// else the first walk under which every remaining hypothesis holds (at most 5 rounds, then none).
pub fn xa_cwh_solve(defs: Val, sqs: Val, cands: Val, fn_sigs: Val, elig: Val) -> Val {
    let ir = xa_air_l_cw_infer_defs(defs, sqs, HashMap::new(), None);
    let b0 = xa_cwh_pass_raw(defs, sqs, ir, cands, fn_sigs, elig, HashMap::new());
    let sr0 = nth(0, b0);
    let seeds = xa_cwh_seeds(defs, sqs, elig, head(sr0), HashMap::new());
    if (seeds.len() == 0) {
        sr0
    } else {
        xa_cwh_iter_inc(defs, sqs, ir, cands, fn_sigs, elig, seeds, sr0, b0, 0)
    }
}

/// Incremental re-walk under `hyps` until no hypothesis fails; `sr0`/`b0` hold the base walk without hypotheses.
// local
fn xa_cwh_iter_inc(defs: Val, sqs: Val, ir: Val, cands: Val, fn_sigs: Val, elig: Val, hyps: Val, sr0: Val, b0: Val, round: Val) -> Val {
    let sr = xa_cwh_pass_inc(defs, sqs, ir, cands, fn_sigs, elig, hyps, b0);
    let pr = xa_cwh_prune(map_keys(hyps), hyps, head(sr)[11], head(sr)[3], None);
    if (!al_truthy(&(tail(pr)))) {
        sr
    } else if ((round >= 4) || (head(pr).len() == 0)) {
        sr0
    } else {
        xa_cwh_iter_inc(defs, sqs, ir, cands, fn_sigs, elig, head(pr), sr0, b0, al_wrap((round + 1)))
    }
}

/// Hypotheses without the ones a call failed (all of a helper that escaped or was never called); `(hyps . changed)`.
pub fn xa_cwh_prune(names: Val, hyps: Val, tr: Val, esc: Val, changed: Val) -> Val {
    if names.is_none() {
        cons(hyps, changed)
    } else {
        let nm = head(names);
        let te = xa_sb_get_val(nm, tr);
        let hs = xa_sb_get_val(nm, hyps);
        let nhs = if (te.is_none() || al_truthy(&(xa_sb_has_p(nm, esc)))) {
            None
        } else {
            xa_cwh_keep(hs, nth(2, te), None)
        };
        if (nhs == hs) {
            xa_cwh_prune(tail(names), hyps, tr, esc, changed)
        } else if al_truthy(&(xa_air_l_has_nonnil_p(nhs))) {
            xa_cwh_prune(tail(names), xa_sb_put(nm, nhs, hyps), tr, esc, true)
        } else {
            xa_cwh_prune(tail(names), map_del(hyps, nm), tr, esc, true)
        }
    }
}

/// Hypotheses `hs` with each slot every call did not satisfy (`oks`) cleared.
pub fn xa_cwh_keep(hs: Val, oks: Val, acc: Val) -> Val {
    if (!pairp(hs)) {
        reverse(acc)
    } else {
        xa_cwh_keep(tail(hs), (if pairp(oks) { tail(oks) } else { None }), cons(
            (if ((!head(hs).is_none()) && pairp(oks) && al_truthy(&(head(oks)))) { head(hs) } else { None }),
            acc
        ))
    }
}

/// Seed hypotheses from the tracking of a walk without them: per eligible, non-escaped helper, its parameters' seeds. A
/// plain-vector seed needs a single-form, setq-free, self-tail loop body: the shape whose entry guards the self-tail
/// bypass (xa-air-l-s1-plan) skips on every iteration.
pub fn xa_cwh_seeds(defs: Val, sqs: Val, elig: Val, ctx: Val, acc: Val) -> Val {
    if defs.is_none() {
        acc
    } else {
        let d = head(defs);
        let nm = nth(0, d);
        let te = if (stringp(nm) && al_eq(xa_sb_get_val(nm, elig), d) && (!(al_truthy(&(xa_sb_has_p(nm, ctx[3])))))) {
            xa_sb_get_val(nm, ctx[11])
        } else {
            None
        };
        let body = nth(4, d);
        let sq = head(sqs);
        let loop_p = if pairp(te) {
            if pairp(body) {
                if tail(body).is_none() {
                    if (sq.is_none() || (sq.len() == 0)) {
                        if al_truthy(&(xa_air_l_cw_tail_self_p(nm, body))) {
                            xa_air_l_s1_mentions_p(vec![head(body)], string_to_symbol(nm))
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
        let hs = if te.is_none() {
            None
        } else {
            xa_cwh_seed_params(nth(9, d), xa_air_l_cw_guards(d), nth(0, te), nth(1, te), sq, loop_p, None)
        };
        xa_cwh_seeds(tail(defs), tail(sqs), elig, ctx, (if al_truthy(&(xa_air_l_has_nonnil_p(hs))) { xa_sb_put(nm, hs, acc) } else { acc }))
    }
}

/// Per-parameter seeds: the record kind every record-passing call agreed on, for an unguarded or `map`-guarded
/// parameter, or the plain-vector kind for an unguarded or `vec`-guarded loop parameter some call passes one; never a
/// parameter the body reassigns (`sq`).
pub fn xa_cwh_seed_params(rnames: Val, gs: Val, rs: Val, ps: Val, sq: Val, loop_p: Val, acc: Val) -> Val {
    if (!pairp(rnames)) {
        reverse(acc)
    } else {
        let pn = head(rnames);
        let g = (if pairp(gs) { head(gs) } else { None });
        let r = (if pairp(rs) { head(rs) } else { None });
        let h = (if ((!stringp(pn)) || ((!sq.is_none()) && al_truthy(&(xa_sb_has_p(pn, sq))))) { None } else { (if ((g.is_none() || (g == "map")) && al_truthy(&(xa_rec_cw_k_p(r)))) { r } else { (if (g == "list") { "plist" } else { (if (al_truthy(&(loop_p)) && pairp(ps) && al_truthy(&(head(ps))) && (g.is_none() || (g == "vec"))) { xa_cwh_plain_kind() } else { None }) }) }) });
        xa_cwh_seed_params(tail(rnames), (if pairp(gs) { tail(gs) } else { None }), (if pairp(rs) { tail(rs) } else { None }), (if pairp(ps) { tail(ps) } else { None }), sq, loop_p, cons(h, acc))
    }
}

/// Apply verified hypotheses (`eh`, context slot 10) to the rewritten definitions: a `(kind map)` fact on each record
/// parameter, and a never-failing `__xa_plain_vec_p` guard around the body for each plain-vector one.
pub fn xa_cwh_apply_defs(defs: Val, sqs: Val, eh: Val, acc: Val) -> Val {
    if defs.is_none() {
        reverse(acc)
    } else {
        let d = head(defs);
        let hs = (if (pairp(eh) && stringp(nth(0, d))) { xa_sb_get_val(nth(0, d), tail(eh)) } else { None });
        xa_cwh_apply_defs(tail(defs), tail(sqs), eh, cons(
            if hs.is_none() {
                d
            } else {
                xa_dws_def_keep(
                    d,
                    cons(
                        nth(0, d),
                        cons(
                            xa_cwh_map_facts(nth(1, d), hs, None),
                            cons(
                                nth(2, d),
                                cons(nth(3, d), cons(xa_cwh_wrap_plain(nth(4, d), nth(9, d), hs), xa_air_l_def_tail(d, 5)))
                            )
                        )
                    )
                )
            },
            acc
        ))
    }
}

/// Parameter specs with `(kind map)` / `(kind list)` added for verified record / proper-list hypotheses.
pub fn xa_cwh_map_facts(ps: Val, hs: Val, acc: Val) -> Val {
    if (!pairp(ps)) {
        reverse(acc)
    } else {
        let p = head(ps);
        let f0 = (if (pairp(p) && pairp(tail(p)) && pairp(tail(tail(p)))) { nth(2, p) } else { None });
        let h = (if pairp(hs) { head(hs) } else { None });
        let nf = (if al_truthy(&(xa_rec_cw_k_p(h))) { vec!["kind", "map"] } else { (if (h == "plist") { vec!["kind", "list"] } else { None }) });
        let add_p = (
            (!nf.is_none()) &&
            (pairp(p) && (pairp(tail(p)) && (!(al_truthy(&(xa_air_h2l_bce_mem_fact_p(nf, f0)))))))
        );
        xa_cwh_map_facts(tail(ps), (if pairp(hs) { tail(hs) } else { None }), cons((if al_truthy(&(add_p)) { vec![nth(0, p), nth(1, p), cons(nf, f0)] } else { p }), acc))
    }
}

/// Single-form body wrapped in one `(if (__xa_plain_vec_p p) ... (__xa_b_error ...))` guard per plain-vector parameter,
/// the synthesized guard shape xa-air-l-s1-plan peels.
pub fn xa_cwh_wrap_plain(body: Val, rnames: Val, hs: Val) -> Val {
    if ((!pairp(body)) || (!tail(body).is_none())) {
        body
    } else {
        vec![xa_cwh_wrap_plain_loop(head(body), rnames, hs)]
    }
}

/// Worker of `xa-cwh-wrap-plain`.
pub fn xa_cwh_wrap_plain_loop(core: Val, rnames: Val, hs: Val) -> Val {
    if ((!pairp(rnames)) || (!pairp(hs))) {
        core
    } else {
        xa_cwh_wrap_plain_loop(if (al_truthy(&(xa_cwh_plain_k_p(head(hs)))) && stringp(head(rnames))) {
            vec![
                sym("if"),
                vec![sym("__xa_plain_vec_p"), string_to_symbol(head(rnames))],
                core,
                vec![sym("__xa_b_error"), "Runtime type error\n"]
            ]
        } else {
            core
        }, tail(rnames), tail(hs))
    }
}

// local
fn xa_air_opt_gvn_val_el_store_p(op: Val, args: Val, valtbl: Val) -> Val {
    if ((op == "l.storex") &&
        pairp(args) &&
        pairp(tail(args)) &&
        pairp(tail(tail(args))) &&
        pairp(tail(tail(tail(args)))) &&
        pairp(tail(tail(tail(tail(args)))))) {
        let base = nth(1, args);
        let idx = nth(2, args);
        let off = nth(4, args);
        if al_eq(xa_air_v_op_tag(base), sym("var")) {
            if al_truthy(&(xa_air_v_type_is_p(xa_air_v_val_type(xa_air_v_op_arg1(base), valtbl), "val"))) {
                (
                    al_eq(xa_air_v_op_tag(off), sym("imm-i")) &&
                    (
                        numberp(xa_air_v_op_arg1(off)) &&
                        (
                            (xa_air_v_op_arg1(off) >= 11) &&
                            (!(al_eq(xa_air_v_op_tag(idx), sym("imm-i")) &&
                                numberp(xa_air_v_op_arg1(idx)) &&
                                (xa_air_v_op_arg1(idx) < 0)))
                        )
                    )
                )
            } else {
                None
            }
        } else {
            None
        }
    } else if ((op == "l.store") && pairp(args) && pairp(tail(args)) && pairp(tail(tail(args)))) {
        let base = nth(1, args);
        let off = nth(2, args);
        if al_eq(xa_air_v_op_tag(base), sym("var")) {
            if al_truthy(&(xa_air_v_type_is_p(xa_air_v_val_type(xa_air_v_op_arg1(base), valtbl), "val"))) {
                (
                    al_eq(xa_air_v_op_tag(off), sym("imm-i")) &&
                    (numberp(xa_air_v_op_arg1(off)) && (xa_air_v_op_arg1(off) >= 11))
                )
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

// local
fn xa_air_opt_gvn_store_keep_key_p(k: Val, val_el_p: Val, valtbl: Val) -> Val {
    if (!al_truthy(&(xa_air_opt_gvn_key_mem_p(k)))) {
        true
    } else if (!al_truthy(&(val_el_p))) {
        None
    } else if (k == "l.tc.load:sandbox") {
        true
    } else if al_truthy(&(string_eq_at(k, 0, "l.load.imm:"))) {
        true
    } else if al_truthy(&(string_eq_at(k, 0, "l.load:var:-5:i64:"))) {
        true
    } else if (al_truthy(&(string_eq_at(k, 0, "l.load:var:3:i64:"))) && (k.len() > 17)) {
        xa_air_opt_licm_pvec_kind_p(
            xa_air_v_val_facts(
                (&k[17..k.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
                valtbl
            )
        )
    } else {
        None
    }
}

/// Filter GVN state across a plain store via O(1) safe-pm check + unordered `map-fold` (zero `map-keys` sort).
pub fn xa_air_opt_gvn_filter_store(av: Val, op: Val, args: Val, valtbl: Val) -> Val {
    let m = av[0];
    let spm = xa_air_opt_gvn_av_safe(av);
    if ((m.len() == 0) || al_eq(spm[0], m)) {
        av
    } else {
        let val_el_p = xa_air_opt_gvn_val_el_store_p(op, args, valtbl);
        let pm = al_map_fold((|acc, k, ent| {
            if ((!ent.is_none()) && al_truthy(&(xa_air_opt_gvn_store_keep_key_p(k, val_el_p, valtbl)))) {
                xa_air_opt_pmap_add(acc, k, ent)
            } else {
                acc
            }
        }), xa_air_opt_pmap_empty(), m);
        if (pm[2] == m.len()) {
            av
        } else {
            vec![pm[0], pm[1], pm[2], spm]
        }
    }
}

// local
fn xa_air_ptw_kind_ok_p(k: Val) -> Val {
    (
        al_eq(k, sym("i64")) ||
        (
            al_eq(k, sym("f64")) ||
            (al_eq(k, sym("i32")) || (al_eq(k, sym("f32")) || al_eq(k, sym("u8"))))
        )
    )
}

// local
fn xa_air_ptw_kind_str(k: Val) -> Val {
    if al_eq(k, sym("i64")) {
        "i64-vec"
    } else if al_eq(k, sym("f64")) {
        "f64-vec"
    } else if al_eq(k, sym("i32")) {
        "i32-vec"
    } else if al_eq(k, sym("f32")) {
        "f32-vec"
    } else if al_eq(k, sym("u8")) {
        "u8-vec"
    } else {
        None
    }
}

// local
fn xa_air_ptw_trap_rt_p(rtn: Val) -> Val {
    if stringp(rtn) {
        if (!(rtn == "rt_err_i64_msg")) {
            al_or(
                string_eq_at(rtn, 0, "rt_err_"),
                || al_or(
                    string_eq_at(rtn, 0, "rt_prim_oob"),
                    || al_or(string_eq_at(rtn, 0, "rt_w1d_err_"), || (rtn == "rt_sb_stack_err"))
                )
            )
        } else {
            None
        }
    } else {
        None
    }
}

/// Pure read-only zero-alloc-on-return runtime callees safe inside `<fn>__pwf` twins (cannot allocate or trigger GC on
/// any returning path, so the entry `rt_w1d_vec_writable` proof holds; `rt_b_vec_ref` is excluded because raw-f64
/// structs box via `rt_f64_box`; `rt_b_u8_vec_eq_range` never charges sandbox fuel since twin entry proves `sandbox != 2`).
// local
fn xa_air_ptw_ro_rt_p(rtn: Val) -> Val {
    (
        stringp(rtn) &&
        (
            (rtn == "rt_b_u8_vec_ref") ||
            (
                (rtn == "rt_b_i32_vec_ref") ||
                (
                    (rtn == "rt_b_u8_vec_u16_at") ||
                    (
                        (rtn == "rt_b_u8_vec_u32_at") ||
                        (
                            (rtn == "rt_b_u8_vec_u56_at") ||
                            (
                                (rtn == "rt_b_char_code_at") ||
                                ((rtn == "rt_b_u8_vec_eq_range") || ((rtn == "rt_b_car") || (rtn == "rt_b_cdr")))
                            )
                        )
                    )
                )
            )
        )
    )
}

// local
fn xa_air_ptw_fbip_rt_p(rtn: Val) -> Val {
    let k = xa_air_pwf_rt_kind(rtn);
    (if (!k.is_none()) { xa_air_ptw_kind_ok_p(k) } else { None })
}

// local
fn xa_air_ptw_sites_kind_ok_p(sites: Val) -> Val {
    if sites.is_none() {
        true
    } else if (!(al_truthy(&(xa_air_ptw_kind_ok_p(nth(5, head(sites))))))) {
        None
    } else {
        xa_air_ptw_sites_kind_ok_p(tail(sites))
    }
}

// local
fn xa_air_ptw_has_pfx_p(ks: Val) -> Val {
    if ks.is_none() {
        None
    } else if (stringp(head(ks)) && al_truthy(&(string_eq_at(head(ks), 0, "ptw_")))) {
        true
    } else {
        xa_air_ptw_has_pfx_p(tail(ks))
    }
}

// local
fn xa_air_ptw_in_ints_p(x: Val, xs: Val) -> Val {
    if xs.is_none() {
        None
    } else if (x == head(xs)) {
        true
    } else {
        xa_air_ptw_in_ints_p(x, tail(xs))
    }
}

/// True when every predecessor edge of block `f` originates inside `guards` (making `f` 100% dead in `<fn>__pwf`).
// local
fn xa_air_ptw_fpreds_all_guards_p(es: Val, guards: Val) -> Val {
    if es.is_none() {
        true
    } else if (!(al_truthy(&(xa_air_ptw_in_ints_p(nth(0, head(es)), guards))))) {
        None
    } else {
        xa_air_ptw_fpreds_all_guards_p(tail(es), guards)
    }
}

/// Collect fail blocks of `sites` whose every predecessor is in `guards` (dead after PTW skips `guards`).
// local
fn xa_air_ptw_collect_deadf(sites: Val, preds: Val, acc: Val) -> Val {
    if sites.is_none() {
        acc
    } else {
        let s = head(sites);
        let f = nth(3, s);
        let es = preds.get(f);
        xa_air_ptw_collect_deadf(tail(sites), preds, if (pairp(es) && al_truthy(&(xa_air_ptw_fpreds_all_guards_p(es, nth(6, s))))) {
            map_put(acc, f, true)
        } else {
            acc
        })
    }
}

/// Collect cold 4-inst fbox fail blocks belonging strictly to recognized sites whose vector & kind match.
// local
fn xa_air_ptw_collect_fbox(sites: Val, blocks: Val, acc: Val) -> Val {
    if sites.is_none() {
        acc
    } else {
        let s = head(sites);
        let f = nth(3, s);
        let m = xa_air_ptw_match_fbox_cold(al_vec_ref(blocks, f));
        xa_air_ptw_collect_fbox(tail(sites), blocks, if ((!m.is_none()) && al_eq(nth(0, m), nth(5, s)) && (xa_air_pwf_var(nth(1, m)) == nth(4, s))) {
            map_put(acc, f, true)
        } else {
            acc
        })
    }
}

// local
fn xa_air_ptw_ovf_alu_p(op: Val) -> Val {
    ((op == "l.add.ovf") || ((op == "l.sub.ovf") || (op == "l.mul.ovf")))
}

// local
fn xa_air_ptw_match_fbox_cold(blk: Val) -> Val {
    let insts = xa_air_blk_insts(blk);
    let term = xa_air_blk_term(blk);
    let targs = (if term.is_none() { None } else { xa_air_term_args(term) });
    if (!(al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "cold"))) &&
        xa_air_blk_params(blk).is_none() &&
        (xa_air_v_ninsts(insts) == 4) &&
        (!term.is_none()) &&
        (xa_air_term_op(term).to_string() == "jump") &&
        pairp(targs) &&
        tail(targs).is_none() &&
        al_eq(xa_air_v_op_tag(head(targs)), sym("blk-ref")))) {
        None
    } else {
        let i0 = xa_air_v_inst_at(insts, 0);
        let i1 = xa_air_v_inst_at(insts, 1);
        let i2 = xa_air_v_inst_at(insts, 2);
        let i3 = xa_air_v_inst_at(insts, 3);
        let a0 = xa_air_inst_args(i0);
        let a1 = xa_air_inst_args(i1);
        let a2 = xa_air_inst_args(i2);
        let a3 = xa_air_inst_args(i3);
        let p0 = xa_air_pwf_dst(i0);
        let bx = xa_air_pwf_dst(i2);
        let dst = xa_air_pwf_dst(i3);
        let rtn = if ((xa_air_pwf_op(i3) == "call.rt") && (xa_list_len(a3) == 4) && (!dst.is_none())) {
            xa_air_v_callee_name(a3)
        } else {
            None
        };
        let kind = (if (rtn == "rt_fbip_f64_vec_set") { sym("f64") } else { (if (rtn == "rt_fbip_f32_vec_set") { sym("f32") } else { None }) });
        if ((!kind.is_none()) &&
            (!p0.is_none()) &&
            (!bx.is_none()) &&
            xa_air_inst_attrs(i0).is_none() &&
            xa_air_inst_attrs(i1).is_none() &&
            xa_air_inst_attrs(i2).is_none() &&
            xa_air_inst_attrs(i3).is_none() &&
            (xa_air_pwf_op(i0) == "l.alloc") &&
            (a0 == vec![vec![sym("imm-i"), 16], vec![sym("imm-i"), 4312]]) &&
            (xa_air_pwf_op(i1) == "l.store") &&
            (xa_list_len(a1) == 4) &&
            (nth(0, a1) == vec![sym("imm-type"), "f64"]) &&
            (xa_air_pwf_var(nth(1, a1)) == p0) &&
            (nth(2, a1) == vec![sym("imm-i"), 8]) &&
            (xa_air_pwf_op(i2) == "l.tag") &&
            (xa_list_len(a2) == 2) &&
            (xa_air_pwf_var(nth(0, a2)) == p0) &&
            (nth(1, a2) == vec![sym("imm-i"), 5]) &&
            (xa_air_pwf_var(nth(3, a3)) == bx)) {
            vec![
                kind,
                nth(1, a3),
                nth(2, a3),
                nth(3, a1),
                dst,
                xa_air_v_op_arg1(head(targs)),
                xa_air_v_op_arg2(head(targs)),
                p0,
                bx
            ]
        } else {
            None
        }
    }
}

/// Scan instructions of one block for strict no-alloc/no-GC/no-sandbox eligibility; returns (ok . callees).
/// Direct calls are tagged `'call`; tailcalls are tagged `'tc` in `xa-air-ptw-scan-blks`.
// local
fn xa_air_ptw_scan_insts(insts: Val, i: Val, n: Val, callees: Val) -> Val {
    if (i >= n) {
        cons(true, callees)
    } else {
        let ins = xa_air_v_inst_at(insts, i);
        let op = xa_air_pwf_op(ins);
        let args = xa_air_inst_args(ins);
        if (al_truthy(&(xa_air_pwf_safe_inst_p(ins))) || al_truthy(&(xa_air_ptw_ovf_alu_p(op)))) {
            xa_air_ptw_scan_insts(insts, al_wrap((i + 1)), n, callees)
        } else if (op == "call.rt") {
            let rtn = xa_air_v_callee_name(args);
            if (al_truthy(&(xa_air_ptw_trap_rt_p(rtn))) ||
                al_truthy(&(xa_air_ptw_fbip_rt_p(rtn))) ||
                al_truthy(&(xa_air_ptw_ro_rt_p(rtn)))) {
                xa_air_ptw_scan_insts(insts, al_wrap((i + 1)), n, callees)
            } else {
                cons(None, None)
            }
        } else if ((op == "call") &&
            pairp(args) &&
            al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")) &&
            (!(al_truthy(&(xa_air_v_has_attr_p(xa_air_inst_attrs(ins), "wproof")))))) {
            xa_air_ptw_scan_insts(insts, al_wrap((i + 1)), n, cons(cons(sym("call"), cons(xa_air_v_op_arg1(head(args)).to_string(), tail(args))), callees))
        } else {
            cons(None, None)
        }
    }
}

/// Scan all blocks of fn for no-alloc/no-GC eligibility (`deadf` & cold fbox blocks are replaced in `<fn>__pwf`).
// local
fn xa_air_ptw_scan_blks(blocks: Val, b: Val, nb: Val, deadf: Val, fboxm: Val, callees: Val) -> Val {
    if (b >= nb) {
        cons(true, callees)
    } else if (deadf.contains_key(b) || fboxm.contains_key(b)) {
        xa_air_ptw_scan_blks(blocks, al_wrap((b + 1)), nb, deadf, fboxm, callees)
    } else {
        let blk = al_vec_ref(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let term = xa_air_blk_term(blk);
        let top = (if term.is_none() { "" } else { xa_air_term_op(term).to_string() });
        let targs = (if term.is_none() { None } else { xa_air_term_args(term) });
        if al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"))) {
            cons(None, None)
        } else {
            let ir = xa_air_ptw_scan_insts(insts, 0, xa_air_v_ninsts(insts), callees);
            if (!al_truthy(&(head(ir)))) {
                cons(None, None)
            } else if ((top == "jump") ||
                (top == "br") ||
                (top == "switch") ||
                (top == "ret") ||
                (top == "trap") ||
                (top == "unreachable")) {
                xa_air_ptw_scan_blks(blocks, al_wrap((b + 1)), nb, deadf, fboxm, tail(ir))
            } else if ((top == "tailcall") &&
                pairp(targs) &&
                al_eq(xa_air_v_op_tag(head(targs)), sym("imm-sym")) &&
                (!(al_truthy(&(xa_air_v_has_attr_p(xa_air_term_attrs(term), "wproof")))))) {
                xa_air_ptw_scan_blks(blocks, al_wrap((b + 1)), nb, deadf, fboxm, cons(cons(sym("tc"), cons(xa_air_v_op_arg1(head(targs)).to_string(), tail(targs))), tail(ir)))
            } else {
                cons(None, None)
            }
        }
    }
}

// local
fn xa_air_ptw_has_loop_p(blocks: Val, b: Val, nb: Val) -> Val {
    if (b >= nb) {
        None
    } else if al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, b)), "loop-header"))) {
        true
    } else {
        xa_air_ptw_has_loop_p(blocks, al_wrap((b + 1)), nb)
    }
}

// local
fn xa_air_ptw_sites_kind(sites: Val, k: Val) -> Val {
    if sites.is_none() {
        k
    } else {
        let sk = nth(5, head(sites));
        if k.is_none() {
            xa_air_ptw_sites_kind(tail(sites), sk)
        } else if al_eq(k, sk) {
            xa_air_ptw_sites_kind(tail(sites), k)
        } else {
            sym("mix")
        }
    }
}

// local
fn xa_air_ptw_all_names(fns: Val, acc: Val) -> Val {
    if fns.is_none() {
        acc
    } else {
        xa_air_ptw_all_names(tail(fns), map_put(acc, xa_air_fn_name(head(fns)), true))
    }
}

/// Analyze one function into `#(fn plist avail-ps kind sites callees blkidx rr preds deadf)` or nil.
// local
fn xa_air_ptw_analyze_fn(fn_: Val, all_names: Val) -> Val {
    let fname = xa_air_fn_name(fn_);
    let flen = fname.len();
    let attrs = xa_air_fn_attrs(fn_);
    let blocks = xa_air_fn_blocks(fn_);
    let nb = (if vecp(blocks) { blocks.len() } else { 0 });
    let elig = if (nb >= 2) {
        if al_truthy(&(xa_air_v_has_attr_p(attrs, "loop-opt"))) {
            (
                (!(al_truthy(&(xa_air_v_has_attr_p(attrs, "entry"))))) &&
                (
                    (!(al_truthy(&(xa_air_v_has_attr_p(attrs, "acr-preempt"))))) &&
                    (
                        (!(al_truthy(&(xa_air_v_has_attr_p(attrs, "wproof-calls"))))) &&
                        (
                            (!(al_truthy(&(xa_air_v_has_attr_p(attrs, "ffi-export"))))) &&
                            (
                                (!((flen >= 5) && al_truthy(&(string_eq_at(fname, al_wrap((flen - 5)), "__pwf"))))) &&
                                (
                                    (!(all_names.contains_key(concat(fname, "__pwf")))) &&
                                    (
                                        (!al_truthy(&(xa_air_ptw_has_pfx_p(map_keys(xa_air_fn_blkidx(fn_)))))) &&
                                        (!al_truthy(&(xa_air_ptw_has_pfx_p(map_keys(xa_air_fn_valtbl(fn_))))))
                                    )
                                )
                            )
                        )
                    )
                )
            )
        } else {
            None
        }
    } else {
        None
    };
    if (!al_truthy(&(elig))) {
        None
    } else {
        let vps = xa_air_ptw_pick_params(xa_air_blk_params(blocks[0]), 0, 2, None);
        if vps.is_none() {
            None
        } else {
            let blkidx = xa_air_fn_blkidx(fn_);
            let cfg = xa_air_pwf_cfg(blocks, 0, nb, blkidx, HashMap::new(), HashMap::new());
            let preds = head(cfg);
            let defs = xa_air_pwf_defs(blocks, 0, nb, None, 0, HashMap::new());
            let uses = xa_air_pwf_uses(blocks, 0, nb, HashMap::new());
            let sites = xa_air_pwf_sites(blocks, 0, nb, preds, defs, uses, blkidx, None);
            if (!al_truthy(&(xa_air_ptw_sites_kind_ok_p(sites)))) {
                None
            } else {
                let sk = xa_air_ptw_sites_kind(sites, None);
                if al_eq(sk, sym("mix")) {
                    None
                } else {
                    let deadf = xa_air_ptw_collect_deadf(sites, preds, HashMap::new());
                    let fboxm = xa_air_ptw_collect_fbox(sites, blocks, HashMap::new());
                    let sr = xa_air_ptw_scan_blks(blocks, 0, nb, deadf, fboxm, None);
                    if (!al_truthy(&(head(sr)))) {
                        None
                    } else {
                        let rr = xa_air_opt_blks_rpo(blocks, blkidx);
                        let p1 = vec![head(vps)];
                        let p2 = (if pairp(tail(vps)) { vec![head(tail(vps))] } else { None });
                        let plist = (if (sites.is_none() || p2.is_none()) { p1 } else { (if al_truthy(&(xa_air_ptw_local_sites_ok_p(head(rr), blocks, preds, deadf, sites, p1, sk))) { p1 } else { (if al_truthy(&(xa_air_ptw_local_sites_ok_p(head(rr), blocks, preds, deadf, sites, p2, sk))) { p2 } else { vps }) }) });
                        vec![fn_, plist, vps, sk, sites, tail(sr), blkidx, rr, preds, deadf]
                    }
                }
            }
        }
    }
}

// local
fn xa_air_ptw_collect(fns: Val, all_names: Val, acc: Val) -> Val {
    if fns.is_none() {
        acc
    } else {
        let r = xa_air_ptw_analyze_fn(head(fns), all_names);
        xa_air_ptw_collect(tail(fns), all_names, (if r.is_none() { acc } else { map_put(acc, xa_air_fn_name(head(fns)), r) }))
    }
}

// local
fn xa_air_ptw_prop_kind_callees(cs: Val, cands: Val, k: Val, maxnp: Val) -> Val {
    if cs.is_none() {
        cons(k, maxnp)
    } else {
        let cn = head(tail(head(cs)));
        let cr = cands.get(cn);
        let ck = (if cr.is_none() { None } else { cr[3] });
        let cnp = (if cr.is_none() { 1 } else { xa_list_len(cr[1]) });
        let nnp = (if (cnp > maxnp) { cnp } else { maxnp });
        if ck.is_none() {
            xa_air_ptw_prop_kind_callees(tail(cs), cands, k, nnp)
        } else if k.is_none() {
            xa_air_ptw_prop_kind_callees(tail(cs), cands, ck, nnp)
        } else if al_eq(k, ck) {
            xa_air_ptw_prop_kind_callees(tail(cs), cands, k, nnp)
        } else {
            cons(sym("mix"), nnp)
        }
    }
}

// local
fn xa_air_ptw_prop_kinds_step(ks: Val, cands: Val, chg: Val) -> Val {
    if ks.is_none() {
        cons(cands, chg)
    } else {
        let nm = head(ks);
        let r = cands.get(nm);
        let k0 = r[3];
        let pl0 = r[1];
        let vps = r[2];
        let pr = xa_air_ptw_prop_kind_callees(r[5], cands, k0, xa_list_len(pl0));
        let nk = head(pr);
        let nnp = tail(pr);
        let new_k = (if (k0.is_none() && (!nk.is_none()) && (!(al_eq(nk, sym("mix"))))) { nk } else { k0 });
        let new_pl = xa_air_ptw_infer_caller_pl(r[5], cands, vps, pl0, r[4], nnp);
        if ((!(al_eq(new_k, k0))) || (!(new_pl == pl0))) {
            xa_air_ptw_prop_kinds_step(tail(ks), map_put(cands, nm, vec![r[0], new_pl, vps, new_k, r[4], r[5], r[6], r[7], r[8], r[9]]), true)
        } else {
            xa_air_ptw_prop_kinds_step(tail(ks), cands, chg)
        }
    }
}

// local
fn xa_air_ptw_prop_kinds(cands: Val, rounds: Val) -> Val {
    if (rounds <= 0) {
        cands
    } else {
        let pr = xa_air_ptw_prop_kinds_step(map_keys(cands), cands, None);
        if al_truthy(&(tail(pr))) {
            xa_air_ptw_prop_kinds(head(pr), al_wrap((rounds - 1)))
        } else {
            head(pr)
        }
    }
}

/// Direct `call` callees must be in `cands` without external tailcall exits, or in `ro-fns`; `tailcall` may exit anywhere.
// local
fn xa_air_ptw_callees_in_p(cs: Val, cands: Val, ro_fns: Val, ext_tc: Val) -> Val {
    if cs.is_none() {
        true
    } else {
        let c = head(cs);
        let tag = head(c);
        let cn = head(tail(c));
        if al_eq(tag, sym("tc")) {
            xa_air_ptw_callees_in_p(tail(cs), cands, ro_fns, ext_tc)
        } else if ((cands.contains_key(cn) && (!ext_tc.contains_key(cn))) || ro_fns.contains_key(cn)) {
            xa_air_ptw_callees_in_p(tail(cs), cands, ro_fns, ext_tc)
        } else {
            None
        }
    }
}

// local
fn xa_air_ptw_prune_callees(ks: Val, cands: Val, ro_fns: Val, ext_tc: Val, chg: Val) -> Val {
    if ks.is_none() {
        cons(cands, chg)
    } else {
        let nm = head(ks);
        let r = cands.get(nm);
        if ((!r[3].is_none()) && al_truthy(&(xa_air_ptw_callees_in_p(r[5], cands, ro_fns, ext_tc)))) {
            xa_air_ptw_prune_callees(tail(ks), cands, ro_fns, ext_tc, chg)
        } else {
            xa_air_ptw_prune_callees(tail(ks), map_del(cands, nm), ro_fns, ext_tc, true)
        }
    }
}

/// True when every required writable param `(idx . _)` in `plist` has its call-site arg proven of kind `sk` in `st`.
/// For multi-param twins (`multi-p`), requires every writable arg to carry a non-nil, pairwise-distinct object provenance
/// root (so `v` and `v2 = l.copy v`, or unknown-origin call returns, cannot bypass disjointness on twin-to-twin calls).
// local
fn xa_air_ptw_call_args_ok_loop(plist: Val, cargs: Val, st: Val, sk: Val, multi_p: Val, seen: Val) -> Val {
    if plist.is_none() {
        true
    } else {
        let ca = nth(head(head(plist)), cargs);
        let cv = (if ca.is_none() { None } else { xa_air_pwf_var(ca) });
        let ve = (if cv.is_none() { None } else { st.get(cv) });
        let vr = xa_air_ptw_vroot(ve);
        if ((!cv.is_none()) &&
            al_eq(xa_air_ptw_vk(ve), sk) &&
            ((!al_truthy(&(multi_p))) || ((!vr.is_none()) && (!seen.contains_key(vr))))) {
            xa_air_ptw_call_args_ok_loop(tail(plist), cargs, st, sk, multi_p, (if al_truthy(&(multi_p)) { map_put(seen, vr, true) } else { seen }))
        } else {
            None
        }
    }
}

pub fn xa_air_ptw_call_args_ok_p(plist: Val, cargs: Val, st: Val, sk: Val) -> Val {
    xa_air_ptw_call_args_ok_loop(plist, cargs, st, sk, (pairp(plist) && pairp(tail(plist))), HashMap::new())
}

// local
fn xa_air_ptw_xfer_insts(insts: Val, i: Val, n: Val, st: Val, cands: Val, ro_fns: Val, retp: Val) -> Val {
    if (i >= n) {
        cons(true, st)
    } else {
        let ins = xa_air_v_inst_at(insts, i);
        let op = xa_air_pwf_op(ins);
        let args = xa_air_inst_args(ins);
        let dst = xa_air_pwf_dst(ins);
        if ((op == "l.copy") || (op == "h.refine")) {
            let v = (if pairp(args) { xa_air_pwf_var(head(args)) } else { None });
            let vk = (if v.is_none() { None } else { st.get(v) });
            let st1 = (if dst.is_none() { st } else { (if vk.is_none() { xa_air_pwf_kill(st, dst) } else { map_put(st, dst, vk) }) });
            xa_air_ptw_xfer_insts(insts, al_wrap((i + 1)), n, st1, cands, ro_fns, retp)
        } else if (op == "call") {
            let cn = xa_air_v_op_arg1(head(args)).to_string();
            let cr = cands.get(cn);
            if (!cr.is_none()) {
                if (!(al_truthy(&(xa_air_ptw_call_args_ok_p(cr[1], tail(args), st, cr[3]))))) {
                    cons(None, st)
                } else {
                    let rk = retp.get(cn);
                    let st1 = (if dst.is_none() { st } else { (if rk.is_none() { xa_air_pwf_kill(st, dst) } else { map_put(st, dst, cons(rk, None)) }) });
                    xa_air_ptw_xfer_insts(insts, al_wrap((i + 1)), n, st1, cands, ro_fns, retp)
                }
            } else if ro_fns.contains_key(cn) {
                xa_air_ptw_xfer_insts(insts, al_wrap((i + 1)), n, xa_air_ptw_kill_dsts(xa_air_inst_dsts(ins), st), cands, ro_fns, retp)
            } else {
                cons(None, st)
            }
        } else if ((op == "call.rt") && al_truthy(&(xa_air_ptw_fbip_rt_p(xa_air_v_callee_name(args))))) {
            let fk = xa_air_pwf_rt_kind(xa_air_v_callee_name(args));
            let v = (if (pairp(args) && pairp(tail(args))) { xa_air_pwf_var(nth(1, args)) } else { None });
            let ve = (if v.is_none() { None } else { st.get(v) });
            let ok = ((!v.is_none()) && al_eq(xa_air_ptw_vk(ve), fk));
            if (!al_truthy(&(ok))) {
                cons(None, st)
            } else {
                let st1 = (if dst.is_none() { st } else { map_put(st, dst, ve) });
                xa_air_ptw_xfer_insts(insts, al_wrap((i + 1)), n, st1, cands, ro_fns, retp)
            }
        } else {
            xa_air_ptw_xfer_insts(insts, al_wrap((i + 1)), n, xa_air_ptw_kill_dsts(xa_air_inst_dsts(ins), st), cands, ro_fns, retp)
        }
    }
}

// local
fn xa_air_ptw_kill_dsts(ds: Val, st: Val) -> Val {
    if ds.is_none() {
        st
    } else {
        xa_air_ptw_kill_dsts(tail(ds), xa_air_pwf_kill(st, xa_air_v_dst_name(head(ds))))
    }
}

// local
fn xa_air_ptw_meet_two(ks: Val, m1: Val, m2: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        let k = head(ks);
        let mv = xa_air_ptw_meet_val(m1.get(k), m2.get(k));
        xa_air_ptw_meet_two(tail(ks), m1, m2, (if mv.is_none() { acc } else { map_put(acc, k, mv) }))
    }
}

// local
fn xa_air_ptw_join_edges(es: Val, exits: Val, params: Val, pacc: Val, st_acc: Val, first_p: Val, strict_p: Val, deadf: Val) -> Val {
    if es.is_none() {
        cons(st_acc, pacc)
    } else {
        let e = head(es);
        let pr = nth(0, e);
        if deadf.contains_key(pr) {
            xa_air_ptw_join_edges(tail(es), exits, params, pacc, st_acc, first_p, strict_p, deadf)
        } else {
            let pst0 = exits.get(pr);
            if (pst0.is_none() && (!al_truthy(&(strict_p)))) {
                xa_air_ptw_join_edges(tail(es), exits, params, pacc, st_acc, first_p, strict_p, deadf)
            } else {
                let pst = (if pst0.is_none() { HashMap::new() } else { pst0 });
                let nst = if al_truthy(&(first_p)) {
                    pst
                } else {
                    xa_air_ptw_meet_two(map_keys(st_acc), st_acc, pst, HashMap::new())
                };
                let eargs = nth(2, e);
                let np = xa_air_ptw_join_pargs(params, eargs, pst, pacc, first_p, 0);
                xa_air_ptw_join_edges(tail(es), exits, params, np, nst, None, strict_p, deadf)
            }
        }
    }
}

// local
fn xa_air_ptw_join_pargs(params: Val, eargs: Val, pst: Val, pacc: Val, first_p: Val, idx: Val) -> Val {
    if (params.is_none() || eargs.is_none()) {
        pacc
    } else {
        let pn = xa_air_v_param_name(head(params));
        let av = xa_air_pwf_var(head(eargs));
        let ak = (if av.is_none() { None } else { pst.get(av) });
        let mv = (if al_truthy(&(first_p)) { ak } else { xa_air_ptw_meet_val(pacc.get(pn), ak) });
        let np = (if mv.is_none() { xa_air_pwf_kill(pacc, pn) } else { map_put(pacc, pn, mv) });
        xa_air_ptw_join_pargs(tail(params), tail(eargs), pst, np, first_p, al_wrap((idx + 1)))
    }
}

/// Remove every block parameter name from `st` before merging incoming edge-argument provenance.
// local
fn xa_air_ptw_kill_params(params: Val, st: Val) -> Val {
    if params.is_none() {
        st
    } else {
        xa_air_ptw_kill_params(tail(params), xa_air_pwf_kill(st, xa_air_v_param_name(head(params))))
    }
}

// local
fn xa_air_ptw_merge_params(ks: Val, pm: Val, st: Val) -> Val {
    if ks.is_none() {
        st
    } else {
        xa_air_ptw_merge_params(tail(ks), pm, map_put(st, head(ks), pm.get(head(ks))))
    }
}

// local
fn xa_air_ptw_walk_pass(rpo: Val, blocks: Val, preds: Val, deadf: Val, cands: Val, ro_fns: Val, retp: Val, exits: Val, entry_st: Val, strict_p: Val, ok_p: Val, ret_k: Val, ret_seen: Val) -> Val {
    if (rpo.is_none() || (!al_truthy(&(ok_p)))) {
        vec![ok_p, exits, ret_k, ret_seen]
    } else {
        let b = head(rpo);
        if deadf.contains_key(b) {
            xa_air_ptw_walk_pass(tail(rpo), blocks, preds, deadf, cands, ro_fns, retp, exits, entry_st, strict_p, ok_p, ret_k, ret_seen)
        } else {
            let blk = al_vec_ref(blocks, b);
            let es = preds.get(b);
            let bps = xa_air_blk_params(blk);
            let st0 = (if ((b == 0) && es.is_none()) { entry_st } else { (if (b == 0) { tail(xa_air_ptw_join_edges(es, exits, bps, entry_st, HashMap::new(), None, strict_p, deadf)) } else { {
                let jr = xa_air_ptw_join_edges(es, exits, bps, HashMap::new(), HashMap::new(), true, strict_p, deadf);
                xa_air_ptw_merge_params(map_keys(tail(jr)), tail(jr), xa_air_ptw_kill_params(bps, head(jr)))
            } }) });
            let insts = xa_air_blk_insts(blk);
            let xr = xa_air_ptw_xfer_insts(insts, 0, xa_air_v_ninsts(insts), st0, cands, ro_fns, retp);
            if (!al_truthy(&(head(xr)))) {
                vec![None, exits, None, None]
            } else {
                let st1 = tail(xr);
                let term = xa_air_blk_term(blk);
                let top = (if term.is_none() { "" } else { xa_air_term_op(term).to_string() });
                let targs = (if term.is_none() { None } else { xa_air_term_args(term) });
                if (top == "tailcall") {
                    let cn = xa_air_v_op_arg1(head(targs)).to_string();
                    let cr = cands.get(cn);
                    let tok = (if cr.is_none() { true } else { xa_air_ptw_call_args_ok_p(cr[1], tail(targs), st1, cr[3]) });
                    let rk = (if ((!cr.is_none()) && al_truthy(&(tok))) { retp.get(cn) } else { None });
                    let nrk = (if (!al_truthy(&(ret_seen))) { rk } else { (if al_eq(ret_k, rk) { ret_k } else { None }) });
                    xa_air_ptw_walk_pass(tail(rpo), blocks, preds, deadf, cands, ro_fns, retp, map_put(exits, b, st1), entry_st, strict_p, tok, nrk, true)
                } else if (top == "ret") {
                    let rv = (if (pairp(targs) && tail(targs).is_none()) { xa_air_pwf_var(head(targs)) } else { None });
                    let rk = (if rv.is_none() { None } else { xa_air_ptw_vk(st1.get(rv)) });
                    let nrk = (if (!al_truthy(&(ret_seen))) { rk } else { (if al_eq(ret_k, rk) { ret_k } else { None }) });
                    xa_air_ptw_walk_pass(tail(rpo), blocks, preds, deadf, cands, ro_fns, retp, map_put(exits, b, st1), entry_st, strict_p, true, nrk, true)
                } else {
                    xa_air_ptw_walk_pass(tail(rpo), blocks, preds, deadf, cands, ro_fns, retp, map_put(exits, b, st1), entry_st, strict_p, true, ret_k, ret_seen)
                }
            }
        }
    }
}

// local
fn xa_air_ptw_sites_ok_p(sites: Val, exits: Val) -> Val {
    if sites.is_none() {
        true
    } else {
        let s = head(sites);
        let st = exits.get(nth(0, s));
        if ((!st.is_none()) && al_eq(xa_air_ptw_vk(st.get(nth(4, s))), nth(5, s))) {
            xa_air_ptw_sites_ok_p(tail(sites), exits)
        } else {
            None
        }
    }
}

// local
fn xa_air_ptw_verify_fp(rpo: Val, blocks: Val, preds: Val, deadf: Val, sites: Val, cands: Val, ro_fns: Val, retp: Val, est: Val, exits: Val, prev_exits: Val, rounds: Val) -> Val {
    if (rounds <= 0) {
        cons(None, None)
    } else {
        let pr = xa_air_ptw_walk_pass(rpo, blocks, preds, deadf, cands, ro_fns, retp, exits, est, (!prev_exits.is_none()), true, None, None);
        if (!(al_truthy(&(nth(0, pr))))) {
            cons(None, None)
        } else {
            let nex = nth(1, pr);
            if ((!prev_exits.is_none()) && (nex == prev_exits)) {
                if al_truthy(&(xa_air_ptw_sites_ok_p(sites, nex))) {
                    vec![true, nth(2, pr), nex]
                } else {
                    cons(None, None)
                }
            } else {
                xa_air_ptw_verify_fp(rpo, blocks, preds, deadf, sites, cands, ro_fns, retp, est, nex, nex, al_wrap((rounds - 1)))
            }
        }
    }
}

// local
fn xa_air_ptw_verify_rec(rec: Val, cands: Val, ro_fns: Val, retp: Val) -> Val {
    let fn_ = rec[0];
    let blocks = xa_air_fn_blocks(fn_);
    let rpo = head(rec[7]);
    let preds = rec[8];
    let deadf = rec[9];
    let sites = rec[4];
    let est = xa_air_ptw_seed_est(rec[1], rec[3], HashMap::new());
    xa_air_ptw_verify_fp(rpo, blocks, preds, deadf, sites, cands, ro_fns, retp, est, HashMap::new(), None, 16)
}

// local
fn xa_air_ptw_gfp_step(ks: Val, cands: Val, ro_fns: Val, retp: Val, ncands: Val, nretp: Val, chg: Val) -> Val {
    if ks.is_none() {
        vec![ncands, nretp, chg]
    } else {
        let nm = head(ks);
        let r = cands.get(nm);
        let vr = xa_air_ptw_verify_rec(r, cands, ro_fns, retp);
        if (!al_truthy(&(head(vr)))) {
            xa_air_ptw_gfp_step(tail(ks), cands, ro_fns, retp, map_del(ncands, nm), xa_air_pwf_kill(nretp, nm), true)
        } else {
            let old_rk = retp.get(nm);
            let new_rk = nth(1, vr);
            let rk_chg = (!(al_eq(old_rk, new_rk)));
            let nr2 = (if new_rk.is_none() { xa_air_pwf_kill(nretp, nm) } else { map_put(nretp, nm, new_rk) });
            xa_air_ptw_gfp_step(tail(ks), cands, ro_fns, retp, ncands, nr2, (if al_truthy(&(chg)) { chg } else { rk_chg }))
        }
    }
}

// local
fn xa_air_ptw_init_retp(ks: Val, cands: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        let nm = head(ks);
        let r = cands.get(nm);
        let rets = xa_air_fn_rets(r[0]);
        xa_air_ptw_init_retp(tail(ks), cands, if (pairp(rets) && tail(rets).is_none() && (head(rets).to_string() == "val")) {
            map_put(acc, nm, r[3])
        } else {
            acc
        })
    }
}

// local
fn xa_air_ptw_gfp_pair(cands: Val, ro_fns: Val, retp: Val, rounds: Val) -> Val {
    if (cands.len() == 0) {
        cons(cands, retp)
    } else if (rounds <= 0) {
        cons(HashMap::new(), HashMap::new())
    } else {
        let ext_tc = xa_air_ptw_ext_tc_set(cands, ro_fns, HashMap::new(), 16);
        let p0 = xa_air_ptw_prune_callees(map_keys(cands), cands, ro_fns, ext_tc, None);
        let c1 = head(p0);
        let st = xa_air_ptw_gfp_step(map_keys(c1), c1, ro_fns, retp, c1, retp, tail(p0));
        if al_truthy(&(nth(2, st))) {
            xa_air_ptw_gfp_pair(nth(0, st), ro_fns, nth(1, st), al_wrap((rounds - 1)))
        } else {
            cons(nth(0, st), nth(1, st))
        }
    }
}

// local
fn xa_air_ptw_called_set(ks: Val, cands: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        xa_air_ptw_called_set(tail(ks), cands, xa_air_ptw_add_cs(cands.get(head(ks))[5], acc))
    }
}

// local
fn xa_air_ptw_add_cs(cs: Val, acc: Val) -> Val {
    if cs.is_none() {
        acc
    } else {
        xa_air_ptw_add_cs(tail(cs), map_put(acc, head(tail(head(cs))), true))
    }
}

// local
fn xa_air_ptw_select_twins(ks: Val, cands: Val, called: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        let nm = head(ks);
        let r = cands.get(nm);
        let fn_ = r[0];
        let blks = xa_air_fn_blocks(fn_);
        let worth = if called.contains_key(nm) {
            true
        } else {
            (if pairp(r[5]) { true } else { xa_air_ptw_has_loop_p(blks, 0, blks.len()) })
        };
        xa_air_ptw_select_twins(tail(ks), cands, called, (if al_truthy(&(worth)) { map_put(acc, nm, r) } else { acc }))
    }
}

/// Inline a cold 1-inst `rt_fbip_{i32,u8}_vec_set` fallback block inside `<fn>__pwf` into zero-alloc `nogc` AIR-L
/// matching `rt_fbip_i32_vec_set` (lines 1640-1658) and `rt_fbip_u8_vec_set` (lines 2021-2038) bit-for-bit.
// local
fn xa_air_ptw_nm(s: Val, fs: Val) -> Val {
    concat("ptw_", concat(s, concat("_", fs)))
}

/// Count occurrences of `(var vnm)` inside flat operand list `ops`.
// local
fn xa_air_ptw_count_var_ops(ops: Val, vnm: Val, n: Val) -> Val {
    if ops.is_none() {
        n
    } else {
        xa_air_ptw_count_var_ops(tail(ops), vnm, (if (xa_air_pwf_var(head(ops)) == vnm) { al_wrap((n + 1)) } else { n }))
    }
}

/// Return the integer use count of SSA name `vnm` in `uses`, or 0 when absent.
// local
fn xa_air_ptw_use_cnt(uses: Val, vnm: Val) -> Val {
    let c = uses.get(vnm);
    if c.is_none() {
        0
    } else {
        c
    }
}

// local
fn xa_air_ptw_expand_cold_fbip(blk: Val, b: Val, sk: Val, b_st: Val, uses: Val) -> Val {
    let insts = xa_air_blk_insts(blk);
    let term = xa_air_blk_term(blk);
    let targs = (if term.is_none() { None } else { xa_air_term_args(term) });
    if (!(al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "cold"))) &&
        xa_air_blk_params(blk).is_none() &&
        (xa_air_v_ninsts(insts) == 1) &&
        (!term.is_none()) &&
        (xa_air_term_op(term).to_string() == "jump") &&
        pairp(targs) &&
        tail(targs).is_none() &&
        al_eq(xa_air_v_op_tag(head(targs)), sym("blk-ref")))) {
        None
    } else {
        let ins = xa_air_v_inst_at(insts, 0);
        let args = xa_air_inst_args(ins);
        let dst = xa_air_pwf_dst(ins);
        let rtn = if ((xa_air_pwf_op(ins) == "call.rt") &&
                xa_air_inst_attrs(ins).is_none() &&
                (xa_list_len(args) == 4) &&
                (!dst.is_none())) {
            xa_air_v_callee_name(args)
        } else {
            None
        };
        let is_i32 = (al_eq(sk, sym("i32")) && (rtn == "rt_fbip_i32_vec_set"));
        let is_u8 = (al_eq(sk, sym("u8")) && (rtn == "rt_fbip_u8_vec_set"));
        let vnm = if (al_truthy(&(is_i32)) || al_truthy(&(is_u8))) {
            xa_air_pwf_var(nth(1, args))
        } else {
            None
        };
        let jops = xa_air_v_op_arg2(head(targs));
        if (!((al_truthy(&(is_i32)) || al_truthy(&(is_u8))) &&
            (!vnm.is_none()) &&
            (!b_st.is_none()) &&
            al_eq(xa_air_ptw_vk(b_st.get(vnm)), sk) &&
            (xa_air_ptw_use_cnt(uses, dst) == xa_air_ptw_count_var_ops(jops, dst, 0)))) {
            None
        } else {
            let v_op = nth(1, args);
            let idx_op = nth(2, args);
            let val_op = nth(3, args);
            let jbn = xa_air_v_op_arg1(head(targs));
            let jargs = xa_air_opt_subst_ops(jops, map_put(HashMap::new(), dst, v_op), None);
            let fs = b.to_string();
            let b_idx = xa_air_ptw_nm("idx", fs);
            let b_neg = xa_air_ptw_nm("neg", fs);
            let b_cv = xa_air_ptw_nm("cv", fs);
            let b_nv = xa_air_ptw_nm("nv", fs);
            let b_rg = xa_air_ptw_nm("rg", fs);
            let b_st_2 = xa_air_ptw_nm("st", fs);
            let b_oob = xa_air_ptw_nm("oob", fs);
            let b_ti = xa_air_ptw_nm("ti", fs);
            let b_rng = xa_air_ptw_nm("rng", fs);
            let v_wi = xa_air_ptw_nm("wi", fs);
            let v_itg = xa_air_ptw_nm("itg", fs);
            let v_iok = xa_air_ptw_nm("iok", fs);
            let v_i = xa_air_ptw_nm("i", fs);
            let v_n = xa_air_ptw_nm("n", fs);
            let v_ic = xa_air_ptw_nm("ic", fs);
            let v_i2 = xa_air_ptw_nm("i2", fs);
            let v_lt0 = xa_air_ptw_nm("lt0", fs);
            let v_u2 = xa_air_ptw_nm("u2", fs);
            let v_ok2 = xa_air_ptw_nm("ok2", fs);
            let v_bi = xa_air_ptw_nm("bi", fs);
            let v_wv = xa_air_ptw_nm("wv", fs);
            let v_vtg = xa_air_ptw_nm("vtg", fs);
            let v_vok = xa_air_ptw_nm("vok", fs);
            let v_big = xa_air_ptw_nm("big", fs);
            let v_iv = xa_air_ptw_nm("iv", fs);
            let v_tr = xa_air_ptw_nm("tr", fs);
            let v_sx = xa_air_ptw_nm("sx", fs);
            let v_rok = xa_air_ptw_nm("rok", fs);
            let b0 = xa_air_mk_blk(
                b,
                xa_air_blk_name(blk),
                None,
                xa_air_list_to_vec(
                    vec![
                        xa_air_mk_inst(vec![vec![v_wi, "i64"]], "l.val.bits", vec![idx_op], None, None, None),
                        xa_air_mk_inst(
                            vec![vec![v_itg, "i64"]],
                            "l.and",
                            vec![vec![sym("var"), v_wi], vec![sym("imm-i"), 7]],
                            None,
                            None,
                            None
                        ),
                        xa_air_mk_inst(
                            vec![vec![v_iok, "b1"]],
                            "l.eq",
                            vec![vec![sym("var"), v_itg], vec![sym("imm-i"), 0]],
                            None,
                            None,
                            None
                        )
                    ]
                ),
                xa_air_mk_term(
                    "br",
                    vec![vec![sym("var"), v_iok], vec![sym("blk-ref"), b_idx, None], vec![sym("blk-ref"), b_oob, None]],
                    None,
                    None
                ),
                vec!["cold"]
            );
            let b1 = xa_air_mk_blk(
                0,
                b_idx,
                None,
                xa_air_list_to_vec(
                    vec![
                        xa_air_mk_inst(
                            vec![vec![v_i, "i64"]],
                            "l.sar",
                            vec![vec![sym("var"), v_wi], vec![sym("imm-i"), 3]],
                            None,
                            None,
                            None
                        ),
                        xa_air_mk_inst(
                            vec![vec![v_n, "i64"]],
                            "l.load",
                            vec![vec![sym("imm-type"), "i64"], v_op, vec![sym("imm-i"), 3]],
                            None,
                            None,
                            None
                        ),
                        xa_air_mk_inst(
                            vec![vec![v_ic, "b1"]],
                            "l.ult",
                            vec![vec![sym("var"), v_i], vec![sym("var"), v_n]],
                            None,
                            None,
                            None
                        )
                    ]
                ),
                xa_air_mk_term(
                    "br",
                    vec![
                        vec![sym("var"), v_ic],
                        vec![sym("blk-ref"), b_cv, vec![vec![sym("var"), v_i]]],
                        vec![sym("blk-ref"), b_neg, None]
                    ],
                    None,
                    None
                ),
                vec!["cold"]
            );
            let b2 = xa_air_mk_blk(
                0,
                b_neg,
                None,
                xa_air_list_to_vec(
                    vec![
                        xa_air_mk_inst(
                            vec![vec![v_lt0, "b1"]],
                            "l.lt",
                            vec![vec![sym("var"), v_i], vec![sym("imm-i"), 0]],
                            None,
                            None,
                            None
                        )
                    ]
                ),
                xa_air_mk_term(
                    "br",
                    vec![
                        vec![sym("var"), v_lt0],
                        vec![sym("blk-ref"), xa_air_ptw_nm("ng2", fs), None],
                        vec![sym("blk-ref"), b_oob, None]
                    ],
                    None,
                    None
                ),
                vec!["cold"]
            );
            let b2b = xa_air_mk_blk(
                0,
                xa_air_ptw_nm("ng2", fs),
                None,
                xa_air_list_to_vec(
                    vec![
                        xa_air_mk_inst(
                            vec![vec![v_i2, "i64"]],
                            "l.add",
                            vec![vec![sym("var"), v_i], vec![sym("var"), v_n]],
                            None,
                            None,
                            None
                        ),
                        xa_air_mk_inst(
                            vec![vec![v_u2, "b1"]],
                            "l.ult",
                            vec![vec![sym("var"), v_i2], vec![sym("var"), v_n]],
                            None,
                            None,
                            None
                        )
                    ]
                ),
                xa_air_mk_term(
                    "br",
                    vec![
                        vec![sym("var"), v_u2],
                        vec![sym("blk-ref"), b_cv, vec![vec![sym("var"), v_i2]]],
                        vec![sym("blk-ref"), b_oob, None]
                    ],
                    None,
                    None
                ),
                vec!["cold"]
            );
            let b3 = xa_air_mk_blk(
                0,
                b_cv,
                vec![vec![v_bi, "i64", None]],
                xa_air_list_to_vec(
                    vec![
                        xa_air_mk_inst(vec![vec![v_wv, "i64"]], "l.val.bits", vec![val_op], None, None, None),
                        xa_air_mk_inst(
                            vec![vec![v_vtg, "i64"]],
                            "l.and",
                            vec![vec![sym("var"), v_wv], vec![sym("imm-i"), 7]],
                            None,
                            None,
                            None
                        ),
                        xa_air_mk_inst(
                            vec![vec![v_vok, "b1"]],
                            "l.eq",
                            vec![vec![sym("var"), v_vtg], vec![sym("imm-i"), 0]],
                            None,
                            None,
                            None
                        )
                    ]
                ),
                xa_air_mk_term(
                    "br",
                    vec![vec![sym("var"), v_vok], vec![sym("blk-ref"), b_rg, None], vec![sym("blk-ref"), b_nv, None]],
                    None,
                    None
                ),
                vec!["cold"]
            );
            let b4 = xa_air_mk_blk(
                0,
                b_nv,
                None,
                xa_air_list_to_vec(
                    vec![
                        xa_air_mk_inst(
                            vec![vec![v_big, "b1"]],
                            "l.eq",
                            vec![vec![sym("var"), v_vtg], vec![sym("imm-i"), 6]],
                            None,
                            None,
                            None
                        )
                    ]
                ),
                xa_air_mk_term(
                    "br",
                    vec![vec![sym("var"), v_big], vec![sym("blk-ref"), b_rng, None], vec![sym("blk-ref"), b_ti, None]],
                    None,
                    None
                ),
                vec!["cold"]
            );
            let b5 = xa_air_mk_blk(
                0,
                b_rg,
                None,
                xa_air_list_to_vec(
                    if al_truthy(&(is_i32)) {
                        vec![
                            xa_air_mk_inst(
                                vec![vec![v_iv, "i64"]],
                                "l.sar",
                                vec![vec![sym("var"), v_wv], vec![sym("imm-i"), 3]],
                                None,
                                None,
                                None
                            ),
                            xa_air_mk_inst(
                                vec![vec![v_tr, "i32"]],
                                "l.trunc",
                                vec![vec![sym("imm-type"), "i32"], vec![sym("var"), v_iv]],
                                None,
                                None,
                                None
                            ),
                            xa_air_mk_inst(
                                vec![vec![v_sx, "i64"]],
                                "l.sext",
                                vec![vec![sym("imm-type"), "i64"], vec![sym("var"), v_tr]],
                                None,
                                None,
                                None
                            ),
                            xa_air_mk_inst(
                                vec![vec![v_rok, "b1"]],
                                "l.eq",
                                vec![vec![sym("var"), v_sx], vec![sym("var"), v_iv]],
                                None,
                                None,
                                None
                            )
                        ]
                    } else {
                        vec![
                            xa_air_mk_inst(
                                vec![vec![v_iv, "i64"]],
                                "l.sar",
                                vec![vec![sym("var"), v_wv], vec![sym("imm-i"), 3]],
                                None,
                                None,
                                None
                            ),
                            xa_air_mk_inst(
                                vec![vec![v_rok, "b1"]],
                                "l.ule",
                                vec![vec![sym("var"), v_iv], vec![sym("imm-i"), 255]],
                                None,
                                None,
                                None
                            )
                        ]
                    }
                ),
                xa_air_mk_term(
                    "br",
                    vec![vec![sym("var"), v_rok], vec![sym("blk-ref"), b_st_2, None], vec![sym("blk-ref"), b_rng, None]],
                    None,
                    None
                ),
                vec!["cold"]
            );
            let b6 = xa_air_mk_blk(
                0,
                b_st_2,
                None,
                xa_air_list_to_vec(
                    if al_truthy(&(is_i32)) {
                        vec![
                            xa_air_mk_inst(
                                None,
                                "l.storex",
                                vec![
                                    vec![sym("imm-type"), "i32"],
                                    v_op,
                                    vec![sym("var"), v_bi],
                                    vec![sym("imm-i"), 4],
                                    vec![sym("imm-i"), 11],
                                    vec![sym("var"), v_tr]
                                ],
                                None,
                                None,
                                None
                            )
                        ]
                    } else {
                        vec![
                            xa_air_mk_inst(
                                vec![vec![v_tr, "i8"]],
                                "l.trunc",
                                vec![vec![sym("imm-type"), "i8"], vec![sym("var"), v_iv]],
                                None,
                                None,
                                None
                            ),
                            xa_air_mk_inst(
                                None,
                                "l.storex",
                                vec![
                                    vec![sym("imm-type"), "i8"],
                                    v_op,
                                    vec![sym("var"), v_bi],
                                    vec![sym("imm-i"), 1],
                                    vec![sym("imm-i"), 11],
                                    vec![sym("var"), v_tr]
                                ],
                                None,
                                None,
                                None
                            )
                        ]
                    }
                ),
                xa_air_mk_term("jump", vec![vec![sym("blk-ref"), jbn, jargs]], None, None),
                vec!["cold"]
            );
            let b7 = xa_air_mk_blk(
                0,
                b_oob,
                None,
                xa_air_list_to_vec(None),
                xa_air_mk_term("trap", vec![vec![sym("imm-sym"), "bounds"]], None, None),
                vec!["cold"]
            );
            let b8 = xa_air_mk_blk(
                0,
                b_ti,
                None,
                xa_air_list_to_vec(None),
                xa_air_mk_term("trap", vec![vec![sym("imm-sym"), "int"]], None, None),
                vec!["cold"]
            );
            let b9 = xa_air_mk_blk(
                0,
                b_rng,
                None,
                xa_air_list_to_vec(
                    vec![
                        xa_air_mk_inst(
                            None,
                            "call.rt",
                            vec![vec![sym("imm-sym"), (if al_truthy(&(is_i32)) { "rt_err_i32_rng" } else { "rt_err_u8_rng" })]],
                            None,
                            None,
                            None
                        )
                    ]
                ),
                xa_air_mk_term("unreachable", None, None, None),
                vec!["cold"]
            );
            cons(b0, vec![b1, b2, b2b, b3, b4, b5, b6, b7, b8, b9])
        }
    }
}

// local
fn xa_air_ptw_expand_cold_fbox(blk: Val, b: Val, sk: Val, b_st: Val, uses: Val) -> Val {
    let m = xa_air_ptw_match_fbox_cold(blk);
    let vnm = (if m.is_none() { None } else { xa_air_pwf_var(nth(1, m)) });
    if (m.is_none() ||
        (!(al_eq(nth(0, m), sk))) ||
        vnm.is_none() ||
        b_st.is_none() ||
        (!(al_eq(xa_air_ptw_vk(b_st.get(vnm)), sk))) ||
        (!(xa_air_ptw_use_cnt(uses, nth(7, m)) == 2)) ||
        (!(xa_air_ptw_use_cnt(uses, nth(8, m)) == 1)) ||
        (!(xa_air_ptw_use_cnt(uses, nth(4, m)) == xa_air_ptw_count_var_ops(nth(6, m), nth(4, m), 0)))) {
        None
    } else {
        let is_f64 = al_eq(nth(0, m), sym("f64"));
        let v_op = nth(1, m);
        let idx_op = nth(2, m);
        let fv_op = nth(3, m);
        let dst = nth(4, m);
        let jbn = nth(5, m);
        let jargs = xa_air_opt_subst_ops(nth(6, m), map_put(HashMap::new(), dst, v_op), None);
        let fs = b.to_string();
        let b_idx = xa_air_ptw_nm("fidx", fs);
        let b_neg = xa_air_ptw_nm("fneg", fs);
        let b_ng2 = xa_air_ptw_nm("fng2", fs);
        let b_st_2 = xa_air_ptw_nm("fst", fs);
        let b_oob = xa_air_ptw_nm("foob", fs);
        let v_wi = xa_air_ptw_nm("fwi", fs);
        let v_itg = xa_air_ptw_nm("fitg", fs);
        let v_iok = xa_air_ptw_nm("fiok", fs);
        let v_i = xa_air_ptw_nm("fi", fs);
        let v_n = xa_air_ptw_nm("fn", fs);
        let v_ic = xa_air_ptw_nm("fic", fs);
        let v_lt0 = xa_air_ptw_nm("flt0", fs);
        let v_i2 = xa_air_ptw_nm("fi2", fs);
        let v_u2 = xa_air_ptw_nm("fu2", fs);
        let v_bi = xa_air_ptw_nm("fbi", fs);
        let v_f32 = xa_air_ptw_nm("ff32", fs);
        let b0 = xa_air_mk_blk(
            b,
            xa_air_blk_name(blk),
            None,
            xa_air_list_to_vec(
                vec![
                    xa_air_mk_inst(vec![vec![v_wi, "i64"]], "l.val.bits", vec![idx_op], None, None, None),
                    xa_air_mk_inst(
                        vec![vec![v_itg, "i64"]],
                        "l.and",
                        vec![vec![sym("var"), v_wi], vec![sym("imm-i"), 7]],
                        None,
                        None,
                        None
                    ),
                    xa_air_mk_inst(
                        vec![vec![v_iok, "b1"]],
                        "l.eq",
                        vec![vec![sym("var"), v_itg], vec![sym("imm-i"), 0]],
                        None,
                        None,
                        None
                    )
                ]
            ),
            xa_air_mk_term(
                "br",
                vec![vec![sym("var"), v_iok], vec![sym("blk-ref"), b_idx, None], vec![sym("blk-ref"), b_oob, None]],
                None,
                None
            ),
            vec!["cold"]
        );
        let b1 = xa_air_mk_blk(
            0,
            b_idx,
            None,
            xa_air_list_to_vec(
                vec![
                    xa_air_mk_inst(
                        vec![vec![v_i, "i64"]],
                        "l.sar",
                        vec![vec![sym("var"), v_wi], vec![sym("imm-i"), 3]],
                        None,
                        None,
                        None
                    ),
                    xa_air_mk_inst(
                        vec![vec![v_n, "i64"]],
                        "l.load",
                        vec![vec![sym("imm-type"), "i64"], v_op, vec![sym("imm-i"), 3]],
                        None,
                        None,
                        None
                    ),
                    xa_air_mk_inst(
                        vec![vec![v_ic, "b1"]],
                        "l.ult",
                        vec![vec![sym("var"), v_i], vec![sym("var"), v_n]],
                        None,
                        None,
                        None
                    )
                ]
            ),
            xa_air_mk_term(
                "br",
                vec![
                    vec![sym("var"), v_ic],
                    vec![sym("blk-ref"), b_st_2, vec![vec![sym("var"), v_i]]],
                    vec![sym("blk-ref"), b_neg, None]
                ],
                None,
                None
            ),
            vec!["cold"]
        );
        let b2 = xa_air_mk_blk(
            0,
            b_neg,
            None,
            xa_air_list_to_vec(
                vec![
                    xa_air_mk_inst(
                        vec![vec![v_lt0, "b1"]],
                        "l.lt",
                        vec![vec![sym("var"), v_i], vec![sym("imm-i"), 0]],
                        None,
                        None,
                        None
                    )
                ]
            ),
            xa_air_mk_term(
                "br",
                vec![vec![sym("var"), v_lt0], vec![sym("blk-ref"), b_ng2, None], vec![sym("blk-ref"), b_oob, None]],
                None,
                None
            ),
            vec!["cold"]
        );
        let b2b = xa_air_mk_blk(
            0,
            b_ng2,
            None,
            xa_air_list_to_vec(
                vec![
                    xa_air_mk_inst(
                        vec![vec![v_i2, "i64"]],
                        "l.add",
                        vec![vec![sym("var"), v_i], vec![sym("var"), v_n]],
                        None,
                        None,
                        None
                    ),
                    xa_air_mk_inst(
                        vec![vec![v_u2, "b1"]],
                        "l.ult",
                        vec![vec![sym("var"), v_i2], vec![sym("var"), v_n]],
                        None,
                        None,
                        None
                    )
                ]
            ),
            xa_air_mk_term(
                "br",
                vec![
                    vec![sym("var"), v_u2],
                    vec![sym("blk-ref"), b_st_2, vec![vec![sym("var"), v_i2]]],
                    vec![sym("blk-ref"), b_oob, None]
                ],
                None,
                None
            ),
            vec!["cold"]
        );
        let b3 = xa_air_mk_blk(
            0,
            b_st_2,
            vec![vec![v_bi, "i64", None]],
            xa_air_list_to_vec(
                if al_truthy(&(is_f64)) {
                    vec![
                        xa_air_mk_inst(
                            None,
                            "l.storex",
                            vec![
                                vec![sym("imm-type"), "f64"],
                                v_op,
                                vec![sym("var"), v_bi],
                                vec![sym("imm-i"), 8],
                                vec![sym("imm-i"), 11],
                                fv_op
                            ],
                            None,
                            None,
                            None
                        )
                    ]
                } else {
                    vec![
                        xa_air_mk_inst(vec![vec![v_f32, "f32"]], "l.cvt.f32.f64", vec![fv_op], None, None, None),
                        xa_air_mk_inst(
                            None,
                            "l.storex",
                            vec![
                                vec![sym("imm-type"), "f32"],
                                v_op,
                                vec![sym("var"), v_bi],
                                vec![sym("imm-i"), 4],
                                vec![sym("imm-i"), 11],
                                vec![sym("var"), v_f32]
                            ],
                            None,
                            None,
                            None
                        )
                    ]
                }
            ),
            xa_air_mk_term("jump", vec![vec![sym("blk-ref"), jbn, jargs]], None, None),
            vec!["cold"]
        );
        let b4 = xa_air_mk_blk(
            0,
            b_oob,
            None,
            xa_air_list_to_vec(None),
            xa_air_mk_term("trap", vec![vec![sym("imm-sym"), "bounds"]], None, None),
            vec!["cold"]
        );
        cons(b0, vec![b1, b2, b2b, b3, b4])
    }
}

/// Inline a cold 1-inst `rt_fbip_u8_vec_set_u{16,32,56}` fallback block inside `<fn>__pwf` into zero-alloc `nogc`
/// AIR-L matching `rt_w1f_u8_set_word` bit-for-bit (unsigned bounds -> `bounds` trap, non-fixnum val -> `int` trap).
// local
fn xa_air_ptw_u8w_store_insts(width: Val, v_op: Val, v_bi: Val, v_iv: Val, fs: Val) -> Val {
    let v_t1 = xa_air_ptw_nm("wt1", fs);
    let v_s1 = xa_air_ptw_nm("ws1", fs);
    let v_t2 = xa_air_ptw_nm("wt2", fs);
    let v_s2 = xa_air_ptw_nm("ws2", fs);
    let v_t3 = xa_air_ptw_nm("wt3", fs);
    if (width == 2) {
        vec![
            xa_air_mk_inst(
                vec![vec![v_t1, "i16"]],
                "l.trunc",
                vec![vec![sym("imm-type"), "i16"], vec![sym("var"), v_iv]],
                None,
                None,
                None
            ),
            xa_air_mk_inst(
                None,
                "l.storex",
                vec![
                    vec![sym("imm-type"), "i16"],
                    v_op,
                    vec![sym("var"), v_bi],
                    vec![sym("imm-i"), 1],
                    vec![sym("imm-i"), 11],
                    vec![sym("var"), v_t1]
                ],
                None,
                None,
                None
            )
        ]
    } else if (width == 4) {
        vec![
            xa_air_mk_inst(
                vec![vec![v_t1, "i32"]],
                "l.trunc",
                vec![vec![sym("imm-type"), "i32"], vec![sym("var"), v_iv]],
                None,
                None,
                None
            ),
            xa_air_mk_inst(
                None,
                "l.storex",
                vec![
                    vec![sym("imm-type"), "i32"],
                    v_op,
                    vec![sym("var"), v_bi],
                    vec![sym("imm-i"), 1],
                    vec![sym("imm-i"), 11],
                    vec![sym("var"), v_t1]
                ],
                None,
                None,
                None
            )
        ]
    } else {
        vec![
            xa_air_mk_inst(
                vec![vec![v_t1, "i32"]],
                "l.trunc",
                vec![vec![sym("imm-type"), "i32"], vec![sym("var"), v_iv]],
                None,
                None,
                None
            ),
            xa_air_mk_inst(
                None,
                "l.storex",
                vec![
                    vec![sym("imm-type"), "i32"],
                    v_op,
                    vec![sym("var"), v_bi],
                    vec![sym("imm-i"), 1],
                    vec![sym("imm-i"), 11],
                    vec![sym("var"), v_t1]
                ],
                None,
                None,
                None
            ),
            xa_air_mk_inst(
                vec![vec![v_s1, "i64"]],
                "l.shr",
                vec![vec![sym("var"), v_iv], vec![sym("imm-i"), 32]],
                None,
                None,
                None
            ),
            xa_air_mk_inst(
                vec![vec![v_t2, "i16"]],
                "l.trunc",
                vec![vec![sym("imm-type"), "i16"], vec![sym("var"), v_s1]],
                None,
                None,
                None
            ),
            xa_air_mk_inst(
                None,
                "l.storex",
                vec![
                    vec![sym("imm-type"), "i16"],
                    v_op,
                    vec![sym("var"), v_bi],
                    vec![sym("imm-i"), 1],
                    vec![sym("imm-i"), 15],
                    vec![sym("var"), v_t2]
                ],
                None,
                None,
                None
            ),
            xa_air_mk_inst(
                vec![vec![v_s2, "i64"]],
                "l.shr",
                vec![vec![sym("var"), v_iv], vec![sym("imm-i"), 48]],
                None,
                None,
                None
            ),
            xa_air_mk_inst(
                vec![vec![v_t3, "i8"]],
                "l.trunc",
                vec![vec![sym("imm-type"), "i8"], vec![sym("var"), v_s2]],
                None,
                None,
                None
            ),
            xa_air_mk_inst(
                None,
                "l.storex",
                vec![
                    vec![sym("imm-type"), "i8"],
                    v_op,
                    vec![sym("var"), v_bi],
                    vec![sym("imm-i"), 1],
                    vec![sym("imm-i"), 17],
                    vec![sym("var"), v_t3]
                ],
                None,
                None,
                None
            )
        ]
    }
}

/// Inline a cold 1-inst `rt_fbip_u8_vec_set_u{16,32,56}` fallback block inside `<fn>__pwf` into zero-alloc `nogc`
/// AIR-L matching `rt_w1f_u8_set_word` error kinds/order (`bounds` on non-fix/OOB `off`, `int` on non-fix `val`).
// local
fn xa_air_ptw_expand_cold_u8w(blk: Val, b: Val, sk: Val, b_st: Val, uses: Val) -> Val {
    let insts = xa_air_blk_insts(blk);
    let term = xa_air_blk_term(blk);
    let targs = (if term.is_none() { None } else { xa_air_term_args(term) });
    if (!(al_eq(sk, sym("u8")) &&
        al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "cold"))) &&
        xa_air_blk_params(blk).is_none() &&
        (xa_air_v_ninsts(insts) == 1) &&
        (!term.is_none()) &&
        (xa_air_term_op(term).to_string() == "jump") &&
        pairp(targs) &&
        tail(targs).is_none() &&
        al_eq(xa_air_v_op_tag(head(targs)), sym("blk-ref")))) {
        None
    } else {
        let ins = xa_air_v_inst_at(insts, 0);
        let args = xa_air_inst_args(ins);
        let dst = xa_air_pwf_dst(ins);
        let rtn = if ((xa_air_pwf_op(ins) == "call.rt") &&
                xa_air_inst_attrs(ins).is_none() &&
                (xa_list_len(args) == 4) &&
                (!dst.is_none())) {
            xa_air_v_callee_name(args)
        } else {
            None
        };
        let w = (if (rtn == "rt_fbip_u8_vec_set_u16") { 2 } else { (if (rtn == "rt_fbip_u8_vec_set_u32") { 4 } else { (if (rtn == "rt_fbip_u8_vec_set_u56") { 7 } else { 0 }) }) });
        let vnm = (if (w > 0) { xa_air_pwf_var(nth(1, args)) } else { None });
        let jops = xa_air_v_op_arg2(head(targs));
        if (!((w > 0) &&
            (!vnm.is_none()) &&
            (!b_st.is_none()) &&
            al_eq(xa_air_ptw_vk(b_st.get(vnm)), sym("u8")) &&
            (xa_air_ptw_use_cnt(uses, dst) == xa_air_ptw_count_var_ops(jops, dst, 0)))) {
            None
        } else {
            let v_op = nth(1, args);
            let idx_op = nth(2, args);
            let val_op = nth(3, args);
            let jbn = xa_air_v_op_arg1(head(targs));
            let jargs = xa_air_opt_subst_ops(jops, map_put(HashMap::new(), dst, v_op), None);
            let fs = b.to_string();
            let b_i1 = xa_air_ptw_nm("wi1", fs);
            let b_i2 = xa_air_ptw_nm("wi2", fs);
            let b_cv = xa_air_ptw_nm("wcv", fs);
            let b_st_n = xa_air_ptw_nm("wst", fs);
            let b_oob = xa_air_ptw_nm("woob", fs);
            let b_ti = xa_air_ptw_nm("wti", fs);
            let v_wi = xa_air_ptw_nm("wwi", fs);
            let v_itg = xa_air_ptw_nm("wit", fs);
            let v_iok = xa_air_ptw_nm("wik", fs);
            let v_i = xa_air_ptw_nm("wi", fs);
            let v_n = xa_air_ptw_nm("wn", fs);
            let v_okn = xa_air_ptw_nm("won", fs);
            let v_lim = xa_air_ptw_nm("wlm", fs);
            let v_ic = xa_air_ptw_nm("wic", fs);
            let v_wv = xa_air_ptw_nm("wwv", fs);
            let v_vtg = xa_air_ptw_nm("wvt", fs);
            let v_vok = xa_air_ptw_nm("wvk", fs);
            let v_iv = xa_air_ptw_nm("wiv", fs);
            let b0 = xa_air_mk_blk(
                b,
                xa_air_blk_name(blk),
                None,
                xa_air_list_to_vec(
                    vec![
                        xa_air_mk_inst(vec![vec![v_wi, "i64"]], "l.val.bits", vec![idx_op], None, None, None),
                        xa_air_mk_inst(
                            vec![vec![v_itg, "i64"]],
                            "l.and",
                            vec![vec![sym("var"), v_wi], vec![sym("imm-i"), 7]],
                            None,
                            None,
                            None
                        ),
                        xa_air_mk_inst(
                            vec![vec![v_iok, "b1"]],
                            "l.eq",
                            vec![vec![sym("var"), v_itg], vec![sym("imm-i"), 0]],
                            None,
                            None,
                            None
                        )
                    ]
                ),
                xa_air_mk_term(
                    "br",
                    vec![vec![sym("var"), v_iok], vec![sym("blk-ref"), b_i1, None], vec![sym("blk-ref"), b_oob, None]],
                    None,
                    None
                ),
                vec!["cold"]
            );
            let b1 = xa_air_mk_blk(
                0,
                b_i1,
                None,
                xa_air_list_to_vec(
                    vec![
                        xa_air_mk_inst(
                            vec![vec![v_i, "i64"]],
                            "l.sar",
                            vec![vec![sym("var"), v_wi], vec![sym("imm-i"), 3]],
                            None,
                            None,
                            None
                        ),
                        xa_air_mk_inst(
                            vec![vec![v_n, "i64"]],
                            "l.load",
                            vec![vec![sym("imm-type"), "i64"], v_op, vec![sym("imm-i"), 3]],
                            None,
                            None,
                            None
                        ),
                        xa_air_mk_inst(
                            vec![vec![v_okn, "b1"]],
                            "l.ule",
                            vec![vec![sym("imm-i"), al_wrap((w - 1))], vec![sym("var"), v_n]],
                            None,
                            None,
                            None
                        )
                    ]
                ),
                xa_air_mk_term(
                    "br",
                    vec![vec![sym("var"), v_okn], vec![sym("blk-ref"), b_i2, None], vec![sym("blk-ref"), b_oob, None]],
                    None,
                    None
                ),
                vec!["cold"]
            );
            let b2 = xa_air_mk_blk(
                0,
                b_i2,
                None,
                xa_air_list_to_vec(
                    vec![
                        xa_air_mk_inst(
                            vec![vec![v_lim, "i64"]],
                            "l.sub",
                            vec![vec![sym("var"), v_n], vec![sym("imm-i"), al_wrap((w - 1))]],
                            None,
                            None,
                            None
                        ),
                        xa_air_mk_inst(
                            vec![vec![v_ic, "b1"]],
                            "l.ult",
                            vec![vec![sym("var"), v_i], vec![sym("var"), v_lim]],
                            None,
                            None,
                            None
                        )
                    ]
                ),
                xa_air_mk_term(
                    "br",
                    vec![vec![sym("var"), v_ic], vec![sym("blk-ref"), b_cv, None], vec![sym("blk-ref"), b_oob, None]],
                    None,
                    None
                ),
                vec!["cold"]
            );
            let b3 = xa_air_mk_blk(
                0,
                b_cv,
                None,
                xa_air_list_to_vec(
                    vec![
                        xa_air_mk_inst(vec![vec![v_wv, "i64"]], "l.val.bits", vec![val_op], None, None, None),
                        xa_air_mk_inst(
                            vec![vec![v_vtg, "i64"]],
                            "l.and",
                            vec![vec![sym("var"), v_wv], vec![sym("imm-i"), 7]],
                            None,
                            None,
                            None
                        ),
                        xa_air_mk_inst(
                            vec![vec![v_vok, "b1"]],
                            "l.eq",
                            vec![vec![sym("var"), v_vtg], vec![sym("imm-i"), 0]],
                            None,
                            None,
                            None
                        )
                    ]
                ),
                xa_air_mk_term(
                    "br",
                    vec![vec![sym("var"), v_vok], vec![sym("blk-ref"), b_st_n, None], vec![sym("blk-ref"), b_ti, None]],
                    None,
                    None
                ),
                vec!["cold"]
            );
            let b4 = xa_air_mk_blk(
                0,
                b_st_n,
                None,
                xa_air_list_to_vec(
                    cons(
                        xa_air_mk_inst(
                            vec![vec![v_iv, "i64"]],
                            "l.sar",
                            vec![vec![sym("var"), v_wv], vec![sym("imm-i"), 3]],
                            None,
                            None,
                            None
                        ),
                        xa_air_ptw_u8w_store_insts(w, v_op, v_i, v_iv, fs)
                    )
                ),
                xa_air_mk_term("jump", vec![vec![sym("blk-ref"), jbn, jargs]], None, None),
                vec!["cold"]
            );
            let b5 = xa_air_mk_blk(
                0,
                b_oob,
                None,
                xa_air_list_to_vec(None),
                xa_air_mk_term("trap", vec![vec![sym("imm-sym"), "bounds"]], None, None),
                vec!["cold"]
            );
            let b6 = xa_air_mk_blk(
                0,
                b_ti,
                None,
                xa_air_list_to_vec(None),
                xa_air_mk_term("trap", vec![vec![sym("imm-sym"), "int"]], None, None),
                vec!["cold"]
            );
            cons(b0, vec![b1, b2, b3, b4, b5, b6])
        }
    }
}

// local
fn xa_air_ptw_inline_cold_blks(blocks: Val, b: Val, nb: Val, sk: Val, name_st: Val, uses: Val, acc: Val, extra: Val) -> Val {
    if (b >= nb) {
        xa_air_list_to_vec(xa_append_fast(reverse(acc), extra))
    } else {
        let blk = al_vec_ref(blocks, b);
        let b_st = name_st.get(xa_air_blk_name(blk));
        let er0 = xa_air_ptw_expand_cold_fbip(blk, b, sk, b_st, uses);
        let er1 = (if er0.is_none() { xa_air_ptw_expand_cold_u8w(blk, b, sk, b_st, uses) } else { er0 });
        let er = (if er1.is_none() { xa_air_ptw_expand_cold_fbox(blk, b, sk, b_st, uses) } else { er1 });
        if er.is_none() {
            xa_air_ptw_inline_cold_blks(blocks, al_wrap((b + 1)), nb, sk, name_st, uses, cons(blk, acc), extra)
        } else {
            xa_air_ptw_inline_cold_blks(blocks, al_wrap((b + 1)), nb, sk, name_st, uses, cons(head(er), acc), xa_append_fast(extra, tail(er)))
        }
    }
}

/// Compute converged block-name -> proven-writable-vars map for `rec` on final `twins` (strictly fail-closed).
// local
fn xa_air_ptw_name_exits(blocks: Val, i: Val, nb: Val, exits: Val, acc: Val) -> Val {
    if (i >= nb) {
        acc
    } else {
        let st = exits.get(i);
        xa_air_ptw_name_exits(blocks, al_wrap((i + 1)), nb, exits, (if st.is_none() { acc } else { map_put(acc, xa_air_blk_name(al_vec_ref(blocks, i)), st) }))
    }
}

// local
fn xa_air_ptw_retarget_insts(insts: Val, i: Val, n: Val, twins: Val, acc: Val) -> Val {
    if (i >= n) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let ins = xa_air_v_inst_at(insts, i);
        let op = xa_air_pwf_op(ins);
        let args = xa_air_inst_args(ins);
        let nins = if ((op == "call") &&
                pairp(args) &&
                al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")) &&
                twins.contains_key(xa_air_v_op_arg1(head(args)).to_string())) {
            xa_air_mk_inst(
                xa_air_inst_dsts(ins),
                "call",
                cons(vec![sym("imm-sym"), concat(xa_air_v_op_arg1(head(args)).to_string(), "__pwf")], tail(args)),
                xa_air_inst_facts(ins),
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            )
        } else {
            ins
        };
        xa_air_ptw_retarget_insts(insts, al_wrap((i + 1)), n, twins, cons(nins, acc))
    }
}

// local
fn xa_air_ptw_retarget_blks(blocks: Val, b: Val, nb: Val, twins: Val, acc: Val) -> Val {
    if (b >= nb) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let blk = al_vec_ref(blocks, b);
        let insts = xa_air_blk_insts(blk);
        let ninsts = xa_air_ptw_retarget_insts(insts, 0, xa_air_v_ninsts(insts), twins, None);
        let term = xa_air_blk_term(blk);
        let top = (if term.is_none() { "" } else { xa_air_term_op(term).to_string() });
        let targs = (if term.is_none() { None } else { xa_air_term_args(term) });
        let nterm = if ((top == "tailcall") &&
                pairp(targs) &&
                al_eq(xa_air_v_op_tag(head(targs)), sym("imm-sym")) &&
                twins.contains_key(xa_air_v_op_arg1(head(targs)).to_string())) {
            xa_air_mk_term(
                "tailcall",
                cons(vec![sym("imm-sym"), concat(xa_air_v_op_arg1(head(targs)).to_string(), "__pwf")], tail(targs)),
                xa_air_term_src(term),
                xa_air_term_attrs(term)
            )
        } else {
            term
        };
        xa_air_ptw_retarget_blks(blocks, al_wrap((b + 1)), nb, twins, cons(
            xa_air_mk_blk(b, xa_air_blk_name(blk), xa_air_blk_params(blk), ninsts, nterm, xa_air_blk_attrs(blk)),
            acc
        ))
    }
}

// local
fn xa_air_ptw_all_decs(sites: Val, acc: Val) -> Val {
    if sites.is_none() {
        acc
    } else {
        xa_air_ptw_all_decs(tail(sites), cons(cons(head(sites), true), acc))
    }
}

// local
fn xa_air_ptw_has_kind_fact_p(fs: Val) -> Val {
    if fs.is_none() {
        None
    } else if (pairp(head(fs)) && (head(head(fs)).to_string() == "kind")) {
        true
    } else {
        xa_air_ptw_has_kind_fact_p(tail(fs))
    }
}

// local
fn xa_air_ptw_tag_param(ps: Val, idx: Val, pidx: Val, kstr: Val, acc: Val) -> Val {
    if ps.is_none() {
        reverse(acc)
    } else {
        let p = head(ps);
        xa_air_ptw_tag_param(tail(ps), al_wrap((idx + 1)), pidx, kstr, cons(
            if ((idx == pidx) &&
                    (!kstr.is_none()) &&
                    (!al_truthy(&(xa_air_ptw_has_kind_fact_p(xa_air_v_param_facts(p)))))) {
                vec![
                    xa_air_v_param_name(p),
                    xa_air_v_param_type(p),
                    cons(vec!["kind", kstr], xa_air_v_param_facts(p))
                ]
            } else {
                p
            },
            acc
        ))
    }
}

// local
fn xa_air_ptw_tag_b0(blocks: Val, pidx: Val, kstr: Val) -> Val {
    let b0 = blocks[0];
    let nb0 = xa_air_mk_blk(
        0,
        xa_air_blk_name(b0),
        xa_air_ptw_tag_param(xa_air_blk_params(b0), 0, pidx, kstr, None),
        xa_air_blk_insts(b0),
        xa_air_blk_term(b0),
        xa_air_blk_attrs(b0)
    );
    xa_air_ptw_replace_b0(blocks, 0, blocks.len(), nb0, None)
}

// local
fn xa_air_ptw_replace_b0(blocks: Val, i: Val, nb: Val, nb0: Val, acc: Val) -> Val {
    if (i >= nb) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        xa_air_ptw_replace_b0(blocks, al_wrap((i + 1)), nb, nb0, cons((if (i == 0) { nb0 } else { al_vec_ref(blocks, i) }), acc))
    }
}

// local
fn xa_air_ptw_twin_attrs(attrs: Val, acc: Val) -> Val {
    if attrs.is_none() {
        let res = reverse(acc);
        if al_truthy(&(xa_air_v_has_attr_p(res, "mod-local"))) {
            res
        } else {
            cons("mod-local", res)
        }
    } else {
        let a = head(attrs);
        if ((a == "entry") || (a == "ffi-export")) {
            xa_air_ptw_twin_attrs(tail(attrs), acc)
        } else {
            xa_air_ptw_twin_attrs(tail(attrs), cons(a, acc))
        }
    }
}

/// True when twin entry parameter `pname` holds proven kind `sk` on entry and every non-dead back-edge into `b0`.
// local
fn xa_air_ptw_b0_kind_ok_p(rec: Val, pname: Val, exits: Val) -> Val {
    let es = rec[8].get(0);
    let sk = rec[3];
    if es.is_none() {
        true
    } else {
        let b0 = xa_air_fn_blocks(rec[0])[0];
        let est = xa_air_ptw_seed_est(rec[1], sk, HashMap::new());
        let pm = tail(xa_air_ptw_join_edges(es, exits, xa_air_blk_params(b0), est, HashMap::new(), None, true, rec[9]));
        al_eq(xa_air_ptw_vk(pm.get(pname)), sk)
    }
}

/// Inside a `<fn>__pwf` twin's `lv-wdisp` loop-versioning dispatch block, fold `l.tc.load sandbox` to `0` and
/// `(call.rt rt_w1d_vec_writable (l.sub (l.val.bits V) 5))` to `1` when `V` is proven writable at block entry (`b-st`).
// local
fn xa_air_ptw_elide_wdisp_insts(insts: Val, i: Val, n: Val, b_st: Val, bits_m: Val, ob_m: Val, acc: Val) -> Val {
    if (i >= n) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let ins = xa_air_v_inst_at(insts, i);
        let op = xa_air_pwf_op(ins);
        let args = xa_air_inst_args(ins);
        let dst = xa_air_pwf_dst(ins);
        let bits_m1 = if ((op == "l.val.bits") &&
                pairp(args) &&
                (!dst.is_none()) &&
                (!xa_air_pwf_var(head(args)).is_none())) {
            map_put(bits_m, dst, xa_air_pwf_var(head(args)))
        } else {
            bits_m
        };
        let ob_m1 = if ((op == "l.sub") &&
                (xa_list_len(args) == 2) &&
                (!dst.is_none()) &&
                (nth(1, args) == vec![sym("imm-i"), 5]) &&
                (!xa_air_pwf_var(head(args)).is_none()) &&
                bits_m1.contains_key(xa_air_pwf_var(head(args)))) {
            map_put(ob_m, dst, bits_m1.get(xa_air_pwf_var(head(args))))
        } else {
            ob_m
        };
        let nins = (if ((op == "l.tc.load") &&
            (xa_list_len(args) == 2) &&
            (nth(1, args) == vec![sym("imm-sym"), "sandbox"]) &&
            (!dst.is_none())) { xa_air_mk_inst(
            xa_air_inst_dsts(ins),
            "l.add",
            vec![vec![sym("imm-i"), 0], vec![sym("imm-i"), 0]],
            None,
            None,
            None
        ) } else { (if ((op == "call.rt") &&
            (xa_list_len(args) == 2) &&
            (xa_air_v_callee_name(args) == "rt_w1d_vec_writable") &&
            (!dst.is_none()) &&
            (!((xa_air_pwf_var(nth(1, args))).is_none())) &&
            al_truthy(&({
                let vn = ob_m1.get(xa_air_pwf_var(nth(1, args)));
                ((!vn.is_none()) && b_st.contains_key(vn))
            }))) { xa_air_mk_inst(
            xa_air_inst_dsts(ins),
            "l.add",
            vec![vec![sym("imm-i"), 1], vec![sym("imm-i"), 0]],
            None,
            None,
            None
        ) } else { ins }) });
        xa_air_ptw_elide_wdisp_insts(insts, al_wrap((i + 1)), n, b_st, bits_m1, ob_m1, cons(nins, acc))
    }
}

/// Apply `xa-air-ptw-elide-wdisp-insts` to every `lv-wdisp` block of a `<fn>__pwf` twin.
// local
fn xa_air_ptw_elide_lv_wdisp(blocks: Val, i: Val, nb: Val, nst: Val, acc: Val) -> Val {
    if (i >= nb) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let blk = al_vec_ref(blocks, i);
        let b_st = if al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "lv-wdisp"))) {
            nst.get(xa_air_blk_name(blk))
        } else {
            None
        };
        let nblk = if b_st.is_none() {
            blk
        } else {
            {
                let insts = xa_air_blk_insts(blk);
                xa_air_mk_blk(
                    xa_air_blk_id(blk),
                    xa_air_blk_name(blk),
                    xa_air_blk_params(blk),
                    xa_air_ptw_elide_wdisp_insts(insts, 0, xa_air_v_ninsts(insts), b_st, HashMap::new(), HashMap::new(), None),
                    xa_air_blk_term(blk),
                    xa_air_blk_attrs(blk)
                )
            }
        };
        xa_air_ptw_elide_lv_wdisp(blocks, al_wrap((i + 1)), nb, nst, cons(nblk, acc))
    }
}

// local
fn xa_air_ptw_tag_plist(plist: Val, rec: Val, exits: Val, kstr: Val, bv: Val, nparams: Val) -> Val {
    if (plist.is_none() || kstr.is_none()) {
        cons(bv, nparams)
    } else {
        let p = head(plist);
        let pidx = head(p);
        let pnm = tail(p);
        if al_truthy(&(xa_air_ptw_b0_kind_ok_p(rec, pnm, exits))) {
            xa_air_ptw_tag_plist(tail(plist), rec, exits, kstr, xa_air_ptw_tag_b0(bv, pidx, kstr), xa_air_ptw_tag_param(nparams, 0, pidx, kstr, None))
        } else {
            xa_air_ptw_tag_plist(tail(plist), rec, exits, kstr, bv, nparams)
        }
    }
}

// local
fn xa_air_ptw_build_twin(rec: Val, twins: Val, conv: Val, ro_fns: Val, retp: Val) -> Val {
    let fn_ = rec[0];
    let vr = xa_air_ptw_verify_rec(rec, conv, ro_fns, retp);
    let kstr = (if al_truthy(&(head(vr))) { xa_air_ptw_kind_str(rec[3]) } else { None });
    let blocks0 = xa_air_fn_blocks(fn_);
    let nb = blocks0.len();
    let sites = rec[4];
    let uses = xa_air_pwf_uses(blocks0, 0, nb, HashMap::new());
    let bv1 = if sites.is_none() {
        blocks0
    } else {
        {
            let decs = xa_air_ptw_all_decs(sites, None);
            let sr = xa_air_pwf_rw_sites(
                decs,
                blocks0,
                uses,
                vec![0, None, xa_air_fn_valtbl(fn_), xa_air_fn_blkidx(fn_), HashMap::new()],
                HashMap::new(),
                None,
                nb
            );
            xa_air_pwf_assemble(blocks0, 0, nb, nth(1, sr), nth(2, sr), None)
        }
    };
    let bv2 = xa_air_ptw_retarget_blks(bv1, 0, bv1.len(), twins, None);
    let tr = if kstr.is_none() {
        cons(bv2, xa_air_fn_params(fn_))
    } else {
        xa_air_ptw_tag_plist(rec[1], rec, nth(2, vr), kstr, bv2, xa_air_fn_params(fn_))
    };
    let bv3 = head(tr);
    let nparams = tail(tr);
    let tfn0 = xa_air_mk_fn(
        concat(xa_air_fn_name(fn_), "__pwf"),
        nparams,
        xa_air_fn_rets(fn_),
        xa_air_fn_effects(fn_),
        xa_air_fn_caps(fn_),
        bv3,
        HashMap::new(),
        None,
        HashMap::new(),
        xa_air_ptw_twin_attrs(xa_air_fn_attrs(fn_), None)
    );
    let tfn1 = xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(tfn0, bv3));
    let nst = if al_truthy(&(head(vr))) {
        xa_air_ptw_name_exits(blocks0, 0, nb, nth(2, vr), HashMap::new())
    } else {
        HashMap::new()
    };
    let b1 = xa_air_fn_blocks(tfn1);
    let b1b = xa_air_ptw_elide_lv_wdisp(b1, 0, b1.len(), nst, None);
    let uses1 = xa_air_pwf_uses(b1b, 0, b1b.len(), HashMap::new());
    let b2 = xa_air_ptw_inline_cold_blks(b1b, 0, b1b.len(), rec[3], nst, uses1, None, None);
    let tfn2 = xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(tfn1, b2));
    xa_air_opt_l_cfg_dce(xa_air_opt_bw_fn(xa_air_opt_licm_fn(xa_air_opt_l_fn_core(xa_air_opt_l_cfg_dce(tfn2)))))
}

// local
fn xa_air_ptw_fresh_params(ps: Val, idx: Val, acc: Val) -> Val {
    if ps.is_none() {
        reverse(acc)
    } else {
        let p = head(ps);
        xa_air_ptw_fresh_params(tail(ps), al_wrap((idx + 1)), cons(vec![concat("ptw_p", idx.to_string()), xa_air_v_param_type(p), xa_air_v_param_facts(p)], acc))
    }
}

// local
fn xa_air_ptw_param_vars(ps: Val, acc: Val) -> Val {
    if ps.is_none() {
        reverse(acc)
    } else {
        xa_air_ptw_param_vars(tail(ps), cons(vec![sym("var"), xa_air_v_param_name(head(ps))], acc))
    }
}

// local
fn xa_air_ptw_shift_blks(blocks: Val, i: Val, nb: Val, off: Val, acc: Val) -> Val {
    if (i >= nb) {
        reverse(acc)
    } else {
        let b = al_vec_ref(blocks, i);
        xa_air_ptw_shift_blks(blocks, al_wrap((i + 1)), nb, off, cons(
            xa_air_mk_blk(
                al_wrap((i + off)),
                xa_air_blk_name(b),
                xa_air_blk_params(b),
                xa_air_blk_insts(b),
                xa_air_blk_term(b),
                xa_air_blk_attrs(b)
            ),
            acc
        ))
    }
}

// local
fn xa_air_ptw_wrap_orig(rec: Val) -> Val {
    let fn_ = rec[0];
    let blocks = xa_air_fn_blocks(fn_);
    let nb = blocks.len();
    let b0 = blocks[0];
    let b0n = xa_air_blk_name(b0);
    let wps = xa_air_ptw_fresh_params(xa_air_blk_params(b0), 0, None);
    let wvs = xa_air_ptw_param_vars(wps, None);
    let plist = rec[1];
    let sub = xa_air_pwf_subtag(rec[3]);
    let fbref = vec![sym("blk-ref"), b0n, wvs];
    let b_sb = xa_air_mk_blk(
        0,
        "ptw_sb",
        wps,
        xa_air_list_to_vec(
            vec![
                xa_air_mk_inst(
                    vec![vec!["ptw_sbv", "i64"]],
                    "l.tc.load",
                    vec![vec![sym("imm-type"), "i64"], vec![sym("imm-sym"), "sandbox"]],
                    None,
                    None,
                    None
                ),
                xa_air_mk_inst(
                    vec![vec!["ptw_sbc", "b1"]],
                    "l.ne",
                    vec![vec![sym("var"), "ptw_sbv"], vec![sym("imm-i"), 2]],
                    None,
                    None,
                    None
                )
            ]
        ),
        xa_air_mk_term(
            "br",
            vec![vec![sym("var"), "ptw_sbc"], vec![sym("blk-ref"), "ptw_tg", None], fbref],
            None,
            None
        ),
        None
    );
    let chks = xa_air_ptw_wrap_checks(plist, 0, 1, wvs, sub, fbref, None);
    let go_id = al_wrap((1 + al_wrap((3 * xa_list_len(plist)))));
    let b_go = xa_air_mk_blk(
        go_id,
        "ptw_go",
        None,
        xa_air_list_to_vec(None),
        xa_air_mk_term(
            "tailcall",
            cons(vec![sym("imm-sym"), concat(xa_air_fn_name(fn_), "__pwf")], wvs),
            None,
            None
        ),
        None
    );
    let hdr = cons(b_sb, xa_append_fast(chks, vec![b_go]));
    let nblks = xa_air_list_to_vec(xa_append_fast(hdr, xa_air_ptw_shift_blks(blocks, 0, nb, al_wrap((go_id + 1)), None)));
    let fn1 = xa_air_mk_fn(
        xa_air_fn_name(fn_),
        wps,
        xa_air_fn_rets(fn_),
        xa_air_fn_effects(fn_),
        xa_air_fn_caps(fn_),
        nblks,
        HashMap::new(),
        None,
        HashMap::new(),
        cons("ptw-wrap", xa_air_fn_attrs(fn_))
    );
    xa_air_opt_rebuild_fn(fn1, nblks)
}

/// Parallel-safe per-function PTW rewrite returning `(orig . twin-or-nil)`.
// local
fn xa_air_ptw_apply_one(t0: Val) -> Val {
    let fn_ = nth(0, t0);
    let twins = nth(1, t0);
    let r = twins.get(xa_air_fn_name(fn_));
    if r.is_none() {
        cons(fn_, None)
    } else {
        cons(xa_air_ptw_wrap_orig(r), xa_air_ptw_build_twin(r, twins, nth(2, t0), nth(3, t0), nth(4, t0)))
    }
}

// local
fn xa_air_ptw_mk_tasks(fns: Val, twins: Val, conv: Val, ro_fns: Val, retp: Val, acc: Val) -> Val {
    if fns.is_none() {
        xa_air_list_to_vec(reverse(acc))
    } else {
        xa_air_ptw_mk_tasks(tail(fns), twins, conv, ro_fns, retp, cons(vec![head(fns), twins, conv, ro_fns, retp], acc))
    }
}

// local
fn xa_air_ptw_unp(v: Vec<Val>, i: i64, n: i64, acc: Val, extra: Val) -> Val {
    if (i >= n) {
        xa_append_fast(reverse(acc), reverse(extra))
    } else {
        let p = al_vec_ref(v, i);
        xa_air_ptw_unp(v, al_wrap((i + 1)), n, cons(head(p), acc), (if tail(p).is_none() { extra } else { cons(tail(p), extra) }))
    }
}

// local
fn xa_air_ptw_apply_fns(fns: Val, twins: Val, conv: Val, ro_fns: Val, retp: Val, acc: Val, extra: Val) -> Val {
    if (acc.is_none() && (twins.len() >= 2)) {
        let rv = pmap_vec(xa_air_ptw_apply_one, xa_air_ptw_mk_tasks(fns, twins, conv, ro_fns, retp, None));
        xa_air_ptw_unp(rv, 0, rv.len(), None, None)
    } else if fns.is_none() {
        xa_append_fast(reverse(acc), reverse(extra))
    } else {
        let fn_ = head(fns);
        let r = twins.get(xa_air_fn_name(fn_));
        if r.is_none() {
            xa_air_ptw_apply_fns(tail(fns), twins, conv, ro_fns, retp, cons(fn_, acc), extra)
        } else {
            xa_air_ptw_apply_fns(tail(fns), twins, conv, ro_fns, retp, cons(xa_air_ptw_wrap_orig(r), acc), cons(xa_air_ptw_build_twin(r, twins, conv, ro_fns, retp), extra))
        }
    }
}

/// True when `fn` is a large (>= 120 blks) PTW fallback wrapper whose `ptw_go` block still tail-calls `<fn>__pwf`.
pub fn xa_air_ptw_cold_wrap_p(fn_: Val) -> bool {
    if al_truthy(&(xa_air_v_has_attr_p(xa_air_fn_attrs(fn_), "ptw-wrap"))) {
        {
            let blks = xa_air_fn_blocks(fn_);
            if vecp(blks) {
                if (blks.len() >= 120) {
                    {
                        let gid = xa_air_fn_blkidx(fn_).get("ptw_go");
                        if numberp(gid) {
                            if (gid >= 0) {
                                if (gid < blks.len()) {
                                    {
                                        let tm = xa_air_blk_term(al_vec_ref(blks, gid));
                                        let as_ = (if tm.is_none() { None } else { xa_air_term_args(tm) });
                                        (
                                            (!tm.is_none()) &&
                                            (
                                                (xa_air_term_op(tm).to_string() == "tailcall") &&
                                                (
                                                    pairp(as_) &&
                                                    (
                                                        al_eq(xa_air_v_op_tag(head(as_)), sym("imm-sym")) &&
                                                        (xa_air_v_op_arg1(head(as_)).to_string() == concat(xa_air_fn_name(fn_).to_string(), "__pwf"))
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
                } else {
                    None
                }
            } else {
                None
            }
        }
    } else {
        None
    }
}

/// Stamp `"pwf-reopt-done"` so repeated `xa-air-opt-l-fn-post-ro` calls skip re-running heavy `l-pwf-reopt` on >= 120-blk fns.
// local
fn xa_air_mark_pwf_reopt_done(fn_: Val) -> Val {
    let at = xa_air_fn_attrs(fn_);
    if al_truthy(&(xa_air_v_has_attr_p(at, "pwf-reopt-done"))) {
        fn_
    } else {
        xa_air_mk_fn(
            xa_air_fn_name(fn_),
            xa_air_fn_params(fn_),
            xa_air_fn_rets(fn_),
            xa_air_fn_effects(fn_),
            xa_air_fn_caps(fn_),
            xa_air_fn_blocks(fn_),
            xa_air_fn_valtbl(fn_),
            xa_air_fn_valord(fn_),
            xa_air_fn_blkidx(fn_),
            cons("pwf-reopt-done", at)
        )
    }
}

// local
fn xa_air_opt_l_pwf_reopt(fn_: Val) -> Val {
    let at = xa_air_fn_attrs(fn_);
    let nm = xa_air_fn_name(fn_);
    let nl = nm.len();
    let blks = xa_air_fn_blocks(fn_);
    if (al_truthy(&(xa_air_ptw_cold_wrap_p(fn_))) ||
        (al_truthy(&(xa_air_v_has_attr_p(at, "pwf-reopt-done"))) && vecp(blks) && (blks.len() >= 120))) {
        fn_
    } else if ((nl > 5) &&
        ((&nm[al_wrap((nl - 5))..nl] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "__pwf") &&
        al_truthy(&(xa_air_opt_loop_enabled_p(fn_)))) {
        let f0 = xa_air_opt_l_fn_core(xa_air_opt_br_select_fn(fn_));
        let f1 = xa_air_opt_licm_fn(f0);
        let f1b = (if al_eq(f1, f0) { f1 } else { xa_air_opt_licm_fn(xa_air_opt_l_fn_core(f1)) });
        let f2 = xa_air_opt_bw_fn(xa_air_opt_loop_fn(f1b));
        let f3 = xa_air_opt_br_select_fn(f2);
        let f4a = (if (al_eq(f2, f1b) && al_eq(f3, f2)) { f3 } else { xa_air_opt_l_fn_core(f3) });
        let f4 = (if al_eq(f4a, f3) { f3 } else { xa_air_opt_licm_fn(xa_air_opt_l_fn_core(f4a)) });
        xa_air_mark_pwf_reopt_done(xa_air_opt_l_o2_post(f4))
    } else if al_truthy(&(xa_air_opt_loop_enabled_p(fn_))) {
        let r = xa_air_opt_l_shl_factor_fn(fn_);
        xa_air_mark_pwf_reopt_done(if al_eq(r, fn_) {
            fn_
        } else {
            xa_air_opt_l_demanded_mask_fn(xa_air_opt_l_idx_disp_fn(xa_air_opt_l_ovf_cse_fn(r)))
        })
    } else {
        fn_
    }
}

/// True when a dominator of block `b` (up to `n` steps) proves `k <=u len(vr)` via `(br (l.ule (i k2) N) ...)` with `k2 >= k`.
pub fn xa_air_opt_bw_ule_dom_p(vr: Val, k: i64, b: i64, cx: Val, n: i64) -> Val {
    let p = cx[5].get(b);
    let tm = (if (p.is_none() || (p == b)) { None } else { xa_air_blk_term(xa_air_opt_bw_blk(p, cx)) });
    let as_ = (if tm.is_none() { None } else { xa_air_term_args(tm) });
    if (tm.is_none() || (n <= 0)) {
        None
    } else if ((xa_air_opt_licm_opstr(xa_air_term_op(tm)) == "br") &&
        (xa_list_len(as_) == 3) &&
        (xa_air_opt_bw_rid(nth(1, as_), cx) == b) &&
        (!(xa_air_opt_bw_rid(nth(2, as_), cx) == b)) &&
        (cx[3].get(b) == vec![p]) &&
        (xa_air_opt_loop_def_op(nth(0, as_), cx) == "l.ule") &&
        al_truthy(&({
            let ca = xa_air_opt_loop_def_args(nth(0, as_), cx);
            let k2 = (if (xa_list_len(ca) == 2) { xa_air_opt_loop_imm(nth(0, ca)) } else { None });
            if numberp(k2) {
                if (k2 >= k) {
                    if al_truthy(&(xa_air_opt_licm_var_p(nth(1, ca)))) {
                        (xa_air_opt_bw_count(nth(1, ca), p, cx) == vr)
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            }
        }))) {
        true
    } else {
        xa_air_opt_bw_ule_dom_p(vr, k, p, cx, al_wrap((n - 1)))
    }
}

pub fn xa_air_any_o2_non_size_p(fns: Val) -> Val {
    if fns.is_none() {
        None
    } else if al_truthy(&({
        let at = xa_air_fn_attrs(head(fns));
        if al_truthy(&(xa_air_v_has_attr_p(at, "loop-opt"))) {
            (!(al_truthy(&(xa_air_v_has_attr_p(at, "opt-size")))))
        } else {
            None
        }
    })) {
        true
    } else {
        xa_air_any_o2_non_size_p(tail(fns))
    }
}

// local
fn xa_air_fns_x64_tgt_p(fns: Val) -> Val {
    if fns.is_none() {
        None
    } else {
        let at = xa_air_fn_attrs(head(fns));
        (
            (!(al_truthy(&(xa_air_v_has_attr_p(at, "tgt-a64"))))) &&
            (!(al_truthy(&(xa_air_v_has_attr_p(at, "tgt-wasm")))))
        )
    }
}

pub fn xa_air_opt_l_fn_post_ro(fn_: Val, ro_fns: Val) -> Val {
    let f0 = xa_air_opt_br_select_fn(xa_air_opt_sb_batch_fn(xa_air_opt_lv_id_tramp_fn(xa_air_opt_l_pwf_reopt(xa_air_opt_pwf_fn_ro(fn_, ro_fns)))));
    if ((!al_truthy(&(xa_air_opt_loop_enabled_p(f0)))) || al_truthy(&(xa_air_ptw_cold_wrap_p(f0)))) {
        xa_air_wproof_l_check(f0)
    } else {
        let f1 = xa_air_opt_r1_sar3_fn(xa_air_opt_r1_dedup_phi_fn(f0));
        let f2 = xa_air_opt_r1_ult_add_fn(xa_air_opt_r1_unbox_lh_fn(f1));
        let f2b = (if al_eq(f2, f1) { f2 } else { xa_air_opt_r1_sar3_fn(f2) });
        let f3 = xa_air_opt_r1_untag_use_fn(xa_air_opt_r1_bce_win_fn(f2b));
        let f3b = (if al_eq(f3, f2b) { f3 } else { xa_air_opt_r1_sar3_fn(f3) });
        let f4 = xa_air_opt_r1_sink_br_fn(xa_air_opt_r2_post_dom_fn(f3b));
        let f5 = xa_air_opt_r1_load2_win_fn(f4);
        let f6 = (if al_eq(f5, f4) { f5 } else { xa_air_opt_r1_sink_br_fn(f5) });
        xa_air_wproof_l_check(xa_air_opt_r1_sink_cold_fn(f6))
    }
}

pub fn xa_air_opt_l_fn_post(fn_: Val) -> Val {
    xa_air_opt_l_fn_post_ro(fn_, None)
}

pub fn xa_air_opt_l_fns_pre_loop(fns: Val, acc: Val) -> Val {
    if fns.is_none() {
        reverse(acc)
    } else {
        xa_air_opt_l_fns_pre_loop(tail(fns), cons(xa_air_opt_l_fn_pre(head(fns)), acc))
    }
}

// local
fn xa_air_wproof_l_check_pre_ipa(fns: Val, acc: Val) -> Val {
    if fns.is_none() {
        reverse(acc)
    } else {
        let fn_ = head(fns);
        xa_air_wproof_l_check_pre_ipa(tail(fns), cons((if xa_air_wproof_calls_of(fn_).is_none() { fn_ } else { xa_air_wproof_l_check(fn_) }), acc))
    }
}

pub fn xa_air_ptw_post_fns_data(fns: Val, mod_data: Val) -> Val {
    let fns0 = xa_air_wproof_l_check_pre_ipa(fns, None);
    let o2_p = xa_air_any_o2_non_size_p(fns0);
    let fns1 = xa_air_opt_l_inline_ro_loop_fns(xa_air_ipa_len_range_l_mod(fns0, mod_data));
    let fns2 = if (al_truthy(&(o2_p)) && al_truthy(&(xa_air_fns_x64_tgt_p(fns1)))) {
        xa_air_ipa_svnm_promote_x64(fns1)
    } else {
        fns1
    };
    let p1 = xa_air_opt_l_inline_straight_mod(xa_air_ptw_post_fns_ro(fns2, xa_air_pwf_ro_fns(fns2, HashMap::new()), None));
    xa_air_wproof_l_check_pre_ipa((if al_truthy(&(o2_p)) { xa_air_opt_r2_post_mod_data(p1, mod_data) } else { p1 }), None)
}

// local
fn xa_air_ptw_post_par_task(t0: Val) -> Val {
    xa_air_opt_l_fn_post_ro(head(t0), tail(t0))
}

// local
fn xa_air_ptw_post_mk_tasks(fns: Val, ro_fns: Val, acc: Val) -> Val {
    if fns.is_none() {
        xa_air_list_to_vec(reverse(acc))
    } else {
        xa_air_ptw_post_mk_tasks(tail(fns), ro_fns, cons(cons(head(fns), ro_fns), acc))
    }
}

pub fn xa_air_ptw_post_fns_ro(fns: Val, ro_fns: Val, acc: Val) -> Val {
    if (acc.is_none() && (xa_list_len(fns) >= 8)) {
        xa_be_x64_vec_to_list(pmap_vec(xa_air_ptw_post_par_task, xa_air_ptw_post_mk_tasks(fns, ro_fns, None)))
    } else if fns.is_none() {
        reverse(acc)
    } else {
        xa_air_ptw_post_fns_ro(tail(fns), ro_fns, cons(xa_air_opt_l_fn_post_ro(head(fns), ro_fns), acc))
    }
}

pub fn xa_air_ptw_post_fns(fns: Val, acc: Val) -> Val {
    xa_air_ptw_post_fns_ro(fns, None, acc)
}

/// Exact floor arithmetic right shift of signed 64-bit `w` by `k` in `0..63` (safe for negative BigInts).
pub fn xa_air_dp_sar_exact(w: Val, k: i64) -> Val {
    if (k == 0) {
        w
    } else if (w >= 0) {
        al_div(w, xa_air_opt_kb_pow2(k))
    } else {
        let p2 = xa_air_opt_kb_pow2(k);
        (0 - al_div(((0 - w) + (p2 - 1)), p2))
    }
}

/// Extract signed lower bound from a `(range lo hi)` fact list, or nil.
// local
fn xa_air_opt_loop_range_lo(fs: Val) -> Val {
    if fs.is_none() {
        None
    } else if (pairp(head(fs)) &&
        (head(head(fs)).to_string() == "range") &&
        pairp(tail(head(fs))) &&
        numberp(nth(1, head(fs))) &&
        (!(f64p(nth(1, head(fs)))))) {
        nth(1, head(fs))
    } else {
        xa_air_opt_loop_range_lo(tail(fs))
    }
}

/// True when constant loop limit `lim` minus known IV lower bound is statically `< mt * c` (versioned loop is dead).
pub fn xa_air_opt_loop_short_trip_p(lim: Val, iv: Val, fx: Val, c: i64, mt: i64) -> Val {
    let lv = xa_air_opt_loop_imm(lim);
    if lv.is_none() {
        None
    } else {
        let pnm = iv[1];
        let pval = iv[2];
        let lo0 = xa_air_opt_loop_range_lo(xa_air_v_val_facts(pnm, fx[2]));
        let lo = (if lo0.is_none() { None } else { (if al_truthy(&(pval)) { (lo0 * 8) } else { lo0 }) });
        ((!lo.is_none()) && ((lv - lo) < al_wrap((mt * c))))
    }
}

/// Module-wide Proven-Writable Fast Twin pass on finalized AIR-L functions.
pub fn xa_air_ptw_mod_pass(fns: Val, mod_data: Val) -> Val {
    let all_names = xa_air_ptw_all_names(fns, HashMap::new());
    let ro_fns = xa_air_ptw_collect_leafs(fns, xa_air_pwf_ro_fns(fns, HashMap::new()));
    let c0 = xa_air_ptw_collect(fns, all_names, HashMap::new());
    if (c0.len() == 0) {
        fns
    } else {
        let c1 = xa_air_ptw_prop_kinds(c0, 6);
        let retp0 = xa_air_ptw_init_retp(map_keys(c1), c1, HashMap::new());
        let gp = xa_air_ptw_gfp_pair(c1, ro_fns, retp0, 12);
        let conv = head(gp);
        let retp = tail(gp);
        let called = xa_air_ptw_called_set(map_keys(conv), conv, HashMap::new());
        let twins = xa_air_ptw_select_twins(map_keys(conv), conv, called, HashMap::new());
        if (twins.len() == 0) {
            fns
        } else {
            xa_air_ptw_apply_fns(fns, twins, conv, ro_fns, retp, None, None)
        }
    }
}

// local
fn xa_be_x64_sw_ft_pro_pure_p(xs: Val) -> Val {
    if xs.is_none() {
        true
    } else {
        let ins = head(xs);
        let op = head(ins);
        if ((ins == vec![18, 5]) ||
            (ins == vec![1, 5, 4]) ||
            ((op == 20) && numberp(nth(1, ins))) ||
            ((op == 18) && al_truthy(&(xa_be_x64_sw_cs_reg_p(nth(1, ins))))) ||
            ((op == 12) && (nth(1, ins) == 4)) ||
            ((op == 3) &&
                (nth(1, ins) == 5) &&
                (nth(2, ins) < -8) &&
                al_truthy(&(xa_be_x64_sw_cs_reg_p(nth(3, ins))))) ||
            ((op == 142) && (nth(1, ins) == 5) && (nth(2, ins) < -8) && (nth(3, ins) == 7))) {
            xa_be_x64_sw_ft_pro_pure_p(tail(xs))
        } else {
            None
        }
    }
}

// local
fn xa_be_x64_sw_ft_inst_ok_p(ins: Val) -> Val {
    let op = head(ins);
    if (((op == 3) || (op == 136)) && (xa_list_len(ins) == 4)) {
        let b = nth(1, ins);
        let d = nth(2, ins);
        let src = nth(3, ins);
        (
            numberp(b) &&
            (
                numberp(d) &&
                (
                    numberp(src) &&
                    (
                        (!(b == 4)) &&
                        (
                            (!(b == 5)) &&
                            (
                                (!al_truthy(&(xa_be_x64_sw_cs_reg_p(b)))) &&
                                ((!(src == 4)) && ((!(src == 5)) && (!al_truthy(&(xa_be_x64_sw_cs_reg_p(src))))))
                            )
                        )
                    )
                )
            )
        )
    } else {
        let pi = xa_be_x64_sw_pure_info(ins, None);
        ((!pi.is_none()) && (((head(pi) & 61496) == 0) && ((tail(pi) & 61496) == 0)))
    }
}

// local
fn xa_be_x64_sw_ft_flags_dead_p(xs: Val, tails: Val, depth: Val) -> Val {
    if (xs.is_none() || (depth <= 0)) {
        None
    } else if al_truthy(&(xa_be_x64_peep_flags_dead_next_p(xs, None, 16))) {
        true
    } else {
        let ins = head(xs);
        let op = head(ins);
        if ((op == 0) || (op == 50) || (op == 51) || (op == 191)) {
            xa_be_x64_sw_ft_flags_dead_p(tail(xs), tails, depth)
        } else if ((op == 7) && al_truthy(&(xa_be_x64_peep_local_lbl_p(nth(1, ins))))) {
            let t2 = tails.get(nth(1, ins));
            if t2.is_none() {
                None
            } else {
                xa_be_x64_peep_flags_dead_next_p(t2, None, 16)
            }
        } else if ((!((xa_be_x64_sw_pure_info(ins, None)).is_none())) && (!(op == 76)) && (!(op == 140))) {
            xa_be_x64_sw_ft_flags_dead_p(tail(xs), tails, al_wrap((depth - 1)))
        } else {
            None
        }
    }
}

/// True when no branch, jump, RIP-relative label reference, or indirect switch jump in `xs` can reach `lbls`.
// local
fn xa_be_x64_sw_ft_no_ref_p(xs: Val, lbls: Val) -> Val {
    if (xs.is_none() || (lbls.len() == 0)) {
        true
    } else {
        let ins = head(xs);
        let op = head(ins);
        if (op == 60) {
            None
        } else if (((op == 5) || (op == 6) || (op == 15) || (op == 16)) && lbls.contains_key(nth(2, ins))) {
            None
        } else if (((op == 7) || (op == 8) || (op == 17)) && lbls.contains_key(nth(1, ins))) {
            None
        } else {
            xa_be_x64_sw_ft_no_ref_p(tail(xs), lbls)
        }
    }
}

// local
fn xa_be_x64_sw_ft_skip_epi(xs: Val, nrest: Val) -> Val {
    if xs.is_none() {
        None
    } else if ((nrest < 5) &&
        (head(head(xs)) == 2) &&
        (nth(2, head(xs)) == 5) &&
        (nth(3, head(xs)) < 0) &&
        al_truthy(&(xa_be_x64_sw_cs_reg_p(nth(1, head(xs)))))) {
        xa_be_x64_sw_ft_skip_epi(tail(xs), al_wrap((nrest + 1)))
    } else if ((head(xs) == vec![1, 4, 5]) &&
        pairp(tail(xs)) &&
        (nth(1, xs) == vec![19, 5]) &&
        pairp(tail(tail(xs))) &&
        (nth(2, xs) == vec![21])) {
        tail(tail(tail(xs)))
    } else {
        None
    }
}

/// True when neither `lslow` nor any `ft-br` target in `xs` points to a label inside `pfx-lbls`.
// local
fn xa_be_x64_sw_ft_brs_outside_p(xs: Val, lslow: Val, pfx_lbls: Val) -> Val {
    if pfx_lbls.contains_key(lslow) {
        None
    } else if xs.is_none() {
        true
    } else if (al_eq(head(head(xs)), sym("ft-br")) && pfx_lbls.contains_key(nth(2, head(xs)))) {
        None
    } else {
        xa_be_x64_sw_ft_brs_outside_p(tail(xs), lslow, pfx_lbls)
    }
}

// local
fn xa_be_x64_sw_ft_scan(xs: Val, k: Val, tails: Val, pfx_acc: Val, pfx_lbls: Val) -> Val {
    if (xs.is_none() || (k >= 32)) {
        None
    } else {
        let ins = head(xs);
        let r1 = tail(xs);
        let op = head(ins);
        if ((op == 0) && al_truthy(&(xa_be_x64_peep_local_lbl_p(nth(1, ins))))) {
            xa_be_x64_sw_ft_scan(r1, k, tails, cons(ins, pfx_acc), map_put(pfx_lbls, nth(1, ins), true))
        } else if ((op == 5) && al_truthy(&(xa_be_x64_peep_local_lbl_p(nth(2, ins))))) {
            let tgt = nth(2, ins);
            let has_lbl = (pairp(r1) && (head(head(r1)) == 0));
            let e0 = (if al_truthy(&(has_lbl)) { tail(r1) } else { r1 });
            let has_mv = (pairp(e0) && (head(e0) == vec![150, 224, 0]));
            let epi_in = (if al_truthy(&(has_mv)) { tail(e0) } else { e0 });
            let rem_after_epi = xa_be_x64_sw_ft_skip_epi(epi_in, 0);
            let ttail = tails.get(tgt);
            if ((!rem_after_epi.is_none()) &&
                (!ttail.is_none()) &&
                al_truthy(&(xa_be_x64_sw_ft_flags_dead_p(ttail, tails, 4))) &&
                al_truthy(&(xa_be_x64_sw_ft_no_ref_p((if al_truthy(&(has_lbl)) { r1 } else { rem_after_epi }), pfx_lbls))) &&
                al_truthy(&(xa_be_x64_sw_ft_brs_outside_p(pfx_acc, tgt, pfx_lbls)))) {
                vec![
                    reverse(pfx_acc),
                    nth(1, ins),
                    tgt,
                    (if al_truthy(&(has_lbl)) { r1 } else { rem_after_epi }),
                    has_mv
                ]
            } else if ((!ttail.is_none()) && al_truthy(&(xa_be_x64_sw_ft_flags_dead_p(ttail, tails, 4)))) {
                xa_be_x64_sw_ft_scan(r1, al_wrap((k + 1)), tails, cons(vec![sym("ft-br"), nth(1, ins), tgt], pfx_acc), pfx_lbls)
            } else {
                None
            }
        } else if al_truthy(&(xa_be_x64_sw_ft_inst_ok_p(ins))) {
            xa_be_x64_sw_ft_scan(r1, al_wrap((k + 1)), tails, cons(ins, pfx_acc), pfx_lbls)
        } else {
            None
        }
    }
}

// local
fn xa_be_x64_sw_ft_emit(xs: Val, pro: Val, cmod: Val, pfx_acc: Val, stubs_acc: Val) -> Val {
    if xs.is_none() {
        vec![reverse(pfx_acc), stubs_acc, cmod]
    } else {
        let ins = head(xs);
        if al_eq(head(ins), sym("ft-br")) {
            let lp = xa_cmod_label(".Lswf_", cmod);
            let slbl = head(lp);
            let st1 = cons(vec![7, nth(2, ins)], xa_rev_prepend(pro, cons(vec![0, slbl], stubs_acc)));
            xa_be_x64_sw_ft_emit(tail(xs), pro, tail(lp), cons(vec![5, nth(1, ins), slbl], pfx_acc), st1)
        } else {
            xa_be_x64_sw_ft_emit(tail(xs), pro, cmod, cons(ins, pfx_acc), stubs_acc)
        }
    }
}

pub fn xa_be_x64_sw_fallthrough_ret(ir: Val, pre_pro: Val, pro: Val, rest: Val, fr: Val, spill_m: Val, cmod: Val) -> Val {
    if (al_truthy(&(xa_be_x64_fr_counted_p(fr))) ||
        (!(spill_m == 0)) ||
        (xa_list_len(pro) > 16) ||
        (!al_truthy(&(xa_be_x64_sw_ft_pro_pure_p(pro))))) {
        cons(ir, cmod)
    } else {
        let tails = xa_be_x64_sw_local_tails(rest, HashMap::new());
        let sc = xa_be_x64_sw_ft_scan(rest, 0, tails, None, HashMap::new());
        if sc.is_none() {
            cons(ir, cmod)
        } else {
            let em = xa_be_x64_sw_ft_emit(nth(0, sc), pro, cmod, None, None);
            let pfx = nth(0, em);
            let stubs = reverse(nth(1, em));
            let cmod1 = nth(2, em);
            let win64_p = (if (!cmod.is_none()) { xa_tgt_win64_abi_p(xa_cmod_target_desc(cmod)) } else { None });
            if (al_truthy(&(win64_p)) && (!stubs.is_none())) {
                cons(ir, cmod)
            } else {
                let cc = nth(1, sc);
                let lslow = nth(2, sc);
                let rem = nth(3, sc);
                let has_mv = nth(4, sc);
                let lp = xa_cmod_label(".Lswp_", cmod1);
                let plbl = head(lp);
                let cmod2 = tail(lp);
                let fall_ok = (pairp(rem) && (head(rem) == vec![0, lslow]));
                let slow_hdr = if al_truthy(&(fall_ok)) {
                    cons(vec![0, plbl], pro)
                } else {
                    xa_append_fast(cons(vec![0, plbl], pro), vec![vec![7, lslow]])
                };
                let ret_seq = if al_truthy(&(has_mv)) {
                    vec![vec![5, cc, plbl], vec![150, 224, 0], vec![21]]
                } else {
                    vec![vec![5, cc, plbl], vec![21]]
                };
                let tail1 = (if stubs.is_none() { rem } else { xa_append_fast(rem, stubs) });
                let ir1 = xa_append_fast(
                    pre_pro,
                    xa_append_fast(pfx, xa_append_fast(ret_seq, xa_append_fast(slow_hdr, tail1)))
                );
                cons(ir1, cmod2)
            }
        }
    }
}

/// Match `(l.add (l.shl x 3) 8*k)` where `x` is a narrow `l.sext`/`l.zext` to `i64` (source width <= 32, so |x| <= 2^32)
/// and |8*k| <= 2^40, so `(x << 3) + 8*k` cannot wrap signed 64-bit and `(l.sar ... 3)` folds cleanly to `(l.add x k)`.
pub fn xa_air_opt_l_match_sar3_add(a0: Val, def_m: Val, valtbl: Val, blocks: Val) -> Val {
    if (!(al_eq(xa_air_v_op_tag(a0), sym("var")))) {
        None
    } else {
        let da = def_m.get(xa_air_v_op_arg1(a0));
        if (!(pairp(da) && al_eq(head(da), sym("add-imm")) && al_eq(xa_air_v_op_tag(nth(1, da)), sym("var")))) {
            None
        } else {
            let k8 = nth(2, da);
            let ds = def_m.get(xa_air_v_op_arg1(nth(1, da)));
            if (numberp(k8) &&
                (!f64p(k8)) &&
                (al_mod(k8, 8) == 0) &&
                (k8 >= -1099511627776) &&
                (k8 <= 1099511627775) &&
                pairp(ds) &&
                al_eq(head(ds), sym("shl")) &&
                (nth(2, ds) == 3) &&
                al_eq(xa_air_v_op_tag(nth(1, ds)), sym("var"))) {
                let xnm = xa_air_v_op_arg1(nth(1, ds));
                let ent = valtbl.get(xnm);
                let dty = (if (pairp(ent) && (!((nth(1, ent)).is_none()))) { (nth(1, ent)).to_string() } else { "" });
                let dop = (if (pairp(ent) && (!((nth(5, ent)).is_none()))) { (nth(5, ent)).to_string() } else { "" });
                let site = if ((dty == "i64") && ((dop == "l.sext") || (dop == "l.zext"))) {
                    xa_air_opt_licm_site(xnm, valtbl, blocks)
                } else {
                    None
                };
                let sargs = if ((!site.is_none()) && (!((nth(1, site)).is_none()))) {
                    xa_air_inst_args(nth(1, site))
                } else {
                    None
                };
                let src_op = (if (pairp(sargs) && al_eq(xa_air_v_op_tag(head(sargs)), sym("imm-type")) && pairp(tail(sargs))) { nth(1, sargs) } else { (if pairp(sargs) { head(sargs) } else { None }) });
                let sw = (if src_op.is_none() { 0 } else { xa_air_opt_kb_width(xa_air_v_op_type(src_op, valtbl)) });
                if ((sw > 0) && (sw <= 32)) {
                    cons(nth(1, ds), al_div(k8, 8))
                } else {
                    None
                }
            } else {
                None
            }
        }
    }
}

/// True when `a` is defined by `(l.add x y)` where one operand equals `b` and `srng` proves both `x, y >= 0`
/// with `hi(x) + hi(y) <= 2^63 - 1` (no unsigned 64-bit wrap), so `(l.ult a b)` is statically `'false`.
pub fn xa_air_dp_ult_nonneg_add_p(a: Val, b: Val, srng: Val, blocks: Val, valtbl: Val) -> Val {
    if (!(al_eq(xa_air_v_op_tag(a), sym("var")) && al_eq(xa_air_v_op_tag(b), sym("var")))) {
        None
    } else {
        let site = xa_air_opt_licm_site(xa_air_v_op_arg1(a), valtbl, blocks);
        if (site.is_none() || (nth(1, site)).is_none()) {
            None
        } else {
            let ins = nth(1, site);
            let args = xa_air_inst_args(ins);
            if (!((xa_air_inst_op(ins).to_string() == "l.add") && pairp(args) && pairp(tail(args)))) {
                None
            } else {
                let x = nth(0, args);
                let y = nth(1, args);
                let other = (if (x == b) { y } else { (if (y == b) { x } else { None }) });
                if other.is_none() {
                    None
                } else {
                    let ro = xa_air_opt_l_dp_op_srng(other, srng);
                    let rb = xa_air_opt_l_dp_op_srng(b, srng);
                    (
                        pairp(ro) &&
                        (
                            pairp(rb) &&
                            (
                                (!head(ro).is_none()) &&
                                (
                                    (head(ro) >= 0) &&
                                    (
                                        (!tail(ro).is_none()) &&
                                        (
                                            (!head(rb).is_none()) &&
                                            ((head(rb) >= 0) && ((!tail(rb).is_none()) && ((tail(ro) + tail(rb)) <= 9223372036854775807)))
                                        )
                                    )
                                )
                            )
                        )
                    )
                }
            }
        }
    }
}

/// Shared R2 fresh suffix allocator and memory-forwarding table helpers (placed here to keep `xa_air_fmt` < 3000 LOC).
pub fn xa_air_r2_sfx_free_p(keys: Val, sfx: Val, tbl: Val) -> Val {
    if keys.is_none() {
        true
    } else if tbl.contains_key(concat(head(keys), sfx)) {
        None
    } else {
        xa_air_r2_sfx_free_p(tail(keys), sfx, tbl)
    }
}

pub fn xa_air_r2_pick_sfx(pfx: Val, vkeys: Val, bkeys: Val, vt: Val, bi: Val, k: i64) -> Val {
    let sfx = concat(pfx, concat(number_to_string(k), "_"));
    if (al_truthy(&(xa_air_r2_sfx_free_p(vkeys, sfx, vt))) &&
        al_truthy(&(xa_air_r2_sfx_free_p(bkeys, sfx, bi)))) {
        sfx
    } else {
        xa_air_r2_pick_sfx(pfx, vkeys, bkeys, vt, bi, al_wrap((k + 1)))
    }
}

pub fn xa_air_r2m_ty_sz(ty: Val) -> i64 {
    if (pairp(ty) && (head(ty) == sym("vec")) && (nth(1, ty) == "f64") && (nth(2, ty) == 2)) {
        16
    } else if ((ty == "f64") || (ty == "i64") || (ty == "val")) {
        8
    } else if ((ty == "i32") || (ty == "f32")) {
        4
    } else if (ty == "i16") {
        2
    } else if (ty == "i8") {
        1
    } else {
        0
    }
}

pub fn xa_air_r2m_ty_key(ty: Val) -> String {
    if pairp(ty) {
        concat("v:", concat((nth(1, ty)).to_string(), concat(":", number_to_string(nth(2, ty)))))
    } else {
        ty.to_string()
    }
}

/// Keep ONLY entries on the EXACT SAME base SSA name whose byte range `[ed, ed+es)` is strictly disjoint from `[d, d+sz)`.
/// Every entry on any different base SSA name (may alias!) and every overlapping entry on the same base is DROPPED.
pub fn xa_air_r2m_kill(ent_list: Val, base: Val, d: i64, sz: i64, acc: Val) -> Val {
    if ent_list.is_none() {
        acc
    } else {
        let e = head(ent_list);
        let eb = nth(0, e);
        let ed = nth(2, e);
        let es = nth(3, e);
        let keep = ((eb == base) && ((ed >= al_wrap((d + sz))) || (d >= al_wrap((ed + es)))));
        xa_air_r2m_kill(tail(ent_list), base, d, sz, (if al_truthy(&(keep)) { cons(e, acc) } else { acc }))
    }
}

/// Transitively chase `sub-m` with cycle detection (fail-closed -> nil).
// local
fn xa_air_r2m_chase(op: Val, sm: Val, seen: Val, fuel: i64) -> Val {
    if (!(al_eq(xa_air_v_op_tag(op), sym("var")))) {
        op
    } else if (fuel <= 0) {
        None
    } else {
        let vn = xa_air_v_op_arg1(op);
        if seen.contains_key(vn) {
            None
        } else {
            let nx = sm.get(vn);
            if nx.is_none() {
                op
            } else {
                xa_air_r2m_chase(nx, sm, map_put(seen, vn, true), al_wrap((fuel - 1)))
            }
        }
    }
}

pub fn xa_air_r2m_flatten(ks: Val, sm: Val, lim: i64, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        let v = xa_air_r2m_chase(sm.get(head(ks)), sm, map_put(HashMap::new(), head(ks), true), lim);
        if v.is_none() {
            None
        } else {
            xa_air_r2m_flatten(tail(ks), sm, lim, map_put(acc, head(ks), v))
        }
    }
}

pub fn xa_air_r2m_find(ent_list: Val, base: Val, ty: Val, d: i64) -> Val {
    if ent_list.is_none() {
        None
    } else if ((nth(0, head(ent_list)) == base) &&
        (nth(1, head(ent_list)) == ty) &&
        (nth(2, head(ent_list)) == d)) {
        head(ent_list)
    } else {
        xa_air_r2m_find(tail(ent_list), base, ty, d)
    }
}

/// True when `attrs` contains only harmless fixnum-kind hints (`k0`/`k1`) or is nil.
pub fn xa_air_r2jt_attrs_ok_p(attrs: Val) -> Val {
    if attrs.is_none() {
        true
    } else if (pairp(head(attrs)) &&
        ((head(head(attrs)).to_string() == "k0") || (head(head(attrs)).to_string() == "k1"))) {
        xa_air_r2jt_attrs_ok_p(tail(attrs))
    } else {
        None
    }
}

pub fn xa_air_r2v_def_pos(insts: Vec<Val>, i: i64, n: i64, def_m: Val, pos_m: Val) -> Val {
    if (i >= n) {
        cons(def_m, pos_m)
    } else {
        let ins = al_vec_ref(insts, i);
        let ds = xa_air_inst_dsts(ins);
        if (pairp(ds) && tail(ds).is_none()) {
            let dn = xa_air_v_dst_name(head(ds));
            xa_air_r2v_def_pos(insts, al_wrap((i + 1)), n, map_put(def_m, dn, ins), map_put(pos_m, dn, i))
        } else {
            xa_air_r2v_def_pos(insts, al_wrap((i + 1)), n, def_m, pos_m)
        }
    }
}

pub fn xa_air_r2v_ro_pure_p(op: Val) -> Val {
    (
        (op == "l.fadd") ||
        (
            (op == "l.fsub") ||
            (
                (op == "l.fmul") ||
                (
                    (op == "l.fdiv") ||
                    (
                        (op == "l.fsqrt") ||
                        (
                            (op == "l.ffloor") ||
                            (
                                (op == "l.fceil") ||
                                (
                                    (op == "l.ftrunc") ||
                                    (
                                        (op == "l.add") ||
                                        (
                                            (op == "l.sub") ||
                                            (
                                                (op == "l.mul") ||
                                                (
                                                    (op == "l.bitcast") ||
                                                    (
                                                        (op == "l.val.bits") ||
                                                        (
                                                            (op == "l.fix.word") ||
                                                            (
                                                                (op == "h.const") ||
                                                                (
                                                                    (op == "v.add") ||
                                                                    (
                                                                        (op == "v.sub") ||
                                                                        (
                                                                            (op == "v.mul") ||
                                                                            ((op == "v.broadcast") || ((op == "v.pack") || ((op == "v.packh") || (op == "v.extract"))))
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

