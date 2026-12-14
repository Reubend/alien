// [Alien pure view (js) | 173 fns, 0 structs | 21 effectful]
// effects: spawn=2, pmap=2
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
function al_sub(s, i, j) { // sub: byte-string slice. APPROXIMATE: a cut inside a multi-byte character decodes to U+FFFD (JS strings cannot hold raw bytes)
  if (typeof s !== "string") return s.slice(al_idx(i), al_idx(j));
  return new TextDecoder().decode(al_bytes(s).slice(al_idx(i), al_idx(j)));
}
function al_map_get_or(m, k, d) { // preserves nil values when key is present
  if (!(m instanceof Map)) throw new TypeError("map-get-or: expected map");
  return m.has(k) ? m.get(k) : d;
}
function al_vec_get_or(v, i, d) { // negative i counts from the end; out of range returns default
  if (!Array.isArray(v)) throw new TypeError("vec-get-or: expected vec");
  const idx = al_idx(i);
  const k = idx < 0 ? v.length + idx : idx;
  return (k >= 0 && k < v.length) ? v[k] : d;
}
const al_wrap = (x) => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Check whether a byte is Lisp whitespace recognized by the signature scanner (matches parse-lisp). */
/** @param {bigint} c @returns {boolean} */
function xalIsLispWs(c) {
  return (
    al_bool((c === 32n)) ||
    (al_bool((c === 10n)) || (al_bool((c === 9n)) || al_bool((c === 13n))))
  );
}

/** Check whether a byte delimits a Lisp atom token in the signature scanner. */
/** @param {bigint} c @returns {boolean} */
function xalIsLispDelim(c) {
  return al_or(
    xalIsLispWs(c),
    () => (
      al_bool((c === 40n)) ||
      (
        al_bool((c === 41n)) ||
        (
          al_bool((c === 34n)) ||
          (
            al_bool((c === 39n)) ||
            (al_bool((c === 59n)) || (al_bool((c === 44n)) || al_bool((c === 96n))))
          )
        )
      )
    )
  );
}

/** Skip a double-quoted Lisp string literal while respecting backslash escapes. */
/** @param {string} s @param {bigint} i @param {bigint} n @returns {bigint} */
function xalSkipLispStr(s, i, n) {
  if ((i >= n)) {
    return n;
  } else {
    const c = al_at(s, i);
    if ((c === 34n)) {
      return al_wrap((i + 1n));
    } else if ((c === 92n)) {
      return xalSkipLispStr(s, al_wrap((i + 2n)), n);
    } else {
      return xalSkipLispStr(s, al_wrap((i + 1n)), n);
    }
  }
}

/**
 * |...| symbol token (only at a token start, like the compiler's reader): runs to the matching unescaped `|`
 * (backslash escapes the next byte); an unterminated one runs to the end of the text.
 */
/** @param {string} s @param {bigint} i @param {bigint} n @returns {bigint} */
function xalSkipBarSym(s, i, n) {
  if ((i >= n)) {
    return n;
  } else {
    const c = al_at(s, i);
    if ((c === 124n)) {
      return al_wrap((i + 1n));
    } else if ((c === 92n)) {
      return xalSkipBarSym(s, al_wrap((i + 2n)), n);
    } else {
      return xalSkipBarSym(s, al_wrap((i + 1n)), n);
    }
  }
}

/**
 * Symbol name of a |...| token, decoded by the compiler's own reader (case folding and escapes included).
 * An unreadable token (unterminated) keeps its raw text.
 */
/** @param {string} raw @returns {string} */
function xalBarName(raw) {
  const r = tryParseLisp(raw);
  if ((al_eq(al_at(r, 0n), sym("ok")) && pairp(al_at(r, 1n)) && symbolp(head(al_at(r, 1n))))) {
    return al_str(head(al_at(r, 1n)));
  } else {
    return raw;
  }
}

/** Scan to the end of a Lisp atom and track whether any uppercase ASCII letter requires downcasing. */
/** @param {string} s @param {bigint} i @param {bigint} n @param {boolean} hasUp */
function xalScanLispAtom(s, i, n, hasUp) {
  if ((i >= n)) {
    return [i, hasUp];
  } else {
    const c = al_at(s, i);
    if (al_truthy(xalIsLispDelim(c))) {
      return [i, hasUp];
    } else {
      return xalScanLispAtom(s, al_wrap((i + 1n)), n, (al_truthy(hasUp) ? hasUp : (al_bool((c >= 65n)) && al_bool((c <= 90n)))));
    }
  }
}

/** Map a capability name string (io, fs-ro, fs-rw, fs, net, exec, actors, jit, try, dyn, ffi) to its bitmask. */
/** @param {string} c @returns {bigint} */
function xalCapNameMask(c) {
  if (al_equal(c, "io")) {
    return 1n;
  } else if (al_equal(c, "fs-ro")) {
    return 2n;
  } else if (al_equal(c, "fs-rw")) {
    return 4n;
  } else if (al_equal(c, "fs")) {
    return 6n;
  } else if (al_equal(c, "net")) {
    return 8n;
  } else if (al_equal(c, "exec")) {
    return 16n;
  } else if (al_equal(c, "actors")) {
    return 32n;
  } else if (al_equal(c, "jit")) {
    return 64n;
  } else if (al_equal(c, "try")) {
    return 128n;
  } else if (al_equal(c, "dyn")) {
    return 256n;
  } else if (al_equal(c, "ffi")) {
    return 512n;
  } else {
    return 0n;
  }
}

/** Convert a '!cap' token into its capability bitmask, or 0 if not a capability annotation. */
/** @param {string} tok @returns {bigint} */
function xalCapTokMask(tok) {
  const n = al_len(tok);
  if (((n >= 2n) && (al_at(tok, 0n) === 33n))) {
    return xalCapNameMask(al_sub(tok, 1n, n));
  } else {
    return 0n;
  }
}

/** Store a positive uniqueness/capability bitmask for name, deleting any stale zero entry. */
/** @param {XalIntmap} mp @param {string} nm @param {bigint} mask @returns {XalIntmap} */
function xalPutNonzeroMask(mp, nm, mask) {
  if ((mask > 0n)) {
    return mapPut(mp, nm, mask);
  } else if (mp.has(nm)) {
    return mapDel(mp, nm);
  } else {
    return mp;
  }
}

/** Record a top-level public or private defun signature and its uniqueness/capability masks. */
/** @param {readonly unknown[]} meta @param {bigint} umask @param {bigint} cmask @param {XalIntmap} defuns @param {XalIntmap} ldefuns @param {readonly XalStrintpair[]} topOrd @param {readonly unknown[]} mst */
function xalRecDefun(meta, umask, cmask, defuns, ldefuns, topOrd, mst) {
  const kind = al_at(meta, 0n);
  const name = al_at(meta, 1n);
  const pc = al_at(meta, 2n);
  if ((kind === 1n)) {
    const uq1 = xalPutNonzeroMask(al_at(mst, 9n), name, umask);
    const cp1 = xalPutNonzeroMask(al_at(mst, 11n), name, cmask);
    return [mapPut(defuns, name, pc), ldefuns, cons(cons(name, pc), topOrd), mapPut(mapPut(mst, 9n, uq1), 11n, cp1)];
  } else {
    return [defuns, mapPut(ldefuns, name, pc), topOrd, mst];
  }
}

/** Qualify module-local definitions as '<mod>/<name>' and promote exported defs to public signatures. */
/** @param {string} curMod @param {XalStrset} mexp @param {XalVeclist} mdefs @param {XalIntmap} defuns @param {XalIntmap} ldefuns @param {readonly XalStrintpair[]} topOrd @param {XalIntmap} uniqs @param {XalIntmap} caps */
function xalFinalizeModDefsLoop(curMod, mexp, mdefs, defuns, ldefuns, topOrd, uniqs, caps) {
  if ((mdefs === null)) {
    return [defuns, ldefuns, topOrd, uniqs, caps];
  } else {
    const ent = head(mdefs);
    const kind = al_at(ent, 0n);
    const raw = al_at(ent, 1n);
    const ar = al_at(ent, 2n);
    const umask = al_at(ent, 3n);
    const cmask = al_at(ent, 4n);
    const mangled = (curMod + "/" + raw);
    const isExp = (al_bool(mexp.has(raw)) || (al_bool(mexp.has("*")) || al_bool(mexp.has(":all"))));
    if (((kind === 1n) && al_truthy(isExp))) {
      return xalFinalizeModDefsLoop(curMod, mexp, tail(mdefs), mapPut(defuns, mangled, ar), ldefuns, cons(cons(mangled, ar), topOrd), xalPutNonzeroMask(uniqs, mangled, umask), xalPutNonzeroMask(caps, mangled, cmask));
    } else {
      return xalFinalizeModDefsLoop(curMod, mexp, tail(mdefs), defuns, mapPut(ldefuns, mangled, ar), topOrd, uniqs, caps);
    }
  }
}

/** Build a set of raw unqualified function names defined inside the current (module ...) block. */
/** @param {XalVeclist} mdefs @param {XalUniqstrset} acc @returns {XalUniqstrset} */
function xalMdefsRawMap(mdefs, acc) {
  if ((mdefs === null)) {
    return acc;
  } else {
    return xalMdefsRawMap(tail(mdefs), mapPut(acc, al_at(head(mdefs), 1n), true));
  }
}

/** Propagate unresolved module-body symbol references to top-level refs after excluding module-local defs. */
/** @param {XalStrlist} ks @param {XalStrset} mraw @param {XalStrset} tr @returns {XalStrset} */
function xalFlushModRefsLoop(ks, mraw, tr) {
  if ((ks === null)) {
    return tr;
  } else {
    const k = head(ks);
    return xalFlushModRefsLoop(tail(ks), mraw, (mraw.has(k) ? tr : mapPut(tr, k, true)));
  }
}

/** Flush deferred symbol references recorded inside a closed (module ...) block into unit-level references. */
/** @param {readonly unknown[]} mst @returns {XalStrset} */
function xalFlushModRefs(mst) {
  const mrefs = al_at(mst, 13n);
  if ((al_len(mrefs) === 0n)) {
    return al_at(mst, 12n);
  } else {
    return xalFlushModRefsLoop(mapKeys(mrefs), xalMdefsRawMap(al_at(mst, 2n), new Map()), al_at(mst, 12n));
  }
}

/** Record a parsed defun signature either at file scope or inside the active (module ...) accumulator. */
/** @param {bigint} kind @param {string} name @param {bigint} pc @param {bigint} umask @param {bigint} cmask @param {readonly unknown[]} mst @param {XalIntmap} defuns @param {XalIntmap} ldefuns @param {readonly XalStrintpair[]} topOrd */
function xalRecFormDef(kind, name, pc, umask, cmask, mst, defuns, ldefuns, topOrd) {
  const curMod = al_at(mst, 0n);
  const bmask = al_at(mst, 14n);
  const mst0 = mapPut(mapPut(mapPut(mapPut(mst, 7n, 0n), 8n, 0n), 10n, 0n), 14n, 0n);
  if ((al_len(curMod) === 0n)) {
    return xalRecDefun([kind, name, pc], umask, cmask, defuns, ldefuns, topOrd, ((kind === 1n) ? mapPut(mst0, 15n, xalPutNonzeroMask(al_at(mst0, 15n), name, bmask)) : mst0));
  } else {
    const nm2 = mapPut(mapPut(mst0, 2n, cons([kind, name, pc, umask, cmask, bmask], al_at(mst0, 2n))), 3n, mapPut(al_at(mst0, 3n), name, true));
    return [defuns, ldefuns, topOrd, nm2];
  }
}

/** Append a length-prefixed token to the structural declaration fingerprint stream for cache invalidation. */
/** @param {readonly unknown[]} mst @param {string} tok @returns {readonly unknown[]} */
function xalPushDeclTok(mst, tok) {
  const acc = al_at(mst, 6n);
  return mapPut(mst, 6n, cons(tok, cons(bytesU32(al_len(tok)), acc)));
}

/** Append sorted '<pfx><name>:<mask>' tokens into the declaration hash stream so mask changes invalidate caches. */
/** @param {string} pfx @param {XalStrlist} keys @param {XalIntmap} mp @param {XalStrlist} acc @returns {XalStrlist} */
function xalPushMaskDeclsLoop(pfx, keys, mp, acc) {
  if ((keys === null)) {
    return acc;
  } else {
    const k = head(keys);
    const tok = (pfx + k + ":" + al_str(al_map_get_or(mp, k, 0n)));
    return xalPushMaskDeclsLoop(pfx, tail(keys), mp, cons(tok, cons(bytesU32(al_len(tok)), acc)));
  }
}

/** Mark the start of a structural top-level declaration (macro/struct/data/import/export) in the fingerprint stream. */
/** @param {readonly unknown[]} mst @param {string} kind @returns {readonly unknown[]} */
function xalDeclStart(mst, kind) {
  const curMod = al_at(mst, 0n);
  return xalPushDeclTok(xalPushDeclTok(mst, ("@" + curMod)), ("(" + kind));
}

/** Append sorted uniqueness and capability mask tokens to the declaration stream and return its SHA-256 hash. */
/** @param {XalIntmap} u2 @param {XalIntmap} c2 @param {readonly unknown[]} mst @returns {string} */
function xalFinishScanDecls(u2, c2, mst) {
  const ukeys = mapKeys(u2);
  const drev1 = (
    (ukeys === null)
      ? al_at(mst, 6n)
      : xalPushMaskDeclsLoop("!u:", xalSortStrList(ukeys), u2, al_at(mst, 6n))
  );
  const ckeys = mapKeys(c2);
  const drev2 = ((ckeys === null) ? drev1 : xalPushMaskDeclsLoop("!c:", xalSortStrList(ckeys), c2, drev1));
  const b2 = al_at(mst, 15n);
  const bkeys = mapKeys(b2);
  const drev3 = ((bkeys === null) ? drev2 : xalPushMaskDeclsLoop("!b:", xalSortStrList(bkeys), b2, drev2));
  if ((drev3 === null)) {
    return "";
  } else {
    return xalHash16(bytesConcat(reverse(drev3)));
  }
}

/** Check whether the signature scanner state is currently inspecting a defun's return-type or capability header. */
/** @param {bigint} hst @returns {boolean} */
function xalScanInHdrP(hst) {
  return (
    al_bool((hst === 9n)) ||
    (
      al_bool((hst === 10n)) ||
      (
        al_bool((hst === 12n)) ||
        (al_bool((hst === 13n)) || (al_bool((hst === 14n)) || al_bool((hst === 17n))))
      )
    )
  );
}

/** Skip a string while preserving declaration tokens and closing any pending signature. */
// local
/** @param {string} s @param {bigint} i @param {bigint} n @param {bigint} depth @param {bigint} hst @param {bigint} hkind @param {string} hname @param {bigint} pc @param {XalIntmap} defuns @param {XalIntmap} ldefuns @param {readonly XalStrintpair[]} topOrd @param {XalUniqstrset} refs @param {readonly unknown[]} mst @param {bigint} bdepth @returns {readonly unknown[]} */
function xalScanString(s, i, n, depth, hst, hkind, hname, pc, defuns, ldefuns, topOrd, refs, mst, bdepth) {
  const ni = xalSkipLispStr(s, al_wrap((i + 1n)), n);
  if ((depth === bdepth)) {
    return xalScanLoop(s, ni, n, depth, null, 0n, 0n, "", 0n, defuns, ldefuns, topOrd, refs, mst);
  } else if ((hst === 10n)) {
    return xalScanLoop(s, ni, n, depth, null, 12n, hkind, hname, pc, defuns, ldefuns, topOrd, refs, mst);
  } else if (al_truthy(xalScanInHdrP(hst))) {
    const [d2, ld2, to2, nmst] = xalRecFormDef(hkind, hname, pc, al_at(mst, 7n), (((hst === 14n) || (hst === 17n)) ? al_at(mst, 10n) : 0n), mst, defuns, ldefuns, topOrd);
    return xalScanLoop(s, ni, n, depth, null, 0n, 0n, "", 0n, d2, ld2, to2, refs, nmst);
  } else {
    const nmst0 = (((hst === 8n) || (hst === 7n)) ? xalPushDeclTok(mst, al_sub(s, i, ni)) : mst);
    const nmst = (
      ((hst === 4n) && (depth === al_wrap((bdepth + 3n))))
        ? (() => {
          const ptok = al_at(nmst0, 8n);
          const k = al_wrap((pc - 1n));
          const isBang = (
            al_bool((ptok === 1n)) &&
            (
              al_bool((al_wrap((ni - i)) >= 4n)) &&
              (al_bool((al_at(s, al_wrap((i + 1n))) === 33n)) && (al_bool((k >= 0n)) && al_bool((k < 60n))))
            )
          );
          const um0 = al_at(nmst0, 7n);
          const um1 = (
            (al_truthy(isBang) && ((um0 & al_wrap((1n << (k & 63n)))) === 0n))
              ? (um0 | al_wrap((1n << (k & 63n))))
              : um0
          );
          return mapPut(mapPut(nmst0, 7n, um1), 8n, al_wrap((ptok + 1n)));
        })()
        : nmst0
    );
    const nhst = (((hst === 4n) || (hst === 7n) || (hst === 8n) || (hst === 11n)) ? hst : 0n);
    return xalScanLoop(s, ni, n, depth, null, nhst, hkind, hname, pc, defuns, ldefuns, topOrd, refs, nmst);
  }
}

/** Advance over quote prefixes and record the implicit proper-list reference for splicing. */
// local
/** @param {string} s @param {bigint} i @param {bigint} n @param {bigint} depth @param {bigint} hst @param {bigint} hkind @param {string} hname @param {bigint} pc @param {XalIntmap} defuns @param {XalIntmap} ldefuns @param {readonly XalStrintpair[]} topOrd @param {XalUniqstrset} refs @param {readonly unknown[]} mst @param {bigint} bdepth @param {bigint} c @param {boolean} inMod @returns {readonly unknown[]} */
function xalScanQuote(s, i, n, depth, hst, hkind, hname, pc, defuns, ldefuns, topOrd, refs, mst, bdepth, c, inMod) {
  const isSpl = (
    al_bool((c === 44n)) &&
    (al_bool((al_wrap((i + 1n)) < n)) && al_bool((al_at(s, al_wrap((i + 1n))) === 64n)))
  );
  const ni = (al_truthy(isSpl) ? al_wrap((i + 2n)) : al_wrap((i + 1n)));
  const nrefs = (al_truthy(isSpl) ? mapPut(refs, "xa-std-proper-list-p", true) : refs);
  const mstS = (
    al_truthy(isSpl)
      ? (
        al_truthy(inMod)
          ? mapPut(mst, 13n, mapPut(al_at(mst, 13n), "xa-std-proper-list-p", true))
          : mapPut(mst, 12n, mapPut(al_at(mst, 12n), "xa-std-proper-list-p", true))
      )
      : mst
  );
  if ((depth === bdepth)) {
    return xalScanLoop(s, ni, n, depth, (al_bool((c === 39n)) || al_bool((c === 96n))), 0n, 0n, "", 0n, defuns, ldefuns, topOrd, nrefs, mstS);
  } else if (al_truthy(xalScanInHdrP(hst))) {
    const [d2, ld2, to2, nmst] = xalRecFormDef(hkind, hname, pc, al_at(mstS, 7n), (((hst === 14n) || (hst === 17n)) ? al_at(mstS, 10n) : 0n), mstS, defuns, ldefuns, topOrd);
    return xalScanLoop(s, ni, n, depth, null, 0n, 0n, "", 0n, d2, ld2, to2, nrefs, nmst);
  } else {
    const nmst0 = (((hst === 8n) || (hst === 7n)) ? xalPushDeclTok(mstS, al_sub(s, i, ni)) : mstS);
    const nmst = (
      ((hst === 4n) && (depth === al_wrap((bdepth + 3n))))
        ? mapPut(nmst0, 8n, al_wrap((al_at(nmst0, 8n) + 1n)))
        : nmst0
    );
    const nhst = (((hst === 4n) || (hst === 7n) || (hst === 8n) || (hst === 11n)) ? hst : 0n);
    return xalScanLoop(s, ni, n, depth, null, nhst, hkind, hname, pc, defuns, ldefuns, topOrd, nrefs, nmst);
  }
}

/** Advance past a vector opener without treating it as an executable form head. */
// local
/** @param {string} s @param {bigint} i @param {bigint} n @param {bigint} depth @param {bigint} hst @param {bigint} hkind @param {string} hname @param {bigint} pc @param {XalIntmap} defuns @param {XalIntmap} ldefuns @param {readonly XalStrintpair[]} topOrd @param {XalUniqstrset} refs @param {readonly unknown[]} mst @param {bigint} bdepth @returns {readonly unknown[]} */
function xalScanVector(s, i, n, depth, hst, hkind, hname, pc, defuns, ldefuns, topOrd, refs, mst, bdepth) {
  if ((depth === bdepth)) {
    return xalScanLoop(s, al_wrap((i + 2n)), n, al_wrap((depth + 1n)), null, 0n, 0n, "", 0n, defuns, ldefuns, topOrd, refs, mst);
  } else if (al_truthy(xalScanInHdrP(hst))) {
    const [d2, ld2, to2, nmst] = xalRecFormDef(hkind, hname, pc, al_at(mst, 7n), ((hst === 17n) ? al_at(mst, 10n) : 0n), mst, defuns, ldefuns, topOrd);
    return xalScanLoop(s, al_wrap((i + 2n)), n, al_wrap((depth + 1n)), null, 0n, 0n, "", 0n, d2, ld2, to2, refs, nmst);
  } else {
    const nmst0 = (((hst === 7n) || (hst === 8n)) ? xalPushDeclTok(mst, "#(") : mst);
    const nmst = (
      ((hst === 4n) && (depth === al_wrap((bdepth + 3n))))
        ? mapPut(nmst0, 8n, al_wrap((al_at(nmst0, 8n) + 1n)))
        : nmst0
    );
    const nhst = (((hst === 4n) || (hst === 7n) || (hst === 8n) || (hst === 11n)) ? hst : 0n);
    return xalScanLoop(s, al_wrap((i + 2n)), n, al_wrap((depth + 1n)), null, nhst, hkind, hname, pc, defuns, ldefuns, topOrd, refs, nmst);
  }
}

/** Enter a list and advance the form-head, parameter or capability scan state. */
// local
/** @param {string} s @param {bigint} i @param {bigint} n @param {bigint} depth @param {boolean} tq @param {bigint} hst @param {bigint} hkind @param {string} hname @param {bigint} pc @param {XalIntmap} defuns @param {XalIntmap} ldefuns @param {readonly XalStrintpair[]} topOrd @param {XalUniqstrset} refs @param {readonly unknown[]} mst @param {bigint} bdepth @returns {readonly unknown[]} */
function xalScanOpen(s, i, n, depth, tq, hst, hkind, hname, pc, defuns, ldefuns, topOrd, refs, mst, bdepth) {
  if ((depth === bdepth)) {
    if (al_truthy(tq)) {
      return xalScanLoop(s, al_wrap((i + 1n)), n, al_wrap((depth + 1n)), null, 0n, 0n, "", 0n, defuns, ldefuns, topOrd, refs, mst);
    } else {
      return xalScanLoop(s, al_wrap((i + 1n)), n, al_wrap((depth + 1n)), null, 1n, 0n, "", 0n, defuns, ldefuns, topOrd, refs, mst);
    }
  } else if (((depth === al_wrap((bdepth + 1n))) && (hst === 2n))) {
    return xalScanLoop(s, al_wrap((i + 1n)), n, al_wrap((depth + 1n)), null, 15n, hkind, "", 0n, defuns, ldefuns, topOrd, refs, mapPut(mapPut(mapPut(mst, 7n, 0n), 8n, 0n), 10n, 0n));
  } else if (((depth === al_wrap((bdepth + 2n))) && (hst === 16n))) {
    return xalScanLoop(s, al_wrap((i + 1n)), n, al_wrap((depth + 1n)), null, 18n, hkind, hname, 0n, defuns, ldefuns, topOrd, refs, mst);
  } else if (((depth === al_wrap((bdepth + 1n))) && (hst === 3n))) {
    return xalScanLoop(s, al_wrap((i + 1n)), n, al_wrap((depth + 1n)), null, 4n, hkind, hname, 0n, defuns, ldefuns, topOrd, refs, mapPut(mapPut(mapPut(mst, 7n, 0n), 8n, 0n), 10n, 0n));
  } else if (((depth === al_wrap((bdepth + 2n))) && (hst === 4n))) {
    return xalScanLoop(s, al_wrap((i + 1n)), n, al_wrap((depth + 1n)), null, 4n, hkind, hname, al_wrap((pc + 1n)), defuns, ldefuns, topOrd, refs, mapPut(mst, 8n, 0n));
  } else if (((depth === al_wrap((bdepth + 1n))) && ((hst === 9n) || (hst === 12n)))) {
    return xalScanLoop(s, al_wrap((i + 1n)), n, al_wrap((depth + 1n)), null, 13n, hkind, hname, pc, defuns, ldefuns, topOrd, refs, mapPut(mst, 10n, 0n));
  } else if (((depth === al_wrap((bdepth + 1n))) && (hst === 10n))) {
    return xalScanLoop(s, al_wrap((i + 1n)), n, al_wrap((depth + 1n)), null, 11n, hkind, hname, pc, defuns, ldefuns, topOrd, refs, mst);
  } else if (((hst === 13n) || (hst === 14n) || (hst === 17n))) {
    const [d2, ld2, to2, nmst] = xalRecFormDef(hkind, hname, pc, al_at(mst, 7n), ((hst === 17n) ? al_at(mst, 10n) : 0n), mst, defuns, ldefuns, topOrd);
    return xalScanLoop(s, al_wrap((i + 1n)), n, al_wrap((depth + 1n)), null, 0n, 0n, "", 0n, d2, ld2, to2, refs, nmst);
  } else {
    const nmst0 = (((hst === 7n) || (hst === 8n)) ? xalPushDeclTok(mst, "(") : mst);
    const nmst = (
      ((hst === 4n) && (depth === al_wrap((bdepth + 3n))))
        ? mapPut(nmst0, 8n, al_wrap((al_at(nmst0, 8n) + 1n)))
        : nmst0
    );
    const nhst = (((hst === 4n) || (hst === 7n) || (hst === 8n) || (hst === 11n)) ? hst : 0n);
    return xalScanLoop(s, al_wrap((i + 1n)), n, al_wrap((depth + 1n)), null, nhst, hkind, hname, pc, defuns, ldefuns, topOrd, refs, nmst);
  }
}

/** Close a list, recording the completed header or flushing a completed module. */
// local
/** @param {string} s @param {bigint} i @param {bigint} n @param {bigint} depth @param {bigint} hst @param {bigint} hkind @param {string} hname @param {bigint} pc @param {XalIntmap} defuns @param {XalIntmap} ldefuns @param {readonly XalStrintpair[]} topOrd @param {XalUniqstrset} refs @param {readonly unknown[]} mst @param {bigint} bdepth @param {boolean} inMod @param {string} curMod @returns {readonly unknown[]} */
function xalScanClose(s, i, n, depth, hst, hkind, hname, pc, defuns, ldefuns, topOrd, refs, mst, bdepth, inMod, curMod) {
  if ((depth === 0n)) {
    return xalScanLoop(s, al_wrap((i + 1n)), n, 0n, null, 0n, 0n, "", 0n, defuns, ldefuns, topOrd, refs, mst);
  } else if (((depth === 1n) && al_truthy(inMod))) {
    const [d2, ld2, to2, u2, c2] = xalFinalizeModDefsLoop(curMod, al_at(mst, 1n), reverse(al_at(mst, 2n)), defuns, ldefuns, topOrd, al_at(mst, 9n), al_at(mst, 11n));
    const tr2 = xalFlushModRefs(mst);
    const __th_1 = xalT18cModBor(curMod, al_at(mst, 1n), al_at(mst, 2n), al_at(mst, 15n));
    const __th_2 = mapPut(mapPut(mapPut(mapPut(mapPut(mapPut(mapPut(mapPut(mapPut(mapPut(mapPut(mst, 0n, ""), 1n, new Map()), 2n, null), 7n, 0n), 8n, 0n), 9n, u2), 10n, 0n), 11n, c2), 12n, tr2), 13n, new Map()), 15n, __th_1);
    return xalScanLoop(s, al_wrap((i + 1n)), n, 0n, null, 0n, 0n, "", 0n, d2, ld2, to2, refs, __th_2);
  } else if (((depth === al_wrap((bdepth + 2n))) && (hst === 16n))) {
    return xalScanLoop(s, al_wrap((i + 1n)), n, al_wrap((depth - 1n)), null, 3n, hkind, hname, 0n, defuns, ldefuns, topOrd, refs, mapPut(mapPut(mapPut(mst, 7n, 0n), 8n, 0n), 10n, 0n));
  } else if (((depth === al_wrap((bdepth + 3n))) && (hst === 18n))) {
    return xalScanLoop(s, al_wrap((i + 1n)), n, al_wrap((depth - 1n)), null, 16n, hkind, hname, 0n, defuns, ldefuns, topOrd, refs, mst);
  } else if (((depth === al_wrap((bdepth + 2n))) && (hst === 4n))) {
    return xalScanLoop(s, al_wrap((i + 1n)), n, al_wrap((depth - 1n)), null, 9n, hkind, hname, pc, defuns, ldefuns, topOrd, refs, mapPut(mst, 10n, 0n));
  } else if (((depth === al_wrap((bdepth + 1n))) &&
    ((hst === 9n) || (hst === 10n) || (hst === 12n) || (hst === 17n)))) {
    const [d2, ld2, to2, nmst] = xalRecFormDef(hkind, hname, pc, al_at(mst, 7n), 0n, mst, defuns, ldefuns, topOrd);
    return xalScanLoop(s, al_wrap((i + 1n)), n, al_wrap((depth - 1n)), null, 0n, 0n, "", 0n, d2, ld2, to2, refs, nmst);
  } else if (((depth === al_wrap((bdepth + 2n))) && ((hst === 13n) || (hst === 14n)))) {
    const cm = ((hst === 14n) ? al_at(mst, 10n) : 0n);
    if ((cm > 0n)) {
      return xalScanLoop(s, al_wrap((i + 1n)), n, al_wrap((depth - 1n)), null, 17n, hkind, hname, pc, defuns, ldefuns, topOrd, refs, mapPut(mst, 10n, cm));
    } else {
      const [d2, ld2, to2, nmst] = xalRecFormDef(hkind, hname, pc, al_at(mst, 7n), 0n, mst, defuns, ldefuns, topOrd);
      return xalScanLoop(s, al_wrap((i + 1n)), n, al_wrap((depth - 1n)), null, 0n, 0n, "", 0n, d2, ld2, to2, refs, nmst);
    }
  } else {
    const nd = al_wrap((depth - 1n));
    const inDecl = (al_bool((hst === 6n)) || (al_bool((hst === 7n)) || al_bool((hst === 8n))));
    const nmst = (al_truthy(inDecl) ? xalPushDeclTok(mst, ")") : mst);
    const nhst = (((hst === 4n) && (nd >= al_wrap((bdepth + 2n)))) ? 4n : ((hst === 11n) ? ((nd >= al_wrap((bdepth + 2n))) ? 11n : 12n) : (((hst === 7n) && (nd >= al_wrap((bdepth + 1n)))) ? 7n : (((hst === 8n) && (nd >= al_wrap((bdepth + 1n)))) ? 8n : 0n))));
    return xalScanLoop(s, al_wrap((i + 1n)), n, nd, null, nhst, hkind, hname, pc, defuns, ldefuns, topOrd, refs, nmst);
  }
}

/** Consume an atom in a return, capability or generic header, or resume scanning the body. */
// local
/** @param {string} s @param {bigint} e @param {bigint} n @param {bigint} depth @param {bigint} hst @param {bigint} hkind @param {string} hname @param {bigint} pc @param {XalIntmap} defuns @param {XalIntmap} ldefuns @param {readonly XalStrintpair[]} topOrd @param {XalUniqstrset} nrefs @param {readonly unknown[]} mstTr @param {boolean} isSym @param {string} tok @returns {readonly unknown[]} */
function xalScanAtomTail(s, e, n, depth, hst, hkind, hname, pc, defuns, ldefuns, topOrd, nrefs, mstTr, isSym, tok) {
  if ((hst === 9n)) {
    if ((al_truthy(isSym) && al_equal(tok, "->"))) {
      return xalScanLoop(s, e, n, depth, null, 10n, hkind, hname, pc, defuns, ldefuns, topOrd, nrefs, mstTr);
    } else {
      const cm = (al_truthy(isSym) ? xalCapTokMask(tok) : 0n);
      if ((cm > 0n)) {
        return xalScanLoop(s, e, n, depth, null, 17n, hkind, hname, pc, defuns, ldefuns, topOrd, nrefs, mapPut(mstTr, 10n, cm));
      } else {
        const [d2, ld2, to2, nmst] = xalRecFormDef(hkind, hname, pc, al_at(mstTr, 7n), 0n, mstTr, defuns, ldefuns, topOrd);
        return xalScanLoop(s, e, n, depth, null, 0n, 0n, "", 0n, d2, ld2, to2, nrefs, nmst);
      }
    }
  } else if ((hst === 10n)) {
    return xalScanLoop(s, e, n, depth, null, 12n, hkind, hname, pc, defuns, ldefuns, topOrd, nrefs, mstTr);
  } else if ((hst === 11n)) {
    return xalScanLoop(s, e, n, depth, null, 11n, hkind, hname, pc, defuns, ldefuns, topOrd, nrefs, mstTr);
  } else if ((hst === 12n)) {
    const cm = (al_truthy(isSym) ? xalCapTokMask(tok) : 0n);
    if ((cm > 0n)) {
      return xalScanLoop(s, e, n, depth, null, 17n, hkind, hname, pc, defuns, ldefuns, topOrd, nrefs, mapPut(mstTr, 10n, cm));
    } else {
      const [d2, ld2, to2, nmst] = xalRecFormDef(hkind, hname, pc, al_at(mstTr, 7n), 0n, mstTr, defuns, ldefuns, topOrd);
      return xalScanLoop(s, e, n, depth, null, 0n, 0n, "", 0n, d2, ld2, to2, nrefs, nmst);
    }
  } else if ((hst === 13n)) {
    const cm = (
      (al_truthy(isSym) && (al_len(tok) >= 2n) && (al_at(tok, 0n) === 33n))
        ? xalCapTokMask(tok)
        : -1n
    );
    if ((cm >= 0n)) {
      return xalScanLoop(s, e, n, depth, null, 14n, hkind, hname, pc, defuns, ldefuns, topOrd, nrefs, mapPut(mstTr, 10n, cm));
    } else {
      const [d2, ld2, to2, nmst] = xalRecFormDef(hkind, hname, pc, al_at(mstTr, 7n), 0n, mstTr, defuns, ldefuns, topOrd);
      return xalScanLoop(s, e, n, depth, null, 0n, 0n, "", 0n, d2, ld2, to2, nrefs, nmst);
    }
  } else if ((hst === 14n)) {
    const cm = (al_truthy(isSym) ? (al_at(mstTr, 10n) | xalCapTokMask(tok)) : al_at(mstTr, 10n));
    return xalScanLoop(s, e, n, depth, null, 14n, hkind, hname, pc, defuns, ldefuns, topOrd, nrefs, mapPut(mstTr, 10n, cm));
  } else if ((hst === 15n)) {
    if ((!al_truthy(isSym))) {
      return xalScanLoop(s, e, n, depth, null, 0n, 0n, "", 0n, defuns, ldefuns, topOrd, nrefs, mstTr);
    } else {
      return xalScanLoop(s, e, n, depth, null, 16n, hkind, tok, 0n, defuns, ldefuns, topOrd, nrefs, mapPut(mapPut(mapPut(mstTr, 7n, 0n), 8n, 0n), 10n, 0n));
    }
  } else if ((hst === 16n)) {
    if (al_truthy(isSym)) {
      return xalScanLoop(s, e, n, depth, null, 16n, hkind, hname, 0n, defuns, ldefuns, topOrd, nrefs, mstTr);
    } else {
      return xalScanLoop(s, e, n, depth, null, 0n, 0n, "", 0n, defuns, ldefuns, topOrd, nrefs, mstTr);
    }
  } else if ((hst === 18n)) {
    if (al_truthy(isSym)) {
      return xalScanLoop(s, e, n, depth, null, 18n, hkind, hname, 0n, defuns, ldefuns, topOrd, nrefs, mstTr);
    } else {
      return xalScanLoop(s, e, n, depth, null, 0n, 0n, "", 0n, defuns, ldefuns, topOrd, nrefs, mstTr);
    }
  } else if ((hst === 17n)) {
    const [d2, ld2, to2, nmst] = xalRecFormDef(hkind, hname, pc, al_at(mstTr, 7n), al_at(mstTr, 10n), mstTr, defuns, ldefuns, topOrd);
    return xalScanLoop(s, e, n, depth, null, 0n, 0n, "", 0n, d2, ld2, to2, nrefs, nmst);
  } else {
    return xalScanLoop(s, e, n, depth, null, 0n, 0n, "", 0n, defuns, ldefuns, topOrd, nrefs, mstTr);
  }
}

/** Process form heads, parameters and module declarations after collecting atom references. */
// local
/** @param {string} s @param {bigint} e @param {bigint} n @param {bigint} depth @param {bigint} hst @param {bigint} hkind @param {string} hname @param {bigint} pc @param {XalIntmap} defuns @param {XalIntmap} ldefuns @param {readonly XalStrintpair[]} topOrd @param {XalUniqstrset} nrefs @param {readonly unknown[]} mstTr @param {boolean} isSym @param {string} tok @param {bigint} bdepth @param {boolean} inMod @param {boolean} isInt @param {bigint} c @returns {readonly unknown[]} */
function xalScanAtomHead(s, e, n, depth, hst, hkind, hname, pc, defuns, ldefuns, topOrd, nrefs, mstTr, isSym, tok, bdepth, inMod, isInt, c) {
  if ((depth === bdepth)) {
    return xalScanLoop(s, e, n, depth, null, 0n, 0n, "", 0n, defuns, ldefuns, topOrd, nrefs, mstTr);
  } else if ((hst === 1n)) {
    if ((al_equal(tok, "defun") || al_equal(tok, "def"))) {
      return xalScanLoop(s, e, n, depth, null, 2n, 1n, "", 0n, defuns, ldefuns, topOrd, nrefs, mstTr);
    } else if ((al_equal(tok, "defun-local") || al_equal(tok, "def-"))) {
      return xalScanLoop(s, e, n, depth, null, 2n, 2n, "", 0n, defuns, ldefuns, topOrd, nrefs, mstTr);
    } else if (((!al_truthy(inMod)) && al_equal(tok, "module"))) {
      return xalScanLoop(s, e, n, depth, null, 5n, 0n, "", 0n, defuns, ldefuns, topOrd, nrefs, mstTr);
    } else if (al_equal(tok, "import")) {
      return xalScanLoop(s, e, n, depth, null, 6n, 0n, "", 0n, defuns, ldefuns, topOrd, nrefs, xalDeclStart(mstTr, "import"));
    } else if ((al_truthy(inMod) && al_equal(tok, "export"))) {
      return xalScanLoop(s, e, n, depth, null, 7n, 0n, "", 0n, defuns, ldefuns, topOrd, nrefs, xalDeclStart(mstTr, "export"));
    } else if ((al_equal(tok, "struct") ||
      al_equal(tok, "defstruct") ||
      al_equal(tok, "newtype") ||
      al_equal(tok, "data") ||
      al_equal(tok, "type") ||
      al_equal(tok, "trait") ||
      al_equal(tok, "impl") ||
      al_equal(tok, "defmacro") ||
      al_equal(tok, "extern-c") ||
      al_equal(tok, "export-c"))) {
      return xalScanLoop(s, e, n, depth, null, 8n, 0n, "", 0n, defuns, ldefuns, topOrd, nrefs, xalDeclStart(mstTr, tok));
    } else {
      return xalScanLoop(s, e, n, depth, null, 0n, 0n, "", 0n, defuns, ldefuns, topOrd, nrefs, mstTr);
    }
  } else if ((hst === 2n)) {
    if (al_truthy(isInt)) {
      return xalScanLoop(s, e, n, depth, null, 0n, 0n, "", 0n, defuns, ldefuns, topOrd, nrefs, mstTr);
    } else {
      return xalScanLoop(s, e, n, depth, null, 3n, hkind, tok, 0n, defuns, ldefuns, topOrd, nrefs, mapPut(mapPut(mapPut(mapPut(mstTr, 7n, 0n), 8n, 0n), 10n, 0n), 14n, 0n));
    }
  } else if ((hst === 3n)) {
    if (((!(c === 124n)) && al_equal(tok, "nil"))) {
      return xalScanLoop(s, e, n, depth, null, 9n, hkind, hname, 0n, defuns, ldefuns, topOrd, nrefs, mapPut(mapPut(mapPut(mstTr, 7n, 0n), 8n, 0n), 10n, 0n));
    } else {
      return xalScanLoop(s, e, n, depth, null, 0n, 0n, "", 0n, defuns, ldefuns, topOrd, nrefs, mstTr);
    }
  } else if ((hst === 4n)) {
    if ((depth === al_wrap((bdepth + 2n)))) {
      const npc = ((al_truthy(isSym) && (!(al_equal(tok, "&rest")))) ? al_wrap((pc + 1n)) : pc);
      return xalScanLoop(s, e, n, depth, null, 4n, hkind, hname, npc, defuns, ldefuns, topOrd, nrefs, mstTr);
    } else {
      const nmst = ((depth === al_wrap((bdepth + 3n))) ? (() => {
        const ptok = al_at(mstTr, 8n);
        const k = al_wrap((pc - 1n));
        const isBang = (
          (ptok === 1n)
            ? (
              al_truthy(isSym)
                ? (
                  al_bool((al_len(tok) >= 2n)) &&
                  (al_bool((al_at(tok, 0n) === 33n)) && (al_bool((k >= 0n)) && al_bool((k < 60n))))
                )
                : null
            )
            : null
        );
        const um0 = al_at(mstTr, 7n);
        const um1 = (
          (al_truthy(isBang) && ((um0 & al_wrap((1n << (k & 63n)))) === 0n))
            ? (um0 | al_wrap((1n << (k & 63n))))
            : um0
        );
        return mapPut(mapPut(mstTr, 7n, um1), 8n, al_wrap((ptok + 1n)));
      })() : (((depth === al_wrap((bdepth + 4n))) &&
        al_truthy(isSym) &&
        (al_equal(tok, "!unique") ||
          al_equal(tok, "!vec") ||
          al_equal(tok, "!map") ||
          al_equal(tok, "!record") ||
          al_equal(tok, "!i64-vec") ||
          al_equal(tok, "!f64-vec") ||
          al_equal(tok, "!f32-vec") ||
          al_equal(tok, "!i32-vec") ||
          al_equal(tok, "!u8-vec")) &&
        (al_at(mstTr, 8n) === 2n)) ? (() => {
        const k = al_wrap((pc - 1n));
        const um0 = al_at(mstTr, 7n);
        const um1 = (
          ((k >= 0n) && (k < 60n) && ((um0 & al_wrap((1n << (k & 63n)))) === 0n))
            ? (um0 | al_wrap((1n << (k & 63n))))
            : um0
        );
        return mapPut(mstTr, 7n, um1);
      })() : mstTr));
      return xalScanLoop(s, e, n, depth, null, 4n, hkind, hname, pc, defuns, ldefuns, topOrd, nrefs, mapPut(nmst, 14n, xalT18cScanBorBit(mstTr, al_wrap((depth - bdepth)), pc, isSym, tok)));
    }
  } else if ((hst === 5n)) {
    if ((al_truthy(isSym) && (!(al_equal(tok, "nil"))) && (!(al_equal(tok, "t"))))) {
      const nmst = mapPut(mapPut(mapPut(mapPut(mapPut(mstTr, 0n, tok), 1n, new Map()), 2n, null), 5n, mapPut(al_at(mstTr, 5n), tok, true)), 13n, new Map());
      return xalScanLoop(s, e, n, depth, null, 0n, 0n, "", 0n, defuns, ldefuns, topOrd, nrefs, nmst);
    } else {
      return xalScanLoop(s, e, n, depth, null, 0n, 0n, "", 0n, defuns, ldefuns, topOrd, nrefs, mstTr);
    }
  } else if ((hst === 6n)) {
    const nmst0 = xalPushDeclTok(mstTr, tok);
    const nmst = (
      (al_truthy(isSym) && (!(al_equal(tok, "nil"))) && (!(al_equal(tok, "t"))))
        ? mapPut(nmst0, 4n, mapPut(al_at(nmst0, 4n), tok, true))
        : nmst0
    );
    return xalScanLoop(s, e, n, depth, null, 8n, 0n, "", 0n, defuns, ldefuns, topOrd, nrefs, nmst);
  } else if ((hst === 7n)) {
    const nmst0 = xalPushDeclTok(mstTr, tok);
    const nmst = (
      (al_truthy(isSym) &&
        (depth === al_wrap((bdepth + 1n))) &&
        (!(al_equal(tok, "nil"))) &&
        (!(al_equal(tok, "t"))))
        ? mapPut(nmst0, 1n, mapPut(al_at(nmst0, 1n), tok, true))
        : nmst0
    );
    return xalScanLoop(s, e, n, depth, null, 7n, 0n, "", 0n, defuns, ldefuns, topOrd, nrefs, nmst);
  } else if ((hst === 8n)) {
    return xalScanLoop(s, e, n, depth, null, 8n, 0n, "", 0n, defuns, ldefuns, topOrd, nrefs, xalPushDeclTok(mstTr, tok));
  } else {
    return xalScanAtomTail(s, e, n, depth, hst, hkind, hname, pc, defuns, ldefuns, topOrd, nrefs, mstTr, isSym, tok);
  }
}

/** Classify an atom and collect its global and module-scoped references before dispatching its header state. */
// local
/** @param {string} s @param {bigint} i @param {bigint} n @param {bigint} depth @param {bigint} hst @param {bigint} hkind @param {string} hname @param {bigint} pc @param {XalIntmap} defuns @param {XalIntmap} ldefuns @param {readonly XalStrintpair[]} topOrd @param {XalUniqstrset} refs @param {readonly unknown[]} mst @param {bigint} bdepth @param {boolean} inMod @param {bigint} c @returns {readonly unknown[]} */
function xalScanAtom(s, i, n, depth, hst, hkind, hname, pc, defuns, ldefuns, topOrd, refs, mst, bdepth, inMod, c) {
  const [e, hasUp] = (
  (c === 124n)
    ? [xalSkipBarSym(s, al_wrap((i + 1n)), n), null]
    : xalScanLispAtom(s, al_wrap((i + 1n)), n, (al_bool((c >= 65n)) && al_bool((c <= 90n))))
);
  const isDot = (al_bool((al_wrap((e - i)) === 1n)) && al_bool((c === 46n)));
  const isInt = (
    (!al_truthy(isDot))
      ? (((c === 45n) || ((c >= 48n) && (c <= 57n))) ? xalIsIntSlice(s, i, e) : null)
      : null
  );
  const isSym = (al_bool((!al_truthy(isDot))) && al_bool((!al_truthy(isInt))));
  const rawTok = (
    (al_truthy(isSym) || (!(hst === 0n)))
      ? ((c === 124n) ? xalBarName(al_sub(s, i, e)) : al_sub(s, i, e))
      : ""
  );
  const tok = (al_truthy(hasUp) ? stringDowncase(rawTok) : rawTok);
  const isUspl = (al_truthy(isSym) ? al_equal(tok, "unquote-splicing") : null);
  const nrefs0 = (al_truthy(isSym) ? mapPut(refs, tok, true) : refs);
  const nrefs = (al_truthy(isUspl) ? mapPut(nrefs0, "xa-std-proper-list-p", true) : nrefs0);
  const mstTr0 = (
    al_truthy(isSym)
      ? (
        al_truthy(inMod)
          ? mapPut(mst, 13n, mapPut(al_at(mst, 13n), tok, true))
          : mapPut(mst, 12n, mapPut(al_at(mst, 12n), tok, true))
      )
      : mst
  );
  const mstTr = (
    al_truthy(isUspl)
      ? (
        al_truthy(inMod)
          ? mapPut(mstTr0, 13n, mapPut(al_at(mstTr0, 13n), "xa-std-proper-list-p", true))
          : mapPut(mstTr0, 12n, mapPut(al_at(mstTr0, 12n), "xa-std-proper-list-p", true))
      )
      : mstTr0
  );
  if ((hst === 0n)) {
    return xalScanLoop(s, e, n, depth, null, 0n, 0n, "", 0n, defuns, ldefuns, topOrd, nrefs, mstTr);
  } else {
    return xalScanAtomHead(s, e, n, depth, hst, hkind, hname, pc, defuns, ldefuns, topOrd, nrefs, mstTr, isSym, tok, bdepth, inMod, isInt, c);
  }
}

/** Single-pass tail-recursive Lisp scanner collecting defun arities, module exports, imports, refs, decl hashes, and !unique/cap masks. */
/** @param {string} s @param {bigint} i @param {bigint} n @param {bigint} depth @param {boolean} tq @param {bigint} hst @param {bigint} hkind @param {string} hname @param {bigint} pc @param {XalIntmap} defuns @param {XalIntmap} ldefuns @param {readonly XalStrintpair[]} topOrd @param {XalUniqstrset} refs @param {readonly unknown[]} mst @returns {readonly unknown[]} */
function xalScanLoop(s, i, n, depth, tq, hst, hkind, hname, pc, defuns, ldefuns, topOrd, refs, mst) {
  const curMod = al_at(mst, 0n);
  const inMod = al_bool((!(al_len(curMod) === 0n)));
  const bdepth = (al_truthy(inMod) ? 1n : 0n);
  if ((i >= n)) {
    if (al_truthy(inMod)) {
      const [d2, ld2, to2, u2, c2] = xalFinalizeModDefsLoop(curMod, al_at(mst, 1n), reverse(al_at(mst, 2n)), defuns, ldefuns, topOrd, al_at(mst, 9n), al_at(mst, 11n));
      const mstb = mapPut(mst, 15n, xalT18cModBor(curMod, al_at(mst, 1n), al_at(mst, 2n), al_at(mst, 15n)));
      const dh16 = xalFinishScanDecls(u2, c2, mstb);
      const tr2 = xalFlushModRefs(mst);
      return [
        d2,
        ld2,
        reverse(to2),
        refs,
        al_at(mst, 4n),
        al_at(mst, 5n),
        al_at(mst, 3n),
        dh16,
        u2,
        c2,
        tr2,
        al_at(mstb, 15n)
      ];
    } else {
      const u2 = al_at(mst, 9n);
      const c2 = al_at(mst, 11n);
      const dh16 = xalFinishScanDecls(u2, c2, mst);
      return [
        defuns,
        ldefuns,
        reverse(topOrd),
        refs,
        al_at(mst, 4n),
        al_at(mst, 5n),
        al_at(mst, 3n),
        dh16,
        u2,
        c2,
        al_at(mst, 12n),
        al_at(mst, 15n)
      ];
    }
  } else {
    const c = al_at(s, i);
    if (((c === 32n) || (c === 10n) || (c === 9n) || (c === 13n))) {
      return xalScanLoop(s, bytesSkipWs(s, al_wrap((i + 1n))), n, depth, tq, hst, hkind, hname, pc, defuns, ldefuns, topOrd, refs, mst);
    } else if ((c === 59n)) {
      const nl = bytesFindByte(s, al_wrap((i + 1n)), 10n);
      const ni = ((nl < 0n) ? n : al_wrap((nl + 1n)));
      return xalScanLoop(s, ni, n, depth, tq, hst, hkind, hname, pc, defuns, ldefuns, topOrd, refs, mst);
    } else if ((c === 34n)) {
      return xalScanString(s, i, n, depth, hst, hkind, hname, pc, defuns, ldefuns, topOrd, refs, mst, bdepth);
    } else if (((c === 39n) || (c === 96n) || (c === 44n))) {
      return xalScanQuote(s, i, n, depth, hst, hkind, hname, pc, defuns, ldefuns, topOrd, refs, mst, bdepth, c, inMod);
    } else if (((c === 35n) && (al_wrap((i + 1n)) < n) && (al_at(s, al_wrap((i + 1n))) === 40n))) {
      return xalScanVector(s, i, n, depth, hst, hkind, hname, pc, defuns, ldefuns, topOrd, refs, mst, bdepth);
    } else if ((c === 40n)) {
      return xalScanOpen(s, i, n, depth, tq, hst, hkind, hname, pc, defuns, ldefuns, topOrd, refs, mst, bdepth);
    } else if ((c === 41n)) {
      return xalScanClose(s, i, n, depth, hst, hkind, hname, pc, defuns, ldefuns, topOrd, refs, mst, bdepth, inMod, curMod);
    } else {
      return xalScanAtom(s, i, n, depth, hst, hkind, hname, pc, defuns, ldefuns, topOrd, refs, mst, bdepth, inMod, c);
    }
  }
}

/** Return the byte offset immediately after an optional Unix `#!` shebang line at offset 0 (0 if absent). */
/** @param {string} s @param {bigint} n @returns {bigint} */
function xalSkipShebang(s, n) {
  if (((n >= 2n) && (al_at(s, 0n) === 35n) && (al_at(s, 1n) === 33n))) {
    const nl = bytesFindByte(s, 2n, 10n);
    if ((nl < 0n)) {
      return n;
    } else {
      return al_wrap((nl + 1n));
    }
  } else {
    return 0n;
  }
}

/** Run the single-pass signature scanner over a source string to produce module/signature metadata. */
/** @param {string} src @returns {readonly unknown[]} */
function xalScanSigs(src) {
  const n = al_len(src);
  return xalScanLoop(src, xalSkipShebang(src, n), n, 0n, null, 0n, 0n, "", 0n, new Map(), new Map(), null, new Map(), [
    "",
    new Map(),
    null,
    new Map(),
    new Map(),
    new Map(),
    null,
    0n,
    0n,
    new Map(),
    0n,
    new Map(),
    new Map(),
    new Map(),
    0n,
    new Map()
  ]);
}

/** Pack ordered (name . arity) public definitions into binary [u32 slen, name, u32 arity] records. */
/** @param {readonly XalStrintpair[]} xs @param {XalStrlist} acc @returns {string} */
function xalPackTopOrdLoop(xs, acc) {
  if ((xs === null)) {
    if ((acc === null)) {
      return "";
    } else {
      return bytesConcat(reverse(acc));
    }
  } else {
    const p = head(xs);
    const nm = head(p);
    const ar = tail(p);
    return xalPackTopOrdLoop(tail(xs), cons(bytesU32(ar), cons(nm, cons(bytesU32(al_len(nm)), acc))));
  }
}

/** Pack candidate external symbol references (excluding locally defined functions) for dependency resolution. */
/** @param {XalStrlist} keys @param {XalIntmap} defuns @param {XalIntmap} ldefuns @param {XalStrset} modRaw @param {XalStrset} topRefs @param {XalStrlist} acc @returns {string} */
function xalPackExtCandsLoop(keys, defuns, ldefuns, modRaw, topRefs, acc) {
  if ((keys === null)) {
    if ((acc === null)) {
      return "";
    } else {
      return bytesConcat(reverse(acc));
    }
  } else {
    const k = head(keys);
    if ((defuns.has(k) || ldefuns.has(k) || (modRaw.has(k) && (!topRefs.has(k))))) {
      return xalPackExtCandsLoop(tail(keys), defuns, ldefuns, modRaw, topRefs, acc);
    } else {
      return xalPackExtCandsLoop(tail(keys), defuns, ldefuns, modRaw, topRefs, cons(k, cons(bytesU32(al_len(k)), acc)));
    }
  }
}

/** Pack referenced symbols pruned by local defuns/module-locals so XIF meta lookup still sees sibling type names. */
/** @param {XalStrlist} keys @param {XalIntmap} defuns @param {XalIntmap} ldefuns @param {XalStrset} modRaw @param {XalStrset} topRefs @param {XalStrlist} acc @returns {string} */
function xalPackPrunedRefsLoop(keys, defuns, ldefuns, modRaw, topRefs, acc) {
  if ((keys === null)) {
    if ((acc === null)) {
      return "";
    } else {
      return bytesConcat(reverse(acc));
    }
  } else {
    const k = head(keys);
    if ((defuns.has(k) || ldefuns.has(k) || (modRaw.has(k) && (!topRefs.has(k))))) {
      return xalPackPrunedRefsLoop(tail(keys), defuns, ldefuns, modRaw, topRefs, cons(k, cons(bytesU32(al_len(k)), acc)));
    } else {
      return xalPackPrunedRefsLoop(tail(keys), defuns, ldefuns, modRaw, topRefs, acc);
    }
  }
}

/** Pack external module import names (excluding inline-defined modules) into binary records. */
/** @param {XalStrlist} keys @param {XalStrset} selfMods @param {XalStrlist} acc @returns {string} */
function xalPackImportsLoop(keys, selfMods, acc) {
  if ((keys === null)) {
    if ((acc === null)) {
      return "";
    } else {
      return bytesConcat(reverse(acc));
    }
  } else {
    const k = head(keys);
    if (selfMods.has(k)) {
      return xalPackImportsLoop(tail(keys), selfMods, acc);
    } else {
      return xalPackImportsLoop(tail(keys), selfMods, cons(k, cons(bytesU32(al_len(k)), acc)));
    }
  }
}

/**
 * Compact cached signature summary vec (12 slots: top-ord, ext-cands, imports, decls-h16, uniq-bin, cap-bin, pruned-refs, bor-bin):
 * 0:size 1:mtime 2:sig-entry-hash 3:has-std-parse 4:top-ord-bin 5:ext-cands-bin 6:imports-bin 7:decls-h16 8:uniq-bin 9:cap-bin 10:pruned-refs-bin
 * 11:bor-bin (Wave-T18 exported `&` borrow masks)
 * Scanner-semantics version mixed into XSG8 entry hashes and XPL2 plan keys; bump whenever xal-scan-sigs changes.
 */
/** @returns {string} */
function xalSigScannerVer() {
  return "xsg8-scan-v10";
}

/** Mix the active signature scanner version with a source file's SHA-256 so scanner upgrades invalidate stale _sigs_v8.bin entries. */
/** @param {string} srcHash16 @returns {string} */
function xalSigEntryHash(srcHash16) {
  return xalHash16Multi([xalSigScannerVer(), srcHash16]);
}

/** Scan a source file inside a temporary arena and pack its 12-slot XSG8 cached signature summary vector. */
/** @param {string} src @param {unknown} sz @param {unknown} mt @param {string} hash16 @returns {readonly unknown[]} */
function xalScanSummary(src, sz, mt, hash16) {
  {
    // with-arena
    const sig = xalScanSigs(src);
    const defuns = al_at(sig, 0n);
    const ldefuns = al_at(sig, 1n);
    const topOrd = al_at(sig, 2n);
    const refs = al_at(sig, 3n);
    const imports = al_at(sig, 4n);
    const selfMods = al_at(sig, 5n);
    const modRaw = al_at(sig, 6n);
    const dbin = al_at(sig, 7n);
    const ubin = xalPackU64Map(al_at(sig, 8n));
    const cbinCaps = xalPackU64Map(al_at(sig, 9n));
    const hasStd = (al_bool(defuns.has("xa-std-parse-lisp")) || al_bool(ldefuns.has("xa-std-parse-lisp")));
    const tbin = xalPackTopOrdLoop(topOrd, null);
    const refKeys = xalSortStrList(mapKeys(refs));
    const cbin = xalPackExtCandsLoop(refKeys, defuns, ldefuns, modRaw, al_at(sig, 10n), null);
    const pbin = xalPackPrunedRefsLoop(refKeys, defuns, ldefuns, modRaw, al_at(sig, 10n), null);
    const ibin = xalPackImportsLoop(xalSortStrList(mapKeys(imports)), selfMods, null);
    return [
      sz,
      mt,
      xalSigEntryHash(hash16),
      hasStd,
      tbin,
      cbin,
      ibin,
      dbin,
      ubin,
      cbinCaps,
      pbin,
      xalPackU64Map(al_at(sig, 11n))
    ];
  }
}

/**
 * Binary Sig Cache (_sigs_v8.bin, magic "XSG8": zero-decode-loop O(1) entry slicing!)
 * Serialize sorted signature cache map entries into the XSG8 binary blob.
 */
/** @param {XalStrlist} keys @param {XalVecmap} cmap @param {XalStrlist} acc @returns {string} */
function xalEncSigEntries(keys, cmap, acc) {
  if ((keys === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const p = head(keys);
    const ent = (cmap.get(p) ?? null);
    const sz = al_at(ent, 0n);
    const mt = al_at(ent, 1n);
    const h16 = al_at(ent, 2n);
    const hstd = (al_truthy(al_at(ent, 3n)) ? 1n : 0n);
    const tbin = al_at(ent, 4n);
    const cbin = al_at(ent, 5n);
    const ibin = al_at(ent, 6n);
    const dbin = al_at(ent, 7n);
    const ubin = al_at(ent, 8n);
    const cpbin = al_at(ent, 9n);
    const pbin = al_at(ent, 10n);
    const bbin = xalT18cSumBor(ent);
    const a1 = cons(p, cons(bytesU32(al_len(p)), acc));
    const __th_1 = cons(bytesU32(hstd), cons(h16, cons(bytesU64(mt), cons(bytesU64(sz), a1))));
    const __th_2 = cons(bytesU32(al_len(tbin)), __th_1);
    const __th_3 = cons(tbin, __th_2);
    const __th_4 = cons(bytesU32(al_len(cbin)), __th_3);
    const __th_5 = cons(cbin, __th_4);
    const __th_6 = cons(bytesU32(al_len(ibin)), __th_5);
    const __th_7 = cons(ibin, __th_6);
    const __th_8 = cons(bytesU32(al_len(dbin)), __th_7);
    const __th_9 = cons(dbin, __th_8);
    const __th_10 = cons(bytesU32(al_len(ubin)), __th_9);
    const __th_11 = cons(ubin, __th_10);
    const __th_12 = cons(bytesU32(al_len(cpbin)), __th_11);
    const __th_13 = cons(cpbin, __th_12);
    const __th_14 = cons(bytesU32(al_len(pbin)), __th_13);
    const __th_15 = cons(pbin, __th_14);
    const __th_16 = cons(bytesU32(al_len(bbin)), __th_15);
    const __th_17 = cons(bbin, __th_16);
    return xalEncSigEntries(tail(keys), cmap, __th_17);
  }
}

/** Atomically write and HMAC-sign the _sigs_v8.bin (XSG8) signature cache file. */
/** @param {string} key @param {string} cachePath @param {XalVecmap} cmap @caps (!io !fs) @returns {boolean} */
function xalSaveSigCache(key, cachePath, cmap) {
  const keys = xalSortStrList(mapKeys(cmap));
  const hdr = [bytesU32(xalListLen(keys)), "XSG8"];
  const blob = xalEncSigEntries(keys, cmap, hdr);
  return xalAtomicWriteAuth(key, blob, cachePath, 420n, "sigs");
}

/** Decode XSG8 binary signature cache entries into a path->summary-vector map with strict bounds checking. */
/** @param {string} buf @param {bigint} pos @param {bigint} n @param {bigint} rem @param {XalUniqvecmap} cmap @returns {XalUniqvecmap} */
function xalDecSigEntries(buf, pos, n, rem, cmap) {
  if ((rem <= 0n)) {
    if ((pos === n)) {
      return cmap;
    } else {
      throw new Error("Trailing bytes in XSG8 sig cache");
    }
  } else if ((pos >= n)) {
    throw new Error("Truncated XSG8 sig cache");
  } else {
    const [p, p1] = xalReadStrAt(buf, pos);
    const sz = xalReadU64At(buf, p1);
    const mt = xalReadU64At(buf, al_wrap((p1 + 8n)));
    const h16 = xalReadSliceAt(buf, al_wrap((p1 + 16n)), 64n, "XSG8 hash16");
    const hstd = al_bool((!(xalReadU32At(buf, al_wrap((p1 + 80n))) === 0n)));
    const tl = xalReadU32At(buf, al_wrap((p1 + 84n)));
    const t0 = al_wrap((p1 + 88n));
    const tbin = xalReadSliceAt(buf, t0, tl, "XSG8 top-ord");
    const t1 = al_wrap((t0 + tl));
    const cl = xalReadU32At(buf, t1);
    const c0 = al_wrap((t1 + 4n));
    const cbin = xalReadSliceAt(buf, c0, cl, "XSG8 ext-cands");
    const c1 = al_wrap((c0 + cl));
    const il = xalReadU32At(buf, c1);
    const i0 = al_wrap((c1 + 4n));
    const ibin = xalReadSliceAt(buf, i0, il, "XSG8 imports");
    const i1 = al_wrap((i0 + il));
    const dl = xalReadU32At(buf, i1);
    const d0 = al_wrap((i1 + 4n));
    const dbin = xalReadSliceAt(buf, d0, dl, "XSG8 decls");
    const d1 = al_wrap((d0 + dl));
    const ul = xalReadU32At(buf, d1);
    const u0 = al_wrap((d1 + 4n));
    const ubin = xalReadSliceAt(buf, u0, ul, "XSG8 uniqs");
    const u1 = al_wrap((u0 + ul));
    const cpl = xalReadU32At(buf, u1);
    const cp0 = al_wrap((u1 + 4n));
    const cpbin = xalReadSliceAt(buf, cp0, cpl, "XSG8 caps");
    const cp1 = al_wrap((cp0 + cpl));
    const pl = xalReadU32At(buf, cp1);
    const p0 = al_wrap((cp1 + 4n));
    const pbin = xalReadSliceAt(buf, p0, pl, "XSG8 pruned-refs");
    const p2 = al_wrap((p0 + pl));
    const bl = xalReadU32At(buf, p2);
    const b0 = al_wrap((p2 + 4n));
    const bbin = xalReadSliceAt(buf, b0, bl, "XSG8 borrows");
    const b1 = al_wrap((b0 + bl));
    return xalDecSigEntries(buf, b1, n, al_wrap((rem - 1n)), mapPut(cmap, p, [sz, mt, h16, hstd, tbin, cbin, ibin, dbin, ubin, cpbin, pbin, bbin]));
  }
}

/** Authenticate via HMAC-SHA256 and decode the XSG8 signature cache, returning an empty map on miss. */
/** @param {string} key @param {string} cachePath @caps (!fs-ro !try) @returns {XalVecmap} */
function xalLoadSigCache(key, cachePath) {
  const buf = xalReadAuthentic(key, cachePath);
  if ((buf === null)) {
    return new Map();
  } else if ((al_len(buf) < 8n)) {
    throw new Error("Truncated XSG8 sig cache header");
  } else if ((!(al_truthy(stringEqAt(buf, 0n, "XSG8"))))) {
    throw new Error("Invalid XSG8 sig cache header");
  } else {
    const cnt = xalReadU32At(buf, 4n);
    if (((cnt < 0n) || (cnt > 1000000n))) {
      throw new Error("Invalid XSG8 sig cache entry count");
    } else {
      const r = xaTry(
        (() => {
          return xalDecSigEntries(buf, 8n, al_len(buf), cnt, new Map());
        })
      );
      if (al_eq(al_at(r, 0n), sym("ok"))) {
        return al_at(r, 1n);
      } else {
        return new Map();
      }
    }
  }
}

/**
 * Format externs alist
 * Format extern signature alist entries (arity plus optional uniqueness and capability masks) as safely quoted S-expression strings.
 */
/** @param {readonly XalStranypair[]} xs @param {XalStrlist} acc @returns {XalStrlist} */
function xalFmtExternItems(xs, acc) {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const e = head(xs);
    const nm = formatSexp(head(e));
    const v = tail(e);
    const item = (
      pairp(v)
        ? (() => {
          const ar = head(v);
          const rest = tail(v);
          if ((pairp(rest) && pairp(tail(rest)))) {
            return bytesConcat(
              [
                "(",
                nm,
                " ",
                al_str(ar),
                " ",
                al_str(head(rest)),
                " ",
                al_str(head(tail(rest))),
                " . ",
                al_str(tail(tail(rest))),
                ")"
              ]
            );
          } else if (pairp(rest)) {
            return bytesConcat(["(", nm, " ", al_str(ar), " ", al_str(head(rest)), " . ", al_str(tail(rest)), ")"]);
          } else {
            return bytesConcat(["(", nm, " ", al_str(ar), " . ", al_str(rest), ")"]);
          }
        })()
        : bytesConcat(["(", nm, " . ", al_str(v), ")"])
    );
    return xalFmtExternItems(tail(xs), cons(item, acc));
  }
}

/** Render the externs signature list written to temporary compiler externs files. */
/** @param {readonly XalStranypair[]} externs @returns {string} */
function xalFormatExterns(externs) {
  if ((externs === null)) {
    return "()\n";
  } else {
    return bytesConcat(["(", stringJoin(xalFmtExternItems(externs, null), " "), ")\n"]);
  }
}

/** Parse non-comment manifest lines, resolving each entry relative to CWD or the manifest directory. */
/** @param {string} text @param {bigint} pos @param {bigint} n @param {string} manDir @param {XalStrlist} acc @caps (!fs-ro !try) */
function xalReadManifestLoop(text, pos, n, manDir, acc) {
  if ((pos >= n)) {
    return [reverse(acc), null];
  } else {
    const nl = bytesFindByte(text, pos, 10n);
    const rawEnd = ((nl < 0n) ? n : nl);
    const nxt = ((nl < 0n) ? n : al_wrap((nl + 1n)));
    const l0 = xalSkipWsL(text, pos, rawEnd);
    const l1 = xalTrimWsR(text, l0, rawEnd);
    if (((l0 >= l1) || (al_at(text, l0) === 35n))) {
      return xalReadManifestLoop(text, nxt, n, manDir, acc);
    } else {
      const line = al_sub(text, l0, l1);
      if (al_truthy(xalRegStatP(xalStatQuiet(line)))) {
        return xalReadManifestLoop(text, nxt, n, manDir, cons(line, acc));
      } else {
        const rel = xalPathJoin(manDir, line);
        if (al_truthy(xalRegStatP(xalStatQuiet(rel)))) {
          return xalReadManifestLoop(text, nxt, n, manDir, cons(rel, acc));
        } else {
          return [null, ("Manifest entry not found or not a regular file: " + line)];
        }
      }
    }
  }
}

/**
 * Cross-file duplicate top-level definitions (`def`/`defun`/`def-`/`defun-local` directly at file level; forms inside
 * `module` are namespaced and never collide) are a compile error in every build mode. Repeats inside one file keep
 * their historical meaning (the later definition wins). Unparsable files are left to the compiler to diagnose.
 * The linker gives each file its own scope for `def-`/`defun-local` helpers (a private helper may shadow a public name of
 * another file inside its own unit), so only two PUBLIC definitions of one name in different files are an error here
 * (the whole-program CLI path rejects private collisions too, since it has one flat scope).
 * Extract (name . is-public) from a top-level def/defun/def-/defun-local form (plain or generic), or nil otherwise.
 */
function xalDupDefName(f) {
  if ((pairp(f) &&
    pairp(tail(f)) &&
    symbolp(head(f)) &&
    (al_equal(al_str(head(f)), "def") ||
      al_equal(al_str(head(f)), "defun") ||
      al_equal(al_str(head(f)), "def-") ||
      al_equal(al_str(head(f)), "defun-local")))) {
    const hdr = nth(1n, f);
    const nm = (symbolp(hdr) ? hdr : ((pairp(hdr) && symbolp(head(hdr))) ? head(hdr) : null));
    if (al_truthy(nm)) {
      return cons(al_str(nm), (al_equal(al_str(head(f)), "def") || al_equal(al_str(head(f)), "defun")));
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Parse and check a list of manifest source files for cross-file duplicate definitions. */
/** @param {XalStrlist} paths @param {ReadonlyMap<string, [string, unknown]>} seen @param {boolean} strict @caps (!fs-ro !try) */
function xalDupScanFiles(paths, seen, strict) {
  if ((paths === null)) {
    return null;
  } else {
    const src = xalReadInput(head(paths));
    if ((src === null)) {
      return ("Cannot read source during duplicate check: " + head(paths));
    } else {
      const pr = xalDupParse(src);
      const r = (
        al_truthy(head(pr))
          ? xalDupMergeOne(xalDupExtractDefs(tail(pr), null), head(paths), seen, strict)
          : seen
      );
      if (stringp(r)) {
        return r;
      } else {
        return xalDupScanFiles(tail(paths), r, strict);
      }
    }
  }
}

/** Parse Alien source via pure try-parse-lisp for duplicate-definition checking, returning (nil . nil) on parse error. */
/** @param {string} src @returns {[boolean, readonly unknown[]]} */
function xalDupParse(src) {
  const r = tryParseLisp(src);
  if (al_eq(al_at(r, 0n), sym("ok"))) {
    return cons(true, al_at(r, 1n));
  } else {
    return cons(null, null);
  }
}

/** Extract `(name . is-pub)` top-level definition entries from parsed forms in source order. */
function xalDupExtractDefs(forms, acc) {
  if ((forms === null)) {
    return reverse(acc);
  } else {
    const d = xalDupDefName(head(forms));
    return xalDupExtractDefs(tail(forms), (al_truthy(d) ? cons(d, acc) : acc));
  }
}

/** Skip a double-quoted string returning the index after its closing quote, or -1 if unterminated. */
function xalDupSkipStr(s, i, n) {
  if ((i >= n)) {
    return -1n;
  } else {
    const c = al_at(s, i);
    if ((c === 34n)) {
      return al_wrap((i + 1n));
    } else if ((c === 92n)) {
      if ((al_wrap((i + 1n)) >= n)) {
        return -1n;
      } else {
        return xalDupSkipStr(s, al_wrap((i + 2n)), n);
      }
    } else {
      return xalDupSkipStr(s, al_wrap((i + 1n)), n);
    }
  }
}

/** Skip a '|...|' escaped symbol returning the index after its closing bar, or -1 if unterminated. */
function xalDupSkipBar(s, i, n) {
  if ((i >= n)) {
    return -1n;
  } else {
    const c = al_at(s, i);
    if ((c === 124n)) {
      return al_wrap((i + 1n));
    } else if ((c === 92n)) {
      if ((al_wrap((i + 1n)) >= n)) {
        return -1n;
      } else {
        return xalDupSkipBar(s, al_wrap((i + 2n)), n);
      }
    } else {
      return xalDupSkipBar(s, al_wrap((i + 1n)), n);
    }
  }
}

/**
 * Fast zero-AST depth-0 scanner extracting top-level `(def|defun|def-|defun-local name ...)` entries,
 * returning `(t . defs)` or `(nil . nil)` when rare escapes, `#(`, dotted pairs, dangling quotes, or syntax require full `parse-lisp` fallback.
 */
function xalDupFastLoop(s, i, n, depth, st, isPub, qp, acc) {
  if ((i >= n)) {
    if (((depth === 0n) && (!al_truthy(qp)))) {
      return cons(true, reverse(acc));
    } else {
      return cons(null, null);
    }
  } else {
    const c = al_at(s, i);
    if (((c === 32n) || (c === 10n) || (c === 9n) || (c === 13n))) {
      return xalDupFastLoop(s, bytesSkipWs(s, al_wrap((i + 1n))), n, depth, st, isPub, qp, acc);
    } else if ((c < 32n)) {
      return cons(null, null);
    } else if ((c === 59n)) {
      const nl = bytesFindByte(s, al_wrap((i + 1n)), 10n);
      return xalDupFastLoop(s, ((nl < 0n) ? n : al_wrap((nl + 1n))), n, depth, st, isPub, qp, acc);
    } else if ((c === 34n)) {
      const ni = xalDupSkipStr(s, al_wrap((i + 1n)), n);
      if ((ni < 0n)) {
        return cons(null, null);
      } else {
        return xalDupFastLoop(s, ni, n, depth, (((st === 1n) || (st === 2n)) ? 0n : st), (((st === 1n) || (st === 2n)) ? null : isPub), null, acc);
      }
    } else if ((c === 124n)) {
      if (((st === 1n) || (st === 2n))) {
        return cons(null, null);
      } else {
        const ni = xalDupSkipBar(s, al_wrap((i + 1n)), n);
        if ((ni < 0n)) {
          return cons(null, null);
        } else {
          return xalDupFastLoop(s, ni, n, depth, st, isPub, null, acc);
        }
      }
    } else if (((c === 39n) || (c === 96n))) {
      if (((st === 1n) || (st === 2n) || (depth === 0n))) {
        return cons(null, null);
      } else {
        return xalDupFastLoop(s, al_wrap((i + 1n)), n, depth, st, isPub, true, acc);
      }
    } else if ((c === 44n)) {
      if (((st === 1n) || (st === 2n) || (depth === 0n))) {
        return cons(null, null);
      } else {
        const ni = (
          ((al_wrap((i + 1n)) < n) && (al_at(s, al_wrap((i + 1n))) === 64n))
            ? al_wrap((i + 2n))
            : al_wrap((i + 1n))
        );
        return xalDupFastLoop(s, ni, n, depth, st, isPub, true, acc);
      }
    } else if (((c === 35n) && (al_wrap((i + 1n)) < n) && (al_at(s, al_wrap((i + 1n))) === 40n))) {
      return cons(null, null);
    } else if ((c === 40n)) {
      if ((depth === 0n)) {
        return xalDupFastLoop(s, al_wrap((i + 1n)), n, 1n, 1n, null, null, acc);
      } else if ((st === 2n)) {
        return cons(null, null);
      } else {
        return xalDupFastLoop(s, al_wrap((i + 1n)), n, al_wrap((depth + 1n)), 0n, null, null, acc);
      }
    } else if ((c === 41n)) {
      if (((depth <= 0n) || al_truthy(qp))) {
        return cons(null, null);
      } else {
        return xalDupFastLoop(s, al_wrap((i + 1n)), n, al_wrap((depth - 1n)), 0n, null, null, acc);
      }
    } else {
      const e = bytesScanAtom(s, al_wrap((i + 1n)));
      if (((al_wrap((e - i)) === 1n) && (c === 46n))) {
        return cons(null, null);
      } else if ((st === 1n)) {
        const tok = stringDowncase(al_sub(s, i, e));
        if ((al_equal(tok, "def") || al_equal(tok, "defun"))) {
          return xalDupFastLoop(s, e, n, depth, 2n, true, null, acc);
        } else if ((al_equal(tok, "def-") || al_equal(tok, "defun-local"))) {
          return xalDupFastLoop(s, e, n, depth, 2n, null, null, acc);
        } else {
          return xalDupFastLoop(s, e, n, depth, 0n, null, null, acc);
        }
      } else if ((st === 2n)) {
        const nm = stringDowncase(al_sub(s, i, e));
        if (((al_len(nm) === 0n) ||
          (c === 35n) ||
          al_equal(nm, ".") ||
          al_equal(nm, "nil") ||
          ((c >= 48n) && (c <= 57n)) ||
          (((c === 45n) || (c === 43n)) &&
            (al_len(nm) > 1n) &&
            ((al_at(s, al_wrap((i + 1n))) === 46n) ||
              ((al_at(s, al_wrap((i + 1n))) >= 48n) && (al_at(s, al_wrap((i + 1n))) <= 57n)))))) {
          return cons(null, null);
        } else {
          return xalDupFastLoop(s, e, n, depth, 0n, null, null, cons(cons(nm, isPub), acc));
        }
      } else {
        return xalDupFastLoop(s, e, n, depth, 0n, null, null, acc);
      }
    }
  }
}

/** Extract top-level def entries using the zero-AST fast scanner, falling back to full `parse-lisp` on rare syntax. */
/** @caps !try */
function xalDupDefsForSrc(src) {
  const n = al_len(src);
  const start = xalSkipShebang(src, n);
  const fr = xalDupFastLoop(src, start, n, 0n, 0n, null, null, null);
  if (al_truthy(head(fr))) {
    return tail(fr);
  } else {
    const pr = xalDupParse(src);
    if (al_truthy(head(pr))) {
      return xalDupExtractDefs(tail(pr), null);
    } else {
      return null;
    }
  }
}

/** Actor worker scanning manifest source files in parallel to extract top-level definition lists (catching I/O errors cleanly). */
/** @caps (!fs-ro !actors !try) */
function xalDupWorkerLoop(parent) {
  const cont = (() => {
    const __xar_msg = recv(); // recv-match
    if ((__xar_msg === null)) {
      return null;
    }
    const job = __xar_msg;
    const src = xalReadInput(tail(job));
    if ((src === null)) {
      send(parent, [sym("err"), self(), head(job), ("Cannot read " + tail(job))]);
    } else {
      send(parent, [sym("ok"), self(), head(job), xalDupDefsForSrc(src)]);
    }
    return true;
  })();
  if (al_truthy(cont)) {
    return xalDupWorkerLoop(parent);
  } else {
    return null;
  }
}

/** Spawn n actor workers for parallel duplicate-definition parsing. */
/** @caps (!fs-ro !actors !try) */
function xalSpawnDupWorkers(parent, n, acc) {
  if ((n <= 0n)) {
    return acc;
  } else {
    return xalSpawnDupWorkers(parent, al_wrap((n - 1n)), cons(spawn(xalDupWorkerLoop, [parent]), acc));
  }
}

/** Coordinator loop feeding indexed file paths to duplicate-scan workers, draining cleanly on worker errors. */
/** @caps !actors */
function xalDupPoolLoop(remJobs, pending, resMap, firstErr) {
  if ((pending <= 0n)) {
    return [resMap, firstErr];
  } else {
    const msg = (() => {
      const __xar_msg = recv(); // recv-match
      if ((Array.isArray(__xar_msg) && __xar_msg.length === 4 && (__xar_msg[0] === sym("ok")) && true && true && true)) {
        const wpid = __xar_msg[1];
        const idx = __xar_msg[2];
        const defs = __xar_msg[3];
        return [sym("ok"), wpid, idx, defs];
      }
      if ((Array.isArray(__xar_msg) && __xar_msg.length === 4 && (__xar_msg[0] === sym("err")) && true && true && true)) {
        const wpid = __xar_msg[1];
        const idx = __xar_msg[2];
        const err = __xar_msg[3];
        return [sym("err"), wpid, idx, err];
      }
      return null;
    })();
    const tag = al_at(msg, 0n);
    const wpid = al_at(msg, 1n);
    const idx = al_at(msg, 2n);
    const val = al_at(msg, 3n);
    const nerr = (
      ((firstErr === null) && al_eq(tag, sym("err")))
        ? (stringp(val) ? val : formatSexp(val))
        : firstErr
    );
    const nmap = (al_eq(tag, sym("ok")) ? mapPut(resMap, idx, val) : resMap);
    if (((remJobs === null) || (!(nerr === null)))) {
      send(wpid, null);
      return xalDupPoolLoop(null, al_wrap((pending - 1n)), nmap, nerr);
    } else {
      send(wpid, head(remJobs));
      return xalDupPoolLoop(tail(remJobs), pending, nmap, nerr);
    }
  }
}

/**
 * Merge one file's extracted `(name . is-pub)` list into `seen`, returning an error string on collision. A source
 * definition taking the `__xat_` namespace the trait lowering owns is refused outright: it would stand in for an
 * impl helper or specialization another unit links against.
 */
function xalDupMergeOne(defs, path, seen, strict) {
  if ((defs === null)) {
    return seen;
  } else {
    const d = head(defs);
    const nm = head(d);
    const prev = (seen.get(nm) ?? null);
    const pubPath = (al_truthy(prev) ? tail(prev) : null);
    if ((stringFind(stringDowncase(nm), "__xat_", 0n) >= 0n)) {
      return ("Link error: forbidden internal compiler name " + stringDowncase(nm) + " in " + path + ": the __xat_ prefix is reserved for trait lowering");
    } else if ((al_truthy(strict) && al_truthy(prev) && (!(al_equal(head(prev), path))))) {
      return ("Duplicate definition of " + nm + " (in " + head(prev) + " and " + path + ")");
    } else if ((al_truthy(tail(d)) && al_truthy(pubPath) && (!(al_equal(pubPath, path))))) {
      return ("Duplicate definition of " + nm + " (in " + pubPath + " and " + path + ")");
    } else {
      return xalDupMergeOne(tail(defs), path, mapPut(seen, nm, cons(
        (al_truthy(prev) ? head(prev) : path),
        (al_truthy(tail(d)) ? (al_truthy(pubPath) ? pubPath : path) : pubPath)
      )), strict);
    }
  }
}

/** Merge per-file extracted definition lists in deterministic manifest order to detect cross-file duplicates. */
function xalDupMergeAll(paths, idx, resMap, seen, strict) {
  if ((paths === null)) {
    return null;
  } else {
    const r = xalDupMergeOne((resMap.get(idx) ?? null), head(paths), seen, strict);
    if (stringp(r)) {
      return r;
    } else {
      return xalDupMergeAll(tail(paths), al_wrap((idx + 1n)), resMap, r, strict);
    }
  }
}

/** Check manifest source files for cross-file duplicate public definitions, reusing preloaded src-map and avoiding actor overhead on small manifests. */
/** @caps (!fs-ro !try) */
function xalDupScanSrcsSeq(paths, idx, srcMap, seen, strict) {
  if ((paths === null)) {
    return null;
  } else {
    const p = head(paths);
    const cached = (al_truthy(srcMap) ? (srcMap.get(idx) ?? null) : null);
    const src = (al_truthy(cached) ? cached : xalReadInput(p));
    if ((src === null)) {
      return ("Cannot read source during duplicate check: " + p);
    } else {
      const r = xalDupMergeOne(xalDupDefsForSrc(src), p, seen, strict);
      if (stringp(r)) {
        return r;
      } else {
        return xalDupScanSrcsSeq(tail(paths), al_wrap((idx + 1n)), srcMap, r, strict);
      }
    }
  }
}

/** Check manifest source files for cross-file duplicate public definitions, fast-pathing in-memory src-map sequentially. */
/** @caps (!fs-ro !actors !try) */
function xalManifestDupErrWithSrcs(paths, workers, srcMap) {
  if (((!(srcMap === null)) || (workers <= 1n) || (paths === null) || (tail(paths) === null))) {
    return xalDupScanSrcsSeq(paths, 0n, srcMap, new Map(), null);
  } else {
    return xalManifestDupErrPar(paths, workers);
  }
}

/** Check manifest source files for cross-file duplicate public definitions in parallel when workers > 1. */
/** @caps (!fs-ro !actors !try) */
function xalManifestDupErrPar(paths, workers) {
  if (((workers <= 1n) || (paths === null) || (tail(paths) === null))) {
    return xalDupScanFiles(paths, new Map(), null);
  } else {
    const jobs = xalMkIdxPathJobs(paths, 0n, null);
    const nw = xalMin2(workers, xalListLen(jobs));
    const pids = xalSpawnDupWorkers(self(), nw, null);
    const [rem, pend] = xalDispatchInit(pids, jobs, 0n);
    const [resMap, werr] = xalDupPoolLoop(rem, pend, new Map(), null);
    if ((!(werr === null))) {
      return ("Cannot read source during duplicate check: " + werr);
    } else {
      return xalDupMergeAll(paths, 0n, resMap, new Map(), null);
    }
  }
}

/** Read and resolve all source file paths from a regular Alien manifest file. */
/** @param {string} manifestPath @caps (!fs-ro !try) */
function xalReadManifest(manifestPath) {
  const text = xalReadRegular(manifestPath);
  if ((text === null)) {
    return [null, ("Manifest file not found or unreadable: " + manifestPath)];
  } else {
    return xalReadManifestLoop(text, 0n, al_len(text), xalPathDirname(manifestPath), null);
  }
}

/** Construct the 64-byte ELF64 ET_EXEC header for x86-64 (EM_X86_64) or AArch64 (EM_AARCH64). */
/** @param {bigint} entryVa @param {boolean} isA64 @returns {string} */
function xalPackEhdrArch(entryVa, isA64) {
  return bytesConcat(
    [
      bytesByte(127n),
      "ELF",
      bytesByte(2n),
      bytesByte(1n),
      bytesByte(1n),
      bytesByte(0n),
      bytesU64(0n),
      bytesU32((al_truthy(isA64) ? 11993090n : 4063234n)),
      bytesU32(1n),
      bytesU64(entryVa),
      bytesU64(64n),
      bytesU64(0n),
      bytesU32(0n),
      bytesU32(3670080n),
      bytesU32(2n),
      bytesU32(0n)
    ]
  );
}

/** Construct a 56-byte PT_LOAD ELF64 program header with explicit alignment (4 KiB x86-64, 64 KiB AArch64). */
/** @param {bigint} flags @param {bigint} off @param {bigint} vaddr @param {bigint} filesz @param {bigint} memsz @param {bigint} palign @returns {string} */
function xalPackPhdrAlign(flags, off, vaddr, filesz, memsz, palign) {
  return bytesConcat(
    [
      bytesU32(1n),
      bytesU32(flags),
      bytesU64(off),
      bytesU64(vaddr),
      bytesU64(vaddr),
      bytesU64(filesz),
      bytesU64(memsz),
      bytesU64(palign)
    ]
  );
}

/**
 * Register packed definitions into the symbol map, preserving wire order and offset diagnostics; a COMDAT template
 * instance keeps its first definition (`xal-check-dup-syms` already verified every duplicate agrees).
 */
/** @param {string} defsBin @param {bigint} pos @param {bigint} n @param {bigint} baseVa @param {bigint} secLen @param {string} objId @param {string} kind @param {XalIntmap} symVa @returns {readonly unknown[]} */
function xalRegDefsLoop(defsBin, pos, n, baseVa, secLen, objId, kind, symVa) {
  if ((pos >= n)) {
    return [symVa, null];
  } else if ((al_wrap((pos + 8n)) > n)) {
    throw new Error("Truncated or malformed binary u32");
  } else {
    const defOff = bytesU32At(defsBin, pos);
    const slen = bytesU32At(defsBin, al_wrap((pos + 4n)));
    const s0 = al_wrap((pos + 8n));
    const s1 = al_wrap((s0 + slen));
    if (((s1 > n) || (slen > 268435456n))) {
      throw new Error("Truncated or malformed binary def sym");
    } else {
      const sym_2 = al_sub(defsBin, s0, s1);
      if ((defOff > secLen)) {
        return [
          null,
          bytesConcat(["Object ", objId, ": ", kind, " ", sym_2, " offset ", al_str(defOff), " out of range"])
        ];
      } else {
        return xalRegDefsLoop(defsBin, s1, n, baseVa, secLen, objId, kind, (
          (al_truthy(xalComdatSymP(sym_2)) && symVa.has(sym_2))
            ? symVa
            : mapPut(symVa, sym_2, al_wrap((baseVa + defOff)))
        ));
      }
    }
  }
}

/** Register a section's packed global definitions into the global symbol-to-VA map. */
/** @param {string} defsBin @param {bigint} baseVa @param {bigint} secLen @param {readonly unknown[]} meta @param {XalIntmap} symVa */
function xalRegDefs(defsBin, baseVa, secLen, meta, symVa) {
  const r = xalRegDefsLoop(defsBin, 0n, al_len(defsBin), baseVa, secLen, al_at(meta, 0n), al_at(meta, 1n), symVa);
  return [al_at(r, 0n), al_at(r, 1n)];
}

/** Index objects as (idx . obj) */
/** @template A @param {readonly A[]} xs @param {bigint} idx @param {readonly [bigint, A][]} acc @returns {readonly [bigint, A][]} */
function xalIdxList(xs, idx, acc) {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    return xalIdxList(tail(xs), al_wrap((idx + 1n)), cons(cons(idx, head(xs)), acc));
  }
}

/** Detect and validate homogeneous target architecture across input objects */
/** @param {XalVeclist} objs @param {boolean} seenX64 @param {boolean} seenA64 */
function xalDetectArchLoop(objs, seenX64, seenA64) {
  if ((objs === null)) {
    if ((al_truthy(seenX64) && al_truthy(seenA64))) {
      return [null, "Cannot link mixed x86-64 and aarch64 objects"];
    } else {
      return [seenA64, null];
    }
  } else {
    const obj = head(objs);
    const a64 = al_vec_get_or(obj, 22n, null);
    const nx64 = (al_truthy(seenX64) ? seenX64 : al_bool((!al_truthy(a64))));
    const na64 = (al_truthy(seenA64) ? seenA64 : a64);
    if ((al_truthy(nx64) && al_truthy(na64))) {
      return [null, "Cannot link mixed x86-64 and aarch64 objects"];
    } else {
      return xalDetectArchLoop(tail(objs), nx64, na64);
    }
  }
}

/** Verify all input XaoObjects share one target architecture (x86-64 or aarch64), rejecting mixed links. */
/** @param {XalVeclist} objs */
function xalDetectArch(objs) {
  return xalDetectArchLoop(objs, null, null);
}

/** Collect matching `xa_top_<suffix>` symbols present in `sym-va` for each `xa_init_<suffix>` entry in object order. */
function xalCollectTopSyms(initSyms, symVa, acc) {
  if ((initSyms === null)) {
    return reverse(acc);
  } else {
    const isym = head(initSyms);
    const n = al_len(isym);
    if (((n >= 8n) && al_truthy(stringEqAt(isym, 0n, "xa_init_")))) {
      const tsym = ("xa_top_" + al_sub(isym, 8n, n));
      return xalCollectTopSyms(tail(initSyms), symVa, (al_truthy((symVa.get(tsym) ?? null)) ? cons(tsym, acc) : acc));
    } else {
      return xalCollectTopSyms(tail(initSyms), symVa, acc);
    }
  }
}

/** Pass 1a: Lay out .text & register global text_defs, recording per-idx text-off */
/** @param {readonly XalIdxobjpair[]} iobjs @param {bigint} curOff @param {XalIntmap} symVa @param {XalIdxintmap} toffsMap @param {XalStrlist} initSymsRev @param {readonly XalIdxobjpair[]} rtRev @param {readonly XalIdxobjpair[]} nonrtRev @param {boolean} isA64 @returns {readonly unknown[]} */
function xalP1Text(iobjs, curOff, symVa, toffsMap, initSymsRev, rtRev, nonrtRev, isA64, venCounts) {
  if ((iobjs === null)) {
    const pad = xalAlignPad(curOff, (al_truthy(isA64) ? 32n : 64n));
    const initOff = al_wrap((curOff + pad));
    const baseInitSyms = reverse(initSymsRev);
    const topSyms = xalCollectTopSyms(baseInitSyms, symVa, null);
    const initSyms = ((topSyms === null) ? baseInitSyms : (al_truthy((symVa.get("rt_freeze_const_globals") ?? null)) ? append(baseInitSyms, cons("rt_freeze_const_globals", topSyms)) : append(baseInitSyms, topSyms)));
    const nInit = xalListLen(initSyms);
    const symVa2 = mapPut(symVa, "xa_init_program", al_wrap((4194304n + initOff)));
    const initEnd = (
      al_truthy(isA64)
        ? al_wrap((initOff + al_wrap((28n + al_wrap((nInit * 4n))))))
        : al_wrap((initOff + al_wrap((10n + al_wrap((nInit * 5n))))))
    );
    const nInitVen = ((al_truthy(isA64) && al_truthy(venCounts)) ? al_map_get_or(venCounts, -1n, 0n) : 0n);
    const codeend = al_wrap((initEnd + al_wrap((nInitVen * 16n))));
    if ((al_truthy(isA64) && (al_wrap((codeend - initOff)) > 134217724n))) {
      return [
        null,
        null,
        0n,
        0n,
        null,
        null,
        null,
        "xa_init_program: AArch64 .text + veneers exceeds 134217724 bytes",
        0n
      ];
    } else {
      return [toffsMap, initSyms, initOff, initEnd, symVa2, reverse(rtRev), reverse(nonrtRev), null, codeend];
    }
  } else {
    const pair = head(iobjs);
    const idx = head(pair);
    const obj = tail(pair);
    const objId = al_at(obj, 0n);
    const initSym = al_at(obj, 1n);
    const isRt = al_at(obj, 2n);
    const tlen = al_len(al_at(obj, 3n));
    const tdefs = al_at(obj, 7n);
    const nVen = ((al_truthy(isA64) && al_truthy(venCounts)) ? al_map_get_or(venCounts, idx, 0n) : 0n);
    const vbytes = al_wrap((nVen * 16n));
    if ((al_truthy(isA64) && (!((tlen & 3n) === 0n)))) {
      return [
        null,
        null,
        0n,
        0n,
        null,
        null,
        null,
        ("Object " + objId + ": malformed AArch64 .text length (not a multiple of 4)"),
        0n
      ];
    } else if ((al_truthy(isA64) && (al_wrap((tlen + vbytes)) > 134217724n))) {
      return [
        null,
        null,
        0n,
        0n,
        null,
        null,
        null,
        ("Object " + objId + ": AArch64 .text + veneers exceeds 134217724 bytes"),
        0n
      ];
    } else {
      const pad = xalAlignPad(curOff, (al_truthy(isA64) ? 32n : 64n));
      const objOff = al_wrap((curOff + pad));
      const [symVa2, err] = xalRegDefs(tdefs, al_wrap((4194304n + objOff)), tlen, [objId, "TEXT_DEF"], symVa);
      if (al_truthy(err)) {
        return [null, null, 0n, 0n, null, null, null, err, 0n];
      } else {
        const nInits = (
          (al_truthy(initSym) &&
            (!(al_equal(initSym, ""))) &&
            (!(al_equal(initSym, "NONE"))) &&
            (!(al_equal(initSym, "_start"))))
            ? cons(initSym, initSymsRev)
            : initSymsRev
        );
        const nRt = (al_truthy(isRt) ? cons(pair, rtRev) : rtRev);
        const nNrt = (al_truthy(isRt) ? nonrtRev : cons(pair, nonrtRev));
        return xalP1Text(tail(iobjs), al_wrap((objOff + al_wrap((tlen + vbytes)))), symVa2, mapPut(toffsMap, idx, objOff), nInits, nRt, nNrt, isA64, venCounts);
      }
    }
  }
}

/** Start Pass 1a .text layout after the 176-byte ELF64 header and two program headers (first object aligns up to 192 = 0x4000c0). */
/** @param {readonly XalIdxobjpair[]} iobjs @param {boolean} isA64 @returns {readonly unknown[]} */
function xalP1TextStart(iobjs, isA64, venCounts) {
  return xalP1Text(iobjs, 176n, new Map(), new Map(), null, null, null, isA64, venCounts);
}

/**
 * AArch64 per-object x16 veneer island planner (deduplicated by target VA per object)
 * Reserve a 16-byte deduplicated x16 branch veneer slot when an AArch64 branch target exceeds threshold distance.
 */
/** @param {bigint} tva @param {XalIdxintmap} vmap @param {XalIntlist} vlistRev @param {bigint} nextVoff */
function xalA64AddVeneer(tva, vmap, vlistRev, nextVoff) {
  if (al_truthy((vmap.get(tva) ?? null))) {
    return [vmap, vlistRev, nextVoff];
  } else {
    const vva = al_wrap((4194304n + nextVoff));
    return [mapPut(vmap, tva, vva), cons(tva, vlistRev), al_wrap((nextVoff + 16n))];
  }
}

/** Test the inclusive veneer threshold in either direction without taking an absolute value. */
/** @param {bigint} delta @param {bigint} thresh @returns {boolean} */
function xalA64OutsideThresh(delta, thresh) {
  return (al_bool((delta >= thresh)) || al_bool((delta <= al_wrap((0n - thresh)))));
}

/** Pack the current text addresses for an object's external symbols. Zero means unresolved at layout time. */
/** @param {string} bin @param {bigint} pos @param {bigint} n @param {XalIntmap} symVa @param {XalStrlist} chunks @returns {string} */
function xalA64TextVasLoop(bin, pos, n, symVa, chunks) {
  if ((pos >= n)) {
    return bytesConcat(reverse(chunks));
  } else {
    const [sym_2, next] = xalReadStrAt(bin, pos);
    const va = (symVa.get(sym_2) ?? null);
    return xalA64TextVasLoop(bin, next, n, symVa, cons(bytesU64((al_truthy(va) ? va : 0n)), chunks));
  }
}

/** Plan out-of-range CALL26/JUMP26 veneer slots using one packed text-address lookup per branch. */
/** @param {string} tr @param {bigint} pos @param {bigint} rlen @param {bigint} textVa @param {string} textVas @param {bigint} thresh @param {XalIdxintmap} vmap @param {XalIntlist} vlistRev @param {bigint} nextVoff */
function xalA64ScanObjRels(tr, pos, rlen, textVa, textVas, thresh, vmap, vlistRev, nextVoff) {
  if ((pos >= rlen)) {
    return [vmap, vlistRev, nextVoff];
  } else {
    const rawOff = bytesU32At(tr, pos);
    if ((rawOff < 1073741824n)) {
      const tc = bytesU32At(tr, al_wrap((pos + 4n)));
      const tva = ((tc >= 2684354560n) ? 0n : ((tc >= 2147483648n) ? al_wrap((textVa + (tc & 536870911n))) : ((tc < (al_len(textVas) >> 3n)) ? bytesU64At(textVas, al_wrap((tc << 3n))) : (() => { throw new Error("Relocation symbol index out of bounds"); })())));
      const pc = al_wrap((textVa + (rawOff & 536870911n)));
      if (((!(tva === 0n)) && al_truthy(xalA64OutsideThresh(al_wrap((tva - pc)), thresh)))) {
        const [vm2, vl2, nv2] = xalA64AddVeneer(tva, vmap, vlistRev, nextVoff);
        return xalA64ScanObjRels(tr, al_wrap((pos + 8n)), rlen, textVa, textVas, thresh, vm2, vl2, nv2);
      } else {
        return xalA64ScanObjRels(tr, al_wrap((pos + 8n)), rlen, textVa, textVas, thresh, vmap, vlistRev, nextVoff);
      }
    } else {
      return xalA64ScanObjRels(tr, al_wrap((pos + 8n)), rlen, textVa, textVas, thresh, vmap, vlistRev, nextVoff);
    }
  }
}

/** Compute per-object AArch64 veneer tables and slot counts across all linked objects. */
/** @param {readonly XalIdxobjpair[]} iobjs @param {XalIdxintmap} toffsMap @param {XalIntmap} symVa @param {bigint} thresh @param {ReadonlyMap<bigint, XalIdxintmap>} objVmaps @param {ReadonlyMap<bigint, XalIntlist>} objVlists @param {XalIdxintmap} venCounts */
function xalA64ScanObjs(iobjs, toffsMap, symVa, thresh, objVmaps, objVlists, venCounts) {
  if ((iobjs === null)) {
    return [objVmaps, objVlists, venCounts];
  } else {
    const pair = head(iobjs);
    const idx = head(pair);
    const obj = tail(pair);
    const tr = al_at(obj, 11n);
    const rlen = al_len(tr);
    if ((rlen === 0n)) {
      return xalA64ScanObjs(tail(iobjs), toffsMap, symVa, thresh, objVmaps, objVlists, venCounts);
    } else {
      const rs = al_at(obj, 13n);
      const textVas = xalA64TextVasLoop(rs, 0n, al_len(rs), symVa, null);
      const objOff = (toffsMap.get(idx) ?? null);
      const venStart = al_wrap((objOff + al_len(al_at(obj, 3n))));
      const [vm2, vlRev, _nv2] = xalA64ScanObjRels(tr, 0n, rlen, al_wrap((4194304n + objOff)), textVas, thresh, new Map(), null, venStart);
      if ((vlRev === null)) {
        return xalA64ScanObjs(tail(iobjs), toffsMap, symVa, thresh, objVmaps, objVlists, venCounts);
      } else {
        const vl = reverse(vlRev);
        return xalA64ScanObjs(tail(iobjs), toffsMap, symVa, thresh, mapPut(objVmaps, idx, vm2), mapPut(objVlists, idx, vl), mapPut(venCounts, idx, xalListLen(vl)));
      }
    }
  }
}

/** Scan synthesized xa_init_program AArch64 BL calls and reserve veneer slots for out-of-range init targets. */
/** @param {XalStrlist} initSyms @param {bigint} curOff @param {XalIntmap} symVa @param {bigint} thresh @param {XalIdxintmap} vmap @param {XalIntlist} vlistRev @param {bigint} nextVoff */
function xalA64ScanInits(initSyms, curOff, symVa, thresh, vmap, vlistRev, nextVoff) {
  if ((initSyms === null)) {
    return [vmap, vlistRev, nextVoff];
  } else {
    const tva = (symVa.get(head(initSyms)) ?? null);
    const pc = al_wrap((4194304n + curOff));
    if ((al_truthy(tva) && al_truthy(xalA64OutsideThresh(al_wrap((tva - pc)), thresh)))) {
      const [vm2, vl2, nv2] = xalA64AddVeneer(tva, vmap, vlistRev, nextVoff);
      return xalA64ScanInits(tail(initSyms), al_wrap((curOff + 4n)), symVa, thresh, vm2, vl2, nv2);
    } else {
      return xalA64ScanInits(tail(initSyms), al_wrap((curOff + 4n)), symVa, thresh, vmap, vlistRev, nextVoff);
    }
  }
}

/** Plan all per-object and xa_init_program AArch64 veneers for the current .text layout iteration. */
/** @param {readonly XalIdxobjpair[]} iobjs @param {XalIdxintmap} toffsMap @param {XalIntmap} symVa @param {bigint} initOff @param {XalStrlist} initSyms @param {bigint} initEnd @param {bigint} thresh @returns {readonly unknown[]} */
function xalCollectA64Veneers(iobjs, toffsMap, symVa, initOff, initSyms, initEnd, thresh) {
  const [objVmaps, objVlists, vc1] = xalA64ScanObjs(iobjs, toffsMap, symVa, thresh, new Map(), new Map(), new Map());
  const [initVmap, initVlRev, codeend] = xalA64ScanInits(initSyms, al_wrap((initOff + 16n)), symVa, thresh, new Map(), null, initEnd);
  const initVl = reverse(initVlRev);
  const vc2 = ((initVl === null) ? vc1 : mapPut(vc1, -1n, xalListLen(initVl)));
  return [objVmaps, objVlists, initVmap, initVl, codeend, vc2];
}

/** Check whether two fixnum-keyed maps hold equal values for every listed key. */
/** @param {XalIntlist} ks @param {XalIdxintmap} m1 @param {XalIdxintmap} m2 @returns {boolean} */
function xalMapFxKeysEq(ks, m1, m2) {
  if ((ks === null)) {
    return true;
  } else {
    const k = head(ks);
    if (al_equal((m1.get(k) ?? null), (m2.get(k) ?? null))) {
      return xalMapFxKeysEq(tail(ks), m1, m2);
    } else {
      return null;
    }
  }
}

/** Test structural equality of two per-object veneer-count maps for fixed-point convergence. */
/** @param {XalIdxintmap} m1 @param {XalIdxintmap} m2 @returns {boolean} */
function xalMapFxEq(m1, m2) {
  return ((al_len(m1) === al_len(m2)) ? xalMapFxKeysEq(mapKeys(m1), m1, m2) : null);
}

/** Iterate AArch64 .text layout and veneer planning (up to 64 rounds) until veneer counts reach a fixed point. */
/** @param {readonly XalIdxobjpair[]} iobjs @param {bigint} thresh @param {XalIdxintmap} venCounts @param {bigint} iter @returns {readonly unknown[]} */
function xalP1LayoutA64Loop(iobjs, thresh, venCounts, iter) {
  if ((iter >= 64n)) {
    return [
      null,
      null,
      0n,
      0n,
      null,
      null,
      null,
      null,
      null,
      null,
      null,
      0n,
      "AArch64 veneer layout failed to converge"
    ];
  } else {
    const r = xalP1TextStart(iobjs, true, venCounts);
    const err1 = al_at(r, 7n);
    if (al_truthy(err1)) {
      return [null, null, 0n, 0n, null, null, null, null, null, null, null, 0n, err1];
    } else {
      const toffsMap = al_at(r, 0n);
      const initSyms = al_at(r, 1n);
      const initOff = al_at(r, 2n);
      const initEnd = al_at(r, 3n);
      const symVa1 = al_at(r, 4n);
      const rtIobjs = al_at(r, 5n);
      const nonrtIobjs = al_at(r, 6n);
      const codeend0 = al_at(r, 8n);
      const vres = xalCollectA64Veneers(iobjs, toffsMap, symVa1, initOff, initSyms, initEnd, thresh);
      const newVc = al_at(vres, 5n);
      if (al_truthy(xalMapFxEq(venCounts, newVc))) {
        return [
          toffsMap,
          initSyms,
          initOff,
          initEnd,
          symVa1,
          rtIobjs,
          nonrtIobjs,
          al_at(vres, 0n),
          al_at(vres, 1n),
          al_at(vres, 2n),
          al_at(vres, 3n),
          codeend0,
          null
        ];
      } else {
        return xalP1LayoutA64Loop(iobjs, thresh, newVc, al_wrap((iter + 1n)));
      }
    }
  }
}

/** Execute Pass 1a .text layout, running iterative veneer convergence on AArch64 or a single pass on x86-64. */
/** @param {readonly XalIdxobjpair[]} iobjs @param {boolean} isA64 @param {bigint} veneerThresh @returns {readonly unknown[]} */
function xalP1LayoutText(iobjs, isA64, veneerThresh) {
  if (al_truthy(isA64)) {
    return xalP1LayoutA64Loop(iobjs, veneerThresh, new Map(), 0n);
  } else {
    const r = xalP1TextStart(iobjs, null, null);
    return [
      al_at(r, 0n),
      al_at(r, 1n),
      al_at(r, 2n),
      al_at(r, 3n),
      al_at(r, 4n),
      al_at(r, 5n),
      al_at(r, 6n),
      null,
      null,
      null,
      null,
      al_at(r, 8n),
      al_at(r, 7n)
    ];
  }
}

/** Pass 1b: Lay out cdata sections (registers ONLY non-xclo cdata defs; xclo defs resolve lazily!) */
/** @param {readonly XalIdxobjpair[]} iobjs @param {bigint} curDlen @param {bigint} datavaddr @param {XalIntmap} symVa @param {XalIdxintmap} cvaMap @returns {readonly unknown[]} */
function xalP1CdataLoop(iobjs, curDlen, datavaddr, symVa, cvaMap) {
  if ((iobjs === null)) {
    return [curDlen, symVa, cvaMap, null];
  } else {
    const pair = head(iobjs);
    const idx = head(pair);
    const obj = tail(pair);
    const objId = al_at(obj, 0n);
    const clen = al_len(al_at(obj, 6n));
    const cdefs = al_at(obj, 10n);
    const crels = al_at(obj, 12n);
    const xdefs = al_at(obj, 15n);
    if (((clen === 0n) && (al_len(cdefs) === 0n) && (al_len(xdefs) === 0n) && (al_len(crels) === 0n))) {
      return xalP1CdataLoop(tail(iobjs), curDlen, datavaddr, symVa, mapPut(cvaMap, idx, 0n));
    } else {
      const base = al_wrap((curDlen + xalAlignPad(curDlen, 8n)));
      const cva = al_wrap((datavaddr + base));
      const [symVa2, err] = xalRegDefs(cdefs, cva, clen, [objId, "CDATA_DEF"], symVa);
      if (al_truthy(err)) {
        return [0n, null, null, err];
      } else {
        return xalP1CdataLoop(tail(iobjs), al_wrap((base + clen)), datavaddr, symVa2, mapPut(cvaMap, idx, cva));
      }
    }
  }
}

/** Lay out a group of objects' .cdata sections (8-byte aligned) and register non-xclo global symbols. */
/** @param {readonly XalIdxobjpair[]} iobjs @param {bigint} curDlen @param {bigint} datavaddr @param {XalIntmap} symVa @param {XalIdxintmap} cvaMap */
function xalP1Cdata(iobjs, curDlen, datavaddr, symVa, cvaMap) {
  const r = xalP1CdataLoop(iobjs, curDlen, datavaddr, symVa, cvaMap);
  return [al_at(r, 0n), al_at(r, 1n), al_at(r, 2n), al_at(r, 3n)];
}

/** Pass 1c: Lay out GDATA or MDATA sections, recording base VA per idx */
/** @param {readonly XalIdxobjpair[]} iobjs @param {bigint} byteSlot @param {bigint} defSlot @param {string} kind @param {bigint} curDlen @param {bigint} datavaddr @param {XalIntmap} symVa @param {XalIdxintmap} vaMap @returns {readonly unknown[]} */
function xalP1GmdataLoop(iobjs, byteSlot, defSlot, kind, curDlen, datavaddr, symVa, vaMap) {
  if ((iobjs === null)) {
    return [curDlen, symVa, vaMap, null];
  } else {
    const pair = head(iobjs);
    const idx = head(pair);
    const obj = tail(pair);
    const objId = al_at(obj, 0n);
    const slen = al_len(al_at(obj, byteSlot));
    const defs = al_at(obj, defSlot);
    if (((slen === 0n) && (al_len(defs) === 0n))) {
      return xalP1GmdataLoop(tail(iobjs), byteSlot, defSlot, kind, curDlen, datavaddr, symVa, mapPut(vaMap, idx, 0n));
    } else {
      const base = al_wrap((curDlen + xalAlignPad(curDlen, 8n)));
      const bva = al_wrap((datavaddr + base));
      const [symVa2, err] = xalRegDefs(defs, bva, slen, [objId, kind], symVa);
      if (al_truthy(err)) {
        return [0n, null, null, err];
      } else {
        return xalP1GmdataLoop(tail(iobjs), byteSlot, defSlot, kind, al_wrap((base + slen)), datavaddr, symVa2, mapPut(vaMap, idx, bva));
      }
    }
  }
}

/** Lay out contiguous .gdata or .mdata sections across all objects and register their global symbol VAs. */
/** @param {readonly XalIdxobjpair[]} iobjs @param {readonly unknown[]} spec @param {bigint} curDlen @param {bigint} datavaddr @param {XalIntmap} symVa */
function xalP1GmdataStart(iobjs, spec, curDlen, datavaddr, symVa) {
  const r = xalP1GmdataLoop(iobjs, al_at(spec, 0n), al_at(spec, 1n), al_at(spec, 2n), curDlen, datavaddr, symVa, new Map());
  return [al_at(r, 0n), al_at(r, 1n), al_at(r, 2n), al_at(r, 3n)];
}

/**
 * Pass 1d: Single-pass direct exports collector (ZERO exp-map HAMT & ZERO sym-va lookups on local exports!)
 * Decode a packed closure/cstring field into a resolved .cdata VA (requiring at least need bytes) or an external
 * symbol string; an out-of-range local offset raises "<table> cdata offset out of range".
 */
// local
/** @param {string} bin @param {bigint} pos @param {bigint} cdataVa @param {bigint} cdataLen @param {bigint} need @param {string} table */
function xalReadVaOrSym(bin, pos, cdataVa, cdataLen, need, table) {
  const off = xalReadU32At(bin, pos);
  if ((off === 4294967295n)) {
    return xalReadStrAt(bin, al_wrap((pos + 4n)));
  } else if (((off < 0n) || (al_wrap((off + need)) > cdataLen))) {
    throw new Error((table + " cdata offset out of range"));
  } else {
    return [al_wrap((cdataVa + off)), al_wrap((pos + 4n))];
  }
}

/** Decode an EXPORT closure/cstring field into a resolved .cdata VA or an external symbol string. */
/** @param {string} bin @param {bigint} pos @param {bigint} cdataVa @param {bigint} cdataLen @param {bigint} need */
function xalReadExpVaOrSym(bin, pos, cdataVa, cdataLen, need) {
  return xalReadVaOrSym(bin, pos, cdataVa, cdataLen, need, "export");
}

/** Scan one object's packed EXPORT table, emitting fast-path 24-byte entries unless duplicates or external refs appear. */
/** @param {string} bin @param {bigint} pos @param {bigint} n @param {XalIntpair} cinfo @param {XalStrset} seen @param {XalVecmap} dups @param {boolean} hasExt @param {bigint} nExps @param {XalStrlist} chunks @returns {readonly unknown[]} */
function xalCollectExpsObj(bin, pos, n, cinfo, seen, dups, hasExt, nExps, chunks) {
  if ((pos >= n)) {
    return [seen, dups, hasExt, nExps, chunks];
  } else {
    const cdataVa = head(cinfo);
    const cdataLen = tail(cinfo);
    return xalBinds(
      (fn(p1)(xalReadStrAt(bin, pos)))(
        cloV(p2)(xalReadExpVaOrSym(bin, p1, cdataVa, cdataLen, 16n)),
        cstrV(p3)(xalReadExpVaOrSym(bin, p2, cdataVa, cdataLen, 8n))
      ),
      (() => {
        const ar = xalU32ToI32(xalReadU32At(bin, p3));
        const np = al_wrap((p3 + 4n));
        const extNow = (al_truthy(hasExt) ? hasExt : (stringp(cloV) || stringp(cstrV)));
        if (al_truthy((seen.get(fn) ?? null))) {
          return xalCollectExpsObj(bin, np, n, cinfo, seen, mapPut(dups, fn, [cloV, cstrV, ar]), extNow, nExps, null);
        } else {
          const nseen = mapPut(seen, fn, true);
          const nch = (
            (al_truthy(extNow) || (al_len(dups) > 0n))
              ? null
              : cons(bytesU64(ar), cons(bytesU64(cloV), cons(bytesU64(cstrV), chunks)))
          );
          return xalCollectExpsObj(bin, np, n, cinfo, nseen, dups, extNow, al_wrap((nExps + 1n)), nch);
        }
      })()
    );
  }
}

/** Pair an object's resolved .cdata base VA with its .cdata length for packed-table field decoding. */
// local
/** @param {XalIdxintmap} cvaMap @param {bigint} idx @param {readonly unknown[]} obj @returns {XalIntpair} */
function xalObjCinfo(cvaMap, idx, obj) {
  return cons((cvaMap.get(idx) ?? null), al_len(al_at(obj, 6n)));
}

/** Return an object's packed BTBL section (slot 23), or "" for objects decoded from formats without one. */
// local
/** @param {readonly unknown[]} obj @returns {string} */
function xalObjBtbl(obj) {
  if ((al_len(obj) > 23n)) {
    return al_at(obj, 23n);
  } else {
    return "";
  }
}

/** Build the 24-byte public xa_exports_table terminator (carrying BTBL magic 1112817986 when BTBL follows). */
/** @param {boolean} hasBtbl @returns {string} */
function xalExportsTermBytes(hasBtbl) {
  if (al_truthy(hasBtbl)) {
    return bytesConcat([bytesU64(0n), bytesU64(1112817986n), bytesU64(0n)]);
  } else {
    return xalZeros(24n);
  }
}

/** Collect all objects' exports in a single pass, producing finished xa_exports_table bytes on the fast path. */
/** @param {readonly XalIdxobjpair[]} iobjs @param {XalIdxintmap} cvaMap @param {boolean} hasBtbl @param {XalStrset} seen @param {XalVecmap} dups @param {boolean} hasExt @param {bigint} nExps @param {XalStrlist} chunks @returns {readonly unknown[]} */
function xalCollectExpsAll(iobjs, cvaMap, hasBtbl, seen, dups, hasExt, nExps, chunks) {
  if ((iobjs === null)) {
    const fastBytes = (
      (al_truthy(hasExt) || (al_len(dups) > 0n))
        ? null
        : bytesConcat(reverse(cons(xalExportsTermBytes(hasBtbl), chunks)))
    );
    return [nExps, dups, hasExt, fastBytes];
  } else {
    const pair = head(iobjs);
    const idx = head(pair);
    const obj = tail(pair);
    const ebin = al_at(obj, 14n);
    const elen = al_len(ebin);
    if ((elen === 0n)) {
      return xalCollectExpsAll(tail(iobjs), cvaMap, hasBtbl, seen, dups, hasExt, nExps, chunks);
    } else {
      const r = xalCollectExpsObj(ebin, 0n, elen, xalObjCinfo(cvaMap, idx, obj), seen, dups, hasExt, nExps, chunks);
      return xalCollectExpsAll(tail(iobjs), cvaMap, hasBtbl, al_at(r, 0n), al_at(r, 1n), al_at(r, 2n), al_at(r, 3n), al_at(r, 4n));
    }
  }
}

/** Run the fast single-pass export collector and report duplicate/external flags for slow-path fallback. */
/** @param {readonly XalIdxobjpair[]} iobjs @param {XalIdxintmap} cvaMap @param {boolean} hasBtbl */
function xalCollectExpsFast(iobjs, cvaMap, hasBtbl) {
  const r = xalCollectExpsAll(iobjs, cvaMap, hasBtbl, new Map(), new Map(), null, 0n, null);
  return [al_at(r, 0n), al_at(r, 1n), al_at(r, 2n), al_at(r, 3n)];
}

/** Decode a BTBL closure/cstring field into a resolved .cdata VA or an external symbol string. */
/** @param {string} bin @param {bigint} pos @param {bigint} cdataVa @param {bigint} cdataLen @param {bigint} need */
function xalReadBtblVaOrSym(bin, pos, cdataVa, cdataLen, need) {
  return xalReadVaOrSym(bin, pos, cdataVa, cdataLen, need, "btbl");
}

/** Resolve a decoded field: local VAs pass through, external names map through sym-va (nil when unresolved). */
// local
/** @param {XalIntmap} symVa */
function xalFieldVa(v, symVa) {
  if (stringp(v)) {
    return (symVa.get(v) ?? null);
  } else {
    return v;
  }
}

/** Record v as a missing symbol (once, in first-seen order) when its resolved va is nil. */
// local
/** @param {XalStrset} mm @param {XalStrlist} mr */
function xalNoteMissing(v, va, mm, mr) {
  if ((al_truthy(va) || al_truthy((mm.get(v) ?? null)))) {
    return [mm, mr];
  } else {
    return [mapPut(mm, v, true), cons(v, mr)];
  }
}

/** Record the two fields of one table row as missing symbols, in the given order, when they did not resolve. */
// local
/** @param {XalStrset} mm @param {XalStrlist} mr */
function xalNoteMissing2(v1, va1, v2, va2, mm, mr) {
  const [mm1, mr1] = xalNoteMissing(v1, va1, mm, mr);
  return xalNoteMissing(v2, va2, mm1, mr1);
}

/**
 * Slow-path row emitter: append the resolved (tag clo cstr) u64 row, or record the unresolved fields as missing.
 * Returns (values mm mr chunks); once any symbol is missing, rows are no longer accumulated.
 */
// local
/** @param {bigint} tag @param {XalIntmap} symVa @param {XalStrset} mm @param {XalStrlist} mr @param {XalStrlist} chunks */
function xalSlowRow(tag, cv, sv, symVa, mm, mr, chunks) {
  const cloVa = xalFieldVa(cv, symVa);
  const cstrVa = xalFieldVa(sv, symVa);
  if ((al_truthy(cloVa) && al_truthy(cstrVa))) {
    return [mm, mr, (
      al_truthy(mr)
        ? chunks
        : cons(bytesU64(tag), cons(bytesU64(cloVa), cons(bytesU64(cstrVa), chunks)))
    )];
  } else {
    const [mm2, mr2] = xalNoteMissing2(sv, cstrVa, cv, cloVa, mm, mr);
    return [mm2, mr2, chunks];
  }
}

/** Compute the non-user code barrier VA for one object (covering runtime, init/top/hooks, and veneers), or nil if none. */
/** @param {readonly unknown[]} obj @param {bigint} idx @param {XalIdxintmap} toffsMap @param {boolean} isA64 */
function xalObjBarrierVa(obj, idx, toffsMap, isA64, objVlists) {
  const tlen = al_len(al_at(obj, 3n));
  const vlist = ((al_truthy(isA64) && al_truthy(objVlists)) ? (objVlists.get(idx) ?? null) : null);
  const vbytes = ((vlist === null) ? 0n : al_wrap((xalListLen(vlist) * 16n)));
  const totTlen = al_wrap((tlen + vbytes));
  const ute = ((al_len(obj) > 24n) ? al_at(obj, 24n) : null);
  const effUte = ((!(ute === null)) ? ute : (al_truthy(al_at(obj, 2n)) ? 0n : ((vbytes > 0n) ? tlen : null)));
  if (((!(effUte === null)) && (effUte < totTlen))) {
    return al_wrap((4194304n + al_wrap(((toffsMap.get(idx) ?? null) + effUte))));
  } else {
    return null;
  }
}

/** Emit fixed-width local BTBL rows directly and fall back to the symbolic decoder for external fields. */
/** @param {string} bin @param {bigint} pos @param {bigint} n @param {XalIntpair} cinfo @param {boolean} hasExt @param {bigint} nBt @param {XalStrlist} chunks @param {string} zero @returns {readonly unknown[]} */
function xalCollectBtblBin(bin, pos, n, cinfo, hasExt, nBt, chunks, zero) {
  if ((pos >= n)) {
    return [hasExt, nBt, chunks];
  } else if ((al_wrap((pos + 8n)) > n)) {
    throw new Error("Truncated or malformed binary u32");
  } else {
    const clo = bytesU32At(bin, pos);
    const name = bytesU32At(bin, al_wrap((pos + 4n)));
    const cva = head(cinfo);
    const clen = tail(cinfo);
    if (((!(clo === 4294967295n)) && (!(name === 4294967295n)))) {
      if (((al_wrap((clo + 16n)) > clen) || (name >= clen))) {
        throw new Error("btbl cdata offset out of range");
      } else {
        const nch = (
          al_truthy(hasExt)
            ? null
            : cons(zero, cons(bytesU64(al_wrap((cva + clo))), cons(bytesU64(al_wrap((cva + name))), chunks)))
        );
        return xalCollectBtblBin(bin, al_wrap((pos + 8n)), n, cinfo, hasExt, al_wrap((nBt + 1n)), nch, zero);
      }
    } else {
      const [_clo, p1] = xalReadBtblVaOrSym(bin, pos, cva, clen, 16n);
      const [_name, p2] = xalReadBtblVaOrSym(bin, p1, cva, clen, 1n);
      return xalCollectBtblBin(bin, p2, n, cinfo, true, al_wrap((nBt + 1n)), null, zero);
    }
  }
}

/** Scan a legacy non-runtime object's EXPORT table as fallback BTBL entries when the object carries no BTBL section. */
/** @param {string} bin @param {bigint} pos @param {bigint} n @param {XalIntpair} cinfo @param {boolean} hasExt @param {bigint} nBt @param {XalStrlist} chunks @returns {readonly unknown[]} */
function xalCollectBtblExpFallback(bin, pos, n, cinfo, hasExt, nBt, chunks) {
  if ((pos >= n)) {
    return [hasExt, nBt, chunks];
  } else {
    const cdataVa = head(cinfo);
    const cdataLen = tail(cinfo);
    return xalBinds(
      (_fn(p1)(xalReadStrAt(bin, pos)))(
        cloV(p2)(xalReadBtblVaOrSym(bin, p1, cdataVa, cdataLen, 16n)),
        cstrV(p3)(xalReadBtblVaOrSym(bin, p2, cdataVa, cdataLen, 1n))
      ),
      (() => {
        const _chk = xalCheckRange(bin, p3, 4n, "btbl fallback arity");
        const extNow = (al_truthy(hasExt) ? hasExt : (stringp(cloV) || stringp(cstrV)));
        const nch = (
          al_truthy(extNow)
            ? null
            : cons(bytesU64(0n), cons(bytesU64(cloV), cons(bytesU64(cstrV), chunks)))
        );
        return xalCollectBtblExpFallback(bin, al_wrap((p3 + 4n)), n, cinfo, extNow, al_wrap((nBt + 1n)), nch);
      })()
    );
  }
}

/** Collect all objects' BTBL entries and non-user code barriers in a single pass, building finished BTBL bytes on the fast path. */
/** @param {readonly XalIdxobjpair[]} iobjs @param {XalIdxintmap} cvaMap @param {XalIdxintmap} toffsMap @param {boolean} isA64 @param {boolean} hasExt @param {bigint} nBt @param {XalStrlist} chunks @returns {readonly unknown[]} */
function xalCollectBtblAll(iobjs, cvaMap, toffsMap, isA64, objVlists, hasExt, nBt, chunks) {
  if ((iobjs === null)) {
    const fastBytes = ((nBt === 0n) ? "" : (al_truthy(hasExt) ? null : bytesConcat(reverse(cons(xalZeros(24n), chunks)))));
    return [nBt, hasExt, fastBytes];
  } else {
    const pair = head(iobjs);
    const idx = head(pair);
    const obj = tail(pair);
    const cinfo = xalObjCinfo(cvaMap, idx, obj);
    const btbin = xalObjBtbl(obj);
    const btlen = al_len(btbin);
    const ebin = al_at(obj, 14n);
    const elen = al_len(ebin);
    const r = ((btlen > 0n) ? xalCollectBtblBin(btbin, 0n, btlen, cinfo, hasExt, nBt, chunks, bytesU64(0n)) : (((!(al_truthy(al_at(obj, 2n)))) && (elen > 0n)) ? xalCollectBtblExpFallback(ebin, 0n, elen, cinfo, hasExt, nBt, chunks) : [hasExt, nBt, chunks]));
    const ext1 = al_at(r, 0n);
    const n1 = al_at(r, 1n);
    const ch1 = al_at(r, 2n);
    const barVa = xalObjBarrierVa(obj, idx, toffsMap, isA64, objVlists);
    const n2 = (al_truthy(barVa) ? al_wrap((n1 + 1n)) : n1);
    const ch2 = (
      ((barVa === null) || al_truthy(ext1))
        ? ch1
        : cons(bytesU64(barVa), cons(bytesU64(0n), cons(bytesU64(1n), ch1)))
    );
    return xalCollectBtblAll(tail(iobjs), cvaMap, toffsMap, isA64, objVlists, ext1, n2, ch2);
  }
}

/** Run the fast single-pass BTBL collector across all objects, returning entry count, external-ref flag, and optional finished bytes. */
/** @param {readonly XalIdxobjpair[]} iobjs @param {XalIdxintmap} cvaMap @param {XalIdxintmap} toffsMap @param {boolean} isA64 */
function xalCollectBtblFast(iobjs, cvaMap, toffsMap, isA64, objVlists) {
  const r = xalCollectBtblAll(iobjs, cvaMap, toffsMap, isA64, objVlists, null, 0n, null);
  return [al_at(r, 0n), al_at(r, 1n), al_at(r, 2n)];
}

/**
 * Pass 2a: Resolve external rel-syms-bin -> flat u64 VA string, with lazy xclo:* fallback!
 * Resolve one object's interned external symbols into a packed u64 VA table, recording any missing symbols.
 */
/** @param {string} bin @param {bigint} pos @param {bigint} n @param {XalIntmap} symVa @param {XalStrset} missMap @param {XalStrlist} missRev @param {XalStrlist} vasRev @param {boolean} hadMiss @returns {readonly unknown[]} */
function xalResolveObjSymsLoop(bin, pos, n, symVa, missMap, missRev, vasRev, hadMiss) {
  if ((pos >= n)) {
    return [((vasRev === null) ? "" : bytesConcat(reverse(vasRev))), missMap, missRev, hadMiss];
  } else {
    const [sym_2, npos] = xalReadStrAt(bin, pos);
    const va = (symVa.get(sym_2) ?? null);
    if (al_truthy(va)) {
      return xalResolveObjSymsLoop(bin, npos, n, symVa, missMap, missRev, cons(bytesU64(va), vasRev), hadMiss);
    } else if (al_truthy((missMap.get(sym_2) ?? null))) {
      return xalResolveObjSymsLoop(bin, npos, n, symVa, missMap, missRev, cons(bytesU64(0n), vasRev), true);
    } else {
      return xalResolveObjSymsLoop(bin, npos, n, symVa, mapPut(missMap, sym_2, true), cons(sym_2, missRev), cons(bytesU64(0n), vasRev), true);
    }
  }
}

/** Resolve an object's rel-syms binary against global sym-va and accumulate unresolved symbol names. */
/** @param {string} rbin @param {XalIntmap} symVa @param {XalStrset} missMap @param {XalStrlist} missRev */
function xalResolveObj(rbin, symVa, missMap, missRev) {
  const r = xalResolveObjSymsLoop(rbin, 0n, al_len(rbin), symVa, missMap, missRev, null, null);
  return [al_at(r, 0n), al_at(r, 1n), al_at(r, 2n), al_at(r, 3n)];
}

/** Resolve external symbol VA tables for all objects, tracking which objects had unresolved symbols. */
/** @param {readonly XalIdxobjpair[]} iobjs @param {XalIntmap} symVa @param {XalStrset} missMap @param {XalStrlist} missRev @param {XalIdxstrmap} vasMap @param {readonly XalIdxobjpair[]} missIobjs @returns {readonly unknown[]} */
function xalResolveAllObjsLoop(iobjs, symVa, missMap, missRev, vasMap, missIobjs) {
  if ((iobjs === null)) {
    return [vasMap, missMap, missRev, reverse(missIobjs)];
  } else {
    const pair = head(iobjs);
    const idx = head(pair);
    const rbin = al_at(tail(pair), 13n);
    if ((al_len(rbin) === 0n)) {
      return xalResolveAllObjsLoop(tail(iobjs), symVa, missMap, missRev, mapPut(vasMap, idx, ""), missIobjs);
    } else {
      const [vbin, mm2, mr2, hmiss] = xalResolveObj(rbin, symVa, missMap, missRev);
      return xalResolveAllObjsLoop(tail(iobjs), symVa, mm2, mr2, mapPut(vasMap, idx, vbin), (al_truthy(hmiss) ? cons(pair, missIobjs) : missIobjs));
    }
  }
}

/** Run Pass 2a symbol resolution across all objects to produce per-object VA tables and missing-symbol lists. */
/** @param {readonly XalIdxobjpair[]} iobjs @param {XalIntmap} symVa */
function xalResolveAllObjs(iobjs, symVa) {
  const r = xalResolveAllObjsLoop(iobjs, symVa, new Map(), null, new Map(), null);
  return [al_at(r, 0n), al_at(r, 1n), al_at(r, 2n), al_at(r, 3n)];
}

/** Check whether any unresolved symbol starts with 'xclo:', triggering lazy closure symbol registration. */
/** @param {XalStrlist} syms @returns {boolean} */
function xalHasXcloSym(syms) {
  if ((syms === null)) {
    return null;
  } else {
    const s = head(syms);
    if (((al_len(s) >= 5n) && al_truthy(stringEqAt(s, 0n, "xclo:")))) {
      return true;
    } else {
      return xalHasXcloSym(tail(syms));
    }
  }
}

/**
 * Scan xclo-defs-bin in forward object order (last-defun-wins, except first-wins for a COMDAT template instance),
 * inserting ONLY syms needed in need-map!
 */
/** @param {string} xbin @param {bigint} pos @param {bigint} n @param {bigint} cva @param {bigint} cdataLen @param {XalStrset} needMap @param {XalIntmap} symVa @returns {XalIntmap} */
function xalScanXcloDefsLoop(xbin, pos, n, cva, cdataLen, needMap, symVa) {
  if ((pos >= n)) {
    return symVa;
  } else {
    const off = xalReadU32At(xbin, pos);
    const slen = xalReadU32At(xbin, al_wrap((pos + 4n)));
    const s0 = al_wrap((pos + 8n));
    const sym_2 = xalReadSliceAt(xbin, s0, slen, "xclo def sym");
    const s1 = al_wrap((s0 + slen));
    if (((off < 0n) || (al_wrap((off + 16n)) > cdataLen))) {
      throw new Error("xclo def offset out of range");
    } else if ((al_truthy((needMap.get(sym_2) ?? null)) &&
      (!(al_truthy(xalComdatSymP(sym_2)) && symVa.has(sym_2))))) {
      return xalScanXcloDefsLoop(xbin, s1, n, cva, cdataLen, needMap, mapPut(symVa, sym_2, al_wrap((cva + off))));
    } else {
      return xalScanXcloDefsLoop(xbin, s1, n, cva, cdataLen, needMap, symVa);
    }
  }
}

/** Lazily register only the deferred xclo:* closure VAs actually referenced by relocations or exports. */
/** @param {readonly XalIdxobjpair[]} iobjs @param {XalIdxintmap} cvaMap @param {XalStrset} needMap @param {XalIntmap} symVa @returns {XalIntmap} */
function xalResolveLazyXclo(iobjs, cvaMap, needMap, symVa) {
  if ((iobjs === null)) {
    return symVa;
  } else {
    const pair = head(iobjs);
    const idx = head(pair);
    const obj = tail(pair);
    const xbin = al_at(obj, 15n);
    const xlen = al_len(xbin);
    if ((xlen === 0n)) {
      return xalResolveLazyXclo(tail(iobjs), cvaMap, needMap, symVa);
    } else {
      return xalResolveLazyXclo(tail(iobjs), cvaMap, needMap, xalScanXcloDefsLoop(xbin, 0n, xlen, (cvaMap.get(idx) ?? null), al_len(al_at(obj, 6n)), needMap, symVa));
    }
  }
}

/** Re-resolve only objects that previously missed symbols after lazy xclo:* registration populates sym-va. */
/** @param {readonly XalIdxobjpair[]} missIobjs @param {XalIntmap} symVa @param {XalIdxstrmap} vasMap @param {XalStrset} mm @param {XalStrlist} mr */
function xalReresolveMissedObjs(missIobjs, symVa, vasMap, mm, mr) {
  if ((missIobjs === null)) {
    return [vasMap, mm, mr];
  } else {
    const pair = head(missIobjs);
    const idx = head(pair);
    const rbin = al_at(tail(pair), 13n);
    const [vbin, mm2, mr2, _hm] = xalResolveObj(rbin, symVa, mm, mr);
    return xalReresolveMissedObjs(tail(missIobjs), symVa, mapPut(vasMap, idx, vbin), mm2, mr2);
  }
}

/** Verify every symbol in a list (such as init_syms) is defined in sym-va, recording any missing entries. */
/** @param {XalStrlist} syms @param {XalIntmap} symVa @param {XalStrset} missMap @param {XalStrlist} missRev */
function xalCheckSymList(syms, symVa, missMap, missRev) {
  if ((syms === null)) {
    return [missMap, missRev];
  } else {
    const s = head(syms);
    if ((al_truthy((symVa.get(s) ?? null)) || al_truthy((missMap.get(s) ?? null)))) {
      return xalCheckSymList(tail(syms), symVa, missMap, missRev);
    } else {
      return xalCheckSymList(tail(syms), symVa, mapPut(missMap, s, true), cons(s, missRev));
    }
  }
}

/** Collect any external string symbols referenced by exports (only called when has-ext=t) */
/** @param {string} bin @param {bigint} pos @param {bigint} n @param {XalIntpair} cinfo @param {XalIntmap} symVa @param {XalStrset} mm @param {XalStrlist} mr @returns {readonly unknown[]} */
function xalCollectExtExpObj(bin, pos, n, cinfo, symVa, mm, mr) {
  if ((pos >= n)) {
    return [mm, mr];
  } else {
    const cdataVa = head(cinfo);
    const cdataLen = tail(cinfo);
    return xalBinds(
      (_fn(p1)(xalReadStrAt(bin, pos)))(
        cloV(p2)(xalReadExpVaOrSym(bin, p1, cdataVa, cdataLen, 16n)),
        cstrV(p3)(xalReadExpVaOrSym(bin, p2, cdataVa, cdataLen, 8n))
      ),
      (() => {
        const _chk = xalCheckRange(bin, p3, 4n, "export arity");
        const [mm2, mr2] = xalNoteMissing2(cloV, xalFieldVa(cloV, symVa), cstrV, xalFieldVa(cstrV, symVa), mm, mr);
        return xalCollectExtExpObj(bin, al_wrap((p3 + 4n)), n, cinfo, symVa, mm2, mr2);
      })()
    );
  }
}

/** Collect unresolved external closure/cstring symbols referenced by EXPORT tables across all objects. */
/** @param {readonly XalIdxobjpair[]} iobjs @param {XalIdxintmap} cvaMap @param {XalIntmap} symVa @param {XalStrset} mm @param {XalStrlist} mr */
function xalCollectExtExpAll(iobjs, cvaMap, symVa, mm, mr) {
  if ((iobjs === null)) {
    return [mm, mr];
  } else {
    const pair = head(iobjs);
    const idx = head(pair);
    const obj = tail(pair);
    const ebin = al_at(obj, 14n);
    const elen = al_len(ebin);
    if ((elen === 0n)) {
      return xalCollectExtExpAll(tail(iobjs), cvaMap, symVa, mm, mr);
    } else {
      const r = xalCollectExtExpObj(ebin, 0n, elen, xalObjCinfo(cvaMap, idx, obj), symVa, mm, mr);
      return xalCollectExtExpAll(tail(iobjs), cvaMap, symVa, al_at(r, 0n), al_at(r, 1n));
    }
  }
}

/**
 * Slow-path export table builder (only used when duplicate exports OR external export syms exist!)
 * Preserves EXACT first-seen insertion order with last-defun-wins via tiny dups & dup-done maps!
 */
/** @param {string} bin @param {bigint} pos @param {bigint} n @param {XalIntpair} cinfo @param {XalVecmap} dups @param {XalStrset} dupDone @param {XalIntmap} symVa @param {XalStrset} mm @param {XalStrlist} mr @param {XalStrlist} chunks @returns {readonly unknown[]} */
function xalBuildExpsSlowObj(bin, pos, n, cinfo, dups, dupDone, symVa, mm, mr, chunks) {
  if ((pos >= n)) {
    return [dupDone, mm, mr, chunks];
  } else {
    const cdataVa = head(cinfo);
    const cdataLen = tail(cinfo);
    return xalBinds(
      (fn(p1)(xalReadStrAt(bin, pos)))(
        cloV(p2)(xalReadExpVaOrSym(bin, p1, cdataVa, cdataLen, 16n)),
        cstrV(p3)(xalReadExpVaOrSym(bin, p2, cdataVa, cdataLen, 8n))
      ),
      (() => {
        const ar = xalU32ToI32(xalReadU32At(bin, p3));
        const np = al_wrap((p3 + 4n));
        const drec = (dups.get(fn) ?? null);
        if ((al_truthy(drec) && al_truthy((dupDone.get(fn) ?? null)))) {
          return xalBuildExpsSlowObj(bin, np, n, cinfo, dups, dupDone, symVa, mm, mr, chunks);
        } else {
          const ndone = (al_truthy(drec) ? mapPut(dupDone, fn, true) : dupDone);
          const row = (al_truthy(drec) ? drec : [cloV, cstrV, ar]);
          const [mm2, mr2, ch2] = xalSlowRow(al_at(row, 2n), al_at(row, 0n), al_at(row, 1n), symVa, mm, mr, chunks);
          return xalBuildExpsSlowObj(bin, np, n, cinfo, dups, ndone, symVa, mm2, mr2, ch2);
        }
      })()
    );
  }
}

/** Build the null-terminated xa_exports_table on the slow path when duplicate exports or external refs exist. */
/** @param {readonly XalIdxobjpair[]} iobjs @param {XalIdxintmap} cvaMap @param {boolean} hasBtbl @param {XalVecmap} dups @param {XalStrset} dupDone @param {XalIntmap} symVa @param {XalStrset} mm @param {XalStrlist} mr @param {XalStrlist} chunks @returns {readonly unknown[]} */
function xalBuildExpsSlowAll(iobjs, cvaMap, hasBtbl, dups, dupDone, symVa, mm, mr, chunks) {
  if ((iobjs === null)) {
    return [(al_truthy(mr) ? "" : bytesConcat(reverse(cons(xalExportsTermBytes(hasBtbl), chunks)))), mm, mr];
  } else {
    const pair = head(iobjs);
    const idx = head(pair);
    const obj = tail(pair);
    const ebin = al_at(obj, 14n);
    const elen = al_len(ebin);
    if ((elen === 0n)) {
      return xalBuildExpsSlowAll(tail(iobjs), cvaMap, hasBtbl, dups, dupDone, symVa, mm, mr, chunks);
    } else {
      const r = xalBuildExpsSlowObj(ebin, 0n, elen, xalObjCinfo(cvaMap, idx, obj), dups, dupDone, symVa, mm, mr, chunks);
      return xalBuildExpsSlowAll(tail(iobjs), cvaMap, hasBtbl, dups, al_at(r, 0n), symVa, al_at(r, 1n), al_at(r, 2n), al_at(r, 3n));
    }
  }
}

/** Entrypoint for slow-path xa_exports_table construction preserving first-seen order with last-definition-wins. */
/** @param {readonly XalIdxobjpair[]} iobjs @param {readonly unknown[]} cfg @param {XalIntmap} symVa @param {XalStrset} mm @param {XalStrlist} mr */
function xalBuildExpsSlow(iobjs, cfg, symVa, mm, mr) {
  const r = xalBuildExpsSlowAll(iobjs, al_at(cfg, 0n), al_at(cfg, 2n), al_at(cfg, 1n), new Map(), symVa, mm, mr, null);
  return [al_at(r, 0n), al_at(r, 1n), al_at(r, 2n)];
}

/** Collect unresolved external closure/cstring symbols from one object's packed BTBL section. */
/** @param {string} bin @param {bigint} pos @param {bigint} n @param {XalIntpair} cinfo @param {XalIntmap} symVa @param {XalStrset} mm @param {XalStrlist} mr @returns {readonly unknown[]} */
function xalCollectExtBtblBin(bin, pos, n, cinfo, symVa, mm, mr) {
  if ((pos >= n)) {
    return [mm, mr];
  } else {
    const cdataVa = head(cinfo);
    const cdataLen = tail(cinfo);
    return xalBinds(
      (cloV(p1)(xalReadBtblVaOrSym(bin, pos, cdataVa, cdataLen, 16n)))(
        cstrV(p2)(xalReadBtblVaOrSym(bin, p1, cdataVa, cdataLen, 1n)),
        mm2(mr2)(xalNoteMissing2(cloV, xalFieldVa(cloV, symVa), cstrV, xalFieldVa(cstrV, symVa), mm, mr))
      ),
      xalCollectExtBtblBin(bin, p2, n, cinfo, symVa, mm2, mr2)
    );
  }
}

/** Collect unresolved external closure/cstring symbols referenced by BTBL entries across all objects. */
/** @param {readonly XalIdxobjpair[]} iobjs @param {XalIdxintmap} cvaMap @param {XalIntmap} symVa @param {XalStrset} mm @param {XalStrlist} mr */
function xalCollectExtBtblAll(iobjs, cvaMap, symVa, mm, mr) {
  if ((iobjs === null)) {
    return [mm, mr];
  } else {
    const pair = head(iobjs);
    const idx = head(pair);
    const obj = tail(pair);
    const cinfo = xalObjCinfo(cvaMap, idx, obj);
    const btbin = xalObjBtbl(obj);
    const btlen = al_len(btbin);
    const ebin = al_at(obj, 14n);
    const elen = al_len(ebin);
    if ((btlen > 0n)) {
      const r = xalCollectExtBtblBin(btbin, 0n, btlen, cinfo, symVa, mm, mr);
      return xalCollectExtBtblAll(tail(iobjs), cvaMap, symVa, al_at(r, 0n), al_at(r, 1n));
    } else if (((!(al_truthy(al_at(obj, 2n)))) && (elen > 0n))) {
      const r = xalCollectExtExpObj(ebin, 0n, elen, cinfo, symVa, mm, mr);
      return xalCollectExtBtblAll(tail(iobjs), cvaMap, symVa, al_at(r, 0n), al_at(r, 1n));
    } else {
      return xalCollectExtBtblAll(tail(iobjs), cvaMap, symVa, mm, mr);
    }
  }
}

/** Resolve and emit one object's packed BTBL records on the slow path (when external symbol refs exist). */
/** @param {string} bin @param {bigint} pos @param {bigint} n @param {XalIntpair} cinfo @param {XalIntmap} symVa @param {XalStrset} mm @param {XalStrlist} mr @param {XalStrlist} chunks @returns {readonly unknown[]} */
function xalBuildBtblSlowBin(bin, pos, n, cinfo, symVa, mm, mr, chunks) {
  if ((pos >= n)) {
    return [mm, mr, chunks];
  } else {
    const cdataVa = head(cinfo);
    const cdataLen = tail(cinfo);
    return xalBinds(
      (cloV(p1)(xalReadBtblVaOrSym(bin, pos, cdataVa, cdataLen, 16n)))(
        cstrV(p2)(xalReadBtblVaOrSym(bin, p1, cdataVa, cdataLen, 1n)),
        (mm2(mr2, ch2))(xalSlowRow(0n, cloV, cstrV, symVa, mm, mr, chunks))
      ),
      xalBuildBtblSlowBin(bin, p2, n, cinfo, symVa, mm2, mr2, ch2)
    );
  }
}

/** Resolve and emit a legacy non-runtime object's EXPORT records as BTBL entries on the slow path. */
/** @param {string} bin @param {bigint} pos @param {bigint} n @param {XalIntpair} cinfo @param {XalIntmap} symVa @param {XalStrset} mm @param {XalStrlist} mr @param {XalStrlist} chunks @returns {readonly unknown[]} */
function xalBuildBtblSlowExp(bin, pos, n, cinfo, symVa, mm, mr, chunks) {
  if ((pos >= n)) {
    return [mm, mr, chunks];
  } else {
    const cdataVa = head(cinfo);
    const cdataLen = tail(cinfo);
    return xalBinds(
      (_fn(p1)(xalReadStrAt(bin, pos)))(
        cloV(p2)(xalReadBtblVaOrSym(bin, p1, cdataVa, cdataLen, 16n)),
        cstrV(p3)(xalReadBtblVaOrSym(bin, p2, cdataVa, cdataLen, 1n))
      ),
      (() => {
        const _chk = xalCheckRange(bin, p3, 4n, "btbl slow fallback arity");
        const [mm2, mr2, ch2] = xalSlowRow(0n, cloV, cstrV, symVa, mm, mr, chunks);
        return xalBuildBtblSlowExp(bin, al_wrap((p3 + 4n)), n, cinfo, symVa, mm2, mr2, ch2);
      })()
    );
  }
}

/** Build the null-terminated BTBL section across all objects on the slow path when external BTBL symbol refs exist. */
/** @param {readonly XalIdxobjpair[]} iobjs @param {XalIdxintmap} cvaMap @param {XalIdxintmap} toffsMap @param {boolean} isA64 @param {XalIntmap} symVa @param {XalStrset} mm @param {XalStrlist} mr @param {XalStrlist} chunks @returns {readonly unknown[]} */
function xalBuildBtblSlowAll(iobjs, cvaMap, toffsMap, isA64, objVlists, symVa, mm, mr, chunks) {
  if ((iobjs === null)) {
    return [(al_truthy(mr) ? "" : bytesConcat(reverse(cons(xalZeros(24n), chunks)))), mm, mr];
  } else {
    const pair = head(iobjs);
    const idx = head(pair);
    const obj = tail(pair);
    const cinfo = xalObjCinfo(cvaMap, idx, obj);
    const btbin = xalObjBtbl(obj);
    const btlen = al_len(btbin);
    const ebin = al_at(obj, 14n);
    const elen = al_len(ebin);
    const r = ((btlen > 0n) ? xalBuildBtblSlowBin(btbin, 0n, btlen, cinfo, symVa, mm, mr, chunks) : (((!(al_truthy(al_at(obj, 2n)))) && (elen > 0n)) ? xalBuildBtblSlowExp(ebin, 0n, elen, cinfo, symVa, mm, mr, chunks) : [mm, mr, chunks]));
    const mm1 = al_at(r, 0n);
    const mr1 = al_at(r, 1n);
    const ch1 = al_at(r, 2n);
    const barVa = xalObjBarrierVa(obj, idx, toffsMap, isA64, objVlists);
    const ch2 = (
      ((barVa === null) || al_truthy(mr1))
        ? ch1
        : cons(bytesU64(barVa), cons(bytesU64(0n), cons(bytesU64(1n), ch1)))
    );
    return xalBuildBtblSlowAll(tail(iobjs), cvaMap, toffsMap, isA64, objVlists, symVa, mm1, mr1, ch2);
  }
}

/** Entrypoint for slow-path BTBL construction resolving external symbol references and appending per-object barriers. */
/** @param {readonly XalIdxobjpair[]} iobjs @param {readonly unknown[]} cfg @param {XalIntmap} symVa @param {XalStrset} mm @param {XalStrlist} mr */
function xalBuildBtblSlow(iobjs, cfg, symVa, mm, mr) {
  const r = xalBuildBtblSlowAll(iobjs, al_at(cfg, 0n), al_at(cfg, 1n), al_at(cfg, 2n), al_at(cfg, 3n), symVa, mm, mr, null);
  return [al_at(r, 0n), al_at(r, 1n), al_at(r, 2n)];
}

/** Take at most the first k elements from a list (used to bound missing-symbol diagnostics). */
/** @template A @param {readonly A[]} xs @param {bigint} k @param {readonly A[]} acc @returns {readonly A[]} */
function xalTakeN(xs, k, acc) {
  if (((xs === null) || (k <= 0n))) {
    return reverse(acc);
  } else {
    return xalTakeN(tail(xs), al_wrap((k - 1n)), cons(head(xs), acc));
  }
}

/** Format up to 20 unresolved symbol names (plus remaining count) into a link error message. */
/** @param {XalStrlist} missList @returns {string} */
function xalFormatMissing(missList) {
  const tot = xalListLen(missList);
  const prev = stringJoin(xalTakeN(missList, 20n, null), ", ");
  const more = ((tot > 20n) ? (" (+" + al_str(al_wrap((tot - 20n))) + " more)") : "");
  return bytesConcat(["Unresolved symbols (", al_str(tot), "): ", prev, more]);
}

/**
 * Pass 2b: Per-object and split-slice relocation patching (local bit31 or packed external VA index)
 * Resolve a local relocation from its section VA, or index the packed external VA table directly.
 */
/** @param {bigint} tc @param {readonly bigint[]} baseVas @param {string} vasBin */
function xalResolveTarget(tc, baseVas, vasBin) {
  if ((tc >= 2147483648n)) {
    const bva = al_at(baseVas, ((tc >> 29n) & 3n));
    if ((bva === 0n)) {
      return null;
    } else {
      return al_wrap((bva + (tc & 536870911n)));
    }
  } else if ((tc < (al_len(vasBin) >> 3n))) {
    return bytesU64At(vasBin, al_wrap((tc << 3n)));
  } else {
    throw new Error("Relocation symbol index out of bounds");
  }
}

/** Apply sorted x86-64 PC-relative relocations. The bias translates object offsets into a job's text slice. */
/** @param {string} tbytes @param {bigint} tlim @param {bigint} pcBase @param {string} relBin @param {bigint} pos @param {bigint} rend @param {readonly bigint[]} baseVas @param {string} vasBin @param {bigint} bias @param {bigint} prev @param {XalStrlist} chunks @param {string} objId @returns {readonly unknown[]} */
function xalPatchTextLoop(tbytes, tlim, pcBase, relBin, pos, rend, baseVas, vasBin, bias, prev, chunks, objId) {
  if ((pos >= rend)) {
    const c2 = ((prev < tlim) ? cons(al_sub(tbytes, prev, tlim), chunks) : chunks);
    return [bytesConcat(reverse(c2)), null];
  } else {
    const relOff = al_wrap((bytesU32At(relBin, pos) - bias));
    const end = al_wrap((relOff + 4n));
    if ((end > tlim)) {
      return [null, ("Object " + objId + ": TEXT_REL32 offset out of range")];
    } else if ((relOff < prev)) {
      return [null, ("Object " + objId + ": overlapping or unsorted TEXT_REL32")];
    } else {
      const tc = bytesU32At(relBin, al_wrap((pos + 4n)));
      const tva = xalResolveTarget(tc, baseVas, vasBin);
      if ((tva === null)) {
        return [null, ("Object " + objId + ": local relocation targets unallocated section")];
      } else {
        const rel = al_wrap((tva - al_wrap((pcBase + relOff))));
        if (((rel < -2147483648n) || (rel > 2147483647n))) {
          return [null, ("Object " + objId + ": TEXT_REL32 overflow")];
        } else {
          const c1 = ((relOff > prev) ? cons(al_sub(tbytes, prev, relOff), chunks) : chunks);
          const c2 = cons(bytesU32(rel), c1);
          return xalPatchTextLoop(tbytes, tlim, pcBase, relBin, al_wrap((pos + 8n)), rend, baseVas, vasBin, bias, end, c2, objId);
        }
      }
    }
  }
}

/** Apply sorted AArch64 relocations (CALL26/JUMP26 with veneers, ADRP+ADD ADR21, and ABS64) to a .text slice. */
/** @param {string} tbytes @param {bigint} tlim @param {bigint} textVa @param {string} relBin @param {bigint} pos @param {bigint} rend @param {readonly bigint[]} baseVas @param {string} vasBin @param {bigint} thresh @param {bigint} bias @param {bigint} prev @param {XalStrlist} chunks @param {string} objId @returns {readonly unknown[]} */
function xalPatchTextA64Loop(tbytes, tlim, textVa, relBin, pos, rend, baseVas, vasBin, veneerMap, thresh, bias, prev, chunks, objId) {
  if ((pos >= rend)) {
    const c2 = ((prev < tlim) ? cons(al_sub(tbytes, prev, tlim), chunks) : chunks);
    return [bytesConcat(reverse(c2)), null];
  } else {
    const rawOff = bytesU32At(relBin, pos);
    const kind = (rawOff >> 29n);
    const relOff = al_wrap(((rawOff & 536870911n) - bias));
    const end = al_wrap((relOff + ((kind >= 2n) ? 8n : 4n)));
    if ((kind > 3n)) {
      return [null, ("Object " + objId + ": unknown AArch64 relocation kind")];
    } else if (((kind < 3n) && (!(((rawOff & 536870911n) & 3n) === 0n)))) {
      return [null, ("Object " + objId + ": unaligned AArch64 text relocation")];
    } else if ((end > tlim)) {
      return [null, ("Object " + objId + ": AArch64 text relocation offset out of range")];
    } else if ((relOff < prev)) {
      return [null, ("Object " + objId + ": overlapping or unsorted AArch64 text relocation")];
    } else {
      const tc = bytesU32At(relBin, al_wrap((pos + 4n)));
      const tva = xalResolveTarget(tc, baseVas, vasBin);
      if ((tva === null)) {
        return [null, ("Object " + objId + ": local relocation targets unallocated section")];
      } else {
        const pc = al_wrap((textVa + relOff));
        const c1 = ((relOff > prev) ? cons(al_sub(tbytes, prev, relOff), chunks) : chunks);
        if ((kind < 2n)) {
          const rawD = al_wrap((tva - pc));
          const useV = xalA64OutsideThresh(rawD, thresh);
          const effTva = (al_truthy(useV) ? (al_truthy(veneerMap) ? (veneerMap.get(tva) ?? null) : null) : tva);
          if ((effTva === null)) {
            return [null, ("Object " + objId + ": missing AArch64 veneer for target")];
          } else {
            const delta = (al_truthy(useV) ? al_wrap((effTva - pc)) : rawD);
            if (((!((delta & 3n) === 0n)) || (delta < -134217728n) || (delta > 134217724n))) {
              return [null, ("Object " + objId + ": AArch64 CALL26/JUMP26 overflow")];
            } else {
              const baseOp = ((kind === 0n) ? 2483027968n : 335544320n);
              const word = (baseOp | ((delta >> 2n) & 67108863n));
              const c2 = cons(bytesU32(word), c1);
              return xalPatchTextA64Loop(tbytes, tlim, textVa, relBin, al_wrap((pos + 8n)), rend, baseVas, vasBin, veneerMap, thresh, bias, end, c2, objId);
            }
          }
        } else if ((kind === 2n)) {
          const w0 = bytesU32At(tbytes, relOff);
          const w1 = bytesU32At(tbytes, al_wrap((relOff + 4n)));
          const rd = (w0 & 31n);
          if ((!(((w0 & 2667577344n) === 2415919104n) &&
            ((w1 & 4290772992n) === 2432696320n) &&
            ((w1 & 31n) === rd) &&
            (((w1 >> 5n) & 31n) === rd) &&
            (!(rd === 31n))))) {
            return [null, ("Object " + objId + ": invalid AArch64 ADR21 template or rd=31")];
          } else {
            const pdelta = al_wrap(((tva >> 12n) - (pc >> 12n)));
            if (((pdelta < -1048576n) || (pdelta > 1048575n))) {
              return [null, ("Object " + objId + ": AArch64 ADR21 overflow")];
            } else {
              const immlo = (pdelta & 3n);
              const immhi = ((pdelta >> 2n) & 524287n);
              const adrpW = (2415919104n | (al_wrap((immlo << 29n)) | (al_wrap((immhi << 5n)) | rd)));
              const lo12 = (tva & 4095n);
              const addW = (2432696320n | (al_wrap((lo12 << 10n)) | (al_wrap((rd << 5n)) | rd)));
              const c2 = cons((bytesU32(adrpW) + bytesU32(addW)), c1);
              return xalPatchTextA64Loop(tbytes, tlim, textVa, relBin, al_wrap((pos + 8n)), rend, baseVas, vasBin, veneerMap, thresh, bias, end, c2, objId);
            }
          }
        } else {
          const c2 = cons(bytesU64(tva), c1);
          return xalPatchTextA64Loop(tbytes, tlim, textVa, relBin, al_wrap((pos + 8n)), rend, baseVas, vasBin, veneerMap, thresh, bias, end, c2, objId);
        }
      }
    }
  }
}

/** Apply sorted 64-bit absolute relocations (CDATA_REL64) to a .cdata buffer. */
/** @param {string} cbytes @param {bigint} clen @param {string} relBin @param {bigint} pos @param {bigint} rlen @param {readonly bigint[]} baseVas @param {string} vasBin @param {bigint} prev @param {XalStrlist} chunks @param {string} objId @returns {readonly unknown[]} */
function xalPatchCdataLoop(cbytes, clen, relBin, pos, rlen, baseVas, vasBin, prev, chunks, objId) {
  if ((pos >= rlen)) {
    const c2 = ((prev < clen) ? cons(al_sub(cbytes, prev, clen), chunks) : chunks);
    return [bytesConcat(reverse(c2)), null];
  } else {
    const relOff = bytesU32At(relBin, pos);
    const tc = bytesU32At(relBin, al_wrap((pos + 4n)));
    if (((relOff < 0n) || (al_wrap((relOff + 8n)) > clen))) {
      return [null, ("Object " + objId + ": CDATA_REL64 offset out of range")];
    } else if ((relOff < prev)) {
      return [null, ("Object " + objId + ": overlapping or unsorted CDATA_REL64")];
    } else {
      const tva = xalResolveTarget(tc, baseVas, vasBin);
      if ((tva === null)) {
        return [null, ("Object " + objId + ": local relocation targets unallocated section")];
      } else {
        const c1 = ((relOff > prev) ? cons(al_sub(cbytes, prev, relOff), chunks) : chunks);
        const c2 = cons(bytesU64(tva), c1);
        return xalPatchCdataLoop(cbytes, clen, relBin, al_wrap((pos + 8n)), rlen, baseVas, vasBin, al_wrap((relOff + 8n)), c2, objId);
      }
    }
  }
}

/** Patch a job's private .text slice using object-relative relocation offsets and the original section bases. */
/** @param {string} tb @param {string} tr @param {bigint} rstart @param {bigint} rend @param {bigint} bias @param {readonly bigint[]} bvas @param {string} vasBin @param {string} oid @returns {readonly unknown[]} */
function xalPatchJobText(tb, tr, rstart, rend, bias, bvas, vasBin, a64Cfg, oid) {
  if ((rstart === rend)) {
    return [tb, null];
  } else {
    const textVa = al_wrap((al_at(bvas, 0n) + bias));
    const tlim = al_len(tb);
    if (al_truthy(a64Cfg)) {
      return xalPatchTextA64Loop(tb, tlim, textVa, tr, rstart, rend, bvas, vasBin, al_at(a64Cfg, 0n), al_at(a64Cfg, 1n), bias, 0n, null, oid);
    } else {
      return xalPatchTextLoop(tb, tlim, al_wrap((textVa + 4n)), tr, rstart, rend, bvas, vasBin, bias, 0n, null, oid);
    }
  }
}

/**
 * Patch job vec (11 slots):
 * kind=0 (whole obj): #(0 idx tb tr cb cr bvas vbin oid work-size a64-cfg)
 * kind=1 (text slice): #(1 key tb tr (vec text-bias r0 r1) nil bvas vbin oid work-size a64-cfg)
 * kind=2 (cdata only): #(2 key nil nil cb cr bvas vbin oid work-size a64-cfg)
 * Execute one relocation-patching job (whole object, split .text slice, or .cdata-only) inside a temporary arena.
 */
/** @param {readonly unknown[]} job @returns {readonly unknown[]} */
function xalExecPatchJob(job) {
  {
    // with-arena
    const kind = al_at(job, 0n);
    const key = al_at(job, 1n);
    const bvas = al_at(job, 6n);
    const vasBin = al_at(job, 7n);
    const _vasCheck = (((al_len(vasBin) & 7n) === 0n) ? null : (() => { throw new Error("Truncated u64 table"); })());
    const oid = al_at(job, 8n);
    const a64Cfg = al_vec_get_or(job, 10n, null);
    if ((kind === 0n)) {
      const tb = al_at(job, 2n);
      const tr = al_at(job, 3n);
      const cb = al_at(job, 4n);
      const cr = al_at(job, 5n);
      const ptRes = xalPatchJobText(tb, tr, 0n, al_len(tr), 0n, bvas, vasBin, a64Cfg, oid);
      if (al_truthy(al_at(ptRes, 1n))) {
        return [sym("err"), key, al_at(ptRes, 1n)];
      } else {
        const pcRes = (
          (al_len(cr) === 0n)
            ? [cb, null]
            : xalPatchCdataLoop(cb, al_len(cb), cr, 0n, al_len(cr), bvas, vasBin, 0n, null, oid)
        );
        if (al_truthy(al_at(pcRes, 1n))) {
          return [sym("err"), key, al_at(pcRes, 1n)];
        } else {
          return [sym("ok"), key, cons(al_at(ptRes, 0n), al_at(pcRes, 0n))];
        }
      }
    } else if ((kind === 1n)) {
      const tb = al_at(job, 2n);
      const tr = al_at(job, 3n);
      const rng = al_at(job, 4n);
      const ptRes = xalPatchJobText(tb, tr, al_at(rng, 1n), al_at(rng, 2n), al_at(rng, 0n), bvas, vasBin, a64Cfg, oid);
      if (al_truthy(al_at(ptRes, 1n))) {
        return [sym("err"), key, al_at(ptRes, 1n)];
      } else {
        return [sym("ok"), key, al_at(ptRes, 0n)];
      }
    } else {
      const cb = al_at(job, 4n);
      const cr = al_at(job, 5n);
      const pcRes = xalPatchCdataLoop(cb, al_len(cb), cr, 0n, al_len(cr), bvas, vasBin, 0n, null, oid);
      if (al_truthy(al_at(pcRes, 1n))) {
        return [sym("err"), key, al_at(pcRes, 1n)];
      } else {
        return [sym("ok"), key, al_at(pcRes, 0n)];
      }
    }
  }
}

/** Actor worker loop receiving relocation patch jobs and returning tagged patched byte chunks until nil shutdown. */
/** @param {Pid} parent @caps !actors */
function xalPatchWorkerLoop(parent) {
  const cont = (() => {
    const __xar_msg = recv(); // recv-match
    if ((__xar_msg === null)) {
      return null;
    }
    const job = __xar_msg;
    send(parent, cons(self(), xalExecPatchJob(job)));
    return true;
  })();
  if (al_truthy(cont)) {
    return xalPatchWorkerLoop(parent);
  } else {
    return null;
  }
}

/** Coordinator loop collecting parallel relocation patch results and draining workers cleanly on completion or error. */
/** @param {XalVeclist} remJobs @param {bigint} pending @param {ReadonlyMap<bigint, unknown>} pmap @caps !actors */
function xalPatchPoolLoop(remJobs, pending, pmap, firstErr) {
  if ((pending <= 0n)) {
    return [pmap, firstErr];
  } else {
    const wrap = recv();
    const wpid = head(wrap);
    const res = tail(wrap);
    const tag = al_at(res, 0n);
    const key = al_at(res, 1n);
    const npmap = (al_eq(tag, sym("ok")) ? mapPut(pmap, key, al_at(res, 2n)) : pmap);
    const nerr = ((al_eq(tag, sym("err")) && (firstErr === null)) ? al_at(res, 2n) : firstErr);
    if (((remJobs === null) || al_truthy(nerr))) {
      send(wpid, null);
      return xalPatchPoolLoop(remJobs, al_wrap((pending - 1n)), npmap, nerr);
    } else {
      send(wpid, head(remJobs));
      return xalPatchPoolLoop(tail(remJobs), pending, npmap, nerr);
    }
  }
}

/** Run relocation patch jobs sequentially when workers <= 1 or only one job exists. */
/** @param {XalVeclist} jobs @param {ReadonlyMap<bigint, unknown>} pmap */
function xalPatchSeqLoop(jobs, pmap) {
  if ((jobs === null)) {
    return [pmap, null];
  } else {
    const res = xalExecPatchJob(head(jobs));
    if (al_eq(al_at(res, 0n), sym("err"))) {
      return [null, al_at(res, 2n)];
    } else {
      return xalPatchSeqLoop(tail(jobs), mapPut(pmap, al_at(res, 1n), al_at(res, 2n)));
    }
  }
}

/** Spawn n actor workers for parallel relocation patching. */
/** @param {Pid} parent @param {bigint} n @param {readonly Pid[]} acc @caps !actors @returns {readonly Pid[]} */
function xalSpawnPatchWorkers(parent, n, acc) {
  if ((n <= 0n)) {
    return acc;
  } else {
    return xalSpawnPatchWorkers(parent, al_wrap((n - 1n)), cons(spawn(xalPatchWorkerLoop, [parent]), acc));
  }
}

/** Sum relocation work bytes across patch jobs to avoid actor-spawn overhead on small links. */
/** @param {XalVeclist} jobs @param {bigint} acc @returns {bigint} */
function xalSumPatchWork(jobs, acc) {
  if ((jobs === null)) {
    return acc;
  } else {
    return xalSumPatchWork(tail(jobs), al_wrap((acc + al_at(head(jobs), 9n))));
  }
}

/** Execute relocation patch jobs sequentially for small links (<256 KiB reloc work) or across a work-stealing LPT actor pool. */
/** @param {XalVeclist} jobs @param {bigint} workers @caps !actors */
function xalRunPatchJobs(jobs, workers) {
  if ((jobs === null)) {
    return [new Map(), null];
  } else if (((workers <= 1n) || (tail(jobs) === null) || (xalSumPatchWork(jobs, 0n) < 262144n))) {
    return xalPatchSeqLoop(jobs, new Map());
  } else {
    const sorted = xalSortVdesc(jobs, 9n);
    const nw = xalMin2(workers, xalListLen(sorted));
    const pids = xalSpawnPatchWorkers(self(), nw, null);
    const [rem, pend] = xalDispatchInit(pids, sorted, 0n);
    return xalPatchPoolLoop(rem, pend, new Map(), null);
  }
}

/** Split huge .text (>= 32KB rel32 = 4096 relocs) into 4 parallel slices across workers! */
/** @param {readonly XalIdxobjpair[]} iobjs @param {XalIdxintmap} toffsMap @param {XalIdxintmap} gvaMap @param {XalIdxintmap} mvaMap @param {XalIdxintmap} cvaMap @param {XalIdxstrmap} vasMap @param {bigint} workers @param {XalVeclist} acc @returns {XalVeclist} */
function xalBuildPatchJobs(iobjs, toffsMap, gvaMap, mvaMap, cvaMap, vasMap, workers, a64Cfg, acc) {
  if ((iobjs === null)) {
    return reverse(acc);
  } else {
    const pair = head(iobjs);
    const idx = head(pair);
    const obj = tail(pair);
    const tr = al_at(obj, 11n);
    const cr = al_at(obj, 12n);
    const trlen = al_len(tr);
    const crlen = al_len(cr);
    const work = al_wrap((trlen + crlen));
    if ((work === 0n)) {
      return xalBuildPatchJobs(tail(iobjs), toffsMap, gvaMap, mvaMap, cvaMap, vasMap, workers, a64Cfg, acc);
    } else {
      const bvas = [
        al_wrap((4194304n + (toffsMap.get(idx) ?? null))),
        (gvaMap.get(idx) ?? null),
        (mvaMap.get(idx) ?? null),
        (cvaMap.get(idx) ?? null)
      ];
      const tb = al_at(obj, 3n);
      const cb = al_at(obj, 6n);
      const vbin = (vasMap.get(idx) ?? null);
      const oid = al_at(obj, 0n);
      const basek = al_wrap((idx << 3n));
      const jobA64 = (al_truthy(a64Cfg) ? [((al_at(a64Cfg, 0n)).get(idx) ?? null), al_at(a64Cfg, 1n)] : null);
      if (((workers > 1n) && (trlen >= 32768n))) {
        const tlen = al_len(tb);
        const q1 = ((trlen >> 2n) & -8n);
        const q2 = ((trlen >> 1n) & -8n);
        const q3 = (al_wrap((q2 + q1)) & -8n);
        const r1 = xalReadU32At(tr, q1);
        const r2 = xalReadU32At(tr, q2);
        const r3 = xalReadU32At(tr, q3);
        const o1 = (al_truthy(a64Cfg) ? (r1 & 536870911n) : r1);
        const o2 = (al_truthy(a64Cfg) ? (r2 & 536870911n) : r2);
        const o3 = (al_truthy(a64Cfg) ? (r3 & 536870911n) : r3);
        if (((o1 <= o2) && (o2 <= o3) && (o3 <= tlen))) {
          const j0 = [
            1n,
            al_wrap((basek + 1n)),
            al_sub(tb, 0n, o1),
            al_sub(tr, 0n, q1),
            [0n, 0n, q1],
            null,
            bvas,
            vbin,
            oid,
            q1,
            jobA64
          ];
          const j1 = [
            1n,
            al_wrap((basek + 2n)),
            al_sub(tb, o1, o2),
            al_sub(tr, q1, q2),
            [o1, 0n, al_wrap((q2 - q1))],
            null,
            bvas,
            vbin,
            oid,
            al_wrap((q2 - q1)),
            jobA64
          ];
          const j2 = [
            1n,
            al_wrap((basek + 3n)),
            al_sub(tb, o2, o3),
            al_sub(tr, q2, q3),
            [o2, 0n, al_wrap((q3 - q2))],
            null,
            bvas,
            vbin,
            oid,
            al_wrap((q3 - q2)),
            jobA64
          ];
          const j3 = [
            1n,
            al_wrap((basek + 4n)),
            al_sub(tb, o3, tlen),
            al_sub(tr, q3, trlen),
            [o3, 0n, al_wrap((trlen - q3))],
            null,
            bvas,
            vbin,
            oid,
            al_wrap((trlen - q3)),
            jobA64
          ];
          const a1 = cons(j3, cons(j2, cons(j1, cons(j0, acc))));
          const a2 = (
            (crlen > 0n)
              ? cons([2n, al_wrap((basek + 5n)), null, null, cb, cr, bvas, vbin, oid, crlen, jobA64], a1)
              : a1
          );
          return xalBuildPatchJobs(tail(iobjs), toffsMap, gvaMap, mvaMap, cvaMap, vasMap, workers, a64Cfg, a2);
        } else {
          const job = [0n, basek, tb, tr, cb, cr, bvas, vbin, oid, work, jobA64];
          return xalBuildPatchJobs(tail(iobjs), toffsMap, gvaMap, mvaMap, cvaMap, vasMap, workers, a64Cfg, cons(job, acc));
        }
      } else {
        const job = [0n, basek, tb, tr, cb, cr, bvas, vbin, oid, work, jobA64];
        return xalBuildPatchJobs(tail(iobjs), toffsMap, gvaMap, mvaMap, cvaMap, vasMap, workers, a64Cfg, cons(job, acc));
      }
    }
  }
}

/**
 * Final chunk assembly helpers (only ~250 whole-section chunks!)
 * Assemble aligned patched .text buffers (reassembling 4-way split slices) and AArch64 veneer islands in order.
 */
/** @param {readonly XalIdxobjpair[]} iobjs @param {XalIdxintmap} toffsMap @param {bigint} curOff @param {ReadonlyMap<bigint, unknown>} pmap @param {boolean} isA64 @param {XalStrlist} chunks */
function xalEmitTextsPatched(iobjs, toffsMap, curOff, pmap, isA64, objVlists, chunks) {
  if ((iobjs === null)) {
    return [curOff, chunks];
  } else {
    const pair = head(iobjs);
    const idx = head(pair);
    const obj = tail(pair);
    const objOff = (toffsMap.get(idx) ?? null);
    const pad = al_wrap((objOff - curOff));
    const c0 = ((pad > 0n) ? cons((al_truthy(isA64) ? xalA64Nops(pad) : xalNops(pad)), chunks) : chunks);
    const basek = al_wrap((idx << 3n));
    const s0 = (pmap.get(al_wrap((basek + 1n))) ?? null);
    const tlen = al_len(al_at(obj, 3n));
    const c1 = (
      al_truthy(s0)
        ? (() => {
          const s1 = (pmap.get(al_wrap((basek + 2n))) ?? null);
          const s2 = (pmap.get(al_wrap((basek + 3n))) ?? null);
          const s3 = (pmap.get(al_wrap((basek + 4n))) ?? null);
          return cons(s3, cons(s2, cons(s1, cons(s0, c0))));
        })()
        : (() => {
          const pr = (pmap.get(basek) ?? null);
          const tb = (al_truthy(pr) ? head(pr) : al_at(obj, 3n));
          if ((tlen > 0n)) {
            return cons(tb, c0);
          } else {
            return c0;
          }
        })()
    );
    const endOff = al_wrap((objOff + tlen));
    const vlist = (al_truthy(isA64) ? (al_truthy(objVlists) ? (objVlists.get(idx) ?? null) : null) : null);
    if (al_truthy(vlist)) {
      const [toffV, c2] = xalEmitA64Veneers(vlist, endOff, c1);
      return xalEmitTextsPatched(tail(iobjs), toffsMap, toffV, pmap, isA64, objVlists, c2);
    } else {
      return xalEmitTextsPatched(tail(iobjs), toffsMap, endOff, pmap, isA64, objVlists, c1);
    }
  }
}

/** Emit x86-64 relative CALL instructions for each unit init routine followed by leave/ret in xa_init_program. */
/** @param {XalStrlist} initSyms @param {bigint} curOff @param {XalIntmap} symVa @param {XalStrlist} chunks */
function xalEmitInitCalls(initSyms, curOff, symVa, chunks) {
  if ((initSyms === null)) {
    return [al_wrap((curOff + 2n)), cons(xalBytesOf([201n, 195n]), chunks), null];
  } else {
    const isym = head(initSyms);
    const tva = (symVa.get(isym) ?? null);
    const rel = al_wrap((tva - al_wrap((4194304n + al_wrap((curOff + 5n))))));
    if (((rel < -2147483648n) || (rel > 2147483647n))) {
      return [0n, null, ("xa_init_program TEXT_REL32 overflow for " + isym)];
    } else {
      return xalEmitInitCalls(tail(initSyms), al_wrap((curOff + 5n)), symVa, cons(bytesU32(rel), cons(bytesByte(232n), chunks)));
    }
  }
}

/** Emit AArch64 BL calls (via veneers when out of range) for each unit init routine plus epilogue in xa_init_program. */
/** @param {XalStrlist} initSyms @param {bigint} curOff @param {XalIntmap} symVa @param {bigint} veneerThresh @param {XalStrlist} chunks */
function xalEmitInitCallsA64(initSyms, curOff, symVa, veneerMap, veneerThresh, chunks) {
  if ((initSyms === null)) {
    const c1 = cons(bytesU32(3596551104n), cons(bytesU32(2831252477n), cons(bytesU32(2432697279n), chunks)));
    return [al_wrap((curOff + 12n)), c1, null];
  } else {
    const isym = head(initSyms);
    const tva = (symVa.get(isym) ?? null);
    const pc = al_wrap((4194304n + curOff));
    const rawD = al_wrap((tva - pc));
    const absD = ((rawD < 0n) ? al_wrap((0n - rawD)) : rawD);
    const useV = al_bool((absD >= veneerThresh));
    const effTva = (al_truthy(useV) ? (al_truthy(veneerMap) ? (veneerMap.get(tva) ?? null) : null) : tva);
    if ((effTva === null)) {
      return [0n, null, ("xa_init_program AArch64 veneer missing for " + isym)];
    } else {
      const delta = al_wrap((effTva - pc));
      if (((!((delta & 3n) === 0n)) || (delta < -134217728n) || (delta > 134217724n))) {
        return [0n, null, ("xa_init_program AArch64 CALL26 overflow for " + isym)];
      } else {
        const word = (2483027968n | ((delta >> 2n) & 67108863n));
        return xalEmitInitCallsA64(tail(initSyms), al_wrap((curOff + 4n)), symVa, veneerMap, veneerThresh, cons(bytesU32(word), chunks));
      }
    }
  }
}

/** Emit 16-byte AArch64 x16 absolute-branch veneer trampolines (movz/movk/movk/br x16) for each target VA. */
/** @param {XalIntlist} tvas @param {bigint} curOff @param {XalStrlist} chunks */
function xalEmitA64Veneers(tvas, curOff, chunks) {
  if ((tvas === null)) {
    return [curOff, chunks];
  } else {
    const tva = head(tvas);
    const w0 = (3531603984n | al_wrap(((tva & 65535n) << 5n)));
    const w1 = (4070572048n | al_wrap((((tva >> 16n) & 65535n) << 5n)));
    const w2 = (4072669200n | al_wrap((((tva >> 32n) & 65535n) << 5n)));
    const w3 = 3592356352n;
    const c1 = cons(bytesU32(w3), cons(bytesU32(w2), cons(bytesU32(w1), cons(bytesU32(w0), chunks))));
    return xalEmitA64Veneers(tail(tvas), al_wrap((curOff + 16n)), c1);
  }
}

/** Assemble 8-byte-aligned patched .cdata sections into the ELF data segment chunk list. */
/** @param {readonly XalIdxobjpair[]} iobjs @param {bigint} curDlen @param {ReadonlyMap<bigint, unknown>} pmap @param {XalStrlist} chunks */
function xalEmitCdatasPatched(iobjs, curDlen, pmap, chunks) {
  if ((iobjs === null)) {
    return [curDlen, chunks];
  } else {
    const pair = head(iobjs);
    const idx = head(pair);
    const obj = tail(pair);
    const basek = al_wrap((idx << 3n));
    const cOnly = (pmap.get(al_wrap((basek + 5n))) ?? null);
    const pr = (al_truthy(cOnly) ? null : (pmap.get(basek) ?? null));
    const cb = (al_truthy(cOnly) ? cOnly : (al_truthy(pr) ? tail(pr) : al_at(obj, 6n)));
    const clen = al_len(cb);
    const cdefs = al_at(obj, 10n);
    const crels = al_at(obj, 12n);
    const xdefs = al_at(obj, 15n);
    if (((clen === 0n) && (al_len(cdefs) === 0n) && (al_len(xdefs) === 0n) && (al_len(crels) === 0n))) {
      return xalEmitCdatasPatched(tail(iobjs), curDlen, pmap, chunks);
    } else {
      const pad = xalAlignPad(curDlen, 8n);
      const c0 = ((pad > 0n) ? cons(xalZeros(pad), chunks) : chunks);
      const c1 = ((clen > 0n) ? cons(cb, c0) : c0);
      return xalEmitCdatasPatched(tail(iobjs), al_wrap((curDlen + al_wrap((pad + clen)))), pmap, c1);
    }
  }
}

/** Assemble 8-byte-aligned .gdata or .mdata sections into the ELF data segment chunk list. */
/** @param {readonly XalIdxobjpair[]} iobjs @param {bigint} byteSlot @param {bigint} defSlot @param {bigint} curDlen @param {XalStrlist} chunks */
function xalEmitGmdatas(iobjs, byteSlot, defSlot, curDlen, chunks) {
  if ((iobjs === null)) {
    return [curDlen, chunks];
  } else {
    const obj = tail(head(iobjs));
    const b = al_at(obj, byteSlot);
    const blen = al_len(b);
    const defs = al_at(obj, defSlot);
    if (((blen === 0n) && (al_len(defs) === 0n))) {
      return xalEmitGmdatas(tail(iobjs), byteSlot, defSlot, curDlen, chunks);
    } else {
      const pad = xalAlignPad(curDlen, 8n);
      const c0 = ((pad > 0n) ? cons(xalZeros(pad), chunks) : chunks);
      const c1 = ((blen > 0n) ? cons(b, c0) : c0);
      return xalEmitGmdatas(tail(iobjs), byteSlot, defSlot, al_wrap((curDlen + al_wrap((pad + blen)))), c1);
    }
  }
}

/** Sum total packed 8-byte relocation entries across all objects for link statistics. */
/** @param {XalVeclist} objs @param {bigint} slot @param {bigint} acc @returns {bigint} */
function xalCountRelsLoop(objs, slot, acc) {
  if ((objs === null)) {
    return acc;
  } else {
    return xalCountRelsLoop(tail(objs), slot, al_wrap((acc + (al_len(al_at(head(objs), slot)) >> 3n))));
  }
}

/** Unpack one object's UNIQ_EXPORT or CAP_EXPORT binary table into a global fn -> (owner-idx . mask) map. */
/** @param {string} bin @param {bigint} pos @param {bigint} n @param {bigint} oi @param {XalUniqownermaskmap} mp @returns {XalUniqownermaskmap} */
function xalCollectAllUexpBin(bin, pos, n, oi, mp) {
  if ((pos >= n)) {
    return mp;
  } else {
    const [nm, p1] = xalReadStrAt(bin, pos);
    const um = xalReadU64At(bin, p1);
    return xalCollectAllUexpBin(bin, al_wrap((p1 + 8n)), n, oi, mapPut(mp, nm, cons(oi, um)));
  }
}

/** Collect all exported !unique parameter bitmasks across all linked objects. */
/** @param {readonly XalIdxobjpair[]} iobjs @param {XalUniqownermaskmap} mp @returns {XalUniqownermaskmap} */
function xalCollectAllUexp(iobjs, mp) {
  if ((iobjs === null)) {
    return mp;
  } else {
    const pair = head(iobjs);
    const oi = head(pair);
    const ue = al_at(tail(pair), 16n);
    const ulen = al_len(ue);
    return xalCollectAllUexp(tail(iobjs), ((ulen === 0n) ? mp : xalCollectAllUexpBin(ue, 0n, ulen, oi, mp)));
  }
}

/** Return the base name without a trailing '$u' unchecked-entry suffix, or nil if absent. */
/** @param {string} s */
function xalOptStripU(s) {
  const n = al_len(s);
  if (((n >= 3n) && al_truthy(stringEqAt(s, al_wrap((n - 2n)), "$u")))) {
    return al_sub(s, 0n, al_wrap((n - 2n)));
  } else {
    return null;
  }
}

/** Classify a relocation symbol as #(kind raw stripped-or-nil); closures never strip '$u' so '*$u' names cannot evade checks. */
/** @param {string} sym_2 */
function xalParseRelSym(sym_2) {
  const n = al_len(sym_2);
  if (((n >= 5n) && al_truthy(stringEqAt(sym_2, 0n, "xfn:")))) {
    const raw = stringDowncase(al_sub(sym_2, 4n, n));
    return [sym("fn"), raw, xalOptStripU(raw)];
  } else if (((n >= 7n) && al_truthy(stringEqAt(sym_2, 0n, "xa_fn_")))) {
    const raw = stringDowncase(al_sub(sym_2, 6n, n));
    return [sym("fn"), raw, xalOptStripU(raw)];
  } else if (((n >= 6n) && al_truthy(stringEqAt(sym_2, 0n, "xclo:")))) {
    return [sym("clo"), stringDowncase(al_sub(sym_2, 5n, n)), null];
  } else if (((n >= 8n) && al_truthy(stringEqAt(sym_2, 0n, "xa_clo_")))) {
    return [sym("clo"), stringDowncase(al_sub(sym_2, 7n, n)), null];
  } else {
    return null;
  }
}

/** Verify one candidate function name against global UNIQ_EXPORT masks and the caller's UNIQ_CHECKED set. */
/** @param {string} kind @param {string} fn @param {bigint} oi @param {XalIntmap} objUchk @param {XalOwnermaskmap} allUexp @param {XalIntmap} ownUexp */
function xalCheckOneUniq(kind, fn, oi, objUchk, allUexp, ownUexp) {
  const exp = (allUexp.get(fn) ?? null);
  if ((exp === null)) {
    return null;
  } else if (((stringFind(fn, "__xat_", 0n) >= 0n) && ownUexp.has(fn) && (!(al_eq(kind, sym("clo")))))) {
    return null;
  } else if (al_eq(kind, sym("clo"))) {
    return ("Link error: !unique function " + fn + " cannot escape as closure across .xao2");
  } else if ((!(head(exp) === oi))) {
    const want = tail(exp);
    const got = (objUchk.get(fn) ?? null);
    if ((al_truthy(got) && (got === want))) {
      return null;
    } else {
      return ("Link error: cross-unit !unique contract mismatch for " + fn);
    }
  } else {
    return null;
  }
}

/** Enforce that no !unique function escapes as a cross-unit closure and that every cross-unit caller matches UNIQ_EXPORT. */
/** @param {string} rbin @param {bigint} pos @param {bigint} n @param {bigint} oi @param {XalIntmap} objUchk @param {XalOwnermaskmap} allUexp @param {XalIntmap} ownUexp */
function xalCheckObjUniqRels(rbin, pos, n, oi, objUchk, allUexp, ownUexp) {
  if ((pos >= n)) {
    return null;
  } else {
    const [sym_2, npos] = xalReadStrAt(rbin, pos);
    const parsed = xalParseRelSym(sym_2);
    if ((parsed === null)) {
      return xalCheckObjUniqRels(rbin, npos, n, oi, objUchk, allUexp, ownUexp);
    } else {
      const kind = al_at(parsed, 0n);
      const raw = al_at(parsed, 1n);
      const alt = al_at(parsed, 2n);
      const e1 = xalCheckOneUniq(kind, raw, oi, objUchk, allUexp, ownUexp);
      if (al_truthy(e1)) {
        return e1;
      } else {
        const e2 = (al_truthy(alt) ? xalCheckOneUniq(kind, alt, oi, objUchk, allUexp, ownUexp) : null);
        if (al_truthy(e2)) {
          return e2;
        } else {
          return xalCheckObjUniqRels(rbin, npos, n, oi, objUchk, allUexp, ownUexp);
        }
      }
    }
  }
}

/**
 * Full XIF1 `abi-entry` link check (worker alias owners and the shape of every relocation against one), owned by the
 * W13-C shard xa-xao-abi-entry-verify-links; returns the first diagnostic or nil.
 */
/** @param {readonly XalIdxobjpair[]} iobjs @param {boolean} isA64 */
function xalVerifyAbiRels(iobjs, isA64) {
  return xaXaoAbiEntryVerifyLinks(iobjs, isA64);
}

/** Verify !unique contract consistency for every object's external relocations. */
/** @param {readonly XalIdxobjpair[]} iobjs @param {XalOwnermaskmap} allUexp */
function xalVerifyUniqLinksLoop(iobjs, allUexp) {
  if ((iobjs === null)) {
    return null;
  } else {
    const pair = head(iobjs);
    const oi = head(pair);
    const obj = tail(pair);
    const rbin = al_at(obj, 13n);
    const rlen = al_len(rbin);
    if ((rlen === 0n)) {
      return xalVerifyUniqLinksLoop(tail(iobjs), allUexp);
    } else {
      const objUchk = xalUnpackU64Map(al_at(obj, 17n));
      const err = xalCheckObjUniqRels(rbin, 0n, rlen, oi, objUchk, allUexp, xalUnpackU64Map(al_at(obj, 16n)));
      if (al_truthy(err)) {
        return err;
      } else {
        return xalVerifyUniqLinksLoop(tail(iobjs), allUexp);
      }
    }
  }
}

/** Run cross-unit !unique contract and non-escaping closure verification across all linked XaoObjects. */
/** @param {readonly XalIdxobjpair[]} iobjs */
function xalVerifyUniqLinks(iobjs) {
  {
    // with-arena
    const allUexp = xalCollectAllUexp(iobjs, new Map());
    if ((al_len(allUexp) === 0n)) {
      return null;
    } else {
      return xalVerifyUniqLinksLoop(iobjs, allUexp);
    }
  }
}

/** Aggregate all CAP_EXPORT masks plus global EFF_ESCAPE and PURE_IND_CALL flags across all linked objects. */
/** @param {readonly XalIdxobjpair[]} iobjs @param {XalUniqownermaskmap} allCexp @param {boolean} anyEe @param {boolean} anyPic @returns {readonly unknown[]} */
function xalCollectCapInfo(iobjs, allCexp, anyEe, anyPic) {
  if ((iobjs === null)) {
    return [allCexp, anyEe, anyPic];
  } else {
    const pair = head(iobjs);
    const oi = head(pair);
    const obj = tail(pair);
    const ce = al_at(obj, 18n);
    const clen = al_len(ce);
    const nce = ((clen === 0n) ? allCexp : xalCollectAllUexpBin(ce, 0n, clen, oi, allCexp));
    const nee = (al_truthy(anyEe) ? anyEe : al_at(obj, 20n));
    const npic = (al_truthy(anyPic) ? anyPic : al_at(obj, 21n));
    return xalCollectCapInfo(tail(iobjs), nce, nee, npic);
  }
}

/**
 * Verify one external call or closure reference against the global CAP_EXPORT masks. A cross-unit reference must
 * carry the target's exact mask in CAP_CHECKED (the unit was compiled against it, so the effect was charged), and a
 * CAP_CHECKED word built from undefined bits fails closed before any ownership test. Whether a closure escapes is
 * the compiler's per-unit decision, exported as EFF_ESCAPE for the global EFF_ESCAPE/PURE_IND_CALL rule: a closure
 * passed to a typed-effect `(fn ... eff)` parameter or used as a `spawn` target is charged to its caller like a
 * direct call (the callee flags any escape of it), so it needs neither EFF_ESCAPE nor !dyn, exactly as in a
 * whole-program build. An effectful closure taken without a CAP_CHECKED entry or EFF_ESCAPE flag is an unaccounted
 * escape and fails closed.
 */
/** @param {string} kind @param {string} fn @param {bigint} oi @param {boolean} objEe @param {XalIntmap} objCchk @param {XalOwnermaskmap} allCexp @param {XalIntmap} ownCexp */
function xalCheckOneCap(kind, fn, oi, objEe, objCchk, allCexp, ownCexp) {
  const exp = (allCexp.get(fn) ?? null);
  const raw = (objCchk.get(fn) ?? null);
  if (((!(raw === null)) && (!al_truthy(xalCchkMaskValidP(raw))))) {
    return ("Link error: invalid CAP_CHECKED mask for " + fn);
  } else if (((exp === null) || (head(exp) === oi))) {
    return null;
  } else if (((stringFind(fn, "__xat_", 0n) >= 0n) && ownCexp.has(fn))) {
    return null;
  } else {
    const cmask = tail(exp);
    const got = ((raw === null) ? null : (raw & 65535n));
    if (al_equal(got, cmask)) {
      return null;
    } else if ((al_eq(kind, sym("clo")) && (got === null) && (!al_truthy(objEe)) && (cmask > 0n))) {
      return ("Link error: effectful function " + fn + " cannot escape as closure across .xao2 without !dyn");
    } else {
      return ("Link error: cross-unit capability mismatch for " + fn);
    }
  }
}

/** Verify cross-unit capability masks and reject effectful closure escapes without !dyn. */
/** @param {string} rbin @param {bigint} pos @param {bigint} n @param {bigint} oi @param {boolean} objEe @param {XalIntmap} objCchk @param {XalOwnermaskmap} allCexp @param {XalIntmap} ownCexp */
function xalCheckObjCapRels(rbin, pos, n, oi, objEe, objCchk, allCexp, ownCexp) {
  if ((pos >= n)) {
    return null;
  } else {
    const [sym_2, npos] = xalReadStrAt(rbin, pos);
    const parsed = xalParseRelSym(sym_2);
    if ((parsed === null)) {
      return xalCheckObjCapRels(rbin, npos, n, oi, objEe, objCchk, allCexp, ownCexp);
    } else {
      const kind = al_at(parsed, 0n);
      const raw = al_at(parsed, 1n);
      const alt = al_at(parsed, 2n);
      const e1 = xalCheckOneCap(kind, raw, oi, objEe, objCchk, allCexp, ownCexp);
      if (al_truthy(e1)) {
        return e1;
      } else {
        const e2 = (al_truthy(alt) ? xalCheckOneCap(kind, alt, oi, objEe, objCchk, allCexp, ownCexp) : null);
        if (al_truthy(e2)) {
          return e2;
        } else {
          return xalCheckObjCapRels(rbin, npos, n, oi, objEe, objCchk, allCexp, ownCexp);
        }
      }
    }
  }
}

/** Verify capability contract consistency for every object's external relocations. */
/** @param {readonly XalIdxobjpair[]} iobjs @param {XalOwnermaskmap} allCexp */
function xalVerifyCapLinksLoop(iobjs, allCexp) {
  if ((iobjs === null)) {
    return null;
  } else {
    const pair = head(iobjs);
    const oi = head(pair);
    const obj = tail(pair);
    const rbin = al_at(obj, 13n);
    const rlen = al_len(rbin);
    if ((rlen === 0n)) {
      return xalVerifyCapLinksLoop(tail(iobjs), allCexp);
    } else {
      const objEe = al_at(obj, 20n);
      const objCchk = xalUnpackU64Map(al_at(obj, 19n));
      const err = xalCheckObjCapRels(rbin, 0n, rlen, oi, objEe, objCchk, allCexp, xalUnpackU64Map(al_at(obj, 18n)));
      if (al_truthy(err)) {
        return err;
      } else {
        return xalVerifyCapLinksLoop(tail(iobjs), allCexp);
      }
    }
  }
}

/** Enforce cross-unit static capability safety, rejecting pure dynamic closure calls combined with escaping effectful closures. */
/** @param {readonly XalIdxobjpair[]} iobjs */
function xalVerifyCapLinks(iobjs) {
  {
    // with-arena
    const info = xalCollectCapInfo(iobjs, new Map(), null, null);
    const allCexp = al_at(info, 0n);
    const anyEe = al_at(info, 1n);
    const anyPic = al_at(info, 2n);
    if ((al_truthy(anyEe) && al_truthy(anyPic))) {
      return "Link error: cannot link pure dynamic closure call with escaping effectful closure";
    } else if ((al_len(allCexp) === 0n)) {
      return null;
    } else {
      return xalVerifyCapLinksLoop(iobjs, allCexp);
    }
  }
}

/**
 * Main Linker Entry: returns (values stats-vec err-or-nil)
 * stats-vec: #(out-elf elf-bytes code-bytes data-bytes bss-bytes symbols exports rel32 rel64)
 * Link XaoObjects into an ELF64 executable using explicit veneer threshold and optional preflight output staging info.
 */
/** @param {XalVeclist} objs @param {string} outElf @param {bigint} bssSize @param {bigint} workers @param {bigint} veneerThresh @caps (!fs !exec !actors !try) */
function xalLinkXaoObjectsWithThreshStaged(objs, outElf, bssSize, workers, veneerThresh, stageInfo) {
  if ((objs === null)) {
    return [null, "Cannot link empty object list"];
  } else if (((bssSize < 0n) || (bssSize > 268435456n))) {
    return [null, "Invalid bss-size (must be 0..268435456)"];
  } else if (((workers < 0n) || (workers > 64n))) {
    return [null, "Invalid workers (must be 0..64)"];
  } else {
    return xalLetChain(
      null,
      (bindOk(isA64(archErr), xalDetectArch(objs)))(
        iobjs(xalIdxList(objs, 0n, null)),
        failIf(
          al_or(
            xalCheckDupSyms(iobjs),
            () => al_or(
              xalVerifyUniqLinks(iobjs),
              () => al_or(
                xalVerifyAbiRels(iobjs, isA64),
                () => al_or(xalVerifyBorrowLinks(iobjs), () => xalVerifyCapLinks(iobjs))
              )
            )
          )
        ),
        tlay(xalP1LayoutText(iobjs, isA64, veneerThresh)),
        failIf(al_at(tlay, 12n)),
        toffsMap(al_at(tlay, 0n)),
        initSyms(al_at(tlay, 1n)),
        initOff(al_at(tlay, 2n)),
        symVa1(al_at(tlay, 4n)),
        rtIobjs(al_at(tlay, 5n)),
        nonrtIobjs(al_at(tlay, 6n)),
        objVmaps(al_at(tlay, 7n)),
        objVlists(al_at(tlay, 8n)),
        initVmap(al_at(tlay, 9n)),
        initVlist(al_at(tlay, 10n)),
        codeend(al_at(tlay, 11n)),
        dataoff((al_truthy(isA64) ? (al_wrap((codeend + 65535n)) & -65536n) : xalPageAlign4096(codeend))),
        datavaddr(al_wrap((4194304n + dataoff))),
        a64Cfg((al_truthy(isA64) ? [objVmaps, veneerThresh] : null)),
        bindOk(d1(symVa2, cvaMap1, err2), xalP1Cdata(rtIobjs, 0n, datavaddr, symVa1, new Map())),
        d1a(al_wrap((d1 + xalAlignPad(d1, 8n)))),
        constStartVa(al_wrap((datavaddr + d1a))),
        sv2b(mapPut(mapPut(symVa2, "xa_user_globals_start", constStartVa), "xa_const_globals_start", constStartVa)),
        bindOk(
          d2(symVa3, gvaMap, err3),
          xalP1GmdataStart(iobjs, [4n, 8n, "GDATA_DEF"], d1a, datavaddr, sv2b)
        ),
        d2a(al_wrap((d2 + xalAlignPad(d2, 8n)))),
        constEndVa(al_wrap((datavaddr + d2a))),
        sv3b(mapPut(mapPut(symVa3, "xa_const_globals_end", constEndVa), "xa_mut_globals_start", constEndVa)),
        bindOk(
          d3(symVa4, mvaMap, err4),
          xalP1GmdataStart(iobjs, [5n, 9n, "MDATA_DEF"], d2a, datavaddr, sv3b)
        ),
        d3a(al_wrap((d3 + xalAlignPad(d3, 8n)))),
        mutEndVa(al_wrap((datavaddr + d3a))),
        sv4b(mapPut(mapPut(symVa4, "xa_mut_globals_end", mutEndVa), "xa_user_globals_end", mutEndVa)),
        bindOk(d4(symVa5, cvaMap, err5), xalP1Cdata(nonrtIobjs, d3a, datavaddr, sv4b, cvaMap1)),
        (() => {
          const [nBtbl, hasBtExt, fastBtBytes] = xalCollectBtblFast(iobjs, cvaMap, toffsMap, isA64, objVlists);
          return null;
        })(),
        hasBtbl(al_bool((nBtbl > 0n))),
        (() => {
          const [nExps, dups, hasExt, fastExpBytes] = xalCollectExpsFast(iobjs, cvaMap, hasBtbl);
          return null;
        })(),
        d4a(al_wrap((d4 + xalAlignPad(d4, 8n)))),
        sv5b(mapPut(symVa5, "xa_exports_table", al_wrap((datavaddr + d4a)))),
        expTblBytes(al_wrap((al_wrap((al_wrap((nExps + 1n)) * 24n)) + (al_truthy(hasBtbl) ? al_wrap((al_wrap((nBtbl + 1n)) * 24n)) : 0n)))),
        d5(al_wrap((d4a + expTblBytes))),
        d5a(al_wrap((d5 + xalAlignPad(d5, 8n)))),
        needProf(al_bool((!(al_truthy((sv5b.get("xa_prof_table") ?? null)))))),
        sv5c((al_truthy(needProf) ? mapPut(sv5b, "xa_prof_table", al_wrap((datavaddr + d5a))) : sv5b)),
        datasz((al_truthy(needProf) ? al_wrap((d5a + 8n)) : d5a)),
        bsspad(xalAlignPad(datasz, 8n)),
        symVa0(mapPut(sv5c, "xa_bss_base", al_wrap((datavaddr + al_wrap((datasz + bsspad)))))),
        dmemsz(al_wrap((datasz + al_wrap((bsspad + bssSize))))),
        startVa((symVa0.get("_start") ?? null)),
        failWhen(al_bool((startVa === null)), "Missing entry symbol '_start'"),
        (() => {
          const [vasMap0, mm1, mr1, missIobjs] = xalResolveAllObjs(iobjs, symVa0);
          return null;
        })(),
        (() => {
          const [mm1e0, mr1e0] = (al_truthy(hasExt) ? xalCollectExtExpAll(iobjs, cvaMap, symVa0, mm1, mr1) : [mm1, mr1]);
          return null;
        })(),
        (() => {
          const [mm1e, mr1e] = (
          al_truthy(hasBtExt)
            ? xalCollectExtBtblAll(iobjs, cvaMap, symVa0, mm1e0, mr1e0)
            : [mm1e0, mr1e0]
        );
          return null;
        })(),
        needLazy(((!(mr1e === null)) ? xalHasXcloSym(mr1e) : null)),
        symVa((al_truthy(needLazy) ? xalResolveLazyXclo(iobjs, cvaMap, mm1e, symVa0) : symVa0)),
        (() => {
          const [vasMap, mm2, mr2] = (
          al_truthy(needLazy)
            ? xalReresolveMissedObjs(missIobjs, symVa, vasMap0, new Map(), null)
            : [vasMap0, mm1, mr1]
        );
          return null;
        })(),
        (() => {
          const [mm3, mr3] = xalCheckSymList(initSyms, symVa, mm2, mr2);
          return null;
        })(),
        (() => {
          const [pubExpBytes, mm4a, mr4a] = (
          al_truthy(fastExpBytes)
            ? [fastExpBytes, mm3, mr3]
            : xalBuildExpsSlow(iobjs, [cvaMap, dups, hasBtbl], symVa, mm3, mr3)
        );
          return null;
        })(),
        (() => {
          const [btBytes, _mm4, mr4] = ((!al_truthy(hasBtbl)) ? ["", mm4a, mr4a] : (al_truthy(fastBtBytes) ? [fastBtBytes, mm4a, mr4a] : xalBuildBtblSlow(iobjs, [cvaMap, toffsMap, isA64, objVlists], symVa, mm4a, mr4a)));
          return null;
        })(),
        failWhen(mr4, xalFormatMissing(reverse(mr4))),
        elfTables(cons(pubExpBytes, btBytes)),
        pjobs(xalBuildPatchJobs(iobjs, toffsMap, gvaMap, mvaMap, cvaMap, vasMap, workers, a64Cfg, null)),
        bindOk(pmap(perr), xalRunPatchJobs(pjobs, workers))
      ),
      xalLinkEmitElf64([
        startVa,
        codeend,
        dataoff,
        datavaddr,
        datasz,
        dmemsz,
        iobjs,
        toffsMap,
        pmap,
        initOff,
        initSyms,
        symVa,
        rtIobjs,
        nonrtIobjs,
        elfTables,
        nExps,
        needProf,
        objs,
        bssSize,
        outElf,
        isA64,
        objVlists,
        initVmap,
        initVlist,
        veneerThresh,
        stageInfo
      ])
    );
  }
}

/** Link XaoObjects into an ELF64 executable (verify arch/!unique/caps, Pass 1 layout, lazy xclo, Pass 2 parallel patch, emit). */
/** @caps (!fs !exec !actors !try) */
function xalLinkXaoObjectsWithThresh(objs, outElf, bssSize, workers, veneerThresh) {
  return xalLinkXaoObjectsWithThreshStaged(objs, outElf, bssSize, workers, veneerThresh, null);
}

/** Link XaoObjects into an ELF64 executable using the default 128 MiB AArch64 veneer threshold and optional preflight staging. */
/** @caps (!fs !exec !actors !try) */
function xalLinkXaoObjectsStaged(objs, outElf, bssSize, workers, stageInfo) {
  return xalLinkXaoObjectsWithThreshStaged(objs, outElf, bssSize, workers, 134217728n, stageInfo);
}

/** Link XaoObjects into an ELF64 executable using the default 128 MiB AArch64 veneer threshold. */
/** @param {XalVeclist} objs @param {string} outElf @param {bigint} bssSize @param {bigint} workers @caps (!fs !exec !actors !try) */
function xalLinkXaoObjects(objs, outElf, bssSize, workers) {
  return xalLinkXaoObjectsWithThreshStaged(objs, outElf, bssSize, workers, 134217728n, null);
}

/** Concatenate ELF64 headers, patched .text, synthesized xa_init_program, .data segments, and atomically publish the binary. */
/** @param {readonly unknown[]} st @caps (!fs !exec !try) */
function xalLinkEmitElf64(st) {
  return xalLetChain(
    null,
    (startVa(al_at(st, 0n)))(
      codeend(al_at(st, 1n)),
      dataoff(al_at(st, 2n)),
      datavaddr(al_at(st, 3n)),
      datasz(al_at(st, 4n)),
      dmemsz(al_at(st, 5n)),
      iobjs(al_at(st, 6n)),
      toffsMap(al_at(st, 7n)),
      pmap(al_at(st, 8n)),
      initOff(al_at(st, 9n)),
      initSyms(al_at(st, 10n)),
      symVa(al_at(st, 11n)),
      rtIobjs(al_at(st, 12n)),
      nonrtIobjs(al_at(st, 13n)),
      tables(al_at(st, 14n)),
      nExps(al_at(st, 15n)),
      needProf(al_at(st, 16n)),
      objs(al_at(st, 17n)),
      bssSize(al_at(st, 18n)),
      outElf(al_at(st, 19n)),
      isA64(al_at(st, 20n)),
      objVlists(al_at(st, 21n)),
      initVmap(al_at(st, 22n)),
      initVlist(al_at(st, 23n)),
      veneerThresh(al_at(st, 24n)),
      stageInfo(((al_len(st) > 25n) ? al_at(st, 25n) : null)),
      palign((al_truthy(isA64) ? 65536n : 4096n)),
      ehdr(xalPackEhdrArch(startVa, isA64)),
      pht(xalPackPhdrAlign(5n, 0n, 4194304n, codeend, codeend, palign)),
      phd(xalPackPhdrAlign(6n, dataoff, datavaddr, datasz, dmemsz, palign)),
      ch0([phd, pht, ehdr]),
      (() => {
        const [toff1, ch1] = xalEmitTextsPatched(iobjs, toffsMap, 176n, pmap, isA64, objVlists, ch0);
        return null;
      })(),
      ipad(al_wrap((initOff - toff1))),
      ch2(((ipad > 0n) ? cons((al_truthy(isA64) ? xalA64Nops(ipad) : xalNops(ipad)), ch1) : ch1)),
      ch3(
        (
          al_truthy(isA64)
            ? cons(
              bytesU32(2835382271n),
              cons(bytesU32(3506455551n), cons(bytesU32(2432697341n), cons(bytesU32(2847898621n), ch2)))
            )
            : cons(xalBytesOf([85n, 72n, 137n, 229n, 106n, 0n, 106n, 0n]), ch2)
        )
      ),
      bindOk(
        toff2a(ch4a, errI),
        (
          al_truthy(isA64)
            ? xalEmitInitCallsA64(initSyms, al_wrap((initOff + 16n)), symVa, initVmap, veneerThresh, ch3)
            : xalEmitInitCalls(initSyms, al_wrap((initOff + 8n)), symVa, ch3)
        )
      ),
      (() => {
        const [toff2, ch4] = (
        (al_truthy(isA64) && al_truthy(initVlist))
          ? xalEmitA64Veneers(initVlist, toff2a, ch4a)
          : [toff2a, ch4a]
      );
        return null;
      })(),
      ppad(al_wrap((dataoff - toff2))),
      ch5(((ppad > 0n) ? cons(xalZeros(ppad), ch4) : ch4)),
      (() => {
        const [dl1, ch6] = xalEmitCdatasPatched(rtIobjs, 0n, pmap, ch5);
        return null;
      })(),
      gp0(xalAlignPad(dl1, 8n)),
      ch6a(((gp0 > 0n) ? cons(xalZeros(gp0), ch6) : ch6)),
      (() => {
        const [dl2, ch7] = xalEmitGmdatas(iobjs, 4n, 8n, al_wrap((dl1 + gp0)), ch6a);
        return null;
      })(),
      mp0(xalAlignPad(dl2, 8n)),
      ch7a(((mp0 > 0n) ? cons(xalZeros(mp0), ch7) : ch7)),
      (() => {
        const [dl3, ch8] = xalEmitGmdatas(iobjs, 5n, 9n, al_wrap((dl2 + mp0)), ch7a);
        return null;
      })(),
      np0(xalAlignPad(dl3, 8n)),
      ch8a(((np0 > 0n) ? cons(xalZeros(np0), ch8) : ch8)),
      (() => {
        const [dl4, ch9] = xalEmitCdatasPatched(nonrtIobjs, al_wrap((dl3 + np0)), pmap, ch8a);
        return null;
      })(),
      ep0(xalAlignPad(dl4, 8n)),
      ch9a(((ep0 > 0n) ? cons(xalZeros(ep0), ch9) : ch9)),
      ch10(cons(tail(tables), cons(head(tables), ch9a))),
      dl5(al_wrap((dl4 + al_wrap((ep0 + al_wrap((al_len(head(tables)) + al_len(tail(tables))))))))),
      pp1(xalAlignPad(dl5, 8n)),
      ch10a(((pp1 > 0n) ? cons(xalZeros(pp1), ch10) : ch10)),
      ch11((al_truthy(needProf) ? cons(bytesU64(0n), ch10a) : ch10a)),
      elfBytes(bytesConcat(reverse(ch11))),
      nRel32(al_wrap((xalCountRelsLoop(objs, 11n, 0n) + xalListLen(initSyms)))),
      nRel64(al_wrap((xalCountRelsLoop(objs, 12n, 0n) + al_wrap((nExps * 2n)))))
    ),
    ((!(al_len(elfBytes) === al_wrap((dataoff + datasz)))) ? [null, "Internal ELF64 size mismatch"] : (al_truthy(xalPublishElfWithStage(elfBytes, outElf, stageInfo)) ? [[
      outElf,
      al_len(elfBytes),
      al_wrap((codeend - 176n)),
      datasz,
      bssSize,
      al_len(symVa),
      nExps,
      nRel32,
      nRel64
    ], null] : [null, ("Failed to write ELF64 atomically to " + outElf)]))
  );
}

/** Read a little-endian unsigned 16-bit integer from `bs` at byte offset `off`. */
// local
/** @param {string} bs @param {bigint} off @returns {bigint} */
function xalElfU16le(bs, off) {
  return (al_at(bs, off) | al_wrap((al_at(bs, al_wrap((off + 1n))) << 8n)));
}

/**
 * Read a little-endian unsigned 64-bit integer from `bs` at byte offset `off`, returning -1 when >= 2^60
 * so hostile high-bit ELF64 offsets/sizes fail closed instead of wrapping in 61-bit fixnum arithmetic.
 */
// local
/** @param {string} bs @param {bigint} off @returns {bigint} */
function xalElfU64le(bs, off) {
  const hi = xalU32Le(bs, al_wrap((off + 4n)));
  if ((hi >= 268435456n)) {
    return -1n;
  } else {
    return (xalU32Le(bs, off) | al_wrap((hi << 32n)));
  }
}

/** True when the NUL-terminated `.shstrtab` entry at `pos` (bounded by `lim`) equals `".bss"`. */
// local
/** @param {string} bs @param {bigint} pos @param {bigint} lim @returns {boolean} */
function xalElfShstrEqBssP(bs, pos, lim) {
  return (
    al_bool((pos >= 0n)) &&
    (
      al_bool((al_wrap((pos + 5n)) <= lim)) &&
      (
        al_bool((al_at(bs, pos) === 46n)) &&
        (
          al_bool((al_at(bs, al_wrap((pos + 1n))) === 98n)) &&
          (
            al_bool((al_at(bs, al_wrap((pos + 2n))) === 115n)) &&
            (
              al_bool((al_at(bs, al_wrap((pos + 3n))) === 115n)) &&
              al_bool((al_at(bs, al_wrap((pos + 4n))) === 0n))
            )
          )
        )
      )
    )
  );
}

/** Scan section headers `i..shnum-1` for the `SHT_NOBITS` (8) `".bss"` section, returning its byte offset or -1. */
// local
/** @param {string} bs @param {bigint} shoff @param {bigint} i @param {bigint} shnum @param {bigint} strOff @param {bigint} strEnd @returns {bigint} */
function xalElfFindBssShdrLoop(bs, shoff, i, shnum, strOff, strEnd) {
  if ((i >= shnum)) {
    return -1n;
  } else {
    const hdr = al_wrap((shoff + al_wrap((i * 64n))));
    const shName = xalU32Le(bs, hdr);
    const shType = xalU32Le(bs, al_wrap((hdr + 4n)));
    if (((shType === 8n) && al_truthy(xalElfShstrEqBssP(bs, al_wrap((strOff + shName)), strEnd)))) {
      return hdr;
    } else {
      return xalElfFindBssShdrLoop(bs, shoff, al_wrap((i + 1n)), shnum, strOff, strEnd);
    }
  }
}

/** Locate the `.bss` `Elf64_Shdr` byte offset via `e_shoff` and `e_shstrndx`, returning -1 if absent or invalid. */
// local
/** @param {string} bs @returns {bigint} */
function xalElfFindBssShdr(bs) {
  const n = al_len(bs);
  if ((n < 176n)) {
    return -1n;
  } else {
    const shoff = xalElfU64le(bs, 40n);
    const shent = xalElfU16le(bs, 58n);
    const shnum = xalElfU16le(bs, 60n);
    const shstr = xalElfU16le(bs, 62n);
    const tblSz = al_wrap((shnum * 64n));
    if (((!(shent === 64n)) ||
      (shnum <= 0n) ||
      (shstr >= shnum) ||
      (shoff < 176n) ||
      (shoff > al_wrap((n - tblSz))))) {
      return -1n;
    } else {
      const shstrHdr = al_wrap((shoff + al_wrap((shstr * 64n))));
      const strType = xalU32Le(bs, al_wrap((shstrHdr + 4n)));
      const strOff = xalElfU64le(bs, al_wrap((shstrHdr + 24n)));
      const strSz = xalElfU64le(bs, al_wrap((shstrHdr + 32n)));
      if (((!(strType === 3n)) ||
        (strOff < 0n) ||
        (strSz < 0n) ||
        (strOff > n) ||
        (strSz > al_wrap((n - strOff))))) {
        return -1n;
      } else {
        return xalElfFindBssShdrLoop(bs, shoff, 0n, shnum, strOff, al_wrap((strOff + strSz)));
      }
    }
  }
}

/** True when `bs` begins with a valid little-endian ELF64 header and RW `PT_LOAD` at offset 120. */
// local
/** @param {string} bs @returns {boolean} */
function xalElf64RwHdrOkP(bs) {
  return (
    al_bool((al_len(bs) >= 176n)) &&
    (
      al_bool((al_at(bs, 0n) === 127n)) &&
      (
        al_bool((al_at(bs, 1n) === 69n)) &&
        (
          al_bool((al_at(bs, 2n) === 76n)) &&
          (
            al_bool((al_at(bs, 3n) === 70n)) &&
            (
              al_bool((al_at(bs, 4n) === 2n)) &&
              (
                al_bool((al_at(bs, 5n) === 1n)) &&
                (al_bool((xalU32Le(bs, 120n) === 1n)) && al_bool((xalU32Le(bs, 124n) === 6n)))
              )
            )
          )
        )
      )
    )
  );
}

/** Expand both RW `PT_LOAD` `p_memsz` and the `.bss` `Elf64_Shdr` `sh_size` by `bss-size - 180224` on `-g` ELF64. */
/** @param {string} bs @param {bigint} bssSize @returns {(string | null)} */
function xalDbgPatchElfBssSize(bs, bssSize) {
  if ((bssSize === 180224n)) {
    return bs;
  } else if (((bssSize < 180224n) || (!al_truthy(xalElf64RwHdrOkP(bs))))) {
    return null;
  } else {
    const bssHdr = xalElfFindBssShdr(bs);
    if (((bssHdr < 176n) || (al_wrap((bssHdr + 64n)) > al_len(bs)))) {
      return null;
    } else {
      const max60 = 1152921504606846975n;
      const pVaddr = xalElfU64le(bs, 136n);
      const pMemsz = xalElfU64le(bs, 160n);
      const shAddr = xalElfU64le(bs, al_wrap((bssHdr + 16n)));
      const shSzOff = al_wrap((bssHdr + 32n));
      const shSz = xalElfU64le(bs, shSzOff);
      const delta = al_wrap((bssSize - 180224n));
      if ((!((pVaddr >= 0n) &&
        (pMemsz >= 0n) &&
        (shAddr >= pVaddr) &&
        (shSz >= 0n) &&
        (shSz <= al_wrap((max60 - shAddr))) &&
        (pMemsz <= al_wrap((max60 - pVaddr))) &&
        (al_wrap((shAddr + shSz)) === al_wrap((pVaddr + pMemsz))) &&
        (delta <= al_wrap((max60 - al_wrap((pVaddr + pMemsz)))))))) {
        return null;
      } else {
        const newMemsz = al_wrap((pMemsz + delta));
        const newShSz = al_wrap((shSz + delta));
        return bytesConcat(
          [
            al_sub(bs, 0n, 160n),
            bytesU64(newMemsz),
            al_sub(bs, 168n, shSzOff),
            bytesU64(newShSz),
            al_sub(bs, al_wrap((shSzOff + 8n)), al_len(bs))
          ]
        );
      }
    }
  }
}

