// [Alien pure view (ts) | 191 fns, 0 structs | 7 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s: string): symbol => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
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
function al_mod(a: any, b: any): any { // integer floored modulo: result has the sign of b
  if (typeof a !== "bigint" || typeof b !== "bigint") throw new TypeError("mod expects integer operands");
  if (b === 0n) throw new Error("division by zero");
  const m = a % b;
  return (m !== 0n && (m < 0n) !== (b < 0n)) ? m + b : m;
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** One-byte string. */
export function xaDwU8(v: unknown): unknown {
  return bytesByte((v & 255n));
}

/** Little-endian 16-bit string. */
export function xaDwU16(v: unknown): unknown {
  return al_sub((bytesU32((v & 65535n))), 0n, 2n);
}

/** Little-endian 32-bit string. */
export function xaDwU32(v: unknown): unknown {
  return bytesU32((v & 4294967295n));
}

/** Little-endian 64-bit string of a non-negative fixnum. */
export function xaDwU64(v: unknown): unknown {
  return bytesU64(v);
}

/** NUL-terminated copy of a string. */
export function xaDwCstr(s: unknown): unknown {
  return (s + bytesByte(0n));
}

/** ULEB128 encoding of a non-negative integer. */
export function xaDwUleb(v: unknown): unknown {
  return xaDwcBytes(xaDwcUleb(v, null));
}

/** Push the SLEB128 encoding of an integer onto a reversed byte list. */
export function xaDwSlebRev(v: unknown, acc: unknown): unknown {
  const lo = (v & 127n);
  const hi = (v >> 7n);
  const done = (
    (al_bool((hi === 0n)) && al_bool(((lo & 64n) === 0n))) ||
    (al_bool((hi === -1n)) && al_bool((!((lo & 64n) === 0n))))
  );
  if (al_truthy(done)) {
    return cons(lo, acc);
  } else {
    return xaDwSlebRev(hi, cons((lo | 128n), acc));
  }
}

/** SLEB128 encoding of an integer. */
export function xaDwSleb(v: unknown): unknown {
  return xaDwcBytes(xaDwSlebRev(v, null));
}

/** Concatenate a list of strings (the empty string for an empty list). */
export function xaDwJoin(xs: unknown): unknown {
  if ((xs === null)) {
    return "";
  } else {
    return bytesConcat(xs);
  }
}

/** Zero bytes that pad `n` up to a multiple of `a`. */
export function xaDwPad(n: unknown, a: unknown): unknown {
  const r = al_mod(n, a);
  if ((r === 0n)) {
    return "";
  } else {
    return xaDwZeros(al_wrap((a - r)));
  }
}

/** String of `n` zero bytes. */
export function xaDwZeros(n: unknown): unknown {
  if ((n <= 0n)) {
    return "";
  } else {
    return xaDwZerosLoop(n, bytesU64(0n));
  }
}

/** Grow a zero string geometrically until it covers `n` bytes. */
export function xaDwZerosLoop(n: unknown, z: unknown): unknown {
  if ((al_len(z) >= n)) {
    return al_sub(z, 0n, n);
  } else {
    return xaDwZerosLoop(n, (z + z));
  }
}

/** True when `s` starts with `p`. */
export function xaDwPrefixP(s: unknown, p: unknown): unknown {
  return ((al_len(s) >= al_len(p)) ? stringEqAt(s, 0n, p) : null);
}

/** Parse the decimal digits of `s` from `i` to the end (nil when any byte is not a digit or there are none). */
export function xaDwDigits(s: unknown, i: unknown): unknown {
  const n = al_len(s);
  if ((i >= n)) {
    return null;
  } else {
    return xaDwDigitsLoop(s, i, n, 0n);
  }
}

/** Accumulate decimal digits of `s[i..n)` into `acc`. */
export function xaDwDigitsLoop(s: unknown, i: unknown, n: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    const d = al_wrap((al_at(s, i) - 48n));
    if (((d >= 0n) && (d <= 9n))) {
      return xaDwDigitsLoop(s, al_wrap((i + 1n)), n, al_wrap((al_wrap((acc * 10n)) + d)));
    } else {
      return null;
    }
  }
}

/** Skip whitespace and `;` comments from `i`. */
export function xaDwSkipWs(s: unknown, i: unknown, n: unknown): unknown {
  const j = xaStdSkipWs(s, i, n);
  if (((j < n) && (al_at(s, j) === 59n))) {
    return xaDwSkipWs(s, xaStdSkipComment(s, al_wrap((j + 1n)), n), n);
  } else {
    return j;
  }
}

/** Index just past the terminator `term` of a string or bar symbol whose body starts at `i` (escapes skip a byte). */
export function xaDwSkipDelim(s: unknown, i: unknown, n: unknown, term: unknown): unknown {
  if ((i >= n)) {
    return n;
  } else if ((al_at(s, i) === 92n)) {
    return xaDwSkipDelim(s, al_wrap((i + 2n)), n, term);
  } else if ((al_at(s, i) === term)) {
    return al_wrap((i + 1n));
  } else {
    return xaDwSkipDelim(s, al_wrap((i + 1n)), n, term);
  }
}

/** Index just past the complete datum that starts at or after `i` (`depth` open lists so far); n at end of text. */
export function xaDwSkipDatum(s: unknown, i: unknown, n: unknown, depth: unknown): unknown {
  const j = xaDwSkipWs(s, i, n);
  if ((j >= n)) {
    return n;
  } else {
    const c = al_at(s, j);
    if ((c === 40n)) {
      return xaDwSkipDatum(s, al_wrap((j + 1n)), n, al_wrap((depth + 1n)));
    } else if (((c === 35n) && (al_wrap((j + 1n)) < n) && (al_at(s, al_wrap((j + 1n))) === 40n))) {
      return xaDwSkipDatum(s, al_wrap((j + 2n)), n, al_wrap((depth + 1n)));
    } else if ((c === 41n)) {
      if ((depth <= 1n)) {
        return al_wrap((j + 1n));
      } else {
        return xaDwSkipDatum(s, al_wrap((j + 1n)), n, al_wrap((depth - 1n)));
      }
    } else if (((c === 39n) || (c === 96n))) {
      return xaDwSkipDatum(s, al_wrap((j + 1n)), n, depth);
    } else if ((c === 44n)) {
      return xaDwSkipDatum(s, (
        ((al_wrap((j + 1n)) < n) && (al_at(s, al_wrap((j + 1n))) === 64n))
          ? al_wrap((j + 2n))
          : al_wrap((j + 1n))
      ), n, depth);
    } else if (((c === 34n) || (c === 124n))) {
      const e = xaDwSkipDelim(s, al_wrap((j + 1n)), n, c);
      if ((depth === 0n)) {
        return e;
      } else {
        return xaDwSkipDatum(s, e, n, depth);
      }
    } else {
      const e = xaStdScanAtom(s, al_wrap((j + 1n)), n);
      if ((depth === 0n)) {
        return e;
      } else {
        return xaDwSkipDatum(s, e, n, depth);
      }
    }
  }
}

/** Decode the escapes of a bar-symbol body as the reader does (`xa-std-unesc`: `\n`, `\t`, `\r`, else the byte itself). */
export function xaDwUnbar(s: unknown, i: unknown, n: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return xaDwJoin(reverse(acc));
  } else if (((al_at(s, i) === 92n) && (al_wrap((i + 1n)) < n))) {
    return xaDwUnbar(s, al_wrap((i + 2n)), n, cons(xaStdUnesc(al_sub(s, al_wrap((i + 1n)), al_wrap((i + 2n)))), acc));
  } else {
    return xaDwUnbar(s, al_wrap((i + 1n)), n, cons(al_sub(s, i, al_wrap((i + 1n))), acc));
  }
}

/** The symbol token at or after `i` as `(downcased-text . end)`, or nil when the next datum is not a symbol. */
export function xaDwReadSym(s: unknown, i: unknown, n: unknown): unknown {
  const j = xaDwSkipWs(s, i, n);
  if ((j >= n)) {
    return null;
  } else if ((al_at(s, j) === 124n)) {
    const e = xaDwSkipDelim(s, al_wrap((j + 1n)), n, 124n);
    return cons(stringDowncase(xaDwUnbar(s, al_wrap((j + 1n)), al_wrap((e - 1n)), null)), e);
  } else if (al_truthy(xaStdIsDelim(al_at(s, j)))) {
    return null;
  } else {
    const e = xaStdScanAtom(s, al_wrap((j + 1n)), n);
    return cons(stringDowncase(al_sub(s, j, e)), e);
  }
}

/** The name of a definition whose header follows `i`: a plain symbol, or the first symbol of a generic header list. */
export function xaDwReadDefName(s: unknown, i: unknown, n: unknown): unknown {
  const j = xaDwSkipWs(s, i, n);
  if (((j < n) && (al_at(s, j) === 40n))) {
    const r = xaDwReadSym(s, al_wrap((j + 1n)), n);
    if ((r === null)) {
      return null;
    } else {
      return head(r);
    }
  } else {
    const r = xaDwReadSym(s, j, n);
    if ((r === null)) {
      return null;
    } else {
      return head(r);
    }
  }
}

/** True for a head that defines one compiled function named by the form's second element. */
export function xaDwDefHeadP(hd: unknown): unknown {
  return (
    al_equal(hd, "def") ||
    (al_equal(hd, "def-") || (al_equal(hd, "defun") || al_equal(hd, "defun-local")))
  );
}

/** True for a head that declares rather than runs code (it does not start the top-level init code). */
export function xaDwDeclHeadP(hd: unknown): unknown {
  return al_or(
    xaDwDefHeadP(hd),
    () => (
      al_equal(hd, "defmacro") ||
      (
        al_equal(hd, "struct") ||
        (
          al_equal(hd, "defstruct") ||
          (
            al_equal(hd, "data") ||
            (
              al_equal(hd, "type") ||
              (
                al_equal(hd, "module") ||
                (
                  al_equal(hd, "import") ||
                  (
                    al_equal(hd, "export") ||
                    (
                      al_equal(hd, "trait") ||
                      (
                        al_equal(hd, "impl") ||
                        (
                          al_equal(hd, "newtype") ||
                          (al_equal(hd, "declare") || (al_equal(hd, "extern") || al_equal(hd, "ffi-extern")))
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

/** Generated function names of a struct with fields `fields`: constructor, predicate, accessors and updaters. */
export function xaDwStructNames(nm: unknown, fields: unknown, acc: unknown): unknown {
  if ((fields === null)) {
    return cons(("make-" + nm), cons((nm + "-p"), acc));
  } else {
    const f = head(fields);
    return xaDwStructNames(nm, tail(fields), cons((nm + ("-with-" + f)), cons((nm + ("-" + f)), acc)));
  }
}

/** Field names of the struct field specs from `i` up to the form's closing parenthesis. */
export function xaDwStructFields(s: unknown, i: unknown, n: unknown, acc: unknown): unknown {
  const j = xaDwSkipWs(s, i, n);
  if (((j >= n) || (al_at(s, j) === 41n))) {
    return reverse(acc);
  } else if ((al_at(s, j) === 40n)) {
    const r = xaDwReadSym(s, al_wrap((j + 1n)), n);
    return xaDwStructFields(s, xaDwSkipDatum(s, j, n, 0n), n, ((r === null) ? acc : cons(head(r), acc)));
  } else {
    const r = xaDwReadSym(s, j, n);
    return xaDwStructFields(s, xaDwSkipDatum(s, j, n, 0n), n, ((r === null) ? acc : cons(head(r), acc)));
  }
}

/** Record `(name . off)` for every name in `names`, each qualified by `pfx`. */
export function xaDwAddNames(names: unknown, pfx: unknown, off: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return acc;
  } else {
    return xaDwAddNames(tail(names), pfx, off, cons(cons((pfx + head(names)), off), acc));
  }
}

/**
 * Entries of one list form starting at `j` whose head symbol `hd` ends at `he`: a definition's name, a struct's
 * generated names, or nothing.
 */
export function xaDwFormEntries(s: unknown, n: unknown, j: unknown, hd: unknown, he: unknown, pfx: unknown, acc: unknown): unknown {
  if (al_truthy(xaDwDefHeadP(hd))) {
    const nm = xaDwReadDefName(s, he, n);
    if ((nm === null)) {
      return acc;
    } else {
      return cons(cons((pfx + nm), j), acc);
    }
  } else if ((al_equal(hd, "struct") || al_equal(hd, "defstruct"))) {
    const k = xaDwSkipWs(s, he, n);
    const nm = xaDwReadDefName(s, he, n);
    const after = xaDwSkipDatum(s, k, n, 0n);
    if ((nm === null)) {
      return acc;
    } else {
      return xaDwAddNames(xaDwStructNames(nm, xaDwStructFields(s, after, n, null), null), pfx, j, acc);
    }
  } else if (al_equal(hd, "data")) {
    const k = xaDwSkipWs(s, he, n);
    const nm = xaDwReadDefName(s, he, n);
    if ((nm === null)) {
      return acc;
    } else {
      return xaDwAddNames(cons((nm + "-p"), xaDwDataNames(s, xaDwSkipDatum(s, k, n, 0n), n, null)), pfx, j, acc);
    }
  } else if (al_equal(hd, "impl")) {
    return xaDwImplEntries(s, n, he, acc);
  } else {
    return acc;
  }
}

/**
 * Generated function names of the variants of a `data` form from `i` to its closing parenthesis: each variant's
 * constructor and `-p` predicate, and a `<variant>-<field>` accessor per field.
 */
export function xaDwDataNames(s: unknown, i: unknown, n: unknown, acc: unknown): unknown {
  const j = xaDwSkipWs(s, i, n);
  if (((j >= n) || (al_at(s, j) === 41n))) {
    return acc;
  } else if ((al_at(s, j) === 40n)) {
    const r = xaDwReadSym(s, al_wrap((j + 1n)), n);
    return xaDwDataNames(s, xaDwSkipDatum(s, j, n, 0n), n, (
      (r === null)
        ? acc
        : xaDwVariantNames(head(r), xaDwStructFields(s, tail(r), n, null), cons(head(r), cons((head(r) + "-p"), acc)))
    ));
  } else {
    const r = xaDwReadSym(s, j, n);
    return xaDwDataNames(s, xaDwSkipDatum(s, j, n, 0n), n, ((r === null) ? acc : cons(head(r), cons((head(r) + "-p"), acc))));
  }
}

/** Accessor names `<variant>-<field>` of a variant's fields. */
export function xaDwVariantNames(v: unknown, fields: unknown, acc: unknown): unknown {
  if ((fields === null)) {
    return acc;
  } else {
    return xaDwVariantNames(v, tail(fields), cons((v + ("-" + head(fields))), acc));
  }
}

/**
 * Entries of an `(impl (Trait type) (def method ...) ...)` form whose header follows `he`: each method's
 * `__xat_impl_<trait>_<type>_<method>` helper (named by the compiler's own `xa-tr-impl-name`) at its `def`. A
 * structured target type, or any other shape, adds nothing (the unnamed-function fallback lines those helpers).
 */
export function xaDwImplEntries(s: unknown, n: unknown, he: unknown, acc: unknown): unknown {
  const k = xaDwSkipWs(s, he, n);
  if ((!((k < n) && (al_at(s, k) === 40n)))) {
    return acc;
  } else {
    const tr = xaDwReadSym(s, al_wrap((k + 1n)), n);
    const ty = ((tr === null) ? null : xaDwReadSym(s, tail(tr), n));
    if (((tr === null) || (ty === null))) {
      return acc;
    } else {
      return xaDwImplMethods(s, xaDwSkipDatum(s, k, n, 0n), n, head(tr), head(ty), acc);
    }
  }
}

/** Method entries of an impl body from `i` to its closing parenthesis. */
export function xaDwImplMethods(s: unknown, i: unknown, n: unknown, tr: unknown, ty: unknown, acc: unknown): unknown {
  const j = xaDwSkipWs(s, i, n);
  if (((j >= n) || (al_at(s, j) === 41n))) {
    return acc;
  } else if ((al_at(s, j) === 40n)) {
    const h = xaDwReadSym(s, al_wrap((j + 1n)), n);
    const nm = ((al_truthy(h) && al_truthy(xaDwDefHeadP(head(h)))) ? xaDwReadDefName(s, tail(h), n) : null);
    return xaDwImplMethods(s, xaDwSkipDatum(s, j, n, 0n), n, tr, ty, ((nm === null) ? acc : cons(cons(xaTrImplName(tr, ty, nm), j), acc)));
  } else {
    return xaDwImplMethods(s, xaDwSkipDatum(s, j, n, 0n), n, tr, ty, acc);
  }
}

/** Scan the body forms of `(module m ...)` from `i` to its closing parenthesis, qualifying names with `pfx`. */
export function xaDwScanModule(s: unknown, i: unknown, n: unknown, pfx: unknown, acc: unknown): unknown {
  const j = xaDwSkipWs(s, i, n);
  if (((j >= n) || (al_at(s, j) === 41n))) {
    return acc;
  } else if ((al_at(s, j) === 40n)) {
    const h = xaDwReadSym(s, al_wrap((j + 1n)), n);
    return xaDwScanModule(s, xaDwSkipDatum(s, j, n, 0n), n, pfx, ((h === null) ? acc : xaDwFormEntries(s, n, j, head(h), tail(h), pfx, acc)));
  } else {
    return xaDwScanModule(s, xaDwSkipDatum(s, j, n, 0n), n, pfx, acc);
  }
}

/**
 * Scan the top-level data from `i`: returns `#(entries first-init-offset forms)`, entries being reversed
 * `(name . offset)` pairs, first-init-offset the first top-level datum that is not a declaration (or -1), and
 * forms every top-level datum as reversed `(offset . declaration-p)` pairs.
 */
export function xaDwScanTop(s: unknown, i: unknown, n: unknown, acc: unknown, init: unknown, forms: unknown): unknown {
  const j = xaDwSkipWs(s, i, n);
  if ((j >= n)) {
    return [acc, init, forms];
  } else {
    const e = xaDwSkipDatum(s, j, n, 0n);
    const h = ((al_at(s, j) === 40n) ? xaDwReadSym(s, al_wrap((j + 1n)), n) : null);
    const hd = ((h === null) ? "" : head(h));
    const decl = xaDwDeclHeadP(hd);
    const init2 = (((init < 0n) && (!al_truthy(decl))) ? j : init);
    const forms2 = cons(cons(j, decl), forms);
    if (al_equal(hd, "module")) {
      const m = xaDwReadSym(s, tail(h), n);
      return xaDwScanTop(s, e, n, ((m === null) ? acc : xaDwScanModule(s, tail(m), n, (head(m) + "/"), acc)), init2, forms2);
    } else if ((h === null)) {
      return xaDwScanTop(s, e, n, acc, init2, forms2);
    } else {
      return xaDwScanTop(s, e, n, xaDwFormEntries(s, n, j, hd, tail(h), "", acc), init2, forms2);
    }
  }
}

/** One-based line of each ascending byte offset in `offs` (a single forward pass over the newlines of `s`). */
export function xaDwOffsLines(s: unknown, offs: unknown, pos: unknown, line: unknown, acc: unknown): unknown {
  if ((offs === null)) {
    return reverse(acc);
  } else {
    const nl = stringFind(s, "\n", pos);
    if (((nl >= 0n) && (nl < head(offs)))) {
      return xaDwOffsLines(s, offs, al_wrap((nl + 1n)), al_wrap((line + 1n)), acc);
    } else {
      return xaDwOffsLines(s, tail(offs), pos, line, cons(line, acc));
    }
  }
}

/**
 * Add each name of `names` with the matching line of `lines` to the name -> `(file . line)` map `m`. The last
 * definition of a name wins, as in the compiler, which keeps the later of two same-named definitions.
 */
export function xaDwLinesMap(names: unknown, lines: unknown, file: unknown, m: unknown): unknown {
  if ((names === null)) {
    return m;
  } else {
    return xaDwLinesMap(tail(names), tail(lines), file, mapPut(m, head(names), cons(file, head(lines))));
  }
}

/**
 * Scan source text `s` of file index `file` into the name -> `(file . line)` map `m`; returns
 * `#(m init-line forms)` where init-line is the line of the first top-level code form (or -1) and forms lists every
 * top-level form as ascending `(line . declaration-p)` pairs.
 */
export function xaDwScanSource(s: unknown, file: unknown, m: unknown): unknown {
  const n = al_len(s);
  const start = (((n >= 2n) && al_truthy(stringEqAt(s, 0n, "#!"))) ? xaStdTokComment(s, 2n, n) : 0n);
  const r = xaDwScanTop(s, start, n, null, -1n, null);
  const ents = reverse(al_at(r, 0n));
  const fofs = reverse(al_at(r, 2n));
  const offs = append(xaDwEntsOffs(ents, null), xaDwFormsOffs(fofs, null));
  const sorted = xaDwcDedup(xaDwcIsort(offs), -1n, null);
  const lm = xaDwOffLineMap(sorted, xaDwOffsLines(s, sorted, 0n, 1n, null), new Map());
  return [
    xaDwLinesMap(xaDwEntsNames(ents, null), xaDwEntsLines(ents, lm, null), file, m),
    ((al_at(r, 1n) < 0n) ? -1n : (lm.get(al_at(r, 1n)) ?? null)),
    xaDwFormsLines(fofs, lm, null)
  ];
}

/** Offsets of `(offset . declaration-p)` forms, in order. */
export function xaDwFormsOffs(fofs: unknown, acc: unknown): unknown {
  if ((fofs === null)) {
    return reverse(acc);
  } else {
    return xaDwFormsOffs(tail(fofs), cons(head(head(fofs)), acc));
  }
}

/** `(line . declaration-p)` of each `(offset . declaration-p)` form, in order. */
export function xaDwFormsLines(fofs: unknown, lm: unknown, acc: unknown): unknown {
  if ((fofs === null)) {
    return reverse(acc);
  } else {
    return xaDwFormsLines(tail(fofs), lm, cons(cons((lm.get(head(head(fofs))) ?? null), tail(head(fofs))), acc));
  }
}

/** Offsets of scanner entries, in order. */
export function xaDwEntsOffs(ents: unknown, acc: unknown): unknown {
  if ((ents === null)) {
    return reverse(acc);
  } else {
    return xaDwEntsOffs(tail(ents), cons(tail(head(ents)), acc));
  }
}

/** Names of scanner entries, in order. */
export function xaDwEntsNames(ents: unknown, acc: unknown): unknown {
  if ((ents === null)) {
    return reverse(acc);
  } else {
    return xaDwEntsNames(tail(ents), cons(head(head(ents)), acc));
  }
}

/** Lines of scanner entries, in order, through an offset -> line map. */
export function xaDwEntsLines(ents: unknown, lm: unknown, acc: unknown): unknown {
  if ((ents === null)) {
    return reverse(acc);
  } else {
    return xaDwEntsLines(tail(ents), lm, cons((lm.get(tail(head(ents))) ?? null), acc));
  }
}

/** Map each offset to its line. */
export function xaDwOffLineMap(offs: unknown, lines: unknown, m: unknown): unknown {
  if ((offs === null)) {
    return m;
  } else {
    return xaDwOffLineMap(tail(offs), tail(lines), mapPut(m, head(offs), head(lines)));
  }
}

/** True for a code label that starts a function (not a local block, jump-table landing or `-g` statement label). */
export function xaDwFnLabelP(lbl: unknown): unknown {
  return (
    stringp(lbl) &&
    (
      al_bool((al_len(lbl) > 0n)) &&
      (
        al_bool((!(al_at(lbl, 0n) === 46n))) &&
        (
          al_bool((!(al_truthy(xaDwPrefixP(lbl, "xjta_"))))) &&
          (
            al_bool((!(al_truthy(xaDwPrefixP(lbl, "xjtb_"))))) &&
            (
              al_bool((!(al_truthy(xaDwPrefixP(lbl, "xjtd_"))))) &&
              al_bool((!(al_truthy(xaDwPrefixP(lbl, "xdbg_")))))
            )
          )
        )
      )
    )
  );
}

/** Address of a label-table value: a number (x86-64) or `(address . code-p)` (AArch64). */
export function xaDwLblAddr(v: unknown): unknown {
  if (pairp(v)) {
    return head(v);
  } else {
    return v;
  }
}

/** Group the function labels of `lbls` whose address lies in `[lo, hi)` into an address -> labels map. */
export function xaDwCodeLabels(lbls: unknown, tbl: unknown, lo: unknown, hi: unknown, m: unknown): unknown {
  if ((lbls === null)) {
    return m;
  } else {
    const l = head(lbls);
    const a = (stringp(l) ? xaDwLblAddr((tbl.get(l) ?? null)) : null);
    if ((numberp(a) && (a >= lo) && (a < hi) && al_truthy(xaDwFnLabelP(l)))) {
      return xaDwCodeLabels(tail(lbls), tbl, lo, hi, mapPut(m, a, cons(l, (m.get(a) ?? null))));
    } else {
      return xaDwCodeLabels(tail(lbls), tbl, lo, hi, m);
    }
  }
}

/** fid -> name map inverting the module function table `funs` (name -> (fid arity ...)). */
export function xaDwFidNames(names: unknown, funs: unknown, m: unknown): unknown {
  if ((names === null)) {
    return m;
  } else {
    const rec = xaSbGetVal(head(names), funs);
    return xaDwFidNames(tail(names), funs, ((pairp(rec) && numberp(head(rec))) ? mapPut(m, head(rec), head(names)) : m));
  }
}

/**
 * `(chunk-prefix . rest)` of a lifted-lambda label: the parallel lowering workers of programs with 64 or more
 * definitions prefix their lambda labels with `_c<k>_` (each numbering its lambdas from 0), else the prefix is "".
 */
export function xaDwChunkSplit(l: unknown): unknown {
  if ((al_truthy(xaDwPrefixP(l, "_c")) && (al_len(l) > 3n))) {
    const us = stringFind(l, "_", 2n);
    if (((us > 2n) && (!(xaDwDigits(al_sub(l, 0n, us), 2n) === null)))) {
      return cons(al_sub(l, 0n, al_wrap((us + 1n))), al_sub(l, al_wrap((us + 1n)), al_len(l)));
    } else {
      return cons("", l);
    }
  } else {
    return cons("", l);
  }
}

/**
 * Lambda key (chunk prefix and index) -> owner fid map (-1 for a top-level lambda) from the `xclo_lam_f<fid>_<idx>` /
 * `xclo_lam_t_<idx>` closure labels of the label table, chunk-prefixed or not.
 */
export function xaDwLamOwners(lbls: unknown, m: unknown): unknown {
  if ((lbls === null)) {
    return m;
  } else {
    const l = head(lbls);
    const cs = (stringp(l) ? xaDwChunkSplit(l) : cons("", ""));
    const r = tail(cs);
    if (al_truthy(xaDwPrefixP(r, "xclo_lam_t_"))) {
      const idx = xaDwDigits(r, 11n);
      return xaDwLamOwners(tail(lbls), ((idx === null) ? m : mapPut(m, xaDwLamKey(head(cs), idx), -1n)));
    } else if (al_truthy(xaDwPrefixP(r, "xclo_lam_f"))) {
      const us = stringFind(r, "_", 10n);
      const fid = ((us < 0n) ? null : xaDwDigits(al_sub(r, 0n, us), 10n));
      const idx = ((us < 0n) ? null : xaDwDigits(r, al_wrap((us + 1n))));
      return xaDwLamOwners(tail(lbls), (((fid === null) || (idx === null)) ? m : mapPut(m, xaDwLamKey(head(cs), idx), fid)));
    } else {
      return xaDwLamOwners(tail(lbls), m);
    }
  }
}

/** Key of lambda `idx` of the lowering chunk with label prefix `pfx`. */
export function xaDwLamKey(pfx: unknown, idx: unknown): unknown {
  return (pfx + numberToString(idx));
}

/**
 * Source name of a user-code label (`xfn_<fid>`, `[_c<k>_]xfn_lam_<idx>`, the top-level init, `xfn:<name>`), or nil
 * for any other label. Lifted lambdas are named `<owner>.lambda<idx>`, like a compiler-generated part of their owner.
 */
export function xaDwUserName(lbl: unknown, fidn: unknown, lamo: unknown): unknown {
  if (al_equal(lbl, "xfn___air_top_init")) {
    return "__air_top_init";
  } else if (al_truthy(xaDwPrefixP(tail(xaDwChunkSplit(lbl)), "xfn_lam_"))) {
    const cs = xaDwChunkSplit(lbl);
    const idx = xaDwDigits(tail(cs), 8n);
    const ofid = ((idx === null) ? null : (lamo.get(xaDwLamKey(head(cs), idx)) ?? null));
    const owner = ((ofid === null) ? null : ((ofid < 0n) ? "toplevel" : (fidn.get(ofid) ?? null)));
    if ((idx === null)) {
      return null;
    } else {
      return (((owner === null) ? "lambda" : owner) + (".lambda" + numberToString(idx)));
    }
  } else if (al_truthy(xaDwPrefixP(lbl, "xfn_"))) {
    const fid = xaDwDigits(lbl, 4n);
    if ((fid === null)) {
      return null;
    } else {
      return (fidn.get(fid) ?? null);
    }
  } else if (al_truthy(xaDwPrefixP(lbl, "xfn:"))) {
    return al_sub(lbl, 4n, al_len(lbl));
  } else {
    return null;
  }
}

/**
 * `name` without the `.lambda<digits>` suffix `xa-dw-user-name` gives a lifted lambda: only the last `.lambda` (index
 * `best` once the scan from `i` ends, -1 when none) is cut, and only when digits alone follow it.
 */
export function xaDwStripLam(name: unknown, i: unknown, best: unknown): unknown {
  const d = stringFind(name, ".lambda", i);
  if ((d < 0n)) {
    if (((best > 0n) && al_truthy(xaDwDigits(name, al_wrap((best + 7n)))))) {
      return al_sub(name, 0n, best);
    } else {
      return name;
    }
  } else {
    return xaDwStripLam(name, al_wrap((d + 1n)), d);
  }
}

/** Strip IPA fixnum/PTW twin suffixes (`__fx`, `__fx_<digits>`, `__pwf`) from `name`, leaving other names unchanged. */
export function xaDwStripTwin(name: unknown): unknown {
  const n = al_len(name);
  const fx_2 = stringFind(name, "__fx", 0n);
  if (((fx_2 > 0n) &&
    ((al_wrap((fx_2 + 4n)) === n) ||
      ((al_wrap((fx_2 + 5n)) < n) &&
        (al_at(name, al_wrap((fx_2 + 4n))) === 95n) &&
        al_truthy(xaDwDigits(name, al_wrap((fx_2 + 5n)))))))) {
    return al_sub(name, 0n, fx_2);
  } else if (((n > 5n) && al_truthy(stringEqAt(name, al_wrap((n - 5n)), "__pwf")))) {
    return al_sub(name, 0n, al_wrap((n - 5n)));
  } else {
    return name;
  }
}

/**
 * Source owner of a user name for line lookup: a lifted lambda's owner (`xa-dw-strip-lam`), then for a trait
 * specialization (`<fn>__xat_<type>`, `<fn>__xat__chk`) or IPA twin (`__fx`, `__pwf`) its base function.
 */
export function xaDwLineKey(name: unknown): unknown {
  const base = xaDwStripTwin(xaDwStripLam(name, 0n, -1n));
  const x = stringFind(base, "__xat_", 0n);
  if ((x > 0n)) {
    return al_sub(base, 0n, x);
  } else {
    return base;
  }
}

/**
 * CFI seed kind of a function whose labels are `lbls`: 2 for the process entry `_start` and the `--acr` green-stack
 * entry trampolines (no return address), 1 for the trampoline continuation labels entered inside an established rbp
 * frame, else 0.
 */
export function xaDwSeedKind(lbls: unknown): unknown {
  if ((lbls === null)) {
    return 0n;
  } else if ((al_equal(head(lbls), "_start") ||
    al_equal(head(lbls), "rt_acr_ctx_trampoline") ||
    al_equal(head(lbls), "rt_acr_a64_ctx_trampoline"))) {
    return 2n;
  } else if ((al_equal(head(lbls), "rt_tail_guard_ret") || al_equal(head(lbls), "rt_try_catch"))) {
    return 1n;
  } else {
    return xaDwSeedKind(tail(lbls));
  }
}

/** Preferred display label among aliases: a user-code label first, else the shortest (then alphabetically first). */
export function xaDwPrimaryLabel(lbls: unknown, best: unknown): unknown {
  if ((lbls === null)) {
    return best;
  } else if ((best === null)) {
    return xaDwPrimaryLabel(tail(lbls), head(lbls));
  } else if ((al_truthy(xaDwPrefixP(head(lbls), "xfn")) && (!(al_truthy(xaDwPrefixP(best, "xfn")))))) {
    return xaDwPrimaryLabel(tail(lbls), head(lbls));
  } else if ((al_truthy(xaDwPrefixP(best, "xfn")) && (!(al_truthy(xaDwPrefixP(head(lbls), "xfn")))))) {
    return xaDwPrimaryLabel(tail(lbls), best);
  } else if ((al_len(head(lbls)) < al_len(best))) {
    return xaDwPrimaryLabel(tail(lbls), head(lbls));
  } else if (((al_len(head(lbls)) === al_len(best)) && al_truthy(xaDwStrLessP(head(lbls), best, 0n)))) {
    return xaDwPrimaryLabel(tail(lbls), head(lbls));
  } else {
    return xaDwPrimaryLabel(tail(lbls), best);
  }
}

/** Byte-wise lexicographic order of two strings of equal length from index `i`. */
export function xaDwStrLessP(a: unknown, b: unknown, i: unknown): unknown {
  if ((i >= al_len(a))) {
    return null;
  } else if ((al_at(a, i) < al_at(b, i))) {
    return true;
  } else if ((al_at(a, i) > al_at(b, i))) {
    return null;
  } else {
    return xaDwStrLessP(a, b, al_wrap((i + 1n)));
  }
}

/** First `(file . line)` of the runtime map `m` for any of the labels `lbls`, else `(pseudo . 1)`. */
export function xaDwRtLine(lbls: unknown, m: unknown, pseudo: unknown): unknown {
  if ((lbls === null)) {
    return cons(pseudo, 1n);
  } else if (m.has(head(lbls))) {
    return (m.get(head(lbls)) ?? null);
  } else {
    return xaDwRtLine(tail(lbls), m, pseudo);
  }
}

/**
 * Build the function records from ascending start addresses `starts` (the last ends at `hi`). `ctx` is
 * `#(addr->labels fid->name lambda->owner name->(file . line) init-line rt-name->(file . line) rt-pseudo-file)`;
 * user records take file indices of the program's sources, runtime records those of the runtime CU.
 */
export function xaDwFnRecords(starts: unknown, hi: unknown, ctx: unknown, acc: unknown): unknown {
  if ((starts === null)) {
    return reverse(acc);
  } else {
    const a = head(starts);
    const end = ((tail(starts) === null) ? hi : head(tail(starts)));
    const lbls = ((al_at(ctx, 0n)).get(a) ?? null);
    const prim = xaDwPrimaryLabel(lbls, null);
    const uname = xaDwUserName(prim, al_at(ctx, 1n), al_at(ctx, 2n));
    const topP = al_equal(prim, "xfn___air_top_init");
    const kf = ((uname === null) ? cons(null, xaDwRtLine(lbls, al_at(ctx, 5n), al_at(ctx, 6n))) : (al_truthy(topP) ? cons(true, ((al_at(ctx, 4n) < 0n) ? null : cons(1n, al_at(ctx, 4n)))) : xaDwUserFl(uname, ctx)));
    const fl = tail(kf);
    return xaDwFnRecords(tail(starts), hi, ctx, cons(
      [
        a,
        end,
        ((uname === null) ? prim : uname),
        head(kf),
        ((fl === null) ? 0n : head(fl)),
        ((fl === null) ? 0n : tail(fl)),
        xaDwSeedKind(lbls),
        lbls
      ],
      acc
    ));
  }
}

/**
 * `(kind . (file . line))` of the user-code function `uname`: its definition in the program sources (kind t), else
 * its embedded standard library definition (`pvec-push`, `get-or`, `xa-std-*`, ...) in the runtime sources (kind
 * `rt`: the runtime CU lines it, still under its source name), else kind t without a line for `xa-dw-fill-lines`.
 * The exact name goes first, so a real function named like a lifted lambda (`f.lambda0`) keeps its own definition.
 */
export function xaDwUserFl(uname: unknown, ctx: unknown): unknown {
  const key = xaDwLineKey(uname);
  const ufl = xaDwGet2(al_at(ctx, 3n), uname, key);
  const sfl = ((ufl === null) ? xaDwGet2(al_at(ctx, 5n), uname, key) : null);
  if ((sfl === null)) {
    return cons(true, ufl);
  } else {
    return cons(sym("rt"), sfl);
  }
}

/** Value of key `a` in map `m`, else of key `b` (nil when neither is present). */
export function xaDwGet2(m: unknown, a: unknown, b: unknown): unknown {
  const v = (m.get(a) ?? null);
  if ((v === null)) {
    return (m.get(b) ?? null);
  } else {
    return v;
  }
}

/** Function id of a record's `xfn_<fid>` label, or -1. */
export function xaDwRecFid(lbls: unknown): unknown {
  if ((lbls === null)) {
    return -1n;
  } else if ((al_truthy(xaDwPrefixP(head(lbls), "xfn_")) && al_truthy(xaDwDigits(head(lbls), 4n)))) {
    return xaDwDigits(head(lbls), 4n);
  } else {
    return xaDwRecFid(tail(lbls));
  }
}

/** fid -> `(file . line)` of the user records with a line. */
export function xaDwKnownFids(fs: unknown, m: unknown): unknown {
  if ((fs === null)) {
    return m;
  } else {
    const f = head(fs);
    const fid = xaDwRecFid(al_at(f, 7n));
    return xaDwKnownFids(tail(fs), (
      (al_eq(al_at(f, 3n), true) && (al_at(f, 5n) > 0n) && (fid >= 0n))
        ? mapPut(m, fid, cons(al_at(f, 4n), al_at(f, 5n)))
        : m
    ));
  }
}

/** Largest key of ascending `ks` below `u` (-1 when none). */
export function xaDwBelow(ks: unknown, u: unknown, best: unknown): unknown {
  if (((ks === null) || (head(ks) >= u))) {
    return best;
  } else {
    return xaDwBelow(tail(ks), u, head(ks));
  }
}

/** Smallest key of ascending `ks` above `u` (-1 when none). */
export function xaDwAbove(ks: unknown, u: unknown): unknown {
  if ((ks === null)) {
    return -1n;
  } else if ((head(ks) > u)) {
    return head(ks);
  } else {
    return xaDwAbove(tail(ks), u);
  }
}

/** Line of the first non-declaration form strictly between lines `lo` and `hi`, or 0. */
export function xaDwFormBetween(forms: unknown, lo: unknown, hi: unknown): unknown {
  if ((forms === null)) {
    return 0n;
  } else if (((head(head(forms)) > lo) && (head(head(forms)) < hi) && (!al_truthy(tail(head(forms)))))) {
    return head(head(forms));
  } else {
    return xaDwFormBetween(tail(forms), lo, hi);
  }
}

/**
 * `(file . line)` for the unnamed user function with id `u`, from the known fid map `km`, its ascending keys `ks`
 * and the file -> forms map `fm`; 1073741823 (past any source line) stands for "no upper neighbor in this file".
 */
export function xaDwFallbackLine(u: unknown, km: unknown, ks: unknown, fm: unknown): unknown {
  const lo = xaDwBelow(ks, u, -1n);
  const hi = xaDwAbove(ks, u);
  const lof = ((lo < 0n) ? null : (km.get(lo) ?? null));
  const hif = ((hi < 0n) ? null : (km.get(hi) ?? null));
  const file = (al_truthy(lof) ? head(lof) : (al_truthy(hif) ? head(hif) : 1n));
  const lol = ((al_truthy(lof) && (head(lof) === file)) ? tail(lof) : 0n);
  const hil = ((al_truthy(hif) && (head(hif) === file)) ? tail(hif) : 1073741823n);
  const between = xaDwFormBetween((fm.get(file) ?? null), lol, hil);
  return cons(
    file,
    ((between > 0n) ? between : ((lol > 0n) ? lol : ((hil < 1073741823n) ? hil : (() => {
      const fs = (fm.get(file) ?? null);
      if ((fs === null)) {
        return 1n;
      } else {
        return head(head(fs));
      }
    })())))
  );
}

/** Copy of record `f` with file and line. */
export function xaDwWithLine(f: unknown, fl: unknown): unknown {
  return [
    al_at(f, 0n),
    al_at(f, 1n),
    al_at(f, 2n),
    al_at(f, 3n),
    head(fl),
    tail(fl),
    al_at(f, 6n),
    al_at(f, 7n)
  ];
}

/**
 * Fill the lines of unnamed user records with an id (first pass) or a lambda owner (second pass, `nm` maps
 * names to `(file . line)`).
 */
export function xaDwFillPass(fs: unknown, km: unknown, ks: unknown, fm: unknown, nm: unknown, acc: unknown): unknown {
  if ((fs === null)) {
    return reverse(acc);
  } else {
    const f = head(fs);
    const fid = xaDwRecFid(al_at(f, 7n));
    const owner = ((nm === null) ? null : (nm.get(xaDwLineKey(al_at(f, 2n))) ?? null));
    return xaDwFillPass(tail(fs), km, ks, fm, nm, cons(
      (((!(al_truthy(al_at(f, 3n)))) || (al_at(f, 5n) > 0n)) ? f : (((nm === null) && (fid >= 0n)) ? xaDwWithLine(f, xaDwFallbackLine(fid, km, ks, fm)) : ((nm === null) ? f : (al_truthy(owner) ? xaDwWithLine(f, owner) : xaDwWithLine(f, cons(
        1n,
        (() => {
          const fs1 = (fm.get(1n) ?? null);
          if ((fs1 === null)) {
            return 1n;
          } else {
            return head(head(fs1));
          }
        })()
      )))))),
      acc
    ));
  }
}

/** name -> `(file . line)` of the lined user records. */
export function xaDwNameLines(fs: unknown, m: unknown): unknown {
  if ((fs === null)) {
    return m;
  } else {
    return xaDwNameLines(tail(fs), (
      (al_eq(al_at(head(fs), 3n), true) && (al_at(head(fs), 5n) > 0n))
        ? mapPut(m, al_at(head(fs), 2n), cons(al_at(head(fs), 4n), al_at(head(fs), 5n)))
        : m
    ));
  }
}

/** Records with a line for every user function (see the section comment). */
export function xaDwFillLines(fs: unknown, fm: unknown): unknown {
  const km = xaDwKnownFids(fs, new Map());
  const ks = xaDwcIsort(mapKeys(km));
  const p1 = xaDwFillPass(fs, km, ks, fm, null, null);
  return xaDwFillPass(p1, km, ks, fm, xaDwNameLines(p1, new Map()), null);
}

/**
 * Scan every readable program source of `paths` (file indices from 1) into one name -> `(file . line)` map;
 * returns `#(map init-line forms)` with the init line of the first (main) source and a file -> forms map. The
 * main source is scanned last, so its definitions win over same-named ones of the files it imports.
 */
/** @caps (!fs-ro !try) */
export function xaDwScanSources(paths: unknown): unknown {
  const r = xaDwScanFiles(tail(paths), 2n, new Map(), -1n, new Map());
  const m = xaDwScanFiles(((paths === null) ? null : [head(paths)]), 1n, al_at(r, 0n), -1n, al_at(r, 2n));
  return m;
}

/**
 * Scan `paths` with file indices from `file` into the map `m` and the file -> forms map `fm`; `init` is the init
 * line found for file 1. Returns `#(map init-line forms)`.
 */
/** @caps (!fs-ro !try) */
export function xaDwScanFiles(paths: unknown, file: unknown, m: unknown, init: unknown, fm: unknown): unknown {
  if ((paths === null)) {
    return [m, init, fm];
  } else {
    const r = xaTry(
      (() => {
        return readFile(head(paths));
      })
    );
    const txt = ((al_eq(al_at(r, 0n), sym("ok")) && stringp(al_at(r, 1n))) ? al_at(r, 1n) : null);
    const sr = ((txt === null) ? null : xaDwScanSource(txt, file, m));
    return xaDwScanFiles(tail(paths), al_wrap((file + 1n)), ((sr === null) ? m : al_at(sr, 0n)), ((al_truthy(sr) && (file === 1n)) ? al_at(sr, 1n) : init), ((sr === null) ? fm : mapPut(fm, file, al_at(sr, 2n))));
  }
}

/** Earliest of two `string-find` results (-1 = absent). */
export function xaDwMinPos(a: unknown, b: unknown): unknown {
  if ((a < 0n)) {
    return b;
  } else if ((b < 0n)) {
    return a;
  } else if ((a < b)) {
    return a;
  } else {
    return b;
  }
}

/**
 * Record every runtime definition site of runtime source `s` from byte `i` as `(name . offset)` entries: Alien-S
 * v2 routines (`routine "NAME"`, built literally or with `(list 'routine "NAME" ...)`), target-matching ASM labels
 * (`(label "NAME"` on x86-64; indented `(list 'lbl "NAME"` and `(cons '(lbl "NAME"` on AArch64), Typed Alien-S
 * definitions (`(def rt_NAME`) and embedded standard library functions (`(defun NAME` / `(defun-local NAME`).
 */
export function xaDwRtEntries(s: unknown, i: unknown, n: unknown, a64: unknown, acc: unknown): unknown {
  const r = stringFind(s, "routine \"", i);
  const l = (al_truthy(a64) ? -1n : stringFind(s, "(label \"", i));
  const a = (al_truthy(a64) ? stringFind(s, "\n    (list 'lbl \"", i) : -1n);
  const c = (al_truthy(a64) ? stringFind(s, "(cons '(lbl \"", i) : -1n);
  const d = stringFind(s, "(def rt_", i);
  const u = stringFind(s, "(defun ", i);
  const k = stringFind(s, "(defun-local ", i);
  const j = xaDwMinPos(xaDwMinPos(xaDwMinPos(r, l), xaDwMinPos(a, c)), xaDwMinPos(d, xaDwMinPos(u, k)));
  if ((j < 0n)) {
    return reverse(acc);
  } else if (((j === d) || (j === u) || (j === k))) {
    const b = al_wrap((j + ((j === d) ? 5n : ((j === u) ? 7n : 13n))));
    const e = ((b < n) ? xaStdScanAtom(s, al_wrap((b + 1n)), n) : b);
    return xaDwRtEntries(s, e, n, a64, (((b >= n) || al_truthy(xaStdIsDelim(al_at(s, b)))) ? acc : cons(cons(al_sub(s, b, e), j), acc)));
  } else {
    const q = al_wrap((stringFind(s, "\"", j) + 1n));
    const e = stringFind(s, "\"", q);
    const off = ((j === a) ? al_wrap((j + 1n)) : j);
    if ((e < 0n)) {
      return reverse(acc);
    } else {
      return xaDwRtEntries(s, al_wrap((e + 1n)), n, a64, cons(cons(al_sub(s, q, e), off), acc));
    }
  }
}

/**
 * Scan runtime source `s` of file index `file` into the name -> `(file . line)` map `m` for target `a64`
 * (a later definition of a name replaces an earlier one, as `xa-dw-lines-map` adds them).
 */
export function xaDwScanRtSource(s: unknown, file: unknown, m: unknown, a64: unknown): unknown {
  const ents = xaDwRtEntries(s, 0n, al_len(s), a64, null);
  const offs = xaDwEntsOffs(ents, null);
  const lm = xaDwOffLineMap(offs, xaDwOffsLines(s, offs, 0n, 1n, null), new Map());
  return xaDwLinesMap(xaDwEntsNames(ents, null), xaDwEntsLines(ents, lm, null), file, m);
}

/** Scan every readable runtime source of `paths` (file indices from 1) into one name -> `(file . line)` map for `a64`. */
/** @caps (!fs-ro !try) */
export function xaDwScanRtSources(paths: unknown, file: unknown, m: unknown, a64: unknown): unknown {
  if ((paths === null)) {
    return m;
  } else {
    const r = xaTry(
      (() => {
        return readFile(head(paths));
      })
    );
    const txt = ((al_eq(al_at(r, 0n), sym("ok")) && stringp(al_at(r, 1n))) ? al_at(r, 1n) : null);
    return xaDwScanRtSources(tail(paths), al_wrap((file + 1n)), ((txt === null) ? m : xaDwScanRtSource(txt, file, m, a64)), a64);
  }
}

/**
 * Lexically normalized form of absolute path `p` (other paths unchanged): empty and `.` segments dropped, each `..`
 * removing the segment before it (never above the root), no trailing slash ("/" for the root itself).
 */
export function xaDwNormPath(p: unknown): unknown {
  if ((!(stringp(p) && (al_len(p) > 0n) && (al_at(p, 0n) === 47n)))) {
    return p;
  } else {
    const segs = xaDwNormSegs(p, 1n, al_len(p), null);
    if ((segs === null)) {
      return "/";
    } else {
      return xaDwJoin(xaDwNormJoin(reverse(segs), null));
    }
  }
}

/** Push the segments of `p[i..n)` onto the reversed stack `acc`, applying the `.`, empty and `..` rules. */
export function xaDwNormSegs(p: unknown, i: unknown, n: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    const j = stringFind(p, "/", i);
    const e = ((j < 0n) ? n : j);
    const seg = al_sub(p, i, e);
    return xaDwNormSegs(p, al_wrap((e + 1n)), n, (((al_len(seg) === 0n) || al_equal(seg, ".")) ? acc : (al_equal(seg, "..") ? ((acc === null) ? acc : tail(acc)) : cons(seg, acc))));
  }
}

/** `("/" a "/" b ...)` from the segments `(a b ...)`. */
export function xaDwNormJoin(segs: unknown, acc: unknown): unknown {
  if ((segs === null)) {
    return reverse(acc);
  } else {
    return xaDwNormJoin(tail(segs), cons(head(segs), cons("/", acc)));
  }
}

/** `xa-dw-norm-path` over a list of paths. */
export function xaDwNormAll(ps: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return reverse(acc);
  } else {
    return xaDwNormAll(tail(ps), cons(xaDwNormPath(head(ps)), acc));
  }
}

/** The prefix maps with each old prefix made absolute against the compilation directory `cdir` and normalized. */
export function xaDwResolveMaps(maps: unknown, cdir: unknown, acc: unknown): unknown {
  if ((maps === null)) {
    return reverse(acc);
  } else {
    const old = head(head(maps));
    const abs_2 = (((al_len(old) > 0n) && (al_at(old, 0n) === 47n)) ? old : (cdir + ("/" + old)));
    return xaDwResolveMaps(tail(maps), cdir, cons(cons(xaDwNormPath(abs_2), tail(head(maps))), acc));
  }
}

/** The first `(old . new)` of `maps` whose old is `p` itself or a directory prefix of it, or nil. */
export function xaDwMapFind(maps: unknown, p: unknown): unknown {
  if ((maps === null)) {
    return null;
  } else if (al_truthy(xaDwDirPrefixP(p, head(head(maps))))) {
    return head(maps);
  } else {
    return xaDwMapFind(tail(maps), p);
  }
}

/** True when the non-empty `old` equals `p` or is a prefix of it ending at a `/` boundary. */
export function xaDwDirPrefixP(p: unknown, old: unknown): unknown {
  const n = al_len(old);
  return (
    (n > 0n)
      ? (
        al_truthy(xaDwPrefixP(p, old))
          ? (
            al_bool((n === al_len(p))) ||
            (al_bool((al_at(old, al_wrap((n - 1n))) === 47n)) || al_bool((al_at(p, n) === 47n)))
          )
          : null
      )
      : null
  );
}

/**
 * `p` with the prefix of its first matching map replaced, else `p`. The remainder keeps exactly one `/` between
 * the new prefix and the rest of the path (the old prefix may be the root, the new one may end in `/`).
 */
export function xaDwMapPath(maps: unknown, p: unknown): unknown {
  const m = xaDwMapFind(maps, p);
  if ((m === null)) {
    return p;
  } else {
    const rest0 = al_sub(p, al_len(head(m)), al_len(p));
    const rest = (((al_len(rest0) > 0n) && (!(al_at(rest0, 0n) === 47n))) ? ("/" + rest0) : rest0);
    const nw = tail(m);
    const nn = al_len(nw);
    const nw2 = (
      ((nn > 0n) && (al_at(nw, al_wrap((nn - 1n))) === 47n) && (al_len(rest) > 0n))
        ? al_sub(nw, 0n, al_wrap((nn - 1n)))
        : nw
    );
    return (nw2 + rest);
  }
}

/** `xa-dw-map-path` over a list of paths. */
export function xaDwMapAll(maps: unknown, ps: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return reverse(acc);
  } else {
    return xaDwMapAll(maps, tail(ps), cons(xaDwMapPath(maps, head(ps)), acc));
  }
}

/** Paths relative to `root` (each `root/...` loses that prefix; others stay as they are). */
export function xaDwRelAll(root: unknown, ps: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return reverse(acc);
  } else {
    const p = head(ps);
    const r = (stringp(root) ? (root + "/") : null);
    return xaDwRelAll(root, tail(ps), cons(((al_truthy(r) && al_truthy(xaDwPrefixP(p, r))) ? al_sub(p, al_len(r), al_len(p)) : p), acc));
  }
}

/**
 * Displayed names of the `-g` source description `(comp-dir programs runtimes maps runtime-root)`:
 * `#(comp-dir programs runtime-comp-dir runtimes)`, normalized and mapped (relative map prefixes resolved against
 * comp-dir). The runtime compilation directory is the mapped checkout root when a map covers it, else "." (runtime
 * file names are then `src/...` relative to wherever the debugger runs).
 */
export function xaDwDisplay(dbg: unknown): unknown {
  const cdir = xaDwNormPath(nth(0n, dbg));
  const maps = xaDwResolveMaps(nth(3n, dbg), (stringp(cdir) ? cdir : "/"), null);
  const root = (stringp(nth(4n, dbg)) ? xaDwNormPath(nth(4n, dbg)) : null);
  return [
    xaDwMapPath(maps, cdir),
    xaDwMapAll(maps, xaDwNormAll(nth(1n, dbg), null), null),
    ((stringp(root) && al_truthy(xaDwMapFind(maps, root))) ? xaDwMapPath(maps, root) : "."),
    xaDwRelAll(nth(4n, dbg), nth(2n, dbg), null)
  ];
}

/** Producer string of the compile units. */
export function xaDwProducer(): unknown {
  return "Alien compiler (alien -g, DWARF 4 statement lines)";
}

/**
 * DWARF language code of the CUs: the start of the user range (0x8000), so consumers treat the source as an
 * unknown language instead of applying C or assembler conventions.
 */
export function xaDwLang(): unknown {
  return 32768n;
}

/** Initialize a deduplicated `.debug_str` builder `#(str->off chunks-rev next-off)` with the empty string at 0. */
export function xaDwStrtabNew(): unknown {
  return [mapPut(new Map(), "", 0n), [xaDwU8(0n)], 1n];
}

/** Intern string `s` in `.debug_str` builder `st`, returning `(offset . new-st)`. */
export function xaDwStrtabAdd(s: unknown, st: unknown): unknown {
  const m = al_at(st, 0n);
  const hit = (m.get(s) ?? null);
  if (numberp(hit)) {
    return cons(hit, st);
  } else {
    const off = al_at(st, 2n);
    return cons(
      off,
      [mapPut(m, s, off), cons(xaDwCstr(s), al_at(st, 1n)), al_wrap((off + al_wrap((al_len(s) + 1n))))]
    );
  }
}

/** Finalize `.debug_str` builder `st` into one byte string. */
export function xaDwStrtabBytes(st: unknown): unknown {
  return xaDwJoin(reverse(al_at(st, 1n)));
}

/** Module prefix up to and including the last `/` in `s`, or `""` when unqualified. */
export function xaDwModPfx(s: unknown, i: unknown, last: unknown): unknown {
  if ((i >= al_len(s))) {
    if ((last < 0n)) {
      return "";
    } else {
      return al_sub(s, 0n, al_wrap((last + 1n)));
    }
  } else {
    return xaDwModPfx(s, al_wrap((i + 1n)), ((al_at(s, i) === 47n) ? i : last));
  }
}

/** Resolve non-generic `(type Name Target)` alias chains up to `depth` steps (cycle-safe), honoring module prefix `pfx`. */
export function xaDwResolveAlias(nm: unknown, aliases: unknown, pfx: unknown, depth: unknown): unknown {
  if (((depth <= 0n) || (aliases === null))) {
    return nm;
  } else {
    const q = (al_bool((al_len(pfx) > 0n)) && al_bool((stringFind(nm, "/", 0n) < 0n)));
    const hit = (al_truthy(q) ? (aliases.get((pfx + nm)) ?? null) : null);
    const tgt = (stringp(hit) ? hit : (aliases.get(nm) ?? null));
    if (((!stringp(tgt)) || al_equal(tgt, nm))) {
      return nm;
    } else {
      const npfx = ((stringFind(nm, "/", 0n) >= 0n) ? xaDwModPfx(nm, 0n, -1n) : pfx);
      return xaDwResolveAlias(tgt, aliases, npfx, al_wrap((depth - 1n)));
    }
  }
}

/** Map a declared struct field type name (resolving `(type ...)` aliases) to a raw-unbox key (`"i64"`, `"f64"`, `"val"`). */
export function xaDwFieldTy(tname: unknown, aliases: unknown, pfx: unknown): unknown {
  const s = xaDwResolveAlias(stringDowncase(tname), aliases, pfx, 16n);
  if ((al_equal(s, "i64") || al_equal(s, "fixnum"))) {
    return "i64";
  } else if ((al_equal(s, "f64") || al_equal(s, "float"))) {
    return "f64";
  } else {
    return "val";
  }
}

/** True when lowercased symbol `s` is a built-in type name or `!T` unique container type. */
export function xaDwBuiltinTyP(s: unknown): unknown {
  if (((al_len(s) > 1n) && (al_at(s, 0n) === 33n))) {
    return xaTypeFbipBaseP(al_sub(s, 1n, al_len(s)));
  } else if (al_truthy(xaNumPrimNameP(s))) {
    return true;
  } else if (al_truthy(xaBuiltinTypeNameP(s))) {
    return al_bool((!(al_equal(s, "values") ||
      al_equal(s, "struct") ||
      al_equal(s, "data") ||
      al_equal(s, "type") ||
      al_equal(s, "module") ||
      al_equal(s, "import") ||
      al_equal(s, "t") ||
      al_equal(s, "nil") ||
      al_equal(s, "_") ||
      al_equal(s, "?") ||
      al_equal(s, "or") ||
      al_equal(s, "tuple"))));
  } else {
    return null;
  }
}

/**
 * True when lowercased symbol `s` is a type expression in a 2-element struct field spec `(a b)`.
 * Mirrors `xa-mac-field-texpr-p-in`: built-in type, qualified `mod/Type`, generic type param, or declared type name.
 */
export function xaDwTexprSymP(s: unknown, tnames: unknown, tpset: unknown, pfx: unknown): unknown {
  return al_or(
    xaDwBuiltinTyP(s),
    () => (
      al_bool((stringFind(s, "/", 0n) >= 0n)) ||
      (
        al_bool(tpset.has(s)) ||
        (al_bool(tnames.has(s)) || (al_bool((al_len(pfx) > 0n)) && al_bool(tnames.has((pfx + s)))))
      )
    )
  );
}

/** True when every `(fname . fty)` pair in `fs` has field type `want`. */
export function xaDwAllFieldTyP(fs: unknown, want: unknown): unknown {
  if ((fs === null)) {
    return true;
  } else if (al_equal(tail(head(fs)), want)) {
    return xaDwAllFieldTyP(tail(fs), want);
  } else {
    return null;
  }
}

/** Read items inside a parenthesized list from `i` up to `)` as forward `(sym-str . is-list-p)` pairs. */
export function xaDwListItems(s: unknown, i: unknown, n: unknown, acc: unknown): unknown {
  const j = xaDwSkipWs(s, i, n);
  if (((j >= n) || (al_at(s, j) === 41n))) {
    return reverse(acc);
  } else if ((al_at(s, j) === 40n)) {
    const r = xaDwReadSym(s, al_wrap((j + 1n)), n);
    return xaDwListItems(s, xaDwSkipDatum(s, j, n, 0n), n, cons(cons(((r === null) ? "any" : head(r)), true), acc));
  } else {
    const r = xaDwReadSym(s, j, n);
    return xaDwListItems(s, xaDwSkipDatum(s, j, n, 0n), n, ((r === null) ? acc : cons(cons(head(r), null), acc)));
  }
}

/** Build a map of generic type parameter names from `(Name a ...)` header items `cdr-items`. */
export function xaDwTparamsMap(items: unknown, m: unknown): unknown {
  if ((items === null)) {
    return m;
  } else {
    return xaDwTparamsMap(tail(items), mapPut(m, head(head(items)), true));
  }
}

/** Append untyped `(name . "val")` pairs for each `(sym . is-list-p)` item in `xs` onto `acc`. */
export function xaDwUntypedItems(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else {
    return xaDwUntypedItems(tail(xs), cons(cons(head(head(xs)), "val"), acc));
  }
}

/**
 * Parse struct/variant field specs from `i` to `)` into ordered `(field-name . type-key)` pairs.
 * Mirrors `xa-mac-field-texpr-p-in`: a sole parenthesized form `(a b ...)` is a single typed field only when
 * its tail is empty or a refinement list and `b` is a list or recognized type name; otherwise it is a grouped
 * untyped field list `(defstruct pt (x y))`. ADT variants (`data-p` non-nil) never use grouped lists.
 */
export function xaDwStructFieldSpecs(s: unknown, i: unknown, n: unknown, dataP: unknown, tnames: unknown, aliases: unknown, tpset: unknown, pfx: unknown, acc: unknown): unknown {
  const j = xaDwSkipWs(s, i, n);
  if (((j >= n) || (al_at(s, j) === 41n))) {
    return reverse(acc);
  } else if ((al_at(s, j) === 40n)) {
    const nxt = xaDwSkipDatum(s, j, n, 0n);
    const more = (() => {
      const k = xaDwSkipWs(s, nxt, n);
      return (al_bool((k < n)) && al_bool((!(al_at(s, k) === 41n))));
    })();
    const items = xaDwListItems(s, al_wrap((j + 1n)), n, null);
    const nxs = al_len(items);
    const tailOk = (
      (nxs === 2n)
        ? true
        : al_or(
          ((nxs === 3n) ? tail(nth(2n, items)) : null),
          () => (al_bool((nxs >= 3n)) && al_equal(head(nth(2n, items)), ":where"))
        )
    );
    const texprOk = (
      (nxs >= 2n)
        ? al_or(tail(nth(1n, items)), () => xaDwTexprSymP(head(nth(1n, items)), tnames, tpset, pfx))
        : null
    );
    if ((items === null)) {
      return xaDwStructFieldSpecs(s, nxt, n, dataP, tnames, aliases, tpset, pfx, acc);
    } else if (al_truthy(dataP)) {
      return xaDwStructFieldSpecs(s, nxt, n, dataP, tnames, aliases, tpset, pfx, cons(cons(head(nth(0n, items)), "val"), acc));
    } else if ((al_truthy(more) || (!(acc === null)) || (al_truthy(tailOk) && al_truthy(texprOk)))) {
      return xaDwStructFieldSpecs(s, nxt, n, dataP, tnames, aliases, tpset, pfx, cons(
        cons(
          head(nth(0n, items)),
          (pairp(tail(items)) ? xaDwFieldTy(head(nth(1n, items)), aliases, pfx) : "val")
        ),
        acc
      ));
    } else {
      return xaDwStructFieldSpecs(s, nxt, n, dataP, tnames, aliases, tpset, pfx, xaDwUntypedItems(items, acc));
    }
  } else {
    const r = xaDwReadSym(s, j, n);
    return xaDwStructFieldSpecs(s, xaDwSkipDatum(s, j, n, 0n), n, dataP, tnames, aliases, tpset, pfx, ((r === null) ? acc : cons(cons(head(r), "val"), acc)));
  }
}

/**
 * Convert `(fname . fty)` pairs into `#(fname fty byte-offset)` records starting at `off` (8-byte stride).
 * When `force-val` is non-nil (boxed structs and ADTs), every field has type `"val"` (`aln_value`).
 */
export function xaDwMakeFieldRecs(fs: unknown, off: unknown, forceVal: unknown, acc: unknown): unknown {
  if ((fs === null)) {
    return reverse(acc);
  } else {
    const fty = (al_truthy(forceVal) ? "val" : tail(head(fs)));
    return xaDwMakeFieldRecs(tail(fs), al_wrap((off + 8n)), forceVal, cons([head(head(fs)), fty, off], acc));
  }
}

/** Collect compound struct specs for a `data` ADT's variants from `i` to `)`. */
export function xaDwDataStructSpecs(s: unknown, i: unknown, n: unknown, pfx: unknown, tnames: unknown, aliases: unknown, acc: unknown): unknown {
  const j = xaDwSkipWs(s, i, n);
  if (((j >= n) || (al_at(s, j) === 41n))) {
    return acc;
  } else if ((al_at(s, j) === 40n)) {
    const nxt = xaDwSkipDatum(s, j, n, 0n);
    const r = xaDwReadSym(s, al_wrap((j + 1n)), n);
    if ((r === null)) {
      return xaDwDataStructSpecs(s, nxt, n, pfx, tnames, aliases, acc);
    } else {
      const vn = (pfx + head(r));
      const fs = xaDwStructFieldSpecs(s, tail(r), n, true, tnames, aliases, new Map(), pfx, null);
      const frecs = cons(["_tag", "val", 16n], xaDwMakeFieldRecs(fs, 24n, true, null));
      const bsz = al_wrap((24n + al_wrap((8n * al_len(fs)))));
      return xaDwDataStructSpecs(s, nxt, n, pfx, tnames, aliases, cons([vn, ("data-var:" + stringDowncase(vn)), bsz, frecs], acc));
    }
  } else {
    return xaDwDataStructSpecs(s, xaDwSkipDatum(s, j, n, 0n), n, pfx, tnames, aliases, acc);
  }
}

/**
 * Extract struct/ADT specs from one list form starting at `j` with head `hd` ending at `he`.
 * Non-generic structs with 1..6 all-`i64` or all-`f64` fields (after resolving `(type ...)` aliases) use
 * unboxed layout at offset 16; all other structs and ADTs use boxed `vec` layout at offset 24 (ADT `_tag` at 16).
 */
export function xaDwFormStructs(s: unknown, n: unknown, hd: unknown, he: unknown, pfx: unknown, tnames: unknown, aliases: unknown, acc: unknown): unknown {
  if ((al_equal(hd, "struct") || al_equal(hd, "defstruct"))) {
    const k = xaDwSkipWs(s, he, n);
    const isGen = (al_bool((k < n)) && al_bool((al_at(s, k) === 40n)));
    const nm = xaDwReadDefName(s, he, n);
    const tpset = (
      al_truthy(isGen)
        ? xaDwTparamsMap(tail(xaDwListItems(s, al_wrap((k + 1n)), n, null)), new Map())
        : new Map()
    );
    const after = xaDwSkipDatum(s, k, n, 0n);
    if ((nm === null)) {
      return acc;
    } else {
      const qn = (pfx + nm);
      const fs = xaDwStructFieldSpecs(s, after, n, null, tnames, aliases, tpset, pfx, null);
      const nf = al_len(fs);
      const isRaw = (
        (!al_truthy(isGen))
          ? (
            (nf >= 1n)
              ? ((nf <= 6n) ? al_or(xaDwAllFieldTyP(fs, "i64"), () => xaDwAllFieldTyP(fs, "f64")) : null)
              : null
          )
          : null
      );
      const frecs = (
        al_truthy(isRaw)
          ? xaDwMakeFieldRecs(fs, 16n, null, null)
          : xaDwMakeFieldRecs(fs, 24n, true, null)
      );
      const bsz = al_wrap(((al_truthy(isRaw) ? 16n : 24n) + al_wrap((8n * nf))));
      return cons([qn, ("struct:" + stringDowncase(qn)), bsz, frecs], acc);
    }
  } else if (al_equal(hd, "data")) {
    const k = xaDwSkipWs(s, he, n);
    const nm = xaDwReadDefName(s, he, n);
    const after = xaDwSkipDatum(s, k, n, 0n);
    if ((nm === null)) {
      return acc;
    } else {
      const qn = (pfx + nm);
      const base = [qn, ("struct:" + stringDowncase(qn)), 24n, [["_tag", "val", 16n]]];
      return xaDwDataStructSpecs(s, after, n, pfx, tnames, aliases, cons(base, acc));
    }
  } else {
    return acc;
  }
}

/**
 * Record declared type names (`struct`/`defstruct`/`data`/`newtype`/`type`) and non-generic `(type Name Target)`
 * aliases from one list form into `(tnames . aliases)`.
 */
export function xaDwTdeclForm(s: unknown, n: unknown, hd: unknown, he: unknown, pfx: unknown, st: unknown): unknown {
  if ((al_equal(hd, "struct") ||
    al_equal(hd, "defstruct") ||
    al_equal(hd, "data") ||
    al_equal(hd, "newtype"))) {
    const nm = xaDwReadDefName(s, he, n);
    if ((nm === null)) {
      return st;
    } else {
      return cons(mapPut(head(st), (pfx + nm), true), tail(st));
    }
  } else if (al_equal(hd, "type")) {
    const k = xaDwSkipWs(s, he, n);
    const isGen = (al_bool((k < n)) && al_bool((al_at(s, k) === 40n)));
    const nm = xaDwReadDefName(s, he, n);
    if ((nm === null)) {
      return st;
    } else {
      const qn = (pfx + nm);
      const tn1 = mapPut(head(st), qn, true);
      const after = xaDwSkipDatum(s, k, n, 0n);
      const tgt = (al_truthy(isGen) ? null : xaDwReadDefName(s, after, n));
      return cons(tn1, (stringp(tgt) ? mapPut(tail(st), qn, tgt) : tail(st)));
    }
  } else {
    return st;
  }
}

/** Scan `(module m ...)` body forms from `i` to `)` for type declarations and aliases into `(tnames . aliases)`. */
export function xaDwTdeclMod(s: unknown, i: unknown, n: unknown, pfx: unknown, st: unknown): unknown {
  const j = xaDwSkipWs(s, i, n);
  if (((j >= n) || (al_at(s, j) === 41n))) {
    return st;
  } else if ((al_at(s, j) === 40n)) {
    const h = xaDwReadSym(s, al_wrap((j + 1n)), n);
    return xaDwTdeclMod(s, xaDwSkipDatum(s, j, n, 0n), n, pfx, ((h === null) ? st : xaDwTdeclForm(s, n, head(h), tail(h), pfx, st)));
  } else {
    return xaDwTdeclMod(s, xaDwSkipDatum(s, j, n, 0n), n, pfx, st);
  }
}

/** Scan top-level forms of source text `s` from `i` for type declarations and aliases into `(tnames . aliases)`. */
export function xaDwTdeclTop(s: unknown, i: unknown, n: unknown, st: unknown): unknown {
  const j = xaDwSkipWs(s, i, n);
  if ((j >= n)) {
    return st;
  } else {
    const e = xaDwSkipDatum(s, j, n, 0n);
    const h = ((al_at(s, j) === 40n) ? xaDwReadSym(s, al_wrap((j + 1n)), n) : null);
    const hd = ((h === null) ? "" : head(h));
    if (al_equal(hd, "module")) {
      const m = xaDwReadSym(s, tail(h), n);
      return xaDwTdeclTop(s, e, n, ((m === null) ? st : xaDwTdeclMod(s, tail(m), n, (head(m) + "/"), st)));
    } else if ((h === null)) {
      return xaDwTdeclTop(s, e, n, st);
    } else {
      return xaDwTdeclTop(s, e, n, xaDwTdeclForm(s, n, hd, tail(h), "", st));
    }
  }
}

/** Scan `(module m ...)` body forms from `i` to `)` for `defstruct`/`struct`/`data` declarations. */
export function xaDwScanStructsMod(s: unknown, i: unknown, n: unknown, pfx: unknown, tnames: unknown, aliases: unknown, acc: unknown): unknown {
  const j = xaDwSkipWs(s, i, n);
  if (((j >= n) || (al_at(s, j) === 41n))) {
    return acc;
  } else if ((al_at(s, j) === 40n)) {
    const h = xaDwReadSym(s, al_wrap((j + 1n)), n);
    return xaDwScanStructsMod(s, xaDwSkipDatum(s, j, n, 0n), n, pfx, tnames, aliases, ((h === null) ? acc : xaDwFormStructs(s, n, head(h), tail(h), pfx, tnames, aliases, acc)));
  } else {
    return xaDwScanStructsMod(s, xaDwSkipDatum(s, j, n, 0n), n, pfx, tnames, aliases, acc);
  }
}

/** Scan top-level forms of source text `s` from `i` for `defstruct`/`struct`/`data` declarations. */
export function xaDwScanStructsTop(s: unknown, i: unknown, n: unknown, tnames: unknown, aliases: unknown, acc: unknown): unknown {
  const j = xaDwSkipWs(s, i, n);
  if ((j >= n)) {
    return acc;
  } else {
    const e = xaDwSkipDatum(s, j, n, 0n);
    const h = ((al_at(s, j) === 40n) ? xaDwReadSym(s, al_wrap((j + 1n)), n) : null);
    const hd = ((h === null) ? "" : head(h));
    if (al_equal(hd, "module")) {
      const m = xaDwReadSym(s, tail(h), n);
      return xaDwScanStructsTop(s, e, n, tnames, aliases, ((m === null) ? acc : xaDwScanStructsMod(s, tail(m), n, (head(m) + "/"), tnames, aliases, acc)));
    } else if ((h === null)) {
      return xaDwScanStructsTop(s, e, n, tnames, aliases, acc);
    } else {
      return xaDwScanStructsTop(s, e, n, tnames, aliases, xaDwFormStructs(s, n, hd, tail(h), "", tnames, aliases, acc));
    }
  }
}

/** Read readable source files from `paths` into a forward list of texts. */
/** @caps (!fs-ro !try) */
export function xaDwReadTexts(paths: unknown, acc: unknown): unknown {
  if ((paths === null)) {
    return reverse(acc);
  } else {
    const r = xaTry(
      (() => {
        return readFile(head(paths));
      })
    );
    const txt = ((al_eq(al_at(r, 0n), sym("ok")) && stringp(al_at(r, 1n))) ? al_at(r, 1n) : null);
    return xaDwReadTexts(tail(paths), ((txt === null) ? acc : cons(txt, acc)));
  }
}

/** Pass 1 over source texts `txts`: collect `(tnames . aliases)`. */
export function xaDwTdeclTexts(txts: unknown, st: unknown): unknown {
  if ((txts === null)) {
    return st;
  } else {
    const txt = head(txts);
    const n = al_len(txt);
    const s0 = (((n >= 2n) && al_truthy(stringEqAt(txt, 0n, "#!"))) ? xaStdTokComment(txt, 2n, n) : 0n);
    return xaDwTdeclTexts(tail(txts), xaDwTdeclTop(txt, s0, n, st));
  }
}

/** Pass 2 over source texts `txts`: collect reversed `#(name key byte-size fields)` struct/ADT specs. */
export function xaDwScanStructsTexts(txts: unknown, tnames: unknown, aliases: unknown, acc: unknown): unknown {
  if ((txts === null)) {
    return acc;
  } else {
    const txt = head(txts);
    const n = al_len(txt);
    const s0 = (((n >= 2n) && al_truthy(stringEqAt(txt, 0n, "#!"))) ? xaStdTokComment(txt, 2n, n) : 0n);
    return xaDwScanStructsTexts(tail(txts), tnames, aliases, xaDwScanStructsTop(txt, s0, n, tnames, aliases, acc));
  }
}

/** Deduplicate reversed struct/ADT specs by key (later definition wins) and return in declaration order. */
export function xaDwDedupStructs(rev: unknown, seen: unknown, acc: unknown): unknown {
  if ((rev === null)) {
    return acc;
  } else {
    const sp = head(rev);
    const k = al_at(sp, 1n);
    if (seen.has(k)) {
      return xaDwDedupStructs(tail(rev), seen, acc);
    } else {
      return xaDwDedupStructs(tail(rev), mapPut(seen, k, true), cons(sp, acc));
    }
  }
}

/** Scan all program source files `paths` for `defstruct`/`struct`/`data` specs (main source last so it wins). */
/** @caps (!fs-ro !try) */
export function xaDwScanStructs(paths: unknown): unknown {
  if ((paths === null)) {
    return null;
  } else {
    const ordered = append(tail(paths), [head(paths)]);
    const txts = xaDwReadTexts(ordered, null);
    const td = xaDwTdeclTexts(txts, cons(new Map(), new Map()));
    const a2 = xaDwScanStructsTexts(txts, head(td), tail(td), null);
    return xaDwDedupStructs(a2, new Map(), null);
  }
}

/**
 * The abbreviation table (all string attributes use `DW_FORM_strp` = 14 into `.debug_str`):
 * 1 CU, 2 subprogram (decl, no kids), 3 subprogram (no decl, no kids), 4 subprogram (decl, frame_base, kids),
 * 5 formal_parameter (loclist), 6 formal_parameter (no loc), 7 base_type,
 * 8 variable (loclist), 9 variable (exprloc), 10 abstract subprogram (DW_INL_inlined),
 * 11 inlined_subroutine (no kids), 12 inlined_subroutine (with kids), 13 lexical_block (with kids),
 * 14 structure_type (with member kids), 15 member, 16 pointer_type.
 */
export function xaDwAbbrev(): unknown {
  return xaDwcBytes(
    reverse(
      [
        1n,
        17n,
        1n,
        37n,
        14n,
        19n,
        5n,
        3n,
        14n,
        27n,
        14n,
        17n,
        1n,
        85n,
        23n,
        16n,
        23n,
        0n,
        0n,
        2n,
        46n,
        0n,
        3n,
        14n,
        58n,
        15n,
        59n,
        15n,
        17n,
        1n,
        18n,
        6n,
        0n,
        0n,
        3n,
        46n,
        0n,
        3n,
        14n,
        17n,
        1n,
        18n,
        6n,
        0n,
        0n,
        4n,
        46n,
        1n,
        3n,
        14n,
        58n,
        15n,
        59n,
        15n,
        17n,
        1n,
        18n,
        6n,
        64n,
        24n,
        0n,
        0n,
        5n,
        5n,
        0n,
        3n,
        14n,
        73n,
        19n,
        2n,
        23n,
        0n,
        0n,
        6n,
        5n,
        0n,
        3n,
        14n,
        73n,
        19n,
        0n,
        0n,
        7n,
        36n,
        0n,
        3n,
        14n,
        62n,
        11n,
        11n,
        11n,
        0n,
        0n,
        8n,
        52n,
        0n,
        3n,
        14n,
        58n,
        15n,
        59n,
        15n,
        73n,
        19n,
        2n,
        23n,
        0n,
        0n,
        9n,
        52n,
        0n,
        3n,
        14n,
        58n,
        15n,
        59n,
        15n,
        73n,
        19n,
        2n,
        24n,
        0n,
        0n,
        10n,
        46n,
        0n,
        3n,
        14n,
        58n,
        15n,
        59n,
        15n,
        32n,
        11n,
        0n,
        0n,
        11n,
        29n,
        0n,
        49n,
        19n,
        17n,
        1n,
        18n,
        6n,
        88n,
        15n,
        89n,
        15n,
        0n,
        0n,
        12n,
        29n,
        1n,
        49n,
        19n,
        17n,
        1n,
        18n,
        6n,
        88n,
        15n,
        89n,
        15n,
        0n,
        0n,
        13n,
        11n,
        1n,
        17n,
        1n,
        18n,
        6n,
        0n,
        0n,
        14n,
        19n,
        1n,
        3n,
        14n,
        11n,
        15n,
        0n,
        0n,
        15n,
        13n,
        0n,
        3n,
        14n,
        73n,
        19n,
        56n,
        15n,
        0n,
        0n,
        16n,
        15n,
        0n,
        11n,
        11n,
        73n,
        19n,
        0n,
        0n,
        0n
      ]
    )
  );
}

/** Emit one DWARF 4 base type (`DW_TAG_base_type`, abbrev 7) into `st`, returning `#(bytes st1 rels1)`. */
export function xaDwOneBaseType(name: unknown, enc: unknown, sz: unknown, pos: unknown, st: unknown, elfRel: unknown, rels: unknown): unknown {
  const sr = xaDwStrtabAdd(name, st);
  const b = xaDwJoin([xaDwU8(7n), xaDwU32(head(sr)), xaDwU8(enc), xaDwU8(sz)]);
  const r1 = (al_truthy(elfRel) ? cons([al_wrap((pos + 1n)), 10n, sym("str"), head(sr)], rels) : rels);
  return [b, tail(sr), r1];
}

/**
 * Emit the four Alien DWARF base types (`aln_value`, `i64`, `f64`, `b1`) starting at CU offset `off` (section
 * offset `pos`): returns `#(bytes type-key->cu-offset-map st1 rels1)`.
 */
export function xaDwBaseTypesSt(off: unknown, pos: unknown, st: unknown, elfRel: unknown, rels: unknown): unknown {
  const r0 = xaDwOneBaseType("aln_value", 5n, 8n, pos, st, elfRel, rels);
  const o1 = al_wrap((off + 7n));
  const p1 = al_wrap((pos + 7n));
  const r1 = xaDwOneBaseType("i64", 5n, 8n, p1, al_at(r0, 1n), elfRel, al_at(r0, 2n));
  const o2 = al_wrap((o1 + 7n));
  const p2 = al_wrap((p1 + 7n));
  const r2 = xaDwOneBaseType("f64", 4n, 8n, p2, al_at(r1, 1n), elfRel, al_at(r1, 2n));
  const o3 = al_wrap((o2 + 7n));
  const p3 = al_wrap((p2 + 7n));
  const r3 = xaDwOneBaseType("b1", 2n, 1n, p3, al_at(r2, 1n), elfRel, al_at(r2, 2n));
  const tm = mapPut(mapPut(mapPut(mapPut(new Map(), "val", off), "i64", o1), "f64", o2), "b1", o3);
  return [
    xaDwJoin([al_at(r0, 0n), al_at(r1, 0n), al_at(r2, 0n), al_at(r3, 0n)]),
    tm,
    al_at(r3, 1n),
    al_at(r3, 2n)
  ];
}

/** Emit `DW_TAG_member` DIEs (abbrev 15) for struct fields `fs` at section offset `pos`, returning `#(bytes st1 rels1)`. */
export function xaDwStructMembers(fs: unknown, tyMap: unknown, pos: unknown, st: unknown, elfRel: unknown, rels: unknown, parts: unknown): unknown {
  if ((fs === null)) {
    return [xaDwJoin(reverse(parts)), st, rels];
  } else {
    const f = head(fs);
    const sr = xaDwStrtabAdd(al_at(f, 0n), st);
    const t0 = (tyMap.get(al_at(f, 1n)) ?? null);
    const ty = (numberp(t0) ? t0 : (tyMap.get("val") ?? null));
    const die = xaDwJoin([xaDwU8(15n), xaDwU32(head(sr)), xaDwU32(ty), xaDwUleb(al_at(f, 2n))]);
    const r1 = (al_truthy(elfRel) ? cons([al_wrap((pos + 1n)), 10n, sym("str"), head(sr)], rels) : rels);
    return xaDwStructMembers(tail(fs), tyMap, al_wrap((pos + al_len(die))), tail(sr), elfRel, r1, cons(die, parts));
  }
}

/**
 * Emit `DW_TAG_structure_type` + `DW_TAG_member` + `DW_TAG_pointer_type` DIEs for struct/ADT specs `specs`
 * starting at CU offset `off` (section offset `pos`), updating `ty-map` with `key -> ptr-die-off`.
 * Returns `#(bytes ty-map1 st1 rels1)`.
 */
export function xaDwStructTypesSt(specs: unknown, tyMap: unknown, off: unknown, pos: unknown, ptrSz: unknown, st: unknown, elfRel: unknown, rels: unknown, parts: unknown): unknown {
  if ((specs === null)) {
    return [xaDwJoin(reverse(parts)), tyMap, st, rels];
  } else {
    const sp = head(specs);
    const sr = xaDwStrtabAdd(al_at(sp, 0n), st);
    const head_2 = xaDwJoin([xaDwU8(14n), xaDwU32(head(sr)), xaDwUleb(al_at(sp, 2n))]);
    const r1 = (al_truthy(elfRel) ? cons([al_wrap((pos + 1n)), 10n, sym("str"), head(sr)], rels) : rels);
    const mr = xaDwStructMembers(al_at(sp, 3n), tyMap, al_wrap((pos + al_len(head_2))), tail(sr), elfRel, r1, null);
    const sdie = xaDwJoin([head_2, al_at(mr, 0n), xaDwU8(0n)]);
    const slen = al_len(sdie);
    const poff = al_wrap((off + slen));
    const pdie = xaDwJoin([xaDwU8(16n), xaDwU8(ptrSz), xaDwU32(off)]);
    const tlen = al_wrap((slen + al_len(pdie)));
    const tm1 = mapPut(tyMap, al_at(sp, 1n), poff);
    return xaDwStructTypesSt(tail(specs), tm1, al_wrap((off + tlen)), al_wrap((pos + tlen)), ptrSz, al_at(mr, 1n), elfRel, al_at(mr, 2n), cons(pdie, cons(sdie, parts)));
  }
}

/** Collect all distinct callee names from an inline node list (using mutual helper for nested children). */
export function xaDwCollectInlCalleesKids(kids: unknown, seen: unknown, acc: unknown): unknown {
  if ((kids === null)) {
    return cons(seen, acc);
  } else {
    return xaDwCollectInlCallees(kids, seen, acc);
  }
}

/** Collect all distinct callee names referenced by inline span nodes `nodes`. */
export function xaDwCollectInlCallees(nodes: unknown, seen: unknown, acc: unknown): unknown {
  if ((nodes === null)) {
    return cons(seen, acc);
  } else {
    const nd = head(nodes);
    const nm = al_at(nd, 0n);
    const s1 = (seen.has(nm) ? seen : mapPut(seen, nm, true));
    const a1 = (seen.has(nm) ? acc : cons(nm, acc));
    const kr = xaDwCollectInlCalleesKids(al_at(nd, 5n), s1, a1);
    return xaDwCollectInlCallees(tail(nodes), head(kr), tail(kr));
  }
}

/** Collect all distinct callee names across all functions in `inl-spans` (`fn-start -> node-list`). */
export function xaDwAllInlCallees(ks: unknown, inlSpans: unknown, seen: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return reverse(acc);
  } else {
    const r = xaDwCollectInlCallees((inlSpans.get(head(ks)) ?? null), seen, acc);
    return xaDwAllInlCallees(tail(ks), inlSpans, head(r), tail(r));
  }
}

/**
 * Emit abstract `DW_TAG_subprogram` DIEs (abbrev 10, `DW_INL_inlined`) for `callees` starting at CU offset `off`
 * (section offset `pos`): returns `#(bytes callee-name->cu-offset-map st1 rels1)`.
 */
export function xaDwAbstractSubsSt(callees: unknown, lmap: unknown, off: unknown, pos: unknown, st: unknown, elfRel: unknown, rels: unknown, parts: unknown, m: unknown): unknown {
  if ((callees === null)) {
    return [xaDwJoin(reverse(parts)), m, st, rels];
  } else {
    const nm = head(callees);
    const fl = (mapp(lmap) ? xaDwGet2(lmap, nm, xaDwLineKey(nm)) : null);
    const file = (pairp(fl) ? head(fl) : 1n);
    const line = (pairp(fl) ? tail(fl) : 1n);
    const sr = xaDwStrtabAdd(nm, st);
    const die = xaDwJoin([xaDwU8(10n), xaDwU32(head(sr)), xaDwUleb(file), xaDwUleb(line), xaDwU8(1n)]);
    const r1 = (al_truthy(elfRel) ? cons([al_wrap((pos + 1n)), 10n, sym("str"), head(sr)], rels) : rels);
    const dlen = al_len(die);
    return xaDwAbstractSubsSt(tail(callees), lmap, al_wrap((off + dlen)), al_wrap((pos + dlen)), tail(sr), elfRel, r1, cons(die, parts), mapPut(m, nm, off));
  }
}

/** Resolve a parameter entry `(list name loc-off ty-key)` or legacy `(name . loc-off)` into its CU type offset. */
export function xaDwParamTy(p: unknown, tyMap: unknown): unknown {
  const tk = ((pairp(tail(p)) && pairp(tail(tail(p)))) ? nth(2n, p) : "val");
  const hit = (tyMap.get(tk) ?? null);
  if (numberp(hit)) {
    return hit;
  } else {
    return (tyMap.get("val") ?? null);
  }
}

/** Extract the optional `.debug_loc` offset from a parameter entry `(list name loc-off ty-key)` or `(name . loc-off)`. */
export function xaDwParamLoc(p: unknown): unknown {
  if (pairp(tail(p))) {
    return nth(1n, p);
  } else {
    return tail(p);
  }
}

/** DIEs of parameter entries `ps`, threading `.debug_str` builder `st`; returns `(bytes . st1)`. */
export function xaDwParamDies(ps: unknown, tyMap: unknown, st: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return cons(xaDwJoin(reverse(acc)), st);
  } else {
    const p = head(ps);
    const sr = xaDwStrtabAdd(head(p), st);
    const ty = xaDwParamTy(p, tyMap);
    const lo = xaDwParamLoc(p);
    return xaDwParamDies(tail(ps), tyMap, tail(sr), cons(
      (
        (lo === null)
          ? xaDwJoin([xaDwU8(6n), xaDwU32(head(sr)), xaDwU32(ty)])
          : xaDwJoin([xaDwU8(5n), xaDwU32(head(sr)), xaDwU32(ty), xaDwU32(lo)])
      ),
      acc
    ));
  }
}

/**
 * DIEs of local variable entries `vs`, wrapping shadowed inner bindings in `DW_TAG_lexical_block` (abbrev 13),
 * threading `.debug_str` builder `st`; returns `(bytes . st1)`.
 */
export function xaDwVarDies(vs: unknown, tyMap: unknown, st: unknown, acc: unknown): unknown {
  if ((vs === null)) {
    return cons(xaDwJoin(reverse(acc)), st);
  } else {
    const v = head(vs);
    const sr = xaDwStrtabAdd(al_at(v, 0n), st);
    const ty0 = (tyMap.get(al_at(v, 3n)) ?? null);
    const ty = (numberp(ty0) ? ty0 : (tyMap.get("val") ?? null));
    const file = ((al_at(v, 1n) > 0n) ? al_at(v, 1n) : 1n);
    const line = ((al_at(v, 2n) > 0n) ? al_at(v, 2n) : 1n);
    const expr = al_at(v, 5n);
    const vdie = (
      stringp(expr)
        ? xaDwJoin([
          xaDwU8(9n),
          xaDwU32(head(sr)),
          xaDwUleb(file),
          xaDwUleb(line),
          xaDwU32(ty),
          xaDwUleb(al_len(expr)),
          expr
        ])
        : xaDwJoin([xaDwU8(8n), xaDwU32(head(sr)), xaDwUleb(file), xaDwUleb(line), xaDwU32(ty), xaDwU32(al_at(v, 4n))])
    );
    const die = (
      ((al_len(v) > 8n) && al_truthy(al_at(v, 6n)))
        ? xaDwJoin([
          xaDwU8(13n),
          xaDwU64(al_at(v, 7n)),
          xaDwU32(al_wrap((al_at(v, 8n) - al_at(v, 7n)))),
          vdie,
          xaDwU8(0n)
        ])
        : vdie
    );
    return xaDwVarDies(tail(vs), tyMap, tail(sr), cons(die, acc));
  }
}

/** Mutual helper for nested `DW_TAG_inlined_subroutine` children. */
export function xaDwInlDiesKids(kids: unknown, absMap: unknown): unknown {
  return xaDwInlDies(kids, absMap, null);
}

/** DIEs of `DW_TAG_inlined_subroutine` nodes `#(callee call-file call-line lo hi kids)`. */
export function xaDwInlDies(nodes: unknown, absMap: unknown, acc: unknown): unknown {
  if ((nodes === null)) {
    return xaDwJoin(reverse(acc));
  } else {
    const nd = head(nodes);
    const aoff = (absMap.get(al_at(nd, 0n)) ?? null);
    const kids = al_at(nd, 5n);
    const cf = ((al_at(nd, 1n) > 0n) ? al_at(nd, 1n) : 1n);
    const cl = ((al_at(nd, 2n) > 0n) ? al_at(nd, 2n) : 1n);
    const lo = al_at(nd, 3n);
    const hi = al_at(nd, 4n);
    if (((!numberp(aoff)) || (lo >= hi))) {
      return xaDwInlDies(tail(nodes), absMap, acc);
    } else {
      return xaDwInlDies(tail(nodes), absMap, cons(
        (
          (kids === null)
            ? xaDwJoin([xaDwU8(11n), xaDwU32(aoff), xaDwU64(lo), xaDwU32(al_wrap((hi - lo))), xaDwUleb(cf), xaDwUleb(cl)])
            : xaDwJoin([
              xaDwU8(12n),
              xaDwU32(aoff),
              xaDwU64(lo),
              xaDwU32(al_wrap((hi - lo))),
              xaDwUleb(cf),
              xaDwUleb(cl),
              xaDwInlDiesKids(kids, absMap),
              xaDwU8(0n)
            ])
        ),
        acc
      ));
    }
  }
}

/** DIE bytes of one function record without children, threading `.debug_str` builder `st`; returns `(bytes . st1)`. */
export function xaDwSubprogramDie(f: unknown, st: unknown): unknown {
  const sr = xaDwStrtabAdd(al_at(f, 2n), st);
  return cons(
    (
      (al_at(f, 5n) > 0n)
        ? xaDwJoin([
          xaDwU8(2n),
          xaDwU32(head(sr)),
          xaDwUleb(al_at(f, 4n)),
          xaDwUleb(al_at(f, 5n)),
          xaDwU64(al_at(f, 0n)),
          xaDwU32(al_wrap((al_at(f, 1n) - al_at(f, 0n))))
        ])
        : xaDwJoin([
          xaDwU8(3n),
          xaDwU32(head(sr)),
          xaDwU64(al_at(f, 0n)),
          xaDwU32(al_wrap((al_at(f, 1n) - al_at(f, 0n))))
        ])
    ),
    tail(sr)
  );
}

/** Collect top-level `(lo . hi)` PC intervals of inline nodes `inls`. */
export function xaDwInlRanges(inls: unknown, acc: unknown): unknown {
  if ((inls === null)) {
    return acc;
  } else {
    const nd = head(inls);
    return xaDwInlRanges(tail(inls), cons(cons(al_at(nd, 3n), al_at(nd, 4n)), acc));
  }
}

/** True when `[s, e)` overlaps any `(lo . hi)` interval in `rs`. */
export function xaDwRangeOverlapsP(s: unknown, e: unknown, rs: unknown): unknown {
  if ((rs === null)) {
    return null;
  } else if (((s < tail(head(rs))) && (e > head(head(rs))))) {
    return true;
  } else {
    return xaDwRangeOverlapsP(s, e, tail(rs));
  }
}

/**
 * Clear `block-p` on any shadowed local variable whose `[saddr, eaddr)` overlaps an inline range or an earlier
 * lexical block in the same subprogram so sibling DWARF scope ranges are strictly disjoint.
 */
export function xaDwFilterVarBlocks(vs: unknown, used: unknown, acc: unknown): unknown {
  if ((vs === null)) {
    return reverse(acc);
  } else {
    const v = head(vs);
    if (((al_len(v) > 8n) && al_truthy(al_at(v, 6n)))) {
      const s = al_at(v, 7n);
      const e = al_at(v, 8n);
      if (al_truthy(xaDwRangeOverlapsP(s, e, used))) {
        return xaDwFilterVarBlocks(tail(vs), used, cons(
          [al_at(v, 0n), al_at(v, 1n), al_at(v, 2n), al_at(v, 3n), al_at(v, 4n), al_at(v, 5n), null, s, e],
          acc
        ));
      } else {
        return xaDwFilterVarBlocks(tail(vs), cons(cons(s, e), used), cons(v, acc));
      }
    } else {
      return xaDwFilterVarBlocks(tail(vs), used, cons(v, acc));
    }
  }
}

/** DIE of a function record with children (`ps`, `vs`, `inls`), threading `.debug_str` builder `st`: `(bytes . st1)`. */
export function xaDwSubprogramDieKids(f: unknown, ps: unknown, vs: unknown, inls: unknown, tyMap: unknown, absMap: unknown, st: unknown): unknown {
  const vs1 = ((vs === null) ? null : xaDwFilterVarBlocks(vs, xaDwInlRanges(inls, null), null));
  const sr = xaDwStrtabAdd(al_at(f, 2n), st);
  const pr = ((ps === null) ? cons("", tail(sr)) : xaDwParamDies(ps, tyMap, tail(sr), null));
  const vr = ((vs1 === null) ? cons("", tail(pr)) : xaDwVarDies(vs1, tyMap, tail(pr), null));
  return cons(
    xaDwJoin([
      xaDwU8(4n),
      xaDwU32(head(sr)),
      xaDwUleb(al_at(f, 4n)),
      xaDwUleb(al_at(f, 5n)),
      xaDwU64(al_at(f, 0n)),
      xaDwU32(al_wrap((al_at(f, 1n) - al_at(f, 0n)))),
      xaDwU8(1n),
      xaDwU8(156n),
      head(pr),
      head(vr),
      ((inls === null) ? "" : xaDwInlDies(inls, absMap, null)),
      xaDwU8(0n)
    ]),
    tail(vr)
  );
}

/** DIE byte strings of the function records, threading `.debug_str` builder `st`: `(bytes-list . st1)`. */
export function xaDwSubprogramDies(fs: unknown, pm: unknown, vm: unknown, inlm: unknown, tyMap: unknown, absMap: unknown, st: unknown, acc: unknown): unknown {
  if ((fs === null)) {
    return cons(reverse(acc), st);
  } else {
    const f = head(fs);
    const hasLine = al_bool((al_at(f, 5n) > 0n));
    const ps = ((al_truthy(hasLine) && mapp(pm)) ? (pm.get(al_at(f, 0n)) ?? null) : null);
    const vs = ((al_truthy(hasLine) && mapp(vm)) ? (vm.get(al_at(f, 0n)) ?? null) : null);
    const inls = ((al_truthy(hasLine) && mapp(inlm)) ? (inlm.get(al_at(f, 0n)) ?? null) : null);
    const r = (
      ((ps === null) && (vs === null) && (inls === null))
        ? xaDwSubprogramDie(f, st)
        : xaDwSubprogramDieKids(f, ps, vs, inls, tyMap, absMap, st)
    );
    return xaDwSubprogramDies(tail(fs), pm, vm, inlm, tyMap, absMap, tail(r), cons(head(r), acc));
  }
}

/**
 * One compile unit of `.debug_info` threading `.debug_str` builder `st`: returns `(bytes . st1)`.
 * `extra` is `#(pm vm inlm lmap loc-bytes structs)` (or nil for runtime CU).
 */
export function xaDwCuInfo(fs: unknown, name: unknown, compDir: unknown, rangesOff: unknown, lineOff: unknown, extra: unknown, st: unknown): unknown {
  const sp0 = xaDwStrtabAdd(xaDwProducer(), st);
  const sp1 = xaDwStrtabAdd(name, tail(sp0));
  const sp2 = xaDwStrtabAdd(compDir, tail(sp1));
  const cu = xaDwJoin([
    xaDwU8(1n),
    xaDwU32(head(sp0)),
    xaDwU16(xaDwLang()),
    xaDwU32(head(sp1)),
    xaDwU32(head(sp2)),
    xaDwU64(0n),
    xaDwU32(rangesOff),
    xaDwU32(lineOff)
  ]);
  const pm = (vecp(extra) ? al_at(extra, 0n) : null);
  const vm = (vecp(extra) ? al_at(extra, 1n) : null);
  const inlm = (vecp(extra) ? al_at(extra, 2n) : null);
  const lmap = (vecp(extra) ? al_at(extra, 3n) : null);
  const structs = ((vecp(extra) && (al_len(extra) > 5n)) ? al_at(extra, 5n) : null);
  const off0 = al_wrap((11n + al_len(cu)));
  const needBt = (
    al_bool((!(structs === null))) ||
    ((mapp(pm) && al_bool((al_len(pm) > 0n))) || (mapp(vm) && al_bool((al_len(vm) > 0n))))
  );
  const bt = (
    al_truthy(needBt)
      ? xaDwBaseTypesSt(off0, 0n, tail(sp2), null, null)
      : ["", new Map(), tail(sp2), null]
  );
  const off1 = al_wrap((off0 + al_len(al_at(bt, 0n))));
  const stTy = (
    (structs === null)
      ? ["", al_at(bt, 1n), al_at(bt, 2n), null]
      : xaDwStructTypesSt(structs, al_at(bt, 1n), off1, 0n, 8n, al_at(bt, 2n), null, null, null)
  );
  const off2 = al_wrap((off1 + al_len(al_at(stTy, 0n))));
  const callees = (
    (mapp(inlm) && (al_len(inlm) > 0n))
      ? xaDwAllInlCallees(xaDwcIsort(mapKeys(inlm)), inlm, new Map(), null)
      : null
  );
  const ab = (
    (callees === null)
      ? ["", new Map(), al_at(stTy, 2n), null]
      : xaDwAbstractSubsSt(callees, lmap, off2, 0n, al_at(stTy, 2n), null, null, null, new Map())
  );
  const sr = xaDwSubprogramDies(fs, pm, vm, inlm, al_at(stTy, 1n), al_at(ab, 1n), al_at(ab, 2n), null);
  const body = xaDwJoin(cons(
    cu,
    cons(al_at(bt, 0n), cons(al_at(stTy, 0n), cons(al_at(ab, 0n), append(head(sr), [xaDwU8(0n)]))))
  ));
  const hdr = xaDwJoin([xaDwU16(4n), xaDwU32(0n), xaDwU8(8n)]);
  return cons(xaDwJoin([xaDwU32(al_wrap((al_len(hdr) + al_len(body)))), hdr, body]), tail(sr));
}

/**
 * Maximal contiguous runs `(start . end)` of the records `fs` (ascending), keeping only those passing `keep`
 * (0 = all, 1 = with a known line).
 */
export function xaDwRuns(fs: unknown, keep: unknown, cur: unknown, acc: unknown): unknown {
  if ((fs === null)) {
    return reverse(((cur === null) ? acc : cons(cur, acc)));
  } else if (((keep === 1n) && (al_at(head(fs), 5n) === 0n))) {
    return xaDwRuns(tail(fs), keep, null, ((cur === null) ? acc : cons(cur, acc)));
  } else if ((pairp(cur) && (tail(cur) === al_at(head(fs), 0n)))) {
    return xaDwRuns(tail(fs), keep, cons(head(cur), al_at(head(fs), 1n)), acc);
  } else {
    return xaDwRuns(tail(fs), keep, cons(al_at(head(fs), 0n), al_at(head(fs), 1n)), ((cur === null) ? acc : cons(cur, acc)));
  }
}

/** One `.debug_ranges` list: the CU's address ranges (absolute, base 0) and the end-of-list entry. */
export function xaDwRanges(runs: unknown, acc: unknown): unknown {
  if ((runs === null)) {
    return xaDwJoin(reverse(cons(xaDwU64(0n), cons(xaDwU64(0n), acc))));
  } else {
    return xaDwRanges(tail(runs), cons(xaDwU64(tail(head(runs))), cons(xaDwU64(head(head(runs))), acc)));
  }
}

/**
 * One `.debug_aranges` set for the CU at `.debug_info` offset `cu-off` (header padded to 16 bytes), its
 * `(address, length)` tuples and the terminator.
 */
export function xaDwAranges(runs: unknown, cuOff: unknown): unknown {
  const tuples = xaDwArangesTuples(runs, null);
  const body = xaDwJoin([xaDwU16(2n), xaDwU32(cuOff), xaDwU8(8n), xaDwU8(0n), xaDwU32(0n), tuples, xaDwU64(0n), xaDwU64(0n)]);
  return (xaDwU32(al_len(body)) + body);
}

/** `(address, length)` tuple bytes of the runs. */
export function xaDwArangesTuples(runs: unknown, acc: unknown): unknown {
  if ((runs === null)) {
    return xaDwJoin(reverse(acc));
  } else {
    return xaDwArangesTuples(tail(runs), cons((xaDwU64(head(head(runs))) + xaDwU64(al_wrap((tail(head(runs)) - head(head(runs)))))), acc));
  }
}

/** Bytes closing the current line sequence `st` (`(addr file line end)`): advance to its end, end_sequence. */
export function xaDwLineClose(st: unknown): unknown {
  return xaDwJoin([xaDwU8(2n), xaDwUleb(al_wrap((nth(3n, st) - head(st)))), xaDwU8(0n), xaDwUleb(1n), xaDwU8(1n)]);
}

/** Bytes of a row at `addr` for `file`:`line` given the open sequence `st` (nil to start one there). */
export function xaDwLineRowAt(addr: unknown, file: unknown, line: unknown, st: unknown): unknown {
  const file0 = ((st === null) ? 1n : nth(1n, st));
  const line0 = ((st === null) ? 1n : nth(2n, st));
  return xaDwJoin([
    (
      (st === null)
        ? xaDwJoin([xaDwU8(0n), xaDwUleb(9n), xaDwU8(2n), xaDwU64(addr)])
        : (xaDwU8(2n) + xaDwUleb(al_wrap((addr - head(st)))))
    ),
    ((file0 === file) ? "" : (xaDwU8(4n) + xaDwUleb(file))),
    ((line0 === line) ? "" : (xaDwU8(3n) + xaDwSleb(al_wrap((line - line0))))),
    xaDwU8(1n)
  ]);
}

/** Bytes of the row for record `f` given the open sequence `st` (nil to start one at `f`). */
export function xaDwLineRow(f: unknown, st: unknown): unknown {
  return xaDwLineRowAt(al_at(f, 0n), al_at(f, 4n), al_at(f, 5n), st);
}

/** Statement rows `ss` (ascending `(addr . src)`) from the first one at or after `lo`. */
export function xaDwRowsFrom(ss: unknown, lo: unknown): unknown {
  if ((pairp(ss) && (head(head(ss)) < lo))) {
    return xaDwRowsFrom(tail(ss), lo);
  } else {
    return ss;
  }
}

/**
 * Emit the statement rows of `ss` below `end` into the open sequence `st` (one row wherever the position moves to
 * another line); returns `(remaining-rows st acc)`.
 */
export function xaDwStmtRows(ss: unknown, end: unknown, st: unknown, acc: unknown): unknown {
  if (((ss === null) || (head(head(ss)) >= end))) {
    return [ss, st, acc];
  } else {
    const a = head(head(ss));
    const file = xaDwsSrcFile(tail(head(ss)));
    const line = xaDwsSrcLine(tail(head(ss)));
    if (((a <= head(st)) || ((file === nth(1n, st)) && (line === nth(2n, st))))) {
      return xaDwStmtRows(tail(ss), end, st, acc);
    } else {
      return xaDwStmtRows(tail(ss), end, [a, file, line, nth(3n, st)], cons(xaDwLineRowAt(a, file, line, st), acc));
    }
  }
}

/**
 * Line-program rows for the records `fs` (ascending) and statement rows `ss`: one sequence per contiguous run of
 * records with a known line, each record's definition row followed by its statement rows. `st` is nil outside a
 * sequence, else `(addr file line end)`; returns the reversed list of byte strings.
 */
export function xaDwLineRows(fs: unknown, ss: unknown, st: unknown, acc: unknown): unknown {
  if (((fs === null) && (st === null))) {
    return acc;
  } else if (((fs === null) ||
    (al_at(head(fs), 5n) === 0n) ||
    (pairp(st) && (!(nth(3n, st) === al_at(head(fs), 0n)))))) {
    if ((st === null)) {
      return xaDwLineRows(tail(fs), ss, null, acc);
    } else {
      return xaDwLineRows(fs, ss, null, cons(xaDwLineClose(st), acc));
    }
  } else {
    const f = head(fs);
    const st1 = [al_at(f, 0n), al_at(f, 4n), al_at(f, 5n), al_at(f, 1n)];
    const r = xaDwStmtRows(xaDwRowsFrom(ss, al_wrap((al_at(f, 0n) + 1n))), al_at(f, 1n), st1, cons(xaDwLineRow(f, st), acc));
    return xaDwLineRows(tail(fs), head(r), head(tail(r)), nth(2n, r));
  }
}

/** File-name entries of a line-program header (directory 0 = the compilation directory). */
export function xaDwLineFiles(paths: unknown, acc: unknown): unknown {
  if ((paths === null)) {
    return xaDwJoin(reverse(cons(xaDwU8(0n), acc)));
  } else {
    return xaDwLineFiles(tail(paths), cons(xaDwJoin([xaDwCstr(head(paths)), xaDwUleb(0n), xaDwUleb(0n), xaDwUleb(0n)]), acc));
  }
}

/**
 * One `.debug_line` program (version 4): header with line base -5, line range 14, opcode base 13, no include
 * directories and the source files `paths`, then the rows of `fs` and the statement rows `ss`.
 */
export function xaDwLine(fs: unknown, paths: unknown, ss: unknown): unknown {
  const fixed = xaDwcBytes(reverse([1n, 1n, 1n, 251n, 14n, 13n, 0n, 1n, 1n, 1n, 1n, 0n, 0n, 0n, 1n, 0n, 0n, 1n, 0n]));
  const hrest = (fixed + xaDwLineFiles(paths, null));
  const prog = xaDwJoin(reverse(xaDwLineRows(fs, ss, null, null)));
  const afterLen = xaDwJoin([xaDwU16(4n), xaDwU32(al_len(hrest)), hrest, prog]);
  return (xaDwU32(al_len(afterLen)) + afterLen);
}

/**
 * The DWARF sections for the program CU (records `ufs`, statement rows `uss`, extra `#(pm vm inlm lmap loc-bytes structs)`
 * or nil, displayed sources `usrcs`, directory `comp-dir`) and the runtime CU (records `rfs`, displayed sources
 * `rsrcs`, directory `rt-comp-dir`): `#(info line ranges aranges loc str)`.
 */
export function xaDwDebugSections(ufs: unknown, uss: unknown, uext: unknown, usrcs: unknown, rfs: unknown, rsrcs: unknown, compDir: unknown, rtCompDir: unknown): unknown {
  const l1 = xaDwLine(ufs, usrcs, uss);
  const l2 = xaDwLine(rfs, rsrcs, null);
  const uRuns = xaDwRuns(ufs, 0n, null, null);
  const rRuns = xaDwRuns(rfs, 0n, null, null);
  const rg1 = xaDwRanges(uRuns, null);
  const i1r = xaDwCuInfo(ufs, ((usrcs === null) ? "<unknown>" : head(usrcs)), compDir, 0n, 0n, uext, xaDwStrtabNew());
  const i1 = head(i1r);
  const i2r = xaDwCuInfo(rfs, "<alien-runtime>", rtCompDir, al_len(rg1), al_len(l1), null, tail(i1r));
  const i2 = head(i2r);
  return [
    (i1 + i2),
    (l1 + l2),
    (rg1 + xaDwRanges(rRuns, null)),
    (xaDwAranges(uRuns, 0n) + xaDwAranges(rRuns, al_len(i1))),
    (vecp(uext) ? al_at(uext, 4n) : ""),
    xaDwStrtabBytes(tail(i2r))
  ];
}

/** Section record constructor. */
export function xaDwSec(name: unknown, type: unknown, flags: unknown, addr: unknown, off: unknown, size: unknown, link: unknown, info: unknown, align: unknown, entsize: unknown, data: unknown): unknown {
  return [name, type, flags, addr, off, size, link, info, align, entsize, data];
}

/** `.shstrtab` bytes and the name offset of each section, in order: `(bytes . offsets)`. */
export function xaDwShstrtab(secs: unknown, pos: unknown, parts: unknown, offs: unknown): unknown {
  if ((secs === null)) {
    return cons(xaDwJoin(reverse(parts)), reverse(offs));
  } else {
    const nm = xaDwCstr(al_at(head(secs), 0n));
    return xaDwShstrtab(tail(secs), al_wrap((pos + al_len(nm))), cons(nm, parts), cons(pos, offs));
  }
}

/** One 64-byte section header. */
export function xaDwShdr(sec: unknown, nameOff: unknown): unknown {
  return xaDwJoin([
    xaDwU32(nameOff),
    xaDwU32(al_at(sec, 1n)),
    xaDwU64(al_at(sec, 2n)),
    xaDwU64(al_at(sec, 3n)),
    xaDwU64(al_at(sec, 4n)),
    xaDwU64(al_at(sec, 5n)),
    xaDwU32(al_at(sec, 6n)),
    xaDwU32(al_at(sec, 7n)),
    xaDwU64(al_at(sec, 8n)),
    xaDwU64(al_at(sec, 9n))
  ]);
}

/**
 * Place the data of appended sections from file offset `pos`: returns `(blob . placed-secs)` where blob is the
 * padded bytes to append and every appended section has its final offset and size.
 */
export function xaDwPlace(secs: unknown, pos: unknown, parts: unknown, acc: unknown): unknown {
  if ((secs === null)) {
    return cons(xaDwJoin(reverse(parts)), reverse(acc));
  } else {
    const s = head(secs);
    if ((al_at(s, 10n) === null)) {
      return xaDwPlace(tail(secs), pos, parts, cons(s, acc));
    } else {
      const pad = xaDwPad(pos, al_at(s, 8n));
      const off = al_wrap((pos + al_len(pad)));
      const d = al_at(s, 10n);
      return xaDwPlace(tail(secs), al_wrap((off + al_len(d))), cons(d, cons(pad, parts)), cons(
        xaDwSec(al_at(s, 0n), al_at(s, 1n), al_at(s, 2n), al_at(s, 3n), off, al_len(d), al_at(s, 6n), al_at(s, 7n), al_at(s, 8n), al_at(s, 9n), null),
        acc
      ));
    }
  }
}

/** Section header table bytes for placed sections with their `.shstrtab` name offsets. */
export function xaDwShdrs(secs: unknown, offs: unknown, acc: unknown): unknown {
  if ((secs === null)) {
    return xaDwJoin(reverse(acc));
  } else {
    return xaDwShdrs(tail(secs), tail(offs), cons(xaDwShdr(head(secs), head(offs)), acc));
  }
}

/** `.symtab` and `.strtab` for local function symbols `(name addr size)` in section `shndx`: `(symtab . strtab)`. */
export function xaDwSymtab(syms: unknown, shndx: unknown, pos: unknown, sparts: unknown, nparts: unknown): unknown {
  if ((syms === null)) {
    return cons(xaDwJoin(reverse(sparts)), xaDwJoin(reverse(nparts)));
  } else {
    const s = head(syms);
    const nm = xaDwCstr(nth(0n, s));
    const ent = xaDwJoin([xaDwU32(pos), xaDwU8(2n), xaDwU8(0n), xaDwU16(shndx), xaDwU64(nth(1n, s)), xaDwU64(nth(2n, s))]);
    return xaDwSymtab(tail(syms), shndx, al_wrap((pos + al_len(nm))), cons(ent, sparts), cons(nm, nparts));
  }
}

/** Function symbols of the records: one per label (aliases share an address), user functions named by source name. */
export function xaDwFnSyms(fs: unknown, acc: unknown): unknown {
  if ((fs === null)) {
    return reverse(acc);
  } else {
    const f = head(fs);
    return xaDwFnSyms(tail(fs), (
      al_truthy(al_at(f, 3n))
        ? cons([al_at(f, 2n), al_at(f, 0n), al_wrap((al_at(f, 1n) - al_at(f, 0n)))], acc)
        : xaDwLabelSyms(al_at(f, 7n), al_at(f, 0n), al_wrap((al_at(f, 1n) - al_at(f, 0n))), acc)
    ));
  }
}

/** One symbol per label of a non-user function. */
export function xaDwLabelSyms(lbls: unknown, addr: unknown, size: unknown, acc: unknown): unknown {
  if ((lbls === null)) {
    return acc;
  } else {
    return xaDwLabelSyms(tail(lbls), addr, size, cons([head(lbls), addr, size], acc));
  }
}

/** Patch the section-table fields of the ELF header of `img` (e_shoff, e_shentsize 64, e_shnum, e_shstrndx). */
export function xaDwPatchEhdr(img: unknown, shoff: unknown, shnum: unknown, shstrndx: unknown): unknown {
  return xaDwJoin([
    al_sub(img, 0n, 40n),
    xaDwU64(shoff),
    al_sub(img, 48n, 58n),
    xaDwU16(64n),
    xaDwU16(shnum),
    xaDwU16(shstrndx),
    al_sub(img, 64n, al_len(img))
  ]);
}

/**
 * Append the sections to the image: lay out the appended data after the last image byte, the section header table
 * after it (8-aligned), and patch the ELF header to point at the table. The last section must be `.shstrtab`.
 */
export function xaDwAssemble(img: unknown, secs0: unknown): unknown {
  const names = xaDwShstrtab(secs0, 0n, null, null);
  const secs1 = append(xaDwButlast(secs0, null), [xaDwSetData(xaDwLast(secs0), head(names))]);
  const pl = xaDwPlace(secs1, al_len(img), null, null);
  const endpos = al_wrap((al_len(img) + al_len(head(pl))));
  const pad = xaDwPad(endpos, 8n);
  const shoff = al_wrap((endpos + al_len(pad)));
  const table = xaDwShdrs(tail(pl), tail(names), null);
  return xaDwJoin([xaDwPatchEhdr(img, shoff, al_len(secs1), al_wrap((al_len(secs1) - 1n))), head(pl), pad, table]);
}

/** All but the last element of a list. */
export function xaDwButlast(xs: unknown, acc: unknown): unknown {
  if (((xs === null) || (tail(xs) === null))) {
    return reverse(acc);
  } else {
    return xaDwButlast(tail(xs), cons(head(xs), acc));
  }
}

/** Last element of a non-empty list. */
export function xaDwLast(xs: unknown): unknown {
  if ((tail(xs) === null)) {
    return head(xs);
  } else {
    return xaDwLast(tail(xs));
  }
}

/** Copy of a section record with new appended data. */
export function xaDwSetData(s: unknown, d: unknown): unknown {
  return xaDwSec(al_at(s, 0n), al_at(s, 1n), al_at(s, 2n), al_at(s, 3n), al_at(s, 4n), al_at(s, 5n), al_at(s, 6n), al_at(s, 7n), al_at(s, 8n), al_at(s, 9n), d);
}

/** Bytes of one packed scalar chunk: a raw string, a negative zero run, or a word whose top byte holds its length. */
export function xaDwWordStr(ch: unknown): unknown {
  if (stringp(ch)) {
    return ch;
  } else if ((ch < 0n)) {
    return xaDwZeros(al_wrap((0n - ch)));
  } else {
    const n = (ch >> 56n);
    return al_sub((bytesU64((ch & 72057594037927935n))), 0n, n);
  }
}

/** Bytes of a parallel-chunk vector: its packed words with the patched relocation words spliced in index order. */
export function xaDwPvecStr(pv: unknown, plen: unknown, rv: unknown, rlen: unknown, pi: unknown, ri: unknown, acc: unknown): unknown {
  if ((pi >= plen)) {
    return xaDwJoin(reverse(acc));
  } else {
    const hit = (al_bool((ri < rlen)) && al_bool((pi === al_vec_ref(rv, ri))));
    const w = (al_truthy(hit) ? al_vec_ref(rv, al_wrap((ri + 1n))) : al_vec_ref(pv, pi));
    return xaDwPvecStr(pv, plen, rv, rlen, al_wrap((pi + 1n)), (al_truthy(hit) ? al_wrap((ri + 2n)) : ri), cons(xaDwWordStr(w), acc));
  }
}

/** Bytes of any chunk form of the packed ELF writer. */
export function xaDwChunkStr(ch: unknown): unknown {
  if (vecp(ch)) {
    return xaDwPvecStr(al_at(ch, 0n), al_len(al_at(ch, 0n)), al_at(ch, 1n), al_len(al_at(ch, 1n)), 0n, 0n, null);
  } else {
    return xaDwWordStr(ch);
  }
}

/** Flatten a forward chunk list in blocks of 1024 chunks, so no list ever holds one string per image byte. */
export function xaDwFlatten(chunks: unknown, blk: unknown, nblk: unknown, done: unknown): unknown {
  if ((chunks === null)) {
    return xaDwJoin(reverse(((blk === null) ? done : cons(xaDwJoin(reverse(blk)), done))));
  } else if ((nblk >= 1024n)) {
    return xaDwFlatten(chunks, null, 0n, cons(xaDwJoin(reverse(blk)), done));
  } else {
    return xaDwFlatten(tail(chunks), cons(xaDwChunkStr(head(chunks)), blk), al_wrap((nblk + 1n)), done);
  }
}

/**
 * ELF finisher of every M4b x86-64 codegen path: an ordinary build gets `xa-stream-finish-elf-opts` unchanged; a
 * module flagged `:dbg` gets `#(xa-dwarf-capture layout funs ftypes dbg-ctx)` instead, carrying the finisher's
 * layout, function table, type table, and `:dbg` metadata up to `xa-compile-air-m4b-elf-dbg`.
 */
export function xaDwarfFinishElf(cmod: unknown, sst: unknown, rtdata: unknown, udata: unknown, noteDesc: unknown): unknown {
  if ((xaCmodXcmdbg(cmod) === null)) {
    return xaStreamFinishElfOpts(sst, rtdata, udata, 0n, noteDesc);
  } else {
    return [
      sym("xa-dwarf-capture"),
      xaStreamFinishElfParts(sst, rtdata, udata, 0n, noteDesc),
      xaCmodXcmfuns(cmod),
      (() => {
        const tt = xaCmodTyptbl(cmod);
        if (pairp(tt)) {
          return head(tt);
        } else {
          return null;
        }
      })(),
      xaCmodXcmdbg(cmod)
    ];
  }
}

/** The user-code records (`want` t) or the other records (`want` nil), in order. */
export function xaDwFilterUser(fs: unknown, want: unknown, acc: unknown): unknown {
  if ((fs === null)) {
    return reverse(acc);
  } else {
    return xaDwFilterUser(tail(fs), want, (al_eq(al_eq(al_at(head(fs), 3n), true), want) ? cons(head(fs), acc) : acc));
  }
}

/** `(code-offset length seed-kind)` CFI inputs of the records, offsets relative to the code start `lo`. */
export function xaDwCfiFuncs(fs: unknown, lo: unknown, acc: unknown): unknown {
  if ((fs === null)) {
    return reverse(acc);
  } else {
    const f = head(fs);
    return xaDwCfiFuncs(tail(fs), lo, cons([al_wrap((al_at(f, 0n) - lo)), al_wrap((al_at(f, 1n) - al_at(f, 0n))), al_at(f, 6n)], acc));
  }
}

/** True when `[off + p, off + p + 10)` of `s` is `push rbx; push rbp; push r12; push r13; push r14; push r15`. */
export function xaDwX64FfiProP(s: unknown, off: unknown, fnlen: unknown, p: unknown): unknown {
  return (
    al_bool((al_wrap((p + 10n)) <= fnlen)) &&
    (
      al_bool((al_at(s, al_wrap((off + p))) === 83n)) &&
      (
        al_bool((al_at(s, al_wrap((off + al_wrap((p + 1n))))) === 85n)) &&
        (
          al_bool((al_at(s, al_wrap((off + al_wrap((p + 2n))))) === 65n)) &&
          (
            al_bool((al_at(s, al_wrap((off + al_wrap((p + 3n))))) === 84n)) &&
            (
              al_bool((al_at(s, al_wrap((off + al_wrap((p + 4n))))) === 65n)) &&
              (
                al_bool((al_at(s, al_wrap((off + al_wrap((p + 5n))))) === 85n)) &&
                (
                  al_bool((al_at(s, al_wrap((off + al_wrap((p + 6n))))) === 65n)) &&
                  (
                    al_bool((al_at(s, al_wrap((off + al_wrap((p + 7n))))) === 86n)) &&
                    (
                      al_bool((al_at(s, al_wrap((off + al_wrap((p + 8n))))) === 65n)) &&
                      al_bool((al_at(s, al_wrap((off + al_wrap((p + 9n))))) === 87n))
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

/** Find the offset of the x86-64 6-push C-ABI trampoline prologue in `evs`, or -1. */
export function xaDwX64FfiFindPro(s: unknown, off: unknown, fnlen: unknown, evs: unknown): unknown {
  if ((evs === null)) {
    return -1n;
  } else if (al_truthy((() => {
    const p = head(head(evs));
    return ((xaDwcPkKind(tail(head(evs))) === 1n) ? xaDwX64FfiProP(s, off, fnlen, p) : null);
  })())) {
    return head(head(evs));
  } else {
    return xaDwX64FfiFindPro(s, off, fnlen, tail(evs));
  }
}

/** Bit (0..4) in the 5-bit C callee-saved mask for x86-64 hardware reg `r` (`rbx/r12..r15`), or -1. */
export function xaDwX64FfiBit(r: unknown): unknown {
  if ((r === 3n)) {
    return 1n;
  } else if ((r === 12n)) {
    return 2n;
  } else if ((r === 13n)) {
    return 4n;
  } else if ((r === 14n)) {
    return 8n;
  } else if ((r === 15n)) {
    return 16n;
  } else {
    return 0n;
  }
}

/** Merge two `(cfa-st . cmask)` states with the same strong/weak priority as `xa-dwc-merge`. */
export function xaDwX64FfiMerge(old: unknown, new_: unknown): unknown {
  if ((old === null)) {
    return new_;
  } else if ((new_ === null)) {
    return old;
  } else {
    const ow = xaDwcStWeakP(head(old));
    const nw = xaDwcStWeakP(head(new_));
    if ((al_truthy(nw) && (!al_truthy(ow)))) {
      return old;
    } else if ((al_truthy(ow) && (!al_truthy(nw)))) {
      return new_;
    } else {
      return cons(xaDwcMerge(head(old), head(new_)), (tail(old) & tail(new_)));
    }
  }
}

/** Update fallback `body` state `(cfa-st . cmask)` for unreached catch-handler blocks. */
export function xaDwX64FfiBody(in_: unknown, body: unknown): unknown {
  const c = head(in_);
  if ((xaDwcStFp(c) < 0n)) {
    return body;
  } else if (((!(tail(body) === 0n)) && (tail(in_) === 0n))) {
    return body;
  } else if ((!al_truthy(xaDwcStWeakP(c)))) {
    return cons(xaDwcStStrip(c), tail(in_));
  } else if ((xaDwcStFp(head(body)) < 0n)) {
    return cons(xaDwcStStrip(c), tail(in_));
  } else {
    return body;
  }
}

/** Emit `DW_CFA_offset` / `DW_CFA_restore` diffs between `prev-cm` and `cur-cm` for `rbx/r12..r15`. */
export function xaDwX64FfiEmitCm(prevCm: unknown, curCm: unknown, specs: unknown, ops: unknown): unknown {
  if ((specs === null)) {
    return ops;
  } else {
    const sp = head(specs);
    const b = nth(0n, sp);
    const was = al_bool((!((prevCm & b) === 0n)));
    const now = al_bool((!((curCm & b) === 0n)));
    const ops1 = (al_eq(was, now) ? ops : (al_truthy(now) ? xaDwcUleb(nth(2n, sp), cons((128n | nth(1n, sp)), ops)) : cons((192n | nth(1n, sp)), ops)));
    return xaDwX64FfiEmitCm(prevCm, curCm, tail(specs), ops1);
  }
}

/** Emit CFI rule + C callee-saved register changes from `(prev-r . prev-cm)` to `(cur-r . cur-cm)`. */
export function xaDwX64FfiEmitRule(prevR: unknown, prevCm: unknown, curR: unknown, curCm: unknown, ops: unknown): unknown {
  const specs = [[1n, 3n, 2n], [2n, 12n, 4n], [4n, 13n, 5n], [8n, 14n, 6n], [16n, 15n, 7n]];
  const cm2 = ((curR === 0n) ? 0n : curCm);
  const o1 = ((prevR === curR) ? ops : xaDwcEmitRule(prevR, curR, ops, null, null));
  return xaDwX64FfiEmitCm(prevCm, cm2, specs, o1);
}

/** Record a branch edge `(cfa . cmask)` into `pending` map: `(pending1 . changed-p)`. */
export function xaDwX64FfiEdge(pending: unknown, ev: unknown, fnlen: unknown, p: unknown, out: unknown): unknown {
  const tg = xaDwcEvTarget(ev, fnlen, null);
  if ((tg < 0n)) {
    return cons(pending, null);
  } else {
    const ov = (pending.get(tg) ?? null);
    const nv = xaDwX64FfiMerge(ov, out);
    if (al_equal(ov, nv)) {
      return cons(pending, null);
    } else {
      return cons(mapPut(pending, tg, nv), al_bool((tg <= p)));
    }
  }
}

/** One forward CFI sweep over an x86-64 C-ABI FFI wrapper: `#(ops pending changed)`. */
export function xaDwX64FfiSweep(pts: unknown, evs: unknown, all: unknown, pending: unknown, fnlen: unknown, pro: unknown, cur: unknown, prevR: unknown, prevCm: unknown, loc: unknown, body: unknown, changed: unknown, ops: unknown): unknown {
  if ((pts === null)) {
    return [ops, pending, changed];
  } else {
    const p = head(pts);
    const in0 = xaDwX64FfiMerge(cur, (pending.get(p) ?? null));
    const in_ = ((in0 === null) ? cons(xaDwcStWeak(head(body)), tail(body)) : in0);
    const rule = xaDwcRule(head(in_));
    const cm = ((rule === 0n) ? 0n : tail(in_));
    const moved = (al_bool((!(rule === prevR))) || al_bool((!(cm === prevCm))));
    const ops2 = (
      al_truthy(moved)
        ? xaDwX64FfiEmitRule(prevR, prevCm, rule, cm, xaDwcEmitAdvance(al_wrap((p - loc)), ops))
        : ops
    );
    const body2 = xaDwX64FfiBody(in_, body);
    if ((!(pairp(evs) && (head(head(evs)) === p)))) {
      return xaDwX64FfiSweep(tail(pts), evs, all, pending, fnlen, pro, in_, rule, cm, (al_truthy(moved) ? p : loc), body2, changed, ops2);
    } else {
      const pk = tail(head(evs));
      const kind = xaDwcPkKind(pk);
      const arg = xaDwcPkArg(pk);
      const cfa1 = xaDwcStepEv(head(in_), pk, kind, tail(evs), all, fnlen, null);
      const bit = xaDwX64FfiBit(arg);
      const expSp = ((arg === 3n) ? 16n : ((arg === 12n) ? 32n : ((arg === 13n) ? 40n : ((arg === 14n) ? 48n : ((arg === 15n) ? 56n : -1n)))));
      const cm1 = (((kind === 1n) &&
        (p >= pro) &&
        (p < al_wrap((pro + 10n))) &&
        (!(bit === 0n)) &&
        (xaDwcStSp(cfa1) === expSp)) ? (tail(in_) | bit) : (((kind === 2n) && (!(bit === 0n))) ? (tail(in_) & (bit ^ 31n)) : tail(in_)));
      const out = cons(cfa1, cm1);
      const rec = xaDwX64FfiEdge(pending, head(evs), fnlen, p, out);
      const cur2 = (al_truthy(xaDwcPathEndP(kind)) ? null : ((kind === 18n) ? cons(xaDwcStWeak(cfa1), cm1) : out));
      return xaDwX64FfiSweep(tail(pts), tail(evs), all, head(rec), fnlen, pro, cur2, rule, cm, (al_truthy(moved) ? p : loc), body2, (al_truthy(changed) ? changed : tail(rec)), ops2);
    }
  }
}

/** Fixed-point wrapper for `xa-dw-x64-ffi-sweep` (at most `left` iterations). */
export function xaDwX64FfiFix(pts: unknown, evs: unknown, pending: unknown, fnlen: unknown, pro: unknown, seed: unknown, left: unknown): unknown {
  const r = xaDwX64FfiSweep(pts, evs, evs, pending, fnlen, pro, seed, xaDwcRuleEntry(null), 0n, 0n, seed, null, null);
  if ((!(al_truthy(al_at(r, 2n))))) {
    if ((al_at(r, 0n) === null)) {
      return [0n];
    } else {
      return al_at(r, 0n);
    }
  } else if ((left <= 0n)) {
    return null;
  } else {
    return xaDwX64FfiFix(pts, evs, al_at(r, 1n), fnlen, pro, seed, al_wrap((left - 1n)));
  }
}

/** Reversed CFI instructions for an x86-64 `export-c` / `ffi-callback` wrapper `[off, off+fnlen)`, or nil if not one. */
export function xaDwX64FfiFnOps(s: unknown, off: unknown, fnlen: unknown): unknown {
  const dec = xaDwcFnDecode(s, off, al_wrap((off + fnlen)), off, null, null);
  const evs = (al_truthy(head(dec)) ? reverse(tail(dec)) : null);
  const pro = ((evs === null) ? -1n : xaDwX64FfiFindPro(s, off, fnlen, evs));
  if ((pro < 0n)) {
    return null;
  } else {
    const tgts = xaDwcDedup(xaDwcIsort(xaDwcFnTargets(evs, fnlen, null, null)), -1n, null);
    if ((!(al_truthy(xaDwcFnCheckTargets(s, off, al_wrap((off + fnlen)), off, tgts, null))))) {
      return null;
    } else {
      const pts = xaDwcDedup(xaDwcMergeAsc(cons(0n, xaDwcEvPoints(evs, fnlen, null)), tgts, null), -1n, null);
      return xaDwX64FfiFix(pts, evs, new Map(), fnlen, pro, cons(xaDwcStEntry(), 0n), 8n);
    }
  }
}

/**
 * Reversed CFI instructions for one function, using FFI C callee-saved CFI for `export-c` / `ffi-callback` wrappers;
 * a precomputed op list in the seed slot (a Wave 4A-1 leaf fast body's descriptor-driven CFI) is used as is.
 */
export function xaDwFnOps(s: unknown, off: unknown, fnlen: unknown, seedKind: unknown, a64: unknown): unknown {
  if (pairp(seedKind)) {
    return seedKind;
  } else if (((seedKind === 0n) && (fnlen > 0n))) {
    const ffi = (al_truthy(a64) ? xaDwaFfiFnOps(s, off, fnlen) : xaDwX64FfiFnOps(s, off, fnlen));
    if ((!(ffi === null))) {
      return ffi;
    } else {
      return xaDwcFnOps(s, off, fnlen, seedKind, a64);
    }
  } else {
    return xaDwcFnOps(s, off, fnlen, seedKind, a64);
  }
}

/** Build `.debug_frame` FDEs using `xa-dw-fn-ops`: `#(fde-bytes count failed relocs)`. */
export function xaDwFramesLoop(s: unknown, base: unknown, funcs: unknown, pos: unknown, acc: unknown, rel: unknown, nf: unknown, nbad: unknown, a64: unknown): unknown {
  if ((funcs === null)) {
    return [((acc === null) ? "" : bytesConcat(reverse(acc))), nf, nbad, reverse(rel)];
  } else {
    const f = head(funcs);
    const off = nth(0n, f);
    const flen = nth(1n, f);
    const ops = ((flen <= 0n) ? null : xaDwFnOps(s, off, flen, nth(2n, f), a64));
    if ((ops === null)) {
      return xaDwFramesLoop(s, base, tail(funcs), pos, acc, rel, nf, ((flen <= 0n) ? nbad : al_wrap((nbad + 1n))), a64);
    } else {
      const fde = xaDwcFde(al_wrap((base + off)), flen, ops);
      return xaDwFramesLoop(s, base, tail(funcs), al_wrap((pos + al_len(fde))), cons(fde, acc), cons(cons(al_wrap((pos + 8n)), off), rel), al_wrap((nf + 1n)), nbad, a64);
    }
  }
}

/** Assemble `.debug_frame` (including C callee-saved CFI for FFI wrappers): `#(section fde-count failed-count loc-relocs)`. */
export function xaDwDebugFrame(s: unknown, base: unknown, funcs: unknown, a64: unknown): unknown {
  const cie = xaDwcCie(a64);
  const r = xaDwFramesLoop(s, base, funcs, al_len(cie), null, null, 0n, 0n, a64);
  return [bytesConcat([cie, al_at(r, 0n)]), al_at(r, 1n), al_at(r, 2n), al_at(r, 3n)];
}

/** Assemble `.eh_frame` CIE (version 1, augmentation `"zR"`, FDE encoding `DW_EH_PE_pcrel | DW_EH_PE_sdata4` = 0x1b). */
export function xaDwEhCie(a64: unknown): unknown {
  const body = reverse(
    (
      al_truthy(a64)
        ? [0n, 0n, 0n, 0n, 1n, 122n, 82n, 0n, 4n, 120n, 30n, 1n, 27n, 12n, 31n, 0n, 8n, 30n]
        : [0n, 0n, 0n, 0n, 1n, 122n, 82n, 0n, 1n, 120n, 16n, 1n, 27n, 12n, 7n, 8n, 144n, 1n]
    )
  );
  const n = al_wrap((4n + al_len(body)));
  const padded = xaDwcPad8(n, body);
  const total = al_wrap((n + al_wrap((al_len(padded) - al_len(body)))));
  return xaDwcBytes(append(padded, xaDwcUint(al_wrap((total - 4n)), 4n, null)));
}

/** One `.eh_frame` FDE (self-relative `cie-ptr`, 4-byte PC-relative `pc_begin` zeroed for RELA, 4-byte `flen`, aug len 0). */
export function xaDwEhFde(ciePtr: unknown, flen: unknown, ops: unknown): unknown {
  const n = al_wrap((17n + al_len(ops)));
  const pad = (al_wrap((8n - (n & 7n))) & 7n);
  const hdr = xaDwcUint(
    0n,
    1n,
    xaDwcUint(
      flen,
      4n,
      xaDwcUint(0n, 4n, xaDwcUint(ciePtr, 4n, xaDwcUint(al_wrap((al_wrap((n + pad)) - 4n)), 4n, null)))
    )
  );
  return xaDwcBytes(xaDwcPad8(n, append(ops, hdr)));
}

/** Build `.eh_frame` FDEs using `xa-dw-fn-ops`: `#(fde-bytes count failed pc32-relocs)`. */
export function xaDwEhFramesLoop(s: unknown, funcs: unknown, pos: unknown, acc: unknown, rel: unknown, nf: unknown, nbad: unknown, a64: unknown): unknown {
  if ((funcs === null)) {
    return [((acc === null) ? "" : bytesConcat(reverse(acc))), nf, nbad, reverse(rel)];
  } else {
    const f = head(funcs);
    const off = nth(0n, f);
    const flen = nth(1n, f);
    const ops = ((flen <= 0n) ? null : xaDwFnOps(s, off, flen, nth(2n, f), a64));
    if ((ops === null)) {
      return xaDwEhFramesLoop(s, tail(funcs), pos, acc, rel, nf, ((flen <= 0n) ? nbad : al_wrap((nbad + 1n))), a64);
    } else {
      const fde = xaDwEhFde(al_wrap((pos + 4n)), flen, ops);
      return xaDwEhFramesLoop(s, tail(funcs), al_wrap((pos + al_len(fde))), cons(fde, acc), cons([al_wrap((pos + 8n)), 2n, sym("text"), off], rel), al_wrap((nf + 1n)), nbad, a64);
    }
  }
}

/** Assemble `.eh_frame` for ELF64 relocatable objects (Linux and Android): `#(section fde-count failed-count pc32-relocs)`. */
export function xaDwEhFrame(s: unknown, funcs: unknown, a64: unknown): unknown {
  const cie = xaDwEhCie(a64);
  const r = xaDwEhFramesLoop(s, funcs, al_len(cie), null, null, 0n, 0n, a64);
  return [bytesConcat([cie, al_at(r, 0n)]), al_at(r, 1n), al_at(r, 2n), al_at(r, 3n)];
}

/**
 * Section list of a `-g` static ELF: headers over the image's .text/.data/.bss, then the DWARF sections `dw`
 * (`#(info line ranges aranges)`), CFI, `.symtab`/`.strtab` and `.shstrtab` (filled in by `xa-dw-assemble`).
 * `lay` is `#(code-off code-end data-off data-size data-memsize data-vaddr)`, vbase 0x400000.
 */
export function xaDwElfSections(lay: unknown, dw: unknown, fs: unknown, frames: unknown): unknown {
  const codeoff = al_at(lay, 0n);
  const dataoff = al_at(lay, 2n);
  const datasz = al_at(lay, 3n);
  const dva = al_at(lay, 5n);
  const vb = 4194304n;
  const syms = xaDwFnSyms(fs, null);
  const st = xaDwSymtab(syms, 1n, 1n, [xaDwZeros(24n)], [xaDwU8(0n)]);
  return [
    xaDwSec("", 0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n, null),
    xaDwSec(".text", 1n, 6n, al_wrap((vb + codeoff)), codeoff, al_wrap((al_at(lay, 1n) - codeoff)), 0n, 0n, 32n, 0n, null),
    xaDwSec(".data", 1n, 3n, dva, dataoff, datasz, 0n, 0n, 16n, 0n, null),
    xaDwSec(".bss", 8n, 3n, al_wrap((dva + datasz)), al_wrap((dataoff + datasz)), al_wrap((al_at(lay, 4n) - datasz)), 0n, 0n, 16n, 0n, null),
    xaDwSec(".debug_abbrev", 1n, 0n, 0n, 0n, 0n, 0n, 0n, 1n, 0n, xaDwAbbrev()),
    xaDwSec(".debug_info", 1n, 0n, 0n, 0n, 0n, 0n, 0n, 1n, 0n, al_at(dw, 0n)),
    xaDwSec(".debug_line", 1n, 0n, 0n, 0n, 0n, 0n, 0n, 1n, 0n, al_at(dw, 1n)),
    xaDwSec(".debug_ranges", 1n, 0n, 0n, 0n, 0n, 0n, 0n, 1n, 0n, al_at(dw, 2n)),
    xaDwSec(".debug_aranges", 1n, 0n, 0n, 0n, 0n, 0n, 0n, 1n, 0n, al_at(dw, 3n)),
    xaDwSec(".debug_frame", 1n, 0n, 0n, 0n, 0n, 0n, 0n, 8n, 0n, frames),
    xaDwSec(".debug_loc", 1n, 0n, 0n, 0n, 0n, 0n, 0n, 1n, 0n, al_at(dw, 4n)),
    xaDwSec(".debug_str", 1n, 48n, 0n, 0n, 0n, 0n, 0n, 1n, 1n, al_at(dw, 5n)),
    xaDwSec(".symtab", 2n, 0n, 0n, 0n, 0n, 13n, al_wrap((al_len(syms) + 1n)), 8n, 24n, head(st)),
    xaDwSec(".strtab", 3n, 0n, 0n, 0n, 0n, 0n, 0n, 1n, 0n, tail(st)),
    xaDwSec(".shstrtab", 3n, 0n, 0n, 0n, 0n, 0n, 0n, 1n, 0n, "")
  ];
}

/**
 * Build the `-g` ELF from a capture: the unchanged image (its header's section-table fields aside) followed by the
 * debug sections. `dbg` is `(comp-dir (program-sources ...) (runtime-sources ...) ((old . new) ...) runtime-root)`,
 * main program source first (see `xa-dw-display`); `a64` selects AArch64 code (CFI decoder and registers).
 */
/** @caps (!fs-ro !try) */
export function xaDwarfElfFromCapture(cap: unknown, dbg: unknown, a64: unknown): unknown {
  const parts = al_at(cap, 1n);
  const funs = al_at(cap, 2n);
  const usrcs = nth(1n, dbg);
  const rsrcs = nth(2n, dbg);
  const img = xaDwFlatten(tail(al_at(parts, 0n)), null, 0n, null);
  const tbl = al_at(parts, 1n);
  const codeoff = (al_truthy(al_at(parts, 6n)) ? xaElfAirJitCodeOff() : xaElfCodeOff());
  const lo = al_wrap((4194304n + codeoff));
  const hi = al_wrap((4194304n + al_at(parts, 2n)));
  const lmap = xaDwCodeLabels(mapKeys(tbl), tbl, lo, hi, new Map());
  const sc = xaDwScanSources(usrcs);
  const ctx = [
    lmap,
    xaDwFidNames(((funs === null) ? null : mapKeys(funs)), funs, new Map()),
    xaDwLamOwners(mapKeys(tbl), new Map()),
    al_at(sc, 0n),
    al_at(sc, 1n),
    xaDwScanRtSources(rsrcs, 1n, new Map(), a64),
    al_wrap((al_len(rsrcs) + 1n))
  ];
  const fs = xaDwFillLines(xaDwFnRecords(xaDwcIsort(mapKeys(lmap)), hi, ctx, null), al_at(sc, 2n));
  const frames = xaDwDebugFrame(al_sub(img, codeoff, al_at(parts, 2n)), lo, xaDwCfiFuncs(fs, lo, null), a64);
  const disp = xaDwDisplay(dbg);
  const ufs = xaDwFilterUser(fs, true, null);
  const dctx = ((al_len(cap) > 4n) ? al_at(cap, 4n) : null);
  const inlMap = (
    (vecp(dctx) && (al_len(dctx) > 3n) && vecp(al_at(dctx, 3n)))
      ? al_at(al_at(dctx, 3n), 1n)
      : null
  );
  const fnLocs = ((vecp(dctx) && (al_len(dctx) > 4n)) ? al_at(dctx, 4n) : null);
  const vstarts = xaDwsVarStarts(mapKeys(tbl), tbl, lo, hi, new Map());
  const jts = xaDwlJtAddrs(mapKeys(tbl), tbl, lo, hi, null);
  const inlm = xaDwsInlineSpans(tbl, inlMap, ufs, lo, hi);
  const va = xaDwlCuAll(
    ufs,
    funs,
    ((al_len(cap) > 3n) ? al_at(cap, 3n) : null),
    img,
    4194304n,
    fnLocs,
    vstarts,
    jts,
    a64,
    null,
    new Map(),
    new Map(),
    0n,
    null,
    null
  );
  const uext = [al_at(va, 0n), al_at(va, 1n), inlm, al_at(sc, 0n), al_at(va, 2n), xaDwScanStructs(usrcs)];
  const dw = xaDwDebugSections(ufs, xaDwsLabelRows(tbl, lo, hi), uext, al_at(disp, 1n), xaDwFilterUser(fs, null, null), append(al_at(disp, 3n), ["<alien-runtime>"]), al_at(disp, 0n), al_at(disp, 2n));
  const lay = [
    codeoff,
    al_at(parts, 2n),
    al_at(parts, 3n),
    al_at(parts, 4n),
    al_at(parts, 5n),
    ((al_len(parts) > 7n) ? al_at(parts, 7n) : al_wrap((4194304n + al_at(parts, 3n))))
  ];
  return xaDwAssemble(img, xaDwElfSections(lay, dw, fs, al_at(frames, 0n)));
}

/**
 * `-g` twin of `xa-compile-air-m4b-elf-full-prof`: compiles exactly as it does, with the module flagged `:dbg`,
 * then appends DWARF 4 debug info, CFI and a symbol table to the unchanged image. `dbg` is the source description
 * of `xa-dwarf-elf-from-capture`; the result is the finished ELF as one byte string.
 */
/** @caps (!jit !io !fs-ro !try) */
export function xaCompileAirM4bElfDbg(forms: unknown, capsStr: unknown, shk: unknown, prof: unknown, pure: unknown, o2: unknown, contracts: unknown, traceFn: unknown, dbg: unknown): unknown {
  const hd = xaAirPrepCmodHead(
    forms,
    capsStr,
    shk,
    prof,
    pure,
    o2,
    contracts,
    traceFn,
    true,
    xaAirCliTcMode(),
    null,
    null,
    null
  );
  const mod1c = xaCmodUpd(al_at(hd, 0n), _dbg, xaDwsCtx(nth(1n, dbg)));
  const cap = xaAirM4bElfFromPrep(mod1c, al_at(hd, 1n), o2, prof);
  if ((vecp(cap) && al_eq(al_at(cap, 0n), sym("xa-dwarf-capture")))) {
    return xaDwarfElfFromCapture(cap, dbg, null);
  } else {
    throw new Error("-g: internal error: the M4b pipeline dropped the debug-info request");
  }
}

