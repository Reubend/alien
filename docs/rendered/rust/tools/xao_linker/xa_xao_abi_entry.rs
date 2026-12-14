// [Alien pure view (rust) | 52 fns, 0 structs | 0 effectful]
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
fn al_div(a: i64, b: i64) -> i64 { let q = a / b; if a % b != 0 && ((a < 0) != (b < 0)) { q - 1 } else { q } } // floored
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// True for an accepted legacy prefix byte (lock, rep, segment and operand size). The address-size prefix `67` is
/// rejected: no emitter uses it and it changes the length of `moffs` and ModRM forms, so accepting it could desync.
pub fn xa_xao_ae_legacy_pfx_p(b: i64) -> bool {
    (
        (b == 240) ||
        (
            (b == 242) ||
            (
                (b == 243) ||
                (
                    (b == 46) ||
                    ((b == 54) || ((b == 62) || ((b == 38) || ((b == 100) || ((b == 101) || (b == 102))))))
                )
            )
        )
    )
}

/// Byte length of the ModRM operand (ModRM, SIB and displacement) at `p` of `t` bounded by `n`, as `(vec len dlen)`
/// with the displacement length, or nil when truncated.
pub fn xa_xao_ae_modrm(tx: String, p: i64, n: i64) -> Val {
    if (p >= n) {
        None
    } else {
        let m = al_at(tx, p);
        let md = (m >> 6);
        let rm = (m & 7);
        let sib = ((!(md == 3)) && (rm == 4));
        let base = if (al_truthy(&(sib)) && (al_wrap((p + 1)) < n)) {
            (al_at(tx, al_wrap((p + 1))) & 7)
        } else {
            -1
        };
        let dl = (if (md == 3) { 0 } else { (if (md == 1) { 1 } else { (if (md == 2) { 4 } else { (if ((md == 0) && (rm == 5)) { 4 } else { (if ((md == 0) && al_truthy(&(sib)) && (base == 5)) { 4 } else { 0 }) }) }) }) });
        let ln = al_wrap((1 + al_wrap(((if al_truthy(&(sib)) { 1 } else { 0 }) + dl))));
        if ((al_truthy(&(sib)) && (al_wrap((p + 1)) >= n)) || (al_wrap((p + ln)) > n)) {
            None
        } else {
            vec![ln, dl]
        }
    }
}

/// Operand shape of one-byte opcode `b` as `(vec modrm-p imm-len)` given REX.W `w` and an operand-size prefix `o16`,
/// or nil for an opcode invalid in 64-bit mode. A negative immediate length `-k` marks `F6`/`F7`, whose `/0` and `/1`
/// (`test`) carry a `k`-byte immediate. REX.W overrides `66`, so a 16-bit immediate needs `66` without REX.W; a
/// `66`-prefixed `E8`/`E9` (a `rel16` form) is rejected outright.
pub fn xa_xao_ae_op1(b: i64, w: bool, o16: bool) -> Val {
    let iz = (if (al_truthy(&(o16)) && (!al_truthy(&(w)))) { 2 } else { 4 });
    if (b < 64) {
        let lo = (b & 7);
        if ((b == 6) ||
            (b == 7) ||
            (b == 14) ||
            (b == 22) ||
            (b == 23) ||
            (b == 30) ||
            (b == 31) ||
            (b == 39) ||
            (b == 47) ||
            (b == 55) ||
            (b == 63) ||
            (b == 15)) {
            None
        } else if (lo < 4) {
            vec![true, 0]
        } else if (lo == 4) {
            vec![None, 1]
        } else if (lo == 5) {
            vec![None, iz]
        } else {
            None
        }
    } else if (b < 80) {
        None
    } else if (b < 96) {
        vec![None, 0]
    } else if (b == 99) {
        vec![true, 0]
    } else if (b == 104) {
        vec![None, iz]
    } else if (b == 105) {
        vec![true, iz]
    } else if (b == 106) {
        vec![None, 1]
    } else if (b == 107) {
        vec![true, 1]
    } else if ((b >= 108) && (b <= 111)) {
        vec![None, 0]
    } else if ((b >= 112) && (b <= 127)) {
        vec![None, 1]
    } else if ((b == 128) || (b == 131)) {
        vec![true, 1]
    } else if (b == 129) {
        vec![true, iz]
    } else if ((b >= 132) && (b <= 143)) {
        vec![true, 0]
    } else if ((b >= 144) && (b <= 153)) {
        vec![None, 0]
    } else if ((b >= 155) && (b <= 159)) {
        vec![None, 0]
    } else if ((b >= 160) && (b <= 163)) {
        vec![None, 8]
    } else if ((b >= 164) && (b <= 167)) {
        vec![None, 0]
    } else if (b == 168) {
        vec![None, 1]
    } else if (b == 169) {
        vec![None, iz]
    } else if ((b >= 170) && (b <= 175)) {
        vec![None, 0]
    } else if ((b >= 176) && (b <= 183)) {
        vec![None, 1]
    } else if ((b >= 184) && (b <= 191)) {
        vec![None, (if al_truthy(&(w)) { 8 } else { iz })]
    } else if ((b == 192) || (b == 193) || (b == 198)) {
        vec![true, 1]
    } else if (b == 194) {
        vec![None, 2]
    } else if (b == 195) {
        vec![None, 0]
    } else if (b == 199) {
        vec![true, iz]
    } else if (b == 200) {
        vec![None, 3]
    } else if ((b == 201) || (b == 203) || (b == 204) || (b == 207)) {
        vec![None, 0]
    } else if (b == 202) {
        vec![None, 2]
    } else if (b == 205) {
        vec![None, 1]
    } else if ((b >= 208) && (b <= 211)) {
        vec![true, 0]
    } else if (b == 215) {
        vec![None, 0]
    } else if ((b >= 216) && (b <= 223)) {
        vec![true, 0]
    } else if ((b >= 224) && (b <= 231)) {
        vec![None, 1]
    } else if ((b == 232) || (b == 233)) {
        if al_truthy(&(o16)) {
            None
        } else {
            vec![None, 4]
        }
    } else if (b == 235) {
        vec![None, 1]
    } else if ((b >= 236) && (b <= 239)) {
        vec![None, 0]
    } else if ((b == 241) || (b == 244) || (b == 245)) {
        vec![None, 0]
    } else if (b == 246) {
        vec![true, -1]
    } else if (b == 247) {
        vec![true, al_wrap((0 - iz))]
    } else if ((b >= 248) && (b <= 253)) {
        vec![None, 0]
    } else if ((b == 254) || (b == 255)) {
        vec![true, 0]
    } else {
        None
    }
}

/// Operand shape of two-byte opcode `0F b` (as xa-xao-ae-op1; 0F 38 / 0F 3A are handled by the caller), or nil for
/// an opcode outside the accepted set (system, invalid or unused encodings) or a `66`-prefixed `jcc rel16`.
pub fn xa_xao_ae_op2(b: i64, o16: bool) -> Val {
    if (al_truthy(&(o16)) && (b >= 128) && (b <= 143)) {
        None
    } else if ((b == 5) || (b == 11) || (b == 49) || (b == 162) || (b == 119)) {
        vec![None, 0]
    } else if (b == 1) {
        vec![true, 0]
    } else if (b == 13) {
        vec![true, 0]
    } else if ((b >= 16) && (b <= 31)) {
        vec![true, 0]
    } else if ((b >= 40) && (b <= 47)) {
        vec![true, 0]
    } else if ((b >= 64) && (b <= 79)) {
        vec![true, 0]
    } else if ((b >= 80) && (b <= 111)) {
        vec![true, 0]
    } else if ((b >= 112) && (b <= 115)) {
        vec![true, 1]
    } else if ((b >= 116) && (b <= 118)) {
        vec![true, 0]
    } else if ((b >= 124) && (b <= 127)) {
        vec![true, 0]
    } else if ((b >= 128) && (b <= 143)) {
        vec![None, 4]
    } else if ((b >= 144) && (b <= 159)) {
        vec![true, 0]
    } else if ((b == 163) || (b == 165) || (b == 171) || (b == 173) || (b == 174) || (b == 175)) {
        vec![true, 0]
    } else if ((b == 164) || (b == 172) || (b == 186) || (b == 194) || (b == 196) || (b == 197) || (b == 198)) {
        vec![true, 1]
    } else if ((b == 176) || (b == 177) || (b == 179) || (b == 182) || (b == 183) || (b == 184)) {
        vec![true, 0]
    } else if ((b >= 187) && (b <= 193)) {
        vec![true, 0]
    } else if ((b == 195) || (b == 199)) {
        vec![true, 0]
    } else if ((b >= 200) && (b <= 207)) {
        vec![None, 0]
    } else if ((b >= 208) && (b <= 254)) {
        vec![true, 0]
    } else {
        None
    }
}

/// Decoded instruction (see the section comment) from the operand shape `sh` of the opcode whose last byte sits at
/// `q - 1` (`op` its class), the instruction starting at `s`; nil when truncated, past 15 bytes, or invalid (`FF /7`,
/// `FE /2..7`, `8F /1..7`, `C6`/`C7` with a nonzero reg).
pub fn xa_xao_ae_finish(tx: String, s: i64, q: i64, n: i64, sh: Val, op: i64) -> Val {
    if sh.is_none() {
        None
    } else {
        let mr = (if al_truthy(&(al_at(sh, 0))) { xa_xao_ae_modrm(tx, q, n) } else { None });
        let reg = (if (al_truthy(&(al_at(sh, 0))) && (q < n)) { ((al_at(tx, q) >> 3) & 7) } else { 0 });
        let bad = al_or(
            (if al_truthy(&(al_at(sh, 0))) { mr.is_none() } else { None }),
            || (
                ((op == 255) && (reg == 7)) ||
                (
                    ((op == 254) && (reg > 1)) ||
                    (((op == 143) && (reg > 0)) || (((op == 198) || (op == 199)) && (reg > 0)))
                )
            )
        );
        let ml = (if mr.is_none() { 0 } else { al_at(mr, 0) });
        let il0 = al_at(sh, 1);
        let il = (if (il0 < 0) { (if (reg <= 1) { al_wrap((0 - il0)) } else { 0 }) } else { il0 });
        let e = al_wrap((q + al_wrap((ml + il))));
        if (al_truthy(&(bad)) || (e > n) || (al_wrap((e - s)) > 15)) {
            None
        } else {
            vec![
                s,
                al_wrap((e - s)),
                if (mr.is_none() || (al_at(mr, 1) == 0)) {
                    -1
                } else {
                    al_wrap((al_wrap((q + ml)) - al_at(mr, 1)))
                },
                (if mr.is_none() { 0 } else { al_at(mr, 1) }),
                (if (il == 0) { -1 } else { al_wrap((q + ml)) }),
                il,
                op
            ]
        }
    }
}

/// Decoded VEX instruction at `s` whose VEX prefix byte (`C4` or `C5`) sits at `p`, or nil.
pub fn xa_xao_ae_vex(tx: String, s: i64, p: i64, n: i64) -> Val {
    let c4 = (al_at(tx, p) == 196);
    let mp = (if (!al_truthy(&(c4))) { 1 } else { (if (al_wrap((p + 1)) < n) { (al_at(tx, al_wrap((p + 1))) & 31) } else { -1 }) });
    let o = al_wrap((p + (if al_truthy(&(c4)) { 3 } else { 2 })));
    if ((mp < 1) || (mp > 3) || (o >= n)) {
        None
    } else {
        let b = al_at(tx, o);
        let nomr = ((mp == 1) && (b == 119));
        let imm = (
            (mp == 3) ||
            (
                (mp == 1) &&
                (((b >= 112) && (b <= 115)) || ((b == 194) || ((b == 196) || ((b == 197) || (b == 198)))))
            )
        );
        xa_xao_ae_finish(tx, s, al_wrap((o + 1)), n, vec![(!al_truthy(&(nomr))), (if al_truthy(&(imm)) { 1 } else { 0 })], al_wrap((512 + b)))
    }
}

/// Decoded EVEX (AVX-512) instruction at `s` whose `62` prefix byte sits at `p`: three payload bytes, an opcode in map
/// 1, 2 or 3 (`0F`, `0F38`, `0F3A`), a ModRM operand (a compressed `disp8*N` is still one byte), and an `imm8` for map 3
/// and the immediate forms of map 1 (map 2 has none); nil otherwise, so the unused `MAP5`/`MAP6` fail closed.
pub fn xa_xao_ae_evex(tx: String, s: i64, p: i64, n: i64) -> Val {
    if (al_wrap((p + 4)) >= n) {
        None
    } else {
        let p0 = al_at(tx, al_wrap((p + 1)));
        let p1 = al_at(tx, al_wrap((p + 2)));
        let mp = (p0 & 7);
        let b = al_at(tx, al_wrap((p + 4)));
        let imm = (
            (mp == 3) ||
            (
                (mp == 1) &&
                (((b >= 112) && (b <= 115)) || ((b == 194) || ((b == 196) || ((b == 197) || (b == 198)))))
            )
        );
        if ((!((p0 & 12) == 0)) || ((p1 & 4) == 0) || (!((mp == 1) || (mp == 2) || (mp == 3)))) {
            None
        } else {
            xa_xao_ae_finish(tx, s, al_wrap((p + 5)), n, vec![true, (if al_truthy(&(imm)) { 1 } else { 0 })], al_wrap((1280 + b)))
        }
    }
}

/// Decoded instruction at offset `s` of text `t` (length `n`), or nil for an unknown, invalid or truncated encoding.
pub fn xa_xao_ae_decode(tx: String, s: i64, n: i64) -> Val {
    xa_xao_ae_decode_pfx(tx, s, s, n, None, None, 0)
}

/// Prefix scan of xa-xao-ae-decode at `p` (`o16` operand-size prefix seen, `rex` the REX byte or nil, `k` prefixes).
pub fn xa_xao_ae_decode_pfx(tx: String, s: i64, p: i64, n: i64, o16: bool, rex: Val, k: i64) -> Val {
    if ((p >= n) || (k > 14)) {
        None
    } else {
        let b = al_at(tx, p);
        if (rex.is_none() && al_truthy(&(xa_xao_ae_legacy_pfx_p(b)))) {
            xa_xao_ae_decode_pfx(tx, s, al_wrap((p + 1)), n, (if al_truthy(&(o16)) { o16 } else { (b == 102) }), None, al_wrap((k + 1)))
        } else if (rex.is_none() && (b >= 64) && (b <= 79)) {
            xa_xao_ae_decode_pfx(tx, s, al_wrap((p + 1)), n, o16, b, al_wrap((k + 1)))
        } else if ((b == 196) || (b == 197)) {
            if ((!rex.is_none()) || (k > 0)) {
                None
            } else {
                xa_xao_ae_vex(tx, s, p, n)
            }
        } else if (b == 98) {
            if ((!rex.is_none()) || (k > 0)) {
                None
            } else {
                xa_xao_ae_evex(tx, s, p, n)
            }
        } else if (b == 15) {
            xa_xao_ae_decode_0f(tx, s, al_wrap((p + 1)), n, o16)
        } else {
            xa_xao_ae_finish(tx, s, al_wrap((p + 1)), n, xa_xao_ae_op1(b, ((!rex.is_none()) && ((rex & 8) == 8)), o16), b)
        }
    }
}

/// Two- and three-byte (`0F 38`, `0F 3A`) opcodes whose `0F` escape ends at `p` (`o16`: a `66` prefix was seen).
pub fn xa_xao_ae_decode_0f(tx: String, s: i64, p: i64, n: i64, o16: bool) -> Val {
    if (p >= n) {
        None
    } else {
        let b = al_at(tx, p);
        if (b == 56) {
            if (al_wrap((p + 1)) >= n) {
                None
            } else {
                xa_xao_ae_finish(tx, s, al_wrap((p + 2)), n, vec![true, 0], al_wrap((768 + al_at(tx, al_wrap((p + 1))))))
            }
        } else if (b == 58) {
            if (al_wrap((p + 1)) >= n) {
                None
            } else {
                xa_xao_ae_finish(tx, s, al_wrap((p + 2)), n, vec![true, 1], al_wrap((1024 + al_at(tx, al_wrap((p + 1))))))
            }
        } else {
            xa_xao_ae_finish(tx, s, al_wrap((p + 1)), n, xa_xao_ae_op2(b, o16), al_wrap((256 + b)))
        }
    }
}

/// Linear decode of `t` from offset `s` to exactly `n`: `(vec insts nil)` with the instructions in order (a vector), or
/// `(vec nil off)` with the offset of the first byte no valid instruction covers.
pub fn xa_xao_ae_decode_all(tx: String, s: i64, n: i64, acc: Vec<Val>) -> Vec<Val> {
    if (s >= n) {
        vec![apply(vec, reverse(acc)), None]
    } else {
        let ins = xa_xao_ae_decode(tx, s, n);
        if ins.is_none() {
            vec![None, s]
        } else {
            xa_xao_ae_decode_all(tx, al_wrap((s + al_at(ins, 1))), n, cons(ins, acc))
        }
    }
}

/// Index of the decoded instruction (of `iv`, sorted by start) containing byte offset `off`, else -1.
pub fn xa_xao_ae_find(iv: Vec<Val>, off: i64, lo: i64, hi: i64) -> i64 {
    if (lo > hi) {
        -1
    } else {
        let mid = al_wrap(al_div(al_wrap((lo + hi)), 2));
        let ins = al_at(iv, mid);
        let s = al_at(ins, 0);
        if (off < s) {
            xa_xao_ae_find(iv, off, lo, al_wrap((mid - 1)))
        } else if (off >= al_wrap((s + al_at(ins, 1)))) {
            xa_xao_ae_find(iv, off, al_wrap((mid + 1)), hi)
        } else {
            mid
        }
    }
}

/// True when `off` is the start of a decoded instruction of `iv`.
pub fn xa_xao_ae_boundary_p(iv: Vec<Val>, off: i64) -> bool {
    let k = xa_xao_ae_find(iv, off, 0, al_wrap((iv.len() - 1)));
    ((k >= 0) && (al_at(al_at(iv, k), 0) == off))
}

/// True when the 4-byte field at `off` is exactly the displacement or the 32-bit immediate of one decoded instruction.
pub fn xa_xao_ae_field_ok_p(iv: Vec<Val>, off: i64) -> bool {
    let k = xa_xao_ae_find(iv, off, 0, al_wrap((iv.len() - 1)));
    if (k >= 0) {
        {
            let ins = al_at(iv, k);
            (
                ((al_at(ins, 2) == off) && (al_at(ins, 3) == 4)) ||
                ((al_at(ins, 4) == off) && (al_at(ins, 5) == 4))
            )
        }
    } else {
        None
    }
}

/// True when the field at `off` is the `rel32` of a 5-byte unprefixed `E8` / `E9` that starts at `off - 1`.
pub fn xa_xao_ae_direct_p(iv: Vec<Val>, off: i64) -> bool {
    let k = xa_xao_ae_find(iv, off, 0, al_wrap((iv.len() - 1)));
    if (k >= 0) {
        {
            let ins = al_at(iv, k);
            (
                (al_at(ins, 0) == al_wrap((off - 1))) &&
                ((al_at(ins, 1) == 5) && ((al_at(ins, 6) == 232) || (al_at(ins, 6) == 233)))
            )
        }
    } else {
        None
    }
}

/// Index of `sym` in the packed external symbol table `bin` (`[u32 slen, bytes]*`) from position `pos`, else -1.
pub fn xa_xao_ae_sym_idx(bin: String, pos: i64, n: i64, k: i64, sym_2: String) -> i64 {
    if (pos >= n) {
        -1
    } else {
        let (s, npos) = xal_read_str_at(bin, pos);
        if (s == sym_2) {
            k
        } else {
            xa_xao_ae_sym_idx(bin, npos, n, al_wrap((k + 1)), sym_2)
        }
    }
}

/// Offsets (raw packed offset words) of the `[u32 off, u32 target]` relocations of `rbin` (from `pos`) whose target
/// code is the external symbol index `k`.
pub fn xa_xao_ae_rels_to(rbin: String, pos: i64, k: i64, acc: Vec<Val>) -> Vec<Val> {
    if (al_wrap((pos + 8)) > rbin.len()) {
        reverse(acc)
    } else {
        xa_xao_ae_rels_to(rbin, al_wrap((pos + 8)), k, if (bytes_u32_at(rbin, al_wrap((pos + 4))) == k) {
            cons(bytes_u32_at(rbin, pos), acc)
        } else {
            acc
        })
    }
}

/// Every relocation field offset of the packed text relocation table `rbin` (x86-64: raw offsets).
pub fn xa_xao_ae_all_offs(rbin: String, pos: i64, acc: Vec<Val>) -> Vec<Val> {
    if (al_wrap((pos + 8)) > rbin.len()) {
        reverse(acc)
    } else {
        xa_xao_ae_all_offs(rbin, al_wrap((pos + 8)), cons(bytes_u32_at(rbin, pos), acc))
    }
}

/// Local `.text` targets (`bit31` set, section 0) of the relocations of `rbin` (text or cdata), as offsets.
pub fn xa_xao_ae_local_text_tgts(rbin: String, pos: i64, acc: Vec<Val>) -> Vec<Val> {
    if (al_wrap((pos + 8)) > rbin.len()) {
        acc
    } else {
        let tc = bytes_u32_at(rbin, al_wrap((pos + 4)));
        xa_xao_ae_local_text_tgts(rbin, al_wrap((pos + 8)), if ((((tc >> 31) & 1) == 1) && (((tc >> 29) & 3) == 0)) {
            cons((tc & 536870911), acc)
        } else {
            acc
        })
    }
}

/// Offsets of the global definitions of the packed table `bin` (`[u32 off, u32 slen, sym]*`), returning `(vec ok offs)`
/// and failing closed (`ok = nil`) on truncated headers or overflowing `slen` instead of silently dropping entries.
pub fn xa_xao_ae_def_offs(bin: String, pos: i64, acc: Vec<Val>) -> Vec<Val> {
    let n = bin.len();
    if (pos == n) {
        vec![true, acc]
    } else if (al_wrap((pos + 8)) > n) {
        vec![None, None]
    } else {
        let slen = bytes_u32_at(bin, al_wrap((pos + 4)));
        if ((slen < 0) || (slen > al_wrap((n - al_wrap((pos + 8)))))) {
            vec![None, None]
        } else {
            xa_xao_ae_def_offs(bin, al_wrap((al_wrap((pos + 8)) + slen)), cons(bytes_u32_at(bin, pos), acc))
        }
    }
}

/// First offset of `offs` that is not a decoded instruction boundary of `iv`, else -1.
pub fn xa_xao_ae_off_not_boundary(iv: Vec<Val>, offs: Vec<Val>) -> i64 {
    if offs.is_none() {
        -1
    } else if al_truthy(&(xa_xao_ae_boundary_p(iv, head(offs)))) {
        xa_xao_ae_off_not_boundary(iv, tail(offs))
    } else {
        head(offs)
    }
}

/// First relocation field offset of `offs` not lying on a decoded displacement or 32-bit immediate, else -1.
pub fn xa_xao_ae_field_bad(iv: Vec<Val>, offs: Vec<Val>) -> i64 {
    if offs.is_none() {
        -1
    } else if al_truthy(&(xa_xao_ae_field_ok_p(iv, head(offs)))) {
        xa_xao_ae_field_bad(iv, tail(offs))
    } else {
        head(offs)
    }
}

/// Diagnostic (or nil) of the x86-64 text layout of object `obj` (steps 1 to 3 of Section 7.4): one uninterrupted
/// linear decode of `[0, |text|)`, every text definition and local text target on a decoded boundary, and every
/// `text-rel32` field wholly inside one instruction's displacement or immediate. Also returns the decode: `(vec err iv)`.
pub fn xa_xao_ae_x64_layout(obj: Vec<Val>) -> Vec<Val> {
    let tx = al_at(obj, 3);
    let d = xa_xao_ae_decode_all(tx, 0, tx.len(), None);
    let oid = (al_at(obj, 0)).to_string();
    if (al_at(d, 0)).is_none() {
        vec![
            concat("Link error: ", concat(oid, concat(": .text does not decode as one linear instruction chain at offset ", (al_at(d, 1)).to_string()))),
            None
        ]
    } else {
        let iv = al_at(d, 0);
        let dr = xa_xao_ae_def_offs(al_at(obj, 7), 0, xa_xao_ae_local_text_tgts(al_at(obj, 11), 0, xa_xao_ae_local_text_tgts(al_at(obj, 12), 0, None)));
        let defs_ok = al_at(dr, 0);
        let nb = (if al_truthy(&(defs_ok)) { xa_xao_ae_off_not_boundary(iv, al_at(dr, 1)) } else { -1 });
        let fb = if (al_truthy(&(defs_ok)) && (nb < 0)) {
            xa_xao_ae_field_bad(iv, xa_xao_ae_all_offs(al_at(obj, 11), 0, None))
        } else {
            -1
        };
        if (!al_truthy(&(defs_ok))) {
            vec![concat("Link error: ", concat(oid, ": malformed or truncated text_defs table")), iv]
        } else if (nb >= 0) {
            vec![
                concat("Link error: ", concat(oid, concat(": text definition at ", concat(nb.to_string(), " is not on a decoded instruction boundary")))),
                iv
            ]
        } else if (fb >= 0) {
            vec![
                concat("Link error: ", concat(oid, concat(": text relocation at ", concat(fb.to_string(), " splits a decoded instruction")))),
                iv
            ]
        } else {
            vec![None, iv]
        }
    }
}

/// Diagnostic (or nil) for the relocation fields `offs` of `obj` against a worker alias on x86-64 (step 4).
pub fn xa_xao_ae_x64_direct(iv: Vec<Val>, offs: Vec<Val>, oid: String, sym_2: String) -> Val {
    if offs.is_none() {
        None
    } else if al_truthy(&(xa_xao_ae_direct_p(iv, head(offs)))) {
        xa_xao_ae_x64_direct(iv, tail(offs), oid, sym_2)
    } else {
        concat("Link error: relocation against guard-eliding worker alias ", concat(sym_2, concat(" in ", concat(oid, concat(" at ", concat(head(offs).to_string(), " is not the rel32 of a direct call or jump"))))))
    }
}

/// Diagnostic (or nil) for the packed AArch64 relocations `raws` of `obj` against a worker alias: kind `CALL26` (0) on
/// a `bl` word or `JUMP26` (1) on a `b` word, 4-aligned and inside `.text`; `ADR21`, `ABS64` and mismatches fail.
pub fn xa_xao_ae_a64_direct(tx: String, raws: Vec<Val>, oid: String, sym_2: String) -> Val {
    if raws.is_none() {
        None
    } else {
        let raw = head(raws);
        let kind = (raw >> 29);
        let off = (raw & 536870911);
        let w = if (((off & 3) == 0) && (al_wrap((off + 4)) <= tx.len())) {
            bytes_u32_at(tx, off)
        } else {
            -1
        };
        let top = (if (w < 0) { -1 } else { (w & 4227858432) });
        let ok = (((kind == 0) && (top == 2483027968)) || ((kind == 1) && (top == 335544320)));
        if al_truthy(&(ok)) {
            xa_xao_ae_a64_direct(tx, tail(raws), oid, sym_2)
        } else {
            concat("Link error: AArch64 relocation against guard-eliding worker alias ", concat(sym_2, concat(" in ", concat(oid, " is not a CALL26 bl or JUMP26 b"))))
        }
    }
}

/// Emitter descriptor (`abi-desc`) the provider object `prov` carries for worker alias `sym`, or nil. The object
/// format has no descriptor slot before W13-Z (B's `xa-air-dual-abi-desc` emits none), so every lookup fails closed.
pub fn xa_xao_ae_provider_desc(prov: Vec<Val>, sym_2: String) -> Val {
    None
}

/// Cached x86-64 layout lookup for object `obj` (index `oi`), decoding `.text` at most once per object index.
pub fn xa_xao_ae_x64_layout_cached(oi: i64, obj: Vec<Val>, lcache: HashMap<i64, Vec<Val>>) -> (Vec<Val>, HashMap<i64, Vec<Val>>) {
    if lcache.contains_key(oi) {
        (lcache.get(oi), lcache)
    } else {
        let lay = xa_xao_ae_x64_layout(obj);
        (lay, map_put(lcache, oi, lay))
    }
}

/// Memoized diagnostic (or nil) plus updated layout cache for relocations against worker alias `sym` in `obj` (`oi`).
pub fn xa_xao_ae_rel_diag_cached(sym_2: String, oi: i64, obj: Vec<Val>, ctx: Vec<Val>, lcache: HashMap<i64, Vec<Val>>) -> (Val, HashMap<i64, Vec<Val>>) {
    let k = xa_xao_ae_sym_idx(al_at(obj, 13), 0, (al_at(obj, 13)).len(), 0, sym_2);
    let trels = (if (k < 0) { None } else { xa_xao_ae_rels_to(al_at(obj, 11), 0, k, None) });
    let crels = (if (k < 0) { None } else { xa_xao_ae_rels_to(al_at(obj, 12), 0, k, None) });
    let owner = (al_at(ctx, 2)).get(sym_2);
    let oid = (al_at(obj, 0)).to_string();
    let is_a64 = al_at(ctx, 1);
    if pairp(crels) {
        (concat("Link error: data relocation against guard-eliding worker alias ", concat(sym_2, concat(" in ", oid))), lcache)
    } else if owner.is_none() {
        (concat("Link error: guard-eliding worker alias ", concat(sym_2, " has no defining object")), lcache)
    } else if (owner == oi) {
        (concat("Link error: object ", concat(oid, concat(" references its own worker alias ", sym_2))), lcache)
    } else if al_truthy(&(is_a64)) {
        let derr = xa_xao_ae_a64_direct(al_at(obj, 3), trels, oid, sym_2);
        if al_truthy(&(derr)) {
            (derr, lcache)
        } else {
            xa_xao_ae_provider_diag_cached(sym_2, owner, ctx, lcache)
        }
    } else {
        let (lay, lc1) = xa_xao_ae_x64_layout_cached(oi, obj, lcache);
        let derr = al_or(al_at(lay, 0), || xa_xao_ae_x64_direct(al_at(lay, 1), trels, oid, sym_2));
        if al_truthy(&(derr)) {
            (derr, lc1)
        } else {
            xa_xao_ae_provider_diag_cached(sym_2, owner, ctx, lc1)
        }
    }
}

/// Memoized diagnostic (or nil) plus updated layout cache for the provider object `owner` of worker alias `sym`.
pub fn xa_xao_ae_provider_diag_cached(sym_2: String, owner: i64, ctx: Vec<Val>, lcache: HashMap<i64, Vec<Val>>) -> (Val, HashMap<i64, Vec<Val>>) {
    let prov = xa_xao_ae_obj_at(al_at(ctx, 0), owner);
    if prov.is_none() {
        (concat("Link error: provider of guard-eliding worker alias ", concat(sym_2, " is not linked")), lcache)
    } else if (!(al_truthy(&(al_at(ctx, 1))))) {
        let (lay, lc1) = xa_xao_ae_x64_layout_cached(owner, prov, lcache);
        if stringp(al_at(lay, 0)) {
            (al_at(lay, 0), lc1)
        } else if (xa_xao_ae_provider_desc(prov, sym_2)).is_none() {
            (concat("Link error: stale abi-entry for ", concat(sym_2, concat("; rebuild ", concat((al_at(prov, 0)).to_string(), " importers (provider has no abi-desc)")))), lc1)
        } else {
            (None, lc1)
        }
    } else if (xa_xao_ae_provider_desc(prov, sym_2)).is_none() {
        (concat("Link error: stale abi-entry for ", concat(sym_2, concat("; rebuild ", concat((al_at(prov, 0)).to_string(), " importers (provider has no abi-desc)")))), lcache)
    } else {
        (None, lcache)
    }
}

/// Linked object with index `oi` among `iobjs`, else nil.
pub fn xa_xao_ae_obj_at(iobjs: Vec<XalIdxobjpair>, oi: i64) -> Val {
    if iobjs.is_none() {
        None
    } else if (head(head(iobjs)) == oi) {
        tail(head(iobjs))
    } else {
        xa_xao_ae_obj_at(tail(iobjs), oi)
    }
}

/// True when every `M` line of the XIF1 interface `text` from position `pos` that holds an `abi-entry` form (head in
/// any case, any spacing) is exactly one well-formed current record (xa-xao-abi-entry-form-ok-p); other lines are left
/// to the interface parser.
pub fn xa_xao_abi_entry_check_at(text: String, pos: i64) -> bool {
    if (pos >= text.len()) {
        true
    } else {
        let le0 = string_find(text, "\n", pos);
        let le = (if (le0 < 0) { text.len() } else { le0 });
        if al_truthy(&(xa_xao_ae_line_ok_p(text, pos, le))) {
            xa_xao_abi_entry_check_at(text, al_wrap((le + 1)))
        } else {
            None
        }
    }
}

/// True unless line `[s, e)` of an interface is an `M` line naming an `abi-entry` that is not one valid record.
pub fn xa_xao_ae_line_ok_p(text: String, s: i64, e: i64) -> bool {
    let m_p = (if (al_wrap((e - s)) > 2) { string_eq_at(text, s, "M ") } else { None });
    let body = (if al_truthy(&(m_p)) { xal_xif_unesc_line(text, al_wrap((s + 2)), e) } else { None });
    let r = (if stringp(body) { try_parse_lisp(body) } else { None });
    let fs = (if (vecp(r) && al_eq(al_at(r, 0), sym("ok"))) { al_at(r, 1) } else { None });
    if (!al_truthy(&(xa_xao_ae_any_entry_p(fs)))) {
        true
    } else if pairp(tail(fs)) {
        None
    } else {
        xa_xao_abi_entry_form_ok_p(head(fs))
    }
}

/// True when a form of `fs` is a list whose head symbol is `abi-entry` in any case.
pub fn xa_xao_ae_any_entry_p(fs: Val) -> bool {
    if (!pairp(fs)) {
        None
    } else if (pairp(head(fs)) &&
        symbolp(head(head(fs))) &&
        (string_downcase(head(head(fs)).to_string()) == "abi-entry")) {
        true
    } else {
        xa_xao_ae_any_entry_p(tail(fs))
    }
}

/// Field `(k ...)` (head compared in lower case) of the record field list `fs`, else nil.
pub fn xa_xao_ae_field(fs: Val, k: String) -> Val {
    if (!pairp(fs)) {
        None
    } else if (pairp(head(fs)) &&
        symbolp(head(head(fs))) &&
        (string_downcase(head(head(fs)).to_string()) == k)) {
        head(fs)
    } else {
        xa_xao_ae_field(tail(fs), k)
    }
}

/// True when every field of `fs` is a proper list with one of the nine record heads and no head repeats.
pub fn xa_xao_ae_fields_ok_p(fs: Val, seen: Val) -> bool {
    if fs.is_none() {
        (seen.len() == 9)
    } else if (!(pairp(fs) &&
        pairp(head(fs)) &&
        al_truthy(&(xal_xif_proper_list_p(head(fs)))) &&
        symbolp(head(head(fs))))) {
        None
    } else {
        let h = string_downcase(head(head(fs)).to_string());
        if (!seen.contains_key(h)) {
            if ((h == "abi") ||
                    (h == "provider") ||
                    (h == "target") ||
                    (h == "opts") ||
                    (h == "obj") ||
                    (h == "worker-kind") ||
                    (h == "params") ||
                    (h == "rets") ||
                    (h == "dropped-guards")) {
                xa_xao_ae_fields_ok_p(tail(fs), map_put(seen, h, true))
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// True when field `f` is `(k "<non-empty string>")`.
pub fn xa_xao_ae_str1_p(f: Val) -> bool {
    (
        pairp(f) &&
        (pairp(tail(f)) && (tail(tail(f)).is_none() && (stringp(nth(1, f)) && ((nth(1, f)).len() > 0))))
    )
}

/// True when every element of `xs` is a rep symbol `val`, `i64` or `f64`.
pub fn xa_xao_ae_reps_p(xs: Val) -> bool {
    if xs.is_none() {
        true
    } else if (!(pairp(xs) && symbolp(head(xs)))) {
        None
    } else if al_truthy(&({
        let r = head(xs).to_string();
        ((r == "val") || ((r == "i64") || (r == "f64")))
    })) {
        xa_xao_ae_reps_p(tail(xs))
    } else {
        None
    }
}

/// True when every element of `xs` is a dropped guard `(I FACT)` with a fixnum `I >= 0`.
pub fn xa_xao_ae_guards_p(xs: Val) -> bool {
    if xs.is_none() {
        true
    } else if (!(pairp(xs) && pairp(head(xs)) && pairp(tail(head(xs))) && tail(tail(head(xs))).is_none())) {
        None
    } else if (numberp(head(head(xs))) && (!f64p(head(head(xs)))) && (head(head(xs)) >= 0)) {
        xa_xao_ae_guards_p(tail(xs))
    } else {
        None
    }
}

/// True when `s` is 64 lowercase hex digits.
pub fn xa_xao_ae_hex64_p(s: Val) -> bool {
    if stringp(s) {
        (if (s.len() == 64) { xa_xao_ae_hex_from_p(s, 0) } else { None })
    } else {
        None
    }
}

/// True when bytes `i..` of `s` are lowercase hex digits.
pub fn xa_xao_ae_hex_from_p(s: String, i: i64) -> bool {
    if (i >= s.len()) {
        true
    } else if al_truthy(&({
        let c = al_at(s, i);
        (((c >= 48) && (c <= 57)) || ((c >= 97) && (c <= 102)))
    })) {
        xa_xao_ae_hex_from_p(s, al_wrap((i + 1)))
    } else {
        None
    }
}

/// Lowercase hex text of bytes `[i, n)` of the byte string `b`.
pub fn xa_xao_ae_hex(b: String, i: i64, n: i64, acc: Vec<Val>) -> String {
    if (i >= n) {
        bytes_concat(reverse(acc))
    } else {
        xa_xao_ae_hex(b, al_wrap((i + 1)), n, cons(
            (&"0123456789abcdef"[(al_at(b, i) & 15)..al_wrap(((al_at(b, i) & 15) + 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
            cons(
                (&"0123456789abcdef"[(al_at(b, i) >> 4)..al_wrap(((al_at(b, i) >> 4) + 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
                acc
            )
        ))
    }
}

/// Record fields `fs` without the `obj` field, in order.
pub fn xa_xao_ae_no_obj(fs: Val, acc: Vec<Val>) -> Vec<Val> {
    if fs.is_none() {
        reverse(acc)
    } else if (pairp(head(fs)) && (string_downcase(head(head(fs)).to_string()) == "obj")) {
        xa_xao_ae_no_obj(tail(fs), acc)
    } else {
        xa_xao_ae_no_obj(tail(fs), cons(head(fs), acc))
    }
}

/// Alias `__air_w_<h16>_<name>` recomputed from record `f` with the builtin `sha256` over the same canonical text the
/// compiler hashes (xa-xif-abi-entry-h16: the record without its worker symbol and `obj`, provider identity included).
pub fn xa_xao_ae_alias(f: Val) -> String {
    let d = sha256(format_sexp(cons(sym("abi-entry"), cons(nth(1, f), xa_xao_ae_no_obj(tail(tail(tail(f))), None)))));
    concat("__air_w_", concat(xa_xao_ae_hex(d, 0, 8, None), concat("_", nth(1, f))))
}

/// Count `(ngpr . nfp)` representations in rep list `rs`.
// local
fn xa_xao_ae_cnt_reps(rs: Val, ng: i64, nf: i64) -> XalIntpair {
    if rs.is_none() {
        cons(ng, nf)
    } else if (head(rs).to_string() == "f64") {
        xa_xao_ae_cnt_reps(tail(rs), ng, al_wrap((nf + 1)))
    } else {
        xa_xao_ae_cnt_reps(tail(rs), al_wrap((ng + 1)), nf)
    }
}

/// True when `(k, tgt, ps, rs)` satisfies target-aware worker-kind representation consistency.
// local
fn xa_xao_ae_worker_kind_ok_p(k: String, tgt: String, ps: Val, rs: Val) -> bool {
    let nrs = rs.len();
    let nps = ps.len();
    let rc = xa_xao_ae_cnt_reps(rs, 0, 0);
    let ng = head(rc);
    let nf = tail(rc);
    let win64 = ((string_find(tgt, "windows", 0) >= 0) || (tgt == "win64"));
    let x64 = if al_truthy(&(win64)) {
        win64
    } else {
        ((string_find(tgt, "x86_64", 0) >= 0) || (string_find(tgt, "x86-64", 0) >= 0))
    };
    let mv_ok = (
        (nrs >= 2) &&
        ((nrs <= 8) && (((!al_truthy(&(x64))) || (ng <= 4)) && ((!al_truthy(&(win64))) || (nf <= 6))))
    );
    let v2_ok = ((!al_truthy(&(win64))) && ((nps <= 32) && (tail(xa_xao_ae_cnt_reps(ps, 0, 0)) > 0)));
    if ((k == "raw-f64") || (k == "raw-f64+unchecked")) {
        ((nrs == 1) && ((tail(xa_xao_ae_cnt_reps(ps, 0, 0)) > 0) || (nf > 0)))
    } else if (k == "unchecked") {
        (nrs == 1)
    } else if ((k == "raw-f64-v2") || (k == "raw-f64-v2+unchecked")) {
        (if (nrs == 1) { v2_ok } else { None })
    } else if ((k == "raw-mv") || (k == "raw-mv+unchecked")) {
        mv_ok
    } else if ((k == "raw-f64-v2+raw-mv") || (k == "raw-f64-v2+raw-mv+unchecked")) {
        (if al_truthy(&(mv_ok)) { v2_ok } else { None })
    } else {
        None
    }
}

/// True for a well-formed current `(abi-entry "<name>" "<worker-sym>" FIELD ...)` record: the full schema (each of the
/// nine fields exactly once, ABI 1, non-empty provider, target and opts, a 64-hex `obj`, a known worker kind matching
/// its target and rep lists, dropped guards) and a worker symbol equal to the recomputed alias.
pub fn xa_xao_abi_entry_form_ok_p(f: Val) -> bool {
    if pairp(f) {
        if al_truthy(&(xal_xif_proper_list_p(f))) {
            if pairp(tail(f)) {
                if pairp(tail(tail(f))) {
                    if stringp(nth(1, f)) {
                        if stringp(nth(2, f)) {
                            if ((nth(1, f)).len() > 0) {
                                {
                                    let fs = tail(tail(tail(f)));
                                    let ab = xa_xao_ae_field(fs, "abi");
                                    let ob = xa_xao_ae_field(fs, "obj");
                                    let tg = xa_xao_ae_field(fs, "target");
                                    let wk = xa_xao_ae_field(fs, "worker-kind");
                                    let pf = xa_xao_ae_field(fs, "params");
                                    let rf = xa_xao_ae_field(fs, "rets");
                                    let ps = (if pairp(pf) { tail(pf) } else { None });
                                    let rs = (if pairp(rf) { tail(rf) } else { None });
                                    let k = if (pairp(wk) && pairp(tail(wk)) && symbolp(nth(1, wk))) {
                                        (nth(1, wk)).to_string()
                                    } else {
                                        ""
                                    };
                                    if al_truthy(&(xa_xao_ae_fields_ok_p(fs, HashMap::new()))) {
                                        if pairp(ab) {
                                            if pairp(tail(ab)) {
                                                if (nth(1, ab) == 1) {
                                                    if tail(tail(ab)).is_none() {
                                                        if al_truthy(&(xa_xao_ae_str1_p(xa_xao_ae_field(fs, "provider")))) {
                                                            if al_truthy(&(xa_xao_ae_str1_p(tg))) {
                                                                if al_truthy(&(xa_xao_ae_str1_p(xa_xao_ae_field(fs, "opts")))) {
                                                                    if al_truthy(&(xa_xao_ae_str1_p(ob))) {
                                                                        if al_truthy(&(xa_xao_ae_hex64_p(nth(1, ob)))) {
                                                                            if al_truthy(&(xa_xao_ae_reps_p(ps))) {
                                                                                if al_truthy(&(xa_xao_ae_reps_p(rs))) {
                                                                                    if tail(tail(wk)).is_none() {
                                                                                        if al_truthy(&(xa_xao_ae_worker_kind_ok_p(k, nth(1, tg), ps, rs))) {
                                                                                            if al_truthy(&(xa_xao_ae_guards_p(tail(xa_xao_ae_field(fs, "dropped-guards"))))) {
                                                                                                (nth(2, f) == xa_xao_ae_alias(f))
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

/// Vet the `abi-entry` records of one XIF1 interface text before it is parsed.
pub fn xa_xao_abi_entry_check(text: String) -> bool {
    xa_xao_abi_entry_check_at(text, 0)
}

/// `(vec owners err)` after recording every `__air_w_*` definition of the packed `[u32 off, u32 slen, sym]*` table
/// `bin` of object `oi` in `owners`; `err` names any duplicate definition (same or foreign object), else nil.
pub fn xa_xao_abi_entry_owners_bin(bin: String, pos: i64, n: i64, oi: i64, owners: XalIntmap) -> Vec<Val> {
    if (pos >= n) {
        vec![owners, None]
    } else {
        let slen = xal_read_u32_at(bin, al_wrap((pos + 4)));
        let s0 = al_wrap((pos + 8));
        let sym_2 = xal_read_slice_at(bin, s0, slen, "def sym");
        let w_p = string_eq_at(sym_2, 0, "__air_w_");
        let prev = (if al_truthy(&(w_p)) { owners.get(sym_2) } else { None });
        if (!al_truthy(&(w_p))) {
            xa_xao_abi_entry_owners_bin(bin, al_wrap((s0 + slen)), n, oi, owners)
        } else if (!prev.is_none()) {
            vec![
                owners,
                concat("Link error: guard-eliding worker alias ", sym_2, " is defined twice or by a foreign object")
            ]
        } else {
            xa_xao_abi_entry_owners_bin(bin, al_wrap((s0 + slen)), n, oi, map_put(owners, sym_2, oi))
        }
    }
}

/// `(vec owners err)` over the global text and deferred closure definition tables of every non-runtime object of
/// `iobjs`, pinning each worker alias to its one defining object (including objects lacking a local prefix).
pub fn xa_xao_abi_entry_owners(iobjs: Vec<XalIdxobjpair>, owners: XalIntmap) -> Vec<Val> {
    if iobjs.is_none() {
        vec![owners, None]
    } else {
        let oi = head(head(iobjs));
        let obj = tail(head(iobjs));
        if al_truthy(&(al_at(obj, 2))) {
            xa_xao_abi_entry_owners(tail(iobjs), owners)
        } else {
            let r1 = xa_xao_abi_entry_owners_bin(al_at(obj, 7), 0, (al_at(obj, 7)).len(), oi, owners);
            let r2 = if al_truthy(&(al_at(r1, 1))) {
                r1
            } else {
                xa_xao_abi_entry_owners_bin(al_at(obj, 15), 0, (al_at(obj, 15)).len(), oi, al_at(r1, 0))
            };
            if al_truthy(&(al_at(r2, 1))) {
                r2
            } else {
                xa_xao_abi_entry_owners(tail(iobjs), al_at(r2, 0))
            }
        }
    }
}

/// First diagnostic (plus updated layout cache) for a relocation of object `obj` (`oi`) against a worker alias.
pub fn xa_xao_abi_entry_obj_rels(rbin: String, pos: i64, n: i64, oi: i64, obj: Vec<Val>, ctx: Vec<Val>, lcache: HashMap<i64, Vec<Val>>) -> (Val, HashMap<i64, Vec<Val>>) {
    if (pos >= n) {
        (None, lcache)
    } else {
        let (sym_2, npos) = xal_read_str_at(rbin, pos);
        if al_truthy(&(string_eq_at(sym_2, 0, "__air_w_"))) {
            let (err, lc1) = xa_xao_ae_rel_diag_cached(sym_2, oi, obj, ctx, lcache);
            if al_truthy(&(err)) {
                (err, lc1)
            } else {
                xa_xao_abi_entry_obj_rels(rbin, npos, n, oi, obj, ctx, lc1)
            }
        } else {
            xa_xao_abi_entry_obj_rels(rbin, npos, n, oi, obj, ctx, lcache)
        }
    }
}

/// First relocation diagnostic over the final packed relocation tables of the objects `xs` (fresh or decoded), or nil.
pub fn xa_xao_abi_entry_rels_loop(xs: Vec<XalIdxobjpair>, ctx: Vec<Val>, lcache: HashMap<i64, Vec<Val>>) -> Val {
    if xs.is_none() {
        None
    } else {
        let oi = head(head(xs));
        let obj = tail(head(xs));
        let (err, lc1) = xa_xao_abi_entry_obj_rels(al_at(obj, 13), 0, (al_at(obj, 13)).len(), oi, obj, ctx, lcache);
        if al_truthy(&(err)) {
            err
        } else {
            xa_xao_abi_entry_rels_loop(tail(xs), ctx, lc1)
        }
    }
}

/// Full `abi-entry` link check over every linked object `iobjs` for the target `is-a64`: pin each worker alias to one
/// defining object, then check every relocation against one; returns the first diagnostic or nil.
pub fn xa_xao_abi_entry_verify_links(iobjs: Vec<XalIdxobjpair>, is_a64: bool) -> Val {
    let ow = xa_xao_abi_entry_owners(iobjs, HashMap::new());
    if al_truthy(&(al_at(ow, 1))) {
        al_at(ow, 1)
    } else {
        xa_xao_abi_entry_rels_loop(iobjs, vec![iobjs, is_a64, al_at(ow, 0)], HashMap::new())
    }
}

