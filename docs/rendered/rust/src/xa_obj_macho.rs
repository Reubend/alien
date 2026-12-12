// [Alien pure view (rust) | 82 fns, 0 structs | 0 effectful]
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
fn al_vec_ref<T: Clone>(v: impl AsRef<[T]>, i: i64) -> T { let s = v.as_ref(); let k = if i < 0 { (s.len() as i64) + i } else { i }; s[k as usize].clone() }
fn al_div(a: i64, b: i64) -> i64 { let q = a / b; if a % b != 0 && ((a < 0) != (b < 0)) { q - 1 } else { q } } // floored
fn al_mod(a: i64, b: i64) -> i64 { let m = a % b; if m != 0 && ((m < 0) != (b < 0)) { m + b } else { m } } // floored
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Pack a major.minor.patch Apple version tuple into LC_BUILD_VERSION u32 format.
pub fn xa_macho_pack_ver(major: Val, minor: Val, patch: Val) -> Val {
    (al_wrap(((major & 65535) << 16)) | (al_wrap(((minor & 255) << 8)) | (patch & 255)))
}

/// Align a non-negative byte offset up to a power-of-two boundary.
pub fn xa_macho_align_up(n: Val, align: Val) -> Val {
    let rem = (n & al_wrap((align - 1)));
    if (rem == 0) {
        n
    } else {
        al_wrap((n + al_wrap((align - rem))))
    }
}

/// Map an Apple OS string ("darwin", "ios", "ios-sim") to its Mach-O LC_BUILD_VERSION platform id.
pub fn xa_macho_platform_id(os: Val) -> Val {
    if (os == "darwin") {
        1
    } else if (os == "ios") {
        2
    } else if (os == "ios-sim") {
        7
    } else {
        panic!("{}", concat("xa-obj-macho-emit: unsupported Apple OS: ", os.to_string()));
    }
}

/// Return the default LC_BUILD_VERSION minos value for an Apple OS (14.0.0 macOS, 17.0.0 iOS/iOS-sim).
pub fn xa_macho_default_minos(os: Val) -> Val {
    if (os == "darwin") {
        xa_macho_pack_ver(14, 0, 0)
    } else {
        xa_macho_pack_ver(17, 0, 0)
    }
}

/// Map an ObjBundle section symbol (text, data, bss) to its 1-based Mach-O section ordinal.
pub fn xa_macho_sec_ord(sec: Val) -> Val {
    if al_eq(sec, sym("text")) {
        1
    } else if al_eq(sec, sym("data")) {
        2
    } else if al_eq(sec, sym("bss")) {
        3
    } else {
        panic!("{}", concat("xa-obj-macho-emit: invalid section: ", sec.to_string()));
    }
}

/// Return the segment-relative virtual address base of a 1-based Mach-O section ordinal.
pub fn xa_macho_sec_base(ord: Val, data_addr: Val, bss_addr: Val) -> Val {
    if (ord == 1) {
        0
    } else if (ord == 2) {
        data_addr
    } else if (ord == 3) {
        bss_addr
    } else {
        panic!("{}", concat("xa-obj-macho-emit: invalid section ordinal: ", ord.to_string()));
    }
}

/// Push a single unsigned byte onto a reversed byte accumulator.
pub fn xa_macho_push_u8(v: Val, acc: Val) -> Val {
    cons((v & 255), acc)
}

/// Push a 16-bit little-endian integer onto a reversed byte accumulator.
pub fn xa_macho_push_u16(v: Val, acc: Val) -> Val {
    cons(((v >> 8) & 255), cons((v & 255), acc))
}

/// Push a 32-bit little-endian integer onto a reversed byte accumulator.
pub fn xa_macho_push_u32(v: Val, acc: Val) -> Val {
    cons(((v >> 24) & 255), cons(((v >> 16) & 255), cons(((v >> 8) & 255), cons((v & 255), acc))))
}

/// Push a 64-bit little-endian integer onto a reversed byte accumulator (handles negative values via two's complement).
pub fn xa_macho_push_u64(v: Val, acc: Val) -> Val {
    let lo = (v & 4294967295);
    let hi = ((v >> 32) & 4294967295);
    xa_macho_push_u32(hi, xa_macho_push_u32(lo, acc))
}

/// Push `cnt` zero bytes onto a reversed byte accumulator.
pub fn xa_macho_push_zeros(cnt: Val, acc: Val) -> Val {
    if (cnt <= 0) {
        acc
    } else {
        xa_macho_push_zeros(al_wrap((cnt - 1)), cons(0, acc))
    }
}

/// Push ASCII characters of string `s` onto a reversed byte accumulator starting at index `i`.
pub fn xa_macho_push_str_loop(s: Val, i: Val, n: Val, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        xa_macho_push_str_loop(s, al_wrap((i + 1)), n, cons((al_at(s, i) & 255), acc))
    }
}

/// Push a fixed-width NUL-padded ASCII field (e.g. 16-byte segname/sectname) onto a reversed byte accumulator.
pub fn xa_macho_push_fixed_str(s: Val, width: Val, acc: Val) -> Val {
    let n = s.len();
    let take = (if (n > width) { width } else { n });
    let a1 = xa_macho_push_str_loop(s, 0, take, acc);
    xa_macho_push_zeros(al_wrap((width - take)), a1)
}

/// Convert a vector of byte integers into a plain list of byte integers.
pub fn xa_macho_vec_to_list_loop(v: Val, i: Val, n: Val, acc: Val) -> Val {
    if (i >= n) {
        reverse(acc)
    } else {
        xa_macho_vec_to_list_loop(v, al_wrap((i + 1)), n, cons((al_vec_ref(v, i) & 255), acc))
    }
}

/// Close a reversed block of small byte strings into one string pushed onto the reversed done list (no-op when empty).
pub fn xa_macho_close_blk(blk: Val, done: Val) -> Val {
    if blk.is_none() {
        done
    } else {
        cons(bytes_concat(reverse(blk)), done)
    }
}

/// Join a reversed list of finished chunk strings into one flat string ("" when empty).
pub fn xa_macho_join_done(done: Val) -> Val {
    if done.is_none() {
        ""
    } else {
        bytes_concat(reverse(done))
    }
}

/// Convert a byte-integer list into a flat string, packing 4 bytes per chunk and closing a 4 KiB block every 1024 chunks
/// so the transient garbage stays bounded and only flat strings stay live (avoids OOM on multi-MB sections).
pub fn xa_macho_blist_str_loop(bs: Val, blk: Val, nblk: Val, done: Val) -> Val {
    if bs.is_none() {
        xa_macho_join_done(xa_macho_close_blk(blk, done))
    } else if (nblk >= 1024) {
        xa_macho_blist_str_loop(bs, None, 0, xa_macho_close_blk(blk, done))
    } else if ((!tail(bs).is_none()) && (!tail(tail(bs)).is_none()) && (!tail(tail(tail(bs))).is_none())) {
        let w = ((head(bs) & 255) | (al_wrap(((head(tail(bs)) & 255) << 8)) | (al_wrap(((head(tail(tail(bs))) & 255) << 16)) | al_wrap(((head(tail(tail(tail(bs)))) & 255) << 24)))));
        xa_macho_blist_str_loop(tail(tail(tail(tail(bs)))), cons(bytes_u32(w), blk), al_wrap((nblk + 1)), done)
    } else {
        xa_macho_blist_str_loop(tail(bs), cons(bytes_byte((head(bs) & 255)), blk), al_wrap((nblk + 1)), done)
    }
}

/// Convert raw section bytes (list of ints, vector of ints, or string) into a flat string.
pub fn xa_macho_bytes_str(bs: Val) -> Val {
    if bs.is_none() {
        ""
    } else if stringp(bs) {
        bs
    } else if vecp(bs) {
        xa_macho_blist_str_loop(xa_macho_vec_to_list_loop(bs, 0, bs.len(), None), None, 0, None)
    } else if pairp(bs) {
        xa_macho_blist_str_loop(bs, None, 0, None)
    } else {
        panic!("{}", "xa-obj-macho-emit: section bytes must be list, vec, or string");
    }
}

/// Return a string of n zero bytes (n is a small alignment pad).
pub fn xa_macho_zeros_str(n: Val) -> Val {
    xa_macho_blist_str_loop(xa_macho_push_zeros(n, None), None, 0, None)
}

/// Return the 8-byte little-endian encoding of a 64-bit value (two's complement for negative addends).
pub fn xa_macho_u64_str(v: Val) -> Val {
    if ((v >= -1152921504606846976) && (v <= 1152921504606846975)) {
        bytes_u64(v)
    } else {
        let u = (if (v < 0) { (v + 18446744073709551616i128) } else { v });
        let lo = al_mod(u, 4294967296);
        let hi = al_mod(al_div((u - lo), 4294967296), 4294967296);
        bytes_concat(vec![bytes_u32(lo), bytes_u32(hi)])
    }
}

/// Apply each ascending .data relocation patch to an already flat payload, copying only the gaps and addends.
// local
fn xa_macho_patch_data_str(s: Val, pos: Val, pats: Val, acc: Val) -> Val {
    if pats.is_none() {
        if acc.is_none() {
            s
        } else {
            bytes_concat(reverse(cons((&s[pos..s.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc)))
        }
    } else {
        let p = head(pats);
        let off = head(p);
        if (off < pos) {
            panic!("{}", concat("xa-obj-macho-emit: overlapping .data relocations at offset ", off.to_string()));
        } else {
            xa_macho_patch_data_str(s, al_wrap((off + 8)), tail(pats), cons(
                xa_macho_u64_str(tail(p)),
                cons((&s[pos..off] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc)
            ))
        }
    }
}

/// Deduplicate and sort a list of strings in ascending lexicographic order (insertion/merge helper).
pub fn xa_macho_dedup_strs_loop(xs: Val, seen: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let s = head(xs);
        if seen.contains_key(s) {
            xa_macho_dedup_strs_loop(tail(xs), seen, acc)
        } else {
            xa_macho_dedup_strs_loop(tail(xs), map_put(seen, s, true), cons(s, acc))
        }
    }
}

/// Merge two sorted string lists in ascending order.
pub fn xa_macho_merge_strs(a: Val, b: Val, acc: Val) -> Val {
    if a.is_none() {
        xa_append_fast(reverse(acc), b)
    } else if b.is_none() {
        xa_append_fast(reverse(acc), a)
    } else if (xa_str_cmp(head(a), head(b)) <= 0) {
        xa_macho_merge_strs(tail(a), b, cons(head(a), acc))
    } else {
        xa_macho_merge_strs(a, tail(b), cons(head(b), acc))
    }
}

/// Pairwise bottom-up merge pass over a list of sorted string runs.
pub fn xa_macho_merge_str_runs(runs: Val, acc: Val) -> Val {
    if runs.is_none() {
        reverse(acc)
    } else if tail(runs).is_none() {
        reverse(cons(head(runs), acc))
    } else {
        xa_macho_merge_str_runs(tail(tail(runs)), cons(xa_macho_merge_strs(head(runs), head(tail(runs)), None), acc))
    }
}

/// Wrap each element in a singleton run for bottom-up merge sort.
pub fn xa_macho_wrap_runs(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        xa_macho_wrap_runs(tail(xs), cons(vec![head(xs)], acc))
    }
}

/// Bottom-up merge-sort driver for string runs.
pub fn xa_macho_sort_str_runs(runs: Val) -> Val {
    if runs.is_none() {
        None
    } else if tail(runs).is_none() {
        head(runs)
    } else {
        xa_macho_sort_str_runs(xa_macho_merge_str_runs(runs, None))
    }
}

/// Sort and deduplicate a list of symbol name strings deterministically.
pub fn xa_macho_sort_dedup_strs(xs: Val) -> Val {
    xa_macho_sort_str_runs(xa_macho_wrap_runs(xa_macho_dedup_strs_loop(xs, HashMap::new(), None), None))
}

/// Compare two Mach-O relocation pairs (addr . word1) for strict descending r_address order.
/// When addresses match, preserve original relative order (so ADDEND precedes PAGE21/PAGEOFF12).
pub fn xa_macho_merge_relocs(a: Val, b: Val, acc: Val) -> Val {
    if a.is_none() {
        xa_append_fast(reverse(acc), b)
    } else if b.is_none() {
        xa_append_fast(reverse(acc), a)
    } else if (head(head(a)) >= head(head(b))) {
        xa_macho_merge_relocs(tail(a), b, cons(head(a), acc))
    } else {
        xa_macho_merge_relocs(a, tail(b), cons(head(b), acc))
    }
}

/// Pairwise bottom-up merge pass over sorted relocation runs.
pub fn xa_macho_merge_reloc_runs(runs: Val, acc: Val) -> Val {
    if runs.is_none() {
        reverse(acc)
    } else if tail(runs).is_none() {
        reverse(cons(head(runs), acc))
    } else {
        xa_macho_merge_reloc_runs(tail(tail(runs)), cons(xa_macho_merge_relocs(head(runs), head(tail(runs)), None), acc))
    }
}

/// Bottom-up merge-sort driver for relocation runs.
pub fn xa_macho_sort_reloc_runs(runs: Val) -> Val {
    if runs.is_none() {
        None
    } else if tail(runs).is_none() {
        head(runs)
    } else {
        xa_macho_sort_reloc_runs(xa_macho_merge_reloc_runs(runs, None))
    }
}

/// Return true when relocation pairs (r_address . r_word1) are already in non-increasing r_address order.
pub fn xa_macho_relocs_desc_p(xs: Val, prev_k: Val) -> Val {
    if xs.is_none() {
        true
    } else if (head(head(xs)) > prev_k) {
        None
    } else {
        xa_macho_relocs_desc_p(tail(xs), head(head(xs)))
    }
}

/// Take all leading relocation entries whose r_address equals k, preserving their original relative order.
pub fn xa_macho_take_eq_relocs(xs: Val, k: Val, acc: Val) -> Val {
    if ((!xs.is_none()) && (head(head(xs)) == k)) {
        xa_macho_take_eq_relocs(tail(xs), k, cons(head(xs), acc))
    } else {
        cons(reverse(acc), xs)
    }
}

/// Split relocation entries into maximal stable descending runs (one linear pass on ascending compiler output).
pub fn xa_macho_reloc_runs_loop(xs: Val, prev_k: Val, cur_run: Val, runs: Val) -> Val {
    if xs.is_none() {
        reverse((if cur_run.is_none() { runs } else { cons(cur_run, runs) }))
    } else {
        let k = head(head(xs));
        let gr = xa_macho_take_eq_relocs(xs, k, None);
        let grp = head(gr);
        let rest = tail(gr);
        if cur_run.is_none() {
            xa_macho_reloc_runs_loop(rest, k, grp, runs)
        } else if (k > prev_k) {
            xa_macho_reloc_runs_loop(rest, k, xa_append_fast(grp, cur_run), runs)
        } else {
            xa_macho_reloc_runs_loop(rest, k, grp, cons(cur_run, runs))
        }
    }
}

/// Sort relocation entries (list of (r_address . r_word1)) in descending r_address order,
/// preserving ADDEND-before-target ordering at identical r_address.
pub fn xa_macho_sort_relocs_desc(rels: Val) -> Val {
    if (rels.is_none() || tail(rels).is_none()) {
        rels
    } else if al_truthy(&(xa_macho_relocs_desc_p(tail(rels), head(head(rels))))) {
        rels
    } else {
        xa_macho_sort_reloc_runs(xa_macho_reloc_runs_loop(rels, 0, None, None))
    }
}

/// Merge two ascending integer lists, dropping duplicates.
pub fn xa_macho_merge_ints_asc(a: Val, b: Val, acc: Val) -> Val {
    if a.is_none() {
        xa_append_fast(reverse(acc), b)
    } else if b.is_none() {
        xa_append_fast(reverse(acc), a)
    } else if (head(a) < head(b)) {
        xa_macho_merge_ints_asc(tail(a), b, cons(head(a), acc))
    } else if (head(a) > head(b)) {
        xa_macho_merge_ints_asc(a, tail(b), cons(head(b), acc))
    } else {
        xa_macho_merge_ints_asc(tail(a), tail(b), cons(head(a), acc))
    }
}

/// Pairwise bottom-up merge pass over ascending integer runs.
pub fn xa_macho_merge_int_runs(runs: Val, acc: Val) -> Val {
    if runs.is_none() {
        reverse(acc)
    } else if tail(runs).is_none() {
        reverse(cons(head(runs), acc))
    } else {
        xa_macho_merge_int_runs(tail(tail(runs)), cons(xa_macho_merge_ints_asc(head(runs), head(tail(runs)), None), acc))
    }
}

/// Bottom-up merge-sort driver for ascending deduplicated integer lists.
pub fn xa_macho_sort_int_runs(runs: Val) -> Val {
    if runs.is_none() {
        None
    } else if tail(runs).is_none() {
        head(runs)
    } else {
        xa_macho_sort_int_runs(xa_macho_merge_int_runs(runs, None))
    }
}

/// Sort and deduplicate a list of non-negative integers in strictly ascending order.
pub fn xa_macho_sort_ints_asc(xs: Val) -> Val {
    xa_macho_sort_int_runs(xa_macho_wrap_runs(xs, None))
}

/// Merge two lists of (lo . hi) span pairs sorted ascending by lo.
pub fn xa_macho_merge_spans_asc(a: Val, b: Val, acc: Val) -> Val {
    if a.is_none() {
        xa_append_fast(reverse(acc), b)
    } else if b.is_none() {
        xa_append_fast(reverse(acc), a)
    } else if (head(head(a)) <= head(head(b))) {
        xa_macho_merge_spans_asc(tail(a), b, cons(head(a), acc))
    } else {
        xa_macho_merge_spans_asc(a, tail(b), cons(head(b), acc))
    }
}

/// Pairwise bottom-up merge pass over sorted span runs.
pub fn xa_macho_merge_span_runs(runs: Val, acc: Val) -> Val {
    if runs.is_none() {
        reverse(acc)
    } else if tail(runs).is_none() {
        reverse(cons(head(runs), acc))
    } else {
        xa_macho_merge_span_runs(tail(tail(runs)), cons(xa_macho_merge_spans_asc(head(runs), head(tail(runs)), None), acc))
    }
}

/// Bottom-up merge-sort driver for span runs.
pub fn xa_macho_sort_span_runs(runs: Val) -> Val {
    if runs.is_none() {
        None
    } else if tail(runs).is_none() {
        head(runs)
    } else {
        xa_macho_sort_span_runs(xa_macho_merge_span_runs(runs, None))
    }
}

/// Sort (lo . hi) span pairs in ascending order of lo.
pub fn xa_macho_sort_spans_asc(xs: Val) -> Val {
    xa_macho_sort_span_runs(xa_macho_wrap_runs(xs, None))
}

/// Read a little-endian unsigned 32-bit word from flat byte string s at offset off.
pub fn xa_macho_u32_at(s: Val, off: Val) -> Val {
    ((al_at(s, off) & 255) | (al_wrap(((al_at(s, al_wrap((off + 1))) & 255) << 8)) | (al_wrap(((al_at(s, al_wrap((off + 2))) & 255) << 16)) | al_wrap(((al_at(s, al_wrap((off + 3))) & 255) << 24)))))
}

/// Sign-extend an unsigned bitfield v given sign-bit = 2^(bits-1) and mod-val = 2^bits.
pub fn xa_macho_sext(v: Val, sign_bit: Val, mod_val: Val) -> Val {
    if (v >= sign_bit) {
        al_wrap((v - mod_val))
    } else {
        v
    }
}

/// Return true if AArch64 instruction word w cannot fall through (zero pad, RET, B, BR, BRK).
pub fn xa_macho_a64_term_p(w: Val) -> Val {
    (
        (w == 0) ||
        (
            ((w & 4294966303) == 3596550144) ||
            (
                ((w & 4227858432) == 335544320) ||
                (((w & 4294966303) == 3592355840) || ((w & 4292870175) == 3558866944))
            )
        )
    )
}

/// Binary search loop for exact integer x in strictly ascending i64-vec v over inclusive [lo, hi].
pub fn xa_macho_i64v_has_loop(v: Val, x: Val, lo: Val, hi: Val) -> Val {
    if (lo > hi) {
        None
    } else {
        let mid = (al_wrap((lo + hi)) >> 1);
        let mv = al_vec_ref(v, mid);
        if (mv == x) {
            true
        } else if (mv < x) {
            xa_macho_i64v_has_loop(v, x, al_wrap((mid + 1)), hi)
        } else {
            xa_macho_i64v_has_loop(v, x, lo, al_wrap((mid - 1)))
        }
    }
}

/// Return true if strictly ascending i64-vec v contains integer x.
pub fn xa_macho_i64v_has_p(v: Val, x: Val) -> Val {
    let n = v.len();
    if (n <= 0) {
        None
    } else {
        xa_macho_i64v_has_loop(v, x, 0, al_wrap((n - 1)))
    }
}

/// Binary search loop for the largest element <= x in strictly ascending i64-vec v, or best if none.
pub fn xa_macho_i64v_floor_loop(v: Val, x: Val, lo: Val, hi: Val, best: Val) -> Val {
    if (lo > hi) {
        best
    } else {
        let mid = (al_wrap((lo + hi)) >> 1);
        let mv = al_vec_ref(v, mid);
        if (mv <= x) {
            xa_macho_i64v_floor_loop(v, x, al_wrap((mid + 1)), hi, mv)
        } else {
            xa_macho_i64v_floor_loop(v, x, lo, al_wrap((mid - 1)), best)
        }
    }
}

/// Return the largest element <= x in strictly ascending i64-vec v, or -1 if v is empty or all elements > x.
pub fn xa_macho_i64v_floor(v: Val, x: Val) -> Val {
    let n = v.len();
    if (n <= 0) {
        -1
    } else {
        xa_macho_i64v_floor_loop(v, x, 0, al_wrap((n - 1)), -1)
    }
}

/// Collect all explicit .text relocation byte offsets into a list.
pub fn xa_macho_collect_trel_offs(trelocs: Val, acc: Val) -> Val {
    if trelocs.is_none() {
        acc
    } else {
        xa_macho_collect_trel_offs(tail(trelocs), cons(xa_obj_tr_off(head(trelocs)), acc))
    }
}

/// Advance sorted ascending integer list xs past any elements strictly less than pos.
pub fn xa_macho_adv_ints(xs: Val, pos: Val) -> Val {
    if (pairp(xs) && (head(xs) < pos)) {
        xa_macho_adv_ints(tail(xs), pos)
    } else {
        xs
    }
}

/// Collect offsets in [0, text-sz) for all text-section symbols in defs.
pub fn xa_macho_collect_text_cands(defs: Val, text_sz: Val, acc: Val) -> Val {
    if defs.is_none() {
        acc
    } else {
        let d = head(defs);
        let sec = xa_obj_sym_sec(d);
        let off = xa_obj_sym_off(d);
        if (al_eq(sec, sym("text")) && (off >= 0) && (off < text_sz)) {
            xa_macho_collect_text_cands(tail(defs), text_sz, cons(off, acc))
        } else {
            xa_macho_collect_text_cands(tail(defs), text_sz, acc)
        }
    }
}

/// Record a non-relocatable branch span [min(pos,tgt), max(pos,tgt)] when it crosses [cur-start, cur-next).
pub fn xa_macho_add_span(pos: Val, tgt: Val, cur_start: Val, cur_next: Val, spans: Val) -> Val {
    let lo = (if (pos < tgt) { pos } else { tgt });
    let hi = (if (pos > tgt) { pos } else { tgt });
    if ((lo < hi) && ((lo < cur_start) || (hi >= cur_next))) {
        if (pairp(spans) && (head(head(spans)) <= lo) && (hi <= tail(head(spans)))) {
            spans
        } else {
            cons(cons(lo, hi), spans)
        }
    } else {
        spans
    }
}

/// Decode a non-relocated AArch64 instruction at pos without allocating and record any cross-candidate merge span.
pub fn xa_macho_scan_word_span(w: Val, pos: Val, end: Val, cur_start: Val, cur_next: Val, cands_vec: Val, spans: Val) -> Val {
    let op6 = (w & 4227858432);
    if ((op6 == 335544320) || (op6 == 2483027968)) {
        let tgt = al_wrap((pos + al_wrap((xa_macho_sext((w & 67108863), 33554432, 67108864) * 4))));
        if ((tgt >= 0) && (tgt < end) && (!(al_truthy(&(xa_macho_i64v_has_p(cands_vec, tgt)))))) {
            xa_macho_add_span(pos, tgt, cur_start, cur_next, spans)
        } else {
            spans
        }
    } else if (((w & 4278190080) == 1409286144) ||
        ((w & 2113929216) == 872415232) ||
        ((w & 989855744) == 402653184)) {
        let tgt = al_wrap((pos + al_wrap((xa_macho_sext(((w >> 5) & 524287), 262144, 524288) * 4))));
        if ((tgt >= 0) && (tgt < end)) {
            xa_macho_add_span(pos, tgt, cur_start, cur_next, spans)
        } else {
            spans
        }
    } else if ((w & 2113929216) == 905969664) {
        let tgt = al_wrap((pos + al_wrap((xa_macho_sext(((w >> 5) & 16383), 8192, 16384) * 4))));
        if ((tgt >= 0) && (tgt < end)) {
            xa_macho_add_span(pos, tgt, cur_start, cur_next, spans)
        } else {
            spans
        }
    } else if ((w & 2667577344) == 268435456) {
        let imm21 = (al_wrap((((w >> 5) & 524287) << 2)) | ((w >> 29) & 3));
        let tgt = al_wrap((pos + xa_macho_sext(imm21, 1048576, 2097152)));
        if ((tgt >= 0) && (tgt < end)) {
            xa_macho_add_span(pos, tgt, cur_start, cur_next, spans)
        } else {
            spans
        }
    } else {
        spans
    }
}

/// Scan __TEXT,__text in Pass 1 to collect fall-through and cross-candidate non-relocatable merge spans.
pub fn xa_macho_scan_spans(s: Val, pos: Val, end: Val, rem_cands: Val, cur_start: Val, cur_next: Val, rem_trels: Val, cands_vec: Val, prev_w: Val, spans: Val) -> Val {
    if (al_wrap((pos + 4)) > end) {
        spans
    } else {
        let hit_cand = (pairp(rem_cands) && (pos == head(rem_cands)));
        let spans0 = if (al_truthy(&(hit_cand)) && (pos > 0) && (!al_truthy(&(xa_macho_a64_term_p(prev_w))))) {
            cons(cons(al_wrap((pos - 4)), pos), spans)
        } else {
            spans
        };
        let cur_start1 = (if al_truthy(&(hit_cand)) { head(rem_cands) } else { cur_start });
        let rem1 = (if al_truthy(&(hit_cand)) { tail(rem_cands) } else { rem_cands });
        let cur_next1 = (if al_truthy(&(hit_cand)) { (if pairp(rem1) { head(rem1) } else { end }) } else { cur_next });
        let rem_tr1 = xa_macho_adv_ints(rem_trels, pos);
        let has_trel = (pairp(rem_tr1) && (head(rem_tr1) == pos));
        let rem_tr2 = (if al_truthy(&(has_trel)) { tail(rem_tr1) } else { rem_tr1 });
        let w = xa_macho_u32_at(s, pos);
        let spans1 = if al_truthy(&(has_trel)) {
            spans0
        } else {
            xa_macho_scan_word_span(w, pos, end, cur_start1, cur_next1, cands_vec, spans0)
        };
        xa_macho_scan_spans(s, al_wrap((pos + 4)), end, rem1, cur_start1, cur_next1, rem_tr2, cands_vec, w, spans1)
    }
}

/// Advance sorted spans whose lo < c and return (remaining-spans . updated-max-hi).
pub fn xa_macho_adv_spans(spans: Val, c: Val, max_hi: Val) -> Val {
    if (pairp(spans) && (head(head(spans)) < c)) {
        let hi = tail(head(spans));
        xa_macho_adv_spans(tail(spans), c, (if (hi > max_hi) { hi } else { max_hi }))
    } else {
        cons(spans, max_hi)
    }
}

/// Sweep sorted candidate offsets against sorted merge spans to produce ascending atom root offsets.
pub fn xa_macho_sweep_roots(cands: Val, spans: Val, max_hi: Val, roots_acc: Val) -> Val {
    if cands.is_none() {
        reverse(roots_acc)
    } else {
        let c = head(cands);
        let adv = xa_macho_adv_spans(spans, c, max_hi);
        let sp1 = head(adv);
        let mh1 = tail(adv);
        if ((c == 0) || (c > mh1)) {
            xa_macho_sweep_roots(tail(cands), sp1, mh1, cons(c, roots_acc))
        } else {
            xa_macho_sweep_roots(tail(cands), sp1, mh1, roots_acc)
        }
    }
}

/// Decrement root index idx in strictly ascending roots-vec so roots-vec[idx] is the owning root for pos.
pub fn xa_macho_dec_root_idx(roots_vec: Val, idx: Val, pos: Val) -> Val {
    if ((idx > 0) && (al_vec_ref(roots_vec, idx) > pos)) {
        xa_macho_dec_root_idx(roots_vec, al_wrap((idx - 1)), pos)
    } else {
        idx
    }
}

/// Emit all descending relocations in rem-tr with r_address >= pos into bounded 512-entry string blocks.
pub fn xa_macho_drain_trels_ge(rem_tr: Val, pos: Val, has_eq: Val, n_trel: Val, rblk: Val, rnblk: Val, rdone: Val) -> Val {
    if (rem_tr.is_none() || (head(head(rem_tr)) < pos)) {
        vec![rem_tr, has_eq, n_trel, rblk, rnblk, rdone]
    } else if (rnblk >= 512) {
        xa_macho_drain_trels_ge(rem_tr, pos, has_eq, n_trel, None, 0, xa_macho_close_blk(rblk, rdone))
    } else {
        let r = head(rem_tr);
        let ra = head(r);
        let rblk1 = cons(bytes_u32((tail(r) & 4294967295)), cons(bytes_u32((ra & 4294967295)), rblk));
        xa_macho_drain_trels_ge(tail(rem_tr), pos, (if al_truthy(&(has_eq)) { has_eq } else { (ra == pos) }), al_wrap((n_trel + 1)), rblk1, al_wrap((rnblk + 1)), rdone)
    }
}

/// Flush an ascending-order text patch block onto the ascending-order done list when non-empty.
// local
fn xa_macho_close_tblk(tblk: Val, tdone: Val) -> Val {
    if tblk.is_none() {
        tdone
    } else {
        cons(bytes_concat(tblk), tdone)
    }
}

/// Stream __TEXT,__text backwards in Pass 2 (when >1 atom root), patching cross-atom B/BL words and merging
/// BRANCH26 relocations directly with descending trel-base into flat string chunks (zero intermediate reloc/patch lists).
pub fn xa_macho_stream_b26_back(s: Val, pos: Val, end: Val, rem_tr: Val, roots_vec: Val, ridx: Val, cands_vec: Val, off_sym: Val, next_end: Val, tblk: Val, tnblk: Val, tdone: Val, n_trel: Val, rblk: Val, rnblk: Val, rdone: Val) -> Val {
    if (pos < 0) {
        let dr = xa_macho_drain_trels_ge(rem_tr, -1, None, n_trel, rblk, rnblk, rdone);
        let nt1 = nth(2, dr);
        let trel_str = xa_macho_join_done(xa_macho_close_blk(nth(3, dr), nth(5, dr)));
        let text_str2 = if (next_end == end) {
            s
        } else {
            bytes_concat(xa_macho_close_tblk(cons((&s[0..next_end] /* approximate: byte-string sub, panics off a UTF-8 boundary */), tblk), tdone))
        };
        vec![text_str2, nt1, trel_str]
    } else {
        let dr = xa_macho_drain_trels_ge(rem_tr, pos, None, n_trel, rblk, rnblk, rdone);
        let rem_tr1 = nth(0, dr);
        let has_trel = nth(1, dr);
        let nt1 = nth(2, dr);
        let rblk1 = nth(3, dr);
        let rnblk1 = nth(4, dr);
        let rdone1 = nth(5, dr);
        let ridx1 = xa_macho_dec_root_idx(roots_vec, ridx, pos);
        if al_truthy(&(has_trel)) {
            xa_macho_stream_b26_back(s, al_wrap((pos - 4)), end, rem_tr1, roots_vec, ridx1, cands_vec, off_sym, next_end, tblk, tnblk, tdone, nt1, rblk1, rnblk1, rdone1)
        } else {
            let w = xa_macho_u32_at(s, pos);
            let op6 = (w & 4227858432);
            if ((op6 == 335544320) || (op6 == 2483027968)) {
                let tgt = al_wrap((pos + al_wrap((xa_macho_sext((w & 67108863), 33554432, 67108864) * 4))));
                if ((tgt >= 0) && (tgt < end) && al_truthy(&(xa_macho_i64v_has_p(cands_vec, tgt)))) {
                    let src_root = al_vec_ref(roots_vec, ridx1);
                    let dst_root = xa_macho_i64v_floor(roots_vec, tgt);
                    if ((dst_root < 0) || (src_root == dst_root)) {
                        xa_macho_stream_b26_back(s, al_wrap((pos - 4)), end, rem_tr1, roots_vec, ridx1, cands_vec, off_sym, next_end, tblk, tnblk, tdone, nt1, rblk1, rnblk1, rdone1)
                    } else {
                        let sidx = off_sym.get(tgt);
                        let w0 = (if (op6 == 2483027968) { 2483027968 } else { 335544320 });
                        let w1 = xa_macho_reloc_word1(sidx, 1, 2, 1, 2);
                        let tdone1 = (if (tnblk >= 1024) { xa_macho_close_tblk(tblk, tdone) } else { tdone });
                        let tblk0 = (if (tnblk >= 1024) { None } else { tblk });
                        let tnblk0 = (if (tnblk >= 1024) { 0 } else { tnblk });
                        let tblk1 = cons(
                            bytes_u32(w0),
                            cons(
                                (&s[al_wrap((pos + 4))..next_end] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
                                tblk0
                            )
                        );
                        let rdone2 = (if (rnblk1 >= 512) { xa_macho_close_blk(rblk1, rdone1) } else { rdone1 });
                        let rblk0 = (if (rnblk1 >= 512) { None } else { rblk1 });
                        let rnblk0 = (if (rnblk1 >= 512) { 0 } else { rnblk1 });
                        let rblk2 = cons(bytes_u32((w1 & 4294967295)), cons(bytes_u32((pos & 4294967295)), rblk0));
                        xa_macho_stream_b26_back(s, al_wrap((pos - 4)), end, rem_tr1, roots_vec, ridx1, cands_vec, off_sym, pos, tblk1, al_wrap((tnblk0 + 1)), tdone1, al_wrap((nt1 + 1)), rblk2, al_wrap((rnblk0 + 1)), rdone2)
                    }
                } else {
                    xa_macho_stream_b26_back(s, al_wrap((pos - 4)), end, rem_tr1, roots_vec, ridx1, cands_vec, off_sym, next_end, tblk, tnblk, tdone, nt1, rblk1, rnblk1, rdone1)
                }
            } else {
                xa_macho_stream_b26_back(s, al_wrap((pos - 4)), end, rem_tr1, roots_vec, ridx1, cands_vec, off_sym, next_end, tblk, tnblk, tdone, nt1, rblk1, rnblk1, rdone1)
            }
        }
    }
}

/// Return true if any text-section symbol definition has a non-4-byte-aligned offset.
pub fn xa_macho_has_unaligned_text_p(defs: Val) -> Val {
    if defs.is_none() {
        None
    } else if (al_eq(xa_obj_sym_sec(head(defs)), sym("text")) && (!((xa_obj_sym_off(head(defs)) & 3) == 0))) {
        true
    } else {
        xa_macho_has_unaligned_text_p(tail(defs))
    }
}

/// Analyze __TEXT,__text to compute safe MH_SUBSECTIONS_VIA_SYMBOLS atom roots as flat i64-vecs (zero HAMT churn).
/// Fails closed to root 0 only (with no BRANCH26 synthesis) if __text size or any text symbol is not 4-byte aligned.
pub fn xa_macho_analyze_text(text_str: Val, text_sz: Val, locals: Val, globals: Val, trelocs: Val) -> Val {
    if (text_sz <= 0) {
        cons(None.clone(), None.clone())
    } else if ((!((text_sz & 3) == 0)) ||
        al_truthy(&(xa_macho_has_unaligned_text_p(locals))) ||
        al_truthy(&(xa_macho_has_unaligned_text_p(globals)))) {
        cons(vec![0].clone(), None.clone())
    } else {
        let c0 = xa_macho_collect_text_cands(locals, text_sz, xa_macho_collect_text_cands(globals, text_sz, vec![0]));
        let cands = xa_macho_sort_ints_asc(c0);
        let cands_vec = cands.clone();
        let trel_offs = xa_macho_sort_ints_asc(xa_macho_collect_trel_offs(trelocs, None));
        let c_next = (if pairp(tail(cands)) { head(tail(cands)) } else { text_sz });
        let spans0 = xa_macho_scan_spans(text_str, 0, text_sz, tail(cands), 0, c_next, trel_offs, cands_vec, 0, None);
        let spans = xa_macho_sort_spans_asc(spans0);
        let roots = xa_macho_sweep_roots(cands, spans, -1, None);
        cons(roots.clone(), cands_vec)
    }
}

/// Encode a (section-ordinal, section-offset) pair into a unique non-negative integer key.
pub fn xa_macho_pos_key(ord: Val, off: Val) -> Val {
    al_wrap((al_wrap((off << 2)) + ord))
}

/// Scan symbol definitions to record which sections have symbols, whether offset 0 is defined, and global positions.
pub fn xa_macho_scan_sym_defs(defs: Val, is_glob: Val, gpos: Val, has_sym: Val, has_zero: Val) -> Val {
    if defs.is_none() {
        vec![gpos, has_sym, has_zero]
    } else {
        let d = head(defs);
        let ord = xa_macho_sec_ord(xa_obj_sym_sec(d));
        let off = xa_obj_sym_off(d);
        let gpos1 = (if al_truthy(&(is_glob)) { map_put(gpos, xa_macho_pos_key(ord, off), true) } else { gpos });
        let hs1 = map_put(has_sym, ord, true);
        let hz1 = (if (off == 0) { map_put(has_zero, ord, true) } else { has_zero });
        xa_macho_scan_sym_defs(tail(defs), is_glob, gpos1, hs1, hz1)
    }
}

/// Return true if (ord, off) is an independent atom start under MH_SUBSECTIONS_VIA_SYMBOLS.
pub fn xa_macho_atom_root_p(ord: Val, off: Val, roots_vec: Val, text_sz: Val) -> Val {
    if (ord == 1) {
        if (text_sz == 0) {
            (off == 0)
        } else {
            xa_macho_i64v_has_p(roots_vec, off)
        }
    } else {
        (off == 0)
    }
}

/// Synthesize offset-0 local anchor symbols for non-empty sections that have symbols only at off > 0.
pub fn xa_macho_add_anchors(ord: Val, idx: Val, data_addr: Val, bss_addr: Val, sec_szs: Val, has_sym: Val, has_zero: Val, need_b26: Val, prim_used: Val, off_sym: Val, syms_acc: Val) -> Val {
    if (ord > 3) {
        vec![idx, prim_used, off_sym, syms_acc]
    } else {
        let sz = xa_macho_sec_size(ord, sec_szs);
        if ((sz > 0) && has_sym.contains_key(ord) && (!has_zero.contains_key(ord))) {
            let val = xa_macho_sec_base(ord, data_addr, bss_addr);
            let mname = concat("l_xa_", idx.to_string());
            let pk = xa_macho_pos_key(ord, 0);
            let os1 = (if (al_truthy(&(need_b26)) && (ord == 1)) { map_put(off_sym, 0, idx) } else { off_sym });
            xa_macho_add_anchors(al_wrap((ord + 1)), al_wrap((idx + 1)), data_addr, bss_addr, sec_szs, has_sym, has_zero, need_b26, map_put(prim_used, pk, true), os1, cons(vec![mname, 14, ord, 0, val], syms_acc))
        } else {
            xa_macho_add_anchors(al_wrap((ord + 1)), idx, data_addr, bss_addr, sec_szs, has_sym, has_zero, need_b26, prim_used, off_sym, syms_acc)
        }
    }
}

/// Return the byte size of the Mach-O section identified by ordinal (1=.text, 2=.data, 3=.bss).
pub fn xa_macho_sec_size(ord: Val, sec_szs: Val) -> Val {
    if (ord == 1) {
        nth(0, sec_szs)
    } else if (ord == 2) {
        nth(1, sec_szs)
    } else {
        nth(2, sec_szs)
    }
}

/// Build local N_SECT symbol entries, name -> (sym-idx sec-ord off) map, and text offset -> sym-idx map,
/// marking non-root or shadowed local symbols with N_ALT_ENTRY (0x0200) for MH_SUBSECTIONS_VIA_SYMBOLS safety.
pub fn xa_macho_build_locals(locals: Val, idx: Val, data_addr: Val, bss_addr: Val, sec_szs: Val, roots_vec: Val, need_b26: Val, gpos: Val, prim_used: Val, off_sym: Val, loc_map: Val, syms_acc: Val) -> Val {
    if locals.is_none() {
        vec![idx, loc_map, prim_used, off_sym, reverse(syms_acc)]
    } else {
        let d = head(locals);
        let nm = xa_obj_sym_name(d);
        let sec = xa_obj_sym_sec(d);
        let off = xa_obj_sym_off(d);
        let ord = xa_macho_sec_ord(sec);
        let sec_sz = xa_macho_sec_size(ord, sec_szs);
        let val = al_wrap((xa_macho_sec_base(ord, data_addr, bss_addr) + off));
        let mname = concat("l_xa_", idx.to_string());
        let pk = xa_macho_pos_key(ord, off);
        let is_prim = if al_truthy(&(xa_macho_atom_root_p(ord, off, roots_vec, nth(0, sec_szs)))) {
            ((!gpos.contains_key(pk)) && (!prim_used.contains_key(pk)))
        } else {
            None
        };
        let ndesc = (if al_truthy(&(is_prim)) { 0 } else { 512 });
        let pu1 = (if al_truthy(&(is_prim)) { map_put(prim_used, pk, true) } else { prim_used });
        let os1 = if (al_truthy(&(need_b26)) && (ord == 1) && (!off_sym.contains_key(off))) {
            map_put(off_sym, off, idx)
        } else {
            off_sym
        };
        if ((off < 0) || (off > sec_sz)) {
            panic!("{}", concat("xa-obj-macho-emit: local symbol offset out of bounds: ", nm.to_string()));
        } else if loc_map.contains_key(nm) {
            panic!("{}", concat("xa-obj-macho-emit: duplicate local symbol: ", nm.to_string()));
        } else {
            xa_macho_build_locals(tail(locals), al_wrap((idx + 1)), data_addr, bss_addr, sec_szs, roots_vec, need_b26, gpos, pu1, os1, map_put(loc_map, nm, vec![idx, ord, off]), cons(vec![mname, 14, ord, ndesc, val], syms_acc))
        }
    }
}

/// Build external defined N_SECT|N_EXT symbol entries (with leading '_') and reject duplicate global symbols,
/// marking non-root or duplicate-offset global symbols with N_ALT_ENTRY (0x0200).
pub fn xa_macho_build_globals(globals: Val, idx: Val, data_addr: Val, bss_addr: Val, sec_szs: Val, roots_vec: Val, need_b26: Val, prim_used: Val, off_sym: Val, glob_seen: Val, syms_acc: Val) -> Val {
    if globals.is_none() {
        vec![idx, glob_seen, off_sym, reverse(syms_acc)]
    } else {
        let d = head(globals);
        let nm = xa_obj_sym_name(d);
        let sec = xa_obj_sym_sec(d);
        let off = xa_obj_sym_off(d);
        let ord = xa_macho_sec_ord(sec);
        let sec_sz = xa_macho_sec_size(ord, sec_szs);
        let val = al_wrap((xa_macho_sec_base(ord, data_addr, bss_addr) + off));
        let mname = concat("_", nm);
        let pk = xa_macho_pos_key(ord, off);
        let is_prim = if al_truthy(&(xa_macho_atom_root_p(ord, off, roots_vec, nth(0, sec_szs)))) {
            (!prim_used.contains_key(pk))
        } else {
            None
        };
        let ndesc = (if al_truthy(&(is_prim)) { 0 } else { 512 });
        let pu1 = (if al_truthy(&(is_prim)) { map_put(prim_used, pk, true) } else { prim_used });
        let os1 = if (al_truthy(&(need_b26)) &&
                (ord == 1) &&
                (al_truthy(&(is_prim)) || (!off_sym.contains_key(off)))) {
            map_put(off_sym, off, idx)
        } else {
            off_sym
        };
        if ((off < 0) || (off > sec_sz)) {
            panic!("{}", concat("xa-obj-macho-emit: global symbol offset out of bounds: ", nm.to_string()));
        } else if glob_seen.contains_key(nm) {
            panic!("{}", concat("xa-obj-macho-emit: duplicate global symbol: ", nm.to_string()));
        } else {
            xa_macho_build_globals(tail(globals), al_wrap((idx + 1)), data_addr, bss_addr, sec_szs, roots_vec, need_b26, pu1, os1, map_put(glob_seen, nm, idx), cons(vec![mname, 15, ord, ndesc, val], syms_acc))
        }
    }
}

/// Build undefined external N_UNDF|N_EXT symbol entries (with leading '_') and name -> sym-idx map.
pub fn xa_macho_build_exts(exts: Val, idx: Val, glob_seen: Val, ext_map: Val, syms_acc: Val) -> Val {
    if exts.is_none() {
        vec![idx, ext_map, reverse(syms_acc)]
    } else {
        let nm = head(exts);
        let mname = concat("_", nm);
        if glob_seen.contains_key(nm) {
            panic!("{}", concat("xa-obj-macho-emit: external symbol collides with defined global: ", nm.to_string()));
        } else {
            xa_macho_build_exts(tail(exts), al_wrap((idx + 1)), glob_seen, map_put(ext_map, nm, idx), cons(vec![mname, 1, 0, 0, 0], syms_acc))
        }
    }
}

/// Pack the second 32-bit word of a Mach-O relocation_info entry, failing closed on 24-bit symbol/addend overflow.
pub fn xa_macho_reloc_word1(symnum: Val, pcrel: Val, rlen: Val, ext: Val, rtype: Val) -> Val {
    if ((symnum < 0) || (symnum > 16777215)) {
        panic!("{}", concat("xa-obj-macho-emit: relocation symbol/addend out of 24-bit range: ", symnum.to_string()));
    } else {
        ((symnum & 16777215) | (al_wrap(((pcrel & 1) << 24)) | (al_wrap(((rlen & 3) << 25)) | (al_wrap(((ext & 1) << 27)) | al_wrap(((rtype & 15) << 28))))))
    }
}

/// Validate that a signed addend fits in ARM64_RELOC_ADDEND's 24-bit signed field [-8388608, 8388607].
pub fn xa_macho_chk_addend24(addend: Val, sym_name: Val) -> Val {
    if ((addend >= -8388608) && (addend <= 8388607)) {
        (addend & 16777215)
    } else {
        panic!("{}", concat("xa-obj-macho-emit: ARM64_RELOC_ADDEND out of 24-bit signed range (", addend.to_string(), ") for symbol ", sym_name.to_string()));
    }
}

/// Resolve a relocation target (sym-kind, sym-name) to (sym-idx . base-off), failing closed if missing.
pub fn xa_macho_resolve_target(skind: Val, sname: Val, loc_map: Val, ext_map: Val) -> Val {
    if al_eq(skind, sym("ext")) {
        let eidx = ext_map.get(sname);
        if eidx.is_none() {
            panic!("{}", concat("xa-obj-macho-emit: missing external symbol in ext-syms: ", sname.to_string()));
        } else {
            cons(eidx, 0)
        }
    } else if (al_eq(skind, sym("text")) || al_eq(skind, sym("data")) || al_eq(skind, sym("bss"))) {
        let linfo = loc_map.get(sname);
        if linfo.is_none() {
            panic!("{}", concat("xa-obj-macho-emit: internal reloc target missing from local-defs: ", sname.to_string()));
        } else {
            let want_ord = xa_macho_sec_ord(skind);
            if (!(nth(1, linfo) == want_ord)) {
                panic!("{}", concat("xa-obj-macho-emit: local symbol section mismatch for ", sname.to_string()));
            } else {
                cons(nth(0, linfo), nth(2, linfo))
            }
        }
    } else {
        panic!("{}", concat("xa-obj-macho-emit: invalid relocation sym-kind: ", skind.to_string()));
    }
}

/// Encode all .text relocations into Mach-O relocation_info pairs, validating ranges and alignments.
pub fn xa_macho_encode_trelocs(trelocs: Val, text_sz: Val, loc_map: Val, ext_map: Val, acc: Val) -> Val {
    if trelocs.is_none() {
        xa_macho_sort_relocs_desc(reverse(acc))
    } else {
        let r = head(trelocs);
        let off = xa_obj_tr_off(r);
        let kind = xa_obj_tr_kind(r);
        let skind = xa_obj_tr_skind(r);
        let sname = xa_obj_tr_sname(r);
        let addend = xa_obj_tr_addend(r);
        if ((off < 0) || ((off + 4) > text_sz) || (!((off & 3) == 0))) {
            panic!("{}", concat("xa-obj-macho-emit: invalid .text reloc offset ", off.to_string(), " for ", sname.to_string()));
        } else {
            let tgt = xa_macho_resolve_target(skind, sname, loc_map, ext_map);
            let sidx = head(tgt);
            let base_off = tail(tgt);
            if (al_eq(kind, sym("a64-call26")) || al_eq(kind, sym("a64-jump26"))) {
                if (!(addend == 0)) {
                    panic!("{}", concat("xa-obj-macho-emit: non-zero addend on branch26 for ", sname.to_string()));
                } else {
                    let w1 = xa_macho_reloc_word1(sidx, 1, 2, 1, 2);
                    xa_macho_encode_trelocs(tail(trelocs), text_sz, loc_map, ext_map, cons(cons(off, w1), acc))
                }
            } else if al_eq(kind, sym("a64-adrp")) {
                let w_pg = xa_macho_reloc_word1(sidx, 1, 2, 1, 3);
                let acc1 = if (addend == 0) {
                    acc
                } else {
                    {
                        let a24 = xa_macho_chk_addend24(addend, sname);
                        cons(cons(off, xa_macho_reloc_word1(a24, 0, 2, 0, 10)), acc)
                    }
                };
                xa_macho_encode_trelocs(tail(trelocs), text_sz, loc_map, ext_map, cons(cons(off, w_pg), acc1))
            } else if (al_eq(kind, sym("a64-add-lo12")) ||
                al_eq(kind, sym("a64-ldst64-lo12")) ||
                al_eq(kind, sym("a64-ldst32-lo12")) ||
                al_eq(kind, sym("a64-ldst16-lo12")) ||
                al_eq(kind, sym("a64-ldst8-lo12"))) {
                let eff_off = (base_off + addend);
                let _al = (if al_eq(kind, sym("a64-ldst64-lo12")) { if ((eff_off & 7) == 0) {
                    true
                } else {
                    panic!("{}", concat("xa-obj-macho-emit: unaligned ldst64-lo12 for ", sname.to_string()))
                } } else { (if al_eq(kind, sym("a64-ldst32-lo12")) { if ((eff_off & 3) == 0) {
                    true
                } else {
                    panic!("{}", concat("xa-obj-macho-emit: unaligned ldst32-lo12 for ", sname.to_string()))
                } } else { (if al_eq(kind, sym("a64-ldst16-lo12")) { if ((eff_off & 1) == 0) {
                    true
                } else {
                    panic!("{}", concat("xa-obj-macho-emit: unaligned ldst16-lo12 for ", sname.to_string()))
                } } else { true }) }) });
                let w_lo = xa_macho_reloc_word1(sidx, 0, 2, 1, 4);
                let acc1 = if (addend == 0) {
                    acc
                } else {
                    {
                        let a24 = xa_macho_chk_addend24(addend, sname);
                        cons(cons(off, xa_macho_reloc_word1(a24, 0, 2, 0, 10)), acc)
                    }
                };
                xa_macho_encode_trelocs(tail(trelocs), text_sz, loc_map, ext_map, cons(cons(off, w_lo), acc1))
            } else {
                panic!("{}", concat("xa-obj-macho-emit: unsupported AArch64 text reloc kind: ", kind.to_string()));
            }
        }
    }
}

/// Encode all .data 64-bit pointer relocations into ARM64_RELOC_UNSIGNED pairs and collect (off . addend) patches;
/// returns (ascending-patches . descending-relocs).
pub fn xa_macho_encode_drelocs(drelocs: Val, data_sz: Val, loc_map: Val, ext_map: Val, pm: Val, acc: Val) -> Val {
    if drelocs.is_none() {
        cons(reverse(xa_macho_sort_relocs_desc(reverse(pm))), xa_macho_sort_relocs_desc(reverse(acc)))
    } else {
        let r = head(drelocs);
        let off = xa_obj_dr_off(r);
        let skind = xa_obj_dr_skind(r);
        let sname = xa_obj_dr_sname(r);
        let addend = xa_obj_dr_addend(r);
        if ((off < 0) || ((off + 8) > data_sz)) {
            panic!("{}", concat("xa-obj-macho-emit: invalid .data reloc offset ", off.to_string(), " for ", sname.to_string()));
        } else {
            let tgt = xa_macho_resolve_target(skind, sname, loc_map, ext_map);
            let sidx = head(tgt);
            let pm1 = cons(cons(off, addend), pm);
            let w1 = xa_macho_reloc_word1(sidx, 0, 3, 1, 0);
            xa_macho_encode_drelocs(tail(drelocs), data_sz, loc_map, ext_map, pm1, cons(cons(off, w1), acc))
        }
    }
}

/// Build the NUL-terminated string table and assign n_strx offsets to each symbol record (name n_type n_sect n_desc n_value).
/// str-acc is a reversed list of chunk strings; returns (size flat-string nlists).
pub fn xa_macho_build_strtab(syms: Val, cur_off: Val, str_acc: Val, nlist_acc: Val) -> Val {
    if syms.is_none() {
        let pad = al_wrap((xa_macho_align_up(cur_off, 8) - cur_off));
        let str_acc2 = cons(xa_macho_zeros_str(pad), str_acc);
        vec![al_wrap((cur_off + pad)), bytes_concat(reverse(str_acc2)), reverse(nlist_acc)]
    } else {
        let s = head(syms);
        let nm = nth(0, s);
        let _nchk = if al_truthy(&(xa_obj_sym_name_valid_p(nm))) {
            true
        } else {
            panic!("{}", "xa-obj-macho-emit: symbol name must be non-empty and contain no NUL bytes")
        };
        let nty = nth(1, s);
        let nsec = nth(2, s);
        let ndesc = nth(3, s);
        let nval = nth(4, s);
        let slen = al_wrap((nm.len() + 1));
        let str_acc1 = cons(bytes_byte(0), cons(nm, str_acc));
        xa_macho_build_strtab(tail(syms), al_wrap((cur_off + slen)), str_acc1, cons(vec![cur_off, nty, nsec, ndesc, nval], nlist_acc))
    }
}

/// Push an 80-byte Mach-O section_64 header onto the reversed byte accumulator.
pub fn xa_macho_push_sect64(sectname: Val, segname: Val, addr: Val, sz: Val, off: Val, align: Val, reloff: Val, nreloc: Val, flags: Val, acc: Val) -> Val {
    let __th_1 = acc;
    let __th_2 = xa_macho_push_fixed_str(sectname, 16, __th_1);
    let __th_3 = xa_macho_push_fixed_str(segname, 16, __th_2);
    let __th_4 = xa_macho_push_u64(addr, __th_3);
    let __th_5 = xa_macho_push_u64(sz, __th_4);
    let __th_6 = xa_macho_push_u32(off, __th_5);
    let __th_7 = xa_macho_push_u32(align, __th_6);
    let __th_8 = xa_macho_push_u32(reloff, __th_7);
    let __th_9 = xa_macho_push_u32(nreloc, __th_8);
    let __th_10 = xa_macho_push_u32(flags, __th_9);
    let __th_11 = xa_macho_push_u32(0, __th_10);
    let __th_12 = xa_macho_push_u32(0, __th_11);
    xa_macho_push_u32(0, __th_12)
}

/// Encode Mach-O relocation_info (r_address . r_word1) pairs as a flat string in bounded 512-entry blocks.
pub fn xa_macho_relocs_str_loop(rels: Val, blk: Val, nblk: Val, done: Val) -> Val {
    if rels.is_none() {
        xa_macho_join_done(xa_macho_close_blk(blk, done))
    } else if (nblk >= 512) {
        xa_macho_relocs_str_loop(rels, None, 0, xa_macho_close_blk(blk, done))
    } else {
        let r = head(rels);
        xa_macho_relocs_str_loop(tail(rels), cons(bytes_u32((tail(r) & 4294967295)), cons(bytes_u32((head(r) & 4294967295)), blk)), al_wrap((nblk + 1)), done)
    }
}

/// Encode nlist_64 records (n_strx n_type n_sect n_desc n_value) as a flat string in bounded 512-entry blocks.
pub fn xa_macho_nlists_str_loop(nlists: Val, blk: Val, nblk: Val, done: Val) -> Val {
    if nlists.is_none() {
        xa_macho_join_done(xa_macho_close_blk(blk, done))
    } else if (nblk >= 512) {
        xa_macho_nlists_str_loop(nlists, None, 0, xa_macho_close_blk(blk, done))
    } else {
        let nl = head(nlists);
        let ndesc = nth(3, nl);
        xa_macho_nlists_str_loop(tail(nlists), cons(
            xa_macho_u64_str(nth(4, nl)),
            cons(
                bytes_byte(((ndesc >> 8) & 255)),
                cons(
                    bytes_byte((ndesc & 255)),
                    cons(
                        bytes_byte((nth(2, nl) & 255)),
                        cons(bytes_byte((nth(1, nl) & 255)), cons(bytes_u32((nth(0, nl) & 4294967295)), blk))
                    )
                )
            )
        ), al_wrap((nblk + 1)), done)
    }
}

/// Emit the Mach-O 64-bit header, load commands (with MH_SUBSECTIONS_VIA_SYMBOLS), and 8-byte pad: 480 bytes, or 560
/// when `leaf` is `#(addr size off)` of the Wave 4A-1 `__ALIEN,__leaf` metadata section (a fourth `section_64` after
/// `__bss`, `S_REGULAR | S_ATTR_DEBUG`, alignment 2^2, no relocations; Section 6.3).
pub fn xa_macho_build_header(plat: Val, minos: Val, sdk: Val, text_sz: Val, data_addr: Val, data_sz: Val, data_off: Val, bss_addr: Val, bss_sz: Val, vmsize: Val, filesize: Val, trel_off: Val, n_trel: Val, drel_off: Val, n_drel: Val, sym_off: Val, nsyms: Val, str_off: Val, str_sz: Val, n_loc: Val, n_extdef: Val, after_glob: Val, n_undef: Val, leaf: Val) -> Val {
    let fo = (if leaf.is_none() { 480 } else { 560 });
    let a0 = {
        let __th_1 = None;
        let __th_2 = xa_macho_push_u32(4277009103, __th_1);
        let __th_3 = xa_macho_push_u32(16777228, __th_2);
        let __th_4 = xa_macho_push_u32(0, __th_3);
        let __th_5 = xa_macho_push_u32(1, __th_4);
        let __th_6 = xa_macho_push_u32(4, __th_5);
        let __th_7 = xa_macho_push_u32(al_wrap((fo - 40)), __th_6);
        let __th_8 = xa_macho_push_u32(8192, __th_7);
        xa_macho_push_u32(0, __th_8)
    };
    let a1 = {
        let __th_1 = a0;
        let __th_2 = xa_macho_push_u32(25, __th_1);
        let __th_3 = xa_macho_push_u32(al_wrap((fo - 168)), __th_2);
        let __th_4 = xa_macho_push_fixed_str("", 16, __th_3);
        let __th_5 = xa_macho_push_u64(0, __th_4);
        let __th_6 = xa_macho_push_u64(vmsize, __th_5);
        let __th_7 = xa_macho_push_u64(fo, __th_6);
        let __th_8 = xa_macho_push_u64(filesize, __th_7);
        let __th_9 = xa_macho_push_u32(7, __th_8);
        let __th_10 = xa_macho_push_u32(7, __th_9);
        let __th_11 = xa_macho_push_u32((if leaf.is_none() { 3 } else { 4 }), __th_10);
        xa_macho_push_u32(0, __th_11)
    };
    let a2b = {
        let __th_1 = a1;
        let __th_2 = xa_macho_push_sect64("__text", "__TEXT", 0, text_sz, fo, 4, trel_off, n_trel, 2147484672, __th_1);
        let __th_3 = xa_macho_push_sect64("__data", "__DATA", data_addr, data_sz, data_off, 4, drel_off, n_drel, 0, __th_2);
        xa_macho_push_sect64("__bss", "__DATA", bss_addr, bss_sz, 0, 4, 0, 0, 1, __th_3)
    };
    let a2 = if leaf.is_none() {
        a2b
    } else {
        xa_macho_push_sect64("__leaf", "__ALIEN", al_at(leaf, 0), al_at(leaf, 1), al_at(leaf, 2), 2, 0, 0, 33554432, a2b)
    };
    let a3 = {
        let __th_1 = a2;
        let __th_2 = xa_macho_push_u32(50, __th_1);
        let __th_3 = xa_macho_push_u32(24, __th_2);
        let __th_4 = xa_macho_push_u32(plat, __th_3);
        let __th_5 = xa_macho_push_u32(minos, __th_4);
        let __th_6 = xa_macho_push_u32(sdk, __th_5);
        xa_macho_push_u32(0, __th_6)
    };
    let a4 = {
        let __th_1 = a3;
        let __th_2 = xa_macho_push_u32(2, __th_1);
        let __th_3 = xa_macho_push_u32(24, __th_2);
        let __th_4 = xa_macho_push_u32(sym_off, __th_3);
        let __th_5 = xa_macho_push_u32(nsyms, __th_4);
        let __th_6 = xa_macho_push_u32(str_off, __th_5);
        xa_macho_push_u32(str_sz, __th_6)
    };
    let a5 = {
        let __th_1 = a4;
        let __th_2 = xa_macho_push_u32(11, __th_1);
        let __th_3 = xa_macho_push_u32(80, __th_2);
        let __th_4 = xa_macho_push_u32(0, __th_3);
        let __th_5 = xa_macho_push_u32(n_loc, __th_4);
        let __th_6 = xa_macho_push_u32(n_loc, __th_5);
        let __th_7 = xa_macho_push_u32(n_extdef, __th_6);
        let __th_8 = xa_macho_push_u32(after_glob, __th_7);
        let __th_9 = xa_macho_push_u32(n_undef, __th_8);
        xa_macho_push_zeros(48, __th_9)
    };
    xa_macho_blist_str_loop(reverse(xa_macho_push_zeros(8, a5)), None, 0, None)
}

/// Emit a standard Mach-O 64-bit ARM64 relocatable object (MH_OBJECT) with MH_SUBSECTIONS_VIA_SYMBOLS from an ObjBundle
/// as one flat byte string (sections are packed into bounded string blocks, never one cons cell per output byte).
pub fn xa_obj_macho_emit(bundle0: Val) -> Val {
    let bundle = xa_obj_prune_bss_bundle(bundle0);
    let arch = xa_obj_b_arch(bundle);
    let os = xa_obj_b_os(bundle);
    let _chk_arch = if (arch == "aarch64") {
        true
    } else {
        panic!("{}", concat("xa-obj-macho-emit: unsupported arch: ", arch.to_string()))
    };
    let plat = xa_macho_platform_id(os);
    let minos0 = xa_obj_b_minos(bundle);
    let minos = (if (numberp(minos0) && (minos0 > 0)) { minos0 } else { xa_macho_default_minos(os) });
    let sdk0 = xa_obj_b_sdk(bundle);
    let sdk = (if (numberp(sdk0) && (sdk0 > 0)) { sdk0 } else { 0 });
    let text_str = xa_macho_bytes_str(xa_obj_b_text(bundle));
    let data_str = xa_macho_bytes_str(xa_obj_b_data(bundle));
    let text_sz = text_str.len();
    let data_sz = data_str.len();
    let bss_raw = xa_obj_b_bss(bundle);
    let leaf_str = xa_obj_b_leaf_meta(bundle);
    let leaf_sz = (if leaf_str.is_none() { 0 } else { leaf_str.len() });
    let _schk = if ((!numberp(bss_raw)) ||
            (bss_raw < 0) ||
            (text_sz > 2147483647) ||
            (data_sz > 2147483647) ||
            (bss_raw > 2147483647) ||
            (leaf_sz > 2147483647)) {
        panic!("{}", "xa-obj-macho-emit: section size out of 32-bit Mach-O range")
    } else {
        true
    };
    let bss_sz = bss_raw;
    let fileoff = (if leaf_str.is_none() { 480 } else { 560 });
    let data_addr = xa_macho_align_up(text_sz, 16);
    let text_pad = al_wrap((data_addr - text_sz));
    let data_off = al_wrap((fileoff + data_addr));
    let leaf_addr = xa_macho_align_up(al_wrap((data_addr + data_sz)), 4);
    let leaf_pad = (if leaf_str.is_none() { 0 } else { al_wrap((leaf_addr - al_wrap((data_addr + data_sz)))) });
    let bss_addr = xa_macho_align_up(al_wrap(((if leaf_str.is_none() { al_wrap((data_addr + data_sz)) } else { leaf_addr }) + leaf_sz)), 16);
    let vmsize = al_wrap((bss_addr + bss_sz));
    let filesize = al_wrap((al_wrap((al_wrap((data_off + data_sz)) + al_wrap((leaf_pad + leaf_sz)))) - fileoff));
    let locals_in = xa_obj_b_locals(bundle);
    let globals_in = xa_obj_b_globals(bundle);
    let trelocs_in = xa_obj_b_trelocs(bundle);
    let sec_szs = vec![text_sz, data_sz, bss_sz];
    let t_ana = xa_macho_analyze_text(text_str, text_sz, locals_in, globals_in, trelocs_in);
    let roots_vec = head(t_ana);
    let cands_vec = tail(t_ana);
    let rlen = roots_vec.len();
    let need_b26 = (rlen > 1);
    let si0 = xa_macho_scan_sym_defs(globals_in, true, HashMap::new(), HashMap::new(), HashMap::new());
    let si1 = xa_macho_scan_sym_defs(locals_in, None, nth(0, si0), nth(1, si0), nth(2, si0));
    let gpos = nth(0, si1);
    let anc_res = xa_macho_add_anchors(1, 0, data_addr, bss_addr, sec_szs, nth(1, si1), nth(2, si1), need_b26, HashMap::new(), HashMap::new(), None);
    let loc_res = xa_macho_build_locals(locals_in, nth(0, anc_res), data_addr, bss_addr, sec_szs, roots_vec, need_b26, gpos, nth(1, anc_res), nth(2, anc_res), HashMap::new(), nth(3, anc_res));
    let n_loc = nth(0, loc_res);
    let loc_map = nth(1, loc_res);
    let loc_syms = nth(4, loc_res);
    let glob_res = xa_macho_build_globals(globals_in, n_loc, data_addr, bss_addr, sec_szs, roots_vec, need_b26, nth(2, loc_res), nth(3, loc_res), HashMap::new(), None);
    let after_glob = nth(0, glob_res);
    let glob_seen = nth(1, glob_res);
    let off_sym = nth(2, glob_res);
    let n_extdef = al_wrap((after_glob - n_loc));
    let glob_syms = nth(3, glob_res);
    let exts_sorted = xa_macho_sort_dedup_strs(xa_obj_b_exts(bundle));
    let ext_res = xa_macho_build_exts(exts_sorted, after_glob, glob_seen, HashMap::new(), None);
    let nsyms = nth(0, ext_res);
    let ext_map = nth(1, ext_res);
    let ext_syms = nth(2, ext_res);
    let n_undef = al_wrap((nsyms - after_glob));
    let all_syms = xa_append_fast(loc_syms, xa_append_fast(glob_syms, ext_syms));
    let trel_base = xa_macho_encode_trelocs(trelocs_in, text_sz, loc_map, ext_map, None);
    let trel_res = if al_truthy(&(need_b26)) {
        xa_macho_stream_b26_back(text_str, al_wrap((text_sz - 4)), text_sz, trel_base, roots_vec, al_wrap((rlen - 1)), cands_vec, off_sym, text_sz, None, 0, None, 0, None, 0, None)
    } else {
        vec![text_str, xa_list_len(trel_base), xa_macho_relocs_str_loop(trel_base, None, 0, None)]
    };
    let text_str2 = nth(0, trel_res);
    let n_trel = nth(1, trel_res);
    let trel_str = nth(2, trel_res);
    let drel_res = xa_macho_encode_drelocs(xa_obj_b_drelocs(bundle), data_sz, loc_map, ext_map, None, None);
    let data_pats = head(drel_res);
    let drel_enc = tail(drel_res);
    let n_drel = xa_list_len(drel_enc);
    let after_data = al_wrap((al_wrap((data_off + data_sz)) + al_wrap((leaf_pad + leaf_sz))));
    let rel_base = xa_macho_align_up(after_data, 8);
    let rel_pad = al_wrap((rel_base - after_data));
    let trel_off = (if (n_trel > 0) { rel_base } else { 0 });
    let drel_base = al_wrap((rel_base + al_wrap((n_trel * 8))));
    let drel_off = (if (n_drel > 0) { drel_base } else { 0 });
    let sym_off = xa_macho_align_up(al_wrap((drel_base + al_wrap((n_drel * 8)))), 8);
    let str_off = al_wrap((sym_off + al_wrap((nsyms * 16))));
    let st_res = xa_macho_build_strtab(all_syms, 1, vec![bytes_byte(0)], None);
    let str_sz = nth(0, st_res);
    let _ochk = if ((nsyms > 16777215) ||
            (sym_off > 4294967295) ||
            (str_off > 4294967295) ||
            (str_sz > 4294967295)) {
        panic!("{}", "xa-obj-macho-emit: Mach-O symbol/string table exceeds 24/32-bit limits")
    } else {
        true
    };
    let str_bytes = nth(1, st_res);
    let nlists = nth(2, st_res);
    let hdr_str = xa_macho_build_header(plat, minos, sdk, text_sz, data_addr, data_sz, data_off, bss_addr, bss_sz, vmsize, filesize, trel_off, n_trel, drel_off, n_drel, sym_off, nsyms, str_off, str_sz, n_loc, n_extdef, after_glob, n_undef, if leaf_str.is_none() {
        None
    } else {
        vec![leaf_addr, leaf_sz, al_wrap((fileoff + leaf_addr))]
    });
    bytes_concat(
        vec![
            hdr_str,
            text_str2,
            xa_macho_zeros_str(text_pad),
            xa_macho_patch_data_str(data_str, 0, data_pats, None),
            xa_macho_zeros_str(leaf_pad),
            (if leaf_str.is_none() { "" } else { leaf_str }),
            xa_macho_zeros_str(rel_pad),
            trel_str,
            xa_macho_relocs_str_loop(drel_enc, None, 0, None),
            xa_macho_nlists_str_loop(nlists, None, 0, None),
            str_bytes
        ]
    )
}

