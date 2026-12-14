// [Alien pure view (rust) | 149 fns, 0 structs | 2 effectful]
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
fn al_vec_ref<T: Clone>(v: impl AsRef<[T]>, i: i64) -> T { let s = v.as_ref(); let k = if i < 0 { (s.len() as i64) + i } else { i }; s[k as usize].clone() }
fn al_div(a: i64, b: i64) -> i64 { let q = a / b; if a % b != 0 && ((a < 0) != (b < 0)) { q - 1 } else { q } } // floored
fn al_mod(a: i64, b: i64) -> i64 { let m = a % b; if m != 0 && ((m < 0) != (b < 0)) { m + b } else { m } } // floored
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Return byte length of a raw section payload (list of byte ints or binary string).
pub fn xa_obj_coff_payload_len(payload: Val) -> Val {
    if stringp(payload) {
        payload.len()
    } else {
        xa_list_len(payload)
    }
}

/// Record a little-endian 32-bit inline relocation patch into byte patch-map m at offset off.
pub fn xa_obj_coff_patch_u32(m: Val, off: Val, val: Val) -> Val {
    let u = (if (val < 0) { (val + 4294967296) } else { val });
    let m0 = map_put(m, off, (u & 255));
    let m1 = map_put(m0, al_wrap((off + 1)), ((u >> 8) & 255));
    let m2 = map_put(m1, al_wrap((off + 2)), ((u >> 16) & 255));
    map_put(m2, al_wrap((off + 3)), ((u >> 24) & 255))
}

/// Record a little-endian 64-bit inline relocation patch into byte patch-map m at offset off.
pub fn xa_obj_coff_patch_u64(m: Val, off: Val, val: Val) -> Val {
    let u = (if (val < 0) { (val + 18446744073709551616i128) } else { val });
    let lo = al_mod(u, 4294967296);
    let hi = al_mod(al_div((u - lo), 4294967296), 4294967296);
    let m1 = xa_obj_coff_patch_u32(m, off, lo);
    xa_obj_coff_patch_u32(m1, al_wrap((off + 4)), hi)
}

/// Stream list-of-ints payload onto reversed byte accumulator, applying inline patches from patch-m.
pub fn xa_obj_coff_push_list_patched(xs: Val, i: Val, patch_m: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else {
        let b = (if patch_m.contains_key(i) { patch_m.get(i) } else { (head(xs) & 255) });
        xa_obj_coff_push_list_patched(tail(xs), al_wrap((i + 1)), patch_m, cons(b, acc))
    }
}

/// Stream binary string payload onto reversed byte accumulator, applying inline patches from patch-m.
pub fn xa_obj_coff_push_str_patched(s: Val, i: Val, n: Val, patch_m: Val, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        let b = (if patch_m.contains_key(i) { patch_m.get(i) } else { al_at(s, i) });
        xa_obj_coff_push_str_patched(s, al_wrap((i + 1)), n, patch_m, cons(b, acc))
    }
}

/// Stream section payload (list or string) onto reversed byte accumulator with inline reloc patches applied.
pub fn xa_obj_coff_push_payload_patched(payload: Val, patch_m: Val, acc: Val) -> Val {
    if stringp(payload) {
        xa_obj_coff_push_str_patched(payload, 0, payload.len(), patch_m, acc)
    } else {
        xa_obj_coff_push_list_patched(payload, 0, patch_m, acc)
    }
}

/// Push an 8-byte NUL-padded ASCII section or short symbol name onto reversed byte accumulator.
pub fn xa_obj_coff_push_name8(s: Val, acc: Val) -> Val {
    let n = s.len();
    let k = (if (n > 8) { 8 } else { n });
    let a1 = xa_obj_elf_push_str_loop(s, 0, k, acc);
    xa_obj_elf_push_zeros(al_wrap((8 - k)), a1)
}

/// Intern symbol name into COFF string table if len > 8, returning (inline-p off str-rev str-off).
pub fn xa_obj_coff_intern_str(name: Val, str_rev: Val, str_off: Val) -> Val {
    if (name.len() <= 8) {
        vec![true, 0, str_rev, str_off]
    } else {
        let n = name.len();
        let s1 = cons(0, xa_obj_elf_push_str_loop(name, 0, n, str_rev));
        vec![None, str_off, s1, al_wrap((str_off + al_wrap((n + 1))))]
    }
}

/// Push one 18-byte COFF symbol table entry onto reversed byte accumulator.
pub fn xa_obj_coff_push_sym(name: Val, val: Val, sec_num: Val, sym_type: Val, sclass: Val, naux: Val, str_rev: Val, str_off: Val, acc: Val) -> Val {
    let _nchk = if al_truthy(&(xa_obj_sym_name_valid_p(name))) {
        true
    } else {
        panic!("{}", "xa-obj-coff-emit: symbol name must be non-empty and contain no NUL bytes")
    };
    let ir = xa_obj_coff_intern_str(name, str_rev, str_off);
    let inline_p = nth(0, ir);
    let soff = nth(1, ir);
    let nstr_rev = nth(2, ir);
    let nstr_off = nth(3, ir);
    let a1 = if al_truthy(&(inline_p)) {
        xa_obj_coff_push_name8(name, acc)
    } else {
        xa_obj_elf_push_u32(soff, xa_obj_elf_push_u32(0, acc))
    };
    let a2 = xa_obj_elf_push_u32(val, a1);
    let a3 = xa_obj_elf_push_u16((sec_num & 65535), a2);
    let a4 = xa_obj_elf_push_u16(sym_type, a3);
    let a5 = cons((naux & 255), cons((sclass & 255), a4));
    vec![a5, nstr_rev, nstr_off]
}

/// Push one 18-byte COFF Auxiliary Section Definition record (IMAGE_AUX_SYMBOL_SECTION).
pub fn xa_obj_coff_push_aux_sec(sec_len: Val, nrelocs: Val, sec_num: Val, acc: Val) -> Val {
    let nr16 = (if (nrelocs >= 65535) { 65535 } else { nrelocs });
    let __th_1 = acc;
    let __th_2 = xa_obj_elf_push_u32(sec_len, __th_1);
    let __th_3 = xa_obj_elf_push_u16(nr16, __th_2);
    let __th_4 = xa_obj_elf_push_u16(0, __th_3);
    let __th_5 = xa_obj_elf_push_u32(0, __th_4);
    let __th_6 = xa_obj_elf_push_u16(sec_num, __th_5);
    xa_obj_elf_push_zeros(4, __th_6)
}

/// Push one 10-byte COFF relocation entry (VirtualAddress:u32, SymbolTableIndex:u32, Type:u16).
pub fn xa_obj_coff_push_reloc(vaddr: Val, sym_idx: Val, rtype: Val, acc: Val) -> Val {
    xa_obj_elf_push_u16(rtype, xa_obj_elf_push_u32(sym_idx, xa_obj_elf_push_u32(vaddr, acc)))
}

/// Push a 20-byte COFF File Header (IMAGE_FILE_MACHINE_AMD64 = 0x8664, TimeDateStamp = 0).
pub fn xa_obj_coff_push_fhdr(nsec: Val, sym_off: Val, nsyms: Val, acc: Val) -> Val {
    let __th_1 = acc;
    let __th_2 = xa_obj_elf_push_u16(34404, __th_1);
    let __th_3 = xa_obj_elf_push_u16(nsec, __th_2);
    let __th_4 = xa_obj_elf_push_u32(0, __th_3);
    let __th_5 = xa_obj_elf_push_u32(sym_off, __th_4);
    let __th_6 = xa_obj_elf_push_u32(nsyms, __th_5);
    let __th_7 = xa_obj_elf_push_u16(0, __th_6);
    xa_obj_elf_push_u16(0, __th_7)
}

/// Push a 40-byte COFF Section Header, setting IMAGE_SCN_LNK_NRELOC_OVFL when nrelocs >= 65535.
pub fn xa_obj_coff_push_shdr(name: Val, raw_sz: Val, raw_ptr: Val, rel_ptr: Val, nrelocs: Val, chars: Val, acc: Val) -> Val {
    let ovfl_p = (nrelocs >= 65535);
    let nr16 = (if al_truthy(&(ovfl_p)) { 65535 } else { nrelocs });
    let ch = (if al_truthy(&(ovfl_p)) { (chars + 16777216) } else { chars });
    let __th_1 = acc;
    let __th_2 = xa_obj_coff_push_name8(name, __th_1);
    let __th_3 = xa_obj_elf_push_u32(0, __th_2);
    let __th_4 = xa_obj_elf_push_u32(0, __th_3);
    let __th_5 = xa_obj_elf_push_u32(raw_sz, __th_4);
    let __th_6 = xa_obj_elf_push_u32(raw_ptr, __th_5);
    let __th_7 = xa_obj_elf_push_u32(rel_ptr, __th_6);
    let __th_8 = xa_obj_elf_push_u32(0, __th_7);
    let __th_9 = xa_obj_elf_push_u16(nr16, __th_8);
    let __th_10 = xa_obj_elf_push_u16(0, __th_9);
    xa_obj_elf_push_u32(ch, __th_10)
}

/// Return true if ops-asc has any push-nonvol or alloc after a set-fpreg (making FrameRegister unsafe).
pub fn xa_obj_coff_has_post_fp_rsp_p(ops: Val, seen_fp: Val) -> Val {
    if ops.is_none() {
        None
    } else {
        let kind = nth(0, head(ops));
        if al_eq(kind, sym("set-fpreg")) {
            xa_obj_coff_has_post_fp_rsp_p(tail(ops), true)
        } else if (al_truthy(&(seen_fp)) && (al_eq(kind, sym("push-nonvol")) || al_eq(kind, sym("alloc")))) {
            true
        } else {
            xa_obj_coff_has_post_fp_rsp_p(tail(ops), seen_fp)
        }
    }
}

/// Extract (frame-reg . frame-off) from ops-asc if set-fpreg is unambiguous, else (0 . 0).
pub fn xa_obj_coff_pick_fpreg_loop(ops: Val) -> Val {
    if ops.is_none() {
        cons(0, 0)
    } else {
        let op = head(ops);
        if al_eq(nth(0, op), sym("set-fpreg")) {
            cons(nth(2, op), nth(3, op))
        } else {
            xa_obj_coff_pick_fpreg_loop(tail(ops))
        }
    }
}

/// Determine (frame-reg . frame-off) for a function's UNWIND_INFO header.
pub fn xa_obj_coff_pick_fpreg(ops_asc: Val) -> Val {
    if al_truthy(&(xa_obj_coff_has_post_fp_rsp_p(ops_asc, None))) {
        cons(0, 0)
    } else {
        xa_obj_coff_pick_fpreg_loop(ops_asc)
    }
}

/// Encode one prologue op into reversed 16-bit UNWIND_CODE slot list (in execution-order slots, to be reversed).
pub fn xa_obj_coff_encode_uop(op: Val, use_fp_p: Val, slots_rev: Val) -> Val {
    let kind = nth(0, op);
    let off = (nth(1, op) & 255);
    if al_eq(kind, sym("push-nonvol")) {
        let reg = (nth(2, op) & 15);
        cons((off | al_wrap(((0 | al_wrap((reg << 4))) << 8))), slots_rev)
    } else if al_eq(kind, sym("set-fpreg")) {
        if al_truthy(&(use_fp_p)) {
            cons((off | al_wrap((3 << 8))), slots_rev)
        } else {
            slots_rev
        }
    } else if al_eq(kind, sym("alloc")) {
        let sz = nth(2, op);
        if (!(numberp(sz) && (!f64p(sz)) && (sz > 0) && (sz <= 4294967288) && ((sz & 7) == 0))) {
            panic!("{}", concat("xa-obj-coff-emit: invalid Win64 unwind alloc size: ", sz.to_string()));
        } else if ((sz >= 8) && (sz <= 128)) {
            let info = al_wrap(((sz >> 3) - 1));
            cons((off | al_wrap(((2 | al_wrap((info << 4))) << 8))), slots_rev)
        } else if (sz <= 524280) {
            let s0 = (off | al_wrap((1 << 8)));
            let s1 = (sz >> 3);
            cons(s1, cons(s0, slots_rev))
        } else {
            let s0 = (off | al_wrap(((1 | al_wrap((1 << 4))) << 8)));
            let s1 = (sz & 65535);
            let s2 = ((sz >> 16) & 65535);
            cons(s2, cons(s1, cons(s0, slots_rev)))
        }
    } else if al_eq(kind, sym("save-xmm128")) {
        let xmm = (nth(2, op) & 15);
        let disp = nth(3, op);
        if (!(numberp(disp) && (!f64p(disp)) && (disp >= 0) && (disp <= 4294967280) && ((disp & 15) == 0))) {
            panic!("{}", concat("xa-obj-coff-emit: invalid Win64 unwind save-xmm128 offset: ", disp.to_string()));
        } else {
            let scaled = (disp >> 4);
            if (scaled <= 65535) {
                let s0 = (off | al_wrap(((8 | al_wrap((xmm << 4))) << 8)));
                cons(scaled, cons(s0, slots_rev))
            } else {
                let s0 = (off | al_wrap(((9 | al_wrap((xmm << 4))) << 8)));
                let s1 = (disp & 65535);
                let s2 = ((disp >> 16) & 65535);
                cons(s2, cons(s1, cons(s0, slots_rev)))
            }
        }
    } else {
        slots_rev
    }
}

/// Encode descending-offset prologue ops into forward list of 16-bit UNWIND_CODE slots.
pub fn xa_obj_coff_encode_uops_loop(ops_desc: Val, use_fp_p: Val, slots_rev: Val) -> Val {
    if ops_desc.is_none() {
        reverse(slots_rev)
    } else {
        xa_obj_coff_encode_uops_loop(tail(ops_desc), use_fp_p, xa_obj_coff_encode_uop(head(ops_desc), use_fp_p, slots_rev))
    }
}

/// Push a list of 16-bit UNWIND_CODE slots onto reversed byte accumulator.
pub fn xa_obj_coff_push_u16_list(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else {
        xa_obj_coff_push_u16_list(tail(xs), xa_obj_elf_push_u16(head(xs), acc))
    }
}

/// True when every prologue op of `ops` sits at an offset inside the prolog `[0, pro-sz]` (an UNWIND_CODE offset byte).
pub fn xa_obj_coff_uop_offs_ok_p(ops: Val, pro_sz: Val) -> Val {
    if ops.is_none() {
        true
    } else if al_truthy(&({
        let o = nth(1, head(ops));
        (numberp(o) && ((o >= 0) && (o <= pro_sz)))
    })) {
        xa_obj_coff_uop_offs_ok_p(tail(ops), pro_sz)
    } else {
        None
    }
}

/// Fail closed unless the Win64 unwind entries describe ascending, disjoint, non-empty `.text` ranges whose prolog
/// (size, op offsets and UNWIND_CODE count) fits the one-byte UNWIND_INFO fields; returns t. A corrupt entry would
/// otherwise make the OS unwinder misread every frame of that function.
pub fn xa_obj_coff_check_unwind(entries: Val, prev_end: Val, text_sz: Val) -> Val {
    if entries.is_none() {
        true
    } else {
        let e = head(entries);
        let st = nth(1, e);
        let en = nth(2, e);
        let pro = nth(3, e);
        let ops = nth(4, e);
        let nm = (nth(0, e)).to_string();
        if (!(numberp(st) && numberp(en) && (st >= prev_end) && (st < en) && (en <= text_sz))) {
            panic!("{}", concat("xa-obj-coff-emit: Win64 unwind range out of order or out of .text bounds: ", nm));
        } else if (!(numberp(pro) &&
            (pro >= 0) &&
            (pro <= 255) &&
            (pro <= al_wrap((en - st))) &&
            al_truthy(&(xa_obj_coff_uop_offs_ok_p(ops, pro))))) {
            panic!("{}", concat("xa-obj-coff-emit: Win64 unwind prolog exceeds UNWIND_INFO limits: ", nm));
        } else if (xa_list_len(xa_obj_coff_encode_uops_loop(reverse(ops), true, None)) > 255) {
            panic!("{}", concat("xa-obj-coff-emit: Win64 unwind code count exceeds 255: ", nm));
        } else {
            xa_obj_coff_check_unwind(tail(entries), en, text_sz)
        }
    }
}

/// Build .xdata bytes, .pdata bytes, and .pdata relocations from Win64 unwind entries.
/// Section symbol indices: .text = 0, .xdata = 8.
pub fn xa_obj_coff_build_unwind_loop(entries: Val, xrev: Val, xoff: Val, prev: Val, poff: Val, prel_rev: Val) -> Val {
    if entries.is_none() {
        vec![reverse(xrev), xoff, reverse(prev), poff, reverse(prel_rev)]
    } else {
        let ent = head(entries);
        let fn_start = nth(1, ent);
        let fn_end = nth(2, ent);
        let pro_sz = nth(3, ent);
        let ops_asc = nth(4, ent);
        let fp_pr = xa_obj_coff_pick_fpreg(ops_asc);
        let freg = head(fp_pr);
        let foff = tail(fp_pr);
        let use_fp_p = (!(freg == 0));
        let slots = xa_obj_coff_encode_uops_loop(reverse(ops_asc), use_fp_p, None);
        let ncodes = xa_list_len(slots);
        let odd_p = ((ncodes & 1) == 1);
        let uinfo_sz = al_wrap((4 + al_wrap(((if al_truthy(&(odd_p)) { al_wrap((ncodes + 1)) } else { ncodes }) * 2))));
        let x1 = {
            let __th_1 = xrev;
            let __th_2 = cons(1, __th_1);
            let __th_3 = cons((pro_sz & 255), __th_2);
            let __th_4 = cons((ncodes & 255), __th_3);
            let __th_5 = cons(((freg & 15) | al_wrap(((foff & 15) << 4))), __th_4);
            xa_obj_coff_push_u16_list(slots, __th_5)
        };
        let x2 = (if al_truthy(&(odd_p)) { xa_obj_elf_push_u16(0, x1) } else { x1 });
        let p1 = {
            let __th_1 = prev;
            let __th_2 = xa_obj_elf_push_u32(fn_start, __th_1);
            let __th_3 = xa_obj_elf_push_u32(fn_end, __th_2);
            xa_obj_elf_push_u32(xoff, __th_3)
        };
        let __th_1 = prel_rev;
        let __th_2 = cons(vec![poff, 0, 3], __th_1);
        let __th_3 = cons(vec![al_wrap((poff + 4)), 0, 3], __th_2);
        let __th_4 = cons(vec![al_wrap((poff + 8)), 8, 3], __th_3);
        xa_obj_coff_build_unwind_loop(tail(entries), x2, al_wrap((xoff + uinfo_sz)), p1, al_wrap((poff + 12)), __th_4)
    }
}

/// Map logical section symbol (text/data/bss) to COFF section number (1=.text, 3=.data, 4=.bss).
pub fn xa_obj_coff_sec_num(sec: Val) -> Val {
    if (al_eq(sec, sym("text")) || (sec == "text")) {
        1
    } else if (al_eq(sec, sym("data")) || (sec == "data")) {
        3
    } else if (al_eq(sec, sym("bss")) || (sec == "bss")) {
        4
    } else {
        panic!("{}", concat("xa-obj-coff-emit: unknown section kind: ", sec.to_string()));
    }
}

/// Map logical section symbol (text/data/bss) to its COFF section symbol table index (0, 4, 6).
pub fn xa_obj_coff_sec_sym_idx(sec: Val) -> Val {
    if (al_eq(sec, sym("text")) || (sec == "text")) {
        0
    } else if (al_eq(sec, sym("data")) || (sec == "data")) {
        4
    } else if (al_eq(sec, sym("bss")) || (sec == "bss")) {
        6
    } else {
        panic!("{}", concat("xa-obj-coff-emit: unknown section kind: ", sec.to_string()));
    }
}

/// Return the byte length of logical section `sec` (text/data/bss), failing closed on unknown section kinds.
// local
fn xa_obj_coff_sec_sz(sec: Val, text_sz: Val, data_sz: Val, bss_sz: Val) -> Val {
    if (al_eq(sec, sym("text")) || (sec == "text")) {
        text_sz
    } else if (al_eq(sec, sym("data")) || (sec == "data")) {
        data_sz
    } else if (al_eq(sec, sym("bss")) || (sec == "bss")) {
        bss_sz
    } else {
        panic!("{}", concat("xa-obj-coff-emit: unknown section kind: ", sec.to_string()));
    }
}

/// Validate defined symbol names, section kinds, offset/size bounds, and (when `dup-p`) duplicate global names.
// local
fn xa_obj_coff_check_syms(syms: Val, text_sz: Val, data_sz: Val, bss_sz: Val, dup_p: Val, seen: Val) -> Val {
    if syms.is_none() {
        seen
    } else {
        let s = head(syms);
        let nm = xa_obj_sym_name(s);
        let lim = xa_obj_coff_sec_sz(xa_obj_sym_sec(s), text_sz, data_sz, bss_sz);
        let off = xa_obj_sym_off(s);
        let sz = xa_obj_sym_size(s);
        if xa_obj_sym_name_valid_p(nm).is_none() {
            panic!("{}", "xa-obj-coff-emit: symbol name must be non-empty and contain no NUL bytes");
        } else if (al_truthy(&(dup_p)) && seen.contains_key(nm)) {
            panic!("{}", concat("xa-obj-coff-emit: duplicate global symbol: ", nm));
        } else if ((!numberp(off)) ||
            f64p(off) ||
            (off < 0) ||
            (off > lim) ||
            (!numberp(sz)) ||
            f64p(sz) ||
            (sz < 0) ||
            ((off + sz) > lim)) {
            panic!("{}", concat("xa-obj-coff-emit: symbol out of section bounds: ", nm));
        } else {
            xa_obj_coff_check_syms(tail(syms), text_sz, data_sz, bss_sz, dup_p, (if al_truthy(&(dup_p)) { map_put(seen, nm, true) } else { seen }))
        }
    }
}

/// Build a map of symbol-name -> t from global symbol definition records.
pub fn xa_obj_coff_global_set(gdefs: Val, m: Val) -> Val {
    if gdefs.is_none() {
        m
    } else {
        xa_obj_coff_global_set(tail(gdefs), map_put(m, xa_obj_sym_name(head(gdefs)), true))
    }
}

/// Index local symbol definitions (name -> (sec-sym-idx . offset)) for resolving internal relocations.
pub fn xa_obj_coff_index_locals(locals: Val, m: Val) -> Val {
    if locals.is_none() {
        m
    } else {
        let s = head(locals);
        let nm = xa_obj_sym_name(s);
        let sidx = xa_obj_coff_sec_sym_idx(xa_obj_sym_sec(s));
        let off = xa_obj_sym_off(s);
        xa_obj_coff_index_locals(tail(locals), map_put(m, nm, cons(sidx, off)))
    }
}

/// Filter local non-dot symbols that are not already in gset.
pub fn xa_obj_coff_filter_locals(locals: Val, gset: Val, acc: Val) -> Val {
    if locals.is_none() {
        reverse(acc)
    } else {
        let s = head(locals);
        let nm = xa_obj_sym_name(s);
        if (al_truthy(&(xa_obj_dot_lbl_p(nm))) || gset.contains_key(nm)) {
            xa_obj_coff_filter_locals(tail(locals), gset, acc)
        } else {
            xa_obj_coff_filter_locals(tail(locals), gset, cons(s, acc))
        }
    }
}

/// Emit symbol table entries for a list of defined symbols (locals or globals).
pub fn xa_obj_coff_emit_def_syms(syms: Val, sclass: Val, idx: Val, str_rev: Val, str_off: Val, acc: Val) -> Val {
    if syms.is_none() {
        vec![idx, str_rev, str_off, acc]
    } else {
        let s = head(syms);
        let nm = xa_obj_sym_name(s);
        let secn = xa_obj_coff_sec_num(xa_obj_sym_sec(s));
        let off = xa_obj_sym_off(s);
        let kind = xa_obj_sym_kind(s);
        let sty = (if (al_eq(kind, sym("func")) || (kind == "func")) { 32 } else { 0 });
        let r = xa_obj_coff_push_sym(nm, off, secn, sty, sclass, 0, str_rev, str_off, acc);
        xa_obj_coff_emit_def_syms(tail(syms), sclass, al_wrap((idx + 1)), nth(1, r), nth(2, r), nth(0, r))
    }
}

/// Emit symbol table entries for external undefined symbols and populate ext-idx-m (name -> sym-idx).
pub fn xa_obj_coff_emit_ext_syms(exts: Val, idx: Val, ext_m: Val, str_rev: Val, str_off: Val, acc: Val) -> Val {
    if exts.is_none() {
        vec![idx, ext_m, str_rev, str_off, acc]
    } else {
        let nm = head(exts);
        if ext_m.contains_key(nm) {
            xa_obj_coff_emit_ext_syms(tail(exts), idx, ext_m, str_rev, str_off, acc)
        } else {
            let r = xa_obj_coff_push_sym(nm, 0, 0, 0, 2, 0, str_rev, str_off, acc);
            xa_obj_coff_emit_ext_syms(tail(exts), al_wrap((idx + 1)), map_put(ext_m, nm, idx), nth(1, r), nth(2, r), nth(0, r))
        }
    }
}

/// Validate that an inline COFF REL32 addend fits in signed 32-bit range [-2^31, 2^31-1], failing closed on overflow.
// local
fn xa_obj_coff_chk_rel32(val: Val, sname: Val) -> Val {
    if (numberp(val) && (!f64p(val)) && (val >= -2147483648) && (val <= 2147483647)) {
        val
    } else {
        panic!("{}", concat("xa-obj-coff-emit: 32-bit relocation addend out of range for ", concat(sname.to_string(), concat(": ", val.to_string()))));
    }
}

/// Resolve .text relocations into (relocs . patch-map) for inline COFF REL32* patching.
pub fn xa_obj_coff_proc_trelocs(trelocs: Val, text_sz: Val, local_m: Val, ext_m: Val, patch_m: Val, acc: Val) -> Val {
    if trelocs.is_none() {
        cons(reverse(acc), patch_m)
    } else {
        let r = head(trelocs);
        let off = xa_obj_tr_off(r);
        let skind = xa_obj_tr_skind(r);
        let sname = xa_obj_tr_sname(r);
        let addend = xa_obj_tr_addend(r);
        let nextoff = xa_obj_tr_nextoff(r);
        let delta = (if (nextoff > off) { al_wrap((nextoff - off)) } else { 4 });
        let trailing = al_wrap((delta - 4));
        if ((off < 0) || ((off + 4) > text_sz)) {
            panic!("{}", concat("xa-obj-coff-emit: .text reloc offset out of bounds: ", off.to_string()));
        } else if ((trailing < 0) || (trailing > 5)) {
            panic!("{}", concat("xa-obj-coff-emit: unsupported COFF REL32 trailing byte count: ", trailing.to_string()));
        } else {
            let rtype = al_wrap((4 + trailing));
            if (al_eq(skind, sym("ext")) || (skind == "ext")) {
                let sidx = ext_m.get(sname);
                if sidx.is_none() {
                    panic!("{}", concat("xa-obj-coff-emit: undefined external symbol: ", sname));
                } else {
                    let a32 = xa_obj_coff_chk_rel32(addend, sname);
                    let pm1 = (if (!(a32 == 0)) { xa_obj_coff_patch_u32(patch_m, off, a32) } else { patch_m });
                    xa_obj_coff_proc_trelocs(tail(trelocs), text_sz, local_m, ext_m, pm1, cons(vec![off, sidx, rtype], acc))
                }
            } else {
                let hit = local_m.get(sname);
                if hit.is_none() {
                    panic!("{}", concat("xa-obj-coff-emit: undefined local symbol: ", sname));
                } else {
                    let sidx = head(hit);
                    let want = xa_obj_coff_sec_sym_idx(skind);
                    if (!(sidx == want)) {
                        panic!("{}", concat("xa-obj-coff-emit: section mismatch for local symbol: ", sname));
                    } else {
                        let inl = xa_obj_coff_chk_rel32((tail(hit) + addend), sname);
                        let pm1 = xa_obj_coff_patch_u32(patch_m, off, inl);
                        xa_obj_coff_proc_trelocs(tail(trelocs), text_sz, local_m, ext_m, pm1, cons(vec![off, sidx, rtype], acc))
                    }
                }
            }
        }
    }
}

/// Resolve .data 64-bit relocations into (relocs . patch-map) for inline COFF ADDR64 patching.
pub fn xa_obj_coff_proc_drelocs(drelocs: Val, data_sz: Val, local_m: Val, ext_m: Val, patch_m: Val, acc: Val) -> Val {
    if drelocs.is_none() {
        cons(reverse(acc), patch_m)
    } else {
        let r = head(drelocs);
        let off = xa_obj_dr_off(r);
        let skind = xa_obj_dr_skind(r);
        let sname = xa_obj_dr_sname(r);
        let addend = xa_obj_dr_addend(r);
        if ((off < 0) || ((off + 8) > data_sz)) {
            panic!("{}", concat("xa-obj-coff-emit: .data reloc offset out of bounds: ", off.to_string()));
        } else if (al_eq(skind, sym("ext")) || (skind == "ext")) {
            let sidx = ext_m.get(sname);
            if sidx.is_none() {
                panic!("{}", concat("xa-obj-coff-emit: undefined external .data symbol: ", sname));
            } else {
                let pm1 = xa_obj_coff_patch_u64(patch_m, off, addend);
                xa_obj_coff_proc_drelocs(tail(drelocs), data_sz, local_m, ext_m, pm1, cons(vec![off, sidx, 1], acc))
            }
        } else {
            let hit = local_m.get(sname);
            if hit.is_none() {
                panic!("{}", concat("xa-obj-coff-emit: undefined local .data symbol: ", sname));
            } else {
                let sidx = head(hit);
                let want = xa_obj_coff_sec_sym_idx(skind);
                if (!(sidx == want)) {
                    panic!("{}", concat("xa-obj-coff-emit: section mismatch for local .data symbol: ", sname));
                } else {
                    let inl = (tail(hit) + addend);
                    let pm1 = xa_obj_coff_patch_u64(patch_m, off, inl);
                    xa_obj_coff_proc_drelocs(tail(drelocs), data_sz, local_m, ext_m, pm1, cons(vec![off, sidx, 1], acc))
                }
            }
        }
    }
}

/// Emit a COFF relocation table (prepending NRELOC_OVFL sentinel when count >= 65535).
pub fn xa_obj_coff_push_relocs_loop(rels: Val, acc: Val) -> Val {
    if rels.is_none() {
        acc
    } else {
        let r = head(rels);
        xa_obj_coff_push_relocs_loop(tail(rels), xa_obj_coff_push_reloc(nth(0, r), nth(1, r), nth(2, r), acc))
    }
}

/// Emit a full COFF section relocation table with NRELOC_OVFL support.
pub fn xa_obj_coff_push_reloc_tbl(rels: Val, nrels: Val, acc: Val) -> Val {
    let a1 = (if (nrels >= 65535) { xa_obj_coff_push_reloc(al_wrap((nrels + 1)), 0, 0, acc) } else { acc });
    xa_obj_coff_push_relocs_loop(rels, a1)
}

/// Return total byte size of a COFF relocation table (including optional NRELOC_OVFL sentinel).
pub fn xa_obj_coff_reloc_tbl_sz(nrels: Val) -> Val {
    if (nrels == 0) {
        0
    } else {
        al_wrap(((if (nrels >= 65535) { al_wrap((nrels + 1)) } else { nrels }) * 10))
    }
}

/// Emit a complete PE/COFF AMD64 .obj byte list from an already-pruned x86-64 ObjBundle and optional DWARF 4 section
/// list `dsecs`. Keeps `.text`, `.rdata`, `.data`, `.bss`, `.xdata`, and `.pdata` section bytes identical whether
/// `dsecs` is nil or not.
// local
fn xa_obj_coff_emit_with_dsecs(bundle: Val, dsecs: Val) -> Val {
    let text_payload = xa_obj_b_text(bundle);
    let text_sz = xa_obj_coff_payload_len(text_payload);
    let data_payload = xa_obj_b_data(bundle);
    let data_sz = xa_obj_coff_payload_len(data_payload);
    let bss_sz = xa_obj_b_bss(bundle);
    let _schk = if ((!numberp(bss_sz)) ||
            (bss_sz < 0) ||
            (text_sz > 2147483647) ||
            (data_sz > 2147483647) ||
            (bss_sz > 2147483647)) {
        panic!("{}", "xa-obj-coff-emit: section size out of 32-bit COFF range")
    } else {
        true
    };
    let trelocs_in = xa_obj_b_trelocs(bundle);
    let drelocs_in = xa_obj_b_drelocs(bundle);
    let locals_in = xa_obj_b_locals(bundle);
    let globals_in = xa_obj_b_globals(bundle);
    let exts_in = xa_obj_b_exts(bundle);
    let unw_in = (if (xa_list_len(bundle) > 15) { nth(15, bundle) } else { None });
    let _ = xa_obj_coff_check_unwind(unw_in, 0, text_sz);
    let unw_res = xa_obj_coff_build_unwind_loop(unw_in, None, 0, None, 0, None);
    let xdata_bytes = nth(0, unw_res);
    let xdata_sz = nth(1, unw_res);
    let pdata_bytes = nth(2, unw_res);
    let pdata_sz = nth(3, unw_res);
    let prelocs = nth(4, unw_res);
    let np_rels = xa_list_len(prelocs);
    let ndw = xa_list_len(dsecs);
    let nsec = al_wrap((6 + ndw));
    let _lchk = xa_obj_coff_check_syms(locals_in, text_sz, data_sz, bss_sz, None, HashMap::new());
    let gset = xa_obj_coff_check_syms(globals_in, text_sz, data_sz, bss_sz, true, HashMap::new());
    let local_m = xa_obj_coff_index_locals(locals_in, HashMap::new());
    let flocals = xa_obj_coff_filter_locals(locals_in, gset, None);
    let nt_rels = xa_list_len(trelocs_in);
    let nd_rels = xa_list_len(drelocs_in);
    let sr0 = xa_obj_coff_push_sym(".text", 0, 1, 0, 3, 1, None, 4, None);
    let sa0 = xa_obj_coff_push_aux_sec(text_sz, nt_rels, 1, nth(0, sr0));
    let sr1 = xa_obj_coff_push_sym(".rdata", 0, 2, 0, 3, 1, nth(1, sr0), nth(2, sr0), sa0);
    let sa1 = xa_obj_coff_push_aux_sec(0, 0, 2, nth(0, sr1));
    let sr2 = xa_obj_coff_push_sym(".data", 0, 3, 0, 3, 1, nth(1, sr1), nth(2, sr1), sa1);
    let sa2 = xa_obj_coff_push_aux_sec(data_sz, nd_rels, 3, nth(0, sr2));
    let sr3 = xa_obj_coff_push_sym(".bss", 0, 4, 0, 3, 1, nth(1, sr2), nth(2, sr2), sa2);
    let sa3 = xa_obj_coff_push_aux_sec(bss_sz, 0, 4, nth(0, sr3));
    let sr4 = xa_obj_coff_push_sym(".xdata", 0, 5, 0, 3, 1, nth(1, sr3), nth(2, sr3), sa3);
    let sa4 = xa_obj_coff_push_aux_sec(xdata_sz, 0, 5, nth(0, sr4));
    let sr5 = xa_obj_coff_push_sym(".pdata", 0, 6, 0, 3, 1, nth(1, sr4), nth(2, sr4), sa4);
    let sa5 = xa_obj_coff_push_aux_sec(pdata_sz, np_rels, 6, nth(0, sr5));
    let sdw = xa_obj_coff_push_dw_syms(dsecs, 7, nth(1, sr5), nth(2, sr5), sa5, None);
    let dw_shnames = nth(3, sdw);
    let srf = xa_obj_coff_push_sym("@feat.00", 0, -1, 0, 3, 0, nth(0, sdw), nth(1, sdw), nth(2, sdw));
    let sl = xa_obj_coff_emit_def_syms(flocals, 3, al_wrap((13 + al_wrap((2 * ndw)))), nth(1, srf), nth(2, srf), nth(0, srf));
    let sg = xa_obj_coff_emit_def_syms(globals_in, 2, nth(0, sl), nth(1, sl), nth(2, sl), nth(3, sl));
    let se = xa_obj_coff_emit_ext_syms(exts_in, nth(0, sg), HashMap::new(), nth(1, sg), nth(2, sg), nth(3, sg));
    let nsyms = nth(0, se);
    let ext_m = nth(1, se);
    let str_rev = nth(2, se);
    let str_sz = nth(3, se);
    let sym_bytes = reverse(nth(4, se));
    let tr_pair = xa_obj_coff_proc_trelocs(trelocs_in, text_sz, local_m, ext_m, HashMap::new(), None);
    let trelocs = head(tr_pair);
    let tpatch_m = tail(tr_pair);
    let dr_pair = xa_obj_coff_proc_drelocs(drelocs_in, data_sz, local_m, ext_m, HashMap::new(), None);
    let drelocs = head(dr_pair);
    let dpatch_m = tail(dr_pair);
    let hdr_end = al_wrap((20 + al_wrap((nsec * 40))));
    let text_ptr = (if (text_sz > 0) { hdr_end } else { 0 });
    let after_text = al_wrap((hdr_end + text_sz));
    let trel_ptr = (if (nt_rels > 0) { after_text } else { 0 });
    let after_trel = al_wrap((after_text + xa_obj_coff_reloc_tbl_sz(nt_rels)));
    let data_off = xa_obj_elf_align(after_trel, 4);
    let pad_data = al_wrap((data_off - after_trel));
    let data_ptr = (if (data_sz > 0) { data_off } else { 0 });
    let after_data = al_wrap((data_off + data_sz));
    let drel_ptr = (if (nd_rels > 0) { after_data } else { 0 });
    let after_drel = al_wrap((after_data + xa_obj_coff_reloc_tbl_sz(nd_rels)));
    let xdata_off = xa_obj_elf_align(after_drel, 4);
    let pad_xdata = al_wrap((xdata_off - after_drel));
    let xdata_ptr = (if (xdata_sz > 0) { xdata_off } else { 0 });
    let after_xdata = al_wrap((xdata_off + xdata_sz));
    let pdata_off = xa_obj_elf_align(after_xdata, 4);
    let pad_pdata = al_wrap((pdata_off - after_xdata));
    let pdata_ptr = (if (pdata_sz > 0) { pdata_off } else { 0 });
    let after_pdata = al_wrap((pdata_off + pdata_sz));
    let prel_ptr = (if (np_rels > 0) { after_pdata } else { 0 });
    let after_prel = al_wrap((after_pdata + xa_obj_coff_reloc_tbl_sz(np_rels)));
    let dw_lay_res = xa_obj_coff_layout_dw(dsecs, after_prel, None);
    let sym_ptr = head(dw_lay_res);
    let _ochk = if ((sym_ptr > 4294967295) || (str_sz > 4294967295) || (nsyms > 4294967295)) {
        panic!("{}", "xa-obj-coff-emit: COFF symbol/string table offset exceeds 32-bit limit")
    } else {
        true
    };
    let dw_lays = tail(dw_lay_res);
    let out_rev = {
        let __th_1 = None;
        let __th_2 = xa_obj_coff_push_fhdr(nsec, sym_ptr, nsyms, __th_1);
        let __th_3 = xa_obj_coff_push_shdr(".text", text_sz, text_ptr, trel_ptr, nt_rels, 1615855648, __th_2);
        let __th_4 = xa_obj_coff_push_shdr(".rdata", 0, 0, 0, 0, 1077936192, __th_3);
        let __th_5 = xa_obj_coff_push_shdr(".data", data_sz, data_ptr, drel_ptr, nd_rels, 3226468416, __th_4);
        let __th_6 = xa_obj_coff_push_shdr(".bss", bss_sz, 0, 0, 0, 3226468480, __th_5);
        let __th_7 = xa_obj_coff_push_shdr(".xdata", xdata_sz, xdata_ptr, 0, 0, 1076887616, __th_6);
        let __th_8 = xa_obj_coff_push_shdr(".pdata", pdata_sz, pdata_ptr, prel_ptr, np_rels, 1076887616, __th_7);
        let __th_9 = xa_obj_coff_push_dw_shdrs(dw_shnames, dw_lays, __th_8);
        let __th_10 = xa_obj_coff_push_payload_patched(text_payload, tpatch_m, __th_9);
        let __th_11 = xa_obj_coff_push_reloc_tbl(trelocs, nt_rels, __th_10);
        let __th_12 = xa_obj_elf_push_zeros(pad_data, __th_11);
        let __th_13 = xa_obj_coff_push_payload_patched(data_payload, dpatch_m, __th_12);
        let __th_14 = xa_obj_coff_push_reloc_tbl(drelocs, nd_rels, __th_13);
        let __th_15 = xa_obj_elf_push_zeros(pad_xdata, __th_14);
        let __th_16 = xa_obj_elf_push_bytes_list(xdata_bytes, __th_15);
        let __th_17 = xa_obj_elf_push_zeros(pad_pdata, __th_16);
        let __th_18 = xa_obj_elf_push_bytes_list(pdata_bytes, __th_17);
        let __th_19 = xa_obj_coff_push_reloc_tbl(prelocs, np_rels, __th_18);
        let __th_20 = xa_obj_coff_push_dw_bodies(dsecs, dw_lays, __th_19);
        let __th_21 = xa_obj_elf_push_bytes_list(sym_bytes, __th_20);
        let __th_22 = xa_obj_elf_push_u32(str_sz, __th_21);
        xa_obj_elf_push_bytes_list(reverse(str_rev), __th_22)
    };
    reverse(out_rev)
}

/// Emit a complete PE/COFF AMD64 .obj byte list from an x86-64 ObjBundle (with optional 16th unwind field).
pub fn xa_obj_coff_emit(bundle0: Val) -> Val {
    let b = xa_obj_prune_bss_bundle(bundle0);
    xa_obj_coff_emit_with_dsecs(b, xa_obj_leaf_coff_dsecs(b, None))
}

/// Win64-safe `xa_qs_chk` / `xa_qs_slow` / `xa_qs_fix` routines (forward IR): pure user-space x86-64 with
/// `lock cmpxchg` + `pause` spinwait, zero `gs:` TLS accesses, zero Linux syscalls, preserving RFLAGS and every
/// register. Both `xa_qs_chk` and `xa_qs_slow` open with `push rbp; mov rbp, rsp` (which leaves RFLAGS untouched)
/// so the SEH unwind collector emits exact `SET_FPREG` + `PUSH_NONVOL` records; `xa_qs_fix` is a frameless leaf.
pub fn xa_obj_coff_qs_routines_ir() -> Val {
    let pushfq = bytes_byte(156);
    let popfq = bytes_byte(157);
    let a0 = xa_asm(
        None,
        label("xa_qs_chk"),
        push(5),
        mov_rr(5, 4),
        ascii(pushfq),
        push(0),
        mov_rrip(0, "xa_qs_state"),
        test_rr(0, 0),
        jcc("e", ".Lxa_qs_call_slow"),
        label(".Lxa_qs_ret"),
        pop(0),
        ascii(popfq),
        pop(5),
        ret(),
        label(".Lxa_qs_call_slow"),
        call("xa_qs_slow"),
        jmp(".Lxa_qs_ret"),
        label("xa_qs_slow"),
        push(5),
        mov_rr(5, 4),
        push(3),
        push(6),
        push(7),
        push(1),
        push(2),
        push(8),
        push(9),
        push(10),
        push(11),
        lea_rip(3, "xa_qs_state"),
        label(".Lxa_qs_retry"),
        mov_rm(0, 3, 0),
        test_rr(0, 0),
        jcc("ne", ".Lxa_qs_out"),
        mov_ri(0, 0),
        mov_ri(1, 1),
        lock_cmpxchg_mr(3, 8, 1),
        jcc("ne", ".Lxa_qs_spin"),
        mov_rm(0, 3, 0),
        test_rr(0, 0),
        jcc("ne", ".Lxa_qs_unlock"),
        call("xa_qs_fix"),
        mov_ri(0, 1),
        mov_mr(3, 0, 0),
        label(".Lxa_qs_unlock"),
        mov_ri(0, 0),
        mov_mr(3, 8, 0),
        jmp(".Lxa_qs_out"),
        label(".Lxa_qs_spin"),
        pause(),
        jmp(".Lxa_qs_retry"),
        label(".Lxa_qs_out"),
        pop(11),
        pop(10),
        pop(9),
        pop(8),
        pop(2),
        pop(1),
        pop(7),
        pop(6),
        pop(3),
        pop(5),
        ret()
    );
    xa_qs_fix_ir(a0)
}

/// Emit Win64 `xa_init_program` plus lazy 8B/cell global-DAG static quote data (`xqp_all`, `.bss` `xa_qs_cells`)
/// and `xa_qs_chk`/`xa_qs_slow`/`xa_qs_fix`, returning `(modf init-ir qs-data)` (zero overhead when no static quotes).
pub fn xa_obj_coff_init_program_ir_qs(cmod: Val, top_fn: Val, tc_r15_p: Val) -> Val {
    let qmod0 = cons(None, cons(None, tail(tail(cmod))));
    let sq = if al_truthy(&(xa_cmod_sandbox_p(qmod0))) {
        None
    } else {
        xa_qs_static_quos(reverse(xa_cmod_xcmquos(qmod0)), None)
    };
    if sq.is_none() {
        let ipr = xa_obj_x64_init_program_ir_opts(cmod, top_fn, tc_r15_p);
        vec![head(ipr), tail(ipr), None]
    } else {
        let st0 = vec![
            qmod0,
            HashMap::new(),
            None,
            0,
            HashMap::new(),
            None,
            0,
            HashMap::new(),
            HashMap::new(),
            None,
            0
        ];
        let ir = xa_qs_images_loop(sq, None, st0);
        let st1 = al_at(ir, 1);
        let qmod1 = al_at(st1, 0);
        let ncells = al_at(st1, 10);
        let eager = xa_qs_eager_quos(reverse(xa_cmod_xcmquos(qmod1)), xa_qs_qid_set(sq, HashMap::new()), None);
        let ipr = xa_obj_x64_init_program_ir_for(qmod1, eager, top_fn, tc_r15_p);
        let packed = bytes_concat(reverse(al_at(st1, 9)));
        let qsd = xa_qs_data(al_at(ir, 0), al_at(st1, 5), reverse(al_at(st1, 2)), packed, ncells, qmod1);
        vec![head(ipr), xa_append_fast(tail(ipr), xa_obj_coff_qs_routines_ir()), qsd]
    }
}

/// Convert a section payload (binary string or list of byte ints) to a binary string.
// local
fn xa_obj_coff_as_str(payload: Val) -> Val {
    if stringp(payload) {
        payload
    } else {
        xa_dwc_bytes(reverse(payload))
    }
}

/// Map logical DWARF relocation target symbol to its COFF section symbol table index (sections 7..14 = syms 12..26).
// local
fn xa_obj_coff_dw_target_sym(k: Val) -> Val {
    if al_eq(k, sym("text")) {
        0
    } else if al_eq(k, sym("abbrev")) {
        12
    } else if al_eq(k, sym("info")) {
        14
    } else if al_eq(k, sym("line")) {
        16
    } else if al_eq(k, sym("ranges")) {
        18
    } else if al_eq(k, sym("frame")) {
        22
    } else if al_eq(k, sym("loc")) {
        24
    } else if al_eq(k, sym("str")) {
        26
    } else {
        panic!("{}", concat("xa-obj-coff-emit-dbg: unknown DWARF reloc target: ", k.to_string()));
    }
}

/// Convert DWARF relocs `(off ty tgt addend)` into `(coff-rels . patch-map)` using ADDR64 (1) and SECREL (11),
/// failing closed if a relocation type is unknown or its patched bytes fall outside `[0, sec-sz]`.
// local
fn xa_obj_coff_proc_dw_rels(rels: Val, sec_sz: Val, patch_m: Val, acc: Val) -> Val {
    if rels.is_none() {
        cons(reverse(acc), patch_m)
    } else {
        let r = head(rels);
        let off = nth(0, r);
        let ty = nth(1, r);
        let sidx = xa_obj_coff_dw_target_sym(nth(2, r));
        let add = nth(3, r);
        let w = (if (ty == 1) { 8 } else { (if (ty == 10) { 4 } else { panic!("{}", concat("xa-obj-coff-emit-dbg: unsupported DWARF reloc type: ", ty.to_string())) }) });
        let _bchk = if (numberp(off) && (off >= 0) && (off <= al_wrap((sec_sz - w)))) {
            true
        } else {
            panic!("{}", concat("xa-obj-coff-emit-dbg: DWARF reloc offset out of bounds: ", off.to_string()))
        };
        let rtype = (if (ty == 1) { 1 } else { 11 });
        let pm1 = if (ty == 1) {
            xa_obj_coff_patch_u64(patch_m, off, add)
        } else {
            xa_obj_coff_patch_u32(patch_m, off, add)
        };
        xa_obj_coff_proc_dw_rels(tail(rels), sec_sz, pm1, cons(vec![off, sidx, rtype], acc))
    }
}

/// Public entry point for validating and lowering DWARF relocations `(off ty tgt addend)` against section size `sec-sz`.
pub fn xa_obj_coff_dw_rels_check(rels: Val, sec_sz: Val) -> Val {
    xa_obj_coff_proc_dw_rels(rels, sec_sz, HashMap::new(), None)
}

/// Build all 8 DWARF 4 section records for Win64 COFF from assembled `.text`/`.data`, ObjBundle symbols, `-g` spec
/// and optional `extra` (`#(xdbg-tbl dctx funs ftypes)` for locals, statement lines, inlined frames and structs).
/// Returns a list of 8 records `(name payload patch-map relocs align-chars)` for `.debug_abbrev`..`.debug_str`.
// local
// !caps: (!fs-ro !try)
fn xa_obj_coff_build_dwarf(text_s: Val, data_s: Val, locals: Val, globals: Val, dbg: Val, extra: Val) -> Val {
    let bs = xa_dwo_m_bundle_syms(append(locals, globals), data_s, HashMap::new(), HashMap::new(), None);
    let lmap = al_at(bs, 0);
    let usrcs = nth(1, dbg);
    let rsrcs = nth(2, dbg);
    let sc = xa_dw_scan_sources(usrcs);
    let ctx = vec![
        lmap,
        al_at(bs, 1),
        xa_dw_lam_owners(al_at(bs, 2), HashMap::new()),
        al_at(sc, 0),
        al_at(sc, 1),
        xa_dw_scan_rt_sources(rsrcs, 1, HashMap::new(), None),
        al_wrap((rsrcs.len() + 1))
    ];
    let fs = xa_dw_fill_lines(
        xa_dw_fn_records(xa_dwc_isort(map_keys(lmap)), text_s.len(), ctx, None),
        al_at(sc, 2)
    );
    let ufs = xa_dw_filter_user(fs, true, None);
    let rfs = xa_dw_filter_user(fs, None, None);
    let disp = xa_dw_display(dbg);
    let ex = xa_dwo_build_extra(ufs, text_s, sc, extra, None, None, xa_dw_scan_structs(usrcs));
    let uss = head(ex);
    let uext = tail(ex);
    let loc_s = (if vecp(uext) { al_at(uext, 4) } else { "" });
    let l1 = xa_dwo_line(ufs, al_at(disp, 1), uss, 0);
    let l1b = xa_dwo_bytes(l1);
    let l2 = xa_dwo_line(rfs, append(al_at(disp, 3), vec!["<alien-runtime>"]), None, l1b.len());
    let line_s = concat(l1b, xa_dwo_bytes(l2));
    let rg1 = xa_dw_ranges(xa_dwo_rel_runs(ufs), None);
    let rg_s = concat(rg1, xa_dw_ranges(xa_dwo_rel_runs(rfs), None));
    let i1 = xa_dwo_cu_info(
        ufs,
        (if (al_at(disp, 1)).is_none() { "<unknown>" } else { head(al_at(disp, 1)) }),
        al_at(disp, 0),
        0,
        0,
        0,
        uext,
        xa_dw_strtab_new()
    );
    let i1b = al_at(i1, 0);
    let i2 = xa_dwo_cu_info(
        rfs,
        "<alien-runtime>",
        al_at(disp, 2),
        rg1.len(),
        l1b.len(),
        i1b.len(),
        None,
        al_at(i1, 1)
    );
    let info_s = concat(i1b, al_at(i2, 0));
    let str_s = xa_dw_strtab_bytes(al_at(i2, 1));
    let a1 = xa_dwo_aranges(xa_dw_runs(ufs, 0, None, None), 0, 0);
    let a1b = xa_dwo_bytes(a1);
    let a2 = xa_dwo_aranges(xa_dw_runs(rfs, 0, None, None), i1b.len(), a1b.len());
    let ar_s = concat(a1b, xa_dwo_bytes(a2));
    let fr = xa_dwc_debug_frame(text_s, 0, xa_dw_cfi_funcs(fs, 0, None), None);
    let fr_s = al_at(fr, 0);
    let ir = xa_obj_coff_proc_dw_rels(append(al_at(i1, 2), al_at(i2, 2)), info_s.len(), HashMap::new(), None);
    let lr = xa_obj_coff_proc_dw_rels(append(tail(l1), tail(l2)), line_s.len(), HashMap::new(), None);
    let ar = xa_obj_coff_proc_dw_rels(append(tail(a1), tail(a2)), ar_s.len(), HashMap::new(), None);
    let frr = xa_obj_coff_proc_dw_rels(xa_dwo_frame_rel(al_at(fr, 3), None), fr_s.len(), HashMap::new(), None);
    let c1 = 1108344896;
    let c8 = 1111490624;
    vec![
        vec![".debug_abbrev", xa_dw_abbrev(), HashMap::new(), None, c1],
        vec![".debug_info", info_s, tail(ir), head(ir), c1],
        vec![".debug_line", line_s, tail(lr), head(lr), c1],
        vec![".debug_ranges", rg_s, HashMap::new(), None, c1],
        vec![".debug_aranges", ar_s, tail(ar), head(ar), c1],
        vec![".debug_frame", fr_s, tail(frr), head(frr), c8],
        vec![".debug_loc", loc_s, HashMap::new(), None, c1],
        vec![".debug_str", str_s, HashMap::new(), None, c1]
    ]
}

/// Emit COFF section + aux symbol entries for DWARF sections `dsecs` from section number `secn`, returning
/// `(str-rev str-off acc shdr-names)` with inline names for <= 8 bytes or `"/<str-table-offset>"` for > 8 bytes.
// local
fn xa_obj_coff_push_dw_syms(dsecs: Val, secn: Val, str_rev: Val, str_off: Val, acc: Val, names_rev: Val) -> Val {
    if dsecs.is_none() {
        vec![str_rev, str_off, acc, reverse(names_rev)]
    } else {
        let ds = head(dsecs);
        let nm = nth(0, ds);
        let sz = (nth(1, ds)).len();
        let nr = xa_list_len(nth(3, ds));
        let shname = (if (nm.len() <= 8) { nm } else { concat("/", str_off.to_string()) });
        let _nchk = if (shname.len() <= 8) {
            true
        } else {
            panic!("{}", concat("xa-obj-coff-emit-dbg: COFF /offset section name exceeds 8 bytes: ", shname))
        };
        let sr = xa_obj_coff_push_sym(nm, 0, secn, 0, 3, 1, str_rev, str_off, acc);
        let sa = xa_obj_coff_push_aux_sec(sz, nr, secn, nth(0, sr));
        xa_obj_coff_push_dw_syms(tail(dsecs), al_wrap((secn + 1)), nth(1, sr), nth(2, sr), sa, cons(shname, names_rev))
    }
}

/// Compute `(file-off raw-ptr rel-ptr nrels pad)` layout tuples for DWARF sections `dsecs` starting at `pos`.
// local
fn xa_obj_coff_layout_dw(dsecs: Val, pos: Val, acc: Val) -> Val {
    if dsecs.is_none() {
        cons(pos, reverse(acc))
    } else {
        let ds = head(dsecs);
        let sz = (nth(1, ds)).len();
        let nr = xa_list_len(nth(3, ds));
        let al = (if (nth(4, ds) == 1111490624) { 8 } else { 4 });
        let off = xa_obj_elf_align(pos, al);
        let pad = al_wrap((off - pos));
        let rptr = (if (sz > 0) { off } else { 0 });
        let after_d = al_wrap((off + sz));
        let rel_ptr = (if (nr > 0) { after_d } else { 0 });
        let rel_sz = xa_obj_coff_reloc_tbl_sz(nr);
        xa_obj_coff_layout_dw(tail(dsecs), al_wrap((after_d + rel_sz)), cons(vec![sz, rptr, rel_ptr, nr, pad, nth(4, ds)], acc))
    }
}

/// Push 40-byte COFF section headers for DWARF sections using their `/offset` string-table names.
// local
fn xa_obj_coff_push_dw_shdrs(names: Val, lays: Val, acc: Val) -> Val {
    if names.is_none() {
        acc
    } else {
        let l = head(lays);
        xa_obj_coff_push_dw_shdrs(tail(names), tail(lays), xa_obj_coff_push_shdr(head(names), nth(0, l), nth(1, l), nth(2, l), nth(3, l), nth(5, l), acc))
    }
}

/// Push raw payloads (with inline reloc patches) and relocation tables for DWARF sections `dsecs`.
// local
fn xa_obj_coff_push_dw_bodies(dsecs: Val, lays: Val, acc: Val) -> Val {
    if dsecs.is_none() {
        acc
    } else {
        let ds = head(dsecs);
        let l = head(lays);
        let __th_1 = acc;
        let __th_2 = xa_obj_elf_push_zeros(nth(4, l), __th_1);
        let __th_3 = xa_obj_coff_push_payload_patched(nth(1, ds), nth(2, ds), __th_2);
        let __th_4 = xa_obj_coff_push_reloc_tbl(nth(3, ds), nth(3, l), __th_3);
        xa_obj_coff_push_dw_bodies(tail(dsecs), tail(lays), __th_4)
    }
}

/// Emit a PE/COFF AMD64 .obj byte list with DWARF 4 debug sections (`.debug_abbrev`..`.debug_str`) and 0-byte
/// `.text`/`.data`/`.bss`/`.xdata`/`.pdata` section drift vs `xa-obj-coff-emit`.
// !caps: (!fs-ro !try)
pub fn xa_obj_coff_emit_dbg(bundle0: Val, dbg: Val, extra: Val) -> Val {
    let bundle = xa_obj_prune_bss_bundle(bundle0);
    let dsecs = xa_obj_coff_build_dwarf(xa_obj_coff_as_str(xa_obj_b_text(bundle)), xa_obj_coff_as_str(xa_obj_b_data(bundle)), xa_obj_b_locals(bundle), xa_obj_b_globals(bundle), dbg, extra);
    xa_obj_coff_emit_with_dsecs(bundle, xa_obj_leaf_coff_dsecs(bundle, dsecs))
}

/// True when any FFI parameter descriptor in `params` has C type `"f64"`.
pub fn xa_be_leaf_has_f64_p(params: Val) -> Val {
    if params.is_none() {
        None
    } else if (xa_be_x64_param_fty(head(params)) == "f64") {
        true
    } else {
        xa_be_leaf_has_f64_p(tail(params))
    }
}

/// Count GPR (integer/pointer/bool) and FPR (`f64`) parameters in `params`, returning `(ngpr . nfpr)`.
pub fn xa_be_leaf_count_regs(params: Val, ng: Val, nf: Val) -> Val {
    if params.is_none() {
        cons(ng, nf)
    } else if (xa_be_x64_param_fty(head(params)) == "f64") {
        xa_be_leaf_count_regs(tail(params), ng, al_wrap((nf + 1)))
    } else {
        xa_be_leaf_count_regs(tail(params), al_wrap((ng + 1)), nf)
    }
}

/// True when AIR operand `o` is `(var name)`.
pub fn xa_be_leaf_op_var_p(o: Val) -> Val {
    (pairp(o) && (al_eq(head(o), sym("var")) && (pairp(tail(o)) && stringp(nth(1, o)))))
}

/// True when AIR operand `o` is `(imm-i v)`.
pub fn xa_be_leaf_op_immi_p(o: Val, v: Val) -> Val {
    (pairp(o) && (al_eq(head(o), sym("imm-i")) && (nth(1, o) == v)))
}

/// True when AIR operand `o` is `(imm-type ty)`.
pub fn xa_be_leaf_op_ty_p(o: Val, ty: Val) -> Val {
    (pairp(o) && (al_eq(head(o), sym("imm-type")) && ((nth(1, o)).to_string() == ty)))
}

/// SysV x86-64 volatile-only RA target for compiling register-only leaf clones (zero callee-saved registers).
pub fn xa_be_x64_leaf_ra_tgt_sysv() -> Val {
    xa_air_ra_mk_target(
        "x86-64",
        None,
        None,
        vec!["rax", "rcx", "rdx", "rsi", "rdi", "r8", "r9", "r10"],
        vec![
            "xmm0",
            "xmm1",
            "xmm2",
            "xmm3",
            "xmm4",
            "xmm5",
            "xmm6",
            "xmm7",
            "xmm8",
            "xmm9",
            "xmm10",
            "xmm11",
            "xmm12",
            "xmm13",
            "xmm14"
        ],
        None,
        vec!["rbx", "rbp", "rsp", "r12", "r13", "r14", "r15"],
        vec!["r11", "xmm15"],
        8,
        vec!["rdi", "rsi", "rdx", "rcx", "r8", "r9"],
        vec!["rax", "rdx", "rcx", "r8"]
    )
}

/// Win64 x86-64 volatile-only RA target for compiling register-only leaf clones (zero rdi/rsi/rbx/rbp/r12..r15/xmm6..15).
pub fn xa_be_x64_leaf_ra_tgt_win64() -> Val {
    xa_air_ra_mk_target(
        "x86-64",
        None,
        None,
        vec!["rax", "rcx", "rdx", "r8", "r9", "r10"],
        vec!["xmm0", "xmm1", "xmm2", "xmm3", "xmm4", "xmm5"],
        None,
        vec!["rbx", "rbp", "rsp", "rsi", "rdi", "r12", "r13", "r14", "r15"],
        vec!["r11"],
        8,
        vec!["rcx", "rdx", "r8", "r9"],
        vec!["rax", "rdx", "rcx", "r8"]
    )
}

/// Check an x86-64 export-c signature against target ABI limits: Win64 <= 4 positional args, SysV <= 6 GPR + <= 8 XMM.
pub fn xa_be_x64_leaf_sig_ok_td_p(params: Val, ret_ty: Val, win64_p: Val, gi: Val, fi: Val) -> Val {
    if params.is_none() {
        xa_be_x64_leaf_in_p(ret_ty, vec!["i64", "int", "bool", "void", "f64"])
    } else {
        let fty = xa_be_x64_param_fty(head(params));
        if (fty == "f64") {
            if al_truthy(&((if al_truthy(&(win64_p)) { (al_wrap((gi + fi)) < 4) } else { (fi < 8) }))) {
                xa_be_x64_leaf_sig_ok_td_p(tail(params), ret_ty, win64_p, gi, al_wrap((fi + 1)))
            } else {
                None
            }
        } else if (al_truthy(&(xa_be_x64_leaf_int_fty_p(fty))) || (fty == "bool")) {
            if al_truthy(&((if al_truthy(&(win64_p)) { (al_wrap((gi + fi)) < 4) } else { (gi < 6) }))) {
                xa_be_x64_leaf_sig_ok_td_p(tail(params), ret_ty, win64_p, al_wrap((gi + 1)), fi)
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Return the argument GPRs holding tagged fixnums after leaf-entry packing and tagging (skipping `f64` params).
pub fn xa_be_x64_leaf_fix_regs_td(params: Val, regs: Val, gi: Val, acc: Val) -> Val {
    if params.is_none() {
        acc
    } else {
        let fty = xa_be_x64_param_fty(head(params));
        if (fty == "f64") {
            xa_be_x64_leaf_fix_regs_td(tail(params), regs, gi, acc)
        } else if al_truthy(&(xa_be_x64_leaf_int_fty_p(fty))) {
            xa_be_x64_leaf_fix_regs_td(tail(params), regs, al_wrap((gi + 1)), cons(nth(gi, regs), acc))
        } else {
            xa_be_x64_leaf_fix_regs_td(tail(params), regs, al_wrap((gi + 1)), acc)
        }
    }
}

/// Count `i64`/`int` parameters in `params` for 61-bit range-check bias amortization.
pub fn xa_be_x64_leaf_cnt_i64(params: Val, n: Val) -> Val {
    if params.is_none() {
        n
    } else {
        let fty = xa_be_x64_param_fty(head(params));
        xa_be_x64_leaf_cnt_i64(tail(params), (if ((fty == "i64") || (fty == "int")) { al_wrap((n + 1)) } else { n }))
    }
}

/// Range-check integer/pointer arguments into `r11` without modifying any C argument GPR or XMM register.
/// On Win64, slot `pos` is in `(rcx rdx r8 r9)`; on SysV, integer slot `gi` is in `(rdi rsi rdx rcx r8 r9)`.
pub fn xa_be_x64_leaf_chk_loop_td(params: Val, pos: Val, gi: Val, win64_p: Val, use_bias: Val, acc: Val) -> Val {
    if params.is_none() {
        acc
    } else {
        let fty = xa_be_x64_param_fty(head(params));
        if (fty == "f64") {
            xa_be_x64_leaf_chk_loop_td(tail(params), al_wrap((pos + 1)), gi, win64_p, use_bias, acc)
        } else {
            let reg = if al_truthy(&(win64_p)) {
                nth(pos, vec![1, 2, 8, 9])
            } else {
                nth(gi, vec![7, 6, 2, 1, 8, 9])
            };
            if (al_truthy(&(use_bias)) && ((fty == "i64") || (fty == "int"))) {
                let __th_1 = acc;
                let __th_2 = cons(vec![148, 0, reg, 10, 0, 0], __th_1);
                let __th_3 = cons(vec![35, 0, 61], __th_2);
                let __th_4 = cons(vec![25, 11, 0], __th_3);
                xa_be_x64_leaf_chk_loop_td(tail(params), al_wrap((pos + 1)), al_wrap((gi + 1)), win64_p, use_bias, __th_4)
            } else if ((fty == "i64") || (fty == "int")) {
                let __th_1 = acc;
                let __th_2 = cons(vec![1, 0, reg], __th_1);
                let __th_3 = cons(vec![34, 0, 3], __th_2);
                let __th_4 = cons(vec![36, 0, 3], __th_3);
                let __th_5 = cons(vec![27, 0, reg], __th_4);
                let __th_6 = cons(vec![25, 11, 0], __th_5);
                xa_be_x64_leaf_chk_loop_td(tail(params), al_wrap((pos + 1)), al_wrap((gi + 1)), win64_p, use_bias, __th_6)
            } else if ((fty == "u64") || (fty == "c-ptr") || (fty == "leaf-ptr56")) {
                let __th_1 = acc;
                let __th_2 = cons(vec![1, 0, reg], __th_1);
                let __th_3 = cons(vec![35, 0, (if (fty == "leaf-ptr56") { 56 } else { 60 })], __th_2);
                let __th_4 = cons(vec![25, 11, 0], __th_3);
                xa_be_x64_leaf_chk_loop_td(tail(params), al_wrap((pos + 1)), al_wrap((gi + 1)), win64_p, use_bias, __th_4)
            } else {
                xa_be_x64_leaf_chk_loop_td(tail(params), al_wrap((pos + 1)), al_wrap((gi + 1)), win64_p, use_bias, acc)
            }
        }
    }
}

/// Count total non-f64 (GPR) parameters in `params`.
// local
fn xa_be_x64_leaf_cnt_gpr(params: Val, n: Val) -> Val {
    if params.is_none() {
        n
    } else {
        xa_be_x64_leaf_cnt_gpr(tail(params), (if (xa_be_x64_param_fty(head(params)) == "f64") { n } else { al_wrap((n + 1)) }))
    }
}

/// Fast SysV path for 2..5 GPR params with >=2 `i64`/`int` args: accumulate `(arg + 2^60)` via OR into `rax`
/// (using unused volatile `r9`) and perform ONE `shr rax, 61; or r11, rax` instead of N serial shifts.
// local
fn xa_be_x64_leaf_chk_i64_or_loop(params: Val, gi: Val, seen_i64: Val, acc: Val) -> Val {
    if params.is_none() {
        if al_truthy(&(seen_i64)) {
            cons(vec![25, 11, 0], cons(vec![35, 0, 61], acc))
        } else {
            acc
        }
    } else {
        let fty = xa_be_x64_param_fty(head(params));
        if (fty == "f64") {
            xa_be_x64_leaf_chk_i64_or_loop(tail(params), gi, seen_i64, acc)
        } else {
            let reg = nth(gi, vec![7, 6, 2, 1, 8, 9]);
            if ((fty == "i64") || (fty == "int")) {
                let a1 = if al_truthy(&(seen_i64)) {
                    cons(vec![25, 0, 9], cons(vec![148, 9, reg, 10, 0, 0], acc))
                } else {
                    cons(vec![148, 0, reg, 10, 0, 0], acc)
                };
                xa_be_x64_leaf_chk_i64_or_loop(tail(params), al_wrap((gi + 1)), true, a1)
            } else if ((fty == "u64") || (fty == "c-ptr") || (fty == "leaf-ptr56")) {
                let a1 = cons(
                    vec![25, 11, 9],
                    cons(vec![35, 9, (if (fty == "leaf-ptr56") { 56 } else { 60 })], cons(vec![1, 9, reg], acc))
                );
                xa_be_x64_leaf_chk_i64_or_loop(tail(params), al_wrap((gi + 1)), seen_i64, a1)
            } else {
                xa_be_x64_leaf_chk_i64_or_loop(tail(params), al_wrap((gi + 1)), seen_i64, acc)
            }
        }
    }
}

/// Emit non-negative fast-filter `((a0 | a1 | ...) >>> 60)` OR'd into `r11` (leaves `rax` = top nibble, `r11` = guard | top nibble).
// local
fn xa_be_x64_leaf_chk_nn_loop(params: Val, gi: Val, seen: Val, acc: Val) -> Val {
    if params.is_none() {
        if al_truthy(&(seen)) {
            cons(vec![25, 11, 0], cons(vec![35, 0, 60], acc))
        } else {
            acc
        }
    } else {
        let fty = xa_be_x64_param_fty(head(params));
        if (fty == "f64") {
            xa_be_x64_leaf_chk_nn_loop(tail(params), gi, seen, acc)
        } else {
            let reg = nth(gi, vec![7, 6, 2, 1, 8, 9]);
            let a1 = (if al_truthy(&(seen)) { cons(vec![25, 0, reg], acc) } else { cons(vec![1, 0, reg], acc) });
            xa_be_x64_leaf_chk_nn_loop(tail(params), al_wrap((gi + 1)), true, a1)
        }
    }
}

/// Emit fast non-negative 60-bit filter `(a0 | a1 | ...) >>> 60` into `rax` and OR into `r11` onto `acc`.
pub fn xa_be_x64_leaf_chk_nn_args(params: Val, acc: Val) -> Val {
    xa_be_x64_leaf_chk_nn_loop(params, 0, None, acc)
}

/// Emit `(a0 | a1 | ...) >>> 60` into `rax` (sets ZF iff all integer params are in `[0, 2^60-1]`).
pub fn xa_be_x64_leaf_nn_test_rax(params: Val, gi: Val, seen: Val, acc: Val) -> Val {
    if params.is_none() {
        if al_truthy(&(seen)) {
            cons(vec![35, 0, 60], acc)
        } else {
            acc
        }
    } else {
        let fty = xa_be_x64_param_fty(head(params));
        if (fty == "f64") {
            xa_be_x64_leaf_nn_test_rax(tail(params), gi, seen, acc)
        } else {
            let reg = nth(gi, vec![7, 6, 2, 1, 8, 9]);
            let a1 = (if al_truthy(&(seen)) { cons(vec![25, 0, reg], acc) } else { cons(vec![1, 0, reg], acc) });
            xa_be_x64_leaf_nn_test_rax(tail(params), al_wrap((gi + 1)), true, a1)
        }
    }
}

/// Emit target-aware 61-bit range checks for all integer/pointer params onto reversed accumulator `acc`.
pub fn xa_be_x64_leaf_chk_args_td(params: Val, win64_p: Val, acc: Val) -> Val {
    let ni64 = xa_be_x64_leaf_cnt_i64(params, 0);
    let use_bias = (ni64 >= 2);
    let a0 = (if al_truthy(&(use_bias)) { cons(vec![4, 10, 1152921504606846976], acc) } else { acc });
    if (al_truthy(&(use_bias)) && (!al_truthy(&(win64_p))) && (xa_be_x64_leaf_cnt_gpr(params, 0) <= 5)) {
        xa_be_x64_leaf_chk_i64_or_loop(params, 0, None, a0)
    } else {
        xa_be_x64_leaf_chk_loop_td(params, 0, 0, win64_p, use_bias, a0)
    }
}

/// Pack Win64 positional arguments (`pos -> gi` for GPRs, `pos -> fi` for XMMs; always `gi <= pos` and `fi <= pos` so
/// ascending order is cycle-free) and tag integer/bool scalars in place for both SysV and Win64 leaf entries.
pub fn xa_be_x64_leaf_tag_args_td(params: Val, pos: Val, gi: Val, fi: Val, win64_p: Val, acc: Val) -> Val {
    if params.is_none() {
        acc
    } else {
        let fty = xa_be_x64_param_fty(head(params));
        if (fty == "f64") {
            let a1 = (if (al_truthy(&(win64_p)) && (!(fi == pos))) { cons(vec![94, fi, pos], acc) } else { acc });
            xa_be_x64_leaf_tag_args_td(tail(params), al_wrap((pos + 1)), gi, al_wrap((fi + 1)), win64_p, a1)
        } else {
            let src = if al_truthy(&(win64_p)) {
                nth(pos, vec![1, 2, 8, 9])
            } else {
                nth(gi, vec![7, 6, 2, 1, 8, 9])
            };
            let reg = (if al_truthy(&(win64_p)) { nth(gi, vec![1, 2, 8, 9]) } else { src });
            let a0 = (if (!(reg == src)) { cons(vec![1, reg, src], acc) } else { acc });
            let a1 = (if ((fty == "i64") ||
                (fty == "int") ||
                (fty == "u64") ||
                (fty == "c-ptr") ||
                (fty == "leaf-ptr56")) { cons(vec![34, reg, 3], a0) } else { (if (fty == "leaf-raw64") { a0 } else { (if (fty == "leaf-rawbool") { {
                let __th_1 = a0;
                let __th_2 = cons(vec![141, reg], __th_1);
                let __th_3 = cons(vec![28, reg, reg], __th_2);
                let __th_4 = cons(vec![140, "ne", reg], __th_3);
                cons(vec![141, reg], __th_4)
            } } else { (if (fty == "i32") { cons(vec![34, reg, 3], cons(vec![145, 32, reg, reg], a0)) } else { (if (fty == "u32") { cons(vec![34, reg, 3], cons(vec![56, reg, reg], a0)) } else { (if (fty == "bool") { {
                let __th_1 = a0;
                let __th_2 = cons(vec![141, reg], __th_1);
                let __th_3 = cons(vec![28, reg, reg], __th_2);
                let __th_4 = cons(vec![4, 11, 7], __th_3);
                let __th_5 = cons(vec![16, 10, "rt_val_t"], __th_4);
                let __th_6 = cons(vec![76, "ne", 11, 10], __th_5);
                cons(vec![1, reg, 11], __th_6)
            } } else { panic!("{}", concat("xa-be-x64-leaf-tag-args-td: unsupported type: ", fty)) }) }) }) }) }) });
            xa_be_x64_leaf_tag_args_td(tail(params), al_wrap((pos + 1)), al_wrap((gi + 1)), fi, win64_p, a1)
        }
    }
}

/// Emit a target-aware x86-64 `--lib` leaf-entry trampoline (Linux SysV, Android `tc-r15`, or Win64 COFF) in the
/// three-symbol layout: frameless `c-sym`, then `xa_lf_fast_<c-sym>` and `xa_lf_slow_<c-sym>` (local non-dot labels;
/// on Win64 `xa-obj-x64-collect-unwind` gives the framed slow path exact `.pdata`/`.xdata`).
/// The SysV v2 slow arm (`gs:` or `tc-r15`) already clears ffi-last-err with balanced rt_lib_err_active accounting.
/// Representation tags (nil for the int-only paths) pick each argument's entry check and packing.
pub fn xa_be_x64_leaf_emit_tramp_td(c_sym: Val, alien_fn: Val, params: Val, ret_ty: Val, on_err: Val, clone: Val, td: Val) -> Val {
    xa_be_x64_leaf_emit_tramp_tags(c_sym, alien_fn, params, ret_ty, on_err, clone, td, None)
}

/// Tag-aware x86-64 `--lib` leaf-entry trampoline (see `xa-be-x64-leaf-emit-tramp-td`).
pub fn xa_be_x64_leaf_emit_tramp_tags(c_sym: Val, alien_fn: Val, params: Val, ret_ty: Val, on_err: Val, clone: Val, td: Val, tags: Val) -> Val {
    let eps = xa_be_leaf_entry_params(params, tags);
    let win64_p = (if (!td.is_none()) { xa_tgt_win64_abi_p(td) } else { None });
    let tc_r15_p = (if (!td.is_none()) { xa_tgt_tc_r15_p(td) } else { None });
    let l_slow = xa_be_leaf_slow_lbl(c_sym);
    let slow0 = if al_truthy(&(win64_p)) {
        xa_be_x64_emit_export_c_tramp_win64_err(c_sym, alien_fn, params, ret_ty, on_err)
    } else {
        xa_be_x64_emit_export_c_tramp_sysv_v2_err(c_sym, alien_fn, params, ret_ty, tc_r15_p, on_err)
    };
    let g0 = {
        let __th_1 = vec![vec![0, c_sym]];
        let __th_2 = cons(vec![16, 11, "rt_lib_init_state"], __th_1);
        let __th_3 = cons(vec![33, 11, 1], __th_2);
        let __th_4 = cons(vec![16, 10, "rt_lib_err_active"], __th_3);
        let __th_5 = cons(vec![25, 11, 10], __th_4);
        let __th_6 = cons(vec![16, 10, "rt_lib_init_errbuf"], __th_5);
        let __th_7 = cons(vec![31, 10, 255], __th_6);
        cons(vec![25, 11, 10], __th_7)
    };
    let g1 = cons(vec![5, "ne", l_slow], xa_be_x64_leaf_chk_args_td(eps, win64_p, g0));
    let g2 = xa_be_x64_leaf_tag_args_td(eps, 0, 0, 0, win64_p, g1);
    if (head(slow0) == vec![0, c_sym]) {
        xa_rev_prepend(
            g2,
            cons(vec![0, xa_be_leaf_fast_lbl(c_sym)], xa_append_fast(clone, cons(vec![0, l_slow], tail(slow0))))
        )
    } else {
        panic!("{}", concat("xa-be-x64-leaf-emit-tramp-td: general trampoline must start at its C symbol: ", c_sym));
    }
}

/// Build the verified register-only leaf body clone of export d (target label flbl) from idx for td as
/// `(clone . tags)` (tags nil for the int-only paths, the representation tags of a unified AIR-L clone otherwise), or
/// nil. Unified clones holding a `(trap "leaf_bail")` decline here: lowering it needs the explicit internal clone
/// context of the framed Tier-2 codegen (Section 3.5), never the `no-tc` attribute alone.
pub fn xa_be_x64_leaf_clone_try_tags(d: Val, flbl: Val, idx: Val, td: Val) -> Val {
    let params = xa_ffi_exp_params(d);
    let ret_ty = xa_ffi_exp_ret(d).to_string();
    let c_sym = xa_ffi_exp_c_sym(d);
    let win64_p = (if (!td.is_none()) { xa_tgt_win64_abi_p(td) } else { None });
    let hit = idx.get(flbl);
    let has_f64 = (if (ret_ty == "f64") { true } else { xa_be_leaf_has_f64_p(params) });
    let name_ok = if pairp(hit) {
        if al_truthy(&(xa_be_x64_leaf_sig_ok_td_p(params, ret_ty, win64_p, 0, 0))) {
            (string_downcase(xa_air_fn_name(head(hit)).to_string()) == string_downcase(xa_ffi_exp_alien_fn(d).to_string()))
        } else {
            None
        }
    } else {
        None
    };
    if (!al_truthy(&(name_ok))) {
        None
    } else if al_truthy(&(has_f64)) {
        let u = xa_be_leaf_unbox_air_tags(head(hit), params, ret_ty);
        let cl = if (u.is_none() || al_truthy(&(xa_be_leaf_fn_has_bail_p(head(u))))) {
            None
        } else {
            xa_be_x64_leaf_compile_clone_tags(head(u), flbl, c_sym, params, tail(u), win64_p, td)
        };
        if cl.is_none() {
            None
        } else {
            cons(cl, tail(u))
        }
    } else if (al_truthy(&(win64_p)) && al_truthy(&(xa_be_x64_leaf_air_ok_p(head(hit), params, ret_ty)))) {
        let cl = xa_be_x64_leaf_compile_clone(head(hit), flbl, c_sym, params, ret_ty, win64_p, td);
        if cl.is_none() {
            None
        } else {
            cons(cl, None)
        }
    } else if ((!al_truthy(&(win64_p))) && al_truthy(&(xa_be_x64_leaf_air_ok_p(head(hit), params, ret_ty)))) {
        let cl = xa_be_x64_leaf_clone_ir_opts(
            tail(hit),
            flbl,
            concat(".Lleaf_", c_sym),
            concat(".Llf_", concat(c_sym, "_")),
            xa_be_x64_leaf_fix_regs(params, 0, None),
            ret_ty,
            None
        );
        if cl.is_none() {
            None
        } else {
            cons(cl, None)
        }
    } else {
        None
    }
}

/// Legacy clone entry (shared freestanding trampolines pack arguments without representation tags): a unified clone
/// is returned only when every tag packs identically there.
pub fn xa_be_x64_leaf_clone_try(d: Val, flbl: Val, idx: Val, td: Val) -> Val {
    let r = xa_be_x64_leaf_clone_try_tags(d, flbl, idx, td);
    if (pairp(r) && al_truthy(&(xa_be_leaf_legacy_tags_p(tail(r))))) {
        head(r)
    } else {
        None
    }
}

/// Build the leaf-entry trampoline of export d (target label flbl) from idx for target td, or nil when proofs decline.
/// Every eligible `--lib` export (int-only, f64, mixed, c-ptr, u64, bool) goes through the unified AIR-L pipeline and
/// the three-symbol layout; there is no separate int-only path.
pub fn xa_be_x64_leaf_tramp_try(d: Val, flbl: Val, idx: Val, td: Val) -> Val {
    let u = xa_be_x64_leaf_u_try(d, flbl, idx, td);
    if u.is_none() {
        None
    } else {
        xa_be_x64_leaf_emit_tramp3(
            xa_ffi_exp_c_sym(d),
            flbl,
            xa_ffi_exp_params(d),
            xa_ffi_exp_ret(d).to_string(),
            xa_ffi_exp_on_error(d),
            u,
            td,
            u[4]
        )
    }
}

/// Compile a unified AIR-L clone with MIR `ret-conv = nil` (the converted value is already in rax/xmm0) and the
/// tagged-argument registers taken from the representation tags.
pub fn xa_be_x64_leaf_compile_clone_tags(lfn: Val, flbl: Val, c_sym: Val, params: Val, tags: Val, win64_p: Val, td: Val) -> Val {
    let ra_tgt = if al_truthy(&(win64_p)) {
        xa_be_x64_leaf_ra_tgt_win64()
    } else {
        xa_be_x64_leaf_ra_tgt_sysv()
    };
    let fm = map_put(HashMap::new(), xa_air_fn_name(lfn), vec![flbl, ""]);
    let cr = xa_be_x64_compile_fn_ra_sv_td_nhr(
        lfn,
        fm,
        HashMap::new(),
        xa_cmod_new(),
        None,
        true,
        ra_tgt,
        HashMap::new(),
        td,
        None,
        None
    );
    if (al_truthy(&(xa_air_err_p(cr))) || (!((xa_cmod_xcmdata(nth(1, tail(cr)))).is_none()))) {
        None
    } else {
        xa_be_x64_leaf_clone_ir_opts(
            nth(0, tail(cr)),
            flbl,
            concat(".Lleaf_", c_sym),
            concat(".Llf_", concat(c_sym, "_")),
            xa_be_x64_leaf_fix_regs_tags(xa_be_leaf_entry_params(params, tags), (if al_truthy(&(win64_p)) { vec![1, 2, 8, 9] } else { vec![7, 6, 2, 1, 8, 9] }), 0, None),
            xa_be_leaf_clone_ret_ty(lfn),
            win64_p
        )
    }
}

/// Argument GPRs holding tagged fixnums after tag-aware entry packing (skipping `f64` params).
pub fn xa_be_x64_leaf_fix_regs_tags(eps: Val, regs: Val, gi: Val, acc: Val) -> Val {
    if eps.is_none() {
        acc
    } else {
        let fty = xa_be_x64_param_fty(head(eps));
        if (fty == "f64") {
            xa_be_x64_leaf_fix_regs_tags(tail(eps), regs, gi, acc)
        } else if al_truthy(&(xa_be_leaf_tagged_fty_p(fty))) {
            xa_be_x64_leaf_fix_regs_tags(tail(eps), regs, al_wrap((gi + 1)), cons(nth(gi, regs), acc))
        } else {
            xa_be_x64_leaf_fix_regs_tags(tail(eps), regs, al_wrap((gi + 1)), acc)
        }
    }
}

/// True when x86-64 MIR instruction `ins` unconditionally defines GPR `r` without reading `r` first.
pub fn xa_be_x64_leaf_pure_def_p(ins: Val, r: Val) -> Val {
    let op = head(ins);
    if (op == 145) {
        ((nth(2, ins) == r) && (!(nth(3, ins) == r)))
    } else if (!(nth(1, ins) == r)) {
        None
    } else if al_truthy(&(xa_be_x64_leaf_in_p(op, vec![4, 16, 80]))) {
        true
    } else if al_truthy(&(xa_be_x64_leaf_in_p(op, vec![1, 2, 14, 38, 56, 77, 135, 143, 245]))) {
        (!(nth(2, ins) == r))
    } else if al_truthy(&(xa_be_x64_leaf_in_p(op, vec![40, 42, 44, 120, 148, 187, 246, 247]))) {
        ((!(nth(2, ins) == r)) && (!(nth(3, ins) == r)))
    } else if al_truthy(&(xa_be_x64_leaf_in_p(op, vec![27, 163]))) {
        (nth(2, ins) == r)
    } else {
        None
    }
}

/// Tail-recursive worklist walk proving GPR `r` is never read before being defined on any path in `wl`.
pub fn xa_be_x64_leaf_r11_dead_wl(wl: Val, r: Val, tails: Val, seen: Val) -> Val {
    if wl.is_none() {
        true
    } else {
        let xs = head(wl);
        let rest = tail(wl);
        if xs.is_none() {
            xa_be_x64_leaf_r11_dead_wl(rest, r, tails, seen)
        } else if (!pairp(head(xs))) {
            None
        } else if (head(head(xs)) == 21) {
            if al_truthy(&(xa_be_x64_leaf_in_p(r, vec![0, 1, 2, 8]))) {
                None
            } else {
                xa_be_x64_leaf_r11_dead_wl(rest, r, tails, seen)
            }
        } else if (head(head(xs)) == 0) {
            let l = nth(1, head(xs));
            if seen.contains_key(l) {
                xa_be_x64_leaf_r11_dead_wl(rest, r, tails, seen)
            } else {
                xa_be_x64_leaf_r11_dead_wl(cons(tail(xs), rest), r, tails, map_put(seen, l, true))
            }
        } else if al_truthy(&(xa_be_x64_leaf_in_p(head(head(xs)), vec![7, 8]))) {
            let tgt = nth(1, head(xs));
            if seen.contains_key(tgt) {
                xa_be_x64_leaf_r11_dead_wl(rest, r, tails, seen)
            } else if tails.contains_key(tgt) {
                xa_be_x64_leaf_r11_dead_wl(cons(tails.get(tgt), rest), r, tails, map_put(seen, tgt, true))
            } else {
                None
            }
        } else if al_truthy(&(xa_be_x64_leaf_in_p(head(head(xs)), vec![5, 6]))) {
            let tgt = nth(2, head(xs));
            if seen.contains_key(tgt) {
                xa_be_x64_leaf_r11_dead_wl(cons(tail(xs), rest), r, tails, seen)
            } else if tails.contains_key(tgt) {
                xa_be_x64_leaf_r11_dead_wl(cons(tail(xs), cons(tails.get(tgt), rest)), r, tails, map_put(seen, tgt, true))
            } else {
                None
            }
        } else if al_truthy(&(xa_be_x64_leaf_pure_def_p(head(xs), r))) {
            xa_be_x64_leaf_r11_dead_wl(rest, r, tails, seen)
        } else if al_truthy(&(xa_be_x64_leaf_reads_reg_p(head(xs), r))) {
            None
        } else {
            xa_be_x64_leaf_r11_dead_wl(cons(tail(xs), rest), r, tails, seen)
        }
    }
}

/// Prove GPR `r` (specifically `r11` after a dropped entry stack guard) is never read before being defined on any path.
pub fn xa_be_x64_leaf_r11_dead_p(xs: Val, r: Val, tails: Val, seen: Val) -> Val {
    xa_be_x64_leaf_r11_dead_wl(vec![xs], r, tails, seen)
}

/// Compile an unboxed, untagged, or Win64-volatile AIR-L leaf candidate `lfn` into x86-64 MIR and verify/clone it; nil on reject.
/// When `untag-p` is true, parameter registers hold raw untagged `i64` values, so `fixr` MUST be `nil` (never strip user `test r, 7`).
pub fn xa_be_x64_leaf_compile_clone_opts(lfn: Val, flbl: Val, c_sym: Val, params: Val, ret_ty: Val, win64_p: Val, td: Val, untag_p: Val) -> Val {
    let ra_tgt = if al_truthy(&(win64_p)) {
        xa_be_x64_leaf_ra_tgt_win64()
    } else {
        xa_be_x64_leaf_ra_tgt_sysv()
    };
    let fm = map_put(HashMap::new(), xa_air_fn_name(lfn), vec![flbl, ""]);
    let cr = xa_be_x64_compile_fn_ra_sv_td_nhr(
        lfn,
        fm,
        HashMap::new(),
        xa_cmod_new(),
        None,
        true,
        ra_tgt,
        HashMap::new(),
        td,
        None,
        None
    );
    if al_truthy(&(xa_air_err_p(cr))) {
        None
    } else {
        let pl = tail(cr);
        let ir = nth(0, pl);
        let cm_out = nth(1, pl);
        if (!xa_cmod_xcmdata(cm_out).is_none()) {
            None
        } else {
            xa_be_x64_leaf_clone_ir_opts(
                ir,
                flbl,
                concat(".Lleaf_", c_sym),
                concat(".Llf_", concat(c_sym, "_")),
                if al_truthy(&(untag_p)) {
                    None
                } else {
                    xa_be_x64_leaf_fix_regs_td(params, (if al_truthy(&(win64_p)) { vec![1, 2, 8, 9] } else { vec![7, 6, 2, 1, 8, 9] }), 0, None)
                },
                ret_ty,
                win64_p
            )
        }
    }
}

/// Compile an unboxed or Win64-volatile AIR-L leaf candidate `lfn` into x86-64 MIR and verify/clone it; nil on reject.
pub fn xa_be_x64_leaf_compile_clone(lfn: Val, flbl: Val, c_sym: Val, params: Val, ret_ty: Val, win64_p: Val, td: Val) -> Val {
    xa_be_x64_leaf_compile_clone_opts(lfn, flbl, c_sym, params, ret_ty, win64_p, td, None)
}

/// AAPCS64 volatile-only RA target for compiling register-only `f64` leaf clones (zero x18..x30 or d8..d15).
pub fn xa_be_a64_leaf_ra_tgt() -> Val {
    xa_air_ra_mk_target(
        "aarch64",
        None,
        None,
        vec![
            "x0",
            "x1",
            "x2",
            "x3",
            "x4",
            "x5",
            "x6",
            "x7",
            "x8",
            "x9",
            "x10",
            "x11",
            "x12",
            "x13",
            "x14",
            "x15"
        ],
        vec![
            "d0",
            "d1",
            "d2",
            "d3",
            "d4",
            "d5",
            "d6",
            "d7",
            "d16",
            "d17",
            "d18",
            "d19",
            "d20",
            "d21",
            "d22",
            "d23",
            "d24",
            "d25",
            "d26",
            "d27",
            "d28",
            "d29"
        ],
        None,
        vec![
            "x18",
            "x19",
            "x20",
            "x21",
            "x22",
            "x23",
            "x24",
            "x25",
            "x26",
            "x27",
            "x28",
            "x29",
            "x30",
            "sp",
            "d8",
            "d9",
            "d10",
            "d11",
            "d12",
            "d13",
            "d14",
            "d15"
        ],
        vec!["x16", "x17"],
        16,
        vec!["x0", "x1", "x2", "x3", "x4", "x5", "x6", "x7"],
        vec!["x0", "x1", "x2", "x3", "x4", "x5", "x6", "x7"]
    )
}

/// Compile an unboxed or untagged AArch64 AIR-L leaf candidate `lfn` and verify/clone it; returns nil on any rejection.
/// When `untag-p` is true, parameter registers hold raw untagged `i64` values, so `fixr` MUST be `nil` (never strip user `tst xN, #7`).
pub fn xa_be_a64_leaf_compile_clone_opts(lfn: Val, flbl: Val, c_sym: Val, ps: Val, rt: Val, untag_p: Val) -> Val {
    let fm = map_put(HashMap::new(), xa_air_fn_name(lfn), vec![flbl, ""]);
    let cr = xa_be_a64_compile_fn_with_tgt_sv_nhr(
        lfn,
        fm,
        HashMap::new(),
        xa_cmod_new(),
        None,
        true,
        xa_be_a64_leaf_ra_tgt(),
        HashMap::new(),
        None
    );
    if al_truthy(&(xa_air_err_p(cr))) {
        None
    } else {
        let pl = tail(cr);
        let ir = nth(0, pl);
        let cm_out = nth(1, pl);
        let rc = xa_be_leaf_count_regs(ps, 0, 0);
        if (!xa_cmod_xcmdata(cm_out).is_none()) {
            None
        } else {
            xa_be_a64_leaf_clone_fp(
                ir,
                flbl,
                c_sym,
                (if al_truthy(&(untag_p)) { None } else { xa_be_a64_leaf_fix_regs(ps, 0, None) }),
                head(rc),
                tail(rc),
                rt
            )
        }
    }
}

/// Compile an unboxed AArch64 AIR-L leaf candidate `lfn` and verify/clone it; returns nil on any rejection.
pub fn xa_be_a64_leaf_compile_clone(lfn: Val, flbl: Val, c_sym: Val, ps: Val, rt: Val) -> Val {
    xa_be_a64_leaf_compile_clone_opts(lfn, flbl, c_sym, ps, rt, None)
}

/// Compile a unified AArch64 AIR-L clone with `ret-conv = nil` and tag-derived tagged-argument registers.
pub fn xa_be_a64_leaf_compile_clone_tags(lfn: Val, flbl: Val, c_sym: Val, ps: Val, tags: Val) -> Val {
    let fm = map_put(HashMap::new(), xa_air_fn_name(lfn), vec![flbl, ""]);
    let cr = xa_be_a64_compile_fn_with_tgt_sv_nhr(
        lfn,
        fm,
        HashMap::new(),
        xa_cmod_new(),
        None,
        true,
        xa_be_a64_leaf_ra_tgt(),
        HashMap::new(),
        None
    );
    let rc = xa_be_leaf_count_regs(ps, 0, 0);
    if (al_truthy(&(xa_air_err_p(cr))) || (!((xa_cmod_xcmdata(nth(1, tail(cr)))).is_none()))) {
        None
    } else {
        xa_be_a64_leaf_clone_fp(
            nth(0, tail(cr)),
            flbl,
            c_sym,
            xa_be_a64_leaf_fix_regs(xa_be_leaf_entry_params(ps, tags), 0, None),
            head(rc),
            tail(rc),
            xa_be_leaf_clone_ret_ty(lfn)
        )
    }
}

/// True when every FFI parameter in `params` is a 61-bit range-checked `i64`/`int`.
// local
fn xa_be_leaf_ut_params_i64_p(params: Val) -> Val {
    if params.is_none() {
        true
    } else if al_truthy(&({
        let fty = xa_be_x64_param_fty(head(params));
        ((fty == "i64") || (fty == "int"))
    })) {
        xa_be_leaf_ut_params_i64_p(tail(params))
    } else {
        None
    }
}

/// Divide tagged multiple-of-8 integer constant `k` by 8 if `k` is a multiple of 8 and `k/8` fits in signed 60 bits.
// local
fn xa_be_leaf_ut_div8(k: Val) -> Val {
    if (numberp(k) && (!f64p(k)) && (al_mod(k, 8) == 0)) {
        let q = al_div(k, 8);
        if ((q >= -1152921504606846976) && (q <= 1152921504606846975)) {
            q
        } else {
            None
        }
    } else {
        None
    }
}

/// Peel linear single-pred entry fixnum guards from `bid`; returns `(list body-bid rev-alias-pairs)`.
pub fn xa_be_leaf_ut_peel(bid: Val, blks: Val, blkidx: Val, ic: Val, seen: Val, left: Val, aliases: Val) -> Val {
    if ((left <= 0) || seen.contains_key(bid)) {
        vec![bid, aliases]
    } else {
        let g = xa_air_opt_l_sl_fix_guard(al_vec_ref(blks, bid), blks, blkidx);
        if g.is_none() {
            vec![bid, aliases]
        } else {
            let nid = nth(1, g);
            let bi = nth(2, g);
            if ((nid == 0) || (!(ic.get(nid) == 1))) {
                vec![bid, aliases]
            } else {
                let dn = xa_air_v_dst_name(head(xa_air_inst_dsts(bi)));
                xa_be_leaf_ut_peel(nid, blks, blkidx, ic, map_put(seen, bid, true), al_wrap((left - 1)), cons(cons(dn, nth(0, g)), aliases))
            }
        }
    }
}

/// Collect target block IDs from terminator `tm` onto `wl`.
// local
fn xa_be_leaf_ut_term_succs(tm: Val, blkidx: Val, wl: Val) -> Val {
    if tm.is_none() {
        wl
    } else {
        xa_be_leaf_ut_ops_succs(xa_air_term_args(tm), blkidx, wl)
    }
}

// local
fn xa_be_leaf_ut_ops_succs(ops: Val, blkidx: Val, wl: Val) -> Val {
    if ops.is_none() {
        wl
    } else {
        let o = head(ops);
        let tg = xa_air_v_op_tag(o);
        if al_eq(tg, sym("blk-ref")) {
            let id = blkidx.get(nth(1, o));
            xa_be_leaf_ut_ops_succs(tail(ops), blkidx, (if id.is_none() { wl } else { cons(id, wl) }))
        } else if (al_eq(tg, sym("sw-arm")) && pairp(nth(2, o)) && al_eq(head(nth(2, o)), sym("blk-ref"))) {
            let id = blkidx.get(nth(1, nth(2, o)));
            xa_be_leaf_ut_ops_succs(tail(ops), blkidx, (if id.is_none() { wl } else { cons(id, wl) }))
        } else {
            xa_be_leaf_ut_ops_succs(tail(ops), blkidx, wl)
        }
    }
}

/// BFS/DFS reachability from `body-bid`, returning `(cons reach-map order-fwd)`.
pub fn xa_be_leaf_ut_reach(wl: Val, blks: Val, blkidx: Val, seen: Val, ord: Val) -> Val {
    if wl.is_none() {
        cons(seen, reverse(ord))
    } else {
        let b = head(wl);
        let rest = tail(wl);
        if seen.contains_key(b) {
            xa_be_leaf_ut_reach(rest, blks, blkidx, seen, ord)
        } else {
            let tm = xa_air_blk_term(al_vec_ref(blks, b));
            xa_be_leaf_ut_reach(xa_be_leaf_ut_term_succs(tm, blkidx, rest), blks, blkidx, map_put(seen, b, true), cons(b, ord))
        }
    }
}

/// True when no terminator operand in `ops` targets block name `bnm`.
// local
fn xa_be_leaf_ut_ops_no_tgt_p(ops: Val, bnm: Val) -> Val {
    if ops.is_none() {
        true
    } else {
        let o = head(ops);
        let tg = xa_air_v_op_tag(o);
        if (al_eq(tg, sym("blk-ref")) && (nth(1, o) == bnm)) {
            None
        } else if (al_eq(tg, sym("sw-arm")) &&
            pairp(nth(2, o)) &&
            al_eq(head(nth(2, o)), sym("blk-ref")) &&
            (nth(1, nth(2, o)) == bnm)) {
            None
        } else {
            xa_be_leaf_ut_ops_no_tgt_p(tail(ops), bnm)
        }
    }
}

/// Verify reachable blocks have no non-entry block params, no `trap`/`switch` terminators, and no back-edges to `body-bid`.
pub fn xa_be_leaf_ut_cfg_ok_p(ord: Val, body_bid: Val, blks: Val) -> Val {
    if ord.is_none() {
        true
    } else {
        let b = head(ord);
        let blk = al_vec_ref(blks, b);
        let tm = xa_air_blk_term(blk);
        let top = (if tm.is_none() { "" } else { xa_air_term_op(tm).to_string() });
        let body_nm = xa_air_blk_name(al_vec_ref(blks, body_bid));
        if (((!(b == 0)) && (!xa_air_blk_params(blk).is_none())) ||
            (top == "trap") ||
            (top == "switch") ||
            ((!tm.is_none()) &&
                (!(al_truthy(&(xa_be_leaf_ut_ops_no_tgt_p(xa_air_term_args(tm), body_nm))))))) {
            None
        } else {
            xa_be_leaf_ut_cfg_ok_p(tail(ord), body_bid, blks)
        }
    }
}

/// Build per-var total use count map `uc` and single-dst def map `fdef` across reachable blocks `ord`.
// local
fn xa_be_leaf_ut_add_uc(ops: Val, uc: Val) -> Val {
    if ops.is_none() {
        uc
    } else {
        let o = head(ops);
        let tg = xa_air_v_op_tag(o);
        if al_eq(tg, sym("var")) {
            let vn = xa_air_v_op_arg1(o);
            let c = uc.get(vn);
            xa_be_leaf_ut_add_uc(tail(ops), map_put(uc, vn, (if c.is_none() { 1 } else { al_wrap((c + 1)) })))
        } else if al_eq(tg, sym("blk-ref")) {
            xa_be_leaf_ut_add_uc(xa_append_fast(nth(2, o), tail(ops)), uc)
        } else {
            xa_be_leaf_ut_add_uc(tail(ops), uc)
        }
    }
}

// local
fn xa_be_leaf_ut_scan_insts(insts: Val, i: Val, n: Val, fdef: Val, uc: Val) -> Val {
    if (i >= n) {
        cons(fdef, uc)
    } else {
        let ins = al_vec_ref(insts, i);
        let ds = xa_air_inst_dsts(ins);
        let f1 = if (pairp(ds) && tail(ds).is_none()) {
            map_put(fdef, xa_air_v_dst_name(head(ds)), ins)
        } else {
            fdef
        };
        xa_be_leaf_ut_scan_insts(insts, al_wrap((i + 1)), n, f1, xa_be_leaf_ut_add_uc(xa_air_inst_args(ins), uc))
    }
}

// local
fn xa_be_leaf_ut_scan_ord(ord: Val, blks: Val, fdef: Val, uc: Val) -> Val {
    if ord.is_none() {
        cons(fdef, uc)
    } else {
        let blk = al_vec_ref(blks, head(ord));
        let insts = xa_air_blk_insts(blk);
        let r = xa_be_leaf_ut_scan_insts(insts, 0, insts.len(), fdef, uc);
        let tm = xa_air_blk_term(blk);
        let uc1 = (if tm.is_none() { tail(r) } else { xa_be_leaf_ut_add_uc(xa_air_term_args(tm), tail(r)) });
        xa_be_leaf_ut_scan_ord(tail(ord), blks, head(r), uc1)
    }
}

/// Resolve SSA alias through `l.val.bits`, `l.fix.word`, `h.refine`, `l.copy`, and peeled entry aliases.
// local
fn xa_be_leaf_ut_root(vn: Val, fdef: Val, p_al: Val, left: Val) -> Val {
    if (left <= 0) {
        vn
    } else {
        let pa = p_al.get(vn);
        if (!pa.is_none()) {
            pa
        } else {
            let di = fdef.get(vn);
            if di.is_none() {
                vn
            } else {
                let op = xa_air_inst_op(di).to_string();
                let as_ = xa_air_inst_args(di);
                if (((op == "l.val.bits") || (op == "l.fix.word") || (op == "h.refine") || (op == "l.copy")) &&
                    pairp(as_) &&
                    al_eq(xa_air_v_op_tag(head(as_)), sym("var"))) {
                    xa_be_leaf_ut_root(xa_air_v_op_arg1(head(as_)), fdef, p_al, al_wrap((left - 1)))
                } else {
                    vn
                }
            }
        }
    }
}

/// Extract upper/lower bound on unscaled `x` when condition `cn` has truth value `want-t`:
/// returns `(list root-x kind bound-val)` where `kind` is `'lo` (`x >= bound`) or `'hi` (`x <= bound`), or nil.
// local
fn xa_be_leaf_ut_cmp_bound(cn: Val, want_t: Val, fdef: Val, p_al: Val) -> Val {
    let ci = fdef.get(cn);
    if ci.is_none() {
        None
    } else {
        let op = xa_air_inst_op(ci).to_string();
        let as_ = xa_air_inst_args(ci);
        if (!((xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")))) {
            None
        } else {
            let q = xa_be_leaf_ut_div8(xa_air_v_op_arg1(nth(1, as_)));
            let rx = xa_be_leaf_ut_root(xa_air_v_op_arg1(nth(0, as_)), fdef, p_al, 12);
            if (q.is_none() || (q < -1000000000) || (q > 1000000000)) {
                None
            } else if ((al_truthy(&(want_t)) && (op == "l.lt")) || ((!al_truthy(&(want_t))) && (op == "l.ge"))) {
                vec![rx, sym("hi"), (q - 1)]
            } else if ((al_truthy(&(want_t)) && (op == "l.le")) || ((!al_truthy(&(want_t))) && (op == "l.gt"))) {
                vec![rx, sym("hi"), q]
            } else if ((al_truthy(&(want_t)) && (op == "l.gt")) || ((!al_truthy(&(want_t))) && (op == "l.le"))) {
                vec![rx, sym("lo"), (q + 1)]
            } else if ((al_truthy(&(want_t)) && (op == "l.ge")) || ((!al_truthy(&(want_t))) && (op == "l.lt"))) {
                vec![rx, sym("lo"), q]
            } else {
                None
            }
        }
    }
}

/// Evaluate interval `[lo, hi]` for single-block pure linear DAG rooted at `root-v` with `rx in [xlo, xhi]`.
/// Verifies every node has zero uses outside the DAG + `root-v` and stays in `[-10^15, 10^15]`. Returns node-map or nil.
// local
fn xa_be_leaf_ut_dag_collect(wl: Val, rx: Val, bdef: Val, fdef: Val, p_al: Val, seen: Val, ord: Val) -> Val {
    if wl.is_none() {
        cons(seen, ord)
    } else {
        let v = head(wl);
        let rest = tail(wl);
        if ((xa_be_leaf_ut_root(v, fdef, p_al, 12) == rx) || seen.contains_key(v)) {
            xa_be_leaf_ut_dag_collect(rest, rx, bdef, fdef, p_al, seen, ord)
        } else {
            let di = bdef.get(v);
            if di.is_none() {
                None
            } else {
                let op = xa_air_inst_op(di).to_string();
                let as_ = xa_air_inst_args(di);
                if (((op == "l.val.bits") || (op == "l.fix.word") || (op == "h.refine") || (op == "l.copy")) &&
                    pairp(as_) &&
                    al_eq(xa_air_v_op_tag(head(as_)), sym("var"))) {
                    xa_be_leaf_ut_dag_collect(cons(xa_air_v_op_arg1(head(as_)), rest), rx, bdef, fdef, p_al, map_put(seen, v, true), cons(v, ord))
                } else if (((op == "l.add") || (op == "l.sub") || (op == "l.mul")) && (xa_list_len(as_) == 2)) {
                    let w1 = if al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) {
                        cons(xa_air_v_op_arg1(nth(0, as_)), rest)
                    } else {
                        rest
                    };
                    let w2 = if al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) {
                        cons(xa_air_v_op_arg1(nth(1, as_)), w1)
                    } else {
                        w1
                    };
                    xa_be_leaf_ut_dag_collect(w2, rx, bdef, fdef, p_al, map_put(seen, v, true), cons(v, ord))
                } else if (((op == "l.shl") || (op == "l.sar") || (op == "l.and")) &&
                    (xa_list_len(as_) == 2) &&
                    al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
                    al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i"))) {
                    xa_be_leaf_ut_dag_collect(cons(xa_air_v_op_arg1(nth(0, as_)), rest), rx, bdef, fdef, p_al, map_put(seen, v, true), cons(v, ord))
                } else {
                    None
                }
            }
        }
    }
}

/// Count internal uses of nodes in `seen` across `ord` (plus 1 for `root-v`) and verify exact match with global `uc`.
// local
fn xa_be_leaf_ut_dag_iuc(ord: Val, bdef: Val, seen: Val, iuc: Val) -> Val {
    if ord.is_none() {
        iuc
    } else {
        let di = bdef.get(head(ord));
        xa_be_leaf_ut_dag_iuc(tail(ord), bdef, seen, xa_be_leaf_ut_add_uc(xa_air_inst_args(di), iuc))
    }
}

// local
fn xa_be_leaf_ut_dag_closed_p(ord: Val, uc: Val, iuc: Val) -> Val {
    if ord.is_none() {
        true
    } else {
        let v = head(ord);
        if (uc.get(v) == iuc.get(v)) {
            xa_be_leaf_ut_dag_closed_p(tail(ord), uc, iuc)
        } else {
            None
        }
    }
}

/// Evaluate exact intervals `[lo, hi]` across `insts[i..n-1]` for DAG nodes in `seen` (order matches SSA def order!).
// local
fn xa_be_leaf_ut_iv_op(o: Val, rx: Val, xlo: Val, xhi: Val, ivm: Val, fdef: Val, p_al: Val) -> Val {
    let tg = xa_air_v_op_tag(o);
    if al_eq(tg, sym("imm-i")) {
        let q = xa_be_leaf_ut_div8(xa_air_v_op_arg1(o));
        if q.is_none() {
            None
        } else {
            cons(q, q)
        }
    } else if al_eq(tg, sym("var")) {
        let vn = xa_air_v_op_arg1(o);
        if (xa_be_leaf_ut_root(vn, fdef, p_al, 12) == rx) {
            cons(xlo, xhi)
        } else {
            ivm.get(vn)
        }
    } else {
        None
    }
}

/// Absolute value of integer `x` for Stage-0 interval product bounds.
// local
fn xa_be_leaf_ut_abs(x: Val) -> Val {
    if (x < 0) {
        (0 - x)
    } else {
        x
    }
}

/// True when operand `o` is a raw `l.sar` result (not a scaled multiple-of-8 tagged word).
// local
fn xa_be_leaf_ut_is_sar_op_p(o: Val, fdef: Val) -> Val {
    if al_eq(xa_air_v_op_tag(o), sym("var")) {
        {
            let di = fdef.get(xa_air_v_op_arg1(o));
            ((!di.is_none()) && (xa_air_inst_op(di).to_string() == "l.sar"))
        }
    } else {
        None
    }
}

/// Return the unscaled source operand of `(l.sar src (i 3))` when `o` is that `var`, else nil.
// local
fn xa_be_leaf_ut_sar3_src(o: Val, fdef: Val) -> Val {
    if (!(al_eq(xa_air_v_op_tag(o), sym("var")))) {
        None
    } else {
        let di = fdef.get(xa_air_v_op_arg1(o));
        if ((!di.is_none()) &&
            (xa_air_inst_op(di).to_string() == "l.sar") &&
            (xa_list_len(xa_air_inst_args(di)) == 2) &&
            (nth(1, xa_air_inst_args(di)) == vec![sym("imm-i"), 3])) {
            nth(0, xa_air_inst_args(di))
        } else {
            None
        }
    }
}

/// Evaluate exact unscaled product interval `[lo, hi]` for tagged `(l.mul (l.sar s0 3) s1)` or commuted form, or nil.
// local
fn xa_be_leaf_ut_mul_iv(a0: Val, a1: Val, rx: Val, xlo: Val, xhi: Val, ivm: Val, fdef: Val, p_al: Val) -> Val {
    let u0 = xa_be_leaf_ut_sar3_src(a0, fdef);
    let u1 = (if u0.is_none() { xa_be_leaf_ut_sar3_src(a1, fdef) } else { None });
    let p0 = (if ((!u0.is_none()) && (!(al_truthy(&(xa_be_leaf_ut_is_sar_op_p(a1, fdef)))))) { cons(u0, a1) } else { (if ((!u1.is_none()) && (!(al_truthy(&(xa_be_leaf_ut_is_sar_op_p(a0, fdef)))))) { cons(u1, a0) } else { None }) });
    if p0.is_none() {
        None
    } else {
        let iv1 = xa_be_leaf_ut_iv_op(head(p0), rx, xlo, xhi, ivm, fdef, p_al);
        let iv2 = xa_be_leaf_ut_iv_op(tail(p0), rx, xlo, xhi, ivm, fdef, p_al);
        if (iv1.is_none() || iv2.is_none()) {
            None
        } else {
            let a = head(iv1);
            let b = tail(iv1);
            let c = head(iv2);
            let d = tail(iv2);
            let m1 = {
                let aa = xa_be_leaf_ut_abs(a);
                let ab = xa_be_leaf_ut_abs(b);
                if (aa > ab) {
                    aa
                } else {
                    ab
                }
            };
            let m2 = {
                let ac = xa_be_leaf_ut_abs(c);
                let ad = xa_be_leaf_ut_abs(d);
                if (ac > ad) {
                    ac
                } else {
                    ad
                }
            };
            if (!((m1 <= 1000000000) &&
                (m2 <= 1000000000) &&
                ((m1 == 0) || (m2 <= al_div(1000000000000000, m1))))) {
                None
            } else {
                let p1 = (a * c);
                let p2 = (a * d);
                let p3 = (b * c);
                let p4 = (b * d);
                let mn1 = (if (p1 < p2) { p1 } else { p2 });
                let mn2 = (if (p3 < p4) { p3 } else { p4 });
                let mx1 = (if (p1 > p2) { p1 } else { p2 });
                let mx2 = (if (p3 > p4) { p3 } else { p4 });
                cons((if (mn1 < mn2) { mn1 } else { mn2 }), (if (mx1 > mx2) { mx1 } else { mx2 }))
            }
        }
    }
}

// local
fn xa_be_leaf_ut_iv_ok(lo: Val, hi: Val) -> Val {
    ((lo >= -1000000000000000) && (hi <= 1000000000000000))
}

// local
fn xa_be_leaf_ut_dag_eval(insts: Val, i: Val, n: Val, seen: Val, rx: Val, xlo: Val, xhi: Val, fdef: Val, p_al: Val, ivm: Val) -> Val {
    if (i >= n) {
        true
    } else {
        let ins = al_vec_ref(insts, i);
        let ds = xa_air_inst_dsts(ins);
        let dn = (if (pairp(ds) && tail(ds).is_none()) { xa_air_v_dst_name(head(ds)) } else { None });
        if (dn.is_none() || (!seen.contains_key(dn))) {
            xa_be_leaf_ut_dag_eval(insts, al_wrap((i + 1)), n, seen, rx, xlo, xhi, fdef, p_al, ivm)
        } else {
            let op = xa_air_inst_op(ins).to_string();
            let as_ = xa_air_inst_args(ins);
            let iv = (if ((op == "l.val.bits") || (op == "l.fix.word") || (op == "h.refine") || (op == "l.copy")) { xa_be_leaf_ut_iv_op(nth(0, as_), rx, xlo, xhi, ivm, fdef, p_al) } else { (if (op == "l.add") { {
                let a = xa_be_leaf_ut_iv_op(nth(0, as_), rx, xlo, xhi, ivm, fdef, p_al);
                let b = xa_be_leaf_ut_iv_op(nth(1, as_), rx, xlo, xhi, ivm, fdef, p_al);
                if (a.is_none() || b.is_none()) {
                    None
                } else {
                    cons((head(a) + head(b)), (tail(a) + tail(b)))
                }
            } } else { (if (op == "l.sub") { {
                let a = xa_be_leaf_ut_iv_op(nth(0, as_), rx, xlo, xhi, ivm, fdef, p_al);
                let b = xa_be_leaf_ut_iv_op(nth(1, as_), rx, xlo, xhi, ivm, fdef, p_al);
                if (a.is_none() || b.is_none()) {
                    None
                } else {
                    cons((head(a) - tail(b)), (tail(a) - head(b)))
                }
            } } else { (if (op == "l.mul") { xa_be_leaf_ut_mul_iv(nth(0, as_), nth(1, as_), rx, xlo, xhi, ivm, fdef, p_al) } else { (if (op == "l.shl") { {
                let a = xa_be_leaf_ut_iv_op(nth(0, as_), rx, xlo, xhi, ivm, fdef, p_al);
                let sh = xa_air_v_op_arg1(nth(1, as_));
                if (a.is_none() || (sh < 1) || (sh > 16)) {
                    None
                } else {
                    let lim = (1000000000000000 >> (sh & 63));
                    if ((head(a) >= (0 - lim)) && (tail(a) <= lim)) {
                        cons(al_wrap((head(a) << (sh & 63))), al_wrap((tail(a) << (sh & 63))))
                    } else {
                        None
                    }
                }
            } } else { (if (op == "l.sar") { {
                let a = xa_be_leaf_ut_iv_op(nth(0, as_), rx, xlo, xhi, ivm, fdef, p_al);
                let sh = xa_air_v_op_arg1(nth(1, as_));
                if (a.is_none() || (sh < 1) || (sh > 16)) {
                    None
                } else {
                    let d = al_wrap((1 << (sh & 63)));
                    cons((al_div(head(a), d) - 1), (al_div(tail(a), d) + 1))
                }
            } } else { (if ((op == "l.and") && (nth(1, as_) == vec![sym("imm-i"), -8])) { {
                let sv = xa_air_v_op_arg1(nth(0, as_));
                let si = fdef.get(sv);
                if ((!si.is_none()) && (xa_air_inst_op(si).to_string() == "l.sar")) {
                    ivm.get(sv)
                } else {
                    None
                }
            } } else { None }) }) }) }) }) }) });
            if ((!iv.is_none()) && al_truthy(&(xa_be_leaf_ut_iv_ok(head(iv), tail(iv))))) {
                xa_be_leaf_ut_dag_eval(insts, al_wrap((i + 1)), n, seen, rx, xlo, xhi, fdef, p_al, map_put(ivm, dn, iv))
            } else {
                None
            }
        }
    }
}

// local
fn xa_be_leaf_ut_mark_set(ks: Val, m: Val) -> Val {
    if ks.is_none() {
        m
    } else {
        xa_be_leaf_ut_mark_set(tail(ks), map_put(m, head(ks), true))
    }
}

/// Rule 6a: scan `l.select` pairs in block `insts[i..n-1]` for window-clamped linear DAGs.
// local
fn xa_be_leaf_ut_try_clamp_arm(c2: Val, wt2: Val, s1_var: Val, insts: Val, n: Val, bdef: Val, fdef: Val, p_al: Val, uc: Val, aok: Val) -> Val {
    let s1 = bdef.get(s1_var);
    let s1_op = (if s1.is_none() { "" } else { xa_air_inst_op(s1).to_string() });
    let s1_as = (if s1.is_none() { None } else { xa_air_inst_args(s1) });
    if (!((s1_op == "l.select") &&
        (xa_list_len(s1_as) == 3) &&
        (uc.get(s1_var) == 1) &&
        al_eq(xa_air_v_op_tag(nth(0, s1_as)), sym("var")))) {
        aok
    } else {
        let b2 = xa_be_leaf_ut_cmp_bound(c2, wt2, fdef, p_al);
        if b2.is_none() {
            aok
        } else {
            let c1 = xa_air_v_op_arg1(nth(0, s1_as));
            let aok1 = xa_be_leaf_ut_try_clamp_ev(b2, c1, None, nth(2, s1_as), insts, n, bdef, fdef, p_al, uc, aok);
            xa_be_leaf_ut_try_clamp_ev(b2, c1, true, nth(1, s1_as), insts, n, bdef, fdef, p_al, uc, aok1)
        }
    }
}

// local
fn xa_be_leaf_ut_try_clamp_ev(b2: Val, c1: Val, wt1: Val, ev_op: Val, insts: Val, n: Val, bdef: Val, fdef: Val, p_al: Val, uc: Val, aok: Val) -> Val {
    if (!(al_eq(xa_air_v_op_tag(ev_op), sym("var")))) {
        aok
    } else {
        let b1 = xa_be_leaf_ut_cmp_bound(c1, wt1, fdef, p_al);
        if (b1.is_none() || (!(nth(0, b1) == nth(0, b2))) || al_eq(nth(1, b1), nth(1, b2))) {
            aok
        } else {
            let rx = nth(0, b1);
            let lo = (if al_eq(nth(1, b1), sym("lo")) { nth(2, b1) } else { nth(2, b2) });
            let hi = (if al_eq(nth(1, b1), sym("hi")) { nth(2, b1) } else { nth(2, b2) });
            let ev = xa_air_v_op_arg1(ev_op);
            if (lo > hi) {
                aok
            } else {
                let dc = xa_be_leaf_ut_dag_collect(vec![ev], rx, bdef, fdef, p_al, HashMap::new(), None);
                if (dc.is_none() || (head(dc).len() == 0)) {
                    aok
                } else {
                    let seen = head(dc);
                    let ord = tail(dc);
                    let iuc = xa_be_leaf_ut_dag_iuc(ord, bdef, seen, map_put(HashMap::new(), ev, 1));
                    if (al_truthy(&(xa_be_leaf_ut_dag_closed_p(ord, uc, iuc))) &&
                        al_truthy(&(xa_be_leaf_ut_dag_eval(insts, 0, n, seen, rx, lo, hi, fdef, p_al, HashMap::new())))) {
                        xa_be_leaf_ut_mark_set(ord, aok)
                    } else {
                        aok
                    }
                }
            }
        }
    }
}

/// Try pairing a single `l.select` arm (`c1`, `wt1`, `ev-op`) with every dominating `br` bound in `dbs`.
// local
fn xa_be_leaf_ut_try_dom_clamps(dbs: Val, c1: Val, wt1: Val, ev_op: Val, insts: Val, n: Val, bdef: Val, fdef: Val, p_al: Val, uc: Val, aok: Val) -> Val {
    if dbs.is_none() {
        aok
    } else {
        xa_be_leaf_ut_try_dom_clamps(tail(dbs), c1, wt1, ev_op, insts, n, bdef, fdef, p_al, uc, xa_be_leaf_ut_try_clamp_ev(head(dbs), c1, wt1, ev_op, insts, n, bdef, fdef, p_al, uc, aok))
    }
}

// local
fn xa_be_leaf_ut_scan_clamps(insts: Val, i: Val, n: Val, bdef: Val, fdef: Val, p_al: Val, uc: Val, dbs: Val, aok: Val) -> Val {
    if (i >= n) {
        aok
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        if ((op == "l.select") &&
            (xa_list_len(as_) == 3) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var"))) {
            let c2 = xa_air_v_op_arg1(nth(0, as_));
            let a1 = if al_eq(xa_air_v_op_tag(nth(2, as_)), sym("var")) {
                xa_be_leaf_ut_try_clamp_arm(c2, None, xa_air_v_op_arg1(nth(2, as_)), insts, n, bdef, fdef, p_al, uc, aok)
            } else {
                aok
            };
            let a2 = if al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) {
                xa_be_leaf_ut_try_clamp_arm(c2, true, xa_air_v_op_arg1(nth(1, as_)), insts, n, bdef, fdef, p_al, uc, a1)
            } else {
                a1
            };
            let a3 = if dbs.is_none() {
                a2
            } else {
                xa_be_leaf_ut_try_dom_clamps(dbs, c2, None, nth(2, as_), insts, n, bdef, fdef, p_al, uc, a2)
            };
            let a4 = if dbs.is_none() {
                a3
            } else {
                xa_be_leaf_ut_try_dom_clamps(dbs, c2, true, nth(1, as_), insts, n, bdef, fdef, p_al, uc, a3)
            };
            xa_be_leaf_ut_scan_clamps(insts, al_wrap((i + 1)), n, bdef, fdef, p_al, uc, dbs, a4)
        } else {
            xa_be_leaf_ut_scan_clamps(insts, al_wrap((i + 1)), n, bdef, fdef, p_al, uc, dbs, aok)
        }
    }
}

/// Rule 6b: collect `b1` conditions AND-ed exclusively into conjunction root `root-v` (requiring `uc == 1` on every
/// interior `l.and`, `l.zext`, and `b1` comparison below `root-v` so no branch/select can observe them outside the guards).
// local
fn xa_be_leaf_ut_and_cs(wl: Val, root_v: Val, bdef: Val, uc: Val, cs: Val) -> Val {
    if wl.is_none() {
        cs
    } else {
        let v = head(wl);
        let rest = tail(wl);
        let di = bdef.get(v);
        let ok_u = ((v == root_v) || (uc.get(v) == 1));
        if (di.is_none() || (!al_truthy(&(ok_u)))) {
            xa_be_leaf_ut_and_cs(rest, root_v, bdef, uc, cs)
        } else {
            let op = xa_air_inst_op(di).to_string();
            let as_ = xa_air_inst_args(di);
            if ((op == "l.and") &&
                (xa_list_len(as_) == 2) &&
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var"))) {
                xa_be_leaf_ut_and_cs(cons(xa_air_v_op_arg1(nth(0, as_)), cons(xa_air_v_op_arg1(nth(1, as_)), rest)), root_v, bdef, uc, cs)
            } else if ((op == "l.zext") && (xa_list_len(as_) == 2) && al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var"))) {
                let cn = xa_air_v_op_arg1(nth(1, as_));
                xa_be_leaf_ut_and_cs(rest, root_v, bdef, uc, (if (uc.get(cn) == 1) { map_put(cs, cn, true) } else { cs }))
            } else {
                xa_be_leaf_ut_and_cs(rest, root_v, bdef, uc, cs)
            }
        }
    }
}

/// Collect root vars in an `l.or` tree `wl` known `>= 0` (when `(l.ge root 0)` holds).
// local
fn xa_be_leaf_ut_or_roots(wl: Val, bdef: Val, fdef: Val, p_al: Val, acc: Val) -> Val {
    if wl.is_none() {
        acc
    } else {
        let v = head(wl);
        let rest = tail(wl);
        let di = bdef.get(v);
        if ((!di.is_none()) &&
            (xa_air_inst_op(di).to_string() == "l.or") &&
            (xa_list_len(xa_air_inst_args(di)) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, xa_air_inst_args(di))), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(1, xa_air_inst_args(di))), sym("var"))) {
            xa_be_leaf_ut_or_roots(cons(
                xa_air_v_op_arg1(nth(0, xa_air_inst_args(di))),
                cons(xa_air_v_op_arg1(nth(1, xa_air_inst_args(di))), rest)
            ), bdef, fdef, p_al, acc)
        } else {
            xa_be_leaf_ut_or_roots(rest, bdef, fdef, p_al, map_put(acc, xa_be_leaf_ut_root(v, fdef, p_al, 12), true))
        }
    }
}

/// Build non-negative root-var set and `b <= a` pair-key set `"b|a"` from AND-ed conditions `cs`.
// local
fn xa_be_leaf_ut_cs_facts(ks: Val, bdef: Val, fdef: Val, p_al: Val, nn: Val, le_m: Val) -> Val {
    if ks.is_none() {
        cons(nn, le_m)
    } else {
        let ci = bdef.get(head(ks));
        if ci.is_none() {
            xa_be_leaf_ut_cs_facts(tail(ks), bdef, fdef, p_al, nn, le_m)
        } else {
            let op = xa_air_inst_op(ci).to_string();
            let as_ = xa_air_inst_args(ci);
            if ((op == "l.ge") &&
                (xa_list_len(as_) == 2) &&
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
                (nth(1, as_) == vec![sym("imm-i"), 0])) {
                xa_be_leaf_ut_cs_facts(tail(ks), bdef, fdef, p_al, xa_be_leaf_ut_or_roots(vec![xa_air_v_op_arg1(nth(0, as_))], bdef, fdef, p_al, nn), le_m)
            } else if ((op == "l.le") &&
                (xa_list_len(as_) == 2) &&
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var"))) {
                let rb = xa_be_leaf_ut_root(xa_air_v_op_arg1(nth(0, as_)), fdef, p_al, 12);
                let ra = xa_be_leaf_ut_root(xa_air_v_op_arg1(nth(1, as_)), fdef, p_al, 12);
                xa_be_leaf_ut_cs_facts(tail(ks), bdef, fdef, p_al, nn, map_put(le_m, concat(rb, concat("|", ra)), true))
            } else if ((op == "l.ge") &&
                (xa_list_len(as_) == 2) &&
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var"))) {
                let ra = xa_be_leaf_ut_root(xa_air_v_op_arg1(nth(0, as_)), fdef, p_al, 12);
                let rb = xa_be_leaf_ut_root(xa_air_v_op_arg1(nth(1, as_)), fdef, p_al, 12);
                xa_be_leaf_ut_cs_facts(tail(ks), bdef, fdef, p_al, nn, map_put(le_m, concat(rb, concat("|", ra)), true))
            } else {
                xa_be_leaf_ut_cs_facts(tail(ks), bdef, fdef, p_al, nn, le_m)
            }
        }
    }
}

/// Walk single-use alias chain `l.fix.word`/`l.val.bits` to check if `sub-var` is ONLY used by one cmp in `cs`.
// local
fn xa_be_leaf_ut_sub_only_in_cs_p(sub_v: Val, insts: Val, i: Val, n: Val, uc: Val, cs: Val) -> Val {
    if (i >= n) {
        None
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let ds = xa_air_inst_dsts(ins);
        let dn = (if (pairp(ds) && tail(ds).is_none()) { xa_air_v_dst_name(head(ds)) } else { None });
        if ((!dn.is_none()) &&
            (uc.get(sub_v) == 1) &&
            ((op == "l.fix.word") || (op == "l.val.bits") || (op == "h.refine") || (op == "l.copy")) &&
            pairp(as_) &&
            (head(as_) == vec![sym("var"), sub_v])) {
            xa_be_leaf_ut_sub_only_in_cs_p(dn, insts, al_wrap((i + 1)), n, uc, cs)
        } else if ((!dn.is_none()) &&
            (uc.get(sub_v) == 1) &&
            cs.contains_key(dn) &&
            ((op == "l.le") ||
                (op == "l.lt") ||
                (op == "l.ge") ||
                (op == "l.gt") ||
                (op == "l.eq") ||
                (op == "l.ne")) &&
            (xa_list_len(as_) == 2) &&
            ((nth(0, as_) == vec![sym("var"), sub_v]) || (nth(1, as_) == vec![sym("var"), sub_v]))) {
            true
        } else {
            xa_be_leaf_ut_sub_only_in_cs_p(sub_v, insts, al_wrap((i + 1)), n, uc, cs)
        }
    }
}

// local
fn xa_be_leaf_ut_scan_conj_subs(insts: Val, i: Val, n: Val, bdef: Val, fdef: Val, p_al: Val, uc: Val, cs: Val, nn: Val, le_m: Val, aok: Val) -> Val {
    if (i >= n) {
        aok
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let ds = xa_air_inst_dsts(ins);
        let dn = (if (pairp(ds) && tail(ds).is_none()) { xa_air_v_dst_name(head(ds)) } else { None });
        if ((!dn.is_none()) &&
            (op == "l.sub") &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var"))) {
            let ra = xa_be_leaf_ut_root(xa_air_v_op_arg1(nth(0, as_)), fdef, p_al, 12);
            let rb = xa_be_leaf_ut_root(xa_air_v_op_arg1(nth(1, as_)), fdef, p_al, 12);
            if (nn.contains_key(ra) &&
                nn.contains_key(rb) &&
                le_m.contains_key(concat(rb, concat("|", ra))) &&
                al_truthy(&(xa_be_leaf_ut_sub_only_in_cs_p(dn, insts, al_wrap((i + 1)), n, uc, cs)))) {
                xa_be_leaf_ut_scan_conj_subs(insts, al_wrap((i + 1)), n, bdef, fdef, p_al, uc, cs, nn, le_m, map_put(aok, dn, true))
            } else {
                xa_be_leaf_ut_scan_conj_subs(insts, al_wrap((i + 1)), n, bdef, fdef, p_al, uc, cs, nn, le_m, aok)
            }
        } else {
            xa_be_leaf_ut_scan_conj_subs(insts, al_wrap((i + 1)), n, bdef, fdef, p_al, uc, cs, nn, le_m, aok)
        }
    }
}

/// Propagate dominating single-pred `br` comparison bounds along `ord` into `db` (`bid -> list of (rx kind bound)`).
// local
fn xa_be_leaf_ut_prop_edge(tid: Val, bnd: Val, cur: Val, ic: Val, db: Val) -> Val {
    if (tid.is_none() || (!(ic.get(tid) == 1)) || db.contains_key(tid)) {
        db
    } else {
        map_put(db, tid, (if bnd.is_none() { cur } else { cons(bnd, cur) }))
    }
}

// local
fn xa_be_leaf_ut_dom_bnds(ord: Val, blks: Val, bi: Val, ic: Val, fdef: Val, p_al: Val, db: Val) -> Val {
    if ord.is_none() {
        db
    } else {
        let b = head(ord);
        let blk = al_vec_ref(blks, b);
        let cur = db.get(b);
        let tm = xa_air_blk_term(blk);
        let top = (if tm.is_none() { "" } else { xa_air_term_op(tm).to_string() });
        let ta = (if tm.is_none() { None } else { xa_air_term_args(tm) });
        if ((top == "br") &&
            (xa_list_len(ta) == 3) &&
            al_eq(xa_air_v_op_tag(nth(0, ta)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(1, ta)), sym("blk-ref")) &&
            al_eq(xa_air_v_op_tag(nth(2, ta)), sym("blk-ref"))) {
            let cn = xa_air_v_op_arg1(nth(0, ta));
            let bt = xa_be_leaf_ut_cmp_bound(cn, true, fdef, p_al);
            let bf = xa_be_leaf_ut_cmp_bound(cn, None, fdef, p_al);
            let __th_1 = db;
            let __th_2 = xa_be_leaf_ut_prop_edge(bi.get(nth(1, nth(1, ta))), bt, cur, ic, __th_1);
            let __th_3 = xa_be_leaf_ut_prop_edge(bi.get(nth(1, nth(2, ta))), bf, cur, ic, __th_2);
            xa_be_leaf_ut_dom_bnds(tail(ord), blks, bi, ic, fdef, p_al, __th_3)
        } else if ((top == "jump") &&
            (xa_list_len(ta) == 1) &&
            al_eq(xa_air_v_op_tag(nth(0, ta)), sym("blk-ref"))) {
            xa_be_leaf_ut_dom_bnds(tail(ord), blks, bi, ic, fdef, p_al, xa_be_leaf_ut_prop_edge(bi.get(nth(1, nth(0, ta))), None, cur, ic, db))
        } else {
            xa_be_leaf_ut_dom_bnds(tail(ord), blks, bi, ic, fdef, p_al, db)
        }
    }
}

/// Collect Rule 6a + Rule 6b arith-ok vars across block `insts`.
// local
fn xa_be_leaf_ut_blk_aok(insts: Val, n: Val, fdef: Val, p_al: Val, uc: Val, dbs: Val, aok: Val) -> Val {
    let bdef = head(xa_be_leaf_ut_scan_insts(insts, 0, n, HashMap::new(), HashMap::new()));
    let aok1 = xa_be_leaf_ut_scan_clamps(insts, 0, n, bdef, fdef, p_al, uc, dbs, aok);
    xa_be_leaf_ut_scan_conj_roots(insts, 0, n, bdef, fdef, p_al, uc, aok1)
}

// local
fn xa_be_leaf_ut_scan_conj_roots(insts: Val, i: Val, n: Val, bdef: Val, fdef: Val, p_al: Val, uc: Val, aok: Val) -> Val {
    if (i >= n) {
        aok
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let ds = xa_air_inst_dsts(ins);
        let dn = (if (pairp(ds) && tail(ds).is_none()) { xa_air_v_dst_name(head(ds)) } else { None });
        if ((!dn.is_none()) && (op == "l.and") && (xa_list_len(as_) == 2)) {
            let cs = xa_be_leaf_ut_and_cs(vec![dn], dn, bdef, uc, HashMap::new());
            let facts = if (cs.len() >= 3) {
                xa_be_leaf_ut_cs_facts(map_keys(cs), bdef, fdef, p_al, HashMap::new(), HashMap::new())
            } else {
                None
            };
            let aok1 = if facts.is_none() {
                aok
            } else {
                xa_be_leaf_ut_scan_conj_subs(insts, 0, n, bdef, fdef, p_al, uc, cs, head(facts), tail(facts), aok)
            };
            xa_be_leaf_ut_scan_conj_roots(insts, al_wrap((i + 1)), n, bdef, fdef, p_al, uc, aok1)
        } else {
            xa_be_leaf_ut_scan_conj_roots(insts, al_wrap((i + 1)), n, bdef, fdef, p_al, uc, aok)
        }
    }
}

// local
fn xa_be_leaf_ut_ord_aok(ord: Val, blks: Val, fdef: Val, p_al: Val, uc: Val, db: Val, aok: Val) -> Val {
    if ord.is_none() {
        aok
    } else {
        let b = head(ord);
        let insts = xa_air_blk_insts(al_vec_ref(blks, b));
        xa_be_leaf_ut_ord_aok(tail(ord), blks, fdef, p_al, uc, db, xa_be_leaf_ut_blk_aok(insts, insts.len(), fdef, p_al, uc, db.get(b), aok))
    }
}

/// Rewrite a scaled operand (`var` in `sc-m` as `'scaled`, or multiple-of-8 `imm-i`); returns new operand or nil.
// local
fn xa_be_leaf_ut_sc_op(o: Val, sc_m: Val) -> Val {
    let tg = xa_air_v_op_tag(o);
    if (al_eq(tg, sym("var")) && al_eq(sc_m.get(xa_air_v_op_arg1(o)), sym("scaled"))) {
        o
    } else if al_eq(tg, sym("imm-i")) {
        let q = xa_be_leaf_ut_div8(xa_air_v_op_arg1(o));
        if q.is_none() {
            None
        } else {
            vec![sym("imm-i"), q]
        }
    } else {
        None
    }
}

// local
fn xa_be_leaf_ut_raw_op_p(o: Val, sc_m: Val) -> Val {
    let tg = xa_air_v_op_tag(o);
    (
        al_eq(tg, sym("imm-i")) ||
        (al_eq(tg, sym("var")) && al_eq(sc_m.get(xa_air_v_op_arg1(o)), sym("raw")))
    )
}

/// Safe non-negative upper bound of a scaled operand from `ub-m`, or nil.
// local
fn xa_be_leaf_ut_op_ub(o: Val, ub_m: Val) -> Val {
    let tg = xa_air_v_op_tag(o);
    if al_eq(tg, sym("imm-i")) {
        let q = xa_be_leaf_ut_div8(xa_air_v_op_arg1(o));
        if ((!q.is_none()) && (q >= 0) && (q <= 1000000000000000)) {
            q
        } else {
            None
        }
    } else if al_eq(tg, sym("var")) {
        ub_m.get(xa_air_v_op_arg1(o))
    } else {
        None
    }
}

// local
fn xa_be_leaf_ut_ub_cap(v: Val) -> Val {
    if ((!v.is_none()) && (v >= 0) && (v <= 1000000000000000)) {
        v
    } else {
        None
    }
}

/// Rewrite one instruction for untagged `i64` execution; returns `(list new-inst sc-m b01-m sar-m ub-m)` or nil.
// local
fn xa_be_leaf_ut_rw_inst(ins: Val, sc_m: Val, b01_m: Val, sar_m: Val, ub_m: Val, aok: Val) -> Val {
    let ds = xa_air_inst_dsts(ins);
    if (!(pairp(ds) && tail(ds).is_none())) {
        None
    } else {
        let d0 = head(ds);
        let dn = xa_air_v_dst_name(d0);
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let src = xa_air_inst_src(ins);
        let d_i64 = vec![vec![dn, "i64"]];
        if ((op == "l.val.bits") || (op == "l.fix.word") || (op == "h.refine") || (op == "l.copy")) {
            if (pairp(as_) && al_eq(xa_air_v_op_tag(head(as_)), sym("var"))) {
                let sv = xa_air_v_op_arg1(head(as_));
                let sk = sc_m.get(sv);
                let su = ub_m.get(sv);
                if (al_eq(sk, sym("scaled")) || al_eq(sk, sym("raw"))) {
                    vec![
                        xa_air_mk_inst(d_i64, "l.or", vec![head(as_), vec![sym("imm-i"), 0]], None, src, None),
                        map_put(sc_m, dn, sk),
                        b01_m,
                        sar_m,
                        (if su.is_none() { ub_m } else { map_put(ub_m, dn, su) })
                    ]
                } else {
                    None
                }
            } else {
                None
            }
        } else if (op == "h.const") {
            if (pairp(as_) &&
                al_eq(xa_air_v_op_tag(head(as_)), sym("imm-i")) &&
                al_truthy(&(xa_air_opt_l_af_s60_p(xa_air_v_op_arg1(head(as_)))))) {
                let cv = xa_air_v_op_arg1(head(as_));
                let ub1 = (if ((cv >= 0) && (cv <= 1000000000000000)) { map_put(ub_m, dn, cv) } else { ub_m });
                vec![
                    xa_air_mk_inst(d_i64, "l.or", vec![head(as_), vec![sym("imm-i"), 0]], None, src, None),
                    map_put(sc_m, dn, sym("scaled")),
                    b01_m,
                    sar_m,
                    ub1
                ]
            } else {
                None
            }
        } else if ((op == "l.zext") &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
            al_eq(sc_m.get(xa_air_v_op_arg1(nth(1, as_))), sym("b1"))) {
            vec![ins, map_put(sc_m, dn, sym("raw")), map_put(b01_m, dn, true), sar_m, ub_m]
        } else if ((op == "l.shl") &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            (nth(1, as_) == vec![sym("imm-i"), 3]) &&
            b01_m.contains_key(xa_air_v_op_arg1(nth(0, as_)))) {
            vec![
                xa_air_mk_inst(d_i64, "l.or", vec![nth(0, as_), vec![sym("imm-i"), 0]], None, src, None),
                map_put(sc_m, dn, sym("scaled")),
                b01_m,
                sar_m,
                map_put(ub_m, dn, 1)
            ]
        } else if ((op == "l.and") &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
            (!((sar_m.get(xa_air_v_op_arg1(nth(0, as_)))).is_none())) &&
            (!((xa_be_leaf_ut_div8(xa_air_v_op_arg1(nth(1, as_)))).is_none()))) {
            let sv = xa_air_v_op_arg1(nth(0, as_));
            let sr = sar_m.get(sv);
            let q = xa_be_leaf_ut_div8(xa_air_v_op_arg1(nth(1, as_)));
            let u0 = xa_be_leaf_ut_op_ub(head(sr), ub_m);
            let nu = (if ((q >= 0) && (q <= 1000000000000000)) { (if ((!u0.is_none()) && (u0 < q)) { u0 } else { q }) } else { u0 });
            let ub1 = (if nu.is_none() { ub_m } else { map_put(ub_m, dn, nu) });
            let ni = if (q == -1) {
                xa_air_mk_inst(d_i64, "l.or", vec![vec![sym("var"), sv], vec![sym("imm-i"), 0]], None, src, None)
            } else {
                xa_air_mk_inst(d_i64, "l.and", vec![vec![sym("var"), sv], vec![sym("imm-i"), q]], None, src, None)
            };
            vec![ni, map_put(sc_m, dn, sym("scaled")), b01_m, sar_m, ub1]
        } else if (((op == "l.and") || (op == "l.or") || (op == "l.xor")) && (xa_list_len(as_) == 2)) {
            let s0 = xa_be_leaf_ut_sc_op(nth(0, as_), sc_m);
            let s1 = xa_be_leaf_ut_sc_op(nth(1, as_), sc_m);
            if ((!s0.is_none()) && (!s1.is_none())) {
                let u0 = xa_be_leaf_ut_op_ub(nth(0, as_), ub_m);
                let u1 = xa_be_leaf_ut_op_ub(nth(1, as_), ub_m);
                let nu = (if (op == "l.and") { (if ((!u0.is_none()) && (!u1.is_none())) { (if (u0 < u1) { u0 } else { u1 }) } else { (if (!u0.is_none()) { u0 } else { (if (!u1.is_none()) { u1 } else { None }) }) }) } else { (if ((!u0.is_none()) && (!u1.is_none())) { xa_be_leaf_ut_ub_cap((u0 + u1)) } else { None }) });
                let ub1 = (if nu.is_none() { ub_m } else { map_put(ub_m, dn, nu) });
                vec![
                    xa_air_mk_inst(d_i64, op, vec![s0, s1], None, src, None),
                    map_put(sc_m, dn, sym("scaled")),
                    b01_m,
                    sar_m,
                    ub1
                ]
            } else if (al_truthy(&(xa_be_leaf_ut_raw_op_p(nth(0, as_), sc_m))) &&
                al_truthy(&(xa_be_leaf_ut_raw_op_p(nth(1, as_), sc_m)))) {
                let b01 = (
                    (op == "l.and") &&
                    (
                        al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
                        (
                            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
                            (
                                b01_m.contains_key(xa_air_v_op_arg1(nth(0, as_))) &&
                                b01_m.contains_key(xa_air_v_op_arg1(nth(1, as_)))
                            )
                        )
                    )
                );
                vec![
                    ins,
                    map_put(sc_m, dn, sym("raw")),
                    (if al_truthy(&(b01)) { map_put(b01_m, dn, true) } else { b01_m }),
                    sar_m,
                    ub_m
                ]
            } else {
                None
            }
        } else if (((op == "l.eq") ||
                (op == "l.ne") ||
                (op == "l.lt") ||
                (op == "l.le") ||
                (op == "l.gt") ||
                (op == "l.ge")) &&
            (xa_list_len(as_) == 2)) {
            let s0 = xa_be_leaf_ut_sc_op(nth(0, as_), sc_m);
            let s1 = xa_be_leaf_ut_sc_op(nth(1, as_), sc_m);
            if ((!s0.is_none()) && (!s1.is_none())) {
                vec![
                    xa_air_mk_inst(ds, op, vec![s0, s1], None, src, None),
                    map_put(sc_m, dn, sym("b1")),
                    b01_m,
                    sar_m,
                    ub_m
                ]
            } else if (al_truthy(&(xa_be_leaf_ut_raw_op_p(nth(0, as_), sc_m))) &&
                al_truthy(&(xa_be_leaf_ut_raw_op_p(nth(1, as_), sc_m)))) {
                vec![ins, map_put(sc_m, dn, sym("b1")), b01_m, sar_m, ub_m]
            } else {
                None
            }
        } else if ((op == "l.select") &&
            (xa_list_len(as_) == 3) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            al_eq(sc_m.get(xa_air_v_op_arg1(nth(0, as_))), sym("b1"))) {
            let s1 = xa_be_leaf_ut_sc_op(nth(1, as_), sc_m);
            let s2 = xa_be_leaf_ut_sc_op(nth(2, as_), sc_m);
            if ((!s1.is_none()) && (!s2.is_none())) {
                let u1 = xa_be_leaf_ut_op_ub(nth(1, as_), ub_m);
                let u2 = xa_be_leaf_ut_op_ub(nth(2, as_), ub_m);
                let ub1 = if ((!u1.is_none()) && (!u2.is_none())) {
                    map_put(ub_m, dn, (if (u1 > u2) { u1 } else { u2 }))
                } else {
                    ub_m
                };
                vec![
                    xa_air_mk_inst(d_i64, "l.select", vec![nth(0, as_), s1, s2], None, src, None),
                    map_put(sc_m, dn, sym("scaled")),
                    b01_m,
                    sar_m,
                    ub1
                ]
            } else if (al_truthy(&(xa_be_leaf_ut_raw_op_p(nth(1, as_), sc_m))) &&
                al_truthy(&(xa_be_leaf_ut_raw_op_p(nth(2, as_), sc_m)))) {
                vec![ins, map_put(sc_m, dn, sym("raw")), b01_m, sar_m, ub_m]
            } else {
                None
            }
        } else if (aok.contains_key(dn) && ((op == "l.add") || (op == "l.sub")) && (xa_list_len(as_) == 2)) {
            let s0 = xa_be_leaf_ut_sc_op(nth(0, as_), sc_m);
            let s1 = xa_be_leaf_ut_sc_op(nth(1, as_), sc_m);
            if ((!s0.is_none()) && (!s1.is_none())) {
                vec![
                    xa_air_mk_inst(d_i64, op, vec![s0, s1], None, src, None),
                    map_put(sc_m, dn, sym("scaled")),
                    b01_m,
                    sar_m,
                    ub_m
                ]
            } else {
                None
            }
        } else if (aok.contains_key(dn) && (op == "l.mul") && (xa_list_len(as_) == 2)) {
            let a0 = nth(0, as_);
            let a1 = nth(1, as_);
            let sr0 = (if al_eq(xa_air_v_op_tag(a0), sym("var")) { sar_m.get(xa_air_v_op_arg1(a0)) } else { None });
            let sr1 = (if al_eq(xa_air_v_op_tag(a1), sym("var")) { sar_m.get(xa_air_v_op_arg1(a1)) } else { None });
            if ((!sr0.is_none()) && (tail(sr0) == 3)) {
                let s1 = xa_be_leaf_ut_sc_op(a1, sc_m);
                if s1.is_none() {
                    None
                } else {
                    vec![
                        xa_air_mk_inst(d_i64, "l.mul", vec![head(sr0), s1], None, src, None),
                        map_put(sc_m, dn, sym("scaled")),
                        b01_m,
                        sar_m,
                        ub_m
                    ]
                }
            } else if ((!sr1.is_none()) && (tail(sr1) == 3)) {
                let s0 = xa_be_leaf_ut_sc_op(a0, sc_m);
                if s0.is_none() {
                    None
                } else {
                    vec![
                        xa_air_mk_inst(d_i64, "l.mul", vec![s0, head(sr1)], None, src, None),
                        map_put(sc_m, dn, sym("scaled")),
                        b01_m,
                        sar_m,
                        ub_m
                    ]
                }
            } else {
                None
            }
        } else if ((op == "l.shl") &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i"))) {
            let s0 = xa_be_leaf_ut_sc_op(nth(0, as_), sc_m);
            let sh = xa_air_v_op_arg1(nth(1, as_));
            let u0 = xa_be_leaf_ut_op_ub(nth(0, as_), ub_m);
            let ub_ok = ((!u0.is_none()) && ((sh >= 1) && ((sh <= 30) && (u0 <= (1000000000000000 >> (sh & 63))))));
            if ((!s0.is_none()) && (aok.contains_key(dn) || al_truthy(&(ub_ok)))) {
                vec![
                    xa_air_mk_inst(d_i64, "l.shl", vec![s0, nth(1, as_)], None, src, None),
                    map_put(sc_m, dn, sym("scaled")),
                    b01_m,
                    sar_m,
                    (if al_truthy(&(ub_ok)) { map_put(ub_m, dn, al_wrap((u0 << (sh & 63)))) } else { ub_m })
                ]
            } else {
                None
            }
        } else if ((op == "l.sar") &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i"))) {
            let s0 = xa_be_leaf_ut_sc_op(nth(0, as_), sc_m);
            let sh = xa_air_v_op_arg1(nth(1, as_));
            if ((!s0.is_none()) && (sh >= 1) && (sh <= 60)) {
                vec![
                    xa_air_mk_inst(d_i64, "l.sar", vec![s0, nth(1, as_)], None, src, None),
                    map_put(sc_m, dn, sym("sar-tmp")),
                    b01_m,
                    map_put(sar_m, dn, cons(s0, sh)),
                    ub_m
                ]
            } else {
                None
            }
        } else {
            None
        }
    }
}

// local
fn xa_be_leaf_ut_rw_insts(insts: Val, i: Val, n: Val, sc_m: Val, b01_m: Val, sar_m: Val, ub_m: Val, aok: Val, acc: Val) -> Val {
    if (i >= n) {
        vec![reverse(acc), sc_m, b01_m, sar_m, ub_m]
    } else {
        let r = xa_be_leaf_ut_rw_inst(al_vec_ref(insts, i), sc_m, b01_m, sar_m, ub_m, aok);
        if r.is_none() {
            None
        } else {
            xa_be_leaf_ut_rw_insts(insts, al_wrap((i + 1)), n, nth(1, r), nth(2, r), nth(3, r), nth(4, r), aok, cons(nth(0, r), acc))
        }
    }
}

/// Emit initial `l.or x 0` alias instructions for peeled guard `l.val.bits` vars onto `acc`.
// local
fn xa_be_leaf_ut_alias_insts(aliases: Val, sc_m: Val, acc: Val) -> Val {
    if aliases.is_none() {
        cons(reverse(acc), sc_m)
    } else {
        let a = head(aliases);
        let dn = head(a);
        let pn = tail(a);
        let ins = xa_air_mk_inst(
            vec![vec![dn, "i64"]],
            "l.or",
            vec![vec![sym("var"), pn], vec![sym("imm-i"), 0]],
            None,
            None,
            None
        );
        xa_be_leaf_ut_alias_insts(tail(aliases), map_put(sc_m, dn, sym("scaled")), cons(ins, acc))
    }
}

/// Retype entry parameters `val -> i64` and seed `sc-m` with `'scaled`.
// local
fn xa_be_leaf_ut_retype_params(fps: Val, sc_m: Val, acc: Val) -> Val {
    if fps.is_none() {
        cons(reverse(acc), sc_m)
    } else {
        let pn = xa_air_v_param_name(head(fps));
        xa_be_leaf_ut_retype_params(tail(fps), map_put(sc_m, pn, sym("scaled")), cons(vec![pn, "i64", None], acc))
    }
}

// local
fn xa_be_leaf_ut_rw_blks(ord: Val, idx: Val, blks: Val, body_bid: Val, nfps: Val, al_insts: Val, sc_m: Val, b01_m: Val, sar_m: Val, ub_m: Val, aok: Val, acc: Val) -> Val {
    if ord.is_none() {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let b = head(ord);
        let blk = al_vec_ref(blks, b);
        let insts = xa_air_blk_insts(blk);
        let r = xa_be_leaf_ut_rw_insts(insts, 0, insts.len(), sc_m, b01_m, sar_m, ub_m, aok, None);
        if r.is_none() {
            None
        } else {
            let tm = xa_air_blk_term(blk);
            let top = xa_air_term_op(tm).to_string();
            let ta = xa_air_term_args(tm);
            let ret_ok = if (top == "ret") {
                (
                    (xa_list_len(ta) == 1) &&
                    (
                        al_eq(xa_air_v_op_tag(head(ta)), sym("var")) &&
                        al_eq((nth(1, r)).get(xa_air_v_op_arg1(head(ta))), sym("scaled"))
                    )
                )
            } else {
                true
            };
            if (!al_truthy(&(ret_ok))) {
                None
            } else {
                let is_e = (b == body_bid);
                let ni = if al_truthy(&(is_e)) {
                    xa_air_list_to_vec(xa_append_fast(al_insts, nth(0, r)))
                } else {
                    xa_air_list_to_vec(nth(0, r))
                };
                let nb = xa_air_mk_blk(
                    idx,
                    xa_air_blk_name(blk),
                    (if al_truthy(&(is_e)) { nfps } else { None }),
                    ni,
                    tm,
                    xa_air_blk_attrs(blk)
                );
                xa_be_leaf_ut_rw_blks(tail(ord), al_wrap((idx + 1)), blks, body_bid, nfps, None, nth(1, r), nth(2, r), nth(3, r), nth(4, r), aok, cons(nb, acc))
            }
        }
    }
}

// local
fn xa_be_leaf_ut_al_map(aliases: Val, m: Val) -> Val {
    if aliases.is_none() {
        m
    } else {
        xa_be_leaf_ut_al_map(tail(aliases), map_put(m, head(head(aliases)), tail(head(aliases))))
    }
}

/// Sound untagged `i64 -> i64` AIR-L specialization for pure-scalar `i64`/`int` leaf exports.
/// Eliminates entry fixnum guards, `shl 3`, `sar 3`, and `and -8` when bit-exactness is proven for all 61-bit inputs.
pub fn xa_be_leaf_untag_air(fn_: Val, params: Val, ret_ty: Val) -> Val {
    if (!(((ret_ty == "i64") || (ret_ty == "int")) &&
        al_truthy(&(xa_be_leaf_ut_params_i64_p(params))) &&
        al_truthy(&(xa_be_x64_leaf_air_ok_p(fn_, params, ret_ty))))) {
        None
    } else {
        let blks = xa_air_fn_blocks(fn_);
        let nb = blks.len();
        let bi = xa_air_fn_blkidx(fn_);
        let ic = xa_air_opt_l_ic_incnts(blks, 0, nb, bi, HashMap::new());
        let pl = xa_be_leaf_ut_peel(0, blks, bi, ic, HashMap::new(), 8, None);
        let body_bid = nth(0, pl);
        let aliases = reverse(nth(1, pl));
        let rc = xa_be_leaf_ut_reach(vec![body_bid], blks, bi, HashMap::new(), None);
        let ord = tail(rc);
        if (!(al_truthy(&(xa_be_leaf_ut_cfg_ok_p(ord, body_bid, blks))))) {
            None
        } else {
            let p_al = xa_be_leaf_ut_al_map(aliases, HashMap::new());
            let sc = xa_be_leaf_ut_scan_ord(ord, blks, HashMap::new(), HashMap::new());
            let db = xa_be_leaf_ut_dom_bnds(ord, blks, bi, ic, head(sc), p_al, HashMap::new());
            let aok = xa_be_leaf_ut_ord_aok(ord, blks, head(sc), p_al, tail(sc), db, HashMap::new());
            let pr = xa_be_leaf_ut_retype_params(xa_air_fn_params(fn_), HashMap::new(), None);
            let ar = xa_be_leaf_ut_alias_insts(aliases, tail(pr), None);
            let nblks = xa_be_leaf_ut_rw_blks(ord, 0, blks, body_bid, head(pr), head(ar), tail(ar), HashMap::new(), HashMap::new(), HashMap::new(), aok, None);
            if nblks.is_none() {
                None
            } else {
                let fn0 = xa_air_mk_fn(
                    xa_air_fn_name(fn_),
                    head(pr),
                    vec!["i64"],
                    0,
                    0,
                    nblks,
                    None,
                    None,
                    None,
                    vec!["noguard", "loop-opt"]
                );
                let fn1 = xa_air_opt_dce_fn(xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn0, nblks)));
                let fn2 = xa_be_leaf_untag_min_clamp_air(fn1);
                let chk = xa_air_verify_mod_opts(xa_air_mk_mod("untag_chk", None, vec![fn2], vec!["privileged"]), true);
                if al_truthy(&(head(chk))) {
                    fn2
                } else {
                    None
                }
            }
        }
    }
}

/// Build parameter-name set `pm` (`name -> t`) for an untagged `i64` leaf.
// local
fn xa_be_leaf_nnz_pmap(fps: Val, m: Val) -> Val {
    if fps.is_none() {
        m
    } else {
        xa_be_leaf_nnz_pmap(tail(fps), map_put(m, xa_air_v_param_name(head(fps)), true))
    }
}

/// True when every parameter name in `fps` appears in non-negative root set `nn`.
// local
fn xa_be_leaf_nnz_all_ps_p(fps: Val, nn: Val) -> Val {
    if fps.is_none() {
        true
    } else if nn.contains_key(xa_air_v_param_name(head(fps))) {
        xa_be_leaf_nnz_all_ps_p(tail(fps), nn)
    } else {
        None
    }
}

/// True when every root name in `rks` belongs to entry parameter map `pm` (rejects non-param `select`/`fxxor`/imm leaves).
// local
fn xa_be_leaf_nnz_roots_in_pm_p(rks: Val, pm: Val) -> Val {
    if rks.is_none() {
        true
    } else if pm.contains_key(head(rks)) {
        xa_be_leaf_nnz_roots_in_pm_p(tail(rks), pm)
    } else {
        None
    }
}

/// Find a conjunction `b1` var `cn` in `ks` of shape `(l.ge or_tree (i 0))` whose `l.or` leaves are EXACTLY the entry params `fps`.
// local
fn xa_be_leaf_nnz_find_ge0(ks: Val, fps: Val, pm: Val, bdef: Val) -> Val {
    if ks.is_none() {
        None
    } else {
        let cn = head(ks);
        let ci = bdef.get(cn);
        if ((!ci.is_none()) &&
            (xa_air_inst_op(ci).to_string() == "l.ge") &&
            (xa_list_len(xa_air_inst_args(ci)) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, xa_air_inst_args(ci))), sym("var")) &&
            (nth(1, xa_air_inst_args(ci)) == vec![sym("imm-i"), 0]) &&
            al_truthy(&({
                let nn = xa_be_leaf_ut_or_roots(vec![xa_air_v_op_arg1(nth(0, xa_air_inst_args(ci)))], bdef, bdef, HashMap::new(), HashMap::new());
                if al_truthy(&(xa_be_leaf_nnz_all_ps_p(fps, nn))) {
                    xa_be_leaf_nnz_roots_in_pm_p(map_keys(nn), pm)
                } else {
                    None
                }
            }))) {
            cn
        } else {
            xa_be_leaf_nnz_find_ge0(tail(ks), fps, pm, bdef)
        }
    }
}

/// Index param-vs-param `b <= a` comparisons in `ks` as `"b|a" -> cn`.
// local
fn xa_be_leaf_nnz_le_map(ks: Val, pm: Val, bdef: Val, m: Val) -> Val {
    if ks.is_none() {
        m
    } else {
        let cn = head(ks);
        let ci = bdef.get(cn);
        if ci.is_none() {
            xa_be_leaf_nnz_le_map(tail(ks), pm, bdef, m)
        } else {
            let op = xa_air_inst_op(ci).to_string();
            let as_ = xa_air_inst_args(ci);
            if ((op == "l.le") &&
                (xa_list_len(as_) == 2) &&
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
                pm.contains_key(xa_air_v_op_arg1(nth(0, as_))) &&
                pm.contains_key(xa_air_v_op_arg1(nth(1, as_)))) {
                xa_be_leaf_nnz_le_map(tail(ks), pm, bdef, map_put(m, concat(xa_air_v_op_arg1(nth(0, as_)), concat("|", xa_air_v_op_arg1(nth(1, as_)))), cn))
            } else if ((op == "l.ge") &&
                (xa_list_len(as_) == 2) &&
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
                pm.contains_key(xa_air_v_op_arg1(nth(0, as_))) &&
                pm.contains_key(xa_air_v_op_arg1(nth(1, as_)))) {
                xa_be_leaf_nnz_le_map(tail(ks), pm, bdef, map_put(m, concat(xa_air_v_op_arg1(nth(1, as_)), concat("|", xa_air_v_op_arg1(nth(0, as_)))), cn))
            } else {
                xa_be_leaf_nnz_le_map(tail(ks), pm, bdef, m)
            }
        }
    }
}

/// Match `(b <= a) && (c <= a - b)` where `a, b, c` are entry params in `[0, 2^60-1]` and `a - b` is single-use.
/// Returns `(list le-cn sub-vn sub-cn a b c)` or nil.
// local
fn xa_be_leaf_nnz_find_sub_le(ks: Val, pm: Val, lem: Val, bdef: Val, uc: Val) -> Val {
    if ks.is_none() {
        None
    } else {
        let cn = head(ks);
        let ci = bdef.get(cn);
        if ci.is_none() {
            xa_be_leaf_nnz_find_sub_le(tail(ks), pm, lem, bdef, uc)
        } else {
            let op = xa_air_inst_op(ci).to_string();
            let as_ = xa_air_inst_args(ci);
            let pr = (if ((op == "l.le") &&
                (xa_list_len(as_) == 2) &&
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
                pm.contains_key(xa_air_v_op_arg1(nth(0, as_)))) { cons(xa_air_v_op_arg1(nth(0, as_)), xa_air_v_op_arg1(nth(1, as_))) } else { (if ((op == "l.ge") &&
                (xa_list_len(as_) == 2) &&
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
                pm.contains_key(xa_air_v_op_arg1(nth(1, as_)))) { cons(xa_air_v_op_arg1(nth(1, as_)), xa_air_v_op_arg1(nth(0, as_))) } else { None }) });
            let si = (if ((!pr.is_none()) && (uc.get(tail(pr)) == 1)) { bdef.get(tail(pr)) } else { None });
            if ((!si.is_none()) &&
                (xa_air_inst_op(si).to_string() == "l.sub") &&
                (xa_list_len(xa_air_inst_args(si)) == 2) &&
                al_eq(xa_air_v_op_tag(nth(0, xa_air_inst_args(si))), sym("var")) &&
                al_eq(xa_air_v_op_tag(nth(1, xa_air_inst_args(si))), sym("var"))) {
                let a = xa_air_v_op_arg1(nth(0, xa_air_inst_args(si)));
                let b = xa_air_v_op_arg1(nth(1, xa_air_inst_args(si)));
                let le_cn = if (pm.contains_key(a) && pm.contains_key(b)) {
                    lem.get(concat(b, concat("|", a)))
                } else {
                    None
                };
                if (!le_cn.is_none()) {
                    vec![le_cn, tail(pr), cn, a, b, head(pr)]
                } else {
                    xa_be_leaf_nnz_find_sub_le(tail(ks), pm, lem, bdef, uc)
                }
            } else {
                xa_be_leaf_nnz_find_sub_le(tail(ks), pm, lem, bdef, uc)
            }
        }
    }
}

/// Rewrite single-block untagged conjunction under proven `0 <= param < 2^60`, dropping constant-true terms.
// local
fn xa_be_leaf_nnz_rw_insts(insts: Val, i: Val, n: Val, trues: Val, sub_m: Val, acc: Val) -> Val {
    if (i >= n) {
        reverse(acc)
    } else {
        let ins = al_vec_ref(insts, i);
        let ds = xa_air_inst_dsts(ins);
        let dn = (if (pairp(ds) && tail(ds).is_none()) { xa_air_v_dst_name(head(ds)) } else { None });
        let op = xa_air_inst_op(ins).to_string();
        let as_ = xa_air_inst_args(ins);
        let src = xa_air_inst_src(ins);
        if ((!dn.is_none()) && trues.contains_key(dn)) {
            xa_be_leaf_nnz_rw_insts(insts, al_wrap((i + 1)), n, trues, sub_m, acc)
        } else if ((!dn.is_none()) && (!sub_m.is_none()) && (dn == nth(1, sub_m))) {
            xa_be_leaf_nnz_rw_insts(insts, al_wrap((i + 1)), n, trues, sub_m, cons(
                xa_air_mk_inst(
                    ds,
                    "l.add",
                    vec![vec![sym("var"), nth(4, sub_m)], vec![sym("var"), nth(5, sub_m)]],
                    None,
                    src,
                    None
                ),
                acc
            ))
        } else if ((!dn.is_none()) && (!sub_m.is_none()) && (dn == nth(2, sub_m))) {
            xa_be_leaf_nnz_rw_insts(insts, al_wrap((i + 1)), n, trues, sub_m, cons(
                xa_air_mk_inst(
                    ds,
                    "l.le",
                    vec![vec![sym("var"), nth(1, sub_m)], vec![sym("var"), nth(3, sub_m)]],
                    None,
                    src,
                    None
                ),
                acc
            ))
        } else if ((!dn.is_none()) &&
            (op == "l.zext") &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) &&
            trues.contains_key(xa_air_v_op_arg1(nth(1, as_)))) {
            xa_be_leaf_nnz_rw_insts(insts, al_wrap((i + 1)), n, map_put(trues, dn, true), sub_m, acc)
        } else if ((!dn.is_none()) &&
            (op == "l.and") &&
            (xa_list_len(as_) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var"))) {
            let t0 = trues.contains_key(xa_air_v_op_arg1(nth(0, as_)));
            let t1 = trues.contains_key(xa_air_v_op_arg1(nth(1, as_)));
            if (al_truthy(&(t0)) && al_truthy(&(t1))) {
                xa_be_leaf_nnz_rw_insts(insts, al_wrap((i + 1)), n, map_put(trues, dn, true), sub_m, cons(
                    xa_air_mk_inst(ds, "l.or", vec![vec![sym("imm-i"), 1], vec![sym("imm-i"), 0]], None, src, None),
                    acc
                ))
            } else if al_truthy(&(t0)) {
                xa_be_leaf_nnz_rw_insts(insts, al_wrap((i + 1)), n, trues, sub_m, cons(xa_air_mk_inst(ds, "l.or", vec![nth(1, as_), vec![sym("imm-i"), 0]], None, src, None), acc))
            } else if al_truthy(&(t1)) {
                xa_be_leaf_nnz_rw_insts(insts, al_wrap((i + 1)), n, trues, sub_m, cons(xa_air_mk_inst(ds, "l.or", vec![nth(0, as_), vec![sym("imm-i"), 0]], None, src, None), acc))
            } else {
                xa_be_leaf_nnz_rw_insts(insts, al_wrap((i + 1)), n, trues, sub_m, cons(ins, acc))
            }
        } else {
            xa_be_leaf_nnz_rw_insts(insts, al_wrap((i + 1)), n, trues, sub_m, cons(ins, acc))
        }
    }
}

/// Match clamp `(l.select c_hi (i 0) (l.select c_lo (i C) expr))` (or 1-sided) and return `(list sel-lo-vn C expr-vn y-vn M)` or nil
/// when `y <= M => expr >= C` holds without 64-bit signed overflow for all 61-bit fixnums `y in [-2^60, 2^60-1]`.
// local
fn xa_be_leaf_mc_match_clamp(vn: Val, bdef: Val) -> Val {
    let si = bdef.get(vn);
    if (!((!si.is_none()) &&
        (xa_air_inst_op(si).to_string() == "l.select") &&
        (xa_list_len(xa_air_inst_args(si)) == 3))) {
        None
    } else {
        let as_ = xa_air_inst_args(si);
        let a1 = nth(1, as_);
        let a2 = nth(2, as_);
        let lo_vn = (if ((a1 == vec![sym("imm-i"), 0]) && al_eq(xa_air_v_op_tag(a2), sym("var"))) { xa_air_v_op_arg1(a2) } else { (if ((a2 == vec![sym("imm-i"), 0]) && al_eq(xa_air_v_op_tag(a1), sym("var"))) { xa_air_v_op_arg1(a1) } else { None }) });
        let li = (if lo_vn.is_none() { None } else { bdef.get(lo_vn) });
        if (!((!li.is_none()) &&
            (xa_air_inst_op(li).to_string() == "l.select") &&
            (xa_list_len(xa_air_inst_args(li)) == 3))) {
            None
        } else {
            let la = xa_air_inst_args(li);
            let cv = if al_eq(xa_air_v_op_tag(nth(0, la)), sym("var")) {
                bdef.get(xa_air_v_op_arg1(nth(0, la)))
            } else {
                None
            };
            let cop = (if cv.is_none() { "" } else { xa_air_inst_op(cv).to_string() });
            let cas = (if cv.is_none() { None } else { xa_air_inst_args(cv) });
            let ym = (if ((cop == "l.le") &&
                (xa_list_len(cas) == 2) &&
                al_eq(xa_air_v_op_tag(nth(0, cas)), sym("var")) &&
                al_eq(xa_air_v_op_tag(nth(1, cas)), sym("imm-i"))) { cons(xa_air_v_op_arg1(nth(0, cas)), xa_air_v_op_arg1(nth(1, cas))) } else { (if ((cop == "l.lt") &&
                (xa_list_len(cas) == 2) &&
                al_eq(xa_air_v_op_tag(nth(0, cas)), sym("var")) &&
                al_eq(xa_air_v_op_tag(nth(1, cas)), sym("imm-i"))) { cons(xa_air_v_op_arg1(nth(0, cas)), (xa_air_v_op_arg1(nth(1, cas)) - 1)) } else { None }) });
            if ((!ym.is_none()) &&
                al_eq(xa_air_v_op_tag(nth(1, la)), sym("imm-i")) &&
                al_eq(xa_air_v_op_tag(nth(2, la)), sym("var"))) {
                vec![lo_vn, xa_air_v_op_arg1(nth(1, la)), xa_air_v_op_arg1(nth(2, la)), head(ym), tail(ym)]
            } else {
                None
            }
        }
    }
}

/// True when `ev` is `(l.sar (l.sub (i K) y) (i S))` with `S in 0..60`, `|K| <= 1e12`, and `(K - M) >> S >= C` (monotone decreasing in `y`).
// local
fn xa_be_leaf_mc_sar_ge_p(ev: Val, y: Val, m: Val, c: Val, bdef: Val) -> Val {
    let ei = bdef.get(ev);
    if (!((!ei.is_none()) &&
        (xa_air_inst_op(ei).to_string() == "l.sar") &&
        (xa_list_len(xa_air_inst_args(ei)) == 2) &&
        al_eq(xa_air_v_op_tag(nth(0, xa_air_inst_args(ei))), sym("var")) &&
        al_eq(xa_air_v_op_tag(nth(1, xa_air_inst_args(ei))), sym("imm-i")))) {
        None
    } else {
        let s = xa_air_v_op_arg1(nth(1, xa_air_inst_args(ei)));
        let di = bdef.get(xa_air_v_op_arg1(nth(0, xa_air_inst_args(ei))));
        if ((s >= 0) &&
            (s <= 30) &&
            (!di.is_none()) &&
            (xa_air_inst_op(di).to_string() == "l.sub") &&
            (xa_list_len(xa_air_inst_args(di)) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, xa_air_inst_args(di))), sym("imm-i")) &&
            (nth(1, xa_air_inst_args(di)) == vec![sym("var"), y])) {
            let k = xa_air_v_op_arg1(nth(0, xa_air_inst_args(di)));
            (
                (k >= -1000000000000) &&
                (
                    (k <= 1000000000000) &&
                    (
                        (m >= -1000000000000) &&
                        ((m <= 1000000000000) && (((k - m) >= 0) && (((k - m) >> (s & 63)) >= c)))
                    )
                )
            )
        } else {
            None
        }
    }
}

/// Proven upper bound `hi` for a clamped variable `vn` of shape `(select (x >= H) 0 (select (x <= L) C expr))`, or nil.
// local
fn xa_be_leaf_mc_clamp_hi(vn: Val, bdef: Val) -> Val {
    let si = bdef.get(vn);
    let mc = xa_be_leaf_mc_match_clamp(vn, bdef);
    if (si.is_none() || mc.is_none() || (!(nth(1, xa_air_inst_args(si)) == vec![sym("imm-i"), 0]))) {
        None
    } else {
        let sa = xa_air_inst_args(si);
        let cv = if al_eq(xa_air_v_op_tag(nth(0, sa)), sym("var")) {
            bdef.get(xa_air_v_op_arg1(nth(0, sa)))
        } else {
            None
        };
        let cop = (if cv.is_none() { "" } else { xa_air_inst_op(cv).to_string() });
        let cas = (if cv.is_none() { None } else { xa_air_inst_args(cv) });
        let c = nth(1, mc);
        let ev = nth(2, mc);
        let x = nth(3, mc);
        let l = nth(4, mc);
        let h = (if ((cop == "l.ge") &&
            (xa_list_len(cas) == 2) &&
            (nth(0, cas) == vec![sym("var"), x]) &&
            al_eq(xa_air_v_op_tag(nth(1, cas)), sym("imm-i"))) { xa_air_v_op_arg1(nth(1, cas)) } else { (if ((cop == "l.gt") &&
            (xa_list_len(cas) == 2) &&
            (nth(0, cas) == vec![sym("var"), x]) &&
            al_eq(xa_air_v_op_tag(nth(1, cas)), sym("imm-i"))) { (xa_air_v_op_arg1(nth(1, cas)) + 1) } else { None }) });
        if (h.is_none() || (c < 0) || (l >= h) || ((h - l) < 1) || ((h - l) > 1000000)) {
            None
        } else {
            let ei = bdef.get(ev);
            let eop = (if ei.is_none() { "" } else { xa_air_inst_op(ei).to_string() });
            let eas = (if ei.is_none() { None } else { xa_air_inst_args(ei) });
            let e_hi = (if ((eop == "l.add") &&
                (xa_list_len(eas) == 2) &&
                al_eq(xa_air_v_op_tag(nth(0, eas)), sym("var")) &&
                al_eq(xa_air_v_op_tag(nth(1, eas)), sym("var"))) { {
                let v0 = xa_air_v_op_arg1(nth(0, eas));
                let v1 = xa_air_v_op_arg1(nth(1, eas));
                let s0 = bdef.get(v0);
                let s1 = bdef.get(v1);
                let pr = (if ((!s0.is_none()) &&
                    (xa_air_inst_op(s0).to_string() == "l.shl") &&
                    (nth(0, xa_air_inst_args(s0)) == vec![sym("var"), v1]) &&
                    al_eq(xa_air_v_op_tag(nth(1, xa_air_inst_args(s0))), sym("imm-i"))) { cons(v1, xa_air_v_op_arg1(nth(1, xa_air_inst_args(s0)))) } else { (if ((!s1.is_none()) &&
                    (xa_air_inst_op(s1).to_string() == "l.shl") &&
                    (nth(0, xa_air_inst_args(s1)) == vec![sym("var"), v0]) &&
                    al_eq(xa_air_v_op_tag(nth(1, xa_air_inst_args(s1))), sym("imm-i"))) { cons(v0, xa_air_v_op_arg1(nth(1, xa_air_inst_args(s1)))) } else { None }) });
                let di = (if pr.is_none() { None } else { bdef.get(head(pr)) });
                if ((!pr.is_none()) &&
                    (tail(pr) >= 1) &&
                    (tail(pr) <= 20) &&
                    (!di.is_none()) &&
                    (xa_air_inst_op(di).to_string() == "l.sub") &&
                    (nth(0, xa_air_inst_args(di)) == vec![sym("imm-i"), h]) &&
                    (nth(1, xa_air_inst_args(di)) == vec![sym("var"), x])) {
                    ((h - (l + 1)) * (al_wrap((1 << (tail(pr) & 63))) + 1))
                } else {
                    None
                }
            } } else { (if ((eop == "l.mul") &&
                (xa_list_len(eas) == 2) &&
                al_eq(xa_air_v_op_tag(nth(0, eas)), sym("var")) &&
                al_eq(xa_air_v_op_tag(nth(1, eas)), sym("imm-i"))) { {
                let di = bdef.get(xa_air_v_op_arg1(nth(0, eas)));
                let k = xa_air_v_op_arg1(nth(1, eas));
                if ((k >= 0) &&
                    (k <= 1000000) &&
                    (!di.is_none()) &&
                    (xa_air_inst_op(di).to_string() == "l.sub") &&
                    (nth(0, xa_air_inst_args(di)) == vec![sym("imm-i"), h]) &&
                    (nth(1, xa_air_inst_args(di)) == vec![sym("var"), x])) {
                    ((h - (l + 1)) * k)
                } else {
                    None
                }
            } } else { (if al_truthy(&(xa_be_leaf_mc_sar_ge_p(ev, x, l, 0, bdef))) { {
                let di = bdef.get(xa_air_v_op_arg1(nth(0, eas)));
                let s = xa_air_v_op_arg1(nth(1, eas));
                let k = xa_air_v_op_arg1(nth(0, xa_air_inst_args(di)));
                if (k == h) {
                    ((h - (l + 1)) >> (s & 63))
                } else {
                    None
                }
            } } else { None }) }) });
            if ((!e_hi.is_none()) && (e_hi <= c)) {
                c
            } else {
                None
            }
        }
    }
}

/// Rewrite a single-block untagged leaf returning `min(A, B)` to drop a redundant upper clamp `B_lo = (select (y <= M) C expr)`
/// when `A <= C` is proven and `y <= M => expr >= C` without overflow across all 61-bit fixnums.
// local
fn xa_be_leaf_mc_rw_insts(insts: Val, i: Val, n: Val, drop_vn: Val, repl_vn: Val, acc: Val) -> Val {
    if (i >= n) {
        reverse(acc)
    } else {
        let ins = al_vec_ref(insts, i);
        let ds = xa_air_inst_dsts(ins);
        let dn = (if (pairp(ds) && tail(ds).is_none()) { xa_air_v_dst_name(head(ds)) } else { None });
        if (dn == drop_vn) {
            xa_be_leaf_mc_rw_insts(insts, al_wrap((i + 1)), n, drop_vn, repl_vn, cons(
                xa_air_mk_inst(
                    ds,
                    "l.or",
                    vec![vec![sym("var"), repl_vn], vec![sym("imm-i"), 0]],
                    None,
                    xa_air_inst_src(ins),
                    None
                ),
                acc
            ))
        } else {
            xa_be_leaf_mc_rw_insts(insts, al_wrap((i + 1)), n, drop_vn, repl_vn, cons(ins, acc))
        }
    }
}

// local
fn xa_be_leaf_untag_min_clamp_air(fn_: Val) -> Val {
    let blks = xa_air_fn_blocks(fn_);
    if (!(blks.len() == 1)) {
        fn_
    } else {
        let blk = blks[0];
        let tm = xa_air_blk_term(blk);
        let top = (if tm.is_none() { "" } else { xa_air_term_op(tm).to_string() });
        let ta = (if tm.is_none() { None } else { xa_air_term_args(tm) });
        if (!((top == "ret") && (xa_list_len(ta) == 1) && al_eq(xa_air_v_op_tag(head(ta)), sym("var")))) {
            fn_
        } else {
            let rv = xa_air_v_op_arg1(head(ta));
            let insts = xa_air_blk_insts(blk);
            let n = insts.len();
            let sc = xa_be_leaf_ut_scan_insts(insts, 0, n, HashMap::new(), HashMap::new());
            let bdef = head(sc);
            let uc = xa_be_leaf_ut_add_uc(ta, tail(sc));
            let ri = bdef.get(rv);
            if (!((!ri.is_none()) &&
                (xa_air_inst_op(ri).to_string() == "l.select") &&
                (xa_list_len(xa_air_inst_args(ri)) == 3) &&
                al_eq(xa_air_v_op_tag(nth(0, xa_air_inst_args(ri))), sym("var")) &&
                al_eq(xa_air_v_op_tag(nth(1, xa_air_inst_args(ri))), sym("var")) &&
                al_eq(xa_air_v_op_tag(nth(2, xa_air_inst_args(ri))), sym("var")))) {
                fn_
            } else {
                let ra = xa_air_inst_args(ri);
                let cvn = xa_air_v_op_arg1(nth(0, ra));
                let a = xa_air_v_op_arg1(nth(1, ra));
                let b = xa_air_v_op_arg1(nth(2, ra));
                let ci = bdef.get(cvn);
                let cop = (if ci.is_none() { "" } else { xa_air_inst_op(ci).to_string() });
                let cas = (if ci.is_none() { None } else { xa_air_inst_args(ci) });
                let min_p = (
                    (!(a == b)) &&
                    (
                        (uc.get(cvn) == 1) &&
                        (
                            (
                                ((cop == "l.lt") || (cop == "l.le")) &&
                                ((nth(0, cas) == vec![sym("var"), a]) && (nth(1, cas) == vec![sym("var"), b]))
                            ) ||
                            (
                                ((cop == "l.gt") || (cop == "l.ge")) &&
                                ((nth(0, cas) == vec![sym("var"), b]) && (nth(1, cas) == vec![sym("var"), a]))
                            )
                        )
                    )
                );
                let ha = (if (al_truthy(&(min_p)) && (uc.get(b) == 2)) { xa_be_leaf_mc_clamp_hi(a, bdef) } else { None });
                let mb = (if (!ha.is_none()) { xa_be_leaf_mc_match_clamp(b, bdef) } else { None });
                let hit_b = if ((!mb.is_none()) &&
                        (uc.get(nth(0, mb)) == 1) &&
                        (ha <= nth(1, mb)) &&
                        al_truthy(&(xa_be_leaf_mc_sar_ge_p(nth(2, mb), nth(3, mb), nth(4, mb), nth(1, mb), bdef)))) {
                    cons(nth(0, mb), nth(2, mb))
                } else {
                    None
                };
                let hb = if (al_truthy(&(min_p)) && hit_b.is_none() && (uc.get(a) == 2)) {
                    xa_be_leaf_mc_clamp_hi(b, bdef)
                } else {
                    None
                };
                let ma = (if (!hb.is_none()) { xa_be_leaf_mc_match_clamp(a, bdef) } else { None });
                let hit = (if (!hit_b.is_none()) { hit_b } else { (if ((!ma.is_none()) &&
                    (uc.get(nth(0, ma)) == 1) &&
                    (hb <= nth(1, ma)) &&
                    al_truthy(&(xa_be_leaf_mc_sar_ge_p(nth(2, ma), nth(3, ma), nth(4, ma), nth(1, ma), bdef)))) { cons(nth(0, ma), nth(2, ma)) } else { None }) });
                if hit.is_none() {
                    fn_
                } else {
                    let ni = xa_air_list_to_vec(xa_be_leaf_mc_rw_insts(insts, 0, n, head(hit), tail(hit), None));
                    let nblk = xa_air_mk_blk(0, xa_air_blk_name(blk), xa_air_blk_params(blk), ni, tm, xa_air_blk_attrs(blk));
                    let nblks = xa_air_list_to_vec(vec![nblk]);
                    let fn0 = xa_air_mk_fn(
                        xa_air_fn_name(fn_),
                        xa_air_fn_params(fn_),
                        xa_air_fn_rets(fn_),
                        0,
                        0,
                        nblks,
                        None,
                        None,
                        None,
                        xa_air_fn_attrs(fn_)
                    );
                    let fn1 = xa_air_opt_dce_fn(xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn0, nblks)));
                    let chk = xa_air_verify_mod_opts(xa_air_mk_mod("untag_mc_chk", None, vec![fn1], vec!["privileged"]), true);
                    if al_truthy(&(head(chk))) {
                        fn1
                    } else {
                        fn_
                    }
                }
            }
        }
    }
}

/// Specialize a single-block untagged `i64 -> i64` leaf whose return is an AND-conjunction requiring every param `>= 0`
/// (so any negative arg returns `0` in the caller's entry guard, and inside the hot body every param lies in `[0, 2^60-1]`).
/// Also rewrites `(b <= a) && (c <= a - b)` -> `(b + c <= a)` (zero overflow since `b + c <= 2^61 - 2 < 2^63`). Returns new fn or nil.
pub fn xa_be_leaf_untag_nnz_air(fn_: Val) -> Val {
    let blks = xa_air_fn_blocks(fn_);
    let fps = xa_air_fn_params(fn_);
    if ((!(blks.len() == 1)) || fps.is_none()) {
        None
    } else {
        let blk = blks[0];
        let tm = xa_air_blk_term(blk);
        let top = (if tm.is_none() { "" } else { xa_air_term_op(tm).to_string() });
        let ta = (if tm.is_none() { None } else { xa_air_term_args(tm) });
        if (!((top == "ret") && (xa_list_len(ta) == 1) && al_eq(xa_air_v_op_tag(head(ta)), sym("var")))) {
            None
        } else {
            let rv = xa_air_v_op_arg1(head(ta));
            let insts = xa_air_blk_insts(blk);
            let n = insts.len();
            let sc = xa_be_leaf_ut_scan_insts(insts, 0, n, HashMap::new(), HashMap::new());
            let bdef = head(sc);
            let uc = xa_be_leaf_ut_add_uc(ta, tail(sc));
            let cs = xa_be_leaf_ut_and_cs(vec![rv], rv, bdef, uc, HashMap::new());
            let ks = map_keys(cs);
            let pm = xa_be_leaf_nnz_pmap(fps, HashMap::new());
            let nn_c = (if (cs.len() >= 2) { xa_be_leaf_nnz_find_ge0(ks, fps, pm, bdef) } else { None });
            if nn_c.is_none() {
                None
            } else {
                let lem = xa_be_leaf_nnz_le_map(ks, pm, bdef, HashMap::new());
                let sub_m = xa_be_leaf_nnz_find_sub_le(ks, pm, lem, bdef, uc);
                let trues0 = map_put(HashMap::new(), nn_c, true);
                let trues = (if sub_m.is_none() { trues0 } else { map_put(trues0, nth(0, sub_m), true) });
                let ni = xa_air_list_to_vec(xa_be_leaf_nnz_rw_insts(insts, 0, n, trues, sub_m, None));
                let nblk = xa_air_mk_blk(0, xa_air_blk_name(blk), xa_air_blk_params(blk), ni, tm, xa_air_blk_attrs(blk));
                let nblks = xa_air_list_to_vec(vec![nblk]);
                let fn0 = xa_air_mk_fn(
                    xa_air_fn_name(fn_),
                    fps,
                    xa_air_fn_rets(fn_),
                    0,
                    0,
                    nblks,
                    None,
                    None,
                    None,
                    xa_air_fn_attrs(fn_)
                );
                let fn1 = xa_air_opt_dce_fn(xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn0, nblks)));
                let chk = xa_air_verify_mod_opts(xa_air_mk_mod("untag_nnz_chk", None, vec![fn1], vec!["privileged"]), true);
                if al_truthy(&(head(chk))) {
                    fn1
                } else {
                    None
                }
            }
        }
    }
}

/// Try compiling an untagged x86-64 leaf clone; returns `(cons mir nn-zero-p)` (preferring `nn-zero` when proven
/// and `params <= 5`, matching the freestanding `nn-fast-p` entry filter) or nil.
pub fn xa_be_x64_leaf_untag_clone_try_ex(d: Val, flbl: Val, idx: Val, td: Val) -> Val {
    let params = xa_ffi_exp_params(d);
    let ret_ty = xa_ffi_exp_ret(d).to_string();
    let c_sym = xa_ffi_exp_c_sym(d);
    let win64_p = (if (!td.is_none()) { xa_tgt_win64_abi_p(td) } else { None });
    let hit = idx.get(flbl);
    if (pairp(hit) &&
        (!al_truthy(&(win64_p))) &&
        al_truthy(&(xa_be_x64_leaf_sig_ok_td_p(params, ret_ty, None, 0, 0))) &&
        (string_downcase(xa_air_fn_name(head(hit)).to_string()) == string_downcase(xa_ffi_exp_alien_fn(d).to_string()))) {
        let lfn = xa_be_leaf_untag_air(head(hit), params, ret_ty);
        if lfn.is_none() {
            None
        } else {
            let nnz = (if (xa_list_len(params) <= 5) { xa_be_leaf_untag_nnz_air(lfn) } else { None });
            let cl_nnz = if nnz.is_none() {
                None
            } else {
                xa_be_x64_leaf_compile_clone_opts(nnz, flbl, c_sym, params, "void", None, td, true)
            };
            if (!cl_nnz.is_none()) {
                cons(cl_nnz, true)
            } else {
                let cl = xa_be_x64_leaf_compile_clone_opts(lfn, flbl, c_sym, params, "void", None, td, true);
                if cl.is_none() {
                    None
                } else {
                    cons(cl, None)
                }
            }
        }
    } else {
        None
    }
}

/// Try compiling an untagged AArch64 leaf clone (no `lsl #3` on args, no `asr #3` on return); returns MIR or nil.
pub fn xa_be_a64_leaf_untag_clone_try(d: Val, flbl: Val, idx: Val) -> Val {
    let params = xa_ffi_exp_params(d);
    let ret_ty = xa_ffi_exp_ret(d).to_string();
    let c_sym = xa_ffi_exp_c_sym(d);
    let hit = (if idx.is_none() { None } else { idx.get(flbl) });
    if (pairp(hit) &&
        al_truthy(&(xa_be_a64_leaf_sig_ok_p(params, ret_ty, 0))) &&
        (string_downcase(xa_air_fn_name(head(hit)).to_string()) == string_downcase(xa_ffi_exp_alien_fn(d).to_string()))) {
        let lfn = xa_be_leaf_untag_air(head(hit), params, ret_ty);
        if lfn.is_none() {
            None
        } else {
            xa_be_a64_leaf_compile_clone_opts(lfn, flbl, c_sym, params, "void", true)
        }
    } else {
        None
    }
}

