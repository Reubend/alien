// [Alien pure view (rust) | 173 fns, 0 structs | 21 effectful]
// effects: spawn=2, pmap=2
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

/// Check whether a byte is Lisp whitespace recognized by the signature scanner (matches parse-lisp).
pub fn xal_is_lisp_ws(c: i64) -> bool {
    ((c == 32) || ((c == 10) || ((c == 9) || (c == 13))))
}

/// Check whether a byte delimits a Lisp atom token in the signature scanner.
pub fn xal_is_lisp_delim(c: i64) -> bool {
    al_or(
        xal_is_lisp_ws(c),
        || (
            (c == 40) ||
            ((c == 41) || ((c == 34) || ((c == 39) || ((c == 59) || ((c == 44) || (c == 96))))))
        )
    )
}

/// Skip a double-quoted Lisp string literal while respecting backslash escapes.
pub fn xal_skip_lisp_str(s: String, i: i64, n: i64) -> i64 {
    if (i >= n) {
        n
    } else {
        let c = al_at(s, i);
        if (c == 34) {
            al_wrap((i + 1))
        } else if (c == 92) {
            xal_skip_lisp_str(s, al_wrap((i + 2)), n)
        } else {
            xal_skip_lisp_str(s, al_wrap((i + 1)), n)
        }
    }
}

/// |...| symbol token (only at a token start, like the compiler's reader): runs to the matching unescaped `|`
/// (backslash escapes the next byte); an unterminated one runs to the end of the text.
pub fn xal_skip_bar_sym(s: String, i: i64, n: i64) -> i64 {
    if (i >= n) {
        n
    } else {
        let c = al_at(s, i);
        if (c == 124) {
            al_wrap((i + 1))
        } else if (c == 92) {
            xal_skip_bar_sym(s, al_wrap((i + 2)), n)
        } else {
            xal_skip_bar_sym(s, al_wrap((i + 1)), n)
        }
    }
}

/// Symbol name of a |...| token, decoded by the compiler's own reader (case folding and escapes included).
/// An unreadable token (unterminated) keeps its raw text.
pub fn xal_bar_name(raw: String) -> String {
    let r = try_parse_lisp(raw);
    if (al_eq(al_at(r, 0), sym("ok")) && pairp(al_at(r, 1)) && symbolp(head(al_at(r, 1)))) {
        (head(al_at(r, 1))).to_string()
    } else {
        raw
    }
}

/// Scan to the end of a Lisp atom and track whether any uppercase ASCII letter requires downcasing.
pub fn xal_scan_lisp_atom(s: String, i: i64, n: i64, has_up: bool) -> Val {
    if (i >= n) {
        (i, has_up)
    } else {
        let c = al_at(s, i);
        if al_truthy(&(xal_is_lisp_delim(c))) {
            (i, has_up)
        } else {
            xal_scan_lisp_atom(s, al_wrap((i + 1)), n, (if al_truthy(&(has_up)) { has_up } else { ((c >= 65) && (c <= 90)) }))
        }
    }
}

/// Map a capability name string (io, fs-ro, fs-rw, fs, net, exec, actors, jit, try, dyn, ffi) to its bitmask.
pub fn xal_cap_name_mask(c: String) -> i64 {
    if (c == "io") {
        1
    } else if (c == "fs-ro") {
        2
    } else if (c == "fs-rw") {
        4
    } else if (c == "fs") {
        6
    } else if (c == "net") {
        8
    } else if (c == "exec") {
        16
    } else if (c == "actors") {
        32
    } else if (c == "jit") {
        64
    } else if (c == "try") {
        128
    } else if (c == "dyn") {
        256
    } else if (c == "ffi") {
        512
    } else {
        0
    }
}

/// Convert a '!cap' token into its capability bitmask, or 0 if not a capability annotation.
pub fn xal_cap_tok_mask(tok: String) -> i64 {
    let n = tok.len();
    if ((n >= 2) && (al_at(tok, 0) == 33)) {
        xal_cap_name_mask((&tok[1..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
    } else {
        0
    }
}

/// Store a positive uniqueness/capability bitmask for name, deleting any stale zero entry.
pub fn xal_put_nonzero_mask(mp: XalIntmap, nm: String, mask: i64) -> XalIntmap {
    if (mask > 0) {
        map_put(mp, nm, mask)
    } else if mp.contains_key(nm) {
        map_del(mp, nm)
    } else {
        mp
    }
}

/// Record a top-level public or private defun signature and its uniqueness/capability masks.
pub fn xal_rec_defun(meta: Vec<Val>, umask: i64, cmask: i64, defuns: XalIntmap, ldefuns: XalIntmap, top_ord: Vec<XalStrintpair>, mst: Vec<Val>) -> Val {
    let kind = al_at(meta, 0);
    let name = al_at(meta, 1);
    let pc = al_at(meta, 2);
    if (kind == 1) {
        let uq1 = xal_put_nonzero_mask(al_at(mst, 9), name, umask);
        let cp1 = xal_put_nonzero_mask(al_at(mst, 11), name, cmask);
        (map_put(defuns, name, pc), ldefuns, cons(cons(name, pc), top_ord), map_put(map_put(mst, 9, uq1), 11, cp1))
    } else {
        (defuns, map_put(ldefuns, name, pc), top_ord, mst)
    }
}

/// Qualify module-local definitions as '<mod>/<name>' and promote exported defs to public signatures.
pub fn xal_finalize_mod_defs_loop(cur_mod: String, mexp: XalStrset, mdefs: XalVeclist, defuns: XalIntmap, ldefuns: XalIntmap, top_ord: Vec<XalStrintpair>, uniqs: XalIntmap, caps: XalIntmap) -> Val {
    if mdefs.is_none() {
        (defuns, ldefuns, top_ord, uniqs, caps)
    } else {
        let ent = head(mdefs);
        let kind = al_at(ent, 0);
        let raw = al_at(ent, 1);
        let ar = al_at(ent, 2);
        let umask = al_at(ent, 3);
        let cmask = al_at(ent, 4);
        let mangled = concat(cur_mod, "/", raw);
        let is_exp = (mexp.contains_key(raw) || (mexp.contains_key("*") || mexp.contains_key(":all")));
        if ((kind == 1) && al_truthy(&(is_exp))) {
            xal_finalize_mod_defs_loop(cur_mod, mexp, tail(mdefs), map_put(defuns, mangled, ar), ldefuns, cons(cons(mangled, ar), top_ord), xal_put_nonzero_mask(uniqs, mangled, umask), xal_put_nonzero_mask(caps, mangled, cmask))
        } else {
            xal_finalize_mod_defs_loop(cur_mod, mexp, tail(mdefs), defuns, map_put(ldefuns, mangled, ar), top_ord, uniqs, caps)
        }
    }
}

/// Build a set of raw unqualified function names defined inside the current (module ...) block.
pub fn xal_mdefs_raw_map(mdefs: XalVeclist, acc: XalUniqstrset) -> XalUniqstrset {
    if mdefs.is_none() {
        acc
    } else {
        xal_mdefs_raw_map(tail(mdefs), map_put(acc, al_at(head(mdefs), 1), true))
    }
}

/// Propagate unresolved module-body symbol references to top-level refs after excluding module-local defs.
pub fn xal_flush_mod_refs_loop(ks: XalStrlist, mraw: XalStrset, tr: XalStrset) -> XalStrset {
    if ks.is_none() {
        tr
    } else {
        let k = head(ks);
        xal_flush_mod_refs_loop(tail(ks), mraw, (if mraw.contains_key(k) { tr } else { map_put(tr, k, true) }))
    }
}

/// Flush deferred symbol references recorded inside a closed (module ...) block into unit-level references.
pub fn xal_flush_mod_refs(mst: Vec<Val>) -> XalStrset {
    let mrefs = al_at(mst, 13);
    if (mrefs.len() == 0) {
        al_at(mst, 12)
    } else {
        xal_flush_mod_refs_loop(map_keys(mrefs), xal_mdefs_raw_map(al_at(mst, 2), HashMap::new()), al_at(mst, 12))
    }
}

/// Record a parsed defun signature either at file scope or inside the active (module ...) accumulator.
pub fn xal_rec_form_def(kind: i64, name: String, pc: i64, umask: i64, cmask: i64, mst: Vec<Val>, defuns: XalIntmap, ldefuns: XalIntmap, top_ord: Vec<XalStrintpair>) -> Val {
    let cur_mod = al_at(mst, 0);
    let bmask = al_at(mst, 14);
    let mst0 = map_put(map_put(map_put(map_put(mst, 7, 0), 8, 0), 10, 0), 14, 0);
    if (cur_mod.len() == 0) {
        xal_rec_defun(vec![kind, name, pc], umask, cmask, defuns, ldefuns, top_ord, if (kind == 1) {
            map_put(mst0, 15, xal_put_nonzero_mask(al_at(mst0, 15), name, bmask))
        } else {
            mst0
        })
    } else {
        let nm2 = map_put(map_put(mst0, 2, cons(vec![kind, name, pc, umask, cmask, bmask], al_at(mst0, 2))), 3, map_put(al_at(mst0, 3), name, true));
        (defuns, ldefuns, top_ord, nm2)
    }
}

/// Append a length-prefixed token to the structural declaration fingerprint stream for cache invalidation.
pub fn xal_push_decl_tok(mst: Vec<Val>, tok: String) -> Vec<Val> {
    let acc = al_at(mst, 6);
    map_put(mst, 6, cons(tok, cons(bytes_u32(tok.len()), acc)))
}

/// Append sorted '<pfx><name>:<mask>' tokens into the declaration hash stream so mask changes invalidate caches.
pub fn xal_push_mask_decls_loop(pfx: String, keys: XalStrlist, mp: XalIntmap, acc: XalStrlist) -> XalStrlist {
    if keys.is_none() {
        acc
    } else {
        let k = head(keys);
        let tok = concat(pfx, k, ":", (al_map_get_or(mp, k, 0)).to_string());
        xal_push_mask_decls_loop(pfx, tail(keys), mp, cons(tok, cons(bytes_u32(tok.len()), acc)))
    }
}

/// Mark the start of a structural top-level declaration (macro/struct/data/import/export) in the fingerprint stream.
pub fn xal_decl_start(mst: Vec<Val>, kind: String) -> Vec<Val> {
    let cur_mod = al_at(mst, 0);
    xal_push_decl_tok(xal_push_decl_tok(mst, concat("@", cur_mod)), concat("(", kind))
}

/// Append sorted uniqueness and capability mask tokens to the declaration stream and return its SHA-256 hash.
pub fn xal_finish_scan_decls(u2: XalIntmap, c2: XalIntmap, mst: Vec<Val>) -> String {
    let ukeys = map_keys(u2);
    let drev1 = if ukeys.is_none() {
        al_at(mst, 6)
    } else {
        xal_push_mask_decls_loop("!u:", xal_sort_str_list(ukeys), u2, al_at(mst, 6))
    };
    let ckeys = map_keys(c2);
    let drev2 = if ckeys.is_none() {
        drev1
    } else {
        xal_push_mask_decls_loop("!c:", xal_sort_str_list(ckeys), c2, drev1)
    };
    let b2 = al_at(mst, 15);
    let bkeys = map_keys(b2);
    let drev3 = if bkeys.is_none() {
        drev2
    } else {
        xal_push_mask_decls_loop("!b:", xal_sort_str_list(bkeys), b2, drev2)
    };
    if drev3.is_none() {
        ""
    } else {
        xal_hash16(bytes_concat(reverse(drev3)))
    }
}

/// Check whether the signature scanner state is currently inspecting a defun's return-type or capability header.
pub fn xal_scan_in_hdr_p(hst: i64) -> bool {
    ((hst == 9) || ((hst == 10) || ((hst == 12) || ((hst == 13) || ((hst == 14) || (hst == 17))))))
}

/// Skip a string while preserving declaration tokens and closing any pending signature.
// local
fn xal_scan_string(s: String, i: i64, n: i64, depth: i64, hst: i64, hkind: i64, hname: String, pc: i64, defuns: XalIntmap, ldefuns: XalIntmap, top_ord: Vec<XalStrintpair>, refs: XalUniqstrset, mst: Vec<Val>, bdepth: i64) -> Vec<Val> {
    let ni = xal_skip_lisp_str(s, al_wrap((i + 1)), n);
    if (depth == bdepth) {
        xal_scan_loop(s, ni, n, depth, None, 0, 0, "", 0, defuns, ldefuns, top_ord, refs, mst)
    } else if (hst == 10) {
        xal_scan_loop(s, ni, n, depth, None, 12, hkind, hname, pc, defuns, ldefuns, top_ord, refs, mst)
    } else if al_truthy(&(xal_scan_in_hdr_p(hst))) {
        let (d2, ld2, to2, nmst) = xal_rec_form_def(hkind, hname, pc, al_at(mst, 7), (if ((hst == 14) || (hst == 17)) { al_at(mst, 10) } else { 0 }), mst, defuns, ldefuns, top_ord);
        xal_scan_loop(s, ni, n, depth, None, 0, 0, "", 0, d2, ld2, to2, refs, nmst)
    } else {
        let nmst0 = if ((hst == 8) || (hst == 7)) {
            xal_push_decl_tok(mst, (&s[i..ni] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
        } else {
            mst
        };
        let nmst = if ((hst == 4) && (depth == al_wrap((bdepth + 3)))) {
            {
                let ptok = al_at(nmst0, 8);
                let k = al_wrap((pc - 1));
                let is_bang = (
                    (ptok == 1) &&
                    ((al_wrap((ni - i)) >= 4) && ((al_at(s, al_wrap((i + 1))) == 33) && ((k >= 0) && (k < 60))))
                );
                let um0 = al_at(nmst0, 7);
                let um1 = if (al_truthy(&(is_bang)) && ((um0 & al_wrap((1 << (k & 63)))) == 0)) {
                    (um0 | al_wrap((1 << (k & 63))))
                } else {
                    um0
                };
                map_put(map_put(nmst0, 7, um1), 8, al_wrap((ptok + 1)))
            }
        } else {
            nmst0
        };
        let nhst = (if ((hst == 4) || (hst == 7) || (hst == 8) || (hst == 11)) { hst } else { 0 });
        xal_scan_loop(s, ni, n, depth, None, nhst, hkind, hname, pc, defuns, ldefuns, top_ord, refs, nmst)
    }
}

/// Advance over quote prefixes and record the implicit proper-list reference for splicing.
// local
fn xal_scan_quote(s: String, i: i64, n: i64, depth: i64, hst: i64, hkind: i64, hname: String, pc: i64, defuns: XalIntmap, ldefuns: XalIntmap, top_ord: Vec<XalStrintpair>, refs: XalUniqstrset, mst: Vec<Val>, bdepth: i64, c: i64, in_mod: bool) -> Vec<Val> {
    let is_spl = ((c == 44) && ((al_wrap((i + 1)) < n) && (al_at(s, al_wrap((i + 1))) == 64)));
    let ni = (if al_truthy(&(is_spl)) { al_wrap((i + 2)) } else { al_wrap((i + 1)) });
    let nrefs: XalUniqstrset = (if al_truthy(&(is_spl)) { map_put(refs, "xa-std-proper-list-p", true) } else { refs });
    let mst_s = if al_truthy(&(is_spl)) {
        if al_truthy(&(in_mod)) {
            map_put(mst, 13, map_put(al_at(mst, 13), "xa-std-proper-list-p", true))
        } else {
            map_put(mst, 12, map_put(al_at(mst, 12), "xa-std-proper-list-p", true))
        }
    } else {
        mst
    };
    if (depth == bdepth) {
        xal_scan_loop(s, ni, n, depth, ((c == 39) || (c == 96)), 0, 0, "", 0, defuns, ldefuns, top_ord, nrefs, mst_s)
    } else if al_truthy(&(xal_scan_in_hdr_p(hst))) {
        let (d2, ld2, to2, nmst) = xal_rec_form_def(hkind, hname, pc, al_at(mst_s, 7), (if ((hst == 14) || (hst == 17)) { al_at(mst_s, 10) } else { 0 }), mst_s, defuns, ldefuns, top_ord);
        xal_scan_loop(s, ni, n, depth, None, 0, 0, "", 0, d2, ld2, to2, nrefs, nmst)
    } else {
        let nmst0 = if ((hst == 8) || (hst == 7)) {
            xal_push_decl_tok(mst_s, (&s[i..ni] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
        } else {
            mst_s
        };
        let nmst = if ((hst == 4) && (depth == al_wrap((bdepth + 3)))) {
            map_put(nmst0, 8, al_wrap((al_at(nmst0, 8) + 1)))
        } else {
            nmst0
        };
        let nhst = (if ((hst == 4) || (hst == 7) || (hst == 8) || (hst == 11)) { hst } else { 0 });
        xal_scan_loop(s, ni, n, depth, None, nhst, hkind, hname, pc, defuns, ldefuns, top_ord, nrefs, nmst)
    }
}

/// Advance past a vector opener without treating it as an executable form head.
// local
fn xal_scan_vector(s: String, i: i64, n: i64, depth: i64, hst: i64, hkind: i64, hname: String, pc: i64, defuns: XalIntmap, ldefuns: XalIntmap, top_ord: Vec<XalStrintpair>, refs: XalUniqstrset, mst: Vec<Val>, bdepth: i64) -> Vec<Val> {
    if (depth == bdepth) {
        xal_scan_loop(s, al_wrap((i + 2)), n, al_wrap((depth + 1)), None, 0, 0, "", 0, defuns, ldefuns, top_ord, refs, mst)
    } else if al_truthy(&(xal_scan_in_hdr_p(hst))) {
        let (d2, ld2, to2, nmst) = xal_rec_form_def(hkind, hname, pc, al_at(mst, 7), (if (hst == 17) { al_at(mst, 10) } else { 0 }), mst, defuns, ldefuns, top_ord);
        xal_scan_loop(s, al_wrap((i + 2)), n, al_wrap((depth + 1)), None, 0, 0, "", 0, d2, ld2, to2, refs, nmst)
    } else {
        let nmst0 = (if ((hst == 7) || (hst == 8)) { xal_push_decl_tok(mst, "#(") } else { mst });
        let nmst = if ((hst == 4) && (depth == al_wrap((bdepth + 3)))) {
            map_put(nmst0, 8, al_wrap((al_at(nmst0, 8) + 1)))
        } else {
            nmst0
        };
        let nhst = (if ((hst == 4) || (hst == 7) || (hst == 8) || (hst == 11)) { hst } else { 0 });
        xal_scan_loop(s, al_wrap((i + 2)), n, al_wrap((depth + 1)), None, nhst, hkind, hname, pc, defuns, ldefuns, top_ord, refs, nmst)
    }
}

/// Enter a list and advance the form-head, parameter or capability scan state.
// local
fn xal_scan_open(s: String, i: i64, n: i64, depth: i64, tq: bool, hst: i64, hkind: i64, hname: String, pc: i64, defuns: XalIntmap, ldefuns: XalIntmap, top_ord: Vec<XalStrintpair>, refs: XalUniqstrset, mst: Vec<Val>, bdepth: i64) -> Vec<Val> {
    if (depth == bdepth) {
        if al_truthy(&(tq)) {
            xal_scan_loop(s, al_wrap((i + 1)), n, al_wrap((depth + 1)), None, 0, 0, "", 0, defuns, ldefuns, top_ord, refs, mst)
        } else {
            xal_scan_loop(s, al_wrap((i + 1)), n, al_wrap((depth + 1)), None, 1, 0, "", 0, defuns, ldefuns, top_ord, refs, mst)
        }
    } else if ((depth == al_wrap((bdepth + 1))) && (hst == 2)) {
        xal_scan_loop(s, al_wrap((i + 1)), n, al_wrap((depth + 1)), None, 15, hkind, "", 0, defuns, ldefuns, top_ord, refs, map_put(map_put(map_put(mst, 7, 0), 8, 0), 10, 0))
    } else if ((depth == al_wrap((bdepth + 2))) && (hst == 16)) {
        xal_scan_loop(s, al_wrap((i + 1)), n, al_wrap((depth + 1)), None, 18, hkind, hname, 0, defuns, ldefuns, top_ord, refs, mst)
    } else if ((depth == al_wrap((bdepth + 1))) && (hst == 3)) {
        xal_scan_loop(s, al_wrap((i + 1)), n, al_wrap((depth + 1)), None, 4, hkind, hname, 0, defuns, ldefuns, top_ord, refs, map_put(map_put(map_put(mst, 7, 0), 8, 0), 10, 0))
    } else if ((depth == al_wrap((bdepth + 2))) && (hst == 4)) {
        xal_scan_loop(s, al_wrap((i + 1)), n, al_wrap((depth + 1)), None, 4, hkind, hname, al_wrap((pc + 1)), defuns, ldefuns, top_ord, refs, map_put(mst, 8, 0))
    } else if ((depth == al_wrap((bdepth + 1))) && ((hst == 9) || (hst == 12))) {
        xal_scan_loop(s, al_wrap((i + 1)), n, al_wrap((depth + 1)), None, 13, hkind, hname, pc, defuns, ldefuns, top_ord, refs, map_put(mst, 10, 0))
    } else if ((depth == al_wrap((bdepth + 1))) && (hst == 10)) {
        xal_scan_loop(s, al_wrap((i + 1)), n, al_wrap((depth + 1)), None, 11, hkind, hname, pc, defuns, ldefuns, top_ord, refs, mst)
    } else if ((hst == 13) || (hst == 14) || (hst == 17)) {
        let (d2, ld2, to2, nmst) = xal_rec_form_def(hkind, hname, pc, al_at(mst, 7), (if (hst == 17) { al_at(mst, 10) } else { 0 }), mst, defuns, ldefuns, top_ord);
        xal_scan_loop(s, al_wrap((i + 1)), n, al_wrap((depth + 1)), None, 0, 0, "", 0, d2, ld2, to2, refs, nmst)
    } else {
        let nmst0 = (if ((hst == 7) || (hst == 8)) { xal_push_decl_tok(mst, "(") } else { mst });
        let nmst = if ((hst == 4) && (depth == al_wrap((bdepth + 3)))) {
            map_put(nmst0, 8, al_wrap((al_at(nmst0, 8) + 1)))
        } else {
            nmst0
        };
        let nhst = (if ((hst == 4) || (hst == 7) || (hst == 8) || (hst == 11)) { hst } else { 0 });
        xal_scan_loop(s, al_wrap((i + 1)), n, al_wrap((depth + 1)), None, nhst, hkind, hname, pc, defuns, ldefuns, top_ord, refs, nmst)
    }
}

/// Close a list, recording the completed header or flushing a completed module.
// local
fn xal_scan_close(s: String, i: i64, n: i64, depth: i64, hst: i64, hkind: i64, hname: String, pc: i64, defuns: XalIntmap, ldefuns: XalIntmap, top_ord: Vec<XalStrintpair>, refs: XalUniqstrset, mst: Vec<Val>, bdepth: i64, in_mod: bool, cur_mod: String) -> Vec<Val> {
    if (depth == 0) {
        xal_scan_loop(s, al_wrap((i + 1)), n, 0, None, 0, 0, "", 0, defuns, ldefuns, top_ord, refs, mst)
    } else if ((depth == 1) && al_truthy(&(in_mod))) {
        let (d2, ld2, to2, u2, c2) = xal_finalize_mod_defs_loop(cur_mod, al_at(mst, 1), reverse(al_at(mst, 2)), defuns, ldefuns, top_ord, al_at(mst, 9), al_at(mst, 11));
        let tr2 = xal_flush_mod_refs(mst);
        let __th_1 = xal_t18c_mod_bor(cur_mod, al_at(mst, 1), al_at(mst, 2), al_at(mst, 15));
        let __th_2 = map_put(map_put(map_put(map_put(map_put(map_put(map_put(map_put(map_put(map_put(map_put(mst, 0, ""), 1, HashMap::new()), 2, None), 7, 0), 8, 0), 9, u2), 10, 0), 11, c2), 12, tr2), 13, HashMap::new()), 15, __th_1);
        xal_scan_loop(s, al_wrap((i + 1)), n, 0, None, 0, 0, "", 0, d2, ld2, to2, refs, __th_2)
    } else if ((depth == al_wrap((bdepth + 2))) && (hst == 16)) {
        xal_scan_loop(s, al_wrap((i + 1)), n, al_wrap((depth - 1)), None, 3, hkind, hname, 0, defuns, ldefuns, top_ord, refs, map_put(map_put(map_put(mst, 7, 0), 8, 0), 10, 0))
    } else if ((depth == al_wrap((bdepth + 3))) && (hst == 18)) {
        xal_scan_loop(s, al_wrap((i + 1)), n, al_wrap((depth - 1)), None, 16, hkind, hname, 0, defuns, ldefuns, top_ord, refs, mst)
    } else if ((depth == al_wrap((bdepth + 2))) && (hst == 4)) {
        xal_scan_loop(s, al_wrap((i + 1)), n, al_wrap((depth - 1)), None, 9, hkind, hname, pc, defuns, ldefuns, top_ord, refs, map_put(mst, 10, 0))
    } else if ((depth == al_wrap((bdepth + 1))) && ((hst == 9) || (hst == 10) || (hst == 12) || (hst == 17))) {
        let (d2, ld2, to2, nmst) = xal_rec_form_def(hkind, hname, pc, al_at(mst, 7), 0, mst, defuns, ldefuns, top_ord);
        xal_scan_loop(s, al_wrap((i + 1)), n, al_wrap((depth - 1)), None, 0, 0, "", 0, d2, ld2, to2, refs, nmst)
    } else if ((depth == al_wrap((bdepth + 2))) && ((hst == 13) || (hst == 14))) {
        let cm = (if (hst == 14) { al_at(mst, 10) } else { 0 });
        if (cm > 0) {
            xal_scan_loop(s, al_wrap((i + 1)), n, al_wrap((depth - 1)), None, 17, hkind, hname, pc, defuns, ldefuns, top_ord, refs, map_put(mst, 10, cm))
        } else {
            let (d2, ld2, to2, nmst) = xal_rec_form_def(hkind, hname, pc, al_at(mst, 7), 0, mst, defuns, ldefuns, top_ord);
            xal_scan_loop(s, al_wrap((i + 1)), n, al_wrap((depth - 1)), None, 0, 0, "", 0, d2, ld2, to2, refs, nmst)
        }
    } else {
        let nd = al_wrap((depth - 1));
        let in_decl = ((hst == 6) || ((hst == 7) || (hst == 8)));
        let nmst = (if al_truthy(&(in_decl)) { xal_push_decl_tok(mst, ")") } else { mst });
        let nhst = (if ((hst == 4) && (nd >= al_wrap((bdepth + 2)))) { 4 } else { (if (hst == 11) { (if (nd >= al_wrap((bdepth + 2))) { 11 } else { 12 }) } else { (if ((hst == 7) && (nd >= al_wrap((bdepth + 1)))) { 7 } else { (if ((hst == 8) && (nd >= al_wrap((bdepth + 1)))) { 8 } else { 0 }) }) }) });
        xal_scan_loop(s, al_wrap((i + 1)), n, nd, None, nhst, hkind, hname, pc, defuns, ldefuns, top_ord, refs, nmst)
    }
}

/// Consume an atom in a return, capability or generic header, or resume scanning the body.
// local
fn xal_scan_atom_tail(s: String, e: i64, n: i64, depth: i64, hst: i64, hkind: i64, hname: String, pc: i64, defuns: XalIntmap, ldefuns: XalIntmap, top_ord: Vec<XalStrintpair>, nrefs: XalUniqstrset, mst_tr: Vec<Val>, is_sym: bool, tok: String) -> Vec<Val> {
    if (hst == 9) {
        if (al_truthy(&(is_sym)) && (tok == "->")) {
            xal_scan_loop(s, e, n, depth, None, 10, hkind, hname, pc, defuns, ldefuns, top_ord, nrefs, mst_tr)
        } else {
            let cm = (if al_truthy(&(is_sym)) { xal_cap_tok_mask(tok) } else { 0 });
            if (cm > 0) {
                xal_scan_loop(s, e, n, depth, None, 17, hkind, hname, pc, defuns, ldefuns, top_ord, nrefs, map_put(mst_tr, 10, cm))
            } else {
                let (d2, ld2, to2, nmst) = xal_rec_form_def(hkind, hname, pc, al_at(mst_tr, 7), 0, mst_tr, defuns, ldefuns, top_ord);
                xal_scan_loop(s, e, n, depth, None, 0, 0, "", 0, d2, ld2, to2, nrefs, nmst)
            }
        }
    } else if (hst == 10) {
        xal_scan_loop(s, e, n, depth, None, 12, hkind, hname, pc, defuns, ldefuns, top_ord, nrefs, mst_tr)
    } else if (hst == 11) {
        xal_scan_loop(s, e, n, depth, None, 11, hkind, hname, pc, defuns, ldefuns, top_ord, nrefs, mst_tr)
    } else if (hst == 12) {
        let cm = (if al_truthy(&(is_sym)) { xal_cap_tok_mask(tok) } else { 0 });
        if (cm > 0) {
            xal_scan_loop(s, e, n, depth, None, 17, hkind, hname, pc, defuns, ldefuns, top_ord, nrefs, map_put(mst_tr, 10, cm))
        } else {
            let (d2, ld2, to2, nmst) = xal_rec_form_def(hkind, hname, pc, al_at(mst_tr, 7), 0, mst_tr, defuns, ldefuns, top_ord);
            xal_scan_loop(s, e, n, depth, None, 0, 0, "", 0, d2, ld2, to2, nrefs, nmst)
        }
    } else if (hst == 13) {
        let cm = if (al_truthy(&(is_sym)) && (tok.len() >= 2) && (al_at(tok, 0) == 33)) {
            xal_cap_tok_mask(tok)
        } else {
            -1
        };
        if (cm >= 0) {
            xal_scan_loop(s, e, n, depth, None, 14, hkind, hname, pc, defuns, ldefuns, top_ord, nrefs, map_put(mst_tr, 10, cm))
        } else {
            let (d2, ld2, to2, nmst) = xal_rec_form_def(hkind, hname, pc, al_at(mst_tr, 7), 0, mst_tr, defuns, ldefuns, top_ord);
            xal_scan_loop(s, e, n, depth, None, 0, 0, "", 0, d2, ld2, to2, nrefs, nmst)
        }
    } else if (hst == 14) {
        let cm = if al_truthy(&(is_sym)) {
            (al_at(mst_tr, 10) | xal_cap_tok_mask(tok))
        } else {
            al_at(mst_tr, 10)
        };
        xal_scan_loop(s, e, n, depth, None, 14, hkind, hname, pc, defuns, ldefuns, top_ord, nrefs, map_put(mst_tr, 10, cm))
    } else if (hst == 15) {
        if (!al_truthy(&(is_sym))) {
            xal_scan_loop(s, e, n, depth, None, 0, 0, "", 0, defuns, ldefuns, top_ord, nrefs, mst_tr)
        } else {
            xal_scan_loop(s, e, n, depth, None, 16, hkind, tok, 0, defuns, ldefuns, top_ord, nrefs, map_put(map_put(map_put(mst_tr, 7, 0), 8, 0), 10, 0))
        }
    } else if (hst == 16) {
        if al_truthy(&(is_sym)) {
            xal_scan_loop(s, e, n, depth, None, 16, hkind, hname, 0, defuns, ldefuns, top_ord, nrefs, mst_tr)
        } else {
            xal_scan_loop(s, e, n, depth, None, 0, 0, "", 0, defuns, ldefuns, top_ord, nrefs, mst_tr)
        }
    } else if (hst == 18) {
        if al_truthy(&(is_sym)) {
            xal_scan_loop(s, e, n, depth, None, 18, hkind, hname, 0, defuns, ldefuns, top_ord, nrefs, mst_tr)
        } else {
            xal_scan_loop(s, e, n, depth, None, 0, 0, "", 0, defuns, ldefuns, top_ord, nrefs, mst_tr)
        }
    } else if (hst == 17) {
        let (d2, ld2, to2, nmst) = xal_rec_form_def(hkind, hname, pc, al_at(mst_tr, 7), al_at(mst_tr, 10), mst_tr, defuns, ldefuns, top_ord);
        xal_scan_loop(s, e, n, depth, None, 0, 0, "", 0, d2, ld2, to2, nrefs, nmst)
    } else {
        xal_scan_loop(s, e, n, depth, None, 0, 0, "", 0, defuns, ldefuns, top_ord, nrefs, mst_tr)
    }
}

/// Process form heads, parameters and module declarations after collecting atom references.
// local
fn xal_scan_atom_head(s: String, e: i64, n: i64, depth: i64, hst: i64, hkind: i64, hname: String, pc: i64, defuns: XalIntmap, ldefuns: XalIntmap, top_ord: Vec<XalStrintpair>, nrefs: XalUniqstrset, mst_tr: Vec<Val>, is_sym: bool, tok: String, bdepth: i64, in_mod: bool, is_int: bool, c: i64) -> Vec<Val> {
    if (depth == bdepth) {
        xal_scan_loop(s, e, n, depth, None, 0, 0, "", 0, defuns, ldefuns, top_ord, nrefs, mst_tr)
    } else if (hst == 1) {
        if ((tok == "defun") || (tok == "def")) {
            xal_scan_loop(s, e, n, depth, None, 2, 1, "", 0, defuns, ldefuns, top_ord, nrefs, mst_tr)
        } else if ((tok == "defun-local") || (tok == "def-")) {
            xal_scan_loop(s, e, n, depth, None, 2, 2, "", 0, defuns, ldefuns, top_ord, nrefs, mst_tr)
        } else if ((!al_truthy(&(in_mod))) && (tok == "module")) {
            xal_scan_loop(s, e, n, depth, None, 5, 0, "", 0, defuns, ldefuns, top_ord, nrefs, mst_tr)
        } else if (tok == "import") {
            xal_scan_loop(s, e, n, depth, None, 6, 0, "", 0, defuns, ldefuns, top_ord, nrefs, xal_decl_start(mst_tr, "import"))
        } else if (al_truthy(&(in_mod)) && (tok == "export")) {
            xal_scan_loop(s, e, n, depth, None, 7, 0, "", 0, defuns, ldefuns, top_ord, nrefs, xal_decl_start(mst_tr, "export"))
        } else if ((tok == "struct") ||
            (tok == "defstruct") ||
            (tok == "newtype") ||
            (tok == "data") ||
            (tok == "type") ||
            (tok == "trait") ||
            (tok == "impl") ||
            (tok == "defmacro") ||
            (tok == "extern-c") ||
            (tok == "export-c")) {
            xal_scan_loop(s, e, n, depth, None, 8, 0, "", 0, defuns, ldefuns, top_ord, nrefs, xal_decl_start(mst_tr, tok))
        } else {
            xal_scan_loop(s, e, n, depth, None, 0, 0, "", 0, defuns, ldefuns, top_ord, nrefs, mst_tr)
        }
    } else if (hst == 2) {
        if al_truthy(&(is_int)) {
            xal_scan_loop(s, e, n, depth, None, 0, 0, "", 0, defuns, ldefuns, top_ord, nrefs, mst_tr)
        } else {
            xal_scan_loop(s, e, n, depth, None, 3, hkind, tok, 0, defuns, ldefuns, top_ord, nrefs, map_put(map_put(map_put(map_put(mst_tr, 7, 0), 8, 0), 10, 0), 14, 0))
        }
    } else if (hst == 3) {
        if ((!(c == 124)) && (tok == "nil")) {
            xal_scan_loop(s, e, n, depth, None, 9, hkind, hname, 0, defuns, ldefuns, top_ord, nrefs, map_put(map_put(map_put(mst_tr, 7, 0), 8, 0), 10, 0))
        } else {
            xal_scan_loop(s, e, n, depth, None, 0, 0, "", 0, defuns, ldefuns, top_ord, nrefs, mst_tr)
        }
    } else if (hst == 4) {
        if (depth == al_wrap((bdepth + 2))) {
            let npc = (if (al_truthy(&(is_sym)) && (!(tok == "&rest"))) { al_wrap((pc + 1)) } else { pc });
            xal_scan_loop(s, e, n, depth, None, 4, hkind, hname, npc, defuns, ldefuns, top_ord, nrefs, mst_tr)
        } else {
            let nmst = (if (depth == al_wrap((bdepth + 3))) { {
                let ptok = al_at(mst_tr, 8);
                let k = al_wrap((pc - 1));
                let is_bang = if (ptok == 1) {
                    if al_truthy(&(is_sym)) {
                        ((tok.len() >= 2) && ((al_at(tok, 0) == 33) && ((k >= 0) && (k < 60))))
                    } else {
                        None
                    }
                } else {
                    None
                };
                let um0 = al_at(mst_tr, 7);
                let um1 = if (al_truthy(&(is_bang)) && ((um0 & al_wrap((1 << (k & 63)))) == 0)) {
                    (um0 | al_wrap((1 << (k & 63))))
                } else {
                    um0
                };
                map_put(map_put(mst_tr, 7, um1), 8, al_wrap((ptok + 1)))
            } } else { (if ((depth == al_wrap((bdepth + 4))) &&
                al_truthy(&(is_sym)) &&
                ((tok == "!unique") ||
                    (tok == "!vec") ||
                    (tok == "!map") ||
                    (tok == "!record") ||
                    (tok == "!i64-vec") ||
                    (tok == "!f64-vec") ||
                    (tok == "!f32-vec") ||
                    (tok == "!i32-vec") ||
                    (tok == "!u8-vec")) &&
                (al_at(mst_tr, 8) == 2)) { {
                let k = al_wrap((pc - 1));
                let um0 = al_at(mst_tr, 7);
                let um1 = if ((k >= 0) && (k < 60) && ((um0 & al_wrap((1 << (k & 63)))) == 0)) {
                    (um0 | al_wrap((1 << (k & 63))))
                } else {
                    um0
                };
                map_put(mst_tr, 7, um1)
            } } else { mst_tr }) });
            xal_scan_loop(s, e, n, depth, None, 4, hkind, hname, pc, defuns, ldefuns, top_ord, nrefs, map_put(nmst, 14, xal_t18c_scan_bor_bit(mst_tr, al_wrap((depth - bdepth)), pc, is_sym, tok)))
        }
    } else if (hst == 5) {
        if (al_truthy(&(is_sym)) && (!(tok == "nil")) && (!(tok == "t"))) {
            let nmst = map_put(map_put(map_put(map_put(map_put(mst_tr, 0, tok), 1, HashMap::new()), 2, None), 5, map_put(al_at(mst_tr, 5), tok, true)), 13, HashMap::new());
            xal_scan_loop(s, e, n, depth, None, 0, 0, "", 0, defuns, ldefuns, top_ord, nrefs, nmst)
        } else {
            xal_scan_loop(s, e, n, depth, None, 0, 0, "", 0, defuns, ldefuns, top_ord, nrefs, mst_tr)
        }
    } else if (hst == 6) {
        let nmst0 = xal_push_decl_tok(mst_tr, tok);
        let nmst = if (al_truthy(&(is_sym)) && (!(tok == "nil")) && (!(tok == "t"))) {
            map_put(nmst0, 4, map_put(al_at(nmst0, 4), tok, true))
        } else {
            nmst0
        };
        xal_scan_loop(s, e, n, depth, None, 8, 0, "", 0, defuns, ldefuns, top_ord, nrefs, nmst)
    } else if (hst == 7) {
        let nmst0 = xal_push_decl_tok(mst_tr, tok);
        let nmst = if (al_truthy(&(is_sym)) &&
                (depth == al_wrap((bdepth + 1))) &&
                (!(tok == "nil")) &&
                (!(tok == "t"))) {
            map_put(nmst0, 1, map_put(al_at(nmst0, 1), tok, true))
        } else {
            nmst0
        };
        xal_scan_loop(s, e, n, depth, None, 7, 0, "", 0, defuns, ldefuns, top_ord, nrefs, nmst)
    } else if (hst == 8) {
        xal_scan_loop(s, e, n, depth, None, 8, 0, "", 0, defuns, ldefuns, top_ord, nrefs, xal_push_decl_tok(mst_tr, tok))
    } else {
        xal_scan_atom_tail(s, e, n, depth, hst, hkind, hname, pc, defuns, ldefuns, top_ord, nrefs, mst_tr, is_sym, tok)
    }
}

/// Classify an atom and collect its global and module-scoped references before dispatching its header state.
// local
fn xal_scan_atom(s: String, i: i64, n: i64, depth: i64, hst: i64, hkind: i64, hname: String, pc: i64, defuns: XalIntmap, ldefuns: XalIntmap, top_ord: Vec<XalStrintpair>, refs: XalUniqstrset, mst: Vec<Val>, bdepth: i64, in_mod: bool, c: i64) -> Vec<Val> {
    let (e, has_up) = if (c == 124) {
    (xal_skip_bar_sym(s, al_wrap((i + 1)), n), None)
} else {
    xal_scan_lisp_atom(s, al_wrap((i + 1)), n, ((c >= 65) && (c <= 90)))
};
    let is_dot = ((al_wrap((e - i)) == 1) && (c == 46));
    let is_int = if (!al_truthy(&(is_dot))) {
        (if ((c == 45) || ((c >= 48) && (c <= 57))) { xal_is_int_slice(s, i, e) } else { None })
    } else {
        None
    };
    let is_sym = ((!al_truthy(&(is_dot))) && (!al_truthy(&(is_int))));
    let raw_tok = if (al_truthy(&(is_sym)) || (!(hst == 0))) {
        if (c == 124) {
            xal_bar_name((&s[i..e] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
        } else {
            (&s[i..e] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        }
    } else {
        ""
    };
    let tok = (if al_truthy(&(has_up)) { string_downcase(raw_tok) } else { raw_tok });
    let is_uspl = (if al_truthy(&(is_sym)) { (tok == "unquote-splicing") } else { None });
    let nrefs0: XalUniqstrset = (if al_truthy(&(is_sym)) { map_put(refs, tok, true) } else { refs });
    let nrefs: XalUniqstrset = (if al_truthy(&(is_uspl)) { map_put(nrefs0, "xa-std-proper-list-p", true) } else { nrefs0 });
    let mst_tr0 = if al_truthy(&(is_sym)) {
        if al_truthy(&(in_mod)) {
            map_put(mst, 13, map_put(al_at(mst, 13), tok, true))
        } else {
            map_put(mst, 12, map_put(al_at(mst, 12), tok, true))
        }
    } else {
        mst
    };
    let mst_tr = if al_truthy(&(is_uspl)) {
        if al_truthy(&(in_mod)) {
            map_put(mst_tr0, 13, map_put(al_at(mst_tr0, 13), "xa-std-proper-list-p", true))
        } else {
            map_put(mst_tr0, 12, map_put(al_at(mst_tr0, 12), "xa-std-proper-list-p", true))
        }
    } else {
        mst_tr0
    };
    if (hst == 0) {
        xal_scan_loop(s, e, n, depth, None, 0, 0, "", 0, defuns, ldefuns, top_ord, nrefs, mst_tr)
    } else {
        xal_scan_atom_head(s, e, n, depth, hst, hkind, hname, pc, defuns, ldefuns, top_ord, nrefs, mst_tr, is_sym, tok, bdepth, in_mod, is_int, c)
    }
}

/// Single-pass tail-recursive Lisp scanner collecting defun arities, module exports, imports, refs, decl hashes, and !unique/cap masks.
pub fn xal_scan_loop(s: String, i: i64, n: i64, depth: i64, tq: bool, hst: i64, hkind: i64, hname: String, pc: i64, defuns: XalIntmap, ldefuns: XalIntmap, top_ord: Vec<XalStrintpair>, refs: XalUniqstrset, mst: Vec<Val>) -> Vec<Val> {
    let cur_mod = al_at(mst, 0);
    let in_mod = (!(cur_mod.len() == 0));
    let bdepth = (if al_truthy(&(in_mod)) { 1 } else { 0 });
    if (i >= n) {
        if al_truthy(&(in_mod)) {
            let (d2, ld2, to2, u2, c2) = xal_finalize_mod_defs_loop(cur_mod, al_at(mst, 1), reverse(al_at(mst, 2)), defuns, ldefuns, top_ord, al_at(mst, 9), al_at(mst, 11));
            let mstb = map_put(mst, 15, xal_t18c_mod_bor(cur_mod, al_at(mst, 1), al_at(mst, 2), al_at(mst, 15)));
            let dh16 = xal_finish_scan_decls(u2, c2, mstb);
            let tr2 = xal_flush_mod_refs(mst);
            vec![
                d2,
                ld2,
                reverse(to2),
                refs,
                al_at(mst, 4),
                al_at(mst, 5),
                al_at(mst, 3),
                dh16,
                u2,
                c2,
                tr2,
                al_at(mstb, 15)
            ]
        } else {
            let u2 = al_at(mst, 9);
            let c2 = al_at(mst, 11);
            let dh16 = xal_finish_scan_decls(u2, c2, mst);
            vec![
                defuns,
                ldefuns,
                reverse(top_ord),
                refs,
                al_at(mst, 4),
                al_at(mst, 5),
                al_at(mst, 3),
                dh16,
                u2,
                c2,
                al_at(mst, 12),
                al_at(mst, 15)
            ]
        }
    } else {
        let c = al_at(s, i);
        if ((c == 32) || (c == 10) || (c == 9) || (c == 13)) {
            xal_scan_loop(s, bytes_skip_ws(s, al_wrap((i + 1))), n, depth, tq, hst, hkind, hname, pc, defuns, ldefuns, top_ord, refs, mst)
        } else if (c == 59) {
            let nl = bytes_find_byte(s, al_wrap((i + 1)), 10);
            let ni = (if (nl < 0) { n } else { al_wrap((nl + 1)) });
            xal_scan_loop(s, ni, n, depth, tq, hst, hkind, hname, pc, defuns, ldefuns, top_ord, refs, mst)
        } else if (c == 34) {
            xal_scan_string(s, i, n, depth, hst, hkind, hname, pc, defuns, ldefuns, top_ord, refs, mst, bdepth)
        } else if ((c == 39) || (c == 96) || (c == 44)) {
            xal_scan_quote(s, i, n, depth, hst, hkind, hname, pc, defuns, ldefuns, top_ord, refs, mst, bdepth, c, in_mod)
        } else if ((c == 35) && (al_wrap((i + 1)) < n) && (al_at(s, al_wrap((i + 1))) == 40)) {
            xal_scan_vector(s, i, n, depth, hst, hkind, hname, pc, defuns, ldefuns, top_ord, refs, mst, bdepth)
        } else if (c == 40) {
            xal_scan_open(s, i, n, depth, tq, hst, hkind, hname, pc, defuns, ldefuns, top_ord, refs, mst, bdepth)
        } else if (c == 41) {
            xal_scan_close(s, i, n, depth, hst, hkind, hname, pc, defuns, ldefuns, top_ord, refs, mst, bdepth, in_mod, cur_mod)
        } else {
            xal_scan_atom(s, i, n, depth, hst, hkind, hname, pc, defuns, ldefuns, top_ord, refs, mst, bdepth, in_mod, c)
        }
    }
}

/// Return the byte offset immediately after an optional Unix `#!` shebang line at offset 0 (0 if absent).
pub fn xal_skip_shebang(s: String, n: i64) -> i64 {
    if ((n >= 2) && (al_at(s, 0) == 35) && (al_at(s, 1) == 33)) {
        let nl = bytes_find_byte(s, 2, 10);
        if (nl < 0) {
            n
        } else {
            al_wrap((nl + 1))
        }
    } else {
        0
    }
}

/// Run the single-pass signature scanner over a source string to produce module/signature metadata.
pub fn xal_scan_sigs(src: String) -> Vec<Val> {
    let n = src.len();
    xal_scan_loop(src, xal_skip_shebang(src, n), n, 0, None, 0, 0, "", 0, HashMap::new(), HashMap::new(), None, HashMap::new(), vec![
        "",
        HashMap::new(),
        None,
        HashMap::new(),
        HashMap::new(),
        HashMap::new(),
        None,
        0,
        0,
        HashMap::new(),
        0,
        HashMap::new(),
        HashMap::new(),
        HashMap::new(),
        0,
        HashMap::new()
    ])
}

/// Pack ordered (name . arity) public definitions into binary [u32 slen, name, u32 arity] records.
pub fn xal_pack_top_ord_loop(xs: Vec<XalStrintpair>, acc: XalStrlist) -> String {
    if xs.is_none() {
        if acc.is_none() {
            ""
        } else {
            bytes_concat(reverse(acc))
        }
    } else {
        let p = head(xs);
        let nm = head(p);
        let ar = tail(p);
        xal_pack_top_ord_loop(tail(xs), cons(bytes_u32(ar), cons(nm, cons(bytes_u32(nm.len()), acc))))
    }
}

/// Pack candidate external symbol references (excluding locally defined functions) for dependency resolution.
pub fn xal_pack_ext_cands_loop(keys: XalStrlist, defuns: XalIntmap, ldefuns: XalIntmap, mod_raw: XalStrset, top_refs: XalStrset, acc: XalStrlist) -> String {
    if keys.is_none() {
        if acc.is_none() {
            ""
        } else {
            bytes_concat(reverse(acc))
        }
    } else {
        let k = head(keys);
        if (defuns.contains_key(k) ||
            ldefuns.contains_key(k) ||
            (mod_raw.contains_key(k) && (!top_refs.contains_key(k)))) {
            xal_pack_ext_cands_loop(tail(keys), defuns, ldefuns, mod_raw, top_refs, acc)
        } else {
            xal_pack_ext_cands_loop(tail(keys), defuns, ldefuns, mod_raw, top_refs, cons(k, cons(bytes_u32(k.len()), acc)))
        }
    }
}

/// Pack referenced symbols pruned by local defuns/module-locals so XIF meta lookup still sees sibling type names.
pub fn xal_pack_pruned_refs_loop(keys: XalStrlist, defuns: XalIntmap, ldefuns: XalIntmap, mod_raw: XalStrset, top_refs: XalStrset, acc: XalStrlist) -> String {
    if keys.is_none() {
        if acc.is_none() {
            ""
        } else {
            bytes_concat(reverse(acc))
        }
    } else {
        let k = head(keys);
        if (defuns.contains_key(k) ||
            ldefuns.contains_key(k) ||
            (mod_raw.contains_key(k) && (!top_refs.contains_key(k)))) {
            xal_pack_pruned_refs_loop(tail(keys), defuns, ldefuns, mod_raw, top_refs, cons(k, cons(bytes_u32(k.len()), acc)))
        } else {
            xal_pack_pruned_refs_loop(tail(keys), defuns, ldefuns, mod_raw, top_refs, acc)
        }
    }
}

/// Pack external module import names (excluding inline-defined modules) into binary records.
pub fn xal_pack_imports_loop(keys: XalStrlist, self_mods: XalStrset, acc: XalStrlist) -> String {
    if keys.is_none() {
        if acc.is_none() {
            ""
        } else {
            bytes_concat(reverse(acc))
        }
    } else {
        let k = head(keys);
        if self_mods.contains_key(k) {
            xal_pack_imports_loop(tail(keys), self_mods, acc)
        } else {
            xal_pack_imports_loop(tail(keys), self_mods, cons(k, cons(bytes_u32(k.len()), acc)))
        }
    }
}

/// Compact cached signature summary vec (12 slots: top-ord, ext-cands, imports, decls-h16, uniq-bin, cap-bin, pruned-refs, bor-bin):
/// 0:size 1:mtime 2:sig-entry-hash 3:has-std-parse 4:top-ord-bin 5:ext-cands-bin 6:imports-bin 7:decls-h16 8:uniq-bin 9:cap-bin 10:pruned-refs-bin
/// 11:bor-bin (Wave-T18 exported `&` borrow masks)
/// Scanner-semantics version mixed into XSG8 entry hashes and XPL2 plan keys; bump whenever xal-scan-sigs changes.
pub fn xal_sig_scanner_ver() -> String {
    "xsg8-scan-v10"
}

/// Mix the active signature scanner version with a source file's SHA-256 so scanner upgrades invalidate stale _sigs_v8.bin entries.
pub fn xal_sig_entry_hash(src_hash16: String) -> String {
    xal_hash16_multi(vec![xal_sig_scanner_ver(), src_hash16])
}

/// Scan a source file inside a temporary arena and pack its 12-slot XSG8 cached signature summary vector.
pub fn xal_scan_summary(src: String, sz: Val, mt: Val, hash16: String) -> Vec<Val> {
    {
        // with-arena
        let sig = xal_scan_sigs(src);
        let defuns = al_at(sig, 0);
        let ldefuns = al_at(sig, 1);
        let top_ord = al_at(sig, 2);
        let refs = al_at(sig, 3);
        let imports = al_at(sig, 4);
        let self_mods = al_at(sig, 5);
        let mod_raw = al_at(sig, 6);
        let dbin = al_at(sig, 7);
        let ubin = xal_pack_u64_map(al_at(sig, 8));
        let cbin_caps = xal_pack_u64_map(al_at(sig, 9));
        let has_std = (defuns.contains_key("xa-std-parse-lisp") || ldefuns.contains_key("xa-std-parse-lisp"));
        let tbin = xal_pack_top_ord_loop(top_ord, None);
        let ref_keys = xal_sort_str_list(map_keys(refs));
        let cbin = xal_pack_ext_cands_loop(ref_keys, defuns, ldefuns, mod_raw, al_at(sig, 10), None);
        let pbin = xal_pack_pruned_refs_loop(ref_keys, defuns, ldefuns, mod_raw, al_at(sig, 10), None);
        let ibin = xal_pack_imports_loop(xal_sort_str_list(map_keys(imports)), self_mods, None);
        vec![
            sz,
            mt,
            xal_sig_entry_hash(hash16),
            has_std,
            tbin,
            cbin,
            ibin,
            dbin,
            ubin,
            cbin_caps,
            pbin,
            xal_pack_u64_map(al_at(sig, 11))
        ]
    }
}

/// Binary Sig Cache (_sigs_v8.bin, magic "XSG8": zero-decode-loop O(1) entry slicing!)
/// Serialize sorted signature cache map entries into the XSG8 binary blob.
pub fn xal_enc_sig_entries(keys: XalStrlist, cmap: XalVecmap, acc: XalStrlist) -> String {
    if keys.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let p = head(keys);
        let ent = cmap.get(p);
        let sz = al_at(ent, 0);
        let mt = al_at(ent, 1);
        let h16 = al_at(ent, 2);
        let hstd = (if al_truthy(&(al_at(ent, 3))) { 1 } else { 0 });
        let tbin = al_at(ent, 4);
        let cbin = al_at(ent, 5);
        let ibin = al_at(ent, 6);
        let dbin = al_at(ent, 7);
        let ubin = al_at(ent, 8);
        let cpbin = al_at(ent, 9);
        let pbin = al_at(ent, 10);
        let bbin = xal_t18c_sum_bor(ent);
        let a1 = cons(p, cons(bytes_u32(p.len()), acc));
        let __th_1 = cons(bytes_u32(hstd), cons(h16, cons(bytes_u64(mt), cons(bytes_u64(sz), a1))));
        let __th_2 = cons(bytes_u32(tbin.len()), __th_1);
        let __th_3 = cons(tbin, __th_2);
        let __th_4 = cons(bytes_u32(cbin.len()), __th_3);
        let __th_5 = cons(cbin, __th_4);
        let __th_6 = cons(bytes_u32(ibin.len()), __th_5);
        let __th_7 = cons(ibin, __th_6);
        let __th_8 = cons(bytes_u32(dbin.len()), __th_7);
        let __th_9 = cons(dbin, __th_8);
        let __th_10 = cons(bytes_u32(ubin.len()), __th_9);
        let __th_11 = cons(ubin, __th_10);
        let __th_12 = cons(bytes_u32(cpbin.len()), __th_11);
        let __th_13 = cons(cpbin, __th_12);
        let __th_14 = cons(bytes_u32(pbin.len()), __th_13);
        let __th_15 = cons(pbin, __th_14);
        let __th_16 = cons(bytes_u32(bbin.len()), __th_15);
        let __th_17 = cons(bbin, __th_16);
        xal_enc_sig_entries(tail(keys), cmap, __th_17)
    }
}

/// Atomically write and HMAC-sign the _sigs_v8.bin (XSG8) signature cache file.
// !caps: (!io !fs)
pub fn xal_save_sig_cache(key: String, cache_path: String, cmap: XalVecmap) -> bool {
    let keys = xal_sort_str_list(map_keys(cmap));
    let hdr = vec![bytes_u32(xal_list_len(keys)), "XSG8"];
    let blob = xal_enc_sig_entries(keys, cmap, hdr);
    xal_atomic_write_auth(key, blob, cache_path, 420, "sigs")
}

/// Decode XSG8 binary signature cache entries into a path->summary-vector map with strict bounds checking.
pub fn xal_dec_sig_entries(buf: String, pos: i64, n: i64, rem: i64, cmap: XalUniqvecmap) -> XalUniqvecmap {
    if (rem <= 0) {
        if (pos == n) {
            cmap
        } else {
            panic!("{}", "Trailing bytes in XSG8 sig cache");
        }
    } else if (pos >= n) {
        panic!("{}", "Truncated XSG8 sig cache");
    } else {
        let (p, p1) = xal_read_str_at(buf, pos);
        let sz = xal_read_u64_at(buf, p1);
        let mt = xal_read_u64_at(buf, al_wrap((p1 + 8)));
        let h16 = xal_read_slice_at(buf, al_wrap((p1 + 16)), 64, "XSG8 hash16");
        let hstd = (!(xal_read_u32_at(buf, al_wrap((p1 + 80))) == 0));
        let tl = xal_read_u32_at(buf, al_wrap((p1 + 84)));
        let t0 = al_wrap((p1 + 88));
        let tbin = xal_read_slice_at(buf, t0, tl, "XSG8 top-ord");
        let t1 = al_wrap((t0 + tl));
        let cl = xal_read_u32_at(buf, t1);
        let c0 = al_wrap((t1 + 4));
        let cbin = xal_read_slice_at(buf, c0, cl, "XSG8 ext-cands");
        let c1 = al_wrap((c0 + cl));
        let il = xal_read_u32_at(buf, c1);
        let i0 = al_wrap((c1 + 4));
        let ibin = xal_read_slice_at(buf, i0, il, "XSG8 imports");
        let i1 = al_wrap((i0 + il));
        let dl = xal_read_u32_at(buf, i1);
        let d0 = al_wrap((i1 + 4));
        let dbin = xal_read_slice_at(buf, d0, dl, "XSG8 decls");
        let d1 = al_wrap((d0 + dl));
        let ul = xal_read_u32_at(buf, d1);
        let u0 = al_wrap((d1 + 4));
        let ubin = xal_read_slice_at(buf, u0, ul, "XSG8 uniqs");
        let u1 = al_wrap((u0 + ul));
        let cpl = xal_read_u32_at(buf, u1);
        let cp0 = al_wrap((u1 + 4));
        let cpbin = xal_read_slice_at(buf, cp0, cpl, "XSG8 caps");
        let cp1 = al_wrap((cp0 + cpl));
        let pl = xal_read_u32_at(buf, cp1);
        let p0 = al_wrap((cp1 + 4));
        let pbin = xal_read_slice_at(buf, p0, pl, "XSG8 pruned-refs");
        let p2 = al_wrap((p0 + pl));
        let bl = xal_read_u32_at(buf, p2);
        let b0 = al_wrap((p2 + 4));
        let bbin = xal_read_slice_at(buf, b0, bl, "XSG8 borrows");
        let b1 = al_wrap((b0 + bl));
        xal_dec_sig_entries(buf, b1, n, al_wrap((rem - 1)), map_put(cmap, p, vec![sz, mt, h16, hstd, tbin, cbin, ibin, dbin, ubin, cpbin, pbin, bbin]))
    }
}

/// Authenticate via HMAC-SHA256 and decode the XSG8 signature cache, returning an empty map on miss.
// !caps: (!fs-ro !try)
pub fn xal_load_sig_cache(key: String, cache_path: String) -> XalVecmap {
    let buf = xal_read_authentic(key, cache_path);
    if buf.is_none() {
        HashMap::new()
    } else if (buf.len() < 8) {
        panic!("{}", "Truncated XSG8 sig cache header");
    } else if (!(al_truthy(&(string_eq_at(buf, 0, "XSG8"))))) {
        panic!("{}", "Invalid XSG8 sig cache header");
    } else {
        let cnt = xal_read_u32_at(buf, 4);
        if ((cnt < 0) || (cnt > 1000000)) {
            panic!("{}", "Invalid XSG8 sig cache entry count");
        } else {
            let r = xa_try(
                (|| {
                    xal_dec_sig_entries(buf, 8, buf.len(), cnt, HashMap::new())
                })
            );
            if al_eq(al_at(r, 0), sym("ok")) {
                al_at(r, 1)
            } else {
                HashMap::new()
            }
        }
    }
}

/// Format externs alist
/// Format extern signature alist entries (arity plus optional uniqueness and capability masks) as safely quoted S-expression strings.
pub fn xal_fmt_extern_items(xs: Vec<XalStranypair>, acc: XalStrlist) -> XalStrlist {
    if xs.is_none() {
        reverse(acc)
    } else {
        let e = head(xs);
        let nm = format_sexp(head(e));
        let v = tail(e);
        let item = if pairp(v) {
            {
                let ar = head(v);
                let rest = tail(v);
                if (pairp(rest) && pairp(tail(rest))) {
                    bytes_concat(
                        vec![
                            "(",
                            nm,
                            " ",
                            ar.to_string(),
                            " ",
                            head(rest).to_string(),
                            " ",
                            head(tail(rest)).to_string(),
                            " . ",
                            tail(tail(rest)).to_string(),
                            ")"
                        ]
                    )
                } else if pairp(rest) {
                    bytes_concat(vec!["(", nm, " ", ar.to_string(), " ", head(rest).to_string(), " . ", tail(rest).to_string(), ")"])
                } else {
                    bytes_concat(vec!["(", nm, " ", ar.to_string(), " . ", rest.to_string(), ")"])
                }
            }
        } else {
            bytes_concat(vec!["(", nm, " . ", v.to_string(), ")"])
        };
        xal_fmt_extern_items(tail(xs), cons(item, acc))
    }
}

/// Render the externs signature list written to temporary compiler externs files.
pub fn xal_format_externs(externs: Vec<XalStranypair>) -> String {
    if externs.is_none() {
        "()\n"
    } else {
        bytes_concat(vec!["(", string_join(xal_fmt_extern_items(externs, None), " "), ")\n"])
    }
}

/// Parse non-comment manifest lines, resolving each entry relative to CWD or the manifest directory.
// !caps: (!fs-ro !try)
pub fn xal_read_manifest_loop(text: String, pos: i64, n: i64, man_dir: String, acc: XalStrlist) -> Val {
    if (pos >= n) {
        (reverse(acc), None)
    } else {
        let nl = bytes_find_byte(text, pos, 10);
        let raw_end = (if (nl < 0) { n } else { nl });
        let nxt = (if (nl < 0) { n } else { al_wrap((nl + 1)) });
        let l0 = xal_skip_ws_l(text, pos, raw_end);
        let l1 = xal_trim_ws_r(text, l0, raw_end);
        if ((l0 >= l1) || (al_at(text, l0) == 35)) {
            xal_read_manifest_loop(text, nxt, n, man_dir, acc)
        } else {
            let line = (&text[l0..l1] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
            if al_truthy(&(xal_reg_stat_p(xal_stat_quiet(line)))) {
                xal_read_manifest_loop(text, nxt, n, man_dir, cons(line, acc))
            } else {
                let rel = xal_path_join(man_dir, line);
                if al_truthy(&(xal_reg_stat_p(xal_stat_quiet(rel)))) {
                    xal_read_manifest_loop(text, nxt, n, man_dir, cons(rel, acc))
                } else {
                    (None, concat("Manifest entry not found or not a regular file: ", line))
                }
            }
        }
    }
}

/// Cross-file duplicate top-level definitions (`def`/`defun`/`def-`/`defun-local` directly at file level; forms inside
/// `module` are namespaced and never collide) are a compile error in every build mode. Repeats inside one file keep
/// their historical meaning (the later definition wins). Unparsable files are left to the compiler to diagnose.
/// The linker gives each file its own scope for `def-`/`defun-local` helpers (a private helper may shadow a public name of
/// another file inside its own unit), so only two PUBLIC definitions of one name in different files are an error here
/// (the whole-program CLI path rejects private collisions too, since it has one flat scope).
/// Extract (name . is-public) from a top-level def/defun/def-/defun-local form (plain or generic), or nil otherwise.
pub fn xal_dup_def_name(f: Val) -> Val {
    if (pairp(f) &&
        pairp(tail(f)) &&
        symbolp(head(f)) &&
        ((head(f).to_string() == "def") ||
            (head(f).to_string() == "defun") ||
            (head(f).to_string() == "def-") ||
            (head(f).to_string() == "defun-local"))) {
        let hdr = nth(1, f);
        let nm = (if symbolp(hdr) { hdr } else { (if (pairp(hdr) && symbolp(head(hdr))) { head(hdr) } else { None }) });
        if al_truthy(&(nm)) {
            cons(nm.to_string(), ((head(f).to_string() == "def") || (head(f).to_string() == "defun")))
        } else {
            None
        }
    } else {
        None
    }
}

/// Parse and check a list of manifest source files for cross-file duplicate definitions.
// !caps: (!fs-ro !try)
pub fn xal_dup_scan_files(paths: XalStrlist, seen: HashMap<String, (String, Val)>, strict: bool) -> Val {
    if paths.is_none() {
        None
    } else {
        let src = xal_read_input(head(paths));
        if src.is_none() {
            concat("Cannot read source during duplicate check: ", head(paths))
        } else {
            let pr = xal_dup_parse(src);
            let r = if al_truthy(&(head(pr))) {
                xal_dup_merge_one(xal_dup_extract_defs(tail(pr), None), head(paths), seen, strict)
            } else {
                seen
            };
            if stringp(r) {
                r
            } else {
                xal_dup_scan_files(tail(paths), r, strict)
            }
        }
    }
}

/// Parse Alien source via pure try-parse-lisp for duplicate-definition checking, returning (nil . nil) on parse error.
pub fn xal_dup_parse(src: String) -> (bool, Vec<Val>) {
    let r = try_parse_lisp(src);
    if al_eq(al_at(r, 0), sym("ok")) {
        cons(true, al_at(r, 1))
    } else {
        cons(None, None)
    }
}

/// Extract `(name . is-pub)` top-level definition entries from parsed forms in source order.
pub fn xal_dup_extract_defs(forms: Val, acc: Val) -> Val {
    if forms.is_none() {
        reverse(acc)
    } else {
        let d = xal_dup_def_name(head(forms));
        xal_dup_extract_defs(tail(forms), (if al_truthy(&(d)) { cons(d, acc) } else { acc }))
    }
}

/// Skip a double-quoted string returning the index after its closing quote, or -1 if unterminated.
pub fn xal_dup_skip_str(s: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        -1
    } else {
        let c = al_at(s, i);
        if (c == 34) {
            al_wrap((i + 1))
        } else if (c == 92) {
            if (al_wrap((i + 1)) >= n) {
                -1
            } else {
                xal_dup_skip_str(s, al_wrap((i + 2)), n)
            }
        } else {
            xal_dup_skip_str(s, al_wrap((i + 1)), n)
        }
    }
}

/// Skip a '|...|' escaped symbol returning the index after its closing bar, or -1 if unterminated.
pub fn xal_dup_skip_bar(s: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        -1
    } else {
        let c = al_at(s, i);
        if (c == 124) {
            al_wrap((i + 1))
        } else if (c == 92) {
            if (al_wrap((i + 1)) >= n) {
                -1
            } else {
                xal_dup_skip_bar(s, al_wrap((i + 2)), n)
            }
        } else {
            xal_dup_skip_bar(s, al_wrap((i + 1)), n)
        }
    }
}

/// Fast zero-AST depth-0 scanner extracting top-level `(def|defun|def-|defun-local name ...)` entries,
/// returning `(t . defs)` or `(nil . nil)` when rare escapes, `#(`, dotted pairs, dangling quotes, or syntax require full `parse-lisp` fallback.
pub fn xal_dup_fast_loop(s: Val, i: Val, n: Val, depth: Val, st: Val, is_pub: Val, qp: Val, acc: Val) -> Val {
    if (i >= n) {
        if ((depth == 0) && (!al_truthy(&(qp)))) {
            cons(true, reverse(acc))
        } else {
            cons(None, None)
        }
    } else {
        let c = al_at(s, i);
        if ((c == 32) || (c == 10) || (c == 9) || (c == 13)) {
            xal_dup_fast_loop(s, bytes_skip_ws(s, al_wrap((i + 1))), n, depth, st, is_pub, qp, acc)
        } else if (c < 32) {
            cons(None, None)
        } else if (c == 59) {
            let nl = bytes_find_byte(s, al_wrap((i + 1)), 10);
            xal_dup_fast_loop(s, (if (nl < 0) { n } else { al_wrap((nl + 1)) }), n, depth, st, is_pub, qp, acc)
        } else if (c == 34) {
            let ni = xal_dup_skip_str(s, al_wrap((i + 1)), n);
            if (ni < 0) {
                cons(None, None)
            } else {
                xal_dup_fast_loop(s, ni, n, depth, (if ((st == 1) || (st == 2)) { 0 } else { st }), (if ((st == 1) || (st == 2)) { None } else { is_pub }), None, acc)
            }
        } else if (c == 124) {
            if ((st == 1) || (st == 2)) {
                cons(None, None)
            } else {
                let ni = xal_dup_skip_bar(s, al_wrap((i + 1)), n);
                if (ni < 0) {
                    cons(None, None)
                } else {
                    xal_dup_fast_loop(s, ni, n, depth, st, is_pub, None, acc)
                }
            }
        } else if ((c == 39) || (c == 96)) {
            if ((st == 1) || (st == 2) || (depth == 0)) {
                cons(None, None)
            } else {
                xal_dup_fast_loop(s, al_wrap((i + 1)), n, depth, st, is_pub, true, acc)
            }
        } else if (c == 44) {
            if ((st == 1) || (st == 2) || (depth == 0)) {
                cons(None, None)
            } else {
                let ni = if ((al_wrap((i + 1)) < n) && (al_at(s, al_wrap((i + 1))) == 64)) {
                    al_wrap((i + 2))
                } else {
                    al_wrap((i + 1))
                };
                xal_dup_fast_loop(s, ni, n, depth, st, is_pub, true, acc)
            }
        } else if ((c == 35) && (al_wrap((i + 1)) < n) && (al_at(s, al_wrap((i + 1))) == 40)) {
            cons(None, None)
        } else if (c == 40) {
            if (depth == 0) {
                xal_dup_fast_loop(s, al_wrap((i + 1)), n, 1, 1, None, None, acc)
            } else if (st == 2) {
                cons(None, None)
            } else {
                xal_dup_fast_loop(s, al_wrap((i + 1)), n, al_wrap((depth + 1)), 0, None, None, acc)
            }
        } else if (c == 41) {
            if ((depth <= 0) || al_truthy(&(qp))) {
                cons(None, None)
            } else {
                xal_dup_fast_loop(s, al_wrap((i + 1)), n, al_wrap((depth - 1)), 0, None, None, acc)
            }
        } else {
            let e = bytes_scan_atom(s, al_wrap((i + 1)));
            if ((al_wrap((e - i)) == 1) && (c == 46)) {
                cons(None, None)
            } else if (st == 1) {
                let tok = string_downcase((&s[i..e] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
                if ((tok == "def") || (tok == "defun")) {
                    xal_dup_fast_loop(s, e, n, depth, 2, true, None, acc)
                } else if ((tok == "def-") || (tok == "defun-local")) {
                    xal_dup_fast_loop(s, e, n, depth, 2, None, None, acc)
                } else {
                    xal_dup_fast_loop(s, e, n, depth, 0, None, None, acc)
                }
            } else if (st == 2) {
                let nm = string_downcase((&s[i..e] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
                if ((nm.len() == 0) ||
                    (c == 35) ||
                    (nm == ".") ||
                    (nm == "nil") ||
                    ((c >= 48) && (c <= 57)) ||
                    (((c == 45) || (c == 43)) &&
                        (nm.len() > 1) &&
                        ((al_at(s, al_wrap((i + 1))) == 46) ||
                            ((al_at(s, al_wrap((i + 1))) >= 48) && (al_at(s, al_wrap((i + 1))) <= 57))))) {
                    cons(None, None)
                } else {
                    xal_dup_fast_loop(s, e, n, depth, 0, None, None, cons(cons(nm, is_pub), acc))
                }
            } else {
                xal_dup_fast_loop(s, e, n, depth, 0, None, None, acc)
            }
        }
    }
}

/// Extract top-level def entries using the zero-AST fast scanner, falling back to full `parse-lisp` on rare syntax.
// !caps: !try
pub fn xal_dup_defs_for_src(src: Val) -> Val {
    let n = src.len();
    let start = xal_skip_shebang(src, n);
    let fr = xal_dup_fast_loop(src, start, n, 0, 0, None, None, None);
    if al_truthy(&(head(fr))) {
        tail(fr)
    } else {
        let pr = xal_dup_parse(src);
        if al_truthy(&(head(pr))) {
            xal_dup_extract_defs(tail(pr), None)
        } else {
            None
        }
    }
}

/// Actor worker scanning manifest source files in parallel to extract top-level definition lists (catching I/O errors cleanly).
// !caps: (!fs-ro !actors !try)
pub fn xal_dup_worker_loop(parent: Val) -> Val {
    let cont = {
        let __xar_msg = recv(); // recv-match
        match __xar_msg {
            None => {
                None
            }
            job => {
                let src = xal_read_input(tail(job));
                if src.is_none() {
                    send(parent, vec![sym("err"), self_(), head(job), concat("Cannot read ", tail(job))]);
                } else {
                    send(parent, vec![sym("ok"), self_(), head(job), xal_dup_defs_for_src(src)]);
                }
                true
            }
        }
    };
    if al_truthy(&(cont)) {
        xal_dup_worker_loop(parent)
    } else {
        None
    }
}

/// Spawn n actor workers for parallel duplicate-definition parsing.
// !caps: (!fs-ro !actors !try)
pub fn xal_spawn_dup_workers(parent: Val, n: Val, acc: Val) -> Val {
    if (n <= 0) {
        acc
    } else {
        xal_spawn_dup_workers(parent, al_wrap((n - 1)), cons(spawn(xal_dup_worker_loop, vec![parent]), acc))
    }
}

/// Coordinator loop feeding indexed file paths to duplicate-scan workers, draining cleanly on worker errors.
// !caps: !actors
pub fn xal_dup_pool_loop(rem_jobs: Val, pending: Val, res_map: Val, first_err: Val) -> Val {
    if (pending <= 0) {
        (res_map, first_err)
    } else {
        let msg = {
            let __xar_msg = recv(); // recv-match
            if (is_vec(__xar_msg) && __xar_msg.len() == 4 && (__xar_msg[0] == sym("ok"))) {
                let wpid = __xar_msg[1];
                let idx = __xar_msg[2];
                let defs = __xar_msg[3];
                vec![sym("ok"), wpid, idx, defs]
            } else if (is_vec(__xar_msg) && __xar_msg.len() == 4 && (__xar_msg[0] == sym("err"))) {
                let wpid = __xar_msg[1];
                let idx = __xar_msg[2];
                let err = __xar_msg[3];
                vec![sym("err"), wpid, idx, err]
            } else {
                None
            }
        };
        let tag = al_at(msg, 0);
        let wpid = al_at(msg, 1);
        let idx = al_at(msg, 2);
        let val = al_at(msg, 3);
        let nerr = if (first_err.is_none() && al_eq(tag, sym("err"))) {
            (if stringp(val) { val } else { format_sexp(val) })
        } else {
            first_err
        };
        let nmap = (if al_eq(tag, sym("ok")) { map_put(res_map, idx, val) } else { res_map });
        if (rem_jobs.is_none() || (!nerr.is_none())) {
            send(wpid, None);
            xal_dup_pool_loop(None, al_wrap((pending - 1)), nmap, nerr)
        } else {
            send(wpid, head(rem_jobs));
            xal_dup_pool_loop(tail(rem_jobs), pending, nmap, nerr)
        }
    }
}

/// Merge one file's extracted `(name . is-pub)` list into `seen`, returning an error string on collision. A source
/// definition taking the `__xat_` namespace the trait lowering owns is refused outright: it would stand in for an
/// impl helper or specialization another unit links against.
pub fn xal_dup_merge_one(defs: Val, path: Val, seen: Val, strict: Val) -> Val {
    if defs.is_none() {
        seen
    } else {
        let d = head(defs);
        let nm = head(d);
        let prev = seen.get(nm);
        let pub_path = (if al_truthy(&(prev)) { tail(prev) } else { None });
        if (string_find(string_downcase(nm), "__xat_", 0) >= 0) {
            concat("Link error: forbidden internal compiler name ", string_downcase(nm), " in ", path, ": the __xat_ prefix is reserved for trait lowering")
        } else if (al_truthy(&(strict)) && al_truthy(&(prev)) && (!(head(prev) == path))) {
            concat("Duplicate definition of ", nm, " (in ", head(prev), " and ", path, ")")
        } else if (al_truthy(&(tail(d))) && al_truthy(&(pub_path)) && (!(pub_path == path))) {
            concat("Duplicate definition of ", nm, " (in ", pub_path, " and ", path, ")")
        } else {
            xal_dup_merge_one(tail(defs), path, map_put(seen, nm, cons(
                (if al_truthy(&(prev)) { head(prev) } else { path }),
                if al_truthy(&(tail(d))) {
                    (if al_truthy(&(pub_path)) { pub_path } else { path })
                } else {
                    pub_path
                }
            )), strict)
        }
    }
}

/// Merge per-file extracted definition lists in deterministic manifest order to detect cross-file duplicates.
pub fn xal_dup_merge_all(paths: Val, idx: Val, res_map: Val, seen: Val, strict: Val) -> Val {
    if paths.is_none() {
        None
    } else {
        let r = xal_dup_merge_one(res_map.get(idx), head(paths), seen, strict);
        if stringp(r) {
            r
        } else {
            xal_dup_merge_all(tail(paths), al_wrap((idx + 1)), res_map, r, strict)
        }
    }
}

/// Check manifest source files for cross-file duplicate public definitions, reusing preloaded src-map and avoiding actor overhead on small manifests.
// !caps: (!fs-ro !try)
pub fn xal_dup_scan_srcs_seq(paths: Val, idx: Val, src_map: Val, seen: Val, strict: Val) -> Val {
    if paths.is_none() {
        None
    } else {
        let p = head(paths);
        let cached = (if al_truthy(&(src_map)) { src_map.get(idx) } else { None });
        let src = (if al_truthy(&(cached)) { cached } else { xal_read_input(p) });
        if src.is_none() {
            concat("Cannot read source during duplicate check: ", p)
        } else {
            let r = xal_dup_merge_one(xal_dup_defs_for_src(src), p, seen, strict);
            if stringp(r) {
                r
            } else {
                xal_dup_scan_srcs_seq(tail(paths), al_wrap((idx + 1)), src_map, r, strict)
            }
        }
    }
}

/// Check manifest source files for cross-file duplicate public definitions, fast-pathing in-memory src-map sequentially.
// !caps: (!fs-ro !actors !try)
pub fn xal_manifest_dup_err_with_srcs(paths: Val, workers: Val, src_map: Val) -> Val {
    if ((!src_map.is_none()) || (workers <= 1) || paths.is_none() || tail(paths).is_none()) {
        xal_dup_scan_srcs_seq(paths, 0, src_map, HashMap::new(), None)
    } else {
        xal_manifest_dup_err_par(paths, workers)
    }
}

/// Check manifest source files for cross-file duplicate public definitions in parallel when workers > 1.
// !caps: (!fs-ro !actors !try)
pub fn xal_manifest_dup_err_par(paths: Val, workers: Val) -> Val {
    if ((workers <= 1) || paths.is_none() || tail(paths).is_none()) {
        xal_dup_scan_files(paths, HashMap::new(), None)
    } else {
        let jobs = xal_mk_idx_path_jobs(paths, 0, None);
        let nw = xal_min2(workers, xal_list_len(jobs));
        let pids = xal_spawn_dup_workers(self_(), nw, None);
        let (rem, pend) = xal_dispatch_init(pids, jobs, 0);
        let (res_map, werr) = xal_dup_pool_loop(rem, pend, HashMap::new(), None);
        if (!werr.is_none()) {
            concat("Cannot read source during duplicate check: ", werr)
        } else {
            xal_dup_merge_all(paths, 0, res_map, HashMap::new(), None)
        }
    }
}

/// Read and resolve all source file paths from a regular Alien manifest file.
// !caps: (!fs-ro !try)
pub fn xal_read_manifest(manifest_path: String) -> Val {
    let text = xal_read_regular(manifest_path);
    if text.is_none() {
        (None, concat("Manifest file not found or unreadable: ", manifest_path))
    } else {
        xal_read_manifest_loop(text, 0, text.len(), xal_path_dirname(manifest_path), None)
    }
}

/// Construct the 64-byte ELF64 ET_EXEC header for x86-64 (EM_X86_64) or AArch64 (EM_AARCH64).
pub fn xal_pack_ehdr_arch(entry_va: i64, is_a64: bool) -> String {
    bytes_concat(
        vec![
            bytes_byte(127),
            "ELF",
            bytes_byte(2),
            bytes_byte(1),
            bytes_byte(1),
            bytes_byte(0),
            bytes_u64(0),
            bytes_u32((if al_truthy(&(is_a64)) { 11993090 } else { 4063234 })),
            bytes_u32(1),
            bytes_u64(entry_va),
            bytes_u64(64),
            bytes_u64(0),
            bytes_u32(0),
            bytes_u32(3670080),
            bytes_u32(2),
            bytes_u32(0)
        ]
    )
}

/// Construct a 56-byte PT_LOAD ELF64 program header with explicit alignment (4 KiB x86-64, 64 KiB AArch64).
pub fn xal_pack_phdr_align(flags: i64, off: i64, vaddr: i64, filesz: i64, memsz: i64, palign: i64) -> String {
    bytes_concat(
        vec![
            bytes_u32(1),
            bytes_u32(flags),
            bytes_u64(off),
            bytes_u64(vaddr),
            bytes_u64(vaddr),
            bytes_u64(filesz),
            bytes_u64(memsz),
            bytes_u64(palign)
        ]
    )
}

/// Register packed definitions into the symbol map, preserving wire order and offset diagnostics; a COMDAT template
/// instance keeps its first definition (`xal-check-dup-syms` already verified every duplicate agrees).
pub fn xal_reg_defs_loop(defs_bin: String, pos: i64, n: i64, base_va: i64, sec_len: i64, obj_id: String, kind: String, sym_va: XalIntmap) -> Vec<Val> {
    if (pos >= n) {
        vec![sym_va, None]
    } else if (al_wrap((pos + 8)) > n) {
        panic!("{}", "Truncated or malformed binary u32");
    } else {
        let def_off = bytes_u32_at(defs_bin, pos);
        let slen = bytes_u32_at(defs_bin, al_wrap((pos + 4)));
        let s0 = al_wrap((pos + 8));
        let s1 = al_wrap((s0 + slen));
        if ((s1 > n) || (slen > 268435456)) {
            panic!("{}", "Truncated or malformed binary def sym");
        } else {
            let sym_2 = (&defs_bin[s0..s1] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
            if (def_off > sec_len) {
                vec![
                    None,
                    bytes_concat(vec!["Object ", obj_id, ": ", kind, " ", sym_2, " offset ", def_off.to_string(), " out of range"])
                ]
            } else {
                xal_reg_defs_loop(defs_bin, s1, n, base_va, sec_len, obj_id, kind, if (al_truthy(&(xal_comdat_sym_p(sym_2))) && sym_va.contains_key(sym_2)) {
                    sym_va
                } else {
                    map_put(sym_va, sym_2, al_wrap((base_va + def_off)))
                })
            }
        }
    }
}

/// Register a section's packed global definitions into the global symbol-to-VA map.
pub fn xal_reg_defs(defs_bin: String, base_va: i64, sec_len: i64, meta: Vec<Val>, sym_va: XalIntmap) -> Val {
    let r = xal_reg_defs_loop(defs_bin, 0, defs_bin.len(), base_va, sec_len, al_at(meta, 0), al_at(meta, 1), sym_va);
    (al_at(r, 0), al_at(r, 1))
}

/// Index objects as (idx . obj)
pub fn xal_idx_list<A>(xs: Vec<A>, idx: i64, acc: Vec<(i64, A)>) -> Vec<(i64, A)> {
    if xs.is_none() {
        reverse(acc)
    } else {
        xal_idx_list(tail(xs), al_wrap((idx + 1)), cons(cons(idx, head(xs)), acc))
    }
}

/// Detect and validate homogeneous target architecture across input objects
pub fn xal_detect_arch_loop(objs: XalVeclist, seen_x64: bool, seen_a64: bool) -> Val {
    if objs.is_none() {
        if (al_truthy(&(seen_x64)) && al_truthy(&(seen_a64))) {
            (None, "Cannot link mixed x86-64 and aarch64 objects")
        } else {
            (seen_a64, None)
        }
    } else {
        let obj = head(objs);
        let a64 = al_vec_get_or(obj, 22, None);
        let nx64 = (if al_truthy(&(seen_x64)) { seen_x64 } else { (!al_truthy(&(a64))) });
        let na64 = (if al_truthy(&(seen_a64)) { seen_a64 } else { a64 });
        if (al_truthy(&(nx64)) && al_truthy(&(na64))) {
            (None, "Cannot link mixed x86-64 and aarch64 objects")
        } else {
            xal_detect_arch_loop(tail(objs), nx64, na64)
        }
    }
}

/// Verify all input XaoObjects share one target architecture (x86-64 or aarch64), rejecting mixed links.
pub fn xal_detect_arch(objs: XalVeclist) -> Val {
    xal_detect_arch_loop(objs, None, None)
}

/// Collect matching `xa_top_<suffix>` symbols present in `sym-va` for each `xa_init_<suffix>` entry in object order.
pub fn xal_collect_top_syms(init_syms: Val, sym_va: Val, acc: Val) -> Val {
    if init_syms.is_none() {
        reverse(acc)
    } else {
        let isym = head(init_syms);
        let n = isym.len();
        if ((n >= 8) && al_truthy(&(string_eq_at(isym, 0, "xa_init_")))) {
            let tsym = concat("xa_top_", (&isym[8..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
            xal_collect_top_syms(tail(init_syms), sym_va, (if al_truthy(&(sym_va.get(tsym))) { cons(tsym, acc) } else { acc }))
        } else {
            xal_collect_top_syms(tail(init_syms), sym_va, acc)
        }
    }
}

/// Pass 1a: Lay out .text & register global text_defs, recording per-idx text-off
pub fn xal_p1_text(iobjs: Vec<XalIdxobjpair>, cur_off: i64, sym_va: XalIntmap, toffs_map: XalIdxintmap, init_syms_rev: XalStrlist, rt_rev: Vec<XalIdxobjpair>, nonrt_rev: Vec<XalIdxobjpair>, is_a64: bool, ven_counts: Val) -> Vec<Val> {
    if iobjs.is_none() {
        let pad = xal_align_pad(cur_off, (if al_truthy(&(is_a64)) { 32 } else { 64 }));
        let init_off = al_wrap((cur_off + pad));
        let base_init_syms = reverse(init_syms_rev);
        let top_syms = xal_collect_top_syms(base_init_syms, sym_va, None);
        let init_syms = (if top_syms.is_none() { base_init_syms } else { (if al_truthy(&(sym_va.get("rt_freeze_const_globals"))) { append(base_init_syms, cons("rt_freeze_const_globals", top_syms)) } else { append(base_init_syms, top_syms) }) });
        let n_init = xal_list_len(init_syms);
        let sym_va2 = map_put(sym_va, "xa_init_program", al_wrap((4194304 + init_off)));
        let init_end = if al_truthy(&(is_a64)) {
            al_wrap((init_off + al_wrap((28 + al_wrap((n_init * 4))))))
        } else {
            al_wrap((init_off + al_wrap((10 + al_wrap((n_init * 5))))))
        };
        let n_init_ven = if (al_truthy(&(is_a64)) && al_truthy(&(ven_counts))) {
            al_map_get_or(ven_counts, -1, 0)
        } else {
            0
        };
        let codeend = al_wrap((init_end + al_wrap((n_init_ven * 16))));
        if (al_truthy(&(is_a64)) && (al_wrap((codeend - init_off)) > 134217724)) {
            vec![
                None,
                None,
                0,
                0,
                None,
                None,
                None,
                "xa_init_program: AArch64 .text + veneers exceeds 134217724 bytes",
                0
            ]
        } else {
            vec![
                toffs_map,
                init_syms,
                init_off,
                init_end,
                sym_va2,
                reverse(rt_rev),
                reverse(nonrt_rev),
                None,
                codeend
            ]
        }
    } else {
        let pair = head(iobjs);
        let idx = head(pair);
        let obj = tail(pair);
        let obj_id = al_at(obj, 0);
        let init_sym = al_at(obj, 1);
        let is_rt = al_at(obj, 2);
        let tlen = (al_at(obj, 3)).len();
        let tdefs = al_at(obj, 7);
        let n_ven = if (al_truthy(&(is_a64)) && al_truthy(&(ven_counts))) {
            al_map_get_or(ven_counts, idx, 0)
        } else {
            0
        };
        let vbytes = al_wrap((n_ven * 16));
        if (al_truthy(&(is_a64)) && (!((tlen & 3) == 0))) {
            vec![
                None,
                None,
                0,
                0,
                None,
                None,
                None,
                concat("Object ", obj_id, ": malformed AArch64 .text length (not a multiple of 4)"),
                0
            ]
        } else if (al_truthy(&(is_a64)) && (al_wrap((tlen + vbytes)) > 134217724)) {
            vec![
                None,
                None,
                0,
                0,
                None,
                None,
                None,
                concat("Object ", obj_id, ": AArch64 .text + veneers exceeds 134217724 bytes"),
                0
            ]
        } else {
            let pad = xal_align_pad(cur_off, (if al_truthy(&(is_a64)) { 32 } else { 64 }));
            let obj_off = al_wrap((cur_off + pad));
            let (sym_va2, err) = xal_reg_defs(tdefs, al_wrap((4194304 + obj_off)), tlen, vec![obj_id, "TEXT_DEF"], sym_va);
            if al_truthy(&(err)) {
                vec![None, None, 0, 0, None, None, None, err, 0]
            } else {
                let n_inits = if (al_truthy(&(init_sym)) &&
                        (!(init_sym == "")) &&
                        (!(init_sym == "NONE")) &&
                        (!(init_sym == "_start"))) {
                    cons(init_sym, init_syms_rev)
                } else {
                    init_syms_rev
                };
                let n_rt = (if al_truthy(&(is_rt)) { cons(pair, rt_rev) } else { rt_rev });
                let n_nrt = (if al_truthy(&(is_rt)) { nonrt_rev } else { cons(pair, nonrt_rev) });
                xal_p1_text(tail(iobjs), al_wrap((obj_off + al_wrap((tlen + vbytes)))), sym_va2, map_put(toffs_map, idx, obj_off), n_inits, n_rt, n_nrt, is_a64, ven_counts)
            }
        }
    }
}

/// Start Pass 1a .text layout after the 176-byte ELF64 header and two program headers (first object aligns up to 192 = 0x4000c0).
pub fn xal_p1_text_start(iobjs: Vec<XalIdxobjpair>, is_a64: bool, ven_counts: Val) -> Vec<Val> {
    xal_p1_text(iobjs, 176, HashMap::new(), HashMap::new(), None, None, None, is_a64, ven_counts)
}

/// AArch64 per-object x16 veneer island planner (deduplicated by target VA per object)
/// Reserve a 16-byte deduplicated x16 branch veneer slot when an AArch64 branch target exceeds threshold distance.
pub fn xal_a64_add_veneer(tva: i64, vmap: XalIdxintmap, vlist_rev: XalIntlist, next_voff: i64) -> Val {
    if al_truthy(&(vmap.get(tva))) {
        (vmap, vlist_rev, next_voff)
    } else {
        let vva = al_wrap((4194304 + next_voff));
        (map_put(vmap, tva, vva), cons(tva, vlist_rev), al_wrap((next_voff + 16)))
    }
}

/// Test the inclusive veneer threshold in either direction without taking an absolute value.
pub fn xal_a64_outside_thresh(delta: i64, thresh: i64) -> bool {
    ((delta >= thresh) || (delta <= al_wrap((0 - thresh))))
}

/// Pack the current text addresses for an object's external symbols. Zero means unresolved at layout time.
pub fn xal_a64_text_vas_loop(bin: String, pos: i64, n: i64, sym_va: XalIntmap, chunks: XalStrlist) -> String {
    if (pos >= n) {
        bytes_concat(reverse(chunks))
    } else {
        let (sym_2, next) = xal_read_str_at(bin, pos);
        let va = sym_va.get(sym_2);
        xal_a64_text_vas_loop(bin, next, n, sym_va, cons(bytes_u64((if al_truthy(&(va)) { va } else { 0 })), chunks))
    }
}

/// Plan out-of-range CALL26/JUMP26 veneer slots using one packed text-address lookup per branch.
pub fn xal_a64_scan_obj_rels(tr: String, pos: i64, rlen: i64, text_va: i64, text_vas: String, thresh: i64, vmap: XalIdxintmap, vlist_rev: XalIntlist, next_voff: i64) -> Val {
    if (pos >= rlen) {
        (vmap, vlist_rev, next_voff)
    } else {
        let raw_off = bytes_u32_at(tr, pos);
        if (raw_off < 1073741824) {
            let tc = bytes_u32_at(tr, al_wrap((pos + 4)));
            let tva = (if (tc >= 2684354560) { 0 } else { (if (tc >= 2147483648) { al_wrap((text_va + (tc & 536870911))) } else { (if (tc < (text_vas.len() >> 3)) { bytes_u64_at(text_vas, al_wrap((tc << 3))) } else { panic!("{}", "Relocation symbol index out of bounds") }) }) });
            let pc = al_wrap((text_va + (raw_off & 536870911)));
            if ((!(tva == 0)) && al_truthy(&(xal_a64_outside_thresh(al_wrap((tva - pc)), thresh)))) {
                let (vm2, vl2, nv2) = xal_a64_add_veneer(tva, vmap, vlist_rev, next_voff);
                xal_a64_scan_obj_rels(tr, al_wrap((pos + 8)), rlen, text_va, text_vas, thresh, vm2, vl2, nv2)
            } else {
                xal_a64_scan_obj_rels(tr, al_wrap((pos + 8)), rlen, text_va, text_vas, thresh, vmap, vlist_rev, next_voff)
            }
        } else {
            xal_a64_scan_obj_rels(tr, al_wrap((pos + 8)), rlen, text_va, text_vas, thresh, vmap, vlist_rev, next_voff)
        }
    }
}

/// Compute per-object AArch64 veneer tables and slot counts across all linked objects.
pub fn xal_a64_scan_objs(iobjs: Vec<XalIdxobjpair>, toffs_map: XalIdxintmap, sym_va: XalIntmap, thresh: i64, obj_vmaps: HashMap<i64, XalIdxintmap>, obj_vlists: HashMap<i64, XalIntlist>, ven_counts: XalIdxintmap) -> Val {
    if iobjs.is_none() {
        (obj_vmaps, obj_vlists, ven_counts)
    } else {
        let pair = head(iobjs);
        let idx = head(pair);
        let obj = tail(pair);
        let tr = al_at(obj, 11);
        let rlen = tr.len();
        if (rlen == 0) {
            xal_a64_scan_objs(tail(iobjs), toffs_map, sym_va, thresh, obj_vmaps, obj_vlists, ven_counts)
        } else {
            let rs = al_at(obj, 13);
            let text_vas = xal_a64_text_vas_loop(rs, 0, rs.len(), sym_va, None);
            let obj_off = toffs_map.get(idx);
            let ven_start = al_wrap((obj_off + (al_at(obj, 3)).len()));
            let (vm2, vl_rev, _nv2) = xal_a64_scan_obj_rels(tr, 0, rlen, al_wrap((4194304 + obj_off)), text_vas, thresh, HashMap::new(), None, ven_start);
            if vl_rev.is_none() {
                xal_a64_scan_objs(tail(iobjs), toffs_map, sym_va, thresh, obj_vmaps, obj_vlists, ven_counts)
            } else {
                let vl = reverse(vl_rev);
                xal_a64_scan_objs(tail(iobjs), toffs_map, sym_va, thresh, map_put(obj_vmaps, idx, vm2), map_put(obj_vlists, idx, vl), map_put(ven_counts, idx, xal_list_len(vl)))
            }
        }
    }
}

/// Scan synthesized xa_init_program AArch64 BL calls and reserve veneer slots for out-of-range init targets.
pub fn xal_a64_scan_inits(init_syms: XalStrlist, cur_off: i64, sym_va: XalIntmap, thresh: i64, vmap: XalIdxintmap, vlist_rev: XalIntlist, next_voff: i64) -> Val {
    if init_syms.is_none() {
        (vmap, vlist_rev, next_voff)
    } else {
        let tva = sym_va.get(head(init_syms));
        let pc = al_wrap((4194304 + cur_off));
        if (al_truthy(&(tva)) && al_truthy(&(xal_a64_outside_thresh(al_wrap((tva - pc)), thresh)))) {
            let (vm2, vl2, nv2) = xal_a64_add_veneer(tva, vmap, vlist_rev, next_voff);
            xal_a64_scan_inits(tail(init_syms), al_wrap((cur_off + 4)), sym_va, thresh, vm2, vl2, nv2)
        } else {
            xal_a64_scan_inits(tail(init_syms), al_wrap((cur_off + 4)), sym_va, thresh, vmap, vlist_rev, next_voff)
        }
    }
}

/// Plan all per-object and xa_init_program AArch64 veneers for the current .text layout iteration.
pub fn xal_collect_a64_veneers(iobjs: Vec<XalIdxobjpair>, toffs_map: XalIdxintmap, sym_va: XalIntmap, init_off: i64, init_syms: XalStrlist, init_end: i64, thresh: i64) -> Vec<Val> {
    let (obj_vmaps, obj_vlists, vc1) = xal_a64_scan_objs(iobjs, toffs_map, sym_va, thresh, HashMap::new(), HashMap::new(), HashMap::new());
    let (init_vmap, init_vl_rev, codeend) = xal_a64_scan_inits(init_syms, al_wrap((init_off + 16)), sym_va, thresh, HashMap::new(), None, init_end);
    let init_vl = reverse(init_vl_rev);
    let vc2 = (if init_vl.is_none() { vc1 } else { map_put(vc1, -1, xal_list_len(init_vl)) });
    vec![obj_vmaps, obj_vlists, init_vmap, init_vl, codeend, vc2]
}

/// Check whether two fixnum-keyed maps hold equal values for every listed key.
pub fn xal_map_fx_keys_eq(ks: XalIntlist, m1: XalIdxintmap, m2: XalIdxintmap) -> bool {
    if ks.is_none() {
        true
    } else {
        let k = head(ks);
        if (m1.get(k) == m2.get(k)) {
            xal_map_fx_keys_eq(tail(ks), m1, m2)
        } else {
            None
        }
    }
}

/// Test structural equality of two per-object veneer-count maps for fixed-point convergence.
pub fn xal_map_fx_eq(m1: XalIdxintmap, m2: XalIdxintmap) -> bool {
    (if (m1.len() == m2.len()) { xal_map_fx_keys_eq(map_keys(m1), m1, m2) } else { None })
}

/// Iterate AArch64 .text layout and veneer planning (up to 64 rounds) until veneer counts reach a fixed point.
pub fn xal_p1_layout_a64_loop(iobjs: Vec<XalIdxobjpair>, thresh: i64, ven_counts: XalIdxintmap, iter: i64) -> Vec<Val> {
    if (iter >= 64) {
        vec![
            None,
            None,
            0,
            0,
            None,
            None,
            None,
            None,
            None,
            None,
            None,
            0,
            "AArch64 veneer layout failed to converge"
        ]
    } else {
        let r = xal_p1_text_start(iobjs, true, ven_counts);
        let err1 = al_at(r, 7);
        if al_truthy(&(err1)) {
            vec![None, None, 0, 0, None, None, None, None, None, None, None, 0, err1]
        } else {
            let toffs_map = al_at(r, 0);
            let init_syms = al_at(r, 1);
            let init_off = al_at(r, 2);
            let init_end = al_at(r, 3);
            let sym_va1 = al_at(r, 4);
            let rt_iobjs = al_at(r, 5);
            let nonrt_iobjs = al_at(r, 6);
            let codeend0 = al_at(r, 8);
            let vres = xal_collect_a64_veneers(iobjs, toffs_map, sym_va1, init_off, init_syms, init_end, thresh);
            let new_vc = al_at(vres, 5);
            if al_truthy(&(xal_map_fx_eq(ven_counts, new_vc))) {
                vec![
                    toffs_map,
                    init_syms,
                    init_off,
                    init_end,
                    sym_va1,
                    rt_iobjs,
                    nonrt_iobjs,
                    al_at(vres, 0),
                    al_at(vres, 1),
                    al_at(vres, 2),
                    al_at(vres, 3),
                    codeend0,
                    None
                ]
            } else {
                xal_p1_layout_a64_loop(iobjs, thresh, new_vc, al_wrap((iter + 1)))
            }
        }
    }
}

/// Execute Pass 1a .text layout, running iterative veneer convergence on AArch64 or a single pass on x86-64.
pub fn xal_p1_layout_text(iobjs: Vec<XalIdxobjpair>, is_a64: bool, veneer_thresh: i64) -> Vec<Val> {
    if al_truthy(&(is_a64)) {
        xal_p1_layout_a64_loop(iobjs, veneer_thresh, HashMap::new(), 0)
    } else {
        let r = xal_p1_text_start(iobjs, None, None);
        vec![
            al_at(r, 0),
            al_at(r, 1),
            al_at(r, 2),
            al_at(r, 3),
            al_at(r, 4),
            al_at(r, 5),
            al_at(r, 6),
            None,
            None,
            None,
            None,
            al_at(r, 8),
            al_at(r, 7)
        ]
    }
}

/// Pass 1b: Lay out cdata sections (registers ONLY non-xclo cdata defs; xclo defs resolve lazily!)
pub fn xal_p1_cdata_loop(iobjs: Vec<XalIdxobjpair>, cur_dlen: i64, datavaddr: i64, sym_va: XalIntmap, cva_map: XalIdxintmap) -> Vec<Val> {
    if iobjs.is_none() {
        vec![cur_dlen, sym_va, cva_map, None]
    } else {
        let pair = head(iobjs);
        let idx = head(pair);
        let obj = tail(pair);
        let obj_id = al_at(obj, 0);
        let clen = (al_at(obj, 6)).len();
        let cdefs = al_at(obj, 10);
        let crels = al_at(obj, 12);
        let xdefs = al_at(obj, 15);
        if ((clen == 0) && (cdefs.len() == 0) && (xdefs.len() == 0) && (crels.len() == 0)) {
            xal_p1_cdata_loop(tail(iobjs), cur_dlen, datavaddr, sym_va, map_put(cva_map, idx, 0))
        } else {
            let base = al_wrap((cur_dlen + xal_align_pad(cur_dlen, 8)));
            let cva = al_wrap((datavaddr + base));
            let (sym_va2, err) = xal_reg_defs(cdefs, cva, clen, vec![obj_id, "CDATA_DEF"], sym_va);
            if al_truthy(&(err)) {
                vec![0, None, None, err]
            } else {
                xal_p1_cdata_loop(tail(iobjs), al_wrap((base + clen)), datavaddr, sym_va2, map_put(cva_map, idx, cva))
            }
        }
    }
}

/// Lay out a group of objects' .cdata sections (8-byte aligned) and register non-xclo global symbols.
pub fn xal_p1_cdata(iobjs: Vec<XalIdxobjpair>, cur_dlen: i64, datavaddr: i64, sym_va: XalIntmap, cva_map: XalIdxintmap) -> Val {
    let r = xal_p1_cdata_loop(iobjs, cur_dlen, datavaddr, sym_va, cva_map);
    (al_at(r, 0), al_at(r, 1), al_at(r, 2), al_at(r, 3))
}

/// Pass 1c: Lay out GDATA or MDATA sections, recording base VA per idx
pub fn xal_p1_gmdata_loop(iobjs: Vec<XalIdxobjpair>, byte_slot: i64, def_slot: i64, kind: String, cur_dlen: i64, datavaddr: i64, sym_va: XalIntmap, va_map: XalIdxintmap) -> Vec<Val> {
    if iobjs.is_none() {
        vec![cur_dlen, sym_va, va_map, None]
    } else {
        let pair = head(iobjs);
        let idx = head(pair);
        let obj = tail(pair);
        let obj_id = al_at(obj, 0);
        let slen = (al_at(obj, byte_slot)).len();
        let defs = al_at(obj, def_slot);
        if ((slen == 0) && (defs.len() == 0)) {
            xal_p1_gmdata_loop(tail(iobjs), byte_slot, def_slot, kind, cur_dlen, datavaddr, sym_va, map_put(va_map, idx, 0))
        } else {
            let base = al_wrap((cur_dlen + xal_align_pad(cur_dlen, 8)));
            let bva = al_wrap((datavaddr + base));
            let (sym_va2, err) = xal_reg_defs(defs, bva, slen, vec![obj_id, kind], sym_va);
            if al_truthy(&(err)) {
                vec![0, None, None, err]
            } else {
                xal_p1_gmdata_loop(tail(iobjs), byte_slot, def_slot, kind, al_wrap((base + slen)), datavaddr, sym_va2, map_put(va_map, idx, bva))
            }
        }
    }
}

/// Lay out contiguous .gdata or .mdata sections across all objects and register their global symbol VAs.
pub fn xal_p1_gmdata_start(iobjs: Vec<XalIdxobjpair>, spec: Vec<Val>, cur_dlen: i64, datavaddr: i64, sym_va: XalIntmap) -> Val {
    let r = xal_p1_gmdata_loop(iobjs, al_at(spec, 0), al_at(spec, 1), al_at(spec, 2), cur_dlen, datavaddr, sym_va, HashMap::new());
    (al_at(r, 0), al_at(r, 1), al_at(r, 2), al_at(r, 3))
}

/// Pass 1d: Single-pass direct exports collector (ZERO exp-map HAMT & ZERO sym-va lookups on local exports!)
/// Decode a packed closure/cstring field into a resolved .cdata VA (requiring at least need bytes) or an external
/// symbol string; an out-of-range local offset raises "<table> cdata offset out of range".
// local
fn xal_read_va_or_sym(bin: String, pos: i64, cdata_va: i64, cdata_len: i64, need: i64, table: String) -> Val {
    let off = xal_read_u32_at(bin, pos);
    if (off == 4294967295) {
        xal_read_str_at(bin, al_wrap((pos + 4)))
    } else if ((off < 0) || (al_wrap((off + need)) > cdata_len)) {
        panic!("{}", concat(table, " cdata offset out of range"));
    } else {
        (al_wrap((cdata_va + off)), al_wrap((pos + 4)))
    }
}

/// Decode an EXPORT closure/cstring field into a resolved .cdata VA or an external symbol string.
pub fn xal_read_exp_va_or_sym(bin: String, pos: i64, cdata_va: i64, cdata_len: i64, need: i64) -> Val {
    xal_read_va_or_sym(bin, pos, cdata_va, cdata_len, need, "export")
}

/// Scan one object's packed EXPORT table, emitting fast-path 24-byte entries unless duplicates or external refs appear.
pub fn xal_collect_exps_obj(bin: String, pos: i64, n: i64, cinfo: XalIntpair, seen: XalStrset, dups: XalVecmap, has_ext: bool, n_exps: i64, chunks: XalStrlist) -> Vec<Val> {
    if (pos >= n) {
        vec![seen, dups, has_ext, n_exps, chunks]
    } else {
        let cdata_va = head(cinfo);
        let cdata_len = tail(cinfo);
        xal_binds(
            (fn_(p1)(xal_read_str_at(bin, pos)))(
                clo_v(p2)(xal_read_exp_va_or_sym(bin, p1, cdata_va, cdata_len, 16)),
                cstr_v(p3)(xal_read_exp_va_or_sym(bin, p2, cdata_va, cdata_len, 8))
            ),
            {
                let ar = xal_u32_to_i32(xal_read_u32_at(bin, p3));
                let np = al_wrap((p3 + 4));
                let ext_now = (if al_truthy(&(has_ext)) { has_ext } else { (stringp(clo_v) || stringp(cstr_v)) });
                if al_truthy(&(seen.get(fn_))) {
                    xal_collect_exps_obj(bin, np, n, cinfo, seen, map_put(dups, fn_, vec![clo_v, cstr_v, ar]), ext_now, n_exps, None)
                } else {
                    let nseen = map_put(seen, fn_, true);
                    let nch = if (al_truthy(&(ext_now)) || (dups.len() > 0)) {
                        None
                    } else {
                        cons(bytes_u64(ar), cons(bytes_u64(clo_v), cons(bytes_u64(cstr_v), chunks)))
                    };
                    xal_collect_exps_obj(bin, np, n, cinfo, nseen, dups, ext_now, al_wrap((n_exps + 1)), nch)
                }
            }
        )
    }
}

/// Pair an object's resolved .cdata base VA with its .cdata length for packed-table field decoding.
// local
fn xal_obj_cinfo(cva_map: XalIdxintmap, idx: i64, obj: Vec<Val>) -> XalIntpair {
    cons(cva_map.get(idx), (al_at(obj, 6)).len())
}

/// Return an object's packed BTBL section (slot 23), or "" for objects decoded from formats without one.
// local
fn xal_obj_btbl(obj: Vec<Val>) -> String {
    if (obj.len() > 23) {
        al_at(obj, 23)
    } else {
        ""
    }
}

/// Build the 24-byte public xa_exports_table terminator (carrying BTBL magic 1112817986 when BTBL follows).
pub fn xal_exports_term_bytes(has_btbl: bool) -> String {
    if al_truthy(&(has_btbl)) {
        bytes_concat(vec![bytes_u64(0), bytes_u64(1112817986), bytes_u64(0)])
    } else {
        xal_zeros(24)
    }
}

/// Collect all objects' exports in a single pass, producing finished xa_exports_table bytes on the fast path.
pub fn xal_collect_exps_all(iobjs: Vec<XalIdxobjpair>, cva_map: XalIdxintmap, has_btbl: bool, seen: XalStrset, dups: XalVecmap, has_ext: bool, n_exps: i64, chunks: XalStrlist) -> Vec<Val> {
    if iobjs.is_none() {
        let fast_bytes = if (al_truthy(&(has_ext)) || (dups.len() > 0)) {
            None
        } else {
            bytes_concat(reverse(cons(xal_exports_term_bytes(has_btbl), chunks)))
        };
        vec![n_exps, dups, has_ext, fast_bytes]
    } else {
        let pair = head(iobjs);
        let idx = head(pair);
        let obj = tail(pair);
        let ebin = al_at(obj, 14);
        let elen = ebin.len();
        if (elen == 0) {
            xal_collect_exps_all(tail(iobjs), cva_map, has_btbl, seen, dups, has_ext, n_exps, chunks)
        } else {
            let r = xal_collect_exps_obj(ebin, 0, elen, xal_obj_cinfo(cva_map, idx, obj), seen, dups, has_ext, n_exps, chunks);
            xal_collect_exps_all(tail(iobjs), cva_map, has_btbl, al_at(r, 0), al_at(r, 1), al_at(r, 2), al_at(r, 3), al_at(r, 4))
        }
    }
}

/// Run the fast single-pass export collector and report duplicate/external flags for slow-path fallback.
pub fn xal_collect_exps_fast(iobjs: Vec<XalIdxobjpair>, cva_map: XalIdxintmap, has_btbl: bool) -> Val {
    let r = xal_collect_exps_all(iobjs, cva_map, has_btbl, HashMap::new(), HashMap::new(), None, 0, None);
    (al_at(r, 0), al_at(r, 1), al_at(r, 2), al_at(r, 3))
}

/// Decode a BTBL closure/cstring field into a resolved .cdata VA or an external symbol string.
pub fn xal_read_btbl_va_or_sym(bin: String, pos: i64, cdata_va: i64, cdata_len: i64, need: i64) -> Val {
    xal_read_va_or_sym(bin, pos, cdata_va, cdata_len, need, "btbl")
}

/// Resolve a decoded field: local VAs pass through, external names map through sym-va (nil when unresolved).
// local
fn xal_field_va(v: Val, sym_va: XalIntmap) -> Val {
    if stringp(v) {
        sym_va.get(v)
    } else {
        v
    }
}

/// Record v as a missing symbol (once, in first-seen order) when its resolved va is nil.
// local
fn xal_note_missing(v: Val, va: Val, mm: XalStrset, mr: XalStrlist) -> Val {
    if (al_truthy(&(va)) || al_truthy(&(mm.get(v)))) {
        (mm, mr)
    } else {
        (map_put(mm, v, true), cons(v, mr))
    }
}

/// Record the two fields of one table row as missing symbols, in the given order, when they did not resolve.
// local
fn xal_note_missing2(v1: Val, va1: Val, v2: Val, va2: Val, mm: XalStrset, mr: XalStrlist) -> Val {
    let (mm1, mr1) = xal_note_missing(v1, va1, mm, mr);
    xal_note_missing(v2, va2, mm1, mr1)
}

/// Slow-path row emitter: append the resolved (tag clo cstr) u64 row, or record the unresolved fields as missing.
/// Returns (values mm mr chunks); once any symbol is missing, rows are no longer accumulated.
// local
fn xal_slow_row(tag: i64, cv: Val, sv: Val, sym_va: XalIntmap, mm: XalStrset, mr: XalStrlist, chunks: XalStrlist) -> Val {
    let clo_va = xal_field_va(cv, sym_va);
    let cstr_va = xal_field_va(sv, sym_va);
    if (al_truthy(&(clo_va)) && al_truthy(&(cstr_va))) {
        (mm, mr, if al_truthy(&(mr)) {
            chunks
        } else {
            cons(bytes_u64(tag), cons(bytes_u64(clo_va), cons(bytes_u64(cstr_va), chunks)))
        })
    } else {
        let (mm2, mr2) = xal_note_missing2(sv, cstr_va, cv, clo_va, mm, mr);
        (mm2, mr2, chunks)
    }
}

/// Compute the non-user code barrier VA for one object (covering runtime, init/top/hooks, and veneers), or nil if none.
pub fn xal_obj_barrier_va(obj: Vec<Val>, idx: i64, toffs_map: XalIdxintmap, is_a64: bool, obj_vlists: Val) -> Val {
    let tlen = (al_at(obj, 3)).len();
    let vlist = (if (al_truthy(&(is_a64)) && al_truthy(&(obj_vlists))) { obj_vlists.get(idx) } else { None });
    let vbytes = (if vlist.is_none() { 0 } else { al_wrap((xal_list_len(vlist) * 16)) });
    let tot_tlen = al_wrap((tlen + vbytes));
    let ute = (if (obj.len() > 24) { al_at(obj, 24) } else { None });
    let eff_ute = (if (!ute.is_none()) { ute } else { (if al_truthy(&(al_at(obj, 2))) { 0 } else { (if (vbytes > 0) { tlen } else { None }) }) });
    if ((!eff_ute.is_none()) && (eff_ute < tot_tlen)) {
        al_wrap((4194304 + al_wrap((toffs_map.get(idx) + eff_ute))))
    } else {
        None
    }
}

/// Emit fixed-width local BTBL rows directly and fall back to the symbolic decoder for external fields.
pub fn xal_collect_btbl_bin(bin: String, pos: i64, n: i64, cinfo: XalIntpair, has_ext: bool, n_bt: i64, chunks: XalStrlist, zero: String) -> Vec<Val> {
    if (pos >= n) {
        vec![has_ext, n_bt, chunks]
    } else if (al_wrap((pos + 8)) > n) {
        panic!("{}", "Truncated or malformed binary u32");
    } else {
        let clo = bytes_u32_at(bin, pos);
        let name = bytes_u32_at(bin, al_wrap((pos + 4)));
        let cva = head(cinfo);
        let clen = tail(cinfo);
        if ((!(clo == 4294967295)) && (!(name == 4294967295))) {
            if ((al_wrap((clo + 16)) > clen) || (name >= clen)) {
                panic!("{}", "btbl cdata offset out of range");
            } else {
                let nch = if al_truthy(&(has_ext)) {
                    None
                } else {
                    cons(zero, cons(bytes_u64(al_wrap((cva + clo))), cons(bytes_u64(al_wrap((cva + name))), chunks)))
                };
                xal_collect_btbl_bin(bin, al_wrap((pos + 8)), n, cinfo, has_ext, al_wrap((n_bt + 1)), nch, zero)
            }
        } else {
            let (_clo, p1) = xal_read_btbl_va_or_sym(bin, pos, cva, clen, 16);
            let (_name, p2) = xal_read_btbl_va_or_sym(bin, p1, cva, clen, 1);
            xal_collect_btbl_bin(bin, p2, n, cinfo, true, al_wrap((n_bt + 1)), None, zero)
        }
    }
}

/// Scan a legacy non-runtime object's EXPORT table as fallback BTBL entries when the object carries no BTBL section.
pub fn xal_collect_btbl_exp_fallback(bin: String, pos: i64, n: i64, cinfo: XalIntpair, has_ext: bool, n_bt: i64, chunks: XalStrlist) -> Vec<Val> {
    if (pos >= n) {
        vec![has_ext, n_bt, chunks]
    } else {
        let cdata_va = head(cinfo);
        let cdata_len = tail(cinfo);
        xal_binds(
            (_fn(p1)(xal_read_str_at(bin, pos)))(
                clo_v(p2)(xal_read_btbl_va_or_sym(bin, p1, cdata_va, cdata_len, 16)),
                cstr_v(p3)(xal_read_btbl_va_or_sym(bin, p2, cdata_va, cdata_len, 1))
            ),
            {
                let _chk = xal_check_range(bin, p3, 4, "btbl fallback arity");
                let ext_now = (if al_truthy(&(has_ext)) { has_ext } else { (stringp(clo_v) || stringp(cstr_v)) });
                let nch = if al_truthy(&(ext_now)) {
                    None
                } else {
                    cons(bytes_u64(0), cons(bytes_u64(clo_v), cons(bytes_u64(cstr_v), chunks)))
                };
                xal_collect_btbl_exp_fallback(bin, al_wrap((p3 + 4)), n, cinfo, ext_now, al_wrap((n_bt + 1)), nch)
            }
        )
    }
}

/// Collect all objects' BTBL entries and non-user code barriers in a single pass, building finished BTBL bytes on the fast path.
pub fn xal_collect_btbl_all(iobjs: Vec<XalIdxobjpair>, cva_map: XalIdxintmap, toffs_map: XalIdxintmap, is_a64: bool, obj_vlists: Val, has_ext: bool, n_bt: i64, chunks: XalStrlist) -> Vec<Val> {
    if iobjs.is_none() {
        let fast_bytes = (if (n_bt == 0) { "" } else { (if al_truthy(&(has_ext)) { None } else { bytes_concat(reverse(cons(xal_zeros(24), chunks))) }) });
        vec![n_bt, has_ext, fast_bytes]
    } else {
        let pair = head(iobjs);
        let idx = head(pair);
        let obj = tail(pair);
        let cinfo = xal_obj_cinfo(cva_map, idx, obj);
        let btbin = xal_obj_btbl(obj);
        let btlen = btbin.len();
        let ebin = al_at(obj, 14);
        let elen = ebin.len();
        let r = (if (btlen > 0) { xal_collect_btbl_bin(btbin, 0, btlen, cinfo, has_ext, n_bt, chunks, bytes_u64(0)) } else { (if ((!(al_truthy(&(al_at(obj, 2))))) && (elen > 0)) { xal_collect_btbl_exp_fallback(ebin, 0, elen, cinfo, has_ext, n_bt, chunks) } else { vec![has_ext, n_bt, chunks] }) });
        let ext1 = al_at(r, 0);
        let n1 = al_at(r, 1);
        let ch1 = al_at(r, 2);
        let bar_va = xal_obj_barrier_va(obj, idx, toffs_map, is_a64, obj_vlists);
        let n2 = (if al_truthy(&(bar_va)) { al_wrap((n1 + 1)) } else { n1 });
        let ch2 = if (bar_va.is_none() || al_truthy(&(ext1))) {
            ch1
        } else {
            cons(bytes_u64(bar_va), cons(bytes_u64(0), cons(bytes_u64(1), ch1)))
        };
        xal_collect_btbl_all(tail(iobjs), cva_map, toffs_map, is_a64, obj_vlists, ext1, n2, ch2)
    }
}

/// Run the fast single-pass BTBL collector across all objects, returning entry count, external-ref flag, and optional finished bytes.
pub fn xal_collect_btbl_fast(iobjs: Vec<XalIdxobjpair>, cva_map: XalIdxintmap, toffs_map: XalIdxintmap, is_a64: bool, obj_vlists: Val) -> Val {
    let r = xal_collect_btbl_all(iobjs, cva_map, toffs_map, is_a64, obj_vlists, None, 0, None);
    (al_at(r, 0), al_at(r, 1), al_at(r, 2))
}

/// Pass 2a: Resolve external rel-syms-bin -> flat u64 VA string, with lazy xclo:* fallback!
/// Resolve one object's interned external symbols into a packed u64 VA table, recording any missing symbols.
pub fn xal_resolve_obj_syms_loop(bin: String, pos: i64, n: i64, sym_va: XalIntmap, miss_map: XalStrset, miss_rev: XalStrlist, vas_rev: XalStrlist, had_miss: bool) -> Vec<Val> {
    if (pos >= n) {
        vec![
            (if vas_rev.is_none() { "" } else { bytes_concat(reverse(vas_rev)) }),
            miss_map,
            miss_rev,
            had_miss
        ]
    } else {
        let (sym_2, npos) = xal_read_str_at(bin, pos);
        let va = sym_va.get(sym_2);
        if al_truthy(&(va)) {
            xal_resolve_obj_syms_loop(bin, npos, n, sym_va, miss_map, miss_rev, cons(bytes_u64(va), vas_rev), had_miss)
        } else if al_truthy(&(miss_map.get(sym_2))) {
            xal_resolve_obj_syms_loop(bin, npos, n, sym_va, miss_map, miss_rev, cons(bytes_u64(0), vas_rev), true)
        } else {
            xal_resolve_obj_syms_loop(bin, npos, n, sym_va, map_put(miss_map, sym_2, true), cons(sym_2, miss_rev), cons(bytes_u64(0), vas_rev), true)
        }
    }
}

/// Resolve an object's rel-syms binary against global sym-va and accumulate unresolved symbol names.
pub fn xal_resolve_obj(rbin: String, sym_va: XalIntmap, miss_map: XalStrset, miss_rev: XalStrlist) -> Val {
    let r = xal_resolve_obj_syms_loop(rbin, 0, rbin.len(), sym_va, miss_map, miss_rev, None, None);
    (al_at(r, 0), al_at(r, 1), al_at(r, 2), al_at(r, 3))
}

/// Resolve external symbol VA tables for all objects, tracking which objects had unresolved symbols.
pub fn xal_resolve_all_objs_loop(iobjs: Vec<XalIdxobjpair>, sym_va: XalIntmap, miss_map: XalStrset, miss_rev: XalStrlist, vas_map: XalIdxstrmap, miss_iobjs: Vec<XalIdxobjpair>) -> Vec<Val> {
    if iobjs.is_none() {
        vec![vas_map, miss_map, miss_rev, reverse(miss_iobjs)]
    } else {
        let pair = head(iobjs);
        let idx = head(pair);
        let rbin = al_at(tail(pair), 13);
        if (rbin.len() == 0) {
            xal_resolve_all_objs_loop(tail(iobjs), sym_va, miss_map, miss_rev, map_put(vas_map, idx, ""), miss_iobjs)
        } else {
            let (vbin, mm2, mr2, hmiss) = xal_resolve_obj(rbin, sym_va, miss_map, miss_rev);
            xal_resolve_all_objs_loop(tail(iobjs), sym_va, mm2, mr2, map_put(vas_map, idx, vbin), (if al_truthy(&(hmiss)) { cons(pair, miss_iobjs) } else { miss_iobjs }))
        }
    }
}

/// Run Pass 2a symbol resolution across all objects to produce per-object VA tables and missing-symbol lists.
pub fn xal_resolve_all_objs(iobjs: Vec<XalIdxobjpair>, sym_va: XalIntmap) -> Val {
    let r = xal_resolve_all_objs_loop(iobjs, sym_va, HashMap::new(), None, HashMap::new(), None);
    (al_at(r, 0), al_at(r, 1), al_at(r, 2), al_at(r, 3))
}

/// Check whether any unresolved symbol starts with 'xclo:', triggering lazy closure symbol registration.
pub fn xal_has_xclo_sym(syms: XalStrlist) -> bool {
    if syms.is_none() {
        None
    } else {
        let s = head(syms);
        if ((s.len() >= 5) && al_truthy(&(string_eq_at(s, 0, "xclo:")))) {
            true
        } else {
            xal_has_xclo_sym(tail(syms))
        }
    }
}

/// Scan xclo-defs-bin in forward object order (last-defun-wins, except first-wins for a COMDAT template instance),
/// inserting ONLY syms needed in need-map!
pub fn xal_scan_xclo_defs_loop(xbin: String, pos: i64, n: i64, cva: i64, cdata_len: i64, need_map: XalStrset, sym_va: XalIntmap) -> XalIntmap {
    if (pos >= n) {
        sym_va
    } else {
        let off = xal_read_u32_at(xbin, pos);
        let slen = xal_read_u32_at(xbin, al_wrap((pos + 4)));
        let s0 = al_wrap((pos + 8));
        let sym_2 = xal_read_slice_at(xbin, s0, slen, "xclo def sym");
        let s1 = al_wrap((s0 + slen));
        if ((off < 0) || (al_wrap((off + 16)) > cdata_len)) {
            panic!("{}", "xclo def offset out of range");
        } else if (al_truthy(&(need_map.get(sym_2))) &&
            (!(al_truthy(&(xal_comdat_sym_p(sym_2))) && sym_va.contains_key(sym_2)))) {
            xal_scan_xclo_defs_loop(xbin, s1, n, cva, cdata_len, need_map, map_put(sym_va, sym_2, al_wrap((cva + off))))
        } else {
            xal_scan_xclo_defs_loop(xbin, s1, n, cva, cdata_len, need_map, sym_va)
        }
    }
}

/// Lazily register only the deferred xclo:* closure VAs actually referenced by relocations or exports.
pub fn xal_resolve_lazy_xclo(iobjs: Vec<XalIdxobjpair>, cva_map: XalIdxintmap, need_map: XalStrset, sym_va: XalIntmap) -> XalIntmap {
    if iobjs.is_none() {
        sym_va
    } else {
        let pair = head(iobjs);
        let idx = head(pair);
        let obj = tail(pair);
        let xbin = al_at(obj, 15);
        let xlen = xbin.len();
        if (xlen == 0) {
            xal_resolve_lazy_xclo(tail(iobjs), cva_map, need_map, sym_va)
        } else {
            xal_resolve_lazy_xclo(tail(iobjs), cva_map, need_map, xal_scan_xclo_defs_loop(xbin, 0, xlen, cva_map.get(idx), (al_at(obj, 6)).len(), need_map, sym_va))
        }
    }
}

/// Re-resolve only objects that previously missed symbols after lazy xclo:* registration populates sym-va.
pub fn xal_reresolve_missed_objs(miss_iobjs: Vec<XalIdxobjpair>, sym_va: XalIntmap, vas_map: XalIdxstrmap, mm: XalStrset, mr: XalStrlist) -> Val {
    if miss_iobjs.is_none() {
        (vas_map, mm, mr)
    } else {
        let pair = head(miss_iobjs);
        let idx = head(pair);
        let rbin = al_at(tail(pair), 13);
        let (vbin, mm2, mr2, _hm) = xal_resolve_obj(rbin, sym_va, mm, mr);
        xal_reresolve_missed_objs(tail(miss_iobjs), sym_va, map_put(vas_map, idx, vbin), mm2, mr2)
    }
}

/// Verify every symbol in a list (such as init_syms) is defined in sym-va, recording any missing entries.
pub fn xal_check_sym_list(syms: XalStrlist, sym_va: XalIntmap, miss_map: XalStrset, miss_rev: XalStrlist) -> Val {
    if syms.is_none() {
        (miss_map, miss_rev)
    } else {
        let s = head(syms);
        if (al_truthy(&(sym_va.get(s))) || al_truthy(&(miss_map.get(s)))) {
            xal_check_sym_list(tail(syms), sym_va, miss_map, miss_rev)
        } else {
            xal_check_sym_list(tail(syms), sym_va, map_put(miss_map, s, true), cons(s, miss_rev))
        }
    }
}

/// Collect any external string symbols referenced by exports (only called when has-ext=t)
pub fn xal_collect_ext_exp_obj(bin: String, pos: i64, n: i64, cinfo: XalIntpair, sym_va: XalIntmap, mm: XalStrset, mr: XalStrlist) -> Vec<Val> {
    if (pos >= n) {
        vec![mm, mr]
    } else {
        let cdata_va = head(cinfo);
        let cdata_len = tail(cinfo);
        xal_binds(
            (_fn(p1)(xal_read_str_at(bin, pos)))(
                clo_v(p2)(xal_read_exp_va_or_sym(bin, p1, cdata_va, cdata_len, 16)),
                cstr_v(p3)(xal_read_exp_va_or_sym(bin, p2, cdata_va, cdata_len, 8))
            ),
            {
                let _chk = xal_check_range(bin, p3, 4, "export arity");
                let (mm2, mr2) = xal_note_missing2(clo_v, xal_field_va(clo_v, sym_va), cstr_v, xal_field_va(cstr_v, sym_va), mm, mr);
                xal_collect_ext_exp_obj(bin, al_wrap((p3 + 4)), n, cinfo, sym_va, mm2, mr2)
            }
        )
    }
}

/// Collect unresolved external closure/cstring symbols referenced by EXPORT tables across all objects.
pub fn xal_collect_ext_exp_all(iobjs: Vec<XalIdxobjpair>, cva_map: XalIdxintmap, sym_va: XalIntmap, mm: XalStrset, mr: XalStrlist) -> Val {
    if iobjs.is_none() {
        (mm, mr)
    } else {
        let pair = head(iobjs);
        let idx = head(pair);
        let obj = tail(pair);
        let ebin = al_at(obj, 14);
        let elen = ebin.len();
        if (elen == 0) {
            xal_collect_ext_exp_all(tail(iobjs), cva_map, sym_va, mm, mr)
        } else {
            let r = xal_collect_ext_exp_obj(ebin, 0, elen, xal_obj_cinfo(cva_map, idx, obj), sym_va, mm, mr);
            xal_collect_ext_exp_all(tail(iobjs), cva_map, sym_va, al_at(r, 0), al_at(r, 1))
        }
    }
}

/// Slow-path export table builder (only used when duplicate exports OR external export syms exist!)
/// Preserves EXACT first-seen insertion order with last-defun-wins via tiny dups & dup-done maps!
pub fn xal_build_exps_slow_obj(bin: String, pos: i64, n: i64, cinfo: XalIntpair, dups: XalVecmap, dup_done: XalStrset, sym_va: XalIntmap, mm: XalStrset, mr: XalStrlist, chunks: XalStrlist) -> Vec<Val> {
    if (pos >= n) {
        vec![dup_done, mm, mr, chunks]
    } else {
        let cdata_va = head(cinfo);
        let cdata_len = tail(cinfo);
        xal_binds(
            (fn_(p1)(xal_read_str_at(bin, pos)))(
                clo_v(p2)(xal_read_exp_va_or_sym(bin, p1, cdata_va, cdata_len, 16)),
                cstr_v(p3)(xal_read_exp_va_or_sym(bin, p2, cdata_va, cdata_len, 8))
            ),
            {
                let ar = xal_u32_to_i32(xal_read_u32_at(bin, p3));
                let np = al_wrap((p3 + 4));
                let drec = dups.get(fn_);
                if (al_truthy(&(drec)) && al_truthy(&(dup_done.get(fn_)))) {
                    xal_build_exps_slow_obj(bin, np, n, cinfo, dups, dup_done, sym_va, mm, mr, chunks)
                } else {
                    let ndone = (if al_truthy(&(drec)) { map_put(dup_done, fn_, true) } else { dup_done });
                    let row = (if al_truthy(&(drec)) { drec } else { vec![clo_v, cstr_v, ar] });
                    let (mm2, mr2, ch2) = xal_slow_row(al_at(row, 2), al_at(row, 0), al_at(row, 1), sym_va, mm, mr, chunks);
                    xal_build_exps_slow_obj(bin, np, n, cinfo, dups, ndone, sym_va, mm2, mr2, ch2)
                }
            }
        )
    }
}

/// Build the null-terminated xa_exports_table on the slow path when duplicate exports or external refs exist.
pub fn xal_build_exps_slow_all(iobjs: Vec<XalIdxobjpair>, cva_map: XalIdxintmap, has_btbl: bool, dups: XalVecmap, dup_done: XalStrset, sym_va: XalIntmap, mm: XalStrset, mr: XalStrlist, chunks: XalStrlist) -> Vec<Val> {
    if iobjs.is_none() {
        vec![
            if al_truthy(&(mr)) {
                ""
            } else {
                bytes_concat(reverse(cons(xal_exports_term_bytes(has_btbl), chunks)))
            },
            mm,
            mr
        ]
    } else {
        let pair = head(iobjs);
        let idx = head(pair);
        let obj = tail(pair);
        let ebin = al_at(obj, 14);
        let elen = ebin.len();
        if (elen == 0) {
            xal_build_exps_slow_all(tail(iobjs), cva_map, has_btbl, dups, dup_done, sym_va, mm, mr, chunks)
        } else {
            let r = xal_build_exps_slow_obj(ebin, 0, elen, xal_obj_cinfo(cva_map, idx, obj), dups, dup_done, sym_va, mm, mr, chunks);
            xal_build_exps_slow_all(tail(iobjs), cva_map, has_btbl, dups, al_at(r, 0), sym_va, al_at(r, 1), al_at(r, 2), al_at(r, 3))
        }
    }
}

/// Entrypoint for slow-path xa_exports_table construction preserving first-seen order with last-definition-wins.
pub fn xal_build_exps_slow(iobjs: Vec<XalIdxobjpair>, cfg: Vec<Val>, sym_va: XalIntmap, mm: XalStrset, mr: XalStrlist) -> Val {
    let r = xal_build_exps_slow_all(iobjs, al_at(cfg, 0), al_at(cfg, 2), al_at(cfg, 1), HashMap::new(), sym_va, mm, mr, None);
    (al_at(r, 0), al_at(r, 1), al_at(r, 2))
}

/// Collect unresolved external closure/cstring symbols from one object's packed BTBL section.
pub fn xal_collect_ext_btbl_bin(bin: String, pos: i64, n: i64, cinfo: XalIntpair, sym_va: XalIntmap, mm: XalStrset, mr: XalStrlist) -> Vec<Val> {
    if (pos >= n) {
        vec![mm, mr]
    } else {
        let cdata_va = head(cinfo);
        let cdata_len = tail(cinfo);
        xal_binds(
            (clo_v(p1)(xal_read_btbl_va_or_sym(bin, pos, cdata_va, cdata_len, 16)))(
                cstr_v(p2)(xal_read_btbl_va_or_sym(bin, p1, cdata_va, cdata_len, 1)),
                mm2(mr2)(xal_note_missing2(clo_v, xal_field_va(clo_v, sym_va), cstr_v, xal_field_va(cstr_v, sym_va), mm, mr))
            ),
            xal_collect_ext_btbl_bin(bin, p2, n, cinfo, sym_va, mm2, mr2)
        )
    }
}

/// Collect unresolved external closure/cstring symbols referenced by BTBL entries across all objects.
pub fn xal_collect_ext_btbl_all(iobjs: Vec<XalIdxobjpair>, cva_map: XalIdxintmap, sym_va: XalIntmap, mm: XalStrset, mr: XalStrlist) -> Val {
    if iobjs.is_none() {
        (mm, mr)
    } else {
        let pair = head(iobjs);
        let idx = head(pair);
        let obj = tail(pair);
        let cinfo = xal_obj_cinfo(cva_map, idx, obj);
        let btbin = xal_obj_btbl(obj);
        let btlen = btbin.len();
        let ebin = al_at(obj, 14);
        let elen = ebin.len();
        if (btlen > 0) {
            let r = xal_collect_ext_btbl_bin(btbin, 0, btlen, cinfo, sym_va, mm, mr);
            xal_collect_ext_btbl_all(tail(iobjs), cva_map, sym_va, al_at(r, 0), al_at(r, 1))
        } else if ((!(al_truthy(&(al_at(obj, 2))))) && (elen > 0)) {
            let r = xal_collect_ext_exp_obj(ebin, 0, elen, cinfo, sym_va, mm, mr);
            xal_collect_ext_btbl_all(tail(iobjs), cva_map, sym_va, al_at(r, 0), al_at(r, 1))
        } else {
            xal_collect_ext_btbl_all(tail(iobjs), cva_map, sym_va, mm, mr)
        }
    }
}

/// Resolve and emit one object's packed BTBL records on the slow path (when external symbol refs exist).
pub fn xal_build_btbl_slow_bin(bin: String, pos: i64, n: i64, cinfo: XalIntpair, sym_va: XalIntmap, mm: XalStrset, mr: XalStrlist, chunks: XalStrlist) -> Vec<Val> {
    if (pos >= n) {
        vec![mm, mr, chunks]
    } else {
        let cdata_va = head(cinfo);
        let cdata_len = tail(cinfo);
        xal_binds(
            (clo_v(p1)(xal_read_btbl_va_or_sym(bin, pos, cdata_va, cdata_len, 16)))(
                cstr_v(p2)(xal_read_btbl_va_or_sym(bin, p1, cdata_va, cdata_len, 1)),
                (mm2(mr2, ch2))(xal_slow_row(0, clo_v, cstr_v, sym_va, mm, mr, chunks))
            ),
            xal_build_btbl_slow_bin(bin, p2, n, cinfo, sym_va, mm2, mr2, ch2)
        )
    }
}

/// Resolve and emit a legacy non-runtime object's EXPORT records as BTBL entries on the slow path.
pub fn xal_build_btbl_slow_exp(bin: String, pos: i64, n: i64, cinfo: XalIntpair, sym_va: XalIntmap, mm: XalStrset, mr: XalStrlist, chunks: XalStrlist) -> Vec<Val> {
    if (pos >= n) {
        vec![mm, mr, chunks]
    } else {
        let cdata_va = head(cinfo);
        let cdata_len = tail(cinfo);
        xal_binds(
            (_fn(p1)(xal_read_str_at(bin, pos)))(
                clo_v(p2)(xal_read_btbl_va_or_sym(bin, p1, cdata_va, cdata_len, 16)),
                cstr_v(p3)(xal_read_btbl_va_or_sym(bin, p2, cdata_va, cdata_len, 1))
            ),
            {
                let _chk = xal_check_range(bin, p3, 4, "btbl slow fallback arity");
                let (mm2, mr2, ch2) = xal_slow_row(0, clo_v, cstr_v, sym_va, mm, mr, chunks);
                xal_build_btbl_slow_exp(bin, al_wrap((p3 + 4)), n, cinfo, sym_va, mm2, mr2, ch2)
            }
        )
    }
}

/// Build the null-terminated BTBL section across all objects on the slow path when external BTBL symbol refs exist.
pub fn xal_build_btbl_slow_all(iobjs: Vec<XalIdxobjpair>, cva_map: XalIdxintmap, toffs_map: XalIdxintmap, is_a64: bool, obj_vlists: Val, sym_va: XalIntmap, mm: XalStrset, mr: XalStrlist, chunks: XalStrlist) -> Vec<Val> {
    if iobjs.is_none() {
        vec![
            (if al_truthy(&(mr)) { "" } else { bytes_concat(reverse(cons(xal_zeros(24), chunks))) }),
            mm,
            mr
        ]
    } else {
        let pair = head(iobjs);
        let idx = head(pair);
        let obj = tail(pair);
        let cinfo = xal_obj_cinfo(cva_map, idx, obj);
        let btbin = xal_obj_btbl(obj);
        let btlen = btbin.len();
        let ebin = al_at(obj, 14);
        let elen = ebin.len();
        let r = (if (btlen > 0) { xal_build_btbl_slow_bin(btbin, 0, btlen, cinfo, sym_va, mm, mr, chunks) } else { (if ((!(al_truthy(&(al_at(obj, 2))))) && (elen > 0)) { xal_build_btbl_slow_exp(ebin, 0, elen, cinfo, sym_va, mm, mr, chunks) } else { vec![mm, mr, chunks] }) });
        let mm1 = al_at(r, 0);
        let mr1 = al_at(r, 1);
        let ch1 = al_at(r, 2);
        let bar_va = xal_obj_barrier_va(obj, idx, toffs_map, is_a64, obj_vlists);
        let ch2 = if (bar_va.is_none() || al_truthy(&(mr1))) {
            ch1
        } else {
            cons(bytes_u64(bar_va), cons(bytes_u64(0), cons(bytes_u64(1), ch1)))
        };
        xal_build_btbl_slow_all(tail(iobjs), cva_map, toffs_map, is_a64, obj_vlists, sym_va, mm1, mr1, ch2)
    }
}

/// Entrypoint for slow-path BTBL construction resolving external symbol references and appending per-object barriers.
pub fn xal_build_btbl_slow(iobjs: Vec<XalIdxobjpair>, cfg: Vec<Val>, sym_va: XalIntmap, mm: XalStrset, mr: XalStrlist) -> Val {
    let r = xal_build_btbl_slow_all(iobjs, al_at(cfg, 0), al_at(cfg, 1), al_at(cfg, 2), al_at(cfg, 3), sym_va, mm, mr, None);
    (al_at(r, 0), al_at(r, 1), al_at(r, 2))
}

/// Take at most the first k elements from a list (used to bound missing-symbol diagnostics).
pub fn xal_take_n<A>(xs: Vec<A>, k: i64, acc: Vec<A>) -> Vec<A> {
    if (xs.is_none() || (k <= 0)) {
        reverse(acc)
    } else {
        xal_take_n(tail(xs), al_wrap((k - 1)), cons(head(xs), acc))
    }
}

/// Format up to 20 unresolved symbol names (plus remaining count) into a link error message.
pub fn xal_format_missing(miss_list: XalStrlist) -> String {
    let tot = xal_list_len(miss_list);
    let prev = string_join(xal_take_n(miss_list, 20, None), ", ");
    let more = (if (tot > 20) { concat(" (+", (al_wrap((tot - 20))).to_string(), " more)") } else { "" });
    bytes_concat(vec!["Unresolved symbols (", tot.to_string(), "): ", prev, more])
}

/// Pass 2b: Per-object and split-slice relocation patching (local bit31 or packed external VA index)
/// Resolve a local relocation from its section VA, or index the packed external VA table directly.
pub fn xal_resolve_target(tc: i64, base_vas: Vec<i64>, vas_bin: String) -> Val {
    if (tc >= 2147483648) {
        let bva = al_at(base_vas, ((tc >> 29) & 3));
        if (bva == 0) {
            None
        } else {
            al_wrap((bva + (tc & 536870911)))
        }
    } else if (tc < (vas_bin.len() >> 3)) {
        bytes_u64_at(vas_bin, al_wrap((tc << 3)))
    } else {
        panic!("{}", "Relocation symbol index out of bounds");
    }
}

/// Apply sorted x86-64 PC-relative relocations. The bias translates object offsets into a job's text slice.
pub fn xal_patch_text_loop(tbytes: String, tlim: i64, pc_base: i64, rel_bin: String, pos: i64, rend: i64, base_vas: Vec<i64>, vas_bin: String, bias: i64, prev: i64, chunks: XalStrlist, obj_id: String) -> Vec<Val> {
    if (pos >= rend) {
        let c2 = if (prev < tlim) {
            cons((&tbytes[prev..tlim] /* approximate: byte-string sub, panics off a UTF-8 boundary */), chunks)
        } else {
            chunks
        };
        vec![bytes_concat(reverse(c2)), None]
    } else {
        let rel_off = al_wrap((bytes_u32_at(rel_bin, pos) - bias));
        let end = al_wrap((rel_off + 4));
        if (end > tlim) {
            vec![None, concat("Object ", obj_id, ": TEXT_REL32 offset out of range")]
        } else if (rel_off < prev) {
            vec![None, concat("Object ", obj_id, ": overlapping or unsorted TEXT_REL32")]
        } else {
            let tc = bytes_u32_at(rel_bin, al_wrap((pos + 4)));
            let tva = xal_resolve_target(tc, base_vas, vas_bin);
            if tva.is_none() {
                vec![None, concat("Object ", obj_id, ": local relocation targets unallocated section")]
            } else {
                let rel = al_wrap((tva - al_wrap((pc_base + rel_off))));
                if ((rel < -2147483648) || (rel > 2147483647)) {
                    vec![None, concat("Object ", obj_id, ": TEXT_REL32 overflow")]
                } else {
                    let c1 = if (rel_off > prev) {
                        cons(
                            (&tbytes[prev..rel_off] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
                            chunks
                        )
                    } else {
                        chunks
                    };
                    let c2 = cons(bytes_u32(rel), c1);
                    xal_patch_text_loop(tbytes, tlim, pc_base, rel_bin, al_wrap((pos + 8)), rend, base_vas, vas_bin, bias, end, c2, obj_id)
                }
            }
        }
    }
}

/// Apply sorted AArch64 relocations (CALL26/JUMP26 with veneers, ADRP+ADD ADR21, and ABS64) to a .text slice.
pub fn xal_patch_text_a64_loop(tbytes: String, tlim: i64, text_va: i64, rel_bin: String, pos: i64, rend: i64, base_vas: Vec<i64>, vas_bin: String, veneer_map: Val, thresh: i64, bias: i64, prev: i64, chunks: XalStrlist, obj_id: String) -> Vec<Val> {
    if (pos >= rend) {
        let c2 = if (prev < tlim) {
            cons((&tbytes[prev..tlim] /* approximate: byte-string sub, panics off a UTF-8 boundary */), chunks)
        } else {
            chunks
        };
        vec![bytes_concat(reverse(c2)), None]
    } else {
        let raw_off = bytes_u32_at(rel_bin, pos);
        let kind = (raw_off >> 29);
        let rel_off = al_wrap(((raw_off & 536870911) - bias));
        let end = al_wrap((rel_off + (if (kind >= 2) { 8 } else { 4 })));
        if (kind > 3) {
            vec![None, concat("Object ", obj_id, ": unknown AArch64 relocation kind")]
        } else if ((kind < 3) && (!(((raw_off & 536870911) & 3) == 0))) {
            vec![None, concat("Object ", obj_id, ": unaligned AArch64 text relocation")]
        } else if (end > tlim) {
            vec![None, concat("Object ", obj_id, ": AArch64 text relocation offset out of range")]
        } else if (rel_off < prev) {
            vec![None, concat("Object ", obj_id, ": overlapping or unsorted AArch64 text relocation")]
        } else {
            let tc = bytes_u32_at(rel_bin, al_wrap((pos + 4)));
            let tva = xal_resolve_target(tc, base_vas, vas_bin);
            if tva.is_none() {
                vec![None, concat("Object ", obj_id, ": local relocation targets unallocated section")]
            } else {
                let pc = al_wrap((text_va + rel_off));
                let c1 = if (rel_off > prev) {
                    cons(
                        (&tbytes[prev..rel_off] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
                        chunks
                    )
                } else {
                    chunks
                };
                if (kind < 2) {
                    let raw_d = al_wrap((tva - pc));
                    let use_v = xal_a64_outside_thresh(raw_d, thresh);
                    let eff_tva = if al_truthy(&(use_v)) {
                        (if al_truthy(&(veneer_map)) { veneer_map.get(tva) } else { None })
                    } else {
                        tva
                    };
                    if eff_tva.is_none() {
                        vec![None, concat("Object ", obj_id, ": missing AArch64 veneer for target")]
                    } else {
                        let delta = (if al_truthy(&(use_v)) { al_wrap((eff_tva - pc)) } else { raw_d });
                        if ((!((delta & 3) == 0)) || (delta < -134217728) || (delta > 134217724)) {
                            vec![None, concat("Object ", obj_id, ": AArch64 CALL26/JUMP26 overflow")]
                        } else {
                            let base_op = (if (kind == 0) { 2483027968 } else { 335544320 });
                            let word = (base_op | ((delta >> 2) & 67108863));
                            let c2 = cons(bytes_u32(word), c1);
                            xal_patch_text_a64_loop(tbytes, tlim, text_va, rel_bin, al_wrap((pos + 8)), rend, base_vas, vas_bin, veneer_map, thresh, bias, end, c2, obj_id)
                        }
                    }
                } else if (kind == 2) {
                    let w0 = bytes_u32_at(tbytes, rel_off);
                    let w1 = bytes_u32_at(tbytes, al_wrap((rel_off + 4)));
                    let rd = (w0 & 31);
                    if (!(((w0 & 2667577344) == 2415919104) &&
                        ((w1 & 4290772992) == 2432696320) &&
                        ((w1 & 31) == rd) &&
                        (((w1 >> 5) & 31) == rd) &&
                        (!(rd == 31)))) {
                        vec![None, concat("Object ", obj_id, ": invalid AArch64 ADR21 template or rd=31")]
                    } else {
                        let pdelta = al_wrap(((tva >> 12) - (pc >> 12)));
                        if ((pdelta < -1048576) || (pdelta > 1048575)) {
                            vec![None, concat("Object ", obj_id, ": AArch64 ADR21 overflow")]
                        } else {
                            let immlo = (pdelta & 3);
                            let immhi = ((pdelta >> 2) & 524287);
                            let adrp_w = (2415919104 | (al_wrap((immlo << 29)) | (al_wrap((immhi << 5)) | rd)));
                            let lo12 = (tva & 4095);
                            let add_w = (2432696320 | (al_wrap((lo12 << 10)) | (al_wrap((rd << 5)) | rd)));
                            let c2 = cons(concat(bytes_u32(adrp_w), bytes_u32(add_w)), c1);
                            xal_patch_text_a64_loop(tbytes, tlim, text_va, rel_bin, al_wrap((pos + 8)), rend, base_vas, vas_bin, veneer_map, thresh, bias, end, c2, obj_id)
                        }
                    }
                } else {
                    let c2 = cons(bytes_u64(tva), c1);
                    xal_patch_text_a64_loop(tbytes, tlim, text_va, rel_bin, al_wrap((pos + 8)), rend, base_vas, vas_bin, veneer_map, thresh, bias, end, c2, obj_id)
                }
            }
        }
    }
}

/// Apply sorted 64-bit absolute relocations (CDATA_REL64) to a .cdata buffer.
pub fn xal_patch_cdata_loop(cbytes: String, clen: i64, rel_bin: String, pos: i64, rlen: i64, base_vas: Vec<i64>, vas_bin: String, prev: i64, chunks: XalStrlist, obj_id: String) -> Vec<Val> {
    if (pos >= rlen) {
        let c2 = if (prev < clen) {
            cons((&cbytes[prev..clen] /* approximate: byte-string sub, panics off a UTF-8 boundary */), chunks)
        } else {
            chunks
        };
        vec![bytes_concat(reverse(c2)), None]
    } else {
        let rel_off = bytes_u32_at(rel_bin, pos);
        let tc = bytes_u32_at(rel_bin, al_wrap((pos + 4)));
        if ((rel_off < 0) || (al_wrap((rel_off + 8)) > clen)) {
            vec![None, concat("Object ", obj_id, ": CDATA_REL64 offset out of range")]
        } else if (rel_off < prev) {
            vec![None, concat("Object ", obj_id, ": overlapping or unsorted CDATA_REL64")]
        } else {
            let tva = xal_resolve_target(tc, base_vas, vas_bin);
            if tva.is_none() {
                vec![None, concat("Object ", obj_id, ": local relocation targets unallocated section")]
            } else {
                let c1 = if (rel_off > prev) {
                    cons(
                        (&cbytes[prev..rel_off] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
                        chunks
                    )
                } else {
                    chunks
                };
                let c2 = cons(bytes_u64(tva), c1);
                xal_patch_cdata_loop(cbytes, clen, rel_bin, al_wrap((pos + 8)), rlen, base_vas, vas_bin, al_wrap((rel_off + 8)), c2, obj_id)
            }
        }
    }
}

/// Patch a job's private .text slice using object-relative relocation offsets and the original section bases.
pub fn xal_patch_job_text(tb: String, tr: String, rstart: i64, rend: i64, bias: i64, bvas: Vec<i64>, vas_bin: String, a64_cfg: Val, oid: String) -> Vec<Val> {
    if (rstart == rend) {
        vec![tb, None]
    } else {
        let text_va = al_wrap((al_at(bvas, 0) + bias));
        let tlim = tb.len();
        if al_truthy(&(a64_cfg)) {
            xal_patch_text_a64_loop(tb, tlim, text_va, tr, rstart, rend, bvas, vas_bin, al_at(a64_cfg, 0), al_at(a64_cfg, 1), bias, 0, None, oid)
        } else {
            xal_patch_text_loop(tb, tlim, al_wrap((text_va + 4)), tr, rstart, rend, bvas, vas_bin, bias, 0, None, oid)
        }
    }
}

/// Patch job vec (11 slots):
/// kind=0 (whole obj): #(0 idx tb tr cb cr bvas vbin oid work-size a64-cfg)
/// kind=1 (text slice): #(1 key tb tr (vec text-bias r0 r1) nil bvas vbin oid work-size a64-cfg)
/// kind=2 (cdata only): #(2 key nil nil cb cr bvas vbin oid work-size a64-cfg)
/// Execute one relocation-patching job (whole object, split .text slice, or .cdata-only) inside a temporary arena.
pub fn xal_exec_patch_job(job: Vec<Val>) -> Vec<Val> {
    {
        // with-arena
        let kind = al_at(job, 0);
        let key = al_at(job, 1);
        let bvas = al_at(job, 6);
        let vas_bin = al_at(job, 7);
        let _vas_check = (if ((vas_bin.len() & 7) == 0) { None } else { panic!("{}", "Truncated u64 table") });
        let oid = al_at(job, 8);
        let a64_cfg = al_vec_get_or(job, 10, None);
        if (kind == 0) {
            let tb = al_at(job, 2);
            let tr = al_at(job, 3);
            let cb = al_at(job, 4);
            let cr = al_at(job, 5);
            let pt_res = xal_patch_job_text(tb, tr, 0, tr.len(), 0, bvas, vas_bin, a64_cfg, oid);
            if al_truthy(&(al_at(pt_res, 1))) {
                vec![sym("err"), key, al_at(pt_res, 1)]
            } else {
                let pc_res = if (cr.len() == 0) {
                    vec![cb, None]
                } else {
                    xal_patch_cdata_loop(cb, cb.len(), cr, 0, cr.len(), bvas, vas_bin, 0, None, oid)
                };
                if al_truthy(&(al_at(pc_res, 1))) {
                    vec![sym("err"), key, al_at(pc_res, 1)]
                } else {
                    vec![sym("ok"), key, cons(al_at(pt_res, 0), al_at(pc_res, 0))]
                }
            }
        } else if (kind == 1) {
            let tb = al_at(job, 2);
            let tr = al_at(job, 3);
            let rng = al_at(job, 4);
            let pt_res = xal_patch_job_text(tb, tr, al_at(rng, 1), al_at(rng, 2), al_at(rng, 0), bvas, vas_bin, a64_cfg, oid);
            if al_truthy(&(al_at(pt_res, 1))) {
                vec![sym("err"), key, al_at(pt_res, 1)]
            } else {
                vec![sym("ok"), key, al_at(pt_res, 0)]
            }
        } else {
            let cb = al_at(job, 4);
            let cr = al_at(job, 5);
            let pc_res = xal_patch_cdata_loop(cb, cb.len(), cr, 0, cr.len(), bvas, vas_bin, 0, None, oid);
            if al_truthy(&(al_at(pc_res, 1))) {
                vec![sym("err"), key, al_at(pc_res, 1)]
            } else {
                vec![sym("ok"), key, al_at(pc_res, 0)]
            }
        }
    }
}

/// Actor worker loop receiving relocation patch jobs and returning tagged patched byte chunks until nil shutdown.
// !caps: !actors
pub fn xal_patch_worker_loop(parent: Pid) -> Val {
    let cont = {
        let __xar_msg = recv(); // recv-match
        match __xar_msg {
            None => {
                None
            }
            job => {
                send(parent, cons(self_(), xal_exec_patch_job(job)));
                true
            }
        }
    };
    if al_truthy(&(cont)) {
        xal_patch_worker_loop(parent)
    } else {
        None
    }
}

/// Coordinator loop collecting parallel relocation patch results and draining workers cleanly on completion or error.
// !caps: !actors
pub fn xal_patch_pool_loop(rem_jobs: XalVeclist, pending: i64, pmap: HashMap<i64, Val>, first_err: Val) -> Val {
    if (pending <= 0) {
        (pmap, first_err)
    } else {
        let wrap = recv();
        let wpid = head(wrap);
        let res = tail(wrap);
        let tag = al_at(res, 0);
        let key = al_at(res, 1);
        let npmap = (if al_eq(tag, sym("ok")) { map_put(pmap, key, al_at(res, 2)) } else { pmap });
        let nerr = (if (al_eq(tag, sym("err")) && first_err.is_none()) { al_at(res, 2) } else { first_err });
        if (rem_jobs.is_none() || al_truthy(&(nerr))) {
            send(wpid, None);
            xal_patch_pool_loop(rem_jobs, al_wrap((pending - 1)), npmap, nerr)
        } else {
            send(wpid, head(rem_jobs));
            xal_patch_pool_loop(tail(rem_jobs), pending, npmap, nerr)
        }
    }
}

/// Run relocation patch jobs sequentially when workers <= 1 or only one job exists.
pub fn xal_patch_seq_loop(jobs: XalVeclist, pmap: HashMap<i64, Val>) -> Val {
    if jobs.is_none() {
        (pmap, None)
    } else {
        let res = xal_exec_patch_job(head(jobs));
        if al_eq(al_at(res, 0), sym("err")) {
            (None, al_at(res, 2))
        } else {
            xal_patch_seq_loop(tail(jobs), map_put(pmap, al_at(res, 1), al_at(res, 2)))
        }
    }
}

/// Spawn n actor workers for parallel relocation patching.
// !caps: !actors
pub fn xal_spawn_patch_workers(parent: Pid, n: i64, acc: Vec<Pid>) -> Vec<Pid> {
    if (n <= 0) {
        acc
    } else {
        xal_spawn_patch_workers(parent, al_wrap((n - 1)), cons(spawn(xal_patch_worker_loop, vec![parent]), acc))
    }
}

/// Sum relocation work bytes across patch jobs to avoid actor-spawn overhead on small links.
pub fn xal_sum_patch_work(jobs: XalVeclist, acc: i64) -> i64 {
    if jobs.is_none() {
        acc
    } else {
        xal_sum_patch_work(tail(jobs), al_wrap((acc + al_at(head(jobs), 9))))
    }
}

/// Execute relocation patch jobs sequentially for small links (<256 KiB reloc work) or across a work-stealing LPT actor pool.
// !caps: !actors
pub fn xal_run_patch_jobs(jobs: XalVeclist, workers: i64) -> Val {
    if jobs.is_none() {
        (HashMap::new(), None)
    } else if ((workers <= 1) || tail(jobs).is_none() || (xal_sum_patch_work(jobs, 0) < 262144)) {
        xal_patch_seq_loop(jobs, HashMap::new())
    } else {
        let sorted = xal_sort_vdesc(jobs, 9);
        let nw = xal_min2(workers, xal_list_len(sorted));
        let pids = xal_spawn_patch_workers(self_(), nw, None);
        let (rem, pend) = xal_dispatch_init(pids, sorted, 0);
        xal_patch_pool_loop(rem, pend, HashMap::new(), None)
    }
}

/// Split huge .text (>= 32KB rel32 = 4096 relocs) into 4 parallel slices across workers!
pub fn xal_build_patch_jobs(iobjs: Vec<XalIdxobjpair>, toffs_map: XalIdxintmap, gva_map: XalIdxintmap, mva_map: XalIdxintmap, cva_map: XalIdxintmap, vas_map: XalIdxstrmap, workers: i64, a64_cfg: Val, acc: XalVeclist) -> XalVeclist {
    if iobjs.is_none() {
        reverse(acc)
    } else {
        let pair = head(iobjs);
        let idx = head(pair);
        let obj = tail(pair);
        let tr = al_at(obj, 11);
        let cr = al_at(obj, 12);
        let trlen = tr.len();
        let crlen = cr.len();
        let work = al_wrap((trlen + crlen));
        if (work == 0) {
            xal_build_patch_jobs(tail(iobjs), toffs_map, gva_map, mva_map, cva_map, vas_map, workers, a64_cfg, acc)
        } else {
            let bvas = vec![al_wrap((4194304 + toffs_map.get(idx))), gva_map.get(idx), mva_map.get(idx), cva_map.get(idx)];
            let tb = al_at(obj, 3);
            let cb = al_at(obj, 6);
            let vbin = vas_map.get(idx);
            let oid = al_at(obj, 0);
            let basek = al_wrap((idx << 3));
            let job_a64 = if al_truthy(&(a64_cfg)) {
                vec![(al_at(a64_cfg, 0)).get(idx), al_at(a64_cfg, 1)]
            } else {
                None
            };
            if ((workers > 1) && (trlen >= 32768)) {
                let tlen = tb.len();
                let q1 = ((trlen >> 2) & -8);
                let q2 = ((trlen >> 1) & -8);
                let q3 = (al_wrap((q2 + q1)) & -8);
                let r1 = xal_read_u32_at(tr, q1);
                let r2 = xal_read_u32_at(tr, q2);
                let r3 = xal_read_u32_at(tr, q3);
                let o1 = (if al_truthy(&(a64_cfg)) { (r1 & 536870911) } else { r1 });
                let o2 = (if al_truthy(&(a64_cfg)) { (r2 & 536870911) } else { r2 });
                let o3 = (if al_truthy(&(a64_cfg)) { (r3 & 536870911) } else { r3 });
                if ((o1 <= o2) && (o2 <= o3) && (o3 <= tlen)) {
                    let j0 = vec![
                        1,
                        al_wrap((basek + 1)),
                        (&tb[0..o1] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
                        (&tr[0..q1] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
                        vec![0, 0, q1],
                        None,
                        bvas,
                        vbin,
                        oid,
                        q1,
                        job_a64
                    ];
                    let j1 = vec![
                        1,
                        al_wrap((basek + 2)),
                        (&tb[o1..o2] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
                        (&tr[q1..q2] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
                        vec![o1, 0, al_wrap((q2 - q1))],
                        None,
                        bvas,
                        vbin,
                        oid,
                        al_wrap((q2 - q1)),
                        job_a64
                    ];
                    let j2 = vec![
                        1,
                        al_wrap((basek + 3)),
                        (&tb[o2..o3] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
                        (&tr[q2..q3] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
                        vec![o2, 0, al_wrap((q3 - q2))],
                        None,
                        bvas,
                        vbin,
                        oid,
                        al_wrap((q3 - q2)),
                        job_a64
                    ];
                    let j3 = vec![
                        1,
                        al_wrap((basek + 4)),
                        (&tb[o3..tlen] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
                        (&tr[q3..trlen] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
                        vec![o3, 0, al_wrap((trlen - q3))],
                        None,
                        bvas,
                        vbin,
                        oid,
                        al_wrap((trlen - q3)),
                        job_a64
                    ];
                    let a1 = cons(j3, cons(j2, cons(j1, cons(j0, acc))));
                    let a2 = if (crlen > 0) {
                        cons(vec![2, al_wrap((basek + 5)), None, None, cb, cr, bvas, vbin, oid, crlen, job_a64], a1)
                    } else {
                        a1
                    };
                    xal_build_patch_jobs(tail(iobjs), toffs_map, gva_map, mva_map, cva_map, vas_map, workers, a64_cfg, a2)
                } else {
                    let job = vec![0, basek, tb, tr, cb, cr, bvas, vbin, oid, work, job_a64];
                    xal_build_patch_jobs(tail(iobjs), toffs_map, gva_map, mva_map, cva_map, vas_map, workers, a64_cfg, cons(job, acc))
                }
            } else {
                let job = vec![0, basek, tb, tr, cb, cr, bvas, vbin, oid, work, job_a64];
                xal_build_patch_jobs(tail(iobjs), toffs_map, gva_map, mva_map, cva_map, vas_map, workers, a64_cfg, cons(job, acc))
            }
        }
    }
}

/// Final chunk assembly helpers (only ~250 whole-section chunks!)
/// Assemble aligned patched .text buffers (reassembling 4-way split slices) and AArch64 veneer islands in order.
pub fn xal_emit_texts_patched(iobjs: Vec<XalIdxobjpair>, toffs_map: XalIdxintmap, cur_off: i64, pmap: HashMap<i64, Val>, is_a64: bool, obj_vlists: Val, chunks: XalStrlist) -> Val {
    if iobjs.is_none() {
        (cur_off, chunks)
    } else {
        let pair = head(iobjs);
        let idx = head(pair);
        let obj = tail(pair);
        let obj_off = toffs_map.get(idx);
        let pad = al_wrap((obj_off - cur_off));
        let c0 = if (pad > 0) {
            cons((if al_truthy(&(is_a64)) { xal_a64_nops(pad) } else { xal_nops(pad) }), chunks)
        } else {
            chunks
        };
        let basek = al_wrap((idx << 3));
        let s0 = pmap.get(al_wrap((basek + 1)));
        let tlen = (al_at(obj, 3)).len();
        let c1 = if al_truthy(&(s0)) {
            {
                let s1 = pmap.get(al_wrap((basek + 2)));
                let s2 = pmap.get(al_wrap((basek + 3)));
                let s3 = pmap.get(al_wrap((basek + 4)));
                cons(s3, cons(s2, cons(s1, cons(s0, c0))))
            }
        } else {
            {
                let pr = pmap.get(basek);
                let tb = (if al_truthy(&(pr)) { head(pr) } else { al_at(obj, 3) });
                if (tlen > 0) {
                    cons(tb, c0)
                } else {
                    c0
                }
            }
        };
        let end_off = al_wrap((obj_off + tlen));
        let vlist = if al_truthy(&(is_a64)) {
            (if al_truthy(&(obj_vlists)) { obj_vlists.get(idx) } else { None })
        } else {
            None
        };
        if al_truthy(&(vlist)) {
            let (toff_v, c2) = xal_emit_a64_veneers(vlist, end_off, c1);
            xal_emit_texts_patched(tail(iobjs), toffs_map, toff_v, pmap, is_a64, obj_vlists, c2)
        } else {
            xal_emit_texts_patched(tail(iobjs), toffs_map, end_off, pmap, is_a64, obj_vlists, c1)
        }
    }
}

/// Emit x86-64 relative CALL instructions for each unit init routine followed by leave/ret in xa_init_program.
pub fn xal_emit_init_calls(init_syms: XalStrlist, cur_off: i64, sym_va: XalIntmap, chunks: XalStrlist) -> Val {
    if init_syms.is_none() {
        (al_wrap((cur_off + 2)), cons(xal_bytes_of(vec![201, 195]), chunks), None)
    } else {
        let isym = head(init_syms);
        let tva = sym_va.get(isym);
        let rel = al_wrap((tva - al_wrap((4194304 + al_wrap((cur_off + 5))))));
        if ((rel < -2147483648) || (rel > 2147483647)) {
            (0, None, concat("xa_init_program TEXT_REL32 overflow for ", isym))
        } else {
            xal_emit_init_calls(tail(init_syms), al_wrap((cur_off + 5)), sym_va, cons(bytes_u32(rel), cons(bytes_byte(232), chunks)))
        }
    }
}

/// Emit AArch64 BL calls (via veneers when out of range) for each unit init routine plus epilogue in xa_init_program.
pub fn xal_emit_init_calls_a64(init_syms: XalStrlist, cur_off: i64, sym_va: XalIntmap, veneer_map: Val, veneer_thresh: i64, chunks: XalStrlist) -> Val {
    if init_syms.is_none() {
        let c1 = cons(bytes_u32(3596551104), cons(bytes_u32(2831252477), cons(bytes_u32(2432697279), chunks)));
        (al_wrap((cur_off + 12)), c1, None)
    } else {
        let isym = head(init_syms);
        let tva = sym_va.get(isym);
        let pc = al_wrap((4194304 + cur_off));
        let raw_d = al_wrap((tva - pc));
        let abs_d = (if (raw_d < 0) { al_wrap((0 - raw_d)) } else { raw_d });
        let use_v = (abs_d >= veneer_thresh);
        let eff_tva = if al_truthy(&(use_v)) {
            (if al_truthy(&(veneer_map)) { veneer_map.get(tva) } else { None })
        } else {
            tva
        };
        if eff_tva.is_none() {
            (0, None, concat("xa_init_program AArch64 veneer missing for ", isym))
        } else {
            let delta = al_wrap((eff_tva - pc));
            if ((!((delta & 3) == 0)) || (delta < -134217728) || (delta > 134217724)) {
                (0, None, concat("xa_init_program AArch64 CALL26 overflow for ", isym))
            } else {
                let word = (2483027968 | ((delta >> 2) & 67108863));
                xal_emit_init_calls_a64(tail(init_syms), al_wrap((cur_off + 4)), sym_va, veneer_map, veneer_thresh, cons(bytes_u32(word), chunks))
            }
        }
    }
}

/// Emit 16-byte AArch64 x16 absolute-branch veneer trampolines (movz/movk/movk/br x16) for each target VA.
pub fn xal_emit_a64_veneers(tvas: XalIntlist, cur_off: i64, chunks: XalStrlist) -> Val {
    if tvas.is_none() {
        (cur_off, chunks)
    } else {
        let tva = head(tvas);
        let w0 = (3531603984 | al_wrap(((tva & 65535) << 5)));
        let w1 = (4070572048 | al_wrap((((tva >> 16) & 65535) << 5)));
        let w2 = (4072669200 | al_wrap((((tva >> 32) & 65535) << 5)));
        let w3 = 3592356352;
        let c1 = cons(bytes_u32(w3), cons(bytes_u32(w2), cons(bytes_u32(w1), cons(bytes_u32(w0), chunks))));
        xal_emit_a64_veneers(tail(tvas), al_wrap((cur_off + 16)), c1)
    }
}

/// Assemble 8-byte-aligned patched .cdata sections into the ELF data segment chunk list.
pub fn xal_emit_cdatas_patched(iobjs: Vec<XalIdxobjpair>, cur_dlen: i64, pmap: HashMap<i64, Val>, chunks: XalStrlist) -> Val {
    if iobjs.is_none() {
        (cur_dlen, chunks)
    } else {
        let pair = head(iobjs);
        let idx = head(pair);
        let obj = tail(pair);
        let basek = al_wrap((idx << 3));
        let c_only = pmap.get(al_wrap((basek + 5)));
        let pr = (if al_truthy(&(c_only)) { None } else { pmap.get(basek) });
        let cb = (if al_truthy(&(c_only)) { c_only } else { (if al_truthy(&(pr)) { tail(pr) } else { al_at(obj, 6) }) });
        let clen = cb.len();
        let cdefs = al_at(obj, 10);
        let crels = al_at(obj, 12);
        let xdefs = al_at(obj, 15);
        if ((clen == 0) && (cdefs.len() == 0) && (xdefs.len() == 0) && (crels.len() == 0)) {
            xal_emit_cdatas_patched(tail(iobjs), cur_dlen, pmap, chunks)
        } else {
            let pad = xal_align_pad(cur_dlen, 8);
            let c0 = (if (pad > 0) { cons(xal_zeros(pad), chunks) } else { chunks });
            let c1 = (if (clen > 0) { cons(cb, c0) } else { c0 });
            xal_emit_cdatas_patched(tail(iobjs), al_wrap((cur_dlen + al_wrap((pad + clen)))), pmap, c1)
        }
    }
}

/// Assemble 8-byte-aligned .gdata or .mdata sections into the ELF data segment chunk list.
pub fn xal_emit_gmdatas(iobjs: Vec<XalIdxobjpair>, byte_slot: i64, def_slot: i64, cur_dlen: i64, chunks: XalStrlist) -> Val {
    if iobjs.is_none() {
        (cur_dlen, chunks)
    } else {
        let obj = tail(head(iobjs));
        let b = al_at(obj, byte_slot);
        let blen = b.len();
        let defs = al_at(obj, def_slot);
        if ((blen == 0) && (defs.len() == 0)) {
            xal_emit_gmdatas(tail(iobjs), byte_slot, def_slot, cur_dlen, chunks)
        } else {
            let pad = xal_align_pad(cur_dlen, 8);
            let c0 = (if (pad > 0) { cons(xal_zeros(pad), chunks) } else { chunks });
            let c1 = (if (blen > 0) { cons(b, c0) } else { c0 });
            xal_emit_gmdatas(tail(iobjs), byte_slot, def_slot, al_wrap((cur_dlen + al_wrap((pad + blen)))), c1)
        }
    }
}

/// Sum total packed 8-byte relocation entries across all objects for link statistics.
pub fn xal_count_rels_loop(objs: XalVeclist, slot: i64, acc: i64) -> i64 {
    if objs.is_none() {
        acc
    } else {
        xal_count_rels_loop(tail(objs), slot, al_wrap((acc + ((al_at(head(objs), slot)).len() >> 3))))
    }
}

/// Unpack one object's UNIQ_EXPORT or CAP_EXPORT binary table into a global fn -> (owner-idx . mask) map.
pub fn xal_collect_all_uexp_bin(bin: String, pos: i64, n: i64, oi: i64, mp: XalUniqownermaskmap) -> XalUniqownermaskmap {
    if (pos >= n) {
        mp
    } else {
        let (nm, p1) = xal_read_str_at(bin, pos);
        let um = xal_read_u64_at(bin, p1);
        xal_collect_all_uexp_bin(bin, al_wrap((p1 + 8)), n, oi, map_put(mp, nm, cons(oi, um)))
    }
}

/// Collect all exported !unique parameter bitmasks across all linked objects.
pub fn xal_collect_all_uexp(iobjs: Vec<XalIdxobjpair>, mp: XalUniqownermaskmap) -> XalUniqownermaskmap {
    if iobjs.is_none() {
        mp
    } else {
        let pair = head(iobjs);
        let oi = head(pair);
        let ue = al_at(tail(pair), 16);
        let ulen = ue.len();
        xal_collect_all_uexp(tail(iobjs), (if (ulen == 0) { mp } else { xal_collect_all_uexp_bin(ue, 0, ulen, oi, mp) }))
    }
}

/// Return the base name without a trailing '$u' unchecked-entry suffix, or nil if absent.
pub fn xal_opt_strip_u(s: String) -> Val {
    let n = s.len();
    if ((n >= 3) && al_truthy(&(string_eq_at(s, al_wrap((n - 2)), "$u")))) {
        (&s[0..al_wrap((n - 2))] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    } else {
        None
    }
}

/// Classify a relocation symbol as #(kind raw stripped-or-nil); closures never strip '$u' so '*$u' names cannot evade checks.
pub fn xal_parse_rel_sym(sym_2: String) -> Val {
    let n = sym_2.len();
    if ((n >= 5) && al_truthy(&(string_eq_at(sym_2, 0, "xfn:")))) {
        let raw = string_downcase((&sym_2[4..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
        vec![sym("fn"), raw, xal_opt_strip_u(raw)]
    } else if ((n >= 7) && al_truthy(&(string_eq_at(sym_2, 0, "xa_fn_")))) {
        let raw = string_downcase((&sym_2[6..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
        vec![sym("fn"), raw, xal_opt_strip_u(raw)]
    } else if ((n >= 6) && al_truthy(&(string_eq_at(sym_2, 0, "xclo:")))) {
        vec![
            sym("clo"),
            string_downcase((&sym_2[5..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */)),
            None
        ]
    } else if ((n >= 8) && al_truthy(&(string_eq_at(sym_2, 0, "xa_clo_")))) {
        vec![
            sym("clo"),
            string_downcase((&sym_2[7..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */)),
            None
        ]
    } else {
        None
    }
}

/// Verify one candidate function name against global UNIQ_EXPORT masks and the caller's UNIQ_CHECKED set.
pub fn xal_check_one_uniq(kind: Symbol, fn_: String, oi: i64, obj_uchk: XalIntmap, all_uexp: XalOwnermaskmap, own_uexp: XalIntmap) -> Val {
    let exp = all_uexp.get(fn_);
    if exp.is_none() {
        None
    } else if ((string_find(fn_, "__xat_", 0) >= 0) &&
        own_uexp.contains_key(fn_) &&
        (!(al_eq(kind, sym("clo"))))) {
        None
    } else if al_eq(kind, sym("clo")) {
        concat("Link error: !unique function ", fn_, " cannot escape as closure across .xao2")
    } else if (!(head(exp) == oi)) {
        let want = tail(exp);
        let got = obj_uchk.get(fn_);
        if (al_truthy(&(got)) && (got == want)) {
            None
        } else {
            concat("Link error: cross-unit !unique contract mismatch for ", fn_)
        }
    } else {
        None
    }
}

/// Enforce that no !unique function escapes as a cross-unit closure and that every cross-unit caller matches UNIQ_EXPORT.
pub fn xal_check_obj_uniq_rels(rbin: String, pos: i64, n: i64, oi: i64, obj_uchk: XalIntmap, all_uexp: XalOwnermaskmap, own_uexp: XalIntmap) -> Val {
    if (pos >= n) {
        None
    } else {
        let (sym_2, npos) = xal_read_str_at(rbin, pos);
        let parsed = xal_parse_rel_sym(sym_2);
        if parsed.is_none() {
            xal_check_obj_uniq_rels(rbin, npos, n, oi, obj_uchk, all_uexp, own_uexp)
        } else {
            let kind = al_at(parsed, 0);
            let raw = al_at(parsed, 1);
            let alt = al_at(parsed, 2);
            let e1 = xal_check_one_uniq(kind, raw, oi, obj_uchk, all_uexp, own_uexp);
            if al_truthy(&(e1)) {
                e1
            } else {
                let e2 = if al_truthy(&(alt)) {
                    xal_check_one_uniq(kind, alt, oi, obj_uchk, all_uexp, own_uexp)
                } else {
                    None
                };
                if al_truthy(&(e2)) {
                    e2
                } else {
                    xal_check_obj_uniq_rels(rbin, npos, n, oi, obj_uchk, all_uexp, own_uexp)
                }
            }
        }
    }
}

/// Full XIF1 `abi-entry` link check (worker alias owners and the shape of every relocation against one), owned by the
/// W13-C shard xa-xao-abi-entry-verify-links; returns the first diagnostic or nil.
pub fn xal_verify_abi_rels(iobjs: Vec<XalIdxobjpair>, is_a64: bool) -> Val {
    xa_xao_abi_entry_verify_links(iobjs, is_a64)
}

/// Verify !unique contract consistency for every object's external relocations.
pub fn xal_verify_uniq_links_loop(iobjs: Vec<XalIdxobjpair>, all_uexp: XalOwnermaskmap) -> Val {
    if iobjs.is_none() {
        None
    } else {
        let pair = head(iobjs);
        let oi = head(pair);
        let obj = tail(pair);
        let rbin = al_at(obj, 13);
        let rlen = rbin.len();
        if (rlen == 0) {
            xal_verify_uniq_links_loop(tail(iobjs), all_uexp)
        } else {
            let obj_uchk = xal_unpack_u64_map(al_at(obj, 17));
            let err = xal_check_obj_uniq_rels(rbin, 0, rlen, oi, obj_uchk, all_uexp, xal_unpack_u64_map(al_at(obj, 16)));
            if al_truthy(&(err)) {
                err
            } else {
                xal_verify_uniq_links_loop(tail(iobjs), all_uexp)
            }
        }
    }
}

/// Run cross-unit !unique contract and non-escaping closure verification across all linked XaoObjects.
pub fn xal_verify_uniq_links(iobjs: Vec<XalIdxobjpair>) -> Val {
    {
        // with-arena
        let all_uexp = xal_collect_all_uexp(iobjs, HashMap::new());
        if (all_uexp.len() == 0) {
            None
        } else {
            xal_verify_uniq_links_loop(iobjs, all_uexp)
        }
    }
}

/// Aggregate all CAP_EXPORT masks plus global EFF_ESCAPE and PURE_IND_CALL flags across all linked objects.
pub fn xal_collect_cap_info(iobjs: Vec<XalIdxobjpair>, all_cexp: XalUniqownermaskmap, any_ee: bool, any_pic: bool) -> Vec<Val> {
    if iobjs.is_none() {
        vec![all_cexp, any_ee, any_pic]
    } else {
        let pair = head(iobjs);
        let oi = head(pair);
        let obj = tail(pair);
        let ce = al_at(obj, 18);
        let clen = ce.len();
        let nce: XalUniqownermaskmap = (if (clen == 0) { all_cexp } else { xal_collect_all_uexp_bin(ce, 0, clen, oi, all_cexp) });
        let nee = (if al_truthy(&(any_ee)) { any_ee } else { al_at(obj, 20) });
        let npic = (if al_truthy(&(any_pic)) { any_pic } else { al_at(obj, 21) });
        xal_collect_cap_info(tail(iobjs), nce, nee, npic)
    }
}

/// Verify one external call or closure reference against the global CAP_EXPORT masks. A cross-unit reference must
/// carry the target's exact mask in CAP_CHECKED (the unit was compiled against it, so the effect was charged), and a
/// CAP_CHECKED word built from undefined bits fails closed before any ownership test. Whether a closure escapes is
/// the compiler's per-unit decision, exported as EFF_ESCAPE for the global EFF_ESCAPE/PURE_IND_CALL rule: a closure
/// passed to a typed-effect `(fn ... eff)` parameter or used as a `spawn` target is charged to its caller like a
/// direct call (the callee flags any escape of it), so it needs neither EFF_ESCAPE nor !dyn, exactly as in a
/// whole-program build. An effectful closure taken without a CAP_CHECKED entry or EFF_ESCAPE flag is an unaccounted
/// escape and fails closed.
pub fn xal_check_one_cap(kind: Symbol, fn_: String, oi: i64, obj_ee: bool, obj_cchk: XalIntmap, all_cexp: XalOwnermaskmap, own_cexp: XalIntmap) -> Val {
    let exp = all_cexp.get(fn_);
    let raw = obj_cchk.get(fn_);
    if ((!raw.is_none()) && (!al_truthy(&(xal_cchk_mask_valid_p(raw))))) {
        concat("Link error: invalid CAP_CHECKED mask for ", fn_)
    } else if (exp.is_none() || (head(exp) == oi)) {
        None
    } else if ((string_find(fn_, "__xat_", 0) >= 0) && own_cexp.contains_key(fn_)) {
        None
    } else {
        let cmask = tail(exp);
        let got = (if raw.is_none() { None } else { (raw & 65535) });
        if (got == cmask) {
            None
        } else if (al_eq(kind, sym("clo")) && got.is_none() && (!al_truthy(&(obj_ee))) && (cmask > 0)) {
            concat("Link error: effectful function ", fn_, " cannot escape as closure across .xao2 without !dyn")
        } else {
            concat("Link error: cross-unit capability mismatch for ", fn_)
        }
    }
}

/// Verify cross-unit capability masks and reject effectful closure escapes without !dyn.
pub fn xal_check_obj_cap_rels(rbin: String, pos: i64, n: i64, oi: i64, obj_ee: bool, obj_cchk: XalIntmap, all_cexp: XalOwnermaskmap, own_cexp: XalIntmap) -> Val {
    if (pos >= n) {
        None
    } else {
        let (sym_2, npos) = xal_read_str_at(rbin, pos);
        let parsed = xal_parse_rel_sym(sym_2);
        if parsed.is_none() {
            xal_check_obj_cap_rels(rbin, npos, n, oi, obj_ee, obj_cchk, all_cexp, own_cexp)
        } else {
            let kind = al_at(parsed, 0);
            let raw = al_at(parsed, 1);
            let alt = al_at(parsed, 2);
            let e1 = xal_check_one_cap(kind, raw, oi, obj_ee, obj_cchk, all_cexp, own_cexp);
            if al_truthy(&(e1)) {
                e1
            } else {
                let e2 = if al_truthy(&(alt)) {
                    xal_check_one_cap(kind, alt, oi, obj_ee, obj_cchk, all_cexp, own_cexp)
                } else {
                    None
                };
                if al_truthy(&(e2)) {
                    e2
                } else {
                    xal_check_obj_cap_rels(rbin, npos, n, oi, obj_ee, obj_cchk, all_cexp, own_cexp)
                }
            }
        }
    }
}

/// Verify capability contract consistency for every object's external relocations.
pub fn xal_verify_cap_links_loop(iobjs: Vec<XalIdxobjpair>, all_cexp: XalOwnermaskmap) -> Val {
    if iobjs.is_none() {
        None
    } else {
        let pair = head(iobjs);
        let oi = head(pair);
        let obj = tail(pair);
        let rbin = al_at(obj, 13);
        let rlen = rbin.len();
        if (rlen == 0) {
            xal_verify_cap_links_loop(tail(iobjs), all_cexp)
        } else {
            let obj_ee = al_at(obj, 20);
            let obj_cchk = xal_unpack_u64_map(al_at(obj, 19));
            let err = xal_check_obj_cap_rels(rbin, 0, rlen, oi, obj_ee, obj_cchk, all_cexp, xal_unpack_u64_map(al_at(obj, 18)));
            if al_truthy(&(err)) {
                err
            } else {
                xal_verify_cap_links_loop(tail(iobjs), all_cexp)
            }
        }
    }
}

/// Enforce cross-unit static capability safety, rejecting pure dynamic closure calls combined with escaping effectful closures.
pub fn xal_verify_cap_links(iobjs: Vec<XalIdxobjpair>) -> Val {
    {
        // with-arena
        let info = xal_collect_cap_info(iobjs, HashMap::new(), None, None);
        let all_cexp = al_at(info, 0);
        let any_ee = al_at(info, 1);
        let any_pic = al_at(info, 2);
        if (al_truthy(&(any_ee)) && al_truthy(&(any_pic))) {
            "Link error: cannot link pure dynamic closure call with escaping effectful closure"
        } else if (all_cexp.len() == 0) {
            None
        } else {
            xal_verify_cap_links_loop(iobjs, all_cexp)
        }
    }
}

/// Main Linker Entry: returns (values stats-vec err-or-nil)
/// stats-vec: #(out-elf elf-bytes code-bytes data-bytes bss-bytes symbols exports rel32 rel64)
/// Link XaoObjects into an ELF64 executable using explicit veneer threshold and optional preflight output staging info.
// !caps: (!fs !exec !actors !try)
pub fn xal_link_xao_objects_with_thresh_staged(objs: XalVeclist, out_elf: String, bss_size: i64, workers: i64, veneer_thresh: i64, stage_info: Val) -> Val {
    if objs.is_none() {
        (None, "Cannot link empty object list")
    } else if ((bss_size < 0) || (bss_size > 268435456)) {
        (None, "Invalid bss-size (must be 0..268435456)")
    } else if ((workers < 0) || (workers > 64)) {
        (None, "Invalid workers (must be 0..64)")
    } else {
        xal_let_chain(
            None,
            (bind_ok(is_a64(arch_err), xal_detect_arch(objs)))(
                iobjs(xal_idx_list(objs, 0, None)),
                fail_if(
                    al_or(
                        xal_check_dup_syms(iobjs),
                        || al_or(
                            xal_verify_uniq_links(iobjs),
                            || al_or(
                                xal_verify_abi_rels(iobjs, is_a64),
                                || al_or(xal_verify_borrow_links(iobjs), || xal_verify_cap_links(iobjs))
                            )
                        )
                    )
                ),
                tlay(xal_p1_layout_text(iobjs, is_a64, veneer_thresh)),
                fail_if(al_at(tlay, 12)),
                toffs_map(al_at(tlay, 0)),
                init_syms(al_at(tlay, 1)),
                init_off(al_at(tlay, 2)),
                sym_va1(al_at(tlay, 4)),
                rt_iobjs(al_at(tlay, 5)),
                nonrt_iobjs(al_at(tlay, 6)),
                obj_vmaps(al_at(tlay, 7)),
                obj_vlists(al_at(tlay, 8)),
                init_vmap(al_at(tlay, 9)),
                init_vlist(al_at(tlay, 10)),
                codeend(al_at(tlay, 11)),
                dataoff(
                    if al_truthy(&(is_a64)) {
                        (al_wrap((codeend + 65535)) & -65536)
                    } else {
                        xal_page_align_4096(codeend)
                    }
                ),
                datavaddr(al_wrap((4194304 + dataoff))),
                a64_cfg((if al_truthy(&(is_a64)) { vec![obj_vmaps, veneer_thresh] } else { None })),
                bind_ok(d1(sym_va2, cva_map1, err2), xal_p1_cdata(rt_iobjs, 0, datavaddr, sym_va1, HashMap::new())),
                d1a(al_wrap((d1 + xal_align_pad(d1, 8)))),
                const_start_va(al_wrap((datavaddr + d1a))),
                sv2b(map_put(map_put(sym_va2, "xa_user_globals_start", const_start_va), "xa_const_globals_start", const_start_va)),
                bind_ok(
                    d2(sym_va3, gva_map, err3),
                    xal_p1_gmdata_start(iobjs, vec![4, 8, "GDATA_DEF"], d1a, datavaddr, sv2b)
                ),
                d2a(al_wrap((d2 + xal_align_pad(d2, 8)))),
                const_end_va(al_wrap((datavaddr + d2a))),
                sv3b(map_put(map_put(sym_va3, "xa_const_globals_end", const_end_va), "xa_mut_globals_start", const_end_va)),
                bind_ok(
                    d3(sym_va4, mva_map, err4),
                    xal_p1_gmdata_start(iobjs, vec![5, 9, "MDATA_DEF"], d2a, datavaddr, sv3b)
                ),
                d3a(al_wrap((d3 + xal_align_pad(d3, 8)))),
                mut_end_va(al_wrap((datavaddr + d3a))),
                sv4b(map_put(map_put(sym_va4, "xa_mut_globals_end", mut_end_va), "xa_user_globals_end", mut_end_va)),
                bind_ok(d4(sym_va5, cva_map, err5), xal_p1_cdata(nonrt_iobjs, d3a, datavaddr, sv4b, cva_map1)),
                {
                    let (n_btbl, has_bt_ext, fast_bt_bytes) = xal_collect_btbl_fast(iobjs, cva_map, toffs_map, is_a64, obj_vlists);
                    None
                },
                has_btbl((n_btbl > 0)),
                {
                    let (n_exps, dups, has_ext, fast_exp_bytes) = xal_collect_exps_fast(iobjs, cva_map, has_btbl);
                    None
                },
                d4a(al_wrap((d4 + xal_align_pad(d4, 8)))),
                sv5b(map_put(sym_va5, "xa_exports_table", al_wrap((datavaddr + d4a)))),
                exp_tbl_bytes(al_wrap((al_wrap((al_wrap((n_exps + 1)) * 24)) + (if al_truthy(&(has_btbl)) { al_wrap((al_wrap((n_btbl + 1)) * 24)) } else { 0 })))),
                d5(al_wrap((d4a + exp_tbl_bytes))),
                d5a(al_wrap((d5 + xal_align_pad(d5, 8)))),
                need_prof((!al_truthy(&(sv5b.get("xa_prof_table"))))),
                sv5c(
                    if al_truthy(&(need_prof)) {
                        map_put(sv5b, "xa_prof_table", al_wrap((datavaddr + d5a)))
                    } else {
                        sv5b
                    }
                ),
                datasz((if al_truthy(&(need_prof)) { al_wrap((d5a + 8)) } else { d5a })),
                bsspad(xal_align_pad(datasz, 8)),
                sym_va0(map_put(sv5c, "xa_bss_base", al_wrap((datavaddr + al_wrap((datasz + bsspad)))))),
                dmemsz(al_wrap((datasz + al_wrap((bsspad + bss_size))))),
                start_va(sym_va0.get("_start")),
                fail_when(start_va.is_none(), "Missing entry symbol '_start'"),
                {
                    let (vas_map0, mm1, mr1, miss_iobjs) = xal_resolve_all_objs(iobjs, sym_va0);
                    None
                },
                {
                    let (mm1e0, mr1e0) = if al_truthy(&(has_ext)) {
                    xal_collect_ext_exp_all(iobjs, cva_map, sym_va0, mm1, mr1)
                } else {
                    (mm1, mr1)
                };
                    None
                },
                {
                    let (mm1e, mr1e) = if al_truthy(&(has_bt_ext)) {
                    xal_collect_ext_btbl_all(iobjs, cva_map, sym_va0, mm1e0, mr1e0)
                } else {
                    (mm1e0, mr1e0)
                };
                    None
                },
                need_lazy((if (!mr1e.is_none()) { xal_has_xclo_sym(mr1e) } else { None })),
                sym_va(
                    if al_truthy(&(need_lazy)) {
                        xal_resolve_lazy_xclo(iobjs, cva_map, mm1e, sym_va0)
                    } else {
                        sym_va0
                    }
                ),
                {
                    let (vas_map, mm2, mr2) = if al_truthy(&(need_lazy)) {
                    xal_reresolve_missed_objs(miss_iobjs, sym_va, vas_map0, HashMap::new(), None)
                } else {
                    (vas_map0, mm1, mr1)
                };
                    None
                },
                {
                    let (mm3, mr3) = xal_check_sym_list(init_syms, sym_va, mm2, mr2);
                    None
                },
                {
                    let (pub_exp_bytes, mm4a, mr4a) = if al_truthy(&(fast_exp_bytes)) {
                    (fast_exp_bytes, mm3, mr3)
                } else {
                    xal_build_exps_slow(iobjs, vec![cva_map, dups, has_btbl], sym_va, mm3, mr3)
                };
                    None
                },
                {
                    let (bt_bytes, _mm4, mr4) = (if (!al_truthy(&(has_btbl))) { ("", mm4a, mr4a) } else { (if al_truthy(&(fast_bt_bytes)) { (fast_bt_bytes, mm4a, mr4a) } else { xal_build_btbl_slow(iobjs, vec![cva_map, toffs_map, is_a64, obj_vlists], sym_va, mm4a, mr4a) }) });
                    None
                },
                fail_when(mr4, xal_format_missing(reverse(mr4))),
                elf_tables(cons(pub_exp_bytes, bt_bytes)),
                pjobs(xal_build_patch_jobs(iobjs, toffs_map, gva_map, mva_map, cva_map, vas_map, workers, a64_cfg, None)),
                bind_ok(pmap(perr), xal_run_patch_jobs(pjobs, workers))
            ),
            xal_link_emit_elf64(vec![
                start_va,
                codeend,
                dataoff,
                datavaddr,
                datasz,
                dmemsz,
                iobjs,
                toffs_map,
                pmap,
                init_off,
                init_syms,
                sym_va,
                rt_iobjs,
                nonrt_iobjs,
                elf_tables,
                n_exps,
                need_prof,
                objs,
                bss_size,
                out_elf,
                is_a64,
                obj_vlists,
                init_vmap,
                init_vlist,
                veneer_thresh,
                stage_info
            ])
        )
    }
}

/// Link XaoObjects into an ELF64 executable (verify arch/!unique/caps, Pass 1 layout, lazy xclo, Pass 2 parallel patch, emit).
// !caps: (!fs !exec !actors !try)
pub fn xal_link_xao_objects_with_thresh(objs: Val, out_elf: Val, bss_size: Val, workers: Val, veneer_thresh: Val) -> Val {
    xal_link_xao_objects_with_thresh_staged(objs, out_elf, bss_size, workers, veneer_thresh, None)
}

/// Link XaoObjects into an ELF64 executable using the default 128 MiB AArch64 veneer threshold and optional preflight staging.
// !caps: (!fs !exec !actors !try)
pub fn xal_link_xao_objects_staged(objs: Val, out_elf: Val, bss_size: Val, workers: Val, stage_info: Val) -> Val {
    xal_link_xao_objects_with_thresh_staged(objs, out_elf, bss_size, workers, 134217728, stage_info)
}

/// Link XaoObjects into an ELF64 executable using the default 128 MiB AArch64 veneer threshold.
// !caps: (!fs !exec !actors !try)
pub fn xal_link_xao_objects(objs: XalVeclist, out_elf: String, bss_size: i64, workers: i64) -> Val {
    xal_link_xao_objects_with_thresh_staged(objs, out_elf, bss_size, workers, 134217728, None)
}

/// Concatenate ELF64 headers, patched .text, synthesized xa_init_program, .data segments, and atomically publish the binary.
// !caps: (!fs !exec !try)
pub fn xal_link_emit_elf64(st: Vec<Val>) -> Val {
    xal_let_chain(
        None,
        (start_va(al_at(st, 0)))(
            codeend(al_at(st, 1)),
            dataoff(al_at(st, 2)),
            datavaddr(al_at(st, 3)),
            datasz(al_at(st, 4)),
            dmemsz(al_at(st, 5)),
            iobjs(al_at(st, 6)),
            toffs_map(al_at(st, 7)),
            pmap(al_at(st, 8)),
            init_off(al_at(st, 9)),
            init_syms(al_at(st, 10)),
            sym_va(al_at(st, 11)),
            rt_iobjs(al_at(st, 12)),
            nonrt_iobjs(al_at(st, 13)),
            tables(al_at(st, 14)),
            n_exps(al_at(st, 15)),
            need_prof(al_at(st, 16)),
            objs(al_at(st, 17)),
            bss_size(al_at(st, 18)),
            out_elf(al_at(st, 19)),
            is_a64(al_at(st, 20)),
            obj_vlists(al_at(st, 21)),
            init_vmap(al_at(st, 22)),
            init_vlist(al_at(st, 23)),
            veneer_thresh(al_at(st, 24)),
            stage_info((if (st.len() > 25) { al_at(st, 25) } else { None })),
            palign((if al_truthy(&(is_a64)) { 65536 } else { 4096 })),
            ehdr(xal_pack_ehdr_arch(start_va, is_a64)),
            pht(xal_pack_phdr_align(5, 0, 4194304, codeend, codeend, palign)),
            phd(xal_pack_phdr_align(6, dataoff, datavaddr, datasz, dmemsz, palign)),
            ch0(vec![phd, pht, ehdr]),
            {
                let (toff1, ch1) = xal_emit_texts_patched(iobjs, toffs_map, 176, pmap, is_a64, obj_vlists, ch0);
                None
            },
            ipad(al_wrap((init_off - toff1))),
            ch2(
                if (ipad > 0) {
                    cons((if al_truthy(&(is_a64)) { xal_a64_nops(ipad) } else { xal_nops(ipad) }), ch1)
                } else {
                    ch1
                }
            ),
            ch3(
                if al_truthy(&(is_a64)) {
                    cons(
                        bytes_u32(2835382271),
                        cons(bytes_u32(3506455551), cons(bytes_u32(2432697341), cons(bytes_u32(2847898621), ch2)))
                    )
                } else {
                    cons(xal_bytes_of(vec![85, 72, 137, 229, 106, 0, 106, 0]), ch2)
                }
            ),
            bind_ok(
                toff2a(ch4a, err_i),
                if al_truthy(&(is_a64)) {
                    xal_emit_init_calls_a64(init_syms, al_wrap((init_off + 16)), sym_va, init_vmap, veneer_thresh, ch3)
                } else {
                    xal_emit_init_calls(init_syms, al_wrap((init_off + 8)), sym_va, ch3)
                }
            ),
            {
                let (toff2, ch4) = if (al_truthy(&(is_a64)) && al_truthy(&(init_vlist))) {
                xal_emit_a64_veneers(init_vlist, toff2a, ch4a)
            } else {
                (toff2a, ch4a)
            };
                None
            },
            ppad(al_wrap((dataoff - toff2))),
            ch5((if (ppad > 0) { cons(xal_zeros(ppad), ch4) } else { ch4 })),
            {
                let (dl1, ch6) = xal_emit_cdatas_patched(rt_iobjs, 0, pmap, ch5);
                None
            },
            gp0(xal_align_pad(dl1, 8)),
            ch6a((if (gp0 > 0) { cons(xal_zeros(gp0), ch6) } else { ch6 })),
            {
                let (dl2, ch7) = xal_emit_gmdatas(iobjs, 4, 8, al_wrap((dl1 + gp0)), ch6a);
                None
            },
            mp0(xal_align_pad(dl2, 8)),
            ch7a((if (mp0 > 0) { cons(xal_zeros(mp0), ch7) } else { ch7 })),
            {
                let (dl3, ch8) = xal_emit_gmdatas(iobjs, 5, 9, al_wrap((dl2 + mp0)), ch7a);
                None
            },
            np0(xal_align_pad(dl3, 8)),
            ch8a((if (np0 > 0) { cons(xal_zeros(np0), ch8) } else { ch8 })),
            {
                let (dl4, ch9) = xal_emit_cdatas_patched(nonrt_iobjs, al_wrap((dl3 + np0)), pmap, ch8a);
                None
            },
            ep0(xal_align_pad(dl4, 8)),
            ch9a((if (ep0 > 0) { cons(xal_zeros(ep0), ch9) } else { ch9 })),
            ch10(cons(tail(tables), cons(head(tables), ch9a))),
            dl5(al_wrap((dl4 + al_wrap((ep0 + al_wrap((head(tables).len() + tail(tables).len()))))))),
            pp1(xal_align_pad(dl5, 8)),
            ch10a((if (pp1 > 0) { cons(xal_zeros(pp1), ch10) } else { ch10 })),
            ch11((if al_truthy(&(need_prof)) { cons(bytes_u64(0), ch10a) } else { ch10a })),
            elf_bytes(bytes_concat(reverse(ch11))),
            n_rel32(al_wrap((xal_count_rels_loop(objs, 11, 0) + xal_list_len(init_syms)))),
            n_rel64(al_wrap((xal_count_rels_loop(objs, 12, 0) + al_wrap((n_exps * 2)))))
        ),
        (if (!(elf_bytes.len() == al_wrap((dataoff + datasz)))) { (None, "Internal ELF64 size mismatch") } else { (if al_truthy(&(xal_publish_elf_with_stage(elf_bytes, out_elf, stage_info))) { (vec![
            out_elf,
            elf_bytes.len(),
            al_wrap((codeend - 176)),
            datasz,
            bss_size,
            sym_va.len(),
            n_exps,
            n_rel32,
            n_rel64
        ], None) } else { (None, concat("Failed to write ELF64 atomically to ", out_elf)) }) })
    )
}

/// Read a little-endian unsigned 16-bit integer from `bs` at byte offset `off`.
// local
fn xal_elf_u16le(bs: String, off: i64) -> i64 {
    (al_at(bs, off) | al_wrap((al_at(bs, al_wrap((off + 1))) << 8)))
}

/// Read a little-endian unsigned 64-bit integer from `bs` at byte offset `off`, returning -1 when >= 2^60
/// so hostile high-bit ELF64 offsets/sizes fail closed instead of wrapping in 61-bit fixnum arithmetic.
// local
fn xal_elf_u64le(bs: String, off: i64) -> i64 {
    let hi = xal_u32_le(bs, al_wrap((off + 4)));
    if (hi >= 268435456) {
        -1
    } else {
        (xal_u32_le(bs, off) | al_wrap((hi << 32)))
    }
}

/// True when the NUL-terminated `.shstrtab` entry at `pos` (bounded by `lim`) equals `".bss"`.
// local
fn xal_elf_shstr_eq_bss_p(bs: String, pos: i64, lim: i64) -> bool {
    (
        (pos >= 0) &&
        (
            (al_wrap((pos + 5)) <= lim) &&
            (
                (al_at(bs, pos) == 46) &&
                (
                    (al_at(bs, al_wrap((pos + 1))) == 98) &&
                    (
                        (al_at(bs, al_wrap((pos + 2))) == 115) &&
                        ((al_at(bs, al_wrap((pos + 3))) == 115) && (al_at(bs, al_wrap((pos + 4))) == 0))
                    )
                )
            )
        )
    )
}

/// Scan section headers `i..shnum-1` for the `SHT_NOBITS` (8) `".bss"` section, returning its byte offset or -1.
// local
fn xal_elf_find_bss_shdr_loop(bs: String, shoff: i64, i: i64, shnum: i64, str_off: i64, str_end: i64) -> i64 {
    if (i >= shnum) {
        -1
    } else {
        let hdr = al_wrap((shoff + al_wrap((i * 64))));
        let sh_name = xal_u32_le(bs, hdr);
        let sh_type = xal_u32_le(bs, al_wrap((hdr + 4)));
        if ((sh_type == 8) &&
            al_truthy(&(xal_elf_shstr_eq_bss_p(bs, al_wrap((str_off + sh_name)), str_end)))) {
            hdr
        } else {
            xal_elf_find_bss_shdr_loop(bs, shoff, al_wrap((i + 1)), shnum, str_off, str_end)
        }
    }
}

/// Locate the `.bss` `Elf64_Shdr` byte offset via `e_shoff` and `e_shstrndx`, returning -1 if absent or invalid.
// local
fn xal_elf_find_bss_shdr(bs: String) -> i64 {
    let n = bs.len();
    if (n < 176) {
        -1
    } else {
        let shoff = xal_elf_u64le(bs, 40);
        let shent = xal_elf_u16le(bs, 58);
        let shnum = xal_elf_u16le(bs, 60);
        let shstr = xal_elf_u16le(bs, 62);
        let tbl_sz = al_wrap((shnum * 64));
        if ((!(shent == 64)) ||
            (shnum <= 0) ||
            (shstr >= shnum) ||
            (shoff < 176) ||
            (shoff > al_wrap((n - tbl_sz)))) {
            -1
        } else {
            let shstr_hdr = al_wrap((shoff + al_wrap((shstr * 64))));
            let str_type = xal_u32_le(bs, al_wrap((shstr_hdr + 4)));
            let str_off = xal_elf_u64le(bs, al_wrap((shstr_hdr + 24)));
            let str_sz = xal_elf_u64le(bs, al_wrap((shstr_hdr + 32)));
            if ((!(str_type == 3)) ||
                (str_off < 0) ||
                (str_sz < 0) ||
                (str_off > n) ||
                (str_sz > al_wrap((n - str_off)))) {
                -1
            } else {
                xal_elf_find_bss_shdr_loop(bs, shoff, 0, shnum, str_off, al_wrap((str_off + str_sz)))
            }
        }
    }
}

/// True when `bs` begins with a valid little-endian ELF64 header and RW `PT_LOAD` at offset 120.
// local
fn xal_elf64_rw_hdr_ok_p(bs: String) -> bool {
    (
        (bs.len() >= 176) &&
        (
            (al_at(bs, 0) == 127) &&
            (
                (al_at(bs, 1) == 69) &&
                (
                    (al_at(bs, 2) == 76) &&
                    (
                        (al_at(bs, 3) == 70) &&
                        (
                            (al_at(bs, 4) == 2) &&
                            ((al_at(bs, 5) == 1) && ((xal_u32_le(bs, 120) == 1) && (xal_u32_le(bs, 124) == 6)))
                        )
                    )
                )
            )
        )
    )
}

/// Expand both RW `PT_LOAD` `p_memsz` and the `.bss` `Elf64_Shdr` `sh_size` by `bss-size - 180224` on `-g` ELF64.
pub fn xal_dbg_patch_elf_bss_size(bs: String, bss_size: i64) -> Option<String> {
    if (bss_size == 180224) {
        bs
    } else if ((bss_size < 180224) || (!al_truthy(&(xal_elf64_rw_hdr_ok_p(bs))))) {
        None
    } else {
        let bss_hdr = xal_elf_find_bss_shdr(bs);
        if ((bss_hdr < 176) || (al_wrap((bss_hdr + 64)) > bs.len())) {
            None
        } else {
            let max60 = 1152921504606846975;
            let p_vaddr = xal_elf_u64le(bs, 136);
            let p_memsz = xal_elf_u64le(bs, 160);
            let sh_addr = xal_elf_u64le(bs, al_wrap((bss_hdr + 16)));
            let sh_sz_off = al_wrap((bss_hdr + 32));
            let sh_sz = xal_elf_u64le(bs, sh_sz_off);
            let delta = al_wrap((bss_size - 180224));
            if (!((p_vaddr >= 0) &&
                (p_memsz >= 0) &&
                (sh_addr >= p_vaddr) &&
                (sh_sz >= 0) &&
                (sh_sz <= al_wrap((max60 - sh_addr))) &&
                (p_memsz <= al_wrap((max60 - p_vaddr))) &&
                (al_wrap((sh_addr + sh_sz)) == al_wrap((p_vaddr + p_memsz))) &&
                (delta <= al_wrap((max60 - al_wrap((p_vaddr + p_memsz))))))) {
                None
            } else {
                let new_memsz = al_wrap((p_memsz + delta));
                let new_sh_sz = al_wrap((sh_sz + delta));
                bytes_concat(
                    vec![
                        (&bs[0..160] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
                        bytes_u64(new_memsz),
                        (&bs[168..sh_sz_off] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
                        bytes_u64(new_sh_sz),
                        (&bs[al_wrap((sh_sz_off + 8))..bs.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
                    ]
                )
            }
        }
    }
}

