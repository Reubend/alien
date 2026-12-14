# [Alien pure view (python) | 36 fns, 0 structs | 0 effectful]
from __future__ import annotations
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))
def al_truthy(x): return x is not None and x is not False  # only nil is false (0, "", [] are true)
def al_bool(x): return True if x else None  # Alien predicates return True or None (nil)
def al_num_eq(a, b): return type(a) is type(b) and type(a) in (int, float) and a == b  # =: strict numeric equality (bool != int, int != float)
def al_eq(a, b):  # eq: identity (integers by value; bool != int, int != float); returns True or None
    if a is b: return True
    if (a is None or a is False) and (b is None or b is False): return True
    return True if (type(a) is int and type(b) is int and a == b) else None
def al_equal(a, b):  # equal: structural (bool != int, int != float, NaN != NaN, type-exact dict keys); returns True or None
    if (a is None or a is False) and (b is None or b is False): return True
    if type(a) is not type(b): return None
    if type(a) is float: return True if a == b else None
    if isinstance(a, (list, tuple)): return True if len(a) == len(b) and all(al_equal(x, y) is True for x, y in zip(a, b)) else None
    if isinstance(a, dict):
        if len(a) != len(b): return None
        bm = {(type(bk), bk): (bk, bv) for bk, bv in b.items()}
        for k, v in a.items():
            hit = bm.get((type(k), k))
            if hit is None or al_equal(k, hit[0]) is not True or al_equal(v, hit[1]) is not True: return None
        return True
    if hasattr(a, "__dataclass_fields__"): return True if all(al_equal(getattr(a, f), getattr(b, f)) is True for f in a.__dataclass_fields__) else None
    return True if (a is b or a == b) else None
def al_at(v, i):  # at: string -> byte code; negative i counts from the end (out of range raises as for vec; a list `at` yields nil)
    if v is None: return None
    return v.encode("utf-8", "surrogateescape")[i] if isinstance(v, str) else v[i]
def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count
    return 0 if v is None else (len(v.encode("utf-8", "surrogateescape")) if isinstance(v, str) else len(v))
def al_sub(s, i, j):  # sub: byte-string slice; bytes that are not valid UTF-8 are kept as surrogate escapes
    if not isinstance(s, str): return s[i:j]
    return s.encode("utf-8", "surrogateescape")[i:j].decode("utf-8", "surrogateescape")
def al_map_get_or(m, k, d):  # preserves nil values when key is present
    if not isinstance(m, dict): raise TypeError("map-get-or: expected map")
    return m[k] if k in m else d
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Table of the 8 zero-copy C-ABI crypto exports: (c-sym fast-rt alien-export aead12-p).
def xcl_shim_ops():
    return [
        ["alien_aes128_gcm_seal", "rt_zc_aes128_gcm_seal_ctx", "crypto_cabi/alien-aes128-gcm-seal", True],
        ["alien_aes128_gcm_open", "rt_zc_aes128_gcm_open_ctx", "crypto_cabi/alien-aes128-gcm-open", True],
        ["alien_aes256_gcm_seal", "rt_zc_aes256_gcm_seal_ctx", "crypto_cabi/alien-aes256-gcm-seal", True],
        ["alien_aes256_gcm_open", "rt_zc_aes256_gcm_open_ctx", "crypto_cabi/alien-aes256-gcm-open", True],
        [
            "alien_chacha20_poly1305_seal",
            "rt_zc_chacha20_poly1305_seal_ctx",
            "crypto_cabi/alien-chacha20-poly1305-seal",
            True
        ],
        [
            "alien_chacha20_poly1305_open",
            "rt_zc_chacha20_poly1305_open_ctx",
            "crypto_cabi/alien-chacha20-poly1305-open",
            True
        ],
        ["alien_sha256", "rt_zc_sha256_raw", "crypto_cabi/alien-sha256", None],
        ["alien_hmac_sha256", "rt_zc_hmac_sha256_raw", "crypto_cabi/alien-hmac-sha256", None]
    ]

# Look up an entry in `xcl-shim-ops` by base C symbol name, or nil.
# local
def xcl_shim_op_find(tbl, base: str):
    if (tbl is None):
        return None
    elif al_equal(caar(tbl), base):
        return head(tbl)
    else:
        return xcl_shim_op_find(tail(tbl), base)

# Resolve shim policy (vec pk 0 op-row) for a C-ABI shim or AArch64 TC helper, or nil.
def xcl_shim_policy(arch: str, name: str):
    if (al_equal(arch, "aarch64") and
        (al_equal(name, "__xa_a64_tramp_tc_save") or al_equal(name, "__xa_a64_tramp_tc_rest"))):
        return [7, 0, None]
    elif ((al_len(name) > 11) and al_equal(al_sub(name, 0, 11), "xa_lf_fast_")):
        row = xcl_shim_op_find(xcl_shim_ops(), al_sub(name, 11, al_len(name)))
        if (row is None):
            return None
        else:
            return [5, 0, row]
    elif ((al_len(name) > 11) and al_equal(al_sub(name, 0, 11), "xa_lf_slow_")):
        row = xcl_shim_op_find(xcl_shim_ops(), al_sub(name, 11, al_len(name)))
        if (row is None):
            return None
        else:
            return [6, 0, row]
    else:
        row = xcl_shim_op_find(xcl_shim_ops(), name)
        if (row is None):
            return None
        else:
            return [4, 0, row]

# List of all C-ABI shim symbol names (plus AArch64 TC helpers) for default `--ct-leaf` discovery.
def xcl_shim_known_names(arch: str):
    return xcl_shim_known_loop(xcl_shim_ops(), (["__xa_a64_tramp_tc_save", "__xa_a64_tramp_tc_rest"] if al_equal(arch, "aarch64") else None))

# Accumulate `(base xa_lf_fast_<base> xa_lf_slow_<base>)` for every row of `xcl-shim-ops`.
# local
def xcl_shim_known_loop(rows, acc):
    if (rows is None):
        return acc
    else:
        b = caar(rows)
        return xcl_shim_known_loop(tail(rows), cons(b, cons(("xa_lf_fast_" + b), cons(("xa_lf_slow_" + b), acc))))

# True when `v` is a `GLOBAL` pointer (plain `27` or catch-tagged `27 + 64*(ci+1)`).
def xcl_global_p(v: int) -> bool:
    return al_bool(al_num_eq((v & 63), 27))

# Extract catch-handler instruction index from a catch-tagged `GLOBAL(ci)`, or -1 if untagged.
def xcl_global_ci(v: int) -> int:
    if (al_truthy(xcl_global_p(v)) and (v > 27)):
        return al_wrap(((v >> 6) - 1))
    else:
        return -1

# Tag `GLOBAL` with catch-handler instruction index `ci` (`ci >= 0`).
def xcl_global_with_ci(ci: int) -> int:
    return al_wrap((27 + al_wrap((64 * al_wrap((ci + 1))))))

# Build a section-scoped reverse map `(addr -> sym-name | 'dup)` over executable symbols in section `want-shndx`
# (or all executable sections when `want-shndx < 0` on linked ELFs). Collisions record `'dup` fail-closed.
def xcl_addr_sym_map_sec(syms, want_shndx: int):
    return xcl_addr_sym_loop(map_keys(syms), syms, want_shndx, {})

# Backwards-compatible wrapper over `xcl-addr-sym-map-sec` without section filtering.
def xcl_addr_sym_map(syms):
    return xcl_addr_sym_map_sec(syms, -1)

# Fold helper for `xcl-addr-sym-map-sec`.
# local
def xcl_addr_sym_loop(ks, syms, want_shndx: int, acc):
    if (ks is None):
        return acc
    else:
        nm = head(ks)
        e = syms.get(nm)
        ok = (
            vecp(e) and
            (
                al_bool((want_shndx < 0)) or
                (al_bool((al_len(e) > 3)) and al_bool(al_num_eq(al_at(e, 3), want_shndx)))
            )
        )
        if (not al_truthy(ok)):
            return xcl_addr_sym_loop(tail(ks), syms, want_shndx, acc)
        else:
            a = al_at(e, 1)
            prev = acc.get(a)
            nv = (nm if (prev is None) else (nm if al_equal(prev, nm) else sym("dup")))
            return xcl_addr_sym_loop(tail(ks), syms, want_shndx, map_put(acc, a, nv))

# Find section index matching `name` in ELF section header string table with strict bounds checking, or -1.
# local
def xcl_find_sec_named(s: str, shoff: int, shnum: int, shstr_off: int, i: int, name: str) -> int:
    if (i >= shnum):
        return -1
    else:
        noff = bytes_u32_at(s, al_wrap((shoff + al_wrap((i * 64)))))
        p = al_wrap((shstr_off + noff))
        if ((noff >= 0) and (p < al_len(s)) and al_equal(xcl_cstr(s, p), name)):
            return i
        else:
            return xcl_find_sec_named(s, shoff, shnum, shstr_off, al_wrap((i + 1)), name)

# Collect ALL `.rela.text` relocation records for `ET_REL` validation and catch-handler discovery:
# returns `(vec etype text-idx relas)` where each entry in `relas` is
# `(vec r-off r-type sym-type sym-shndx sym-val addend)` (or `'bad` on truncated/overflowing fields).
def xcl_elf_text_relas(s: str, shoff: int, shnum: int, etype: int):
    shstr_idx = bytes_u16_at(s, 62)
    if ((shstr_idx <= 0) or (shstr_idx >= shnum)):
        return [etype, -1, None]
    else:
        shstr_sh = xcl_shdr(s, shoff, shstr_idx)
        shstr_off = al_at(shstr_sh, 3)
        text_idx = xcl_find_sec_named(s, shoff, shnum, shstr_off, 0, ".text")
        rela_idx = xcl_find_sec_named(s, shoff, shnum, shstr_off, 0, ".rela.text")
        sym_idx = xcl_find_symtab(s, shoff, 0, shnum)
        if ((text_idx < 0) or (rela_idx < 0) or (sym_idx < 0)):
            return [etype, text_idx, None]
        else:
            rsh = xcl_shdr(s, shoff, rela_idx)
            ssh = xcl_shdr(s, shoff, sym_idx)
            roff = al_at(rsh, 3)
            rsz = al_at(rsh, 4)
            soff = al_at(ssh, 3)
            ssz = al_at(ssh, 4)
            if ((roff < 0) or
                (rsz < 0) or
                (al_wrap((roff + rsz)) > al_len(s)) or
                (soff < 0) or
                (ssz < 0) or
                (al_wrap((soff + ssz)) > al_len(s))):
                return [etype, text_idx, sym("bad")]
            else:
                return [
                    etype,
                    text_idx,
                    xcl_elf_rela_loop(s, roff, al_wrap((rsz // 24)), soff, al_wrap((ssz // 24)), 0, None)
                ]

# Scan every `.rela.text` entry safely using `bytes-u32-at` (`r_type`, `r_sym`) and signed `bytes-i64-at` (`r_addend`).
# local
def xcl_elf_rela_loop(s: str, roff: int, rn: int, soff: int, sn: int, i: int, acc):
    if (i >= rn):
        return reverse(acc)
    else:
        e = al_wrap((roff + al_wrap((i * 24))))
        off = bytes_u64_at(s, e)
        rt = bytes_u32_at(s, al_wrap((e + 8)))
        si = bytes_u32_at(s, al_wrap((e + 12)))
        addend = bytes_i64_at(s, al_wrap((e + 16)))
        if (not (al_truthy(fixnump(off)) and
            al_truthy(fixnump(addend)) and
            (off >= 0) and
            (si >= 0) and
            (si < sn))):
            return xcl_elf_rela_loop(s, roff, rn, soff, sn, al_wrap((i + 1)), cons([-1, rt, -1, -1, 0, 0], acc))
        else:
            se = al_wrap((soff + al_wrap((si * 24))))
            st_type = (al_at(s, al_wrap((se + 4))) & 15)
            st_shndx = bytes_u16_at(s, al_wrap((se + 6)))
            st_val = bytes_u64_at(s, al_wrap((se + 8)))
            if (not al_truthy(fixnump(st_val))):
                return xcl_elf_rela_loop(s, roff, rn, soff, sn, al_wrap((i + 1)), cons([off, rt, -1, -1, 0, 0], acc))
            else:
                return xcl_elf_rela_loop(s, roff, rn, soff, sn, al_wrap((i + 1)), cons([off, rt, st_type, st_shndx, st_val, addend], acc))

# Find the instruction index containing byte offset `rel-off` (`0 <= rel-off < size`), or -1.
# local
def xcl_find_ins_at_off(im, n: int, rel_off: int, i: int) -> int:
    if (i >= n):
        return -1
    else:
        ins = im.get(i)
        ioff = al_at(ins, 11)
        ilen = al_at(ins, 0)
        if ((rel_off >= ioff) and (rel_off < al_wrap((ioff + ilen)))):
            return i
        else:
            return xcl_find_ins_at_off(im, n, rel_off, al_wrap((i + 1)))

# Validate EVERY `.rela.text` relocation overlapping `[addr, addr + size)` in an `ET_REL` object (fail closed on any
# branch/call relocation, symbol-targeted relocation, or unexpected type) and extract intra-function catch leaders
# for slow shims (`pk == 6`). Returns `(vec catch-map catch-leaders errs)`.
def xcl_shim_check_relas(rel_info, im, om, n: int, addr: int, size: int, arch: str, pk: int, asym):
    if ((rel_info is None) or (not vecp(rel_info))):
        return [{}, None, None]
    else:
        etype = al_at(rel_info, 0)
        text_idx = al_at(rel_info, 1)
        relas = al_at(rel_info, 2)
        if (not al_num_eq(etype, 1)):
            return [{}, None, None]
        elif al_eq(relas, sym("bad")):
            return [{}, None, [": corrupt .rela.text section in ET_REL object"]]
        else:
            return xcl_shim_rela_loop(relas, text_idx, im, om, n, addr, al_wrap((addr + size)), arch, pk, asym, {}, None, None)

# Fold `.rela.text` records overlapping `[addr, end)`, validating each relocation and building `(cm leaders errs)`.
# local
def xcl_shim_rela_loop(relas, text_idx: int, im, om, n: int, addr: int, end: int, arch: str, pk: int, asym, cm, leaders, errs):
    if (relas is None):
        return [cm, leaders, reverse(errs)]
    else:
        r = head(relas)
        roff = al_at(r, 0)
        rt = al_at(r, 1)
        st_ty = al_at(r, 2)
        st_sh = al_at(r, 3)
        st_val = al_at(r, 4)
        addend = al_at(r, 5)
        if (roff < 0):
            return xcl_shim_rela_loop(tail(relas), text_idx, im, om, n, addr, end, arch, pk, asym, cm, leaders, cons(": malformed .rela.text entry (out-of-range offset/sym/addend)", errs))
        elif ((roff < addr) or (roff >= end)):
            return xcl_shim_rela_loop(tail(relas), text_idx, im, om, n, addr, end, arch, pk, asym, cm, leaders, errs)
        else:
            ii = xcl_find_ins_at_off(im, n, al_wrap((roff - addr)), 0)
            ins = (im.get(ii) if (ii >= 0) else None)
            op = (-1 if (ins is None) else al_at(ins, 1))
            mem = (None if (ins is None) else al_at(ins, 4))
            a64 = al_equal(arch, "aarch64")
            kind_ok = (
                (
                    (
                        (al_bool(al_num_eq(rt, 275)) or al_bool(al_num_eq(rt, 277))) and
                        (al_bool(al_num_eq(op, 12)) or (al_bool(al_num_eq(op, 11)) or al_bool(al_num_eq(op, 1))))
                    )
                    if al_truthy(a64)
                    else (
                        al_bool(al_num_eq(rt, 2)) and
                        (
                            (al_bool(al_num_eq(op, 0)) or (al_bool(al_num_eq(op, 1)) or al_bool(al_num_eq(op, 12)))) and
                            (al_bool((not (mem is None))) and al_bool(al_num_eq(al_at(mem, 0), -2)))
                        )
                    )
                )
                if al_num_eq(st_ty, 3)
                else None
            )
            if (not al_truthy(kind_ok)):
                return xcl_shim_rela_loop(tail(relas), text_idx, im, om, n, addr, end, arch, pk, asym, cm, leaders, cons(
                    ("+0x" + xcl_hex(al_wrap((roff - addr))) + ": forbidden or unmodeled .rela.text relocation (type " + str(rt) + ", sym-type " + str(st_ty) + ") on op " + str(op)),
                    errs
                ))
            elif al_num_eq(st_sh, text_idx):
                tgt = (al_wrap((st_val + addend)) if al_truthy(a64) else al_wrap((al_wrap((st_val + addend)) + 4)))
                tnm = (None if (asym is None) else asym.get(tgt))
                in_fn = (al_bool((tgt > addr)) and al_bool((tgt < end)))
                ti = (om.get(al_wrap((tgt - addr))) if al_truthy(in_fn) else None)
                if (not al_num_eq(pk, 6)):
                    return xcl_shim_rela_loop(tail(relas), text_idx, im, om, n, addr, end, arch, pk, asym, cm, leaders, cons(
                        ("+0x" + xcl_hex(al_wrap((roff - addr))) + ": .text relocation forbidden outside slow shim"),
                        errs
                    ))
                elif (al_truthy(in_fn) and (not (ti is None))):
                    return xcl_shim_rela_loop(tail(relas), text_idx, im, om, n, addr, end, arch, pk, asym, map_put(cm, ii, ti), (leaders if al_truthy(member(ti, leaders)) else cons(ti, leaders)), errs)
                elif al_equal(tnm, "rt_bad_ret"):
                    return xcl_shim_rela_loop(tail(relas), text_idx, im, om, n, addr, end, arch, pk, asym, cm, leaders, errs)
                else:
                    return xcl_shim_rela_loop(tail(relas), text_idx, im, om, n, addr, end, arch, pk, asym, cm, leaders, cons(
                        ("+0x" + xcl_hex(al_wrap((roff - addr))) + ": unallowlisted .text relocation target 0x" + xcl_hex(tgt)),
                        errs
                    ))
            else:
                return xcl_shim_rela_loop(tail(relas), text_idx, im, om, n, addr, end, arch, pk, asym, cm, leaders, errs)

# True when `pol` describes a 12-argument AEAD fast or slow shim (with caller stack arguments).
def xcl_shim_aead12_p(pol) -> bool:
    pk = al_at(pol, 0)
    return (
        (
            (nth(3, al_at(pol, 2)) if (not (al_at(pol, 2) is None)) else None)
            if (al_len(pol) > 2)
            else None
        )
        if (al_num_eq(pk, 5) or al_num_eq(pk, 6))
        else None
    )

# True when an incoming stack-arg read over `[lo, end)` is inside the exact 12-arg caller window.
def xcl_shim_stack_arg_ok_p(arch: str, pol, lo: int, end: int) -> bool:
    if (not al_truthy(xcl_shim_aead12_p(pol))):
        return None
    elif al_equal(arch, "aarch64"):
        return (
            al_bool((lo >= 0)) and
            (
                al_bool((end <= 32)) and
                (
                    al_bool(al_num_eq((lo & 7), 0)) and
                    (al_bool(al_num_eq(al_wrap((end - lo)), 8)) or al_bool(al_num_eq(al_wrap((end - lo)), 16)))
                )
            )
        )
    else:
        return (
            al_bool((lo >= 8)) and
            (
                al_bool((end <= 56)) and
                (al_bool(al_num_eq((lo & 7), 0)) and al_bool(al_num_eq(al_wrap((end - lo)), 8)))
            )
        )

# Check whether an external branch (`op` in 3..5) to symbol `tnm` is exact-allowlisted for `pol`.
# Returns -2 (allowed external transfer checking balanced sp + zero secrets), -3 (noreturn trap), or -1 (reject).
def xcl_shim_ext_branch_kind(pol, op: int, tnm) -> int:
    pk = al_at(pol, 0)
    row = (al_at(pol, 2) if (al_len(pol) > 2) else None)
    if ((tnm is None) or (not stringp(tnm)) or (pk < 4)):
        return -1
    elif (al_num_eq(pk, 4) and
        (al_num_eq(op, 3) or al_num_eq(op, 4)) and
        (not (row is None)) and
        al_equal(tnm, ("xa_lf_slow_" + nth(0, row)))):
        return -2
    elif (al_num_eq(pk, 5) and
        al_num_eq(op, 5) and
        (not (row is None)) and
        (not al_truthy(nth(3, row))) and
        al_equal(tnm, nth(1, row))):
        return -2
    elif (al_num_eq(pk, 6) and al_equal(tnm, "rt_err_catch_depth")):
        return -3
    else:
        return -1

# Check whether a direct `call`/`bl` to symbol `tnm` is exact-allowlisted for `pol`, returning its summary tag or nil.
def xcl_shim_call_kind(arch: str, pol, tnm):
    pk = al_at(pol, 0)
    row = (al_at(pol, 2) if (al_len(pol) > 2) else None)
    if ((tnm is None) or (not stringp(tnm))):
        return None
    elif (al_num_eq(pk, 5) and
        (not (row is None)) and
        al_truthy(nth(3, row)) and
        al_equal(tnm, nth(1, row))):
        return sym("rt-zc")
    elif (not al_num_eq(pk, 6)):
        return None
    elif (al_equal(tnm, "rt_lib_enter") or al_equal(tnm, "rt_lib_attach_tc")):
        return sym("tc-init")
    elif (al_equal(arch, "aarch64") and al_equal(tnm, "__xa_a64_tramp_tc_save")):
        return sym("tc-save")
    elif (al_equal(arch, "aarch64") and al_equal(tnm, "__xa_a64_tramp_tc_rest")):
        return sym("tc-rest")
    elif (al_equal(tnm, "rt_ffi_u64_to_val") or
        al_equal(tnm, "rt_ffi_i64_to_val") or
        al_equal(tnm, "rt_ffi_val_to_i64")):
        return sym("ffi-box")
    elif ((not (row is None)) and al_equal(tnm, nth(2, row))):
        return sym("export")
    elif (al_equal(tnm, "rt_ffi_cleanup_unwind") or
        al_equal(tnm, "rt_ffi_set_last_err_val") or
        al_equal(tnm, "rt_arena_unwind_to_depth")):
        return sym("cleanup")
    else:
        return None

# Check TC-free register discipline on `pk in {4, 5}`: forbid ALL reads, writes, or memory references of
# `r15` (x86-64) or `x28`/`x18` (AArch64). Invoked centrally in `xcl-walk` for every instruction.
def xcl_shim_tc_reg_err(arch: str, pk: int, ins):
    if (not (al_num_eq(pk, 4) or al_num_eq(pk, 5))):
        return None
    else:
        mem = al_at(ins, 4)
        mregs = (None if (mem is None) else xcl_mregs(mem))
        all = xav_append_fast(al_at(ins, 2), xav_append_fast(al_at(ins, 3), mregs))
        if al_equal(arch, "aarch64"):
            if (al_truthy(member(28, all)) or al_truthy(member(18, all))):
                return "TC-free shim must not read or write x28/x18"
            else:
                return None
        elif al_truthy(member(15, all)):
            return "TC-free shim must not read or write r15"
        else:
            return None

# Check callee register-preservation contract on `pk == 7` (`__xa_a64_tramp_tc_{save,rest}`):
# may write ONLY `x16`, `x17`, and `flags (80)` (preserving x0..x15, x18..x30, sp, v0..v31).
def xcl_shim_tc_helper_err(pk: int, ins):
    if (not al_num_eq(pk, 7)):
        return None
    else:
        return xcl_shim_tc_helper_dsts(xav_append_fast(al_at(ins, 2), (None if (al_at(ins, 8) is None) else al_at(ins, 8))))

# Check every destination key in `ds` lies in `'(16 17 80)`.
# local
def xcl_shim_tc_helper_dsts(ds):
    if (ds is None):
        return None
    elif al_truthy(member(head(ds), [16, 17, 80])):
        return xcl_shim_tc_helper_dsts(tail(ds))
    else:
        return "TC save/restore helper must only write x16/x17/flags"

# Check whether falling off the end of symbol `sym` at `addr + size` is allowed (only `alien_<op>` -> `xa_lf_fast_<op>`).
def xcl_shim_fallthrough_ok_p(cx) -> bool:
    pol = cx.get("pol")
    pk = al_at(pol, 0)
    row = (al_at(pol, 2) if (al_len(pol) > 2) else None)
    asym = cx.get("asym")
    return (
        al_bool(al_num_eq(pk, 4)) and
        (
            al_bool((not (row is None))) and
            (
                al_bool((asym is None)) or
                al_equal(asym.get(al_wrap((cx.get("addr") + cx.get("size")))), ("xa_lf_fast_" + nth(0, row)))
            )
        )
    )

# Apply a caller-saved register clobber set (setting each key to `1` = public P) after an allowlisted call.
# local
def xcl_shim_clobber(st, ks):
    if (ks is None):
        return st
    else:
        return xcl_shim_clobber(xcl_set(st, head(ks), 1), tail(ks))

# Check that none of `ks` hold a secret (`2`) before an allowlisted shim call; returns error message or nil.
# local
def xcl_shim_check_pub_regs(st, ks, msg: str):
    if (ks is None):
        return None
    elif al_num_eq(xcl_rv(st, head(ks)), 2):
        return msg
    else:
        return xcl_shim_check_pub_regs(st, tail(ks), msg)

# All caller-saved GPRs + vector registers + flags for SysV x86-64 or AAPCS64.
# local
def xcl_shim_call_clob(a64: bool):
    if al_truthy(a64):
        return xav_append_fast(
            [0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 30, 80],
            xav_append_fast(xcl_range(32, 40, None), xcl_range(48, 64, None))
        )
    else:
        return xav_append_fast([0, 1, 2, 6, 7, 8, 9, 10, 11, 80], xcl_range(16, 80, None))

# Execute an allowlisted direct `call`/`bl` (`op == 18`) inside a fast or slow shim: returns `(cons st1 errs)`.
# Enforces exact 16B-aligned `sp <= 0`, zero secrets in ALL GPRs/vecs/stack, full 96B `ctx` init on `'rt-zc`,
# and exact `x28=TCB(11)` + bounded `[lo, lo+120) <= 0` on `'tc-save`/`'tc-rest`.
def xcl_shim_step_call(st, ins, cx):
    arch = cx.get("arch")
    a64 = al_equal(arch, "aarch64")
    ck = al_at(ins, 10)
    clob = xcl_shim_call_clob(a64)
    sp_k = (31 if al_truthy(a64) else 4)
    sp = xcl_rv(st, sp_k)
    sp_ok = (
        al_bool(al_num_eq(xcl_k(sp), 5)) and
        (
            al_bool(al_num_eq(xcl_splo(sp), xcl_sphi(sp))) and
            (
                al_bool((xcl_splo(sp) <= 0)) and
                al_bool(al_num_eq((xcl_splo(sp) & 15), (0 if al_truthy(a64) else 8)))
            )
        )
    )
    cs = xcl_sec_keys_c(st, map_keys(al_at(st, 1)), None)
    vec_ks = xcl_sec_keys(st, al_at(cx.get("av"), 2), None)
    gpr_ks = xcl_sec_keys(st, xcl_range(0, (31 if al_truthy(a64) else 16), [80]), None)
    e0 = (["call with untracked, positive, or misaligned stack pointer"] if (not al_truthy(sp_ok)) else (["secret left on stack across shim call"] if (not (cs is None)) else (["secret left in vector register across shim call"] if (not (vec_ks is None)) else (["secret left in GPR/flags across shim call"] if (not (gpr_ks is None)) else None))))
    if al_eq(ck, sym("rt-zc")):
        argk = (0 if al_truthy(a64) else 7)
        av = xcl_rv(st, argk)
        lo = (xcl_splo(av) if al_num_eq(xcl_k(av), 5) else 1)
        ctx_ok = (
            (
                (
                    (
                        al_bool((lo >= xcl_splo(sp))) and
                        (
                            al_bool((al_wrap((lo + 96)) <= 0)) and
                            (
                                al_bool(al_num_eq((lo & 3), 0)) and
                                al_bool((not al_num_eq(xcl_cjoin_range(st, xcl_ckey(lo), xcl_ckey(al_wrap((lo + 95))), 1), 2)))
                            )
                        )
                    )
                    if al_truthy(sp_ok)
                    else None
                )
                if al_num_eq(xcl_splo(av), xcl_sphi(av))
                else None
            )
            if al_num_eq(xcl_k(av), 5)
            else None
        )
        e1 = (
            e0
            if al_truthy(ctx_ok)
            else cons("untracked, out-of-frame, or uninitialized/secret 96B ctx passed to rt_zc_*", e0)
        )
        st1 = xcl_set(xcl_shim_clobber(st, clob), 0, 2)
        return cons(xcl_set(st1, 81, -1), e1)
    elif al_eq(ck, sym("tc-init")):
        st0 = xcl_set(xcl_shim_clobber(st, clob), 0, 11)
        st1 = (st0 if al_truthy(a64) else xcl_set(xcl_set(st0, 2, 43), 85, 1))
        return cons(xcl_set(st1, 81, -1), e0)
    elif (al_eq(ck, sym("tc-save")) or al_eq(ck, sym("tc-rest"))):
        sv = xcl_rv(st, 9)
        lo = (xcl_splo(sv) if al_num_eq(xcl_k(sv), 5) else 1)
        buf_ok = (
            (
                (
                    (
                        (
                            al_bool((lo >= xcl_sphi(sp))) and
                            (al_bool((al_wrap((lo + 120)) <= 0)) and al_bool(al_num_eq((lo & 7), 0)))
                        )
                        if al_truthy(sp_ok)
                        else None
                    )
                    if al_num_eq(xcl_splo(sv), xcl_sphi(sv))
                    else None
                )
                if al_num_eq(xcl_k(sv), 5)
                else None
            )
            if al_num_eq(xcl_rv(st, 28), 11)
            else None
        )
        rest_ok = (
            True
            if al_eq(ck, sym("tc-save"))
            else (
                al_bool((not al_num_eq(xcl_cjoin_range(st, xcl_ckey(lo), xcl_ckey(al_wrap((lo + 119))), 1), 2)))
                if al_truthy(buf_ok)
                else None
            )
        )
        e1 = (cons("invalid x28 (must be TCB) or out-of-frame/unaligned x9 save buffer", e0) if (not al_truthy(buf_ok)) else (cons("uninitialized or secret save buffer passed to __xa_a64_tramp_tc_rest", e0) if (not al_truthy(rest_ok)) else e0))
        st0 = (
            xcl_cstore(st, xcl_ckey(lo), xcl_ckey(al_wrap((lo + 119))), lo, al_wrap((lo + 120)), 1, True)
            if (al_eq(ck, sym("tc-save")) and al_truthy(buf_ok))
            else st
        )
        st1 = xcl_shim_clobber(st0, [16, 17, 30, 80])
        return cons(xcl_set(st1, 81, -1), e1)
    elif (al_eq(ck, sym("ffi-box")) or al_eq(ck, sym("cleanup")) or al_eq(ck, sym("export"))):
        return cons(xcl_set(xcl_shim_clobber(st, clob), 81, -1), e0)
    else:
        return cons(st, cons("unallowlisted call target in shim", e0))

# Propagate post-call throwing state to the active slow-shim catch handler recorded in `st[86]`.
def xcl_shim_prop_catch(cx, i: int, ins, st_post):
    pol = cx.get("pol")
    pk = al_at(pol, 0)
    ck = al_at(ins, 10)
    ci = xcl_rv(st_post, 86)
    if (not (al_num_eq(pk, 6) and
        al_truthy(member(ck, [sym("ffi-box"), sym("export"), sym("cleanup")])) and
        (ci >= 0))):
        return cx
    else:
        a64 = al_equal(cx.get("arch"), "aarch64")
        tfp = al_map_get_or(al_at(st_post, 1), -1, 1)
        tsp = al_map_get_or(al_at(st_post, 1), -2, 1)
        if (not (al_num_eq(xcl_k(tfp), 5) and al_num_eq(xcl_k(tsp), 5))):
            return xcl_err(cx, i, "throwing call with untracked TCB_TRAP_FP/SP for catch handler")
        else:
            st0 = xcl_set(xcl_set(st_post, 0, 1), 81, -1)
            st1 = (st0 if al_truthy(a64) else xcl_set(xcl_set(st0, 5, tfp), 4, tsp))
            return xcl_prop(cx, ci, st1)

# Verify the exact 3-instruction linear `arch_prctl(ARCH_SET_GS, old_gs)` syscall sequence at index `i`:
# `mov $0x9e, %eax; mov $0x1001, %edi; syscall` with `rsi == OLD_GS (43)` and zero secrets.
# local
def xcl_shim_step_syscall(st, i: int, cx):
    im = cx.get("ins")
    lead = cx.get("lead")
    i1 = (im.get(al_wrap((i - 1))) if (i >= 1) else None)
    i2 = (im.get(al_wrap((i - 2))) if (i >= 2) else None)
    seq_ok = (
        al_bool((not (i1 is None))) and
        (
            al_bool((not (i2 is None))) and
            (
                al_bool((not (i in lead))) and
                (
                    al_bool((not (al_wrap((i - 1)) in lead))) and
                    (
                        al_bool(al_num_eq(al_at(i2, 1), 2)) and
                        (
                            al_equal(al_at(i2, 2), [0]) and
                            (
                                al_bool(al_num_eq(al_at(i2, 9), 158)) and
                                (
                                    al_bool(al_num_eq(al_at(i1, 1), 2)) and
                                    (
                                        al_equal(al_at(i1, 2), [7]) and
                                        (al_bool(al_num_eq(al_at(i1, 9), 4097)) and al_bool(al_num_eq(xcl_rv(st, 6), 43)))
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )
    )
    cs = xcl_sec_keys_c(st, map_keys(al_at(st, 1)), None)
    vs = xcl_sec_keys(st, al_at(cx.get("av"), 2), None)
    gs = xcl_sec_keys(st, xcl_range(0, 16, [80]), None)
    st1 = xcl_set(xcl_shim_clobber(st, [0, 1, 11, 80]), 85, 0)
    if (not al_truthy(seq_ok)):
        return cons(st1, ["syscall must be exact linear arch_prctl(ARCH_SET_GS, old_gs)"])
    elif ((not (cs is None)) or (not (vs is None)) or (not (gs is None))):
        return cons(st1, ["secret live across arch_prctl syscall"])
    else:
        return cons(xcl_set(st1, 81, -1), None)

# Execute a validated `%gs:[disp32]` load or store (`op == 20`) inside a slow trampoline (`pk == 6`).
# local
def xcl_shim_step_gs(st, ins, av):
    mem = al_at(ins, 4)
    dir = al_at(mem, 4)
    disp = al_at(mem, 2)
    ss = al_at(ins, 3)
    if (not al_num_eq(xcl_rv(st, 85), 1)):
        return cons(st, ["%gs: access when %gs.base is not proven to be TCB"])
    elif al_num_eq(dir, 1):
        lv = (11 if al_num_eq(disp, 0) else (19 if al_num_eq(disp, 208) else (al_map_get_or(al_at(st, 1), -1, 1) if al_num_eq(disp, 344) else (al_map_get_or(al_at(st, 1), -2, 1) if al_num_eq(disp, 352) else (27 if al_num_eq(disp, 360) else (43 if al_num_eq(disp, 70032) else 1))))))
        return xcl_finish(st, vec_set(ins, 4, None), lv, av, None)
    else:
        sv = (xcl_pv(al_at(ins, 9)) if (ss is None) else xcl_jkeys(st, ss, -1))
        r = xcl_store_ex(st, [2, disp, 11], 8, sv, xcl_rv(st, 4), 6)
        return cons(head(r), (None if (tail(r) is None) else [tail(r)]))

# Execute shim-only ops `19..24` (`push imm8`, `%gs:` mov, `wrgsbase`/`syscall`/`lock xadd`, AArch64 `stp-pre`/`ldp-post`,
# `ldaxr`/`stlxr`, `ldar`/`ldarb`). Fails closed whenever `pk` does not admit the opcode.
def xcl_shim_step_op(st, ins, i: int, cx):
    op = al_at(ins, 1)
    pol = cx.get("pol")
    pk = al_at(pol, 0)
    av = cx.get("av")
    arch = cx.get("arch")
    txt = al_at(ins, 6)
    if al_num_eq(op, 19):
        if (not al_num_eq(pk, 6)):
            return cons(st, ["push imm8 is only permitted in slow trampolines"])
        else:
            sp = xcl_rv(st, 4)
            if (not (al_num_eq(xcl_k(sp), 5) and al_num_eq(xcl_splo(sp), xcl_sphi(sp)))):
                return cons(st, ["push imm8 with untracked stack pointer"])
            else:
                o = al_wrap((xcl_splo(sp) - 8))
                return xcl_finish(
                    xcl_set(st, 4, xcl_spv(o, o)),
                    [0, 0, None, None, [4, -1, 0, 8, 2, 1], -1, "", None, None, 0, None, 0],
                    xcl_pv(al_at(ins, 9)),
                    av,
                    None
                )
    elif al_num_eq(op, 20):
        if (not al_num_eq(pk, 6)):
            return cons(st, ["TC-free shim must not access %gs:"])
        else:
            return xcl_shim_step_gs(st, ins, av)
    elif al_num_eq(op, 21):
        if (not al_num_eq(pk, 6)):
            return cons(st, ["TC-free shim must not execute wrgsbase/syscall/lock"])
        elif al_equal(txt, "syscall"):
            return xcl_shim_step_syscall(st, i, cx)
        elif al_equal(txt, "wrgsbase"):
            sv = xcl_rv(st, head(al_at(ins, 3)))
            if (not al_num_eq(sv, 43)):
                return cons(xcl_set(st, 85, 0), ["wrgsbase requires OLD_GS provenance from rt_lib_enter"])
            else:
                return cons(xcl_set(st, 85, 0), None)
        elif al_equal(txt, "rdgsbase"):
            return xcl_finish(st, vec_set(ins, 4, None), 43, av, None)
        elif al_equal(txt, "lock xadd"):
            mem = al_at(ins, 4)
            ea = xcl_ea(st, mem)
            sv = xcl_rv(st, head(al_at(ins, 3)))
            ok_m = (
                (al_bool(al_num_eq(al_at(ea, 1), 0)) if al_truthy(xcl_global_p(al_at(ea, 2))) else None)
                if al_num_eq(al_at(ea, 0), 2)
                else None
            )
            ok_v = (al_bool(al_num_eq(xcl_k(sv), 1)) or al_bool(al_num_eq(xcl_k(sv), 6)))
            if (not al_truthy(ok_m)):
                return cons(st, ["lock xadd must target a public GLOBAL address"])
            elif (not al_truthy(ok_v)):
                return cons(st, ["lock xadd operand must be a public scalar"])
            else:
                return xcl_finish(st, vec_set(ins, 4, None), 1, av, None)
        else:
            return cons(st, [("unmodeled op 21: " + txt)])
    elif al_num_eq(op, 22):
        if (not (al_num_eq(pk, 5) or al_num_eq(pk, 6))):
            return cons(st, ["writeback stp/ldp is only permitted in shims"])
        else:
            return xcl_shim_step_a64_pair(st, ins, pol, arch)
    elif al_num_eq(op, 23):
        if (not al_num_eq(pk, 6)):
            return cons(st, ["ldaxr/stlxr is only permitted in slow trampolines"])
        else:
            rn = head(al_at(ins, 3))
            bv = xcl_rv(st, rn)
            sv = (xcl_rv(st, head(tail(al_at(ins, 3)))) if pairp(tail(al_at(ins, 3))) else 1)
            ok_v = (al_bool(al_num_eq(xcl_k(sv), 1)) or al_bool(al_num_eq(xcl_k(sv), 6)))
            if (not al_truthy(xcl_global_p(bv))):
                return cons(st, ["ldaxr/stlxr must target a public GLOBAL address"])
            elif (not al_truthy(ok_v)):
                return cons(st, ["stlxr operand must be a public scalar"])
            else:
                return xcl_finish(st, vec_set(ins, 4, None), 1, av, None)
    elif al_num_eq(op, 24):
        if (pk < 4):
            return cons(st, ["ldar/ldarb is only permitted in shims"])
        else:
            fe = xcl_a64_frame_err(st, ins, av)
            ml = xcl_mload_ex(st, ins, None, pol, arch)
            lv = head(ml)
            err = (fe if al_truthy(fe) else tail(ml))
            e0 = (None if (err is None) else [err])
            return xcl_finish(st, vec_set(ins, 4, None), (1 if al_num_eq(lv, -1) else lv), av, e0)
    else:
        return cons(st, [("unmodeled shim op " + str(op))])

# Execute AArch64 64-bit GPR `stp-pre` (dir=2) or `ldp-post` (dir=1) using exact raw `(vec rt rt2)` in `ins[10]`,
# enforcing 16-byte SP alignment, exact `xzr` (`31`) slot mapping, and frame / caller-stack-arg bounds.
# local
def xcl_shim_step_a64_pair(st, ins, pol, arch: str):
    mem = al_at(ins, 4)
    dir = al_at(mem, 4)
    imm = al_at(ins, 9)
    pair = al_at(ins, 10)
    pk = al_at(pol, 0)
    sp = xcl_rv(st, 31)
    if (not (vecp(pair) and
        al_num_eq(al_at(mem, 0), 31) and
        al_num_eq(xcl_k(sp), 5) and
        al_num_eq(xcl_splo(sp), xcl_sphi(sp)))):
        return cons(st, ["writeback stp/ldp with non-sp or untracked stack pointer"])
    else:
        cur = xcl_splo(sp)
        nlo = al_wrap((cur + imm))
        rt = al_at(pair, 0)
        rt2 = al_at(pair, 1)
        if (not (al_num_eq((cur & 15), 0) and al_num_eq((nlo & 15), 0) and (nlo <= 0))):
            return cons(st, ["writeback stp/ldp violates 16-byte SP alignment or entry_sp bound"])
        elif al_num_eq(dir, 2):
            if (imm >= 0):
                return cons(st, ["stp-pre must decrement sp"])
            else:
                st1 = xcl_set(st, 31, xcl_spv(nlo, nlo))
                v0 = (xcl_pv(0) if al_num_eq(rt, 31) else xcl_rv(st1, rt))
                v1 = (xcl_pv(0) if al_num_eq(rt2, 31) else xcl_rv(st1, rt2))
                r0 = xcl_store_ex(st1, [0, nlo, nlo], 8, v0, xcl_spv(nlo, nlo), pk)
                r1 = xcl_store_ex(head(r0), [0, al_wrap((nlo + 8)), al_wrap((nlo + 8))], 8, v1, xcl_spv(nlo, nlo), pk)
                e0 = (None if (tail(r0) is None) else [tail(r0)])
                e1 = (e0 if (tail(r1) is None) else cons(tail(r1), e0))
                return cons(head(r1), e1)
        else:
            rd_ok = (
                (
                    True
                    if (al_wrap((cur + 16)) <= 0)
                    else xcl_shim_stack_arg_ok_p(arch, pol, cur, al_wrap((cur + 16)))
                )
                if (imm > 0)
                else None
            )
            if (not al_truthy(rd_ok)):
                return cons(st, ["ldp-post reads outside frame/stack-arg window or has non-positive imm"])
            else:
                in_arg = al_bool((al_wrap((cur + 16)) > 0))
                v0a = (1 if al_truthy(in_arg) else xcl_load_ex(st, [0, cur, cur], 8, None, pk))
                v1a = (
                    1
                    if al_truthy(in_arg)
                    else xcl_load_ex(st, [0, al_wrap((cur + 8)), al_wrap((cur + 8))], 8, None, pk)
                )
                v0 = (1 if (al_num_eq(xcl_k(v0a), 6) and (not al_num_eq(pk, 6))) else v0a)
                v1 = (1 if (al_num_eq(xcl_k(v1a), 6) and (not al_num_eq(pk, 6))) else v1a)
                st1 = (st if al_num_eq(rt, 31) else xcl_set(st, rt, v0))
                st2 = (st1 if al_num_eq(rt2, 31) else xcl_set(st1, rt2, v1))
                return cons(xcl_set(xcl_set(st2, 31, xcl_spv(nlo, nlo)), 81, -1), None)

# Decode x86-64 `%gs:`-prefixed 64-bit `[disp32]` `mov` / `movq` (`89`, `8b`, `c7`) as shim op `20`, or fail closed.
# Rejects `0x66`/`0xF0`/`0xF2`/`0xF3` prefixes, non-REX.W partial-width forms, and any register base/index.
def xcl_x86_gs_dec(code: str, p0: int, q: int, end: int, pf: int, rex: int, b: int):
    if (not al_num_eq(pf, 8)):
        return xcl_bad(al_wrap((al_wrap((q - p0)) + 1)), "forbidden extra prefix with %gs:")
    elif al_num_eq((rex & 8), 0):
        return xcl_bad(al_wrap((al_wrap((q - p0)) + 1)), "non-64-bit %gs: mov (REX.W required)")
    elif (not (al_num_eq(b, 137) or al_num_eq(b, 139) or al_num_eq(b, 199))):
        return xcl_bad(al_wrap((al_wrap((q - p0)) + 1)), "unmodeled %gs:-prefixed instruction")
    else:
        mr = xcl_modrm(code, al_wrap((q + 1)), end, rex)
        if ((mr is None) or al_num_eq(al_at(mr, 1), 3)):
            return xcl_bad(0, "truncated or register %gs: mov")
        else:
            isz = (4 if al_num_eq(b, 199) else 0)
            ip = al_wrap((al_wrap((q + 1)) + al_at(mr, 0)))
            n = al_wrap((al_wrap((ip - p0)) + isz))
            gk = al_at(mr, 2)
            m = al_at(mr, 4)
            if (al_wrap((ip + isz)) > end):
                return xcl_bad(0, "truncated")
            elif (not (al_num_eq(al_at(m, 0), -1) and al_num_eq(al_at(m, 1), -1))):
                return xcl_bad(n, "%gs: mov must use absolute [disp32] addressing")
            elif (al_num_eq(b, 199) and (not al_num_eq((gk & 7), 0))):
                return xcl_bad(n, "unmodeled %gs: C7")
            elif al_num_eq(b, 139):
                return xcl_ins(n, 20, [gk], None, xcl_memw(m, 8, 1), -1, "mov %gs:,r")
            elif al_num_eq(b, 137):
                return xcl_ins(n, 20, None, [gk], xcl_memw(m, 8, 2), -1, "mov r,%gs:")
            else:
                return vec_set(xcl_ins(n, 20, None, None, xcl_memw(m, 8, 2), -1, "movq imm,%gs:"), 9, xcl_s32(code, ip))

# Decode x86-64 64-bit `lock xadd` (`f0 REX.W 0f c1 /r`) as shim op `21`, or fail closed.
def xcl_x86_lock_dec(code: str, p0: int, q: int, end: int, pf: int, rex: int):
    if (not al_num_eq(pf, 16)):
        return xcl_bad(al_wrap((al_wrap((q - p0)) + 1)), "forbidden extra prefix with lock")
    elif al_num_eq((rex & 8), 0):
        return xcl_bad(al_wrap((al_wrap((q - p0)) + 1)), "non-64-bit lock xadd (REX.W required)")
    elif ((al_wrap((q + 1)) >= end) or
        (not al_num_eq(al_at(code, q), 15)) or
        (not al_num_eq(al_at(code, al_wrap((q + 1))), 193))):
        return xcl_bad(al_wrap((al_wrap((q - p0)) + 1)), "unmodeled lock-prefixed instruction")
    else:
        mr = xcl_modrm(code, al_wrap((q + 2)), end, rex)
        if ((mr is None) or al_num_eq(al_at(mr, 1), 3)):
            return xcl_bad(0, "truncated or register lock xadd")
        else:
            n = al_wrap((al_wrap((q - p0)) + al_wrap((2 + al_at(mr, 0)))))
            gk = al_at(mr, 2)
            m = al_at(mr, 4)
            return xcl_ins(n, 21, [gk, 80], cons(gk, xcl_mregs(m)), xcl_memw(m, 8, 0), -1, "lock xadd")

