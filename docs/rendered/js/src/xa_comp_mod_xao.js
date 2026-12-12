// [Alien pure view (js) | 173 fns, 0 structs | 19 effectful]
// effects: sys-exec=1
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
function al_vec_ref(v, i) { // negative i counts from the end; out of range is an error
  const k = i < 0 ? v.length + al_idx(i) : al_idx(i);
  if (k < 0 || k >= v.length) throw new Error("Index out of bounds");
  return (v instanceof Uint8Array || v instanceof Int32Array) ? BigInt(v[k]) : v[k]; // integer-typed arrays hold Numbers: widen to BigInt
}
function al_mod(a, b) { // integer floored modulo: result has the sign of b
  if (typeof a !== "bigint" || typeof b !== "bigint") throw new TypeError("mod expects integer operands");
  if (b === 0n) throw new Error("division by zero");
  const m = a % b;
  return (m !== 0n && (m < 0n) !== (b < 0n)) ? m + b : m;
}
const al_wrap = (x) => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Encode a 5-byte relative `jmp`/`call` in an XAO `.text` stream, emitting a 32-bit relocation when `lbl` is external. */
function xaXaoTextRel5(opc, lbl, pos, rem, tbl, chs, defs, rels) {
  if ((!(al_truthy(xaSbHasP(lbl, tbl))))) {
    return xaXaoTextLoop(rem, (pos + 5n), tbl, cons(xaPk1U32(opc, 0n), chs), defs, cons(cons((pos + 1n), lbl), rels));
  } else {
    return xaXaoTextLoop(rem, (pos + 5n), tbl, xaEncRel5Raw(opc, lbl, pos, tbl, chs), defs, rels);
  }
}

/** Encode a 6-byte conditional `jcc` in an XAO `.text` stream, deferring unresolved external labels to relocations. */
function xaXaoTextJcc(cc, lbl, pos, rem, tbl, chs, defs, rels) {
  if ((!(al_truthy(xaSbHasP(lbl, tbl))))) {
    return xaXaoTextJccExt(cc, lbl, pos, rem, tbl, chs, defs, rels);
  } else {
    return xaXaoTextLoop(rem, (pos + 6n), tbl, xaEncJccRaw(cc, lbl, pos, tbl, chs), defs, rels);
  }
}

/** Emit a placeholder 6-byte `jcc rel32` instruction with an external `TEXT_REL32` relocation entry. */
function xaXaoTextJccExt(cc, lbl, pos, rem, tbl, chs, defs, rels) {
  const ccnum = xaCcCode(cc);
  const opc2 = (128n + ccnum);
  const pk = xaPk2U32(15n, opc2, 0n);
  return xaXaoTextLoop(rem, (pos + 6n), tbl, cons(pk, chs), defs, cons(cons((pos + 2n), lbl), rels));
}

/** Encode a 7-byte RIP-relative `lea`/`mov` in an XAO `.text` stream, emitting a relocation when `lbl` is external. */
function xaXaoTextRipop(opc, r, lbl, pos, rem, tbl, chs, defs, rels) {
  if ((!(al_truthy(xaSbHasP(lbl, tbl))))) {
    return xaXaoTextRipopExt(opc, r, lbl, pos, rem, tbl, chs, defs, rels);
  } else {
    return xaXaoTextLoop(rem, (pos + 7n), tbl, xaEncRipopRaw(opc, r, lbl, pos, tbl, chs), defs, rels);
  }
}

/** Emit a placeholder 7-byte RIP-relative instruction with an external `TEXT_REL32` relocation entry. */
function xaXaoTextRipopExt(opc, r, lbl, pos, rem, tbl, chs, defs, rels) {
  const rex = xaRex(1n, xaRegHi(r), 0n, 0n);
  const mrm = xaModrm(0n, xaRegLo(r), 5n);
  const pk = xaPk3U32(rex, opc, mrm, 0n);
  return xaXaoTextLoop(rem, (pos + 7n), tbl, cons(pk, chs), defs, cons(cons((pos + 3n), lbl), rels));
}

/** Encode an 8/9-byte RIP-relative `movdqu` (op 180) in XAO `.text`, emitting a relocation when `lbl` is external. */
function xaXaoTextMovdquXrip(xmm, lbl, pos, rem, tbl, chs, defs, rels) {
  const sz = ((xaRegHi(xaChkReg16(xmm, "movdqu-xrip")) === 1n) ? 9n : 8n);
  if ((!(al_truthy(xaSbHasP(lbl, tbl))))) {
    return xaXaoTextLoop(rem, (pos + sz), tbl, xaEncMovdquXripExt(xmm, chs), defs, cons(cons((pos + (sz - 4n)), lbl), rels));
  } else {
    return xaXaoTextLoop(rem, (pos + sz), tbl, xaEncMovdquXripRaw(xmm, lbl, pos, tbl, chs), defs, rels);
  }
}

/** Assemble relaxed code IR into an XAO `.text` chunk list, recording local symbol definitions and external 32-bit relocations. */
function xaXaoTextLoop(insts, pos, tbl, chs, defs, rels) {
  if ((insts === null)) {
    return [pos, reverse(chs), reverse(defs), reverse(rels)];
  } else {
    const ins = head(insts);
    const rem = tail(insts);
    const op = head(ins);
    if (al_equal(op, 0n)) {
      return xaXaoTextLbl(nth(1n, ins), pos, rem, tbl, chs, defs, rels);
    } else if (al_equal(op, 7n)) {
      return xaXaoTextRel5(233n, nth(1n, ins), pos, rem, tbl, chs, defs, rels);
    } else if (al_equal(op, 9n)) {
      return xaXaoTextRel5(232n, nth(1n, ins), pos, rem, tbl, chs, defs, rels);
    } else if (al_equal(op, 5n)) {
      return xaXaoTextJcc(nth(1n, ins), nth(2n, ins), pos, rem, tbl, chs, defs, rels);
    } else if (al_equal(op, 15n)) {
      return xaXaoTextRipop(141n, nth(1n, ins), nth(2n, ins), pos, rem, tbl, chs, defs, rels);
    } else if (al_equal(op, 16n)) {
      return xaXaoTextRipop(139n, nth(1n, ins), nth(2n, ins), pos, rem, tbl, chs, defs, rels);
    } else if (al_equal(op, 17n)) {
      return xaXaoTextRipop(137n, nth(2n, ins), nth(1n, ins), pos, rem, tbl, chs, defs, rels);
    } else if (al_equal(op, 180n)) {
      return xaXaoTextMovdquXrip(nth(1n, ins), nth(2n, ins), pos, rem, tbl, chs, defs, rels);
    } else {
      const sz = xaInstSize(ins, pos);
      const nchs = xaEncInstRaw(ins, pos, tbl, chs);
      return xaXaoTextLoop(rem, (pos + sz), tbl, nchs, defs, rels);
    }
  }
}

/** Record a string-named label's `.text` byte offset into the XAO symbol-definition list. */
function xaXaoTextLbl(lbl, pos, rem, tbl, chs, defs, rels) {
  if (stringp(lbl)) {
    return xaXaoTextLoop(rem, pos, tbl, chs, cons(cons(lbl, pos), defs), rels);
  } else {
    return xaXaoTextLoop(rem, pos, tbl, chs, defs, rels);
  }
}

/** Relax code IR at offset 0 and encode it into XAO `.text` chunks, definitions, and relocations. */
function xaXaoEncTextChs(codeinsts) {
  const rel = xaRelaxCodeChunk(codeinsts, 0n, 0n, null);
  const tbl = nth(1n, rel);
  const rcode = nth(2n, rel);
  return xaXaoTextLoop(rcode, 0n, tbl, null, null, null);
}

/** Encode XAO `.text` IR into `(length hex-string defs rels)` for text-format `XAO1` objects. */
function xaXaoEncText(codeinsts) {
  const r = xaXaoEncTextChs(codeinsts);
  return [nth(0n, r), xaChunksToHexLoop(nth(1n, r), null), nth(2n, r), nth(3n, r)];
}

/** Encode XAO `.text` IR into `(length raw-bytes defs rels)` for binary-format `XAO7` objects. */
function xaXaoEncTextBin(codeinsts) {
  const r = xaXaoEncTextChs(codeinsts);
  return [nth(0n, r), xaChunksToBytes(nth(1n, r)), nth(2n, r), nth(3n, r)];
}

/** Assemble normalized data IR into XAO section chunks, recording label definitions and 64-bit pointer relocations. */
function xaXaoDataLoop(insts, pos, chs, defs, rels) {
  if ((insts === null)) {
    return [pos, reverse(chs), reverse(defs), reverse(rels)];
  } else {
    const ins = head(insts);
    const rem = tail(insts);
    const op = head(ins);
    if (al_equal(op, 0n)) {
      return xaXaoDataLbl(nth(1n, ins), pos, rem, chs, defs, rels);
    } else if (al_equal(op, 47n)) {
      return xaXaoDataLoop(rem, (pos + 8n), cons(-8n, chs), defs, cons(cons(pos, nth(1n, ins)), rels));
    } else {
      const sz = xaInstSize(ins, pos);
      const nchs = xaEncInstRaw(ins, pos, null, chs);
      return xaXaoDataLoop(rem, (pos + sz), nchs, defs, rels);
    }
  }
}

/** Record a string-named label's data-section byte offset into the XAO symbol-definition list. */
function xaXaoDataLbl(lbl, pos, rem, chs, defs, rels) {
  if (stringp(lbl)) {
    return xaXaoDataLoop(rem, pos, chs, cons(cons(lbl, pos), defs), rels);
  } else {
    return xaXaoDataLoop(rem, pos, chs, defs, rels);
  }
}

/** Normalize data IR and encode it into XAO data chunks, definitions, and 64-bit relocations. */
function xaXaoEncDataChs(datainsts) {
  const dnorm = xaNormInsts(datainsts);
  return xaXaoDataLoop(dnorm, 0n, null, null, null);
}

/** Encode XAO data IR into `(length hex-string defs rels)` for text-format `XAO1` objects. */
function xaXaoEncData(datainsts) {
  const r = xaXaoEncDataChs(datainsts);
  return [nth(0n, r), xaChunksToHexLoop(nth(1n, r), null), nth(2n, r), nth(3n, r)];
}

/** Encode XAO data IR into `(length raw-bytes defs rels)` for binary-format `XAO7` objects. */
function xaXaoEncDataBin(datainsts) {
  const r = xaXaoEncDataChs(datainsts);
  return [nth(0n, r), xaChunksToBytes(nth(1n, r)), nth(2n, r), nth(3n, r)];
}

/**
 * XAO1 names are whitespace-delimited tokens: escape backslash, space, tab, LF, CR as \\ \s \t \n \r and the empty name as \e
 * (tools/xa_xao_linker.aln xal-unesc-slice reverses it). Names without those characters are emitted unchanged.
 */
function xaXaoEscRep(c) {
  if (al_equal(c, 92n)) {
    return "\\\\";
  } else if (al_equal(c, 32n)) {
    return "\\s";
  } else if (al_equal(c, 9n)) {
    return "\\t";
  } else if (al_equal(c, 10n)) {
    return "\\n";
  } else if (al_equal(c, 13n)) {
    return "\\r";
  } else {
    return null;
  }
}

/** Iteratively escape whitespace/backslash characters in an XAO1 symbol token. */
function xaXaoEscLoop(s, i, n, start, acc) {
  if ((i >= n)) {
    return xaJoinRev(cons(al_sub(s, start, n), acc));
  } else {
    const r = xaXaoEscRep(al_at(s, i));
    if ((r === null)) {
      return xaXaoEscLoop(s, (i + 1n), n, start, acc);
    } else {
      return xaXaoEscLoop(s, (i + 1n), n, (i + 1n), cons(r, cons(al_sub(s, start, i), acc)));
    }
  }
}

/** Escape a symbol name for whitespace-delimited `XAO1` records (encoding empty strings as `\e`). */
function xaXaoEsc(s) {
  if (al_equal(al_len(s), 0n)) {
    return "\\e";
  } else {
    return xaXaoEscLoop(s, 0n, al_len(s), 0n, null);
  }
}

/** Format `(sym . offset)` section definitions as `TEXT_DEF`/`GDATA_DEF`/`MDATA_DEF`/`CDATA_DEF` XAO1 lines. */
function xaXaoFmtDefs(tag, defs, acc) {
  if ((defs === null)) {
    return acc;
  } else {
    const d = head(defs);
    const ln = xaCat5(tag, " ", xaXaoEsc(head(d)), " ", (al_str(tail(d)) + "\n"));
    return xaXaoFmtDefs(tag, tail(defs), cons(ln, acc));
  }
}

/** Format `(offset . sym)` relocations as `TEXT_REL32` or `CDATA_REL64` XAO1 lines. */
function xaXaoFmtRels(tag, rels, acc) {
  if ((rels === null)) {
    return acc;
  } else {
    const r = head(rels);
    const ln = xaCat5(tag, " ", al_str(head(r)), " ", (xaXaoEsc(tail(r)) + "\n"));
    return xaXaoFmtRels(tag, tail(rels), cons(ln, acc));
  }
}

/** Format module exports as `EXPORT <name> <clbl> <elbl> <arity>` XAO1 lines. */
function xaXaoFmtExports(names, mod, acc) {
  if ((names === null)) {
    return acc;
  } else {
    const fname = head(names);
    const frec = tail(xaSbGet(fname, xaCmodXcmfuns(mod)));
    const fid = head(frec);
    const arity = nth(1n, frec);
    const clbl = xaCloLblOf(fid, fname, mod);
    const elbl = xaObjSym("xen_", fid, mod);
    const p1 = xaCat4("EXPORT ", xaXaoEsc(fname), " ", xaXaoEsc(clbl));
    const p2 = xaCat5(" ", xaXaoEsc(elbl), " ", al_str(arity), "\n");
    return xaXaoFmtExports(tail(names), mod, cons((p1 + p2), acc));
  }
}

/** Extract the byte offset of the synthetic `xbt_end` boundary label from `tdefs` and strip it from exported defs. */
function xaXaoExtractUserTextEnd(defs, lbl, acc) {
  if ((defs === null)) {
    return cons(null, reverse(acc));
  } else {
    const d = head(defs);
    if (al_equal(head(d), lbl)) {
      return cons(tail(d), xaRevPrepend(acc, tail(defs)));
    } else {
      return xaXaoExtractUserTextEnd(tail(defs), lbl, cons(d, acc));
    }
  }
}

/** Format `BTBL <clbl> <elbl>` XAO1 lines for every module function (public and private `def-`). */
function xaXaoFmtBtblFuns(names, mod, acc) {
  if ((names === null)) {
    return acc;
  } else {
    const fname = head(names);
    const frec = tail(xaSbGet(fname, xaCmodXcmfuns(mod)));
    const fid = head(frec);
    const clbl = xaCloLblOf(fid, fname, mod);
    const elbl = xaObjSym("xen_", fid, mod);
    const ln = xaCat5("BTBL ", xaXaoEsc(clbl), " ", xaXaoEsc(elbl), "\n");
    return xaXaoFmtBtblFuns(tail(names), mod, cons(ln, acc));
  }
}

/** Format `BTBL <clbl> <elbl>` XAO1 lines for lifted-lambda closure labels owned by module functions. */
function xaXaoFmtBtblLams(items, mod, acc) {
  if ((items === null)) {
    return acc;
  } else {
    const it = head(items);
    if ((pairp(it) && al_equal(head(it), 0n) && pairp(tail(it)) && stringp(nth(1n, it)))) {
      const clbl = nth(1n, it);
      const fid = xaParseLamBtblFid(clbl, xaCmodXcmobjpfx(mod));
      if ((fid === null)) {
        return xaXaoFmtBtblLams(tail(items), mod, acc);
      } else {
        const elbl = xaObjSym("xen_", fid, mod);
        const ln = xaCat5("BTBL ", xaXaoEsc(clbl), " ", xaXaoEsc(elbl), "\n");
        return xaXaoFmtBtblLams(tail(items), mod, cons(ln, acc));
      }
    } else {
      return xaXaoFmtBtblLams(tail(items), mod, acc);
    }
  }
}

/** Conditionally format a `USER_TEXT_END <off>` XAO1 directive when a non-user tail boundary is recorded. */
function xaXaoFmtUserTextEnd(ute, acc) {
  if ((ute === null)) {
    return acc;
  } else {
    return cons(xaCat3("USER_TEXT_END ", al_str(ute), "\n"), acc);
  }
}

/**
 * Pack a function's per-parameter uniqueness flags into a 60-bit fixnum bitmask for cross-module XAO metadata. Only
 * `!` slots (base strings) count: a `(bor . base)` borrow slot is published by `xa-bor-mask` instead.
 */
function xaXaoPuMask(pu, idx, acc) {
  if ((pu === null)) {
    return acc;
  } else {
    const nacc = (((idx < 60n) && stringp(head(pu))) ? (acc | al_wrap((1n << (idx & 63n)))) : acc);
    return xaXaoPuMask(tail(pu), (idx + 1n), nacc);
  }
}

/** Emit `UNIQ_EXPORT` XAO1 lines advertising exported functions that require unique (`!`) parameters. */
function xaXaoFmtUniqExports(names, utbl, acc) {
  if ((names === null)) {
    return acc;
  } else {
    const fname = head(names);
    const uhit = (
      (utbl === null)
        ? null
        : (() => {
          const h1 = xaSbGet(fname, utbl);
          if ((h1 === null)) {
            return xaSbGet(stringDowncase(fname), utbl);
          } else {
            return h1;
          }
        })()
    );
    if (((uhit === null) || (tail(uhit) === null))) {
      return xaXaoFmtUniqExports(tail(names), utbl, acc);
    } else {
      const umask = xaXaoPuMask(head(tail(uhit)), 0n, 0n);
      if ((umask > 0n)) {
        const ln = xaCat5("UNIQ_EXPORT ", xaXaoEsc(stringDowncase(fname)), " ", al_str(umask), "\n");
        return xaXaoFmtUniqExports(tail(names), utbl, cons(ln, acc));
      } else {
        return xaXaoFmtUniqExports(tail(names), utbl, acc);
      }
    }
  }
}

/** Insertion-sort helper placing a `(key . val)` pair in lexicographical key order. */
/** @template V @param {[string, V]} p @param {XaCompStrAlist<V>} xs @param {XaCompStrAlist<V>} revpfx @returns {XaCompStrAlist<V>} */
function xaXaoInsPairLoop(p, xs, revpfx) {
  if (((xs === null) || (xaStrCmp(p[0], head(head(xs))) <= 0n))) {
    return xaRevPrepend(revpfx, cons(p, xs));
  } else {
    return xaXaoInsPairLoop(p, tail(xs), cons(head(xs), revpfx));
  }
}

/** Sort `(key . val)` pairs deterministically by key name so XAO metadata output is reproducible. */
/** @template V @param {XaCompStrAlist<V>} xs @param {XaCompStrAlist<V>} acc @returns {XaCompStrAlist<V>} */
function xaXaoSortPairs(xs, acc) {
  if ((xs === null)) {
    return acc;
  } else {
    return xaXaoSortPairs(tail(xs), xaXaoInsPairLoop(head(xs), acc, null));
  }
}

/** Collect `?xu <name>` cross-module checked uniqueness masks stored in the module's globals map. */
function xaXaoCollectCheckedUniq(ks, globs, acc) {
  if ((ks === null)) {
    return acc;
  } else {
    const k = head(ks);
    if (((al_len(k) >= 6n) && al_equal(al_sub(k, 0n, 5n), " ?xu "))) {
      const vhit = xaSbGet(k, globs);
      const umask = ((vhit === null) ? 0n : tail(vhit));
      if ((numberp(umask) && (umask > 0n))) {
        return xaXaoCollectCheckedUniq(tail(ks), globs, cons(cons(al_sub(k, 5n, al_len(k)), umask), acc));
      } else {
        return xaXaoCollectCheckedUniq(tail(ks), globs, acc);
      }
    } else {
      return xaXaoCollectCheckedUniq(tail(ks), globs, acc);
    }
  }
}

/** Format sorted `(name . umask)` entries as `UNIQ_CHECKED` XAO1 lines. */
function xaXaoEmitUniqChecked(pairs, acc) {
  if ((pairs === null)) {
    return acc;
  } else {
    const p = head(pairs);
    const ln = xaCat5("UNIQ_CHECKED ", xaXaoEsc(head(p)), " ", al_str(tail(p)), "\n");
    return xaXaoEmitUniqChecked(tail(pairs), cons(ln, acc));
  }
}

/** Emit all `UNIQ_CHECKED` XAO1 lines recording caller-verified unique-parameter masks for externs. */
function xaXaoFmtUniqChecked(mod, acc) {
  const globs = xaCmodXcmglobs(mod);
  if ((globs === null)) {
    return acc;
  } else {
    const pairs = xaXaoCollectCheckedUniq(mapKeys(globs), globs, null);
    if ((pairs === null)) {
      return acc;
    } else {
      return xaXaoEmitUniqChecked(xaXaoSortPairs(pairs, null), acc);
    }
  }
}

/** Emit `CAP_EXPORT` XAO1 lines recording each exported function's required capability bitmask. */
function xaXaoFmtCapExports(names, mod, acc) {
  if ((names === null)) {
    return acc;
  } else {
    const fname = head(names);
    const low = stringDowncase(fname);
    const globs = xaCmodXcmglobs(mod);
    const xhit = ((globs === null) ? null : xaSbGet((" ?xf " + low), globs));
    const xmask = ((xhit === null) ? 0n : tail(xhit));
    const fchit = xaSbGet(fname, xaCmodFncaps(mod));
    const dcaps = (((fchit === null) || (tail(fchit) === null)) ? null : head(tail(fchit)));
    const cmask = (xmask | xaCapsToMask(dcaps));
    if ((cmask > 0n)) {
      const ln = xaCat5("CAP_EXPORT ", xaXaoEsc(low), " ", al_str(cmask), "\n");
      return xaXaoFmtCapExports(tail(names), mod, cons(ln, acc));
    } else {
      return xaXaoFmtCapExports(tail(names), mod, acc);
    }
  }
}

/** Collect `?xc <name>` and `?xcok <name>` (setting bit 65536 for compiler-verified effect-poly/typed closure args) into a map. */
function xaXaoCollectCheckedCapsMap(ks, globs, mp) {
  if ((ks === null)) {
    return mp;
  } else {
    const k = head(ks);
    if (((al_len(k) >= 6n) && al_equal(al_sub(k, 0n, 5n), " ?xc "))) {
      const vhit = xaSbGet(k, globs);
      const cmask = ((vhit === null) ? 0n : tail(vhit));
      if ((numberp(cmask) && (cmask > 0n))) {
        const nm = al_sub(k, 5n, al_len(k));
        const prev = (mp.get(nm) ?? null);
        const nv = ((prev === null) ? cmask : (prev | cmask));
        return xaXaoCollectCheckedCapsMap(tail(ks), globs, mapPut(mp, nm, nv));
      } else {
        return xaXaoCollectCheckedCapsMap(tail(ks), globs, mp);
      }
    } else if (((al_len(k) >= 8n) && al_equal(al_sub(k, 0n, 7n), " ?xcok "))) {
      const vhit = xaSbGet(k, globs);
      const cmask = ((vhit === null) ? 0n : tail(vhit));
      if ((numberp(cmask) && (cmask > 0n))) {
        const nm = al_sub(k, 7n, al_len(k));
        const prev = (mp.get(nm) ?? null);
        const nv = (65536n | ((prev === null) ? cmask : (prev | cmask)));
        return xaXaoCollectCheckedCapsMap(tail(ks), globs, mapPut(mp, nm, nv));
      } else {
        return xaXaoCollectCheckedCapsMap(tail(ks), globs, mp);
      }
    } else {
      return xaXaoCollectCheckedCapsMap(tail(ks), globs, mp);
    }
  }
}

/** Convert a checked-cap map back into `(name . mask)` pairs for `XAO1` serialization. */
function xaXaoMapToPairs(ks, mp, acc) {
  if ((ks === null)) {
    return acc;
  } else {
    const k = head(ks);
    return xaXaoMapToPairs(tail(ks), mp, cons(cons(k, (mp.get(k) ?? null)), acc));
  }
}

/** Collect `?xc <name>` and `?xcok <name>` cross-module capability masks into `(name . mask)` pairs. */
function xaXaoCollectCheckedCaps(ks, globs, acc) {
  const mp = xaXaoCollectCheckedCapsMap(ks, globs, new Map());
  return xaXaoMapToPairs(mapKeys(mp), mp, acc);
}

/** Format sorted `(name . cmask)` entries as `CAP_CHECKED` XAO1 lines. */
function xaXaoEmitCapChecked(pairs, acc) {
  if ((pairs === null)) {
    return acc;
  } else {
    const p = head(pairs);
    const ln = xaCat5("CAP_CHECKED ", xaXaoEsc(head(p)), " ", al_str(tail(p)), "\n");
    return xaXaoEmitCapChecked(tail(pairs), cons(ln, acc));
  }
}

/** Emit all `CAP_CHECKED` XAO1 lines recording capability requirements assumed for external callees. */
function xaXaoFmtCapChecked(mod, acc) {
  const globs = xaCmodXcmglobs(mod);
  if ((globs === null)) {
    return acc;
  } else {
    const pairs = xaXaoCollectCheckedCaps(mapKeys(globs), globs, null);
    if ((pairs === null)) {
      return acc;
    } else {
      return xaXaoEmitCapChecked(xaXaoSortPairs(pairs, null), acc);
    }
  }
}

/** Conditionally emit a boolean XAO1 header flag line (`EFF_ESCAPE` / `PURE_IND_CALL`) when marked in globals. */
function xaXaoFmtGlobFlag(mod, key, line, acc) {
  const globs = xaCmodXcmglobs(mod);
  const hit = ((globs === null) ? null : xaSbGet(key, globs));
  if (((!(hit === null)) && al_equal(tail(hit), 1n))) {
    return cons(line, acc);
  } else {
    return acc;
  }
}

/** Serialize x86-64 compiled text, data, relocations, exports, backtrace table, uniqueness, and capability metadata into `XAO1`. */
function xaXaoFormat(objid, initsym, tres, gres, mres, cres, expnames, mod, userTextEnd) {
  const a0 = cons(xaCat3("XAO1 ", objid, "\n"), null);
  const a1 = cons(xaCat3("INIT ", initsym, "\n"), a0);
  const a2 = cons(xaCat3("TEXT_LEN ", al_str(head(tres)), "\n"), a1);
  const a3 = cons(xaCat3("TEXT_HEX ", nth(1n, tres), "\n"), a2);
  const a4 = xaXaoFmtDefs("TEXT_DEF", nth(2n, tres), a3);
  const a5 = xaXaoFmtRels("TEXT_REL32", nth(3n, tres), a4);
  const a6 = cons(xaCat3("GDATA_LEN ", al_str(head(gres)), "\n"), a5);
  const a7 = cons(xaCat3("GDATA_HEX ", nth(1n, gres), "\n"), a6);
  const a8 = xaXaoFmtDefs("GDATA_DEF", nth(2n, gres), a7);
  const a8b = cons(xaCat3("MDATA_LEN ", al_str(head(mres)), "\n"), a8);
  const a8c = cons(xaCat3("MDATA_HEX ", nth(1n, mres), "\n"), a8b);
  const a8d = xaXaoFmtDefs("MDATA_DEF", nth(2n, mres), a8c);
  const a9 = cons(xaCat3("CDATA_LEN ", al_str(head(cres)), "\n"), a8d);
  const a10 = cons(xaCat3("CDATA_HEX ", nth(1n, cres), "\n"), a9);
  const a11 = xaXaoFmtDefs("CDATA_DEF", nth(2n, cres), a10);
  const a12 = xaXaoFmtRels("CDATA_REL64", nth(3n, cres), a11);
  const a13 = xaXaoFmtExports(expnames, mod, a12);
  const a13b = xaXaoFmtBtblFuns(xaCmodXcmfunord(mod), mod, a13);
  const a13c = xaXaoFmtBtblLams(xaCmodXcmdata(mod), mod, a13b);
  const a13d = xaXaoFmtUserTextEnd(userTextEnd, a13c);
  const pubs = xaShakeCollectPub(xaCmodXcmfunord(mod), xaCmodXcmlocals(mod), null);
  const __th_1 = a13d;
  const __th_2 = xaXaoFmtUniqExports(pubs, xaCmodUtbl(mod), __th_1);
  const __th_3 = xaXaoFmtUniqChecked(mod, __th_2);
  const __th_4 = xaBorFmtXao(pubs, mod, __th_3);
  const __th_5 = xaTrmpFmtCapGid(pubs, mod, objid, __th_4);
  const __th_6 = xaXaoFmtCapChecked(mod, __th_5);
  const __th_7 = xaXaoFmtGlobFlag(mod, " ?xe ", "EFF_ESCAPE 1\n", __th_6);
  const __th_8 = xaXaoFmtGlobFlag(mod, " ?xi ", "PURE_IND_CALL 1\n", __th_7);
  const __th_9 = cons("END\n", __th_8);
  return xaJoinRev(__th_9);
}

/**
 * Embedded-stdlib functions that compiler-generated code calls although the unit's source need not name them, so
 * `alien-link`'s reference scan cannot list them as externs, as `(name . arity)` for a unit whose function table is
 * `funs`: the variadic `apply` proper-list guard, and, when the unit defines the refined-container `pvec` loop, the
 * private `pvec` readers that loop calls (`xa-ref-ctr-helper`).
 */
function xaXaoGenStdRefs(funs) {
  const plp = [cons("xa-std-proper-list-p", 1n)];
  if ((xaSbGet("__xa_ref_all_pvec_l", funs) === null)) {
    return plp;
  } else {
    return cons(cons("xa-pvec-len", 1n), cons(cons("xa-pvec-ref", 2n), plp));
  }
}

/**
 * Seeds each generated stdlib callee of `refs` (`xa-xao-gen-std-refs`) that the module neither defines nor already
 * imports as an extern.
 */
function xaXaoSeedGenRefs(refs, mod) {
  if ((refs === null)) {
    return mod;
  } else if ((!(xaSbGet(head(head(refs)), xaCmodXcmfuns(mod)) === null))) {
    return xaXaoSeedGenRefs(tail(refs), mod);
  } else {
    return xaXaoSeedGenRefs(tail(refs), xaXaoSeedExterns([head(refs)], mod));
  }
}

/** `extalist` with each generated stdlib callee of `refs` that `local-set` does not define added in front. */
function xaXaoGenRefExterns(refs, localSet, extalist) {
  if ((refs === null)) {
    return extalist;
  } else if ((!(xaSbGet(head(head(refs)), localSet) === null))) {
    return xaXaoGenRefExterns(tail(refs), localSet, extalist);
  } else {
    return xaXaoGenRefExterns(tail(refs), localSet, cons(head(refs), extalist));
  }
}

/**
 * Pre-populate the module's function and metadata tables with external sibling-module symbols, arities, uniqueness, and cap masks.
 * An extern value is `ar`, `(ar . umask)`, `(ar umask . cmask)` or (Wave-T18) `(ar umask cmask . bmask)`, whose borrow
 * mask is recorded under ` ?xb <name>` (cmask may then be 0).
 */
function xaXaoSeedExterns(extlist, mod) {
  if ((extlist === null)) {
    return mod;
  } else {
    const ent = head(extlist);
    const sym_2 = head(ent);
    const raw = tail(ent);
    const ar = (pairp(raw) ? head(raw) : raw);
    const rest = (pairp(raw) ? tail(raw) : 0n);
    const umask = (pairp(rest) ? head(rest) : rest);
    const crest = (pairp(rest) ? tail(rest) : 0n);
    const cmask0 = (pairp(crest) ? head(crest) : crest);
    const cmask = (numberp(cmask0) ? cmask0 : 0n);
    const bmask0 = (pairp(crest) ? tail(crest) : 0n);
    const bmask = (numberp(bmask0) ? bmask0 : 0n);
    const nm = xaXaoExtName(sym_2);
    if (al_equal(ar, -2n)) {
      throw new Error(("Pure error: extern mutable globals are not supported: " + nm));
    } else {
      const rec = [0n, ar, null, null];
      const nfuns = xaSbPut(nm, rec, xaCmodXcmfuns(mod));
      const nglobs0 = (
        ((ar > 0n) && numberp(umask) && (umask > 0n))
          ? xaSbPut((" ?xu " + nm), umask, xaCmodXcmglobs(mod))
          : xaCmodXcmglobs(mod)
      );
      const nglobs1 = xaSbPut((" ?xc " + nm), cmask, nglobs0);
      const nglobs = (((ar > 0n) && (bmask > 0n)) ? xaSbPut((" ?xb " + nm), bmask, nglobs1) : nglobs1);
      const mod2 = xaCmodUpd(mod, _funs, nfuns, _globs, nglobs);
      return xaXaoSeedExterns(tail(extlist), mod2);
    }
  }
}

/** Normalize an external symbol or string name to lowercase for XAO extern table lookup. */
function xaXaoExtName(sym_2) {
  if (symbolp(sym_2)) {
    return stringDowncase(al_str(sym_2));
  } else {
    return stringDowncase(sym_2);
  }
}

/** Emit `n` zero bytes using 8-byte, 4-byte, and 1-byte chunks for binary `XAO7` payloads. */
function xaZeroBytesLoop(n, acc) {
  if ((n <= 0n)) {
    return acc;
  } else if ((n >= 8n)) {
    return xaZeroBytesLoop(al_wrap((n - 8n)), cons(bytesU64(0n), acc));
  } else if ((n >= 4n)) {
    return xaZeroBytesLoop(al_wrap((n - 4n)), cons(bytesU32(0n), acc));
  } else {
    return xaZeroBytesLoop(al_wrap((n - 1n)), cons(bytesByte(0n), acc));
  }
}

/** Unpack a little-endian packed machine-code integer word (`cnt` bytes) into raw byte chunks. */
function xaPkBytesLoop(val, cnt, acc) {
  if ((cnt <= 0n)) {
    return acc;
  } else if ((cnt >= 4n)) {
    return xaPkBytesLoop((val >> 32n), al_wrap((cnt - 4n)), cons(bytesU32((val & 4294967295n)), acc));
  } else {
    return xaPkBytesLoop((val >> 8n), al_wrap((cnt - 1n)), cons(bytesByte((val & 255n)), acc));
  }
}

/** Unpack an XAO/template `#(pvec rvec)` chunk into raw byte chunks in reverse order. */
// local
function xaPvecChunkBytesLoop(pvec, plen, rvec, rlen, pi, ri, acc) {
  if ((pi >= plen)) {
    return acc;
  } else {
    const hasRel = (al_bool((ri < rlen)) && al_bool((pi === al_vec_ref(rvec, ri))));
    const v = (al_truthy(hasRel) ? al_vec_ref(rvec, al_wrap((ri + 1n))) : al_vec_ref(pvec, pi));
    const nri = (al_truthy(hasRel) ? al_wrap((ri + 2n)) : ri);
    const acc1 = ((v < 0n) ? xaZeroBytesLoop((0n - v), acc) : xaPkBytesLoop(v, (v >> 56n), acc));
    return xaPvecChunkBytesLoop(pvec, plen, rvec, rlen, al_wrap((pi + 1n)), nri, acc1);
  }
}

/** Convert mixed string, XAO patch vector, negative zero-run, and packed-word assembler chunks into a flat raw byte string. */
function xaChunksToBytesLoop(xs, acc) {
  if ((xs === null)) {
    if ((acc === null)) {
      return "";
    } else {
      return bytesConcat(reverse(acc));
    }
  } else {
    const ch = head(xs);
    if (stringp(ch)) {
      return xaChunksToBytesLoop(tail(xs), cons(ch, acc));
    } else if (vecp(ch)) {
      const pvec = al_at(ch, 0n);
      const rvec = al_at(ch, 1n);
      return xaChunksToBytesLoop(tail(xs), xaPvecChunkBytesLoop(pvec, al_len(pvec), rvec, al_len(rvec), 0n, 0n, acc));
    } else if ((ch < 0n)) {
      return xaChunksToBytesLoop(tail(xs), xaZeroBytesLoop((0n - ch), acc));
    } else {
      const cnt = (ch >> 56n);
      if ((cnt === 4n)) {
        return xaChunksToBytesLoop(tail(xs), cons(bytesU32((ch & 4294967295n)), acc));
      } else {
        return xaChunksToBytesLoop(tail(xs), xaPkBytesLoop(ch, cnt, acc));
      }
    }
  }
}

/** Entry point materializing an assembler chunk list into a contiguous raw binary string. */
function xaChunksToBytes(xs) {
  return xaChunksToBytesLoop(xs, null);
}

/** Lexicographically compare two strings byte-by-byte up to `lim`. */
function xaXao6StrCmpLoop(a, b, i, lim) {
  if ((i >= lim)) {
    return 0n;
  } else {
    const ca = al_at(a, i);
    const cb = al_at(b, i);
    if ((ca === cb)) {
      return xaXao6StrCmpLoop(a, b, al_wrap((i + 1n)), lim);
    } else if ((ca < cb)) {
      return -1n;
    } else {
      return 1n;
    }
  }
}

/** Strict lexicographical `<` predicate on strings for deterministic `XAO7` table sorting. */
function xaXao6StrLt(a, b) {
  const la = al_len(a);
  const lb = al_len(b);
  const lim = ((la < lb) ? la : lb);
  const c = xaXao6StrCmpLoop(a, b, 0n, lim);
  if ((c === 0n)) {
    return al_bool((la < lb));
  } else {
    return al_bool((c < 0n));
  }
}

/** Merge two sorted lists of strings in ascending lexicographical order. */
/** @param {XaCompStrList} a @param {XaCompStrList} b @param {XaCompStrList} acc @returns {XaCompStrList} */
function xaXao6MergeStr(a, b, acc) {
  if ((a === null)) {
    return xaRevPrepend(acc, b);
  } else if ((b === null)) {
    return xaRevPrepend(acc, a);
  } else if (al_truthy(xaXao6StrLt(head(b), head(a)))) {
    return xaXao6MergeStr(a, tail(b), cons(head(b), acc));
  } else {
    return xaXao6MergeStr(tail(a), b, cons(head(a), acc));
  }
}

/** Perform one bottom-up natural merge-sort pass over sorted string runs. */
/** @param {readonly XaCompStrList[]} runs @param {readonly XaCompStrList[]} acc @returns {readonly XaCompStrList[]} */
function xaXao6MergeStrPass(runs, acc) {
  if ((runs === null)) {
    return reverse(acc);
  } else if ((tail(runs) === null)) {
    return reverse(cons(head(runs), acc));
  } else {
    return xaXao6MergeStrPass(tail(tail(runs)), cons(xaXao6MergeStr(head(runs), head(tail(runs)), null), acc));
  }
}

/** Partition a string list into ascending runs for bottom-up natural merge sort. */
/** @param {XaCompStrList} xs @param {XaCompStrList} curRev @param {readonly XaCompStrList[]} runs @returns {readonly XaCompStrList[]} */
function xaXao6RunsStr(xs, curRev, runs) {
  if ((xs === null)) {
    return reverse(((curRev === null) ? runs : cons(reverse(curRev), runs)));
  } else {
    const x = head(xs);
    if (((curRev === null) || (!(al_truthy(xaXao6StrLt(x, head(curRev))))))) {
      return xaXao6RunsStr(tail(xs), cons(x, curRev), runs);
    } else {
      return xaXao6RunsStr(tail(xs), [x], cons(reverse(curRev), runs));
    }
  }
}

/** Repeatedly merge string runs until a single sorted list remains. */
/** @param {readonly XaCompStrList[]} runs @returns {XaCompStrList} */
function xaXao6MsortStrRuns(runs) {
  if ((runs === null)) {
    return null;
  } else if ((tail(runs) === null)) {
    return head(runs);
  } else {
    return xaXao6MsortStrRuns(xaXao6MergeStrPass(runs, null));
  }
}

/** Deterministically sort a list of strings via natural merge sort for `XAO7` binary maps. */
/** @param {XaCompStrList} xs @returns {XaCompStrList} */
function xaXao6SortStrList(xs) {
  if (((xs === null) || (tail(xs) === null))) {
    return xs;
  } else {
    return xaXao6MsortStrRuns(xaXao6RunsStr(xs, null, null));
  }
}

/** Merge two lists of `(fixnum-key . val)` pairs sorted ascending by `car`. */
/** @template V @param {XaCompFxAlist<V>} a @param {XaCompFxAlist<V>} b @param {XaCompFxAlist<V>} acc @returns {XaCompFxAlist<V>} */
function xaXao6MergeFx(a, b, acc) {
  if ((a === null)) {
    return xaRevPrepend(acc, b);
  } else if ((b === null)) {
    return xaRevPrepend(acc, a);
  } else if ((head(head(b)) < head(head(a)))) {
    return xaXao6MergeFx(a, tail(b), cons(head(b), acc));
  } else {
    return xaXao6MergeFx(tail(a), b, cons(head(a), acc));
  }
}

/** Perform one pairwise merge pass over sorted fixnum-keyed runs. */
/** @template V @param {readonly XaCompFxAlist<V>[]} runs @param {readonly XaCompFxAlist<V>[]} acc @ensures al_truthy(xaCompFxAlist(v)) @returns {readonly unknown[]} */
function xaXao6MergeFxPass(runs, acc) {
  if ((runs === null)) {
    return reverse(acc);
  } else if ((tail(runs) === null)) {
    return reverse(cons(head(runs), acc));
  } else {
    return xaXao6MergeFxPass(tail(tail(runs)), cons(xaXao6MergeFx(head(runs), head(tail(runs)), null), acc));
  }
}

/** Split a fixnum-keyed pair list into ascending runs for natural merge sort. */
/** @template V @param {XaCompFxAlist<V>} xs @param {XaCompFxAlist<V>} curRev @param {readonly XaCompFxAlist<V>[]} runs @ensures al_truthy(xaCompFxAlist(v)) @returns {readonly unknown[]} */
function xaXao6RunsFx(xs, curRev, runs) {
  if ((xs === null)) {
    return reverse(((curRev === null) ? runs : cons(reverse(curRev), runs)));
  } else {
    const x = head(xs);
    if (((curRev === null) || (head(x) >= head(head(curRev))))) {
      return xaXao6RunsFx(tail(xs), cons(x, curRev), runs);
    } else {
      return xaXao6RunsFx(tail(xs), [x], cons(reverse(curRev), runs));
    }
  }
}

/** Iteratively merge fixnum-keyed runs until one sorted list remains. */
/** @template V @param {readonly XaCompFxAlist<V>[]} runs @returns {XaCompFxAlist<V>} */
function xaXao6MsortFxRuns(runs) {
  if ((runs === null)) {
    return null;
  } else if ((tail(runs) === null)) {
    return head(runs);
  } else {
    return xaXao6MsortFxRuns(xaXao6MergeFxPass(runs, null));
  }
}

/** Sort relocation pairs ascending by byte offset via natural merge sort. */
/** @template V @param {XaCompFxAlist<V>} xs @returns {XaCompFxAlist<V>} */
function xaXao6SortByCarFx(xs) {
  if (((xs === null) || (tail(xs) === null))) {
    return xs;
  } else {
    return xaXao6MsortFxRuns(xaXao6RunsFx(xs, null, null));
  }
}

/** Detect whether a `.text` symbol table defines `_start` (identifying the runtime object). */
function xaXao6HasStartDef(defs) {
  if ((defs === null)) {
    return null;
  } else if (al_equal(head(head(defs)), "_start")) {
    return true;
  } else {
    return xaXao6HasStartDef(tail(defs));
  }
}

/** Check whether an object ID has the `o*_` prefix used to distinguish module-private symbols in `XAO7`. */
function xaXao6ObjHasLocalPfx(objId) {
  const n = al_len(objId);
  return (
    al_bool((n >= 3n)) &&
    (
      al_bool((!(al_equal(objId, "_runtime")))) &&
      (al_bool((al_at(objId, 0n) === 111n)) && al_bool((al_at(objId, al_wrap((n - 1n))) === 95n)))
    )
  );
}

/** Check whether a symbol is internal to the current object (prefixed by `obj-id` or a text `xbody:` label). */
function xaXao6IsPrivateSym(sym_2, objId, hasPfx, isText) {
  return al_or(
    (al_truthy(hasPfx) ? stringEqAt(sym_2, 0n, objId) : null),
    () => (al_truthy(isText) ? stringEqAt(sym_2, 0n, "xbody:") : null)
  );
}

/** Split section definitions into binary public entries and an internal local-offset map (`bit31 | sec<<29 | off`) for `XAO7`. */
function xaXao6SplitDefsLoop(defs, objId, hasPfx, sec, secLen, locMap, gacc) {
  if ((defs === null)) {
    return cons(((gacc === null) ? "" : bytesConcat(reverse(gacc))), locMap);
  } else {
    const d = head(defs);
    const sym_2 = head(d);
    const off = tail(d);
    if (((off < 0n) ||
      (off > secLen) ||
      (off >= 536870912n) ||
      (((sec === 1n) || (sec === 2n)) && (secLen === 0n)))) {
      throw new Error(("Object " + (objId + (": def " + (sym_2 + (" offset " + (al_str(off) + " out of range")))))));
    } else if (al_truthy(xaXao6IsPrivateSym(sym_2, objId, hasPfx, al_bool((sec === 0n))))) {
      const code = (2147483648n | (al_wrap((sec << 29n)) | off));
      return xaXao6SplitDefsLoop(tail(defs), objId, hasPfx, sec, secLen, mapPut(locMap, sym_2, code), gacc);
    } else {
      return xaXao6SplitDefsLoop(tail(defs), objId, hasPfx, sec, secLen, locMap, cons(sym_2, cons(bytesU32(al_len(sym_2)), cons(bytesU32(off), gacc))));
    }
  }
}

/** Split `.cdata` definitions into private locals, separate `xclo:` closure exports, and ordinary global data defs. */
function xaXao6SplitCdataDefsLoop(defs, objId, hasPfx, clen, locMap, xcloMap, gacc, xacc) {
  if ((defs === null)) {
    return [
      ((gacc === null) ? "" : bytesConcat(reverse(gacc))),
      ((xacc === null) ? "" : bytesConcat(reverse(xacc))),
      locMap,
      xcloMap
    ];
  } else {
    const d = head(defs);
    const sym_2 = head(d);
    const off = tail(d);
    if (((off < 0n) || (off > clen) || (off >= 536870912n) || (clen === 0n))) {
      throw new Error(("Object " + (objId + (": CDATA_DEF " + (sym_2 + (" offset " + (al_str(off) + " out of range")))))));
    } else if (al_truthy(xaXao6IsPrivateSym(sym_2, objId, hasPfx, null))) {
      const code = (2147483648n | (1610612736n | off));
      return xaXao6SplitCdataDefsLoop(tail(defs), objId, hasPfx, clen, mapPut(locMap, sym_2, code), xcloMap, gacc, xacc);
    } else if (((al_len(sym_2) >= 5n) && al_truthy(stringEqAt(sym_2, 0n, "xclo:")))) {
      return xaXao6SplitCdataDefsLoop(tail(defs), objId, hasPfx, clen, locMap, mapPut(xcloMap, sym_2, off), gacc, cons(sym_2, cons(bytesU32(al_len(sym_2)), cons(bytesU32(off), xacc))));
    } else {
      return xaXao6SplitCdataDefsLoop(tail(defs), objId, hasPfx, clen, locMap, xcloMap, cons(sym_2, cons(bytesU32(al_len(sym_2)), cons(bytesU32(off), gacc))), xacc);
    }
  }
}

/** Map AArch64 relocation tag strings (`CALL26`/`JUMP26`/`ADR21`/`ABS64`) to their 2-bit `XAO7` kind codes (0..3). */
function xaXao6A64RelKind(tag) {
  if (al_equal(tag, "TEXT_REL_A64_CALL26")) {
    return 0n;
  } else if (al_equal(tag, "TEXT_REL_A64_JUMP26")) {
    return 1n;
  } else if (al_equal(tag, "TEXT_REL_A64_ADR21")) {
    return 2n;
  } else if (al_equal(tag, "TEXT_REL_A64_ABS64")) {
    return 3n;
  } else {
    throw new Error(("Unknown AArch64 reloc tag: " + tag));
  }
}

/** Pack AArch64 relocation kind and 29-bit byte offset into a single 32-bit word `(kind<<29 | off)` for `XAO7`. */
function xaXao6PackA64Trels(rels, acc) {
  if ((rels === null)) {
    return reverse(acc);
  } else {
    const r = head(rels);
    const kind = xaXao6A64RelKind(nth(0n, r));
    const off = nth(1n, r);
    const sym_2 = nth(2n, r);
    if (((off >= 0n) && (off < 536870912n) && ((kind === 3n) || ((off & 3n) === 0n)))) {
      return xaXao6PackA64Trels(tail(rels), cons(cons((al_wrap((kind << 29n)) | off), sym_2), acc));
    } else {
      throw new Error(("Malformed AArch64 XAO7 text reloc offset: " + al_str(off)));
    }
  }
}

/** Resolve relocations against local definitions or intern external symbol names into a compact index table for `XAO7`. */
function xaXao6InternRelsLoop(rels, locMap, smap, srev, cnt, out) {
  if ((rels === null)) {
    return [reverse(out), smap, srev, cnt];
  } else {
    const r = head(rels);
    const off = head(r);
    const sym_2 = tail(r);
    const lv = (locMap.get(sym_2) ?? null);
    if (al_truthy(lv)) {
      return xaXao6InternRelsLoop(tail(rels), locMap, smap, srev, cnt, cons(cons(off, lv), out));
    } else {
      const sv = (smap.get(sym_2) ?? null);
      if (al_truthy(sv)) {
        return xaXao6InternRelsLoop(tail(rels), locMap, smap, srev, cnt, cons(cons(off, sv), out));
      } else {
        return xaXao6InternRelsLoop(tail(rels), locMap, mapPut(smap, sym_2, cnt), cons(sym_2, srev), al_wrap((cnt + 1n)), cons(cons(off, cnt), out));
      }
    }
  }
}

/** Serialize `(offset . sym-or-local-code)` relocation pairs as packed little-endian `(u32, u32)` records. */
function xaXao6PackRelPairsLoop(rps, acc) {
  if ((rps === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const p = head(rps);
    return xaXao6PackRelPairsLoop(tail(rps), cons(bytesU32(tail(p)), cons(bytesU32(head(p)), acc)));
  }
}

/** Sort x86-64 relocations by offset and serialize them into `XAO7` binary format. */
function xaXao6PackRelPairs(rps) {
  if ((rps === null)) {
    return "";
  } else {
    return xaXao6PackRelPairsLoop(xaXao6SortByCarFx(rps), null);
  }
}

/** Extract the 29-bit byte offset from packed AArch64 relocation words as a sort key. */
function xaXao6TagOff29(rps, acc) {
  if ((rps === null)) {
    return reverse(acc);
  } else {
    const p = head(rps);
    return xaXao6TagOff29(tail(rps), cons(cons((head(p) & 536870911n), p), acc));
  }
}

/** Strip the temporary 29-bit sort-key wrapper after sorting AArch64 relocations. */
function xaXao6UntagRelPairs(tagged, acc) {
  if ((tagged === null)) {
    return reverse(acc);
  } else {
    return xaXao6UntagRelPairs(tail(tagged), cons(tail(head(tagged)), acc));
  }
}

/** Sort AArch64 relocations by their 29-bit byte offset and pack them into `XAO7` binary format. */
function xaXao6PackRelPairsA64(rps) {
  if ((rps === null)) {
    return "";
  } else {
    return xaXao6PackRelPairsLoop(xaXao6UntagRelPairs(xaXao6SortByCarFx(xaXao6TagOff29(rps, null)), null), null);
  }
}

/** Serialize the deduplicated external relocation symbol table as length-prefixed binary strings. */
function xaXao6PackSymsLoop(syms, acc) {
  if ((syms === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const s = head(syms);
    return xaXao6PackSymsLoop(tail(syms), cons(s, cons(bytesU32(al_len(s)), acc)));
  }
}

/** Serialize exported function records into `XAO7` binary format, replacing local closure/name refs with direct offsets when possible. */
function xaXao6PackExportsLoop(names, mod, locMap, xcloMap, acc) {
  if ((names === null)) {
    if ((acc === null)) {
      return "";
    } else {
      return bytesConcat(reverse(acc));
    }
  } else {
    const fn = head(names);
    const frec = tail(xaSbGet(fn, xaCmodXcmfuns(mod)));
    const fid = head(frec);
    const ar = nth(1n, frec);
    const clo = xaCloLblOf(fid, fn, mod);
    const cstr = xaObjSym("xen_", fid, mod);
    const a0 = cons(fn, cons(bytesU32(al_len(fn)), acc));
    const xoff = (xcloMap.get(clo) ?? null);
    const a1 = (
      al_truthy(xoff)
        ? cons(bytesU32(xoff), a0)
        : cons(clo, cons(bytesU32(al_len(clo)), cons(bytesU32(4294967295n), a0)))
    );
    const lv = (locMap.get(cstr) ?? null);
    if ((al_truthy(lv) && (((lv >> 29n) & 3n) === 3n))) {
      const coff = (lv & 536870911n);
      return xaXao6PackExportsLoop(tail(names), mod, locMap, xcloMap, cons(bytesU32(ar), cons(bytesU32(coff), a1)));
    } else {
      return xaXao6PackExportsLoop(tail(names), mod, locMap, xcloMap, cons(bytesU32(ar), cons(cstr, cons(bytesU32(al_len(cstr)), cons(bytesU32(4294967295n), a1)))));
    }
  }
}

/** Serialize sorted `(string-key -> u64-mask)` map entries into length-prefixed binary records. */
/** @param {XaCompStrList} keys @param {XaCompU64Map} mp @param {XaCompStrList} acc @returns {string} */
function xaXao6PackU64MapLoop(keys, mp, acc) {
  if ((keys === null)) {
    if ((acc === null)) {
      return "";
    } else {
      return bytesConcat(reverse(acc));
    }
  } else {
    const k = head(keys);
    return xaXao6PackU64MapLoop(tail(keys), mp, cons(bytesU64((mp.get(k) ?? null)), cons(k, cons(bytesU32(al_len(k)), acc))));
  }
}

/** Sort and serialize a string-to-u64 metadata map for `XAO7` uniqueness/capability sections. */
/** @param {XaCompU64Map} mp @returns {string} */
function xaXao6PackU64Map(mp) {
  const keys = mapKeys(mp);
  if ((keys === null)) {
    return "";
  } else {
    return xaXao6PackU64MapLoop(xaXao6SortStrList(keys), mp, null);
  }
}

/** Collect exported functions' unique-parameter bitmasks into a map for `XAO7`. */
function xaXao6CollectUexp(names, utbl, acc) {
  if ((names === null)) {
    return acc;
  } else {
    const fname = head(names);
    const uhit = (
      (utbl === null)
        ? null
        : (() => {
          const h1 = xaSbGet(fname, utbl);
          if ((h1 === null)) {
            return xaSbGet(stringDowncase(fname), utbl);
          } else {
            return h1;
          }
        })()
    );
    if (((uhit === null) || (tail(uhit) === null))) {
      return xaXao6CollectUexp(tail(names), utbl, acc);
    } else {
      const umask = xaXaoPuMask(head(tail(uhit)), 0n, 0n);
      return xaXao6CollectUexp(tail(names), utbl, ((umask > 0n) ? mapPut(acc, stringDowncase(fname), umask) : acc));
    }
  }
}

/** Convert `(name . mask)` pairs into a lowercased map for `XAO7` serialization. */
/** @template V @param {XaCompStrAlist<V>} pairs @param {ReadonlyMap<string, V>} mp @returns {ReadonlyMap<string, V>} */
function xaXao6PairsToMap(pairs, mp) {
  if ((pairs === null)) {
    return mp;
  } else {
    const p = head(pairs);
    return xaXao6PairsToMap(tail(pairs), mapPut(mp, stringDowncase(head(p)), tail(p)));
  }
}

/** Collect caller-checked extern uniqueness bitmasks into a map for `XAO7`. */
function xaXao6CollectUchk(mod) {
  const globs = xaCmodXcmglobs(mod);
  if ((globs === null)) {
    return new Map();
  } else {
    return xaXao6PairsToMap(xaXaoCollectCheckedUniq(mapKeys(globs), globs, null), new Map());
  }
}

/** Collect exported functions' required capability bitmasks into a map for `XAO7`. */
function xaXao6CollectCexp(names, mod, acc) {
  if ((names === null)) {
    return acc;
  } else {
    const fname = head(names);
    const low = stringDowncase(fname);
    const globs = xaCmodXcmglobs(mod);
    const xhit = ((globs === null) ? null : xaSbGet((" ?xf " + low), globs));
    const xmask = ((xhit === null) ? 0n : tail(xhit));
    const fchit = xaSbGet(fname, xaCmodFncaps(mod));
    const dcaps = (((fchit === null) || (tail(fchit) === null)) ? null : head(tail(fchit)));
    const cmask = (xmask | xaCapsToMask(dcaps));
    return xaXao6CollectCexp(tail(names), mod, ((cmask > 0n) ? mapPut(acc, low, cmask) : acc));
  }
}

/** Collect caller-checked extern capability bitmasks into a map for `XAO7`. */
function xaXao6CollectCchk(mod) {
  const globs = xaCmodXcmglobs(mod);
  if ((globs === null)) {
    return new Map();
  } else {
    return xaXao6PairsToMap(xaXaoCollectCheckedCaps(mapKeys(globs), globs, null), new Map());
  }
}

/** Query whether an integer flag key (`?xe` or `?xi`) is set to 1 in the module's globals map. */
function xaXao6GlobFlagP(mod, key) {
  const globs = xaCmodXcmglobs(mod);
  const hit = ((globs === null) ? null : xaSbGet(key, globs));
  return (al_bool((!(hit === null))) && al_equal(tail(hit), 1n));
}

/** Build a lookup map from every `.cdata` label to its local byte offset for compact `XAO7` `btbl` packing. */
function xaXao7BuildCdataMap(defs, mp) {
  if ((defs === null)) {
    return mp;
  } else {
    const d = head(defs);
    return xaXao7BuildCdataMap(tail(defs), mapPut(mp, head(d), tail(d)));
  }
}

/** Pack one `BTBL` symbol field as a direct `.cdata` offset when local (rejecting out-of-bounds local defs), else as an external symbol name. */
function xaXao7PackBtblField(sym_2, cmap, clen, need, acc) {
  const off = (cmap.get(sym_2) ?? null);
  if ((!(off === null))) {
    if (((off >= 0n) && (al_wrap((off + need)) <= clen))) {
      return cons(bytesU32(off), acc);
    } else {
      throw new Error(("Malformed XAO7 BTBL local .cdata offset: " + sym_2));
    }
  } else {
    return cons(sym_2, cons(bytesU32(al_len(sym_2)), cons(bytesU32(4294967295n), acc)));
  }
}

/** Pack `BTBL` `(clo, cstr)` records for all module functions (public and private `def-`) into `XAO7` binary chunks. */
function xaXao7PackBtblFuns(names, mod, cmap, clen, acc) {
  if ((names === null)) {
    return acc;
  } else {
    const fname = head(names);
    const frec = tail(xaSbGet(fname, xaCmodXcmfuns(mod)));
    const fid = head(frec);
    const clbl = xaCloLblOf(fid, fname, mod);
    const elbl = xaObjSym("xen_", fid, mod);
    const __th_1 = acc;
    const __th_2 = xaXao7PackBtblField(clbl, cmap, clen, 16n, __th_1);
    const __th_3 = xaXao7PackBtblField(elbl, cmap, clen, 1n, __th_2);
    return xaXao7PackBtblFuns(tail(names), mod, cmap, clen, __th_3);
  }
}

/** Pack `BTBL` `(clo, cstr)` records for lifted-lambda closure labels owned by module functions into `XAO7` binary chunks. */
function xaXao7PackBtblLams(items, mod, cmap, clen, acc) {
  if ((items === null)) {
    return acc;
  } else {
    const it = head(items);
    if ((pairp(it) && al_equal(head(it), 0n) && pairp(tail(it)) && stringp(nth(1n, it)))) {
      const clbl = nth(1n, it);
      const fid = xaParseLamBtblFid(clbl, xaCmodXcmobjpfx(mod));
      if ((fid === null)) {
        return xaXao7PackBtblLams(tail(items), mod, cmap, clen, acc);
      } else {
        const elbl = xaObjSym("xen_", fid, mod);
        const __th_1 = acc;
        const __th_2 = xaXao7PackBtblField(clbl, cmap, clen, 16n, __th_1);
        const __th_3 = xaXao7PackBtblField(elbl, cmap, clen, 1n, __th_2);
        return xaXao7PackBtblLams(tail(items), mod, cmap, clen, __th_3);
      }
    } else {
      return xaXao7PackBtblLams(tail(items), mod, cmap, clen, acc);
    }
  }
}

/** Assemble the complete binary `XAO7` object container (header, flags, section bytes, defs, relocs, exports, btbl, and uniq/cap maps). */
function xaXao7Format(objid, initsym, isRt, tres, gres, mres, cres, expnames, mod, isA64, userTextEnd) {
  const tb = nth(1n, tres);
  const tdefs = nth(2n, tres);
  const trels0 = nth(3n, tres);
  const gb = nth(1n, gres);
  const gdefs = nth(2n, gres);
  const mb = nth(1n, mres);
  const mdefs = nth(2n, mres);
  const cb = nth(1n, cres);
  const cdefs = nth(2n, cres);
  const crels = nth(3n, cres);
  const rt = (
    al_truthy(isRt)
      ? isRt
      : (
        al_equal(objid, "_runtime")
          ? true
          : (al_equal(objid, "rt") ? true : (al_equal(objid, "runtime") ? true : xaXao6HasStartDef(tdefs)))
      )
  );
  const hasPfx = ((!al_truthy(rt)) ? xaXao6ObjHasLocalPfx(objid) : null);
  const tdPr = xaXao6SplitDefsLoop(tdefs, objid, hasPfx, 0n, al_len(tb), new Map(), null);
  const gdPr = xaXao6SplitDefsLoop(gdefs, objid, hasPfx, 1n, al_len(gb), tail(tdPr), null);
  const mdPr = xaXao6SplitDefsLoop(mdefs, objid, hasPfx, 2n, al_len(mb), tail(gdPr), null);
  const cdRes = xaXao6SplitCdataDefsLoop(cdefs, objid, hasPfx, al_len(cb), tail(mdPr), new Map(), null, null);
  const lm4 = nth(2n, cdRes);
  const xcloMap = nth(3n, cdRes);
  const trels = (al_truthy(isA64) ? xaXao6PackA64Trels(trels0, null) : trels0);
  const ir1 = xaXao6InternRelsLoop(trels, lm4, new Map(), null, 0n, null);
  const ir2 = xaXao6InternRelsLoop(crels, lm4, nth(1n, ir1), nth(2n, ir1), nth(3n, ir1), null);
  const trBin = (al_truthy(isA64) ? xaXao6PackRelPairsA64(nth(0n, ir1)) : xaXao6PackRelPairs(nth(0n, ir1)));
  const crBin = xaXao6PackRelPairs(nth(0n, ir2));
  const srev2 = nth(2n, ir2);
  const rsBin = ((srev2 === null) ? "" : xaXao6PackSymsLoop(reverse(srev2), null));
  const exBin = ((expnames === null) ? "" : xaXao6PackExportsLoop(expnames, mod, lm4, xcloMap, null));
  const cmap = xaXao7BuildCdataMap(cdefs, new Map());
  const btAcc0 = xaXao7PackBtblFuns(xaCmodXcmfunord(mod), mod, cmap, al_len(cb), null);
  const btAcc1 = xaXao7PackBtblLams(xaCmodXcmdata(mod), mod, cmap, al_len(cb), btAcc0);
  const btBin = ((btAcc1 === null) ? "" : bytesConcat(reverse(btAcc1)));
  const uteU32 = ((userTextEnd === null) ? 4294967295n : userTextEnd);
  const tdBin = head(tdPr);
  const gdBin = head(gdPr);
  const mdBin = head(mdPr);
  const cdBin = nth(0n, cdRes);
  const xcBin = nth(1n, cdRes);
  const pubs = xaShakeCollectPub(xaCmodXcmfunord(mod), xaCmodXcmlocals(mod), null);
  const ueBin = xaXao6PackU64Map(xaXao6CollectUexp(pubs, xaCmodUtbl(mod), new Map()));
  const ucBin = xaXao6PackU64Map(xaXao6CollectUchk(mod));
  const ceBin = xaXao6PackU64Map(xaTrmpCexpGid(pubs, mod, objid));
  const ccBin = xaXao6PackU64Map(xaXao6CollectCchk(mod));
  const beBin = xaXao6PackU64Map(xaXao6PairsToMap(xaBorCollectBexp(pubs, xaCmodUtbl(mod), null), new Map()));
  const bcBin = xaXao6PackU64Map(xaXao6PairsToMap(xaBorModBchk(mod), new Map()));
  const is8 = (al_bool((al_len(beBin) > 0n)) || al_bool((al_len(bcBin) > 0n)));
  const effEsc = xaXao6GlobFlagP(mod, " ?xe ");
  const pureInd = xaXao6GlobFlagP(mod, " ?xi ");
  const initS = (al_truthy(initsym) ? initsym : "");
  const flags = ((al_truthy(rt) ? 1n : 0n) | ((al_truthy(initsym) ? 2n : 0n) | ((al_truthy(effEsc) ? 4n : 0n) | ((al_truthy(pureInd) ? 8n : 0n) | (al_truthy(isA64) ? 16n : 0n)))));
  return bytesConcat(
    [
      (al_truthy(is8) ? "XAO8" : "XAO7"),
      bytesU32(flags),
      bytesU32(al_len(objid)),
      bytesU32(al_len(initS)),
      bytesU32(al_len(tb)),
      bytesU32(al_len(gb)),
      bytesU32(al_len(mb)),
      bytesU32(al_len(cb)),
      bytesU32(al_len(tdBin)),
      bytesU32(al_len(gdBin)),
      bytesU32(al_len(mdBin)),
      bytesU32(al_len(cdBin)),
      bytesU32(al_len(trBin)),
      bytesU32(al_len(crBin)),
      bytesU32(al_len(rsBin)),
      bytesU32(al_len(exBin)),
      bytesU32(al_len(xcBin)),
      bytesU32(al_len(ueBin)),
      bytesU32(al_len(ucBin)),
      bytesU32(al_len(ceBin)),
      bytesU32(al_len(ccBin)),
      bytesU32(al_len(btBin)),
      (al_truthy(is8) ? bytesConcat([bytesU32(al_len(beBin)), bytesU32(al_len(bcBin))]) : ""),
      bytesU32(uteU32),
      objid,
      initS,
      tb,
      gb,
      mb,
      cb,
      tdBin,
      gdBin,
      mdBin,
      cdBin,
      trBin,
      crBin,
      rsBin,
      exBin,
      xcBin,
      ueBin,
      ucBin,
      ceBin,
      ccBin,
      btBin,
      beBin,
      bcBin
    ]
  );
}

/** Extracts variable symbols from a `mv-let`/`bind` binder list (supporting bare `x` and typed `(x T)` binders). */
function xaXaoMvBndNames(bnds, acc) {
  if ((bnds === null)) {
    return reverse(acc);
  } else {
    const b = head(bnds);
    if ((symbolp(b) && (!(b === null)))) {
      return xaXaoMvBndNames(tail(bnds), cons(b, acc));
    } else if ((pairp(b) && symbolp(head(b)) && (!(head(b) === null)))) {
      return xaXaoMvBndNames(tail(bnds), cons(head(b), acc));
    } else {
      return xaXaoMvBndNames(tail(bnds), acc);
    }
  }
}

/** Builds `(list __xa_ep0 ... __xa_ep{n-1})` parameter symbols for XAO effect-poly eta-wrapping. */
function xaXaoMkEtaParams(idx, n, acc) {
  if ((idx >= n)) {
    return reverse(acc);
  } else {
    return xaXaoMkEtaParams((idx + 1n), n, cons(stringToSymbol(("__xa_ep" + al_str(idx))), acc));
  }
}

/** Returns a parallel boolean mask marking parameter slots typed as effectful or effect-polymorphic `(fn ... !cap/!e)`, or `nil` if none. */
function xaXaoEffpolyParamMask(rawps, anyp, acc) {
  if ((rawps === null)) {
    if (al_truthy(anyp)) {
      return reverse(acc);
    } else {
      return null;
    }
  } else {
    const ef = xaFncapRawtFnEff(head(rawps));
    const isep = (
      al_bool((!(ef === null))) &&
      (al_bool((nth(1n, ef) > 0n)) || al_bool((!(nth(2n, ef) === null))))
    );
    return xaXaoEffpolyParamMask(tail(rawps), (al_truthy(anyp) ? anyp : isep), cons(isep, acc));
  }
}

/** Looks up a function's capability mask from XAO module `globs` (` ?xf ` local or ` ?xc ` extern). */
function xaXaoFnCapMask(nm, globs) {
  const low = stringDowncase(nm);
  const lh = xaSbGet((" ?xf " + low), globs);
  if ((!(lh === null))) {
    return tail(lh);
  } else {
    const xh = xaFncapExtLookup(nm, globs);
    if ((xh === null)) {
      return 0n;
    } else {
      return tail(xh);
    }
  }
}

/** Returns the arity (`>= 0`) of an unshadowed effectful user/external function symbol, or `-1` if not eligible. */
function xaXaoEffFnArity(arg, shad, funs, globs) {
  if (((symbolp(arg) === null) || (arg === null) || al_eq(arg, true))) {
    return -1n;
  } else {
    const nm = al_str(arg);
    const low = stringDowncase(nm);
    if ((al_truthy(xaSbHasP(nm, shad)) || al_truthy(xaSbHasP(low, shad)))) {
      return -1n;
    } else {
      const frec = (() => {
        const h = xaSbGetVal(nm, funs);
        if ((h === null)) {
          return xaSbGetVal(low, funs);
        } else {
          return h;
        }
      })();
      if (((frec === null) || (numberp(nth(1n, frec)) === null) || (nth(1n, frec) < 0n))) {
        return -1n;
      } else if ((xaXaoFnCapMask(nm, globs) > 0n)) {
        return nth(1n, frec);
      } else {
        return -1n;
      }
    }
  }
}

/** Builds a local eta-lambda `(lambda (__xa_ep0 ...) (fn __xa_ep0 ...))` for an eligible effectful function symbol, else returns `arg`. */
function xaXaoEtaWrapFn(arg, shad, funs, globs) {
  const ar = xaXaoEffFnArity(arg, shad, funs, globs);
  if ((ar >= 0n)) {
    const ps = xaXaoMkEtaParams(0n, ar, null);
    return [sym("lambda"), ps, cons(arg, ps)];
  } else {
    return arg;
  }
}

/** Wraps any direct effectful function symbol in an effect-typed or effect-polymorphic argument slot with a local eta-lambda so XAO emits `xfn:` instead of `xclo:`. */
function xaXaoEtaWrapCallArgs(args, epmask, shad, funs, globs, acc) {
  if ((args === null)) {
    return reverse(acc);
  } else {
    const a = head(args);
    const isep = (pairp(epmask) ? head(epmask) : null);
    const na = (al_truthy(isep) ? xaXaoEtaWrapFn(a, shad, funs, globs) : a);
    return xaXaoEtaWrapCallArgs(tail(args), (pairp(epmask) ? tail(epmask) : null), shad, funs, globs, cons(na, acc));
  }
}

/** Wraps only the leading `npos` positional arguments of an `apply` call (leaving the trailing list argument untouched). */
function xaXaoEtaWrapApplyArgs(args, npos, epmask, shad, funs, globs, acc) {
  if (((args === null) || (npos <= 0n))) {
    return xaRevPrepend(acc, args);
  } else {
    const a = head(args);
    const isep = (pairp(epmask) ? head(epmask) : null);
    const na = (al_truthy(isep) ? xaXaoEtaWrapFn(a, shad, funs, globs) : a);
    return xaXaoEtaWrapApplyArgs(tail(args), (npos - 1n), (pairp(epmask) ? tail(epmask) : null), shad, funs, globs, cons(na, acc));
  }
}

/** Looks up the effect-parameter boolean mask for an unshadowed callee `cname` when `nargs` matches (or is <= arity for `apply`). */
function xaXaoCalleeEffMask(cname, nargs, isApply, shad, stypes) {
  const low = stringDowncase(cname);
  if ((al_truthy(xaSbHasP(cname, shad)) || al_truthy(xaSbHasP(low, shad)) || (stypes === null))) {
    return null;
  } else {
    const gh = xaSbGetVal((" ?gfn:" + low), stypes);
    if (((!(gh === null)) &&
      al_truthy((
        al_truthy(isApply)
          ? al_bool((nargs <= xaListLen(head(gh))))
          : al_equal(nargs, xaListLen(head(gh)))
      )))) {
      return xaXaoEffpolyParamMask(head(gh), null, null);
    } else {
      return null;
    }
  }
}

/** Explicit-stack AST rewriter eta-wrapping direct effectful function args passed to effect-polymorphic callees in XAO units. */
function xaXaoEtaEval(expr, shad, funs, globs, stypes, kstk) {
  if ((pairp(expr) === null)) {
    return xaXaoEtaCont(expr, funs, globs, stypes, kstk);
  } else {
    const hd = head(expr);
    const args = tail(expr);
    if ((symbolp(hd) === null)) {
      return xaXaoEtaEval(hd, shad, funs, globs, stypes, cons([0n, shad, null, args, null], kstk));
    } else {
      const hn = al_str(hd);
      if ((al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit"))) {
        return xaXaoEtaCont(expr, funs, globs, stypes, kstk);
      } else if ((al_equal(hn, "let") || al_equal(hn, "par-let"))) {
        if (((pairp(args) === null) || (pairp(tail(args)) === null) || (xaProperListP(head(args)) === null))) {
          return xaXaoEtaCont(expr, funs, globs, stypes, kstk);
        } else {
          const bnds = head(args);
          const bnames = xaO2LetBndNames(bnds, null);
          const nshad = xaSymSetAddList(bnames, shad);
          if ((bnds === null)) {
            return xaXaoEtaEval(head(tail(args)), nshad, funs, globs, stypes, cons([2n, hd, null, nshad, null, tail(tail(args))], kstk));
          } else {
            const b0 = head(bnds);
            if ((pairp(b0) && pairp(tail(b0)))) {
              return xaXaoEtaEval(nth(1n, b0), shad, funs, globs, stypes, cons([1n, hd, null, head(b0), tail(bnds), shad, nshad, tail(args), null], kstk));
            } else {
              return xaXaoEtaCont(expr, funs, globs, stypes, kstk);
            }
          }
        }
      } else if (al_equal(hn, "let*")) {
        if (((pairp(args) === null) || (pairp(tail(args)) === null) || (xaProperListP(head(args)) === null))) {
          return xaXaoEtaCont(expr, funs, globs, stypes, kstk);
        } else {
          const bnds = head(args);
          if ((bnds === null)) {
            return xaXaoEtaEval(head(tail(args)), shad, funs, globs, stypes, cons([2n, hd, null, shad, null, tail(tail(args))], kstk));
          } else {
            const b0 = head(bnds);
            if ((pairp(b0) && pairp(tail(b0)))) {
              return xaXaoEtaEval(nth(1n, b0), shad, funs, globs, stypes, cons([1n, hd, null, head(b0), tail(bnds), shad, shad, tail(args), true], kstk));
            } else {
              return xaXaoEtaCont(expr, funs, globs, stypes, kstk);
            }
          }
        }
      } else if ((al_equal(hn, "mv-let") || al_equal(hn, "bind"))) {
        if (((pairp(args) === null) || (pairp(tail(args)) === null) || (pairp(tail(tail(args))) === null))) {
          return xaXaoEtaCont(expr, funs, globs, stypes, kstk);
        } else {
          const bvars = head(args);
          const bnames = (al_truthy(xaProperListP(bvars)) ? xaXaoMvBndNames(bvars, null) : null);
          const nshad = xaSymSetAddList(bnames, shad);
          return xaXaoEtaEval(nth(1n, args), shad, funs, globs, stypes, cons([3n, hd, bvars, nshad, tail(tail(args))], kstk));
        }
      } else if (al_equal(hn, "lambda")) {
        if (((pairp(args) === null) || (pairp(tail(args)) === null))) {
          return xaXaoEtaCont(expr, funs, globs, stypes, kstk);
        } else {
          const lh = xaParseLambdaHdr(args);
          const nshad = xaSymSetAddList(nth(1n, lh), shad);
          const body = nth(4n, lh);
          const pfx = (al_truthy(nth(2n, lh)) ? [hd, head(args), sym("->"), nth(3n, lh)] : [hd, head(args)]);
          if ((body === null)) {
            return xaXaoEtaCont(expr, funs, globs, stypes, kstk);
          } else {
            return xaXaoEtaEval(head(body), nshad, funs, globs, stypes, cons([4n, pfx, nshad, null, tail(body)], kstk));
          }
        }
      } else if (al_equal(hn, "cond")) {
        if ((args === null)) {
          return xaXaoEtaCont(expr, funs, globs, stypes, kstk);
        } else {
          return xaXaoEtaCondStart(args, shad, null, funs, globs, stypes, kstk);
        }
      } else if (al_equal(hn, "case")) {
        if (((pairp(args) === null) || (pairp(tail(args)) === null))) {
          return xaXaoEtaCont(expr, funs, globs, stypes, kstk);
        } else {
          return xaXaoEtaEval(head(args), shad, funs, globs, stypes, cons([6n, hd, shad, tail(args)], kstk));
        }
      } else {
        const lowhn = stringDowncase(hn);
        const args1 = (((al_equal(lowhn, "funcall") || al_equal(lowhn, "__xa_b_funcall")) &&
          (xaSbHasP(hn, shad) === null) &&
          (xaSbHasP(lowhn, shad) === null) &&
          pairp(args) &&
          symbolp(head(args)) &&
          (!(head(args) === null))) ? (() => {
          const callee = head(args);
          const cargs = tail(args);
          const epmask = xaXaoCalleeEffMask(al_str(callee), xaListLen(cargs), null, shad, stypes);
          const wcallee = xaXaoEtaWrapFn(callee, shad, funs, globs);
          const wcargs = ((epmask === null) ? cargs : xaXaoEtaWrapCallArgs(cargs, epmask, shad, funs, globs, null));
          return cons(wcallee, wcargs);
        })() : (((al_equal(lowhn, "apply") || al_equal(lowhn, "__xa_b_apply")) &&
          (xaSbHasP(hn, shad) === null) &&
          (xaSbHasP(lowhn, shad) === null) &&
          pairp(args) &&
          pairp(tail(args)) &&
          symbolp(head(args)) &&
          (!(head(args) === null))) ? (() => {
          const callee = head(args);
          const cargs = tail(args);
          const npos = (xaListLen(cargs) - 1n);
          const epmask = ((npos > 0n) ? xaXaoCalleeEffMask(al_str(callee), npos, true, shad, stypes) : null);
          const wcallee = xaXaoEtaWrapFn(callee, shad, funs, globs);
          const wcargs = (
            (epmask === null)
              ? cargs
              : xaXaoEtaWrapApplyArgs(cargs, npos, epmask, shad, funs, globs, null)
          );
          return cons(wcallee, wcargs);
        })() : (() => {
          const epmask = xaXaoCalleeEffMask(hn, xaListLen(args), null, shad, stypes);
          if ((epmask === null)) {
            return args;
          } else {
            return xaXaoEtaWrapCallArgs(args, epmask, shad, funs, globs, null);
          }
        })()));
        if ((args1 === null)) {
          return xaXaoEtaCont(expr, funs, globs, stypes, kstk);
        } else {
          return xaXaoEtaEval(head(args1), shad, funs, globs, stypes, cons([0n, shad, [hd], tail(args1), true], kstk));
        }
      }
    }
  }
}

/** Starts rewriting the next `cond` clause in `xa-xao-eta-eval`. */
function xaXaoEtaCondStart(cls, shad, done, funs, globs, stypes, kstk) {
  if ((cls === null)) {
    return xaXaoEtaCont(cons(sym("cond"), reverse(done)), funs, globs, stypes, kstk);
  } else {
    const cl = head(cls);
    if ((pairp(cl) && al_truthy(xaProperListP(cl)))) {
      return xaXaoEtaEval(head(cl), shad, funs, globs, stypes, cons([5n, shad, done, tail(cls), null, tail(cl)], kstk));
    } else {
      return xaXaoEtaCondStart(tail(cls), shad, cons(cl, done), funs, globs, stypes, kstk);
    }
  }
}

/** Starts rewriting the next `case` clause body while leaving its datum keys untouched. */
function xaXaoEtaCaseStart(hd, scrut, cls, shad, done, funs, globs, stypes, kstk) {
  if ((cls === null)) {
    return xaXaoEtaCont(cons(hd, cons(scrut, reverse(done))), funs, globs, stypes, kstk);
  } else {
    const cl = head(cls);
    if ((pairp(cl) && pairp(tail(cl)))) {
      return xaXaoEtaEval(nth(1n, cl), shad, funs, globs, stypes, cons([7n, hd, scrut, shad, done, tail(cls), head(cl), null, tail(tail(cl))], kstk));
    } else {
      return xaXaoEtaCaseStart(hd, scrut, tail(cls), shad, cons(cl, done), funs, globs, stypes, kstk);
    }
  }
}

/** Continuation step for `xa-xao-eta-eval` rebuilding transformed expressions bottom-up. */
function xaXaoEtaCont(val, funs, globs, stypes, kstk) {
  if ((kstk === null)) {
    return val;
  } else {
    const fr = head(kstk);
    const rem = tail(kstk);
    const k = head(fr);
    if (al_equal(k, 0n)) {
      const shad = nth(1n, fr);
      const ndone = cons(val, nth(2n, fr));
      const todo = nth(3n, fr);
      if ((todo === null)) {
        return xaXaoEtaCont(reverse(ndone), funs, globs, stypes, rem);
      } else {
        return xaXaoEtaEval(head(todo), shad, funs, globs, stypes, cons([0n, shad, ndone, tail(todo), nth(4n, fr)], rem));
      }
    } else if (al_equal(k, 1n)) {
      const hd = nth(1n, fr);
      const bdone = cons([nth(3n, fr), val], nth(2n, fr));
      const btodo = nth(4n, fr);
      const isstar = nth(8n, fr);
      const evalshad = (
        al_truthy(isstar)
          ? xaSymSetAddList(xaO2LetBndNames([[nth(3n, fr), null]], null), nth(5n, fr))
          : nth(5n, fr)
      );
      const nshad = (al_truthy(isstar) ? evalshad : nth(6n, fr));
      const body = nth(7n, fr);
      if ((btodo === null)) {
        return xaXaoEtaEval(head(body), nshad, funs, globs, stypes, cons([2n, hd, reverse(bdone), nshad, null, tail(body)], rem));
      } else {
        const b0 = head(btodo);
        if ((pairp(b0) && pairp(tail(b0)))) {
          return xaXaoEtaEval(nth(1n, b0), evalshad, funs, globs, stypes, cons([1n, hd, bdone, head(b0), tail(btodo), evalshad, nshad, body, isstar], rem));
        } else {
          return xaXaoEtaCont(cons(hd, cons(reverse(bdone), body)), funs, globs, stypes, rem);
        }
      }
    } else if (al_equal(k, 2n)) {
      const ndone = cons(val, nth(4n, fr));
      const todo = nth(5n, fr);
      if ((todo === null)) {
        return xaXaoEtaCont(cons(nth(1n, fr), cons(nth(2n, fr), reverse(ndone))), funs, globs, stypes, rem);
      } else {
        return xaXaoEtaEval(head(todo), nth(3n, fr), funs, globs, stypes, cons([2n, nth(1n, fr), nth(2n, fr), nth(3n, fr), ndone, tail(todo)], rem));
      }
    } else if (al_equal(k, 3n)) {
      const body = nth(4n, fr);
      return xaXaoEtaEval(head(body), nth(3n, fr), funs, globs, stypes, cons([4n, [nth(1n, fr), nth(2n, fr), val], nth(3n, fr), null, tail(body)], rem));
    } else if (al_equal(k, 4n)) {
      const ndone = cons(val, nth(3n, fr));
      const todo = nth(4n, fr);
      if ((todo === null)) {
        return xaXaoEtaCont(xaAppendFast(nth(1n, fr), reverse(ndone)), funs, globs, stypes, rem);
      } else {
        return xaXaoEtaEval(head(todo), nth(2n, fr), funs, globs, stypes, cons([4n, nth(1n, fr), nth(2n, fr), ndone, tail(todo)], rem));
      }
    } else if (al_equal(k, 5n)) {
      const ndone = cons(val, nth(4n, fr));
      const todo = nth(5n, fr);
      if ((todo === null)) {
        return xaXaoEtaCondStart(nth(3n, fr), nth(1n, fr), cons(reverse(ndone), nth(2n, fr)), funs, globs, stypes, rem);
      } else {
        return xaXaoEtaEval(head(todo), nth(1n, fr), funs, globs, stypes, cons([5n, nth(1n, fr), nth(2n, fr), nth(3n, fr), ndone, tail(todo)], rem));
      }
    } else if (al_equal(k, 6n)) {
      return xaXaoEtaCaseStart(nth(1n, fr), val, nth(3n, fr), nth(2n, fr), null, funs, globs, stypes, rem);
    } else {
      const ndone = cons(val, nth(7n, fr));
      const todo = nth(8n, fr);
      if ((todo === null)) {
        return xaXaoEtaCaseStart(nth(1n, fr), nth(2n, fr), nth(5n, fr), nth(3n, fr), cons(cons(nth(6n, fr), reverse(ndone)), nth(4n, fr)), funs, globs, stypes, rem);
      } else {
        return xaXaoEtaEval(head(todo), nth(3n, fr), funs, globs, stypes, cons(
          [
            7n,
            nth(1n, fr),
            nth(2n, fr),
            nth(3n, fr),
            nth(4n, fr),
            nth(5n, fr),
            nth(6n, fr),
            ndone,
            tail(todo)
          ],
          rem
        ));
      }
    }
  }
}

/** Rewrites a list of expressions under lexical shadow set `shad` via `xa-xao-eta-eval`. */
function xaXaoEtaExprList(exprs, shad, funs, globs, stypes, acc) {
  if ((exprs === null)) {
    return reverse(acc);
  } else {
    return xaXaoEtaExprList(tail(exprs), shad, funs, globs, stypes, cons(xaXaoEtaEval(head(exprs), shad, funs, globs, stypes, null), acc));
  }
}

/** Applies `xa-xao-eta-expr-list` across every local function body in `names`. */
function xaXaoEtaFunsLoop(names, funs, globs, stypes, nfuns) {
  if ((names === null)) {
    return nfuns;
  } else {
    const fn = head(names);
    const frec = xaSbGetVal(fn, funs);
    if (((frec === null) || (nth(3n, frec) === null))) {
      return xaXaoEtaFunsLoop(tail(names), funs, globs, stypes, nfuns);
    } else {
      const shad = xaSymSetAddList(nth(2n, frec), null);
      const nbody = xaXaoEtaExprList(nth(3n, frec), shad, funs, globs, stypes, null);
      const nrec = [nth(0n, frec), nth(1n, frec), nth(2n, frec), nbody];
      return xaXaoEtaFunsLoop(tail(names), funs, globs, stypes, xaSbPut(fn, nrec, nfuns));
    }
  }
}

/** Eta-wraps direct effectful function arguments passed to effect-polymorphic callees in an XAO module so cross-unit linking emits `xfn:` instead of `xclo:`. */
function xaXaoEtaWrapEffpolyMod(mod) {
  const tt = xaCmodTyptbl(mod);
  const stypes = ((tt === null) ? null : head(tail(tt)));
  if ((stypes === null)) {
    return mod;
  } else {
    const funs = xaCmodXcmfuns(mod);
    const globs = xaCmodXcmglobs(mod);
    const nfuns = xaXaoEtaFunsLoop(xaCmodXcmfunord(mod), funs, globs, stypes, funs);
    const ntops = xaXaoEtaExprList(xaCmodXcmtops(mod), null, funs, globs, stypes, null);
    return xaCmodUpd(mod, _funs, nfuns, _tops, ntops);
  }
}

/** Find a user definition owned by the embedded parser/stdlib, not merely a name sharing its prefix. */
function xaXaoStdConflict(std, defs) {
  if ((std === null)) {
    return null;
  } else {
    const f = head(std);
    if ((pairp(f) && pairp(tail(f)) && symbolp(nth(1n, f)))) {
      const nm = stringDowncase(al_str(nth(1n, f)));
      if ((al_truthy(xaPrepStdNameP(nm)) && al_truthy(xaSbHasP(nm, defs)))) {
        return nm;
      } else {
        return xaXaoStdConflict(tail(std), defs);
      }
    } else {
      return xaXaoStdConflict(tail(std), defs);
    }
  }
}

/**
 * Reject private embedded helpers in user units (after struct/data expansion). A unit that carries the complete
 * self-hosted stdlib may supply its xa-std-* names; other compiler modules can still use unrelated xa-std-* names.
 */
function xaXaoChkReservedDefs(forms) {
  if ((xaXaoHasXaDefP(forms) === null)) {
    return true;
  } else {
    const defs = xaPrepUserStdDefs(forms, null);
    const std = xaStdEmbeddedForms();
    const pdef = xaPrepFirstPrivateDef(forms, xaPrepStdPrivateNames(std, null));
    const conflict = ((defs === null) ? null : xaXaoStdConflict(std, defs));
    if (al_truthy(pdef)) {
      throw new Error(("Reserved internal name: " + pdef));
    } else if ((al_truthy(conflict) && al_truthy(xaPrepStdMissing(std, defs)))) {
      throw new Error(("Reserved internal name: " + conflict));
    } else {
      return true;
    }
  }
}

/** Cheap pre-filter for `xa-xao-chk-reserved-defs`: does any top-level definition name start with `xa-`? */
function xaXaoHasXaDefP(forms) {
  if ((forms === null)) {
    return null;
  } else {
    const f = head(forms);
    const nm = (
      (pairp(f) &&
        symbolp(head(f)) &&
        pairp(tail(f)) &&
        al_truthy(xaPrepDefHeadP(stringDowncase(al_str(head(f))))))
        ? xaDefHdrName(nth(1n, f))
        : null
    );
    const ns = ((nm === null) ? "" : stringDowncase(al_str(nm)));
    if (((al_len(ns) >= 3n) && al_equal(al_sub(ns, 0n, 3n), "xa-"))) {
      return true;
    } else {
      return xaXaoHasXaDefP(tail(forms));
    }
  }
}

/** Validate that every entry of an XAO externs alist is a well-formed `(name . arity|mask-spec)` pair. */
function xaXaoChkExtalist(xs) {
  if ((xs === null)) {
    return true;
  } else if ((!pairp(xs))) {
    throw new Error("Malformed XAO externs list");
  } else {
    const e = head(xs);
    if ((!pairp(e))) {
      throw new Error("Malformed XAO externs entry");
    } else {
      const k = head(e);
      const v = tail(e);
      const kok = ((symbolp(k) && al_bool((!(k === null)))) || stringp(k));
      const vok = (numberp(v) ? true : ((pairp(v) && numberp(head(v))) ? (() => {
        const r = tail(v);
        return (
          numberp(r) ||
          (
            (pairp(r) && (numberp(head(r)) && numberp(tail(r)))) ||
            (
              pairp(r) &&
              (numberp(head(r)) && (pairp(tail(r)) && (numberp(head(tail(r))) && numberp(tail(tail(r))))))
            )
          )
        );
      })() : null));
      if ((al_truthy(kok) && al_truthy(vok))) {
        return xaXaoChkExtalist(tail(xs));
      } else {
        throw new Error("Malformed XAO externs entry");
      }
    }
  }
}

/**
 * Validate a linker `(__xa_data_base "name" base)` pin: a nonempty type name and a fixnum base on the ADT tag grid
 * (1000 + 64 * h, 0 <= h < 100000) that `xa-data-alloc-base-loop` could have produced.
 */
function xaXaoDbasePinOkP(m) {
  return (
    pairp(tail(m))
      ? (
        pairp(tail(tail(m)))
          ? (
            (tail(tail(tail(m))) === null)
              ? (
                stringp(nth(1n, m))
                  ? (
                    (al_len(nth(1n, m)) > 0n)
                      ? (
                        numberp(nth(2n, m))
                          ? (
                            al_truthy(xaFixnumFits(nth(2n, m)))
                              ? (
                                al_bool((nth(2n, m) >= 1000n)) &&
                                (al_bool((nth(2n, m) < 6401000n)) && al_equal(al_mod((nth(2n, m) - 1000n), 64n), 0n))
                              )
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
          : null
      )
      : null
  );
}

/** Recognizes parameterized `vec` heads (bare, unique `!`, borrowed `&`) whose 3-element form carries a length slot. */
function xaXaoT21VecHeadP(hs) {
  return (al_equal(hs, "vec") || (al_equal(hs, "!vec") || al_equal(hs, "&vec")));
}

/** Recognizes the five packed length-indexed vector heads in bare, unique `!`, and borrowed `&` spellings. */
function xaXaoT21LenvecHeadP(hs) {
  return (
    al_equal(hs, "f64-vec") ||
    (
      al_equal(hs, "i64-vec") ||
      (
        al_equal(hs, "f32-vec") ||
        (
          al_equal(hs, "i32-vec") ||
          (
            al_equal(hs, "u8-vec") ||
            (
              al_equal(hs, "!f64-vec") ||
              (
                al_equal(hs, "!i64-vec") ||
                (
                  al_equal(hs, "!f32-vec") ||
                  (
                    al_equal(hs, "!i32-vec") ||
                    (
                      al_equal(hs, "!u8-vec") ||
                      (
                        al_equal(hs, "&f64-vec") ||
                        (
                          al_equal(hs, "&i64-vec") ||
                          (al_equal(hs, "&f32-vec") || (al_equal(hs, "&i32-vec") || al_equal(hs, "&u8-vec")))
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
  );
}

/** Recognizes structural record type heads (bare, unique `!`, borrowed `&`). */
function xaXaoT21RecHeadP(hs) {
  return (al_equal(hs, "record") || (al_equal(hs, "!record") || al_equal(hs, "&record")));
}

/** Returns the compound length AST of a direct length-indexed vector type, or nil when atomic or not a vector type. */
function xaXaoT21DirectVlinLen(ty) {
  if ((pairp(ty) && al_truthy(xaProperListP(ty)) && symbolp(head(ty)) && (!(head(ty) === null)))) {
    const hs = stringDowncase(al_str(head(ty)));
    if ((al_truthy(xaXaoT21VecHeadP(hs)) && al_equal(xaListLen(ty), 3n) && pairp(nth(2n, ty)))) {
      return nth(2n, ty);
    } else if ((al_truthy(xaXaoT21LenvecHeadP(hs)) && al_equal(xaListLen(ty), 2n) && pairp(nth(1n, ty)))) {
      return nth(1n, ty);
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Pushes record field types onto `stk`, rejecting any direct compound vector length in a record field with C9. */
function xaXaoT21RecFieldsPush(items, stk) {
  if ((pairp(items) === null)) {
    return stk;
  } else if ((symbolp(head(items)) &&
    (!(head(items) === null)) &&
    al_equal(stringDowncase(al_str(head(items))), "&open"))) {
    return stk;
  } else {
    const it = head(items);
    const fty = (((pairp(it) && pairp(tail(it))) === null) ? null : (pairp(tail(tail(it))) ? nth(2n, it) : nth(1n, it)));
    const bad = xaXaoT21DirectVlinLen(fty);
    if ((!(bad === null))) {
      throw new Error(("Type error: record field length " + (xaStdFormatSexp(bad) + " must be a length variable or a literal")));
    } else {
      return xaXaoT21RecFieldsPush(tail(items), ((fty === null) ? stk : cons(fty, stk)));
    }
  }
}

/** Pushes associated-type RHS types of a `(dyn (Trait ...))` spec onto `stk`. */
function xaXaoT21DynPush(items, stk) {
  if ((pairp(items) === null)) {
    return stk;
  } else if ((pairp(head(items)) &&
    al_truthy(xaProperListP(head(items))) &&
    al_equal(xaListLen(head(items)), 3n) &&
    symbolp(head(head(items))) &&
    al_equal(al_str(head(head(items))), "="))) {
    return xaXaoT21DynPush(tail(items), cons(nth(2n, head(items)), stk));
  } else {
    return xaXaoT21DynPush(tail(items), stk);
  }
}

/** Validates and reports whether a descriptor string carries an internal `#L:` compound linear length suffix. */
function xaXaoT21DescStrP(s) {
  const idx = stringFind(s, "#L:", 0n);
  if ((idx < 0n)) {
    return null;
  } else {
    const slot = xaVlinDescParse(al_sub(s, idx, al_len(s)));
    if ((slot === null)) {
      throw new Error("Malformed XAO interface meta item");
    } else {
      return true;
    }
  }
}

/** Walks a type worklist, re-validating every compound length via `xa-vlin-parse` and returning true if any Wave-T21 length occurs. */
function xaXaoT21TypesChk(stk, found) {
  if ((stk === null)) {
    return found;
  } else {
    const x = head(stk);
    const rem = tail(stk);
    if (stringp(x)) {
      return xaXaoT21TypesChk(rem, (al_truthy(found) ? found : xaXaoT21DescStrP(x)));
    } else if (((pairp(x) ? xaProperListP(x) : null) === null)) {
      return xaXaoT21TypesChk(rem, found);
    } else if (((symbolp(head(x)) && al_bool((!(head(x) === null)))) === null)) {
      return xaXaoT21TypesChk(xaAppendFast(x, rem), found);
    } else {
      const hs = stringDowncase(al_str(head(x)));
      if (al_equal(hs, "quote")) {
        return xaXaoT21TypesChk(rem, found);
      } else if ((al_truthy(xaXaoT21VecHeadP(hs)) && al_equal(xaListLen(x), 3n))) {
        if (pairp(nth(2n, x))) {
          const _v = xaVlinParse(nth(2n, x));
          return xaXaoT21TypesChk(cons(nth(1n, x), rem), true);
        } else {
          return xaXaoT21TypesChk(cons(nth(1n, x), rem), found);
        }
      } else if ((al_truthy(xaXaoT21LenvecHeadP(hs)) && al_equal(xaListLen(x), 2n))) {
        if (pairp(nth(1n, x))) {
          const _v = xaVlinParse(nth(1n, x));
          return xaXaoT21TypesChk(rem, true);
        } else {
          return xaXaoT21TypesChk(rem, found);
        }
      } else if (al_truthy(xaXaoT21RecHeadP(hs))) {
        return xaXaoT21TypesChk(xaXaoT21RecFieldsPush(tail(x), rem), found);
      } else if ((al_equal(hs, "fn") && pairp(tail(x)) && pairp(tail(tail(x))))) {
        const rem1 = cons(nth(2n, x), rem);
        return xaXaoT21TypesChk((al_truthy(xaProperListP(nth(1n, x))) ? xaAppendFast(nth(1n, x), rem1) : rem1), found);
      } else if ((al_equal(hs, "dyn") && pairp(tail(x)) && pairp(nth(1n, x)))) {
        return xaXaoT21TypesChk(xaXaoT21DynPush(tail(nth(1n, x)), rem), found);
      } else {
        return xaXaoT21TypesChk(xaAppendFast(tail(x), rem), found);
      }
    }
  }
}

/** Collects `:where` constraint type arguments from a generic `def` header tail onto `acc`. */
function xaXaoT21WhereTypes(xs, acc) {
  if ((pairp(xs) === null)) {
    return acc;
  } else if ((symbolp(head(xs)) &&
    (!(head(xs) === null)) &&
    al_equal(stringDowncase(al_str(head(xs))), ":where"))) {
    return xaAppendFast(tail(xs), acc);
  } else {
    return xaXaoT21WhereTypes(tail(xs), acc);
  }
}

/** Collects parameter types, return type, and `:where` constraint types of one `def`/`defun` form onto `acc`. */
function xaXaoT21DefTypes(f, acc) {
  if (((pairp(f) && (pairp(tail(f)) && pairp(tail(tail(f))))) === null)) {
    return acc;
  } else {
    const hdr = nth(1n, f);
    const a1 = (pairp(hdr) ? xaXaoT21WhereTypes(tail(hdr), acc) : acc);
    const a2 = xaXifParamRawTypes(nth(2n, f), a1);
    const sig = xaSplitDefunSig(tail(tail(tail(f))));
    if ((al_truthy(head(sig)) && (!(stringp(nth(1n, sig)))))) {
      return cons(nth(1n, sig), a2);
    } else {
      return a2;
    }
  }
}

/** Collects parameter and return types from every method tuple of a `__xa_trait_meta` or `__xa_trait_meta2` record. */
function xaXaoT21TmethodsTypes(ms, acc) {
  if ((pairp(ms) === null)) {
    return acc;
  } else {
    const m = head(ms);
    return xaXaoT21TmethodsTypes(tail(ms), (
      (pairp(m) && pairp(tail(m)) && pairp(tail(tail(m))))
        ? xaXifParamRawTypes(nth(1n, m), cons(nth(2n, m), acc))
        : acc
    ));
  }
}

/** Collects associated-type RHS types from `__xa_impl_meta2` bindings onto `acc`. */
function xaXaoT21BindsTypes(bs, acc) {
  if ((pairp(bs) === null)) {
    return acc;
  } else {
    return xaXaoT21BindsTypes(tail(bs), ((pairp(head(bs)) && pairp(tail(head(bs)))) ? cons(nth(1n, head(bs)), acc) : acc));
  }
}

/** Collects descriptor codes from `__xa_data_meta` variant records and raw field types from `rawvars`. */
function xaXaoT21DataTypes(vmeta, rawvars, acc) {
  if (pairp(vmeta)) {
    const v = head(vmeta);
    return xaXaoT21DataTypes(tail(vmeta), rawvars, ((pairp(v) && (xaListLen(v) >= 4n) && pairp(nth(3n, v))) ? xaAppendFast(nth(3n, v), acc) : acc));
  } else if (pairp(rawvars)) {
    const v = head(rawvars);
    return xaXaoT21DataTypes(null, tail(rawvars), ((pairp(v) && pairp(tail(v))) ? xaAppendFast(tail(v), acc) : acc));
  } else {
    return acc;
  }
}

/** Collects signature types from a list of `def`/`defun` forms and a template `links` stub table onto `acc`. */
function xaXaoT21DefsLinksTypes(defs, links, acc) {
  if (pairp(defs)) {
    return xaXaoT21DefsLinksTypes(tail(defs), links, xaXaoT21DefTypes(head(defs), acc));
  } else if (pairp(links)) {
    const e = head(links);
    return xaXaoT21DefsLinksTypes(null, tail(links), (
      (pairp(e) && (xaListLen(e) >= 6n) && pairp(nth(5n, e)))
        ? xaXaoT21DefTypes(nth(5n, e), acc)
        : acc
    ));
  } else {
    return acc;
  }
}

/** Extracts the type-position worklist of one XIF1 metadata record `m` (a `__xa_newtype_meta` contributes its base type) for Pillar C validation and `t21` marker checks. */
function xaXaoT21MetaTypes(m) {
  const mh = stringDowncase(al_str(head(m)));
  const ml = xaListLen(m);
  if (al_equal(mh, "__xa_type_meta")) {
    const a0 = ((ml >= 5n) ? [nth(4n, m)] : null);
    if ((al_equal(ml, 6n) &&
      pairp(nth(5n, m)) &&
      symbolp(head(nth(5n, m))) &&
      al_equal(stringDowncase(al_str(head(nth(5n, m)))), "ctr") &&
      pairp(tail(nth(5n, m))))) {
      return cons(nth(1n, nth(5n, m)), a0);
    } else {
      return a0;
    }
  } else if (al_equal(mh, "__xa_struct_meta")) {
    const a0 = (((ml >= 4n) && pairp(nth(3n, m))) ? nth(3n, m) : null);
    if (((ml >= 6n) && pairp(nth(5n, m)))) {
      return xaAppendFast(nth(5n, m), a0);
    } else {
      return a0;
    }
  } else if (al_equal(mh, "__xa_data_meta")) {
    return xaXaoT21DataTypes(((ml >= 4n) ? nth(3n, m) : null), ((ml >= 7n) ? nth(6n, m) : null), null);
  } else if ((al_equal(mh, "__xa_trait_meta") || al_equal(mh, "__xa_trait_meta2"))) {
    if ((ml >= 5n)) {
      return xaXaoT21TmethodsTypes(nth(4n, m), null);
    } else {
      return null;
    }
  } else if (al_equal(mh, "__xa_impl_meta2")) {
    if ((ml >= 6n)) {
      return xaXaoT21BindsTypes(nth(5n, m), null);
    } else {
      return null;
    }
  } else if (al_equal(mh, "__xa_tgen_meta")) {
    return xaXaoT21DefsLinksTypes(((ml >= 4n) ? [nth(3n, m)] : null), ((ml >= 5n) ? nth(4n, m) : null), null);
  } else if (al_equal(mh, "__xa_pimpl_meta")) {
    return xaXaoT21DefsLinksTypes(((ml >= 7n) ? nth(6n, m) : null), ((ml >= 8n) ? nth(7n, m) : null), null);
  } else if (al_equal(mh, "__xa_tdef_meta")) {
    return xaXaoT21DefsLinksTypes(((ml >= 5n) ? [nth(4n, m)] : null), ((ml >= 6n) ? nth(5n, m) : null), null);
  } else if (al_equal(mh, "__xa_newtype_meta")) {
    if ((ml >= 5n)) {
      return [nth(4n, m)];
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Validates any Pillar C compound lengths in metadata form `m` and returns true when `m` requires the `t21` marker. */
function xaXaoT21MetaNeedsP(m) {
  return xaXaoT21TypesChk(xaXaoT21MetaTypes(m), null);
}

/** Validates any Pillar C compound lengths in signature stub `st` and returns true when `st` requires the `t21` marker. */
function xaXaoT21StubNeedsP(st) {
  return xaXaoT21TypesChk(xaXaoT21DefTypes(st, null), null);
}

/** Validates a `(xif-unit <index> <t21-p>)` producer boundary item. */
function xaXaoT21UnitOkP(it) {
  return (
    pairp(tail(it)) &&
    (
      pairp(tail(tail(it))) &&
      (
        al_bool((tail(tail(tail(it))) === null)) &&
        (
          numberp(nth(1n, it)) &&
          (
            al_bool((f64p(nth(1n, it)) === null)) &&
            (al_bool((nth(1n, it) >= 0n)) && (al_eq(nth(2n, it), true) || al_bool((nth(2n, it) === null))))
          )
        )
      )
    )
  );
}

/** Enforces that a Wave-T21 record belongs to a `(xif-unit <id> t)` producer group. */
function xaXaoT21ChkMarker(need, inGrp, grpId, grpT21) {
  if ((al_truthy(need) && ((inGrp === null) || (grpT21 === null)))) {
    throw new Error(("cross-unit interface of " + ((al_truthy(inGrp) ? grpId : "unknown") + " uses Wave-T21 records without the t21 marker")));
  } else {
    return true;
  }
}

/** Validates one `(xif-meta m)` payload and rejects forged `t21` markers inside a `nil`-boundary group. */
function xaXaoChkMetaItemP(it, inGrp, grpT21) {
  return (
    pairp(tail(it))
      ? (
        (tail(tail(it)) === null)
          ? (() => {
            const m = nth(1n, it);
            return (
              pairp(m)
                ? (
                  symbolp(head(m))
                    ? (() => {
                      const mh = stringDowncase(al_str(head(m)));
                      return (
                        (!(al_truthy(inGrp) &&
                          (grpT21 === null) &&
                          al_equal(mh, "__xa_xif_feat") &&
                          al_equal(tail(m), ["t21"])))
                          ? (
                            al_equal(mh, "__xa_struct_meta")
                              ? true
                              : (
                                al_equal(mh, "__xa_data_meta")
                                  ? true
                                  : al_or(
                                    (al_equal(mh, "__xa_data_base") ? xaXaoDbasePinOkP(m) : null),
                                    () => al_or(
                                      (al_equal(mh, "__xa_type_meta") ? xaTaValidMetaP(m) : null),
                                      () => al_or(
                                        (al_equal(mh, "__xa_mod_meta") ? xaModValidMetaP(m) : null),
                                        () => al_or(
                                          (al_truthy(xaTrmpTraitMetaHeadP(mh)) ? xaTrValidMetaP(m) : null),
                                          () => al_or(
                                            (al_equal(mh, "__xa_tgen_meta") ? xaTgxValidMetaP(m) : null),
                                            () => al_or(
                                              (al_equal(mh, "__xa_tgen_none") ? xaTgxValidNoneP(m) : null),
                                              () => al_or(
                                                (al_truthy(xaTrxuMetaP(m)) ? xaTrxuValidMetaP(m) : null),
                                                () => al_or(
                                                  (al_equal(mh, "__xa_newtype_meta") ? xaNteValidMetaP(m) : null),
                                                  () => (
                                                    al_equal(mh, "__xa_xif_feat") &&
                                                    (al_equal(tail(m), ["t15"]) || (al_equal(tail(m), ["t18"]) || al_equal(tail(m), ["t21"])))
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
                          : null
                      );
                    })()
                    : null
                )
                : null
            );
          })()
          : null
      )
      : null
  );
}

/** Group-by-group validator for `xa-xao-chk-ifitems`: checks item shapes, grammar, and per-producer `t21` provenance. */
function xaXaoChkIfitemsGrp(xs, inGrp, grpId, grpT21, seenPre) {
  if ((xs === null)) {
    return true;
  } else if ((!pairp(xs))) {
    throw new Error("Malformed XAO interface items");
  } else {
    const it = head(xs);
    if (al_truthy(xaXifItemKindP(it, "xif-unit"))) {
      if ((xaXaoT21UnitOkP(it) === null)) {
        throw new Error("Malformed XAO interface unit item");
      } else if (al_truthy(seenPre)) {
        throw new Error("Malformed XAO interface items: item before first xif-unit boundary");
      } else {
        return xaXaoChkIfitemsGrp(tail(xs), true, al_str(nth(1n, it)), al_bool((!(nth(2n, it) === null))), null);
      }
    } else if (al_truthy(xaXifItemKindP(it, "xif-meta"))) {
      if (al_truthy(xaXaoChkMetaItemP(it, inGrp, grpT21))) {
        const neutral = xaXifDbasePinItemP(it);
        const _t21 = (
          al_truthy(neutral)
            ? true
            : xaXaoT21ChkMarker(xaXaoT21MetaNeedsP(nth(1n, it)), inGrp, grpId, grpT21)
        );
        return xaXaoChkIfitemsGrp(tail(xs), inGrp, grpId, grpT21, ((al_truthy(inGrp) || al_truthy(neutral)) ? seenPre : true));
      } else {
        throw new Error("Malformed XAO interface meta item");
      }
    } else if (al_truthy(xaXifItemKindP(it, "xif-sig"))) {
      if ((pairp(tail(it)) &&
        pairp(tail(tail(it))) &&
        pairp(tail(tail(tail(it)))) &&
        (tail(tail(tail(tail(it)))) === null) &&
        stringp(nth(1n, it)) &&
        numberp(nth(2n, it)) &&
        al_truthy((() => {
          const st = nth(3n, it);
          return (
            pairp(st)
              ? (
                symbolp(head(st))
                  ? (
                    al_truthy((() => {
                      const sh = stringDowncase(al_str(head(st)));
                      return (al_equal(sh, "def") || al_equal(sh, "defun"));
                    })())
                      ? (
                        pairp(tail(st))
                          ? (
                            pairp(tail(tail(st)))
                              ? (() => {
                                const hdn = xaDefHdrName(nth(1n, st));
                                return (symbolp(hdn) && al_equal(stringDowncase(al_str(hdn)), stringDowncase(nth(1n, it))));
                              })()
                              : null
                          )
                          : null
                      )
                      : null
                  )
                  : null
              )
              : null
          );
        })()))) {
        const _t21 = xaXaoT21ChkMarker(xaXaoT21StubNeedsP(nth(3n, it)), inGrp, grpId, grpT21);
        return xaXaoChkIfitemsGrp(tail(xs), inGrp, grpId, grpT21, (al_truthy(inGrp) ? seenPre : true));
      } else {
        throw new Error("Malformed XAO interface sig item");
      }
    } else if (al_truthy(xaXifItemKindP(it, "xif-ustd"))) {
      if ((pairp(tail(it)) &&
        (tail(tail(it)) === null) &&
        stringp(nth(1n, it)) &&
        (al_len(nth(1n, it)) > 0n))) {
        return xaXaoChkIfitemsGrp(tail(xs), inGrp, grpId, grpT21, seenPre);
      } else {
        throw new Error("Malformed XAO interface ustd item");
      }
    } else {
      throw new Error("Unknown XAO interface item");
    }
  }
}

/** Validate that every XAO interface item is a well-formed `(xif-unit ...)`, `(xif-meta ...)`, `(xif-sig ...)`, or `(xif-ustd ...)` tuple. */
function xaXaoChkIfitems(xs) {
  return xaXaoChkIfitemsGrp(xs, null, null, null, null);
}

/** Drops `(xif-unit ...)` boundary items after group validation so downstream consumers see one flat item list. */
function xaXaoDropUnitItems(xs, acc) {
  if ((xs === null)) {
    return reverse(acc);
  } else if (al_truthy(xaXifItemKindP(head(xs), "xif-unit"))) {
    return xaXaoDropUnitItems(tail(xs), acc);
  } else {
    return xaXaoDropUnitItems(tail(xs), cons(head(xs), acc));
  }
}

/** Validate and unpack `(externs-alist [interface-items])`, failing closed on trailing forms or malformed items. */
function xaXaoUnpackExtforms(extforms) {
  if ((extforms === null)) {
    return cons(null, null);
  } else if ((!pairp(extforms))) {
    throw new Error("Malformed XAO extforms");
  } else if ((tail(extforms) === null)) {
    const _ok = xaXaoChkExtalist(head(extforms));
    return cons(head(extforms), null);
  } else if ((pairp(tail(extforms)) && (tail(tail(extforms)) === null))) {
    const _ok1 = xaXaoChkExtalist(head(extforms));
    const rawItems = head(tail(extforms));
    const _ok2 = xaXaoChkIfitems(rawItems);
    const items = xaXaoAbiEntryStaleRebuild(xaNteItems(rawItems));
    const _t18 = xaTrefChkItemsT18(items, null, null);
    return cons(head(extforms), items);
  } else {
    throw new Error("Malformed XAO extforms: unexpected trailing forms");
  }
}

/** Format AArch64 `(tag offset sym)` relocations as `XAO1` text lines. */
function xaXaoFmtRelsA64(rels, acc) {
  if ((rels === null)) {
    return acc;
  } else {
    const r = head(rels);
    const ln = xaCat5(nth(0n, r), " ", al_str(nth(1n, r)), " ", (xaXaoEsc(nth(2n, r)) + "\n"));
    return xaXaoFmtRelsA64(tail(rels), cons(ln, acc));
  }
}

/** Serialize an AArch64 compiled object (with `ARCH aarch64` header) into `XAO1` text format. */
function xaXaoFormatA64(objid, initsym, tres, gres, mres, cres, expnames, mod, userTextEnd) {
  const a0 = cons(xaCat3("XAO1 ", objid, "\n"), null);
  const a0a = cons("ARCH aarch64\n", a0);
  const a1 = cons(xaCat3("INIT ", initsym, "\n"), a0a);
  const a2 = cons(xaCat3("TEXT_LEN ", al_str(head(tres)), "\n"), a1);
  const a3 = cons(xaCat3("TEXT_HEX ", nth(1n, tres), "\n"), a2);
  const a4 = xaXaoFmtDefs("TEXT_DEF", nth(2n, tres), a3);
  const a5 = xaXaoFmtRelsA64(nth(3n, tres), a4);
  const a6 = cons(xaCat3("GDATA_LEN ", al_str(head(gres)), "\n"), a5);
  const a7 = cons(xaCat3("GDATA_HEX ", nth(1n, gres), "\n"), a6);
  const a8 = xaXaoFmtDefs("GDATA_DEF", nth(2n, gres), a7);
  const a8b = cons(xaCat3("MDATA_LEN ", al_str(head(mres)), "\n"), a8);
  const a8c = cons(xaCat3("MDATA_HEX ", nth(1n, mres), "\n"), a8b);
  const a8d = xaXaoFmtDefs("MDATA_DEF", nth(2n, mres), a8c);
  const a9 = cons(xaCat3("CDATA_LEN ", al_str(head(cres)), "\n"), a8d);
  const a10 = cons(xaCat3("CDATA_HEX ", nth(1n, cres), "\n"), a9);
  const a11 = xaXaoFmtDefs("CDATA_DEF", nth(2n, cres), a10);
  const a12 = xaXaoFmtRels("CDATA_REL64", nth(3n, cres), a11);
  const a13 = xaXaoFmtExports(expnames, mod, a12);
  const a13b = xaXaoFmtBtblFuns(xaCmodXcmfunord(mod), mod, a13);
  const a13c = xaXaoFmtBtblLams(xaCmodXcmdata(mod), mod, a13b);
  const a13d = xaXaoFmtUserTextEnd(userTextEnd, a13c);
  const pubs = xaShakeCollectPub(xaCmodXcmfunord(mod), xaCmodXcmlocals(mod), null);
  const __th_1 = a13d;
  const __th_2 = xaXaoFmtUniqExports(pubs, xaCmodUtbl(mod), __th_1);
  const __th_3 = xaXaoFmtUniqChecked(mod, __th_2);
  const __th_4 = xaBorFmtXao(pubs, mod, __th_3);
  const __th_5 = xaTrmpFmtCapGid(pubs, mod, objid, __th_4);
  const __th_6 = xaXaoFmtCapChecked(mod, __th_5);
  const __th_7 = xaXaoFmtGlobFlag(mod, " ?xe ", "EFF_ESCAPE 1\n", __th_6);
  const __th_8 = xaXaoFmtGlobFlag(mod, " ?xi ", "PURE_IND_CALL 1\n", __th_7);
  const __th_9 = cons("END\n", __th_8);
  return xaJoinRev(__th_9);
}

/**
 * Extract the declared return counts (including single-value `-> T`) from sibling `xif-sig` interface stubs (expanding
 * `alias-metas` first) so AIR lowering knows extern arities; a stub without `->` records nothing (its count stays unknown).
 */
function xaXaoA64MvRetMap(items, aliasMetas, acc) {
  if ((items === null)) {
    return acc;
  } else {
    const it = head(items);
    if (al_truthy(xaXifItemKindP(it, "xif-sig"))) {
      const nm = stringDowncase(nth(1n, it));
      const stub0 = nth(3n, it);
      const stub = (
        (aliasMetas === null)
          ? stub0
          : (() => {
            const ex = xaExpandTypeAliasesIf([stub0], aliasMetas);
            if (pairp(ex)) {
              return head(ex);
            } else {
              return stub0;
            }
          })()
      );
      const sig = xaSplitDefunSig(tail(tail(tail(stub))));
      const rawret = (al_truthy(head(sig)) ? nth(1n, sig) : null);
      const rc = (al_truthy(head(sig)) ? xaAirLRetCountFromType(rawret) : 1n);
      const sname = ((pairp(tail(stub)) && symbolp(nth(1n, stub))) ? stringDowncase(al_str(nth(1n, stub))) : nm);
      const acc1 = (al_truthy(head(sig)) ? xaSbPut(nm, rc, acc) : acc);
      const acc2 = ((al_truthy(head(sig)) && (!(al_equal(sname, nm)))) ? xaSbPut(sname, rc, acc1) : acc1);
      return xaXaoA64MvRetMap(tail(items), aliasMetas, acc2);
    } else {
      return xaXaoA64MvRetMap(tail(items), aliasMetas, acc);
    }
  }
}

/**
 * Build the extern `(arity retcnt capmask)` signature table consumed by AIR lowering. An extern without a declared
 * return count (an untyped sibling whose inferred `values` arity is not exported) is dynamic (-1): its callers receive
 * through the MV marker exactly as for `funcall`, so a cross-unit `bind` sees every value a whole-program build does.
 */
function xaXaoA64ExtSigsLoop(extlist, localSet, mvRetMap, acc) {
  if ((extlist === null)) {
    return acc;
  } else {
    const ent = head(extlist);
    const sym_2 = head(ent);
    const raw = tail(ent);
    const ar = (pairp(raw) ? head(raw) : raw);
    const rest = (pairp(raw) ? tail(raw) : 0n);
    const crest = (pairp(rest) ? tail(rest) : 0n);
    const cmask0 = (pairp(crest) ? head(crest) : crest);
    const cmask = (numberp(cmask0) ? cmask0 : 0n);
    const nm = xaXaoExtName(sym_2);
    if ((!(xaSbGet(nm, localSet) === null))) {
      return xaXaoA64ExtSigsLoop(tail(extlist), localSet, mvRetMap, acc);
    } else {
      const mvh = xaSbGet(nm, mvRetMap);
      const rc = ((mvh === null) ? -1n : tail(mvh));
      return xaXaoA64ExtSigsLoop(tail(extlist), localSet, mvRetMap, xaSbPut(nm, [ar, rc, cmask], acc));
    }
  }
}

/** Map external sibling function names to their cross-object `xfn:<name>` and `xclo:<name>` labels. */
function xaXaoA64ExtLblsLoop(extlist, localSet, acc) {
  if ((extlist === null)) {
    return acc;
  } else {
    const ent = head(extlist);
    const sym_2 = head(ent);
    const raw = tail(ent);
    const ar = (pairp(raw) ? head(raw) : raw);
    const nm = xaXaoExtName(sym_2);
    if ((!(xaSbGet(nm, localSet) === null))) {
      return xaXaoA64ExtLblsLoop(tail(extlist), localSet, acc);
    } else {
      return xaXaoA64ExtLblsLoop(tail(extlist), localSet, xaSbPut(nm, [("xfn:" + nm), ("xclo:" + nm), ar], acc));
    }
  }
}

/** Overlay local module function labels on top of the extern label map so local definitions shadow externs. */
/** @template Tk, Tv @param {readonly Tk[]} keys @param {ReadonlyMap<Tk, Tv>} src @param {ReadonlyMap<Tk, Tv>} dst @returns {ReadonlyMap<Tk, Tv>} */
function xaXaoA64OverlayMap(keys, src, dst) {
  if ((keys === null)) {
    return dst;
  } else {
    const k = head(keys);
    const h = xaSbGet(k, src);
    return xaXaoA64OverlayMap(tail(keys), src, ((h === null) ? dst : xaSbPut(k, tail(h), dst)));
  }
}

/** Emit AArch64 branch trampolines for the five runtime-to-stdlib hooks when building the stdlib object. */
function xaXaoOptHooksA64(localSet, force_2) {
  if ((!(al_truthy(force_2) || (!(xaSbGet("xa-std-parse-lisp", localSet) === null))))) {
    return null;
  } else {
    return [
      [sym("lbl"), "xfn___xa_parse_lisp"],
      [sym("b"), "xfn:xa-std-parse-lisp"],
      [sym("lbl"), "xfn___xa_format_sexp"],
      [sym("b"), "xfn:xa-std-format-sexp"],
      [sym("lbl"), "xfn___xa_format_program"],
      [sym("b"), "xfn:xa-std-format-program"],
      [sym("lbl"), "xfn___xa_sort_keys"],
      [sym("b"), "xfn:xa-std-sort-keys"],
      [sym("lbl"), "xfn___xa_f64_parse"],
      [sym("b"), "xfn:xa-std-f64-parse"]
    ];
  }
}

/** Compile AArch64 XAO functions sequentially for verified builds or below 32 functions, else via 8-way `pmap-vec`. */
// local
function xaAirXaoA64CompilePar(funcs, modData, fnLblMap, dataMap, cmod, checkP) {
  if ((al_truthy(checkP) || (xaListLen(funcs) < 32n))) {
    return xaBeA64CompileModLoopOpts(funcs, fnLblMap, dataMap, cmod, null, checkP, null);
  } else {
    const cmodp = ((modData === null) ? cmod : xaAirPreinternDataLoop(modData, cmod));
    return xaBeA64CompileModPar(funcs, fnLblMap, dataMap, cmodp, null, checkP);
  }
}

/** Compile one AArch64 incremental module through AIR lowering and AArch64 codegen into `XAO1` or `XAO7`. */
/** @caps (!jit !io !try) */
function xaCompileXaoA64CoreFmt(forms0, objid, extalist, forcehooks, ifitems, xao7P, xmeP) {
  const ifm = xaXifPickItemMetas(ifitems, null);
  const unit = xaNtUnit(forms0, xmeP);
  const mforms = xaExpandProgramIf(head(unit), ifm);
  const privmap = xaModUnitPrivmap(head(unit), ifm, tail(unit));
  const _pchk = xaCheckPureSyntax(mforms);
  const noTc = xaCliNoTypecheckP();
  const strictTc = (al_equal(objid, "std_") ? null : xaCliStrictTypesP());
  const o2 = xaCliO2P();
  const mod0a = xaCmodNew();
  const cflags = ((al_truthy(noTc) || al_truthy(strictTc)) ? xaCflagsWithTc(null, noTc, strictTc) : null);
  const mod0b = (
    (al_truthy(o2) || al_truthy(noTc) || al_truthy(strictTc))
      ? xaCmodUpd(mod0a, _o2, [o2, null, null, cflags])
      : mod0a
  );
  const mod0 = xaBeA64CmodWithDotprod(
    xaBeA64CmodWithLse(xaXaoCmodFpContract(xaCmodUpd(mod0b, _objpfx, objid)), xaBeA64CliLseP()),
    xaBeA64CliDotprodP()
  );
  const mod0e = xaXaoSeedExterns(extalist, mod0);
  const mod1a = xaXifScanUnit(mforms, objid, xaTgxExtItems(ifitems), ifm, privmap, mod0e);
  const _ffi = xaFfiValidateMod(mod1a);
  const genRefs = xaXaoGenStdRefs(xaCmodXcmfuns(mod1a));
  const mod1 = xaRstlLowerCmod(xaXaoSeedGenRefs(genRefs, mod1a));
  const mod1u = xaCheckUniqueMod(xaCheckFnCapsMod(mod1, null));
  const mod1s0 = xaShakeMod(xaTrmKeepImpls(mod1u), null);
  const mod1s = (
    al_eq(xaCmodXcmfunord(mod1s0), xaCmodXcmfunord(mod1u))
      ? mod1s0
      : xaCheckFnCapsMod(mod1s0, null)
  );
  const mod1f = xaInferFixparams(mod1s);
  const mres0 = (al_truthy(o2) ? xaO2MresBuild(xaCmodXcmfunord(mod1f), xaCmodXcmfuns(mod1f), null) : null);
  const mod1ty0 = (al_truthy(o2) ? xaAirPrepCmodCanonTail(mod1f, mres0, true) : xaInferTypesMod(mod1f));
  const mod1ty = xaXaoEtaWrapEffpolyMod(mod1ty0);
  const localSet = xaBuildNameSet(xaCmodXcmfunord(mod1ty), null);
  const extalist1 = xaXaoGenRefExterns(genRefs, localSet, extalist);
  const aliasMetas = xaAppendFast(ifm, xaTaOwnMetas(mforms, ifm));
  const mvRetMap = xaXaoA64MvRetMap(xaTgxExtItems(ifitems), aliasMetas, new Map());
  const extSigs = xaXaoA64ExtSigsLoop(extalist1, localSet, mvRetMap, new Map());
  const fnLblMapExt = xaXaoA64ExtLblsLoop(extalist1, localSet, new Map());
  const topFn = xaAirPickTopFnPfx(xaCmodXcmfuns(mod1ty), fnLblMapExt, ("xa_top_" + objid), 0n);
  const lr = xaAirLLowerModCmodOpts(mod1ty, topFn, [("xao_" + objid), true, extSigs]);
  const hmod = (al_truthy(xaAirErrP(lr)) ? (() => { throw new Error(tail(lr)); })() : tail(lr));
  const modData = xaAirModData(hmod);
  const fnLblMapLoc = xaAirBuildFnLblMap(mod1ty, topFn);
  const fnLblMap0 = xaXaoA64OverlayMap(mapKeys(fnLblMapLoc), fnLblMapLoc, fnLblMapExt);
  const dataMap = xaBeA64BuildDataMapLoop(modData, new Map());
  const lmod = xaAirOptCompileHmod(null, hmod);
  const verifyIr = xaCliVerifyIrP();
  const _verify = (
    al_truthy(verifyIr)
      ? xaAirM4bRequireVerified(xaAirVerifyModExtOpts(lmod, null, extSigs))
      : true
  );
  const lfuncs = xaAirModFuncs(lmod);
  const fnLblMap = xaAirRegLiftedLamsPfxLoop(lfuncs, fnLblMap0, objid, 0n);
  const lamDacc = xaAirEmitLamClosLoop(lfuncs, fnLblMap, topFn, xaCmodXcmfuns(mod1ty), xaCmodXcmdata(mod1ty));
  const cmod0b = xaBeA64CmodSetData(mod1ty, lamDacc);
  const fSp = xaAirSplitTopFn(lfuncs, topFn, xaCmodXcmfuns(cmod0b), null, null);
  const uRes = xaAirXaoA64CompilePar(head(fSp), modData, fnLblMap, dataMap, cmod0b, verifyIr);
  const uPl = (al_truthy(xaAirErrP(uRes)) ? (() => { throw new Error(tail(uRes)); })() : tail(uRes));
  const uIrs = nth(0n, uPl);
  const cmod0c1 = xaBeA64CmodResetCode(nth(1n, uPl));
  const tRes = (
    (tail(fSp) === null)
      ? xaAirOk([null, cmod0c1])
      : xaAirXaoA64CompilePar(tail(fSp), modData, fnLblMap, dataMap, cmod0c1, verifyIr)
  );
  const tPl = (al_truthy(xaAirErrP(tRes)) ? (() => { throw new Error(tail(tRes)); })() : tail(tRes));
  const tIrs = nth(0n, tPl);
  const cmod0c = xaBeA64CmodResetCode(nth(1n, tPl));
  const hookIr = xaXaoOptHooksA64(localSet, forcehooks);
  const initlbl = ("xa_init_" + objid);
  const ipr = xaBeA64InitProgramIrAs(initlbl, true, cmod0c, topFn, fnLblMap);
  const mod5 = head(ipr);
  const initIr = tail(ipr);
  const btEndLbl = (objid + "xbt_end");
  const codeForms = reverse(
    xaRevPrepend(
      initIr,
      xaRevPrepend(
        hookIr,
        xaBeA64FlattenIrs(tIrs, cons([sym("lbl"), btEndLbl], xaBeA64FlattenIrs(uIrs, null)))
      )
    )
  );
  const tres0 = (al_truthy(xao7P) ? xaBeA64EncTextXaoBin(codeForms) : xaBeA64EncTextXao(codeForms));
  const utePr = xaXaoExtractUserTextEnd(nth(2n, tres0), btEndLbl, null);
  const userTextEnd = head(utePr);
  const tres = [nth(0n, tres0), nth(1n, tres0), tail(utePr), nth(3n, tres0)];
  const g2 = xaEmitDataBigslots(reverse(xaCmodXcmbigord(mod5)), mod5, null);
  const g3 = xaEmitDataQuoslots(reverse(xaCmodXcmquos(mod5)), mod5, g2);
  const g4 = xaEmitDataSymslots(reverse(xaCmodXcmsymord(mod5)), mod5, g3);
  const ga = xaBeA64X86dataToA64Loop(reverse(g4), null);
  const gres = (al_truthy(xao7P) ? xaBeA64EncDataXaoBin(ga) : xaBeA64EncDataXao(ga));
  const m1 = xaEmitDataGlobs(reverse(xaCmodXcmglobord(mod5)), mod5, null);
  const ma = xaBeA64X86dataToA64Loop(reverse(m1), null);
  const mres = (al_truthy(xao7P) ? xaBeA64EncDataXaoBin(ma) : xaBeA64EncDataXao(ma));
  const c1 = xaEmitDataSymstrs(reverse(xaCmodXcmsymord(mod5)), mod5, null);
  const c2 = xaEmitDataBigstrs(reverse(xaCmodXcmbigord(mod5)), mod5, c1);
  const c3 = xaEmitDataStrs(reverse(xaCmodXcmstrord(mod5)), mod5, c2);
  const c4 = xaRevPrepend(reverse(xaCmodXcmdata(mod5)), c3);
  const c5 = xaEmitDataFnclos(xaCmodXcmfunord(mod5), mod5, c4);
  const ca = xaBeA64X86dataToA64Loop(reverse(c5), null);
  const cres = (al_truthy(xao7P) ? xaBeA64EncDataXaoBin(ca) : xaBeA64EncDataXao(ca));
  const expnames = xaExportNamesFor(mod5);
  return xaXaoAbiDescEmit(mod5, lmod, xao7P, (
    al_truthy(xao7P)
      ? xaXao7Format(objid, initlbl, null, tres, gres, mres, cres, expnames, mod5, true, userTextEnd)
      : xaXaoFormatA64(objid, initlbl, tres, gres, mres, cres, expnames, mod5, userTextEnd)
  ));
}

/** Compile one AArch64 module into `XAO1` text format. */
/** @caps (!jit !io !try) */
function xaCompileXaoA64Core(forms0, objid, extalist, forcehooks, ifitems) {
  return xaCompileXaoA64CoreFmt(forms0, objid, extalist, forcehooks, ifitems, null, null);
}

/** Compile one AArch64 module into `XAO7` binary format. */
/** @caps (!jit !io !try) */
function xaCompileXao7A64Core(forms0, objid, extalist, forcehooks, ifitems) {
  return xaCompileXaoA64CoreFmt(forms0, objid, extalist, forcehooks, ifitems, true, null);
}

/** Compile the AIR-based AArch64 runtime (with trampolines and JIT symtab) into `_runtime` `XAO1` or `XAO7`. */
/** @caps (!io !try) */
function xaCompileRtXaoA64Fmt(xao7P) {
  const rtPr = xaAirRtFullModAndLblMap("aarch64");
  const rtMod = head(rtPr);
  const rtFnLblMap = tail(rtPr);
  const cmod0 = xaBeA64CmodWithDotprod(
    xaBeA64CmodWithLse(xaCmodUpd(xaCmodNew(), _objpfx, "_rt_"), xaBeA64CliLseP()),
    xaBeA64CliDotprodP()
  );
  const rtRes = xaBeA64CompileModParOpts(rtMod, rtFnLblMap, cmod0, null, true, null, null);
  const rtPl = (al_truthy(xaAirErrP(rtRes)) ? (() => { throw new Error(tail(rtRes)); })() : tail(rtRes));
  const rtIrs = nth(0n, rtPl);
  const cmod1 = xaBeA64CmodResetCode(nth(1n, rtPl));
  const rtCode = reverse(xaBeA64FlattenIrs(rtIrs, xaRevPrepend(xaBeA64TrampolineIr(), null)));
  const bcloRefs = mapKeys(xaAirRtBcloTable());
  const extraC = xaBeA64X86dataToA64Loop(
    reverse(
      xaRevPrepend(
        reverse(xaCmodXcmdata(cmod1)),
        xaEmitDataStrs(reverse(xaCmodXcmstrord(cmod1)), cmod1, null)
      )
    ),
    null
  );
  const rtData0 = xaAppendFast(xaBeA64RtDataForOpts(bcloRefs, null), extraC);
  const defLbls = (() => {
    const __th_1 = xaSbPut("xa_bss_base", true, new Map());
    const __th_2 = xaBeA64CollectLblsInto(rtCode, __th_1);
    return xaBeA64CollectLblsInto(rtData0, __th_2);
  })();
  const jitSyms = xaAirRtFilterDefinedSyms(xaAirRtJitSymsFrom(rtFnLblMap), defLbls, null);
  const rtData = xaAppendFast(xaBeA64RtDataForOpts(bcloRefs, jitSyms), extraC);
  const tres = (al_truthy(xao7P) ? xaBeA64EncTextXaoBin(rtCode) : xaBeA64EncTextXao(rtCode));
  const gres = [0n, "", null, null];
  const mres = [0n, "", null, null];
  const cres = (al_truthy(xao7P) ? xaBeA64EncDataXaoBin(rtData) : xaBeA64EncDataXao(rtData));
  if (al_truthy(xao7P)) {
    return xaXao7Format("_runtime", null, true, tres, gres, mres, cres, null, xaCmodNew(), true, 0n);
  } else {
    return xaXaoFormatA64("_runtime", "NONE", tres, gres, mres, cres, null, xaCmodNew(), 0n);
  }
}

/** Compile the AArch64 runtime into `XAO1` text format. */
/** @caps (!io !try) */
function xaCompileRtXaoA64() {
  return xaCompileRtXaoA64Fmt(null);
}

/** Compile the AArch64 runtime into `XAO7` binary format. */
/** @caps (!io !try) */
function xaCompileRtXao7A64() {
  return xaCompileRtXaoA64Fmt(true);
}

/** Compile the embedded standard library for AArch64 into a `std_` `XAO1` object. */
/** @caps (!jit !io !try) */
function xaCompileStdlibXaoA64() {
  return xaCompileXaoA64Core(xaStdEmbeddedForms(), "std_", null, true, null);
}

/** Compile the embedded standard library for AArch64 into a `std_` `XAO7` object. */
/** @caps (!jit !io !try) */
function xaCompileStdlibXao7A64() {
  return xaCompileXao7A64Core(xaStdEmbeddedForms(), "std_", null, true, null);
}

/** Public entrypoint compiling user forms and optional extern/interface metadata into an AArch64 `XAO1` object. */
/** @caps (!jit !io !try) */
function xaCompileXaoA64(forms, objid, extforms) {
  const u = xaXaoUnpackExtforms(extforms);
  return xaCompileXaoA64Core(forms, objid, head(u), null, tail(u));
}

/** Public entrypoint compiling user forms and optional extern/interface metadata into an AArch64 `XAO7` object. */
/** @caps (!jit !io !try) */
function xaCompileXao7A64(forms, objid, extforms) {
  const u = xaXaoUnpackExtforms(extforms);
  return xaCompileXao7A64Core(forms, objid, head(u), null, tail(u));
}

/**
 * `--fp-contract=fast|off` value after the compiler's `--` delimiter, "fast" or "off", or nil when absent (also in
 * Stage-0, where sys-argv is unavailable).
 */
/** @caps (!io !try) */
function xaCliFpContract() {
  const r = xaTry(
    (() => {
      return sysArgv();
    })
  );
  if ((al_eq(al_at(r, 0n), sym("ok")) && pairp(al_at(r, 1n)))) {
    return xaCliFpContractLoop(xaObjCliAfterDd(tail(al_at(r, 1n))), null);
  } else {
    return null;
  }
}

/** Last `--fp-contract=` value among the delimited driver flags `av`, or `v`. */
function xaCliFpContractLoop(av, v) {
  if ((av === null)) {
    return v;
  } else if (al_equal(head(av), "--fp-contract=fast")) {
    return xaCliFpContractLoop(tail(av), "fast");
  } else if (al_equal(head(av), "--fp-contract=off")) {
    return xaCliFpContractLoop(tail(av), "off");
  } else {
    return xaCliFpContractLoop(tail(av), v);
  }
}

/**
 * Cache-key and cmod record component of the float-contraction mode: "" for the default (off), so every existing key
 * and object stays byte-identical, else `fp-contract=fast` (alien-link adds the same text as its `+fp-contract=fast`
 * build-mode suffix, which keys the XAO cache).
 */
function xaXaoFpContractKey(mode) {
  if (al_equal(mode, "fast")) {
    return "fp-contract=fast";
  } else {
    return "";
  }
}

/** Apply explicit float-contraction mode (`"fast"` or `"off"`, nil falls back to `xa-cli-fp-contract`) to `cmod`. */
/** @caps (!io !try) */
function xaXaoCmodFpContractMode(cmod, mode) {
  const eff = (stringp(mode) ? mode : xaCliFpContract());
  const k = xaXaoFpContractKey(eff);
  if (al_equal(k, "")) {
    return cmod;
  } else {
    return xaCmodSetCflags(cmod, xaXaoCflagsPut11(xaCmodCflags(cmod), 0n, k, null));
  }
}

/**
 * XAO unit module `cmod` carrying the `--fp-contract` key as slot 11 of its compiler flags (read back by
 * xa-cmod-fp-contract-key); the default (off) returns `cmod` itself, so every object stays byte-identical.
 */
/** @caps (!io !try) */
function xaXaoCmodFpContract(cmod) {
  return xaXaoCmodFpContractMode(cmod, null);
}

/** Compiler flags `cf` padded with nil to 11 slots, then `k` as slot 11 (any later slots are dropped). */
function xaXaoCflagsPut11(cf, i, k, acc) {
  if ((i === 11n)) {
    return reverse(cons(k, acc));
  } else {
    return xaXaoCflagsPut11((pairp(cf) ? tail(cf) : null), al_wrap((i + 1n)), k, cons((pairp(cf) ? head(cf) : null), acc));
  }
}

/** Float-contraction key a module was compiled under: `fp-contract=fast`, or "" for the default (off). */
function xaCmodFpContractKey(cmod) {
  const k = xaNthSafe(11n, xaCmodCflags(cmod));
  if (stringp(k)) {
    return k;
  } else {
    return "";
  }
}

/**
 * Formatted XAO object `obj` (XAO1 text or XAO7 bytes per `xao7-p`) extended with the `(abi-desc ...)` records of the
 * finalized guard-eliding workers of `lmod`, through B's xa-air-dual-abi-desc; returns `obj` itself while none exist.
 */
function xaXaoAbiDescEmit(cmod, lmod, xao7P, obj) {
  return xaAirDualAbiDesc(cmod, lmod, xao7P, obj);
}

/**
 * Interface items an XAO unit compiles against, after C's stale-record check (src/xa_comp_mod_iface.aln) drops every
 * XIF1 `abi-entry` record that went stale, so the importer is rebuilt once with the record disabled; the stub keeps all.
 */
function xaXaoAbiEntryStaleRebuild(items) {
  return xaXifAbiEntryStaleItems(items);
}

/** Verify that `s` is a valid 64-character lowercase hexadecimal digest. */
function xaMcHex64Loop(s, i) {
  if ((i >= 64n)) {
    return true;
  } else {
    const c = al_at(s, i);
    if ((((c >= 48n) && (c <= 57n)) || ((c >= 97n) && (c <= 102n)))) {
      return xaMcHex64Loop(s, al_wrap((i + 1n)));
    } else {
      return null;
    }
  }
}

/** Return true when `s` is a 64-char lowercase hex string (verified compiler fingerprint). */
function xaMcValidFpP(s) {
  return (stringp(s) ? ((al_len(s) === 64n) ? xaMcHex64Loop(s, 0n) : null) : null);
}

/** Verify that `mc-dir` is a private, searchable mode-0700 non-symlink directory. */
/** @caps (!fs-ro !try) */
function xaMcDirSafeP(mcDir) {
  const r = xaTry(
    (() => {
      const st = sysLstat(mcDir);
      return (
        pairp(st)
          ? (
            al_truthy(nth(3n, st))
              ? (al_bool(((nth(2n, st) & 4095n) === 448n)) && pairp(sysLstat((mcDir + "/."))))
              : null
          )
          : null
      );
    })
  );
  return (al_eq(al_at(r, 0n), sym("ok")) && al_bool((!(al_at(r, 1n) === null))));
}

/** Read a random kernel UUID for unpredictable private temp filenames, or nil if unavailable. */
/** @caps (!fs-ro !try) */
function xaMcRandUuid() {
  const r = xaTry(
    (() => {
      return readFile("/proc/sys/kernel/random/uuid");
    })
  );
  if ((al_eq(al_at(r, 0n), sym("ok")) && stringp(al_at(r, 1n)) && (al_len(al_at(r, 1n)) >= 36n))) {
    return al_sub((al_at(r, 1n)), 0n, 36n);
  } else {
    return null;
  }
}

/** Read and verify a private 0600 `ALNMC2` cache entry bound to `key`; returns `(hit . forms)` or nil. */
/** @caps (!fs-ro !try) */
function xaModcacheRead(path, key) {
  const sr = xaTry(
    (() => {
      return sysLstat(path);
    })
  );
  if ((!(al_eq(al_at(sr, 0n), sym("ok")) &&
    pairp(al_at(sr, 1n)) &&
    (nth(2n, al_at(sr, 1n)) === 33152n) &&
    (head(al_at(sr, 1n)) <= 33554432n)))) {
    return null;
  } else {
    const r = xaTry(
      (() => {
        return readFile(path);
      })
    );
    if ((!(al_eq(al_at(r, 0n), sym("ok")) && stringp(al_at(r, 1n))))) {
      return null;
    } else {
      const raw = al_at(r, 1n);
      const n = al_len(raw);
      if (((n < 74n) || (!(al_equal(al_sub(raw, 0n, 7n), "ALNMC2\n"))) || (!(al_at(raw, 71n) === 10n)))) {
        return null;
      } else {
        const csum = al_sub(raw, 7n, 71n);
        const payload = al_sub(raw, 72n, n);
        const want = xaXifSha256Hex(("ALNMC2-SUM\n" + (key + ("\n" + payload))));
        if ((!(al_equal(want, csum)))) {
          return null;
        } else {
          const pr = xaStdParseLispTry(payload);
          if ((al_eq(al_at(pr, 0n), sym("ok")) && pairp(al_at(pr, 1n)) && (tail(al_at(pr, 1n)) === null))) {
            return cons(sym("hit"), head(al_at(pr, 1n)));
          } else {
            return null;
          }
        }
      }
    }
  }
}

/** Atomically write a key-bound mode-0600 `ALNMC2` cache entry via random UUID temp inside private `mc-dir`. */
/** @caps (!fs !exec !try) */
function xaModcacheWrite(mcDir, path, key, payload) {
  const id = xaMcRandUuid();
  if ((id === null)) {
    return null;
  } else {
    const csum = xaXifSha256Hex(("ALNMC2-SUM\n" + (key + ("\n" + payload))));
    const body = ("ALNMC2\n" + (csum + ("\n" + payload)));
    const tmp = (mcDir + ("/.tmp." + (id + ".mc2")));
    const wr = xaTry(
      (() => {
        const r = sysExec(
          ["/bin/sh", "-c", "umask 077; cat > \"$1\" && mv -f -- \"$1\" \"$2\"", "_", tmp, path],
          body
        );
        return al_bool((head(r) === 0n));
      })
    );
    if ((al_eq(al_at(wr, 0n), sym("ok")) && al_truthy(al_at(wr, 1n)))) {
      return true;
    } else {
      xaTry(
        (() => {
          return sysUnlink(tmp);
        })
      );
      return null;
    }
  }
}

/** Scan a vector's elements onto the explicit non-finite `f64` check worklist. */
// local
function xaMcPushVec(v, i, n, stk) {
  if ((i >= n)) {
    return stk;
  } else {
    return xaMcPushVec(v, al_wrap((i + 1n)), n, cons(al_vec_ref(v, i), stk));
  }
}

/** Return true if `stk` contains any non-finite `f64` (`+Inf`, `-Inf`, `NaN`) that `xa-std-format-sexp` cannot round-trip. */
// local
function xaMcNonfiniteF64P(stk) {
  if ((stk === null)) {
    return null;
  } else {
    const x = head(stk);
    const rem = tail(stk);
    if (f64p(x)) {
      if (((x - x) === f64_2(0n))) {
        return xaMcNonfiniteF64P(rem);
      } else {
        return true;
      }
    } else if (pairp(x)) {
      return xaMcNonfiniteF64P(cons(head(x), cons(tail(x), rem)));
    } else if (vecp(x)) {
      return xaMcNonfiniteF64P(xaMcPushVec(x, 0n, al_len(x), rem));
    } else {
      return xaMcNonfiniteF64P(rem);
    }
  }
}

/** Read parsed forms for one file `fpath`, using the SHA-256 content-addressed cache under `mc-dir`. */
/** @caps (!fs !exec !try) */
function xaModcacheReadFormsFile(mcDir, compFp, fpath) {
  const raw = readFile(fpath);
  const srcH = xaXifSha256Hex(raw);
  const key = xaXifSha256Hex(("ALNMC2-FORMS\n" + (compFp + ("\n" + (al_str(al_len(raw)) + ("\n" + srcH))))));
  const cpath = (mcDir + ("/pf_" + (key + ".mc2")));
  const hit = xaModcacheRead(cpath, key);
  if ((pairp(hit) && al_eq(head(hit), sym("hit")))) {
    return tail(hit);
  } else {
    const forms = xaStdParseLisp(raw);
    if ((xaMcNonfiniteF64P([forms]) === null)) {
      xaModcacheWrite(mcDir, cpath, key, xaStdFormatSexp(forms));
    }
    return forms;
  }
}

/** Read and concatenate parsed forms across `paths`, using the content-addressed `mc-dir` cache per file. */
/** @caps (!fs !exec !try) */
function xaModcacheReadFormsLoop(mcDir, compFp, paths, acc) {
  if ((paths === null)) {
    return acc;
  } else {
    const fs = xaModcacheReadFormsFile(mcDir, compFp, head(paths));
    return xaModcacheReadFormsLoop(mcDir, compFp, tail(paths), xaAppendFast(acc, fs));
  }
}

