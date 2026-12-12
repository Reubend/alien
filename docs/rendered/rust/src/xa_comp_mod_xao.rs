// [Alien pure view (rust) | 173 fns, 0 structs | 19 effectful]
// effects: sys-exec=1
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

/// Encode a 5-byte relative `jmp`/`call` in an XAO `.text` stream, emitting a 32-bit relocation when `lbl` is external.
pub fn xa_xao_text_rel5(opc: Val, lbl: Val, pos: Val, rem: Val, tbl: Val, chs: Val, defs: Val, rels: Val) -> Val {
    if (!(al_truthy(&(xa_sb_has_p(lbl, tbl))))) {
        xa_xao_text_loop(rem, (pos + 5), tbl, cons(xa_pk1_u32(opc, 0), chs), defs, cons(cons((pos + 1), lbl), rels))
    } else {
        xa_xao_text_loop(rem, (pos + 5), tbl, xa_enc_rel5_raw(opc, lbl, pos, tbl, chs), defs, rels)
    }
}

/// Encode a 6-byte conditional `jcc` in an XAO `.text` stream, deferring unresolved external labels to relocations.
pub fn xa_xao_text_jcc(cc: Val, lbl: Val, pos: Val, rem: Val, tbl: Val, chs: Val, defs: Val, rels: Val) -> Val {
    if (!(al_truthy(&(xa_sb_has_p(lbl, tbl))))) {
        xa_xao_text_jcc_ext(cc, lbl, pos, rem, tbl, chs, defs, rels)
    } else {
        xa_xao_text_loop(rem, (pos + 6), tbl, xa_enc_jcc_raw(cc, lbl, pos, tbl, chs), defs, rels)
    }
}

/// Emit a placeholder 6-byte `jcc rel32` instruction with an external `TEXT_REL32` relocation entry.
pub fn xa_xao_text_jcc_ext(cc: Val, lbl: Val, pos: Val, rem: Val, tbl: Val, chs: Val, defs: Val, rels: Val) -> Val {
    let ccnum = xa_cc_code(cc);
    let opc2 = (128 + ccnum);
    let pk = xa_pk2_u32(15, opc2, 0);
    xa_xao_text_loop(rem, (pos + 6), tbl, cons(pk, chs), defs, cons(cons((pos + 2), lbl), rels))
}

/// Encode a 7-byte RIP-relative `lea`/`mov` in an XAO `.text` stream, emitting a relocation when `lbl` is external.
pub fn xa_xao_text_ripop(opc: Val, r: Val, lbl: Val, pos: Val, rem: Val, tbl: Val, chs: Val, defs: Val, rels: Val) -> Val {
    if (!(al_truthy(&(xa_sb_has_p(lbl, tbl))))) {
        xa_xao_text_ripop_ext(opc, r, lbl, pos, rem, tbl, chs, defs, rels)
    } else {
        xa_xao_text_loop(rem, (pos + 7), tbl, xa_enc_ripop_raw(opc, r, lbl, pos, tbl, chs), defs, rels)
    }
}

/// Emit a placeholder 7-byte RIP-relative instruction with an external `TEXT_REL32` relocation entry.
pub fn xa_xao_text_ripop_ext(opc: Val, r: Val, lbl: Val, pos: Val, rem: Val, tbl: Val, chs: Val, defs: Val, rels: Val) -> Val {
    let rex = xa_rex(1, xa_reg_hi(r), 0, 0);
    let mrm = xa_modrm(0, xa_reg_lo(r), 5);
    let pk = xa_pk3_u32(rex, opc, mrm, 0);
    xa_xao_text_loop(rem, (pos + 7), tbl, cons(pk, chs), defs, cons(cons((pos + 3), lbl), rels))
}

/// Encode an 8/9-byte RIP-relative `movdqu` (op 180) in XAO `.text`, emitting a relocation when `lbl` is external.
pub fn xa_xao_text_movdqu_xrip(xmm: Val, lbl: Val, pos: Val, rem: Val, tbl: Val, chs: Val, defs: Val, rels: Val) -> Val {
    let sz = (if (xa_reg_hi(xa_chk_reg16(xmm, "movdqu-xrip")) == 1) { 9 } else { 8 });
    if (!(al_truthy(&(xa_sb_has_p(lbl, tbl))))) {
        xa_xao_text_loop(rem, (pos + sz), tbl, xa_enc_movdqu_xrip_ext(xmm, chs), defs, cons(cons((pos + (sz - 4)), lbl), rels))
    } else {
        xa_xao_text_loop(rem, (pos + sz), tbl, xa_enc_movdqu_xrip_raw(xmm, lbl, pos, tbl, chs), defs, rels)
    }
}

/// Assemble relaxed code IR into an XAO `.text` chunk list, recording local symbol definitions and external 32-bit relocations.
pub fn xa_xao_text_loop(insts: Val, pos: Val, tbl: Val, chs: Val, defs: Val, rels: Val) -> Val {
    if insts.is_none() {
        vec![pos, reverse(chs), reverse(defs), reverse(rels)]
    } else {
        let ins = head(insts);
        let rem = tail(insts);
        let op = head(ins);
        if (op == 0) {
            xa_xao_text_lbl(nth(1, ins), pos, rem, tbl, chs, defs, rels)
        } else if (op == 7) {
            xa_xao_text_rel5(233, nth(1, ins), pos, rem, tbl, chs, defs, rels)
        } else if (op == 9) {
            xa_xao_text_rel5(232, nth(1, ins), pos, rem, tbl, chs, defs, rels)
        } else if (op == 5) {
            xa_xao_text_jcc(nth(1, ins), nth(2, ins), pos, rem, tbl, chs, defs, rels)
        } else if (op == 15) {
            xa_xao_text_ripop(141, nth(1, ins), nth(2, ins), pos, rem, tbl, chs, defs, rels)
        } else if (op == 16) {
            xa_xao_text_ripop(139, nth(1, ins), nth(2, ins), pos, rem, tbl, chs, defs, rels)
        } else if (op == 17) {
            xa_xao_text_ripop(137, nth(2, ins), nth(1, ins), pos, rem, tbl, chs, defs, rels)
        } else if (op == 180) {
            xa_xao_text_movdqu_xrip(nth(1, ins), nth(2, ins), pos, rem, tbl, chs, defs, rels)
        } else {
            let sz = xa_inst_size(ins, pos);
            let nchs = xa_enc_inst_raw(ins, pos, tbl, chs);
            xa_xao_text_loop(rem, (pos + sz), tbl, nchs, defs, rels)
        }
    }
}

/// Record a string-named label's `.text` byte offset into the XAO symbol-definition list.
pub fn xa_xao_text_lbl(lbl: Val, pos: Val, rem: Val, tbl: Val, chs: Val, defs: Val, rels: Val) -> Val {
    if stringp(lbl) {
        xa_xao_text_loop(rem, pos, tbl, chs, cons(cons(lbl, pos), defs), rels)
    } else {
        xa_xao_text_loop(rem, pos, tbl, chs, defs, rels)
    }
}

/// Relax code IR at offset 0 and encode it into XAO `.text` chunks, definitions, and relocations.
pub fn xa_xao_enc_text_chs(codeinsts: Val) -> Val {
    let rel = xa_relax_code_chunk(codeinsts, 0, 0, None);
    let tbl = nth(1, rel);
    let rcode = nth(2, rel);
    xa_xao_text_loop(rcode, 0, tbl, None, None, None)
}

/// Encode XAO `.text` IR into `(length hex-string defs rels)` for text-format `XAO1` objects.
pub fn xa_xao_enc_text(codeinsts: Val) -> Val {
    let r = xa_xao_enc_text_chs(codeinsts);
    vec![nth(0, r), xa_chunks_to_hex_loop(nth(1, r), None), nth(2, r), nth(3, r)]
}

/// Encode XAO `.text` IR into `(length raw-bytes defs rels)` for binary-format `XAO7` objects.
pub fn xa_xao_enc_text_bin(codeinsts: Val) -> Val {
    let r = xa_xao_enc_text_chs(codeinsts);
    vec![nth(0, r), xa_chunks_to_bytes(nth(1, r)), nth(2, r), nth(3, r)]
}

/// Assemble normalized data IR into XAO section chunks, recording label definitions and 64-bit pointer relocations.
pub fn xa_xao_data_loop(insts: Val, pos: Val, chs: Val, defs: Val, rels: Val) -> Val {
    if insts.is_none() {
        vec![pos, reverse(chs), reverse(defs), reverse(rels)]
    } else {
        let ins = head(insts);
        let rem = tail(insts);
        let op = head(ins);
        if (op == 0) {
            xa_xao_data_lbl(nth(1, ins), pos, rem, chs, defs, rels)
        } else if (op == 47) {
            xa_xao_data_loop(rem, (pos + 8), cons(-8, chs), defs, cons(cons(pos, nth(1, ins)), rels))
        } else {
            let sz = xa_inst_size(ins, pos);
            let nchs = xa_enc_inst_raw(ins, pos, None, chs);
            xa_xao_data_loop(rem, (pos + sz), nchs, defs, rels)
        }
    }
}

/// Record a string-named label's data-section byte offset into the XAO symbol-definition list.
pub fn xa_xao_data_lbl(lbl: Val, pos: Val, rem: Val, chs: Val, defs: Val, rels: Val) -> Val {
    if stringp(lbl) {
        xa_xao_data_loop(rem, pos, chs, cons(cons(lbl, pos), defs), rels)
    } else {
        xa_xao_data_loop(rem, pos, chs, defs, rels)
    }
}

/// Normalize data IR and encode it into XAO data chunks, definitions, and 64-bit relocations.
pub fn xa_xao_enc_data_chs(datainsts: Val) -> Val {
    let dnorm = xa_norm_insts(datainsts);
    xa_xao_data_loop(dnorm, 0, None, None, None)
}

/// Encode XAO data IR into `(length hex-string defs rels)` for text-format `XAO1` objects.
pub fn xa_xao_enc_data(datainsts: Val) -> Val {
    let r = xa_xao_enc_data_chs(datainsts);
    vec![nth(0, r), xa_chunks_to_hex_loop(nth(1, r), None), nth(2, r), nth(3, r)]
}

/// Encode XAO data IR into `(length raw-bytes defs rels)` for binary-format `XAO7` objects.
pub fn xa_xao_enc_data_bin(datainsts: Val) -> Val {
    let r = xa_xao_enc_data_chs(datainsts);
    vec![nth(0, r), xa_chunks_to_bytes(nth(1, r)), nth(2, r), nth(3, r)]
}

/// XAO1 names are whitespace-delimited tokens: escape backslash, space, tab, LF, CR as \\ \s \t \n \r and the empty name as \e
/// (tools/xa_xao_linker.aln xal-unesc-slice reverses it). Names without those characters are emitted unchanged.
pub fn xa_xao_esc_rep(c: Val) -> Val {
    if (c == 92) {
        "\\\\"
    } else if (c == 32) {
        "\\s"
    } else if (c == 9) {
        "\\t"
    } else if (c == 10) {
        "\\n"
    } else if (c == 13) {
        "\\r"
    } else {
        None
    }
}

/// Iteratively escape whitespace/backslash characters in an XAO1 symbol token.
pub fn xa_xao_esc_loop(s: Val, i: Val, n: Val, start: Val, acc: Val) -> Val {
    if (i >= n) {
        xa_join_rev(cons((&s[start..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc))
    } else {
        let r = xa_xao_esc_rep(al_at(s, i));
        if r.is_none() {
            xa_xao_esc_loop(s, (i + 1), n, start, acc)
        } else {
            xa_xao_esc_loop(s, (i + 1), n, (i + 1), cons(r, cons((&s[start..i] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc)))
        }
    }
}

/// Escape a symbol name for whitespace-delimited `XAO1` records (encoding empty strings as `\e`).
pub fn xa_xao_esc(s: Val) -> Val {
    if (s.len() == 0) {
        "\\e"
    } else {
        xa_xao_esc_loop(s, 0, s.len(), 0, None)
    }
}

/// Format `(sym . offset)` section definitions as `TEXT_DEF`/`GDATA_DEF`/`MDATA_DEF`/`CDATA_DEF` XAO1 lines.
pub fn xa_xao_fmt_defs(tag: Val, defs: Val, acc: Val) -> Val {
    if defs.is_none() {
        acc
    } else {
        let d = head(defs);
        let ln = xa_cat5(tag, " ", xa_xao_esc(head(d)), " ", concat(tail(d).to_string(), "\n"));
        xa_xao_fmt_defs(tag, tail(defs), cons(ln, acc))
    }
}

/// Format `(offset . sym)` relocations as `TEXT_REL32` or `CDATA_REL64` XAO1 lines.
pub fn xa_xao_fmt_rels(tag: Val, rels: Val, acc: Val) -> Val {
    if rels.is_none() {
        acc
    } else {
        let r = head(rels);
        let ln = xa_cat5(tag, " ", head(r).to_string(), " ", concat(xa_xao_esc(tail(r)), "\n"));
        xa_xao_fmt_rels(tag, tail(rels), cons(ln, acc))
    }
}

/// Format module exports as `EXPORT <name> <clbl> <elbl> <arity>` XAO1 lines.
pub fn xa_xao_fmt_exports(names: Val, mod_: Val, acc: Val) -> Val {
    if names.is_none() {
        acc
    } else {
        let fname = head(names);
        let frec = tail(xa_sb_get(fname, xa_cmod_xcmfuns(mod_)));
        let fid = head(frec);
        let arity = nth(1, frec);
        let clbl = xa_clo_lbl_of(fid, fname, mod_);
        let elbl = xa_obj_sym("xen_", fid, mod_);
        let p1 = xa_cat4("EXPORT ", xa_xao_esc(fname), " ", xa_xao_esc(clbl));
        let p2 = xa_cat5(" ", xa_xao_esc(elbl), " ", arity.to_string(), "\n");
        xa_xao_fmt_exports(tail(names), mod_, cons(concat(p1, p2), acc))
    }
}

/// Extract the byte offset of the synthetic `xbt_end` boundary label from `tdefs` and strip it from exported defs.
pub fn xa_xao_extract_user_text_end(defs: Val, lbl: Val, acc: Val) -> Val {
    if defs.is_none() {
        cons(None, reverse(acc))
    } else {
        let d = head(defs);
        if (head(d) == lbl) {
            cons(tail(d), xa_rev_prepend(acc, tail(defs)))
        } else {
            xa_xao_extract_user_text_end(tail(defs), lbl, cons(d, acc))
        }
    }
}

/// Format `BTBL <clbl> <elbl>` XAO1 lines for every module function (public and private `def-`).
pub fn xa_xao_fmt_btbl_funs(names: Val, mod_: Val, acc: Val) -> Val {
    if names.is_none() {
        acc
    } else {
        let fname = head(names);
        let frec = tail(xa_sb_get(fname, xa_cmod_xcmfuns(mod_)));
        let fid = head(frec);
        let clbl = xa_clo_lbl_of(fid, fname, mod_);
        let elbl = xa_obj_sym("xen_", fid, mod_);
        let ln = xa_cat5("BTBL ", xa_xao_esc(clbl), " ", xa_xao_esc(elbl), "\n");
        xa_xao_fmt_btbl_funs(tail(names), mod_, cons(ln, acc))
    }
}

/// Format `BTBL <clbl> <elbl>` XAO1 lines for lifted-lambda closure labels owned by module functions.
pub fn xa_xao_fmt_btbl_lams(items: Val, mod_: Val, acc: Val) -> Val {
    if items.is_none() {
        acc
    } else {
        let it = head(items);
        if (pairp(it) && (head(it) == 0) && pairp(tail(it)) && stringp(nth(1, it))) {
            let clbl = nth(1, it);
            let fid = xa_parse_lam_btbl_fid(clbl, xa_cmod_xcmobjpfx(mod_));
            if fid.is_none() {
                xa_xao_fmt_btbl_lams(tail(items), mod_, acc)
            } else {
                let elbl = xa_obj_sym("xen_", fid, mod_);
                let ln = xa_cat5("BTBL ", xa_xao_esc(clbl), " ", xa_xao_esc(elbl), "\n");
                xa_xao_fmt_btbl_lams(tail(items), mod_, cons(ln, acc))
            }
        } else {
            xa_xao_fmt_btbl_lams(tail(items), mod_, acc)
        }
    }
}

/// Conditionally format a `USER_TEXT_END <off>` XAO1 directive when a non-user tail boundary is recorded.
pub fn xa_xao_fmt_user_text_end(ute: Val, acc: Val) -> Val {
    if ute.is_none() {
        acc
    } else {
        cons(xa_cat3("USER_TEXT_END ", ute.to_string(), "\n"), acc)
    }
}

/// Pack a function's per-parameter uniqueness flags into a 60-bit fixnum bitmask for cross-module XAO metadata. Only
/// `!` slots (base strings) count: a `(bor . base)` borrow slot is published by `xa-bor-mask` instead.
pub fn xa_xao_pu_mask(pu: Val, idx: Val, acc: Val) -> Val {
    if pu.is_none() {
        acc
    } else {
        let nacc = (if ((idx < 60) && stringp(head(pu))) { (acc | al_wrap((1 << (idx & 63)))) } else { acc });
        xa_xao_pu_mask(tail(pu), (idx + 1), nacc)
    }
}

/// Emit `UNIQ_EXPORT` XAO1 lines advertising exported functions that require unique (`!`) parameters.
pub fn xa_xao_fmt_uniq_exports(names: Val, utbl: Val, acc: Val) -> Val {
    if names.is_none() {
        acc
    } else {
        let fname = head(names);
        let uhit = if utbl.is_none() {
            None
        } else {
            {
                let h1 = xa_sb_get(fname, utbl);
                if h1.is_none() {
                    xa_sb_get(string_downcase(fname), utbl)
                } else {
                    h1
                }
            }
        };
        if (uhit.is_none() || tail(uhit).is_none()) {
            xa_xao_fmt_uniq_exports(tail(names), utbl, acc)
        } else {
            let umask = xa_xao_pu_mask(head(tail(uhit)), 0, 0);
            if (umask > 0) {
                let ln = xa_cat5("UNIQ_EXPORT ", xa_xao_esc(string_downcase(fname)), " ", umask.to_string(), "\n");
                xa_xao_fmt_uniq_exports(tail(names), utbl, cons(ln, acc))
            } else {
                xa_xao_fmt_uniq_exports(tail(names), utbl, acc)
            }
        }
    }
}

/// Insertion-sort helper placing a `(key . val)` pair in lexicographical key order.
pub fn xa_xao_ins_pair_loop<V>(p: (String, V), xs: XaCompStrAlist<V>, revpfx: XaCompStrAlist<V>) -> XaCompStrAlist<V> {
    if (xs.is_none() || (xa_str_cmp(p.0, head(head(xs))) <= 0)) {
        xa_rev_prepend(revpfx, cons(p, xs))
    } else {
        xa_xao_ins_pair_loop(p, tail(xs), cons(head(xs), revpfx))
    }
}

/// Sort `(key . val)` pairs deterministically by key name so XAO metadata output is reproducible.
pub fn xa_xao_sort_pairs<V>(xs: XaCompStrAlist<V>, acc: XaCompStrAlist<V>) -> XaCompStrAlist<V> {
    if xs.is_none() {
        acc
    } else {
        xa_xao_sort_pairs(tail(xs), xa_xao_ins_pair_loop(head(xs), acc, None))
    }
}

/// Collect `?xu <name>` cross-module checked uniqueness masks stored in the module's globals map.
pub fn xa_xao_collect_checked_uniq(ks: Val, globs: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        let k = head(ks);
        if ((k.len() >= 6) &&
            ((&k[0..5] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == " ?xu ")) {
            let vhit = xa_sb_get(k, globs);
            let umask = (if vhit.is_none() { 0 } else { tail(vhit) });
            if (numberp(umask) && (umask > 0)) {
                xa_xao_collect_checked_uniq(tail(ks), globs, cons(
                    cons((&k[5..k.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */), umask),
                    acc
                ))
            } else {
                xa_xao_collect_checked_uniq(tail(ks), globs, acc)
            }
        } else {
            xa_xao_collect_checked_uniq(tail(ks), globs, acc)
        }
    }
}

/// Format sorted `(name . umask)` entries as `UNIQ_CHECKED` XAO1 lines.
pub fn xa_xao_emit_uniq_checked(pairs: Val, acc: Val) -> Val {
    if pairs.is_none() {
        acc
    } else {
        let p = head(pairs);
        let ln = xa_cat5("UNIQ_CHECKED ", xa_xao_esc(head(p)), " ", tail(p).to_string(), "\n");
        xa_xao_emit_uniq_checked(tail(pairs), cons(ln, acc))
    }
}

/// Emit all `UNIQ_CHECKED` XAO1 lines recording caller-verified unique-parameter masks for externs.
pub fn xa_xao_fmt_uniq_checked(mod_: Val, acc: Val) -> Val {
    let globs = xa_cmod_xcmglobs(mod_);
    if globs.is_none() {
        acc
    } else {
        let pairs = xa_xao_collect_checked_uniq(map_keys(globs), globs, None);
        if pairs.is_none() {
            acc
        } else {
            xa_xao_emit_uniq_checked(xa_xao_sort_pairs(pairs, None), acc)
        }
    }
}

/// Emit `CAP_EXPORT` XAO1 lines recording each exported function's required capability bitmask.
pub fn xa_xao_fmt_cap_exports(names: Val, mod_: Val, acc: Val) -> Val {
    if names.is_none() {
        acc
    } else {
        let fname = head(names);
        let low = string_downcase(fname);
        let globs = xa_cmod_xcmglobs(mod_);
        let xhit = (if globs.is_none() { None } else { xa_sb_get(concat(" ?xf ", low), globs) });
        let xmask = (if xhit.is_none() { 0 } else { tail(xhit) });
        let fchit = xa_sb_get(fname, xa_cmod_fncaps(mod_));
        let dcaps = (if (fchit.is_none() || tail(fchit).is_none()) { None } else { head(tail(fchit)) });
        let cmask = (xmask | xa_caps_to_mask(dcaps));
        if (cmask > 0) {
            let ln = xa_cat5("CAP_EXPORT ", xa_xao_esc(low), " ", cmask.to_string(), "\n");
            xa_xao_fmt_cap_exports(tail(names), mod_, cons(ln, acc))
        } else {
            xa_xao_fmt_cap_exports(tail(names), mod_, acc)
        }
    }
}

/// Collect `?xc <name>` and `?xcok <name>` (setting bit 65536 for compiler-verified effect-poly/typed closure args) into a map.
pub fn xa_xao_collect_checked_caps_map(ks: Val, globs: Val, mp: Val) -> Val {
    if ks.is_none() {
        mp
    } else {
        let k = head(ks);
        if ((k.len() >= 6) &&
            ((&k[0..5] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == " ?xc ")) {
            let vhit = xa_sb_get(k, globs);
            let cmask = (if vhit.is_none() { 0 } else { tail(vhit) });
            if (numberp(cmask) && (cmask > 0)) {
                let nm = (&k[5..k.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
                let prev = mp.get(nm);
                let nv = (if prev.is_none() { cmask } else { (prev | cmask) });
                xa_xao_collect_checked_caps_map(tail(ks), globs, map_put(mp, nm, nv))
            } else {
                xa_xao_collect_checked_caps_map(tail(ks), globs, mp)
            }
        } else if ((k.len() >= 8) &&
            ((&k[0..7] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == " ?xcok ")) {
            let vhit = xa_sb_get(k, globs);
            let cmask = (if vhit.is_none() { 0 } else { tail(vhit) });
            if (numberp(cmask) && (cmask > 0)) {
                let nm = (&k[7..k.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
                let prev = mp.get(nm);
                let nv = (65536 | (if prev.is_none() { cmask } else { (prev | cmask) }));
                xa_xao_collect_checked_caps_map(tail(ks), globs, map_put(mp, nm, nv))
            } else {
                xa_xao_collect_checked_caps_map(tail(ks), globs, mp)
            }
        } else {
            xa_xao_collect_checked_caps_map(tail(ks), globs, mp)
        }
    }
}

/// Convert a checked-cap map back into `(name . mask)` pairs for `XAO1` serialization.
pub fn xa_xao_map_to_pairs(ks: Val, mp: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        let k = head(ks);
        xa_xao_map_to_pairs(tail(ks), mp, cons(cons(k, mp.get(k)), acc))
    }
}

/// Collect `?xc <name>` and `?xcok <name>` cross-module capability masks into `(name . mask)` pairs.
pub fn xa_xao_collect_checked_caps(ks: Val, globs: Val, acc: Val) -> Val {
    let mp = xa_xao_collect_checked_caps_map(ks, globs, HashMap::new());
    xa_xao_map_to_pairs(map_keys(mp), mp, acc)
}

/// Format sorted `(name . cmask)` entries as `CAP_CHECKED` XAO1 lines.
pub fn xa_xao_emit_cap_checked(pairs: Val, acc: Val) -> Val {
    if pairs.is_none() {
        acc
    } else {
        let p = head(pairs);
        let ln = xa_cat5("CAP_CHECKED ", xa_xao_esc(head(p)), " ", tail(p).to_string(), "\n");
        xa_xao_emit_cap_checked(tail(pairs), cons(ln, acc))
    }
}

/// Emit all `CAP_CHECKED` XAO1 lines recording capability requirements assumed for external callees.
pub fn xa_xao_fmt_cap_checked(mod_: Val, acc: Val) -> Val {
    let globs = xa_cmod_xcmglobs(mod_);
    if globs.is_none() {
        acc
    } else {
        let pairs = xa_xao_collect_checked_caps(map_keys(globs), globs, None);
        if pairs.is_none() {
            acc
        } else {
            xa_xao_emit_cap_checked(xa_xao_sort_pairs(pairs, None), acc)
        }
    }
}

/// Conditionally emit a boolean XAO1 header flag line (`EFF_ESCAPE` / `PURE_IND_CALL`) when marked in globals.
pub fn xa_xao_fmt_glob_flag(mod_: Val, key: Val, line: Val, acc: Val) -> Val {
    let globs = xa_cmod_xcmglobs(mod_);
    let hit = (if globs.is_none() { None } else { xa_sb_get(key, globs) });
    if ((!hit.is_none()) && (tail(hit) == 1)) {
        cons(line, acc)
    } else {
        acc
    }
}

/// Serialize x86-64 compiled text, data, relocations, exports, backtrace table, uniqueness, and capability metadata into `XAO1`.
pub fn xa_xao_format(objid: Val, initsym: Val, tres: Val, gres: Val, mres: Val, cres: Val, expnames: Val, mod_: Val, user_text_end: Val) -> Val {
    let a0 = cons(xa_cat3("XAO1 ", objid, "\n"), None);
    let a1 = cons(xa_cat3("INIT ", initsym, "\n"), a0);
    let a2 = cons(xa_cat3("TEXT_LEN ", head(tres).to_string(), "\n"), a1);
    let a3 = cons(xa_cat3("TEXT_HEX ", nth(1, tres), "\n"), a2);
    let a4 = xa_xao_fmt_defs("TEXT_DEF", nth(2, tres), a3);
    let a5 = xa_xao_fmt_rels("TEXT_REL32", nth(3, tres), a4);
    let a6 = cons(xa_cat3("GDATA_LEN ", head(gres).to_string(), "\n"), a5);
    let a7 = cons(xa_cat3("GDATA_HEX ", nth(1, gres), "\n"), a6);
    let a8 = xa_xao_fmt_defs("GDATA_DEF", nth(2, gres), a7);
    let a8b = cons(xa_cat3("MDATA_LEN ", head(mres).to_string(), "\n"), a8);
    let a8c = cons(xa_cat3("MDATA_HEX ", nth(1, mres), "\n"), a8b);
    let a8d = xa_xao_fmt_defs("MDATA_DEF", nth(2, mres), a8c);
    let a9 = cons(xa_cat3("CDATA_LEN ", head(cres).to_string(), "\n"), a8d);
    let a10 = cons(xa_cat3("CDATA_HEX ", nth(1, cres), "\n"), a9);
    let a11 = xa_xao_fmt_defs("CDATA_DEF", nth(2, cres), a10);
    let a12 = xa_xao_fmt_rels("CDATA_REL64", nth(3, cres), a11);
    let a13 = xa_xao_fmt_exports(expnames, mod_, a12);
    let a13b = xa_xao_fmt_btbl_funs(xa_cmod_xcmfunord(mod_), mod_, a13);
    let a13c = xa_xao_fmt_btbl_lams(xa_cmod_xcmdata(mod_), mod_, a13b);
    let a13d = xa_xao_fmt_user_text_end(user_text_end, a13c);
    let pubs = xa_shake_collect_pub(xa_cmod_xcmfunord(mod_), xa_cmod_xcmlocals(mod_), None);
    let __th_1 = a13d;
    let __th_2 = xa_xao_fmt_uniq_exports(pubs, xa_cmod_utbl(mod_), __th_1);
    let __th_3 = xa_xao_fmt_uniq_checked(mod_, __th_2);
    let __th_4 = xa_bor_fmt_xao(pubs, mod_, __th_3);
    let __th_5 = xa_trmp_fmt_cap_gid(pubs, mod_, objid, __th_4);
    let __th_6 = xa_xao_fmt_cap_checked(mod_, __th_5);
    let __th_7 = xa_xao_fmt_glob_flag(mod_, " ?xe ", "EFF_ESCAPE 1\n", __th_6);
    let __th_8 = xa_xao_fmt_glob_flag(mod_, " ?xi ", "PURE_IND_CALL 1\n", __th_7);
    let __th_9 = cons("END\n", __th_8);
    xa_join_rev(__th_9)
}

/// Embedded-stdlib functions that compiler-generated code calls although the unit's source need not name them, so
/// `alien-link`'s reference scan cannot list them as externs, as `(name . arity)` for a unit whose function table is
/// `funs`: the variadic `apply` proper-list guard, and, when the unit defines the refined-container `pvec` loop, the
/// private `pvec` readers that loop calls (`xa-ref-ctr-helper`).
pub fn xa_xao_gen_std_refs(funs: Val) -> Val {
    let plp = vec![cons("xa-std-proper-list-p", 1)];
    if (xa_sb_get("__xa_ref_all_pvec_l", funs)).is_none() {
        plp
    } else {
        cons(cons("xa-pvec-len", 1), cons(cons("xa-pvec-ref", 2), plp))
    }
}

/// Seeds each generated stdlib callee of `refs` (`xa-xao-gen-std-refs`) that the module neither defines nor already
/// imports as an extern.
pub fn xa_xao_seed_gen_refs(refs: Val, mod_: Val) -> Val {
    if refs.is_none() {
        mod_
    } else if (!((xa_sb_get(head(head(refs)), xa_cmod_xcmfuns(mod_))).is_none())) {
        xa_xao_seed_gen_refs(tail(refs), mod_)
    } else {
        xa_xao_seed_gen_refs(tail(refs), xa_xao_seed_externs(vec![head(refs)], mod_))
    }
}

/// `extalist` with each generated stdlib callee of `refs` that `local-set` does not define added in front.
pub fn xa_xao_gen_ref_externs(refs: Val, local_set: Val, extalist: Val) -> Val {
    if refs.is_none() {
        extalist
    } else if (!((xa_sb_get(head(head(refs)), local_set)).is_none())) {
        xa_xao_gen_ref_externs(tail(refs), local_set, extalist)
    } else {
        xa_xao_gen_ref_externs(tail(refs), local_set, cons(head(refs), extalist))
    }
}

/// Pre-populate the module's function and metadata tables with external sibling-module symbols, arities, uniqueness, and cap masks.
/// An extern value is `ar`, `(ar . umask)`, `(ar umask . cmask)` or (Wave-T18) `(ar umask cmask . bmask)`, whose borrow
/// mask is recorded under ` ?xb <name>` (cmask may then be 0).
pub fn xa_xao_seed_externs(extlist: Val, mod_: Val) -> Val {
    if extlist.is_none() {
        mod_
    } else {
        let ent = head(extlist);
        let sym_2 = head(ent);
        let raw = tail(ent);
        let ar = (if pairp(raw) { head(raw) } else { raw });
        let rest = (if pairp(raw) { tail(raw) } else { 0 });
        let umask = (if pairp(rest) { head(rest) } else { rest });
        let crest = (if pairp(rest) { tail(rest) } else { 0 });
        let cmask0 = (if pairp(crest) { head(crest) } else { crest });
        let cmask = (if numberp(cmask0) { cmask0 } else { 0 });
        let bmask0 = (if pairp(crest) { tail(crest) } else { 0 });
        let bmask = (if numberp(bmask0) { bmask0 } else { 0 });
        let nm = xa_xao_ext_name(sym_2);
        if (ar == -2) {
            panic!("{}", concat("Pure error: extern mutable globals are not supported: ", nm));
        } else {
            let rec = vec![0, ar, None, None];
            let nfuns = xa_sb_put(nm, rec, xa_cmod_xcmfuns(mod_));
            let nglobs0 = if ((ar > 0) && numberp(umask) && (umask > 0)) {
                xa_sb_put(concat(" ?xu ", nm), umask, xa_cmod_xcmglobs(mod_))
            } else {
                xa_cmod_xcmglobs(mod_)
            };
            let nglobs1 = xa_sb_put(concat(" ?xc ", nm), cmask, nglobs0);
            let nglobs = if ((ar > 0) && (bmask > 0)) {
                xa_sb_put(concat(" ?xb ", nm), bmask, nglobs1)
            } else {
                nglobs1
            };
            let mod2 = xa_cmod_upd(mod_, _funs, nfuns, _globs, nglobs);
            xa_xao_seed_externs(tail(extlist), mod2)
        }
    }
}

/// Normalize an external symbol or string name to lowercase for XAO extern table lookup.
pub fn xa_xao_ext_name(sym_2: Val) -> Val {
    if symbolp(sym_2) {
        string_downcase(sym_2.to_string())
    } else {
        string_downcase(sym_2)
    }
}

/// Emit `n` zero bytes using 8-byte, 4-byte, and 1-byte chunks for binary `XAO7` payloads.
pub fn xa_zero_bytes_loop(n: Val, acc: Val) -> Val {
    if (n <= 0) {
        acc
    } else if (n >= 8) {
        xa_zero_bytes_loop(al_wrap((n - 8)), cons(bytes_u64(0), acc))
    } else if (n >= 4) {
        xa_zero_bytes_loop(al_wrap((n - 4)), cons(bytes_u32(0), acc))
    } else {
        xa_zero_bytes_loop(al_wrap((n - 1)), cons(bytes_byte(0), acc))
    }
}

/// Unpack a little-endian packed machine-code integer word (`cnt` bytes) into raw byte chunks.
pub fn xa_pk_bytes_loop(val: Val, cnt: Val, acc: Val) -> Val {
    if (cnt <= 0) {
        acc
    } else if (cnt >= 4) {
        xa_pk_bytes_loop((val >> 32), al_wrap((cnt - 4)), cons(bytes_u32((val & 4294967295)), acc))
    } else {
        xa_pk_bytes_loop((val >> 8), al_wrap((cnt - 1)), cons(bytes_byte((val & 255)), acc))
    }
}

/// Unpack an XAO/template `#(pvec rvec)` chunk into raw byte chunks in reverse order.
// local
fn xa_pvec_chunk_bytes_loop(pvec: Val, plen: Val, rvec: Val, rlen: Val, pi: Val, ri: Val, acc: Val) -> Val {
    if (pi >= plen) {
        acc
    } else {
        let has_rel = ((ri < rlen) && (pi == al_vec_ref(rvec, ri)));
        let v = (if al_truthy(&(has_rel)) { al_vec_ref(rvec, al_wrap((ri + 1))) } else { al_vec_ref(pvec, pi) });
        let nri = (if al_truthy(&(has_rel)) { al_wrap((ri + 2)) } else { ri });
        let acc1 = (if (v < 0) { xa_zero_bytes_loop((0 - v), acc) } else { xa_pk_bytes_loop(v, (v >> 56), acc) });
        xa_pvec_chunk_bytes_loop(pvec, plen, rvec, rlen, al_wrap((pi + 1)), nri, acc1)
    }
}

/// Convert mixed string, XAO patch vector, negative zero-run, and packed-word assembler chunks into a flat raw byte string.
pub fn xa_chunks_to_bytes_loop(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        if acc.is_none() {
            ""
        } else {
            bytes_concat(reverse(acc))
        }
    } else {
        let ch = head(xs);
        if stringp(ch) {
            xa_chunks_to_bytes_loop(tail(xs), cons(ch, acc))
        } else if vecp(ch) {
            let pvec = al_at(ch, 0);
            let rvec = al_at(ch, 1);
            xa_chunks_to_bytes_loop(tail(xs), xa_pvec_chunk_bytes_loop(pvec, pvec.len(), rvec, rvec.len(), 0, 0, acc))
        } else if (ch < 0) {
            xa_chunks_to_bytes_loop(tail(xs), xa_zero_bytes_loop((0 - ch), acc))
        } else {
            let cnt = (ch >> 56);
            if (cnt == 4) {
                xa_chunks_to_bytes_loop(tail(xs), cons(bytes_u32((ch & 4294967295)), acc))
            } else {
                xa_chunks_to_bytes_loop(tail(xs), xa_pk_bytes_loop(ch, cnt, acc))
            }
        }
    }
}

/// Entry point materializing an assembler chunk list into a contiguous raw binary string.
pub fn xa_chunks_to_bytes(xs: Val) -> Val {
    xa_chunks_to_bytes_loop(xs, None)
}

/// Lexicographically compare two strings byte-by-byte up to `lim`.
pub fn xa_xao6_str_cmp_loop(a: Val, b: Val, i: Val, lim: Val) -> Val {
    if (i >= lim) {
        0
    } else {
        let ca = al_at(a, i);
        let cb = al_at(b, i);
        if (ca == cb) {
            xa_xao6_str_cmp_loop(a, b, al_wrap((i + 1)), lim)
        } else if (ca < cb) {
            -1
        } else {
            1
        }
    }
}

/// Strict lexicographical `<` predicate on strings for deterministic `XAO7` table sorting.
pub fn xa_xao6_str_lt_(a: Val, b: Val) -> Val {
    let la = a.len();
    let lb = b.len();
    let lim = (if (la < lb) { la } else { lb });
    let c = xa_xao6_str_cmp_loop(a, b, 0, lim);
    if (c == 0) {
        (la < lb)
    } else {
        (c < 0)
    }
}

/// Merge two sorted lists of strings in ascending lexicographical order.
pub fn xa_xao6_merge_str(a: XaCompStrList, b: XaCompStrList, acc: XaCompStrList) -> XaCompStrList {
    if a.is_none() {
        xa_rev_prepend(acc, b)
    } else if b.is_none() {
        xa_rev_prepend(acc, a)
    } else if al_truthy(&(xa_xao6_str_lt_(head(b), head(a)))) {
        xa_xao6_merge_str(a, tail(b), cons(head(b), acc))
    } else {
        xa_xao6_merge_str(tail(a), b, cons(head(a), acc))
    }
}

/// Perform one bottom-up natural merge-sort pass over sorted string runs.
pub fn xa_xao6_merge_str_pass(runs: Vec<XaCompStrList>, acc: Vec<XaCompStrList>) -> Vec<XaCompStrList> {
    if runs.is_none() {
        reverse(acc)
    } else if tail(runs).is_none() {
        reverse(cons(head(runs), acc))
    } else {
        xa_xao6_merge_str_pass(tail(tail(runs)), cons(xa_xao6_merge_str(head(runs), head(tail(runs)), None), acc))
    }
}

/// Partition a string list into ascending runs for bottom-up natural merge sort.
pub fn xa_xao6_runs_str(xs: XaCompStrList, cur_rev: XaCompStrList, runs: Vec<XaCompStrList>) -> Vec<XaCompStrList> {
    if xs.is_none() {
        reverse((if cur_rev.is_none() { runs } else { cons(reverse(cur_rev), runs) }))
    } else {
        let x = head(xs);
        if (cur_rev.is_none() || (!(al_truthy(&(xa_xao6_str_lt_(x, head(cur_rev))))))) {
            xa_xao6_runs_str(tail(xs), cons(x, cur_rev), runs)
        } else {
            xa_xao6_runs_str(tail(xs), vec![x], cons(reverse(cur_rev), runs))
        }
    }
}

/// Repeatedly merge string runs until a single sorted list remains.
pub fn xa_xao6_msort_str_runs(runs: Vec<XaCompStrList>) -> XaCompStrList {
    if runs.is_none() {
        None
    } else if tail(runs).is_none() {
        head(runs)
    } else {
        xa_xao6_msort_str_runs(xa_xao6_merge_str_pass(runs, None))
    }
}

/// Deterministically sort a list of strings via natural merge sort for `XAO7` binary maps.
pub fn xa_xao6_sort_str_list(xs: XaCompStrList) -> XaCompStrList {
    if (xs.is_none() || tail(xs).is_none()) {
        xs
    } else {
        xa_xao6_msort_str_runs(xa_xao6_runs_str(xs, None, None))
    }
}

/// Merge two lists of `(fixnum-key . val)` pairs sorted ascending by `car`.
pub fn xa_xao6_merge_fx<V>(a: XaCompFxAlist<V>, b: XaCompFxAlist<V>, acc: XaCompFxAlist<V>) -> XaCompFxAlist<V> {
    if a.is_none() {
        xa_rev_prepend(acc, b)
    } else if b.is_none() {
        xa_rev_prepend(acc, a)
    } else if (head(head(b)) < head(head(a))) {
        xa_xao6_merge_fx(a, tail(b), cons(head(b), acc))
    } else {
        xa_xao6_merge_fx(tail(a), b, cons(head(a), acc))
    }
}

/// Perform one pairwise merge pass over sorted fixnum-keyed runs.
pub fn xa_xao6_merge_fx_pass<V>(runs: Vec<XaCompFxAlist<V>>, acc: Vec<XaCompFxAlist<V>>) -> Vec<Val> {
    let result = (if runs.is_none() { reverse(acc) } else { (if tail(runs).is_none() { reverse(cons(head(runs), acc)) } else { xa_xao6_merge_fx_pass(tail(tail(runs)), cons(xa_xao6_merge_fx(head(runs), head(tail(runs)), None), acc)) }) });
    debug_assert!(al_truthy(&(xa_comp_fx_alist(v))));
    result
}

/// Split a fixnum-keyed pair list into ascending runs for natural merge sort.
pub fn xa_xao6_runs_fx<V>(xs: XaCompFxAlist<V>, cur_rev: XaCompFxAlist<V>, runs: Vec<XaCompFxAlist<V>>) -> Vec<Val> {
    let result = if xs.is_none() {
        reverse((if cur_rev.is_none() { runs } else { cons(reverse(cur_rev), runs) }))
    } else {
        {
            let x = head(xs);
            if (cur_rev.is_none() || (head(x) >= head(head(cur_rev)))) {
                xa_xao6_runs_fx(tail(xs), cons(x, cur_rev), runs)
            } else {
                xa_xao6_runs_fx(tail(xs), vec![x], cons(reverse(cur_rev), runs))
            }
        }
    };
    debug_assert!(al_truthy(&(xa_comp_fx_alist(v))));
    result
}

/// Iteratively merge fixnum-keyed runs until one sorted list remains.
pub fn xa_xao6_msort_fx_runs<V>(runs: Vec<XaCompFxAlist<V>>) -> XaCompFxAlist<V> {
    if runs.is_none() {
        None
    } else if tail(runs).is_none() {
        head(runs)
    } else {
        xa_xao6_msort_fx_runs(xa_xao6_merge_fx_pass(runs, None))
    }
}

/// Sort relocation pairs ascending by byte offset via natural merge sort.
pub fn xa_xao6_sort_by_car_fx<V>(xs: XaCompFxAlist<V>) -> XaCompFxAlist<V> {
    if (xs.is_none() || tail(xs).is_none()) {
        xs
    } else {
        xa_xao6_msort_fx_runs(xa_xao6_runs_fx(xs, None, None))
    }
}

/// Detect whether a `.text` symbol table defines `_start` (identifying the runtime object).
pub fn xa_xao6_has_start_def(defs: Val) -> Val {
    if defs.is_none() {
        None
    } else if (head(head(defs)) == "_start") {
        true
    } else {
        xa_xao6_has_start_def(tail(defs))
    }
}

/// Check whether an object ID has the `o*_` prefix used to distinguish module-private symbols in `XAO7`.
pub fn xa_xao6_obj_has_local_pfx(obj_id: Val) -> Val {
    let n = obj_id.len();
    (
        (n >= 3) &&
        (
            (!(obj_id == "_runtime")) &&
            ((al_at(obj_id, 0) == 111) && (al_at(obj_id, al_wrap((n - 1))) == 95))
        )
    )
}

/// Check whether a symbol is internal to the current object (prefixed by `obj-id` or a text `xbody:` label).
pub fn xa_xao6_is_private_sym(sym_2: Val, obj_id: Val, has_pfx: Val, is_text: Val) -> Val {
    al_or(
        (if al_truthy(&(has_pfx)) { string_eq_at(sym_2, 0, obj_id) } else { None }),
        || (if al_truthy(&(is_text)) { string_eq_at(sym_2, 0, "xbody:") } else { None })
    )
}

/// Split section definitions into binary public entries and an internal local-offset map (`bit31 | sec<<29 | off`) for `XAO7`.
pub fn xa_xao6_split_defs_loop(defs: Val, obj_id: Val, has_pfx: Val, sec: Val, sec_len: Val, loc_map: Val, gacc: Val) -> Val {
    if defs.is_none() {
        cons((if gacc.is_none() { "" } else { bytes_concat(reverse(gacc)) }), loc_map)
    } else {
        let d = head(defs);
        let sym_2 = head(d);
        let off = tail(d);
        if ((off < 0) ||
            (off > sec_len) ||
            (off >= 536870912) ||
            (((sec == 1) || (sec == 2)) && (sec_len == 0))) {
            panic!("{}", concat("Object ", concat(obj_id, concat(": def ", concat(sym_2, concat(" offset ", concat(off.to_string(), " out of range")))))));
        } else if al_truthy(&(xa_xao6_is_private_sym(sym_2, obj_id, has_pfx, (sec == 0)))) {
            let code = (2147483648 | (al_wrap((sec << 29)) | off));
            xa_xao6_split_defs_loop(tail(defs), obj_id, has_pfx, sec, sec_len, map_put(loc_map, sym_2, code), gacc)
        } else {
            xa_xao6_split_defs_loop(tail(defs), obj_id, has_pfx, sec, sec_len, loc_map, cons(sym_2, cons(bytes_u32(sym_2.len()), cons(bytes_u32(off), gacc))))
        }
    }
}

/// Split `.cdata` definitions into private locals, separate `xclo:` closure exports, and ordinary global data defs.
pub fn xa_xao6_split_cdata_defs_loop(defs: Val, obj_id: Val, has_pfx: Val, clen: Val, loc_map: Val, xclo_map: Val, gacc: Val, xacc: Val) -> Val {
    if defs.is_none() {
        vec![
            (if gacc.is_none() { "" } else { bytes_concat(reverse(gacc)) }),
            (if xacc.is_none() { "" } else { bytes_concat(reverse(xacc)) }),
            loc_map,
            xclo_map
        ]
    } else {
        let d = head(defs);
        let sym_2 = head(d);
        let off = tail(d);
        if ((off < 0) || (off > clen) || (off >= 536870912) || (clen == 0)) {
            panic!("{}", concat("Object ", concat(obj_id, concat(": CDATA_DEF ", concat(sym_2, concat(" offset ", concat(off.to_string(), " out of range")))))));
        } else if al_truthy(&(xa_xao6_is_private_sym(sym_2, obj_id, has_pfx, None))) {
            let code = (2147483648 | (1610612736 | off));
            xa_xao6_split_cdata_defs_loop(tail(defs), obj_id, has_pfx, clen, map_put(loc_map, sym_2, code), xclo_map, gacc, xacc)
        } else if ((sym_2.len() >= 5) && al_truthy(&(string_eq_at(sym_2, 0, "xclo:")))) {
            xa_xao6_split_cdata_defs_loop(tail(defs), obj_id, has_pfx, clen, loc_map, map_put(xclo_map, sym_2, off), gacc, cons(sym_2, cons(bytes_u32(sym_2.len()), cons(bytes_u32(off), xacc))))
        } else {
            xa_xao6_split_cdata_defs_loop(tail(defs), obj_id, has_pfx, clen, loc_map, xclo_map, cons(sym_2, cons(bytes_u32(sym_2.len()), cons(bytes_u32(off), gacc))), xacc)
        }
    }
}

/// Map AArch64 relocation tag strings (`CALL26`/`JUMP26`/`ADR21`/`ABS64`) to their 2-bit `XAO7` kind codes (0..3).
pub fn xa_xao6_a64_rel_kind(tag: Val) -> Val {
    if (tag == "TEXT_REL_A64_CALL26") {
        0
    } else if (tag == "TEXT_REL_A64_JUMP26") {
        1
    } else if (tag == "TEXT_REL_A64_ADR21") {
        2
    } else if (tag == "TEXT_REL_A64_ABS64") {
        3
    } else {
        panic!("{}", concat("Unknown AArch64 reloc tag: ", tag));
    }
}

/// Pack AArch64 relocation kind and 29-bit byte offset into a single 32-bit word `(kind<<29 | off)` for `XAO7`.
pub fn xa_xao6_pack_a64_trels(rels: Val, acc: Val) -> Val {
    if rels.is_none() {
        reverse(acc)
    } else {
        let r = head(rels);
        let kind = xa_xao6_a64_rel_kind(nth(0, r));
        let off = nth(1, r);
        let sym_2 = nth(2, r);
        if ((off >= 0) && (off < 536870912) && ((kind == 3) || ((off & 3) == 0))) {
            xa_xao6_pack_a64_trels(tail(rels), cons(cons((al_wrap((kind << 29)) | off), sym_2), acc))
        } else {
            panic!("{}", concat("Malformed AArch64 XAO7 text reloc offset: ", off.to_string()));
        }
    }
}

/// Resolve relocations against local definitions or intern external symbol names into a compact index table for `XAO7`.
pub fn xa_xao6_intern_rels_loop(rels: Val, loc_map: Val, smap: Val, srev: Val, cnt: Val, out: Val) -> Val {
    if rels.is_none() {
        vec![reverse(out), smap, srev, cnt]
    } else {
        let r = head(rels);
        let off = head(r);
        let sym_2 = tail(r);
        let lv = loc_map.get(sym_2);
        if al_truthy(&(lv)) {
            xa_xao6_intern_rels_loop(tail(rels), loc_map, smap, srev, cnt, cons(cons(off, lv), out))
        } else {
            let sv = smap.get(sym_2);
            if al_truthy(&(sv)) {
                xa_xao6_intern_rels_loop(tail(rels), loc_map, smap, srev, cnt, cons(cons(off, sv), out))
            } else {
                xa_xao6_intern_rels_loop(tail(rels), loc_map, map_put(smap, sym_2, cnt), cons(sym_2, srev), al_wrap((cnt + 1)), cons(cons(off, cnt), out))
            }
        }
    }
}

/// Serialize `(offset . sym-or-local-code)` relocation pairs as packed little-endian `(u32, u32)` records.
pub fn xa_xao6_pack_rel_pairs_loop(rps: Val, acc: Val) -> Val {
    if rps.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let p = head(rps);
        xa_xao6_pack_rel_pairs_loop(tail(rps), cons(bytes_u32(tail(p)), cons(bytes_u32(head(p)), acc)))
    }
}

/// Sort x86-64 relocations by offset and serialize them into `XAO7` binary format.
pub fn xa_xao6_pack_rel_pairs(rps: Val) -> Val {
    if rps.is_none() {
        ""
    } else {
        xa_xao6_pack_rel_pairs_loop(xa_xao6_sort_by_car_fx(rps), None)
    }
}

/// Extract the 29-bit byte offset from packed AArch64 relocation words as a sort key.
pub fn xa_xao6_tag_off29(rps: Val, acc: Val) -> Val {
    if rps.is_none() {
        reverse(acc)
    } else {
        let p = head(rps);
        xa_xao6_tag_off29(tail(rps), cons(cons((head(p) & 536870911), p), acc))
    }
}

/// Strip the temporary 29-bit sort-key wrapper after sorting AArch64 relocations.
pub fn xa_xao6_untag_rel_pairs(tagged: Val, acc: Val) -> Val {
    if tagged.is_none() {
        reverse(acc)
    } else {
        xa_xao6_untag_rel_pairs(tail(tagged), cons(tail(head(tagged)), acc))
    }
}

/// Sort AArch64 relocations by their 29-bit byte offset and pack them into `XAO7` binary format.
pub fn xa_xao6_pack_rel_pairs_a64(rps: Val) -> Val {
    if rps.is_none() {
        ""
    } else {
        xa_xao6_pack_rel_pairs_loop(xa_xao6_untag_rel_pairs(xa_xao6_sort_by_car_fx(xa_xao6_tag_off29(rps, None)), None), None)
    }
}

/// Serialize the deduplicated external relocation symbol table as length-prefixed binary strings.
pub fn xa_xao6_pack_syms_loop(syms: Val, acc: Val) -> Val {
    if syms.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let s = head(syms);
        xa_xao6_pack_syms_loop(tail(syms), cons(s, cons(bytes_u32(s.len()), acc)))
    }
}

/// Serialize exported function records into `XAO7` binary format, replacing local closure/name refs with direct offsets when possible.
pub fn xa_xao6_pack_exports_loop(names: Val, mod_: Val, loc_map: Val, xclo_map: Val, acc: Val) -> Val {
    if names.is_none() {
        if acc.is_none() {
            ""
        } else {
            bytes_concat(reverse(acc))
        }
    } else {
        let fn_ = head(names);
        let frec = tail(xa_sb_get(fn_, xa_cmod_xcmfuns(mod_)));
        let fid = head(frec);
        let ar = nth(1, frec);
        let clo = xa_clo_lbl_of(fid, fn_, mod_);
        let cstr = xa_obj_sym("xen_", fid, mod_);
        let a0 = cons(fn_, cons(bytes_u32(fn_.len()), acc));
        let xoff = xclo_map.get(clo);
        let a1 = if al_truthy(&(xoff)) {
            cons(bytes_u32(xoff), a0)
        } else {
            cons(clo, cons(bytes_u32(clo.len()), cons(bytes_u32(4294967295), a0)))
        };
        let lv = loc_map.get(cstr);
        if (al_truthy(&(lv)) && (((lv >> 29) & 3) == 3)) {
            let coff = (lv & 536870911);
            xa_xao6_pack_exports_loop(tail(names), mod_, loc_map, xclo_map, cons(bytes_u32(ar), cons(bytes_u32(coff), a1)))
        } else {
            xa_xao6_pack_exports_loop(tail(names), mod_, loc_map, xclo_map, cons(bytes_u32(ar), cons(cstr, cons(bytes_u32(cstr.len()), cons(bytes_u32(4294967295), a1)))))
        }
    }
}

/// Serialize sorted `(string-key -> u64-mask)` map entries into length-prefixed binary records.
pub fn xa_xao6_pack_u64_map_loop(keys: XaCompStrList, mp: XaCompU64Map, acc: XaCompStrList) -> String {
    if keys.is_none() {
        if acc.is_none() {
            ""
        } else {
            bytes_concat(reverse(acc))
        }
    } else {
        let k = head(keys);
        xa_xao6_pack_u64_map_loop(tail(keys), mp, cons(bytes_u64(mp.get(k)), cons(k, cons(bytes_u32(k.len()), acc))))
    }
}

/// Sort and serialize a string-to-u64 metadata map for `XAO7` uniqueness/capability sections.
pub fn xa_xao6_pack_u64_map(mp: XaCompU64Map) -> String {
    let keys = map_keys(mp);
    if keys.is_none() {
        ""
    } else {
        xa_xao6_pack_u64_map_loop(xa_xao6_sort_str_list(keys), mp, None)
    }
}

/// Collect exported functions' unique-parameter bitmasks into a map for `XAO7`.
pub fn xa_xao6_collect_uexp(names: Val, utbl: Val, acc: Val) -> Val {
    if names.is_none() {
        acc
    } else {
        let fname = head(names);
        let uhit = if utbl.is_none() {
            None
        } else {
            {
                let h1 = xa_sb_get(fname, utbl);
                if h1.is_none() {
                    xa_sb_get(string_downcase(fname), utbl)
                } else {
                    h1
                }
            }
        };
        if (uhit.is_none() || tail(uhit).is_none()) {
            xa_xao6_collect_uexp(tail(names), utbl, acc)
        } else {
            let umask = xa_xao_pu_mask(head(tail(uhit)), 0, 0);
            xa_xao6_collect_uexp(tail(names), utbl, (if (umask > 0) { map_put(acc, string_downcase(fname), umask) } else { acc }))
        }
    }
}

/// Convert `(name . mask)` pairs into a lowercased map for `XAO7` serialization.
pub fn xa_xao6_pairs_to_map<V>(pairs: XaCompStrAlist<V>, mp: HashMap<String, V>) -> HashMap<String, V> {
    if pairs.is_none() {
        mp
    } else {
        let p = head(pairs);
        xa_xao6_pairs_to_map(tail(pairs), map_put(mp, string_downcase(head(p)), tail(p)))
    }
}

/// Collect caller-checked extern uniqueness bitmasks into a map for `XAO7`.
pub fn xa_xao6_collect_uchk(mod_: Val) -> Val {
    let globs = xa_cmod_xcmglobs(mod_);
    if globs.is_none() {
        HashMap::new()
    } else {
        xa_xao6_pairs_to_map(xa_xao_collect_checked_uniq(map_keys(globs), globs, None), HashMap::new())
    }
}

/// Collect exported functions' required capability bitmasks into a map for `XAO7`.
pub fn xa_xao6_collect_cexp(names: Val, mod_: Val, acc: Val) -> Val {
    if names.is_none() {
        acc
    } else {
        let fname = head(names);
        let low = string_downcase(fname);
        let globs = xa_cmod_xcmglobs(mod_);
        let xhit = (if globs.is_none() { None } else { xa_sb_get(concat(" ?xf ", low), globs) });
        let xmask = (if xhit.is_none() { 0 } else { tail(xhit) });
        let fchit = xa_sb_get(fname, xa_cmod_fncaps(mod_));
        let dcaps = (if (fchit.is_none() || tail(fchit).is_none()) { None } else { head(tail(fchit)) });
        let cmask = (xmask | xa_caps_to_mask(dcaps));
        xa_xao6_collect_cexp(tail(names), mod_, (if (cmask > 0) { map_put(acc, low, cmask) } else { acc }))
    }
}

/// Collect caller-checked extern capability bitmasks into a map for `XAO7`.
pub fn xa_xao6_collect_cchk(mod_: Val) -> Val {
    let globs = xa_cmod_xcmglobs(mod_);
    if globs.is_none() {
        HashMap::new()
    } else {
        xa_xao6_pairs_to_map(xa_xao_collect_checked_caps(map_keys(globs), globs, None), HashMap::new())
    }
}

/// Query whether an integer flag key (`?xe` or `?xi`) is set to 1 in the module's globals map.
pub fn xa_xao6_glob_flag_p(mod_: Val, key: Val) -> Val {
    let globs = xa_cmod_xcmglobs(mod_);
    let hit = (if globs.is_none() { None } else { xa_sb_get(key, globs) });
    ((!hit.is_none()) && (tail(hit) == 1))
}

/// Build a lookup map from every `.cdata` label to its local byte offset for compact `XAO7` `btbl` packing.
pub fn xa_xao7_build_cdata_map(defs: Val, mp: Val) -> Val {
    if defs.is_none() {
        mp
    } else {
        let d = head(defs);
        xa_xao7_build_cdata_map(tail(defs), map_put(mp, head(d), tail(d)))
    }
}

/// Pack one `BTBL` symbol field as a direct `.cdata` offset when local (rejecting out-of-bounds local defs), else as an external symbol name.
pub fn xa_xao7_pack_btbl_field(sym_2: Val, cmap: Val, clen: Val, need: Val, acc: Val) -> Val {
    let off = cmap.get(sym_2);
    if (!off.is_none()) {
        if ((off >= 0) && (al_wrap((off + need)) <= clen)) {
            cons(bytes_u32(off), acc)
        } else {
            panic!("{}", concat("Malformed XAO7 BTBL local .cdata offset: ", sym_2));
        }
    } else {
        cons(sym_2, cons(bytes_u32(sym_2.len()), cons(bytes_u32(4294967295), acc)))
    }
}

/// Pack `BTBL` `(clo, cstr)` records for all module functions (public and private `def-`) into `XAO7` binary chunks.
pub fn xa_xao7_pack_btbl_funs(names: Val, mod_: Val, cmap: Val, clen: Val, acc: Val) -> Val {
    if names.is_none() {
        acc
    } else {
        let fname = head(names);
        let frec = tail(xa_sb_get(fname, xa_cmod_xcmfuns(mod_)));
        let fid = head(frec);
        let clbl = xa_clo_lbl_of(fid, fname, mod_);
        let elbl = xa_obj_sym("xen_", fid, mod_);
        let __th_1 = acc;
        let __th_2 = xa_xao7_pack_btbl_field(clbl, cmap, clen, 16, __th_1);
        let __th_3 = xa_xao7_pack_btbl_field(elbl, cmap, clen, 1, __th_2);
        xa_xao7_pack_btbl_funs(tail(names), mod_, cmap, clen, __th_3)
    }
}

/// Pack `BTBL` `(clo, cstr)` records for lifted-lambda closure labels owned by module functions into `XAO7` binary chunks.
pub fn xa_xao7_pack_btbl_lams(items: Val, mod_: Val, cmap: Val, clen: Val, acc: Val) -> Val {
    if items.is_none() {
        acc
    } else {
        let it = head(items);
        if (pairp(it) && (head(it) == 0) && pairp(tail(it)) && stringp(nth(1, it))) {
            let clbl = nth(1, it);
            let fid = xa_parse_lam_btbl_fid(clbl, xa_cmod_xcmobjpfx(mod_));
            if fid.is_none() {
                xa_xao7_pack_btbl_lams(tail(items), mod_, cmap, clen, acc)
            } else {
                let elbl = xa_obj_sym("xen_", fid, mod_);
                let __th_1 = acc;
                let __th_2 = xa_xao7_pack_btbl_field(clbl, cmap, clen, 16, __th_1);
                let __th_3 = xa_xao7_pack_btbl_field(elbl, cmap, clen, 1, __th_2);
                xa_xao7_pack_btbl_lams(tail(items), mod_, cmap, clen, __th_3)
            }
        } else {
            xa_xao7_pack_btbl_lams(tail(items), mod_, cmap, clen, acc)
        }
    }
}

/// Assemble the complete binary `XAO7` object container (header, flags, section bytes, defs, relocs, exports, btbl, and uniq/cap maps).
pub fn xa_xao7_format(objid: Val, initsym: Val, is_rt: Val, tres: Val, gres: Val, mres: Val, cres: Val, expnames: Val, mod_: Val, is_a64: Val, user_text_end: Val) -> Val {
    let tb = nth(1, tres);
    let tdefs = nth(2, tres);
    let trels0 = nth(3, tres);
    let gb = nth(1, gres);
    let gdefs = nth(2, gres);
    let mb = nth(1, mres);
    let mdefs = nth(2, mres);
    let cb = nth(1, cres);
    let cdefs = nth(2, cres);
    let crels = nth(3, cres);
    let rt = if al_truthy(&(is_rt)) {
        is_rt
    } else {
        if (objid == "_runtime") {
            true
        } else {
            if (objid == "rt") {
                true
            } else {
                (if (objid == "runtime") { true } else { xa_xao6_has_start_def(tdefs) })
            }
        }
    };
    let has_pfx = (if (!al_truthy(&(rt))) { xa_xao6_obj_has_local_pfx(objid) } else { None });
    let td_pr = xa_xao6_split_defs_loop(tdefs, objid, has_pfx, 0, tb.len(), HashMap::new(), None);
    let gd_pr = xa_xao6_split_defs_loop(gdefs, objid, has_pfx, 1, gb.len(), tail(td_pr), None);
    let md_pr = xa_xao6_split_defs_loop(mdefs, objid, has_pfx, 2, mb.len(), tail(gd_pr), None);
    let cd_res = xa_xao6_split_cdata_defs_loop(cdefs, objid, has_pfx, cb.len(), tail(md_pr), HashMap::new(), None, None);
    let lm4 = nth(2, cd_res);
    let xclo_map = nth(3, cd_res);
    let trels = (if al_truthy(&(is_a64)) { xa_xao6_pack_a64_trels(trels0, None) } else { trels0 });
    let ir1 = xa_xao6_intern_rels_loop(trels, lm4, HashMap::new(), None, 0, None);
    let ir2 = xa_xao6_intern_rels_loop(crels, lm4, nth(1, ir1), nth(2, ir1), nth(3, ir1), None);
    let tr_bin = if al_truthy(&(is_a64)) {
        xa_xao6_pack_rel_pairs_a64(nth(0, ir1))
    } else {
        xa_xao6_pack_rel_pairs(nth(0, ir1))
    };
    let cr_bin = xa_xao6_pack_rel_pairs(nth(0, ir2));
    let srev2 = nth(2, ir2);
    let rs_bin = (if srev2.is_none() { "" } else { xa_xao6_pack_syms_loop(reverse(srev2), None) });
    let ex_bin = if expnames.is_none() {
        ""
    } else {
        xa_xao6_pack_exports_loop(expnames, mod_, lm4, xclo_map, None)
    };
    let cmap = xa_xao7_build_cdata_map(cdefs, HashMap::new());
    let bt_acc0 = xa_xao7_pack_btbl_funs(xa_cmod_xcmfunord(mod_), mod_, cmap, cb.len(), None);
    let bt_acc1 = xa_xao7_pack_btbl_lams(xa_cmod_xcmdata(mod_), mod_, cmap, cb.len(), bt_acc0);
    let bt_bin = (if bt_acc1.is_none() { "" } else { bytes_concat(reverse(bt_acc1)) });
    let ute_u32 = (if user_text_end.is_none() { 4294967295 } else { user_text_end });
    let td_bin = head(td_pr);
    let gd_bin = head(gd_pr);
    let md_bin = head(md_pr);
    let cd_bin = nth(0, cd_res);
    let xc_bin = nth(1, cd_res);
    let pubs = xa_shake_collect_pub(xa_cmod_xcmfunord(mod_), xa_cmod_xcmlocals(mod_), None);
    let ue_bin = xa_xao6_pack_u64_map(xa_xao6_collect_uexp(pubs, xa_cmod_utbl(mod_), HashMap::new()));
    let uc_bin = xa_xao6_pack_u64_map(xa_xao6_collect_uchk(mod_));
    let ce_bin = xa_xao6_pack_u64_map(xa_trmp_cexp_gid(pubs, mod_, objid));
    let cc_bin = xa_xao6_pack_u64_map(xa_xao6_collect_cchk(mod_));
    let be_bin = xa_xao6_pack_u64_map(xa_xao6_pairs_to_map(xa_bor_collect_bexp(pubs, xa_cmod_utbl(mod_), None), HashMap::new()));
    let bc_bin = xa_xao6_pack_u64_map(xa_xao6_pairs_to_map(xa_bor_mod_bchk(mod_), HashMap::new()));
    let is8 = ((be_bin.len() > 0) || (bc_bin.len() > 0));
    let eff_esc = xa_xao6_glob_flag_p(mod_, " ?xe ");
    let pure_ind = xa_xao6_glob_flag_p(mod_, " ?xi ");
    let init_s = (if al_truthy(&(initsym)) { initsym } else { "" });
    let flags = ((if al_truthy(&(rt)) { 1 } else { 0 }) | ((if al_truthy(&(initsym)) { 2 } else { 0 }) | ((if al_truthy(&(eff_esc)) { 4 } else { 0 }) | ((if al_truthy(&(pure_ind)) { 8 } else { 0 }) | (if al_truthy(&(is_a64)) { 16 } else { 0 })))));
    bytes_concat(
        vec![
            (if al_truthy(&(is8)) { "XAO8" } else { "XAO7" }),
            bytes_u32(flags),
            bytes_u32(objid.len()),
            bytes_u32(init_s.len()),
            bytes_u32(tb.len()),
            bytes_u32(gb.len()),
            bytes_u32(mb.len()),
            bytes_u32(cb.len()),
            bytes_u32(td_bin.len()),
            bytes_u32(gd_bin.len()),
            bytes_u32(md_bin.len()),
            bytes_u32(cd_bin.len()),
            bytes_u32(tr_bin.len()),
            bytes_u32(cr_bin.len()),
            bytes_u32(rs_bin.len()),
            bytes_u32(ex_bin.len()),
            bytes_u32(xc_bin.len()),
            bytes_u32(ue_bin.len()),
            bytes_u32(uc_bin.len()),
            bytes_u32(ce_bin.len()),
            bytes_u32(cc_bin.len()),
            bytes_u32(bt_bin.len()),
            if al_truthy(&(is8)) {
                bytes_concat(vec![bytes_u32(be_bin.len()), bytes_u32(bc_bin.len())])
            } else {
                ""
            },
            bytes_u32(ute_u32),
            objid,
            init_s,
            tb,
            gb,
            mb,
            cb,
            td_bin,
            gd_bin,
            md_bin,
            cd_bin,
            tr_bin,
            cr_bin,
            rs_bin,
            ex_bin,
            xc_bin,
            ue_bin,
            uc_bin,
            ce_bin,
            cc_bin,
            bt_bin,
            be_bin,
            bc_bin
        ]
    )
}

/// Extracts variable symbols from a `mv-let`/`bind` binder list (supporting bare `x` and typed `(x T)` binders).
pub fn xa_xao_mv_bnd_names(bnds: Val, acc: Val) -> Val {
    if bnds.is_none() {
        reverse(acc)
    } else {
        let b = head(bnds);
        if (symbolp(b) && (!b.is_none())) {
            xa_xao_mv_bnd_names(tail(bnds), cons(b, acc))
        } else if (pairp(b) && symbolp(head(b)) && (!head(b).is_none())) {
            xa_xao_mv_bnd_names(tail(bnds), cons(head(b), acc))
        } else {
            xa_xao_mv_bnd_names(tail(bnds), acc)
        }
    }
}

/// Builds `(list __xa_ep0 ... __xa_ep{n-1})` parameter symbols for XAO effect-poly eta-wrapping.
pub fn xa_xao_mk_eta_params(idx: Val, n: Val, acc: Val) -> Val {
    if (idx >= n) {
        reverse(acc)
    } else {
        xa_xao_mk_eta_params((idx + 1), n, cons(string_to_symbol(concat("__xa_ep", idx.to_string())), acc))
    }
}

/// Returns a parallel boolean mask marking parameter slots typed as effectful or effect-polymorphic `(fn ... !cap/!e)`, or `nil` if none.
pub fn xa_xao_effpoly_param_mask(rawps: Val, anyp: Val, acc: Val) -> Val {
    if rawps.is_none() {
        if al_truthy(&(anyp)) {
            reverse(acc)
        } else {
            None
        }
    } else {
        let ef = xa_fncap_rawt_fn_eff(head(rawps));
        let isep = ((!ef.is_none()) && ((nth(1, ef) > 0) || (!((nth(2, ef)).is_none()))));
        xa_xao_effpoly_param_mask(tail(rawps), (if al_truthy(&(anyp)) { anyp } else { isep }), cons(isep, acc))
    }
}

/// Looks up a function's capability mask from XAO module `globs` (` ?xf ` local or ` ?xc ` extern).
pub fn xa_xao_fn_cap_mask(nm: Val, globs: Val) -> Val {
    let low = string_downcase(nm);
    let lh = xa_sb_get(concat(" ?xf ", low), globs);
    if (!lh.is_none()) {
        tail(lh)
    } else {
        let xh = xa_fncap_ext_lookup(nm, globs);
        if xh.is_none() {
            0
        } else {
            tail(xh)
        }
    }
}

/// Returns the arity (`>= 0`) of an unshadowed effectful user/external function symbol, or `-1` if not eligible.
pub fn xa_xao_eff_fn_arity(arg: Val, shad: Val, funs: Val, globs: Val) -> Val {
    if (symbolp(arg).is_none() || arg.is_none() || al_eq(arg, true)) {
        -1
    } else {
        let nm = arg.to_string();
        let low = string_downcase(nm);
        if (al_truthy(&(xa_sb_has_p(nm, shad))) || al_truthy(&(xa_sb_has_p(low, shad)))) {
            -1
        } else {
            let frec = {
                let h = xa_sb_get_val(nm, funs);
                if h.is_none() {
                    xa_sb_get_val(low, funs)
                } else {
                    h
                }
            };
            if (frec.is_none() || (numberp(nth(1, frec))).is_none() || (nth(1, frec) < 0)) {
                -1
            } else if (xa_xao_fn_cap_mask(nm, globs) > 0) {
                nth(1, frec)
            } else {
                -1
            }
        }
    }
}

/// Builds a local eta-lambda `(lambda (__xa_ep0 ...) (fn __xa_ep0 ...))` for an eligible effectful function symbol, else returns `arg`.
pub fn xa_xao_eta_wrap_fn(arg: Val, shad: Val, funs: Val, globs: Val) -> Val {
    let ar = xa_xao_eff_fn_arity(arg, shad, funs, globs);
    if (ar >= 0) {
        let ps = xa_xao_mk_eta_params(0, ar, None);
        vec![sym("lambda"), ps, cons(arg, ps)]
    } else {
        arg
    }
}

/// Wraps any direct effectful function symbol in an effect-typed or effect-polymorphic argument slot with a local eta-lambda so XAO emits `xfn:` instead of `xclo:`.
pub fn xa_xao_eta_wrap_call_args(args: Val, epmask: Val, shad: Val, funs: Val, globs: Val, acc: Val) -> Val {
    if args.is_none() {
        reverse(acc)
    } else {
        let a = head(args);
        let isep = (if pairp(epmask) { head(epmask) } else { None });
        let na = (if al_truthy(&(isep)) { xa_xao_eta_wrap_fn(a, shad, funs, globs) } else { a });
        xa_xao_eta_wrap_call_args(tail(args), (if pairp(epmask) { tail(epmask) } else { None }), shad, funs, globs, cons(na, acc))
    }
}

/// Wraps only the leading `npos` positional arguments of an `apply` call (leaving the trailing list argument untouched).
pub fn xa_xao_eta_wrap_apply_args(args: Val, npos: Val, epmask: Val, shad: Val, funs: Val, globs: Val, acc: Val) -> Val {
    if (args.is_none() || (npos <= 0)) {
        xa_rev_prepend(acc, args)
    } else {
        let a = head(args);
        let isep = (if pairp(epmask) { head(epmask) } else { None });
        let na = (if al_truthy(&(isep)) { xa_xao_eta_wrap_fn(a, shad, funs, globs) } else { a });
        xa_xao_eta_wrap_apply_args(tail(args), (npos - 1), (if pairp(epmask) { tail(epmask) } else { None }), shad, funs, globs, cons(na, acc))
    }
}

/// Looks up the effect-parameter boolean mask for an unshadowed callee `cname` when `nargs` matches (or is <= arity for `apply`).
pub fn xa_xao_callee_eff_mask(cname: Val, nargs: Val, is_apply: Val, shad: Val, stypes: Val) -> Val {
    let low = string_downcase(cname);
    if (al_truthy(&(xa_sb_has_p(cname, shad))) ||
        al_truthy(&(xa_sb_has_p(low, shad))) ||
        stypes.is_none()) {
        None
    } else {
        let gh = xa_sb_get_val(concat(" ?gfn:", low), stypes);
        if ((!gh.is_none()) &&
            al_truthy(&(if al_truthy(&(is_apply)) {
                (nargs <= xa_list_len(head(gh)))
            } else {
                (nargs == xa_list_len(head(gh)))
            }))) {
            xa_xao_effpoly_param_mask(head(gh), None, None)
        } else {
            None
        }
    }
}

/// Explicit-stack AST rewriter eta-wrapping direct effectful function args passed to effect-polymorphic callees in XAO units.
pub fn xa_xao_eta_eval(expr: Val, shad: Val, funs: Val, globs: Val, stypes: Val, kstk: Val) -> Val {
    if pairp(expr).is_none() {
        xa_xao_eta_cont(expr, funs, globs, stypes, kstk)
    } else {
        let hd = head(expr);
        let args = tail(expr);
        if symbolp(hd).is_none() {
            xa_xao_eta_eval(hd, shad, funs, globs, stypes, cons(vec![0, shad, None, args, None], kstk))
        } else {
            let hn = hd.to_string();
            if ((hn == "quote") || (hn == "__xa_vec_lit")) {
                xa_xao_eta_cont(expr, funs, globs, stypes, kstk)
            } else if ((hn == "let") || (hn == "par-let")) {
                if (pairp(args).is_none() || pairp(tail(args)).is_none() || xa_proper_list_p(head(args)).is_none()) {
                    xa_xao_eta_cont(expr, funs, globs, stypes, kstk)
                } else {
                    let bnds = head(args);
                    let bnames = xa_o2_let_bnd_names(bnds, None);
                    let nshad = xa_sym_set_add_list(bnames, shad);
                    if bnds.is_none() {
                        xa_xao_eta_eval(head(tail(args)), nshad, funs, globs, stypes, cons(vec![2, hd, None, nshad, None, tail(tail(args))], kstk))
                    } else {
                        let b0 = head(bnds);
                        if (pairp(b0) && pairp(tail(b0))) {
                            xa_xao_eta_eval(nth(1, b0), shad, funs, globs, stypes, cons(vec![1, hd, None, head(b0), tail(bnds), shad, nshad, tail(args), None], kstk))
                        } else {
                            xa_xao_eta_cont(expr, funs, globs, stypes, kstk)
                        }
                    }
                }
            } else if (hn == "let*") {
                if (pairp(args).is_none() || pairp(tail(args)).is_none() || xa_proper_list_p(head(args)).is_none()) {
                    xa_xao_eta_cont(expr, funs, globs, stypes, kstk)
                } else {
                    let bnds = head(args);
                    if bnds.is_none() {
                        xa_xao_eta_eval(head(tail(args)), shad, funs, globs, stypes, cons(vec![2, hd, None, shad, None, tail(tail(args))], kstk))
                    } else {
                        let b0 = head(bnds);
                        if (pairp(b0) && pairp(tail(b0))) {
                            xa_xao_eta_eval(nth(1, b0), shad, funs, globs, stypes, cons(vec![1, hd, None, head(b0), tail(bnds), shad, shad, tail(args), true], kstk))
                        } else {
                            xa_xao_eta_cont(expr, funs, globs, stypes, kstk)
                        }
                    }
                }
            } else if ((hn == "mv-let") || (hn == "bind")) {
                if (pairp(args).is_none() || pairp(tail(args)).is_none() || pairp(tail(tail(args))).is_none()) {
                    xa_xao_eta_cont(expr, funs, globs, stypes, kstk)
                } else {
                    let bvars = head(args);
                    let bnames = (if al_truthy(&(xa_proper_list_p(bvars))) { xa_xao_mv_bnd_names(bvars, None) } else { None });
                    let nshad = xa_sym_set_add_list(bnames, shad);
                    xa_xao_eta_eval(nth(1, args), shad, funs, globs, stypes, cons(vec![3, hd, bvars, nshad, tail(tail(args))], kstk))
                }
            } else if (hn == "lambda") {
                if (pairp(args).is_none() || pairp(tail(args)).is_none()) {
                    xa_xao_eta_cont(expr, funs, globs, stypes, kstk)
                } else {
                    let lh = xa_parse_lambda_hdr(args);
                    let nshad = xa_sym_set_add_list(nth(1, lh), shad);
                    let body = nth(4, lh);
                    let pfx = if al_truthy(&(nth(2, lh))) {
                        vec![hd, head(args), sym("->"), nth(3, lh)]
                    } else {
                        vec![hd, head(args)]
                    };
                    if body.is_none() {
                        xa_xao_eta_cont(expr, funs, globs, stypes, kstk)
                    } else {
                        xa_xao_eta_eval(head(body), nshad, funs, globs, stypes, cons(vec![4, pfx, nshad, None, tail(body)], kstk))
                    }
                }
            } else if (hn == "cond") {
                if args.is_none() {
                    xa_xao_eta_cont(expr, funs, globs, stypes, kstk)
                } else {
                    xa_xao_eta_cond_start(args, shad, None, funs, globs, stypes, kstk)
                }
            } else if (hn == "case") {
                if (pairp(args).is_none() || pairp(tail(args)).is_none()) {
                    xa_xao_eta_cont(expr, funs, globs, stypes, kstk)
                } else {
                    xa_xao_eta_eval(head(args), shad, funs, globs, stypes, cons(vec![6, hd, shad, tail(args)], kstk))
                }
            } else {
                let lowhn = string_downcase(hn);
                let args1 = (if (((lowhn == "funcall") || (lowhn == "__xa_b_funcall")) &&
                    (xa_sb_has_p(hn, shad)).is_none() &&
                    (xa_sb_has_p(lowhn, shad)).is_none() &&
                    pairp(args) &&
                    symbolp(head(args)) &&
                    (!head(args).is_none())) { {
                    let callee = head(args);
                    let cargs = tail(args);
                    let epmask = xa_xao_callee_eff_mask(callee.to_string(), xa_list_len(cargs), None, shad, stypes);
                    let wcallee = xa_xao_eta_wrap_fn(callee, shad, funs, globs);
                    let wcargs = if epmask.is_none() {
                        cargs
                    } else {
                        xa_xao_eta_wrap_call_args(cargs, epmask, shad, funs, globs, None)
                    };
                    cons(wcallee, wcargs)
                } } else { (if (((lowhn == "apply") || (lowhn == "__xa_b_apply")) &&
                    (xa_sb_has_p(hn, shad)).is_none() &&
                    (xa_sb_has_p(lowhn, shad)).is_none() &&
                    pairp(args) &&
                    pairp(tail(args)) &&
                    symbolp(head(args)) &&
                    (!head(args).is_none())) { {
                    let callee = head(args);
                    let cargs = tail(args);
                    let npos = (xa_list_len(cargs) - 1);
                    let epmask = if (npos > 0) {
                        xa_xao_callee_eff_mask(callee.to_string(), npos, true, shad, stypes)
                    } else {
                        None
                    };
                    let wcallee = xa_xao_eta_wrap_fn(callee, shad, funs, globs);
                    let wcargs = if epmask.is_none() {
                        cargs
                    } else {
                        xa_xao_eta_wrap_apply_args(cargs, npos, epmask, shad, funs, globs, None)
                    };
                    cons(wcallee, wcargs)
                } } else { {
                    let epmask = xa_xao_callee_eff_mask(hn, xa_list_len(args), None, shad, stypes);
                    if epmask.is_none() {
                        args
                    } else {
                        xa_xao_eta_wrap_call_args(args, epmask, shad, funs, globs, None)
                    }
                } }) });
                if args1.is_none() {
                    xa_xao_eta_cont(expr, funs, globs, stypes, kstk)
                } else {
                    xa_xao_eta_eval(head(args1), shad, funs, globs, stypes, cons(vec![0, shad, vec![hd], tail(args1), true], kstk))
                }
            }
        }
    }
}

/// Starts rewriting the next `cond` clause in `xa-xao-eta-eval`.
pub fn xa_xao_eta_cond_start(cls: Val, shad: Val, done: Val, funs: Val, globs: Val, stypes: Val, kstk: Val) -> Val {
    if cls.is_none() {
        xa_xao_eta_cont(cons(sym("cond"), reverse(done)), funs, globs, stypes, kstk)
    } else {
        let cl = head(cls);
        if (pairp(cl) && al_truthy(&(xa_proper_list_p(cl)))) {
            xa_xao_eta_eval(head(cl), shad, funs, globs, stypes, cons(vec![5, shad, done, tail(cls), None, tail(cl)], kstk))
        } else {
            xa_xao_eta_cond_start(tail(cls), shad, cons(cl, done), funs, globs, stypes, kstk)
        }
    }
}

/// Starts rewriting the next `case` clause body while leaving its datum keys untouched.
pub fn xa_xao_eta_case_start(hd: Val, scrut: Val, cls: Val, shad: Val, done: Val, funs: Val, globs: Val, stypes: Val, kstk: Val) -> Val {
    if cls.is_none() {
        xa_xao_eta_cont(cons(hd, cons(scrut, reverse(done))), funs, globs, stypes, kstk)
    } else {
        let cl = head(cls);
        if (pairp(cl) && pairp(tail(cl))) {
            xa_xao_eta_eval(nth(1, cl), shad, funs, globs, stypes, cons(vec![7, hd, scrut, shad, done, tail(cls), head(cl), None, tail(tail(cl))], kstk))
        } else {
            xa_xao_eta_case_start(hd, scrut, tail(cls), shad, cons(cl, done), funs, globs, stypes, kstk)
        }
    }
}

/// Continuation step for `xa-xao-eta-eval` rebuilding transformed expressions bottom-up.
pub fn xa_xao_eta_cont(val: Val, funs: Val, globs: Val, stypes: Val, kstk: Val) -> Val {
    if kstk.is_none() {
        val
    } else {
        let fr = head(kstk);
        let rem = tail(kstk);
        let k = head(fr);
        if (k == 0) {
            let shad = nth(1, fr);
            let ndone = cons(val, nth(2, fr));
            let todo = nth(3, fr);
            if todo.is_none() {
                xa_xao_eta_cont(reverse(ndone), funs, globs, stypes, rem)
            } else {
                xa_xao_eta_eval(head(todo), shad, funs, globs, stypes, cons(vec![0, shad, ndone, tail(todo), nth(4, fr)], rem))
            }
        } else if (k == 1) {
            let hd = nth(1, fr);
            let bdone = cons(vec![nth(3, fr), val], nth(2, fr));
            let btodo = nth(4, fr);
            let isstar = nth(8, fr);
            let evalshad = if al_truthy(&(isstar)) {
                xa_sym_set_add_list(xa_o2_let_bnd_names(vec![vec![nth(3, fr), None]], None), nth(5, fr))
            } else {
                nth(5, fr)
            };
            let nshad = (if al_truthy(&(isstar)) { evalshad } else { nth(6, fr) });
            let body = nth(7, fr);
            if btodo.is_none() {
                xa_xao_eta_eval(head(body), nshad, funs, globs, stypes, cons(vec![2, hd, reverse(bdone), nshad, None, tail(body)], rem))
            } else {
                let b0 = head(btodo);
                if (pairp(b0) && pairp(tail(b0))) {
                    xa_xao_eta_eval(nth(1, b0), evalshad, funs, globs, stypes, cons(vec![1, hd, bdone, head(b0), tail(btodo), evalshad, nshad, body, isstar], rem))
                } else {
                    xa_xao_eta_cont(cons(hd, cons(reverse(bdone), body)), funs, globs, stypes, rem)
                }
            }
        } else if (k == 2) {
            let ndone = cons(val, nth(4, fr));
            let todo = nth(5, fr);
            if todo.is_none() {
                xa_xao_eta_cont(cons(nth(1, fr), cons(nth(2, fr), reverse(ndone))), funs, globs, stypes, rem)
            } else {
                xa_xao_eta_eval(head(todo), nth(3, fr), funs, globs, stypes, cons(vec![2, nth(1, fr), nth(2, fr), nth(3, fr), ndone, tail(todo)], rem))
            }
        } else if (k == 3) {
            let body = nth(4, fr);
            xa_xao_eta_eval(head(body), nth(3, fr), funs, globs, stypes, cons(vec![4, vec![nth(1, fr), nth(2, fr), val], nth(3, fr), None, tail(body)], rem))
        } else if (k == 4) {
            let ndone = cons(val, nth(3, fr));
            let todo = nth(4, fr);
            if todo.is_none() {
                xa_xao_eta_cont(xa_append_fast(nth(1, fr), reverse(ndone)), funs, globs, stypes, rem)
            } else {
                xa_xao_eta_eval(head(todo), nth(2, fr), funs, globs, stypes, cons(vec![4, nth(1, fr), nth(2, fr), ndone, tail(todo)], rem))
            }
        } else if (k == 5) {
            let ndone = cons(val, nth(4, fr));
            let todo = nth(5, fr);
            if todo.is_none() {
                xa_xao_eta_cond_start(nth(3, fr), nth(1, fr), cons(reverse(ndone), nth(2, fr)), funs, globs, stypes, rem)
            } else {
                xa_xao_eta_eval(head(todo), nth(1, fr), funs, globs, stypes, cons(vec![5, nth(1, fr), nth(2, fr), nth(3, fr), ndone, tail(todo)], rem))
            }
        } else if (k == 6) {
            xa_xao_eta_case_start(nth(1, fr), val, nth(3, fr), nth(2, fr), None, funs, globs, stypes, rem)
        } else {
            let ndone = cons(val, nth(7, fr));
            let todo = nth(8, fr);
            if todo.is_none() {
                xa_xao_eta_case_start(nth(1, fr), nth(2, fr), nth(5, fr), nth(3, fr), cons(cons(nth(6, fr), reverse(ndone)), nth(4, fr)), funs, globs, stypes, rem)
            } else {
                xa_xao_eta_eval(head(todo), nth(3, fr), funs, globs, stypes, cons(
                    vec![7, nth(1, fr), nth(2, fr), nth(3, fr), nth(4, fr), nth(5, fr), nth(6, fr), ndone, tail(todo)],
                    rem
                ))
            }
        }
    }
}

/// Rewrites a list of expressions under lexical shadow set `shad` via `xa-xao-eta-eval`.
pub fn xa_xao_eta_expr_list(exprs: Val, shad: Val, funs: Val, globs: Val, stypes: Val, acc: Val) -> Val {
    if exprs.is_none() {
        reverse(acc)
    } else {
        xa_xao_eta_expr_list(tail(exprs), shad, funs, globs, stypes, cons(xa_xao_eta_eval(head(exprs), shad, funs, globs, stypes, None), acc))
    }
}

/// Applies `xa-xao-eta-expr-list` across every local function body in `names`.
pub fn xa_xao_eta_funs_loop(names: Val, funs: Val, globs: Val, stypes: Val, nfuns: Val) -> Val {
    if names.is_none() {
        nfuns
    } else {
        let fn_ = head(names);
        let frec = xa_sb_get_val(fn_, funs);
        if (frec.is_none() || (nth(3, frec)).is_none()) {
            xa_xao_eta_funs_loop(tail(names), funs, globs, stypes, nfuns)
        } else {
            let shad = xa_sym_set_add_list(nth(2, frec), None);
            let nbody = xa_xao_eta_expr_list(nth(3, frec), shad, funs, globs, stypes, None);
            let nrec = vec![nth(0, frec), nth(1, frec), nth(2, frec), nbody];
            xa_xao_eta_funs_loop(tail(names), funs, globs, stypes, xa_sb_put(fn_, nrec, nfuns))
        }
    }
}

/// Eta-wraps direct effectful function arguments passed to effect-polymorphic callees in an XAO module so cross-unit linking emits `xfn:` instead of `xclo:`.
pub fn xa_xao_eta_wrap_effpoly_mod(mod_: Val) -> Val {
    let tt = xa_cmod_typtbl(mod_);
    let stypes = (if tt.is_none() { None } else { head(tail(tt)) });
    if stypes.is_none() {
        mod_
    } else {
        let funs = xa_cmod_xcmfuns(mod_);
        let globs = xa_cmod_xcmglobs(mod_);
        let nfuns = xa_xao_eta_funs_loop(xa_cmod_xcmfunord(mod_), funs, globs, stypes, funs);
        let ntops = xa_xao_eta_expr_list(xa_cmod_xcmtops(mod_), None, funs, globs, stypes, None);
        xa_cmod_upd(mod_, _funs, nfuns, _tops, ntops)
    }
}

/// Find a user definition owned by the embedded parser/stdlib, not merely a name sharing its prefix.
pub fn xa_xao_std_conflict(std: Val, defs: Val) -> Val {
    if std.is_none() {
        None
    } else {
        let f = head(std);
        if (pairp(f) && pairp(tail(f)) && symbolp(nth(1, f))) {
            let nm = string_downcase((nth(1, f)).to_string());
            if (al_truthy(&(xa_prep_std_name_p(nm))) && al_truthy(&(xa_sb_has_p(nm, defs)))) {
                nm
            } else {
                xa_xao_std_conflict(tail(std), defs)
            }
        } else {
            xa_xao_std_conflict(tail(std), defs)
        }
    }
}

/// Reject private embedded helpers in user units (after struct/data expansion). A unit that carries the complete
/// self-hosted stdlib may supply its xa-std-* names; other compiler modules can still use unrelated xa-std-* names.
pub fn xa_xao_chk_reserved_defs(forms: Val) -> Val {
    if xa_xao_has_xa_def_p(forms).is_none() {
        true
    } else {
        let defs = xa_prep_user_std_defs(forms, None);
        let std = xa_std_embedded_forms();
        let pdef = xa_prep_first_private_def(forms, xa_prep_std_private_names(std, None));
        let conflict = (if defs.is_none() { None } else { xa_xao_std_conflict(std, defs) });
        if al_truthy(&(pdef)) {
            panic!("{}", concat("Reserved internal name: ", pdef));
        } else if (al_truthy(&(conflict)) && al_truthy(&(xa_prep_std_missing(std, defs)))) {
            panic!("{}", concat("Reserved internal name: ", conflict));
        } else {
            true
        }
    }
}

/// Cheap pre-filter for `xa-xao-chk-reserved-defs`: does any top-level definition name start with `xa-`?
pub fn xa_xao_has_xa_def_p(forms: Val) -> Val {
    if forms.is_none() {
        None
    } else {
        let f = head(forms);
        let nm = if (pairp(f) &&
                symbolp(head(f)) &&
                pairp(tail(f)) &&
                al_truthy(&(xa_prep_def_head_p(string_downcase(head(f).to_string()))))) {
            xa_def_hdr_name(nth(1, f))
        } else {
            None
        };
        let ns = (if nm.is_none() { "" } else { string_downcase(nm.to_string()) });
        if ((ns.len() >= 3) &&
            ((&ns[0..3] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "xa-")) {
            true
        } else {
            xa_xao_has_xa_def_p(tail(forms))
        }
    }
}

/// Validate that every entry of an XAO externs alist is a well-formed `(name . arity|mask-spec)` pair.
pub fn xa_xao_chk_extalist(xs: Val) -> Val {
    if xs.is_none() {
        true
    } else if (!pairp(xs)) {
        panic!("{}", "Malformed XAO externs list");
    } else {
        let e = head(xs);
        if (!pairp(e)) {
            panic!("{}", "Malformed XAO externs entry");
        } else {
            let k = head(e);
            let v = tail(e);
            let kok = ((symbolp(k) && (!k.is_none())) || stringp(k));
            let vok = (if numberp(v) { true } else { (if (pairp(v) && numberp(head(v))) { {
                let r = tail(v);
                (
                    numberp(r) ||
                    (
                        (pairp(r) && (numberp(head(r)) && numberp(tail(r)))) ||
                        (
                            pairp(r) &&
                            (numberp(head(r)) && (pairp(tail(r)) && (numberp(head(tail(r))) && numberp(tail(tail(r))))))
                        )
                    )
                )
            } } else { None }) });
            if (al_truthy(&(kok)) && al_truthy(&(vok))) {
                xa_xao_chk_extalist(tail(xs))
            } else {
                panic!("{}", "Malformed XAO externs entry");
            }
        }
    }
}

/// Validate a linker `(__xa_data_base "name" base)` pin: a nonempty type name and a fixnum base on the ADT tag grid
/// (1000 + 64 * h, 0 <= h < 100000) that `xa-data-alloc-base-loop` could have produced.
pub fn xa_xao_dbase_pin_ok_p(m: Val) -> Val {
    if pairp(tail(m)) {
        if pairp(tail(tail(m))) {
            if tail(tail(tail(m))).is_none() {
                if stringp(nth(1, m)) {
                    if ((nth(1, m)).len() > 0) {
                        if numberp(nth(2, m)) {
                            if al_truthy(&(xa_fixnum_fits(nth(2, m)))) {
                                ((nth(2, m) >= 1000) && ((nth(2, m) < 6401000) && (al_mod((nth(2, m) - 1000), 64) == 0)))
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

/// Recognizes parameterized `vec` heads (bare, unique `!`, borrowed `&`) whose 3-element form carries a length slot.
pub fn xa_xao_t21_vec_head_p(hs: Val) -> Val {
    ((hs == "vec") || ((hs == "!vec") || (hs == "&vec")))
}

/// Recognizes the five packed length-indexed vector heads in bare, unique `!`, and borrowed `&` spellings.
pub fn xa_xao_t21_lenvec_head_p(hs: Val) -> Val {
    (
        (hs == "f64-vec") ||
        (
            (hs == "i64-vec") ||
            (
                (hs == "f32-vec") ||
                (
                    (hs == "i32-vec") ||
                    (
                        (hs == "u8-vec") ||
                        (
                            (hs == "!f64-vec") ||
                            (
                                (hs == "!i64-vec") ||
                                (
                                    (hs == "!f32-vec") ||
                                    (
                                        (hs == "!i32-vec") ||
                                        (
                                            (hs == "!u8-vec") ||
                                            (
                                                (hs == "&f64-vec") ||
                                                ((hs == "&i64-vec") || ((hs == "&f32-vec") || ((hs == "&i32-vec") || (hs == "&u8-vec"))))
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

/// Recognizes structural record type heads (bare, unique `!`, borrowed `&`).
pub fn xa_xao_t21_rec_head_p(hs: Val) -> Val {
    ((hs == "record") || ((hs == "!record") || (hs == "&record")))
}

/// Returns the compound length AST of a direct length-indexed vector type, or nil when atomic or not a vector type.
pub fn xa_xao_t21_direct_vlin_len(ty: Val) -> Val {
    if (pairp(ty) && al_truthy(&(xa_proper_list_p(ty))) && symbolp(head(ty)) && (!head(ty).is_none())) {
        let hs = string_downcase(head(ty).to_string());
        if (al_truthy(&(xa_xao_t21_vec_head_p(hs))) && (xa_list_len(ty) == 3) && pairp(nth(2, ty))) {
            nth(2, ty)
        } else if (al_truthy(&(xa_xao_t21_lenvec_head_p(hs))) && (xa_list_len(ty) == 2) && pairp(nth(1, ty))) {
            nth(1, ty)
        } else {
            None
        }
    } else {
        None
    }
}

/// Pushes record field types onto `stk`, rejecting any direct compound vector length in a record field with C9.
pub fn xa_xao_t21_rec_fields_push(items: Val, stk: Val) -> Val {
    if pairp(items).is_none() {
        stk
    } else if (symbolp(head(items)) &&
        (!head(items).is_none()) &&
        (string_downcase(head(items).to_string()) == "&open")) {
        stk
    } else {
        let it = head(items);
        let fty = (if (pairp(it) && pairp(tail(it))).is_none() { None } else { (if pairp(tail(tail(it))) { nth(2, it) } else { nth(1, it) }) });
        let bad = xa_xao_t21_direct_vlin_len(fty);
        if (!bad.is_none()) {
            panic!("{}", concat("Type error: record field length ", concat(xa_std_format_sexp(bad), " must be a length variable or a literal")));
        } else {
            xa_xao_t21_rec_fields_push(tail(items), (if fty.is_none() { stk } else { cons(fty, stk) }))
        }
    }
}

/// Pushes associated-type RHS types of a `(dyn (Trait ...))` spec onto `stk`.
pub fn xa_xao_t21_dyn_push(items: Val, stk: Val) -> Val {
    if pairp(items).is_none() {
        stk
    } else if (pairp(head(items)) &&
        al_truthy(&(xa_proper_list_p(head(items)))) &&
        (xa_list_len(head(items)) == 3) &&
        symbolp(head(head(items))) &&
        (head(head(items)).to_string() == "=")) {
        xa_xao_t21_dyn_push(tail(items), cons(nth(2, head(items)), stk))
    } else {
        xa_xao_t21_dyn_push(tail(items), stk)
    }
}

/// Validates and reports whether a descriptor string carries an internal `#L:` compound linear length suffix.
pub fn xa_xao_t21_desc_str_p(s: Val) -> Val {
    let idx = string_find(s, "#L:", 0);
    if (idx < 0) {
        None
    } else {
        let slot = xa_vlin_desc_parse((&s[idx..s.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
        if slot.is_none() {
            panic!("{}", "Malformed XAO interface meta item");
        } else {
            true
        }
    }
}

/// Walks a type worklist, re-validating every compound length via `xa-vlin-parse` and returning true if any Wave-T21 length occurs.
pub fn xa_xao_t21_types_chk(stk: Val, found: Val) -> Val {
    if stk.is_none() {
        found
    } else {
        let x = head(stk);
        let rem = tail(stk);
        if stringp(x) {
            xa_xao_t21_types_chk(rem, (if al_truthy(&(found)) { found } else { xa_xao_t21_desc_str_p(x) }))
        } else if (if pairp(x) { xa_proper_list_p(x) } else { None }).is_none() {
            xa_xao_t21_types_chk(rem, found)
        } else if (symbolp(head(x)) && (!head(x).is_none())).is_none() {
            xa_xao_t21_types_chk(xa_append_fast(x, rem), found)
        } else {
            let hs = string_downcase(head(x).to_string());
            if (hs == "quote") {
                xa_xao_t21_types_chk(rem, found)
            } else if (al_truthy(&(xa_xao_t21_vec_head_p(hs))) && (xa_list_len(x) == 3)) {
                if pairp(nth(2, x)) {
                    let _v = xa_vlin_parse(nth(2, x));
                    xa_xao_t21_types_chk(cons(nth(1, x), rem), true)
                } else {
                    xa_xao_t21_types_chk(cons(nth(1, x), rem), found)
                }
            } else if (al_truthy(&(xa_xao_t21_lenvec_head_p(hs))) && (xa_list_len(x) == 2)) {
                if pairp(nth(1, x)) {
                    let _v = xa_vlin_parse(nth(1, x));
                    xa_xao_t21_types_chk(rem, true)
                } else {
                    xa_xao_t21_types_chk(rem, found)
                }
            } else if al_truthy(&(xa_xao_t21_rec_head_p(hs))) {
                xa_xao_t21_types_chk(xa_xao_t21_rec_fields_push(tail(x), rem), found)
            } else if ((hs == "fn") && pairp(tail(x)) && pairp(tail(tail(x)))) {
                let rem1 = cons(nth(2, x), rem);
                xa_xao_t21_types_chk((if al_truthy(&(xa_proper_list_p(nth(1, x)))) { xa_append_fast(nth(1, x), rem1) } else { rem1 }), found)
            } else if ((hs == "dyn") && pairp(tail(x)) && pairp(nth(1, x))) {
                xa_xao_t21_types_chk(xa_xao_t21_dyn_push(tail(nth(1, x)), rem), found)
            } else {
                xa_xao_t21_types_chk(xa_append_fast(tail(x), rem), found)
            }
        }
    }
}

/// Collects `:where` constraint type arguments from a generic `def` header tail onto `acc`.
pub fn xa_xao_t21_where_types(xs: Val, acc: Val) -> Val {
    if pairp(xs).is_none() {
        acc
    } else if (symbolp(head(xs)) &&
        (!head(xs).is_none()) &&
        (string_downcase(head(xs).to_string()) == ":where")) {
        xa_append_fast(tail(xs), acc)
    } else {
        xa_xao_t21_where_types(tail(xs), acc)
    }
}

/// Collects parameter types, return type, and `:where` constraint types of one `def`/`defun` form onto `acc`.
pub fn xa_xao_t21_def_types(f: Val, acc: Val) -> Val {
    if (pairp(f) && (pairp(tail(f)) && pairp(tail(tail(f))))).is_none() {
        acc
    } else {
        let hdr = nth(1, f);
        let a1 = (if pairp(hdr) { xa_xao_t21_where_types(tail(hdr), acc) } else { acc });
        let a2 = xa_xif_param_raw_types(nth(2, f), a1);
        let sig = xa_split_defun_sig(tail(tail(tail(f))));
        if (al_truthy(&(head(sig))) && (!(stringp(nth(1, sig))))) {
            cons(nth(1, sig), a2)
        } else {
            a2
        }
    }
}

/// Collects parameter and return types from every method tuple of a `__xa_trait_meta` or `__xa_trait_meta2` record.
pub fn xa_xao_t21_tmethods_types(ms: Val, acc: Val) -> Val {
    if pairp(ms).is_none() {
        acc
    } else {
        let m = head(ms);
        xa_xao_t21_tmethods_types(tail(ms), if (pairp(m) && pairp(tail(m)) && pairp(tail(tail(m)))) {
            xa_xif_param_raw_types(nth(1, m), cons(nth(2, m), acc))
        } else {
            acc
        })
    }
}

/// Collects associated-type RHS types from `__xa_impl_meta2` bindings onto `acc`.
pub fn xa_xao_t21_binds_types(bs: Val, acc: Val) -> Val {
    if pairp(bs).is_none() {
        acc
    } else {
        xa_xao_t21_binds_types(tail(bs), (if (pairp(head(bs)) && pairp(tail(head(bs)))) { cons(nth(1, head(bs)), acc) } else { acc }))
    }
}

/// Collects descriptor codes from `__xa_data_meta` variant records and raw field types from `rawvars`.
pub fn xa_xao_t21_data_types(vmeta: Val, rawvars: Val, acc: Val) -> Val {
    if pairp(vmeta) {
        let v = head(vmeta);
        xa_xao_t21_data_types(tail(vmeta), rawvars, if (pairp(v) && (xa_list_len(v) >= 4) && pairp(nth(3, v))) {
            xa_append_fast(nth(3, v), acc)
        } else {
            acc
        })
    } else if pairp(rawvars) {
        let v = head(rawvars);
        xa_xao_t21_data_types(None, tail(rawvars), (if (pairp(v) && pairp(tail(v))) { xa_append_fast(tail(v), acc) } else { acc }))
    } else {
        acc
    }
}

/// Collects signature types from a list of `def`/`defun` forms and a template `links` stub table onto `acc`.
pub fn xa_xao_t21_defs_links_types(defs: Val, links: Val, acc: Val) -> Val {
    if pairp(defs) {
        xa_xao_t21_defs_links_types(tail(defs), links, xa_xao_t21_def_types(head(defs), acc))
    } else if pairp(links) {
        let e = head(links);
        xa_xao_t21_defs_links_types(None, tail(links), if (pairp(e) && (xa_list_len(e) >= 6) && pairp(nth(5, e))) {
            xa_xao_t21_def_types(nth(5, e), acc)
        } else {
            acc
        })
    } else {
        acc
    }
}

/// Extracts the type-position worklist of one XIF1 metadata record `m` (a `__xa_newtype_meta` contributes its base type) for Pillar C validation and `t21` marker checks.
pub fn xa_xao_t21_meta_types(m: Val) -> Val {
    let mh = string_downcase(head(m).to_string());
    let ml = xa_list_len(m);
    if (mh == "__xa_type_meta") {
        let a0 = (if (ml >= 5) { vec![nth(4, m)] } else { None });
        if ((ml == 6) &&
            pairp(nth(5, m)) &&
            symbolp(head(nth(5, m))) &&
            (string_downcase((head(nth(5, m))).to_string()) == "ctr") &&
            pairp(tail(nth(5, m)))) {
            cons(nth(1, nth(5, m)), a0)
        } else {
            a0
        }
    } else if (mh == "__xa_struct_meta") {
        let a0 = (if ((ml >= 4) && pairp(nth(3, m))) { nth(3, m) } else { None });
        if ((ml >= 6) && pairp(nth(5, m))) {
            xa_append_fast(nth(5, m), a0)
        } else {
            a0
        }
    } else if (mh == "__xa_data_meta") {
        xa_xao_t21_data_types((if (ml >= 4) { nth(3, m) } else { None }), (if (ml >= 7) { nth(6, m) } else { None }), None)
    } else if ((mh == "__xa_trait_meta") || (mh == "__xa_trait_meta2")) {
        if (ml >= 5) {
            xa_xao_t21_tmethods_types(nth(4, m), None)
        } else {
            None
        }
    } else if (mh == "__xa_impl_meta2") {
        if (ml >= 6) {
            xa_xao_t21_binds_types(nth(5, m), None)
        } else {
            None
        }
    } else if (mh == "__xa_tgen_meta") {
        xa_xao_t21_defs_links_types((if (ml >= 4) { vec![nth(3, m)] } else { None }), (if (ml >= 5) { nth(4, m) } else { None }), None)
    } else if (mh == "__xa_pimpl_meta") {
        xa_xao_t21_defs_links_types((if (ml >= 7) { nth(6, m) } else { None }), (if (ml >= 8) { nth(7, m) } else { None }), None)
    } else if (mh == "__xa_tdef_meta") {
        xa_xao_t21_defs_links_types((if (ml >= 5) { vec![nth(4, m)] } else { None }), (if (ml >= 6) { nth(5, m) } else { None }), None)
    } else if (mh == "__xa_newtype_meta") {
        if (ml >= 5) {
            vec![nth(4, m)]
        } else {
            None
        }
    } else {
        None
    }
}

/// Validates any Pillar C compound lengths in metadata form `m` and returns true when `m` requires the `t21` marker.
pub fn xa_xao_t21_meta_needs_p(m: Val) -> Val {
    xa_xao_t21_types_chk(xa_xao_t21_meta_types(m), None)
}

/// Validates any Pillar C compound lengths in signature stub `st` and returns true when `st` requires the `t21` marker.
pub fn xa_xao_t21_stub_needs_p(st: Val) -> Val {
    xa_xao_t21_types_chk(xa_xao_t21_def_types(st, None), None)
}

/// Validates a `(xif-unit <index> <t21-p>)` producer boundary item.
pub fn xa_xao_t21_unit_ok_p(it: Val) -> Val {
    (
        pairp(tail(it)) &&
        (
            pairp(tail(tail(it))) &&
            (
                tail(tail(tail(it))).is_none() &&
                (
                    numberp(nth(1, it)) &&
                    (
                        (f64p(nth(1, it))).is_none() &&
                        ((nth(1, it) >= 0) && (al_eq(nth(2, it), true) || (nth(2, it)).is_none()))
                    )
                )
            )
        )
    )
}

/// Enforces that a Wave-T21 record belongs to a `(xif-unit <id> t)` producer group.
pub fn xa_xao_t21_chk_marker(need: Val, in_grp: Val, grp_id: Val, grp_t21: Val) -> Val {
    if (al_truthy(&(need)) && (in_grp.is_none() || grp_t21.is_none())) {
        panic!("{}", concat("cross-unit interface of ", concat((if al_truthy(&(in_grp)) { grp_id } else { "unknown" }), " uses Wave-T21 records without the t21 marker")));
    } else {
        true
    }
}

/// Validates one `(xif-meta m)` payload and rejects forged `t21` markers inside a `nil`-boundary group.
pub fn xa_xao_chk_meta_item_p(it: Val, in_grp: Val, grp_t21: Val) -> Val {
    if pairp(tail(it)) {
        if tail(tail(it)).is_none() {
            {
                let m = nth(1, it);
                if pairp(m) {
                    if symbolp(head(m)) {
                        {
                            let mh = string_downcase(head(m).to_string());
                            if (!(al_truthy(&(in_grp)) &&
                                    grp_t21.is_none() &&
                                    (mh == "__xa_xif_feat") &&
                                    (tail(m) == vec!["t21"]))) {
                                if (mh == "__xa_struct_meta") {
                                    true
                                } else {
                                    if (mh == "__xa_data_meta") {
                                        true
                                    } else {
                                        al_or(
                                            (if (mh == "__xa_data_base") { xa_xao_dbase_pin_ok_p(m) } else { None }),
                                            || al_or(
                                                (if (mh == "__xa_type_meta") { xa_ta_valid_meta_p(m) } else { None }),
                                                || al_or(
                                                    (if (mh == "__xa_mod_meta") { xa_mod_valid_meta_p(m) } else { None }),
                                                    || al_or(
                                                        (if al_truthy(&(xa_trmp_trait_meta_head_p(mh))) { xa_tr_valid_meta_p(m) } else { None }),
                                                        || al_or(
                                                            (if (mh == "__xa_tgen_meta") { xa_tgx_valid_meta_p(m) } else { None }),
                                                            || al_or(
                                                                (if (mh == "__xa_tgen_none") { xa_tgx_valid_none_p(m) } else { None }),
                                                                || al_or(
                                                                    (if al_truthy(&(xa_trxu_meta_p(m))) { xa_trxu_valid_meta_p(m) } else { None }),
                                                                    || al_or(
                                                                        (if (mh == "__xa_newtype_meta") { xa_nte_valid_meta_p(m) } else { None }),
                                                                        || (
                                                                            (mh == "__xa_xif_feat") &&
                                                                            ((tail(m) == vec!["t15"]) || ((tail(m) == vec!["t18"]) || (tail(m) == vec!["t21"])))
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
    } else {
        None
    }
}

/// Group-by-group validator for `xa-xao-chk-ifitems`: checks item shapes, grammar, and per-producer `t21` provenance.
pub fn xa_xao_chk_ifitems_grp(xs: Val, in_grp: Val, grp_id: Val, grp_t21: Val, seen_pre: Val) -> Val {
    if xs.is_none() {
        true
    } else if (!pairp(xs)) {
        panic!("{}", "Malformed XAO interface items");
    } else {
        let it = head(xs);
        if al_truthy(&(xa_xif_item_kind_p(it, "xif-unit"))) {
            if xa_xao_t21_unit_ok_p(it).is_none() {
                panic!("{}", "Malformed XAO interface unit item");
            } else if al_truthy(&(seen_pre)) {
                panic!("{}", "Malformed XAO interface items: item before first xif-unit boundary");
            } else {
                xa_xao_chk_ifitems_grp(tail(xs), true, (nth(1, it)).to_string(), (!((nth(2, it)).is_none())), None)
            }
        } else if al_truthy(&(xa_xif_item_kind_p(it, "xif-meta"))) {
            if al_truthy(&(xa_xao_chk_meta_item_p(it, in_grp, grp_t21))) {
                let neutral = xa_xif_dbase_pin_item_p(it);
                let _t21 = if al_truthy(&(neutral)) {
                    true
                } else {
                    xa_xao_t21_chk_marker(xa_xao_t21_meta_needs_p(nth(1, it)), in_grp, grp_id, grp_t21)
                };
                xa_xao_chk_ifitems_grp(tail(xs), in_grp, grp_id, grp_t21, (if (al_truthy(&(in_grp)) || al_truthy(&(neutral))) { seen_pre } else { true }))
            } else {
                panic!("{}", "Malformed XAO interface meta item");
            }
        } else if al_truthy(&(xa_xif_item_kind_p(it, "xif-sig"))) {
            if (pairp(tail(it)) &&
                pairp(tail(tail(it))) &&
                pairp(tail(tail(tail(it)))) &&
                tail(tail(tail(tail(it)))).is_none() &&
                stringp(nth(1, it)) &&
                numberp(nth(2, it)) &&
                al_truthy(&({
                    let st = nth(3, it);
                    if pairp(st) {
                        if symbolp(head(st)) {
                            if al_truthy(&({
                                    let sh = string_downcase(head(st).to_string());
                                    ((sh == "def") || (sh == "defun"))
                                })) {
                                if pairp(tail(st)) {
                                    if pairp(tail(tail(st))) {
                                        {
                                            let hdn = xa_def_hdr_name(nth(1, st));
                                            (symbolp(hdn) && (string_downcase(hdn.to_string()) == string_downcase(nth(1, it))))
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
                }))) {
                let _t21 = xa_xao_t21_chk_marker(xa_xao_t21_stub_needs_p(nth(3, it)), in_grp, grp_id, grp_t21);
                xa_xao_chk_ifitems_grp(tail(xs), in_grp, grp_id, grp_t21, (if al_truthy(&(in_grp)) { seen_pre } else { true }))
            } else {
                panic!("{}", "Malformed XAO interface sig item");
            }
        } else if al_truthy(&(xa_xif_item_kind_p(it, "xif-ustd"))) {
            if (pairp(tail(it)) && tail(tail(it)).is_none() && stringp(nth(1, it)) && ((nth(1, it)).len() > 0)) {
                xa_xao_chk_ifitems_grp(tail(xs), in_grp, grp_id, grp_t21, seen_pre)
            } else {
                panic!("{}", "Malformed XAO interface ustd item");
            }
        } else {
            panic!("{}", "Unknown XAO interface item");
        }
    }
}

/// Validate that every XAO interface item is a well-formed `(xif-unit ...)`, `(xif-meta ...)`, `(xif-sig ...)`, or `(xif-ustd ...)` tuple.
pub fn xa_xao_chk_ifitems(xs: Val) -> Val {
    xa_xao_chk_ifitems_grp(xs, None, None, None, None)
}

/// Drops `(xif-unit ...)` boundary items after group validation so downstream consumers see one flat item list.
pub fn xa_xao_drop_unit_items(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else if al_truthy(&(xa_xif_item_kind_p(head(xs), "xif-unit"))) {
        xa_xao_drop_unit_items(tail(xs), acc)
    } else {
        xa_xao_drop_unit_items(tail(xs), cons(head(xs), acc))
    }
}

/// Validate and unpack `(externs-alist [interface-items])`, failing closed on trailing forms or malformed items.
pub fn xa_xao_unpack_extforms(extforms: Val) -> Val {
    if extforms.is_none() {
        cons(None, None)
    } else if (!pairp(extforms)) {
        panic!("{}", "Malformed XAO extforms");
    } else if tail(extforms).is_none() {
        let _ok = xa_xao_chk_extalist(head(extforms));
        cons(head(extforms), None)
    } else if (pairp(tail(extforms)) && tail(tail(extforms)).is_none()) {
        let _ok1 = xa_xao_chk_extalist(head(extforms));
        let raw_items = head(tail(extforms));
        let _ok2 = xa_xao_chk_ifitems(raw_items);
        let items = xa_xao_abi_entry_stale_rebuild(xa_nte_items(raw_items));
        let _t18 = xa_tref_chk_items_t18(items, None, None);
        cons(head(extforms), items)
    } else {
        panic!("{}", "Malformed XAO extforms: unexpected trailing forms");
    }
}

/// Format AArch64 `(tag offset sym)` relocations as `XAO1` text lines.
pub fn xa_xao_fmt_rels_a64(rels: Val, acc: Val) -> Val {
    if rels.is_none() {
        acc
    } else {
        let r = head(rels);
        let ln = xa_cat5(nth(0, r), " ", (nth(1, r)).to_string(), " ", concat(xa_xao_esc(nth(2, r)), "\n"));
        xa_xao_fmt_rels_a64(tail(rels), cons(ln, acc))
    }
}

/// Serialize an AArch64 compiled object (with `ARCH aarch64` header) into `XAO1` text format.
pub fn xa_xao_format_a64(objid: Val, initsym: Val, tres: Val, gres: Val, mres: Val, cres: Val, expnames: Val, mod_: Val, user_text_end: Val) -> Val {
    let a0 = cons(xa_cat3("XAO1 ", objid, "\n"), None);
    let a0a = cons("ARCH aarch64\n", a0);
    let a1 = cons(xa_cat3("INIT ", initsym, "\n"), a0a);
    let a2 = cons(xa_cat3("TEXT_LEN ", head(tres).to_string(), "\n"), a1);
    let a3 = cons(xa_cat3("TEXT_HEX ", nth(1, tres), "\n"), a2);
    let a4 = xa_xao_fmt_defs("TEXT_DEF", nth(2, tres), a3);
    let a5 = xa_xao_fmt_rels_a64(nth(3, tres), a4);
    let a6 = cons(xa_cat3("GDATA_LEN ", head(gres).to_string(), "\n"), a5);
    let a7 = cons(xa_cat3("GDATA_HEX ", nth(1, gres), "\n"), a6);
    let a8 = xa_xao_fmt_defs("GDATA_DEF", nth(2, gres), a7);
    let a8b = cons(xa_cat3("MDATA_LEN ", head(mres).to_string(), "\n"), a8);
    let a8c = cons(xa_cat3("MDATA_HEX ", nth(1, mres), "\n"), a8b);
    let a8d = xa_xao_fmt_defs("MDATA_DEF", nth(2, mres), a8c);
    let a9 = cons(xa_cat3("CDATA_LEN ", head(cres).to_string(), "\n"), a8d);
    let a10 = cons(xa_cat3("CDATA_HEX ", nth(1, cres), "\n"), a9);
    let a11 = xa_xao_fmt_defs("CDATA_DEF", nth(2, cres), a10);
    let a12 = xa_xao_fmt_rels("CDATA_REL64", nth(3, cres), a11);
    let a13 = xa_xao_fmt_exports(expnames, mod_, a12);
    let a13b = xa_xao_fmt_btbl_funs(xa_cmod_xcmfunord(mod_), mod_, a13);
    let a13c = xa_xao_fmt_btbl_lams(xa_cmod_xcmdata(mod_), mod_, a13b);
    let a13d = xa_xao_fmt_user_text_end(user_text_end, a13c);
    let pubs = xa_shake_collect_pub(xa_cmod_xcmfunord(mod_), xa_cmod_xcmlocals(mod_), None);
    let __th_1 = a13d;
    let __th_2 = xa_xao_fmt_uniq_exports(pubs, xa_cmod_utbl(mod_), __th_1);
    let __th_3 = xa_xao_fmt_uniq_checked(mod_, __th_2);
    let __th_4 = xa_bor_fmt_xao(pubs, mod_, __th_3);
    let __th_5 = xa_trmp_fmt_cap_gid(pubs, mod_, objid, __th_4);
    let __th_6 = xa_xao_fmt_cap_checked(mod_, __th_5);
    let __th_7 = xa_xao_fmt_glob_flag(mod_, " ?xe ", "EFF_ESCAPE 1\n", __th_6);
    let __th_8 = xa_xao_fmt_glob_flag(mod_, " ?xi ", "PURE_IND_CALL 1\n", __th_7);
    let __th_9 = cons("END\n", __th_8);
    xa_join_rev(__th_9)
}

/// Extract the declared return counts (including single-value `-> T`) from sibling `xif-sig` interface stubs (expanding
/// `alias-metas` first) so AIR lowering knows extern arities; a stub without `->` records nothing (its count stays unknown).
pub fn xa_xao_a64_mv_ret_map(items: Val, alias_metas: Val, acc: Val) -> Val {
    if items.is_none() {
        acc
    } else {
        let it = head(items);
        if al_truthy(&(xa_xif_item_kind_p(it, "xif-sig"))) {
            let nm = string_downcase(nth(1, it));
            let stub0 = nth(3, it);
            let stub = if alias_metas.is_none() {
                stub0
            } else {
                {
                    let ex = xa_expand_type_aliases_if(vec![stub0], alias_metas);
                    if pairp(ex) {
                        head(ex)
                    } else {
                        stub0
                    }
                }
            };
            let sig = xa_split_defun_sig(tail(tail(tail(stub))));
            let rawret = (if al_truthy(&(head(sig))) { nth(1, sig) } else { None });
            let rc = (if al_truthy(&(head(sig))) { xa_air_l_ret_count_from_type(rawret) } else { 1 });
            let sname = if (pairp(tail(stub)) && symbolp(nth(1, stub))) {
                string_downcase((nth(1, stub)).to_string())
            } else {
                nm
            };
            let acc1 = (if al_truthy(&(head(sig))) { xa_sb_put(nm, rc, acc) } else { acc });
            let acc2 = (if (al_truthy(&(head(sig))) && (!(sname == nm))) { xa_sb_put(sname, rc, acc1) } else { acc1 });
            xa_xao_a64_mv_ret_map(tail(items), alias_metas, acc2)
        } else {
            xa_xao_a64_mv_ret_map(tail(items), alias_metas, acc)
        }
    }
}

/// Build the extern `(arity retcnt capmask)` signature table consumed by AIR lowering. An extern without a declared
/// return count (an untyped sibling whose inferred `values` arity is not exported) is dynamic (-1): its callers receive
/// through the MV marker exactly as for `funcall`, so a cross-unit `bind` sees every value a whole-program build does.
pub fn xa_xao_a64_ext_sigs_loop(extlist: Val, local_set: Val, mv_ret_map: Val, acc: Val) -> Val {
    if extlist.is_none() {
        acc
    } else {
        let ent = head(extlist);
        let sym_2 = head(ent);
        let raw = tail(ent);
        let ar = (if pairp(raw) { head(raw) } else { raw });
        let rest = (if pairp(raw) { tail(raw) } else { 0 });
        let crest = (if pairp(rest) { tail(rest) } else { 0 });
        let cmask0 = (if pairp(crest) { head(crest) } else { crest });
        let cmask = (if numberp(cmask0) { cmask0 } else { 0 });
        let nm = xa_xao_ext_name(sym_2);
        if (!((xa_sb_get(nm, local_set)).is_none())) {
            xa_xao_a64_ext_sigs_loop(tail(extlist), local_set, mv_ret_map, acc)
        } else {
            let mvh = xa_sb_get(nm, mv_ret_map);
            let rc = (if mvh.is_none() { -1 } else { tail(mvh) });
            xa_xao_a64_ext_sigs_loop(tail(extlist), local_set, mv_ret_map, xa_sb_put(nm, vec![ar, rc, cmask], acc))
        }
    }
}

/// Map external sibling function names to their cross-object `xfn:<name>` and `xclo:<name>` labels.
pub fn xa_xao_a64_ext_lbls_loop(extlist: Val, local_set: Val, acc: Val) -> Val {
    if extlist.is_none() {
        acc
    } else {
        let ent = head(extlist);
        let sym_2 = head(ent);
        let raw = tail(ent);
        let ar = (if pairp(raw) { head(raw) } else { raw });
        let nm = xa_xao_ext_name(sym_2);
        if (!((xa_sb_get(nm, local_set)).is_none())) {
            xa_xao_a64_ext_lbls_loop(tail(extlist), local_set, acc)
        } else {
            xa_xao_a64_ext_lbls_loop(tail(extlist), local_set, xa_sb_put(nm, vec![concat("xfn:", nm), concat("xclo:", nm), ar], acc))
        }
    }
}

/// Overlay local module function labels on top of the extern label map so local definitions shadow externs.
pub fn xa_xao_a64_overlay_map<Tk, Tv>(keys: Vec<Tk>, src: HashMap<Tk, Tv>, dst: HashMap<Tk, Tv>) -> HashMap<Tk, Tv> {
    if keys.is_none() {
        dst
    } else {
        let k = head(keys);
        let h = xa_sb_get(k, src);
        xa_xao_a64_overlay_map(tail(keys), src, (if h.is_none() { dst } else { xa_sb_put(k, tail(h), dst) }))
    }
}

/// Emit AArch64 branch trampolines for the five runtime-to-stdlib hooks when building the stdlib object.
pub fn xa_xao_opt_hooks_a64(local_set: Val, force_2: Val) -> Val {
    if (!(al_truthy(&(force_2)) || (!((xa_sb_get("xa-std-parse-lisp", local_set)).is_none())))) {
        None
    } else {
        vec![
            vec![sym("lbl"), "xfn___xa_parse_lisp"],
            vec![sym("b"), "xfn:xa-std-parse-lisp"],
            vec![sym("lbl"), "xfn___xa_format_sexp"],
            vec![sym("b"), "xfn:xa-std-format-sexp"],
            vec![sym("lbl"), "xfn___xa_format_program"],
            vec![sym("b"), "xfn:xa-std-format-program"],
            vec![sym("lbl"), "xfn___xa_sort_keys"],
            vec![sym("b"), "xfn:xa-std-sort-keys"],
            vec![sym("lbl"), "xfn___xa_f64_parse"],
            vec![sym("b"), "xfn:xa-std-f64-parse"]
        ]
    }
}

/// Compile AArch64 XAO functions sequentially for verified builds or below 32 functions, else via 8-way `pmap-vec`.
// local
fn xa_air_xao_a64_compile_par(funcs: Val, mod_data: Val, fn_lbl_map: Val, data_map: Val, cmod: Val, check_p: Val) -> Val {
    if (al_truthy(&(check_p)) || (xa_list_len(funcs) < 32)) {
        xa_be_a64_compile_mod_loop_opts(funcs, fn_lbl_map, data_map, cmod, None, check_p, None)
    } else {
        let cmodp = (if mod_data.is_none() { cmod } else { xa_air_preintern_data_loop(mod_data, cmod) });
        xa_be_a64_compile_mod_par(funcs, fn_lbl_map, data_map, cmodp, None, check_p)
    }
}

/// Compile one AArch64 incremental module through AIR lowering and AArch64 codegen into `XAO1` or `XAO7`.
// !caps: (!jit !io !try)
pub fn xa_compile_xao_a64_core_fmt(forms0: Val, objid: Val, extalist: Val, forcehooks: Val, ifitems: Val, xao7_p: Val, xme_p: Val) -> Val {
    let ifm = xa_xif_pick_item_metas(ifitems, None);
    let unit = xa_nt_unit(forms0, xme_p);
    let mforms = xa_expand_program_if(head(unit), ifm);
    let privmap = xa_mod_unit_privmap(head(unit), ifm, tail(unit));
    let _pchk = xa_check_pure_syntax(mforms);
    let no_tc = xa_cli_no_typecheck_p();
    let strict_tc = (if (objid == "std_") { None } else { xa_cli_strict_types_p() });
    let o2 = xa_cli_o2_p();
    let mod0a = xa_cmod_new();
    let cflags = if (al_truthy(&(no_tc)) || al_truthy(&(strict_tc))) {
        xa_cflags_with_tc(None, no_tc, strict_tc)
    } else {
        None
    };
    let mod0b = if (al_truthy(&(o2)) || al_truthy(&(no_tc)) || al_truthy(&(strict_tc))) {
        xa_cmod_upd(mod0a, _o2, vec![o2, None, None, cflags])
    } else {
        mod0a
    };
    let mod0 = xa_be_a64_cmod_with_dotprod(
        xa_be_a64_cmod_with_lse(
            xa_xao_cmod_fp_contract(xa_cmod_upd(mod0b, _objpfx, objid)),
            xa_be_a64_cli_lse_p()
        ),
        xa_be_a64_cli_dotprod_p()
    );
    let mod0e = xa_xao_seed_externs(extalist, mod0);
    let mod1a = xa_xif_scan_unit(mforms, objid, xa_tgx_ext_items(ifitems), ifm, privmap, mod0e);
    let _ffi = xa_ffi_validate_mod(mod1a);
    let gen_refs = xa_xao_gen_std_refs(xa_cmod_xcmfuns(mod1a));
    let mod1 = xa_rstl_lower_cmod(xa_xao_seed_gen_refs(gen_refs, mod1a));
    let mod1u = xa_check_unique_mod(xa_check_fn_caps_mod(mod1, None));
    let mod1s0 = xa_shake_mod(xa_trm_keep_impls(mod1u), None);
    let mod1s = if al_eq(xa_cmod_xcmfunord(mod1s0), xa_cmod_xcmfunord(mod1u)) {
        mod1s0
    } else {
        xa_check_fn_caps_mod(mod1s0, None)
    };
    let mod1f = xa_infer_fixparams(mod1s);
    let mres0 = if al_truthy(&(o2)) {
        xa_o2_mres_build(xa_cmod_xcmfunord(mod1f), xa_cmod_xcmfuns(mod1f), None)
    } else {
        None
    };
    let mod1ty0 = if al_truthy(&(o2)) {
        xa_air_prep_cmod_canon_tail(mod1f, mres0, true)
    } else {
        xa_infer_types_mod(mod1f)
    };
    let mod1ty = xa_xao_eta_wrap_effpoly_mod(mod1ty0);
    let local_set = xa_build_name_set(xa_cmod_xcmfunord(mod1ty), None);
    let extalist1 = xa_xao_gen_ref_externs(gen_refs, local_set, extalist);
    let alias_metas = xa_append_fast(ifm, xa_ta_own_metas(mforms, ifm));
    let mv_ret_map = xa_xao_a64_mv_ret_map(xa_tgx_ext_items(ifitems), alias_metas, HashMap::new());
    let ext_sigs = xa_xao_a64_ext_sigs_loop(extalist1, local_set, mv_ret_map, HashMap::new());
    let fn_lbl_map_ext = xa_xao_a64_ext_lbls_loop(extalist1, local_set, HashMap::new());
    let top_fn = xa_air_pick_top_fn_pfx(xa_cmod_xcmfuns(mod1ty), fn_lbl_map_ext, concat("xa_top_", objid), 0);
    let lr = xa_air_l_lower_mod_cmod_opts(mod1ty, top_fn, vec![concat("xao_", objid), true, ext_sigs]);
    let hmod = (if al_truthy(&(xa_air_err_p(lr))) { panic!("{}", tail(lr)) } else { tail(lr) });
    let mod_data = xa_air_mod_data(hmod);
    let fn_lbl_map_loc = xa_air_build_fn_lbl_map(mod1ty, top_fn);
    let fn_lbl_map0 = xa_xao_a64_overlay_map(map_keys(fn_lbl_map_loc), fn_lbl_map_loc, fn_lbl_map_ext);
    let data_map = xa_be_a64_build_data_map_loop(mod_data, HashMap::new());
    let lmod = xa_air_opt_compile_hmod(None, hmod);
    let verify_ir = xa_cli_verify_ir_p();
    let _verify = if al_truthy(&(verify_ir)) {
        xa_air_m4b_require_verified(xa_air_verify_mod_ext_opts(lmod, None, ext_sigs))
    } else {
        true
    };
    let lfuncs = xa_air_mod_funcs(lmod);
    let fn_lbl_map = xa_air_reg_lifted_lams_pfx_loop(lfuncs, fn_lbl_map0, objid, 0);
    let lam_dacc = xa_air_emit_lam_clos_loop(
        lfuncs,
        fn_lbl_map,
        top_fn,
        xa_cmod_xcmfuns(mod1ty),
        xa_cmod_xcmdata(mod1ty)
    );
    let cmod0b = xa_be_a64_cmod_set_data(mod1ty, lam_dacc);
    let f_sp = xa_air_split_top_fn(lfuncs, top_fn, xa_cmod_xcmfuns(cmod0b), None, None);
    let u_res = xa_air_xao_a64_compile_par(head(f_sp), mod_data, fn_lbl_map, data_map, cmod0b, verify_ir);
    let u_pl = (if al_truthy(&(xa_air_err_p(u_res))) { panic!("{}", tail(u_res)) } else { tail(u_res) });
    let u_irs = nth(0, u_pl);
    let cmod0c1 = xa_be_a64_cmod_reset_code(nth(1, u_pl));
    let t_res = if tail(f_sp).is_none() {
        xa_air_ok(vec![None, cmod0c1])
    } else {
        xa_air_xao_a64_compile_par(tail(f_sp), mod_data, fn_lbl_map, data_map, cmod0c1, verify_ir)
    };
    let t_pl = (if al_truthy(&(xa_air_err_p(t_res))) { panic!("{}", tail(t_res)) } else { tail(t_res) });
    let t_irs = nth(0, t_pl);
    let cmod0c = xa_be_a64_cmod_reset_code(nth(1, t_pl));
    let hook_ir = xa_xao_opt_hooks_a64(local_set, forcehooks);
    let initlbl = concat("xa_init_", objid);
    let ipr = xa_be_a64_init_program_ir_as(initlbl, true, cmod0c, top_fn, fn_lbl_map);
    let mod5 = head(ipr);
    let init_ir = tail(ipr);
    let bt_end_lbl = concat(objid, "xbt_end");
    let code_forms = reverse(
        xa_rev_prepend(
            init_ir,
            xa_rev_prepend(
                hook_ir,
                xa_be_a64_flatten_irs(t_irs, cons(vec![sym("lbl"), bt_end_lbl], xa_be_a64_flatten_irs(u_irs, None)))
            )
        )
    );
    let tres0 = if al_truthy(&(xao7_p)) {
        xa_be_a64_enc_text_xao_bin(code_forms)
    } else {
        xa_be_a64_enc_text_xao(code_forms)
    };
    let ute_pr = xa_xao_extract_user_text_end(nth(2, tres0), bt_end_lbl, None);
    let user_text_end = head(ute_pr);
    let tres = vec![nth(0, tres0), nth(1, tres0), tail(ute_pr), nth(3, tres0)];
    let g2 = xa_emit_data_bigslots(reverse(xa_cmod_xcmbigord(mod5)), mod5, None);
    let g3 = xa_emit_data_quoslots(reverse(xa_cmod_xcmquos(mod5)), mod5, g2);
    let g4 = xa_emit_data_symslots(reverse(xa_cmod_xcmsymord(mod5)), mod5, g3);
    let ga = xa_be_a64_x86data_to_a64_loop(reverse(g4), None);
    let gres = (if al_truthy(&(xao7_p)) { xa_be_a64_enc_data_xao_bin(ga) } else { xa_be_a64_enc_data_xao(ga) });
    let m1 = xa_emit_data_globs(reverse(xa_cmod_xcmglobord(mod5)), mod5, None);
    let ma = xa_be_a64_x86data_to_a64_loop(reverse(m1), None);
    let mres = (if al_truthy(&(xao7_p)) { xa_be_a64_enc_data_xao_bin(ma) } else { xa_be_a64_enc_data_xao(ma) });
    let c1 = xa_emit_data_symstrs(reverse(xa_cmod_xcmsymord(mod5)), mod5, None);
    let c2 = xa_emit_data_bigstrs(reverse(xa_cmod_xcmbigord(mod5)), mod5, c1);
    let c3 = xa_emit_data_strs(reverse(xa_cmod_xcmstrord(mod5)), mod5, c2);
    let c4 = xa_rev_prepend(reverse(xa_cmod_xcmdata(mod5)), c3);
    let c5 = xa_emit_data_fnclos(xa_cmod_xcmfunord(mod5), mod5, c4);
    let ca = xa_be_a64_x86data_to_a64_loop(reverse(c5), None);
    let cres = (if al_truthy(&(xao7_p)) { xa_be_a64_enc_data_xao_bin(ca) } else { xa_be_a64_enc_data_xao(ca) });
    let expnames = xa_export_names_for(mod5);
    xa_xao_abi_desc_emit(mod5, lmod, xao7_p, if al_truthy(&(xao7_p)) {
        xa_xao7_format(objid, initlbl, None, tres, gres, mres, cres, expnames, mod5, true, user_text_end)
    } else {
        xa_xao_format_a64(objid, initlbl, tres, gres, mres, cres, expnames, mod5, user_text_end)
    })
}

/// Compile one AArch64 module into `XAO1` text format.
// !caps: (!jit !io !try)
pub fn xa_compile_xao_a64_core(forms0: Val, objid: Val, extalist: Val, forcehooks: Val, ifitems: Val) -> Val {
    xa_compile_xao_a64_core_fmt(forms0, objid, extalist, forcehooks, ifitems, None, None)
}

/// Compile one AArch64 module into `XAO7` binary format.
// !caps: (!jit !io !try)
pub fn xa_compile_xao7_a64_core(forms0: Val, objid: Val, extalist: Val, forcehooks: Val, ifitems: Val) -> Val {
    xa_compile_xao_a64_core_fmt(forms0, objid, extalist, forcehooks, ifitems, true, None)
}

/// Compile the AIR-based AArch64 runtime (with trampolines and JIT symtab) into `_runtime` `XAO1` or `XAO7`.
// !caps: (!io !try)
pub fn xa_compile_rt_xao_a64_fmt(xao7_p: Val) -> Val {
    let rt_pr = xa_air_rt_full_mod_and_lbl_map("aarch64");
    let rt_mod = head(rt_pr);
    let rt_fn_lbl_map = tail(rt_pr);
    let cmod0 = xa_be_a64_cmod_with_dotprod(
        xa_be_a64_cmod_with_lse(xa_cmod_upd(xa_cmod_new(), _objpfx, "_rt_"), xa_be_a64_cli_lse_p()),
        xa_be_a64_cli_dotprod_p()
    );
    let rt_res = xa_be_a64_compile_mod_par_opts(rt_mod, rt_fn_lbl_map, cmod0, None, true, None, None);
    let rt_pl = (if al_truthy(&(xa_air_err_p(rt_res))) { panic!("{}", tail(rt_res)) } else { tail(rt_res) });
    let rt_irs = nth(0, rt_pl);
    let cmod1 = xa_be_a64_cmod_reset_code(nth(1, rt_pl));
    let rt_code = reverse(xa_be_a64_flatten_irs(rt_irs, xa_rev_prepend(xa_be_a64_trampoline_ir(), None)));
    let bclo_refs = map_keys(xa_air_rt_bclo_table());
    let extra_c = xa_be_a64_x86data_to_a64_loop(
        reverse(
            xa_rev_prepend(
                reverse(xa_cmod_xcmdata(cmod1)),
                xa_emit_data_strs(reverse(xa_cmod_xcmstrord(cmod1)), cmod1, None)
            )
        ),
        None
    );
    let rt_data0 = xa_append_fast(xa_be_a64_rt_data_for_opts(bclo_refs, None), extra_c);
    let def_lbls = {
        let __th_1 = xa_sb_put("xa_bss_base", true, HashMap::new());
        let __th_2 = xa_be_a64_collect_lbls_into(rt_code, __th_1);
        xa_be_a64_collect_lbls_into(rt_data0, __th_2)
    };
    let jit_syms = xa_air_rt_filter_defined_syms(xa_air_rt_jit_syms_from(rt_fn_lbl_map), def_lbls, None);
    let rt_data = xa_append_fast(xa_be_a64_rt_data_for_opts(bclo_refs, jit_syms), extra_c);
    let tres = if al_truthy(&(xao7_p)) {
        xa_be_a64_enc_text_xao_bin(rt_code)
    } else {
        xa_be_a64_enc_text_xao(rt_code)
    };
    let gres = vec![0, "", None, None];
    let mres = vec![0, "", None, None];
    let cres = if al_truthy(&(xao7_p)) {
        xa_be_a64_enc_data_xao_bin(rt_data)
    } else {
        xa_be_a64_enc_data_xao(rt_data)
    };
    if al_truthy(&(xao7_p)) {
        xa_xao7_format("_runtime", None, true, tres, gres, mres, cres, None, xa_cmod_new(), true, 0)
    } else {
        xa_xao_format_a64("_runtime", "NONE", tres, gres, mres, cres, None, xa_cmod_new(), 0)
    }
}

/// Compile the AArch64 runtime into `XAO1` text format.
// !caps: (!io !try)
pub fn xa_compile_rt_xao_a64() -> Val {
    xa_compile_rt_xao_a64_fmt(None)
}

/// Compile the AArch64 runtime into `XAO7` binary format.
// !caps: (!io !try)
pub fn xa_compile_rt_xao7_a64() -> Val {
    xa_compile_rt_xao_a64_fmt(true)
}

/// Compile the embedded standard library for AArch64 into a `std_` `XAO1` object.
// !caps: (!jit !io !try)
pub fn xa_compile_stdlib_xao_a64() -> Val {
    xa_compile_xao_a64_core(xa_std_embedded_forms(), "std_", None, true, None)
}

/// Compile the embedded standard library for AArch64 into a `std_` `XAO7` object.
// !caps: (!jit !io !try)
pub fn xa_compile_stdlib_xao7_a64() -> Val {
    xa_compile_xao7_a64_core(xa_std_embedded_forms(), "std_", None, true, None)
}

/// Public entrypoint compiling user forms and optional extern/interface metadata into an AArch64 `XAO1` object.
// !caps: (!jit !io !try)
pub fn xa_compile_xao_a64(forms: Val, objid: Val, extforms: Val) -> Val {
    let u = xa_xao_unpack_extforms(extforms);
    xa_compile_xao_a64_core(forms, objid, head(u), None, tail(u))
}

/// Public entrypoint compiling user forms and optional extern/interface metadata into an AArch64 `XAO7` object.
// !caps: (!jit !io !try)
pub fn xa_compile_xao7_a64(forms: Val, objid: Val, extforms: Val) -> Val {
    let u = xa_xao_unpack_extforms(extforms);
    xa_compile_xao7_a64_core(forms, objid, head(u), None, tail(u))
}

/// `--fp-contract=fast|off` value after the compiler's `--` delimiter, "fast" or "off", or nil when absent (also in
/// Stage-0, where sys-argv is unavailable).
// !caps: (!io !try)
pub fn xa_cli_fp_contract() -> Val {
    let r = xa_try(
        (|| {
            sys_argv()
        })
    );
    if (al_eq(al_at(r, 0), sym("ok")) && pairp(al_at(r, 1))) {
        xa_cli_fp_contract_loop(xa_obj_cli_after_dd(tail(al_at(r, 1))), None)
    } else {
        None
    }
}

/// Last `--fp-contract=` value among the delimited driver flags `av`, or `v`.
pub fn xa_cli_fp_contract_loop(av: Val, v: Val) -> Val {
    if av.is_none() {
        v
    } else if (head(av) == "--fp-contract=fast") {
        xa_cli_fp_contract_loop(tail(av), "fast")
    } else if (head(av) == "--fp-contract=off") {
        xa_cli_fp_contract_loop(tail(av), "off")
    } else {
        xa_cli_fp_contract_loop(tail(av), v)
    }
}

/// Cache-key and cmod record component of the float-contraction mode: "" for the default (off), so every existing key
/// and object stays byte-identical, else `fp-contract=fast` (alien-link adds the same text as its `+fp-contract=fast`
/// build-mode suffix, which keys the XAO cache).
pub fn xa_xao_fp_contract_key(mode: Val) -> Val {
    if (mode == "fast") {
        "fp-contract=fast"
    } else {
        ""
    }
}

/// Apply explicit float-contraction mode (`"fast"` or `"off"`, nil falls back to `xa-cli-fp-contract`) to `cmod`.
// !caps: (!io !try)
pub fn xa_xao_cmod_fp_contract_mode(cmod: Val, mode: Val) -> Val {
    let eff = (if stringp(mode) { mode } else { xa_cli_fp_contract() });
    let k = xa_xao_fp_contract_key(eff);
    if (k == "") {
        cmod
    } else {
        xa_cmod_set_cflags(cmod, xa_xao_cflags_put11(xa_cmod_cflags(cmod), 0, k, None))
    }
}

/// XAO unit module `cmod` carrying the `--fp-contract` key as slot 11 of its compiler flags (read back by
/// xa-cmod-fp-contract-key); the default (off) returns `cmod` itself, so every object stays byte-identical.
// !caps: (!io !try)
pub fn xa_xao_cmod_fp_contract(cmod: Val) -> Val {
    xa_xao_cmod_fp_contract_mode(cmod, None)
}

/// Compiler flags `cf` padded with nil to 11 slots, then `k` as slot 11 (any later slots are dropped).
pub fn xa_xao_cflags_put11(cf: Val, i: Val, k: Val, acc: Val) -> Val {
    if (i == 11) {
        reverse(cons(k, acc))
    } else {
        xa_xao_cflags_put11((if pairp(cf) { tail(cf) } else { None }), al_wrap((i + 1)), k, cons((if pairp(cf) { head(cf) } else { None }), acc))
    }
}

/// Float-contraction key a module was compiled under: `fp-contract=fast`, or "" for the default (off).
pub fn xa_cmod_fp_contract_key(cmod: Val) -> Val {
    let k = xa_nth_safe(11, xa_cmod_cflags(cmod));
    if stringp(k) {
        k
    } else {
        ""
    }
}

/// Formatted XAO object `obj` (XAO1 text or XAO7 bytes per `xao7-p`) extended with the `(abi-desc ...)` records of the
/// finalized guard-eliding workers of `lmod`, through B's xa-air-dual-abi-desc; returns `obj` itself while none exist.
pub fn xa_xao_abi_desc_emit(cmod: Val, lmod: Val, xao7_p: Val, obj: Val) -> Val {
    xa_air_dual_abi_desc(cmod, lmod, xao7_p, obj)
}

/// Interface items an XAO unit compiles against, after C's stale-record check (src/xa_comp_mod_iface.aln) drops every
/// XIF1 `abi-entry` record that went stale, so the importer is rebuilt once with the record disabled; the stub keeps all.
pub fn xa_xao_abi_entry_stale_rebuild(items: Val) -> Val {
    xa_xif_abi_entry_stale_items(items)
}

/// Verify that `s` is a valid 64-character lowercase hexadecimal digest.
pub fn xa_mc_hex64_loop(s: Val, i: Val) -> Val {
    if (i >= 64) {
        true
    } else {
        let c = al_at(s, i);
        if (((c >= 48) && (c <= 57)) || ((c >= 97) && (c <= 102))) {
            xa_mc_hex64_loop(s, al_wrap((i + 1)))
        } else {
            None
        }
    }
}

/// Return true when `s` is a 64-char lowercase hex string (verified compiler fingerprint).
pub fn xa_mc_valid_fp_p(s: Val) -> Val {
    (if stringp(s) { (if (s.len() == 64) { xa_mc_hex64_loop(s, 0) } else { None }) } else { None })
}

/// Verify that `mc-dir` is a private, searchable mode-0700 non-symlink directory.
// !caps: (!fs-ro !try)
pub fn xa_mc_dir_safe_p(mc_dir: Val) -> Val {
    let r = xa_try(
        (|| {
            let st = sys_lstat(mc_dir);
            if pairp(st) {
                if al_truthy(&(nth(3, st))) {
                    (((nth(2, st) & 4095) == 448) && pairp(sys_lstat(concat(mc_dir, "/."))))
                } else {
                    None
                }
            } else {
                None
            }
        })
    );
    (al_eq(al_at(r, 0), sym("ok")) && (!((al_at(r, 1)).is_none())))
}

/// Read a random kernel UUID for unpredictable private temp filenames, or nil if unavailable.
// !caps: (!fs-ro !try)
pub fn xa_mc_rand_uuid() -> Val {
    let r = xa_try(
        (|| {
            read_file("/proc/sys/kernel/random/uuid")
        })
    );
    if (al_eq(al_at(r, 0), sym("ok")) && stringp(al_at(r, 1)) && ((al_at(r, 1)).len() >= 36)) {
        (&(al_at(r, 1))[0..36] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    } else {
        None
    }
}

/// Read and verify a private 0600 `ALNMC2` cache entry bound to `key`; returns `(hit . forms)` or nil.
// !caps: (!fs-ro !try)
pub fn xa_modcache_read(path: Val, key: Val) -> Val {
    let sr = xa_try(
        (|| {
            sys_lstat(path)
        })
    );
    if (!(al_eq(al_at(sr, 0), sym("ok")) &&
        pairp(al_at(sr, 1)) &&
        (nth(2, al_at(sr, 1)) == 33152) &&
        (head(al_at(sr, 1)) <= 33554432))) {
        None
    } else {
        let r = xa_try(
            (|| {
                read_file(path)
            })
        );
        if (!(al_eq(al_at(r, 0), sym("ok")) && stringp(al_at(r, 1)))) {
            None
        } else {
            let raw = al_at(r, 1);
            let n = raw.len();
            if ((n < 74) ||
                (!((&raw[0..7] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "ALNMC2\n")) ||
                (!(al_at(raw, 71) == 10))) {
                None
            } else {
                let csum = (&raw[7..71] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
                let payload = (&raw[72..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
                let want = xa_xif_sha256_hex(concat("ALNMC2-SUM\n", concat(key, concat("\n", payload))));
                if (!(want == csum)) {
                    None
                } else {
                    let pr = xa_std_parse_lisp_try(payload);
                    if (al_eq(al_at(pr, 0), sym("ok")) && pairp(al_at(pr, 1)) && (tail(al_at(pr, 1))).is_none()) {
                        cons(sym("hit"), head(al_at(pr, 1)))
                    } else {
                        None
                    }
                }
            }
        }
    }
}

/// Atomically write a key-bound mode-0600 `ALNMC2` cache entry via random UUID temp inside private `mc-dir`.
// !caps: (!fs !exec !try)
pub fn xa_modcache_write(mc_dir: Val, path: Val, key: Val, payload: Val) -> Val {
    let id = xa_mc_rand_uuid();
    if id.is_none() {
        None
    } else {
        let csum = xa_xif_sha256_hex(concat("ALNMC2-SUM\n", concat(key, concat("\n", payload))));
        let body = concat("ALNMC2\n", concat(csum, concat("\n", payload)));
        let tmp = concat(mc_dir, concat("/.tmp.", concat(id, ".mc2")));
        let wr = xa_try(
            (|| {
                let r = sys_exec(
                    vec!["/bin/sh", "-c", "umask 077; cat > \"$1\" && mv -f -- \"$1\" \"$2\"", "_", tmp, path],
                    body
                );
                (head(r) == 0)
            })
        );
        if (al_eq(al_at(wr, 0), sym("ok")) && al_truthy(&(al_at(wr, 1)))) {
            true
        } else {
            xa_try(
                (|| {
                    sys_unlink(tmp)
                })
            );
            None
        }
    }
}

/// Scan a vector's elements onto the explicit non-finite `f64` check worklist.
// local
fn xa_mc_push_vec(v: Val, i: Val, n: Val, stk: Val) -> Val {
    if (i >= n) {
        stk
    } else {
        xa_mc_push_vec(v, al_wrap((i + 1)), n, cons(al_vec_ref(v, i), stk))
    }
}

/// Return true if `stk` contains any non-finite `f64` (`+Inf`, `-Inf`, `NaN`) that `xa-std-format-sexp` cannot round-trip.
// local
fn xa_mc_nonfinite_f64_p(stk: Val) -> Val {
    if stk.is_none() {
        None
    } else {
        let x = head(stk);
        let rem = tail(stk);
        if f64p(x) {
            if ((x - x) == f64(0)) {
                xa_mc_nonfinite_f64_p(rem)
            } else {
                true
            }
        } else if pairp(x) {
            xa_mc_nonfinite_f64_p(cons(head(x), cons(tail(x), rem)))
        } else if vecp(x) {
            xa_mc_nonfinite_f64_p(xa_mc_push_vec(x, 0, x.len(), rem))
        } else {
            xa_mc_nonfinite_f64_p(rem)
        }
    }
}

/// Read parsed forms for one file `fpath`, using the SHA-256 content-addressed cache under `mc-dir`.
// !caps: (!fs !exec !try)
pub fn xa_modcache_read_forms_file(mc_dir: Val, comp_fp: Val, fpath: Val) -> Val {
    let raw = read_file(fpath);
    let src_h = xa_xif_sha256_hex(raw);
    let key = xa_xif_sha256_hex(concat("ALNMC2-FORMS\n", concat(comp_fp, concat("\n", concat(raw.len().to_string(), concat("\n", src_h))))));
    let cpath = concat(mc_dir, concat("/pf_", concat(key, ".mc2")));
    let hit = xa_modcache_read(cpath, key);
    if (pairp(hit) && al_eq(head(hit), sym("hit"))) {
        tail(hit)
    } else {
        let forms = xa_std_parse_lisp(raw);
        if xa_mc_nonfinite_f64_p(vec![forms]).is_none() {
            xa_modcache_write(mc_dir, cpath, key, xa_std_format_sexp(forms));
        }
        forms
    }
}

/// Read and concatenate parsed forms across `paths`, using the content-addressed `mc-dir` cache per file.
// !caps: (!fs !exec !try)
pub fn xa_modcache_read_forms_loop(mc_dir: Val, comp_fp: Val, paths: Val, acc: Val) -> Val {
    if paths.is_none() {
        acc
    } else {
        let fs = xa_modcache_read_forms_file(mc_dir, comp_fp, head(paths));
        xa_modcache_read_forms_loop(mc_dir, comp_fp, tail(paths), xa_append_fast(acc, fs))
    }
}

