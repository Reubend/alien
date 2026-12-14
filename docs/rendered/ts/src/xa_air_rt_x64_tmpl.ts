// [Alien pure view (ts) | 66 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const al_str = (x: any): string => (typeof x === "symbol" ? (Symbol.keyFor(x) ?? x.description ?? "") : (x === null ? "nil" : (x === true ? "t" : (x === false ? "nil" : String(x))))); // str: symbols by name, nil/bool as nil/t, integers without n
const al_truthy = (x: any) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)
const al_bool = (x: any): any => (x ? true : null); // Alien predicates return true or null (nil)
const al_or = (a: any, b: any) => (al_truthy(a) ? a : b()); // Alien `or`: first non-nil operand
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
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Abort an air-m4b compile on a malformed template table instead of linking wrong code. */
export function xaAirM4bTmplCorrupt(): unknown {
  throw new Error("Corrupt AIR M4b x86-64 runtime template table (run make templates)");
}

/** Map a byte to its 6-bit table value, or 64 when it is not a table character. */
export function xaAirM4bTmplB64Val(c: unknown): unknown {
  if (((c >= 65n) && (c <= 90n))) {
    return al_wrap((c - 65n));
  } else if (((c >= 97n) && (c <= 122n))) {
    return al_wrap((c - 71n));
  } else if (((c >= 48n) && (c <= 57n))) {
    return al_wrap((c + 4n));
  } else if ((c === 43n)) {
    return 62n;
  } else if ((c === 47n)) {
    return 63n;
  } else {
    return 64n;
  }
}

/** Build the 256-byte lookup string that maps every byte to its table value (64 for non-table bytes). */
export function xaAirM4bTmplLut(c: unknown, acc: unknown): unknown {
  if ((c < 0n)) {
    return bytesConcat(acc);
  } else {
    return xaAirM4bTmplLut(al_wrap((c - 1n)), cons(bytesByte(xaAirM4bTmplB64Val(c)), acc));
  }
}

/** Look up the 6-bit value of the table character at offset i; a non-table byte means the table is corrupt. */
export function xaAirM4bTmplCh(lut: unknown, s: unknown, i: unknown): unknown {
  const v = al_at(lut, al_at(s, i));
  if ((v > 63n)) {
    return xaAirM4bTmplCorrupt();
  } else {
    return v;
  }
}

/** Read the two-character little-endian dictionary or pool index at offset i. */
export function xaAirM4bTmplIdx(lut: unknown, s: unknown, i: unknown): unknown {
  return (xaAirM4bTmplCh(lut, s, i) | al_wrap((xaAirM4bTmplCh(lut, s, al_wrap((i + 1n))) << 6n)));
}

/** Accumulate the decimal digits of [i, j); a non-digit byte means the table is corrupt. */
export function xaAirM4bTmplNumLoop(s: unknown, i: unknown, j: unknown, acc: unknown): unknown {
  if ((i >= j)) {
    return acc;
  } else {
    const d = al_wrap((al_at(s, i) - 48n));
    if (((d >= 0n) && (d <= 9n))) {
      return xaAirM4bTmplNumLoop(s, al_wrap((i + 1n)), j, al_wrap((al_wrap((acc * 10n)) + d)));
    } else {
      return xaAirM4bTmplCorrupt();
    }
  }
}

/** Parse the non-empty unsigned decimal number occupying [i, j). */
export function xaAirM4bTmplNum(s: unknown, i: unknown, j: unknown): unknown {
  if ((i < j)) {
    return xaAirM4bTmplNumLoop(s, i, j, 0n);
  } else {
    return xaAirM4bTmplCorrupt();
  }
}

/** Test whether [i, j) holds only decimal digits. */
export function xaAirM4bTmplDigitsP(s: unknown, i: unknown, j: unknown): unknown {
  if ((i >= j)) {
    return true;
  } else if (al_truthy((() => {
    const c = al_at(s, i);
    return (al_bool((c >= 48n)) && al_bool((c <= 57n)));
  })())) {
    return xaAirM4bTmplDigitsP(s, al_wrap((i + 1n)), j);
  } else {
    return null;
  }
}

/** Parse the signed decimal 64-bit data word in [i, j) (at most 19 digits); its value may exceed the fixnum range. */
export function xaAirM4bTmplInt(s: unknown, i: unknown, j: unknown): unknown {
  const d = (((i < j) && (al_at(s, i) === 45n)) ? al_wrap((i + 1n)) : i);
  if (((d < j) && (al_wrap((j - d)) <= 19n) && al_truthy(xaAirM4bTmplDigitsP(s, d, j)))) {
    return stringToNumber(al_sub(s, i, j));
  } else {
    return xaAirM4bTmplCorrupt();
  }
}

/** Return the end of the space-delimited token starting at i, bounded by the end of its line. */
export function xaAirM4bTmplTokEnd(s: unknown, i: unknown, end: unknown): unknown {
  const sp = stringFind(s, " ", i);
  if (((sp < 0n) || (sp > end))) {
    return end;
  } else {
    return sp;
  }
}

/**
 * Decode eight table characters at i into one 48-bit little-endian value (six code bytes); the values are checked
 * together, since any non-table byte maps to 64 or more.
 */
export function xaAirM4bTmplW48(lut: unknown, s: unknown, i: unknown): unknown {
  const v0 = al_at(lut, al_at(s, i));
  const v1 = al_at(lut, al_at(s, al_wrap((i + 1n))));
  const v2 = al_at(lut, al_at(s, al_wrap((i + 2n))));
  const v3 = al_at(lut, al_at(s, al_wrap((i + 3n))));
  const v4 = al_at(lut, al_at(s, al_wrap((i + 4n))));
  const v5 = al_at(lut, al_at(s, al_wrap((i + 5n))));
  const v6 = al_at(lut, al_at(s, al_wrap((i + 6n))));
  const v7 = al_at(lut, al_at(s, al_wrap((i + 7n))));
  if (((v0 | (v1 | (v2 | (v3 | (v4 | (v5 | (v6 | v7))))))) > 63n)) {
    return xaAirM4bTmplCorrupt();
  } else {
    return (v0 | (al_wrap((v1 << 6n)) | (al_wrap((v2 << 12n)) | (al_wrap((v3 << 18n)) | (al_wrap((v4 << 24n)) | (al_wrap((v5 << 30n)) | (al_wrap((v6 << 36n)) | al_wrap((v7 << 42n)))))))));
  }
}

/** Accumulate the characters of a final partial group [i, j) little-endian, starting at bit `shift`. */
export function xaAirM4bTmplWpart(lut: unknown, s: unknown, i: unknown, j: unknown, shift: unknown, acc: unknown): unknown {
  if ((i >= j)) {
    return acc;
  } else {
    return xaAirM4bTmplWpart(lut, s, al_wrap((i + 1n)), j, al_wrap((shift + 6n)), (acc | al_wrap((xaAirM4bTmplCh(lut, s, i) << (shift & 63n)))));
  }
}

/** Return the number of bytes held by the code run [i, j). */
export function xaAirM4bTmplRunLen(i: unknown, j: unknown): unknown {
  return (al_wrap((al_wrap((j - i)) * 3n)) >> 2n);
}

/**
 * Decode the code run [i, j) onto a reversed chunk accumulator as packed words of six bytes (fewer for the tail),
 * rejecting impossible tail lengths and non-canonical padding bits.
 */
export function xaAirM4bTmplRun(lut: unknown, s: unknown, i: unknown, j: unknown, acc: unknown): unknown {
  if ((al_wrap((i + 8n)) <= j)) {
    return xaAirM4bTmplRun(lut, s, al_wrap((i + 8n)), j, cons((432345564227567616n | xaAirM4bTmplW48(lut, s, i)), acc));
  } else {
    const nc = al_wrap((j - i));
    if ((nc === 0n)) {
      return acc;
    } else {
      const nb = (al_wrap((nc * 3n)) >> 2n);
      const w = xaAirM4bTmplWpart(lut, s, i, j, 0n, 0n);
      if (((nb === (al_wrap((al_wrap((nc - 1n)) * 3n)) >> 2n)) ||
        (w >= al_wrap((1n << (al_wrap((nb * 8n)) & 63n)))))) {
        return xaAirM4bTmplCorrupt();
      } else {
        return cons((al_wrap((nb << 56n)) | w), acc);
      }
    }
  }
}

/** Decode the table characters [i, j) into a byte string. */
export function xaAirM4bTmplBytes(lut: unknown, s: unknown, i: unknown, j: unknown): unknown {
  return xaChunksToBytes(reverse(xaAirM4bTmplRun(lut, s, i, j, null)));
}

/** Collect the space-separated words of [i, end) in order. */
export function xaAirM4bTmplWords(s: unknown, i: unknown, end: unknown, acc: unknown): unknown {
  if ((i >= end)) {
    return reverse(acc);
  } else {
    const j = xaAirM4bTmplTokEnd(s, i, end);
    return xaAirM4bTmplWords(s, al_wrap((j + 1n)), end, cons(al_sub(s, i, j), acc));
  }
}

/** Decode reusable pool pieces once before workers link records, storing packed words in forward order. */
export function xaAirM4bTmplPieces(lut: unknown, s: unknown, i: unknown, end: unknown, acc: unknown): unknown {
  if ((i >= end)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const j = xaAirM4bTmplTokEnd(s, i, end);
    const words = reverse(xaAirM4bTmplRun(lut, s, i, j, null));
    return xaAirM4bTmplPieces(lut, s, al_wrap((j + 1n)), end, cons(cons(xaAirM4bTmplRunLen(i, j), words), acc));
  }
}

/**
 * Map each routine name to the start of its record (after the * of an -O2 variant line): the record's byte offset
 * shifted up by 4 bits with the shard number below it, so one map hit locates both. Returns (o1 . o2) maps.
 */
export function xaAirM4bTmplRecords(lut: unknown, s: unknown, i: unknown, n: unknown, dict_2: unknown, shard: unknown, acc: unknown, acc2: unknown): unknown {
  if ((i >= n)) {
    return cons(acc, acc2);
  } else {
    const eol = stringFind(s, "\n", i);
    const o2 = al_bool((al_at(s, i) === 42n));
    const st = (al_truthy(o2) ? al_wrap((i + 1n)) : i);
    if ((eol < al_wrap((st + 3n)))) {
      return xaAirM4bTmplCorrupt();
    } else {
      const name = al_at(dict_2, xaAirM4bTmplIdx(lut, s, st));
      const start = al_wrap((al_wrap((st << 4n)) + shard));
      if (al_truthy(o2)) {
        return xaAirM4bTmplRecords(lut, s, al_wrap((eol + 1n)), n, dict_2, shard, acc, xaSbPut(name, start, acc2));
      } else {
        return xaAirM4bTmplRecords(lut, s, al_wrap((eol + 1n)), n, dict_2, shard, xaSbPut(name, start, acc), acc2);
      }
    }
  }
}

/** Return how many shards a record start can address, so adding one past the limit fails closed instead of aliasing. */
export function xaAirM4bTmplMaxShards(): unknown {
  return 16n;
}

/** Return the offset of the optional link line at line offset i (its first byte is =), or -1 when records start there. */
export function xaAirM4bTmplLinkAt(s: unknown, i: unknown, n: unknown): unknown {
  if (((i < n) && (al_at(s, i) === 61n))) {
    return i;
  } else {
    return -1n;
  }
}

/**
 * Read the optional feature-precondition lines between link metadata and machine records (public: the MIR
 * emitter in src/xa_comp_mod_mir.aln reads them too, so a per-module XAO build must link it).
 */
export function xaAirM4bTmplReadFpre(text: unknown, i: unknown, n: unknown, p: unknown): unknown {
  if (((i >= n) || (!(al_truthy(stringEqAt(text, i, "(fpre ")))))) {
    return cons(i, p);
  } else {
    const start = al_wrap((i + 6n));
    const e = stringFind(text, " ", start);
    const eol = stringFind(text, "\n", start);
    const name = ((e > start) ? al_sub(text, start, e) : "");
    if ((al_equal(name, "") ||
      (!(eol === al_wrap((e + 10n)))) ||
      (!(al_truthy(stringEqAt(text, e, " avx2-fma)")))) ||
      al_truthy(xaSbGetVal(name, p)))) {
      return xaAirM4bTmplCorrupt();
    } else {
      return xaAirM4bTmplReadFpre(text, al_wrap((eol + 1n)), n, xaSbPut(name, true, p));
    }
  }
}

/** Parse the shard sub-index and extend the shared record and feature-precondition name maps. */
export function xaAirM4bTmplShard(lut: unknown, text: unknown, shard: unknown, o1: unknown, o2: unknown, fpre: unknown): unknown {
  const n = al_len(text);
  if ((n === 0n)) {
    return [[text, [], [], -1n], o1, o2, fpre];
  } else {
    const e1 = stringFind(text, "\n", 0n);
    const e2 = ((e1 < 0n) ? -1n : stringFind(text, "\n", al_wrap((e1 + 1n))));
    if (((e2 < 0n) || (!(al_at(text, al_wrap((n - 1n))) === 10n)))) {
      return xaAirM4bTmplCorrupt();
    } else {
      const lk = xaAirM4bTmplLinkAt(text, al_wrap((e2 + 1n)), n);
      const r0 = ((lk < 0n) ? al_wrap((e2 + 1n)) : al_wrap((stringFind(text, "\n", lk) + 1n)));
      const dict_2 = xaAirListToVec(xaAirM4bTmplWords(text, 0n, e1, null));
      const features = xaAirM4bTmplReadFpre(text, r0, n, fpre);
      const recs = xaAirM4bTmplRecords(lut, text, head(features), n, dict_2, shard, o1, o2);
      return [
        [text, dict_2, xaAirM4bTmplPieces(lut, text, al_wrap((e1 + 1n)), e2, null), lk],
        head(recs),
        tail(recs),
        tail(features)
      ];
    }
  }
}

/** Parse the shard tables in order, numbering them exactly as the record starts encode them. */
export function xaAirM4bTmplIndexLoop(lut: unknown, texts: unknown, shard: unknown, subs: unknown, o1: unknown, o2: unknown, fpre: unknown): unknown {
  if ((texts === null)) {
    return [xaAirListToVec(reverse(subs)), null, null, o1, lut, o2, fpre];
  } else if ((shard >= xaAirM4bTmplMaxShards())) {
    return xaAirM4bTmplCorrupt();
  } else {
    const r = xaAirM4bTmplShard(lut, head(texts), shard, o1, o2, fpre);
    return xaAirM4bTmplIndexLoop(lut, tail(texts), al_wrap((shard + 1n)), cons(head(r), subs), nth(1n, r), nth(2n, r), nth(3n, r));
  }
}

/**
 * Parse every shard's dictionary, pool and record starts once per air-m4b compile; the runtime workers share the
 * result. Empty shards have no records, so their routines compile live.
 */
export function xaAirM4bTmplIndex(texts: unknown): unknown {
  return xaAirM4bTmplIndexLoop(xaAirM4bTmplLut(255n, null), texts, 0n, null, new Map(), new Map(), new Map());
}

/** Expose shard feature metadata for whole-runtime equality checks. */
export function xaAirM4bTmplFpreTable(index: unknown): unknown {
  return al_at(index, 6n);
}

/** Read only the generated feature metadata without decoding machine records or allocating the large label dictionaries. */
export function xaAirM4bTmplFpreOnly(texts: unknown, p: unknown): unknown {
  if ((texts === null)) {
    return p;
  } else {
    const s = head(texts);
    const n = al_len(s);
    const e1 = ((n > 0n) ? stringFind(s, "\n", 0n) : -1n);
    const e2 = ((e1 >= 0n) ? stringFind(s, "\n", al_wrap((e1 + 1n))) : -1n);
    const lk = ((e2 >= 0n) ? xaAirM4bTmplLinkAt(s, al_wrap((e2 + 1n)), n) : -1n);
    const r0 = ((lk >= 0n) ? al_wrap((stringFind(s, "\n", lk) + 1n)) : al_wrap((e2 + 1n)));
    const next = ((e2 >= 0n) ? tail(xaAirM4bTmplReadFpre(s, r0, n, p)) : p);
    return xaAirM4bTmplFpreOnly(tail(texts), next);
  }
}

/** True when the shard records a computed AVX2/FMA precondition for this routine. */
export function xaAirM4bTmplFpreP(index: unknown, name: unknown): unknown {
  return xaSbHasP(name, xaAirM4bTmplFpreTable(index));
}

/**
 * Return the packed start of the record to link for a routine into module `mod`: its -O2 variant when the module
 * compiles at -O2 and the routine has one, else its plain record; nil when the routine has no template.
 */
export function xaAirM4bTmplFind(index: unknown, name: unknown, mod: unknown): unknown {
  const o1 = xaSbGetVal(name, al_at(index, 3n));
  if (((!(o1 === null)) && al_truthy(xaCmodO2P(mod)))) {
    const o2 = xaSbGetVal(name, al_at(index, 5n));
    if ((o2 === null)) {
      return o1;
    } else {
      return o2;
    }
  } else {
    return o1;
  }
}

/** Test whether an x86-64 IR opcode (numeric or mnemonic) is an align8/align16 directive. */
export function xaAirM4bTmplAlignOpP(op: unknown): unknown {
  const id = (numberp(op) ? op : xaOpId(op));
  return (al_bool((id === 50n)) || al_bool((id === 51n)));
}

/**
 * Test whether a routine's IR contains alignment directives, whose padding depends on the routine's entry address.
 * Tracks the maximum required alignment (0, 16, 32, or 64) across the whole routine; only 64 can short-circuit.
 */
// local
function xaAirM4bTmplAlignKindLoop(ir: unknown, best: unknown): unknown {
  if ((ir === null)) {
    return best;
  } else if ((numberp(head(head(ir))) && (head(head(ir)) === 267n))) {
    return 64n;
  } else if ((numberp(head(head(ir))) && (head(head(ir)) === 191n))) {
    return xaAirM4bTmplAlignKindLoop(tail(ir), ((best < 32n) ? 32n : best));
  } else if (al_truthy(xaAirM4bTmplAlignOpP(head(head(ir))))) {
    return xaAirM4bTmplAlignKindLoop(tail(ir), ((best < 16n) ? 16n : best));
  } else {
    return xaAirM4bTmplAlignKindLoop(tail(ir), best);
  }
}

/** Return the entry alignment requirement (0, 16, 32, or 64) of a runtime routine's IR (64 for op 267, 32 for op 191). */
export function xaAirM4bTmplAlignKind(ir: unknown): unknown {
  return xaAirM4bTmplAlignKindLoop(ir, 0n);
}

/** Backward-compatible predicate: true when the routine holds any alignment directive. */
export function xaAirM4bTmplAlignP(ir: unknown): unknown {
  return al_bool((xaAirM4bTmplAlignKind(ir) > 0n));
}

/** Compute runtime routine padding for kind (65='A': 32B at -O2 / 16B at -O1; 66='B': 32B always; 85='U': 0). */
export function xaAirM4bRtAlignPad(kind: unknown, mod: unknown, pos: unknown): unknown {
  if ((kind === 66n)) {
    return xaAlign32Pad(pos);
  } else if ((kind === 65n)) {
    if (al_truthy(xaCmodO2P(mod))) {
      return xaAlign32Pad(pos);
    } else {
      return (al_wrap((16n - (pos & 15n))) & 15n);
    }
  } else if ((kind === 85n)) {
    return 0n;
  } else {
    return xaAirM4bTmplCorrupt();
  }
}

/** Pad a runtime chunk's stream with NOPs according to alignment requirement ak (0, 16, 32, or 64) and module tier. */
export function xaAirM4bTmplAlignAk(sst: unknown, ak: unknown, mod: unknown): unknown {
  const pos = head(sst);
  const pad = ((ak === 64n) ? xaAlign64Pad(pos) : ((ak === 32n) ? xaAlign32Pad(pos) : ((ak === 16n) ? (al_truthy(xaCmodO2P(mod)) ? xaAlign32Pad(pos) : (al_wrap((16n - (pos & 15n))) & 15n)) : 0n)));
  if ((pad === 0n)) {
    return sst;
  } else {
    return [al_wrap((pos + pad)), nth(1n, sst), xaPushNopsRaw(pad, nth(2n, sst))];
  }
}

/** Pad a runtime chunk's stream with NOPs up to the next 32-byte boundary. */
export function xaAirM4bTmplAlign(sst: unknown): unknown {
  const pos = head(sst);
  const pad = xaAlign32Pad(pos);
  if ((pad === 0n)) {
    return sst;
  } else {
    return [al_wrap((pos + pad)), nth(1n, sst), xaPushNopsRaw(pad, nth(2n, sst))];
  }
}

/**
 * Apply one event at generator id `id` to a module whose counter already skipped the generator's other allocations:
 * Functionally replace the monotonic id counter (3rd cons slot) of an xa-cmod without relying on late macros.
 */
export function xaAirM4bCmodSetId(mod: unknown, nid: unknown): unknown {
  const r1 = tail(mod);
  return cons(head(mod), cons(head(r1), cons(nid, tail(tail(r1)))));
}

/**
 * $ interns a string (a hit consumes no id, exactly as in live lowering), ' adds an f64 quote and & allocates a label.
 * Returns (label-prefix id mod) for the label the event names.
 */
export function xaAirM4bTmplEvent(lut: unknown, s: unknown, c: unknown, colon: unknown, j: unknown, dict_2: unknown, mod: unknown): unknown {
  if ((c === 36n)) {
    const r = xaCmodInternStr(xaAirM4bTmplBytes(lut, s, al_wrap((colon + 1n)), j), mod);
    return ["xstr_", head(r), tail(r)];
  } else if ((c === 39n)) {
    const r = xaCmodAddQuote(f64(al_sub(s, al_wrap((colon + 1n)), j)), mod);
    return ["xq_", head(r), tail(r)];
  } else if ((al_wrap((j - colon)) === 3n)) {
    const r = xaCmodNextId(mod);
    return [al_at(dict_2, xaAirM4bTmplIdx(lut, s, al_wrap((colon + 1n)))), head(r), tail(r)];
  } else {
    return xaAirM4bTmplCorrupt();
  }
}

/**
 * Replay a record's events in increasing generator id order, advancing the label-id counter over the generator's
 * other allocations between them. Returns (i mod labels next-id), where labels maps each label the generator named
 * for an event (xstr_ID, xq_ID or PFX<id>) to this module's label for the same event.
 */
export function xaAirM4bTmplEvents(lut: unknown, s: unknown, i: unknown, end: unknown, dict_2: unknown, nextId: unknown, mod: unknown, labels: unknown): unknown {
  const c = ((i < end) ? al_at(s, i) : 0n);
  if ((!((c === 36n) || (c === 39n) || (c === 38n)))) {
    return [i, mod, labels, nextId];
  } else {
    const j = xaAirM4bTmplTokEnd(s, i, end);
    const colon = stringFind(s, ":", i);
    const id = (((colon < 0n) || (colon > j)) ? -1n : xaAirM4bTmplNum(s, al_wrap((i + 1n)), colon));
    if ((id < nextId)) {
      return xaAirM4bTmplCorrupt();
    } else {
      const ev = xaAirM4bTmplEvent(lut, s, c, colon, j, dict_2, xaAirM4bCmodSetId(mod, al_wrap((xaCmodXcmid(mod) + al_wrap((id - nextId))))));
      const pfx = head(ev);
      const m1 = nth(2n, ev);
      return xaAirM4bTmplEvents(lut, s, al_wrap((j + 1n)), end, dict_2, al_wrap((id + 1n)), m1, xaSbPut((pfx + al_str(id)), xaObjSym(pfx, nth(1n, ev), m1), labels));
    }
  }
}

/** Map a dictionary label through an event label map. */
export function xaAirM4bTmplLabel(dict_2: unknown, k: unknown, labels: unknown): unknown {
  const g = al_at(dict_2, k);
  const hit = xaSbGetVal(g, labels);
  if ((hit === null)) {
    return g;
  } else {
    return hit;
  }
}

/** Collect a record's builtin-closure labels in order. Returns (i . labels). */
export function xaAirM4bTmplBclos(lut: unknown, s: unknown, i: unknown, end: unknown, dict_2: unknown, acc: unknown): unknown {
  if (((i >= end) || (!(al_at(s, i) === 37n)))) {
    return cons(i, reverse(acc));
  } else {
    const j = xaAirM4bTmplTokEnd(s, i, end);
    if ((al_wrap((j - i)) === 3n)) {
      return xaAirM4bTmplBclos(lut, s, al_wrap((j + 1n)), end, dict_2, cons(al_at(dict_2, xaAirM4bTmplIdx(lut, s, al_wrap((i + 1n)))), acc));
    } else {
      return xaAirM4bTmplCorrupt();
    }
  }
}

/**
 * Define a record's string labels relative to the routine's entry, extending the worker's label map and the chunk's
 * definition list in the same order as a live worker. Returns (i labels defs).
 */
export function xaAirM4bTmplDefs(lut: unknown, s: unknown, i: unknown, end: unknown, dict_2: unknown, labels: unknown, pos: unknown, gtbl: unknown, sdefs: unknown): unknown {
  if (((i >= end) || (!(al_at(s, i) === 33n)))) {
    return [i, gtbl, sdefs];
  } else {
    const j = xaAirM4bTmplTokEnd(s, i, end);
    const label = xaAirM4bTmplLabel(dict_2, xaAirM4bTmplIdx(lut, s, al_wrap((i + 1n))), labels);
    const addr = al_wrap((pos + xaAirM4bTmplNum(s, al_wrap((i + 3n)), j)));
    return xaAirM4bTmplDefs(lut, s, al_wrap((j + 1n)), end, dict_2, labels, pos, xaLblPut(label, addr, gtbl), cons(cons(label, addr), sdefs));
  }
}

/** Decode one data token [i, j) into the x86-64 data instruction a live compile of the routine appends. */
export function xaAirM4bTmplDataIns(lut: unknown, s: unknown, i: unknown, j: unknown, dict_2: unknown, labels: unknown): unknown {
  const k = ((al_wrap((i + 1n)) < j) ? al_at(s, al_wrap((i + 1n))) : 0n);
  if (((k === 65n) && (j === al_wrap((i + 2n))))) {
    return [50n];
  } else if (((k === 76n) && (j === al_wrap((i + 4n))))) {
    return [0n, xaAirM4bTmplLabel(dict_2, xaAirM4bTmplIdx(lut, s, al_wrap((i + 2n))), labels)];
  } else if (((k === 82n) && (j === al_wrap((i + 4n))))) {
    return [47n, xaAirM4bTmplLabel(dict_2, xaAirM4bTmplIdx(lut, s, al_wrap((i + 2n))), labels)];
  } else if ((k === 78n)) {
    return [46n, xaAirM4bTmplInt(s, al_wrap((i + 2n)), j)];
  } else if ((k === 83n)) {
    return [48n, xaAirM4bTmplBytes(lut, s, al_wrap((i + 2n)), j)];
  } else if ((k === 90n)) {
    return [49n, xaAirM4bTmplNum(s, al_wrap((i + 2n)), j)];
  } else {
    return xaAirM4bTmplCorrupt();
  }
}

/** Append a record's static data items to the module in order, as the live compile does. Returns (i . mod). */
export function xaAirM4bTmplData(lut: unknown, s: unknown, i: unknown, end: unknown, dict_2: unknown, labels: unknown, mod: unknown): unknown {
  if (((i >= end) || (!(al_at(s, i) === 46n)))) {
    return cons(i, mod);
  } else {
    const j = xaAirM4bTmplTokEnd(s, i, end);
    return xaAirM4bTmplData(lut, s, al_wrap((j + 1n)), end, dict_2, labels, xaCmodEmitData(xaAirM4bTmplDataIns(lut, s, i, j, dict_2, labels), mod));
  }
}

/** Locate the end of the optional dependency token at record offset i. */
export function xaAirM4bTmplSkipDeps(s: unknown, i: unknown, end: unknown): unknown {
  if (((i < end) && (al_at(s, i) === 94n))) {
    return al_wrap((xaAirM4bTmplTokEnd(s, i, end) + 1n));
  } else {
    return i;
  }
}

/**
 * Return the end of the token at i, its next space or newline byte (every table line ends with a newline), without
 * scanning the rest of a long record line.
 */
export function xaAirM4bTmplTokEndNl(s: unknown, i: unknown): unknown {
  const c = al_at(s, i);
  if (((c === 32n) || (c === 10n))) {
    return i;
  } else {
    return xaAirM4bTmplTokEndNl(s, al_wrap((i + 1n)));
  }
}

/** Prepend decoded dependencies to the link worklist; all tokens are compiler-generated label indices. */
export function xaAirM4bTmplPushDeps(lut: unknown, dict_2: unknown, s: unknown, i: unknown, end: unknown, wl: unknown): unknown {
  if ((i === end)) {
    return wl;
  } else if ((al_wrap((i + 2n)) > end)) {
    return xaAirM4bTmplCorrupt();
  } else {
    return xaAirM4bTmplPushDeps(lut, dict_2, s, al_wrap((i + 2n)), end, cons(al_at(dict_2, xaAirM4bTmplIdx(lut, s, i)), wl));
  }
}

/**
 * Read a routine's target-specific dependency prefix without decoding code, data, or events.
 * A missing record/prefix (live bootstrap or an older table) requires the raw-body scanner.
 */
export function xaAirM4bTmplDeps(index: unknown, name: unknown, wl: unknown): unknown {
  const start = ((index === null) ? null : xaSbGetVal(name, al_at(index, 3n)));
  if ((start === null)) {
    return null;
  } else {
    return xaAirM4bTmplStartDeps(index, start, wl);
  }
}

/** Prepend the dependency prefix of the record packed in `start` to wl, returning (t . wl1), or nil without a prefix. */
export function xaAirM4bTmplStartDeps(index: unknown, start: unknown, wl: unknown): unknown {
  const sub = al_at(al_at(index, 0n), (start & 15n));
  const s = al_at(sub, 0n);
  const h = xaAirM4bTmplTokEndNl(s, al_wrap(((start >> 4n) + 3n)));
  if (((al_at(s, h) === 32n) && (al_at(s, al_wrap((h + 1n))) === 94n))) {
    return cons(
      true,
      xaAirM4bTmplPushDeps(al_at(index, 4n), al_at(sub, 1n), s, al_wrap((h + 2n)), xaAirM4bTmplTokEndNl(s, al_wrap((h + 1n))), wl)
    );
  } else {
    return null;
  }
}

/**
 * Add the ~CANON ALIAS tokens of a link line, from the delimiter at i (a space, or the line's newline) on, to the
 * alias -> routine map acc.
 */
export function xaAirM4bTmplLinkAliases(lut: unknown, dict_2: unknown, s: unknown, i: unknown, acc: unknown): unknown {
  if ((al_at(s, i) === 10n)) {
    return acc;
  } else {
    const j = xaAirM4bTmplTokEndNl(s, al_wrap((i + 1n)));
    if (((al_wrap((j - i)) === 6n) && (al_at(s, al_wrap((i + 1n))) === 126n))) {
      return xaAirM4bTmplLinkAliases(lut, dict_2, s, j, xaSbPut(
        al_at(dict_2, xaAirM4bTmplIdx(lut, s, al_wrap((i + 4n)))),
        al_at(dict_2, xaAirM4bTmplIdx(lut, s, al_wrap((i + 2n)))),
        acc
      ));
    } else {
      return xaAirM4bTmplCorrupt();
    }
  }
}

/**
 * Collect every shard's link line from shard k on: (merged-order routine names, reversed . alias map), or nil when a
 * shard has none (a stubbed live-path or older table), so the caller falls back to the raw routine forms.
 */
export function xaAirM4bTmplLinkInfo(index: unknown, k: unknown, names: unknown, als: unknown): unknown {
  const subs = al_at(index, 0n);
  if ((k >= al_len(subs))) {
    return cons(names, als);
  } else {
    const sub = al_at(subs, k);
    const lk = ((al_len(sub) > 3n) ? al_at(sub, 3n) : -1n);
    if ((lk < 0n)) {
      return null;
    } else {
      const s = al_at(sub, 0n);
      const e = xaAirM4bTmplTokEndNl(s, al_wrap((lk + 1n)));
      return xaAirM4bTmplLinkInfo(index, al_wrap((k + 1n)), xaAirM4bTmplPushDeps(al_at(index, 4n), al_at(sub, 1n), s, al_wrap((lk + 1n)), e, names), xaAirM4bTmplLinkAliases(al_at(index, 4n), al_at(sub, 1n), s, e, als));
    }
  }
}

/** Fail back to live runtime lowering until all alternatives are represented in the template shards. */
// local
function xaAirM4bTmplHaveJitAltsP(alts: unknown, recs: unknown): unknown {
  return (
    (alts === null)
      ? true
      : (al_truthy(xaSbHasP(cdar(alts), recs)) ? xaAirM4bTmplHaveJitAltsP(tail(alts), recs) : null)
  );
}

/** Return (routine-names aliases records), binding the given alias list `alts` when non-nil and present in shards. */
export function xaAirM4bTmplStandaloneLinkInfoAlts(index: unknown, alts: unknown): unknown {
  const li = xaAirM4bTmplLinkInfo(index, 0n, null, new Map());
  const recs = al_at(index, 3n);
  if ((li === null)) {
    return null;
  } else if ((alts === null)) {
    return [head(li), tail(li), recs];
  } else if (al_truthy(xaAirM4bTmplHaveJitAltsP(alts, recs))) {
    const link = xaAirRtStandaloneJitAliases(alts, recs, tail(li));
    return [head(li), tail(link), head(link)];
  } else {
    return null;
  }
}

/** Return (routine-names aliases records), optionally binding the compact static alternatives. */
export function xaAirM4bTmplStandaloneLinkInfo(index: unknown, compactP: unknown): unknown {
  return xaAirM4bTmplStandaloneLinkInfoAlts(index, (al_truthy(compactP) ? xaAirRtStandaloneJitAlts() : null));
}

/** Emit original runtime entry labels for the alternatives reached by the standalone dependency walk. */
export function xaAirM4bStandaloneJitStubs(alts: unknown, rtNames: unknown, acc: unknown): unknown {
  if ((alts === null)) {
    return acc;
  } else {
    const edge = head(alts);
    const a = (
      al_truthy(xaSbHasP(tail(edge), rtNames))
        ? xaAsm(acc, label(head(edge)), jmp(tail(edge)))
        : acc
    );
    return xaAirM4bStandaloneJitStubs(tail(alts), rtNames, a);
  }
}

/** Prepend the routine names starting with rt_err_ (runtime error entry points every shaken runtime keeps) onto acc. */
export function xaAirM4bTmplErrRoots(names: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return acc;
  } else {
    return xaAirM4bTmplErrRoots(tail(names), (al_truthy(stringEqAt(head(names), 0n, "rt_err_")) ? cons(head(names), acc) : acc));
  }
}

/**
 * Raw runtime reachability from template dependency prefixes alone, reaching the same set as
 * xa-air-rt-raw-worklist-indexed: a name is a routine when the -O1 record map recs holds it, an alias in als stands for
 * its routine, and an rt_clo_* label reaches its builtin's target. Returns the visited set (routine names plus the
 * other labels they reference, for static-data liveness), or nil when a reached routine has no dependency prefix.
 */
export function xaAirM4bTmplReach(wl: unknown, visited: unknown, recs: unknown, als: unknown, bcloTbl: unknown, index: unknown): unknown {
  if ((wl === null)) {
    return visited;
  } else {
    const sym_2 = head(wl);
    const rest = tail(wl);
    if (((!stringp(sym_2)) || al_truthy(xaSbHasP(sym_2, visited)))) {
      return xaAirM4bTmplReach(rest, visited, recs, als, bcloTbl, index);
    } else {
      const start0 = xaSbGetVal(sym_2, recs);
      const canon = ((start0 === null) ? xaSbGetVal(sym_2, als) : null);
      const key = ((canon === null) ? sym_2 : canon);
      const start = ((canon === null) ? start0 : xaSbGetVal(canon, recs));
      if (((!(canon === null)) && al_truthy(xaSbHasP(key, visited)))) {
        return xaAirM4bTmplReach(rest, visited, recs, als, bcloTbl, index);
      } else if ((start === null)) {
        const clo = (al_truthy(stringEqAt(key, 0n, "rt_clo_")) ? xaSbGetVal(key, bcloTbl) : null);
        const rest1 = ((clo === null) ? xaAirRtTrampDeps(key, rest) : cons(head(clo), rest));
        return xaAirM4bTmplReach(rest1, xaSbPut(key, true, visited), recs, als, bcloTbl, index);
      } else {
        const deps = xaAirM4bTmplStartDeps(index, start, rest);
        if ((deps === null)) {
          return null;
        } else {
          return xaAirM4bTmplReach(tail(deps), xaSbPut(key, true, visited), recs, als, bcloTbl, index);
        }
      }
    }
  }
}

/**
 * Keep the reached routines of the reversed merged-order name list in forward merged order. Returns nil when a reached
 * routine has no -O1 record, so it would have to be lowered live from its raw form.
 */
export function xaAirM4bTmplKept(rnames: unknown, visited: unknown, recs: unknown, acc: unknown): unknown {
  if ((rnames === null)) {
    return acc;
  } else if ((!(al_truthy(xaSbHasP(head(rnames), visited))))) {
    return xaAirM4bTmplKept(tail(rnames), visited, recs, acc);
  } else if (al_truthy(xaSbHasP(head(rnames), recs))) {
    return xaAirM4bTmplKept(tail(rnames), visited, recs, cons(head(rnames), acc));
  } else {
    return null;
  }
}

/**
 * Append a record's code runs, pool pieces and deferred rel32 references at the chunk position, reading the labels
 * and pool of the record's own shard sub-index. Returns (pos . acc).
 */
export function xaAirM4bTmplCode(lut: unknown, s: unknown, i: unknown, end: unknown, sub: unknown, pos: unknown, labels: unknown, acc: unknown): unknown {
  if ((i >= end)) {
    return cons(pos, acc);
  } else {
    const j = xaAirM4bTmplTokEnd(s, i, end);
    const c = al_at(s, i);
    if ((c === 64n)) {
      if ((al_wrap((j - i)) === 3n)) {
        const label = xaAirM4bTmplLabel(al_at(sub, 1n), xaAirM4bTmplIdx(lut, s, al_wrap((i + 1n))), labels);
        const next = al_wrap((pos + 4n));
        return xaAirM4bTmplCode(lut, s, al_wrap((j + 1n)), end, sub, next, labels, cons(cons(label, next), acc));
      } else {
        return xaAirM4bTmplCorrupt();
      }
    } else if ((c === 35n)) {
      if ((al_wrap((j - i)) === 3n)) {
        const piece = al_at(al_at(sub, 2n), xaAirM4bTmplIdx(lut, s, al_wrap((i + 1n))));
        return xaAirM4bTmplCode(lut, s, al_wrap((j + 1n)), end, sub, al_wrap((pos + head(piece))), labels, xaRevPrepend(tail(piece), acc));
      } else {
        return xaAirM4bTmplCorrupt();
      }
    } else {
      return xaAirM4bTmplCode(lut, s, al_wrap((j + 1n)), end, sub, al_wrap((pos + xaAirM4bTmplRunLen(i, j))), labels, xaAirM4bTmplRun(lut, s, i, j, acc));
    }
  }
}

/**
 * Link the record packed in `start` into a runtime worker's chunk, with the same stream, labels, definitions,
 * interned strings, quotes, static data and label-id counter as live emission of the routine. The low 4 bits of
 * `start` select the shard sub-index and the rest is the record's byte offset in it. Returns (mod sst sdefs bclos).
 */
export function xaAirM4bTmplLink(index: unknown, start: unknown, mod: unknown, sst: unknown, sdefs: unknown): unknown {
  const sub = al_at(al_at(index, 0n), (start & 15n));
  const s = al_at(sub, 0n);
  const dict_2 = al_at(sub, 1n);
  const lut = al_at(index, 4n);
  const off = (start >> 4n);
  const end = stringFind(s, "\n", off);
  const h = al_wrap((off + 3n));
  const hend = xaAirM4bTmplTokEnd(s, h, end);
  const kind = al_at(s, h);
  const ev = xaAirM4bTmplEvents(lut, s, xaAirM4bTmplSkipDeps(s, al_wrap((hend + 1n)), end), end, dict_2, 1n, mod, null);
  const labels = nth(2n, ev);
  const bc = xaAirM4bTmplBclos(lut, s, head(ev), end, dict_2, null);
  const sst1 = xaAirM4bTmplAlignAk(sst, ((kind === 66n) ? 32n : ((kind === 65n) ? 16n : ((kind === 85n) ? 0n : xaAirM4bTmplCorrupt()))), mod);
  const pos = head(sst1);
  const df = xaAirM4bTmplDefs(lut, s, head(bc), end, dict_2, labels, pos, nth(1n, sst1), sdefs);
  const dt = xaAirM4bTmplData(lut, s, head(df), end, dict_2, labels, nth(1n, ev));
  const code = xaAirM4bTmplCode(lut, s, head(dt), end, sub, pos, labels, nth(2n, sst1));
  const m1 = tail(dt);
  const gap = al_wrap((xaAirM4bTmplNum(s, al_wrap((h + 1n)), hend) - nth(3n, ev)));
  if ((gap < 0n)) {
    return xaAirM4bTmplCorrupt();
  } else {
    return [
      xaAirM4bCmodSetId(m1, al_wrap((xaCmodXcmid(m1) + gap))),
      [head(code), nth(1n, df), tail(code)],
      nth(2n, df),
      tail(bc)
    ];
  }
}

/**
 * Return every generated shard table in the order the packed record starts number them: one shard per portable
 * runtime source module, so a regeneration rewrites only the shards whose routines changed.
 */
export function xaAirM4bTmplTexts(): unknown {
  return [
    xaAirM4bTmplTextCore(),
    xaAirM4bTmplTextNum(),
    xaAirM4bTmplTextData(),
    xaAirM4bTmplTextSys(),
    xaAirM4bTmplTextSb(),
    xaAirM4bTmplTextPar(),
    xaAirM4bTmplTextPal()
  ];
}

/** Test whether any shard still holds a table, so a stubbed (all-empty) build lowers every routine live. */
export function xaAirM4bTmplAnyTextP(texts: unknown): unknown {
  if ((texts === null)) {
    return null;
  } else if ((al_len(head(texts)) > 0n)) {
    return true;
  } else {
    return xaAirM4bTmplAnyTextP(tail(texts));
  }
}

/** Test whether an air-m4b compile can link preassembled records instead of lowering the whole runtime. */
export function xaAirM4bTmplHaveP(): unknown {
  return xaAirM4bTmplAnyTextP(xaAirM4bTmplTexts());
}

/**
 * An xa-jit-call reference by itself does not make a standalone ELF a JIT host. It checks the
 * immutable export table for xa-jit-compile BEFORE building or consuming the runtime symbol table.
 * Keep the builtin itself (and its diagnostic) via normal reachability. Any compiler hook or other
 * JIT/sandbox capability still takes the full-runtime path.
 */
export function xaAirM4bFullRuntimeRefP(ref: unknown): unknown {
  return (
    al_truthy(xaAirRtJitRefP(ref))
      ? (
        al_bool((!(al_equal(ref, "rt_b_xa_jit_call")))) &&
        al_bool((!(al_equal(ref, "rt_clo_xa_jit_call"))))
      )
      : null
  );
}

/** Detect runtime references that require the reflective export table, not just a JIT-related name. */
export function xaAirM4bAnyFullRuntimeRefP(refs: unknown): unknown {
  if ((refs === null)) {
    return null;
  } else if (al_truthy(xaAirM4bFullRuntimeRefP(head(refs)))) {
    return true;
  } else {
    return xaAirM4bAnyFullRuntimeRefP(tail(refs));
  }
}

/** Use the same policy in unfused AIR-L compiles, retaining the full set for embedded compiler hooks. */
export function xaAirM4bModUsesJitP(lmod: unknown, bclos: unknown): unknown {
  return al_or(
    xaAirRtAnyJitFnP(xaAirModFuncs(lmod)),
    () => al_or(
      xaAirM4bAnyFullRuntimeRefP(xaAirRtShakeScanModFns(xaAirModFuncs(lmod), null)),
      () => xaAirM4bAnyFullRuntimeRefP(bclos)
    )
  );
}

/**
 * Preserve the no-compiler --jit-aln diagnostic for a binary that refers to xa-jit-call but cannot host JIT.
 * A plain call cannot launch an isolated worker; the actual isolated builtin roots its worker separately.
 */
export function xaAirM4bUnbackedJitRoots(refs: unknown, bclos: unknown, roots: unknown, compactP: unknown): unknown {
  if ((al_truthy(xaAirRtM4bStrInP("rt_b_xa_jit_call", refs)) ||
    al_truthy(xaAirRtM4bStrInP("rt_clo_xa_jit_call", bclos)))) {
    return cons("rt_w2s_jit_cli_exec", (al_truthy(compactP) ? roots : cons("rt_w2s_jit_cli_cleanup", roots)));
  } else {
    return roots;
  }
}

