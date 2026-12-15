// [Alien pure view (rust) | 111 fns, 0 structs | 3 effectful]
// Alien `int` is an exact integer; this Rust view spells it i128 (AlienInt): int arithmetic is checked and
// panics past the i128 range, and an integer literal outside it is a compile error.
pub type AlienInt = i128;
pub fn al_int_add(a: impl Into<AlienInt>, b: impl Into<AlienInt>) -> AlienInt {
    a.into().checked_add(b.into()).expect("Alien int overflow: exceeds the Rust view's i128 range")
}
pub fn al_int_sub(a: impl Into<AlienInt>, b: impl Into<AlienInt>) -> AlienInt {
    a.into().checked_sub(b.into()).expect("Alien int overflow: exceeds the Rust view's i128 range")
}
pub fn al_int_mul(a: impl Into<AlienInt>, b: impl Into<AlienInt>) -> AlienInt {
    a.into().checked_mul(b.into()).expect("Alien int overflow: exceeds the Rust view's i128 range")
}
// Alien `num` is any number: an exact integer or an f64; mixing the two in arithmetic or a comparison panics,
// as Alien raises a type error.
#[derive(Debug, Clone, Copy, PartialEq)]
pub enum AlienNum {
    Int(AlienInt),
    F64(f64),
}
impl From<i32> for AlienNum {
    fn from(x: i32) -> Self {
        AlienNum::Int(x as AlienInt)
    }
}
impl From<i64> for AlienNum {
    fn from(x: i64) -> Self {
        AlienNum::Int(x as AlienInt)
    }
}
impl From<i128> for AlienNum {
    fn from(x: i128) -> Self {
        AlienNum::Int(x)
    }
}
impl From<f64> for AlienNum {
    fn from(x: f64) -> Self {
        AlienNum::F64(x)
    }
}
impl PartialOrd for AlienNum {
    fn partial_cmp(&self, o: &Self) -> Option<std::cmp::Ordering> {
        match (self, o) {
            (AlienNum::Int(a), AlienNum::Int(b)) => a.partial_cmp(b),
            (AlienNum::F64(a), AlienNum::F64(b)) => a.partial_cmp(b),
            _ => panic!("Alien num comparison: cannot mix int and f64"),
        }
    }
}
impl std::fmt::Display for AlienNum {
    fn fmt(&self, f: &mut std::fmt::Formatter<'_>) -> std::fmt::Result {
        match self {
            AlienNum::Int(v) => write!(f, "{}", v),
            AlienNum::F64(v) => write!(f, "{:?}", v),
        }
    }
}
pub fn al_num_from<T: Into<AlienNum>>(x: T) -> AlienNum {
    x.into()
}
pub fn al_num_arith(a: AlienNum, b: AlienNum, op: char) -> AlienNum {
    match (a, b) {
        (AlienNum::Int(x), AlienNum::Int(y)) => AlienNum::Int(match op { '+' => al_int_add(x, y), '-' => al_int_sub(x, y), _ => al_int_mul(x, y) }),
        (AlienNum::F64(x), AlienNum::F64(y)) => AlienNum::F64(match op { '+' => x + y, '-' => x - y, _ => x * y }),
        _ => panic!("Alien num arithmetic: cannot mix int and f64 (Alien raises a type error)"),
    }
}
pub fn al_num_add(a: impl Into<AlienNum>, b: impl Into<AlienNum>) -> AlienNum {
    al_num_arith(a.into(), b.into(), '+')
}
impl std::ops::Add for AlienNum {
    type Output = AlienNum;
    fn add(self, o: AlienNum) -> AlienNum {
        al_num_arith(self, o, '+')
    }
}
pub fn al_num_sub(a: impl Into<AlienNum>, b: impl Into<AlienNum>) -> AlienNum {
    al_num_arith(a.into(), b.into(), '-')
}
impl std::ops::Sub for AlienNum {
    type Output = AlienNum;
    fn sub(self, o: AlienNum) -> AlienNum {
        al_num_arith(self, o, '-')
    }
}
pub fn al_num_mul(a: impl Into<AlienNum>, b: impl Into<AlienNum>) -> AlienNum {
    al_num_arith(a.into(), b.into(), '*')
}
impl std::ops::Mul for AlienNum {
    type Output = AlienNum;
    fn mul(self, o: AlienNum) -> AlienNum {
        al_num_arith(self, o, '*')
    }
}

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
fn al_mod(a: i64, b: i64) -> i64 { let m = a % b; if m != 0 && ((m < 0) != (b < 0)) { m + b } else { m } } // floored
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Inline fast-path macro for `xav-amir-step-fpm-fast`: uses precomputed `bare` (`xav-fpm-bare-p fpm`) to avoid
/// redundant `fpm` probes and 10-arg calls on ~85% of instructions.
// macro
pub fn xav_amir_step_fpm_inline(ins: Val, prev_ins: Val, op: Val, rsp: Val, framed: Val, fpm: Val, bare: Val, l2b: Val, rmask: Val, wmask: Val, code_lbls: Val, nhr_cs3: Val) -> Val {
    vec![sym("if"), vec![sym("and"), bare, vec![sym("fx="), nhr_cs3, 0], vec![sym("not"), vec![sym("or"), vec![sym("fx="), op, 15], vec![sym("fx="), op, 16], vec![sym("fx="), op, 53], vec![sym("fx="), op, 70], vec![sym("fx="), op, 76], vec![sym("fx="), op, 148], vec![sym("and"), vec![sym("fx="), op, 1], vec![sym("let"), vec![vec![sym("_s"), vec![sym("xav-i2"), ins]]], vec![sym("or"), vec![sym("fx="), sym("_s"), 4], vec![sym("fx="), sym("_s"), 5]]]], vec![sym("and"), vec![sym("fx="), op, 14], vec![sym("let"), vec![vec![sym("_b"), vec![sym("xav-i2"), ins]]], vec![sym("or"), vec![sym("fx="), sym("_b"), 4], vec![sym("fx="), sym("_b"), 5]]]], vec![sym("and"), vec![sym("not"), vec![sym("fx="), wmask, 0]], vec![sym("not"), vec![sym("fx="), vec![sym("fxand"), rmask, 48], 0]]]]]], fpm, vec![sym("xav-amir-step-fpm-fast"), ins, prev_ins, rsp, framed, fpm, l2b, rmask, wmask, code_lbls, nhr_cs3]]
}

/// Final post-state of `ins` stepped from `st` with the stage fields given, built in ONE allocation with three folds:
/// every GPR holding a local code label or exact label address (fpm keys 36, 37) turns raw (kind 2, no non-fixnum,
/// header, fixnum, untag or `cd.ptr60` proof: a code address is never an Alien value), the unsigned bound step when `sw` bit 32
/// asks for it (xav-ubnd-step-inst), and the closure CFI words when bit 33 does (xav-amir-cfi-words, computed from the
/// demoted kinds; otherwise the CFI slots of `st` carry over); `sw` packs the GPR read (bits 0..15) and write (bits
/// 16..31) masks of `ins`; when its bit 34 is clear, `st` itself if every slot is unchanged.
pub fn xav_amir_mk_stf(ins: Vec<Val>, prev_ins: Val, st: XaiAmirSt, sw: i64, l2b: XaiStrIntMap, code_lbls: XaiStrSet, rsp: i64, nslots: i64, flags: i64, amask: i64, r12b: i64, vk: i64, rslots: XaiRslotsMap, soffs: Val, aux: i64, nfx: i64, fpm: XaiFpMap, ubnds: XaiIntIntMap, um: i64, cd: i64) -> XaiAmirSt {
    let op_f = head(ins);
    let cd_2 = (if (op_f == 263) { (cd | 144115188075855872) } else { (if (((op_f >= 10) && (op_f <= 13)) ||
        ((op_f >= 22) && (op_f <= 33)) ||
        (op_f == 9) ||
        (op_f == 59) ||
        (op_f == 61) ||
        (op_f == 69) ||
        (op_f == 91) ||
        (op_f == 163) ||
        (op_f == 266)) { (cd & (144115188075855872 ^ -1)) } else { cd }) });
    let m = if al_truthy(&(xav_fpm_bare_p(fpm))) {
        0
    } else {
        (al_map_get_or(fpm, 36, 0) | al_map_get_or(fpm, 37, 0))
    };
    if ((m == 0) && ((sw & 12884901888) == 0)) {
        if (((sw & 17179869184) == 0) &&
            (aux == al_at(st, 8)) &&
            (vk == al_at(st, 5)) &&
            (rsp == al_at(st, 0)) &&
            (flags == al_at(st, 2)) &&
            al_eq(fpm, al_at(st, 10)) &&
            al_eq(rslots, al_at(st, 6)) &&
            (cd_2 == al_at(st, 13)) &&
            (amask == al_at(st, 3)) &&
            (r12b == al_at(st, 4)) &&
            (nfx == al_at(st, 9)) &&
            (nslots == al_at(st, 1)) &&
            al_eq(soffs, al_at(st, 7)) &&
            al_eq(ubnds, al_at(st, 11)) &&
            (um == al_at(st, 12))) {
            st
        } else {
            vec![
                rsp,
                nslots,
                flags,
                amask,
                r12b,
                vk,
                rslots,
                soffs,
                aux,
                nfx,
                fpm,
                ubnds,
                um,
                cd_2,
                al_at(st, 14),
                al_at(st, 15),
                al_at(st, 16),
                al_at(st, 17)
            ]
        }
    } else {
        let keep = ((m ^ 65535) & 65535);
        let vk1 = (if (m == 0) { vk } else { xav_vk_clobber_mask_loop(vk, m, 0) });
        let aux1 = if (m == 0) {
            aux
        } else {
            xav_amir_pack_aux((aux & keep), ((aux >> 16) & keep), ((aux >> 32) & keep))
        };
        let nfx1 = (if (m == 0) { nfx } else { xav_nfx_clr_mask(nfx, m) });
        let cd1 = (if (m == 0) { cd_2 } else { xav_cd_clr_ptr60(cd_2, m) });
        let (ub1, um1) = (if ((sw & 4294967296) == 0) { (ubnds, um) } else { xav_ubnd_step_inst(ins, ubnds, um) });
        let (a, b, cm, ce) = if ((sw & 8589934592) == 0) {
    (al_at(st, 14), al_at(st, 15), al_at(st, 16), al_at(st, 17))
} else {
    xav_amir_cfi_words(ins, prev_ins, st, sw, ((aux1 >> 16) & 65535), vk1, l2b, code_lbls)
};
        if (((sw & 17179869184) == 0) &&
            (aux1 == al_at(st, 8)) &&
            (vk1 == al_at(st, 5)) &&
            (a == al_at(st, 14)) &&
            (b == al_at(st, 15)) &&
            (rsp == al_at(st, 0)) &&
            (flags == al_at(st, 2)) &&
            al_eq(fpm, al_at(st, 10)) &&
            al_eq(rslots, al_at(st, 6)) &&
            al_eq(cm, al_at(st, 16)) &&
            (cd1 == al_at(st, 13)) &&
            (amask == al_at(st, 3)) &&
            (r12b == al_at(st, 4)) &&
            (nfx1 == al_at(st, 9)) &&
            (nslots == al_at(st, 1)) &&
            al_eq(soffs, al_at(st, 7)) &&
            al_eq(ub1, al_at(st, 11)) &&
            (um1 == al_at(st, 12)) &&
            (ce == al_at(st, 17))) {
            st
        } else {
            vec![
                rsp,
                nslots,
                flags,
                amask,
                r12b,
                vk1,
                rslots,
                soffs,
                aux1,
                nfx1,
                fpm,
                ub1,
                um1,
                cd1,
                a,
                b,
                cm,
                ce
            ]
        }
    }
}

/// xav-amir-mk-stf over the stage fields of a state `nst` (a stage that kept `st` or built `nst` with xav-amir-mk-st),
/// reusing `st` when nothing changed.
pub fn xav_amir_st_fin(ins: Vec<Val>, prev_ins: Val, st: XaiAmirSt, sw: i64, l2b: XaiStrIntMap, code_lbls: XaiStrSet, nst: XaiAmirSt) -> XaiAmirSt {
    xav_amir_mk_stf(ins, prev_ins, st, (sw & -17179869185), l2b, code_lbls, al_at(nst, 0), al_at(nst, 1), al_at(nst, 2), al_at(nst, 3), al_at(nst, 4), al_at(nst, 5), al_at(nst, 6), al_at(nst, 7), al_at(nst, 8), al_at(nst, 9), al_at(nst, 10), al_at(nst, 11), al_at(nst, 12), al_at(nst, 13))
}

/// Compute updated `fpm` across one instruction, bypassing all 5 provenance/label helpers in O(1) when `fpm` is empty
/// but for key 40 and `ins` cannot introduce a frame, TC, code-label, or no-heap-regs entry.
// local
fn xav_amir_step_fpm_fast(ins: Vec<Val>, prev_ins: Val, rsp: i64, framed: bool, fpm: XaiFpMap, l2b: XaiStrIntMap, rmask: i64, wmask: i64, code_lbls: XaiStrSet, nhr_cs3: i64) -> XaiFpMap {
    let op = head(ins);
    if (al_truthy(&(xav_fpm_bare_p(fpm))) &&
        (nhr_cs3 == 0) &&
        (!((op == 15) ||
            (op == 16) ||
            (op == 53) ||
            (op == 70) ||
            (op == 76) ||
            (op == 148) ||
            ((op == 1) &&
                al_truthy(&({
                    let s = xav_i2(ins);
                    ((s == 4) || (s == 5))
                }))) ||
            ((op == 14) &&
                al_truthy(&({
                    let b = xav_i2(ins);
                    ((b == 4) || (b == 5))
                }))) ||
            ((!(wmask == 0)) && (!((rmask & 48) == 0)))))) {
        fpm
    } else {
        let fpm0 = xav_amir_llbl_step(
            ins,
            prev_ins,
            fpm,
            xav_amir_cstack_step(
                ins,
                fpm,
                xav_amir_cslot_fill_step(
                    ins,
                    prev_ins,
                    rsp,
                    fpm,
                    xav_step_fpm(ins, rsp, framed, xav_amir_pair_fpm(ins, prev_ins, fpm), rmask, wmask)
                )
            ),
            l2b,
            rmask,
            wmask,
            code_lbls
        );
        if (!(nhr_cs3 == 0)) {
            map_put(fpm0, 39, nhr_cs3)
        } else if ((fpm0.len() > 0) && fpm0.contains_key(39)) {
            map_del(fpm0, 39)
        } else {
            fpm0
        }
    }
}

/// True when a register of an XMM SIB load (196 / 197 / 210; base `b`, index `i`) carries a frame, thread-context or local
/// code label mark: the load, at an offset no pass can bound, could move a protected word into an XMM register, which
/// no mark follows (op 95's XMM escape checks, for an unknown offset).
pub fn xav_amir_xidx_taint_p(fpm: XaiFpMap, rsp: i64, framed: bool, b: i64, i: i64) -> bool {
    if (!((xav_fp_base_ea(b, rsp, framed, fpm)).is_none())) {
        true
    } else {
        if (!((xav_fp_base_ea(i, rsp, framed, fpm)).is_none())) {
            true
        } else {
            if (!((xav_fpm_tc_prov(fpm, b)).is_none())) {
                true
            } else {
                if (!((xav_fpm_tc_prov(fpm, i)).is_none())) {
                    true
                } else {
                    al_or(xav_amir_llbl_reg_p(fpm, b), || xav_amir_llbl_reg_p(fpm, i))
                }
            }
        }
    }
}

/// Return incoming Tier-2 stack-argument byte count for `fn-name` from `rt-tbls` slot 15 (0 when absent).
// local
fn xav_amir_fn_t2_in_b(rt_tbls: Val, fn_name: String) -> i64 {
    if (vecp(rt_tbls) && (rt_tbls.len() >= 22)) {
        al_at(rt_tbls, 20)
    } else {
        let m = xav_rt_tbl(rt_tbls, 15, None);
        if ((!m.is_none()) && m.contains_key(fn_name)) {
            m.get(fn_name)
        } else {
            0
        }
    }
}

/// True when load `ins` (GPR, XMM or SIB; `mkind`, `base`, `disp`, `width` from xav-amir-mem-info) may read a saved
/// frame link, a stack address that no frame map follows: the own saved rbp `[entry-8, entry)` while rbp is saved, any
/// word of the caller's frame above the return address outside the verified `[8, 8 + t2-in-b)` Tier-2 incoming
/// stack-argument window (it holds the caller's saved rbp, and a runtime caller's frame may hold any stack address), or
/// either through a frame address of unknown offset or a SIB frame base or index.
// local
fn xav_amir_link_load_p(ins: Vec<Val>, mkind: i64, base: i64, disp: i64, width: i64, rsp: i64, framed: bool, rbp_saved: bool, fpm: XaiFpMap, t2_in_b: i64) -> bool {
    if (mkind == 6) {
        (
            (!((xav_fp_base_ea(base, rsp, framed, fpm)).is_none())) ||
            (!((xav_fp_base_ea(xav_i3(ins), rsp, framed, fpm)).is_none()))
        )
    } else if (!((mkind == 1) || (mkind == 2))) {
        None
    } else {
        let be = xav_fp_base_ea(base, rsp, framed, fpm);
        if be.is_none() {
            None
        } else if (!numberp(be)) {
            true
        } else {
            let lo = al_wrap((be + disp));
            let hi = al_wrap((lo + width));
            if ((hi > 8) && ((lo < 8) || (hi > al_wrap((8 + t2_in_b))))) {
                true
            } else {
                (if al_truthy(&(rbp_saved)) { ((lo < 0) && (hi > -8)) } else { None })
            }
        }
    }
}

/// Frame map after `ins` (`f`, from xav-amir-step-fpm-inline) with the frame-link taint: a GPR load or GPR SIB load that
/// may read a saved frame link (xav-amir-link-load-p) makes its destination a frame address of unknown offset, so the
/// loaded word can be neither written through, stored, pushed, passed, returned nor moved into an XMM register.
// local
fn xav_amir_link_taint_fpm(f: XaiFpMap, ins: Vec<Val>, op: i64, mkind: i64, base: i64, disp: i64, width: i64, rsp: i64, framed: bool, rbp_saved: bool, fpm: XaiFpMap, t2_in_b: i64) -> XaiFpMap {
    if (((mkind == 1) || ((mkind == 6) && (!((op == 196) || (op == 197) || (op == 210))))) &&
        (!(xav_i1(ins) == 4)) &&
        (!(xav_i1(ins) == 5)) &&
        al_truthy(&(xav_amir_link_load_p(ins, mkind, base, disp, width, rsp, framed, rbp_saved, fpm, t2_in_b)))) {
        map_put(f, xav_i1(ins), sym("raw"))
    } else {
        f
    }
}

/// Step one AIR MIR instruction, enforcing CFG, stack balance and R1-R4 invariants: (values ok post-state err), the
/// post-state complete (local code label demotion, and the unsigned bounds and closure CFI words when `need` bits 0
/// and 1 ask for them, all folded into one allocation by xav-amir-mk-stf).
pub fn xav_amir_step_inst(ins: Vec<Val>, prev_ins: Val, prev_vk: i64, prev_aux: i64, prev_nfx: i64, st: XaiAmirSt, fn_name: String, idx: i64, meta_ngc: Val, is_jtbl_last: bool, l2b: XaiStrIntMap, rt_tbls: Val, code_lbls: XaiStrSet, need: i64) -> Val {
    if ((!((al_at(st, 13) & 144115188075855872) == 0)) &&
        al_truthy(&({
            let op0 = head(ins);
            ((op0 == 5) || ((op0 == 6) || ((op0 == 76) || (op0 == 140))))
        })) &&
        al_truthy(&({
            let cc0 = xav_i1(ins);
            (!((cc0 == "b") || (cc0 == "ae")))
        }))) {
        (None, st, concat(fn_name, "@", idx.to_string(), ": condition code '", xav_i1(ins).to_string(), "' reads non-CF flag after bt-rr (op 263)"))
    } else {
        let op = head(ins);
        let rsp = al_at(st, 0);
        let nslots = al_at(st, 1);
        let flags = al_at(st, 2);
        let rslots = al_at(st, 6);
        let soffs = al_at(st, 7);
        let fpm = al_at(st, 10);
        let framed = xav_flag_pm(flags, 1);
        let has_pushi = xav_flag_pm(flags, 2);
        let rbp_saved = xav_flag_pm(flags, 4);
        let (rmask, wmask, _xrm, _xwm) = xav_amir_rw_masks(ins);
        let (mkind, base, disp, width) = xav_amir_mem_info(ins);
        let sw = (((rmask & 65535) | al_wrap(((wmask & 65535) << 16))) | (al_wrap(((need & 3) << 32)) | 17179869184));
        let is_wr = ((mkind == 3) || ((mkind == 4) || (mkind == 5)));
        let is_flt = (mkind == 5);
        let is_sib_wr = (mkind == 7);
        let is_bd = ((mkind >= 1) && (mkind <= 5));
        let be = if (al_truthy(&(is_bd)) || al_truthy(&(is_sib_wr))) {
            xav_fp_base_ea(base, rsp, framed, fpm)
        } else {
            None
        };
        let fb = numberp(be);
        let fea = (if al_truthy(&(fb)) { al_wrap((be + disp)) } else { 0 });
        let rbp_off = al_wrap((fea + 8));
        let rbp_end = al_wrap((rbp_off + width));
        let gc_lo = al_wrap((-8 * al_wrap((nslots + 1))));
        let nhi = (if (xav_hi(flags) > nslots) { xav_hi(flags) } else { nslots });
        let gc_hi = al_wrap((-8 * al_wrap((nhi + 1))));
        let is_uncounted_cs_save = if al_truthy(&(framed)) {
            if al_truthy(&(has_pushi)) {
                if (nslots == 0) {
                    if (op == 3) {
                        if (base == 5) {
                            if (disp < 0) {
                                {
                                    let sreg = xav_i3(ins);
                                    (
                                        (
                                            (!(xav_amir_cs_saved_bit(sreg) == 0)) &&
                                            (
                                                (!(al_truthy(&(xav_flag_pm(flags, xav_amir_cs_saved_bit(sreg)))))) &&
                                                (!(al_truthy(&(xav_flag_pm(flags, xav_amir_cs_dirty_bit(sreg))))))
                                            )
                                        ) ||
                                        (
                                            ((sreg == 12) || (sreg == 13)) &&
                                            (
                                                (disp == xav_amir_nhr_exp_off(fpm, sreg)) &&
                                                (
                                                    (!(disp == 0)) &&
                                                    (
                                                        (!(al_truthy(&(xav_amir_nhr_saved_p(fpm, sreg))))) &&
                                                        (!(al_truthy(&(xav_amir_nhr_reg_dirty_p(fpm, sreg)))))
                                                    )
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
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        };
        if ((op == 46) || (op == 47) || (op == 48) || (op == 49) || (op == 50)) {
            (None, st, concat(fn_name, "@", idx.to_string(), ": data pseudo-op ", op.to_string(), " reached by control flow"))
        } else if ((op == 142) && al_eq(xav_i1(ins), 5) && al_eq(xav_i2(ins), -8)) {
            let (cok, cst, cerr) = xav_amir_count_store(ins, st, fn_name, idx);
            if al_truthy(&(cok)) {
                (true, xav_amir_st_fin(ins, prev_ins, st, sw, l2b, code_lbls, cst), None)
            } else {
                (None, cst, cerr)
            }
        } else if (al_truthy(&(xav_flag_pm(flags, 1024))) &&
            al_truthy(&(framed)) &&
            ((mkind == 1) || (mkind == 2) || (op == 72) || (op == 73) || (op == 74)) &&
            al_truthy(&(fb)) &&
            (meta_ngc > 0) &&
            al_truthy(&(xav_amir_uninit_gc_read_p(rslots, rbp_off, width, meta_ngc)))) {
            (None, st, concat(fn_name, "@", idx.to_string(), ": read of a GC slot never written or left unscanned across a GC call"))
        } else if (al_truthy(&(xav_flag_pm(flags, 1024))) &&
            al_truthy(&(framed)) &&
            (op == 19) &&
            (meta_ngc > 0) &&
            al_truthy(&(xav_amir_uninit_gc_read_p(rslots, al_wrap((rsp + 8)), 8, meta_ngc)))) {
            (None, st, concat(fn_name, "@", idx.to_string(), ": read of a GC slot never written or left unscanned across a GC call"))
        } else if (al_truthy(&(xav_flag_pm(flags, 1024))) &&
            al_truthy(&(framed)) &&
            (meta_ngc > 0) &&
            (!((xav_amir_uncounted_gc_addr_off(ins, rsp, framed, fpm, meta_ngc, gc_lo)).is_none()))) {
            let loff = xav_amir_uncounted_gc_addr_off(ins, rsp, framed, fpm, meta_ngc, gc_lo);
            (None, st, concat(fn_name, "@", idx.to_string(), ": address of GC slot [rbp", loff.to_string(), "] escapes outside the counted window (nslots=", nslots.to_string(), ")"))
        } else if ((mkind == 2) &&
            (fpm.len() > 0) &&
            al_truthy(&(xav_fpm_tc_stack_load_p(fpm, base, disp, width)))) {
            (None, st, concat(fn_name, "@", idx.to_string(), ": frame-derived address escapes into an XMM register"))
        } else if ((mkind == 2) && (fpm.len() > 0) && al_truthy(&(xav_fpm_tc_ptr_load_p(fpm, base, disp, width)))) {
            (None, st, concat(fn_name, "@", idx.to_string(), ": thread-context address escapes into an XMM register"))
        } else if ((mkind == 2) &&
            (fpm.len() > 0) &&
            (al_truthy(&(xav_amir_llbl_reg_p(fpm, base))) ||
                al_truthy(&(xav_tc_handler_load_p(xav_fpm_tc_prov(fpm, base), disp, width))))) {
            (None, st, concat(fn_name, "@", idx.to_string(), ": local code label escapes into an XMM register"))
        } else if (((op == 196) || (op == 197) || (op == 210)) &&
            al_truthy(&(xav_amir_xidx_taint_p(fpm, rsp, framed, xav_i2(ins), xav_i3(ins))))) {
            (None, st, concat(fn_name, "@", idx.to_string(), ": frame, thread-context or code-label word escapes into an XMM register"))
        } else if (al_truthy(&(is_sib_wr)) && (!be.is_none())) {
            (None, st, concat(fn_name, "@", idx.to_string(), ": forbidden SIB store via ", xav_reg_name(base)))
        } else if (al_truthy(&(is_sib_wr)) && (!((xav_fp_base_ea(xav_i2(ins), rsp, framed, fpm)).is_none()))) {
            (None, st, concat(fn_name, "@", idx.to_string(), ": forbidden SIB store with frame-derived index"))
        } else if (al_truthy(&(is_bd)) && (!al_truthy(&(framed))) && al_truthy(&(fb)) && (fea < rsp)) {
            (None, st, concat(fn_name, "@", idx.to_string(), ": unframed access [", xav_reg_name(base), "+", disp.to_string(), "] below rsp"))
        } else if (al_truthy(&(is_bd)) &&
            (!al_truthy(&(framed))) &&
            al_truthy(&(is_wr)) &&
            al_truthy(&(fb)) &&
            al_truthy(&(if al_truthy(&(rbp_saved)) {
                (al_wrap((fea + width)) > -8)
            } else {
                (al_wrap((fea + width)) > 0)
            }))) {
            (None, st, concat(fn_name, "@", idx.to_string(), ": unframed write overlaps saved rbp/caller frame"))
        } else if (al_truthy(&(is_bd)) && (!al_truthy(&(framed))) && al_truthy(&(is_wr)) && (base == 5)) {
            (None, st, concat(fn_name, "@", idx.to_string(), ": unframed write through caller [rbp+", disp.to_string(), "]"))
        } else if (al_truthy(&(is_bd)) &&
            (!al_truthy(&(framed))) &&
            al_truthy(&(is_wr)) &&
            al_truthy(&(fb)) &&
            (!soffs.is_none()) &&
            al_truthy(&(xav_amir_soffs_overlap_p(soffs, fea, al_wrap((fea + width)))))) {
            (None, st, concat(fn_name, "@", idx.to_string(), ": R3/R4 write overwrites saved callee-saved register slot"))
        } else if (al_truthy(&(is_bd)) &&
            (!al_truthy(&(framed))) &&
            ((mkind == 1) || (mkind == 2)) &&
            al_truthy(&(fb)) &&
            (!soffs.is_none()) &&
            al_truthy(&(xav_amir_soffs_r1213_overlap_p(soffs, fea, al_wrap((fea + width)))))) {
            (None, st, concat(fn_name, "@", idx.to_string(), ": R4 violation: unframed read of saved heap-register slot"))
        } else if (((mkind == 1) || (mkind == 2) || (mkind == 6)) &&
            (!(xav_amir_nhr_stack_read_err(ins, mkind, base, disp, width, be, rsp, framed, rbp_saved, soffs, fpm, rt_tbls, fn_name) == ""))) {
            (None, st, concat(fn_name, "@", idx.to_string(), ": ", xav_amir_nhr_stack_read_err(ins, mkind, base, disp, width, be, rsp, framed, rbp_saved, soffs, fpm, rt_tbls, fn_name)))
        } else if (al_truthy(&(is_wr)) && al_eq(be, sym("raw"))) {
            (None, st, concat(fn_name, "@", idx.to_string(), ": store through frame-derived address of unknown offset"))
        } else if (al_truthy(&(is_bd)) && al_truthy(&(framed)) && al_truthy(&(fb)) && (fea < rsp)) {
            (None, st, concat(fn_name, "@", idx.to_string(), ": frame access below current rsp"))
        } else if (al_truthy(&(is_bd)) &&
            al_truthy(&(framed)) &&
            al_truthy(&(is_wr)) &&
            al_truthy(&(fb)) &&
            (rbp_end > -8)) {
            (None, st, concat(fn_name, "@", idx.to_string(), ": R3/R4 write overlaps protected frame header/retaddr [rbp-8..+inf)"))
        } else if (al_truthy(&(is_bd)) &&
            al_truthy(&(framed)) &&
            al_truthy(&(is_wr)) &&
            al_truthy(&(fb)) &&
            (!al_truthy(&(is_uncounted_cs_save))) &&
            al_truthy(&(xav_amir_soffs_overlap_p(soffs, rbp_off, rbp_end)))) {
            (None, st, concat(fn_name, "@", idx.to_string(), ": R3/R4 write overwrites saved callee-saved register slot"))
        } else if (al_truthy(&(is_bd)) &&
            al_truthy(&(framed)) &&
            al_truthy(&(has_pushi)) &&
            al_truthy(&(is_flt)) &&
            al_truthy(&(fb)) &&
            (nhi > 0) &&
            (rbp_off < -8) &&
            (rbp_end > gc_hi)) {
            (None, st, concat(fn_name, "@", idx.to_string(), ": R2 violation: unboxed float/SIMD write overlaps GC-root slots"))
        } else if ((mkind == 2) &&
            al_truthy(&(xav_amir_link_load_p(ins, mkind, base, disp, width, rsp, framed, rbp_saved, fpm, xav_amir_fn_t2_in_b(rt_tbls, fn_name))))) {
            (None, st, concat(fn_name, "@", idx.to_string(), ": saved frame link escapes into an XMM register"))
        } else {
            xav_amir_step_regs(ins, prev_ins, prev_vk, prev_aux, prev_nfx, st, fn_name, idx, meta_ngc, is_jtbl_last, l2b, rt_tbls, code_lbls, rmask, wmask, (mkind | (al_wrap((base << 4)) | (al_wrap((width << 10)) | (if al_truthy(&(is_uncounted_cs_save)) { 65536 } else { 0 })))), disp, be, sw)
        }
    }
}

/// Lazy escape/TC/label/root-word check stage returning `""` on pass or the exact diagnostic suffix.
// local
fn xav_amir_step_regs_err(ins: Vec<Val>, prev_ins: Val, st: XaiAmirSt, l2b: XaiStrIntMap, mkind: i64, base: i64, disp: i64, width: i64, be: Val, raw_mv_p: bool) -> String {
    let op = head(ins);
    let rsp = al_at(st, 0);
    let framed = xav_flag_pm(al_at(st, 2), 1);
    let vk = al_at(st, 5);
    let fpm = al_at(st, 10);
    let fpm_ne = (!al_truthy(&(xav_fpm_bare_p(fpm))));
    let is_bd = ((mkind >= 1) && (mkind <= 5));
    let is_wr = ((mkind == 3) || ((mkind == 4) || (mkind == 5)));
    let is_sib_wr = (mkind == 7);
    let esc_err = xav_amir_escape_err(ins, rsp, framed, fpm);
    if (!(esc_err == "")) {
        esc_err
    } else if (al_truthy(&(fpm_ne)) && (!(xav_amir_tc_escape_err(ins, fpm) == ""))) {
        xav_amir_tc_escape_err(ins, fpm)
    } else if (al_truthy(&(fpm_ne)) &&
        al_truthy(&(is_bd)) &&
        al_truthy(&(is_wr)) &&
        (!(xav_amir_tc_write_err(ins, base, disp, width, fpm, xav_amir_hlbl_p(ins, prev_ins, l2b)) == ""))) {
        xav_amir_tc_write_err(ins, base, disp, width, fpm, xav_amir_hlbl_p(ins, prev_ins, l2b))
    } else if (al_truthy(&(raw_mv_p)) &&
        al_truthy(&(fpm_ne)) &&
        al_truthy(&(is_bd)) &&
        al_truthy(&(is_wr)) &&
        al_truthy(&({
            let tcbp = xav_fpm_tc_prov(fpm, base);
            (
                pairp(tcbp) &&
                (
                    al_eq(head(tcbp), sym("tcb")) &&
                    (
                        numberp(tail(tcbp)) &&
                        (
                            numberp(disp) &&
                            (
                                (disp >= -1000000000) &&
                                (
                                    (disp <= 1000000000) &&
                                    (
                                        (al_wrap((tail(tcbp) + disp)) < 264) &&
                                        (al_wrap((al_wrap((tail(tcbp) + disp)) + width)) > 216)
                                    )
                                )
                            )
                        )
                    )
                )
            )
        }))) {
        "raw-mv function must not write TC mv-count/mv-marker/mv-roots (216..263) through gs:[0]"
    } else if (al_truthy(&(fpm_ne)) &&
        al_truthy(&(is_sib_wr)) &&
        ((!((xav_fpm_tc_prov(fpm, base)).is_none())) ||
            (!((xav_fpm_tc_prov(fpm, xav_i2(ins))).is_none())))) {
        "forbidden SIB store into the thread context"
    } else if (!(xav_amir_implicit_mem_err(ins, fpm) == "")) {
        xav_amir_implicit_mem_err(ins, fpm)
    } else if ((al_truthy(&(fpm_ne)) && al_truthy(&(is_wr)) && al_truthy(&(xav_amir_llbl_reg_p(fpm, base)))) ||
        (al_truthy(&(fpm_ne)) &&
            al_truthy(&(is_sib_wr)) &&
            (al_truthy(&(xav_amir_llbl_reg_p(fpm, base))) ||
                al_truthy(&(xav_amir_llbl_reg_p(fpm, xav_i2(ins)))))) ||
        ((op == 17) && al_truthy(&(xav_amir_code_ref_p(xav_i1(ins), l2b))))) {
        "store through a local code label or jump-table address"
    } else if (al_truthy(&(fpm_ne)) &&
        ((al_truthy(&(is_wr)) && al_truthy(&(xav_amir_elbl_reg_p(fpm, base)))) ||
            (al_truthy(&(is_sib_wr)) &&
                (al_truthy(&(xav_amir_elbl_reg_p(fpm, base))) ||
                    al_truthy(&(xav_amir_elbl_reg_p(fpm, xav_i2(ins)))))))) {
        "store through a rip-relative label address"
    } else if (al_truthy(&(fpm_ne)) &&
        ((((mkind == 1) || (mkind == 2)) && al_truthy(&(xav_amir_elbl_reg_p(fpm, base)))) ||
            ((mkind == 6) &&
                (al_truthy(&(xav_amir_elbl_reg_p(fpm, base))) ||
                    al_truthy(&(xav_amir_elbl_reg_p(fpm, xav_i3(ins)))))))) {
        "load through a rip-relative label address"
    } else if (al_truthy(&(fpm_ne)) && (!(xav_amir_llbl_escape_err(ins, prev_ins, fpm, l2b) == ""))) {
        xav_amir_llbl_escape_err(ins, prev_ins, fpm, l2b)
    } else if (al_truthy(&(fpm_ne)) &&
        al_truthy(&({
            let tcbp = (if (al_truthy(&(is_bd)) && al_truthy(&(is_wr))) { xav_fpm_tc_prov(fpm, base) } else { None });
            (!(xav_amir_elbl_escape_err(ins, be, tcbp, fpm) == ""))
        }))) {
        xav_amir_elbl_escape_err(
            ins,
            be,
            (if (al_truthy(&(is_bd)) && al_truthy(&(is_wr))) { xav_fpm_tc_prov(fpm, base) } else { None }),
            fpm
        )
    } else if ((op == 71) || (op == 150)) {
        xav_amir_root_word_store_err(ins, xav_i1(ins), 8, vk)
    } else if (al_truthy(&(fpm_ne)) &&
        al_truthy(&(is_bd)) &&
        al_truthy(&(is_wr)) &&
        al_truthy(&({
            let tcbp = xav_fpm_tc_prov(fpm, base);
            (
                pairp(tcbp) &&
                (
                    al_eq(head(tcbp), sym("tcb")) &&
                    (numberp(tail(tcbp)) && (numberp(disp) && ((disp >= -1000000000) && (disp <= 1000000000))))
                )
            )
        }))) {
        xav_amir_root_word_store_err(ins, al_wrap((tail(xav_fpm_tc_prov(fpm, base)) + disp)), width, vk)
    } else {
        ""
    }
}

/// Path-sensitive read guard for `r12`/`r13` inside `mir-nhr` functions: reading `r12` or `r13` is allowed ONLY
/// in its own save instruction (framed `[rbp-k]` store or compact `push`) or after it has been both saved and
/// written (`dirty == 1`), blocking dead-block push/pop and unsaved/pre-init `r12`/`r13` observation.
// local
fn xav_amir_nhr_read_ok_p(ins: Vec<Val>, prev_ins: Val, op: i64, r: i64, framed: bool, rbp_saved: bool, meta_ngc: i64, flags: i64, fpm: XaiFpMap, soffs: Val, is_uncounted_cs_save: bool) -> bool {
    al_or(
        (if al_truthy(&(is_uncounted_cs_save)) { (xav_i3(ins) == r) } else { None }),
        || al_or(
            if (op == 18) {
                if (xav_i1(ins) == r) {
                    xav_amir_compact_push_cs_p(r, framed, rbp_saved, meta_ngc, flags, fpm, soffs, true)
                } else {
                    None
                }
            } else {
                None
            },
            || al_or(
                if (op == 140) {
                    (if (xav_i2(ins) == r) { xav_amir_nhr_saved_p(fpm, r) } else { None })
                } else {
                    None
                },
                || al_or(
                    if al_truthy(&(xav_amir_setcc_zext_p(ins, prev_ins))) {
                        (if (xav_i1(ins) == r) { xav_amir_nhr_saved_p(fpm, r) } else { None })
                    } else {
                        None
                    },
                    || al_or(
                        if ((op == 78) || (op == 139)) {
                            if (xav_i1(ins) == r) {
                                (if (!(xav_i2(ins) == r)) { xav_amir_nhr_saved_p(fpm, r) } else { None })
                            } else {
                                None
                            }
                        } else {
                            None
                        },
                        || al_or(
                            if al_truthy(&(xav_amir_bsx_cmove_p(ins, prev_ins))) {
                                (if (xav_i2(ins) == r) { xav_amir_nhr_saved_p(fpm, r) } else { None })
                            } else {
                                None
                            },
                            || if al_truthy(&(xav_amir_nhr_saved_p(fpm, r))) {
                                if al_truthy(&(xav_amir_nhr_reg_dirty_p(fpm, r))) {
                                    (!(al_truthy(&(xav_amir_nhr_reg_partial_p(fpm, r)))))
                                } else {
                                    None
                                }
                            } else {
                                None
                            }
                        )
                    )
                )
            )
        )
    )
}

/// Path-sensitive read guard for `r12`/`r13` inside `mir-nhr` functions: reading `r12` or `r13` is allowed ONLY
/// in its own save instruction, a saved `setcc` (`op 140`, writes bits 0..7 from flags) or its immediately following
/// same-block `movzx-rb` (`op 141`), or after it has been both saved and fully 64-bit written on EVERY path since the
/// save or the last reload from its slot (`dirty == 1, partial == 0`; the caller-bits flag unions at joins).
// local
fn xav_amir_nhr_read_err(ins: Vec<Val>, prev_ins: Val, st: XaiAmirSt, fn_name: String, idx: i64, meta_ngc: Val, rt_tbls: Val, rmask: i64, is_uncounted_cs_save: bool) -> String {
    if (((rmask & 12288) == 0) || (!(al_truthy(&(xav_rt_in_nhr_p(rt_tbls, fn_name)))))) {
        ""
    } else {
        let op = head(ins);
        let flags = al_at(st, 2);
        let framed = xav_flag_pm(flags, 1);
        let rbp_saved = xav_flag_pm(flags, 4);
        let fpm = al_at(st, 10);
        let soffs = al_at(st, 7);
        let bad12 = (
            (!((rmask & 4096) == 0)) &&
            (!(al_truthy(&(xav_amir_nhr_read_ok_p(ins, prev_ins, op, 12, framed, rbp_saved, meta_ngc, flags, fpm, soffs, is_uncounted_cs_save)))))
        );
        let bad13 = (
            (!((rmask & 8192) == 0)) &&
            (!(al_truthy(&(xav_amir_nhr_read_ok_p(ins, prev_ins, op, 13, framed, rbp_saved, meta_ngc, flags, fpm, soffs, is_uncounted_cs_save)))))
        );
        if al_truthy(&(bad12)) {
            concat(fn_name, "@", idx.to_string(), ": R4 violation: read of unsaved/uninitialized heap reg r12 in no-heap-regs function")
        } else if al_truthy(&(bad13)) {
            concat(fn_name, "@", idx.to_string(), ": R4 violation: read of unsaved/uninitialized heap reg r13 in no-heap-regs function")
        } else {
            ""
        }
    }
}

/// R4 stack-read guard of a no-heap-regs (mir-nhr) function: its live r12/r13 save slots hold the caller's heap
/// registers and the frame above its return address may hold a borrowing caller's slots, so a load of any width (GPR
/// or XMM) that may read either is refused: at a known frame offset (through rbp, rsp or a frame copy) that touches
/// the caller's frame outside the verified Tier-2 incoming stack-argument window `[8, 8 + t2-in-b)` (the arguments
/// the caller stored, xav-amir-fn-t2-in-b), its saved rbp (the caller's frame address, which no frame map follows) or
/// a live slot, through a frame address of unknown offset, or at a SIB address with a frame base or index. Only the
/// exact restore `(2 12|13 5 <own slot>)` may load a slot (it sets the caller-bits flag, xav-amir-nhr-step-cs). "" or
/// why.
// local
fn xav_amir_nhr_stack_read_err(ins: Vec<Val>, mkind: i64, base: i64, disp: i64, width: i64, be: Val, rsp: i64, framed: bool, rbp_saved: bool, soffs: Val, fpm: XaiFpMap, rt_tbls: Val, fn_name: String) -> String {
    let sib = (mkind == 6);
    if (al_truthy(&(if al_truthy(&(sib)) {
            (
                (xav_fp_base_ea(base, rsp, framed, fpm)).is_none() &&
                (xav_fp_base_ea(xav_i3(ins), rsp, framed, fpm)).is_none()
            )
        } else {
            be.is_none()
        })) ||
        (!(al_truthy(&(xav_rt_in_nhr_p(rt_tbls, fn_name)))))) {
        ""
    } else if al_truthy(&(sib)) {
        "R4 violation: SIB load through a frame register in no-heap-regs function"
    } else if (!numberp(be)) {
        "R4 violation: load through a frame address of unknown offset in no-heap-regs function"
    } else {
        let fea = al_wrap((be + disp));
        let lo = (if al_truthy(&(framed)) { al_wrap((fea + 8)) } else { fea });
        if ((al_wrap((fea + width)) > 8) &&
            ((fea < 8) || (al_wrap((fea + width)) > al_wrap((8 + xav_amir_fn_t2_in_b(rt_tbls, fn_name)))))) {
            "R4 violation: no-heap-regs function reads its caller's frame"
        } else if (al_truthy(&(xav_amir_soffs_r1213_overlap_p(soffs, lo, al_wrap((lo + width))))) &&
            (!((head(ins) == 2) &&
                (base == 5) &&
                al_truthy(&({
                    let d = xav_i1(ins);
                    (((d == 12) && (disp == al_at(soffs, 1))) || ((d == 13) && (disp == al_at(soffs, 2))))
                })))) &&
            (!(al_truthy(&(xav_amir_nhr_lane_load_p(ins, soffs, lo)))))) {
            "R4 violation: read of saved heap-register slot in no-heap-regs function"
        } else if (al_truthy(&(rbp_saved)) && (fea < 0) && (al_wrap((fea + width)) > -8)) {
            "R4 violation: no-heap-regs function reads its saved rbp"
        } else {
            ""
        }
    }
}

/// True when GPR qword load `ins` at slot-relative `lo` reaches a live r12/r13 save slot (`soffs`) only past its first
/// byte, the shape of the x64 v.extract-mem lane over-read: xav-amir-stack-read-err then admits it only when the next
/// `shl` discards every slot byte (xav-amir-nhr-slot-lane-err).
// local
fn xav_amir_nhr_lane_load_p(ins: Vec<Val>, soffs: Val, lo: i64) -> bool {
    (
        (head(ins) == 2) &&
        (!(al_truthy(&(xav_amir_soffs_r1213_overlap_p(soffs, lo, al_wrap((lo + 1)))))))
    )
}

/// "" or why GPR qword load `ins` (entry-relative `a`, index `idx` of `imap`) of no-heap-regs function `fn-name` may
/// keep a byte of a live r12/r13 save slot (state `st`, xav-amir-nhr-lane-load-p): the slot bytes must all be shifted
/// out at once by the lane idiom of xav-amir-us-shift-out-p, as the unwritten bytes of the same over-read are.
// local
fn xav_amir_nhr_slot_lane_err(ins: Vec<Val>, st: XaiAmirSt, a: i64, imap: XaiInstVec, idx: i64, rt_tbls: Val, fn_name: String) -> String {
    let soffs = al_at(st, 7);
    let k = (if al_truthy(&(xav_flag_pm(al_at(st, 2), 1))) { 8 } else { 0 });
    let in_nhr = xav_rt_in_nhr_p(rt_tbls, fn_name);
    if (soffs.is_none() ||
        (!al_truthy(&(in_nhr))) ||
        (!(al_truthy(&(xav_amir_nhr_lane_load_p(ins, soffs, al_wrap((a + k))))))) ||
        (!(al_truthy(&(xav_amir_soffs_r1213_overlap_p(soffs, al_wrap((a + k)), al_wrap((a + al_wrap((k + 8)))))))))) {
        ""
    } else {
        let o12 = al_at(soffs, 1);
        let o13 = al_at(soffs, 2);
        let r12 = (if (o12 == 0) { None } else { cons(al_wrap((o12 - k)), al_wrap((al_wrap((o12 - k)) + 8))) });
        let r13 = (if (o13 == 0) { None } else { cons(al_wrap((o13 - k)), al_wrap((al_wrap((o13 - k)) + 8))) });
        let u = (if r12.is_none() { vec![r13] } else { (if r13.is_none() { vec![r12] } else { (if (head(r12) < head(r13)) { vec![r12, r13] } else { vec![r13, r12] }) }) });
        if al_truthy(&(xav_amir_us_shift_out_p(u, a, xav_i1(ins), imap, idx))) {
            ""
        } else {
            "R4 violation: read of saved heap-register slot in no-heap-regs function"
        }
    }
}

/// R4 stack read guard of every function, run on `ins` (state `st` before it) once all its other checks passed
/// (xav-amir-exec-blk): "" or why it may load a stack byte that holds no value this frame stored there, such as a
/// caller's r12, r13 or rbp left in a popped save slot, a torn-down frame or a dead callee's frame. Refused: a GPR SIB
/// load through a frame register and a load through a frame address of unknown offset (either may reach below rsp), a
/// load reaching the caller's frame above the return address outside the function's verified Tier-2 incoming
/// stack-argument window `[8, 8 + t2-in-b)` (xav-amir-fn-t2-in-b of `rt-tbls`, which the caller's outgoing stores fill),
/// and a GPR or XMM load, `pop` or lock xadd / xchg / cmpxchg of a byte that `sub rsp` allocated and this frame has not
/// written since (fpm key 40). The one exemption is the lane idiom of xav-amir-us-shift-out-p, whose unwritten bytes
/// never reach anything but bits shifted out at once.
// local
fn xav_amir_stack_read_err(ins: Vec<Val>, op: i64, st: XaiAmirSt, imap: XaiInstVec, idx: i64, rt_tbls: Val, fn_name: String) -> String {
    let (mkind, base, disp, width) = xav_amir_mem_info(ins);
    let rsp = al_at(st, 0);
    let framed = xav_flag_pm(al_at(st, 2), 1);
    let fpm = al_at(st, 10);
    let be = if ((mkind == 1) || (mkind == 2) || (op == 72) || (op == 73) || (op == 74)) {
        xav_fp_base_ea(base, rsp, framed, fpm)
    } else {
        None
    };
    let a = (if (op == 19) { rsp } else { (if numberp(be) { al_wrap((be + disp)) } else { None }) });
    let w = (if (op == 19) { 8 } else { width });
    let u = (if a.is_none() { None } else { xav_fpm_us(fpm) });
    if ((mkind == 6) &&
        ((!((xav_fp_base_ea(base, rsp, framed, fpm)).is_none())) ||
            (!((xav_fp_base_ea(xav_i3(ins), rsp, framed, fpm)).is_none())))) {
        "R4 violation: SIB load through a frame register"
    } else if al_eq(be, sym("raw")) {
        "R4 violation: load through a frame address of unknown offset"
    } else if a.is_none() {
        ""
    } else if (!(xav_amir_nhr_slot_lane_err(ins, st, a, imap, idx, rt_tbls, fn_name) == "")) {
        xav_amir_nhr_slot_lane_err(ins, st, a, imap, idx, rt_tbls, fn_name)
    } else if ((al_wrap((a + w)) > 8) &&
        ((a < 8) || (al_wrap((a + w)) > al_wrap((8 + xav_amir_fn_t2_in_b(rt_tbls, fn_name)))))) {
        "R4 violation: load from the caller's frame above the return address"
    } else if (al_wrap((a + w)) > 8) {
        ""
    } else if (u.is_none() || (!(al_truthy(&(xav_us_hit_p(u, a, al_wrap((a + w)))))))) {
        ""
    } else if ((op == 2) && al_truthy(&(xav_amir_us_shift_out_p(u, a, xav_i1(ins), imap, idx)))) {
        ""
    } else {
        "R4 violation: read of stack bytes this frame has not written since allocating them"
    }
}

/// True when the qword load into GPR `d` at entry_rsp-relative `a` finds unwritten bytes (set `u`) only in the bits the
/// next instruction, `shl d, s`, shifts out, and xav-amir-flags-dead-p holds after it: the x64 v.extract-mem
/// integer-lane idiom, whose 8-byte load of a high lane runs past the staged 16-byte vector.
// local
fn xav_amir_us_shift_out_p(u: Val, a: i64, d: i64, imap: XaiInstVec, idx: i64) -> bool {
    if (al_wrap((idx + 1)) < imap.len()) {
        {
            let i1 = al_at(imap, al_wrap((idx + 1)));
            if (head(i1) == 34) {
                if (xav_i1(i1) == d) {
                    if al_truthy(&(fixnump(xav_i2(i1)))) {
                        if (xav_i2(i1) <= 63) {
                            if (xav_i2(i1) >= al_wrap((64 - al_wrap((8 * xav_us_first_hit(u, a, al_wrap((a + 8)))))))) {
                                xav_amir_flags_dead_p(imap, al_wrap((idx + 2)), 16)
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
    } else {
        None
    }
}

/// True when an instruction from index `i` on (at most `n` of them) rewrites every flag (cmp, test, add, sub, and, or or
/// xor) before one reads a flag (jcc, adc, sbb, cmov, setcc) or control may leave the straight-line run (a label, jump,
/// call, ret or syscall), so neither the CF a shift took from an unwritten byte nor the OF and AF a multi-bit shift
/// leaves undefined reaches any observer.
// local
fn xav_amir_flags_dead_p(imap: XaiInstVec, i: i64, n: i64) -> bool {
    if ((i >= imap.len()) || (n <= 0)) {
        None
    } else {
        let op = head(al_at(imap, i));
        if (((op >= 10) && (op <= 13)) || ((op >= 22) && (op <= 28)) || ((op >= 31) && (op <= 33))) {
            true
        } else if ((op == 0) ||
            ((op >= 5) && (op <= 9)) ||
            (op == 21) ||
            (op == 29) ||
            (op == 30) ||
            (op == 53) ||
            (op == 59) ||
            (op == 60) ||
            (op == 76) ||
            (op == 140)) {
            None
        } else {
            xav_amir_flags_dead_p(imap, al_wrap((i + 1)), al_wrap((n - 1)))
        }
    }
}

/// fpm key 40 of any function after `ins` (xav-fpm-us; `fpm` and `rsp` before it, `fpm1` its other keys): `sub rsp`
/// adds the bytes it allocates, a push or a store at a known frame offset (any width, partial and vector stores
/// included) removes the bytes it writes, and `pop`, `add rsp` and `mov rsp, rbp` drop the bytes they free, so a byte is
/// readable only once this frame has written it since it was last allocated (xav-amir-stack-read-err).
// local
fn xav_amir_us_step(ins: Vec<Val>, op: i64, mkind: i64, base: i64, disp: i64, width: i64, rsp: i64, framed: bool, fpm: XaiFpMap, fpm1: XaiFpMap) -> XaiFpMap {
    let u0 = xav_fpm_us(fpm);
    if (u0.is_none() && (!(op == 12))) {
        fpm1
    } else {
        let k = if (((op == 11) || (op == 12)) &&
                (xav_i1(ins) == 4) &&
                al_truthy(&(fixnump(xav_i2(ins)))) &&
                (xav_i2(ins) > 0)) {
            xav_i2(ins)
        } else {
            0
        };
        let u1 = (if ((op == 12) && (k > 0)) { xav_us_add(u0, al_wrap((rsp - k)), rsp, None) } else { (if u0.is_none() { None } else { (if ((op == 18) || (op == 20)) { xav_us_cut(u0, al_wrap((rsp - 8)), rsp) } else { (if (op == 19) { xav_us_drop_below(u0, al_wrap((rsp + 8))) } else { (if ((op == 11) && (k > 0)) { xav_us_drop_below(u0, al_wrap((rsp + k))) } else { (if ((op == 1) && (xav_i1(ins) == 4) && (xav_i2(ins) == 5)) { xav_us_drop_below(u0, -8) } else { (if ((mkind == 3) || (mkind == 4) || (mkind == 5)) { {
            let be = xav_fp_base_ea(base, rsp, framed, fpm);
            if numberp(be) {
                xav_us_cut(u0, al_wrap((be + disp)), al_wrap((al_wrap((be + disp)) + width)))
            } else {
                u0
            }
        } } else { u0 }) }) }) }) }) }) });
        if (al_eq(u1, u0) && al_eq(fpm1, fpm)) {
            fpm1
        } else {
            let uf = xav_fpm_us(fpm1);
            if (al_eq(u1, uf) || (u1 == uf)) {
                fpm1
            } else {
                xav_fpm_us_put(fpm1, u1)
            }
        }
    }
}

/// Second check stage of xav-amir-step-inst: escape, TC-write, code-label and rip-label store/load, root-word and
/// r13/r12/rbp write checks, in their original order; `mi-bits`/`disp`/`be` carry stage 1's facts with zero heap alloc.
// local
fn xav_amir_step_regs(ins: Vec<Val>, prev_ins: Val, prev_vk: i64, prev_aux: i64, prev_nfx: i64, st: XaiAmirSt, fn_name: String, idx: i64, meta_ngc: Val, is_jtbl_last: bool, l2b: XaiStrIntMap, rt_tbls: Val, code_lbls: XaiStrSet, rmask: i64, wmask: i64, mi_bits: i64, disp: i64, be: Val, sw: i64) -> Val {
    let op = head(ins);
    let rsp = al_at(st, 0);
    let flags = al_at(st, 2);
    let amask = al_at(st, 3);
    let r12b = al_at(st, 4);
    let fpm = al_at(st, 10);
    let framed = xav_flag_pm(flags, 1);
    let rbp_saved = xav_flag_pm(flags, 4);
    let mkind = (mi_bits & 15);
    let base = ((mi_bits >> 4) & 15);
    let width = ((mi_bits >> 10) & 63);
    let is_uncounted_cs_save = (!((mi_bits & 65536) == 0));
    let rerr = if (al_truthy(&(xav_fpm_bare_p(fpm))) &&
            (!((mkind == 3) ||
                (mkind == 4) ||
                (mkind == 5) ||
                (mkind == 7) ||
                (op == 17) ||
                (op == 18) ||
                (op == 53) ||
                (op == 54) ||
                (op == 55) ||
                (op == 243) ||
                (op == 244) ||
                (op == 71) ||
                (op == 79) ||
                (op == 92) ||
                (op == 150) ||
                (op == 259)))) {
        ""
    } else {
        xav_amir_step_regs_err(ins, prev_ins, st, l2b, mkind, base, disp, width, be, xav_rt_in_raw_mv_p(rt_tbls, fn_name))
    };
    let nhr_rerr = if (rerr == "") {
        xav_amir_nhr_read_err(ins, prev_ins, st, fn_name, idx, meta_ngc, rt_tbls, rmask, is_uncounted_cs_save)
    } else {
        ""
    };
    if (!(rerr == "")) {
        (None, st, concat(fn_name, "@", idx.to_string(), ": ", rerr))
    } else if ((!(xav_cd_dead(al_at(st, 13)) == 0)) &&
        (!(xav_amir_clob_dead_err(ins, mkind, base, rsp, framed, fpm, xav_cd_dead(al_at(st, 13))) == ""))) {
        (None, st, concat(fn_name, "@", idx.to_string(), ": ", xav_amir_clob_dead_err(ins, mkind, base, rsp, framed, fpm, xav_cd_dead(al_at(st, 13)))))
    } else if ((!((al_at(st, 13) & 1048576) == 0)) &&
        (!(xav_amir_clob_slot_err(ins, mkind, base, disp, width, rsp, framed, fpm, al_at(st, 6)) == ""))) {
        (None, st, concat(fn_name, "@", idx.to_string(), ": ", xav_amir_clob_slot_err(ins, mkind, base, disp, width, rsp, framed, fpm, al_at(st, 6))))
    } else if ((!((wmask & 8192) == 0)) && (!(al_truthy(&(xav_amir_nhr_saved_p(fpm, 13)))))) {
        (None, st, concat(fn_name, "@", idx.to_string(), ": forbidden write to nursery limit reg r13"))
    } else if ((!((wmask & 4096) == 0)) &&
        (!(al_truthy(&(xav_amir_nhr_saved_p(fpm, 12))))) &&
        (al_truthy(&(xav_rt_in_nhr_p(rt_tbls, fn_name))) ||
            (!(al_truthy(&(xav_amir_hp_r12_ok_p(ins, fpm, r12b))))))) {
        (None, st, concat(fn_name, "@", idx.to_string(), ": unauthorized write to nursery pointer r12"))
    } else if (!(nhr_rerr == "")) {
        (None, st, nhr_rerr)
    } else if ((!((wmask & 32) == 0)) &&
        (!(((op == 1) &&
                (xav_i1(ins) == 5) &&
                (xav_i2(ins) == 4) &&
                (!al_truthy(&(framed))) &&
                (rsp == -8) &&
                al_truthy(&(rbp_saved))) ||
            ((op == 19) && (xav_i1(ins) == 5) && al_truthy(&(rbp_saved)) && (rsp == -8))))) {
        (None, st, concat(fn_name, "@", idx.to_string(), ": unauthorized write to frame pointer rbp"))
    } else {
        xav_amir_step_cs(ins, prev_ins, prev_vk, prev_aux, prev_nfx, st, fn_name, idx, meta_ngc, is_jtbl_last, l2b, rt_tbls, code_lbls, rmask, wmask, mi_bits, disp, sw)
    }
}

/// True when `(18 r)` in an unframed `meta-ngc == 0` function saves an unsaved, clean callee-saved register `r`
/// (`rbx/r12/r13/r14/r15`) into a compact push/pop frame slot at `entry_rsp + nrsp`. Compact `r12`/`r13` pushes
/// are restricted strictly to functions proven in `mir-nhr` (`in-mir-nhr`).
// local
fn xav_amir_compact_push_cs_p(r: i64, framed: bool, rbp_saved: bool, meta_ngc: i64, flags: i64, fpm: XaiFpMap, soffs: Val, in_mir_nhr: bool) -> bool {
    if (!al_truthy(&(framed))) {
        if (!al_truthy(&(rbp_saved))) {
            if (meta_ngc == 0) {
                if (xav_amir_soffs_get(soffs, r) == 0) {
                    {
                        let csb = xav_amir_cs_saved_bit(r);
                        if (!(csb == 0)) {
                            (
                                (!(al_truthy(&(xav_flag_pm(flags, csb))))) &&
                                (!(al_truthy(&(xav_flag_pm(flags, xav_amir_cs_dirty_bit(r))))))
                            )
                        } else if ((r == 12) || (r == 13)) {
                            if al_truthy(&(in_mir_nhr)) {
                                (
                                    (!(al_truthy(&(xav_amir_nhr_saved_p(fpm, r))))) &&
                                    (!(al_truthy(&(xav_amir_nhr_reg_dirty_p(fpm, r)))))
                                )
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
}

/// True when `(19 r)` restores callee-saved register `r` (`rbx/r12/r13/r14/r15`) from its exact compact push/pop
/// save slot at `entry_rsp + rsp` in an unframed function.
// local
fn xav_amir_compact_pop_cs_p(op: i64, r: i64, framed: bool, rbp_saved: bool, rsp: i64, soffs: Val) -> bool {
    if (op == 19) {
        if (!al_truthy(&(framed))) {
            if (!al_truthy(&(rbp_saved))) {
                if (!soffs.is_none()) {
                    {
                        let o = xav_amir_soffs_get(soffs, r);
                        ((!(o == 0)) && (o == rsp))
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

/// Advance `fpm[39]` (no-heap-regs saved/dirty bits for `r12`/`r13`) across framed NHR saves/restores and compact
/// unframed `push/pop r12/r13`. A save or a reload from the save slot also sets the register's caller-bits flag (16 for
/// `r12`, 32 for `r13`, xav-amir-nhr-reg-partial-p): the register then holds the caller's heap register until a full
/// write clears the flag, and joins union the flags, so a path that never overwrote it keeps every read rejected.
// local
fn xav_amir_nhr_step_cs(nhr_cs0: i64, op: i64, ins: Vec<Val>, prev_ins: Val, nz_bsx_p: bool, is_uncounted_cs_save: bool, is_cp_push: bool, is_cp_pop: bool, rm_dst: i64, rm_off: i64, soffs: Val, w12: bool, w13: bool) -> i64 {
    let sreg = (if al_truthy(&(is_uncounted_cs_save)) { xav_i3(ins) } else { (if al_truthy(&(is_cp_push)) { xav_i1(ins) } else { -1 }) });
    let c1 = (if (sreg == 12) { (nhr_cs0 | 17) } else { (if (sreg == 13) { (nhr_cs0 | 34) } else { nhr_cs0 }) });
    let r12_pop = (if al_truthy(&(is_cp_pop)) { (xav_i1(ins) == 12) } else { None });
    let r13_pop = (if al_truthy(&(is_cp_pop)) { (xav_i1(ins) == 13) } else { None });
    let r12_rm = if (rm_dst == 12) {
        {
            let o = al_at(soffs, 1);
            ((!(o == 0)) && (rm_off == o))
        }
    } else {
        None
    };
    let r13_rm = if (rm_dst == 13) {
        {
            let o = al_at(soffs, 2);
            ((!(o == 0)) && (rm_off == o))
        }
    } else {
        None
    };
    let partial_w = (
        (op == 140) ||
        (
            (((op == 78) || (op == 139)) && (!al_truthy(&(nz_bsx_p)))) ||
            ((op == 76) && (!(al_truthy(&(xav_amir_bsx_cmove_p(ins, prev_ins))))))
        )
    );
    let c2 = (if al_truthy(&(r12_pop)) { (c1 & (21 ^ -1)) } else { (if al_truthy(&(r12_rm)) { ((c1 & (20 ^ -1)) | 16) } else { (if (al_truthy(&(w12)) && (!((c1 & 1) == 0))) { if (al_truthy(&(partial_w)) && (((c1 & 4) == 0) || (!((c1 & 16) == 0)))) {
        (c1 | 20)
    } else {
        ((c1 | 4) & (16 ^ -1))
    } } else { c1 }) }) });
    if al_truthy(&(r13_pop)) {
        (c2 & (42 ^ -1))
    } else if al_truthy(&(r13_rm)) {
        ((c2 & (40 ^ -1)) | 32)
    } else if (al_truthy(&(w13)) && (!((c2 & 2) == 0))) {
        if (al_truthy(&(partial_w)) && (((c2 & 8) == 0) || (!((c2 & 32) == 0)))) {
            (c2 | 40)
        } else {
            ((c2 | 8) & (32 ^ -1))
        }
    } else {
        c2
    }
}

/// Third stage of xav-amir-step-inst: rejects writes to unsaved callee-saved registers, then computes the dirty bits,
/// saved offsets, alloc/r12 masks, aux word and frame map and dispatches the opcode transfer with zero heap vecs.
// local
fn xav_amir_step_cs(ins: Vec<Val>, prev_ins: Val, prev_vk: i64, prev_aux: i64, prev_nfx: i64, st: XaiAmirSt, fn_name: String, idx: i64, meta_ngc: Val, is_jtbl_last: bool, l2b: XaiStrIntMap, rt_tbls: Val, code_lbls: XaiStrSet, rmask: i64, wmask: i64, mi_bits: i64, disp: i64, sw: i64) -> Val {
    let op = head(ins);
    let rsp = al_at(st, 0);
    let flags = al_at(st, 2);
    let amask = al_at(st, 3);
    let r12b = al_at(st, 4);
    let vk = al_at(st, 5);
    let rslots = al_at(st, 6);
    let soffs = al_at(st, 7);
    let aux = al_at(st, 8);
    let nfx = al_at(st, 9);
    let fpm = al_at(st, 10);
    let framed = xav_flag_pm(flags, 1);
    let rbp_saved = xav_flag_pm(flags, 4);
    let mkind = (mi_bits & 15);
    let base = ((mi_bits >> 4) & 15);
    let width = ((mi_bits >> 10) & 63);
    let is_bd = ((mkind >= 1) && (mkind <= 5));
    let is_wr = ((mkind == 3) || ((mkind == 4) || (mkind == 5)));
    let is_uncounted_cs_save = (!((mi_bits & 65536) == 0));
    let w_cs = (wmask & 49160);
    let saved_cs_regs = ((if al_truthy(&(xav_flag_pm(flags, 8))) { 8 } else { 0 }) | ((if al_truthy(&(xav_flag_pm(flags, 16))) { 16384 } else { 0 }) | (if al_truthy(&(xav_flag_pm(flags, 32))) { 32768 } else { 0 })));
    let unsaved_w = (w_cs & (saved_cs_regs ^ 65535));
    if (!(unsaved_w == 0)) {
        (None, st, concat(fn_name, "@", idx.to_string(), ": R3/R4 violation: write to unsaved callee-saved reg ", xav_reg_name(xav_first_bit_loop(unsaved_w, 0))))
    } else {
        let is_rm5 = ((op == 2) && ((!soffs.is_none()) && (xav_i2(ins) == 5)));
        let rm_dst = (if al_truthy(&(is_rm5)) { xav_i1(ins) } else { -1 });
        let rm_off = (if al_truthy(&(is_rm5)) { xav_i3(ins) } else { 0 });
        let soffs0 = if al_truthy(&(is_uncounted_cs_save)) {
            xav_amir_soffs_put(soffs, xav_i3(ins), disp)
        } else {
            soffs
        };
        let is_rm_rest_3 = if (al_at(st, 1) == 0) {
            if (rm_dst == 3) {
                {
                    let o = al_at(soffs0, 0);
                    ((!(o == 0)) && (rm_off == o))
                }
            } else {
                None
            }
        } else {
            None
        };
        let soffs1 = (if al_truthy(&(is_rm_rest_3)) { xav_amir_soffs_del(soffs0, 3) } else { soffs0 });
        let in_mir_nhr = xav_rt_in_nhr_p(rt_tbls, fn_name);
        let fpm_bare = xav_fpm_bare_p(fpm);
        let is_cp_push = if (op == 18) {
            xav_amir_compact_push_cs_p(xav_i1(ins), framed, rbp_saved, meta_ngc, flags, fpm, soffs1, in_mir_nhr)
        } else {
            None
        };
        let is_cp_pop = if (op == 19) {
            xav_amir_compact_pop_cs_p(op, xav_i1(ins), framed, rbp_saved, rsp, soffs1)
        } else {
            None
        };
        let is_rest_3 = al_or(
            (if al_truthy(&(is_cp_pop)) { (xav_i1(ins) == 3) } else { None }),
            || if (rm_dst == 3) {
                {
                    let o = al_at(soffs0, 0);
                    ((!(o == 0)) && (rm_off == o))
                }
            } else {
                None
            }
        );
        let is_rest_14 = al_or(
            (if al_truthy(&(is_cp_pop)) { (xav_i1(ins) == 14) } else { None }),
            || if (rm_dst == 14) {
                {
                    let o = al_at(soffs1, 3);
                    ((!(o == 0)) && (rm_off == o))
                }
            } else {
                None
            }
        );
        let is_rest_15 = al_or(
            (if al_truthy(&(is_cp_pop)) { (xav_i1(ins) == 15) } else { None }),
            || if (rm_dst == 15) {
                {
                    let o = al_at(soffs1, 4);
                    ((!(o == 0)) && (rm_off == o))
                }
            } else {
                None
            }
        );
        let f1 = (if al_truthy(&(is_rest_3)) { xav_flag_clr(flags, 64) } else { (if (!((wmask & 8) == 0)) { xav_flag_set(flags, 64) } else { flags }) });
        let f2 = (if al_truthy(&(is_rest_14)) { xav_flag_clr(f1, 128) } else { (if (!((wmask & 16384) == 0)) { xav_flag_set(f1, 128) } else { f1 }) });
        let f3 = (if al_truthy(&(is_rest_15)) { xav_flag_clr(f2, 256) } else { (if (!((wmask & 32768) == 0)) { xav_flag_set(f2, 256) } else { f2 }) });
        let tcb_mv = if al_truthy(&(is_bd)) {
            if al_truthy(&(is_wr)) {
                (if (!al_truthy(&(fpm_bare))) { xav_amir_tcb_mv_write_p(fpm, base, disp, width) } else { None })
            } else {
                None
            }
        } else {
            None
        };
        let f3b = if ((!((wmask & 512) == 0)) ||
                (op == 53) ||
                (((op == 71) || (op == 150)) &&
                    al_truthy(&({
                        let off = xav_i1(ins);
                        ((!numberp(off)) || ((off > 200) && (off < 216)))
                    }))) ||
                al_truthy(&(tcb_mv))) {
            xav_flag_clr(f3, 2048)
        } else {
            f3
        };
        let mv_cmov_p = if (op == 76) {
            xav_amir_mv_cmov_ok_p(prev_ins, ins, if al_truthy(&(xav_flag_pm(f3b, 4096))) {
                (if al_truthy(&(xav_flag_pm(f3b, 8192))) { xav_flag_pm(f3b, 16384) } else { None })
            } else {
                None
            }, vk)
        } else {
            None
        };
        let f3c = (if ((op == 18) ||
            (op == 19) ||
            (op == 20) ||
            (!((wmask & 16) == 0)) ||
            (((op == 71) || (op == 150)) &&
                al_truthy(&({
                    let off = xav_i1(ins);
                    (numberp(off) && ((off > 208) && (off < 232)))
                }))) ||
            al_truthy(&(tcb_mv))) { xav_flag_clr(f3b, 28672) } else { (if ((op == 70) &&
            (xav_i1(ins) == 11) &&
            (xav_i2(ins) == 216) &&
            al_truthy(&(xav_flag_pm(f3b, 4096)))) { xav_flag_set(f3b, 8192) } else { {
            let fc0 = (if (!((wmask & 2048) == 0)) { xav_flag_clr(f3b, 8192) } else { f3b });
            if ((!al_truthy(&(mv_cmov_p))) && (!((wmask & 262) == 0))) {
                xav_flag_clr(fc0, 16384)
            } else {
                fc0
            }
        } }) });
        let f4 = (if (al_truthy(&(is_uncounted_cs_save)) && (!(xav_amir_cs_saved_bit(xav_i3(ins)) == 0))) { xav_flag_set(f3c, xav_amir_cs_saved_bit(xav_i3(ins))) } else { (if al_truthy(&(is_rm_rest_3)) { xav_flag_clr(f3c, 8) } else { f3c }) });
        let w12 = (!((wmask & 4096) == 0));
        let w13 = (!((wmask & 8192) == 0));
        let nhr_cs0 = (if al_truthy(&(fpm_bare)) { 0 } else { al_map_get_or(fpm, 39, 0) });
        let nhr_cs3 = xav_amir_nhr_step_cs(nhr_cs0, op, ins, prev_ins, xav_amir_bsx_nz_p(ins, fpm), is_uncounted_cs_save, is_cp_push, is_cp_pop, rm_dst, rm_off, soffs1, w12, w13);
        let r12_borrowed_p = (if al_truthy(&(in_mir_nhr)) { in_mir_nhr } else { (!((nhr_cs3 & 5) == 0)) });
        let notw = ((wmask ^ 65535) & 65535);
        let am1 = {
            let a0 = if al_truthy(&(r12_borrowed_p)) {
                (amask & (notw & (4096 ^ 65535)))
            } else {
                ((amask & notw) | 4096)
            };
            if ((op == 1) && (!((amask & xav_bitm(xav_i2(ins))) == 0))) {
                (a0 | xav_bitm(xav_i1(ins)))
            } else if ((op == 14) &&
                (!((amask & xav_bitm(xav_i2(ins))) == 0)) &&
                (xav_i3(ins) >= 0) &&
                ((xav_i3(ins) & 7) == 0)) {
                (a0 | xav_bitm(xav_i1(ins)))
            } else {
                a0
            }
        };
        let b1 = if (al_truthy(&(w12)) || al_truthy(&(r12_borrowed_p))) {
            0
        } else {
            {
                let b0 = (r12b & notw);
                if ((op == 14) &&
                    (!((amask & xav_bitm(xav_i2(ins))) == 0)) &&
                    (xav_i3(ins) > 0) &&
                    ((xav_i3(ins) & 7) == 0)) {
                    (b0 | xav_bitm(xav_i1(ins)))
                } else if ((op == 11) &&
                    (xav_i2(ins) > 0) &&
                    ((xav_i2(ins) & 7) == 0) &&
                    ((!((amask & xav_bitm(xav_i1(ins))) == 0)) || (!((r12b & xav_bitm(xav_i1(ins))) == 0)))) {
                    (b0 | xav_bitm(xav_i1(ins)))
                } else {
                    b0
                }
            }
        };
        let aux0 = (if (wmask == 0) { aux } else { xav_amir_step_aux(ins, prev_ins, prev_aux, st, wmask) });
        let aux1 = if ((op == 2) && al_truthy(&(framed)) && (!(al_eq(rslots, 0)))) {
            xav_amir_fx_slot_load(aux0, ins, rsp, framed, rslots, fpm)
        } else {
            aux0
        };
        let fpm1 = xav_amir_link_taint_fpm(xav_amir_step_fpm_inline(ins, prev_ins, op, rsp, framed, fpm, fpm_bare, l2b, rmask, wmask, code_lbls, nhr_cs3), ins, op, mkind, base, disp, width, rsp, framed, rbp_saved, fpm, xav_amir_fn_t2_in_b(rt_tbls, fn_name));
        let fpm1u = xav_amir_us_step(ins, op, mkind, base, disp, width, rsp, framed, fpm, fpm1);
        let fpm1h = xav_amir_nz_step(
            ins,
            prev_ins,
            op,
            wmask,
            fpm,
            xav_amir_hp_step(ins, op, wmask, r12_borrowed_p, fpm, fpm1u)
        );
        let nhr_seed = if (nhr_cs0 == nhr_cs3) {
            0
        } else {
            ((if (((nhr_cs0 & 1) == 0) && (!((nhr_cs3 & 1) == 0))) { 4096 } else { 0 }) | (if (((nhr_cs0 & 2) == 0) && (!((nhr_cs3 & 2) == 0))) { 8192 } else { 0 }))
        };
        let cd_in = al_at(st, 13);
        let cd0 = if (((cd_in & 2097151) == 0) && (!((op == 71) || (op == 150)))) {
            cd_in
        } else {
            xav_amir_clob_dead_step(
                ins,
                prev_ins,
                rsp,
                framed,
                rslots,
                fpm,
                cd_in,
                al_at(st, 11),
                al_at(st, 12),
                rmask,
                wmask
            )
        };
        let cd0b = (if (nhr_seed == 0) { cd0 } else { (cd0 | al_wrap((nhr_seed << 21))) });
        let cd1 = xav_amir_adr_cd_fast(
            ins,
            prev_ins,
            op,
            mkind,
            base,
            st,
            cd0b,
            fpm,
            amask,
            aux,
            rmask,
            wmask,
            code_lbls
        );
        if ((op == 18) || (op == 20) || (op == 19)) {
            xav_amir_step_push_pop(ins, prev_ins, st, fn_name, idx, meta_ngc, l2b, code_lbls, sw, f4, soffs1, am1, b1, aux1, fpm1h, cd1, in_mir_nhr)
        } else if (((op == 1) && (xav_i1(ins) == 5) && (xav_i2(ins) == 4)) ||
            ((op == 1) && (xav_i1(ins) == 4) && (xav_i2(ins) == 5)) ||
            ((op == 12) && (xav_i1(ins) == 4)) ||
            ((op == 11) && (xav_i1(ins) == 4))) {
            xav_amir_step_rsp(ins, prev_ins, st, fn_name, idx, l2b, code_lbls, sw, f4, soffs1, am1, b1, aux1, fpm1h, cd1)
        } else if ((op == 9) || (op == 59)) {
            xav_amir_step_call(ins, prev_ins, st, fn_name, idx, meta_ngc, rt_tbls, l2b, code_lbls, sw, f4, soffs1, am1, b1, aux1)
        } else {
            xav_amir_step_ctl(ins, prev_ins, prev_vk, prev_aux, prev_nfx, st, fn_name, idx, l2b, code_lbls, rt_tbls, (wmask | ((if al_truthy(&(is_jtbl_last)) { 65536 } else { 0 }) | (if al_truthy(&(mv_cmov_p)) { 131072 } else { 0 }))), f4, soffs1, am1, b1, aux1, fpm1h, cd1, sw)
        }
    }
}

/// Prologue push-i `imm` of a framed function (rsp -8, no push-i yet). A valid `0x5A5A5A__` header starts an uncounted
/// no-heap-regs frame (fpm key 38) only in a mir-nhr function (`in-mir-nhr`, meta-ngc 0); any other `0x5A5A5A__`
/// sentinel (rt_restore_heap_regs reloads r12/r13 from what it names) and any count of 65536 or more (which the GC
/// skips) is refused, never taken as a slot count; else `imm >= 0` is the GC slot count.
// local
fn xav_amir_step_pushi_pro(ins: Vec<Val>, prev_ins: Val, st: XaiAmirSt, fn_name: String, idx: i64, meta_ngc: Val, l2b: XaiStrIntMap, code_lbls: XaiStrSet, sw: i64, f4: i64, soffs1: Val, am1: i64, b1: i64, aux1: i64, fpm1: XaiFpMap, cd1: i64, in_mir_nhr: bool) -> Val {
    let imm = xav_i1(ins);
    let nrsp = al_wrap((al_at(st, 0) - 8));
    let hm = xav_amir_nhr_hdr_meta(imm);
    let pfl = xav_hi_set(xav_flag_set(xav_flag_set(f4, 2), 512), (if (hm > 0) { 0 } else { imm }));
    if ((hm > 0) && al_truthy(&(in_mir_nhr)) && (meta_ngc == 0)) {
        (true, xav_amir_mk_stf(ins, prev_ins, st, sw, l2b, code_lbls, nrsp, 0, pfl, am1, b1, al_at(st, 5), al_at(st, 6), soffs1, aux1, al_at(st, 9), map_put(fpm1, 38, hm), al_at(st, 11), al_at(st, 12), cd1), None)
    } else if ((imm >> 8) == 5921370) {
        (None, st, concat(fn_name, "@", idx.to_string(), ": R4 violation: ", (if (hm > 0) { "" } else { "malformed " }), "no-heap-regs frame header push-i ", imm.to_string(), (if (hm > 0) { " outside no-heap-regs function" } else { "" })))
    } else if (imm < 0) {
        (None, st, concat(fn_name, "@", idx.to_string(), ": negative prologue nslots ", imm.to_string()))
    } else if (imm >= 65536) {
        (None, st, concat(fn_name, "@", idx.to_string(), ": prologue push-i ", imm.to_string(), " is no GC slot count (the GC scans only counts below 65536)"))
    } else {
        (true, xav_amir_mk_stf(ins, prev_ins, st, sw, l2b, code_lbls, nrsp, imm, (if ((meta_ngc > 0) && (imm < meta_ngc)) { xav_flag_set(pfl, 1024) } else { pfl }), am1, b1, al_at(st, 5), al_at(st, 6), soffs1, aux1, al_at(st, 9), fpm1, al_at(st, 11), al_at(st, 12), cd1), None)
    }
}

/// Transfer for push r (18), push-i (20) and pop r (19): frame-slot, saved-register and prologue checks plus the
/// pushed or popped slot's value kind.
// local
fn xav_amir_step_push_pop(ins: Vec<Val>, prev_ins: Val, st: XaiAmirSt, fn_name: String, idx: i64, meta_ngc: Val, l2b: XaiStrIntMap, code_lbls: XaiStrSet, sw: i64, f4: i64, soffs1: Val, am1: i64, b1: i64, aux1: i64, fpm1: XaiFpMap, cd1: i64, in_mir_nhr: bool) -> Val {
    let op = head(ins);
    let rsp = al_at(st, 0);
    let nslots = al_at(st, 1);
    let flags = al_at(st, 2);
    let amask = al_at(st, 3);
    let vk = al_at(st, 5);
    let rslots = al_at(st, 6);
    let aux = al_at(st, 8);
    let nfx = al_at(st, 9);
    let fpm = al_at(st, 10);
    let ubnds = al_at(st, 11);
    let um = al_at(st, 12);
    let framed = xav_flag_pm(flags, 1);
    let has_pushi = xav_flag_pm(flags, 2);
    let rbp_saved = xav_flag_pm(flags, 4);
    let in_gc_pro = xav_flag_pm(flags, 512);
    let nhi = (if (xav_hi(flags) > nslots) { xav_hi(flags) } else { nslots });
    if (op == 18) {
        let r = xav_i1(ins);
        let nrsp = al_wrap((rsp - 8));
        let poff = al_wrap((nrsp + 8));
        if ((r == 5) && (al_truthy(&(framed)) || (!(rsp == 0)) || al_truthy(&(rbp_saved)))) {
            (None, st, concat(fn_name, "@", idx.to_string(), ": non-canonical push rbp"))
        } else if ((!al_truthy(&(framed))) && ((r == 12) || (r == 13)) && (!al_truthy(&(in_mir_nhr)))) {
            (None, st, concat(fn_name, "@", idx.to_string(), ": R4 violation: unframed push of heap register ", xav_reg_name(r), " outside no-heap-regs function"))
        } else if (al_truthy(&(framed)) && (!al_truthy(&(has_pushi))) && (rsp == -8)) {
            (None, st, concat(fn_name, "@", idx.to_string(), ": R4 violation: framed prologue must start with push-i nslots"))
        } else if (al_truthy(&(framed)) &&
            al_truthy(&(has_pushi)) &&
            ((poff > -16) || al_truthy(&(xav_amir_soffs_overlap_p(soffs1, poff, al_wrap((poff + 8))))))) {
            (None, st, concat(fn_name, "@", idx.to_string(), ": R3/R4 violation: push overwrites protected frame slot"))
        } else if ((!al_truthy(&(framed))) &&
            (!soffs1.is_none()) &&
            al_truthy(&(xav_amir_soffs_overlap_p(soffs1, nrsp, al_wrap((nrsp + 8)))))) {
            (None, st, concat(fn_name, "@", idx.to_string(), ": R3/R4 violation: push overwrites protected frame slot"))
        } else {
            let csb = xav_amir_cs_saved_bit(r);
            let is_pro_save = if al_truthy(&(framed)) {
                if al_truthy(&(has_pushi)) {
                    if al_truthy(&(in_gc_pro)) {
                        if (nslots > 0) {
                            if (!(csb == 0)) {
                                if (!(al_truthy(&(xav_flag_pm(f4, csb))))) {
                                    xav_amir_is_gc_slot_p(framed, has_pushi, nslots, poff)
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
            };
            let is_cp_save = xav_amir_compact_push_cs_p(r, framed, rbp_saved, meta_ngc, flags, fpm, soffs1, in_mir_nhr);
            let nfl = (if ((r == 5) && (!al_truthy(&(framed))) && (rsp == 0) && (!al_truthy(&(rbp_saved)))) { xav_flag_set(f4, 4) } else { (if (al_truthy(&(is_pro_save)) || (al_truthy(&(is_cp_save)) && (!(csb == 0)))) { xav_flag_set(f4, csb) } else { xav_flag_clr(f4, 512) }) });
            let soffs2 = (if al_truthy(&(is_pro_save)) { xav_amir_soffs_put(soffs1, r, poff) } else { (if al_truthy(&(is_cp_save)) { xav_amir_soffs_put(soffs1, r, nrsp) } else { soffs1 }) });
            let nrslots = if (al_truthy(&(framed)) && (!al_truthy(&(is_pro_save))) && (poff <= -16)) {
                {
                    let rk = xav_vk_get(vk, r);
                    if al_truthy(&(xav_amir_adr_reg_p(r, amask, aux, fpm, al_at(st, 13)))) {
                        xav_rs_put(rslots, poff, sym("adr"))
                    } else if ((rk == 2) || (rk == 0)) {
                        xav_rs_put(rslots, poff, true)
                    } else if al_truthy(&(xav_nfx_p(nfx, r))) {
                        xav_rs_put(
                            rslots,
                            poff,
                            if ((!(al_truthy(&(xav_cd_np60_p(al_at(st, 13)))))) ||
                                    al_truthy(&(xav_amir_nfx_ptr_p(nfx, al_at(st, 13), r)))) {
                                sym("nfx")
                            } else {
                                sym("nfx-nil")
                            }
                        )
                    } else {
                        xav_rs_del(rslots, poff)
                    }
                }
            } else {
                rslots
            };
            (true, xav_amir_mk_stf(ins, prev_ins, st, sw, l2b, code_lbls, nrsp, nslots, nfl, am1, b1, vk, nrslots, soffs2, aux1, if (al_truthy(&(framed)) && (poff <= -16)) {
                xav_nilsm_put(nfx, poff, (if (!al_truthy(&(is_pro_save))) { xav_nilm_p(nfx, r) } else { None }))
            } else {
                nfx
            }, fpm1, ubnds, um, cd1), None)
        }
    } else if (op == 20) {
        let imm = xav_i1(ins);
        let nrsp = al_wrap((rsp - 8));
        let poff = al_wrap((nrsp + 8));
        if (al_truthy(&(framed)) && (!al_truthy(&(has_pushi))) && (rsp == -8)) {
            xav_amir_step_pushi_pro(ins, prev_ins, st, fn_name, idx, meta_ngc, l2b, code_lbls, sw, f4, soffs1, am1, b1, aux1, fpm1, cd1, in_mir_nhr)
        } else if ((al_truthy(&(framed)) &&
                al_truthy(&(has_pushi)) &&
                ((poff > -16) || al_truthy(&(xav_amir_soffs_overlap_p(soffs1, poff, al_wrap((poff + 8))))))) ||
            ((!al_truthy(&(framed))) &&
                (!soffs1.is_none()) &&
                al_truthy(&(xav_amir_soffs_overlap_p(soffs1, nrsp, al_wrap((nrsp + 8))))))) {
            (None, st, concat(fn_name, "@", idx.to_string(), ": R3/R4 violation: push-i overwrites protected frame slot"))
        } else {
            let nfl = xav_flag_clr(f4, 512);
            let nrslots = if (al_truthy(&(framed)) && (poff <= -16)) {
                (if (imm == 7) { xav_rs_put(
                    rslots,
                    poff,
                    (if al_truthy(&(xav_cd_np60_p(al_at(st, 13)))) { sym("nfx-nil") } else { sym("nfx") })
                ) } else { (if (al_mod(imm, 8) == 0) { xav_rs_del(rslots, poff) } else { xav_rs_put(rslots, poff, true) }) })
            } else {
                rslots
            };
            (true, xav_amir_mk_stf(ins, prev_ins, st, sw, l2b, code_lbls, nrsp, nslots, nfl, am1, b1, vk, nrslots, soffs1, aux1, (if (al_truthy(&(framed)) && (poff <= -16)) { xav_nilsm_put(nfx, poff, None) } else { nfx }), fpm1, ubnds, um, cd1), None)
        }
    } else if (op == 19) {
        let r = xav_i1(ins);
        let nrsp = al_wrap((rsp + 8));
        let is_cp_pop = xav_amir_compact_pop_cs_p(19, r, framed, rbp_saved, rsp, soffs1);
        if (r == 4) {
            (None, st, concat(fn_name, "@", idx.to_string(), ": forbidden pop rsp"))
        } else if (nrsp > 0) {
            (None, st, concat(fn_name, "@", idx.to_string(), ": pop underflow (rsp > 0)"))
        } else if ((r == 5) && ((!al_truthy(&(rbp_saved))) || (!(rsp == -8)))) {
            (None, st, concat(fn_name, "@", idx.to_string(), ": non-canonical pop rbp"))
        } else if (al_truthy(&(framed)) &&
            al_truthy(&(if al_truthy(&(has_pushi)) {
                if (nrsp > -16) {
                    true
                } else {
                    if ((nhi > 0) && (nrsp > al_wrap((-8 * al_wrap((nhi + 2)))))) {
                        true
                    } else {
                        xav_amir_soffs_popped_p(soffs1, al_wrap((nrsp + 8)))
                    }
                }
            } else {
                (nrsp > -8)
            }))) {
            (None, st, concat(fn_name, "@", idx.to_string(), ": R3/R4 violation: pop rises into protected frame slot"))
        } else if ((!al_truthy(&(framed))) &&
            (!al_truthy(&(is_cp_pop))) &&
            (!soffs1.is_none()) &&
            al_truthy(&(xav_amir_soffs_popped_p(soffs1, nrsp)))) {
            (None, st, concat(fn_name, "@", idx.to_string(), ": R3/R4 violation: compact pop reg mismatch for saved callee-saved slot"))
        } else if (al_truthy(&(rbp_saved)) && (!(r == 5)) && (nrsp > -8)) {
            (None, st, concat(fn_name, "@", idx.to_string(), ": R3/R4 violation: pop rises above saved rbp slot"))
        } else {
            let poff = al_wrap((rsp + 8));
            let rtag = (if (al_truthy(&(framed)) && (poff <= -16)) { xav_rs_get(rslots, poff) } else { None });
            let nfl = (if (r == 5) { xav_flag_clr(f4, 35391) } else { (if (al_truthy(&(is_cp_pop)) && (!(xav_amir_cs_saved_bit(r) == 0))) { xav_flag_clr(xav_flag_clr(f4, xav_amir_cs_saved_bit(r)), 512) } else { xav_flag_clr(f4, 512) }) });
            let nsoffs = (if (r == 5) { None } else { (if al_truthy(&(is_cp_pop)) { xav_amir_soffs_del(soffs1, r) } else { soffs1 }) });
            let nrslots = if (al_truthy(&(framed)) && (!(al_eq(rtag, sym("adr"))))) {
                xav_rs_del(rslots, poff)
            } else {
                rslots
            };
            let pop_vk = (if ((r == 5) || (!al_truthy(&(framed)))) { 2 } else { (if (poff > -16) { 2 } else { (if (al_eq(rtag, sym("nfx")) || al_eq(rtag, sym("nfx-nil")) || al_eq(rtag, sym("fx"))) { 1 } else { (if al_eq(rtag, sym("uninit")) { if ((!(al_truthy(&(xav_flag_pm(f4, 1024))))) ||
                    al_truthy(&(xav_cd_k57_p(al_at(st, 13)))) ||
                    al_truthy(&(xav_amir_is_gc_slot_p(framed, has_pushi, nhi, poff)))) {
                2
            } else {
                3
            } } else { (if (!rtag.is_none()) { 2 } else { 3 }) }) }) }) });
            let nnfx = xav_nilm_step_pop(nfx, r, framed, poff, rtag);
            (true, xav_amir_mk_stf(ins, prev_ins, st, sw, l2b, code_lbls, nrsp, nslots, nfl, am1, b1, xav_vk_set(vk, r, pop_vk), nrslots, nsoffs, aux1, nnfx, (if (r == 5) { xav_amir_nhr_teardown_fpm(fpm1) } else { fpm1 }), ubnds, um, cd1), None)
        }
    } else {
        None
    }
}

/// Transfer for the rsp/rbp frame moves (mov rbp,rsp / mov rsp,rbp) and rsp arithmetic (sub/add rsp, k).
// local
fn xav_amir_step_rsp(ins: Vec<Val>, prev_ins: Val, st: XaiAmirSt, fn_name: String, idx: i64, l2b: XaiStrIntMap, code_lbls: XaiStrSet, sw: i64, f4: i64, soffs1: Val, am1: i64, b1: i64, aux1: i64, fpm1: XaiFpMap, cd1: i64) -> Val {
    let op = head(ins);
    let rsp = al_at(st, 0);
    let nslots = al_at(st, 1);
    let flags = al_at(st, 2);
    let vk = al_at(st, 5);
    let rslots = al_at(st, 6);
    let nfx = al_at(st, 9);
    let ubnds = al_at(st, 11);
    let um = al_at(st, 12);
    let framed = xav_flag_pm(flags, 1);
    let has_pushi = xav_flag_pm(flags, 2);
    let rbp_saved = xav_flag_pm(flags, 4);
    let gc_lo = al_wrap((-8 * al_wrap((nslots + 1))));
    let nhi = (if (xav_hi(flags) > nslots) { xav_hi(flags) } else { nslots });
    if ((op == 1) && (xav_i1(ins) == 5) && (xav_i2(ins) == 4)) {
        (true, xav_amir_mk_stf(ins, prev_ins, st, sw, l2b, code_lbls, rsp, nslots, xav_flag_clr(xav_flag_set(f4, 1), 32768), am1, b1, vk, rslots, soffs1, aux1, nfx, fpm1, ubnds, um, cd1), None)
    } else if ((op == 1) && (xav_i1(ins) == 4) && (xav_i2(ins) == 5)) {
        if (!(al_truthy(&(framed)) && al_truthy(&(rbp_saved)))) {
            (None, st, concat(fn_name, "@", idx.to_string(), ": illegal mov rsp, rbp"))
        } else {
            (true, xav_amir_mk_stf(ins, prev_ins, st, sw, l2b, code_lbls, -8, nslots, xav_flag_set(xav_flag_clr(f4, 2619), 32768), am1, b1, vk, 0, None, aux1, (nfx & 4294967295), xav_amir_nhr_teardown_fpm(fpm1), ubnds, um, cd1), None)
        }
    } else if ((op == 12) && (xav_i1(ins) == 4)) {
        let k = xav_i2(ins);
        if (al_truthy(&(framed)) && (!al_truthy(&(has_pushi))) && (rsp == -8)) {
            (None, st, concat(fn_name, "@", idx.to_string(), ": R4 violation: framed prologue missing push-i nslots"))
        } else if ((k < 0) || (!((k & 7) == 0))) {
            (None, st, concat(fn_name, "@", idx.to_string(), ": invalid sub rsp, ", k.to_string()))
        } else {
            let nrsp = al_wrap((rsp - k));
            let nrslots0 = if (al_truthy(&(framed)) && al_truthy(&(has_pushi)) && (nslots > 0)) {
                xav_amir_taint_gc_range(al_wrap((nrsp + 8)), al_wrap((rsp + 8)), gc_lo, rslots)
            } else {
                rslots
            };
            let nrslots = if al_truthy(&(framed)) {
                xav_amir_uninit_below_window(al_wrap((nrsp + 8)), al_wrap((rsp + 8)), nslots, nrslots0, None)
            } else {
                nrslots0
            };
            (true, xav_amir_mk_stf(ins, prev_ins, st, sw, l2b, code_lbls, nrsp, nslots, xav_flag_clr(f4, 512), am1, b1, vk, nrslots, soffs1, aux1, if al_truthy(&(framed)) {
                xav_nilsm_clr_range(nfx, al_wrap((nrsp + 8)), al_wrap((rsp + 8)))
            } else {
                nfx
            }, fpm1, ubnds, um, cd1), None)
        }
    } else if ((op == 11) && (xav_i1(ins) == 4)) {
        let k = xav_i2(ins);
        let nrsp = al_wrap((rsp + k));
        if ((k < 0) ||
            (!((k & 7) == 0)) ||
            (nrsp > 0) ||
            (al_truthy(&(rbp_saved)) && (nrsp > -8)) ||
            ((!al_truthy(&(framed))) &&
                (!soffs1.is_none()) &&
                al_truthy(&(xav_amir_soffs_popped_p(soffs1, nrsp)))) ||
            (al_truthy(&(framed)) &&
                al_truthy(&(if al_truthy(&(has_pushi)) {
                    if (nrsp > -16) {
                        true
                    } else {
                        if ((nhi > 0) && (nrsp > al_wrap((-8 * al_wrap((nhi + 2)))))) {
                            true
                        } else {
                            xav_amir_soffs_popped_p(soffs1, al_wrap((nrsp + 8)))
                        }
                    }
                } else {
                    (nrsp > -8)
                })))) {
            (None, st, concat(fn_name, "@", idx.to_string(), ": invalid add rsp, ", k.to_string()))
        } else {
            (true, xav_amir_mk_stf(ins, prev_ins, st, sw, l2b, code_lbls, nrsp, nslots, xav_flag_clr(f4, 512), am1, b1, vk, rslots, soffs1, aux1, if al_truthy(&(framed)) {
                xav_nilsm_clr_range(nfx, al_wrap((rsp + 8)), al_wrap((nrsp + 8)))
            } else {
                nfx
            }, fpm1, ubnds, um, cd1), None)
        }
    } else {
        None
    }
}

/// Build the post-call MIR state for a verified returning call (`is-gc-call` / optional verifier IPRA summary).
// local
fn xav_amir_call_post_st(ins: Vec<Val>, prev_ins: Val, st: XaiAmirSt, fn_name: String, tgt: Val, is_gc_call: bool, rt_tbls: Val, l2b: XaiStrIntMap, code_lbls: XaiStrSet, sw: i64, f4: i64, soffs1: Val, am1: i64, b1: i64, aux1: i64) -> XaiAmirSt {
    let rsp = al_at(st, 0);
    let nslots = al_at(st, 1);
    let vk = al_at(st, 5);
    let rslots = al_at(st, 6);
    let nfx = al_at(st, 9);
    let fpm = al_at(st, 10);
    let ubnds = al_at(st, 11);
    let um = al_at(st, 12);
    let framed = xav_flag_pm(al_at(st, 2), 1);
    let mir_ipra = xav_rt_tbl(rt_tbls, 13, None);
    let is_wrs = (tgt == "rt_x64_wr_slow");
    let ipra_call_p = if (!al_truthy(&(is_wrs))) {
        if (head(ins) == 9) {
            if stringp(tgt) {
                if al_truthy(&(xav_rt_in_ipra_p(rt_tbls, fn_name))) {
                    ((!mir_ipra.is_none()) && mir_ipra.contains_key(tgt))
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
    let w_ipra = (if al_truthy(&(ipra_call_p)) { mir_ipra.get(tgt) } else { 0 });
    let writes_rax = ((!al_truthy(&(is_wrs))) && ((!al_truthy(&(ipra_call_p))) || (!((w_ipra & 1) == 0))));
    let (gset, gclr, _xset, _xclr) = if al_truthy(&(ipra_call_p)) {
    ((w_ipra & 4038), (if al_truthy(&(writes_rax)) { 1 } else { 0 }), 0, 0)
} else {
    xav_call_clobber_masks(tgt, rt_tbls, xav_rt_tbl(rt_tbls, 8, HashMap::new()))
};
    let is_alloc_call = ((tgt == "rt_alloc") || (tgt == "rt_alloc_slow"));
    let is_f64abi_tgt = (if stringp(tgt) { xav_str_ends_with_p(tgt, "$f64") } else { None });
    let is_user_call = (if (!al_truthy(&(is_f64abi_tgt))) { xav_mv_user_call_p(tgt) } else { None });
    let ret_vk = if (al_truthy(&(is_f64abi_tgt)) ||
            al_truthy(&(is_alloc_call)) ||
            al_truthy(&(xav_rt_i64_unbox_p(tgt)))) {
        2
    } else {
        1
    };
    let vk0 = xav_vk_clobber_mask_loop(vk, gset, 0);
    let vk1a = (if al_truthy(&(is_wrs)) { xav_vk_set(vk0, 10, 2) } else { (if al_truthy(&(writes_rax)) { xav_vk_set(vk0, 0, ret_vk) } else { vk0 }) });
    let vk1 = if (al_truthy(&(is_user_call)) && (!al_truthy(&(ipra_call_p))) && (!(tgt == "rt_b_funcall"))) {
        xav_vk_set(xav_vk_set(xav_vk_set(vk1a, 2, 1), 1, 1), 8, 1)
    } else {
        vk1a
    };
    let in_mir_nhr = xav_rt_in_nhr_p(rt_tbls, fn_name);
    let r12_nhr_p = if al_truthy(&(in_mir_nhr)) {
        in_mir_nhr
    } else {
        ((fpm.len() > 0) && (!((al_map_get_or(fpm, 39, 0) & 5) == 0)))
    };
    let wcall = (gset | gclr);
    let keep = ((wcall ^ 65535) & 65535);
    let nam = (if al_truthy(&(is_gc_call)) { (if al_truthy(&(is_alloc_call)) { 4097 } else { 4096 }) } else { (if al_truthy(&(is_wrs)) { (am1 & keep) } else { (if al_truthy(&(r12_nhr_p)) { (am1 & 49160) } else { ((am1 & 53256) | 4096) }) }) });
    let nb1 = (if al_truthy(&(is_gc_call)) { 0 } else { (if al_truthy(&(is_wrs)) { (b1 & keep) } else { (b1 & 53256) }) });
    let naux_fx = {
        let fx_keep = (if al_truthy(&(is_wrs)) { keep } else { (if ((!al_truthy(&(ipra_call_p))) &&
            stringp(tgt) &&
            ((xav_rt_tbl(rt_tbls, 1, HashMap::new())).contains_key(tgt) ||
                (xav_rt_tbl(rt_tbls, 2, HashMap::new())).contains_key(tgt))) { (keep & 53199) } else { 49160 }) });
        let cs_fx = ((aux1 >> 16) & fx_keep);
        if (al_truthy(&(xav_rt_fx_ret_p(tgt))) ||
            (al_truthy(&(writes_rax)) &&
                (!al_truthy(&(is_f64abi_tgt))) &&
                stringp(tgt) &&
                al_truthy(&({
                    let fxm = xav_rt_tbl(rt_tbls, 22, None);
                    ((!fxm.is_none()) && fxm.contains_key(xav_norm_callee_fn(tgt)))
                })))) {
            (cs_fx | 1)
        } else {
            cs_fx
        }
    };
    let naux = xav_amir_pack_aux(0, naux_fx, 0);
    let nnfx0 = xav_nfx_clr_mask(nfx, (wcall | (if al_truthy(&(writes_rax)) { 1 } else { 0 })));
    let nnfx = (if al_truthy(&(writes_rax)) { xav_nfx_put(nnfx0, 0, xav_rt_nonfx_ret_p(tgt)) } else { nnfx0 });
    let nfpm0 = if al_truthy(&(xav_fpm_bare_p(fpm))) {
        fpm
    } else {
        xav_amir_llbl_clr(
            if al_truthy(&(is_wrs)) {
                xav_fpm_del_mask(fpm, wcall)
            } else {
                xav_fpm_catch_changed(xav_fpm_del_mask(fpm, wcall))
            },
            (if al_truthy(&(is_wrs)) { wcall } else { (if (tgt == "rt_tail_guard_chk") { 0 } else { gclr }) })
        )
    };
    let nfpm = xav_amir_nz_step_call(
        (if al_truthy(&(is_wrs)) { keep } else { 49160 }),
        fpm,
        xav_amir_hp_step_call(tgt, fpm, nfpm0)
    );
    let ncd = xav_amir_call_dead_cd(al_at(st, 13), tgt, gset, gclr);
    let nfl_call = {
        let fc = xav_flag_clr(f4, 31232);
        if (al_truthy(&(is_user_call)) && (!al_truthy(&(ipra_call_p)))) {
            xav_flag_set(fc, 16384)
        } else {
            fc
        }
    };
    let (nub, num) = (if al_truthy(&(ipra_call_p)) { (HashMap::new(), 0) } else { (if (um == 0) { (ubnds, 0) } else { xav_ubnd_del_mask(ubnds, um, wcall) }) });
    let nst = xav_amir_mk_stf(ins, prev_ins, st, sw, l2b, code_lbls, rsp, nslots, nfl_call, nam, nb1, vk1, if (al_truthy(&(is_gc_call)) && al_truthy(&(framed)) && al_truthy(&(xav_flag_pm(f4, 1024)))) {
        xav_amir_uninit_below_window(al_wrap((rsp + 8)), -8, nslots, rslots, true)
    } else {
        rslots
    }, soffs1, naux, nnfx, nfpm, nub, num, ncd);
    if (al_truthy(&(ipra_call_p)) && (!(((sw >> 32) & 2) == 0))) {
        let fkeep = ((al_at(st, 14) | gset) & (if al_truthy(&(writes_rax)) { 4038 } else { 4039 }));
        xav_amir_st_cfi(nst, (al_at(nst, 14) | fkeep), al_at(nst, 15), al_at(nst, 16))
    } else {
        nst
    }
}

/// "" or why call or trap transfer `op` to `tgt` (state `st` before it) may reach rt_restore_heap_regs, which reloads r12
/// and r13 as the `[rbp-8]` word of every frame on the rbp chain names, while rbp names this frame but `[rbp-8]` is not
/// its verified prologue word, so a word earlier code left there (a forged `0x5A5A5A__`) would hijack r12/r13. After
/// `mov rbp, rsp` (rsp -8) until the prologue push-i, only a `call` of a trap may run: its own return address fills
/// `[rbp-8]` (the compiler's trap frame `push rbp; mov rbp, rsp; call trap`). After `mov rsp, rbp` frees the word,
/// nothing may until `pop rbp` (flag 32768).
// local
fn xav_amir_fp_hdr_err(st: XaiAmirSt, op: i64, tgt: Val, fn_name: String, idx: i64) -> String {
    let fl = al_at(st, 2);
    if (al_truthy(&(xav_flag_pm(fl, 1))) &&
        (!(al_truthy(&(xav_flag_pm(fl, 2))))) &&
        (!((op == 9) && (al_at(st, 0) == -8) && al_truthy(&(xav_trap_label_p(tgt)))))) {
        concat(fn_name, "@", idx.to_string(), ": R4 violation: call/trap ", (if tgt.is_none() { "<indirect>" } else { tgt.to_string() }), " before the prologue push-i writes the frame header [rbp-8]")
    } else if al_truthy(&(xav_flag_pm(fl, 32768))) {
        concat(fn_name, "@", idx.to_string(), ": R4 violation: call/trap ", (if tgt.is_none() { "<indirect>" } else { tgt.to_string() }), " after mov rsp, rbp freed the frame header [rbp-8] that rbp still names")
    } else {
        ""
    }
}

/// Check whether a call or trap transfer to `tgt` is permitted while `r12`/`r13` is borrowed (`fpm[38]` or
/// `fpm[39] != 0`): framed `0x5A5A5A__` callers allow `rt_restore_heap_regs`-backed noreturn traps and `mir-nhr`
/// callees; unframed compact `push r12`/`r13` callers allow only trap-free `mir-nhr` callees (`tk == 0`), or
/// `ipra-noreturn` fatal traps (`tk <= 1`) inside closed-world `--strict-unpriv` no-TC dumps. Returns `""` or why.
// local
fn xav_amir_nhr_call_err(op: i64, tgt: Val, framed: bool, fpm: XaiFpMap, is_trap: bool, is_local_nogc: bool, rt_tbls: Val, fn_name: String, idx: i64) -> String {
    if ((fpm.len() == 0) || ((!fpm.contains_key(38)) && (al_map_get_or(fpm, 39, 0) == 0))) {
        ""
    } else {
        let strict_noalloc = xav_rt_tbl(rt_tbls, 0, HashMap::new());
        let mir_nhr = xav_rt_tbl(rt_tbls, 5, None);
        let strict_p = xav_rt_strict_unpriv_p(rt_tbls);
        let dump_no_tc = xav_rt_tbl(rt_tbls, 14, None);
        let framed_nhr = (if al_truthy(&(framed)) { fpm.contains_key(38) } else { None });
        let closed_fatal_ok = if (!al_truthy(&(framed))) {
            (if al_truthy(&(strict_p)) { dump_no_tc } else { None })
        } else {
            None
        };
        let tnm = (if tgt.is_none() { "<indirect>" } else { tgt.to_string() });
        if al_truthy(&(is_trap)) {
            if al_truthy(&(framed_nhr)) {
                ""
            } else if (al_truthy(&(closed_fatal_ok)) && stringp(tgt) && al_truthy(&(xav_amir_ipra_noreturn_p(tgt)))) {
                ""
            } else {
                concat(fn_name, "@", idx.to_string(), ": R4 violation: unwinding/non-restorable trap ", tnm, " while r12/r13 borrowed")
            }
        } else if (op == 59) {
            concat(fn_name, "@", idx.to_string(), ": R4 violation: heap-register-clobbering call <indirect> while r12/r13 borrowed")
        } else if (al_truthy(&(framed_nhr)) &&
            stringp(tgt) &&
            al_truthy(&(xav_amir_rt_nhr_safe_p(tgt, strict_noalloc)))) {
            ""
        } else if (al_truthy(&(is_local_nogc)) && stringp(tgt)) {
            let ctk = al_map_get_or(mir_nhr, tgt, 2);
            if al_truthy(&(framed_nhr)) {
                ""
            } else if (ctk == 0) {
                ""
            } else if (al_truthy(&(closed_fatal_ok)) && (ctk <= 1)) {
                ""
            } else {
                concat(fn_name, "@", idx.to_string(), ": R4 violation: trap-reaching call ", tnm, " while r12/r13 compact-saved")
            }
        } else {
            concat(fn_name, "@", idx.to_string(), ": R4 violation: heap-register-clobbering call ", tnm, " while r12/r13 borrowed")
        }
    }
}

/// Transfer for call (9) / call-r (59): R1 and R4 checks at the safepoint, then the post-call clobbered state.
// local
fn xav_amir_step_call(ins: Vec<Val>, prev_ins: Val, st: XaiAmirSt, fn_name: String, idx: i64, meta_ngc: Val, rt_tbls: Val, l2b: XaiStrIntMap, code_lbls: XaiStrSet, sw: i64, f4: i64, soffs1: Val, am1: i64, b1: i64, aux1: i64) -> Val {
    let op = head(ins);
    let rsp = al_at(st, 0);
    let nslots = al_at(st, 1);
    let flags = al_at(st, 2);
    let vk = al_at(st, 5);
    let rslots = al_at(st, 6);
    let fpm = al_at(st, 10);
    let framed = xav_flag_pm(flags, 1);
    let has_pushi = xav_flag_pm(flags, 2);
    let strict_noalloc = xav_rt_tbl(rt_tbls, 0, HashMap::new());
    let mir_nhr = xav_rt_tbl(rt_tbls, 5, None);
    let gc_lo = al_wrap((-8 * al_wrap((nslots + 1))));
    let nhi = (if (xav_hi(flags) > nslots) { xav_hi(flags) } else { nslots });
    let tgt = (if (op == 9) { xav_i1(ins) } else { None });
    let is_trap = (if (!tgt.is_none()) { xav_trap_label_p(tgt) } else { None });
    let is_local_nogc = ((op == 9) && (stringp(tgt) && ((!mir_nhr.is_none()) && mir_nhr.contains_key(tgt))));
    let is_gc_call = (
        (!al_truthy(&(is_trap))) &&
        (tgt.is_none() || ((!strict_noalloc.contains_key(tgt)) && (!al_truthy(&(is_local_nogc)))))
    );
    let perr = xav_amir_call_prov_err(op, (if (op == 59) { xav_i1(ins) } else { tgt }), st, rt_tbls, fn_name, idx);
    let nhr_cerr = xav_amir_nhr_call_err(op, tgt, framed, fpm, is_trap, is_local_nogc, rt_tbls, fn_name, idx);
    if ((rsp > 0) || (!((rsp & 7) == 0))) {
        (None, st, concat(fn_name, "@", idx.to_string(), ": unaligned/positive rsp=", rsp.to_string(), " at call"))
    } else if ((!al_truthy(&(framed))) &&
        (!al_truthy(&(is_trap))) &&
        al_truthy(&(is_local_nogc)) &&
        (!((rsp & 15) == 8))) {
        (None, st, concat(fn_name, "@", idx.to_string(), ": unaligned rsp=", rsp.to_string(), " at unframed call (need rsp == -8 mod 16)"))
    } else if ((op == 59) && (fpm.len() > 0) && (!((al_map_get_or(fpm, 36, 0) & xav_bitm(xav_i1(ins))) == 0))) {
        (None, st, concat(fn_name, "@", idx.to_string(), ": forbidden indirect call-r to local code label"))
    } else if ((op == 9) &&
        (fpm.len() > 0) &&
        al_truthy(&(xav_amir_llbl_reg_p(fpm, xav_amir_tramp_target_reg(tgt))))) {
        (None, st, concat(fn_name, "@", idx.to_string(), ": forbidden indirect transfer through ", tgt, " to local code label in ", xav_reg_name(xav_amir_tramp_target_reg(tgt))))
    } else if (al_truthy(&(is_trap)) && (tgt == "rt_unwind_return") && (!(xav_amir_deliver_err(st, 1) == ""))) {
        (None, st, concat(fn_name, "@", idx.to_string(), ": ", xav_amir_deliver_err(st, 1)))
    } else if al_truthy(&(xav_amir_nhr_unsaved_decl_p(fpm))) {
        (None, st, concat(fn_name, "@", idx.to_string(), ": R4 violation: call/trap ", (if tgt.is_none() { "<indirect>" } else { tgt }), " before declared r12/r13 save"))
    } else if (!(nhr_cerr == "")) {
        (None, st, nhr_cerr)
    } else if ((!al_truthy(&(is_gc_call))) && (!(xav_amir_fp_hdr_err(st, op, tgt, fn_name, idx) == ""))) {
        (None, st, xav_amir_fp_hdr_err(st, op, tgt, fn_name, idx))
    } else if (al_truthy(&(is_trap)) && (!(perr == ""))) {
        (None, st, perr)
    } else if al_truthy(&(is_trap)) {
        (true, xav_amir_st_fin(ins, prev_ins, st, sw, l2b, code_lbls, st), None)
    } else if (al_truthy(&(is_gc_call)) && (!(al_truthy(&(framed)) && al_truthy(&(has_pushi))))) {
        (None, st, concat(fn_name, "@", idx.to_string(), ": R4 violation: GC-capable call ", (if tgt.is_none() { "<indirect>" } else { tgt }), " without counted frame header"))
    } else if (al_truthy(&(is_gc_call)) &&
        (meta_ngc > 0) &&
        (nslots < meta_ngc) &&
        (!(al_truthy(&(xav_flag_pm(f4, 1024)))))) {
        (None, st, concat(fn_name, "@", idx.to_string(), ": R4 violation: push-i nslots=", nslots.to_string(), " smaller than required GC slots ", meta_ngc.to_string()))
    } else if (al_truthy(&(is_gc_call)) && (nhi > 0) && (rsp > al_wrap((-8 * al_wrap((nhi + 2)))))) {
        (None, st, concat(fn_name, "@", idx.to_string(), ": R4 violation: nslots=", nhi.to_string(), " exceeds allocated stack rsp=", rsp.to_string()))
    } else if (al_truthy(&(is_gc_call)) &&
        (nhi > 0) &&
        al_truthy(&(xav_amir_rslots_bad_p(rslots, framed, has_pushi, nslots, nhi)))) {
        (None, st, concat(fn_name, "@", idx.to_string(), ": R1 violation: raw/uninit value live in GC-root slot at call ", (if tgt.is_none() { "<indirect>" } else { tgt })))
    } else if (al_truthy(&(is_gc_call)) &&
        (nhi > 0) &&
        ((al_truthy(&(xav_flag_pm(f4, 8))) && (xav_vk_get(vk, 3) == 2)) ||
            (al_truthy(&(xav_flag_pm(f4, 16))) && (xav_vk_get(vk, 14) == 2)) ||
            (al_truthy(&(xav_flag_pm(f4, 32))) && (xav_vk_get(vk, 15) == 2)))) {
        (None, st, concat(fn_name, "@", idx.to_string(), ": R1 violation: raw unboxed value in callee-saved GC root reg at call ", (if tgt.is_none() { "<indirect>" } else { tgt })))
    } else if (al_truthy(&(is_gc_call)) &&
        al_truthy(&(xav_flag_pm(f4, 1024))) &&
        al_truthy(&(framed)) &&
        (meta_ngc > 0) &&
        (!(xav_amir_fpm_uncounted_gc_err(fpm, 0, nslots, meta_ngc, gc_lo) == ""))) {
        (None, st, concat(fn_name, "@", idx.to_string(), ": ", xav_amir_fpm_uncounted_gc_err(fpm, 0, nslots, meta_ngc, gc_lo)))
    } else if (!(perr == "")) {
        (None, st, perr)
    } else {
        (true, xav_amir_call_post_st(ins, prev_ins, st, fn_name, tgt, is_gc_call, rt_tbls, l2b, code_lbls, sw, f4, soffs1, am1, b1, aux1), None)
    }
}

/// Post-call slot-13 word: a user call marks every caller-saved GPR it may leave behind (`gset`) dead and any other
/// call keeps the dead marks of registers it does not return (`gclr`); a multi-value count set or published before
/// the call turns bad; `cd.adr` clears clobbered GPRs, `cd.ptr60` clears clobbered GPRs (and `rax` when overwritten)
/// and sets bit 0 when `tgt` returns a non-fixnum pointer, and sticky bit 20 / bits 53..55 (`k57..59`) are preserved.
// local
fn xav_amir_call_dead_cd(cd: i64, tgt: Val, gset: i64, gclr: i64) -> i64 {
    let wrs = (tgt == "rt_x64_wr_slow");
    let wcall = (gset | gclr);
    let c0 = xav_cd_dead(cd);
    let cprev = (c0 & ((gclr ^ 65535) & 65535));
    let c1 = if (al_truthy(&(xav_mv_user_call_p(tgt))) || al_truthy(&(wrs))) {
        (cprev | gset)
    } else {
        cprev
    };
    let mv0 = xav_cd_mv(cd);
    let mv1 = (if al_truthy(&(wrs)) { mv0 } else { (if ((mv0 & 7) >= 2) { (mv0 | 8) } else { 0 }) });
    let a0 = xav_cd_adr(cd);
    let a1 = (a0 & ((wcall ^ 65535) & 65535));
    let p0 = xav_cd_ptr60(cd);
    let p_cl = (p0 & (((wcall | (if al_truthy(&(xav_rt_nonfx_ret_p(tgt))) { 1 } else { 0 })) ^ 65535) & 65535));
    let p1 = if (al_truthy(&(xav_cd_np60_p(cd))) && al_truthy(&(xav_rt_nonfx_ret_p(tgt)))) {
        (p_cl | 1)
    } else {
        p_cl
    };
    if ((c1 == c0) && (mv1 == mv0) && (a1 == a0) && (p1 == p0)) {
        cd
    } else {
        (c1 | (al_wrap((mv1 << 16)) | ((cd & 135107988822163456) | (al_wrap((a1 << 21)) | al_wrap((p1 << 37))))))
    }
}

/// True when any callee-saved register remains dirty or still has an unpopped compact save slot at function exit.
// local
fn xav_amir_cs_unrestored_p(f4: i64, fpm1: XaiFpMap, soffs1: Val) -> bool {
    if (!((f4 & 448) == 0)) {
        true
    } else {
        al_or(
            xav_amir_nhr_dirty_p(fpm1),
            || ((!soffs1.is_none()) || ((fpm1.len() > 0) && (!(al_map_get_or(fpm1, 39, 0) == 0))))
        )
    }
}

/// Shared trap-jump check for `jcc` (`op 5/6`) and `jmp` (`op 7/8`): verifies `rt_unwind_return` delivery,
/// declared `r12`/`r13` saves, the frame header word (xav-amir-fp-hdr-err) and `xav-amir-nhr-call-err` in a single
/// evaluation. Returns `""` on pass or why.
// local
fn xav_amir_trap_jmp_err(op: i64, tgt: Val, st: XaiAmirSt, framed: bool, fpm: XaiFpMap, rt_tbls: Val, fn_name: String, idx: i64) -> String {
    if ((tgt == "rt_unwind_return") && (!(xav_amir_deliver_err(st, 1) == ""))) {
        concat(fn_name, "@", idx.to_string(), ": ", xav_amir_deliver_err(st, 1))
    } else if (al_truthy(&(xav_trap_label_p(tgt))) && al_truthy(&(xav_amir_nhr_unsaved_decl_p(fpm)))) {
        concat(fn_name, "@", idx.to_string(), ": R4 violation: trap jump ", tgt.to_string(), " before declared r12/r13 save")
    } else if (al_truthy(&(xav_trap_label_p(tgt))) &&
        (!(xav_amir_fp_hdr_err(st, op, tgt, fn_name, idx) == ""))) {
        xav_amir_fp_hdr_err(st, op, tgt, fn_name, idx)
    } else if al_truthy(&(xav_trap_label_p(tgt))) {
        xav_amir_nhr_call_err(op, tgt, framed, fpm, true, None, rt_tbls, fn_name, idx)
    } else {
        ""
    }
}

/// Transfer for conditional tail jcc, ret (21), jmp (7/8) and jmp-r (60) R3 checks; every other instruction updates
/// the value kinds and raw slots (xav-amir-update-vkind). `wm-fl` packs wmask (0..15), is-jtbl-last (bit 16), mv-cmov-p (bit 17).
// local
fn xav_amir_step_ctl(ins: Vec<Val>, prev_ins: Val, prev_vk: i64, prev_aux: i64, prev_nfx: i64, st: XaiAmirSt, fn_name: String, idx: i64, l2b: XaiStrIntMap, code_lbls: XaiStrSet, rt_tbls: Val, wm_fl: i64, f4: i64, soffs1: Val, am1: i64, b1: i64, aux1: i64, fpm1: XaiFpMap, cd1: i64, sw: i64) -> Val {
    let op = head(ins);
    let rsp = al_at(st, 0);
    let nslots = al_at(st, 1);
    let flags = al_at(st, 2);
    let amask = al_at(st, 3);
    let vk = al_at(st, 5);
    let rslots = al_at(st, 6);
    let aux = al_at(st, 8);
    let nfx = al_at(st, 9);
    let fpm = al_at(st, 10);
    let ubnds = al_at(st, 11);
    let um = al_at(st, 12);
    let framed = xav_flag_pm(flags, 1);
    let has_pushi = xav_flag_pm(flags, 2);
    let rbp_saved = xav_flag_pm(flags, 4);
    let nhi = (if (xav_hi(flags) > nslots) { xav_hi(flags) } else { nslots });
    let wmask = (wm_fl & 65535);
    let is_jtbl_last = (!((wm_fl & 65536) == 0));
    let mv_cmov_p = (!((wm_fl & 131072) == 0));
    let jcc_terr = if ((op == 5) || (op == 6)) {
        xav_amir_trap_jmp_err(op, xav_i2(ins), st, framed, fpm, rt_tbls, fn_name, idx)
    } else {
        ""
    };
    if (!(jcc_terr == "")) {
        (None, st, jcc_terr)
    } else if (((op == 5) || (op == 6)) &&
        (!l2b.contains_key(xav_lbl_key(xav_i2(ins)))) &&
        (!al_truthy(&(xav_trap_label_p(xav_i2(ins))))) &&
        ((!(rsp == 0)) ||
            al_truthy(&(framed)) ||
            al_truthy(&(rbp_saved)) ||
            al_truthy(&(xav_amir_cs_unrestored_p(f4, fpm1, soffs1))) ||
            ((fpm.len() > 0) && pairp(al_map_get_or(fpm, 35, None))))) {
        (None, st, concat(fn_name, "@", idx.to_string(), ": R3 violation: conditional tail jcc to ", xav_i2(ins).to_string(), (if (!(rsp == 0)) { concat(" with rsp=", rsp.to_string()) } else { (if (al_truthy(&(framed)) || al_truthy(&(rbp_saved))) { " with unpopped frame" } else { (if al_truthy(&(xav_amir_cs_unrestored_p(f4, fpm1, soffs1))) { " with dirty callee-saved reg" } else { " with a catch record still installed" }) }) })))
    } else if (((op == 5) || (op == 6)) &&
        (!l2b.contains_key(xav_lbl_key(xav_i2(ins)))) &&
        (!(xav_amir_call_prov_err(op, xav_i2(ins), st, rt_tbls, fn_name, idx) == ""))) {
        (None, st, xav_amir_call_prov_err(op, xav_i2(ins), st, rt_tbls, fn_name, idx))
    } else if (op == 21) {
        if (!(rsp == 0)) {
            (None, st, concat(fn_name, "@", idx.to_string(), ": R3 violation: ret with non-zero rsp=", rsp.to_string()))
        } else if (al_truthy(&(framed)) || al_truthy(&(rbp_saved))) {
            (None, st, concat(fn_name, "@", idx.to_string(), ": R3 violation: ret with unpopped frame"))
        } else if al_truthy(&(xav_amir_cs_unrestored_p(f4, fpm1, soffs1))) {
            (None, st, concat(fn_name, "@", idx.to_string(), ": R3 violation: ret with unrestored callee-saved reg"))
        } else if ((fpm.len() > 0) && pairp(al_map_get_or(fpm, 35, None))) {
            (None, st, concat(fn_name, "@", idx.to_string(), ": R3 violation: ret with a catch record still installed"))
        } else if (!(xav_amir_ret_prov_err(st, fn_name, idx) == "")) {
            (None, st, xav_amir_ret_prov_err(st, fn_name, idx))
        } else {
            (true, xav_amir_mk_stf(ins, prev_ins, st, sw, l2b, code_lbls, rsp, nslots, f4, am1, b1, vk, rslots, soffs1, aux1, nfx, fpm1, ubnds, um, cd1), None)
        }
    } else if ((op == 7) || (op == 8)) {
        let tgt = xav_i1(ins);
        let jmp_terr = xav_amir_trap_jmp_err(op, tgt, st, framed, fpm, rt_tbls, fn_name, idx);
        if (!(jmp_terr == "")) {
            (None, st, jmp_terr)
        } else if (tgt == "rt_x64_wr_slow") {
            (None, st, concat(fn_name, "@", idx.to_string(), ": forbidden tail jump to call-only runtime leaf: rt_x64_wr_slow"))
        } else if ((fpm.len() > 0) && al_truthy(&(xav_amir_llbl_reg_p(fpm, xav_amir_tramp_target_reg(tgt))))) {
            (None, st, concat(fn_name, "@", idx.to_string(), ": forbidden indirect transfer through ", tgt, " to local code label in ", xav_reg_name(xav_amir_tramp_target_reg(tgt))))
        } else if l2b.contains_key(xav_lbl_key(tgt)) {
            (true, xav_amir_mk_stf(ins, prev_ins, st, sw, l2b, code_lbls, rsp, nslots, xav_flag_clr(f4, 512), am1, b1, vk, rslots, soffs1, aux1, nfx, fpm1, ubnds, um, cd1), None)
        } else if al_truthy(&(xav_trap_label_p(tgt))) {
            if (!(xav_amir_call_prov_err(op, tgt, st, rt_tbls, fn_name, idx) == "")) {
                (None, st, xav_amir_call_prov_err(op, tgt, st, rt_tbls, fn_name, idx))
            } else {
                (true, xav_amir_mk_stf(ins, prev_ins, st, sw, l2b, code_lbls, rsp, nslots, xav_flag_clr(f4, 512), am1, b1, vk, rslots, soffs1, aux1, nfx, fpm1, ubnds, um, cd1), None)
            }
        } else if (!(rsp == 0)) {
            (None, st, concat(fn_name, "@", idx.to_string(), ": R3 violation: tail jmp to ", tgt.to_string(), " with rsp=", rsp.to_string()))
        } else if (al_truthy(&(framed)) || al_truthy(&(rbp_saved))) {
            (None, st, concat(fn_name, "@", idx.to_string(), ": R3 violation: tail jmp to ", tgt.to_string(), " with unpopped frame"))
        } else if al_truthy(&(xav_amir_cs_unrestored_p(f4, fpm1, soffs1))) {
            (None, st, concat(fn_name, "@", idx.to_string(), ": R3 violation: tail jmp to ", tgt.to_string(), " with dirty callee-saved reg"))
        } else if ((fpm.len() > 0) && pairp(al_map_get_or(fpm, 35, None))) {
            (None, st, concat(fn_name, "@", idx.to_string(), ": R3 violation: tail jmp to ", tgt.to_string(), " with a catch record still installed"))
        } else if (!(xav_amir_call_prov_err(op, tgt, st, rt_tbls, fn_name, idx) == "")) {
            (None, st, xav_amir_call_prov_err(op, tgt, st, rt_tbls, fn_name, idx))
        } else {
            (true, xav_amir_mk_stf(ins, prev_ins, st, sw, l2b, code_lbls, rsp, nslots, f4, am1, b1, vk, rslots, soffs1, aux1, nfx, fpm1, ubnds, um, cd1), None)
        }
    } else if (op == 60) {
        if al_truthy(&(is_jtbl_last)) {
            (true, xav_amir_mk_stf(ins, prev_ins, st, sw, l2b, code_lbls, rsp, nslots, xav_flag_clr(f4, 512), am1, b1, vk, rslots, soffs1, aux1, nfx, fpm1, ubnds, um, cd1), None)
        } else if ((fpm.len() > 0) && (!((al_map_get_or(fpm, 36, 0) & xav_bitm(xav_i1(ins))) == 0))) {
            (None, st, concat(fn_name, "@", idx.to_string(), ": forbidden indirect jmp-r to local code label"))
        } else if (!(rsp == 0)) {
            (None, st, concat(fn_name, "@", idx.to_string(), ": R3 violation: indirect tail jmp-r with rsp=", rsp.to_string()))
        } else if (al_truthy(&(framed)) || al_truthy(&(rbp_saved))) {
            (None, st, concat(fn_name, "@", idx.to_string(), ": R3 violation: indirect tail jmp-r with unpopped frame"))
        } else if al_truthy(&(xav_amir_cs_unrestored_p(f4, fpm1, soffs1))) {
            (None, st, concat(fn_name, "@", idx.to_string(), ": R3 violation: indirect tail jmp-r with dirty callee-saved reg"))
        } else if ((fpm.len() > 0) && pairp(al_map_get_or(fpm, 35, None))) {
            (None, st, concat(fn_name, "@", idx.to_string(), ": R3 violation: indirect tail jmp-r with a catch record still installed"))
        } else if (!(xav_amir_call_prov_err(op, xav_i1(ins), st, rt_tbls, fn_name, idx) == "")) {
            (None, st, xav_amir_call_prov_err(op, xav_i1(ins), st, rt_tbls, fn_name, idx))
        } else {
            (true, xav_amir_mk_stf(ins, prev_ins, st, sw, l2b, code_lbls, rsp, nslots, f4, am1, b1, vk, rslots, soffs1, aux1, nfx, fpm1, ubnds, um, cd1), None)
        }
    } else {
        if (!((wmask & 16) == 0)) {
            (None, st, concat(fn_name, "@", idx.to_string(), ": unauthorized write to rsp"))
        } else if al_truthy(&(mv_cmov_p)) {
            let d = xav_i2(ins);
            let s = xav_i3(ins);
            let nvk = xav_vk_set(vk, d, 1);
            let nnfx = xav_nilm_put(
                xav_nfx_put(nfx, d, al_or(xav_nfx_p(nfx, d), || xav_nfx_p(nfx, s))),
                d,
                (if al_truthy(&(xav_nilm_p(nfx, d))) { xav_nilm_p(nfx, s) } else { None })
            );
            let cf0 = xav_fpm_del_reg(fpm1, d);
            let cf1 = (if ((fpm.len() > 0) && fpm.contains_key(s)) { map_put(cf0, d, sym("raw")) } else { cf0 });
            let cf2 = if ((fpm.len() > 0) && fpm.contains_key(al_wrap((s + 16)))) {
                map_put(cf1, al_wrap((d + 16)), sym("raw"))
            } else {
                cf1
            };
            let cm0 = xav_cd_dead(cd1);
            let cm1 = (cm0 & ((xav_bitm(d) ^ 65535) & 65535));
            let cm2 = (if ((xav_cd_dead(al_at(st, 13)) & xav_bitm(s)) == 0) { cm1 } else { (cm1 | xav_bitm(d)) });
            let ncd0 = (if (cm2 == cm0) { cd1 } else { xav_cd_pack(cm2, xav_cd_mv(cd1), cd1) });
            let ncd = if al_truthy(&(xav_amir_adr_reg_p(s, amask, aux, fpm, al_at(st, 13)))) {
                ncd0
            } else {
                xav_cd_clr_adr(ncd0, xav_bitm(d))
            };
            (true, xav_amir_mk_stf(ins, prev_ins, st, sw, l2b, code_lbls, rsp, nslots, xav_flag_clr(f4, 512), am1, b1, nvk, rslots, soffs1, aux1, nnfx, cf2, ubnds, um, ncd), None)
        } else {
            let (nvk0, nrslots, nnfx0) = xav_amir_update_vkind(
    ins,
    prev_ins,
    prev_vk,
    prev_aux,
    prev_nfx,
    rsp,
    framed,
    has_pushi,
    nhi,
    amask,
    aux,
    vk,
    rslots,
    nfx,
    code_lbls,
    fpm,
    al_at(st, 13)
);
            let nfl = xav_flag_clr(f4, 512);
            let raw_ld = if ((op == 2) || (op == 70) || (op == 44) || (op == 187) || (op == 72) || (op == 73) || (op == 74)) {
                xav_amir_raw_load_p(ins, st, xav_flag_pm(f4, 1024), aux1)
            } else {
                None
            };
            let ldst = (if al_truthy(&(raw_ld)) { xav_amir_load_dst(ins) } else { -1 });
            let nvk = (if al_truthy(&(raw_ld)) { xav_vk_set(nvk0, ldst, 2) } else { nvk0 });
            let nnfx1 = xav_amir_step_nilm(ins, st, wmask, nnfx0);
            let nnfx = (if al_truthy(&(raw_ld)) { xav_nilm_put(xav_nfx_clr(nnfx1, ldst), ldst, None) } else { nnfx1 });
            let ncd = (if al_truthy(&(raw_ld)) { xav_cd_clr_ptr60(cd1, xav_bitm(ldst)) } else { cd1 });
            (true, xav_amir_mk_stf(ins, prev_ins, st, (sw & -17179869185), l2b, code_lbls, rsp, nslots, nfl, am1, b1, nvk, nrslots, soffs1, aux1, nnfx, fpm1, ubnds, um, ncd), None)
        }
    }
}

/// Mark every GPR whose bit is set in `mask` tagged (`1`): on a fixnum-guard edge those registers are proven to hold a
/// value with its low 3 bits clear, i.e. a valid fixnum, whatever raw producer (imul by an odd constant, add of a raw
/// operand) last wrote them, so R1 may root them and arithmetic on two of them stays tagged.
pub fn xav_vk_fx_mask_loop(vk: i64, mask: i64, r: i64) -> i64 {
    if (r >= 16) {
        vk
    } else {
        xav_vk_fx_mask_loop((if ((mask & xav_bit(r)) == 0) { vk } else { xav_vk_set(vk, r, 1) }), mask, al_wrap((r + 1)))
    }
}

/// Drop from a fixnum-guard mask the registers R2-03 keeps raw even when their low bits are clear: rsp, rbp, unborrowed
/// r12/r13 (`xav-amir-fixed-adr-mask`), frame- and TC-derived copies (`fpm`, field 10), allocation-pointer copies
/// (`amask`, field 3), untagged heap-object pointers (`aux >> 32`, field 8), local code labels or exact label addresses
/// (fpm keys 36, 37), and extra address-provenance registers (`cd.adr`, slot 13 bits 21..36) of state `st`.
pub fn xav_fx_vk_mask(mask: i64, st: XaiAmirSt) -> i64 {
    let fpm = al_at(st, 10);
    let deny = (xav_amir_fixed_adr_mask(fpm) | ((al_at(st, 3) & 65535) | (((al_at(st, 8) >> 32) & 65535) | (xav_cd_adr(al_at(st, 13)) | if al_truthy(&(xav_fpm_bare_p(fpm))) {
        0
    } else {
        (al_map_get_or(fpm, 36, 0) | al_map_get_or(fpm, 37, 0))
    }))));
    xav_fx_vk_mask_loop((mask & (deny ^ 65535)), fpm, 0)
}

/// Clear the bits of `mask` whose register has a frame-pointer or thread-context provenance entry in `fpm`.
pub fn xav_fx_vk_mask_loop(mask: i64, fpm: XaiFpMap, r: i64) -> i64 {
    if ((r >= 16) || al_truthy(&(xav_fpm_bare_p(fpm)))) {
        mask
    } else if ((!((mask & xav_bitm(r)) == 0)) && (fpm.contains_key(r) || fpm.contains_key(al_wrap((r + 16))))) {
        xav_fx_vk_mask_loop((mask ^ xav_bitm(r)), fpm, al_wrap((r + 1)))
    } else {
        xav_fx_vk_mask_loop(mask, fpm, al_wrap((r + 1)))
    }
}

/// Set the value-kind of every GPR whose bit is set in `mask` to raw (`2`) after a call or exception clobber.
pub fn xav_vk_clobber_mask_loop(vk: i64, mask: i64, r: i64) -> i64 {
    if ((mask == 0) || (r >= 16)) {
        vk
    } else if ((mask & 1) == 0) {
        xav_vk_clobber_mask_loop(vk, (mask >> 1), al_wrap((r + 1)))
    } else {
        xav_vk_clobber_mask_loop(xav_vk_set(vk, r, 2), (mask >> 1), al_wrap((r + 1)))
    }
}

/// Return true when `ins` is a multi-value nil-clamping `cmovle` right after `cmp r11, k`
/// with proven `gs:[224] == rsp`, `r11 == gs:[216]`, and a tagged fallback operand `src`.
pub fn xav_amir_mv_cmov_ok_p(prev_ins: Val, ins: Vec<Val>, mv_cnt_ok: bool, vk: i64) -> bool {
    if al_truthy(&(mv_cnt_ok)) {
        if (!prev_ins.is_none()) {
            if (head(prev_ins) == 10) {
                if (nth(1, prev_ins) == 11) {
                    if (head(ins) == 76) {
                        if (nth(1, ins) == "le") {
                            if (xav_vk_get(vk, nth(3, ins)) == 1) {
                                {
                                    let k = nth(2, prev_ins);
                                    let d = nth(2, ins);
                                    (((k == 1) && (d == 2)) || (((k == 2) && (d == 1)) || ((k == 3) && (d == 8))))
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

/// Return true when basic block `[s, e)` ends with `(70 r 224) (22 r 4) (5|6 "ne" lbl)` (`lbl != fall-blk`),
/// proving `gs:[224] == rsp` (multi-value return active for this frame) on the fallthrough edge.
pub fn xav_amir_fallthrough_mv_marker_p(imap: XaiInstVec, s: i64, e: i64, l2b: XaiStrIntMap, fall_blk: i64) -> bool {
    if (al_wrap((e - s)) >= 3) {
        {
            let i2 = al_at(imap, al_wrap((e - 3)));
            let i1 = al_at(imap, al_wrap((e - 2)));
            let i0 = al_at(imap, al_wrap((e - 1)));
            if (head(i2) == 70) {
                if (nth(2, i2) == 224) {
                    if (head(i1) == 22) {
                        if (nth(1, i1) == nth(1, i2)) {
                            if (nth(2, i1) == 4) {
                                if ((head(i0) == 5) || (head(i0) == 6)) {
                                    if (nth(1, i0) == "ne") {
                                        {
                                            let tgt = nth(2, i0);
                                            al_or(
                                                xav_trap_label_p(tgt),
                                                || {
                                                    let tk = xav_lbl_key(tgt);
                                                    (l2b.contains_key(tk) && (!(l2b.get(tk) == fall_blk)))
                                                }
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
    } else {
        None
    }
}

/// Return true when basic block `[s, e)` ends with `(70 9 208) (10 9 0) (5 "e" "rt_unwind_return")`,
/// proving `r9` holds a valid non-null catch-frame pointer on the fallthrough edge.
pub fn xav_amir_fallthrough_catch_ptr_p(imap: XaiInstVec, s: i64, e: i64) -> bool {
    (
        (al_wrap((e - s)) >= 3) &&
        (
            (al_at(imap, al_wrap((e - 3))) == vec![70, 9, 208]) &&
            (
                (al_at(imap, al_wrap((e - 2))) == vec![10, 9, 0]) &&
                (al_at(imap, al_wrap((e - 1))) == vec![5, "e", "rt_unwind_return"])
            )
        )
    )
}

/// Return true when `imap[idx..end-1]` matches the exact 20-instruction multi-value `h.catch-ret` arena-unwind block
/// that saves MV regs, aligns `rsp`, calls no-GC `rt_arena_unwind_to`, and restores `rsp` and the saved MV regs.
pub fn xav_amir_catch_arena_unwind_p(imap: XaiInstVec, idx: i64, end: i64) -> bool {
    (
        (al_wrap((idx + 20)) == end) &&
        (
            (al_at(imap, idx) == vec![18, 7]) &&
            (
                (al_at(imap, al_wrap((idx + 1))) == vec![18, 2]) &&
                (
                    (al_at(imap, al_wrap((idx + 2))) == vec![18, 1]) &&
                    (
                        (al_at(imap, al_wrap((idx + 3))) == vec![18, 8]) &&
                        (
                            (al_at(imap, al_wrap((idx + 4))) == vec![18, 9]) &&
                            (
                                (al_at(imap, al_wrap((idx + 5))) == vec![1, 10, 4]) &&
                                (
                                    (al_at(imap, al_wrap((idx + 6))) == vec![31, 4, -16]) &&
                                    (
                                        (al_at(imap, al_wrap((idx + 7))) == vec![18, 10]) &&
                                        (
                                            (al_at(imap, al_wrap((idx + 8))) == vec![12, 4, 8]) &&
                                            (
                                                (al_at(imap, al_wrap((idx + 9))) == vec![2, 7, 9, 8]) &&
                                                (
                                                    (al_at(imap, al_wrap((idx + 10))) == vec![1, 6, 9]) &&
                                                    (
                                                        (al_at(imap, al_wrap((idx + 11))) == vec![9, "rt_arena_unwind_to"]) &&
                                                        (
                                                            (al_at(imap, al_wrap((idx + 12))) == vec![11, 4, 8]) &&
                                                            (
                                                                (al_at(imap, al_wrap((idx + 13))) == vec![19, 10]) &&
                                                                (
                                                                    (al_at(imap, al_wrap((idx + 14))) == vec![1, 4, 10]) &&
                                                                    (
                                                                        (al_at(imap, al_wrap((idx + 15))) == vec![19, 9]) &&
                                                                        (
                                                                            (al_at(imap, al_wrap((idx + 16))) == vec![19, 8]) &&
                                                                            (
                                                                                (al_at(imap, al_wrap((idx + 17))) == vec![19, 1]) &&
                                                                                (
                                                                                    (al_at(imap, al_wrap((idx + 18))) == vec![19, 2]) &&
                                                                                    (al_at(imap, al_wrap((idx + 19))) == vec![19, 7])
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
        )
    )
}

/// Return true when `imap[idx..end-1]` is the exact 11-instruction multi-value `h.catch-ret` unwind tail
/// publishing MV count/marker, popping the catch frame, restoring handler `rbp`/`rsp` from `[r9+8]`/`[r9+16]`, and jumping to `[r9+24]`.
pub fn xav_amir_catch_ret_tail_p(imap: XaiInstVec, idx: i64, end: i64) -> bool {
    if (al_wrap((idx + 11)) == end) {
        if al_truthy(&({
                let i0 = al_at(imap, idx);
                (
                    pairp(i0) &&
                    (
                        (xav_list_len(i0) == 3) &&
                        (
                            al_eq(head(i0), 4) &&
                            (
                                (nth(1, i0) == 11) &&
                                (numberp(nth(2, i0)) && ((!(f64p(nth(2, i0)))) && ((nth(2, i0) >= 2) && (nth(2, i0) <= 8))))
                            )
                        )
                    )
                )
            })) {
            (
                (al_at(imap, al_wrap((idx + 1))) == vec![71, 216, 11]) &&
                (
                    (al_at(imap, al_wrap((idx + 2))) == vec![2, 10, 9, 16]) &&
                    (
                        (al_at(imap, al_wrap((idx + 3))) == vec![71, 224, 10]) &&
                        (
                            (al_at(imap, al_wrap((idx + 4))) == vec![2, 10, 9, 0]) &&
                            (
                                (al_at(imap, al_wrap((idx + 5))) == vec![71, 208, 10]) &&
                                (
                                    (al_at(imap, al_wrap((idx + 6))) == vec![2, 5, 9, 8]) &&
                                    (
                                        (al_at(imap, al_wrap((idx + 7))) == vec![2, 4, 9, 16]) &&
                                        (
                                            (al_at(imap, al_wrap((idx + 8))) == vec![2, 11, 9, 24]) &&
                                            (
                                                (al_at(imap, al_wrap((idx + 9))) == vec![1, 0, 7]) &&
                                                (al_at(imap, al_wrap((idx + 10))) == vec![60, 11])
                                            )
                                        )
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
    }
}

/// Delete the `'fx` entries among keys `ks` of overflow map `ov`.
pub fn xav_rslots_drop_fx_loop(ks: XaiIntList, ov: XaiRslotsOv) -> XaiRslotsOv {
    if ks.is_none() {
        ov
    } else if al_eq(ov.get(head(ks)), sym("fx")) {
        xav_rslots_drop_fx_loop(tail(ks), map_del(ov, head(ks)))
    } else {
        xav_rslots_drop_fx_loop(tail(ks), ov)
    }
}

/// Raw-slot map without its `'fx` proofs (they become clean, i.e. tagged), for the registration edge of a handler.
pub fn xav_rslots_drop_fx(rslots: XaiRslotsMap) -> XaiRslotsMap {
    if al_eq(rslots, 0) {
        0
    } else if numberp(rslots) {
        xav_rs_word_drop_fx(rslots, rslots, 0)
    } else {
        let w0 = head(rslots);
        let w1 = head(tail(rslots));
        let ov = tail(tail(rslots));
        let nw0 = xav_rs_word_drop_fx(w0, w0, 0);
        let nw1 = xav_rs_word_drop_fx(w1, w1, 0);
        let nov = (if (ov.len() == 0) { ov } else { xav_rslots_drop_fx_loop(map_keys(ov), ov) });
        if ((nw1 == 0) && (nov.len() == 0)) {
            nw0
        } else {
            cons(nw0, cons(nw1, nov))
        }
    }
}

/// Lea-rip entry `(r L rsp)` of register `r` in `lrip`: `r` still holds label L's raw address from an earlier same-block
/// `lea-rip` executed at entry_rsp-relative `rsp`, or nil.
pub fn xav_amir_lrip_ent(lrip: Vec<Val>, r: i64) -> Val {
    if lrip.is_none() {
        None
    } else if (head(head(lrip)) == r) {
        head(lrip)
    } else {
        xav_amir_lrip_ent(tail(lrip), r)
    }
}

/// Keep the lea-rip provenance entries whose register is outside the write mask `wm`.
pub fn xav_amir_lrip_kill(lrip: Vec<Val>, wm: i64, acc: Vec<Val>) -> Vec<Val> {
    if lrip.is_none() {
        reverse(acc)
    } else if ((wm & xav_bit(head(head(lrip)))) == 0) {
        xav_amir_lrip_kill(tail(lrip), wm, cons(head(lrip), acc))
    } else {
        xav_amir_lrip_kill(tail(lrip), wm, acc)
    }
}

/// Advance same-block lea-rip provenance across `ins`, executed at entry_rsp-relative `rsp`: drop every register `ins`
/// may write (fail-closed superset, all registers on calls and unknown ops), then record `(15 r L)` as `(r L rsp)`: `r`
/// holds label L's raw address (a named label or a numbered local code label), materialized where rsp was `rsp`.
pub fn xav_amir_lrip_step(ins: Vec<Val>, lrip: Vec<Val>, rsp: i64) -> Vec<Val> {
    let wm = xav_gpr_write_superset(ins);
    let kept = (if (lrip.is_none() || (wm == 0)) { lrip } else { xav_amir_lrip_kill(lrip, wm, None) });
    if ((head(ins) == 15) && numberp(nth(1, ins)) && (stringp(nth(2, ins)) || numberp(nth(2, ins)))) {
        cons(vec![nth(1, ins), nth(2, ins), rsp], kept)
    } else {
        kept
    }
}

/// Previous instruction handed to the static-object tagging rules and the catch-record handler check: when `ins` tags
/// (lea-rm 14 / add-ri 11) or stores (mov-mr 3) a register that still holds a lea-rip raw address from earlier in the
/// block (a scheduler or the Rule-5d move commute may slot independent instructions in between), the synthetic adjacent
/// `(15 r L rsp)`, whose 4th element is the rsp at that lea-rip (the rsp of the catch edge it emitted); otherwise the
/// real previous instruction.
pub fn xav_amir_lrip_prev(ins: Vec<Val>, prev_ins: Val, lrip: Vec<Val>) -> Val {
    if lrip.is_none() {
        prev_ins
    } else {
        let op = head(ins);
        let r = (if (op == 14) { nth(2, ins) } else { (if (op == 11) { nth(1, ins) } else { (if (op == 3) { nth(3, ins) } else { -1 }) }) });
        let ent = (if (r < 0) { None } else { xav_amir_lrip_ent(lrip, r) });
        if ent.is_none() {
            prev_ins
        } else {
            vec![15, r, nth(1, ent), nth(2, ent)]
        }
    }
}

/// Advance `idx` past any leading `(0 lbl)` label pseudo-instructions inside `[idx, end)`.
// local
fn xav_amir_skip_lbls(imap: XaiInstVec, idx: i64, end: i64) -> i64 {
    if ((idx < end) && (head(al_at(imap, idx)) == 0)) {
        xav_amir_skip_lbls(imap, al_wrap((idx + 1)), end)
    } else {
        idx
    }
}

/// True when flag-only `cmp`/`test` `ins` (op 10, 13, 22 or 28) reads r12 or r13 in a mir-nhr function. It must then
/// step through xav-amir-nhr-read-err: a chain of such compares and branches rebuilds all 64 bits of a caller's unsaved
/// heap register in an untainted register.
// local
fn xav_amir_nhr_flag_read_p(ins: Vec<Val>, op: i64, rt_tbls: Val, fn_name: String) -> bool {
    if al_truthy(&({
            let a = xav_i1(ins);
            if (a == 12) {
                true
            } else {
                if (a == 13) {
                    true
                } else {
                    if ((op == 22) || (op == 28)) {
                        {
                            let b = xav_i2(ins);
                            ((b == 12) || (b == 13))
                        }
                    } else {
                        None
                    }
                }
            }
        })) {
        xav_rt_in_nhr_p(rt_tbls, fn_name)
    } else {
        None
    }
}

/// Abstractly execute all MIR instructions in basic block `[idx, end)`, also emitting the catch edges of its throw points
/// into the handler of the innermost catch record this function installed (xav-amir-throw-edge).
/// `next-tail-k` is the MV count (`2..8`) of the block's sole fallthrough `xav-amir-catch-ret-tail-p` successor (or `0`
/// when the successor is not an immediate catch-ret unwind tail, rejecting non-tail `xav-amir-catch-arena-unwind-p`).
/// `lrip` tracks registers still holding a same-block lea-rip address (see xav-amir-lrip-step); it starts empty per block.
/// `jinfo` is `nil` or `(list load-idx tlbl span)` for verified jump-table blocks (enforcing `0 <= idx < span` pre-step).
/// `need` bit 0 enables separate `(ubnds, um)` tracking only in functions that contain jump-table, staged-array or
/// multi-value count sites, bit 1 the closure CFI words only in functions with a CFI sink (xav-amir-verify-fn), bit 2
/// (an r10 reader) the guarded-closure check on every edge back into the entry block (xav-amir-entry-edges-ok-p);
/// `jspan-map` bounds every other jump-table load (xav-amir-pre-step-err).
pub fn xav_amir_exec_blk(idx: i64, end: i64, imap: XaiInstVec, st: XaiAmirSt, fn_name: String, meta_ngc: Val, is_jtbl: bool, jinfo: Val, next_tail_k: i64, l2b: XaiStrIntMap, rt_tbls: Val, code_lbls: XaiStrSet, catch_edges: XaiEdgeList, prev_ins: Val, prev_vk: i64, prev_aux: i64, prev_nfx: i64, lrip: Vec<Val>, need: i64, jspan_map: XaiStrIntMap) -> Val {
    if (idx >= end) {
        (true, st, catch_edges, None)
    } else if (al_truthy(&(xav_flag_pm(al_at(st, 2), 2048))) &&
        (al_wrap((idx + 20)) == end) &&
        al_truthy(&(xav_amir_catch_arena_unwind_p(imap, idx, end))) &&
        al_truthy(&({
            let rsp = al_at(st, 0);
            let fl = al_at(st, 2);
            let soffs = al_at(st, 7);
            if al_truthy(&(xav_flag_pm(fl, 1))) {
                if al_truthy(&(xav_flag_pm(fl, 2))) {
                    (
                        (!(al_truthy(&(xav_flag_pm(fl, 512))))) &&
                        (
                            (rsp <= -16) &&
                            (
                                ((rsp & 7) == 0) &&
                                (!(al_truthy(&(xav_amir_soffs_overlap_p(soffs, al_wrap((rsp - 32)), al_wrap((rsp + 8)))))))
                            )
                        )
                    )
                } else {
                    None
                }
            } else {
                None
            }
        }))) {
        if (((al_at(st, 10)).len() > 0) &&
            ((al_at(st, 10)).contains_key(38) || (!(al_map_get_or(al_at(st, 10), 39, 0) == 0)))) {
            (None, st, catch_edges, concat(fn_name, "@", idx.to_string(), ": R4 violation: h.catch-ret arena-unwind while r12/r13 borrowed"))
        } else if (next_tail_k <= 0) {
            (None, st, catch_edges, concat(fn_name, "@", idx.to_string(), ": h.catch-ret arena-unwind block must fall through directly to a catch-ret unwind tail"))
        } else {
            let derr = xav_amir_deliver_err(st, next_tail_k);
            let fpm = al_at(st, 10);
            let f0 = xav_fpm_call_clobber(fpm, 2049, 0);
            let f1 = xav_fpm_del_mask(f0, 1088);
            let f2 = (if fpm.contains_key(9) { map_put(f1, 6, fpm.get(9)) } else { f1 });
            let f3 = (if fpm.contains_key(25) { map_put(f2, 22, fpm.get(25)) } else { f2 });
            let f4 = map_put(f3, 10, xav_fpm_add_off(al_at(st, 0), -40));
            let (nub, num) = if (al_at(st, 12) == 0) {
    (al_at(st, 11), 0)
} else {
    xav_ubnd_del_mask(al_at(st, 11), al_at(st, 12), 4039)
};
            let nst = xav_amir_mk_st(
                al_at(st, 0),
                al_at(st, 1),
                xav_flag_clr(al_at(st, 2), 29184),
                ((al_at(st, 3) & 53256) | 4096),
                (al_at(st, 4) & 53256),
                xav_vk_clobber_mask_loop(al_at(st, 5), 3137, 0),
                al_at(st, 6),
                al_at(st, 7),
                xav_amir_pack_aux(0, ((al_at(st, 8) >> 16) & 49160), 0),
                (al_at(st, 9) & 62398),
                xav_fpm_catch_changed(f4),
                nub,
                num,
                xav_cd_clr_ptr60(al_at(st, 13), 3137)
            );
            let nstc = xav_amir_st_cfi(
                nst,
                ((al_at(st, 14) & (17347372908544 ^ -1)) | 205589569),
                ((al_at(st, 15) & 4294967295) & (264703943 ^ -1)),
                al_at(st, 16)
            );
            if (derr == "") {
                (true, nstc, catch_edges, None)
            } else {
                (None, st, catch_edges, concat(fn_name, "@", idx.to_string(), ": ", derr))
            }
        }
    } else if (al_truthy(&(xav_flag_pm(al_at(st, 2), 2048))) &&
        (al_wrap((idx + 11)) == end) &&
        al_truthy(&(xav_amir_catch_ret_tail_p(imap, idx, end))) &&
        al_truthy(&({
            let rsp = al_at(st, 0);
            let fl = al_at(st, 2);
            if al_truthy(&(xav_flag_pm(fl, 1))) {
                if al_truthy(&(xav_flag_pm(fl, 2))) {
                    ((!(al_truthy(&(xav_flag_pm(fl, 512))))) && ((rsp <= 0) && ((rsp & 7) == 0)))
                } else {
                    None
                }
            } else {
                None
            }
        }))) {
        let derr = xav_amir_deliver_err(st, xav_i2(al_at(imap, idx)));
        if (((al_at(st, 10)).len() > 0) &&
            ((al_at(st, 10)).contains_key(38) || (!(al_map_get_or(al_at(st, 10), 39, 0) == 0)))) {
            (None, st, catch_edges, concat(fn_name, "@", idx.to_string(), ": R4 violation: h.catch-ret unwind tail while r12/r13 borrowed"))
        } else if (!(derr == "")) {
            (None, st, catch_edges, concat(fn_name, "@", idx.to_string(), ": ", derr))
        } else {
            let (tok, tedges, terr) = xav_amir_throw_edge(al_at(imap, idx), st, st, true, l2b, fn_name, idx, catch_edges);
            if tok.is_none() {
                (None, st, catch_edges, terr)
            } else {
                (true, st, tedges, None)
            }
        }
    } else {
        let ins = al_at(imap, idx);
        let op = head(ins);
        let cur_vk = al_at(st, 5);
        let cur_aux = al_at(st, 8);
        let cur_nfx = al_at(st, 9);
        if ((!(al_truthy(&(xav_flag_pm(al_at(st, 2), 512))))) &&
            ((al_at(st, 13) & 144115188075855872) == 0) &&
            ((op == 0) ||
                (op == 75) ||
                (op == 191) ||
                (op == 267) ||
                (((op == 10) || (op == 13) || (op == 22) || (op == 28)) &&
                    (!(al_truthy(&(xav_amir_nhr_flag_read_p(ins, op, rt_tbls, fn_name)))))) ||
                (((op == 5) || (op == 6)) && l2b.contains_key(xav_lbl_key(xav_i2(ins)))) ||
                (((op == 7) || (op == 8)) && l2b.contains_key(xav_lbl_key(xav_i1(ins)))))) {
            xav_amir_exec_blk(al_wrap((idx + 1)), end, imap, st, fn_name, meta_ngc, is_jtbl, jinfo, next_tail_k, l2b, rt_tbls, code_lbls, catch_edges, ins, cur_vk, cur_aux, cur_nfx, lrip, need, jspan_map)
        } else {
            let is_last = (idx == al_wrap((end - 1)));
            let pins = (if lrip.is_none() { prev_ins } else { xav_amir_lrip_prev(ins, prev_ins, lrip) });
            let cfi_p = (!((need & 2) == 0));
            let jberr = if (pairp(jinfo) && (idx == head(jinfo))) {
                xav_amir_jtbl_bounds_err(ins, st, xav_i1(jinfo), xav_i2(jinfo), fn_name, idx)
            } else {
                xav_amir_pre_step_err(ins, op, st, imap, lrip, jspan_map, rt_tbls, fn_name, idx, cfi_p)
            };
            if (!(jberr == "")) {
                (None, st, catch_edges, jberr)
            } else {
                let (ok, nst, err) = xav_amir_step_inst(ins, pins, prev_vk, prev_aux, prev_nfx, st, fn_name, idx, meta_ngc, (if al_truthy(&(is_last)) { is_jtbl } else { None }), l2b, rt_tbls, code_lbls, need);
                if (ok.is_none() ||
                    (!(xav_amir_post_step_err(ins, op, st, imap, fn_name, idx, cfi_p, (if al_truthy(&(is_last)) { is_jtbl } else { None }), need, rt_tbls) == ""))) {
                    (None, st, catch_edges, if ok.is_none() {
                        err
                    } else {
                        xav_amir_post_step_err(ins, op, st, imap, fn_name, idx, cfi_p, (if al_truthy(&(is_last)) { is_jtbl } else { None }), need, rt_tbls)
                    })
                } else {
                    let (tok, ce1, terr) = if al_truthy(&(xav_fpm_bare_p(al_at(st, 10)))) {
    (true, catch_edges, "")
} else {
    xav_amir_throw_edge(ins, st, nst, None, l2b, fn_name, idx, catch_edges)
};
                    if tok.is_none() {
                        (None, st, catch_edges, terr)
                    } else {
                        let ce2 = if ((op == 15) &&
                                l2b.contains_key(xav_lbl_key(xav_i2(ins))) &&
                                (l2b.get(xav_lbl_key(xav_i2(ins))) > 0)) {
                            cons(
                                cons(
                                    l2b.get(xav_lbl_key(xav_i2(ins))),
                                    xav_amir_handler_st(
                                        xav_amir_st_cfi_of(
                                            xav_amir_mk_st(
                                                al_at(nst, 0),
                                                al_at(nst, 1),
                                                al_at(nst, 2),
                                                al_at(nst, 3),
                                                al_at(nst, 4),
                                                al_at(nst, 5),
                                                xav_rslots_drop_fx(al_at(nst, 6)),
                                                al_at(nst, 7),
                                                al_at(nst, 8),
                                                al_at(nst, 9),
                                                al_at(nst, 10),
                                                al_at(nst, 11),
                                                al_at(nst, 12),
                                                al_at(nst, 13)
                                            ),
                                            nst
                                        ),
                                        al_at(st, 0),
                                        (if ((al_at(st, 10)).len() == 0) { None } else { al_map_get_or(al_at(st, 10), 35, None) })
                                    )
                                ),
                                ce1
                            )
                        } else {
                            ce1
                        };
                        let nlrip = if (lrip.is_none() && (!(op == 15))) {
                            None
                        } else {
                            xav_amir_lrip_step(ins, lrip, al_at(st, 0))
                        };
                        xav_amir_exec_blk(al_wrap((idx + 1)), end, imap, nst, fn_name, meta_ngc, is_jtbl, jinfo, next_tail_k, l2b, rt_tbls, code_lbls, ce2, ins, cur_vk, cur_aux, cur_nfx, nlrip, need, jspan_map)
                    }
                }
            }
        }
    }
}

/// Check of `ins` at `idx` (state `st` before it) once xav-amir-step-inst accepted it: the closure CFI sink check when
/// `cfi-p` (`jtl`: the jump-table dispatch of the block), then, unless `need` bit 3 asks for the run without it
/// (xav-amir-wl-run), the stack read guard xav-amir-stack-read-err (`rt-tbls` for the Tier-2 window). "" or why.
// local
fn xav_amir_post_step_err(ins: Vec<Val>, op: i64, st: XaiAmirSt, imap: XaiInstVec, fn_name: String, idx: i64, cfi_p: bool, jtl: bool, need: i64, rt_tbls: Val) -> String {
    let ce = (if al_truthy(&(cfi_p)) { xav_amir_cfi_sink_err(ins, st, jtl) } else { "" });
    if (!(ce == "")) {
        concat(fn_name, "@", idx.to_string(), ": ", ce)
    } else if (!((need & 8) == 0)) {
        ""
    } else {
        let se = xav_amir_stack_read_err(ins, op, st, imap, idx, rt_tbls, fn_name);
        if (!(se == "")) {
            concat(fn_name, "@", idx.to_string(), ": ", se)
        } else {
            xav_amir_transfer_adr_err(ins, op, st, imap, jtl, rt_tbls, fn_name, idx)
        }
    }
}

/// True when register r still holds a same-block `lea-rip` of a jump table (an `xjtbl_` label).
// local
fn xav_amir_jtbl_lrip_p(lrip: Vec<Val>, r: i64) -> bool {
    let ent = xav_amir_lrip_ent(lrip, r);
    if pairp(ent) {
        (if stringp(nth(1, ent)) { xav_amir_user_ns_p(nth(1, ent), "xjtbl_") } else { None })
    } else {
        None
    }
}

/// Pre-step checks of `ins` outside a verified jump-table dispatch load: any other `(44 dst base idx)` load whose base
/// still holds a same-block `lea-rip` of a jump table must index inside that table's span, a rt_tail_guard
/// transfer may forward no call-clobbered dead register its tail callee reads (xav-amir-tg-clob-err), a closure body
/// is entered only through its own closure or a self transfer keeping its entry r10 (xav-amir-cfi-env-err), rt_alloc_clo
/// allocates at least the captured slots its closure body reads (xav-amir-alloc-clo-err), and a decremented fuel store
/// has the exact fuel tick shape (xav-amir-fuel-tick-err; a forged value is refused by xav-amir-cfi-sink-err). "" or why.
/// Without `cfi-p` (a function with no CFI sink, xav-amir-verify-fn) neither closure check can fire: every transfer to
/// rt_alloc_clo is a static CFI sink (xav-inst-needs-cfi-p).
// local
fn xav_amir_pre_step_err(ins: Vec<Val>, op: i64, st: XaiAmirSt, imap: XaiInstVec, lrip: Vec<Val>, jspan_map: XaiStrIntMap, rt_tbls: Val, fn_name: String, idx: i64, cfi_p: bool) -> String {
    if ((op == 44) && (!lrip.is_none())) {
        let ent = xav_amir_lrip_ent(lrip, xav_i2(ins));
        if (pairp(ent) && stringp(nth(1, ent)) && al_truthy(&(xav_amir_user_ns_p(nth(1, ent), "xjtbl_")))) {
            let tlbl = nth(1, ent);
            if jspan_map.contains_key(tlbl) {
                xav_amir_jtbl_bounds_err(ins, st, tlbl, jspan_map.get(tlbl), fn_name, idx)
            } else {
                concat(fn_name, "@", idx.to_string(), ": jump-table load ", tlbl, " missing jump-table metadata")
            }
        } else {
            ""
        }
    } else if (((op == 187) || (op == 196) || (op == 197) || (op == 210)) &&
        (!lrip.is_none()) &&
        (al_truthy(&(xav_amir_jtbl_lrip_p(lrip, xav_i2(ins)))) ||
            al_truthy(&(xav_amir_jtbl_lrip_p(lrip, xav_i3(ins)))))) {
        concat(fn_name, "@", idx.to_string(), ": unscaled SIB load from a jump table")
    } else if (((op == 7) || (op == 8) || (op == 9)) &&
        (xav_i1(ins) == "rt_tail_guard") &&
        (!(xav_cd_dead(al_at(st, 13)) == 0)) &&
        (!(xav_amir_tg_clob_err(st, imap, rt_tbls, fn_name, idx) == ""))) {
        xav_amir_tg_clob_err(st, imap, rt_tbls, fn_name, idx)
    } else if (al_truthy(&(cfi_p)) && (((op >= 5) && (op <= 9)) || (op == 59) || (op == 60))) {
        let ce = xav_amir_cfi_env_err(ins, st, imap, rt_tbls, idx, fn_name);
        if (!(ce == "")) {
            concat(fn_name, "@", idx.to_string(), ": ", ce)
        } else if (!((if ((op == 5) || (op == 6)) { xav_i2(ins) } else { xav_i1(ins) }) == "rt_alloc_clo")) {
            ""
        } else {
            let ae = xav_amir_alloc_clo_err(st, imap, idx, rt_tbls);
            if (ae == "") {
                ""
            } else {
                concat(fn_name, "@", idx.to_string(), ": ", ae)
            }
        }
    } else if ((op == 71) &&
        (xav_i1(ins) == 328) &&
        al_truthy(&(xav_cfi_has_p(al_at(st, 15), 48, xav_i2(ins)))) &&
        (!(xav_amir_fuel_tick_err(ins, imap, idx) == ""))) {
        concat(fn_name, "@", idx.to_string(), ": ", xav_amir_fuel_tick_err(ins, imap, idx))
    } else {
        ""
    }
}

/// Merge outgoing MIR abstract states into target blocks and push any block whose entry state widened onto the worklist.
/// Propagate outgoing edge states into `in-states` (`!vec` of length `nb + 2`: `0..nb-1` = block states, `nb` = worklist,
/// `nb+1` = error string or nil) in O(1) per edge with zero map allocations.
// !unique: in_states: (!vec any), -> (!vec any)
pub fn xav_amir_prop_edges(edges: XaiEdgeList, in_states: Vec<Val>, nb: i64, wl: XaiIntList, fn_name: String) -> Vec<Val> {
    if edges.is_none() {
        map_put(map_put(in_states, nb, wl), al_wrap((nb + 1)), None)
    } else {
        let e = head(edges);
        let tgt = head(e);
        let st = tail(e);
        let old = al_at(in_states, tgt);
        if old.is_none() {
            xav_amir_prop_edges(tail(edges), map_put(in_states, tgt, st), nb, cons(tgt, wl), fn_name)
        } else if al_eq(old, st) {
            xav_amir_prop_edges(tail(edges), in_states, nb, wl, fn_name)
        } else {
            let (ok, mrg) = xav_amir_st_merge(old, st, fn_name, tgt);
            if ok.is_none() {
                map_put(map_put(in_states, nb, wl), al_wrap((nb + 1)), mrg)
            } else if al_truthy(&(xav_amir_st_eq_p(old, mrg))) {
                xav_amir_prop_edges(tail(edges), in_states, nb, wl, fn_name)
            } else {
                xav_amir_prop_edges(tail(edges), map_put(in_states, tgt, mrg), nb, cons(tgt, wl), fn_name)
            }
        }
    }
}

/// Recognize AIR switch jump-table dispatch:
///   (15 base "xjtbl_<id>") (44 dst base idx) [<=3 non-dst-writing reloads] (60 dst)
/// The table may also sit behind an XAO object prefix (`std_xjtbl_1`, xav-amir-user-ns-p), which xav-amir-block-succs
/// then rejects as another unit's table.
/// Collects local "xjta_*" and "xjtd_*" blocks defined in THIS function (never cross-function!). The table load must
/// be the plain 4-operand form (a displacement would read past the table), and no instruction between it and the
/// `jmp dst` may write dst: xav-gpr-write-superset fails closed on calls, call-r and unknown ops (whose GPR write mask
/// is 0 in the rw tables), and a syscall or `rep movs` aborts the match outright, so the jump goes through the table
/// word the load produced.
pub fn xav_amir_jtbl_find_mov(imap: XaiInstVec, start_idx: i64, cur_idx: i64, dst_reg: i64, rem: i64) -> Val {
    if ((cur_idx < start_idx) || (rem < 0)) {
        None
    } else {
        let ins = al_at(imap, cur_idx);
        let op = head(ins);
        if ((op == 44) && (nth(1, ins) == dst_reg)) {
            if ((cur_idx > start_idx) && (xav_list_len(ins) == 4)) {
                let i2 = al_at(imap, al_wrap((cur_idx - 1)));
                if ((head(i2) == 15) &&
                    (nth(1, i2) == nth(2, ins)) &&
                    stringp(nth(2, i2)) &&
                    al_truthy(&(xav_amir_user_ns_p(nth(2, i2), "xjtbl_")))) {
                    nth(2, i2)
                } else {
                    None
                }
            } else {
                None
            }
        } else if ((op == 9) ||
            (op == 59) ||
            (op == 53) ||
            (op == 54) ||
            (op == 55) ||
            (op == 243) ||
            (op == 244)) {
            None
        } else if (!((xav_gpr_write_superset(ins) & xav_bit(dst_reg)) == 0)) {
            None
        } else {
            xav_amir_jtbl_find_mov(imap, start_idx, al_wrap((cur_idx - 1)), dst_reg, al_wrap((rem - 1)))
        }
    }
}

/// Resolve one jump table's emitted .data target label strings into deduplicated local block IDs, failing closed
/// if any target is not a defined local label in `l2b`, and recording all claimed target label keys.
pub fn xav_amir_resolve_jtbl_tgts(tgts: Val, tlbl: String, l2b: XaiStrIntMap, fn_name: String, bseen: XaiIntSet, bids: XaiIntList, claimed: XaiStrSet) -> Val {
    if tgts.is_none() {
        (true, None, reverse(bids), claimed)
    } else {
        let tgt = head(tgts);
        let k = xav_lbl_key(tgt);
        if (!l2b.contains_key(k)) {
            (None, concat(fn_name, ": jump table ", tlbl, " references unknown local label ", tgt), None, claimed)
        } else {
            let bid = l2b.get(k);
            let claimed1 = map_put(claimed, k, true);
            if bseen.contains_key(bid) {
                xav_amir_resolve_jtbl_tgts(tail(tgts), tlbl, l2b, fn_name, bseen, bids, claimed1)
            } else {
                xav_amir_resolve_jtbl_tgts(tail(tgts), tlbl, l2b, fn_name, map_put(bseen, bid, true), cons(bid, bids), claimed1)
            }
        }
    }
}

/// Build the verified `xjtbl_* -> target-block-ids` map and the set of all claimed target labels from a function's
/// 6th-element jump-table metadata, rejecting duplicate table entries or unknown targets.
pub fn xav_amir_build_jtbl_map(jtbls: Val, l2b: XaiStrIntMap, fn_name: String, jmap: XaiJtblMap, claimed: XaiStrSet) -> Val {
    if jtbls.is_none() {
        (true, None, jmap, claimed)
    } else {
        let jt = head(jtbls);
        let tlbl = head(jt);
        if jmap.contains_key(tlbl) {
            (None, concat(fn_name, ": duplicate jump-table metadata for ", tlbl), jmap, claimed)
        } else {
            let (ok, err, bids, claimed1) = xav_amir_resolve_jtbl_tgts(tail(jt), tlbl, l2b, fn_name, HashMap::new(), None, claimed);
            if ok.is_none() {
                (None, err, jmap, claimed1)
            } else {
                xav_amir_build_jtbl_map(tail(jtbls), l2b, fn_name, map_put(jmap, tlbl, bids), claimed1)
            }
        }
    }
}

/// Fail closed if any `xjta_*` or `xjtd_*` label defined in the function is omitted from jump-table metadata.
pub fn xav_amir_check_unclaimed_jtbl_lbls(llist: Vec<Val>, claimed: XaiStrSet, fn_name: String) -> Val {
    if llist.is_none() {
        None
    } else {
        let lbl = head(llist);
        if (stringp(lbl) &&
            (al_truthy(&(xav_str_starts_with_p(lbl, "xjta_"))) ||
                al_truthy(&(xav_str_starts_with_p(lbl, "xjtd_")))) &&
            (!claimed.contains_key(xav_lbl_key(lbl)))) {
            concat(fn_name, ": jump-table target label ", lbl, " is unaccounted for in jump-table metadata")
        } else {
            xav_amir_check_unclaimed_jtbl_lbls(tail(llist), claimed, fn_name)
        }
    }
}

/// Fail closed if any table in jump-table metadata was never reached by a verified `op 60` dispatch in the CFG.
pub fn xav_amir_check_unreached_jtbls(keys: XaiStrList, seen_jtbls: XaiStrSet, fn_name: String) -> Val {
    if keys.is_none() {
        None
    } else if (!seen_jtbls.contains_key(head(keys))) {
        concat(fn_name, ": jump table ", head(keys), " in metadata is never reached by any verified dispatch")
    } else {
        xav_amir_check_unreached_jtbls(tail(keys), seen_jtbls, fn_name)
    }
}

/// Compute CFG successors and verified jump-table load site in a single backward scan.
/// Returns `(values succs is-jtbl err disp-tlbl jload-idx)`.
// local
fn xav_amir_block_succs_site(b: i64, nb: i64, bmap: XaiBlkVec, imap: XaiInstVec, llist: Vec<Val>, l2b: XaiStrIntMap, fn_name: String, has_jtbl_meta: bool, jtbl_map: XaiJtblMap) -> Val {
    let br = al_at(bmap, b);
    let s = head(br);
    let e = tail(br);
    let last_idx = al_wrap((e - 1));
    let ins = al_at(imap, last_idx);
    let op = head(ins);
    if (op == 60) {
        let (jlidx, tlbl) = xav_amir_jtbl_load_site(imap, s, al_wrap((last_idx - 1)), xav_i1(ins), 3);
        if ((!tlbl.is_none()) && (!(al_truthy(&(string_eq_at(tlbl, 0, "xjtbl_")))))) {
            (None, None, concat(fn_name, "@", last_idx.to_string(), ": jump-table dispatch through another unit's table ", tlbl), None, -1)
        } else if (!tlbl.is_none()) {
            if al_truthy(&(has_jtbl_meta)) {
                if (!jtbl_map.contains_key(tlbl)) {
                    (None, None, concat(fn_name, "@", last_idx.to_string(), ": jump-table dispatch ", tlbl, " missing from jump-table metadata"), None, -1)
                } else {
                    let js = jtbl_map.get(tlbl);
                    if js.is_none() {
                        (None, None, concat(fn_name, "@", last_idx.to_string(), ": empty jump-table target list for ", tlbl), None, -1)
                    } else {
                        (js, true, None, tlbl, jlidx)
                    }
                }
            } else {
                (None, None, concat(fn_name, "@", last_idx.to_string(), ": jump-table dispatch ", tlbl, " missing jump-table metadata"), None, -1)
            }
        } else {
            (None, None, None, None, -1)
        }
    } else {
        let (succs, is_jtbl, fall_err) = xav_block_succs(b, nb, bmap, imap, llist, l2b, fn_name);
        (succs, is_jtbl, fall_err, None, -1)
    }
}

/// Compute CFG successors for a MIR basic block, resolving validated `xjtbl_*` jump-table indirect jumps (`op 60`).
/// Returns (values succs is-jtbl err disp-tlbl).
pub fn xav_amir_block_succs(b: i64, nb: i64, bmap: XaiBlkVec, imap: XaiInstVec, llist: Vec<Val>, l2b: XaiStrIntMap, fn_name: String, has_jtbl_meta: bool, jtbl_map: XaiJtblMap) -> Val {
    let (succs, is_jtbl, err, disp, _jlidx) = xav_amir_block_succs_site(b, nb, bmap, imap, llist, l2b, fn_name, has_jtbl_meta, jtbl_map);
    (succs, is_jtbl, err, disp)
}

/// Refine each rbp slot offset in `slots` to `'fx` when it currently holds a tagged Alien value (`nil`, `'nfx`, `'nfx-nil`, `'fx`).
// local
fn xav_amir_refine_fx_slots(slots: XaiIntList, rs: XaiRslotsMap) -> XaiRslotsMap {
    if slots.is_none() {
        rs
    } else {
        let off = head(slots);
        let rtag = xav_rs_get(rs, off);
        let rs1 = if (rtag.is_none() ||
                al_eq(rtag, sym("nfx")) ||
                al_eq(rtag, sym("nfx-nil")) ||
                al_eq(rtag, sym("fx"))) {
            xav_rs_put(rs, off, sym("fx"))
        } else {
            rs
        };
        xav_amir_refine_fx_slots(tail(slots), rs1)
    }
}

/// Pair MIR CFG successors with outgoing state, refining `aux` fixnum provenance, `nfx`, value kinds and the re-tested frame
/// slots `fx-slots` along the fixnum-guard edge (`fx-blk`) and zero-equality edge (`z-blk`), and setting `r9-catch-ptr` (2048)
/// / `mv-marker-ok` (4096) along `fall-blk`.
pub fn xav_amir_make_edges_fx(succs: XaiIntList, st: XaiAmirSt, fall_blk: i64, fx_blk: i64, fx_mask: i64, fx_slot: Val, z_blk: i64, z_mask: i64, catch_fall_p: bool, mv_fall_p: bool, acc: XaiEdgeList) -> XaiEdgeList {
    if succs.is_none() {
        acc
    } else {
        let sb = head(succs);
        let do_fx1 = ((!(fx_mask == 0)) && (sb == fx_blk));
        let do_z = ((!(z_mask == 0)) && (sb == z_blk));
        let do_fx = (if al_truthy(&(do_fx1)) { do_fx1 } else { do_z });
        let do_sl0 = ((fx_mask == 0) && ((sb == fx_blk) && (!fx_slot.is_none())));
        let em = ((if al_truthy(&(do_fx1)) { fx_mask } else { 0 }) | (if al_truthy(&(do_z)) { z_mask } else { 0 }));
        let do_cp = (if al_truthy(&(catch_fall_p)) { (sb == fall_blk) } else { None });
        let do_mv = (if al_truthy(&(mv_fall_p)) { (sb == fall_blk) } else { None });
        let est = if (al_truthy(&(do_fx)) || al_truthy(&(do_sl0)) || al_truthy(&(do_cp)) || al_truthy(&(do_mv))) {
            {
                let fl0 = al_at(st, 2);
                let fl1 = (if al_truthy(&(do_cp)) { xav_flag_set(fl0, 2048) } else { fl0 });
                let nfl = (if al_truthy(&(do_mv)) { xav_flag_set(fl1, 4096) } else { fl1 });
                let aux = al_at(st, 8);
                let fvm = (if al_truthy(&(do_fx)) { xav_fx_vk_mask(em, st) } else { 0 });
                let nfxm = ((fvm ^ 65535) & 65535);
                let naux = if al_truthy(&(do_fx)) {
                    xav_amir_pack_aux((aux & 65535), (((aux >> 16) & 65535) | fvm), (((aux >> 32) & 65535) & nfxm))
                } else {
                    aux
                };
                let do_rsl = if al_truthy(&(al_or((if al_truthy(&(do_fx1)) { (!(fvm == 0)) } else { None }), || do_sl0))) {
                    (if (!fx_slot.is_none()) { xav_flag_pm(fl0, 1) } else { None })
                } else {
                    None
                };
                let nnfx0 = (if al_truthy(&(do_fx)) { xav_nfx_clr_mask(al_at(st, 9), fvm) } else { al_at(st, 9) });
                let nnfx = if al_truthy(&(do_rsl)) {
                    xav_nilsm_clr_slots((if pairp(fx_slot) { fx_slot } else { vec![fx_slot] }), nnfx0)
                } else {
                    nnfx0
                };
                let nvk = (if al_truthy(&(do_fx)) { xav_vk_fx_mask_loop(al_at(st, 5), fvm, 0) } else { al_at(st, 5) });
                let nrs = if al_truthy(&(do_rsl)) {
                    xav_amir_refine_fx_slots((if pairp(fx_slot) { fx_slot } else { vec![fx_slot] }), al_at(st, 6))
                } else {
                    al_at(st, 6)
                };
                let ncd0 = {
                    let cd = al_at(st, 13);
                    if (al_truthy(&(do_mv)) && (!((cd & 262) == 0))) {
                        (cd & (262 ^ -1))
                    } else {
                        cd
                    }
                };
                let ncd = (if al_truthy(&(do_fx)) { xav_cd_clr_ptr60(ncd0, fvm) } else { ncd0 });
                xav_amir_st_cfi_of(
                    xav_amir_mk_st(
                        al_at(st, 0),
                        al_at(st, 1),
                        nfl,
                        al_at(st, 3),
                        al_at(st, 4),
                        nvk,
                        nrs,
                        al_at(st, 7),
                        naux,
                        nnfx,
                        al_at(st, 10),
                        al_at(st, 11),
                        al_at(st, 12),
                        ncd
                    ),
                    st
                )
            }
        } else {
            st
        };
        xav_amir_make_edges_fx(tail(succs), st, fall_blk, fx_blk, fx_mask, fx_slot, z_blk, z_mask, catch_fall_p, mv_fall_p, cons(cons(sb, est), acc))
    }
}

/// Clear a nil-only `nfx` bit (`cd.np60` set, `nfx(r)` set, `cd.ptr60(r)` clear) on edge `nn-blk` where `r != 7` is proven.
/// Sound because every non-nil non-fixnum producer sets `cd.ptr60` under `np60`, except on registers of address
/// provenance (an `adr` register stepped by `add/sub/or/xor r, 0` or `lea d, [b+0]` drops ptr60 but keeps nfx, and a
/// copy into rsp/rbp leaves cd unchanged); those are raw anyway, and the R2-03 deny filter (xav-fx-vk-mask) keeps the
/// refinement off them so the argument holds locally rather than through that invariant.
// local
fn xav_amir_clear_nonnil_edges(edges: XaiEdgeList, nn_blk: i64, r: i64, acc: XaiEdgeList) -> XaiEdgeList {
    if edges.is_none() {
        reverse(acc)
    } else {
        let e = head(edges);
        let sb = head(e);
        let st = tail(e);
        let cd = al_at(st, 13);
        let nfx = al_at(st, 9);
        if ((sb == nn_blk) &&
            al_truthy(&(xav_cd_np60_p(cd))) &&
            al_truthy(&(xav_nfx_p(nfx, r))) &&
            ((xav_cd_ptr60(cd) & xav_bitm(r)) == 0) &&
            (!(xav_fx_vk_mask(xav_bitm(r), st) == 0))) {
            let st1 = xav_amir_st_cfi_of(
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
                    xav_nilm_put(xav_nfx_clr(nfx, r), r, None),
                    al_at(st, 10),
                    al_at(st, 11),
                    al_at(st, 12),
                    cd
                ),
                st
            );
            xav_amir_clear_nonnil_edges(tail(edges), nn_blk, r, cons(cons(sb, st1), acc))
        } else {
            xav_amir_clear_nonnil_edges(tail(edges), nn_blk, r, cons(e, acc))
        }
    }
}

/// Target block of the zero edge of a catch-chain emptiness test ending block `[s, e)` (`cmp r, 0` or `test r, r`,
/// then `je`/`jne` between two local blocks) when `r` holds exactly gs:[208] ('ctop) in `st`, else -1.
pub fn xav_amir_cempty_blk(imap: XaiInstVec, s: i64, e: i64, l2b: XaiStrIntMap, fall_blk: i64, st: XaiAmirSt) -> i64 {
    let i0 = al_wrap((e - 1));
    let fpm = al_at(st, 10);
    if ((fpm.len() == 0) || (i0 < al_wrap((s + 1)))) {
        -1
    } else {
        let ins0 = al_at(imap, i0);
        let ins1 = al_at(imap, al_wrap((i0 - 1)));
        let op0 = head(ins0);
        let op1 = head(ins1);
        let r = (if ((op1 == 28) && numberp(xav_i1(ins1)) && (xav_i1(ins1) == xav_i2(ins1))) { xav_i1(ins1) } else { (if ((op1 == 10) && numberp(xav_i1(ins1)) && (xav_i2(ins1) == 0)) { xav_i1(ins1) } else { -1 }) });
        if ((r < 0) ||
            (r >= 16) ||
            (!((op0 == 5) || (op0 == 6))) ||
            (!(al_eq(xav_fpm_tc_kind(fpm, r), sym("ctop"))))) {
            -1
        } else {
            let cc = xav_i1(ins0);
            let tgt = xav_i2(ins0);
            let tk = xav_lbl_key(tgt);
            if (cc == "ne") {
                if (al_truthy(&(xav_trap_label_p(tgt))) || (l2b.contains_key(tk) && (!(l2b.get(tk) == fall_blk)))) {
                    fall_blk
                } else {
                    -1
                }
            } else if ((cc == "e") && l2b.contains_key(tk) && (!(l2b.get(tk) == fall_blk))) {
                l2b.get(tk)
            } else {
                -1
            }
        }
    }
}

/// Target block of the non-zero edge of the catch-chain emptiness test given already-computed `ce-blk`, else -1.
// local
fn xav_amir_cnonempty_blk_from(imap: XaiInstVec, e: i64, l2b: XaiStrIntMap, fall_blk: i64, ce_blk: i64) -> i64 {
    if (ce_blk < 0) {
        -1
    } else {
        let i0 = al_at(imap, al_wrap((e - 1)));
        let tk = xav_lbl_key(xav_i2(i0));
        if (xav_i1(i0) == "e") {
            fall_blk
        } else if l2b.contains_key(tk) {
            l2b.get(tk)
        } else {
            -1
        }
    }
}

/// Target block of the in-bounds edge of the h.catch.enter depth check ending block `[s, e)` (`cmp slot, lim` with
/// `slot` exactly the free 'cslot and `lim` exactly `tcb + 63392`), else -1.
pub fn xav_amir_cbound_blk(imap: XaiInstVec, s: i64, e: i64, l2b: XaiStrIntMap, fall_blk: i64, st: XaiAmirSt) -> i64 {
    let fpm = al_at(st, 10);
    if ((fpm.len() == 0) || (al_wrap((e - s)) < 2)) {
        -1
    } else {
        let i1 = al_at(imap, al_wrap((e - 2)));
        let i0 = al_at(imap, al_wrap((e - 1)));
        if (!(al_eq(head(i1), 22) &&
            (al_eq(head(i0), 5) || al_eq(head(i0), 6)) &&
            al_eq(xav_fpm_tc_kind(fpm, xav_i1(i1)), sym("cslot")) &&
            (xav_fpm_tc_prov(fpm, xav_i2(i1)) == cons(sym("tcb"), 63392)))) {
            -1
        } else {
            let cc = xav_i1(i0);
            let tk = xav_lbl_key(xav_i2(i0));
            let tb = (if l2b.contains_key(tk) { l2b.get(tk) } else { -1 });
            if (tb == fall_blk) {
                -1
            } else if (cc == "ae") {
                fall_blk
            } else if ((cc == "b") && (tb >= 0)) {
                tb
            } else {
                -1
            }
        }
    }
}

/// `fpm` with each catch-chain fact `(key . value)` of `facts` set (see xav-fpm-drop-catch-facts).
pub fn xav_fpm_put_facts(fpm: XaiFpMap, facts: Vec<Val>) -> XaiFpMap {
    if facts.is_none() {
        fpm
    } else {
        xav_fpm_put_facts(map_put(fpm, head(head(facts)), tail(head(facts))), tail(facts))
    }
}

/// Mark the edges of `edges` that enter block `cb` with the catch-chain facts `facts`.
pub fn xav_amir_mark_facts(edges: XaiEdgeList, cb: i64, facts: Vec<Val>, acc: XaiEdgeList) -> XaiEdgeList {
    if edges.is_none() {
        reverse(acc)
    } else {
        let ed = head(edges);
        let st = tail(ed);
        let ned = if (head(ed) == cb) {
            cons(
                head(ed),
                xav_amir_st_cfi_of(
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
                        xav_fpm_put_facts(al_at(st, 10), facts),
                        al_at(st, 11),
                        al_at(st, 12),
                        al_at(st, 13)
                    ),
                    st
                )
            )
        } else {
            ed
        };
        xav_amir_mark_facts(tail(edges), cb, facts, cons(ned, acc))
    }
}

/// Compute static per-block CFG, jump-table, and branch-guard facts once per block so worklist revisits reuse them in O(1).
/// Returns `(values ok desc-or-err)`.
// local
fn xav_amir_blk_desc(b: i64, nb: i64, bmap: XaiBlkVec, imap: XaiInstVec, llist: Vec<Val>, l2b: XaiStrIntMap, fn_name: String, has_jtbl_meta: bool, jtbl_map: XaiJtblMap, jspan_map: XaiStrIntMap, eq_m: HashMap<Val, Val>, need_ubnd: bool) -> Val {
    let br = al_at(bmap, b);
    let s = head(br);
    let e = tail(br);
    let nb1 = al_wrap((b + 1));
    let (succs, is_jtbl, fall_err, disp_tlbl, jlidx) = xav_amir_block_succs_site(b, nb, bmap, imap, llist, l2b, fn_name, has_jtbl_meta, jtbl_map);
    if (!fall_err.is_none()) {
        (None, fall_err)
    } else {
        let jinfo = if al_truthy(&(is_jtbl)) {
            if (disp_tlbl.is_none() || (!jspan_map.contains_key(disp_tlbl)) || (jlidx < 0)) {
                sym("jtbl-err")
            } else {
                vec![jlidx, disp_tlbl, jspan_map.get(disp_tlbl)]
            }
        } else {
            None
        };
        let next_tail_k = if ((nb1 < nb) && (succs == vec![nb1])) {
            {
                let nbr = al_at(bmap, nb1);
                let ns = xav_amir_skip_lbls(imap, head(nbr), tail(nbr));
                if al_truthy(&(xav_amir_catch_ret_tail_p(imap, ns, tail(nbr)))) {
                    xav_i2(al_at(imap, ns))
                } else {
                    0
                }
            }
        } else {
            0
        };
        if al_eq(jinfo, sym("jtbl-err")) {
            (None, concat(fn_name, ": jump-table dispatch ", disp_tlbl.to_string(), " failed bounds-site match"))
        } else {
            let (fx_blk, fx_mask, z_blk, z_mask, fx_slots) = {
    let pre = (if (eq_m.len() == 0) { None } else { eq_m.get(b) });
    let (gb, gm) = xav_fx_guard_edge(imap, s, e, l2b, nb1, (if pairp(pre) { nth(0, pre) } else { None }));
    let (zb, zm) = xav_zero_guard_edge(imap, s, e, l2b, nb1, (if pairp(pre) { nth(0, pre) } else { None }));
    if (gb >= 0) {
        (gb, gm, zb, zm, xav_fx_guard_slot(imap, s, e))
    } else {
        let (ib, im) = xav_impl_guard_edge(imap, s, e, l2b, nb1, (if pairp(pre) { nth(1, pre) } else { None }));
        if (ib >= 0) {
            (ib, im, zb, zm, xav_fx_guard_slot(imap, s, e))
        } else {
            let (fb, fsl) = xav_fx_flag_slot_edge(imap, s, e, l2b, nb1);
            if (fb >= 0) {
                (fb, 0, zb, zm, fsl)
            } else {
                (zb, zm, -1, 0, (if (zb < 0) { None } else { xav_fx_guard_slot(imap, s, e) }))
            }
        }
    }
};
            let (ub_blk, ub_reg, ub_lim, ub_copy) = if al_truthy(&(need_ubnd)) {
    xav_ubnd_branch_edge(imap, s, e, l2b, nb1)
} else {
    (-1, -1, 0, -1)
};
            let (nn_blk, nn_reg) = xav_nonnil_guard_edge(imap, s, e, l2b, nb1);
            (true, vec![
                s,
                e,
                succs,
                is_jtbl,
                disp_tlbl,
                jinfo,
                next_tail_k,
                fx_blk,
                fx_mask,
                z_blk,
                z_mask,
                fx_slots,
                ub_blk,
                ub_reg,
                ub_lim,
                xav_amir_fallthrough_catch_ptr_p(imap, s, e),
                xav_amir_fallthrough_mv_marker_p(imap, s, e, l2b, nb1),
                {
                    let pre = (if (eq_m.len() == 0) { None } else { eq_m.get(b) });
                    xav_amir_clo_guard_info(
                        imap,
                        s,
                        e,
                        l2b,
                        nb1,
                        (if pairp(pre) { nth(0, pre) } else { None }),
                        (if pairp(pre) { nth(2, pre) } else { HashMap::new() })
                    )
                },
                ub_copy,
                nn_blk,
                nn_reg
            ])
        }
    }
}

/// Worklist fixed-point verifier for one lowered x86-64 AIR MIR function, checking CFG safety, R1-R4 GC/ABI invariants,
/// fixnum edges, jump-table bounds, catch-ret unwinds, and catch edges with per-block static fact caching.
// !unique: in_states: (!vec any), bcache: (!vec any)
pub fn xav_amir_wl_loop(wl: XaiIntList, nb: i64, bmap: XaiBlkVec, imap: XaiInstVec, llist: Vec<Val>, l2b: XaiStrIntMap, in_states: Vec<Val>, fn_name: String, meta_ngc: Val, rt_tbls: Val, code_lbls: XaiStrSet, has_jtbl_meta: bool, jtbl_map: XaiJtblMap, jspan_map: XaiStrIntMap, seen_jtbls: XaiStrSet, steps: i64, eq_m: HashMap<Val, Val>, need: i64, bcache: Vec<Val>) -> Val {
    if wl.is_none() {
        if al_truthy(&(has_jtbl_meta)) {
            let uerr = xav_amir_check_unreached_jtbls(map_keys(jtbl_map), seen_jtbls, fn_name);
            if uerr.is_none() {
                (true, "OK")
            } else {
                (None, uerr)
            }
        } else {
            (true, "OK")
        }
    } else if (steps <= 0) {
        (None, concat(fn_name, ": AIR MIR CFG verifier exceeded iteration bound"))
    } else {
        let b = head(wl);
        let rem = tail(wl);
        let cached = al_at(bcache, b);
        let (ok_d, desc) = if (!cached.is_none()) {
    (true, cached)
} else {
    xav_amir_blk_desc(b, nb, bmap, imap, llist, l2b, fn_name, has_jtbl_meta, jtbl_map, jspan_map, eq_m, (!((need & 1) == 0)))
};
        if ok_d.is_none() {
            (None, desc)
        } else {
            let bcache2: Vec<Val> = (if (!cached.is_none()) { bcache } else { map_put(bcache, b, desc) }); // !unique
            let s = al_at(desc, 0);
            let e = al_at(desc, 1);
            let succs = al_at(desc, 2);
            let is_jtbl = al_at(desc, 3);
            let disp_tlbl = al_at(desc, 4);
            let seen2 = (if disp_tlbl.is_none() { seen_jtbls } else { map_put(seen_jtbls, disp_tlbl, true) });
            let (ok_b, out_st, cedges, err_b) = xav_amir_exec_blk(s, e, imap, al_at(in_states, b), fn_name, meta_ngc, is_jtbl, al_at(desc, 5), al_at(desc, 6), l2b, rt_tbls, code_lbls, None, None, 0, 0, 0, None, need, jspan_map);
            if ok_b.is_none() {
                (None, err_b)
            } else {
                let nb1 = al_wrap((b + 1));
                let fx_edges0 = xav_amir_make_edges_fx(succs, out_st, nb1, al_at(desc, 7), al_at(desc, 8), al_at(desc, 11), al_at(desc, 9), al_at(desc, 10), al_at(desc, 15), al_at(desc, 16), None);
                let fx_edges = if (al_at(desc, 19) < 0) {
                    fx_edges0
                } else {
                    xav_amir_clear_nonnil_edges(fx_edges0, al_at(desc, 19), al_at(desc, 20), None)
                };
                let ub_blk = al_at(desc, 12);
                let ub_edges1 = if (ub_blk < 0) {
                    fx_edges
                } else {
                    xav_ubnd_mark_edges(fx_edges, ub_blk, al_at(desc, 13), al_at(desc, 14), None)
                };
                let ub_edges0 = if ((ub_blk < 0) || (al_at(desc, 18) < 0)) {
                    ub_edges1
                } else {
                    xav_ubnd_mark_edges(ub_edges1, ub_blk, al_at(desc, 18), al_at(desc, 14), None)
                };
                let ub_edges2 = if (al_at(desc, 17)).is_none() {
                    ub_edges0
                } else {
                    xav_amir_mark_clo_edges(ub_edges0, al_at(desc, 17), None)
                };
                let ub_edges = {
                    let (hp_blk, hp_reg, hp_d) = xav_amir_hp_prove_edge(imap, s, e, l2b, nb1, al_at(out_st, 10));
                    if (hp_blk < 0) {
                        ub_edges2
                    } else {
                        xav_amir_mark_hp_edges(ub_edges2, hp_blk, hp_reg, hp_d, None)
                    }
                };
                let nz_edges = {
                    let (nz_blk, nz_m) = xav_nz_guard_edge(
                    imap,
                    s,
                    e,
                    l2b,
                    nb1,
                    {
                        let pre = (if (eq_m.len() == 0) { None } else { eq_m.get(b) });
                        if pairp(pre) {
                            nth(0, pre)
                        } else {
                            None
                        }
                    }
                );
                    if (nz_blk < 0) {
                        ub_edges
                    } else {
                        xav_amir_mark_nz_edges(ub_edges, nz_blk, nz_m, None)
                    }
                };
                let all_edges = if al_truthy(&(xav_fpm_bare_p(al_at(out_st, 10)))) {
                    (if cedges.is_none() { nz_edges } else { xav_append_fast(nz_edges, cedges) })
                } else {
                    {
                        let ce_blk = xav_amir_cempty_blk(imap, s, e, l2b, nb1, out_st);
                        let cn_blk = xav_amir_cnonempty_blk_from(imap, e, l2b, nb1, ce_blk);
                        let cb_blk = xav_amir_cbound_blk(imap, s, e, l2b, nb1, out_st);
                        let ce0 = if (ce_blk < 0) {
                            nz_edges
                        } else {
                            xav_amir_mark_facts(nz_edges, ce_blk, vec![cons(32, sym("cempty")), cons(34, sym("cbound"))], None)
                        };
                        let ce1 = if (cn_blk < 0) {
                            ce0
                        } else {
                            xav_amir_mark_facts(ce0, cn_blk, vec![cons(32, sym("cnonempty"))], None)
                        };
                        let ce2 = if (cb_blk < 0) {
                            ce1
                        } else {
                            xav_amir_mark_facts(ce1, cb_blk, vec![cons(34, sym("cbound"))], None)
                        };
                        if cedges.is_none() {
                            ce2
                        } else {
                            xav_append_fast(ce2, cedges)
                        }
                    }
                };
                let ee = (if ((need & 4) == 0) { "" } else { xav_amir_entry_edges_err(all_edges) });
                if (!(ee == "")) {
                    (None, concat(fn_name, "@", (al_wrap((e - 1))).to_string(), ": ", ee))
                } else {
                    let is2: Vec<Val> = xav_amir_prop_edges(all_edges, in_states, nb, rem, fn_name); // !unique
                    let err_p = al_at(is2, al_wrap((nb + 1)));
                    if (!err_p.is_none()) {
                        (None, err_p)
                    } else {
                        let wl2 = al_at(is2, nb);
                        xav_amir_wl_loop(wl2, nb, bmap, imap, llist, l2b, is2, fn_name, meta_ngc, rt_tbls, code_lbls, has_jtbl_meta, jtbl_map, jspan_map, seen2, al_wrap((steps - 1)), eq_m, need, bcache2)
                    }
                }
            }
        }
    }
}

/// Check entry stack guard covering `min-frame` bytes: fast 3-instruction `gs:[504]` guard for frames <= 4096 B,
/// or the 7-instruction frame-sized guard (or 4-instruction huge-frame trap) with verified size and skip target.
pub fn xav_amir_has_guard_p(insts: Vec<Val>, min_frame: Val) -> bool {
    if insts.is_none() {
        None
    } else if (pairp(tail(insts)) &&
        pairp(tail(tail(insts))) &&
        (head(insts) == vec![70, 11, 504]) &&
        (((min_frame <= 4096) &&
                (nth(1, insts) == vec![22, 4, 11]) &&
                (nth(2, insts) == vec![5, "be", "rt_sb_stack_err"])) ||
            ((nth(1, insts) == vec![28, 11, 11]) &&
                pairp(nth(2, insts)) &&
                (head(nth(2, insts)) == 5) &&
                (nth(1, nth(2, insts)) == "e") &&
                pairp(tail(tail(tail(insts)))) &&
                al_truthy(&({
                    let lok = nth(2, nth(2, insts));
                    let r3 = tail(tail(tail(insts)));
                    if ((head(r3) == vec![7, "rt_sb_stack_err"]) && pairp(tail(r3)) && (nth(1, r3) == vec![0, lok])) {
                        true
                    } else {
                        if pairp(tail(r3)) {
                            if pairp(tail(tail(r3))) {
                                if pairp(tail(tail(tail(r3)))) {
                                    if pairp(tail(tail(tail(tail(r3))))) {
                                        if pairp(head(r3)) {
                                            if (head(head(r3)) == 11) {
                                                if (nth(1, head(r3)) == 11) {
                                                    if al_truthy(&({
                                                            let imm = nth(2, head(r3));
                                                            (numberp(imm) && ((!f64p(imm)) && ((imm > 4096) && (imm >= min_frame))))
                                                        })) {
                                                        (
                                                            (nth(1, r3) == vec![5, "b", "rt_sb_stack_err"]) &&
                                                            (
                                                                (nth(2, r3) == vec![22, 4, 11]) &&
                                                                ((nth(3, r3) == vec![5, "be", "rt_sb_stack_err"]) && (nth(4, r3) == vec![0, lok]))
                                                            )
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
                }))))) {
        true
    } else {
        xav_amir_has_guard_p(tail(insts), min_frame)
    }
}

/// Analysis 1 checks of one MIR function entry `(fn-lbl meta-ngc tot-bytes noguard-p insts [jtbls])`: its own entry
/// label first, the entry stack guard, and every instruction's structure, operand and label bounds. nil or the error.
// local
fn xav_amir_fn_bounds_err(fent: Val, ll: Val, fn_entries: XaiStrSet, code_lbls: XaiStrSet, strict_p: bool, bopts: Val) -> Val {
    let flen = (if pairp(fent) { xav_list_len(fent) } else { -1 });
    if (!((flen == 5) || (flen == 6))) {
        "malformed AIR MIR function entry"
    } else {
        let fn_name = (nth(0, fent)).to_string();
        let tot_bytes = nth(2, fent);
        let insts = nth(4, fent);
        let req_frame = if (numberp(tot_bytes) && (!f64p(tot_bytes)) && (tot_bytes > 0)) {
            (tot_bytes + 16)
        } else {
            0
        };
        if ((!pairp(insts)) ||
            (!pairp(head(insts))) ||
            (!(al_eq(head(head(insts)), 0))) ||
            (!pairp(tail(head(insts)))) ||
            (!(xav_lbl_key(xav_i1(head(insts))) == xav_lbl_key(fn_name)))) {
            concat(fn_name, ": AIR MIR function must start with (0 fn-lbl)")
        } else if ((nth(3, fent)).is_none() && (!(al_truthy(&(xav_amir_has_guard_p(insts, req_frame)))))) {
            concat(fn_name, ": missing entry stack guard (gs:[504])")
        } else {
            let berr = xav_amir_check_bounds_loop(
                insts,
                0,
                fn_name,
                (if ll.is_none() { HashMap::new() } else { ll }),
                fn_entries,
                code_lbls,
                strict_p,
                bopts
            );
            if (!berr.is_none()) {
                berr
            } else if al_truthy(&(xav_bopts_fpx_p(bopts))) {
                None
            } else {
                xav_amir_fpx_guard_err(insts, fn_name, (if (flen == 6) { nth(5, fent) } else { None }))
            }
        }
    }
}

/// Worklist verification of one function body from its entry state `in0` (xav-amir-wl-loop; `has-jt` with the jump-table
/// maps): (values ok msg). A rejected body runs once more with `need` bit 3, which turns the stack read guard
/// (xav-amir-stack-read-err) off, and that run's error is the one reported when it has one: the guard only rejects
/// bodies every other rule accepts, so it never changes another rule's diagnostic (rt-tbls slot 17 runs only that
/// second pass, xav-amir-mir-fail-msg). The block-visit budget grows with
/// the block count `nb` (64 visits per block over a base of 40000), as the unwritten-byte sets (fpm key 40) of a large
/// frame can widen a block's entry state many times (a 22,255-instruction -O2 function needs 53,049 visits).
/// Allocate fresh `!vec` state table of size `nb + 2` seeded with entry state `st0` at block 0.
// local
// !unique: -> (!vec any)
fn xav_amir_init_in_vec(nb: i64, st0: XaiAmirSt) -> Vec<Val> {
    let v: Vec<Val> = vec![None; (al_wrap((nb + 2))) as usize]; // !unique
    map_put(v, 0, st0)
}

/// Run the MIR CFG worklist verifier for one function, retrying without the stack-read guard to preserve diagnostic priority.
// local
fn xav_amir_wl_run(nb: i64, bmap: XaiBlkVec, imap: XaiInstVec, llist: Vec<Val>, l2b: XaiStrIntMap, st0: XaiAmirSt, fn_name: String, meta_ngc: Val, rt_tbls: Val, code_lbls: XaiStrSet, has_jt: bool, jtbl_map: XaiJtblMap, jspan_map: XaiStrIntMap, eq_m: HashMap<Val, Val>, need: i64) -> Val {
    let fuel = al_wrap((40000 + al_wrap((64 * nb))));
    let (ok, msg) = xav_amir_wl_loop(vec![0], nb, bmap, imap, llist, l2b, xav_amir_init_in_vec(nb, st0), fn_name, meta_ngc, rt_tbls, code_lbls, has_jt, jtbl_map, jspan_map, HashMap::new(), fuel, eq_m, (if al_truthy(&(xav_rt_tbl(rt_tbls, 17, None))) { (need | 8) } else { need }), vec![None; (nb) as usize]);
    if al_truthy(&(ok)) {
        (true, msg)
    } else {
        let (ok2, msg2) = xav_amir_wl_loop(vec![0], nb, bmap, imap, llist, l2b, xav_amir_init_in_vec(nb, st0), fn_name, meta_ngc, rt_tbls, code_lbls, has_jt, jtbl_map, jspan_map, HashMap::new(), fuel, eq_m, (need | 8), vec![None; (nb) as usize]);
        (None, (if al_truthy(&(ok2)) { msg } else { msg2 }))
    }
}

/// Verify one AIR-lowered x86-64 MIR function entry `(fn-lbl meta-ngc tot-bytes noguard-p insts [jtbls])` that already
/// passed the module-wide Analysis 1 pre-pass (xav-amir-fn-bounds-err in xav-amir-compute-interproc). A function
/// that reads r10 on entry with no verified producer of its environment (xav-env-ungrounded, rt-tbls slot 11 value t)
/// or that materializes a refused static closure record (xav-sclo-roots, slot 11 value its diagnostic) is rejected
/// once its body verifies (a body error is reported first). The closure CFI words are tracked only when the function has a CFI sink: a static one
/// (xav-inst-needs-cfi-p) or a direct transfer into an r10-reading closure body (rt-tbls slot 10); any other function
/// runs with the fail-closed constant CFI slots of xav-amir-mk-st, which no check consults. A tracked function starts
/// with r10 a guarded closure, and an r10 reader with the EN mark that it is the very closure it was entered with
/// (xav-cfe-en-p; only a reader's self transfers consult it).
/// Populate per-function cached slots `18..21` (`in-mir-nhr`, `in-raw-mv`, `t2-in-b`, `in-mir-ipra`) on a 23-slot vec `rt-tbls` (slot 22 = `fn-fxret`).
// local
fn xav_amir_fn_rt_tbls(rt_tbls: Val, fn_name: String) -> Vec<Val> {
    let mnhr = xav_rt_tbl(rt_tbls, 5, None);
    let in_nhr = ((!mnhr.is_none()) && mnhr.contains_key(fn_name));
    let rm = xav_rt_tbl(rt_tbls, 16, None);
    let in_rm = ((!rm.is_none()) && rm.contains_key(fn_name));
    let t2m = xav_rt_tbl(rt_tbls, 15, None);
    let t2b = (if ((!t2m.is_none()) && t2m.contains_key(fn_name)) { t2m.get(fn_name) } else { 0 });
    let mip = xav_rt_tbl(rt_tbls, 13, None);
    let in_ip = ((!mip.is_none()) && mip.contains_key(fn_name));
    let fxr = xav_rt_tbl(rt_tbls, 22, None);
    if (vecp(rt_tbls) && (rt_tbls.len() >= 22)) {
        vec![
            al_at(rt_tbls, 0),
            al_at(rt_tbls, 1),
            al_at(rt_tbls, 2),
            al_at(rt_tbls, 3),
            al_at(rt_tbls, 4),
            mnhr,
            al_at(rt_tbls, 6),
            al_at(rt_tbls, 7),
            al_at(rt_tbls, 8),
            al_at(rt_tbls, 9),
            al_at(rt_tbls, 10),
            al_at(rt_tbls, 11),
            al_at(rt_tbls, 12),
            mip,
            al_at(rt_tbls, 14),
            t2m,
            rm,
            al_at(rt_tbls, 17),
            in_nhr,
            in_rm,
            t2b,
            in_ip,
            fxr
        ]
    } else {
        vec![
            xav_rt_tbl(rt_tbls, 0, HashMap::new()),
            xav_rt_tbl(rt_tbls, 1, HashMap::new()),
            xav_rt_tbl(rt_tbls, 2, HashMap::new()),
            xav_rt_tbl(rt_tbls, 3, HashMap::new()),
            xav_rt_tbl(rt_tbls, 4, HashMap::new()),
            mnhr,
            xav_rt_tbl(rt_tbls, 6, None),
            xav_rt_tbl(rt_tbls, 7, None),
            xav_rt_tbl(rt_tbls, 8, None),
            xav_rt_tbl(rt_tbls, 9, None),
            xav_rt_tbl(rt_tbls, 10, None),
            xav_rt_tbl(rt_tbls, 11, None),
            xav_rt_tbl(rt_tbls, 12, None),
            mip,
            xav_rt_tbl(rt_tbls, 14, None),
            t2m,
            rm,
            xav_rt_tbl(rt_tbls, 17, None),
            in_nhr,
            in_rm,
            t2b,
            in_ip,
            fxr
        ]
    }
}

/// Verify one x86-64 AIR MIR function entry (stack balance, R1-R4, jump tables, CFI, and closure-environment roots).
pub fn xav_amir_verify_fn(fent: Val, fn_entries: XaiStrSet, rt_tbls: Val, code_lbls: XaiStrSet) -> Val {
    let flen = (if pairp(fent) { xav_list_len(fent) } else { -1 });
    if (!((flen == 5) || (flen == 6))) {
        (None, "malformed AIR MIR function entry", 0)
    } else {
        let fn_name = (nth(0, fent)).to_string();
        let meta_ngc = nth(1, fent);
        let ftbls = xav_amir_fn_rt_tbls(rt_tbls, fn_name);
        let icache = al_at(ftbls, 9);
        let idx_res = if ((!icache.is_none()) && icache.contains_key(fn_name)) {
            icache.get(fn_name)
        } else {
            xav_index_fn(nth(4, fent))
        };
        let n = nth(0, idx_res);
        let imap = nth(1, idx_res);
        let bmap = nth(2, idx_res);
        let nb = nth(3, idx_res);
        let l2b = nth(4, idx_res);
        let llist = nth(5, idx_res);
        let need_ptr60 = nth(7, idx_res);
        let cd0 = (if al_truthy(&(need_ptr60)) { 72057594037927936 } else { 0 });
        let cfi_p = if (!((nth(8, idx_res)).is_none())) {
            true
        } else {
            {
                let ec = al_at(ftbls, 10);
                ((!ec.is_none()) && ec.contains_key(fn_name))
            }
        };
        let root_v = {
            let er = al_at(ftbls, 11);
            if er.is_none() {
                None
            } else {
                al_map_get_or(er, fn_name, None)
            }
        };
        let reader_p = xav_amir_env_reader_p(fn_name, ftbls);
        let need = (((if al_truthy(&(nth(6, idx_res))) { 1 } else { 0 }) | (if al_truthy(&(cfi_p)) { 2 } else { 0 })) | (if al_truthy(&(reader_p)) { 4 } else { 0 }));
        let am0 = (if al_truthy(&(al_at(ftbls, 18))) { 0 } else { 4096 });
        let in0 = if al_truthy(&(cfi_p)) {
            xav_amir_st_cfie(
                xav_amir_mk_st(0, 0, 0, am0, 0, 1515543125, 0, None, 0, 0, HashMap::new(), HashMap::new(), 0, cd0),
                2049,
                1024,
                None,
                (if al_truthy(&(reader_p)) { 4294967296 } else { 0 })
            )
        } else {
            xav_amir_mk_st(0, 0, 0, am0, 0, 1515543125, 0, None, 0, 0, HashMap::new(), HashMap::new(), 0, cd0)
        };
        let (vok, vmsg, vn) = if (flen == 6) {
    {
        let (jok, jerr, jtbl_map, claimed) = xav_amir_build_jtbl_map(nth(5, fent), l2b, fn_name, HashMap::new(), HashMap::new());
        if jok.is_none() {
            (None, jerr, n)
        } else {
            let cerr = xav_amir_check_unclaimed_jtbl_lbls(llist, claimed, fn_name);
            let jspan_map = xav_amir_build_jspan_map(nth(5, fent), HashMap::new());
            if (!cerr.is_none()) {
                (None, cerr, n)
            } else {
                let (ok, msg) = xav_amir_wl_run(nb, bmap, imap, llist, l2b, in0, fn_name, meta_ngc, ftbls, code_lbls, true, jtbl_map, jspan_map, xav_amir_copy_eq(n, nb, bmap, imap, llist, l2b, fn_name, true, jtbl_map), need);
                if al_truthy(&(ok)) {
                    (true, "OK", n)
                } else {
                    (None, msg, n)
                }
            }
        }
    }
} else {
    {
        let (ok, msg) = xav_amir_wl_run(nb, bmap, imap, llist, l2b, in0, fn_name, meta_ngc, ftbls, code_lbls, None, HashMap::new(), HashMap::new(), xav_amir_copy_eq(n, nb, bmap, imap, llist, l2b, fn_name, None, HashMap::new()), need);
        if al_truthy(&(ok)) {
            (true, "OK", n)
        } else {
            (None, msg, n)
        }
    }
};
        if ((!al_truthy(&(vok))) || root_v.is_none()) {
            (vok, vmsg, vn)
        } else if stringp(root_v) {
            (None, concat(fn_name, root_v), vn)
        } else if al_truthy(&(xav_env_ext_entry_p(fn_name))) {
            (None, concat(fn_name, ": externally callable entry reads r10 as its closure environment on entry;", " another unit can enter it without a verified environment"), vn)
        } else if al_eq(root_v, sym("wp-top")) {
            (None, concat(fn_name, ": top-level function reads r10 as its closure environment on entry;", " the host enters it through its static closure record"), vn)
        } else {
            (None, concat(fn_name, ": root entrypoint reads r10 as its closure environment on entry, but no verified", " caller in this dump passes it one (no function that does not read r10 itself reaches it", " through direct transfers or entry addresses)"), vn)
        }
    }
}

/// Record the jump-table metadata names of `jtbls` (function `fname`) in `owners`: (values owners err), err the first
/// table name already defined by any function.
pub fn xav_amir_dup_jtbl_names(jtbls: Val, fname: String, owners: XaiStrStrMap) -> Val {
    if (!pairp(jtbls)) {
        (owners, None)
    } else if (!(pairp(head(jtbls)) && stringp(head(head(jtbls))))) {
        xav_amir_dup_jtbl_names(tail(jtbls), fname, owners)
    } else {
        let k = head(head(jtbls));
        if owners.contains_key(k) {
            (owners, concat(fname, ": jump table ", k, " already defined by ", owners.get(k)))
        } else {
            xav_amir_dup_jtbl_names(tail(jtbls), fname, map_put(owners, k, concat("table of ", fname)))
        }
    }
}

/// Fold xav-amir-dup-jtbl-names over every function entry `(fn-lbl meta-ngc bytes noguard insts [jtbls])`.
pub fn xav_amir_dup_jtbl_fns(fents: Vec<Val>, owners: XaiStrStrMap) -> Val {
    if (!pairp(fents)) {
        (owners, None)
    } else {
        let fe = head(fents);
        if (pairp(fe) && (xav_list_len(fe) == 6)) {
            let (o1, err) = xav_amir_dup_jtbl_names(nth(5, fe), (nth(0, fe)).to_string(), owners);
            if err.is_none() {
                xav_amir_dup_jtbl_fns(tail(fents), o1)
            } else {
                (o1, err)
            }
        } else {
            xav_amir_dup_jtbl_fns(tail(fents), owners)
        }
    }
}

/// Build the set of all defined function entry labels in a MIR dump so direct call/tailcall targets can be validated.
pub fn xav_amir_collect_entries(fents: Vec<Val>, m: XaiStrSet) -> XaiStrSet {
    if fents.is_none() {
        m
    } else {
        let fe = head(fents);
        let nm = (if pairp(fe) { (nth(0, fe)).to_string() } else { None });
        xav_amir_collect_entries(tail(fents), (if nm.is_none() { m } else { map_put(m, xav_lbl_key(nm), true) }))
    }
}

/// Verify every lowered x86-64 MIR function in a module dump, accumulating total function and instruction counts.
pub fn xav_amir_verify_fns_loop(fents: Vec<Val>, fn_entries: XaiStrSet, rt_tbls: Val, code_lbls: XaiStrSet, nf: i64, ni: i64) -> Val {
    if fents.is_none() {
        (true, "OK", nf, ni)
    } else {
        let (ok, msg, cnt) = xav_amir_verify_fn(head(fents), fn_entries, rt_tbls, code_lbls);
        if ok.is_none() {
            (None, msg, nf, ni)
        } else {
            xav_amir_verify_fns_loop(tail(fents), fn_entries, rt_tbls, code_lbls, al_wrap((nf + 1)), al_wrap((ni + cnt)))
        }
    }
}

/// Analysis 0 (shape) fused with the label pre-passes in ONE traversal of the instruction stream `insts` of function
/// `fname` (each pass over the parsed dump is memory-bound, so one walk replaces four): every IR instruction must be a
/// proper list headed by a fixnum opcode in 0..242, checked before any later pass reads an operand, so a malformed dump
/// (empty instruction, non-numeric or BigInt opcode, vector, dotted stream) is rejected with a diagnostic instead of
/// crashing. Each label `(0 lbl)` joins the dump's code labels `code-lbls`, the label owners `owners` (a string or
/// numeric label some function already defines, in its stream or as a metadata jump table, is `dup-err`, the first
/// one) and, as a well-formed 2-element label, the function's local labels `ll`. Returns
/// (values shape-err code-lbls owners dup-err ll).
// local
fn xav_amir_pre_insts(insts: Val, idx: i64, fname: String, code_lbls: XaiStrSet, owners: XaiStrStrMap, dup_err: Val, ll: XaiStrSet) -> Val {
    if insts.is_none() {
        (None, code_lbls, owners, dup_err, ll)
    } else if (!pairp(insts)) {
        (concat(fname, ": instruction stream is not a proper list"), code_lbls, owners, dup_err, ll)
    } else {
        let ins = head(insts);
        let alen = (if pairp(ins) { xav_list_len(ins) } else { -1 });
        if (!((alen > 0) && numberp(head(ins)) && (head(ins) >= 0) && (head(ins) <= 272))) {
            (concat(fname, "@", idx.to_string(), ": malformed IR instruction (expected a proper list headed by an opcode 0..272): ", ins.to_string()), code_lbls, owners, dup_err, ll)
        } else if ((!(al_eq(head(ins), 0))) || (alen < 2)) {
            xav_amir_pre_insts(tail(insts), al_wrap((idx + 1)), fname, code_lbls, owners, dup_err, ll)
        } else {
            let l = xav_i1(ins);
            let k = xav_lbl_key(l);
            let named = (stringp(l) || numberp(l));
            let dup1 = (if (!dup_err.is_none()) { dup_err } else { (if (al_truthy(&(named)) && owners.contains_key(k)) { concat(fname, ": duplicate label definition ", l.to_string(), " (already defined by ", owners.get(k), ")") } else { None }) });
            xav_amir_pre_insts(tail(insts), al_wrap((idx + 1)), fname, map_put(code_lbls, k, true), (if (al_truthy(&(named)) && dup1.is_none()) { map_put(owners, k, fname) } else { owners }), dup1, (if ((alen == 2) && al_truthy(&(xav_lbl_operand_ok_p(l)))) { map_put(ll, k, true) } else { ll }))
        }
    }
}

/// True when `xs` is a proper list of label strings.
pub fn xav_amir_jtbl_strs_ok_p(xs: Val) -> bool {
    if xs.is_none() {
        true
    } else if (!pairp(xs)) {
        None
    } else if (!stringp(head(xs))) {
        None
    } else {
        xav_amir_jtbl_strs_ok_p(tail(xs))
    }
}

/// Structural check of the optional 6th element `(jtbls)` on an AIR MIR function entry: nil or a proper list of
/// `(jtbl-lbl tgt1 ...)` entries where `jtbl-lbl` starts with `xjtbl_` and every target is a string.
pub fn xav_amir_jtbls_shape_err(jtbls: Val, fn_name: String) -> Val {
    if jtbls.is_none() {
        None
    } else if (!pairp(jtbls)) {
        concat(fn_name, ": malformed AIR MIR jump-table metadata (expected proper list)")
    } else {
        let jt = head(jtbls);
        if (pairp(jt) &&
            (xav_list_len(jt) >= 2) &&
            stringp(head(jt)) &&
            al_truthy(&(xav_str_starts_with_p(head(jt), "xjtbl_"))) &&
            al_truthy(&(xav_amir_jtbl_strs_ok_p(tail(jt))))) {
            xav_amir_jtbls_shape_err(tail(jtbls), fn_name)
        } else {
            concat(fn_name, ": malformed AIR MIR jump-table entry: ", jt.to_string())
        }
    }
}

/// Shape check (meta-ngc in 0..2147483647, then every instruction, then the jump-table metadata) and label pre-passes
/// (xav-amir-pre-insts) over every 5- or 6-element function entry `(fn-lbl meta-ngc bytes noguard insts [jtbls])`, so a
/// BigInt/string field can never reach the fixnum-only pre-passes or step pass; every named entry's own label joins
/// `code-lbls`. Returns (values shape-err code-lbls dup-err llmaps), `llmaps` the local label maps in entry order (nil
/// for a malformed entry); after a shape error the other results are not used.
// local
fn xav_amir_pre_fns(fents: Val, code_lbls: XaiStrSet, owners: XaiStrStrMap, dup_err: Val, lls: Vec<Val>) -> Val {
    if (!pairp(fents)) {
        (None, code_lbls, dup_err, reverse(lls))
    } else {
        let fe = head(fents);
        let flen = (if pairp(fe) { xav_list_len(fe) } else { -1 });
        let cl0 = if (pairp(fe) && (!((nth(0, fe)).is_none()))) {
            map_put(code_lbls, xav_lbl_key((nth(0, fe)).to_string()), true)
        } else {
            code_lbls
        };
        if (!((flen == 5) || (flen == 6))) {
            xav_amir_pre_fns(tail(fents), cl0, owners, dup_err, cons(None, lls))
        } else {
            let ngc = nth(1, fe);
            let fname = (nth(0, fe)).to_string();
            if (!(numberp(ngc) && (ngc >= 0) && (ngc <= 2147483647))) {
                (concat(fname, ": malformed AIR MIR function entry (meta-ngc must be an integer 0..2147483647): ", ngc.to_string()), cl0, dup_err, None)
            } else {
                let (ie, cl1, own1, dup1, ll) = xav_amir_pre_insts(nth(4, fe), 0, fname, cl0, owners, dup_err, HashMap::new());
                let je = (if (ie.is_none() && (flen == 6)) { xav_amir_jtbls_shape_err(nth(5, fe), fname) } else { None });
                if ((!ie.is_none()) || (!je.is_none())) {
                    ((if ie.is_none() { je } else { ie }), cl1, dup1, None)
                } else {
                    xav_amir_pre_fns(tail(fents), cl1, own1, dup1, cons(ll, lls))
                }
            }
        }
    }
}

/// Structural pre-check of an (xa-air-mir-dump[-v2] mode air-h air-l mir-fns [rt-air]) form before any pass reads it,
/// fused with the MIR label pre-passes (xav-amir-pre-fns): (values shape-err code-lbls dup-err llmaps), shape-err nil or
/// the diagnostic for a wrong element count (5, or 6 for `-v2`), a `-v2` entry without its evidence element, or a
/// malformed MIR function entry / instruction stream, dup-err nil or the first label
/// defined twice (xav-amir-dup-jtbl-fns records every metadata jump table first; a dotted function list, which
/// xav-verify-air-form-rt rejects before any duplicate is reported, skips it). Every label of a dump must name
/// exactly one place: the direct ELF assembler keeps one label table for the whole program and lets a later definition
/// silently overwrite an earlier one (xa-lbl-put), so a label defined twice would send direct calls, jumps and table
/// words to code this verifier only checked elsewhere or never.
pub fn xav_amir_dump_pre(form: Val) -> Val {
    if (!(al_truthy(&(xav_mir_dump_len_ok_p(xav_mir_dump_root_of(form, "x64"), form))))) {
        ("malformed xa-air-mir-dump (expected 5 elements, or 6 for -v2)", HashMap::new(), None, None)
    } else if ((nth(2, form)).is_none() && (nth(3, form)).is_none() && (nth(4, form)).is_none()) {
        ("empty xa-air-mir-dump (no AIR or MIR input)", HashMap::new(), None, None)
    } else if (!((xav_mir_dump_form_ev_err(form, "x64")).is_none())) {
        (concat("[", (nth(1, form)).to_string(), " MIR] ", (xav_mir_dump_form_ev_err(form, "x64")).to_string()), HashMap::new(), None, None)
    } else {
        let (owners0, jerr) = if (xav_list_len(nth(4, form)) < 0) {
    (HashMap::new(), None)
} else {
    xav_amir_dup_jtbl_fns(xav_mir_dump_strip_ev_fns(nth(4, form)), HashMap::new())
};
        let (e, code_lbls, dup_err, llmaps) = xav_amir_pre_fns(xav_mir_dump_strip_ev_fns(nth(4, form)), HashMap::new(), owners0, jerr, None);
        ((if e.is_none() { None } else { concat("[", (nth(1, form)).to_string(), " MIR] ", e) }), code_lbls, dup_err, llmaps)
    }
}

/// Verify either an (air-module ...) OR a full (xa-air-mir-dump[-v2] ...) using pre-built runtime tables.
pub fn xav_verify_air_form_rt(form: Val, rt_tbls: Val) -> Val {
    if (!pairp(form)) {
        (None, "AIR dump root must be a list", 0, 0, 0)
    } else if (xav_air_id(head(form)) == "air-module") {
        let (ok, msg, nf) = xav_air_verify_mod(form);
        (ok, msg, nf, 0, 0)
    } else if (pairp(xav_mir_dump_root_of(form, "x64")) && (xav_list_len(form) == 6)) {
        (None, "rt-air-v1 requires linked-image verification with --image", 0, 0, 0)
    } else if pairp(xav_mir_dump_root_of(form, "x64")) {
        let (serr, code_lbls, dup_err, llmaps) = xav_amir_dump_pre(form);
        if (!serr.is_none()) {
            (None, serr, 0, 0, 0)
        } else {
            let mode = nth(1, form);
            let hmod = nth(2, form);
            let lmod = nth(3, form);
            let mir_fns = xav_mir_dump_strip_ev_fns(nth(4, form));
            let (ok_h, msg_h, nf_h) = if hmod.is_none() {
    (true, "OK", 0)
} else {
    xav_air_verify_mod_opts(hmod, mir_fns.is_none())
};
            if ok_h.is_none() {
                (None, concat("[", mode.to_string(), " AIR-H] ", msg_h), 0, 0, 0)
            } else {
                let (ok_l, msg_l, nf_l) = if lmod.is_none() {
    (true, "OK", 0)
} else {
    xav_air_verify_mod_opts(lmod, mir_fns.is_none())
};
                if ok_l.is_none() {
                    (None, concat("[", mode.to_string(), " AIR-L] ", msg_l), nf_h, 0, 0)
                } else if ((!mir_fns.is_none()) && (xav_list_len(mir_fns) < 0)) {
                    (None, concat("[", mode.to_string(), " MIR] malformed mir-fns list (dotted tail)"), al_wrap((nf_h + nf_l)), 0, 0)
                } else {
                    let fn_entries = xav_amir_collect_entries(mir_fns, HashMap::new());
                    let strict_p = xav_rt_strict_unpriv_p(rt_tbls);
                    let bopts = ((if al_truthy(&(xav_rt_image_fpx_p(rt_tbls))) { 1 } else { 0 }) | (if al_truthy(&(xav_rt_allow_priv_isa_p(rt_tbls))) { 2 } else { 0 }));
                    let d4a_err = if ((!al_truthy(&(strict_p))) && ((!hmod.is_none()) || (!lmod.is_none()))) {
                        xav_amir_check_unpriv_d4a_fns(mir_fns)
                    } else {
                        None
                    };
                    if (!d4a_err.is_none()) {
                        (None, concat("[", mode.to_string(), " MIR] ", d4a_err), al_wrap((nf_h + nf_l)), 0, 0)
                    } else {
                        let (b_err, fn_amasks, fn_mvmin, icache, env_callers, env_roots, env_ext) = if (mir_fns.is_none() || (!dup_err.is_none())) {
    (None, HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new())
} else {
    xav_amir_compute_interproc(mir_fns, llmaps, vec![fn_entries, code_lbls, strict_p, bopts])
};
                        let fn_mvmin1 = if ((!mir_fns.is_none()) && dup_err.is_none() && b_err.is_none()) {
                            xav_t2_seed_raw_mv_mvmin(nth(4, form), lmod, fn_mvmin, icache)
                        } else {
                            fn_mvmin
                        };
                        let mir_nhr = if ((!mir_fns.is_none()) && dup_err.is_none() && b_err.is_none()) {
                            xav_amir_compute_nhr_set(mir_fns, xav_rt_tbl(rt_tbls, 0, HashMap::new()), icache)
                        } else {
                            HashMap::new()
                        };
                        let mir_ipra = if ((!mir_fns.is_none()) && dup_err.is_none() && b_err.is_none()) {
                            xav_amir_compute_ipra(mir_fns, mir_nhr, icache)
                        } else {
                            HashMap::new()
                        };
                        let fn_fxret = if ((!mir_fns.is_none()) && dup_err.is_none() && b_err.is_none()) {
                            xav_amir_compute_fxret(mir_fns, icache)
                        } else {
                            HashMap::new()
                        };
                        let dump_no_tc = if ((!mir_fns.is_none()) && dup_err.is_none() && b_err.is_none()) {
                            xav_amir_dump_no_tc_p(mir_fns)
                        } else {
                            None
                        };
                        let tbls = vec![
                            xav_rt_tbl(rt_tbls, 0, HashMap::new()),
                            xav_rt_tbl(rt_tbls, 1, HashMap::new()),
                            xav_rt_tbl(rt_tbls, 2, HashMap::new()),
                            xav_rt_tbl(rt_tbls, 3, HashMap::new()),
                            xav_rt_tbl(rt_tbls, 4, HashMap::new()),
                            mir_nhr,
                            strict_p,
                            fn_amasks,
                            fn_mvmin1,
                            icache,
                            env_callers,
                            env_roots,
                            env_ext,
                            mir_ipra,
                            dump_no_tc,
                            xav_t2_in_bytes_map(nth(4, form), lmod, HashMap::new()),
                            xav_t2_raw_mv_set(nth(4, form), lmod),
                            None,
                            None,
                            None,
                            0,
                            None,
                            fn_fxret
                        ];
                        let (ok_m, msg_m, m_fns, m_insts) = (if mir_fns.is_none() { (true, "OK", 0, 0) } else { (if (!dup_err.is_none()) { (None, dup_err, 0, 0) } else { (if (!b_err.is_none()) { (None, b_err, 0, 0) } else { xav_amir_verify_fns_loop(mir_fns, fn_entries, tbls, code_lbls, 0, 0) }) }) });
                        if ok_m.is_none() {
                            (None, if ((!dup_err.is_none()) || (!b_err.is_none())) {
                                concat("[", mode.to_string(), " MIR] ", msg_m)
                            } else {
                                xav_amir_mir_fail_msg(mir_fns, fn_entries, tbls, code_lbls, form, lmod, mode.to_string(), msg_m)
                            }, al_wrap((nf_h + nf_l)), m_fns, m_insts)
                        } else {
                            let v2_p = (nth(1, xav_mir_dump_root_of(form, "x64")) == 2);
                            let (ok_t2, msg_t2) = xav_x64_tier2_verify_mod(nth(4, form), lmod, v2_p);
                            if ok_t2.is_none() {
                                (None, concat("[", mode.to_string(), " MIR-T2] ", msg_t2), al_wrap((nf_h + nf_l)), m_fns, m_insts)
                            } else {
                                (true, "OK", al_wrap((nf_h + nf_l)), m_fns, m_insts)
                            }
                        }
                    }
                }
            }
        }
    } else {
        (None, concat("unknown AIR dump head: ", head(form).to_string()), 0, 0, 0)
    }
}

/// The error to report when the x86-64 MIR functions `mir-fns` of dump `form` failed verification with `tbls` and `msg`
/// (`mode` tags it): the Tier-2 evidence error (xav-x64-tier2-verify-mod over `lmod`) when the functions verify with the
/// stack read guard off (rt-tbls slot 17) and that evidence fails, as the guard only rejects what every other rule
/// accepts and so must not hide a Tier-2 diagnostic; else `msg` itself as an MIR error.
// local
fn xav_amir_mir_fail_msg(mir_fns: Val, fn_entries: Val, tbls: Val, code_lbls: Val, form: Val, lmod: Val, mode: String, msg: String) -> String {
    let (ok_g, _mg, _gf, _gi) = xav_amir_verify_fns_loop(mir_fns, fn_entries, (if vecp(tbls) { map_put(tbls, 17, true) } else { append(tbls, vec![true]) }), code_lbls, 0, 0);
    if (!al_truthy(&(ok_g))) {
        concat("[", mode, " MIR] ", msg)
    } else {
        let (ok_t2, msg_t2) = xav_x64_tier2_verify_mod(nth(4, form), lmod, (nth(1, xav_mir_dump_root_of(form, "x64")) == 2));
        if al_truthy(&(ok_t2)) {
            concat("[", mode, " MIR] ", msg)
        } else {
            concat("[", mode, " MIR-T2] ", msg_t2)
        }
    }
}

/// Verify the parsed forms of one dump file: exactly one dump form, since a trailing form would never be verified.
pub fn xav_verify_air_forms_rt(forms: Vec<Val>, rt_tbls: Val, what: String) -> (bool, String, i64, i64, i64) {
    if forms.is_none() {
        (None, concat("empty AIR file: ", what), 0, 0, 0)
    } else if (!tail(forms).is_none()) {
        (None, concat("unexpected top-level forms after the AIR dump in ", what), 0, 0, 0)
    } else {
        xav_verify_air_form_rt(head(forms), rt_tbls)
    }
}

/// Read, parse (pure `try-parse-lisp`), and verify an `.airdump` S-expression file using pre-built runtime tables.
// !caps: (!fs-ro !try)
pub fn xav_verify_air_file_rt(air_path: String, rt_tbls: Val) -> (bool, String, i64, i64, i64) {
    if (!al_truthy(&(xav_file_exists_p(air_path)))) {
        (None, concat("AIR file not found: ", air_path), 0, 0, 0)
    } else {
        let rf = xa_try(
            (|| -> String {
                read_file(air_path)
            })
        );
        if (!(vecp(rf) && al_eq(al_at(rf, 0), sym("ok")))) {
            (None, concat("AIR parse error in ", air_path, ": ", (al_at(rf, 1)).to_string()), 0, 0, 0)
        } else {
            let pr = try_parse_lisp(al_at(rf, 1));
            if (!(vecp(pr) && al_eq(al_at(pr, 0), sym("ok")))) {
                (None, concat("AIR parse error in ", air_path, ": ", (al_at(pr, 1)).to_string()), 0, 0, 0)
            } else {
                xav_verify_air_forms_rt(al_at(pr, 1), rt_tbls, air_path)
            }
        }
    }
}

/// Dump `-O2` AIR-H/AIR-L/MIR (running GC slot counts, xa-be-x64-gcd) for one source and verify it with pre-built
/// runtime tables, like xav-verify-lisp-air-rt.
// !caps: (!fs-ro !exec !try)
pub fn xav_verify_lisp_air_o2_rt(comp: String, lisp_path: String, td: String, tag: String, rt_tbls: Val) -> Val {
    let ap = xav_path_join(td, concat(tag, ".airdump"));
    let (ok_d, msg_d) = xav_run_cmd(
    vec![comp, "--call", "xa-dump-air-mir-o2-to", "--aln-file-arg", lisp_path, "--arg", ap],
    concat("dump-air-o2 ", tag)
);
    if ok_d.is_none() {
        (None, msg_d, 0, 0, 0)
    } else {
        xav_verify_air_file_rt(ap, rt_tbls)
    }
}

/// Dump and verify a `.aln` source file under AIR or M4b using pre-built runtime tables.
// !caps: (!fs-ro !exec !try)
pub fn xav_verify_lisp_air_rt(comp: String, lisp_path: String, td: String, tag: String, m4b_p: bool, rt_tbls: Val) -> Val {
    let ap = xav_path_join(td, concat(tag, ".airdump"));
    let fn_name = (if al_truthy(&(m4b_p)) { "xa-dump-air-m4b-mir-to" } else { "xa-dump-air-mir-to" });
    let (ok_d, msg_d) = xav_run_cmd(
    vec![comp, "--call", fn_name, "--aln-file-arg", lisp_path, "--arg", ap],
    concat("dump-air ", tag)
);
    if ok_d.is_none() {
        (None, msg_d, 0, 0, 0)
    } else {
        xav_verify_air_file_rt(ap, rt_tbls)
    }
}

/// True when `v` is an exact integer (never f64) whose low 3 bits are zero (a tagged fixnum / 8-byte aligned offset).
// local
fn xav_fxret_imm8_p(v: Val) -> bool {
    (numberp(v) && ((!f64p(v)) && (al_mod(v, 8) == 0)))
}

/// True when GPR `r` (0..15) is marked proven low-3-bits-zero in 16-bit mask `fxm`.
// local
fn xav_fxret_has_p(fxm: i64, r: Val) -> bool {
    if al_truthy(&(fixnump(r))) {
        ((r >= 0) && ((r < 16) && (!((fxm & xav_bitm(r)) == 0))))
    } else {
        None
    }
}

/// Set GPR `r`'s bit in `fxm`, never marking rsp (4) or rbp (5) as fixnums.
// local
fn xav_fxret_set(fxm: i64, r: Val) -> i64 {
    if (al_truthy(&(fixnump(r))) && (r >= 0) && (r < 16) && (!(r == 4)) && (!(r == 5))) {
        (fxm | xav_bitm(r))
    } else {
        fxm
    }
}

/// Step `fxm` across one non-call MIR instruction (fail closed via xav-gpr-write-superset on every unmodeled opcode).
// local
fn xav_fxret_step_noncall(ins: Vec<Val>, fxm: i64) -> i64 {
    let op = head(ins);
    let base = (fxm & ((xav_gpr_write_superset(ins) ^ 65535) & 65535));
    match op {
        1 => {
            if al_truthy(&(xav_fxret_has_p(fxm, xav_i2(ins)))) {
                xav_fxret_set(base, xav_i1(ins))
            } else {
                base
            }
        }
        4 => {
            if al_truthy(&(xav_fxret_imm8_p(xav_i2(ins)))) {
                xav_fxret_set(base, xav_i1(ins))
            } else {
                base
            }
        }
        163 => {
            let d = xav_i1(ins);
            let s = xav_i2(ins);
            if ((d == s) || (al_truthy(&(xav_fxret_has_p(fxm, d))) && al_truthy(&(xav_fxret_has_p(fxm, s))))) {
                xav_fxret_set(base, d)
            } else {
                base
            }
        }
        23 | 25 => {
            if (al_truthy(&(xav_fxret_has_p(fxm, xav_i1(ins)))) &&
                al_truthy(&(xav_fxret_has_p(fxm, xav_i2(ins))))) {
                xav_fxret_set(base, xav_i1(ins))
            } else {
                base
            }
        }
        24 | 27 => {
            let d = xav_i1(ins);
            let s = xav_i2(ins);
            if ((d == s) || (al_truthy(&(xav_fxret_has_p(fxm, d))) && al_truthy(&(xav_fxret_has_p(fxm, s))))) {
                xav_fxret_set(base, d)
            } else {
                base
            }
        }
        26 => {
            if (al_truthy(&(xav_fxret_has_p(fxm, xav_i1(ins)))) ||
                al_truthy(&(xav_fxret_has_p(fxm, xav_i2(ins))))) {
                xav_fxret_set(base, xav_i1(ins))
            } else {
                base
            }
        }
        11 | 12 | 32 | 33 => {
            if (al_truthy(&(xav_fxret_has_p(fxm, xav_i1(ins)))) && al_truthy(&(xav_fxret_imm8_p(xav_i2(ins))))) {
                xav_fxret_set(base, xav_i1(ins))
            } else {
                base
            }
        }
        31 => {
            if (al_truthy(&(xav_fxret_has_p(fxm, xav_i1(ins)))) || al_truthy(&(xav_fxret_imm8_p(xav_i2(ins))))) {
                xav_fxret_set(base, xav_i1(ins))
            } else {
                base
            }
        }
        34 => {
            let sh = xav_i2(ins);
            if (al_truthy(&(xav_fxret_has_p(fxm, xav_i1(ins)))) ||
                (al_truthy(&(fixnump(sh))) && ((sh & 63) >= 3))) {
                xav_fxret_set(base, xav_i1(ins))
            } else {
                base
            }
        }
        56 => {
            if al_truthy(&(xav_fxret_has_p(fxm, xav_i2(ins)))) {
                xav_fxret_set(base, xav_i1(ins))
            } else {
                base
            }
        }
        57 | 61 => {
            if al_truthy(&(xav_fxret_has_p(fxm, xav_i1(ins)))) {
                xav_fxret_set(base, xav_i1(ins))
            } else {
                base
            }
        }
        76 => {
            if (al_truthy(&(xav_fxret_has_p(fxm, xav_i2(ins)))) &&
                al_truthy(&(xav_fxret_has_p(fxm, xav_i3(ins))))) {
                xav_fxret_set(base, xav_i2(ins))
            } else {
                base
            }
        }
        77 => {
            if (al_truthy(&(xav_fxret_has_p(fxm, xav_i2(ins)))) || al_truthy(&(xav_fxret_imm8_p(xav_i3(ins))))) {
                xav_fxret_set(base, xav_i1(ins))
            } else {
                base
            }
        }
        14 => {
            if (al_truthy(&(xav_fxret_has_p(fxm, xav_i2(ins)))) && al_truthy(&(xav_fxret_imm8_p(xav_i3(ins))))) {
                xav_fxret_set(base, xav_i1(ins))
            } else {
                base
            }
        }
        148 => {
            let sc = xav_i4(ins);
            if (al_truthy(&(xav_fxret_has_p(fxm, xav_i2(ins)))) &&
                al_truthy(&(xav_fxret_imm8_p(xav_i5(ins)))) &&
                al_truthy(&(fixnump(sc))) &&
                ((sc >= 3) || al_truthy(&(xav_fxret_has_p(fxm, xav_i3(ins)))))) {
                xav_fxret_set(base, xav_i1(ins))
            } else {
                base
            }
        }
        _ => {
            base
        }
    }
}

/// Execute basic block `[i, e)` under candidate fixnum-return set `fxset`: `(values trap-p fxm-out deps)`.
// local
fn xav_fxret_exec_blk(i: i64, e: i64, imap: XaiInstVec, fxm: i64, fxset: XaiStrSet, deps: Vec<Val>) -> (bool, i64, Vec<Val>) {
    if (i >= e) {
        (None, fxm, deps)
    } else {
        let ins = al_at(imap, i);
        let op = head(ins);
        if (op == 9) {
            let tgt = xav_i1(ins);
            if al_truthy(&(xav_trap_label_p(tgt))) {
                (true, 0, deps)
            } else if (tgt == "rt_x64_wr_slow") {
                xav_fxret_exec_blk(al_wrap((i + 1)), e, imap, (fxm & 62463), fxset, deps)
            } else if al_truthy(&(xav_rt_fx_ret_p(tgt))) {
                xav_fxret_exec_blk(al_wrap((i + 1)), e, imap, ((fxm & 49160) | 1), fxset, deps)
            } else if (stringp(tgt) &&
                (!(al_truthy(&(xav_str_ends_with_p(tgt, "$f64"))))) &&
                (!(al_truthy(&(xav_str_starts_with_p(tgt, "rt_"))))) &&
                fxset.contains_key(xav_norm_callee_fn(tgt))) {
                let nt = xav_norm_callee_fn(tgt);
                xav_fxret_exec_blk(al_wrap((i + 1)), e, imap, ((fxm & 49160) | 1), fxset, cons(nt, deps))
            } else {
                xav_fxret_exec_blk(al_wrap((i + 1)), e, imap, (fxm & 49160), fxset, deps)
            }
        } else if (op == 59) {
            xav_fxret_exec_blk(al_wrap((i + 1)), e, imap, (fxm & 49160), fxset, deps)
        } else {
            xav_fxret_exec_blk(al_wrap((i + 1)), e, imap, xav_fxret_step_noncall(ins, fxm), fxset, deps)
        }
    }
}

/// Detect `[(25 r r2)] (13|31 r 7) [(140 cc f) (141 f)] (5|6 "e"|"ne" tgt)` at end of `[s, e)`: `(values zf-blk add-m)`.
// local
fn xav_fxret_guard_edge(imap: XaiInstVec, s: i64, e: i64, l2b: XaiStrIntMap, fall: i64, nb: i64) -> (i64, i64) {
    let i0 = al_wrap((e - 1));
    if (i0 <= s) {
        (-1, 0)
    } else {
        let last = al_at(imap, i0);
        let lop = head(last);
        if (!((lop == 5) || (lop == 6))) {
            (-1, 0)
        } else {
            let cc = xav_i1(last);
            let tgt = xav_i2(last);
            let tb = al_map_get_or(l2b, xav_lbl_key(tgt), -1);
            let zf_blk = (if (tb == fall) { -1 } else { (if (cc == "e") { tb } else { (if (cc == "ne") { (if (fall < nb) { fall } else { -1 }) } else { -1 }) }) });
            if (zf_blk < 0) {
                (-1, 0)
            } else {
                let (k, kill_m) = xav_fx_guard_pre_jcc(imap, s, i0);
                if (k < s) {
                    (-1, 0)
                } else {
                    let ins1 = al_at(imap, k);
                    let op1 = head(ins1);
                    let r = (if (((op1 == 13) || (op1 == 31)) && (xav_i2(ins1) == 7)) { xav_i1(ins1) } else { -1 });
                    if (r < 0) {
                        (-1, 0)
                    } else {
                        let m0 = xav_fxret_set(0, r);
                        let m1 = if ((k > s) &&
                                al_truthy(&({
                                    let p = al_at(imap, al_wrap((k - 1)));
                                    ((head(p) == 25) && (xav_i1(p) == r))
                                }))) {
                            xav_fxret_set(m0, xav_i2(al_at(imap, al_wrap((k - 1)))))
                        } else {
                            m0
                        };
                        (zf_blk, (m1 & ((kill_m ^ 65535) & 65535)))
                    }
                }
            }
        }
    }
}

/// Join outgoing mask `fm` into block `sb` of `inm`, enqueueing `sb` onto `wl` when its MUST-mask changes.
// local
fn xav_fxret_push(sb: i64, fm: i64, inm: Vec<Val>, wl: XaiIntList) -> (Vec<Val>, XaiIntList) {
    let old = al_at(inm, sb);
    if old.is_none() {
        (map_put(inm, sb, fm), cons(sb, wl))
    } else {
        let j = (old & fm);
        if (j == old) {
            (inm, wl)
        } else {
            (map_put(inm, sb, j), cons(sb, wl))
        }
    }
}

/// Enqueue all local jump-table successors `succs` with mask `fm`.
// local
fn xav_fxret_push_all(succs: XaiIntList, fm: i64, inm: Vec<Val>, wl: XaiIntList) -> (Vec<Val>, XaiIntList) {
    if succs.is_none() {
        (inm, wl)
    } else {
        let (inm1, wl1) = xav_fxret_push(head(succs), fm, inm, wl);
        xav_fxret_push_all(tail(succs), fm, inm1, wl1)
    }
}

/// Check whether a non-local tail transfer target `tgt` is a trap, proven fx runtime helper, or user fn in `fxset`.
// local
fn xav_fxret_tail_ok(tgt: Val, fxset: XaiStrSet, deps: Vec<Val>) -> (bool, Vec<Val>) {
    if (al_truthy(&(xav_trap_label_p(tgt))) || al_truthy(&(xav_rt_fx_ret_p(tgt)))) {
        (true, deps)
    } else if (stringp(tgt) &&
        (!(al_truthy(&(xav_str_ends_with_p(tgt, "$f64"))))) &&
        (!(al_truthy(&(xav_str_starts_with_p(tgt, "rt_"))))) &&
        fxset.contains_key(xav_norm_callee_fn(tgt))) {
        (true, cons(xav_norm_callee_fn(tgt), deps))
    } else {
        (None, deps)
    }
}

/// Bounded forward MUST-dataflow worklist proving every reachable return/tail-call of one function returns a fixnum.
// local
fn xav_fxret_wl(wl: XaiIntList, nb: i64, bmap: XaiBlkVec, imap: XaiInstVec, llist: Vec<Val>, l2b: XaiStrIntMap, fn_name: String, has_jt: bool, jmap: XaiJtblMap, fxset: XaiStrSet, inm: Vec<Val>, deps: Vec<Val>, steps: i64) -> (bool, Vec<Val>) {
    if wl.is_none() {
        (true, deps)
    } else if (steps <= 0) {
        (None, None)
    } else {
        let b = head(wl);
        let rem = tail(wl);
        let rng = al_at(bmap, b);
        let s = head(rng);
        let e = tail(rng);
        let fm0 = al_at(inm, b);
        if (s >= e) {
            if (al_wrap((b + 1)) >= nb) {
                (None, None)
            } else {
                let (inm1, wl1) = xav_fxret_push(al_wrap((b + 1)), fm0, inm, rem);
                xav_fxret_wl(wl1, nb, bmap, imap, llist, l2b, fn_name, has_jt, jmap, fxset, inm1, deps, al_wrap((steps - 1)))
            }
        } else {
            let (trap_p, fm, deps1) = xav_fxret_exec_blk(s, e, imap, fm0, fxset, deps);
            if al_truthy(&(trap_p)) {
                xav_fxret_wl(rem, nb, bmap, imap, llist, l2b, fn_name, has_jt, jmap, fxset, inm, deps1, al_wrap((steps - 1)))
            } else {
                let last = al_at(imap, al_wrap((e - 1)));
                let lop = head(last);
                if (lop == 21) {
                    if al_truthy(&(xav_fxret_has_p(fm, 0))) {
                        xav_fxret_wl(rem, nb, bmap, imap, llist, l2b, fn_name, has_jt, jmap, fxset, inm, deps1, al_wrap((steps - 1)))
                    } else {
                        (None, None)
                    }
                } else if ((lop == 7) || (lop == 8)) {
                    let tgt = xav_i1(last);
                    let tk = xav_lbl_key(tgt);
                    if l2b.contains_key(tk) {
                        let (inm1, wl1) = xav_fxret_push(l2b.get(tk), fm, inm, rem);
                        xav_fxret_wl(wl1, nb, bmap, imap, llist, l2b, fn_name, has_jt, jmap, fxset, inm1, deps1, al_wrap((steps - 1)))
                    } else {
                        let (tok, deps2) = xav_fxret_tail_ok(tgt, fxset, deps1);
                        if al_truthy(&(tok)) {
                            xav_fxret_wl(rem, nb, bmap, imap, llist, l2b, fn_name, has_jt, jmap, fxset, inm, deps2, al_wrap((steps - 1)))
                        } else {
                            (None, None)
                        }
                    }
                } else if ((lop == 5) || (lop == 6)) {
                    let tgt = xav_i2(last);
                    let tk = xav_lbl_key(tgt);
                    let fall = al_wrap((b + 1));
                    if (fall >= nb) {
                        (None, None)
                    } else {
                        let (zf_blk, add_m) = xav_fxret_guard_edge(imap, s, e, l2b, fall, nb);
                        let fm_fall = (if (fall == zf_blk) { (fm | add_m) } else { fm });
                        let (inm1, wl1) = xav_fxret_push(fall, fm_fall, inm, rem);
                        if l2b.contains_key(tk) {
                            let tb = l2b.get(tk);
                            let fm_t = (if (tb == zf_blk) { (fm | add_m) } else { fm });
                            let (inm2, wl2) = xav_fxret_push(tb, fm_t, inm1, wl1);
                            xav_fxret_wl(wl2, nb, bmap, imap, llist, l2b, fn_name, has_jt, jmap, fxset, inm2, deps1, al_wrap((steps - 1)))
                        } else {
                            let (tok, deps2) = xav_fxret_tail_ok(tgt, fxset, deps1);
                            if al_truthy(&(tok)) {
                                xav_fxret_wl(wl1, nb, bmap, imap, llist, l2b, fn_name, has_jt, jmap, fxset, inm1, deps2, al_wrap((steps - 1)))
                            } else {
                                (None, None)
                            }
                        }
                    }
                } else if (lop == 60) {
                    let (succs, is_jt, jerr, _d) = xav_amir_block_succs(b, nb, bmap, imap, llist, l2b, fn_name, has_jt, jmap);
                    if (al_truthy(&(is_jt)) && jerr.is_none()) {
                        let (inm1, wl1) = xav_fxret_push_all(succs, fm, inm, rem);
                        xav_fxret_wl(wl1, nb, bmap, imap, llist, l2b, fn_name, has_jt, jmap, fxset, inm1, deps1, al_wrap((steps - 1)))
                    } else {
                        (None, None)
                    }
                } else {
                    if (al_wrap((b + 1)) >= nb) {
                        (None, None)
                    } else {
                        let (inm1, wl1) = xav_fxret_push(al_wrap((b + 1)), fm, inm, rem);
                        xav_fxret_wl(wl1, nb, bmap, imap, llist, l2b, fn_name, has_jt, jmap, fxset, inm1, deps1, al_wrap((steps - 1)))
                    }
                }
            }
        }
    }
}

/// Seed worklist root blocks `ks` (entry block 0 and all address-taken handler blocks) with conservative mask 0.
// local
fn xav_fxret_seed_roots(ks: XaiIntList, inm: Vec<Val>) -> Vec<Val> {
    if ks.is_none() {
        inm
    } else {
        xav_fxret_seed_roots(tail(ks), map_put(inm, head(ks), 0))
    }
}

/// Verify whether one MIR function entry `fe` always returns a fixnum under `fxset`: `(values ok deps)`.
// local
fn xav_fxret_check_fn(fe: Val, icache: HashMap<Val, Val>, fxset: XaiStrSet) -> (bool, Vec<Val>) {
    let fn_name = (nth(0, fe)).to_string();
    let idx_res = (if icache.contains_key(fn_name) { icache.get(fn_name) } else { xav_index_fn(nth(4, fe)) });
    let n = nth(0, idx_res);
    let imap = nth(1, idx_res);
    let bmap = nth(2, idx_res);
    let nb = nth(3, idx_res);
    let l2b = nth(4, idx_res);
    let llist = nth(5, idx_res);
    if ((nb <= 0) || al_truthy(&(xav_str_ends_with_p(fn_name, "$f64")))) {
        (None, None)
    } else {
        let has_jt = (xav_list_len(fe) == 6);
        let jmap = if al_truthy(&(has_jt)) {
            {
                let (jok, _je, jm, _cl) = xav_amir_build_jtbl_map(nth(5, fe), l2b, fn_name, HashMap::new(), HashMap::new());
                if al_truthy(&(jok)) {
                    jm
                } else {
                    HashMap::new()
                }
            }
        } else {
            HashMap::new()
        };
        let roots = cons(0, map_keys(xav_eq_addr_blks(imap, 0, n, l2b, HashMap::new())));
        let inm = xav_fxret_seed_roots(roots, vec![None; (nb) as usize]);
        xav_fxret_wl(roots, nb, bmap, imap, llist, l2b, fn_name, has_jt, jmap, fxset, inm, None, al_wrap((1000 + al_wrap((64 * nb)))))
    }
}

/// Seed the initial greatest-fixed-point candidate set with every non-$f64 user function entry in `fents`.
// local
fn xav_fxret_init_set(fents: Vec<Val>, acc: XaiStrSet) -> XaiStrSet {
    if (!pairp(fents)) {
        acc
    } else if (!pairp(head(fents))) {
        xav_fxret_init_set(tail(fents), acc)
    } else {
        let nm = (nth(0, head(fents))).to_string();
        xav_fxret_init_set(tail(fents), if (al_truthy(&(xav_str_ends_with_p(nm, "$f64"))) ||
                al_truthy(&(xav_str_starts_with_p(nm, "rt_")))) {
            acc
        } else {
            map_put(acc, nm, true)
        })
    }
}

/// True when every callee recorded in `deps` remains in `fxset`.
// local
fn xav_fxret_deps_ok_p(deps: Vec<Val>, fxset: XaiStrSet) -> bool {
    if deps.is_none() {
        true
    } else if (!fxset.contains_key(head(deps))) {
        None
    } else {
        xav_fxret_deps_ok_p(tail(deps), fxset)
    }
}

/// One pruning pass of `fn-fx-ret`, re-checking only functions on pass 1 or whose recorded callee deps shrank.
// local
fn xav_fxret_pass(fents: Vec<Val>, icache: HashMap<Val, Val>, fxset: XaiStrSet, depm: HashMap<Val, Val>, first_p: bool, chg: bool) -> (XaiStrSet, HashMap<Val, Val>, bool) {
    if (!pairp(fents)) {
        (fxset, depm, chg)
    } else {
        let fe = head(fents);
        let nm = (if pairp(fe) { (nth(0, fe)).to_string() } else { "" });
        if ((!pairp(fe)) ||
            (!fxset.contains_key(nm)) ||
            ((!al_truthy(&(first_p))) &&
                al_truthy(&(xav_fxret_deps_ok_p(al_map_get_or(depm, nm, None), fxset))))) {
            xav_fxret_pass(tail(fents), icache, fxset, depm, first_p, chg)
        } else {
            let (ok, deps) = xav_fxret_check_fn(fe, icache, fxset);
            if al_truthy(&(ok)) {
                xav_fxret_pass(tail(fents), icache, fxset, map_put(depm, nm, deps), first_p, chg)
            } else {
                xav_fxret_pass(tail(fents), icache, map_del(fxset, nm), map_del(depm, nm), first_p, true)
            }
        }
    }
}

/// Iterate greatest-fixed-point `fn-fx-ret` pruning to convergence (fail closed to empty map if unconverged).
// local
fn xav_fxret_fix(fents: Vec<Val>, icache: HashMap<Val, Val>, fxset: XaiStrSet, depm: HashMap<Val, Val>, first_p: bool, steps: i64) -> XaiStrSet {
    if (steps <= 0) {
        HashMap::new()
    } else {
        let (fx1, dm1, chg) = xav_fxret_pass(fents, icache, fxset, depm, first_p, None);
        if al_truthy(&(chg)) {
            xav_fxret_fix(fents, icache, fx1, dm1, None, al_wrap((steps - 1)))
        } else {
            fx1
        }
    }
}

/// Compute the sound greatest-fixed-point map of user functions in `fents` proven to always return a tagged fixnum.
pub fn xav_amir_compute_fxret(fents: Vec<Val>, icache: HashMap<Val, Val>) -> XaiStrSet {
    let s0 = xav_fxret_init_set(fents, HashMap::new());
    if (s0.len() == 0) {
        s0
    } else {
        xav_fxret_fix(fents, icache, s0, HashMap::new(), true, 32)
    }
}

