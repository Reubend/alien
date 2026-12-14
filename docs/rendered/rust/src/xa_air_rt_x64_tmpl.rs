// [Alien pure view (rust) | 66 fns, 0 structs | 0 effectful]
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

/// Abort an air-m4b compile on a malformed template table instead of linking wrong code.
pub fn xa_air_m4b_tmpl_corrupt() -> Val {
    panic!("{}", "Corrupt AIR M4b x86-64 runtime template table (run make templates)");
}

/// Map a byte to its 6-bit table value, or 64 when it is not a table character.
pub fn xa_air_m4b_tmpl_b64_val(c: Val) -> Val {
    if ((c >= 65) && (c <= 90)) {
        al_wrap((c - 65))
    } else if ((c >= 97) && (c <= 122)) {
        al_wrap((c - 71))
    } else if ((c >= 48) && (c <= 57)) {
        al_wrap((c + 4))
    } else if (c == 43) {
        62
    } else if (c == 47) {
        63
    } else {
        64
    }
}

/// Build the 256-byte lookup string that maps every byte to its table value (64 for non-table bytes).
pub fn xa_air_m4b_tmpl_lut(c: Val, acc: Val) -> Val {
    if (c < 0) {
        bytes_concat(acc)
    } else {
        xa_air_m4b_tmpl_lut(al_wrap((c - 1)), cons(bytes_byte(xa_air_m4b_tmpl_b64_val(c)), acc))
    }
}

/// Look up the 6-bit value of the table character at offset i; a non-table byte means the table is corrupt.
pub fn xa_air_m4b_tmpl_ch(lut: Val, s: Val, i: Val) -> Val {
    let v = al_at(lut, al_at(s, i));
    if (v > 63) {
        xa_air_m4b_tmpl_corrupt()
    } else {
        v
    }
}

/// Read the two-character little-endian dictionary or pool index at offset i.
pub fn xa_air_m4b_tmpl_idx(lut: Val, s: Val, i: Val) -> Val {
    (xa_air_m4b_tmpl_ch(lut, s, i) | al_wrap((xa_air_m4b_tmpl_ch(lut, s, al_wrap((i + 1))) << 6)))
}

/// Accumulate the decimal digits of [i, j); a non-digit byte means the table is corrupt.
pub fn xa_air_m4b_tmpl_num_loop(s: Val, i: Val, j: Val, acc: Val) -> Val {
    if (i >= j) {
        acc
    } else {
        let d = al_wrap((al_at(s, i) - 48));
        if ((d >= 0) && (d <= 9)) {
            xa_air_m4b_tmpl_num_loop(s, al_wrap((i + 1)), j, al_wrap((al_wrap((acc * 10)) + d)))
        } else {
            xa_air_m4b_tmpl_corrupt()
        }
    }
}

/// Parse the non-empty unsigned decimal number occupying [i, j).
pub fn xa_air_m4b_tmpl_num(s: Val, i: Val, j: Val) -> Val {
    if (i < j) {
        xa_air_m4b_tmpl_num_loop(s, i, j, 0)
    } else {
        xa_air_m4b_tmpl_corrupt()
    }
}

/// Test whether [i, j) holds only decimal digits.
pub fn xa_air_m4b_tmpl_digits_p(s: Val, i: Val, j: Val) -> Val {
    if (i >= j) {
        true
    } else if al_truthy(&({
        let c = al_at(s, i);
        ((c >= 48) && (c <= 57))
    })) {
        xa_air_m4b_tmpl_digits_p(s, al_wrap((i + 1)), j)
    } else {
        None
    }
}

/// Parse the signed decimal 64-bit data word in [i, j) (at most 19 digits); its value may exceed the fixnum range.
pub fn xa_air_m4b_tmpl_int(s: Val, i: Val, j: Val) -> Val {
    let d = (if ((i < j) && (al_at(s, i) == 45)) { al_wrap((i + 1)) } else { i });
    if ((d < j) && (al_wrap((j - d)) <= 19) && al_truthy(&(xa_air_m4b_tmpl_digits_p(s, d, j)))) {
        string_to_number((&s[i..j] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
    } else {
        xa_air_m4b_tmpl_corrupt()
    }
}

/// Return the end of the space-delimited token starting at i, bounded by the end of its line.
pub fn xa_air_m4b_tmpl_tok_end(s: Val, i: Val, end: Val) -> Val {
    let sp = string_find(s, " ", i);
    if ((sp < 0) || (sp > end)) {
        end
    } else {
        sp
    }
}

/// Decode eight table characters at i into one 48-bit little-endian value (six code bytes); the values are checked
/// together, since any non-table byte maps to 64 or more.
pub fn xa_air_m4b_tmpl_w48(lut: Val, s: Val, i: Val) -> Val {
    let v0 = al_at(lut, al_at(s, i));
    let v1 = al_at(lut, al_at(s, al_wrap((i + 1))));
    let v2 = al_at(lut, al_at(s, al_wrap((i + 2))));
    let v3 = al_at(lut, al_at(s, al_wrap((i + 3))));
    let v4 = al_at(lut, al_at(s, al_wrap((i + 4))));
    let v5 = al_at(lut, al_at(s, al_wrap((i + 5))));
    let v6 = al_at(lut, al_at(s, al_wrap((i + 6))));
    let v7 = al_at(lut, al_at(s, al_wrap((i + 7))));
    if ((v0 | (v1 | (v2 | (v3 | (v4 | (v5 | (v6 | v7))))))) > 63) {
        xa_air_m4b_tmpl_corrupt()
    } else {
        (v0 | (al_wrap((v1 << 6)) | (al_wrap((v2 << 12)) | (al_wrap((v3 << 18)) | (al_wrap((v4 << 24)) | (al_wrap((v5 << 30)) | (al_wrap((v6 << 36)) | al_wrap((v7 << 42)))))))))
    }
}

/// Accumulate the characters of a final partial group [i, j) little-endian, starting at bit `shift`.
pub fn xa_air_m4b_tmpl_wpart(lut: Val, s: Val, i: Val, j: Val, shift: Val, acc: Val) -> Val {
    if (i >= j) {
        acc
    } else {
        xa_air_m4b_tmpl_wpart(lut, s, al_wrap((i + 1)), j, al_wrap((shift + 6)), (acc | al_wrap((xa_air_m4b_tmpl_ch(lut, s, i) << (shift & 63)))))
    }
}

/// Return the number of bytes held by the code run [i, j).
pub fn xa_air_m4b_tmpl_run_len(i: Val, j: Val) -> Val {
    (al_wrap((al_wrap((j - i)) * 3)) >> 2)
}

/// Decode the code run [i, j) onto a reversed chunk accumulator as packed words of six bytes (fewer for the tail),
/// rejecting impossible tail lengths and non-canonical padding bits.
pub fn xa_air_m4b_tmpl_run(lut: Val, s: Val, i: Val, j: Val, acc: Val) -> Val {
    if (al_wrap((i + 8)) <= j) {
        xa_air_m4b_tmpl_run(lut, s, al_wrap((i + 8)), j, cons((432345564227567616 | xa_air_m4b_tmpl_w48(lut, s, i)), acc))
    } else {
        let nc = al_wrap((j - i));
        if (nc == 0) {
            acc
        } else {
            let nb = (al_wrap((nc * 3)) >> 2);
            let w = xa_air_m4b_tmpl_wpart(lut, s, i, j, 0, 0);
            if ((nb == (al_wrap((al_wrap((nc - 1)) * 3)) >> 2)) ||
                (w >= al_wrap((1 << (al_wrap((nb * 8)) & 63))))) {
                xa_air_m4b_tmpl_corrupt()
            } else {
                cons((al_wrap((nb << 56)) | w), acc)
            }
        }
    }
}

/// Decode the table characters [i, j) into a byte string.
pub fn xa_air_m4b_tmpl_bytes(lut: Val, s: Val, i: Val, j: Val) -> Val {
    xa_chunks_to_bytes(reverse(xa_air_m4b_tmpl_run(lut, s, i, j, None)))
}

/// Collect the space-separated words of [i, end) in order.
pub fn xa_air_m4b_tmpl_words(s: Val, i: Val, end: Val, acc: Val) -> Val {
    if (i >= end) {
        reverse(acc)
    } else {
        let j = xa_air_m4b_tmpl_tok_end(s, i, end);
        xa_air_m4b_tmpl_words(s, al_wrap((j + 1)), end, cons((&s[i..j] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc))
    }
}

/// Decode reusable pool pieces once before workers link records, storing packed words in forward order.
pub fn xa_air_m4b_tmpl_pieces(lut: Val, s: Val, i: Val, end: Val, acc: Val) -> Val {
    if (i >= end) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let j = xa_air_m4b_tmpl_tok_end(s, i, end);
        let words = reverse(xa_air_m4b_tmpl_run(lut, s, i, j, None));
        xa_air_m4b_tmpl_pieces(lut, s, al_wrap((j + 1)), end, cons(cons(xa_air_m4b_tmpl_run_len(i, j), words), acc))
    }
}

/// Map each routine name to the start of its record (after the * of an -O2 variant line): the record's byte offset
/// shifted up by 4 bits with the shard number below it, so one map hit locates both. Returns (o1 . o2) maps.
pub fn xa_air_m4b_tmpl_records(lut: Val, s: Val, i: Val, n: Val, dict_2: Val, shard: Val, acc: Val, acc2: Val) -> Val {
    if (i >= n) {
        cons(acc, acc2)
    } else {
        let eol = string_find(s, "\n", i);
        let o2 = (al_at(s, i) == 42);
        let st = (if al_truthy(&(o2)) { al_wrap((i + 1)) } else { i });
        if (eol < al_wrap((st + 3))) {
            xa_air_m4b_tmpl_corrupt()
        } else {
            let name = al_at(dict_2, xa_air_m4b_tmpl_idx(lut, s, st));
            let start = al_wrap((al_wrap((st << 4)) + shard));
            if al_truthy(&(o2)) {
                xa_air_m4b_tmpl_records(lut, s, al_wrap((eol + 1)), n, dict_2, shard, acc, xa_sb_put(name, start, acc2))
            } else {
                xa_air_m4b_tmpl_records(lut, s, al_wrap((eol + 1)), n, dict_2, shard, xa_sb_put(name, start, acc), acc2)
            }
        }
    }
}

/// Return how many shards a record start can address, so adding one past the limit fails closed instead of aliasing.
pub fn xa_air_m4b_tmpl_max_shards() -> Val {
    16
}

/// Return the offset of the optional link line at line offset i (its first byte is =), or -1 when records start there.
pub fn xa_air_m4b_tmpl_link_at(s: Val, i: Val, n: Val) -> Val {
    if ((i < n) && (al_at(s, i) == 61)) {
        i
    } else {
        -1
    }
}

/// Read the optional feature-precondition lines between link metadata and machine records (public: the MIR
/// emitter in src/xa_comp_mod_mir.aln reads them too, so a per-module XAO build must link it).
pub fn xa_air_m4b_tmpl_read_fpre(text: Val, i: Val, n: Val, p: Val) -> Val {
    if ((i >= n) || (!(al_truthy(&(string_eq_at(text, i, "(fpre ")))))) {
        cons(i, p)
    } else {
        let start = al_wrap((i + 6));
        let e = string_find(text, " ", start);
        let eol = string_find(text, "\n", start);
        let name = if (e > start) {
            (&text[start..e] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        } else {
            ""
        };
        if ((name == "") ||
            (!(eol == al_wrap((e + 10)))) ||
            (!(al_truthy(&(string_eq_at(text, e, " avx2-fma)"))))) ||
            al_truthy(&(xa_sb_get_val(name, p)))) {
            xa_air_m4b_tmpl_corrupt()
        } else {
            xa_air_m4b_tmpl_read_fpre(text, al_wrap((eol + 1)), n, xa_sb_put(name, true, p))
        }
    }
}

/// Parse the shard sub-index and extend the shared record and feature-precondition name maps.
pub fn xa_air_m4b_tmpl_shard(lut: Val, text: Val, shard: Val, o1: Val, o2: Val, fpre: Val) -> Val {
    let n = text.len();
    if (n == 0) {
        vec![vec![text, vec![], vec![], -1], o1, o2, fpre]
    } else {
        let e1 = string_find(text, "\n", 0);
        let e2 = (if (e1 < 0) { -1 } else { string_find(text, "\n", al_wrap((e1 + 1))) });
        if ((e2 < 0) || (!(al_at(text, al_wrap((n - 1))) == 10))) {
            xa_air_m4b_tmpl_corrupt()
        } else {
            let lk = xa_air_m4b_tmpl_link_at(text, al_wrap((e2 + 1)), n);
            let r0 = (if (lk < 0) { al_wrap((e2 + 1)) } else { al_wrap((string_find(text, "\n", lk) + 1)) });
            let dict_2 = xa_air_list_to_vec(xa_air_m4b_tmpl_words(text, 0, e1, None));
            let features = xa_air_m4b_tmpl_read_fpre(text, r0, n, fpre);
            let recs = xa_air_m4b_tmpl_records(lut, text, head(features), n, dict_2, shard, o1, o2);
            vec![
                vec![text, dict_2, xa_air_m4b_tmpl_pieces(lut, text, al_wrap((e1 + 1)), e2, None), lk],
                head(recs),
                tail(recs),
                tail(features)
            ]
        }
    }
}

/// Parse the shard tables in order, numbering them exactly as the record starts encode them.
pub fn xa_air_m4b_tmpl_index_loop(lut: Val, texts: Val, shard: Val, subs: Val, o1: Val, o2: Val, fpre: Val) -> Val {
    if texts.is_none() {
        vec![xa_air_list_to_vec(reverse(subs)), None, None, o1, lut, o2, fpre]
    } else if (shard >= xa_air_m4b_tmpl_max_shards()) {
        xa_air_m4b_tmpl_corrupt()
    } else {
        let r = xa_air_m4b_tmpl_shard(lut, head(texts), shard, o1, o2, fpre);
        xa_air_m4b_tmpl_index_loop(lut, tail(texts), al_wrap((shard + 1)), cons(head(r), subs), nth(1, r), nth(2, r), nth(3, r))
    }
}

/// Parse every shard's dictionary, pool and record starts once per air-m4b compile; the runtime workers share the
/// result. Empty shards have no records, so their routines compile live.
pub fn xa_air_m4b_tmpl_index(texts: Val) -> Val {
    xa_air_m4b_tmpl_index_loop(xa_air_m4b_tmpl_lut(255, None), texts, 0, None, HashMap::new(), HashMap::new(), HashMap::new())
}

/// Expose shard feature metadata for whole-runtime equality checks.
pub fn xa_air_m4b_tmpl_fpre_table(index: Val) -> Val {
    al_at(index, 6)
}

/// Read only the generated feature metadata without decoding machine records or allocating the large label dictionaries.
pub fn xa_air_m4b_tmpl_fpre_only(texts: Val, p: Val) -> Val {
    if texts.is_none() {
        p
    } else {
        let s = head(texts);
        let n = s.len();
        let e1 = (if (n > 0) { string_find(s, "\n", 0) } else { -1 });
        let e2 = (if (e1 >= 0) { string_find(s, "\n", al_wrap((e1 + 1))) } else { -1 });
        let lk = (if (e2 >= 0) { xa_air_m4b_tmpl_link_at(s, al_wrap((e2 + 1)), n) } else { -1 });
        let r0 = (if (lk >= 0) { al_wrap((string_find(s, "\n", lk) + 1)) } else { al_wrap((e2 + 1)) });
        let next = (if (e2 >= 0) { tail(xa_air_m4b_tmpl_read_fpre(s, r0, n, p)) } else { p });
        xa_air_m4b_tmpl_fpre_only(tail(texts), next)
    }
}

/// True when the shard records a computed AVX2/FMA precondition for this routine.
pub fn xa_air_m4b_tmpl_fpre_p(index: Val, name: Val) -> Val {
    xa_sb_has_p(name, xa_air_m4b_tmpl_fpre_table(index))
}

/// Return the packed start of the record to link for a routine into module `mod`: its -O2 variant when the module
/// compiles at -O2 and the routine has one, else its plain record; nil when the routine has no template.
pub fn xa_air_m4b_tmpl_find(index: Val, name: Val, mod_: Val) -> Val {
    let o1 = xa_sb_get_val(name, al_at(index, 3));
    if ((!o1.is_none()) && al_truthy(&(xa_cmod_o2_p(mod_)))) {
        let o2 = xa_sb_get_val(name, al_at(index, 5));
        if o2.is_none() {
            o1
        } else {
            o2
        }
    } else {
        o1
    }
}

/// Test whether an x86-64 IR opcode (numeric or mnemonic) is an align8/align16 directive.
pub fn xa_air_m4b_tmpl_align_op_p(op: Val) -> Val {
    let id = (if numberp(op) { op } else { xa_op_id(op) });
    ((id == 50) || (id == 51))
}

/// Test whether a routine's IR contains alignment directives, whose padding depends on the routine's entry address.
/// Tracks the maximum required alignment (0, 16, 32, or 64) across the whole routine; only 64 can short-circuit.
// local
fn xa_air_m4b_tmpl_align_kind_loop(ir: Val, best: Val) -> Val {
    if ir.is_none() {
        best
    } else if (numberp(head(head(ir))) && (head(head(ir)) == 267)) {
        64
    } else if (numberp(head(head(ir))) && (head(head(ir)) == 191)) {
        xa_air_m4b_tmpl_align_kind_loop(tail(ir), (if (best < 32) { 32 } else { best }))
    } else if al_truthy(&(xa_air_m4b_tmpl_align_op_p(head(head(ir))))) {
        xa_air_m4b_tmpl_align_kind_loop(tail(ir), (if (best < 16) { 16 } else { best }))
    } else {
        xa_air_m4b_tmpl_align_kind_loop(tail(ir), best)
    }
}

/// Return the entry alignment requirement (0, 16, 32, or 64) of a runtime routine's IR (64 for op 267, 32 for op 191).
pub fn xa_air_m4b_tmpl_align_kind(ir: Val) -> Val {
    xa_air_m4b_tmpl_align_kind_loop(ir, 0)
}

/// Backward-compatible predicate: true when the routine holds any alignment directive.
pub fn xa_air_m4b_tmpl_align_p(ir: Val) -> Val {
    (xa_air_m4b_tmpl_align_kind(ir) > 0)
}

/// Compute runtime routine padding for kind (65='A': 32B at -O2 / 16B at -O1; 66='B': 32B always; 85='U': 0).
pub fn xa_air_m4b_rt_align_pad(kind: Val, mod_: Val, pos: Val) -> Val {
    if (kind == 66) {
        xa_align32_pad(pos)
    } else if (kind == 65) {
        if al_truthy(&(xa_cmod_o2_p(mod_))) {
            xa_align32_pad(pos)
        } else {
            (al_wrap((16 - (pos & 15))) & 15)
        }
    } else if (kind == 85) {
        0
    } else {
        xa_air_m4b_tmpl_corrupt()
    }
}

/// Pad a runtime chunk's stream with NOPs according to alignment requirement ak (0, 16, 32, or 64) and module tier.
pub fn xa_air_m4b_tmpl_align_ak(sst: Val, ak: Val, mod_: Val) -> Val {
    let pos = head(sst);
    let pad = (if (ak == 64) { xa_align64_pad(pos) } else { (if (ak == 32) { xa_align32_pad(pos) } else { (if (ak == 16) { if al_truthy(&(xa_cmod_o2_p(mod_))) {
        xa_align32_pad(pos)
    } else {
        (al_wrap((16 - (pos & 15))) & 15)
    } } else { 0 }) }) });
    if (pad == 0) {
        sst
    } else {
        vec![al_wrap((pos + pad)), nth(1, sst), xa_push_nops_raw(pad, nth(2, sst))]
    }
}

/// Pad a runtime chunk's stream with NOPs up to the next 32-byte boundary.
pub fn xa_air_m4b_tmpl_align(sst: Val) -> Val {
    let pos = head(sst);
    let pad = xa_align32_pad(pos);
    if (pad == 0) {
        sst
    } else {
        vec![al_wrap((pos + pad)), nth(1, sst), xa_push_nops_raw(pad, nth(2, sst))]
    }
}

/// Apply one event at generator id `id` to a module whose counter already skipped the generator's other allocations:
/// Functionally replace the monotonic id counter (3rd cons slot) of an xa-cmod without relying on late macros.
pub fn xa_air_m4b_cmod_set_id(mod_: Val, nid: Val) -> Val {
    let r1 = tail(mod_);
    cons(head(mod_), cons(head(r1), cons(nid, tail(tail(r1)))))
}

/// $ interns a string (a hit consumes no id, exactly as in live lowering), ' adds an f64 quote and & allocates a label.
/// Returns (label-prefix id mod) for the label the event names.
pub fn xa_air_m4b_tmpl_event(lut: Val, s: Val, c: Val, colon: Val, j: Val, dict_2: Val, mod_: Val) -> Val {
    if (c == 36) {
        let r = xa_cmod_intern_str(xa_air_m4b_tmpl_bytes(lut, s, al_wrap((colon + 1)), j), mod_);
        vec!["xstr_", head(r), tail(r)]
    } else if (c == 39) {
        let r = xa_cmod_add_quote(
            f64((&s[al_wrap((colon + 1))..j] /* approximate: byte-string sub, panics off a UTF-8 boundary */)),
            mod_
        );
        vec!["xq_", head(r), tail(r)]
    } else if (al_wrap((j - colon)) == 3) {
        let r = xa_cmod_next_id(mod_);
        vec![al_at(dict_2, xa_air_m4b_tmpl_idx(lut, s, al_wrap((colon + 1)))), head(r), tail(r)]
    } else {
        xa_air_m4b_tmpl_corrupt()
    }
}

/// Replay a record's events in increasing generator id order, advancing the label-id counter over the generator's
/// other allocations between them. Returns (i mod labels next-id), where labels maps each label the generator named
/// for an event (xstr_ID, xq_ID or PFX<id>) to this module's label for the same event.
pub fn xa_air_m4b_tmpl_events(lut: Val, s: Val, i: Val, end: Val, dict_2: Val, next_id: Val, mod_: Val, labels: Val) -> Val {
    let c = (if (i < end) { al_at(s, i) } else { 0 });
    if (!((c == 36) || (c == 39) || (c == 38))) {
        vec![i, mod_, labels, next_id]
    } else {
        let j = xa_air_m4b_tmpl_tok_end(s, i, end);
        let colon = string_find(s, ":", i);
        let id = if ((colon < 0) || (colon > j)) {
            -1
        } else {
            xa_air_m4b_tmpl_num(s, al_wrap((i + 1)), colon)
        };
        if (id < next_id) {
            xa_air_m4b_tmpl_corrupt()
        } else {
            let ev = xa_air_m4b_tmpl_event(lut, s, c, colon, j, dict_2, xa_air_m4b_cmod_set_id(mod_, al_wrap((xa_cmod_xcmid(mod_) + al_wrap((id - next_id))))));
            let pfx = head(ev);
            let m1 = nth(2, ev);
            xa_air_m4b_tmpl_events(lut, s, al_wrap((j + 1)), end, dict_2, al_wrap((id + 1)), m1, xa_sb_put(concat(pfx, id.to_string()), xa_obj_sym(pfx, nth(1, ev), m1), labels))
        }
    }
}

/// Map a dictionary label through an event label map.
pub fn xa_air_m4b_tmpl_label(dict_2: Val, k: Val, labels: Val) -> Val {
    let g = al_at(dict_2, k);
    let hit = xa_sb_get_val(g, labels);
    if hit.is_none() {
        g
    } else {
        hit
    }
}

/// Collect a record's builtin-closure labels in order. Returns (i . labels).
pub fn xa_air_m4b_tmpl_bclos(lut: Val, s: Val, i: Val, end: Val, dict_2: Val, acc: Val) -> Val {
    if ((i >= end) || (!(al_at(s, i) == 37))) {
        cons(i, reverse(acc))
    } else {
        let j = xa_air_m4b_tmpl_tok_end(s, i, end);
        if (al_wrap((j - i)) == 3) {
            xa_air_m4b_tmpl_bclos(lut, s, al_wrap((j + 1)), end, dict_2, cons(al_at(dict_2, xa_air_m4b_tmpl_idx(lut, s, al_wrap((i + 1)))), acc))
        } else {
            xa_air_m4b_tmpl_corrupt()
        }
    }
}

/// Define a record's string labels relative to the routine's entry, extending the worker's label map and the chunk's
/// definition list in the same order as a live worker. Returns (i labels defs).
pub fn xa_air_m4b_tmpl_defs(lut: Val, s: Val, i: Val, end: Val, dict_2: Val, labels: Val, pos: Val, gtbl: Val, sdefs: Val) -> Val {
    if ((i >= end) || (!(al_at(s, i) == 33))) {
        vec![i, gtbl, sdefs]
    } else {
        let j = xa_air_m4b_tmpl_tok_end(s, i, end);
        let label = xa_air_m4b_tmpl_label(dict_2, xa_air_m4b_tmpl_idx(lut, s, al_wrap((i + 1))), labels);
        let addr = al_wrap((pos + xa_air_m4b_tmpl_num(s, al_wrap((i + 3)), j)));
        xa_air_m4b_tmpl_defs(lut, s, al_wrap((j + 1)), end, dict_2, labels, pos, xa_lbl_put(label, addr, gtbl), cons(cons(label, addr), sdefs))
    }
}

/// Decode one data token [i, j) into the x86-64 data instruction a live compile of the routine appends.
pub fn xa_air_m4b_tmpl_data_ins(lut: Val, s: Val, i: Val, j: Val, dict_2: Val, labels: Val) -> Val {
    let k = (if (al_wrap((i + 1)) < j) { al_at(s, al_wrap((i + 1))) } else { 0 });
    if ((k == 65) && (j == al_wrap((i + 2)))) {
        vec![50]
    } else if ((k == 76) && (j == al_wrap((i + 4)))) {
        vec![0, xa_air_m4b_tmpl_label(dict_2, xa_air_m4b_tmpl_idx(lut, s, al_wrap((i + 2))), labels)]
    } else if ((k == 82) && (j == al_wrap((i + 4)))) {
        vec![47, xa_air_m4b_tmpl_label(dict_2, xa_air_m4b_tmpl_idx(lut, s, al_wrap((i + 2))), labels)]
    } else if (k == 78) {
        vec![46, xa_air_m4b_tmpl_int(s, al_wrap((i + 2)), j)]
    } else if (k == 83) {
        vec![48, xa_air_m4b_tmpl_bytes(lut, s, al_wrap((i + 2)), j)]
    } else if (k == 90) {
        vec![49, xa_air_m4b_tmpl_num(s, al_wrap((i + 2)), j)]
    } else {
        xa_air_m4b_tmpl_corrupt()
    }
}

/// Append a record's static data items to the module in order, as the live compile does. Returns (i . mod).
pub fn xa_air_m4b_tmpl_data(lut: Val, s: Val, i: Val, end: Val, dict_2: Val, labels: Val, mod_: Val) -> Val {
    if ((i >= end) || (!(al_at(s, i) == 46))) {
        cons(i, mod_)
    } else {
        let j = xa_air_m4b_tmpl_tok_end(s, i, end);
        xa_air_m4b_tmpl_data(lut, s, al_wrap((j + 1)), end, dict_2, labels, xa_cmod_emit_data(xa_air_m4b_tmpl_data_ins(lut, s, i, j, dict_2, labels), mod_))
    }
}

/// Locate the end of the optional dependency token at record offset i.
pub fn xa_air_m4b_tmpl_skip_deps(s: Val, i: Val, end: Val) -> Val {
    if ((i < end) && (al_at(s, i) == 94)) {
        al_wrap((xa_air_m4b_tmpl_tok_end(s, i, end) + 1))
    } else {
        i
    }
}

/// Return the end of the token at i, its next space or newline byte (every table line ends with a newline), without
/// scanning the rest of a long record line.
pub fn xa_air_m4b_tmpl_tok_end_nl(s: Val, i: Val) -> Val {
    let c = al_at(s, i);
    if ((c == 32) || (c == 10)) {
        i
    } else {
        xa_air_m4b_tmpl_tok_end_nl(s, al_wrap((i + 1)))
    }
}

/// Prepend decoded dependencies to the link worklist; all tokens are compiler-generated label indices.
pub fn xa_air_m4b_tmpl_push_deps(lut: Val, dict_2: Val, s: Val, i: Val, end: Val, wl: Val) -> Val {
    if (i == end) {
        wl
    } else if (al_wrap((i + 2)) > end) {
        xa_air_m4b_tmpl_corrupt()
    } else {
        xa_air_m4b_tmpl_push_deps(lut, dict_2, s, al_wrap((i + 2)), end, cons(al_at(dict_2, xa_air_m4b_tmpl_idx(lut, s, i)), wl))
    }
}

/// Read a routine's target-specific dependency prefix without decoding code, data, or events.
/// A missing record/prefix (live bootstrap or an older table) requires the raw-body scanner.
pub fn xa_air_m4b_tmpl_deps(index: Val, name: Val, wl: Val) -> Val {
    let start = (if index.is_none() { None } else { xa_sb_get_val(name, al_at(index, 3)) });
    if start.is_none() {
        None
    } else {
        xa_air_m4b_tmpl_start_deps(index, start, wl)
    }
}

/// Prepend the dependency prefix of the record packed in `start` to wl, returning (t . wl1), or nil without a prefix.
pub fn xa_air_m4b_tmpl_start_deps(index: Val, start: Val, wl: Val) -> Val {
    let sub = al_at(al_at(index, 0), (start & 15));
    let s = al_at(sub, 0);
    let h = xa_air_m4b_tmpl_tok_end_nl(s, al_wrap(((start >> 4) + 3)));
    if ((al_at(s, h) == 32) && (al_at(s, al_wrap((h + 1))) == 94)) {
        cons(
            true,
            xa_air_m4b_tmpl_push_deps(al_at(index, 4), al_at(sub, 1), s, al_wrap((h + 2)), xa_air_m4b_tmpl_tok_end_nl(s, al_wrap((h + 1))), wl)
        )
    } else {
        None
    }
}

/// Add the ~CANON ALIAS tokens of a link line, from the delimiter at i (a space, or the line's newline) on, to the
/// alias -> routine map acc.
pub fn xa_air_m4b_tmpl_link_aliases(lut: Val, dict_2: Val, s: Val, i: Val, acc: Val) -> Val {
    if (al_at(s, i) == 10) {
        acc
    } else {
        let j = xa_air_m4b_tmpl_tok_end_nl(s, al_wrap((i + 1)));
        if ((al_wrap((j - i)) == 6) && (al_at(s, al_wrap((i + 1))) == 126)) {
            xa_air_m4b_tmpl_link_aliases(lut, dict_2, s, j, xa_sb_put(
                al_at(dict_2, xa_air_m4b_tmpl_idx(lut, s, al_wrap((i + 4)))),
                al_at(dict_2, xa_air_m4b_tmpl_idx(lut, s, al_wrap((i + 2)))),
                acc
            ))
        } else {
            xa_air_m4b_tmpl_corrupt()
        }
    }
}

/// Collect every shard's link line from shard k on: (merged-order routine names, reversed . alias map), or nil when a
/// shard has none (a stubbed live-path or older table), so the caller falls back to the raw routine forms.
pub fn xa_air_m4b_tmpl_link_info(index: Val, k: Val, names: Val, als: Val) -> Val {
    let subs = al_at(index, 0);
    if (k >= subs.len()) {
        cons(names, als)
    } else {
        let sub = al_at(subs, k);
        let lk = (if (sub.len() > 3) { al_at(sub, 3) } else { -1 });
        if (lk < 0) {
            None
        } else {
            let s = al_at(sub, 0);
            let e = xa_air_m4b_tmpl_tok_end_nl(s, al_wrap((lk + 1)));
            xa_air_m4b_tmpl_link_info(index, al_wrap((k + 1)), xa_air_m4b_tmpl_push_deps(al_at(index, 4), al_at(sub, 1), s, al_wrap((lk + 1)), e, names), xa_air_m4b_tmpl_link_aliases(al_at(index, 4), al_at(sub, 1), s, e, als))
        }
    }
}

/// Fail back to live runtime lowering until all alternatives are represented in the template shards.
// local
fn xa_air_m4b_tmpl_have_jit_alts_p(alts: Val, recs: Val) -> Val {
    if alts.is_none() {
        true
    } else {
        if al_truthy(&(xa_sb_has_p(cdar(alts), recs))) {
            xa_air_m4b_tmpl_have_jit_alts_p(tail(alts), recs)
        } else {
            None
        }
    }
}

/// Return (routine-names aliases records), binding the given alias list `alts` when non-nil and present in shards.
pub fn xa_air_m4b_tmpl_standalone_link_info_alts(index: Val, alts: Val) -> Val {
    let li = xa_air_m4b_tmpl_link_info(index, 0, None, HashMap::new());
    let recs = al_at(index, 3);
    if li.is_none() {
        None
    } else if alts.is_none() {
        vec![head(li), tail(li), recs]
    } else if al_truthy(&(xa_air_m4b_tmpl_have_jit_alts_p(alts, recs))) {
        let link = xa_air_rt_standalone_jit_aliases(alts, recs, tail(li));
        vec![head(li), tail(link), head(link)]
    } else {
        None
    }
}

/// Return (routine-names aliases records), optionally binding the compact static alternatives.
pub fn xa_air_m4b_tmpl_standalone_link_info(index: Val, compact_p: Val) -> Val {
    xa_air_m4b_tmpl_standalone_link_info_alts(index, (if al_truthy(&(compact_p)) { xa_air_rt_standalone_jit_alts() } else { None }))
}

/// Emit original runtime entry labels for the alternatives reached by the standalone dependency walk.
pub fn xa_air_m4b_standalone_jit_stubs(alts: Val, rt_names: Val, acc: Val) -> Val {
    if alts.is_none() {
        acc
    } else {
        let edge = head(alts);
        let a = if al_truthy(&(xa_sb_has_p(tail(edge), rt_names))) {
            xa_asm(acc, label(head(edge)), jmp(tail(edge)))
        } else {
            acc
        };
        xa_air_m4b_standalone_jit_stubs(tail(alts), rt_names, a)
    }
}

/// Prepend the routine names starting with rt_err_ (runtime error entry points every shaken runtime keeps) onto acc.
pub fn xa_air_m4b_tmpl_err_roots(names: Val, acc: Val) -> Val {
    if names.is_none() {
        acc
    } else {
        xa_air_m4b_tmpl_err_roots(tail(names), if al_truthy(&(string_eq_at(head(names), 0, "rt_err_"))) {
            cons(head(names), acc)
        } else {
            acc
        })
    }
}

/// Raw runtime reachability from template dependency prefixes alone, reaching the same set as
/// xa-air-rt-raw-worklist-indexed: a name is a routine when the -O1 record map recs holds it, an alias in als stands for
/// its routine, and an rt_clo_* label reaches its builtin's target. Returns the visited set (routine names plus the
/// other labels they reference, for static-data liveness), or nil when a reached routine has no dependency prefix.
pub fn xa_air_m4b_tmpl_reach(wl: Val, visited: Val, recs: Val, als: Val, bclo_tbl: Val, index: Val) -> Val {
    if wl.is_none() {
        visited
    } else {
        let sym_2 = head(wl);
        let rest = tail(wl);
        if ((!stringp(sym_2)) || al_truthy(&(xa_sb_has_p(sym_2, visited)))) {
            xa_air_m4b_tmpl_reach(rest, visited, recs, als, bclo_tbl, index)
        } else {
            let start0 = xa_sb_get_val(sym_2, recs);
            let canon = (if start0.is_none() { xa_sb_get_val(sym_2, als) } else { None });
            let key = (if canon.is_none() { sym_2 } else { canon });
            let start = (if canon.is_none() { start0 } else { xa_sb_get_val(canon, recs) });
            if ((!canon.is_none()) && al_truthy(&(xa_sb_has_p(key, visited)))) {
                xa_air_m4b_tmpl_reach(rest, visited, recs, als, bclo_tbl, index)
            } else if start.is_none() {
                let clo = if al_truthy(&(string_eq_at(key, 0, "rt_clo_"))) {
                    xa_sb_get_val(key, bclo_tbl)
                } else {
                    None
                };
                let rest1 = (if clo.is_none() { xa_air_rt_tramp_deps(key, rest) } else { cons(head(clo), rest) });
                xa_air_m4b_tmpl_reach(rest1, xa_sb_put(key, true, visited), recs, als, bclo_tbl, index)
            } else {
                let deps = xa_air_m4b_tmpl_start_deps(index, start, rest);
                if deps.is_none() {
                    None
                } else {
                    xa_air_m4b_tmpl_reach(tail(deps), xa_sb_put(key, true, visited), recs, als, bclo_tbl, index)
                }
            }
        }
    }
}

/// Keep the reached routines of the reversed merged-order name list in forward merged order. Returns nil when a reached
/// routine has no -O1 record, so it would have to be lowered live from its raw form.
pub fn xa_air_m4b_tmpl_kept(rnames: Val, visited: Val, recs: Val, acc: Val) -> Val {
    if rnames.is_none() {
        acc
    } else if (!(al_truthy(&(xa_sb_has_p(head(rnames), visited))))) {
        xa_air_m4b_tmpl_kept(tail(rnames), visited, recs, acc)
    } else if al_truthy(&(xa_sb_has_p(head(rnames), recs))) {
        xa_air_m4b_tmpl_kept(tail(rnames), visited, recs, cons(head(rnames), acc))
    } else {
        None
    }
}

/// Append a record's code runs, pool pieces and deferred rel32 references at the chunk position, reading the labels
/// and pool of the record's own shard sub-index. Returns (pos . acc).
pub fn xa_air_m4b_tmpl_code(lut: Val, s: Val, i: Val, end: Val, sub: Val, pos: Val, labels: Val, acc: Val) -> Val {
    if (i >= end) {
        cons(pos, acc)
    } else {
        let j = xa_air_m4b_tmpl_tok_end(s, i, end);
        let c = al_at(s, i);
        if (c == 64) {
            if (al_wrap((j - i)) == 3) {
                let label = xa_air_m4b_tmpl_label(al_at(sub, 1), xa_air_m4b_tmpl_idx(lut, s, al_wrap((i + 1))), labels);
                let next = al_wrap((pos + 4));
                xa_air_m4b_tmpl_code(lut, s, al_wrap((j + 1)), end, sub, next, labels, cons(cons(label, next), acc))
            } else {
                xa_air_m4b_tmpl_corrupt()
            }
        } else if (c == 35) {
            if (al_wrap((j - i)) == 3) {
                let piece = al_at(al_at(sub, 2), xa_air_m4b_tmpl_idx(lut, s, al_wrap((i + 1))));
                xa_air_m4b_tmpl_code(lut, s, al_wrap((j + 1)), end, sub, al_wrap((pos + head(piece))), labels, xa_rev_prepend(tail(piece), acc))
            } else {
                xa_air_m4b_tmpl_corrupt()
            }
        } else {
            xa_air_m4b_tmpl_code(lut, s, al_wrap((j + 1)), end, sub, al_wrap((pos + xa_air_m4b_tmpl_run_len(i, j))), labels, xa_air_m4b_tmpl_run(lut, s, i, j, acc))
        }
    }
}

/// Link the record packed in `start` into a runtime worker's chunk, with the same stream, labels, definitions,
/// interned strings, quotes, static data and label-id counter as live emission of the routine. The low 4 bits of
/// `start` select the shard sub-index and the rest is the record's byte offset in it. Returns (mod sst sdefs bclos).
pub fn xa_air_m4b_tmpl_link(index: Val, start: Val, mod_: Val, sst: Val, sdefs: Val) -> Val {
    let sub = al_at(al_at(index, 0), (start & 15));
    let s = al_at(sub, 0);
    let dict_2 = al_at(sub, 1);
    let lut = al_at(index, 4);
    let off = (start >> 4);
    let end = string_find(s, "\n", off);
    let h = al_wrap((off + 3));
    let hend = xa_air_m4b_tmpl_tok_end(s, h, end);
    let kind = al_at(s, h);
    let ev = xa_air_m4b_tmpl_events(lut, s, xa_air_m4b_tmpl_skip_deps(s, al_wrap((hend + 1)), end), end, dict_2, 1, mod_, None);
    let labels = nth(2, ev);
    let bc = xa_air_m4b_tmpl_bclos(lut, s, head(ev), end, dict_2, None);
    let sst1 = xa_air_m4b_tmpl_align_ak(sst, (if (kind == 66) { 32 } else { (if (kind == 65) { 16 } else { (if (kind == 85) { 0 } else { xa_air_m4b_tmpl_corrupt() }) }) }), mod_);
    let pos = head(sst1);
    let df = xa_air_m4b_tmpl_defs(lut, s, head(bc), end, dict_2, labels, pos, nth(1, sst1), sdefs);
    let dt = xa_air_m4b_tmpl_data(lut, s, head(df), end, dict_2, labels, nth(1, ev));
    let code = xa_air_m4b_tmpl_code(lut, s, head(dt), end, sub, pos, labels, nth(2, sst1));
    let m1 = tail(dt);
    let gap = al_wrap((xa_air_m4b_tmpl_num(s, al_wrap((h + 1)), hend) - nth(3, ev)));
    if (gap < 0) {
        xa_air_m4b_tmpl_corrupt()
    } else {
        vec![
            xa_air_m4b_cmod_set_id(m1, al_wrap((xa_cmod_xcmid(m1) + gap))),
            vec![head(code), nth(1, df), tail(code)],
            nth(2, df),
            tail(bc)
        ]
    }
}

/// Return every generated shard table in the order the packed record starts number them: one shard per portable
/// runtime source module, so a regeneration rewrites only the shards whose routines changed.
pub fn xa_air_m4b_tmpl_texts() -> Val {
    vec![
        xa_air_m4b_tmpl_text_core(),
        xa_air_m4b_tmpl_text_num(),
        xa_air_m4b_tmpl_text_data(),
        xa_air_m4b_tmpl_text_sys(),
        xa_air_m4b_tmpl_text_sb(),
        xa_air_m4b_tmpl_text_par(),
        xa_air_m4b_tmpl_text_pal()
    ]
}

/// Test whether any shard still holds a table, so a stubbed (all-empty) build lowers every routine live.
pub fn xa_air_m4b_tmpl_any_text_p(texts: Val) -> Val {
    if texts.is_none() {
        None
    } else if (head(texts).len() > 0) {
        true
    } else {
        xa_air_m4b_tmpl_any_text_p(tail(texts))
    }
}

/// Test whether an air-m4b compile can link preassembled records instead of lowering the whole runtime.
pub fn xa_air_m4b_tmpl_have_p() -> Val {
    xa_air_m4b_tmpl_any_text_p(xa_air_m4b_tmpl_texts())
}

/// An xa-jit-call reference by itself does not make a standalone ELF a JIT host. It checks the
/// immutable export table for xa-jit-compile BEFORE building or consuming the runtime symbol table.
/// Keep the builtin itself (and its diagnostic) via normal reachability. Any compiler hook or other
/// JIT/sandbox capability still takes the full-runtime path.
pub fn xa_air_m4b_full_runtime_ref_p(ref_: Val) -> Val {
    if al_truthy(&(xa_air_rt_jit_ref_p(ref_))) {
        ((!(ref_ == "rt_b_xa_jit_call")) && (!(ref_ == "rt_clo_xa_jit_call")))
    } else {
        None
    }
}

/// Detect runtime references that require the reflective export table, not just a JIT-related name.
pub fn xa_air_m4b_any_full_runtime_ref_p(refs: Val) -> Val {
    if refs.is_none() {
        None
    } else if al_truthy(&(xa_air_m4b_full_runtime_ref_p(head(refs)))) {
        true
    } else {
        xa_air_m4b_any_full_runtime_ref_p(tail(refs))
    }
}

/// Use the same policy in unfused AIR-L compiles, retaining the full set for embedded compiler hooks.
pub fn xa_air_m4b_mod_uses_jit_p(lmod: Val, bclos: Val) -> Val {
    al_or(
        xa_air_rt_any_jit_fn_p(xa_air_mod_funcs(lmod)),
        || al_or(
            xa_air_m4b_any_full_runtime_ref_p(xa_air_rt_shake_scan_mod_fns(xa_air_mod_funcs(lmod), None)),
            || xa_air_m4b_any_full_runtime_ref_p(bclos)
        )
    )
}

/// Preserve the no-compiler --jit-aln diagnostic for a binary that refers to xa-jit-call but cannot host JIT.
/// A plain call cannot launch an isolated worker; the actual isolated builtin roots its worker separately.
pub fn xa_air_m4b_unbacked_jit_roots(refs: Val, bclos: Val, roots: Val, compact_p: Val) -> Val {
    if (al_truthy(&(xa_air_rt_m4b_str_in_p("rt_b_xa_jit_call", refs))) ||
        al_truthy(&(xa_air_rt_m4b_str_in_p("rt_clo_xa_jit_call", bclos)))) {
        cons(
            "rt_w2s_jit_cli_exec",
            (if al_truthy(&(compact_p)) { roots } else { cons("rt_w2s_jit_cli_cleanup", roots) })
        )
    } else {
        roots
    }
}

