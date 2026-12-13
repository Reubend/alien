// [Alien pure view (rust) | 164 fns, 0 structs | 1 effectful]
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

/// Construct a unified relocatable object bundle consumed by ELF64 and Mach-O emitters.
pub fn xa_obj_mk_bundle(arch: Val, os: Val, obj_fmt: Val, lib_p: Val, lib_pfx: Val, minos: Val, sdk: Val, text_bytes: Val, data_bytes: Val, bss_size: Val, text_relocs: Val, data_relocs: Val, local_defs: Val, global_defs: Val, ext_syms: Val) -> Val {
    vec![
        arch,
        os,
        obj_fmt,
        lib_p,
        lib_pfx,
        minos,
        sdk,
        text_bytes,
        data_bytes,
        bss_size,
        text_relocs,
        data_relocs,
        local_defs,
        global_defs,
        ext_syms
    ]
}

/// Accessors for ObjBundle fields (arch..ext-syms).
pub fn xa_obj_b_arch(b: Val) -> Val {
    nth(0, b)
}

/// Return the OS name string ("linux", "darwin", "ios", "ios-sim") of an ObjBundle.
pub fn xa_obj_b_os(b: Val) -> Val {
    nth(1, b)
}

/// Return the object format string ("elf64" or "macho64") of an ObjBundle.
pub fn xa_obj_b_fmt(b: Val) -> Val {
    nth(2, b)
}

/// Return non-nil when the ObjBundle targets library mode (--lib).
pub fn xa_obj_b_lib_p(b: Val) -> Val {
    nth(3, b)
}

/// Return the --lib-prefix string for lifecycle symbol exports.
pub fn xa_obj_b_lib_pfx(b: Val) -> Val {
    nth(4, b)
}

/// Return the packed Apple minos version (major<<16 | minor<<8 | patch) or 0.
pub fn xa_obj_b_minos(b: Val) -> Val {
    nth(5, b)
}

/// Return the packed Apple sdk version (major<<16 | minor<<8 | patch) or 0.
pub fn xa_obj_b_sdk(b: Val) -> Val {
    nth(6, b)
}

/// Return the raw .text byte list/vector of an ObjBundle.
pub fn xa_obj_b_text(b: Val) -> Val {
    nth(7, b)
}

/// Return the raw .data byte list/vector of an ObjBundle.
pub fn xa_obj_b_data(b: Val) -> Val {
    nth(8, b)
}

/// Return the .bss byte size of an ObjBundle.
pub fn xa_obj_b_bss(b: Val) -> Val {
    nth(9, b)
}

/// Return the list of text-section relocation descriptors.
pub fn xa_obj_b_trelocs(b: Val) -> Val {
    nth(10, b)
}

/// Return the list of data-section 64-bit pointer relocation descriptors.
pub fn xa_obj_b_drelocs(b: Val) -> Val {
    nth(11, b)
}

/// Return the list of local symbol definitions (required for every internal reloc target).
pub fn xa_obj_b_locals(b: Val) -> Val {
    nth(12, b)
}

/// Return the list of global exported symbol definitions (unprefixed logical C names).
pub fn xa_obj_b_globals(b: Val) -> Val {
    nth(13, b)
}

/// Return the deduplicated list of external undefined C symbol names (unprefixed).
pub fn xa_obj_b_exts(b: Val) -> Val {
    nth(14, b)
}

/// Construct one .text relocation record: (off kind sym-kind sym-name addend next-off).
pub fn xa_obj_mk_treloc(off: Val, kind: Val, sym_kind: Val, sym_name: Val, addend: Val, next_off: Val) -> Val {
    vec![off, kind, sym_kind, sym_name, addend, next_off]
}

/// Return the byte offset inside .text of a text relocation record.
pub fn xa_obj_tr_off(r: Val) -> Val {
    head(r)
}

/// Return the relocation kind symbol (x64-plt32, x64-pc32, a64-call26, a64-adrp, etc.).
pub fn xa_obj_tr_kind(r: Val) -> Val {
    head(tail(r))
}

/// Return the target section/binding symbol (ext, text, data, bss).
pub fn xa_obj_tr_skind(r: Val) -> Val {
    head(tail(tail(r)))
}

/// Return the logical target symbol name string.
pub fn xa_obj_tr_sname(r: Val) -> Val {
    head(tail(tail(tail(r))))
}

/// Return the signed byte addend of a text relocation record.
pub fn xa_obj_tr_addend(r: Val) -> Val {
    head(tail(tail(tail(tail(r)))))
}

/// Return the byte offset of the instruction immediately following this relocation.
pub fn xa_obj_tr_nextoff(r: Val) -> Val {
    head(tail(tail(tail(tail(tail(r))))))
}

/// Construct one .data 64-bit pointer relocation record: (off sym-kind sym-name addend).
pub fn xa_obj_mk_dreloc(off: Val, sym_kind: Val, sym_name: Val, addend: Val) -> Val {
    vec![off, sym_kind, sym_name, addend]
}

/// Return the byte offset inside .data of a data relocation record.
pub fn xa_obj_dr_off(r: Val) -> Val {
    head(r)
}

/// Return the target section/binding symbol (ext, text, data, bss).
pub fn xa_obj_dr_skind(r: Val) -> Val {
    head(tail(r))
}

/// Return the logical target symbol name string.
pub fn xa_obj_dr_sname(r: Val) -> Val {
    head(tail(tail(r)))
}

/// Return the signed byte addend of a data relocation record.
pub fn xa_obj_dr_addend(r: Val) -> Val {
    head(tail(tail(tail(r))))
}

/// Construct one symbol definition record: (name sec off size kind).
pub fn xa_obj_mk_sym(name: Val, sec: Val, off: Val, size: Val, kind: Val) -> Val {
    vec![name, sec, off, size, kind]
}

/// Return the symbol name string of a symbol definition record.
pub fn xa_obj_sym_name(s: Val) -> Val {
    head(s)
}

/// Return the section symbol (text, data, bss) of a symbol definition record.
pub fn xa_obj_sym_sec(s: Val) -> Val {
    head(tail(s))
}

/// Return the section-relative byte offset of a symbol definition record.
pub fn xa_obj_sym_off(s: Val) -> Val {
    head(tail(tail(s)))
}

/// Return the byte size of a symbol definition record.
pub fn xa_obj_sym_size(s: Val) -> Val {
    head(tail(tail(tail(s))))
}

/// Return the symbol kind (func or obj) of a symbol definition record.
pub fn xa_obj_sym_kind(s: Val) -> Val {
    head(tail(tail(tail(tail(s)))))
}

/// Return the optional human-readable display name of a symbol definition record, falling back to its internal name.
pub fn xa_obj_sym_display_name(s: Val) -> Val {
    let t5 = tail(tail(tail(tail(tail(s)))));
    if pairp(t5) {
        head(t5)
    } else {
        head(s)
    }
}

/// Map a relocation target label to its object-file symbol name: numeric AIR block labels (catch-return handlers,
/// jump-table arms) become local `.Lxa_blk_<n>` symbols, string labels keep their name.
pub fn xa_obj_lbl_name(lbl: Val) -> Val {
    if stringp(lbl) {
        lbl
    } else {
        concat(".Lxa_blk_", lbl.to_string())
    }
}

/// Return the section offset recorded for lbl in a label map whose values are offsets or (offset . extra) pairs.
pub fn xa_obj_lbl_off(m: Val, lbl: Val) -> Val {
    let info = m.get(lbl);
    if pairp(info) {
        head(info)
    } else {
        info
    }
}

/// Add one local def for numeric block label nm (text if text-m holds it, else data) unless seen already.
pub fn xa_obj_num_lbl_def(nm: Val, text_m: Val, data_m: Val, seen: Val, defs: Val) -> Val {
    if seen.contains_key(nm) {
        defs
    } else if text_m.contains_key(nm) {
        cons(
            xa_obj_mk_sym(xa_obj_lbl_name(nm), sym("text"), xa_obj_lbl_off(text_m, nm), 0, sym("func")),
            defs
        )
    } else if data_m.contains_key(nm) {
        cons(
            xa_obj_mk_sym(xa_obj_lbl_name(nm), sym("data"), xa_obj_lbl_off(data_m, nm), 0, sym("obj")),
            defs
        )
    } else {
        panic!("{}", concat("xa-obj: relocation against undefined block label ", nm.to_string()));
    }
}

/// Rename numeric block-label targets of text relocations to `.Lxa_blk_<n>`, collecting one local def per label.
/// Returns (renamed-relocs new-defs seen).
pub fn xa_obj_map_num_trelocs(rels: Val, text_m: Val, data_m: Val, seen: Val, defs: Val, acc: Val) -> Val {
    if rels.is_none() {
        vec![reverse(acc), defs, seen]
    } else {
        let r = head(rels);
        let nm = xa_obj_tr_sname(r);
        if stringp(nm) {
            xa_obj_map_num_trelocs(tail(rels), text_m, data_m, seen, defs, cons(r, acc))
        } else {
            xa_obj_map_num_trelocs(tail(rels), text_m, data_m, map_put(seen, nm, true), xa_obj_num_lbl_def(nm, text_m, data_m, seen, defs), cons(
                xa_obj_mk_treloc(xa_obj_tr_off(r), xa_obj_tr_kind(r), xa_obj_tr_skind(r), xa_obj_lbl_name(nm), xa_obj_tr_addend(r), xa_obj_tr_nextoff(r)),
                acc
            ))
        }
    }
}

/// Data-relocation twin of xa-obj-map-num-trelocs. Returns (renamed-relocs new-defs seen).
pub fn xa_obj_map_num_drelocs(rels: Val, text_m: Val, data_m: Val, seen: Val, defs: Val, acc: Val) -> Val {
    if rels.is_none() {
        vec![reverse(acc), defs, seen]
    } else {
        let r = head(rels);
        let nm = xa_obj_dr_sname(r);
        if stringp(nm) {
            xa_obj_map_num_drelocs(tail(rels), text_m, data_m, seen, defs, cons(r, acc))
        } else {
            xa_obj_map_num_drelocs(tail(rels), text_m, data_m, map_put(seen, nm, true), xa_obj_num_lbl_def(nm, text_m, data_m, seen, defs), cons(
                xa_obj_mk_dreloc(xa_obj_dr_off(r), xa_obj_dr_skind(r), xa_obj_lbl_name(nm), xa_obj_dr_addend(r)),
                acc
            ))
        }
    }
}

/// Emit little-endian unsigned 16-bit integer bytes onto reversed byte accumulator.
pub fn xa_obj_elf_push_u16(v: Val, acc: Val) -> Val {
    cons(((v >> 8) & 255), cons((v & 255), acc))
}

/// Emit little-endian unsigned 32-bit integer bytes onto reversed byte accumulator.
pub fn xa_obj_elf_push_u32(v: Val, acc: Val) -> Val {
    let __th_1 = acc;
    let __th_2 = cons((v & 255), __th_1);
    let __th_3 = cons(((v >> 8) & 255), __th_2);
    let __th_4 = cons(((v >> 16) & 255), __th_3);
    cons(((v >> 24) & 255), __th_4)
}

/// Emit little-endian 64-bit integer (signed or unsigned, including negative addends) onto reversed byte accumulator.
pub fn xa_obj_elf_push_u64(v: Val, acc: Val) -> Val {
    if ((v >= 0) && (v <= 1152921504606846975)) {
        let lo = (v & 4294967295);
        let hi = (v >> 32);
        xa_obj_elf_push_u32(hi, xa_obj_elf_push_u32(lo, acc))
    } else {
        let u = (if (v < 0) { (v + 18446744073709551616i128) } else { v });
        let lo = al_mod(u, 4294967296);
        let hi = al_mod(al_div((u - lo), 4294967296), 4294967296);
        xa_obj_elf_push_u32(hi, xa_obj_elf_push_u32(lo, acc))
    }
}

/// Emit n zero bytes onto reversed byte accumulator.
pub fn xa_obj_elf_push_zeros(n: Val, acc: Val) -> Val {
    if (n <= 0) {
        acc
    } else {
        xa_obj_elf_push_zeros(al_wrap((n - 1)), cons(0, acc))
    }
}

/// Push ASCII/raw bytes of string s onto reversed byte accumulator, optionally followed by a NUL terminator.
pub fn xa_obj_elf_push_str_loop(s: Val, i: Val, n: Val, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        xa_obj_elf_push_str_loop(s, al_wrap((i + 1)), n, cons(al_at(s, i), acc))
    }
}

/// Push string bytes with a trailing NUL byte onto reversed byte accumulator.
pub fn xa_obj_elf_push_cstr(s: Val, acc: Val) -> Val {
    cons(0, xa_obj_elf_push_str_loop(s, 0, s.len(), acc))
}

/// Close a reversed block of small byte strings into one string pushed onto the reversed done list (no-op when empty).
pub fn xa_obj_elf_close_blk(blk: Val, done: Val) -> Val {
    if blk.is_none() {
        done
    } else {
        cons(bytes_concat(reverse(blk)), done)
    }
}

/// Join a reversed list of finished chunk strings into one flat string ("" when empty).
pub fn xa_obj_elf_join_done(done: Val) -> Val {
    if done.is_none() {
        ""
    } else {
        bytes_concat(reverse(done))
    }
}

/// Encode a 64-bit signed or unsigned integer as an 8-byte little-endian string.
pub fn xa_obj_elf_u64_str(v: Val) -> Val {
    if ((v >= -1152921504606846976) && (v <= 1152921504606846975)) {
        bytes_u64(v)
    } else {
        let r = al_mod(v, 18446744073709551616i128);
        bytes_u64((if (r < 0) { (r + 18446744073709551616i128) } else { r }))
    }
}

/// Stream a byte-integer list into a flat string in bounded 4 KiB blocks (avoids per-byte cons OOM on large objects).
pub fn xa_obj_elf_blist_str_loop(bs: Val, blk: Val, nblk: Val, done: Val) -> Val {
    if bs.is_none() {
        xa_obj_elf_join_done(xa_obj_elf_close_blk(blk, done))
    } else if (nblk >= 1024) {
        xa_obj_elf_blist_str_loop(bs, None, 0, xa_obj_elf_close_blk(blk, done))
    } else if ((!tail(bs).is_none()) && (!tail(tail(bs)).is_none()) && (!tail(tail(tail(bs))).is_none())) {
        let w = ((head(bs) & 255) | (al_wrap(((head(tail(bs)) & 255) << 8)) | (al_wrap(((head(tail(tail(bs))) & 255) << 16)) | al_wrap(((head(tail(tail(tail(bs)))) & 255) << 24)))));
        xa_obj_elf_blist_str_loop(tail(tail(tail(tail(bs)))), cons(bytes_u32(w), blk), al_wrap((nblk + 1)), done)
    } else {
        xa_obj_elf_blist_str_loop(tail(bs), cons(bytes_byte((head(bs) & 255)), blk), al_wrap((nblk + 1)), done)
    }
}

/// Stream a byte-integer vector directly into a flat string in bounded 4 KiB blocks without building a byte list.
pub fn xa_obj_elf_vec_str_loop(v: Val, i: Val, n: Val, blk: Val, nblk: Val, done: Val) -> Val {
    if (i >= n) {
        xa_obj_elf_join_done(xa_obj_elf_close_blk(blk, done))
    } else if (nblk >= 1024) {
        xa_obj_elf_vec_str_loop(v, i, n, None, 0, xa_obj_elf_close_blk(blk, done))
    } else if (al_wrap((i + 4)) <= n) {
        let w = ((al_vec_ref(v, i) & 255) | (al_wrap(((al_vec_ref(v, al_wrap((i + 1))) & 255) << 8)) | (al_wrap(((al_vec_ref(v, al_wrap((i + 2))) & 255) << 16)) | al_wrap(((al_vec_ref(v, al_wrap((i + 3))) & 255) << 24)))));
        xa_obj_elf_vec_str_loop(v, al_wrap((i + 4)), n, cons(bytes_u32(w), blk), al_wrap((nblk + 1)), done)
    } else {
        xa_obj_elf_vec_str_loop(v, al_wrap((i + 1)), n, cons(bytes_byte((al_vec_ref(v, i) & 255)), blk), al_wrap((nblk + 1)), done)
    }
}

/// Normalize a section payload (nil, binary string, byte list, or byte vec) into one flat byte string.
pub fn xa_obj_elf_payload_str(p: Val) -> Val {
    if p.is_none() {
        ""
    } else if stringp(p) {
        p
    } else if pairp(p) {
        xa_obj_elf_blist_str_loop(p, None, 0, None)
    } else if vecp(p) {
        xa_obj_elf_vec_str_loop(p, 0, p.len(), None, 0, None)
    } else {
        panic!("{}", "xa-obj-elf-emit: section payload must be byte list, string, or vec");
    }
}

/// Repeat a 16-byte zero block `k` times onto reversed chunk list `acc` and join with a trailing `rem`-byte slice.
// local
fn xa_obj_elf_zeros_rep(z16: Val, k: Val, rem: Val, acc: Val) -> Val {
    if (k <= 0) {
        bytes_concat(
            if (rem > 0) {
                cons((&z16[0..rem] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc)
            } else {
                acc
            }
        )
    } else {
        xa_obj_elf_zeros_rep(z16, al_wrap((k - 1)), rem, cons(z16, acc))
    }
}

/// Return a flat string of n zero bytes (used for small ELF section alignment pads).
pub fn xa_obj_elf_zeros_str(n: Val) -> Val {
    if (n <= 0) {
        ""
    } else {
        let z16 = bytes_concat(vec![bytes_u64(0), bytes_u64(0)]);
        if (n <= 16) {
            (&z16[0..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        } else {
            xa_obj_elf_zeros_rep(z16, (n >> 4), (n & 15), None)
        }
    }
}

/// Push a byte list in forward order onto reversed byte accumulator (retained for COFF/small-buffer callers).
pub fn xa_obj_elf_push_bytes_list(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else {
        xa_obj_elf_push_bytes_list(tail(xs), cons((head(xs) & 255), acc))
    }
}

/// Normalize raw section payload (list of byte ints, binary string, or vec) into a reversed byte accumulator.
pub fn xa_obj_elf_push_vec_loop(v: Val, i: Val, n: Val, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        xa_obj_elf_push_vec_loop(v, al_wrap((i + 1)), n, cons((al_vec_ref(v, i) & 255), acc))
    }
}

/// Return the byte length of a section payload (list, string, or vec).
pub fn xa_obj_elf_payload_len(p: Val) -> Val {
    if p.is_none() {
        0
    } else if pairp(p) {
        xa_list_len(p)
    } else if stringp(p) {
        p.len()
    } else if vecp(p) {
        p.len()
    } else {
        panic!("{}", "xa-obj-elf-emit: section payload must be byte list, string, or vec");
    }
}

/// Append a section payload (list, string, or vec) onto reversed byte accumulator.
pub fn xa_obj_elf_push_payload(p: Val, acc: Val) -> Val {
    if p.is_none() {
        acc
    } else if pairp(p) {
        xa_obj_elf_push_bytes_list(p, acc)
    } else if stringp(p) {
        xa_obj_elf_push_str_loop(p, 0, p.len(), acc)
    } else if vecp(p) {
        xa_obj_elf_push_vec_loop(p, 0, p.len(), acc)
    } else {
        panic!("{}", "xa-obj-elf-emit: unsupported section payload");
    }
}

/// Round n up to a multiple of align (power of two).
pub fn xa_obj_elf_align(n: Val, align: Val) -> Val {
    let mask = al_wrap((align - 1));
    (al_wrap((n + mask)) & al_wrap((0 - align)))
}

/// Map logical section symbol (text, data, bss) to its ELF64 section header index (1, 2, 3).
pub fn xa_obj_elf_sec_shndx(sec: Val) -> Val {
    if (al_eq(sec, sym("text")) || (sec == "text")) {
        1
    } else if (al_eq(sec, sym("data")) || (sec == "data")) {
        2
    } else if (al_eq(sec, sym("bss")) || (sec == "bss")) {
        3
    } else {
        panic!("{}", concat("xa-obj-elf-emit: invalid section ", sec.to_string()));
    }
}

/// Return byte size of section sec from (text-sz data-sz bss-sz).
pub fn xa_obj_elf_sec_size(sec: Val, text_sz: Val, data_sz: Val, bss_sz: Val) -> Val {
    if (al_eq(sec, sym("text")) || (sec == "text")) {
        text_sz
    } else if (al_eq(sec, sym("data")) || (sec == "data")) {
        data_sz
    } else if (al_eq(sec, sym("bss")) || (sec == "bss")) {
        bss_sz
    } else {
        panic!("{}", concat("xa-obj-elf-emit: invalid section ", sec.to_string()));
    }
}

/// Map symbol kind (func, obj, notype) to ELF64 STT_* constant.
pub fn xa_obj_elf_sym_type(kind: Val) -> Val {
    if (al_eq(kind, sym("func")) || (kind == "func")) {
        2
    } else if (al_eq(kind, sym("obj")) || (kind == "obj")) {
        1
    } else {
        0
    }
}

/// Merge two ascending string lists using xa-str-cmp, dropping duplicates.
// local
fn xa_obj_elf_merge_strs(a: Val, b: Val, acc: Val) -> Val {
    if a.is_none() {
        xa_rev_prepend(acc, b)
    } else if b.is_none() {
        xa_rev_prepend(acc, a)
    } else {
        let c = xa_str_cmp(head(a), head(b));
        if (c < 0) {
            xa_obj_elf_merge_strs(tail(a), b, cons(head(a), acc))
        } else if (c > 0) {
            xa_obj_elf_merge_strs(a, tail(b), cons(head(b), acc))
        } else {
            xa_obj_elf_merge_strs(tail(a), tail(b), cons(head(a), acc))
        }
    }
}

/// One pairwise merge pass over a list of ascending string runs.
// local
fn xa_obj_elf_merge_str_runs(runs: Val, acc: Val) -> Val {
    if runs.is_none() {
        reverse(acc)
    } else if tail(runs).is_none() {
        reverse(cons(head(runs), acc))
    } else {
        xa_obj_elf_merge_str_runs(tail(tail(runs)), cons(xa_obj_elf_merge_strs(head(runs), head(tail(runs)), None), acc))
    }
}

/// Bottom-up O(N log N) merge sort of a string run list down to one ascending duplicate-free run.
// local
fn xa_obj_elf_sort_str_runs(runs: Val) -> Val {
    if runs.is_none() {
        None
    } else if tail(runs).is_none() {
        head(runs)
    } else {
        xa_obj_elf_sort_str_runs(xa_obj_elf_merge_str_runs(runs, None))
    }
}

/// Insert string into sorted unique list using xa-str-cmp.
pub fn xa_obj_elf_insert_sorted(s: Val, xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        xa_rev_prepend(acc, vec![s])
    } else if (s == head(xs)) {
        xa_rev_prepend(acc, xs)
    } else if (xa_str_cmp(s, head(xs)) < 0) {
        xa_rev_prepend(acc, cons(s, xs))
    } else {
        xa_obj_elf_insert_sorted(s, tail(xs), cons(head(xs), acc))
    }
}

/// Deduplicate and sort external symbol name strings deterministically in O(N log N) time.
pub fn xa_obj_elf_sort_unique_strs(xs: Val, acc: Val) -> Val {
    let s = xa_obj_elf_sort_str_runs(xa_obj_elf_singletons(xs, None));
    if acc.is_none() {
        s
    } else {
        xa_obj_elf_merge_strs(s, acc, None)
    }
}

/// Build a lookup map of local-defs (name -> sym-rec) and validate section bounds.
pub fn xa_obj_elf_index_locals(defs: Val, text_sz: Val, data_sz: Val, bss_sz: Val, m: Val) -> Val {
    if defs.is_none() {
        m
    } else {
        let d = head(defs);
        let nm = xa_obj_sym_name(d);
        let sec = xa_obj_sym_sec(d);
        let off = xa_obj_sym_off(d);
        let sz = xa_obj_sym_size(d);
        let lim = xa_obj_elf_sec_size(sec, text_sz, data_sz, bss_sz);
        if ((off < 0) || (off > lim) || (sz < 0) || ((off + sz) > lim)) {
            panic!("{}", concat("xa-obj-elf-emit: local symbol out of section bounds: ", nm));
        } else {
            xa_obj_elf_index_locals(tail(defs), text_sz, data_sz, bss_sz, map_put(m, nm, d))
        }
    }
}

/// Validate global-defs for duplicates and section bounds, returning a set map of global names.
pub fn xa_obj_elf_check_globals(defs: Val, text_sz: Val, data_sz: Val, bss_sz: Val, seen: Val) -> Val {
    if defs.is_none() {
        seen
    } else {
        let d = head(defs);
        let nm = xa_obj_sym_name(d);
        let sec = xa_obj_sym_sec(d);
        let off = xa_obj_sym_off(d);
        let sz = xa_obj_sym_size(d);
        let lim = xa_obj_elf_sec_size(sec, text_sz, data_sz, bss_sz);
        if seen.contains_key(nm) {
            panic!("{}", concat("xa-obj-elf-emit: duplicate global symbol: ", nm));
        } else if ((off < 0) || (off > lim) || (sz < 0) || ((off + sz) > lim)) {
            panic!("{}", concat("xa-obj-elf-emit: global symbol out of section bounds: ", nm));
        } else {
            xa_obj_elf_check_globals(tail(defs), text_sz, data_sz, bss_sz, map_put(seen, nm, true))
        }
    }
}

/// Scan bytes [i..n) of string `s` to verify no embedded NUL byte appears in an object symbol name.
// local
fn xa_obj_sym_no_nul_loop(s: Val, i: Val, n: Val) -> Val {
    if (i >= n) {
        true
    } else if (al_at(s, i) == 0) {
        None
    } else {
        xa_obj_sym_no_nul_loop(s, al_wrap((i + 1)), n)
    }
}

/// Return true when `nm` is a non-empty string free of embedded NUL bytes (valid for ELF/COFF/Mach-O string tables).
pub fn xa_obj_sym_name_valid_p(nm: Val) -> Val {
    if stringp(nm) {
        (if (nm.len() > 0) { xa_obj_sym_no_nul_loop(nm, 0, nm.len()) } else { None })
    } else {
        None
    }
}

/// Verify no external symbol collides with a defined global symbol or carries an invalid name.
pub fn xa_obj_elf_check_exts(exts: Val, gseen: Val) -> Val {
    if exts.is_none() {
        true
    } else if xa_obj_sym_name_valid_p(head(exts)).is_none() {
        panic!("{}", "xa-obj-elf-emit: external symbol name must be non-empty and contain no NUL bytes");
    } else if gseen.contains_key(head(exts)) {
        panic!("{}", concat("xa-obj-elf-emit: external symbol collides with global definition: ", head(exts)));
    } else {
        xa_obj_elf_check_exts(tail(exts), gseen)
    }
}

/// Intern a symbol name into the .strtab builder state (off-map . (next-off . rev-bytes)).
pub fn xa_obj_elf_strtab_add(s: Val, st: Val) -> Val {
    let om = head(st);
    let hit = om.get(s);
    if (!hit.is_none()) {
        cons(hit, st)
    } else {
        let rest = tail(st);
        let off = head(rest);
        let rbytes = tail(rest);
        let nbytes = xa_obj_elf_push_cstr(s, rbytes);
        let noff = al_wrap((off + al_wrap((s.len() + 1))));
        cons(off, cons(map_put(om, s, off), cons(noff, nbytes)))
    }
}

/// Intern a symbol name into the chunked .strtab state (off-map next-off blk nblk done).
pub fn xa_obj_elf_strtab_add_blk(s: Val, st: Val) -> Val {
    let om = nth(0, st);
    let hit = om.get(s);
    if (!hit.is_none()) {
        cons(hit, st)
    } else {
        let off = nth(1, st);
        let blk0 = nth(2, st);
        let n0 = nth(3, st);
        let done0 = nth(4, st);
        let flush = (n0 >= 1024);
        let blk = (if al_truthy(&(flush)) { None } else { blk0 });
        let n = (if al_truthy(&(flush)) { 0 } else { n0 });
        let done = (if al_truthy(&(flush)) { xa_obj_elf_close_blk(blk0, done0) } else { done0 });
        let blk1 = cons(bytes_byte(0), cons(s, blk));
        let noff = al_wrap((off + al_wrap((s.len() + 1))));
        cons(off, vec![map_put(om, s, off), noff, blk1, al_wrap((n + 2)), done])
    }
}

/// Finalize a chunked .strtab builder state into one flat byte string.
pub fn xa_obj_elf_strtab_finish(st: Val) -> Val {
    xa_obj_elf_join_done(xa_obj_elf_close_blk(nth(2, st), nth(4, st)))
}

/// Finalize a bounded-block chunk writer state (blk nblk done) into one flat byte string.
pub fn xa_obj_elf_blk_finish(st: Val) -> Val {
    xa_obj_elf_join_done(xa_obj_elf_close_blk(nth(0, st), nth(2, st)))
}

/// Encode one 24-byte Elf64_Sym entry onto reversed byte accumulator.
pub fn xa_obj_elf_push_sym(st_name: Val, st_info: Val, st_other: Val, st_shndx: Val, st_value: Val, st_size: Val, acc: Val) -> Val {
    let __th_1 = acc;
    let __th_2 = xa_obj_elf_push_u32(st_name, __th_1);
    let __th_3 = cons((st_info & 255), __th_2);
    let __th_4 = cons((st_other & 255), __th_3);
    let __th_5 = xa_obj_elf_push_u16(st_shndx, __th_4);
    let __th_6 = xa_obj_elf_push_u64(st_value, __th_5);
    xa_obj_elf_push_u64(st_size, __th_6)
}

/// Append one 24-byte Elf64_Sym entry onto a bounded-block chunk writer state (blk nblk done).
pub fn xa_obj_elf_symblk_push(st_name: Val, st_info: Val, st_other: Val, st_shndx: Val, st_value: Val, st_size: Val, sym_st: Val) -> Val {
    let blk0 = nth(0, sym_st);
    let n0 = nth(1, sym_st);
    let done0 = nth(2, sym_st);
    let flush = (n0 >= 512);
    let blk = (if al_truthy(&(flush)) { None } else { blk0 });
    let n = (if al_truthy(&(flush)) { 0 } else { n0 });
    let done = (if al_truthy(&(flush)) { xa_obj_elf_close_blk(blk0, done0) } else { done0 });
    let w1 = ((st_info & 255) | (al_wrap(((st_other & 255) << 8)) | al_wrap(((st_shndx & 65535) << 16))));
    let blk1 = cons(
        xa_obj_elf_u64_str(st_size),
        cons(
            xa_obj_elf_u64_str(st_value),
            cons(bytes_u32(w1), cons(bytes_u32((st_name & 4294967295)), blk))
        )
    );
    vec![blk1, al_wrap((n + 1)), done]
}

/// Append local or global defined symbols to chunked .symtab and .strtab, returning (sym-st . str-st).
pub fn xa_obj_elf_emit_def_syms_blk(defs: Val, bind: Val, sym_st: Val, str_st: Val) -> Val {
    if defs.is_none() {
        cons(sym_st, str_st)
    } else {
        let d = head(defs);
        let nm = (if (bind == 0) { xa_obj_sym_display_name(d) } else { xa_obj_sym_name(d) });
        let shndx = xa_obj_elf_sec_shndx(xa_obj_sym_sec(d));
        let off = xa_obj_sym_off(d);
        let sz = xa_obj_sym_size(d);
        let stt = xa_obj_elf_sym_type(xa_obj_sym_kind(d));
        let info = (al_wrap((bind << 4)) | stt);
        let sr = xa_obj_elf_strtab_add_blk(nm, str_st);
        let nsym = xa_obj_elf_symblk_push(head(sr), info, 0, shndx, off, sz, sym_st);
        xa_obj_elf_emit_def_syms_blk(tail(defs), bind, nsym, tail(sr))
    }
}

/// Append undefined external symbols to chunked .symtab and .strtab, recording name -> symtab index.
pub fn xa_obj_elf_emit_ext_syms_blk(exts: Val, idx: Val, ext_idx_m: Val, sym_st: Val, str_st: Val) -> Val {
    if exts.is_none() {
        vec![ext_idx_m, sym_st, str_st]
    } else {
        let nm = head(exts);
        let sr = xa_obj_elf_strtab_add_blk(nm, str_st);
        let nsym = xa_obj_elf_symblk_push(head(sr), 16, 0, 0, 0, 0, sym_st);
        xa_obj_elf_emit_ext_syms_blk(tail(exts), al_wrap((idx + 1)), map_put(ext_idx_m, nm, idx), nsym, tail(sr))
    }
}

/// Append local or global defined symbols to .symtab and .strtab, returning (rev-sym-bytes . strtab-st).
pub fn xa_obj_elf_emit_def_syms(defs: Val, bind: Val, sym_acc: Val, str_st: Val) -> Val {
    if defs.is_none() {
        cons(sym_acc, str_st)
    } else {
        let d = head(defs);
        let nm = (if (bind == 0) { xa_obj_sym_display_name(d) } else { xa_obj_sym_name(d) });
        let shndx = xa_obj_elf_sec_shndx(xa_obj_sym_sec(d));
        let off = xa_obj_sym_off(d);
        let sz = xa_obj_sym_size(d);
        let stt = xa_obj_elf_sym_type(xa_obj_sym_kind(d));
        let info = (al_wrap((bind << 4)) | stt);
        let sr = xa_obj_elf_strtab_add(nm, str_st);
        let nsym = xa_obj_elf_push_sym(head(sr), info, 0, shndx, off, sz, sym_acc);
        xa_obj_elf_emit_def_syms(tail(defs), bind, nsym, tail(sr))
    }
}

/// Append undefined external symbols to .symtab and .strtab, recording name -> symtab index.
pub fn xa_obj_elf_emit_ext_syms(exts: Val, idx: Val, ext_idx_m: Val, sym_acc: Val, str_st: Val) -> Val {
    if exts.is_none() {
        vec![ext_idx_m, sym_acc, str_st]
    } else {
        let nm = head(exts);
        let sr = xa_obj_elf_strtab_add(nm, str_st);
        let nsym = xa_obj_elf_push_sym(head(sr), 16, 0, 0, 0, 0, sym_acc);
        xa_obj_elf_emit_ext_syms(tail(exts), al_wrap((idx + 1)), map_put(ext_idx_m, nm, idx), nsym, tail(sr))
    }
}

/// Encode one 24-byte Elf64_Rela entry onto reversed byte accumulator.
pub fn xa_obj_elf_push_rela(r_off: Val, sym_idx: Val, r_type: Val, r_addend: Val, acc: Val) -> Val {
    let r_info = ((sym_idx * 4294967296) + r_type);
    let __th_1 = acc;
    let __th_2 = xa_obj_elf_push_u64(r_off, __th_1);
    let __th_3 = xa_obj_elf_push_u64(r_info, __th_2);
    xa_obj_elf_push_u64(r_addend, __th_3)
}

/// Append one 24-byte Elf64_Rela entry onto a bounded-block chunk writer state (blk nblk done).
pub fn xa_obj_elf_relablk_push(r_off: Val, sym_idx: Val, r_type: Val, r_addend: Val, rela_st: Val) -> Val {
    let blk0 = nth(0, rela_st);
    let n0 = nth(1, rela_st);
    let done0 = nth(2, rela_st);
    let flush = (n0 >= 512);
    let blk = (if al_truthy(&(flush)) { None } else { blk0 });
    let n = (if al_truthy(&(flush)) { 0 } else { n0 });
    let done = (if al_truthy(&(flush)) { xa_obj_elf_close_blk(blk0, done0) } else { done0 });
    let blk1 = cons(
        xa_obj_elf_u64_str(r_addend),
        cons(
            bytes_u32((sym_idx & 4294967295)),
            cons(bytes_u32((r_type & 4294967295)), cons(xa_obj_elf_u64_str(r_off), blk))
        )
    );
    vec![blk1, al_wrap((n + 1)), done]
}

/// Fail-closed check that addend fits within small PIC signed 32-bit range (±2 GiB).
pub fn xa_obj_elf_chk_pic_addend(a: Val, ctx: Val) -> Val {
    if ((a < -2147483648) || (a > 2147483647)) {
        panic!("{}", concat("xa-obj-elf-emit: small-PIC addend overflow in ", concat(ctx, concat(": ", a.to_string()))));
    } else {
        a
    }
}

/// Resolve an internal relocation target symbol against local-defs, verifying existence and section match.
pub fn xa_obj_elf_resolve_local(skind: Val, sname: Val, local_m: Val) -> Val {
    let ldef = local_m.get(sname);
    if ldef.is_none() {
        panic!("{}", concat("xa-obj-elf-emit: unresolved internal reloc symbol: ", sname));
    } else {
        let lsec = xa_obj_sym_sec(ldef);
        if (!(xa_obj_elf_sec_shndx(lsec) == xa_obj_elf_sec_shndx(skind))) {
            panic!("{}", concat("xa-obj-elf-emit: section mismatch for symbol ", concat(sname, concat(": expected ", concat(skind.to_string(), concat(", got ", lsec.to_string()))))));
        } else {
            cons(xa_obj_elf_sec_shndx(skind), xa_obj_sym_off(ldef))
        }
    }
}

/// Resolve an external relocation symbol against the undefined symbol index map.
pub fn xa_obj_elf_resolve_ext(sname: Val, ext_idx_m: Val) -> Val {
    let idx = ext_idx_m.get(sname);
    if idx.is_none() {
        panic!("{}", concat("xa-obj-elf-emit: unresolved external symbol: ", sname));
    } else {
        idx
    }
}

/// Validate and resolve one x86-64 .text relocation record into (off sym-idx r-type r-addend).
pub fn xa_obj_elf_decode_x64_treloc(r: Val, text_sz: Val, local_m: Val, ext_idx_m: Val) -> Val {
    let off = xa_obj_tr_off(r);
    let kind = xa_obj_tr_kind(r);
    let skind = xa_obj_tr_skind(r);
    let sname = xa_obj_tr_sname(r);
    let addend = xa_obj_tr_addend(r);
    let nextoff = xa_obj_tr_nextoff(r);
    let delta = (if (nextoff > off) { al_wrap((nextoff - off)) } else { 4 });
    if ((off < 0) || ((off + 4) > text_sz)) {
        panic!("{}", concat("xa-obj-elf-emit: x86-64 text reloc offset out of bounds: ", off.to_string()));
    } else if (al_eq(kind, sym("x64-plt32")) || (kind == "x64-plt32")) {
        if (al_eq(skind, sym("ext")) || (skind == "ext")) {
            let sidx = xa_obj_elf_resolve_ext(sname, ext_idx_m);
            let ra = al_wrap((addend - delta));
            xa_obj_elf_chk_pic_addend(ra, sname);
            vec![off, sidx, 4, ra]
        } else {
            let lr = xa_obj_elf_resolve_local(skind, sname, local_m);
            let ra = al_wrap(((tail(lr) + addend) - delta));
            xa_obj_elf_chk_pic_addend(ra, sname);
            vec![off, head(lr), 4, ra]
        }
    } else if (al_eq(kind, sym("x64-pc32")) || (kind == "x64-pc32")) {
        if (al_eq(skind, sym("ext")) || (skind == "ext")) {
            let sidx = xa_obj_elf_resolve_ext(sname, ext_idx_m);
            let ra = al_wrap((addend - delta));
            xa_obj_elf_chk_pic_addend(ra, sname);
            vec![off, sidx, 2, ra]
        } else {
            let lr = xa_obj_elf_resolve_local(skind, sname, local_m);
            let ra = al_wrap(((tail(lr) + addend) - delta));
            xa_obj_elf_chk_pic_addend(ra, sname);
            vec![off, head(lr), 2, ra]
        }
    } else {
        panic!("{}", concat("xa-obj-elf-emit: unsupported x86-64 text reloc kind: ", kind.to_string()));
    }
}

/// Encode one x86-64 .text relocation record onto reversed .rela.text byte accumulator.
pub fn xa_obj_elf_emit_x64_treloc(r: Val, text_sz: Val, local_m: Val, ext_idx_m: Val, acc: Val) -> Val {
    let d = xa_obj_elf_decode_x64_treloc(r, text_sz, local_m, ext_idx_m);
    xa_obj_elf_push_rela(nth(0, d), nth(1, d), nth(2, d), nth(3, d), acc)
}

/// Validate and resolve one AArch64 .text relocation record into (off sym-idx r-type r-addend).
pub fn xa_obj_elf_decode_a64_treloc(r: Val, text_sz: Val, local_m: Val, ext_idx_m: Val) -> Val {
    let off = xa_obj_tr_off(r);
    let kind = xa_obj_tr_kind(r);
    let skind = xa_obj_tr_skind(r);
    let sname = xa_obj_tr_sname(r);
    let addend = xa_obj_tr_addend(r);
    if ((off < 0) || ((off + 4) > text_sz) || (!((off & 3) == 0))) {
        panic!("{}", concat("xa-obj-elf-emit: AArch64 text reloc offset invalid/unaligned: ", off.to_string()));
    } else if (al_eq(kind, sym("a64-call26")) ||
        (kind == "a64-call26") ||
        al_eq(kind, sym("a64-jump26")) ||
        (kind == "a64-jump26")) {
        let rtype = (if (al_eq(kind, sym("a64-call26")) || (kind == "a64-call26")) { 283 } else { 282 });
        if (al_eq(skind, sym("ext")) || (skind == "ext")) {
            let sidx = xa_obj_elf_resolve_ext(sname, ext_idx_m);
            xa_obj_elf_chk_pic_addend(addend, sname);
            vec![off, sidx, rtype, addend]
        } else {
            let lr = xa_obj_elf_resolve_local(skind, sname, local_m);
            let ra = (tail(lr) + addend);
            xa_obj_elf_chk_pic_addend(ra, sname);
            vec![off, head(lr), rtype, ra]
        }
    } else if (al_eq(kind, sym("a64-adrp")) ||
        (kind == "a64-adrp") ||
        al_eq(kind, sym("a64-add-lo12")) ||
        (kind == "a64-add-lo12") ||
        al_eq(kind, sym("a64-ldst64-lo12")) ||
        (kind == "a64-ldst64-lo12") ||
        al_eq(kind, sym("a64-ldst32-lo12")) ||
        (kind == "a64-ldst32-lo12") ||
        al_eq(kind, sym("a64-ldst16-lo12")) ||
        (kind == "a64-ldst16-lo12") ||
        al_eq(kind, sym("a64-ldst8-lo12")) ||
        (kind == "a64-ldst8-lo12")) {
        let lr = xa_obj_elf_resolve_local(skind, sname, local_m);
        let sidx = head(lr);
        let ra = (tail(lr) + addend);
        let rtype = (if (al_eq(kind, sym("a64-adrp")) || (kind == "a64-adrp")) { 275 } else { (if (al_eq(kind, sym("a64-add-lo12")) || (kind == "a64-add-lo12")) { 277 } else { (if (al_eq(kind, sym("a64-ldst64-lo12")) || (kind == "a64-ldst64-lo12")) { if (!((ra & 7) == 0)) {
            panic!("{}", concat("xa-obj-elf-emit: misaligned 8B target for a64-ldst64-lo12: ", sname))
        } else {
            286
        } } else { (if (al_eq(kind, sym("a64-ldst32-lo12")) || (kind == "a64-ldst32-lo12")) { if (!((ra & 3) == 0)) {
            panic!("{}", concat("xa-obj-elf-emit: misaligned 4B target for a64-ldst32-lo12: ", sname))
        } else {
            285
        } } else { (if (al_eq(kind, sym("a64-ldst16-lo12")) || (kind == "a64-ldst16-lo12")) { if (!((ra & 1) == 0)) {
            panic!("{}", concat("xa-obj-elf-emit: misaligned 2B target for a64-ldst16-lo12: ", sname))
        } else {
            284
        } } else { 278 }) }) }) }) });
        xa_obj_elf_chk_pic_addend(ra, sname);
        vec![off, sidx, rtype, ra]
    } else {
        panic!("{}", concat("xa-obj-elf-emit: unsupported AArch64 text reloc kind: ", kind.to_string()));
    }
}

/// Encode one AArch64 .text relocation record onto reversed .rela.text byte accumulator.
pub fn xa_obj_elf_emit_a64_treloc(r: Val, text_sz: Val, local_m: Val, ext_idx_m: Val, acc: Val) -> Val {
    let d = xa_obj_elf_decode_a64_treloc(r, text_sz, local_m, ext_idx_m);
    xa_obj_elf_push_rela(nth(0, d), nth(1, d), nth(2, d), nth(3, d), acc)
}

/// Encode all .text relocations into reversed .rela.text byte list.
pub fn xa_obj_elf_emit_trelocs(trelocs: Val, is_x64: Val, text_sz: Val, local_m: Val, ext_idx_m: Val, acc: Val) -> Val {
    if trelocs.is_none() {
        acc
    } else {
        let nacc = if al_truthy(&(is_x64)) {
            xa_obj_elf_emit_x64_treloc(head(trelocs), text_sz, local_m, ext_idx_m, acc)
        } else {
            xa_obj_elf_emit_a64_treloc(head(trelocs), text_sz, local_m, ext_idx_m, acc)
        };
        xa_obj_elf_emit_trelocs(tail(trelocs), is_x64, text_sz, local_m, ext_idx_m, nacc)
    }
}

/// Stream all .text relocations into a flat .rela.text byte string in bounded 512-entry blocks.
pub fn xa_obj_elf_emit_trelocs_str(trelocs: Val, is_x64: Val, text_sz: Val, local_m: Val, ext_idx_m: Val, rela_st: Val) -> Val {
    if trelocs.is_none() {
        xa_obj_elf_blk_finish(rela_st)
    } else {
        let d = if al_truthy(&(is_x64)) {
            xa_obj_elf_decode_x64_treloc(head(trelocs), text_sz, local_m, ext_idx_m)
        } else {
            xa_obj_elf_decode_a64_treloc(head(trelocs), text_sz, local_m, ext_idx_m)
        };
        let nst = xa_obj_elf_relablk_push(nth(0, d), nth(1, d), nth(2, d), nth(3, d), rela_st);
        xa_obj_elf_emit_trelocs_str(tail(trelocs), is_x64, text_sz, local_m, ext_idx_m, nst)
    }
}

/// Encode all .data 64-bit pointer relocations into reversed .rela.data byte list.
pub fn xa_obj_elf_emit_drelocs(drelocs: Val, rtype: Val, data_sz: Val, local_m: Val, ext_idx_m: Val, acc: Val) -> Val {
    if drelocs.is_none() {
        acc
    } else {
        let r = head(drelocs);
        let off = xa_obj_dr_off(r);
        let skind = xa_obj_dr_skind(r);
        let sname = xa_obj_dr_sname(r);
        let addend = xa_obj_dr_addend(r);
        if ((off < 0) || ((off + 8) > data_sz)) {
            panic!("{}", concat("xa-obj-elf-emit: data reloc offset out of bounds: ", off.to_string()));
        } else {
            let nacc = if (al_eq(skind, sym("ext")) || (skind == "ext")) {
                xa_obj_elf_push_rela(off, xa_obj_elf_resolve_ext(sname, ext_idx_m), rtype, addend, acc)
            } else {
                {
                    let lr = xa_obj_elf_resolve_local(skind, sname, local_m);
                    xa_obj_elf_push_rela(off, head(lr), rtype, (tail(lr) + addend), acc)
                }
            };
            xa_obj_elf_emit_drelocs(tail(drelocs), rtype, data_sz, local_m, ext_idx_m, nacc)
        }
    }
}

/// Stream all .data 64-bit pointer relocations into a flat .rela.data byte string in bounded 512-entry blocks.
pub fn xa_obj_elf_emit_drelocs_str(drelocs: Val, rtype: Val, data_sz: Val, local_m: Val, ext_idx_m: Val, rela_st: Val) -> Val {
    if drelocs.is_none() {
        xa_obj_elf_blk_finish(rela_st)
    } else {
        let r = head(drelocs);
        let off = xa_obj_dr_off(r);
        let skind = xa_obj_dr_skind(r);
        let sname = xa_obj_dr_sname(r);
        let addend = xa_obj_dr_addend(r);
        if ((off < 0) || ((off + 8) > data_sz)) {
            panic!("{}", concat("xa-obj-elf-emit: data reloc offset out of bounds: ", off.to_string()));
        } else {
            let nst = if (al_eq(skind, sym("ext")) || (skind == "ext")) {
                xa_obj_elf_relablk_push(off, xa_obj_elf_resolve_ext(sname, ext_idx_m), rtype, addend, rela_st)
            } else {
                {
                    let lr = xa_obj_elf_resolve_local(skind, sname, local_m);
                    xa_obj_elf_relablk_push(off, head(lr), rtype, (tail(lr) + addend), rela_st)
                }
            };
            xa_obj_elf_emit_drelocs_str(tail(drelocs), rtype, data_sz, local_m, ext_idx_m, nst)
        }
    }
}

/// Encode the 64-byte Elf64_Ehdr for ET_REL onto reversed byte accumulator.
pub fn xa_obj_elf_push_ehdr(e_machine: Val, shoff: Val, shnum: Val, shstrndx: Val, acc: Val) -> Val {
    let __th_1 = acc;
    let __th_2 = cons(127, __th_1);
    let __th_3 = cons(69, __th_2);
    let __th_4 = cons(76, __th_3);
    let __th_5 = cons(70, __th_4);
    let __th_6 = cons(2, __th_5);
    let __th_7 = cons(1, __th_6);
    let __th_8 = cons(1, __th_7);
    let __th_9 = cons(0, __th_8);
    let __th_10 = xa_obj_elf_push_zeros(8, __th_9);
    let __th_11 = xa_obj_elf_push_u16(1, __th_10);
    let __th_12 = xa_obj_elf_push_u16(e_machine, __th_11);
    let __th_13 = xa_obj_elf_push_u32(1, __th_12);
    let __th_14 = xa_obj_elf_push_u64(0, __th_13);
    let __th_15 = xa_obj_elf_push_u64(0, __th_14);
    let __th_16 = xa_obj_elf_push_u64(shoff, __th_15);
    let __th_17 = xa_obj_elf_push_u32(0, __th_16);
    let __th_18 = xa_obj_elf_push_u16(64, __th_17);
    let __th_19 = xa_obj_elf_push_u16(0, __th_18);
    let __th_20 = xa_obj_elf_push_u16(0, __th_19);
    let __th_21 = xa_obj_elf_push_u16(64, __th_20);
    let __th_22 = xa_obj_elf_push_u16(shnum, __th_21);
    xa_obj_elf_push_u16(shstrndx, __th_22)
}

/// Encode one 64-byte Elf64_Shdr entry onto reversed byte accumulator.
pub fn xa_obj_elf_push_shdr(sh_name: Val, sh_type: Val, sh_flags: Val, sh_addr: Val, sh_off: Val, sh_size: Val, sh_link: Val, sh_info: Val, sh_align: Val, sh_entsz: Val, acc: Val) -> Val {
    let __th_1 = acc;
    let __th_2 = xa_obj_elf_push_u32(sh_name, __th_1);
    let __th_3 = xa_obj_elf_push_u32(sh_type, __th_2);
    let __th_4 = xa_obj_elf_push_u64(sh_flags, __th_3);
    let __th_5 = xa_obj_elf_push_u64(sh_addr, __th_4);
    let __th_6 = xa_obj_elf_push_u64(sh_off, __th_5);
    let __th_7 = xa_obj_elf_push_u64(sh_size, __th_6);
    let __th_8 = xa_obj_elf_push_u32(sh_link, __th_7);
    let __th_9 = xa_obj_elf_push_u32(sh_info, __th_8);
    let __th_10 = xa_obj_elf_push_u64(sh_align, __th_9);
    xa_obj_elf_push_u64(sh_entsz, __th_10)
}

/// Return true if symbol name nm is a private assembler label (.L*) that should be omitted from .symtab
/// (keeping .Lxa_blk_* catch-return block symbols visible).
pub fn xa_obj_elf_private_lbl_p(nm: Val) -> Val {
    (
        (nm.len() >= 2) &&
        (
            (al_at(nm, 0) == 46) &&
            (
                (al_at(nm, 1) == 76) &&
                (!((nm.len() >= 9) &&
                    ((&nm[0..9] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == ".Lxa_blk_")))
            )
        )
    )
}

/// Filter out local-defs whose internal names are already exported in global-defs, plus private .L* labels,
/// so .symtab has no duplicate LOCAL+GLOBAL entries or trampoline label bloat.
pub fn xa_obj_elf_filter_locals(defs: Val, gseen: Val, acc: Val) -> Val {
    if defs.is_none() {
        reverse(acc)
    } else {
        let d = head(defs);
        let nm = xa_obj_sym_name(d);
        xa_obj_elf_filter_locals(tail(defs), gseen, if (gseen.contains_key(nm) || al_truthy(&(xa_obj_elf_private_lbl_p(nm)))) {
            acc
        } else {
            cons(d, acc)
        })
    }
}

/// True for a `func` symbol in .text that names a code entry (not a `.L*` block or private label).
pub fn xa_obj_elf_entry_func_p(d: Val) -> Val {
    let nm = xa_obj_sym_name(d);
    (
        (xa_obj_elf_sym_type(xa_obj_sym_kind(d)) == 2) &&
        (
            (xa_obj_elf_sec_shndx(xa_obj_sym_sec(d)) == 1) &&
            (stringp(nm) && (!((nm.len() >= 1) && (al_at(nm, 0) == 46))))
        )
    )
}

/// Offsets of the code-entry `func` symbols of `defs`, prepended to `acc`.
pub fn xa_obj_elf_func_offs(defs: Val, acc: Val) -> Val {
    if defs.is_none() {
        acc
    } else if al_truthy(&(xa_obj_elf_entry_func_p(head(defs)))) {
        xa_obj_elf_func_offs(tail(defs), cons(xa_obj_sym_off(head(defs)), acc))
    } else {
        xa_obj_elf_func_offs(tail(defs), acc)
    }
}

/// Merge two ascending integer lists, dropping duplicates.
pub fn xa_obj_elf_merge_ints(a: Val, b: Val, acc: Val) -> Val {
    if a.is_none() {
        xa_rev_prepend(acc, b)
    } else if b.is_none() {
        xa_rev_prepend(acc, a)
    } else if (head(a) < head(b)) {
        xa_obj_elf_merge_ints(tail(a), b, cons(head(a), acc))
    } else if (head(a) > head(b)) {
        xa_obj_elf_merge_ints(a, tail(b), cons(head(b), acc))
    } else {
        xa_obj_elf_merge_ints(tail(a), tail(b), cons(head(a), acc))
    }
}

/// One pairwise merge pass over a list of ascending runs.
pub fn xa_obj_elf_merge_runs(runs: Val, acc: Val) -> Val {
    if runs.is_none() {
        reverse(acc)
    } else if tail(runs).is_none() {
        reverse(cons(head(runs), acc))
    } else {
        xa_obj_elf_merge_runs(tail(tail(runs)), cons(xa_obj_elf_merge_ints(head(runs), head(tail(runs)), None), acc))
    }
}

/// Bottom-up merge sort of a run list down to one ascending run.
pub fn xa_obj_elf_sort_runs(runs: Val) -> Val {
    if runs.is_none() {
        None
    } else if tail(runs).is_none() {
        head(runs)
    } else {
        xa_obj_elf_sort_runs(xa_obj_elf_merge_runs(runs, None))
    }
}

/// Ascending, duplicate-free copy of the integer list `xs` (singleton runs merged bottom-up).
pub fn xa_obj_elf_sort_ints(xs: Val) -> Val {
    xa_obj_elf_sort_runs(xa_obj_elf_singletons(xs, None))
}

/// The singleton runs `((x) ...)` of list `xs`.
pub fn xa_obj_elf_singletons(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else {
        xa_obj_elf_singletons(tail(xs), cons(vec![head(xs)], acc))
    }
}

/// Map each offset of ascending list `starts` to the next one, the last to `end`.
pub fn xa_obj_elf_next_map(starts: Val, end: Val, m: Val) -> Val {
    if starts.is_none() {
        m
    } else if tail(starts).is_none() {
        map_put(m, head(starts), end)
    } else {
        xa_obj_elf_next_map(tail(starts), end, map_put(m, head(starts), head(tail(starts))))
    }
}

/// `defs` with every zero-size code-entry `func` symbol sized up to the next code entry (or the end of .text), the
/// extent its DWARF `DW_AT_high_pc` covers; when `explicit-m` names a symbol, its exact non-padded size wins.
pub fn xa_obj_elf_size_funcs_ex(defs: Val, nxt: Val, explicit_m: Val, acc: Val) -> Val {
    if defs.is_none() {
        reverse(acc)
    } else {
        let d = head(defs);
        let nm = xa_obj_sym_name(d);
        let ex = if ((!explicit_m.is_none()) && explicit_m.contains_key(nm)) {
            explicit_m.get(nm)
        } else {
            None
        };
        let nx = if (ex.is_none() && (xa_obj_sym_size(d) == 0) && al_truthy(&(xa_obj_elf_entry_func_p(d)))) {
            nxt.get(xa_obj_sym_off(d))
        } else {
            None
        };
        let nsz = (if numberp(ex) { ex } else { (if (numberp(nx) && (nx > xa_obj_sym_off(d))) { (nx - xa_obj_sym_off(d)) } else { None }) });
        xa_obj_elf_size_funcs_ex(tail(defs), nxt, explicit_m, cons(
            if numberp(nsz) {
                xa_append_fast(
                    vec![nth(0, d), nth(1, d), nth(2, d), nsz, nth(4, d)],
                    tail(tail(tail(tail(tail(d)))))
                )
            } else {
                d
            },
            acc
        ))
    }
}

/// Backwards-compatible wrapper sizing zero-size code-entry `func` symbols without an explicit size override map.
pub fn xa_obj_elf_size_funcs(defs: Val, nxt: Val, acc: Val) -> Val {
    xa_obj_elf_size_funcs_ex(defs, nxt, None, acc)
}

/// True when a symbol/reloc section tag denotes `.bss`.
// local
fn xa_obj_bss_sec_p(sec: Val) -> Val {
    (al_eq(sec, sym("bss")) || (sec == "bss"))
}

/// True when `nm` is one of the standalone 16-byte-aligned runtime or static-quote `.bss` buffers moved by `xa-rt-bss-split`.
// local
fn xa_obj_rt_bss_prunable_p(nm: Val) -> Val {
    (
        stringp(nm) &&
        (
            (nm == "rt_actor_buckets") ||
            (
                (nm == "rt_pool_l0_inline_job") ||
                (
                    (nm == "rt_pool_l1_inline_job") ||
                    (
                        (nm == "rt_peer_buckets") ||
                        (
                            (nm == "rt_conn_pend") ||
                            (
                                (nm == "rt_hs_slots") ||
                                (
                                    (nm == "rt_unix_fd_tab") ||
                                    (
                                        (nm == "rt_shm_tab") ||
                                        (
                                            (nm == "rt_proc_tab") ||
                                            (
                                                (nm == "rt_mmap_tab") ||
                                                (
                                                    (nm == "rt_uring_tab") ||
                                                    (
                                                        (nm == "rt_pal_futex_table") ||
                                                        ((nm == "rt_lib_init_errbuf") || ((nm == "rt_lib_pool_thr") || (nm == "xa_qs_cells")))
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

/// Mark every target symbol referenced by `.text` relocations regardless of `skind` so no backend tagging quirk drops a `.bss` target.
// local
fn xa_obj_bss_treloc_refs(trelocs: Val, m: Val) -> Val {
    if trelocs.is_none() {
        m
    } else {
        let nm = xa_obj_tr_sname(head(trelocs));
        xa_obj_bss_treloc_refs(tail(trelocs), (if stringp(nm) { map_put(m, nm, true) } else { m }))
    }
}

/// Mark every target symbol referenced by `.data` relocations regardless of `skind` so no backend tagging quirk drops a `.bss` target.
// local
fn xa_obj_bss_dreloc_refs(drelocs: Val, m: Val) -> Val {
    if drelocs.is_none() {
        m
    } else {
        let nm = xa_obj_dr_sname(head(drelocs));
        xa_obj_bss_dreloc_refs(tail(drelocs), (if stringp(nm) { map_put(m, nm, true) } else { m }))
    }
}

/// True when any global symbol definition resides in `.bss`.
// local
fn xa_obj_has_bss_global_p(gdefs: Val) -> Val {
    if gdefs.is_none() {
        None
    } else if al_truthy(&(xa_obj_bss_sec_p(xa_obj_sym_sec(head(gdefs))))) {
        true
    } else {
        xa_obj_has_bss_global_p(tail(gdefs))
    }
}

/// Drop the first `n` elements of list `xs`.
// local
fn xa_obj_bss_drop(xs: Val, n: Val) -> Val {
    if ((n <= 0) || xs.is_none()) {
        xs
    } else {
        xa_obj_bss_drop(tail(xs), al_wrap((n - 1)))
    }
}

/// Partition local-defs into `(non-bss base-sym bss-syms)`, or `nil` if any non-base `.bss` symbol is not prunable.
// local
fn xa_obj_split_bss_locals(locals: Val, non_bss: Val, base_sym: Val, bss_syms: Val) -> Val {
    if locals.is_none() {
        vec![reverse(non_bss), base_sym, bss_syms]
    } else {
        let s = head(locals);
        if (!al_truthy(&(xa_obj_bss_sec_p(xa_obj_sym_sec(s))))) {
            xa_obj_split_bss_locals(tail(locals), cons(s, non_bss), base_sym, bss_syms)
        } else {
            let nm = xa_obj_sym_name(s);
            if ((nm == "xa_bss_base") && (xa_obj_sym_off(s) == 0) && (xa_obj_sym_size(s) == 0)) {
                xa_obj_split_bss_locals(tail(locals), non_bss, s, bss_syms)
            } else if al_truthy(&(xa_obj_rt_bss_prunable_p(nm))) {
                xa_obj_split_bss_locals(tail(locals), non_bss, base_sym, cons(s, bss_syms))
            } else {
                None
            }
        }
    }
}

/// Tail-recursively insert `.bss` symbol `sym` into offset-ascending list `sorted`.
// local
fn xa_obj_bss_insert(sym_2: Val, sorted: Val, rev_pfx: Val) -> Val {
    if (sorted.is_none() || (xa_obj_sym_off(sym_2) <= xa_obj_sym_off(head(sorted)))) {
        xa_rev_prepend(rev_pfx, cons(sym_2, sorted))
    } else {
        xa_obj_bss_insert(sym_2, tail(sorted), cons(head(sorted), rev_pfx))
    }
}

/// Sort prunable `.bss` symbols in ascending section-offset order.
// local
fn xa_obj_bss_sort(syms: Val, acc: Val) -> Val {
    if syms.is_none() {
        acc
    } else {
        xa_obj_bss_sort(tail(syms), xa_obj_bss_insert(head(syms), acc, None))
    }
}

/// Compact contiguous 16-byte-aligned runtime `.bss` symbols, dropping unreferenced tables; returns `(new-bss-sz . kept)` or `nil`.
// local
fn xa_obj_compact_bss_syms(sorted: Val, bss_sz: Val, ref_m: Val, prev_end: Val, new_off: Val, acc: Val) -> Val {
    if sorted.is_none() {
        if (prev_end == bss_sz) {
            cons(new_off, reverse(acc))
        } else {
            None
        }
    } else {
        let s = head(sorted);
        let off = xa_obj_sym_off(s);
        let next_off = (if pairp(tail(sorted)) { xa_obj_sym_off(head(tail(sorted))) } else { bss_sz });
        let span = al_wrap((next_off - off));
        let orig_sz = xa_obj_sym_size(s);
        if ((!(off == prev_end)) ||
            (span <= 0) ||
            (!((span & 15) == 0)) ||
            (orig_sz < 0) ||
            (orig_sz > span)) {
            None
        } else if ref_m.contains_key(xa_obj_sym_name(s)) {
            let s1 = xa_append_fast(vec![nth(0, s), nth(1, s), new_off, orig_sz, nth(4, s)], xa_obj_bss_drop(s, 5));
            xa_obj_compact_bss_syms(tail(sorted), bss_sz, ref_m, next_off, al_wrap((new_off + span)), cons(s1, acc))
        } else {
            xa_obj_compact_bss_syms(tail(sorted), bss_sz, ref_m, next_off, new_off, acc)
        }
    }
}

/// Prune unreferenced standalone runtime `.bss` buffers from a `--lib` ObjBundle before ELF64, Mach-O, or PE/COFF
/// emission (other objects keep the full runtime `.bss`). Fails closed (returning `bundle` unchanged) if `xa_bss_base`
/// is referenced, any global lies in `.bss`, or any non-runtime `.bss` layout is present.
pub fn xa_obj_prune_bss_bundle(bundle: Val) -> Val {
    let bss_sz = xa_obj_b_bss(bundle);
    let trelocs = xa_obj_b_trelocs(bundle);
    let drelocs = xa_obj_b_drelocs(bundle);
    let local_defs = xa_obj_b_locals(bundle);
    let global_defs = xa_obj_b_globals(bundle);
    if ((!al_truthy(&(xa_obj_b_lib_p(bundle)))) ||
        (!numberp(bss_sz)) ||
        (bss_sz <= 0) ||
        al_truthy(&(xa_obj_has_bss_global_p(global_defs)))) {
        bundle
    } else {
        let ref_m = xa_obj_bss_dreloc_refs(drelocs, xa_obj_bss_treloc_refs(trelocs, HashMap::new()));
        if ref_m.contains_key("xa_bss_base") {
            bundle
        } else {
            let sp = xa_obj_split_bss_locals(local_defs, None, None, None);
            if (sp.is_none() || (nth(2, sp)).is_none()) {
                bundle
            } else {
                let res = xa_obj_compact_bss_syms(xa_obj_bss_sort(nth(2, sp), None), bss_sz, ref_m, 0, 0, None);
                if (res.is_none() || (head(res) == bss_sz)) {
                    bundle
                } else {
                    let base_sym = nth(1, sp);
                    let bss_defs = (if base_sym.is_none() { tail(res) } else { cons(base_sym, tail(res)) });
                    let new_locals = xa_append_fast(nth(0, sp), bss_defs);
                    let tail_2 = xa_obj_bss_drop(bundle, 15);
                    xa_append_fast(
                        xa_obj_mk_bundle(xa_obj_b_arch(bundle), xa_obj_b_os(bundle), xa_obj_b_fmt(bundle), xa_obj_b_lib_p(bundle), xa_obj_b_lib_pfx(bundle), xa_obj_b_minos(bundle), xa_obj_b_sdk(bundle), xa_obj_b_text(bundle), xa_obj_b_data(bundle), head(res), trelocs, drelocs, new_locals, global_defs, xa_obj_b_exts(bundle)),
                        tail_2
                    )
                }
            }
        }
    }
}

/// Build `.shstrtab` bytes and section-name offset table for executable section `text-sec-name` (default `".text"`).
// local
fn xa_obj_elf_build_shstr(text_sec_name: Val, leaf_p: Val) -> Val {
    let rt_name = concat(".rela", text_sec_name);
    let o_text = 1;
    let o_data = al_wrap((o_text + al_wrap((text_sec_name.len() + 1))));
    let o_bss = al_wrap((o_data + 6));
    let o_rt = al_wrap((o_bss + 5));
    let o_rd = al_wrap((o_rt + al_wrap((rt_name.len() + 1))));
    let o_sym = al_wrap((o_rd + 11));
    let o_str = al_wrap((o_sym + 8));
    let o_shstr = al_wrap((o_str + 8));
    let o_gnu = al_wrap((o_shstr + 10));
    let shstr_rev = {
        let __th_1 = vec![0];
        let __th_2 = xa_obj_elf_push_cstr(text_sec_name, __th_1);
        let __th_3 = xa_obj_elf_push_cstr(".data", __th_2);
        let __th_4 = xa_obj_elf_push_cstr(".bss", __th_3);
        let __th_5 = xa_obj_elf_push_cstr(rt_name, __th_4);
        let __th_6 = xa_obj_elf_push_cstr(".rela.data", __th_5);
        let __th_7 = xa_obj_elf_push_cstr(".symtab", __th_6);
        let __th_8 = xa_obj_elf_push_cstr(".strtab", __th_7);
        let __th_9 = xa_obj_elf_push_cstr(".shstrtab", __th_8);
        xa_obj_elf_push_cstr(".note.GNU-stack", __th_9)
    };
    let o_leaf = al_wrap((o_gnu + 16));
    let shstr_str = xa_obj_elf_blist_str_loop(reverse(
        if al_truthy(&(leaf_p)) {
            xa_obj_elf_push_cstr(".note.alien.leaf", shstr_rev)
        } else {
            shstr_rev
        }
    ), None, 0, None);
    vec![shstr_str, o_text, o_data, o_bss, o_rt, o_rd, o_sym, o_str, o_shstr, o_gnu, o_leaf]
}

/// Extract optional tail metadata slot `(text-sec-name text-align explicit-sizes-map)` from `bundle`, defaulting to `(".text" 32 nil)`.
// local
fn xa_obj_elf_tail_meta(bundle: Val) -> Val {
    let tail_2 = xa_obj_bss_drop(bundle, 15);
    let m = (if (pairp(tail_2) && pairp(head(tail_2))) { head(tail_2) } else { None });
    let sec = (if (pairp(m) && stringp(nth(0, m)) && ((nth(0, m)).len() > 0)) { nth(0, m) } else { ".text" });
    let al = if (pairp(m) && pairp(tail(m)) && numberp(nth(1, m)) && (nth(1, m) > 0)) {
        nth(1, m)
    } else {
        32
    };
    let szm = (if (pairp(m) && pairp(tail(m)) && pairp(tail(tail(m)))) { nth(2, m) } else { None });
    vec![sec, al, szm]
}

/// Map ELF64 section index (1, 2, 3) back to its logical section name for mismatch diagnostics.
// local
fn xa_obj_elf_shndx_name(shndx: Val) -> Val {
    if (shndx == 1) {
        "text"
    } else if (shndx == 2) {
        "data"
    } else {
        "bss"
    }
}

/// Single-pass local symbol indexer: validates bounds, stores `name -> (shndx . off)` in `m`, and collects code-entry func offsets.
// local
fn xa_obj_elf_index_locals_fast(defs: Val, text_sz: Val, data_sz: Val, bss_sz: Val, m: Val, foffs: Val) -> Val {
    if defs.is_none() {
        cons(m, foffs)
    } else {
        let d = head(defs);
        let nm = head(d);
        let r1 = tail(d);
        let sec = head(r1);
        let r2 = tail(r1);
        let off = head(r2);
        let r3 = tail(r2);
        let sz = head(r3);
        let kind = head(tail(r3));
        let shndx = xa_obj_elf_sec_shndx(sec);
        let lim = (if (shndx == 1) { text_sz } else { (if (shndx == 2) { data_sz } else { bss_sz }) });
        if xa_obj_sym_name_valid_p(nm).is_none() {
            panic!("{}", "xa-obj-elf-emit: local symbol name must be non-empty and contain no NUL bytes");
        } else if ((off < 0) || (off > lim) || (sz < 0) || ((off + sz) > lim)) {
            panic!("{}", concat("xa-obj-elf-emit: local symbol out of section bounds: ", nm));
        } else {
            let foffs1 = if ((shndx == 1) &&
                    (xa_obj_elf_sym_type(kind) == 2) &&
                    (!((nm.len() >= 1) && (al_at(nm, 0) == 46)))) {
                cons(off, foffs)
            } else {
                foffs
            };
            xa_obj_elf_index_locals_fast(tail(defs), text_sz, data_sz, bss_sz, map_put(m, nm, cons(shndx, off)), foffs1)
        }
    }
}

/// Single-pass global symbol validator: checks duplicates/bounds and collects code-entry func offsets into `foffs`.
// local
fn xa_obj_elf_check_globals_fast(defs: Val, text_sz: Val, data_sz: Val, bss_sz: Val, seen: Val, foffs: Val) -> Val {
    if defs.is_none() {
        cons(seen, foffs)
    } else {
        let d = head(defs);
        let nm = head(d);
        let r1 = tail(d);
        let sec = head(r1);
        let r2 = tail(r1);
        let off = head(r2);
        let r3 = tail(r2);
        let sz = head(r3);
        let kind = head(tail(r3));
        let shndx = xa_obj_elf_sec_shndx(sec);
        let lim = (if (shndx == 1) { text_sz } else { (if (shndx == 2) { data_sz } else { bss_sz }) });
        if xa_obj_sym_name_valid_p(nm).is_none() {
            panic!("{}", "xa-obj-elf-emit: global symbol name must be non-empty and contain no NUL bytes");
        } else if seen.contains_key(nm) {
            panic!("{}", concat("xa-obj-elf-emit: duplicate global symbol: ", nm));
        } else if ((off < 0) || (off > lim) || (sz < 0) || ((off + sz) > lim)) {
            panic!("{}", concat("xa-obj-elf-emit: global symbol out of section bounds: ", nm));
        } else {
            let foffs1 = if ((shndx == 1) &&
                    (xa_obj_elf_sym_type(kind) == 2) &&
                    (!((nm.len() >= 1) && (al_at(nm, 0) == 46)))) {
                cons(off, foffs)
            } else {
                foffs
            };
            xa_obj_elf_check_globals_fast(tail(defs), text_sz, data_sz, bss_sz, map_put(seen, nm, true), foffs1)
        }
    }
}

/// Fused single-pass defined-symbol emitter: optionally filters locals, sizes zero-size entry funcs (honoring explicit-sz-m),
/// interns names into `.strtab`, and packs 24-byte `Elf64_Sym` chunks without intermediate list or state-tuple allocations.
// local
fn xa_obj_elf_emit_syms_fast(defs: Val, bind: Val, gseen: Val, nxt: Val, explicit_sz_m: Val, filter_p: Val, om: Val, str_off: Val, sblk: Val, sn: Val, sdone: Val, yblk: Val, yn: Val, ydone: Val, cnt: Val, nul: Val) -> Val {
    if defs.is_none() {
        vec![cnt, om, str_off, sblk, sn, sdone, yblk, yn, ydone]
    } else {
        let d = head(defs);
        let nm = head(d);
        if (al_truthy(&(filter_p)) &&
            (gseen.contains_key(nm) || al_truthy(&(xa_obj_elf_private_lbl_p(nm))))) {
            xa_obj_elf_emit_syms_fast(tail(defs), bind, gseen, nxt, explicit_sz_m, filter_p, om, str_off, sblk, sn, sdone, yblk, yn, ydone, cnt, nul)
        } else {
            let r1 = tail(d);
            let shndx = xa_obj_elf_sec_shndx(head(r1));
            let r2 = tail(r1);
            let off = head(r2);
            let r3 = tail(r2);
            let sz0 = head(r3);
            let r4 = tail(r3);
            let stt = xa_obj_elf_sym_type(head(r4));
            let dnm = (if ((bind == 0) && pairp(tail(r4))) { head(tail(r4)) } else { nm });
            let ex = if ((!explicit_sz_m.is_none()) && explicit_sz_m.contains_key(nm)) {
                explicit_sz_m.get(nm)
            } else {
                None
            };
            let nx = if (ex.is_none() &&
                    (sz0 == 0) &&
                    (stt == 2) &&
                    (shndx == 1) &&
                    stringp(nm) &&
                    (!((nm.len() >= 1) && (al_at(nm, 0) == 46)))) {
                nxt.get(off)
            } else {
                None
            };
            let sz = (if numberp(ex) { ex } else { (if (numberp(nx) && (nx > off)) { (nx - off) } else { sz0 }) });
            let hit = om.get(dnm);
            let st_name = (if hit.is_none() { str_off } else { hit });
            let om1 = (if hit.is_none() { map_put(om, dnm, str_off) } else { om });
            let str_off1 = (if hit.is_none() { al_wrap((str_off + al_wrap((dnm.len() + 1)))) } else { str_off });
            let sflush = (hit.is_none() && (sn >= 1024));
            let sdone1 = (if al_truthy(&(sflush)) { xa_obj_elf_close_blk(sblk, sdone) } else { sdone });
            let sblk0 = (if al_truthy(&(sflush)) { None } else { sblk });
            let sblk1 = (if hit.is_none() { cons(nul, cons(dnm, sblk0)) } else { sblk });
            let sn1 = (if hit.is_none() { al_wrap(((if al_truthy(&(sflush)) { 0 } else { sn }) + 2)) } else { sn });
            let yflush = (yn >= 512);
            let ydone1 = (if al_truthy(&(yflush)) { xa_obj_elf_close_blk(yblk, ydone) } else { ydone });
            let yblk0 = (if al_truthy(&(yflush)) { None } else { yblk });
            let w1 = ((al_wrap((bind << 4)) | stt) | al_wrap((shndx << 16)));
            let yblk1 = cons(bytes_u64(sz), cons(bytes_u64(off), cons(bytes_u32(w1), cons(bytes_u32(st_name), yblk0))));
            xa_obj_elf_emit_syms_fast(tail(defs), bind, gseen, nxt, explicit_sz_m, filter_p, om1, str_off1, sblk1, sn1, sdone1, yblk1, al_wrap(((if al_truthy(&(yflush)) { 0 } else { yn }) + 1)), ydone1, al_wrap((cnt + 1)), nul)
        }
    }
}

/// Fused single-pass external undefined symbol emitter: indexes `ext-idx-m`, interns names, and packs `Elf64_Sym` chunks.
// local
fn xa_obj_elf_emit_exts_fast(exts: Val, idx: Val, ext_idx_m: Val, om: Val, str_off: Val, sblk: Val, sn: Val, sdone: Val, yblk: Val, yn: Val, ydone: Val, nul: Val) -> Val {
    if exts.is_none() {
        vec![
            ext_idx_m,
            xa_obj_elf_join_done(xa_obj_elf_close_blk(yblk, ydone)),
            xa_obj_elf_join_done(xa_obj_elf_close_blk(sblk, sdone)),
            str_off
        ]
    } else {
        let nm = head(exts);
        let hit = om.get(nm);
        let st_name = (if hit.is_none() { str_off } else { hit });
        let om1 = (if hit.is_none() { map_put(om, nm, str_off) } else { om });
        let str_off1 = (if hit.is_none() { al_wrap((str_off + al_wrap((nm.len() + 1)))) } else { str_off });
        let sflush = (hit.is_none() && (sn >= 1024));
        let sdone1 = (if al_truthy(&(sflush)) { xa_obj_elf_close_blk(sblk, sdone) } else { sdone });
        let sblk0 = (if al_truthy(&(sflush)) { None } else { sblk });
        let sblk1 = (if hit.is_none() { cons(nul, cons(nm, sblk0)) } else { sblk });
        let sn1 = (if hit.is_none() { al_wrap(((if al_truthy(&(sflush)) { 0 } else { sn }) + 2)) } else { sn });
        let yflush = (yn >= 512);
        let ydone1 = (if al_truthy(&(yflush)) { xa_obj_elf_close_blk(yblk, ydone) } else { ydone });
        let yblk0 = (if al_truthy(&(yflush)) { None } else { yblk });
        let z8 = bytes_u64(0);
        let yblk1 = cons(z8, cons(z8, cons(bytes_u32(16), cons(bytes_u32(st_name), yblk0))));
        xa_obj_elf_emit_exts_fast(tail(exts), al_wrap((idx + 1)), map_put(ext_idx_m, nm, idx), om1, str_off1, sblk1, sn1, sdone1, yblk1, al_wrap(((if al_truthy(&(yflush)) { 0 } else { yn }) + 1)), ydone1, nul)
    }
}

/// Resolve an internal relocation against the compact `name -> (shndx . off)` map with exact section validation.
// local
fn xa_obj_elf_resolve_local_fast(skind: Val, sname: Val, local_m: Val) -> Val {
    let lr = local_m.get(sname);
    if lr.is_none() {
        panic!("{}", concat("xa-obj-elf-emit: unresolved internal reloc symbol: ", sname));
    } else {
        let want = xa_obj_elf_sec_shndx(skind);
        if (!(head(lr) == want)) {
            panic!("{}", concat("xa-obj-elf-emit: section mismatch for symbol ", concat(sname, concat(": expected ", concat(skind.to_string(), concat(", got ", xa_obj_elf_shndx_name(head(lr))))))));
        } else {
            lr
        }
    }
}

/// Fused zero-tuple x86-64 `.rela.text` emitter writing directly to bounded 512-entry blocks.
// local
fn xa_obj_elf_emit_x64_trelocs_fast(trelocs: Val, text_sz: Val, local_m: Val, ext_idx_m: Val, blk: Val, nblk: Val, done: Val) -> Val {
    if trelocs.is_none() {
        xa_obj_elf_join_done(xa_obj_elf_close_blk(blk, done))
    } else {
        let r = head(trelocs);
        let off = head(r);
        let r1 = tail(r);
        let kind = head(r1);
        let r2 = tail(r1);
        let skind = head(r2);
        let r3 = tail(r2);
        let sname = head(r3);
        let r4 = tail(r3);
        let addend = head(r4);
        let nextoff = head(tail(r4));
        let delta = (if (nextoff > off) { al_wrap((nextoff - off)) } else { 4 });
        if ((off < 0) || ((off + 4) > text_sz)) {
            panic!("{}", concat("xa-obj-elf-emit: x86-64 text reloc offset out of bounds: ", off.to_string()));
        } else {
            let rtype = (if (al_eq(kind, sym("x64-plt32")) || (kind == "x64-plt32")) { 4 } else { (if (al_eq(kind, sym("x64-pc32")) || (kind == "x64-pc32")) { 2 } else { panic!("{}", concat("xa-obj-elf-emit: unsupported x86-64 text reloc kind: ", kind.to_string())) }) });
            let is_ext = (al_eq(skind, sym("ext")) || (skind == "ext"));
            let lr = (if al_truthy(&(is_ext)) { None } else { xa_obj_elf_resolve_local_fast(skind, sname, local_m) });
            let sidx = (if al_truthy(&(is_ext)) { xa_obj_elf_resolve_ext(sname, ext_idx_m) } else { head(lr) });
            let ra = (if al_truthy(&(is_ext)) { (addend - delta) } else { ((tail(lr) + addend) - delta) });
            let _chk = xa_obj_elf_chk_pic_addend(ra, sname);
            let flush = (nblk >= 512);
            let done1 = (if al_truthy(&(flush)) { xa_obj_elf_close_blk(blk, done) } else { done });
            let blk0 = (if al_truthy(&(flush)) { None } else { blk });
            let blk1 = cons(bytes_u64(ra), cons(bytes_u32(sidx), cons(bytes_u32(rtype), cons(bytes_u64(off), blk0))));
            xa_obj_elf_emit_x64_trelocs_fast(tail(trelocs), text_sz, local_m, ext_idx_m, blk1, al_wrap(((if al_truthy(&(flush)) { 0 } else { nblk }) + 1)), done1)
        }
    }
}

/// Map an AArch64 relocation kind to `(rtype . allow-ext-p)`, failing closed on unsupported kinds.
// local
fn xa_obj_elf_a64_kind_info(kind: Val) -> Val {
    if (al_eq(kind, sym("a64-call26")) || (kind == "a64-call26")) {
        cons(283, true)
    } else if (al_eq(kind, sym("a64-jump26")) || (kind == "a64-jump26")) {
        cons(282, true)
    } else if (al_eq(kind, sym("a64-adrp")) || (kind == "a64-adrp")) {
        cons(275, None)
    } else if (al_eq(kind, sym("a64-add-lo12")) || (kind == "a64-add-lo12")) {
        cons(277, None)
    } else if (al_eq(kind, sym("a64-ldst64-lo12")) || (kind == "a64-ldst64-lo12")) {
        cons(286, None)
    } else if (al_eq(kind, sym("a64-ldst32-lo12")) || (kind == "a64-ldst32-lo12")) {
        cons(285, None)
    } else if (al_eq(kind, sym("a64-ldst16-lo12")) || (kind == "a64-ldst16-lo12")) {
        cons(284, None)
    } else if (al_eq(kind, sym("a64-ldst8-lo12")) || (kind == "a64-ldst8-lo12")) {
        cons(278, None)
    } else {
        panic!("{}", concat("xa-obj-elf-emit: unsupported AArch64 text reloc kind: ", kind.to_string()));
    }
}

/// Fused zero-tuple AArch64 `.rela.text` emitter writing directly to bounded 512-entry blocks.
// local
fn xa_obj_elf_emit_a64_trelocs_fast(trelocs: Val, text_sz: Val, local_m: Val, ext_idx_m: Val, blk: Val, nblk: Val, done: Val) -> Val {
    if trelocs.is_none() {
        xa_obj_elf_join_done(xa_obj_elf_close_blk(blk, done))
    } else {
        let r = head(trelocs);
        let off = head(r);
        let r1 = tail(r);
        let kind = head(r1);
        let r2 = tail(r1);
        let skind = head(r2);
        let r3 = tail(r2);
        let sname = head(r3);
        let addend = head(tail(r3));
        if ((off < 0) || ((off + 4) > text_sz) || (!((off & 3) == 0))) {
            panic!("{}", concat("xa-obj-elf-emit: AArch64 text reloc offset invalid/unaligned: ", off.to_string()));
        } else {
            let ki = xa_obj_elf_a64_kind_info(kind);
            let rtype = head(ki);
            let is_ext = (if al_truthy(&(tail(ki))) { (al_eq(skind, sym("ext")) || (skind == "ext")) } else { None });
            let lr = (if al_truthy(&(is_ext)) { None } else { xa_obj_elf_resolve_local_fast(skind, sname, local_m) });
            let sidx = (if al_truthy(&(is_ext)) { xa_obj_elf_resolve_ext(sname, ext_idx_m) } else { head(lr) });
            let ra = (if al_truthy(&(is_ext)) { addend } else { (tail(lr) + addend) });
            let _align = (if ((rtype == 286) && (!((ra & 7) == 0))) { panic!("{}", concat("xa-obj-elf-emit: misaligned 8B target for a64-ldst64-lo12: ", sname)) } else { (if ((rtype == 285) && (!((ra & 3) == 0))) { panic!("{}", concat("xa-obj-elf-emit: misaligned 4B target for a64-ldst32-lo12: ", sname)) } else { (if ((rtype == 284) && (!((ra & 1) == 0))) { panic!("{}", concat("xa-obj-elf-emit: misaligned 2B target for a64-ldst16-lo12: ", sname)) } else { None }) }) });
            let _chk = xa_obj_elf_chk_pic_addend(ra, sname);
            let flush = (nblk >= 512);
            let done1 = (if al_truthy(&(flush)) { xa_obj_elf_close_blk(blk, done) } else { done });
            let blk0 = (if al_truthy(&(flush)) { None } else { blk });
            let blk1 = cons(bytes_u64(ra), cons(bytes_u32(sidx), cons(bytes_u32(rtype), cons(bytes_u64(off), blk0))));
            xa_obj_elf_emit_a64_trelocs_fast(tail(trelocs), text_sz, local_m, ext_idx_m, blk1, al_wrap(((if al_truthy(&(flush)) { 0 } else { nblk }) + 1)), done1)
        }
    }
}

/// Fused zero-tuple `.rela.data` emitter writing directly to bounded 512-entry blocks.
// local
fn xa_obj_elf_emit_drelocs_fast(drelocs: Val, rtype_s: Val, data_sz: Val, local_m: Val, ext_idx_m: Val, blk: Val, nblk: Val, done: Val) -> Val {
    if drelocs.is_none() {
        xa_obj_elf_join_done(xa_obj_elf_close_blk(blk, done))
    } else {
        let r = head(drelocs);
        let off = head(r);
        let r1 = tail(r);
        let skind = head(r1);
        let r2 = tail(r1);
        let sname = head(r2);
        let addend = head(tail(r2));
        if ((off < 0) || ((off + 8) > data_sz)) {
            panic!("{}", concat("xa-obj-elf-emit: data reloc offset out of bounds: ", off.to_string()));
        } else {
            let is_ext = (al_eq(skind, sym("ext")) || (skind == "ext"));
            let lr = (if al_truthy(&(is_ext)) { None } else { xa_obj_elf_resolve_local_fast(skind, sname, local_m) });
            let sidx = (if al_truthy(&(is_ext)) { xa_obj_elf_resolve_ext(sname, ext_idx_m) } else { head(lr) });
            let ra = (if al_truthy(&(is_ext)) { addend } else { (tail(lr) + addend) });
            let flush = (nblk >= 512);
            let done1 = (if al_truthy(&(flush)) { xa_obj_elf_close_blk(blk, done) } else { done });
            let blk0 = (if al_truthy(&(flush)) { None } else { blk });
            let blk1 = cons(xa_obj_elf_u64_str(ra), cons(bytes_u32(sidx), cons(rtype_s, cons(bytes_u64(off), blk0))));
            xa_obj_elf_emit_drelocs_fast(tail(drelocs), rtype_s, data_sz, local_m, ext_idx_m, blk1, al_wrap(((if al_truthy(&(flush)) { 0 } else { nblk }) + 1)), done1)
        }
    }
}

/// Emit a standard ELF64 relocatable object (ET_REL) as one flat byte string from an ObjBundle (x86-64 or AArch64).
/// Sections, relocations, symbols, and strings stream into bounded string blocks to avoid per-byte cons OOM on large objects.
pub fn xa_obj_elf_emit(bundle0: Val) -> Val {
    let bundle = xa_obj_prune_bss_bundle(bundle0);
    let tmeta = xa_obj_elf_tail_meta(bundle);
    let text_sec_name = nth(0, tmeta);
    let text_align = nth(1, tmeta);
    let explicit_sz_m = nth(2, tmeta);
    let arch = xa_obj_b_arch(bundle);
    let text_p = xa_obj_b_text(bundle);
    let data_p = xa_obj_b_data(bundle);
    let bss_sz = xa_obj_b_bss(bundle);
    let trelocs = xa_obj_b_trelocs(bundle);
    let drelocs = xa_obj_b_drelocs(bundle);
    let local_defs = xa_obj_b_locals(bundle);
    let global_defs = xa_obj_b_globals(bundle);
    let raw_exts = xa_obj_b_exts(bundle);
    let is_x64 = (arch == "x86-64");
    let is_a64 = (arch == "aarch64");
    let e_machine = (if al_truthy(&(is_x64)) { 62 } else { (if al_truthy(&(is_a64)) { 183 } else { panic!("{}", concat("xa-obj-elf-emit: unsupported arch ", arch.to_string())) }) });
    let text_str = xa_obj_elf_payload_str(text_p);
    let data_str = xa_obj_elf_payload_str(data_p);
    let text_sz = text_str.len();
    let data_sz = data_str.len();
    let _ = if ((bss_sz < 0) || (text_sz > 2147483647) || (data_sz > 2147483647) || (bss_sz > 2147483647)) {
        panic!("{}", "xa-obj-elf-emit: section size exceeds small-PIC 2 GiB limit")
    } else {
        true
    };
    let ext_syms = xa_obj_elf_sort_unique_strs(raw_exts, None);
    let gpair = xa_obj_elf_check_globals_fast(global_defs, text_sz, data_sz, bss_sz, HashMap::new(), None);
    let gseen = head(gpair);
    let lpair = xa_obj_elf_index_locals_fast(local_defs, text_sz, data_sz, bss_sz, HashMap::new(), tail(gpair));
    let local_m = head(lpair);
    let __2 = xa_obj_elf_check_exts(ext_syms, gseen);
    let nxt = xa_obj_elf_next_map(xa_obj_elf_sort_ints(tail(lpair)), text_sz, HashMap::new());
    let nul = bytes_byte(0);
    let z8 = bytes_u64(0);
    let z4 = bytes_u32(0);
    let sym0_blk = vec![
        z8,
        z8,
        bytes_u32(196611),
        z4,
        z8,
        z8,
        bytes_u32(131075),
        z4,
        z8,
        z8,
        bytes_u32(65539),
        z4,
        z8,
        z8,
        z4,
        z4
    ];
    let loc_r = xa_obj_elf_emit_syms_fast(local_defs, 0, gseen, nxt, explicit_sz_m, true, HashMap::new(), 1, vec![nul], 1, None, sym0_blk, 4, None, 0, nul);
    let first_global = al_wrap((4 + head(loc_r)));
    let glob_r = xa_obj_elf_emit_syms_fast(global_defs, 1, gseen, nxt, explicit_sz_m, None, nth(1, loc_r), nth(2, loc_r), nth(3, loc_r), nth(4, loc_r), nth(5, loc_r), nth(6, loc_r), nth(7, loc_r), nth(8, loc_r), 0, nul);
    let ext_start = al_wrap((first_global + head(glob_r)));
    let ext_r = xa_obj_elf_emit_exts_fast(ext_syms, ext_start, HashMap::new(), nth(1, glob_r), nth(2, glob_r), nth(3, glob_r), nth(4, glob_r), nth(5, glob_r), nth(6, glob_r), nth(7, glob_r), nth(8, glob_r), nul);
    let ext_idx_m = head(ext_r);
    let sym_str = head(tail(ext_r));
    let str_str = head(tail(tail(ext_r)));
    let str_sz = head(tail(tail(tail(ext_r))));
    let sym_sz = sym_str.len();
    let rt_str = if al_truthy(&(is_x64)) {
        xa_obj_elf_emit_x64_trelocs_fast(trelocs, text_sz, local_m, ext_idx_m, None, 0, None)
    } else {
        xa_obj_elf_emit_a64_trelocs_fast(trelocs, text_sz, local_m, ext_idx_m, None, 0, None)
    };
    let rd_str = xa_obj_elf_emit_drelocs_fast(drelocs, bytes_u32((if al_truthy(&(is_x64)) { 1 } else { 257 })), data_sz, local_m, ext_idx_m, None, 0, None);
    let rt_sz = rt_str.len();
    let rd_sz = rd_str.len();
    let leaf_note = {
        let m = xa_obj_b_leaf_meta(bundle);
        if m.is_none() {
            None
        } else {
            xa_obj_leaf_elf_note(m)
        }
    };
    let shs = xa_obj_elf_build_shstr(text_sec_name, (!leaf_note.is_none()));
    let shstr_str = nth(0, shs);
    let shstr_sz = shstr_str.len();
    let _uchk = if ((first_global > 4294967295) || (ext_start > 4294967295) || (str_sz > 4294967295)) {
        panic!("{}", "xa-obj-elf-emit: symbol/string table exceeds 32-bit ELF limit")
    } else {
        true
    };
    let _achk = if (numberp(text_align) && (text_align > 0) && ((text_align & al_wrap((text_align - 1))) == 0)) {
        true
    } else {
        panic!("{}", concat("xa-obj-elf-emit: text section alignment must be a positive power of two: ", text_align.to_string()))
    };
    let text_off = xa_obj_elf_align(64, text_align);
    let pad_ehdr = al_wrap((text_off - 64));
    let data_off = xa_obj_elf_align(al_wrap((text_off + text_sz)), 16);
    let pad_text = al_wrap((data_off - al_wrap((text_off + text_sz))));
    let after_data = al_wrap((data_off + data_sz));
    let bss_off = xa_obj_elf_align(after_data, 16);
    let rt_off = xa_obj_elf_align(after_data, 8);
    let pad_rt = al_wrap((rt_off - after_data));
    let rd_off = al_wrap((rt_off + rt_sz));
    let sym_off = al_wrap((rd_off + rd_sz));
    let str_off = al_wrap((sym_off + sym_sz));
    let shstr_off = al_wrap((str_off + str_sz));
    let gnustack_off = al_wrap((shstr_off + shstr_sz));
    let leaf_off = xa_obj_elf_align(gnustack_off, 4);
    let leaf_end = (if leaf_note.is_none() { gnustack_off } else { al_wrap((leaf_off + leaf_note.len())) });
    let shdr_off = xa_obj_elf_align(leaf_end, 8);
    let pad_shdr = al_wrap((shdr_off - leaf_end));
    let ehdr_str = xa_obj_elf_blist_str_loop(reverse(xa_obj_elf_push_ehdr(e_machine, shdr_off, (if leaf_note.is_none() { 10 } else { 11 }), 8, None)), None, 0, None);
    let shdr_rev = {
        let __th_1 = None;
        let __th_2 = xa_obj_elf_push_shdr(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, __th_1);
        let __th_3 = xa_obj_elf_push_shdr(nth(1, shs), 1, 6, 0, text_off, text_sz, 0, 0, text_align, 0, __th_2);
        let __th_4 = xa_obj_elf_push_shdr(nth(2, shs), 1, 3, 0, data_off, data_sz, 0, 0, 16, 0, __th_3);
        let __th_5 = xa_obj_elf_push_shdr(nth(3, shs), 8, 3, 0, bss_off, bss_sz, 0, 0, 16, 0, __th_4);
        let __th_6 = xa_obj_elf_push_shdr(nth(4, shs), 4, 64, 0, rt_off, rt_sz, 6, 1, 8, 24, __th_5);
        let __th_7 = xa_obj_elf_push_shdr(nth(5, shs), 4, 64, 0, rd_off, rd_sz, 6, 2, 8, 24, __th_6);
        let __th_8 = xa_obj_elf_push_shdr(nth(6, shs), 2, 0, 0, sym_off, sym_sz, 7, first_global, 8, 24, __th_7);
        let __th_9 = xa_obj_elf_push_shdr(nth(7, shs), 3, 0, 0, str_off, str_sz, 0, 0, 1, 0, __th_8);
        let __th_10 = xa_obj_elf_push_shdr(nth(8, shs), 3, 0, 0, shstr_off, shstr_sz, 0, 0, 1, 0, __th_9);
        let __th_11 = xa_obj_elf_push_shdr(nth(9, shs), 1, 0, 0, gnustack_off, 0, 0, 0, 1, 0, __th_10);
        xa_be_leaf_elf_note_shdr(leaf_note, nth(10, shs), leaf_off, __th_11)
    };
    let shdr_str = xa_obj_elf_blist_str_loop(reverse(shdr_rev), None, 0, None);
    bytes_concat(
        vec![
            ehdr_str,
            xa_obj_elf_zeros_str(pad_ehdr),
            text_str,
            xa_obj_elf_zeros_str(pad_text),
            data_str,
            xa_obj_elf_zeros_str(pad_rt),
            rt_str,
            rd_str,
            sym_str,
            str_str,
            shstr_str,
            if leaf_note.is_none() {
                ""
            } else {
                xa_obj_elf_zeros_str(al_wrap((leaf_off - gnustack_off)))
            },
            (if leaf_note.is_none() { "" } else { leaf_note }),
            xa_obj_elf_zeros_str(pad_shdr),
            shdr_str
        ]
    )
}

/// Convert a list of byte integers (0..255) into a list of 1-byte strings for bytes-concat.
pub fn xa_obj_bytes_to_strs(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        xa_obj_bytes_to_strs(tail(xs), cons(bytes_byte(head(xs)), acc))
    }
}

/// Write a raw object binary string (or byte list, streamed in bounded 4 KiB blocks) directly to disk at path.
// !caps: !fs-rw
pub fn xa_obj_write_file(path: Val, byte_list: Val) -> Val {
    let bin = if stringp(byte_list) {
        byte_list
    } else {
        xa_obj_elf_blist_str_loop(byte_list, None, 0, None)
    };
    write_file(path, bin)
}

/// Report whether GPR `r` is a SysV callee-saved register allowed in a framed prologue save list (excluding rbp/rsp).
// local
fn xa_ffi_cstr_csave_reg_p(r: Val) -> Val {
    (if numberp(r) { xa_be_x64_leaf_in_p(r, vec![3, 12, 13, 14, 15]) } else { None })
}

/// Report whether GPR `r` is volatile or saved by the function's own prologue.
// local
fn xa_ffi_cstr_reg_ok_p(r: Val, allowed: Val) -> Val {
    if numberp(r) {
        al_or(xa_be_x64_leaf_reg_ok_p(r), || xa_be_x64_leaf_in_p(r, allowed))
    } else {
        None
    }
}

/// Parse optional counted/NHR frame prologue right after entry label & stripped stack guard.
/// Returns `(list framed-p saved-pairs pro-ir rest)` or `'fail`.
// local
fn xa_ffi_cstr_parse_pro_push(xs: Val, slot_off: Val, saved: Val, pro: Val) -> Val {
    if (pairp(xs) &&
        pairp(head(xs)) &&
        (head(head(xs)) == 18) &&
        al_truthy(&(xa_ffi_cstr_csave_reg_p(nth(1, head(xs)))))) {
        xa_ffi_cstr_parse_pro_push(tail(xs), al_wrap((slot_off - 8)), cons(cons(nth(1, head(xs)), slot_off), saved), cons(head(xs), pro))
    } else if (pairp(xs) && pairp(head(xs)) && (head(head(xs)) == 20) && numberp(nth(1, head(xs)))) {
        xa_ffi_cstr_parse_pro_push(tail(xs), al_wrap((slot_off - 8)), saved, cons(head(xs), pro))
    } else {
        vec![xs, saved, pro]
    }
}

/// Parse optional `sub rsp, imm` and raw callee-saved saves `mov [rbp + neg], reg` at end of prologue.
// local
fn xa_ffi_cstr_parse_pro_raw(xs: Val, saved: Val, pro: Val) -> Val {
    if (pairp(xs) &&
        pairp(head(xs)) &&
        (head(head(xs)) == 3) &&
        (nth(1, head(xs)) == 5) &&
        numberp(nth(2, head(xs))) &&
        (nth(2, head(xs)) < 0) &&
        al_truthy(&(xa_ffi_cstr_csave_reg_p(nth(3, head(xs)))))) {
        xa_ffi_cstr_parse_pro_raw(tail(xs), cons(cons(nth(3, head(xs)), nth(2, head(xs))), saved), cons(head(xs), pro))
    } else if (pairp(xs) &&
        pairp(head(xs)) &&
        (head(head(xs)) == 142) &&
        (nth(1, head(xs)) == 5) &&
        numberp(nth(2, head(xs))) &&
        (nth(2, head(xs)) < 0)) {
        xa_ffi_cstr_parse_pro_raw(tail(xs), saved, cons(head(xs), pro))
    } else {
        vec![xs, saved, pro]
    }
}

/// Parse optional standard Alien frame prologue from `xs`; returns `(list framed-p saved-pairs pro-ir rest)` or `'fail`.
// local
fn xa_ffi_cstr_parse_prologue(xs: Val) -> Val {
    if (!(pairp(xs) && (head(xs) == vec![18, 5]))) {
        vec![None, None, None, xs]
    } else if (!(pairp(tail(xs)) &&
        (nth(1, xs) == vec![1, 5, 4]) &&
        pairp(tail(tail(xs))) &&
        pairp(nth(2, xs)) &&
        (head(nth(2, xs)) == 20))) {
        sym("fail")
    } else {
        let p0 = vec![nth(2, xs), nth(1, xs), nth(0, xs)];
        let p1 = xa_ffi_cstr_parse_pro_push(tail(tail(tail(xs))), -16, None, p0);
        let r1 = nth(0, p1);
        let has_sub = (
            pairp(r1) &&
            (
                pairp(head(r1)) &&
                (
                    (head(head(r1)) == 12) &&
                    (
                        (nth(1, head(r1)) == 4) &&
                        (numberp(nth(2, head(r1))) && ((nth(2, head(r1)) > 0) && (nth(2, head(r1)) <= 2048)))
                    )
                )
            )
        );
        let r2 = (if al_truthy(&(has_sub)) { tail(r1) } else { r1 });
        let pro2 = (if al_truthy(&(has_sub)) { cons(head(r1), nth(2, p1)) } else { nth(2, p1) });
        let p2 = xa_ffi_cstr_parse_pro_raw(r2, nth(1, p1), pro2);
        vec![true, reverse(nth(1, p2)), reverse(nth(2, p2)), nth(0, p2)]
    }
}

/// Extract just the register numbers from `saved-pairs` `((reg . off) ...)`.
// local
fn xa_ffi_cstr_saved_regs(pairs: Val, acc: Val) -> Val {
    if pairs.is_none() {
        acc
    } else {
        xa_ffi_cstr_saved_regs(tail(pairs), cons(head(head(pairs)), acc))
    }
}

/// Check whether a non-entry MIR block unconditionally executes a cold bailout `call`/`jmp` before any other exit.
// local
fn xa_ffi_cstr_mir_bail_blk_p(xs: Val) -> Val {
    if xs.is_none() {
        None
    } else if al_truthy(&(xa_be_x64_leaf_stack_chk_p(xs))) {
        xa_ffi_cstr_mir_bail_blk_p(tail(tail(tail(xs))))
    } else if (!pairp(head(xs))) {
        None
    } else {
        let op = head(head(xs));
        if ((op == 9) || (op == 7)) {
            xa_ffi_cstr_rt_bail_p(nth(1, head(xs)))
        } else if ((op == 5) || (op == 6) || (op == 8) || (op == 21)) {
            None
        } else {
            xa_ffi_cstr_mir_bail_blk_p(tail(xs))
        }
    }
}

/// Map MIR call/tail-jump target `tgt` to either a whitelisted `rt_lib_cstr_*` helper or a cloned user label in `cl-map`.
// local
fn xa_ffi_cstr_map_callee(tgt: Val, cl_map: Val) -> Val {
    let rt = xa_ffi_cstr_rt_map(tgt);
    if (!rt.is_none()) {
        rt
    } else {
        cl_map.get(tgt)
    }
}

/// Report whether flags in `live` are dead starting at `xs` (supporting frame/string loads and calls).
// local
fn xa_ffi_cstr_flags_dead_p(xs: Val, live: Val, tails: Val, seen: Val) -> Val {
    if live.is_none() {
        true
    } else if (xs.is_none() || (!pairp(head(xs)))) {
        None
    } else if ((head(head(xs)) == 21) || (head(head(xs)) == 9)) {
        true
    } else if (head(head(xs)) == 0) {
        if seen.contains_key(nth(1, head(xs))) {
            None
        } else {
            xa_ffi_cstr_flags_dead_p(tail(xs), live, tails, map_put(seen, nth(1, head(xs)), true))
        }
    } else if al_truthy(&(xa_be_x64_leaf_in_p(head(head(xs)), vec![7, 8]))) {
        let tg = nth(1, head(xs));
        if seen.contains_key(tg) {
            None
        } else if tails.contains_key(tg) {
            xa_ffi_cstr_flags_dead_p(tails.get(tg), live, tails, map_put(seen, tg, true))
        } else {
            true
        }
    } else if al_truthy(&(xa_be_x64_leaf_flags_use_p(head(xs)))) {
        None
    } else if al_truthy(&(xa_be_x64_leaf_in_p(head(head(xs)), vec![2, 3, 15, 18, 19, 20, 38, 40, 142]))) {
        xa_ffi_cstr_flags_dead_p(tail(xs), live, tails, seen)
    } else if al_truthy(&(xa_be_x64_leaf_in_p(
        head(head(xs)),
        vec![
            1,
            4,
            10,
            11,
            12,
            13,
            14,
            16,
            22,
            23,
            24,
            25,
            26,
            27,
            28,
            31,
            32,
            33,
            34,
            35,
            36,
            37,
            51,
            191,
            56,
            57,
            58,
            61,
            62,
            67,
            69,
            77,
            78,
            79,
            80,
            83,
            86,
            87,
            88,
            89,
            90,
            91,
            92,
            94,
            152,
            168,
            184,
            185,
            189,
            195,
            137,
            183,
            138,
            207,
            139,
            141,
            145,
            148,
            163,
            262
        ]
    ))) {
        xa_ffi_cstr_flags_dead_p(tail(xs), xa_be_x64_leaf_minus(live, xa_be_x64_leaf_flags_def(head(xs)), None), tails, seen)
    } else {
        None
    }
}

/// Report whether MIR instruction `ins` may read GPR `r` (supporting memory loads/stores, calls, and frame ops).
// local
fn xa_ffi_cstr_reads_reg_p(ins: Val, r: Val) -> Val {
    let op = head(ins);
    if al_truthy(&(xa_be_x64_leaf_in_p(
        op,
        vec![
            0,
            4,
            5,
            6,
            7,
            8,
            15,
            16,
            19,
            20,
            21,
            51,
            80,
            83,
            86,
            87,
            88,
            89,
            90,
            91,
            94,
            152,
            168,
            184,
            185,
            191,
            195,
            262
        ]
    ))) {
        None
    } else if (op == 9) {
        xa_be_x64_leaf_reg_ok_p(r)
    } else if ((op == 2) || (op == 38)) {
        (nth(2, ins) == r)
    } else if (op == 3) {
        ((nth(1, ins) == r) || (nth(3, ins) == r))
    } else if ((op == 142) || (op == 18)) {
        (nth(1, ins) == r)
    } else if (op == 40) {
        ((nth(2, ins) == r) || (nth(3, ins) == r))
    } else {
        xa_be_x64_leaf_reads_reg_p(ins, r)
    }
}

/// Report whether MIR instruction `ins` may write GPR `r`.
// local
fn xa_ffi_cstr_writes_reg_p(ins: Val, r: Val) -> Val {
    let op = head(ins);
    if al_truthy(&(xa_be_x64_leaf_in_p(
        op,
        vec![
            0,
            3,
            5,
            6,
            7,
            8,
            10,
            13,
            18,
            20,
            21,
            22,
            28,
            51,
            79,
            83,
            86,
            87,
            88,
            89,
            90,
            91,
            92,
            94,
            142,
            152,
            168,
            184,
            185,
            191,
            195,
            262
        ]
    ))) {
        None
    } else if (op == 9) {
        xa_be_x64_leaf_reg_ok_p(r)
    } else if al_truthy(&(xa_be_x64_leaf_in_p(op, vec![76, 140, 145]))) {
        (nth(2, ins) == r)
    } else if al_truthy(&(xa_be_x64_leaf_in_p(
        op,
        vec![
            1,
            2,
            4,
            11,
            12,
            14,
            15,
            16,
            19,
            23,
            24,
            25,
            26,
            27,
            29,
            30,
            31,
            32,
            33,
            34,
            35,
            36,
            37,
            38,
            40,
            56,
            57,
            58,
            61,
            62,
            67,
            69,
            77,
            78,
            80,
            137,
            138,
            139,
            141,
            148,
            163,
            183,
            189,
            207
        ]
    ))) {
        (nth(1, ins) == r)
    } else {
        true
    }
}

/// Report whether MIR instruction `ins` unconditionally overwrites GPR `r` without reading `r`.
// local
fn xa_ffi_cstr_defs_reg_p(ins: Val, r: Val) -> Val {
    let op = head(ins);
    if (op == 9) {
        if al_truthy(&(xa_be_x64_leaf_reg_ok_p(r))) {
            ((!(r == 7)) && ((!(r == 6)) && ((!(r == 2)) && ((!(r == 1)) && ((!(r == 8)) && (!(r == 9)))))))
        } else {
            None
        }
    } else if ((op == 15) || (op == 70)) {
        (nth(1, ins) == r)
    } else if ((op == 2) || (op == 38)) {
        ((nth(1, ins) == r) && (!(nth(2, ins) == r)))
    } else if (op == 40) {
        ((nth(1, ins) == r) && ((!(nth(2, ins) == r)) && (!(nth(3, ins) == r))))
    } else {
        xa_be_x64_leaf_pure_def_p(ins, r)
    }
}

/// Worklist check proving GPR `r` is dead on every path in `wl` (fails closed at end-of-stream).
// local
fn xa_ffi_cstr_reg_dead_wl(wl: Val, r: Val, tails: Val, seen: Val) -> Val {
    if wl.is_none() {
        true
    } else {
        let xs = head(wl);
        let rest = tail(wl);
        if (xs.is_none() || (!pairp(head(xs)))) {
            None
        } else if (((r == 0) || (r == 10) || (r == 11)) && al_truthy(&(xa_ffi_cstr_mir_bail_blk_p(xs)))) {
            xa_ffi_cstr_reg_dead_wl(rest, r, tails, seen)
        } else if (head(head(xs)) == 21) {
            if (r == 0) {
                None
            } else {
                xa_ffi_cstr_reg_dead_wl(rest, r, tails, seen)
            }
        } else if (head(head(xs)) == 9) {
            if ((r == 10) || (r == 11) || (r == 0)) {
                xa_ffi_cstr_reg_dead_wl(rest, r, tails, seen)
            } else {
                None
            }
        } else if (head(head(xs)) == 0) {
            let l = nth(1, head(xs));
            if seen.contains_key(l) {
                xa_ffi_cstr_reg_dead_wl(rest, r, tails, seen)
            } else {
                xa_ffi_cstr_reg_dead_wl(cons(tail(xs), rest), r, tails, map_put(seen, l, true))
            }
        } else if al_truthy(&(xa_be_x64_leaf_in_p(head(head(xs)), vec![7, 8]))) {
            let tg = nth(1, head(xs));
            if seen.contains_key(tg) {
                xa_ffi_cstr_reg_dead_wl(rest, r, tails, seen)
            } else if tails.contains_key(tg) {
                xa_ffi_cstr_reg_dead_wl(cons(tails.get(tg), rest), r, tails, map_put(seen, tg, true))
            } else if ((r == 0) || (r == 10) || (r == 11)) {
                xa_ffi_cstr_reg_dead_wl(rest, r, tails, seen)
            } else {
                None
            }
        } else if al_truthy(&(xa_be_x64_leaf_in_p(head(head(xs)), vec![5, 6]))) {
            let tg = nth(2, head(xs));
            let wl1 = cons(tail(xs), rest);
            if seen.contains_key(tg) {
                xa_ffi_cstr_reg_dead_wl(wl1, r, tails, seen)
            } else if tails.contains_key(tg) {
                xa_ffi_cstr_reg_dead_wl(cons(tails.get(tg), wl1), r, tails, map_put(seen, tg, true))
            } else {
                None
            }
        } else if al_truthy(&(xa_ffi_cstr_reads_reg_p(head(xs), r))) {
            None
        } else if al_truthy(&(xa_ffi_cstr_defs_reg_p(head(xs), r))) {
            xa_ffi_cstr_reg_dead_wl(rest, r, tails, seen)
        } else {
            xa_ffi_cstr_reg_dead_wl(cons(tail(xs), rest), r, tails, seen)
        }
    }
}

/// Prune redundant tag-2 checks (`lea tmp, [reg - 2]; test tmp, 7; jne trap`) at entry for proven `c-str` arg regs.
// local
fn xa_ffi_cstr_strip_tag2(xs: Val, cregs: Val, tails: Val, acc: Val) -> Val {
    if (cregs.is_none() || xs.is_none() || (!pairp(head(xs)))) {
        xa_rev_prepend(acc, xs)
    } else if (pairp(tail(xs)) &&
        pairp(tail(tail(xs))) &&
        pairp(nth(1, xs)) &&
        pairp(nth(2, xs)) &&
        (head(head(xs)) == 14) &&
        al_truthy(&(xa_be_x64_leaf_in_p(nth(2, head(xs)), cregs))) &&
        (nth(3, head(xs)) == -2) &&
        (head(nth(1, xs)) == 13) &&
        (nth(1, nth(1, xs)) == nth(1, head(xs))) &&
        (nth(2, nth(1, xs)) == 7) &&
        al_truthy(&(xa_be_x64_leaf_in_p(head(nth(2, xs)), vec![5, 6]))) &&
        (nth(1, nth(2, xs)) == "ne")) {
        let tmp = nth(1, head(xs));
        let rest = tail(tail(tail(xs)));
        if ((!(al_truthy(&(xa_be_x64_leaf_in_p(tmp, cregs))))) &&
            al_truthy(&(xa_ffi_cstr_flags_dead_p(rest, xa_be_x64_leaf_all_flags(), tails, HashMap::new()))) &&
            al_truthy(&(xa_ffi_cstr_reg_dead_wl(vec![rest], tmp, tails, HashMap::new())))) {
            xa_ffi_cstr_strip_tag2(rest, cregs, tails, acc)
        } else {
            xa_rev_prepend(acc, xs)
        }
    } else if (head(head(xs)) == 1) {
        let dst = nth(1, head(xs));
        let src = nth(2, head(xs));
        let cr1 = xa_be_x64_leaf_drop_reg(dst, cregs, None);
        let cr2 = (if al_truthy(&(xa_be_x64_leaf_in_p(src, cregs))) { cons(dst, cr1) } else { cr1 });
        xa_ffi_cstr_strip_tag2(tail(xs), cr2, tails, cons(head(xs), acc))
    } else {
        xa_rev_prepend(acc, xs)
    }
}

/// Check whether a single reachable non-bailout block permits dropping an empty `rbp` frame (no rbp spills, tail calls only).
// local
fn xa_ffi_cstr_ef_insts_ok_p(xs: Val, cl_map: Val) -> Val {
    if xs.is_none() {
        true
    } else {
        let ins = head(xs);
        let rest = tail(xs);
        let op = (if pairp(ins) { head(ins) } else { None });
        if ((op == 9) &&
            (!((xa_ffi_cstr_map_callee(nth(1, ins), cl_map)).is_none())) &&
            pairp(rest) &&
            (head(rest) == vec![1, 4, 5]) &&
            pairp(tail(rest)) &&
            (nth(1, rest) == vec![19, 5]) &&
            pairp(tail(tail(rest))) &&
            (nth(2, rest) == vec![21])) {
            true
        } else if (op == 9) {
            None
        } else if ((ins == vec![1, 4, 5]) && pairp(rest) && (head(rest) == vec![19, 5])) {
            true
        } else if (((op == 2) && (nth(2, ins) == 5)) || (((op == 3) || (op == 142)) && (nth(1, ins) == 5))) {
            None
        } else {
            xa_ffi_cstr_ef_insts_ok_p(rest, cl_map)
        }
    }
}

/// Check whether all reachable non-bailout blocks of a zero-callee-save framed function allow empty-frame elimination.
// local
fn xa_ffi_cstr_empty_frame_ok_p(blks: Val, seen: Val, bail_bm: Val, cl_map: Val) -> Val {
    if blks.is_none() {
        true
    } else if (seen.get(head(head(blks))).is_none() || al_truthy(&(bail_bm.get(head(head(blks)))))) {
        xa_ffi_cstr_empty_frame_ok_p(tail(blks), seen, bail_bm, cl_map)
    } else if al_truthy(&(xa_ffi_cstr_ef_insts_ok_p(tail(head(blks)), cl_map))) {
        xa_ffi_cstr_empty_frame_ok_p(tail(blks), seen, bail_bm, cl_map)
    } else {
        None
    }
}

/// Split entry instructions into `(pre . post)` where `pre` ends at the last straight-line `(2 dst r 6)` before any branch/38/40/write-r.
// local
fn xa_ffi_cstr_hoist_split(xs: Val, r: Val, cur: Val, last_pre: Val, last_post: Val) -> Val {
    if xs.is_none() {
        cons(last_pre, last_post)
    } else {
        let ins = head(xs);
        let op = (if pairp(ins) { head(ins) } else { None });
        if ((!numberp(op)) ||
            al_truthy(&(xa_be_x64_leaf_in_p(op, vec![5, 6, 7, 8, 9, 21, 38, 40]))) ||
            al_truthy(&(xa_ffi_cstr_writes_reg_p(ins, r)))) {
            cons(last_pre, last_post)
        } else if ((op == 2) && (nth(2, ins) == r) && (nth(3, ins) == 6)) {
            let cur1 = cons(ins, cur);
            xa_ffi_cstr_hoist_split(tail(xs), r, cur1, reverse(cur1), tail(xs))
        } else {
            xa_ffi_cstr_hoist_split(tail(xs), r, cons(ins, cur), last_pre, last_post)
        }
    }
}

/// Check whether instructions `xs` use `r` strictly as `base` of `38`/`40` (`disp >= 14`, never written, no calls/ext-tails).
/// Returns `(cons ok-p saw-byte-ld-p)`.
// local
fn xa_ffi_cstr_hoist_tail_ok(xs: Val, r: Val, lm: Val, saw: Val) -> Val {
    if xs.is_none() {
        cons(true, saw)
    } else {
        let ins = head(xs);
        let op = (if pairp(ins) { head(ins) } else { None });
        if (op == 9) {
            cons(None, None)
        } else if (((op == 7) || (op == 8)) && (!(lm.contains_key(nth(1, ins))))) {
            cons(None, None)
        } else if al_truthy(&(xa_ffi_cstr_writes_reg_p(ins, r))) {
            cons(None, None)
        } else if ((op == 38) && (nth(2, ins) == r)) {
            if (numberp(nth(3, ins)) && (nth(3, ins) >= 14)) {
                xa_ffi_cstr_hoist_tail_ok(tail(xs), r, lm, true)
            } else {
                cons(None, None)
            }
        } else if ((op == 40) && (nth(2, ins) == r)) {
            let disp = (if pairp(tail(tail(tail(tail(ins))))) { nth(4, ins) } else { 0 });
            if ((!(nth(3, ins) == r)) && numberp(disp) && (disp >= 14)) {
                xa_ffi_cstr_hoist_tail_ok(tail(xs), r, lm, true)
            } else {
                cons(None, None)
            }
        } else if al_truthy(&(xa_ffi_cstr_reads_reg_p(ins, r))) {
            cons(None, None)
        } else {
            xa_ffi_cstr_hoist_tail_ok(tail(xs), r, lm, saw)
        }
    }
}

/// Verify `r` satisfies loop-invariant `c_ptr` hoisting across `post` and every other reachable non-bailout block.
// local
fn xa_ffi_cstr_hoist_blks_ok(blks: Val, seen: Val, bail_bm: Val, entry: Val, r: Val, lm: Val, saw: Val) -> Val {
    if blks.is_none() {
        saw
    } else if al_truthy(&({
        let lbl = head(head(blks));
        if (lbl == entry) {
            true
        } else {
            (if seen.get(lbl).is_none() { true } else { bail_bm.get(lbl) })
        }
    })) {
        xa_ffi_cstr_hoist_blks_ok(tail(blks), seen, bail_bm, entry, r, lm, saw)
    } else {
        let hr = xa_ffi_cstr_hoist_tail_ok(tail(head(blks)), r, lm, saw);
        if (!al_truthy(&(head(hr)))) {
            None
        } else {
            xa_ffi_cstr_hoist_blks_ok(tail(blks), seen, bail_bm, entry, r, lm, tail(hr))
        }
    }
}

/// Find the first arg GPR in `regs` eligible for `mov r, [r + 14]` entry hoisting; returns `(r pre post)` or nil.
// local
fn xa_ffi_cstr_find_hoist(regs: Val, entry_xs: Val, blks: Val, seen: Val, bail_bm: Val, entry: Val, lm: Val) -> Val {
    if regs.is_none() {
        None
    } else {
        let r = head(regs);
        let sp = xa_ffi_cstr_hoist_split(entry_xs, r, None, None, entry_xs);
        let pr = xa_ffi_cstr_hoist_tail_ok(tail(sp), r, lm, None);
        if (al_truthy(&(head(pr))) &&
            al_truthy(&(xa_ffi_cstr_hoist_blks_ok(blks, seen, bail_bm, entry, r, lm, tail(pr))))) {
            vec![r, head(sp), tail(sp)]
        } else {
            xa_ffi_cstr_find_hoist(tail(regs), entry_xs, blks, seen, bail_bm, entry, lm)
        }
    }
}

/// Check one register-only scalar ALU/compare/shift/cmov/setcc instruction against `allowed` GPRs.
// local
fn xa_ffi_cstr_alu_ok_p(ins: Val, allowed: Val) -> Val {
    let op = (if pairp(ins) { head(ins) } else { None });
    if (!numberp(op)) {
        None
    } else if ((op == 51) || (op == 191)) {
        true
    } else if al_truthy(&(xa_be_x64_leaf_in_p(
        op,
        vec![1, 14, 22, 23, 24, 25, 26, 27, 28, 29, 30, 37, 56, 69, 77, 78, 189, 139, 163]
    ))) {
        if al_truthy(&(xa_ffi_cstr_reg_ok_p(nth(1, ins), allowed))) {
            xa_ffi_cstr_reg_ok_p(nth(2, ins), allowed)
        } else {
            None
        }
    } else if al_truthy(&(xa_be_x64_leaf_in_p(
        op,
        vec![4, 10, 11, 12, 13, 31, 32, 33, 34, 35, 36, 57, 58, 61, 62, 67, 137, 183, 138, 207, 141]
    ))) {
        xa_ffi_cstr_reg_ok_p(nth(1, ins), allowed)
    } else if (op == 148) {
        if al_truthy(&(xa_ffi_cstr_reg_ok_p(nth(1, ins), allowed))) {
            if al_truthy(&(xa_ffi_cstr_reg_ok_p(nth(2, ins), allowed))) {
                xa_ffi_cstr_reg_ok_p(nth(3, ins), allowed)
            } else {
                None
            }
        } else {
            None
        }
    } else if (op == 76) {
        if al_truthy(&(xa_ffi_cstr_reg_ok_p(nth(2, ins), allowed))) {
            xa_ffi_cstr_reg_ok_p(nth(3, ins), allowed)
        } else {
            None
        }
    } else if (op == 140) {
        xa_ffi_cstr_reg_ok_p(nth(2, ins), allowed)
    } else if (op == 145) {
        if al_truthy(&(xa_be_x64_leaf_in_p(nth(1, ins), vec![8, 16, 32]))) {
            if al_truthy(&(xa_ffi_cstr_reg_ok_p(nth(2, ins), allowed))) {
                xa_ffi_cstr_reg_ok_p(nth(3, ins), allowed)
            } else {
                None
            }
        } else {
            None
        }
    } else if (op == 16) {
        if al_truthy(&(xa_ffi_cstr_reg_ok_p(nth(1, ins), allowed))) {
            (nth(2, ins) == "rt_val_t")
        } else {
            None
        }
    } else if (op == 15) {
        if al_truthy(&(xa_ffi_cstr_reg_ok_p(nth(1, ins), allowed))) {
            if stringp(nth(2, ins)) {
                al_or(
                    (if ((nth(2, ins)).len() >= 5) { string_eq_at(nth(2, ins), 0, "xstr_") } else { None }),
                    || (if ((nth(2, ins)).len() >= 7) { string_eq_at(nth(2, ins), 0, "xbx_db_") } else { None })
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

/// Scan one non-bailout MIR block for reachable successor labels; external tail-jumps and cold bail tails are allowed.
// local
fn xa_ffi_cstr_mir_succs(xs: Val, lm: Val, cl_map: Val, acc: Val) -> Val {
    if xs.is_none() {
        cons(acc, true)
    } else if al_truthy(&(xa_ffi_cstr_mir_bail_blk_p(xs))) {
        cons(acc, None)
    } else {
        let ins = head(xs);
        let op = (if pairp(ins) { head(ins) } else { None });
        if (op == 21) {
            cons(acc, None)
        } else if ((op == 7) || (op == 8)) {
            let tg = nth(1, ins);
            if lm.contains_key(tg) {
                cons(cons(tg, acc), None)
            } else if (!((xa_ffi_cstr_map_callee(tg, cl_map)).is_none())) {
                cons(acc, None)
            } else {
                sym("fail")
            }
        } else if ((op == 5) || (op == 6)) {
            if lm.contains_key(nth(2, ins)) {
                xa_ffi_cstr_mir_succs(tail(xs), lm, cl_map, cons(nth(2, ins), acc))
            } else {
                sym("fail")
            }
        } else {
            xa_ffi_cstr_mir_succs(tail(xs), lm, cl_map, acc)
        }
    }
}

/// Reachability walk over MIR blocks, treating bailout blocks as terminal leaves.
// local
fn xa_ffi_cstr_mir_reach(wl: Val, bm: Val, nxt: Val, lm: Val, cl_map: Val, bail_bm: Val, seen: Val) -> Val {
    if wl.is_none() {
        seen
    } else if al_truthy(&(seen.get(head(wl)))) {
        xa_ffi_cstr_mir_reach(tail(wl), bm, nxt, lm, cl_map, bail_bm, seen)
    } else if al_truthy(&(bail_bm.get(head(wl)))) {
        xa_ffi_cstr_mir_reach(tail(wl), bm, nxt, lm, cl_map, bail_bm, map_put(seen, head(wl), true))
    } else {
        let sr = xa_ffi_cstr_mir_succs(bm.get(head(wl)), lm, cl_map, None);
        if al_eq(sr, sym("fail")) {
            sym("fail")
        } else if (al_truthy(&(tail(sr))) && (!nxt.contains_key(head(wl)))) {
            sym("fail")
        } else {
            xa_ffi_cstr_mir_reach(xa_rev_prepend(
                head(sr),
                (if al_truthy(&(tail(sr))) { cons(nxt.get(head(wl)), tail(wl)) } else { tail(wl) })
            ), bm, nxt, lm, cl_map, bail_bm, map_put(seen, head(wl), true))
        }
    }
}

/// Mark every non-entry MIR block that unconditionally calls/jumps to a bailout routine.
// local
fn xa_ffi_cstr_mark_bail_blks(blks: Val, entry: Val, bm: Val) -> Val {
    if blks.is_none() {
        bm
    } else {
        let b = head(blks);
        let lbl = head(b);
        xa_ffi_cstr_mark_bail_blks(tail(blks), entry, if ((!(lbl == entry)) && al_truthy(&(xa_ffi_cstr_mir_bail_blk_p(tail(b))))) {
            map_put(bm, lbl, true)
        } else {
            bm
        })
    }
}

/// Emit rewritten byte load (`movzx-rm8` when `idx` is nil, `movzx-rx8` when `idx` is a GPR) onto reversed `acc`.
// local
fn xa_ffi_cstr_emit_byte_ld(dst: Val, base: Val, idx: Val, disp: Val, only_bor: Val, hreg: Val, pfx: Val, cnt: Val, rest: Val, tails: Val, acc: Val) -> Val {
    let nd = al_wrap((disp - 14));
    if (numberp(hreg) && (base == hreg)) {
        let ld = (if idx.is_none() { vec![38, dst, base, nd] } else { (if (nd == 0) { vec![40, dst, base, idx] } else { vec![40, dst, base, idx, nd] }) });
        cons(cnt, cons(ld, acc))
    } else {
        let ld = (if idx.is_none() { vec![38, dst, 11, nd] } else { (if (nd == 0) { vec![40, dst, 11, idx] } else { vec![40, dst, 11, idx, nd] }) });
        let r11_ok = if (dst == 11) {
            true
        } else {
            xa_ffi_cstr_reg_dead_wl(vec![rest], 11, tails, HashMap::new())
        };
        if (!al_truthy(&(r11_ok))) {
            sym("fail")
        } else if al_truthy(&(only_bor)) {
            cons(al_wrap((cnt + 1)), cons(ld, cons(vec![2, 11, base, 14], acc)))
        } else if (!(al_truthy(&(xa_ffi_cstr_flags_dead_p(rest, xa_be_x64_leaf_all_flags(), tails, HashMap::new()))))) {
            sym("fail")
        } else {
            let l_dn = concat(pfx, concat("bd_", cnt.to_string()));
            cons(
                al_wrap((cnt + 1)),
                xa_rev_prepend(
                    vec![
                        vec![2, 11, base, -2],
                        vec![28, 11, 11],
                        vec![2, 11, base, 14],
                        vec![5, "s", l_dn],
                        vec![14, 11, base, 14],
                        vec![0, l_dn],
                        ld
                    ],
                    acc
                )
            )
        }
    }
}

/// Emit one reachable non-bailout MIR block's verified/rewritten instructions onto reversed `acc`.
/// `cfg` is `(lm cl-map allowed framed-p drop-frame only-bor hreg l-bail pfx tails nxt)`. Returns `(acc cnt ub)` or `'fail`.
// local
fn xa_ffi_cstr_emit_insts(xs: Val, fall: Val, cfg: Val, cnt: Val, ub: Val, dead: Val, acc: Val) -> Val {
    if xs.is_none() {
        vec![acc, cnt, ub]
    } else {
        let lm = nth(0, cfg);
        let cl_map = nth(1, cfg);
        let allowed = nth(2, cfg);
        let framed_p = nth(3, cfg);
        let drop_fr = nth(4, cfg);
        let only_bor = nth(5, cfg);
        let hreg = nth(6, cfg);
        let l_bail = nth(7, cfg);
        let pfx = nth(8, cfg);
        let tails = nth(9, cfg);
        let ins = head(xs);
        let rest = tail(xs);
        let op = (if pairp(ins) { head(ins) } else { None });
        if al_truthy(&(dead)) {
            xa_ffi_cstr_emit_insts(rest, fall, cfg, cnt, ub, true, (if ((ins == vec![51]) || (ins == vec![191])) { cons(ins, acc) } else { acc }))
        } else if al_truthy(&(xa_ffi_cstr_mir_bail_blk_p(xs))) {
            vec![cons(vec![7, l_bail], acc), cnt, true]
        } else if (al_truthy(&(drop_fr)) &&
            (op == 9) &&
            pairp(rest) &&
            (head(rest) == vec![1, 4, 5]) &&
            pairp(tail(rest)) &&
            (nth(1, rest) == vec![19, 5]) &&
            pairp(tail(tail(rest))) &&
            (nth(2, rest) == vec![21])) {
            let mp = xa_ffi_cstr_map_callee(nth(1, ins), cl_map);
            if mp.is_none() {
                sym("fail")
            } else {
                xa_ffi_cstr_emit_insts(tail(tail(tail(rest))), fall, cfg, cnt, ub, true, cons(vec![7, mp], acc))
            }
        } else if (al_truthy(&(framed_p)) &&
            (ins == vec![1, 4, 5]) &&
            pairp(rest) &&
            (head(rest) == vec![19, 5]) &&
            pairp(tail(rest))) {
            let ex = nth(1, rest);
            let eop = (if pairp(ex) { head(ex) } else { None });
            let acc1 = (if al_truthy(&(drop_fr)) { acc } else { cons(vec![19, 5], cons(vec![1, 4, 5], acc)) });
            if (eop == 21) {
                xa_ffi_cstr_emit_insts(tail(tail(rest)), fall, cfg, cnt, ub, true, cons(ex, acc1))
            } else if (eop == 7) {
                let mp = xa_ffi_cstr_map_callee(nth(1, ex), cl_map);
                if mp.is_none() {
                    sym("fail")
                } else {
                    xa_ffi_cstr_emit_insts(tail(tail(rest)), fall, cfg, cnt, ub, true, cons(vec![7, mp], acc1))
                }
            } else {
                sym("fail")
            }
        } else if ((!al_truthy(&(framed_p))) && (op == 21)) {
            xa_ffi_cstr_emit_insts(rest, fall, cfg, cnt, ub, true, cons(ins, acc))
        } else if ((op == 7) || (op == 8)) {
            let tg = nth(1, ins);
            if lm.contains_key(tg) {
                xa_ffi_cstr_emit_insts(rest, fall, cfg, cnt, ub, true, cons(vec![7, lm.get(tg)], acc))
            } else if ((!al_truthy(&(framed_p))) && (!((xa_ffi_cstr_map_callee(tg, cl_map)).is_none()))) {
                xa_ffi_cstr_emit_insts(rest, fall, cfg, cnt, ub, true, cons(vec![7, xa_ffi_cstr_map_callee(tg, cl_map)], acc))
            } else {
                sym("fail")
            }
        } else if ((op == 5) || (op == 6)) {
            if (stringp(nth(1, ins)) && lm.contains_key(nth(2, ins))) {
                xa_ffi_cstr_emit_insts(rest, fall, cfg, cnt, ub, None, cons(vec![5, nth(1, ins), lm.get(nth(2, ins))], acc))
            } else {
                sym("fail")
            }
        } else if (al_truthy(&(framed_p)) && (!al_truthy(&(drop_fr))) && (op == 9)) {
            let mp = xa_ffi_cstr_map_callee(nth(1, ins), cl_map);
            if mp.is_none() {
                sym("fail")
            } else {
                xa_ffi_cstr_emit_insts(rest, fall, cfg, cnt, true, None, cons(vec![5, "e", l_bail], cons(vec![10, 0, 15], cons(vec![9, mp], acc))))
            }
        } else if (op == 2) {
            let d = nth(1, ins);
            let b = nth(2, ins);
            let disp = nth(3, ins);
            if (al_truthy(&(xa_ffi_cstr_reg_ok_p(d, allowed))) &&
                numberp(disp) &&
                ((al_truthy(&(framed_p)) && (!al_truthy(&(drop_fr))) && (b == 5) && (disp < 0)) ||
                    (al_truthy(&(xa_ffi_cstr_reg_ok_p(b, allowed))) &&
                        ((disp == 6) || ((d == b) && (b == hreg) && (disp == 14)))))) {
                xa_ffi_cstr_emit_insts(rest, fall, cfg, cnt, ub, None, cons(ins, acc))
            } else {
                sym("fail")
            }
        } else if (op == 3) {
            if (al_truthy(&(framed_p)) &&
                (!al_truthy(&(drop_fr))) &&
                (nth(1, ins) == 5) &&
                numberp(nth(2, ins)) &&
                (nth(2, ins) < 0) &&
                al_truthy(&(xa_ffi_cstr_reg_ok_p(nth(3, ins), allowed)))) {
                xa_ffi_cstr_emit_insts(rest, fall, cfg, cnt, ub, None, cons(ins, acc))
            } else {
                sym("fail")
            }
        } else if (op == 142) {
            if (al_truthy(&(framed_p)) &&
                (!al_truthy(&(drop_fr))) &&
                (nth(1, ins) == 5) &&
                numberp(nth(2, ins)) &&
                (nth(2, ins) < 0) &&
                numberp(nth(3, ins))) {
                xa_ffi_cstr_emit_insts(rest, fall, cfg, cnt, ub, None, cons(ins, acc))
            } else {
                sym("fail")
            }
        } else if (op == 38) {
            let d = nth(1, ins);
            let b = nth(2, ins);
            let disp = nth(3, ins);
            if (al_truthy(&(xa_ffi_cstr_reg_ok_p(d, allowed))) &&
                al_truthy(&(xa_ffi_cstr_reg_ok_p(b, allowed))) &&
                (!(b == 11)) &&
                numberp(disp) &&
                (disp >= 14)) {
                let br = xa_ffi_cstr_emit_byte_ld(d, b, None, disp, only_bor, hreg, pfx, cnt, xa_append_fast(rest, fall), tails, acc);
                if al_eq(br, sym("fail")) {
                    sym("fail")
                } else {
                    xa_ffi_cstr_emit_insts(rest, fall, cfg, head(br), ub, None, tail(br))
                }
            } else {
                sym("fail")
            }
        } else if (op == 40) {
            let d = nth(1, ins);
            let b = nth(2, ins);
            let ix = nth(3, ins);
            let disp = (if pairp(tail(tail(tail(tail(ins))))) { nth(4, ins) } else { 0 });
            if (al_truthy(&(xa_ffi_cstr_reg_ok_p(d, allowed))) &&
                al_truthy(&(xa_ffi_cstr_reg_ok_p(b, allowed))) &&
                al_truthy(&(xa_ffi_cstr_reg_ok_p(ix, allowed))) &&
                (!(b == 11)) &&
                (!(ix == 11)) &&
                numberp(disp) &&
                (disp >= 14)) {
                let br = xa_ffi_cstr_emit_byte_ld(d, b, ix, disp, only_bor, hreg, pfx, cnt, xa_append_fast(rest, fall), tails, acc);
                if al_eq(br, sym("fail")) {
                    sym("fail")
                } else {
                    xa_ffi_cstr_emit_insts(rest, fall, cfg, head(br), ub, None, tail(br))
                }
            } else {
                sym("fail")
            }
        } else if al_truthy(&(xa_ffi_cstr_alu_ok_p(ins, allowed))) {
            xa_ffi_cstr_emit_insts(rest, fall, cfg, cnt, ub, None, cons(ins, acc))
        } else {
            sym("fail")
        }
    }
}

/// Emit all reachable blocks of one cloned MIR function onto reversed `acc`, replacing bailout blocks with `jmp l-bail`.
// local
fn xa_ffi_cstr_emit_blks(blks: Val, seen: Val, bail_bm: Val, cfg: Val, pro_ir: Val, entry: Val, cnt: Val, ub: Val, acc: Val) -> Val {
    if blks.is_none() {
        vec![acc, ub]
    } else if seen.get(head(head(blks))).is_none() {
        xa_ffi_cstr_emit_blks(tail(blks), seen, bail_bm, cfg, pro_ir, entry, cnt, ub, acc)
    } else {
        let b = head(blks);
        let lbl = head(b);
        let lm = nth(0, cfg);
        let l_bail = nth(7, cfg);
        let tails = nth(9, cfg);
        let nxt = nth(10, cfg);
        let fall = if nxt.contains_key(lbl) {
            cons(vec![0, nxt.get(lbl)], tails.get(nxt.get(lbl)))
        } else {
            None
        };
        let acc0 = cons(vec![0, lm.get(lbl)], acc);
        let acc1 = (if (lbl == entry) { xa_rev_prepend(pro_ir, acc0) } else { acc0 });
        if al_truthy(&(bail_bm.get(lbl))) {
            xa_ffi_cstr_emit_blks(tail(blks), seen, bail_bm, cfg, pro_ir, entry, cnt, true, cons(vec![7, l_bail], acc1))
        } else {
            let r = xa_ffi_cstr_emit_insts(tail(b), fall, cfg, cnt, ub, None, acc1);
            if al_eq(r, sym("fail")) {
                sym("fail")
            } else {
                xa_ffi_cstr_emit_blks(tail(blks), seen, bail_bm, cfg, pro_ir, entry, nth(1, r), nth(2, r), nth(0, r))
            }
        }
    }
}

/// Append callee-saved restores `(mov r, [rbp + off])` onto reversed `acc`.
// local
fn xa_ffi_cstr_restore_csaves(pairs: Val, acc: Val) -> Val {
    if pairs.is_none() {
        acc
    } else {
        xa_ffi_cstr_restore_csaves(tail(pairs), cons(vec![2, head(head(pairs)), 5, tail(head(pairs))], acc))
    }
}

/// Verify and clone one x86-64 MIR function for the zero-copy `c-str` leaf closure; returns IR list or nil.
pub fn xa_ffi_cstr_clone_one(hlbl: Val, u_ir: Val, cl_map: Val, only_bor: Val, cregs: Val, l_cl: Val, pfx: Val) -> Val {
    let ir = xa_norm_insts(u_ir);
    let body0 = if (pairp(ir) && (head(ir) == vec![0, hlbl])) {
        xa_be_x64_leaf_strip_gs224(xa_be_x64_leaf_strip_dbg(tail(ir), None), None)
    } else {
        sym("fail")
    };
    let lm = if al_eq(body0, sym("fail")) {
        sym("fail")
    } else {
        xa_be_x64_leaf_label_map(body0, hlbl, pfx, HashMap::new(), HashMap::new())
    };
    let sd = (if (!(al_eq(lm, sym("fail")))) { xa_be_x64_leaf_stack_chk_p(body0) } else { None });
    let body1 = (if al_eq(lm, sym("fail")) { sym("fail") } else { (if al_truthy(&(sd)) { tail(tail(tail(body0))) } else { body0 }) });
    let tails0 = if al_eq(body1, sym("fail")) {
        None
    } else {
        xa_be_x64_leaf_label_tails(body1, HashMap::new())
    };
    let sg_ok = if (!al_truthy(&(sd))) {
        true
    } else {
        if al_truthy(&(xa_ffi_cstr_flags_dead_p(body1, xa_be_x64_leaf_all_flags(), tails0, HashMap::new()))) {
            xa_ffi_cstr_reg_dead_wl(vec![body1], 11, tails0, HashMap::new())
        } else {
            None
        }
    };
    let pro = if (al_eq(body1, sym("fail")) ||
            (!al_truthy(&(sg_ok))) ||
            al_truthy(&(xa_be_x64_leaf_refs_p(body1, hlbl)))) {
        sym("fail")
    } else {
        xa_ffi_cstr_parse_prologue(body1)
    };
    if al_eq(pro, sym("fail")) {
        None
    } else {
        let framed_p = nth(0, pro);
        let saved = nth(1, pro);
        let pro_ir0 = nth(2, pro);
        let rest0 = nth(3, pro);
        let tails1 = xa_be_x64_leaf_label_tails(rest0, HashMap::new());
        let rest = (if cregs.is_none() { rest0 } else { xa_ffi_cstr_strip_tag2(rest0, cregs, tails1, None) });
        let allowed = xa_ffi_cstr_saved_regs(saved, None);
        let blks0 = xa_be_x64_leaf_split(rest, hlbl, None, None);
        let bm0 = xa_be_x64_leaf_blk_map(blks0, HashMap::new());
        let nxt0 = xa_be_x64_leaf_next_map(blks0, HashMap::new());
        let bail_bm = xa_ffi_cstr_mark_bail_blks(blks0, hlbl, HashMap::new());
        let seen = xa_ffi_cstr_mir_reach(vec![hlbl], bm0, nxt0, lm, cl_map, bail_bm, HashMap::new());
        let drop_fr = if al_truthy(&(framed_p)) {
            if saved.is_none() {
                if (!(al_eq(seen, sym("fail")))) {
                    xa_ffi_cstr_empty_frame_ok_p(blks0, seen, bail_bm, cl_map)
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        };
        let pro_ir = (if al_truthy(&(drop_fr)) { None } else { pro_ir0 });
        let hoist = if (al_truthy(&(only_bor)) && (!(al_eq(seen, sym("fail"))))) {
            xa_ffi_cstr_find_hoist(vec![7, 6, 2, 1, 8, 9], tail(head(blks0)), blks0, seen, bail_bm, hlbl, lm)
        } else {
            None
        };
        let hreg = (if hoist.is_none() { None } else { nth(0, hoist) });
        let blks = if hoist.is_none() {
            blks0
        } else {
            cons(
                cons(hlbl, xa_append_fast(nth(1, hoist), cons(vec![2, hreg, hreg, 14], nth(2, hoist)))),
                tail(blks0)
            )
        };
        let l_bail = concat(pfx, "bail");
        let tails = xa_be_x64_leaf_label_tails(rest, HashMap::new());
        let cfg = vec![
            map_put(lm, hlbl, l_cl),
            cl_map,
            allowed,
            framed_p,
            drop_fr,
            only_bor,
            hreg,
            l_bail,
            pfx,
            tails,
            nxt0
        ];
        let er = if al_eq(seen, sym("fail")) {
            sym("fail")
        } else {
            xa_ffi_cstr_emit_blks(blks, seen, bail_bm, cfg, pro_ir, hlbl, 0, None, None)
        };
        if al_eq(er, sym("fail")) {
            None
        } else {
            let racc0 = nth(0, er);
            let ub = nth(1, er);
            let racc = if (!al_truthy(&(ub))) {
                racc0
            } else {
                {
                    let b0 = cons(vec![4, 0, 15], cons(vec![0, l_bail], racc0));
                    if (al_truthy(&(framed_p)) && (!al_truthy(&(drop_fr)))) {
                        cons(vec![21], cons(vec![19, 5], cons(vec![1, 4, 5], xa_ffi_cstr_restore_csaves(saved, b0))))
                    } else {
                        cons(vec![21], b0)
                    }
                }
            };
            if al_truthy(&(xa_be_x64_leaf_ends_p(racc))) {
                reverse(racc)
            } else {
                None
            }
        }
    }
}

