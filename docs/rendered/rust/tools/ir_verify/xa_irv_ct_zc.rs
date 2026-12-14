// [Alien pure view (rust) | 38 fns, 0 structs | 0 effectful]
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
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Build a field-tracked raw C-ABI struct/array region at byte offsets 0, 8, 16, ... (untagged pointer, po = 0).
/// Undeclared offsets read as secret fail-closed (`ms = t, cs = t`). Returns `(values c ptr-av)`.
pub fn xct_entry_c_struct(c: XaiCfgMap, fs: Vec<Val>, id: String) -> Val {
    let (c2, m) = xct_entry_c_fields(c, fs, id, 0, 0, HashMap::new());
    (xct_fld_init(map_put(xct_rg_put(c2, id, true, true, None, "obj"), "sspec", true), id, m), xct_with_po(xct_mk(None, 0, 0, None, None, map_put(HashMap::new(), id, true), None), 0))
}

/// Populate field-map slots at 8-byte offsets `off` for raw C struct fields `fs`: `(values c slots)`.
// local
fn xct_entry_c_fields(c: XaiCfgMap, fs: Vec<Val>, id: String, off: i64, k: i64, m: XctAmap) -> Val {
    if fs.is_none() {
        (c, m)
    } else {
        let (c2, v) = xct_entry_c_field(c, head(fs), concat(id, ".", k.to_string()));
        xct_entry_c_fields(c2, tail(fs), id, al_wrap((off + 8)), al_wrap((k + 1)), map_put(m, off, v))
    }
}

/// Abstract value of one raw C-struct field spec (`p` public i64, `x` secret i64, `b` borrowed secret raw buffer,
/// `B` borrowed public raw buffer, integer `N` exact public constant, or nested `c[...]`): `(values c av)`.
// local
fn xct_entry_c_field(c: XaiCfgMap, f: Val, id: String) -> Val {
    if pairp(f) {
        xct_entry_c_struct(c, nth(1, f), id)
    } else if numberp(f) {
        (c, xct_const(f))
    } else if (f == "p") {
        (c, xct_pub())
    } else if (f == "x") {
        (c, xct_sec())
    } else if (f == "b") {
        xct_entry_av(c, "rawbuf-s", id, true)
    } else if (f == "B") {
        xct_entry_av(c, "rawbuf-p", id, None)
    } else {
        (c, xct_top())
    }
}

/// Level A transfer for `l.alloca (i N)`: creates a fresh field-tracked stack region whose unwritten bytes read as
/// secret (`ms = t, cs = t`, empty `fld` map) and returns an untagged public pointer at object position 0.
pub fn xct_eval_alloca(c: XaiCfgMap, dst: String, args: Vec<Val>) -> XaiCfgMap {
    let n = (if pairp(args) { xct_imm(head(args)) } else { None });
    let site = concat(c.get("fn"), "@al@", dst);
    if (n.is_none() || (n < 1) || (n > 65536)) {
        xct_viol(c, concat(xct_where(c), ": invalid l.alloca size (fail closed)"))
    } else {
        xct_def(
            xct_fld_init(xct_rg_put(c, site, true, true, None, "obj"), site, HashMap::new()),
            dst,
            xct_with_po(xct_mk(None, 0, 0, None, None, map_put(HashMap::new(), site, true), None), 0)
        )
    }
}

/// Byte width of an AIR-L vector type `(type (v T N))` or `(type (vec T N))`, or 0 (fail closed) when unrecognized.
// local
fn xct_vtype_bytes(tform: Val) -> i64 {
    if (pairp(tform) && (xav_air_id(head(tform)) == "type") && pairp(tail(tform))) {
        let vt = head(tail(tform));
        let vk = (if pairp(vt) { xav_air_id(head(vt)) } else { "" });
        if (pairp(vt) &&
            ((vk == "v") || (vk == "vec")) &&
            (xav_list_len(vt) == 3) &&
            numberp(nth(2, vt)) &&
            (nth(2, vt) > 0)) {
            let el = xav_air_id(nth(1, vt));
            let eb = (if ((el == "i8") || (el == "u8")) { 1 } else { (if ((el == "i16") || (el == "u16")) { 2 } else { (if ((el == "i32") || (el == "u32") || (el == "f32")) { 4 } else { (if ((el == "i64") || (el == "u64") || (el == "f64") || (el == "val") || (el == "ptr")) { 8 } else { 0 }) }) }) });
            if (eb > 0) {
                al_wrap((eb * nth(2, vt)))
            } else {
                0
            }
        } else {
            0
        }
    } else {
        0
    }
}

/// Level A transfer for `v.load ((type V) base off)`: checks base & offset public, reads vector bytes using exact width.
pub fn xct_eval_vload(c: XaiCfgMap, dsts: Vec<Val>, args: Vec<Val>) -> XaiCfgMap {
    if (xav_list_len(args) < 3) {
        xct_viol(c, concat(xct_where(c), ": malformed v.load arity (fail closed)"))
    } else {
        let base = xct_opnd(c, nth(1, args));
        let off = xct_opnd(c, nth(2, args));
        let w = xct_vtype_bytes(nth(0, args));
        if (!(al_truthy(&(xct_all_p(vec![base, off]))))) {
            c
        } else {
            let c1 = xct_addr_check(c, "v.load", base, xct_const(0), off);
            let raw = xct_objrel(base, xct_disp_of(nth(2, args)), None, None);
            let orel = (if (w > 0) { xct_orel_w(raw, w) } else { None });
            let (s, _fx) = xct_rg_read_loop(c1, xct_base_ids(base), orel, None, true);
            xct_def_dsts(c1, dsts, xct_mk(s, 0, 0, None, None, None, None))
        }
    }
}

/// Level A transfer for `v.store ((type V) base off val)`: checks base & offset public, joins val taint using exact width.
pub fn xct_eval_vstore(c: XaiCfgMap, args: Vec<Val>) -> XaiCfgMap {
    if (xav_list_len(args) < 4) {
        xct_viol(c, concat(xct_where(c), ": malformed v.store arity (fail closed)"))
    } else {
        let base = xct_opnd(c, nth(1, args));
        let off = xct_opnd(c, nth(2, args));
        let val = xct_opnd(c, nth(3, args));
        let w = xct_vtype_bytes(nth(0, args));
        if (!(al_truthy(&(xct_all_p(vec![base, off, val]))))) {
            c
        } else {
            let c1 = xct_addr_check(c, "v.store", base, xct_const(0), off);
            let raw = xct_objrel(base, xct_disp_of(nth(2, args)), None, None);
            let orel = (if (w > 0) { xct_orel_w(raw, w) } else { None });
            xct_rg_write_loop(c1, xct_base_ids(base), orel, xct_store_taint(c1, val), None)
        }
    }
}

/// Exact public-only summary for OS capability probes (`getenv`, `getauxval`) in `--ct-rt` mode only:
/// rejects any secret, stack, or unattributed pointer passed to `getenv`, and fails closed on every other symbol.
pub fn xct_rt_ext_probe_apply(c: XaiCfgMap, name: String, args: Vec<Val>, where_: String) -> Val {
    if (!al_truthy(&(c.get("rt-mode")))) {
        (xct_viol(c, concat(where_, ": external C call ", name, " forbidden outside --ct-rt (fail closed)")), xct_top(), None)
    } else if (name == "getenv") {
        let a0 = xct_arg(args, 0);
        let c1 = xct_need_pub(c, a0, "name pointer passed to getenv", where_);
        let c2 = (if (!xct_so(a0).is_none()) { xct_viol(c1, concat(where_, ": stack pointer passed to getenv (fail closed)")) } else { (if (!al_truthy(&(xct_zc_attr_ptr_p(a0)))) { xct_viol(c1, concat(where_, ": unattributed pointer passed to getenv (fail closed)")) } else { (if al_truthy(&(xct_reach_secret_p(c1, a0))) { xct_viol(c1, concat(where_, ": secret string content passed to getenv (fail closed)")) } else { c1 }) }) });
        (c2, xct_ptr_av("const", "obj"), true)
    } else if (name == "getauxval") {
        let a0 = xct_arg(args, 0);
        let c1 = xct_need_pub(c, a0, "type passed to getauxval", where_);
        let c2 = if al_truthy(&(xct_reach_secret_p(c1, a0))) {
            xct_viol(c1, concat(where_, ": secret input passed to getauxval (fail closed)"))
        } else {
            c1
        };
        (c2, xct_pub(), true)
    } else {
        (xct_viol(c, concat(where_, ": unaudited external C call ", name, " (fail closed)")), xct_top(), None)
    }
}

/// Level A transfer for `call.ext.raw ((sym NAME) (i nfixed) args...)` in `--ct-rt` mode.
pub fn xct_eval_ext_raw(c: XaiCfgMap, dsts: Vec<Val>, args: Vec<Val>) -> XaiCfgMap {
    let name = xct_sym_name(head(args));
    let avs = xct_opnds(c, tail(tail(args)));
    let where_ = xct_where(c);
    if (!al_truthy(&(xct_all_p(avs)))) {
        c
    } else if name.is_none() {
        xct_viol(c, concat(where_, ": indirect call.ext.raw (fail closed)"))
    } else {
        let (c2, r, _h) = xct_rt_ext_probe_apply(c, name, avs, where_);
        xct_def_dsts(c2, dsts, r)
    }
}

/// True when every region in `rs` is attributed (not nil, not `"unk"`, not `"tcb"`).
// local
fn xct_zc_attr_ptr_p(v: Val) -> bool {
    let rs = xct_rs(v);
    if (!rs.is_none()) {
        xav_list_all_p(
            (|id: String| -> bool {
                ((!(id == "unk")) && (!(id == "tcb")))
            }),
            map_keys(rs)
        )
    } else {
        None
    }
}

/// Read exact aligned 8-byte `ctx` slot `off` from `ids`, verifying it exists in `fld` and is public: `(values c av ok)`.
// local
fn xct_zc_ctx_word(c: XaiCfgMap, ids: XaiStrList, off: i64, name: String, where_: String) -> Val {
    let fv = xct_fld_load(c, ids, off, 8);
    if fv.is_none() {
        (xct_viol(
            c,
            concat(where_, ": unverified or missing ctx[", off.to_string(), "] word passed to ", name, " (fail closed)")
        ), xct_top(), None)
    } else if al_truthy(&(xct_s(fv))) {
        (xct_viol(
            c,
            concat(where_, ": secret ctx[", off.to_string(), "] metadata word passed to ", name, " (fail closed)")
        ), fv, None)
    } else {
        (c, fv, true)
    }
}

/// Verify all `offs` in `ctx` are present and public, returning `(values c words-map ok)`.
// local
fn xct_zc_ctx_check(c: XaiCfgMap, ids: XaiStrList, offs: Vec<Val>, name: String, where_: String, wm: XctAmap, ok: bool) -> Val {
    if offs.is_none() {
        (c, wm, ok)
    } else {
        let (c1, v, wok) = xct_zc_ctx_word(c, ids, head(offs), name, where_);
        xct_zc_ctx_check(c1, ids, tail(offs), name, where_, map_put(wm, head(offs), v), (if al_truthy(&(ok)) { wok } else { None }))
    }
}

/// True when `fn` is one of the 5 audited `--ct-rt` HW AEAD open wrappers whose HW leaf already discharged the
/// single `--ct-leaf`-audited MAC verdict branch.
// local
fn xct_zc_hw_open_owner_p(fn_: String) -> bool {
    (
        (fn_ == "rt_zc_aes_gcm_open_k") ||
        (
            (fn_ == "rt_zc_aes128_gcm_open_ctx") ||
            (
                (fn_ == "rt_zc_aes256_gcm_open_ctx") ||
                ((fn_ == "rt_zc_cc_aead_hw") || (fn_ == "rt_zc_chacha20_poly1305_open_ctx"))
            )
        )
    )
}

/// Fail-closed `l.alloca` size check for a buffer pointer `pv` accessed for up to `nbytes` bytes: returns error suffix or nil.
// local
fn xct_zc_buf_alloca_err(c: XaiCfgMap, pv: Val, nbytes: Val, role: String, name: String) -> Option<String> {
    let alsz = c.get("alsz");
    if (alsz.is_none() || xct_rs(pv).is_none()) {
        None
    } else {
        let po = xct_po(pv);
        let lo = xct_po_lb(po);
        let hi = xct_po_ub(po);
        xav_list_fold(
            (|acc, id: String| {
                if (!acc.is_none()) {
                    acc
                } else {
                    let sz = alsz.get(id);
                    if (!numberp(sz)) {
                        None
                    } else if ((!numberp(lo)) ||
                        (!numberp(hi)) ||
                        (lo < 0) ||
                        (!numberp(nbytes)) ||
                        (nbytes < 0) ||
                        (al_wrap((hi + nbytes)) > sz)) {
                        concat(role, " buffer into l.alloca region ", id, " (size ", sz.to_string(), ") not proven in-bounds in ", name, " (fail closed)")
                    } else {
                        None
                    }
                }
            }),
            None,
            map_keys(xct_rs(pv))
        )
    }
}

/// Exact CT summary for the `--ct-leaf`-audited GCM HW leaves (`rt_aead_aes128_gcm_hw`, `rt_aead_aes256_gcm_hw`) and
/// ChaCha20-Poly1305 HW leaves (`rt_aead_chacha20_avx2`, `rt_aead_chacha20_avx512`) in `--ct-rt` mode only.
/// Requires `ctx` public, attributed, at `po = 0`, every metadata word exact & public, `isdec` known 0 or 1, exact
/// fast-path zero aux slots, attributed and `alloca`-bounded `outp`/`tagp`/`ctx`, joins input taints into `outp`
/// (and `tagp` on seal), returns public 1 on seal, and returns secret `{0, 1}` on open unless explicitly declassified
/// or inside an audited `--ct-rt` HW open wrapper.
pub fn xct_rt_zc_aead_hw(c: XaiCfgMap, gcm_p: bool, name: String, args: Vec<Val>, where_: String) -> Val {
    let ctx = xct_arg(args, 0);
    let c1 = xct_need_pub(c, ctx, concat("ctx pointer passed to ", name), where_);
    let ctx_ok = (if (xct_po(ctx) == 0) { xct_zc_attr_ptr_p(ctx) } else { None });
    let ctx_sz = (if al_truthy(&(gcm_p)) { 112 } else { 88 });
    let ctx_ae = (if al_truthy(&(ctx_ok)) { xct_zc_buf_alloca_err(c1, ctx, ctx_sz, "ctx", name) } else { None });
    let c2 = (if (!al_truthy(&(ctx_ok))) { xct_viol(c1, concat(where_, ": unattributed or misaligned ctx passed to ", name, " (fail closed)")) } else { (if (!ctx_ae.is_none()) { xct_viol(c1, concat(where_, ": ", ctx_ae)) } else { c1 }) });
    let offs = if al_truthy(&(gcm_p)) {
        vec![0, 8, 16, 24, 32, 40, 48, 56, 64, 72, 80, 88, 96, 104]
    } else {
        vec![0, 8, 16, 24, 32, 40, 48, 56, 64, 72, 80]
    };
    if ((!al_truthy(&(ctx_ok))) || (!ctx_ae.is_none())) {
        (c2, xct_sec())
    } else {
        let (c3, wm, ok) = xct_zc_ctx_check(c2, xct_base_ids(ctx), offs, name, where_, HashMap::new(), true);
        if (!al_truthy(&(ok))) {
            (c3, xct_sec())
        } else {
            let kp = wm.get(0);
            let np = wm.get(8);
            let ap = wm.get(16);
            let inp = wm.get(32);
            let ilen = wm.get(40);
            let outp = wm.get(48);
            let tagp = wm.get(56);
            let isdec = wm.get(64);
            let dec_known = if al_truthy(&(xct_known_p(isdec))) {
                ((xct_ko(isdec) == 0) || (xct_ko(isdec) == 1))
            } else {
                None
            };
            let fast_ok = if al_truthy(&(gcm_p)) {
                if al_truthy(&(xct_known_p(wm.get(88)))) {
                    if (xct_ko(wm.get(88)) == 0) {
                        if al_truthy(&(xct_known_p(wm.get(96)))) {
                            if (xct_ko(wm.get(96)) == 0) {
                                (if al_truthy(&(xct_known_p(wm.get(104)))) { (xct_ko(wm.get(104)) == 0) } else { None })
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
                (if al_truthy(&(xct_known_p(wm.get(72)))) { (xct_ko(wm.get(72)) == 0) } else { None })
            };
            let c4a = if al_truthy(&(dec_known)) {
                c3
            } else {
                xct_viol(
                    c3,
                    concat(where_, ": non-constant or out-of-range isdec in ctx passed to ", name, " (fail closed)")
                )
            };
            let c4 = if al_truthy(&(fast_ok)) {
                c4a
            } else {
                xct_viol(
                    c4a,
                    concat(where_, ": non-zero auxiliary ctx slot outside exact ZC fast path in ", name, " (fail closed)")
                )
            };
            let dst_ok = (if al_truthy(&(xct_zc_attr_ptr_p(outp))) { xct_zc_attr_ptr_p(tagp) } else { None });
            let out_ae = xct_zc_buf_alloca_err(c4, outp, (if al_truthy(&(xct_known_p(ilen))) { xct_ko(ilen) } else { None }), "out", name);
            let tag_ae = xct_zc_buf_alloca_err(c4, tagp, 16, "tag", name);
            let c5 = (if (!al_truthy(&(dst_ok))) { xct_viol(
                c4,
                concat(where_, ": unattributed out/tag pointer in ctx passed to ", name, " (fail closed)")
            ) } else { (if (!out_ae.is_none()) { xct_viol(c4, concat(where_, ": ", out_ae)) } else { (if (!tag_ae.is_none()) { xct_viol(c4, concat(where_, ": ", tag_ae)) } else { c4 }) }) });
            let in_ids = append(
                xct_base_ids(kp),
                append(xct_base_ids(np), append(xct_base_ids(ap), append(xct_base_ids(inp), xct_base_ids(tagp))))
            );
            let (cs, _cfx) = xct_rg_read_loop(c5, in_ids, None, None, true);
            let c6 = xct_rg_write_loop(c5, xct_base_ids(outp), None, cs, None);
            let open_only = (if al_truthy(&(dec_known)) { (xct_ko(isdec) == 1) } else { None });
            let c7 = if al_truthy(&(open_only)) {
                c6
            } else {
                xct_rg_write_loop(c6, xct_base_ids(tagp), None, cs, None)
            };
            let fn_ = c.get("fn");
            let pub_open = if al_truthy(&(open_only)) {
                al_or(
                    xct_declass_p(c, fn_),
                    || (if al_truthy(&(c.get("rt-mode"))) { xct_zc_hw_open_owner_p(fn_) } else { None })
                )
            } else {
                None
            };
            let ret = (if (al_truthy(&(dec_known)) && (xct_ko(isdec) == 0)) { xct_const(1) } else { (if al_truthy(&(pub_open)) { xct_mk(None, 65534, 0, true, true, None, None) } else { xct_mk(true, 65534, 0, true, true, None, None) }) });
            (c7, ret)
        }
    }
}

/// Exact CT summary for `--ct-leaf`-audited void leaf `rt_sha256_blocks_shani(st, blk, nblks)` (`--ct-rt` only):
/// requires all 3 args public, `st` attributed and `alloca`-bounded; joins `st` + `blk` taints into `st`.
/// Returns `(xct-sec)` because the void leaf leaves `rax`/`x0` unmodified (preventing laundering and branch pruning).
pub fn xct_rt_zc_shani(c: XaiCfgMap, name: String, args: Vec<Val>, where_: String) -> Val {
    let st = xct_arg(args, 0);
    let blk = xct_arg(args, 1);
    let nblks = xct_arg(args, 2);
    let c1 = xct_need_pub(
        xct_need_pub(
            xct_need_pub(c, st, concat("state pointer passed to ", name), where_),
            blk,
            concat("block pointer passed to ", name),
            where_
        ),
        nblks,
        concat("block count passed to ", name),
        where_
    );
    let st_ok = xct_zc_attr_ptr_p(st);
    let st_ae = (if al_truthy(&(st_ok)) { xct_zc_buf_alloca_err(c1, st, 32, "state", name) } else { None });
    let blk_ae = xct_zc_buf_alloca_err(c1, blk, (if al_truthy(&(xct_known_p(nblks))) { al_wrap((xct_ko(nblks) * 64)) } else { None }), "block", name);
    let c2 = (if (!al_truthy(&(st_ok))) { xct_viol(c1, concat(where_, ": unattributed state pointer passed to ", name, " (fail closed)")) } else { (if (!st_ae.is_none()) { xct_viol(c1, concat(where_, ": ", st_ae)) } else { (if (!blk_ae.is_none()) { xct_viol(c1, concat(where_, ": ", blk_ae)) } else { c1 }) }) });
    let (cs, _cfx) = xct_rg_read_loop(c2, append(xct_base_ids(st), xct_base_ids(blk)), None, None, true);
    (xct_rg_write_loop(c2, xct_base_ids(st), None, cs, None), xct_sec())
}

/// Conservatively record an arbitrary raw-pointer secret write from `rt_ffi_zc_*`: kills every field-tracked
/// slot and taints every non-TCB heap/global/borrowed-buffer region in `c["store"]` without poisoning `TCB[504]`
/// stack guards or `TCB[512..]` extra-argument spill words.
// local
fn xct_zc_ffi_taint_mem(c: XaiCfgMap) -> XaiCfgMap {
    let c1 = xav_list_fold(
        (|acc: XaiCfgMap, id: String| -> XaiCfgMap {
            xct_fld_kill(acc, id)
        }),
        c,
        map_keys(c.get("fld"))
    );
    xav_list_fold(
        (|acc: XaiCfgMap, id: String| -> XaiCfgMap {
            if (id == "tcb") {
                acc
            } else {
                xct_rg_put(xct_mark_dhdr(acc, id), id, true, true, None, "obj")
            }
        }),
        c1,
        map_keys(c1.get("store"))
    )
}

/// Exact CT summary for the 8 boxed `!ffi` zero-copy crypto builtins (`rt_ffi_zc_*`):
/// requires all 4 / 6 / 12 boxed `(ptr, len)` arguments public (never secret pointers or secret lengths), conservatively
/// applies an unattributed secret memory write over all non-TCB heap/global/buffer regions (killing all `fld` slots),
/// and returns a secret fixnum on `*_open` unless explicitly `--ct-declassify`'d.
pub fn xct_rt_zc_ffi(c: XaiCfgMap, name: String, args: Vec<Val>, where_: String) -> Val {
    let n = (if (name == "rt_ffi_zc_sha256") { 4 } else { (if (name == "rt_ffi_zc_hmac_sha256") { 6 } else { 12 }) });
    let c1 = if (xav_list_len(args) < n) {
        xct_viol(c, concat(where_, ": missing arguments to ", name, " (fail closed)"))
    } else {
        xct_rt_zc_ffi_chk(c, args, 0, n, name, where_)
    };
    let c2 = xct_zc_ffi_taint_mem(c1);
    let open_p = xav_str_ends_with_p(name, "_open");
    let sec_ret = (if al_truthy(&(open_p)) { (!(al_truthy(&(xct_declass_p(c, c.get("fn")))))) } else { None });
    (c2, xct_fixnum_av(sec_ret))
}

/// Check that boxed arguments `i..n-1` of `rt_ffi_zc_*` are public values carrying no secret pointer targets.
// local
fn xct_rt_zc_ffi_chk(c: XaiCfgMap, args: Vec<Val>, i: i64, n: i64, name: String, where_: String) -> XaiCfgMap {
    if (i >= n) {
        c
    } else {
        let v = xct_arg(args, i);
        let c1 = xct_need_pub(c, v, concat("argument #", i.to_string(), " passed to ", name), where_);
        let c2 = if ((!xct_rs(v).is_none()) && al_truthy(&(xct_reach_secret_p(c1, v)))) {
            xct_viol(
                c1,
                concat(where_, ": argument #", i.to_string(), " reaching secret heap data passed to ", name, " (fail closed)")
            )
        } else {
            c1
        };
        xct_rt_zc_ffi_chk(c2, args, al_wrap((i + 1)), n, name, where_)
    }
}

/// Number of extra arguments spilled to TCB `[512 + 8*k]` for a runtime helper on `arch` ("x64": >6, "a64": >8).
pub fn xcb_rt_extra_arg_n(name: String, arch: String) -> i64 {
    let kind = xct_rt_kind(name);
    let nreg = xcb_nreg(arch);
    if (kind == "sslot-quic-seal") {
        if (nreg < 8) {
            al_wrap((8 - nreg))
        } else {
            0
        }
    } else if ((kind == "argon2-fill") ||
        (kind == "sslot-seal-into") ||
        (kind == "sslot-open-into") ||
        (kind == "sslot-quic-open")) {
        if (nreg < 7) {
            al_wrap((7 - nreg))
        } else {
            0
        }
    } else if (kind == "zc-ffi-aead") {
        al_wrap((12 - nreg))
    } else {
        0
    }
}

/// Load `k` extra arguments from TCB `[512 + 8*i]` (`i = 0..k-1`), appending them onto `acc`: `(values c args)`.
pub fn xcb_rt_load_extra(c: XaiCfgMap, st: Val, i: i64, k: i64, where_: String, acc: Vec<Val>) -> Val {
    if (i >= k) {
        (c, xav_append_fast(acc, None))
    } else {
        let (c1, v) = xcb_tc_path_load(c, st, al_wrap((512 + al_wrap((8 * i)))), where_);
        xcb_rt_load_extra(c1, st, al_wrap((i + 1)), k, where_, xav_append_fast(acc, vec![v]))
    }
}

/// Scan AIR-L function form `f` for all `(l.alloca (i N))` sizes (16-byte aligned), in block/instruction order.
// local
fn xcb_scan_alloca_blks(bs: Val, acc: Val) -> Vec<Val> {
    if bs.is_none() {
        reverse(acc)
    } else {
        let b = head(bs);
        if (pairp(b) && (xav_air_id(head(b)) == "block") && (xav_list_len(b) >= 4)) {
            xcb_scan_alloca_blks(tail(bs), xcb_scan_alloca_insts(tail(tail(tail(b))), acc))
        } else {
            xcb_scan_alloca_blks(tail(bs), acc)
        }
    }
}

/// Scan one block's forms for `l.alloca (i N)` instructions, consing 16-byte aligned sizes onto `acc`.
// local
fn xcb_scan_alloca_insts(forms: Val, acc: Val) -> Vec<Val> {
    if (!pairp(forms)) {
        acc
    } else {
        let (ok, p, _err) = xav_air_parse_inst(head(forms));
        if (al_truthy(&(ok)) && (nth(1, p) == "l.alloca") && pairp(nth(2, p))) {
            let n = xct_imm(head(nth(2, p)));
            if ((!n.is_none()) && (n > 0)) {
                xcb_scan_alloca_insts(tail(forms), cons((al_wrap((n + 15)) & -16), acc))
            } else {
                xcb_scan_alloca_insts(tail(forms), acc)
            }
        } else {
            xcb_scan_alloca_insts(tail(forms), acc)
        }
    }
}

/// Scan AIR-L blocks for the maximum call argument count (to compute exact Tier-2 outgoing stack area `t2-out`).
// local
fn xcb_scan_max_call_blks(bs: Val, mx: i64) -> i64 {
    if bs.is_none() {
        mx
    } else {
        let b = head(bs);
        if (pairp(b) && (xav_air_id(head(b)) == "block") && (xav_list_len(b) >= 4)) {
            xcb_scan_max_call_blks(tail(bs), xcb_scan_max_call_insts(tail(tail(tail(b))), mx))
        } else {
            xcb_scan_max_call_blks(tail(bs), mx)
        }
    }
}

/// Scan one AIR-L block's instructions for maximum call argument count.
// local
fn xcb_scan_max_call_insts(forms: Val, mx: i64) -> i64 {
    if (!pairp(forms)) {
        mx
    } else {
        let (ok, p, _err) = xav_air_parse_inst(head(forms));
        let op = (if al_truthy(&(ok)) { nth(1, p) } else { "" });
        let na = (if ((op == "call") ||
            (op == "call.rt") ||
            (op == "call.dir") ||
            (op == "call.ind") ||
            (op == "tailcall") ||
            (op == "tailcall.dir")) { al_wrap((xav_list_len(nth(2, p)) - 1)) } else { 0 });
        xcb_scan_max_call_insts(tail(forms), (if (na > mx) { na } else { mx }))
    }
}

/// Verify the MIR function prologue's actual stack-pointer reservation below `fp`, returning exact byte size or -1.
// local
fn xcb_prol_frame_sz(iv: Val, a64_p: bool) -> i64 {
    let n = iv.len();
    if al_truthy(&(a64_p)) {
        if ((n >= 3) &&
            pairp(al_at(iv, 1)) &&
            al_eq(head(al_at(iv, 1)), sym("stp-pre")) &&
            (nth(1, al_at(iv, 1)) == 29) &&
            (nth(2, al_at(iv, 1)) == 30) &&
            pairp(al_at(iv, 2)) &&
            al_eq(head(al_at(iv, 2)), sym("mov-rr")) &&
            (nth(1, al_at(iv, 2)) == 29) &&
            (nth(2, al_at(iv, 2)) == 31)) {
            xcb_prol_a64_loop(iv, 3, n, 0)
        } else {
            -1
        }
    } else if ((n >= 3) &&
        pairp(al_at(iv, 1)) &&
        (nth(0, al_at(iv, 1)) == 18) &&
        (nth(1, al_at(iv, 1)) == 5) &&
        pairp(al_at(iv, 2)) &&
        (nth(0, al_at(iv, 2)) == 1) &&
        (nth(1, al_at(iv, 2)) == 5) &&
        (nth(2, al_at(iv, 2)) == 4)) {
        xcb_prol_x64_loop(iv, 3, n, 0)
    } else {
        -1
    }
}

/// Accumulate x86-64 prologue `push imm` (`op 20`) / `sub rsp, k` (`op 12`) reservation after `mov rbp, rsp`.
// local
fn xcb_prol_x64_loop(iv: Val, i: i64, n: i64, acc: i64) -> i64 {
    if ((i >= n) || (i > 8)) {
        acc
    } else {
        let ins = al_at(iv, i);
        if (pairp(ins) && (nth(0, ins) == 20) && (xav_list_len(ins) == 2)) {
            xcb_prol_x64_loop(iv, al_wrap((i + 1)), n, al_wrap((acc + 8)))
        } else if (pairp(ins) &&
            (nth(0, ins) == 12) &&
            (xav_list_len(ins) == 3) &&
            (nth(1, ins) == 4) &&
            numberp(nth(2, ins)) &&
            (nth(2, ins) >= 0)) {
            xcb_prol_x64_loop(iv, al_wrap((i + 1)), n, al_wrap((acc + nth(2, ins))))
        } else {
            acc
        }
    }
}

/// Accumulate AArch64 prologue `sub-i`/`sub-i12 sp, sp, k` reservation after `mov x29, sp`.
// local
fn xcb_prol_a64_loop(iv: Val, i: i64, n: i64, acc: i64) -> i64 {
    if ((i >= n) || (i > 8)) {
        acc
    } else {
        let ins = al_at(iv, i);
        if (pairp(ins) &&
            al_eq(head(ins), sym("sub-i")) &&
            (xav_list_len(ins) == 4) &&
            (nth(1, ins) == 31) &&
            (nth(2, ins) == 31) &&
            numberp(nth(3, ins)) &&
            (nth(3, ins) >= 0)) {
            xcb_prol_a64_loop(iv, al_wrap((i + 1)), n, al_wrap((acc + nth(3, ins))))
        } else if (pairp(ins) &&
            al_eq(head(ins), sym("sub-i12")) &&
            (xav_list_len(ins) == 4) &&
            (nth(1, ins) == 31) &&
            (nth(2, ins) == 31) &&
            numberp(nth(3, ins)) &&
            (nth(3, ins) >= 0)) {
            xcb_prol_a64_loop(iv, al_wrap((i + 1)), n, al_wrap((acc + al_wrap((nth(3, ins) * 4096)))))
        } else {
            acc
        }
    }
}

/// Build per-function `l.alloca` map `entry_sp_off -> size` and `altop` boundary for `--ct-rt` MIR function `lbl`:
/// verifies the MIR prologue's actual stack reservation equals `tot` and accounts for Tier-2 outgoing stack args.
/// Returns `(values almap altop)` (both nil on mismatch, when `rt-mode` is off, or when the function has no `l.alloca`).
pub fn xcb_build_alloca_map(c: XaiCfgMap, lbl: String, tot: i64, iv: Val) -> Val {
    if (!al_truthy(&(c.get("rt-mode")))) {
        (None, None)
    } else {
        let fname = al_map_get_or(c.get("mnames"), lbl, lbl);
        let afn = c.get("afns").get(fname);
        let sizes = if (pairp(afn) && (xav_list_len(afn) >= 4)) {
            xcb_scan_alloca_blks(tail(tail(tail(afn))), None)
        } else {
            None
        };
        if sizes.is_none() {
            (None, None)
        } else {
            let a64_p = (c.get("arch") == "a64");
            let prol = xcb_prol_frame_sz(iv, a64_p);
            if ((tot <= 0) || (!(prol == tot))) {
                (None, None)
            } else {
                let fp_off = (if al_truthy(&(a64_p)) { -16 } else { -8 });
                let nreg = (if al_truthy(&(a64_p)) { 8 } else { 6 });
                let mxa = xcb_scan_max_call_blks(tail(tail(tail(afn))), 0);
                let extra = (if (mxa > nreg) { al_wrap((mxa - nreg)) } else { 0 });
                let t2_out = (if (extra > 0) { (al_wrap((al_wrap((extra * 8)) + 15)) & -16) } else { 0 });
                let base = al_wrap((fp_off - al_wrap((tot - t2_out))));
                if (t2_out > tot) {
                    (None, None)
                } else {
                    xcb_build_alloca_loop(sizes, base, fp_off, HashMap::new())
                }
            }
        }
    }
}

/// Accumulate `(lo -> size)` entries from `cur` upward; fails closed (`nil`) if allocas would exceed `fp-off`.
// local
fn xcb_build_alloca_loop(sizes: Vec<Val>, cur: i64, fp_off: i64, m: XctAmap) -> Val {
    if sizes.is_none() {
        if (cur <= fp_off) {
            (m, cur)
        } else {
            (None, None)
        }
    } else {
        let sz = head(sizes);
        xcb_build_alloca_loop(tail(sizes), al_wrap((cur + sz)), fp_off, map_put(m, cur, sz))
    }
}

/// Check whether computing `so + disp` into a non-SP register in `--ct-rt` mode materializes an exact `l.alloca`
/// buffer base from `c["almap"]`: returns `(values c av)` when matched, else `(values c nil)`.
pub fn xcb_try_alloca_mat(c: XaiCfgMap, base: Val, disp: i64) -> Val {
    let almap = c.get("almap");
    let so = xct_so(base);
    if (almap.is_none() || so.is_none()) {
        (c, None)
    } else {
        let eff = xcb_fx_add(so, disp);
        let sz = (if eff.is_none() { None } else { almap.get(eff) });
        if sz.is_none() {
            (c, None)
        } else {
            let id = concat("al:", c.get("fn"), "@", eff.to_string());
            let c1 = xct_fld_init(xct_rg_put(c, id, true, true, None, "obj"), id, HashMap::new());
            let c2 = map_put(c1, "alsz", map_put(al_map_get_or(c1, "alsz", HashMap::new()), id, sz));
            (c2, xct_with_po(xct_mk(None, 0, 0, None, None, map_put(HashMap::new(), id, true), None), 0))
        }
    }
}

/// Sound bounds check on an access `[ab + disp (+ ix*sc)]` of width `w` when `ids` includes any `al:...` region.
/// Evaluates raw `raw-orel` (before `xct-orel-w`) and indexed offsets: returns `(values oerr widen-p)` where `oerr`
/// flags a provably out-of-bounds constant access and `widen-p` flags an unproved dynamic/indexed access that must
/// conservatively widen across all `al:...` regions and active stack slots.
pub fn xcb_alloca_access_check(c: XaiCfgMap, ids: XaiStrList, ab: Val, ix: i64, ixv: Val, sc: i64, disp: i64, raw_orel: Val, w: i64) -> Val {
    let alsz = c.get("alsz");
    if (alsz.is_none() ||
        (!(al_truthy(&(xav_list_any_p(
            (|id: String| -> bool {
                alsz.contains_key(id)
            }),
            ids
        )))))) {
        (None, None)
    } else {
        let po = xct_po(ab);
        let exact_off = (if ((ix < 0) && numberp(raw_orel)) { raw_orel } else { (if ((ix >= 0) && numberp(po) && (!ixv.is_none()) && al_truthy(&(xct_known_p(ixv)))) { {
            let k = xct_ko(ixv);
            let p1 = xcb_fx_add(po, disp);
            if (p1.is_none() || (k < 0) || (k > 67108864)) {
                None
            } else {
                xcb_fx_add(p1, al_wrap((k * sc)))
            }
        } } else { None }) });
        let bnd_hi = (if (!exact_off.is_none()) { None } else { (if ((ix < 0) && pairp(raw_orel) && numberp(tail(raw_orel)) && (head(raw_orel) >= 0)) { xcb_fx_add(tail(raw_orel), w) } else { (if ((ix >= 0) &&
            numberp(xct_po_lb(po)) &&
            numberp(xct_po_ub(po)) &&
            (!ixv.is_none()) &&
            al_truthy(&(xct_nn(ixv))) &&
            numberp(xct_max_of(ixv)) &&
            (xct_max_of(ixv) <= 67108864)) { {
            let lo1 = xcb_fx_add(xct_po_lb(po), disp);
            let hi1 = xcb_fx_add(xct_po_ub(po), disp);
            if ((!lo1.is_none()) && (lo1 >= 0) && (!hi1.is_none())) {
                xcb_fx_add(hi1, al_wrap((al_wrap((xct_max_of(ixv) * sc)) + w)))
            } else {
                None
            }
        } } else { None }) }) });
        xcb_alloca_chk_ids(alsz, ids, exact_off, bnd_hi, w, None, None)
    }
}

/// Fold helper for `xcb-alloca-access-check` over `ids`: `(values oerr widen-p)`.
// local
fn xcb_alloca_chk_ids(alsz: Val, ids: XaiStrList, exact_off: Val, bnd_hi: Val, w: i64, oerr: Val, widen: bool) -> Val {
    if ids.is_none() {
        (oerr, widen)
    } else {
        let id = head(ids);
        let sz = alsz.get(id);
        if (!numberp(sz)) {
            xcb_alloca_chk_ids(alsz, tail(ids), exact_off, bnd_hi, w, oerr, widen)
        } else if numberp(exact_off) {
            if ((exact_off < 0) || (al_wrap((exact_off + w)) > sz)) {
                (concat("out-of-bounds access [", exact_off.to_string(), "..", (al_wrap((exact_off + w))).to_string(), ") on l.alloca region ", id, " (size ", sz.to_string(), ") (fail closed)"), true)
            } else {
                xcb_alloca_chk_ids(alsz, tail(ids), exact_off, bnd_hi, w, oerr, widen)
            }
        } else if (numberp(bnd_hi) && (bnd_hi <= sz)) {
            xcb_alloca_chk_ids(alsz, tail(ids), exact_off, bnd_hi, w, oerr, widen)
        } else {
            xcb_alloca_chk_ids(alsz, tail(ids), exact_off, bnd_hi, w, oerr, true)
        }
    }
}

/// Return all `al:...` region ids in `c["alsz"]` appended onto `ids` (for conservative dynamic-offset widening).
pub fn xcb_alloca_all_ids(c: XaiCfgMap, ids: XaiStrList) -> XaiStrList {
    let alsz = c.get("alsz");
    if alsz.is_none() {
        ids
    } else {
        append(map_keys(alsz), ids)
    }
}

/// True when any tracked active stack slot in `st` holds a secret value (used when widening an unproved dynamic `al:` load).
pub fn xcb_any_stack_sec_p(st: Val) -> bool {
    xav_list_any_p(
        (|a: i64| -> bool {
            xct_s((al_at(st, 2)).get(a))
        }),
        map_keys(al_at(st, 2))
    )
}

/// Fail-closed disjointness check on a direct stack access `[off, off + w)` in a function with `l.alloca` buffers.
pub fn xcb_alloca_spill_err(c: XaiCfgMap, off: i64, w: i64) -> Option<String> {
    let altop = c.get("altop");
    if (numberp(altop) && (off < altop)) {
        concat("direct stack spill [", off.to_string(), "..", (al_wrap((off + w))).to_string(), ") overlaps l.alloca area below ", altop.to_string(), " (fail closed)")
    } else {
        None
    }
}

/// Level B x86-64 MIR transfer for opcodes 54 (`rep movsb`), 55 (`rep movsq`), and 73 (`lock xchg [b+disp], r`).
pub fn xcb_step_zc_ops(c: XaiCfgMap, st: Val, ins: Val, idx: i64) -> Val {
    let op = nth(0, ins);
    let al = xav_list_len(ins);
    if ((op == 54) || (op == 55)) {
        if (!(al == 1)) {
            (xct_viol(c, concat(xcb_where(c, idx), ": malformed rep movs arity (fail closed)")), st, 3, None)
        } else {
            let dv = xcb_reg(st, 7);
            let sv = xcb_reg(st, 6);
            let cv = xcb_reg(st, 1);
            let step = (if (op == 55) { 8 } else { 1 });
            let nbytes = (if al_truthy(&(xct_known_p(cv))) { al_wrap((xct_ko(cv) * step)) } else { (if (al_truthy(&(xct_nn(cv))) && numberp(xct_max_of(cv)) && (xct_max_of(cv) <= 67108864)) { al_wrap((xct_max_of(cv) * step)) } else { None }) });
            let where_ = xcb_where(c, idx);
            let c1 = xct_need_pub(
                xct_need_pub(
                    xct_need_pub(c, dv, "destination pointer in rep movs", where_),
                    sv,
                    "source pointer in rep movs",
                    where_
                ),
                cv,
                "count in rep movs",
                where_
            );
            let tc_hit = al_or(xca_tc_p(dv), || xca_tc_p(sv));
            let d_ae = xct_zc_buf_alloca_err(c1, dv, nbytes, "destination", "rep movs");
            let s_ae = xct_zc_buf_alloca_err(c1, sv, nbytes, "source", "rep movs");
            let c2 = (if al_truthy(&(tc_hit)) { xct_viol(c1, concat(where_, ": rep movs through TCB pointer (fail closed)")) } else { (if (!xct_so(dv).is_none()) { xct_viol(c1, concat(where_, ": rep movs into unpartitioned stack frame (fail closed)")) } else { (if (!xct_so(sv).is_none()) { xct_viol(c1, concat(where_, ": rep movs from unpartitioned stack frame (fail closed)")) } else { (if (!d_ae.is_none()) { xct_viol(c1, concat(where_, ": ", d_ae)) } else { (if (!s_ae.is_none()) { xct_viol(c1, concat(where_, ": ", s_ae)) } else { c1 }) }) }) }) });
            let (rs0, _rfx) = xct_rg_read_loop(
    c2,
    (if s_ae.is_none() { xct_base_ids(sv) } else { xcb_alloca_all_ids(c2, xct_base_ids(sv)) }),
    None,
    None,
    true
);
            let rs = if al_truthy(&(rs0)) {
                rs0
            } else {
                (if (!s_ae.is_none()) { xcb_any_stack_sec_p(st) } else { None })
            };
            let dids0 = xct_base_ids(dv);
            let unk_d = if al_truthy(&(tc_hit)) {
                tc_hit
            } else {
                if (!d_ae.is_none()) {
                    true
                } else {
                    xav_list_any_p(
                        (|id: String| -> bool {
                            (id == "unk")
                        }),
                        dids0
                    )
                }
            };
            let dids = (if (!d_ae.is_none()) { cons("unk", xcb_alloca_all_ids(c2, dids0)) } else { (if al_truthy(&(tc_hit)) { cons("unk", dids0) } else { dids0 }) });
            let c3 = xct_rg_write_loop(c2, dids, None, rs, None);
            let ndv = xct_mk(xct_s(dv), 0, 0, None, None, xct_mem_rs(dv), None);
            let nsv = xct_mk(xct_s(sv), 0, 0, None, None, xct_mem_rs(sv), None);
            let st1 = xcb_set(xcb_set(xcb_set(st, 1, xct_const(0)), 7, ndv), 6, nsv);
            if al_truthy(&(unk_d)) {
                let (c4, st4) = xcb_unk_store(c3, st1, xct_mk(rs, 0, 0, None, None, xct_unk_rs(), None));
                (c4, st4, 0, None)
            } else {
                (c3, st1, 0, None)
            }
        }
    } else if (op == 73) {
        if (!((al == 4) &&
            al_truthy(&(xav_reg_ok_p(nth(1, ins)))) &&
            al_truthy(&(xav_i32_ok_p(nth(2, ins)))) &&
            al_truthy(&(xav_reg_ok_p(nth(3, ins)))))) {
            (xct_viol(c, concat(xcb_where(c, idx), ": invalid operand in lock xchg (fail closed)")), st, 3, None)
        } else {
            let b = nth(1, ins);
            let disp = nth(2, ins);
            let r = nth(3, ins);
            let (c1, old) = xcb_load(c, st, b, -1, disp, 8, None, idx);
            let (c2, st2) = xcb_store(c1, st, b, -1, disp, 8, xcb_reg(st, r), idx);
            (c2, xcb_set_vn(st2, r, old, xcb_fresh(idx)), 0, None)
        }
    } else {
        (xct_viol(c, concat(xcb_where(c, idx), ": unmodeled MIR opcode ", op.to_string(), " (fail closed)")), st, 3, None)
    }
}

/// Level B external C probe call (`getenv`, `getauxval`) in `--ct-rt` mode only (x86-64 / AArch64): `(values c st-or-nil)`.
pub fn xcb_rt_ext_call(c: XaiCfgMap, st: Val, name: String, idx: i64, a64_p: bool) -> Val {
    let where_ = xcb_where(c, idx);
    let args = (if al_truthy(&(a64_p)) { xca_arg_avs(st) } else { xcb_arg_avs(st) });
    let (c2, r, handled) = xct_rt_ext_probe_apply(c, name, args, where_);
    if (!al_truthy(&(handled))) {
        (c2, None)
    } else if al_truthy(&(a64_p)) {
        (c2, xcb_drop_sv(
            xcb_kill_below_sp(
                xcb_drop_tc_words(xcb_set_flags(xcb_set(xcb_set(xca_clobber(st, 0), 0, r), 30, xct_pub()), true, None)),
                xca_sp(st)
            )
        ))
    } else {
        let st2 = xcb_clobber(xcb_clobber(xcb_drop_tc_words(st), 4039, 0, 0), 65535, 16, 0);
        (c2, xcb_drop_sv(xcb_kill_below_sp(xcb_set_flags(xcb_set(st2, 0, r), true, None), xcb_sp(st2))))
    }
}

