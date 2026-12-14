// [Alien pure view (rust) | 36 fns, 0 structs | 0 effectful]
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
fn al_div(a: i64, b: i64) -> i64 { let q = a / b; if a % b != 0 && ((a < 0) != (b < 0)) { q - 1 } else { q } } // floored
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Table of the 8 zero-copy C-ABI crypto exports: (c-sym fast-rt alien-export aead12-p).
pub fn xcl_shim_ops() -> Val {
    vec![
        vec![
            "alien_aes128_gcm_seal",
            "rt_zc_aes128_gcm_seal_ctx",
            "crypto_cabi/alien-aes128-gcm-seal",
            true
        ],
        vec![
            "alien_aes128_gcm_open",
            "rt_zc_aes128_gcm_open_ctx",
            "crypto_cabi/alien-aes128-gcm-open",
            true
        ],
        vec![
            "alien_aes256_gcm_seal",
            "rt_zc_aes256_gcm_seal_ctx",
            "crypto_cabi/alien-aes256-gcm-seal",
            true
        ],
        vec![
            "alien_aes256_gcm_open",
            "rt_zc_aes256_gcm_open_ctx",
            "crypto_cabi/alien-aes256-gcm-open",
            true
        ],
        vec![
            "alien_chacha20_poly1305_seal",
            "rt_zc_chacha20_poly1305_seal_ctx",
            "crypto_cabi/alien-chacha20-poly1305-seal",
            true
        ],
        vec![
            "alien_chacha20_poly1305_open",
            "rt_zc_chacha20_poly1305_open_ctx",
            "crypto_cabi/alien-chacha20-poly1305-open",
            true
        ],
        vec!["alien_sha256", "rt_zc_sha256_raw", "crypto_cabi/alien-sha256", None],
        vec!["alien_hmac_sha256", "rt_zc_hmac_sha256_raw", "crypto_cabi/alien-hmac-sha256", None]
    ]
}

/// Look up an entry in `xcl-shim-ops` by base C symbol name, or nil.
// local
fn xcl_shim_op_find(tbl: Val, base: String) -> Val {
    if tbl.is_none() {
        None
    } else if (caar(tbl) == base) {
        head(tbl)
    } else {
        xcl_shim_op_find(tail(tbl), base)
    }
}

/// Resolve shim policy (vec pk 0 op-row) for a C-ABI shim or AArch64 TC helper, or nil.
pub fn xcl_shim_policy(arch: String, name: String) -> Val {
    if ((arch == "aarch64") &&
        ((name == "__xa_a64_tramp_tc_save") || (name == "__xa_a64_tramp_tc_rest"))) {
        vec![7, 0, None]
    } else if ((name.len() > 11) &&
        ((&name[0..11] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "xa_lf_fast_")) {
        let row = xcl_shim_op_find(xcl_shim_ops(), (&name[11..name.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
        if row.is_none() {
            None
        } else {
            vec![5, 0, row]
        }
    } else if ((name.len() > 11) &&
        ((&name[0..11] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "xa_lf_slow_")) {
        let row = xcl_shim_op_find(xcl_shim_ops(), (&name[11..name.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
        if row.is_none() {
            None
        } else {
            vec![6, 0, row]
        }
    } else {
        let row = xcl_shim_op_find(xcl_shim_ops(), name);
        if row.is_none() {
            None
        } else {
            vec![4, 0, row]
        }
    }
}

/// List of all C-ABI shim symbol names (plus AArch64 TC helpers) for default `--ct-leaf` discovery.
pub fn xcl_shim_known_names(arch: String) -> Val {
    xcl_shim_known_loop(xcl_shim_ops(), if (arch == "aarch64") {
        vec!["__xa_a64_tramp_tc_save", "__xa_a64_tramp_tc_rest"]
    } else {
        None
    })
}

/// Accumulate `(base xa_lf_fast_<base> xa_lf_slow_<base>)` for every row of `xcl-shim-ops`.
// local
fn xcl_shim_known_loop(rows: Val, acc: Val) -> Val {
    if rows.is_none() {
        acc
    } else {
        let b = caar(rows);
        xcl_shim_known_loop(tail(rows), cons(b, cons(concat("xa_lf_fast_", b), cons(concat("xa_lf_slow_", b), acc))))
    }
}

/// True when `v` is a `GLOBAL` pointer (plain `27` or catch-tagged `27 + 64*(ci+1)`).
pub fn xcl_global_p(v: i64) -> bool {
    ((v & 63) == 27)
}

/// Extract catch-handler instruction index from a catch-tagged `GLOBAL(ci)`, or -1 if untagged.
pub fn xcl_global_ci(v: i64) -> i64 {
    if (al_truthy(&(xcl_global_p(v))) && (v > 27)) {
        al_wrap(((v >> 6) - 1))
    } else {
        -1
    }
}

/// Tag `GLOBAL` with catch-handler instruction index `ci` (`ci >= 0`).
pub fn xcl_global_with_ci(ci: i64) -> i64 {
    al_wrap((27 + al_wrap((64 * al_wrap((ci + 1))))))
}

/// Build a section-scoped reverse map `(addr -> sym-name | 'dup)` over executable symbols in section `want-shndx`
/// (or all executable sections when `want-shndx < 0` on linked ELFs). Collisions record `'dup` fail-closed.
pub fn xcl_addr_sym_map_sec(syms: Val, want_shndx: i64) -> Val {
    xcl_addr_sym_loop(map_keys(syms), syms, want_shndx, HashMap::new())
}

/// Backwards-compatible wrapper over `xcl-addr-sym-map-sec` without section filtering.
pub fn xcl_addr_sym_map(syms: Val) -> Val {
    xcl_addr_sym_map_sec(syms, -1)
}

/// Fold helper for `xcl-addr-sym-map-sec`.
// local
fn xcl_addr_sym_loop(ks: Val, syms: Val, want_shndx: i64, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        let nm = head(ks);
        let e = syms.get(nm);
        let ok = (vecp(e) && ((want_shndx < 0) || ((e.len() > 3) && (al_at(e, 3) == want_shndx))));
        if (!al_truthy(&(ok))) {
            xcl_addr_sym_loop(tail(ks), syms, want_shndx, acc)
        } else {
            let a = al_at(e, 1);
            let prev = acc.get(a);
            let nv = (if prev.is_none() { nm } else { (if (prev == nm) { nm } else { sym("dup") }) });
            xcl_addr_sym_loop(tail(ks), syms, want_shndx, map_put(acc, a, nv))
        }
    }
}

/// Find section index matching `name` in ELF section header string table with strict bounds checking, or -1.
// local
fn xcl_find_sec_named(s: String, shoff: i64, shnum: i64, shstr_off: i64, i: i64, name: String) -> i64 {
    if (i >= shnum) {
        -1
    } else {
        let noff = bytes_u32_at(s, al_wrap((shoff + al_wrap((i * 64)))));
        let p = al_wrap((shstr_off + noff));
        if ((noff >= 0) && (p < s.len()) && (xcl_cstr(s, p) == name)) {
            i
        } else {
            xcl_find_sec_named(s, shoff, shnum, shstr_off, al_wrap((i + 1)), name)
        }
    }
}

/// Collect ALL `.rela.text` relocation records for `ET_REL` validation and catch-handler discovery:
/// returns `(vec etype text-idx relas)` where each entry in `relas` is
/// `(vec r-off r-type sym-type sym-shndx sym-val addend)` (or `'bad` on truncated/overflowing fields).
pub fn xcl_elf_text_relas(s: String, shoff: i64, shnum: i64, etype: i64) -> Val {
    let shstr_idx = bytes_u16_at(s, 62);
    if ((shstr_idx <= 0) || (shstr_idx >= shnum)) {
        vec![etype, -1, None]
    } else {
        let shstr_sh = xcl_shdr(s, shoff, shstr_idx);
        let shstr_off = al_at(shstr_sh, 3);
        let text_idx = xcl_find_sec_named(s, shoff, shnum, shstr_off, 0, ".text");
        let rela_idx = xcl_find_sec_named(s, shoff, shnum, shstr_off, 0, ".rela.text");
        let sym_idx = xcl_find_symtab(s, shoff, 0, shnum);
        if ((text_idx < 0) || (rela_idx < 0) || (sym_idx < 0)) {
            vec![etype, text_idx, None]
        } else {
            let rsh = xcl_shdr(s, shoff, rela_idx);
            let ssh = xcl_shdr(s, shoff, sym_idx);
            let roff = al_at(rsh, 3);
            let rsz = al_at(rsh, 4);
            let soff = al_at(ssh, 3);
            let ssz = al_at(ssh, 4);
            if ((roff < 0) ||
                (rsz < 0) ||
                (al_wrap((roff + rsz)) > s.len()) ||
                (soff < 0) ||
                (ssz < 0) ||
                (al_wrap((soff + ssz)) > s.len())) {
                vec![etype, text_idx, sym("bad")]
            } else {
                vec![
                    etype,
                    text_idx,
                    xcl_elf_rela_loop(s, roff, al_wrap(al_div(rsz, 24)), soff, al_wrap(al_div(ssz, 24)), 0, None)
                ]
            }
        }
    }
}

/// Scan every `.rela.text` entry safely using `bytes-u32-at` (`r_type`, `r_sym`) and signed `bytes-i64-at` (`r_addend`).
// local
fn xcl_elf_rela_loop(s: String, roff: i64, rn: i64, soff: i64, sn: i64, i: i64, acc: Val) -> Val {
    if (i >= rn) {
        reverse(acc)
    } else {
        let e = al_wrap((roff + al_wrap((i * 24))));
        let off = bytes_u64_at(s, e);
        let rt = bytes_u32_at(s, al_wrap((e + 8)));
        let si = bytes_u32_at(s, al_wrap((e + 12)));
        let addend = bytes_i64_at(s, al_wrap((e + 16)));
        if (!(al_truthy(&(fixnump(off))) &&
            al_truthy(&(fixnump(addend))) &&
            (off >= 0) &&
            (si >= 0) &&
            (si < sn))) {
            xcl_elf_rela_loop(s, roff, rn, soff, sn, al_wrap((i + 1)), cons(vec![-1, rt, -1, -1, 0, 0], acc))
        } else {
            let se = al_wrap((soff + al_wrap((si * 24))));
            let st_type = (al_at(s, al_wrap((se + 4))) & 15);
            let st_shndx = bytes_u16_at(s, al_wrap((se + 6)));
            let st_val = bytes_u64_at(s, al_wrap((se + 8)));
            if (!al_truthy(&(fixnump(st_val)))) {
                xcl_elf_rela_loop(s, roff, rn, soff, sn, al_wrap((i + 1)), cons(vec![off, rt, -1, -1, 0, 0], acc))
            } else {
                xcl_elf_rela_loop(s, roff, rn, soff, sn, al_wrap((i + 1)), cons(vec![off, rt, st_type, st_shndx, st_val, addend], acc))
            }
        }
    }
}

/// Find the instruction index containing byte offset `rel-off` (`0 <= rel-off < size`), or -1.
// local
fn xcl_find_ins_at_off(im: Val, n: i64, rel_off: i64, i: i64) -> i64 {
    if (i >= n) {
        -1
    } else {
        let ins = im.get(i);
        let ioff = al_at(ins, 11);
        let ilen = al_at(ins, 0);
        if ((rel_off >= ioff) && (rel_off < al_wrap((ioff + ilen)))) {
            i
        } else {
            xcl_find_ins_at_off(im, n, rel_off, al_wrap((i + 1)))
        }
    }
}

/// Validate EVERY `.rela.text` relocation overlapping `[addr, addr + size)` in an `ET_REL` object (fail closed on any
/// branch/call relocation, symbol-targeted relocation, or unexpected type) and extract intra-function catch leaders
/// for slow shims (`pk == 6`). Returns `(vec catch-map catch-leaders errs)`.
pub fn xcl_shim_check_relas(rel_info: Val, im: Val, om: Val, n: i64, addr: i64, size: i64, arch: String, pk: i64, asym: Val) -> Val {
    if (rel_info.is_none() || (!vecp(rel_info))) {
        vec![HashMap::new(), None, None]
    } else {
        let etype = al_at(rel_info, 0);
        let text_idx = al_at(rel_info, 1);
        let relas = al_at(rel_info, 2);
        if (!(etype == 1)) {
            vec![HashMap::new(), None, None]
        } else if al_eq(relas, sym("bad")) {
            vec![HashMap::new(), None, vec![": corrupt .rela.text section in ET_REL object"]]
        } else {
            xcl_shim_rela_loop(relas, text_idx, im, om, n, addr, al_wrap((addr + size)), arch, pk, asym, HashMap::new(), None, None)
        }
    }
}

/// Fold `.rela.text` records overlapping `[addr, end)`, validating each relocation and building `(cm leaders errs)`.
// local
fn xcl_shim_rela_loop(relas: Val, text_idx: i64, im: Val, om: Val, n: i64, addr: i64, end: i64, arch: String, pk: i64, asym: Val, cm: Val, leaders: Val, errs: Val) -> Val {
    if relas.is_none() {
        vec![cm, leaders, reverse(errs)]
    } else {
        let r = head(relas);
        let roff = al_at(r, 0);
        let rt = al_at(r, 1);
        let st_ty = al_at(r, 2);
        let st_sh = al_at(r, 3);
        let st_val = al_at(r, 4);
        let addend = al_at(r, 5);
        if (roff < 0) {
            xcl_shim_rela_loop(tail(relas), text_idx, im, om, n, addr, end, arch, pk, asym, cm, leaders, cons(": malformed .rela.text entry (out-of-range offset/sym/addend)", errs))
        } else if ((roff < addr) || (roff >= end)) {
            xcl_shim_rela_loop(tail(relas), text_idx, im, om, n, addr, end, arch, pk, asym, cm, leaders, errs)
        } else {
            let ii = xcl_find_ins_at_off(im, n, al_wrap((roff - addr)), 0);
            let ins = (if (ii >= 0) { im.get(ii) } else { None });
            let op = (if ins.is_none() { -1 } else { al_at(ins, 1) });
            let mem = (if ins.is_none() { None } else { al_at(ins, 4) });
            let a64 = (arch == "aarch64");
            let kind_ok = if (st_ty == 3) {
                if al_truthy(&(a64)) {
                    (((rt == 275) || (rt == 277)) && ((op == 12) || ((op == 11) || (op == 1))))
                } else {
                    (
                        (rt == 2) &&
                        (((op == 0) || ((op == 1) || (op == 12))) && ((!mem.is_none()) && (al_at(mem, 0) == -2)))
                    )
                }
            } else {
                None
            };
            if (!al_truthy(&(kind_ok))) {
                xcl_shim_rela_loop(tail(relas), text_idx, im, om, n, addr, end, arch, pk, asym, cm, leaders, cons(
                    concat("+0x", xcl_hex(al_wrap((roff - addr))), ": forbidden or unmodeled .rela.text relocation (type ", rt.to_string(), ", sym-type ", st_ty.to_string(), ") on op ", op.to_string()),
                    errs
                ))
            } else if (st_sh == text_idx) {
                let tgt = if al_truthy(&(a64)) {
                    al_wrap((st_val + addend))
                } else {
                    al_wrap((al_wrap((st_val + addend)) + 4))
                };
                let tnm = (if asym.is_none() { None } else { asym.get(tgt) });
                let in_fn = ((tgt > addr) && (tgt < end));
                let ti = (if al_truthy(&(in_fn)) { om.get(al_wrap((tgt - addr))) } else { None });
                if (!(pk == 6)) {
                    xcl_shim_rela_loop(tail(relas), text_idx, im, om, n, addr, end, arch, pk, asym, cm, leaders, cons(
                        concat("+0x", xcl_hex(al_wrap((roff - addr))), ": .text relocation forbidden outside slow shim"),
                        errs
                    ))
                } else if (al_truthy(&(in_fn)) && (!ti.is_none())) {
                    xcl_shim_rela_loop(tail(relas), text_idx, im, om, n, addr, end, arch, pk, asym, map_put(cm, ii, ti), (if al_truthy(&(member(ti, leaders))) { leaders } else { cons(ti, leaders) }), errs)
                } else if (tnm == "rt_bad_ret") {
                    xcl_shim_rela_loop(tail(relas), text_idx, im, om, n, addr, end, arch, pk, asym, cm, leaders, errs)
                } else {
                    xcl_shim_rela_loop(tail(relas), text_idx, im, om, n, addr, end, arch, pk, asym, cm, leaders, cons(
                        concat("+0x", xcl_hex(al_wrap((roff - addr))), ": unallowlisted .text relocation target 0x", xcl_hex(tgt)),
                        errs
                    ))
                }
            } else {
                xcl_shim_rela_loop(tail(relas), text_idx, im, om, n, addr, end, arch, pk, asym, cm, leaders, errs)
            }
        }
    }
}

/// True when `pol` describes a 12-argument AEAD fast or slow shim (with caller stack arguments).
pub fn xcl_shim_aead12_p(pol: Val) -> bool {
    let pk = al_at(pol, 0);
    if ((pk == 5) || (pk == 6)) {
        if (pol.len() > 2) {
            (if (!((al_at(pol, 2)).is_none())) { nth(3, al_at(pol, 2)) } else { None })
        } else {
            None
        }
    } else {
        None
    }
}

/// True when an incoming stack-arg read over `[lo, end)` is inside the exact 12-arg caller window.
pub fn xcl_shim_stack_arg_ok_p(arch: String, pol: Val, lo: i64, end: i64) -> bool {
    if (!al_truthy(&(xcl_shim_aead12_p(pol)))) {
        None
    } else if (arch == "aarch64") {
        (
            (lo >= 0) &&
            (
                (end <= 32) &&
                (((lo & 7) == 0) && ((al_wrap((end - lo)) == 8) || (al_wrap((end - lo)) == 16)))
            )
        )
    } else {
        ((lo >= 8) && ((end <= 56) && (((lo & 7) == 0) && (al_wrap((end - lo)) == 8))))
    }
}

/// Check whether an external branch (`op` in 3..5) to symbol `tnm` is exact-allowlisted for `pol`.
/// Returns -2 (allowed external transfer checking balanced sp + zero secrets), -3 (noreturn trap), or -1 (reject).
pub fn xcl_shim_ext_branch_kind(pol: Val, op: i64, tnm: Val) -> i64 {
    let pk = al_at(pol, 0);
    let row = (if (pol.len() > 2) { al_at(pol, 2) } else { None });
    if (tnm.is_none() || (!stringp(tnm)) || (pk < 4)) {
        -1
    } else if ((pk == 4) &&
        ((op == 3) || (op == 4)) &&
        (!row.is_none()) &&
        (tnm == concat("xa_lf_slow_", nth(0, row)))) {
        -2
    } else if ((pk == 5) &&
        (op == 5) &&
        (!row.is_none()) &&
        (!(al_truthy(&(nth(3, row))))) &&
        (tnm == nth(1, row))) {
        -2
    } else if ((pk == 6) && (tnm == "rt_err_catch_depth")) {
        -3
    } else {
        -1
    }
}

/// Check whether a direct `call`/`bl` to symbol `tnm` is exact-allowlisted for `pol`, returning its summary tag or nil.
pub fn xcl_shim_call_kind(arch: String, pol: Val, tnm: Val) -> Val {
    let pk = al_at(pol, 0);
    let row = (if (pol.len() > 2) { al_at(pol, 2) } else { None });
    if (tnm.is_none() || (!stringp(tnm))) {
        None
    } else if ((pk == 5) && (!row.is_none()) && al_truthy(&(nth(3, row))) && (tnm == nth(1, row))) {
        sym("rt-zc")
    } else if (!(pk == 6)) {
        None
    } else if ((tnm == "rt_lib_enter") || (tnm == "rt_lib_attach_tc")) {
        sym("tc-init")
    } else if ((arch == "aarch64") && (tnm == "__xa_a64_tramp_tc_save")) {
        sym("tc-save")
    } else if ((arch == "aarch64") && (tnm == "__xa_a64_tramp_tc_rest")) {
        sym("tc-rest")
    } else if ((tnm == "rt_ffi_u64_to_val") || (tnm == "rt_ffi_i64_to_val") || (tnm == "rt_ffi_val_to_i64")) {
        sym("ffi-box")
    } else if ((!row.is_none()) && (tnm == nth(2, row))) {
        sym("export")
    } else if ((tnm == "rt_ffi_cleanup_unwind") ||
        (tnm == "rt_ffi_set_last_err_val") ||
        (tnm == "rt_arena_unwind_to_depth")) {
        sym("cleanup")
    } else {
        None
    }
}

/// Check TC-free register discipline on `pk in {4, 5}`: forbid ALL reads, writes, or memory references of
/// `r15` (x86-64) or `x28`/`x18` (AArch64). Invoked centrally in `xcl-walk` for every instruction.
pub fn xcl_shim_tc_reg_err(arch: String, pk: i64, ins: Val) -> Val {
    if (!((pk == 4) || (pk == 5))) {
        None
    } else {
        let mem = al_at(ins, 4);
        let mregs = (if mem.is_none() { None } else { xcl_mregs(mem) });
        let all = xav_append_fast(al_at(ins, 2), xav_append_fast(al_at(ins, 3), mregs));
        if (arch == "aarch64") {
            if (al_truthy(&(member(28, all))) || al_truthy(&(member(18, all)))) {
                "TC-free shim must not read or write x28/x18"
            } else {
                None
            }
        } else if al_truthy(&(member(15, all))) {
            "TC-free shim must not read or write r15"
        } else {
            None
        }
    }
}

/// Check callee register-preservation contract on `pk == 7` (`__xa_a64_tramp_tc_{save,rest}`):
/// may write ONLY `x16`, `x17`, and `flags (80)` (preserving x0..x15, x18..x30, sp, v0..v31).
pub fn xcl_shim_tc_helper_err(pk: i64, ins: Val) -> Val {
    if (!(pk == 7)) {
        None
    } else {
        xcl_shim_tc_helper_dsts(xav_append_fast(al_at(ins, 2), (if (al_at(ins, 8)).is_none() { None } else { al_at(ins, 8) })))
    }
}

/// Check every destination key in `ds` lies in `'(16 17 80)`.
// local
fn xcl_shim_tc_helper_dsts(ds: Val) -> Val {
    if ds.is_none() {
        None
    } else if al_truthy(&(member(head(ds), vec![16, 17, 80]))) {
        xcl_shim_tc_helper_dsts(tail(ds))
    } else {
        "TC save/restore helper must only write x16/x17/flags"
    }
}

/// Check whether falling off the end of symbol `sym` at `addr + size` is allowed (only `alien_<op>` -> `xa_lf_fast_<op>`).
pub fn xcl_shim_fallthrough_ok_p(cx: Val) -> bool {
    let pol = cx.get("pol");
    let pk = al_at(pol, 0);
    let row = (if (pol.len() > 2) { al_at(pol, 2) } else { None });
    let asym = cx.get("asym");
    (
        (pk == 4) &&
        (
            (!row.is_none()) &&
            (
                asym.is_none() ||
                (asym.get(al_wrap((cx.get("addr") + cx.get("size")))) == concat("xa_lf_fast_", nth(0, row)))
            )
        )
    )
}

/// Apply a caller-saved register clobber set (setting each key to `1` = public P) after an allowlisted call.
// local
fn xcl_shim_clobber(st: Val, ks: Val) -> Val {
    if ks.is_none() {
        st
    } else {
        xcl_shim_clobber(xcl_set(st, head(ks), 1), tail(ks))
    }
}

/// Check that none of `ks` hold a secret (`2`) before an allowlisted shim call; returns error message or nil.
// local
fn xcl_shim_check_pub_regs(st: Val, ks: Val, msg: String) -> Val {
    if ks.is_none() {
        None
    } else if (xcl_rv(st, head(ks)) == 2) {
        msg
    } else {
        xcl_shim_check_pub_regs(st, tail(ks), msg)
    }
}

/// All caller-saved GPRs + vector registers + flags for SysV x86-64 or AAPCS64.
// local
fn xcl_shim_call_clob(a64: bool) -> Val {
    if al_truthy(&(a64)) {
        xav_append_fast(
            vec![0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 30, 80],
            xav_append_fast(xcl_range(32, 40, None), xcl_range(48, 64, None))
        )
    } else {
        xav_append_fast(vec![0, 1, 2, 6, 7, 8, 9, 10, 11, 80], xcl_range(16, 80, None))
    }
}

/// Execute an allowlisted direct `call`/`bl` (`op == 18`) inside a fast or slow shim: returns `(cons st1 errs)`.
/// Enforces exact 16B-aligned `sp <= 0`, zero secrets in ALL GPRs/vecs/stack, full 96B `ctx` init on `'rt-zc`,
/// and exact `x28=TCB(11)` + bounded `[lo, lo+120) <= 0` on `'tc-save`/`'tc-rest`.
pub fn xcl_shim_step_call(st: Val, ins: Val, cx: Val) -> Val {
    let arch = cx.get("arch");
    let a64 = (arch == "aarch64");
    let ck = al_at(ins, 10);
    let clob = xcl_shim_call_clob(a64);
    let sp_k = (if al_truthy(&(a64)) { 31 } else { 4 });
    let sp = xcl_rv(st, sp_k);
    let sp_ok = (
        (xcl_k(sp) == 5) &&
        (
            (xcl_splo(sp) == xcl_sphi(sp)) &&
            ((xcl_splo(sp) <= 0) && ((xcl_splo(sp) & 15) == (if al_truthy(&(a64)) { 0 } else { 8 })))
        )
    );
    let cs = xcl_sec_keys_c(st, map_keys(al_at(st, 1)), None);
    let vec_ks = xcl_sec_keys(st, al_at(cx.get("av"), 2), None);
    let gpr_ks = xcl_sec_keys(st, xcl_range(0, (if al_truthy(&(a64)) { 31 } else { 16 }), vec![80]), None);
    let e0 = (if (!al_truthy(&(sp_ok))) { vec!["call with untracked, positive, or misaligned stack pointer"] } else { (if (!cs.is_none()) { vec!["secret left on stack across shim call"] } else { (if (!vec_ks.is_none()) { vec!["secret left in vector register across shim call"] } else { (if (!gpr_ks.is_none()) { vec!["secret left in GPR/flags across shim call"] } else { None }) }) }) });
    if al_eq(ck, sym("rt-zc")) {
        let argk = (if al_truthy(&(a64)) { 0 } else { 7 });
        let av = xcl_rv(st, argk);
        let lo = (if (xcl_k(av) == 5) { xcl_splo(av) } else { 1 });
        let ctx_ok = if (xcl_k(av) == 5) {
            if (xcl_splo(av) == xcl_sphi(av)) {
                if al_truthy(&(sp_ok)) {
                    (
                        (lo >= xcl_splo(sp)) &&
                        (
                            (al_wrap((lo + 96)) <= 0) &&
                            (
                                ((lo & 3) == 0) &&
                                (!(xcl_cjoin_range(st, xcl_ckey(lo), xcl_ckey(al_wrap((lo + 95))), 1) == 2))
                            )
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
        };
        let e1 = if al_truthy(&(ctx_ok)) {
            e0
        } else {
            cons("untracked, out-of-frame, or uninitialized/secret 96B ctx passed to rt_zc_*", e0)
        };
        let st1 = xcl_set(xcl_shim_clobber(st, clob), 0, 2);
        cons(xcl_set(st1, 81, -1), e1)
    } else if al_eq(ck, sym("tc-init")) {
        let st0 = xcl_set(xcl_shim_clobber(st, clob), 0, 11);
        let st1 = (if al_truthy(&(a64)) { st0 } else { xcl_set(xcl_set(st0, 2, 43), 85, 1) });
        cons(xcl_set(st1, 81, -1), e0)
    } else if (al_eq(ck, sym("tc-save")) || al_eq(ck, sym("tc-rest"))) {
        let sv = xcl_rv(st, 9);
        let lo = (if (xcl_k(sv) == 5) { xcl_splo(sv) } else { 1 });
        let buf_ok = if (xcl_rv(st, 28) == 11) {
            if (xcl_k(sv) == 5) {
                if (xcl_splo(sv) == xcl_sphi(sv)) {
                    if al_truthy(&(sp_ok)) {
                        ((lo >= xcl_sphi(sp)) && ((al_wrap((lo + 120)) <= 0) && ((lo & 7) == 0)))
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
        let rest_ok = if al_eq(ck, sym("tc-save")) {
            true
        } else {
            if al_truthy(&(buf_ok)) {
                (!(xcl_cjoin_range(st, xcl_ckey(lo), xcl_ckey(al_wrap((lo + 119))), 1) == 2))
            } else {
                None
            }
        };
        let e1 = (if (!al_truthy(&(buf_ok))) { cons("invalid x28 (must be TCB) or out-of-frame/unaligned x9 save buffer", e0) } else { (if (!al_truthy(&(rest_ok))) { cons("uninitialized or secret save buffer passed to __xa_a64_tramp_tc_rest", e0) } else { e0 }) });
        let st0 = if (al_eq(ck, sym("tc-save")) && al_truthy(&(buf_ok))) {
            xcl_cstore(st, xcl_ckey(lo), xcl_ckey(al_wrap((lo + 119))), lo, al_wrap((lo + 120)), 1, true)
        } else {
            st
        };
        let st1 = xcl_shim_clobber(st0, vec![16, 17, 30, 80]);
        cons(xcl_set(st1, 81, -1), e1)
    } else if (al_eq(ck, sym("ffi-box")) || al_eq(ck, sym("cleanup")) || al_eq(ck, sym("export"))) {
        cons(xcl_set(xcl_shim_clobber(st, clob), 81, -1), e0)
    } else {
        cons(st, cons("unallowlisted call target in shim", e0))
    }
}

/// Propagate post-call throwing state to the active slow-shim catch handler recorded in `st[86]`.
pub fn xcl_shim_prop_catch(cx: Val, i: i64, ins: Val, st_post: Val) -> Val {
    let pol = cx.get("pol");
    let pk = al_at(pol, 0);
    let ck = al_at(ins, 10);
    let ci = xcl_rv(st_post, 86);
    if (!((pk == 6) &&
        al_truthy(&(member(ck, vec![sym("ffi-box"), sym("export"), sym("cleanup")]))) &&
        (ci >= 0))) {
        cx
    } else {
        let a64 = (cx.get("arch") == "aarch64");
        let tfp = al_map_get_or(al_at(st_post, 1), -1, 1);
        let tsp = al_map_get_or(al_at(st_post, 1), -2, 1);
        if (!((xcl_k(tfp) == 5) && (xcl_k(tsp) == 5))) {
            xcl_err(cx, i, "throwing call with untracked TCB_TRAP_FP/SP for catch handler")
        } else {
            let st0 = xcl_set(xcl_set(st_post, 0, 1), 81, -1);
            let st1 = (if al_truthy(&(a64)) { st0 } else { xcl_set(xcl_set(st0, 5, tfp), 4, tsp) });
            xcl_prop(cx, ci, st1)
        }
    }
}

/// Verify the exact 3-instruction linear `arch_prctl(ARCH_SET_GS, old_gs)` syscall sequence at index `i`:
/// `mov $0x9e, %eax; mov $0x1001, %edi; syscall` with `rsi == OLD_GS (43)` and zero secrets.
// local
fn xcl_shim_step_syscall(st: Val, i: i64, cx: Val) -> Val {
    let im = cx.get("ins");
    let lead = cx.get("lead");
    let i1 = (if (i >= 1) { im.get(al_wrap((i - 1))) } else { None });
    let i2 = (if (i >= 2) { im.get(al_wrap((i - 2))) } else { None });
    let seq_ok = (
        (!i1.is_none()) &&
        (
            (!i2.is_none()) &&
            (
                (!lead.contains_key(i)) &&
                (
                    (!(lead.contains_key(al_wrap((i - 1))))) &&
                    (
                        (al_at(i2, 1) == 2) &&
                        (
                            (al_at(i2, 2) == vec![0]) &&
                            (
                                (al_at(i2, 9) == 158) &&
                                (
                                    (al_at(i1, 1) == 2) &&
                                    ((al_at(i1, 2) == vec![7]) && ((al_at(i1, 9) == 4097) && (xcl_rv(st, 6) == 43)))
                                )
                            )
                        )
                    )
                )
            )
        )
    );
    let cs = xcl_sec_keys_c(st, map_keys(al_at(st, 1)), None);
    let vs = xcl_sec_keys(st, al_at(cx.get("av"), 2), None);
    let gs = xcl_sec_keys(st, xcl_range(0, 16, vec![80]), None);
    let st1 = xcl_set(xcl_shim_clobber(st, vec![0, 1, 11, 80]), 85, 0);
    if (!al_truthy(&(seq_ok))) {
        cons(st1, vec!["syscall must be exact linear arch_prctl(ARCH_SET_GS, old_gs)"])
    } else if ((!cs.is_none()) || (!vs.is_none()) || (!gs.is_none())) {
        cons(st1, vec!["secret live across arch_prctl syscall"])
    } else {
        cons(xcl_set(st1, 81, -1), None)
    }
}

/// Execute a validated `%gs:[disp32]` load or store (`op == 20`) inside a slow trampoline (`pk == 6`).
// local
fn xcl_shim_step_gs(st: Val, ins: Val, av: Val) -> Val {
    let mem = al_at(ins, 4);
    let dir = al_at(mem, 4);
    let disp = al_at(mem, 2);
    let ss = al_at(ins, 3);
    if (!(xcl_rv(st, 85) == 1)) {
        cons(st, vec!["%gs: access when %gs.base is not proven to be TCB"])
    } else if (dir == 1) {
        let lv = (if (disp == 0) { 11 } else { (if (disp == 208) { 19 } else { (if (disp == 344) { al_map_get_or(al_at(st, 1), -1, 1) } else { (if (disp == 352) { al_map_get_or(al_at(st, 1), -2, 1) } else { (if (disp == 360) { 27 } else { (if (disp == 70032) { 43 } else { 1 }) }) }) }) }) });
        xcl_finish(st, vec_set(ins, 4, None), lv, av, None)
    } else {
        let sv = (if ss.is_none() { xcl_pv(al_at(ins, 9)) } else { xcl_jkeys(st, ss, -1) });
        let r = xcl_store_ex(st, vec![2, disp, 11], 8, sv, xcl_rv(st, 4), 6);
        cons(head(r), (if tail(r).is_none() { None } else { vec![tail(r)] }))
    }
}

/// Execute shim-only ops `19..24` (`push imm8`, `%gs:` mov, `wrgsbase`/`syscall`/`lock xadd`, AArch64 `stp-pre`/`ldp-post`,
/// `ldaxr`/`stlxr`, `ldar`/`ldarb`). Fails closed whenever `pk` does not admit the opcode.
pub fn xcl_shim_step_op(st: Val, ins: Val, i: i64, cx: Val) -> Val {
    let op = al_at(ins, 1);
    let pol = cx.get("pol");
    let pk = al_at(pol, 0);
    let av = cx.get("av");
    let arch = cx.get("arch");
    let txt = al_at(ins, 6);
    if (op == 19) {
        if (!(pk == 6)) {
            cons(st, vec!["push imm8 is only permitted in slow trampolines"])
        } else {
            let sp = xcl_rv(st, 4);
            if (!((xcl_k(sp) == 5) && (xcl_splo(sp) == xcl_sphi(sp)))) {
                cons(st, vec!["push imm8 with untracked stack pointer"])
            } else {
                let o = al_wrap((xcl_splo(sp) - 8));
                xcl_finish(
                    xcl_set(st, 4, xcl_spv(o, o)),
                    vec![0, 0, None, None, vec![4, -1, 0, 8, 2, 1], -1, "", None, None, 0, None, 0],
                    xcl_pv(al_at(ins, 9)),
                    av,
                    None
                )
            }
        }
    } else if (op == 20) {
        if (!(pk == 6)) {
            cons(st, vec!["TC-free shim must not access %gs:"])
        } else {
            xcl_shim_step_gs(st, ins, av)
        }
    } else if (op == 21) {
        if (!(pk == 6)) {
            cons(st, vec!["TC-free shim must not execute wrgsbase/syscall/lock"])
        } else if (txt == "syscall") {
            xcl_shim_step_syscall(st, i, cx)
        } else if (txt == "wrgsbase") {
            let sv = xcl_rv(st, head(al_at(ins, 3)));
            if (!(sv == 43)) {
                cons(xcl_set(st, 85, 0), vec!["wrgsbase requires OLD_GS provenance from rt_lib_enter"])
            } else {
                cons(xcl_set(st, 85, 0), None)
            }
        } else if (txt == "rdgsbase") {
            xcl_finish(st, vec_set(ins, 4, None), 43, av, None)
        } else if (txt == "lock xadd") {
            let mem = al_at(ins, 4);
            let ea = xcl_ea(st, mem);
            let sv = xcl_rv(st, head(al_at(ins, 3)));
            let ok_m = if (al_at(ea, 0) == 2) {
                (if al_truthy(&(xcl_global_p(al_at(ea, 2)))) { (al_at(ea, 1) == 0) } else { None })
            } else {
                None
            };
            let ok_v = ((xcl_k(sv) == 1) || (xcl_k(sv) == 6));
            if (!al_truthy(&(ok_m))) {
                cons(st, vec!["lock xadd must target a public GLOBAL address"])
            } else if (!al_truthy(&(ok_v))) {
                cons(st, vec!["lock xadd operand must be a public scalar"])
            } else {
                xcl_finish(st, vec_set(ins, 4, None), 1, av, None)
            }
        } else {
            cons(st, vec![concat("unmodeled op 21: ", txt)])
        }
    } else if (op == 22) {
        if (!((pk == 5) || (pk == 6))) {
            cons(st, vec!["writeback stp/ldp is only permitted in shims"])
        } else {
            xcl_shim_step_a64_pair(st, ins, pol, arch)
        }
    } else if (op == 23) {
        if (!(pk == 6)) {
            cons(st, vec!["ldaxr/stlxr is only permitted in slow trampolines"])
        } else {
            let rn = head(al_at(ins, 3));
            let bv = xcl_rv(st, rn);
            let sv = (if pairp(tail(al_at(ins, 3))) { xcl_rv(st, head(tail(al_at(ins, 3)))) } else { 1 });
            let ok_v = ((xcl_k(sv) == 1) || (xcl_k(sv) == 6));
            if (!al_truthy(&(xcl_global_p(bv)))) {
                cons(st, vec!["ldaxr/stlxr must target a public GLOBAL address"])
            } else if (!al_truthy(&(ok_v))) {
                cons(st, vec!["stlxr operand must be a public scalar"])
            } else {
                xcl_finish(st, vec_set(ins, 4, None), 1, av, None)
            }
        }
    } else if (op == 24) {
        if (pk < 4) {
            cons(st, vec!["ldar/ldarb is only permitted in shims"])
        } else {
            let fe = xcl_a64_frame_err(st, ins, av);
            let ml = xcl_mload_ex(st, ins, None, pol, arch);
            let lv = head(ml);
            let err = (if al_truthy(&(fe)) { fe } else { tail(ml) });
            let e0 = (if err.is_none() { None } else { vec![err] });
            xcl_finish(st, vec_set(ins, 4, None), (if (lv == -1) { 1 } else { lv }), av, e0)
        }
    } else {
        cons(st, vec![concat("unmodeled shim op ", op.to_string())])
    }
}

/// Execute AArch64 64-bit GPR `stp-pre` (dir=2) or `ldp-post` (dir=1) using exact raw `(vec rt rt2)` in `ins[10]`,
/// enforcing 16-byte SP alignment, exact `xzr` (`31`) slot mapping, and frame / caller-stack-arg bounds.
// local
fn xcl_shim_step_a64_pair(st: Val, ins: Val, pol: Val, arch: String) -> Val {
    let mem = al_at(ins, 4);
    let dir = al_at(mem, 4);
    let imm = al_at(ins, 9);
    let pair = al_at(ins, 10);
    let pk = al_at(pol, 0);
    let sp = xcl_rv(st, 31);
    if (!(vecp(pair) && (al_at(mem, 0) == 31) && (xcl_k(sp) == 5) && (xcl_splo(sp) == xcl_sphi(sp)))) {
        cons(st, vec!["writeback stp/ldp with non-sp or untracked stack pointer"])
    } else {
        let cur = xcl_splo(sp);
        let nlo = al_wrap((cur + imm));
        let rt = al_at(pair, 0);
        let rt2 = al_at(pair, 1);
        if (!(((cur & 15) == 0) && ((nlo & 15) == 0) && (nlo <= 0))) {
            cons(st, vec!["writeback stp/ldp violates 16-byte SP alignment or entry_sp bound"])
        } else if (dir == 2) {
            if (imm >= 0) {
                cons(st, vec!["stp-pre must decrement sp"])
            } else {
                let st1 = xcl_set(st, 31, xcl_spv(nlo, nlo));
                let v0 = (if (rt == 31) { xcl_pv(0) } else { xcl_rv(st1, rt) });
                let v1 = (if (rt2 == 31) { xcl_pv(0) } else { xcl_rv(st1, rt2) });
                let r0 = xcl_store_ex(st1, vec![0, nlo, nlo], 8, v0, xcl_spv(nlo, nlo), pk);
                let r1 = xcl_store_ex(
                    head(r0),
                    vec![0, al_wrap((nlo + 8)), al_wrap((nlo + 8))],
                    8,
                    v1,
                    xcl_spv(nlo, nlo),
                    pk
                );
                let e0 = (if tail(r0).is_none() { None } else { vec![tail(r0)] });
                let e1 = (if tail(r1).is_none() { e0 } else { cons(tail(r1), e0) });
                cons(head(r1), e1)
            }
        } else {
            let rd_ok = if (imm > 0) {
                if (al_wrap((cur + 16)) <= 0) {
                    true
                } else {
                    xcl_shim_stack_arg_ok_p(arch, pol, cur, al_wrap((cur + 16)))
                }
            } else {
                None
            };
            if (!al_truthy(&(rd_ok))) {
                cons(st, vec!["ldp-post reads outside frame/stack-arg window or has non-positive imm"])
            } else {
                let in_arg = (al_wrap((cur + 16)) > 0);
                let v0a = (if al_truthy(&(in_arg)) { 1 } else { xcl_load_ex(st, vec![0, cur, cur], 8, None, pk) });
                let v1a = if al_truthy(&(in_arg)) {
                    1
                } else {
                    xcl_load_ex(st, vec![0, al_wrap((cur + 8)), al_wrap((cur + 8))], 8, None, pk)
                };
                let v0 = (if ((xcl_k(v0a) == 6) && (!(pk == 6))) { 1 } else { v0a });
                let v1 = (if ((xcl_k(v1a) == 6) && (!(pk == 6))) { 1 } else { v1a });
                let st1 = (if (rt == 31) { st } else { xcl_set(st, rt, v0) });
                let st2 = (if (rt2 == 31) { st1 } else { xcl_set(st1, rt2, v1) });
                cons(xcl_set(xcl_set(st2, 31, xcl_spv(nlo, nlo)), 81, -1), None)
            }
        }
    }
}

/// Decode x86-64 `%gs:`-prefixed 64-bit `[disp32]` `mov` / `movq` (`89`, `8b`, `c7`) as shim op `20`, or fail closed.
/// Rejects `0x66`/`0xF0`/`0xF2`/`0xF3` prefixes, non-REX.W partial-width forms, and any register base/index.
pub fn xcl_x86_gs_dec(code: String, p0: i64, q: i64, end: i64, pf: i64, rex: i64, b: i64) -> Val {
    if (!(pf == 8)) {
        xcl_bad(al_wrap((al_wrap((q - p0)) + 1)), "forbidden extra prefix with %gs:")
    } else if ((rex & 8) == 0) {
        xcl_bad(al_wrap((al_wrap((q - p0)) + 1)), "non-64-bit %gs: mov (REX.W required)")
    } else if (!((b == 137) || (b == 139) || (b == 199))) {
        xcl_bad(al_wrap((al_wrap((q - p0)) + 1)), "unmodeled %gs:-prefixed instruction")
    } else {
        let mr = xcl_modrm(code, al_wrap((q + 1)), end, rex);
        if (mr.is_none() || (al_at(mr, 1) == 3)) {
            xcl_bad(0, "truncated or register %gs: mov")
        } else {
            let isz = (if (b == 199) { 4 } else { 0 });
            let ip = al_wrap((al_wrap((q + 1)) + al_at(mr, 0)));
            let n = al_wrap((al_wrap((ip - p0)) + isz));
            let gk = al_at(mr, 2);
            let m = al_at(mr, 4);
            if (al_wrap((ip + isz)) > end) {
                xcl_bad(0, "truncated")
            } else if (!((al_at(m, 0) == -1) && (al_at(m, 1) == -1))) {
                xcl_bad(n, "%gs: mov must use absolute [disp32] addressing")
            } else if ((b == 199) && (!((gk & 7) == 0))) {
                xcl_bad(n, "unmodeled %gs: C7")
            } else if (b == 139) {
                xcl_ins(n, 20, vec![gk], None, xcl_memw(m, 8, 1), -1, "mov %gs:,r")
            } else if (b == 137) {
                xcl_ins(n, 20, None, vec![gk], xcl_memw(m, 8, 2), -1, "mov r,%gs:")
            } else {
                vec_set(xcl_ins(n, 20, None, None, xcl_memw(m, 8, 2), -1, "movq imm,%gs:"), 9, xcl_s32(code, ip))
            }
        }
    }
}

/// Decode x86-64 64-bit `lock xadd` (`f0 REX.W 0f c1 /r`) as shim op `21`, or fail closed.
pub fn xcl_x86_lock_dec(code: String, p0: i64, q: i64, end: i64, pf: i64, rex: i64) -> Val {
    if (!(pf == 16)) {
        xcl_bad(al_wrap((al_wrap((q - p0)) + 1)), "forbidden extra prefix with lock")
    } else if ((rex & 8) == 0) {
        xcl_bad(al_wrap((al_wrap((q - p0)) + 1)), "non-64-bit lock xadd (REX.W required)")
    } else if ((al_wrap((q + 1)) >= end) ||
        (!(al_at(code, q) == 15)) ||
        (!(al_at(code, al_wrap((q + 1))) == 193))) {
        xcl_bad(al_wrap((al_wrap((q - p0)) + 1)), "unmodeled lock-prefixed instruction")
    } else {
        let mr = xcl_modrm(code, al_wrap((q + 2)), end, rex);
        if (mr.is_none() || (al_at(mr, 1) == 3)) {
            xcl_bad(0, "truncated or register lock xadd")
        } else {
            let n = al_wrap((al_wrap((q - p0)) + al_wrap((2 + al_at(mr, 0)))));
            let gk = al_at(mr, 2);
            let m = al_at(mr, 4);
            xcl_ins(n, 21, vec![gk, 80], cons(gk, xcl_mregs(m)), xcl_memw(m, 8, 0), -1, "lock xadd")
        }
    }
}

