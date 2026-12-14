// [Alien pure view (js) | 38 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s) => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
const al_str = (x) => (typeof x === "symbol" ? (Symbol.keyFor(x) ?? x.description ?? "") : (x === null ? "nil" : (x === true ? "t" : (x === false ? "nil" : String(x))))); // str: symbols by name, nil/bool as nil/t, integers without n
const al_truthy = (x) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)
const al_bool = (x) => (x ? true : null); // Alien predicates return true or null (nil)
const al_or = (a, b) => (al_truthy(a) ? a : b()); // Alien `or`: first non-nil operand
const al_eq = (a, b) => (a === b ? true : null); // eq: identity (numbers by value; returns true or null)
function al_equal(a, b) { // equal: structural (NaN != NaN even in shared containers); returns true or null
  if (a === null || typeof a !== "object") return a === b ? true : null;
  if (b === null || typeof b !== "object") return null;
  if (Array.isArray(a) !== Array.isArray(b)) return null;
  if (a instanceof Map && b instanceof Map) return (a.size === b.size && [...a].every(([k, v]) => b.has(k) && al_equal(k, k) === true && al_equal(v, b.get(k)) === true)) ? true : null;
  if (a.constructor !== b.constructor) return null;
  const ka = Object.keys(a), kb = Object.keys(b);
  return (ka.length === kb.length && ka.every((k) => Object.prototype.hasOwnProperty.call(b, k) && al_equal(a[k], b[k]) === true)) ? true : null;
}
function al_bytes(s) { // UTF-8 bytes of a string; a lone surrogate U+DC80..U+DCFF stands for the raw byte 0x80..0xFF
  const out = [];
  for (const ch of s) {
    const c = ch.codePointAt(0);
    if (c >= 0xDC80 && c <= 0xDCFF) out.push(c - 0xDC00);
    else for (const b of new TextEncoder().encode(ch)) out.push(b);
  }
  return Uint8Array.from(out);
}
function al_idx(i) { // integer index (BigInt) -> JS Number for array/string access; a float index is an error as in Alien
  if (typeof i !== "bigint") throw new TypeError("index must be an integer");
  return Number(i);
}
function al_at(v, i) { // at: string -> byte code; negative i counts from the end (out of range raises as for vec; a list `at` yields nil)
  if (v === null) return null;
  const b = typeof v === "string" ? al_bytes(v) : v; // strings are byte strings (UTF-8)
  const k = i < 0 ? b.length + al_idx(i) : al_idx(i);
  if (k < 0 || k >= b.length) throw new Error("Index out of bounds");
  return (b instanceof Uint8Array || b instanceof Int32Array) ? BigInt(b[k]) : b[k]; // integer-typed arrays hold Numbers: widen to BigInt
}
function al_len(v) { // len: nil -> 0n, strings are byte strings (UTF-8 byte count), vectors by element count (BigInt)
  if (v === null) return 0n;
  return BigInt(typeof v === "string" ? al_bytes(v).length : (v instanceof Map ? v.size : v.length));
}
function al_map_get_or(m, k, d) { // preserves nil values when key is present
  if (!(m instanceof Map)) throw new TypeError("map-get-or: expected map");
  return m.has(k) ? m.get(k) : d;
}
const al_wrap = (x) => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/**
 * Build a field-tracked raw C-ABI struct/array region at byte offsets 0, 8, 16, ... (untagged pointer, po = 0).
 * Undeclared offsets read as secret fail-closed (`ms = t, cs = t`). Returns `(values c ptr-av)`.
 */
/** @param {XaiCfgMap} c @param {readonly unknown[]} fs @param {string} id */
function xctEntryCStruct(c, fs, id) {
  const [c2, m] = xctEntryCFields(c, fs, id, 0n, 0n, new Map());
  return [xctFldInit(mapPut(xctRgPut(c2, id, true, true, null, "obj"), "sspec", true), id, m), xctWithPo(xctMk(null, 0n, 0n, null, null, mapPut(new Map(), id, true), null), 0n)];
}

/** Populate field-map slots at 8-byte offsets `off` for raw C struct fields `fs`: `(values c slots)`. */
// local
/** @param {XaiCfgMap} c @param {readonly unknown[]} fs @param {string} id @param {bigint} off @param {bigint} k @param {XctAmap} m */
function xctEntryCFields(c, fs, id, off, k, m) {
  if ((fs === null)) {
    return [c, m];
  } else {
    const [c2, v] = xctEntryCField(c, head(fs), (id + "." + al_str(k)));
    return xctEntryCFields(c2, tail(fs), id, al_wrap((off + 8n)), al_wrap((k + 1n)), mapPut(m, off, v));
  }
}

/**
 * Abstract value of one raw C-struct field spec (`p` public i64, `x` secret i64, `b` borrowed secret raw buffer,
 * `B` borrowed public raw buffer, integer `N` exact public constant, or nested `c[...]`): `(values c av)`.
 */
// local
/** @param {XaiCfgMap} c @param {string} id */
function xctEntryCField(c, f, id) {
  if (pairp(f)) {
    return xctEntryCStruct(c, nth(1n, f), id);
  } else if (numberp(f)) {
    return [c, xctConst(f)];
  } else if (al_equal(f, "p")) {
    return [c, xctPub()];
  } else if (al_equal(f, "x")) {
    return [c, xctSec()];
  } else if (al_equal(f, "b")) {
    return xctEntryAv(c, "rawbuf-s", id, true);
  } else if (al_equal(f, "B")) {
    return xctEntryAv(c, "rawbuf-p", id, null);
  } else {
    return [c, xctTop()];
  }
}

/**
 * Level A transfer for `l.alloca (i N)`: creates a fresh field-tracked stack region whose unwritten bytes read as
 * secret (`ms = t, cs = t`, empty `fld` map) and returns an untagged public pointer at object position 0.
 */
/** @param {XaiCfgMap} c @param {string} dst @param {readonly unknown[]} args @returns {XaiCfgMap} */
function xctEvalAlloca(c, dst, args) {
  const n = (pairp(args) ? xctImm(head(args)) : null);
  const site = ((c.get("fn") ?? null) + "@al@" + dst);
  if (((n === null) || (n < 1n) || (n > 65536n))) {
    return xctViol(c, (xctWhere(c) + ": invalid l.alloca size (fail closed)"));
  } else {
    return xctDef(
      xctFldInit(xctRgPut(c, site, true, true, null, "obj"), site, new Map()),
      dst,
      xctWithPo(xctMk(null, 0n, 0n, null, null, mapPut(new Map(), site, true), null), 0n)
    );
  }
}

/** Byte width of an AIR-L vector type `(type (v T N))` or `(type (vec T N))`, or 0 (fail closed) when unrecognized. */
// local
/** @returns {bigint} */
function xctVtypeBytes(tform) {
  if ((pairp(tform) && al_equal(xavAirId(head(tform)), "type") && pairp(tail(tform)))) {
    const vt = head(tail(tform));
    const vk = (pairp(vt) ? xavAirId(head(vt)) : "");
    if ((pairp(vt) &&
      (al_equal(vk, "v") || al_equal(vk, "vec")) &&
      (xavListLen(vt) === 3n) &&
      numberp(nth(2n, vt)) &&
      (nth(2n, vt) > 0n))) {
      const el = xavAirId(nth(1n, vt));
      const eb = ((al_equal(el, "i8") || al_equal(el, "u8")) ? 1n : ((al_equal(el, "i16") || al_equal(el, "u16")) ? 2n : ((al_equal(el, "i32") || al_equal(el, "u32") || al_equal(el, "f32")) ? 4n : ((al_equal(el, "i64") ||
        al_equal(el, "u64") ||
        al_equal(el, "f64") ||
        al_equal(el, "val") ||
        al_equal(el, "ptr")) ? 8n : 0n))));
      if ((eb > 0n)) {
        return al_wrap((eb * nth(2n, vt)));
      } else {
        return 0n;
      }
    } else {
      return 0n;
    }
  } else {
    return 0n;
  }
}

/** Level A transfer for `v.load ((type V) base off)`: checks base & offset public, reads vector bytes using exact width. */
/** @param {XaiCfgMap} c @param {readonly unknown[]} dsts @param {readonly unknown[]} args @returns {XaiCfgMap} */
function xctEvalVload(c, dsts, args) {
  if ((xavListLen(args) < 3n)) {
    return xctViol(c, (xctWhere(c) + ": malformed v.load arity (fail closed)"));
  } else {
    const base = xctOpnd(c, nth(1n, args));
    const off = xctOpnd(c, nth(2n, args));
    const w = xctVtypeBytes(nth(0n, args));
    if ((!(al_truthy(xctAllP([base, off]))))) {
      return c;
    } else {
      const c1 = xctAddrCheck(c, "v.load", base, xctConst(0n), off);
      const raw = xctObjrel(base, xctDispOf(nth(2n, args)), null, null);
      const orel = ((w > 0n) ? xctOrelW(raw, w) : null);
      const [s, _fx] = xctRgReadLoop(c1, xctBaseIds(base), orel, null, true);
      return xctDefDsts(c1, dsts, xctMk(s, 0n, 0n, null, null, null, null));
    }
  }
}

/** Level A transfer for `v.store ((type V) base off val)`: checks base & offset public, joins val taint using exact width. */
/** @param {XaiCfgMap} c @param {readonly unknown[]} args @returns {XaiCfgMap} */
function xctEvalVstore(c, args) {
  if ((xavListLen(args) < 4n)) {
    return xctViol(c, (xctWhere(c) + ": malformed v.store arity (fail closed)"));
  } else {
    const base = xctOpnd(c, nth(1n, args));
    const off = xctOpnd(c, nth(2n, args));
    const val = xctOpnd(c, nth(3n, args));
    const w = xctVtypeBytes(nth(0n, args));
    if ((!(al_truthy(xctAllP([base, off, val]))))) {
      return c;
    } else {
      const c1 = xctAddrCheck(c, "v.store", base, xctConst(0n), off);
      const raw = xctObjrel(base, xctDispOf(nth(2n, args)), null, null);
      const orel = ((w > 0n) ? xctOrelW(raw, w) : null);
      return xctRgWriteLoop(c1, xctBaseIds(base), orel, xctStoreTaint(c1, val), null);
    }
  }
}

/**
 * Exact public-only summary for OS capability probes (`getenv`, `getauxval`) in `--ct-rt` mode only:
 * rejects any secret, stack, or unattributed pointer passed to `getenv`, and fails closed on every other symbol.
 */
/** @param {XaiCfgMap} c @param {string} name @param {readonly unknown[]} args @param {string} where */
function xctRtExtProbeApply(c, name, args, where) {
  if ((!(al_truthy((c.get("rt-mode") ?? null))))) {
    return [xctViol(c, (where + ": external C call " + name + " forbidden outside --ct-rt (fail closed)")), xctTop(), null];
  } else if (al_equal(name, "getenv")) {
    const a0 = xctArg(args, 0n);
    const c1 = xctNeedPub(c, a0, "name pointer passed to getenv", where);
    const c2 = ((!(xctSo(a0) === null)) ? xctViol(c1, (where + ": stack pointer passed to getenv (fail closed)")) : ((!al_truthy(xctZcAttrPtrP(a0))) ? xctViol(c1, (where + ": unattributed pointer passed to getenv (fail closed)")) : (al_truthy(xctReachSecretP(c1, a0)) ? xctViol(c1, (where + ": secret string content passed to getenv (fail closed)")) : c1)));
    return [c2, xctPtrAv("const", "obj"), true];
  } else if (al_equal(name, "getauxval")) {
    const a0 = xctArg(args, 0n);
    const c1 = xctNeedPub(c, a0, "type passed to getauxval", where);
    const c2 = (
      al_truthy(xctReachSecretP(c1, a0))
        ? xctViol(c1, (where + ": secret input passed to getauxval (fail closed)"))
        : c1
    );
    return [c2, xctPub(), true];
  } else {
    return [xctViol(c, (where + ": unaudited external C call " + name + " (fail closed)")), xctTop(), null];
  }
}

/** Level A transfer for `call.ext.raw ((sym NAME) (i nfixed) args...)` in `--ct-rt` mode. */
/** @param {XaiCfgMap} c @param {readonly unknown[]} dsts @param {readonly unknown[]} args @returns {XaiCfgMap} */
function xctEvalExtRaw(c, dsts, args) {
  const name = xctSymName(head(args));
  const avs = xctOpnds(c, tail(tail(args)));
  const where = xctWhere(c);
  if ((!al_truthy(xctAllP(avs)))) {
    return c;
  } else if ((name === null)) {
    return xctViol(c, (where + ": indirect call.ext.raw (fail closed)"));
  } else {
    const [c2, r, _h] = xctRtExtProbeApply(c, name, avs, where);
    return xctDefDsts(c2, dsts, r);
  }
}

/** True when every region in `rs` is attributed (not nil, not `"unk"`, not `"tcb"`). */
// local
/** @returns {boolean} */
function xctZcAttrPtrP(v) {
  const rs = xctRs(v);
  return (
    (!(rs === null))
      ? xavListAllP(
        ((id) => {
          return (al_bool((!(al_equal(id, "unk")))) && al_bool((!(al_equal(id, "tcb")))));
        }),
        mapKeys(rs)
      )
      : null
  );
}

/** Read exact aligned 8-byte `ctx` slot `off` from `ids`, verifying it exists in `fld` and is public: `(values c av ok)`. */
// local
/** @param {XaiCfgMap} c @param {XaiStrList} ids @param {bigint} off @param {string} name @param {string} where */
function xctZcCtxWord(c, ids, off, name, where) {
  const fv = xctFldLoad(c, ids, off, 8n);
  if ((fv === null)) {
    return [xctViol(
      c,
      (where + ": unverified or missing ctx[" + al_str(off) + "] word passed to " + name + " (fail closed)")
    ), xctTop(), null];
  } else if (al_truthy(xctS(fv))) {
    return [xctViol(
      c,
      (where + ": secret ctx[" + al_str(off) + "] metadata word passed to " + name + " (fail closed)")
    ), fv, null];
  } else {
    return [c, fv, true];
  }
}

/** Verify all `offs` in `ctx` are present and public, returning `(values c words-map ok)`. */
// local
/** @param {XaiCfgMap} c @param {XaiStrList} ids @param {readonly unknown[]} offs @param {string} name @param {string} where @param {XctAmap} wm @param {boolean} ok */
function xctZcCtxCheck(c, ids, offs, name, where, wm, ok) {
  if ((offs === null)) {
    return [c, wm, ok];
  } else {
    const [c1, v, wok] = xctZcCtxWord(c, ids, head(offs), name, where);
    return xctZcCtxCheck(c1, ids, tail(offs), name, where, mapPut(wm, head(offs), v), (al_truthy(ok) ? wok : null));
  }
}

/**
 * True when `fn` is one of the 5 audited `--ct-rt` HW AEAD open wrappers whose HW leaf already discharged the
 * single `--ct-leaf`-audited MAC verdict branch.
 */
// local
/** @param {string} fn @returns {boolean} */
function xctZcHwOpenOwnerP(fn) {
  return (
    al_equal(fn, "rt_zc_aes_gcm_open_k") ||
    (
      al_equal(fn, "rt_zc_aes128_gcm_open_ctx") ||
      (
        al_equal(fn, "rt_zc_aes256_gcm_open_ctx") ||
        (al_equal(fn, "rt_zc_cc_aead_hw") || al_equal(fn, "rt_zc_chacha20_poly1305_open_ctx"))
      )
    )
  );
}

/** Fail-closed `l.alloca` size check for a buffer pointer `pv` accessed for up to `nbytes` bytes: returns error suffix or nil. */
// local
/** @param {XaiCfgMap} c @param {string} role @param {string} name @returns {(string | null)} */
function xctZcBufAllocaErr(c, pv, nbytes, role, name) {
  const alsz = (c.get("alsz") ?? null);
  if (((alsz === null) || (xctRs(pv) === null))) {
    return null;
  } else {
    const po = xctPo(pv);
    const lo = xctPoLb(po);
    const hi = xctPoUb(po);
    return xavListFold(
      ((acc, id) => {
        if ((!(acc === null))) {
          return acc;
        } else {
          const sz = (alsz.get(id) ?? null);
          if ((!numberp(sz))) {
            return null;
          } else if (((!numberp(lo)) ||
            (!numberp(hi)) ||
            (lo < 0n) ||
            (!numberp(nbytes)) ||
            (nbytes < 0n) ||
            (al_wrap((hi + nbytes)) > sz))) {
            return (role + " buffer into l.alloca region " + id + " (size " + al_str(sz) + ") not proven in-bounds in " + name + " (fail closed)");
          } else {
            return null;
          }
        }
      }),
      null,
      mapKeys(xctRs(pv))
    );
  }
}

/**
 * Exact CT summary for the `--ct-leaf`-audited GCM HW leaves (`rt_aead_aes128_gcm_hw`, `rt_aead_aes256_gcm_hw`) and
 * ChaCha20-Poly1305 HW leaves (`rt_aead_chacha20_avx2`, `rt_aead_chacha20_avx512`) in `--ct-rt` mode only.
 * Requires `ctx` public, attributed, at `po = 0`, every metadata word exact & public, `isdec` known 0 or 1, exact
 * fast-path zero aux slots, attributed and `alloca`-bounded `outp`/`tagp`/`ctx`, joins input taints into `outp`
 * (and `tagp` on seal), returns public 1 on seal, and returns secret `{0, 1}` on open unless explicitly declassified
 * or inside an audited `--ct-rt` HW open wrapper.
 */
/** @param {XaiCfgMap} c @param {boolean} gcmP @param {string} name @param {readonly unknown[]} args @param {string} where */
function xctRtZcAeadHw(c, gcmP, name, args, where) {
  const ctx = xctArg(args, 0n);
  const c1 = xctNeedPub(c, ctx, ("ctx pointer passed to " + name), where);
  const ctxOk = (al_equal(xctPo(ctx), 0n) ? xctZcAttrPtrP(ctx) : null);
  const ctxSz = (al_truthy(gcmP) ? 112n : 88n);
  const ctxAe = (al_truthy(ctxOk) ? xctZcBufAllocaErr(c1, ctx, ctxSz, "ctx", name) : null);
  const c2 = ((!al_truthy(ctxOk)) ? xctViol(c1, (where + ": unattributed or misaligned ctx passed to " + name + " (fail closed)")) : ((!(ctxAe === null)) ? xctViol(c1, (where + ": " + ctxAe)) : c1));
  const offs = (
    al_truthy(gcmP)
      ? [0n, 8n, 16n, 24n, 32n, 40n, 48n, 56n, 64n, 72n, 80n, 88n, 96n, 104n]
      : [0n, 8n, 16n, 24n, 32n, 40n, 48n, 56n, 64n, 72n, 80n]
  );
  if (((!al_truthy(ctxOk)) || (!(ctxAe === null)))) {
    return [c2, xctSec()];
  } else {
    const [c3, wm, ok] = xctZcCtxCheck(c2, xctBaseIds(ctx), offs, name, where, new Map(), true);
    if ((!al_truthy(ok))) {
      return [c3, xctSec()];
    } else {
      const kp = (wm.get(0n) ?? null);
      const np = (wm.get(8n) ?? null);
      const ap = (wm.get(16n) ?? null);
      const inp = (wm.get(32n) ?? null);
      const ilen = (wm.get(40n) ?? null);
      const outp = (wm.get(48n) ?? null);
      const tagp = (wm.get(56n) ?? null);
      const isdec = (wm.get(64n) ?? null);
      const decKnown = (
        al_truthy(xctKnownP(isdec))
          ? (al_bool((xctKo(isdec) === 0n)) || al_bool((xctKo(isdec) === 1n)))
          : null
      );
      const fastOk = (
        al_truthy(gcmP)
          ? (
            al_truthy(xctKnownP((wm.get(88n) ?? null)))
              ? (
                (xctKo((wm.get(88n) ?? null)) === 0n)
                  ? (
                    al_truthy(xctKnownP((wm.get(96n) ?? null)))
                      ? (
                        (xctKo((wm.get(96n) ?? null)) === 0n)
                          ? (
                            al_truthy(xctKnownP((wm.get(104n) ?? null)))
                              ? al_bool((xctKo((wm.get(104n) ?? null)) === 0n))
                              : null
                          )
                          : null
                      )
                      : null
                  )
                  : null
              )
              : null
          )
          : (
            al_truthy(xctKnownP((wm.get(72n) ?? null)))
              ? al_bool((xctKo((wm.get(72n) ?? null)) === 0n))
              : null
          )
      );
      const c4a = (
        al_truthy(decKnown)
          ? c3
          : xctViol(
            c3,
            (where + ": non-constant or out-of-range isdec in ctx passed to " + name + " (fail closed)")
          )
      );
      const c4 = (
        al_truthy(fastOk)
          ? c4a
          : xctViol(
            c4a,
            (where + ": non-zero auxiliary ctx slot outside exact ZC fast path in " + name + " (fail closed)")
          )
      );
      const dstOk = (al_truthy(xctZcAttrPtrP(outp)) ? xctZcAttrPtrP(tagp) : null);
      const outAe = xctZcBufAllocaErr(c4, outp, (al_truthy(xctKnownP(ilen)) ? xctKo(ilen) : null), "out", name);
      const tagAe = xctZcBufAllocaErr(c4, tagp, 16n, "tag", name);
      const c5 = ((!al_truthy(dstOk)) ? xctViol(c4, (where + ": unattributed out/tag pointer in ctx passed to " + name + " (fail closed)")) : ((!(outAe === null)) ? xctViol(c4, (where + ": " + outAe)) : ((!(tagAe === null)) ? xctViol(c4, (where + ": " + tagAe)) : c4)));
      const inIds = append(
        xctBaseIds(kp),
        append(xctBaseIds(np), append(xctBaseIds(ap), append(xctBaseIds(inp), xctBaseIds(tagp))))
      );
      const [cs, _cfx] = xctRgReadLoop(c5, inIds, null, null, true);
      const c6 = xctRgWriteLoop(c5, xctBaseIds(outp), null, cs, null);
      const openOnly = (al_truthy(decKnown) ? al_bool((xctKo(isdec) === 1n)) : null);
      const c7 = (al_truthy(openOnly) ? c6 : xctRgWriteLoop(c6, xctBaseIds(tagp), null, cs, null));
      const fn = (c.get("fn") ?? null);
      const pubOpen = (
        al_truthy(openOnly)
          ? al_or(
            xctDeclassP(c, fn),
            () => (al_truthy((c.get("rt-mode") ?? null)) ? xctZcHwOpenOwnerP(fn) : null)
          )
          : null
      );
      const ret = ((al_truthy(decKnown) && (xctKo(isdec) === 0n)) ? xctConst(1n) : (al_truthy(pubOpen) ? xctMk(null, 65534n, 0n, true, true, null, null) : xctMk(true, 65534n, 0n, true, true, null, null)));
      return [c7, ret];
    }
  }
}

/**
 * Exact CT summary for `--ct-leaf`-audited void leaf `rt_sha256_blocks_shani(st, blk, nblks)` (`--ct-rt` only):
 * requires all 3 args public, `st` attributed and `alloca`-bounded; joins `st` + `blk` taints into `st`.
 * Returns `(xct-sec)` because the void leaf leaves `rax`/`x0` unmodified (preventing laundering and branch pruning).
 */
/** @param {XaiCfgMap} c @param {string} name @param {readonly unknown[]} args @param {string} where */
function xctRtZcShani(c, name, args, where) {
  const st = xctArg(args, 0n);
  const blk = xctArg(args, 1n);
  const nblks = xctArg(args, 2n);
  const c1 = xctNeedPub(
    xctNeedPub(
      xctNeedPub(c, st, ("state pointer passed to " + name), where),
      blk,
      ("block pointer passed to " + name),
      where
    ),
    nblks,
    ("block count passed to " + name),
    where
  );
  const stOk = xctZcAttrPtrP(st);
  const stAe = (al_truthy(stOk) ? xctZcBufAllocaErr(c1, st, 32n, "state", name) : null);
  const blkAe = xctZcBufAllocaErr(c1, blk, (al_truthy(xctKnownP(nblks)) ? al_wrap((xctKo(nblks) * 64n)) : null), "block", name);
  const c2 = ((!al_truthy(stOk)) ? xctViol(c1, (where + ": unattributed state pointer passed to " + name + " (fail closed)")) : ((!(stAe === null)) ? xctViol(c1, (where + ": " + stAe)) : ((!(blkAe === null)) ? xctViol(c1, (where + ": " + blkAe)) : c1)));
  const [cs, _cfx] = xctRgReadLoop(c2, append(xctBaseIds(st), xctBaseIds(blk)), null, null, true);
  return [xctRgWriteLoop(c2, xctBaseIds(st), null, cs, null), xctSec()];
}

/**
 * Conservatively record an arbitrary raw-pointer secret write from `rt_ffi_zc_*`: kills every field-tracked
 * slot and taints every non-TCB heap/global/borrowed-buffer region in `c["store"]` without poisoning `TCB[504]`
 * stack guards or `TCB[512..]` extra-argument spill words.
 */
// local
/** @param {XaiCfgMap} c @returns {XaiCfgMap} */
function xctZcFfiTaintMem(c) {
  const c1 = xavListFold(
    ((acc, id) => {
      return xctFldKill(acc, id);
    }),
    c,
    mapKeys((c.get("fld") ?? null))
  );
  return xavListFold(
    ((acc, id) => {
      if (al_equal(id, "tcb")) {
        return acc;
      } else {
        return xctRgPut(xctMarkDhdr(acc, id), id, true, true, null, "obj");
      }
    }),
    c1,
    mapKeys((c1.get("store") ?? null))
  );
}

/**
 * Exact CT summary for the 8 boxed `!ffi` zero-copy crypto builtins (`rt_ffi_zc_*`):
 * requires all 4 / 6 / 12 boxed `(ptr, len)` arguments public (never secret pointers or secret lengths), conservatively
 * applies an unattributed secret memory write over all non-TCB heap/global/buffer regions (killing all `fld` slots),
 * and returns a secret fixnum on `*_open` unless explicitly `--ct-declassify`'d.
 */
/** @param {XaiCfgMap} c @param {string} name @param {readonly unknown[]} args @param {string} where */
function xctRtZcFfi(c, name, args, where) {
  const n = (al_equal(name, "rt_ffi_zc_sha256") ? 4n : (al_equal(name, "rt_ffi_zc_hmac_sha256") ? 6n : 12n));
  const c1 = (
    (xavListLen(args) < n)
      ? xctViol(c, (where + ": missing arguments to " + name + " (fail closed)"))
      : xctRtZcFfiChk(c, args, 0n, n, name, where)
  );
  const c2 = xctZcFfiTaintMem(c1);
  const openP = xavStrEndsWithP(name, "_open");
  const secRet = (al_truthy(openP) ? al_bool((!(al_truthy(xctDeclassP(c, (c.get("fn") ?? null)))))) : null);
  return [c2, xctFixnumAv(secRet)];
}

/** Check that boxed arguments `i..n-1` of `rt_ffi_zc_*` are public values carrying no secret pointer targets. */
// local
/** @param {XaiCfgMap} c @param {readonly unknown[]} args @param {bigint} i @param {bigint} n @param {string} name @param {string} where @returns {XaiCfgMap} */
function xctRtZcFfiChk(c, args, i, n, name, where) {
  if ((i >= n)) {
    return c;
  } else {
    const v = xctArg(args, i);
    const c1 = xctNeedPub(c, v, ("argument #" + al_str(i) + " passed to " + name), where);
    const c2 = (
      ((!(xctRs(v) === null)) && al_truthy(xctReachSecretP(c1, v)))
        ? xctViol(
          c1,
          (where + ": argument #" + al_str(i) + " reaching secret heap data passed to " + name + " (fail closed)")
        )
        : c1
    );
    return xctRtZcFfiChk(c2, args, al_wrap((i + 1n)), n, name, where);
  }
}

/** Number of extra arguments spilled to TCB `[512 + 8*k]` for a runtime helper on `arch` ("x64": >6, "a64": >8). */
/** @param {string} name @param {string} arch @returns {bigint} */
function xcbRtExtraArgN(name, arch) {
  const kind = xctRtKind(name);
  const nreg = xcbNreg(arch);
  if (al_equal(kind, "sslot-quic-seal")) {
    if ((nreg < 8n)) {
      return al_wrap((8n - nreg));
    } else {
      return 0n;
    }
  } else if ((al_equal(kind, "argon2-fill") ||
    al_equal(kind, "sslot-seal-into") ||
    al_equal(kind, "sslot-open-into") ||
    al_equal(kind, "sslot-quic-open"))) {
    if ((nreg < 7n)) {
      return al_wrap((7n - nreg));
    } else {
      return 0n;
    }
  } else if (al_equal(kind, "zc-ffi-aead")) {
    return al_wrap((12n - nreg));
  } else {
    return 0n;
  }
}

/** Load `k` extra arguments from TCB `[512 + 8*i]` (`i = 0..k-1`), appending them onto `acc`: `(values c args)`. */
/** @param {XaiCfgMap} c @param {bigint} i @param {bigint} k @param {string} where @param {readonly unknown[]} acc */
function xcbRtLoadExtra(c, st, i, k, where, acc) {
  if ((i >= k)) {
    return [c, xavAppendFast(acc, null)];
  } else {
    const [c1, v] = xcbTcPathLoad(c, st, al_wrap((512n + al_wrap((8n * i)))), where);
    return xcbRtLoadExtra(c1, st, al_wrap((i + 1n)), k, where, xavAppendFast(acc, [v]));
  }
}

/** Scan AIR-L function form `f` for all `(l.alloca (i N))` sizes (16-byte aligned), in block/instruction order. */
// local
/** @returns {readonly unknown[]} */
function xcbScanAllocaBlks(bs, acc) {
  if ((bs === null)) {
    return reverse(acc);
  } else {
    const b = head(bs);
    if ((pairp(b) && al_equal(xavAirId(head(b)), "block") && (xavListLen(b) >= 4n))) {
      return xcbScanAllocaBlks(tail(bs), xcbScanAllocaInsts(tail(tail(tail(b))), acc));
    } else {
      return xcbScanAllocaBlks(tail(bs), acc);
    }
  }
}

/** Scan one block's forms for `l.alloca (i N)` instructions, consing 16-byte aligned sizes onto `acc`. */
// local
/** @returns {readonly unknown[]} */
function xcbScanAllocaInsts(forms, acc) {
  if ((!pairp(forms))) {
    return acc;
  } else {
    const [ok, p, _err] = xavAirParseInst(head(forms));
    if ((al_truthy(ok) && al_equal(nth(1n, p), "l.alloca") && pairp(nth(2n, p)))) {
      const n = xctImm(head(nth(2n, p)));
      if (((!(n === null)) && (n > 0n))) {
        return xcbScanAllocaInsts(tail(forms), cons((al_wrap((n + 15n)) & -16n), acc));
      } else {
        return xcbScanAllocaInsts(tail(forms), acc);
      }
    } else {
      return xcbScanAllocaInsts(tail(forms), acc);
    }
  }
}

/** Scan AIR-L blocks for the maximum call argument count (to compute exact Tier-2 outgoing stack area `t2-out`). */
// local
/** @param {bigint} mx @returns {bigint} */
function xcbScanMaxCallBlks(bs, mx) {
  if ((bs === null)) {
    return mx;
  } else {
    const b = head(bs);
    if ((pairp(b) && al_equal(xavAirId(head(b)), "block") && (xavListLen(b) >= 4n))) {
      return xcbScanMaxCallBlks(tail(bs), xcbScanMaxCallInsts(tail(tail(tail(b))), mx));
    } else {
      return xcbScanMaxCallBlks(tail(bs), mx);
    }
  }
}

/** Scan one AIR-L block's instructions for maximum call argument count. */
// local
/** @param {bigint} mx @returns {bigint} */
function xcbScanMaxCallInsts(forms, mx) {
  if ((!pairp(forms))) {
    return mx;
  } else {
    const [ok, p, _err] = xavAirParseInst(head(forms));
    const op = (al_truthy(ok) ? nth(1n, p) : "");
    const na = ((al_equal(op, "call") ||
      al_equal(op, "call.rt") ||
      al_equal(op, "call.dir") ||
      al_equal(op, "call.ind") ||
      al_equal(op, "tailcall") ||
      al_equal(op, "tailcall.dir")) ? al_wrap((xavListLen(nth(2n, p)) - 1n)) : 0n);
    return xcbScanMaxCallInsts(tail(forms), ((na > mx) ? na : mx));
  }
}

/** Verify the MIR function prologue's actual stack-pointer reservation below `fp`, returning exact byte size or -1. */
// local
/** @param {boolean} a64P @returns {bigint} */
function xcbProlFrameSz(iv, a64P) {
  const n = al_len(iv);
  if (al_truthy(a64P)) {
    if (((n >= 3n) &&
      pairp(al_at(iv, 1n)) &&
      al_eq(head(al_at(iv, 1n)), sym("stp-pre")) &&
      al_equal(nth(1n, al_at(iv, 1n)), 29n) &&
      al_equal(nth(2n, al_at(iv, 1n)), 30n) &&
      pairp(al_at(iv, 2n)) &&
      al_eq(head(al_at(iv, 2n)), sym("mov-rr")) &&
      al_equal(nth(1n, al_at(iv, 2n)), 29n) &&
      al_equal(nth(2n, al_at(iv, 2n)), 31n))) {
      return xcbProlA64Loop(iv, 3n, n, 0n);
    } else {
      return -1n;
    }
  } else if (((n >= 3n) &&
    pairp(al_at(iv, 1n)) &&
    al_equal(nth(0n, al_at(iv, 1n)), 18n) &&
    al_equal(nth(1n, al_at(iv, 1n)), 5n) &&
    pairp(al_at(iv, 2n)) &&
    al_equal(nth(0n, al_at(iv, 2n)), 1n) &&
    al_equal(nth(1n, al_at(iv, 2n)), 5n) &&
    al_equal(nth(2n, al_at(iv, 2n)), 4n))) {
    return xcbProlX64Loop(iv, 3n, n, 0n);
  } else {
    return -1n;
  }
}

/** Accumulate x86-64 prologue `push imm` (`op 20`) / `sub rsp, k` (`op 12`) reservation after `mov rbp, rsp`. */
// local
/** @param {bigint} i @param {bigint} n @param {bigint} acc @returns {bigint} */
function xcbProlX64Loop(iv, i, n, acc) {
  if (((i >= n) || (i > 8n))) {
    return acc;
  } else {
    const ins = al_at(iv, i);
    if ((pairp(ins) && al_equal(nth(0n, ins), 20n) && (xavListLen(ins) === 2n))) {
      return xcbProlX64Loop(iv, al_wrap((i + 1n)), n, al_wrap((acc + 8n)));
    } else if ((pairp(ins) &&
      al_equal(nth(0n, ins), 12n) &&
      (xavListLen(ins) === 3n) &&
      al_equal(nth(1n, ins), 4n) &&
      numberp(nth(2n, ins)) &&
      (nth(2n, ins) >= 0n))) {
      return xcbProlX64Loop(iv, al_wrap((i + 1n)), n, al_wrap((acc + nth(2n, ins))));
    } else {
      return acc;
    }
  }
}

/** Accumulate AArch64 prologue `sub-i`/`sub-i12 sp, sp, k` reservation after `mov x29, sp`. */
// local
/** @param {bigint} i @param {bigint} n @param {bigint} acc @returns {bigint} */
function xcbProlA64Loop(iv, i, n, acc) {
  if (((i >= n) || (i > 8n))) {
    return acc;
  } else {
    const ins = al_at(iv, i);
    if ((pairp(ins) &&
      al_eq(head(ins), sym("sub-i")) &&
      (xavListLen(ins) === 4n) &&
      al_equal(nth(1n, ins), 31n) &&
      al_equal(nth(2n, ins), 31n) &&
      numberp(nth(3n, ins)) &&
      (nth(3n, ins) >= 0n))) {
      return xcbProlA64Loop(iv, al_wrap((i + 1n)), n, al_wrap((acc + nth(3n, ins))));
    } else if ((pairp(ins) &&
      al_eq(head(ins), sym("sub-i12")) &&
      (xavListLen(ins) === 4n) &&
      al_equal(nth(1n, ins), 31n) &&
      al_equal(nth(2n, ins), 31n) &&
      numberp(nth(3n, ins)) &&
      (nth(3n, ins) >= 0n))) {
      return xcbProlA64Loop(iv, al_wrap((i + 1n)), n, al_wrap((acc + al_wrap((nth(3n, ins) * 4096n)))));
    } else {
      return acc;
    }
  }
}

/**
 * Build per-function `l.alloca` map `entry_sp_off -> size` and `altop` boundary for `--ct-rt` MIR function `lbl`:
 * verifies the MIR prologue's actual stack reservation equals `tot` and accounts for Tier-2 outgoing stack args.
 * Returns `(values almap altop)` (both nil on mismatch, when `rt-mode` is off, or when the function has no `l.alloca`).
 */
/** @param {XaiCfgMap} c @param {string} lbl @param {bigint} tot */
function xcbBuildAllocaMap(c, lbl, tot, iv) {
  if ((!(al_truthy((c.get("rt-mode") ?? null))))) {
    return [null, null];
  } else {
    const fname = al_map_get_or((c.get("mnames") ?? null), lbl, lbl);
    const afn = ((c.get("afns") ?? null).get(fname) ?? null);
    const sizes = (
      (pairp(afn) && (xavListLen(afn) >= 4n))
        ? xcbScanAllocaBlks(tail(tail(tail(afn))), null)
        : null
    );
    if ((sizes === null)) {
      return [null, null];
    } else {
      const a64P = al_equal((c.get("arch") ?? null), "a64");
      const prol = xcbProlFrameSz(iv, a64P);
      if (((tot <= 0n) || (!(prol === tot)))) {
        return [null, null];
      } else {
        const fpOff = (al_truthy(a64P) ? -16n : -8n);
        const nreg = (al_truthy(a64P) ? 8n : 6n);
        const mxa = xcbScanMaxCallBlks(tail(tail(tail(afn))), 0n);
        const extra = ((mxa > nreg) ? al_wrap((mxa - nreg)) : 0n);
        const t2Out = ((extra > 0n) ? (al_wrap((al_wrap((extra * 8n)) + 15n)) & -16n) : 0n);
        const base = al_wrap((fpOff - al_wrap((tot - t2Out))));
        if ((t2Out > tot)) {
          return [null, null];
        } else {
          return xcbBuildAllocaLoop(sizes, base, fpOff, new Map());
        }
      }
    }
  }
}

/** Accumulate `(lo -> size)` entries from `cur` upward; fails closed (`nil`) if allocas would exceed `fp-off`. */
// local
/** @param {readonly unknown[]} sizes @param {bigint} cur @param {bigint} fpOff @param {XctAmap} m */
function xcbBuildAllocaLoop(sizes, cur, fpOff, m) {
  if ((sizes === null)) {
    if ((cur <= fpOff)) {
      return [m, cur];
    } else {
      return [null, null];
    }
  } else {
    const sz = head(sizes);
    return xcbBuildAllocaLoop(tail(sizes), al_wrap((cur + sz)), fpOff, mapPut(m, cur, sz));
  }
}

/**
 * Check whether computing `so + disp` into a non-SP register in `--ct-rt` mode materializes an exact `l.alloca`
 * buffer base from `c["almap"]`: returns `(values c av)` when matched, else `(values c nil)`.
 */
/** @param {XaiCfgMap} c @param {bigint} disp */
function xcbTryAllocaMat(c, base, disp) {
  const almap = (c.get("almap") ?? null);
  const so = xctSo(base);
  if (((almap === null) || (so === null))) {
    return [c, null];
  } else {
    const eff = xcbFxAdd(so, disp);
    const sz = ((eff === null) ? null : (almap.get(eff) ?? null));
    if ((sz === null)) {
      return [c, null];
    } else {
      const id = ("al:" + (c.get("fn") ?? null) + "@" + al_str(eff));
      const c1 = xctFldInit(xctRgPut(c, id, true, true, null, "obj"), id, new Map());
      const c2 = mapPut(c1, "alsz", mapPut(al_map_get_or(c1, "alsz", new Map()), id, sz));
      return [c2, xctWithPo(xctMk(null, 0n, 0n, null, null, mapPut(new Map(), id, true), null), 0n)];
    }
  }
}

/**
 * Sound bounds check on an access `[ab + disp (+ ix*sc)]` of width `w` when `ids` includes any `al:...` region.
 * Evaluates raw `raw-orel` (before `xct-orel-w`) and indexed offsets: returns `(values oerr widen-p)` where `oerr`
 * flags a provably out-of-bounds constant access and `widen-p` flags an unproved dynamic/indexed access that must
 * conservatively widen across all `al:...` regions and active stack slots.
 */
/** @param {XaiCfgMap} c @param {XaiStrList} ids @param {bigint} ix @param {bigint} sc @param {bigint} disp @param {bigint} w */
function xcbAllocaAccessCheck(c, ids, ab, ix, ixv, sc, disp, rawOrel, w) {
  const alsz = (c.get("alsz") ?? null);
  if (((alsz === null) ||
    (!(al_truthy(xavListAnyP(
      ((id) => {
        return al_bool(alsz.has(id));
      }),
      ids
    )))))) {
    return [null, null];
  } else {
    const po = xctPo(ab);
    const exactOff = (((ix < 0n) && numberp(rawOrel)) ? rawOrel : (((ix >= 0n) && numberp(po) && (!(ixv === null)) && al_truthy(xctKnownP(ixv))) ? (() => {
      const k = xctKo(ixv);
      const p1 = xcbFxAdd(po, disp);
      if (((p1 === null) || (k < 0n) || (k > 67108864n))) {
        return null;
      } else {
        return xcbFxAdd(p1, al_wrap((k * sc)));
      }
    })() : null));
    const bndHi = ((!(exactOff === null)) ? null : (((ix < 0n) && pairp(rawOrel) && numberp(tail(rawOrel)) && (head(rawOrel) >= 0n)) ? xcbFxAdd(tail(rawOrel), w) : (((ix >= 0n) &&
      numberp(xctPoLb(po)) &&
      numberp(xctPoUb(po)) &&
      (!(ixv === null)) &&
      al_truthy(xctNn(ixv)) &&
      numberp(xctMaxOf(ixv)) &&
      (xctMaxOf(ixv) <= 67108864n)) ? (() => {
      const lo1 = xcbFxAdd(xctPoLb(po), disp);
      const hi1 = xcbFxAdd(xctPoUb(po), disp);
      if (((!(lo1 === null)) && (lo1 >= 0n) && (!(hi1 === null)))) {
        return xcbFxAdd(hi1, al_wrap((al_wrap((xctMaxOf(ixv) * sc)) + w)));
      } else {
        return null;
      }
    })() : null)));
    return xcbAllocaChkIds(alsz, ids, exactOff, bndHi, w, null, null);
  }
}

/** Fold helper for `xcb-alloca-access-check` over `ids`: `(values oerr widen-p)`. */
// local
/** @param {XaiStrList} ids @param {bigint} w @param {boolean} widen */
function xcbAllocaChkIds(alsz, ids, exactOff, bndHi, w, oerr, widen) {
  if ((ids === null)) {
    return [oerr, widen];
  } else {
    const id = head(ids);
    const sz = (alsz.get(id) ?? null);
    if ((!numberp(sz))) {
      return xcbAllocaChkIds(alsz, tail(ids), exactOff, bndHi, w, oerr, widen);
    } else if (numberp(exactOff)) {
      if (((exactOff < 0n) || (al_wrap((exactOff + w)) > sz))) {
        return [("out-of-bounds access [" + al_str(exactOff) + ".." + al_str(al_wrap((exactOff + w))) + ") on l.alloca region " + id + " (size " + al_str(sz) + ") (fail closed)"), true];
      } else {
        return xcbAllocaChkIds(alsz, tail(ids), exactOff, bndHi, w, oerr, widen);
      }
    } else if ((numberp(bndHi) && (bndHi <= sz))) {
      return xcbAllocaChkIds(alsz, tail(ids), exactOff, bndHi, w, oerr, widen);
    } else {
      return xcbAllocaChkIds(alsz, tail(ids), exactOff, bndHi, w, oerr, true);
    }
  }
}

/** Return all `al:...` region ids in `c["alsz"]` appended onto `ids` (for conservative dynamic-offset widening). */
/** @param {XaiCfgMap} c @param {XaiStrList} ids @returns {XaiStrList} */
function xcbAllocaAllIds(c, ids) {
  const alsz = (c.get("alsz") ?? null);
  if ((alsz === null)) {
    return ids;
  } else {
    return append(mapKeys(alsz), ids);
  }
}

/** True when any tracked active stack slot in `st` holds a secret value (used when widening an unproved dynamic `al:` load). */
/** @returns {boolean} */
function xcbAnyStackSecP(st) {
  return xavListAnyP(
    ((a) => {
      return xctS(((al_at(st, 2n)).get(a) ?? null));
    }),
    mapKeys(al_at(st, 2n))
  );
}

/** Fail-closed disjointness check on a direct stack access `[off, off + w)` in a function with `l.alloca` buffers. */
/** @param {XaiCfgMap} c @param {bigint} off @param {bigint} w @returns {(string | null)} */
function xcbAllocaSpillErr(c, off, w) {
  const altop = (c.get("altop") ?? null);
  if ((numberp(altop) && (off < altop))) {
    return ("direct stack spill [" + al_str(off) + ".." + al_str(al_wrap((off + w))) + ") overlaps l.alloca area below " + al_str(altop) + " (fail closed)");
  } else {
    return null;
  }
}

/** Level B x86-64 MIR transfer for opcodes 54 (`rep movsb`), 55 (`rep movsq`), and 73 (`lock xchg [b+disp], r`). */
/** @param {XaiCfgMap} c @param {bigint} idx */
function xcbStepZcOps(c, st, ins, idx) {
  const op = nth(0n, ins);
  const al = xavListLen(ins);
  if (((op === 54n) || (op === 55n))) {
    if ((!(al === 1n))) {
      return [xctViol(c, (xcbWhere(c, idx) + ": malformed rep movs arity (fail closed)")), st, 3n, null];
    } else {
      const dv = xcbReg(st, 7n);
      const sv = xcbReg(st, 6n);
      const cv = xcbReg(st, 1n);
      const step = ((op === 55n) ? 8n : 1n);
      const nbytes = (al_truthy(xctKnownP(cv)) ? al_wrap((xctKo(cv) * step)) : ((al_truthy(xctNn(cv)) && numberp(xctMaxOf(cv)) && (xctMaxOf(cv) <= 67108864n)) ? al_wrap((xctMaxOf(cv) * step)) : null));
      const where = xcbWhere(c, idx);
      const c1 = xctNeedPub(
        xctNeedPub(
          xctNeedPub(c, dv, "destination pointer in rep movs", where),
          sv,
          "source pointer in rep movs",
          where
        ),
        cv,
        "count in rep movs",
        where
      );
      const tcHit = al_or(xcaTcP(dv), () => xcaTcP(sv));
      const dAe = xctZcBufAllocaErr(c1, dv, nbytes, "destination", "rep movs");
      const sAe = xctZcBufAllocaErr(c1, sv, nbytes, "source", "rep movs");
      const c2 = (al_truthy(tcHit) ? xctViol(c1, (where + ": rep movs through TCB pointer (fail closed)")) : ((!(xctSo(dv) === null)) ? xctViol(c1, (where + ": rep movs into unpartitioned stack frame (fail closed)")) : ((!(xctSo(sv) === null)) ? xctViol(c1, (where + ": rep movs from unpartitioned stack frame (fail closed)")) : ((!(dAe === null)) ? xctViol(c1, (where + ": " + dAe)) : ((!(sAe === null)) ? xctViol(c1, (where + ": " + sAe)) : c1)))));
      const [rs0, _rfx] = xctRgReadLoop(
  c2,
  ((sAe === null) ? xctBaseIds(sv) : xcbAllocaAllIds(c2, xctBaseIds(sv))),
  null,
  null,
  true
);
      const rs = (al_truthy(rs0) ? rs0 : ((!(sAe === null)) ? xcbAnyStackSecP(st) : null));
      const dids0 = xctBaseIds(dv);
      const unkD = (
        al_truthy(tcHit)
          ? tcHit
          : (
            (!(dAe === null))
              ? true
              : xavListAnyP(
                ((id) => {
                  return al_equal(id, "unk");
                }),
                dids0
              )
          )
      );
      const dids = ((!(dAe === null)) ? cons("unk", xcbAllocaAllIds(c2, dids0)) : (al_truthy(tcHit) ? cons("unk", dids0) : dids0));
      const c3 = xctRgWriteLoop(c2, dids, null, rs, null);
      const ndv = xctMk(xctS(dv), 0n, 0n, null, null, xctMemRs(dv), null);
      const nsv = xctMk(xctS(sv), 0n, 0n, null, null, xctMemRs(sv), null);
      const st1 = xcbSet(xcbSet(xcbSet(st, 1n, xctConst(0n)), 7n, ndv), 6n, nsv);
      if (al_truthy(unkD)) {
        const [c4, st4] = xcbUnkStore(c3, st1, xctMk(rs, 0n, 0n, null, null, xctUnkRs(), null));
        return [c4, st4, 0n, null];
      } else {
        return [c3, st1, 0n, null];
      }
    }
  } else if ((op === 73n)) {
    if ((!((al === 4n) &&
      al_truthy(xavRegOkP(nth(1n, ins))) &&
      al_truthy(xavI32OkP(nth(2n, ins))) &&
      al_truthy(xavRegOkP(nth(3n, ins)))))) {
      return [xctViol(c, (xcbWhere(c, idx) + ": invalid operand in lock xchg (fail closed)")), st, 3n, null];
    } else {
      const b = nth(1n, ins);
      const disp = nth(2n, ins);
      const r = nth(3n, ins);
      const [c1, old] = xcbLoad(c, st, b, -1n, disp, 8n, null, idx);
      const [c2, st2] = xcbStore(c1, st, b, -1n, disp, 8n, xcbReg(st, r), idx);
      return [c2, xcbSetVn(st2, r, old, xcbFresh(idx)), 0n, null];
    }
  } else {
    return [xctViol(c, (xcbWhere(c, idx) + ": unmodeled MIR opcode " + al_str(op) + " (fail closed)")), st, 3n, null];
  }
}

/** Level B external C probe call (`getenv`, `getauxval`) in `--ct-rt` mode only (x86-64 / AArch64): `(values c st-or-nil)`. */
/** @param {XaiCfgMap} c @param {string} name @param {bigint} idx @param {boolean} a64P */
function xcbRtExtCall(c, st, name, idx, a64P) {
  const where = xcbWhere(c, idx);
  const args = (al_truthy(a64P) ? xcaArgAvs(st) : xcbArgAvs(st));
  const [c2, r, handled] = xctRtExtProbeApply(c, name, args, where);
  if ((!al_truthy(handled))) {
    return [c2, null];
  } else if (al_truthy(a64P)) {
    return [c2, xcbDropSv(
      xcbKillBelowSp(
        xcbDropTcWords(xcbSetFlags(xcbSet(xcbSet(xcaClobber(st, 0n), 0n, r), 30n, xctPub()), true, null)),
        xcaSp(st)
      )
    )];
  } else {
    const st2 = xcbClobber(xcbClobber(xcbDropTcWords(st), 4039n, 0n, 0n), 65535n, 16n, 0n);
    return [c2, xcbDropSv(xcbKillBelowSp(xcbSetFlags(xcbSet(st2, 0n, r), true, null), xcbSp(st2)))];
  }
}

