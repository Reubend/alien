// [Alien pure view (js) | 36 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s) => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
const al_str = (x) => (typeof x === "symbol" ? (Symbol.keyFor(x) ?? x.description ?? "") : (x === null ? "nil" : (x === true ? "t" : (x === false ? "nil" : String(x))))); // str: symbols by name, nil/bool as nil/t, integers without n
const al_truthy = (x) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)
const al_bool = (x) => (x ? true : null); // Alien predicates return true or null (nil)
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
function al_sub(s, i, j) { // sub: byte-string slice. APPROXIMATE: a cut inside a multi-byte character decodes to U+FFFD (JS strings cannot hold raw bytes)
  if (typeof s !== "string") return s.slice(al_idx(i), al_idx(j));
  return new TextDecoder().decode(al_bytes(s).slice(al_idx(i), al_idx(j)));
}
function al_map_get_or(m, k, d) { // preserves nil values when key is present
  if (!(m instanceof Map)) throw new TypeError("map-get-or: expected map");
  return m.has(k) ? m.get(k) : d;
}
function al_div(a, b) { // integers (BigInt): floored division (rounds toward -infinity); f64: true division; mixing is an error
  if (typeof a === "bigint" && typeof b === "bigint") {
    if (b === 0n) throw new Error("division by zero");
    const q = a / b; return (a % b !== 0n && (a < 0n) !== (b < 0n)) ? q - 1n : q;
  }
  if (typeof a === "number" && typeof b === "number") return a / b;
  throw new TypeError("Cannot mix integer and float operands");
}
const al_wrap = (x) => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Table of the 8 zero-copy C-ABI crypto exports: (c-sym fast-rt alien-export aead12-p). */
function xclShimOps() {
  return [
    ["alien_aes128_gcm_seal", "rt_zc_aes128_gcm_seal_ctx", "crypto_cabi/alien-aes128-gcm-seal", true],
    ["alien_aes128_gcm_open", "rt_zc_aes128_gcm_open_ctx", "crypto_cabi/alien-aes128-gcm-open", true],
    ["alien_aes256_gcm_seal", "rt_zc_aes256_gcm_seal_ctx", "crypto_cabi/alien-aes256-gcm-seal", true],
    ["alien_aes256_gcm_open", "rt_zc_aes256_gcm_open_ctx", "crypto_cabi/alien-aes256-gcm-open", true],
    [
      "alien_chacha20_poly1305_seal",
      "rt_zc_chacha20_poly1305_seal_ctx",
      "crypto_cabi/alien-chacha20-poly1305-seal",
      true
    ],
    [
      "alien_chacha20_poly1305_open",
      "rt_zc_chacha20_poly1305_open_ctx",
      "crypto_cabi/alien-chacha20-poly1305-open",
      true
    ],
    ["alien_sha256", "rt_zc_sha256_raw", "crypto_cabi/alien-sha256", null],
    ["alien_hmac_sha256", "rt_zc_hmac_sha256_raw", "crypto_cabi/alien-hmac-sha256", null]
  ];
}

/** Look up an entry in `xcl-shim-ops` by base C symbol name, or nil. */
// local
/** @param {string} base */
function xclShimOpFind(tbl, base) {
  if ((tbl === null)) {
    return null;
  } else if (al_equal(caar(tbl), base)) {
    return head(tbl);
  } else {
    return xclShimOpFind(tail(tbl), base);
  }
}

/** Resolve shim policy (vec pk 0 op-row) for a C-ABI shim or AArch64 TC helper, or nil. */
/** @param {string} arch @param {string} name */
function xclShimPolicy(arch, name) {
  if ((al_equal(arch, "aarch64") &&
    (al_equal(name, "__xa_a64_tramp_tc_save") || al_equal(name, "__xa_a64_tramp_tc_rest")))) {
    return [7n, 0n, null];
  } else if (((al_len(name) > 11n) && al_equal(al_sub(name, 0n, 11n), "xa_lf_fast_"))) {
    const row = xclShimOpFind(xclShimOps(), al_sub(name, 11n, al_len(name)));
    if ((row === null)) {
      return null;
    } else {
      return [5n, 0n, row];
    }
  } else if (((al_len(name) > 11n) && al_equal(al_sub(name, 0n, 11n), "xa_lf_slow_"))) {
    const row = xclShimOpFind(xclShimOps(), al_sub(name, 11n, al_len(name)));
    if ((row === null)) {
      return null;
    } else {
      return [6n, 0n, row];
    }
  } else {
    const row = xclShimOpFind(xclShimOps(), name);
    if ((row === null)) {
      return null;
    } else {
      return [4n, 0n, row];
    }
  }
}

/** List of all C-ABI shim symbol names (plus AArch64 TC helpers) for default `--ct-leaf` discovery. */
/** @param {string} arch */
function xclShimKnownNames(arch) {
  return xclShimKnownLoop(xclShimOps(), (al_equal(arch, "aarch64") ? ["__xa_a64_tramp_tc_save", "__xa_a64_tramp_tc_rest"] : null));
}

/** Accumulate `(base xa_lf_fast_<base> xa_lf_slow_<base>)` for every row of `xcl-shim-ops`. */
// local
function xclShimKnownLoop(rows, acc) {
  if ((rows === null)) {
    return acc;
  } else {
    const b = caar(rows);
    return xclShimKnownLoop(tail(rows), cons(b, cons(("xa_lf_fast_" + b), cons(("xa_lf_slow_" + b), acc))));
  }
}

/** True when `v` is a `GLOBAL` pointer (plain `27` or catch-tagged `27 + 64*(ci+1)`). */
/** @param {bigint} v @returns {boolean} */
function xclGlobalP(v) {
  return al_bool(((v & 63n) === 27n));
}

/** Extract catch-handler instruction index from a catch-tagged `GLOBAL(ci)`, or -1 if untagged. */
/** @param {bigint} v @returns {bigint} */
function xclGlobalCi(v) {
  if ((al_truthy(xclGlobalP(v)) && (v > 27n))) {
    return al_wrap(((v >> 6n) - 1n));
  } else {
    return -1n;
  }
}

/** Tag `GLOBAL` with catch-handler instruction index `ci` (`ci >= 0`). */
/** @param {bigint} ci @returns {bigint} */
function xclGlobalWithCi(ci) {
  return al_wrap((27n + al_wrap((64n * al_wrap((ci + 1n))))));
}

/**
 * Build a section-scoped reverse map `(addr -> sym-name | 'dup)` over executable symbols in section `want-shndx`
 * (or all executable sections when `want-shndx < 0` on linked ELFs). Collisions record `'dup` fail-closed.
 */
/** @param {bigint} wantShndx */
function xclAddrSymMapSec(syms, wantShndx) {
  return xclAddrSymLoop(mapKeys(syms), syms, wantShndx, new Map());
}

/** Backwards-compatible wrapper over `xcl-addr-sym-map-sec` without section filtering. */
function xclAddrSymMap(syms) {
  return xclAddrSymMapSec(syms, -1n);
}

/** Fold helper for `xcl-addr-sym-map-sec`. */
// local
/** @param {bigint} wantShndx */
function xclAddrSymLoop(ks, syms, wantShndx, acc) {
  if ((ks === null)) {
    return acc;
  } else {
    const nm = head(ks);
    const e = (syms.get(nm) ?? null);
    const ok = (
      vecp(e) &&
      (
        al_bool((wantShndx < 0n)) ||
        (al_bool((al_len(e) > 3n)) && al_bool((al_at(e, 3n) === wantShndx)))
      )
    );
    if ((!al_truthy(ok))) {
      return xclAddrSymLoop(tail(ks), syms, wantShndx, acc);
    } else {
      const a = al_at(e, 1n);
      const prev = (acc.get(a) ?? null);
      const nv = ((prev === null) ? nm : (al_equal(prev, nm) ? nm : sym("dup")));
      return xclAddrSymLoop(tail(ks), syms, wantShndx, mapPut(acc, a, nv));
    }
  }
}

/** Find section index matching `name` in ELF section header string table with strict bounds checking, or -1. */
// local
/** @param {string} s @param {bigint} shoff @param {bigint} shnum @param {bigint} shstrOff @param {bigint} i @param {string} name @returns {bigint} */
function xclFindSecNamed(s, shoff, shnum, shstrOff, i, name) {
  if ((i >= shnum)) {
    return -1n;
  } else {
    const noff = bytesU32At(s, al_wrap((shoff + al_wrap((i * 64n)))));
    const p = al_wrap((shstrOff + noff));
    if (((noff >= 0n) && (p < al_len(s)) && al_equal(xclCstr(s, p), name))) {
      return i;
    } else {
      return xclFindSecNamed(s, shoff, shnum, shstrOff, al_wrap((i + 1n)), name);
    }
  }
}

/**
 * Collect ALL `.rela.text` relocation records for `ET_REL` validation and catch-handler discovery:
 * returns `(vec etype text-idx relas)` where each entry in `relas` is
 * `(vec r-off r-type sym-type sym-shndx sym-val addend)` (or `'bad` on truncated/overflowing fields).
 */
/** @param {string} s @param {bigint} shoff @param {bigint} shnum @param {bigint} etype */
function xclElfTextRelas(s, shoff, shnum, etype) {
  const shstrIdx = bytesU16At(s, 62n);
  if (((shstrIdx <= 0n) || (shstrIdx >= shnum))) {
    return [etype, -1n, null];
  } else {
    const shstrSh = xclShdr(s, shoff, shstrIdx);
    const shstrOff = al_at(shstrSh, 3n);
    const textIdx = xclFindSecNamed(s, shoff, shnum, shstrOff, 0n, ".text");
    const relaIdx = xclFindSecNamed(s, shoff, shnum, shstrOff, 0n, ".rela.text");
    const symIdx = xclFindSymtab(s, shoff, 0n, shnum);
    if (((textIdx < 0n) || (relaIdx < 0n) || (symIdx < 0n))) {
      return [etype, textIdx, null];
    } else {
      const rsh = xclShdr(s, shoff, relaIdx);
      const ssh = xclShdr(s, shoff, symIdx);
      const roff = al_at(rsh, 3n);
      const rsz = al_at(rsh, 4n);
      const soff = al_at(ssh, 3n);
      const ssz = al_at(ssh, 4n);
      if (((roff < 0n) ||
        (rsz < 0n) ||
        (al_wrap((roff + rsz)) > al_len(s)) ||
        (soff < 0n) ||
        (ssz < 0n) ||
        (al_wrap((soff + ssz)) > al_len(s)))) {
        return [etype, textIdx, sym("bad")];
      } else {
        return [
          etype,
          textIdx,
          xclElfRelaLoop(s, roff, al_wrap(al_div(rsz, 24n)), soff, al_wrap(al_div(ssz, 24n)), 0n, null)
        ];
      }
    }
  }
}

/** Scan every `.rela.text` entry safely using `bytes-u32-at` (`r_type`, `r_sym`) and signed `bytes-i64-at` (`r_addend`). */
// local
/** @param {string} s @param {bigint} roff @param {bigint} rn @param {bigint} soff @param {bigint} sn @param {bigint} i */
function xclElfRelaLoop(s, roff, rn, soff, sn, i, acc) {
  if ((i >= rn)) {
    return reverse(acc);
  } else {
    const e = al_wrap((roff + al_wrap((i * 24n))));
    const off = bytesU64At(s, e);
    const rt = bytesU32At(s, al_wrap((e + 8n)));
    const si = bytesU32At(s, al_wrap((e + 12n)));
    const addend = bytesI64At(s, al_wrap((e + 16n)));
    if ((!(al_truthy(fixnump(off)) &&
      al_truthy(fixnump(addend)) &&
      (off >= 0n) &&
      (si >= 0n) &&
      (si < sn)))) {
      return xclElfRelaLoop(s, roff, rn, soff, sn, al_wrap((i + 1n)), cons([-1n, rt, -1n, -1n, 0n, 0n], acc));
    } else {
      const se = al_wrap((soff + al_wrap((si * 24n))));
      const stType = (al_at(s, al_wrap((se + 4n))) & 15n);
      const stShndx = bytesU16At(s, al_wrap((se + 6n)));
      const stVal = bytesU64At(s, al_wrap((se + 8n)));
      if ((!al_truthy(fixnump(stVal)))) {
        return xclElfRelaLoop(s, roff, rn, soff, sn, al_wrap((i + 1n)), cons([off, rt, -1n, -1n, 0n, 0n], acc));
      } else {
        return xclElfRelaLoop(s, roff, rn, soff, sn, al_wrap((i + 1n)), cons([off, rt, stType, stShndx, stVal, addend], acc));
      }
    }
  }
}

/** Find the instruction index containing byte offset `rel-off` (`0 <= rel-off < size`), or -1. */
// local
/** @param {bigint} n @param {bigint} relOff @param {bigint} i @returns {bigint} */
function xclFindInsAtOff(im, n, relOff, i) {
  if ((i >= n)) {
    return -1n;
  } else {
    const ins = (im.get(i) ?? null);
    const ioff = al_at(ins, 11n);
    const ilen = al_at(ins, 0n);
    if (((relOff >= ioff) && (relOff < al_wrap((ioff + ilen))))) {
      return i;
    } else {
      return xclFindInsAtOff(im, n, relOff, al_wrap((i + 1n)));
    }
  }
}

/**
 * Validate EVERY `.rela.text` relocation overlapping `[addr, addr + size)` in an `ET_REL` object (fail closed on any
 * branch/call relocation, symbol-targeted relocation, or unexpected type) and extract intra-function catch leaders
 * for slow shims (`pk == 6`). Returns `(vec catch-map catch-leaders errs)`.
 */
/** @param {bigint} n @param {bigint} addr @param {bigint} size @param {string} arch @param {bigint} pk */
function xclShimCheckRelas(relInfo, im, om, n, addr, size, arch, pk, asym) {
  if (((relInfo === null) || (!vecp(relInfo)))) {
    return [new Map(), null, null];
  } else {
    const etype = al_at(relInfo, 0n);
    const textIdx = al_at(relInfo, 1n);
    const relas = al_at(relInfo, 2n);
    if ((!(etype === 1n))) {
      return [new Map(), null, null];
    } else if (al_eq(relas, sym("bad"))) {
      return [new Map(), null, [": corrupt .rela.text section in ET_REL object"]];
    } else {
      return xclShimRelaLoop(relas, textIdx, im, om, n, addr, al_wrap((addr + size)), arch, pk, asym, new Map(), null, null);
    }
  }
}

/** Fold `.rela.text` records overlapping `[addr, end)`, validating each relocation and building `(cm leaders errs)`. */
// local
/** @param {bigint} textIdx @param {bigint} n @param {bigint} addr @param {bigint} end @param {string} arch @param {bigint} pk */
function xclShimRelaLoop(relas, textIdx, im, om, n, addr, end, arch, pk, asym, cm, leaders, errs) {
  if ((relas === null)) {
    return [cm, leaders, reverse(errs)];
  } else {
    const r = head(relas);
    const roff = al_at(r, 0n);
    const rt = al_at(r, 1n);
    const stTy = al_at(r, 2n);
    const stSh = al_at(r, 3n);
    const stVal = al_at(r, 4n);
    const addend = al_at(r, 5n);
    if ((roff < 0n)) {
      return xclShimRelaLoop(tail(relas), textIdx, im, om, n, addr, end, arch, pk, asym, cm, leaders, cons(": malformed .rela.text entry (out-of-range offset/sym/addend)", errs));
    } else if (((roff < addr) || (roff >= end))) {
      return xclShimRelaLoop(tail(relas), textIdx, im, om, n, addr, end, arch, pk, asym, cm, leaders, errs);
    } else {
      const ii = xclFindInsAtOff(im, n, al_wrap((roff - addr)), 0n);
      const ins = ((ii >= 0n) ? (im.get(ii) ?? null) : null);
      const op = ((ins === null) ? -1n : al_at(ins, 1n));
      const mem = ((ins === null) ? null : al_at(ins, 4n));
      const a64 = al_equal(arch, "aarch64");
      const kindOk = (
        (stTy === 3n)
          ? (
            al_truthy(a64)
              ? (
                (al_bool((rt === 275n)) || al_bool((rt === 277n))) &&
                (al_bool((op === 12n)) || (al_bool((op === 11n)) || al_bool((op === 1n))))
              )
              : (
                al_bool((rt === 2n)) &&
                (
                  (al_bool((op === 0n)) || (al_bool((op === 1n)) || al_bool((op === 12n)))) &&
                  (al_bool((!(mem === null))) && al_bool((al_at(mem, 0n) === -2n)))
                )
              )
          )
          : null
      );
      if ((!al_truthy(kindOk))) {
        return xclShimRelaLoop(tail(relas), textIdx, im, om, n, addr, end, arch, pk, asym, cm, leaders, cons(
          ("+0x" + xclHex(al_wrap((roff - addr))) + ": forbidden or unmodeled .rela.text relocation (type " + al_str(rt) + ", sym-type " + al_str(stTy) + ") on op " + al_str(op)),
          errs
        ));
      } else if ((stSh === textIdx)) {
        const tgt = (al_truthy(a64) ? al_wrap((stVal + addend)) : al_wrap((al_wrap((stVal + addend)) + 4n)));
        const tnm = ((asym === null) ? null : (asym.get(tgt) ?? null));
        const inFn = (al_bool((tgt > addr)) && al_bool((tgt < end)));
        const ti = (al_truthy(inFn) ? (om.get(al_wrap((tgt - addr))) ?? null) : null);
        if ((!(pk === 6n))) {
          return xclShimRelaLoop(tail(relas), textIdx, im, om, n, addr, end, arch, pk, asym, cm, leaders, cons(
            ("+0x" + xclHex(al_wrap((roff - addr))) + ": .text relocation forbidden outside slow shim"),
            errs
          ));
        } else if ((al_truthy(inFn) && (!(ti === null)))) {
          return xclShimRelaLoop(tail(relas), textIdx, im, om, n, addr, end, arch, pk, asym, mapPut(cm, ii, ti), (al_truthy(member(ti, leaders)) ? leaders : cons(ti, leaders)), errs);
        } else if (al_equal(tnm, "rt_bad_ret")) {
          return xclShimRelaLoop(tail(relas), textIdx, im, om, n, addr, end, arch, pk, asym, cm, leaders, errs);
        } else {
          return xclShimRelaLoop(tail(relas), textIdx, im, om, n, addr, end, arch, pk, asym, cm, leaders, cons(
            ("+0x" + xclHex(al_wrap((roff - addr))) + ": unallowlisted .text relocation target 0x" + xclHex(tgt)),
            errs
          ));
        }
      } else {
        return xclShimRelaLoop(tail(relas), textIdx, im, om, n, addr, end, arch, pk, asym, cm, leaders, errs);
      }
    }
  }
}

/** True when `pol` describes a 12-argument AEAD fast or slow shim (with caller stack arguments). */
/** @returns {boolean} */
function xclShimAead12P(pol) {
  const pk = al_at(pol, 0n);
  return (
    ((pk === 5n) || (pk === 6n))
      ? ((al_len(pol) > 2n) ? ((!(al_at(pol, 2n) === null)) ? nth(3n, al_at(pol, 2n)) : null) : null)
      : null
  );
}

/** True when an incoming stack-arg read over `[lo, end)` is inside the exact 12-arg caller window. */
/** @param {string} arch @param {bigint} lo @param {bigint} end @returns {boolean} */
function xclShimStackArgOkP(arch, pol, lo, end) {
  if ((!al_truthy(xclShimAead12P(pol)))) {
    return null;
  } else if (al_equal(arch, "aarch64")) {
    return (
      al_bool((lo >= 0n)) &&
      (
        al_bool((end <= 32n)) &&
        (
          al_bool(((lo & 7n) === 0n)) &&
          (al_bool((al_wrap((end - lo)) === 8n)) || al_bool((al_wrap((end - lo)) === 16n)))
        )
      )
    );
  } else {
    return (
      al_bool((lo >= 8n)) &&
      (
        al_bool((end <= 56n)) &&
        (al_bool(((lo & 7n) === 0n)) && al_bool((al_wrap((end - lo)) === 8n)))
      )
    );
  }
}

/**
 * Check whether an external branch (`op` in 3..5) to symbol `tnm` is exact-allowlisted for `pol`.
 * Returns -2 (allowed external transfer checking balanced sp + zero secrets), -3 (noreturn trap), or -1 (reject).
 */
/** @param {bigint} op @returns {bigint} */
function xclShimExtBranchKind(pol, op, tnm) {
  const pk = al_at(pol, 0n);
  const row = ((al_len(pol) > 2n) ? al_at(pol, 2n) : null);
  if (((tnm === null) || (!stringp(tnm)) || (pk < 4n))) {
    return -1n;
  } else if (((pk === 4n) &&
    ((op === 3n) || (op === 4n)) &&
    (!(row === null)) &&
    al_equal(tnm, ("xa_lf_slow_" + nth(0n, row))))) {
    return -2n;
  } else if (((pk === 5n) &&
    (op === 5n) &&
    (!(row === null)) &&
    (!(al_truthy(nth(3n, row)))) &&
    al_equal(tnm, nth(1n, row)))) {
    return -2n;
  } else if (((pk === 6n) && al_equal(tnm, "rt_err_catch_depth"))) {
    return -3n;
  } else {
    return -1n;
  }
}

/** Check whether a direct `call`/`bl` to symbol `tnm` is exact-allowlisted for `pol`, returning its summary tag or nil. */
/** @param {string} arch */
function xclShimCallKind(arch, pol, tnm) {
  const pk = al_at(pol, 0n);
  const row = ((al_len(pol) > 2n) ? al_at(pol, 2n) : null);
  if (((tnm === null) || (!stringp(tnm)))) {
    return null;
  } else if (((pk === 5n) && (!(row === null)) && al_truthy(nth(3n, row)) && al_equal(tnm, nth(1n, row)))) {
    return sym("rt-zc");
  } else if ((!(pk === 6n))) {
    return null;
  } else if ((al_equal(tnm, "rt_lib_enter") || al_equal(tnm, "rt_lib_attach_tc"))) {
    return sym("tc-init");
  } else if ((al_equal(arch, "aarch64") && al_equal(tnm, "__xa_a64_tramp_tc_save"))) {
    return sym("tc-save");
  } else if ((al_equal(arch, "aarch64") && al_equal(tnm, "__xa_a64_tramp_tc_rest"))) {
    return sym("tc-rest");
  } else if ((al_equal(tnm, "rt_ffi_u64_to_val") ||
    al_equal(tnm, "rt_ffi_i64_to_val") ||
    al_equal(tnm, "rt_ffi_val_to_i64"))) {
    return sym("ffi-box");
  } else if (((!(row === null)) && al_equal(tnm, nth(2n, row)))) {
    return sym("export");
  } else if ((al_equal(tnm, "rt_ffi_cleanup_unwind") ||
    al_equal(tnm, "rt_ffi_set_last_err_val") ||
    al_equal(tnm, "rt_arena_unwind_to_depth"))) {
    return sym("cleanup");
  } else {
    return null;
  }
}

/**
 * Check TC-free register discipline on `pk in {4, 5}`: forbid ALL reads, writes, or memory references of
 * `r15` (x86-64) or `x28`/`x18` (AArch64). Invoked centrally in `xcl-walk` for every instruction.
 */
/** @param {string} arch @param {bigint} pk */
function xclShimTcRegErr(arch, pk, ins) {
  if ((!((pk === 4n) || (pk === 5n)))) {
    return null;
  } else {
    const mem = al_at(ins, 4n);
    const mregs = ((mem === null) ? null : xclMregs(mem));
    const all = xavAppendFast(al_at(ins, 2n), xavAppendFast(al_at(ins, 3n), mregs));
    if (al_equal(arch, "aarch64")) {
      if ((al_truthy(member(28n, all)) || al_truthy(member(18n, all)))) {
        return "TC-free shim must not read or write x28/x18";
      } else {
        return null;
      }
    } else if (al_truthy(member(15n, all))) {
      return "TC-free shim must not read or write r15";
    } else {
      return null;
    }
  }
}

/**
 * Check callee register-preservation contract on `pk == 7` (`__xa_a64_tramp_tc_{save,rest}`):
 * may write ONLY `x16`, `x17`, and `flags (80)` (preserving x0..x15, x18..x30, sp, v0..v31).
 */
/** @param {bigint} pk */
function xclShimTcHelperErr(pk, ins) {
  if ((!(pk === 7n))) {
    return null;
  } else {
    return xclShimTcHelperDsts(xavAppendFast(al_at(ins, 2n), ((al_at(ins, 8n) === null) ? null : al_at(ins, 8n))));
  }
}

/** Check every destination key in `ds` lies in `'(16 17 80)`. */
// local
function xclShimTcHelperDsts(ds) {
  if ((ds === null)) {
    return null;
  } else if (al_truthy(member(head(ds), [16n, 17n, 80n]))) {
    return xclShimTcHelperDsts(tail(ds));
  } else {
    return "TC save/restore helper must only write x16/x17/flags";
  }
}

/** Check whether falling off the end of symbol `sym` at `addr + size` is allowed (only `alien_<op>` -> `xa_lf_fast_<op>`). */
/** @returns {boolean} */
function xclShimFallthroughOkP(cx) {
  const pol = (cx.get("pol") ?? null);
  const pk = al_at(pol, 0n);
  const row = ((al_len(pol) > 2n) ? al_at(pol, 2n) : null);
  const asym = (cx.get("asym") ?? null);
  return (
    al_bool((pk === 4n)) &&
    (
      al_bool((!(row === null))) &&
      (
        al_bool((asym === null)) ||
        al_equal((asym.get(al_wrap(((cx.get("addr") ?? null) + (cx.get("size") ?? null)))) ?? null), ("xa_lf_fast_" + nth(0n, row)))
      )
    )
  );
}

/** Apply a caller-saved register clobber set (setting each key to `1` = public P) after an allowlisted call. */
// local
function xclShimClobber(st, ks) {
  if ((ks === null)) {
    return st;
  } else {
    return xclShimClobber(xclSet(st, head(ks), 1n), tail(ks));
  }
}

/** Check that none of `ks` hold a secret (`2`) before an allowlisted shim call; returns error message or nil. */
// local
/** @param {string} msg */
function xclShimCheckPubRegs(st, ks, msg) {
  if ((ks === null)) {
    return null;
  } else if ((xclRv(st, head(ks)) === 2n)) {
    return msg;
  } else {
    return xclShimCheckPubRegs(st, tail(ks), msg);
  }
}

/** All caller-saved GPRs + vector registers + flags for SysV x86-64 or AAPCS64. */
// local
/** @param {boolean} a64 */
function xclShimCallClob(a64) {
  if (al_truthy(a64)) {
    return xavAppendFast(
      [0n, 1n, 2n, 3n, 4n, 5n, 6n, 7n, 8n, 9n, 10n, 11n, 12n, 13n, 14n, 15n, 16n, 17n, 30n, 80n],
      xavAppendFast(xclRange(32n, 40n, null), xclRange(48n, 64n, null))
    );
  } else {
    return xavAppendFast([0n, 1n, 2n, 6n, 7n, 8n, 9n, 10n, 11n, 80n], xclRange(16n, 80n, null));
  }
}

/**
 * Execute an allowlisted direct `call`/`bl` (`op == 18`) inside a fast or slow shim: returns `(cons st1 errs)`.
 * Enforces exact 16B-aligned `sp <= 0`, zero secrets in ALL GPRs/vecs/stack, full 96B `ctx` init on `'rt-zc`,
 * and exact `x28=TCB(11)` + bounded `[lo, lo+120) <= 0` on `'tc-save`/`'tc-rest`.
 */
function xclShimStepCall(st, ins, cx) {
  const arch = (cx.get("arch") ?? null);
  const a64 = al_equal(arch, "aarch64");
  const ck = al_at(ins, 10n);
  const clob = xclShimCallClob(a64);
  const spK = (al_truthy(a64) ? 31n : 4n);
  const sp = xclRv(st, spK);
  const spOk = (
    al_bool((xclK(sp) === 5n)) &&
    (
      al_bool((xclSplo(sp) === xclSphi(sp))) &&
      (al_bool((xclSplo(sp) <= 0n)) && al_bool(((xclSplo(sp) & 15n) === (al_truthy(a64) ? 0n : 8n))))
    )
  );
  const cs = xclSecKeysC(st, mapKeys(al_at(st, 1n)), null);
  const vecKs = xclSecKeys(st, al_at((cx.get("av") ?? null), 2n), null);
  const gprKs = xclSecKeys(st, xclRange(0n, (al_truthy(a64) ? 31n : 16n), [80n]), null);
  const e0 = ((!al_truthy(spOk)) ? ["call with untracked, positive, or misaligned stack pointer"] : ((!(cs === null)) ? ["secret left on stack across shim call"] : ((!(vecKs === null)) ? ["secret left in vector register across shim call"] : ((!(gprKs === null)) ? ["secret left in GPR/flags across shim call"] : null))));
  if (al_eq(ck, sym("rt-zc"))) {
    const argk = (al_truthy(a64) ? 0n : 7n);
    const av = xclRv(st, argk);
    const lo = ((xclK(av) === 5n) ? xclSplo(av) : 1n);
    const ctxOk = (
      (xclK(av) === 5n)
        ? (
          (xclSplo(av) === xclSphi(av))
            ? (
              al_truthy(spOk)
                ? (
                  al_bool((lo >= xclSplo(sp))) &&
                  (
                    al_bool((al_wrap((lo + 96n)) <= 0n)) &&
                    (
                      al_bool(((lo & 3n) === 0n)) &&
                      al_bool((!(xclCjoinRange(st, xclCkey(lo), xclCkey(al_wrap((lo + 95n))), 1n) === 2n)))
                    )
                  )
                )
                : null
            )
            : null
        )
        : null
    );
    const e1 = (
      al_truthy(ctxOk)
        ? e0
        : cons("untracked, out-of-frame, or uninitialized/secret 96B ctx passed to rt_zc_*", e0)
    );
    const st1 = xclSet(xclShimClobber(st, clob), 0n, 2n);
    return cons(xclSet(st1, 81n, -1n), e1);
  } else if (al_eq(ck, sym("tc-init"))) {
    const st0 = xclSet(xclShimClobber(st, clob), 0n, 11n);
    const st1 = (al_truthy(a64) ? st0 : xclSet(xclSet(st0, 2n, 43n), 85n, 1n));
    return cons(xclSet(st1, 81n, -1n), e0);
  } else if ((al_eq(ck, sym("tc-save")) || al_eq(ck, sym("tc-rest")))) {
    const sv = xclRv(st, 9n);
    const lo = ((xclK(sv) === 5n) ? xclSplo(sv) : 1n);
    const bufOk = (
      (xclRv(st, 28n) === 11n)
        ? (
          (xclK(sv) === 5n)
            ? (
              (xclSplo(sv) === xclSphi(sv))
                ? (
                  al_truthy(spOk)
                    ? (
                      al_bool((lo >= xclSphi(sp))) &&
                      (al_bool((al_wrap((lo + 120n)) <= 0n)) && al_bool(((lo & 7n) === 0n)))
                    )
                    : null
                )
                : null
            )
            : null
        )
        : null
    );
    const restOk = (
      al_eq(ck, sym("tc-save"))
        ? true
        : (
          al_truthy(bufOk)
            ? al_bool((!(xclCjoinRange(st, xclCkey(lo), xclCkey(al_wrap((lo + 119n))), 1n) === 2n)))
            : null
        )
    );
    const e1 = ((!al_truthy(bufOk)) ? cons("invalid x28 (must be TCB) or out-of-frame/unaligned x9 save buffer", e0) : ((!al_truthy(restOk)) ? cons("uninitialized or secret save buffer passed to __xa_a64_tramp_tc_rest", e0) : e0));
    const st0 = (
      (al_eq(ck, sym("tc-save")) && al_truthy(bufOk))
        ? xclCstore(st, xclCkey(lo), xclCkey(al_wrap((lo + 119n))), lo, al_wrap((lo + 120n)), 1n, true)
        : st
    );
    const st1 = xclShimClobber(st0, [16n, 17n, 30n, 80n]);
    return cons(xclSet(st1, 81n, -1n), e1);
  } else if ((al_eq(ck, sym("ffi-box")) || al_eq(ck, sym("cleanup")) || al_eq(ck, sym("export")))) {
    return cons(xclSet(xclShimClobber(st, clob), 81n, -1n), e0);
  } else {
    return cons(st, cons("unallowlisted call target in shim", e0));
  }
}

/** Propagate post-call throwing state to the active slow-shim catch handler recorded in `st[86]`. */
/** @param {bigint} i */
function xclShimPropCatch(cx, i, ins, stPost) {
  const pol = (cx.get("pol") ?? null);
  const pk = al_at(pol, 0n);
  const ck = al_at(ins, 10n);
  const ci = xclRv(stPost, 86n);
  if ((!((pk === 6n) &&
    al_truthy(member(ck, [sym("ffi-box"), sym("export"), sym("cleanup")])) &&
    (ci >= 0n)))) {
    return cx;
  } else {
    const a64 = al_equal((cx.get("arch") ?? null), "aarch64");
    const tfp = al_map_get_or(al_at(stPost, 1n), -1n, 1n);
    const tsp = al_map_get_or(al_at(stPost, 1n), -2n, 1n);
    if ((!((xclK(tfp) === 5n) && (xclK(tsp) === 5n)))) {
      return xclErr(cx, i, "throwing call with untracked TCB_TRAP_FP/SP for catch handler");
    } else {
      const st0 = xclSet(xclSet(stPost, 0n, 1n), 81n, -1n);
      const st1 = (al_truthy(a64) ? st0 : xclSet(xclSet(st0, 5n, tfp), 4n, tsp));
      return xclProp(cx, ci, st1);
    }
  }
}

/**
 * Verify the exact 3-instruction linear `arch_prctl(ARCH_SET_GS, old_gs)` syscall sequence at index `i`:
 * `mov $0x9e, %eax; mov $0x1001, %edi; syscall` with `rsi == OLD_GS (43)` and zero secrets.
 */
// local
/** @param {bigint} i */
function xclShimStepSyscall(st, i, cx) {
  const im = (cx.get("ins") ?? null);
  const lead = (cx.get("lead") ?? null);
  const i1 = ((i >= 1n) ? (im.get(al_wrap((i - 1n))) ?? null) : null);
  const i2 = ((i >= 2n) ? (im.get(al_wrap((i - 2n))) ?? null) : null);
  const seqOk = (
    al_bool((!(i1 === null))) &&
    (
      al_bool((!(i2 === null))) &&
      (
        al_bool((!lead.has(i))) &&
        (
          al_bool((!(lead.has(al_wrap((i - 1n)))))) &&
          (
            al_bool((al_at(i2, 1n) === 2n)) &&
            (
              al_equal(al_at(i2, 2n), [0n]) &&
              (
                al_bool((al_at(i2, 9n) === 158n)) &&
                (
                  al_bool((al_at(i1, 1n) === 2n)) &&
                  (
                    al_equal(al_at(i1, 2n), [7n]) &&
                    (al_bool((al_at(i1, 9n) === 4097n)) && al_bool((xclRv(st, 6n) === 43n)))
                  )
                )
              )
            )
          )
        )
      )
    )
  );
  const cs = xclSecKeysC(st, mapKeys(al_at(st, 1n)), null);
  const vs = xclSecKeys(st, al_at((cx.get("av") ?? null), 2n), null);
  const gs = xclSecKeys(st, xclRange(0n, 16n, [80n]), null);
  const st1 = xclSet(xclShimClobber(st, [0n, 1n, 11n, 80n]), 85n, 0n);
  if ((!al_truthy(seqOk))) {
    return cons(st1, ["syscall must be exact linear arch_prctl(ARCH_SET_GS, old_gs)"]);
  } else if (((!(cs === null)) || (!(vs === null)) || (!(gs === null)))) {
    return cons(st1, ["secret live across arch_prctl syscall"]);
  } else {
    return cons(xclSet(st1, 81n, -1n), null);
  }
}

/** Execute a validated `%gs:[disp32]` load or store (`op == 20`) inside a slow trampoline (`pk == 6`). */
// local
function xclShimStepGs(st, ins, av) {
  const mem = al_at(ins, 4n);
  const dir = al_at(mem, 4n);
  const disp = al_at(mem, 2n);
  const ss = al_at(ins, 3n);
  if ((!(xclRv(st, 85n) === 1n))) {
    return cons(st, ["%gs: access when %gs.base is not proven to be TCB"]);
  } else if ((dir === 1n)) {
    const lv = ((disp === 0n) ? 11n : ((disp === 208n) ? 19n : ((disp === 344n) ? al_map_get_or(al_at(st, 1n), -1n, 1n) : ((disp === 352n) ? al_map_get_or(al_at(st, 1n), -2n, 1n) : ((disp === 360n) ? 27n : ((disp === 70032n) ? 43n : 1n))))));
    return xclFinish(st, vecSet(ins, 4n, null), lv, av, null);
  } else {
    const sv = ((ss === null) ? xclPv(al_at(ins, 9n)) : xclJkeys(st, ss, -1n));
    const r = xclStoreEx(st, [2n, disp, 11n], 8n, sv, xclRv(st, 4n), 6n);
    return cons(head(r), ((tail(r) === null) ? null : [tail(r)]));
  }
}

/**
 * Execute shim-only ops `19..24` (`push imm8`, `%gs:` mov, `wrgsbase`/`syscall`/`lock xadd`, AArch64 `stp-pre`/`ldp-post`,
 * `ldaxr`/`stlxr`, `ldar`/`ldarb`). Fails closed whenever `pk` does not admit the opcode.
 */
/** @param {bigint} i */
function xclShimStepOp(st, ins, i, cx) {
  const op = al_at(ins, 1n);
  const pol = (cx.get("pol") ?? null);
  const pk = al_at(pol, 0n);
  const av = (cx.get("av") ?? null);
  const arch = (cx.get("arch") ?? null);
  const txt = al_at(ins, 6n);
  if ((op === 19n)) {
    if ((!(pk === 6n))) {
      return cons(st, ["push imm8 is only permitted in slow trampolines"]);
    } else {
      const sp = xclRv(st, 4n);
      if ((!((xclK(sp) === 5n) && (xclSplo(sp) === xclSphi(sp))))) {
        return cons(st, ["push imm8 with untracked stack pointer"]);
      } else {
        const o = al_wrap((xclSplo(sp) - 8n));
        return xclFinish(
          xclSet(st, 4n, xclSpv(o, o)),
          [0n, 0n, null, null, [4n, -1n, 0n, 8n, 2n, 1n], -1n, "", null, null, 0n, null, 0n],
          xclPv(al_at(ins, 9n)),
          av,
          null
        );
      }
    }
  } else if ((op === 20n)) {
    if ((!(pk === 6n))) {
      return cons(st, ["TC-free shim must not access %gs:"]);
    } else {
      return xclShimStepGs(st, ins, av);
    }
  } else if ((op === 21n)) {
    if ((!(pk === 6n))) {
      return cons(st, ["TC-free shim must not execute wrgsbase/syscall/lock"]);
    } else if (al_equal(txt, "syscall")) {
      return xclShimStepSyscall(st, i, cx);
    } else if (al_equal(txt, "wrgsbase")) {
      const sv = xclRv(st, head(al_at(ins, 3n)));
      if ((!(sv === 43n))) {
        return cons(xclSet(st, 85n, 0n), ["wrgsbase requires OLD_GS provenance from rt_lib_enter"]);
      } else {
        return cons(xclSet(st, 85n, 0n), null);
      }
    } else if (al_equal(txt, "rdgsbase")) {
      return xclFinish(st, vecSet(ins, 4n, null), 43n, av, null);
    } else if (al_equal(txt, "lock xadd")) {
      const mem = al_at(ins, 4n);
      const ea = xclEa(st, mem);
      const sv = xclRv(st, head(al_at(ins, 3n)));
      const okM = (
        (al_at(ea, 0n) === 2n)
          ? (al_truthy(xclGlobalP(al_at(ea, 2n))) ? al_bool((al_at(ea, 1n) === 0n)) : null)
          : null
      );
      const okV = (al_bool((xclK(sv) === 1n)) || al_bool((xclK(sv) === 6n)));
      if ((!al_truthy(okM))) {
        return cons(st, ["lock xadd must target a public GLOBAL address"]);
      } else if ((!al_truthy(okV))) {
        return cons(st, ["lock xadd operand must be a public scalar"]);
      } else {
        return xclFinish(st, vecSet(ins, 4n, null), 1n, av, null);
      }
    } else {
      return cons(st, [("unmodeled op 21: " + txt)]);
    }
  } else if ((op === 22n)) {
    if ((!((pk === 5n) || (pk === 6n)))) {
      return cons(st, ["writeback stp/ldp is only permitted in shims"]);
    } else {
      return xclShimStepA64Pair(st, ins, pol, arch);
    }
  } else if ((op === 23n)) {
    if ((!(pk === 6n))) {
      return cons(st, ["ldaxr/stlxr is only permitted in slow trampolines"]);
    } else {
      const rn = head(al_at(ins, 3n));
      const bv = xclRv(st, rn);
      const sv = (pairp(tail(al_at(ins, 3n))) ? xclRv(st, head(tail(al_at(ins, 3n)))) : 1n);
      const okV = (al_bool((xclK(sv) === 1n)) || al_bool((xclK(sv) === 6n)));
      if ((!al_truthy(xclGlobalP(bv)))) {
        return cons(st, ["ldaxr/stlxr must target a public GLOBAL address"]);
      } else if ((!al_truthy(okV))) {
        return cons(st, ["stlxr operand must be a public scalar"]);
      } else {
        return xclFinish(st, vecSet(ins, 4n, null), 1n, av, null);
      }
    }
  } else if ((op === 24n)) {
    if ((pk < 4n)) {
      return cons(st, ["ldar/ldarb is only permitted in shims"]);
    } else {
      const fe = xclA64FrameErr(st, ins, av);
      const ml = xclMloadEx(st, ins, null, pol, arch);
      const lv = head(ml);
      const err = (al_truthy(fe) ? fe : tail(ml));
      const e0 = ((err === null) ? null : [err]);
      return xclFinish(st, vecSet(ins, 4n, null), ((lv === -1n) ? 1n : lv), av, e0);
    }
  } else {
    return cons(st, [("unmodeled shim op " + al_str(op))]);
  }
}

/**
 * Execute AArch64 64-bit GPR `stp-pre` (dir=2) or `ldp-post` (dir=1) using exact raw `(vec rt rt2)` in `ins[10]`,
 * enforcing 16-byte SP alignment, exact `xzr` (`31`) slot mapping, and frame / caller-stack-arg bounds.
 */
// local
/** @param {string} arch */
function xclShimStepA64Pair(st, ins, pol, arch) {
  const mem = al_at(ins, 4n);
  const dir = al_at(mem, 4n);
  const imm = al_at(ins, 9n);
  const pair = al_at(ins, 10n);
  const pk = al_at(pol, 0n);
  const sp = xclRv(st, 31n);
  if ((!(vecp(pair) && (al_at(mem, 0n) === 31n) && (xclK(sp) === 5n) && (xclSplo(sp) === xclSphi(sp))))) {
    return cons(st, ["writeback stp/ldp with non-sp or untracked stack pointer"]);
  } else {
    const cur = xclSplo(sp);
    const nlo = al_wrap((cur + imm));
    const rt = al_at(pair, 0n);
    const rt2 = al_at(pair, 1n);
    if ((!(((cur & 15n) === 0n) && ((nlo & 15n) === 0n) && (nlo <= 0n)))) {
      return cons(st, ["writeback stp/ldp violates 16-byte SP alignment or entry_sp bound"]);
    } else if ((dir === 2n)) {
      if ((imm >= 0n)) {
        return cons(st, ["stp-pre must decrement sp"]);
      } else {
        const st1 = xclSet(st, 31n, xclSpv(nlo, nlo));
        const v0 = ((rt === 31n) ? xclPv(0n) : xclRv(st1, rt));
        const v1 = ((rt2 === 31n) ? xclPv(0n) : xclRv(st1, rt2));
        const r0 = xclStoreEx(st1, [0n, nlo, nlo], 8n, v0, xclSpv(nlo, nlo), pk);
        const r1 = xclStoreEx(head(r0), [0n, al_wrap((nlo + 8n)), al_wrap((nlo + 8n))], 8n, v1, xclSpv(nlo, nlo), pk);
        const e0 = ((tail(r0) === null) ? null : [tail(r0)]);
        const e1 = ((tail(r1) === null) ? e0 : cons(tail(r1), e0));
        return cons(head(r1), e1);
      }
    } else {
      const rdOk = (
        (imm > 0n)
          ? ((al_wrap((cur + 16n)) <= 0n) ? true : xclShimStackArgOkP(arch, pol, cur, al_wrap((cur + 16n))))
          : null
      );
      if ((!al_truthy(rdOk))) {
        return cons(st, ["ldp-post reads outside frame/stack-arg window or has non-positive imm"]);
      } else {
        const inArg = al_bool((al_wrap((cur + 16n)) > 0n));
        const v0a = (al_truthy(inArg) ? 1n : xclLoadEx(st, [0n, cur, cur], 8n, null, pk));
        const v1a = (
          al_truthy(inArg)
            ? 1n
            : xclLoadEx(st, [0n, al_wrap((cur + 8n)), al_wrap((cur + 8n))], 8n, null, pk)
        );
        const v0 = (((xclK(v0a) === 6n) && (!(pk === 6n))) ? 1n : v0a);
        const v1 = (((xclK(v1a) === 6n) && (!(pk === 6n))) ? 1n : v1a);
        const st1 = ((rt === 31n) ? st : xclSet(st, rt, v0));
        const st2 = ((rt2 === 31n) ? st1 : xclSet(st1, rt2, v1));
        return cons(xclSet(xclSet(st2, 31n, xclSpv(nlo, nlo)), 81n, -1n), null);
      }
    }
  }
}

/**
 * Decode x86-64 `%gs:`-prefixed 64-bit `[disp32]` `mov` / `movq` (`89`, `8b`, `c7`) as shim op `20`, or fail closed.
 * Rejects `0x66`/`0xF0`/`0xF2`/`0xF3` prefixes, non-REX.W partial-width forms, and any register base/index.
 */
/** @param {string} code @param {bigint} p0 @param {bigint} q @param {bigint} end @param {bigint} pf @param {bigint} rex @param {bigint} b */
function xclX86GsDec(code, p0, q, end, pf, rex, b) {
  if ((!(pf === 8n))) {
    return xclBad(al_wrap((al_wrap((q - p0)) + 1n)), "forbidden extra prefix with %gs:");
  } else if (((rex & 8n) === 0n)) {
    return xclBad(al_wrap((al_wrap((q - p0)) + 1n)), "non-64-bit %gs: mov (REX.W required)");
  } else if ((!((b === 137n) || (b === 139n) || (b === 199n)))) {
    return xclBad(al_wrap((al_wrap((q - p0)) + 1n)), "unmodeled %gs:-prefixed instruction");
  } else {
    const mr = xclModrm(code, al_wrap((q + 1n)), end, rex);
    if (((mr === null) || (al_at(mr, 1n) === 3n))) {
      return xclBad(0n, "truncated or register %gs: mov");
    } else {
      const isz = ((b === 199n) ? 4n : 0n);
      const ip = al_wrap((al_wrap((q + 1n)) + al_at(mr, 0n)));
      const n = al_wrap((al_wrap((ip - p0)) + isz));
      const gk = al_at(mr, 2n);
      const m = al_at(mr, 4n);
      if ((al_wrap((ip + isz)) > end)) {
        return xclBad(0n, "truncated");
      } else if ((!((al_at(m, 0n) === -1n) && (al_at(m, 1n) === -1n)))) {
        return xclBad(n, "%gs: mov must use absolute [disp32] addressing");
      } else if (((b === 199n) && (!((gk & 7n) === 0n)))) {
        return xclBad(n, "unmodeled %gs: C7");
      } else if ((b === 139n)) {
        return xclIns(n, 20n, [gk], null, xclMemw(m, 8n, 1n), -1n, "mov %gs:,r");
      } else if ((b === 137n)) {
        return xclIns(n, 20n, null, [gk], xclMemw(m, 8n, 2n), -1n, "mov r,%gs:");
      } else {
        return vecSet(xclIns(n, 20n, null, null, xclMemw(m, 8n, 2n), -1n, "movq imm,%gs:"), 9n, xclS32(code, ip));
      }
    }
  }
}

/** Decode x86-64 64-bit `lock xadd` (`f0 REX.W 0f c1 /r`) as shim op `21`, or fail closed. */
/** @param {string} code @param {bigint} p0 @param {bigint} q @param {bigint} end @param {bigint} pf @param {bigint} rex */
function xclX86LockDec(code, p0, q, end, pf, rex) {
  if ((!(pf === 16n))) {
    return xclBad(al_wrap((al_wrap((q - p0)) + 1n)), "forbidden extra prefix with lock");
  } else if (((rex & 8n) === 0n)) {
    return xclBad(al_wrap((al_wrap((q - p0)) + 1n)), "non-64-bit lock xadd (REX.W required)");
  } else if (((al_wrap((q + 1n)) >= end) ||
    (!(al_at(code, q) === 15n)) ||
    (!(al_at(code, al_wrap((q + 1n))) === 193n)))) {
    return xclBad(al_wrap((al_wrap((q - p0)) + 1n)), "unmodeled lock-prefixed instruction");
  } else {
    const mr = xclModrm(code, al_wrap((q + 2n)), end, rex);
    if (((mr === null) || (al_at(mr, 1n) === 3n))) {
      return xclBad(0n, "truncated or register lock xadd");
    } else {
      const n = al_wrap((al_wrap((q - p0)) + al_wrap((2n + al_at(mr, 0n)))));
      const gk = al_at(mr, 2n);
      const m = al_at(mr, 4n);
      return xclIns(n, 21n, [gk, 80n], cons(gk, xclMregs(m)), xclMemw(m, 8n, 0n), -1n, "lock xadd");
    }
  }
}

