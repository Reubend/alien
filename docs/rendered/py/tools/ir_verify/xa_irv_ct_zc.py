# [Alien pure view (python) | 38 fns, 0 structs | 0 effectful]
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
def al_map_get_or(m, k, d):  # preserves nil values when key is present
    if not isinstance(m, dict): raise TypeError("map-get-or: expected map")
    return m[k] if k in m else d
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Build a field-tracked raw C-ABI struct/array region at byte offsets 0, 8, 16, ... (untagged pointer, po = 0).
# Undeclared offsets read as secret fail-closed (`ms = t, cs = t`). Returns `(values c ptr-av)`.
def xct_entry_c_struct(c: XaiCfgMap, fs: list[Any], id: str):
    c2, m = xct_entry_c_fields(c, fs, id, 0, 0, {})
    return (xct_fld_init(map_put(xct_rg_put(c2, id, True, True, None, "obj"), "sspec", True), id, m), xct_with_po(xct_mk(None, 0, 0, None, None, map_put({}, id, True), None), 0))

# Populate field-map slots at 8-byte offsets `off` for raw C struct fields `fs`: `(values c slots)`.
# local
def xct_entry_c_fields(c: XaiCfgMap, fs: list[Any], id: str, off: int, k: int, m: XctAmap):
    if (fs is None):
        return (c, m)
    else:
        c2, v = xct_entry_c_field(c, head(fs), (id + "." + str(k)))
        return xct_entry_c_fields(c2, tail(fs), id, al_wrap((off + 8)), al_wrap((k + 1)), map_put(m, off, v))

# Abstract value of one raw C-struct field spec (`p` public i64, `x` secret i64, `b` borrowed secret raw buffer,
# `B` borrowed public raw buffer, integer `N` exact public constant, or nested `c[...]`): `(values c av)`.
# local
def xct_entry_c_field(c: XaiCfgMap, f, id: str):
    if pairp(f):
        return xct_entry_c_struct(c, nth(1, f), id)
    elif numberp(f):
        return (c, xct_const(f))
    elif al_equal(f, "p"):
        return (c, xct_pub())
    elif al_equal(f, "x"):
        return (c, xct_sec())
    elif al_equal(f, "b"):
        return xct_entry_av(c, "rawbuf-s", id, True)
    elif al_equal(f, "B"):
        return xct_entry_av(c, "rawbuf-p", id, None)
    else:
        return (c, xct_top())

# Level A transfer for `l.alloca (i N)`: creates a fresh field-tracked stack region whose unwritten bytes read as
# secret (`ms = t, cs = t`, empty `fld` map) and returns an untagged public pointer at object position 0.
def xct_eval_alloca(c: XaiCfgMap, dst: str, args: list[Any]) -> XaiCfgMap:
    n = (xct_imm(head(args)) if pairp(args) else None)
    site = (c.get("fn") + "@al@" + dst)
    if ((n is None) or (n < 1) or (n > 65536)):
        return xct_viol(c, (xct_where(c) + ": invalid l.alloca size (fail closed)"))
    else:
        return xct_def(
            xct_fld_init(xct_rg_put(c, site, True, True, None, "obj"), site, {}),
            dst,
            xct_with_po(xct_mk(None, 0, 0, None, None, map_put({}, site, True), None), 0)
        )

# Byte width of an AIR-L vector type `(type (v T N))` or `(type (vec T N))`, or 0 (fail closed) when unrecognized.
# local
def xct_vtype_bytes(tform) -> int:
    if (pairp(tform) and al_equal(xav_air_id(head(tform)), "type") and pairp(tail(tform))):
        vt = head(tail(tform))
        vk = (xav_air_id(head(vt)) if pairp(vt) else "")
        if (pairp(vt) and
            (al_equal(vk, "v") or al_equal(vk, "vec")) and
            al_num_eq(xav_list_len(vt), 3) and
            numberp(nth(2, vt)) and
            (nth(2, vt) > 0)):
            el = xav_air_id(nth(1, vt))
            eb = (1 if (al_equal(el, "i8") or al_equal(el, "u8")) else (2 if (al_equal(el, "i16") or al_equal(el, "u16")) else (4 if (al_equal(el, "i32") or al_equal(el, "u32") or al_equal(el, "f32")) else (8 if (al_equal(el, "i64") or
                al_equal(el, "u64") or
                al_equal(el, "f64") or
                al_equal(el, "val") or
                al_equal(el, "ptr")) else 0))))
            if (eb > 0):
                return al_wrap((eb * nth(2, vt)))
            else:
                return 0
        else:
            return 0
    else:
        return 0

# Level A transfer for `v.load ((type V) base off)`: checks base & offset public, reads vector bytes using exact width.
def xct_eval_vload(c: XaiCfgMap, dsts: list[Any], args: list[Any]) -> XaiCfgMap:
    if (xav_list_len(args) < 3):
        return xct_viol(c, (xct_where(c) + ": malformed v.load arity (fail closed)"))
    else:
        base = xct_opnd(c, nth(1, args))
        off = xct_opnd(c, nth(2, args))
        w = xct_vtype_bytes(nth(0, args))
        if (not al_truthy(xct_all_p([base, off]))):
            return c
        else:
            c1 = xct_addr_check(c, "v.load", base, xct_const(0), off)
            raw = xct_objrel(base, xct_disp_of(nth(2, args)), None, None)
            orel = (xct_orel_w(raw, w) if (w > 0) else None)
            s, _fx = xct_rg_read_loop(c1, xct_base_ids(base), orel, None, True)
            return xct_def_dsts(c1, dsts, xct_mk(s, 0, 0, None, None, None, None))

# Level A transfer for `v.store ((type V) base off val)`: checks base & offset public, joins val taint using exact width.
def xct_eval_vstore(c: XaiCfgMap, args: list[Any]) -> XaiCfgMap:
    if (xav_list_len(args) < 4):
        return xct_viol(c, (xct_where(c) + ": malformed v.store arity (fail closed)"))
    else:
        base = xct_opnd(c, nth(1, args))
        off = xct_opnd(c, nth(2, args))
        val = xct_opnd(c, nth(3, args))
        w = xct_vtype_bytes(nth(0, args))
        if (not al_truthy(xct_all_p([base, off, val]))):
            return c
        else:
            c1 = xct_addr_check(c, "v.store", base, xct_const(0), off)
            raw = xct_objrel(base, xct_disp_of(nth(2, args)), None, None)
            orel = (xct_orel_w(raw, w) if (w > 0) else None)
            return xct_rg_write_loop(c1, xct_base_ids(base), orel, xct_store_taint(c1, val), None)

# Exact public-only summary for OS capability probes (`getenv`, `getauxval`) in `--ct-rt` mode only:
# rejects any secret, stack, or unattributed pointer passed to `getenv`, and fails closed on every other symbol.
def xct_rt_ext_probe_apply(c: XaiCfgMap, name: str, args: list[Any], where: str):
    if (not al_truthy(c.get("rt-mode"))):
        return (xct_viol(c, (where + ": external C call " + name + " forbidden outside --ct-rt (fail closed)")), xct_top(), None)
    elif al_equal(name, "getenv"):
        a0 = xct_arg(args, 0)
        c1 = xct_need_pub(c, a0, "name pointer passed to getenv", where)
        c2 = (xct_viol(c1, (where + ": stack pointer passed to getenv (fail closed)")) if (not (xct_so(a0) is None)) else (xct_viol(c1, (where + ": unattributed pointer passed to getenv (fail closed)")) if (not al_truthy(xct_zc_attr_ptr_p(a0))) else (xct_viol(c1, (where + ": secret string content passed to getenv (fail closed)")) if al_truthy(xct_reach_secret_p(c1, a0)) else c1)))
        return (c2, xct_ptr_av("const", "obj"), True)
    elif al_equal(name, "getauxval"):
        a0 = xct_arg(args, 0)
        c1 = xct_need_pub(c, a0, "type passed to getauxval", where)
        c2 = (
            xct_viol(c1, (where + ": secret input passed to getauxval (fail closed)"))
            if al_truthy(xct_reach_secret_p(c1, a0))
            else c1
        )
        return (c2, xct_pub(), True)
    else:
        return (xct_viol(c, (where + ": unaudited external C call " + name + " (fail closed)")), xct_top(), None)

# Level A transfer for `call.ext.raw ((sym NAME) (i nfixed) args...)` in `--ct-rt` mode.
def xct_eval_ext_raw(c: XaiCfgMap, dsts: list[Any], args: list[Any]) -> XaiCfgMap:
    name = xct_sym_name(head(args))
    avs = xct_opnds(c, tail(tail(args)))
    where = xct_where(c)
    if (not al_truthy(xct_all_p(avs))):
        return c
    elif (name is None):
        return xct_viol(c, (where + ": indirect call.ext.raw (fail closed)"))
    else:
        c2, r, _h = xct_rt_ext_probe_apply(c, name, avs, where)
        return xct_def_dsts(c2, dsts, r)

# True when every region in `rs` is attributed (not nil, not `"unk"`, not `"tcb"`).
# local
def xct_zc_attr_ptr_p(v) -> bool:
    rs = xct_rs(v)
    return (
        xav_list_all_p(
            (lambda id: (al_bool((not al_equal(id, "unk"))) and al_bool((not al_equal(id, "tcb"))))),
            map_keys(rs)
        )
        if (not (rs is None))
        else None
    )

# Read exact aligned 8-byte `ctx` slot `off` from `ids`, verifying it exists in `fld` and is public: `(values c av ok)`.
# local
def xct_zc_ctx_word(c: XaiCfgMap, ids: XaiStrList, off: int, name: str, where: str):
    fv = xct_fld_load(c, ids, off, 8)
    if (fv is None):
        return (xct_viol(
            c,
            (where + ": unverified or missing ctx[" + str(off) + "] word passed to " + name + " (fail closed)")
        ), xct_top(), None)
    elif al_truthy(xct_s(fv)):
        return (xct_viol(
            c,
            (where + ": secret ctx[" + str(off) + "] metadata word passed to " + name + " (fail closed)")
        ), fv, None)
    else:
        return (c, fv, True)

# Verify all `offs` in `ctx` are present and public, returning `(values c words-map ok)`.
# local
def xct_zc_ctx_check(c: XaiCfgMap, ids: XaiStrList, offs: list[Any], name: str, where: str, wm: XctAmap, ok: bool):
    if (offs is None):
        return (c, wm, ok)
    else:
        c1, v, wok = xct_zc_ctx_word(c, ids, head(offs), name, where)
        return xct_zc_ctx_check(c1, ids, tail(offs), name, where, map_put(wm, head(offs), v), (wok if al_truthy(ok) else None))

# True when `fn` is one of the 5 audited `--ct-rt` HW AEAD open wrappers whose HW leaf already discharged the
# single `--ct-leaf`-audited MAC verdict branch.
# local
def xct_zc_hw_open_owner_p(fn: str) -> bool:
    return (
        al_equal(fn, "rt_zc_aes_gcm_open_k") or
        (
            al_equal(fn, "rt_zc_aes128_gcm_open_ctx") or
            (
                al_equal(fn, "rt_zc_aes256_gcm_open_ctx") or
                (al_equal(fn, "rt_zc_cc_aead_hw") or al_equal(fn, "rt_zc_chacha20_poly1305_open_ctx"))
            )
        )
    )

# Fail-closed `l.alloca` size check for a buffer pointer `pv` accessed for up to `nbytes` bytes: returns error suffix or nil.
# local
def xct_zc_buf_alloca_err(c: XaiCfgMap, pv, nbytes, role: str, name: str) -> str | None:
    alsz = c.get("alsz")
    if ((alsz is None) or (xct_rs(pv) is None)):
        return None
    else:
        po = xct_po(pv)
        lo = xct_po_lb(po)
        hi = xct_po_ub(po)
        return xav_list_fold(
            (lambda acc, id: (
                acc
                if (not (acc is None))
                else (
                    lambda sz:
                        (None if (not numberp(sz)) else ((role + " buffer into l.alloca region " + id + " (size " + str(sz) + ") not proven in-bounds in " + name + " (fail closed)") if ((not numberp(lo)) or
                            (not numberp(hi)) or
                            (lo < 0) or
                            (not numberp(nbytes)) or
                            (nbytes < 0) or
                            (al_wrap((hi + nbytes)) > sz)) else None))
                )(alsz.get(id))
            )),
            None,
            map_keys(xct_rs(pv))
        )

# Exact CT summary for the `--ct-leaf`-audited GCM HW leaves (`rt_aead_aes128_gcm_hw`, `rt_aead_aes256_gcm_hw`) and
# ChaCha20-Poly1305 HW leaves (`rt_aead_chacha20_avx2`, `rt_aead_chacha20_avx512`) in `--ct-rt` mode only.
# Requires `ctx` public, attributed, at `po = 0`, every metadata word exact & public, `isdec` known 0 or 1, exact
# fast-path zero aux slots, attributed and `alloca`-bounded `outp`/`tagp`/`ctx`, joins input taints into `outp`
# (and `tagp` on seal), returns public 1 on seal, and returns secret `{0, 1}` on open unless explicitly declassified
# or inside an audited `--ct-rt` HW open wrapper.
def xct_rt_zc_aead_hw(c: XaiCfgMap, gcm_p: bool, name: str, args: list[Any], where: str):
    ctx = xct_arg(args, 0)
    c1 = xct_need_pub(c, ctx, ("ctx pointer passed to " + name), where)
    ctx_ok = (xct_zc_attr_ptr_p(ctx) if al_equal(xct_po(ctx), 0) else None)
    ctx_sz = (112 if al_truthy(gcm_p) else 88)
    ctx_ae = (xct_zc_buf_alloca_err(c1, ctx, ctx_sz, "ctx", name) if al_truthy(ctx_ok) else None)
    c2 = (xct_viol(c1, (where + ": unattributed or misaligned ctx passed to " + name + " (fail closed)")) if (not al_truthy(ctx_ok)) else (xct_viol(c1, (where + ": " + ctx_ae)) if (not (ctx_ae is None)) else c1))
    offs = (
        [0, 8, 16, 24, 32, 40, 48, 56, 64, 72, 80, 88, 96, 104]
        if al_truthy(gcm_p)
        else [0, 8, 16, 24, 32, 40, 48, 56, 64, 72, 80]
    )
    if ((not al_truthy(ctx_ok)) or (not (ctx_ae is None))):
        return (c2, xct_sec())
    else:
        c3, wm, ok = xct_zc_ctx_check(c2, xct_base_ids(ctx), offs, name, where, {}, True)
        if (not al_truthy(ok)):
            return (c3, xct_sec())
        else:
            kp = wm.get(0)
            np = wm.get(8)
            ap = wm.get(16)
            inp = wm.get(32)
            ilen = wm.get(40)
            outp = wm.get(48)
            tagp = wm.get(56)
            isdec = wm.get(64)
            dec_known = (
                (al_bool(al_num_eq(xct_ko(isdec), 0)) or al_bool(al_num_eq(xct_ko(isdec), 1)))
                if al_truthy(xct_known_p(isdec))
                else None
            )
            fast_ok = (
                (
                    (
                        (
                            (
                                (al_bool(al_num_eq(xct_ko(wm.get(104)), 0)) if al_truthy(xct_known_p(wm.get(104))) else None)
                                if al_num_eq(xct_ko(wm.get(96)), 0)
                                else None
                            )
                            if al_truthy(xct_known_p(wm.get(96)))
                            else None
                        )
                        if al_num_eq(xct_ko(wm.get(88)), 0)
                        else None
                    )
                    if al_truthy(xct_known_p(wm.get(88)))
                    else None
                )
                if al_truthy(gcm_p)
                else (al_bool(al_num_eq(xct_ko(wm.get(72)), 0)) if al_truthy(xct_known_p(wm.get(72))) else None)
            )
            c4a = (
                c3
                if al_truthy(dec_known)
                else xct_viol(
                    c3,
                    (where + ": non-constant or out-of-range isdec in ctx passed to " + name + " (fail closed)")
                )
            )
            c4 = (
                c4a
                if al_truthy(fast_ok)
                else xct_viol(
                    c4a,
                    (where + ": non-zero auxiliary ctx slot outside exact ZC fast path in " + name + " (fail closed)")
                )
            )
            dst_ok = (xct_zc_attr_ptr_p(tagp) if al_truthy(xct_zc_attr_ptr_p(outp)) else None)
            out_ae = xct_zc_buf_alloca_err(c4, outp, (xct_ko(ilen) if al_truthy(xct_known_p(ilen)) else None), "out", name)
            tag_ae = xct_zc_buf_alloca_err(c4, tagp, 16, "tag", name)
            c5 = (xct_viol(c4, (where + ": unattributed out/tag pointer in ctx passed to " + name + " (fail closed)")) if (not al_truthy(dst_ok)) else (xct_viol(c4, (where + ": " + out_ae)) if (not (out_ae is None)) else (xct_viol(c4, (where + ": " + tag_ae)) if (not (tag_ae is None)) else c4)))
            in_ids = append(
                xct_base_ids(kp),
                append(xct_base_ids(np), append(xct_base_ids(ap), append(xct_base_ids(inp), xct_base_ids(tagp))))
            )
            cs, _cfx = xct_rg_read_loop(c5, in_ids, None, None, True)
            c6 = xct_rg_write_loop(c5, xct_base_ids(outp), None, cs, None)
            open_only = (al_bool(al_num_eq(xct_ko(isdec), 1)) if al_truthy(dec_known) else None)
            c7 = (c6 if al_truthy(open_only) else xct_rg_write_loop(c6, xct_base_ids(tagp), None, cs, None))
            fn = c.get("fn")
            pub_open = (
                al_or(
                    xct_declass_p(c, fn),
                    lambda: (xct_zc_hw_open_owner_p(fn) if al_truthy(c.get("rt-mode")) else None)
                )
                if al_truthy(open_only)
                else None
            )
            ret = (xct_const(1) if (al_truthy(dec_known) and al_num_eq(xct_ko(isdec), 0)) else (xct_mk(None, 65534, 0, True, True, None, None) if al_truthy(pub_open) else xct_mk(True, 65534, 0, True, True, None, None)))
            return (c7, ret)

# Exact CT summary for `--ct-leaf`-audited void leaf `rt_sha256_blocks_shani(st, blk, nblks)` (`--ct-rt` only):
# requires all 3 args public, `st` attributed and `alloca`-bounded; joins `st` + `blk` taints into `st`.
# Returns `(xct-sec)` because the void leaf leaves `rax`/`x0` unmodified (preventing laundering and branch pruning).
def xct_rt_zc_shani(c: XaiCfgMap, name: str, args: list[Any], where: str):
    st = xct_arg(args, 0)
    blk = xct_arg(args, 1)
    nblks = xct_arg(args, 2)
    c1 = xct_need_pub(
        xct_need_pub(
            xct_need_pub(c, st, ("state pointer passed to " + name), where),
            blk,
            ("block pointer passed to " + name),
            where
        ),
        nblks,
        ("block count passed to " + name),
        where
    )
    st_ok = xct_zc_attr_ptr_p(st)
    st_ae = (xct_zc_buf_alloca_err(c1, st, 32, "state", name) if al_truthy(st_ok) else None)
    blk_ae = xct_zc_buf_alloca_err(c1, blk, (al_wrap((xct_ko(nblks) * 64)) if al_truthy(xct_known_p(nblks)) else None), "block", name)
    c2 = (xct_viol(c1, (where + ": unattributed state pointer passed to " + name + " (fail closed)")) if (not al_truthy(st_ok)) else (xct_viol(c1, (where + ": " + st_ae)) if (not (st_ae is None)) else (xct_viol(c1, (where + ": " + blk_ae)) if (not (blk_ae is None)) else c1)))
    cs, _cfx = xct_rg_read_loop(c2, append(xct_base_ids(st), xct_base_ids(blk)), None, None, True)
    return (xct_rg_write_loop(c2, xct_base_ids(st), None, cs, None), xct_sec())

# Conservatively record an arbitrary raw-pointer secret write from `rt_ffi_zc_*`: kills every field-tracked
# slot and taints every non-TCB heap/global/borrowed-buffer region in `c["store"]` without poisoning `TCB[504]`
# stack guards or `TCB[512..]` extra-argument spill words.
# local
def xct_zc_ffi_taint_mem(c: XaiCfgMap) -> XaiCfgMap:
    c1 = xav_list_fold((lambda acc, id: xct_fld_kill(acc, id)), c, map_keys(c.get("fld")))
    return xav_list_fold(
        (lambda acc, id: (
            acc
            if al_equal(id, "tcb")
            else xct_rg_put(xct_mark_dhdr(acc, id), id, True, True, None, "obj")
        )),
        c1,
        map_keys(c1.get("store"))
    )

# Exact CT summary for the 8 boxed `!ffi` zero-copy crypto builtins (`rt_ffi_zc_*`):
# requires all 4 / 6 / 12 boxed `(ptr, len)` arguments public (never secret pointers or secret lengths), conservatively
# applies an unattributed secret memory write over all non-TCB heap/global/buffer regions (killing all `fld` slots),
# and returns a secret fixnum on `*_open` unless explicitly `--ct-declassify`'d.
def xct_rt_zc_ffi(c: XaiCfgMap, name: str, args: list[Any], where: str):
    n = (4 if al_equal(name, "rt_ffi_zc_sha256") else (6 if al_equal(name, "rt_ffi_zc_hmac_sha256") else 12))
    c1 = (
        xct_viol(c, (where + ": missing arguments to " + name + " (fail closed)"))
        if (xav_list_len(args) < n)
        else xct_rt_zc_ffi_chk(c, args, 0, n, name, where)
    )
    c2 = xct_zc_ffi_taint_mem(c1)
    open_p = xav_str_ends_with_p(name, "_open")
    sec_ret = (al_bool((not al_truthy(xct_declass_p(c, c.get("fn"))))) if al_truthy(open_p) else None)
    return (c2, xct_fixnum_av(sec_ret))

# Check that boxed arguments `i..n-1` of `rt_ffi_zc_*` are public values carrying no secret pointer targets.
# local
def xct_rt_zc_ffi_chk(c: XaiCfgMap, args: list[Any], i: int, n: int, name: str, where: str) -> XaiCfgMap:
    if (i >= n):
        return c
    else:
        v = xct_arg(args, i)
        c1 = xct_need_pub(c, v, ("argument #" + str(i) + " passed to " + name), where)
        c2 = (
            xct_viol(
                c1,
                (where + ": argument #" + str(i) + " reaching secret heap data passed to " + name + " (fail closed)")
            )
            if ((not (xct_rs(v) is None)) and al_truthy(xct_reach_secret_p(c1, v)))
            else c1
        )
        return xct_rt_zc_ffi_chk(c2, args, al_wrap((i + 1)), n, name, where)

# Number of extra arguments spilled to TCB `[512 + 8*k]` for a runtime helper on `arch` ("x64": >6, "a64": >8).
def xcb_rt_extra_arg_n(name: str, arch: str) -> int:
    kind = xct_rt_kind(name)
    nreg = xcb_nreg(arch)
    if al_equal(kind, "sslot-quic-seal"):
        if (nreg < 8):
            return al_wrap((8 - nreg))
        else:
            return 0
    elif (al_equal(kind, "argon2-fill") or
        al_equal(kind, "sslot-seal-into") or
        al_equal(kind, "sslot-open-into") or
        al_equal(kind, "sslot-quic-open")):
        if (nreg < 7):
            return al_wrap((7 - nreg))
        else:
            return 0
    elif al_equal(kind, "zc-ffi-aead"):
        return al_wrap((12 - nreg))
    else:
        return 0

# Load `k` extra arguments from TCB `[512 + 8*i]` (`i = 0..k-1`), appending them onto `acc`: `(values c args)`.
def xcb_rt_load_extra(c: XaiCfgMap, st, i: int, k: int, where: str, acc: list[Any]):
    if (i >= k):
        return (c, xav_append_fast(acc, None))
    else:
        c1, v = xcb_tc_path_load(c, st, al_wrap((512 + al_wrap((8 * i)))), where)
        return xcb_rt_load_extra(c1, st, al_wrap((i + 1)), k, where, xav_append_fast(acc, [v]))

# Scan AIR-L function form `f` for all `(l.alloca (i N))` sizes (16-byte aligned), in block/instruction order.
# local
def xcb_scan_alloca_blks(bs, acc) -> list[Any]:
    if (bs is None):
        return reverse(acc)
    else:
        b = head(bs)
        if (pairp(b) and al_equal(xav_air_id(head(b)), "block") and (xav_list_len(b) >= 4)):
            return xcb_scan_alloca_blks(tail(bs), xcb_scan_alloca_insts(tail(tail(tail(b))), acc))
        else:
            return xcb_scan_alloca_blks(tail(bs), acc)

# Scan one block's forms for `l.alloca (i N)` instructions, consing 16-byte aligned sizes onto `acc`.
# local
def xcb_scan_alloca_insts(forms, acc) -> list[Any]:
    if (not pairp(forms)):
        return acc
    else:
        ok, p, _err = xav_air_parse_inst(head(forms))
        if (al_truthy(ok) and al_equal(nth(1, p), "l.alloca") and pairp(nth(2, p))):
            n = xct_imm(head(nth(2, p)))
            if ((not (n is None)) and (n > 0)):
                return xcb_scan_alloca_insts(tail(forms), cons((al_wrap((n + 15)) & -16), acc))
            else:
                return xcb_scan_alloca_insts(tail(forms), acc)
        else:
            return xcb_scan_alloca_insts(tail(forms), acc)

# Scan AIR-L blocks for the maximum call argument count (to compute exact Tier-2 outgoing stack area `t2-out`).
# local
def xcb_scan_max_call_blks(bs, mx: int) -> int:
    if (bs is None):
        return mx
    else:
        b = head(bs)
        if (pairp(b) and al_equal(xav_air_id(head(b)), "block") and (xav_list_len(b) >= 4)):
            return xcb_scan_max_call_blks(tail(bs), xcb_scan_max_call_insts(tail(tail(tail(b))), mx))
        else:
            return xcb_scan_max_call_blks(tail(bs), mx)

# Scan one AIR-L block's instructions for maximum call argument count.
# local
def xcb_scan_max_call_insts(forms, mx: int) -> int:
    if (not pairp(forms)):
        return mx
    else:
        ok, p, _err = xav_air_parse_inst(head(forms))
        op = (nth(1, p) if al_truthy(ok) else "")
        na = (al_wrap((xav_list_len(nth(2, p)) - 1)) if (al_equal(op, "call") or
            al_equal(op, "call.rt") or
            al_equal(op, "call.dir") or
            al_equal(op, "call.ind") or
            al_equal(op, "tailcall") or
            al_equal(op, "tailcall.dir")) else 0)
        return xcb_scan_max_call_insts(tail(forms), (na if (na > mx) else mx))

# Verify the MIR function prologue's actual stack-pointer reservation below `fp`, returning exact byte size or -1.
# local
def xcb_prol_frame_sz(iv, a64_p: bool) -> int:
    n = al_len(iv)
    if al_truthy(a64_p):
        if ((n >= 3) and
            pairp(al_at(iv, 1)) and
            al_eq(head(al_at(iv, 1)), sym("stp-pre")) and
            al_equal(nth(1, al_at(iv, 1)), 29) and
            al_equal(nth(2, al_at(iv, 1)), 30) and
            pairp(al_at(iv, 2)) and
            al_eq(head(al_at(iv, 2)), sym("mov-rr")) and
            al_equal(nth(1, al_at(iv, 2)), 29) and
            al_equal(nth(2, al_at(iv, 2)), 31)):
            return xcb_prol_a64_loop(iv, 3, n, 0)
        else:
            return -1
    elif ((n >= 3) and
        pairp(al_at(iv, 1)) and
        al_equal(nth(0, al_at(iv, 1)), 18) and
        al_equal(nth(1, al_at(iv, 1)), 5) and
        pairp(al_at(iv, 2)) and
        al_equal(nth(0, al_at(iv, 2)), 1) and
        al_equal(nth(1, al_at(iv, 2)), 5) and
        al_equal(nth(2, al_at(iv, 2)), 4)):
        return xcb_prol_x64_loop(iv, 3, n, 0)
    else:
        return -1

# Accumulate x86-64 prologue `push imm` (`op 20`) / `sub rsp, k` (`op 12`) reservation after `mov rbp, rsp`.
# local
def xcb_prol_x64_loop(iv, i: int, n: int, acc: int) -> int:
    if ((i >= n) or (i > 8)):
        return acc
    else:
        ins = al_at(iv, i)
        if (pairp(ins) and al_equal(nth(0, ins), 20) and al_num_eq(xav_list_len(ins), 2)):
            return xcb_prol_x64_loop(iv, al_wrap((i + 1)), n, al_wrap((acc + 8)))
        elif (pairp(ins) and
            al_equal(nth(0, ins), 12) and
            al_num_eq(xav_list_len(ins), 3) and
            al_equal(nth(1, ins), 4) and
            numberp(nth(2, ins)) and
            (nth(2, ins) >= 0)):
            return xcb_prol_x64_loop(iv, al_wrap((i + 1)), n, al_wrap((acc + nth(2, ins))))
        else:
            return acc

# Accumulate AArch64 prologue `sub-i`/`sub-i12 sp, sp, k` reservation after `mov x29, sp`.
# local
def xcb_prol_a64_loop(iv, i: int, n: int, acc: int) -> int:
    if ((i >= n) or (i > 8)):
        return acc
    else:
        ins = al_at(iv, i)
        if (pairp(ins) and
            al_eq(head(ins), sym("sub-i")) and
            al_num_eq(xav_list_len(ins), 4) and
            al_equal(nth(1, ins), 31) and
            al_equal(nth(2, ins), 31) and
            numberp(nth(3, ins)) and
            (nth(3, ins) >= 0)):
            return xcb_prol_a64_loop(iv, al_wrap((i + 1)), n, al_wrap((acc + nth(3, ins))))
        elif (pairp(ins) and
            al_eq(head(ins), sym("sub-i12")) and
            al_num_eq(xav_list_len(ins), 4) and
            al_equal(nth(1, ins), 31) and
            al_equal(nth(2, ins), 31) and
            numberp(nth(3, ins)) and
            (nth(3, ins) >= 0)):
            return xcb_prol_a64_loop(iv, al_wrap((i + 1)), n, al_wrap((acc + al_wrap((nth(3, ins) * 4096)))))
        else:
            return acc

# Build per-function `l.alloca` map `entry_sp_off -> size` and `altop` boundary for `--ct-rt` MIR function `lbl`:
# verifies the MIR prologue's actual stack reservation equals `tot` and accounts for Tier-2 outgoing stack args.
# Returns `(values almap altop)` (both nil on mismatch, when `rt-mode` is off, or when the function has no `l.alloca`).
def xcb_build_alloca_map(c: XaiCfgMap, lbl: str, tot: int, iv):
    if (not al_truthy(c.get("rt-mode"))):
        return (None, None)
    else:
        fname = al_map_get_or(c.get("mnames"), lbl, lbl)
        afn = c.get("afns").get(fname)
        sizes = (
            xcb_scan_alloca_blks(tail(tail(tail(afn))), None)
            if (pairp(afn) and (xav_list_len(afn) >= 4))
            else None
        )
        if (sizes is None):
            return (None, None)
        else:
            a64_p = al_equal(c.get("arch"), "a64")
            prol = xcb_prol_frame_sz(iv, a64_p)
            if ((tot <= 0) or (not al_num_eq(prol, tot))):
                return (None, None)
            else:
                fp_off = (-16 if al_truthy(a64_p) else -8)
                nreg = (8 if al_truthy(a64_p) else 6)
                mxa = xcb_scan_max_call_blks(tail(tail(tail(afn))), 0)
                extra = (al_wrap((mxa - nreg)) if (mxa > nreg) else 0)
                t2_out = ((al_wrap((al_wrap((extra * 8)) + 15)) & -16) if (extra > 0) else 0)
                base = al_wrap((fp_off - al_wrap((tot - t2_out))))
                if (t2_out > tot):
                    return (None, None)
                else:
                    return xcb_build_alloca_loop(sizes, base, fp_off, {})

# Accumulate `(lo -> size)` entries from `cur` upward; fails closed (`nil`) if allocas would exceed `fp-off`.
# local
def xcb_build_alloca_loop(sizes: list[Any], cur: int, fp_off: int, m: XctAmap):
    if (sizes is None):
        if (cur <= fp_off):
            return (m, cur)
        else:
            return (None, None)
    else:
        sz = head(sizes)
        return xcb_build_alloca_loop(tail(sizes), al_wrap((cur + sz)), fp_off, map_put(m, cur, sz))

# Check whether computing `so + disp` into a non-SP register in `--ct-rt` mode materializes an exact `l.alloca`
# buffer base from `c["almap"]`: returns `(values c av)` when matched, else `(values c nil)`.
def xcb_try_alloca_mat(c: XaiCfgMap, base, disp: int):
    almap = c.get("almap")
    so = xct_so(base)
    if ((almap is None) or (so is None)):
        return (c, None)
    else:
        eff = xcb_fx_add(so, disp)
        sz = (None if (eff is None) else almap.get(eff))
        if (sz is None):
            return (c, None)
        else:
            id = ("al:" + c.get("fn") + "@" + str(eff))
            c1 = xct_fld_init(xct_rg_put(c, id, True, True, None, "obj"), id, {})
            c2 = map_put(c1, "alsz", map_put(al_map_get_or(c1, "alsz", {}), id, sz))
            return (c2, xct_with_po(xct_mk(None, 0, 0, None, None, map_put({}, id, True), None), 0))

# Sound bounds check on an access `[ab + disp (+ ix*sc)]` of width `w` when `ids` includes any `al:...` region.
# Evaluates raw `raw-orel` (before `xct-orel-w`) and indexed offsets: returns `(values oerr widen-p)` where `oerr`
# flags a provably out-of-bounds constant access and `widen-p` flags an unproved dynamic/indexed access that must
# conservatively widen across all `al:...` regions and active stack slots.
def xcb_alloca_access_check(c: XaiCfgMap, ids: XaiStrList, ab, ix: int, ixv, sc: int, disp: int, raw_orel, w: int):
    alsz = c.get("alsz")
    if ((alsz is None) or (not al_truthy(xav_list_any_p((lambda id: al_bool((id in alsz))), ids)))):
        return (None, None)
    else:
        po = xct_po(ab)
        exact_off = (raw_orel if ((ix < 0) and numberp(raw_orel)) else ((
            lambda k:
                (
                    lambda p1:
                        (None if ((p1 is None) or (k < 0) or (k > 67108864)) else xcb_fx_add(p1, al_wrap((k * sc))))
                )(xcb_fx_add(po, disp))
        )(xct_ko(ixv)) if ((ix >= 0) and numberp(po) and (not (ixv is None)) and al_truthy(xct_known_p(ixv))) else None))
        bnd_hi = (None if (not (exact_off is None)) else (xcb_fx_add(tail(raw_orel), w) if ((ix < 0) and pairp(raw_orel) and numberp(tail(raw_orel)) and (head(raw_orel) >= 0)) else ((
            lambda lo1, hi1:
                (
                    xcb_fx_add(hi1, al_wrap((al_wrap((xct_max_of(ixv) * sc)) + w)))
                    if ((not (lo1 is None)) and (lo1 >= 0) and (not (hi1 is None)))
                    else None
                )
        )(xcb_fx_add(xct_po_lb(po), disp), xcb_fx_add(xct_po_ub(po), disp)) if ((ix >= 0) and
            numberp(xct_po_lb(po)) and
            numberp(xct_po_ub(po)) and
            (not (ixv is None)) and
            al_truthy(xct_nn(ixv)) and
            numberp(xct_max_of(ixv)) and
            (xct_max_of(ixv) <= 67108864)) else None)))
        return xcb_alloca_chk_ids(alsz, ids, exact_off, bnd_hi, w, None, None)

# Fold helper for `xcb-alloca-access-check` over `ids`: `(values oerr widen-p)`.
# local
def xcb_alloca_chk_ids(alsz, ids: XaiStrList, exact_off, bnd_hi, w: int, oerr, widen: bool):
    if (ids is None):
        return (oerr, widen)
    else:
        id = head(ids)
        sz = alsz.get(id)
        if (not numberp(sz)):
            return xcb_alloca_chk_ids(alsz, tail(ids), exact_off, bnd_hi, w, oerr, widen)
        elif numberp(exact_off):
            if ((exact_off < 0) or (al_wrap((exact_off + w)) > sz)):
                return (("out-of-bounds access [" + str(exact_off) + ".." + str(al_wrap((exact_off + w))) + ") on l.alloca region " + id + " (size " + str(sz) + ") (fail closed)"), True)
            else:
                return xcb_alloca_chk_ids(alsz, tail(ids), exact_off, bnd_hi, w, oerr, widen)
        elif (numberp(bnd_hi) and (bnd_hi <= sz)):
            return xcb_alloca_chk_ids(alsz, tail(ids), exact_off, bnd_hi, w, oerr, widen)
        else:
            return xcb_alloca_chk_ids(alsz, tail(ids), exact_off, bnd_hi, w, oerr, True)

# Return all `al:...` region ids in `c["alsz"]` appended onto `ids` (for conservative dynamic-offset widening).
def xcb_alloca_all_ids(c: XaiCfgMap, ids: XaiStrList) -> XaiStrList:
    alsz = c.get("alsz")
    if (alsz is None):
        return ids
    else:
        return append(map_keys(alsz), ids)

# True when any tracked active stack slot in `st` holds a secret value (used when widening an unproved dynamic `al:` load).
def xcb_any_stack_sec_p(st) -> bool:
    return xav_list_any_p((lambda a: xct_s((al_at(st, 2)).get(a))), map_keys(al_at(st, 2)))

# Fail-closed disjointness check on a direct stack access `[off, off + w)` in a function with `l.alloca` buffers.
def xcb_alloca_spill_err(c: XaiCfgMap, off: int, w: int) -> str | None:
    altop = c.get("altop")
    if (numberp(altop) and (off < altop)):
        return ("direct stack spill [" + str(off) + ".." + str(al_wrap((off + w))) + ") overlaps l.alloca area below " + str(altop) + " (fail closed)")
    else:
        return None

# Level B x86-64 MIR transfer for opcodes 54 (`rep movsb`), 55 (`rep movsq`), and 73 (`lock xchg [b+disp], r`).
def xcb_step_zc_ops(c: XaiCfgMap, st, ins, idx: int):
    op = nth(0, ins)
    al = xav_list_len(ins)
    if (al_num_eq(op, 54) or al_num_eq(op, 55)):
        if (not al_num_eq(al, 1)):
            return (xct_viol(c, (xcb_where(c, idx) + ": malformed rep movs arity (fail closed)")), st, 3, None)
        else:
            dv = xcb_reg(st, 7)
            sv = xcb_reg(st, 6)
            cv = xcb_reg(st, 1)
            step = (8 if al_num_eq(op, 55) else 1)
            nbytes = (al_wrap((xct_ko(cv) * step)) if al_truthy(xct_known_p(cv)) else (al_wrap((xct_max_of(cv) * step)) if (al_truthy(xct_nn(cv)) and numberp(xct_max_of(cv)) and (xct_max_of(cv) <= 67108864)) else None))
            where = xcb_where(c, idx)
            c1 = xct_need_pub(
                xct_need_pub(
                    xct_need_pub(c, dv, "destination pointer in rep movs", where),
                    sv,
                    "source pointer in rep movs",
                    where
                ),
                cv,
                "count in rep movs",
                where
            )
            tc_hit = al_or(xca_tc_p(dv), lambda: xca_tc_p(sv))
            d_ae = xct_zc_buf_alloca_err(c1, dv, nbytes, "destination", "rep movs")
            s_ae = xct_zc_buf_alloca_err(c1, sv, nbytes, "source", "rep movs")
            c2 = (xct_viol(c1, (where + ": rep movs through TCB pointer (fail closed)")) if al_truthy(tc_hit) else (xct_viol(c1, (where + ": rep movs into unpartitioned stack frame (fail closed)")) if (not (xct_so(dv) is None)) else (xct_viol(c1, (where + ": rep movs from unpartitioned stack frame (fail closed)")) if (not (xct_so(sv) is None)) else (xct_viol(c1, (where + ": " + d_ae)) if (not (d_ae is None)) else (xct_viol(c1, (where + ": " + s_ae)) if (not (s_ae is None)) else c1)))))
            rs0, _rfx = xct_rg_read_loop(
    c2,
    (xct_base_ids(sv) if (s_ae is None) else xcb_alloca_all_ids(c2, xct_base_ids(sv))),
    None,
    None,
    True
)
            rs = (rs0 if al_truthy(rs0) else (xcb_any_stack_sec_p(st) if (not (s_ae is None)) else None))
            dids0 = xct_base_ids(dv)
            unk_d = (
                tc_hit
                if al_truthy(tc_hit)
                else (True if (not (d_ae is None)) else xav_list_any_p((lambda id: al_equal(id, "unk")), dids0))
            )
            dids = (cons("unk", xcb_alloca_all_ids(c2, dids0)) if (not (d_ae is None)) else (cons("unk", dids0) if al_truthy(tc_hit) else dids0))
            c3 = xct_rg_write_loop(c2, dids, None, rs, None)
            ndv = xct_mk(xct_s(dv), 0, 0, None, None, xct_mem_rs(dv), None)
            nsv = xct_mk(xct_s(sv), 0, 0, None, None, xct_mem_rs(sv), None)
            st1 = xcb_set(xcb_set(xcb_set(st, 1, xct_const(0)), 7, ndv), 6, nsv)
            if al_truthy(unk_d):
                c4, st4 = xcb_unk_store(c3, st1, xct_mk(rs, 0, 0, None, None, xct_unk_rs(), None))
                return (c4, st4, 0, None)
            else:
                return (c3, st1, 0, None)
    elif al_num_eq(op, 73):
        if (not (al_num_eq(al, 4) and
            al_truthy(xav_reg_ok_p(nth(1, ins))) and
            al_truthy(xav_i32_ok_p(nth(2, ins))) and
            al_truthy(xav_reg_ok_p(nth(3, ins))))):
            return (xct_viol(c, (xcb_where(c, idx) + ": invalid operand in lock xchg (fail closed)")), st, 3, None)
        else:
            b = nth(1, ins)
            disp = nth(2, ins)
            r = nth(3, ins)
            c1, old = xcb_load(c, st, b, -1, disp, 8, None, idx)
            c2, st2 = xcb_store(c1, st, b, -1, disp, 8, xcb_reg(st, r), idx)
            return (c2, xcb_set_vn(st2, r, old, xcb_fresh(idx)), 0, None)
    else:
        return (xct_viol(c, (xcb_where(c, idx) + ": unmodeled MIR opcode " + str(op) + " (fail closed)")), st, 3, None)

# Level B external C probe call (`getenv`, `getauxval`) in `--ct-rt` mode only (x86-64 / AArch64): `(values c st-or-nil)`.
def xcb_rt_ext_call(c: XaiCfgMap, st, name: str, idx: int, a64_p: bool):
    where = xcb_where(c, idx)
    args = (xca_arg_avs(st) if al_truthy(a64_p) else xcb_arg_avs(st))
    c2, r, handled = xct_rt_ext_probe_apply(c, name, args, where)
    if (not al_truthy(handled)):
        return (c2, None)
    elif al_truthy(a64_p):
        return (c2, xcb_drop_sv(
            xcb_kill_below_sp(
                xcb_drop_tc_words(xcb_set_flags(xcb_set(xcb_set(xca_clobber(st, 0), 0, r), 30, xct_pub()), True, None)),
                xca_sp(st)
            )
        ))
    else:
        st2 = xcb_clobber(xcb_clobber(xcb_drop_tc_words(st), 4039, 0, 0), 65535, 16, 0)
        return (c2, xcb_drop_sv(xcb_kill_below_sp(xcb_set_flags(xcb_set(st2, 0, r), True, None), xcb_sp(st2))))

