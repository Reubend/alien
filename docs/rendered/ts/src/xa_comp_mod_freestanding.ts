// [Alien pure view (ts) | 195 fns, 0 structs | 8 effectful]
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

/** Return true when `av` names a freestanding target (`--target x86-64-none` / `aarch64-none` or alias). */
export function xaFsArgvFreestandingP(av: unknown): unknown {
  if ((av === null)) {
    return null;
  } else if ((al_equal(head(av), "--target") && pairp(tail(av)))) {
    const td = xaTgtLookup(head(tail(av)));
    if ((pairp(td) && al_truthy(xaTgtFreestandingP(td)))) {
      return true;
    } else {
      return xaFsArgvFreestandingP(tail(tail(av)));
    }
  } else {
    return xaFsArgvFreestandingP(tail(av));
  }
}

/** True when string `s` starts with prefix `pfx`. */
// local
function xaFsPfxP(s: unknown, pfx: unknown): unknown {
  const n = al_len(pfx);
  return (al_bool((al_len(s) >= n)) && al_equal(al_sub(s, 0n, n), pfx));
}

/** True when string `s` ends with suffix `sfx`. */
// local
function xaFsSfxP(s: unknown, sfx: unknown): unknown {
  const n = al_len(s);
  const m = al_len(sfx);
  return (al_bool((n >= m)) && al_equal(al_sub(s, al_wrap((n - m)), n), sfx));
}

/** Split non-empty string `s` by ASCII byte `sep`, rejecting empty segments unless `allow-empty` is true. */
// local
function xaFsSplitByteLoop(s: unknown, i: unknown, start: unknown, n: unknown, sep: unknown, allowEmpty: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    const part = al_sub(s, start, n);
    if (((!al_truthy(allowEmpty)) && (al_len(part) === 0n))) {
      return null;
    } else {
      return reverse(cons(part, acc));
    }
  } else if ((al_at(s, i) === sep)) {
    const part = al_sub(s, start, i);
    if (((!al_truthy(allowEmpty)) && (al_len(part) === 0n))) {
      return null;
    } else {
      return xaFsSplitByteLoop(s, al_wrap((i + 1n)), al_wrap((i + 1n)), n, sep, allowEmpty, cons(part, acc));
    }
  } else {
    return xaFsSplitByteLoop(s, al_wrap((i + 1n)), start, n, sep, allowEmpty, acc);
  }
}

/** Split string `s` on byte `sep`, returning a list of segments or `nil` on invalid empty segment. */
// local
function xaFsSplitByte(s: unknown, sep: unknown, allowEmpty: unknown): unknown {
  if ((al_len(s) === 0n)) {
    if (al_truthy(allowEmpty)) {
      return null;
    } else {
      return null;
    }
  } else {
    return xaFsSplitByteLoop(s, 0n, 0n, al_len(s), sep, allowEmpty, null);
  }
}

/** Join list of strings `xs` with separator `sep` using tail-recursive accumulation. */
// local
function xaFsJoin(xs: unknown, sep: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return bytesConcat(reverse(acc));
  } else {
    return xaFsJoin(tail(xs), sep, ((acc === null) ? cons(head(xs), acc) : cons(head(xs), cons(sep, acc))));
  }
}

/** Parse unsigned arbitrary-precision decimal integer from `s[i..n)`, returning nil on bad byte. */
// local
function xaFsParseDec(s: unknown, i: unknown, n: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    const c = al_at(s, i);
    if (((c >= 48n) && (c <= 57n))) {
      return xaFsParseDec(s, al_wrap((i + 1n)), n, ((acc * 10n) + al_wrap((c - 48n))));
    } else {
      return null;
    }
  }
}

/** Parse unsigned arbitrary-precision hex integer from `s[i..n)`, returning nil on bad byte. */
// local
function xaFsParseHex(s: unknown, i: unknown, n: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    const c = al_at(s, i);
    const d = (((c >= 48n) && (c <= 57n)) ? al_wrap((c - 48n)) : (((c >= 65n) && (c <= 70n)) ? al_wrap((c - 55n)) : (((c >= 97n) && (c <= 102n)) ? al_wrap((c - 87n)) : -1n)));
    if ((d < 0n)) {
      return null;
    } else {
      return xaFsParseHex(s, al_wrap((i + 1n)), n, ((acc * 16n) + d));
    }
  }
}

/** Parse decimal or `0x`/`0X` hex unsigned 64-bit integer from `raw`, failing closed with `flag` context. */
// local
function xaFsParseU64(raw: unknown, flag: unknown): unknown {
  const n = (stringp(raw) ? al_len(raw) : 0n);
  const v = ((n === 0n) ? null : (((n > 2n) &&
    (al_at(raw, 0n) === 48n) &&
    ((al_at(raw, 1n) === 120n) || (al_at(raw, 1n) === 88n))) ? xaFsParseHex(raw, 2n, n, 0n) : xaFsParseDec(raw, 0n, n, 0n)));
  if (((v === null) || (v < 0n) || (v > 18446744073709551615n))) {
    throw new Error(("freestanding: invalid u64 value for " + (flag + (": " + al_str(raw)))));
  } else {
    return v;
  }
}

/** True when every byte of `s` satisfies ASCII class `kind`: `'sym` `[A-Za-z0-9_.-]`, `'cident` `[A-Za-z0-9_]`, `'sec` `[.A-Za-z0-9_-]`. */
// local
function xaFsCharsOkLoop(s: unknown, i: unknown, n: unknown, kind: unknown): unknown {
  if ((i >= n)) {
    return true;
  } else {
    const c = al_at(s, i);
    const alnum = (
      (al_bool((c >= 48n)) && al_bool((c <= 57n))) ||
      ((al_bool((c >= 65n)) && al_bool((c <= 90n))) || (al_bool((c >= 97n)) && al_bool((c <= 122n))))
    );
    const ok = (al_eq(kind, sym("cident")) ? (al_truthy(alnum) ? alnum : al_bool((c === 95n))) : (al_eq(kind, sym("sym")) ? (
      al_truthy(alnum)
        ? alnum
        : (al_bool((c === 95n)) || (al_bool((c === 46n)) || al_bool((c === 45n))))
    ) : (
      al_truthy(alnum)
        ? alnum
        : (al_bool((c === 95n)) || (al_bool((c === 46n)) || al_bool((c === 45n))))
    )));
    if (al_truthy(ok)) {
      return xaFsCharsOkLoop(s, al_wrap((i + 1n)), n, kind);
    } else {
      return null;
    }
  }
}

/** True when byte `c` is an ASCII letter `[A-Za-z]`. */
// local
function xaFsAlphaP(c: unknown): unknown {
  return ((al_bool((c >= 65n)) && al_bool((c <= 90n))) || (al_bool((c >= 97n)) && al_bool((c <= 122n))));
}

/** Store a single-valued CLI option in `opts`, rejecting missing values or duplicate specifications. */
// local
function xaFsPutOnce(opts: unknown, key: unknown, rest: unknown, flag: unknown): unknown {
  if ((rest === null)) {
    throw new Error(("freestanding: missing value for " + flag));
  } else if (opts.has(key)) {
    throw new Error(("freestanding: duplicate option " + flag));
  } else {
    return mapPut(opts, key, head(rest));
  }
}

/** Parse freestanding CLI argv against the strict Section 2.2 positive option allowlist. */
// local
function xaFsParseCli(av: unknown, opts: unknown): unknown {
  if ((av === null)) {
    return opts;
  } else {
    const a = head(av);
    const rest = tail(av);
    if (al_equal(a, "--target")) {
      return xaFsParseCli(tail(rest), xaFsPutOnce(opts, "target", rest, a));
    } else if (al_equal(a, "--alien-s")) {
      return xaFsParseCli(rest, mapPut(opts, "alien-s", true));
    } else if (al_equal(a, "--file")) {
      return xaFsParseCli(tail(rest), xaFsPutOnce(opts, "file", rest, a));
    } else if (al_equal(a, "--quoted-def")) {
      if ((rest === null)) {
        throw new Error("freestanding: missing value for --quoted-def");
      } else {
        const parts = xaFsSplitByte(head(rest), 44n, null);
        if ((parts === null)) {
          throw new Error(("freestanding: invalid --quoted-def value: " + head(rest)));
        } else {
          return xaFsParseCli(tail(rest), mapPut(opts, "quoted-defs", xaAppendFast((opts.has("quoted-defs") ? (opts.get("quoted-defs") ?? null) : null), parts)));
        }
      }
    } else if (al_equal(a, "-O1")) {
      return xaFsParseCli(rest, mapPut(opts, "o2", null));
    } else if (al_equal(a, "-O2")) {
      return xaFsParseCli(rest, mapPut(opts, "o2", true));
    } else if (al_equal(a, "--caps")) {
      if (((rest === null) || (!(al_equal(head(rest), "none"))))) {
        throw new Error(("freestanding: only --caps none is permitted, got: " + ((rest === null) ? "<missing>" : head(rest))));
      } else {
        return xaFsParseCli(tail(rest), mapPut(opts, "caps", "none"));
      }
    } else if (al_equal(a, "--out-obj")) {
      return xaFsParseCli(tail(rest), xaFsPutOnce(opts, "out-obj", rest, a));
    } else if (al_equal(a, "--out-elf")) {
      return xaFsParseCli(tail(rest), xaFsPutOnce(opts, "out-elf", rest, a));
    } else if (al_equal(a, "--out-bin")) {
      return xaFsParseCli(tail(rest), xaFsPutOnce(opts, "out-bin", rest, a));
    } else if (al_equal(a, "--emit-header")) {
      return xaFsParseCli(tail(rest), xaFsPutOnce(opts, "emit-header", rest, a));
    } else if (al_equal(a, "--emit-symmap")) {
      return xaFsParseCli(tail(rest), xaFsPutOnce(opts, "emit-symmap", rest, a));
    } else if (al_equal(a, "--emit-mir")) {
      return xaFsParseCli(tail(rest), xaFsPutOnce(opts, "emit-mir", rest, a));
    } else if (al_equal(a, "--base-addr")) {
      return xaFsParseCli(tail(rest), xaFsPutOnce(opts, "base-addr", rest, a));
    } else if (al_equal(a, "--phys-addr")) {
      return xaFsParseCli(tail(rest), xaFsPutOnce(opts, "phys-addr", rest, a));
    } else if (al_equal(a, "--entry")) {
      return xaFsParseCli(tail(rest), xaFsPutOnce(opts, "entry", rest, a));
    } else if (al_equal(a, "--section")) {
      return xaFsParseCli(tail(rest), xaFsPutOnce(opts, "section", rest, a));
    } else if (al_equal(a, "--sym-prefix")) {
      return xaFsParseCli(tail(rest), xaFsPutOnce(opts, "sym-prefix", rest, a));
    } else if (al_equal(a, "--leaf-align")) {
      return xaFsParseCli(tail(rest), xaFsPutOnce(opts, "leaf-align", rest, a));
    } else if (al_equal(a, "--trap-mode")) {
      return xaFsParseCli(tail(rest), xaFsPutOnce(opts, "trap-mode", rest, a));
    } else if (al_equal(a, "--allow-priv-isa")) {
      return xaFsParseCli(rest, mapPut(opts, "allow-priv-isa", true));
    } else if (al_equal(a, "--allow-fp-simd")) {
      return xaFsParseCli(rest, mapPut(opts, "allow-fp-simd", true));
    } else if (al_equal(a, "--verify-ir")) {
      return xaFsParseCli(rest, mapPut(opts, "verify-ir", true));
    } else {
      throw new Error(("freestanding: unsupported option or argument: " + a));
    }
  }
}

/** Validate `--section <name>` against ELF section naming and reserved-section rules. */
// local
function xaFsValidateSection(sec: unknown): unknown {
  if (((!stringp(sec)) ||
    (al_len(sec) < 2n) ||
    (al_len(sec) > 64n) ||
    (!(al_at(sec, 0n) === 46n)) ||
    (!(al_truthy(xaFsCharsOkLoop(sec, 0n, al_len(sec), sym("sec"))))))) {
    throw new Error(("freestanding: invalid --section name: " + al_str(sec)));
  } else if ((al_equal(sec, ".data") ||
    al_equal(sec, ".bss") ||
    al_equal(sec, ".symtab") ||
    al_equal(sec, ".strtab") ||
    al_equal(sec, ".shstrtab") ||
    al_equal(sec, ".note.GNU-stack") ||
    al_truthy(xaFsPfxP(sec, ".rela")))) {
    throw new Error(("freestanding: --section collides with reserved ELF section: " + sec));
  } else {
    return sec;
  }
}

/** Validate optional `--sym-prefix <pfx>` against identifier syntax and reserved runtime/internal prefixes. */
// local
function xaFsValidateSymPfx(pfx: unknown): unknown {
  if (((pfx === null) || (al_len(pfx) === 0n))) {
    return "";
  } else if (((!(al_truthy(xaFsAlphaP(al_at(pfx, 0n))))) ||
    (!(al_truthy(xaFsCharsOkLoop(pfx, 0n, al_len(pfx), sym("cident"))))))) {
    throw new Error(("freestanding: invalid --sym-prefix: " + pfx));
  } else if ((al_truthy(xaFsPfxP(pfx, "_")) ||
    al_truthy(xaFsPfxP(pfx, "rt_")) ||
    al_truthy(xaFsPfxP(pfx, "xa_")) ||
    al_truthy(xaFsPfxP(pfx, "m4b_")) ||
    al_truthy(xaFsPfxP(pfx, "acr_")) ||
    al_truthy(xaFsPfxP(pfx, "alien_")))) {
    throw new Error(("freestanding: --sym-prefix uses reserved prefix: " + pfx));
  } else {
    return pfx;
  }
}

/** Validate `--trap-mode <inline|extern|sym:NAME>` and return `(cons mode-kind target-sym)`. */
// local
function xaFsValidateTrapMode(raw: unknown, hasObj: unknown, hasElf: unknown, hasBin: unknown): unknown {
  const tm = ((raw === null) ? "inline" : raw);
  if (al_equal(tm, "inline")) {
    return cons(sym("inline"), "rt_prim_oob");
  } else if (al_equal(tm, "extern")) {
    if (((!al_truthy(hasObj)) || al_truthy(hasElf) || al_truthy(hasBin))) {
      throw new Error("freestanding: --trap-mode extern is valid only with --out-obj (not --out-elf or --out-bin)");
    } else {
      return cons(sym("extern"), "rt_prim_oob");
    }
  } else if (al_truthy(xaFsPfxP(tm, "sym:"))) {
    const nm = al_sub(tm, 4n, al_len(tm));
    if (((!al_truthy(hasObj)) || al_truthy(hasElf) || al_truthy(hasBin))) {
      throw new Error("freestanding: --trap-mode sym:NAME is valid only with --out-obj (not --out-elf or --out-bin)");
    } else if (((al_len(nm) === 0n) ||
      (!(al_truthy(xaFsAlphaP(al_at(nm, 0n))) || (al_at(nm, 0n) === 95n))) ||
      (!(al_truthy(xaFsCharsOkLoop(nm, 0n, al_len(nm), sym("cident"))))))) {
      throw new Error(("freestanding: invalid --trap-mode symbol name: " + nm));
    } else if ((al_truthy(xaFsPfxP(nm, "_")) ||
      (al_truthy(xaFsPfxP(nm, "rt_")) && (!(al_equal(nm, "rt_prim_oob")))) ||
      al_truthy(xaFsPfxP(nm, "xa_")) ||
      al_truthy(xaFsPfxP(nm, "xfn_")) ||
      al_truthy(xaFsPfxP(nm, "xfn:")) ||
      al_truthy(xaFsPfxP(nm, "m4b_")) ||
      al_truthy(xaFsPfxP(nm, "acr_")) ||
      al_truthy(xaFsPfxP(nm, "alien_")))) {
      throw new Error(("freestanding: --trap-mode symbol uses reserved prefix: " + nm));
    } else {
      return cons(sym("sym"), nm);
    }
  } else {
    throw new Error(("freestanding: invalid --trap-mode (expected inline, extern, or sym:NAME): " + tm));
  }
}

/** Validate `--leaf-align` (1|4|16|32|64; min 4 on AArch64) and return integer alignment. */
// local
function xaFsValidateLeafAlign(raw: unknown, isA64: unknown): unknown {
  const n = ((raw === null) ? 32n : xaFsParseU64(raw, "--leaf-align"));
  if ((!((n === 1n) || (n === 4n) || (n === 16n) || (n === 32n) || (n === 64n)))) {
    throw new Error(("freestanding: --leaf-align must be 1, 4, 16, 32, or 64, got: " + al_str(raw)));
  } else if ((al_truthy(isA64) && (n === 1n))) {
    throw new Error("freestanding: --leaf-align 1 is invalid on aarch64-none (minimum 4)");
  } else {
    return n;
  }
}

/** Collapse `.`, `..`, and empty segments in a slash-split absolute path list. */
// local
function xaFsNormSegs(segs: unknown, acc: unknown): unknown {
  if ((segs === null)) {
    if ((acc === null)) {
      return "/";
    } else {
      return ("/" + xaFsJoin(reverse(acc), "/", null));
    }
  } else {
    const s = head(segs);
    if (((al_len(s) === 0n) || al_equal(s, "."))) {
      return xaFsNormSegs(tail(segs), acc);
    } else if (al_equal(s, "..")) {
      return xaFsNormSegs(tail(segs), ((acc === null) ? null : tail(acc)));
    } else {
      return xaFsNormSegs(tail(segs), cons(s, acc));
    }
  }
}

/** Find the last `/` index in `s`, or `-1` if absent. */
// local
function xaFsLastSlash(s: unknown, i: unknown, last: unknown): unknown {
  if ((i >= al_len(s))) {
    return last;
  } else {
    return xaFsLastSlash(s, al_wrap((i + 1n)), ((al_at(s, i) === 47n) ? i : last));
  }
}

/** Try to resolve symlink target of `p` via `sys-readlink` up to `fuel` hops, returning normalized path. */
// local
/** @caps (!fs-ro !try) */
function xaFsResolveLink(p: unknown, fuel: unknown): unknown {
  if ((fuel <= 0n)) {
    return p;
  } else {
    const r = xaTry(
      (() => {
        return sysReadlink(p);
      })
    );
    if (((!vecp(r)) ||
      (!(al_eq(al_vec_ref(r, 0n), sym("ok")))) ||
      (!(stringp(al_vec_ref(r, 1n)))) ||
      (al_len(al_vec_ref(r, 1n)) === 0n))) {
      return p;
    } else {
      const tgt = al_vec_ref(r, 1n);
      const abs_2 = (
        (al_at(tgt, 0n) === 47n)
          ? tgt
          : (() => {
            const sl = xaFsLastSlash(p, 0n, -1n);
            return (((sl <= 0n) ? "/" : al_sub(p, 0n, sl)) + ("/" + tgt));
          })()
      );
      const norm = xaFsNormSegs(xaFsSplitByte(abs_2, 47n, true), null);
      return xaFsResolveLink(norm, al_wrap((fuel - 1n)));
    }
  }
}

/** Normalize a filesystem path against `cwd`, resolving existing file or parent-directory symlinks. */
// local
/** @caps (!fs-ro !try) */
function xaFsCanonPath(p: unknown, cwd: unknown): unknown {
  const abs_2 = (((al_len(p) > 0n) && (al_at(p, 0n) === 47n)) ? p : (cwd + ("/" + p)));
  const norm = xaFsNormSegs(xaFsSplitByte(abs_2, 47n, true), null);
  const sl = xaFsLastSlash(norm, 0n, -1n);
  const dir = ((sl <= 0n) ? "/" : al_sub(norm, 0n, sl));
  const base = ((sl < 0n) ? norm : al_sub(norm, al_wrap((sl + 1n)), al_len(norm)));
  const rdir = xaFsResolveLink(dir, 8n);
  const joined = (al_equal(rdir, "/") ? ("/" + base) : (rdir + ("/" + base)));
  return xaFsResolveLink(joined, 8n);
}

/** Reject any pairwise raw or canonical path collision across input and all output paths. */
// local
/** @caps (!fs-ro !try) */
function xaFsCheckPathAliases(pairs: unknown, rawM: unknown, canM: unknown, cwd: unknown): unknown {
  if ((pairs === null)) {
    return true;
  } else {
    const ent = head(pairs);
    const flag = head(ent);
    const p = tail(ent);
    if (((p === null) || (al_len(p) === 0n))) {
      return xaFsCheckPathAliases(tail(pairs), rawM, canM, cwd);
    } else {
      const cp = xaFsCanonPath(p, cwd);
      if (rawM.has(p)) {
        throw new Error(("freestanding: path alias collision between " + ((rawM.get(p) ?? null) + (" and " + flag))));
      } else if (canM.has(cp)) {
        throw new Error(("freestanding: canonical path collision between " + ((canM.get(cp) ?? null) + (" and " + flag))));
      } else {
        return xaFsCheckPathAliases(tail(pairs), mapPut(rawM, p, flag), mapPut(canM, cp, flag), cwd);
      }
    }
  }
}

/** Index top-level `(def|def-|defun|defun-local <name> ...)` forms in `forms` into `(cons def-map dup-map)`. */
// local
function xaFsIndexDefs(forms: unknown, dm: unknown, dups: unknown): unknown {
  if ((forms === null)) {
    return cons(dm, dups);
  } else {
    const f = head(forms);
    if ((pairp(f) &&
      (al_eq(head(f), sym("def")) ||
        al_eq(head(f), sym("def-")) ||
        al_eq(head(f), sym("defun")) ||
        al_eq(head(f), sym("defun-local"))) &&
      pairp(tail(f)) &&
      symbolp(nth(1n, f)))) {
      const nm = symbolToString(nth(1n, f));
      if (dm.has(nm)) {
        return xaFsIndexDefs(tail(forms), dm, mapPut(dups, nm, true));
      } else {
        return xaFsIndexDefs(tail(forms), mapPut(dm, nm, f), dups);
      }
    } else {
      return xaFsIndexDefs(tail(forms), dm, dups);
    }
  }
}

/** Extract callee names from `(append (<d1>) (<d2>) ...)`, failing closed on any non-0-arg call shape. */
// local
function xaFsQdefAppendArgs(args: unknown, acc: unknown): unknown {
  if ((args === null)) {
    return reverse(acc);
  } else {
    const a = head(args);
    if ((pairp(a) && symbolp(head(a)) && (tail(a) === null))) {
      return xaFsQdefAppendArgs(tail(args), cons(symbolToString(head(a)), acc));
    } else {
      throw new Error(("freestanding: --quoted-def append arg must be (<def-name>), got: " + al_str(a)));
    }
  }
}

/** Push `(name . (depth . vis))` worklist entries in reverse so they pop in exact argument order. */
// local
function xaFsQdefPushWork(names: unknown, depth: unknown, vis: unknown, stk: unknown): unknown {
  if ((names === null)) {
    return stk;
  } else {
    return xaFsQdefPushWork(tail(names), depth, vis, cons([head(names), depth, vis], stk));
  }
}

/** Resolve `--quoted-def` names via closed 2-shape syntactic extraction (depth <= 16, expanded forms <= 4096). */
// local
function xaFsExtractQdefsLoop(stk: unknown, dm: unknown, dups: unknown, cnt: unknown, acc: unknown): unknown {
  if ((stk === null)) {
    return reverse(acc);
  } else {
    const it = head(stk);
    const nm = nth(0n, it);
    const depth = nth(1n, it);
    const vis = nth(2n, it);
    const rest = tail(stk);
    if ((depth > 16n)) {
      throw new Error(("freestanding: --quoted-def nesting exceeds depth 16 at " + nm));
    } else if ((cnt > 4096n)) {
      throw new Error("freestanding: --quoted-def expanded form count exceeds limit (4096)");
    } else if (vis.has(nm)) {
      throw new Error(("freestanding: --quoted-def cycle detected at " + nm));
    } else if (dups.has(nm)) {
      throw new Error(("freestanding: duplicate top-level def for --quoted-def " + nm));
    } else if ((!dm.has(nm))) {
      throw new Error(("freestanding: --quoted-def not found: " + nm));
    } else {
      const f = (dm.get(nm) ?? null);
      const okHdr = (
        al_truthy(xaAirProperListP(f))
          ? (al_bool((xaListLen(f) === 4n)) && al_bool((nth(2n, f) === null)))
          : null
      );
      const body = (al_truthy(okHdr) ? nth(3n, f) : null);
      if ((!al_truthy(okHdr))) {
        throw new Error(("freestanding: --quoted-def " + (nm + " must have shape (def name () body)")));
      } else if ((pairp(body) &&
        al_eq(head(body), sym("quote")) &&
        pairp(tail(body)) &&
        (tail(tail(body)) === null) &&
        al_truthy(xaAirProperListP(nth(1n, body))))) {
        const qs = nth(1n, body);
        const ncnt = al_wrap((cnt + xaListLen(qs)));
        if ((ncnt > 4096n)) {
          throw new Error("freestanding: --quoted-def expanded form count exceeds limit (4096)");
        } else {
          return xaFsExtractQdefsLoop(rest, dm, dups, ncnt, xaRevPrepend(qs, acc));
        }
      } else if ((pairp(body) &&
        al_eq(head(body), sym("append")) &&
        al_truthy(xaAirProperListP(body)) &&
        pairp(tail(body)))) {
        const subs = xaFsQdefAppendArgs(tail(body), null);
        const ncnt = al_wrap((cnt + xaListLen(subs)));
        if ((ncnt > 4096n)) {
          throw new Error("freestanding: --quoted-def expansion budget exceeded (4096)");
        } else {
          return xaFsExtractQdefsLoop(xaFsQdefPushWork(reverse(subs), al_wrap((depth + 1n)), mapPut(vis, nm, true), rest), dm, dups, ncnt, acc);
        }
      } else {
        throw new Error(("freestanding: --quoted-def " + (nm + " uses disallowed non-syntactic body")));
      }
    }
  }
}

/** Extract Typed Alien-S module forms from parsed `all-forms` in exact `--quoted-def` CLI order. */
// local
function xaFsExtractQdefs(allForms: unknown, qnames: unknown): unknown {
  const ix = xaFsIndexDefs(allForms, new Map(), new Map());
  const stk = xaFsQdefPushWork(reverse(qnames), 0n, new Map(), null);
  return xaFsExtractQdefsLoop(stk, head(ix), tail(ix), 0n, null);
}

/** Iterative worklist scan rejecting `(popcnt ...)` unless `allow-fp-simd` is true and leaf is non-ISR. */
// local
function xaFsCheckPopcntStk(stk: unknown, leafNm: unknown, isrP: unknown, allowFpSimd: unknown): unknown {
  if ((stk === null)) {
    return true;
  } else {
    const x = head(stk);
    const rest = tail(stk);
    if ((!pairp(x))) {
      return xaFsCheckPopcntStk(rest, leafNm, isrP, allowFpSimd);
    } else if (al_eq(head(x), sym("popcnt"))) {
      if (al_truthy(isrP)) {
        throw new Error(("freestanding: (popcnt ...) is forbidden in (attrs isr) leaf " + leafNm));
      } else if ((!al_truthy(allowFpSimd))) {
        throw new Error(("freestanding: (popcnt ...) requires --allow-fp-simd in leaf " + leafNm));
      } else {
        return xaFsCheckPopcntStk(cons(tail(x), rest), leafNm, isrP, allowFpSimd);
      }
    } else {
      return xaFsCheckPopcntStk(cons(head(x), cons(tail(x), rest)), leafNm, isrP, allowFpSimd);
    }
  }
}

/** Parse one `(struct-layout [:packed] Name (field ty) ...)` into `(list name sizeof fields)` where each field is `(fname off w)`. */
// local
function xaFsParseStructMetaFields(fs: unknown, packedP: unknown, off: unknown, maxa: unknown, acc: unknown): unknown {
  if ((fs === null)) {
    const tot = (al_truthy(packedP) ? off : xaAirRtSAlignUp(off, maxa));
    return cons(tot, reverse(acc));
  } else {
    const f = head(fs);
    const fnm = xaAirRtSName(head(f));
    const w = xaAirRtSFieldWidth(nth(1n, f));
    const fa = (al_truthy(packedP) ? 1n : w);
    const aoff = xaAirRtSAlignUp(off, fa);
    const nmaxa = ((fa > maxa) ? fa : maxa);
    return xaFsParseStructMetaFields(tail(fs), packedP, (aoff + w), nmaxa, cons([fnm, aoff, w], acc));
  }
}

/** Parse `(def name (params...) -> i64 ...)` parameter list into `(cons param-specs abi-words)`. */
// local
function xaFsParseParamsMeta(ps: unknown, acc: unknown, words: unknown): unknown {
  if ((ps === null)) {
    return cons(reverse(acc), words);
  } else {
    const p = head(ps);
    const pnm = xaAirRtSName(head(p));
    const ty = nth(1n, p);
    if (al_eq(ty, sym("i64"))) {
      return xaFsParseParamsMeta(tail(ps), cons([pnm, sym("i64")], acc), al_wrap((words + 1n)));
    } else if ((pairp(ty) && al_eq(head(ty), sym("slice")) && pairp(tail(ty)) && al_eq(nth(1n, ty), sym("u8")))) {
      const mutP = (pairp(tail(tail(ty))) && al_eq(nth(2n, ty), sym("mut")));
      return xaFsParseParamsMeta(tail(ps), cons([pnm, (al_truthy(mutP) ? sym("slice-mut") : sym("slice-ro"))], acc), al_wrap((words + 2n)));
    } else {
      throw new Error(("freestanding: unsupported parameter type in " + pnm));
    }
  }
}

/** Scan Typed Alien-S module forms for popcnt policy, struct metadata, and leaf metadata (`(structs . leaves)`). */
// local
function xaFsScanSrcMeta(forms: unknown, symPfx: unknown, allowFpSimd: unknown, structsAcc: unknown, leavesAcc: unknown): unknown {
  if ((forms === null)) {
    return cons(reverse(structsAcc), reverse(leavesAcc));
  } else {
    const f = head(forms);
    if ((pairp(f) && al_eq(head(f), sym("struct-layout")))) {
      const rest = tail(f);
      const packedP = (pairp(rest) && (symbolp(head(rest)) && al_equal(symbolToString(head(rest)), ":packed")));
      const after = (al_truthy(packedP) ? tail(rest) : rest);
      const snm = xaAirRtSName(head(after));
      const fm = xaFsParseStructMetaFields(tail(after), packedP, 0n, 1n, null);
      return xaFsScanSrcMeta(tail(forms), symPfx, allowFpSimd, cons([snm, head(fm), tail(fm)], structsAcc), leavesAcc);
    } else if ((pairp(f) && al_eq(head(f), sym("def")) && (xaListLen(f) >= 6n))) {
      const rawNm = xaAirRtSName(nth(1n, f));
      const emitNm = (symPfx + rawNm);
      const pm = xaFsParseParamsMeta(nth(2n, f), null, 0n);
      const ap = xaAirRtSParseDefAttrs(tail(tail(tail(tail(tail(f))))));
      const isrP = head(ap);
      const _pc = xaFsCheckPopcntStk(tail(ap), rawNm, isrP, allowFpSimd);
      return xaFsScanSrcMeta(tail(forms), symPfx, allowFpSimd, structsAcc, cons([rawNm, emitNm, head(pm), tail(pm), isrP], leavesAcc));
    } else {
      return xaFsScanSrcMeta(tail(forms), symPfx, allowFpSimd, structsAcc, leavesAcc);
    }
  }
}

/** True when `s` is non-empty NUL-free printable ASCII matching `[A-Za-z0-9_.-]+`. */
// local
function xaFsElfSymOkP(s: unknown): unknown {
  return (stringp(s) ? ((al_len(s) > 0n) ? xaFsCharsOkLoop(s, 0n, al_len(s), sym("sym")) : null) : null);
}

/** Unconditionally validate ELF symbol representability and pairwise uniqueness before label assignment. */
// local
function xaFsValidateLeafSyms(leaves: unknown, trapMode: unknown, trapSym: unknown, seen: unknown): unknown {
  if ((leaves === null)) {
    return true;
  } else {
    const lf = head(leaves);
    const raw = nth(0n, lf);
    const emit = nth(1n, lf);
    if ((!al_truthy(xaFsElfSymOkP(raw)))) {
      throw new Error(("freestanding: leaf name is not a valid ELF symbol ([A-Za-z0-9_.-]+): " + raw));
    } else if ((!al_truthy(xaFsElfSymOkP(emit)))) {
      throw new Error(("freestanding: emitted leaf name is not a valid ELF symbol: " + emit));
    } else if (al_equal(emit, "rt_prim_oob")) {
      throw new Error("freestanding: emitted leaf name collides with reserved rt_prim_oob");
    } else if (((!(al_eq(trapMode, sym("inline")))) && al_equal(emit, trapSym))) {
      throw new Error(("freestanding: emitted leaf name collides with --trap-mode target: " + trapSym));
    } else if (seen.has(emit)) {
      throw new Error(("freestanding: duplicate emitted ELF symbol: " + emit));
    } else {
      return xaFsValidateLeafSyms(tail(leaves), trapMode, trapSym, mapPut(seen, emit, true));
    }
  }
}

/** True when AIR type `ty` is one of the 6 freestanding scalar/pointer/bool types (`i64/i32/i16/i8/ptr/b1`). */
// local
function xaFsAirTyOkP(ty: unknown): unknown {
  const s = (stringp(ty) ? ty : al_str(ty));
  return (
    al_equal(s, "i64") ||
    (
      al_equal(s, "i32") ||
      (al_equal(s, "i16") || (al_equal(s, "i8") || (al_equal(s, "ptr") || al_equal(s, "b1"))))
    )
  );
}

/** Verify every `(name type ...)` entry in `ps` has an allowed freestanding AIR-L type. */
// local
function xaFsCheckAirTys(ps: unknown, fnNm: unknown, ctx: unknown): unknown {
  if ((ps === null)) {
    return true;
  } else {
    const p = head(ps);
    const ty = (pairp(p) ? nth(1n, p) : p);
    if (al_truthy(xaFsAirTyOkP(ty))) {
      return xaFsCheckAirTys(tail(ps), fnNm, ctx);
    } else {
      throw new Error(("freestanding AIR-L audit: disallowed type " + (al_str(ty) + (" in " + (fnNm + (" (" + (ctx + ")")))))));
    }
  }
}

/** True when `op` is in the strict positive freestanding AIR-L ALU/bit/cmp/ptr/mem/atomic/fence allowlist. */
// local
function xaFsAirOpBaseP(op: unknown): unknown {
  return (
    al_equal(op, "l.add") ||
    (
      al_equal(op, "l.sub") ||
      (
        al_equal(op, "l.mul") ||
        (
          al_equal(op, "l.umulh") ||
          (
            al_equal(op, "l.mulh") ||
            (
              al_equal(op, "l.neg") ||
              (
                al_equal(op, "l.and") ||
                (
                  al_equal(op, "l.or") ||
                  (
                    al_equal(op, "l.xor") ||
                    (
                      al_equal(op, "l.not") ||
                      (
                        al_equal(op, "l.shl") ||
                        (
                          al_equal(op, "l.shr") ||
                          (
                            al_equal(op, "l.sar") ||
                            (
                              al_equal(op, "l.ctz") ||
                              (
                                al_equal(op, "l.clz") ||
                                (
                                  al_equal(op, "l.bswap") ||
                                  (
                                    al_equal(op, "l.zext") ||
                                    (
                                      al_equal(op, "l.sext") ||
                                      (
                                        al_equal(op, "l.trunc") ||
                                        (
                                          al_equal(op, "l.eq") ||
                                          (
                                            al_equal(op, "l.ne") ||
                                            (
                                              al_equal(op, "l.lt") ||
                                              (
                                                al_equal(op, "l.le") ||
                                                (
                                                  al_equal(op, "l.gt") ||
                                                  (
                                                    al_equal(op, "l.ge") ||
                                                    (
                                                      al_equal(op, "l.ult") ||
                                                      (
                                                        al_equal(op, "l.ule") ||
                                                        (
                                                          al_equal(op, "l.ugt") ||
                                                          (
                                                            al_equal(op, "l.uge") ||
                                                            (
                                                              al_equal(op, "l.select") ||
                                                              (
                                                                al_equal(op, "l.i64.to.ptr") ||
                                                                (
                                                                  al_equal(op, "l.ptr.to.i64") ||
                                                                  (
                                                                    al_equal(op, "l.ptr.add") ||
                                                                    (
                                                                      al_equal(op, "l.load") ||
                                                                      (
                                                                        al_equal(op, "l.load.imm") ||
                                                                        (
                                                                          al_equal(op, "l.loadx") ||
                                                                          (
                                                                            al_equal(op, "l.store") ||
                                                                            (
                                                                              al_equal(op, "l.storex") ||
                                                                              (
                                                                                al_equal(op, "l.load.vol") ||
                                                                                (
                                                                                  al_equal(op, "l.store.vol") ||
                                                                                  (
                                                                                    al_equal(op, "l.load.acq") ||
                                                                                    (
                                                                                      al_equal(op, "l.store.rel") ||
                                                                                      (al_equal(op, "l.cas") || (al_equal(op, "l.xadd") || al_equal(op, "l.fence")))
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

/** Audit one `l.isa` instruction against `--allow-priv-isa`, target ISA, and AArch64 sysreg allowlist + direction. */
// local
function xaFsAuditLisa(ins: unknown, fnNm: unknown, isa: unknown, allowPrivP: unknown): unknown {
  if ((!al_truthy(allowPrivP))) {
    throw new Error(("freestanding AIR-L audit: privileged l.isa requires --allow-priv-isa in " + fnNm));
  } else {
    const attrs = xaAirInstAttrs(ins);
    const ka = xaAirVGetAttr(attrs, "isa");
    const kind = ((pairp(ka) && stringp(tail(ka))) ? tail(ka) : "");
    const info = xaAirIsaInfo(kind);
    const wantArch = (al_equal(isa, "x86-64") ? "x64" : "a64");
    if (((info === null) || (!(al_equal(nth(0n, info), wantArch))))) {
      throw new Error(("freestanding AIR-L audit: wrong-target or unknown l.isa " + (kind + (" in " + fnNm))));
    } else if ((!(nth(3n, info) === null))) {
      const sa = xaAirVGetAttr(attrs, "sysreg");
      const sn = ((pairp(sa) && stringp(tail(sa))) ? tail(sa) : "");
      const si = xaAirA64SysregInfo(sn);
      const need = nth(3n, info);
      if ((si === null)) {
        throw new Error(("freestanding AIR-L audit: disallowed sysreg " + (sn + (" in " + fnNm))));
      } else if ((al_equal(need, "r") && al_equal(nth(1n, si), "wo"))) {
        throw new Error(("freestanding AIR-L audit: read of write-only sysreg " + (sn + (" in " + fnNm))));
      } else if ((al_equal(need, "w") && al_equal(nth(1n, si), "ro"))) {
        throw new Error(("freestanding AIR-L audit: write to read-only sysreg " + (sn + (" in " + fnNm))));
      } else {
        return true;
      }
    } else {
      return true;
    }
  }
}

/** Audit all instructions `i..n-1` of one AIR-L block, returning `t` if any `l.isa` was seen (else `has-priv`). */
// local
function xaFsAuditBlkInsts(insts: unknown, i: unknown, n: unknown, fnNm: unknown, isa: unknown, isrP: unknown, leafSet: unknown, allowPrivP: unknown, allowFpSimd: unknown, hasPriv: unknown): unknown {
  if ((i >= n)) {
    return hasPriv;
  } else {
    const ins = xaAirVInstAt(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const attrs = xaAirInstAttrs(ins);
    const _ty = xaFsCheckAirTys(xaAirInstDsts(ins), fnNm, op);
    const _sp = (
      al_truthy(xaAirVHasAttrP(attrs, "safepoint"))
        ? (() => { throw new Error(("freestanding AIR-L audit: safepoint instruction forbidden in " + fnNm)); })()
        : true
    );
    if (al_truthy(xaFsAirOpBaseP(op))) {
      return xaFsAuditBlkInsts(insts, al_wrap((i + 1n)), n, fnNm, isa, isrP, leafSet, allowPrivP, allowFpSimd, hasPriv);
    } else if (al_equal(op, "l.popcnt")) {
      if ((al_truthy(allowFpSimd) && (!al_truthy(isrP)))) {
        return xaFsAuditBlkInsts(insts, al_wrap((i + 1n)), n, fnNm, isa, isrP, leafSet, allowPrivP, allowFpSimd, hasPriv);
      } else {
        throw new Error(("freestanding AIR-L audit: l.popcnt forbidden without --allow-fp-simd (or in isr) in " + fnNm));
      }
    } else if (al_equal(op, "call.rt")) {
      const callee = xaAirVCalleeName(xaAirInstArgs(ins));
      if ((stringp(callee) && leafSet.has(callee))) {
        return xaFsAuditBlkInsts(insts, al_wrap((i + 1n)), n, fnNm, isa, isrP, leafSet, allowPrivP, allowFpSimd, hasPriv);
      } else {
        throw new Error(("freestanding AIR-L audit: external or runtime call.rt forbidden: " + (al_str(callee) + (" in " + fnNm))));
      }
    } else if (al_equal(op, "l.isa")) {
      const _ok = xaFsAuditLisa(ins, fnNm, isa, allowPrivP);
      return xaFsAuditBlkInsts(insts, al_wrap((i + 1n)), n, fnNm, isa, isrP, leafSet, allowPrivP, allowFpSimd, true);
    } else {
      throw new Error(("freestanding AIR-L audit: disallowed AIR-L op " + (op + (" in " + fnNm))));
    }
  }
}

/** Audit all blocks `i..n-1` of one AIR-L function, enforcing strict terminator allowlist and returning `has-priv`. */
// local
function xaFsAuditFnBlks(blks: unknown, i: unknown, n: unknown, fnNm: unknown, isa: unknown, isrP: unknown, leafSet: unknown, allowPrivP: unknown, allowFpSimd: unknown, hasPriv: unknown): unknown {
  if ((i >= n)) {
    return hasPriv;
  } else {
    const blk = xaAirVBlkAt(blks, i);
    const _bp = xaFsCheckAirTys(xaAirBlkParams(blk), fnNm, "block-param");
    const insts = xaAirBlkInsts(blk);
    const hp1 = xaFsAuditBlkInsts(insts, 0n, xaAirVNinsts(insts), fnNm, isa, isrP, leafSet, allowPrivP, allowFpSimd, hasPriv);
    const tm = xaAirBlkTerm(blk);
    const top = ((tm === null) ? "" : al_str(xaAirTermOp(tm)));
    const targs = ((tm === null) ? null : xaAirTermArgs(tm));
    const _tok = ((al_equal(top, "ret") || al_equal(top, "jump") || al_equal(top, "br")) ? true : ((al_equal(top, "trap") && pairp(targs) && al_equal(al_str(xaAirVOpArg1(head(targs))), "bounds")) ? true : (() => { throw new Error(("freestanding AIR-L audit: disallowed terminator " + (top + (" in " + fnNm)))); })()));
    return xaFsAuditFnBlks(blks, al_wrap((i + 1n)), n, fnNm, isa, isrP, leafSet, allowPrivP, allowFpSimd, hp1);
  }
}

/** Audit every function in `funcs` and return map `fn-name -> priv-p`. */
// local
function xaFsAuditLmodFns(funcs: unknown, isa: unknown, leafSet: unknown, allowPrivP: unknown, allowFpSimd: unknown, privM: unknown): unknown {
  if ((funcs === null)) {
    return privM;
  } else {
    const fn = head(funcs);
    const fnNm = xaAirFnName(fn);
    const fattrs = xaAirFnAttrs(fn);
    const isrP = xaAirVHasAttrP(fattrs, "isr");
    const _a = (
      (al_truthy(xaAirVHasAttrP(fattrs, "noguard")) &&
        al_truthy(xaAirVHasAttrP(fattrs, "no-tc")) &&
        (xaAirFnCaps(fn) === 0n))
        ? true
        : (() => { throw new Error(("freestanding AIR-L audit: function must be noguard, no-tc, caps=0: " + fnNm)); })()
    );
    const _pt = xaFsCheckAirTys(xaAirFnParams(fn), fnNm, "param");
    const _rt = xaFsCheckAirTys(xaAirFnRets(fn), fnNm, "ret");
    const blks = xaAirFnBlocks(fn);
    const hp = xaFsAuditFnBlks(blks, 0n, xaAirVNblks(blks), fnNm, isa, isrP, leafSet, allowPrivP, allowFpSimd, null);
    return xaFsAuditLmodFns(tail(funcs), isa, leafSet, allowPrivP, allowFpSimd, mapPut(privM, fnNm, hp));
  }
}

/** Mandatory strict positive freestanding AIR-L audit (Section 2.3); returns map `fn-name -> priv-p`. */
export function xaFsAuditLmod(lmod: unknown, isa: unknown, leafSet: unknown, allowPrivP: unknown, allowFpSimd: unknown): unknown {
  if ((!(xaAirModData(lmod) === null))) {
    throw new Error("freestanding AIR-L audit: AIR module data entries are forbidden on freestanding targets");
  } else {
    return xaFsAuditLmodFns(xaAirModFuncs(lmod), isa, leafSet, allowPrivP, allowFpSimd, new Map());
  }
}

/** True when x86-64 opcode `op` is unconditionally permitted in freestanding GPR-only MIR. */
// local
function xaFsX64OpBaseP(op: unknown): unknown {
  switch (op) {
    case 0n:
    case 1n:
    case 2n:
    case 3n:
    case 4n:
    case 5n:
    case 6n:
    case 7n:
    case 8n:
    case 9n:
    case 10n:
    case 11n:
    case 12n:
    case 13n:
    case 14n:
    case 18n:
    case 19n:
    case 20n:
    case 21n:
    case 22n:
    case 23n:
    case 24n:
    case 25n:
    case 26n:
    case 27n:
    case 28n:
    case 29n:
    case 30n:
    case 31n:
    case 32n:
    case 33n:
    case 34n:
    case 35n:
    case 36n:
    case 37n:
    case 38n:
    case 39n:
    case 40n:
    case 41n:
    case 42n:
    case 43n:
    case 44n:
    case 45n:
    case 51n:
    case 52n:
    case 56n:
    case 57n:
    case 58n:
    case 61n:
    case 62n:
    case 63n:
    case 64n:
    case 65n:
    case 66n:
    case 67n:
    case 72n:
    case 73n:
    case 74n:
    case 75n:
    case 76n:
    case 77n:
    case 78n:
    case 120n:
    case 135n:
    case 136n:
    case 137n:
    case 138n:
    case 139n:
    case 140n:
    case 141n:
    case 142n:
    case 143n:
    case 144n:
    case 145n:
    case 148n:
    case 163n:
    case 183n:
    case 186n:
    case 187n:
    case 188n:
    case 189n:
    case 190n:
    case 191n:
    case 207n:
    case 238n:
    case 245n:
    case 246n:
    case 247n:
    case 248n:
    case 261n:
    case 263n:
    {
      return true;
    }
    default:
    {
      return null;
    }
  }
}

/** True when x86-64 opcode `op` is in the opt-in `--allow-priv-isa` lowering matrix (`68`, `103`, `227..237`). */
// local
function xaFsX64OpPrivP(op: unknown): unknown {
  return (
    al_bool((op === 68n)) ||
    (al_bool((op === 103n)) || (al_bool((op >= 227n)) && al_bool((op <= 237n))))
  );
}

/** Collect local label definitions `(0 lbl)` inside one x86-64 leaf IR list. */
// local
function xaFsX64LocalLbls(xs: unknown, m: unknown): unknown {
  if ((xs === null)) {
    return m;
  } else {
    const ins = head(xs);
    return xaFsX64LocalLbls(tail(xs), ((pairp(ins) && (head(ins) === 0n)) ? mapPut(m, nth(1n, ins), true) : m));
  }
}

/** Compute 16-bit GPR write mask of an allowed freestanding x86-64 MIR instruction. */
// local
function xaFsX64DefMask(ins: unknown): unknown {
  const op = head(ins);
  switch (op) {
    case 1n:
    case 2n:
    case 4n:
    case 11n:
    case 12n:
    case 14n:
    case 19n:
    case 23n:
    case 24n:
    case 25n:
    case 26n:
    case 27n:
    case 29n:
    case 30n:
    case 31n:
    case 32n:
    case 33n:
    case 34n:
    case 35n:
    case 36n:
    case 37n:
    case 38n:
    case 40n:
    case 42n:
    case 44n:
    case 56n:
    case 57n:
    case 58n:
    case 61n:
    case 62n:
    case 67n:
    case 69n:
    case 77n:
    case 78n:
    case 120n:
    case 135n:
    case 137n:
    case 138n:
    case 139n:
    case 141n:
    case 143n:
    case 148n:
    case 163n:
    case 183n:
    case 187n:
    case 189n:
    case 207n:
    case 235n:
    case 236n:
    case 245n:
    case 246n:
    case 247n:
    case 261n:
    {
      return al_wrap((1n << (nth(1n, ins) & 63n)));
    }
    case 76n:
    case 140n:
    case 145n:
    {
      return al_wrap((1n << (nth(2n, ins) & 63n)));
    }
    case 72n:
    case 73n:
    {
      return al_wrap((1n << (nth(3n, ins) & 63n)));
    }
    case 74n:
    {
      return 1n;
    }
    case 52n:
    {
      return 4n;
    }
    case 63n:
    case 64n:
    case 65n:
    case 66n:
    case 68n:
    case 233n:
    case 238n:
    {
      return 5n;
    }
    case 103n:
    {
      return 15n;
    }
    case 227n:
    case 228n:
    case 229n:
    {
      return 1n;
    }
    default:
    {
      return 0n;
    }
  }
}

/** Detect x86-64 memory access `(base . disp)` (including indexed ops; indexed `rsp` fails closed) or `nil`. */
// local
function xaFsX64MemBd(ins: unknown): unknown {
  const op = head(ins);
  switch (op) {
    case 2n:
    case 14n:
    case 38n:
    case 135n:
    case 143n:
    case 245n:
    case 261n:
    {
      return cons(nth(2n, ins), nth(3n, ins));
    }
    case 3n:
    case 39n:
    case 72n:
    case 73n:
    case 74n:
    case 136n:
    case 142n:
    case 144n:
    {
      return cons(nth(1n, ins), nth(2n, ins));
    }
    case 40n:
    case 42n:
    case 44n:
    case 120n:
    case 187n:
    case 246n:
    case 247n:
    {
      const b = nth(2n, ins);
      const d = xaIdxDisp(ins);
      if ((b === 4n)) {
        return cons(4n, -1n);
      } else {
        return cons(b, d);
      }
    }
    case 41n:
    case 43n:
    case 45n:
    case 188n:
    case 248n:
    {
      const b = nth(1n, ins);
      const d = xaIdxDisp(ins);
      if ((b === 4n)) {
        return cons(4n, -1n);
      } else {
        return cons(b, d);
      }
    }
    case 190n:
    {
      const b = nth(1n, ins);
      const d = nth(4n, ins);
      if ((b === 4n)) {
        return cons(4n, -1n);
      } else {
        return cons(b, d);
      }
    }
    default:
    {
      return null;
    }
  }
}

/** Scan x86-64 ISR prologue `(0 lbl) (18 5) (1 5 4) (20 0) [(12 4 N)] [(3 5 off reg)...]`; return `(list max-depth saved-m rest)`. */
// local
function xaFsX64IsrPro(xs: unknown, depth: unknown, savedM: unknown, phase: unknown): unknown {
  if ((xs === null)) {
    return [depth, savedM, null];
  } else {
    const ins = head(xs);
    const op = head(ins);
    if (((phase === 0n) && (op === 0n))) {
      return xaFsX64IsrPro(tail(xs), depth, savedM, 0n);
    } else if (((phase === 0n) && al_equal(ins, [18n, 5n]))) {
      return xaFsX64IsrPro(tail(xs), depth, savedM, 1n);
    } else if (((phase === 1n) && al_equal(ins, [1n, 5n, 4n]))) {
      return xaFsX64IsrPro(tail(xs), 0n, savedM, 2n);
    } else if (((phase === 2n) && (op === 20n))) {
      return xaFsX64IsrPro(tail(xs), al_wrap((depth + 8n)), savedM, 2n);
    } else if (((phase === 2n) && (op === 18n))) {
      return xaFsX64IsrPro(tail(xs), al_wrap((depth + 8n)), savedM, 2n);
    } else if (((phase === 2n) && (op === 12n) && (nth(1n, ins) === 4n))) {
      return xaFsX64IsrPro(tail(xs), al_wrap((depth + nth(2n, ins))), savedM, 2n);
    } else if (((phase === 2n) && (op === 3n) && (nth(1n, ins) === 5n) && (nth(2n, ins) < 0n))) {
      return xaFsX64IsrPro(tail(xs), depth, mapPut(savedM, nth(3n, ins), nth(2n, ins)), 2n);
    } else {
      return [depth, savedM, xs];
    }
  }
}

/** Check that every register bit set in `mask` (excluding rax/rsp/rbp) appears in `restored-m` with exact matching `saved-m` slot. */
// local
function xaFsX64IsrMaskOk(mask: unknown, r: unknown, savedM: unknown, restoredM: unknown): unknown {
  if ((r >= 16n)) {
    return true;
  } else if (((!(r === 0n)) &&
    (!(r === 4n)) &&
    (!(r === 5n)) &&
    (!((mask & al_wrap((1n << (r & 63n)))) === 0n)))) {
    if ((savedM.has(r) &&
      restoredM.has(r) &&
      al_equal((savedM.get(r) ?? null), (restoredM.get(r) ?? null)))) {
      return xaFsX64IsrMaskOk(mask, al_wrap((r + 1n)), savedM, restoredM);
    } else {
      return null;
    }
  } else {
    return xaFsX64IsrMaskOk(mask, al_wrap((r + 1n)), savedM, restoredM);
  }
}

/** Walk backward from a `(21)` `ret` collecting contiguous epilogue restores `(19 5)`, `(1 4 5)`, `(2 r 5 off)`. */
// local
function xaFsX64IsrEpiRestores(revPrev: unknown, seenPop: unknown, seenMov: unknown, rm: unknown): unknown {
  if ((revPrev === null)) {
    if ((al_truthy(seenPop) && al_truthy(seenMov))) {
      return rm;
    } else {
      return null;
    }
  } else {
    const ins = head(revPrev);
    if (((!al_truthy(seenPop)) && al_equal(ins, [19n, 5n]))) {
      return xaFsX64IsrEpiRestores(tail(revPrev), true, null, rm);
    } else if ((al_truthy(seenPop) && (!al_truthy(seenMov)) && al_equal(ins, [1n, 4n, 5n]))) {
      return xaFsX64IsrEpiRestores(tail(revPrev), true, true, rm);
    } else if ((al_truthy(seenPop) &&
      al_truthy(seenMov) &&
      (head(ins) === 2n) &&
      (nth(2n, ins) === 5n) &&
      (nth(3n, ins) < 0n))) {
      return xaFsX64IsrEpiRestores(tail(revPrev), true, true, mapPut(rm, nth(1n, ins), nth(3n, ins)));
    } else {
      if ((al_truthy(seenPop) && al_truthy(seenMov))) {
        return rm;
      } else {
        return null;
      }
    }
  }
}

/** Build set of saved byte offsets from `saved-m` (`reg -> off`) for ISR body save-slot write protection. */
// local
function xaFsSavedOffSet(ks: unknown, savedM: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    return xaFsSavedOffSet(tail(ks), savedM, mapPut(acc, (savedM.get(head(ks)) ?? null), true));
  }
}

/** True when x86-64 instruction `ins` writes memory through `rbp` (reg 5) at offset `off` in `soff-m` (or indexed `rbp`). */
// local
function xaFsX64ClobbersSlotP(ins: unknown, soffM: unknown): unknown {
  const op = head(ins);
  switch (op) {
    case 3n:
    case 39n:
    case 72n:
    case 73n:
    case 74n:
    case 136n:
    case 142n:
    case 144n:
    {
      return (al_bool((nth(1n, ins) === 5n)) && al_bool(soffM.has(nth(2n, ins))));
    }
    case 41n:
    case 43n:
    case 45n:
    case 188n:
    case 190n:
    case 248n:
    {
      return al_bool((nth(1n, ins) === 5n));
    }
    default:
    {
      return null;
    }
  }
}

/** Audit one x86-64 leaf's MIR against positive opcode allowlist, call/jump targets, red-zone, trap ABI, and ISR discipline. */
// local
function xaFsAuditX64FnLoop(xs: unknown, fnNm: unknown, locM: unknown, callM: unknown, isrP: unknown, allowPriv: unknown, allowFp: unknown, extTrapP: unknown, framed: unknown, depth: unknown, maxDepth: unknown, spOff: unknown, fpOff: unknown, proSp: unknown, prevTerm: unknown, clob: unknown, revPrev: unknown, soffM: unknown, bodyXs: unknown): unknown {
  if ((xs === null)) {
    return cons(clob, revPrev);
  } else {
    const ins = head(xs);
    const op = head(ins);
    const r1 = tail(xs);
    const inBody = (al_bool((!al_truthy(isrP))) || (al_bool((bodyXs === null)) || al_eq(xs, bodyXs)));
    const nextBody = ((al_truthy(isrP) && pairp(bodyXs) && al_eq(xs, bodyXs)) ? null : bodyXs);
    const curSp = (((op === 0n) && al_truthy(prevTerm)) ? proSp : spOff);
    const _opOk = (al_truthy(xaFsX64OpBaseP(op)) ? (
      ((op === 186n) && (!(numberp(nth(1n, ins)) && (nth(1n, ins) >= 0n) && (nth(1n, ins) <= 2n))))
        ? (() => { throw new Error(("freestanding MIR audit: invalid x86-64 fence kind in " + fnNm)); })()
        : true
    ) : ((op === 69n) ? (
      (al_truthy(allowFp) && (!al_truthy(isrP)))
        ? true
        : (() => { throw new Error(("freestanding MIR audit: popcnt forbidden in " + fnNm)); })()
    ) : (al_truthy(xaFsX64OpPrivP(op)) ? (
      al_truthy(allowPriv)
        ? true
        : (() => { throw new Error(("freestanding MIR audit: privileged x86-64 op " + (al_str(op) + (" requires --allow-priv-isa in " + fnNm)))); })()
    ) : (() => { throw new Error(("freestanding MIR audit: disallowed x86-64 opcode " + (al_str(op) + (" in " + fnNm)))); })())));
    const _tgtOk = (((op === 5n) || (op === 6n)) ? (() => {
      const t0 = nth(2n, ins);
      if ((locM.has(t0) || ((!al_truthy(extTrapP)) && al_equal(t0, "rt_prim_oob")))) {
        return true;
      } else {
        throw new Error(("freestanding MIR audit: disallowed x86-64 jcc target " + (al_str(t0) + (" in " + fnNm))));
      }
    })() : (((op === 7n) || (op === 8n)) ? (() => {
      const t0 = nth(1n, ins);
      if ((locM.has(t0) ||
        ((!al_truthy(extTrapP)) && al_equal(t0, "rt_prim_oob")) ||
        ((op === 7n) &&
          (!al_truthy(isrP)) &&
          callM.has(t0) &&
          (!(al_equal(t0, "rt_prim_oob"))) &&
          (!(al_equal(t0, fnNm))) &&
          (curSp === 0n)))) {
        return true;
      } else {
        throw new Error(("freestanding MIR audit: disallowed x86-64 jmp target " + (al_str(t0) + (" in " + fnNm))));
      }
    })() : ((op === 9n) ? (() => {
      const t0 = nth(1n, ins);
      if ((!callM.has(t0))) {
        throw new Error(("freestanding MIR audit: disallowed x86-64 call target " + (al_str(t0) + (" in " + fnNm))));
      } else if ((al_truthy(extTrapP) && al_equal(t0, "rt_prim_oob"))) {
        if ((pairp(r1) && al_equal(head(r1), [75n]))) {
          return true;
        } else {
          throw new Error(("freestanding MIR audit: external call rt_prim_oob missing trailing (75) trap tail in " + fnNm));
        }
      } else {
        return true;
      }
    })() : true)));
    const isFpSet = (al_equal(ins, [1n, 5n, 4n]) && (pairp(revPrev) && al_equal(head(revPrev), [18n, 5n])));
    const framed1 = (al_truthy(framed) ? framed : isFpSet);
    const fpOff1 = (al_truthy(isFpSet) ? curSp : fpOff);
    const spOff1 = (((op === 18n) || (op === 20n)) ? al_wrap((curSp + 8n)) : ((op === 19n) ? al_wrap((curSp - 8n)) : (((op === 12n) && (nth(1n, ins) === 4n) && numberp(nth(2n, ins))) ? al_wrap((curSp + nth(2n, ins))) : (((op === 11n) && (nth(1n, ins) === 4n) && numberp(nth(2n, ins))) ? al_wrap((curSp - nth(2n, ins))) : ((al_equal(ins, [1n, 4n, 5n]) && (fpOff1 >= 0n)) ? fpOff1 : curSp)))));
    const proSp1 = (
      ((proSp === -1n) &&
        (!((op === 0n) ||
          (op === 18n) ||
          (op === 20n) ||
          al_equal(ins, [1n, 5n, 4n]) ||
          ((op === 12n) && (nth(1n, ins) === 4n)))))
        ? curSp
        : proSp
    );
    const term1 = (
      al_bool((op === 7n)) ||
      (al_bool((op === 8n)) || (al_bool((op === 21n)) || al_bool((op === 75n))))
    );
    const depth1 = (al_truthy(isFpSet) ? 0n : (((op === 18n) || (op === 20n)) ? al_wrap((depth + 8n)) : ((op === 19n) ? ((depth >= 8n) ? al_wrap((depth - 8n)) : 0n) : (((op === 12n) && (nth(1n, ins) === 4n) && numberp(nth(2n, ins))) ? al_wrap((depth + nth(2n, ins))) : (((op === 11n) && (nth(1n, ins) === 4n) && numberp(nth(2n, ins))) ? ((depth >= nth(2n, ins)) ? al_wrap((depth - nth(2n, ins))) : 0n) : (al_equal(ins, [1n, 4n, 5n]) ? 0n : depth))))));
    const md1 = ((depth1 > maxDepth) ? depth1 : maxDepth);
    const mbd = xaFsX64MemBd(ins);
    const _rz = (
      (mbd === null)
        ? true
        : (() => {
          const b = head(mbd);
          const d = tail(mbd);
          if (((b === 4n) && (d < 0n))) {
            throw new Error(("freestanding MIR audit: x86-64 red-zone [rsp" + (al_str(d) + ("] forbidden in " + fnNm))));
          } else if (((b === 5n) && (d < 0n) && ((!al_truthy(framed1)) || (d < al_wrap((0n - md1)))))) {
            throw new Error(("freestanding MIR audit: x86-64 out-of-frame [rbp" + (al_str(d) + ("] in " + fnNm))));
          } else {
            return true;
          }
        })()
    );
    const _isrw = (
      (al_truthy(isrP) && al_truthy(inBody) && al_truthy(xaFsX64ClobbersSlotP(ins, soffM)))
        ? (() => { throw new Error(("freestanding MIR audit: x86-64 ISR body overwrites saved GPR slot in " + fnNm)); })()
        : true
    );
    const clob1 = (clob | xaFsX64DefMask(ins));
    return xaFsAuditX64FnLoop(r1, fnNm, locM, callM, isrP, allowPriv, allowFp, extTrapP, framed1, depth1, md1, spOff1, fpOff1, proSp1, term1, clob1, cons(ins, revPrev), soffM, nextBody);
  }
}

/** Verify all `(21)` `ret` sites in an x86-64 ISR leaf restore every clobbered non-rax GPR. */
// local
function xaFsAuditX64IsrRets(xs: unknown, fnNm: unknown, clob: unknown, savedM: unknown, revPrev: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else {
    const ins = head(xs);
    if ((head(ins) === 21n)) {
      const rm = xaFsX64IsrEpiRestores(revPrev, null, null, new Map());
      if (((!(rm === null)) && al_truthy(xaFsX64IsrMaskOk(clob, 0n, savedM, rm)))) {
        return xaFsAuditX64IsrRets(tail(xs), fnNm, clob, savedM, cons(ins, revPrev));
      } else {
        throw new Error(("freestanding MIR audit: x86-64 ISR leaf fails to restore clobbered GPRs before ret in " + fnNm));
      }
    } else {
      return xaFsAuditX64IsrRets(tail(xs), fnNm, clob, savedM, cons(ins, revPrev));
    }
  }
}

/** Audit all x86-64 leaves in `irs` matching `leaves` metadata (enforcing exact length and entry-label pairing). */
// local
function xaFsAuditX64Mir(irs: unknown, leaves: unknown, callM: unknown, allowPriv: unknown, allowFp: unknown, extTrapP: unknown): unknown {
  if (((irs === null) && (leaves === null))) {
    return true;
  } else if (((irs === null) || (leaves === null))) {
    throw new Error("freestanding MIR audit: x86-64 compiled leaf count does not match source leaf metadata");
  } else {
    const ir = head(irs);
    const lf = head(leaves);
    const fnNm = nth(0n, lf);
    const isrP = nth(4n, lf);
    const _pair = (
      (pairp(ir) && (head(head(ir)) === 0n) && al_equal(nth(1n, head(ir)), fnNm))
        ? true
        : (() => { throw new Error(("freestanding MIR audit: x86-64 leaf entry label mismatch for " + fnNm)); })()
    );
    const locM = xaFsX64LocalLbls(ir, new Map());
    const pro = (al_truthy(isrP) ? xaFsX64IsrPro(ir, 0n, new Map(), 0n) : null);
    const savedM = (al_truthy(isrP) ? nth(1n, pro) : new Map());
    const soffM = (al_truthy(isrP) ? xaFsSavedOffSet(mapKeys(savedM), savedM, new Map()) : new Map());
    const bodyXs = (al_truthy(isrP) ? nth(2n, pro) : null);
    const ar = xaFsAuditX64FnLoop(ir, fnNm, locM, callM, isrP, allowPriv, allowFp, extTrapP, null, 0n, 0n, 0n, -1n, -1n, null, 0n, null, soffM, bodyXs);
    const _isr = ((!al_truthy(isrP)) ? true : xaFsAuditX64IsrRets(ir, fnNm, head(ar), savedM, null));
    return xaFsAuditX64Mir(tail(irs), tail(leaves), callM, allowPriv, allowFp, extTrapP);
  }
}

/** True when AArch64 opcode `op` is unconditionally permitted in freestanding GPR-only MIR. */
// local
function xaFsA64OpBaseP(op: unknown): unknown {
  switch (op) {
    case sym("lbl"):
    case sym("nop"):
    case sym("movz"):
    case sym("movk"):
    case sym("movn"):
    case sym("mov-rr"):
    case sym("add-r"):
    case sym("adds-r"):
    case sym("sub-r"):
    case sym("subs-r"):
    case sym("add-r-lsl"):
    case sym("add-r-lsr"):
    case sym("add-r-asr"):
    case sym("sub-r-lsl"):
    case sym("sub-r-lsr"):
    case sym("sub-r-asr"):
    case sym("and-r-lsl"):
    case sym("and-r-lsr"):
    case sym("and-r-asr"):
    case sym("orr-r-lsl"):
    case sym("orr-r-lsr"):
    case sym("orr-r-asr"):
    case sym("eor-r-lsl"):
    case sym("eor-r-lsr"):
    case sym("eor-r-asr"):
    case sym("add-ext"):
    case sym("sub-ext"):
    case sym("cmp-sp"):
    case sym("add-i"):
    case sym("add-i12"):
    case sym("sub-i"):
    case sym("sub-i12"):
    case sym("adds-i"):
    case sym("adds-i12"):
    case sym("subs-i"):
    case sym("subs-i12"):
    case sym("cmp-r"):
    case sym("cmp-r-lsl"):
    case sym("cmp-r-lsr"):
    case sym("cmp-r-asr"):
    case sym("cmp-i"):
    case sym("ccmp-i"):
    case sym("cmp-i12"):
    case sym("cmn-i"):
    case sym("cmn-i12"):
    case sym("cmp-r-asr63"):
    case sym("and-r"):
    case sym("bic-r"):
    case sym("orr-r"):
    case sym("eor-r"):
    case sym("orn-r"):
    case sym("mvn-r"):
    case sym("tst-r"):
    case sym("tst-r-lsl"):
    case sym("tst-r-lsr"):
    case sym("tst-r-asr"):
    case sym("neg-r"):
    case sym("and-bm"):
    case sym("orr-bm"):
    case sym("eor-bm"):
    case sym("tst-bm"):
    case sym("and-bm0"):
    case sym("orr-bm0"):
    case sym("eor-bm0"):
    case sym("tst-bm0"):
    case sym("mul"):
    case sym("madd"):
    case sym("msub"):
    case sym("smulh"):
    case sym("umulh"):
    case sym("sdiv"):
    case sym("udiv"):
    case sym("udiv32"):
    case sym("adcs"):
    case sym("adc"):
    case sym("lslv"):
    case sym("lsrv"):
    case sym("asrv"):
    case sym("rorv"):
    case sym("rorv32"):
    case sym("ror-i32"):
    case sym("ror-i64"):
    case sym("ubfm"):
    case sym("sbfm"):
    case sym("clz"):
    case sym("rbit"):
    case sym("rev"):
    case sym("rev32"):
    case sym("csel"):
    case sym("csinc"):
    case sym("csinv"):
    case sym("csneg"):
    case sym("cset"):
    case sym("ldur-x"):
    case sym("stur-x"):
    case sym("ldur-w"):
    case sym("stur-w"):
    case sym("ldursw-x"):
    case sym("ldur-h"):
    case sym("stur-h"):
    case sym("ldursh-x"):
    case sym("ldur-b"):
    case sym("stur-b"):
    case sym("ldursb-x"):
    case sym("ldr-x"):
    case sym("str-x"):
    case sym("ldr-w"):
    case sym("str-w"):
    case sym("ldrsw-x"):
    case sym("ldr-h"):
    case sym("str-h"):
    case sym("ldrsh-x"):
    case sym("ldr-b"):
    case sym("str-b"):
    case sym("ldrsb-x"):
    case sym("ldr-rx"):
    case sym("str-rx"):
    case sym("ldr-rw"):
    case sym("str-rw"):
    case sym("ldrsw-rx"):
    case sym("ldr-rh"):
    case sym("str-rh"):
    case sym("ldrsh-rx"):
    case sym("ldr-rb"):
    case sym("str-rb"):
    case sym("ldrsb-rx"):
    case sym("stp-pre"):
    case sym("ldp-post"):
    case sym("stp-off"):
    case sym("ldp-off"):
    case sym("ldar-x"):
    case sym("stlr-x"):
    case sym("ldaxr-x"):
    case sym("stlxr-x"):
    case sym("ldar-w"):
    case sym("stlr-w"):
    case sym("ldaxr-w"):
    case sym("stlxr-w"):
    case sym("ldar-h"):
    case sym("stlr-h"):
    case sym("ldaxr-h"):
    case sym("stlxr-h"):
    case sym("ldar-b"):
    case sym("stlr-b"):
    case sym("ldaxr-b"):
    case sym("stlxr-b"):
    case sym("clrex"):
    case sym("casal-x"):
    case sym("casal-w"):
    case sym("casal-h"):
    case sym("casal-b"):
    case sym("ldaddal-x"):
    case sym("ldaddal-w"):
    case sym("ldaddal-h"):
    case sym("ldaddal-b"):
    case sym("swpal-x"):
    case sym("swpal-w"):
    case sym("swpal-h"):
    case sym("swpal-b"):
    case sym("ldsetal-x"):
    case sym("ldsetal-w"):
    case sym("ldclral-x"):
    case sym("ldclral-w"):
    case sym("dmb-oshld"):
    case sym("dmb-osh"):
    case sym("dmb-ishld"):
    case sym("dmb-ish"):
    case sym("dsb-sy"):
    case sym("brk"):
    case sym("b"):
    case sym("b-far"):
    case sym("bl"):
    case sym("bcond"):
    case sym("bcond-far"):
    case sym("cbz"):
    case sym("cbz-far"):
    case sym("cbnz"):
    case sym("cbnz-far"):
    case sym("tbz"):
    case sym("tbz-far"):
    case sym("tbnz"):
    case sym("tbnz-far"):
    case sym("ret"):
    {
      return true;
    }
    default:
    {
      return null;
    }
  }
}

/** True when `enc15` is one of the 21 readable (`ro`/`rw`) `xa-air-a64-sysreg-info` encodings. */
// local
function xaFsA64SysregReadOkP(enc: unknown): unknown {
  return (
    numberp(enc)
      ? (() => {
        switch (enc) {
          case 24322n:
          case 24320n:
          case 24345n:
          case 24346n:
          case 24344n:
          case 16389n:
          case 16432n:
          case 22816n:
          case 22817n:
          case 16944n:
          case 17984n:
          case 17986n:
          case 17987n:
          case 18011n:
          case 18016n:
          case 18018n:
          case 18019n:
          case 18020n:
          case 18021n:
          case 18022n:
          case 18023n:
          {
            return true;
          }
          default:
          {
            return null;
          }
        }
      })()
      : null
  );
}

/** True when `enc15` is one of the 16 writable (`wo`/`rw`) `xa-air-a64-sysreg-info` encodings. */
// local
function xaFsA64SysregWriteOkP(enc: unknown): unknown {
  return (
    numberp(enc)
      ? (() => {
        switch (enc) {
          case 24345n:
          case 24346n:
          case 24344n:
          case 16944n:
          case 17985n:
          case 17987n:
          case 18009n:
          case 18013n:
          case 18014n:
          case 18015n:
          case 18017n:
          case 18019n:
          case 18020n:
          case 18021n:
          case 18022n:
          case 18023n:
          {
            return true;
          }
          default:
          {
            return null;
          }
        }
      })()
      : null
  );
}

/** True when AArch64 opcode `op` is in the opt-in `--allow-fp-simd` popcnt sequence. */
// local
function xaFsA64OpFpP(op: unknown): unknown {
  switch (op) {
    case sym("fmov-dx"):
    case sym("cnt-8b"):
    case sym("addv-8b"):
    case sym("fmov-xd"):
    {
      return true;
    }
    default:
    {
      return null;
    }
  }
}

/** True when AArch64 instruction `ins` is in the opt-in `--allow-priv-isa` lowering matrix (enforcing sysreg direction). */
// local
function xaFsA64PrivOkP(ins: unknown): unknown {
  const op = head(ins);
  switch (op) {
    case sym("mrs-sysreg"):
    {
      return ((xaListLen(ins) === 3n) ? xaFsA64SysregReadOkP(nth(2n, ins)) : null);
    }
    case sym("msr-sysreg"):
    {
      return ((xaListLen(ins) === 3n) ? xaFsA64SysregWriteOkP(nth(2n, ins)) : null);
    }
    case sym("hvc"):
    case sym("smc"):
    {
      return (al_bool((xaListLen(ins) === 2n)) && al_equal(nth(1n, ins), 0n));
    }
    case sym("wfi"):
    case sym("dc-cvac"):
    case sym("dc-civac"):
    case sym("dc-ivac"):
    case sym("ic-ivau"):
    case sym("dsb-ish"):
    case sym("dsb-ishst"):
    case sym("isb"):
    {
      return true;
    }
    default:
    {
      return null;
    }
  }
}

/** Collect local label definitions `(lbl L)` inside one AArch64 leaf IR list. */
// local
function xaFsA64LocalLbls(xs: unknown, m: unknown): unknown {
  if ((xs === null)) {
    return m;
  } else {
    const ins = head(xs);
    return xaFsA64LocalLbls(tail(xs), ((pairp(ins) && al_eq(head(ins), sym("lbl"))) ? mapPut(m, nth(1n, ins), true) : m));
  }
}

/** Return list of GPR register numbers touched by AArch64 instruction `ins` (excluding immediates/labels/FP regs). */
// local
function xaFsA64GprOps(ins: unknown): unknown {
  const op = head(ins);
  switch (op) {
    case sym("lbl"):
    case sym("nop"):
    case sym("ret"):
    case sym("b"):
    case sym("b-far"):
    case sym("bl"):
    case sym("bcond"):
    case sym("bcond-far"):
    case sym("dmb-oshld"):
    case sym("dmb-osh"):
    case sym("dmb-ishld"):
    case sym("dmb-ish"):
    case sym("dsb-sy"):
    case sym("dsb-ish"):
    case sym("dsb-ishst"):
    case sym("isb"):
    case sym("wfi"):
    case sym("clrex"):
    case sym("brk"):
    case sym("hvc"):
    case sym("smc"):
    case sym("cnt-8b"):
    case sym("addv-8b"):
    {
      return null;
    }
    case sym("cbz"):
    case sym("cbz-far"):
    case sym("cbnz"):
    case sym("cbnz-far"):
    case sym("tbz"):
    case sym("tbz-far"):
    case sym("tbnz"):
    case sym("tbnz-far"):
    case sym("cset"):
    case sym("movz"):
    case sym("movk"):
    case sym("movn"):
    case sym("dc-cvac"):
    case sym("dc-civac"):
    case sym("dc-ivac"):
    case sym("ic-ivau"):
    case sym("mrs-sysreg"):
    case sym("msr-sysreg"):
    case sym("fmov-xd"):
    {
      return [nth(1n, ins)];
    }
    case sym("fmov-dx"):
    {
      return [nth(2n, ins)];
    }
    case sym("mov-rr"):
    case sym("neg-r"):
    case sym("mvn-r"):
    case sym("clz"):
    case sym("rbit"):
    case sym("rev"):
    case sym("rev32"):
    case sym("cmp-i"):
    case sym("cmp-i12"):
    case sym("cmn-i"):
    case sym("cmn-i12"):
    case sym("ccmp-i"):
    case sym("tst-bm"):
    case sym("tst-bm0"):
    case sym("add-i"):
    case sym("add-i12"):
    case sym("sub-i"):
    case sym("sub-i12"):
    case sym("adds-i"):
    case sym("adds-i12"):
    case sym("subs-i"):
    case sym("subs-i12"):
    case sym("and-bm"):
    case sym("orr-bm"):
    case sym("eor-bm"):
    case sym("and-bm0"):
    case sym("orr-bm0"):
    case sym("eor-bm0"):
    case sym("ubfm"):
    case sym("sbfm"):
    case sym("ror-i32"):
    case sym("ror-i64"):
    case sym("ldur-x"):
    case sym("stur-x"):
    case sym("ldur-w"):
    case sym("stur-w"):
    case sym("ldursw-x"):
    case sym("ldur-h"):
    case sym("stur-h"):
    case sym("ldursh-x"):
    case sym("ldur-b"):
    case sym("stur-b"):
    case sym("ldursb-x"):
    case sym("ldr-x"):
    case sym("str-x"):
    case sym("ldr-w"):
    case sym("str-w"):
    case sym("ldrsw-x"):
    case sym("ldr-h"):
    case sym("str-h"):
    case sym("ldrsh-x"):
    case sym("ldr-b"):
    case sym("str-b"):
    case sym("ldrsb-x"):
    case sym("ldar-x"):
    case sym("stlr-x"):
    case sym("ldaxr-x"):
    case sym("ldar-w"):
    case sym("stlr-w"):
    case sym("ldaxr-w"):
    case sym("ldar-h"):
    case sym("stlr-h"):
    case sym("ldaxr-h"):
    case sym("ldar-b"):
    case sym("stlr-b"):
    case sym("ldaxr-b"):
    case sym("cmp-r"):
    case sym("cmp-sp"):
    case sym("cmp-r-asr63"):
    case sym("cmp-r-lsl"):
    case sym("cmp-r-lsr"):
    case sym("cmp-r-asr"):
    case sym("tst-r"):
    case sym("tst-r-lsl"):
    case sym("tst-r-lsr"):
    case sym("tst-r-asr"):
    {
      return [nth(1n, ins), nth(2n, ins)];
    }
    case sym("add-r"):
    case sym("adds-r"):
    case sym("sub-r"):
    case sym("subs-r"):
    case sym("add-r-lsl"):
    case sym("add-r-lsr"):
    case sym("add-r-asr"):
    case sym("sub-r-lsl"):
    case sym("sub-r-lsr"):
    case sym("sub-r-asr"):
    case sym("and-r-lsl"):
    case sym("and-r-lsr"):
    case sym("and-r-asr"):
    case sym("orr-r-lsl"):
    case sym("orr-r-lsr"):
    case sym("orr-r-asr"):
    case sym("eor-r-lsl"):
    case sym("eor-r-lsr"):
    case sym("eor-r-asr"):
    case sym("add-ext"):
    case sym("sub-ext"):
    case sym("and-r"):
    case sym("bic-r"):
    case sym("orr-r"):
    case sym("eor-r"):
    case sym("orn-r"):
    case sym("mul"):
    case sym("smulh"):
    case sym("umulh"):
    case sym("sdiv"):
    case sym("udiv"):
    case sym("udiv32"):
    case sym("adcs"):
    case sym("adc"):
    case sym("lslv"):
    case sym("lsrv"):
    case sym("asrv"):
    case sym("rorv"):
    case sym("rorv32"):
    case sym("csel"):
    case sym("csinc"):
    case sym("csinv"):
    case sym("csneg"):
    case sym("ldr-rx"):
    case sym("str-rx"):
    case sym("ldr-rw"):
    case sym("str-rw"):
    case sym("ldrsw-rx"):
    case sym("ldr-rh"):
    case sym("str-rh"):
    case sym("ldrsh-rx"):
    case sym("ldr-rb"):
    case sym("str-rb"):
    case sym("ldrsb-rx"):
    case sym("stp-pre"):
    case sym("ldp-post"):
    case sym("stp-off"):
    case sym("ldp-off"):
    case sym("stlxr-x"):
    case sym("stlxr-w"):
    case sym("stlxr-h"):
    case sym("stlxr-b"):
    case sym("casal-x"):
    case sym("casal-w"):
    case sym("casal-h"):
    case sym("casal-b"):
    case sym("ldaddal-x"):
    case sym("ldaddal-w"):
    case sym("ldaddal-h"):
    case sym("ldaddal-b"):
    case sym("swpal-x"):
    case sym("swpal-w"):
    case sym("swpal-h"):
    case sym("swpal-b"):
    case sym("ldsetal-x"):
    case sym("ldsetal-w"):
    case sym("ldclral-x"):
    case sym("ldclral-w"):
    {
      return [nth(1n, ins), nth(2n, ins), nth(3n, ins)];
    }
    case sym("madd"):
    case sym("msub"):
    {
      return [nth(1n, ins), nth(2n, ins), nth(3n, ins), nth(4n, ins)];
    }
    default:
    {
      return null;
    }
  }
}

/** Return list of destination GPRs written by AArch64 instruction `ins` (excluding stores/compares/branches). */
// local
function xaFsA64DefGprs(ins: unknown): unknown {
  const op = head(ins);
  switch (op) {
    case sym("lbl"):
    case sym("nop"):
    case sym("ret"):
    case sym("b"):
    case sym("b-far"):
    case sym("bl"):
    case sym("bcond"):
    case sym("bcond-far"):
    case sym("cbz"):
    case sym("cbz-far"):
    case sym("cbnz"):
    case sym("cbnz-far"):
    case sym("tbz"):
    case sym("tbz-far"):
    case sym("tbnz"):
    case sym("tbnz-far"):
    case sym("cmp-r"):
    case sym("cmp-sp"):
    case sym("cmp-r-asr63"):
    case sym("cmp-r-lsl"):
    case sym("cmp-r-lsr"):
    case sym("cmp-r-asr"):
    case sym("cmp-i"):
    case sym("ccmp-i"):
    case sym("cmp-i12"):
    case sym("cmn-i"):
    case sym("cmn-i12"):
    case sym("tst-r"):
    case sym("tst-r-lsl"):
    case sym("tst-r-lsr"):
    case sym("tst-r-asr"):
    case sym("tst-bm"):
    case sym("tst-bm0"):
    case sym("stur-x"):
    case sym("stur-w"):
    case sym("stur-h"):
    case sym("stur-b"):
    case sym("str-x"):
    case sym("str-w"):
    case sym("str-h"):
    case sym("str-b"):
    case sym("str-rx"):
    case sym("str-rw"):
    case sym("str-rh"):
    case sym("str-rb"):
    case sym("stp-pre"):
    case sym("stp-off"):
    case sym("stlr-x"):
    case sym("stlr-w"):
    case sym("stlr-h"):
    case sym("stlr-b"):
    case sym("dmb-oshld"):
    case sym("dmb-osh"):
    case sym("dmb-ishld"):
    case sym("dmb-ish"):
    case sym("dsb-sy"):
    case sym("dsb-ish"):
    case sym("dsb-ishst"):
    case sym("isb"):
    case sym("wfi"):
    case sym("clrex"):
    case sym("brk"):
    case sym("msr-sysreg"):
    case sym("dc-cvac"):
    case sym("dc-civac"):
    case sym("dc-ivac"):
    case sym("ic-ivau"):
    case sym("fmov-dx"):
    case sym("cnt-8b"):
    case sym("addv-8b"):
    {
      return null;
    }
    case sym("hvc"):
    case sym("smc"):
    {
      return [0n, 1n, 2n, 3n];
    }
    case sym("ldp-post"):
    case sym("ldp-off"):
    {
      return [nth(1n, ins), nth(2n, ins)];
    }
    case sym("casal-x"):
    case sym("casal-w"):
    case sym("casal-h"):
    case sym("casal-b"):
    {
      return [nth(1n, ins)];
    }
    case sym("ldaddal-x"):
    case sym("ldaddal-w"):
    case sym("ldaddal-h"):
    case sym("ldaddal-b"):
    case sym("swpal-x"):
    case sym("swpal-w"):
    case sym("swpal-h"):
    case sym("swpal-b"):
    case sym("ldsetal-x"):
    case sym("ldsetal-w"):
    case sym("ldclral-x"):
    case sym("ldclral-w"):
    {
      return [nth(2n, ins)];
    }
    default:
    {
      return [nth(1n, ins)];
    }
  }
}

/** True when any integer in `rs` equals `target-r`. */
// local
function xaFsIntInP(rs: unknown, targetR: unknown): unknown {
  if ((rs === null)) {
    return null;
  } else if (al_equal(head(rs), targetR)) {
    return true;
  } else {
    return xaFsIntInP(tail(rs), targetR);
  }
}

/** Add register numbers `rs` (0..30) into 31-bit bitmask `acc`. */
// local
function xaFsAddRegBits(rs: unknown, acc: unknown): unknown {
  if ((rs === null)) {
    return acc;
  } else {
    const r = head(rs);
    return xaFsAddRegBits(tail(rs), ((numberp(r) && (r >= 0n) && (r < 31n)) ? (acc | al_wrap((1n << (r & 63n)))) : acc));
  }
}

/** Scan AArch64 ISR prologue saves (`stp-off r1 r2 29 k`, `stur-x r 29 off`) into `(cons saved-m body-xs)`. */
// local
function xaFsA64IsrPro(xs: unknown, savedM: unknown, phase: unknown): unknown {
  if ((xs === null)) {
    return cons(savedM, null);
  } else {
    const ins = head(xs);
    const op = head(ins);
    if (((phase === 0n) && al_eq(op, sym("lbl")))) {
      return xaFsA64IsrPro(tail(xs), savedM, 0n);
    } else if (((phase === 0n) &&
      al_eq(op, sym("stp-pre")) &&
      (nth(1n, ins) === 29n) &&
      (nth(2n, ins) === 30n) &&
      (nth(3n, ins) === 31n))) {
      return xaFsA64IsrPro(tail(xs), savedM, 1n);
    } else if (((phase === 1n) && al_equal(ins, [sym("mov-rr"), 29n, 31n]))) {
      return xaFsA64IsrPro(tail(xs), savedM, 2n);
    } else if (((phase === 2n) && al_eq(op, sym("sub-i")) && (nth(1n, ins) === 31n) && (nth(2n, ins) === 31n))) {
      return xaFsA64IsrPro(tail(xs), savedM, 2n);
    } else if (((phase === 2n) && al_eq(op, sym("stp-off")) && (nth(3n, ins) === 29n))) {
      const r1 = nth(1n, ins);
      const r2 = nth(2n, ins);
      const boff = al_wrap((nth(4n, ins) * 8n));
      const m1 = ((r1 < 31n) ? mapPut(savedM, r1, boff) : savedM);
      const m2 = ((r2 < 31n) ? mapPut(m1, r2, al_wrap((boff + 8n))) : m1);
      return xaFsA64IsrPro(tail(xs), m2, 2n);
    } else if (((phase === 2n) && al_eq(op, sym("stur-x")) && (nth(2n, ins) === 29n))) {
      return xaFsA64IsrPro(tail(xs), mapPut(savedM, nth(1n, ins), nth(3n, ins)), 2n);
    } else {
      return cons(savedM, xs);
    }
  }
}

/** Walk backward from an AArch64 `(ret)` collecting epilogue restores (`ldp-post`, `mov-rr 31 29`, `ldp-off`, `ldur-x`). */
// local
function xaFsA64IsrEpiRestores(revPrev: unknown, seenLdp: unknown, seenMov: unknown, rm: unknown): unknown {
  if ((revPrev === null)) {
    if ((al_truthy(seenLdp) && al_truthy(seenMov))) {
      return rm;
    } else {
      return null;
    }
  } else {
    const ins = head(revPrev);
    const op = head(ins);
    if (((!al_truthy(seenLdp)) &&
      al_eq(op, sym("ldp-post")) &&
      (nth(1n, ins) === 29n) &&
      (nth(2n, ins) === 30n) &&
      (nth(3n, ins) === 31n))) {
      return xaFsA64IsrEpiRestores(tail(revPrev), true, null, rm);
    } else if ((al_truthy(seenLdp) && (!al_truthy(seenMov)) && al_equal(ins, [sym("mov-rr"), 31n, 29n]))) {
      return xaFsA64IsrEpiRestores(tail(revPrev), true, true, rm);
    } else if ((al_truthy(seenLdp) &&
      al_truthy(seenMov) &&
      al_eq(op, sym("ldp-off")) &&
      (nth(3n, ins) === 29n))) {
      const r1 = nth(1n, ins);
      const r2 = nth(2n, ins);
      const boff = al_wrap((nth(4n, ins) * 8n));
      const m1 = ((r1 < 31n) ? mapPut(rm, r1, boff) : rm);
      const m2 = ((r2 < 31n) ? mapPut(m1, r2, al_wrap((boff + 8n))) : m1);
      return xaFsA64IsrEpiRestores(tail(revPrev), true, true, m2);
    } else if ((al_truthy(seenLdp) && al_truthy(seenMov) && al_eq(op, sym("ldur-x")) && (nth(2n, ins) === 29n))) {
      return xaFsA64IsrEpiRestores(tail(revPrev), true, true, mapPut(rm, nth(1n, ins), nth(3n, ins)));
    } else {
      if ((al_truthy(seenLdp) && al_truthy(seenMov))) {
        return rm;
      } else {
        return null;
      }
    }
  }
}

/** Verify every bit in `mask` (excluding x0, x29, x30) is saved and restored at identical byte offset. */
// local
function xaFsA64IsrMaskOk(mask: unknown, r: unknown, savedM: unknown, restoredM: unknown): unknown {
  if ((r >= 29n)) {
    return true;
  } else if (((!(r === 0n)) && (!((mask & al_wrap((1n << (r & 63n)))) === 0n)))) {
    if ((savedM.has(r) &&
      restoredM.has(r) &&
      al_equal((savedM.get(r) ?? null), (restoredM.get(r) ?? null)))) {
      return xaFsA64IsrMaskOk(mask, al_wrap((r + 1n)), savedM, restoredM);
    } else {
      return null;
    }
  } else {
    return xaFsA64IsrMaskOk(mask, al_wrap((r + 1n)), savedM, restoredM);
  }
}

/** Audit all `(ret)` sites of one AArch64 ISR leaf against its prologue `saved-m` and body `clob` mask. */
// local
function xaFsAuditA64IsrRets(xs: unknown, fnNm: unknown, clob: unknown, savedM: unknown, revPrev: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else {
    const ins = head(xs);
    if (al_eq(head(ins), sym("ret"))) {
      const rm = xaFsA64IsrEpiRestores(revPrev, null, null, new Map());
      if (((!(rm === null)) && al_truthy(xaFsA64IsrMaskOk(clob, 0n, savedM, rm)))) {
        return xaFsAuditA64IsrRets(tail(xs), fnNm, clob, savedM, cons(ins, revPrev));
      } else {
        throw new Error(("freestanding MIR audit: AArch64 ISR leaf fails to restore clobbered GPRs before ret in " + fnNm));
      }
    } else {
      return xaFsAuditA64IsrRets(tail(xs), fnNm, clob, savedM, cons(ins, revPrev));
    }
  }
}

/** True when AArch64 instruction `ins` writes memory through `x29` at a byte offset in ISR `soff-m` (or indexed `x29`). */
// local
function xaFsA64ClobbersSlotP(ins: unknown, soffM: unknown): unknown {
  const op = head(ins);
  switch (op) {
    case sym("stur-x"):
    case sym("stur-w"):
    case sym("stur-h"):
    case sym("stur-b"):
    {
      return (al_bool((nth(2n, ins) === 29n)) && al_bool(soffM.has(nth(3n, ins))));
    }
    case sym("str-x"):
    case sym("str-w"):
    case sym("str-h"):
    case sym("str-b"):
    {
      return (al_bool((nth(2n, ins) === 29n)) && al_bool(soffM.has(al_wrap((nth(3n, ins) * 8n)))));
    }
    case sym("stp-off"):
    {
      return (
        (nth(3n, ins) === 29n)
          ? (() => {
            const boff = al_wrap((nth(4n, ins) * 8n));
            return (al_bool(soffM.has(boff)) || al_bool(soffM.has(al_wrap((boff + 8n)))));
          })()
          : null
      );
    }
    case sym("str-rx"):
    case sym("str-rw"):
    case sym("str-rh"):
    case sym("str-rb"):
    {
      return al_bool((nth(2n, ins) === 29n));
    }
    default:
    {
      return null;
    }
  }
}

/** Check AArch64 `sp` (31) and `x29` (29) frame/red-zone bounds for one memory instruction `ins`. */
// local
function xaFsA64CheckRz(ins: unknown, framed: unknown, depth: unknown, fnNm: unknown): unknown {
  const op = head(ins);
  if (al_truthy((() => {
    switch (op) {
      case sym("ldur-x"):
      case sym("stur-x"):
      case sym("ldur-w"):
      case sym("stur-w"):
      case sym("ldursw-x"):
      case sym("ldur-h"):
      case sym("stur-h"):
      case sym("ldursh-x"):
      case sym("ldur-b"):
      case sym("stur-b"):
      case sym("ldursb-x"):
      {
        return true;
      }
      default:
      {
        return null;
      }
    }
  })())) {
    const b = nth(2n, ins);
    const off = nth(3n, ins);
    if (((b === 31n) && (off < 0n))) {
      throw new Error(("freestanding MIR audit: AArch64 red-zone access below sp in " + fnNm));
    } else if (((b === 29n) && ((!al_truthy(framed)) || (off < al_wrap((0n - depth)))))) {
      throw new Error(("freestanding MIR audit: AArch64 out-of-frame x29 access in " + fnNm));
    } else {
      return true;
    }
  } else if (al_truthy((() => {
    switch (op) {
      case sym("stp-off"):
      case sym("ldp-off"):
      {
        return true;
      }
      default:
      {
        return null;
      }
    }
  })())) {
    const b = nth(3n, ins);
    const boff = al_wrap((nth(4n, ins) * 8n));
    if (((b === 31n) && (boff < 0n))) {
      throw new Error(("freestanding MIR audit: AArch64 negative stp-off/ldp-off on sp in " + fnNm));
    } else if (((b === 29n) && ((!al_truthy(framed)) || (boff < al_wrap((0n - depth)))))) {
      throw new Error(("freestanding MIR audit: AArch64 out-of-frame x29 stp-off/ldp-off in " + fnNm));
    } else {
      return true;
    }
  } else if ((al_truthy((() => {
      switch (op) {
        case sym("ldr-rx"):
        case sym("str-rx"):
        case sym("ldr-rw"):
        case sym("str-rw"):
        case sym("ldrsw-rx"):
        case sym("ldr-rh"):
        case sym("str-rh"):
        case sym("ldrsh-rx"):
        case sym("ldr-rb"):
        case sym("str-rb"):
        case sym("ldrsb-rx"):
        {
          return true;
        }
        default:
        {
          return null;
        }
      }
    })()) &&
    ((nth(2n, ins) === 31n) || (nth(2n, ins) === 29n)))) {
    throw new Error(("freestanding MIR audit: AArch64 indexed access on sp/x29 forbidden in " + fnNm));
  } else {
    return true;
  }
}

/** Audit one AArch64 leaf's MIR against positive opcode allowlist, x28/x18 bans, sp/x29 red-zone, ISR slots, trap ABI, and targets. */
// local
function xaFsAuditA64FnLoop(xs: unknown, fnNm: unknown, locM: unknown, callM: unknown, isrP: unknown, allowPriv: unknown, allowFp: unknown, extTrapP: unknown, framed: unknown, depth: unknown, maxDepth: unknown, clob: unknown, soffM: unknown, bodyXs: unknown): unknown {
  if ((xs === null)) {
    return clob;
  } else {
    const ins = head(xs);
    const op = head(ins);
    const r1 = tail(xs);
    const inBody = (al_bool((!al_truthy(isrP))) || (al_bool((bodyXs === null)) || al_eq(xs, bodyXs)));
    const nextBody = ((al_truthy(isrP) && pairp(bodyXs) && al_eq(xs, bodyXs)) ? null : bodyXs);
    const _opOk = (al_truthy(xaFsA64OpBaseP(op)) ? true : (al_truthy(xaFsA64OpFpP(op)) ? (
      (al_truthy(allowFp) && (!al_truthy(isrP)))
        ? true
        : (() => { throw new Error(("freestanding MIR audit: AArch64 FP/SIMD op forbidden in " + fnNm)); })()
    ) : (al_truthy(xaFsA64PrivOkP(ins)) ? (
      al_truthy(allowPriv)
        ? true
        : (() => { throw new Error(("freestanding MIR audit: privileged AArch64 op " + (al_str(op) + (" requires --allow-priv-isa in " + fnNm)))); })()
    ) : (() => { throw new Error(("freestanding MIR audit: disallowed AArch64 opcode " + (al_str(op) + (" in " + fnNm)))); })())));
    const gops = xaFsA64GprOps(ins);
    const _x28 = (
      al_truthy(xaFsIntInP(gops, 28n))
        ? (() => { throw new Error(("freestanding MIR audit: TC register x28 forbidden in " + fnNm)); })()
        : true
    );
    const _x18 = (
      (al_truthy(isrP) && al_truthy(xaFsIntInP(gops, 18n)))
        ? (() => { throw new Error(("freestanding MIR audit: x18 forbidden in (attrs isr) leaf " + fnNm)); })()
        : true
    );
    const framed1 = (al_truthy(framed) ? framed : al_equal(ins, [sym("mov-rr"), 29n, 31n]));
    const depth1 = (al_equal(ins, [sym("mov-rr"), 29n, 31n]) ? 0n : (((al_eq(op, sym("sub-i")) || al_eq(op, sym("sub-i12"))) &&
      (nth(1n, ins) === 31n) &&
      (nth(2n, ins) === 31n)) ? al_wrap((depth + (al_eq(op, sym("sub-i12")) ? al_wrap((nth(3n, ins) << 12n)) : nth(3n, ins)))) : (((al_eq(op, sym("add-i")) || al_eq(op, sym("add-i12"))) &&
      (nth(1n, ins) === 31n) &&
      (nth(2n, ins) === 31n)) ? (() => {
      const d = (al_eq(op, sym("add-i12")) ? al_wrap((nth(3n, ins) << 12n)) : nth(3n, ins));
      if ((depth >= d)) {
        return al_wrap((depth - d));
      } else {
        return 0n;
      }
    })() : (al_equal(ins, [sym("mov-rr"), 31n, 29n]) ? 0n : depth))));
    const md1 = ((depth1 > maxDepth) ? depth1 : maxDepth);
    const _rz = xaFsA64CheckRz(ins, framed1, md1, fnNm);
    const _isrw = (
      (al_truthy(isrP) && al_truthy(inBody) && al_truthy(xaFsA64ClobbersSlotP(ins, soffM)))
        ? (() => { throw new Error(("freestanding MIR audit: AArch64 ISR body overwrites saved GPR slot in " + fnNm)); })()
        : true
    );
    const _tgt = (() => {
      switch (op) {
        case sym("b"):
        case sym("b-far"):
        {
          if ((locM.has(nth(1n, ins)) || ((!al_truthy(extTrapP)) && al_equal(nth(1n, ins), "rt_prim_oob")))) {
            return true;
          } else {
            throw new Error(("freestanding MIR audit: disallowed AArch64 branch target " + (al_str(nth(1n, ins)) + (" in " + fnNm))));
          }
        }
        case sym("bcond"):
        case sym("bcond-far"):
        case sym("cbz"):
        case sym("cbz-far"):
        case sym("cbnz"):
        case sym("cbnz-far"):
        {
          if ((locM.has(nth(2n, ins)) || ((!al_truthy(extTrapP)) && al_equal(nth(2n, ins), "rt_prim_oob")))) {
            return true;
          } else {
            throw new Error(("freestanding MIR audit: disallowed AArch64 cond-branch target " + (al_str(nth(2n, ins)) + (" in " + fnNm))));
          }
        }
        case sym("tbz"):
        case sym("tbz-far"):
        case sym("tbnz"):
        case sym("tbnz-far"):
        {
          if ((locM.has(nth(3n, ins)) || ((!al_truthy(extTrapP)) && al_equal(nth(3n, ins), "rt_prim_oob")))) {
            return true;
          } else {
            throw new Error(("freestanding MIR audit: disallowed AArch64 tbz/tbnz target " + (al_str(nth(3n, ins)) + (" in " + fnNm))));
          }
        }
        case sym("bl"):
        {
          const t0 = nth(1n, ins);
          if ((!callM.has(t0))) {
            throw new Error(("freestanding MIR audit: disallowed AArch64 bl target " + (al_str(t0) + (" in " + fnNm))));
          } else if ((al_truthy(extTrapP) && al_equal(t0, "rt_prim_oob"))) {
            if ((pairp(r1) && al_equal(head(r1), [sym("brk"), 0n]))) {
              return true;
            } else {
              throw new Error(("freestanding MIR audit: external bl rt_prim_oob missing trailing (brk 0) in " + fnNm));
            }
          } else {
            return true;
          }
        }
        default:
        {
          return true;
        }
      }
    })();
    const clob1 = xaFsAddRegBits(xaFsA64DefGprs(ins), clob);
    return xaFsAuditA64FnLoop(r1, fnNm, locM, callM, isrP, allowPriv, allowFp, extTrapP, framed1, depth1, md1, clob1, soffM, nextBody);
  }
}

/** Audit all AArch64 leaves in `irs` matching `leaves` metadata (enforcing exact length and entry-label pairing). */
// local
function xaFsAuditA64Mir(irs: unknown, leaves: unknown, callM: unknown, allowPriv: unknown, allowFp: unknown, extTrapP: unknown): unknown {
  if (((irs === null) && (leaves === null))) {
    return true;
  } else if (((irs === null) || (leaves === null))) {
    throw new Error("freestanding MIR audit: AArch64 compiled leaf count does not match source leaf metadata");
  } else {
    const ir = head(irs);
    const lf = head(leaves);
    const fnNm = nth(0n, lf);
    const isrP = nth(4n, lf);
    const _pair = (
      (pairp(ir) && al_eq(head(head(ir)), sym("lbl")) && al_equal(nth(1n, head(ir)), fnNm))
        ? true
        : (() => { throw new Error(("freestanding MIR audit: AArch64 leaf entry label mismatch for " + fnNm)); })()
    );
    const locM = xaFsA64LocalLbls(ir, new Map());
    const pro = (al_truthy(isrP) ? xaFsA64IsrPro(ir, new Map(), 0n) : null);
    const savedM = (al_truthy(isrP) ? head(pro) : new Map());
    const soffM = (al_truthy(isrP) ? xaFsSavedOffSet(mapKeys(savedM), savedM, new Map()) : new Map());
    const bodyXs = (al_truthy(isrP) ? tail(pro) : null);
    const clob = xaFsAuditA64FnLoop(ir, fnNm, locM, callM, isrP, allowPriv, allowFp, extTrapP, null, 0n, 0n, 0n, soffM, bodyXs);
    const _isr = ((!al_truthy(isrP)) ? true : xaFsAuditA64IsrRets(ir, fnNm, clob, savedM, null));
    return xaFsAuditA64Mir(tail(irs), tail(leaves), callM, allowPriv, allowFp, extTrapP);
  }
}

/** Mandatory strict positive final-MIR audit for both x86-64 and AArch64 freestanding targets. */
export function xaFsAuditMir(irs: unknown, leaves: unknown, isa: unknown, callM: unknown, allowPriv: unknown, allowFp: unknown, extTrapP: unknown): unknown {
  if (al_equal(isa, "x86-64")) {
    return xaFsAuditX64Mir(irs, leaves, callM, allowPriv, allowFp, extTrapP);
  } else {
    return xaFsAuditA64Mir(irs, leaves, callM, allowPriv, allowFp, extTrapP);
  }
}

/**
 * Strip backend alignment directives from an x86-64 leaf IR list, keeping only the FIRST internal `(51)` (`align16`,
 * downgrading `(191)` to `(51)`) after the leaf entry label when `keep-a16` is true (`-O2` with `--leaf-align >= 16`).
 */
// local
function xaFsX64StripAlign(xs: unknown, keepA16: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const ins = head(xs);
    const op = head(ins);
    if ((op === 50n)) {
      return xaFsX64StripAlign(tail(xs), keepA16, acc);
    } else if (((op === 51n) || (op === 191n))) {
      if ((al_truthy(keepA16) && pairp(acc))) {
        return xaFsX64StripAlign(tail(xs), null, cons([51n], acc));
      } else {
        return xaFsX64StripAlign(tail(xs), keepA16, acc);
      }
    } else {
      return xaFsX64StripAlign(tail(xs), keepA16, cons(ins, acc));
    }
  }
}

/** Return the first x86-64 MIR instruction in `xs` that is not a flag-non-reading label/move/load/lea/pop/shift, or `nil`. */
// local
function xaFsX64NextReal(xs: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else {
    const op = head(head(xs));
    if (((op === 0n) ||
      (op === 1n) ||
      (op === 2n) ||
      (op === 4n) ||
      (op === 14n) ||
      (op === 19n) ||
      (op === 34n) ||
      (op === 35n) ||
      (op === 36n) ||
      (op === 57n) ||
      (op === 58n) ||
      (op === 67n) ||
      (op === 141n) ||
      (op === 148n))) {
      return xaFsX64NextReal(tail(xs));
    } else {
      return head(xs);
    }
  }
}

/**
 * True when x86-64 MIR instruction `ins` unconditionally overwrites arithmetic flags or returns (`21`).
 * Shifts are excluded because a 0-count shift leaves EFLAGS unchanged.
 */
// local
function xaFsX64FlagsDeadP(ins: unknown): unknown {
  if ((ins === null)) {
    return null;
  } else {
    const op = head(ins);
    return (
      al_bool((op === 10n)) ||
      (
        al_bool((op === 11n)) ||
        (
          al_bool((op === 12n)) ||
          (
            al_bool((op === 13n)) ||
            (
              al_bool((op === 21n)) ||
              (
                al_bool((op === 22n)) ||
                (
                  al_bool((op === 23n)) ||
                  (
                    al_bool((op === 24n)) ||
                    (
                      al_bool((op === 26n)) ||
                      (
                        al_bool((op === 27n)) ||
                        (al_bool((op === 28n)) || (al_bool((op === 31n)) || al_bool((op === 77n))))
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
}

/**
 * Strength-reduce `(77 d s 10) (23 d r)` -> two 1-cycle `lea-sib`s, fold `(14 t r disp) (187 d1 b1 t) (187 t b2 t)` ->
 * direct displaced SIB loads (when folded disp fits signed imm32), fold `(35 r 3) (34 r 3)` -> `(31 r -8)`,
 * `(34 r 1) (12 r 1)` -> `(148 r r r 0 -1)`, shrink `(31 r 255)` -> `(141 r)`, and `(33 r -1)` -> `(62 r)` when flags dead.
 */
// local
function xaFsX64PeepMul10(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else if ((pairp(tail(xs)) &&
    pairp(tail(tail(xs))) &&
    al_truthy((() => {
      const i0 = head(xs);
      const i1 = nth(1n, xs);
      const i2 = nth(2n, xs);
      return (
        (head(i0) === 14n)
          ? (
            (head(i1) === 187n)
              ? (
                (head(i2) === 187n)
                  ? (
                    (nth(3n, i1) === nth(1n, i0))
                      ? (
                        (nth(3n, i2) === nth(1n, i0))
                          ? (
                            (nth(1n, i2) === nth(1n, i0))
                              ? (
                                (!(nth(2n, i1) === nth(1n, i0)))
                                  ? (
                                    (!(nth(2n, i2) === nth(1n, i0)))
                                      ? (
                                        (!(nth(1n, i1) === nth(1n, i0)))
                                          ? (
                                            (!(nth(1n, i1) === nth(2n, i0)))
                                              ? (
                                                (!(nth(2n, i0) === nth(1n, i0)))
                                                  ? (
                                                    (!(nth(2n, i0) === 4n))
                                                      ? (() => {
                                                        const dp = nth(3n, i0);
                                                        return (
                                                          al_truthy(xaAirOptKbImm32P((xaIdxDisp(i1) + dp)))
                                                            ? xaAirOptKbImm32P((xaIdxDisp(i2) + dp))
                                                            : null
                                                        );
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
    })()))) {
    const i0 = head(xs);
    const i1 = nth(1n, xs);
    const i2 = nth(2n, xs);
    const treg = nth(1n, i0);
    const r = nth(2n, i0);
    const dp = nth(3n, i0);
    const d1 = (xaIdxDisp(i1) + dp);
    const d2 = (xaIdxDisp(i2) + dp);
    return xaFsX64PeepMul10(tail(tail(tail(xs))), cons([187n, treg, nth(2n, i2), r, d2], cons([187n, nth(1n, i1), nth(2n, i1), r, d1], acc)));
  } else if ((pairp(tail(xs)) &&
    al_truthy((() => {
      const i0 = head(xs);
      const i1 = nth(1n, xs);
      return (
        (head(i0) === 77n)
          ? (
            (nth(3n, i0) === 10n)
              ? (
                (head(i1) === 23n)
                  ? (
                    (nth(1n, i1) === nth(1n, i0))
                      ? (
                        (!(nth(1n, i0) === 4n))
                          ? (
                            (!(nth(2n, i0) === 4n))
                              ? ((!(nth(2n, i1) === nth(1n, i0))) ? xaFsX64FlagsDeadP(xaFsX64NextReal(tail(tail(xs)))) : null)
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
    })()))) {
    const i0 = head(xs);
    const i1 = nth(1n, xs);
    const d = nth(1n, i0);
    const s = nth(2n, i0);
    const r = nth(2n, i1);
    return xaFsX64PeepMul10(tail(tail(xs)), cons([148n, d, r, d, 1n, 0n], cons([148n, d, s, s, 2n, 0n], acc)));
  } else if ((pairp(tail(xs)) &&
    al_truthy((() => {
      const i0 = head(xs);
      const i1 = nth(1n, xs);
      return (
        (head(i0) === 35n)
          ? (
            (head(i1) === 34n)
              ? (
                (nth(1n, i0) === nth(1n, i1))
                  ? (
                    (nth(2n, i0) === 3n)
                      ? ((nth(2n, i1) === 3n) ? xaFsX64FlagsDeadP(xaFsX64NextReal(tail(tail(xs)))) : null)
                      : null
                  )
                  : null
              )
              : null
          )
          : null
      );
    })()))) {
    return xaFsX64PeepMul10(tail(tail(xs)), cons([31n, nth(1n, head(xs)), -8n], acc));
  } else if ((pairp(tail(xs)) &&
    al_truthy((() => {
      const i0 = head(xs);
      const i1 = nth(1n, xs);
      return (
        (head(i0) === 34n)
          ? (
            (head(i1) === 12n)
              ? (
                (nth(1n, i0) === nth(1n, i1))
                  ? (
                    (nth(2n, i0) === 1n)
                      ? (
                        (nth(2n, i1) === 1n)
                          ? ((!(nth(1n, i0) === 4n)) ? xaFsX64FlagsDeadP(xaFsX64NextReal(tail(tail(xs)))) : null)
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
    const r = nth(1n, head(xs));
    return xaFsX64PeepMul10(tail(tail(xs)), cons([148n, r, r, r, 0n, -1n], acc));
  } else if (((((head(head(xs)) === 28n) && (nth(1n, head(xs)) === nth(2n, head(xs)))) ||
      ((head(head(xs)) === 10n) && (nth(2n, head(xs)) === 0n))) &&
    (xaListLen(xs) >= 8n) &&
    al_truthy((() => {
      const r = nth(1n, head(xs));
      const i1 = nth(1n, xs);
      const i2 = nth(2n, xs);
      const i3 = nth(3n, xs);
      const i4 = nth(4n, xs);
      const i5 = nth(5n, xs);
      const i6 = nth(6n, xs);
      const tail7 = tail(tail(tail(tail(tail(tail(tail(xs)))))));
      const i7 = head(tail7);
      return (
        (head(i1) === 140n)
          ? (
            (al_equal(nth(1n, i1), "ne") || al_equal(nth(1n, i1), "nz"))
              ? (
                (nth(2n, i1) === r)
                  ? (
                    (head(i2) === 141n)
                      ? (
                        (nth(1n, i2) === r)
                          ? (
                            (head(i3) === 1n)
                              ? (
                                (!(nth(1n, i3) === r))
                                  ? (
                                    (!(nth(2n, i3) === r))
                                      ? (
                                        (head(i4) === 61n)
                                          ? (
                                            (nth(1n, i4) === nth(1n, i3))
                                              ? (
                                                (((head(i5) === 28n) && (nth(1n, i5) === r) && (nth(2n, i5) === r)) ||
                                                  ((head(i5) === 10n) && (nth(1n, i5) === r) && (nth(2n, i5) === 0n)))
                                                  ? (
                                                    (head(i6) === 1n)
                                                      ? (
                                                        (nth(1n, i6) === r)
                                                          ? (
                                                            (!(nth(2n, i6) === r))
                                                              ? (
                                                                pairp(i7)
                                                                  ? (
                                                                    (head(i7) === 76n)
                                                                      ? (
                                                                        (al_equal(nth(1n, i7), "e") ||
                                                                          al_equal(nth(1n, i7), "ne") ||
                                                                          al_equal(nth(1n, i7), "z") ||
                                                                          al_equal(nth(1n, i7), "nz"))
                                                                          ? xaFsX64FlagsDeadP(xaFsX64NextReal(tail(tail7)))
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
                  )
                  : null
              )
              : null
          )
          : null
      );
    })()))) {
    return xaFsX64PeepMul10(tail(tail(tail(xs))), acc);
  } else if (((head(head(xs)) === 31n) &&
    (nth(2n, head(xs)) === 255n) &&
    al_truthy(xaFsX64FlagsDeadP(xaFsX64NextReal(tail(xs)))))) {
    return xaFsX64PeepMul10(tail(xs), cons([141n, nth(1n, head(xs))], acc));
  } else if (((head(head(xs)) === 33n) &&
    (nth(2n, head(xs)) === -1n) &&
    al_truthy(xaFsX64FlagsDeadP(xaFsX64NextReal(tail(xs)))))) {
    return xaFsX64PeepMul10(tail(xs), cons([62n, nth(1n, head(xs))], acc));
  } else {
    return xaFsX64PeepMul10(tail(xs), cons(head(xs), acc));
  }
}

/**
 * True when instruction list `xs` begins with a cold inline OOB trap stub `[(18 5)(1 5 4)|(12 4 8)] (9 "rt_prim_oob") (75)`.
 * Returns the tail after `(75)`, or `'no` when `xs` is not a pure trap stub.
 */
// local
function xaFsX64OobStubTail(xs: unknown): unknown {
  if ((pairp(xs) &&
    pairp(tail(xs)) &&
    al_equal(head(xs), [9n, "rt_prim_oob"]) &&
    al_equal(nth(1n, xs), [75n]))) {
    return tail(tail(xs));
  } else if ((pairp(xs) &&
    pairp(tail(xs)) &&
    pairp(tail(tail(xs))) &&
    al_equal(head(xs), [12n, 4n, 8n]) &&
    al_equal(nth(1n, xs), [9n, "rt_prim_oob"]) &&
    al_equal(nth(2n, xs), [75n]))) {
    return tail(tail(tail(xs)));
  } else if ((pairp(xs) &&
    pairp(tail(xs)) &&
    pairp(tail(tail(xs))) &&
    pairp(tail(tail(tail(xs)))) &&
    al_equal(head(xs), [18n, 5n]) &&
    al_equal(nth(1n, xs), [1n, 5n, 4n]) &&
    al_equal(nth(2n, xs), [9n, "rt_prim_oob"]) &&
    al_equal(nth(3n, xs), [75n]))) {
    return tail(tail(tail(tail(xs))));
  } else {
    return sym("no");
  }
}

/** Collect local label -> `'oob` for every cold OOB trap stub block (only valid when inline trap mode is active). */
// local
function xaFsX64FindOobLbls(xs: unknown, prevTerm: unknown, m: unknown): unknown {
  if ((xs === null)) {
    return m;
  } else {
    const ins = head(xs);
    const op = head(ins);
    const r1 = tail(xs);
    if ((al_truthy(prevTerm) &&
      (op === 0n) &&
      numberp(nth(1n, ins)) &&
      (!(al_eq(xaFsX64OobStubTail(r1), sym("no")))))) {
      return xaFsX64FindOobLbls(xaFsX64OobStubTail(r1), true, mapPut(m, nth(1n, ins), true));
    } else {
      return xaFsX64FindOobLbls(r1, (
        al_bool((op === 7n)) ||
        (al_bool((op === 8n)) || (al_bool((op === 21n)) || al_bool((op === 75n))))
      ), m);
    }
  }
}

/** Retarget branches to OOB stub labels in `oob-m` directly to `"rt_prim_oob"` (using rel32 opcodes 5/7) and drop stubs. */
// local
function xaFsX64FoldInlineOob(xs: unknown, oobM: unknown, prevTerm: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const ins = head(xs);
    const op = head(ins);
    const r1 = tail(xs);
    if ((al_truthy(prevTerm) && (op === 0n) && numberp(nth(1n, ins)) && oobM.has(nth(1n, ins)))) {
      return xaFsX64FoldInlineOob(xaFsX64OobStubTail(r1), oobM, true, acc);
    } else if ((((op === 5n) || (op === 6n)) && oobM.has(nth(2n, ins)))) {
      return xaFsX64FoldInlineOob(r1, oobM, null, cons([5n, nth(1n, ins), "rt_prim_oob"], acc));
    } else if ((((op === 7n) || (op === 8n)) && oobM.has(nth(1n, ins)))) {
      return xaFsX64FoldInlineOob(r1, oobM, true, cons([7n, "rt_prim_oob"], acc));
    } else {
      return xaFsX64FoldInlineOob(r1, oobM, (
        al_bool((op === 7n)) ||
        (al_bool((op === 8n)) || (al_bool((op === 21n)) || al_bool((op === 75n))))
      ), cons(ins, acc));
    }
  }
}

/** Extract a 1..10-instruction return stub ending in `(21)` (`ret`) as `(stub-list . tail)`, or `nil` if not a short stub. */
// local
function xaFsX64RetStub(xs: unknown, k: unknown, acc: unknown): unknown {
  if (((xs === null) || (k > 10n))) {
    return null;
  } else if (al_equal(head(xs), [21n])) {
    return cons(reverse(cons([21n], acc)), tail(xs));
  } else if (al_truthy((() => {
    const op = head(head(xs));
    return (
      al_bool((op === 0n)) ||
      (
        al_bool((op === 5n)) ||
        (
          al_bool((op === 6n)) ||
          (
            al_bool((op === 7n)) ||
            (al_bool((op === 8n)) || (al_bool((op === 9n)) || al_bool((op === 75n))))
          )
        )
      )
    );
  })())) {
    return null;
  } else {
    return xaFsX64RetStub(tail(xs), al_wrap((k + 1n)), cons(head(xs), acc));
  }
}

/**
 * Collect duplicate short return-stub labels into `dup-m` (`dup-lbl -> first-lbl`) for tail-merging.
 * Fallthrough stubs may serve as canonical targets (`seen-m`); only unreachable-predecessor duplicates are dropped.
 */
// local
function xaFsX64FindDupRets(xs: unknown, prevTerm: unknown, seenM: unknown, dupM: unknown): unknown {
  if ((xs === null)) {
    return dupM;
  } else {
    const ins = head(xs);
    const op = head(ins);
    const r1 = tail(xs);
    if (((op === 0n) && numberp(nth(1n, ins)))) {
      const st = xaFsX64RetStub(r1, 0n, null);
      if ((st === null)) {
        return xaFsX64FindDupRets(r1, null, seenM, dupM);
      } else {
        const key = formatSexp(head(st));
        const lbl = nth(1n, ins);
        if ((al_truthy(prevTerm) && seenM.has(key))) {
          return xaFsX64FindDupRets(tail(st), true, seenM, mapPut(dupM, lbl, (seenM.get(key) ?? null)));
        } else if ((!seenM.has(key))) {
          return xaFsX64FindDupRets(tail(st), true, mapPut(seenM, key, lbl), dupM);
        } else {
          return xaFsX64FindDupRets(tail(st), true, seenM, dupM);
        }
      }
    } else {
      return xaFsX64FindDupRets(r1, (
        al_bool((op === 7n)) ||
        (al_bool((op === 8n)) || (al_bool((op === 21n)) || al_bool((op === 75n))))
      ), seenM, dupM);
    }
  }
}

/** Rewrite jumps/jccs targeting duplicate return stubs in `dup-m` to their canonical label and drop the duplicate stubs. */
// local
function xaFsX64MergeDupRets(xs: unknown, dupM: unknown, prevTerm: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const ins = head(xs);
    const op = head(ins);
    const r1 = tail(xs);
    if ((al_truthy(prevTerm) && (op === 0n) && numberp(nth(1n, ins)) && dupM.has(nth(1n, ins)))) {
      const st = xaFsX64RetStub(r1, 0n, null);
      return xaFsX64MergeDupRets(((st === null) ? r1 : tail(st)), dupM, true, acc);
    } else if ((((op === 5n) || (op === 6n)) && dupM.has(nth(2n, ins)))) {
      return xaFsX64MergeDupRets(r1, dupM, null, cons([5n, nth(1n, ins), (dupM.get(nth(2n, ins)) ?? null)], acc));
    } else if ((((op === 7n) || (op === 8n)) && dupM.has(nth(1n, ins)))) {
      const tgt = (dupM.get(nth(1n, ins)) ?? null);
      if ((pairp(r1) && (head(head(r1)) === 0n) && al_equal(nth(1n, head(r1)), tgt))) {
        return xaFsX64MergeDupRets(r1, dupM, null, acc);
      } else {
        return xaFsX64MergeDupRets(r1, dupM, true, cons([7n, tgt], acc));
      }
    } else {
      return xaFsX64MergeDupRets(r1, dupM, (
        al_bool((op === 7n)) ||
        (al_bool((op === 8n)) || (al_bool((op === 21n)) || al_bool((op === 75n))))
      ), cons(ins, acc));
    }
  }
}

/** Find the maximum integer local label in `xs` (so synthetic labels for fallthrough return-stub merging never collide). */
// local
function xaFsX64MaxLbl(xs: unknown, mx: unknown): unknown {
  if ((xs === null)) {
    return mx;
  } else {
    const ins = head(xs);
    return xaFsX64MaxLbl(tail(xs), (((head(ins) === 0n) && numberp(nth(1n, ins)) && (nth(1n, ins) > mx)) ? nth(1n, ins) : mx));
  }
}

/** Find the maximum integer local label across all x86-64 leaf IR lists in `irs`. */
// local
function xaFsX64MaxLblAll(irs: unknown, mx: unknown): unknown {
  if ((irs === null)) {
    return mx;
  } else {
    return xaFsX64MaxLblAll(tail(irs), xaFsX64MaxLbl(head(irs), mx));
  }
}

/**
 * Insert synthetic labels before unlabeled 1..3-instruction fallthrough return stubs after conditional branches
 * so duplicate labeled return stubs can tail-merge into them; returns `(cons rewritten-ir next-lbl)`.
 */
// local
function xaFsX64LabelFallthroughRets(xs: unknown, nextLbl: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return cons(reverse(acc), nextLbl);
  } else {
    const ins = head(xs);
    const op = head(ins);
    const r1 = tail(xs);
    if ((((op === 5n) || (op === 6n)) &&
      pairp(r1) &&
      (!(head(head(r1)) === 0n)) &&
      (!(xaFsX64RetStub(r1, 0n, null) === null)))) {
      return xaFsX64LabelFallthroughRets(r1, al_wrap((nextLbl + 1n)), cons([0n, nextLbl], cons(ins, acc)));
    } else {
      return xaFsX64LabelFallthroughRets(r1, nextLbl, cons(ins, acc));
    }
  }
}

/** True when x86-64 MIR opcode `op` is a pure register/ALU op safe to inline across a 1..2-insn jmp trampoline. */
// local
function xaFsX64TrampOpP(op: unknown): unknown {
  return (
    al_bool((op === 1n)) ||
    (
      al_bool((op === 4n)) ||
      (
        al_bool((op === 11n)) ||
        (
          al_bool((op === 12n)) ||
          (
            al_bool((op === 14n)) ||
            (
              al_bool((op === 23n)) ||
              (
                al_bool((op === 24n)) ||
                (
                  al_bool((op === 25n)) ||
                  (
                    al_bool((op === 26n)) ||
                    (
                      al_bool((op === 27n)) ||
                      (
                        al_bool((op === 31n)) ||
                        (al_bool((op === 32n)) || (al_bool((op === 33n)) || al_bool((op === 163n))))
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

/** True when `l` is a local intra-leaf MIR label (integer or non-entry/non-trap string). */
// local
function xaFsX64LocLblP(l: unknown, entry: unknown): unknown {
  return (
    numberp(l) ||
    (stringp(l) && (al_bool((!(al_equal(l, entry)))) && al_bool((!(al_equal(l, "rt_prim_oob"))))))
  );
}

/** Match 1..2 pure ops followed by `(7|8 L2)` after label `lbl`, returning `(ops-list . L2)` or `nil`. */
// local
function xaFsX64TrampBody(xs: unknown, lbl: unknown, entry: unknown, n: unknown, acc: unknown): unknown {
  if (((xs === null) || (n > 2n))) {
    return null;
  } else {
    const ins = head(xs);
    const op = head(ins);
    if (((n > 0n) &&
      ((op === 7n) || (op === 8n)) &&
      al_truthy(xaFsX64LocLblP(nth(1n, ins), entry)) &&
      (!(al_equal(nth(1n, ins), lbl))))) {
      return cons(reverse(acc), nth(1n, ins));
    } else if (al_truthy(xaFsX64TrampOpP(op))) {
      return xaFsX64TrampBody(tail(xs), lbl, entry, al_wrap((n + 1n)), cons(ins, acc));
    } else {
      return null;
    }
  }
}

/** Collect local labels `L -> (ops . L2)` that are 1..2-instruction unconditional-jump trampolines. */
// local
function xaFsX64FindTramps(xs: unknown, entry: unknown, tm: unknown): unknown {
  if ((xs === null)) {
    return tm;
  } else {
    const ins = head(xs);
    const r1 = tail(xs);
    if (((head(ins) === 0n) && al_truthy(xaFsX64LocLblP(nth(1n, ins), entry)))) {
      const tb = xaFsX64TrampBody(r1, nth(1n, ins), entry, 0n, null);
      return xaFsX64FindTramps(r1, entry, ((tb === null) ? tm : mapPut(tm, nth(1n, ins), tb)));
    } else {
      return xaFsX64FindTramps(r1, entry, tm);
    }
  }
}

/** Inline 1..2-instruction jmp trampolines at `(7|8 L)` sites so double-jump chains collapse to one jump. */
// local
function xaFsX64ThreadJmps(xs: unknown, tm: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const ins = head(xs);
    const op = head(ins);
    const r1 = tail(xs);
    if ((((op === 7n) || (op === 8n)) && tm.has(nth(1n, ins)))) {
      const tb = (tm.get(nth(1n, ins)) ?? null);
      const ops = head(tb);
      const tgt = tail(tb);
      return xaFsX64ThreadJmps(r1, tm, cons([7n, tgt], xaRevPrepend(ops, acc)));
    } else {
      return xaFsX64ThreadJmps(r1, tm, cons(ins, acc));
    }
  }
}

/** Collect loop-latch labels `L_lat -> (cmp-ins cc L_body L_exit)` where `(0 L_lat)` is `(cmp/test); (jcc L_body); (0 L_exit)`. */
// local
function xaFsX64FindLatches(xs: unknown, entry: unknown, lm: unknown): unknown {
  if ((xs === null)) {
    return lm;
  } else {
    const ins = head(xs);
    const r1 = tail(xs);
    if (((head(ins) === 0n) &&
      al_truthy(xaFsX64LocLblP(nth(1n, ins), entry)) &&
      pairp(r1) &&
      pairp(tail(r1)) &&
      pairp(tail(tail(r1))))) {
      const cins = head(r1);
      const cop = head(cins);
      const jins = head(tail(r1));
      const jop = head(jins);
      const eins = head(tail(tail(r1)));
      if ((((cop === 10n) || (cop === 22n) || (cop === 28n)) &&
        ((jop === 5n) || (jop === 6n)) &&
        al_truthy(xaBeX64InvertibleCcP(nth(1n, jins))) &&
        al_truthy(xaFsX64LocLblP(nth(2n, jins), entry)) &&
        (head(eins) === 0n) &&
        al_truthy(xaFsX64LocLblP(nth(1n, eins), entry)))) {
        return xaFsX64FindLatches(r1, entry, mapPut(lm, nth(1n, ins), [cins, nth(1n, jins), nth(2n, jins), nth(1n, eins)]));
      } else {
        return xaFsX64FindLatches(r1, entry, lm);
      }
    } else {
      return xaFsX64FindLatches(r1, entry, lm);
    }
  }
}

/** Return the local label of the first non-alignment instruction in `xs` if it is `(0 L)`, else `nil`. */
// local
function xaFsX64NextLbl(xs: unknown, entry: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else {
    const op = head(head(xs));
    if (((op === 50n) || (op === 51n) || (op === 191n))) {
      return xaFsX64NextLbl(tail(xs), entry);
    } else if (((op === 0n) && al_truthy(xaFsX64LocLblP(nth(1n, head(xs)), entry)))) {
      return nth(1n, head(xs));
    } else {
      return null;
    }
  }
}

/** Invert top-tested loop entry `(7|8 L_lat)` immediately before `[align] (0 L_body)` into `cmp; (5 inv-cc L_exit)` fallthrough. */
// local
function xaFsX64InvertPrehead(xs: unknown, entry: unknown, lm: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const ins = head(xs);
    const op = head(ins);
    const r1 = tail(xs);
    if ((((op === 7n) || (op === 8n)) && lm.has(nth(1n, ins)))) {
      const lat = (lm.get(nth(1n, ins)) ?? null);
      const nl = xaFsX64NextLbl(r1, entry);
      if (((!(nl === null)) && al_equal(nl, nth(2n, lat)))) {
        return xaFsX64InvertPrehead(r1, entry, lm, cons([5n, xaBeX64InvertCc(nth(1n, lat)), nth(3n, lat)], cons(nth(0n, lat), acc)));
      } else {
        return xaFsX64InvertPrehead(r1, entry, lm, cons(ins, acc));
      }
    } else {
      return xaFsX64InvertPrehead(r1, entry, lm, cons(ins, acc));
    }
  }
}

/** Apply freestanding `-O2` x86-64 MIR cleanup using module-unique `next-lbl`; returns `(cons cleaned-ir next-lbl')`. */
// local
function xaFsX64O2Clean(ir: unknown, extTrapP: unknown, nextLbl: unknown): unknown {
  const a = xaFsX64PeepMul10(ir, null);
  const b = (
    al_truthy(extTrapP)
      ? a
      : (() => {
        const om = xaFsX64FindOobLbls(a, null, new Map());
        if ((al_len(om) === 0n)) {
          return a;
        } else {
          return xaFsX64FoldInlineOob(a, om, null, null);
        }
      })()
  );
  const lr = xaFsX64LabelFallthroughRets(b, nextLbl, null);
  const b1 = head(lr);
  const nl1 = tail(lr);
  const dm = xaFsX64FindDupRets(b1, null, new Map(), new Map());
  if ((al_len(dm) === 0n)) {
    return cons(b, nextLbl);
  } else {
    return cons(xaFsX64MergeDupRets(b1, dm, null, null), nl1);
  }
}

/** Run post-strip `-O2` jump-trampoline threading and top-tested loop-preheader inversion on normalized x86-64 MIR. */
// local
function xaFsX64O2PostNorm(ir: unknown): unknown {
  const entry = ((pairp(ir) && (head(head(ir)) === 0n)) ? nth(1n, head(ir)) : "");
  const tm = xaFsX64FindTramps(ir, entry, new Map());
  const a = ((al_len(tm) === 0n) ? ir : xaFsX64ThreadJmps(ir, tm, null));
  const lm = xaFsX64FindLatches(a, entry, new Map());
  if ((al_len(lm) === 0n)) {
    return a;
  } else {
    return xaFsX64InvertPrehead(a, entry, lm, null);
  }
}

/**
 * Peephole, preserve call-traps under `ext-trap-p`, strip disallowed internal alignments, and relax each x86-64 leaf
 * independently using module-unique synthetic labels (never colliding across leaves in `--emit-mir`).
 */
// local
function xaFsX64PrepLeaves(irs: unknown, cmod: unknown, o2P: unknown, extTrapP: unknown, leafAlign: unknown, nextLbl: unknown, acc: unknown): unknown {
  if ((irs === null)) {
    return reverse(acc);
  } else {
    const ir0 = head(irs);
    const cr = (
      al_truthy(o2P)
        ? xaFsX64O2Clean(xaPeepholeO2(ir0), extTrapP, nextLbl)
        : cons(xaPeepholeForMod(ir0, cmod), nextLbl)
    );
    const ir1 = head(cr);
    const nl1 = tail(cr);
    const keepA16 = (al_truthy(o2P) ? al_bool((leafAlign >= 16n)) : null);
    const ir2a = xaBeX64PeepKeepCallTrap(xaFsX64StripAlign(xaNormInsts(ir1), keepA16, null), extTrapP);
    const ir2 = (al_truthy(o2P) ? xaFsX64O2PostNorm(ir2a) : ir2a);
    const rel = xaRelaxCodeChunk(ir2, 0n, 0n, null);
    return xaFsX64PrepLeaves(tail(irs), cmod, o2P, extTrapP, leafAlign, nl1, cons(cons(nth(0n, rel), nth(2n, rel)), acc));
  }
}

/** Strip all backend alignment directives (`align8`/`align16`/`align32`) from an AArch64 leaf IR list. */
// local
function xaFsA64StripAlign(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const op = head(head(xs));
    if ((al_eq(op, sym("align8")) || al_eq(op, sym("align16")) || al_eq(op, sym("align32")))) {
      return xaFsA64StripAlign(tail(xs), acc);
    } else {
      return xaFsA64StripAlign(tail(xs), cons(head(xs), acc));
    }
  }
}

/** Return actual encoded byte length of one AArch64 MIR instruction (`0` for `lbl`, `8` for `*-far` branches, `4` otherwise). */
// local
function xaFsA64InstSize(ins: unknown): unknown {
  switch (head(ins)) {
    case sym("lbl"):
    {
      return 0n;
    }
    case sym("b-far"):
    case sym("bcond-far"):
    case sym("cbz-far"):
    case sym("cbnz-far"):
    case sym("tbz-far"):
    case sym("tbnz-far"):
    {
      return 8n;
    }
    default:
    {
      return 4n;
    }
  }
}

/** Sum exact byte lengths of all instructions in an AArch64 leaf IR list. */
// local
function xaFsA64InstBytes(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else {
    return xaFsA64InstBytes(tail(xs), al_wrap((acc + xaFsA64InstSize(head(xs)))));
  }
}

/** Prepare AArch64 leaves by stripping internal alignment directives and recording exact non-padded byte sizes. */
// local
function xaFsA64PrepLeaves(irs: unknown, acc: unknown): unknown {
  if ((irs === null)) {
    return reverse(acc);
  } else {
    const ir1 = xaFsA64StripAlign(head(irs), null);
    return xaFsA64PrepLeaves(tail(irs), cons(cons(xaFsA64InstBytes(ir1, 0n), ir1), acc));
  }
}

/** True when any instruction in `irs` (list of leaf IR lists) references `"rt_prim_oob"`. */
// local
function xaFsIrUsesOobP(xs: unknown, isX64: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else {
    const ins = head(xs);
    const op = head(ins);
    const hit = (
      al_truthy(isX64)
        ? (
          ((al_bool((op === 5n)) || al_bool((op === 6n))) && al_equal(nth(2n, ins), "rt_prim_oob")) ||
          (
            (al_bool((op === 7n)) || (al_bool((op === 8n)) || al_bool((op === 9n)))) &&
            al_equal(nth(1n, ins), "rt_prim_oob")
          )
        )
        : (() => {
          switch (op) {
            case sym("b"):
            case sym("b-far"):
            case sym("bl"):
            {
              return al_equal(nth(1n, ins), "rt_prim_oob");
            }
            case sym("bcond"):
            case sym("bcond-far"):
            case sym("cbz"):
            case sym("cbz-far"):
            case sym("cbnz"):
            case sym("cbnz-far"):
            {
              return al_equal(nth(2n, ins), "rt_prim_oob");
            }
            case sym("tbz"):
            case sym("tbz-far"):
            case sym("tbnz"):
            case sym("tbnz-far"):
            {
              return al_equal(nth(3n, ins), "rt_prim_oob");
            }
            default:
            {
              return null;
            }
          }
        })()
    );
    if (al_truthy(hit)) {
      return true;
    } else {
      return xaFsIrUsesOobP(tail(xs), isX64);
    }
  }
}

/** Scan all leaf IR lists for any `"rt_prim_oob"` reference. */
// local
function xaFsAnyOobP(prepped: unknown, isX64: unknown): unknown {
  if ((prepped === null)) {
    return null;
  } else if (al_truthy(xaFsIrUsesOobP(tail(head(prepped)), isX64))) {
    return true;
  } else {
    return xaFsAnyOobP(tail(prepped), isX64);
  }
}

/** Build `k` consecutive AArch64 `(nop)` instructions onto `acc`. */
// local
function xaFsA64Nops(k: unknown, acc: unknown): unknown {
  if ((k <= 0n)) {
    return acc;
  } else {
    return xaFsA64Nops(al_wrap((k - 1n)), cons([sym("nop")], acc));
  }
}

/** Shift integer local labels in an x86-64 leaf IR list by `base` so sibling leaves never collide in `flat-ir`. */
// local
function xaFsX64ShiftLbls(xs: unknown, base: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const ins = head(xs);
    const op = head(ins);
    const ins1 = ((((op === 0n) || (op === 7n) || (op === 8n)) && numberp(nth(1n, ins))) ? [op, al_wrap((nth(1n, ins) + base))] : ((((op === 5n) || (op === 6n)) && numberp(nth(2n, ins))) ? [op, nth(1n, ins), al_wrap((nth(2n, ins) + base))] : ins));
    return xaFsX64ShiftLbls(tail(xs), base, cons(ins1, acc));
  }
}

/** Shift integer local labels in an AArch64 leaf IR list by `base` so sibling leaves never collide in `flat-ir`. */
// local
function xaFsA64ShiftLbls(xs: unknown, base: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const ins = head(xs);
    const op = head(ins);
    const ins1 = (() => {
      switch (op) {
        case sym("lbl"):
        case sym("b"):
        case sym("b-far"):
        {
          if (numberp(nth(1n, ins))) {
            return [op, al_wrap((nth(1n, ins) + base))];
          } else {
            return ins;
          }
        }
        case sym("bcond"):
        case sym("bcond-far"):
        case sym("cbz"):
        case sym("cbz-far"):
        case sym("cbnz"):
        case sym("cbnz-far"):
        {
          if (numberp(nth(2n, ins))) {
            return [op, nth(1n, ins), al_wrap((nth(2n, ins) + base))];
          } else {
            return ins;
          }
        }
        case sym("tbz"):
        case sym("tbz-far"):
        case sym("tbnz"):
        case sym("tbnz-far"):
        {
          if (numberp(nth(3n, ins))) {
            return [op, nth(1n, ins), nth(2n, ins), al_wrap((nth(3n, ins) + base))];
          } else {
            return ins;
          }
        }
        default:
        {
          return ins;
        }
      }
    })();
    return xaFsA64ShiftLbls(tail(xs), base, cons(ins1, acc));
  }
}

/**
 * Concatenate prepped leaves with exact inter-leaf NOP padding for `leaf-align`; returns `(list flat-ir layout-list total-sz)`.
 * Each layout entry is `(list raw-nm mir-nm emit-nm start-off exact-sz abi-words isr-p priv-p)`.
 */
// local
function xaFsLayoutLeaves(prepped: unknown, leaves: unknown, isa: unknown, leafAlign: unknown, privM: unknown, idx: unknown, curOff: unknown, flatRev: unknown, layRev: unknown): unknown {
  if (((prepped === null) && (leaves === null))) {
    return [reverse(flatRev), reverse(layRev), curOff];
  } else if (((prepped === null) || (leaves === null))) {
    throw new Error("freestanding: leaf count mismatch between compiled IR and source metadata");
  } else {
    const isX64 = al_equal(isa, "x86-64");
    const p = head(prepped);
    const exactSz = head(p);
    const lbase = al_wrap((idx * 100000n));
    const ir = ((lbase === 0n) ? tail(p) : (al_truthy(isX64) ? xaFsX64ShiftLbls(tail(p), lbase, null) : xaFsA64ShiftLbls(tail(p), lbase, null)));
    const lf = head(leaves);
    const raw = nth(0n, lf);
    const emit = nth(1n, lf);
    const mirNm = (al_truthy(isX64) ? ("xfn:" + raw) : raw);
    const rem = ((curOff === 0n) ? 0n : al_mod(curOff, leafAlign));
    const pad = ((rem === 0n) ? 0n : al_wrap((leafAlign - rem)));
    const startOff = al_wrap((curOff + pad));
    const flat1 = ((pad === 0n) ? flatRev : (al_truthy(isX64) ? cons([48n, xaObjChunksStr(xaPushNopsRaw(pad, null))], flatRev) : xaFsA64Nops((pad >> 2n), flatRev)));
    const flat2 = xaRevPrepend(ir, flat1);
    const ent = [raw, mirNm, emit, startOff, exactSz, nth(3n, lf), nth(4n, lf), (privM.get(raw) ?? null)];
    return xaFsLayoutLeaves(tail(prepped), tail(leaves), isa, leafAlign, privM, al_wrap((idx + 1n)), al_wrap((startOff + exactSz)), flat2, cons(ent, layRev));
  }
}

/**
 * Encode x86-64 flattened stream for external trap mode: emits `(e8 00 00 00 00)` + relocation + `0f 0b` (`ud2`)
 * for `(9 "rt_prim_oob") (75)` while keeping canonical `(75)` in MIR.
 */
// local
function xaFsX64EncExtLoop(xs: unknown, pos: unknown, lbls: unknown, trapSym: unknown, chunksAcc: unknown, trelsAcc: unknown, r4Acc: unknown): unknown {
  if ((xs === null)) {
    return [xaObjChunksStr(chunksAcc), reverse(trelsAcc), reverse(r4Acc)];
  } else {
    const ins = head(xs);
    const op = head(ins);
    const r1 = tail(xs);
    if ((op === 0n)) {
      return xaFsX64EncExtLoop(r1, pos, lbls, trapSym, chunksAcc, trelsAcc, r4Acc);
    } else if ((op === 48n)) {
      const s = nth(1n, ins);
      return xaFsX64EncExtLoop(r1, al_wrap((pos + al_len(s))), lbls, trapSym, cons(s, chunksAcc), trelsAcc, r4Acc);
    } else if (((op === 9n) && al_equal(nth(1n, ins), "rt_prim_oob"))) {
      if ((!(pairp(r1) && al_equal(head(r1), [75n])))) {
        throw new Error("freestanding: external call rt_prim_oob missing trailing (75) trap tail at encode");
      } else {
        const off = al_wrap((pos + 1n));
        const callUd2 = bytesConcat([bytesByte(232n), bytesU32(0n), bytesByte(15n), bytesByte(11n)]);
        const tr = xaObjMkTreloc(off, sym("x64-plt32"), sym("ext"), trapSym, 0n, al_wrap((pos + 5n)));
        const r4 = [off, 4n, trapSym, -4n];
        return xaFsX64EncExtLoop(tail(r1), al_wrap((pos + 7n)), lbls, trapSym, cons(callUd2, chunksAcc), cons(tr, trelsAcc), cons(r4, r4Acc));
      }
    } else {
      const sz = xaInstSize(ins, pos);
      return xaFsX64EncExtLoop(r1, al_wrap((pos + sz)), lbls, trapSym, xaPass2RawLoop([ins], pos, 0n, lbls, chunksAcc), trelsAcc, r4Acc);
    }
  }
}

/** Verify 1-to-1 site-opcode and 4-tuple relocation binding on x86-64 external trap bytes. */
// local
function xaFsX64VerifyExtRelocs(r4s: unknown, code: unknown, trapSym: unknown): unknown {
  if ((r4s === null)) {
    return true;
  } else {
    const r = head(r4s);
    const off = nth(0n, r);
    const rt = nth(1n, r);
    const sym_2 = nth(2n, r);
    const add = nth(3n, r);
    if (((rt === 4n) &&
      al_equal(sym_2, trapSym) &&
      (add === -4n) &&
      (off >= 1n) &&
      (al_wrap((off + 6n)) <= al_len(code)) &&
      (al_at(code, al_wrap((off - 1n))) === 232n) &&
      (al_at(code, off) === 0n) &&
      (al_at(code, al_wrap((off + 1n))) === 0n) &&
      (al_at(code, al_wrap((off + 2n))) === 0n) &&
      (al_at(code, al_wrap((off + 3n))) === 0n) &&
      (al_at(code, al_wrap((off + 4n))) === 15n) &&
      (al_at(code, al_wrap((off + 5n))) === 11n))) {
      return xaFsX64VerifyExtRelocs(tail(r4s), code, trapSym);
    } else {
      throw new Error("freestanding: x86-64 external trap relocation site-opcode binding check failed");
    }
  }
}

/** Encode AArch64 flattened stream for external trap mode, emitting `bl #0` + `R_AARCH64_CALL26` for `(bl "rt_prim_oob")`. */
// local
function xaFsA64EncExtLoop(xs: unknown, pos: unknown, lbls: unknown, trapSym: unknown, chunksAcc: unknown, trelsAcc: unknown, r4Acc: unknown): unknown {
  if ((xs === null)) {
    return [xaObjChunksStr(chunksAcc), reverse(trelsAcc), reverse(r4Acc)];
  } else {
    const ins = head(xs);
    const op = head(ins);
    if (al_eq(op, sym("lbl"))) {
      return xaFsA64EncExtLoop(tail(xs), pos, lbls, trapSym, chunksAcc, trelsAcc, r4Acc);
    } else if ((al_eq(op, sym("bl")) && al_equal(nth(1n, ins), "rt_prim_oob"))) {
      const tr = xaObjMkTreloc(pos, sym("a64-call26"), sym("ext"), trapSym, 0n, al_wrap((pos + 4n)));
      const r4 = [pos, 283n, trapSym, 0n];
      return xaFsA64EncExtLoop(tail(xs), al_wrap((pos + 4n)), lbls, trapSym, cons(bytesU32(2483027968n), chunksAcc), cons(tr, trelsAcc), cons(r4, r4Acc));
    } else {
      const isz = xaFsA64InstSize(ins);
      return xaFsA64EncExtLoop(tail(xs), al_wrap((pos + isz)), lbls, trapSym, xaBeA64EncodeLoop([ins], pos, 0n, lbls, chunksAcc), trelsAcc, r4Acc);
    }
  }
}

/** Verify 1-to-1 site-opcode (`bl #0` + `brk #0`) and 4-tuple relocation binding on AArch64 external trap bytes. */
// local
function xaFsA64VerifyExtRelocs(r4s: unknown, code: unknown, trapSym: unknown): unknown {
  if ((r4s === null)) {
    return true;
  } else {
    const r = head(r4s);
    const off = nth(0n, r);
    const rt = nth(1n, r);
    const sym_2 = nth(2n, r);
    const add = nth(3n, r);
    if (((rt === 283n) &&
      al_equal(sym_2, trapSym) &&
      (add === 0n) &&
      (off >= 0n) &&
      (al_wrap((off + 8n)) <= al_len(code)) &&
      al_equal(al_sub(code, off, al_wrap((off + 4n))), bytesU32(2483027968n)) &&
      al_equal(al_sub(code, al_wrap((off + 4n)), al_wrap((off + 8n))), bytesU32(3558866944n)))) {
      return xaFsA64VerifyExtRelocs(tail(r4s), code, trapSym);
    } else {
      throw new Error("freestanding: AArch64 external trap relocation site-opcode binding check failed");
    }
  }
}

/**
 * Encode the authoritative flattened stream, enforcing two-base parity (B1=0x02000000, B2=0x42000000+leaf_align)
 * on closed builds and 1-to-1 relocation/site-opcode binding on external trap builds.
 * Returns `(list code-bytes trelocs r4-relocs oob-off-or-nil)`.
 */
// local
function xaFsEncodeAuthoritative(flatIr: unknown, totalSz: unknown, isa: unknown, leafAlign: unknown, hasOob: unknown, trapMode: unknown, trapSym: unknown): unknown {
  const isX64 = al_equal(isa, "x86-64");
  const extP = (al_truthy(hasOob) ? al_bool((!(al_eq(trapMode, sym("inline"))))) : null);
  const oobOff = ((al_truthy(hasOob) && al_eq(trapMode, sym("inline"))) ? totalSz : null);
  const fullIr = (
    (al_truthy(hasOob) && al_eq(trapMode, sym("inline")))
      ? xaAppendFast(
        flatIr,
        (
          al_truthy(isX64)
            ? [[0n, "rt_prim_oob"], [48n, (bytesByte(15n) + bytesByte(11n))]]
            : [[sym("lbl"), "rt_prim_oob"], [sym("brk"), 1n]]
        )
      )
      : flatIr
  );
  const expSz = ((oobOff === null) ? totalSz : al_wrap((totalSz + (al_truthy(isX64) ? 2n : 4n))));
  const b1 = 33554432n;
  const b2 = al_wrap((1107296256n + leafAlign));
  if ((al_truthy(isX64) && (!al_truthy(extP)))) {
    const p1 = xaPass1Loop(fullIr, 0n, b1, new Map());
    const p2 = xaPass1Loop(fullIr, 0n, b2, new Map());
    const c1 = xaObjChunksStr(xaPass2RawLoop(fullIr, 0n, b1, tail(p1), null));
    const c2 = xaObjChunksStr(xaPass2RawLoop(fullIr, 0n, b2, tail(p2), null));
    if ((!(al_equal(c1, c2)))) {
      throw new Error("freestanding: x86-64 two-base position-independence parity mismatch");
    } else if ((!(al_len(c1) === expSz))) {
      throw new Error("freestanding: x86-64 encoded code length diverged from layout");
    } else {
      return [c1, null, null, oobOff];
    }
  } else if ((al_truthy(isX64) && al_truthy(extP))) {
    const p0 = xaPass1Loop(fullIr, 0n, 0n, new Map());
    const er = xaFsX64EncExtLoop(fullIr, 0n, tail(p0), trapSym, null, null, null);
    const c1 = nth(0n, er);
    if ((!(al_len(c1) === expSz))) {
      throw new Error("freestanding: x86-64 external-trap code length diverged from layout");
    } else {
      const _v = xaFsX64VerifyExtRelocs(nth(2n, er), c1, trapSym);
      return [c1, nth(1n, er), nth(2n, er), null];
    }
  } else if (((!al_truthy(isX64)) && (!al_truthy(extP)))) {
    const l1 = xaBeA64LayoutCodeFixpoint(fullIr, 0n, b1);
    const l2 = xaBeA64LayoutCodeFixpoint(fullIr, 0n, b2);
    const _nd = (
      (al_equal(fullIr, nth(2n, l1)) && al_equal(fullIr, nth(2n, l2)))
        ? true
        : (() => { throw new Error("freestanding: AArch64 branch relaxation drifted from verified MIR"); })()
    );
    const c1 = xaObjChunksStr(xaBeA64EncodeLoop(fullIr, 0n, b1, nth(1n, l1), null));
    const c2 = xaObjChunksStr(xaBeA64EncodeLoop(fullIr, 0n, b2, nth(1n, l2), null));
    if ((!(al_equal(c1, c2)))) {
      throw new Error("freestanding: AArch64 two-base position-independence parity mismatch");
    } else if ((!(al_len(c1) === expSz))) {
      throw new Error("freestanding: AArch64 encoded code length diverged from layout");
    } else {
      return [c1, null, null, oobOff];
    }
  } else {
    const l0 = xaBeA64LayoutCodeFixpoint(fullIr, 0n, 0n);
    const _nd = (
      al_equal(fullIr, nth(2n, l0))
        ? true
        : (() => { throw new Error("freestanding: AArch64 external-trap branch relaxation drifted from verified MIR"); })()
    );
    const er = xaFsA64EncExtLoop(fullIr, 0n, nth(1n, l0), trapSym, null, null, null);
    const c1 = nth(0n, er);
    if ((!(al_len(c1) === expSz))) {
      throw new Error("freestanding: AArch64 external-trap code length diverged from layout");
    } else {
      const _v = xaFsA64VerifyExtRelocs(nth(2n, er), c1, trapSym);
      return [c1, nth(1n, er), nth(2n, er), null];
    }
  }
}

/** Encode an arbitrary-precision unsigned 64-bit integer as 8 little-endian bytes. */
// local
function xaFsU64LeLoop(v: unknown, k: unknown, acc: unknown): unknown {
  if ((k <= 0n)) {
    return bytesConcat(reverse(acc));
  } else {
    return xaFsU64LeLoop(al_div(v, 256n), al_wrap((k - 1n)), cons(bytesByte(al_mod(v, 256n)), acc));
  }
}

/** Return the 8-byte little-endian binary string encoding of unsigned 64-bit integer `v`. */
// local
function xaFsU64Le(v: unknown): unknown {
  return xaFsU64LeLoop(v, 8n, null);
}

/** Return the 2-byte little-endian binary string encoding of unsigned 16-bit integer `v`. */
// local
function xaFsU16Le(v: unknown): unknown {
  return (bytesByte((v & 255n)) + bytesByte(((v >> 8n) & 255n)));
}

/** Return a string of `n` zero bytes. */
// local
function xaFsZeros(n: unknown): unknown {
  return xaObjElfZerosStr(n);
}

/** Read little-endian unsigned 16-bit integer from binary string `s` at byte offset `off`. */
// local
function xaFsRdU16Le(s: unknown, off: unknown): unknown {
  return (al_at(s, off) | al_wrap((al_at(s, al_wrap((off + 1n))) << 8n)));
}

/** Read little-endian unsigned 32-bit integer from binary string `s` at byte offset `off`. */
// local
function xaFsRdU32Le(s: unknown, off: unknown): unknown {
  return (xaFsRdU16Le(s, off) | al_wrap((xaFsRdU16Le(s, al_wrap((off + 2n))) << 16n)));
}

/** Read little-endian unsigned 64-bit integer from `s[off..off+8)` as arbitrary-precision int. */
// local
function xaFsRdU64Le(s: unknown, off: unknown): unknown {
  return (xaFsRdU32Le(s, off) + (xaFsRdU32Le(s, al_wrap((off + 4n))) * 4294967296n));
}

/** Read little-endian signed 64-bit integer from `s[off..off+8)`. */
// local
function xaFsRdI64Le(s: unknown, off: unknown): unknown {
  const u = xaFsRdU64Le(s, off);
  if ((u >= 9223372036854775808n)) {
    return (u - 18446744073709551616n);
  } else {
    return u;
  }
}

/** Read NUL-terminated ASCII C string from `s` starting at byte offset `off`. */
// local
function xaFsRdCstrLoop(s: unknown, i: unknown, n: unknown): unknown {
  if (((i >= n) || (al_at(s, i) === 0n))) {
    return i;
  } else {
    return xaFsRdCstrLoop(s, al_wrap((i + 1n)), n);
  }
}

/** Return NUL-terminated string in `s` starting at `off`. */
// local
function xaFsRdCstr(s: unknown, off: unknown): unknown {
  return al_sub(s, off, xaFsRdCstrLoop(s, off, al_len(s)));
}

/** Index ELF64 section headers into map `sec-name -> (cons sh-off sh-size)`. */
// local
function xaFsElfIndexShdrs(bs: unknown, shoff: unknown, shent: unknown, i: unknown, n: unknown, shstrOff: unknown, m: unknown): unknown {
  if ((i >= n)) {
    return m;
  } else {
    const p = al_wrap((shoff + al_wrap((i * shent))));
    const nm = xaFsRdCstr(bs, al_wrap((shstrOff + xaFsRdU32Le(bs, p))));
    const off = xaFsRdU64Le(bs, al_wrap((p + 24n)));
    const sz = xaFsRdU64Le(bs, al_wrap((p + 32n)));
    return xaFsElfIndexShdrs(bs, shoff, shent, al_wrap((i + 1n)), n, shstrOff, mapPut(m, nm, cons(off, sz)));
  }
}

/** Parse every 24-byte `Elf64_Rela` entry from emitted `.rela<sec>` bytes into 4-tuples `(r_offset r_type target_sym r_addend)`. */
// local
function xaFsParseObjRelas(bs: unknown, off: unknown, end: unknown, symOff: unknown, strOff: unknown, acc: unknown): unknown {
  if ((off >= end)) {
    return reverse(acc);
  } else {
    const roff = xaFsRdU64Le(bs, off);
    const rtype = xaFsRdU32Le(bs, al_wrap((off + 8n)));
    const rsym = xaFsRdU32Le(bs, al_wrap((off + 12n)));
    const radd = xaFsRdI64Le(bs, al_wrap((off + 16n)));
    const stName = xaFsRdU32Le(bs, al_wrap((symOff + al_wrap((rsym * 24n)))));
    const tnm = xaFsRdCstr(bs, al_wrap((strOff + stName)));
    return xaFsParseObjRelas(bs, al_wrap((off + 24n)), end, symOff, strOff, cons([roff, rtype, tnm, radd], acc));
  }
}

/** Parse ACTUAL emitted ELF64 `.o` bytes and verify `.rela<sec-name>` 4-tuples and `.text` site opcodes 1-to-1. */
// local
function xaFsVerifyEmittedObjRelas(objBytes: unknown, expectedR4s: unknown, secName: unknown, isX64: unknown, trapSym: unknown): unknown {
  const shoff = xaFsRdU64Le(objBytes, 40n);
  const shent = xaFsRdU16Le(objBytes, 58n);
  const shnum = xaFsRdU16Le(objBytes, 60n);
  const shstrndx = xaFsRdU16Le(objBytes, 62n);
  const shstrOff = xaFsRdU64Le(objBytes, al_wrap((al_wrap((shoff + al_wrap((shstrndx * shent)))) + 24n)));
  const smap = xaFsElfIndexShdrs(objBytes, shoff, shent, 0n, shnum, shstrOff, new Map());
  const tsec = (smap.get(secName) ?? null);
  const rsec = (smap.get((".rela" + secName)) ?? null);
  const symsec = (smap.get(".symtab") ?? null);
  const strsec = (smap.get(".strtab") ?? null);
  const _chk = (
    (pairp(tsec) && pairp(rsec) && pairp(symsec) && pairp(strsec))
      ? true
      : (() => { throw new Error("freestanding: emitted .o missing required section headers for relocation verification"); })()
  );
  const emittedText = al_sub(objBytes, head(tsec), al_wrap((head(tsec) + tail(tsec))));
  const parsedR4s = xaFsParseObjRelas(objBytes, head(rsec), al_wrap((head(rsec) + tail(rsec))), head(symsec), head(strsec), null);
  if ((!(al_equal(parsedR4s, expectedR4s)))) {
    throw new Error("freestanding: emitted .rela section entries diverged from verified MIR trap relocations");
  } else if ((parsedR4s === null)) {
    return objBytes;
  } else {
    if (al_truthy(isX64)) {
      xaFsX64VerifyExtRelocs(parsedR4s, emittedText, trapSym);
    } else {
      xaFsA64VerifyExtRelocs(parsedR4s, emittedText, trapSym);
    }
    return objBytes;
  }
}

/** Build `ET_REL` `.o` bytes via `xa-obj-elf-emit` and verify emitted `.rela<sec-name>` bytes 1-to-1 against `r4s`. */
// local
function xaFsBuildObj(isa: unknown, codeBytes: unknown, trelocs: unknown, r4s: unknown, oobOff: unknown, hasOob: unknown, trapMode: unknown, trapSym: unknown, layout: unknown, secName: unknown, leafAlign: unknown): unknown {
  const isX64 = al_equal(isa, "x86-64");
  const gdefs = xaFsLayoutToGdefs(layout, null);
  const exM = xaFsLayoutToSzmap(layout, new Map());
  const oobSz = (al_truthy(isX64) ? 2n : 4n);
  const ldefs = (
    (oobOff === null)
      ? null
      : [xaObjMkSym("rt_prim_oob", sym("text"), oobOff, oobSz, sym("func"))]
  );
  const exM1 = ((oobOff === null) ? exM : mapPut(exM, "rt_prim_oob", oobSz));
  const exts = ((al_truthy(hasOob) && (!(al_eq(trapMode, sym("inline"))))) ? [trapSym] : null);
  const bundle = xaAppendFast(
    xaObjMkBundle(
      isa,
      "none",
      "elf64",
      null,
      "",
      0n,
      0n,
      codeBytes,
      "",
      0n,
      trelocs,
      null,
      ldefs,
      gdefs,
      exts
    ),
    [[secName, leafAlign, exM1]]
  );
  const objBytes = xaObjElfEmit(bundle);
  return xaFsVerifyEmittedObjRelas(objBytes, r4s, secName, isX64, trapSym);
}

/** Convert freestanding layout list into `xa-obj-mk-sym` global definitions. */
// local
function xaFsLayoutToGdefs(lay: unknown, acc: unknown): unknown {
  if ((lay === null)) {
    return reverse(acc);
  } else {
    const e = head(lay);
    return xaFsLayoutToGdefs(tail(lay), cons(xaObjMkSym(nth(2n, e), sym("text"), nth(3n, e), nth(4n, e), sym("func")), acc));
  }
}

/** Convert freestanding layout list into `emitted-sym -> exact-size` map. */
// local
function xaFsLayoutToSzmap(lay: unknown, m: unknown): unknown {
  if ((lay === null)) {
    return m;
  } else {
    const e = head(lay);
    return xaFsLayoutToSzmap(tail(lay), mapPut(m, nth(2n, e), nth(4n, e)));
  }
}

/** Lookup `--entry` leaf's byte offset in `layout`, defaulting to the first leaf; fails closed if missing. */
// local
function xaFsFindEntryOff(entryOpt: unknown, lay: unknown): unknown {
  if ((entryOpt === null)) {
    return nth(3n, head(lay));
  } else {
    return xaFsFindEntryLoop(entryOpt, lay);
  }
}

/** Linear search for leaf raw name `nm` in `layout`, returning its byte offset or raising an error. */
// local
function xaFsFindEntryLoop(nm: unknown, lay: unknown): unknown {
  if ((lay === null)) {
    throw new Error(("freestanding: --entry leaf not found: " + nm));
  } else if (al_equal(nth(0n, head(lay)), nm)) {
    return nth(3n, head(lay));
  } else {
    return xaFsFindEntryLoop(nm, tail(lay));
  }
}

/** Validate full mapped-span 48-bit canonical VA (`--base-addr`) and PA (`--phys-addr`) for `--out-elf`; returns `(base . phys)`. */
// local
function xaFsValidateElfAddrs(baseOpt: unknown, physOpt: unknown, codeLen: unknown, isX64: unknown): unknown {
  if ((codeLen <= 0n)) {
    throw new Error("freestanding: --out-elf requires non-empty code");
  } else {
    const base = (
      (baseOpt === null)
        ? (al_truthy(isX64) ? 33554432n : 1107296256n)
        : xaFsParseU64(baseOpt, "--base-addr")
    );
    const mapLen = (al_div((codeLen + 4095n), 4096n) * 4096n);
    const u64Max = 18446744073709551615n;
    const lowMax = (al_truthy(isX64) ? 140737488355327n : 281474976710655n);
    const hiMin = (al_truthy(isX64) ? 18446603336221196288n : 18446462598732840960n);
    const _b0 = (
      ((base >= 4096n) && (al_mod(base, 4096n) === 0n))
        ? true
        : (() => { throw new Error("freestanding: --base-addr must be >= 4096 and page-aligned (4096)"); })()
    );
    const endIncl = (base + (mapLen - 1n));
    const _ov = (
      (endIncl <= u64Max)
        ? true
        : (() => { throw new Error("freestanding: --base-addr + mapped span overflows u64"); })()
    );
    const inLow = (al_bool((base >= 4096n)) && al_bool((endIncl <= lowMax)));
    const inHi = (al_bool((base >= hiMin)) && al_bool((endIncl <= u64Max)));
    const _can = (
      (al_truthy(inLow) || al_truthy(inHi))
        ? true
        : (() => { throw new Error("freestanding: --base-addr mapped span crosses noncanonical 48-bit VA hole"); })()
    );
    const _preq = (
      (al_truthy(inHi) && (physOpt === null))
        ? (() => { throw new Error("freestanding: --phys-addr is required when --base-addr is in the high VA half"); })()
        : true
    );
    const phys = ((physOpt === null) ? base : xaFsParseU64(physOpt, "--phys-addr"));
    const pend = (phys + (mapLen - 1n));
    const _pok = (
      ((phys >= 4096n) && (al_mod(phys, 4096n) === 0n) && (pend <= lowMax))
        ? true
        : (() => { throw new Error("freestanding: --phys-addr must be page-aligned within low canonical physical range"); })()
    );
    return cons(base, phys);
  }
}

/** Build one 24-byte Elf64_Sym entry as a binary string. */
// local
function xaFsElfSym24(nameOff: unknown, info: unknown, shndx: unknown, val: unknown, sz: unknown): unknown {
  return bytesConcat([bytesU32(nameOff), bytesByte(info), bytesByte(0n), xaFsU16Le(shndx), xaFsU64Le(val), xaFsU64Le(sz)]);
}

/** Build one 64-byte Elf64_Shdr entry as a binary string. */
// local
function xaFsElfShdr64(shName: unknown, shType: unknown, shFlags: unknown, shAddr: unknown, shOff: unknown, shSz: unknown, shLink: unknown, shInfo: unknown, shAlign: unknown, shEntsz: unknown): unknown {
  return bytesConcat(
    [
      bytesU32(shName),
      bytesU32(shType),
      xaFsU64Le(shFlags),
      xaFsU64Le(shAddr),
      xaFsU64Le(shOff),
      xaFsU64Le(shSz),
      bytesU32(shLink),
      bytesU32(shInfo),
      xaFsU64Le(shAlign),
      xaFsU64Le(shEntsz)
    ]
  );
}

/** Append global leaf symbols into `sym-acc` and `str-acc` for `--out-elf`. */
// local
function xaFsElfExecGlobs(lay: unknown, base: unknown, strOff: unknown, symAcc: unknown, strAcc: unknown): unknown {
  if ((lay === null)) {
    return cons(bytesConcat(reverse(symAcc)), bytesConcat(reverse(strAcc)));
  } else {
    const e = head(lay);
    const nm = nth(2n, e);
    const va = (base + nth(3n, e));
    const sz = nth(4n, e);
    return xaFsElfExecGlobs(tail(lay), base, al_wrap((strOff + al_wrap((al_len(nm) + 1n)))), cons(xaFsElfSym24(strOff, 18n, 1n, va, sz), symAcc), cons((nm + bytesByte(0n)), strAcc));
  }
}

/** Emit standalone zero-libc strict-W^X 5-section `ET_EXEC` callable leaf container (`--out-elf`). */
// local
function xaFsBuildElf(isX64: unknown, codeBytes: unknown, layout: unknown, oobOff: unknown, leafAlign: unknown, base: unknown, phys: unknown, entryOff: unknown): unknown {
  const codeLen = al_len(codeBytes);
  const eMachine = (al_truthy(isX64) ? 62n : 183n);
  const entryVa = (base + entryOff);
  const oobSz = (al_truthy(isX64) ? 2n : 4n);
  const s0 = [xaFsElfSym24(0n, 0n, 0n, 0n, 0n), xaFsElfSym24(0n, 3n, 1n, base, 0n)];
  const hasLo = al_bool((!(oobOff === null)));
  const firstGlob = (al_truthy(hasLo) ? 3n : 2n);
  const str0 = (al_truthy(hasLo) ? [("rt_prim_oob" + bytesByte(0n)), bytesByte(0n)] : [bytesByte(0n)]);
  const s1 = (
    al_truthy(hasLo)
      ? cons(xaFsElfSym24(1n, 2n, 1n, (base + oobOff), oobSz), reverse(s0))
      : reverse(s0)
  );
  const strOff0 = (al_truthy(hasLo) ? 13n : 1n);
  const gs = xaFsElfExecGlobs(layout, base, strOff0, s1, str0);
  const symStr = head(gs);
  const strStr = tail(gs);
  const shstr = bytesConcat(
    [
      bytesByte(0n),
      ".text",
      bytesByte(0n),
      ".symtab",
      bytesByte(0n),
      ".strtab",
      bytesByte(0n),
      ".shstrtab",
      bytesByte(0n)
    ]
  );
  const textOff = 4096n;
  const symOff = xaObjElfAlign(al_wrap((textOff + codeLen)), 8n);
  const padSym = al_wrap((symOff - al_wrap((textOff + codeLen))));
  const strOff = al_wrap((symOff + al_len(symStr)));
  const shstrOff = al_wrap((strOff + al_len(strStr)));
  const shdrOff = xaObjElfAlign(al_wrap((shstrOff + al_len(shstr))), 8n);
  const padShdr = al_wrap((shdrOff - al_wrap((shstrOff + al_len(shstr)))));
  const ehdr = bytesConcat(
    [
      bytesByte(127n),
      "ELF",
      bytesByte(2n),
      bytesByte(1n),
      bytesByte(1n),
      bytesByte(0n),
      xaFsU64Le(0n),
      xaFsU16Le(2n),
      xaFsU16Le(eMachine),
      bytesU32(1n),
      xaFsU64Le(entryVa),
      xaFsU64Le(64n),
      xaFsU64Le(shdrOff),
      bytesU32(0n),
      xaFsU16Le(64n),
      xaFsU16Le(56n),
      xaFsU16Le(1n),
      xaFsU16Le(64n),
      xaFsU16Le(5n),
      xaFsU16Le(4n)
    ]
  );
  const phdr = bytesConcat(
    [
      bytesU32(1n),
      bytesU32(5n),
      xaFsU64Le(textOff),
      xaFsU64Le(base),
      xaFsU64Le(phys),
      xaFsU64Le(codeLen),
      xaFsU64Le(codeLen),
      xaFsU64Le(4096n)
    ]
  );
  const shdrs = bytesConcat(
    [
      xaFsElfShdr64(0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n),
      xaFsElfShdr64(1n, 1n, 6n, base, textOff, codeLen, 0n, 0n, leafAlign, 0n),
      xaFsElfShdr64(7n, 2n, 0n, 0n, symOff, al_len(symStr), 3n, firstGlob, 8n, 24n),
      xaFsElfShdr64(15n, 3n, 0n, 0n, strOff, al_len(strStr), 0n, 0n, 1n, 0n),
      xaFsElfShdr64(23n, 3n, 0n, 0n, shstrOff, al_len(shstr), 0n, 0n, 1n, 0n)
    ]
  );
  return bytesConcat(
    [
      ehdr,
      phdr,
      xaFsZeros(al_wrap((textOff - 120n))),
      codeBytes,
      xaFsZeros(padSym),
      symStr,
      strStr,
      shstr,
      xaFsZeros(padShdr),
      shdrs
    ]
  );
}

/** True when string `s` appears in string list `xs`. */
// local
function xaFsStrInP(s: unknown, xs: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if (al_equal(s, head(xs))) {
    return true;
  } else {
    return xaFsStrInP(s, tail(xs));
  }
}

/** True when `s` is a C99 or C++20 reserved keyword. */
// local
function xaFsCKeywordP(s: unknown): unknown {
  return xaFsStrInP(s, [
    "alignas",
    "alignof",
    "and",
    "and_eq",
    "asm",
    "auto",
    "bitand",
    "bitor",
    "bool",
    "break",
    "case",
    "catch",
    "char",
    "char8_t",
    "char16_t",
    "char32_t",
    "class",
    "compl",
    "concept",
    "const",
    "consteval",
    "constexpr",
    "constinit",
    "const_cast",
    "continue",
    "co_await",
    "co_return",
    "co_yield",
    "decltype",
    "default",
    "delete",
    "do",
    "double",
    "dynamic_cast",
    "else",
    "enum",
    "explicit",
    "export",
    "extern",
    "false",
    "float",
    "for",
    "friend",
    "goto",
    "if",
    "inline",
    "int",
    "long",
    "mutable",
    "namespace",
    "new",
    "noexcept",
    "not",
    "not_eq",
    "nullptr",
    "operator",
    "or",
    "or_eq",
    "private",
    "protected",
    "public",
    "register",
    "reinterpret_cast",
    "requires",
    "restrict",
    "return",
    "short",
    "signed",
    "sizeof",
    "static",
    "static_assert",
    "static_cast",
    "struct",
    "switch",
    "template",
    "this",
    "thread_local",
    "throw",
    "true",
    "try",
    "typedef",
    "typeid",
    "typename",
    "union",
    "unsigned",
    "using",
    "virtual",
    "void",
    "volatile",
    "wchar_t",
    "while",
    "xor",
    "xor_eq",
    "typeof",
    "typeof_unqual",
    "_Bool",
    "_Complex",
    "_Imaginary"
  ]);
}

/** True when `s` collides with a standard `<stdint.h>` typedef or macro name. */
// local
function xaFsStdintIdentP(s: unknown): unknown {
  return xaFsStrInP(s, [
    "int8_t",
    "int16_t",
    "int32_t",
    "int64_t",
    "uint8_t",
    "uint16_t",
    "uint32_t",
    "uint64_t",
    "intptr_t",
    "uintptr_t",
    "intmax_t",
    "uintmax_t",
    "int_least8_t",
    "int_least16_t",
    "int_least32_t",
    "int_least64_t",
    "uint_least8_t",
    "uint_least16_t",
    "uint_least32_t",
    "uint_least64_t",
    "int_fast8_t",
    "int_fast16_t",
    "int_fast32_t",
    "int_fast64_t",
    "uint_fast8_t",
    "uint_fast16_t",
    "uint_fast32_t",
    "uint_fast64_t",
    "INT8_MIN",
    "INT16_MIN",
    "INT32_MIN",
    "INT64_MIN",
    "INT8_MAX",
    "INT16_MAX",
    "INT32_MAX",
    "INT64_MAX",
    "UINT8_MAX",
    "UINT16_MAX",
    "UINT32_MAX",
    "UINT64_MAX",
    "INT_LEAST8_MIN",
    "INT_LEAST16_MIN",
    "INT_LEAST32_MIN",
    "INT_LEAST64_MIN",
    "INT_LEAST8_MAX",
    "INT_LEAST16_MAX",
    "INT_LEAST32_MAX",
    "INT_LEAST64_MAX",
    "UINT_LEAST8_MAX",
    "UINT_LEAST16_MAX",
    "UINT_LEAST32_MAX",
    "UINT_LEAST64_MAX",
    "INT_FAST8_MIN",
    "INT_FAST16_MIN",
    "INT_FAST32_MIN",
    "INT_FAST64_MIN",
    "INT_FAST8_MAX",
    "INT_FAST16_MAX",
    "INT_FAST32_MAX",
    "INT_FAST64_MAX",
    "UINT_FAST8_MAX",
    "UINT_FAST16_MAX",
    "UINT_FAST32_MAX",
    "UINT_FAST64_MAX",
    "INTPTR_MIN",
    "INTPTR_MAX",
    "UINTPTR_MAX",
    "INTMAX_MIN",
    "INTMAX_MAX",
    "UINTMAX_MAX",
    "PTRDIFF_MIN",
    "PTRDIFF_MAX",
    "SIZE_MAX",
    "WCHAR_MIN",
    "WCHAR_MAX",
    "WINT_MIN",
    "WINT_MAX",
    "SIG_ATOMIC_MIN",
    "SIG_ATOMIC_MAX",
    "INT8_C",
    "INT16_C",
    "INT32_C",
    "INT64_C",
    "UINT8_C",
    "UINT16_C",
    "UINT32_C",
    "UINT64_C",
    "INTMAX_C",
    "UINTMAX_C"
  ]);
}

/** Convert ASCII lowercase letters in `s` to uppercase for case-insensitive macro/header collision checks. */
// local
function xaFsUpcaseLoop(s: unknown, i: unknown, n: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return bytesConcat(reverse(acc));
  } else {
    const c = al_at(s, i);
    return xaFsUpcaseLoop(s, al_wrap((i + 1n)), n, cons(bytesByte((((c >= 97n) && (c <= 122n)) ? al_wrap((c - 32n)) : c)), acc));
  }
}

/** Return ASCII-uppercased copy of string `s`. */
// local
function xaFsUpcase(s: unknown): unknown {
  return xaFsUpcaseLoop(s, 0n, al_len(s), null);
}

/** Validate a C99+C++20 freestanding header identifier: `[A-Za-z][A-Za-z0-9_]*`, no leading `_`, no `__`, no keyword/`stdint.h`. */
// local
function xaFsCheckCIdent(s: unknown, ctx: unknown): unknown {
  if (((!stringp(s)) ||
    (al_len(s) === 0n) ||
    (!(al_truthy(xaFsAlphaP(al_at(s, 0n))))) ||
    (!(al_truthy(xaFsCharsOkLoop(s, 0n, al_len(s), sym("cident"))))))) {
    throw new Error(("freestanding --emit-header: invalid C/C++ identifier for " + (ctx + (": " + al_str(s)))));
  } else if ((stringFind(s, "__", 0n) >= 0n)) {
    throw new Error(("freestanding --emit-header: reserved '__' identifier forbidden for " + (ctx + (": " + s))));
  } else if (al_truthy(xaFsCKeywordP(s))) {
    throw new Error(("freestanding --emit-header: C99/C++20 keyword forbidden for " + (ctx + (": " + s))));
  } else if ((al_truthy(xaFsStdintIdentP(s)) || al_truthy(xaFsStdintIdentP(xaFsUpcase(s))))) {
    throw new Error(("freestanding --emit-header: <stdint.h> identifier collision for " + (ctx + (": " + s))));
  } else {
    return s;
  }
}

/** Sanitize header basename into an uppercase single-underscore guard token (never containing `__`). */
// local
function xaFsGuardTokLoop(s: unknown, i: unknown, n: unknown, prevUs: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    const r = bytesConcat(reverse(acc));
    if ((al_len(r) === 0n)) {
      return "HEADER";
    } else {
      return r;
    }
  } else {
    const c = al_at(s, i);
    const u = (((c >= 97n) && (c <= 122n)) ? al_wrap((c - 32n)) : ((((c >= 65n) && (c <= 90n)) || ((c >= 48n) && (c <= 57n))) ? c : 95n));
    if ((u === 95n)) {
      if ((al_truthy(prevUs) || (acc === null))) {
        return xaFsGuardTokLoop(s, al_wrap((i + 1n)), n, true, acc);
      } else {
        return xaFsGuardTokLoop(s, al_wrap((i + 1n)), n, true, cons("_", acc));
      }
    } else {
      return xaFsGuardTokLoop(s, al_wrap((i + 1n)), n, null, cons(bytesByte(u), acc));
    }
  }
}

/** Derive header include guard `ALIEN_S_<GUARD>_H` from header output path `hdr-path`. */
// local
function xaFsHeaderGuard(hdrPath: unknown): unknown {
  const sl = xaFsLastSlash(hdrPath, 0n, -1n);
  const base = ((sl < 0n) ? hdrPath : al_sub(hdrPath, al_wrap((sl + 1n)), al_len(hdrPath)));
  const raw = xaFsGuardTokLoop(base, 0n, al_len(base), null, null);
  const trim = (
    ((al_len(raw) > 0n) && (al_at(raw, al_wrap((al_len(raw) - 1n))) === 95n))
      ? al_sub(raw, 0n, al_wrap((al_len(raw) - 1n)))
      : raw
  );
  return ("ALIEN_S_" + (((al_len(trim) === 0n) ? "MOD" : trim) + "_H"));
}

/** Emit `#define <STRUCT>_OFF_<FIELD> <O>` lines for one struct's fields, registering every macro in `macro-m`. */
// local
function xaFsHdrFields(snm: unknown, fields: unknown, macroM: unknown, linesAcc: unknown): unknown {
  if ((fields === null)) {
    return cons(macroM, linesAcc);
  } else {
    const fd = head(fields);
    const fnm = nth(0n, fd);
    const off = nth(1n, fd);
    const mnm = (snm + ("_OFF_" + fnm));
    const uk = xaFsUpcase(mnm);
    const _ok = xaFsCheckCIdent(mnm, "struct field macro");
    const _dup = (
      macroM.has(uk)
        ? (() => { throw new Error(("freestanding --emit-header: duplicate macro identifier " + mnm)); })()
        : true
    );
    return xaFsHdrFields(snm, tail(fields), mapPut(macroM, uk, true), cons(bytesConcat(["#define ", mnm, " ", al_str(off), "\n"]), linesAcc));
  }
}

/** Emit all struct `#define` blocks, returning `(cons macro-m lines-rev)`. */
// local
function xaFsHdrStructs(structs: unknown, macroM: unknown, linesAcc: unknown): unknown {
  if ((structs === null)) {
    return cons(macroM, linesAcc);
  } else {
    const st = head(structs);
    const snm = nth(0n, st);
    const sz = nth(1n, st);
    const fields = nth(2n, st);
    const szm = (snm + "_SIZEOF");
    const uk = xaFsUpcase(szm);
    const _ok = xaFsCheckCIdent(szm, "struct sizeof macro");
    const _dup = (
      macroM.has(uk)
        ? (() => { throw new Error(("freestanding --emit-header: duplicate macro identifier " + szm)); })()
        : true
    );
    const fr = xaFsHdrFields(snm, fields, mapPut(macroM, uk, true), cons(bytesConcat(["#define ", szm, " ", al_str(sz), "\n"]), linesAcc));
    return xaFsHdrStructs(tail(structs), head(fr), cons("\n", tail(fr)));
  }
}

/** Build flattened C parameter list for one leaf, rejecting invalid/reserved/duplicate/macro-colliding parameter names. */
// local
function xaFsHdrParams(ps: unknown, fnNm: unknown, macroM: unknown, seenP: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    if ((acc === null)) {
      return "void";
    } else {
      return xaFsJoin(reverse(acc), ", ", null);
    }
  } else {
    const p = head(ps);
    const pnm = nth(0n, p);
    const pk = nth(1n, p);
    if (al_eq(pk, sym("i64"))) {
      const _ok = xaFsCheckCIdent(pnm, ("parameter of " + fnNm));
      const uk = xaFsUpcase(pnm);
      const _dup = (
        (seenP.has(uk) || macroM.has(uk))
          ? (() => { throw new Error(("freestanding --emit-header: parameter name collision: " + pnm)); })()
          : true
      );
      return xaFsHdrParams(tail(ps), fnNm, macroM, mapPut(seenP, uk, true), cons(("int64_t " + pnm), acc));
    } else {
      const bnm = (pnm + "_base");
      const lnm = (pnm + "_len");
      const ub = xaFsUpcase(bnm);
      const ul = xaFsUpcase(lnm);
      const _ok1 = xaFsCheckCIdent(bnm, ("slice base param of " + fnNm));
      const _ok2 = xaFsCheckCIdent(lnm, ("slice len param of " + fnNm));
      const _d1 = (
        (seenP.has(ub) || macroM.has(ub) || seenP.has(ul) || macroM.has(ul) || al_equal(ub, ul))
          ? (() => { throw new Error(("freestanding --emit-header: slice parameter collision for " + pnm)); })()
          : true
      );
      const ptyp = (al_eq(pk, sym("slice-mut")) ? "uint8_t *" : "const uint8_t *");
      return xaFsHdrParams(tail(ps), fnNm, macroM, mapPut(mapPut(seenP, ub, true), ul, true), cons(("int64_t " + lnm), cons((ptyp + bnm), acc)));
    }
  }
}

/** Collect uppercased exported leaf function names into `m` for pairwise parameter-vs-function header collision checks. */
// local
function xaFsHdrFnSet(leaves: unknown, m: unknown): unknown {
  if ((leaves === null)) {
    return m;
  } else {
    return xaFsHdrFnSet(tail(leaves), mapPut(m, xaFsUpcase(nth(1n, head(leaves))), true));
  }
}

/** Emit C prototypes for all exported leaves, enforcing pairwise collision rejection across macros, functions, and params. */
// local
function xaFsHdrProtos(leaves: unknown, macroM: unknown, allFnM: unknown, globM: unknown, linesAcc: unknown): unknown {
  if ((leaves === null)) {
    return reverse(linesAcc);
  } else {
    const lf = head(leaves);
    const emit = nth(1n, lf);
    const ps = nth(2n, lf);
    const _ok = xaFsCheckCIdent(emit, "exported leaf function");
    const uk = xaFsUpcase(emit);
    const _dup = (
      (macroM.has(uk) || globM.has(uk))
        ? (() => { throw new Error(("freestanding --emit-header: identifier collision with " + emit)); })()
        : true
    );
    const pstr = xaFsHdrParams(ps, emit, allFnM, new Map(), null);
    return xaFsHdrProtos(tail(leaves), macroM, allFnM, mapPut(globM, uk, true), cons(bytesConcat(["int64_t ", emit, "(", pstr, ");\n"]), linesAcc));
  }
}

/** Build complete freestanding C99+C++20 `extern "C"` header text (`#include <stdint.h>` only). */
// local
function xaFsBuildHeader(hdrPath: unknown, structs: unknown, leaves: unknown): unknown {
  const guard = xaFsCheckCIdent(xaFsHeaderGuard(hdrPath), "header guard");
  const sr = xaFsHdrStructs(structs, mapPut(new Map(), xaFsUpcase(guard), true), null);
  const macroM = head(sr);
  const structLines = reverse(tail(sr));
  const allFnM = xaFsHdrFnSet(leaves, macroM);
  const protoLines = xaFsHdrProtos(leaves, macroM, allFnM, macroM, null);
  return bytesConcat(
    xaAppendFast(
      [
        "#ifndef ",
        guard,
        "\n#define ",
        guard,
        "\n\n#include <stdint.h>\n\n",
        "#ifdef __cplusplus\nextern \"C\" {\n#endif\n\n"
      ],
      xaAppendFast(
        structLines,
        xaAppendFast(protoLines, ["\n#ifdef __cplusplus\n}\n#endif\n\n#endif /* ", guard, " */\n"])
      )
    )
  );
}

/** Format leaf entries for S-expression `--emit-symmap`. */
// local
function xaFsSymmapLeavesSexp(lay: unknown, codeBytes: unknown, acc: unknown): unknown {
  if ((lay === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const e = head(lay);
    const raw = nth(0n, e);
    const mir = nth(1n, e);
    const emit = nth(2n, e);
    const off = nth(3n, e);
    const sz = nth(4n, e);
    const aw = nth(5n, e);
    const isr = nth(6n, e);
    const priv = nth(7n, e);
    const h = xaXifSha256Hex(al_sub(codeBytes, off, al_wrap((off + sz))));
    const line = ("    (leaf (name " + (xaIrSexpEsc(raw) + (") (mir " + (xaIrSexpEsc(mir) + (") (symbol " + (xaIrSexpEsc(emit) + (") (offset " + (al_str(off) + (") (size " + (al_str(sz) + (") (abi-words " + (al_str(aw) + (") (isr " + ((al_truthy(isr) ? "t" : "nil") + (") (priv " + ((al_truthy(priv) ? "t" : "nil") + (") (sha256 " + (xaIrSexpEsc(h) + "))\n"))))))))))))))))));
    return xaFsSymmapLeavesSexp(tail(lay), codeBytes, cons(line, acc));
  }
}

/** Format 4-tuple relocation entries for S-expression `--emit-symmap`. */
// local
function xaFsSymmapRelocsSexp(r4s: unknown, acc: unknown): unknown {
  if ((r4s === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const r = head(r4s);
    return xaFsSymmapRelocsSexp(tail(r4s), cons(
      ("    (" + (al_str(nth(0n, r)) + (" " + (al_str(nth(1n, r)) + (" " + (xaIrSexpEsc(nth(2n, r)) + (" " + (al_str(nth(3n, r)) + ")\n")))))))),
      acc
    ));
  }
}

/** Format leaf entries for JSON `--emit-symmap`. */
// local
function xaFsSymmapLeavesJson(lay: unknown, codeBytes: unknown, acc: unknown): unknown {
  if ((lay === null)) {
    return xaFsJoin(reverse(acc), ",\n", null);
  } else {
    const e = head(lay);
    const raw = nth(0n, e);
    const mir = nth(1n, e);
    const emit = nth(2n, e);
    const off = nth(3n, e);
    const sz = nth(4n, e);
    const aw = nth(5n, e);
    const isr = nth(6n, e);
    const priv = nth(7n, e);
    const h = xaXifSha256Hex(al_sub(codeBytes, off, al_wrap((off + sz))));
    const obj = bytesConcat(
      [
        "    {\"name\": ",
        xaIrSexpEsc(raw),
        ", \"mir\": ",
        xaIrSexpEsc(mir),
        ", \"symbol\": ",
        xaIrSexpEsc(emit),
        ", \"offset\": ",
        al_str(off),
        ", \"size\": ",
        al_str(sz),
        ", \"abi_words\": ",
        al_str(aw),
        ", \"isr\": ",
        (al_truthy(isr) ? "true" : "false"),
        ", \"priv\": ",
        (al_truthy(priv) ? "true" : "false"),
        ", \"sha256\": ",
        xaIrSexpEsc(h),
        "}"
      ]
    );
    return xaFsSymmapLeavesJson(tail(lay), codeBytes, cons(obj, acc));
  }
}

/** Format 4-tuple relocation entries for JSON `--emit-symmap`. */
// local
function xaFsSymmapRelocsJson(r4s: unknown, acc: unknown): unknown {
  if ((r4s === null)) {
    return xaFsJoin(reverse(acc), ",\n", null);
  } else {
    const r = head(r4s);
    return xaFsSymmapRelocsJson(tail(r4s), cons(
      ("    {\"r_offset\": " + (al_str(nth(0n, r)) + (", \"r_type\": " + (al_str(nth(1n, r)) + (", \"target_sym\": " + (xaIrSexpEsc(nth(2n, r)) + (", \"r_addend\": " + (al_str(nth(3n, r)) + "}")))))))),
      acc
    ));
  }
}

/** Emit deterministic symbol/layout/relocation/SHA-256 manifest in S-expression or JSON (`.json`). */
// local
function xaFsBuildSymmap(path: unknown, tgtName: unknown, isa: unknown, secName: unknown, leafAlign: unknown, codeBytes: unknown, hasOob: unknown, trapMode: unknown, trapSym: unknown, oobOff: unknown, lay: unknown, r4s: unknown): unknown {
  const codeSha = xaXifSha256Hex(codeBytes);
  const tmStr = (al_eq(trapMode, sym("inline")) ? "inline" : (al_eq(trapMode, sym("extern")) ? "extern" : "sym"));
  const tsym = (al_truthy(hasOob) ? trapSym : null);
  if (al_truthy(xaFsSfxP(path, ".json"))) {
    return bytesConcat(
      [
        "{\n  \"target\": ",
        xaIrSexpEsc(tgtName),
        ",\n",
        "  \"isa\": ",
        xaIrSexpEsc(isa),
        ",\n",
        "  \"section\": ",
        xaIrSexpEsc(secName),
        ",\n",
        "  \"leaf_align\": ",
        al_str(leafAlign),
        ",\n",
        "  \"code_size\": ",
        al_str(al_len(codeBytes)),
        ",\n",
        "  \"code_sha256\": ",
        xaIrSexpEsc(codeSha),
        ",\n",
        "  \"trap_mode\": ",
        xaIrSexpEsc(tmStr),
        ",\n",
        "  \"trap_symbol\": ",
        ((tsym === null) ? "null" : xaIrSexpEsc(tsym)),
        ",\n",
        "  \"trap_offset\": ",
        ((oobOff === null) ? "null" : al_str(oobOff)),
        ",\n",
        "  \"leaves\": [\n",
        xaFsSymmapLeavesJson(lay, codeBytes, null),
        "\n  ],\n",
        "  \"relocations\": [\n",
        xaFsSymmapRelocsJson(r4s, null),
        "\n  ]\n}\n"
      ]
    );
  } else {
    return bytesConcat(
      [
        "(alien-s-symmap\n",
        "  (target ",
        xaIrSexpEsc(tgtName),
        ")\n",
        "  (isa ",
        xaIrSexpEsc(isa),
        ")\n",
        "  (section ",
        xaIrSexpEsc(secName),
        ")\n",
        "  (leaf-align ",
        al_str(leafAlign),
        ")\n",
        "  (code-size ",
        al_str(al_len(codeBytes)),
        ")\n",
        "  (code-sha256 ",
        xaIrSexpEsc(codeSha),
        ")\n",
        "  (trap-mode ",
        xaIrSexpEsc(tmStr),
        ")\n",
        "  (trap-symbol ",
        ((tsym === null) ? "nil" : xaIrSexpEsc(tsym)),
        ")\n",
        "  (trap-offset ",
        ((oobOff === null) ? "nil" : al_str(oobOff)),
        ")\n",
        "  (leaves\n",
        xaFsSymmapLeavesSexp(lay, codeBytes, null),
        "  )\n",
        "  (relocations\n",
        xaFsSymmapRelocsSexp(r4s, null),
        "  ))\n"
      ]
    );
  }
}

/** Relabel x86-64 leaf entry `(0 nm)`, tail-call `(7 nm)`, and intra-module call `(9 nm)` to `xfn:<nm>` for canonical `--emit-mir`. */
// local
function xaFsMirX64Relabel(ir: unknown, leafSet: unknown, acc: unknown): unknown {
  if ((ir === null)) {
    return reverse(acc);
  } else {
    const ins = head(ir);
    const op = head(ins);
    const ins1 = (
      (((op === 0n) || (op === 7n) || (op === 9n)) &&
        stringp(nth(1n, ins)) &&
        leafSet.has(nth(1n, ins)))
        ? cons(op, cons(("xfn:" + nth(1n, ins)), tail(tail(ins))))
        : ins
    );
    return xaFsMirX64Relabel(tail(ir), leafSet, cons(ins1, acc));
  }
}

/** Compute AArch64 stack frame size in bytes from prologue `stp-pre` and `sub-i sp, sp, imm`. */
// local
function xaFsA64FrameBytes(ir: unknown, acc: unknown): unknown {
  if ((ir === null)) {
    return acc;
  } else {
    const ins = head(ir);
    const op = head(ins);
    if ((al_eq(op, sym("lbl")) || al_eq(op, sym("mov-rr")))) {
      return xaFsA64FrameBytes(tail(ir), acc);
    } else if ((al_eq(op, sym("stp-pre")) && (nth(3n, ins) === 31n) && (nth(4n, ins) < 0n))) {
      return xaFsA64FrameBytes(tail(ir), al_wrap((acc + al_wrap((al_wrap((0n - nth(4n, ins))) * 8n)))));
    } else if ((al_eq(op, sym("sub-i")) && (nth(1n, ins) === 31n) && (nth(2n, ins) === 31n))) {
      return xaFsA64FrameBytes(tail(ir), al_wrap((acc + nth(3n, ins))));
    } else {
      return acc;
    }
  }
}

/** Serialize x86-64 per-leaf canonical MIR entries for `(xa-air-mir-dump "x64-alien-s" nil nil (...))`. */
// local
function xaFsMirX64Entries(prepped: unknown, leaves: unknown, leafSet: unknown, acc: unknown): unknown {
  if ((prepped === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const ir = xaFsMirX64Relabel(tail(head(prepped)), leafSet, null);
    const mirNm = ("xfn:" + nth(0n, head(leaves)));
    const ent = bytesConcat(["(", xaIrSexpEsc(mirNm), " 0 0 t\n", xaIrSexpList(ir), " nil)\n"]);
    return xaFsMirX64Entries(tail(prepped), tail(leaves), leafSet, cons(ent, acc));
  }
}

/** Serialize AArch64 per-leaf canonical MIR entries for `(xa-air-a64-mir-dump-v2 "a64-alien-s" nil nil (...))`. */
// local
function xaFsMirA64Entries(prepped: unknown, lfuncs: unknown, acc: unknown): unknown {
  if ((prepped === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const ir = tail(head(prepped));
    const afn = head(lfuncs);
    const nm = xaAirFnName(afn);
    const fb = xaFsA64FrameBytes(ir, 0n);
    const ent = bytesConcat(
      [
        "(",
        xaIrSexpEsc(nm),
        " 0 ",
        al_str(fb),
        " t\n",
        xaDumpAirA64Insts(ir),
        " nil",
        xaBeA64MirDumpEvData(afn, ir, null),
        ")\n"
      ]
    );
    return xaFsMirA64Entries(tail(prepped), tail(lfuncs), cons(ent, acc));
  }
}

/** Emit canonical post-relaxation MIR dump keeping `"rt_prim_oob"` and unprefixed canonical labels. */
// local
function xaFsBuildMir(isa: unknown, prepped: unknown, leaves: unknown, lfuncs: unknown): unknown {
  if (al_equal(isa, "x86-64")) {
    return bytesConcat(
      [
        "(xa-air-mir-dump \"x64-alien-s\" nil nil\n(\n",
        xaFsMirX64Entries(prepped, leaves, xaFsBuildLeafSet(leaves, new Map()), null),
        "))\n"
      ]
    );
  } else {
    return bytesConcat(
      [
        xaBeA64MirDumpHead("a64-alien-s", null, null),
        "(\n",
        xaFsMirA64Entries(prepped, lfuncs, null),
        "))\n"
      ]
    );
  }
}

/** Best-effort unlink of all staged temp file paths in `tmps`. */
// local
/** @caps (!fs-rw !try) */
function xaFsCleanupTmps(tmps: unknown): unknown {
  if ((tmps === null)) {
    return null;
  } else {
    const _u = xaTry(
      (() => {
        return sysUnlink(head(tmps));
      })
    );
    return xaFsCleanupTmps(tail(tmps));
  }
}

/** Write each `(dst . content)` into a private sibling temp file, returning `((tmp . dst) ...)` in order. */
// local
/** @caps (!fs-rw !try) */
function xaFsStageFiles(outputs: unknown, ts: unknown, idx: unknown, staged: unknown): unknown {
  if ((outputs === null)) {
    return reverse(staged);
  } else {
    const it = head(outputs);
    const dst = head(it);
    const content = tail(it);
    const tmp = (dst + (".xa-fs-tmp." + (ts + ("." + al_str(idx)))));
    const r = xaTry(
      (() => {
        return writeFile(tmp, content);
      })
    );
    if ((vecp(r) && al_eq(al_vec_ref(r, 0n), sym("ok")))) {
      return xaFsStageFiles(tail(outputs), ts, al_wrap((idx + 1n)), cons(cons(tmp, dst), staged));
    } else {
      xaFsCleanupTmps(cons(tmp, xaFsFstList(staged, null)));
      throw new Error(("freestanding: failed staging output " + (dst + (": " + al_str((vecp(r) ? al_vec_ref(r, 1n) : r))))));
    }
  }
}

/** Extract list of `car`s from a list of pairs. */
// local
function xaFsFstList(ps: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return acc;
  } else {
    return xaFsFstList(tail(ps), cons(head(head(ps)), acc));
  }
}

/** Atomically publish all staged `(tmp . dst)` files via `sys-rename`, cleaning up remaining temps on error. */
// local
/** @caps (!fs-rw !try) */
function xaFsPublishStaged(staged: unknown): unknown {
  if ((staged === null)) {
    return true;
  } else {
    const it = head(staged);
    const tmp = head(it);
    const dst = tail(it);
    const r = xaTry(
      (() => {
        return sysRename(tmp, dst);
      })
    );
    if ((vecp(r) && al_eq(al_vec_ref(r, 0n), sym("ok")))) {
      return xaFsPublishStaged(tail(staged));
    } else {
      xaFsCleanupTmps(xaFsFstList(staged, null));
      throw new Error(("freestanding: failed publishing output " + (dst + (": " + al_str((vecp(r) ? al_vec_ref(r, 1n) : r))))));
    }
  }
}

/** Build direct `fn-lbl-map` mapping each leaf raw name to `(list raw nil abi-words)` for both x86-64 and AArch64. */
// local
function xaFsBuildLmap(leaves: unknown, isX64: unknown, m: unknown): unknown {
  if ((leaves === null)) {
    return m;
  } else {
    const lf = head(leaves);
    const raw = nth(0n, lf);
    const aw = nth(3n, lf);
    return xaFsBuildLmap(tail(leaves), isX64, mapPut(m, raw, [raw, null, aw]));
  }
}

/** Build allowed direct-call target set `{raw-leaf-names...} U {"rt_prim_oob"}`. */
// local
function xaFsBuildCallSet(leaves: unknown, isX64: unknown, m: unknown): unknown {
  if ((leaves === null)) {
    return mapPut(m, "rt_prim_oob", true);
  } else {
    return xaFsBuildCallSet(tail(leaves), isX64, mapPut(m, nth(0n, head(leaves)), true));
  }
}

/** Build set of raw leaf names in the module. */
// local
function xaFsBuildLeafSet(leaves: unknown, m: unknown): unknown {
  if ((leaves === null)) {
    return m;
  } else {
    return xaFsBuildLeafSet(tail(leaves), mapPut(m, nth(0n, head(leaves)), true));
  }
}

/** Validate all parsed freestanding options and return normalized configuration vector. */
// local
/** @caps (!fs-ro !try) */
function xaFsValidateOpts(opts: unknown): unknown {
  const td = xaTgtLookup((opts.get("target") ?? null));
  const _tchk = (
    (pairp(td) && al_truthy(xaTgtFreestandingP(td)))
      ? true
      : (() => { throw new Error(("freestanding: expected freestanding target, got: " + al_str((opts.get("target") ?? null)))); })()
  );
  const isa = xaTgtIsa(td);
  const isX64 = al_equal(isa, "x86-64");
  const fpath = (opts.get("file") ?? null);
  const _fchk = (
    (stringp(fpath) && (al_len(fpath) > 0n))
      ? true
      : (() => { throw new Error("freestanding: missing required --file <path.aln>"); })()
  );
  const outObj = (opts.get("out-obj") ?? null);
  const outElf = (opts.get("out-elf") ?? null);
  const outBin = (opts.get("out-bin") ?? null);
  const hasObj = (stringp(outObj) && al_bool((al_len(outObj) > 0n)));
  const hasElf = (stringp(outElf) && al_bool((al_len(outElf) > 0n)));
  const hasBin = (stringp(outBin) && al_bool((al_len(outBin) > 0n)));
  const _pchk = (
    (al_truthy(hasObj) || al_truthy(hasElf) || al_truthy(hasBin))
      ? true
      : (() => { throw new Error("freestanding: at least one primary output (--out-obj, --out-elf, or --out-bin) is required"); })()
  );
  const _echk = (
    ((!al_truthy(hasElf)) && (opts.has("base-addr") || opts.has("phys-addr") || opts.has("entry")))
      ? (() => { throw new Error("freestanding: --base-addr, --phys-addr, and --entry require --out-elf"); })()
      : true
  );
  const _schk = (
    ((!al_truthy(hasObj)) && opts.has("section"))
      ? (() => { throw new Error("freestanding: --section requires --out-obj"); })()
      : true
  );
  const secName = (opts.has("section") ? xaFsValidateSection((opts.get("section") ?? null)) : ".text");
  const symPfx = xaFsValidateSymPfx((opts.get("sym-prefix") ?? null));
  const leafAlign = xaFsValidateLeafAlign((opts.get("leaf-align") ?? null), al_bool((!al_truthy(isX64))));
  const tm = xaFsValidateTrapMode((opts.get("trap-mode") ?? null), hasObj, hasElf, hasBin);
  const cwd = sysGetcwd();
  const _alias = xaFsCheckPathAliases([
    cons("--file", fpath),
    cons("--out-obj", outObj),
    cons("--out-elf", outElf),
    cons("--out-bin", outBin),
    cons("--emit-header", (opts.get("emit-header") ?? null)),
    cons("--emit-symmap", (opts.get("emit-symmap") ?? null)),
    cons("--emit-mir", (opts.get("emit-mir") ?? null))
  ], new Map(), new Map(), cwd);
  return [
    td,
    isa,
    isX64,
    fpath,
    outObj,
    outElf,
    outBin,
    (opts.get("emit-header") ?? null),
    (opts.get("emit-symmap") ?? null),
    (opts.get("emit-mir") ?? null),
    secName,
    symPfx,
    leafAlign,
    head(tm),
    tail(tm),
    al_bool((!((opts.get("o2") ?? null) === null))),
    al_bool((!((opts.get("allow-priv-isa") ?? null) === null))),
    al_bool((!((opts.get("allow-fp-simd") ?? null) === null))),
    (opts.get("quoted-defs") ?? null),
    (opts.get("base-addr") ?? null),
    (opts.get("phys-addr") ?? null),
    (opts.get("entry") ?? null)
  ];
}

/** Compile AArch64 AIR-L functions sequentially without IPRA so every `call-leaf` preserves strict AAPCS64 call-clobbers. */
// local
function xaFsA64CompileFns(funcs: unknown, lmap: unknown, cmod: unknown, target: unknown, acc: unknown): unknown {
  if ((funcs === null)) {
    return xaAirOk([reverse(acc), cmod]);
  } else {
    const r = xaBeA64CompileFnWithTgt(head(funcs), lmap, new Map(), cmod, null, true, target);
    if (al_truthy(xaAirErrP(r))) {
      return r;
    } else {
      const pl = tail(r);
      return xaFsA64CompileFns(tail(funcs), lmap, nth(1n, pl), target, cons(nth(0n, pl), acc));
    }
  }
}

/** Compile AIR-L module `lmod` through the x86-64 or AArch64 backend, audit final MIR, layout, and encode. */
// local
function xaFsCompileBackend(lmod: unknown, leaves: unknown, privM: unknown, cfg: unknown): unknown {
  const isa = al_vec_ref(cfg, 1n);
  const isX64 = al_vec_ref(cfg, 2n);
  const leafAlign = al_vec_ref(cfg, 12n);
  const trapMode = al_vec_ref(cfg, 13n);
  const trapSym = al_vec_ref(cfg, 14n);
  const o2P = al_vec_ref(cfg, 15n);
  const allowPriv = al_vec_ref(cfg, 16n);
  const allowFp = al_vec_ref(cfg, 17n);
  const extTrapP = al_bool((!(al_eq(trapMode, sym("inline")))));
  const lmap = xaFsBuildLmap(leaves, isX64, new Map());
  const callM = xaFsBuildCallSet(leaves, isX64, new Map());
  const cmod0 = ((al_truthy(isX64) && al_truthy(o2P)) ? xaCmodSetO2(xaCmodNew(), true) : xaCmodNew());
  const cres = (
    al_truthy(isX64)
      ? xaBeX64CompileModFullOptsEx(lmod, lmap, cmod0, null, true, null, true, extTrapP)
      : xaFsA64CompileFns(xaAirModFuncs(lmod), lmap, cmod0, xaAirRaTargetA64(), null)
  );
  const _cerr = (
    al_truthy(xaAirErrP(cres))
      ? (() => { throw new Error(("freestanding backend failed: " + al_str(tail(cres)))); })()
      : true
  );
  const rawIrs = nth(0n, tail(cres));
  const cmod1 = nth(1n, tail(cres));
  const _nd = (
    (xaCmodXcmdata(cmod1) === null)
      ? true
      : (() => { throw new Error("freestanding: generated constant/data pool is forbidden on freestanding targets"); })()
  );
  const prepped = (
    al_truthy(isX64)
      ? xaFsX64PrepLeaves(rawIrs, cmod1, o2P, extTrapP, leafAlign, al_wrap((xaFsX64MaxLblAll(rawIrs, 1000n) + 1n)), null)
      : xaFsA64PrepLeaves(rawIrs, null)
  );
  const auditIrs = xaFsCdrList(prepped, null);
  const _ma = xaFsAuditMir(auditIrs, leaves, isa, callM, allowPriv, allowFp, extTrapP);
  const hasOob = xaFsAnyOobP(prepped, isX64);
  const layRes = xaFsLayoutLeaves(prepped, leaves, isa, leafAlign, privM, 0n, 0n, null, null);
  const enc = xaFsEncodeAuthoritative(nth(0n, layRes), nth(2n, layRes), isa, leafAlign, hasOob, trapMode, trapSym);
  return [prepped, hasOob, nth(1n, layRes), enc];
}

/** Extract list of `cdr`s from a list of pairs in order. */
// local
function xaFsCdrList(ps: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return reverse(acc);
  } else {
    return xaFsCdrList(tail(ps), cons(tail(head(ps)), acc));
  }
}

/** Assemble all requested output `(path . bytes)` pairs before any file is written. */
// local
function xaFsBuildOutputs(cfg: unknown, structs: unknown, leaves: unknown, lfuncs: unknown, prepped: unknown, hasOob: unknown, lay: unknown, enc: unknown): unknown {
  const td = al_vec_ref(cfg, 0n);
  const isa = al_vec_ref(cfg, 1n);
  const isX64 = al_vec_ref(cfg, 2n);
  const outObj = al_vec_ref(cfg, 4n);
  const outElf = al_vec_ref(cfg, 5n);
  const outBin = al_vec_ref(cfg, 6n);
  const emitHdr = al_vec_ref(cfg, 7n);
  const emitSym = al_vec_ref(cfg, 8n);
  const emitMir = al_vec_ref(cfg, 9n);
  const secName = al_vec_ref(cfg, 10n);
  const leafAlign = al_vec_ref(cfg, 12n);
  const trapMode = al_vec_ref(cfg, 13n);
  const trapSym = al_vec_ref(cfg, 14n);
  const codeBytes = nth(0n, enc);
  const trelocs = nth(1n, enc);
  const r4s = nth(2n, enc);
  const oobOff = nth(3n, enc);
  const outs = null;
  const outs_2 = (stringp(emitHdr) ? cons(cons(emitHdr, xaFsBuildHeader(emitHdr, structs, leaves)), outs) : outs);
  const outs_3 = (
    stringp(emitMir)
      ? cons(cons(emitMir, xaFsBuildMir(isa, prepped, leaves, lfuncs)), outs_2)
      : outs_2
  );
  const outs_4 = (
    stringp(emitSym)
      ? cons(
        cons(
          emitSym,
          xaFsBuildSymmap(emitSym, xaTgtName(td), isa, secName, leafAlign, codeBytes, hasOob, trapMode, trapSym, oobOff, lay, r4s)
        ),
        outs_3
      )
      : outs_3
  );
  const outs_5 = (stringp(outBin) ? cons(cons(outBin, codeBytes), outs_4) : outs_4);
  const outs_6 = (
    stringp(outObj)
      ? cons(
        cons(
          outObj,
          xaFsBuildObj(isa, codeBytes, trelocs, r4s, oobOff, hasOob, trapMode, trapSym, lay, secName, leafAlign)
        ),
        outs_5
      )
      : outs_5
  );
  const outs_7 = (
    stringp(outElf)
      ? (() => {
        const eoff = xaFsFindEntryOff(al_vec_ref(cfg, 21n), lay);
        const ap = xaFsValidateElfAddrs(al_vec_ref(cfg, 19n), al_vec_ref(cfg, 20n), al_len(codeBytes), isX64);
        return cons(
          cons(outElf, xaFsBuildElf(isX64, codeBytes, lay, oobOff, leafAlign, head(ap), tail(ap), eoff)),
          outs_6
        );
      })()
      : outs_6
  );
  return reverse(outs_7);
}

/** Return `t` when AIR-L op `op` accepts a non-imm32 `i64` immediate suitable for freestanding loop hoisting on `is-x64`. */
// local
function xaFsHlOpP(op: unknown, isX64: unknown): unknown {
  return (
    al_equal(op, "l.mul")
      ? true
      : (
        al_equal(op, "l.mulh")
          ? true
          : (
            al_equal(op, "l.umulh")
              ? true
              : (
                al_equal(op, "l.add")
                  ? true
                  : (
                    al_equal(op, "l.sub")
                      ? true
                      : (
                        al_equal(op, "l.eq")
                          ? true
                          : (
                            al_equal(op, "l.ne")
                              ? true
                              : (
                                al_equal(op, "l.lt")
                                  ? true
                                  : (
                                    al_equal(op, "l.le")
                                      ? true
                                      : (
                                        al_equal(op, "l.gt")
                                          ? true
                                          : (
                                            al_equal(op, "l.ge")
                                              ? true
                                              : (
                                                al_equal(op, "l.ult")
                                                  ? true
                                                  : (
                                                    al_equal(op, "l.ule")
                                                      ? true
                                                      : (
                                                        al_equal(op, "l.ugt")
                                                          ? true
                                                          : (
                                                            al_equal(op, "l.uge")
                                                              ? true
                                                              : (
                                                                al_truthy(isX64)
                                                                  ? (al_equal(op, "l.and") || (al_equal(op, "l.or") || al_equal(op, "l.xor")))
                                                                  : null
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
  );
}

/** Return `c` when operand `arg` is a non-imm32 `i64` immediate (excluding `l.add` with `0`), else `nil`. */
// local
function xaFsHlBigImm(op: unknown, arg: unknown): unknown {
  if ((al_eq(xaAirVOpTag(arg), sym("imm-i")) &&
    (!(al_equal(op, "l.add") && al_equal(arg, [sym("imm-i"), 0n]))))) {
    const c = xaAirVOpArg1(arg);
    if ((numberp(c) && (!f64p(c)) && (!al_truthy(xaAirOptKbImm32P(c))))) {
      return c;
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Tally non-imm32 `i64` immediate operand occurrences in `insts[i..n)` into `(cnt-m . keys)`. */
// local
function xaFsHlCountInsts(insts: unknown, i: unknown, n: unknown, isX64: unknown, cntM: unknown, ks: unknown): unknown {
  if ((i >= n)) {
    return cons(cntM, ks);
  } else {
    const ins = al_vec_ref(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const args = xaAirInstArgs(ins);
    if ((al_truthy(xaFsHlOpP(op, isX64)) && pairp(args) && pairp(tail(args)))) {
      const c0 = xaFsHlBigImm(op, nth(0n, args));
      const c1 = xaFsHlBigImm(op, nth(1n, args));
      const r0 = (
        (c0 === null)
          ? cons(cntM, ks)
          : (() => {
            const p = (cntM.has(c0) ? (cntM.get(c0) ?? null) : 0n);
            return cons(mapPut(cntM, c0, al_wrap((p + 1n))), ((p === 0n) ? cons(c0, ks) : ks));
          })()
      );
      const cm1 = head(r0);
      const ks1 = tail(r0);
      const r1 = (
        (c1 === null)
          ? r0
          : (() => {
            const p = (cm1.has(c1) ? (cm1.get(c1) ?? null) : 0n);
            return cons(mapPut(cm1, c1, al_wrap((p + 1n))), ((p === 0n) ? cons(c1, ks1) : ks1));
          })()
      );
      return xaFsHlCountInsts(insts, al_wrap((i + 1n)), n, isX64, head(r1), tail(r1));
    } else {
      return xaFsHlCountInsts(insts, al_wrap((i + 1n)), n, isX64, cntM, ks);
    }
  }
}

/** Tally non-imm32 `i64` immediate occurrences across all loop blocks `bids`. */
// local
function xaFsHlCountBlks(bids: unknown, bm: unknown, isX64: unknown, cntM: unknown, ks: unknown): unknown {
  if ((bids === null)) {
    return cons(cntM, ks);
  } else {
    const iv = (bm.get(head(bids)) ?? null);
    const r = xaFsHlCountInsts(iv, 0n, al_len(iv), isX64, cntM, ks);
    return xaFsHlCountBlks(tail(bids), bm, isX64, head(r), tail(r));
  }
}

/** Scan preheader instructions `iv[i..n)` for existing non-imm32 `(= (v i64) (l.add (imm-i k) (imm-i 0)))` defs into `k -> v`. */
// local
function xaFsHlPreDefs(iv: unknown, i: unknown, n: unknown, m: unknown): unknown {
  if ((i >= n)) {
    return m;
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const dsts = xaAirInstDsts(ins);
    const args = xaAirInstArgs(ins);
    const k = (
      (al_equal(op, "l.add") &&
        pairp(dsts) &&
        al_equal(al_str(xaAirVDstType(head(dsts))), "i64") &&
        pairp(args) &&
        pairp(tail(args)) &&
        al_equal(nth(1n, args), [sym("imm-i"), 0n]) &&
        al_eq(xaAirVOpTag(nth(0n, args)), sym("imm-i")))
        ? xaAirVOpArg1(nth(0n, args))
        : null
    );
    const m1 = (
      ((!(k === null)) && numberp(k) && (!f64p(k)) && (!al_truthy(xaAirOptKbImm32P(k))))
        ? mapPut(m, k, nth(0n, head(dsts)))
        : m
    );
    return xaFsHlPreDefs(iv, al_wrap((i + 1n)), n, m1);
  }
}

/** Pick the highest-frequency unchosen constant from `ks` in `cnt-m`. */
// local
function xaFsHlPickBest(ks: unknown, cntM: unknown, taken: unknown, bestK: unknown, bestW: unknown): unknown {
  if ((ks === null)) {
    return bestK;
  } else {
    const k = head(ks);
    const w = (cntM.get(k) ?? null);
    if (((!taken.has(k)) && (w > bestW))) {
      return xaFsHlPickBest(tail(ks), cntM, taken, k, w);
    } else {
      return xaFsHlPickBest(tail(ks), cntM, taken, bestK, bestW);
    }
  }
}

/**
 * Select up to `rem` constants to hoist into preheader, reusing preheader defs in `pre-m` when present.
 * Returns `(list km pins-km pins id)` where `pins-km` holds only newly prepended constants (dominating all of `pre`).
 */
// local
function xaFsHlPickN(ks: unknown, cntM: unknown, preM: unknown, valtbl: unknown, rem: unknown, id: unknown, km: unknown, pkm: unknown, insAcc: unknown): unknown {
  if ((rem <= 0n)) {
    return [km, pkm, reverse(insAcc), id];
  } else {
    const bk = xaFsHlPickBest(ks, cntM, km, null, 0n);
    if ((bk === null)) {
      return [km, pkm, reverse(insAcc), id];
    } else if (preM.has(bk)) {
      return xaFsHlPickN(ks, cntM, preM, valtbl, al_wrap((rem - 1n)), id, mapPut(km, bk, (preM.get(bk) ?? null)), pkm, insAcc);
    } else {
      const fr = xaAirOptFreshVar("_fshk_", id, valtbl);
      const vn = head(fr);
      const mi = xaAirMkInst([[vn, "i64"]], "l.add", [[sym("imm-i"), bk], [sym("imm-i"), 0n]], null, null, null);
      return xaFsHlPickN(ks, cntM, preM, valtbl, al_wrap((rem - 1n)), tail(fr), mapPut(km, bk, vn), mapPut(pkm, bk, vn), cons(mi, insAcc));
    }
  }
}

/** Rewrite hoisted immediate operands in `insts[i..n)` to `(var vn)` according to `km`; returns new vec or `nil`. */
// local
function xaFsHlRwInsts(insts: unknown, i: unknown, n: unknown, isX64: unknown, km: unknown, acc: unknown, chg: unknown): unknown {
  if ((i >= n)) {
    if (al_truthy(chg)) {
      return xaAirListToVec(reverse(acc));
    } else {
      return null;
    }
  } else {
    const ins = al_vec_ref(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const args = xaAirInstArgs(ins);
    if ((al_truthy(xaFsHlOpP(op, isX64)) && pairp(args) && pairp(tail(args)))) {
      const a0 = nth(0n, args);
      const a1 = nth(1n, args);
      const c0 = xaFsHlBigImm(op, a0);
      const c1 = xaFsHlBigImm(op, a1);
      const h0 = (al_bool((!(c0 === null))) && al_bool(km.has(c0)));
      const h1 = (al_bool((!(c1 === null))) && al_bool(km.has(c1)));
      if ((al_truthy(h0) || al_truthy(h1))) {
        const na0 = (al_truthy(h0) ? [sym("var"), (km.get(c0) ?? null)] : a0);
        const na1 = (al_truthy(h1) ? [sym("var"), (km.get(c1) ?? null)] : a1);
        const nins = xaAirMkInst(
          xaAirInstDsts(ins),
          xaAirInstOp(ins),
          cons(na0, cons(na1, tail(tail(args)))),
          xaAirInstFacts(ins),
          xaAirInstSrc(ins),
          xaAirInstAttrs(ins)
        );
        return xaFsHlRwInsts(insts, al_wrap((i + 1n)), n, isX64, km, cons(nins, acc), true);
      } else {
        return xaFsHlRwInsts(insts, al_wrap((i + 1n)), n, isX64, km, cons(ins, acc), chg);
      }
    } else {
      return xaFsHlRwInsts(insts, al_wrap((i + 1n)), n, isX64, km, cons(ins, acc), chg);
    }
  }
}

/** Rewrite hoisted immediate operands across every block in `bids`. */
// local
function xaFsHlRwBlks(bids: unknown, bm: unknown, isX64: unknown, km: unknown): unknown {
  if ((bids === null)) {
    return bm;
  } else {
    const b = head(bids);
    const iv = (bm.get(b) ?? null);
    const nv = xaFsHlRwInsts(iv, 0n, al_len(iv), isX64, km, null, null);
    return xaFsHlRwBlks(tail(bids), ((nv === null) ? bm : mapPut(bm, b, nv)), isX64, km);
  }
}

/** Prepend `pins` at the start of `pv` (before existing instructions so `br` compare-branch fusion stays intact). */
// local
function xaFsHlVecPrepend(pins: unknown, pv: unknown, i: unknown, n: unknown, acc: unknown): unknown {
  if (pairp(pins)) {
    return xaFsHlVecPrepend(tail(pins), pv, i, n, cons(head(pins), acc));
  } else if ((i >= n)) {
    return xaAirListToVec(reverse(acc));
  } else {
    return xaFsHlVecPrepend(null, pv, al_wrap((i + 1n)), n, cons(al_vec_ref(pv, i), acc));
  }
}

/** Hoist non-imm32 loop-invariant constants across all natural loops `hdrs` into their preheaders. */
// local
function xaFsHlLoops(hdrs: unknown, hm: unknown, predsM: unknown, rn: unknown, rpo: unknown, blocks: unknown, blkidx: unknown, valtbl: unknown, bm: unknown, entryIns: unknown, id: unknown, isX64: unknown, chg: unknown): unknown {
  if ((hdrs === null)) {
    return [bm, entryIns, id, chg];
  } else {
    const h = head(hdrs);
    const li = xaAirOptLicmLoopInfo(h, hm, predsM, rn, rpo, bm, blocks, blkidx, valtbl);
    const bids = nth(1n, li);
    const pre = nth(2n, li);
    if (((pre === null) ||
      (numberp(pre) && hm.has(pre)) ||
      (!(al_truthy(xaAirOptLhLoopSafeP(bids, bm)))))) {
      return xaFsHlLoops(tail(hdrs), hm, predsM, rn, rpo, blocks, blkidx, valtbl, bm, entryIns, id, isX64, chg);
    } else {
      const cr = xaFsHlCountBlks(bids, bm, isX64, new Map(), null);
      const preM = (
        al_eq(pre, sym("entry"))
          ? new Map()
          : (() => {
            const e0 = (bm.get(0n) ?? null);
            const pm0 = xaFsHlPreDefs(e0, 0n, al_len(e0), new Map());
            if ((numberp(pre) && (!(pre === 0n)))) {
              const pv0 = (bm.get(pre) ?? null);
              return xaFsHlPreDefs(pv0, 0n, al_len(pv0), pm0);
            } else {
              return pm0;
            }
          })()
      );
      const pr = xaFsHlPickN(tail(cr), head(cr), preM, valtbl, 4n, id, new Map(), new Map(), null);
      const km = nth(0n, pr);
      const pkm = nth(1n, pr);
      const pins = nth(2n, pr);
      const nid = nth(3n, pr);
      if ((al_len(km) === 0n)) {
        return xaFsHlLoops(tail(hdrs), hm, predsM, rn, rpo, blocks, blkidx, valtbl, bm, entryIns, nid, isX64, chg);
      } else {
        const bm1 = xaFsHlRwBlks(bids, bm, isX64, km);
        if ((pins === null)) {
          return xaFsHlLoops(tail(hdrs), hm, predsM, rn, rpo, blocks, blkidx, valtbl, bm1, entryIns, nid, isX64, true);
        } else if (al_eq(pre, sym("entry"))) {
          return xaFsHlLoops(tail(hdrs), hm, predsM, rn, rpo, blocks, blkidx, valtbl, bm1, xaAppendFast(entryIns, pins), nid, isX64, true);
        } else {
          const pv = (bm1.get(pre) ?? null);
          const pvRw = xaFsHlRwInsts(pv, 0n, al_len(pv), isX64, pkm, null, null);
          const pv2 = ((pvRw === null) ? pv : pvRw);
          const npv = xaFsHlVecPrepend(pins, pv2, 0n, al_len(pv2), null);
          return xaFsHlLoops(tail(hdrs), hm, predsM, rn, rpo, blocks, blkidx, valtbl, mapPut(bm1, pre, npv), entryIns, nid, isX64, true);
        }
      }
    }
  }
}

/** Compute nearest common dominator of block ids `a` and `b` using immediate-dominator map `idom` and RPO numbering `rn`. */
// local
function xaFsHlLca(a: unknown, b: unknown, idom: unknown, rn: unknown): unknown {
  if ((a === b)) {
    return a;
  } else if (((rn.get(a) ?? null) > (rn.get(b) ?? null))) {
    const pa = (idom.get(a) ?? null);
    if (((pa === null) || (pa === a))) {
      return 0n;
    } else {
      return xaFsHlLca(pa, b, idom, rn);
    }
  } else {
    const pb = (idom.get(b) ?? null);
    if (((pb === null) || (pb === b))) {
      return 0n;
    } else {
      return xaFsHlLca(a, pb, idom, rn);
    }
  }
}

/** Collect per-constant `(lca-blk . use-count)` across reachable blocks `b..nb-1` for both `l.add (imm-i k) 0` and big `imm-i k`. */
// local
function xaFsHlScanConstBlks(bm: unknown, b: unknown, nb: unknown, isX64: unknown, idom: unknown, rn: unknown, lcaM: unknown, cntM: unknown, ks: unknown): unknown {
  if ((b >= nb)) {
    return [lcaM, cntM, ks];
  } else if ((!rn.has(b))) {
    return xaFsHlScanConstBlks(bm, al_wrap((b + 1n)), nb, isX64, idom, rn, lcaM, cntM, ks);
  } else {
    const iv = (bm.get(b) ?? null);
    const cm = head(xaFsHlCountInsts(iv, 0n, al_len(iv), isX64, new Map(), null));
    const pm = xaFsHlPreDefs(iv, 0n, al_len(iv), new Map());
    const r = xaFsHlUpdBlks(xaAppendFast(mapKeys(cm), mapKeys(pm)), b, idom, rn, lcaM, cntM, ks);
    return xaFsHlScanConstBlks(bm, al_wrap((b + 1n)), nb, isX64, idom, rn, nth(0n, r), nth(1n, r), nth(2n, r));
  }
}

/** Update `(lca-m cnt-m ks)` with every constant in `ck` seen in block `b`. */
// local
function xaFsHlUpdBlks(ck: unknown, b: unknown, idom: unknown, rn: unknown, lcaM: unknown, cntM: unknown, ks: unknown): unknown {
  if ((ck === null)) {
    return [lcaM, cntM, ks];
  } else {
    const k = head(ck);
    if (lcaM.has(k)) {
      return xaFsHlUpdBlks(tail(ck), b, idom, rn, mapPut(lcaM, k, xaFsHlLca((lcaM.get(k) ?? null), b, idom, rn)), mapPut(cntM, k, al_wrap(((cntM.get(k) ?? null) + 1n))), ks);
    } else {
      return xaFsHlUpdBlks(tail(ck), b, idom, rn, mapPut(lcaM, k, b), mapPut(cntM, k, 1n), cons(k, ks));
    }
  }
}

/** Filter constants appearing in `>= 2` blocks whose LCA is `lca` (never promoting across calls). */
// local
function xaFsHlPickMulti(ks: unknown, lcaM: unknown, cntM: unknown, valtbl: unknown, id: unknown, targetM: unknown, km: unknown, pinsM: unknown): unknown {
  if ((ks === null)) {
    return [km, pinsM];
  } else {
    const k = head(ks);
    if (((cntM.get(k) ?? null) < 2n)) {
      return xaFsHlPickMulti(tail(ks), lcaM, cntM, valtbl, id, targetM, km, pinsM);
    } else {
      const lca = (lcaM.get(k) ?? null);
      const fr = xaAirOptFreshVar("_fslca_", id, valtbl);
      const vn = head(fr);
      const mi = xaAirMkInst([[vn, "i64"]], "l.add", [[sym("imm-i"), k], [sym("imm-i"), 0n]], null, null, null);
      const prev = (pinsM.has(lca) ? (pinsM.get(lca) ?? null) : null);
      return xaFsHlPickMulti(tail(ks), lcaM, cntM, valtbl, tail(fr), mapPut(targetM, k, lca), mapPut(km, k, vn), mapPut(pinsM, lca, cons(mi, prev)));
    }
  }
}

/** Replace `(= (old i64) (l.add (imm-i k) (imm-i 0)))` for `k` in `km` by recording `old -> (var new)` in `subst`, dropping old def. */
// local
function xaFsHlDropDups(iv: unknown, i: unknown, n: unknown, km: unknown, acc: unknown, subst: unknown): unknown {
  if ((i >= n)) {
    return cons(xaAirListToVec(reverse(acc)), subst);
  } else {
    const ins = al_vec_ref(iv, i);
    const op = al_str(xaAirInstOp(ins));
    const dsts = xaAirInstDsts(ins);
    const args = xaAirInstArgs(ins);
    const k = (
      (al_equal(op, "l.add") &&
        pairp(dsts) &&
        al_equal(al_str(xaAirVDstType(head(dsts))), "i64") &&
        pairp(args) &&
        pairp(tail(args)) &&
        al_equal(nth(1n, args), [sym("imm-i"), 0n]) &&
        al_eq(xaAirVOpTag(nth(0n, args)), sym("imm-i")))
        ? xaAirVOpArg1(nth(0n, args))
        : null
    );
    if (((!(k === null)) && km.has(k))) {
      return xaFsHlDropDups(iv, al_wrap((i + 1n)), n, km, acc, mapPut(subst, nth(0n, head(dsts)), [sym("var"), (km.get(k) ?? null)]));
    } else {
      return xaFsHlDropDups(iv, al_wrap((i + 1n)), n, km, cons(ins, acc), subst);
    }
  }
}

/** Apply LCA constant deduplication across all blocks `b..nb-1` (only for call-free functions). */
// local
function xaFsHlDedupLcaPass1(bm: unknown, b: unknown, nb: unknown, isX64: unknown, km: unknown, pinsM: unknown, subst: unknown): unknown {
  if ((b >= nb)) {
    return cons(bm, subst);
  } else {
    const iv0 = (bm.get(b) ?? null);
    const dr = xaFsHlDropDups(iv0, 0n, al_len(iv0), km, null, subst);
    const iv1 = head(dr);
    const rw = xaFsHlRwInsts(iv1, 0n, al_len(iv1), isX64, km, null, null);
    const iv2 = ((rw === null) ? iv1 : rw);
    const iv3 = (pinsM.has(b) ? xaFsHlVecPrepend((pinsM.get(b) ?? null), iv2, 0n, al_len(iv2), null) : iv2);
    return xaFsHlDedupLcaPass1(mapPut(bm, b, iv3), al_wrap((b + 1n)), nb, isX64, km, pinsM, tail(dr));
  }
}

/** Substitute dropped duplicate `l.add (imm-i k) 0` variable names across every instruction and terminator of `blocks`. */
// local
function xaFsHlSubstBlks(blks: unknown, subst: unknown, acc: unknown): unknown {
  if ((blks === null)) {
    return reverse(acc);
  } else {
    const blk = head(blks);
    const iv = xaAirBlkInsts(blk);
    const niv = xaAirOptSubstInstsIfChanged(iv, 0n, al_len(iv), subst);
    const ntm = ((xaAirBlkTerm(blk) === null) ? null : xaAirOptSubstTerm(xaAirBlkTerm(blk), subst));
    const nblk = xaAirMkBlk(xaAirBlkId(blk), xaAirBlkName(blk), xaAirBlkParams(blk), niv, ntm, xaAirBlkAttrs(blk));
    return xaFsHlSubstBlks(tail(blks), subst, cons(nblk, acc));
  }
}

/** True when every block `b..nb-1` is free of calls/barriers (`xa-air-opt-lh-loop-safe-p`). */
// local
function xaFsHlAllSafeP(bm: unknown, b: unknown, nb: unknown): unknown {
  if ((b >= nb)) {
    return true;
  } else if ((!(al_truthy(xaAirOptLhLoopSafeP([b], bm))))) {
    return null;
  } else {
    return xaFsHlAllSafeP(bm, al_wrap((b + 1n)), nb);
  }
}

/** Hoist non-imm32 `i64` constants out of call-free natural loops and share cross-block duplicates at their dominator LCA. */
// local
function xaFsHoistImm64Fn(fn: unknown, isX64: unknown): unknown {
  const blocks = xaAirFnBlocks(fn);
  const nb = (vecp(blocks) ? al_len(blocks) : 0n);
  const blkidx = xaAirFnBlkidx(fn);
  if (((nb <= 1n) ||
    (blkidx === null) ||
    (!(al_truthy(xaAirOptLicmHasRetreatP(blocks, 0n, nb, blkidx)))) ||
    al_truthy(xaAirOptHasHandlerP(blocks, 0n, nb)) ||
    al_truthy(xaAirOptRpoHasHcaseP(xaAirOptLicmIota(0n, nb, null), blocks)))) {
    return fn;
  } else {
    const valtbl = xaAirFnValtbl(fn);
    const pri = xaAirOptBlksPri(blocks, blkidx);
    const predsM = nth(0n, pri);
    const rpo = nth(1n, pri);
    const idom = nth(2n, pri);
    const hm = xaAirOptLicmBackedges(rpo, blocks, blkidx, idom, new Map());
    if ((al_len(hm) === 0n)) {
      return fn;
    } else {
      const rn = xaAirOptBuildRpoNum(rpo, 0n, new Map());
      const bm0 = xaAirOptLicmBmInit(blocks, 0n, nb, new Map());
      const hdrs = xaAirOptLicmHeaders(rpo, hm, null);
      const res = xaFsHlLoops(hdrs, hm, predsM, rn, rpo, blocks, blkidx, valtbl, bm0, null, 0n, isX64, null);
      const bm1 = nth(0n, res);
      const doLca = ((nth(1n, res) === null) ? xaFsHlAllSafeP(bm1, 0n, nb) : null);
      const sc = (
        al_truthy(doLca)
          ? xaFsHlScanConstBlks(bm1, 0n, nb, isX64, idom, rn, new Map(), new Map(), null)
          : null
      );
      const pm = (
        (sc === null)
          ? null
          : xaFsHlPickMulti(nth(2n, sc), nth(0n, sc), nth(1n, sc), valtbl, 0n, new Map(), new Map(), new Map())
      );
      const hasLca = (al_bool((!(pm === null))) && al_bool((al_len(nth(0n, pm)) > 0n)));
      const lp = (
        al_truthy(hasLca)
          ? xaFsHlDedupLcaPass1(bm1, 0n, nb, isX64, nth(0n, pm), nth(1n, pm), new Map())
          : null
      );
      const bm2 = (al_truthy(hasLca) ? head(lp) : bm1);
      const subst = (al_truthy(hasLca) ? tail(lp) : null);
      const chg = al_or(nth(3n, res), () => hasLca);
      if ((!al_truthy(chg))) {
        return fn;
      } else {
        const blks0 = xaAirOptLicmBlksFromBm(blocks, 0n, nb, bm2, null);
        const blks1 = ((al_truthy(hasLca) && (al_len(subst) > 0n)) ? xaFsHlSubstBlks(blks0, subst, null) : blks0);
        const blks2 = ((nth(1n, res) === null) ? blks1 : xaAirOptLicmEntryPre(blks1, nth(1n, res), blkidx, valtbl));
        return xaAirOptRebuildFn(fn, xaAirListToVec(blks2));
      }
    }
  }
}

/** Attach `"loop-opt"` and `"no-loop-vec"` to each freestanding `-O2` AIR-L function so full scalar AIR-L `-O2` runs. */
// local
function xaFsTagO2Fns(fns: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return reverse(acc);
  } else {
    const fn = head(fns);
    const as0 = xaAirFnAttrs(fn);
    const as1 = (al_truthy(xaAirVHasAttrP(as0, "loop-opt")) ? as0 : cons("loop-opt", as0));
    const as2 = (al_truthy(xaAirVHasAttrP(as1, "no-loop-vec")) ? as1 : cons("no-loop-vec", as1));
    const nfn = xaAirMkFn(
      xaAirFnName(fn),
      xaAirFnParams(fn),
      xaAirFnRets(fn),
      xaAirFnEffects(fn),
      xaAirFnCaps(fn),
      xaAirFnBlocks(fn),
      xaAirFnValtbl(fn),
      xaAirFnValord(fn),
      xaAirFnBlkidx(fn),
      as2
    );
    return xaFsTagO2Fns(tail(fns), cons(nfn, acc));
  }
}

/** Apply `xa-fs-hoist-imm64-fn` to every function in a freestanding `-O2` AIR-L module. */
// local
function xaFsHoistImm64Fns(fns: unknown, isX64: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return reverse(acc);
  } else {
    return xaFsHoistImm64Fns(tail(fns), isX64, cons(xaFsHoistImm64Fn(head(fns), isX64), acc));
  }
}

/** Run freestanding AIR-L optimization (`-O2` attaches `loop-opt` + `no-loop-vec` and hoists non-imm32 loop constants). */
// local
function xaFsOptLmod(m0: unknown, o2P: unknown, isX64: unknown): unknown {
  const m1 = (
    al_truthy(o2P)
      ? xaAirMkMod(
        xaAirModName(m0),
        xaAirModData(m0),
        xaFsTagO2Fns(xaAirModFuncs(m0), null),
        xaAirModAttrs(m0)
      )
      : m0
  );
  const opt = xaAirOptLMod(m1);
  const lmod0 = (
    al_truthy(xaAirErrP(opt))
      ? (() => { throw new Error(("freestanding AIR-L opt failed: " + al_str(tail(opt)))); })()
      : tail(opt)
  );
  if (al_truthy(o2P)) {
    return xaAirMkMod(
      xaAirModName(lmod0),
      xaAirModData(lmod0),
      xaFsHoistImm64Fns(xaAirModFuncs(lmod0), isX64, null),
      xaAirModAttrs(lmod0)
    );
  } else {
    return lmod0;
  }
}

/** Main freestanding compiler CLI entrypoint (`x86-64-none`, `aarch64-none`); returns `0` on success. */
/** @caps (!io !fs !try) */
export function xaFsCompileCli(av: unknown): unknown {
  const opts = xaFsParseCli(av, new Map());
  const cfg = xaFsValidateOpts(opts);
  const isa = al_vec_ref(cfg, 1n);
  const isX64 = al_vec_ref(cfg, 2n);
  const fpath = al_vec_ref(cfg, 3n);
  const symPfx = al_vec_ref(cfg, 11n);
  const trapMode = al_vec_ref(cfg, 13n);
  const trapSym = al_vec_ref(cfg, 14n);
  const o2P = al_vec_ref(cfg, 15n);
  const allowPriv = al_vec_ref(cfg, 16n);
  const allowFp = al_vec_ref(cfg, 17n);
  const qdefs = al_vec_ref(cfg, 18n);
  const rawForms = xaStdParseLisp(readFile(fpath));
  const forms = ((qdefs === null) ? rawForms : xaFsExtractQdefs(rawForms, qdefs));
  const meta = xaFsScanSrcMeta(forms, symPfx, allowFp, null, null);
  const structs = head(meta);
  const leaves = tail(meta);
  const _nonempty = (
    pairp(leaves)
      ? true
      : (() => { throw new Error("freestanding: module contains zero leaf definitions"); })()
  );
  const _sval = xaFsValidateLeafSyms(leaves, trapMode, trapSym, new Map());
  const routines = xaAirRtSExpandMod(forms);
  const m0 = xaAirRtLowerMod("freestanding", routines, isa);
  const lmod = xaFsOptLmod(m0, o2P, isX64);
  const vr = xaAirVerifyModOpts(lmod, true);
  const _vchk = (
    al_truthy(head(vr))
      ? true
      : (() => { throw new Error(("freestanding AIR verify failed: " + xaAirDrvJoinErrs(nth(1n, vr), ""))); })()
  );
  const privM = xaFsAuditLmod(lmod, isa, xaFsBuildLeafSet(leaves, new Map()), allowPriv, allowFp);
  const be = xaFsCompileBackend(lmod, leaves, privM, cfg);
  const outs = xaFsBuildOutputs(cfg, structs, leaves, xaAirModFuncs(lmod), nth(0n, be), nth(1n, be), nth(2n, be), nth(3n, be));
  const staged = xaFsStageFiles(outs, al_sub(xaXifSha256Hex(sysRandomBytes(16n)), 0n, 16n), 0n, null);
  const _pub = xaFsPublishStaged(staged);
  return 0n;
}

