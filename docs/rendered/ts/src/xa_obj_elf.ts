// [Alien pure view (ts) | 164 fns, 0 structs | 1 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s: string): symbol => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
const al_str = (x: any): string => (typeof x === "symbol" ? (Symbol.keyFor(x) ?? x.description ?? "") : (x === null ? "nil" : (x === true ? "t" : (x === false ? "nil" : String(x))))); // str: symbols by name, nil/bool as nil/t, integers without n
const al_truthy = (x: any) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)
const al_bool = (x: any): any => (x ? true : null); // Alien predicates return true or null (nil)
const al_or = (a: any, b: any) => (al_truthy(a) ? a : b()); // Alien `or`: first non-nil operand
const al_eq = (a: any, b: any): any => (a === b ? true : null); // eq: identity (numbers by value; returns true or null)
function al_equal(a: any, b: any): any { // equal: structural (NaN != NaN even in shared containers); returns true or null
  if (a === null || typeof a !== "object") return a === b ? true : null;
  if (b === null || typeof b !== "object") return null;
  if (Array.isArray(a) !== Array.isArray(b)) return null;
  if (a instanceof Map && b instanceof Map) return (a.size === b.size && [...a].every(([k, v]) => b.has(k) && al_equal(k, k) === true && al_equal(v, b.get(k)) === true)) ? true : null;
  if (a.constructor !== b.constructor) return null;
  const ka = Object.keys(a), kb = Object.keys(b);
  return (ka.length === kb.length && ka.every((k) => Object.prototype.hasOwnProperty.call(b, k) && al_equal(a[k], b[k]) === true)) ? true : null;
}
function al_bytes(s: any): any { // UTF-8 bytes of a string; a lone surrogate U+DC80..U+DCFF stands for the raw byte 0x80..0xFF
  const out: number[] = [];
  for (const ch of s) {
    const c = ch.codePointAt(0)!;
    if (c >= 0xDC80 && c <= 0xDCFF) out.push(c - 0xDC00);
    else for (const b of new TextEncoder().encode(ch)) out.push(b);
  }
  return Uint8Array.from(out);
}
function al_idx(i: any): number { // integer index (BigInt) -> JS Number for array/string access; a float index is an error as in Alien
  if (typeof i !== "bigint") throw new TypeError("index must be an integer");
  return Number(i);
}
function al_at(v: any, i: any): any { // at: string -> byte code; negative i counts from the end (out of range raises as for vec; a list `at` yields nil)
  if (v === null) return null;
  const b = typeof v === "string" ? al_bytes(v) : v; // strings are byte strings (UTF-8)
  const k = i < 0 ? b.length + al_idx(i) : al_idx(i);
  if (k < 0 || k >= b.length) throw new Error("Index out of bounds");
  return (b instanceof Uint8Array || b instanceof Int32Array) ? BigInt(b[k]) : b[k]; // integer-typed arrays hold Numbers: widen to BigInt
}
function al_len(v: any): any { // len: nil -> 0n, strings are byte strings (UTF-8 byte count), vectors by element count (BigInt)
  if (v === null) return 0n;
  return BigInt(typeof v === "string" ? al_bytes(v).length : (v instanceof Map ? v.size : v.length));
}
function al_sub(s: any, i: any, j: any): any { // sub: byte-string slice. APPROXIMATE: a cut inside a multi-byte character decodes to U+FFFD (JS strings cannot hold raw bytes)
  if (typeof s !== "string") return s.slice(al_idx(i), al_idx(j));
  return new TextDecoder().decode(al_bytes(s).slice(al_idx(i), al_idx(j)));
}
function al_vec_ref(v: any, i: any): any { // negative i counts from the end; out of range is an error
  const k = i < 0 ? v.length + al_idx(i) : al_idx(i);
  if (k < 0 || k >= v.length) throw new Error("Index out of bounds");
  return (v instanceof Uint8Array || v instanceof Int32Array) ? BigInt(v[k]) : v[k]; // integer-typed arrays hold Numbers: widen to BigInt
}
function al_div(a: any, b: any): any { // integers (BigInt): floored division (rounds toward -infinity); f64: true division; mixing is an error
  if (typeof a === "bigint" && typeof b === "bigint") {
    if (b === 0n) throw new Error("division by zero");
    const q = a / b; return (a % b !== 0n && (a < 0n) !== (b < 0n)) ? q - 1n : q;
  }
  if (typeof a === "number" && typeof b === "number") return a / b;
  throw new TypeError("Cannot mix integer and float operands");
}
function al_mod(a: any, b: any): any { // integer floored modulo: result has the sign of b
  if (typeof a !== "bigint" || typeof b !== "bigint") throw new TypeError("mod expects integer operands");
  if (b === 0n) throw new Error("division by zero");
  const m = a % b;
  return (m !== 0n && (m < 0n) !== (b < 0n)) ? m + b : m;
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Construct a unified relocatable object bundle consumed by ELF64 and Mach-O emitters. */
export function xaObjMkBundle(arch: unknown, os: unknown, objFmt: unknown, libP: unknown, libPfx: unknown, minos: unknown, sdk: unknown, textBytes: unknown, dataBytes: unknown, bssSize: unknown, textRelocs: unknown, dataRelocs: unknown, localDefs: unknown, globalDefs: unknown, extSyms: unknown): unknown {
  return [
    arch,
    os,
    objFmt,
    libP,
    libPfx,
    minos,
    sdk,
    textBytes,
    dataBytes,
    bssSize,
    textRelocs,
    dataRelocs,
    localDefs,
    globalDefs,
    extSyms
  ];
}

/** Accessors for ObjBundle fields (arch..ext-syms). */
export function xaObjBArch(b: unknown): unknown {
  return nth(0n, b);
}

/** Return the OS name string ("linux", "darwin", "ios", "ios-sim") of an ObjBundle. */
export function xaObjBOs(b: unknown): unknown {
  return nth(1n, b);
}

/** Return the object format string ("elf64" or "macho64") of an ObjBundle. */
export function xaObjBFmt(b: unknown): unknown {
  return nth(2n, b);
}

/** Return non-nil when the ObjBundle targets library mode (--lib). */
export function xaObjBLibP(b: unknown): unknown {
  return nth(3n, b);
}

/** Return the --lib-prefix string for lifecycle symbol exports. */
export function xaObjBLibPfx(b: unknown): unknown {
  return nth(4n, b);
}

/** Return the packed Apple minos version (major<<16 | minor<<8 | patch) or 0. */
export function xaObjBMinos(b: unknown): unknown {
  return nth(5n, b);
}

/** Return the packed Apple sdk version (major<<16 | minor<<8 | patch) or 0. */
export function xaObjBSdk(b: unknown): unknown {
  return nth(6n, b);
}

/** Return the raw .text byte list/vector of an ObjBundle. */
export function xaObjBText(b: unknown): unknown {
  return nth(7n, b);
}

/** Return the raw .data byte list/vector of an ObjBundle. */
export function xaObjBData(b: unknown): unknown {
  return nth(8n, b);
}

/** Return the .bss byte size of an ObjBundle. */
export function xaObjBBss(b: unknown): unknown {
  return nth(9n, b);
}

/** Return the list of text-section relocation descriptors. */
export function xaObjBTrelocs(b: unknown): unknown {
  return nth(10n, b);
}

/** Return the list of data-section 64-bit pointer relocation descriptors. */
export function xaObjBDrelocs(b: unknown): unknown {
  return nth(11n, b);
}

/** Return the list of local symbol definitions (required for every internal reloc target). */
export function xaObjBLocals(b: unknown): unknown {
  return nth(12n, b);
}

/** Return the list of global exported symbol definitions (unprefixed logical C names). */
export function xaObjBGlobals(b: unknown): unknown {
  return nth(13n, b);
}

/** Return the deduplicated list of external undefined C symbol names (unprefixed). */
export function xaObjBExts(b: unknown): unknown {
  return nth(14n, b);
}

/** Construct one .text relocation record: (off kind sym-kind sym-name addend next-off). */
export function xaObjMkTreloc(off: unknown, kind: unknown, symKind: unknown, symName: unknown, addend: unknown, nextOff: unknown): unknown {
  return [off, kind, symKind, symName, addend, nextOff];
}

/** Return the byte offset inside .text of a text relocation record. */
export function xaObjTrOff(r: unknown): unknown {
  return head(r);
}

/** Return the relocation kind symbol (x64-plt32, x64-pc32, a64-call26, a64-adrp, etc.). */
export function xaObjTrKind(r: unknown): unknown {
  return head(tail(r));
}

/** Return the target section/binding symbol (ext, text, data, bss). */
export function xaObjTrSkind(r: unknown): unknown {
  return head(tail(tail(r)));
}

/** Return the logical target symbol name string. */
export function xaObjTrSname(r: unknown): unknown {
  return head(tail(tail(tail(r))));
}

/** Return the signed byte addend of a text relocation record. */
export function xaObjTrAddend(r: unknown): unknown {
  return head(tail(tail(tail(tail(r)))));
}

/** Return the byte offset of the instruction immediately following this relocation. */
export function xaObjTrNextoff(r: unknown): unknown {
  return head(tail(tail(tail(tail(tail(r))))));
}

/** Construct one .data 64-bit pointer relocation record: (off sym-kind sym-name addend). */
export function xaObjMkDreloc(off: unknown, symKind: unknown, symName: unknown, addend: unknown): unknown {
  return [off, symKind, symName, addend];
}

/** Return the byte offset inside .data of a data relocation record. */
export function xaObjDrOff(r: unknown): unknown {
  return head(r);
}

/** Return the target section/binding symbol (ext, text, data, bss). */
export function xaObjDrSkind(r: unknown): unknown {
  return head(tail(r));
}

/** Return the logical target symbol name string. */
export function xaObjDrSname(r: unknown): unknown {
  return head(tail(tail(r)));
}

/** Return the signed byte addend of a data relocation record. */
export function xaObjDrAddend(r: unknown): unknown {
  return head(tail(tail(tail(r))));
}

/** Construct one symbol definition record: (name sec off size kind). */
export function xaObjMkSym(name: unknown, sec: unknown, off: unknown, size: unknown, kind: unknown): unknown {
  return [name, sec, off, size, kind];
}

/** Return the symbol name string of a symbol definition record. */
export function xaObjSymName(s: unknown): unknown {
  return head(s);
}

/** Return the section symbol (text, data, bss) of a symbol definition record. */
export function xaObjSymSec(s: unknown): unknown {
  return head(tail(s));
}

/** Return the section-relative byte offset of a symbol definition record. */
export function xaObjSymOff(s: unknown): unknown {
  return head(tail(tail(s)));
}

/** Return the byte size of a symbol definition record. */
export function xaObjSymSize(s: unknown): unknown {
  return head(tail(tail(tail(s))));
}

/** Return the symbol kind (func or obj) of a symbol definition record. */
export function xaObjSymKind(s: unknown): unknown {
  return head(tail(tail(tail(tail(s)))));
}

/** Return the optional human-readable display name of a symbol definition record, falling back to its internal name. */
export function xaObjSymDisplayName(s: unknown): unknown {
  const t5 = tail(tail(tail(tail(tail(s)))));
  if (pairp(t5)) {
    return head(t5);
  } else {
    return head(s);
  }
}

/**
 * Map a relocation target label to its object-file symbol name: numeric AIR block labels (catch-return handlers,
 * jump-table arms) become local `.Lxa_blk_<n>` symbols, string labels keep their name.
 */
export function xaObjLblName(lbl: unknown): unknown {
  if (stringp(lbl)) {
    return lbl;
  } else {
    return (".Lxa_blk_" + al_str(lbl));
  }
}

/** Return the section offset recorded for lbl in a label map whose values are offsets or (offset . extra) pairs. */
export function xaObjLblOff(m: unknown, lbl: unknown): unknown {
  const info = (m.get(lbl) ?? null);
  if (pairp(info)) {
    return head(info);
  } else {
    return info;
  }
}

/** Add one local def for numeric block label nm (text if text-m holds it, else data) unless seen already. */
export function xaObjNumLblDef(nm: unknown, textM: unknown, dataM: unknown, seen: unknown, defs: unknown): unknown {
  if (seen.has(nm)) {
    return defs;
  } else if (textM.has(nm)) {
    return cons(xaObjMkSym(xaObjLblName(nm), sym("text"), xaObjLblOff(textM, nm), 0n, sym("func")), defs);
  } else if (dataM.has(nm)) {
    return cons(xaObjMkSym(xaObjLblName(nm), sym("data"), xaObjLblOff(dataM, nm), 0n, sym("obj")), defs);
  } else {
    throw new Error(("xa-obj: relocation against undefined block label " + al_str(nm)));
  }
}

/**
 * Rename numeric block-label targets of text relocations to `.Lxa_blk_<n>`, collecting one local def per label.
 * Returns (renamed-relocs new-defs seen).
 */
export function xaObjMapNumTrelocs(rels: unknown, textM: unknown, dataM: unknown, seen: unknown, defs: unknown, acc: unknown): unknown {
  if ((rels === null)) {
    return [reverse(acc), defs, seen];
  } else {
    const r = head(rels);
    const nm = xaObjTrSname(r);
    if (stringp(nm)) {
      return xaObjMapNumTrelocs(tail(rels), textM, dataM, seen, defs, cons(r, acc));
    } else {
      return xaObjMapNumTrelocs(tail(rels), textM, dataM, mapPut(seen, nm, true), xaObjNumLblDef(nm, textM, dataM, seen, defs), cons(
        xaObjMkTreloc(xaObjTrOff(r), xaObjTrKind(r), xaObjTrSkind(r), xaObjLblName(nm), xaObjTrAddend(r), xaObjTrNextoff(r)),
        acc
      ));
    }
  }
}

/** Data-relocation twin of xa-obj-map-num-trelocs. Returns (renamed-relocs new-defs seen). */
export function xaObjMapNumDrelocs(rels: unknown, textM: unknown, dataM: unknown, seen: unknown, defs: unknown, acc: unknown): unknown {
  if ((rels === null)) {
    return [reverse(acc), defs, seen];
  } else {
    const r = head(rels);
    const nm = xaObjDrSname(r);
    if (stringp(nm)) {
      return xaObjMapNumDrelocs(tail(rels), textM, dataM, seen, defs, cons(r, acc));
    } else {
      return xaObjMapNumDrelocs(tail(rels), textM, dataM, mapPut(seen, nm, true), xaObjNumLblDef(nm, textM, dataM, seen, defs), cons(xaObjMkDreloc(xaObjDrOff(r), xaObjDrSkind(r), xaObjLblName(nm), xaObjDrAddend(r)), acc));
    }
  }
}

/** Emit little-endian unsigned 16-bit integer bytes onto reversed byte accumulator. */
export function xaObjElfPushU16(v: unknown, acc: unknown): unknown {
  return cons(((v >> 8n) & 255n), cons((v & 255n), acc));
}

/** Emit little-endian unsigned 32-bit integer bytes onto reversed byte accumulator. */
export function xaObjElfPushU32(v: unknown, acc: unknown): unknown {
  const __th_1 = acc;
  const __th_2 = cons((v & 255n), __th_1);
  const __th_3 = cons(((v >> 8n) & 255n), __th_2);
  const __th_4 = cons(((v >> 16n) & 255n), __th_3);
  return cons(((v >> 24n) & 255n), __th_4);
}

/** Emit little-endian 64-bit integer (signed or unsigned, including negative addends) onto reversed byte accumulator. */
export function xaObjElfPushU64(v: unknown, acc: unknown): unknown {
  if (((v >= 0n) && (v <= 1152921504606846975n))) {
    const lo = (v & 4294967295n);
    const hi = (v >> 32n);
    return xaObjElfPushU32(hi, xaObjElfPushU32(lo, acc));
  } else {
    const u = ((v < 0n) ? (v + 18446744073709551616n) : v);
    const lo = al_mod(u, 4294967296n);
    const hi = al_mod(al_div((u - lo), 4294967296n), 4294967296n);
    return xaObjElfPushU32(hi, xaObjElfPushU32(lo, acc));
  }
}

/** Emit n zero bytes onto reversed byte accumulator. */
export function xaObjElfPushZeros(n: unknown, acc: unknown): unknown {
  if ((n <= 0n)) {
    return acc;
  } else {
    return xaObjElfPushZeros(al_wrap((n - 1n)), cons(0n, acc));
  }
}

/** Push ASCII/raw bytes of string s onto reversed byte accumulator, optionally followed by a NUL terminator. */
export function xaObjElfPushStrLoop(s: unknown, i: unknown, n: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    return xaObjElfPushStrLoop(s, al_wrap((i + 1n)), n, cons(al_at(s, i), acc));
  }
}

/** Push string bytes with a trailing NUL byte onto reversed byte accumulator. */
export function xaObjElfPushCstr(s: unknown, acc: unknown): unknown {
  return cons(0n, xaObjElfPushStrLoop(s, 0n, al_len(s), acc));
}

/** Close a reversed block of small byte strings into one string pushed onto the reversed done list (no-op when empty). */
export function xaObjElfCloseBlk(blk: unknown, done: unknown): unknown {
  if ((blk === null)) {
    return done;
  } else {
    return cons(bytesConcat(reverse(blk)), done);
  }
}

/** Join a reversed list of finished chunk strings into one flat string ("" when empty). */
export function xaObjElfJoinDone(done: unknown): unknown {
  if ((done === null)) {
    return "";
  } else {
    return bytesConcat(reverse(done));
  }
}

/** Encode a 64-bit signed or unsigned integer as an 8-byte little-endian string. */
export function xaObjElfU64Str(v: unknown): unknown {
  if (((v >= -1152921504606846976n) && (v <= 1152921504606846975n))) {
    return bytesU64(v);
  } else {
    const r = al_mod(v, 18446744073709551616n);
    return bytesU64(((r < 0n) ? (r + 18446744073709551616n) : r));
  }
}

/** Stream a byte-integer list into a flat string in bounded 4 KiB blocks (avoids per-byte cons OOM on large objects). */
export function xaObjElfBlistStrLoop(bs: unknown, blk: unknown, nblk: unknown, done: unknown): unknown {
  if ((bs === null)) {
    return xaObjElfJoinDone(xaObjElfCloseBlk(blk, done));
  } else if ((nblk >= 1024n)) {
    return xaObjElfBlistStrLoop(bs, null, 0n, xaObjElfCloseBlk(blk, done));
  } else if (((!(tail(bs) === null)) && (!(tail(tail(bs)) === null)) && (!(tail(tail(tail(bs))) === null)))) {
    const w = ((head(bs) & 255n) | (al_wrap(((head(tail(bs)) & 255n) << 8n)) | (al_wrap(((head(tail(tail(bs))) & 255n) << 16n)) | al_wrap(((head(tail(tail(tail(bs)))) & 255n) << 24n)))));
    return xaObjElfBlistStrLoop(tail(tail(tail(tail(bs)))), cons(bytesU32(w), blk), al_wrap((nblk + 1n)), done);
  } else {
    return xaObjElfBlistStrLoop(tail(bs), cons(bytesByte((head(bs) & 255n)), blk), al_wrap((nblk + 1n)), done);
  }
}

/** Stream a byte-integer vector directly into a flat string in bounded 4 KiB blocks without building a byte list. */
export function xaObjElfVecStrLoop(v: unknown, i: unknown, n: unknown, blk: unknown, nblk: unknown, done: unknown): unknown {
  if ((i >= n)) {
    return xaObjElfJoinDone(xaObjElfCloseBlk(blk, done));
  } else if ((nblk >= 1024n)) {
    return xaObjElfVecStrLoop(v, i, n, null, 0n, xaObjElfCloseBlk(blk, done));
  } else if ((al_wrap((i + 4n)) <= n)) {
    const w = ((al_vec_ref(v, i) & 255n) | (al_wrap(((al_vec_ref(v, al_wrap((i + 1n))) & 255n) << 8n)) | (al_wrap(((al_vec_ref(v, al_wrap((i + 2n))) & 255n) << 16n)) | al_wrap(((al_vec_ref(v, al_wrap((i + 3n))) & 255n) << 24n)))));
    return xaObjElfVecStrLoop(v, al_wrap((i + 4n)), n, cons(bytesU32(w), blk), al_wrap((nblk + 1n)), done);
  } else {
    return xaObjElfVecStrLoop(v, al_wrap((i + 1n)), n, cons(bytesByte((al_vec_ref(v, i) & 255n)), blk), al_wrap((nblk + 1n)), done);
  }
}

/** Normalize a section payload (nil, binary string, byte list, or byte vec) into one flat byte string. */
export function xaObjElfPayloadStr(p: unknown): unknown {
  if ((p === null)) {
    return "";
  } else if (stringp(p)) {
    return p;
  } else if (pairp(p)) {
    return xaObjElfBlistStrLoop(p, null, 0n, null);
  } else if (vecp(p)) {
    return xaObjElfVecStrLoop(p, 0n, al_len(p), null, 0n, null);
  } else {
    throw new Error("xa-obj-elf-emit: section payload must be byte list, string, or vec");
  }
}

/** Repeat a 16-byte zero block `k` times onto reversed chunk list `acc` and join with a trailing `rem`-byte slice. */
// local
function xaObjElfZerosRep(z16: unknown, k: unknown, rem: unknown, acc: unknown): unknown {
  if ((k <= 0n)) {
    return bytesConcat(((rem > 0n) ? cons(al_sub(z16, 0n, rem), acc) : acc));
  } else {
    return xaObjElfZerosRep(z16, al_wrap((k - 1n)), rem, cons(z16, acc));
  }
}

/** Return a flat string of n zero bytes (used for small ELF section alignment pads). */
export function xaObjElfZerosStr(n: unknown): unknown {
  if ((n <= 0n)) {
    return "";
  } else {
    const z16 = bytesConcat([bytesU64(0n), bytesU64(0n)]);
    if ((n <= 16n)) {
      return al_sub(z16, 0n, n);
    } else {
      return xaObjElfZerosRep(z16, (n >> 4n), (n & 15n), null);
    }
  }
}

/** Push a byte list in forward order onto reversed byte accumulator (retained for COFF/small-buffer callers). */
export function xaObjElfPushBytesList(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else {
    return xaObjElfPushBytesList(tail(xs), cons((head(xs) & 255n), acc));
  }
}

/** Normalize raw section payload (list of byte ints, binary string, or vec) into a reversed byte accumulator. */
export function xaObjElfPushVecLoop(v: unknown, i: unknown, n: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    return xaObjElfPushVecLoop(v, al_wrap((i + 1n)), n, cons((al_vec_ref(v, i) & 255n), acc));
  }
}

/** Return the byte length of a section payload (list, string, or vec). */
export function xaObjElfPayloadLen(p: unknown): unknown {
  if ((p === null)) {
    return 0n;
  } else if (pairp(p)) {
    return xaListLen(p);
  } else if (stringp(p)) {
    return al_len(p);
  } else if (vecp(p)) {
    return al_len(p);
  } else {
    throw new Error("xa-obj-elf-emit: section payload must be byte list, string, or vec");
  }
}

/** Append a section payload (list, string, or vec) onto reversed byte accumulator. */
export function xaObjElfPushPayload(p: unknown, acc: unknown): unknown {
  if ((p === null)) {
    return acc;
  } else if (pairp(p)) {
    return xaObjElfPushBytesList(p, acc);
  } else if (stringp(p)) {
    return xaObjElfPushStrLoop(p, 0n, al_len(p), acc);
  } else if (vecp(p)) {
    return xaObjElfPushVecLoop(p, 0n, al_len(p), acc);
  } else {
    throw new Error("xa-obj-elf-emit: unsupported section payload");
  }
}

/** Round n up to a multiple of align (power of two). */
export function xaObjElfAlign(n: unknown, align: unknown): unknown {
  const mask = al_wrap((align - 1n));
  return (al_wrap((n + mask)) & al_wrap((0n - align)));
}

/** Map logical section symbol (text, data, bss) to its ELF64 section header index (1, 2, 3). */
export function xaObjElfSecShndx(sec: unknown): unknown {
  if ((al_eq(sec, sym("text")) || al_equal(sec, "text"))) {
    return 1n;
  } else if ((al_eq(sec, sym("data")) || al_equal(sec, "data"))) {
    return 2n;
  } else if ((al_eq(sec, sym("bss")) || al_equal(sec, "bss"))) {
    return 3n;
  } else {
    throw new Error(("xa-obj-elf-emit: invalid section " + al_str(sec)));
  }
}

/** Return byte size of section sec from (text-sz data-sz bss-sz). */
export function xaObjElfSecSize(sec: unknown, textSz: unknown, dataSz: unknown, bssSz: unknown): unknown {
  if ((al_eq(sec, sym("text")) || al_equal(sec, "text"))) {
    return textSz;
  } else if ((al_eq(sec, sym("data")) || al_equal(sec, "data"))) {
    return dataSz;
  } else if ((al_eq(sec, sym("bss")) || al_equal(sec, "bss"))) {
    return bssSz;
  } else {
    throw new Error(("xa-obj-elf-emit: invalid section " + al_str(sec)));
  }
}

/** Map symbol kind (func, obj, notype) to ELF64 STT_* constant. */
export function xaObjElfSymType(kind: unknown): unknown {
  if ((al_eq(kind, sym("func")) || al_equal(kind, "func"))) {
    return 2n;
  } else if ((al_eq(kind, sym("obj")) || al_equal(kind, "obj"))) {
    return 1n;
  } else {
    return 0n;
  }
}

/** Merge two ascending string lists using xa-str-cmp, dropping duplicates. */
// local
function xaObjElfMergeStrs(a: unknown, b: unknown, acc: unknown): unknown {
  if ((a === null)) {
    return xaRevPrepend(acc, b);
  } else if ((b === null)) {
    return xaRevPrepend(acc, a);
  } else {
    const c = xaStrCmp(head(a), head(b));
    if ((c < 0n)) {
      return xaObjElfMergeStrs(tail(a), b, cons(head(a), acc));
    } else if ((c > 0n)) {
      return xaObjElfMergeStrs(a, tail(b), cons(head(b), acc));
    } else {
      return xaObjElfMergeStrs(tail(a), tail(b), cons(head(a), acc));
    }
  }
}

/** One pairwise merge pass over a list of ascending string runs. */
// local
function xaObjElfMergeStrRuns(runs: unknown, acc: unknown): unknown {
  if ((runs === null)) {
    return reverse(acc);
  } else if ((tail(runs) === null)) {
    return reverse(cons(head(runs), acc));
  } else {
    return xaObjElfMergeStrRuns(tail(tail(runs)), cons(xaObjElfMergeStrs(head(runs), head(tail(runs)), null), acc));
  }
}

/** Bottom-up O(N log N) merge sort of a string run list down to one ascending duplicate-free run. */
// local
function xaObjElfSortStrRuns(runs: unknown): unknown {
  if ((runs === null)) {
    return null;
  } else if ((tail(runs) === null)) {
    return head(runs);
  } else {
    return xaObjElfSortStrRuns(xaObjElfMergeStrRuns(runs, null));
  }
}

/** Insert string into sorted unique list using xa-str-cmp. */
export function xaObjElfInsertSorted(s: unknown, xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return xaRevPrepend(acc, [s]);
  } else if (al_equal(s, head(xs))) {
    return xaRevPrepend(acc, xs);
  } else if ((xaStrCmp(s, head(xs)) < 0n)) {
    return xaRevPrepend(acc, cons(s, xs));
  } else {
    return xaObjElfInsertSorted(s, tail(xs), cons(head(xs), acc));
  }
}

/** Deduplicate and sort external symbol name strings deterministically in O(N log N) time. */
export function xaObjElfSortUniqueStrs(xs: unknown, acc: unknown): unknown {
  const s = xaObjElfSortStrRuns(xaObjElfSingletons(xs, null));
  if ((acc === null)) {
    return s;
  } else {
    return xaObjElfMergeStrs(s, acc, null);
  }
}

/** Build a lookup map of local-defs (name -> sym-rec) and validate section bounds. */
export function xaObjElfIndexLocals(defs: unknown, textSz: unknown, dataSz: unknown, bssSz: unknown, m: unknown): unknown {
  if ((defs === null)) {
    return m;
  } else {
    const d = head(defs);
    const nm = xaObjSymName(d);
    const sec = xaObjSymSec(d);
    const off = xaObjSymOff(d);
    const sz = xaObjSymSize(d);
    const lim = xaObjElfSecSize(sec, textSz, dataSz, bssSz);
    if (((off < 0n) || (off > lim) || (sz < 0n) || ((off + sz) > lim))) {
      throw new Error(("xa-obj-elf-emit: local symbol out of section bounds: " + nm));
    } else {
      return xaObjElfIndexLocals(tail(defs), textSz, dataSz, bssSz, mapPut(m, nm, d));
    }
  }
}

/** Validate global-defs for duplicates and section bounds, returning a set map of global names. */
export function xaObjElfCheckGlobals(defs: unknown, textSz: unknown, dataSz: unknown, bssSz: unknown, seen: unknown): unknown {
  if ((defs === null)) {
    return seen;
  } else {
    const d = head(defs);
    const nm = xaObjSymName(d);
    const sec = xaObjSymSec(d);
    const off = xaObjSymOff(d);
    const sz = xaObjSymSize(d);
    const lim = xaObjElfSecSize(sec, textSz, dataSz, bssSz);
    if (seen.has(nm)) {
      throw new Error(("xa-obj-elf-emit: duplicate global symbol: " + nm));
    } else if (((off < 0n) || (off > lim) || (sz < 0n) || ((off + sz) > lim))) {
      throw new Error(("xa-obj-elf-emit: global symbol out of section bounds: " + nm));
    } else {
      return xaObjElfCheckGlobals(tail(defs), textSz, dataSz, bssSz, mapPut(seen, nm, true));
    }
  }
}

/** Scan bytes [i..n) of string `s` to verify no embedded NUL byte appears in an object symbol name. */
// local
function xaObjSymNoNulLoop(s: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return true;
  } else if ((al_at(s, i) === 0n)) {
    return null;
  } else {
    return xaObjSymNoNulLoop(s, al_wrap((i + 1n)), n);
  }
}

/** Return true when `nm` is a non-empty string free of embedded NUL bytes (valid for ELF/COFF/Mach-O string tables). */
export function xaObjSymNameValidP(nm: unknown): unknown {
  return (stringp(nm) ? ((al_len(nm) > 0n) ? xaObjSymNoNulLoop(nm, 0n, al_len(nm)) : null) : null);
}

/** Verify no external symbol collides with a defined global symbol or carries an invalid name. */
export function xaObjElfCheckExts(exts: unknown, gseen: unknown): unknown {
  if ((exts === null)) {
    return true;
  } else if ((xaObjSymNameValidP(head(exts)) === null)) {
    throw new Error("xa-obj-elf-emit: external symbol name must be non-empty and contain no NUL bytes");
  } else if (gseen.has(head(exts))) {
    throw new Error(("xa-obj-elf-emit: external symbol collides with global definition: " + head(exts)));
  } else {
    return xaObjElfCheckExts(tail(exts), gseen);
  }
}

/** Intern a symbol name into the .strtab builder state (off-map . (next-off . rev-bytes)). */
export function xaObjElfStrtabAdd(s: unknown, st: unknown): unknown {
  const om = head(st);
  const hit = (om.get(s) ?? null);
  if ((!(hit === null))) {
    return cons(hit, st);
  } else {
    const rest = tail(st);
    const off = head(rest);
    const rbytes = tail(rest);
    const nbytes = xaObjElfPushCstr(s, rbytes);
    const noff = al_wrap((off + al_wrap((al_len(s) + 1n))));
    return cons(off, cons(mapPut(om, s, off), cons(noff, nbytes)));
  }
}

/** Intern a symbol name into the chunked .strtab state (off-map next-off blk nblk done). */
export function xaObjElfStrtabAddBlk(s: unknown, st: unknown): unknown {
  const om = nth(0n, st);
  const hit = (om.get(s) ?? null);
  if ((!(hit === null))) {
    return cons(hit, st);
  } else {
    const off = nth(1n, st);
    const blk0 = nth(2n, st);
    const n0 = nth(3n, st);
    const done0 = nth(4n, st);
    const flush = al_bool((n0 >= 1024n));
    const blk = (al_truthy(flush) ? null : blk0);
    const n = (al_truthy(flush) ? 0n : n0);
    const done = (al_truthy(flush) ? xaObjElfCloseBlk(blk0, done0) : done0);
    const blk1 = cons(bytesByte(0n), cons(s, blk));
    const noff = al_wrap((off + al_wrap((al_len(s) + 1n))));
    return cons(off, [mapPut(om, s, off), noff, blk1, al_wrap((n + 2n)), done]);
  }
}

/** Finalize a chunked .strtab builder state into one flat byte string. */
export function xaObjElfStrtabFinish(st: unknown): unknown {
  return xaObjElfJoinDone(xaObjElfCloseBlk(nth(2n, st), nth(4n, st)));
}

/** Finalize a bounded-block chunk writer state (blk nblk done) into one flat byte string. */
export function xaObjElfBlkFinish(st: unknown): unknown {
  return xaObjElfJoinDone(xaObjElfCloseBlk(nth(0n, st), nth(2n, st)));
}

/** Encode one 24-byte Elf64_Sym entry onto reversed byte accumulator. */
export function xaObjElfPushSym(stName: unknown, stInfo: unknown, stOther: unknown, stShndx: unknown, stValue: unknown, stSize: unknown, acc: unknown): unknown {
  const __th_1 = acc;
  const __th_2 = xaObjElfPushU32(stName, __th_1);
  const __th_3 = cons((stInfo & 255n), __th_2);
  const __th_4 = cons((stOther & 255n), __th_3);
  const __th_5 = xaObjElfPushU16(stShndx, __th_4);
  const __th_6 = xaObjElfPushU64(stValue, __th_5);
  return xaObjElfPushU64(stSize, __th_6);
}

/** Append one 24-byte Elf64_Sym entry onto a bounded-block chunk writer state (blk nblk done). */
export function xaObjElfSymblkPush(stName: unknown, stInfo: unknown, stOther: unknown, stShndx: unknown, stValue: unknown, stSize: unknown, symSt: unknown): unknown {
  const blk0 = nth(0n, symSt);
  const n0 = nth(1n, symSt);
  const done0 = nth(2n, symSt);
  const flush = al_bool((n0 >= 512n));
  const blk = (al_truthy(flush) ? null : blk0);
  const n = (al_truthy(flush) ? 0n : n0);
  const done = (al_truthy(flush) ? xaObjElfCloseBlk(blk0, done0) : done0);
  const w1 = ((stInfo & 255n) | (al_wrap(((stOther & 255n) << 8n)) | al_wrap(((stShndx & 65535n) << 16n))));
  const blk1 = cons(
    xaObjElfU64Str(stSize),
    cons(xaObjElfU64Str(stValue), cons(bytesU32(w1), cons(bytesU32((stName & 4294967295n)), blk)))
  );
  return [blk1, al_wrap((n + 1n)), done];
}

/** Append local or global defined symbols to chunked .symtab and .strtab, returning (sym-st . str-st). */
export function xaObjElfEmitDefSymsBlk(defs: unknown, bind: unknown, symSt: unknown, strSt: unknown): unknown {
  if ((defs === null)) {
    return cons(symSt, strSt);
  } else {
    const d = head(defs);
    const nm = ((bind === 0n) ? xaObjSymDisplayName(d) : xaObjSymName(d));
    const shndx = xaObjElfSecShndx(xaObjSymSec(d));
    const off = xaObjSymOff(d);
    const sz = xaObjSymSize(d);
    const stt = xaObjElfSymType(xaObjSymKind(d));
    const info = (al_wrap((bind << 4n)) | stt);
    const sr = xaObjElfStrtabAddBlk(nm, strSt);
    const nsym = xaObjElfSymblkPush(head(sr), info, 0n, shndx, off, sz, symSt);
    return xaObjElfEmitDefSymsBlk(tail(defs), bind, nsym, tail(sr));
  }
}

/** Append undefined external symbols to chunked .symtab and .strtab, recording name -> symtab index. */
export function xaObjElfEmitExtSymsBlk(exts: unknown, idx: unknown, extIdxM: unknown, symSt: unknown, strSt: unknown): unknown {
  if ((exts === null)) {
    return [extIdxM, symSt, strSt];
  } else {
    const nm = head(exts);
    const sr = xaObjElfStrtabAddBlk(nm, strSt);
    const nsym = xaObjElfSymblkPush(head(sr), 16n, 0n, 0n, 0n, 0n, symSt);
    return xaObjElfEmitExtSymsBlk(tail(exts), al_wrap((idx + 1n)), mapPut(extIdxM, nm, idx), nsym, tail(sr));
  }
}

/** Append local or global defined symbols to .symtab and .strtab, returning (rev-sym-bytes . strtab-st). */
export function xaObjElfEmitDefSyms(defs: unknown, bind: unknown, symAcc: unknown, strSt: unknown): unknown {
  if ((defs === null)) {
    return cons(symAcc, strSt);
  } else {
    const d = head(defs);
    const nm = ((bind === 0n) ? xaObjSymDisplayName(d) : xaObjSymName(d));
    const shndx = xaObjElfSecShndx(xaObjSymSec(d));
    const off = xaObjSymOff(d);
    const sz = xaObjSymSize(d);
    const stt = xaObjElfSymType(xaObjSymKind(d));
    const info = (al_wrap((bind << 4n)) | stt);
    const sr = xaObjElfStrtabAdd(nm, strSt);
    const nsym = xaObjElfPushSym(head(sr), info, 0n, shndx, off, sz, symAcc);
    return xaObjElfEmitDefSyms(tail(defs), bind, nsym, tail(sr));
  }
}

/** Append undefined external symbols to .symtab and .strtab, recording name -> symtab index. */
export function xaObjElfEmitExtSyms(exts: unknown, idx: unknown, extIdxM: unknown, symAcc: unknown, strSt: unknown): unknown {
  if ((exts === null)) {
    return [extIdxM, symAcc, strSt];
  } else {
    const nm = head(exts);
    const sr = xaObjElfStrtabAdd(nm, strSt);
    const nsym = xaObjElfPushSym(head(sr), 16n, 0n, 0n, 0n, 0n, symAcc);
    return xaObjElfEmitExtSyms(tail(exts), al_wrap((idx + 1n)), mapPut(extIdxM, nm, idx), nsym, tail(sr));
  }
}

/** Encode one 24-byte Elf64_Rela entry onto reversed byte accumulator. */
export function xaObjElfPushRela(rOff: unknown, symIdx: unknown, rType: unknown, rAddend: unknown, acc: unknown): unknown {
  const rInfo = ((symIdx * 4294967296n) + rType);
  const __th_1 = acc;
  const __th_2 = xaObjElfPushU64(rOff, __th_1);
  const __th_3 = xaObjElfPushU64(rInfo, __th_2);
  return xaObjElfPushU64(rAddend, __th_3);
}

/** Append one 24-byte Elf64_Rela entry onto a bounded-block chunk writer state (blk nblk done). */
export function xaObjElfRelablkPush(rOff: unknown, symIdx: unknown, rType: unknown, rAddend: unknown, relaSt: unknown): unknown {
  const blk0 = nth(0n, relaSt);
  const n0 = nth(1n, relaSt);
  const done0 = nth(2n, relaSt);
  const flush = al_bool((n0 >= 512n));
  const blk = (al_truthy(flush) ? null : blk0);
  const n = (al_truthy(flush) ? 0n : n0);
  const done = (al_truthy(flush) ? xaObjElfCloseBlk(blk0, done0) : done0);
  const blk1 = cons(
    xaObjElfU64Str(rAddend),
    cons(
      bytesU32((symIdx & 4294967295n)),
      cons(bytesU32((rType & 4294967295n)), cons(xaObjElfU64Str(rOff), blk))
    )
  );
  return [blk1, al_wrap((n + 1n)), done];
}

/** Fail-closed check that addend fits within small PIC signed 32-bit range (±2 GiB). */
export function xaObjElfChkPicAddend(a: unknown, ctx: unknown): unknown {
  if (((a < -2147483648n) || (a > 2147483647n))) {
    throw new Error(("xa-obj-elf-emit: small-PIC addend overflow in " + (ctx + (": " + al_str(a)))));
  } else {
    return a;
  }
}

/** Resolve an internal relocation target symbol against local-defs, verifying existence and section match. */
export function xaObjElfResolveLocal(skind: unknown, sname: unknown, localM: unknown): unknown {
  const ldef = (localM.get(sname) ?? null);
  if ((ldef === null)) {
    throw new Error(("xa-obj-elf-emit: unresolved internal reloc symbol: " + sname));
  } else {
    const lsec = xaObjSymSec(ldef);
    if ((!(xaObjElfSecShndx(lsec) === xaObjElfSecShndx(skind)))) {
      throw new Error(("xa-obj-elf-emit: section mismatch for symbol " + (sname + (": expected " + (al_str(skind) + (", got " + al_str(lsec)))))));
    } else {
      return cons(xaObjElfSecShndx(skind), xaObjSymOff(ldef));
    }
  }
}

/** Resolve an external relocation symbol against the undefined symbol index map. */
export function xaObjElfResolveExt(sname: unknown, extIdxM: unknown): unknown {
  const idx = (extIdxM.get(sname) ?? null);
  if ((idx === null)) {
    throw new Error(("xa-obj-elf-emit: unresolved external symbol: " + sname));
  } else {
    return idx;
  }
}

/** Validate and resolve one x86-64 .text relocation record into (off sym-idx r-type r-addend). */
export function xaObjElfDecodeX64Treloc(r: unknown, textSz: unknown, localM: unknown, extIdxM: unknown): unknown {
  const off = xaObjTrOff(r);
  const kind = xaObjTrKind(r);
  const skind = xaObjTrSkind(r);
  const sname = xaObjTrSname(r);
  const addend = xaObjTrAddend(r);
  const nextoff = xaObjTrNextoff(r);
  const delta = ((nextoff > off) ? al_wrap((nextoff - off)) : 4n);
  if (((off < 0n) || ((off + 4n) > textSz))) {
    throw new Error(("xa-obj-elf-emit: x86-64 text reloc offset out of bounds: " + al_str(off)));
  } else if ((al_eq(kind, sym("x64-plt32")) || al_equal(kind, "x64-plt32"))) {
    if ((al_eq(skind, sym("ext")) || al_equal(skind, "ext"))) {
      const sidx = xaObjElfResolveExt(sname, extIdxM);
      const ra = al_wrap((addend - delta));
      xaObjElfChkPicAddend(ra, sname);
      return [off, sidx, 4n, ra];
    } else {
      const lr = xaObjElfResolveLocal(skind, sname, localM);
      const ra = al_wrap(((tail(lr) + addend) - delta));
      xaObjElfChkPicAddend(ra, sname);
      return [off, head(lr), 4n, ra];
    }
  } else if ((al_eq(kind, sym("x64-pc32")) || al_equal(kind, "x64-pc32"))) {
    if ((al_eq(skind, sym("ext")) || al_equal(skind, "ext"))) {
      const sidx = xaObjElfResolveExt(sname, extIdxM);
      const ra = al_wrap((addend - delta));
      xaObjElfChkPicAddend(ra, sname);
      return [off, sidx, 2n, ra];
    } else {
      const lr = xaObjElfResolveLocal(skind, sname, localM);
      const ra = al_wrap(((tail(lr) + addend) - delta));
      xaObjElfChkPicAddend(ra, sname);
      return [off, head(lr), 2n, ra];
    }
  } else {
    throw new Error(("xa-obj-elf-emit: unsupported x86-64 text reloc kind: " + al_str(kind)));
  }
}

/** Encode one x86-64 .text relocation record onto reversed .rela.text byte accumulator. */
export function xaObjElfEmitX64Treloc(r: unknown, textSz: unknown, localM: unknown, extIdxM: unknown, acc: unknown): unknown {
  const d = xaObjElfDecodeX64Treloc(r, textSz, localM, extIdxM);
  return xaObjElfPushRela(nth(0n, d), nth(1n, d), nth(2n, d), nth(3n, d), acc);
}

/** Validate and resolve one AArch64 .text relocation record into (off sym-idx r-type r-addend). */
export function xaObjElfDecodeA64Treloc(r: unknown, textSz: unknown, localM: unknown, extIdxM: unknown): unknown {
  const off = xaObjTrOff(r);
  const kind = xaObjTrKind(r);
  const skind = xaObjTrSkind(r);
  const sname = xaObjTrSname(r);
  const addend = xaObjTrAddend(r);
  if (((off < 0n) || ((off + 4n) > textSz) || (!((off & 3n) === 0n)))) {
    throw new Error(("xa-obj-elf-emit: AArch64 text reloc offset invalid/unaligned: " + al_str(off)));
  } else if ((al_eq(kind, sym("a64-call26")) ||
    al_equal(kind, "a64-call26") ||
    al_eq(kind, sym("a64-jump26")) ||
    al_equal(kind, "a64-jump26"))) {
    const rtype = ((al_eq(kind, sym("a64-call26")) || al_equal(kind, "a64-call26")) ? 283n : 282n);
    if ((al_eq(skind, sym("ext")) || al_equal(skind, "ext"))) {
      const sidx = xaObjElfResolveExt(sname, extIdxM);
      xaObjElfChkPicAddend(addend, sname);
      return [off, sidx, rtype, addend];
    } else {
      const lr = xaObjElfResolveLocal(skind, sname, localM);
      const ra = (tail(lr) + addend);
      xaObjElfChkPicAddend(ra, sname);
      return [off, head(lr), rtype, ra];
    }
  } else if ((al_eq(kind, sym("a64-adrp")) ||
    al_equal(kind, "a64-adrp") ||
    al_eq(kind, sym("a64-add-lo12")) ||
    al_equal(kind, "a64-add-lo12") ||
    al_eq(kind, sym("a64-ldst64-lo12")) ||
    al_equal(kind, "a64-ldst64-lo12") ||
    al_eq(kind, sym("a64-ldst32-lo12")) ||
    al_equal(kind, "a64-ldst32-lo12") ||
    al_eq(kind, sym("a64-ldst16-lo12")) ||
    al_equal(kind, "a64-ldst16-lo12") ||
    al_eq(kind, sym("a64-ldst8-lo12")) ||
    al_equal(kind, "a64-ldst8-lo12"))) {
    const lr = xaObjElfResolveLocal(skind, sname, localM);
    const sidx = head(lr);
    const ra = (tail(lr) + addend);
    const rtype = ((al_eq(kind, sym("a64-adrp")) || al_equal(kind, "a64-adrp")) ? 275n : ((al_eq(kind, sym("a64-add-lo12")) || al_equal(kind, "a64-add-lo12")) ? 277n : ((al_eq(kind, sym("a64-ldst64-lo12")) || al_equal(kind, "a64-ldst64-lo12")) ? (
      (!((ra & 7n) === 0n))
        ? (() => { throw new Error(("xa-obj-elf-emit: misaligned 8B target for a64-ldst64-lo12: " + sname)); })()
        : 286n
    ) : ((al_eq(kind, sym("a64-ldst32-lo12")) || al_equal(kind, "a64-ldst32-lo12")) ? (
      (!((ra & 3n) === 0n))
        ? (() => { throw new Error(("xa-obj-elf-emit: misaligned 4B target for a64-ldst32-lo12: " + sname)); })()
        : 285n
    ) : ((al_eq(kind, sym("a64-ldst16-lo12")) || al_equal(kind, "a64-ldst16-lo12")) ? (
      (!((ra & 1n) === 0n))
        ? (() => { throw new Error(("xa-obj-elf-emit: misaligned 2B target for a64-ldst16-lo12: " + sname)); })()
        : 284n
    ) : 278n)))));
    xaObjElfChkPicAddend(ra, sname);
    return [off, sidx, rtype, ra];
  } else {
    throw new Error(("xa-obj-elf-emit: unsupported AArch64 text reloc kind: " + al_str(kind)));
  }
}

/** Encode one AArch64 .text relocation record onto reversed .rela.text byte accumulator. */
export function xaObjElfEmitA64Treloc(r: unknown, textSz: unknown, localM: unknown, extIdxM: unknown, acc: unknown): unknown {
  const d = xaObjElfDecodeA64Treloc(r, textSz, localM, extIdxM);
  return xaObjElfPushRela(nth(0n, d), nth(1n, d), nth(2n, d), nth(3n, d), acc);
}

/** Encode all .text relocations into reversed .rela.text byte list. */
export function xaObjElfEmitTrelocs(trelocs: unknown, isX64: unknown, textSz: unknown, localM: unknown, extIdxM: unknown, acc: unknown): unknown {
  if ((trelocs === null)) {
    return acc;
  } else {
    const nacc = (
      al_truthy(isX64)
        ? xaObjElfEmitX64Treloc(head(trelocs), textSz, localM, extIdxM, acc)
        : xaObjElfEmitA64Treloc(head(trelocs), textSz, localM, extIdxM, acc)
    );
    return xaObjElfEmitTrelocs(tail(trelocs), isX64, textSz, localM, extIdxM, nacc);
  }
}

/** Stream all .text relocations into a flat .rela.text byte string in bounded 512-entry blocks. */
export function xaObjElfEmitTrelocsStr(trelocs: unknown, isX64: unknown, textSz: unknown, localM: unknown, extIdxM: unknown, relaSt: unknown): unknown {
  if ((trelocs === null)) {
    return xaObjElfBlkFinish(relaSt);
  } else {
    const d = (
      al_truthy(isX64)
        ? xaObjElfDecodeX64Treloc(head(trelocs), textSz, localM, extIdxM)
        : xaObjElfDecodeA64Treloc(head(trelocs), textSz, localM, extIdxM)
    );
    const nst = xaObjElfRelablkPush(nth(0n, d), nth(1n, d), nth(2n, d), nth(3n, d), relaSt);
    return xaObjElfEmitTrelocsStr(tail(trelocs), isX64, textSz, localM, extIdxM, nst);
  }
}

/** Encode all .data 64-bit pointer relocations into reversed .rela.data byte list. */
export function xaObjElfEmitDrelocs(drelocs: unknown, rtype: unknown, dataSz: unknown, localM: unknown, extIdxM: unknown, acc: unknown): unknown {
  if ((drelocs === null)) {
    return acc;
  } else {
    const r = head(drelocs);
    const off = xaObjDrOff(r);
    const skind = xaObjDrSkind(r);
    const sname = xaObjDrSname(r);
    const addend = xaObjDrAddend(r);
    if (((off < 0n) || ((off + 8n) > dataSz))) {
      throw new Error(("xa-obj-elf-emit: data reloc offset out of bounds: " + al_str(off)));
    } else {
      const nacc = (
        (al_eq(skind, sym("ext")) || al_equal(skind, "ext"))
          ? xaObjElfPushRela(off, xaObjElfResolveExt(sname, extIdxM), rtype, addend, acc)
          : (() => {
            const lr = xaObjElfResolveLocal(skind, sname, localM);
            return xaObjElfPushRela(off, head(lr), rtype, (tail(lr) + addend), acc);
          })()
      );
      return xaObjElfEmitDrelocs(tail(drelocs), rtype, dataSz, localM, extIdxM, nacc);
    }
  }
}

/** Stream all .data 64-bit pointer relocations into a flat .rela.data byte string in bounded 512-entry blocks. */
export function xaObjElfEmitDrelocsStr(drelocs: unknown, rtype: unknown, dataSz: unknown, localM: unknown, extIdxM: unknown, relaSt: unknown): unknown {
  if ((drelocs === null)) {
    return xaObjElfBlkFinish(relaSt);
  } else {
    const r = head(drelocs);
    const off = xaObjDrOff(r);
    const skind = xaObjDrSkind(r);
    const sname = xaObjDrSname(r);
    const addend = xaObjDrAddend(r);
    if (((off < 0n) || ((off + 8n) > dataSz))) {
      throw new Error(("xa-obj-elf-emit: data reloc offset out of bounds: " + al_str(off)));
    } else {
      const nst = (
        (al_eq(skind, sym("ext")) || al_equal(skind, "ext"))
          ? xaObjElfRelablkPush(off, xaObjElfResolveExt(sname, extIdxM), rtype, addend, relaSt)
          : (() => {
            const lr = xaObjElfResolveLocal(skind, sname, localM);
            return xaObjElfRelablkPush(off, head(lr), rtype, (tail(lr) + addend), relaSt);
          })()
      );
      return xaObjElfEmitDrelocsStr(tail(drelocs), rtype, dataSz, localM, extIdxM, nst);
    }
  }
}

/** Encode the 64-byte Elf64_Ehdr for ET_REL onto reversed byte accumulator. */
export function xaObjElfPushEhdr(eMachine: unknown, shoff: unknown, shnum: unknown, shstrndx: unknown, acc: unknown): unknown {
  const __th_1 = acc;
  const __th_2 = cons(127n, __th_1);
  const __th_3 = cons(69n, __th_2);
  const __th_4 = cons(76n, __th_3);
  const __th_5 = cons(70n, __th_4);
  const __th_6 = cons(2n, __th_5);
  const __th_7 = cons(1n, __th_6);
  const __th_8 = cons(1n, __th_7);
  const __th_9 = cons(0n, __th_8);
  const __th_10 = xaObjElfPushZeros(8n, __th_9);
  const __th_11 = xaObjElfPushU16(1n, __th_10);
  const __th_12 = xaObjElfPushU16(eMachine, __th_11);
  const __th_13 = xaObjElfPushU32(1n, __th_12);
  const __th_14 = xaObjElfPushU64(0n, __th_13);
  const __th_15 = xaObjElfPushU64(0n, __th_14);
  const __th_16 = xaObjElfPushU64(shoff, __th_15);
  const __th_17 = xaObjElfPushU32(0n, __th_16);
  const __th_18 = xaObjElfPushU16(64n, __th_17);
  const __th_19 = xaObjElfPushU16(0n, __th_18);
  const __th_20 = xaObjElfPushU16(0n, __th_19);
  const __th_21 = xaObjElfPushU16(64n, __th_20);
  const __th_22 = xaObjElfPushU16(shnum, __th_21);
  return xaObjElfPushU16(shstrndx, __th_22);
}

/** Encode one 64-byte Elf64_Shdr entry onto reversed byte accumulator. */
export function xaObjElfPushShdr(shName: unknown, shType: unknown, shFlags: unknown, shAddr: unknown, shOff: unknown, shSize: unknown, shLink: unknown, shInfo: unknown, shAlign: unknown, shEntsz: unknown, acc: unknown): unknown {
  const __th_1 = acc;
  const __th_2 = xaObjElfPushU32(shName, __th_1);
  const __th_3 = xaObjElfPushU32(shType, __th_2);
  const __th_4 = xaObjElfPushU64(shFlags, __th_3);
  const __th_5 = xaObjElfPushU64(shAddr, __th_4);
  const __th_6 = xaObjElfPushU64(shOff, __th_5);
  const __th_7 = xaObjElfPushU64(shSize, __th_6);
  const __th_8 = xaObjElfPushU32(shLink, __th_7);
  const __th_9 = xaObjElfPushU32(shInfo, __th_8);
  const __th_10 = xaObjElfPushU64(shAlign, __th_9);
  return xaObjElfPushU64(shEntsz, __th_10);
}

/**
 * Return true if symbol name nm is a private assembler label (.L*) that should be omitted from .symtab
 * (keeping .Lxa_blk_* catch-return block symbols visible).
 */
export function xaObjElfPrivateLblP(nm: unknown): unknown {
  return (
    al_bool((al_len(nm) >= 2n)) &&
    (
      al_bool((al_at(nm, 0n) === 46n)) &&
      (
        al_bool((al_at(nm, 1n) === 76n)) &&
        al_bool((!((al_len(nm) >= 9n) && al_equal(al_sub(nm, 0n, 9n), ".Lxa_blk_"))))
      )
    )
  );
}

/**
 * Filter out local-defs whose internal names are already exported in global-defs, plus private .L* labels,
 * so .symtab has no duplicate LOCAL+GLOBAL entries or trampoline label bloat.
 */
export function xaObjElfFilterLocals(defs: unknown, gseen: unknown, acc: unknown): unknown {
  if ((defs === null)) {
    return reverse(acc);
  } else {
    const d = head(defs);
    const nm = xaObjSymName(d);
    return xaObjElfFilterLocals(tail(defs), gseen, ((gseen.has(nm) || al_truthy(xaObjElfPrivateLblP(nm))) ? acc : cons(d, acc)));
  }
}

/** True for a `func` symbol in .text that names a code entry (not a `.L*` block or private label). */
export function xaObjElfEntryFuncP(d: unknown): unknown {
  const nm = xaObjSymName(d);
  return (
    al_bool((xaObjElfSymType(xaObjSymKind(d)) === 2n)) &&
    (
      al_bool((xaObjElfSecShndx(xaObjSymSec(d)) === 1n)) &&
      (stringp(nm) && al_bool((!((al_len(nm) >= 1n) && (al_at(nm, 0n) === 46n)))))
    )
  );
}

/** Offsets of the code-entry `func` symbols of `defs`, prepended to `acc`. */
export function xaObjElfFuncOffs(defs: unknown, acc: unknown): unknown {
  if ((defs === null)) {
    return acc;
  } else if (al_truthy(xaObjElfEntryFuncP(head(defs)))) {
    return xaObjElfFuncOffs(tail(defs), cons(xaObjSymOff(head(defs)), acc));
  } else {
    return xaObjElfFuncOffs(tail(defs), acc);
  }
}

/** Merge two ascending integer lists, dropping duplicates. */
export function xaObjElfMergeInts(a: unknown, b: unknown, acc: unknown): unknown {
  if ((a === null)) {
    return xaRevPrepend(acc, b);
  } else if ((b === null)) {
    return xaRevPrepend(acc, a);
  } else if ((head(a) < head(b))) {
    return xaObjElfMergeInts(tail(a), b, cons(head(a), acc));
  } else if ((head(a) > head(b))) {
    return xaObjElfMergeInts(a, tail(b), cons(head(b), acc));
  } else {
    return xaObjElfMergeInts(tail(a), tail(b), cons(head(a), acc));
  }
}

/** One pairwise merge pass over a list of ascending runs. */
export function xaObjElfMergeRuns(runs: unknown, acc: unknown): unknown {
  if ((runs === null)) {
    return reverse(acc);
  } else if ((tail(runs) === null)) {
    return reverse(cons(head(runs), acc));
  } else {
    return xaObjElfMergeRuns(tail(tail(runs)), cons(xaObjElfMergeInts(head(runs), head(tail(runs)), null), acc));
  }
}

/** Bottom-up merge sort of a run list down to one ascending run. */
export function xaObjElfSortRuns(runs: unknown): unknown {
  if ((runs === null)) {
    return null;
  } else if ((tail(runs) === null)) {
    return head(runs);
  } else {
    return xaObjElfSortRuns(xaObjElfMergeRuns(runs, null));
  }
}

/** Ascending, duplicate-free copy of the integer list `xs` (singleton runs merged bottom-up). */
export function xaObjElfSortInts(xs: unknown): unknown {
  return xaObjElfSortRuns(xaObjElfSingletons(xs, null));
}

/** The singleton runs `((x) ...)` of list `xs`. */
export function xaObjElfSingletons(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else {
    return xaObjElfSingletons(tail(xs), cons([head(xs)], acc));
  }
}

/** Map each offset of ascending list `starts` to the next one, the last to `end`. */
export function xaObjElfNextMap(starts: unknown, end: unknown, m: unknown): unknown {
  if ((starts === null)) {
    return m;
  } else if ((tail(starts) === null)) {
    return mapPut(m, head(starts), end);
  } else {
    return xaObjElfNextMap(tail(starts), end, mapPut(m, head(starts), head(tail(starts))));
  }
}

/**
 * `defs` with every zero-size code-entry `func` symbol sized up to the next code entry (or the end of .text), the
 * extent its DWARF `DW_AT_high_pc` covers; when `explicit-m` names a symbol, its exact non-padded size wins.
 */
export function xaObjElfSizeFuncsEx(defs: unknown, nxt: unknown, explicitM: unknown, acc: unknown): unknown {
  if ((defs === null)) {
    return reverse(acc);
  } else {
    const d = head(defs);
    const nm = xaObjSymName(d);
    const ex = (((!(explicitM === null)) && explicitM.has(nm)) ? (explicitM.get(nm) ?? null) : null);
    const nx = (
      ((ex === null) && al_equal(xaObjSymSize(d), 0n) && al_truthy(xaObjElfEntryFuncP(d)))
        ? (nxt.get(xaObjSymOff(d)) ?? null)
        : null
    );
    const nsz = (numberp(ex) ? ex : ((numberp(nx) && (nx > xaObjSymOff(d))) ? (nx - xaObjSymOff(d)) : null));
    return xaObjElfSizeFuncsEx(tail(defs), nxt, explicitM, cons(
      (
        numberp(nsz)
          ? xaAppendFast([nth(0n, d), nth(1n, d), nth(2n, d), nsz, nth(4n, d)], tail(tail(tail(tail(tail(d))))))
          : d
      ),
      acc
    ));
  }
}

/** Backwards-compatible wrapper sizing zero-size code-entry `func` symbols without an explicit size override map. */
export function xaObjElfSizeFuncs(defs: unknown, nxt: unknown, acc: unknown): unknown {
  return xaObjElfSizeFuncsEx(defs, nxt, null, acc);
}

/** True when a symbol/reloc section tag denotes `.bss`. */
// local
function xaObjBssSecP(sec: unknown): unknown {
  return (al_eq(sec, sym("bss")) || al_equal(sec, "bss"));
}

/** True when `nm` is one of the standalone 16-byte-aligned runtime or static-quote `.bss` buffers moved by `xa-rt-bss-split`. */
// local
function xaObjRtBssPrunableP(nm: unknown): unknown {
  return (
    stringp(nm) &&
    (
      al_equal(nm, "rt_actor_buckets") ||
      (
        al_equal(nm, "rt_pool_l0_inline_job") ||
        (
          al_equal(nm, "rt_pool_l1_inline_job") ||
          (
            al_equal(nm, "rt_peer_buckets") ||
            (
              al_equal(nm, "rt_conn_pend") ||
              (
                al_equal(nm, "rt_hs_slots") ||
                (
                  al_equal(nm, "rt_unix_fd_tab") ||
                  (
                    al_equal(nm, "rt_shm_tab") ||
                    (
                      al_equal(nm, "rt_proc_tab") ||
                      (
                        al_equal(nm, "rt_mmap_tab") ||
                        (
                          al_equal(nm, "rt_uring_tab") ||
                          (
                            al_equal(nm, "rt_pal_futex_table") ||
                            (
                              al_equal(nm, "rt_lib_init_errbuf") ||
                              (al_equal(nm, "rt_lib_pool_thr") || al_equal(nm, "xa_qs_cells"))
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
  );
}

/** Mark every target symbol referenced by `.text` relocations regardless of `skind` so no backend tagging quirk drops a `.bss` target. */
// local
function xaObjBssTrelocRefs(trelocs: unknown, m: unknown): unknown {
  if ((trelocs === null)) {
    return m;
  } else {
    const nm = xaObjTrSname(head(trelocs));
    return xaObjBssTrelocRefs(tail(trelocs), (stringp(nm) ? mapPut(m, nm, true) : m));
  }
}

/** Mark every target symbol referenced by `.data` relocations regardless of `skind` so no backend tagging quirk drops a `.bss` target. */
// local
function xaObjBssDrelocRefs(drelocs: unknown, m: unknown): unknown {
  if ((drelocs === null)) {
    return m;
  } else {
    const nm = xaObjDrSname(head(drelocs));
    return xaObjBssDrelocRefs(tail(drelocs), (stringp(nm) ? mapPut(m, nm, true) : m));
  }
}

/** True when any global symbol definition resides in `.bss`. */
// local
function xaObjHasBssGlobalP(gdefs: unknown): unknown {
  if ((gdefs === null)) {
    return null;
  } else if (al_truthy(xaObjBssSecP(xaObjSymSec(head(gdefs))))) {
    return true;
  } else {
    return xaObjHasBssGlobalP(tail(gdefs));
  }
}

/** Drop the first `n` elements of list `xs`. */
// local
function xaObjBssDrop(xs: unknown, n: unknown): unknown {
  if (((n <= 0n) || (xs === null))) {
    return xs;
  } else {
    return xaObjBssDrop(tail(xs), al_wrap((n - 1n)));
  }
}

/** Partition local-defs into `(non-bss base-sym bss-syms)`, or `nil` if any non-base `.bss` symbol is not prunable. */
// local
function xaObjSplitBssLocals(locals: unknown, nonBss: unknown, baseSym: unknown, bssSyms: unknown): unknown {
  if ((locals === null)) {
    return [reverse(nonBss), baseSym, bssSyms];
  } else {
    const s = head(locals);
    if ((!al_truthy(xaObjBssSecP(xaObjSymSec(s))))) {
      return xaObjSplitBssLocals(tail(locals), cons(s, nonBss), baseSym, bssSyms);
    } else {
      const nm = xaObjSymName(s);
      if ((al_equal(nm, "xa_bss_base") && (xaObjSymOff(s) === 0n) && (xaObjSymSize(s) === 0n))) {
        return xaObjSplitBssLocals(tail(locals), nonBss, s, bssSyms);
      } else if (al_truthy(xaObjRtBssPrunableP(nm))) {
        return xaObjSplitBssLocals(tail(locals), nonBss, baseSym, cons(s, bssSyms));
      } else {
        return null;
      }
    }
  }
}

/** Tail-recursively insert `.bss` symbol `sym` into offset-ascending list `sorted`. */
// local
function xaObjBssInsert(sym_2: unknown, sorted: unknown, revPfx: unknown): unknown {
  if (((sorted === null) || (xaObjSymOff(sym_2) <= xaObjSymOff(head(sorted))))) {
    return xaRevPrepend(revPfx, cons(sym_2, sorted));
  } else {
    return xaObjBssInsert(sym_2, tail(sorted), cons(head(sorted), revPfx));
  }
}

/** Sort prunable `.bss` symbols in ascending section-offset order. */
// local
function xaObjBssSort(syms: unknown, acc: unknown): unknown {
  if ((syms === null)) {
    return acc;
  } else {
    return xaObjBssSort(tail(syms), xaObjBssInsert(head(syms), acc, null));
  }
}

/** Compact contiguous 16-byte-aligned runtime `.bss` symbols, dropping unreferenced tables; returns `(new-bss-sz . kept)` or `nil`. */
// local
function xaObjCompactBssSyms(sorted: unknown, bssSz: unknown, refM: unknown, prevEnd: unknown, newOff: unknown, acc: unknown): unknown {
  if ((sorted === null)) {
    if ((prevEnd === bssSz)) {
      return cons(newOff, reverse(acc));
    } else {
      return null;
    }
  } else {
    const s = head(sorted);
    const off = xaObjSymOff(s);
    const nextOff = (pairp(tail(sorted)) ? xaObjSymOff(head(tail(sorted))) : bssSz);
    const span = al_wrap((nextOff - off));
    const origSz = xaObjSymSize(s);
    if (((!(off === prevEnd)) ||
      (span <= 0n) ||
      (!((span & 15n) === 0n)) ||
      (origSz < 0n) ||
      (origSz > span))) {
      return null;
    } else if (refM.has(xaObjSymName(s))) {
      const s1 = xaAppendFast([nth(0n, s), nth(1n, s), newOff, origSz, nth(4n, s)], xaObjBssDrop(s, 5n));
      return xaObjCompactBssSyms(tail(sorted), bssSz, refM, nextOff, al_wrap((newOff + span)), cons(s1, acc));
    } else {
      return xaObjCompactBssSyms(tail(sorted), bssSz, refM, nextOff, newOff, acc);
    }
  }
}

/**
 * Prune unreferenced standalone runtime `.bss` buffers from a `--lib` ObjBundle before ELF64, Mach-O, or PE/COFF
 * emission (other objects keep the full runtime `.bss`). Fails closed (returning `bundle` unchanged) if `xa_bss_base`
 * is referenced, any global lies in `.bss`, or any non-runtime `.bss` layout is present.
 */
export function xaObjPruneBssBundle(bundle: unknown): unknown {
  const bssSz = xaObjBBss(bundle);
  const trelocs = xaObjBTrelocs(bundle);
  const drelocs = xaObjBDrelocs(bundle);
  const localDefs = xaObjBLocals(bundle);
  const globalDefs = xaObjBGlobals(bundle);
  if (((!al_truthy(xaObjBLibP(bundle))) ||
    (!numberp(bssSz)) ||
    (bssSz <= 0n) ||
    al_truthy(xaObjHasBssGlobalP(globalDefs)))) {
    return bundle;
  } else {
    const refM = xaObjBssDrelocRefs(drelocs, xaObjBssTrelocRefs(trelocs, new Map()));
    if (refM.has("xa_bss_base")) {
      return bundle;
    } else {
      const sp = xaObjSplitBssLocals(localDefs, null, null, null);
      if (((sp === null) || (nth(2n, sp) === null))) {
        return bundle;
      } else {
        const res = xaObjCompactBssSyms(xaObjBssSort(nth(2n, sp), null), bssSz, refM, 0n, 0n, null);
        if (((res === null) || (head(res) === bssSz))) {
          return bundle;
        } else {
          const baseSym = nth(1n, sp);
          const bssDefs = ((baseSym === null) ? tail(res) : cons(baseSym, tail(res)));
          const newLocals = xaAppendFast(nth(0n, sp), bssDefs);
          const tail_2 = xaObjBssDrop(bundle, 15n);
          return xaAppendFast(
            xaObjMkBundle(xaObjBArch(bundle), xaObjBOs(bundle), xaObjBFmt(bundle), xaObjBLibP(bundle), xaObjBLibPfx(bundle), xaObjBMinos(bundle), xaObjBSdk(bundle), xaObjBText(bundle), xaObjBData(bundle), head(res), trelocs, drelocs, newLocals, globalDefs, xaObjBExts(bundle)),
            tail_2
          );
        }
      }
    }
  }
}

/** Build `.shstrtab` bytes and section-name offset table for executable section `text-sec-name` (default `".text"`). */
// local
function xaObjElfBuildShstr(textSecName: unknown, leafP: unknown): unknown {
  const rtName = (".rela" + textSecName);
  const oText = 1n;
  const oData = al_wrap((oText + al_wrap((al_len(textSecName) + 1n))));
  const oBss = al_wrap((oData + 6n));
  const oRt = al_wrap((oBss + 5n));
  const oRd = al_wrap((oRt + al_wrap((al_len(rtName) + 1n))));
  const oSym = al_wrap((oRd + 11n));
  const oStr = al_wrap((oSym + 8n));
  const oShstr = al_wrap((oStr + 8n));
  const oGnu = al_wrap((oShstr + 10n));
  const shstrRev = (() => {
    const __th_1 = [0n];
    const __th_2 = xaObjElfPushCstr(textSecName, __th_1);
    const __th_3 = xaObjElfPushCstr(".data", __th_2);
    const __th_4 = xaObjElfPushCstr(".bss", __th_3);
    const __th_5 = xaObjElfPushCstr(rtName, __th_4);
    const __th_6 = xaObjElfPushCstr(".rela.data", __th_5);
    const __th_7 = xaObjElfPushCstr(".symtab", __th_6);
    const __th_8 = xaObjElfPushCstr(".strtab", __th_7);
    const __th_9 = xaObjElfPushCstr(".shstrtab", __th_8);
    return xaObjElfPushCstr(".note.GNU-stack", __th_9);
  })();
  const oLeaf = al_wrap((oGnu + 16n));
  const shstrStr = xaObjElfBlistStrLoop(reverse((al_truthy(leafP) ? xaObjElfPushCstr(".note.alien.leaf", shstrRev) : shstrRev)), null, 0n, null);
  return [shstrStr, oText, oData, oBss, oRt, oRd, oSym, oStr, oShstr, oGnu, oLeaf];
}

/** Extract optional tail metadata slot `(text-sec-name text-align explicit-sizes-map)` from `bundle`, defaulting to `(".text" 32 nil)`. */
// local
function xaObjElfTailMeta(bundle: unknown): unknown {
  const tail_2 = xaObjBssDrop(bundle, 15n);
  const m = ((pairp(tail_2) && pairp(head(tail_2))) ? head(tail_2) : null);
  const sec = ((pairp(m) && stringp(nth(0n, m)) && (al_len(nth(0n, m)) > 0n)) ? nth(0n, m) : ".text");
  const al = ((pairp(m) && pairp(tail(m)) && numberp(nth(1n, m)) && (nth(1n, m) > 0n)) ? nth(1n, m) : 32n);
  const szm = ((pairp(m) && pairp(tail(m)) && pairp(tail(tail(m)))) ? nth(2n, m) : null);
  return [sec, al, szm];
}

/** Map ELF64 section index (1, 2, 3) back to its logical section name for mismatch diagnostics. */
// local
function xaObjElfShndxName(shndx: unknown): unknown {
  if ((shndx === 1n)) {
    return "text";
  } else if ((shndx === 2n)) {
    return "data";
  } else {
    return "bss";
  }
}

/** Single-pass local symbol indexer: validates bounds, stores `name -> (shndx . off)` in `m`, and collects code-entry func offsets. */
// local
function xaObjElfIndexLocalsFast(defs: unknown, textSz: unknown, dataSz: unknown, bssSz: unknown, m: unknown, foffs: unknown): unknown {
  if ((defs === null)) {
    return cons(m, foffs);
  } else {
    const d = head(defs);
    const nm = head(d);
    const r1 = tail(d);
    const sec = head(r1);
    const r2 = tail(r1);
    const off = head(r2);
    const r3 = tail(r2);
    const sz = head(r3);
    const kind = head(tail(r3));
    const shndx = xaObjElfSecShndx(sec);
    const lim = ((shndx === 1n) ? textSz : ((shndx === 2n) ? dataSz : bssSz));
    if ((xaObjSymNameValidP(nm) === null)) {
      throw new Error("xa-obj-elf-emit: local symbol name must be non-empty and contain no NUL bytes");
    } else if (((off < 0n) || (off > lim) || (sz < 0n) || ((off + sz) > lim))) {
      throw new Error(("xa-obj-elf-emit: local symbol out of section bounds: " + nm));
    } else {
      const foffs1 = (
        ((shndx === 1n) &&
          (xaObjElfSymType(kind) === 2n) &&
          (!((al_len(nm) >= 1n) && (al_at(nm, 0n) === 46n))))
          ? cons(off, foffs)
          : foffs
      );
      return xaObjElfIndexLocalsFast(tail(defs), textSz, dataSz, bssSz, mapPut(m, nm, cons(shndx, off)), foffs1);
    }
  }
}

/** Single-pass global symbol validator: checks duplicates/bounds and collects code-entry func offsets into `foffs`. */
// local
function xaObjElfCheckGlobalsFast(defs: unknown, textSz: unknown, dataSz: unknown, bssSz: unknown, seen: unknown, foffs: unknown): unknown {
  if ((defs === null)) {
    return cons(seen, foffs);
  } else {
    const d = head(defs);
    const nm = head(d);
    const r1 = tail(d);
    const sec = head(r1);
    const r2 = tail(r1);
    const off = head(r2);
    const r3 = tail(r2);
    const sz = head(r3);
    const kind = head(tail(r3));
    const shndx = xaObjElfSecShndx(sec);
    const lim = ((shndx === 1n) ? textSz : ((shndx === 2n) ? dataSz : bssSz));
    if ((xaObjSymNameValidP(nm) === null)) {
      throw new Error("xa-obj-elf-emit: global symbol name must be non-empty and contain no NUL bytes");
    } else if (seen.has(nm)) {
      throw new Error(("xa-obj-elf-emit: duplicate global symbol: " + nm));
    } else if (((off < 0n) || (off > lim) || (sz < 0n) || ((off + sz) > lim))) {
      throw new Error(("xa-obj-elf-emit: global symbol out of section bounds: " + nm));
    } else {
      const foffs1 = (
        ((shndx === 1n) &&
          (xaObjElfSymType(kind) === 2n) &&
          (!((al_len(nm) >= 1n) && (al_at(nm, 0n) === 46n))))
          ? cons(off, foffs)
          : foffs
      );
      return xaObjElfCheckGlobalsFast(tail(defs), textSz, dataSz, bssSz, mapPut(seen, nm, true), foffs1);
    }
  }
}

/**
 * Fused single-pass defined-symbol emitter: optionally filters locals, sizes zero-size entry funcs (honoring explicit-sz-m),
 * interns names into `.strtab`, and packs 24-byte `Elf64_Sym` chunks without intermediate list or state-tuple allocations.
 */
// local
function xaObjElfEmitSymsFast(defs: unknown, bind: unknown, gseen: unknown, nxt: unknown, explicitSzM: unknown, filterP: unknown, om: unknown, strOff: unknown, sblk: unknown, sn: unknown, sdone: unknown, yblk: unknown, yn: unknown, ydone: unknown, cnt: unknown, nul: unknown): unknown {
  if ((defs === null)) {
    return [cnt, om, strOff, sblk, sn, sdone, yblk, yn, ydone];
  } else {
    const d = head(defs);
    const nm = head(d);
    if ((al_truthy(filterP) && (gseen.has(nm) || al_truthy(xaObjElfPrivateLblP(nm))))) {
      return xaObjElfEmitSymsFast(tail(defs), bind, gseen, nxt, explicitSzM, filterP, om, strOff, sblk, sn, sdone, yblk, yn, ydone, cnt, nul);
    } else {
      const r1 = tail(d);
      const shndx = xaObjElfSecShndx(head(r1));
      const r2 = tail(r1);
      const off = head(r2);
      const r3 = tail(r2);
      const sz0 = head(r3);
      const r4 = tail(r3);
      const stt = xaObjElfSymType(head(r4));
      const dnm = (((bind === 0n) && pairp(tail(r4))) ? head(tail(r4)) : nm);
      const ex = (((!(explicitSzM === null)) && explicitSzM.has(nm)) ? (explicitSzM.get(nm) ?? null) : null);
      const nx = (
        ((ex === null) &&
          al_equal(sz0, 0n) &&
          (stt === 2n) &&
          (shndx === 1n) &&
          stringp(nm) &&
          (!((al_len(nm) >= 1n) && (al_at(nm, 0n) === 46n))))
          ? (nxt.get(off) ?? null)
          : null
      );
      const sz = (numberp(ex) ? ex : ((numberp(nx) && (nx > off)) ? (nx - off) : sz0));
      const hit = (om.get(dnm) ?? null);
      const stName = ((hit === null) ? strOff : hit);
      const om1 = ((hit === null) ? mapPut(om, dnm, strOff) : om);
      const strOff1 = ((hit === null) ? al_wrap((strOff + al_wrap((al_len(dnm) + 1n)))) : strOff);
      const sflush = (al_bool((hit === null)) && al_bool((sn >= 1024n)));
      const sdone1 = (al_truthy(sflush) ? xaObjElfCloseBlk(sblk, sdone) : sdone);
      const sblk0 = (al_truthy(sflush) ? null : sblk);
      const sblk1 = ((hit === null) ? cons(nul, cons(dnm, sblk0)) : sblk);
      const sn1 = ((hit === null) ? al_wrap(((al_truthy(sflush) ? 0n : sn) + 2n)) : sn);
      const yflush = al_bool((yn >= 512n));
      const ydone1 = (al_truthy(yflush) ? xaObjElfCloseBlk(yblk, ydone) : ydone);
      const yblk0 = (al_truthy(yflush) ? null : yblk);
      const w1 = ((al_wrap((bind << 4n)) | stt) | al_wrap((shndx << 16n)));
      const yblk1 = cons(bytesU64(sz), cons(bytesU64(off), cons(bytesU32(w1), cons(bytesU32(stName), yblk0))));
      return xaObjElfEmitSymsFast(tail(defs), bind, gseen, nxt, explicitSzM, filterP, om1, strOff1, sblk1, sn1, sdone1, yblk1, al_wrap(((al_truthy(yflush) ? 0n : yn) + 1n)), ydone1, al_wrap((cnt + 1n)), nul);
    }
  }
}

/** Fused single-pass external undefined symbol emitter: indexes `ext-idx-m`, interns names, and packs `Elf64_Sym` chunks. */
// local
function xaObjElfEmitExtsFast(exts: unknown, idx: unknown, extIdxM: unknown, om: unknown, strOff: unknown, sblk: unknown, sn: unknown, sdone: unknown, yblk: unknown, yn: unknown, ydone: unknown, nul: unknown): unknown {
  if ((exts === null)) {
    return [
      extIdxM,
      xaObjElfJoinDone(xaObjElfCloseBlk(yblk, ydone)),
      xaObjElfJoinDone(xaObjElfCloseBlk(sblk, sdone)),
      strOff
    ];
  } else {
    const nm = head(exts);
    const hit = (om.get(nm) ?? null);
    const stName = ((hit === null) ? strOff : hit);
    const om1 = ((hit === null) ? mapPut(om, nm, strOff) : om);
    const strOff1 = ((hit === null) ? al_wrap((strOff + al_wrap((al_len(nm) + 1n)))) : strOff);
    const sflush = (al_bool((hit === null)) && al_bool((sn >= 1024n)));
    const sdone1 = (al_truthy(sflush) ? xaObjElfCloseBlk(sblk, sdone) : sdone);
    const sblk0 = (al_truthy(sflush) ? null : sblk);
    const sblk1 = ((hit === null) ? cons(nul, cons(nm, sblk0)) : sblk);
    const sn1 = ((hit === null) ? al_wrap(((al_truthy(sflush) ? 0n : sn) + 2n)) : sn);
    const yflush = al_bool((yn >= 512n));
    const ydone1 = (al_truthy(yflush) ? xaObjElfCloseBlk(yblk, ydone) : ydone);
    const yblk0 = (al_truthy(yflush) ? null : yblk);
    const z8 = bytesU64(0n);
    const yblk1 = cons(z8, cons(z8, cons(bytesU32(16n), cons(bytesU32(stName), yblk0))));
    return xaObjElfEmitExtsFast(tail(exts), al_wrap((idx + 1n)), mapPut(extIdxM, nm, idx), om1, strOff1, sblk1, sn1, sdone1, yblk1, al_wrap(((al_truthy(yflush) ? 0n : yn) + 1n)), ydone1, nul);
  }
}

/** Resolve an internal relocation against the compact `name -> (shndx . off)` map with exact section validation. */
// local
function xaObjElfResolveLocalFast(skind: unknown, sname: unknown, localM: unknown): unknown {
  const lr = (localM.get(sname) ?? null);
  if ((lr === null)) {
    throw new Error(("xa-obj-elf-emit: unresolved internal reloc symbol: " + sname));
  } else {
    const want = xaObjElfSecShndx(skind);
    if ((!(head(lr) === want))) {
      throw new Error(("xa-obj-elf-emit: section mismatch for symbol " + (sname + (": expected " + (al_str(skind) + (", got " + xaObjElfShndxName(head(lr))))))));
    } else {
      return lr;
    }
  }
}

/** Fused zero-tuple x86-64 `.rela.text` emitter writing directly to bounded 512-entry blocks. */
// local
function xaObjElfEmitX64TrelocsFast(trelocs: unknown, textSz: unknown, localM: unknown, extIdxM: unknown, blk: unknown, nblk: unknown, done: unknown): unknown {
  if ((trelocs === null)) {
    return xaObjElfJoinDone(xaObjElfCloseBlk(blk, done));
  } else {
    const r = head(trelocs);
    const off = head(r);
    const r1 = tail(r);
    const kind = head(r1);
    const r2 = tail(r1);
    const skind = head(r2);
    const r3 = tail(r2);
    const sname = head(r3);
    const r4 = tail(r3);
    const addend = head(r4);
    const nextoff = head(tail(r4));
    const delta = ((nextoff > off) ? al_wrap((nextoff - off)) : 4n);
    if (((off < 0n) || ((off + 4n) > textSz))) {
      throw new Error(("xa-obj-elf-emit: x86-64 text reloc offset out of bounds: " + al_str(off)));
    } else {
      const rtype = ((al_eq(kind, sym("x64-plt32")) || al_equal(kind, "x64-plt32")) ? 4n : ((al_eq(kind, sym("x64-pc32")) || al_equal(kind, "x64-pc32")) ? 2n : (() => { throw new Error(("xa-obj-elf-emit: unsupported x86-64 text reloc kind: " + al_str(kind))); })()));
      const isExt = (al_eq(skind, sym("ext")) || al_equal(skind, "ext"));
      const lr = (al_truthy(isExt) ? null : xaObjElfResolveLocalFast(skind, sname, localM));
      const sidx = (al_truthy(isExt) ? xaObjElfResolveExt(sname, extIdxM) : head(lr));
      const ra = (al_truthy(isExt) ? (addend - delta) : ((tail(lr) + addend) - delta));
      const _chk = xaObjElfChkPicAddend(ra, sname);
      const flush = al_bool((nblk >= 512n));
      const done1 = (al_truthy(flush) ? xaObjElfCloseBlk(blk, done) : done);
      const blk0 = (al_truthy(flush) ? null : blk);
      const blk1 = cons(bytesU64(ra), cons(bytesU32(sidx), cons(bytesU32(rtype), cons(bytesU64(off), blk0))));
      return xaObjElfEmitX64TrelocsFast(tail(trelocs), textSz, localM, extIdxM, blk1, al_wrap(((al_truthy(flush) ? 0n : nblk) + 1n)), done1);
    }
  }
}

/** Map an AArch64 relocation kind to `(rtype . allow-ext-p)`, failing closed on unsupported kinds. */
// local
function xaObjElfA64KindInfo(kind: unknown): unknown {
  if ((al_eq(kind, sym("a64-call26")) || al_equal(kind, "a64-call26"))) {
    return cons(283n, true);
  } else if ((al_eq(kind, sym("a64-jump26")) || al_equal(kind, "a64-jump26"))) {
    return cons(282n, true);
  } else if ((al_eq(kind, sym("a64-adrp")) || al_equal(kind, "a64-adrp"))) {
    return cons(275n, null);
  } else if ((al_eq(kind, sym("a64-add-lo12")) || al_equal(kind, "a64-add-lo12"))) {
    return cons(277n, null);
  } else if ((al_eq(kind, sym("a64-ldst64-lo12")) || al_equal(kind, "a64-ldst64-lo12"))) {
    return cons(286n, null);
  } else if ((al_eq(kind, sym("a64-ldst32-lo12")) || al_equal(kind, "a64-ldst32-lo12"))) {
    return cons(285n, null);
  } else if ((al_eq(kind, sym("a64-ldst16-lo12")) || al_equal(kind, "a64-ldst16-lo12"))) {
    return cons(284n, null);
  } else if ((al_eq(kind, sym("a64-ldst8-lo12")) || al_equal(kind, "a64-ldst8-lo12"))) {
    return cons(278n, null);
  } else {
    throw new Error(("xa-obj-elf-emit: unsupported AArch64 text reloc kind: " + al_str(kind)));
  }
}

/** Fused zero-tuple AArch64 `.rela.text` emitter writing directly to bounded 512-entry blocks. */
// local
function xaObjElfEmitA64TrelocsFast(trelocs: unknown, textSz: unknown, localM: unknown, extIdxM: unknown, blk: unknown, nblk: unknown, done: unknown): unknown {
  if ((trelocs === null)) {
    return xaObjElfJoinDone(xaObjElfCloseBlk(blk, done));
  } else {
    const r = head(trelocs);
    const off = head(r);
    const r1 = tail(r);
    const kind = head(r1);
    const r2 = tail(r1);
    const skind = head(r2);
    const r3 = tail(r2);
    const sname = head(r3);
    const addend = head(tail(r3));
    if (((off < 0n) || ((off + 4n) > textSz) || (!((off & 3n) === 0n)))) {
      throw new Error(("xa-obj-elf-emit: AArch64 text reloc offset invalid/unaligned: " + al_str(off)));
    } else {
      const ki = xaObjElfA64KindInfo(kind);
      const rtype = head(ki);
      const isExt = (al_truthy(tail(ki)) ? (al_eq(skind, sym("ext")) || al_equal(skind, "ext")) : null);
      const lr = (al_truthy(isExt) ? null : xaObjElfResolveLocalFast(skind, sname, localM));
      const sidx = (al_truthy(isExt) ? xaObjElfResolveExt(sname, extIdxM) : head(lr));
      const ra = (al_truthy(isExt) ? addend : (tail(lr) + addend));
      const _align = (((rtype === 286n) && (!((ra & 7n) === 0n))) ? (() => { throw new Error(("xa-obj-elf-emit: misaligned 8B target for a64-ldst64-lo12: " + sname)); })() : (((rtype === 285n) && (!((ra & 3n) === 0n))) ? (() => { throw new Error(("xa-obj-elf-emit: misaligned 4B target for a64-ldst32-lo12: " + sname)); })() : (((rtype === 284n) && (!((ra & 1n) === 0n))) ? (() => { throw new Error(("xa-obj-elf-emit: misaligned 2B target for a64-ldst16-lo12: " + sname)); })() : null)));
      const _chk = xaObjElfChkPicAddend(ra, sname);
      const flush = al_bool((nblk >= 512n));
      const done1 = (al_truthy(flush) ? xaObjElfCloseBlk(blk, done) : done);
      const blk0 = (al_truthy(flush) ? null : blk);
      const blk1 = cons(bytesU64(ra), cons(bytesU32(sidx), cons(bytesU32(rtype), cons(bytesU64(off), blk0))));
      return xaObjElfEmitA64TrelocsFast(tail(trelocs), textSz, localM, extIdxM, blk1, al_wrap(((al_truthy(flush) ? 0n : nblk) + 1n)), done1);
    }
  }
}

/** Fused zero-tuple `.rela.data` emitter writing directly to bounded 512-entry blocks. */
// local
function xaObjElfEmitDrelocsFast(drelocs: unknown, rtypeS: unknown, dataSz: unknown, localM: unknown, extIdxM: unknown, blk: unknown, nblk: unknown, done: unknown): unknown {
  if ((drelocs === null)) {
    return xaObjElfJoinDone(xaObjElfCloseBlk(blk, done));
  } else {
    const r = head(drelocs);
    const off = head(r);
    const r1 = tail(r);
    const skind = head(r1);
    const r2 = tail(r1);
    const sname = head(r2);
    const addend = head(tail(r2));
    if (((off < 0n) || ((off + 8n) > dataSz))) {
      throw new Error(("xa-obj-elf-emit: data reloc offset out of bounds: " + al_str(off)));
    } else {
      const isExt = (al_eq(skind, sym("ext")) || al_equal(skind, "ext"));
      const lr = (al_truthy(isExt) ? null : xaObjElfResolveLocalFast(skind, sname, localM));
      const sidx = (al_truthy(isExt) ? xaObjElfResolveExt(sname, extIdxM) : head(lr));
      const ra = (al_truthy(isExt) ? addend : (tail(lr) + addend));
      const flush = al_bool((nblk >= 512n));
      const done1 = (al_truthy(flush) ? xaObjElfCloseBlk(blk, done) : done);
      const blk0 = (al_truthy(flush) ? null : blk);
      const blk1 = cons(xaObjElfU64Str(ra), cons(bytesU32(sidx), cons(rtypeS, cons(bytesU64(off), blk0))));
      return xaObjElfEmitDrelocsFast(tail(drelocs), rtypeS, dataSz, localM, extIdxM, blk1, al_wrap(((al_truthy(flush) ? 0n : nblk) + 1n)), done1);
    }
  }
}

/**
 * Emit a standard ELF64 relocatable object (ET_REL) as one flat byte string from an ObjBundle (x86-64 or AArch64).
 * Sections, relocations, symbols, and strings stream into bounded string blocks to avoid per-byte cons OOM on large objects.
 */
export function xaObjElfEmit(bundle0: unknown): unknown {
  const bundle = xaObjPruneBssBundle(bundle0);
  const tmeta = xaObjElfTailMeta(bundle);
  const textSecName = nth(0n, tmeta);
  const textAlign = nth(1n, tmeta);
  const explicitSzM = nth(2n, tmeta);
  const arch = xaObjBArch(bundle);
  const textP = xaObjBText(bundle);
  const dataP = xaObjBData(bundle);
  const bssSz = xaObjBBss(bundle);
  const trelocs = xaObjBTrelocs(bundle);
  const drelocs = xaObjBDrelocs(bundle);
  const localDefs = xaObjBLocals(bundle);
  const globalDefs = xaObjBGlobals(bundle);
  const rawExts = xaObjBExts(bundle);
  const isX64 = al_equal(arch, "x86-64");
  const isA64 = al_equal(arch, "aarch64");
  const eMachine = (al_truthy(isX64) ? 62n : (al_truthy(isA64) ? 183n : (() => { throw new Error(("xa-obj-elf-emit: unsupported arch " + al_str(arch))); })()));
  const textStr = xaObjElfPayloadStr(textP);
  const dataStr = xaObjElfPayloadStr(dataP);
  const textSz = al_len(textStr);
  const dataSz = al_len(dataStr);
  const _ = (
    ((bssSz < 0n) || (textSz > 2147483647n) || (dataSz > 2147483647n) || (bssSz > 2147483647n))
      ? (() => { throw new Error("xa-obj-elf-emit: section size exceeds small-PIC 2 GiB limit"); })()
      : true
  );
  const extSyms = xaObjElfSortUniqueStrs(rawExts, null);
  const gpair = xaObjElfCheckGlobalsFast(globalDefs, textSz, dataSz, bssSz, new Map(), null);
  const gseen = head(gpair);
  const lpair = xaObjElfIndexLocalsFast(localDefs, textSz, dataSz, bssSz, new Map(), tail(gpair));
  const localM = head(lpair);
  const __2 = xaObjElfCheckExts(extSyms, gseen);
  const nxt = xaObjElfNextMap(xaObjElfSortInts(tail(lpair)), textSz, new Map());
  const nul = bytesByte(0n);
  const z8 = bytesU64(0n);
  const z4 = bytesU32(0n);
  const sym0Blk = [
    z8,
    z8,
    bytesU32(196611n),
    z4,
    z8,
    z8,
    bytesU32(131075n),
    z4,
    z8,
    z8,
    bytesU32(65539n),
    z4,
    z8,
    z8,
    z4,
    z4
  ];
  const locR = xaObjElfEmitSymsFast(localDefs, 0n, gseen, nxt, explicitSzM, true, new Map(), 1n, [nul], 1n, null, sym0Blk, 4n, null, 0n, nul);
  const firstGlobal = al_wrap((4n + head(locR)));
  const globR = xaObjElfEmitSymsFast(globalDefs, 1n, gseen, nxt, explicitSzM, null, nth(1n, locR), nth(2n, locR), nth(3n, locR), nth(4n, locR), nth(5n, locR), nth(6n, locR), nth(7n, locR), nth(8n, locR), 0n, nul);
  const extStart = al_wrap((firstGlobal + head(globR)));
  const extR = xaObjElfEmitExtsFast(extSyms, extStart, new Map(), nth(1n, globR), nth(2n, globR), nth(3n, globR), nth(4n, globR), nth(5n, globR), nth(6n, globR), nth(7n, globR), nth(8n, globR), nul);
  const extIdxM = head(extR);
  const symStr = head(tail(extR));
  const strStr = head(tail(tail(extR)));
  const strSz = head(tail(tail(tail(extR))));
  const symSz = al_len(symStr);
  const rtStr = (
    al_truthy(isX64)
      ? xaObjElfEmitX64TrelocsFast(trelocs, textSz, localM, extIdxM, null, 0n, null)
      : xaObjElfEmitA64TrelocsFast(trelocs, textSz, localM, extIdxM, null, 0n, null)
  );
  const rdStr = xaObjElfEmitDrelocsFast(drelocs, bytesU32((al_truthy(isX64) ? 1n : 257n)), dataSz, localM, extIdxM, null, 0n, null);
  const rtSz = al_len(rtStr);
  const rdSz = al_len(rdStr);
  const leafNote = (() => {
    const m = xaObjBLeafMeta(bundle);
    if ((m === null)) {
      return null;
    } else {
      return xaObjLeafElfNote(m);
    }
  })();
  const shs = xaObjElfBuildShstr(textSecName, al_bool((!(leafNote === null))));
  const shstrStr = nth(0n, shs);
  const shstrSz = al_len(shstrStr);
  const _uchk = (
    ((firstGlobal > 4294967295n) || (extStart > 4294967295n) || (strSz > 4294967295n))
      ? (() => { throw new Error("xa-obj-elf-emit: symbol/string table exceeds 32-bit ELF limit"); })()
      : true
  );
  const _achk = (
    (numberp(textAlign) && (textAlign > 0n) && ((textAlign & al_wrap((textAlign - 1n))) === 0n))
      ? true
      : (() => { throw new Error(("xa-obj-elf-emit: text section alignment must be a positive power of two: " + al_str(textAlign))); })()
  );
  const textOff = xaObjElfAlign(64n, textAlign);
  const padEhdr = al_wrap((textOff - 64n));
  const dataOff = xaObjElfAlign(al_wrap((textOff + textSz)), 16n);
  const padText = al_wrap((dataOff - al_wrap((textOff + textSz))));
  const afterData = al_wrap((dataOff + dataSz));
  const bssOff = xaObjElfAlign(afterData, 16n);
  const rtOff = xaObjElfAlign(afterData, 8n);
  const padRt = al_wrap((rtOff - afterData));
  const rdOff = al_wrap((rtOff + rtSz));
  const symOff = al_wrap((rdOff + rdSz));
  const strOff = al_wrap((symOff + symSz));
  const shstrOff = al_wrap((strOff + strSz));
  const gnustackOff = al_wrap((shstrOff + shstrSz));
  const leafOff = xaObjElfAlign(gnustackOff, 4n);
  const leafEnd = ((leafNote === null) ? gnustackOff : al_wrap((leafOff + al_len(leafNote))));
  const shdrOff = xaObjElfAlign(leafEnd, 8n);
  const padShdr = al_wrap((shdrOff - leafEnd));
  const ehdrStr = xaObjElfBlistStrLoop(reverse(xaObjElfPushEhdr(eMachine, shdrOff, ((leafNote === null) ? 10n : 11n), 8n, null)), null, 0n, null);
  const shdrRev = (() => {
    const __th_1 = null;
    const __th_2 = xaObjElfPushShdr(0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n, __th_1);
    const __th_3 = xaObjElfPushShdr(nth(1n, shs), 1n, 6n, 0n, textOff, textSz, 0n, 0n, textAlign, 0n, __th_2);
    const __th_4 = xaObjElfPushShdr(nth(2n, shs), 1n, 3n, 0n, dataOff, dataSz, 0n, 0n, 16n, 0n, __th_3);
    const __th_5 = xaObjElfPushShdr(nth(3n, shs), 8n, 3n, 0n, bssOff, bssSz, 0n, 0n, 16n, 0n, __th_4);
    const __th_6 = xaObjElfPushShdr(nth(4n, shs), 4n, 64n, 0n, rtOff, rtSz, 6n, 1n, 8n, 24n, __th_5);
    const __th_7 = xaObjElfPushShdr(nth(5n, shs), 4n, 64n, 0n, rdOff, rdSz, 6n, 2n, 8n, 24n, __th_6);
    const __th_8 = xaObjElfPushShdr(nth(6n, shs), 2n, 0n, 0n, symOff, symSz, 7n, firstGlobal, 8n, 24n, __th_7);
    const __th_9 = xaObjElfPushShdr(nth(7n, shs), 3n, 0n, 0n, strOff, strSz, 0n, 0n, 1n, 0n, __th_8);
    const __th_10 = xaObjElfPushShdr(nth(8n, shs), 3n, 0n, 0n, shstrOff, shstrSz, 0n, 0n, 1n, 0n, __th_9);
    const __th_11 = xaObjElfPushShdr(nth(9n, shs), 1n, 0n, 0n, gnustackOff, 0n, 0n, 0n, 1n, 0n, __th_10);
    return xaBeLeafElfNoteShdr(leafNote, nth(10n, shs), leafOff, __th_11);
  })();
  const shdrStr = xaObjElfBlistStrLoop(reverse(shdrRev), null, 0n, null);
  return bytesConcat(
    [
      ehdrStr,
      xaObjElfZerosStr(padEhdr),
      textStr,
      xaObjElfZerosStr(padText),
      dataStr,
      xaObjElfZerosStr(padRt),
      rtStr,
      rdStr,
      symStr,
      strStr,
      shstrStr,
      ((leafNote === null) ? "" : xaObjElfZerosStr(al_wrap((leafOff - gnustackOff)))),
      ((leafNote === null) ? "" : leafNote),
      xaObjElfZerosStr(padShdr),
      shdrStr
    ]
  );
}

/** Convert a list of byte integers (0..255) into a list of 1-byte strings for bytes-concat. */
export function xaObjBytesToStrs(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    return xaObjBytesToStrs(tail(xs), cons(bytesByte(head(xs)), acc));
  }
}

/** Write a raw object binary string (or byte list, streamed in bounded 4 KiB blocks) directly to disk at path. */
/** @caps !fs-rw */
export function xaObjWriteFile(path: unknown, byteList: unknown): unknown {
  const bin = (stringp(byteList) ? byteList : xaObjElfBlistStrLoop(byteList, null, 0n, null));
  return writeFile(path, bin);
}

/** Report whether GPR `r` is a SysV callee-saved register allowed in a framed prologue save list (excluding rbp/rsp). */
// local
function xaFfiCstrCsaveRegP(r: unknown): unknown {
  return (numberp(r) ? xaBeX64LeafInP(r, [3n, 12n, 13n, 14n, 15n]) : null);
}

/** Report whether GPR `r` is volatile or saved by the function's own prologue. */
// local
function xaFfiCstrRegOkP(r: unknown, allowed: unknown): unknown {
  return (numberp(r) ? al_or(xaBeX64LeafRegOkP(r), () => xaBeX64LeafInP(r, allowed)) : null);
}

/**
 * Parse optional counted/NHR frame prologue right after entry label & stripped stack guard.
 * Returns `(list framed-p saved-pairs pro-ir rest)` or `'fail`.
 */
// local
function xaFfiCstrParseProPush(xs: unknown, slotOff: unknown, saved: unknown, pro: unknown): unknown {
  if ((pairp(xs) &&
    pairp(head(xs)) &&
    al_equal(head(head(xs)), 18n) &&
    al_truthy(xaFfiCstrCsaveRegP(nth(1n, head(xs)))))) {
    return xaFfiCstrParseProPush(tail(xs), al_wrap((slotOff - 8n)), cons(cons(nth(1n, head(xs)), slotOff), saved), cons(head(xs), pro));
  } else if ((pairp(xs) && pairp(head(xs)) && al_equal(head(head(xs)), 20n) && numberp(nth(1n, head(xs))))) {
    return xaFfiCstrParseProPush(tail(xs), al_wrap((slotOff - 8n)), saved, cons(head(xs), pro));
  } else {
    return [xs, saved, pro];
  }
}

/** Parse optional `sub rsp, imm` and raw callee-saved saves `mov [rbp + neg], reg` at end of prologue. */
// local
function xaFfiCstrParseProRaw(xs: unknown, saved: unknown, pro: unknown): unknown {
  if ((pairp(xs) &&
    pairp(head(xs)) &&
    al_equal(head(head(xs)), 3n) &&
    al_equal(nth(1n, head(xs)), 5n) &&
    numberp(nth(2n, head(xs))) &&
    (nth(2n, head(xs)) < 0n) &&
    al_truthy(xaFfiCstrCsaveRegP(nth(3n, head(xs)))))) {
    return xaFfiCstrParseProRaw(tail(xs), cons(cons(nth(3n, head(xs)), nth(2n, head(xs))), saved), cons(head(xs), pro));
  } else if ((pairp(xs) &&
    pairp(head(xs)) &&
    al_equal(head(head(xs)), 142n) &&
    al_equal(nth(1n, head(xs)), 5n) &&
    numberp(nth(2n, head(xs))) &&
    (nth(2n, head(xs)) < 0n))) {
    return xaFfiCstrParseProRaw(tail(xs), saved, cons(head(xs), pro));
  } else {
    return [xs, saved, pro];
  }
}

/** Parse optional standard Alien frame prologue from `xs`; returns `(list framed-p saved-pairs pro-ir rest)` or `'fail`. */
// local
function xaFfiCstrParsePrologue(xs: unknown): unknown {
  if ((!(pairp(xs) && al_equal(head(xs), [18n, 5n])))) {
    return [null, null, null, xs];
  } else if ((!(pairp(tail(xs)) &&
    al_equal(nth(1n, xs), [1n, 5n, 4n]) &&
    pairp(tail(tail(xs))) &&
    pairp(nth(2n, xs)) &&
    al_equal(head(nth(2n, xs)), 20n)))) {
    return sym("fail");
  } else {
    const p0 = [nth(2n, xs), nth(1n, xs), nth(0n, xs)];
    const p1 = xaFfiCstrParseProPush(tail(tail(tail(xs))), -16n, null, p0);
    const r1 = nth(0n, p1);
    const hasSub = (
      pairp(r1) &&
      (
        pairp(head(r1)) &&
        (
          al_equal(head(head(r1)), 12n) &&
          (
            al_equal(nth(1n, head(r1)), 4n) &&
            (
              numberp(nth(2n, head(r1))) &&
              (al_bool((nth(2n, head(r1)) > 0n)) && al_bool((nth(2n, head(r1)) <= 2048n)))
            )
          )
        )
      )
    );
    const r2 = (al_truthy(hasSub) ? tail(r1) : r1);
    const pro2 = (al_truthy(hasSub) ? cons(head(r1), nth(2n, p1)) : nth(2n, p1));
    const p2 = xaFfiCstrParseProRaw(r2, nth(1n, p1), pro2);
    return [true, reverse(nth(1n, p2)), reverse(nth(2n, p2)), nth(0n, p2)];
  }
}

/** Extract just the register numbers from `saved-pairs` `((reg . off) ...)`. */
// local
function xaFfiCstrSavedRegs(pairs: unknown, acc: unknown): unknown {
  if ((pairs === null)) {
    return acc;
  } else {
    return xaFfiCstrSavedRegs(tail(pairs), cons(head(head(pairs)), acc));
  }
}

/** Check whether a non-entry MIR block unconditionally executes a cold bailout `call`/`jmp` before any other exit. */
// local
function xaFfiCstrMirBailBlkP(xs: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if (al_truthy(xaBeX64LeafStackChkP(xs))) {
    return xaFfiCstrMirBailBlkP(tail(tail(tail(xs))));
  } else if ((!pairp(head(xs)))) {
    return null;
  } else {
    const op = head(head(xs));
    if ((al_equal(op, 9n) || al_equal(op, 7n))) {
      return xaFfiCstrRtBailP(nth(1n, head(xs)));
    } else if ((al_equal(op, 5n) || al_equal(op, 6n) || al_equal(op, 8n) || al_equal(op, 21n))) {
      return null;
    } else {
      return xaFfiCstrMirBailBlkP(tail(xs));
    }
  }
}

/** Map MIR call/tail-jump target `tgt` to either a whitelisted `rt_lib_cstr_*` helper or a cloned user label in `cl-map`. */
// local
function xaFfiCstrMapCallee(tgt: unknown, clMap: unknown): unknown {
  const rt = xaFfiCstrRtMap(tgt);
  if ((!(rt === null))) {
    return rt;
  } else {
    return (clMap.get(tgt) ?? null);
  }
}

/** Report whether flags in `live` are dead starting at `xs` (supporting frame/string loads and calls). */
// local
function xaFfiCstrFlagsDeadP(xs: unknown, live: unknown, tails: unknown, seen: unknown): unknown {
  if ((live === null)) {
    return true;
  } else if (((xs === null) || (!pairp(head(xs))))) {
    return null;
  } else if ((al_equal(head(head(xs)), 21n) || al_equal(head(head(xs)), 9n))) {
    return true;
  } else if (al_equal(head(head(xs)), 0n)) {
    if (seen.has(nth(1n, head(xs)))) {
      return null;
    } else {
      return xaFfiCstrFlagsDeadP(tail(xs), live, tails, mapPut(seen, nth(1n, head(xs)), true));
    }
  } else if (al_truthy(xaBeX64LeafInP(head(head(xs)), [7n, 8n]))) {
    const tg = nth(1n, head(xs));
    if (seen.has(tg)) {
      return null;
    } else if (tails.has(tg)) {
      return xaFfiCstrFlagsDeadP((tails.get(tg) ?? null), live, tails, mapPut(seen, tg, true));
    } else {
      return true;
    }
  } else if (al_truthy(xaBeX64LeafFlagsUseP(head(xs)))) {
    return null;
  } else if (al_truthy(xaBeX64LeafInP(head(head(xs)), [2n, 3n, 15n, 18n, 19n, 20n, 38n, 40n, 142n]))) {
    return xaFfiCstrFlagsDeadP(tail(xs), live, tails, seen);
  } else if (al_truthy(xaBeX64LeafInP(
    head(head(xs)),
    [
      1n,
      4n,
      10n,
      11n,
      12n,
      13n,
      14n,
      16n,
      22n,
      23n,
      24n,
      25n,
      26n,
      27n,
      28n,
      31n,
      32n,
      33n,
      34n,
      35n,
      36n,
      37n,
      51n,
      191n,
      56n,
      57n,
      58n,
      61n,
      62n,
      67n,
      69n,
      77n,
      78n,
      79n,
      80n,
      83n,
      86n,
      87n,
      88n,
      89n,
      90n,
      91n,
      92n,
      94n,
      152n,
      168n,
      184n,
      185n,
      189n,
      195n,
      137n,
      183n,
      138n,
      207n,
      139n,
      141n,
      145n,
      148n,
      163n,
      262n
    ]
  ))) {
    return xaFfiCstrFlagsDeadP(tail(xs), xaBeX64LeafMinus(live, xaBeX64LeafFlagsDef(head(xs)), null), tails, seen);
  } else {
    return null;
  }
}

/** Report whether MIR instruction `ins` may read GPR `r` (supporting memory loads/stores, calls, and frame ops). */
// local
function xaFfiCstrReadsRegP(ins: unknown, r: unknown): unknown {
  const op = head(ins);
  if (al_truthy(xaBeX64LeafInP(
    op,
    [
      0n,
      4n,
      5n,
      6n,
      7n,
      8n,
      15n,
      16n,
      19n,
      20n,
      21n,
      51n,
      80n,
      83n,
      86n,
      87n,
      88n,
      89n,
      90n,
      91n,
      94n,
      152n,
      168n,
      184n,
      185n,
      191n,
      195n,
      262n
    ]
  ))) {
    return null;
  } else if (al_equal(op, 9n)) {
    return xaBeX64LeafRegOkP(r);
  } else if ((al_equal(op, 2n) || al_equal(op, 38n))) {
    return al_equal(nth(2n, ins), r);
  } else if (al_equal(op, 3n)) {
    return (al_equal(nth(1n, ins), r) || al_equal(nth(3n, ins), r));
  } else if ((al_equal(op, 142n) || al_equal(op, 18n))) {
    return al_equal(nth(1n, ins), r);
  } else if (al_equal(op, 40n)) {
    return (al_equal(nth(2n, ins), r) || al_equal(nth(3n, ins), r));
  } else {
    return xaBeX64LeafReadsRegP(ins, r);
  }
}

/** Report whether MIR instruction `ins` may write GPR `r`. */
// local
function xaFfiCstrWritesRegP(ins: unknown, r: unknown): unknown {
  const op = head(ins);
  if (al_truthy(xaBeX64LeafInP(
    op,
    [
      0n,
      3n,
      5n,
      6n,
      7n,
      8n,
      10n,
      13n,
      18n,
      20n,
      21n,
      22n,
      28n,
      51n,
      79n,
      83n,
      86n,
      87n,
      88n,
      89n,
      90n,
      91n,
      92n,
      94n,
      142n,
      152n,
      168n,
      184n,
      185n,
      191n,
      195n,
      262n
    ]
  ))) {
    return null;
  } else if (al_equal(op, 9n)) {
    return xaBeX64LeafRegOkP(r);
  } else if (al_truthy(xaBeX64LeafInP(op, [76n, 140n, 145n]))) {
    return al_equal(nth(2n, ins), r);
  } else if (al_truthy(xaBeX64LeafInP(
    op,
    [
      1n,
      2n,
      4n,
      11n,
      12n,
      14n,
      15n,
      16n,
      19n,
      23n,
      24n,
      25n,
      26n,
      27n,
      29n,
      30n,
      31n,
      32n,
      33n,
      34n,
      35n,
      36n,
      37n,
      38n,
      40n,
      56n,
      57n,
      58n,
      61n,
      62n,
      67n,
      69n,
      77n,
      78n,
      80n,
      137n,
      138n,
      139n,
      141n,
      148n,
      163n,
      183n,
      189n,
      207n
    ]
  ))) {
    return al_equal(nth(1n, ins), r);
  } else {
    return true;
  }
}

/** Report whether MIR instruction `ins` unconditionally overwrites GPR `r` without reading `r`. */
// local
function xaFfiCstrDefsRegP(ins: unknown, r: unknown): unknown {
  const op = head(ins);
  if (al_equal(op, 9n)) {
    return (
      al_truthy(xaBeX64LeafRegOkP(r))
        ? (
          al_bool((!(al_equal(r, 7n)))) &&
          (
            al_bool((!(al_equal(r, 6n)))) &&
            (
              al_bool((!(al_equal(r, 2n)))) &&
              (
                al_bool((!(al_equal(r, 1n)))) &&
                (al_bool((!(al_equal(r, 8n)))) && al_bool((!(al_equal(r, 9n)))))
              )
            )
          )
        )
        : null
    );
  } else if ((al_equal(op, 15n) || al_equal(op, 70n))) {
    return al_equal(nth(1n, ins), r);
  } else if ((al_equal(op, 2n) || al_equal(op, 38n))) {
    return (al_equal(nth(1n, ins), r) && al_bool((!(al_equal(nth(2n, ins), r)))));
  } else if (al_equal(op, 40n)) {
    return (
      al_equal(nth(1n, ins), r) &&
      (al_bool((!(al_equal(nth(2n, ins), r)))) && al_bool((!(al_equal(nth(3n, ins), r)))))
    );
  } else {
    return xaBeX64LeafPureDefP(ins, r);
  }
}

/** Worklist check proving GPR `r` is dead on every path in `wl` (fails closed at end-of-stream). */
// local
function xaFfiCstrRegDeadWl(wl: unknown, r: unknown, tails: unknown, seen: unknown): unknown {
  if ((wl === null)) {
    return true;
  } else {
    const xs = head(wl);
    const rest = tail(wl);
    if (((xs === null) || (!pairp(head(xs))))) {
      return null;
    } else if (((al_equal(r, 0n) || al_equal(r, 10n) || al_equal(r, 11n)) &&
      al_truthy(xaFfiCstrMirBailBlkP(xs)))) {
      return xaFfiCstrRegDeadWl(rest, r, tails, seen);
    } else if (al_equal(head(head(xs)), 21n)) {
      if (al_equal(r, 0n)) {
        return null;
      } else {
        return xaFfiCstrRegDeadWl(rest, r, tails, seen);
      }
    } else if (al_equal(head(head(xs)), 9n)) {
      if ((al_equal(r, 10n) || al_equal(r, 11n) || al_equal(r, 0n))) {
        return xaFfiCstrRegDeadWl(rest, r, tails, seen);
      } else {
        return null;
      }
    } else if (al_equal(head(head(xs)), 0n)) {
      const l = nth(1n, head(xs));
      if (seen.has(l)) {
        return xaFfiCstrRegDeadWl(rest, r, tails, seen);
      } else {
        return xaFfiCstrRegDeadWl(cons(tail(xs), rest), r, tails, mapPut(seen, l, true));
      }
    } else if (al_truthy(xaBeX64LeafInP(head(head(xs)), [7n, 8n]))) {
      const tg = nth(1n, head(xs));
      if (seen.has(tg)) {
        return xaFfiCstrRegDeadWl(rest, r, tails, seen);
      } else if (tails.has(tg)) {
        return xaFfiCstrRegDeadWl(cons((tails.get(tg) ?? null), rest), r, tails, mapPut(seen, tg, true));
      } else if ((al_equal(r, 0n) || al_equal(r, 10n) || al_equal(r, 11n))) {
        return xaFfiCstrRegDeadWl(rest, r, tails, seen);
      } else {
        return null;
      }
    } else if (al_truthy(xaBeX64LeafInP(head(head(xs)), [5n, 6n]))) {
      const tg = nth(2n, head(xs));
      const wl1 = cons(tail(xs), rest);
      if (seen.has(tg)) {
        return xaFfiCstrRegDeadWl(wl1, r, tails, seen);
      } else if (tails.has(tg)) {
        return xaFfiCstrRegDeadWl(cons((tails.get(tg) ?? null), wl1), r, tails, mapPut(seen, tg, true));
      } else {
        return null;
      }
    } else if (al_truthy(xaFfiCstrReadsRegP(head(xs), r))) {
      return null;
    } else if (al_truthy(xaFfiCstrDefsRegP(head(xs), r))) {
      return xaFfiCstrRegDeadWl(rest, r, tails, seen);
    } else {
      return xaFfiCstrRegDeadWl(cons(tail(xs), rest), r, tails, seen);
    }
  }
}

/** Prune redundant tag-2 checks (`lea tmp, [reg - 2]; test tmp, 7; jne trap`) at entry for proven `c-str` arg regs. */
// local
function xaFfiCstrStripTag2(xs: unknown, cregs: unknown, tails: unknown, acc: unknown): unknown {
  if (((cregs === null) || (xs === null) || (!pairp(head(xs))))) {
    return xaRevPrepend(acc, xs);
  } else if ((pairp(tail(xs)) &&
    pairp(tail(tail(xs))) &&
    pairp(nth(1n, xs)) &&
    pairp(nth(2n, xs)) &&
    al_equal(head(head(xs)), 14n) &&
    al_truthy(xaBeX64LeafInP(nth(2n, head(xs)), cregs)) &&
    al_equal(nth(3n, head(xs)), -2n) &&
    al_equal(head(nth(1n, xs)), 13n) &&
    al_equal(nth(1n, nth(1n, xs)), nth(1n, head(xs))) &&
    al_equal(nth(2n, nth(1n, xs)), 7n) &&
    al_truthy(xaBeX64LeafInP(head(nth(2n, xs)), [5n, 6n])) &&
    al_equal(nth(1n, nth(2n, xs)), "ne"))) {
    const tmp = nth(1n, head(xs));
    const rest = tail(tail(tail(xs)));
    if (((!(al_truthy(xaBeX64LeafInP(tmp, cregs)))) &&
      al_truthy(xaFfiCstrFlagsDeadP(rest, xaBeX64LeafAllFlags(), tails, new Map())) &&
      al_truthy(xaFfiCstrRegDeadWl([rest], tmp, tails, new Map())))) {
      return xaFfiCstrStripTag2(rest, cregs, tails, acc);
    } else {
      return xaRevPrepend(acc, xs);
    }
  } else if (al_equal(head(head(xs)), 1n)) {
    const dst = nth(1n, head(xs));
    const src = nth(2n, head(xs));
    const cr1 = xaBeX64LeafDropReg(dst, cregs, null);
    const cr2 = (al_truthy(xaBeX64LeafInP(src, cregs)) ? cons(dst, cr1) : cr1);
    return xaFfiCstrStripTag2(tail(xs), cr2, tails, cons(head(xs), acc));
  } else {
    return xaRevPrepend(acc, xs);
  }
}

/** Check whether a single reachable non-bailout block permits dropping an empty `rbp` frame (no rbp spills, tail calls only). */
// local
function xaFfiCstrEfInstsOkP(xs: unknown, clMap: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else {
    const ins = head(xs);
    const rest = tail(xs);
    const op = (pairp(ins) ? head(ins) : null);
    if ((al_equal(op, 9n) &&
      (!(xaFfiCstrMapCallee(nth(1n, ins), clMap) === null)) &&
      pairp(rest) &&
      al_equal(head(rest), [1n, 4n, 5n]) &&
      pairp(tail(rest)) &&
      al_equal(nth(1n, rest), [19n, 5n]) &&
      pairp(tail(tail(rest))) &&
      al_equal(nth(2n, rest), [21n]))) {
      return true;
    } else if (al_equal(op, 9n)) {
      return null;
    } else if ((al_equal(ins, [1n, 4n, 5n]) && pairp(rest) && al_equal(head(rest), [19n, 5n]))) {
      return true;
    } else if (((al_equal(op, 2n) && al_equal(nth(2n, ins), 5n)) ||
      ((al_equal(op, 3n) || al_equal(op, 142n)) && al_equal(nth(1n, ins), 5n)))) {
      return null;
    } else {
      return xaFfiCstrEfInstsOkP(rest, clMap);
    }
  }
}

/** Check whether all reachable non-bailout blocks of a zero-callee-save framed function allow empty-frame elimination. */
// local
function xaFfiCstrEmptyFrameOkP(blks: unknown, seen: unknown, bailBm: unknown, clMap: unknown): unknown {
  if ((blks === null)) {
    return true;
  } else if ((((seen.get(head(head(blks))) ?? null) === null) ||
    al_truthy((bailBm.get(head(head(blks))) ?? null)))) {
    return xaFfiCstrEmptyFrameOkP(tail(blks), seen, bailBm, clMap);
  } else if (al_truthy(xaFfiCstrEfInstsOkP(tail(head(blks)), clMap))) {
    return xaFfiCstrEmptyFrameOkP(tail(blks), seen, bailBm, clMap);
  } else {
    return null;
  }
}

/** Split entry instructions into `(pre . post)` where `pre` ends at the last straight-line `(2 dst r 6)` before any branch/38/40/write-r. */
// local
function xaFfiCstrHoistSplit(xs: unknown, r: unknown, cur: unknown, lastPre: unknown, lastPost: unknown): unknown {
  if ((xs === null)) {
    return cons(lastPre, lastPost);
  } else {
    const ins = head(xs);
    const op = (pairp(ins) ? head(ins) : null);
    if (((!numberp(op)) ||
      al_truthy(xaBeX64LeafInP(op, [5n, 6n, 7n, 8n, 9n, 21n, 38n, 40n])) ||
      al_truthy(xaFfiCstrWritesRegP(ins, r)))) {
      return cons(lastPre, lastPost);
    } else if ((al_equal(op, 2n) && al_equal(nth(2n, ins), r) && al_equal(nth(3n, ins), 6n))) {
      const cur1 = cons(ins, cur);
      return xaFfiCstrHoistSplit(tail(xs), r, cur1, reverse(cur1), tail(xs));
    } else {
      return xaFfiCstrHoistSplit(tail(xs), r, cons(ins, cur), lastPre, lastPost);
    }
  }
}

/**
 * Check whether instructions `xs` use `r` strictly as `base` of `38`/`40` (`disp >= 14`, never written, no calls/ext-tails).
 * Returns `(cons ok-p saw-byte-ld-p)`.
 */
// local
function xaFfiCstrHoistTailOk(xs: unknown, r: unknown, lm: unknown, saw: unknown): unknown {
  if ((xs === null)) {
    return cons(true, saw);
  } else {
    const ins = head(xs);
    const op = (pairp(ins) ? head(ins) : null);
    if (al_equal(op, 9n)) {
      return cons(null, null);
    } else if (((al_equal(op, 7n) || al_equal(op, 8n)) && (!(lm.has(nth(1n, ins)))))) {
      return cons(null, null);
    } else if (al_truthy(xaFfiCstrWritesRegP(ins, r))) {
      return cons(null, null);
    } else if ((al_equal(op, 38n) && al_equal(nth(2n, ins), r))) {
      if ((numberp(nth(3n, ins)) && (nth(3n, ins) >= 14n))) {
        return xaFfiCstrHoistTailOk(tail(xs), r, lm, true);
      } else {
        return cons(null, null);
      }
    } else if ((al_equal(op, 40n) && al_equal(nth(2n, ins), r))) {
      const disp = (pairp(tail(tail(tail(tail(ins))))) ? nth(4n, ins) : 0n);
      if (((!(al_equal(nth(3n, ins), r))) && numberp(disp) && (disp >= 14n))) {
        return xaFfiCstrHoistTailOk(tail(xs), r, lm, true);
      } else {
        return cons(null, null);
      }
    } else if (al_truthy(xaFfiCstrReadsRegP(ins, r))) {
      return cons(null, null);
    } else {
      return xaFfiCstrHoistTailOk(tail(xs), r, lm, saw);
    }
  }
}

/** Verify `r` satisfies loop-invariant `c_ptr` hoisting across `post` and every other reachable non-bailout block. */
// local
function xaFfiCstrHoistBlksOk(blks: unknown, seen: unknown, bailBm: unknown, entry: unknown, r: unknown, lm: unknown, saw: unknown): unknown {
  if ((blks === null)) {
    return saw;
  } else if (al_truthy((() => {
    const lbl = head(head(blks));
    return (
      al_equal(lbl, entry)
        ? true
        : (((seen.get(lbl) ?? null) === null) ? true : (bailBm.get(lbl) ?? null))
    );
  })())) {
    return xaFfiCstrHoistBlksOk(tail(blks), seen, bailBm, entry, r, lm, saw);
  } else {
    const hr = xaFfiCstrHoistTailOk(tail(head(blks)), r, lm, saw);
    if ((!al_truthy(head(hr)))) {
      return null;
    } else {
      return xaFfiCstrHoistBlksOk(tail(blks), seen, bailBm, entry, r, lm, tail(hr));
    }
  }
}

/** Find the first arg GPR in `regs` eligible for `mov r, [r + 14]` entry hoisting; returns `(r pre post)` or nil. */
// local
function xaFfiCstrFindHoist(regs: unknown, entryXs: unknown, blks: unknown, seen: unknown, bailBm: unknown, entry: unknown, lm: unknown): unknown {
  if ((regs === null)) {
    return null;
  } else {
    const r = head(regs);
    const sp = xaFfiCstrHoistSplit(entryXs, r, null, null, entryXs);
    const pr = xaFfiCstrHoistTailOk(tail(sp), r, lm, null);
    if ((al_truthy(head(pr)) &&
      al_truthy(xaFfiCstrHoistBlksOk(blks, seen, bailBm, entry, r, lm, tail(pr))))) {
      return [r, head(sp), tail(sp)];
    } else {
      return xaFfiCstrFindHoist(tail(regs), entryXs, blks, seen, bailBm, entry, lm);
    }
  }
}

/** Check one register-only scalar ALU/compare/shift/cmov/setcc instruction against `allowed` GPRs. */
// local
function xaFfiCstrAluOkP(ins: unknown, allowed: unknown): unknown {
  const op = (pairp(ins) ? head(ins) : null);
  if ((!numberp(op))) {
    return null;
  } else if (((op === 51n) || (op === 191n))) {
    return true;
  } else if (al_truthy(xaBeX64LeafInP(
    op,
    [1n, 14n, 22n, 23n, 24n, 25n, 26n, 27n, 28n, 29n, 30n, 37n, 56n, 69n, 77n, 78n, 189n, 139n, 163n]
  ))) {
    return (
      al_truthy(xaFfiCstrRegOkP(nth(1n, ins), allowed))
        ? xaFfiCstrRegOkP(nth(2n, ins), allowed)
        : null
    );
  } else if (al_truthy(xaBeX64LeafInP(
    op,
    [
      4n,
      10n,
      11n,
      12n,
      13n,
      31n,
      32n,
      33n,
      34n,
      35n,
      36n,
      57n,
      58n,
      61n,
      62n,
      67n,
      137n,
      183n,
      138n,
      207n,
      141n
    ]
  ))) {
    return xaFfiCstrRegOkP(nth(1n, ins), allowed);
  } else if ((op === 148n)) {
    return (
      al_truthy(xaFfiCstrRegOkP(nth(1n, ins), allowed))
        ? (
          al_truthy(xaFfiCstrRegOkP(nth(2n, ins), allowed))
            ? xaFfiCstrRegOkP(nth(3n, ins), allowed)
            : null
        )
        : null
    );
  } else if ((op === 76n)) {
    return (
      al_truthy(xaFfiCstrRegOkP(nth(2n, ins), allowed))
        ? xaFfiCstrRegOkP(nth(3n, ins), allowed)
        : null
    );
  } else if ((op === 140n)) {
    return xaFfiCstrRegOkP(nth(2n, ins), allowed);
  } else if ((op === 145n)) {
    return (
      al_truthy(xaBeX64LeafInP(nth(1n, ins), [8n, 16n, 32n]))
        ? (
          al_truthy(xaFfiCstrRegOkP(nth(2n, ins), allowed))
            ? xaFfiCstrRegOkP(nth(3n, ins), allowed)
            : null
        )
        : null
    );
  } else if ((op === 16n)) {
    return (al_truthy(xaFfiCstrRegOkP(nth(1n, ins), allowed)) ? al_equal(nth(2n, ins), "rt_val_t") : null);
  } else if ((op === 15n)) {
    return (
      al_truthy(xaFfiCstrRegOkP(nth(1n, ins), allowed))
        ? (
          stringp(nth(2n, ins))
            ? al_or(
              ((al_len(nth(2n, ins)) >= 5n) ? stringEqAt(nth(2n, ins), 0n, "xstr_") : null),
              () => ((al_len(nth(2n, ins)) >= 7n) ? stringEqAt(nth(2n, ins), 0n, "xbx_db_") : null)
            )
            : null
        )
        : null
    );
  } else {
    return null;
  }
}

/** Scan one non-bailout MIR block for reachable successor labels; external tail-jumps and cold bail tails are allowed. */
// local
function xaFfiCstrMirSuccs(xs: unknown, lm: unknown, clMap: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return cons(acc, true);
  } else if (al_truthy(xaFfiCstrMirBailBlkP(xs))) {
    return cons(acc, null);
  } else {
    const ins = head(xs);
    const op = (pairp(ins) ? head(ins) : null);
    if (al_equal(op, 21n)) {
      return cons(acc, null);
    } else if ((al_equal(op, 7n) || al_equal(op, 8n))) {
      const tg = nth(1n, ins);
      if (lm.has(tg)) {
        return cons(cons(tg, acc), null);
      } else if ((!(xaFfiCstrMapCallee(tg, clMap) === null))) {
        return cons(acc, null);
      } else {
        return sym("fail");
      }
    } else if ((al_equal(op, 5n) || al_equal(op, 6n))) {
      if (lm.has(nth(2n, ins))) {
        return xaFfiCstrMirSuccs(tail(xs), lm, clMap, cons(nth(2n, ins), acc));
      } else {
        return sym("fail");
      }
    } else {
      return xaFfiCstrMirSuccs(tail(xs), lm, clMap, acc);
    }
  }
}

/** Reachability walk over MIR blocks, treating bailout blocks as terminal leaves. */
// local
function xaFfiCstrMirReach(wl: unknown, bm: unknown, nxt: unknown, lm: unknown, clMap: unknown, bailBm: unknown, seen: unknown): unknown {
  if ((wl === null)) {
    return seen;
  } else if (al_truthy((seen.get(head(wl)) ?? null))) {
    return xaFfiCstrMirReach(tail(wl), bm, nxt, lm, clMap, bailBm, seen);
  } else if (al_truthy((bailBm.get(head(wl)) ?? null))) {
    return xaFfiCstrMirReach(tail(wl), bm, nxt, lm, clMap, bailBm, mapPut(seen, head(wl), true));
  } else {
    const sr = xaFfiCstrMirSuccs((bm.get(head(wl)) ?? null), lm, clMap, null);
    if (al_eq(sr, sym("fail"))) {
      return sym("fail");
    } else if ((al_truthy(tail(sr)) && (!nxt.has(head(wl))))) {
      return sym("fail");
    } else {
      return xaFfiCstrMirReach(xaRevPrepend(
        head(sr),
        (al_truthy(tail(sr)) ? cons((nxt.get(head(wl)) ?? null), tail(wl)) : tail(wl))
      ), bm, nxt, lm, clMap, bailBm, mapPut(seen, head(wl), true));
    }
  }
}

/** Mark every non-entry MIR block that unconditionally calls/jumps to a bailout routine. */
// local
function xaFfiCstrMarkBailBlks(blks: unknown, entry: unknown, bm: unknown): unknown {
  if ((blks === null)) {
    return bm;
  } else {
    const b = head(blks);
    const lbl = head(b);
    return xaFfiCstrMarkBailBlks(tail(blks), entry, (
      ((!(al_equal(lbl, entry))) && al_truthy(xaFfiCstrMirBailBlkP(tail(b))))
        ? mapPut(bm, lbl, true)
        : bm
    ));
  }
}

/** Emit rewritten byte load (`movzx-rm8` when `idx` is nil, `movzx-rx8` when `idx` is a GPR) onto reversed `acc`. */
// local
function xaFfiCstrEmitByteLd(dst: unknown, base: unknown, idx: unknown, disp: unknown, onlyBor: unknown, hreg: unknown, pfx: unknown, cnt: unknown, rest: unknown, tails: unknown, acc: unknown): unknown {
  const nd = al_wrap((disp - 14n));
  if ((numberp(hreg) && al_equal(base, hreg))) {
    const ld = ((idx === null) ? [38n, dst, base, nd] : ((nd === 0n) ? [40n, dst, base, idx] : [40n, dst, base, idx, nd]));
    return cons(cnt, cons(ld, acc));
  } else {
    const ld = ((idx === null) ? [38n, dst, 11n, nd] : ((nd === 0n) ? [40n, dst, 11n, idx] : [40n, dst, 11n, idx, nd]));
    const r11Ok = (al_equal(dst, 11n) ? true : xaFfiCstrRegDeadWl([rest], 11n, tails, new Map()));
    if ((!al_truthy(r11Ok))) {
      return sym("fail");
    } else if (al_truthy(onlyBor)) {
      return cons(al_wrap((cnt + 1n)), cons(ld, cons([2n, 11n, base, 14n], acc)));
    } else if ((!(al_truthy(xaFfiCstrFlagsDeadP(rest, xaBeX64LeafAllFlags(), tails, new Map()))))) {
      return sym("fail");
    } else {
      const lDn = (pfx + ("bd_" + al_str(cnt)));
      return cons(
        al_wrap((cnt + 1n)),
        xaRevPrepend(
          [
            [2n, 11n, base, -2n],
            [28n, 11n, 11n],
            [2n, 11n, base, 14n],
            [5n, "s", lDn],
            [14n, 11n, base, 14n],
            [0n, lDn],
            ld
          ],
          acc
        )
      );
    }
  }
}

/**
 * Emit one reachable non-bailout MIR block's verified/rewritten instructions onto reversed `acc`.
 * `cfg` is `(lm cl-map allowed framed-p drop-frame only-bor hreg l-bail pfx tails nxt)`. Returns `(acc cnt ub)` or `'fail`.
 */
// local
function xaFfiCstrEmitInsts(xs: unknown, fall: unknown, cfg: unknown, cnt: unknown, ub: unknown, dead: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return [acc, cnt, ub];
  } else {
    const lm = nth(0n, cfg);
    const clMap = nth(1n, cfg);
    const allowed = nth(2n, cfg);
    const framedP = nth(3n, cfg);
    const dropFr = nth(4n, cfg);
    const onlyBor = nth(5n, cfg);
    const hreg = nth(6n, cfg);
    const lBail = nth(7n, cfg);
    const pfx = nth(8n, cfg);
    const tails = nth(9n, cfg);
    const ins = head(xs);
    const rest = tail(xs);
    const op = (pairp(ins) ? head(ins) : null);
    if (al_truthy(dead)) {
      return xaFfiCstrEmitInsts(rest, fall, cfg, cnt, ub, true, ((al_equal(ins, [51n]) || al_equal(ins, [191n])) ? cons(ins, acc) : acc));
    } else if (al_truthy(xaFfiCstrMirBailBlkP(xs))) {
      return [cons([7n, lBail], acc), cnt, true];
    } else if ((al_truthy(dropFr) &&
      al_equal(op, 9n) &&
      pairp(rest) &&
      al_equal(head(rest), [1n, 4n, 5n]) &&
      pairp(tail(rest)) &&
      al_equal(nth(1n, rest), [19n, 5n]) &&
      pairp(tail(tail(rest))) &&
      al_equal(nth(2n, rest), [21n]))) {
      const mp = xaFfiCstrMapCallee(nth(1n, ins), clMap);
      if ((mp === null)) {
        return sym("fail");
      } else {
        return xaFfiCstrEmitInsts(tail(tail(tail(rest))), fall, cfg, cnt, ub, true, cons([7n, mp], acc));
      }
    } else if ((al_truthy(framedP) &&
      al_equal(ins, [1n, 4n, 5n]) &&
      pairp(rest) &&
      al_equal(head(rest), [19n, 5n]) &&
      pairp(tail(rest)))) {
      const ex = nth(1n, rest);
      const eop = (pairp(ex) ? head(ex) : null);
      const acc1 = (al_truthy(dropFr) ? acc : cons([19n, 5n], cons([1n, 4n, 5n], acc)));
      if (al_equal(eop, 21n)) {
        return xaFfiCstrEmitInsts(tail(tail(rest)), fall, cfg, cnt, ub, true, cons(ex, acc1));
      } else if (al_equal(eop, 7n)) {
        const mp = xaFfiCstrMapCallee(nth(1n, ex), clMap);
        if ((mp === null)) {
          return sym("fail");
        } else {
          return xaFfiCstrEmitInsts(tail(tail(rest)), fall, cfg, cnt, ub, true, cons([7n, mp], acc1));
        }
      } else {
        return sym("fail");
      }
    } else if (((!al_truthy(framedP)) && al_equal(op, 21n))) {
      return xaFfiCstrEmitInsts(rest, fall, cfg, cnt, ub, true, cons(ins, acc));
    } else if ((al_equal(op, 7n) || al_equal(op, 8n))) {
      const tg = nth(1n, ins);
      if (lm.has(tg)) {
        return xaFfiCstrEmitInsts(rest, fall, cfg, cnt, ub, true, cons([7n, (lm.get(tg) ?? null)], acc));
      } else if (((!al_truthy(framedP)) && (!(xaFfiCstrMapCallee(tg, clMap) === null)))) {
        return xaFfiCstrEmitInsts(rest, fall, cfg, cnt, ub, true, cons([7n, xaFfiCstrMapCallee(tg, clMap)], acc));
      } else {
        return sym("fail");
      }
    } else if ((al_equal(op, 5n) || al_equal(op, 6n))) {
      if ((stringp(nth(1n, ins)) && lm.has(nth(2n, ins)))) {
        return xaFfiCstrEmitInsts(rest, fall, cfg, cnt, ub, null, cons([5n, nth(1n, ins), (lm.get(nth(2n, ins)) ?? null)], acc));
      } else {
        return sym("fail");
      }
    } else if ((al_truthy(framedP) && (!al_truthy(dropFr)) && al_equal(op, 9n))) {
      const mp = xaFfiCstrMapCallee(nth(1n, ins), clMap);
      if ((mp === null)) {
        return sym("fail");
      } else {
        return xaFfiCstrEmitInsts(rest, fall, cfg, cnt, true, null, cons([5n, "e", lBail], cons([10n, 0n, 15n], cons([9n, mp], acc))));
      }
    } else if (al_equal(op, 2n)) {
      const d = nth(1n, ins);
      const b = nth(2n, ins);
      const disp = nth(3n, ins);
      if ((al_truthy(xaFfiCstrRegOkP(d, allowed)) &&
        numberp(disp) &&
        ((al_truthy(framedP) && (!al_truthy(dropFr)) && al_equal(b, 5n) && (disp < 0n)) ||
          (al_truthy(xaFfiCstrRegOkP(b, allowed)) &&
            (al_equal(disp, 6n) || (al_equal(d, b) && al_equal(b, hreg) && al_equal(disp, 14n))))))) {
        return xaFfiCstrEmitInsts(rest, fall, cfg, cnt, ub, null, cons(ins, acc));
      } else {
        return sym("fail");
      }
    } else if (al_equal(op, 3n)) {
      if ((al_truthy(framedP) &&
        (!al_truthy(dropFr)) &&
        al_equal(nth(1n, ins), 5n) &&
        numberp(nth(2n, ins)) &&
        (nth(2n, ins) < 0n) &&
        al_truthy(xaFfiCstrRegOkP(nth(3n, ins), allowed)))) {
        return xaFfiCstrEmitInsts(rest, fall, cfg, cnt, ub, null, cons(ins, acc));
      } else {
        return sym("fail");
      }
    } else if (al_equal(op, 142n)) {
      if ((al_truthy(framedP) &&
        (!al_truthy(dropFr)) &&
        al_equal(nth(1n, ins), 5n) &&
        numberp(nth(2n, ins)) &&
        (nth(2n, ins) < 0n) &&
        numberp(nth(3n, ins)))) {
        return xaFfiCstrEmitInsts(rest, fall, cfg, cnt, ub, null, cons(ins, acc));
      } else {
        return sym("fail");
      }
    } else if (al_equal(op, 38n)) {
      const d = nth(1n, ins);
      const b = nth(2n, ins);
      const disp = nth(3n, ins);
      if ((al_truthy(xaFfiCstrRegOkP(d, allowed)) &&
        al_truthy(xaFfiCstrRegOkP(b, allowed)) &&
        (!(al_equal(b, 11n))) &&
        numberp(disp) &&
        (disp >= 14n))) {
        const br = xaFfiCstrEmitByteLd(d, b, null, disp, onlyBor, hreg, pfx, cnt, xaAppendFast(rest, fall), tails, acc);
        if (al_eq(br, sym("fail"))) {
          return sym("fail");
        } else {
          return xaFfiCstrEmitInsts(rest, fall, cfg, head(br), ub, null, tail(br));
        }
      } else {
        return sym("fail");
      }
    } else if (al_equal(op, 40n)) {
      const d = nth(1n, ins);
      const b = nth(2n, ins);
      const ix = nth(3n, ins);
      const disp = (pairp(tail(tail(tail(tail(ins))))) ? nth(4n, ins) : 0n);
      if ((al_truthy(xaFfiCstrRegOkP(d, allowed)) &&
        al_truthy(xaFfiCstrRegOkP(b, allowed)) &&
        al_truthy(xaFfiCstrRegOkP(ix, allowed)) &&
        (!(al_equal(b, 11n))) &&
        (!(al_equal(ix, 11n))) &&
        numberp(disp) &&
        (disp >= 14n))) {
        const br = xaFfiCstrEmitByteLd(d, b, ix, disp, onlyBor, hreg, pfx, cnt, xaAppendFast(rest, fall), tails, acc);
        if (al_eq(br, sym("fail"))) {
          return sym("fail");
        } else {
          return xaFfiCstrEmitInsts(rest, fall, cfg, head(br), ub, null, tail(br));
        }
      } else {
        return sym("fail");
      }
    } else if (al_truthy(xaFfiCstrAluOkP(ins, allowed))) {
      return xaFfiCstrEmitInsts(rest, fall, cfg, cnt, ub, null, cons(ins, acc));
    } else {
      return sym("fail");
    }
  }
}

/** Emit all reachable blocks of one cloned MIR function onto reversed `acc`, replacing bailout blocks with `jmp l-bail`. */
// local
function xaFfiCstrEmitBlks(blks: unknown, seen: unknown, bailBm: unknown, cfg: unknown, proIr: unknown, entry: unknown, cnt: unknown, ub: unknown, acc: unknown): unknown {
  if ((blks === null)) {
    return [acc, ub];
  } else if (((seen.get(head(head(blks))) ?? null) === null)) {
    return xaFfiCstrEmitBlks(tail(blks), seen, bailBm, cfg, proIr, entry, cnt, ub, acc);
  } else {
    const b = head(blks);
    const lbl = head(b);
    const lm = nth(0n, cfg);
    const lBail = nth(7n, cfg);
    const tails = nth(9n, cfg);
    const nxt = nth(10n, cfg);
    const fall = (
      nxt.has(lbl)
        ? cons([0n, (nxt.get(lbl) ?? null)], (tails.get((nxt.get(lbl) ?? null)) ?? null))
        : null
    );
    const acc0 = cons([0n, (lm.get(lbl) ?? null)], acc);
    const acc1 = (al_equal(lbl, entry) ? xaRevPrepend(proIr, acc0) : acc0);
    if (al_truthy((bailBm.get(lbl) ?? null))) {
      return xaFfiCstrEmitBlks(tail(blks), seen, bailBm, cfg, proIr, entry, cnt, true, cons([7n, lBail], acc1));
    } else {
      const r = xaFfiCstrEmitInsts(tail(b), fall, cfg, cnt, ub, null, acc1);
      if (al_eq(r, sym("fail"))) {
        return sym("fail");
      } else {
        return xaFfiCstrEmitBlks(tail(blks), seen, bailBm, cfg, proIr, entry, nth(1n, r), nth(2n, r), nth(0n, r));
      }
    }
  }
}

/** Append callee-saved restores `(mov r, [rbp + off])` onto reversed `acc`. */
// local
function xaFfiCstrRestoreCsaves(pairs: unknown, acc: unknown): unknown {
  if ((pairs === null)) {
    return acc;
  } else {
    return xaFfiCstrRestoreCsaves(tail(pairs), cons([2n, head(head(pairs)), 5n, tail(head(pairs))], acc));
  }
}

/** Verify and clone one x86-64 MIR function for the zero-copy `c-str` leaf closure; returns IR list or nil. */
export function xaFfiCstrCloneOne(hlbl: unknown, uIr: unknown, clMap: unknown, onlyBor: unknown, cregs: unknown, lCl: unknown, pfx: unknown): unknown {
  const ir = xaNormInsts(uIr);
  const body0 = (
    (pairp(ir) && al_equal(head(ir), [0n, hlbl]))
      ? xaBeX64LeafStripGs224(xaBeX64LeafStripDbg(tail(ir), null), null)
      : sym("fail")
  );
  const lm = (
    al_eq(body0, sym("fail"))
      ? sym("fail")
      : xaBeX64LeafLabelMap(body0, hlbl, pfx, new Map(), new Map())
  );
  const sd = ((!(al_eq(lm, sym("fail")))) ? xaBeX64LeafStackChkP(body0) : null);
  const body1 = (al_eq(lm, sym("fail")) ? sym("fail") : (al_truthy(sd) ? tail(tail(tail(body0))) : body0));
  const tails0 = (al_eq(body1, sym("fail")) ? null : xaBeX64LeafLabelTails(body1, new Map()));
  const sgOk = (
    (!al_truthy(sd))
      ? true
      : (
        al_truthy(xaFfiCstrFlagsDeadP(body1, xaBeX64LeafAllFlags(), tails0, new Map()))
          ? xaFfiCstrRegDeadWl([body1], 11n, tails0, new Map())
          : null
      )
  );
  const pro = (
    (al_eq(body1, sym("fail")) || (!al_truthy(sgOk)) || al_truthy(xaBeX64LeafRefsP(body1, hlbl)))
      ? sym("fail")
      : xaFfiCstrParsePrologue(body1)
  );
  if (al_eq(pro, sym("fail"))) {
    return null;
  } else {
    const framedP = nth(0n, pro);
    const saved = nth(1n, pro);
    const proIr0 = nth(2n, pro);
    const rest0 = nth(3n, pro);
    const tails1 = xaBeX64LeafLabelTails(rest0, new Map());
    const rest = ((cregs === null) ? rest0 : xaFfiCstrStripTag2(rest0, cregs, tails1, null));
    const allowed = xaFfiCstrSavedRegs(saved, null);
    const blks0 = xaBeX64LeafSplit(rest, hlbl, null, null);
    const bm0 = xaBeX64LeafBlkMap(blks0, new Map());
    const nxt0 = xaBeX64LeafNextMap(blks0, new Map());
    const bailBm = xaFfiCstrMarkBailBlks(blks0, hlbl, new Map());
    const seen = xaFfiCstrMirReach([hlbl], bm0, nxt0, lm, clMap, bailBm, new Map());
    const dropFr = (
      al_truthy(framedP)
        ? (
          (saved === null)
            ? ((!(al_eq(seen, sym("fail")))) ? xaFfiCstrEmptyFrameOkP(blks0, seen, bailBm, clMap) : null)
            : null
        )
        : null
    );
    const proIr = (al_truthy(dropFr) ? null : proIr0);
    const hoist = (
      (al_truthy(onlyBor) && (!(al_eq(seen, sym("fail")))))
        ? xaFfiCstrFindHoist([7n, 6n, 2n, 1n, 8n, 9n], tail(head(blks0)), blks0, seen, bailBm, hlbl, lm)
        : null
    );
    const hreg = ((hoist === null) ? null : nth(0n, hoist));
    const blks = (
      (hoist === null)
        ? blks0
        : cons(
          cons(hlbl, xaAppendFast(nth(1n, hoist), cons([2n, hreg, hreg, 14n], nth(2n, hoist)))),
          tail(blks0)
        )
    );
    const lBail = (pfx + "bail");
    const tails = xaBeX64LeafLabelTails(rest, new Map());
    const cfg = [mapPut(lm, hlbl, lCl), clMap, allowed, framedP, dropFr, onlyBor, hreg, lBail, pfx, tails, nxt0];
    const er = (
      al_eq(seen, sym("fail"))
        ? sym("fail")
        : xaFfiCstrEmitBlks(blks, seen, bailBm, cfg, proIr, hlbl, 0n, null, null)
    );
    if (al_eq(er, sym("fail"))) {
      return null;
    } else {
      const racc0 = nth(0n, er);
      const ub = nth(1n, er);
      const racc = (
        (!al_truthy(ub))
          ? racc0
          : (() => {
            const b0 = cons([4n, 0n, 15n], cons([0n, lBail], racc0));
            if ((al_truthy(framedP) && (!al_truthy(dropFr)))) {
              return cons([21n], cons([19n, 5n], cons([1n, 4n, 5n], xaFfiCstrRestoreCsaves(saved, b0))));
            } else {
              return cons([21n], b0);
            }
          })()
      );
      if (al_truthy(xaBeX64LeafEndsP(racc))) {
        return reverse(racc);
      } else {
        return null;
      }
    }
  }
}

