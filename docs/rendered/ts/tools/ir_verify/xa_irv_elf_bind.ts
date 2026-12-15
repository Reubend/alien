// [Alien pure view (ts) | 26 fns, 0 structs | 3 effectful]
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
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Read a small unsigned ELF field after its enclosing header has been bounds checked. */
// local
function xavElfLe(s: string, off: bigint, n: bigint, i: bigint, acc: bigint): bigint {
  if ((i === n)) {
    return acc;
  } else {
    return xavElfLe(s, off, n, al_wrap((i + 1n)), (acc | al_wrap((al_at(s, al_wrap((off + i))) << (al_wrap((8n * i)) & 63n)))));
  }
}

/** Read an ELF64 address or size restricted to 32 bits, without truncating hostile high words. */
// local
function xavElfSmall64(s: string, off: bigint): bigint {
  if ((xavElfLe(s, al_wrap((off + 4n)), 4n, 0n, 0n) === 0n)) {
    return xavElfLe(s, off, 4n, 0n, 0n);
  } else {
    return -1n;
  }
}

/**
 * Check a canonical PT_LOAD at program header `ph` whose file part `filesz` is bounded by the actual file length and
 * whose memory image `memsz` (BSS included) is at least as large.
 */
// local
function xavElfLoad2P(s: string, ph: bigint, flags: bigint, off: bigint, filesz: bigint, memsz: bigint): boolean {
  const addr = al_wrap((4194304n + off));
  return (
    al_bool((off >= 0n)) &&
    (
      al_bool((filesz >= 0n)) &&
      (
        al_bool((memsz >= filesz)) &&
        (
          al_bool((off <= al_len(s))) &&
          (
            al_bool((filesz <= al_wrap((al_len(s) - off)))) &&
            (
              al_bool((xavElfLe(s, ph, 4n, 0n, 0n) === 1n)) &&
              (
                al_bool((xavElfLe(s, al_wrap((ph + 4n)), 4n, 0n, 0n) === flags)) &&
                (
                  al_bool((xavElfSmall64(s, al_wrap((ph + 8n))) === off)) &&
                  (
                    al_bool((xavElfSmall64(s, al_wrap((ph + 16n))) === addr)) &&
                    (
                      al_bool((xavElfSmall64(s, al_wrap((ph + 24n))) === addr)) &&
                      (
                        al_bool((xavElfSmall64(s, al_wrap((ph + 32n))) === filesz)) &&
                        (
                          al_bool((xavElfSmall64(s, al_wrap((ph + 40n))) === memsz)) &&
                          al_bool((xavElfSmall64(s, al_wrap((ph + 48n))) === 4096n))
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

/** Check a canonical fully file-backed PT_LOAD. Its end is bounded by the actual file length. */
// local
function xavElfLoadP(s: string, ph: bigint, flags: bigint, off: bigint, size: bigint): boolean {
  return xavElfLoad2P(s, ph, flags, off, size, size);
}

/**
 * True for the ELF identity of the packed and linked x86-64 writers (magic, class, data, version, ET_EXEC, x86-64,
 * `e_phoff = 64`, header sizes, two program headers, no section headers); `e_entry` is checked by the callers.
 */
// local
function xavElfIdentP(s: string): boolean {
  return (
    al_bool((xavElfLe(s, 0n, 4n, 0n, 0n) === 1179403647n)) &&
    (
      al_bool((xavElfLe(s, 4n, 4n, 0n, 0n) === 65794n)) &&
      (
        al_bool((xavElfLe(s, 16n, 4n, 0n, 0n) === 4063234n)) &&
        (
          al_bool((xavElfLe(s, 20n, 4n, 0n, 0n) === 1n)) &&
          (
            al_bool((xavElfSmall64(s, 32n) === 64n)) &&
            (
              al_bool((xavElfSmall64(s, 40n) === 0n)) &&
              (
                al_bool((xavElfLe(s, 48n, 4n, 0n, 0n) === 0n)) &&
                (
                  al_bool((xavElfLe(s, 52n, 2n, 0n, 0n) === 64n)) &&
                  (
                    al_bool((xavElfLe(s, 54n, 2n, 0n, 0n) === 56n)) &&
                    (
                      al_bool((xavElfLe(s, 56n, 2n, 0n, 0n) === 2n)) &&
                      (
                        al_bool((xavElfLe(s, 58n, 4n, 0n, 0n) === 0n)) &&
                        al_bool((xavElfLe(s, 62n, 2n, 0n, 0n) === 0n))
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

/**
 * Layout `#(text-end data-off data-filesz data-memsz entry)` of a production-linked x86-64 executable (Section 8.2 of
 * the W13 design: RX load from offset 0, RW load at the next page with BSS, `e_entry` inside the code interval and
 * zero padding between the loads), or a zero tuple for any other layout. Used by the W13-D `--image` binding.
 */
export function xavElfImageLayout(s: string): readonly unknown[] {
  if ((!((al_len(s) >= 192n) && (al_len(s) <= 16777216n) && al_truthy(xavElfIdentP(s))))) {
    return [0n, 0n, 0n, 0n, 0n];
  } else {
    const textEnd = xavElfSmall64(s, 96n);
    const dataOff = (al_wrap((textEnd + 4095n)) & -4096n);
    const dataFilesz = al_wrap((al_len(s) - dataOff));
    const dataMemsz = xavElfSmall64(s, 160n);
    const entry = xavElfSmall64(s, 24n);
    if (((textEnd > 192n) &&
      (dataFilesz >= 0n) &&
      (entry >= al_wrap((4194304n + 192n))) &&
      (entry < al_wrap((4194304n + textEnd))) &&
      al_truthy(xavElfLoad2P(s, 64n, 5n, 0n, textEnd, textEnd)) &&
      al_truthy(xavElfLoad2P(s, 120n, 6n, dataOff, dataFilesz, dataMemsz)) &&
      al_truthy(xavElfZeroP(s, 8n, 16n)) &&
      al_truthy(xavElfZeroP(s, 176n, 192n)) &&
      al_truthy(xavElfZeroP(s, textEnd, dataOff)))) {
      return [textEnd, dataOff, dataFilesz, dataMemsz, entry];
    } else {
      return [0n, 0n, 0n, 0n, 0n];
    }
  }
}

/** True when bytes `[i, end)` of `s` are all zero (the writer's padding between the two loads). */
// local
function xavElfZeroP(s: string, i: bigint, end: bigint): boolean {
  if ((i >= end)) {
    return true;
  } else if ((al_at(s, i) === 0n)) {
    return xavElfZeroP(s, al_wrap((i + 1n)), end);
  } else {
    return null;
  }
}

/** Find text end and table-data start by parsing PT_LOAD. A zero pair denotes an unsupported layout. */
// local
function xavElfPackedLayout(s: string): [bigint, bigint] {
  if (((al_len(s) >= 4096n) &&
    (al_len(s) <= 16777216n) &&
    (xavElfLe(s, 0n, 4n, 0n, 0n) === 1179403647n) &&
    (xavElfLe(s, 4n, 4n, 0n, 0n) === 65794n) &&
    (xavElfLe(s, 16n, 4n, 0n, 0n) === 4063234n) &&
    (xavElfLe(s, 20n, 4n, 0n, 0n) === 1n) &&
    (xavElfSmall64(s, 24n) === 4194496n) &&
    (xavElfSmall64(s, 32n) === 64n) &&
    (xavElfSmall64(s, 40n) === 0n) &&
    (xavElfLe(s, 48n, 4n, 0n, 0n) === 0n) &&
    (xavElfLe(s, 52n, 2n, 0n, 0n) === 64n) &&
    (xavElfLe(s, 54n, 2n, 0n, 0n) === 56n) &&
    (xavElfLe(s, 56n, 2n, 0n, 0n) === 2n) &&
    (xavElfLe(s, 58n, 4n, 0n, 0n) === 0n) &&
    (xavElfLe(s, 62n, 2n, 0n, 0n) === 0n))) {
    const textEnd = xavElfSmall64(s, 96n);
    const dataOff = (al_wrap((textEnd + 4095n)) & -4096n);
    const dataSize = al_wrap((al_len(s) - dataOff));
    if (((textEnd > 192n) &&
      (dataSize >= 0n) &&
      ((dataSize & 7n) === 0n) &&
      al_truthy(xavElfLoadP(s, 64n, 5n, 0n, textEnd)) &&
      al_truthy(xavElfLoadP(s, 120n, 6n, dataOff, dataSize)))) {
      return cons(textEnd, dataOff);
    } else {
      return cons(0n, 0n);
    }
  } else {
    return cons(0n, 0n);
  }
}

/** Compare the exact mapped code and ordered table bytes, then reject changes in headers or padding too. */
export function xavElfBindBytes(elf: string, expected: string): string {
  const layout = xavElfPackedLayout(elf);
  const want = xavElfPackedLayout(expected);
  if ((layout[0] === 0n)) {
    return "unsupported ELF layout (expected closed packed x86-64 ELF)";
  } else if ((!(al_equal(layout, want)))) {
    return "ELF load ranges do not match re-encoded MIR";
  } else if ((!(al_equal(al_sub(elf, 192n, layout[0]), al_sub(expected, 192n, want[0]))))) {
    return "ELF text differs from re-encoded MIR";
  } else if ((!(al_equal(al_sub(elf, layout[1], al_len(elf)), al_sub(expected, want[1], al_len(expected)))))) {
    return "ELF jump-table data differs from the MIR manifest";
  } else if ((!(al_equal(elf, expected)))) {
    return "ELF headers or padding differ from the canonical encoding";
  } else {
    return "";
  }
}

/** Restrict strings crossing the encoder subprocess boundary to printable ASCII (then escape quotes and backslashes). */
// local
function xavElfPrintableP(s: string, i: bigint): boolean {
  if ((i === al_len(s))) {
    return true;
  } else {
    const c = al_at(s, i);
    return ((c >= 32n) ? ((c <= 126n) ? xavElfPrintableP(s, al_wrap((i + 1n))) : null) : null);
  }
}

/** Check operands before serializing verified instructions back into the native reader. */
// local
function xavElfOperandsP(xs: readonly unknown[]): boolean {
  if ((xs === null)) {
    return true;
  } else {
    return (
      al_truthy(al_or(integerp(head(xs)), () => (stringp(head(xs)) ? xavElfPrintableP(head(xs), 0n) : null)))
        ? xavElfOperandsP(tail(xs))
        : null
    );
  }
}

/** Collect code in reverse order. The synthetic entry alias must never shadow a verified code label. */
// local
function xavElfTextRev(insts: readonly unknown[], acc: readonly unknown[]): unknown {
  if ((insts === null)) {
    return acc;
  } else {
    const ins = head(insts);
    const op = head(ins);
    if ((((op === 0n) && al_equal(xavI1(ins), "_start")) ||
      ((op >= 46n) && (op <= 50n)) ||
      (!al_truthy(xavElfOperandsP(tail(ins)))))) {
      return null;
    } else {
      return xavElfTextRev(tail(insts), cons(ins, acc));
    }
  }
}

/** Emit absolute 64-bit relocations in manifest order, including duplicated targets if present. */
// local
function xavElfSlotsRev(slots: readonly unknown[], acc: readonly unknown[]): readonly unknown[] {
  if ((slots === null)) {
    return acc;
  } else {
    return xavElfSlotsRev(tail(slots), cons([47n, head(slots)], acc));
  }
}

/** Emit only the validated table manifests, never take raw data instructions from the dump. */
// local
function xavElfTablesRev(tables: readonly unknown[], acc: readonly unknown[]): readonly unknown[] {
  if ((tables === null)) {
    return acc;
  } else {
    const jt = head(tables);
    return xavElfTablesRev(tail(tables), xavElfSlotsRev(tail(jt), cons([0n, head(jt)], acc)));
  }
}

/** Reject table names or targets that cannot round trip through the encoder's reader. */
// local
function xavElfTableNamesP(tables: readonly unknown[]): boolean {
  return (
    (tables === null)
      ? true
      : (al_truthy(xavElfOperandsP(head(tables))) ? xavElfTableNamesP(tail(tables)) : null)
  );
}

/** Push a block's successors onto the reachability worklist, newest first. */
// local
function xavElfPushBlks(xs: readonly unknown[], wl: readonly unknown[]): readonly unknown[] {
  if ((xs === null)) {
    return wl;
  } else {
    return xavElfPushBlks(tail(xs), cons(head(xs), wl));
  }
}

/**
 * Mark the blocks the entry reaches through the MIR verifier's own CFG (`cx` is
 * `(vec imap bmap nb l2b llist fn-name has-jtbl jtbl-map)`), so verified jump-table arms count as reached.
 */
// local
function xavElfReach(wl: readonly unknown[], cx: readonly unknown[], seen: XaiIntSet): XaiIntSet {
  if ((wl === null)) {
    return seen;
  } else {
    const b = head(wl);
    if (((b < 0n) || (b >= al_at(cx, 2n)) || seen.has(b))) {
      return xavElfReach(tail(wl), cx, seen);
    } else {
      const [succs, _j, _e, _d] = xavAmirBlockSuccs(
  b,
  al_at(cx, 2n),
  al_at(cx, 1n),
  al_at(cx, 0n),
  al_at(cx, 4n),
  al_at(cx, 3n),
  al_at(cx, 5n),
  al_at(cx, 6n),
  al_at(cx, 7n)
);
      return xavElfReach(xavElfPushBlks(succs, tail(wl)), cx, mapPut(seen, b, true));
    }
  }
}

/** Index of the first instruction of block `[s, e)` that emits bytes; a bare label emits none. */
// local
function xavElfBlkCode(imap: XaiInstVec, s: bigint, e: bigint): bigint {
  if ((s >= e)) {
    return -1n;
  } else if ((head(al_at(imap, s)) === 0n)) {
    return xavElfBlkCode(imap, al_wrap((s + 1n)), e);
  } else {
    return s;
  }
}

/**
 * Report the first unreached block that emits bytes. The dataflow pass visits reachable blocks only, so such
 * bytes (an unguarded indirect jump, an absolute store, a thread-context write) would enter the bound image
 * with no check beyond opcode and label bounds.
 */
// local
function xavElfDeadErr(b: bigint, nb: bigint, bmap: XaiBlkVec, imap: XaiInstVec, seen: XaiIntSet, fname: string): string {
  if ((b >= nb)) {
    return "";
  } else if (seen.has(b)) {
    return xavElfDeadErr(al_wrap((b + 1n)), nb, bmap, imap, seen, fname);
  } else {
    const i = xavElfBlkCode(imap, head(al_at(bmap, b)), tail(al_at(bmap, b)));
    if ((i < 0n)) {
      return xavElfDeadErr(al_wrap((b + 1n)), nb, bmap, imap, seen, fname);
    } else {
      return (fname + "@" + al_str(i) + ": unreachable instruction in the closed packed profile" + " (no dataflow check verifies its bytes)");
    }
  }
}

/** Resolve a function's jump-table manifest to target blocks exactly as the dispatch verifier does. */
export function xavElfJmap(jtbls: unknown, l2b: XaiStrIntMap, fname: string): XaiJtblMap {
  const [ok, _err, jm, _cl] = xavAmirBuildJtblMap(jtbls, l2b, fname, new Map(), new Map());
  if (al_truthy(ok)) {
    return jm;
  } else {
    return new Map();
  }
}

/** Build one function's CFG and report its first unreachable instruction, or "" when every block is reached. */
// local
function xavElfFnDeadErr(fe: unknown): string {
  const fname = al_str(nth(0n, fe));
  const idx = xavIndexFn(nth(4n, fe));
  const l2b = nth(4n, idx);
  const hasJ = al_bool((xavListLen(fe) === 6n));
  const jmap = (al_truthy(hasJ) ? xavElfJmap(nth(5n, fe), l2b, fname) : new Map());
  const cx = [nth(1n, idx), nth(2n, idx), nth(3n, idx), l2b, nth(5n, idx), fname, hasJ, jmap];
  return xavElfDeadErr(0n, nth(3n, idx), nth(2n, idx), nth(1n, idx), xavElfReach([0n], cx, new Map()), fname);
}

/** Every emitted byte must belong to verified code, so one unreachable instruction rejects the whole image. */
// local
function xavElfDeadCodeErr(fns: readonly unknown[]): string {
  if ((!pairp(fns))) {
    return "";
  } else {
    const e = xavElfFnDeadErr(head(fns));
    if (al_equal(e, "")) {
      return xavElfDeadCodeErr(tail(fns));
    } else {
      return e;
    }
  }
}

/** Commit to the complete function list and every table; legacy entries lack a binding manifest. */
// local
function xavElfPlan(fns: readonly unknown[], codeRev: readonly unknown[], dataRev: readonly unknown[]): [boolean, readonly unknown[], readonly unknown[]] {
  if ((fns === null)) {
    return [true, reverse(codeRev), reverse(dataRev)];
  } else {
    const fe = head(fns);
    const code = xavElfTextRev(nth(4n, fe), codeRev);
    if (((code === null) ||
      (!(xavListLen(fe) === 6n)) ||
      (!(al_truthy(xavElfTableNamesP(nth(5n, fe))))))) {
      return [null, null, null];
    } else {
      return xavElfPlan(tail(fns), code, xavElfTablesRev(nth(5n, fe), dataRev));
    }
  }
}

/** Invoke the same native encoder used by the exhaustive oracle check, without running the candidate ELF. */
/** @caps (!fs !exec) */
export function xavElfEncode(comp: string, td: string, code: readonly unknown[], data: readonly unknown[], out: string): [boolean, string] {
  const cp = xavPathJoin(td, "elf-bind-code.aln");
  const dp = xavPathJoin(td, "elf-bind-data.aln");
  writeFile(cp, xavFmtIrLoop(code, null));
  writeFile(dp, xavFmtIrLoop(data, null));
  return xavRunCmd(
    [
      comp,
      "--call",
      "xa-emit-elf-packed",
      "--aln-file-arg",
      cp,
      "--aln-file-arg",
      dp,
      "--args",
      "(0)",
      "--out-elf",
      out
    ],
    "re-encode MIR"
  );
}

/** Verify and re-encode the exact same parsed MIR, rejecting AIR-only dumps or unresolved external symbols. */
/** @caps (!fs !exec) */
export function xavElfBindForm(elf: string, form0: unknown, comp: string, td: string): string {
  const ri = (pairp(form0) ? xavMirDumpRootInfo(head(form0)) : null);
  if ((!(pairp(form0) &&
    pairp(ri) &&
    al_truthy(xavMirDumpLenOkP(ri, form0)) &&
    al_equal(nth(0n, ri), "x64")))) {
    return "ELF binding requires a nonempty x86-64 MIR dump";
  } else if ((xavListLen(form0) === 6n)) {
    return "rt-air-v1 requires linked-image verification, not packed ELF binding";
  } else if ((head(xavElfPackedLayout(elf)) === 0n)) {
    return "unsupported ELF layout (expected closed packed x86-64 ELF)";
  } else if ((!(pairp(nth(4n, form0))))) {
    return "ELF binding requires a nonempty x86-64 MIR dump";
  } else if ((!(xavMirDumpEvErr(nth(1n, ri), nth(4n, form0)) === null))) {
    return al_str(xavMirDumpEvErr(nth(1n, ri), nth(4n, form0)));
  } else {
    const form = [
      sym("xa-air-mir-dump"),
      nth(1n, form0),
      nth(2n, form0),
      nth(3n, form0),
      xavMirDumpStripEvFns(nth(4n, form0))
    ];
    const [ok, msg, _af, _mf, _mi] = xavVerifyAirFormRt(form, xavMakeRtTablesOpts(true));
    const dead = (al_truthy(ok) ? xavElfDeadCodeErr(nth(4n, form)) : "");
    if ((!al_truthy(ok))) {
      return msg;
    } else if ((!(al_equal(dead, "")))) {
      return dead;
    } else {
      const [planned, code, data] = xavElfPlan(nth(4n, form), [[0n, "_start"]], null);
      if ((!al_truthy(planned))) {
        return "MIR is not in the closed packed ELF profile";
      } else {
        const out = xavPathJoin(td, "elf-bind-expected");
        const [encoded, why] = xavElfEncode(comp, td, code, data, out);
        if (al_truthy(encoded)) {
          return xavElfBindBytes(elf, readFile(out));
        } else {
          return why;
        }
      }
    }
  }
}

/** Parse a single dump snapshot and bind it to a single candidate snapshot; I/O or reader errors reject. */
/** @caps (!fs !exec !try) */
export function xavElfBindFiles(elfPath: string, mirPath: string, comp: string, td: string): string {
  const r = xaTry(
    (() => {
      const forms = parseLisp(readFile(mirPath));
      if ((pairp(forms) && (tail(forms) === null))) {
        return xavElfBindForm(readFile(elfPath), head(forms), comp, td);
      } else {
        return "expected exactly one MIR dump form";
      }
    })
  );
  if (al_eq(al_at(r, 0n), sym("ok"))) {
    return al_at(r, 1n);
  } else {
    return ("ELF binding error: " + al_str(al_at(r, 1n)));
  }
}

