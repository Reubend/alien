// [Alien pure view (rust) | 49 fns, 0 structs | 0 effectful]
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

/// Helper for AIR negative MIR cases: wraps insts in (xa-air-mir-dump "neg" nil nil ((fn-lbl meta-ngc 80 t insts)))
// macro
pub fn xav_amir_neg(name: Val, fn_lbl: Val, meta_ngc: Val, noguard: Val, insts: Val) -> Val {
    vec![sym("cons"), name, vec![sym("list"), vec![sym("quote"), sym("xa-air-mir-dump")], "neg", None, None, vec![sym("list"), vec![sym("list"), fn_lbl, meta_ngc, 80, noguard, vec![sym("list"), unquote_splicing(insts)]]]]]
}

/// Packed slot-13 (`cd`, 56 unsigned bits) R2-03 field accessors, kept outside `fpm` so empty-`fpm` fast paths survive.
/// Layout: bits 0..15 dead, 16..19 mv, 20 clob-spill, 21..36 adr (ex-k56), 37..52 ptr60 (ex-k60), 53..55 k57/k58/k59.
// macro
pub fn xav_cd_adr(cd: Val) -> Val {
    vec![sym("fxand"), vec![sym("fxshr"), cd, 21], 65535]
}

/// Known non-nil non-fixnum GPR mask (ex-fpm key 60, bits 37..52) of packed state slot-13 word `cd`.
// macro
pub fn xav_cd_ptr60(cd: Val) -> Val {
    vec![sym("fxand"), vec![sym("fxshr"), cd, 37], 65535]
}

/// Sticky XMM address-taint bit (ex-fpm key 57, bit 53) of packed state slot-13 word `cd`.
// macro
pub fn xav_cd_k57_p(cd: Val) -> Val {
    vec![sym("not"), vec![sym("fx="), vec![sym("fxand"), cd, 9007199254740992], 0]]
}

/// Sticky profiling-counter address-taint bit (ex-fpm key 58, bit 54) of packed state slot-13 word `cd`.
// macro
pub fn xav_cd_k58_p(cd: Val) -> Val {
    vec![sym("not"), vec![sym("fx="), vec![sym("fxand"), cd, 18014398509481984], 0]]
}

/// Sticky writable-TC-word address-taint bit (ex-fpm key 59, bit 55) of packed state slot-13 word `cd`.
// macro
pub fn xav_cd_k59_p(cd: Val) -> Val {
    vec![sym("not"), vec![sym("fx="), vec![sym("fxand"), cd, 36028797018963968], 0]]
}

/// Function-constant flag (bit 56) enabling `ptr60` / `'nfx-nil` refinement only when the function can consume it.
// macro
pub fn xav_cd_np60_p(cd: Val) -> Val {
    vec![sym("not"), vec![sym("fx="), vec![sym("fxand"), cd, 72057594037927936], 0]]
}

/// Clear GPR bits `mask` from the `adr` lane (bits 21..36) of packed slot-13 word `cd`.
// macro
pub fn xav_cd_clr_adr(cd: Val, mask: Val) -> Val {
    vec![sym("fxand"), cd, vec![sym("fxxor"), vec![sym("fxshl"), mask, 21], -1]]
}

/// Clear GPR bits `mask` from the `ptr60` lane (bits 37..52) of packed slot-13 word `cd`.
// macro
pub fn xav_cd_clr_ptr60(cd: Val, mask: Val) -> Val {
    vec![sym("fxand"), cd, vec![sym("fxxor"), vec![sym("fxshl"), mask, 37], -1]]
}

/// True when GPR `r` is proven on every path to hold the exact 64-bit constant 7 (`nil` / raw integer 7, never a heap
/// pointer), stored in bits 16..31 of slot-9 `nfx` (joined by `fxand` at CFG merges).
// macro
pub fn xav_nilm_p(nfx: Val, r: Val) -> Val {
    vec![sym("not"), vec![sym("fx="), vec![sym("fxand"), vec![sym("fxshr"), nfx, 16], vec![sym("xav-bitm"), r]], 0]]
}

/// Packed slot-9 (`nfx`) bit for aligned frame slot `roff` in `[-232..-16]` (slots 0..27 in bits 32..59), else 0.
// local
fn xav_nilsm_bit(roff: i64) -> i64 {
    if (((roff & 7) == 0) && (roff <= -16) && (roff >= -232)) {
        al_wrap((1 << (al_wrap((32 + (al_wrap((-16 - roff)) >> 3))) & 63)))
    } else {
        0
    }
}

/// True when aligned frame slot `[rbp + roff]` is proven on every path to hold exact constant 7 (`nilsm` bits 32..59).
pub fn xav_nilsm_p(nfx: i64, roff: i64) -> bool {
    let b = xav_nilsm_bit(roff);
    ((!(b == 0)) && (!((nfx & b) == 0)))
}

/// Set or clear GPR `r`'s MUST-constant-7 bit (bits 16..31) in `nfx`, never marking rsp (4) or rbp (5).
pub fn xav_nilm_put(nfx: i64, r: i64, flag: bool) -> i64 {
    let b = al_wrap((xav_bitm(r) << 16));
    if (al_truthy(&(flag)) && (!(r == 4)) && (!(r == 5))) {
        (nfx | b)
    } else {
        (nfx & (b ^ -1))
    }
}

/// Set or clear aligned frame slot `roff`'s MUST-constant-7 bit (bits 32..59) in `nfx`.
pub fn xav_nilsm_put(nfx: i64, roff: i64, flag: bool) -> i64 {
    let b = xav_nilsm_bit(roff);
    if (b == 0) {
        nfx
    } else if al_truthy(&(flag)) {
        (nfx | b)
    } else {
        (nfx & (b ^ -1))
    }
}

/// Tail-recursive loop clearing `nilsm` bits for aligned frame slots `o` in `[o, hi)` up to `-16`.
// local
fn xav_nilsm_clr_range_loop(nfx: i64, o: i64, hi: i64) -> i64 {
    if ((o >= hi) || (o > -16)) {
        nfx
    } else {
        xav_nilsm_clr_range_loop((nfx & (xav_nilsm_bit(o) ^ -1)), al_wrap((o + 8)), hi)
    }
}

/// Clear every `nilsm` bit whose 8-byte frame slot `[off, off+8)` overlaps `[lo, hi)`.
pub fn xav_nilsm_clr_range(nfx: i64, lo: i64, hi: i64) -> i64 {
    if (((nfx >> 32) == 0) || (lo >= hi) || (lo >= -8) || (hi <= -232)) {
        nfx
    } else {
        let o0 = xav_align_down_8(lo);
        xav_nilsm_clr_range_loop(nfx, (if (o0 < -232) { -232 } else { o0 }), hi)
    }
}

/// Clear `nilsm` bits for each rbp-relative offset in `slots` (used when a fixnum-guard refines a frame slot to `'fx`).
pub fn xav_nilsm_clr_slots(slots: XaiIntList, nfx: i64) -> i64 {
    if (slots.is_none() || ((nfx >> 32) == 0)) {
        nfx
    } else {
        xav_nilsm_clr_slots(tail(slots), xav_nilsm_put(nfx, head(slots), None))
    }
}

/// Clear both MAY-`nfx` (bits 0..15) and MUST-`nilm` (bits 16..31) for GPR mask `m`, preserving frame `nilsm` (bits 32..59).
pub fn xav_nfx_clr_mask(nfx: i64, m: i64) -> i64 {
    let m16 = (m & 65535);
    (nfx & ((m16 | al_wrap((m16 << 16))) ^ -1))
}

/// Join two packed slot-9 `nfx` words at a CFG merge: MAY `nfx` (0..15) unites (`fxor`), MUST `nilm`/`nilsm` (16..59) intersects (`fxand`).
pub fn xav_nfx_merge(a: i64, b: i64) -> i64 {
    (((a & 65535) | (b & 65535)) | ((a & b) & -65536))
}

/// Update packed slot-9 `nfx` across `pop r` (19): copies `nilsm[poff]` into `nilm[r]` and clears `nilsm[poff]` (or all `nilsm` on `pop rbp`).
pub fn xav_nilm_step_pop(nfx: i64, r: i64, framed: bool, poff: i64, rtag: Val) -> i64 {
    let n0 = xav_nfx_put(
        nfx,
        r,
        if al_truthy(&(framed)) {
            ((!(r == 5)) && ((poff <= -16) && (al_eq(rtag, sym("nfx")) || al_eq(rtag, sym("nfx-nil")))))
        } else {
            None
        }
    );
    if (r == 5) {
        (n0 & 4294967295)
    } else {
        xav_nilsm_put(xav_nilm_put(n0, r, if al_truthy(&(framed)) {
            (if (poff <= -16) { xav_nilsm_p(nfx, poff) } else { None })
        } else {
            None
        }), poff, None)
    }
}

/// Update MUST-constant-7 (`nilm` 16..31, `nilsm` 32..59) in slot-9 `nfx` across one non-call MIR instruction.
/// Fails closed: every GPR write in `wmask` clears `nilm`, every unmodeled/raw-base/SIB/rep store clears `nilsm`, and
/// only exact immediate-7 writes (`mov r, 7`, `mov qword [rbp+off], 7`) seed new bits.
pub fn xav_amir_step_nilm(ins: Vec<Val>, st: XaiAmirSt, wmask: i64, nfx0: i64) -> i64 {
    let op = head(ins);
    let old = al_at(st, 9);
    if (((old >> 16) == 0) &&
        (!((op == 4) && (xav_i2(ins) == 7))) &&
        (!((op == 142) && (xav_i3(ins) == 7)))) {
        (nfx0 & 65535)
    } else {
        let rsp = al_at(st, 0);
        let framed = xav_flag_pm(al_at(st, 2), 1);
        let fpm = al_at(st, 10);
        let base = ((nfx0 & 65535) | (old & ((65535 | al_wrap(((wmask & 65535) << 16))) ^ -1)));
        match op {
            4 => {
                if (xav_i2(ins) == 7) {
                    xav_nilm_put(base, xav_i1(ins), true)
                } else {
                    base
                }
            }
            1 => {
                xav_nilm_put(base, xav_i1(ins), xav_nilm_p(old, xav_i2(ins)))
            }
            2 => {
                let be = xav_fp_base_ea(xav_i2(ins), rsp, framed, fpm);
                if (al_truthy(&(framed)) && numberp(be)) {
                    xav_nilm_put(base, xav_i1(ins), xav_nilsm_p(old, al_wrap((al_wrap((be + xav_i3(ins))) + 8))))
                } else {
                    base
                }
            }
            3 | 142 => {
                let be = xav_fp_base_ea(xav_i1(ins), rsp, framed, fpm);
                if (al_eq(be, sym("raw")) || ((!al_truthy(&(framed))) && (!be.is_none()))) {
                    (base & 4294967295)
                } else if (al_truthy(&(framed)) && numberp(be)) {
                    let roff = al_wrap((al_wrap((be + xav_i2(ins))) + 8));
                    if (!(xav_nilsm_bit(roff) == 0)) {
                        xav_nilsm_put(base, roff, (if (op == 142) { (xav_i3(ins) == 7) } else { xav_nilm_p(old, xav_i3(ins)) }))
                    } else {
                        xav_nilsm_clr_range(base, roff, al_wrap((roff + 8)))
                    }
                } else {
                    base
                }
            }
            76 => {
                xav_nilm_put(base, xav_i2(ins), (if al_truthy(&(xav_nilm_p(old, xav_i2(ins)))) { xav_nilm_p(old, xav_i3(ins)) } else { None }))
            }
            11 | 12 | 32 | 33 => {
                if (xav_i2(ins) == 0) {
                    xav_nilm_put(base, xav_i1(ins), xav_nilm_p(old, xav_i1(ins)))
                } else {
                    base
                }
            }
            34 | 35 | 36 => {
                if ((if (op == 34) { (xav_i2(ins) & 63) } else { xav_i2(ins) }) == 0) {
                    xav_nilm_put(base, xav_i1(ins), xav_nilm_p(old, xav_i1(ins)))
                } else {
                    base
                }
            }
            14 => {
                if (xav_i3(ins) == 0) {
                    xav_nilm_put(base, xav_i1(ins), xav_nilm_p(old, xav_i2(ins)))
                } else {
                    base
                }
            }
            63 | 64 => {
                (base & 4294967295)
            }
            _ => {
                let (mkind, mb, md, mw) = xav_amir_mem_info(ins);
                if (mkind == 7) {
                    (base & 4294967295)
                } else if ((mkind == 4) || (mkind == 5)) {
                    let be = xav_fp_base_ea(mb, rsp, framed, fpm);
                    if (al_eq(be, sym("raw")) || ((!al_truthy(&(framed))) && (!be.is_none()))) {
                        (base & 4294967295)
                    } else if (al_truthy(&(framed)) && numberp(be)) {
                        let roff = al_wrap((al_wrap((be + md)) + 8));
                        xav_nilsm_clr_range(base, roff, al_wrap((roff + mw)))
                    } else {
                        base
                    }
                } else {
                    base
                }
            }
        }
    }
}

/// Bitmask of always-address registers: rsp(16) + rbp(32) = 48, plus r12(4096) when not saved in a no-heap-regs frame
/// (`fpm` key 39 bit 0) and r13(8192) when not saved (`fpm` key 39 bit 1). Saving r12/r13 seeds their bit into `cd.adr`
/// so they stay tracked as addresses until overwritten with a non-address, and monotone joins preserve one-arm paths.
pub fn xav_amir_fixed_adr_mask(fpm: XaiFpMap) -> i64 {
    if al_truthy(&(xav_fpm_bare_p(fpm))) {
        12336
    } else {
        let nhr = al_map_get_or(fpm, 39, 0);
        (48 | ((if ((nhr & 1) == 0) { 4096 } else { 0 }) | (if ((nhr & 2) == 0) { 8192 } else { 0 })))
    }
}

/// True when GPR `r` carries R2-03 address provenance (rsp/rbp or unborrowed r12/r13, `cd.adr`, frame/TC/code-label in
/// `fpm`, fresh allocation pointer in `amask`, or untagged heap pointer in `aux >> 32`), so shifts/masks/multiplies never re-tag it.
// local
fn xav_amir_adr_reg_p(r: i64, amask: i64, aux: i64, fpm: XaiFpMap, cd: i64) -> bool {
    let b = xav_bitm(r);
    if al_truthy(&(xav_fpm_bare_p(fpm))) {
        (!(((12336 | (amask | (((aux >> 32) & 65535) | xav_cd_adr(cd)))) & b) == 0))
    } else {
        (
            (!(((xav_amir_fixed_adr_mask(fpm) | (amask | (((aux >> 32) & 65535) | xav_cd_adr(cd)))) & b) == 0)) ||
            (
                fpm.contains_key(r) ||
                (
                    fpm.contains_key(al_wrap((r + 16))) ||
                    (!(((al_map_get_or(fpm, 36, 0) | al_map_get_or(fpm, 37, 0)) & b) == 0))
                )
            )
        )
    }
}

/// Check whether any GPR bit in `mask` (from `r` up) has a frame (`r`) or thread-context (`r+16`) provenance entry in `fpm`.
// local
fn xav_amir_adr_fpm_any_p(mask: i64, fpm: XaiFpMap, r: i64) -> bool {
    if ((r >= 16) || (mask == 0)) {
        None
    } else if ((!((mask & xav_bitm(r)) == 0)) && (fpm.contains_key(r) || fpm.contains_key(al_wrap((r + 16))))) {
        true
    } else {
        xav_amir_adr_fpm_any_p(mask, fpm, al_wrap((r + 1)))
    }
}

/// True when any GPR whose bit is set in `mask` carries R2-03 address provenance (`xav-amir-adr-reg-p`), checking bitmasks in O(1) first.
// local
fn xav_amir_adr_any_p(mask: i64, amask: i64, aux: i64, fpm: XaiFpMap, cd: i64, r: i64) -> bool {
    if (mask == 0) {
        None
    } else {
        let empty_p = xav_fpm_bare_p(fpm);
        let fast_mask = ((if al_truthy(&(empty_p)) { 12336 } else { xav_amir_fixed_adr_mask(fpm) }) | (amask | (((aux >> 32) & 65535) | (xav_cd_adr(cd) | if al_truthy(&(empty_p)) {
            0
        } else {
            (al_map_get_or(fpm, 36, 0) | al_map_get_or(fpm, 37, 0))
        }))));
        if (!((mask & fast_mask) == 0)) {
            true
        } else if al_truthy(&(empty_p)) {
            None
        } else {
            xav_amir_adr_fpm_any_p(mask, fpm, r)
        }
    }
}

/// True when GPR `r` may hold a known non-nil non-fixnum (heap/static pointer, symbol, or bigint; `cd.ptr60`),
/// as opposed to nil (7), whose bitwise AND with a tag-clearing mask is fixnum 0.
pub fn xav_amir_nfx_ptr_p(nfx: i64, cd: i64, r: i64) -> bool {
    (!(((nfx & xav_cd_ptr60(cd)) & xav_bitm(r)) == 0))
}

/// True when an aligned word in `[o, end)` is a frame header word, an `'adr`/`'clob` spill or a known-pointer `'nfx` slot.
// local
fn xav_amir_adr_xmm_words_p(o: i64, end: i64, rslots: XaiRslotsMap) -> bool {
    if (o >= end) {
        None
    } else if (((o >= -8) && (o < 16)) ||
        al_truthy(&({
            let rt = xav_rs_get(rslots, o);
            (al_eq(rt, sym("adr")) || (al_eq(rt, sym("clob")) || al_eq(rt, sym("nfx"))))
        }))) {
        true
    } else {
        xav_amir_adr_xmm_words_p(al_wrap((o + 8)), end, rslots)
    }
}

/// True when an XMM/YMM load of `w` bytes at `[base + off]` with pre-computed frame base `be` may load an address into XMM.
// local
fn xav_amir_adr_xmm_ld_be_p(be: Val, off: i64, w: i64, framed: bool, rslots: XaiRslotsMap) -> bool {
    if (!be.is_none()) {
        if al_eq(be, sym("raw")) {
            true
        } else {
            if (!al_truthy(&(framed))) {
                true
            } else {
                {
                    let roff = al_wrap((al_wrap((be + off)) + 8));
                    if (!((roff & 7) == 0)) {
                        true
                    } else {
                        xav_amir_adr_xmm_words_p(roff, al_wrap((roff + w)), rslots)
                    }
                }
            }
        }
    } else {
        None
    }
}

/// Mark every frame word an XMM store overlaps in `[o, hi)` (below the header) as an `'adr` spill while `cd.k57` is set,
/// keeping a `'clob` dead spill and a partially covered `'uninit` word intact (a GC slot reload is refused; any other reload
/// is marked raw and `cd.adr` while `cd.k57` is set).
pub fn xav_amir_adr_store_range(o: i64, hi: i64, rslots: XaiRslotsMap) -> XaiRslotsMap {
    if ((o >= hi) || (o >= -8)) {
        rslots
    } else if al_truthy(&({
        let rt = xav_rs_get(rslots, o);
        (al_eq(rt, sym("uninit")) || al_eq(rt, sym("clob")))
    })) {
        xav_amir_adr_store_range(al_wrap((o + 8)), hi, rslots)
    } else {
        xav_amir_adr_store_range(al_wrap((o + 8)), hi, xav_rs_put(rslots, o, sym("adr")))
    }
}

/// Mark every frame slot in `[o, hi)` below the header (`-8`) as `'adr` for an unaligned, partial, or RMW address store,
/// keeping `'clob` dead spills at the top of the lattice.
pub fn xav_amir_adr_store_range_all(o: i64, hi: i64, rslots: XaiRslotsMap) -> XaiRslotsMap {
    if ((o >= hi) || (o >= -8)) {
        rslots
    } else if al_eq(xav_rs_get(rslots, o), sym("clob")) {
        xav_amir_adr_store_range_all(al_wrap((o + 8)), hi, rslots)
    } else {
        xav_amir_adr_store_range_all(al_wrap((o + 8)), hi, xav_rs_put(rslots, o, sym("adr")))
    }
}

/// True when TC bytes `[off, off+w)` overlap a word a user store may fill with any GPR and reload unmarked: the
/// multi-value count / marker gs:[216..232) and the sandbox fuel gs:[328..336) (xav-tc-writable-p).
// local
fn xav_amir_tc_any_word_p(off: i64, w: i64) -> bool {
    let end = al_wrap((off + w));
    (((off < 232) && (end > 216)) || ((off < 336) && (end > 328)))
}

/// True when `[base + off]` (base an exact-offset TC pointer, 'tcb provenance) overlaps such a TC word.
// local
fn xav_amir_tcb_any_word_p(base: i64, off: i64, w: i64, fpm: XaiFpMap) -> bool {
    let p = xav_fpm_tc_prov(fpm, base);
    if pairp(p) {
        if al_eq(head(p), sym("tcb")) {
            if numberp(tail(p)) {
                if numberp(off) {
                    if (off >= -1000000000) {
                        (if (off <= 1000000000) { xav_amir_tc_any_word_p(al_wrap((tail(p) + off)), w) } else { None })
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

/// True when GPR `r` carries an address a later reload could not see (R2-03 mark, unborrowed r12/r13, fresh or untagged
/// pointer, or a known pointer), as opposed to frame or TC provenance, whose own escape checks refuse the store.
// local
fn xav_amir_adr_taint_src_p(r: i64, rsp: i64, framed: bool, amask: i64, aux: i64, nfx: i64, fpm: XaiFpMap, cd: i64) -> bool {
    if al_truthy(&(al_or(xav_amir_adr_reg_p(r, amask, aux, fpm, cd), || xav_amir_nfx_ptr_p(nfx, cd, r)))) {
        ((xav_fp_base_ea(r, rsp, framed, fpm)).is_none() && (xav_fpm_tc_prov(fpm, r)).is_none())
    } else {
        None
    }
}

/// True when any aligned 8-byte stack slot in `[o, end)` may hold an address, pointer, header word, or uninit/clob data
/// (only slots <= -16 explicitly marked plain non-address raw `t`, `'fx`, or `'nfx-nil` are proven address-free).
// local
fn xav_amir_adr_span_bad_p(o: i64, end: i64, rslots: XaiRslotsMap) -> bool {
    if (o >= end) {
        None
    } else if (o > -16) {
        true
    } else {
        let rt = xav_rs_get(rslots, o);
        if (al_eq(rt, true) || al_eq(rt, sym("fx")) || al_eq(rt, sym("nfx-nil"))) {
            xav_amir_adr_span_bad_p(al_wrap((o + 8)), end, rslots)
        } else {
            true
        }
    }
}

/// Update `cd.adr`/`cd.ptr60` for GPR loads (`2`/`38`/`135`/`143`) using at most 6 register arguments and one `rslots` lookup.
// local
fn xav_amir_adr_cd_load(ins: Vec<Val>, op: i64, st: XaiAmirSt, cd: i64, wmask: i64) -> i64 {
    let rsp = al_at(st, 0);
    let flags = al_at(st, 2);
    let framed = xav_flag_pm(flags, 1);
    let rc_frame = xav_flag_pm(flags, 1024);
    let rslots = al_at(st, 6);
    let fpm = al_at(st, 10);
    let be = xav_fp_base_ea(xav_i2(ins), rsp, framed, fpm);
    let clr = (al_wrap((wmask << 21)) | al_wrap((wmask << 37)));
    if (be.is_none() && (!al_truthy(&(xav_cd_k59_p(cd))))) {
        if ((cd & clr) == 0) {
            cd
        } else {
            (cd & (clr ^ -1))
        }
    } else if be.is_none() {
        let w = {
            match op {
                38 => {
                    1
                }
                143 | 245 => {
                    2
                }
                135 | 261 => {
                    4
                }
                _ => {
                    8
                }
            }
        };
        if ((!al_truthy(&(xav_fpm_bare_p(fpm)))) &&
            al_truthy(&(xav_amir_tcb_any_word_p(xav_i2(ins), xav_i3(ins), w, fpm)))) {
            ((cd & (clr ^ -1)) | al_wrap(((wmask & 65487) << 21)))
        } else if ((cd & clr) == 0) {
            cd
        } else {
            (cd & (clr ^ -1))
        }
    } else if (al_eq(be, sym("raw")) || (!al_truthy(&(framed)))) {
        ((cd & (clr ^ -1)) | al_wrap(((wmask & 65487) << 21)))
    } else {
        let roff = al_wrap((al_wrap((be + xav_i3(ins))) + 8));
        let db = (wmask & 65487);
        if ((roff >= -8) && (roff < 16)) {
            ((cd & (clr ^ -1)) | al_wrap((db << 21)))
        } else if (!((roff & 7) == 0)) {
            let w = {
                match op {
                    38 => {
                        1
                    }
                    143 | 245 => {
                        2
                    }
                    135 | 261 => {
                        4
                    }
                    _ => {
                        8
                    }
                }
            };
            if al_truthy(&(xav_amir_adr_span_bad_p(xav_align_down_8(roff), al_wrap((roff + w)), rslots))) {
                ((cd & (clr ^ -1)) | al_wrap((db << 21)))
            } else if ((cd & clr) == 0) {
                cd
            } else {
                (cd & (clr ^ -1))
            }
        } else {
            let rt = xav_rs_get(rslots, roff);
            let bad_ld = if al_eq(rt, sym("adr")) {
                true
            } else {
                if al_eq(rt, sym("clob")) {
                    true
                } else {
                    if al_eq(rt, sym("uninit")) {
                        (if (!al_truthy(&(rc_frame))) { true } else { xav_cd_k57_p(cd) })
                    } else {
                        None
                    }
                }
            };
            let is_nfx = if (op == 2) {
                (if al_truthy(&(xav_cd_np60_p(cd))) { ((roff <= -16) && al_eq(rt, sym("nfx"))) } else { None })
            } else {
                None
            };
            if al_truthy(&(bad_ld)) {
                ((cd & (clr ^ -1)) | al_wrap((db << 21)))
            } else if al_truthy(&(is_nfx)) {
                ((cd & (clr ^ -1)) | al_wrap((db << 37)))
            } else {
                if ((cd & clr) == 0) {
                    cd
                } else {
                    (cd & (clr ^ -1))
                }
            }
        }
    }
}

/// Update `cd.adr`/`cd.ptr60`/`cd.k59` for lock RMW (`72`/`73`/`74`) using 5 register arguments.
// local
fn xav_amir_adr_cd_rmw(ins: Vec<Val>, op: i64, st: XaiAmirSt, cd: i64, wmask: i64) -> i64 {
    let rsp = al_at(st, 0);
    let flags = al_at(st, 2);
    let framed = xav_flag_pm(flags, 1);
    let rc_frame = xav_flag_pm(flags, 1024);
    let amask = al_at(st, 3);
    let rslots = al_at(st, 6);
    let aux = al_at(st, 8);
    let nfx = al_at(st, 9);
    let fpm = al_at(st, 10);
    let base = xav_i1(ins);
    let off = xav_i2(ins);
    let src = xav_i3(ins);
    let be = xav_fp_base_ea(base, rsp, framed, fpm);
    let dst = (if (op == 74) { 0 } else { src });
    let db = (xav_bitm(dst) & 65487);
    let clr = (al_wrap((wmask << 21)) | al_wrap((wmask << 37)));
    let bad_ld = (if (!be.is_none()) { if al_eq(be, sym("raw")) {
        true
    } else {
        if (!al_truthy(&(framed))) {
            true
        } else {
            {
                let roff = al_wrap((al_wrap((be + off)) + 8));
                if (!((roff & 7) == 0)) {
                    true
                } else {
                    if ((roff >= -8) && (roff < 16)) {
                        true
                    } else {
                        {
                            let rt = xav_rs_get(rslots, roff);
                            if al_eq(rt, sym("adr")) {
                                true
                            } else {
                                if al_eq(rt, sym("clob")) {
                                    true
                                } else {
                                    if al_eq(rt, sym("uninit")) {
                                        (if (!al_truthy(&(rc_frame))) { true } else { xav_cd_k57_p(cd) })
                                    } else {
                                        None
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    } } else { (if (al_truthy(&(xav_cd_k59_p(cd))) && (!al_truthy(&(xav_fpm_bare_p(fpm))))) { xav_amir_tcb_any_word_p(base, off, 8, fpm) } else { None }) });
    let keep_rax = (if (op == 74) { xav_amir_adr_reg_p(0, amask, aux, fpm, cd) } else { None });
    let set_adr = (if (al_truthy(&(bad_ld)) || al_truthy(&(keep_rax))) { al_wrap((db << 21)) } else { 0 });
    let set_p60 = (if ((op == 74) && (!((xav_cd_ptr60(cd) & 1) == 0))) { al_wrap((1 << 37)) } else { 0 });
    let set_k59 = if ((!al_truthy(&(xav_cd_k59_p(cd)))) &&
            (!al_truthy(&(xav_fpm_bare_p(fpm)))) &&
            al_truthy(&(xav_amir_tcb_any_word_p(base, off, 8, fpm))) &&
            al_truthy(&(xav_amir_adr_taint_src_p(src, rsp, framed, amask, aux, nfx, fpm, cd)))) {
        36028797018963968
    } else {
        0
    };
    ((cd & (clr ^ -1)) | (set_adr | (set_p60 | set_k59)))
}

/// Update `cd.adr`/`cd.ptr60` for `pop r` (19): preserves `'adr`/`'clob`/non-rc-or-k57 `'uninit` and known-pointer `'nfx`.
// local
fn xav_amir_adr_cd_pop(ins: Vec<Val>, st: XaiAmirSt, cd: i64) -> i64 {
    let dst = xav_i1(ins);
    if ((dst == 4) || (dst == 5)) {
        cd
    } else {
        let rsp = al_at(st, 0);
        let flags = al_at(st, 2);
        let framed = xav_flag_pm(flags, 1);
        let rc_frame = xav_flag_pm(flags, 1024);
        let rslots = al_at(st, 6);
        let db = xav_bitm(dst);
        let clr = (al_wrap((db << 21)) | al_wrap((db << 37)));
        let poff = al_wrap((rsp + 8));
        let rtag = (if (al_truthy(&(framed)) && (poff <= -16)) { xav_rs_get(rslots, poff) } else { None });
        let bad_pop = if (!al_truthy(&(framed))) {
            true
        } else {
            if (poff > -16) {
                true
            } else {
                if al_eq(rtag, sym("adr")) {
                    true
                } else {
                    if al_eq(rtag, sym("clob")) {
                        true
                    } else {
                        if al_eq(rtag, sym("uninit")) {
                            (if (!al_truthy(&(rc_frame))) { true } else { xav_cd_k57_p(cd) })
                        } else {
                            None
                        }
                    }
                }
            }
        };
        if al_truthy(&(bad_pop)) {
            ((cd & (clr ^ -1)) | al_wrap((db << 21)))
        } else if (al_truthy(&(framed)) &&
            al_truthy(&(xav_cd_np60_p(cd))) &&
            (poff <= -16) &&
            al_eq(rtag, sym("nfx"))) {
            ((cd & (clr ^ -1)) | al_wrap((db << 37)))
        } else {
            if ((cd & clr) == 0) {
                cd
            } else {
                (cd & (clr ^ -1))
            }
        }
    }
}

/// True when `shl d, cnt` (op 34) immediately after `(2 d base disp)` shifts out every byte outside address-free
/// stack slots (the x64 `v.extract-mem` lane idiom: only bytes `[roff, roff + 8 - cnt/8)` survive in `d`).
// local
fn xav_amir_adr_lane_clear_p(d: i64, cnt: i64, prev_ins: Val, st: XaiAmirSt) -> bool {
    if (!prev_ins.is_none()) {
        if (head(prev_ins) == 2) {
            if (xav_i1(prev_ins) == d) {
                if (!(xav_i2(prev_ins) == d)) {
                    if al_truthy(&(fixnump(cnt))) {
                        if (cnt > 0) {
                            if (cnt < 64) {
                                if ((cnt & 7) == 0) {
                                    if al_truthy(&(xav_flag_pm(al_at(st, 2), 1))) {
                                        {
                                            let be = xav_fp_base_ea(xav_i2(prev_ins), al_at(st, 0), true, al_at(st, 10));
                                            if numberp(be) {
                                                {
                                                    let roff = al_wrap((al_wrap((be + xav_i3(prev_ins))) + 8));
                                                    let keep = al_wrap((8 - (cnt >> 3)));
                                                    (
                                                        (roff <= -16) &&
                                                        (!(al_truthy(&(xav_amir_adr_span_bad_p(xav_align_down_8(roff), al_wrap((roff + keep)), al_at(st, 6))))))
                                                    )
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

/// Update `cd.adr`/`cd.ptr60` for immediate add/sub/or/xor/shifts and `lea-rm` (`11`/`12`/`14`/`32`/`33`/`34`/`35`/`36`).
// local
fn xav_amir_adr_cd_add_lea(ins: Vec<Val>, prev_ins: Val, op: i64, st: XaiAmirSt, cd: i64, code_lbls: XaiStrSet) -> i64 {
    let d = xav_i1(ins);
    if ((d == 4) || (d == 5)) {
        cd
    } else {
        let amask = al_at(st, 3);
        let vk = al_at(st, 5);
        let aux = al_at(st, 8);
        let fpm = al_at(st, 10);
        let db = xav_bitm(d);
        let clr = (al_wrap((db << 21)) | al_wrap((db << 37)));
        let base_cd = (if ((cd & clr) == 0) { cd } else { (cd & (clr ^ -1)) });
        match op {
            11 => {
                let imm = xav_i2(ins);
                let tag_a = ((!((amask & db) == 0)) && ((imm >= 1) && (imm <= 6)));
                let tag_s = xav_amir_static_tag_p(prev_ins, d, imm, code_lbls);
                if (al_truthy(&(tag_a)) || al_truthy(&(tag_s))) {
                    if al_truthy(&(xav_cd_np60_p(cd))) {
                        (base_cd | al_wrap((db << 37)))
                    } else {
                        base_cd
                    }
                } else if al_truthy(&(xav_amir_adr_reg_p(d, amask, aux, fpm, cd))) {
                    (base_cd | al_wrap((db << 21)))
                } else if ((imm == 0) && (!(xav_vk_get(vk, d) == 2)) && (!((xav_cd_ptr60(cd) & db) == 0))) {
                    (base_cd | al_wrap((db << 37)))
                } else {
                    base_cd
                }
            }
            14 => {
                let b = xav_i2(ins);
                let disp = xav_i3(ins);
                let bb = xav_bitm(b);
                let tag_a = ((!((amask & bb) == 0)) && (!((disp & 7) == 0)));
                let tag_s = xav_amir_static_tag_p(prev_ins, b, disp, code_lbls);
                if (al_truthy(&(tag_a)) || al_truthy(&(tag_s))) {
                    if al_truthy(&(xav_cd_np60_p(cd))) {
                        (base_cd | al_wrap((db << 37)))
                    } else {
                        base_cd
                    }
                } else if al_truthy(&(xav_amir_adr_reg_p(b, amask, aux, fpm, cd))) {
                    (base_cd | al_wrap((db << 21)))
                } else if ((disp == 0) &&
                    ((amask & bb) == 0) &&
                    (!(xav_vk_get(vk, b) == 2)) &&
                    (!((xav_cd_ptr60(cd) & bb) == 0))) {
                    (base_cd | al_wrap((db << 37)))
                } else {
                    base_cd
                }
            }
            12 | 32 | 33 => {
                if al_truthy(&(xav_amir_adr_reg_p(d, amask, aux, fpm, cd))) {
                    (base_cd | al_wrap((db << 21)))
                } else if ((xav_i2(ins) == 0) && (!(xav_vk_get(vk, d) == 2)) && (!((xav_cd_ptr60(cd) & db) == 0))) {
                    (base_cd | al_wrap((db << 37)))
                } else {
                    base_cd
                }
            }
            _ => {
                let cnt = xav_i2(ins);
                let keep_p60 = (if (op == 34) { ((cnt & 63) == 0) } else { (cnt == 0) });
                let lane_clr = (if (op == 34) { xav_amir_adr_lane_clear_p(d, cnt, prev_ins, st) } else { None });
                let set_adr = if ((!al_truthy(&(lane_clr))) && al_truthy(&(xav_amir_adr_reg_p(d, amask, aux, fpm, cd)))) {
                    al_wrap((db << 21))
                } else {
                    0
                };
                let set_p60 = if (al_truthy(&(keep_p60)) && (!((xav_cd_ptr60(cd) & db) == 0))) {
                    al_wrap((db << 37))
                } else {
                    0
                };
                (base_cd | (set_adr | set_p60))
            }
        }
    }
}

/// Update `cd.k57` for XMM/YMM loads (only called when `k57` is still 0).
// local
fn xav_amir_adr_cd_xmm_ld(ins: Vec<Val>, op: i64, st: XaiAmirSt, cd: i64) -> i64 {
    let rsp = al_at(st, 0);
    let framed = xav_flag_pm(al_at(st, 2), 1);
    let rslots = al_at(st, 6);
    let fpm = al_at(st, 10);
    let be = xav_fp_base_ea(xav_i2(ins), rsp, framed, fpm);
    let w = {
        match op {
            114 | 126 => {
                4
            }
            95 | 111 => {
                8
            }
            81 | 97 | 134 | 171 => {
                16
            }
            _ => {
                32
            }
        }
    };
    if (al_truthy(&(xav_amir_adr_xmm_ld_be_p(be, xav_i3(ins), w, framed, rslots))) ||
        (al_truthy(&(xav_cd_k59_p(cd))) &&
            (!al_truthy(&(xav_fpm_bare_p(fpm)))) &&
            al_truthy(&(xav_amir_tcb_any_word_p(xav_i2(ins), xav_i3(ins), w, fpm))))) {
        (cd | 9007199254740992)
    } else {
        cd
    }
}

/// General-case `cd.adr`/`cd.ptr60` transfer for remaining GPR-writing ALU ops (with self-zeroing & `setcc+movzx` clear).
// local
fn xav_amir_adr_cd_alu(ins: Vec<Val>, prev_ins: Val, op: i64, st: XaiAmirSt, cd: i64, rw: i64) -> i64 {
    let wmask = (rw >> 16);
    if (wmask == 0) {
        cd
    } else {
        let rmask = (rw & 65535);
        let clr = (al_wrap((wmask << 21)) | al_wrap((wmask << 37)));
        let base_cd = (if ((cd & clr) == 0) { cd } else { (cd & (clr ^ -1)) });
        if ((((op == 24) || (op == 27) || (op == 163)) && (xav_i1(ins) == xav_i2(ins))) ||
            ((op == 141) && al_truthy(&(xav_amir_setcc_zext_p(ins, prev_ins)))) ||
            (!(al_truthy(&(xav_amir_adr_any_p(rmask, al_at(st, 3), al_at(st, 8), al_at(st, 10), cd, 0)))))) {
            base_cd
        } else {
            (base_cd | al_wrap(((wmask & 65487) << 21)))
        }
    }
}

/// Inline fast-path macro for `xav-amir-adr-cd-step`: bypasses all function-call overhead on ~82% of MIR instructions
/// (zero-write non-taint ops, calls, pushes, `mov-ri`, heap `mov-rm`, and empty-`fpm` `mov-rr`), falling back to the
/// 6-register-argument `xav-amir-adr-cd-step` with zero `gs:[512..]` extra-args on the remaining instructions.
// macro
pub fn xav_amir_adr_cd_fast(ins: Val, prev_ins: Val, op: Val, mkind: Val, base: Val, st: Val, cd0: Val, fpm: Val, amask: Val, aux: Val, rmask: Val, wmask: Val, code_lbls: Val) -> Val {
    vec![sym("cond"), vec![vec![sym("and"), vec![sym("fx="), wmask, 0], vec![sym("fx="), vec![sym("map-len"), fpm], 0], vec![sym("not"), vec![sym("fx="), mkind, 2]], vec![sym("not"), vec![sym("or"), vec![sym("fx="), op, 17], vec![sym("fx="), op, 71], vec![sym("fx="), op, 79], vec![sym("fx="), op, 92], vec![sym("fx="), op, 259]]]], cd0], vec![vec![sym("or"), vec![sym("fx="), op, 9], vec![sym("fx="), op, 18], vec![sym("fx="), op, 20], vec![sym("fx="), op, 59]], cd0], vec![vec![sym("or"), vec![sym("fx="), op, 4], vec![sym("fx="), op, 15], vec![sym("fx="), op, 53], vec![sym("and"), vec![sym("fx="), op, 2], vec![sym("fx="), vec![sym("map-len"), fpm], 0], vec![sym("not"), vec![sym("fx="), base, 4]], vec![sym("not"), vec![sym("fx="), base, 5]], vec![sym("not"), vec![sym("xav-cd-k59-p"), cd0]]]], vec![sym("let"), vec![vec![sym("_clr"), vec![sym("fxor"), vec![sym("fxshl"), wmask, 21], vec![sym("fxshl"), wmask, 37]]]], vec![sym("if"), vec![sym("fx="), vec![sym("fxand"), cd0, sym("_clr")], 0], cd0, vec![sym("fxand"), cd0, vec![sym("fxxor"), sym("_clr"), -1]]]]], vec![vec![sym("and"), vec![sym("fx="), op, 1], vec![sym("fx="), vec![sym("map-len"), fpm], 0]], vec![sym("let"), vec![vec![sym("_d"), vec![sym("xav-i1"), ins]], vec![sym("_s"), vec![sym("xav-i2"), ins]]], vec![sym("if"), vec![sym("or"), vec![sym("fx="), sym("_d"), 4], vec![sym("fx="), sym("_d"), 5]], cd0, vec![sym("let*"), vec![vec![sym("_db"), vec![sym("xav-bitm"), sym("_d")]], vec![sym("_sb"), vec![sym("xav-bitm"), sym("_s")]], vec![sym("_clr"), vec![sym("fxor"), vec![sym("fxshl"), sym("_db"), 21], vec![sym("fxshl"), sym("_db"), 37]]], vec![sym("_sa"), vec![sym("not"), vec![sym("fx="), vec![sym("fxand"), vec![sym("fxor"), 12336, vec![sym("fxor"), amask, vec![sym("fxor"), vec![sym("fxand"), vec![sym("fxshr"), aux, 32], 65535], vec![sym("xav-cd-adr"), cd0]]]], sym("_sb")], 0]]], vec![sym("_sp"), vec![sym("not"), vec![sym("fx="), vec![sym("fxand"), vec![sym("xav-cd-ptr60"), cd0], sym("_sb")], 0]]]], vec![sym("fxor"), vec![sym("if"), vec![sym("fx="), vec![sym("fxand"), cd0, sym("_clr")], 0], cd0, vec![sym("fxand"), cd0, vec![sym("fxxor"), sym("_clr"), -1]]], vec![sym("fxor"), vec![sym("if"), sym("_sa"), vec![sym("fxshl"), sym("_db"), 21], 0], vec![sym("if"), sym("_sp"), vec![sym("fxshl"), sym("_db"), 37], 0]]]]]]], vec![true, vec![sym("xav-amir-adr-cd-step"), ins, prev_ins, st, cd0, vec![sym("fxor"), rmask, vec![sym("fxshl"), wmask, 16]], code_lbls]]]
}

/// Advance packed R2-03 fields in slot-13 `cd` (`adr` 21..36, `ptr60` 37..52, sticky `k57..k59` 53..55) across one
/// non-call instruction via 6-register-argument O(1) `case op` dispatch (zero `gs:[512..]` extra-args, zero HAMT ops).
// local
fn xav_amir_adr_cd_step(ins: Vec<Val>, prev_ins: Val, st: XaiAmirSt, cd: i64, rw: i64, code_lbls: XaiStrSet) -> i64 {
    let op = head(ins);
    match op {
        0 | 5 | 6 | 7 | 8 | 9 | 10 | 13 | 18 | 20 | 21 | 22 | 28 | 263 | 41 | 43 | 45 | 46 | 47 | 48 | 49 | 50 | 51 | 59 | 60 | 75 | 82 | 83 | 85 | 86 | 87 | 88 | 89 | 90 | 91 | 94 | 99 | 100 | 101 | 102 | 105 | 108 | 109 | 110 | 112 | 113 | 116 | 117 | 118 | 119 | 123 | 124 | 125 | 129 | 130 | 131 | 133 | 142 | 150 | 152 | 153 | 154 | 155 | 156 | 157 | 158 | 159 | 160 | 161 | 162 | 164 | 165 | 166 | 167 | 168 | 169 | 170 | 172 | 173 | 174 | 175 | 176 | 178 | 179 | 180 | 181 | 184 | 185 | 186 | 188 | 190 | 191 | 267 | 239 | 240 | 241 | 242 | 248 | 249 | 250 | 251 | 252 | 253 | 254 | 255 | 256 | 257 | 258 | 262 | 264 | 265 | 268 | 269 | 270 => {
            cd
        }
        3 | 39 | 136 | 144 => {
            let fpm = al_at(st, 10);
            if (al_truthy(&(xav_fpm_bare_p(fpm))) || al_truthy(&(xav_cd_k59_p(cd)))) {
                cd
            } else if (al_truthy(&(xav_amir_tcb_any_word_p(xav_i1(ins), xav_i2(ins), {
                    match op {
                        39 => {
                            1
                        }
                        144 => {
                            2
                        }
                        136 => {
                            4
                        }
                        _ => {
                            8
                        }
                    }
                }, fpm))) &&
                al_truthy(&(xav_amir_adr_taint_src_p(xav_i3(ins), al_at(st, 0), xav_flag_pm(al_at(st, 2), 1), al_at(st, 3), al_at(st, 8), al_at(st, 9), fpm, cd)))) {
                (cd | 36028797018963968)
            } else {
                cd
            }
        }
        4 | 15 | 53 => {
            let wmask = (rw >> 16);
            let clr = (al_wrap((wmask << 21)) | al_wrap((wmask << 37)));
            if ((cd & clr) == 0) {
                cd
            } else {
                (cd & (clr ^ -1))
            }
        }
        1 => {
            let d = xav_i1(ins);
            let s = xav_i2(ins);
            if ((d == 4) || (d == 5)) {
                cd
            } else {
                let db = xav_bitm(d);
                let sb = xav_bitm(s);
                let clr = (al_wrap((db << 21)) | al_wrap((db << 37)));
                let set_a = if al_truthy(&(xav_amir_adr_reg_p(s, al_at(st, 3), al_at(st, 8), al_at(st, 10), cd))) {
                    al_wrap((db << 21))
                } else {
                    0
                };
                let set_p = (if ((xav_cd_ptr60(cd) & sb) == 0) { 0 } else { al_wrap((db << 37)) });
                ((if ((cd & clr) == 0) { cd } else { (cd & (clr ^ -1)) }) | (set_a | set_p))
            }
        }
        2 | 38 | 135 | 143 | 245 | 261 => {
            xav_amir_adr_cd_load(ins, op, st, cd, (rw >> 16))
        }
        72 | 73 | 74 => {
            xav_amir_adr_cd_rmw(ins, op, st, cd, (rw >> 16))
        }
        19 => {
            xav_amir_adr_cd_pop(ins, st, cd)
        }
        11 | 12 | 14 | 32 | 33 | 34 | 35 | 36 => {
            xav_amir_adr_cd_add_lea(ins, prev_ins, op, st, cd, code_lbls)
        }
        16 => {
            let d = xav_i1(ins);
            let lbl = xav_i2(ins);
            let db = xav_bitm(d);
            let clr = (al_wrap((db << 21)) | al_wrap((db << 37)));
            let set_a = if (al_truthy(&(xav_cd_k58_p(cd))) &&
                    stringp(lbl) &&
                    al_truthy(&(xav_str_starts_with_p(lbl, "xpc_")))) {
                al_wrap((db << 21))
            } else {
                0
            };
            let set_p = if (al_truthy(&(xav_cd_np60_p(cd))) &&
                    al_truthy(&(xav_amir_rrip_val_lbl_p(lbl, code_lbls))) &&
                    al_truthy(&(xav_rrip_nonfx_lbl_p(lbl)))) {
                al_wrap((db << 37))
            } else {
                0
            };
            ((if ((cd & clr) == 0) { cd } else { (cd & (clr ^ -1)) }) | (set_a | set_p))
        }
        70 => {
            let d = xav_i1(ins);
            let off = xav_i2(ins);
            let db = xav_bitm(d);
            let clr = (al_wrap((db << 21)) | al_wrap((db << 37)));
            let set_a = if (al_truthy(&(xav_cd_k59_p(cd))) && numberp(off) && al_truthy(&(xav_amir_tc_any_word_p(off, 8)))) {
                al_wrap((db << 21))
            } else {
                0
            };
            ((if ((cd & clr) == 0) { cd } else { (cd & (clr ^ -1)) }) | set_a)
        }
        26 => {
            let d = xav_i1(ins);
            let s = xav_i2(ins);
            let db = xav_bitm(d);
            let amask = al_at(st, 3);
            let aux = al_at(st, 8);
            let nfx = al_at(st, 9);
            let fpm = al_at(st, 10);
            let clr = (al_wrap((db << 21)) | al_wrap((db << 37)));
            let set_a = if (al_truthy(&(xav_amir_adr_reg_p(d, amask, aux, fpm, cd))) ||
                    al_truthy(&(xav_amir_adr_reg_p(s, amask, aux, fpm, cd))) ||
                    ((al_truthy(&(xav_amir_nfx_ptr_p(nfx, cd, d))) || al_truthy(&(xav_amir_nfx_ptr_p(nfx, cd, s)))) &&
                        (al_truthy(&(xav_amir_fx_has_p(aux, d))) || al_truthy(&(xav_amir_fx_has_p(aux, s)))))) {
                al_wrap((db << 21))
            } else {
                0
            };
            ((if ((cd & clr) == 0) { cd } else { (cd & (clr ^ -1)) }) | set_a)
        }
        31 => {
            let d = xav_i1(ins);
            let imm = xav_i2(ins);
            let db = xav_bitm(d);
            let clr = (al_wrap((db << 21)) | al_wrap((db << 37)));
            let set_a = if ((!(imm == 0)) &&
                    (!((imm >= 0) && (imm <= 7))) &&
                    (al_truthy(&(xav_amir_nfx_ptr_p(al_at(st, 9), cd, d))) ||
                        al_truthy(&(xav_amir_adr_reg_p(d, al_at(st, 3), al_at(st, 8), al_at(st, 10), cd))))) {
                al_wrap((db << 21))
            } else {
                0
            };
            ((if ((cd & clr) == 0) { cd } else { (cd & (clr ^ -1)) }) | set_a)
        }
        78 | 139 => {
            if al_truthy(&(xav_amir_bsx_nz_p(ins, al_at(st, 10)))) {
                let d = xav_i1(ins);
                let s = xav_i2(ins);
                let db = xav_bitm(d);
                let clr = (al_wrap((db << 21)) | al_wrap((db << 37)));
                let set_a = if al_truthy(&(xav_amir_adr_reg_p(s, al_at(st, 3), al_at(st, 8), al_at(st, 10), cd))) {
                    al_wrap((db << 21))
                } else {
                    0
                };
                ((if ((cd & clr) == 0) { cd } else { (cd & (clr ^ -1)) }) | set_a)
            } else {
                xav_amir_adr_cd_alu(ins, prev_ins, op, st, cd, rw)
            }
        }
        76 => {
            let d = xav_i2(ins);
            let s = xav_i3(ins);
            let db = xav_bitm(d);
            let sb = xav_bitm(s);
            let bsx_p = xav_amir_bsx_cmove_p(ins, prev_ins);
            let a0 = (if al_truthy(&(bsx_p)) { xav_i2(prev_ins) } else { d });
            let a0b = xav_bitm(a0);
            let amask = al_at(st, 3);
            let aux = al_at(st, 8);
            let fpm = al_at(st, 10);
            let clr = (al_wrap((db << 21)) | al_wrap((db << 37)));
            let set_a = if (al_truthy(&(xav_amir_adr_reg_p(a0, amask, aux, fpm, cd))) ||
                    al_truthy(&(xav_amir_adr_reg_p(s, amask, aux, fpm, cd)))) {
                al_wrap((db << 21))
            } else {
                0
            };
            let set_p = (if ((xav_cd_ptr60(cd) & (a0b | sb)) == 0) { 0 } else { al_wrap((db << 37)) });
            ((if ((cd & clr) == 0) { cd } else { (cd & (clr ^ -1)) }) | (set_a | set_p))
        }
        40 | 42 | 44 | 120 | 187 | 246 | 247 => {
            let rsp = al_at(st, 0);
            let framed = xav_flag_pm(al_at(st, 2), 1);
            let fpm = al_at(st, 10);
            let db = (xav_bitm(xav_i1(ins)) & 65487);
            let clr = (al_wrap((db << 21)) | al_wrap((db << 37)));
            let set_a = if ((!((xav_fp_base_ea(xav_i2(ins), rsp, framed, fpm)).is_none())) ||
                    (!((xav_fp_base_ea(xav_i3(ins), rsp, framed, fpm)).is_none()))) {
                al_wrap((db << 21))
            } else {
                0
            };
            ((if ((cd & clr) == 0) { cd } else { (cd & (clr ^ -1)) }) | set_a)
        }
        80 | 84 | 93 | 132 | 260 | 271 | 272 => {
            let db = (xav_bitm(xav_i1(ins)) & 65487);
            let clr = (al_wrap((db << 21)) | al_wrap((db << 37)));
            ((if ((cd & clr) == 0) { cd } else { (cd & (clr ^ -1)) }) | (if al_truthy(&(xav_cd_k57_p(cd))) { al_wrap((db << 21)) } else { 0 }))
        }
        79 | 92 | 259 => {
            if ((!al_truthy(&(xav_cd_k57_p(cd)))) &&
                (al_truthy(&(xav_amir_adr_reg_p(xav_i2(ins), al_at(st, 3), al_at(st, 8), al_at(st, 10), cd))) ||
                    al_truthy(&(xav_amir_nfx_ptr_p(al_at(st, 9), cd, xav_i2(ins)))))) {
                (cd | 9007199254740992)
            } else {
                cd
            }
        }
        81 | 95 | 97 | 106 | 111 | 114 | 121 | 126 | 127 | 134 | 171 => {
            if al_truthy(&(xav_cd_k57_p(cd))) {
                cd
            } else {
                xav_amir_adr_cd_xmm_ld(ins, op, st, cd)
            }
        }
        96 | 98 | 107 | 115 | 122 | 128 | 151 => {
            let fpm = al_at(st, 10);
            if (al_truthy(&(xav_cd_k57_p(cd))) &&
                (!al_truthy(&(xav_cd_k59_p(cd)))) &&
                (!al_truthy(&(xav_fpm_bare_p(fpm)))) &&
                al_truthy(&(xav_amir_tcb_any_word_p(xav_i1(ins), xav_i2(ins), 1, fpm)))) {
                (cd | 36028797018963968)
            } else {
                cd
            }
        }
        17 => {
            if ((!al_truthy(&(xav_cd_k58_p(cd)))) &&
                stringp(xav_i1(ins)) &&
                al_truthy(&(xav_str_starts_with_p(xav_i1(ins), "xpc_"))) &&
                (al_truthy(&(xav_amir_adr_reg_p(xav_i2(ins), al_at(st, 3), al_at(st, 8), al_at(st, 10), cd))) ||
                    al_truthy(&(xav_amir_nfx_ptr_p(al_at(st, 9), cd, xav_i2(ins)))))) {
                (cd | 18014398509481984)
            } else {
                cd
            }
        }
        71 => {
            if ((!al_truthy(&(xav_cd_k59_p(cd)))) &&
                numberp(xav_i1(ins)) &&
                al_truthy(&(xav_amir_tc_any_word_p(xav_i1(ins), 8))) &&
                al_truthy(&(xav_amir_adr_taint_src_p(xav_i2(ins), al_at(st, 0), xav_flag_pm(al_at(st, 2), 1), al_at(st, 3), al_at(st, 8), al_at(st, 9), al_at(st, 10), cd)))) {
                (cd | 36028797018963968)
            } else {
                cd
            }
        }
        _ => {
            xav_amir_adr_cd_alu(ins, prev_ins, op, st, cd, rw)
        }
    }
}

/// Track AIR GC-slot range `[-8*(nslots+1)..-16]`, `'clob`, `'adr`, `'fx`, `'nfx` (pointer) and `'nfx-nil` (nil-only) for `mov-mr` (3).
// local
fn xav_amir_vk_mov_mr(ins: Vec<Val>, rsp: i64, framed: bool, amask: i64, aux: i64, vk: i64, rslots: XaiRslotsMap, nfx: i64, fpm: XaiFpMap, cd: i64) -> Val {
    let base = xav_i1(ins);
    let off = xav_i2(ins);
    let src = xav_i3(ins);
    let be = xav_fp_base_ea(base, rsp, framed, fpm);
    if (al_truthy(&(framed)) && numberp(be)) {
        let roff = al_wrap((al_wrap((be + off)) + 8));
        if (((roff & 7) == 0) && (roff <= -16)) {
            let sk = xav_vk_get(vk, src);
            if (!((xav_cd_dead(cd) & xav_bitm(src)) == 0)) {
                (vk, xav_rs_put(rslots, roff, sym("clob")), nfx)
            } else if al_truthy(&(xav_amir_adr_reg_p(src, amask, aux, fpm, cd))) {
                (vk, xav_rs_put(rslots, roff, sym("adr")), nfx)
            } else if ((sk == 1) && al_truthy(&(xav_amir_fx_has_p(aux, src)))) {
                (vk, xav_rs_put(rslots, roff, sym("fx")), nfx)
            } else if ((sk == 2) || (sk == 0)) {
                (vk, xav_rs_put(rslots, roff, true), nfx)
            } else if al_truthy(&(xav_nfx_p(nfx, src))) {
                (vk, xav_rs_put(
                    rslots,
                    roff,
                    if ((!al_truthy(&(xav_cd_np60_p(cd)))) || al_truthy(&(xav_amir_nfx_ptr_p(nfx, cd, src)))) {
                        sym("nfx")
                    } else {
                        sym("nfx-nil")
                    }
                ), nfx)
            } else {
                (vk, xav_rs_del(rslots, roff), nfx)
            }
        } else {
            let r1 = xav_amir_taint_store_range(roff, al_wrap((roff + 8)), rslots);
            (vk, if al_truthy(&(xav_amir_adr_reg_p(src, amask, aux, fpm, cd))) {
                xav_amir_adr_store_range_all(xav_align_down_8(roff), al_wrap((roff + 8)), r1)
            } else {
                r1
            }, nfx)
        }
    } else {
        (vk, rslots, nfx)
    }
}

/// Track partial 1-/2-/4-byte GPR frame stores (`39`/`144`/`136`): apply coverage-aware raw tainting (preserving
/// partially covered `'uninit` and `'adr` slots) and mark overlapped slots `'adr` when `src` carries address provenance.
pub fn xav_amir_vk_partial_mr(ins: Vec<Val>, width: i64, rsp: i64, framed: bool, amask: i64, aux: i64, vk: i64, rslots: XaiRslotsMap, nfx: i64, fpm: XaiFpMap, cd: i64) -> Val {
    let base = xav_i1(ins);
    let off = xav_i2(ins);
    let src = xav_i3(ins);
    let be = xav_fp_base_ea(base, rsp, framed, fpm);
    if (al_truthy(&(framed)) && numberp(be)) {
        let roff = al_wrap((al_wrap((be + off)) + 8));
        let r1 = xav_amir_taint_store_range(roff, al_wrap((roff + width)), rslots);
        (vk, if al_truthy(&(xav_amir_adr_reg_p(src, amask, aux, fpm, cd))) {
            xav_amir_adr_store_range_all(xav_align_down_8(roff), al_wrap((roff + width)), r1)
        } else {
            r1
        }, nfx)
    } else {
        (vk, rslots, nfx)
    }
}

/// Update `rslots` for a framed lock RMW (`72`/`73`/`74`) at `roff` with source GPR `src`: taint overlapped slots raw,
/// and mark overlapped/aligned slots `'adr` when `src` carries address/pointer provenance or `xadd`/`cmpxchg` updates an `'adr` slot.
pub fn xav_amir_rmw_rslots(op: i64, roff: i64, src: i64, amask: i64, aux: i64, nfx: i64, rslots: XaiRslotsMap, fpm: XaiFpMap, cd: i64) -> XaiRslotsMap {
    let r1 = xav_amir_taint_store_range(roff, al_wrap((roff + 8)), rslots);
    let src_adr = al_or(xav_amir_adr_reg_p(src, amask, aux, fpm, cd), || xav_amir_nfx_ptr_p(nfx, cd, src));
    let keep_old_adr = (
        ((op == 72) || (op == 74)) &&
        (((roff & 7) == 0) && ((roff <= -16) && al_eq(xav_rs_get(rslots, roff), sym("adr"))))
    );
    if al_truthy(&(src_adr)) {
        xav_amir_adr_store_range_all(xav_align_down_8(roff), al_wrap((roff + 8)), r1)
    } else if al_truthy(&(keep_old_adr)) {
        xav_rs_put(r1, roff, sym("adr"))
    } else {
        r1
    }
}

/// Update `(vk, rslots, nfx)` for `lea dst, [r12 + disp]` when `r12` is borrowed in a no-heap-regs frame (outside `amask`),
/// treating `r12` as an ordinary GPR so `lea d, [r12+1]` cannot forge a tagged pointer and `lea d, [r12+0]` stays in sync with key 60.
pub fn xav_amir_vk_lea_borrowed_r12(dst: i64, disp: i64, prev_ins: Val, vk: i64, rslots: XaiRslotsMap, nfx: i64, code_lbls: XaiStrSet) -> Val {
    let lo = (disp & 7);
    let bk = xav_vk_get(vk, 12);
    let bnfx = xav_nfx_p(nfx, 12);
    let is_static_tag = xav_amir_static_tag_p(prev_ins, 12, disp, code_lbls);
    let k = (if al_truthy(&(is_static_tag)) { 1 } else { (if (bk == 2) { 2 } else { (if (!(lo == 0)) { 2 } else { (if (al_truthy(&(bnfx)) && (!(disp == 0))) { 2 } else { (if (bk == 1) { 1 } else { 3 }) }) }) }) });
    let dnfx = if al_truthy(&(is_static_tag)) {
        is_static_tag
    } else {
        (if al_truthy(&(bnfx)) { ((disp == 0) && (!(k == 2))) } else { None })
    };
    (xav_vk_set(vk, dst, k), rslots, xav_nfx_put(nfx, dst, dnfx))
}

/// Negative MIR tests 673..691: R2-03 address re-tagging via shr/shl, imul, lea-sib scale 3, and -8/and-rr, sub/neg, and push/pop r12 stays raw.
// local
fn xav_air_negative_tests_r2_03() -> Val {
    vec![
        xav_amir_neg("air-mir-neg-adr-shr3-shl3-imul1-rbp", "xfn_n3r49_673", 2, true, vec![0, "xfn_n3r49_673"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![1, 0, 5], vec![35, 0, 3], vec![34, 0, 3], vec![4, 11, 1], vec![37, 0, 11], vec![1, 3, 0], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-adr-shr3-shl3-rbp", "xfn_n3r49_674", 2, true, vec![0, "xfn_n3r49_674"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![1, 0, 5], vec![35, 0, 3], vec![34, 0, 3], vec![1, 3, 0], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-adr-shr3-shl3-guard-rbp", "xfn_n3r49_675", 2, true, vec![0, "xfn_n3r49_675"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![1, 0, 5], vec![35, 0, 3], vec![34, 0, 3], vec![13, 0, 7], vec![5, "ne", 9], vec![1, 3, 0], vec![9, "rt_b_cons"], vec![0, 9], vec![4, 0, 8], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-adr-shr3-imul8-tcbase", "xfn_n3r49_676", 2, true, vec![0, "xfn_n3r49_676"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![70, 0, 0], vec![35, 0, 3], vec![4, 11, 8], vec![37, 0, 11], vec![1, 3, 0], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-adr-shr3-imulrri8-rbp", "xfn_n3r49_677", 2, true, vec![0, "xfn_n3r49_677"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![1, 0, 5], vec![35, 0, 3], vec![77, 3, 0, 8], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-adr-andri-rbp", "xfn_n3r49_678", 2, true, vec![0, "xfn_n3r49_678"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![1, 0, 5], vec![31, 0, -8], vec![1, 3, 0], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-adr-andri-retaddr", "xfn_n3r49_679", 2, true, vec![0, "xfn_n3r49_679"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![2, 0, 5, 8], vec![31, 0, -8], vec![1, 3, 0], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-adr-andri-fresh-ptr", "xfn_n3r49_680", 2, true, vec![0, "xfn_n3r49_680"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![14, 0, 12, 1], vec![31, 0, -8], vec![1, 3, 0], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-adr-sub-neg-shr-shl-rbp", "xfn_n3r49_681", 2, true, vec![0, "xfn_n3r49_681"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![1, 0, 5], vec![4, 1, 0], vec![24, 1, 0], vec![61, 1], vec![35, 1, 3], vec![34, 1, 3], vec![1, 3, 1], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-adr-push-pop-r12", "xfn_n3r49_682", 2, true, vec![0, "xfn_n3r49_682"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![1, 0, 12], vec![18, 0], vec![19, 1], vec![35, 1, 3], vec![34, 1, 3], vec![1, 3, 1], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-adr-leasib-scale3-rbp-shr", "xfn_n3r61_683", 2, true, vec![0, "xfn_n3r61_683"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![1, 0, 5], vec![35, 0, 3], vec![24, 1, 1], vec![148, 3, 1, 0, 3, 0], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-adr-leasib-scale3-rbp", "xfn_n3r61_684", 2, true, vec![0, "xfn_n3r61_684"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![1, 0, 5], vec![24, 1, 1], vec![148, 3, 1, 0, 3, 0], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-adr-leasib-scale3-rbp-d8", "xfn_n3r61_685", 2, true, vec![0, "xfn_n3r61_685"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![1, 0, 5], vec![24, 1, 1], vec![148, 3, 1, 0, 3, 8], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-adr-leasib-scale3-r12", "xfn_n3r61_686", 2, true, vec![0, "xfn_n3r61_686"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![24, 1, 1], vec![148, 3, 1, 12, 3, 0], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-adr-leasib-scale3-retaddr", "xfn_n3r61_687", 2, true, vec![0, "xfn_n3r61_687"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![2, 0, 5, 8], vec![24, 1, 1], vec![148, 3, 1, 0, 3, 0], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-adr-shr4-shl4-rbp", "xfn_n3r61_688", 2, true, vec![0, "xfn_n3r61_688"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![1, 0, 5], vec![35, 0, 4], vec![34, 0, 4], vec![1, 3, 0], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-adr-shr3-imulrri16-rbp", "xfn_n3r61_689", 2, true, vec![0, "xfn_n3r61_689"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![1, 0, 5], vec![35, 0, 3], vec![77, 3, 0, 16], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-adr-andrr-rbp", "xfn_n3r61_690", 2, true, vec![0, "xfn_n3r61_690"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![1, 0, 5], vec![4, 1, -8], vec![26, 0, 1], vec![1, 3, 0], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-adr-andrr-fresh-ptr", "xfn_n3r61_691", 2, true, vec![0, "xfn_n3r61_691"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![14, 0, 12, 1], vec![4, 1, -8], vec![26, 0, 1], vec![1, 3, 0], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21])
    ]
}

/// Negative MIR tests 692..712: R63 LOW-1 SIB-indexed load / XMM round-trip provenance bypasses and MED-1 k38 delivery.
// local
fn xav_air_negative_tests_r2_03_sib_xmm() -> Val {
    vec![
        xav_amir_neg("air-mir-neg-adr-sib44-retaddr-shr-shl", "xfn_n3r63_692", 2, true, vec![0, "xfn_n3r63_692"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![24, 1, 1], vec![44, 0, 5, 1, 8], vec![35, 0, 3], vec![34, 0, 3], vec![1, 3, 0], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-adr-sib44-savedrbp-andri", "xfn_n3r63_693", 2, true, vec![0, "xfn_n3r63_693"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![24, 1, 1], vec![44, 0, 5, 1, 0], vec![31, 0, -8], vec![1, 3, 0], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-adr-sib44-savedrbp-andrr", "xfn_n3r63_694", 2, true, vec![0, "xfn_n3r63_694"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![24, 1, 1], vec![44, 0, 5, 1, 0], vec![4, 2, -8], vec![26, 0, 2], vec![1, 3, 0], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-adr-sib44-retaddr-leasib3", "xfn_n3r63_695", 2, true, vec![0, "xfn_n3r63_695"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![24, 1, 1], vec![44, 0, 5, 1, 8], vec![35, 0, 3], vec![24, 2, 2], vec![148, 3, 2, 0, 3, 0], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-adr-sib44-retaddr-imul8", "xfn_n3r63_696", 2, true, vec![0, "xfn_n3r63_696"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![24, 1, 1], vec![44, 0, 5, 1, 8], vec![35, 0, 3], vec![77, 3, 0, 8], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-adr-xmm95-retaddr-shr-shl", "xfn_n3r63_697", 2, true, vec![0, "xfn_n3r63_697"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![95, 0, 5, 8], vec![80, 0, 0], vec![35, 0, 3], vec![34, 0, 3], vec![1, 3, 0], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-adr-xmm95-savedrbp-andrr", "xfn_n3r63_698", 2, true, vec![0, "xfn_n3r63_698"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![95, 0, 5, 0], vec![80, 0, 0], vec![4, 2, -8], vec![26, 0, 2], vec![1, 3, 0], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-adr-sib44-rspbase-retaddr", "xfn_n3r63_699", 2, true, vec![0, "xfn_n3r63_699"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![24, 1, 1], vec![44, 0, 4, 1, 88], vec![35, 0, 3], vec![34, 0, 3], vec![1, 3, 0], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-adr-r12spill-sib44-shr-shl", "xfn_n3r63_700", 2, true, vec![0, "xfn_n3r63_700"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![3, 5, -48, 12], vec![24, 1, 1], vec![44, 0, 5, 1, -48], vec![35, 0, 3], vec![34, 0, 3], vec![1, 3, 0], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-adr-sib120-retaddr-shl3", "xfn_n3r63_701", 2, true, vec![0, "xfn_n3r63_701"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![24, 1, 1], vec![120, 0, 5, 1, 8], vec![34, 0, 3], vec![1, 3, 0], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-adr-sib44-rbpcopy-retaddr", "xfn_n3r63_702", 2, true, vec![0, "xfn_n3r63_702"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![1, 2, 5], vec![24, 1, 1], vec![44, 0, 2, 1, 8], vec![35, 0, 3], vec![34, 0, 3], vec![1, 3, 0], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-adr-xmm79-r12-shr-shl", "xfn_n3r63_703", 2, true, vec![0, "xfn_n3r63_703"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![79, 0, 12], vec![80, 0, 0], vec![35, 0, 3], vec![34, 0, 3], vec![1, 3, 0], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-adr-retaddr-xmm79-shr-shl", "xfn_n3r63_704", 2, true, vec![0, "xfn_n3r63_704"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![2, 0, 5, 8], vec![79, 0, 0], vec![80, 0, 0], vec![35, 0, 3], vec![34, 0, 3], vec![1, 3, 0], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-adr-freshptr-xmm79-andri", "xfn_n3r63_705", 2, true, vec![0, "xfn_n3r63_705"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![14, 0, 12, 1], vec![79, 0, 0], vec![80, 0, 0], vec![31, 0, -8], vec![1, 3, 0], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-adr-sib40-retaddr-2byte-or", "xfn_n3r63_706", 2, true, vec![0, "xfn_n3r63_706"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![24, 1, 1], vec![40, 0, 5, 1, 8], vec![40, 2, 5, 1, 9], vec![34, 2, 8], vec![25, 0, 2], vec![34, 0, 3], vec![1, 3, 0], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-adr-sib42-retaddr-2dword-or", "xfn_n3r63_707", 2, true, vec![0, "xfn_n3r63_707"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![24, 1, 1], vec![42, 0, 5, 1, 8], vec![42, 2, 5, 1, 12], vec![34, 2, 32], vec![25, 0, 2], vec![35, 0, 3], vec![34, 0, 3], vec![1, 3, 0], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-adr-sib44-gcslot-andrr", "xfn_n3r63_708", 2, true, vec![0, "xfn_n3r63_708"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![24, 1, 1], vec![44, 0, 5, 1, -24], vec![4, 2, -8], vec![26, 0, 2], vec![1, 3, 0], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-adr-xmm97-retaddr-andrr", "xfn_n3r63_709", 2, true, vec![0, "xfn_n3r63_709"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![97, 0, 5, 8], vec![80, 0, 0], vec![4, 2, -8], vec![26, 0, 2], vec![1, 3, 0], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-adr-xmm114-savedrbp-shl3", "xfn_n3r63_710", 2, true, vec![0, "xfn_n3r63_710"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![114, 0, 5, 0], vec![80, 0, 0], vec![34, 0, 3], vec![1, 3, 0], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-adr-sib44-retaddr-cmov-andrr", "xfn_n3r63_711", 2, true, vec![0, "xfn_n3r63_711"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![24, 1, 1], vec![44, 0, 5, 1, 8], vec![4, 2, 0], vec![13, 1, 7], vec![76, "e", 2, 0], vec![4, 6, -8], vec![26, 2, 6], vec![1, 3, 2], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-r63-deliver-adr-k38", "xfn_n3r63_712", 0, true, vec![0, "xfn_n3r63_712"], vec![18, 5], vec![1, 5, 4], vec![20, 0], vec![2, 7, 5, 8], vec![7, "rt_unwind_return"])
    ]
}

/// Negative MIR tests 713..730: R65 LOW-1 XMM taint routes (cvt, magic cvtt, pmovmskb, XMM spill, upper lanes, 'nfx GC slots) and key-39 join.
// local
fn xav_air_negative_tests_r65_xmm() -> Val {
    vec![
        xav_amir_neg("air-mir-neg-r65-cvt92-93-retaddr", "xfn_n3r65_713", 2, true, vec![0, "xfn_n3r65_713"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![2, 0, 5, 8], vec![92, 0, 0], vec![93, 0, 0], vec![35, 0, 3], vec![34, 0, 3], vec![1, 3, 0], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-r65-cvt92-93-r12", "xfn_n3r65_714", 2, true, vec![0, "xfn_n3r65_714"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![92, 0, 12], vec![93, 0, 0], vec![35, 0, 3], vec![34, 0, 3], vec![1, 3, 0], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-r65-cvt92-93-savedrbp-andri", "xfn_n3r65_715", 2, true, vec![0, "xfn_n3r65_715"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![2, 0, 5, 0], vec![92, 1, 0], vec![93, 0, 1], vec![31, 0, -8], vec![1, 3, 0], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-r65-movq-magic-cvtt-retaddr", "xfn_n3r65_716", 2, true, vec![0, "xfn_n3r65_716"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![2, 0, 5, 8], vec![79, 0, 0], vec![4, 1, 4841369599423283200], vec![79, 1, 1], vec![83, 0, 1], vec![87, 0, 1], vec![93, 2, 0], vec![35, 2, 3], vec![34, 2, 3], vec![1, 3, 2], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-r65-pmovmskb84-retaddr", "xfn_n3r65_717", 2, true, vec![0, "xfn_n3r65_717"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![2, 0, 5, 8], vec![79, 0, 0], vec![84, 1, 0], vec![34, 1, 3], vec![1, 3, 1], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-r65-vpmovmskb132-retaddr", "xfn_n3r65_718", 2, true, vec![0, "xfn_n3r65_718"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![2, 0, 5, 8], vec![79, 0, 0], vec![132, 1, 0], vec![34, 1, 3], vec![1, 3, 1], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-r65-xmmst96-scratch-reload", "xfn_n3r65_719", 2, true, vec![0, "xfn_n3r65_719"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![2, 0, 5, 8], vec![79, 0, 0], vec![96, 5, -48, 0], vec![2, 1, 5, -48], vec![35, 1, 3], vec![34, 1, 3], vec![1, 3, 1], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-r65-xmmst151-scratch-reload", "xfn_n3r65_720", 2, true, vec![0, "xfn_n3r65_720"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![2, 0, 5, 8], vec![79, 0, 0], vec![151, 5, -48, 0], vec![2, 1, 5, -48], vec![35, 1, 3], vec![34, 1, 3], vec![1, 3, 1], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-r65-ymm127-hdr-span-hi", "xfn_n3r65_721", 2, true, vec![0, "xfn_n3r65_721"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![127, 0, 5, -16], vec![112, 1, 0, 1], vec![80, 2, 1], vec![35, 2, 3], vec![34, 2, 3], vec![1, 3, 2], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-r65-ymm106-hdr-span-lane3", "xfn_n3r65_722", 2, true, vec![0, "xfn_n3r65_722"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![106, 0, 5, -24], vec![112, 1, 0, 1], vec![153, 1, 1], vec![80, 2, 1], vec![35, 2, 3], vec![34, 2, 3], vec![1, 3, 2], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-r65-xmm81-adr-upper-lane", "xfn_n3r65_723", 2, true, vec![0, "xfn_n3r65_723"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![2, 0, 5, 8], vec![3, 5, -48, 0], vec![81, 1, 5, -56], vec![153, 1, 1], vec![80, 2, 1], vec![35, 2, 3], vec![34, 2, 3], vec![1, 3, 2], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-r65-cvt92-93-freshptr-andri", "xfn_n3r65_724", 2, true, vec![0, "xfn_n3r65_724"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![14, 0, 12, 1], vec![92, 0, 0], vec![93, 1, 0], vec![31, 1, -8], vec![1, 3, 1], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-r65-xmmst115-ss-reload", "xfn_n3r65_725", 2, true, vec![0, "xfn_n3r65_725"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![2, 0, 5, 8], vec![79, 0, 0], vec![115, 5, -48, 0], vec![2, 1, 5, -48], vec![35, 1, 3], vec![34, 1, 3], vec![1, 3, 1], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-r65-ymmst128-scratch-reload", "xfn_n3r65_726", 2, true, vec![0, "xfn_n3r65_726"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![2, 0, 5, 8], vec![79, 0, 0], vec![128, 5, -80, 0], vec![2, 1, 5, -80], vec![35, 1, 3], vec![34, 1, 3], vec![1, 3, 1], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-r65-xmm95-nfxslot-andri", "xfn_n3r65_727", 2, true, vec![0, "xfn_n3r65_727"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![4, 7, 7], vec![4, 6, 7], vec![9, "rt_b_cons"], vec![0, 50], vec![3, 5, -24, 0], vec![95, 0, 5, -24], vec![80, 1, 0], vec![31, 1, -8], vec![1, 3, 1], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-r65-xmm95-nfxslot-shrshl", "xfn_n3r65_728", 2, true, vec![0, "xfn_n3r65_728"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![4, 7, 7], vec![4, 6, 7], vec![9, "rt_b_cons"], vec![0, 50], vec![3, 5, -24, 0], vec![95, 0, 5, -24], vec![80, 1, 0], vec![35, 1, 3], vec![34, 1, 3], vec![1, 3, 1], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-r65-xmm81-nfxslot-lane-andri", "xfn_n3r65_729", 2, true, vec![0, "xfn_n3r65_729"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![4, 7, 7], vec![4, 6, 7], vec![9, "rt_b_cons"], vec![0, 50], vec![3, 5, -24, 0], vec![81, 0, 5, -32], vec![153, 0, 0], vec![80, 1, 0], vec![31, 1, -8], vec![1, 3, 1], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-r65-join-xmm-taint-one-arm", "xfn_n3r65_730", 2, true, vec![0, "xfn_n3r65_730"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![2, 0, 5, 8], vec![28, 2, 2], vec![5, "e", 77], vec![79, 0, 0], vec![0, 77], vec![80, 1, 0], vec![35, 1, 3], vec![34, 1, 3], vec![1, 3, 1], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21])
    ]
}

/// Negative MIR tests 731..742: R65 LOW-2 profiling-counter and writable TC-word round trips, plus MED-1 real-pointer controls.
// local
fn xav_air_negative_tests_r65_xpc_tc() -> Val {
    vec![
        xav_amir_neg("air-mir-neg-r65-xpc-retaddr-retag", "xfn_n3r65_731", 2, true, vec![0, "xfn_n3r65_731"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![2, 0, 5, 8], vec![17, "xpc_0", 0], vec![16, 1, "xpc_0"], vec![35, 1, 3], vec![34, 1, 3], vec![1, 3, 1], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-r65-xpc-r12-retag", "xfn_n3r65_732", 2, true, vec![0, "xfn_n3r65_732"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![17, "xpc_0", 12], vec![16, 1, "xpc_0"], vec![35, 1, 3], vec![34, 1, 3], vec![1, 3, 1], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-r65-xpc-join-one-arm", "xfn_n3r65_733", 2, true, vec![0, "xfn_n3r65_733"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![2, 0, 5, 8], vec![28, 2, 2], vec![5, "e", 77], vec![17, "xpc_0", 0], vec![0, 77], vec![16, 1, "xpc_0"], vec![35, 1, 3], vec![34, 1, 3], vec![1, 3, 1], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-r65-xpc-freshptr-andri", "xfn_n3r65_734", 2, true, vec![0, "xfn_n3r65_734"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![14, 0, 12, 1], vec![17, "xpc_0", 0], vec![16, 1, "xpc_0"], vec![31, 1, -8], vec![1, 3, 1], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-r65-gs328-fuel-retaddr", "xfn_n3r65_735", 2, true, vec![0, "xfn_n3r65_735"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![2, 0, 5, 8], vec![71, 328, 0], vec![70, 1, 328], vec![35, 1, 3], vec![34, 1, 3], vec![1, 3, 1], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-r65-gs216-mvcnt-retaddr", "xfn_n3r65_736", 2, true, vec![0, "xfn_n3r65_736"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![2, 0, 5, 8], vec![71, 216, 0], vec![70, 1, 216], vec![35, 1, 3], vec![34, 1, 3], vec![1, 3, 1], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-r65-gs328-fuel-r12-andri", "xfn_n3r65_737", 2, true, vec![0, "xfn_n3r65_737"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![71, 328, 12], vec![70, 1, 328], vec![31, 1, -8], vec![1, 3, 1], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-r65-tcb-fuel-store-reload", "xfn_n3r65_738", 2, true, vec![0, "xfn_n3r65_738"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![70, 2, 0], vec![2, 0, 5, 8], vec![3, 2, 328, 0], vec![2, 1, 2, 328], vec![35, 1, 3], vec![34, 1, 3], vec![1, 3, 1], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-r65-gs-store-tcb-reload", "xfn_n3r65_739", 2, true, vec![0, "xfn_n3r65_739"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![70, 2, 0], vec![2, 0, 5, 8], vec![71, 328, 0], vec![2, 1, 2, 328], vec![35, 1, 3], vec![34, 1, 3], vec![1, 3, 1], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-r65-tcb-store-gs-reload-mvcnt", "xfn_n3r65_740", 2, true, vec![0, "xfn_n3r65_740"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![70, 2, 0], vec![2, 0, 5, 8], vec![3, 2, 216, 0], vec![70, 1, 216], vec![35, 1, 3], vec![34, 1, 3], vec![1, 3, 1], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-r65-ptr-path-fxand", "xfn_n3r65_741", 2, true, vec![0, "xfn_n3r65_741"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![4, 7, 7], vec![4, 6, 7], vec![9, "rt_b_cons"], vec![0, 50], vec![1, 1, 0], vec![28, 2, 2], vec![5, "e", 77], vec![4, 1, 8], vec![0, 77], vec![31, 1, 1073741816], vec![3, 5, -24, 1], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-r65-ptr-spill-fxand", "xfn_n3r65_742", 2, true, vec![0, "xfn_n3r65_742"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![4, 7, 7], vec![4, 6, 7], vec![9, "rt_b_cons"], vec![0, 50], vec![3, 5, -24, 0], vec![28, 2, 2], vec![5, "e", 77], vec![142, 5, -24, 7], vec![0, 77], vec![2, 1, 5, -24], vec![31, 1, 1073741816], vec![3, 5, -24, 1], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21])
    ]
}

/// Negative MIR tests 743..763: R67 LOW-2 thread-context return-address leaks via lock RMW and XMM loads/stores through 'tcb.
// local
fn xav_air_negative_tests_r67_tc() -> Val {
    vec![
        xav_amir_neg("air-mir-neg-r67-tcb-fuel-xadd72", "xfn_n3r67_743", 2, true, vec![0, "xfn_n3r67_743"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![70, 2, 0], vec![2, 0, 5, 8], vec![71, 328, 0], vec![4, 1, 0], vec![72, 2, 328, 1], vec![35, 1, 3], vec![34, 1, 3], vec![1, 3, 1], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-r67-tcb-fuel-xchg73", "xfn_n3r67_744", 2, true, vec![0, "xfn_n3r67_744"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![70, 2, 0], vec![2, 0, 5, 8], vec![71, 328, 0], vec![4, 1, 0], vec![73, 2, 328, 1], vec![35, 1, 3], vec![34, 1, 3], vec![1, 3, 1], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-r67-tcb-fuel-cmpxchg74", "xfn_n3r67_745", 2, true, vec![0, "xfn_n3r67_745"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![70, 2, 0], vec![2, 1, 5, 8], vec![71, 328, 1], vec![4, 0, 0], vec![4, 1, 0], vec![74, 2, 328, 1], vec![35, 0, 3], vec![34, 0, 3], vec![1, 3, 0], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-r67-tcb-mvcnt-xchg73", "xfn_n3r67_746", 2, true, vec![0, "xfn_n3r67_746"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![70, 2, 0], vec![2, 0, 5, 8], vec![71, 216, 0], vec![4, 1, 0], vec![73, 2, 216, 1], vec![35, 1, 3], vec![34, 1, 3], vec![1, 3, 1], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-r67-tcb-xadd72-store-gs-reload", "xfn_n3r67_747", 2, true, vec![0, "xfn_n3r67_747"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![70, 2, 0], vec![2, 0, 5, 8], vec![72, 2, 328, 0], vec![70, 1, 328], vec![35, 1, 3], vec![34, 1, 3], vec![1, 3, 1], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-r67-tcb-xchg73-store-gs-reload", "xfn_n3r67_748", 2, true, vec![0, "xfn_n3r67_748"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![70, 2, 0], vec![2, 0, 5, 8], vec![73, 2, 328, 0], vec![70, 1, 328], vec![35, 1, 3], vec![34, 1, 3], vec![1, 3, 1], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-r67-tcb-cmpxchg74-store-gs-reload", "xfn_n3r67_749", 2, true, vec![0, "xfn_n3r67_749"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![70, 2, 0], vec![2, 1, 5, 8], vec![4, 0, 0], vec![74, 2, 328, 1], vec![70, 1, 328], vec![35, 1, 3], vec![34, 1, 3], vec![1, 3, 1], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-r67-tcb-fuel-xmm95-movq", "xfn_n3r67_750", 2, true, vec![0, "xfn_n3r67_750"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![70, 2, 0], vec![2, 0, 5, 8], vec![71, 328, 0], vec![95, 0, 2, 328], vec![80, 1, 0], vec![35, 1, 3], vec![34, 1, 3], vec![1, 3, 1], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-r67-tcb-mvcnt-xmm111-movq", "xfn_n3r67_751", 2, true, vec![0, "xfn_n3r67_751"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![70, 2, 0], vec![2, 0, 5, 8], vec![71, 216, 0], vec![111, 0, 2, 216], vec![80, 1, 0], vec![35, 1, 3], vec![34, 1, 3], vec![1, 3, 1], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-r67-tcb-fuel-xmm114-shl3", "xfn_n3r67_752", 2, true, vec![0, "xfn_n3r67_752"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![70, 2, 0], vec![2, 0, 5, 8], vec![71, 328, 0], vec![114, 0, 2, 328], vec![80, 1, 0], vec![34, 1, 3], vec![1, 3, 1], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-r67-tcb-mvcnt-xmm126-shl3", "xfn_n3r67_753", 2, true, vec![0, "xfn_n3r67_753"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![70, 2, 0], vec![2, 0, 5, 8], vec![71, 216, 0], vec![126, 0, 2, 216], vec![80, 1, 0], vec![34, 1, 3], vec![1, 3, 1], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-r67-tcb-fuel-xmm81-span16", "xfn_n3r67_754", 2, true, vec![0, "xfn_n3r67_754"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![70, 2, 0], vec![2, 0, 5, 8], vec![71, 328, 0], vec![81, 0, 2, 320], vec![153, 0, 0], vec![80, 1, 0], vec![35, 1, 3], vec![34, 1, 3], vec![1, 3, 1], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-r67-tcb-fuel-xmm97-span16", "xfn_n3r67_755", 2, true, vec![0, "xfn_n3r67_755"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![70, 2, 0], vec![2, 0, 5, 8], vec![71, 328, 0], vec![97, 0, 2, 320], vec![153, 0, 0], vec![80, 1, 0], vec![35, 1, 3], vec![34, 1, 3], vec![1, 3, 1], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-r67-tcb-fuel-xmm134-span16", "xfn_n3r67_756", 2, true, vec![0, "xfn_n3r67_756"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![70, 2, 0], vec![2, 0, 5, 8], vec![71, 328, 0], vec![134, 0, 2, 320], vec![153, 0, 0], vec![80, 1, 0], vec![35, 1, 3], vec![34, 1, 3], vec![1, 3, 1], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-r67-tcb-fuel-xmm171-span16", "xfn_n3r67_757", 2, true, vec![0, "xfn_n3r67_757"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![70, 2, 0], vec![2, 0, 5, 8], vec![71, 328, 0], vec![171, 0, 2, 320], vec![153, 0, 0], vec![80, 1, 0], vec![35, 1, 3], vec![34, 1, 3], vec![1, 3, 1], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-r67-tcb-fuel-xmm95-cvtt93", "xfn_n3r67_758", 2, true, vec![0, "xfn_n3r67_758"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![70, 2, 0], vec![2, 0, 5, 8], vec![71, 328, 0], vec![95, 0, 2, 328], vec![93, 1, 0], vec![35, 1, 3], vec![34, 1, 3], vec![1, 3, 1], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-r67-tcb-fuel-xmm95-pmovmskb84", "xfn_n3r67_759", 2, true, vec![0, "xfn_n3r67_759"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![70, 2, 0], vec![2, 0, 5, 8], vec![71, 328, 0], vec![95, 0, 2, 328], vec![84, 1, 0], vec![34, 1, 3], vec![1, 3, 1], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-r67-xmm-st96-tcb-fuel-reload", "xfn_n3r67_760", 2, true, vec![0, "xfn_n3r67_760"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![70, 2, 0], vec![2, 0, 5, 8], vec![79, 0, 0], vec![96, 2, 328, 0], vec![70, 1, 328], vec![35, 1, 3], vec![34, 1, 3], vec![1, 3, 1], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-r67-xmm-st115-tcb-fuel-reload", "xfn_n3r67_761", 2, true, vec![0, "xfn_n3r67_761"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![70, 2, 0], vec![2, 0, 5, 8], vec![79, 0, 0], vec![115, 2, 328, 0], vec![70, 1, 328], vec![35, 1, 3], vec![34, 1, 3], vec![1, 3, 1], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-r67-xmm-st98-tcb-mvcnt-reload", "xfn_n3r67_762", 2, true, vec![0, "xfn_n3r67_762"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![70, 2, 0], vec![2, 0, 5, 8], vec![79, 0, 0], vec![98, 2, 216, 0], vec![70, 1, 216], vec![35, 1, 3], vec![34, 1, 3], vec![1, 3, 1], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-r67-xmm-st151-tcb-mvcnt-reload", "xfn_n3r67_763", 2, true, vec![0, "xfn_n3r67_763"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![70, 2, 0], vec![2, 0, 5, 8], vec![79, 0, 0], vec![151, 2, 216, 0], vec![70, 1, 216], vec![35, 1, 3], vec![34, 1, 3], vec![1, 3, 1], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21])
    ]
}

/// Negative MIR tests 978..985 (W8-7): the mv-count twins of R65/R67 thread-context return-address round trips
/// 738/739/747..750/760/761, whose fuel-slot fixtures W7-4's fuel integrity rule now refuses at the gs:[328] store
/// (before the k59 taint is reached): a return address stored to the 'tcb or direct mv-count word gs:[216] through
/// mov, lock xadd / xchg / cmpxchg or an XMM store reloads raw, so it never becomes a GC root.
// local
fn xav_air_negative_tests_r67_tc216() -> Val {
    vec![
        xav_amir_neg("air-mir-neg-w87-tcb-mvcnt-store-reload", "xfn_w87t_975", 2, true, vec![0, "xfn_w87t_975"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![70, 2, 0], vec![2, 0, 5, 8], vec![3, 2, 216, 0], vec![2, 1, 2, 216], vec![35, 1, 3], vec![34, 1, 3], vec![1, 3, 1], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-w87-gs-mvcnt-store-tcb-reload", "xfn_w87t_976", 2, true, vec![0, "xfn_w87t_976"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![70, 2, 0], vec![2, 0, 5, 8], vec![71, 216, 0], vec![2, 1, 2, 216], vec![35, 1, 3], vec![34, 1, 3], vec![1, 3, 1], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-w87-tcb-mvcnt-xadd72-gs-reload", "xfn_w87t_977", 2, true, vec![0, "xfn_w87t_977"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![70, 2, 0], vec![2, 0, 5, 8], vec![72, 2, 216, 0], vec![70, 1, 216], vec![35, 1, 3], vec![34, 1, 3], vec![1, 3, 1], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-w87-tcb-mvcnt-xchg73-gs-reload", "xfn_w87t_978", 2, true, vec![0, "xfn_w87t_978"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![70, 2, 0], vec![2, 0, 5, 8], vec![73, 2, 216, 0], vec![70, 1, 216], vec![35, 1, 3], vec![34, 1, 3], vec![1, 3, 1], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-w87-tcb-mvcnt-cmpxchg74-gs-reload", "xfn_w87t_979", 2, true, vec![0, "xfn_w87t_979"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![70, 2, 0], vec![2, 1, 5, 8], vec![4, 0, 0], vec![74, 2, 216, 1], vec![70, 1, 216], vec![35, 1, 3], vec![34, 1, 3], vec![1, 3, 1], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-w87-xmm-st96-tcb-mvcnt-reload", "xfn_w87t_980", 2, true, vec![0, "xfn_w87t_980"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![70, 2, 0], vec![2, 0, 5, 8], vec![79, 0, 0], vec![96, 2, 216, 0], vec![70, 1, 216], vec![35, 1, 3], vec![34, 1, 3], vec![1, 3, 1], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-w87-xmm-st115-tcb-mvcnt-reload", "xfn_w87t_981", 2, true, vec![0, "xfn_w87t_981"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![70, 2, 0], vec![2, 0, 5, 8], vec![79, 0, 0], vec![115, 2, 216, 0], vec![70, 1, 216], vec![35, 1, 3], vec![34, 1, 3], vec![1, 3, 1], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-w87-tcb-mvcnt-xmm95-movq", "xfn_w87t_982", 2, true, vec![0, "xfn_w87t_982"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![70, 2, 0], vec![2, 0, 5, 8], vec![3, 2, 216, 0], vec![95, 0, 2, 216], vec![80, 1, 0], vec![35, 1, 3], vec![34, 1, 3], vec![1, 3, 1], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21])
    ]
}

/// Negative MIR tests: R69 MED-1 op 183 (`ror r64`) provenance propagation and Wave-10 no-heap-regs r12/r13 laundering.
// local
fn xav_air_negative_tests_r69_w10_ror() -> Val {
    vec![
        xav_amir_neg("air-mir-neg-r69-adr-ror183-shl3-rbp", "xfn_n3r69_764", 2, true, vec![0, "xfn_n3r69_764"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![1, 0, 5], vec![183, 0, 3], vec![34, 0, 3], vec![1, 3, 0], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-r69-nhr-r12-before-overwrite", "xfn_n3r69_765", 0, true, vec![0, "xfn_n3r69_765"], vec![18, 5], vec![1, 5, 4], vec![20, 1515870752], vec![12, 4, 24], vec![3, 5, -16, 12], vec![1, 7, 12], vec![35, 7, 3], vec![34, 7, 3], vec![7, "rt_unwind_return"]),
        xav_amir_neg("air-mir-neg-r69-nhr-r13-before-overwrite", "xfn_n3r69_766", 0, true, vec![0, "xfn_n3r69_766"], vec![18, 5], vec![1, 5, 4], vec![20, 1515870722], vec![12, 4, 24], vec![3, 5, -16, 13], vec![1, 7, 13], vec![31, 7, -8], vec![7, "rt_unwind_return"]),
        xav_amir_neg("air-mir-neg-r69-nhr-r12-one-arm-launder", "xfn_n3r69_767", 0, true, vec![0, "xfn_n3r69_767"], vec![18, 5], vec![1, 5, 4], vec![20, 1515870752], vec![12, 4, 24], vec![3, 5, -16, 12], vec![28, 7, 7], vec![5, "e", 76], vec![7, 77], vec![0, 76], vec![4, 12, 40], vec![0, 77], vec![1, 7, 12], vec![35, 7, 3], vec![34, 7, 3], vec![7, "rt_unwind_return"]),
        xav_amir_neg("air-mir-neg-r69-nhr-r12-saved-slot-reload", "xfn_n3r69_768", 0, true, vec![0, "xfn_n3r69_768"], vec![18, 5], vec![1, 5, 4], vec![20, 1515870752], vec![12, 4, 24], vec![3, 5, -16, 12], vec![4, 12, 40], vec![2, 7, 5, -16], vec![35, 7, 3], vec![34, 7, 3], vec![7, "rt_unwind_return"]),
        xav_amir_neg("air-mir-neg-r69-nhr-r12-after-restore", "xfn_n3r69_769", 0, true, vec![0, "xfn_n3r69_769"], vec![18, 5], vec![1, 5, 4], vec![20, 1515870752], vec![12, 4, 24], vec![3, 5, -16, 12], vec![4, 12, 40], vec![2, 12, 5, -16], vec![1, 7, 12], vec![35, 7, 3], vec![34, 7, 3], vec![7, "rt_unwind_return"]),
        xav_amir_neg("air-mir-neg-r69-adr-retaddr-fxguard", "xfn_n3r69_770", 2, true, vec![0, "xfn_n3r69_770"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![2, 0, 5, 8], vec![13, 0, 7], vec![5, "ne", 9], vec![1, 3, 0], vec![9, "rt_b_cons"], vec![0, 9], vec![4, 0, 8], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21])
    ]
}

/// Negative MIR tests 771..792: R71 LOW-1 `'adr` spill-slot lock RMW / partial-overwrite / unaligned-store seals,
/// running-count key-57 `'uninit` reload seal, and LOW-2 borrowed-r12 `lea` (op 14) key-60 / forgery fixtures.
// local
fn xav_air_negative_tests_r71_rmw_partial() -> Val {
    vec![
        xav_amir_neg("air-mir-neg-r71-rmw-xchg-retaddr", "xfn_n3r71_771", 2, true, vec![0, "xfn_n3r71_771"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![2, 1, 5, 8], vec![4, 0, 40], vec![3, 5, -40, 0], vec![73, 5, -40, 1], vec![2, 1, 5, -40], vec![35, 1, 3], vec![34, 1, 3], vec![1, 3, 1], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-r71-rmw-xadd-retaddr", "xfn_n3r71_772", 2, true, vec![0, "xfn_n3r71_772"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![2, 1, 5, 8], vec![4, 0, 0], vec![3, 5, -40, 0], vec![72, 5, -40, 1], vec![2, 1, 5, -40], vec![35, 1, 3], vec![34, 1, 3], vec![1, 3, 1], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-r71-rmw-cmpxchg-retaddr", "xfn_n3r71_773", 2, true, vec![0, "xfn_n3r71_773"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![2, 1, 5, 8], vec![4, 0, 0], vec![3, 5, -40, 0], vec![74, 5, -40, 1], vec![2, 1, 5, -40], vec![35, 1, 3], vec![34, 1, 3], vec![1, 3, 1], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-r71-rmw-xchg-r12copy", "xfn_n3r71_774", 2, true, vec![0, "xfn_n3r71_774"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![1, 1, 12], vec![4, 0, 40], vec![3, 5, -40, 0], vec![73, 5, -40, 1], vec![2, 1, 5, -40], vec![35, 1, 3], vec![34, 1, 3], vec![1, 3, 1], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-r71-rmw-xchg-savedrbp", "xfn_n3r71_775", 2, true, vec![0, "xfn_n3r71_775"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![2, 1, 5, 0], vec![4, 0, 40], vec![3, 5, -40, 0], vec![73, 5, -40, 1], vec![2, 1, 5, -40], vec![35, 1, 3], vec![34, 1, 3], vec![1, 3, 1], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-r71-rmw-xadd-old-adr", "xfn_n3r71_776", 2, true, vec![0, "xfn_n3r71_776"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![2, 1, 5, 8], vec![3, 5, -40, 1], vec![4, 0, 0], vec![72, 5, -40, 0], vec![2, 1, 5, -40], vec![35, 1, 3], vec![34, 1, 3], vec![1, 3, 1], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-r71-rmw-cmpxchg-old-adr", "xfn_n3r71_777", 2, true, vec![0, "xfn_n3r71_777"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![2, 1, 5, 8], vec![3, 5, -40, 1], vec![4, 0, 0], vec![74, 5, -40, 0], vec![2, 1, 5, -40], vec![35, 1, 3], vec![34, 1, 3], vec![1, 3, 1], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-r71-partial8-over-adr", "xfn_n3r71_778", 2, true, vec![0, "xfn_n3r71_778"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![2, 1, 5, 8], vec![3, 5, -40, 1], vec![4, 0, 0], vec![39, 5, -40, 0], vec![2, 1, 5, -40], vec![35, 1, 3], vec![34, 1, 3], vec![1, 3, 1], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-r71-partial16-over-adr", "xfn_n3r71_779", 2, true, vec![0, "xfn_n3r71_779"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![2, 1, 5, 8], vec![3, 5, -40, 1], vec![4, 0, 0], vec![144, 5, -34, 0], vec![2, 1, 5, -40], vec![35, 1, 3], vec![34, 1, 3], vec![1, 3, 1], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-r71-partial32hi-over-adr", "xfn_n3r71_780", 2, true, vec![0, "xfn_n3r71_780"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![2, 1, 5, 8], vec![3, 5, -40, 1], vec![4, 0, 0], vec![136, 5, -36, 0], vec![2, 1, 5, -40], vec![35, 1, 3], vec![34, 1, 3], vec![1, 3, 1], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-r71-partial32hi-over-adr-r12", "xfn_n3r71_781", 2, true, vec![0, "xfn_n3r71_781"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![1, 1, 12], vec![3, 5, -40, 1], vec![4, 0, 0], vec![136, 5, -36, 0], vec![2, 1, 5, -40], vec![35, 1, 3], vec![34, 1, 3], vec![1, 3, 1], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-r71-xmm-movss-over-adr", "xfn_n3r71_782", 2, true, vec![0, "xfn_n3r71_782"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![2, 1, 5, 8], vec![3, 5, -40, 1], vec![4, 0, 0], vec![79, 0, 0], vec![115, 5, -36, 0], vec![2, 1, 5, -40], vec![35, 1, 3], vec![34, 1, 3], vec![1, 3, 1], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-r71-nhr-xchg-hp", "xfn_n3r71_783", 0, true, vec![0, "xfn_n3r71_783"], vec![18, 5], vec![1, 5, 4], vec![20, 1515870752], vec![12, 4, 40], vec![3, 5, -16, 12], vec![4, 0, 40], vec![3, 5, -24, 0], vec![73, 5, -24, 12], vec![2, 7, 5, -24], vec![35, 7, 3], vec![34, 7, 3], vec![7, "rt_unwind_return"]),
        xav_amir_neg("air-mir-neg-r71-nhr-xadd-hp", "xfn_n3r71_784", 0, true, vec![0, "xfn_n3r71_784"], vec![18, 5], vec![1, 5, 4], vec![20, 1515870752], vec![12, 4, 40], vec![3, 5, -16, 12], vec![4, 0, 0], vec![3, 5, -24, 0], vec![72, 5, -24, 12], vec![2, 7, 5, -24], vec![35, 7, 3], vec![34, 7, 3], vec![7, "rt_unwind_return"]),
        xav_amir_neg("air-mir-neg-r71-nhr-cmpxchg-hpcopy", "xfn_n3r71_785", 0, true, vec![0, "xfn_n3r71_785"], vec![18, 5], vec![1, 5, 4], vec![20, 1515870752], vec![12, 4, 40], vec![3, 5, -16, 12], vec![1, 6, 12], vec![4, 0, 0], vec![3, 5, -24, 0], vec![74, 5, -24, 6], vec![2, 7, 5, -24], vec![35, 7, 3], vec![34, 7, 3], vec![7, "rt_unwind_return"]),
        xav_amir_neg("air-mir-neg-r71-nhr-partial32hi-hp", "xfn_n3r71_786", 0, true, vec![0, "xfn_n3r71_786"], vec![18, 5], vec![1, 5, 4], vec![20, 1515870752], vec![12, 4, 40], vec![3, 5, -16, 12], vec![3, 5, -24, 12], vec![4, 0, 0], vec![136, 5, -20, 0], vec![2, 7, 5, -24], vec![35, 7, 3], vec![34, 7, 3], vec![7, "rt_unwind_return"]),
        xav_amir_neg("air-mir-neg-r71-nhr-xchg-unsaved-r13", "xfn_n3r71_787", 0, true, vec![0, "xfn_n3r71_787"], vec![18, 5], vec![1, 5, 4], vec![20, 1515870752], vec![12, 4, 40], vec![3, 5, -16, 12], vec![1, 6, 13], vec![4, 0, 40], vec![3, 5, -24, 0], vec![73, 5, -24, 6], vec![2, 7, 5, -24], vec![35, 7, 3], vec![34, 7, 3], vec![7, "rt_unwind_return"]),
        xav_amir_neg("air-mir-neg-r71-unaligned-movmr-r12", "xfn_n3r71_788", 2, true, vec![0, "xfn_n3r71_788"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![3, 5, -44, 12], vec![2, 1, 5, -48], vec![35, 1, 3], vec![34, 1, 3], vec![1, 3, 1], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-r71-partial32-store-r12", "xfn_n3r71_789", 2, true, vec![0, "xfn_n3r71_789"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![136, 5, -40, 12], vec![2, 1, 5, -40], vec![35, 1, 3], vec![34, 1, 3], vec![1, 3, 1], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-r71-nhr-r12-lea0-ptr60-andri", "xfn_n3r71_790", 0, true, vec![0, "xfn_n3r71_790"], vec![18, 5], vec![1, 5, 4], vec![20, 1515870752], vec![12, 4, 24], vec![3, 5, -16, 12], vec![16, 12, "xsym_0"], vec![14, 7, 12, 0], vec![31, 7, -8], vec![7, "rt_unwind_return"]),
        xav_amir_neg("air-mir-neg-r71-nhr-r12-lea1-forge", "xfn_n3r71_791", 0, true, vec![0, "xfn_n3r71_791"], vec![18, 5], vec![1, 5, 4], vec![20, 1515870752], vec![12, 4, 24], vec![3, 5, -16, 12], vec![4, 12, 40], vec![14, 7, 12, 1], vec![7, "rt_unwind_return"]),
        xav_amir_neg("air-mir-neg-r71-rc-k57-uninit-root", "xfn_n3r71_792", 4, true, vec![0, "xfn_n3r71_792"], vec![18, 5], vec![1, 5, 4], vec![20, 3], vec![18, 3], vec![18, 14], vec![18, 15], vec![12, 4, 48], vec![2, 0, 5, 8], vec![79, 0, 0], vec![115, 5, -64, 0], vec![2, 3, 5, -64], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 15, 5, -32], vec![2, 14, 5, -24], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-r71-frameless-key56-right-merge", "xfn_n3r71_793", 0, true, vec![0, "xfn_n3r71_793"], vec![28, 7, 7], vec![5, "e", 76], vec![2, 0, 4, 0], vec![7, 77], vec![0, 76], vec![4, 0, 40], vec![0, 77], vec![35, 0, 3], vec![34, 0, 3], vec![1, 7, 0], vec![7, "rt_unwind_return"])
    ]
}

/// Negative MIR tests 794..806: R73 LOW-1 `'adr` spill survival across frame-slot reuse (`pop`, `add`/`sub rsp`,
/// teardown/reframe A1..A4/A6) and LOW-2 mutation-killing fixtures for N3, N5 (R1/R1b), N9 (K1), N19 (E1/E1b/E1c), N21 (J4).
// local
fn xav_air_negative_tests_r73_low1_low2() -> Val {
    let callee = vec!["xfn_n3r73_callee", 0, 80, true, vec![vec![0, "xfn_n3r73_callee"], vec![4, 0, 8], vec![21]]];
    vec![
        xav_amir_neg("air-mir-neg-r73-a1-push-add-sub-reload", "xfn_n3r73_794", 2, true, vec![0, "xfn_n3r73_794"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![2, 1, 5, 8], vec![18, 1], vec![11, 4, 8], vec![12, 4, 8], vec![2, 1, 5, -96], vec![11, 4, 8], vec![35, 1, 3], vec![34, 1, 3], vec![1, 3, 1], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-r73-a2-push-pop-sub-reload", "xfn_n3r73_795", 2, true, vec![0, "xfn_n3r73_795"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![2, 1, 5, 8], vec![18, 1], vec![19, 2], vec![12, 4, 8], vec![2, 1, 5, -96], vec![11, 4, 8], vec![35, 1, 3], vec![34, 1, 3], vec![1, 3, 1], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-r73-a3-spill-add-sub-reload", "xfn_n3r73_796", 2, true, vec![0, "xfn_n3r73_796"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![2, 1, 5, 8], vec![3, 5, -88, 1], vec![11, 4, 8], vec![12, 4, 8], vec![2, 1, 5, -88], vec![11, 4, 8], vec![35, 1, 3], vec![34, 1, 3], vec![1, 3, 1], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-r73-a4-push-add-sub-pop", "xfn_n3r73_797", 2, true, vec![0, "xfn_n3r73_797"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![2, 1, 5, 8], vec![18, 1], vec![11, 4, 8], vec![12, 4, 8], vec![19, 1], vec![35, 1, 3], vec![34, 1, 3], vec![1, 3, 1], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-r73-a6-teardown-reframe-reload", "xfn_n3r73_798", 2, true, vec![0, "xfn_n3r73_798"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![2, 1, 5, 8], vec![3, 5, -40, 1], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![2, 1, 5, -40], vec![35, 1, 3], vec![34, 1, 3], vec![1, 3, 1], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-r73-n3-rmw-known-ptr-andm8", "xfn_n3r73_799", 2, true, vec![0, "xfn_n3r73_799"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![9, "rt_b_cons"], vec![1, 1, 0], vec![4, 0, 40], vec![3, 5, -40, 0], vec![73, 5, -40, 1], vec![2, 1, 5, -40], vec![31, 1, -8], vec![1, 3, 1], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-r73-r1-rc-adr-across-gc-root", "xfn_n3r73_800", 4, true, vec![0, "xfn_n3r73_800"], vec![18, 5], vec![1, 5, 4], vec![20, 3], vec![18, 3], vec![18, 14], vec![18, 15], vec![12, 4, 48], vec![2, 0, 5, 8], vec![3, 5, -64, 0], vec![9, "rt_b_cons"], vec![2, 3, 5, -64], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 15, 5, -32], vec![2, 14, 5, -24], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-r73-r1b-rc-adr-across-gc-launder", "xfn_n3r73_801", 4, true, vec![0, "xfn_n3r73_801"], vec![18, 5], vec![1, 5, 4], vec![20, 3], vec![18, 3], vec![18, 14], vec![18, 15], vec![12, 4, 48], vec![2, 0, 5, 8], vec![3, 5, -64, 0], vec![9, "rt_b_cons"], vec![2, 3, 5, -64], vec![35, 3, 3], vec![34, 3, 3], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 15, 5, -32], vec![2, 14, 5, -24], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-r73-k1-rc-k57-uninit-pop-root", "xfn_n3r73_802", 4, true, vec![0, "xfn_n3r73_802"], vec![18, 5], vec![1, 5, 4], vec![20, 3], vec![18, 3], vec![18, 14], vec![18, 15], vec![12, 4, 48], vec![2, 0, 5, 8], vec![79, 0, 0], vec![115, 4, 0, 0], vec![19, 3], vec![12, 4, 8], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 15, 5, -32], vec![2, 14, 5, -24], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        cons(
            "air-mir-neg-r73-e1-join-adr-clob-launder",
            vec![
                sym("xa-air-mir-dump"),
                "neg",
                None,
                None,
                vec![
                    vec![
                        "xfn_n3r73_803",
                        2,
                        80,
                        true,
                        vec![
                            vec![0, "xfn_n3r73_803"],
                            vec![18, 5],
                            vec![1, 5, 4],
                            vec![20, 2],
                            vec![18, 3],
                            vec![20, 7],
                            vec![12, 4, 64],
                            vec![28, 7, 7],
                            vec![5, "e", 76],
                            vec![2, 1, 5, 8],
                            vec![3, 5, -40, 1],
                            vec![7, 77],
                            vec![0, 76],
                            vec![9, "xfn_n3r73_callee"],
                            vec![3, 5, -40, 1],
                            vec![0, 77],
                            vec![2, 1, 5, -40],
                            vec![35, 1, 3],
                            vec![34, 1, 3],
                            vec![4, 7, 8],
                            vec![4, 6, 16],
                            vec![1, 3, 1],
                            vec![9, "rt_b_cons"],
                            vec![0, 9],
                            vec![2, 3, 5, -16],
                            vec![1, 4, 5],
                            vec![19, 5],
                            vec![21]
                        ]
                    ],
                    callee
                ]
            ]
        ),
        cons(
            "air-mir-neg-r73-e1b-clob-reload-launder",
            vec![
                sym("xa-air-mir-dump"),
                "neg",
                None,
                None,
                vec![
                    vec![
                        "xfn_n3r73_804",
                        2,
                        80,
                        true,
                        vec![
                            vec![0, "xfn_n3r73_804"],
                            vec![18, 5],
                            vec![1, 5, 4],
                            vec![20, 2],
                            vec![18, 3],
                            vec![20, 7],
                            vec![12, 4, 64],
                            vec![9, "xfn_n3r73_callee"],
                            vec![3, 5, -40, 1],
                            vec![2, 1, 5, -40],
                            vec![35, 1, 3],
                            vec![34, 1, 3],
                            vec![4, 7, 8],
                            vec![4, 6, 16],
                            vec![1, 3, 1],
                            vec![9, "rt_b_cons"],
                            vec![0, 9],
                            vec![2, 3, 5, -16],
                            vec![1, 4, 5],
                            vec![19, 5],
                            vec![21]
                        ]
                    ],
                    callee
                ]
            ]
        ),
        cons(
            "air-mir-neg-r73-e1c-join-adr-clob-andm8",
            vec![
                sym("xa-air-mir-dump"),
                "neg",
                None,
                None,
                vec![
                    vec![
                        "xfn_n3r73_805",
                        2,
                        80,
                        true,
                        vec![
                            vec![0, "xfn_n3r73_805"],
                            vec![18, 5],
                            vec![1, 5, 4],
                            vec![20, 2],
                            vec![18, 3],
                            vec![20, 7],
                            vec![12, 4, 64],
                            vec![28, 7, 7],
                            vec![5, "e", 76],
                            vec![2, 1, 5, 8],
                            vec![3, 5, -40, 1],
                            vec![7, 77],
                            vec![0, 76],
                            vec![9, "xfn_n3r73_callee"],
                            vec![3, 5, -40, 1],
                            vec![0, 77],
                            vec![2, 1, 5, -40],
                            vec![31, 1, -8],
                            vec![4, 7, 8],
                            vec![4, 6, 16],
                            vec![1, 3, 1],
                            vec![9, "rt_b_cons"],
                            vec![0, 9],
                            vec![2, 3, 5, -16],
                            vec![1, 4, 5],
                            vec![19, 5],
                            vec![21]
                        ]
                    ],
                    callee
                ]
            ]
        ),
        xav_amir_neg("air-mir-neg-r73-j4-join-vdeep-adr-fallthrough", "xfn_n3r73_806", 2, true, vec![0, "xfn_n3r73_806"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 512], vec![28, 7, 7], vec![5, "e", 76], vec![2, 1, 5, 8], vec![3, 5, -480, 1], vec![0, 76], vec![2, 1, 5, -480], vec![35, 1, 3], vec![34, 1, 3], vec![1, 3, 1], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-r73-n6-partial32-over-fx-r12", "xfn_n3r73_807", 2, true, vec![0, "xfn_n3r73_807"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![4, 0, 8], vec![3, 5, -40, 0], vec![136, 5, -40, 12], vec![2, 1, 5, -40], vec![35, 1, 3], vec![34, 1, 3], vec![1, 3, 1], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-r73-n7-unaligned-over-fx-r12", "xfn_n3r73_808", 2, true, vec![0, "xfn_n3r73_808"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![4, 0, 8], vec![3, 5, -48, 0], vec![3, 5, -40, 0], vec![3, 5, -44, 12], vec![2, 1, 5, -48], vec![35, 1, 3], vec![34, 1, 3], vec![1, 3, 1], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-r73-l1-rc-push-pop-sub-reload", "xfn_n3r73_809", 4, true, vec![0, "xfn_n3r73_809"], vec![18, 5], vec![1, 5, 4], vec![20, 3], vec![18, 3], vec![18, 14], vec![18, 15], vec![12, 4, 48], vec![2, 1, 5, 8], vec![18, 1], vec![19, 2], vec![12, 4, 8], vec![2, 1, 5, -88], vec![11, 4, 8], vec![35, 1, 3], vec![34, 1, 3], vec![1, 3, 1], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 15, 5, -32], vec![2, 14, 5, -24], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-r73-l2-rc-spill-add-sub-reload", "xfn_n3r73_810", 4, true, vec![0, "xfn_n3r73_810"], vec![18, 5], vec![1, 5, 4], vec![20, 3], vec![18, 3], vec![18, 14], vec![18, 15], vec![12, 4, 48], vec![2, 1, 5, 8], vec![3, 5, -80, 1], vec![11, 4, 8], vec![12, 4, 8], vec![2, 1, 5, -80], vec![35, 1, 3], vec![34, 1, 3], vec![1, 3, 1], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 15, 5, -32], vec![2, 14, 5, -24], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-r73-n10-rc-k57-uninit-launder", "xfn_n3r73_811", 4, true, vec![0, "xfn_n3r73_811"], vec![18, 5], vec![1, 5, 4], vec![20, 3], vec![18, 3], vec![18, 14], vec![18, 15], vec![12, 4, 48], vec![2, 0, 5, 8], vec![79, 0, 0], vec![115, 5, -64, 0], vec![2, 3, 5, -64], vec![35, 3, 3], vec![34, 3, 3], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 15, 5, -32], vec![2, 14, 5, -24], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21])
    ]
}

/// Negative MIR tests 812..827: R75 LOW-2 mutation-killing fixtures for need-ptr60 gate entries (17, 70, 71, 72..74,
/// 79, 92), bit-56 preservation across cd-pack joins and clob-dead-step repacks, A6R/A6P non-rc `'uninit` RMW/pop,
/// CF4 mov-rr empty-fpm `cd.adr`, and CS1 `bsr`/`bsf`/`popcnt` provenance.
// local
fn xav_air_negative_tests_r75_low2() -> Val {
    let callee = vec!["xfn_n3r75_callee", 0, 80, true, vec![vec![0, "xfn_n3r75_callee"], vec![4, 0, 8], vec![21]]];
    vec![
        xav_amir_neg("air-mir-neg-r75-k17-xpc-ptr-roundtrip", "xfn_n3r75_812", 2, true, vec![0, "xfn_n3r75_812"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![9, "rt_b_cons"], vec![17, "xpc_r75", 0], vec![16, 1, "xpc_r75"], vec![13, 1, 7], vec![5, "ne", 9], vec![1, 3, 1], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-r75-k70-tcb-store-ptr-reload", "xfn_n3r75_813", 2, true, vec![0, "xfn_n3r75_813"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![9, "rt_b_cons"], vec![70, 11, 0], vec![3, 11, 328, 0], vec![70, 1, 328], vec![13, 1, 7], vec![5, "ne", 9], vec![1, 3, 1], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-r75-k71-gs328-ptr-roundtrip", "xfn_n3r75_814", 2, true, vec![0, "xfn_n3r75_814"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![9, "rt_b_cons"], vec![71, 328, 0], vec![70, 1, 328], vec![13, 1, 7], vec![5, "ne", 9], vec![1, 3, 1], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-r75-k72-xadd-ptr-into-slot", "xfn_n3r75_815", 2, true, vec![0, "xfn_n3r75_815"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![9, "rt_b_cons"], vec![4, 2, 8], vec![3, 5, -40, 2], vec![72, 5, -40, 0], vec![2, 1, 5, -40], vec![35, 1, 3], vec![34, 1, 3], vec![1, 3, 1], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-r75-k73-xchg-ptr-into-slot", "xfn_n3r75_816", 2, true, vec![0, "xfn_n3r75_816"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![9, "rt_b_cons"], vec![4, 2, 8], vec![3, 5, -40, 2], vec![73, 5, -40, 0], vec![2, 1, 5, -40], vec![35, 1, 3], vec![34, 1, 3], vec![1, 3, 1], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-r75-k79-movq-ptr-roundtrip", "xfn_n3r75_817", 2, true, vec![0, "xfn_n3r75_817"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![9, "rt_b_cons"], vec![79, 0, 0], vec![80, 1, 0], vec![13, 1, 7], vec![5, "ne", 9], vec![1, 3, 1], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-r75-k92-cvtsi2sd-ptr-cvttsd2si", "xfn_n3r75_818", 2, true, vec![0, "xfn_n3r75_818"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![9, "rt_b_cons"], vec![92, 0, 0], vec![93, 1, 0], vec![13, 1, 7], vec![5, "ne", 9], vec![1, 3, 1], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-r75-b56j-join-cons-andm8", "xfn_n3r75_819", 2, true, vec![0, "xfn_n3r75_819"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![28, 7, 7], vec![5, "e", 76], vec![2, 2, 5, 8], vec![0, 76], vec![9, "rt_b_cons"], vec![1, 1, 0], vec![31, 1, -8], vec![1, 3, 1], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        cons(
            "air-mir-neg-r75-b56d-usercall-revive-cons-andm8",
            vec![
                sym("xa-air-mir-dump"),
                "neg",
                None,
                None,
                vec![
                    vec![
                        "xfn_n3r75_820",
                        2,
                        80,
                        true,
                        vec![
                            vec![0, "xfn_n3r75_820"],
                            vec![18, 5],
                            vec![1, 5, 4],
                            vec![20, 2],
                            vec![18, 3],
                            vec![20, 7],
                            vec![12, 4, 64],
                            vec![9, "xfn_n3r75_callee"],
                            vec![4, 1, 8],
                            vec![4, 7, 8],
                            vec![4, 6, 16],
                            vec![4, 2, 24],
                            vec![9, "rt_b_cons"],
                            vec![1, 1, 0],
                            vec![31, 1, -8],
                            vec![1, 3, 1],
                            vec![9, "rt_b_cons"],
                            vec![0, 9],
                            vec![2, 3, 5, -16],
                            vec![1, 4, 5],
                            vec![19, 5],
                            vec![21]
                        ]
                    ],
                    callee
                ]
            ]
        ),
        xav_amir_neg("air-mir-neg-r75-p2-rmw-nonrc-uninit", "xfn_n3r75_821", 2, true, vec![0, "xfn_n3r75_821"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![135, 2, 5, -48], vec![3, 5, -48, 2], vec![11, 4, 8], vec![12, 4, 8], vec![4, 0, 8], vec![73, 5, -88, 0], vec![1, 1, 0], vec![35, 1, 3], vec![34, 1, 3], vec![1, 3, 1], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-r75-p2b-xadd-nonrc-uninit", "xfn_n3r75_822", 2, true, vec![0, "xfn_n3r75_822"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![135, 2, 5, -48], vec![3, 5, -48, 2], vec![11, 4, 8], vec![12, 4, 8], vec![4, 0, 8], vec![72, 5, -88, 0], vec![1, 1, 0], vec![35, 1, 3], vec![34, 1, 3], vec![1, 3, 1], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-r75-t3-a6-pop-after-reframe", "xfn_n3r75_823", 2, true, vec![0, "xfn_n3r75_823"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![2, 1, 5, 8], vec![3, 5, -88, 1], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![19, 1], vec![12, 4, 8], vec![35, 1, 3], vec![34, 1, 3], vec![1, 3, 1], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-r75-f1-movrr-adr-empty-fpm", "xfn_n3r75_824", 2, true, vec![0, "xfn_n3r75_824"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![2, 1, 5, 8], vec![1, 2, 1], vec![1, 1, 2], vec![35, 1, 3], vec![34, 1, 3], vec![1, 3, 1], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-r75-p3-bsr-retaddr-root", "xfn_n3r75_825", 2, true, vec![0, "xfn_n3r75_825"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![2, 1, 5, 8], vec![189, 2, 1], vec![13, 2, 7], vec![5, "ne", 9], vec![1, 3, 2], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-r75-p3b-bsf-retaddr-root", "xfn_n3r75_826", 2, true, vec![0, "xfn_n3r75_826"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![2, 1, 5, 8], vec![78, 2, 1], vec![13, 2, 7], vec![5, "ne", 9], vec![1, 3, 2], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-r75-p3c-popcnt-retaddr-root", "xfn_n3r75_827", 2, true, vec![0, "xfn_n3r75_827"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![2, 1, 5, 8], vec![139, 2, 1], vec![13, 2, 7], vec![5, "ne", 9], vec![1, 3, 2], vec![9, "rt_b_cons"], vec![0, 9], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21])
    ]
}

/// Positive MIR fixtures for MUST-constant-7 (`nilm`/`nilsm`): unboxed `-O2` loops starting at raw i64 7 (decremented
/// by 1 via `sub r, 1` or `lea d, [r-1]`) must NOT taint the counter as an untagged heap pointer (`aux.untag`).
pub fn xav_air_mir_pos_nilm() -> Vec<Val> {
    vec![
        cons(
            "air-mir-pos-nilm-loop7-spill-sar-string-ref",
            vec![
                sym("xa-air-mir-dump"),
                "pos",
                None,
                None,
                vec![
                    vec![
                        "xfn_nilm_pos_1",
                        1,
                        96,
                        true,
                        vec![
                            vec![0, "xfn_nilm_pos_1"],
                            vec![18, 5],
                            vec![1, 5, 4],
                            vec![20, 1],
                            vec![18, 3],
                            vec![12, 4, 16],
                            vec![1, 3, 2],
                            vec![36, 7, 3],
                            vec![3, 5, -24, 7],
                            vec![142, 5, -32, 7],
                            vec![4, 11, 7],
                            vec![28, 11, 11],
                            vec![5, "s", 75],
                            vec![0, 76],
                            vec![15, 7, "xstr_1"],
                            vec![11, 7, 2],
                            vec![1, 1, 11],
                            vec![34, 1, 2],
                            vec![2, 0, 5, -24],
                            vec![67, 0],
                            vec![34, 0, 3],
                            vec![31, 0, 120],
                            vec![1, 6, 0],
                            vec![9, "rt_b_string_ref"],
                            vec![1, 7, 3],
                            vec![1, 6, 0],
                            vec![9, "rt_str_append2"],
                            vec![2, 1, 5, -32],
                            vec![12, 1, 1],
                            vec![3, 5, -32, 1],
                            vec![1, 3, 0],
                            vec![1, 11, 1],
                            vec![28, 1, 1],
                            vec![5, "ns", 76],
                            vec![0, 75],
                            vec![1, 0, 3],
                            vec![150, 224, 0],
                            vec![2, 3, 5, -16],
                            vec![1, 4, 5],
                            vec![19, 5],
                            vec![21]
                        ]
                    ]
                ]
            ]
        ),
        cons(
            "air-mir-pos-nilm-loop7-reg-lea-sar-string-ref",
            vec![
                sym("xa-air-mir-dump"),
                "pos",
                None,
                None,
                vec![
                    vec![
                        "xfn_nilm_pos_2",
                        0,
                        0,
                        true,
                        vec![
                            vec![0, "xfn_nilm_pos_2"],
                            vec![1, 0, 2],
                            vec![36, 7, 3],
                            vec![4, 6, 7],
                            vec![7, 75],
                            vec![0, 76],
                            vec![14, 2, 6, -1],
                            vec![1, 1, 6],
                            vec![34, 1, 2],
                            vec![1, 11, 7],
                            vec![67, 11],
                            vec![1, 1, 11],
                            vec![34, 1, 3],
                            vec![31, 1, 120],
                            vec![1, 0, 1],
                            vec![1, 6, 2],
                            vec![0, 75],
                            vec![28, 6, 6],
                            vec![5, "ns", 76],
                            vec![15, 7, "xstr_1"],
                            vec![11, 7, 2],
                            vec![1, 6, 0],
                            vec![9, "rt_b_string_ref"],
                            vec![21]
                        ]
                    ]
                ]
            ]
        )
    ]
}

/// Negative MIR fixtures pinning MUST (`fxand`) join soundness for `nilm`/`nilsm` and rejecting constant-7 header loads.
pub fn xav_air_neg_nilm_cases() -> Vec<Val> {
    vec![
        xav_amir_neg("air-mir-neg-nilm-merge-param-and-7", "xfn_nilm_neg_1", 2, true, vec![0, "xfn_nilm_neg_1"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![28, 6, 6], vec![5, "e", 77], vec![4, 7, 7], vec![0, 77], vec![14, 1, 7, -1], vec![34, 1, 3], vec![3, 5, -24, 1], vec![9, "rt_b_cons"], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-nilm-slot-merge-param-and-7", "xfn_nilm_neg_2", 2, true, vec![0, "xfn_nilm_neg_2"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![3, 5, -32, 7], vec![28, 6, 6], vec![5, "e", 78], vec![142, 5, -32, 7], vec![0, 78], vec![2, 0, 5, -32], vec![12, 0, 1], vec![34, 0, 3], vec![3, 5, -24, 0], vec![9, "rt_b_cons"], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21]),
        xav_amir_neg("air-mir-neg-nilm-const7-hdr-launder", "xfn_nilm_neg_3", 2, true, vec![0, "xfn_nilm_neg_3"], vec![18, 5], vec![1, 5, 4], vec![20, 2], vec![18, 3], vec![20, 7], vec![12, 4, 64], vec![4, 0, 7], vec![2, 1, 0, -1], vec![35, 1, 8], vec![12, 1, 8], vec![3, 5, -24, 1], vec![9, "rt_b_cons"], vec![2, 3, 5, -16], vec![1, 4, 5], vec![19, 5], vec![21])
    ]
}

/// Expected rejection reasons for `xav-air-neg-nilm-cases`.
pub fn xav_air_neg_nilm_expected() -> XaiStrPairList {
    vec![
        cons(
            "air-mir-neg-nilm-merge-param-and-7",
            "xfn_nilm_neg_1@14: R1 violation: raw/uninit value live in GC-root slot at call rt_b_cons"
        ),
        cons(
            "air-mir-neg-nilm-slot-merge-param-and-7",
            "xfn_nilm_neg_2@16: R1 violation: raw/uninit value live in GC-root slot at call rt_b_cons"
        ),
        cons(
            "air-mir-neg-nilm-const7-hdr-launder",
            "xfn_nilm_neg_3@12: R1 violation: raw/uninit value live in GC-root slot at call rt_b_cons"
        )
    ]
}

