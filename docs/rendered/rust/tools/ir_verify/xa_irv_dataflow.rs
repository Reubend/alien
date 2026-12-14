// [Alien pure view (rust) | 186 fns, 0 structs | 0 effectful]
fn cons<A, B, A0: Into<A>, B0: Into<B>>(a: A0, b: B0) -> (A, B) { (a.into(), b.into()) }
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

/// Resolve a memory-access base register to its entry_rsp-relative offset (`i64`), `'raw` (unframed rbp or
/// unknown stack offset), or `nil` when the register is not known to be rbp/rsp-derived (R2-03).
pub fn xav_fp_base_ea(base: i64, rsp: i64, framed: bool, fpm: XaiFpMap) -> Val {
    if (base == 4) {
        rsp
    } else if (base == 5) {
        if al_truthy(&(framed)) {
            -8
        } else {
            sym("raw")
        }
    } else if (fpm.len() == 0) {
        None
    } else {
        al_map_get_or(fpm, base, None)
    }
}

/// 16-bit mask of the GPRs holding a frame address: rsp and rbp (this frame's or, unframed, the caller's) always, plus
/// every register `fpm` tracks as rbp/rsp-derived (keys 0..15; keys 16..31 carry catch-record provenance instead).
pub fn xav_fp_mask(fpm: XaiFpMap) -> i64 {
    if al_truthy(&(xav_fpm_bare_p(fpm))) {
        48
    } else {
        xav_fp_mask_loop(fpm, 0, 48)
    }
}

/// Accumulate into `acc` the bit of every register from `r` up to 15 that `fpm` tracks as frame-derived.
pub fn xav_fp_mask_loop(fpm: XaiFpMap, r: i64, acc: i64) -> i64 {
    if (r >= 16) {
        acc
    } else {
        xav_fp_mask_loop(fpm, al_wrap((r + 1)), (if fpm.contains_key(r) { (acc | xav_bitm(r)) } else { acc }))
    }
}

/// Delete a single register `r`'s frame (`r`) and TC (`r+16`) provenance from `fpm` in O(1) without looping.
pub fn xav_fpm_del_reg(fpm: XaiFpMap, r: i64) -> XaiFpMap {
    if al_truthy(&(xav_fpm_bare_p(fpm))) {
        fpm
    } else {
        let f1 = (if fpm.contains_key(r) { map_del(fpm, r) } else { fpm });
        if f1.contains_key(al_wrap((r + 16))) {
            map_del(f1, al_wrap((r + 16)))
        } else {
            f1
        }
    }
}

/// Delete every register whose bit is set in `mask` from `fpm`, both its frame provenance (key r) and its
/// catch-record provenance (key r + 16), terminating as soon as `mask` or `fpm` becomes empty.
pub fn xav_fpm_del_mask_loop(fpm: XaiFpMap, mask: i64, r: i64) -> XaiFpMap {
    if ((mask == 0) || (r >= 16) || (fpm.len() == 0)) {
        fpm
    } else if ((mask & 1) == 0) {
        xav_fpm_del_mask_loop(fpm, (mask >> 1), al_wrap((r + 1)))
    } else {
        let f1 = (if fpm.contains_key(r) { map_del(fpm, r) } else { fpm });
        let f2 = (if f1.contains_key(al_wrap((r + 16))) { map_del(f1, al_wrap((r + 16))) } else { f1 });
        xav_fpm_del_mask_loop(f2, (mask >> 1), al_wrap((r + 1)))
    }
}

/// Clear every GPR in bitmask `mask` (bits 0..15) from the rbp/rsp-derived pointer map `fpm`. When bit 16 (`65536`) is
/// set (vector scratch helpers that return their `rdi` buffer pointer in `rax`), copy `fpm[7]` onto `fpm[0]`.
pub fn xav_fpm_del_mask(fpm: XaiFpMap, mask: i64) -> XaiFpMap {
    if ((mask == 0) || al_truthy(&(xav_fpm_bare_p(fpm)))) {
        fpm
    } else {
        let ret_rdi_fp = (!((mask & 65536) == 0));
        let be = (if al_truthy(&(ret_rdi_fp)) { al_map_get_or(fpm, 7, None) } else { None });
        let f1 = xav_fpm_del_mask_loop(fpm, (mask & 65535), 0);
        if (al_truthy(&(ret_rdi_fp)) && (!be.is_none())) {
            map_put(f1, 0, be)
        } else {
            f1
        }
    }
}

/// Mark every GPR in `mask` from `r` on, rsp and rbp excepted, as a frame address of unknown offset ('raw), dropping
/// any catch-record provenance it carried.
pub fn xav_fpm_taint_mask(fpm: XaiFpMap, mask: i64, r: i64) -> XaiFpMap {
    if (r >= 16) {
        fpm
    } else if (((mask & xav_bitm(r)) == 0) || (r == 4) || (r == 5)) {
        xav_fpm_taint_mask(fpm, mask, al_wrap((r + 1)))
    } else {
        xav_fpm_taint_mask(map_put((if fpm.contains_key(al_wrap((r + 16))) { map_del(fpm, al_wrap((r + 16))) } else { fpm }), r, sym("raw")), mask, al_wrap((r + 1)))
    }
}

/// Thread-context (TC) provenance of register `r` (key r + 16), tracked like its frame provenance (key r): a pair
/// `(kind . off)` for a pointer `off` bytes past a tracked base, 'raw for a TC-derived pointer of unknown base or
/// offset, or nil. Kinds: 'tcb (the TC base, gs:[0]), 'ctop (the innermost catch record, gs:[208]), 'cslot (the free
/// record slot h.catch.enter fills: gs:[208] + 32 or gs:[0] + 8704) and 'cprev (the previous record, `[ctop+0]`).
pub fn xav_fpm_tc_prov(fpm: XaiFpMap, r: i64) -> Val {
    if al_truthy(&(xav_fpm_bare_p(fpm))) {
        None
    } else {
        al_map_get_or(fpm, al_wrap((r + 16)), None)
    }
}

/// Exact catch-record kind of register `r`: the kind of a TC pointer at offset 0 from its base, else nil ('raw and
/// offset pointers included). Only an exact 'cslot base may receive rbp and rsp (xav-amir-escape-allowed-p), and only an
/// exact 'cslot or 'cprev value may become gs:[208] (xav-amir-implicit-mem-err).
pub fn xav_fpm_tc_kind(fpm: XaiFpMap, r: i64) -> Val {
    if al_truthy(&(xav_fpm_bare_p(fpm))) {
        None
    } else {
        let p = al_map_get_or(fpm, al_wrap((r + 16)), None);
        if (pairp(p) && (tail(p) == 0)) {
            head(p)
        } else {
            None
        }
    }
}

/// Canonical TC provenance: an offset that left the bounded range (see xav-fpm-add-off) makes the pointer 'raw (the
/// free catch slot is made canonical by xav-tc-canon-fpm, which needs the state's catch-chain facts).
pub fn xav_tc_canon(p: Val) -> Val {
    if (pairp(p) && (!numberp(tail(p)))) {
        sym("raw")
    } else {
        p
    }
}

/// TC provenance `p` that `lea`/`add`/`sub` computed in state `fpm`, with the free catch-record slot made canonical:
/// `ctop + 32` is the free 'cslot only on a path where the chain is proven non-empty (key 32 'cnonempty, set on the
/// non-zero edge of a gs:[208] test by xav-amir-cnonempty-blk): with gs:[208] == 0 it would be address 0x20, a NULL-page
/// record that the depth check `cmp slot, tcb + 63392; jae` passes, so otherwise it stays a TC pointer of unknown
/// offset; and `tcb + 8704`, the first catch-record slot, is the free 'cslot only while the chain is proven empty (key 32
/// 'cempty, the zero edge, xav-amir-cempty-blk); otherwise it stays a catch-stack pointer that can neither be written
/// through nor become gs:[208].
pub fn xav_tc_canon_fpm(fpm: XaiFpMap, p: Val) -> Val {
    let cf = al_map_get_or(fpm, 32, None);
    if (!pairp(p)) {
        p
    } else if (al_eq(head(p), sym("ctop")) && (tail(p) == 32)) {
        if al_eq(cf, sym("cnonempty")) {
            cons(sym("cslot"), 0)
        } else {
            sym("raw")
        }
    } else if (al_eq(cf, sym("cempty")) && al_eq(head(p), sym("tcb")) && (tail(p) == 8704)) {
        cons(sym("cslot"), 0)
    } else {
        p
    }
}

/// Drop the catch-chain facts of `fpm` where gs:[208] may change (calls, unwinds, gs: stores), since each describes the
/// current chain top or its free slot: the emptiness proof (key 32, 'cempty or 'cnonempty), the fill state of the free
/// record (key 33, xav-amir-cslot-fill-step) and the proof that the free slot lies inside the catch-record stack (key 34
/// 'cbound, xav-amir-cbound-blk). The catch stack of the records this function installed (key 35, xav-amir-cstack-step)
/// is kept: every verified function leaves gs:[208] as it found it.
pub fn xav_fpm_drop_catch_facts(fpm: XaiFpMap) -> XaiFpMap {
    let f1 = (if fpm.contains_key(32) { map_del(fpm, 32) } else { fpm });
    let f2 = (if f1.contains_key(33) { map_del(f1, 33) } else { f1 });
    if f2.contains_key(34) {
        map_del(f2, 34)
    } else {
        f2
    }
}

/// Move TC provenance `p` by the immediate `imm` (`lea`, `add`, `sub`): nil stays nil, and 'raw, an unbounded immediate
/// or an overflowing offset give 'raw, so no arithmetic launders a TC pointer.
pub fn xav_tc_prov_add(p: Val, imm: Val) -> Val {
    if p.is_none() {
        None
    } else if pairp(p) {
        xav_tc_canon(cons(head(p), xav_fpm_add_off(tail(p), imm)))
    } else {
        sym("raw")
    }
}

/// Join two TC provenances (`cmovcc`, CFG merges): equal values survive and any disagreement, a TC pointer on one side
/// only included, widens to 'raw.
pub fn xav_tc_join(a: Val, b: Val) -> Val {
    if (a.is_none() && b.is_none()) {
        None
    } else if (a == b) {
        a
    } else {
        sym("raw")
    }
}

/// True when some GPR of bitmask `mask`, from `r` up, carries TC provenance (keys 16..31 of `fpm`).
pub fn xav_tc_any_p(fpm: XaiFpMap, mask: i64, r: i64) -> bool {
    if ((r >= 16) || ((mask >> (r & 63)) == 0) || al_truthy(&(xav_fpm_bare_p(fpm)))) {
        None
    } else if ((!((mask & xav_bit(r)) == 0)) && fpm.contains_key(al_wrap((r + 16)))) {
        true
    } else {
        xav_tc_any_p(fpm, mask, al_wrap((r + 1)))
    }
}

/// Mark every GPR in `mask` from `r` on, rsp and rbp excepted, as a TC pointer of unknown base and offset ('raw).
pub fn xav_fpm_tc_taint_mask(fpm: XaiFpMap, mask: i64, r: i64) -> XaiFpMap {
    if (r >= 16) {
        fpm
    } else if (((mask & xav_bit(r)) == 0) || (r == 4) || (r == 5)) {
        xav_fpm_tc_taint_mask(fpm, mask, al_wrap((r + 1)))
    } else {
        xav_fpm_tc_taint_mask(map_put(fpm, al_wrap((r + 16)), sym("raw")), mask, al_wrap((r + 1)))
    }
}

/// True when `[off, off+w)` overlaps either catch-record stack: the primary one at `[8704..63392)` that h.catch.enter
/// fills and the overflow records the runtime's closure call barrier places at `[66624..69632)`; both hold prev links
/// (TC pointers) and saved rbp/rsp words.
// local
fn xav_tc_catch_stack_overlap_p(off: i64, w: i64) -> bool {
    let end = al_wrap((off + w));
    (((off < 63392) && (end > 8704)) || ((off < 69632) && (end > 66624)))
}

/// Allowlist of the thread-context bytes a load may read as plain data: `[off, off+w)` lies inside one word that never
/// holds a stack address, a TC pointer or a pointer to runtime memory holding either (docs/internals.md lists the
/// audit of the whole 128 KiB TC block): nursery-start gs:[16] (a GC heap address), nursery-size gs:[32], extra-argc
/// gs:[200], mv-count gs:[216], the GC-scanned value slots mv-roots gs:[232..264), root-stash gs:[65480] and the reader
/// cache gs:[69744..69800), the sandbox mode and fuel gs:[320..336), extra-args gs:[512..8704), arena-base/depth
/// gs:[65488..65504) and the FFI heap pointer and limit gs:[70016..70032). Every other byte (the TC base, the catch
/// chain and both catch-record stacks, the arena stack with its saved rbp and catch-top words, the xa-try / sandbox
/// unwind record, stack limits, JIT root-range pointers, the FFI frame chain, the ACR words at 122880.. and everything
/// outside the block) fails closed: its load is a frame address and a TC pointer of unknown offset.
pub fn xav_tc_clean_p(off: i64, w: i64) -> bool {
    let end = al_wrap((off + w));
    (
        ((off >= 16) && (end <= 24)) ||
        (
            ((off >= 32) && (end <= 40)) ||
            (
                ((off >= 40) && (end <= 48)) ||
                (
                    ((off >= 56) && (end <= 64)) ||
                    (
                        ((off >= 200) && (end <= 208)) ||
                        (
                            ((off >= 216) && (end <= 224)) ||
                            (
                                ((off >= 232) && (end <= 264)) ||
                                (
                                    ((off >= 320) && (end <= 336)) ||
                                    (
                                        ((off >= 512) && (end <= 8704)) ||
                                        (
                                            ((off >= 65480) && (end <= 65504)) ||
                                            (((off >= 69744) && (end <= 69800)) || ((off >= 70016) && (end <= 70032)))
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

/// Taint mask of loading `[disp, disp + w)` through TC provenance `p`: bit 1 when the bytes may hold a TC pointer, bit
/// 2 when they may hold a stack address. Through the TC base both bits are set unless the bytes are plain data
/// (xav-tc-clean-p, the allowlist); through a catch record (ctop/cslot/cprev, 32 bytes) bit 1 marks the prev link and
/// bit 2 the saved rbp/rsp; an unknown base, offset or displacement and bytes outside the record set both; 0 when `p`
/// is nil.
pub fn xav_tc_load_taint(p: Val, disp: Val, w: i64) -> i64 {
    if p.is_none() {
        0
    } else if ((!pairp(p)) ||
        (!numberp(tail(p))) ||
        (!(numberp(disp) && (disp >= -1000000000) && (disp <= 1000000000)))) {
        3
    } else {
        let e = al_wrap((tail(p) + disp));
        let end = al_wrap((e + w));
        if al_eq(head(p), sym("tcb")) {
            if al_truthy(&(xav_tc_clean_p(e, w))) {
                0
            } else {
                3
            }
        } else if ((e < 0) || (end > 32)) {
            3
        } else {
            ((if (e < 8) { 1 } else { 0 }) | (if ((e < 24) && (end > 8)) { 2 } else { 0 }))
        }
    }
}

/// True when loading `[base+disp .. +w)` may read a saved `rbp`/`rsp` word or another stack address through a TC-derived
/// base (xav-tc-load-taint bit 2): the loaded word is then a frame address of unknown offset.
// local
fn xav_fpm_tc_stack_load_p(fpm: XaiFpMap, base: i64, disp: Val, w: i64) -> bool {
    (!((xav_tc_load_taint(xav_fpm_tc_prov(fpm, base), disp, w) & 2) == 0))
}

/// True when loading `[base+disp .. +w)` may read a TC pointer through a TC-derived base (xav-tc-load-taint bit 1).
// local
fn xav_fpm_tc_ptr_load_p(fpm: XaiFpMap, base: i64, disp: Val, w: i64) -> bool {
    (!((xav_tc_load_taint(xav_fpm_tc_prov(fpm, base), disp, w) & 1) == 0))
}

/// Apply the load taint of `[base+disp .. +w)` (xav-tc-load-taint) to destination `d` of `f0`: a stack address makes it
/// a frame address of unknown offset, a TC pointer a TC pointer of unknown offset.
// local
fn xav_fpm_load_dst(f0: XaiFpMap, fpm: XaiFpMap, d: i64, base: i64, disp: Val, w: i64) -> XaiFpMap {
    let tm = xav_tc_load_taint(xav_fpm_tc_prov(fpm, base), disp, w);
    let f1 = (if ((tm & 2) == 0) { f0 } else { map_put(f0, d, sym("raw")) });
    if ((tm & 1) == 0) {
        f1
    } else {
        map_put(f1, al_wrap((d + 16)), sym("raw"))
    }
}

/// TC provenance of a `gs:[off]` load of `w` bytes: the TC base gs:[0] and the catch chain gs:[208] read exactly, nil for
/// plain data (xav-tc-clean-p), and 'raw for every other read (partial or unaligned reads of gs:[0] / gs:[208] included).
pub fn xav_tc_gs_load_prov(off: Val, w: i64) -> Val {
    if (!(numberp(off) && (off >= -1000000000) && (off <= 1000000000))) {
        sym("raw")
    } else if ((off == 0) && (w == 8)) {
        cons(sym("tcb"), 0)
    } else if ((off == 208) && (w == 8)) {
        cons(sym("ctop"), 0)
    } else if al_truthy(&(xav_tc_clean_p(off, w))) {
        None
    } else {
        sym("raw")
    }
}

/// True when a `gs:[off]` load of `w` bytes may read a stack address, so its destination becomes a frame address of
/// unknown offset: every read but the exact TC base, the exact catch chain and plain data (xav-tc-clean-p).
pub fn xav_tc_gs_stack_load_p(off: Val, w: i64) -> bool {
    if (!(numberp(off) && (off >= -1000000000) && (off <= 1000000000))) {
        true
    } else if ((w == 8) && ((off == 0) || (off == 208))) {
        None
    } else {
        (!(al_truthy(&(xav_tc_clean_p(off, w)))))
    }
}

/// Add a bounded integer displacement `imm` to a tracked stack-pointer offset `base-ea`, yielding `'raw` on overflow or unknown base.
pub fn xav_fpm_add_off(base_ea: Val, imm: Val) -> Val {
    if (numberp(base_ea) &&
        numberp(imm) &&
        (base_ea >= -1000000000) &&
        (base_ea <= 1000000000) &&
        (imm >= -1000000000) &&
        (imm <= 1000000000)) {
        al_wrap((base_ea + imm))
    } else {
        sym("raw")
    }
}

/// Advance the frame- and TC-provenance map across one non-call instruction, so no arithmetic launders a frame address
/// or a thread-context pointer. Exact transfers: mov copies both provenances, lea and add/sub of an immediate move both
/// offsets (`ctop + 32`, and `tcb + 8704` on a proven-empty chain, become the free 'cslot: xav-tc-canon-fpm), cmov
/// joins, and lea-sib with a tracked base or index is 'raw. gs:[0] / gs:[208] loads start 'tcb / 'ctop, `[ctop+0]` is
/// 'cprev, and a load that may read a stack address or a TC pointer (xav-tc-load-taint, xav-tc-gs-load-prov) gives a
/// 'raw value of that kind; `lock cmpxchg` (74) keeps a tracked `rax` 'raw since a matching memory word leaves `rax`
/// intact. Any other instruction that reads a tracked GPR as data (xor/sub/or/and/adc/sbb on either operand, imul,
/// shifts, partial moves, conversions, ...) makes every GPR it writes 'raw of the same kind. Zeroing idioms define
/// nothing, and neither do general loads whose base is untracked (docs/internals.md, Test-Coverage Gaps).
pub fn xav_step_fpm_core(ins: Vec<Val>, rsp: i64, framed: bool, fpm: XaiFpMap, rmask: i64, wmask: i64) -> XaiFpMap {
    let op = head(ins);
    match op {
        9 | 59 => {
            fpm
        }
        1 => {
            let d = xav_i1(ins);
            let s = xav_i2(ins);
            if ((d == 4) || (d == 5)) {
                xav_fpm_del_mask(fpm, wmask)
            } else {
                let src = xav_fp_base_ea(s, rsp, framed, fpm);
                let tp = xav_fpm_tc_prov(fpm, s);
                let f0 = xav_fpm_del_reg(fpm, d);
                let f1 = (if src.is_none() { f0 } else { map_put(f0, d, src) });
                if tp.is_none() {
                    f1
                } else {
                    map_put(f1, al_wrap((d + 16)), tp)
                }
            }
        }
        14 => {
            let d = xav_i1(ins);
            let base = xav_i2(ins);
            let disp = xav_i3(ins);
            if ((d == 4) || (d == 5)) {
                xav_fpm_del_mask(fpm, wmask)
            } else {
                let be = xav_fp_base_ea(base, rsp, framed, fpm);
                let tp = xav_tc_canon_fpm(fpm, xav_tc_prov_add(xav_fpm_tc_prov(fpm, base), disp));
                let f0 = xav_fpm_del_reg(fpm, d);
                let f1 = (if be.is_none() { f0 } else { map_put(f0, d, xav_fpm_add_off(be, disp)) });
                if tp.is_none() {
                    f1
                } else {
                    map_put(f1, al_wrap((d + 16)), tp)
                }
            }
        }
        11 | 12 => {
            let d = xav_i1(ins);
            let imm = xav_i2(ins);
            let delta = (if (op == 11) { imm } else { (if (numberp(imm) && (imm >= -1000000000) && (imm <= 1000000000)) { al_wrap((0 - imm)) } else { sym("raw") }) });
            if ((d == 4) || (d == 5)) {
                xav_fpm_del_mask(fpm, wmask)
            } else {
                let tp = xav_tc_canon_fpm(fpm, xav_tc_prov_add(xav_fpm_tc_prov(fpm, d), delta));
                let f0 = xav_fpm_del_reg(fpm, d);
                let f1 = (if fpm.contains_key(d) { map_put(f0, d, xav_fpm_add_off(fpm.get(d), delta)) } else { f0 });
                if tp.is_none() {
                    f1
                } else {
                    map_put(f1, al_wrap((d + 16)), tp)
                }
            }
        }
        76 => {
            let d = xav_i2(ins);
            let s = xav_i3(ins);
            if ((d == 4) || (d == 5)) {
                xav_fpm_del_mask(fpm, wmask)
            } else {
                let da = (if fpm.contains_key(d) { fpm.get(d) } else { None });
                let sa = xav_fp_base_ea(s, rsp, framed, fpm);
                let tp = xav_tc_join(xav_fpm_tc_prov(fpm, d), xav_fpm_tc_prov(fpm, s));
                let f0 = xav_fpm_del_reg(fpm, d);
                let f1 = (if (da.is_none() && sa.is_none()) { f0 } else { (if (da == sa) { map_put(f0, d, da) } else { map_put(f0, d, sym("raw")) }) });
                if tp.is_none() {
                    f1
                } else {
                    map_put(f1, al_wrap((d + 16)), tp)
                }
            }
        }
        148 => {
            let d = xav_i1(ins);
            if ((d == 4) || (d == 5)) {
                xav_fpm_del_mask(fpm, wmask)
            } else {
                let f0 = xav_fpm_del_reg(fpm, d);
                let f1 = if ((!((xav_fp_base_ea(xav_i2(ins), rsp, framed, fpm)).is_none())) ||
                        (!((xav_fp_base_ea(xav_i3(ins), rsp, framed, fpm)).is_none()))) {
                    map_put(f0, d, sym("raw"))
                } else {
                    f0
                };
                if ((!((xav_fpm_tc_prov(fpm, xav_i2(ins))).is_none())) ||
                    (!((xav_fpm_tc_prov(fpm, xav_i3(ins))).is_none()))) {
                    map_put(f1, al_wrap((d + 16)), sym("raw"))
                } else {
                    f1
                }
            }
        }
        70 => {
            let d = xav_i1(ins);
            let off = xav_i2(ins);
            let f0 = xav_fpm_del_reg(fpm, xav_i1(ins));
            if ((d == 4) || (d == 5)) {
                f0
            } else {
                let f1 = (if al_truthy(&(xav_tc_gs_stack_load_p(off, 8))) { map_put(f0, d, sym("raw")) } else { f0 });
                let tp = xav_tc_gs_load_prov(off, 8);
                if tp.is_none() {
                    f1
                } else {
                    map_put(f1, al_wrap((d + 16)), tp)
                }
            }
        }
        2 => {
            let d = xav_i1(ins);
            let base = xav_i2(ins);
            let disp = xav_i3(ins);
            let f0 = xav_fpm_del_reg(fpm, xav_i1(ins));
            if ((d == 4) || (d == 5)) {
                f0
            } else if (al_eq(xav_fpm_tc_kind(fpm, base), sym("ctop")) && (disp == 0)) {
                map_put(f0, al_wrap((d + 16)), cons(sym("cprev"), 0))
            } else {
                xav_fpm_load_dst(f0, fpm, d, base, disp, 8)
            }
        }
        38 | 135 | 143 | 245 => {
            let d = xav_i1(ins);
            let w = {
                match op {
                    38 => {
                        1
                    }
                    143 | 245 => {
                        2
                    }
                    _ => {
                        4
                    }
                }
            };
            let f0 = xav_fpm_del_reg(fpm, xav_i1(ins));
            if ((d == 4) || (d == 5)) {
                f0
            } else {
                xav_fpm_load_dst(f0, fpm, d, xav_i2(ins), xav_i3(ins), w)
            }
        }
        261 => {
            let d = xav_i1(ins);
            let f0 = xav_fpm_del_reg(fpm, xav_i1(ins));
            if ((d == 4) || (d == 5) || (xav_fpm_tc_prov(fpm, xav_i2(ins))).is_none()) {
                f0
            } else {
                map_put(map_put(f0, d, sym("raw")), al_wrap((d + 16)), sym("raw"))
            }
        }
        40 | 42 | 44 | 187 | 120 | 246 | 247 => {
            let d = xav_i1(ins);
            let f0 = xav_fpm_del_reg(fpm, xav_i1(ins));
            if ((d == 4) ||
                (d == 5) ||
                ((xav_fpm_tc_prov(fpm, xav_i2(ins))).is_none() && (xav_fpm_tc_prov(fpm, xav_i3(ins))).is_none())) {
                f0
            } else {
                map_put(map_put(f0, d, sym("raw")), al_wrap((d + 16)), sym("raw"))
            }
        }
        72 | 73 => {
            let d = xav_i3(ins);
            let f0 = xav_fpm_del_reg(fpm, xav_i3(ins));
            if ((d == 4) || (d == 5)) {
                f0
            } else {
                xav_fpm_load_dst(f0, fpm, d, xav_i1(ins), xav_i2(ins), 8)
            }
        }
        74 => {
            let f0 = xav_fpm_del_reg(fpm, 0);
            let tm = xav_tc_load_taint(xav_fpm_tc_prov(fpm, xav_i1(ins)), xav_i2(ins), 8);
            let f1 = (if (fpm.contains_key(0) || (!((tm & 2) == 0))) { map_put(f0, 0, sym("raw")) } else { f0 });
            if (fpm.contains_key(16) || (!((tm & 1) == 0))) {
                map_put(f1, 16, sym("raw"))
            } else {
                f1
            }
        }
        4 | 15 | 16 | 80 | 93 => {
            xav_fpm_del_reg(fpm, xav_i1(ins))
        }
        _ => {
            if (wmask == 0) {
                fpm
            } else {
                let zero_p = (((op == 24) || ((op == 27) || (op == 163))) && (xav_i1(ins) == xav_i2(ins)));
                let f0 = if ((!al_truthy(&(zero_p))) && (!((rmask & xav_fp_mask(fpm)) == 0))) {
                    xav_fpm_taint_mask(fpm, wmask, 0)
                } else {
                    xav_fpm_del_mask(fpm, wmask)
                };
                if ((!al_truthy(&(zero_p))) && al_truthy(&(xav_tc_any_p(fpm, rmask, 0)))) {
                    xav_fpm_tc_taint_mask(f0, wmask, 0)
                } else {
                    f0
                }
            }
        }
    }
}

/// Advance `fpm` across `ins` (xav-step-fpm-core), first forgetting what the catch chain held (xav-fpm-catch-changed)
/// at an instruction that may change gs:[208]: a call, a syscall or a gs: store overlapping it.
pub fn xav_step_fpm(ins: Vec<Val>, rsp: i64, framed: bool, fpm: XaiFpMap, rmask: i64, wmask: i64) -> XaiFpMap {
    let op = head(ins);
    xav_step_fpm_core(ins, rsp, framed, if ((op == 9) ||
            (op == 59) ||
            (op == 53) ||
            (((op == 71) || (op == 150)) &&
                al_truthy(&({
                    let off = nth(1, ins);
                    ((!numberp(off)) || ((off < 216) && (off > 200)))
                })))) {
        xav_fpm_catch_changed(fpm)
    } else {
        fpm
    }, rmask, wmask)
}

/// State `fpm` after gs:[208] may have changed: the proven-empty catch chain marker (key 32) is dropped and a register
/// still holding a pointer relative to the old chain top ('ctop, 'cslot or 'cprev, any offset) becomes a TC pointer of
/// unknown offset, so no stale record pointer proves the chain empty, fills a record or becomes gs:[208] again.
pub fn xav_fpm_catch_changed(fpm: XaiFpMap) -> XaiFpMap {
    let f0 = (if fpm.contains_key(42) { map_del(fpm, 42) } else { fpm });
    if al_truthy(&(xav_fpm_bare_p(f0))) {
        f0
    } else {
        xav_fpm_catch_changed_loop(xav_fpm_drop_catch_facts(f0), 0)
    }
}

/// Turn the catch-record provenance ('ctop, 'cslot, 'cprev) of every register from `r` up to 15 into 'raw.
pub fn xav_fpm_catch_changed_loop(fpm: XaiFpMap, r: i64) -> XaiFpMap {
    if (r >= 16) {
        fpm
    } else {
        let p = al_map_get_or(fpm, al_wrap((r + 16)), None);
        xav_fpm_catch_changed_loop(if (pairp(p) && (!(al_eq(head(p), sym("tcb"))))) {
            map_put(fpm, al_wrap((r + 16)), sym("raw"))
        } else {
            fpm
        }, al_wrap((r + 1)))
    }
}

/// Allocated but unwritten stack bytes of a function (fpm key 40, xav-amir-us-step): an ascending list of disjoint,
/// non-adjacent entry_rsp-relative byte ranges `(lo . hi)`, nil when empty, so equal sets are `equal` lists.
pub fn xav_fpm_us(fpm: XaiFpMap) -> Val {
    if (fpm.len() == 0) {
        None
    } else {
        al_map_get_or(fpm, 40, None)
    }
}

/// `fpm` with its uninitialized stack byte set (key 40) replaced by `u`; the key is absent when `u` is empty.
pub fn xav_fpm_us_put(fpm: XaiFpMap, u: Val) -> XaiFpMap {
    if (!u.is_none()) {
        map_put(fpm, 40, u)
    } else if fpm.contains_key(40) {
        map_del(fpm, 40)
    } else {
        fpm
    }
}

/// True when `fpm` holds at most the unwritten stack byte set (key 40), nursery headroom state (key 41), and must-nonzero
/// GPR bitmask (key 42), which no provenance, label, catch or no-heap-regs rule reads, keeping empty-fpm fast paths exact.
pub fn xav_fpm_bare_p(fpm: XaiFpMap) -> bool {
    let n = fpm.len();
    if (n == 0) {
        true
    } else if (n > 3) {
        None
    } else {
        (n == al_wrap(((if fpm.contains_key(40) { 1 } else { 0 }) + al_wrap(((if fpm.contains_key(41) { 1 } else { 0 }) + (if fpm.contains_key(42) { 1 } else { 0 }))))))
    }
}

/// Must-nonzero GPR bitmask (fpm key 42): bit `r` is 1 when GPR `r` is proven nonzero on every path to this point.
pub fn xav_fpm_nz(fpm: XaiFpMap) -> i64 {
    if (fpm.len() == 0) {
        0
    } else {
        al_map_get_or(fpm, 42, 0)
    }
}

/// `fpm` with its must-nonzero GPR bitmask (key 42) replaced by `nz`; key 42 is omitted when `nz` is 0.
pub fn xav_fpm_nz_put(fpm: XaiFpMap, nz: i64) -> XaiFpMap {
    if (!(nz == 0)) {
        map_put(fpm, 42, nz)
    } else if fpm.contains_key(42) {
        map_del(fpm, 42)
    } else {
        fpm
    }
}

/// Nursery headroom state (fpm key 41): `(list hp-rem alloc-grant rdi-k hp-cand hp-pre)` or nil when all empty.
pub fn xav_fpm_hp(fpm: XaiFpMap) -> Val {
    if (fpm.len() == 0) {
        None
    } else {
        al_map_get_or(fpm, 41, None)
    }
}

/// `fpm` with its nursery headroom state (key 41) replaced by `hp`; key 41 is omitted when empty.
pub fn xav_fpm_hp_put(fpm: XaiFpMap, hp: Val) -> XaiFpMap {
    if (hp.is_none() ||
        ((nth(0, hp) == 0) &&
            (nth(1, hp) == 0) &&
            (nth(2, hp) == 0) &&
            (nth(3, hp) == 0) &&
            (nth(4, hp)).is_none())) {
        if fpm.contains_key(41) {
            map_del(fpm, 41)
        } else {
            fpm
        }
    } else {
        map_put(fpm, 41, hp)
    }
}

/// Look up register `r` in ascending `hp-pre` alist `pre`, returning its non-negative byte delta above `r12` or -1.
// local
fn xav_hp_pre_get(pre: Val, r: i64) -> i64 {
    if pre.is_none() {
        -1
    } else if (head(head(pre)) == r) {
        tail(head(pre))
    } else if (head(head(pre)) > r) {
        -1
    } else {
        xav_hp_pre_get(tail(pre), r)
    }
}

/// Insert or replace `(r . d)` in ascending `hp-pre` alist `pre`.
// local
fn xav_hp_pre_put(pre: Val, r: i64, d: i64, acc: Val) -> Val {
    if pre.is_none() {
        xav_us_revapp(acc, vec![cons(r, d)])
    } else if (head(head(pre)) == r) {
        xav_us_revapp(acc, cons(cons(r, d), tail(pre)))
    } else if (head(head(pre)) > r) {
        xav_us_revapp(acc, cons(cons(r, d), pre))
    } else {
        xav_hp_pre_put(tail(pre), r, d, cons(head(pre), acc))
    }
}

/// Remove every register in `wmask` from ascending `hp-pre` alist `pre`.
// local
fn xav_hp_pre_del_mask(pre: Val, wmask: i64, acc: Val) -> Val {
    if pre.is_none() {
        xav_us_revapp(acc, None)
    } else if (!((wmask & xav_bit(head(head(pre)))) == 0)) {
        xav_hp_pre_del_mask(tail(pre), wmask, acc)
    } else {
        xav_hp_pre_del_mask(tail(pre), wmask, cons(head(pre), acc))
    }
}

/// Intersect two ascending `hp-pre` alists keeping only entries with identical `(reg . delta)`.
// local
fn xav_hp_pre_inter(a: Val, b: Val, acc: Val) -> Val {
    if (a.is_none() || b.is_none()) {
        xav_us_revapp(acc, None)
    } else if (head(head(a)) < head(head(b))) {
        xav_hp_pre_inter(tail(a), b, acc)
    } else if (head(head(a)) > head(head(b))) {
        xav_hp_pre_inter(a, tail(b), acc)
    } else if (tail(head(a)) == tail(head(b))) {
        xav_hp_pre_inter(tail(a), tail(b), cons(head(a), acc))
    } else {
        xav_hp_pre_inter(tail(a), tail(b), acc)
    }
}

/// Monotone CFG join of two nursery headroom states `(hp-rem alloc-grant rdi-k hp-cand hp-pre)`.
pub fn xav_hp_join(a: Val, b: Val) -> Val {
    if (a.is_none() || b.is_none()) {
        None
    } else if (a == b) {
        a
    } else {
        let r1 = nth(0, a);
        let r2 = nth(0, b);
        let g1 = nth(1, a);
        let g2 = nth(1, b);
        let k1 = nth(2, a);
        let k2 = nth(2, b);
        let rem = (if (r1 < r2) { r1 } else { r2 });
        let g = (if (g1 < g2) { g1 } else { g2 });
        let rk = (if (k1 == k2) { k1 } else { 0 });
        let hc = (nth(3, a) & nth(3, b));
        let pre = xav_hp_pre_inter(nth(4, a), nth(4, b), None);
        if ((rem == 0) && (g == 0) && (rk == 0) && (hc == 0) && pre.is_none()) {
            None
        } else {
            vec![rem, g, rk, hc, pre]
        }
    }
}

/// True when an unsaved write to nursery pointer `r12` is aligned, positive, and backed by proven `r13` headroom
/// (`hp-rem` for `add r12, 8k`, `alloc-grant` for `lea r12, [rax + 8k]` after `rt_alloc`, or `hp-cand` for `mov r12, r`).
pub fn xav_amir_hp_r12_ok_p(ins: Vec<Val>, fpm: XaiFpMap, r12b: i64) -> bool {
    let op = head(ins);
    let hp = xav_fpm_hp(fpm);
    let rem = (if hp.is_none() { 0 } else { nth(0, hp) });
    let grant = (if hp.is_none() { 0 } else { nth(1, hp) });
    let hc = (if hp.is_none() { 0 } else { nth(3, hp) });
    if ((op == 11) && (xav_i1(ins) == 12)) {
        let step = xav_i2(ins);
        if al_truthy(&(fixnump(step))) {
            ((step > 0) && (((step & 7) == 0) && (step <= rem)))
        } else {
            None
        }
    } else if ((op == 14) && (xav_i1(ins) == 12)) {
        let base = xav_i2(ins);
        let step = xav_i3(ins);
        if al_truthy(&(fixnump(step))) {
            (
                (step > 0) &&
                (
                    ((step & 7) == 0) &&
                    (((base == 0) && ((grant > 0) && (step <= grant))) || ((base == 12) && (step <= rem)))
                )
            )
        } else {
            None
        }
    } else if ((op == 1) && (xav_i1(ins) == 12)) {
        let src = xav_i2(ins);
        if al_truthy(&(fixnump(src))) {
            (
                (src >= 0) &&
                ((src < 16) && ((!((r12b & xav_bit(src)) == 0)) && (!((hc & xav_bit(src)) == 0))))
            )
        } else {
            None
        }
    } else {
        None
    }
}

/// Step nursery headroom `fpm[41]` across one non-call x86-64 instruction `ins`, reading old state from `fpm` and writing
/// onto `fpm-out` with zero list/map allocations when headroom state is absent or unchanged.
pub fn xav_amir_hp_step(ins: Vec<Val>, op: i64, wmask: i64, r12_borrowed_p: bool, fpm: XaiFpMap, fpm_out: XaiFpMap) -> XaiFpMap {
    if al_truthy(&(r12_borrowed_p)) {
        if (al_eq(fpm_out, fpm) && xav_fpm_hp(fpm).is_none()) {
            fpm_out
        } else {
            xav_fpm_hp_put(fpm_out, None)
        }
    } else {
        let hp = xav_fpm_hp(fpm);
        if (hp.is_none() && (!((op == 4) || (op == 14) || (op == 1)))) {
            if al_eq(fpm_out, fpm) {
                fpm_out
            } else {
                xav_fpm_hp_put(fpm_out, None)
            }
        } else {
            let rem = (if hp.is_none() { 0 } else { nth(0, hp) });
            let grant = (if hp.is_none() { 0 } else { nth(1, hp) });
            let rk = (if hp.is_none() { 0 } else { nth(2, hp) });
            let hc = (if hp.is_none() { 0 } else { nth(3, hp) });
            let pre = (if hp.is_none() { None } else { nth(4, hp) });
            let rk1 = (if ((op == 4) && (xav_i1(ins) == 7)) { {
                let k = xav_i2(ins);
                if (al_truthy(&(fixnump(k))) && (k > 0) && ((k & 7) == 0)) {
                    k
                } else {
                    0
                }
            } } else { (if (!((wmask & 128) == 0)) { 0 } else { rk }) });
            if (!((wmask & 8192) == 0)) {
                if (hp.is_none() && (rk1 == 0) && al_eq(fpm_out, fpm)) {
                    fpm_out
                } else {
                    xav_fpm_hp_put(fpm_out, vec![0, 0, rk1, 0, None])
                }
            } else if (!((wmask & 4096) == 0)) {
                let rem1 = (if ((op == 11) &&
                    (xav_i1(ins) == 12) &&
                    al_truthy(&(fixnump(xav_i2(ins)))) &&
                    (rem >= xav_i2(ins))) { al_wrap((rem - xav_i2(ins))) } else { (if ((op == 14) &&
                    (xav_i1(ins) == 12) &&
                    (xav_i2(ins) == 0) &&
                    al_truthy(&(fixnump(xav_i3(ins)))) &&
                    (grant >= xav_i3(ins))) { al_wrap((grant - xav_i3(ins))) } else { (if ((op == 14) &&
                    (xav_i1(ins) == 12) &&
                    (xav_i2(ins) == 12) &&
                    al_truthy(&(fixnump(xav_i3(ins)))) &&
                    (rem >= xav_i3(ins))) { al_wrap((rem - xav_i3(ins))) } else { 0 }) }) });
                if (hp.is_none() && (rem1 == 0) && (rk1 == 0) && al_eq(fpm_out, fpm)) {
                    fpm_out
                } else {
                    xav_fpm_hp_put(fpm_out, vec![rem1, 0, rk1, 0, None])
                }
            } else {
                let grant1 = (if ((wmask & 1) == 0) { grant } else { 0 });
                let hc1 = (hc & ((wmask ^ 65535) & 65535));
                let pre0 = (if pre.is_none() { None } else { xav_hp_pre_del_mask(pre, wmask, None) });
                let pre1 = (if ((op == 14) &&
                    (!(xav_i1(ins) == 12)) &&
                    al_truthy(&(fixnump(xav_i3(ins)))) &&
                    (xav_i3(ins) > 0) &&
                    ((xav_i3(ins) & 7) == 0)) { {
                    let b = xav_i2(ins);
                    if (b == 12) {
                        xav_hp_pre_put(pre0, xav_i1(ins), xav_i3(ins), None)
                    } else if (xav_hp_pre_get(pre, b) >= 0) {
                        xav_hp_pre_put(pre0, xav_i1(ins), al_wrap((xav_hp_pre_get(pre, b) + xav_i3(ins))), None)
                    } else {
                        pre0
                    }
                } } else { (if ((op == 11) &&
                    (!(xav_i1(ins) == 12)) &&
                    al_truthy(&(fixnump(xav_i2(ins)))) &&
                    (xav_i2(ins) > 0) &&
                    ((xav_i2(ins) & 7) == 0) &&
                    (xav_hp_pre_get(pre, xav_i1(ins)) >= 0)) { xav_hp_pre_put(pre0, xav_i1(ins), al_wrap((xav_hp_pre_get(pre, xav_i1(ins)) + xav_i2(ins))), None) } else { (if ((op == 1) && (!(xav_i1(ins) == 12))) { {
                    let s = xav_i2(ins);
                    if (s == 12) {
                        xav_hp_pre_put(pre0, xav_i1(ins), 0, None)
                    } else if (xav_hp_pre_get(pre, s) >= 0) {
                        xav_hp_pre_put(pre0, xav_i1(ins), xav_hp_pre_get(pre, s), None)
                    } else {
                        pre0
                    }
                } } else { pre0 }) }) });
                if (al_eq(fpm_out, fpm) && (grant1 == grant) && (rk1 == rk) && (hc1 == hc) && al_eq(pre1, pre)) {
                    fpm_out
                } else if ((rem == 0) && (grant1 == 0) && (rk1 == 0) && (hc1 == 0) && pre1.is_none()) {
                    if (hp.is_none() && al_eq(fpm_out, fpm)) {
                        fpm_out
                    } else {
                        xav_fpm_hp_put(fpm_out, None)
                    }
                } else {
                    xav_fpm_hp_put(fpm_out, vec![rem, grant1, rk1, hc1, pre1])
                }
            }
        }
    }
}

/// Step nursery headroom `fpm[41]` across a call to `tgt`: `rt_alloc` grants `alloc-grant = rdi-k` when `0 < rdi-k <= 32768`
/// (requests > 32768 B route to old-gen via `rt_w2s_large_old_p` and leave `r12` unchanged); any other call clears.
pub fn xav_amir_hp_step_call(tgt: Val, fpm_in: XaiFpMap, fpm_out: XaiFpMap) -> XaiFpMap {
    if (tgt == "rt_alloc") {
        let hp = xav_fpm_hp(fpm_in);
        let rk = (if hp.is_none() { 0 } else { nth(2, hp) });
        xav_fpm_hp_put(fpm_out, (if ((rk > 0) && (rk <= 32768)) { vec![0, rk, 0, 0, None] } else { None }))
    } else {
        xav_fpm_hp_put(fpm_out, None)
    }
}

/// Target block, checked register, and headroom byte count `(values blk reg delta)` proven `reg <= r13` by a `cmp` + `jcc`
/// ending block `[s, e)` when `hp-pre` maps `reg -> delta > 0`, else `(values -1 -1 0)`.
pub fn xav_amir_hp_prove_edge(imap: XaiInstVec, s: i64, e: i64, l2b: XaiStrIntMap, fall_blk: i64, fpm: XaiFpMap) -> (i64, i64, i64) {
    let hp = xav_fpm_hp(fpm);
    if (hp.is_none() || (nth(4, hp)).is_none() || (al_wrap((e - s)) < 2)) {
        (-1, -1, 0)
    } else {
        let ins1 = al_at(imap, al_wrap((e - 2)));
        let ins0 = al_at(imap, al_wrap((e - 1)));
        let op1 = head(ins1);
        let op0 = head(ins0);
        if (!((op1 == 22) && ((op0 == 5) || (op0 == 6)))) {
            (-1, -1, 0)
        } else {
            let r1 = xav_i1(ins1);
            let r2 = xav_i2(ins1);
            let cc = xav_i1(ins0);
            let tgt = xav_i2(ins0);
            let tk = xav_lbl_key(tgt);
            let tb = (if l2b.contains_key(tk) { l2b.get(tk) } else { -1 });
            let pre = nth(4, hp);
            if (r2 == 13) {
                let d = xav_hp_pre_get(pre, r1);
                if (d <= 0) {
                    (-1, -1, 0)
                } else if ((cc == "a") && (al_truthy(&(xav_trap_label_p(tgt))) || ((tb >= 0) && (!(tb == fall_blk))))) {
                    (fall_blk, r1, d)
                } else if ((cc == "be") && (tb >= 0) && (!(tb == fall_blk))) {
                    (tb, r1, d)
                } else {
                    (-1, -1, 0)
                }
            } else if (r1 == 13) {
                let d = xav_hp_pre_get(pre, r2);
                if (d <= 0) {
                    (-1, -1, 0)
                } else if ((cc == "b") && (al_truthy(&(xav_trap_label_p(tgt))) || ((tb >= 0) && (!(tb == fall_blk))))) {
                    (fall_blk, r2, d)
                } else if ((cc == "ae") && (tb >= 0) && (!(tb == fall_blk))) {
                    (tb, r2, d)
                } else {
                    (-1, -1, 0)
                }
            } else {
                (-1, -1, 0)
            }
        }
    }
}

/// Lift `hp-rem` and set `hp-cand` bit for `reg` inside `fpm[41]` on edges entering `hp-blk`.
pub fn xav_amir_mark_hp_edges(edges: XaiEdgeList, hp_blk: i64, hp_reg: i64, hp_d: i64, acc: XaiEdgeList) -> XaiEdgeList {
    if edges.is_none() {
        reverse(acc)
    } else {
        let ed = head(edges);
        let st = tail(ed);
        if (!(head(ed) == hp_blk)) {
            xav_amir_mark_hp_edges(tail(edges), hp_blk, hp_reg, hp_d, cons(ed, acc))
        } else {
            let fpm = al_at(st, 10);
            let hp = xav_fpm_hp(fpm);
            let rem = (if hp.is_none() { 0 } else { nth(0, hp) });
            let grant = (if hp.is_none() { 0 } else { nth(1, hp) });
            let rk = (if hp.is_none() { 0 } else { nth(2, hp) });
            let hc = (if hp.is_none() { 0 } else { nth(3, hp) });
            let pre = (if hp.is_none() { None } else { nth(4, hp) });
            let rem1 = (if (hp_d > rem) { hp_d } else { rem });
            let hc1 = (hc | xav_bit(hp_reg));
            let nfpm = xav_fpm_hp_put(fpm, vec![rem1, grant, rk, hc1, pre]);
            let nst = xav_amir_st_cfi_of(
                xav_amir_mk_st(
                    al_at(st, 0),
                    al_at(st, 1),
                    al_at(st, 2),
                    al_at(st, 3),
                    al_at(st, 4),
                    al_at(st, 5),
                    al_at(st, 6),
                    al_at(st, 7),
                    al_at(st, 8),
                    al_at(st, 9),
                    nfpm,
                    al_at(st, 11),
                    al_at(st, 12),
                    al_at(st, 13)
                ),
                st
            );
            xav_amir_mark_hp_edges(tail(edges), hp_blk, hp_reg, hp_d, cons(cons(head(ed), nst), acc))
        }
    }
}

/// The reversed range list `acc` prepended onto `tail`.
// local
fn xav_us_revapp(acc: Val, tail_2: Val) -> Val {
    if acc.is_none() {
        tail_2
    } else {
        xav_us_revapp(tail(acc), cons(head(acc), tail_2))
    }
}

/// Byte range set `u` with `[a, b)` added, overlapping and adjacent ranges coalesced; `acc` holds the kept ranges
/// below `a`, reversed.
pub fn xav_us_add(u: Val, a: i64, b: i64, acc: Val) -> Val {
    if (a >= b) {
        xav_us_revapp(acc, u)
    } else if u.is_none() {
        xav_us_revapp(acc, vec![cons(a, b)])
    } else if (tail(head(u)) < a) {
        xav_us_add(tail(u), a, b, cons(head(u), acc))
    } else if (b < head(head(u))) {
        xav_us_revapp(acc, cons(cons(a, b), u))
    } else {
        xav_us_add(tail(u), (if (head(head(u)) < a) { head(head(u)) } else { a }), (if (tail(head(u)) > b) { tail(head(u)) } else { b }), acc)
    }
}

/// Byte range set `u` with `[a, b)` removed; `acc` holds the kept ranges below `a`, reversed.
pub fn xav_us_sub(u: Val, a: i64, b: i64, acc: Val) -> Val {
    if (u.is_none() || (a >= b)) {
        xav_us_revapp(acc, u)
    } else if (tail(head(u)) <= a) {
        xav_us_sub(tail(u), a, b, cons(head(u), acc))
    } else if (b <= head(head(u))) {
        xav_us_revapp(acc, u)
    } else {
        let lo = head(head(u));
        let hi = tail(head(u));
        let acc1 = (if (lo < a) { cons(cons(lo, a), acc) } else { acc });
        if (b < hi) {
            xav_us_revapp(acc1, cons(cons(b, hi), tail(u)))
        } else {
            xav_us_sub(tail(u), a, b, acc1)
        }
    }
}

/// Byte range set `u` without `[a, b)`, `u` itself (no allocation) when the two do not meet.
pub fn xav_us_cut(u: Val, a: i64, b: i64) -> Val {
    if al_truthy(&(xav_us_hit_p(u, a, b))) {
        xav_us_sub(u, a, b, None)
    } else {
        u
    }
}

/// True when byte range set `u` meets the non-empty byte range `[a, b)`.
pub fn xav_us_hit_p(u: Val, a: i64, b: i64) -> bool {
    (xav_us_first_hit(u, a, b) >= 0)
}

/// Offset from `a` of the first byte of `[a, b)` in byte range set `u`, or -1 when none is.
pub fn xav_us_first_hit(u: Val, a: i64, b: i64) -> i64 {
    if (u.is_none() || (a >= b) || (b <= head(head(u)))) {
        -1
    } else if (a < tail(head(u))) {
        if (head(head(u)) > a) {
            al_wrap((head(head(u)) - a))
        } else {
            0
        }
    } else {
        xav_us_first_hit(tail(u), a, b)
    }
}

/// Byte range set `u` without its bytes below `r`: the bytes an rsp increase to `r` frees.
pub fn xav_us_drop_below(u: Val, r: i64) -> Val {
    if u.is_none() {
        None
    } else if (tail(head(u)) <= r) {
        xav_us_drop_below(tail(u), r)
    } else if (head(head(u)) < r) {
        cons(cons(r, tail(head(u))), tail(u))
    } else {
        u
    }
}

/// Union of byte range sets `u` and `v`, the CFG join of fpm key 40: a byte left unwritten on some path stays so.
pub fn xav_us_union(u: Val, v: Val) -> Val {
    if v.is_none() {
        u
    } else if (u.is_none() || (u == v)) {
        v
    } else {
        xav_us_union_loop(u, v)
    }
}

/// Loop of xav-us-union adding the ranges of `v` one by one.
// local
fn xav_us_union_loop(u: Val, v: Val) -> Val {
    if v.is_none() {
        u
    } else {
        xav_us_union_loop(xav_us_add(u, head(head(v)), tail(head(v)), None), tail(v))
    }
}

/// Update left-side keys of `a` against `b` for CFG `fpm` join, returning `a` pointer-identical when unchanged.
// local
fn xav_fpm_merge_left(ks: XaiIntList, a: XaiFpMap, b: XaiFpMap) -> XaiFpMap {
    if ks.is_none() {
        a
    } else {
        let k = head(ks);
        let va = a.get(k);
        let a1 = (if ((k == 36) || (k == 37) || (k == 39)) { {
            let m = (va | al_map_get_or(b, k, 0));
            if (m == va) {
                a
            } else if (m == 0) {
                map_del(a, k)
            } else {
                map_put(a, k, m)
            }
        } } else { (if (k == 40) { {
            let m = xav_us_union(va, al_map_get_or(b, k, None));
            if (m == va) {
                a
            } else {
                map_put(a, k, m)
            }
        } } else { (if (k == 41) { {
            let m = xav_hp_join(va, al_map_get_or(b, k, None));
            if m.is_none() {
                map_del(a, k)
            } else if (m == va) {
                a
            } else {
                map_put(a, k, m)
            }
        } } else { (if (k == 42) { {
            let m = (va & al_map_get_or(b, 42, 0));
            if (m == va) {
                a
            } else if (m == 0) {
                map_del(a, 42)
            } else {
                map_put(a, 42, m)
            }
        } } else { (if (b.contains_key(k) && (va == b.get(k))) { a } else { (if (k >= 32) { map_del(a, k) } else { (if al_eq(va, sym("raw")) { a } else { map_put(a, k, sym("raw")) }) }) }) }) }) }) });
        xav_fpm_merge_left(tail(ks), a1, b)
    }
}

/// Add right-only keys of `b` (absent from original `orig-a`) into `acc` for CFG `fpm` join.
// local
fn xav_fpm_merge_right(ks: XaiIntList, orig_a: XaiFpMap, b: XaiFpMap, acc: XaiFpMap) -> XaiFpMap {
    if ks.is_none() {
        acc
    } else {
        let k = head(ks);
        if orig_a.contains_key(k) {
            xav_fpm_merge_right(tail(ks), orig_a, b, acc)
        } else {
            let acc1 = (if ((k == 36) || (k == 37) || (k == 39)) { {
                let vb = b.get(k);
                if (vb == 0) {
                    acc
                } else {
                    map_put(acc, k, vb)
                }
            } } else { (if (k == 40) { map_put(acc, k, b.get(k)) } else { (if (k >= 32) { acc } else { map_put(acc, k, sym("raw")) }) }) });
            xav_fpm_merge_right(tail(ks), orig_a, b, acc1)
        }
    }
}

/// Merge two `fp-map` instances monotonically across a CFG join, returning `a` pointer-identical when `a` subsumes `b`.
pub fn xav_fpm_merge(a: XaiFpMap, b: XaiFpMap) -> XaiFpMap {
    if al_eq(a, b) {
        a
    } else if ((a.len() == 0) && (b.len() == 0)) {
        a
    } else if (a.len() == 0) {
        xav_fpm_merge_right(map_keys(b), a, b, a)
    } else if (b.len() == 0) {
        xav_fpm_merge_left(map_keys(a), a, b)
    } else {
        xav_fpm_merge_right(map_keys(b), a, b, xav_fpm_merge_left(map_keys(a), a, b))
    }
}

/// Compare two `fp-map` instances entry-by-entry without generic HAMT NaN scans.
// local
fn xav_fpm_eq_loop(ks: XaiIntList, a: XaiFpMap, b: XaiFpMap) -> bool {
    if ks.is_none() {
        true
    } else if al_truthy(&({
        let k = head(ks);
        if b.contains_key(k) {
            {
                let va = a.get(k);
                let vb = b.get(k);
                (al_eq(va, vb) || (va == vb))
            }
        } else {
            None
        }
    })) {
        xav_fpm_eq_loop(tail(ks), a, b)
    } else {
        None
    }
}

/// Fast pointer-first equality for `fp-map` instances.
pub fn xav_fpm_eq_p(a: XaiFpMap, b: XaiFpMap) -> bool {
    if al_eq(a, b) {
        true
    } else if (!(a.len() == b.len())) {
        None
    } else if (a.len() == 0) {
        true
    } else {
        xav_fpm_eq_loop(map_keys(a), a, b)
    }
}

/// Set a bit in the abstract state's frame/provenance flags word.
pub fn xav_flag_set(flags: i64, bit: i64) -> i64 {
    (flags | bit)
}

/// Clear bit(s) in the frame/provenance flags word (bits 0..12; bits 16.. carry the running-count HI, kept).
pub fn xav_flag_clr(flags: i64, bit: i64) -> i64 {
    (flags & (bit ^ -1))
}

/// Extract the 2-bit value-kind tag (uninit/tagged/raw/any) for a GPR from the packed 32-bit word.
pub fn xav_vk_get(vk: i64, r: i64) -> i64 {
    ((vk >> (al_wrap((r << 1)) & 63)) & 3)
}

/// Update a single GPR's 2-bit value-kind tag inside the packed 32-bit value-kind word.
pub fn xav_vk_set(vk: i64, r: i64, v: i64) -> i64 {
    let sh = al_wrap((r << 1));
    let clr = ((al_wrap((3 << (sh & 63))) ^ 4294967295) & 4294967295);
    ((vk & clr) | al_wrap(((v & 3) << (sh & 63))))
}

/// Lattice total order: tagged(1) < any(3) < uninit(0) < raw(2)
pub fn xav_vk_rank(v: i64) -> i64 {
    match v {
        1 => {
            0
        }
        3 => {
            1
        }
        0 => {
            2
        }
        _ => {
            3
        }
    }
}

/// Join two single-register value kinds using the conservative safety lattice (tagged < any < uninit < raw).
pub fn xav_vk_join1(a: i64, b: i64) -> i64 {
    if (a == b) {
        a
    } else if (xav_vk_rank(a) >= xav_vk_rank(b)) {
        a
    } else {
        b
    }
}

/// Pointwise join of 16 two-bit value kinds. The inverted low bit is the high rank bit;
/// the original high bit is the low rank bit. Select the right lane only when its rank is larger.
pub fn xav_vk_join(v1: i64, v2: i64) -> i64 {
    let diff = (v1 ^ v2);
    let hi_diff = (diff & 1431655765);
    let right_hi_wins = (v1 & hi_diff);
    let right_lo_wins = ((v2 >> 1) & (diff >> 1));
    let right = (right_hi_wins | (right_lo_wins & (1431655765 ^ hi_diff)));
    let lanes = (right | al_wrap((right << 1)));
    (v1 ^ (lanes & diff))
}

/// Return (values gpr-reads gpr-writes xmm-reads xmm-writes) bitmasks for instruction
pub fn xav_inst_rw_masks(ins: Val) -> Val {
    let op = head(ins);
    match op {
        0 | 5 | 6 | 7 | 8 | 20 | 21 | 46 | 47 | 48 | 49 | 50 | 51 | 191 | 267 | 75 | 105 | 186 => {
            (0, 0, 0, 0)
        }
        1 => {
            (xav_bitm(xav_i2(ins)), xav_bitm(xav_i1(ins)), 0, 0)
        }
        2 | 14 | 38 | 135 | 261 => {
            (xav_bitm(xav_i2(ins)), xav_bitm(xav_i1(ins)), 0, 0)
        }
        3 | 39 | 136 => {
            ((xav_bitm(xav_i1(ins)) | xav_bitm(xav_i3(ins))), 0, 0, 0)
        }
        142 => {
            (xav_bitm(xav_i1(ins)), 0, 0, 0)
        }
        4 | 15 | 16 | 70 => {
            (0, xav_bitm(xav_i1(ins)), 0, 0)
        }
        9 => {
            (0, 0, 0, 0)
        }
        10 | 13 => {
            (xav_bitm(xav_i1(ins)), 0, 0, 0)
        }
        11 | 12 | 31 | 32 | 33 | 34 | 35 | 36 | 61 | 62 | 137 | 138 | 207 | 183 | 266 => {
            let b = xav_bitm(xav_i1(ins));
            (b, b, 0, 0)
        }
        17 | 71 => {
            (xav_bitm(xav_i2(ins)), 0, 0, 0)
        }
        18 => {
            (xav_bitm(xav_i1(ins)), 0, 0, 0)
        }
        19 => {
            (0, xav_bitm(xav_i1(ins)), 0, 0)
        }
        22 | 28 | 263 => {
            ((xav_bitm(xav_i1(ins)) | xav_bitm(xav_i2(ins))), 0, 0, 0)
        }
        24 | 27 | 163 => {
            let d = xav_i1(ins);
            let s = xav_i2(ins);
            if (d == s) {
                (0, xav_bitm(d), 0, 0)
            } else {
                ((xav_bitm(d) | xav_bitm(s)), xav_bitm(d), 0, 0)
            }
        }
        23 | 25 | 26 | 29 | 30 | 37 => {
            let d = xav_i1(ins);
            let s = xav_i2(ins);
            ((xav_bitm(d) | xav_bitm(s)), xav_bitm(d), 0, 0)
        }
        40 | 42 | 44 | 187 | 120 | 246 | 247 => {
            ((xav_bitm(xav_i2(ins)) | xav_bitm(xav_i3(ins))), xav_bitm(xav_i1(ins)), 0, 0)
        }
        41 | 43 | 45 | 188 | 190 | 248 => {
            ((xav_bitm(xav_i1(ins)) | (xav_bitm(xav_i2(ins)) | xav_bitm(xav_i3(ins)))), 0, 0, 0)
        }
        52 => {
            (1, 4, 0, 0)
        }
        53 => {
            (1, 2051, 0, 0)
        }
        54 | 55 => {
            (194, 194, 0, 0)
        }
        243 | 244 => {
            (131, 130, 0, 0)
        }
        56 | 69 | 189 => {
            (xav_bitm(xav_i2(ins)), xav_bitm(xav_i1(ins)), 0, 0)
        }
        78 | 139 => {
            ((xav_bitm(xav_i1(ins)) | xav_bitm(xav_i2(ins))), xav_bitm(xav_i1(ins)), 0, 0)
        }
        57 | 58 | 67 => {
            ((xav_bitm(xav_i1(ins)) | 2), xav_bitm(xav_i1(ins)), 0, 0)
        }
        59 | 60 => {
            (xav_bitm(xav_i1(ins)), 0, 0, 0)
        }
        63 | 64 => {
            ((1 | xav_bitm(xav_i1(ins))), 5, 0, 0)
        }
        65 | 66 | 238 => {
            ((5 | xav_bitm(xav_i1(ins))), 5, 0, 0)
        }
        68 => {
            (0, 5, 0, 0)
        }
        72 | 73 => {
            ((xav_bitm(xav_i1(ins)) | xav_bitm(xav_i3(ins))), xav_bitm(xav_i3(ins)), 0, 0)
        }
        74 => {
            ((1 | (xav_bitm(xav_i1(ins)) | xav_bitm(xav_i3(ins)))), 1, 0, 0)
        }
        76 => {
            let d = xav_i2(ins);
            let s = xav_i3(ins);
            ((xav_bitm(d) | xav_bitm(s)), xav_bitm(d), 0, 0)
        }
        77 => {
            (xav_bitm(xav_i2(ins)), xav_bitm(xav_i1(ins)), 0, 0)
        }
        79 | 92 | 259 => {
            (xav_bitm(xav_i2(ins)), 0, 0, xav_bitm(xav_i1(ins)))
        }
        80 | 84 | 93 | 132 | 260 | 271 | 272 => {
            (0, xav_bitm(xav_i1(ins)), xav_bitm(xav_i2(ins)), 0)
        }
        81 | 95 | 97 | 106 | 111 | 114 | 121 | 126 | 127 | 134 => {
            (xav_bitm(xav_i2(ins)), 0, 0, xav_bitm(xav_i1(ins)))
        }
        196 | 197 | 210 => {
            ((xav_bitm(xav_i2(ins)) | xav_bitm(xav_i3(ins))), 0, 0, xav_bitm(xav_i1(ins)))
        }
        211 => {
            ((xav_bitm(xav_i1(ins)) | xav_bitm(xav_i2(ins))), 0, xav_bitm(xav_i3(ins)), 0)
        }
        180 => {
            (0, 0, 0, xav_bitm(xav_i1(ins)))
        }
        82 | 83 | 85 | 86 | 87 | 88 | 89 | 99 | 100 | 101 | 102 | 118 | 119 | 153 | 154 | 156 | 157 | 159 | 160 | 179 | 181 | 184 | 185 | 192 | 193 | 194 | 195 | 198 | 199 | 200 | 201 | 202 | 203 | 204 | 205 | 206 | 208 | 239 | 240 | 241 | 242 => {
            let d = xav_i1(ins);
            let s = xav_i2(ins);
            (0, 0, (xav_bitm(d) | xav_bitm(s)), xav_bitm(d))
        }
        90 | 94 | 116 | 117 | 133 | 152 | 155 | 209 | 262 => {
            (0, 0, xav_bitm(xav_i2(ins)), xav_bitm(xav_i1(ins)))
        }
        158 => {
            let d = xav_i1(ins);
            let s = xav_i2(ins);
            (0, 0, (1 | (xav_bitm(d) | xav_bitm(s))), xav_bitm(d))
        }
        91 => {
            (0, 0, (xav_bitm(xav_i1(ins)) | xav_bitm(xav_i2(ins))), 0)
        }
        96 | 98 | 107 | 115 | 122 | 128 | 151 => {
            (xav_bitm(xav_i1(ins)), 0, xav_bitm(xav_i3(ins)), 0)
        }
        103 => {
            (3, 15, 0, 0)
        }
        104 => {
            (2, 5, 0, 0)
        }
        227 | 228 | 229 => {
            (4, 1, 0, 0)
        }
        230 | 231 | 232 => {
            (5, 0, 0, 0)
        }
        233 => {
            (2, 5, 0, 0)
        }
        234 => {
            (7, 0, 0, 0)
        }
        235 | 236 => {
            (0, xav_bitm(xav_i1(ins)), 0, 0)
        }
        237 => {
            (0, 0, 0, 0)
        }
        108 | 109 | 123 | 124 | 129 | 130 | 131 | 212 | 213 => {
            (0, 0, (xav_bitm(xav_i2(ins)) | xav_bitm(xav_i3(ins))), xav_bitm(xav_i1(ins)))
        }
        110 | 125 | 161 | 162 | 215 | 216 => {
            (0, 0, (xav_bitm(xav_i1(ins)) | (xav_bitm(xav_i2(ins)) | xav_bitm(xav_i3(ins)))), xav_bitm(xav_i1(ins)))
        }
        112 => {
            (0, 0, xav_bitm(xav_i2(ins)), xav_bitm(xav_i1(ins)))
        }
        113 => {
            let d = xav_i1(ins);
            let s1 = xav_i2(ins);
            let s2 = xav_i3(ins);
            if (s1 == s2) {
                (0, 0, 0, xav_bitm(d))
            } else {
                (0, 0, (xav_bitm(s1) | xav_bitm(s2)), xav_bitm(d))
            }
        }
        164 | 165 | 166 | 167 | 173 | 214 | 225 | 226 | 253 | 254 | 255 | 256 | 258 | 265 => {
            (0, 0, xav_bitm(xav_i2(ins)), xav_bitm(xav_i1(ins)))
        }
        168 => {
            let d = xav_i1(ins);
            let s = xav_i2(ins);
            if (d == s) {
                (0, 0, 0, xav_bitm(d))
            } else {
                (0, 0, (xav_bitm(d) | xav_bitm(s)), xav_bitm(d))
            }
        }
        220 => {
            (0, 0, xav_bitm(xav_i1(ins)), xav_bitm(xav_i1(ins)))
        }
        169 | 170 | 217 | 218 | 219 | 221 | 222 | 223 | 224 => {
            let d = xav_i1(ins);
            let s = xav_i2(ins);
            (0, 0, (xav_bitm(d) | xav_bitm(s)), xav_bitm(d))
        }
        171 => {
            (xav_bitm(xav_i2(ins)), 0, 0, xav_bitm(xav_i1(ins)))
        }
        172 | 174 | 249 | 250 | 251 | 252 | 257 | 264 | 268 | 269 | 270 => {
            (0, 0, (xav_bitm(xav_i2(ins)) | xav_bitm(xav_i3(ins))), xav_bitm(xav_i1(ins)))
        }
        175 | 176 => {
            (0, 0, (xav_bitm(xav_i1(ins)) | (xav_bitm(xav_i2(ins)) | xav_bitm(xav_i3(ins)))), xav_bitm(xav_i1(ins)))
        }
        177 => {
            (0, xav_bitm(xav_i1(ins)), 0, 0)
        }
        178 => {
            (xav_bitm(xav_i1(ins)), 0, 0, 0)
        }
        _ => {
            (0, 0, 0, 0)
        }
    }
}

/// Find first set bit index in 16-bit mask (for diagnostic reporting)
pub fn xav_first_bit_loop(mask: i64, i: i64) -> i64 {
    if (i >= 16) {
        -1
    } else if (!((mask & al_wrap((1 << (i & 63)))) == 0)) {
        i
    } else {
        xav_first_bit_loop(mask, al_wrap((i + 1)))
    }
}

/// Return the lowest set bit index in `[i, 32)` of 32-bit mask `mask`, or `-1` (for AArch64 32-register/32-slot masks).
pub fn xav_a64_first_bit(mask: i64, i: i64) -> i64 {
    if (i >= 32) {
        -1
    } else if (!((mask & al_wrap((1 << (i & 63)))) == 0)) {
        i
    } else {
        xav_a64_first_bit(mask, al_wrap((i + 1)))
    }
}

/// Check whether [rbp + off] is inside the GC-scanned local slot window [-8*(nslots+1), -40]
pub fn xav_is_gc_slot_p(framed: bool, nslots: i64, off: i64) -> bool {
    if al_truthy(&(framed)) {
        ((nslots > 3) && ((off <= -40) && (off >= al_wrap((-8 * al_wrap((nslots + 1)))))))
    } else {
        None
    }
}

/// Floor-align signed byte offset to 8-byte slot boundary via two's-complement bitmask
pub fn xav_align_down_8(x: i64) -> i64 {
    (x & -8)
}

/// Taint every 8-byte GC slot in [gc-lo, -40] overlapping half-open byte range [lo, hi), keeping `'clob` and `'adr`.
pub fn xav_taint_gc_loop(slot: i64, end_slot: i64, rslots: XaiRslotsMap) -> XaiRslotsMap {
    if (slot > end_slot) {
        rslots
    } else {
        xav_taint_gc_loop(al_wrap((slot + 8)), end_slot, {
            let tg = xav_rs_get(rslots, slot);
            if (al_eq(tg, sym("clob")) || al_eq(tg, sym("adr"))) {
                rslots
            } else {
                xav_rs_put(rslots, slot, true)
            }
        })
    }
}

/// Taint 8-byte stack slots overlapped by a raw/partial/unaligned store over [lo, hi): fully covered slots become raw (t),
/// while a partially covered 'uninit or 'adr slot keeps its tag so unwritten bytes stay unreadable and address bytes keep
/// provenance, and a call-clobbered dead spill ('clob) always stays 'clob.
pub fn xav_taint_store_loop(slot: i64, end_slot: i64, lo: i64, hi: i64, rslots: XaiRslotsMap) -> XaiRslotsMap {
    if (slot > end_slot) {
        rslots
    } else {
        xav_taint_store_loop(al_wrap((slot + 8)), end_slot, lo, hi, {
            let tag = xav_rs_get(rslots, slot);
            if (al_eq(tag, sym("clob")) ||
                (((slot < lo) || (al_wrap((slot + 8)) > hi)) &&
                    (al_eq(tag, sym("uninit")) || al_eq(tag, sym("adr"))))) {
                rslots
            } else {
                xav_rs_put(rslots, slot, true)
            }
        })
    }
}

/// Clip a stack store span [lo, hi) below the frame header (-32) and apply coverage-aware raw tainting at any depth: a
/// raw store far below the GC window still taints its slot, so a later 8-byte reload of it is raw, never "any".
pub fn xav_taint_store_range(lo: i64, hi: i64, rslots: XaiRslotsMap) -> XaiRslotsMap {
    let ahi = (if (hi < -32) { hi } else { -32 });
    if (lo >= ahi) {
        rslots
    } else {
        xav_taint_store_loop(xav_align_down_8(lo), xav_align_down_8(al_wrap((ahi - 1))), lo, hi, rslots)
    }
}

/// Mark the 8-byte stack slots at rbp offsets from OFF down to END (step 8) 'uninit (unknown contents); `'clob` dead
/// spills and `'adr` address spills always keep their tag across slot reuse, and with KEEP-RAW plain raw slots stay raw.
pub fn xav_uninit_range_loop(off: Val, end: Val, rslots: Val, keep_raw: Val) -> Val {
    if (off < end) {
        rslots
    } else {
        xav_uninit_range_loop(al_wrap((off - 8)), end, {
            let tag = xav_rs_get(rslots, off);
            if (al_eq(tag, sym("clob")) ||
                al_eq(tag, sym("adr")) ||
                (al_truthy(&(keep_raw)) && al_eq(tag, true))) {
                rslots
            } else {
                xav_rs_put(rslots, off, sym("uninit"))
            }
        }, keep_raw)
    }
}

/// Value kind of an 8-byte load from the frame slot at rbp offset ROFF (tracked when 8-aligned and <= TOP): 'nfx is a
/// tagged pointer (1) and a raw tag is raw (2). An 'uninit GC slot of the counted window (GC-P: never written, or not
/// scanned by the last GC) holds garbage, never a root, so it is raw (2); an 'uninit spill slot outside the window keeps
/// "any" (3), as the allocator spills only non-pointer values there (a fixnum may live across a GC call unscanned).
/// Other tracked slots are "any" (3) unless GC-P marks a scanned root (1). Above TOP, the frame header words (GC count
/// word [rbp-8], saved rbp [rbp+0], return address [rbp+8]) are raw machine words (2) and only the caller's stack
/// arguments ([rbp+16] and up) are "any" (3). A misaligned load splices the bytes of two slots: raw (2).
pub fn xav_frame_load_kind(roff: i64, top: i64, rslots: XaiRslotsMap, gc_p: bool) -> i64 {
    if (!((roff & 7) == 0)) {
        2
    } else if (roff > top) {
        if ((roff >= -8) && (roff < 16)) {
            2
        } else {
            3
        }
    } else {
        let rtag = xav_rs_get(rslots, roff);
        if (al_eq(rtag, sym("nfx")) || al_eq(rtag, sym("nfx-nil")) || al_eq(rtag, sym("fx"))) {
            1
        } else if al_eq(rtag, sym("uninit")) {
            if al_truthy(&(gc_p)) {
                2
            } else {
                3
            }
        } else if (!rtag.is_none()) {
            2
        } else if al_truthy(&(gc_p)) {
            1
        } else {
            3
        }
    }
}

/// Running GC slot counts: bits 16.. of the frame flags word hold HI, the largest count any path into this point may
/// have in [rbp-8], while nslots holds the smallest (xav-state-merge keeps both).
pub fn xav_hi(flags: Val) -> Val {
    (flags >> 16)
}

/// Replace HI in a frame flags word.
pub fn xav_hi_set(flags: Val, h: Val) -> Val {
    ((flags & 65535) | al_wrap((h << 16)))
}

/// Access width of a SIB vector move (210 / 211): 32 bytes for the ymm kinds 2 / 3, else 16.
pub fn xav_vsib_width(ins: Vec<Val>) -> i64 {
    let k = nth(6, ins);
    if (al_truthy(&(fixnump(k))) && (k >= 2)) {
        32
    } else {
        16
    }
}

/// Classify memory access via [base+disp] or SIB, returning (values mkind base disp width):
///   mkind: 0=none, 1=int-load, 2=flt-load, 3=int-store8 (mov-mr), 4=partial/atomic-store,
///          5=flt/simd-store, 6=sib-load, 7=sib-store
pub fn xav_mem_access_info(ins: Val) -> Val {
    let op = head(ins);
    match op {
        2 => {
            (1, xav_i2(ins), xav_i3(ins), 8)
        }
        135 | 261 => {
            (1, xav_i2(ins), xav_i3(ins), 4)
        }
        136 => {
            (4, xav_i1(ins), xav_i2(ins), 4)
        }
        38 => {
            (1, xav_i2(ins), xav_i3(ins), 1)
        }
        81 => {
            (2, xav_i2(ins), xav_i3(ins), 16)
        }
        95 => {
            (2, xav_i2(ins), xav_i3(ins), 8)
        }
        97 => {
            (2, xav_i2(ins), xav_i3(ins), 16)
        }
        106 => {
            (2, xav_i2(ins), xav_i3(ins), 32)
        }
        111 => {
            (2, xav_i2(ins), xav_i3(ins), 8)
        }
        114 => {
            (2, xav_i2(ins), xav_i3(ins), 4)
        }
        121 => {
            (2, xav_i2(ins), xav_i3(ins), 32)
        }
        134 => {
            (2, xav_i2(ins), xav_i3(ins), 16)
        }
        171 => {
            (2, xav_i2(ins), xav_i3(ins), 16)
        }
        126 => {
            (2, xav_i2(ins), xav_i3(ins), 4)
        }
        127 => {
            (2, xav_i2(ins), xav_i3(ins), 32)
        }
        3 => {
            (3, xav_i1(ins), xav_i2(ins), 8)
        }
        142 => {
            (3, xav_i1(ins), xav_i2(ins), 8)
        }
        39 => {
            (4, xav_i1(ins), xav_i2(ins), 1)
        }
        72 | 73 | 74 => {
            (4, xav_i1(ins), xav_i2(ins), 8)
        }
        96 => {
            (5, xav_i1(ins), xav_i2(ins), 8)
        }
        98 => {
            (5, xav_i1(ins), xav_i2(ins), 16)
        }
        151 => {
            (5, xav_i1(ins), xav_i2(ins), 16)
        }
        107 => {
            (5, xav_i1(ins), xav_i2(ins), 32)
        }
        115 => {
            (5, xav_i1(ins), xav_i2(ins), 4)
        }
        122 => {
            (5, xav_i1(ins), xav_i2(ins), 32)
        }
        128 => {
            (5, xav_i1(ins), xav_i2(ins), 32)
        }
        40 => {
            (6, xav_i2(ins), 0, 1)
        }
        246 => {
            (6, xav_i2(ins), 0, 2)
        }
        42 | 247 => {
            (6, xav_i2(ins), 0, 4)
        }
        44 => {
            (6, xav_i2(ins), 0, 8)
        }
        187 => {
            (6, xav_i2(ins), 0, 8)
        }
        196 => {
            (6, xav_i2(ins), 0, 8)
        }
        197 => {
            (6, xav_i2(ins), 0, 4)
        }
        210 => {
            (6, xav_i2(ins), 0, xav_vsib_width(ins))
        }
        120 => {
            (6, xav_i2(ins), 0, 4)
        }
        41 => {
            (7, xav_i1(ins), 0, 1)
        }
        43 | 248 => {
            (7, xav_i1(ins), 0, 4)
        }
        45 => {
            (7, xav_i1(ins), 0, 8)
        }
        188 => {
            (7, xav_i1(ins), 0, 8)
        }
        190 => {
            (7, xav_i1(ins), 0, 8)
        }
        211 => {
            (7, xav_i1(ins), 0, xav_vsib_width(ins))
        }
        _ => {
            (0, 0, 0, 0)
        }
    }
}

/// Static .rodata object labels that may be tagged immediately after (15 dst lbl) via (11 dst tag), each only by its
/// own tag and classified by its exact namespace (xav-amir-user-ns-p, never a namespace spelled inside a user function
/// name such as `xclo:foo_xstr_1`). Excludes all defined .text code labels (code-lbls), function entries and the
/// runtime code routines named like static closures (rt_clo_name, rt_clo_name_in_table) so raw code pointers cannot be
/// laundered!
pub fn xav_static_data_tag_p(lbl: Val, tag: i64, code_lbls: XaiStrSet) -> bool {
    if ((!stringp(lbl)) ||
        ((!code_lbls.is_none()) && code_lbls.contains_key(xav_lbl_key(lbl))) ||
        al_truthy(&(xav_amir_user_ns_p(lbl, "xfn_"))) ||
        al_truthy(&(xav_amir_user_ns_p(lbl, "xfn:"))) ||
        (lbl == "rt_clo_name") ||
        (lbl == "rt_clo_name_in_table")) {
        None
    } else {
        match tag {
            2 => {
                al_or(xav_amir_user_ns_p(lbl, "xstr_"), || xav_amir_user_ns_p(lbl, "xbx_db_"))
            }
            4 => {
                al_or(
                    xav_amir_user_ns_p(lbl, "xclo_"),
                    || al_or(xav_amir_user_ns_p(lbl, "xclo:"), || xav_str_starts_with_p(lbl, "rt_clo_"))
                )
            }
            5 => {
                al_or(xav_amir_user_ns_p(lbl, "xbx_df64_"), || xav_amir_user_ns_p(lbl, "xbx_dtv_"))
            }
            _ => {
                None
            }
        }
    }
}

/// Known non-fixnum mov-rrip data labels (symbols, empty string, bigints, quoted constants; not xg_* globals), by exact
/// namespace (xav-amir-user-ns-p), so neither `xfn:foo_xsym_1` nor `alien_foo_xq_1` (code) counts as a value slot.
pub fn xav_rrip_nonfx_lbl_p(lbl: Val) -> Val {
    if stringp(lbl) {
        if (lbl == "rt_val_t") {
            true
        } else {
            if (lbl == "rt_val_empty_str") {
                true
            } else {
                al_or(
                    xav_amir_user_ns_p(lbl, "xsym_"),
                    || al_or(xav_amir_user_ns_p(lbl, "xbig_"), || xav_amir_user_ns_p(lbl, "xq_"))
                )
            }
        }
    } else {
        None
    }
}

/// Runtime helpers known to return non-fixnum tagged pointers (never fixnums)
pub fn xav_rt_nonfx_ret_p(tgt: Val) -> Val {
    (
        stringp(tgt) &&
        (
            (tgt == "rt_b_cons") ||
            (
                (tgt == "rt_alloc_clo") ||
                (
                    (tgt == "rt_make_clo") ||
                    (
                        (tgt == "rt_b_vec") ||
                        (
                            (tgt == "rt_b_cat") ||
                            (
                                (tgt == "rt_b_str") ||
                                ((tgt == "rt_b_list") || ((tgt == "rt_b_map") || (tgt == "rt_b_f64_box")))
                            )
                        )
                    )
                )
            )
        )
    )
}

/// Update reg-vkind, raw-slots, and non-fixnum mask (nfx) for a non-call instruction.
/// raw (2) is STICKY through arithmetic/bitwise/shift/lea/mul ops so raw cannot be laundered to any (3)!
/// Non-fixnum tagged values (nil=7, heap/static pointers) are tracked in nfx so tag-forging ALU ops yield raw (2)!
pub fn xav_update_vkind(ins: Vec<Val>, prev_ins: Val, prev_vk: i64, prev_nfx: i64, rsp: i64, framed: bool, nslots: i64, vk: i64, rslots: XaiRslotsMap, r10_alloc: bool, nfx: i64, code_lbls: XaiStrSet, fpm: XaiFpMap) -> Val {
    let op = head(ins);
    match op {
        38 | 40 | 42 | 56 | 69 | 78 | 189 | 80 | 84 | 93 | 120 | 132 | 135 | 137 | 138 | 207 | 139 | 177 | 183 | 235 | 236 | 245 | 246 | 247 | 260 | 261 | 266 | 271 | 272 => {
            let d = xav_i1(ins);
            (xav_vk_set(vk, d, 2), rslots, xav_nfx_clr(nfx, d))
        }
        53 => {
            (xav_vk_set(xav_vk_set(xav_vk_set(vk, 0, 2), 1, 2), 11, 2), rslots, xav_nfx_clr(xav_nfx_clr(xav_nfx_clr(nfx, 0), 1), 11))
        }
        227 | 228 | 229 => {
            (xav_vk_set(vk, 0, 2), rslots, xav_nfx_clr(nfx, 0))
        }
        35 | 36 => {
            let dst = xav_i1(ins);
            let cnt = xav_i2(ins);
            let is_pow2_mod = (
                (op == 35) &&
                (
                    (!prev_ins.is_none()) &&
                    (
                        (head(prev_ins) == 34) &&
                        (
                            (xav_i1(prev_ins) == dst) &&
                            (
                                (xav_i2(prev_ins) == cnt) &&
                                ((xav_vk_get(prev_vk, dst) == 1) && (!(al_truthy(&(xav_nfx_p(prev_nfx, dst))))))
                            )
                        )
                    )
                )
            );
            if (cnt == 0) {
                (vk, rslots, nfx)
            } else if al_truthy(&(is_pow2_mod)) {
                (xav_vk_set(vk, dst, 1), rslots, xav_nfx_clr(nfx, dst))
            } else {
                (xav_vk_set(vk, dst, 2), rslots, xav_nfx_clr(nfx, dst))
            }
        }
        58 | 67 => {
            let d = xav_i1(ins);
            (xav_vk_set(vk, d, 2), rslots, xav_nfx_clr(nfx, d))
        }
        34 => {
            let dst = xav_i1(ins);
            let cnt = (xav_i2(ins) & 63);
            let cur = xav_vk_get(vk, dst);
            let k = (if (cnt == 0) { cur } else { (if (cnt >= 3) { 1 } else { (if ((cur == 2) || al_truthy(&(xav_nfx_p(nfx, dst)))) { 2 } else { (if (cur == 1) { 1 } else { 3 }) }) }) });
            let nnfx = (if (cnt == 0) { nfx } else { xav_nfx_clr(nfx, dst) });
            (xav_vk_set(vk, dst, k), rslots, nnfx)
        }
        52 => {
            (xav_vk_set(vk, 2, 2), rslots, xav_nfx_clr(nfx, 2))
        }
        65 | 66 | 68 | 233 | 238 => {
            (xav_vk_set(xav_vk_set(vk, 0, 2), 2, 2), rslots, xav_nfx_clr(xav_nfx_clr(nfx, 0), 2))
        }
        77 => {
            let dst = xav_i1(ins);
            let src = xav_i2(ins);
            let imm = xav_i3(ins);
            let sk = xav_vk_get(vk, src);
            let k = (if ((imm & 7) == 0) { 1 } else { (if ((sk == 2) || al_truthy(&(xav_nfx_p(nfx, src)))) { 2 } else { (if (sk == 1) { 1 } else { 3 }) }) });
            (xav_vk_set(vk, dst, k), rslots, xav_nfx_clr(nfx, dst))
        }
        4 => {
            let dst = xav_i1(ins);
            let imm = xav_i2(ins);
            let is_nil = (imm == 7);
            let k = (if (al_truthy(&(is_nil)) || (al_mod(imm, 8) == 0)) { 1 } else { 2 });
            (xav_vk_set(vk, dst, k), rslots, xav_nfx_put(nfx, dst, is_nil))
        }
        16 => {
            let dst = xav_i1(ins);
            let lbl = xav_i2(ins);
            (xav_vk_set(vk, dst, 1), rslots, xav_nfx_put(nfx, dst, xav_rrip_nonfx_lbl_p(lbl)))
        }
        15 => {
            let dst = xav_i1(ins);
            (xav_vk_set(vk, dst, 2), rslots, xav_nfx_clr(nfx, dst))
        }
        14 => {
            let dst = xav_i1(ins);
            let base = xav_i2(ins);
            let disp = xav_i3(ins);
            let lo = (disp & 7);
            let bk = xav_vk_get(vk, base);
            let bnfx = xav_nfx_p(nfx, base);
            let is_static_tag = if (!prev_ins.is_none()) {
                if (head(prev_ins) == 15) {
                    if (xav_i1(prev_ins) == base) {
                        xav_static_data_tag_p(xav_i2(prev_ins), disp, code_lbls)
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            };
            let is_ptr_tag = if al_truthy(&(is_static_tag)) {
                is_static_tag
            } else {
                if ((base == 12) && numberp(disp) && (disp >= 1) && (disp <= 6)) {
                    true
                } else {
                    if (base == 10) {
                        if numberp(disp) {
                            (if (disp >= 1) { (if (disp <= 6) { r10_alloc } else { None }) } else { None })
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                }
            };
            let k = (if al_truthy(&(is_ptr_tag)) { 1 } else { (if ((base == 12) && (lo == 0)) { 2 } else { (if (bk == 2) { 2 } else { (if (!(lo == 0)) { 2 } else { (if (al_truthy(&(bnfx)) && (!(disp == 0))) { 2 } else { (if (bk == 1) { 1 } else { 3 }) }) }) }) }) });
            let dnfx = if al_truthy(&(is_ptr_tag)) {
                is_ptr_tag
            } else {
                (if al_truthy(&(bnfx)) { ((disp == 0) && (!(k == 2))) } else { None })
            };
            (xav_vk_set(vk, dst, k), rslots, xav_nfx_put(nfx, dst, dnfx))
        }
        1 => {
            let d = xav_i1(ins);
            let s = xav_i2(ins);
            (xav_vk_set(vk, d, xav_vk_get(vk, s)), rslots, xav_nfx_put(nfx, d, xav_nfx_p(nfx, s)))
        }
        2 => {
            let dst = xav_i1(ins);
            let base = xav_i2(ins);
            let off = xav_i3(ins);
            let be = xav_fp_base_ea(base, rsp, framed, fpm);
            if al_eq(be, sym("raw")) {
                (xav_vk_set(vk, dst, 2), rslots, xav_nfx_clr(nfx, dst))
            } else if (al_truthy(&(framed)) && numberp(be)) {
                let roff = al_wrap((al_wrap((be + off)) + 8));
                (xav_vk_set(vk, dst, xav_frame_load_kind(roff, -40, rslots, xav_is_gc_slot_p(framed, nslots, roff))), rslots, xav_nfx_put(
                    nfx,
                    dst,
                    if ((roff & 7) == 0) {
                        {
                            let rt = xav_rs_get(rslots, roff);
                            (al_eq(rt, sym("nfx")) || al_eq(rt, sym("nfx-nil")))
                        }
                    } else {
                        None
                    }
                ))
            } else if numberp(be) {
                (xav_vk_set(vk, dst, 2), rslots, xav_nfx_clr(nfx, dst))
            } else {
                (xav_vk_set(vk, dst, 3), rslots, xav_nfx_clr(nfx, dst))
            }
        }
        _ => {
            xav_update_vkind_mem(ins, prev_ins, prev_vk, prev_nfx, rsp, framed, nslots, vk, rslots, r10_alloc, nfx, code_lbls, fpm)
        }
    }
}

/// Continues xav-update-vkind for stores (mov-mr, mov-mi64, partial, lock RMW, float/SIMD) and immediate/register ALU ops.
// local
fn xav_update_vkind_mem(ins: Vec<Val>, prev_ins: Val, prev_vk: i64, prev_nfx: i64, rsp: i64, framed: bool, nslots: i64, vk: i64, rslots: XaiRslotsMap, r10_alloc: bool, nfx: i64, code_lbls: XaiStrSet, fpm: XaiFpMap) -> Val {
    let op = head(ins);
    match op {
        3 => {
            let base = nth(1, ins);
            let off = nth(2, ins);
            let src = nth(3, ins);
            let be = xav_fp_base_ea(base, rsp, framed, fpm);
            if (al_truthy(&(framed)) && numberp(be)) {
                let roff = al_wrap((al_wrap((be + off)) + 8));
                if (((roff & 7) == 0) && (roff <= -40)) {
                    let sk = xav_vk_get(vk, src);
                    if ((sk == 2) || (sk == 0)) {
                        (vk, xav_rs_put(rslots, roff, true), nfx)
                    } else if al_truthy(&(xav_nfx_p(nfx, src))) {
                        (vk, xav_rs_put(rslots, roff, sym("nfx")), nfx)
                    } else {
                        (vk, xav_rs_del(rslots, roff), nfx)
                    }
                } else {
                    (vk, xav_taint_store_range(roff, al_wrap((roff + 8)), rslots), nfx)
                }
            } else {
                (vk, rslots, nfx)
            }
        }
        142 => {
            let base = nth(1, ins);
            let off = nth(2, ins);
            let imm = nth(3, ins);
            let be = xav_fp_base_ea(base, rsp, framed, fpm);
            if (al_truthy(&(framed)) && numberp(be)) {
                let roff = al_wrap((al_wrap((be + off)) + 8));
                if (((roff & 7) == 0) && (roff <= -40)) {
                    (vk, (if (imm == 7) { xav_rs_put(rslots, roff, sym("nfx")) } else { (if ((imm & 7) == 0) { xav_rs_del(rslots, roff) } else { xav_rs_put(rslots, roff, true) }) }), nfx)
                } else {
                    (vk, xav_taint_store_range(roff, al_wrap((roff + 8)), rslots), nfx)
                }
            } else {
                (vk, rslots, nfx)
            }
        }
        39 | 136 => {
            let base = nth(1, ins);
            let off = nth(2, ins);
            let width = (if (op == 136) { 4 } else { 1 });
            let be = xav_fp_base_ea(base, rsp, framed, fpm);
            if (al_truthy(&(framed)) && numberp(be)) {
                let roff = al_wrap((al_wrap((be + off)) + 8));
                (vk, xav_taint_store_range(roff, al_wrap((roff + width)), rslots), nfx)
            } else {
                (vk, rslots, nfx)
            }
        }
        72 | 73 | 74 => {
            let base = nth(1, ins);
            let off = nth(2, ins);
            let d = (if (op == 74) { 0 } else { nth(3, ins) });
            let be = xav_fp_base_ea(base, rsp, framed, fpm);
            let fp = (if al_truthy(&(framed)) { numberp(be) } else { None });
            let roff = (if al_truthy(&(fp)) { al_wrap((al_wrap((be + off)) + 8)) } else { 0 });
            let lk = (if al_eq(be, sym("raw")) { 2 } else { (if al_truthy(&(fp)) { xav_frame_load_kind(roff, -40, rslots, xav_is_gc_slot_p(framed, nslots, roff)) } else { (if numberp(be) { 2 } else { 3 }) }) });
            let dk = (if (op == 74) { xav_vk_join1(lk, xav_vk_get(vk, 0)) } else { lk });
            let ln = if al_truthy(&(fp)) {
                if ((roff & 7) == 0) {
                    {
                        let rt = xav_rs_get(rslots, roff);
                        (al_eq(rt, sym("nfx")) || al_eq(rt, sym("nfx-nil")))
                    }
                } else {
                    None
                }
            } else {
                None
            };
            let dnfx = (if (op == 74) { (if al_truthy(&(ln)) { ln } else { xav_nfx_p(nfx, 0) }) } else { ln });
            let nrslots = if al_truthy(&(fp)) {
                xav_taint_store_range(roff, al_wrap((roff + 8)), rslots)
            } else {
                rslots
            };
            (xav_vk_set(vk, d, dk), nrslots, xav_nfx_put(nfx, d, dnfx))
        }
        96 | 98 | 107 | 115 | 122 | 128 | 151 => {
            let base = nth(1, ins);
            let off = nth(2, ins);
            let width = {
                match op {
                    115 => {
                        4
                    }
                    96 => {
                        8
                    }
                    98 | 151 => {
                        16
                    }
                    _ => {
                        32
                    }
                }
            };
            let be = xav_fp_base_ea(base, rsp, framed, fpm);
            if (al_truthy(&(framed)) && numberp(be)) {
                let roff = al_wrap((al_wrap((be + off)) + 8));
                (vk, xav_taint_store_range(roff, al_wrap((roff + width)), rslots), nfx)
            } else {
                (vk, rslots, nfx)
            }
        }
        11 | 12 | 32 | 33 => {
            let dst = nth(1, ins);
            let imm = nth(2, ins);
            let cur = xav_vk_get(vk, dst);
            let dnfx = xav_nfx_p(nfx, dst);
            let is_static_tag = if (op == 11) {
                if (!prev_ins.is_none()) {
                    if (head(prev_ins) == 15) {
                        if (nth(1, prev_ins) == dst) {
                            xav_static_data_tag_p(nth(2, prev_ins), imm, code_lbls)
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
            let is_alloc_tag = if (op == 11) {
                if (dst == 10) {
                    (if al_truthy(&(r10_alloc)) { ((imm >= 1) && (imm <= 6)) } else { None })
                } else {
                    None
                }
            } else {
                None
            };
            let k = (if (al_truthy(&(is_static_tag)) || al_truthy(&(is_alloc_tag))) { 1 } else { (if (cur == 2) { 2 } else { (if (!((imm & 7) == 0)) { 2 } else { (if (al_truthy(&(dnfx)) && (!(imm == 0))) { 2 } else { cur }) }) }) });
            let nnfx = (if (al_truthy(&(is_static_tag)) || al_truthy(&(is_alloc_tag))) { xav_nfx_set(nfx, dst) } else { (if (al_truthy(&(dnfx)) && (imm == 0) && (!(k == 2))) { nfx } else { xav_nfx_clr(nfx, dst) }) });
            (xav_vk_set(vk, dst, k), rslots, nnfx)
        }
        31 => {
            let dst = nth(1, ins);
            let imm = nth(2, ins);
            let k = (if ((imm & 7) == 0) { 1 } else { 2 });
            (xav_vk_set(vk, dst, k), rslots, xav_nfx_clr(nfx, dst))
        }
        24 | 27 => {
            let d = nth(1, ins);
            let s = nth(2, ins);
            if (d == s) {
                (xav_vk_set(vk, d, 1), rslots, xav_nfx_clr(nfx, d))
            } else {
                let dk = xav_vk_get(vk, d);
                let sk = xav_vk_get(vk, s);
                (xav_vk_set(vk, d, (if ((dk == 2) || (sk == 2) || al_truthy(&(xav_nfx_p(nfx, d))) || al_truthy(&(xav_nfx_p(nfx, s)))) { 2 } else { (if ((dk == 1) && (sk == 1)) { 1 } else { 3 }) })), rslots, xav_nfx_clr(nfx, d))
            }
        }
        163 => {
            let d = nth(1, ins);
            (xav_vk_set(vk, d, (if (d == nth(2, ins)) { 1 } else { 2 })), rslots, xav_nfx_clr(nfx, d))
        }
        23 | 25 | 26 => {
            let d = nth(1, ins);
            let s = nth(2, ins);
            let dk = xav_vk_get(vk, d);
            let sk = xav_vk_get(vk, s);
            (xav_vk_set(vk, d, (if ((dk == 2) || (sk == 2) || al_truthy(&(xav_nfx_p(nfx, d))) || al_truthy(&(xav_nfx_p(nfx, s)))) { 2 } else { (if ((dk == 1) && (sk == 1)) { 1 } else { 3 }) })), rslots, xav_nfx_clr(nfx, d))
        }
        29 | 30 => {
            let d = nth(1, ins);
            (xav_vk_set(vk, d, 2), rslots, xav_nfx_clr(nfx, d))
        }
        _ => {
            xav_update_vkind_alu(ins, prev_ins, prev_vk, prev_nfx, rsp, framed, nslots, vk, rslots, r10_alloc, nfx, code_lbls, fpm)
        }
    }
}

/// Finishes xav-update-vkind for imul-rr, neg/not, SIB lea, pop, gs: loads, cmov, mul and cpuid/xgetbv; others keep state.
// local
fn xav_update_vkind_alu(ins: Vec<Val>, prev_ins: Val, prev_vk: i64, prev_nfx: i64, rsp: i64, framed: bool, nslots: i64, vk: i64, rslots: XaiRslotsMap, r10_alloc: bool, nfx: i64, code_lbls: XaiStrSet, fpm: XaiFpMap) -> Val {
    let op = head(ins);
    match op {
        37 => {
            let d = nth(1, ins);
            let s = nth(2, ins);
            let dk = xav_vk_get(vk, d);
            let sk = xav_vk_get(vk, s);
            let is_fx_mul = if (!prev_ins.is_none()) {
                if (head(prev_ins) == 36) {
                    if (nth(2, prev_ins) == 3) {
                        al_or(
                            if (nth(1, prev_ins) == d) {
                                {
                                    let pk = xav_vk_get(prev_vk, d);
                                    (
                                        ((pk == 1) || (pk == 3)) &&
                                        (
                                            (!(al_truthy(&(xav_nfx_p(prev_nfx, d))))) &&
                                            (((sk == 1) || (sk == 3)) && (!(al_truthy(&(xav_nfx_p(nfx, s))))))
                                        )
                                    )
                                }
                            } else {
                                None
                            },
                            || if (nth(1, prev_ins) == s) {
                                {
                                    let pk = xav_vk_get(prev_vk, s);
                                    (
                                        ((pk == 1) || (pk == 3)) &&
                                        (
                                            (!(al_truthy(&(xav_nfx_p(prev_nfx, s))))) &&
                                            (((dk == 1) || (dk == 3)) && (!(al_truthy(&(xav_nfx_p(nfx, d))))))
                                        )
                                    )
                                }
                            } else {
                                None
                            }
                        )
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            };
            (xav_vk_set(vk, d, (if al_truthy(&(is_fx_mul)) { 1 } else { (if al_truthy(&(xav_imm_mov_p(prev_ins, s, d))) { xav_imul_imm_kind(nth(2, prev_ins)) } else { (if al_truthy(&(xav_imm_mov_p(prev_ins, d, s))) { xav_imul_imm_kind(nth(2, prev_ins)) } else { (if ((dk == 2) || (sk == 2) || al_truthy(&(xav_nfx_p(nfx, d))) || al_truthy(&(xav_nfx_p(nfx, s)))) { 2 } else { (if ((dk == 1) && (sk == 1)) { 1 } else { 3 }) }) }) }) })), rslots, xav_nfx_clr(nfx, d))
        }
        57 | 61 => {
            let d = nth(1, ins);
            let dk = xav_vk_get(vk, d);
            let k = (if ((dk == 2) || al_truthy(&(xav_nfx_p(nfx, d)))) { 2 } else { (if (dk == 1) { 1 } else { 3 }) });
            (xav_vk_set(vk, d, k), rslots, xav_nfx_clr(nfx, d))
        }
        62 => {
            let d = nth(1, ins);
            (xav_vk_set(vk, d, 2), rslots, xav_nfx_clr(nfx, d))
        }
        44 | 187 => {
            let d = nth(1, ins);
            let be = xav_fp_base_ea(nth(2, ins), rsp, framed, fpm);
            (xav_vk_set(vk, d, (if (!be.is_none()) { 2 } else { 3 })), rslots, xav_nfx_clr(nfx, d))
        }
        19 => {
            let d = nth(1, ins);
            (xav_vk_set(vk, d, (if ((d == 5) || (!al_truthy(&(framed)))) { 2 } else { 3 })), rslots, xav_nfx_clr(nfx, d))
        }
        70 => {
            let dst = nth(1, ins);
            let off = nth(2, ins);
            (xav_vk_set(vk, dst, (if (!al_truthy(&(xav_tc_value_off_p(off)))) { 2 } else { (if ((off >= 232) && (off <= 256)) { 1 } else { 3 }) })), rslots, xav_nfx_clr(nfx, dst))
        }
        76 => {
            let d = nth(2, ins);
            let s = nth(3, ins);
            (xav_vk_set(vk, d, xav_vk_join1(xav_vk_get(vk, d), xav_vk_get(vk, s))), rslots, xav_nfx_put(nfx, d, al_or(xav_nfx_p(nfx, d), || xav_nfx_p(nfx, s))))
        }
        54 | 55 => {
            (xav_vk_set(xav_vk_set(xav_vk_set(vk, 1, 2), 6, 2), 7, 2), rslots, xav_nfx_clr(xav_nfx_clr(xav_nfx_clr(nfx, 1), 6), 7))
        }
        243 | 244 => {
            (xav_vk_set(xav_vk_set(vk, 1, 2), 7, 2), rslots, xav_nfx_clr(xav_nfx_clr(nfx, 1), 7))
        }
        63 | 64 => {
            let r = nth(1, ins);
            let k = if ((xav_vk_get(vk, 0) == 2) ||
                    (xav_vk_get(vk, r) == 2) ||
                    al_truthy(&(xav_nfx_p(nfx, 0))) ||
                    al_truthy(&(xav_nfx_p(nfx, r)))) {
                2
            } else {
                3
            };
            (xav_vk_set(xav_vk_set(vk, 0, k), 2, 2), rslots, xav_nfx_clr(xav_nfx_clr(nfx, 0), 2))
        }
        104 => {
            (xav_vk_set(xav_vk_set(vk, 0, 2), 2, 2), rslots, xav_nfx_clr(xav_nfx_clr(nfx, 0), 2))
        }
        103 => {
            (xav_vk_set(xav_vk_set(xav_vk_set(xav_vk_set(vk, 0, 2), 1, 2), 2, 2), 3, 2), rslots, (nfx & (15 ^ -1)))
        }
        _ => {
            (vk, rslots, nfx)
        }
    }
}

/// True when the previous instruction loaded the integer constant multiplier into register r (`mov r, imm`) and the
/// other imul operand is a different register, so `imul` multiplies by a known immediate like imul-rri (77).
pub fn xav_imm_mov_p(prev_ins: Val, r: i64, other: i64) -> bool {
    (
        (!prev_ins.is_none()) &&
        (
            (head(prev_ins) == 4) &&
            ((nth(1, prev_ins) == r) && ((!(r == other)) && numberp(nth(2, prev_ins))))
        )
    )
}

/// Value kind of an integer-constant product (`mov r, imm; imul`): imm % 8 == 0 always produces low 3 bits == 0
/// (valid tagged fixnum; `mod` handles 64-bit BigInts without crashing). An odd immediate can forge tags on any
/// non-fixnum operand (including tagged heap pointers and 'any' values), so it stays raw (2) unless AIR MIR's
/// `aux.fx` already proved the other operand is a fixnum.
pub fn xav_imul_imm_kind(imm: Val) -> i64 {
    if (al_mod(imm, 8) == 0) {
        1
    } else {
        2
    }
}

/// Return a conservative 16-bit superset of all GPRs written by `ins`, failing closed (65535) on calls or unknown ops.
pub fn xav_gpr_write_superset(ins: Vec<Val>) -> i64 {
    let op = head(ins);
    match op {
        9 | 59 => {
            65535
        }
        18 | 20 => {
            16
        }
        19 => {
            (xav_bitm(xav_i1(ins)) | 16)
        }
        0 | 3 | 5 | 6 | 7 | 8 | 10 | 13 | 17 | 21 | 22 | 28 | 39 | 41 | 43 | 45 | 188 | 190 | 248 | 46 | 47 | 48 | 49 | 50 | 51 | 191 | 267 | 60 | 71 | 75 | 79 | 81 | 82 | 83 | 85 | 86 | 87 | 88 | 89 | 90 | 91 | 92 | 94 | 95 | 96 | 97 | 98 | 99 | 100 | 101 | 102 | 105 | 106 | 107 | 108 | 109 | 110 | 111 | 112 | 113 | 114 | 115 | 116 | 117 | 118 | 119 | 121 | 122 | 123 | 124 | 125 | 126 | 127 | 128 | 129 | 130 | 131 | 133 | 134 | 136 | 142 | 144 | 150 | 151 | 152 | 153 | 154 | 155 | 156 | 157 | 158 | 159 | 160 | 161 | 162 | 164 | 165 | 166 | 167 | 168 | 169 | 170 | 171 | 172 | 173 | 174 | 175 | 176 | 178 | 179 | 180 | 181 | 184 | 185 | 186 | 192 | 193 | 194 | 195 | 196 | 197 | 198 | 199 | 200 | 201 | 202 | 203 | 204 | 205 | 206 | 208 | 209 | 210 | 211 | 212 | 213 | 214 | 215 | 216 | 217 | 218 | 219 | 220 | 221 | 222 | 223 | 224 | 225 | 226 | 230 | 231 | 232 | 234 | 237 | 239 | 240 | 241 | 242 | 249 | 250 | 251 | 252 | 253 | 254 | 255 | 256 | 257 | 258 | 259 | 262 | 263 | 264 | 265 | 268 | 269 | 270 => {
            0
        }
        _ => {
            let (_r, wm, _xr, _xw) = xav_amir_rw_masks(ins);
            if (wm == 0) {
                65535
            } else {
                wm
            }
        }
    }
}

/// Assign fresh distinct value IDs to every GPR bit set in `wmask`, returning `(values new-vids new-nid)`.
pub fn xav_vid_kill_mask(vids: XaiIntIntMap, wmask: i64, r: i64, nid: i64) -> Val {
    if ((wmask == 0) || (r >= 16)) {
        (vids, nid)
    } else if ((wmask & 1) == 0) {
        xav_vid_kill_mask(vids, (wmask >> 1), al_wrap((r + 1)), nid)
    } else {
        xav_vid_kill_mask(map_put(vids, r, nid), (wmask >> 1), al_wrap((r + 1)), al_wrap((nid + 1)))
    }
}

/// Forward-simulate intra-block register copy equivalence over `[idx, limit)` where equal IDs guarantee bit-identical 64-bit GPR contents.
pub fn xav_vid_sim_loop(imap: XaiInstVec, idx: i64, limit: i64, vids: XaiIntIntMap, nid: i64) -> XaiIntIntMap {
    if (idx >= limit) {
        vids
    } else {
        let ins = al_at(imap, idx);
        let op = head(ins);
        if (op == 1) {
            let d = xav_i1(ins);
            let s = xav_i2(ins);
            xav_vid_sim_loop(imap, al_wrap((idx + 1)), limit, (if (d == s) { vids } else { map_put(vids, d, al_map_get_or(vids, s, s)) }), nid)
        } else if (vids.len() == 0) {
            xav_vid_sim_loop(imap, al_wrap((idx + 1)), limit, vids, nid)
        } else {
            let wm = xav_gpr_write_superset(ins);
            if (wm == 0) {
                xav_vid_sim_loop(imap, al_wrap((idx + 1)), limit, vids, nid)
            } else if (wm == 65535) {
                xav_vid_sim_loop(imap, al_wrap((idx + 1)), limit, HashMap::new(), 16)
            } else {
                let (v2, nid2) = xav_vid_kill_mask(vids, wm, 0, nid);
                xav_vid_sim_loop(imap, al_wrap((idx + 1)), limit, v2, nid2)
            }
        }
    }
}

/// Collect the 16-bit mask of all GPRs whose simulated value ID equals `v1` or `v2`.
pub fn xav_vid_match_mask_loop(vids: XaiIntIntMap, v1: i64, v2: i64, r: i64, acc: i64) -> i64 {
    if (r >= 16) {
        acc
    } else {
        let vr = al_map_get_or(vids, r, r);
        xav_vid_match_mask_loop(vids, v1, v2, al_wrap((r + 1)), (if ((vr == v1) || (vr == v2)) { (acc | xav_bit(r)) } else { acc }))
    }
}

/// Copy-equivalence partitions: a list of 16 class representatives (the lowest-numbered GPR holding the same 64-bit
/// value), so `(0 1 ... 15)` means no two registers are known equal.
pub fn xav_eq_identity() -> Vec<Val> {
    vec![0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15]
}

/// Seed vid map for a partition (each register mapped to its representative, singletons left implicit); nil is identity.
pub fn xav_eq_to_vids(eq0: Val, r: i64, m: XaiIntIntMap) -> XaiIntIntMap {
    if (!pairp(eq0)) {
        m
    } else if (head(eq0) == r) {
        xav_eq_to_vids(tail(eq0), al_wrap((r + 1)), m)
    } else {
        xav_eq_to_vids(tail(eq0), al_wrap((r + 1)), map_put(m, r, head(eq0)))
    }
}

/// Canonical partition of a simulated vid map: each register maps to the lowest register sharing its vid (`first`
/// remembers the first register seen per vid), in one pass.
pub fn xav_eq_canon(vids: XaiIntIntMap, r: i64, first: XaiIntIntMap, acc: Vec<Val>) -> Vec<Val> {
    if (r >= 16) {
        reverse(acc)
    } else {
        let id = al_map_get_or(vids, r, r);
        let f = first.get(id);
        if f.is_none() {
            xav_eq_canon(vids, al_wrap((r + 1)), map_put(first, id, r), cons(r, acc))
        } else {
            xav_eq_canon(vids, al_wrap((r + 1)), first, cons(f, acc))
        }
    }
}

/// One-pass meet of two partitions keyed by the representative pair `16 * a + b`: registers stay equal only when equal
/// in both.
pub fn xav_eq_meet_loop(a: Vec<Val>, b: Vec<Val>, r: i64, first: XaiIntIntMap, acc: Vec<Val>) -> Vec<Val> {
    if (a.is_none() || b.is_none()) {
        reverse(acc)
    } else {
        let k = al_wrap((al_wrap((head(a) * 16)) + head(b)));
        let f = first.get(k);
        if f.is_none() {
            xav_eq_meet_loop(tail(a), tail(b), al_wrap((r + 1)), map_put(first, k, r), cons(r, acc))
        } else {
            xav_eq_meet_loop(tail(a), tail(b), al_wrap((r + 1)), first, cons(f, acc))
        }
    }
}

/// Meet (intersection) of two copy partitions at a CFG join.
pub fn xav_eq_meet(a: Vec<Val>, b: Vec<Val>) -> Vec<Val> {
    if (a == b) {
        a
    } else {
        xav_eq_meet_loop(a, b, 0, HashMap::new(), None)
    }
}

/// Fixnum-test implications: an alist of `(f . enc)` sorted by `f`, where `enc < 16` means `f != 0` proves `w = enc` a
/// fixnum (`setcc/movzx` idiom) and `enc >= 16` means `f == 0` proves `w = enc - 16` a fixnum (`(1 f w) (31 f 7)` idiom).
pub fn xav_impl_kill(impl_: Vec<Val>, wm: i64, acc: Vec<Val>) -> Vec<Val> {
    if impl_.is_none() {
        reverse(acc)
    } else if ((!((wm & xav_bit(head(head(impl_)))) == 0)) ||
        (!((wm & xav_bit((tail(head(impl_)) & 15))) == 0))) {
        xav_impl_kill(tail(impl_), wm, acc)
    } else {
        xav_impl_kill(tail(impl_), wm, cons(head(impl_), acc))
    }
}

/// Insert implication `(f . w)` into a sorted alist that holds no entry for `f`.
pub fn xav_impl_add(impl_: Vec<Val>, f: i64, w: i64, acc: Vec<Val>) -> Vec<Val> {
    if (impl_.is_none() || (head(head(impl_)) > f)) {
        xav_append_fast(reverse(acc), cons(cons(f, w), impl_))
    } else {
        xav_impl_add(tail(impl_), f, w, cons(head(impl_), acc))
    }
}

/// Witness register an implication alist records for flag `f`, or -1.
pub fn xav_impl_get(impl_: Vec<Val>, f: i64) -> i64 {
    if impl_.is_none() {
        -1
    } else if (head(head(impl_)) == f) {
        tail(head(impl_))
    } else {
        xav_impl_get(tail(impl_), f)
    }
}

/// Meet of sorted implication alists at a CFG join: keep the entries both paths carry.
pub fn xav_impl_meet(a: Vec<Val>, b: Vec<Val>, acc: Vec<Val>) -> Vec<Val> {
    if (a.is_none() || b.is_none()) {
        reverse(acc)
    } else if (head(head(a)) < head(head(b))) {
        xav_impl_meet(tail(a), b, acc)
    } else if (head(head(a)) > head(head(b))) {
        xav_impl_meet(a, tail(b), acc)
    } else if (tail(head(a)) == tail(head(b))) {
        xav_impl_meet(tail(a), tail(b), cons(head(a), acc))
    } else {
        xav_impl_meet(tail(a), tail(b), acc)
    }
}

/// Witness `w` when the `(141 f)` at `idx` completes `(1 t w) (31 t 7) (140 "e" f) (141 f)` inside the block range that
/// starts at `lo` (so f = 1 exactly when `w & 7 == 0`), else -1. `w` must survive the test (w != t, w != f).
pub fn xav_impl_idiom_w(imap: XaiInstVec, lo: i64, idx: i64, f: i64) -> i64 {
    if (al_wrap((idx - 3)) < lo) {
        -1
    } else {
        let i1 = al_at(imap, al_wrap((idx - 1)));
        let i2 = al_at(imap, al_wrap((idx - 2)));
        let i3 = al_at(imap, al_wrap((idx - 3)));
        if ((head(i1) == 140) &&
            (nth(1, i1) == "e") &&
            (nth(2, i1) == f) &&
            (head(i2) == 31) &&
            (nth(2, i2) == 7) &&
            (head(i3) == 1) &&
            (nth(1, i3) == nth(1, i2)) &&
            numberp(nth(2, i3)) &&
            (!(nth(2, i3) == nth(1, i2))) &&
            (!(nth(2, i3) == f))) {
            nth(2, i3)
        } else {
            -1
        }
    }
}

/// Encoded zero-polarity witness `w + 16` when `(31 f 7)` at `idx` immediately follows `(1 f w)` (`w != f`) inside `[lo, ...)`,
/// meaning `f == (w & 7)` so `f == 0` proves `w` is a fixnum; returns -1 otherwise.
// local
fn xav_impl_tag7_w(imap: XaiInstVec, lo: i64, idx: i64, f: i64) -> i64 {
    if (idx <= lo) {
        -1
    } else {
        let i1 = al_at(imap, al_wrap((idx - 1)));
        if ((head(i1) == 1) &&
            (xav_i1(i1) == f) &&
            al_truthy(&(fixnump(xav_i2(i1)))) &&
            (xav_i2(i1) >= 0) &&
            (xav_i2(i1) < 16) &&
            (!(xav_i2(i1) == f))) {
            al_wrap((xav_i2(i1) + 16))
        } else {
            -1
        }
    }
}

/// True when x86-64 MIR opcode `op` never writes to stack or heap memory (fail-closed allowlist for must frame-slot equality).
// local
fn xav_slot_eq_pure_op_p(op: i64) -> bool {
    match op {
        0 | 1 | 2 | 4 | 5 | 6 | 7 | 8 | 10 | 11 | 12 | 13 | 14 | 15 | 16 | 21 | 22 | 23 | 24 | 25 | 26 | 27 | 28 | 263 | 266 | 29 | 31 | 32 | 33 | 34 | 35 | 36 | 37 | 38 | 40 | 42 | 44 | 50 | 51 | 52 | 56 | 57 | 58 | 60 | 61 | 62 | 63 | 64 | 65 | 66 | 67 | 68 | 69 | 70 | 71 | 75 | 76 | 77 | 78 | 79 | 80 | 81 | 82 | 83 | 84 | 85 | 86 | 87 | 88 | 89 | 90 | 91 | 92 | 93 | 94 | 95 | 97 | 99 | 100 | 101 | 102 | 114 | 116 | 117 | 118 | 119 | 120 | 135 | 139 | 140 | 141 | 143 | 145 | 148 | 150 | 152 | 153 | 154 | 155 | 156 | 157 | 163 | 168 | 169 | 170 | 179 | 180 | 181 | 183 | 184 | 185 | 186 | 187 | 189 | 191 | 267 | 192 | 193 | 195 | 196 | 197 | 199 | 200 | 201 | 202 | 203 | 204 | 205 | 206 | 210 | 212 | 213 | 214 | 215 | 216 | 225 | 226 | 238 | 239 | 240 | 241 | 242 | 245 | 246 | 247 | 249 | 250 | 251 | 252 | 253 | 254 | 255 | 256 | 257 | 258 | 259 | 260 | 261 | 262 | 264 | 265 | 268 | 269 | 270 | 271 | 272 => {
            true
        }
        _ => {
            None
        }
    }
}

/// Clear GPR bitmask `wm` from every tracked rbp-slot equality in `slots`, resetting to empty if rbp (bit 5) is written.
// local
fn xav_slot_eq_kill_mask(slots: XaiIntIntMap, wm: i64) -> XaiIntIntMap {
    if (slots.len() == 0) {
        slots
    } else if (!((wm & 32) == 0)) {
        HashMap::new()
    } else {
        let keep = ((wm ^ 65535) & 65535);
        al_map_fold((|acc: XaiIntIntMap, k: i64, rm: i64| -> XaiIntIntMap {
            let nrm = (rm & keep);
            if (nrm == rm) {
                acc
            } else if (nrm == 0) {
                map_del(acc, k)
            } else {
                map_put(acc, k, nrm)
            }
        }), slots, slots)
    }
}

/// Update tracked rbp-slot equalities across `mov d, s` (resetting if `d` is rbp).
// local
fn xav_slot_eq_copy(slots: XaiIntIntMap, d: i64, s: i64) -> XaiIntIntMap {
    if (d == 5) {
        HashMap::new()
    } else if ((d == s) || (slots.len() == 0)) {
        slots
    } else {
        let db = xav_bitm(d);
        let sb = xav_bitm(s);
        let ndb = ((xav_bitm(d) ^ 65535) & 65535);
        al_map_fold((|acc: XaiIntIntMap, k: i64, rm: i64| -> XaiIntIntMap {
            let nrm = (if (!((rm & sb) == 0)) { (rm | db) } else { (rm & ndb) });
            if (nrm == rm) {
                acc
            } else if (nrm == 0) {
                map_del(acc, k)
            } else {
                map_put(acc, k, nrm)
            }
        }), slots, slots)
    }
}

/// Advance tracked rbp-slot equalities across one instruction `ins` with pre-step copy `vids` (fail-closed on any store
/// other than an exact aligned `[rbp+disp]` qword store or any non-pure opcode).
// local
fn xav_slot_eq_step(ins: Vec<Val>, vids: XaiIntIntMap, slots: XaiIntIntMap) -> XaiIntIntMap {
    let op = head(ins);
    if (op == 1) {
        xav_slot_eq_copy(slots, xav_i1(ins), xav_i2(ins))
    } else if (op == 3) {
        let b = xav_i1(ins);
        let disp = xav_i2(ins);
        let r = xav_i3(ins);
        if ((b == 5) &&
            numberp(disp) &&
            (disp <= -16) &&
            ((disp & 7) == 0) &&
            al_truthy(&(fixnump(r))) &&
            (r >= 0) &&
            (r < 16) &&
            (!(r == 4)) &&
            (!(r == 5))) {
            let vr = al_map_get_or(vids, r, r);
            let rm = (xav_vid_match_mask_loop(vids, vr, vr, 0, 0) & 65487);
            if (rm == 0) {
                map_del(slots, disp)
            } else {
                map_put(slots, disp, rm)
            }
        } else {
            HashMap::new()
        }
    } else if (op == 2) {
        let d = xav_i1(ins);
        let b = xav_i2(ins);
        let disp = xav_i3(ins);
        if (d == 5) {
            HashMap::new()
        } else {
            let s1 = xav_slot_eq_kill_mask(slots, xav_bitm(d));
            if ((b == 5) &&
                numberp(disp) &&
                (disp <= -16) &&
                ((disp & 7) == 0) &&
                al_truthy(&(fixnump(d))) &&
                (d >= 0) &&
                (d < 16) &&
                (!(d == 4))) {
                map_put(s1, disp, (al_map_get_or(s1, disp, 0) | xav_bitm(d)))
            } else {
                s1
            }
        }
    } else if (op == 142) {
        let b = xav_i1(ins);
        let disp = xav_i2(ins);
        if ((b == 5) && numberp(disp) && (disp <= -16) && ((disp & 7) == 0)) {
            map_del(slots, disp)
        } else if ((b == 5) && (disp == -8)) {
            slots
        } else {
            HashMap::new()
        }
    } else if al_truthy(&(xav_slot_eq_pure_op_p(op))) {
        let wm = xav_gpr_write_superset(ins);
        if (wm == 0) {
            slots
        } else if (wm == 65535) {
            HashMap::new()
        } else {
            xav_slot_eq_kill_mask(slots, wm)
        }
    } else {
        HashMap::new()
    }
}

/// Meet (intersection) of two rbp-slot equality maps at a CFG join.
// local
fn xav_slot_eq_meet(a: XaiIntIntMap, b: XaiIntIntMap) -> XaiIntIntMap {
    if ((a.len() == 0) || (b.len() == 0)) {
        HashMap::new()
    } else if al_eq(a, b) {
        a
    } else {
        al_map_fold((|acc: XaiIntIntMap, k: i64, rm: i64| -> XaiIntIntMap {
            let nrm = (rm & al_map_get_or(b, k, 0));
            if (nrm == 0) {
                acc
            } else {
                map_put(acc, k, nrm)
            }
        }), HashMap::new(), a)
    }
}

/// Collect rbp slot offsets in `slots` whose equal-GPR bitmask intersects `mask`.
pub fn xav_slot_eq_match_list(slots: XaiIntIntMap, mask: i64) -> XaiIntList {
    if ((mask == 0) || (slots.len() == 0)) {
        None
    } else {
        al_map_fold((|acc: XaiIntList, k: i64, rm: i64| -> XaiIntList {
            if ((rm & mask) == 0) {
                acc
            } else {
                cons(k, acc)
            }
        }), None, slots)
    }
}

/// Forward-simulate copy vids, implications, and rbp-slot equalities together over `[idx, limit)` of the block range
/// starting at `lo` (copies as in xav-vid-sim-loop; every write, by the fail-closed xav-gpr-write-superset, kills the
/// implications it touches before a completed fixnum test adds one), returning `(values vids impl slots)`.
pub fn xav_eqi_sim_loop(imap: XaiInstVec, lo: i64, idx: i64, limit: i64, vids: XaiIntIntMap, nid: i64, impl_: Vec<Val>, slots: XaiIntIntMap) -> Val {
    if (idx >= limit) {
        (vids, impl_, slots)
    } else {
        let ins = al_at(imap, idx);
        let op = head(ins);
        let slots2 = xav_slot_eq_step(ins, vids, slots);
        if (op == 1) {
            let d = xav_i1(ins);
            let s = xav_i2(ins);
            xav_eqi_sim_loop(imap, lo, al_wrap((idx + 1)), limit, (if (d == s) { vids } else { map_put(vids, d, al_map_get_or(vids, s, s)) }), nid, (if impl_.is_none() { impl_ } else { xav_impl_kill(impl_, xav_bitm(d), None) }), slots2)
        } else if ((vids.len() == 0) &&
            impl_.is_none() &&
            (!(op == 141)) &&
            (!((op == 31) && (xav_i2(ins) == 7)))) {
            xav_eqi_sim_loop(imap, lo, al_wrap((idx + 1)), limit, vids, nid, None, slots2)
        } else {
            let wm = xav_gpr_write_superset(ins);
            if (wm == 0) {
                xav_eqi_sim_loop(imap, lo, al_wrap((idx + 1)), limit, vids, nid, impl_, slots2)
            } else if (wm == 65535) {
                xav_eqi_sim_loop(imap, lo, al_wrap((idx + 1)), limit, HashMap::new(), 16, None, slots2)
            } else {
                let (v2, nid2) = (if (vids.len() == 0) { (vids, nid) } else { xav_vid_kill_mask(vids, wm, 0, nid) });
                let k = (if impl_.is_none() { impl_ } else { xav_impl_kill(impl_, wm, None) });
                let w = (if ((op == 141) && numberp(xav_i1(ins))) { xav_impl_idiom_w(imap, lo, idx, xav_i1(ins)) } else { (if ((op == 31) && (xav_i2(ins) == 7) && numberp(xav_i1(ins))) { xav_impl_tag7_w(imap, lo, idx, xav_i1(ins)) } else { -1 }) });
                xav_eqi_sim_loop(imap, lo, al_wrap((idx + 1)), limit, v2, nid2, (if (w < 0) { k } else { xav_impl_add(k, xav_i1(ins), w, None) }), slots2)
            }
        }
    }
}

/// Forward-simulate `(vids, slots)` over `[s, limit)` from block-entry `(eq0, slots0)` for closure-guard matching.
pub fn xav_slot_eq_sim(imap: XaiInstVec, s: i64, limit: i64, eq0: Val, slots0: XaiIntIntMap) -> Val {
    let (vids, _impl, slots) = xav_eqi_sim_loop(imap, s, s, limit, xav_eq_to_vids(eq0, 0, HashMap::new()), 16, None, slots0);
    (vids, slots)
}

/// Entry facts of the must pre-pass: the identity copy partition, no implications, and no rbp-slot equalities.
pub fn xav_eqi_identity() -> Vec<Val> {
    vec![xav_eq_identity(), None, HashMap::new()]
}

/// Meet of pre-pass facts `(partition impl slots)` at a CFG join.
pub fn xav_eqi_meet(a: Vec<Val>, b: Vec<Val>) -> Vec<Val> {
    if (a == b) {
        a
    } else {
        vec![
            xav_eq_meet(nth(0, a), nth(0, b)),
            xav_impl_meet(nth(1, a), nth(1, b), None),
            xav_slot_eq_meet(nth(2, a), nth(2, b))
        ]
    }
}

/// Exit facts of block `[s, e)` entered with pre-pass facts `st`.
pub fn xav_eqi_transfer(imap: XaiInstVec, s: i64, e: i64, st: Vec<Val>) -> Vec<Val> {
    let (vids, impl_, slots) = xav_eqi_sim_loop(imap, s, s, e, xav_eq_to_vids(nth(0, st), 0, HashMap::new()), 16, nth(1, st), nth(2, st));
    vec![
        if (vids.len() == 0) {
            xav_eq_identity()
        } else {
            xav_eq_canon(vids, 0, HashMap::new(), None)
        },
        impl_,
        slots
    ]
}

/// Edge on which the flag tested by a block-ending `(28 f f) (5|6 cc tgt)` proves a witness register a fixnum according
/// to `impl0` (nonzero polarity `enc < 16` or zero polarity `enc >= 16`); returns `(values blk mask)` or `(values -1 0)`.
pub fn xav_impl_guard_edge(imap: XaiInstVec, s: i64, e: i64, l2b: XaiStrIntMap, fall_blk: i64, impl0: Val) -> Val {
    let i0 = al_wrap((e - 1));
    if ((!pairp(impl0)) || (al_wrap((i0 - 1)) < s)) {
        (-1, 0)
    } else {
        let ins0 = al_at(imap, i0);
        let ins1 = al_at(imap, al_wrap((i0 - 1)));
        if (!(((head(ins0) == 5) || (head(ins0) == 6)) &&
            (head(ins1) == 28) &&
            numberp(nth(1, ins1)) &&
            (nth(1, ins1) == nth(2, ins1)))) {
            (-1, 0)
        } else {
            let cc = nth(1, ins0);
            if (!((cc == "e") || (cc == "ne"))) {
                (-1, 0)
            } else {
                let (_vids, impl_, _slots) = xav_eqi_sim_loop(imap, s, s, al_wrap((i0 - 1)), HashMap::new(), 16, impl0, HashMap::new());
                let w = xav_impl_get(impl_, nth(1, ins1));
                if (w < 0) {
                    (-1, 0)
                } else {
                    let tgt = nth(2, ins0);
                    let tk = xav_lbl_key(tgt);
                    let zpol = (w >= 16);
                    let on_tgt = (if al_truthy(&(zpol)) { (cc == "e") } else { (cc == "ne") });
                    let blk = (if al_truthy(&(on_tgt)) { (if (l2b.contains_key(tk) && (!(l2b.get(tk) == fall_blk))) { l2b.get(tk) } else { -1 }) } else { (if (al_truthy(&(xav_trap_label_p(tgt))) || (l2b.contains_key(tk) && (!(l2b.get(tk) == fall_blk)))) { fall_blk } else { -1 }) });
                    if (blk < 0) {
                        (-1, 0)
                    } else {
                        (blk, xav_bit((w & 15)))
                    }
                }
            }
        }
    }
}

/// Blocks entered through lea-rip-taken local labels (catch handlers and any other address-taken target): their
/// entry facts stay identity because such edges carry no register copies or tests the pre-pass can see.
pub fn xav_eq_addr_blks(imap: XaiInstVec, i: i64, n: i64, l2b: XaiStrIntMap, acc: XaiIntSet) -> XaiIntSet {
    if (i >= n) {
        acc
    } else {
        let ins = al_at(imap, i);
        xav_eq_addr_blks(imap, al_wrap((i + 1)), n, l2b, if ((head(ins) == 15) && l2b.contains_key(xav_lbl_key(nth(2, ins)))) {
            map_put(acc, l2b.get(xav_lbl_key(nth(2, ins))), true)
        } else {
            acc
        })
    }
}

/// True when the function holds a fixnum tag test (`(13 r 7)` or `(31 r 7)`), the only shapes whose guard edges read
/// the pre-pass facts; other functions skip the pre-pass.
pub fn xav_eq_has_fx_test_p(imap: XaiInstVec, i: i64, n: i64) -> bool {
    if (i >= n) {
        None
    } else {
        let ins = al_at(imap, i);
        if (((head(ins) == 13) || (head(ins) == 31)) && (nth(2, ins) == 7)) {
            true
        } else {
            xav_eq_has_fx_test_p(imap, al_wrap((i + 1)), n)
        }
    }
}

/// Propagate block exit facts `out` to successors, meeting at joins and pinning address-taken blocks to identity.
pub fn xav_eq_prop(succs: XaiIntList, out: Vec<Val>, addr: XaiIntSet, in_m: HashMap<Val, Val>, wl: XaiIntList) -> Val {
    if succs.is_none() {
        (in_m, wl)
    } else {
        let sb = head(succs);
        let old = in_m.get(sb);
        let new = (if addr.contains_key(sb) { xav_eqi_identity() } else { (if old.is_none() { out } else { xav_eqi_meet(old, out) }) });
        if (new == old) {
            xav_eq_prop(tail(succs), out, addr, in_m, wl)
        } else {
            xav_eq_prop(tail(succs), out, addr, map_put(in_m, sb, new), cons(sb, wl))
        }
    }
}

/// Worklist for the must pre-pass; on a step-budget overrun it returns an empty map (every block identity).
pub fn xav_eq_wl(wl: XaiIntList, nb: i64, bmap: XaiBlkVec, imap: XaiInstVec, llist: Vec<Val>, l2b: XaiStrIntMap, fn_name: String, has_jtbl_meta: bool, jtbl_map: XaiJtblMap, addr: XaiIntSet, in_m: HashMap<Val, Val>, steps: i64) -> Val {
    if wl.is_none() {
        in_m
    } else if (steps <= 0) {
        HashMap::new()
    } else {
        let b = head(wl);
        let br = al_at(bmap, b);
        let out = xav_eqi_transfer(imap, head(br), tail(br), in_m.get(b));
        let (succs, _is_jtbl, err, _disp) = xav_amir_block_succs(b, nb, bmap, imap, llist, l2b, fn_name, has_jtbl_meta, jtbl_map);
        if (!err.is_none()) {
            xav_eq_wl(tail(wl), nb, bmap, imap, llist, l2b, fn_name, has_jtbl_meta, jtbl_map, addr, in_m, al_wrap((steps - 1)))
        } else {
            let (in2, wl2) = xav_eq_prop(succs, out, addr, in_m, tail(wl));
            xav_eq_wl(wl2, nb, bmap, imap, llist, l2b, fn_name, has_jtbl_meta, jtbl_map, addr, in2, al_wrap((steps - 1)))
        }
    }
}

/// Seed the pre-pass with identity facts at every block in `bs` (the address-taken roots).
pub fn xav_eq_seed_roots(bs: XaiIntList, in_m: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if bs.is_none() {
        in_m
    } else {
        xav_eq_seed_roots(tail(bs), map_put(in_m, head(bs), xav_eqi_identity()))
    }
}

/// Must pre-pass for one MIR function: block -> `(partition . implications)`, the GPRs proven bit-identical and the
/// fixnum-test flags valid on every path into the block (meet = intersection). The entry and every address-taken block
/// (catch handlers, entered by unwinding rather than by a CFG edge) are roots with identity facts, so a handler's
/// successors meet the handler path too. Only fixnum-guard edges consume the result.
pub fn xav_amir_copy_eq(n: i64, nb: i64, bmap: XaiBlkVec, imap: XaiInstVec, llist: Vec<Val>, l2b: XaiStrIntMap, fn_name: String, has_jtbl_meta: bool, jtbl_map: XaiJtblMap) -> HashMap<Val, Val> {
    if (!(al_truthy(&(xav_eq_has_fx_test_p(imap, 0, n))))) {
        HashMap::new()
    } else {
        let addr = xav_eq_addr_blks(imap, 0, n, l2b, HashMap::new());
        let roots = map_keys(addr);
        xav_eq_wl(cons(0, roots), nb, bmap, imap, llist, l2b, fn_name, has_jtbl_meta, jtbl_map, addr, xav_eq_seed_roots(roots, map_put(HashMap::new(), 0, xav_eqi_identity())), al_wrap((1000 + al_wrap((64 * nb)))))
    }
}

/// Pure non-store GPR load/move opcodes whose destination `(nth 1 ins)` is their only write (safe to skip when
/// scanning backward from `(13 tr 7)` to a matching frame-slot load/spill of `tr` in the same basic block).
// local
fn xav_fx_slot_skip_p(ins: Vec<Val>, tr: i64) -> bool {
    match head(ins) {
        1 | 2 | 4 | 14 | 15 | 16 | 38 | 40 | 42 | 44 | 56 | 120 | 135 | 143 | 148 | 163 | 187 | 245 | 246 | 247 | 261 => {
            let d = nth(1, ins);
            (numberp(d) && ((!(d == tr)) && (!(d == 5))))
        }
        _ => {
            None
        }
    }
}

/// True when integer `x` appears in integer list `xs`.
// local
fn xav_fx_slot_memq(x: i64, xs: XaiIntList) -> bool {
    if xs.is_none() {
        None
    } else if (head(xs) == x) {
        true
    } else {
        xav_fx_slot_memq(x, tail(xs))
    }
}

/// Walk backward in `[s, j]` from `(13 tr 7)` for `(2 tr 5 off)` or `(3 5 off tr)`, skipping only pure non-store
/// instructions that write neither `tr` nor `rbp` and aligned 8-byte rbp stores to other slots (recording every
/// overwritten slot in `killed` so a later store to `off` always blocks refining `off`).
// local
fn xav_fx_guard_slot_scan(imap: XaiInstVec, s: i64, j: i64, tr: i64, killed: XaiIntList) -> Val {
    if (j < s) {
        None
    } else {
        let ins = al_at(imap, j);
        let op = head(ins);
        if ((op == 2) && (nth(1, ins) == tr) && (nth(2, ins) == 5)) {
            let off = nth(3, ins);
            if (numberp(off) &&
                ((off & 7) == 0) &&
                (off <= -16) &&
                (!(al_truthy(&(xav_fx_slot_memq(off, killed)))))) {
                off
            } else {
                None
            }
        } else if ((op == 3) && (nth(1, ins) == 5)) {
            let off = nth(2, ins);
            if (!(numberp(off) && ((off & 7) == 0) && (off <= -16))) {
                None
            } else if ((nth(3, ins) == tr) && (!(al_truthy(&(xav_fx_slot_memq(off, killed)))))) {
                off
            } else {
                xav_fx_guard_slot_scan(imap, s, al_wrap((j - 1)), tr, cons(off, killed))
            }
        } else if ((op == 142) && (nth(1, ins) == 5)) {
            let off = nth(2, ins);
            if (numberp(off) && ((off & 7) == 0) && (off <= -16)) {
                xav_fx_guard_slot_scan(imap, s, al_wrap((j - 1)), tr, cons(off, killed))
            } else {
                None
            }
        } else if ((op == 1) && (nth(1, ins) == tr) && numberp(nth(2, ins)) && (!(nth(2, ins) == 5))) {
            xav_fx_guard_slot_scan(imap, s, al_wrap((j - 1)), nth(2, ins), killed)
        } else if al_truthy(&(xav_fx_slot_skip_p(ins, tr))) {
            xav_fx_guard_slot_scan(imap, s, al_wrap((j - 1)), tr, killed)
        } else {
            None
        }
    }
}

/// Step `i0 - 1` back past an optional flag-preserving `(140 cc f) (141 f)` pair or lone `(140 cc f)` (as rewritten
/// by `xor32 + cmp + setcc`) right before the jcc at `i0`, returning `(values k kill-mask)` where `k` is the
/// flag-setting instruction index and `kill-mask` masks out `f`.
pub fn xav_fx_guard_pre_jcc(imap: XaiInstVec, s: i64, i0: i64) -> (i64, i64) {
    let k1 = al_wrap((i0 - 1));
    if ((al_wrap((i0 - 3)) >= s) &&
        al_truthy(&({
            let a = al_at(imap, k1);
            let b = al_at(imap, al_wrap((i0 - 2)));
            (
                (head(a) == 141) &&
                (
                    numberp(nth(1, a)) &&
                    ((nth(1, a) >= 0) && ((nth(1, a) < 16) && ((head(b) == 140) && (nth(2, b) == nth(1, a)))))
                )
            )
        }))) {
        (al_wrap((i0 - 3)), xav_bitm(nth(1, al_at(imap, k1))))
    } else if ((al_wrap((i0 - 2)) >= s) &&
        al_truthy(&({
            let a = al_at(imap, k1);
            ((head(a) == 140) && (numberp(nth(2, a)) && ((nth(2, a) >= 0) && (nth(2, a) < 16))))
        }))) {
        (al_wrap((i0 - 2)), xav_bitm(nth(2, al_at(imap, k1))))
    } else {
        (k1, 0)
    }
}

/// List of 0..2 rbp offsets of frame slots that a fixnum guard tests after reloading or spilling them, `(2 tr 5 off)
/// ... (13 tr 7) [(140 cc f) (141 f)] (5|6 ..)` or `(3 5 off tr) ... (13 tr 7) ...` (and both operands of a fused
/// `(25 tr r2) (13 tr 7)` check, since `(a | b) & 7 == 0` iff `a & 7 == 0` and `b & 7 == 0`) ending block `[s, e)`:
/// on the guard's ZF=1 edge each slot holds a proven fixnum (applied only to slots already holding tagged values).
pub fn xav_fx_guard_slot(imap: XaiInstVec, s: i64, e: i64) -> XaiIntList {
    let i0 = al_wrap((e - 1));
    if (al_wrap((i0 - 2)) < s) {
        None
    } else {
        let (k, kill_m) = xav_fx_guard_pre_jcc(imap, s, i0);
        if (k <= s) {
            None
        } else {
            let ins1 = al_at(imap, k);
            let tr = (if ((head(ins1) == 13) && (nth(2, ins1) == 7)) { nth(1, ins1) } else { -1 });
            if ((tr < 0) || (tr == 5) || (!((kill_m & xav_bitm(tr)) == 0))) {
                None
            } else {
                let prev = al_at(imap, al_wrap((k - 1)));
                if ((head(prev) == 25) && (nth(1, prev) == tr) && (al_wrap((k - 2)) >= s)) {
                    let r2 = nth(2, prev);
                    let s1 = xav_fx_guard_slot_scan(imap, s, al_wrap((k - 2)), tr, None);
                    let s2 = if (numberp(r2) && (!(r2 == 5)) && (!(r2 == tr))) {
                        xav_fx_guard_slot_scan(imap, s, al_wrap((k - 2)), r2, None)
                    } else {
                        None
                    };
                    if ((!s1.is_none()) && (!s2.is_none()) && (!(s1 == s2))) {
                        vec![s1, s2]
                    } else if (!s1.is_none()) {
                        vec![s1]
                    } else if (!s2.is_none()) {
                        vec![s2]
                    } else {
                        None
                    }
                } else {
                    let s1 = xav_fx_guard_slot_scan(imap, s, al_wrap((k - 1)), tr, None);
                    if s1.is_none() {
                        None
                    } else {
                        vec![s1]
                    }
                }
            }
        }
    }
}

/// Scan backward in `[s, j]` from `(28 f f)` / `(10 f 0)` for `(13 tr 7) (140 "e"|"ne" f) (141 f)`, skipping only
/// pure non-`f`-writing ops and aligned 8-byte `[rbp-k]` stores (recording every overwritten slot in `killed`).
// local
fn xav_fx_flag_slot_find(imap: XaiInstVec, s: i64, j: i64, f: i64, killed: XaiIntList) -> (i64, i64, String, XaiIntList) {
    if (al_wrap((j - 2)) < s) {
        (-1, -1, "", None)
    } else {
        let ins = al_at(imap, j);
        let op = head(ins);
        if ((op == 141) && (nth(1, ins) == f)) {
            let b = al_at(imap, al_wrap((j - 1)));
            let c = al_at(imap, al_wrap((j - 2)));
            if ((head(b) == 140) &&
                (nth(2, b) == f) &&
                ((nth(1, b) == "e") || (nth(1, b) == "ne")) &&
                (head(c) == 13) &&
                (nth(2, c) == 7) &&
                numberp(nth(1, c)) &&
                (nth(1, c) >= 0) &&
                (nth(1, c) < 16) &&
                (!(nth(1, c) == 5))) {
                (al_wrap((j - 2)), nth(1, c), nth(1, b), killed)
            } else {
                (-1, -1, "", None)
            }
        } else if (((op == 3) || (op == 142)) && (nth(1, ins) == 5)) {
            let off = nth(2, ins);
            if (numberp(off) && ((off & 7) == 0) && (off <= -16)) {
                xav_fx_flag_slot_find(imap, s, al_wrap((j - 1)), f, cons(off, killed))
            } else {
                (-1, -1, "", None)
            }
        } else if al_truthy(&(xav_fx_slot_skip_p(ins, f))) {
            xav_fx_flag_slot_find(imap, s, al_wrap((j - 1)), f, killed)
        } else {
            (-1, -1, "", None)
        }
    }
}

/// Identify a materialized-flag fixnum slot guard `(2 tr 5 off) ... (13 tr 7) (140 "e"|"ne" f) (141 f) [pure/other-slot]
/// (28 f f | 10 f 0) (5|6 "e"|"ne" tgt)` ending block `[s, e)`, returning `(values fl-blk slots)` with exact polarity.
pub fn xav_fx_flag_slot_edge(imap: XaiInstVec, s: i64, e: i64, l2b: XaiStrIntMap, fall_blk: i64) -> (i64, XaiIntList) {
    let i0 = al_wrap((e - 1));
    if (al_wrap((i0 - 4)) < s) {
        (-1, None)
    } else {
        let ins0 = al_at(imap, i0);
        let op0 = head(ins0);
        let ins1 = al_at(imap, al_wrap((i0 - 1)));
        let op1 = head(ins1);
        let f = (if ((op1 == 28) && numberp(nth(1, ins1)) && (nth(1, ins1) == nth(2, ins1))) { nth(1, ins1) } else { (if ((op1 == 10) && numberp(nth(1, ins1)) && (nth(2, ins1) == 0)) { nth(1, ins1) } else { -1 }) });
        if ((!((op0 == 5) || (op0 == 6))) ||
            (!((nth(1, ins0) == "e") || (nth(1, ins0) == "ne"))) ||
            (f < 0) ||
            (f >= 16) ||
            (f == 5)) {
            (-1, None)
        } else {
            let (k, tr, cc_s, killed) = xav_fx_flag_slot_find(imap, s, al_wrap((i0 - 2)), f, None);
            if (k <= s) {
                (-1, None)
            } else {
                let cc = nth(1, ins0);
                let tgt = nth(2, ins0);
                let tk = xav_lbl_key(tgt);
                let fall_p = (if (cc_s == "e") { (cc == "e") } else { (cc == "ne") });
                let fl_blk = (if al_truthy(&(fall_p)) { if (al_truthy(&(xav_trap_label_p(tgt))) || (l2b.contains_key(tk) && (!(l2b.get(tk) == fall_blk)))) {
                    fall_blk
                } else {
                    -1
                } } else { (if (l2b.contains_key(tk) && (!(l2b.get(tk) == fall_blk))) { l2b.get(tk) } else { -1 }) });
                let s1 = if (fl_blk < 0) {
                    None
                } else {
                    xav_fx_guard_slot_scan(imap, s, al_wrap((k - 1)), tr, killed)
                };
                if s1.is_none() {
                    (-1, None)
                } else {
                    (fl_blk, vec![s1])
                }
            }
        }
    }
}

/// Compute the proven fixnum register bitmask for an `and`/`test` guard at index `k` (with optional preceding
/// `(25 reg r2)`), excluding any register overwritten by a trailing flag-preserving `setcc`+`movzx` (`kill-m`).
// local
fn xav_fx_guard_mask(imap: XaiInstVec, s: i64, k: i64, reg: i64, kill_m: i64, eq0: Val) -> i64 {
    let km = ((65535 ^ kill_m) & 65535);
    if ((al_wrap((k - 1)) >= s) &&
        al_truthy(&({
            let p = al_at(imap, al_wrap((k - 1)));
            ((head(p) == 25) && (nth(1, p) == reg))
        }))) {
        let p = al_at(imap, al_wrap((k - 1)));
        let r2 = nth(2, p);
        let vids = xav_vid_sim_loop(imap, s, al_wrap((k - 1)), xav_eq_to_vids(eq0, 0, HashMap::new()), 16);
        let v1 = al_map_get_or(vids, reg, reg);
        let v2 = al_map_get_or(vids, r2, r2);
        (xav_vid_match_mask_loop(vids, v1, v2, 0, 0) & km)
    } else {
        let vids = xav_vid_sim_loop(imap, s, k, xav_eq_to_vids(eq0, 0, HashMap::new()), 16);
        let v1 = al_map_get_or(vids, reg, reg);
        (xav_vid_match_mask_loop(vids, v1, v1, 0, 0) & km)
    }
}

/// Scan backward in `[s, j]` from `(28 tmp tmp)` / `(10 tmp 0)` for `(31 tmp 7)` defining `tmp`, accumulating every
/// intervening GPR write into `kill-m` (stopping on any call/syscall or any other write to `tmp`), returning `(values idx kill-m)`.
// local
fn xav_fx_guard_find_and7(imap: XaiInstVec, s: i64, j: i64, tmp: i64, kill_m: i64) -> (i64, i64) {
    if (j < s) {
        (-1, kill_m)
    } else {
        let ins = al_at(imap, j);
        let op = head(ins);
        if ((op == 9) || (op == 53) || (op == 59)) {
            (-1, kill_m)
        } else if ((op == 31) && (nth(1, ins) == tmp) && (nth(2, ins) == 7)) {
            (j, kill_m)
        } else {
            let wm = xav_gpr_write_superset(ins);
            if (!((wm & xav_bitm(tmp)) == 0)) {
                (-1, kill_m)
            } else {
                xav_fx_guard_find_and7(imap, s, al_wrap((j - 1)), tmp, (kill_m | wm))
            }
        }
    }
}

/// Identify a fixnum tag-guard exit on basic block `[s, e)` proving `(reg & 7) == 0` along a single outgoing edge.
/// Handles `(5|6 "ne"|"e" tgt)` preceded by optional flag-preserving `(140 cc f) (141 f)` and either
/// `[or tr r2] (13 tr 7)`, `[or tmp r2] (31 tmp 7)`, or `[or tmp r2] (31 tmp 7) ... (28 tmp tmp | 10 tmp 0)`.
/// Returns `(values fx-blk fx-mask)` where `fx-blk` is the ZF=1 successor block ID (`-1` if none); `eq0` seeds the copy
/// simulation with the registers proven equal at block entry (xav-amir-copy-eq), so copies made in predecessors count.
pub fn xav_fx_guard_edge(imap: XaiInstVec, s: i64, e: i64, l2b: XaiStrIntMap, fall_blk: i64, eq0: Val) -> Val {
    let i0 = al_wrap((e - 1));
    if (i0 < al_wrap((s + 1))) {
        (-1, 0)
    } else {
        let ins0 = al_at(imap, i0);
        let op0 = head(ins0);
        let fx_blk = if (!((op0 == 5) || (op0 == 6))) {
            -1
        } else {
            {
                let cc = nth(1, ins0);
                let tgt = nth(2, ins0);
                if (cc == "ne") {
                    if (al_truthy(&(xav_trap_label_p(tgt))) ||
                        al_truthy(&({
                            let tk = xav_lbl_key(tgt);
                            (l2b.contains_key(tk) && (!(l2b.get(tk) == fall_blk)))
                        }))) {
                        fall_blk
                    } else {
                        -1
                    }
                } else if (cc == "e") {
                    let tk = xav_lbl_key(tgt);
                    if (l2b.contains_key(tk) && (!(l2b.get(tk) == fall_blk))) {
                        l2b.get(tk)
                    } else {
                        -1
                    }
                } else {
                    -1
                }
            }
        };
        if (fx_blk < 0) {
            (-1, 0)
        } else {
            let (k, kill_m) = xav_fx_guard_pre_jcc(imap, s, i0);
            let ins1 = al_at(imap, k);
            if ((head(ins1) == 13) && (nth(2, ins1) == 7)) {
                (fx_blk, xav_fx_guard_mask(imap, s, k, nth(1, ins1), kill_m, eq0))
            } else if ((head(ins1) == 31) && (nth(2, ins1) == 7)) {
                (fx_blk, xav_fx_guard_mask(imap, s, k, nth(1, ins1), kill_m, eq0))
            } else if ((k >= al_wrap((s + 1))) &&
                (((head(ins1) == 28) && (nth(1, ins1) == nth(2, ins1))) ||
                    ((head(ins1) == 10) && (nth(2, ins1) == 0)))) {
                let (j, km) = xav_fx_guard_find_and7(imap, s, al_wrap((k - 1)), nth(1, ins1), kill_m);
                if (j >= s) {
                    (fx_blk, xav_fx_guard_mask(imap, s, j, nth(1, ins1), km, eq0))
                } else {
                    (-1, 0)
                }
            } else {
                (-1, 0)
            }
        }
    }
}

/// Exact x86-64 condition-code inversion for zero-extended `setcc` + `jcc` zero-guard refinement, or `""` if unknown.
// local
fn xav_cc_neg(cc: String) -> String {
    match cc {
        "e" => {
            "ne"
        }
        "ne" => {
            "e"
        }
        "g" => {
            "le"
        }
        "le" => {
            "g"
        }
        "ge" => {
            "l"
        }
        "l" => {
            "ge"
        }
        "a" => {
            "be"
        }
        "be" => {
            "a"
        }
        "ae" => {
            "b"
        }
        "b" => {
            "ae"
        }
        "s" => {
            "ns"
        }
        "ns" => {
            "s"
        }
        "o" => {
            "no"
        }
        "no" => {
            "o"
        }
        _ => {
            ""
        }
    }
}

/// Step `k` backward past pure flag-preserving, zero-GPR-writing XMM/SIMD move/zeroing ops inside `[s, k]`.
pub fn xav_zero_guard_skip_xmm(imap: XaiInstVec, s: i64, k: i64) -> i64 {
    if (k < s) {
        k
    } else {
        match head(al_at(imap, k)) {
            94 | 95 | 96 | 97 | 98 | 152 | 168 | 180 => {
                xav_zero_guard_skip_xmm(imap, s, al_wrap((k - 1)))
            }
            _ => {
                k
            }
        }
    }
}

/// Zero-equality guard shape ending at the jcc `i0` of a block starting at `s`: `(values r pol copies-p)` with the
/// guarded register `r` (-1 for no shape), the jcc polarity `pol` of its ZF=1-like edge ("e": the jcc target, "ne": the
/// fallthrough) and whether registers proven equal to `r` share the proof. `(28 r r)` and `(10 r imm)` prove r == 0 or
/// r == imm on ZF=1; 64-bit `(31 r imm)` (`and r, imm`) and `(25|26|27 r s)` (`or/and/xor r, s`) leave the written
/// r == 0 on ZF=1 without constraining prior copies (`copies-p` nil); `(140 cc r) (141 r)` (setcc + movzx, with optional
/// pure flag-preserving XMM ops before the jcc) leave r == 0 where cc is false (fallthrough of cc, target of neg(cc)).
// local
fn xav_zero_guard_shape(imap: XaiInstVec, s: i64, i0: i64) -> (i64, String, bool) {
    let k = xav_zero_guard_skip_xmm(imap, s, al_wrap((i0 - 1)));
    if (k < s) {
        (-1, "", None)
    } else {
        let cc0 = nth(1, al_at(imap, i0));
        let ins1 = al_at(imap, k);
        let op1 = head(ins1);
        if ((op1 == 28) && numberp(nth(1, ins1)) && (nth(1, ins1) == nth(2, ins1))) {
            (nth(1, ins1), cc0, true)
        } else if ((op1 == 10) &&
            numberp(nth(1, ins1)) &&
            numberp(nth(2, ins1)) &&
            (!(f64p(nth(2, ins1)))) &&
            al_truthy(&(xav_i32_ok_p(nth(2, ins1)))) &&
            ((nth(2, ins1) & 7) == 0)) {
            (nth(1, ins1), cc0, true)
        } else if ((op1 == 31) &&
            numberp(nth(1, ins1)) &&
            numberp(nth(2, ins1)) &&
            (!(f64p(nth(2, ins1)))) &&
            al_truthy(&(xav_i32_ok_p(nth(2, ins1))))) {
            (nth(1, ins1), cc0, None)
        } else if (((op1 == 25) || (op1 == 26) || (op1 == 27)) &&
            al_truthy(&(xav_reg_ok_p(nth(1, ins1)))) &&
            al_truthy(&(xav_reg_ok_p(nth(2, ins1))))) {
            (nth(1, ins1), cc0, None)
        } else if ((op1 == 141) && numberp(nth(1, ins1)) && (al_wrap((k - 1)) >= s)) {
            let ins2 = al_at(imap, al_wrap((k - 1)));
            let r = nth(1, ins1);
            if (!((head(ins2) == 140) && stringp(nth(1, ins2)) && (nth(2, ins2) == r))) {
                (-1, "", None)
            } else if (cc0 == nth(1, ins2)) {
                (r, "ne", None)
            } else if (cc0 == xav_cc_neg(nth(1, ins2))) {
                (r, "e", None)
            } else {
                (-1, "", None)
            }
        } else if ((op1 == 140) && stringp(nth(1, ins1)) && numberp(nth(2, ins1)) && (al_wrap((k - 2)) >= s)) {
            let ins2 = al_at(imap, al_wrap((k - 1)));
            let ins3 = al_at(imap, al_wrap((k - 2)));
            let r = nth(2, ins1);
            if (!(((head(ins2) == 10) || (head(ins2) == 22)) &&
                (head(ins3) == 163) &&
                (nth(1, ins3) == r) &&
                (nth(2, ins3) == r))) {
                (-1, "", None)
            } else if (cc0 == nth(1, ins1)) {
                (r, "ne", None)
            } else if (cc0 == xav_cc_neg(nth(1, ins1))) {
                (r, "e", None)
            } else {
                (-1, "", None)
            }
        } else {
            (-1, "", None)
        }
    }
}

/// Identify a 64-bit fixnum-constant equality branch ending block `[s, e)` (xav-zero-guard-shape: `(28 r r)` proving
/// `r == 0`, `(10 r imm)` with `(imm & 7) == 0` proving `r == sign_ext(imm32)`, `(31 r imm)` leaving the written
/// `r == 0`, or a zero-extended setcc proving `r == 0`), followed by `(5|6 "e"|"ne" tgt)`. On that successor edge
/// (`z-blk`), `r` (and, for the `test` / `cmp` shapes only, every register proven equal to `r` via `eq0` and intra-block
/// copies; an `and` rewrites `r`, so a copy of its old value proves nothing) holds a valid tagged fixnum, returning
/// `(values z-blk mask)` (still subject to `xav-fx-vk-mask` R2-03 filtering).
pub fn xav_zero_guard_edge(imap: XaiInstVec, s: i64, e: i64, l2b: XaiStrIntMap, fall_blk: i64, eq0: Val) -> Val {
    let i0 = al_wrap((e - 1));
    if ((i0 < al_wrap((s + 1))) || (!((head(al_at(imap, i0)) == 5) || (head(al_at(imap, i0)) == 6)))) {
        (-1, 0)
    } else {
        let (r, cc, copies_p) = xav_zero_guard_shape(imap, s, i0);
        if ((r < 0) || (r >= 16)) {
            (-1, 0)
        } else {
            let tgt = nth(2, al_at(imap, i0));
            let tk = xav_lbl_key(tgt);
            let z_blk = (if (cc == "ne") { if (al_truthy(&(xav_trap_label_p(tgt))) || (l2b.contains_key(tk) && (!(l2b.get(tk) == fall_blk)))) {
                fall_blk
            } else {
                -1
            } } else { (if (cc == "e") { (if (l2b.contains_key(tk) && (!(l2b.get(tk) == fall_blk))) { l2b.get(tk) } else { -1 }) } else { -1 }) });
            if (z_blk < 0) {
                (-1, 0)
            } else if (!al_truthy(&(copies_p))) {
                (z_blk, xav_bitm(r))
            } else {
                let vids = xav_vid_sim_loop(imap, s, al_wrap((i0 - 1)), xav_eq_to_vids(eq0, 0, HashMap::new()), 16);
                let v1 = al_map_get_or(vids, r, r);
                (z_blk, xav_vid_match_mask_loop(vids, v1, v1, 0, 0))
            }
        }
    }
}

/// Identify a 64-bit signed immediate comparison `(10 r imm) (5|6 cc tgt)` ending block `[s, e)` whose proven
/// comparison strictly excludes `nil` (7) on one outgoing edge, returning `(values nn-blk r)` (`-1 -1` if none).
pub fn xav_nonnil_guard_edge(imap: XaiInstVec, s: i64, e: i64, l2b: XaiStrIntMap, fall_blk: i64) -> (i64, i64) {
    let i0 = al_wrap((e - 1));
    if ((i0 < al_wrap((s + 1))) || (!((head(al_at(imap, i0)) == 5) || (head(al_at(imap, i0)) == 6)))) {
        (-1, -1)
    } else {
        let ins0 = al_at(imap, i0);
        let ins1 = al_at(imap, al_wrap((i0 - 1)));
        let cc = nth(1, ins0);
        let tgt = nth(2, ins0);
        let r = if ((head(ins1) == 10) &&
                numberp(nth(1, ins1)) &&
                numberp(nth(2, ins1)) &&
                (!(f64p(nth(2, ins1)))) &&
                al_truthy(&(xav_i32_ok_p(nth(2, ins1))))) {
            nth(1, ins1)
        } else {
            -1
        };
        if ((r < 0) || (r >= 16)) {
            (-1, -1)
        } else {
            let imm = nth(2, ins1);
            let tk = xav_lbl_key(tgt);
            let t_blk = (if (l2b.contains_key(tk) && (!(l2b.get(tk) == fall_blk))) { l2b.get(tk) } else { -1 });
            let f_blk = (if (al_truthy(&(xav_trap_label_p(tgt))) || (t_blk >= 0)) { fall_blk } else { -1 });
            let nn_blk = (if (cc == "e") { (if (imm == 7) { f_blk } else { t_blk }) } else { (if (cc == "ne") { (if (imm == 7) { t_blk } else { f_blk }) } else { (if (cc == "l") { (if (imm > 7) { f_blk } else { t_blk }) } else { (if (cc == "le") { (if (imm >= 7) { f_blk } else { t_blk }) } else { (if (cc == "g") { (if (imm >= 7) { t_blk } else { f_blk }) } else { (if (cc == "ge") { (if (imm > 7) { t_blk } else { f_blk }) } else { -1 }) }) }) }) }) });
            if (nn_blk < 0) {
                (-1, -1)
            } else {
                (nn_blk, r)
            }
        }
    }
}

/// True when `consts`/`sp-off` value `c` is a static- or heap-closure exact sink marker `[-281474976712023, -281474976711000]`.
pub fn xav_a64_sclo_mark_p(c: i64) -> bool {
    ((c <= -281474976711000) && (c >= -281474976712023))
}

/// Byte length encoded by a bounded `xstr_*` tagged-base marker `[-281474993497215, -281474976720001]`, or -1.
pub fn xav_a64_xstr_base_len(c: i64) -> i64 {
    if ((c <= -281474976720001) && (c >= -281474993497215)) {
        al_wrap((-281474976720000 - c))
    } else {
        -1
    }
}

/// Remaining readable payload bytes encoded by an `xstr_*` payload marker `[-281475011777215, -281474995000001]`, or -1.
pub fn xav_a64_xstr_pay_rem(c: i64) -> i64 {
    if ((c <= -281474995000001) && (c >= -281475011777215)) {
        al_wrap((-281474995000000 - c))
    } else {
        -1
    }
}

/// True when `v` is a spillable closure, `xba_dfk_*`, or bounded `xstr_*` marker for `4000+off` frame slots.
pub fn xav_a64_ro_mark_p(v: i64) -> bool {
    if (v == -281474976710667) {
        true
    } else {
        al_or(
            xav_a64_sclo_mark_p(v),
            || ((xav_a64_xstr_base_len(v) > 0) || (xav_a64_xstr_pay_rem(v) > 0))
        )
    }
}

/// Advance a bounded `xstr_*` base or payload marker `sc` across `(add-i d s k)` or `(add-i12 d s k12)`, returning the new
/// payload marker `-281474995000000 - rem` when `rem > 0`, else 0.
pub fn xav_a64_xstr_step_add(op: Symbol, ins: Vec<Val>, sc: i64) -> i64 {
    let delta = (if (al_eq(op, sym("add-i")) && al_truthy(&(fixnump(xav_i3(ins)))) && (xav_i3(ins) >= 0)) { xav_i3(ins) } else { (if (al_eq(op, sym("add-i12")) && al_truthy(&(fixnump(xav_i3(ins)))) && (xav_i3(ins) >= 1)) { al_wrap((4096 * xav_i3(ins))) } else { -1 }) });
    let blen = xav_a64_xstr_base_len(sc);
    let rem0 = xav_a64_xstr_pay_rem(sc);
    if (delta < 0) {
        0
    } else if ((blen > 0) && (delta >= 14)) {
        let rem = al_wrap((blen - al_wrap((delta - 14))));
        if (rem > 0) {
            al_wrap((-281474995000000 - rem))
        } else {
            0
        }
    } else if (rem0 > 0) {
        let rem = al_wrap((rem0 - delta));
        if (rem > 0) {
            al_wrap((-281474995000000 - rem))
        } else {
            0
        }
    } else {
        0
    }
}

/// True when load `ins` from base marker `bc` stays strictly within its proven read-only `xba_dfk_*` or `xstr_*` payload
/// using unsigned index upper-bound `ub0` (low 31 bits = `< ub`, bit 31 = arithmetic-derived flag, `0` = unknown).
pub fn xav_a64_ro_load_bounded_p(ins: Vec<Val>, bc: i64, ub0: i64) -> bool {
    let op = head(ins);
    let ub = (ub0 & 2147483647);
    if (al_eq(op, sym("ldur-d")) || al_eq(op, sym("ldr-d"))) {
        let off = xav_i3(ins);
        let blen = xav_a64_xstr_base_len(bc);
        let rem = xav_a64_xstr_pay_rem(bc);
        if al_truthy(&(fixnump(off))) {
            (
                ((off == 0) && (bc == -281474976710667)) ||
                (
                    ((blen > 0) && ((off >= 14) && (al_wrap((off - 6)) <= blen))) ||
                    ((rem > 0) && ((off >= 0) && (al_wrap((off + 8)) <= rem)))
                )
            )
        } else {
            None
        }
    } else if (al_eq(op, sym("ldr-rd")) ||
        al_eq(op, sym("ldr-rb")) ||
        al_eq(op, sym("ldr-rx")) ||
        al_eq(op, sym("ldr-rw")) ||
        al_eq(op, sym("ldr-rh"))) {
        let rem = xav_a64_xstr_pay_rem(bc);
        let sh = xav_i4(ins);
        let w = {
            let __xar_case_k = op;
            if __xar_case_k == sym("ldr-rd") || __xar_case_k == sym("ldr-rx") {
                8
            } else if __xar_case_k == sym("ldr-rw") {
                4
            } else if __xar_case_k == sym("ldr-rh") {
                2
            } else {
                1
            }
        };
        if (rem > 0) {
            if (ub > 0) {
                if al_truthy(&(fixnump(sh))) {
                    (if (sh == 0) { (al_wrap((al_wrap((ub - 1)) + w)) <= rem) } else { (if (sh == 1) { (al_wrap((ub * w)) <= rem) } else { None }) })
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

/// Main-pass bounded read-only literal check reading index upper bound from `(ubnds, um)`.
pub fn xav_a64_ro_load_ok_p(ins: Vec<Val>, bc: i64, ubnds: XaiIntIntMap, um: i64) -> bool {
    if (bc >= -281474976710666) {
        None
    } else {
        let op = head(ins);
        let ub = if (al_eq(op, sym("ldr-rd")) ||
                al_eq(op, sym("ldr-rb")) ||
                al_eq(op, sym("ldr-rx")) ||
                al_eq(op, sym("ldr-rw")) ||
                al_eq(op, sym("ldr-rh"))) {
            {
                let di = xav_i3(ins);
                if (al_truthy(&(fixnump(di))) && (di >= 0) && (di < 31) && (!((um & xav_bit(di)) == 0))) {
                    ubnds.get(di)
                } else {
                    0
                }
            }
        } else {
            0
        };
        xav_a64_ro_load_bounded_p(ins, bc, ub)
    }
}

/// Summary-pass bounded read-only literal check reading base marker `300+b` and upper bound `500+di` from `sp-off`.
pub fn xav_a64_ro_sa_load_ok_p(ins: Vec<Val>, sp_off: Val) -> bool {
    if sp_off.is_none() {
        None
    } else {
        let op = head(ins);
        let b = xav_i2(ins);
        let bc = (if al_truthy(&(fixnump(b))) { al_map_get_or(sp_off, al_wrap((300 + b)), 0) } else { 0 });
        if (bc >= -281474976710666) {
            None
        } else {
            let ub = if (al_eq(op, sym("ldr-rd")) ||
                    al_eq(op, sym("ldr-rb")) ||
                    al_eq(op, sym("ldr-rx")) ||
                    al_eq(op, sym("ldr-rw")) ||
                    al_eq(op, sym("ldr-rh"))) {
                {
                    let di = xav_i3(ins);
                    if al_truthy(&(fixnump(di))) {
                        al_map_get_or(sp_off, al_wrap((500 + di)), 0)
                    } else {
                        0
                    }
                }
            } else {
                0
            };
            xav_a64_ro_load_bounded_p(ins, bc, ub)
        }
    }
}

/// Compute the exact strict unsigned upper bound (`> 0`, or `0` if unknown; bit 31 flags growing arithmetic-derived bounds
/// so loop merges widen immediately in 1 iteration) of `and-bm`, `ubfm`, `sbfm`, or `add-i` from source bound `sub0`.
pub fn xav_a64_ubnd_alu_val(op: Symbol, ins: Vec<Val>, sub0: i64) -> i64 {
    let sub = (sub0 & 2147483647);
    let hi = (sub0 & 2147483648);
    let __xar_case_k = op;
    if __xar_case_k == sym("and-bm") {
        let immr = xav_i3(ins);
        let imms = xav_i4(ins);
        if ((immr == 0) && (imms >= 0) && (imms <= 30)) {
            al_wrap((1 << (al_wrap((imms + 1)) & 63)))
        } else if ((immr > 0) &&
            (immr < 64) &&
            (imms >= 0) &&
            (imms < immr) &&
            (al_wrap((al_wrap((64 - immr)) + al_wrap((imms + 1)))) <= 31)) {
            al_wrap((al_wrap((al_wrap((al_wrap((1 << (al_wrap((imms + 1)) & 63))) - 1)) << (al_wrap((64 - immr)) & 63))) + 1))
        } else if (sub > 0) {
            sub0
        } else {
            0
        }
    } else if __xar_case_k == sym("ubfm") {
        let immr = xav_i3(ins);
        let imms = xav_i4(ins);
        if ((imms == 63) && (immr >= 33)) {
            al_wrap((1 << (al_wrap((64 - immr)) & 63)))
        } else if ((imms >= immr) && (al_wrap((imms - immr)) <= 30)) {
            al_wrap((1 << (al_wrap((al_wrap((imms - immr)) + 1)) & 63)))
        } else if ((sub > 0) && (immr == al_wrap((imms + 1))) && (immr >= 34) && (immr <= 63)) {
            let sh = al_wrap((64 - immr));
            let mx = al_wrap((sub - 1));
            if (mx <= (2147483646 >> (sh & 63))) {
                (2147483648 | al_wrap((al_wrap((mx << (sh & 63))) + 1)))
            } else {
                0
            }
        } else {
            0
        }
    } else if __xar_case_k == sym("sbfm") {
        let immr = xav_i3(ins);
        let imms = xav_i4(ins);
        if ((sub > 0) && (imms == 63) && (immr >= 1) && (immr <= 31)) {
            (hi | al_wrap(((al_wrap((sub - 1)) >> (immr & 63)) + 1)))
        } else {
            0
        }
    } else if __xar_case_k == sym("add-i") {
        let k = xav_i3(ins);
        if ((sub > 0) && al_truthy(&(fixnump(k))) && (k >= 0) && (k <= al_wrap((2147483647 - sub)))) {
            (2147483648 | al_wrap((sub + k)))
        } else {
            0
        }
    } else {
        0
    }
}

/// Merge two AArch64 `hp-pre` maps at a CFG join: keep identical register deltas (`0..30`) and intersect the 8-byte
/// alignment bitmask stored under key `100` via bitwise `and`.
pub fn xav_a64_hp_pre_merge(a: XaiIntIntMap, b: XaiIntIntMap) -> XaiIntIntMap {
    if al_eq(a, b) {
        a
    } else if ((a.len() == 0) || (b.len() == 0)) {
        HashMap::new()
    } else {
        let a8 = (al_map_get_or(a, 100, 0) & al_map_get_or(b, 100, 0));
        let m0 = al_map_fold((|acc: XaiIntIntMap, k: i64, v: i64| -> XaiIntIntMap {
            if ((k < 31) && b.contains_key(k) && (v == b.get(k))) {
                map_put(acc, k, v)
            } else {
                acc
            }
        }), HashMap::new(), a);
        if (a8 == 0) {
            m0
        } else {
            map_put(m0, 100, a8)
        }
    }
}

/// Advance AArch64 `hp-pre` (`0..30 -> positive 8-byte-aligned delta above x27`, or `-1` for a dynamic bump proven
/// non-negative, non-wrapping `<= 1 GiB` via `ubnds` and 8-byte aligned via key `100`); clears on any `x27`/`x26` write.
pub fn xav_a64_hp_pre_step(ins: Vec<Val>, hp_pre: XaiIntIntMap, consts: XaiIntIntMap, ubnds: XaiIntIntMap, um: i64, wmask: i64) -> XaiIntIntMap {
    if (!((wmask & (xav_bit(27) | xav_bit(26))) == 0)) {
        HashMap::new()
    } else {
        let op = head(ins);
        let hp0 = if (hp_pre.len() == 0) {
            hp_pre
        } else {
            al_map_fold((|acc: XaiIntIntMap, k: i64, _v| -> XaiIntIntMap {
                if ((k < 31) && (!((wmask & xav_bit(k)) == 0))) {
                    map_del(acc, k)
                } else {
                    acc
                }
            }), hp_pre, hp_pre)
        };
        let a8_in = al_map_get_or(hp_pre, 100, 0);
        let a8_0 = (a8_in & (wmask ^ 2147483647));
        let rd = (if (pairp(tail(ins)) && al_truthy(&(fixnump(xav_i1(ins))))) { xav_i1(ins) } else { -1 });
        let a8_gen = (if ((rd < 0) || (rd >= 31)) { 0 } else { (if (al_eq(op, sym("and-bm")) && (xav_i3(ins) == 61) && (xav_i4(ins) == 60)) { xav_bit(rd) } else { (if (al_eq(op, sym("ubfm")) &&
            al_truthy(&(fixnump(xav_i3(ins)))) &&
            al_truthy(&(fixnump(xav_i4(ins)))) &&
            (xav_i3(ins) >= 1) &&
            (xav_i3(ins) <= 61) &&
            (xav_i4(ins) >= 0) &&
            (xav_i4(ins) < xav_i3(ins))) { xav_bit(rd) } else { (if (al_eq(op, sym("mov-rr")) &&
            al_truthy(&(fixnump(xav_i2(ins)))) &&
            (xav_i2(ins) < 31) &&
            (!((a8_in & xav_bit(xav_i2(ins))) == 0))) { xav_bit(rd) } else { (if ((al_eq(op, sym("add-i")) || al_eq(op, sym("sub-i"))) &&
            al_truthy(&(fixnump(xav_i2(ins)))) &&
            (xav_i2(ins) < 31) &&
            (!((a8_in & xav_bit(xav_i2(ins))) == 0)) &&
            ((xav_i3(ins) & 7) == 0)) { xav_bit(rd) } else { (if ((al_eq(op, sym("add-i12")) || al_eq(op, sym("sub-i12"))) &&
            al_truthy(&(fixnump(xav_i2(ins)))) &&
            (xav_i2(ins) < 31) &&
            (!((a8_in & xav_bit(xav_i2(ins))) == 0))) { xav_bit(rd) } else { 0 }) }) }) }) }) });
        let a8_1 = (a8_0 | a8_gen);
        let hp1 = (if (!(a8_1 == 0)) { map_put(hp0, 100, a8_1) } else { (if hp0.contains_key(100) { map_del(hp0, 100) } else { hp0 }) });
        if ((rd < 0) || (rd >= 31)) {
            hp1
        } else if ((al_eq(op, sym("add-i")) || al_eq(op, sym("add-i12"))) && (xav_i2(ins) == 27)) {
            let d = (if al_eq(op, sym("add-i12")) { al_wrap((xav_i3(ins) * 4096)) } else { xav_i3(ins) });
            if ((d > 0) && ((d & 7) == 0) && (d <= 1073741824)) {
                map_put(hp1, rd, d)
            } else {
                hp1
            }
        } else if ((al_eq(op, sym("add-i")) || al_eq(op, sym("add-i12"))) &&
            (xav_i2(ins) < 31) &&
            hp_pre.contains_key(xav_i2(ins))) {
            let b = hp_pre.get(xav_i2(ins));
            let d = (if al_eq(op, sym("add-i12")) { al_wrap((xav_i3(ins) * 4096)) } else { xav_i3(ins) });
            if ((b > 0) && ((b & 7) == 0) && (d > 0) && ((d & 7) == 0) && (al_wrap((b + d)) <= 1073741824)) {
                map_put(hp1, rd, al_wrap((b + d)))
            } else {
                hp1
            }
        } else if ((al_eq(op, sym("add-r")) || al_eq(op, sym("add-ext"))) && (xav_i2(ins) == 27)) {
            let rm = xav_i3(ins);
            if consts.contains_key(rm) {
                let c = consts.get(rm);
                if ((c > 0) && (c <= 1073741824) && ((c & 7) == 0)) {
                    map_put(hp1, rd, c)
                } else {
                    hp1
                }
            } else if ((rm < 31) &&
                (!((um & xav_bit(rm)) == 0)) &&
                (!((a8_in & xav_bit(rm)) == 0)) &&
                al_truthy(&({
                    let u = (ubnds.get(rm) & 2147483647);
                    ((u > 0) && (u <= 1073741824))
                }))) {
                map_put(hp1, rd, -1)
            } else {
                hp1
            }
        } else {
            hp1
        }
    }
}

/// Drop tracked `cset` unsigned-bound keys `5000+d` from `consts` when `wmask` writes `d` or source `r` (O(1) skip via `5030`).
pub fn xav_a64_consts_inval_cset(consts: XaiIntIntMap, wmask: i64) -> XaiIntIntMap {
    if ((wmask == 0) || (!consts.contains_key(5030))) {
        consts
    } else {
        let c1 = al_map_fold((|m: XaiIntIntMap, k: i64, v: i64| -> XaiIntIntMap {
            if ((k >= 5000) &&
                (k < 5030) &&
                (!((wmask & (xav_bit(al_wrap((k - 5000))) | xav_bit(((v >> 12) & 31)))) == 0))) {
                map_del(m, k)
            } else {
                m
            }
        }), consts, consts);
        if al_truthy(&(al_map_fold((|a: bool, k: i64, _v| -> bool {
            (if al_truthy(&(a)) { a } else { ((k >= 5000) && (k < 5030)) })
        }), None, c1))) {
            c1
        } else {
            map_del(c1, 5030)
        }
    }
}

/// Extract `(data NAME kind payload)` byte lengths and `(func NAME ...)` forms from AIR-L module `lmod`.
// local
fn xav_a64_lmod_data_fns(items: Vec<Val>, dmap: XaiStrIntMap, fmap: HashMap<Val, Val>) -> (XaiStrIntMap, HashMap<Val, Val>) {
    if items.is_none() {
        (dmap, fmap)
    } else {
        let it = head(items);
        let h = (if pairp(it) { xav_air_id(head(it)) } else { "" });
        if ((h == "data") && (xav_list_len(it) >= 4)) {
            let dn = xav_air_id(nth(1, it));
            let dk = xav_air_id(nth(2, it));
            let p = nth(3, it);
            let bl = if ((dk == "string") || (dk == "bytes")) {
                (if stringp(p) { p.len() } else { (if vecp(p) { p.len() } else { (if pairp(p) { xav_list_len(p) } else { -1 }) }) })
            } else {
                -1
            };
            xav_a64_lmod_data_fns(tail(items), (if (bl >= 0) { map_put(dmap, dn, bl) } else { dmap }), fmap)
        } else if ((h == "func") && pairp(tail(it))) {
            xav_a64_lmod_data_fns(tail(items), dmap, map_put(fmap, xav_air_id(nth(1, it)), it))
        } else {
            xav_a64_lmod_data_fns(tail(items), dmap, fmap)
        }
    }
}

/// Extract `(data DNAME)` name from an AIR-L `(= _ (h.const/l.const (data DNAME)) ...)` form, or "".
// local
fn xav_a64_air_const_data_nm(ains: Val) -> String {
    if (pairp(ains) && (xav_air_id(head(ains)) == "=") && pairp(tail(tail(ains)))) {
        let rhs = nth(2, ains);
        if (pairp(rhs) &&
            ((xav_air_id(head(rhs)) == "h.const") || (xav_air_id(head(rhs)) == "l.const")) &&
            pairp(tail(rhs)) &&
            pairp(nth(1, rhs)) &&
            (xav_air_id(head(nth(1, rhs))) == "data") &&
            pairp(tail(nth(1, rhs)))) {
            xav_air_id(nth(1, nth(1, rhs)))
        } else {
            ""
        }
    } else {
        ""
    }
}

/// Build a vector of per-block instruction vectors for raw AIR-L `(func ...)` form `afn`.
// local
fn xav_a64_air_fn_bvecs(afn: Val) -> Vec<Val> {
    let b0 = if (pairp(afn) && (xav_list_len(afn) >= 5)) {
        tail(tail(tail(tail(tail(afn)))))
    } else {
        None
    };
    let blks = if (pairp(b0) && pairp(head(b0)) && (xav_air_id(head(head(b0))) == "attrs")) {
        tail(b0)
    } else {
        b0
    };
    apply(vec, reverse(
        xav_list_fold(
            (|acc: Vec<Val>, bf| -> Vec<Val> {
                if (pairp(bf) && (xav_air_id(head(bf)) == "block") && (xav_list_len(bf) >= 3)) {
                    let i0 = tail(tail(tail(bf)));
                    let is = if (pairp(i0) && pairp(head(i0)) && (xav_air_id(head(head(i0))) == "attrs")) {
                        tail(i0)
                    } else {
                        i0
                    };
                    cons(apply(vec, is), acc)
                } else {
                    acc
                }
            }),
            None,
            blks
        )
    ))
}

/// Locate the `(bid aidx path lo hi)` entry in `entries` covering MIR index `idx`, returning `(cons bid aidx)` or nil.
// local
fn xav_a64_imap_find(entries: Vec<Val>, idx: i64) -> Val {
    if entries.is_none() {
        None
    } else {
        let e = head(entries);
        if (pairp(e) &&
            (xav_list_len(e) >= 5) &&
            al_truthy(&(fixnump(nth(3, e)))) &&
            al_truthy(&(fixnump(nth(4, e)))) &&
            (nth(3, e) <= idx) &&
            (idx < nth(4, e))) {
            cons(nth(0, e), nth(1, e))
        } else {
            xav_a64_imap_find(tail(entries), idx)
        }
    }
}

/// Scan MIR `insts` of one `ro-set` function, binding each `(adr-lbl-add _ "xstr_*" 2)` via `imap` + AIR `bvecs` to its
/// exact `(data ...)` byte length in `xlens` (recording `-1` on any missing or conflicting length to fail closed).
// local
fn xav_a64_scan_xstr_fn(insts: Vec<Val>, idx: i64, entries: Vec<Val>, bvecs: Vec<Val>, dmap: XaiStrIntMap, xlens: XaiStrIntMap) -> XaiStrIntMap {
    if insts.is_none() {
        xlens
    } else {
        let ins = head(insts);
        if (pairp(ins) &&
            al_eq(head(ins), sym("adr-lbl-add")) &&
            (xav_i3(ins) == 2) &&
            stringp(xav_i2(ins)) &&
            al_truthy(&(xav_amir_user_ns_p(xav_i2(ins), "xstr_")))) {
            let lbl = xav_i2(ins);
            let loc = xav_a64_imap_find(entries, idx);
            let bl = if (pairp(loc) &&
                    al_truthy(&(fixnump(head(loc)))) &&
                    al_truthy(&(fixnump(tail(loc)))) &&
                    (head(loc) >= 0) &&
                    (head(loc) < bvecs.len())) {
                {
                    let iv = al_at(bvecs, head(loc));
                    if ((tail(loc) >= 0) && (tail(loc) < iv.len())) {
                        let dn = xav_a64_air_const_data_nm(al_at(iv, tail(loc)));
                        if (dn == "") {
                            -1
                        } else {
                            al_map_get_or(dmap, dn, -1)
                        }
                    } else {
                        -1
                    }
                }
            } else {
                -1
            };
            let nv = (if (bl < 0) { -1 } else { (if xlens.contains_key(lbl) { (if (xlens.get(lbl) == bl) { bl } else { -1 }) } else { bl }) });
            xav_a64_scan_xstr_fn(tail(insts), al_wrap((idx + 1)), entries, bvecs, dmap, map_put(xlens, lbl, nv))
        } else {
            xav_a64_scan_xstr_fn(tail(insts), al_wrap((idx + 1)), entries, bvecs, dmap, xlens)
        }
    }
}

/// True when MIR instruction list `insts` contains any `(adr-lbl-add _ "xstr_*" 2)`.
// local
fn xav_a64_insts_has_xstr_p(insts: Vec<Val>, fl: i64) -> bool {
    if (!(fl == 0)) {
        true
    } else if insts.is_none() {
        None
    } else {
        let ins = head(insts);
        let op = (if pairp(ins) { head(ins) } else { None });
        let f1 = if (al_eq(op, sym("adr-lbl-add")) &&
                (xav_i3(ins) == 2) &&
                stringp(xav_i2(ins)) &&
                al_truthy(&(xav_amir_user_ns_p(xav_i2(ins), "xstr_")))) {
            1
        } else {
            fl
        };
        xav_a64_insts_has_xstr_p(tail(insts), f1)
    }
}

/// Walk `mir-fns`, populating `xstr_* -> byte_len` from `-v2` `imap` + `lmod` `(data ...)`.
// local
fn xav_a64_xstr_lens_loop(fents: Vec<Val>, ro_set: XaiStrSet, dmap: XaiStrIntMap, fmap: HashMap<Val, Val>, xlens: XaiStrIntMap) -> XaiStrIntMap {
    if fents.is_none() {
        xlens
    } else {
        let fe = head(fents);
        let nm = (if (pairp(fe) && stringp(nth(0, fe))) { nth(0, fe) } else { "" });
        if ((nm == "") ||
            (!(xav_list_len(fe) == 7)) ||
            (!(pairp(nth(4, fe)))) ||
            (!(al_truthy(&(xav_a64_insts_has_xstr_p(nth(4, fe), 0)))))) {
            xav_a64_xstr_lens_loop(tail(fents), ro_set, dmap, fmap, xlens)
        } else {
            let ev = nth(6, fe);
            let sec = if (pairp(ev) && pairp(tail(ev)) && pairp(tail(tail(ev)))) {
                xav_list_fold(
                    (|acc: Val, x| -> Val {
                        if (acc.is_none() && pairp(x) && (xav_air_id(head(x)) == "csp-v1")) {
                            x
                        } else {
                            acc
                        }
                    }),
                    None,
                    tail(tail(ev))
                )
            } else {
                None
            };
            let im = (if (pairp(sec) && (xav_list_len(sec) >= 4)) { nth(3, sec) } else { None });
            let fnf = (if (pairp(im) && pairp(tail(im))) { nth(1, im) } else { None });
            let afn = if (pairp(fnf) && (xav_air_id(head(fnf)) == "fn") && pairp(tail(fnf))) {
                al_map_get_or(fmap, xav_air_id(nth(1, fnf)), None)
            } else {
                None
            };
            if afn.is_none() {
                xav_a64_xstr_lens_loop(tail(fents), ro_set, dmap, fmap, xlens)
            } else {
                xav_a64_xstr_lens_loop(tail(fents), ro_set, dmap, fmap, xav_a64_scan_xstr_fn(nth(4, fe), 0, tail(tail(im)), xav_a64_air_fn_bvecs(afn), dmap, xlens))
            }
        }
    }
}

/// Build `xstr_* -> byte_len` map from AIR-L module `lmod` and `-v2` `imap` evidence (empty map when `lmod` is absent,
/// so literal exemptions fail closed without AIR data).
pub fn xav_a64_build_xstr_lens(mir_fns: Vec<Val>, lmod: Val, ro_set: XaiStrSet) -> XaiStrIntMap {
    if (lmod.is_none() || (!pairp(lmod)) || (!pairp(tail(lmod)))) {
        HashMap::new()
    } else {
        let (dmap, fmap) = xav_a64_lmod_data_fns(tail(tail(lmod)), HashMap::new(), HashMap::new());
        if (dmap.len() == 0) {
            HashMap::new()
        } else {
            xav_a64_xstr_lens_loop(mir_fns, ro_set, dmap, fmap, HashMap::new())
        }
    }
}

/// True when every element of vector `v[i..n)` is a fixnum (`fixnump`).
// local
fn xav_a64_fixvec_elems_ok_p(v: Vec<Val>, i: i64, n: i64) -> bool {
    if (i >= n) {
        true
    } else if (!(al_truthy(&(fixnump(al_at(v, i)))))) {
        None
    } else {
        xav_a64_fixvec_elems_ok_p(v, al_wrap((i + 1)), n)
    }
}

/// Collect `(values fixvec-data-names air-fn-map)` from verified AIR-L module items `xs`.
// local
fn xav_a64_lmod_fixvecs(xs: Val, fv: XaiStrSet, fmap: HashMap<Val, Val>) -> (XaiStrSet, HashMap<Val, Val>) {
    if (!pairp(xs)) {
        (fv, fmap)
    } else {
        let it = head(xs);
        if pairp(it) {
            let tag = xav_air_id(head(it));
            if ((tag == "data") &&
                (xav_list_len(it) >= 4) &&
                (xav_air_id(nth(2, it)) == "vec") &&
                vecp(nth(3, it)) &&
                al_truthy(&(xav_a64_fixvec_elems_ok_p(nth(3, it), 0, (nth(3, it)).len())))) {
                xav_a64_lmod_fixvecs(tail(xs), map_put(fv, xav_air_id(nth(1, it)), true), fmap)
            } else if ((tag == "func") && (xav_list_len(it) >= 5)) {
                xav_a64_lmod_fixvecs(tail(xs), fv, map_put(fmap, xav_air_id(nth(1, it)), it))
            } else {
                xav_a64_lmod_fixvecs(tail(xs), fv, fmap)
            }
        } else {
            xav_a64_lmod_fixvecs(tail(xs), fv, fmap)
        }
    }
}

/// True when `insts` contains any `(adr-ldr-x _ "xq_*")` literal load.
// local
fn xav_a64_insts_has_xq_p(insts: Vec<Val>) -> bool {
    if insts.is_none() {
        None
    } else if (pairp(head(insts)) &&
        al_eq(head(head(insts)), sym("adr-ldr-x")) &&
        stringp(xav_i2(head(insts))) &&
        al_truthy(&(xav_amir_user_ns_p(xav_i2(head(insts)), "xq_")))) {
        true
    } else {
        xav_a64_insts_has_xq_p(tail(insts))
    }
}

/// Scan `insts` of one MIR function, recording `256` for `"xq_*"` labels proven all-fixnum constant vectors via `imap`
/// (`-1` on any missing/non-fixvec use to fail closed).
// local
fn xav_a64_scan_fxv_fn(insts: Vec<Val>, idx: i64, entries: Vec<Val>, bvecs: Vec<Val>, fv: XaiStrSet, acc: XaiStrIntMap) -> XaiStrIntMap {
    if insts.is_none() {
        acc
    } else {
        let ins = head(insts);
        if (pairp(ins) &&
            al_eq(head(ins), sym("adr-ldr-x")) &&
            stringp(xav_i2(ins)) &&
            al_truthy(&(xav_amir_user_ns_p(xav_i2(ins), "xq_")))) {
            let lbl = xav_i2(ins);
            let loc = xav_a64_imap_find(entries, idx);
            let ok = if pairp(loc) {
                if al_truthy(&(fixnump(head(loc)))) {
                    if al_truthy(&(fixnump(tail(loc)))) {
                        if (head(loc) >= 0) {
                            if (head(loc) < bvecs.len()) {
                                {
                                    let iv = al_at(bvecs, head(loc));
                                    if (tail(loc) >= 0) {
                                        if (tail(loc) < iv.len()) {
                                            {
                                                let dn = xav_a64_air_const_data_nm(al_at(iv, tail(loc)));
                                                ((!(dn == "")) && fv.contains_key(dn))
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
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            };
            let nv = (if (!al_truthy(&(ok))) { -1 } else { (if acc.contains_key(lbl) { (if (acc.get(lbl) == 256) { 256 } else { -1 }) } else { 256 }) });
            xav_a64_scan_fxv_fn(tail(insts), al_wrap((idx + 1)), entries, bvecs, fv, map_put(acc, lbl, nv))
        } else {
            xav_a64_scan_fxv_fn(tail(insts), al_wrap((idx + 1)), entries, bvecs, fv, acc)
        }
    }
}

/// Walk `fents` collecting all-fixnum `"xq_*"` quote labels from `-v2` `imap` + `lmod` `(data ... vec #(...))`.
// local
fn xav_a64_fxv_loop(fents: Vec<Val>, fv: XaiStrSet, fmap: HashMap<Val, Val>, acc: XaiStrIntMap) -> XaiStrIntMap {
    if fents.is_none() {
        acc
    } else {
        let fe = head(fents);
        if ((!pairp(fe)) ||
            (!(xav_list_len(fe) == 7)) ||
            (!(pairp(nth(4, fe)))) ||
            (!(al_truthy(&(xav_a64_insts_has_xq_p(nth(4, fe))))))) {
            xav_a64_fxv_loop(tail(fents), fv, fmap, acc)
        } else {
            let ev = nth(6, fe);
            let sec = if (pairp(ev) && pairp(tail(ev)) && pairp(tail(tail(ev)))) {
                xav_list_fold(
                    (|a: Val, x| -> Val {
                        if (a.is_none() && pairp(x) && (xav_air_id(head(x)) == "csp-v1")) {
                            x
                        } else {
                            a
                        }
                    }),
                    None,
                    tail(tail(ev))
                )
            } else {
                None
            };
            let im = (if (pairp(sec) && (xav_list_len(sec) >= 4)) { nth(3, sec) } else { None });
            let fnf = (if (pairp(im) && pairp(tail(im))) { nth(1, im) } else { None });
            let afn = if (pairp(fnf) && (xav_air_id(head(fnf)) == "fn") && pairp(tail(fnf))) {
                al_map_get_or(fmap, xav_air_id(nth(1, fnf)), None)
            } else {
                None
            };
            if afn.is_none() {
                xav_a64_fxv_loop(tail(fents), fv, fmap, acc)
            } else {
                xav_a64_fxv_loop(tail(fents), fv, fmap, xav_a64_scan_fxv_fn(nth(4, fe), 0, tail(tail(im)), xav_a64_air_fn_bvecs(afn), fv, acc))
            }
        }
    }
}

/// Merge verified all-fixnum quote vector labels (bit 8 = `256`) into `lf` from `lmod` + `-v2` `imap` (no-op without `lmod`).
pub fn xav_a64_gc_add_fixvecs(mir_fns: Vec<Val>, lmod: Val, lf: XaiStrIntMap) -> XaiStrIntMap {
    if (lmod.is_none() || (!pairp(lmod)) || (!pairp(tail(lmod)))) {
        lf
    } else {
        let (fv, fmap) = xav_a64_lmod_fixvecs(tail(tail(lmod)), HashMap::new(), HashMap::new());
        if (fv.len() == 0) {
            lf
        } else {
            let found = xav_a64_fxv_loop(mir_fns, fv, fmap, HashMap::new());
            al_map_fold((|m: XaiStrIntMap, k: String, v: i64| -> XaiStrIntMap {
                if (v == 256) {
                    map_put(m, k, (al_map_get_or(m, k, 0) | 256))
                } else {
                    m
                }
            }), lf, found)
        }
    }
}

/// Update `sp-off` summary upper bounds `500+d` and `cset` flag-bound `5000` for an `is-ro` function, reading source
/// bounds from pre-write `old-so` and writing into post-delete `new-so`.
pub fn xav_a64_sa_step_ro_ubnd(op: Symbol, ins: Vec<Val>, imap: Vec<Val>, i: i64, old_so: Val, new_so: Val) -> Val {
    let d = (if (pairp(tail(ins)) && al_truthy(&(fixnump(xav_i1(ins))))) { xav_i1(ins) } else { -1 });
    if ((d < 0) || (d >= 30)) {
        new_so
    } else {
        let __xar_case_k = op;
        if __xar_case_k == sym("movz") {
            if (xav_i3(ins) == 0) {
                map_put((if new_so.is_none() { HashMap::new() } else { new_so }), al_wrap((500 + d)), al_wrap((xav_i2(ins) + 1)))
            } else {
                new_so
            }
        } else if __xar_case_k == sym("mov-rr") {
            let sr = xav_i2(ins);
            if ((!old_so.is_none()) &&
                al_truthy(&(fixnump(sr))) &&
                (sr >= 0) &&
                (sr < 30) &&
                old_so.contains_key(al_wrap((500 + sr)))) {
                map_put((if new_so.is_none() { HashMap::new() } else { new_so }), al_wrap((500 + d)), old_so.get(al_wrap((500 + sr))))
            } else {
                new_so
            }
        } else if __xar_case_k == sym("and-bm") || __xar_case_k == sym("ubfm") || __xar_case_k == sym("sbfm") || __xar_case_k == sym("add-i") {
            let sr = xav_i2(ins);
            let sub = if ((!old_so.is_none()) && al_truthy(&(fixnump(sr))) && (sr >= 0) && (sr < 30)) {
                al_map_get_or(old_so, al_wrap((500 + sr)), 0)
            } else {
                0
            };
            let ub = xav_a64_ubnd_alu_val(op, ins, sub);
            if (ub > 0) {
                map_put((if new_so.is_none() { HashMap::new() } else { new_so }), al_wrap((500 + d)), ub)
            } else {
                new_so
            }
        } else if __xar_case_k == sym("ldr-b") || __xar_case_k == sym("ldur-b") || __xar_case_k == sym("ldr-rb") {
            map_put((if new_so.is_none() { HashMap::new() } else { new_so }), al_wrap((500 + d)), 256)
        } else if __xar_case_k == sym("ldr-h") || __xar_case_k == sym("ldur-h") || __xar_case_k == sym("ldr-rh") {
            map_put((if new_so.is_none() { HashMap::new() } else { new_so }), al_wrap((500 + d)), 65536)
        } else if __xar_case_k == sym("cset") {
            let s1 = map_put((if new_so.is_none() { HashMap::new() } else { new_so }), al_wrap((500 + d)), 2);
            let cc = xav_i2(ins);
            if (((cc == "cc") || (cc == "lo") || (cc == "b")) && (i > 0)) {
                let p1 = al_at(imap, al_wrap((i - 1)));
                if (al_eq(head(p1), sym("cmp-i")) &&
                    al_truthy(&(fixnump(xav_i1(p1)))) &&
                    (xav_i1(p1) >= 0) &&
                    (xav_i1(p1) < 30) &&
                    (!(xav_i1(p1) == d)) &&
                    al_truthy(&(fixnump(xav_i2(p1)))) &&
                    (xav_i2(p1) >= 1) &&
                    (xav_i2(p1) < 4096)) {
                    map_put(map_put(s1, al_wrap((5000 + d)), (al_wrap((xav_i1(p1) << 12)) | xav_i2(p1))), 5030, 1)
                } else {
                    s1
                }
            } else {
                s1
            }
        } else {
            new_so
        }
    }
}

/// Refine `sp-off[500+r]` upper bound on the outgoing edge of `bcond` (including `(add-i t r c) (cmp-i t k)` when `r`
/// already has a non-wrapping bound) or `cbz` (via `5000+d`) for an `is-ro` summary function.
pub fn xav_a64_sa_refine_ro_ubnd(sv: Vec<Val>, imap: Vec<Val>, s: i64, i0: i64, taken: bool) -> Vec<Val> {
    let ins0 = al_at(imap, i0);
    let op0 = head(ins0);
    let so = al_at(sv, 15);
    if (al_eq(op0, sym("cbz")) &&
        (!al_truthy(&(taken))) &&
        (!so.is_none()) &&
        so.contains_key(al_wrap((5000 + xav_i1(ins0))))) {
        let pv = so.get(al_wrap((5000 + xav_i1(ins0))));
        let sr = ((pv >> 12) & 31);
        let k = (pv & 4095);
        let ov = al_map_get_or(so, al_wrap((500 + sr)), 0);
        if ((ov > 0) && ((ov & 2147483647) <= k)) {
            sv
        } else {
            map_put(sv, 15, map_put(so, al_wrap((500 + sr)), k))
        }
    } else if (al_eq(op0, sym("bcond")) && (i0 >= al_wrap((s + 1)))) {
        let p1 = al_at(imap, al_wrap((i0 - 1)));
        let cc = xav_i1(ins0);
        if (al_eq(head(p1), sym("cmp-i")) &&
            al_truthy(&(fixnump(xav_i1(p1)))) &&
            (xav_i1(p1) >= 0) &&
            (xav_i1(p1) < 30) &&
            al_truthy(&(fixnump(xav_i2(p1))))) {
            let r = xav_i1(p1);
            let k = xav_i2(p1);
            let nb = (if ((!al_truthy(&(taken))) && ((cc == "cs") || (cc == "hs") || (cc == "ae")) && (k >= 1)) { k } else { (if ((!al_truthy(&(taken))) && ((cc == "hi") || (cc == "a")) && (k >= 0)) { al_wrap((k + 1)) } else { (if (al_truthy(&(taken)) && ((cc == "cc") || (cc == "lo") || (cc == "b")) && (k >= 1)) { k } else { (if (al_truthy(&(taken)) && ((cc == "ls") || (cc == "be")) && (k >= 0)) { al_wrap((k + 1)) } else { 0 }) }) }) });
            if (nb <= 0) {
                sv
            } else {
                let ov = (if so.is_none() { 0 } else { al_map_get_or(so, al_wrap((500 + r)), 0) });
                let so1 = if ((ov > 0) && ((ov & 2147483647) <= nb)) {
                    so
                } else {
                    map_put((if so.is_none() { HashMap::new() } else { so }), al_wrap((500 + r)), nb)
                };
                let so2 = if (i0 >= al_wrap((s + 2))) {
                    {
                        let p2 = al_at(imap, al_wrap((i0 - 2)));
                        if (al_eq(head(p2), sym("add-i")) &&
                            (xav_i1(p2) == r) &&
                            al_truthy(&(fixnump(xav_i2(p2)))) &&
                            (xav_i2(p2) >= 0) &&
                            (xav_i2(p2) < 30) &&
                            (!(xav_i2(p2) == r)) &&
                            al_truthy(&(fixnump(xav_i3(p2)))) &&
                            (xav_i3(p2) >= 1) &&
                            (xav_i3(p2) < nb)) {
                            let sr = xav_i2(p2);
                            let c = xav_i3(p2);
                            let sub = (if so.is_none() { 0 } else { (al_map_get_or(so, al_wrap((500 + sr)), 0) & 2147483647) });
                            let nb2 = al_wrap((nb - c));
                            if ((sub > 0) && (nb2 < sub)) {
                                map_put(so1, al_wrap((500 + sr)), nb2)
                            } else {
                                so1
                            }
                        } else {
                            so1
                        }
                    }
                } else {
                    so1
                };
                if al_eq(so2, so) {
                    sv
                } else {
                    map_put(sv, 15, so2)
                }
            }
        } else {
            sv
        }
    } else {
        sv
    }
}

/// Update `sp-off` across a store instruction `ins`: drop overwritten `x29` alias slots and `4000+off` markers across any
/// overlapping store (via `x29`, `sp`, known alias, or unknown frame alias), and track/invalidate key `380` and `4000+off`.
pub fn xav_a64_sa_spoff_store(op: Symbol, ins: Vec<Val>, sp_rel: i64, sp_off: Val, spm: i64, tcm: i64, p0: i64, p1: i64, p2: i64, p3: i64, p4: i64, p5: i64) -> Val {
    let so1a = if sp_off.is_none() {
        None
    } else {
        {
            let (is_st, b, lo, hi) = xav_a64_store_span(ins);
            if (!al_truthy(&(is_st))) {
                sp_off
            } else if (b == 29) {
                xav_a64_spoff_inval_slot(sp_off, lo, hi, None)
            } else if ((b == 31) && (sp_rel <= 0)) {
                xav_a64_spoff_inval_slot(sp_off, al_wrap((sp_rel + lo)), al_wrap((sp_rel + hi)), None)
            } else if ((b >= 0) && (b < 30) && sp_off.contains_key(b)) {
                let xo = sp_off.get(b);
                xav_a64_spoff_inval_slot(sp_off, al_wrap((xo + lo)), al_wrap((xo + hi)), None)
            } else if ((b == 31) || ((b >= 0) && (b < 30) && (!((spm & xav_bit(b)) == 0)))) {
                xav_a64_spoff_inval_slot(sp_off, 0, 0, true)
            } else {
                sp_off
            }
        }
    };
    let so1b = (if ((al_eq(op, sym("stur-x")) || al_eq(op, sym("str-x"))) &&
        (xav_i2(ins) == 29) &&
        (xav_i3(ins) < 0) &&
        al_truthy(&(fixnump(xav_i1(ins)))) &&
        al_truthy(&(xav_a64_tcm_nt5_p(tcm, xav_i1(ins)))) &&
        (!((xav_a64_p_get(xav_i1(ins), p0, p1, p2, p3, p4, p5) & 1024) == 0))) { map_put((if so1a.is_none() { HashMap::new() } else { so1a }), 380, xav_i3(ins)) } else { (if (al_eq(op, sym("stp-off")) &&
        (xav_i3(ins) == 29) &&
        al_truthy(&(fixnump(xav_i4(ins)))) &&
        (xav_i4(ins) < 0)) { xav_a64_sa_generic_spoff(op, ins, so1a, tcm, p0, p1, p2, p3, p4, p5) } else { (if ((!so1a.is_none()) &&
        so1a.contains_key(380) &&
        al_truthy(&({
            let (is_st, b, lo, hi) = xav_a64_store_span(ins);
            if al_truthy(&(is_st)) {
                ((b == 29) && ((lo < al_wrap((so1a.get(380) + 8))) && (hi > so1a.get(380))))
            } else {
                None
            }
        }))) { map_del(so1a, 380) } else { so1a }) }) });
    if ((al_eq(op, sym("stur-x")) || al_eq(op, sym("str-x"))) &&
        (xav_i2(ins) == 29) &&
        (xav_i3(ins) < 0) &&
        (xav_i3(ins) >= -1000) &&
        al_truthy(&(fixnump(xav_i1(ins)))) &&
        (!sp_off.is_none())) {
        let k = al_wrap((4000 + xav_i3(ins)));
        let v = al_map_get_or(sp_off, al_wrap((300 + xav_i1(ins))), 0);
        if al_truthy(&(xav_a64_ro_mark_p(v))) {
            map_put(map_put((if so1b.is_none() { HashMap::new() } else { so1b }), k, v), 4000, 1)
        } else if ((!so1b.is_none()) && so1b.contains_key(k)) {
            map_del(so1b, k)
        } else {
            so1b
        }
    } else if (al_eq(op, sym("stp-off")) &&
        (xav_i3(ins) == 29) &&
        al_truthy(&(fixnump(xav_i4(ins)))) &&
        (xav_i4(ins) < 0) &&
        (xav_i4(ins) >= -125) &&
        (!sp_off.is_none())) {
        let o1 = al_wrap((8 * xav_i4(ins)));
        let o2 = al_wrap((o1 + 8));
        let k1 = al_wrap((4000 + o1));
        let k2 = al_wrap((4000 + o2));
        let r1 = xav_i1(ins);
        let r2 = xav_i2(ins);
        let v1 = (if al_truthy(&(fixnump(r1))) { al_map_get_or(sp_off, al_wrap((300 + r1)), 0) } else { 0 });
        let v2 = (if al_truthy(&(fixnump(r2))) { al_map_get_or(sp_off, al_wrap((300 + r2)), 0) } else { 0 });
        let s1 = (if al_truthy(&(xav_a64_ro_mark_p(v1))) { map_put(map_put((if so1b.is_none() { HashMap::new() } else { so1b }), k1, v1), 4000, 1) } else { (if ((!so1b.is_none()) && so1b.contains_key(k1)) { map_del(so1b, k1) } else { so1b }) });
        if al_truthy(&(xav_a64_ro_mark_p(v2))) {
            map_put(map_put((if s1.is_none() { HashMap::new() } else { s1 }), k2, v2), 4000, 1)
        } else if ((!s1.is_none()) && s1.contains_key(k2)) {
            map_del(s1, k2)
        } else {
            s1
        }
    } else {
        so1b
    }
}

/// Push unvisited names `ns` present in `cfgm` onto FIFO tail `qb` and `seen`.
// local
fn xav_a64_sa_bfs_enq(ns: Vec<Val>, cfgm: HashMap<Val, Val>, qb: Vec<Val>, seen: XaiStrSet) -> (Vec<Val>, XaiStrSet) {
    if ns.is_none() {
        (qb, seen)
    } else {
        let c = head(ns);
        if ((!stringp(c)) || seen.contains_key(c) || (!cfgm.contains_key(c))) {
            xav_a64_sa_bfs_enq(tail(ns), cfgm, qb, seen)
        } else {
            xav_a64_sa_bfs_enq(tail(ns), cfgm, cons(c, qb), map_put(seen, c, true))
        }
    }
}

/// Upward call-graph BFS computing every function that can generate or transitively return static-label taint (`can-gen`),
/// propagating through `icall-ls` once any `ataken` closure (or external closure) can generate taint.
// local
fn xav_a64_sa_cangen_bfs(qf: Vec<Val>, qb: Vec<Val>, callers: HashMap<Val, Val>, cfgm: HashMap<Val, Val>, ataken: HashMap<Val, Val>, icall_ls: Vec<Val>, ic_done: bool, seen: XaiStrSet) -> XaiStrSet {
    if (qf.is_none() && qb.is_none()) {
        seen
    } else if qf.is_none() {
        xav_a64_sa_cangen_bfs(reverse(qb), None, callers, cfgm, ataken, icall_ls, ic_done, seen)
    } else {
        let u = head(qf);
        let trig = ((!al_truthy(&(ic_done))) && ((ataken.len() == 0) || ataken.contains_key(u)));
        let (qb1, s1) = xav_a64_sa_bfs_enq(al_map_get_or(callers, u, None), cfgm, qb, seen);
        let (qb2, s2) = if (al_truthy(&(trig)) && pairp(icall_ls)) {
    xav_a64_sa_bfs_enq(icall_ls, cfgm, qb1, s1)
} else {
    (qb1, s1)
};
        xav_a64_sa_cangen_bfs(tail(qf), qb2, callers, cfgm, ataken, icall_ls, (if al_truthy(&(ic_done)) { ic_done } else { trig }), s2)
    }
}

/// Downward call-graph BFS from `can-gen` computing every function reachable from a taint generator (`can-gen U can-recv`),
/// including all `ataken` closures when an indirect call site is reachable.
// local
fn xav_a64_sa_need_bfs(qf: Vec<Val>, qb: Vec<Val>, cfgm: HashMap<Val, Val>, icalls: XaiStrSet, at_ls: Vec<Val>, at_done: bool, seen: XaiStrSet) -> XaiStrSet {
    if (qf.is_none() && qb.is_none()) {
        seen
    } else if qf.is_none() {
        xav_a64_sa_need_bfs(reverse(qb), None, cfgm, icalls, at_ls, at_done, seen)
    } else {
        let u = head(qf);
        let cfg = al_map_get_or(cfgm, u, None);
        let trig = ((!al_truthy(&(at_done))) && icalls.contains_key(u));
        let (qb1, s1) = (if pairp(cfg) { xav_a64_sa_bfs_enq(nth(6, cfg), cfgm, qb, seen) } else { (qb, seen) });
        let (qb2, s2) = if (al_truthy(&(trig)) && pairp(at_ls)) {
    xav_a64_sa_bfs_enq(at_ls, cfgm, qb1, s1)
} else {
    (qb1, s1)
};
        xav_a64_sa_need_bfs(tail(qf), qb2, cfgm, icalls, at_ls, (if al_truthy(&(at_done)) { at_done } else { trig }), s2)
    }
}

/// Filter callee-first `order` to only functions that can generate or receive static-label taint (`can-gen U can-recv`),
/// returning `(values pruned-order need-set)`.
pub fn xav_a64_sa_prune_order(order: Vec<Val>, adr_fns: Vec<Val>, callers: HashMap<Val, Val>, cfgm: HashMap<Val, Val>, icalls: XaiStrSet, icall_ls: Vec<Val>, ataken: HashMap<Val, Val>, ext_clo: bool) -> (Vec<Val>, XaiStrSet) {
    let seeds0 = (if al_truthy(&(ext_clo)) { append(icall_ls, adr_fns) } else { adr_fns });
    let cg0 = xav_list_fold(
        (|m: XaiStrSet, nm| -> XaiStrSet {
            map_put(m, nm, true)
        }),
        HashMap::new(),
        seeds0
    );
    let cangen = xav_a64_sa_cangen_bfs(map_keys(cg0), None, callers, cfgm, ataken, icall_ls, ext_clo, cg0);
    let need = xav_a64_sa_need_bfs(map_keys(cangen), None, cfgm, icalls, map_keys(ataken), None, cangen);
    (reverse(
        xav_list_fold(
            (|acc: Vec<Val>, nm| -> Vec<Val> {
                if need.contains_key(nm) {
                    cons(nm, acc)
                } else {
                    acc
                }
            }),
            None,
            order
        )
    ), need)
}

/// Extract exact 48-bit constant materialized into register `rc` immediately before `imap[cmp-i]` (`movz` or `movz`+`movk`),
/// or `-281474976710657` if absent.
pub fn xav_a64_sa_imm_before(imap: Vec<Val>, s: i64, cmp_i: i64, rc: i64) -> i64 {
    if (cmp_i <= s) {
        -281474976710657
    } else {
        let p1 = al_at(imap, al_wrap((cmp_i - 1)));
        if (al_eq(head(p1), sym("movz")) && (xav_i1(p1) == rc) && (xav_i3(p1) <= 2)) {
            al_wrap((xav_i2(p1) << (al_wrap((xav_i3(p1) * 16)) & 63)))
        } else if (al_eq(head(p1), sym("movk")) &&
            (xav_i1(p1) == rc) &&
            (xav_i3(p1) <= 2) &&
            (cmp_i >= al_wrap((s + 2)))) {
            let p2 = al_at(imap, al_wrap((cmp_i - 2)));
            if (al_eq(head(p2), sym("movz")) && (xav_i1(p2) == rc) && (xav_i3(p2) <= 2)) {
                let lo = al_wrap((xav_i2(p2) << (al_wrap((xav_i3(p2) * 16)) & 63)));
                let hw = xav_i3(p1);
                ((lo & (al_wrap((65535 << (al_wrap((hw * 16)) & 63))) ^ 281474976710655)) | al_wrap((xav_i2(p1) << (al_wrap((hw * 16)) & 63))))
            } else {
                -281474976710657
            }
        } else {
            -281474976710657
        }
    }
}

/// Extract the 8-bit union of input bits `0..7` that reached any return lane, TC-out, or store sink in summary `sv`.
pub fn xav_a64_sa_sum_used8(sv: Vec<Val>) -> i64 {
    let g0 = al_at(sv, 1);
    let g1 = al_at(sv, 2);
    let f0 = al_at(sv, 3);
    let f1 = al_at(sv, 4);
    let m = al_at(sv, 5);
    let u = ((m & 255) | (((m >> 10) & 255) | ((m >> 20) & 255)));
    let u1 = (u | ((g0 & 255) | (((g0 >> 10) & 255) | (((g0 >> 20) & 255) | ((g0 >> 30) & 255)))));
    let u2 = (u1 | ((g1 & 255) | (((g1 >> 10) & 255) | (((g1 >> 20) & 255) | ((g1 >> 30) & 255)))));
    let u3 = (u2 | ((f0 & 255) | (((f0 >> 10) & 255) | (((f0 >> 20) & 255) | ((f0 >> 30) & 255)))));
    (u3 | ((f1 & 255) | (((f1 >> 10) & 255) | (((f1 >> 20) & 255) | ((f1 >> 30) & 255)))))
}

/// Exact equality of two 8-element function summaries.
pub fn xav_a64_sa_sum_eq_p(a: Vec<Val>, b: Vec<Val>) -> bool {
    (
        (al_at(a, 0) == al_at(b, 0)) &&
        (
            (al_at(a, 1) == al_at(b, 1)) &&
            (
                (al_at(a, 2) == al_at(b, 2)) &&
                (
                    (al_at(a, 3) == al_at(b, 3)) &&
                    (
                        (al_at(a, 4) == al_at(b, 4)) &&
                        ((al_at(a, 5) == al_at(b, 5)) && ((al_at(a, 6) == al_at(b, 6)) && (al_at(a, 7) == al_at(b, 7))))
                    )
                )
            )
        )
    )
}

/// True when an 8-element function summary is completely empty (all provenance & TC-read words zero).
pub fn xav_a64_sa_sum_zero_p(s: Vec<Val>) -> bool {
    (
        (al_at(s, 0) == 0) &&
        (
            (al_at(s, 1) == 0) &&
            (
                (al_at(s, 2) == 0) &&
                ((al_at(s, 3) == 0) && ((al_at(s, 4) == 0) && ((al_at(s, 5) == 0) && (al_at(s, 7) == 0))))
            )
        )
    )
}

/// Enqueue callers `cs` not yet in `fpfns` onto FIFO tail `qb`.
// local
fn xav_a64_sa_fp_enq(cs: Vec<Val>, qb: Vec<Val>, fpfns: XaiStrSet) -> (Vec<Val>, XaiStrSet) {
    if cs.is_none() {
        (qb, fpfns)
    } else {
        let c = head(cs);
        if fpfns.contains_key(c) {
            xav_a64_sa_fp_enq(tail(cs), qb, fpfns)
        } else {
            xav_a64_sa_fp_enq(tail(cs), cons(c, qb), map_put(fpfns, c, true))
        }
    }
}

/// Transitive backward BFS along `callers` expanding `fpfns` to every function that directly or transitively touches FP.
pub fn xav_a64_sa_fp_bfs(qf: Vec<Val>, qb: Vec<Val>, callers: HashMap<Val, Val>, fpfns: XaiStrSet) -> XaiStrSet {
    if (qf.is_none() && qb.is_none()) {
        fpfns
    } else if qf.is_none() {
        xav_a64_sa_fp_bfs(reverse(qb), None, callers, fpfns)
    } else {
        let (qb1, fp1) = xav_a64_sa_fp_enq(al_map_get_or(callers, head(qf), None), qb, fpfns);
        xav_a64_sa_fp_bfs(tail(qf), qb1, callers, fp1)
    }
}

/// Enqueue every name in `ns` that is in `cfgm` and not yet in `inq` onto FIFO tail `qb`.
pub fn xav_a64_sa_wl_enq(ns: Vec<Val>, cfgm: HashMap<Val, Val>, qb: Vec<Val>, inq: XaiStrSet) -> (Vec<Val>, XaiStrSet) {
    if ns.is_none() {
        (qb, inq)
    } else {
        let c = head(ns);
        if (inq.contains_key(c) || (!cfgm.contains_key(c))) {
            xav_a64_sa_wl_enq(tail(ns), cfgm, qb, inq)
        } else {
            xav_a64_sa_wl_enq(tail(ns), cfgm, cons(c, qb), map_put(inq, c, true))
        }
    }
}

/// True when `xav-a64-step-mv-flags` must run for `ins` given `f0b`, `is-call`, and `ctx`.
pub fn xav_a64_mv_flags_active_p(op: Val, ins: Vec<Val>, f0b: i64, is_call: bool, ctx: Vec<Val>) -> bool {
    if (!((f0b & 65536) == 0)) {
        true
    } else {
        al_or(
            if al_truthy(&(al_at(ctx, 7))) {
                if al_truthy(&(is_call)) {
                    is_call
                } else {
                    ((al_eq(op, sym("str-x")) || al_eq(op, sym("stur-x"))) && (xav_i2(ins) == 28))
                }
            } else {
                None
            },
            || if al_truthy(&(al_at(ctx, 8))) {
                if al_truthy(&(is_call)) {
                    is_call
                } else {
                    (
                        al_eq(op, sym("ldp-post")) ||
                        (
                            ((al_eq(op, sym("str-x")) || al_eq(op, sym("stur-x"))) && (xav_i2(ins) == 28)) ||
                            (
                                (
                                    (al_eq(op, sym("ldr-x")) || al_eq(op, sym("ldur-x"))) &&
                                    ((xav_i2(ins) == 29) && (xav_i3(ins) == 0))
                                ) ||
                                (((f0b >> 10) & 31) < 30)
                            )
                        )
                    )
                }
            } else {
                None
            }
        )
    }
}

/// True when a key `k` of word map `m` with a bit of `bit` set overlaps the byte span `[lo, hi)` (an unordered map-fold).
pub fn xav_a64_word_bit_overlap_p(m: XaiIntIntMap, lo: i64, hi: i64, bit: i64) -> bool {
    if (m.len() > 0) {
        al_map_fold((|acc: bool, k: i64, v| -> bool {
            if al_truthy(&(acc)) {
                acc
            } else {
                ((k < hi) && ((al_wrap((k + 8)) > lo) && (!((v & bit) == 0))))
            }
        }), None, m)
    } else {
        None
    }
}

/// Return the byte width read by GPR or FP/SIMD load `op` (a pair counts both registers), or 0 for any other op.
pub fn xav_a64_load_width(op: Val) -> i64 {
    let __xar_case_k = op;
    if __xar_case_k == sym("ldr-x") || __xar_case_k == sym("ldur-x") || __xar_case_k == sym("ldar-x") || __xar_case_k == sym("ldaxr-x") || __xar_case_k == sym("ldr-d") || __xar_case_k == sym("ldur-d") || __xar_case_k == sym("ldr-rx") || __xar_case_k == sym("ldr-rd") {
        8
    } else if __xar_case_k == sym("ldr-w") || __xar_case_k == sym("ldur-w") || __xar_case_k == sym("ldrsw-x") || __xar_case_k == sym("ldursw-x") || __xar_case_k == sym("ldar-w") || __xar_case_k == sym("ldaxr-w") || __xar_case_k == sym("ldr-s") || __xar_case_k == sym("ldur-s") || __xar_case_k == sym("ldr-rw") || __xar_case_k == sym("ldrsw-rx") || __xar_case_k == sym("ldr-rs") {
        4
    } else if __xar_case_k == sym("ldr-h") || __xar_case_k == sym("ldur-h") || __xar_case_k == sym("ldrsh-x") || __xar_case_k == sym("ldursh-x") || __xar_case_k == sym("ldar-h") || __xar_case_k == sym("ldaxr-h") || __xar_case_k == sym("ldr-rh") || __xar_case_k == sym("ldrsh-rx") {
        2
    } else if __xar_case_k == sym("ldr-b") || __xar_case_k == sym("ldur-b") || __xar_case_k == sym("ldrsb-x") || __xar_case_k == sym("ldursb-x") || __xar_case_k == sym("ldar-b") || __xar_case_k == sym("ldaxr-b") || __xar_case_k == sym("ldr-rb") || __xar_case_k == sym("ldrsb-rx") {
        1
    } else if __xar_case_k == sym("ldr-q") || __xar_case_k == sym("ldur-q") || __xar_case_k == sym("ldr-rq") || __xar_case_k == sym("ldp-off") || __xar_case_k == sym("ldp-post") || __xar_case_k == sym("ldp-d-off") {
        16
    } else if __xar_case_k == sym("ldp-q-off") {
        32
    } else {
        0
    }
}

/// Return the immediate byte offset of a non-register-offset load `ins` (0 for `ldar`/`ldaxr`/`ldp-post`).
pub fn xav_a64_load_off(ins: Vec<Val>) -> i64 {
    let __xar_case_k = head(ins);
    if __xar_case_k == sym("ldp-off") || __xar_case_k == sym("ldp-d-off") {
        al_wrap((8 * xav_i4(ins)))
    } else if __xar_case_k == sym("ldp-q-off") {
        al_wrap((16 * xav_i4(ins)))
    } else if __xar_case_k == sym("ldp-post") || __xar_case_k == sym("ldar-x") || __xar_case_k == sym("ldar-w") || __xar_case_k == sym("ldar-h") || __xar_case_k == sym("ldar-b") || __xar_case_k == sym("ldaxr-x") || __xar_case_k == sym("ldaxr-w") || __xar_case_k == sym("ldaxr-h") || __xar_case_k == sym("ldaxr-b") {
        0
    } else {
        xav_i3(ins)
    }
}

/// Marker value in `consts` (slot 13) of a register holding a local code label address from `adr-lbl` (a catch
/// handler); a far-negative fixnum, so arithmetic with it never yields an accepted offset or size.
pub fn xav_a64_code_lbl_mark() -> i64 {
    -1152921504606846975
}

/// True when register rt may be stored into catch record field f (byte offset): 0 the previous catch top (catch-top
/// provenance), 8 the frame pointer x29, 16 a stack pointer, 24 a local code label (the handler).
pub fn xav_a64_crec_field_ok_p(rt: i64, f: i64, st: Vec<Val>) -> bool {
    if (f == 0) {
        ((rt < 31) && (!((al_at(st, 17) & xav_bit(rt)) == 0)))
    } else if (f == 8) {
        (rt == 29)
    } else if (f == 16) {
        (al_at(st, 15)).contains_key(rt)
    } else if (f == 24) {
        ((al_at(st, 13)).contains_key(rt) && ((al_at(st, 13)).get(rt) == xav_a64_code_lbl_mark()))
    } else {
        None
    }
}

/// True when store ins writes catch record fields from field offset f only with verified values: one `str-x` field,
/// or an `stp-off` pair ({previous top, x29} at field 0 or {sp, handler} at field 16).
pub fn xav_a64_crec_store_ok_p(ins: Vec<Val>, f: i64, st: Vec<Val>) -> bool {
    if al_eq(head(ins), sym("str-x")) {
        xav_a64_crec_field_ok_p(xav_i1(ins), f, st)
    } else if al_eq(head(ins), sym("stp-off")) {
        al_or(
            if (f == 0) {
                if al_truthy(&(xav_a64_crec_field_ok_p(xav_i1(ins), 0, st))) {
                    xav_a64_crec_field_ok_p(xav_i2(ins), 8, st)
                } else {
                    None
                }
            } else {
                None
            },
            || if (f == 16) {
                if al_truthy(&(xav_a64_crec_field_ok_p(xav_i1(ins), 16, st))) {
                    xav_a64_crec_field_ok_p(xav_i2(ins), 24, st)
                } else {
                    None
                }
            } else {
                None
            }
        )
    } else {
        None
    }
}

/// True when a store to the catch top [x28 + 208] installs a verified catch record, restores a previous catch top or
/// installs the TC initial catch frame (x28 + 8704).
pub fn xav_a64_catch_top_src_ok_p(ins: Vec<Val>, st: Vec<Val>) -> bool {
    let rt = xav_i1(ins);
    (
        al_eq(head(ins), sym("str-x")) &&
        (
            (rt < 31) &&
            (
                (!(((al_at(st, 17) | al_at(st, 19)) & xav_bit(rt)) == 0)) ||
                ((al_at(st, 14)).contains_key(rt) && ((al_at(st, 14)).get(rt) == 8704))
            )
        )
    )
}

/// True when storing GPR `rt` to the catch top would install a new record (a verified record or the TC initial catch
/// frame), as opposed to restoring a previous catch top.
pub fn xav_a64_crec_install_src_p(rt: i64, st: Vec<Val>) -> bool {
    (
        (rt < 31) &&
        (
            (!((al_at(st, 19) & xav_bit(rt)) == 0)) ||
            ((al_at(st, 14)).contains_key(rt) && ((al_at(st, 14)).get(rt) == 8704))
        )
    )
}

