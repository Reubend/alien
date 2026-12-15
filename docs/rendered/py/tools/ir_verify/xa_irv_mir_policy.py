# [Alien pure view (python) | 140 fns, 0 structs | 0 effectful]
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
def al_or(a, b): return a if al_truthy(a) else b()  # Alien `or`: first non-nil operand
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
def al_map_fold(fn, init, m):  # unordered fold calling fn(acc, k, v) for each entry
    if not callable(fn): raise TypeError("map-fold: expected function")
    if not isinstance(m, dict): raise TypeError("map-fold: expected map")
    acc = init
    for k, v in m.items(): acc = fn(acc, k, v)
    return acc
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Return true when `rt-tbls` carries the 7th-element `--strict-unpriv` policy flag (slot 5 is Wave-10 `mir-nhr`).
def xav_rt_strict_unpriv_p(rt_tbls: Any) -> bool:
    return al_bool((not (xav_rt_tbl(rt_tbls, 6, None) is None)))

# Construct `rt-tbls` with optional Tier B `--strict-unpriv` capability-free policy enabled (slot 5 = placeholder mir-nhr).
def xav_make_rt_tables_opts(strict_unpriv: bool) -> list[Any]:
    return append(xav_make_rt_tables(), [{}, strict_unpriv])

# Construct `rt-tbls` for linked-image `--image` mode (slot 7 = t allows byte-grounded FMA/F16C MIR ops 215/216/225/226).
def xav_make_rt_tables_image() -> list[Any]:
    return append(xav_make_rt_tables(), [{}, None, True])

# Return true when `rt-tbls` carries the linked-image byte-grounded CPU feature evidence flag (slot 7 strictly `t`).
def xav_rt_image_fpx_p(rt_tbls: Any) -> bool:
    return al_eq(xav_rt_tbl(rt_tbls, 7, None), True)

# Return true when `rt-tbls` carries the `--allow-priv-isa` marker symbol for narrow Typed Alien-S `l.isa` MIR ops.
def xav_rt_allow_priv_isa_p(rt_tbls: Any) -> bool:
    if pairp(rt_tbls):
        return xav_list_fold(
            (lambda acc, x: (acc if al_truthy(acc) else al_eq(x, sym("allow-priv-isa")))),
            None,
            rt_tbls
        )
    else:
        return None

# Return `rt-tbls` marked to permit the narrow Typed Alien-S `l.isa` MIR matrix under `--strict-unpriv`.
def xav_rt_with_allow_priv_isa(rt_tbls: list[Any]) -> list[Any]:
    return append(rt_tbls, [sym("allow-priv-isa")])

# Build the `xjtbl_* -> exact .data slot span` map from a function's 6th-element jump-table slot manifests.
def xav_amir_build_jspan_map(jtbls, acc: XaiStrIntMap) -> XaiStrIntMap:
    if (not pairp(jtbls)):
        return acc
    else:
        jt = head(jtbls)
        if (pairp(jt) and stringp(head(jt))):
            return xav_amir_build_jspan_map(tail(jtbls), map_put(acc, head(jt), xav_list_len(tail(jt))))
        else:
            return xav_amir_build_jspan_map(tail(jtbls), acc)

# Delete a single register `r`'s exclusive unsigned upper bound from `(ubnds, um)` in O(1).
def xav_ubnd_del_reg(ubnds: XaiIntIntMap, um: int, r: int) -> tuple[XaiIntIntMap, int]:
    bit = xav_bitm(r)
    if al_num_eq((um & bit), 0):
        return (ubnds, um)
    else:
        return (map_del(ubnds, r), (um & (bit ^ 65535)))

# Delete every register whose bit is set in `kill` from `ubnds`, stopping as soon as `kill` reaches zero.
# local
def xav_ubnd_del_kill_loop(ubnds: XaiIntIntMap, kill: int, r: int) -> XaiIntIntMap:
    if al_num_eq(kill, 0):
        return ubnds
    elif al_num_eq((kill & 1), 0):
        return xav_ubnd_del_kill_loop(ubnds, (kill >> 1), al_wrap((r + 1)))
    else:
        return xav_ubnd_del_kill_loop(map_del(ubnds, r), (kill >> 1), al_wrap((r + 1)))

# Clear all unsigned upper bounds in bitmask `mask` from `(ubnds, um)`, skipping in O(1) when disjoint.
def xav_ubnd_del_mask(ubnds: XaiIntIntMap, um: int, mask: int) -> tuple[XaiIntIntMap, int]:
    kill = (um & mask)
    if al_num_eq(kill, 0):
        return (ubnds, um)
    else:
        return (xav_ubnd_del_kill_loop(ubnds, kill, 0), (um & (kill ^ 65535)))

# Tighten GPR `r`'s exclusive unsigned upper bound (`0 <= unsigned(r) < u`, `u > 0`) to `min(old, u)`.
def xav_ubnd_tighten(ubnds: XaiIntIntMap, um: int, r: int, u: int) -> tuple[XaiIntIntMap, int]:
    if ((r < 0) or (r >= 16) or (u <= 0)):
        return (ubnds, um)
    else:
        bit = xav_bitm(r)
        if (not al_num_eq((um & bit), 0)):
            old = ubnds.get(r)
            if (u < old):
                return (map_put(ubnds, r, u), um)
            else:
                return (ubnds, um)
        else:
            return (map_put(ubnds, r, u), (um | bit))

# Compare active unsigned upper bounds for bitmask `m` across two maps without generic HAMT NaN scans.
# local
def xav_ubnd_eq_loop(u1: XaiIntIntMap, u2: XaiIntIntMap, m: int, r: int) -> bool:
    if al_num_eq(m, 0):
        return True
    elif al_num_eq((m & 1), 0):
        return xav_ubnd_eq_loop(u1, u2, (m >> 1), al_wrap((r + 1)))
    elif al_num_eq(u1.get(r), u2.get(r)):
        return xav_ubnd_eq_loop(u1, u2, (m >> 1), al_wrap((r + 1)))
    else:
        return None

# Fast pointer- and bitmask-first equality for separate `(ubnds, um)` pairs.
def xav_ubnd_eq_p(u1: XaiIntIntMap, m1: int, u2: XaiIntIntMap, m2: int) -> bool:
    if (not al_num_eq(m1, m2)):
        return None
    elif (al_num_eq(m1, 0) or al_eq(u1, u2)):
        return True
    else:
        return xav_ubnd_eq_loop(u1, u2, m1, 0)

# Update common keys in `acc` (started from `u1` with dropped keys removed) to `max(u1[r], u2[r])`.
# local
def xav_ubnd_merge_common(acc: XaiIntIntMap, u2: XaiIntIntMap, common: int, r: int) -> XaiIntIntMap:
    if al_num_eq(common, 0):
        return acc
    elif al_num_eq((common & 1), 0):
        return xav_ubnd_merge_common(acc, u2, (common >> 1), al_wrap((r + 1)))
    else:
        va = acc.get(r)
        vb = u2.get(r)
        return xav_ubnd_merge_common((map_put(acc, r, vb) if (vb > va) else acc), u2, (common >> 1), al_wrap((r + 1)))

# Merge two `(ubnds, um)` pairs at a CFG join (`max` on common registers, drop others), keeping `u1` eq when unchanged.
def xav_ubnd_merge(u1: XaiIntIntMap, m1: int, u2: XaiIntIntMap, m2: int) -> tuple[XaiIntIntMap, int]:
    if (al_num_eq(m1, m2) and al_eq(u1, u2)):
        return (u1, m1)
    else:
        common = (m1 & m2)
        if al_num_eq(common, 0):
            return ((u1 if al_num_eq(m1, 0) else (u2 if al_num_eq(m2, 0) else {})), 0)
        else:
            drop = (m1 & (common ^ 65535))
            u1d = (u1 if al_num_eq(drop, 0) else xav_ubnd_del_kill_loop(u1, drop, 0))
            return (xav_ubnd_merge_common(u1d, u2, common, 0), common)

# Compute `1 << sh` for `sh` in `1..31` (logical right shift upper-bound width for `shr-ri`).
# local
def xav_ubnd_pow2(sh: int) -> int:
    return al_wrap((1 << (sh & 63)))

# Advance per-GPR exclusive unsigned upper bounds `(ubnds, um)` across one MIR instruction.
# Opcodes verified against `src/xa_ir_asm.aln`: 1=mov-rr, 4=mov-ri, 10=cmp-ri, 13=test-ri (flag-only),
# 24=sub-rr, 27=xor-rr, 31=and-ri, 35=shr-ri (logical), 36=sar-ri (signed, clears), 141=movzx-rb,
# 163=xor-rr32. All other GPR writes clear via fail-closed `xav-gpr-write-superset`.
def xav_ubnd_step_inst(ins: list[Any], ubnds: XaiIntIntMap, um: int) -> tuple[XaiIntIntMap, int]:
    op = head(ins)
    __xar_case_k = op
    if al_equal(__xar_case_k, 0) or al_equal(__xar_case_k, 5) or al_equal(__xar_case_k, 6) or al_equal(__xar_case_k, 7) or al_equal(__xar_case_k, 8) or al_equal(__xar_case_k, 10) or al_equal(__xar_case_k, 13) or al_equal(__xar_case_k, 21) or al_equal(__xar_case_k, 22) or al_equal(__xar_case_k, 28) or al_equal(__xar_case_k, 263) or al_equal(__xar_case_k, 60):
        return (ubnds, um)
    elif al_equal(__xar_case_k, 4):
        d = xav_i1(ins)
        imm = xav_i2(ins)
        if (al_truthy(fixnump(imm)) and (imm >= 0) and (imm <= 2147483646)):
            return (map_put(ubnds, d, al_wrap((imm + 1))), (um | xav_bitm(d)))
        else:
            return xav_ubnd_del_reg(ubnds, um, d)
    elif al_equal(__xar_case_k, 24) or al_equal(__xar_case_k, 27) or al_equal(__xar_case_k, 163):
        d = xav_i1(ins)
        if al_equal(d, xav_i2(ins)):
            return (map_put(ubnds, d, 1), (um | xav_bitm(d)))
        else:
            return xav_ubnd_del_reg(ubnds, um, d)
    elif al_equal(__xar_case_k, 1):
        d = xav_i1(ins)
        s = xav_i2(ins)
        if (not al_num_eq((um & xav_bitm(s)), 0)):
            return (map_put(ubnds, d, ubnds.get(s)), (um | xav_bitm(d)))
        else:
            return xav_ubnd_del_reg(ubnds, um, d)
    elif al_equal(__xar_case_k, 31):
        d = xav_i1(ins)
        m = xav_i2(ins)
        if (al_truthy(fixnump(m)) and (m >= 0) and (m <= 2147483646)):
            return (map_put(ubnds, d, al_wrap((m + 1))), (um | xav_bitm(d)))
        else:
            return xav_ubnd_del_reg(ubnds, um, d)
    elif al_equal(__xar_case_k, 35):
        d = xav_i1(ins)
        imm = xav_i2(ins)
        k = ((imm & 63) if al_truthy(fixnump(imm)) else 0)
        if ((k >= 33) and (k <= 63)):
            return (map_put(ubnds, d, xav_ubnd_pow2(al_wrap((64 - k)))), (um | xav_bitm(d)))
        else:
            return xav_ubnd_del_reg(ubnds, um, d)
    elif al_equal(__xar_case_k, 140):
        d = xav_i2(ins)
        if ((not al_num_eq((um & xav_bitm(d)), 0)) and (ubnds.get(d) <= 1)):
            return (map_put(ubnds, d, 2), (um | xav_bitm(d)))
        else:
            return xav_ubnd_del_reg(ubnds, um, d)
    elif al_equal(__xar_case_k, 141):
        d = xav_i1(ins)
        return (map_put(ubnds, d, 256), (um | xav_bitm(d)))
    elif al_equal(__xar_case_k, 9) or al_equal(__xar_case_k, 59) or al_equal(__xar_case_k, 53):
        return xav_ubnd_del_mask(ubnds, um, 4039)
    else:
        if al_num_eq(um, 0):
            return (ubnds, 0)
        else:
            return xav_ubnd_del_mask(ubnds, um, xav_gpr_write_superset(ins))

# Register equal to `r` at the bound's compare through a same-block copy (`s` the block start): scanning back from
# `i`, the nearest `mov x, r` or `mov r, x` when neither register is written between it and the compare (`wm`, the
# registers written so far), else -1. The x86-64 peephole forwards a scrutinee spill into a `mov rax, r11` and then
# reads the compare from r11 while the jump-table load still indexes with rax.
# local
def xav_ubnd_copy_partner(imap: XaiInstVec, s: int, i: int, r: int, wm: int) -> int:
    if (i < s):
        return -1
    else:
        ins = al_at(imap, i)
        w = xav_gpr_write_superset(ins)
        d = xav_i1(ins)
        src = xav_i2(ins)
        if (al_num_eq(head(ins), 1) and
            al_truthy(fixnump(d)) and
            al_truthy(fixnump(src)) and
            (not al_num_eq(d, src)) and
            (al_num_eq(d, r) or al_num_eq(src, r))):
            x = (src if al_num_eq(d, r) else d)
            if al_num_eq((wm & (xav_bitm(r) | xav_bitm(x))), 0):
                return x
            else:
                return -1
        elif (not al_num_eq((w & xav_bitm(r)), 0)):
            return -1
        else:
            return xav_ubnd_copy_partner(imap, s, al_wrap((i - 1)), r, (wm | w))

# Detect an adjacent `cmp-ri r, K` (`op 10`, `0 <= K < 2^31`) immediately followed by an unsigned conditional
# jump (`op 5|6`, cc in ae/a/b/be/e) ending block `[s, e)` with distinct taken and fallthrough blocks.
# Returns `(values target-blk reg exclusive-ubnd partner)`, the same bound also holding for `partner` (a copy of `reg`
# at the compare, xav-ubnd-copy-partner; -1 when none), or `(values -1 -1 0 -1)` when no unsigned bound is proved.
def xav_ubnd_branch_edge(imap: XaiInstVec, s: int, e: int, l2b: XaiStrIntMap, fall_blk: int):
    tb, r, k = xav_ubnd_branch_edge0(imap, s, e, l2b, fall_blk)
    return (tb, r, k, (-1 if (tb < 0) else xav_ubnd_copy_partner(imap, s, al_wrap((e - 3)), r, 0)))

# xav-ubnd-branch-edge without the copy partner: `(values target-blk reg exclusive-ubnd)` or `(values -1 -1 0)`.
# local
def xav_ubnd_branch_edge0(imap: XaiInstVec, s: int, e: int, l2b: XaiStrIntMap, fall_blk: int):
    i0 = al_wrap((e - 1))
    if (i0 < al_wrap((s + 1))):
        return (-1, -1, 0)
    else:
        ins0 = al_at(imap, i0)
        ins1 = al_at(imap, al_wrap((i0 - 1)))
        op0 = head(ins0)
        op1 = head(ins1)
        if (not (al_num_eq(op1, 10) and
            (al_num_eq(op0, 5) or al_num_eq(op0, 6)) and
            al_truthy(fixnump(xav_i1(ins1))) and
            (xav_i1(ins1) >= 0) and
            (xav_i1(ins1) < 16) and
            al_truthy(fixnump(xav_i2(ins1))) and
            (xav_i2(ins1) >= 0) and
            (xav_i2(ins1) <= 2147483646))):
            return (-1, -1, 0)
        else:
            r = xav_i1(ins1)
            k = xav_i2(ins1)
            cc = xav_i1(ins0)
            tk = xav_lbl_key(xav_i2(ins0))
            tblk = (l2b.get(tk) if (tk in l2b) else -1)
            if ((tblk < 0) or al_num_eq(tblk, fall_blk)):
                return (-1, -1, 0)
            elif (al_equal(cc, "ae") and (k >= 1)):
                return (fall_blk, r, k)
            elif al_equal(cc, "a"):
                return (fall_blk, r, al_wrap((k + 1)))
            elif (al_equal(cc, "b") and (k >= 1)):
                return (tblk, r, k)
            elif al_equal(cc, "be"):
                return (tblk, r, al_wrap((k + 1)))
            elif al_equal(cc, "e"):
                return (tblk, r, al_wrap((k + 1)))
            elif al_equal(cc, "ne"):
                return (fall_blk, r, al_wrap((k + 1)))
            else:
                return (-1, -1, 0)

# Apply an unsigned upper-bound refinement `(r < u)` to outgoing edges targeting `tgt-blk`.
def xav_ubnd_mark_edges(edges: XaiEdgeList, tgt_blk: int, r: int, u: int, acc: XaiEdgeList) -> XaiEdgeList:
    if (edges is None):
        return reverse(acc)
    else:
        ed = head(edges)
        b = head(ed)
        st = tail(ed)
        if al_num_eq(b, tgt_blk):
            nub, num = xav_ubnd_tighten(al_at(st, 11), al_at(st, 12), r, u)
            return xav_ubnd_mark_edges(tail(edges), tgt_blk, r, u, cons(
                cons(
                    b,
                    xav_amir_st_cfi_of(xav_amir_mk_st(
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
                        al_at(st, 10),
                        nub,
                        num,
                        al_at(st, 13)
                    ), st)
                ),
                acc
            ))
        else:
            return xav_ubnd_mark_edges(tail(edges), tgt_blk, r, u, cons(ed, acc))

# Locate the index of the `(44 dst base idx)` table-load instruction for a jump-table block ending at `e - 1`,
# returning `(values load-idx tlbl)` or `(values -1 nil)`.
def xav_amir_jtbl_load_site(imap: XaiInstVec, s: int, cur: int, dst_reg: int, rem: int):
    if ((cur < s) or (rem < 0)):
        return (-1, None)
    else:
        ins = al_at(imap, cur)
        op = head(ins)
        if (al_num_eq(op, 44) and al_num_eq(xav_i1(ins), dst_reg)):
            if ((cur > s) and al_num_eq(xav_list_len(ins), 4)):
                i2 = al_at(imap, al_wrap((cur - 1)))
                if (al_num_eq(head(i2), 15) and
                    al_num_eq(xav_i1(i2), xav_i2(ins)) and
                    stringp(xav_i2(i2)) and
                    al_truthy(xav_amir_user_ns_p(xav_i2(i2), "xjtbl_"))):
                    return (cur, xav_i2(i2))
                else:
                    return (-1, None)
            else:
                return (-1, None)
        elif (al_num_eq(op, 9) or
            al_num_eq(op, 59) or
            al_num_eq(op, 53) or
            al_num_eq(op, 54) or
            al_num_eq(op, 55) or
            al_num_eq(op, 243) or
            al_num_eq(op, 244)):
            return (-1, None)
        elif (not al_num_eq((xav_gpr_write_superset(ins) & xav_bitm(dst_reg)), 0)):
            return (-1, None)
        else:
            return xav_amir_jtbl_load_site(imap, s, al_wrap((cur - 1)), dst_reg, al_wrap((rem - 1)))

# Verify pre-step at a jump-table `(44 dst base idx)` load that `0 <= unsigned(idx) < span` holds in `st`.
def xav_amir_jtbl_bounds_err(ins: list[Any], st: XaiAmirSt, tlbl: str, span: int, fn_name: str, idx: int) -> str:
    ireg = xav_i3(ins)
    ubnds = al_at(st, 11)
    um = al_at(st, 12)
    if (span <= 0):
        return (fn_name + "@" + str(idx) + ": jump-table dispatch " + tlbl + " has non-positive span")
    elif al_num_eq((um & xav_bitm(ireg)), 0):
        return (fn_name + "@" + str(idx) + ": jump-table dispatch " + tlbl + " index " + xav_reg_name(ireg) + " not proven in [0, " + str(span) + ")")
    elif (ubnds.get(ireg) > span):
        return (fn_name + "@" + str(idx) + ": jump-table dispatch " + tlbl + " index " + xav_reg_name(ireg) + " bound " + str(ubnds.get(ireg)) + " exceeds table span " + str(span))
    else:
        return ""

# Exact SysV GPR arity (`1..4`, or `-1` if non-user-callable) for public `rt_ext_bytes_*` builtins emitted by user MIR.
# Excludes internal helpers (`rt_ext_bytes_resolve`, `rt_ext_bytes_prescan_no_host*`) and data labels.
# local
def xav_amir_rt_arity_ext_bytes(nm: str) -> int:
    if (not ((al_len(nm) >= 14) and al_truthy(string_eq_at(nm, 0, "rt_ext_bytes_")))):
        return -1
    elif (al_equal(nm, "rt_ext_bytes_p") or
        al_equal(nm, "rt_ext_bytes_from_str") or
        al_equal(nm, "rt_ext_bytes_len")):
        return 1
    elif (al_equal(nm, "rt_ext_bytes_u8_at") or
        al_equal(nm, "rt_ext_bytes_u16_at") or
        al_equal(nm, "rt_ext_bytes_u32_at") or
        al_equal(nm, "rt_ext_bytes_i64_at") or
        al_equal(nm, "rt_ext_bytes_u64_at") or
        al_equal(nm, "rt_ext_bytes_eq")):
        return 2
    elif (al_equal(nm, "rt_ext_bytes_slice") or
        al_equal(nm, "rt_ext_bytes_to_str") or
        al_equal(nm, "rt_ext_bytes_eq_str_at")):
        return 3
    elif (al_equal(nm, "rt_ext_bytes_crc32c") or
        al_equal(nm, "rt_ext_bytes_cmp_str_range") or
        al_equal(nm, "rt_ext_bytes_f32_dot_at") or
        al_equal(nm, "rt_ext_bytes_f32_l2_at") or
        al_equal(nm, "rt_ext_bytes_f32_dot_at_u") or
        al_equal(nm, "rt_ext_bytes_f32_l2_at_u")):
        return 4
    else:
        return -1

# Exact SysV GPR arity (`1..6`, or `-1` if non-user-callable) for public `rt_mut_bytes_*` builtins emitted by user MIR.
# Excludes internal helpers (`rt_mut_bytes_resolve`, `rt_mut_bytes_src_resolve`, `rt_mut_bytes_vp8_fancy_strip`,
# `rt_mut_bytes_color_strip420`, `rt_mut_bytes_wrap`) and data labels (`rt_mut_bytes_gen`).
# local
def xav_amir_rt_arity_mut_bytes(nm: str) -> int:
    if (not ((al_len(nm) >= 14) and al_truthy(string_eq_at(nm, 0, "rt_mut_bytes_")))):
        return -1
    elif (al_equal(nm, "rt_mut_bytes_p") or al_equal(nm, "rt_mut_bytes_len")):
        return 1
    elif (al_equal(nm, "rt_mut_bytes_u8_at") or
        al_equal(nm, "rt_mut_bytes_u16_at") or
        al_equal(nm, "rt_mut_bytes_u32_at") or
        al_equal(nm, "rt_mut_bytes_i64_at")):
        return 2
    elif (al_equal(nm, "rt_mut_bytes_set_u8") or
        al_equal(nm, "rt_mut_bytes_set_u16") or
        al_equal(nm, "rt_mut_bytes_set_u32") or
        al_equal(nm, "rt_mut_bytes_set_i64")):
        return 3
    elif al_equal(nm, "rt_mut_bytes_fill"):
        return 4
    elif al_equal(nm, "rt_mut_bytes_copy_from"):
        return 5
    elif (al_equal(nm, "rt_mut_bytes_swizzle4") or
        al_equal(nm, "rt_mut_bytes_color_conv") or
        al_equal(nm, "rt_mut_bytes_png_unfilter") or
        al_equal(nm, "rt_mut_bytes_yuv420_to_rgba")):
        return 6
    else:
        return -1

# Non-prefix runtime lowering/ABI helpers explicitly emitted by AIR/x86-64 lowering for unprivileged user MIR.
# Dispatches on byte 3 after confirming the "rt_" prefix for O(1) lookup with zero list allocation. Excludes the
# raw-pointer runtime-internal helpers (rt_call_clo_vec, rt_big_cmp_abs, rt_cstr_to_num, rt_crc32c_hw, rt_el_core,
# rt_ryu_ent_mv, rt_sha256_blocks_shani, rt_sha1_blocks_shani, rt_vref_f64s, rt_vref_i64s) and rt_error, which user MIR never calls.
# local
def xav_amir_rt_core_allow_p(lbl: str) -> bool:
    if (al_len(lbl) < 6):
        return None
    else:
        __xar_case_k = al_at(lbl, 3)
        if al_equal(__xar_case_k, 97):
            return (
                al_equal(lbl, "rt_alloc") or
                (
                    al_equal(lbl, "rt_alloc_slow") or
                    (
                        al_equal(lbl, "rt_alloc_clo") or
                        (
                            al_equal(lbl, "rt_arena_enter") or
                            (
                                al_equal(lbl, "rt_arena_exit") or
                                (
                                    al_equal(lbl, "rt_arena_exit_mv") or
                                    (
                                        al_equal(lbl, "rt_arena_unwind_to") or
                                        (
                                            al_equal(lbl, "rt_arena_unwind_to_depth") or
                                            (al_equal(lbl, "rt_add2") or al_equal(lbl, "rt_add2_fold"))
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            )
        elif al_equal(__xar_case_k, 98):
            return al_equal(lbl, "rt_bad_ret")
        elif al_equal(__xar_case_k, 99):
            return (al_equal(lbl, "rt_call_clo") or (al_equal(lbl, "rt_cmp") or al_equal(lbl, "rt_cmp_i")))
        elif al_equal(__xar_case_k, 100):
            return (al_equal(lbl, "rt_div_zero") or al_equal(lbl, "rt_div2"))
        elif al_equal(__xar_case_k, 101):
            return (al_equal(lbl, "rt_equal_bool") or al_bool((xav_amir_rt_arity_ext_bytes(lbl) >= 0)))
        elif al_equal(__xar_case_k, 102):
            return (
                al_equal(lbl, "rt_fx_ovf") or
                (
                    al_equal(lbl, "rt_f64_both") or
                    (
                        al_equal(lbl, "rt_f64_box") or
                        (
                            al_equal(lbl, "rt_f64_box_slow") or
                            (
                                al_equal(lbl, "rt_f64_to_str_raw") or
                                (
                                    al_equal(lbl, "rt_f64_unbox") or
                                    (
                                        al_equal(lbl, "rt_f64_from_i64_u") or
                                        (
                                            al_equal(lbl, "rt_fma_soft_f64") or
                                            (
                                                al_equal(lbl, "rt_fma_soft_f32") or
                                                (
                                                    al_equal(lbl, "rt_fmsub_soft_f64") or
                                                    (
                                                        al_equal(lbl, "rt_fmsub_soft_f32") or
                                                        (
                                                            al_equal(lbl, "rt_fma_soft_v2f64") or
                                                            (
                                                                al_equal(lbl, "rt_fma_soft_v4f32") or
                                                                (
                                                                    al_equal(lbl, "rt_f16_to_f32") or
                                                                    (
                                                                        al_equal(lbl, "rt_f32_to_f16") or
                                                                        (al_equal(lbl, "rt_f16_widen_v") or al_equal(lbl, "rt_f16_narrow_v"))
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
        elif al_equal(__xar_case_k, 103):
            return al_equal(lbl, "rt_gc_oom")
        elif al_equal(__xar_case_k, 105):
            return al_equal(lbl, "rt_i64_to_val")
        elif al_equal(__xar_case_k, 109):
            return (
                al_equal(lbl, "rt_mul2") or
                (
                    al_equal(lbl, "rt_mul2_fold") or
                    (
                        al_equal(lbl, "rt_mod2") or
                        (al_equal(lbl, "rt_map_get_str_range") or al_bool((xav_amir_rt_arity_mut_bytes(lbl) >= 0)))
                    )
                )
            )
        elif al_equal(__xar_case_k, 110):
            return al_equal(lbl, "rt_neg")
        elif al_equal(__xar_case_k, 114):
            return al_equal(lbl, "rt_rem_slot")
        elif al_equal(__xar_case_k, 115):
            return (
                al_equal(lbl, "rt_sandbox_fuel_err") or
                (
                    al_equal(lbl, "rt_sandbox_tick") or
                    (
                        al_equal(lbl, "rt_sb_cap_err") or
                        (
                            al_equal(lbl, "rt_sb_stack_err") or
                            (
                                al_equal(lbl, "rt_soft_f64_floor") or
                                (
                                    al_equal(lbl, "rt_soft_f64_ceil") or
                                    (
                                        al_equal(lbl, "rt_soft_f64_trunc") or
                                        (
                                            al_equal(lbl, "rt_soft_f64_round") or
                                            (
                                                al_equal(lbl, "rt_sub2") or
                                                (
                                                    al_equal(lbl, "rt_sub2_fold") or
                                                    (
                                                        al_equal(lbl, "rt_slice_chk") or
                                                        (
                                                            al_equal(lbl, "rt_str_append2") or
                                                            (
                                                                al_equal(lbl, "rt_str_range_eq") or
                                                                (al_equal(lbl, "rt_str_range_to_str") or al_equal(lbl, "rt_str_range_to_sym"))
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
        elif al_equal(__xar_case_k, 116):
            return (
                al_equal(lbl, "rt_tail_guard") or
                (al_equal(lbl, "rt_tail_guard_chk") or al_equal(lbl, "rt_type_err"))
            )
        elif al_equal(__xar_case_k, 117):
            return (al_equal(lbl, "rt_unwind_return") or al_equal(lbl, "rt_u64_to_val"))
        elif al_equal(__xar_case_k, 118):
            return (al_equal(lbl, "rt_val_to_i64") or al_equal(lbl, "rt_val_to_raw_i64"))
        elif al_equal(__xar_case_k, 119):
            return (
                al_equal(lbl, "rt_w1d_in_nursery") or
                (
                    al_equal(lbl, "rt_w1d_vec_writable") or
                    (
                        al_equal(lbl, "rt_w1d_strbuf_writable") or
                        (
                            al_equal(lbl, "rt_w1d_hash_seed") or
                            (
                                al_equal(lbl, "rt_w1d_u64_to_val") or
                                (al_equal(lbl, "rt_w1d_i64_to_val") or al_equal(lbl, "rt_w1d_val_to_low_u64"))
                            )
                        )
                    )
                )
            )
        elif al_equal(__xar_case_k, 120):
            return al_equal(lbl, "rt_x64_wr_slow")
        else:
            return None

# Only names in the public ACR arity table are callable. Family prefixes are dispatch keys, not grants.
# local
def xav_amir_rt_acr_allow_p(lbl: str) -> bool:
    return al_bool((xav_amir_rt_arity_acr(lbl) >= 0))

# Tier A FFI allowlist: the exact `rt_ffi_*` entrypoints the compiler emits for user MIR (src/xa_comp_mac.aln,
# src/xa_air_lower*.aln, src/xa_be_x64*.aln), dispatched in O(1) on byte 7, so a new internal FFI helper (`*_raw`,
# `*_slow`, cleanup, trap or sandbox-cap routines) is never user-callable by accident.
# local
def xav_amir_rt_ffi_allow_p(lbl: str) -> bool:
    if (al_len(lbl) < 9):
        return None
    else:
        __xar_case_k = al_at(lbl, 7)
        if al_equal(__xar_case_k, 97):
            return al_equal(lbl, "rt_ffi_alloc_buf")
        elif al_equal(__xar_case_k, 98):
            return (al_equal(lbl, "rt_ffi_bool_to_val") or al_equal(lbl, "rt_ffi_box_f64"))
        elif al_equal(__xar_case_k, 99):
            return (
                al_equal(lbl, "rt_ffi_cleanup_pop_one") or
                (
                    al_equal(lbl, "rt_ffi_cleanup_unwind") or
                    (
                        al_equal(lbl, "rt_ffi_clear_last_err") or
                        (al_equal(lbl, "rt_ffi_copy_at") or al_equal(lbl, "rt_ffi_cstr_to_val"))
                    )
                )
            )
        elif al_equal(__xar_case_k, 101):
            return al_equal(lbl, "rt_ffi_ext_bytes_wrap")
        elif al_equal(__xar_case_k, 102):
            return (
                al_equal(lbl, "rt_ffi_f64_dot_norm_ptr") or
                (
                    al_equal(lbl, "rt_ffi_f64_dot_ptr") or
                    (
                        al_equal(lbl, "rt_ffi_f64_dot_ptr_u") or
                        (al_equal(lbl, "rt_ffi_find_json_special") or al_equal(lbl, "rt_ffi_free_buf"))
                    )
                )
            )
        elif al_equal(__xar_case_k, 104):
            return (
                al_equal(lbl, "rt_ffi_handle_new") or
                (
                    al_equal(lbl, "rt_ffi_handle_get") or
                    (
                        al_equal(lbl, "rt_ffi_handle_set") or
                        (
                            al_equal(lbl, "rt_ffi_handle_take") or
                            (
                                al_equal(lbl, "rt_ffi_handle_put") or
                                (
                                    al_equal(lbl, "rt_ffi_handle_poison") or
                                    (al_equal(lbl, "rt_ffi_handle_free") or al_equal(lbl, "rt_ffi_handle_valid_p"))
                                )
                            )
                        )
                    )
                )
            )
        elif al_equal(__xar_case_k, 105):
            return al_equal(lbl, "rt_ffi_i64_to_val")
        elif al_equal(__xar_case_k, 109):
            return (
                al_equal(lbl, "rt_ffi_memcpy") or
                (al_equal(lbl, "rt_ffi_memeq") or al_equal(lbl, "rt_ffi_memset"))
            )
        elif al_equal(__xar_case_k, 110):
            return al_equal(lbl, "rt_ffi_null_ptr")
        elif al_equal(__xar_case_k, 112):
            return (
                al_equal(lbl, "rt_ffi_parse_f64_to") or
                (
                    al_equal(lbl, "rt_ffi_parse_i64_to") or
                    (al_equal(lbl, "rt_ffi_ptr_add") or al_equal(lbl, "rt_ffi_ptr_null_p"))
                )
            )
        elif al_equal(__xar_case_k, 114):
            return (
                al_equal(lbl, "rt_ffi_read_bytes") or
                (
                    al_equal(lbl, "rt_ffi_read_cstr") or
                    (
                        al_equal(lbl, "rt_ffi_read_f32") or
                        (
                            al_equal(lbl, "rt_ffi_read_f64") or
                            (
                                al_equal(lbl, "rt_ffi_read_f64_vec") or
                                (
                                    al_equal(lbl, "rt_ffi_read_f64_vec_into") or
                                    (
                                        al_equal(lbl, "rt_ffi_read_i32") or
                                        (
                                            al_equal(lbl, "rt_ffi_read_i64") or
                                            (
                                                al_equal(lbl, "rt_ffi_read_i64_fx") or
                                                (
                                                    al_equal(lbl, "rt_ffi_read_i64_vec") or
                                                    (
                                                        al_equal(lbl, "rt_ffi_read_leb128_to") or
                                                        (
                                                            al_equal(lbl, "rt_ffi_read_str") or
                                                            (
                                                                al_equal(lbl, "rt_ffi_read_u32") or
                                                                (
                                                                    al_equal(lbl, "rt_ffi_read_u32_be") or
                                                                    (
                                                                        al_equal(lbl, "rt_ffi_read_u64_be") or
                                                                        (
                                                                            al_equal(lbl, "rt_ffi_read_u8") or
                                                                            (al_equal(lbl, "rt_ffi_read_zigzag_array") or al_equal(lbl, "rt_ffi_read_zigzag_to"))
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
        elif al_equal(__xar_case_k, 115):
            return (
                al_equal(lbl, "rt_ffi_scan_copy_json_str") or
                (
                    al_equal(lbl, "rt_ffi_secret_alloc") or
                    (
                        al_equal(lbl, "rt_ffi_set_last_err") or
                        (
                            al_equal(lbl, "rt_ffi_set_last_err_val") or
                            (
                                al_equal(lbl, "rt_ffi_skip_json_ws") or
                                (
                                    al_equal(lbl, "rt_ffi_span_eq") or
                                    (al_equal(lbl, "rt_ffi_state_get") or al_equal(lbl, "rt_ffi_state_set"))
                                )
                            )
                        )
                    )
                )
            )
        elif al_equal(__xar_case_k, 117):
            return al_equal(lbl, "rt_ffi_u64_to_val")
        elif al_equal(__xar_case_k, 118):
            return (
                al_equal(lbl, "rt_ffi_val_to_bool") or
                (
                    al_equal(lbl, "rt_ffi_val_to_cstr_buf") or
                    (
                        al_equal(lbl, "rt_ffi_val_to_f32") or
                        (
                            al_equal(lbl, "rt_ffi_val_to_f64") or
                            (
                                al_equal(lbl, "rt_ffi_val_to_i32") or
                                (
                                    al_equal(lbl, "rt_ffi_val_to_i64") or
                                    (al_equal(lbl, "rt_ffi_val_to_u32") or al_equal(lbl, "rt_ffi_val_to_u64"))
                                )
                            )
                        )
                    )
                )
            )
        elif al_equal(__xar_case_k, 119):
            return (
                al_equal(lbl, "rt_ffi_write_bytes") or
                (
                    al_equal(lbl, "rt_ffi_write_f32") or
                    (
                        al_equal(lbl, "rt_ffi_write_f64") or
                        (
                            al_equal(lbl, "rt_ffi_write_f64_vec") or
                            (
                                al_equal(lbl, "rt_ffi_write_i32") or
                                (
                                    al_equal(lbl, "rt_ffi_write_i64") or
                                    (
                                        al_equal(lbl, "rt_ffi_write_i64_dec") or
                                        (
                                            al_equal(lbl, "rt_ffi_write_i64_vec") or
                                            (
                                                al_equal(lbl, "rt_ffi_write_leb128") or
                                                (
                                                    al_equal(lbl, "rt_ffi_write_u32_be") or
                                                    (
                                                        al_equal(lbl, "rt_ffi_write_u64_be") or
                                                        (
                                                            al_equal(lbl, "rt_ffi_write_u8") or
                                                            (
                                                                al_equal(lbl, "rt_ffi_write_zigzag") or
                                                                (al_equal(lbl, "rt_ffi_write_zigzag_array") or al_equal(lbl, "rt_ffi_write_zigzag_from"))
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
        elif al_equal(__xar_case_k, 122):
            return al_equal(lbl, "rt_ffi_zeroize")
        else:
            return None

# True when `lbl` is a runtime-internal argument-taking `rt_err_*` helper that compiled user MIR never calls directly
# (user MIR only emits `rt_err_i64_val` and 0-argument error traps).
# local
def xav_amir_rt_internal_err_p(lbl: str) -> bool:
    return (
        (
            (
                al_equal(lbl, "rt_err_i64_msg") or
                (
                    al_equal(lbl, "rt_err_arity_clo") or
                    (
                        al_equal(lbl, "rt_err_vsz") or
                        (
                            al_equal(lbl, "rt_err_expects") or
                            (
                                al_equal(lbl, "rt_err_len_type") or
                                (
                                    al_equal(lbl, "rt_err_not_f64") or
                                    (
                                        al_equal(lbl, "rt_err_not_i64v") or
                                        (
                                            al_equal(lbl, "rt_err_not_f64v") or
                                            (
                                                al_equal(lbl, "rt_err_not_f32v") or
                                                (al_equal(lbl, "rt_err_not_i32v") or al_equal(lbl, "rt_err_not_u8v"))
                                            )
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            )
            if al_truthy(string_eq_at(lbl, 0, "rt_err_"))
            else None
        )
        if (al_len(lbl) >= 10)
        else None
    )

# Tier A fast path for an `rt_*` string already cleared by `internal-unwind-p` and `rt-data-lbl-p`.
# Explicitly excludes runtime-internal argument-taking `rt_err_*` helpers and `pal_`/`lib_` sub-prefixes.
# local
def xav_amir_rt_callable_fast_p(lbl: str) -> bool:
    if al_truthy(xav_amir_rt_internal_err_p(lbl)):
        return None
    elif al_truthy(string_eq_at(lbl, 0, "rt_b_")):
        return (
            al_bool((not al_truthy(string_eq_at(lbl, 5, "pal_")))) and
            al_bool((not al_truthy(string_eq_at(lbl, 5, "lib_"))))
        )
    elif al_truthy(xav_trap_label_p(lbl)):
        return True
    elif al_truthy(string_eq_at(lbl, 0, "rt_err_")):
        return True
    elif al_truthy(string_eq_at(lbl, 0, "rt_prim_")):
        return True
    elif al_truthy(string_eq_at(lbl, 0, "rt_fbip_")):
        return (
            al_bool((not al_truthy(string_eq_at(lbl, 8, "pal_")))) and
            al_bool((not al_truthy(string_eq_at(lbl, 8, "lib_"))))
        )
    elif al_truthy(string_eq_at(lbl, 0, "rt_ffi_")):
        return xav_amir_rt_ffi_allow_p(lbl)
    elif al_truthy(string_eq_at(lbl, 0, "rt_acr_")):
        return xav_amir_rt_acr_allow_p(lbl)
    else:
        return xav_amir_rt_core_allow_p(lbl)

# Tier A (default): true when `lbl` is an audited user-callable `rt_*` runtime entrypoint.
# Rejects all `rt_pal_*`, `rt_gc_run`, `rt_old_alloc`, `rt_w1s_*`, `rt_w2s_*`, `rt_w2p_*`,
# `rt_acr_reactor_*`, `rt_acr_slab_*`, `rt_acr_uring_*`, `rt_acr_ctx_*`, `rt_lib_*`, `rt_perm_*`,
# `rt_clone_thread`, `rt_jit_invoke_tramp`, raw internal FFI/ACR/crypto helpers, and any uncatalogued symbol.
def xav_amir_rt_callable_p(lbl) -> bool:
    if (not stringp(lbl)):
        return None
    elif (not al_truthy(string_eq_at(lbl, 0, "rt_"))):
        return True
    elif al_truthy(xav_amir_internal_unwind_p(lbl)):
        return None
    elif al_truthy(xav_amir_rt_data_lbl_p(lbl)):
        return None
    else:
        return xav_amir_rt_callable_fast_p(lbl)

# True when a `rt_b_*` or `rt_clo_*` suffix names an effectful builtin (IO/FS/Net/Exec/Actors/JIT/FFI).
# Dispatches on the first byte of `suf` so pure builtins reject in 1-4 prefix checks.
# local
def xav_amir_effectful_builtin_suffix_p(suf: str) -> bool:
    if al_num_eq(al_len(suf), 0):
        return None
    else:
        __xar_case_k = al_at(suf, 0)
        if al_equal(__xar_case_k, 97):
            return string_eq_at(suf, 0, "append_file")
        elif al_equal(__xar_case_k, 98):
            return string_eq_at(suf, 0, "bytes_write_file")
        elif al_equal(__xar_case_k, 99):
            return string_eq_at(suf, 0, "cli_args")
        elif al_equal(__xar_case_k, 100):
            return string_eq_at(suf, 0, "demonitor")
        elif al_equal(__xar_case_k, 101):
            return al_or(
                string_eq_at(suf, 0, "exit_signal"),
                lambda: al_or(string_eq_at(suf, 0, "eval"), lambda: string_eq_at(suf, 0, "exit"))
            )
        elif al_equal(__xar_case_k, 102):
            return al_or(
                string_eq_at(suf, 0, "fd_"),
                lambda: al_or(
                    string_eq_at(suf, 0, "ffi_"),
                    lambda: al_or(string_eq_at(suf, 0, "future"), lambda: string_eq_at(suf, 0, "force"))
                )
            )
        elif al_equal(__xar_case_k, 103):
            return string_eq_at(suf, 0, "getenv")
        elif al_equal(__xar_case_k, 108):
            return al_or(
                string_eq_at(suf, 0, "link"),
                lambda: al_or(string_eq_at(suf, 0, "load"), lambda: string_eq_at(suf, 0, "lib_"))
            )
        elif al_equal(__xar_case_k, 109):
            return al_or(
                string_eq_at(suf, 0, "mmap_"),
                lambda: al_or(
                    string_eq_at(suf, 0, "monitor"),
                    lambda: al_or(string_eq_at(suf, 0, "monotonic_"), lambda: string_eq_at(suf, 0, "make_pid"))
                )
            )
        elif al_equal(__xar_case_k, 110):
            return string_eq_at(suf, 0, "node_")
        elif al_equal(__xar_case_k, 112):
            return al_or(
                string_eq_at(suf, 0, "proc_"),
                lambda: al_or(
                    string_eq_at(suf, 0, "print"),
                    lambda: al_or(
                        string_eq_at(suf, 0, "pid_alive"),
                        lambda: al_or(
                            string_eq_at(suf, 0, "par_run"),
                            lambda: al_or(
                                string_eq_at(suf, 0, "pmap"),
                                lambda: al_or(string_eq_at(suf, 0, "pfold"), lambda: string_eq_at(suf, 0, "pal_"))
                            )
                        )
                    )
                )
            )
        elif al_equal(__xar_case_k, 114):
            return al_or(string_eq_at(suf, 0, "read_"), lambda: string_eq_at(suf, 0, "recv"))
        elif al_equal(__xar_case_k, 115):
            return al_or(
                string_eq_at(suf, 0, "sys_"),
                lambda: al_or(
                    string_eq_at(suf, 0, "shm_"),
                    lambda: al_or(
                        string_eq_at(suf, 0, "spawn"),
                        lambda: al_or(
                            string_eq_at(suf, 0, "send"),
                            lambda: al_or(
                                string_eq_at(suf, 0, "self"),
                                lambda: al_or(
                                    string_eq_at(suf, 0, "sleep"),
                                    lambda: al_or(
                                        string_eq_at(suf, 0, "secret_slot_random"),
                                        lambda: string_eq_at(suf, 0, "secret_slot_from_ffi")
                                    )
                                )
                            )
                        )
                    )
                )
            )
        elif al_equal(__xar_case_k, 116):
            return al_or(
                string_eq_at(suf, 0, "tcp_"),
                lambda: al_or(string_eq_at(suf, 0, "tcp6_"), lambda: string_eq_at(suf, 0, "trap_exit"))
            )
        elif al_equal(__xar_case_k, 117):
            return al_or(
                string_eq_at(suf, 0, "udp_"),
                lambda: al_or(
                    string_eq_at(suf, 0, "unix_"),
                    lambda: al_or(string_eq_at(suf, 0, "uring_"), lambda: string_eq_at(suf, 0, "unlink"))
                )
            )
        elif al_equal(__xar_case_k, 119):
            return al_or(string_eq_at(suf, 0, "write_"), lambda: string_eq_at(suf, 0, "wall_"))
        elif al_equal(__xar_case_k, 120):
            return al_or(string_eq_at(suf, 0, "xa_jit_"), lambda: string_eq_at(suf, 0, "xa_try"))
        else:
            return None

# Tier B fast path for an `rt_*` string already cleared by Tier A (`xav-amir-rt-callable-fast-p`).
# local
def xav_amir_rt_strict_unpriv_fast_p(lbl: str) -> bool:
    if al_truthy(string_eq_at(lbl, 0, "rt_b_")):
        return al_bool((not al_truthy(xav_amir_effectful_builtin_suffix_p(al_sub(lbl, 5, al_len(lbl))))))
    elif al_truthy(string_eq_at(lbl, 0, "rt_ffi_")):
        return None
    elif al_truthy(string_eq_at(lbl, 0, "rt_fbip_ffi_")):
        return None
    elif al_truthy(string_eq_at(lbl, 0, "rt_acr_")):
        return None
    else:
        return True

# Tier B (`--strict-unpriv`): true when `lbl` is permitted in capability-free pure unprivileged MIR.
# Rejects all `rt_ffi_*`, `rt_fbip_ffi_*`, `rt_acr_*`, and effectful `rt_b_*` entrypoints.
def xav_amir_rt_strict_unpriv_p(lbl) -> bool:
    if (not al_truthy(xav_amir_rt_callable_p(lbl))):
        return None
    elif (not stringp(lbl)):
        return None
    elif (not al_truthy(string_eq_at(lbl, 0, "rt_"))):
        return True
    else:
        return xav_amir_rt_strict_unpriv_fast_p(lbl)

# Tier B (`--strict-unpriv`): true when static builtin closure `lbl` (`rt_clo_*`) is pure and may be materialized.
def xav_amir_clo_strict_unpriv_p(lbl) -> bool:
    if (not stringp(lbl)):
        return True
    elif al_truthy(string_eq_at(lbl, 0, "rt_acr_clo_")):
        return None
    elif (not al_truthy(string_eq_at(lbl, 0, "rt_clo_"))):
        return True
    else:
        return al_bool((not al_truthy(xav_amir_effectful_builtin_suffix_p(al_sub(lbl, 7, al_len(lbl))))))

# Tier B (`--strict-unpriv`): true when `lbl` names an unverified cross-unit symbol: a label outside `rt_*` and
# outside this dump's function entries that carries an XAO object prefix, a cross-unit `xfn_`/`xfn:` entry, or a
# bare exported closure `xclo:<name>` whose `xfn:<name>` this dump does not define.
def xav_amir_strict_cross_unit_lbl_p(lbl, fn_entries: XaiStrSet) -> bool:
    if (not stringp(lbl)):
        return None
    elif al_truthy(string_eq_at(lbl, 0, "rt_")):
        return None
    elif (lbl in fn_entries):
        return None
    elif (xav_amir_objpfx_len(lbl) > 0):
        return True
    elif (al_truthy(string_eq_at(lbl, 0, "xfn_")) or al_truthy(string_eq_at(lbl, 0, "xfn:"))):
        return True
    elif al_truthy(string_eq_at(lbl, 0, "xclo:")):
        return al_bool((not (("xfn:" + al_sub(lbl, 5, al_len(lbl))) in fn_entries)))
    else:
        return None

# True when any 8-byte aligned frame slot in `[lo, hi)` is tagged raw, uninitialized, or a dead call-clobbered spill.
# local
def xav_amir_staged_slots_bad_p(rslots: XaiRslotsMap, lo: int, hi: int) -> bool:
    if (lo >= hi):
        return None
    elif al_truthy((
        lambda v:
            (
                al_bool((not (v is None))) and
                (
                    al_bool((not al_eq(v, sym("nfx")))) and
                    (al_bool((not al_eq(v, sym("nfx-nil")))) and al_bool((not al_eq(v, sym("fx")))))
                )
            )
    )(xav_rs_get(rslots, lo))):
        return True
    else:
        return xav_amir_staged_slots_bad_p(rslots, al_wrap((lo + 8)), hi)

# Check staged-argument frame window for `(count-reg, base-reg)`: fails closed unless `count-reg` has a proven
# unsigned upper bound `N = ub - 1`. When `N == 0`, `base-reg` is never dereferenced; when `N > 0`, `base-reg`
# MUST be a tracked frame pointer at an aligned offset inside both the allocated stack `[rsp+8 .. -8)` and the
# counted GC-slot window `[rbp - 8*(nslots+1) .. rbp - 8)` whose entire footprint `[off .. off + 8*N)` holds
# initialized tagged values and stays strictly below `-8`.
# local
def xav_amir_staged_window_err(st: XaiAmirSt, cnt_reg: int, base_reg: int, tgt: str, fn_name: str, idx: int) -> str:
    fpm = al_at(st, 10)
    ubnds = al_at(st, 11)
    um = al_at(st, 12)
    flags = al_at(st, 2)
    framed = xav_flag_pm(flags, 1)
    has_pushi = xav_flag_pm(flags, 2)
    nslots = al_at(st, 1)
    be = (None if al_num_eq(al_len(fpm), 0) else al_map_get_or(fpm, base_reg, None))
    if al_num_eq((um & xav_bitm(cnt_reg)), 0):
        return (fn_name + "@" + str(idx) + ": staged-array count in " + xav_reg_name(cnt_reg) + " has no proven upper bound for " + tgt)
    else:
        max_cnt = al_wrap((ubnds.get(cnt_reg) - 1))
        if (max_cnt <= 0):
            return ""
        elif ((be is None) or (not al_truthy(framed)) or (not al_truthy(has_pushi)) or (not numberp(be))):
            return (fn_name + "@" + str(idx) + ": staged-array base in " + xav_reg_name(base_reg) + " is not a counted frame pointer for " + tgt)
        else:
            rbp_off = al_wrap((be + 8))
            gc_lo = al_wrap((-8 * al_wrap((nslots + 1))))
            end_off = al_wrap((rbp_off + al_wrap((8 * max_cnt))))
            if (rbp_off < al_wrap((al_at(st, 0) + 8))):
                return (fn_name + "@" + str(idx) + ": staged-array base [rbp" + str(rbp_off) + "] below allocated stack rsp for " + tgt)
            elif ((rbp_off < gc_lo) or (rbp_off >= -8) or (not al_num_eq((rbp_off & 7), 0))):
                return (fn_name + "@" + str(idx) + ": staged-array base [rbp" + str(rbp_off) + "] outside counted GC window for " + tgt)
            elif (end_off > -8):
                return (fn_name + "@" + str(idx) + ": staged-array footprint [rbp" + str(rbp_off) + " + " + str(al_wrap((8 * max_cnt))) + ") overlaps protected frame header for " + tgt)
            elif al_truthy(xav_amir_staged_slots_bad_p(al_at(st, 6), rbp_off, end_off)):
                return (fn_name + "@" + str(idx) + ": staged-array footprint [rbp" + str(rbp_off) + ".." + str(end_off) + ") contains raw/uninit slot for " + tgt)
            else:
                return ""

# Check one SysV/closure argument register `r` at a call/jmp to `tgt` (or indirect when `tgt` is nil).
# local
def xav_amir_check_arg_reg(r: int, fpm: XaiFpMap, dm: int, tgt, allow_frame_r: int, allow_elbl_r: int, allow_tc_r: int, fn_name: str, idx: int) -> str:
    bit = xav_bitm(r)
    if ((not al_num_eq(r, allow_tc_r)) and (al_wrap((r + 16)) in fpm)):
        return (fn_name + "@" + str(idx) + ": thread-context pointer passed in " + xav_reg_name(r) + " to " + ("<indirect>" if (tgt is None) else str(tgt)))
    elif (not al_num_eq((al_map_get_or(fpm, 36, 0) & bit), 0)):
        return (fn_name + "@" + str(idx) + ": local code label passed in " + xav_reg_name(r) + " to " + ("<indirect>" if (tgt is None) else str(tgt)))
    elif ((not al_num_eq(r, allow_elbl_r)) and (not al_num_eq((al_map_get_or(fpm, 37, 0) & bit), 0))):
        return (fn_name + "@" + str(idx) + ": rip-relative label address passed in " + xav_reg_name(r) + " to " + ("<indirect>" if (tgt is None) else str(tgt)))
    elif ((not al_num_eq(r, allow_frame_r)) and (r in fpm)):
        return (fn_name + "@" + str(idx) + ": frame pointer passed in " + xav_reg_name(r) + " to " + ("<indirect>" if (tgt is None) else str(tgt)))
    elif ((not al_num_eq((dm & bit), 0)) and al_truthy(xav_amir_clob_arg_checked_p(tgt, r))):
        return (fn_name + "@" + str(idx) + ": call-clobbered register passed in " + xav_reg_name(r) + " to " + str(tgt))
    else:
        return ""

# True when a call-clobbered dead register (state slot 13) in `r` must be rejected at a transfer to `tgt`: every
# direct target but an indirect one (`nil`, whose arity is unknown), the published multi-value return registers
# (checked through the slot-13 publication bad flag instead), r10 of rt_call_clo (an output there) and the
# forwarded argument registers of rt_tail_guard (checked against the tail callee, xav-amir-tg-clob-err).
# local
def xav_amir_clob_arg_checked_p(tgt, r: int) -> bool:
    if (tgt is None):
        return None
    elif al_equal(tgt, "<mv-return>"):
        return None
    elif al_equal(tgt, "rt_call_clo"):
        return al_bool((not al_num_eq(r, 10)))
    elif al_equal(tgt, "rt_tail_guard"):
        return al_bool(al_num_eq(r, 11))
    else:
        return True

# Check every GPR set in `mask` (ascending register order) at a transfer to `tgt` with xav-amir-check-arg-reg.
def xav_amir_check_mask_regs(mask: int, r: int, fpm: XaiFpMap, dm: int, tgt, allow_frame_r: int, allow_elbl_r: int, allow_tc_r: int, fn_name: str, idx: int) -> str:
    if (al_num_eq(mask, 0) or (r >= 16)):
        return ""
    elif al_num_eq((mask & 1), 0):
        return xav_amir_check_mask_regs((mask >> 1), al_wrap((r + 1)), fpm, dm, tgt, allow_frame_r, allow_elbl_r, allow_tc_r, fn_name, idx)
    else:
        e = xav_amir_check_arg_reg(r, fpm, dm, tgt, allow_frame_r, allow_elbl_r, allow_tc_r, fn_name, idx)
        if (not al_equal(e, "")):
            return e
        else:
            return xav_amir_check_mask_regs((mask >> 1), al_wrap((r + 1)), fpm, dm, tgt, allow_frame_r, allow_elbl_r, allow_tc_r, fn_name, idx)

# Check the first `n` SysV GPR argument registers (`rdi, rsi, rdx, rcx, r8, r9`) in exact order with zero list allocation.
# local
def xav_amir_check_sysv_n(n: int, fpm: XaiFpMap, dm: int, tgt, allow_frame_r: int, allow_elbl_r: int, allow_tc_r: int, fn_name: str, idx: int) -> str:
    if (n <= 0):
        return ""
    else:
        e1 = xav_amir_check_arg_reg(7, fpm, dm, tgt, allow_frame_r, allow_elbl_r, allow_tc_r, fn_name, idx)
        if ((not al_equal(e1, "")) or (n <= 1)):
            return e1
        else:
            e2 = xav_amir_check_arg_reg(6, fpm, dm, tgt, allow_frame_r, allow_elbl_r, allow_tc_r, fn_name, idx)
            if ((not al_equal(e2, "")) or (n <= 2)):
                return e2
            else:
                e3 = xav_amir_check_arg_reg(2, fpm, dm, tgt, allow_frame_r, allow_elbl_r, allow_tc_r, fn_name, idx)
                if ((not al_equal(e3, "")) or (n <= 3)):
                    return e3
                else:
                    e4 = xav_amir_check_arg_reg(1, fpm, dm, tgt, allow_frame_r, allow_elbl_r, allow_tc_r, fn_name, idx)
                    if ((not al_equal(e4, "")) or (n <= 4)):
                        return e4
                    else:
                        e5 = xav_amir_check_arg_reg(8, fpm, dm, tgt, allow_frame_r, allow_elbl_r, allow_tc_r, fn_name, idx)
                        if ((not al_equal(e5, "")) or (n <= 5)):
                            return e5
                        else:
                            return xav_amir_check_arg_reg(9, fpm, dm, tgt, allow_frame_r, allow_elbl_r, allow_tc_r, fn_name, idx)

# Check closure-call argument registers `(7, 6, 2, 10)` in exact order with zero list allocation.
# local
def xav_amir_check_clo_regs(fpm: XaiFpMap, dm: int, tgt, allow_frame_r: int, fn_name: str, idx: int) -> str:
    e = xav_amir_check_sysv_n(3, fpm, dm, tgt, allow_frame_r, -1, -1, fn_name, idx)
    if (not al_equal(e, "")):
        return e
    else:
        return xav_amir_check_arg_reg(10, fpm, dm, tgt, allow_frame_r, -1, -1, fn_name, idx)

# Check `rt_tail_guard` argument registers `(7, 6, 2, 1, 8, 9, 10, 0, 11)` in exact order with zero list allocation.
# local
def xav_amir_check_tg_regs(fpm: XaiFpMap, dm: int, tgt, fn_name: str, idx: int) -> str:
    e = xav_amir_check_sysv_n(6, fpm, dm, tgt, -1, 11, -1, fn_name, idx)
    if (not al_equal(e, "")):
        return e
    else:
        e7 = xav_amir_check_arg_reg(10, fpm, dm, tgt, -1, 11, -1, fn_name, idx)
        if (not al_equal(e7, "")):
            return e7
        else:
            e8 = xav_amir_check_arg_reg(0, fpm, dm, tgt, -1, 11, -1, fn_name, idx)
            if (not al_equal(e8, "")):
                return e8
            else:
                return xav_amir_check_arg_reg(11, fpm, dm, tgt, -1, 11, -1, fn_name, idx)

# Exact fixed arity for `rt_b_*` helpers (low char buckets 'a'..'i', mirroring `xa-be-x64-rt-fixed-arity-b-lo`).
# local
def xav_amir_rt_arity_b_lo(nm: str, c5: int) -> int:
    __xar_case_k = c5
    if al_equal(__xar_case_k, 97):
        if al_equal(nm, "rt_b_assoc"):
            return 2
        elif al_equal(nm, "rt_b_append_file"):
            return 2
        elif al_equal(nm, "rt_b_at"):
            return 2
        elif al_equal(nm, "rt_b_adler32_combine"):
            return 3
        elif al_equal(nm, "rt_b_adler32_update"):
            return 4
        else:
            return -1
    elif al_equal(__xar_case_k, 98):
        if (al_equal(nm, "rt_b_bytes_byte") or
            al_equal(nm, "rt_b_bytes_u32") or
            al_equal(nm, "rt_b_bytes_u64") or
            al_equal(nm, "rt_b_bytes_concat") or
            al_equal(nm, "rt_b_bits_to_f64") or
            al_equal(nm, "rt_b_bytes_ascii_upcase") or
            al_equal(nm, "rt_b_bytes_ascii_downcase") or
            al_equal(nm, "rt_b_bytes_keccak_f1600") or
            al_equal(nm, "rt_b_bytes_sha512") or
            al_equal(nm, "rt_b_bytes_sha384") or
            al_equal(nm, "rt_b_bytes_sha1") or
            al_equal(nm, "rt_b_bytes_hmac_sha256_init") or
            al_equal(nm, "rt_b_bytes_sha256_midstate") or
            al_equal(nm, "rt_b_bytes_keccak_f1600_4x")):
            return 1
        elif (al_equal(nm, "rt_b_bytes_u32_at") or
            al_equal(nm, "rt_b_bytes_u64_at") or
            al_equal(nm, "rt_b_bytes_i64_at") or
            al_equal(nm, "rt_b_bytes_u16_at") or
            al_equal(nm, "rt_b_bytes_u56_at") or
            al_equal(nm, "rt_b_bytes_u16be_at") or
            al_equal(nm, "rt_b_bytes_u32be_at") or
            al_equal(nm, "rt_b_bytes_f64_at") or
            al_equal(nm, "rt_b_bytes_f32_at") or
            al_equal(nm, "rt_b_bytes_f64be_at") or
            al_equal(nm, "rt_b_bytes_skip_ws") or
            al_equal(nm, "rt_b_bytes_find_non_ascii") or
            al_equal(nm, "rt_b_bytes_scan_atom") or
            al_equal(nm, "rt_b_bytes_find_html_special") or
            al_equal(nm, "rt_b_bytes_aes128_ecb_block") or
            al_equal(nm, "rt_b_bytes_aes256_ecb_block") or
            al_equal(nm, "rt_b_bytes_aes128_ecb_decrypt_block") or
            al_equal(nm, "rt_b_bytes_aes256_ecb_decrypt_block") or
            al_equal(nm, "rt_b_bytes_hmac_sha1") or
            al_equal(nm, "rt_b_bytes_hmac_sha256_mac")):
            return 2
        elif (al_equal(nm, "rt_b_bytes_patch_u32") or
            al_equal(nm, "rt_b_bytes_write_file") or
            al_equal(nm, "rt_b_bytes_find_byte") or
            al_equal(nm, "rt_b_bytes_find_json_special") or
            al_equal(nm, "rt_b_bytes_skip_json_ws") or
            al_equal(nm, "rt_b_bytes_from_tvec") or
            al_equal(nm, "rt_b_bytes_to_i64_vec") or
            al_equal(nm, "rt_b_bytes_to_f64_vec") or
            al_equal(nm, "rt_b_bytes_to_i32_vec") or
            al_equal(nm, "rt_b_bytes_to_f32_vec") or
            al_equal(nm, "rt_b_bytes_crc32c") or
            al_equal(nm, "rt_b_bytes_keccak_absorb") or
            al_equal(nm, "rt_b_bytes_blake2b") or
            al_equal(nm, "rt_b_bytes_aes128_cbc_mac") or
            al_equal(nm, "rt_b_bytes_aes128_ctr32be") or
            al_equal(nm, "rt_b_bytes_modexp_ct")):
            return 3
        elif (al_equal(nm, "rt_b_bytes_find_byte_in") or
            al_equal(nm, "rt_b_bytes_xxh32") or
            al_equal(nm, "rt_b_bytes_xxh64") or
            al_equal(nm, "rt_b_bytes_xxh64_low") or
            al_equal(nm, "rt_b_bytes_aes128_gcm_seal") or
            al_equal(nm, "rt_b_bytes_aes128_gcm_open") or
            al_equal(nm, "rt_b_bytes_aes256_gcm_seal") or
            al_equal(nm, "rt_b_bytes_aes256_gcm_open") or
            al_equal(nm, "rt_b_bytes_aes128_gcm_seal_iv") or
            al_equal(nm, "rt_b_bytes_aes128_gcm_open_iv") or
            al_equal(nm, "rt_b_bytes_aes256_gcm_seal_iv") or
            al_equal(nm, "rt_b_bytes_aes256_gcm_open_iv") or
            al_equal(nm, "rt_b_bytes_chacha20_poly1305_seal") or
            al_equal(nm, "rt_b_bytes_chacha20_poly1305_open") or
            al_equal(nm, "rt_b_bytes_aes256_gcm_siv_seal") or
            al_equal(nm, "rt_b_bytes_aes256_gcm_siv_open") or
            al_equal(nm, "rt_b_bytes_keccak_sponge") or
            al_equal(nm, "rt_b_bytes_keccak_xof4x") or
            al_equal(nm, "rt_b_bytes_sha256_slice")):
            return 4
        elif (al_equal(nm, "rt_b_bytes_blake2b_param") or al_equal(nm, "rt_b_bytes_sha256_from_midstate")):
            return 5
        else:
            return -1
    elif al_equal(__xar_case_k, 99):
        if al_equal(nm, "rt_b_cons"):
            return 2
        elif al_equal(nm, "rt_b_char_code_at"):
            return 2
        elif al_equal(nm, "rt_b_cli_args"):
            return 0
        elif (al_equal(nm, "rt_b_car") or
            al_equal(nm, "rt_b_cdr") or
            al_equal(nm, "rt_b_cadr") or
            al_equal(nm, "rt_b_cddr") or
            al_equal(nm, "rt_b_caar") or
            al_equal(nm, "rt_b_cdar") or
            al_equal(nm, "rt_b_char_code")):
            return 1
        elif (al_equal(nm, "rt_b_crc32c_str") or
            al_equal(nm, "rt_b_crc32c_u8_vec") or
            al_equal(nm, "rt_b_crc32_ieee_str") or
            al_equal(nm, "rt_b_crc32_ieee_u8_vec")):
            return 4
        else:
            return -1
    elif al_equal(__xar_case_k, 101):
        if (al_equal(nm, "rt_b_eq") or al_equal(nm, "rt_b_equal") or al_equal(nm, "rt_b_elt")):
            return 2
        elif al_equal(nm, "rt_b_ext_bytes_f32_beam_search"):
            return 4
        elif al_equal(nm, "rt_b_ext_bytes_f32_certify_slab"):
            return 5
        elif al_equal(nm, "rt_b_ext_bytes_f32_dot_batch"):
            return 6
        else:
            return -1
    elif al_equal(__xar_case_k, 102):
        if (al_equal(nm, "rt_b_functionp") or
            al_equal(nm, "rt_b_futurep") or
            al_equal(nm, "rt_b_fixnump") or
            al_equal(nm, "rt_b_f64p") or
            al_equal(nm, "rt_b_f64_vecp") or
            al_equal(nm, "rt_b_f32_vecp") or
            al_equal(nm, "rt_b_f64") or
            al_equal(nm, "rt_b_f64_i64") or
            al_equal(nm, "rt_b_f64_to_int") or
            al_equal(nm, "rt_b_f64_to_str") or
            al_equal(nm, "rt_b_f64_sqrt") or
            al_equal(nm, "rt_b_f64_floor") or
            al_equal(nm, "rt_b_f64_ceil") or
            al_equal(nm, "rt_b_f64_trunc") or
            al_equal(nm, "rt_b_format_sexp") or
            al_equal(nm, "rt_b_format_program") or
            al_equal(nm, "rt_b_force") or
            al_equal(nm, "rt_b_future") or
            al_equal(nm, "rt_b_f64_vec_from_list") or
            al_equal(nm, "rt_b_f64_vec_len") or
            al_equal(nm, "rt_b_f64_vec_sum") or
            al_equal(nm, "rt_b_f64_vec_sum_u") or
            al_equal(nm, "rt_b_f32_vec_from_list") or
            al_equal(nm, "rt_b_f32_vec_len") or
            al_equal(nm, "rt_b_f32_vec_sum") or
            al_equal(nm, "rt_b_f64_to_bits") or
            al_equal(nm, "rt_b_f64_vec_scale_u") or
            al_equal(nm, "rt_b_f16_bits_to_f32") or
            al_equal(nm, "rt_b_f32_to_f16_bits")):
            return 1
        elif (al_equal(nm, "rt_b_f64_vec_axpy") or
            al_equal(nm, "rt_b_f64_vec_set") or
            al_equal(nm, "rt_b_f32_vec_set") or
            al_equal(nm, "rt_b_f64_beam_sort") or
            al_equal(nm, "rt_b_f64_vec_dot_sel") or
            al_equal(nm, "rt_b_f64_vec_mul_add1") or
            al_equal(nm, "rt_b_f64_fma") or
            al_equal(nm, "rt_b_f32_fma")):
            return 3
        elif al_truthy(xav_str_starts_with_p(nm, "rt_b_fd_")):
            return xav_amir_rt_arity_fd(nm)
        elif (al_equal(nm, "rt_b_f64_beam_reset") or al_equal(nm, "rt_b_f64_vec_mask_dot")):
            return 4
        elif (al_equal(nm, "rt_b_f64_vec_filter_sel") or
            al_equal(nm, "rt_b_f64_vec_scatter_add") or
            al_equal(nm, "rt_b_f32_vec_dot_at")):
            return 5
        elif (al_equal(nm, "rt_b_f64_beam_merge") or
            al_equal(nm, "rt_b_f64_vec_mask_filter") or
            al_equal(nm, "rt_b_f64_vec_scatter_add2") or
            al_equal(nm, "rt_b_f32_beam_search") or
            al_equal(nm, "rt_b_f32_beam_step") or
            al_equal(nm, "rt_b_f32_vec_dot_batch") or
            al_equal(nm, "rt_b_f32_vec_dot_rows") or
            al_equal(nm, "rt_b_f32_vec_rng_select")):
            return 6
        elif (al_truthy(xav_str_starts_with_p(nm, "rt_b_fx")) or
            al_truthy(xav_str_starts_with_p(nm, "rt_b_f64_")) or
            al_truthy(xav_str_starts_with_p(nm, "rt_b_f32_"))):
            return 2
        else:
            return -1
    elif al_equal(__xar_case_k, 103):
        if (al_equal(nm, "rt_b_gt") or al_equal(nm, "rt_b_ge") or al_equal(nm, "rt_b_get")):
            return 2
        else:
            return -1
    elif al_equal(__xar_case_k, 104):
        if (al_equal(nm, "rt_b_hmac_sha256") or al_equal(nm, "rt_b_has")):
            return 2
        else:
            return -1
    elif al_equal(__xar_case_k, 105):
        if (al_equal(nm, "rt_b_int") or
            al_equal(nm, "rt_b_i64_vecp") or
            al_equal(nm, "rt_b_i32_vecp") or
            al_equal(nm, "rt_b_i64_bit_raw") or
            al_equal(nm, "rt_b_i64_popcnt") or
            al_equal(nm, "rt_b_i64_ctz") or
            al_equal(nm, "rt_b_i64_clz") or
            al_equal(nm, "rt_b_i64_vec_from_list") or
            al_equal(nm, "rt_b_i64_vec_len") or
            al_equal(nm, "rt_b_i64_vec_sum") or
            al_equal(nm, "rt_b_i32_vec_from_list") or
            al_equal(nm, "rt_b_i32_vec_len") or
            al_equal(nm, "rt_b_i32_vec_sum")):
            return 1
        elif (al_equal(nm, "rt_b_i64_vec_set") or al_equal(nm, "rt_b_i32_vec_set")):
            return 3
        elif (al_equal(nm, "rt_b_i32_vec_filter_sel") or
            al_equal(nm, "rt_b_i32_vec_hist") or
            al_equal(nm, "rt_b_i64_vec_radix_part8") or
            al_equal(nm, "rt_b_i64_vec_hash_sum") or
            al_equal(nm, "rt_b_i64_vec_ntt") or
            al_equal(nm, "rt_b_i64_vec_pqmul") or
            al_equal(nm, "rt_b_i64_vec_ecc")):
            return 4
        elif (al_equal(nm, "rt_b_i32_vec_mask_range") or al_equal(nm, "rt_b_i32_vec_filter_range")):
            return 5
        elif (al_equal(nm, "rt_b_i32_vec_pack_cond") or al_equal(nm, "rt_b_i32_vec_argon2_fill_block")):
            return 6
        elif (al_truthy(xav_str_starts_with_p(nm, "rt_b_i64_vec_")) or
            al_truthy(xav_str_starts_with_p(nm, "rt_b_i32_vec_"))):
            return 2
        else:
            return -1
    else:
        return -1

# Exact SysV GPR arity (or -1) of the `rt_b_fd_*` file-descriptor and mmap helpers (`src/xa_air_rt_w1_fd.aln`,
# `src/xa_air_rt_w1_uring.aln`), so a call reads exactly its argument registers rather than all six.
# local
def xav_amir_rt_arity_fd(nm: str) -> int:
    if (al_equal(nm, "rt_b_fd_close") or
        al_equal(nm, "rt_b_fd_size") or
        al_equal(nm, "rt_b_fd_fdatasync") or
        al_equal(nm, "rt_b_fd_fsync_dir") or
        al_equal(nm, "rt_b_fd_munmap") or
        al_equal(nm, "rt_b_fd_mmap_len")):
        return 1
    elif (al_equal(nm, "rt_b_fd_write_append") or
        al_equal(nm, "rt_b_fd_ftruncate") or
        al_equal(nm, "rt_b_fd_flock") or
        al_equal(nm, "rt_b_fd_mmap_read_i64")):
        return 2
    elif (al_equal(nm, "rt_b_fd_open") or
        al_equal(nm, "rt_b_fd_pread") or
        al_equal(nm, "rt_b_fd_pwrite") or
        al_equal(nm, "rt_b_fd_pread_u8") or
        al_equal(nm, "rt_b_fd_fallocate") or
        al_equal(nm, "rt_b_fd_fallocate_keep_size") or
        al_equal(nm, "rt_b_fd_mmap_ro") or
        al_equal(nm, "rt_b_fd_mmap_read_u8") or
        al_equal(nm, "rt_b_fd_mmap_read_i64_vec") or
        al_equal(nm, "rt_b_fd_mmap_read_f64_vec") or
        al_equal(nm, "rt_b_fd_mmap_read_i32_vec") or
        al_equal(nm, "rt_b_fd_mmap_read_f32_vec")):
        return 3
    elif al_equal(nm, "rt_b_fd_pwrite_u8"):
        return 5
    else:
        return -1

# Exact fixed arity for `rt_b_*` helpers (high char buckets 'l'..'x', mirroring `xa-be-x64-rt-fixed-arity-b-hi`).
# local
def xav_amir_rt_arity_b_hi(nm: str, c5: int) -> int:
    __xar_case_k = c5
    if al_equal(__xar_case_k, 108):
        if (al_equal(nm, "rt_b_len") or al_equal(nm, "rt_b_length") or al_equal(nm, "rt_b_list_to_vec")):
            return 1
        elif (al_equal(nm, "rt_b_lt") or al_equal(nm, "rt_b_le")):
            return 2
        else:
            return -1
    elif al_equal(__xar_case_k, 109):
        if al_equal(nm, "rt_b_make_map"):
            return 0
        elif al_equal(nm, "rt_b_monotonic_ns"):
            return 0
        elif (al_equal(nm, "rt_b_map_put") or
            al_equal(nm, "rt_b_map_fold") or
            al_equal(nm, "rt_b_map_get_id_sub") or
            al_equal(nm, "rt_b_map_get_str_sub")):
            return 3
        elif (al_equal(nm, "rt_b_mapp") or
            al_equal(nm, "rt_b_map_len") or
            al_equal(nm, "rt_b_map_keys") or
            al_equal(nm, "rt_b_map_from_pairs") or
            al_equal(nm, "rt_b_mmap_file") or
            al_equal(nm, "rt_b_monitor")):
            return 1
        elif (al_equal(nm, "rt_b_map_get") or
            al_equal(nm, "rt_b_map_has") or
            al_equal(nm, "rt_b_map_del") or
            al_equal(nm, "rt_b_map_get_raw") or
            al_equal(nm, "rt_b_map_has_raw") or
            al_equal(nm, "rt_b_map_get_sym_raw") or
            al_equal(nm, "rt_b_map_has_sym_raw") or
            al_equal(nm, "rt_b_map_merge") or
            al_equal(nm, "rt_b_member") or
            al_equal(nm, "rt_b_make_pid")):
            return 2
        else:
            return -1
    elif al_equal(__xar_case_k, 110):
        if al_equal(nm, "rt_b_nth"):
            return 2
        elif (al_equal(nm, "rt_b_null") or
            al_equal(nm, "rt_b_not") or
            al_equal(nm, "rt_b_numberp") or
            al_equal(nm, "rt_b_number_to_string")):
            return 1
        elif (al_equal(nm, "rt_b_num_eq") or al_equal(nm, "rt_b_node_listen")):
            return 2
        elif al_equal(nm, "rt_b_node_connect"):
            return 3
        else:
            return -1
    elif al_equal(__xar_case_k, 112):
        if al_equal(nm, "rt_b_pvec_new"):
            return 0
        elif al_equal(nm, "rt_b_put"):
            return 3
        elif al_equal(nm, "rt_b_pfold"):
            return 4
        elif (al_equal(nm, "rt_b_pairp") or
            al_equal(nm, "rt_b_pidp") or
            al_equal(nm, "rt_b_parse_lisp") or
            al_equal(nm, "rt_b_par_run") or
            al_equal(nm, "rt_b_print_str") or
            al_equal(nm, "rt_b_print_err_str") or
            al_equal(nm, "rt_b_proc_spawn") or
            al_equal(nm, "rt_b_proc_read_line") or
            al_equal(nm, "rt_b_proc_wait") or
            al_equal(nm, "rt_b_pvecp") or
            al_equal(nm, "rt_b_pvec_len")):
            return 1
        elif (al_equal(nm, "rt_b_pmap") or
            al_equal(nm, "rt_b_pmap_vec") or
            al_equal(nm, "rt_b_proc_write") or
            al_equal(nm, "rt_b_pvec_ref") or
            al_equal(nm, "rt_b_pvec_push")):
            return 2
        else:
            return -1
    elif al_equal(__xar_case_k, 114):
        if (al_equal(nm, "rt_b_read_line") or
            al_equal(nm, "rt_b_recv") or
            al_equal(nm, "rt_b_recv_stash_take")):
            return 0
        elif (al_equal(nm, "rt_b_reverse") or
            al_equal(nm, "rt_b_read_file") or
            al_equal(nm, "rt_b_recv_timeout") or
            al_equal(nm, "rt_b_recv_deadline") or
            al_equal(nm, "rt_b_recv_mbox_raw") or
            al_equal(nm, "rt_b_recv_stash_put")):
            return 1
        else:
            return -1
    elif al_equal(__xar_case_k, 115):
        if (al_equal(nm, "rt_b_sys_argv") or
            al_equal(nm, "rt_b_sys_time_ns") or
            al_equal(nm, "rt_b_sys_wall_seconds") or
            al_equal(nm, "rt_b_sys_getcwd") or
            al_equal(nm, "rt_b_self")):
            return 0
        elif (al_equal(nm, "rt_b_secret_slot_aead_seal_into") or
            al_equal(nm, "rt_b_secret_slot_aead_open_into") or
            al_equal(nm, "rt_b_secret_slot_quic_1rtt_seal_into") or
            al_equal(nm, "rt_b_secret_slot_quic_1rtt_open_into")):
            return 6
        elif (al_equal(nm, "rt_b_secret_slot_aead_seal") or
            al_equal(nm, "rt_b_secret_slot_aead_open") or
            al_equal(nm, "rt_b_secret_slot_tls13_seal")):
            return 5
        elif (al_equal(nm, "rt_b_sys_fd_write_bytes") or
            al_equal(nm, "rt_b_secret_slot_hkdf_expand") or
            al_equal(nm, "rt_b_secret_slot_tls13_open")):
            return 4
        elif al_equal(nm, "rt_b_strbuf_push_slice"):
            return 4
        elif (al_equal(nm, "rt_b_substring") or
            al_equal(nm, "rt_b_string_eq_at") or
            al_equal(nm, "rt_b_string_find") or
            al_equal(nm, "rt_b_slice") or
            al_equal(nm, "rt_b_shm_ring_call") or
            al_equal(nm, "rt_b_sys_fd_read_ptr") or
            al_equal(nm, "rt_b_sys_fd_read_exact_ptr") or
            al_equal(nm, "rt_b_sys_fd_write_ptr") or
            al_equal(nm, "rt_b_strbuf_push_backref") or
            al_equal(nm, "rt_b_secret_slot_hmac_into") or
            al_equal(nm, "rt_b_secret_slot_hkdf_iv12") or
            al_equal(nm, "rt_b_secret_slot_slice")):
            return 3
        elif (al_equal(nm, "rt_b_string_ref") or
            al_equal(nm, "rt_b_string_join") or
            al_equal(nm, "rt_b_spawn") or
            al_equal(nm, "rt_b_send") or
            al_equal(nm, "rt_b_sys_rename") or
            al_equal(nm, "rt_b_sys_exec") or
            al_equal(nm, "rt_b_sys_fd_read_bytes") or
            al_equal(nm, "rt_b_slice_ref") or
            al_equal(nm, "rt_b_slice_eq") or
            al_equal(nm, "rt_b_secret_slot_aes128_ecb") or
            al_equal(nm, "rt_b_secret_slot_ct_eq") or
            al_equal(nm, "rt_b_secret_slot_concat") or
            al_equal(nm, "rt_b_secret_slot_from_ffi") or
            al_truthy(xav_str_starts_with_p(nm, "rt_b_strbuf_push_"))):
            return 2
        elif (al_equal(nm, "rt_b_symbolp") or
            al_equal(nm, "rt_b_stringp") or
            al_equal(nm, "rt_b_slicep") or
            al_equal(nm, "rt_b_strbufp") or
            al_equal(nm, "rt_b_string_length") or
            al_equal(nm, "rt_b_slice_len") or
            al_equal(nm, "rt_b_str") or
            al_equal(nm, "rt_b_sym") or
            al_equal(nm, "rt_b_string_downcase") or
            al_equal(nm, "rt_b_string_to_symbol") or
            al_equal(nm, "rt_b_symbol_to_string") or
            al_equal(nm, "rt_b_string_to_number") or
            al_equal(nm, "rt_b_sha256") or
            al_equal(nm, "rt_b_sys_stat") or
            al_equal(nm, "rt_b_sys_lstat") or
            al_equal(nm, "rt_b_sys_readlink") or
            al_equal(nm, "rt_b_sys_mkdir") or
            al_equal(nm, "rt_b_sys_unlink") or
            al_equal(nm, "rt_b_sys_readdir") or
            al_equal(nm, "rt_b_slice_to_string") or
            al_equal(nm, "rt_b_slice_to_symbol") or
            al_equal(nm, "rt_b_shm_ring_attach") or
            al_equal(nm, "rt_b_shm_ring_close") or
            al_equal(nm, "rt_b_strbuf_new") or
            al_equal(nm, "rt_b_sys_random_bytes") or
            al_equal(nm, "rt_b_secret_slot_from_bytes") or
            al_equal(nm, "rt_b_secret_slot_random") or
            al_equal(nm, "rt_b_secret_slot_len") or
            al_equal(nm, "rt_b_secret_slot_live_p") or
            al_equal(nm, "rt_b_secret_slot_wipe") or
            al_equal(nm, "rt_b_strbuf_len") or
            al_equal(nm, "rt_b_strbuf_to_str") or
            al_equal(nm, "rt_b_strbuf_clear")):
            return 1
        else:
            return -1
    elif al_equal(__xar_case_k, 117):
        if al_equal(nm, "rt_b_uring_probe"):
            return 0
        elif (al_equal(nm, "rt_b_u64") or
            al_equal(nm, "rt_b_u64_to_i64") or
            al_equal(nm, "rt_b_u64_not") or
            al_equal(nm, "rt_b_u64_bswap")):
            return 1
        elif (al_equal(nm, "rt_b_u64_add") or
            al_equal(nm, "rt_b_u64_sub") or
            al_equal(nm, "rt_b_u64_mul") or
            al_equal(nm, "rt_b_u64_mulhi") or
            al_equal(nm, "rt_b_u64_div") or
            al_equal(nm, "rt_b_u64_rem") or
            al_equal(nm, "rt_b_u64_add_carry") or
            al_equal(nm, "rt_b_u64_sub_borrow") or
            al_equal(nm, "rt_b_u64_and") or
            al_equal(nm, "rt_b_u64_or") or
            al_equal(nm, "rt_b_u64_xor") or
            al_equal(nm, "rt_b_u64_shl") or
            al_equal(nm, "rt_b_u64_shr") or
            al_equal(nm, "rt_b_u64_sar") or
            al_equal(nm, "rt_b_u64_rotl") or
            al_equal(nm, "rt_b_u64_rotr") or
            al_equal(nm, "rt_b_u64_eq") or
            al_equal(nm, "rt_b_u64_lt") or
            al_equal(nm, "rt_b_u64_le") or
            al_equal(nm, "rt_b_u64_gt") or
            al_equal(nm, "rt_b_u64_ge")):
            return 2
        elif (al_equal(nm, "rt_b_uring_open") or al_equal(nm, "rt_b_uring_close")):
            return 1
        elif (al_equal(nm, "rt_b_uring_batch_pwrite_sync") or
            al_equal(nm, "rt_b_uring_ring_pread_u8") or
            al_equal(nm, "rt_b_u8_vec_fill")):
            return 4
        elif (al_equal(nm, "rt_b_uring_ring_pwrite_sync") or
            al_equal(nm, "rt_b_u8_vec_copy_str_2d") or
            al_equal(nm, "rt_b_u8_vec_copy") or
            al_equal(nm, "rt_b_u8_vec_eq_range")):
            return 5
        elif (al_equal(nm, "rt_b_unix_read_line_bounded") or
            al_equal(nm, "rt_b_unix_write_bounded") or
            al_equal(nm, "rt_b_u8_vec_set") or
            al_equal(nm, "rt_b_u8_vec_set_u16") or
            al_equal(nm, "rt_b_u8_vec_set_u32") or
            al_equal(nm, "rt_b_u8_vec_set_u56") or
            al_equal(nm, "rt_b_u8_vec_find") or
            al_equal(nm, "rt_b_u8_vec_copy_str") or
            al_equal(nm, "rt_b_uring_batch_pread_u8")):
            return 3
        elif (al_equal(nm, "rt_b_unix_write") or
            al_equal(nm, "rt_b_u8_vec_make") or
            al_equal(nm, "rt_b_u8_vec_ref") or
            al_equal(nm, "rt_b_u8_vec_u16_at") or
            al_equal(nm, "rt_b_u8_vec_u32_at") or
            al_equal(nm, "rt_b_u8_vec_u56_at")):
            return 2
        elif (al_equal(nm, "rt_b_unix_listen") or
            al_equal(nm, "rt_b_unix_accept") or
            al_equal(nm, "rt_b_unix_connect") or
            al_equal(nm, "rt_b_unix_read_line") or
            al_equal(nm, "rt_b_unix_close") or
            al_equal(nm, "rt_b_u8_vecp") or
            al_equal(nm, "rt_b_u8_vec_from_list") or
            al_equal(nm, "rt_b_u8_vec_len") or
            al_equal(nm, "rt_b_u8_vec_sum")):
            return 1
        elif (al_equal(nm, "rt_b_u8_vec_adc_rows") or
            al_equal(nm, "rt_b_u8_vec_hamming_rows") or
            al_equal(nm, "rt_b_u8_vec_blit_2d")):
            return 6
        else:
            return -1
    elif al_equal(__xar_case_k, 118):
        if (al_equal(nm, "rt_b_vec_ref") or
            al_equal(nm, "rt_b_vec_make") or
            al_equal(nm, "rt_b_vecx_append") or
            al_equal(nm, "rt_b_vecx_push") or
            al_equal(nm, "rt_b_vecx_take") or
            al_equal(nm, "rt_b_vecx_drop")):
            return 2
        elif (al_equal(nm, "rt_b_vec_set") or al_equal(nm, "rt_b_vecx_sub")):
            return 3
        elif (al_equal(nm, "rt_b_vecp") or al_equal(nm, "rt_b_vec_len") or al_equal(nm, "rt_b_vecx_tail")):
            return 1
        else:
            return -1
    elif al_equal(__xar_case_k, 119):
        if al_equal(nm, "rt_b_write_stdout"):
            return 1
        elif (al_equal(nm, "rt_b_write_file") or al_equal(nm, "rt_b_write_elf_raw")):
            return 2
        else:
            return -1
    elif al_equal(__xar_case_k, 120):
        if al_equal(nm, "rt_b_xa_try"):
            return 1
        elif al_equal(nm, "rt_b_xa_jit_call"):
            return 3
        else:
            return -1
    else:
        return -1

# Exact SysV GPR arity (`0..6`, or `-1` if unknown) for Tier A `rt_ffi_*` helpers (matches `src/xa_air_rt_pal_ffi.aln`
# and `src/xa_comp_mac.aln`; `rt_ffi_box_f64` takes its `f64` argument in `xmm0`, so its GPR arity is 0).
# local
def xav_amir_rt_arity_ffi(nm: str) -> int:
    if (al_len(nm) < 9):
        return -1
    else:
        __xar_case_k = al_at(nm, 7)
        if al_equal(__xar_case_k, 97):
            if al_equal(nm, "rt_ffi_alloc_buf"):
                return 1
            else:
                return -1
        elif al_equal(__xar_case_k, 98):
            if al_equal(nm, "rt_ffi_box_f64"):
                return 0
            elif (al_equal(nm, "rt_ffi_bool_to_val") or al_equal(nm, "rt_ffi_bmi2_probe")):
                return 1
            else:
                return -1
        elif al_equal(__xar_case_k, 99):
            if (al_equal(nm, "rt_ffi_cleanup_pop_one") or al_equal(nm, "rt_ffi_clear_last_err")):
                return 0
            elif (al_equal(nm, "rt_ffi_cleanup_unwind") or al_equal(nm, "rt_ffi_cstr_to_val")):
                return 1
            elif al_equal(nm, "rt_ffi_copy_at"):
                return 5
            else:
                return -1
        elif al_equal(__xar_case_k, 101):
            if al_equal(nm, "rt_ffi_ext_bytes_wrap"):
                return 1
            else:
                return -1
        elif al_equal(__xar_case_k, 102):
            if al_equal(nm, "rt_ffi_free_buf"):
                return 2
            elif (al_equal(nm, "rt_ffi_f64_dot_norm_ptr") or
                al_equal(nm, "rt_ffi_f64_dot_ptr") or
                al_equal(nm, "rt_ffi_f64_dot_ptr_u") or
                al_equal(nm, "rt_ffi_find_json_special")):
                return 3
            else:
                return -1
        elif al_equal(__xar_case_k, 104):
            if (al_equal(nm, "rt_ffi_handle_new") or
                al_equal(nm, "rt_ffi_handle_get") or
                al_equal(nm, "rt_ffi_handle_take") or
                al_equal(nm, "rt_ffi_handle_poison") or
                al_equal(nm, "rt_ffi_handle_free") or
                al_equal(nm, "rt_ffi_handle_valid_p")):
                return 1
            elif (al_equal(nm, "rt_ffi_handle_set") or al_equal(nm, "rt_ffi_handle_put")):
                return 2
            else:
                return -1
        elif al_equal(__xar_case_k, 105):
            if al_equal(nm, "rt_ffi_i64_to_val"):
                return 1
            else:
                return -1
        elif al_equal(__xar_case_k, 108):
            if (al_equal(nm, "rt_ffi_leb128_dec_bmi2") or al_equal(nm, "rt_ffi_leb128_enc_bmi2")):
                return 5
            else:
                return -1
        elif al_equal(__xar_case_k, 109):
            if (al_equal(nm, "rt_ffi_memcpy") or al_equal(nm, "rt_ffi_memset")):
                return 3
            elif al_equal(nm, "rt_ffi_memeq"):
                return 5
            else:
                return -1
        elif al_equal(__xar_case_k, 110):
            if al_equal(nm, "rt_ffi_null_ptr"):
                return 0
            else:
                return -1
        elif al_equal(__xar_case_k, 112):
            if al_equal(nm, "rt_ffi_ptr_null_p"):
                return 1
            elif al_equal(nm, "rt_ffi_ptr_add"):
                return 2
            elif (al_equal(nm, "rt_ffi_parse_f64_to") or al_equal(nm, "rt_ffi_parse_i64_to")):
                return 5
            else:
                return -1
        elif al_equal(__xar_case_k, 114):
            if (al_equal(nm, "rt_ffi_read_bytes") or
                al_equal(nm, "rt_ffi_read_cstr") or
                al_equal(nm, "rt_ffi_read_f32") or
                al_equal(nm, "rt_ffi_read_f64") or
                al_equal(nm, "rt_ffi_read_f64_vec") or
                al_equal(nm, "rt_ffi_read_i32") or
                al_equal(nm, "rt_ffi_read_i64") or
                al_equal(nm, "rt_ffi_read_i64_fx") or
                al_equal(nm, "rt_ffi_read_i64_vec") or
                al_equal(nm, "rt_ffi_read_str") or
                al_equal(nm, "rt_ffi_read_u32") or
                al_equal(nm, "rt_ffi_read_u32_be") or
                al_equal(nm, "rt_ffi_read_u64_be") or
                al_equal(nm, "rt_ffi_read_u8")):
                return 2
            elif al_equal(nm, "rt_ffi_read_f64_vec_into"):
                return 3
            elif (al_equal(nm, "rt_ffi_read_leb128_to") or
                al_equal(nm, "rt_ffi_read_zigzag_array") or
                al_equal(nm, "rt_ffi_read_zigzag_to")):
                return 5
            else:
                return -1
        elif al_equal(__xar_case_k, 115):
            if al_equal(nm, "rt_ffi_state_get"):
                return 0
            elif (al_equal(nm, "rt_ffi_secret_alloc") or
                al_equal(nm, "rt_ffi_set_last_err_val") or
                al_equal(nm, "rt_ffi_state_set")):
                return 1
            elif al_equal(nm, "rt_ffi_set_last_err"):
                return 2
            elif (al_equal(nm, "rt_ffi_skip_json_ws") or al_equal(nm, "rt_ffi_span_eq")):
                return 3
            elif al_equal(nm, "rt_ffi_scan_copy_json_str"):
                return 6
            else:
                return -1
        elif al_equal(__xar_case_k, 117):
            if al_equal(nm, "rt_ffi_u64_to_val"):
                return 1
            else:
                return -1
        elif al_equal(__xar_case_k, 118):
            if (al_equal(nm, "rt_ffi_val_to_bool") or
                al_equal(nm, "rt_ffi_val_to_cstr_buf") or
                al_equal(nm, "rt_ffi_val_to_f32") or
                al_equal(nm, "rt_ffi_val_to_f64") or
                al_equal(nm, "rt_ffi_val_to_i32") or
                al_equal(nm, "rt_ffi_val_to_i64") or
                al_equal(nm, "rt_ffi_val_to_u32") or
                al_equal(nm, "rt_ffi_val_to_u64")):
                return 1
            else:
                return -1
        elif al_equal(__xar_case_k, 119):
            if (al_equal(nm, "rt_ffi_write_bytes") or
                al_equal(nm, "rt_ffi_write_f32") or
                al_equal(nm, "rt_ffi_write_f64") or
                al_equal(nm, "rt_ffi_write_f64_vec") or
                al_equal(nm, "rt_ffi_write_i32") or
                al_equal(nm, "rt_ffi_write_i64") or
                al_equal(nm, "rt_ffi_write_i64_vec") or
                al_equal(nm, "rt_ffi_write_u32_be") or
                al_equal(nm, "rt_ffi_write_u64_be") or
                al_equal(nm, "rt_ffi_write_u8")):
                return 3
            elif (al_equal(nm, "rt_ffi_write_i64_dec") or
                al_equal(nm, "rt_ffi_write_leb128") or
                al_equal(nm, "rt_ffi_write_zigzag")):
                return 4
            elif (al_equal(nm, "rt_ffi_write_zigzag_array") or al_equal(nm, "rt_ffi_write_zigzag_from")):
                return 5
            else:
                return -1
        elif al_equal(__xar_case_k, 122):
            if al_equal(nm, "rt_ffi_zeroize"):
                return 2
            else:
                return -1
        else:
            return -1

# Public ACR entrypoints emitted by the ACR pass and their exact SysV GPR arities (`0..6`).
# Return -1 for everything else, including raw reactor, dirty worker, and UDP buffer helpers.
# local
def xav_amir_rt_arity_acr(nm: str) -> int:
    if (al_len(nm) < 9):
        return -1
    elif al_truthy(string_eq_at(nm, 7, "io_")):
        if (al_equal(nm, "rt_acr_io_read_line") or al_equal(nm, "rt_acr_io_sys_getcwd")):
            return 0
        elif (al_equal(nm, "rt_acr_io_proc_read_line") or
            al_equal(nm, "rt_acr_io_proc_spawn") or
            al_equal(nm, "rt_acr_io_proc_wait") or
            al_equal(nm, "rt_acr_io_read_file") or
            al_equal(nm, "rt_acr_io_sys_lstat") or
            al_equal(nm, "rt_acr_io_sys_mkdir") or
            al_equal(nm, "rt_acr_io_sys_readdir") or
            al_equal(nm, "rt_acr_io_sys_readlink") or
            al_equal(nm, "rt_acr_io_sys_stat") or
            al_equal(nm, "rt_acr_io_sys_unlink") or
            al_equal(nm, "rt_acr_io_fd_fdatasync") or
            al_equal(nm, "rt_acr_io_fd_fsync_dir")):
            return 1
        elif (al_equal(nm, "rt_acr_io_append_file") or
            al_equal(nm, "rt_acr_io_proc_write") or
            al_equal(nm, "rt_acr_io_sys_exec") or
            al_equal(nm, "rt_acr_io_sys_rename") or
            al_equal(nm, "rt_acr_io_write_file") or
            al_equal(nm, "rt_acr_io_fd_flock")):
            return 2
        elif (al_equal(nm, "rt_acr_io_bytes_write_file") or al_equal(nm, "rt_acr_io_shm_ring_call")):
            return 3
        else:
            return -1
    elif al_truthy(string_eq_at(nm, 7, "tcp")):
        if (al_equal(nm, "rt_acr_tcp_close") or
            al_equal(nm, "rt_acr_tcp_listen") or
            al_equal(nm, "rt_acr_tcp_listen_reuseport") or
            al_equal(nm, "rt_acr_tcp6_listen") or
            al_equal(nm, "rt_acr_tcp6_listen_reuseport")):
            return 1
        elif al_equal(nm, "rt_acr_tcp_accept"):
            return 2
        elif (al_equal(nm, "rt_acr_tcp_connect") or
            al_equal(nm, "rt_acr_tcp6_connect") or
            al_equal(nm, "rt_acr_tcp_read") or
            al_equal(nm, "rt_acr_tcp_sendfile") or
            al_equal(nm, "rt_acr_tcp_write")):
            return 3
        elif al_equal(nm, "rt_acr_tcp_owner_cas"):
            return 4
        else:
            return -1
    elif al_truthy(string_eq_at(nm, 7, "udp_")):
        if al_equal(nm, "rt_acr_udp_close"):
            return 1
        elif (al_equal(nm, "rt_acr_udp_bind") or al_equal(nm, "rt_acr_udp_set_gro")):
            return 2
        elif (al_equal(nm, "rt_acr_udp_recv_from") or al_equal(nm, "rt_acr_udp_recv_gro")):
            return 3
        elif al_equal(nm, "rt_acr_udp_recv_batch"):
            return 4
        elif (al_equal(nm, "rt_acr_udp_send_batch") or al_equal(nm, "rt_acr_udp_send_to")):
            return 5
        elif al_equal(nm, "rt_acr_udp_send_gso"):
            return 6
        else:
            return -1
    elif al_truthy(string_eq_at(nm, 7, "unix_")):
        if (al_equal(nm, "rt_acr_unix_accept") or
            al_equal(nm, "rt_acr_unix_close") or
            al_equal(nm, "rt_acr_unix_connect") or
            al_equal(nm, "rt_acr_unix_listen") or
            al_equal(nm, "rt_acr_unix_read_line")):
            return 1
        elif al_equal(nm, "rt_acr_unix_write"):
            return 2
        elif (al_equal(nm, "rt_acr_unix_read_line_bounded") or al_equal(nm, "rt_acr_unix_write_bounded")):
            return 3
        else:
            return -1
    elif (al_equal(nm, "rt_acr_make_ref") or
        al_equal(nm, "rt_acr_poll") or
        al_equal(nm, "rt_acr_recv") or
        al_equal(nm, "rt_acr_self") or
        al_equal(nm, "rt_acr_sys_time_ns") or
        al_equal(nm, "rt_acr_sys_wall_seconds")):
        return 0
    elif (al_equal(nm, "rt_acr_demonitor") or
        al_equal(nm, "rt_acr_force") or
        al_equal(nm, "rt_acr_future") or
        al_equal(nm, "rt_acr_recv_deadline") or
        al_equal(nm, "rt_acr_link") or
        al_equal(nm, "rt_acr_monitor") or
        al_equal(nm, "rt_acr_monotonic_ns") or
        al_equal(nm, "rt_acr_par_run") or
        al_equal(nm, "rt_acr_pid_alive") or
        al_equal(nm, "rt_acr_recv_f64_vec") or
        al_equal(nm, "rt_acr_recv_i64_vec") or
        al_equal(nm, "rt_acr_recv_mbox_raw") or
        al_equal(nm, "rt_acr_recv_timeout") or
        al_equal(nm, "rt_acr_trap_exit") or
        al_equal(nm, "rt_acr_unlink")):
        return 1
    elif (al_equal(nm, "rt_acr_exit_signal") or
        al_equal(nm, "rt_acr_node_listen") or
        al_equal(nm, "rt_acr_pmap") or
        al_equal(nm, "rt_acr_pmap_vec") or
        al_equal(nm, "rt_acr_send") or
        al_equal(nm, "rt_acr_send_move") or
        al_equal(nm, "rt_acr_spawn")):
        return 2
    elif al_equal(nm, "rt_acr_node_connect"):
        return 3
    elif al_equal(nm, "rt_acr_pfold"):
        return 4
    else:
        return -1

# Return the fixed SysV argument count (`0..6`) for an `rt_*` target (using exact arity tables to avoid
# false positives on dead scratch registers left by `h.catch.enter` or prior operations).
# local
def xav_amir_rt_arity(tgt: str) -> int:
    if al_truthy(xav_trap_label_p(tgt)):
        return 0
    elif ((al_len(tgt) >= 6) and al_truthy(string_eq_at(tgt, 0, "rt_b_"))):
        c5 = al_at(tgt, 5)
        ar = (xav_amir_rt_arity_b_lo(tgt, c5) if (c5 < 108) else xav_amir_rt_arity_b_hi(tgt, c5))
        if (ar >= 0):
            return ar
        else:
            return 6
    elif ((al_len(tgt) >= 9) and al_truthy(string_eq_at(tgt, 0, "rt_ffi_"))):
        ar = xav_amir_rt_arity_ffi(tgt)
        if (ar >= 0):
            return ar
        else:
            return 6
    elif ((al_len(tgt) >= 9) and al_truthy(string_eq_at(tgt, 0, "rt_acr_"))):
        ar = xav_amir_rt_arity_acr(tgt)
        if (ar >= 0):
            return ar
        else:
            return 6
    elif ((al_len(tgt) >= 14) and al_truthy(string_eq_at(tgt, 0, "rt_ext_bytes_"))):
        ar = xav_amir_rt_arity_ext_bytes(tgt)
        if (ar >= 0):
            return ar
        else:
            return 6
    elif ((al_len(tgt) >= 14) and al_truthy(string_eq_at(tgt, 0, "rt_mut_bytes_"))):
        ar = xav_amir_rt_arity_mut_bytes(tgt)
        if (ar >= 0):
            return ar
        else:
            return 6
    elif ((al_len(tgt) >= 9) and al_truthy(string_eq_at(tgt, 0, "rt_fbip_"))):
        if ((al_len(tgt) >= 13) and al_truthy(string_eq_at(tgt, 8, "ffi_"))):
            ar = xav_amir_rt_arity_ffi(("rt_" + al_sub(tgt, 8, al_len(tgt))))
            if (ar >= 0):
                return ar
            else:
                return 6
        else:
            bn = ("rt_b_" + al_sub(tgt, 8, al_len(tgt)))
            c5 = al_at(bn, 5)
            ar = (xav_amir_rt_arity_b_lo(bn, c5) if (c5 < 108) else xav_amir_rt_arity_b_hi(bn, c5))
            if (ar >= 0):
                return ar
            else:
                return 6
    elif (al_equal(tgt, "rt_arena_enter") or
        al_equal(tgt, "rt_arena_exit_mv") or
        al_equal(tgt, "rt_f64_box") or
        al_equal(tgt, "rt_f64_box_slow") or
        al_equal(tgt, "rt_f64_to_str_raw") or
        al_equal(tgt, "rt_sandbox_tick") or
        al_equal(tgt, "rt_freeze_const_globals") or
        al_equal(tgt, "rt_gc_entry") or
        al_equal(tgt, "rt_x64_wr_slow") or
        al_equal(tgt, "rt_prim_oob") or
        al_equal(tgt, "rt_prim_oob_val") or
        al_equal(tgt, "rt_fma_soft_f64") or
        al_equal(tgt, "rt_fma_soft_f32") or
        al_equal(tgt, "rt_fmsub_soft_f64") or
        al_equal(tgt, "rt_fmsub_soft_f32") or
        al_equal(tgt, "rt_soft_f64_floor") or
        al_equal(tgt, "rt_soft_f64_ceil") or
        al_equal(tgt, "rt_soft_f64_trunc") or
        al_equal(tgt, "rt_f32_to_f16")):
        return 0
    elif (al_equal(tgt, "rt_alloc") or
        al_equal(tgt, "rt_alloc_slow") or
        al_equal(tgt, "rt_arena_exit") or
        al_equal(tgt, "rt_unwind_return") or
        al_equal(tgt, "rt_bad_ret") or
        al_equal(tgt, "rt_fatal_str") or
        al_equal(tgt, "rt_w1d_in_nursery") or
        al_equal(tgt, "rt_w1d_vec_writable") or
        al_equal(tgt, "rt_w1d_strbuf_writable") or
        al_equal(tgt, "rt_w1d_hash_seed") or
        al_equal(tgt, "rt_w1d_u64_to_val") or
        al_equal(tgt, "rt_w1d_i64_to_val") or
        al_equal(tgt, "rt_w1d_val_to_low_u64") or
        al_equal(tgt, "rt_f64_unbox") or
        al_equal(tgt, "rt_f64_from_i64_u") or
        al_equal(tgt, "rt_i64_to_val") or
        al_equal(tgt, "rt_u64_to_val") or
        al_equal(tgt, "rt_val_to_i64") or
        al_equal(tgt, "rt_val_to_raw_i64") or
        al_equal(tgt, "rt_neg") or
        al_equal(tgt, "rt_f16_to_f32") or
        al_equal(tgt, "rt_fma_soft_v2f64") or
        al_equal(tgt, "rt_fma_soft_v4f32") or
        al_equal(tgt, "rt_f16_narrow_v") or
        al_equal(tgt, "rt_fbip_reverse") or
        al_equal(tgt, "rt_sb_longjmp") or
        al_equal(tgt, "rt_aead_hw_probe") or
        al_equal(tgt, "rt_aead_aes128_ecb_hw") or
        al_equal(tgt, "rt_aead_aes_ecb_hw") or
        al_equal(tgt, "rt_aead_aes128_cbcmac_hw") or
        al_equal(tgt, "rt_aead_aes128_ctr_hw") or
        al_equal(tgt, "rt_aead_aes128_gcm_hw") or
        al_equal(tgt, "rt_aead_aes256_gcm_hw") or
        al_equal(tgt, "rt_aead_chacha20_avx2")):
        return 1
    elif (al_equal(tgt, "rt_add2") or
        al_equal(tgt, "rt_add2_fold") or
        al_equal(tgt, "rt_sub2") or
        al_equal(tgt, "rt_sub2_fold") or
        al_equal(tgt, "rt_mul2") or
        al_equal(tgt, "rt_mul2_fold") or
        al_equal(tgt, "rt_div2") or
        al_equal(tgt, "rt_mod2") or
        al_equal(tgt, "rt_cmp") or
        al_equal(tgt, "rt_cmp_i") or
        al_equal(tgt, "rt_equal_bool") or
        al_equal(tgt, "rt_str_append2") or
        al_equal(tgt, "rt_rem_slot") or
        al_equal(tgt, "rt_f64_both") or
        al_equal(tgt, "rt_arena_unwind_to_depth") or
        al_equal(tgt, "rt_f16_widen_v") or
        al_equal(tgt, "rt_cstr_to_num") or
        al_equal(tgt, "rt_vref_f64s") or
        al_equal(tgt, "rt_vref_i64s") or
        al_equal(tgt, "rt_fbip_f64_beam_pop")):
        return 2
    elif (al_equal(tgt, "rt_slice_chk") or
        al_equal(tgt, "rt_str_range_to_str") or
        al_equal(tgt, "rt_str_range_to_sym") or
        al_equal(tgt, "rt_crc32c_hw") or
        al_equal(tgt, "rt_sha256_blocks_shani") or
        al_equal(tgt, "rt_sha1_blocks_shani")):
        return 3
    elif (al_equal(tgt, "rt_map_get_str_range") or
        al_equal(tgt, "rt_str_range_eq") or
        al_equal(tgt, "rt_clone_thread")):
        return 4
    else:
        return 6

# Check indirect `call-r` / `jmp-r` target register `treg` for frame-pointer, TC-pointer or call-clobbered dead targets
# (local code labels in `treg` are already rejected by xav-amir-step-call / xav-amir-step-ctl).
# local
def xav_amir_check_ind_tgt(treg: int, fpm: XaiFpMap, dm: int, fn_name: str, idx: int) -> str:
    if (al_truthy(xav_fpm_bare_p(fpm)) and al_num_eq(dm, 0)):
        return ""
    elif (al_wrap((treg + 16)) in fpm):
        return (fn_name + "@" + str(idx) + ": forbidden indirect transfer to thread-context pointer in " + xav_reg_name(treg))
    elif (treg in fpm):
        return (fn_name + "@" + str(idx) + ": forbidden indirect transfer to frame pointer in " + xav_reg_name(treg))
    elif (not al_num_eq((dm & xav_bitm(treg)), 0)):
        return (fn_name + "@" + str(idx) + ": forbidden indirect transfer to call-clobbered register " + xav_reg_name(treg))
    else:
        return ""

# Proven `count - 1` bound of the staged-array count register `r` is positive (the base register may be read),
# from the separate unsigned upper bounds `(ubnds, um)` of `st`.
# local
def xav_amir_staged_cnt_pos_p(st: XaiAmirSt, r: int) -> bool:
    return (
        al_bool((not al_num_eq((al_at(st, 12) & xav_bitm(r)), 0))) and
        al_bool(((al_at(st, 11)).get(r) > 1))
    )

# Live-on-entry GPR mask of a direct user callee `tgt` from the inter-procedural `fn-amasks` table (rt-tbls slot 7):
# a function of the dump has its computed mask, any other callee (another unit, never verified here) every GPR but
# rsp/rbp/r12/r13 (53199, fail closed).
# local
def xav_amir_user_callee_mask(tgt, rt_tbls: Any) -> int:
    amap = xav_rt_tbl(rt_tbls, 7, None)
    if ((not (amap is None)) and (tgt in amap)):
        return amap.get(tgt)
    else:
        return 53199

# Required stack-scratch byte span in `rdi` for the raw-pointer vector software helpers (48 for FMA, 32 for f16
# narrow, 16 for f16 widen), or 0 for every other routine.
def xav_amir_vec_scratch_size(tgt) -> int:
    if (not stringp(tgt)):
        return 0
    elif (al_equal(tgt, "rt_fma_soft_v2f64") or al_equal(tgt, "rt_fma_soft_v4f32")):
        return 48
    elif al_equal(tgt, "rt_f16_narrow_v"):
        return 32
    elif al_equal(tgt, "rt_f16_widen_v"):
        return 16
    else:
        return 0

# True when every 8-byte aligned frame slot covering `[slot, hi)` is already tagged raw (`t` or `'adr`) in `rslots`,
# preventing an in-place float/f16 read or write from touching uninitialized/tagged/`'fx`/`'nfx`/`'clob` slots.
# local
def xav_amir_vec_out_raw_ok_p(rslots: XaiRslotsMap, slot: int, hi: int) -> bool:
    if (slot >= hi):
        return True
    elif al_truthy((lambda v: (al_eq(v, True) or al_eq(v, sym("adr"))))(xav_rs_get(rslots, slot))):
        return xav_amir_vec_out_raw_ok_p(rslots, al_wrap((slot + 8)), hi)
    else:
        return None

# True when some 8-byte aligned frame slot covering `[slot, hi)` is an R2-03 `'adr` address spill in `rslots`
# (`all` nil), or when every such slot is one (`all` t).
# local
def xav_amir_vec_adr_p(rslots: XaiRslotsMap, slot: int, hi: int, all: bool) -> bool:
    if (slot >= hi):
        return all
    elif al_eq(al_eq(xav_rs_get(rslots, slot), sym("adr")), al_bool((not al_truthy(all)))):
        return al_bool((not al_truthy(all)))
    else:
        return xav_amir_vec_adr_p(rslots, al_wrap((slot + 8)), hi, all)

# Verify the raw-pointer stack-scratch buffer in `rdi` (and `rsi` provenance for `rt_f16_widen_v`) before calling
# `rt_fma_soft_v2f64`, `rt_fma_soft_v4f32`, `rt_f16_narrow_v`, or `rt_f16_widen_v`: `rdi` must be a proven
# known-offset frame pointer with `[buf, buf+sz)` inside the allocated stack, disjoint from the protected frame
# header, saved callee-saved slots, GC-root slots, and `'clob` spills. The helper reads all `sz` bytes and writes the
# first 16 in place, like an XMM load and store, so every footprint word must already be raw in `rslots` (`t` or
# `'adr`: never uninitialized, tagged or fixnum), and an `'adr` word anywhere in it needs `'adr` output words (R2-03).
def xav_amir_vec_scratch_err(st: XaiAmirSt, sz: int, tgt: str, fn_name: str, idx: int) -> str:
    rsp = al_at(st, 0)
    nslots = al_at(st, 1)
    flags = al_at(st, 2)
    rslots = al_at(st, 6)
    soffs = al_at(st, 7)
    fpm = al_at(st, 10)
    cd = al_at(st, 13)
    dm = xav_cd_dead(cd)
    framed = xav_flag_pm(flags, 1)
    has_pushi = xav_flag_pm(flags, 2)
    rbp_saved = xav_flag_pm(flags, 4)
    nhi = (xav_hi(flags) if (xav_hi(flags) > nslots) else nslots)
    gc_hi = al_wrap((-8 * al_wrap((nhi + 1))))
    be = xav_fp_base_ea(7, rsp, framed, fpm)
    e7 = xav_amir_check_arg_reg(7, fpm, dm, tgt, 7, -1, -1, fn_name, idx)
    e6 = (
        xav_amir_check_arg_reg(6, fpm, dm, tgt, -1, -1, -1, fn_name, idx)
        if al_equal(tgt, "rt_f16_widen_v")
        else ""
    )
    if (not al_equal(e7, "")):
        return e7
    elif (not al_equal(e6, "")):
        return e6
    elif (not numberp(be)):
        return (fn_name + "@" + str(idx) + ": vector scratch buffer in rdi is not a known-offset frame pointer for " + tgt)
    elif (be < rsp):
        return (fn_name + "@" + str(idx) + ": vector scratch buffer in rdi below allocated stack rsp for " + tgt)
    elif (not al_truthy(framed)):
        end_ea = al_wrap((be + sz))
        if (end_ea > (-8 if al_truthy(rbp_saved) else 0)):
            return (fn_name + "@" + str(idx) + ": unframed vector scratch buffer overlaps saved rbp/caller frame for " + tgt)
        elif ((not (soffs is None)) and al_truthy(xav_amir_soffs_overlap_p(soffs, be, end_ea))):
            return (fn_name + "@" + str(idx) + ": vector scratch buffer overlaps saved callee-saved register slot for " + tgt)
        else:
            return ""
    else:
        rbp_off = al_wrap((be + 8))
        rbp_end = al_wrap((rbp_off + sz))
        if (rbp_end > -8):
            return (fn_name + "@" + str(idx) + ": vector scratch buffer [rbp" + str(rbp_off) + ".." + str(rbp_end) + ") overlaps protected frame header for " + tgt)
        elif al_truthy(xav_amir_soffs_overlap_p(soffs, rbp_off, rbp_end)):
            return (fn_name + "@" + str(idx) + ": vector scratch buffer [rbp" + str(rbp_off) + ".." + str(rbp_end) + ") overlaps saved callee-saved register slot for " + tgt)
        elif (al_truthy(has_pushi) and (nhi > 0) and (rbp_off < -8) and (rbp_end > gc_hi)):
            return (fn_name + "@" + str(idx) + ": vector scratch buffer [rbp" + str(rbp_off) + ".." + str(rbp_end) + ") overlaps GC-root slots for " + tgt)
        elif ((not al_num_eq((cd & 1048576), 0)) and al_truthy(xav_amir_clob_range_p(rslots, rbp_off, sz))):
            return (fn_name + "@" + str(idx) + ": vector scratch buffer [rbp" + str(rbp_off) + ".." + str(rbp_end) + ") overlaps call-clobbered spill slot for " + tgt)
        elif (not al_truthy(xav_amir_vec_out_raw_ok_p(rslots, (rbp_off & -8), rbp_end))):
            return (fn_name + "@" + str(idx) + ": vector scratch footprint [rbp" + str(rbp_off) + ".." + str(rbp_end) + ") is not pre-initialized raw scratch for " + tgt)
        elif (al_truthy(xav_amir_vec_adr_p(rslots, (rbp_off & -8), rbp_end, None)) and
            (not al_truthy(xav_amir_vec_adr_p(rslots, (rbp_off & -8), al_wrap((rbp_off + 16)), True)))):
            return (fn_name + "@" + str(idx) + ": vector scratch reads an address spill into unmarked raw output for " + tgt)
        else:
            return ""

# Count of leading SysV argument registers (`rdi`, `rsi`, `rdx`) that MUST hold tagged Alien values (never `vk == 2`
# `'raw`, such as a forged tag-2/tag-5 immediate) for runtime routine `tgt`, or 0 when arguments may be raw.
# local
def xav_amir_rt_val_arg_n(tgt: str) -> int:
    if (al_equal(tgt, "rt_err_i64_val") or
        al_equal(tgt, "rt_w1d_val_to_low_u64") or
        al_equal(tgt, "rt_neg") or
        al_equal(tgt, "rt_f64_unbox") or
        al_equal(tgt, "rt_f64_from_i64_u") or
        al_equal(tgt, "rt_val_to_i64") or
        al_equal(tgt, "rt_val_to_raw_i64") or
        al_equal(tgt, "rt_fbip_reverse")):
        return 1
    elif (al_equal(tgt, "rt_str_append2") or
        al_equal(tgt, "rt_add2") or
        al_equal(tgt, "rt_add2_fold") or
        al_equal(tgt, "rt_sub2") or
        al_equal(tgt, "rt_sub2_fold") or
        al_equal(tgt, "rt_mul2") or
        al_equal(tgt, "rt_mul2_fold") or
        al_equal(tgt, "rt_div2") or
        al_equal(tgt, "rt_mod2") or
        al_equal(tgt, "rt_cmp") or
        al_equal(tgt, "rt_cmp_i") or
        al_equal(tgt, "rt_equal_bool")):
        return 2
    elif (al_equal(tgt, "rt_fbip_vec_set") or al_equal(tgt, "rt_fbip_map_put")):
        return 3
    elif (not ((al_len(tgt) >= 6) and al_truthy(string_eq_at(tgt, 0, "rt_b_")))):
        return 0
    else:
        __xar_case_k = al_at(tgt, 5)
        if al_equal(__xar_case_k, 97):
            if (al_equal(tgt, "rt_b_at") or al_equal(tgt, "rt_b_assoc")):
                return 2
            else:
                return 0
        elif al_equal(__xar_case_k, 99):
            if (al_equal(tgt, "rt_b_car") or
                al_equal(tgt, "rt_b_cdr") or
                al_equal(tgt, "rt_b_cadr") or
                al_equal(tgt, "rt_b_cddr") or
                al_equal(tgt, "rt_b_caar") or
                al_equal(tgt, "rt_b_cdar") or
                al_equal(tgt, "rt_b_char_code")):
                return 1
            elif (al_equal(tgt, "rt_b_cons") or al_equal(tgt, "rt_b_char_code_at")):
                return 2
            else:
                return 0
        elif al_equal(__xar_case_k, 101):
            if (al_equal(tgt, "rt_b_eq") or al_equal(tgt, "rt_b_equal")):
                return 2
            else:
                return 0
        elif al_equal(__xar_case_k, 102):
            if (al_equal(tgt, "rt_b_format_sexp") or
                al_equal(tgt, "rt_b_f64p") or
                al_equal(tgt, "rt_b_functionp") or
                al_equal(tgt, "rt_b_f64_to_int") or
                al_equal(tgt, "rt_b_f64_to_str") or
                al_equal(tgt, "rt_b_f64_vecp") or
                al_equal(tgt, "rt_b_f64_vec_len") or
                al_equal(tgt, "rt_b_f32_vecp") or
                al_equal(tgt, "rt_b_f32_vec_len")):
                return 1
            else:
                return 0
        elif al_equal(__xar_case_k, 103):
            if (al_equal(tgt, "rt_b_gt") or al_equal(tgt, "rt_b_ge")):
                return 2
            else:
                return 0
        elif al_equal(__xar_case_k, 105):
            if (al_equal(tgt, "rt_b_int") or
                al_equal(tgt, "rt_b_i64_bit_raw") or
                al_equal(tgt, "rt_b_i64_vecp") or
                al_equal(tgt, "rt_b_i64_vec_len") or
                al_equal(tgt, "rt_b_i32_vecp") or
                al_equal(tgt, "rt_b_i32_vec_len")):
                return 1
            else:
                return 0
        elif al_equal(__xar_case_k, 108):
            if (al_equal(tgt, "rt_b_len") or al_equal(tgt, "rt_b_length") or al_equal(tgt, "rt_b_list_to_vec")):
                return 1
            elif (al_equal(tgt, "rt_b_lt") or al_equal(tgt, "rt_b_le")):
                return 2
            else:
                return 0
        elif al_equal(__xar_case_k, 109):
            if (al_equal(tgt, "rt_b_mapp") or
                al_equal(tgt, "rt_b_map_len") or
                al_equal(tgt, "rt_b_map_keys") or
                al_equal(tgt, "rt_b_map_from_pairs")):
                return 1
            elif (al_equal(tgt, "rt_b_map_get") or
                al_equal(tgt, "rt_b_map_has") or
                al_equal(tgt, "rt_b_map_get_raw") or
                al_equal(tgt, "rt_b_map_has_raw") or
                al_equal(tgt, "rt_b_map_get_sym_raw") or
                al_equal(tgt, "rt_b_map_has_sym_raw") or
                al_equal(tgt, "rt_b_map_del") or
                al_equal(tgt, "rt_b_map_merge") or
                al_equal(tgt, "rt_b_member")):
                return 2
            elif al_equal(tgt, "rt_b_map_put"):
                return 3
            else:
                return 0
        elif al_equal(__xar_case_k, 110):
            if (al_equal(tgt, "rt_b_null") or
                al_equal(tgt, "rt_b_not") or
                al_equal(tgt, "rt_b_numberp") or
                al_equal(tgt, "rt_b_number_to_string")):
                return 1
            elif (al_equal(tgt, "rt_b_nth") or al_equal(tgt, "rt_b_num_eq")):
                return 2
            else:
                return 0
        elif al_equal(__xar_case_k, 112):
            if (al_equal(tgt, "rt_b_pairp") or
                al_equal(tgt, "rt_b_pidp") or
                al_equal(tgt, "rt_b_pvecp") or
                al_equal(tgt, "rt_b_pvec_len")):
                return 1
            elif (al_equal(tgt, "rt_b_pvec_ref") or al_equal(tgt, "rt_b_pvec_push")):
                return 2
            elif al_equal(tgt, "rt_b_put"):
                return 3
            else:
                return 0
        elif al_equal(__xar_case_k, 114):
            if al_equal(tgt, "rt_b_reverse"):
                return 1
            else:
                return 0
        elif al_equal(__xar_case_k, 115):
            if (al_equal(tgt, "rt_b_str") or
                al_equal(tgt, "rt_b_sym") or
                al_equal(tgt, "rt_b_symbolp") or
                al_equal(tgt, "rt_b_stringp") or
                al_equal(tgt, "rt_b_slicep") or
                al_equal(tgt, "rt_b_string_length") or
                al_equal(tgt, "rt_b_slice_len") or
                al_equal(tgt, "rt_b_string_to_symbol") or
                al_equal(tgt, "rt_b_symbol_to_string") or
                al_equal(tgt, "rt_b_string_to_number") or
                al_equal(tgt, "rt_b_slice_to_string") or
                al_equal(tgt, "rt_b_slice_to_symbol")):
                return 1
            elif (al_equal(tgt, "rt_b_string_ref") or
                al_equal(tgt, "rt_b_string_join") or
                al_equal(tgt, "rt_b_slice_ref") or
                al_equal(tgt, "rt_b_slice_eq")):
                return 2
            elif (al_equal(tgt, "rt_b_substring") or
                al_equal(tgt, "rt_b_string_eq_at") or
                al_equal(tgt, "rt_b_string_find") or
                al_equal(tgt, "rt_b_slice")):
                return 3
            else:
                return 0
        elif al_equal(__xar_case_k, 117):
            if (al_equal(tgt, "rt_b_u8_vecp") or
                al_equal(tgt, "rt_b_u8_vec_len") or
                al_equal(tgt, "rt_b_u64") or
                al_equal(tgt, "rt_b_u64_to_i64") or
                al_equal(tgt, "rt_b_u64_not") or
                al_equal(tgt, "rt_b_u64_bswap")):
                return 1
            elif (al_equal(tgt, "rt_b_u64_add") or
                al_equal(tgt, "rt_b_u64_sub") or
                al_equal(tgt, "rt_b_u64_mul") or
                al_equal(tgt, "rt_b_u64_mulhi") or
                al_equal(tgt, "rt_b_u64_div") or
                al_equal(tgt, "rt_b_u64_rem") or
                al_equal(tgt, "rt_b_u64_add_carry") or
                al_equal(tgt, "rt_b_u64_sub_borrow") or
                al_equal(tgt, "rt_b_u64_and") or
                al_equal(tgt, "rt_b_u64_or") or
                al_equal(tgt, "rt_b_u64_xor") or
                al_equal(tgt, "rt_b_u64_shl") or
                al_equal(tgt, "rt_b_u64_shr") or
                al_equal(tgt, "rt_b_u64_sar") or
                al_equal(tgt, "rt_b_u64_rotl") or
                al_equal(tgt, "rt_b_u64_rotr") or
                al_equal(tgt, "rt_b_u64_eq") or
                al_equal(tgt, "rt_b_u64_lt") or
                al_equal(tgt, "rt_b_u64_le") or
                al_equal(tgt, "rt_b_u64_gt") or
                al_equal(tgt, "rt_b_u64_ge")):
                return 2
            else:
                return 0
        elif al_equal(__xar_case_k, 118):
            if (al_equal(tgt, "rt_b_vecp") or al_equal(tgt, "rt_b_vec_len")):
                return 1
            elif (al_equal(tgt, "rt_b_vec_ref") or al_equal(tgt, "rt_b_vec_make")):
                return 2
            elif al_equal(tgt, "rt_b_vec_set"):
                return 3
            else:
                return 0
        else:
            return 0

# Reject raw (`vk == 2`) values passed into guaranteed tagged-`val` SysV argument registers of runtime routine `tgt`.
# local
def xav_amir_rt_val_arg_err(tgt: str, vk: int, fn_name: str, idx: int) -> str:
    n = xav_amir_rt_val_arg_n(tgt)
    if (n <= 0):
        return ""
    elif al_num_eq(xav_vk_get(vk, 7), 2):
        return (fn_name + "@" + str(idx) + ": raw/unboxed value passed in rdi to " + tgt)
    elif ((n >= 2) and al_num_eq(xav_vk_get(vk, 6), 2)):
        return (fn_name + "@" + str(idx) + ": raw/unboxed value passed in rsi to " + tgt)
    elif ((n >= 3) and al_num_eq(xav_vk_get(vk, 2), 2)):
        return (fn_name + "@" + str(idx) + ": raw/unboxed value passed in rdx to " + tgt)
    else:
        return ""

# Compute non-fpm R2-03 address-provenance bitmask of `st`: fresh allocation pointers (`amask`), untagged heap
# pointers (`aux >> 32`), and extra address-derived registers (`cd.adr`).
# local
def xav_amir_transfer_adr_mask(st: XaiAmirSt) -> int:
    return ((al_at(st, 3) & 65535) | (((al_at(st, 8) >> 32) & 65535) | xav_cd_adr(al_at(st, 13))))

# Lowest GPR bit index set in nonzero 16-bit bitmask `m` starting from `r`.
# local
def xav_amir_low_bit_reg(m: int, r: int) -> int:
    if (r >= 16):
        return 0
    elif (not al_num_eq((m & 1), 0)):
        return r
    else:
        return xav_amir_low_bit_reg((m >> 1), al_wrap((r + 1)))

# Reject any GPR in `mask` carrying R2-03 address provenance (`amask`, `aux.untag`, `cd.adr`) at a transfer to `tgt`.
# local
def xav_amir_adr_mask_err(mask: int, adr_m: int, tgt, fn_name: str, idx: int) -> str:
    hit = (mask & adr_m)
    if al_num_eq(hit, 0):
        return ""
    else:
        return (fn_name + "@" + str(idx) + ": address-derived or raw allocation pointer in " + xav_reg_name(xav_amir_low_bit_reg(hit, 0)) + " passed to " + ("<indirect>" if (tgt is None) else str(tgt)))

# Intra-procedural argument provenance check for direct `rt_*` calls/jumps, direct user calls/tail-jumps (against the
# callee's live-on-entry mask) and indirect `call-r`/`jmp-r`. Enforces TC, local-code-label, exact-label,
# frame-pointer, call-clobbered-dead and raw-in-val-arg rules (with audited exceptions for `rt_alloc_clo`,
# `rt_tail_guard`, `rt_call_clo`, variadic staged arrays, and stack-scratch vector soft helpers).
def xav_amir_call_prov_err(op: int, tgt, st: XaiAmirSt, rt_tbls: Any, fn_name: str, idx: int) -> str:
    fpm = al_at(st, 10)
    dm = xav_cd_dead(al_at(st, 13))
    clean = (al_bool(al_num_eq(dm, 0)) if al_truthy(xav_fpm_bare_p(fpm)) else None)
    if (al_num_eq(op, 59) or al_num_eq(op, 60)):
        if al_truthy(clean):
            return ""
        elif (not numberp(tgt)):
            return xav_amir_check_sysv_n(6, fpm, dm, None, -1, -1, -1, fn_name, idx)
        else:
            te = xav_amir_check_ind_tgt(tgt, fpm, dm, fn_name, idx)
            if (not al_equal(te, "")):
                return te
            else:
                return xav_amir_check_sysv_n(6, fpm, dm, None, -1, tgt, -1, fn_name, idx)
    elif (not stringp(tgt)):
        return ""
    elif (not al_truthy(string_eq_at(tgt, 0, "rt_"))):
        if al_truthy(clean):
            return ""
        else:
            return xav_amir_check_mask_regs(xav_amir_user_callee_mask(tgt, rt_tbls), 0, fpm, dm, tgt, -1, -1, -1, fn_name, idx)
    elif al_equal(tgt, "rt_arena_unwind_to"):
        return (fn_name + "@" + str(idx) + ": forbidden standalone call to rt_arena_unwind_to outside verified catch-arena-unwind block")
    elif al_equal(tgt, "rt_call_clo"):
        we = xav_amir_staged_window_err(st, 6, 2, tgt, fn_name, idx)
        if (not al_equal(we, "")):
            return we
        elif al_truthy(clean):
            return ""
        else:
            return xav_amir_check_clo_regs(fpm, dm, tgt, (2 if al_truthy(xav_amir_staged_cnt_pos_p(st, 6)) else -1), fn_name, idx)
    elif al_truthy(xav_rt_variadic_name_p(tgt)):
        we = xav_amir_staged_window_err(st, 7, 6, tgt, fn_name, idx)
        if (not al_equal(we, "")):
            return we
        elif al_truthy(clean):
            return ""
        else:
            return xav_amir_check_sysv_n(2, fpm, dm, tgt, (6 if al_truthy(xav_amir_staged_cnt_pos_p(st, 7)) else -1), -1, -1, fn_name, idx)
    elif (xav_amir_vec_scratch_size(tgt) > 0):
        return xav_amir_vec_scratch_err(st, xav_amir_vec_scratch_size(tgt), tgt, fn_name, idx)
    elif al_equal(tgt, "rt_err_i64_val"):
        pe = ("" if al_truthy(clean) else xav_amir_check_sysv_n(1, fpm, dm, tgt, -1, -1, -1, fn_name, idx))
        if (not al_equal(pe, "")):
            return pe
        else:
            return xav_amir_rt_val_arg_err(tgt, al_at(st, 5), fn_name, idx)
    elif al_truthy(xav_trap_label_p(tgt)):
        return ""
    elif al_equal(tgt, "rt_alloc_clo"):
        if al_truthy(clean):
            return ""
        else:
            return xav_amir_check_sysv_n(4, fpm, dm, tgt, -1, 7, -1, fn_name, idx)
    elif al_equal(tgt, "rt_tail_guard"):
        if al_truthy(clean):
            return ""
        else:
            return xav_amir_check_tg_regs(fpm, dm, tgt, fn_name, idx)
    elif al_equal(tgt, "rt_tail_guard_chk"):
        if al_truthy(clean):
            return ""
        else:
            e0 = xav_amir_check_arg_reg(0, fpm, dm, tgt, -1, -1, -1, fn_name, idx)
            if (not al_equal(e0, "")):
                return e0
            else:
                return xav_amir_check_arg_reg(11, fpm, dm, tgt, -1, -1, -1, fn_name, idx)
    elif al_equal(tgt, "rt_x64_wr_slow"):
        pe = ("" if al_truthy(clean) else xav_amir_check_arg_reg(10, fpm, dm, tgt, -1, -1, -1, fn_name, idx))
        if (not al_equal(pe, "")):
            return pe
        elif al_num_eq(xav_vk_get(al_at(st, 5), 10), 0):
            return (fn_name + "@" + str(idx) + ": uninitialized r10 passed to rt_x64_wr_slow")
        else:
            return ""
    elif al_equal(tgt, "rt_call_clo_vec"):
        if al_truthy(clean):
            return ""
        else:
            return xav_amir_check_clo_regs(fpm, dm, tgt, -1, fn_name, idx)
    else:
        pe = (
            ""
            if al_truthy(clean)
            else xav_amir_check_sysv_n(xav_amir_rt_arity(tgt), fpm, dm, tgt, -1, -1, -1, fn_name, idx)
        )
        if (not al_equal(pe, "")):
            return pe
        else:
            return xav_amir_rt_val_arg_err(tgt, al_at(st, 5), fn_name, idx)

# Check return registers at `ret` (`op 21`) so a callee cannot launder TC, frame, code-label or dead call-clobbered
# provenance back to its caller in `rax` (non-`$f64`) or in the multi-value registers published in state slot 13.
def xav_amir_ret_prov_err(st: XaiAmirSt, fn_name: str, idx: int) -> str:
    fpm = al_at(st, 10)
    cd = al_at(st, 13)
    dm = xav_cd_dead(cd)
    if (al_truthy(xav_fpm_bare_p(fpm)) and al_num_eq(cd, 0)):
        return ""
    else:
        mvraw = xav_cd_mv(cd)
        mvk = (mvraw & 7)
        e0 = (
            ""
            if al_truthy(xav_str_ends_with_p(fn_name, "$f64"))
            else xav_amir_check_arg_reg(0, fpm, dm, "<return>", -1, -1, -1, fn_name, idx)
        )
        if (not al_equal(e0, "")):
            return e0
        elif (not al_num_eq((mvraw & 8), 0)):
            return (fn_name + "@" + str(idx) + ": call-clobbered register returned via published MV return")
        elif (mvk < 2):
            return ""
        else:
            return xav_amir_check_mask_regs(xav_amir_mv_need_mask(mvk), 0, fpm, dm, "<mv-return>", -1, -1, -1, fn_name, idx)

# GPR mask of the extra multi-value return registers a published count `k` makes the caller read: rdx for 2, rdx/rcx
# for 3, rdx/rcx/r8 for 4 or more (the remaining values live in the GC-scanned mv-roots).
def xav_amir_mv_need_mask(k: int) -> int:
    if (k >= 4):
        return 262
    elif al_num_eq(k, 3):
        return 6
    elif al_num_eq(k, 2):
        return 4
    else:
        return 0

# True when `ins` is `bsf`/`bsr d, s` (78 / 139) whose source `s` is proven nonzero in `fpm[42]`, so the instruction
# unconditionally writes all 64 bits of `d` and never observes the prior value of `d`.
def xav_amir_bsx_nz_p(ins: list[Any], fpm: XaiFpMap) -> bool:
    op = head(ins)
    return (
        (al_bool(al_num_eq(op, 78)) or al_bool(al_num_eq(op, 139))) and
        al_bool((not al_num_eq((xav_fpm_nz(fpm) & xav_bitm(xav_i2(ins))), 0)))
    )

# Advance must-nonzero GPR bitmask `fpm[42]` across one non-call instruction `ins`, reading old mask from `fpm` and
# writing onto `fpm-out` with zero map mutations when the mask is absent and unchanged.
def xav_amir_nz_step(ins: list[Any], prev_ins, op: int, wmask: int, fpm: XaiFpMap, fpm_out: XaiFpMap) -> XaiFpMap:
    nz0 = xav_fpm_nz(fpm)
    if al_num_eq(nz0, 0):
        if al_eq(fpm_out, fpm):
            return fpm_out
        else:
            return xav_fpm_nz_put(fpm_out, 0)
    elif al_num_eq(op, 1):
        d = xav_i1(ins)
        s = xav_i2(ins)
        db = xav_bitm(d)
        clr = (nz0 & ((db ^ 65535) & 65535))
        nz1 = (clr if al_num_eq((nz0 & xav_bitm(s)), 0) else (clr | db))
        if (al_eq(fpm_out, fpm) and al_num_eq(nz1, nz0)):
            return fpm_out
        else:
            return xav_fpm_nz_put(fpm_out, nz1)
    elif (al_num_eq(op, 76) and (not al_truthy(xav_amir_bsx_cmove_p(ins, prev_ins)))):
        d = xav_i2(ins)
        s = xav_i3(ins)
        db = xav_bitm(d)
        both = (al_bool((not al_num_eq((nz0 & db), 0))) and al_bool((not al_num_eq((nz0 & xav_bitm(s)), 0))))
        nz1 = (nz0 if al_truthy(both) else (nz0 & ((db ^ 65535) & 65535)))
        if (al_eq(fpm_out, fpm) and al_num_eq(nz1, nz0)):
            return fpm_out
        else:
            return xav_fpm_nz_put(fpm_out, nz1)
    elif al_num_eq(wmask, 0):
        if al_eq(fpm_out, fpm):
            return fpm_out
        else:
            return xav_fpm_nz_put(fpm_out, nz0)
    else:
        nz1 = (nz0 & ((wmask ^ 65535) & 65535))
        if (al_eq(fpm_out, fpm) and al_num_eq(nz1, nz0)):
            return fpm_out
        else:
            return xav_fpm_nz_put(fpm_out, nz1)

# Preserve only `keep-m` bits of must-nonzero GPR bitmask `fpm[42]` across a call.
def xav_amir_nz_step_call(keep_m: int, fpm_in: XaiFpMap, fpm_out: XaiFpMap) -> XaiFpMap:
    nz1 = (xav_fpm_nz(fpm_in) & keep_m)
    if (al_eq(fpm_out, fpm_in) and al_num_eq(nz1, xav_fpm_nz(fpm_in))):
        return fpm_out
    else:
        return xav_fpm_nz_put(fpm_out, nz1)

# Identify a ZF-setting instruction before jcc `i0` in `[s, ...)` that proves register `r` nonzero on its `ZF=0` edge;
# returns `(values r pol copies-p)` where `pol` is `"e"` or `"ne"` and `copies-p` is true when prior copies share `r != 0`.
# local
def xav_nz_guard_shape(imap: XaiInstVec, s: int, i0: int) -> tuple[int, str, bool]:
    cc0 = nth(1, al_at(imap, i0))
    if (not (al_equal(cc0, "e") or al_equal(cc0, "ne"))):
        return (-1, "", None)
    else:
        k = xav_zero_guard_skip_xmm(imap, s, al_wrap((i0 - 1)))
        if (k < s):
            return (-1, "", None)
        else:
            ins1 = al_at(imap, k)
            op1 = head(ins1)
            if (al_num_eq(op1, 28) and
                al_truthy(xav_reg_ok_p(xav_i1(ins1))) and
                al_equal(xav_i1(ins1), xav_i2(ins1))):
                return (xav_i1(ins1), cc0, True)
            elif (al_num_eq(op1, 10) and al_truthy(xav_reg_ok_p(xav_i1(ins1))) and al_equal(xav_i2(ins1), 0)):
                return (xav_i1(ins1), cc0, True)
            elif ((al_num_eq(op1, 23) or
                    al_num_eq(op1, 24) or
                    al_num_eq(op1, 25) or
                    al_num_eq(op1, 26) or
                    al_num_eq(op1, 27)) and
                al_truthy(xav_reg_ok_p(xav_i1(ins1))) and
                al_truthy(xav_reg_ok_p(xav_i2(ins1)))):
                return (xav_i1(ins1), cc0, None)
            elif ((al_num_eq(op1, 11) or
                    al_num_eq(op1, 12) or
                    al_num_eq(op1, 31) or
                    al_num_eq(op1, 32) or
                    al_num_eq(op1, 33)) and
                al_truthy(xav_reg_ok_p(xav_i1(ins1))) and
                numberp(xav_i2(ins1)) and
                (not f64p(xav_i2(ins1))) and
                al_truthy(xav_i32_ok_p(xav_i2(ins1)))):
                return (xav_i1(ins1), cc0, None)
            elif ((al_num_eq(op1, 34) or al_num_eq(op1, 35) or al_num_eq(op1, 36)) and
                al_truthy(xav_reg_ok_p(xav_i1(ins1))) and
                al_truthy(fixnump(xav_i2(ins1))) and
                (not al_num_eq((xav_i2(ins1) & 63), 0))):
                return (xav_i1(ins1), cc0, None)
            else:
                return (-1, "", None)

# Target block and GPR bitmask `(values blk mask)` proven nonzero on the `ZF=0` edge leaving block `[s, e)`, or
# `(values -1 0)` when the block does not end in a recognized nonzero-proving `jcc`.
def xav_nz_guard_edge(imap: XaiInstVec, s: int, e: int, l2b: XaiStrIntMap, fall_blk: int, eq0) -> tuple[int, int]:
    i0 = al_wrap((e - 1))
    if ((al_wrap((i0 - 1)) < s) or
        al_truthy((lambda op0: al_bool((not (al_num_eq(op0, 5) or al_num_eq(op0, 6)))))(head(al_at(imap, i0))))):
        return (-1, 0)
    else:
        r, pol, copies_p = xav_nz_guard_shape(imap, s, i0)
        if (r < 0):
            return (-1, 0)
        else:
            tgt = nth(2, al_at(imap, i0))
            tk = xav_lbl_key(tgt)
            blk = ((
                fall_blk
                if (al_truthy(xav_trap_label_p(tgt)) or ((tk in l2b) and (not al_num_eq(l2b.get(tk), fall_blk))))
                else -1
            ) if al_equal(pol, "e") else ((l2b.get(tk) if ((tk in l2b) and (not al_num_eq(l2b.get(tk), fall_blk))) else -1) if al_equal(pol, "ne") else -1))
            if (blk < 0):
                return (-1, 0)
            else:
                mask = (
                    (
                        lambda k:
                            (
                                lambda vids:
                                    (
                                        lambda vr:
                                            (xav_vid_match_mask_loop(vids, vr, vr, 0, 0) | xav_bitm(r))
                                    )(al_map_get_or(vids, r, r))
                            )(xav_vid_sim_loop(imap, s, k, xav_eq_to_vids(eq0, 0, {}), 16))
                    )(xav_zero_guard_skip_xmm(imap, s, al_wrap((i0 - 1))))
                    if al_truthy(copies_p)
                    else xav_bitm(r)
                )
                return (blk, mask)

# Set must-nonzero GPR bits `nz-m` inside `fpm[42]` on every edge entering `nz-blk`.
def xav_amir_mark_nz_edges(edges: XaiEdgeList, nz_blk: int, nz_m: int, acc: XaiEdgeList) -> XaiEdgeList:
    if (edges is None):
        return reverse(acc)
    else:
        ed = head(edges)
        st = tail(ed)
        if (not al_num_eq(head(ed), nz_blk)):
            return xav_amir_mark_nz_edges(tail(edges), nz_blk, nz_m, cons(ed, acc))
        else:
            fpm = al_at(st, 10)
            nz1 = (xav_fpm_nz(fpm) | nz_m)
            nfpm = xav_fpm_nz_put(fpm, nz1)
            nst = xav_amir_st_cfi_of(xav_amir_mk_st(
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
            ), st)
            return xav_amir_mark_nz_edges(tail(edges), nz_blk, nz_m, cons(cons(head(ed), nst), acc))

# Call-clobbered dead-register mask (state slot 13) after one non-call instruction: overwriting a register clears its
# bit, a computation from a dead register propagates it, and a reload from a `'clob` frame spill sets it.
# local
def xav_amir_clob_dead_mask(ins: list[Any], prev_ins, c0: int, spill: bool, rsp: int, framed: bool, rslots: XaiRslotsMap, fpm: XaiFpMap, rmask: int, wmask: int) -> int:
    op = head(ins)
    notw = ((wmask ^ 65535) & 65535)
    if (al_num_eq(op, 2) and (not al_truthy(spill))):
        return (c0 & notw)
    elif al_num_eq(op, 2):
        be = (xav_fp_base_ea(xav_i2(ins), rsp, framed, fpm) if al_truthy(framed) else None)
        roff = (al_wrap((al_wrap((be + xav_i3(ins))) + 8)) if numberp(be) else 1)
        clob_ld = (al_bool(al_num_eq((roff & 7), 0)) and al_eq(xav_rs_get(rslots, roff), sym("clob")))
        if al_truthy(clob_ld):
            return ((c0 & notw) | xav_bitm(xav_i1(ins)))
        else:
            return (c0 & notw)
    elif al_num_eq(c0, 0):
        return 0
    elif (al_num_eq(op, 9) or al_num_eq(op, 59) or al_num_eq(wmask, 0)):
        return c0
    elif (al_num_eq(op, 4) or
        al_num_eq(op, 15) or
        al_num_eq(op, 16) or
        al_num_eq(op, 70) or
        al_num_eq(op, 80) or
        al_num_eq(op, 93) or
        al_num_eq(op, 260) or
        al_num_eq(op, 271) or
        al_num_eq(op, 272) or
        al_truthy(xav_amir_setcc_zext_p(ins, prev_ins)) or
        ((al_num_eq(op, 24) or al_num_eq(op, 27) or al_num_eq(op, 163)) and
            al_equal(xav_i1(ins), xav_i2(ins)))):
        return (c0 & notw)
    elif al_num_eq(op, 1):
        if al_num_eq((c0 & xav_bitm(xav_i2(ins))), 0):
            return (c0 & notw)
        else:
            return ((c0 & notw) | xav_bitm(xav_i1(ins)))
    elif al_truthy(xav_amir_bsx_nz_p(ins, fpm)):
        if al_num_eq((c0 & xav_bitm(xav_i2(ins))), 0):
            return (c0 & notw)
        else:
            return ((c0 & notw) | xav_bitm(xav_i1(ins)))
    elif al_truthy(xav_amir_bsx_cmove_p(ins, prev_ins)):
        if al_num_eq((c0 & (xav_bitm(xav_i2(prev_ins)) | xav_bitm(xav_i3(ins)))), 0):
            return (c0 & notw)
        else:
            return ((c0 & notw) | xav_bitm(xav_i2(ins)))
    elif al_num_eq(op, 76):
        if al_num_eq((c0 & (xav_bitm(xav_i2(ins)) | xav_bitm(xav_i3(ins)))), 0):
            return c0
        else:
            return (c0 | xav_bitm(xav_i2(ins)))
    elif (not al_num_eq((rmask & c0), 0)):
        return ((c0 & notw) | wmask)
    else:
        return (c0 & notw)

# Multi-value publication word (state slot 13, `count | 8*bad`) after one non-call instruction: `(71 216 r)` and
# `(150 216 imm)` set the count (from r's proven bound, else 4), `(71 224 r)` with r the caller's post-return rsp
# publishes it (bad when a needed register is dead, xav-amir-mv-need-mask), a later dead write into a needed register
# marks it bad, and `syscall` or `(150 224 0)` withdraws it.
# local
def xav_amir_mv_pub_word(ins: list[Any], mv0: int, c1: int, rsp: int, framed: bool, fpm: XaiFpMap, ubnds: XaiIntIntMap, um: int, wmask: int) -> int:
    op = head(ins)
    mv0k = (mv0 & 7)
    mv0bad = (mv0 & 8)
    pub_p = (
        al_bool(al_num_eq(op, 71)) and
        (al_equal(xav_i1(ins), 224) and al_equal(xav_fp_base_ea(xav_i2(ins), rsp, framed, fpm), 8))
    )
    chk_k = ((mv0k if (mv0k >= 2) else 4) if al_truthy(pub_p) else mv0k)
    need = xav_amir_mv_need_mask(chk_k)
    bad_now = (
        8
        if ((need > 0) and
            ((al_truthy(pub_p) and (not al_num_eq((c1 & need), 0))) or
                ((mv0k > 1) and (not al_num_eq((c1 & (wmask & need)), 0)))))
        else 0
    )
    if (al_num_eq(op, 71) and al_equal(xav_i1(ins), 216)):
        r = xav_i2(ins)
        ub = (
            ubnds.get(r)
            if (al_truthy(fixnump(r)) and (r >= 0) and (r < 16) and (not al_num_eq((um & xav_bitm(r)), 0)))
            else 0
        )
        return ((4 if (ub <= 0) else (4 if (al_wrap((ub - 1)) > 4) else al_wrap((ub - 1)))) | mv0bad)
    elif (al_num_eq(op, 150) and al_equal(xav_i1(ins), 216)):
        iv = xav_i2(ins)
        return ((4 if (not al_truthy(fixnump(iv))) else (0 if (iv <= 1) else (4 if (iv > 4) else iv))) | mv0bad)
    elif al_truthy(pub_p):
        return (chk_k | (mv0bad | bad_now))
    elif (al_num_eq(op, 53) or
        (al_num_eq(op, 150) and al_equal(xav_i1(ins), 224) and al_equal(xav_i2(ins), 0))):
        return 0
    else:
        return (mv0k | (mv0bad | bad_now))

# True when `ins` spills a call-clobbered dead register (mask `c0`) into an aligned frame slot at or below rbp-16,
# the store xav-amir-update-vkind tags `'clob` in rslots (and xav-amir-clob-dead-err allows).
def xav_amir_clob_spill_p(ins: list[Any], c0: int, rsp: int, framed: bool, fpm: XaiFpMap) -> bool:
    return (
        (
            (
                (
                    (
                        lambda be:
                            (
                                (
                                    lambda roff:
                                        (al_bool(al_num_eq((roff & 7), 0)) and al_bool((roff <= -16)))
                                )(al_wrap((al_wrap((be + xav_i2(ins))) + 8)))
                                if numberp(be)
                                else None
                            )
                    )(xav_fp_base_ea(xav_i1(ins), rsp, framed, fpm))
                    if (not al_num_eq((c0 & xav_bitm(xav_i3(ins))), 0))
                    else None
                )
                if (not al_num_eq(c0, 0))
                else None
            )
            if al_truthy(framed)
            else None
        )
        if al_num_eq(head(ins), 3)
        else None
    )

# Advance the call-clobber fields of packed slot-13 word `cd` (bits 0..15 dead GPR mask, 16..19 multi-value publication
# word, bit 20 sticky `'clob`-spill marker) across one non-call instruction while preserving R2-03 bits 21..55 untouched.
def xav_amir_clob_dead_step(ins: list[Any], prev_ins, rsp: int, framed: bool, rslots: XaiRslotsMap, fpm: XaiFpMap, cd: int, ubnds: XaiIntIntMap, um: int, rmask: int, wmask: int) -> int:
    op = head(ins)
    if (al_num_eq((cd & 2097151), 0) and (not (al_num_eq(op, 71) or al_num_eq(op, 150)))):
        return cd
    else:
        c0 = xav_cd_dead(cd)
        spill = al_bool((not al_num_eq((cd & 1048576), 0)))
        c1 = (
            0
            if (al_num_eq(c0, 0) and (not (al_truthy(spill) and al_num_eq(op, 2))))
            else xav_amir_clob_dead_mask(ins, prev_ins, c0, spill, rsp, framed, rslots, fpm, rmask, wmask)
        )
        mv0 = xav_cd_mv(cd)
        mv1 = (
            0
            if (al_num_eq(mv0, 0) and (not (al_num_eq(op, 71) or al_num_eq(op, 150))))
            else xav_amir_mv_pub_word(ins, mv0, c1, rsp, framed, fpm, ubnds, um, wmask)
        )
        sp1 = (
            1048576
            if (al_truthy(spill) or
                ((not al_num_eq(c0, 0)) and al_truthy(xav_amir_clob_spill_p(ins, c0, rsp, framed, fpm))))
            else 0
        )
        if (al_num_eq(c1, c0) and al_num_eq(mv1, mv0) and al_num_eq(sp1, (cd & 1048576))):
            return cd
        else:
            return xav_cd_pack(c1, mv1, (sp1 | (cd & 288230376149614592)))

# True when some 8-byte frame slot from `slot` (8-aligned) below the rbp-relative end `hi` is a `'clob` spill.
# local
def xav_amir_clob_slots_p(rslots: XaiRslotsMap, slot: int, hi: int) -> bool:
    if (slot >= hi):
        return None
    elif al_eq(xav_rs_get(rslots, slot), sym("clob")):
        return True
    else:
        return xav_amir_clob_slots_p(rslots, al_wrap((slot + 8)), hi)

# True when some 8-byte frame slot overlapping the rbp-relative byte range `[roff, roff + w)` is a `'clob` spill.
# local
def xav_amir_clob_range_p(rslots: XaiRslotsMap, roff: int, w: int) -> bool:
    return xav_amir_clob_slots_p(rslots, (roff & -8), al_wrap((roff + w)))

# While some frame slot may hold a `'clob` spill (state slot 13 bit 20), only an aligned qword `mov` or `movsd` store
# may touch it: a reload (`2`, which marks its destination dead) or a full 8-byte overwrite (`3`, `142`, `96`). A partial,
# vector load, wider SIMD, atomic, SIB, `pop` or `rep movs` access, or a load through a frame address of unknown offset,
# could rebuild the dead value unmarked.
def xav_amir_clob_slot_err(ins: list[Any], mkind: int, base: int, disp: int, width: int, rsp: int, framed: bool, fpm: XaiFpMap, rslots: XaiRslotsMap) -> str:
    op = head(ins)
    if (not al_truthy(framed)):
        return ""
    elif (al_num_eq(mkind, 6) or al_num_eq(mkind, 7)):
        if ((xav_fp_base_ea(base, rsp, framed, fpm) is None) and
            (xav_fp_base_ea((xav_i3(ins) if al_num_eq(mkind, 6) else xav_i2(ins)), rsp, framed, fpm) is None)):
            return ""
        else:
            return "SIB access through a frame address while a call-clobbered spill is live"
    elif (al_num_eq(op, 54) or al_num_eq(op, 55)):
        if ((xav_fp_base_ea(6, rsp, framed, fpm) is None) and
            (xav_fp_base_ea(7, rsp, framed, fpm) is None)):
            return ""
        else:
            return "rep movs over the frame while a call-clobbered spill is live"
    elif (al_num_eq(op, 243) or al_num_eq(op, 244)):
        if (xav_fp_base_ea(7, rsp, framed, fpm) is None):
            return ""
        else:
            return "rep stos over the frame while a call-clobbered spill is live"
    elif al_num_eq(op, 19):
        if al_truthy(xav_amir_clob_range_p(rslots, al_wrap((rsp + 8)), 8)):
            return "pop of a call-clobbered spill slot"
        else:
            return ""
    elif ((mkind >= 1) and (mkind <= 5)):
        be = xav_fp_base_ea(base, rsp, framed, fpm)
        if al_eq(be, sym("raw")):
            return "frame access of unknown offset while a call-clobbered spill is live"
        elif (not numberp(be)):
            return ""
        else:
            roff = al_wrap((al_wrap((be + disp)) + 8))
            if (not al_truthy(xav_amir_clob_range_p(rslots, roff, width))):
                return ""
            elif ((al_num_eq(op, 2) or al_num_eq(op, 3) or al_num_eq(op, 142) or al_num_eq(op, 96)) and
                al_num_eq(width, 8) and
                al_num_eq((roff & 7), 0)):
                return ""
            else:
                return "partial, vector or atomic access to a call-clobbered spill slot"
    else:
        return ""

# Reject a dangerous use of a call-clobbered dead register (mask `c0`, state slot 13): a memory access through it, an escape
# store (an aligned qword frame spill is allowed and tracked as `'clob`), an indirect branch, `rep movs` or `syscall`.
def xav_amir_clob_dead_err(ins: list[Any], mkind: int, base: int, rsp: int, framed: bool, fpm: XaiFpMap, c0: int) -> str:
    if al_num_eq(c0, 0):
        return ""
    else:
        op = head(ins)
        esc = xav_amir_escape_src(ins)
        frame_spill_p = (
            (
                (
                    lambda be:
                        (
                            (
                                lambda roff:
                                    (al_bool(al_num_eq((roff & 7), 0)) and al_bool((roff <= -16)))
                            )(al_wrap((al_wrap((be + xav_i2(ins))) + 8)))
                            if numberp(be)
                            else None
                        )
                )(xav_fp_base_ea(xav_i1(ins), rsp, framed, fpm))
                if al_truthy(framed)
                else None
            )
            if al_num_eq(op, 3)
            else None
        )
        if ((mkind >= 1) and (mkind <= 5) and (not al_num_eq((c0 & xav_bitm(base)), 0))):
            return ("memory access through call-clobbered register " + xav_reg_name(base))
        elif (al_num_eq(mkind, 6) and
            ((not al_num_eq((c0 & xav_bitm(xav_i2(ins))), 0)) or
                (not al_num_eq((c0 & xav_bitm(xav_i3(ins))), 0)))):
            return "SIB load through call-clobbered register"
        elif (al_num_eq(mkind, 7) and
            ((not al_num_eq((c0 & xav_bitm(xav_i1(ins))), 0)) or
                (not al_num_eq((c0 & xav_bitm(xav_i2(ins))), 0)))):
            return "SIB store through call-clobbered register"
        elif ((esc >= 0) and (not al_truthy(frame_spill_p)) and (not al_num_eq((c0 & xav_bitm(esc)), 0))):
            return ("call-clobbered register " + xav_reg_name(esc) + " escapes register file")
        elif ((al_num_eq(op, 54) or al_num_eq(op, 55)) and (not al_num_eq((c0 & 194), 0))):
            return "rep movs through call-clobbered rcx/rsi/rdi"
        elif ((al_num_eq(op, 243) or al_num_eq(op, 244)) and (not al_num_eq((c0 & 131), 0))):
            return "rep stos through call-clobbered rax/rcx/rdi"
        elif (al_num_eq(op, 53) and (not al_num_eq((c0 & 1989), 0))):
            return "call-clobbered register passed to syscall"
        else:
            return ""

# Check a rt_tail_guard transfer at `idx` of `imap`: every register its guarded tail callee may read on entry (the
# callee's live-on-entry mask when the same-block `lea-rip r11` names a user function, rax/rdi/rsi for the rt_b_apply
# and rt_b_funcall dispatchers, otherwise rax/r10 plus the closure arity proven by a `(2 r clo 12) (10 r K)` check, all
# six SysV arguments when unproven) must not be a call-clobbered dead register (r11 itself is checked as an argument).
def xav_amir_tg_clob_err(st: XaiAmirSt, imap: XaiInstVec, rt_tbls: Any, fn_name: str, idx: int) -> str:
    c0 = xav_cd_dead(al_at(st, 13))
    if al_num_eq(c0, 0):
        return ""
    else:
        tg_lbl = xav_amir_tg_target(imap, al_wrap((idx - 1)), 12)
        m = (193 if (al_equal(tg_lbl, "rt_b_apply") or al_equal(tg_lbl, "rt_b_funcall")) else ((1 | xav_amir_user_callee_mask(tg_lbl, rt_tbls)) if (stringp(tg_lbl) and (not al_truthy(string_eq_at(tg_lbl, 0, "rt_")))) else (1025 | xav_amir_clo_arity_mask(imap, al_wrap((idx - 1)), 11))))
        bad = (c0 & (m & 63487))
        if al_num_eq(bad, 0):
            return ""
        else:
            return (fn_name + "@" + str(idx) + ": call-clobbered register " + xav_reg_name(xav_first_bit_loop(bad, 0)) + " forwarded through rt_tail_guard to " + (tg_lbl if stringp(tg_lbl) else "<dynamic>"))

# Reject R2-03 address-derived or raw allocation pointers (`amask`, `aux.untag`, `cd.adr`) across interprocedural
# transfers (`ret`, direct user calls/tail-jumps, indirect `call-r`/`jmp-r`, and closure/tail-guard dispatchers).
def xav_amir_transfer_adr_err(ins: list[Any], op: int, st: XaiAmirSt, imap: XaiInstVec, jtl: bool, rt_tbls: Any, fn_name: str, idx: int) -> str:
    if (not (al_num_eq(op, 21) or
        al_num_eq(op, 9) or
        al_num_eq(op, 59) or
        (al_num_eq(op, 60) and (not al_truthy(jtl))) or
        ((op >= 5) and (op <= 8)))):
        return ""
    else:
        adr_m = xav_amir_transfer_adr_mask(st)
        if al_num_eq((adr_m & 4095), 0):
            return ""
        elif al_num_eq(op, 21):
            mvk = (xav_cd_mv(al_at(st, 13)) & 7)
            e0 = (
                ""
                if al_truthy(xav_str_ends_with_p(fn_name, "$f64"))
                else xav_amir_adr_mask_err(1, adr_m, "<return>", fn_name, idx)
            )
            if ((not al_equal(e0, "")) or (mvk < 2)):
                return e0
            else:
                return xav_amir_adr_mask_err(xav_amir_mv_need_mask(mvk), adr_m, "<mv-return>", fn_name, idx)
        elif (al_num_eq(op, 59) or al_num_eq(op, 60)):
            if al_truthy(fixnump(xav_i1(ins))):
                treg = xav_i1(ins)
                tb = xav_bitm(treg)
                elbl_p = al_bool((not al_num_eq((al_map_get_or(al_at(st, 10), 37, 0) & tb), 0)))
                am = (xav_amir_clo_arity_mask(imap, al_wrap((idx - 1)), treg) & (tb ^ -1))
                m = (am if al_truthy(elbl_p) else (am | tb))
                return xav_amir_adr_mask_err(m, adr_m, None, fn_name, idx)
            else:
                return ""
        else:
            tgt = (xav_i2(ins) if (al_num_eq(op, 5) or al_num_eq(op, 6)) else xav_i1(ins))
            if (not stringp(tgt)):
                return ""
            elif (not al_truthy(string_eq_at(tgt, 0, "rt_"))):
                return xav_amir_adr_mask_err(xav_amir_user_callee_mask(tgt, rt_tbls), adr_m, tgt, fn_name, idx)
            elif al_equal(tgt, "rt_call_clo"):
                return xav_amir_adr_mask_err((192 if al_truthy(xav_amir_staged_cnt_pos_p(st, 6)) else 196), adr_m, tgt, fn_name, idx)
            elif al_equal(tgt, "rt_call_clo_vec"):
                return xav_amir_adr_mask_err(1220, adr_m, tgt, fn_name, idx)
            elif al_equal(tgt, "rt_alloc_clo"):
                return xav_amir_adr_mask_err(198, adr_m, tgt, fn_name, idx)
            elif al_equal(tgt, "rt_tail_guard_chk"):
                return xav_amir_adr_mask_err(2049, adr_m, tgt, fn_name, idx)
            elif al_equal(tgt, "rt_tail_guard"):
                tg_lbl = xav_amir_tg_target(imap, al_wrap((idx - 1)), 12)
                m = (193 if (al_equal(tg_lbl, "rt_b_apply") or al_equal(tg_lbl, "rt_b_funcall")) else ((1 | xav_amir_user_callee_mask(tg_lbl, rt_tbls)) if (stringp(tg_lbl) and (not al_truthy(string_eq_at(tg_lbl, 0, "rt_")))) else (1025 | xav_amir_clo_arity_mask(imap, al_wrap((idx - 1)), 11))))
                return xav_amir_adr_mask_err((2049 | (m & 63487)), adr_m, (tg_lbl if stringp(tg_lbl) else tgt), fn_name, idx)
            else:
                return ""

# True when bit `r` of the 16-bit mask at bit offset `sh` of the packed CFI word `w` is set.
def xav_cfi_has_p(w: int, sh: int, r: int) -> bool:
    return (
        al_bool((r >= 0)) and
        (al_bool((r < 16)) and al_bool((not al_num_eq(((w >> (sh & 63)) & xav_bit(r)), 0))))
    )

# `cfa` word `a` with GPR `d` re-marked: forged `f`, static-derived `s`, exact user entry address `e`.
def xav_cfa_put(a: int, d: int, f: bool, s: bool, e: bool) -> int:
    bt = xav_bit(d)
    clr = (a & ((bt | (al_wrap((bt << 16)) | al_wrap((bt << 32)))) ^ -1))
    return (clr | ((bt if al_truthy(f) else 0) | ((al_wrap((bt << 16)) if al_truthy(s) else 0) | (al_wrap((bt << 32)) if al_truthy(e) else 0))))

# `cfb` word `b` with GPR `d` re-marked: guarded closure `g`, closure code word `w`, current fuel `fl`, current fuel
# minus a positive immediate `fd` (rax..r11 only).
def xav_cfb_put(b: int, d: int, g: bool, w: bool, fl: bool, fd: bool) -> int:
    bt = xav_bit(d)
    bd = (al_wrap((bt << 48)) if (d < 12) else 0)
    clr = (b & ((bt | (al_wrap((bt << 16)) | (al_wrap((bt << 32)) | bd))) ^ -1))
    return (clr | ((bt if al_truthy(g) else 0) | ((al_wrap((bt << 16)) if al_truthy(w) else 0) | ((al_wrap((bt << 32)) if al_truthy(fl) else 0) | (bd if (al_truthy(fd) and (d < 12)) else 0)))))

# F/S bits (1 forged, 2 static-derived) of the memory word at key `k` of map `m`: 3 for the fail-closed 'all.
def xav_cfm_get(m, k: int) -> int:
    if (m is None):
        return 0
    elif al_eq(m, sym("all")):
        return 3
    else:
        return al_map_get_or(m, k, 0)

# Memory map `m` with the word at key `k` set to F/S bits `v`, removed when 0; 'all stays 'all.
def xav_cfm_put(m, k: int, v: int):
    if al_eq(m, sym("all")):
        return m
    elif al_num_eq(v, 0):
        if (m is None):
            return m
        elif (not (k in m)):
            return m
        elif al_num_eq(al_len(m), 1):
            return None
        else:
            return map_del(m, k)
    elif (m is None):
        return map_put({}, k, v)
    elif al_num_eq(al_map_get_or(m, k, 0), v):
        return m
    else:
        return map_put(m, k, v)

# Memory map `m` with every aligned word from key `k` (8-aligned) below `end` marked forged.
# local
def xav_cfm_taint_loop(m, k: int, end: int):
    if (k >= end):
        return m
    else:
        return xav_cfm_taint_loop(xav_cfm_put(m, k, ((xav_cfm_get(m, k) & 3) | 1)), al_wrap((k + 8)), end)

# Join of two memory maps at a CFG merge: the union of their words, each with the union of its F/S bits; `a`
# itself when it already covers `b`.
def xav_cfm_merge(a, b):
    if al_eq(a, b):
        return a
    elif (al_eq(a, sym("all")) or al_eq(b, sym("all"))):
        return sym("all")
    elif (b is None):
        return xav_cfm_drop_g(a, map_keys(a), a)
    elif (a is None):
        return xav_cfm_drop_g(b, map_keys(b), b)
    else:
        res = xav_cfm_merge_loop(map_keys(a), a, b, xav_cfm_merge_loop(map_keys(b), b, a, a))
        if al_num_eq(al_len(res), 0):
            return None
        else:
            return res

# Fold the words of keys `ks` of map `b` into `acc` (xav-cfm-merge against the other side `o`): F/S bits unite and
# the guarded-closure bit 4 survives only where both sides carry it.
# local
def xav_cfm_merge_loop(ks: list[Any], b, o, acc):
    if (ks is None):
        return acc
    else:
        k = head(ks)
        old = al_map_get_or(acc, k, 0)
        vb = b.get(k)
        v = (((old | vb) & 3) | ((vb & al_map_get_or(o, k, 0)) & 4))
        return xav_cfm_merge_loop(tail(ks), b, o, (acc if al_num_eq(v, old) else (map_del(acc, k) if al_num_eq(v, 0) else map_put(acc, k, v))))

# Map `m` without the guarded-closure bit 4 on keys `ks` (a merge with a side that marks nothing), `m0` itself when
# none carried it.
# local
def xav_cfm_drop_g(m0, ks: list[Any], m):
    if (ks is None):
        if al_num_eq(al_len(m), 0):
            return None
        else:
            return m
    else:
        v = m.get(head(ks))
        return xav_cfm_drop_g(m0, tail(ks), (m if al_num_eq((v & 4), 0) else (map_del(m, head(ks)) if al_num_eq(v, 4) else map_put(m, head(ks), (v & 3)))))

# True when the memory maps `a` and `b` mark the same words with the same bits.
def xav_cfm_eq_p(a, b) -> bool:
    if al_eq(a, b):
        return True
    elif ((a is None) or (b is None) or al_eq(a, sym("all")) or al_eq(b, sym("all"))):
        return None
    elif (not al_num_eq(al_len(a), al_len(b))):
        return None
    else:
        return xav_cfm_eq_loop(map_keys(a), a, b)

# True when every key of `ks` maps to the same bits in `a` and `b`.
# local
def xav_cfm_eq_loop(ks: list[Any], a, b) -> bool:
    if (ks is None):
        return True
    elif (not al_num_eq(a.get(head(ks)), al_map_get_or(b, head(ks), -1))):
        return None
    else:
        return xav_cfm_eq_loop(tail(ks), a, b)

# State `st` with CFI words `a`, `b`, memory map `m` and environment word `e` (slots 14..17), `st` itself when they
# are unchanged.
def xav_amir_st_cfie(st: XaiAmirSt, a: int, b: int, m, e: int) -> XaiAmirSt:
    if (al_num_eq(al_at(st, 14), a) and
        al_num_eq(al_at(st, 15), b) and
        al_eq(al_at(st, 16), m) and
        al_num_eq(al_at(st, 17), e)):
        return st
    else:
        return [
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
            al_at(st, 10),
            al_at(st, 11),
            al_at(st, 12),
            al_at(st, 13),
            a,
            b,
            m,
            e
        ]

# State `st` with CFI words `a`, `b` and memory map `m` (slots 14..16) and its environment word kept, minus every WR
# code word `b` no longer marks W (WR is a subset of W).
def xav_amir_st_cfi(st: XaiAmirSt, a: int, b: int, m) -> XaiAmirSt:
    return xav_amir_st_cfie(st, a, b, m, (al_at(st, 17) & (4294967296 | (65535 | (b & 4294901760)))))

# True when environment word `e` (slot 17) carries EN: r10 is still the very closure the function was entered with.
def xav_cfe_en_p(e: int) -> bool:
    return al_bool((not al_num_eq((e & 4294967296), 0)))

# State `dst` carrying the CFI slots of `src`.
def xav_amir_st_cfi_of(dst: XaiAmirSt, src: XaiAmirSt) -> XaiAmirSt:
    return xav_amir_st_cfie(dst, al_at(src, 14), al_at(src, 15), al_at(src, 16), al_at(src, 17))

# CFI slots joined at a CFG merge of `old` and `new`: (values cfa cfb cfm cfe), F and S by union, the rest by
# intersection.
def xav_amir_cfi_join(old: XaiAmirSt, new: XaiAmirSt):
    a1 = al_at(old, 14)
    a2 = al_at(new, 14)
    return ((((a1 | a2) & 4294967295) | ((a1 & a2) & al_wrap((65535 << 32)))), (al_at(old, 15) & al_at(new, 15)), xav_cfm_merge(al_at(old, 16), al_at(new, 16)), (al_at(old, 17) & al_at(new, 17)))

# True when GPR `r` of state `st` may hold a real closure if its low 3 bits are the tag 4: not forged, a value kind
# (tagged or any), no fresh allocation and no frame, thread-context, local code label or label address provenance.
def xav_amir_cfi_elig_p(st: XaiAmirSt, r: int) -> bool:
    fpm = al_at(st, 10)
    k = xav_vk_get(al_at(st, 5), r)
    return (
        al_bool((r >= 0)) and
        (
            al_bool((r < 16)) and
            (
                al_bool((not al_num_eq(r, 4))) and
                (
                    al_bool((not al_num_eq(r, 5))) and
                    (
                        al_bool((not al_num_eq(r, 12))) and
                        (
                            al_bool((not al_num_eq(r, 13))) and
                            (
                                al_bool((not al_truthy(xav_cfi_has_p(al_at(st, 14), 0, r)))) and
                                (
                                    (al_bool(al_num_eq(k, 1)) or al_bool(al_num_eq(k, 3))) and
                                    (
                                        al_bool(al_num_eq((al_at(st, 3) & xav_bit(r)), 0)) and
                                        (
                                            al_bool(al_num_eq(al_len(fpm), 0)) or
                                            (
                                                al_bool((not (r in fpm))) and
                                                (
                                                    al_bool((not (al_wrap((r + 16)) in fpm))) and
                                                    al_bool(al_num_eq(((al_map_get_or(fpm, 36, 0) | al_map_get_or(fpm, 37, 0)) & xav_bit(r)), 0))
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

# Memory-map key of the word at `[base+disp]` in state `st`: its entry-rsp-relative frame address, 2^40 plus its
# thread-context offset through the exact TC base, or nil (heap or other untracked memory, or an unknown offset).
def xav_amir_cfi_mem_key(st: XaiAmirSt, base: int, disp):
    fpm = al_at(st, 10)
    be = xav_fp_base_ea(base, al_at(st, 0), xav_flag_pm(al_at(st, 2), 1), fpm)
    p = xav_fpm_tc_prov(fpm, base)
    if (not (numberp(disp) and (disp >= -1000000000) and (disp <= 1000000000))):
        return None
    elif numberp(be):
        return al_wrap((be + disp))
    elif (pairp(p) and al_eq(head(p), sym("tcb")) and numberp(tail(p))):
        return al_wrap((1099511627776 + al_wrap((tail(p) + disp))))
    else:
        return None

# F/S bits of the qword a load of `[base+disp]` reads in state `st`: an aligned frame word or a thread-context value
# word its memory-map bits (every raw TC word, the fuel included, is forged), a frame or TC address of unknown offset
# forged, a word read through a static-data-derived base forged (string bytes and constant pools are no values), and
# any other heap word clean (the memory-trust boundary: words stored to the heap are not tracked).
def xav_amir_cfi_load_bits(st: XaiAmirSt, base: int, disp) -> int:
    fpm = al_at(st, 10)
    be = xav_fp_base_ea(base, al_at(st, 0), xav_flag_pm(al_at(st, 2), 1), fpm)
    p = xav_fpm_tc_prov(fpm, base)
    if (not (numberp(disp) and (disp >= -1000000000) and (disp <= 1000000000))):
        return 1
    elif numberp(be):
        ea = al_wrap((be + disp))
        if al_num_eq((ea & 7), 0):
            return xav_cfm_get(al_at(st, 16), ea)
        else:
            return 1
    elif (not (be is None)):
        return 1
    elif (not (p is None)):
        if (pairp(p) and
            al_eq(head(p), sym("tcb")) and
            numberp(tail(p)) and
            al_truthy(xav_tc_value_off_p(al_wrap((tail(p) + disp))))):
            return xav_cfm_get(al_at(st, 16), al_wrap((1099511627776 + al_wrap((tail(p) + disp)))))
        else:
            return 1
    elif al_truthy(xav_cfi_has_p(al_at(st, 14), 16, base)):
        return 1
    else:
        return 0

# True when a qword SIB load `[base + idx*k]` in state `st` may read a forged word: a frame or thread-context base or
# index (those words are tracked only at exact offsets), or a static-data or constant-derived base (string bytes,
# constant pools, absolute addresses); the index is an offset, so a constant index into a value stays clean.
# local
def xav_amir_cfi_sib_forged_p(st: XaiAmirSt, base: int, idx: int) -> bool:
    fpm = al_at(st, 10)
    rsp = al_at(st, 0)
    framed = xav_flag_pm(al_at(st, 2), 1)
    return (
        True
        if (not (xav_fp_base_ea(base, rsp, framed, fpm) is None))
        else (
            True
            if (not (xav_fp_base_ea(idx, rsp, framed, fpm) is None))
            else (
                True
                if (not (xav_fpm_tc_prov(fpm, base) is None))
                else (True if (not (xav_fpm_tc_prov(fpm, idx) is None)) else xav_cfi_has_p(al_at(st, 14), 16, base))
            )
        )
    )

# F/S bits a qword store records for source GPR `r` in `cfa` word `a`.
# local
def xav_cfi_src_bits(a: int, r: int) -> int:
    return ((1 if al_truthy(xav_cfi_has_p(a, 0, r)) else 0) | (2 if al_truthy(xav_cfi_has_p(a, 16, r)) else 0))

# F/S bits a qword store records for an immediate: forged (1) when its low 3 bits are the closure tag 4, and
# static-derived (2) when it may be an absolute mapped address (>= 64 KiB, xav-cfi-abs-imm-p).
# local
def xav_cfi_imm_bits(imm) -> int:
    return ((1 if (numberp(imm) and (not f64p(imm)) and al_equal((imm % 8), 4)) else 0) | (2 if al_truthy(xav_cfi_abs_imm_p(imm)) else 0))

# True when immediate `imm` may be an absolute address of mapped memory: at least 64 KiB (Linux never maps the pages
# below mmap_min_addr, so nil, small fixnums and other small constants that merge with pointers stay clean).
# local
def xav_cfi_abs_imm_p(imm) -> bool:
    return (numberp(imm) and (al_bool((not f64p(imm))) and al_bool((imm >= 65536))))

# Memory map `m` after a store of `w` bytes at key `k` (nil: untracked memory) whose qword F/S bits are `v` (-1 for
# a partial, XMM or atomic store): an aligned qword records `v`, anything else marks every touched word forged.
# local
def xav_cfm_store(m, k, w: int, v: int):
    if (k is None):
        return m
    elif (al_num_eq(w, 8) and (v >= 0) and al_num_eq((k & 7), 0)):
        return xav_cfm_put(m, k, v)
    else:
        return xav_cfm_taint_loop(m, (k & -8), al_wrap((k + w)))

# Memory map after `ins` in state `st` (`a` its pre-state `cfa` word): every store into a tracked frame or
# thread-context word (push, mov, immediate, partial, XMM, atomic, direct gs:) updates it (xav-cfm-store).
def xav_amir_cfi_store_map(ins: list[Any], st: XaiAmirSt, a: int):
    op = head(ins)
    m = al_at(st, 16)
    __xar_case_k = op
    if al_equal(__xar_case_k, 18):
        return xav_cfm_store(m, al_wrap((al_at(st, 0) - 8)), 8, xav_cfi_src_bits(a, xav_i1(ins)))
    elif al_equal(__xar_case_k, 20):
        return xav_cfm_store(m, al_wrap((al_at(st, 0) - 8)), 8, xav_cfi_imm_bits(xav_i1(ins)))
    elif al_equal(__xar_case_k, 3):
        k = xav_amir_cfi_mem_key(st, xav_i1(ins), xav_i2(ins))
        r = xav_i3(ins)
        sb = xav_cfi_src_bits(a, r)
        gbit = (
            4
            if (numberp(k) and
                (k < 0) and
                (al_wrap((k + 8)) <= -16) and
                al_truthy(xav_flag_pm(al_at(st, 2), 1)) and
                al_num_eq((sb & 1), 0) and
                al_truthy(xav_cfi_has_p(al_at(st, 15), 0, r)))
            else 0
        )
        return xav_cfm_store(m, k, 8, (sb | gbit))
    elif al_equal(__xar_case_k, 142):
        return xav_cfm_store(m, xav_amir_cfi_mem_key(st, xav_i1(ins), xav_i2(ins)), 8, xav_cfi_imm_bits(xav_i3(ins)))
    elif al_equal(__xar_case_k, 73):
        return xav_cfm_store(m, xav_amir_cfi_mem_key(st, xav_i1(ins), xav_i2(ins)), 8, xav_cfi_src_bits(a, xav_i3(ins)))
    elif al_equal(__xar_case_k, 71) or al_equal(__xar_case_k, 150):
        off = xav_i1(ins)
        if (not (numberp(off) and (off >= -1000000000) and (off <= 1000000000))):
            return m
        else:
            return xav_cfm_store(m, al_wrap((1099511627776 + off)), 8, (xav_cfi_src_bits(a, xav_i2(ins)) if al_num_eq(op, 71) else xav_cfi_imm_bits(xav_i2(ins))))
    elif al_equal(__xar_case_k, 39) or al_equal(__xar_case_k, 136) or al_equal(__xar_case_k, 144) or al_equal(__xar_case_k, 72) or al_equal(__xar_case_k, 74) or al_equal(__xar_case_k, 96) or al_equal(__xar_case_k, 98) or al_equal(__xar_case_k, 107) or al_equal(__xar_case_k, 115) or al_equal(__xar_case_k, 122) or al_equal(__xar_case_k, 128) or al_equal(__xar_case_k, 151):
        w = (lambda __xar_k: (1 if al_equal(__xar_k, 39) else (2 if al_equal(__xar_k, 144) else (4 if al_equal(__xar_k, 136) or al_equal(__xar_k, 115) else (8 if al_equal(__xar_k, 72) or al_equal(__xar_k, 74) or al_equal(__xar_k, 96) else (16 if al_equal(__xar_k, 98) or al_equal(__xar_k, 151) else 32))))))(op)
        return xav_cfm_store(m, xav_amir_cfi_mem_key(st, xav_i1(ins), xav_i2(ins)), w, -1)
    else:
        return m

# True when lea-rip label `lbl` is the exact entry of a user function (`xfn_*` / `xfn:*`, bare or behind an object
# prefix), never a local block label of the current function (xav-amir-code-ref-p) or a runtime routine.
# local
def xav_amir_cfi_entry_lbl_p(lbl, l2b: XaiStrIntMap) -> bool:
    return (
        (
            al_bool((not al_truthy(xav_amir_code_ref_p(lbl, l2b))))
            if al_truthy(al_or(xav_amir_user_ns_p(lbl, "xfn_"), lambda: xav_amir_user_ns_p(lbl, "xfn:")))
            else None
        )
        if stringp(lbl)
        else None
    )

# `(values cfa cfb)` for GPR destination `d` of a load (or the old memory word of xadd / xchg / cmpxchg) of
# `[base+disp]` in state `st` over defaults `a0`/`b0`: the code word `[c+4]` of a guarded closure `c` (W, forged: a
# code address is no value), otherwise the word's F/S bits (xav-amir-cfi-load-bits) unless `fx` proves a fixnum, and a
# guarded closure (G) from a frame word a closure guard marked (memory-map bit 4) that reloads as a value (`dvk`, the
# destination's value kind after the step: a slot left unscanned across a GC call reloads raw).
# local
def xav_amir_cfi_load_dst(st: XaiAmirSt, a0: int, b0: int, d: int, base: int, disp, fx: bool, ext: int, dvk: int):
    cw = ((xav_cfi_has_p(al_at(st, 15), 0, base) if (ext < 0) else None) if al_equal(disp, 4) else None)
    bits = ((0 if (ext < 0) else ext) | xav_amir_cfi_load_bits(st, base, disp))
    g = (
        al_bool((ext < 0)) and
        (
            al_bool((not al_truthy(cw))) and
            (
                al_bool(al_num_eq((bits & 5), 4)) and
                (al_bool(al_num_eq(dvk, 1)) or al_bool(al_num_eq(dvk, 3)))
            )
        )
    )
    return (xav_cfa_put(a0, d, (
        cw
        if al_truthy(cw)
        else (al_bool((not al_truthy(fx))) and al_bool((not al_num_eq((bits & 1), 0))))
    ), al_bool((not al_num_eq((bits & 2), 0))), None), xav_cfb_put(b0, d, g, cw, None, None))

# `(values cfa cfb)` after non-call `ins` (state `st` before it; `fxp` and `nvk` the fixnum mask and value kinds after
# the step, `rmask`/`wmask` its GPR read and write masks): every written GPR loses its G/W/E/FL/FD marks and becomes
# forged unless `fxp` proves it a fixnum, and static-derived when it read a static-derived GPR; copies, cmov, loads,
# constants (static-derived when they may be an absolute address, xav-cfi-abs-imm-p), lea-sib (static-derived through
# its base only), rip-relative value loads, static-object and allocation tags and the fuel tick refine that.
def xav_amir_cfi_regs(ins: list[Any], prev_ins, st: XaiAmirSt, fxp: int, nvk: int, rmask: int, wmask: int, l2b: XaiStrIntMap, code_lbls: XaiStrSet):
    op = head(ins)
    a = al_at(st, 14)
    b = al_at(st, 15)
    wm3 = (wmask | (al_wrap((wmask << 16)) | al_wrap((wmask << 32))))
    sdef = (0 if al_num_eq(((a >> 16) & rmask), 0) else wmask)
    a0 = ((a & (wm3 ^ -1)) | ((wmask & (fxp ^ -1)) | al_wrap((sdef << 16))))
    b0 = (b & ((wm3 | al_wrap(((wmask & 4095) << 48))) ^ -1))
    d = (xav_i2(ins) if (al_num_eq(op, 76) or al_num_eq(op, 140)) else xav_i1(ins))
    dfx = (
        (
            al_bool((d >= 0)) and
            (al_bool((d < 16)) and al_bool((not al_num_eq((fxp & al_wrap((1 << (d & 63)))), 0))))
        )
        if al_truthy(fixnump(d))
        else None
    )
    __xar_case_k = op
    if al_equal(__xar_case_k, 1):
        s = xav_i2(ins)
        return (xav_cfa_put(a0, d, xav_cfi_has_p(a, 0, s), xav_cfi_has_p(a, 16, s), xav_cfi_has_p(a, 32, s)), xav_cfb_put(b0, d, xav_cfi_has_p(b, 0, s), xav_cfi_has_p(b, 16, s), xav_cfi_has_p(b, 32, s), xav_cfi_has_p(b, 48, s)))
    elif al_equal(__xar_case_k, 76):
        s = xav_i3(ins)
        return (xav_cfa_put(a0, d, al_or(xav_cfi_has_p(a, 0, d), lambda: xav_cfi_has_p(a, 0, s)), al_or(xav_cfi_has_p(a, 16, d), lambda: xav_cfi_has_p(a, 16, s)), (xav_cfi_has_p(a, 32, s) if al_truthy(xav_cfi_has_p(a, 32, d)) else None)), xav_cfb_put(b0, d, (xav_cfi_has_p(b, 0, s) if al_truthy(xav_cfi_has_p(b, 0, d)) else None), (xav_cfi_has_p(b, 16, s) if al_truthy(xav_cfi_has_p(b, 16, d)) else None), (xav_cfi_has_p(b, 32, s) if al_truthy(xav_cfi_has_p(b, 32, d)) else None), (xav_cfi_has_p(b, 48, s) if al_truthy(xav_cfi_has_p(b, 48, d)) else None)))
    elif al_equal(__xar_case_k, 2):
        return xav_amir_cfi_load_dst(st, a0, b0, d, xav_i2(ins), xav_i3(ins), dfx, -1, xav_vk_get(nvk, d))
    elif al_equal(__xar_case_k, 44) or al_equal(__xar_case_k, 187):
        return (xav_cfa_put(a0, d, (xav_amir_cfi_sib_forged_p(st, xav_i2(ins), xav_i3(ins)) if (not al_truthy(dfx)) else None), None, None), b0)
    elif al_equal(__xar_case_k, 72) or al_equal(__xar_case_k, 73):
        return xav_amir_cfi_load_dst(st, a0, b0, xav_i3(ins), xav_i1(ins), xav_i2(ins), None, 0, 0)
    elif al_equal(__xar_case_k, 74):
        return xav_amir_cfi_load_dst(st, a0, b0, 0, xav_i1(ins), xav_i2(ins), None, xav_cfi_src_bits(a, 0), 0)
    elif al_equal(__xar_case_k, 19):
        bits = xav_cfm_get(al_at(st, 16), al_at(st, 0))
        return (xav_cfa_put(a0, d, (al_bool((not al_truthy(dfx))) and al_bool((not al_num_eq((bits & 1), 0)))), al_bool((not al_num_eq((bits & 2), 0))), None), b0)
    elif al_equal(__xar_case_k, 70):
        off = xav_i2(ins)
        bits = (
            xav_cfm_get(al_at(st, 16), al_wrap((1099511627776 + off)))
            if (numberp(off) and al_truthy(xav_tc_value_off_p(off)))
            else 1
        )
        return (xav_cfa_put(a0, d, al_bool((not al_num_eq((bits & 1), 0))), al_bool((not al_num_eq((bits & 2), 0))), None), xav_cfb_put(b0, d, None, None, al_equal(off, 328), None))
    elif al_equal(__xar_case_k, 4):
        return (xav_cfa_put(a0, d, al_bool((not al_num_eq((xav_cfi_imm_bits(xav_i2(ins)) & 1), 0))), xav_cfi_abs_imm_p(xav_i2(ins)), None), b0)
    elif al_equal(__xar_case_k, 148):
        return (xav_cfa_put(a0, d, al_bool((not al_truthy(dfx))), xav_cfi_has_p(a, 16, xav_i2(ins)), None), b0)
    elif al_equal(__xar_case_k, 16):
        return (xav_cfa_put(a0, d, al_bool((not al_truthy(xav_amir_rrip_val_lbl_p(xav_i2(ins), code_lbls)))), None, None), b0)
    elif al_equal(__xar_case_k, 15):
        return (xav_cfa_put(a0, d, True, xav_amir_static_obj_lbl_p(xav_i2(ins), code_lbls), xav_amir_cfi_entry_lbl_p(xav_i2(ins), l2b)), b0)
    elif al_equal(__xar_case_k, 11) or al_equal(__xar_case_k, 14):
        return (xav_amir_cfi_tag_a(ins, prev_ins, st, a, a0, dfx, code_lbls), xav_amir_cfi_tick_b(ins, b, b0))
    elif al_equal(__xar_case_k, 12):
        return (a0, xav_amir_cfi_tick_b(ins, b, b0))
    elif al_equal(__xar_case_k, 24) or al_equal(__xar_case_k, 27) or al_equal(__xar_case_k, 163):
        return ((xav_cfa_put(a0, d, None, None, None) if al_equal(d, xav_i2(ins)) else a0), b0)
    elif al_equal(__xar_case_k, 71):
        if al_equal(xav_i1(ins), 328):
            return (a0, ((b & 4294967295) | al_wrap((xav_bit(xav_i2(ins)) << 32))))
        else:
            return (a0, b0)
    else:
        return (a0, b0)

# `cfa` word after `add d, imm` (11) or `lea d, [base+disp]` (14) over default `a0`: the static-object tag right
# after its lea-rip (xav-amir-static-tag-p) is a static value (clean, static-derived), an allocation tag of a fresh
# nursery object is a clean value unless it is the closure tag 4 (AIR never builds a closure inline), and
# `lea d, [s+0]` copies s's F/S/E bits.
# local
def xav_amir_cfi_tag_a(ins: list[Any], prev_ins, st: XaiAmirSt, a: int, a0: int, dfx: bool, code_lbls: XaiStrSet) -> int:
    op = head(ins)
    d = xav_i1(ins)
    base = (d if al_num_eq(op, 11) else xav_i2(ins))
    k = (xav_i2(ins) if al_num_eq(op, 11) else xav_i3(ins))
    if (not numberp(k)):
        return a0
    elif al_truthy(xav_amir_static_tag_p(prev_ins, base, k, code_lbls)):
        return xav_cfa_put(a0, d, None, True, None)
    elif ((not al_num_eq((al_at(st, 3) & xav_bit(base)), 0)) and (k >= 1) and (k <= 6)):
        return xav_cfa_put(a0, d, al_bool(al_num_eq(k, 4)), None, None)
    elif (al_num_eq(op, 14) and al_equal(k, 0)):
        return xav_cfa_put(a0, d, (xav_cfi_has_p(a, 0, base) if (not al_truthy(dfx)) else None), xav_cfi_has_p(a, 16, base), xav_cfi_has_p(a, 32, base))
    else:
        return a0

# `cfb` word after `sub d, imm` (12) over default `b0`: the sandbox fuel tick makes `d` a decremented fuel copy (FD)
# when it held the current fuel (FL, never an earlier decrement: one tick, one subtraction) and `imm` is a positive
# i32.
# local
def xav_amir_cfi_tick_b(ins: list[Any], b: int, b0: int) -> int:
    d = xav_i1(ins)
    k = xav_i2(ins)
    if (al_num_eq(head(ins), 12) and
        numberp(k) and
        (not f64p(k)) and
        (k >= 1) and
        (k <= 2147483647) and
        al_truthy(xav_cfi_has_p(b, 32, d))):
        return xav_cfb_put(b0, d, None, None, None, True)
    else:
        return b0

# `(values cfa cfb)` after call `ins` (9 / 59) from state `st`: the caller-saved GPRs (rax, rcx, rdx, rsi, rdi,
# r8..r11) lose every mark and become forged except the return registers (rax, and rdx/rcx/r8 after a user call that
# may return several values), rt_tail_guard_chk passes rax through, and no fuel copy survives (the callee ticks it).
def xav_amir_cfi_call(ins: list[Any], st: XaiAmirSt):
    a = al_at(st, 14)
    tgt = (xav_i1(ins) if al_num_eq(head(ins), 9) else None)
    tgc = al_equal(tgt, "rt_tail_guard_chk")
    wrs = al_equal(tgt, "rt_x64_wr_slow")
    res = ((0 if (al_truthy(tgc) or al_truthy(wrs) or (xav_amir_vec_scratch_size(tgt) > 0)) else 1) | (
        262
        if (al_truthy(xav_mv_user_call_p(tgt)) and
            (not al_equal(tgt, "rt_b_funcall")) and
            (not (stringp(tgt) and al_truthy(xav_str_ends_with_p(tgt, "$f64")))))
        else 0
    ))
    c = (3072 if al_truthy(wrs) else (4038 if al_truthy(tgc) else 4039))
    c3 = (c | (al_wrap((c << 16)) | al_wrap((c << 32))))
    return (((a & (c3 ^ -1)) | (c & (res ^ -1))), ((al_at(st, 15) & 4294967295) & ((c | al_wrap((c << 16))) ^ -1)))

# Drop bit 4 (`G`) from every `cfm` word outside the live GC-scanned root window `[ea = -8*(nslots+2), -24]` across a
# call: unscanned frame slots are not updated by a moving GC, so a closure pointer in them may be stale after a call.
# local
def xav_cfm_call_drop_g(m, framed: bool, nslots: int):
    if ((m is None) or al_eq(m, sym("all"))):
        return m
    elif ((not al_truthy(framed)) or (nslots <= 0)):
        return xav_cfm_drop_g(m, map_keys(m), m)
    else:
        lo = al_wrap((-8 * al_wrap((nslots + 2))))
        res = al_map_fold((lambda acc, k, v: (acc if (al_num_eq((v & 4), 0) or ((k >= lo) and (k <= -24))) else (map_del(acc, k) if al_num_eq(v, 4) else map_put(acc, k, (v & 3))))), m, m)
        if al_num_eq(al_len(res), 0):
            return None
        else:
            return res

# `(values cfa cfb cfm cfe)` (slots 14..17) after `ins` stepped from `st`, folded into the step's single post-state
# allocation (xav-amir-mk-stf): `sw` packs the GPR read (bits 0..15) and write (bits 16..31) masks of `ins`, and
# `fxp` / `nvk` are the post-step fixnum mask and value kinds (xav-amir-cfi-regs, xav-amir-cfi-call,
# xav-amir-cfi-store-map, xav-amir-cfi-env-step). A call clobbers r10, so no Q copy or WR code word survives it, and
# any guarded-closure bit on an unscanned frame slot is cleared.
def xav_amir_cfi_words(ins: list[Any], prev_ins, st: XaiAmirSt, sw: int, fxp: int, nvk: int, l2b: XaiStrIntMap, code_lbls: XaiStrSet):
    op = head(ins)
    if (al_num_eq(op, 9) or al_num_eq(op, 59)):
        a, b = xav_amir_cfi_call(ins, st)
        wrs = (al_bool(al_num_eq(op, 9)) and al_equal(xav_i1(ins), "rt_x64_wr_slow"))
        m0 = (
            al_at(st, 16)
            if al_truthy(wrs)
            else xav_cfm_call_drop_g(al_at(st, 16), xav_flag_pm(al_at(st, 2), 1), al_at(st, 1))
        )
        m1 = (
            (
                lambda be:
                    (xav_cfm_store(m0, be, 16, -1) if numberp(be) else sym("all"))
            )(xav_fp_base_ea(7, al_at(st, 0), xav_flag_pm(al_at(st, 2), 1), al_at(st, 10)))
            if (al_num_eq(op, 9) and stringp(xav_i1(ins)) and (xav_amir_vec_scratch_size(xav_i1(ins)) > 0))
            else m0
        )
        return (a, b, m1, 0)
    else:
        wmask = ((sw >> 16) & 65535)
        a, b = (
    (al_at(st, 14), al_at(st, 15))
    if (al_num_eq(wmask, 0) and (not al_truthy(xav_amir_cfi_regs_op_p(op))))
    else xav_amir_cfi_regs(ins, prev_ins, st, fxp, nvk, (sw & 65535), wmask, l2b, code_lbls)
)
        return (a, b, xav_amir_cfi_store_map(ins, st, al_at(st, 14)), xav_amir_cfi_env_step(ins, st, wmask, b))

# True when xav-amir-cfi-regs gives opcode `op` its own transfer arm; any other instruction that writes no GPR leaves
# the `cfa` and `cfb` words unchanged, so xav-amir-cfi-words skips the call for it.
# local
def xav_amir_cfi_regs_op_p(op: int) -> bool:
    __xar_case_k = op
    if al_equal(__xar_case_k, 1) or al_equal(__xar_case_k, 76) or al_equal(__xar_case_k, 2) or al_equal(__xar_case_k, 44) or al_equal(__xar_case_k, 187) or al_equal(__xar_case_k, 72) or al_equal(__xar_case_k, 73) or al_equal(__xar_case_k, 74) or al_equal(__xar_case_k, 19) or al_equal(__xar_case_k, 70) or al_equal(__xar_case_k, 4) or al_equal(__xar_case_k, 148) or al_equal(__xar_case_k, 16) or al_equal(__xar_case_k, 15) or al_equal(__xar_case_k, 11) or al_equal(__xar_case_k, 14) or al_equal(__xar_case_k, 12) or al_equal(__xar_case_k, 24) or al_equal(__xar_case_k, 27) or al_equal(__xar_case_k, 163) or al_equal(__xar_case_k, 71):
        return True
    else:
        return None

# True when GPR `s` holds the value of r10 in environment word `e` (r10 itself or a Q copy).
# local
def xav_cfe_r10_p(e: int, s) -> bool:
    return (
        (
            al_bool((s >= 0)) and
            (
                al_bool((s < 16)) and
                (al_bool(al_num_eq(s, 10)) or al_bool((not al_num_eq((e & xav_bitm(s)), 0))))
            )
        )
        if al_truthy(fixnump(s))
        else None
    )

# Environment word (slot 17) after non-call `ins` from `st` (`wmask` its GPR write mask, `nb` the post-step `cfb`):
# a write that may change r10 empties Q and WR (`mov r10, s` / `lea r10, [s+0]` of a register outside Q restarts Q
# as {s}; a copy from r10 or a Q register, or a cmov between two of them, keeps r10's value); a copy of r10 or a Q
# register joins Q, any other write leaves it; a copy keeps the WR mark of its source, a cmov only when both sides
# carry it, and `mov d, [c+4]` of a guarded closure `c` (a W code word, xav-amir-cfi-load-dst) is WR when `c` is
# r10 or in Q. WR stays a subset of the post-step W marks, and EN survives only while r10 keeps its value.
def xav_amir_cfi_env_step(ins: list[Any], st: XaiAmirSt, wmask: int, nb: int) -> int:
    ew = al_at(st, 17)
    if al_num_eq(wmask, 0):
        if ((ew < 4294967296) or al_num_eq((xav_gpr_write_superset(ins) & 1024), 0)):
            return ew
        else:
            return (ew & 4294967295)
    else:
        op = head(ins)
        en = (ew & 4294967296)
        e = (ew & 65535)
        wr = ((ew >> 16) & 65535)
        cp = (al_bool(al_num_eq(op, 1)) or (al_bool(al_num_eq(op, 14)) and al_equal(xav_i3(ins), 0)))
        d = (xav_i1(ins) if al_truthy(cp) else (xav_i2(ins) if al_num_eq(op, 76) else (xav_i1(ins) if al_num_eq(op, 2) else -1)))
        s = (xav_i2(ins) if al_truthy(cp) else (xav_i3(ins) if al_num_eq(op, 76) else (xav_i2(ins) if al_num_eq(op, 2) else -1)))
        s_r10 = xav_cfe_r10_p(e, s)
        keep = ((wmask ^ -1) & 65535)
        e1 = (e & keep)
        wr1 = (wr & keep)
        if (not al_num_eq((wmask & 1024), 0)):
            if ((al_truthy(cp) or al_num_eq(op, 76)) and al_equal(d, 10) and al_truthy(s_r10)):
                return (ew & (4294967296 | (65535 | (nb & 4294901760))))
            elif (al_truthy(cp) and al_equal(d, 10) and al_truthy(fixnump(s)) and (s >= 0) and (s < 16)):
                return xav_bitm(s)
            else:
                return 0
        elif (al_truthy(cp) and al_truthy(fixnump(d)) and (d >= 0) and (d < 16)):
            return (en | (((e1 | xav_bitm(d)) if al_truthy(s_r10) else e1) | al_wrap((((wr1 | (
                xav_bitm(d)
                if (al_truthy(fixnump(s)) and (s >= 0) and (s < 16) and (not al_num_eq((wr & xav_bitm(s)), 0)))
                else 0
            )) & (nb >> 16)) << 16))))
        elif (al_num_eq(op, 76) and al_truthy(fixnump(d)) and (d >= 0) and (d < 16)):
            return (en | (((e1 | xav_bitm(d)) if (al_truthy(s_r10) and (not al_num_eq((e & xav_bitm(d)), 0))) else e1) | al_wrap((((wr1 | (
                xav_bitm(d)
                if (al_truthy(fixnump(s)) and
                    (s >= 0) and
                    (s < 16) and
                    (not al_num_eq((wr & xav_bitm(s)), 0)) and
                    (not al_num_eq((wr & xav_bitm(d)), 0)))
                else 0
            )) & (nb >> 16)) << 16))))
        elif (al_num_eq(op, 2) and
            al_equal(xav_i3(ins), 4) and
            al_truthy(s_r10) and
            al_truthy(fixnump(d)) and
            (d >= 0) and
            (d < 16)):
            return (en | (e1 | al_wrap((((wr1 | xav_bitm(d)) & (nb >> 16)) << 16))))
        else:
            return (en | (e1 | al_wrap(((wr1 & (nb >> 16)) << 16))))

# Indirect transfer check of target GPR `tr` (`what` names the transfer) under `cfa`/`cfb`/`cfe` words `a`/`b`/`e`:
# "" when it holds the exact address of a user function entry, or the code word of a guarded closure that is
# bit-identical to r10 (WR: the callee reads its captured values from the closure in r10, so the environment must be
# the very closure the code word came from, not another guarded closure) while r10 is a guarded closure; else why not.
# local
def xav_amir_cfi_tgt_err(tr: int, a: int, b: int, e: int, what: str) -> str:
    if al_truthy(xav_cfi_has_p(a, 32, tr)):
        return ""
    elif (al_truthy(xav_cfi_has_p(b, 16, tr)) and
        al_truthy(xav_cfi_has_p(b, 0, 10)) and
        al_truthy(xav_cfi_has_p(e, 16, tr))):
        return ""
    elif (al_truthy(xav_cfi_has_p(b, 16, tr)) and al_truthy(xav_cfi_has_p(b, 0, 10))):
        return (what + " through " + xav_reg_name(tr) + " with the code word of a guarded closure other than the closure" + " environment r10 (mixed closure code word and environment)")
    elif al_truthy(xav_cfi_has_p(b, 16, tr)):
        return (what + " through " + xav_reg_name(tr) + " with a closure environment r10 that is not a guarded closure")
    else:
        return ("unverified " + what + " target " + xav_reg_name(tr) + ": not the code word of a tag-4-guarded closure nor a function entry address")

# rt_b_funcall / rt_b_apply check: "" unless the staged argv[0] (the closure, a counted frame word at the frame
# pointer in rsi, verified by xav-amir-staged-window-err) may be forged.
# local
def xav_amir_cfi_argv0_err(st: XaiAmirSt, tgt: str) -> str:
    fpm = al_at(st, 10)
    be = (None if al_num_eq(al_len(fpm), 0) else al_map_get_or(fpm, 6, None))
    if (not al_truthy(xav_amir_staged_cnt_pos_p(st, 7))):
        return ""
    elif (not numberp(be)):
        return ("closure dispatcher " + tgt + " argv[0] is not a tracked frame word")
    elif (not al_num_eq((xav_cfm_get(al_at(st, 16), be) & 1), 0)):
        return ("closure dispatcher " + tgt + " called with a forged closure in argv[0]")
    else:
        return ""

# CFI sink kind of a direct transfer target `tgt`, one length dispatch instead of a chain of string compares: 1
# rt_tail_guard, 2 rt_call_clo / rt_call_clo_vec, 3 rt_alloc_clo, 4 rt_b_funcall / rt_b_apply, 5 a runtime routine
# calling the closure in rdi, 6 one calling the closures in rdi and rsi (xav-amir-rt-clo-arg-mask), 7 rt_f16_widen_v
# (needs half selector + cfm taint), 8 rt_f16_narrow_v / rt_fma_soft_v* (needs cfm taint), 0 anything else.
def xav_amir_cfi_rt_kind(tgt) -> int:
    if (not (stringp(tgt) and al_truthy(string_eq_at(tgt, 0, "rt_")))):
        return 0
    else:
        __xar_case_k = al_len(tgt)
        if al_equal(__xar_case_k, 9):
            if al_equal(tgt, "rt_b_pmap"):
                return 5
            else:
                return 0
        elif al_equal(__xar_case_k, 10):
            if al_equal(tgt, "rt_b_apply"):
                return 4
            elif al_equal(tgt, "rt_b_spawn"):
                return 5
            elif al_equal(tgt, "rt_b_pfold"):
                return 6
            else:
                return 0
        elif al_equal(__xar_case_k, 11):
            if al_equal(tgt, "rt_call_clo"):
                return 2
            elif al_equal(tgt, "rt_b_xa_try"):
                return 5
            elif al_equal(tgt, "rt_acr_pmap"):
                return 5
            elif al_equal(tgt, "rt_b_future"):
                return 5
            else:
                return 0
        elif al_equal(__xar_case_k, 12):
            if al_equal(tgt, "rt_alloc_clo"):
                return 3
            elif al_equal(tgt, "rt_b_funcall"):
                return 4
            elif al_equal(tgt, "rt_acr_spawn"):
                return 5
            elif al_equal(tgt, "rt_acr_pfold"):
                return 6
            else:
                return 0
        elif al_equal(__xar_case_k, 13):
            if al_equal(tgt, "rt_tail_guard"):
                return 1
            elif al_equal(tgt, "rt_b_map_fold"):
                return 5
            elif al_equal(tgt, "rt_b_pmap_vec"):
                return 5
            elif al_equal(tgt, "rt_acr_future"):
                return 5
            else:
                return 0
        elif al_equal(__xar_case_k, 14):
            if al_equal(tgt, "rt_f16_widen_v"):
                return 7
            else:
                return 0
        elif al_equal(__xar_case_k, 15):
            if al_equal(tgt, "rt_call_clo_vec"):
                return 2
            elif al_equal(tgt, "rt_acr_pmap_vec"):
                return 5
            elif al_equal(tgt, "rt_f16_narrow_v"):
                return 8
            else:
                return 0
        elif al_equal(__xar_case_k, 17):
            if (al_equal(tgt, "rt_fma_soft_v2f64") or al_equal(tgt, "rt_fma_soft_v4f32")):
                return 8
            else:
                return 0
        else:
            return 0

# CFI and fuel sink check of `ins` in state `st` (before it; `jtbl-last` marks a verified jump-table dispatch): every
# indirect call or jump (call-r, jmp-r, rt_tail_guard's r11) goes to a guarded closure's code word or a function
# entry, the closure dispatchers get an unforged closure (rt_call_clo* in rdi, rt_b_funcall / rt_b_apply in argv[0],
# the closure arguments of xav-amir-rt-clo-arg-mask), rt_alloc_clo gets a function entry, and gs:[328] only ever
# receives the current fuel minus a positive immediate.
def xav_amir_cfi_sink_err(ins: list[Any], st: XaiAmirSt, jtbl_last: bool) -> str:
    op = head(ins)
    a = al_at(st, 14)
    b = al_at(st, 15)
    if (al_num_eq(op, 59) or al_num_eq(op, 60)):
        if (al_num_eq(op, 60) and al_truthy(jtbl_last)):
            return ""
        else:
            return xav_amir_cfi_tgt_err(xav_i1(ins), a, b, al_at(st, 17), ("call-r" if al_num_eq(op, 59) else "jmp-r"))
    elif (al_num_eq(op, 71) and al_equal(xav_i1(ins), 328)):
        if al_truthy(xav_cfi_has_p(b, 48, xav_i2(ins))):
            return ""
        else:
            return "sandbox fuel gs:[328] written with a value that is not the current fuel minus a positive immediate"
    elif (not (al_num_eq(op, 5) or
        al_num_eq(op, 6) or
        al_num_eq(op, 7) or
        al_num_eq(op, 8) or
        al_num_eq(op, 9))):
        return ""
    else:
        tgt = (xav_i2(ins) if (al_num_eq(op, 5) or al_num_eq(op, 6)) else xav_i1(ins))
        k = xav_amir_cfi_rt_kind(tgt)
        __xar_case_k = k
        if al_equal(__xar_case_k, 0) or al_equal(__xar_case_k, 7) or al_equal(__xar_case_k, 8):
            return ""
        elif al_equal(__xar_case_k, 1):
            return xav_amir_cfi_tgt_err(11, a, b, al_at(st, 17), "rt_tail_guard")
        elif al_equal(__xar_case_k, 2):
            if al_truthy(xav_amir_cfi_elig_p(st, 7)):
                return ""
            else:
                return ("closure dispatcher " + tgt + " called with a forged closure value in rdi")
        elif al_equal(__xar_case_k, 3):
            if al_truthy(xav_cfi_has_p(a, 32, 7)):
                return ""
            else:
                return "rt_alloc_clo code pointer rdi is not the address of a user function entry"
        elif al_equal(__xar_case_k, 4):
            return xav_amir_cfi_argv0_err(st, tgt)
        else:
            if (not al_truthy(xav_amir_cfi_elig_p(st, 7))):
                return ("runtime routine " + tgt + " called with a forged closure value in rdi")
            elif (al_num_eq(k, 6) and (not al_truthy(xav_amir_cfi_elig_p(st, 6)))):
                return ("runtime routine " + tgt + " called with a forged closure value in rsi")
            else:
                return ""

# Successor entered when the closure tag test ending block `[s, e)` (last instruction `i0`) matched (ZF=1: the
# fallthrough of `ne`, the local target of `e`), or -1.
# local
def xav_amir_clo_match_blk(i0: list[Any], l2b: XaiStrIntMap, fall_blk: int) -> int:
    tgt = xav_i2(i0)
    tk = xav_lbl_key(tgt)
    tb = (l2b.get(tk) if (tk in l2b) else -1)
    if (not (al_num_eq(head(i0), 5) or al_num_eq(head(i0), 6))):
        return -1
    elif (al_equal(xav_i1(i0), "ne") and
        (al_truthy(xav_trap_label_p(tgt)) or ((tb >= 0) and (not al_num_eq(tb, fall_blk))))):
        return fall_blk
    elif (al_equal(xav_i1(i0), "e") and (tb >= 0) and (not al_num_eq(tb, fall_blk))):
        return tb
    else:
        return -1

# True when the last write to GPR `c` in `imap[s..i)` is a constant whose low 3 bits are not the closure tag 4 (so a
# tag-4 test of it never matches), scanning back with the fail-closed write superset.
# local
def xav_amir_clo_const_p(imap: XaiInstVec, s: int, i: int, c: int) -> bool:
    if (i < s):
        return None
    else:
        ins = al_at(imap, i)
        if al_num_eq((xav_gpr_write_superset(ins) & xav_bit(c)), 0):
            return xav_amir_clo_const_p(imap, s, al_wrap((i - 1)), c)
        elif (al_num_eq(head(ins), 4) and
            al_equal(xav_i1(ins), c) and
            numberp(xav_i2(ins)) and
            (not f64p(xav_i2(ins)))):
            return al_bool((not al_equal((xav_i2(ins) % 8), 4)))
        else:
            return None

# Closure tag guard ending block `[s, e)` (`eq0` / `slots0` the copy partition and rbp-slot equalities at its entry,
# xav-amir-copy-eq): nil, or `(blk reg mask base disp drop eq-slots)` for the successor `blk` entered when the low 3 bits
# matched the tag 4. Register forms `(14 t c -4) (13 t 7) (5|6 cc L)` and `(1 t c) (31 t 7) (10 t 4) (5|6 cc L)` test c
# (`reg`; `mask` the GPRs and `eq-slots` the rbp frame slots then bit-identical to it); `(2 t base disp) (31 t 7)
# (10 t 4) (5|6 cc L)` and `(3 base disp t) (31 t 7) (10 t 4) (5|6 cc L)` test a frame word (`reg` -1); `drop` is t when
# c is a block-local constant whose low bits are not 4, so the matching edge is never taken.
def xav_amir_clo_guard_info(imap: XaiInstVec, s: int, e: int, l2b: XaiStrIntMap, fall_blk: int, eq0, slots0: XaiIntIntMap):
    if (al_wrap((e - s)) < 3):
        return None
    else:
        i0 = al_at(imap, al_wrap((e - 1)))
        i1 = al_at(imap, al_wrap((e - 2)))
        i2 = al_at(imap, al_wrap((e - 3)))
        i3 = (al_at(imap, al_wrap((e - 4))) if (al_wrap((e - 4)) >= s) else [-1])
        lea_p = (
            (
                (
                    (
                        (
                            (al_bool((not al_equal(xav_i1(i2), xav_i2(i2)))) if al_truthy(fixnump(xav_i2(i2))) else None)
                            if al_equal(xav_i1(i1), xav_i1(i2))
                            else None
                        )
                        if al_equal(xav_i2(i1), 7)
                        else None
                    )
                    if al_num_eq(head(i1), 13)
                    else None
                )
                if al_equal(xav_i3(i2), -4)
                else None
            )
            if al_num_eq(head(i2), 14)
            else None
        )
        and_p = (
            (
                (
                    (
                        (
                            (
                                (
                                    (
                                        (al_bool((not al_equal(xav_i1(i3), xav_i2(i3)))) if al_truthy(fixnump(xav_i2(i3))) else None)
                                        if al_equal(xav_i1(i3), xav_i1(i2))
                                        else None
                                    )
                                    if (al_num_eq(head(i3), 1) or al_num_eq(head(i3), 2))
                                    else None
                                )
                                if al_equal(xav_i1(i1), xav_i1(i2))
                                else None
                            )
                            if al_equal(xav_i2(i2), 7)
                            else None
                        )
                        if al_num_eq(head(i2), 31)
                        else None
                    )
                    if al_equal(xav_i2(i1), 4)
                    else None
                )
                if al_num_eq(head(i1), 10)
                else None
            )
            if (not al_truthy(lea_p))
            else None
        )
        st_p = (
            (
                (
                    (
                        (
                            (
                                (
                                    (
                                        (
                                            (
                                                (
                                                    (
                                                        lambda tr:
                                                            (
                                                                (
                                                                    al_bool((tr >= 0)) and
                                                                    (
                                                                        al_bool((tr < 16)) and
                                                                        (
                                                                            al_bool((not al_num_eq(tr, 4))) and
                                                                            (
                                                                                al_bool((not al_num_eq(tr, 5))) and
                                                                                (al_bool((not al_num_eq(tr, 12))) and al_bool((not al_num_eq(tr, 13))))
                                                                            )
                                                                        )
                                                                    )
                                                                )
                                                                if al_truthy(fixnump(tr))
                                                                else None
                                                            )
                                                    )(xav_i3(i3))
                                                    if (not al_equal(xav_i1(i3), xav_i3(i3)))
                                                    else None
                                                )
                                                if al_truthy(fixnump(xav_i1(i3)))
                                                else None
                                            )
                                            if al_equal(xav_i3(i3), xav_i1(i2))
                                            else None
                                        )
                                        if al_num_eq(head(i3), 3)
                                        else None
                                    )
                                    if al_equal(xav_i1(i1), xav_i1(i2))
                                    else None
                                )
                                if al_equal(xav_i2(i2), 7)
                                else None
                            )
                            if al_num_eq(head(i2), 31)
                            else None
                        )
                        if al_equal(xav_i2(i1), 4)
                        else None
                    )
                    if al_num_eq(head(i1), 10)
                    else None
                )
                if (not al_truthy(and_p))
                else None
            )
            if (not al_truthy(lea_p))
            else None
        )
        blk = (
            xav_amir_clo_match_blk(i0, l2b, fall_blk)
            if (al_truthy(lea_p) or al_truthy(and_p) or al_truthy(st_p))
            else -1
        )
        if (blk < 0):
            return None
        elif (al_truthy(and_p) and al_num_eq(head(i3), 2)):
            return [blk, -1, 0, xav_i2(i3), xav_i3(i3), None, None]
        elif al_truthy(st_p):
            return [
                blk,
                -1,
                0,
                xav_i1(i3),
                xav_i2(i3),
                xav_amir_clo_const_p(imap, s, al_wrap((e - 5)), xav_i3(i3)),
                None
            ]
        else:
            c = xav_i2((i2 if al_truthy(lea_p) else i3))
            lim = al_wrap((e - (3 if al_truthy(lea_p) else 4)))
            vids, slots1 = xav_slot_eq_sim(imap, s, al_wrap((e - 1)), eq0, slots0)
            v = al_map_get_or(vids, c, c)
            gm = (xav_vid_match_mask_loop(vids, v, v, 0, 0) & 53199)
            return [
                blk,
                c,
                gm,
                0,
                0,
                xav_amir_clo_const_p(imap, s, al_wrap((lim - 1)), c),
                xav_slot_eq_match_list(slots1, (gm | xav_bit(c)))
            ]

# Mark every eligible rbp frame slot in `disps` (proven bit-identical to the guarded register) with bit 4 (`G`) in `m`.
# local
def xav_amir_mark_eq_slots(st: XaiAmirSt, disps: XaiIntList, m):
    if (disps is None):
        return m
    else:
        disp = head(disps)
        if al_truthy(xav_amir_cfi_slot_elig_p(st, 5, disp)):
            k = xav_amir_cfi_mem_key(st, 5, disp)
            return xav_amir_mark_eq_slots(st, tail(disps), (xav_cfm_put(m, k, (xav_cfm_get(m, k) | 4)) if numberp(k) else m))
        else:
            return xav_amir_mark_eq_slots(st, tail(disps), m)

# True when the aligned frame word at `[base+disp]` of state `st` may hold a real closure: an unforged memory-map
# word holding a tagged value (no raw, uninitialized, allocation or call-clobbered slot tag) in a framed function.
# local
def xav_amir_cfi_slot_elig_p(st: XaiAmirSt, base: int, disp) -> bool:
    framed = xav_flag_pm(al_at(st, 2), 1)
    be = xav_fp_base_ea(base, al_at(st, 0), framed, al_at(st, 10))
    return (
        (
            (
                (
                    (
                        (
                            lambda ea:
                                (
                                    lambda tag:
                                        (
                                            al_bool(al_num_eq((ea & 7), 0)) and
                                            (
                                                al_bool((al_wrap((ea + 8)) <= -16)) and
                                                (
                                                    al_bool(al_num_eq((xav_cfm_get(al_at(st, 16), ea) & 5), 0)) and
                                                    (al_bool((tag is None)) or (al_eq(tag, sym("nfx")) or al_eq(tag, sym("nfx-nil"))))
                                                )
                                            )
                                        )
                                )(xav_rs_get(al_at(st, 6), al_wrap((ea + 8))))
                        )(al_wrap((be + disp)))
                        if (disp <= 1000000000)
                        else None
                    )
                    if (disp >= -1000000000)
                    else None
                )
                if numberp(disp)
                else None
            )
            if numberp(be)
            else None
        )
        if al_truthy(framed)
        else None
    )

# Apply closure guard `gi` (xav-amir-clo-guard-info) to `edges`: the matching edge into `(car gi)` is dropped when it is
# never taken, otherwise a closure-eligible guarded register, its register copies, and its bit-identical eligible rbp
# frame slots become guarded closures (G), and a guarded eligible frame word is marked guarded (memory-map bit 4).
def xav_amir_mark_clo_edges(edges: XaiEdgeList, gi, acc: XaiEdgeList) -> XaiEdgeList:
    if (edges is None):
        return reverse(acc)
    else:
        ed = head(edges)
        st = tail(ed)
        c = nth(1, gi)
        if (not al_num_eq(head(ed), head(gi))):
            return xav_amir_mark_clo_edges(tail(edges), gi, cons(ed, acc))
        elif al_truthy(nth(5, gi)):
            return xav_amir_mark_clo_edges(tail(edges), gi, acc)
        elif ((c >= 0) and al_truthy(xav_amir_cfi_elig_p(st, c))):
            gm = (nth(2, gi) | xav_bit(c))
            q = (0 if al_num_eq((gm & 1024), 0) else (gm & (1024 ^ 65535)))
            m2 = xav_amir_mark_eq_slots(st, nth(6, gi), al_at(st, 16))
            return xav_amir_mark_clo_edges(tail(edges), gi, cons(
                cons(head(ed), xav_amir_st_cfie(st, al_at(st, 14), (al_at(st, 15) | gm), m2, (al_at(st, 17) | q))),
                acc
            ))
        elif ((c < 0) and al_truthy(xav_amir_cfi_slot_elig_p(st, nth(3, gi), nth(4, gi)))):
            k = xav_amir_cfi_mem_key(st, nth(3, gi), nth(4, gi))
            return xav_amir_mark_clo_edges(tail(edges), gi, cons(
                cons(
                    head(ed),
                    xav_amir_st_cfi(st, al_at(st, 14), al_at(st, 15), xav_cfm_put(al_at(st, 16), k, (xav_cfm_get(al_at(st, 16), k) | 4)))
                ),
                acc
            ))
        else:
            return xav_amir_mark_clo_edges(tail(edges), gi, cons(ed, acc))

# True when the user function `lbl` of this dump reads r10 on entry (its live-on-entry mask, rt-tbls slot 7, computed
# by xav-amir-compute-interproc): a closure body that takes its captured values from the closure in r10. A function of
# another unit is verified there, against the same rule for its own callers.
# local
def xav_amir_env_reader_p(lbl, rt_tbls: Any) -> bool:
    amap = xav_rt_tbl(rt_tbls, 7, None)
    return (
        stringp(lbl) and
        (
            al_bool((not (amap is None))) and
            (al_bool((lbl in amap)) and al_bool((not al_num_eq((amap.get(lbl) & 1024), 0))))
        )
    )

# Label that the same-block `lea-rip` feeding GPR `r` at `imap[i]` (scanning back at most `rem` instructions through
# `mov` and `lea r, [s+0]` copies) materialized, or nil when a label, call, other write or the scan limit comes first.
# local
def xav_amir_lrip_src(imap: XaiInstVec, i: int, r: int, rem: int):
    if ((i < 0) or (rem < 0)):
        return None
    else:
        ins = al_at(imap, i)
        op = head(ins)
        if (al_num_eq(op, 0) or al_num_eq(op, 9) or al_num_eq(op, 59)):
            return None
        elif al_num_eq((xav_gpr_write_superset(ins) & xav_bit(r)), 0):
            return xav_amir_lrip_src(imap, al_wrap((i - 1)), r, al_wrap((rem - 1)))
        elif (al_num_eq(op, 15) and al_equal(xav_i1(ins), r) and stringp(xav_i2(ins))):
            return xav_i2(ins)
        elif (al_num_eq(op, 1) and al_equal(xav_i1(ins), r) and al_truthy(fixnump(xav_i2(ins)))):
            return xav_amir_lrip_src(imap, al_wrap((i - 1)), xav_i2(ins), al_wrap((rem - 1)))
        elif (al_num_eq(op, 14) and
            al_equal(xav_i1(ins), r) and
            al_truthy(fixnump(xav_i2(ins))) and
            al_equal(xav_i3(ins), 0)):
            return xav_amir_lrip_src(imap, al_wrap((i - 1)), xav_i2(ins), al_wrap((rem - 1)))
        else:
            return None

# Immediate last stored into GPR `r` before `imap[i]` within the same straight-line block, following plain `mov` and
# `lea r, [s+0]` copies up to `rem` instructions back, or nil when a label, call, other write, or the limit comes first.
# local
def xav_amir_const_copy_src(imap: XaiInstVec, i: int, r: int, rem: int):
    if ((i < 0) or (rem < 0)):
        return None
    else:
        ins = al_at(imap, i)
        op = head(ins)
        if (al_num_eq(op, 0) or al_num_eq(op, 9) or al_num_eq(op, 59)):
            return None
        elif al_num_eq((xav_gpr_write_superset(ins) & xav_bit(r)), 0):
            return xav_amir_const_copy_src(imap, al_wrap((i - 1)), r, al_wrap((rem - 1)))
        elif (al_num_eq(op, 4) and al_equal(xav_i1(ins), r) and al_truthy(fixnump(xav_i2(ins)))):
            return xav_i2(ins)
        elif ((al_num_eq(op, 24) or al_num_eq(op, 27) or al_num_eq(op, 163)) and
            al_equal(xav_i1(ins), r) and
            al_equal(xav_i2(ins), r)):
            return 0
        elif (al_num_eq(op, 1) and al_equal(xav_i1(ins), r) and al_truthy(fixnump(xav_i2(ins)))):
            return xav_amir_const_copy_src(imap, al_wrap((i - 1)), xav_i2(ins), al_wrap((rem - 1)))
        elif (al_num_eq(op, 14) and
            al_equal(xav_i1(ins), r) and
            al_truthy(fixnump(xav_i2(ins))) and
            al_equal(xav_i3(ins), 0)):
            return xav_amir_const_copy_src(imap, al_wrap((i - 1)), xav_i2(ins), al_wrap((rem - 1)))
        else:
            return None

# True when `rt_f16_widen_v`'s `half` selector in `rsi` (reg 6) is proven in `{0, 1}` via a same-block constant/copy
# or an active unsigned upper bound `<= 2`, bounding `[buf + (half << 3) .. +8)` inside the 16-byte scratch buffer.
# local
def xav_amir_half_ok_p(st: XaiAmirSt, imap: XaiInstVec, idx: int) -> bool:
    h = xav_amir_const_copy_src(imap, al_wrap((idx - 1)), 6, 64)
    return al_or(
        ((al_bool(al_num_eq(h, 0)) or al_bool(al_num_eq(h, 1))) if al_truthy(fixnump(h)) else None),
        lambda: (al_bool((not al_num_eq((al_at(st, 12) & 64), 0))) and al_bool(((al_at(st, 11)).get(6) <= 2)))
    )

# Closure-environment check of transfer `ins` at `idx` of function `fn-name` in state `st`: a user function that reads
# r10 on entry (xav-amir-env-reader-p) takes its captured values from the closure in r10, which holds them only when it
# is the closure the body was allocated for, the one whose code word an indirect closure transfer jumps through
# (xav-amir-cfi-tgt-err). Any other entry is refused: a direct call or jump naming the reader, and an indirect
# transfer through an exact entry address (E, resolved to its same-block lea-rip by xav-amir-lrip-src, unresolved
# while the dump has a reader: fail closed), except a self transfer whose r10 is still its entry closure (EN).
# Also verifies that `rt_f16_widen_v`'s `half` selector in `rsi` is proven in `{0, 1}`.
def xav_amir_cfi_env_err(ins: list[Any], st: XaiAmirSt, imap: XaiInstVec, rt_tbls: Any, idx: int, fn_name: str) -> str:
    op = head(ins)
    tgt = (xav_i1(ins) if (al_num_eq(op, 7) or al_num_eq(op, 8) or al_num_eq(op, 9)) else (xav_i2(ins) if (al_num_eq(op, 5) or al_num_eq(op, 6)) else None))
    ireg = (xav_i1(ins) if (al_num_eq(op, 59) or al_num_eq(op, 60)) else (11 if al_equal(tgt, "rt_tail_guard") else -1))
    lbl = (tgt if (stringp(tgt) and (not al_truthy(string_eq_at(tgt, 0, "rt_")))) else ((
        lambda l:
            (sym("unknown") if (l is None) else l)
    )(xav_amir_lrip_src(imap, al_wrap((idx - 1)), ireg, 24)) if (al_truthy(fixnump(ireg)) and
        (ireg >= 0) and
        al_truthy(xav_cfi_has_p(al_at(st, 14), 32, ireg)) and
        (al_len(xav_rt_tbl(rt_tbls, 12, {})) > 0)) else None))
    if al_equal(tgt, "rt_f16_widen_v"):
        if al_truthy(xav_amir_half_ok_p(st, imap, idx)):
            return ""
        else:
            return "rt_f16_widen_v half selector in rsi is not proven in {0, 1}"
    elif (not (al_eq(lbl, sym("unknown")) or
        (stringp(lbl) and al_truthy(xav_amir_env_reader_p(lbl, rt_tbls))))):
        return ""
    elif (al_equal(lbl, fn_name) and al_truthy(xav_cfe_en_p(al_at(st, 17)))):
        return ""
    else:
        return ("function " + (lbl if stringp(lbl) else "<indirect entry>") + " reads r10 as its closure environment but is entered " + xav_amir_env_entry_why(st, al_equal(lbl, fn_name)))

# Why state `st` may not enter a function that reads r10 on entry (xav-amir-cfi-env-err; `self-p` a self transfer,
# the edge back into its entry block included): the existing guard and static-record reasons first, then the
# identity reason (another closure, even a guarded one, may hold fewer captured slots than the body reads).
# local
def xav_amir_env_entry_why(st: XaiAmirSt, self_p: bool) -> str:
    if (not al_truthy(xav_cfi_has_p(al_at(st, 15), 0, 10))):
        return "with an r10 that is not a guarded closure"
    elif al_truthy(xav_cfi_has_p(al_at(st, 14), 16, 10)):
        return "with a static closure record in r10 (no captured slots)"
    elif al_truthy(self_p):
        return "again with an r10 other than its unmodified entry closure"
    else:
        return "directly, not through the code word of its own closure (another closure may hold fewer captured slots)"

# Immediate the last same-block write of GPR `r` before `imap[i]` stored (`mov r, imm`, or a zeroing `xor` / `sub r,
# r`; scanning back at most `rem` instructions), or nil when a label, call, any other write or the limit comes first.
# local
def xav_amir_const_src(imap: XaiInstVec, i: int, r: int, rem: int):
    if ((i < 0) or (rem < 0)):
        return None
    else:
        ins = al_at(imap, i)
        op = head(ins)
        if (al_num_eq(op, 0) or al_num_eq(op, 9) or al_num_eq(op, 59)):
            return None
        elif al_num_eq((xav_gpr_write_superset(ins) & xav_bit(r)), 0):
            return xav_amir_const_src(imap, al_wrap((i - 1)), r, al_wrap((rem - 1)))
        elif (al_num_eq(op, 4) and al_equal(xav_i1(ins), r) and al_truthy(fixnump(xav_i2(ins)))):
            return xav_i2(ins)
        elif ((al_num_eq(op, 24) or al_num_eq(op, 27) or al_num_eq(op, 163)) and
            al_equal(xav_i1(ins), r) and
            al_equal(xav_i2(ins), r)):
            return 0
        else:
            return None

# Number of SysV argument registers (rdi, rsi, rdx, rcx, r8, r9 in order) up to the last one GPR mask `m` holds: the
# arity a closure body with live-on-entry mask `m` must declare.
def xav_amir_arity_need(m: int) -> int:
    if (not al_num_eq((m & 512), 0)):
        return 6
    elif (not al_num_eq((m & 256), 0)):
        return 5
    elif (not al_num_eq((m & 2), 0)):
        return 4
    elif (not al_num_eq((m & 4), 0)):
        return 3
    elif (not al_num_eq((m & 64), 0)):
        return 2
    elif (not al_num_eq((m & 128), 0)):
        return 1
    else:
        return 0

# Capture-count and arity check of a transfer to rt_alloc_clo at `idx` of `imap` from state `st`: the closure body it
# allocates for (the same-block lea-rip of rdi, xav-amir-lrip-src) reads `k` captured slots of its environment (rt-tbls
# slot 12, xav-amir-env-extents; 0 when it reads none), so `nenv` in rdx must be a same-block constant of at least `k`
# (xav-amir-const-src); and it reads the argument registers of its live-on-entry mask (rt-tbls slot 7), so the arity
# in rsi must be a same-block constant covering them (a negative one never passes an arity guard): a guarded closure
# call trusts the arity word for the registers it passes (xav-amir-clo-arity-mask). An rdi that is no exact entry
# address is xav-amir-cfi-sink-err's to refuse; an unresolved one, an unbounded extent and a body the dump does not
# define (but in Tier A another unit's export) fail closed.
# local
def xav_amir_alloc_clo_err(st: XaiAmirSt, imap: XaiInstVec, idx: int, rt_tbls: Any) -> str:
    if (not al_truthy(xav_cfi_has_p(al_at(st, 14), 32, 7))):
        return ""
    else:
        lbl = xav_amir_lrip_src(imap, al_wrap((idx - 1)), 7, 64)
        ext = xav_rt_tbl(rt_tbls, 12, {})
        amap = xav_rt_tbl(rt_tbls, 7, {})
        k = (0 if (not stringp(lbl)) else (ext.get(lbl) if (lbl in ext) else 0))
        need = (xav_amir_arity_need(amap.get(lbl)) if (stringp(lbl) and (lbl in amap)) else 0)
        arity = (xav_amir_const_src(imap, al_wrap((idx - 1)), 6, 64) if (need > 0) else 0)
        nenv = (xav_amir_const_src(imap, al_wrap((idx - 1)), 2, 64) if (k > 0) else 0)
        if (not stringp(lbl)):
            return "rt_alloc_clo code pointer rdi is not a same-block lea-rip of a function entry"
        elif ((not (lbl in amap)) and
            (al_truthy(xav_rt_strict_unpriv_p(rt_tbls)) or al_truthy(xav_amir_fn_same_unit_p(lbl)))):
            return ("rt_alloc_clo of " + lbl + ", a closure body this dump does not define (its captured slots are unknown)")
        elif ((need > 0) and ((not al_truthy(fixnump(arity))) or ((arity >= 0) and (arity < need)))):
            return ("rt_alloc_clo of " + lbl + " declares arity " + (str(arity) if al_truthy(fixnump(arity)) else "<no same-block constant>") + " in rsi, but its body reads " + str(need) + " argument registers")
        elif al_num_eq(k, 0):
            return ""
        elif (k >= xav_env_unbounded()):
            return ("rt_alloc_clo of " + lbl + ", whose closure environment escapes or is read at an unknown offset")
        elif (not al_truthy(fixnump(nenv))):
            return ("rt_alloc_clo of " + lbl + " (its body reads " + str(k) + " captured slots) with no same-block constant nenv in rdx")
        elif (nenv < k):
            return ("rt_alloc_clo of " + lbl + " allocates " + str(nenv) + " captured slots, but its body reads " + str(k))
        else:
            return ""

# True when local label `lbl` of `imap` starts a block whose first instruction calls or jumps to rt_sandbox_fuel_err:
# the cold fuel-exhaustion stub of a framed loop-header tick (xa-be-x64-emit-sb-fuel-loop).
# local
def xav_amir_fuel_stub_p(imap: XaiInstVec, lbl, i: int, n: int) -> bool:
    if (i >= n):
        return None
    elif al_truthy((
        lambda ins:
            (al_bool(al_num_eq(head(ins), 0)) and al_equal(xav_lbl_key(xav_i1(ins)), xav_lbl_key(lbl)))
    )(al_at(imap, i))):
        j = xav_amir_skip_lbl_idx(imap, al_wrap((i + 1)), n)
        return (
            (
                lambda nx:
                    (
                        (al_bool(al_num_eq(head(nx), 9)) or al_bool(al_num_eq(head(nx), 7))) and
                        al_equal(xav_i1(nx), "rt_sandbox_fuel_err")
                    )
            )(al_at(imap, j))
            if (j < n)
            else None
        )
    else:
        return xav_amir_fuel_stub_p(imap, lbl, al_wrap((i + 1)), n)

# First index at or after `i` (below `n`) of `imap` that is no label pseudo-instruction.
# local
def xav_amir_skip_lbl_idx(imap: XaiInstVec, i: int, n: int) -> int:
    if ((i < n) and al_num_eq(head(al_at(imap, i)), 0)):
        return xav_amir_skip_lbl_idx(imap, al_wrap((i + 1)), n)
    else:
        return i

# Fuel tick shape check of the fuel store `ins` = `(71 328 r)` at `idx`: "" when the instruction before it is the
# `sub r, imm` that produced r (its flags reach the check) and the one after it is `jl` to rt_sandbox_fuel_err or to
# a cold stub calling it (xav-amir-fuel-stub-p), the compiler fuel tick; else why not. Without that trap a guest could
# keep storing smaller budgets past zero until the signed 64-bit fuel wraps around to a huge positive value.
def xav_amir_fuel_tick_err(ins: list[Any], imap: XaiInstVec, idx: int) -> str:
    n = al_len(imap)
    r = xav_i2(ins)
    pv = (al_at(imap, al_wrap((idx - 1))) if (idx > 0) else [-1])
    nx = (al_at(imap, al_wrap((idx + 1))) if (al_wrap((idx + 1)) < n) else [-1])
    tgt = (xav_i2(nx) if al_num_eq(head(nx), 5) else None)
    if (not (al_num_eq(head(pv), 12) and al_equal(xav_i1(pv), r))):
        return "sandbox fuel gs:[328] store not directly after the subtraction of its fuel tick"
    elif (not (al_num_eq(head(nx), 5) and
        al_equal(xav_i1(nx), "l") and
        (al_equal(tgt, "rt_sandbox_fuel_err") or al_truthy(xav_amir_fuel_stub_p(imap, tgt, 0, n))))):
        return "sandbox fuel gs:[328] store not directly followed by the jl rt_sandbox_fuel_err trap of its fuel tick"
    else:
        return ""

# Why some edge of `edges` into the entry block 0 of a function that reads r10 on entry may not re-enter its body
# (`need` bit 2, xav-amir-verify-fn), or "": every such edge must still carry the unmodified entry closure in r10
# (EN, xav-cfe-en-p), since a jump back re-enters the body with that environment (xav-amir-cfi-env-err).
def xav_amir_entry_edges_err(edges: XaiEdgeList) -> str:
    if (edges is None):
        return ""
    elif (al_num_eq(head(head(edges)), 0) and
        (not al_truthy(xav_cfe_en_p(al_at(tail(head(edges)), 17))))):
        st = tail(head(edges))
        return ("jump back to the entry of a function that reads r10 as its closure environment with an r10 " + (
            "that is not a guarded closure (or is a static closure record)"
            if ((not al_truthy(xav_cfi_has_p(al_at(st, 15), 0, 10))) or
                al_truthy(xav_cfi_has_p(al_at(st, 14), 16, 10)))
            else "other than its unmodified entry closure"
        ))
    else:
        return xav_amir_entry_edges_err(tail(edges))

