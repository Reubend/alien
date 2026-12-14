// [Alien pure view (ts) | 126 fns, 0 structs | 8 effectful]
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
function al_map_get_or(m: any, k: any, d: any): any { // preserves nil values when key is present
  if (!(m instanceof Map)) throw new TypeError("map-get-or: expected map");
  return m.has(k) ? m.get(k) : d;
}
function al_vec_get_or(v: any, i: any, d: any): any { // negative i counts from the end; out of range returns default
  if (!Array.isArray(v)) throw new TypeError("vec-get-or: expected vec");
  const idx = al_idx(i);
  const k = idx < 0 ? v.length + idx : idx;
  return (k >= 0 && k < v.length) ? v[k] : d;
}
function al_mod(a: any, b: any): any { // integer floored modulo: result has the sign of b
  if (typeof a !== "bigint" || typeof b !== "bigint") throw new TypeError("mod expects integer operands");
  if (b === 0n) throw new Error("division by zero");
  const m = a % b;
  return (m !== 0n && (m < 0n) !== (b < 0n)) ? m + b : m;
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** True when string `s` is in list `xs`. */
export function xalXifRecSeenP(s: string, xs: unknown): boolean {
  if ((xs === null)) {
    return null;
  } else if (al_equal(head(xs), s)) {
    return true;
  } else {
    return xalXifRecSeenP(s, tail(xs));
  }
}

/** Validates the items of one record form: fields, then an optional `&open [row]` tail, with no duplicate key. */
export function xalXifRecItemsOkP(items: unknown, seen: unknown): boolean {
  if ((items === null)) {
    return true;
  } else if ((!pairp(items))) {
    return null;
  } else if ((symbolp(head(items)) &&
    (!(head(items) === null)) &&
    al_equal(stringDowncase(al_str(head(items))), "&open"))) {
    return (
      al_bool((tail(items) === null)) ||
      (
        pairp(tail(items)) &&
        (
          al_bool((tail(tail(items)) === null)) &&
          (
            symbolp(head(tail(items))) &&
            (
              al_bool((!(head(tail(items)) === null))) &&
              (
                al_bool((!(al_eq(head(tail(items)), true)))) &&
                (
                  al_bool((!(al_at(al_str(head(tail(items))), 0n) === 33n))) &&
                  al_bool((!al_truthy(xalXifRecKwP(head(tail(items))))))
                )
              )
            )
          )
        )
      )
    );
  } else {
    const it = head(items);
    return (
      pairp(it)
        ? (
          al_truthy(xalXifProperListP(it))
            ? (
              al_truthy(xalXifRecKwP(head(it)))
                ? (
                  ((xalListLen(it) === 2n) ||
                    ((xalListLen(it) === 3n) &&
                      symbolp(nth(1n, it)) &&
                      (!(nth(1n, it) === null)) &&
                      al_equal(stringDowncase(al_str(nth(1n, it))), ":opt")))
                    ? (
                      (!(al_truthy(xalXifRecSeenP(al_str(head(it)), seen))))
                        ? xalXifRecItemsOkP(tail(items), cons(al_str(head(it)), seen))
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
}

/** Pushes the field types of a (validated) record form's items onto the walk stack, so nested records are checked. */
export function xalXifRecPushTypes(items: unknown, rem: unknown): unknown {
  if ((!pairp(items))) {
    return rem;
  } else if ((pairp(head(items)) && pairp(tail(head(items))))) {
    return xalXifRecPushTypes(tail(items), cons((pairp(tail(tail(head(items)))) ? nth(2n, head(items)) : nth(1n, head(items))), rem));
  } else {
    return xalXifRecPushTypes(tail(items), rem);
  }
}

/** Validate that an unescaped XIF1 'S' stub parses as one plain or generic/effect-poly def/defun matching the declared name with proper parameter list. */
export function xalXifValidStubP(name: string, stub: string): boolean {
  return xalXifValidStubArP(name, -1n, stub);
}

/** S line body "name arity stub": returns (vec name arity stub-text) or nil */
export function xalXifParseSig(body: string): unknown {
  const n = al_len(body);
  const s1 = stringFind(body, " ", 0n);
  if ((s1 <= 0n)) {
    return null;
  } else {
    const s2 = stringFind(body, " ", al_wrap((s1 + 1n)));
    if ((s2 <= al_wrap((s1 + 1n)))) {
      return null;
    } else if ((!(al_truthy(xalIsIntSlice(body, al_wrap((s1 + 1n)), s2))))) {
      return null;
    } else {
      const nm = xalUnescSlice(body, 0n, s1);
      const stub = xalXifUnescLine(body, al_wrap((s2 + 1n)), n);
      if (((nm === null) || (stub === null))) {
        return null;
      } else {
        const [ar, ok] = xalParseIntSlice(body, al_wrap((s1 + 1n)), s2);
        if ((al_truthy(ok) && (ar >= 0n) && al_truthy(xalXifValidStubArP(nm, ar, stub)))) {
          return [nm, ar, stub];
        } else {
          return null;
        }
      }
    }
  }
}

/** Parses interface text -> (values (vec trigs metas sigs) err). metas: sexp texts, sigs: (vec name ar stub) in order. */
export function xalXifParseLoop(text: string, pos: bigint, n: bigint, seenT: boolean, trigs: XalStrlist, metas: XalStrlist, sigs: XalVeclist): unknown {
  if ((pos >= n)) {
    if ((!al_truthy(xalT18IfaceMetaOkP(metas)))) {
      return [null, "Malformed interface metadata line"];
    } else if ((!(al_truthy(xalT21IfaceOkP(metas, sigs))))) {
      return [null, "cross-unit interface of unit uses Wave-T21 records without the t21 marker"];
    } else {
      return [[trigs, reverse(metas), reverse(sigs)], null];
    }
  } else {
    const e = xalXifLineEnd(text, pos, n);
    const nxt = al_wrap((e + 1n));
    if ((e === pos)) {
      return xalXifParseLoop(text, nxt, n, seenT, trigs, metas, sigs);
    } else {
      const c = al_at(text, pos);
      if (((al_wrap((e - pos)) > 1n) && (al_at(text, al_wrap((pos + 1n))) === 32n))) {
        if ((c === 84n)) {
          if (al_truthy(seenT)) {
            return [null, "Duplicate interface trigger line"];
          } else {
            const [ts, terr] = xalXifSplitSp(text, al_wrap((pos + 2n)), e, al_wrap((pos + 2n)), null);
            if (al_truthy(terr)) {
              return [null, terr];
            } else {
              return xalXifParseLoop(text, nxt, n, true, ts, metas, sigs);
            }
          }
        } else if ((c === 77n)) {
          const m = xalXifUnescLine(text, al_wrap((pos + 2n)), e);
          if ((al_truthy(m) && al_truthy(xalXifValidMetaP(m)))) {
            return xalXifParseLoop(text, nxt, n, seenT, trigs, cons(m, metas), sigs);
          } else {
            return [null, "Malformed interface metadata line"];
          }
        } else if ((c === 83n)) {
          const sg = xalXifParseSig(al_sub(text, al_wrap((pos + 2n)), e));
          if (al_truthy(sg)) {
            return xalXifParseLoop(text, nxt, n, seenT, trigs, metas, cons(sg, sigs));
          } else {
            return [null, "Malformed interface signature line"];
          }
        } else {
          return [null, "Unknown interface line"];
        }
      } else if (((c === 84n) && (al_wrap((e - pos)) === 1n))) {
        if (al_truthy(seenT)) {
          return [null, "Duplicate interface trigger line"];
        } else {
          return xalXifParseLoop(text, nxt, n, true, null, metas, sigs);
        }
      } else {
        return [null, "Unknown interface line"];
      }
    }
  }
}

/**
 * Validate the 'XIF1\n' header and parse a cached module interface into triggers, metas, and typed signatures; the
 * W13-C shard (xa-xao-abi-entry-check) vets the interface's `abi-entry` records first.
 */
export function xalXifParse(text: string): unknown {
  if ((!(al_truthy(stringEqAt(text, 0n, "XIF1\n"))))) {
    return [null, "Invalid interface header"];
  } else if ((!al_truthy(xaXaoAbiEntryCheck(text)))) {
    return [null, "Invalid interface abi-entry record"];
  } else {
    return xalXifParseLoop(text, 5n, al_len(text), null, null, null, null);
  }
}

/** Compute the content-addressed cache filename ('xif_<hash>.xif') for a unit's interface file. */
export function xalXifPath(cacheDir: string, compKey: string, h16: string): string {
  return xalPathJoin(cacheDir, ("xif_" + xalHash16Multi([compKey, "xif5", h16]) + ".xif"));
}

/** Check whether a byte is a true parse-lisp delimiter (whitespace 9/10/13/32 or syntax delimiters). */
export function xalPrescanDelimP(c: bigint): boolean {
  return (
    al_bool((c === 32n)) ||
    (
      al_bool((c === 10n)) ||
      (
        al_bool((c === 9n)) ||
        (
          al_bool((c === 13n)) ||
          (
            al_bool((c === 40n)) ||
            (
              al_bool((c === 41n)) ||
              (
                al_bool((c === 59n)) ||
                (
                  al_bool((c === 34n)) ||
                  (al_bool((c === 39n)) || (al_bool((c === 44n)) || al_bool((c === 96n))))
                )
              )
            )
          )
        )
      )
    )
  );
}

/** Scan end index of an unescaped Lisp atom token starting at i, stopping on true parse-lisp delimiters, escapes, or non-WS control bytes. */
export function xalPrescanAtomEnd(s: string, i: bigint, n: bigint): bigint {
  if ((i >= n)) {
    return i;
  } else {
    const c = al_at(s, i);
    if ((al_truthy(xalPrescanDelimP(c)) || (c < 32n) || (c === 124n) || (c === 92n))) {
      return i;
    } else {
      return xalPrescanAtomEnd(s, al_wrap((i + 1n)), n);
    }
  }
}

/** Test whether a top-level form head keyword requires XIF1 interface extraction. */
export function xalIfaceHeadKwP(tok: string): boolean {
  return (
    al_equal(tok, "defmacro") ||
    (
      al_equal(tok, "module") ||
      (
        al_equal(tok, "struct") ||
        (
          al_equal(tok, "defstruct") ||
          (
            al_equal(tok, "newtype") ||
            (
              al_equal(tok, "data") ||
              (
                al_equal(tok, "trait") ||
                (
                  al_equal(tok, "impl") ||
                  (al_equal(tok, "type") || (al_equal(tok, "extern-c") || al_equal(tok, "export-c")))
                )
              )
            )
          )
        )
      )
    )
  );
}

/** Conservatively scan source text to test whether xa-xao-iface could emit any non-empty triggers, metas, or sigs. */
export function xalUnitMayHaveIfaceLoop(s: string, i: bigint, n: bigint, depth: bigint, hst: bigint): boolean {
  if ((i >= n)) {
    return al_bool((!(depth === 0n)));
  } else {
    const c = al_at(s, i);
    if (((c === 32n) || (c === 10n) || (c === 9n) || (c === 13n))) {
      return xalUnitMayHaveIfaceLoop(s, bytesSkipWs(s, al_wrap((i + 1n))), n, depth, hst);
    } else if ((c < 32n)) {
      return true;
    } else if ((c === 59n)) {
      const nl = bytesFindByte(s, al_wrap((i + 1n)), 10n);
      return xalUnitMayHaveIfaceLoop(s, ((nl < 0n) ? n : al_wrap((nl + 1n))), n, depth, hst);
    } else if ((c === 34n)) {
      if (((hst >= 1n) && (hst <= 4n))) {
        return true;
      } else {
        return xalUnitMayHaveIfaceLoop(s, xalMacSkipStr(s, al_wrap((i + 1n)), n), n, depth, (((hst === 5n) || (hst === 6n)) ? 0n : hst));
      }
    } else if ((c === 124n)) {
      if (((hst >= 1n) && (hst <= 6n))) {
        return true;
      } else {
        const res = xalMacScanBar(s, al_wrap((i + 1n)), n, 0n, true);
        if (al_truthy(head(res))) {
          return true;
        } else {
          return xalUnitMayHaveIfaceLoop(s, tail(res), n, depth, 0n);
        }
      }
    } else if ((c === 92n)) {
      if (((hst >= 1n) && (hst <= 6n))) {
        return true;
      } else {
        return xalUnitMayHaveIfaceLoop(s, bytesScanAtom(s, al_wrap((i + 1n))), n, depth, 0n);
      }
    } else if (((c === 39n) || (c === 96n) || (c === 44n))) {
      if (((hst >= 1n) && (hst <= 4n))) {
        return true;
      } else {
        return xalUnitMayHaveIfaceLoop(s, al_wrap((i + 1n)), n, depth, 0n);
      }
    } else if (((c === 35n) && (al_wrap((i + 1n)) < n) && (al_at(s, al_wrap((i + 1n))) === 40n))) {
      if (((hst >= 1n) && (hst <= 4n))) {
        return true;
      } else {
        return xalUnitMayHaveIfaceLoop(s, al_wrap((i + 1n)), n, depth, 0n);
      }
    } else if ((c === 40n)) {
      if ((depth === 0n)) {
        return xalUnitMayHaveIfaceLoop(s, al_wrap((i + 1n)), n, 1n, 1n);
      } else if ((hst === 1n)) {
        return true;
      } else if ((hst === 2n)) {
        return true;
      } else if ((hst === 3n)) {
        return xalUnitMayHaveIfaceLoop(s, al_wrap((i + 1n)), n, al_wrap((depth + 1n)), 4n);
      } else if ((hst === 4n)) {
        return true;
      } else if ((hst === 5n)) {
        return xalUnitMayHaveIfaceLoop(s, al_wrap((i + 1n)), n, al_wrap((depth + 1n)), 6n);
      } else {
        return xalUnitMayHaveIfaceLoop(s, al_wrap((i + 1n)), n, al_wrap((depth + 1n)), 0n);
      }
    } else if ((c === 41n)) {
      if ((depth <= 0n)) {
        return true;
      } else if (((depth === 2n) && (hst === 4n))) {
        return xalUnitMayHaveIfaceLoop(s, al_wrap((i + 1n)), n, 1n, 5n);
      } else if ((depth === 1n)) {
        return xalUnitMayHaveIfaceLoop(s, al_wrap((i + 1n)), n, 0n, 0n);
      } else {
        return xalUnitMayHaveIfaceLoop(s, al_wrap((i + 1n)), n, al_wrap((depth - 1n)), 0n);
      }
    } else {
      const e = bytesScanAtom(s, al_wrap((i + 1n)));
      if ((((c === 100n) || (c === 68n)) && al_truthy(xalMacMatchAtP(s, i, n)))) {
        return true;
      } else if (((al_wrap((e - i)) === 6n) &&
        ((c === 118n) || (c === 86n)) &&
        al_equal(stringDowncase(al_sub(s, i, e)), "values"))) {
        return true;
      } else if ((hst === 1n)) {
        const tok = stringDowncase(al_sub(s, i, e));
        if (al_truthy(xalIfaceHeadKwP(tok))) {
          return true;
        } else if ((al_equal(tok, "def") || al_equal(tok, "defun"))) {
          return xalUnitMayHaveIfaceLoop(s, e, n, depth, 2n);
        } else {
          return xalUnitMayHaveIfaceLoop(s, e, n, depth, 0n);
        }
      } else if ((hst === 2n)) {
        return xalUnitMayHaveIfaceLoop(s, e, n, depth, 3n);
      } else if ((hst === 3n)) {
        if (al_equal(stringDowncase(al_sub(s, i, e)), "nil")) {
          return xalUnitMayHaveIfaceLoop(s, e, n, depth, 5n);
        } else {
          return true;
        }
      } else if ((hst === 4n)) {
        if ((c === 33n)) {
          return true;
        } else {
          return xalUnitMayHaveIfaceLoop(s, e, n, depth, 4n);
        }
      } else if ((hst === 5n)) {
        if ((((al_wrap((e - i)) === 2n) && (c === 45n) && (al_at(s, al_wrap((i + 1n))) === 62n)) ||
          ((c === 33n) && (al_wrap((e - i)) >= 2n)))) {
          return true;
        } else {
          return xalUnitMayHaveIfaceLoop(s, e, n, depth, 0n);
        }
      } else if ((hst === 6n)) {
        if (((c === 33n) && (al_wrap((e - i)) >= 2n))) {
          return true;
        } else {
          return xalUnitMayHaveIfaceLoop(s, e, n, depth, 0n);
        }
      } else {
        return xalUnitMayHaveIfaceLoop(s, e, n, depth, 0n);
      }
    }
  }
}

/** Conservative fast check deciding whether a unit's source may have a non-empty XIF1 interface. */
export function xalUnitMayHaveIfaceP(src: unknown): boolean {
  if ((src === null)) {
    return true;
  } else {
    const n = al_len(src);
    return xalUnitMayHaveIfaceLoop(src, xalSkipShebang(src, n), n, 0n, 0n);
  }
}

/** Append a length-prefixed token onto the XIF header fingerprint accumulator. */
export function xalXifPushTok(acc: unknown, tok: unknown): unknown {
  return cons(tok, cons(bytesU32(al_len(tok)), acc));
}

/** Advance the interface header state at a list opener. */
// local
function xalIfaceHdrOpen(s: string, i: bigint, n: bigint, depth: bigint, bdepth: bigint, mode: bigint, mayIf: boolean, acc: readonly string[]): unknown {
  if ((depth === bdepth)) {
    return xalIfaceHdrLoop(s, al_wrap((i + 1n)), n, al_wrap((depth + 1n)), bdepth, 1n, mayIf, acc);
  } else if (((mode === 1n) || (mode === 3n) || (mode === 12n) || (mode === 13n))) {
    return [null, true];
  } else if ((mode === 4n)) {
    return xalIfaceHdrLoop(s, al_wrap((i + 1n)), n, al_wrap((depth + 1n)), bdepth, 12n, true, xalXifPushTok(acc, "("));
  } else if ((mode === 2n)) {
    return xalIfaceHdrLoop(s, al_wrap((i + 1n)), n, al_wrap((depth + 1n)), bdepth, 2n, mayIf, xalXifPushTok(acc, "("));
  } else if ((mode === 5n)) {
    return xalIfaceHdrLoop(s, al_wrap((i + 1n)), n, al_wrap((depth + 1n)), bdepth, 6n, mayIf, xalXifPushTok(acc, "("));
  } else if ((mode === 6n)) {
    return xalIfaceHdrLoop(s, al_wrap((i + 1n)), n, al_wrap((depth + 1n)), bdepth, 6n, true, xalXifPushTok(acc, "("));
  } else if (((mode === 7n) || (mode === 10n))) {
    return xalIfaceHdrLoop(s, al_wrap((i + 1n)), n, al_wrap((depth + 1n)), bdepth, 11n, mayIf, acc);
  } else if (((mode === 8n) || (mode === 9n))) {
    return xalIfaceHdrLoop(s, al_wrap((i + 1n)), n, al_wrap((depth + 1n)), bdepth, 9n, true, xalXifPushTok(acc, "("));
  } else {
    return xalIfaceHdrLoop(s, al_wrap((i + 1n)), n, al_wrap((depth + 1n)), bdepth, 0n, mayIf, acc);
  }
}

/** Close a list and finalize completed module, type or capability header tokens. */
// local
function xalIfaceHdrClose(s: string, i: bigint, n: bigint, depth: bigint, bdepth: bigint, mode: bigint, mayIf: boolean, acc: readonly string[]): unknown {
  if ((depth <= 0n)) {
    return [null, true];
  } else if (((depth === 1n) && (bdepth === 1n))) {
    return xalIfaceHdrLoop(s, al_wrap((i + 1n)), n, 0n, 0n, 0n, mayIf, xalXifPushTok(acc, ")mod"));
  } else if (((mode === 1n) || (mode === 3n) || (mode === 4n) || (mode === 5n) || (mode === 8n))) {
    return [null, true];
  } else if ((mode === 12n)) {
    const nd = al_wrap((depth - 1n));
    if ((nd === al_wrap((bdepth + 1n)))) {
      return xalIfaceHdrLoop(s, al_wrap((i + 1n)), n, nd, bdepth, 5n, true, xalXifPushTok(acc, ")"));
    } else {
      return [null, true];
    }
  } else if ((mode === 13n)) {
    const nd = al_wrap((depth - 1n));
    if ((nd === al_wrap((bdepth + 1n)))) {
      return xalIfaceHdrLoop(s, al_wrap((i + 1n)), n, nd, bdepth, 0n, true, xalXifPushTok(acc, ")!cap"));
    } else {
      return [null, true];
    }
  } else if ((mode === 2n)) {
    const nd = al_wrap((depth - 1n));
    return xalIfaceHdrLoop(s, al_wrap((i + 1n)), n, nd, bdepth, ((nd === bdepth) ? 0n : 2n), mayIf, xalXifPushTok(acc, ")"));
  } else if ((mode === 6n)) {
    const nd = al_wrap((depth - 1n));
    if ((nd === al_wrap((bdepth + 1n)))) {
      return xalIfaceHdrLoop(s, al_wrap((i + 1n)), n, nd, bdepth, 7n, mayIf, xalXifPushTok(acc, ")"));
    } else {
      return xalIfaceHdrLoop(s, al_wrap((i + 1n)), n, nd, bdepth, 6n, mayIf, xalXifPushTok(acc, ")"));
    }
  } else if ((mode === 9n)) {
    const nd = al_wrap((depth - 1n));
    if ((nd === al_wrap((bdepth + 1n)))) {
      return xalIfaceHdrLoop(s, al_wrap((i + 1n)), n, nd, bdepth, 10n, mayIf, xalXifPushTok(acc, ")"));
    } else {
      return xalIfaceHdrLoop(s, al_wrap((i + 1n)), n, nd, bdepth, 9n, mayIf, xalXifPushTok(acc, ")"));
    }
  } else {
    return xalIfaceHdrLoop(s, al_wrap((i + 1n)), n, al_wrap((depth - 1n)), bdepth, 0n, mayIf, acc);
  }
}

/** Record interface-relevant atoms, or give up the fast key when a token needs the full reader. */
// local
function xalIfaceHdrAtom(s: string, i: bigint, n: bigint, depth: bigint, bdepth: bigint, mode: bigint, mayIf: boolean, acc: readonly string[], c: bigint): unknown {
  const e = xalPrescanAtomEnd(s, i, n);
  if (((e < n) &&
    ((al_at(s, e) === 124n) ||
      (al_at(s, e) === 92n) ||
      ((al_at(s, e) < 32n) &&
        (!((al_at(s, e) === 9n) || (al_at(s, e) === 10n) || (al_at(s, e) === 13n))))))) {
    return [null, true];
  } else if ((((c === 100n) || (c === 68n)) && al_truthy(xalMacMatchAtP(s, i, n)))) {
    return [null, true];
  } else if (((al_wrap((e - i)) === 6n) &&
    ((c === 118n) || (c === 86n)) &&
    al_equal(stringDowncase(al_sub(s, i, e)), "values"))) {
    return [null, true];
  } else if ((depth === bdepth)) {
    return xalIfaceHdrLoop(s, e, n, depth, bdepth, 0n, mayIf, acc);
  } else if ((mode === 1n)) {
    const tok = stringDowncase(al_sub(s, i, e));
    if (al_equal(tok, "defmacro")) {
      return [null, true];
    } else if ((al_equal(tok, "struct") ||
      al_equal(tok, "defstruct") ||
      al_equal(tok, "newtype") ||
      al_equal(tok, "data") ||
      al_equal(tok, "type") ||
      al_equal(tok, "export") ||
      al_equal(tok, "import") ||
      al_equal(tok, "extern-c") ||
      al_equal(tok, "export-c") ||
      al_equal(tok, "trait") ||
      al_equal(tok, "impl"))) {
      return xalIfaceHdrLoop(s, e, n, depth, bdepth, 2n, true, xalXifPushTok(xalXifPushTok(acc, "("), tok));
    } else if (al_equal(tok, "module")) {
      if ((bdepth > 0n)) {
        return [null, true];
      } else {
        return xalIfaceHdrLoop(s, e, n, depth, bdepth, 3n, true, xalXifPushTok(xalXifPushTok(acc, "("), tok));
      }
    } else if ((al_equal(tok, "def") || al_equal(tok, "defun"))) {
      return xalIfaceHdrLoop(s, e, n, depth, bdepth, 4n, mayIf, xalXifPushTok(xalXifPushTok(acc, "("), "def"));
    } else {
      return xalIfaceHdrLoop(s, e, n, depth, bdepth, 0n, mayIf, acc);
    }
  } else if ((mode === 2n)) {
    return xalIfaceHdrLoop(s, e, n, depth, bdepth, 2n, mayIf, xalXifPushTok(acc, stringDowncase(al_sub(s, i, e))));
  } else if ((mode === 3n)) {
    return xalIfaceHdrLoop(s, e, n, depth, 1n, 0n, true, xalXifPushTok(acc, stringDowncase(al_sub(s, i, e))));
  } else if ((mode === 4n)) {
    return xalIfaceHdrLoop(s, e, n, depth, bdepth, 5n, mayIf, xalXifPushTok(acc, stringDowncase(al_sub(s, i, e))));
  } else if ((mode === 5n)) {
    const tok = stringDowncase(al_sub(s, i, e));
    if (al_equal(tok, "nil")) {
      return xalIfaceHdrLoop(s, e, n, depth, bdepth, 7n, mayIf, xalXifPushTok(acc, "nil"));
    } else {
      return [null, true];
    }
  } else if ((mode === 6n)) {
    const ptok = stringDowncase(al_sub(s, i, e));
    return xalIfaceHdrLoop(s, e, n, depth, bdepth, 6n, (al_truthy(mayIf) ? mayIf : (al_bool((c === 33n)) || al_equal(ptok, "&rest"))), xalXifPushTok(acc, ptok));
  } else if ((mode === 7n)) {
    if (((al_wrap((e - i)) === 2n) && (c === 45n) && (al_at(s, al_wrap((i + 1n))) === 62n))) {
      return xalIfaceHdrLoop(s, e, n, depth, bdepth, 8n, true, xalXifPushTok(acc, "->"));
    } else if (((c === 33n) && (al_wrap((e - i)) >= 2n))) {
      return xalIfaceHdrLoop(s, e, n, depth, bdepth, 0n, true, xalXifPushTok(acc, ("!cap:" + stringDowncase(al_sub(s, i, e)))));
    } else {
      return xalIfaceHdrLoop(s, e, n, depth, bdepth, 0n, mayIf, acc);
    }
  } else if ((mode === 8n)) {
    return xalIfaceHdrLoop(s, e, n, depth, bdepth, 10n, true, xalXifPushTok(acc, stringDowncase(al_sub(s, i, e))));
  } else if ((mode === 9n)) {
    return xalIfaceHdrLoop(s, e, n, depth, bdepth, 9n, true, xalXifPushTok(acc, stringDowncase(al_sub(s, i, e))));
  } else if ((mode === 10n)) {
    if (((c === 33n) && (al_wrap((e - i)) >= 2n))) {
      return xalIfaceHdrLoop(s, e, n, depth, bdepth, 0n, true, xalXifPushTok(acc, ("!cap:" + stringDowncase(al_sub(s, i, e)))));
    } else {
      return xalIfaceHdrLoop(s, e, n, depth, bdepth, 0n, mayIf, acc);
    }
  } else if ((mode === 11n)) {
    if (((c === 33n) && (al_wrap((e - i)) >= 2n))) {
      return xalIfaceHdrLoop(s, e, n, depth, bdepth, 13n, true, xalXifPushTok(xalXifPushTok(acc, "(!cap"), stringDowncase(al_sub(s, i, e))));
    } else {
      return xalIfaceHdrLoop(s, e, n, depth, bdepth, 0n, mayIf, acc);
    }
  } else if ((mode === 12n)) {
    return xalIfaceHdrLoop(s, e, n, depth, bdepth, 12n, true, xalXifPushTok(acc, stringDowncase(al_sub(s, i, e))));
  } else if ((mode === 13n)) {
    return xalIfaceHdrLoop(s, e, n, depth, bdepth, 13n, true, xalXifPushTok(acc, stringDowncase(al_sub(s, i, e))));
  } else {
    return xalIfaceHdrLoop(s, e, n, depth, bdepth, 0n, mayIf, acc);
  }
}

/**
 * Single-pass conservative scanner hashing only XIF-relevant forms (struct/defstruct/data/type/module/export/import + def/defun headers & caps),
 * skipping function bodies and comments while failing closed to full-h16 on defmacro, |...|, escapes, control bytes, or unusual syntax.
 * A bare `&rest` parameter marker counts as interface, even with no typed parameter and no return type: the
 * marker is what tells a dependent unit to pack its call sites, so a unit that gains or loses one must
 * produce a different header key instead of being written off as interface-free.
 * Modes: 0=skip body, 1=form head at bdepth+1, 2=record full decl form, 3=module name, 4=def header start, 5=def params start,
 * 6=def params body, 7=after def params (expect -> or !cap or skip), 8=return-type start, 9=return-type list body,
 * 10=after return-type (expect !cap or skip), 11=tentative cap list start, 12=generic def header body, 13=cap list body.
 */
export function xalIfaceHdrLoop(s: unknown, i: unknown, n: unknown, depth: unknown, bdepth: unknown, mode: unknown, mayIf: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    if (((depth === 0n) && (bdepth === 0n))) {
      return [(al_truthy(mayIf) ? xalHash16(bytesConcat(reverse(acc))) : ""), mayIf];
    } else {
      return [null, true];
    }
  } else {
    const c = al_at(s, i);
    if (((c === 32n) || (c === 10n) || (c === 9n) || (c === 13n))) {
      return xalIfaceHdrLoop(s, bytesSkipWs(s, al_wrap((i + 1n))), n, depth, bdepth, mode, mayIf, acc);
    } else if ((c < 32n)) {
      return [null, true];
    } else if ((c === 59n)) {
      const nl = bytesFindByte(s, al_wrap((i + 1n)), 10n);
      return xalIfaceHdrLoop(s, ((nl < 0n) ? n : al_wrap((nl + 1n))), n, depth, bdepth, mode, mayIf, acc);
    } else if (((c === 124n) || (c === 92n))) {
      return [null, true];
    } else if ((c === 34n)) {
      const ni = xalMacSkipStr(s, al_wrap((i + 1n)), n);
      if ((depth === bdepth)) {
        return [null, true];
      } else if (((mode === 1n) ||
        (mode === 3n) ||
        (mode === 4n) ||
        (mode === 5n) ||
        (mode === 12n) ||
        (mode === 13n))) {
        return [null, true];
      } else if (((mode === 2n) || (mode === 6n) || (mode === 9n))) {
        return xalIfaceHdrLoop(s, ni, n, depth, bdepth, mode, mayIf, xalXifPushTok(acc, al_sub(s, i, ni)));
      } else if ((mode === 8n)) {
        return xalIfaceHdrLoop(s, ni, n, depth, bdepth, 10n, true, xalXifPushTok(acc, al_sub(s, i, ni)));
      } else {
        return xalIfaceHdrLoop(s, ni, n, depth, bdepth, 0n, mayIf, acc);
      }
    } else if (((c === 39n) || (c === 96n) || (c === 44n))) {
      if ((depth === bdepth)) {
        return [null, true];
      } else if (((mode === 1n) ||
        (mode === 3n) ||
        (mode === 4n) ||
        (mode === 5n) ||
        (mode === 8n) ||
        (mode === 12n) ||
        (mode === 13n))) {
        return [null, true];
      } else if (((mode === 2n) || (mode === 6n) || (mode === 9n))) {
        const ni = (
          ((c === 44n) && (al_wrap((i + 1n)) < n) && (al_at(s, al_wrap((i + 1n))) === 64n))
            ? al_wrap((i + 2n))
            : al_wrap((i + 1n))
        );
        return xalIfaceHdrLoop(s, ni, n, depth, bdepth, mode, mayIf, xalXifPushTok(acc, al_sub(s, i, ni)));
      } else {
        return xalIfaceHdrLoop(s, al_wrap((i + 1n)), n, depth, bdepth, 0n, mayIf, acc);
      }
    } else if (((c === 35n) && (al_wrap((i + 1n)) < n) && (al_at(s, al_wrap((i + 1n))) === 40n))) {
      if (((depth === bdepth) ||
        (mode === 1n) ||
        (mode === 2n) ||
        (mode === 3n) ||
        (mode === 4n) ||
        (mode === 5n) ||
        (mode === 6n) ||
        (mode === 8n) ||
        (mode === 9n) ||
        (mode === 12n) ||
        (mode === 13n))) {
        return [null, true];
      } else {
        return xalIfaceHdrLoop(s, al_wrap((i + 1n)), n, depth, bdepth, 0n, mayIf, acc);
      }
    } else if ((c === 40n)) {
      return xalIfaceHdrOpen(s, i, n, depth, bdepth, mode, mayIf, acc);
    } else if ((c === 41n)) {
      return xalIfaceHdrClose(s, i, n, depth, bdepth, mode, mayIf, acc);
    } else {
      return xalIfaceHdrAtom(s, i, n, depth, bdepth, mode, mayIf, acc, c);
    }
  }
}

/** Compute a conservative XIF1 header cache key (falling back to full-h16 on defmacro/escapes) plus may-have-iface flag. */
export function xalIfaceHeaderKey(src: unknown, fullH16: unknown): unknown {
  if ((src === null)) {
    return [fullH16, true];
  } else {
    const n = al_len(src);
    const [hdrH16, mayIf] = xalIfaceHdrLoop(src, xalSkipShebang(src, n), n, 0n, 0n, 0n, null, null);
    if ((!al_truthy(mayIf))) {
      return ["", null];
    } else if ((hdrH16 === null)) {
      return [fullH16, true];
    } else {
      return [hdrH16, true];
    }
  }
}

/** Probe HMAC-authenticated .xif interface files (using header-key to skip body-only edits and keeping hit bytes) and enqueue 'iface' jobs for misses. */
/** @caps (!fs-ro !try) */
export function xalXifCollectLoopWith(origPaths: unknown, paths: unknown, hashes: unknown, sizes: unknown, idx: unknown, compKey: unknown, cacheDir: unknown, compilerBin: unknown, secret: unknown, srcMap: unknown, jobsRev: unknown, outRev: unknown): unknown {
  if ((paths === null)) {
    return [reverse(jobsRev), reverse(outRev)];
  } else {
    const p = head(paths);
    const h16 = head(hashes);
    const cachedSrc = (al_truthy(srcMap) ? (srcMap.get(idx) ?? null) : null);
    const src = (al_truthy(cachedSrc) ? cachedSrc : xalReadMatchingSource(p, h16));
    const [xifKey, mayIf] = xalIfaceHeaderKey(src, h16);
    if (((!(src === null)) && (!al_truthy(mayIf)))) {
      return xalXifCollectLoopWith(tail(origPaths), tail(paths), tail(hashes), tail(sizes), al_wrap((idx + 1n)), compKey, cacheDir, compilerBin, secret, srcMap, jobsRev, cons(null, outRev));
    } else {
      const xp = xalXifPath(cacheDir, compKey, xifKey);
      const txt = xalReadAuthentic(secret, xp);
      if (al_truthy(txt)) {
        return xalXifCollectLoopWith(tail(origPaths), tail(paths), tail(hashes), tail(sizes), al_wrap((idx + 1n)), compKey, cacheDir, compilerBin, secret, srcMap, jobsRev, cons(cons(sym("hit"), txt), outRev));
      } else {
        const job = [sym("iface"), compilerBin, p, null, [cacheDir, idx, h16, head(origPaths)], xp, head(sizes), secret];
        return xalXifCollectLoopWith(tail(origPaths), tail(paths), tail(hashes), tail(sizes), al_wrap((idx + 1n)), compKey, cacheDir, compilerBin, secret, srcMap, cons(job, jobsRev), cons(cons(sym("miss"), xp), outRev));
      }
    }
  }
}

/** Authenticate and parse every unit's .xif interface file (reusing already-authenticated hit bytes) into an index->interface map. */
/** @caps (!fs-ro !try) */
export function xalXifLoadAll(xps: unknown, secret: unknown, idx: unknown, acc: unknown): unknown {
  if ((xps === null)) {
    return [acc, null];
  } else {
    const xp = head(xps);
    if ((xp === null)) {
      return xalXifLoadAll(tail(xps), secret, al_wrap((idx + 1n)), mapPut(acc, idx, [null, null, null]));
    } else if ((pairp(xp) && al_eq(head(xp), sym("hit")))) {
      const [rec, perr] = xalXifParse(tail(xp));
      if (al_truthy(perr)) {
        return [null, (perr + ": cached interface")];
      } else {
        return xalXifLoadAll(tail(xps), secret, al_wrap((idx + 1n)), mapPut(acc, idx, rec));
      }
    } else {
      const path = (pairp(xp) ? tail(xp) : xp);
      const txt = xalReadAuthentic(secret, path);
      if ((txt === null)) {
        return [null, ("Cannot read module interface: " + path)];
      } else {
        const [rec, perr] = xalXifParse(txt);
        if (al_truthy(perr)) {
          return [null, (perr + ": " + path)];
        } else {
          return xalXifLoadAll(tail(xps), secret, al_wrap((idx + 1n)), mapPut(acc, idx, rec));
        }
      }
    }
  }
}

/** Test whether `s` occurs in a list of strings (used to skip a generic struct/data's own type parameters). */
export function xalXifStrInList(s: string, xs: unknown): boolean {
  if ((!pairp(xs))) {
    return null;
  } else if ((stringp(head(xs)) && al_equal(s, head(xs)))) {
    return true;
  } else {
    return xalXifStrInList(s, tail(xs));
  }
}

/** Test whether trigger owner list `idxs` includes any sibling unit index other than `self`. */
export function xalXifHasSibIdx(idxs: XalIntlist, self: bigint): boolean {
  if ((idxs === null)) {
    return null;
  } else if ((!(head(idxs) === self))) {
    return true;
  } else {
    return xalXifHasSibIdx(tail(idxs), self);
  }
}

/** Test whether any non-type-parameter symbol in `syms` triggers a sibling unit's metas in `tmap`. */
export function xalXifSymsHitSib(syms: XalStrlist, tparams: unknown, self: bigint, tmap: ReadonlyMap<string, XalIntlist>): boolean {
  if ((syms === null)) {
    return null;
  } else {
    const tok = head(syms);
    if (((!(al_truthy(xalXifStrInList(tok, tparams)))) &&
      al_truthy(xalXifHasSibIdx(xalXifTrigIdxs(tok, tmap), self)))) {
      return true;
    } else {
      return xalXifSymsHitSib(tail(syms), tparams, self, tmap);
    }
  }
}

/** Find the byte index of the last `/` in `s` (or -1 when absent) to derive generated constructor names. */
export function xalXifLastSlash(s: string, i: bigint, n: bigint, last: bigint): bigint {
  if ((i >= n)) {
    return last;
  } else {
    return xalXifLastSlash(s, al_wrap((i + 1n)), n, ((al_at(s, i) === 47n) ? i : last));
  }
}

/** Derive the generated constructor name (`make-<s>` or `<mod>/make-<s>`) for struct name `nstr`. */
export function xalXifStructCtorName(nstr: string): string {
  const sl = xalXifLastSlash(nstr, 0n, al_len(nstr), -1n);
  if ((sl < 0n)) {
    return ("make-" + nstr);
  } else {
    return (al_sub(nstr, 0n, al_wrap((sl + 1n))) + "make-" + al_sub(nstr, al_wrap((sl + 1n)), al_len(nstr)));
  }
}

/** Find the 2-arity constructor stub text for `ctor` in a unit's parsed XIF1 `S` records, or nil. */
export function xalXifFindCtor2Stub(sigs: XalVeclist, ctor: string): unknown {
  if ((sigs === null)) {
    return null;
  } else {
    const sg = head(sigs);
    if ((al_equal(al_at(sg, 0n), ctor) && (al_at(sg, 1n) === 2n))) {
      return al_at(sg, 2n);
    } else {
      return xalXifFindCtor2Stub(tail(sigs), ctor);
    }
  }
}

/**
 * Detect a 1-field struct `(struct S (x T))` that phase 1 misparsed as 2 untyped fields because `T` is a sibling type:
 * its generated 2-arg constructor stub `(def make-s (x t) ...)` carries the candidate type name `t` as its 2nd param.
 */
export function xalXifOneFieldHitSib(nstr: string, sigs: XalVeclist, tparams: unknown, self: bigint, tmap: ReadonlyMap<string, XalIntlist>): boolean {
  const stub = xalXifFindCtor2Stub(sigs, xalXifStructCtorName(nstr));
  if ((stub === null)) {
    return null;
  } else {
    const r = tryParseLisp(stub);
    if ((!(al_eq(al_at(r, 0n), sym("ok"))))) {
      return null;
    } else {
      const fs = al_at(r, 1n);
      const f = (pairp(fs) ? head(fs) : null);
      const ps = ((pairp(f) && pairp(tail(f)) && pairp(tail(tail(f)))) ? nth(2n, f) : null);
      const p2 = ((pairp(ps) && pairp(tail(ps))) ? head(tail(ps)) : null);
      if ((symbolp(p2) && (!(p2 === null)))) {
        const tok = stringDowncase(al_str(p2));
        return (
          (!(al_truthy(xalXifStrInList(tok, tparams))))
            ? xalXifHasSibIdx(xalXifTrigIdxs(tok, tmap), self)
            : null
        );
      } else {
        return null;
      }
    }
  }
}

/** Test whether one `__xa_struct_meta` or `__xa_data_meta` string references any sibling meta trigger in `tmap`. */
export function xalXifSdMetaNeedsP(m: string, sigs: XalVeclist, self: bigint, tmap: ReadonlyMap<string, XalIntlist>): boolean {
  if (al_truthy(stringEqAt(m, 0n, "(__xa_struct_meta"))) {
    const r = tryParseLisp(m);
    if ((!(al_eq(al_at(r, 0n), sym("ok"))))) {
      return true;
    } else {
      const fs = al_at(r, 1n);
      const f = (pairp(fs) ? head(fs) : null);
      const nstr = ((pairp(f) && pairp(tail(f)) && stringp(nth(1n, f))) ? nth(1n, f) : "");
      const nf = ((pairp(f) && pairp(tail(tail(f))) && numberp(nth(2n, f))) ? nth(2n, f) : 0n);
      const ftypes = ((pairp(f) && pairp(tail(tail(tail(f))))) ? nth(3n, f) : null);
      const rawftypes = ((pairp(f) && pairp(tail(tail(tail(tail(tail(f))))))) ? nth(5n, f) : null);
      const tparams = ((pairp(f) && pairp(tail(tail(tail(tail(tail(tail(f)))))))) ? nth(6n, f) : null);
      if (al_truthy(xalXifSymsHitSib(xalXifSymsLoop([rawftypes], null), tparams, self, tmap))) {
        return true;
      } else {
        return (
          (nf === 2n)
            ? (
              al_equal(ftypes, [0n, 0n])
                ? (al_equal(rawftypes, [0n, 0n]) ? xalXifOneFieldHitSib(nstr, sigs, tparams, self, tmap) : null)
                : null
            )
            : null
        );
      }
    }
  } else if (al_truthy(stringEqAt(m, 0n, "(__xa_data_meta"))) {
    const r = tryParseLisp(m);
    if ((!(al_eq(al_at(r, 0n), sym("ok"))))) {
      return true;
    } else {
      const fs = al_at(r, 1n);
      const f = (pairp(fs) ? head(fs) : null);
      const tparams = ((pairp(f) && pairp(tail(tail(tail(tail(tail(f))))))) ? nth(5n, f) : null);
      const rawvars = ((pairp(f) && pairp(tail(tail(tail(tail(tail(tail(f)))))))) ? nth(6n, f) : null);
      return xalXifSymsHitSib(xalXifSymsLoop([rawvars], null), tparams, self, tmap);
    }
  } else {
    return null;
  }
}

/** Scan a unit's phase-1 metas to decide whether any own struct/data meta depends on a sibling meta trigger. */
export function xalXifSdNeedsRefineLoop(metas: XalStrlist, sigs: XalVeclist, self: bigint, tmap: ReadonlyMap<string, XalIntlist>): boolean {
  if ((metas === null)) {
    return null;
  } else if (al_truthy(xalXifSdMetaNeedsP(head(metas), sigs, self, tmap))) {
    return true;
  } else {
    return xalXifSdNeedsRefineLoop(tail(metas), sigs, self, tmap);
  }
}

/** Gate interface phase 2: true only when unit `self` defines a struct/data whose field types mention a sibling trigger. */
export function xalXifSdNeedsRefineP(self: bigint, rec: readonly unknown[], ictx: readonly unknown[]): boolean {
  return xalXifSdNeedsRefineLoop(al_at(rec, 1n), al_at(rec, 2n), self, al_at(ictx, 1n));
}

/** Polynomial ADT name hash mod 100000 seeded with 7, mirroring the compiler's xa-data-str-hash over the name bytes. */
export function xalDbaseHash(s: string, i: bigint, n: bigint, acc: bigint): bigint {
  if ((i >= n)) {
    return acc;
  } else {
    return xalDbaseHash(s, al_wrap((i + 1n)), n, al_mod(al_wrap((al_wrap((acc * 31n)) + al_at(s, i))), 100000n));
  }
}

/** First free 64-tag slot base at or after hash slot `h` (wrapping), mirroring xa-data-alloc-base-loop; -1 if exhausted. */
export function xalDbaseAlloc(h: bigint, cnt: bigint, taken: XalIdxset): bigint {
  if ((cnt >= 100000n)) {
    return -1n;
  } else {
    const base = al_wrap((1000n + al_wrap((h * 64n))));
    if (taken.has(base)) {
      return xalDbaseAlloc(al_mod(al_wrap((h + 1n)), 100000n), al_wrap((cnt + 1n)), taken);
    } else {
      return base;
    }
  }
}

/** (name . base) of an XIF1 `__xa_data_meta` or private `__xa_data_base` metadata text, or nil for any other meta. */
export function xalDbaseMetaNb(m: string): unknown {
  if ((!(al_truthy(stringEqAt(m, 0n, "(__xa_data_meta")) ||
    al_truthy(stringEqAt(m, 0n, "(__xa_data_base"))))) {
    return null;
  } else {
    const r = tryParseLisp(m);
    if ((!(al_eq(al_at(r, 0n), sym("ok"))))) {
      return null;
    } else {
      const fs = al_at(r, 1n);
      const f = (pairp(fs) ? head(fs) : null);
      if ((pairp(f) &&
        pairp(tail(f)) &&
        pairp(tail(tail(f))) &&
        stringp(nth(1n, f)) &&
        numberp(nth(2n, f)))) {
        return cons(nth(1n, f), nth(2n, f));
      } else {
        return null;
      }
    }
  }
}

/**
 * Allocate one unit's data metas (declaration order) against the bases already taken; returns
 * (vec taken pin-items-rev mismatch) where mismatch is true when any allocated base differs from the interface's.
 */
export function xalDbaseUnit(metas: XalStrlist, taken: XalIdxset, items: XalStrlist, mismatch: boolean): readonly unknown[] {
  if ((metas === null)) {
    return [taken, items, mismatch];
  } else {
    const nb = xalDbaseMetaNb(head(metas));
    if ((nb === null)) {
      return xalDbaseUnit(tail(metas), taken, items, mismatch);
    } else {
      const nm = stringDowncase(head(nb));
      const cb = xalDbaseAlloc(xalDbaseHash(nm, 0n, al_len(nm), 7n), 0n, taken);
      return xalDbaseUnit(tail(metas), mapPut(taken, cb, true), cons(("(xif-meta (__xa_data_base " + formatSexp(nm) + " " + al_str(cb) + "))"), items), (al_truthy(mismatch) ? mismatch : al_bool((!(al_equal(cb, tail(nb)))))));
    }
  }
}

/**
 * Replay the whole-program tag-base allocation over units 0..n-1 in manifest order; a unit whose isolated interface
 * bases differ gets pins for ALL its data types.
 */
export function xalDbasePinsLoop(i: bigint, n: bigint, imap: XalIdxvecmap, taken: XalIdxset, pins: XalIdxstrmap): XalIdxstrmap {
  if ((i >= n)) {
    return pins;
  } else {
    const rec = (imap.get(i) ?? null);
    const r = xalDbaseUnit(((rec === null) ? null : al_at(rec, 1n)), taken, null, null);
    return xalDbasePinsLoop(al_wrap((i + 1n)), n, imap, al_at(r, 0n), (al_truthy(al_at(r, 2n)) ? mapPut(pins, i, stringJoin(reverse(al_at(r, 1n)), " ")) : pins));
  }
}

/**
 * Unit index -> space-joined `(xif-meta (__xa_data_base ...))` pin items for every unit whose phase-1 interface bases
 * are not the whole-program ones (empty map in the common no-collision case).
 */
export function xalDbasePins(imap: XalIdxvecmap, n: bigint): XalIdxstrmap {
  return xalDbasePinsLoop(0n, n, imap, new Map(), new Map());
}

/** Splice pin items into a "(item ...)\n" interface item list (creating the list when it is empty). */
export function xalXifItemsWithPins(txt: string, pin: string): string {
  if ((al_len(pin) === 0n)) {
    return txt;
  } else if ((al_len(txt) === 0n)) {
    return ("(" + pin + ")\n");
  } else {
    return (al_sub(txt, 0n, al_wrap((al_len(txt) - 2n))) + " " + pin + ")\n");
  }
}

/** Interface context extended with the unit index -> pin items map (slot 5) for object compiles. */
export function xalXifWithPins(ictx: readonly unknown[], pins: XalIdxstrmap): readonly unknown[] {
  return [
    al_at(ictx, 0n),
    al_at(ictx, 1n),
    al_at(ictx, 2n),
    al_at(ictx, 3n),
    al_at(ictx, 4n),
    pins,
    al_vec_get_or(ictx, 6n, null)
  ];
}

/** Pin items of unit `idx` from an interface context ("" when the context carries none). */
export function xalXifPinFor(ictx: readonly unknown[], idx: bigint): string {
  const pm = al_vec_get_or(ictx, 5n, null);
  if ((pm === null)) {
    return "";
  } else {
    return al_map_get_or(pm, idx, "");
  }
}

/**
 * Plan one interface re-derivation round. Mode 'pin re-derives every pinned unit from its pins alone (its isolated
 * phase-1 interface with whole-program ADT tag bases, never sibling metas); mode 'rest re-derives every unit whose
 * struct/data metas reference a sibling trigger or that imports sibling modules and publishes an interface, skipping
 * units whose effective item string is unchanged from `prev-items`. Returns (values jobs plan next-prev-items).
 */
/** @caps (!fs-ro !try) */
export function xalXifRefinePlan(idx: unknown, mode: unknown, pins: unknown, imap: unknown, ictx: unknown, sums: unknown, origPaths: unknown, paths: unknown, hashes: unknown, sizes: unknown, compKey: unknown, cacheDir: unknown, compilerBin: unknown, secret: unknown, srcMap: unknown, prevItems: unknown, jobs: unknown, plan: unknown): unknown {
  if ((paths === null)) {
    return [reverse(jobs), reverse(plan), prevItems];
  } else {
    const rec = (imap.get(idx) ?? null);
    const sum_2 = head(sums);
    const pin = al_map_get_or(pins, idx, "");
    const hasIface = (
      al_truthy(rec)
        ? (al_bool((!(al_at(rec, 1n) === null))) || al_bool((!(al_at(rec, 2n) === null))))
        : null
    );
    const needsSib = (
      (!(al_eq(mode, sym("pin"))))
        ? (
          al_truthy(rec)
            ? al_or(
              xalXifSdNeedsRefineP(idx, rec, ictx),
              () => al_or(
                xalT21aNeedsRefineP(idx, rec, ictx),
                () => al_or(
                  (al_truthy(hasIface) ? al_bool((al_len(al_at(sum_2, 6n)) > 0n)) : null),
                  () => xalXifTgenRetryP(al_at(rec, 1n))
                )
              )
            )
            : null
        )
        : null
    );
    const sib = (
      al_truthy(needsSib)
        ? xalXifMetaTextRefine(idx, al_at(sum_2, 5n), al_at(sum_2, 10n), al_at(sum_2, 6n), ictx)
        : ""
    );
    const items = (al_eq(mode, sym("pin")) ? xalXifItemsWithPins("", pin) : ((al_len(sib) === 0n) ? "" : xalXifItemsWithPins(sib, pin)));
    const unchanged = (
      al_bool((!(al_eq(mode, sym("pin"))))) &&
      (al_bool((al_len(items) > 0n)) && al_equal(al_map_get_or(prevItems, idx, ""), items))
    );
    if (((al_len(items) === 0n) || al_truthy(unchanged))) {
      return xalXifRefinePlan(al_wrap((idx + 1n)), mode, pins, imap, ictx, tail(sums), tail(origPaths), tail(paths), tail(hashes), tail(sizes), compKey, cacheDir, compilerBin, secret, srcMap, prevItems, jobs, plan);
    } else {
      const p = head(paths);
      const h16 = head(hashes);
      const cachedSrc = (al_truthy(srcMap) ? (srcMap.get(idx) ?? null) : null);
      const src = (al_truthy(cachedSrc) ? cachedSrc : xalReadMatchingSource(p, h16));
      const nprev = (al_eq(mode, sym("pin")) ? prevItems : mapPut(prevItems, idx, items));
      const [hkey, _may] = xalIfaceHeaderKey(src, h16);
      const xp = xalXifPath(cacheDir, compKey, xalHash16Multi(["xifr3", hkey, items]));
      const txt = xalReadAuthentic(secret, xp);
      if (al_truthy(txt)) {
        return xalXifRefinePlan(al_wrap((idx + 1n)), mode, pins, imap, ictx, tail(sums), tail(origPaths), tail(paths), tail(hashes), tail(sizes), compKey, cacheDir, compilerBin, secret, srcMap, nprev, jobs, cons(cons(idx, cons(sym("hit"), txt)), plan));
      } else {
        return xalXifRefinePlan(al_wrap((idx + 1n)), mode, pins, imap, ictx, tail(sums), tail(origPaths), tail(paths), tail(hashes), tail(sizes), compKey, cacheDir, compilerBin, secret, srcMap, nprev, cons(
          [
            sym("iface"),
            compilerBin,
            p,
            items,
            [cacheDir, idx, h16, head(origPaths)],
            xp,
            head(sizes),
            secret
          ],
          jobs
        ), cons(cons(idx, cons(sym("miss"), xp)), plan));
      }
    }
  }
}

/**
 * Whether a unit's interface carries the Wave-T14 `(__xa_tgen_retry)` marker: its templates could not expand without
 * sibling metas, so its interface is re-derived with them like any other sibling-dependent unit.
 */
export function xalXifTgenRetryP(metas: XalStrlist): boolean {
  if ((metas === null)) {
    return null;
  } else if (al_truthy(stringEqAt(head(metas), 0n, "(__xa_tgen_retry"))) {
    return true;
  } else {
    return xalXifTgenRetryP(tail(metas));
  }
}

/**
 * Parse every planned refined interface (authenticating misses just written) into the index->interface map,
 * tracking whether any unit's parsed interface changed.
 */
/** @caps (!fs-ro !try) */
export function xalXifRefineLoad(plan: unknown, imap: unknown, secret: unknown, changed: unknown): unknown {
  if ((plan === null)) {
    return [imap, null, changed];
  } else {
    const idx = head(head(plan));
    const ent = tail(head(plan));
    const txt = (al_eq(head(ent), sym("hit")) ? tail(ent) : xalReadAuthentic(secret, tail(ent)));
    if ((txt === null)) {
      return [null, ("Cannot read refined module interface: " + tail(ent)), null];
    } else {
      const [rec, perr] = xalXifParse(txt);
      if (al_truthy(perr)) {
        return [null, (perr + ": refined interface"), null];
      } else {
        const old = (imap.get(idx) ?? null);
        return xalXifRefineLoad(tail(plan), mapPut(imap, idx, rec), secret, (al_truthy(changed) ? changed : al_bool((!(al_equal(old, rec))))));
      }
    }
  }
}

/** Run one planned interface re-derivation round (`mode` 'pin or 'rest) and load its interfaces into `imap`. */
/** @caps (!io !fs !exec !actors !try) */
export function xalXifRefineRound(mode: unknown, pins: unknown, imap: unknown, ictx: unknown, sums: unknown, origPaths: unknown, paths: unknown, hashes: unknown, sizes: unknown, compKey: unknown, cacheDir: unknown, compilerBin: unknown, secret: unknown, srcMap: unknown, prevItems: unknown, nw: unknown): unknown {
  const [jobs, plan, nprev] = xalXifRefinePlan(0n, mode, pins, imap, ictx, sums, origPaths, paths, hashes, sizes, compKey, cacheDir, compilerBin, secret, srcMap, prevItems, null, null);
  if ((plan === null)) {
    return [imap, null, null, nprev];
  } else {
    const jerr = xalRunCompileJobs(jobs, nw);
    if (al_truthy(jerr)) {
      return [null, jerr, null, nprev];
    } else {
      const [imap2, lerr, changed] = xalXifRefineLoad(plan, imap, secret, null);
      return [imap2, lerr, changed, nprev];
    }
  }
}

/** Fixed-point sibling-interface refinement loop converging multi-hop cross-unit imports and alias chains; fails closed if max-rounds is reached while still changing. */
/** @caps (!io !fs !exec !actors !try) */
export function xalXifRefineFp(round: unknown, maxRounds: unknown, pins: unknown, imap: unknown, ictx: unknown, sums: unknown, origPaths: unknown, paths: unknown, hashes: unknown, sizes: unknown, compKey: unknown, cacheDir: unknown, compilerBin: unknown, secret: unknown, srcMap: unknown, prevItems: unknown, nw: unknown): unknown {
  if ((round >= maxRounds)) {
    return [null, ("Link error: XIF1 interface refinement did not converge within " + al_str(maxRounds) + " rounds")];
  } else {
    const [imap1, err, changed, nprev] = xalXifRefineRound(sym("rest"), pins, imap, ictx, sums, origPaths, paths, hashes, sizes, compKey, cacheDir, compilerBin, secret, srcMap, prevItems, nw);
    if (al_truthy(err)) {
      return [null, err];
    } else if ((!al_truthy(changed))) {
      return [imap1, null];
    } else {
      return xalXifRefineFp(al_wrap((round + 1n)), maxRounds, pins, imap1, xalXifContext(imap1, xalListLen(paths), new Map()), sums, origPaths, paths, hashes, sizes, compKey, cacheDir, compilerBin, secret, srcMap, nprev, nw);
    }
  }
}

/**
 * Interface phase 2 (N-01/N-02): a unit's isolated interface parses its struct/data fields and sibling imports without
 * sibling `type` aliases, struct names, or module interfaces, while its compile sees them; re-derive such interfaces to
 * a fixed point with exactly the sibling metas the unit's compile receives so dependents get the same raw-f64/raw-i64
 * layout, single-field arity, and qualified imported types. When some unit's isolated ADT tag bases are not the
 * whole-program ones, a pins-only round first gives every unit its whole-program bases, so refinement never collides.
 */
/** @caps (!io !fs !exec !actors !try) */
export function xalXifRefine(imap: unknown, ictx: unknown, sums: unknown, origPaths: unknown, paths: unknown, hashes: unknown, sizes: unknown, compKey: unknown, cacheDir: unknown, compilerBin: unknown, secret: unknown, srcMap: unknown, nw: unknown): unknown {
  const n = xalListLen(paths);
  const maxRounds = ((n < 8n) ? 12n : al_wrap((n + 4n)));
  const pins = xalDbasePins(imap, n);
  if ((al_len(pins) === 0n)) {
    return xalXifRefineFp(0n, maxRounds, pins, imap, ictx, sums, origPaths, paths, hashes, sizes, compKey, cacheDir, compilerBin, secret, srcMap, new Map(), nw);
  } else {
    const [imap1, perr, _ch, _np] = xalXifRefineRound(sym("pin"), pins, imap, ictx, sums, origPaths, paths, hashes, sizes, compKey, cacheDir, compilerBin, secret, srcMap, new Map(), nw);
    if (al_truthy(perr)) {
      return [null, perr];
    } else {
      return xalXifRefineFp(0n, maxRounds, pins, imap1, xalXifContext(imap1, n, new Map()), sums, origPaths, paths, hashes, sizes, compKey, cacheDir, compilerBin, secret, srcMap, new Map(), nw);
    }
  }
}

/**
 * A struct/data type name may be defined by exactly one module: two modules
 * defining the same name with different layouts would silently share the type
 * tag and confuse every cross-module accessor. Modules that only USE a type
 * carry no meta for it, so they are unaffected.
 * Unescape the first double-quoted string literal in an XIF1 'M' metadata S-expression.
 */
export function xalXifMetaNameLoop(m: string, i: bigint, n: bigint, start: bigint, acc: XalStrlist): unknown {
  if ((i >= n)) {
    return null;
  } else if ((al_at(m, i) === 34n)) {
    return bytesConcat(reverse(cons(al_sub(m, start, i), acc)));
  } else if ((al_at(m, i) === 92n)) {
    if ((al_wrap((i + 1n)) >= n)) {
      return null;
    } else {
      const c = al_at(m, al_wrap((i + 1n)));
      const rep = ((c === 110n) ? "\n" : ((c === 116n) ? "\t" : ((c === 114n) ? "\r" : ((c === 34n) ? "\"" : ((c === 92n) ? "\\" : al_sub(m, al_wrap((i + 1n)), al_wrap((i + 2n))))))));
      return xalXifMetaNameLoop(m, al_wrap((i + 2n)), n, al_wrap((i + 2n)), cons(rep, cons(al_sub(m, start, i), acc)));
    }
  } else {
    return xalXifMetaNameLoop(m, al_wrap((i + 1n)), n, start, acc);
  }
}

/** Extract the double-quoted struct/data type name from an XIF1 'M' metadata S-expression. */
export function xalXifMetaName(m: string): unknown {
  const q1 = stringFind(m, "\"", 0n);
  if ((q1 >= 0n)) {
    return xalXifMetaNameLoop(m, al_wrap((q1 + 1n)), al_len(m), al_wrap((q1 + 1n)), null);
  } else {
    return null;
  }
}

/**
 * Duplicate-detection kind and display name of one XIF1 'M' metadata record: a module, a struct/data/trait type
 * name, or a (trait, type) impl pair, which two units must never both provide.
 */
export function xalXifMetaDupKey(m: string): unknown {
  if (al_truthy(xalT15MemberP(xalT15MetaHead(m), ["__xa_impl_meta2", "__xa_xif_feat"]))) {
    return null;
  } else if (al_equal(xalT15MetaHead(m), "__xa_newtype_meta")) {
    return xalT21aDupKey(m);
  } else if (al_truthy(xalXuHeadP(xalT15MetaHead(m)))) {
    return xalXuDupKey(m);
  } else {
    return xalXifMetaDupKey1(m);
  }
}

/** Duplicate key of a Wave-T11 record (`xal-xif-meta-dup-key`; a meta2 impl is covered by the overlap pass). */
export function xalXifMetaDupKey1(m: string): unknown {
  if (al_equal(xalT15MetaHead(m), "__xa_impl_meta")) {
    const r = tryParseLisp(m);
    if ((!(al_eq(al_at(r, 0n), sym("ok"))))) {
      return null;
    } else {
      const fs = al_at(r, 1n);
      if ((!pairp(fs))) {
        return null;
      } else {
        const f = head(fs);
        if ((pairp(f) && (xalListLen(f) >= 3n) && stringp(nth(1n, f)) && stringp(nth(2n, f)))) {
          return cons("impl", (nth(1n, f) + " for " + nth(2n, f)));
        } else {
          return null;
        }
      }
    }
  } else {
    const nm = xalXifMetaName(m);
    if ((nm === null)) {
      return null;
    } else if ((al_truthy(stringEqAt(m, 0n, "(__xa_tgen_meta")) ||
      al_truthy(stringEqAt(m, 0n, "(__xa_tgen_none")))) {
      return cons("tgen", nm);
    } else {
      return cons((al_truthy(stringEqAt(m, 0n, "(__xa_mod_meta")) ? "mod" : "typ"), nm);
    }
  }
}

/** Message prefix naming what a cross-unit metadata collision duplicates. */
export function xalXifDupKindMsg(kind: string): string {
  if (al_equal(kind, "mod")) {
    return "Link error: duplicate module ";
  } else if (al_equal(kind, "impl")) {
    return "Link error: duplicate impl of trait ";
  } else if (al_equal(kind, "tgen")) {
    return "Link error: duplicate constrained generic template ";
  } else if (al_equal(kind, "pimpl")) {
    return "Link error: duplicate parameterized impl template transport of trait ";
  } else if (al_equal(kind, "tdef")) {
    return "Link error: duplicate default method template of trait ";
  } else {
    return "Link error: duplicate struct/data type ";
  }
}

/**
 * Check one unit's module, struct/data/trait type, and impl metadata entries against previously seen owners to
 * reject cross-file module, type, or (trait, type) impl collisions.
 */
export function xalXifDupMetas(ms: XalStrlist, idx: bigint, paths: XalStrlist, seen: ReadonlyMap<string, unknown>): [unknown, ReadonlyMap<string, unknown>] {
  if ((ms === null)) {
    return cons(null, seen);
  } else {
    const m = head(ms);
    const kn = xalXifMetaDupKey(m);
    if ((kn === null)) {
      return xalXifDupMetas(tail(ms), idx, paths, seen);
    } else {
      const r = xalT21aDupStep(m, kn, idx, paths, seen);
      if (al_truthy(head(r))) {
        return r;
      } else {
        return xalXifDupMetas(tail(ms), idx, paths, tail(r));
      }
    }
  }
}

/** `((method . trait) ...)` of every method the `__xa_trait_meta` records of one unit declare. */
export function xalXifTraitMethodsOf(ms: XalStrlist, acc: readonly unknown[]): readonly unknown[] {
  if ((ms === null)) {
    return acc;
  } else {
    const m = head(ms);
    const h = xalT15MetaHead(m);
    const r = (al_truthy(xalT15MemberP(h, ["__xa_trait_meta", "__xa_trait_meta2"])) ? tryParseLisp(m) : null);
    const f = (
      ((!(r === null)) && al_eq(al_at(r, 0n), sym("ok")) && pairp(al_at(r, 1n)))
        ? head(al_at(r, 1n))
        : null
    );
    return xalXifTraitMethodsOf(tail(ms), (al_equal(h, "__xa_trait_meta2") ? xalT15Trait2Members(f, acc) : ((pairp(f) && (xalListLen(f) === 5n) && stringp(nth(1n, f))) ? xalT15AssocNames(nth(4n, f), nth(1n, f), acc) : acc)));
  }
}

/**
 * Names of a unit's packed public top-level definitions (an XSG8 summary's u32-length-prefixed name and u32 arity
 * pairs), untyped functions included.
 */
export function xalTopOrdNames(tbin: string, pos: bigint, n: bigint, acc: XalStrlist): XalStrlist {
  if ((pos >= n)) {
    return acc;
  } else {
    const [nm, p1] = xalReadStrAt(tbin, pos);
    return xalTopOrdNames(tbin, al_wrap((p1 + 4n)), n, cons(nm, acc));
  }
}

/** Records unit `idx` as an owner of every name in `names`. */
export function xalXifAddOwners(names: XalStrlist, idx: bigint, owners: ReadonlyMap<string, XalIntlist>): ReadonlyMap<string, XalIntlist> {
  if ((names === null)) {
    return owners;
  } else {
    return xalXifAddOwners(tail(names), idx, mapPut(owners, head(names), cons(idx, al_map_get_or(owners, head(names), null))));
  }
}

/**
 * Names of the XIF1 `S` signatures of one unit: its typed functions and the generated struct / ADT helpers
 * (`make-foo`, `foo-p`, `foo-x`, `foo-with-x`, constructors and accessors).
 */
export function xalXifSigNames(sigs: XalVeclist, acc: XalStrlist): XalStrlist {
  if ((sigs === null)) {
    return acc;
  } else {
    return xalXifSigNames(tail(sigs), cons(al_at(head(sigs), 0n), acc));
  }
}

/**
 * Owner map of every name some unit defines for its siblings: XIF1 `S` signatures and, from the XSG8 summaries,
 * every public top-level definition.
 */
export function xalXifOwnerMap(i: bigint, n: bigint, imap: XalIdxvecmap, sums: XalVeclist, owners: ReadonlyMap<string, XalIntlist>): unknown {
  if ((i >= n)) {
    return owners;
  } else {
    const o1 = xalXifAddOwners(xalXifSigNames(al_at((imap.get(i) ?? null), 2n), null), i, owners);
    const tbin = (pairp(sums) ? al_at(head(sums), 4n) : "");
    const o2 = (
      (al_len(tbin) === 0n)
        ? o1
        : xalXifAddOwners(xalTopOrdNames(tbin, 0n, al_len(tbin), null), i, o1)
    );
    return xalXifOwnerMap(al_wrap((i + 1n)), n, imap, (pairp(sums) ? tail(sums) : null), o2);
  }
}

/** First owner of `nm` other than unit `self`, or -1. */
export function xalXifOtherOwner(ixs: XalIntlist, self: bigint): bigint {
  if ((ixs === null)) {
    return -1n;
  } else if ((!(head(ixs) === self))) {
    return head(ixs);
  } else {
    return xalXifOtherOwner(tail(ixs), self);
  }
}

/**
 * Checks the trait methods of unit `i` against every definition of the other units, every user macro (macros
 * expand across all units through the shared macro prelude and per-unit wave expansion), every unqualified
 * top-level import (`iowners`, which binds a module member in unqualified call position and captures the method),
 * and every binding a module body takes and calls (`sowners`, `xal-scope-owner-map`).
 */
export function xalXifTraitCollideUnit(ms: readonly unknown[], i: bigint, owners: ReadonlyMap<string, XalIntlist>, mowners: ReadonlyMap<string, bigint>, iowners: ReadonlyMap<string, bigint>, sowners: ReadonlyMap<string, unknown>, paths: XalStrlist): unknown {
  if ((ms === null)) {
    return null;
  } else {
    const m = head(head(ms));
    const k = al_map_get_or(mowners, m, -1n);
    const q = al_map_get_or(iowners, m, -1n);
    const s = al_map_get_or(sowners, m, null);
    const j = xalXifOtherOwner(al_map_get_or(owners, m, null), i);
    if ((k >= 0n)) {
      return ("Link error: trait method " + m + " of trait " + tail(head(ms)) + " (in " + nth(i, paths) + ") collides with the definition of macro " + m + " in " + nth(k, paths));
    } else if ((q >= 0n)) {
      return ("Link error: trait method " + m + " of trait " + tail(head(ms)) + " (in " + nth(i, paths) + ") collides with imported name " + m + " in " + nth(q, paths));
    } else if (pairp(s)) {
      return ("Link error: trait method " + m + " of trait " + tail(head(ms)) + " (in " + nth(i, paths) + ") collides with " + tail(s) + " in " + nth(head(s), paths));
    } else if ((j >= 0n)) {
      return ("Link error: trait method " + m + " of trait " + tail(head(ms)) + " (in " + nth(i, paths) + ") collides with the definition of " + m + " in " + nth(j, paths));
    } else {
      return xalXifTraitCollideUnit(tail(ms), i, owners, mowners, iowners, sowners, paths);
    }
  }
}

/**
 * Trait methods resolve by head name in every unit that sees the trait, so a method named like a function another
 * unit defines (a struct or ADT helper, a typed or untyped public function), like a user macro of any wave in any
 * unit (`mowners`), like an unqualified top-level import (`iowners`) or like a module-scope binding a module body
 * calls (`sowners`) would capture calls. Rejects every such pair across the whole manifest, independent of which
 * interfaces each unit pulls.
 */
export function xalXifTraitCollideCheckWith(imap: XalIdxvecmap, sums: XalVeclist, n: bigint, paths: XalStrlist, mowners: ReadonlyMap<string, bigint>, iowners: ReadonlyMap<string, bigint>, sowners: ReadonlyMap<string, unknown>): unknown {
  const owners = xalXifOwnerMap(0n, n, imap, sums, new Map());
  return xalXifTraitCollideLoop(0n, n, imap, owners, mowners, iowners, sowners, paths);
}

/** Wrapper for `xal-xif-trait-collide-check-with` with no unqualified import or module-scope owners. */
export function xalXifTraitCollideCheck(imap: XalIdxvecmap, sums: XalVeclist, n: bigint, paths: XalStrlist, mowners: ReadonlyMap<string, bigint>): unknown {
  return xalXifTraitCollideCheckWith(imap, sums, n, paths, mowners, new Map(), new Map());
}

/** Walks every unit's trait records for `xal-xif-trait-collide-check-with`. */
export function xalXifTraitCollideLoop(i: bigint, n: bigint, imap: XalIdxvecmap, owners: ReadonlyMap<string, XalIntlist>, mowners: ReadonlyMap<string, bigint>, iowners: ReadonlyMap<string, bigint>, sowners: ReadonlyMap<string, unknown>, paths: XalStrlist): unknown {
  if ((i >= n)) {
    return null;
  } else {
    const e = xalXifTraitCollideUnit(xalXifTraitMethodsOf(al_at((imap.get(i) ?? null), 1n), null), i, owners, mowners, iowners, sowners, paths);
    if (al_truthy(e)) {
      return e;
    } else {
      return xalXifTraitCollideLoop(al_wrap((i + 1n)), n, imap, owners, mowners, iowners, sowners, paths);
    }
  }
}

/** Tests whether any unit's interface declares a trait. */
export function xalXifAnyTraitP(i: bigint, n: bigint, imap: XalIdxvecmap): boolean {
  if ((i >= n)) {
    return null;
  } else if ((!(xalXifTraitMethodsOf(al_at((imap.get(i) ?? null), 1n), null) === null))) {
    return true;
  } else {
    return xalXifAnyTraitP(al_wrap((i + 1n)), n, imap);
  }
}

/** Lowercase names of the top-level `defmacro` forms of parsed source forms. */
export function xalMacroNamesLoop(forms: readonly unknown[], acc: XalStrlist): XalStrlist {
  if ((!pairp(forms))) {
    return acc;
  } else if ((pairp(head(forms)) &&
    symbolp(head(head(forms))) &&
    (!(head(head(forms)) === null)) &&
    al_equal(stringDowncase(al_str(head(head(forms)))), "defmacro") &&
    pairp(tail(head(forms))) &&
    symbolp(head(tail(head(forms)))) &&
    (!(head(tail(head(forms))) === null)))) {
    return xalMacroNamesLoop(tail(forms), cons(stringDowncase(al_str(head(tail(head(forms))))), acc));
  } else {
    return xalMacroNamesLoop(tail(forms), acc);
  }
}

/**
 * Top-level `defmacro` names of one unit source (nil when it mentions none or does not parse: its compile reports
 * that), after any `#!` line; uses `xal-may-have-defmacro-p` so uppercase and `|...|`-escaped spellings are caught.
 */
export function xalSrcMacroNames(src: string): XalStrlist {
  if ((!al_truthy(xalMayHaveDefmacroP(src)))) {
    return null;
  } else {
    const n = al_len(src);
    const r = tryParseLisp(al_sub(src, xalSkipShebang(src, n), n));
    if (al_eq(al_at(r, 0n), sym("ok"))) {
      return xalMacroNamesLoop(al_at(r, 1n), null);
    } else {
      return null;
    }
  }
}

/** Merges all `(name -> unit-idx)` entries from `src` into `dst`. */
export function xalMergeOwnerMap(src: ReadonlyMap<string, bigint>, dst: ReadonlyMap<string, bigint>): ReadonlyMap<string, bigint> {
  if ((al_len(src) === 0n)) {
    return dst;
  } else {
    return xalMergeOwnerKeys(mapKeys(src), src, dst);
  }
}

/**
 * Parses the authenticated leading `;; xao-xme-meta: ((macs...) (imps...))` line of an `.xme` file, returning
 * `(macs . imps)` or `nil` when missing or malformed.
 */
export function xalParseXmeMeta(txt: string): unknown {
  if ((!(al_truthy(stringEqAt(txt, 0n, ";; xao-xme-meta: "))))) {
    return null;
  } else {
    const nl = bytesFindByte(txt, 17n, 10n);
    if ((nl < 0n)) {
      return null;
    } else {
      const r = tryParseLisp(al_sub(txt, 17n, nl));
      if ((al_eq(al_at(r, 0n), sym("ok")) && pairp(al_at(r, 1n)) && (tail(al_at(r, 1n)) === null))) {
        const hdr = head(al_at(r, 1n));
        if ((pairp(hdr) &&
          pairp(tail(hdr)) &&
          (tail(tail(hdr)) === null) &&
          al_truthy(xalXifStrListP(head(hdr))) &&
          al_truthy(xalXifStrListP(head(tail(hdr)))))) {
          return cons(head(hdr), head(tail(hdr)));
        } else {
          return null;
        }
      } else {
        return null;
      }
    }
  }
}

/** Records each `(xao-pre-item <uid> (defmacro <name> ...))` of a parsed macro prelude into `acc`. */
export function xalPreludeMacroOwnersLoop(items: readonly unknown[], nUnits: bigint, acc: ReadonlyMap<string, bigint>): ReadonlyMap<string, bigint> {
  if ((!pairp(items))) {
    return acc;
  } else {
    const it = head(items);
    if ((pairp(it) &&
      symbolp(head(it)) &&
      (!(head(it) === null)) &&
      al_equal(stringDowncase(al_str(head(it))), "xao-pre-item") &&
      pairp(tail(it)) &&
      numberp(head(tail(it))) &&
      (head(tail(it)) >= 0n) &&
      (head(tail(it)) < nUnits) &&
      pairp(tail(tail(it))) &&
      (tail(tail(tail(it))) === null))) {
      const form = nth(2n, it);
      if ((pairp(form) &&
        symbolp(head(form)) &&
        (!(head(form) === null)) &&
        al_equal(stringDowncase(al_str(head(form))), "defmacro") &&
        pairp(tail(form)) &&
        symbolp(nth(1n, form)) &&
        (!(nth(1n, form) === null)))) {
        return xalPreludeMacroOwnersLoop(tail(items), nUnits, mapPut(acc, stringDowncase(al_str(nth(1n, form))), head(tail(it))));
      } else {
        return xalPreludeMacroOwnersLoop(tail(items), nUnits, acc);
      }
    } else {
      return xalPreludeMacroOwnersLoop(tail(items), nUnits, acc);
    }
  }
}

/** Adds every macro from the extracted manifest prelude `pre-txt` (wave-generated macros included) to `acc`. */
export function xalPreludeMacroOwners(preTxt: string, nUnits: bigint, acc: ReadonlyMap<string, bigint>): ReadonlyMap<string, bigint> {
  if ((al_len(preTxt) === 0n)) {
    return acc;
  } else {
    const r = tryParseLisp(preTxt);
    if (al_eq(al_at(r, 0n), sym("ok"))) {
      return xalPreludeMacroOwnersLoop(al_at(r, 1n), nUnits, acc);
    } else {
      return acc;
    }
  }
}

/**
 * Macro owner map of the unit sources: each top-level `defmacro` name to the index of a unit defining it. Read only
 * when some unit declares a trait.
 */
/** @caps (!fs-ro !try) */
export function xalMacroOwnerMap(paths: XalStrlist, i: bigint, acc: ReadonlyMap<string, bigint>): unknown {
  if ((paths === null)) {
    return acc;
  } else {
    const src = xalReadInput(head(paths));
    return xalMacroOwnerMap(tail(paths), al_wrap((i + 1n)), (stringp(src) ? xalPutOwner(xalSrcMacroNames(src), i, acc) : acc));
  }
}

/** Records every `(__xa_mod_meta mname exps ...)` export list from one unit's XIF1 metas into `acc`. */
export function xalXifModExpsOf(ms: XalStrlist, acc: ReadonlyMap<string, XalStrlist>): ReadonlyMap<string, XalStrlist> {
  if ((ms === null)) {
    return acc;
  } else {
    const m = head(ms);
    const r = (al_truthy(stringEqAt(m, 0n, "(__xa_mod_meta")) ? tryParseLisp(m) : null);
    const f = (
      ((!(r === null)) && al_eq(al_at(r, 0n), sym("ok")) && pairp(al_at(r, 1n)))
        ? head(al_at(r, 1n))
        : null
    );
    return xalXifModExpsOf(tail(ms), (
      (pairp(f) &&
        (xalListLen(f) === 6n) &&
        stringp(nth(1n, f)) &&
        al_truthy(xalXifStrListP(nth(2n, f))))
        ? mapPut(acc, stringDowncase(nth(1n, f)), nth(2n, f))
        : acc
    ));
  }
}

/** Collects `module-name -> exported-names` from all units' XIF1 metas in `imap`. */
export function xalImapModExports(i: bigint, n: bigint, imap: XalIdxvecmap, acc: ReadonlyMap<string, XalStrlist>): ReadonlyMap<string, XalStrlist> {
  if ((i >= n)) {
    return acc;
  } else {
    return xalImapModExports(al_wrap((i + 1n)), n, imap, xalXifModExpsOf(al_at((imap.get(i) ?? null), 1n), acc));
  }
}

/** Records every `(mname exps ...)` entry of `(xao-pre-mods (...))` into `acc`. */
export function xalPreModEntries(ents: readonly unknown[], acc: ReadonlyMap<string, XalStrlist>): ReadonlyMap<string, XalStrlist> {
  if ((!pairp(ents))) {
    return acc;
  } else {
    const e = head(ents);
    return xalPreModEntries(tail(ents), (
      (pairp(e) &&
        (xalListLen(e) === 5n) &&
        stringp(nth(0n, e)) &&
        al_truthy(xalXifStrListP(nth(1n, e))))
        ? mapPut(acc, stringDowncase(nth(0n, e)), nth(1n, e))
        : acc
    ));
  }
}

/** Adds module export lists carried in `(xao-pre-mods ...)` of a parsed macro prelude into `acc`. */
export function xalPreludeModExportsLoop(items: readonly unknown[], acc: ReadonlyMap<string, XalStrlist>): ReadonlyMap<string, XalStrlist> {
  if ((!pairp(items))) {
    return acc;
  } else {
    const it = head(items);
    if ((pairp(it) &&
      symbolp(head(it)) &&
      (!(head(it) === null)) &&
      al_equal(stringDowncase(al_str(head(it))), "xao-pre-mods") &&
      pairp(tail(it)) &&
      (tail(tail(it)) === null) &&
      pairp(head(tail(it))))) {
      return xalPreludeModExportsLoop(tail(items), xalPreModEntries(head(tail(it)), acc));
    } else {
      return xalPreludeModExportsLoop(tail(items), acc);
    }
  }
}

/** Collects module export lists from `pre-txt` (covering macro-only modules omitted from `.xme` XIFs). */
export function xalPreludeModExports(preTxt: string, acc: ReadonlyMap<string, XalStrlist>): ReadonlyMap<string, XalStrlist> {
  if ((al_len(preTxt) === 0n)) {
    return acc;
  } else {
    const r = tryParseLisp(preTxt);
    if (al_eq(al_at(r, 0n), sym("ok"))) {
      return xalPreludeModExportsLoop(al_at(r, 1n), acc);
    } else {
      return acc;
    }
  }
}

/** Lowercases symbol elements of an `(import m :only (...))` list onto `acc`. */
export function xalSymNamesLower(xs: readonly unknown[], acc: XalStrlist): XalStrlist {
  if ((!pairp(xs))) {
    return acc;
  } else if ((symbolp(head(xs)) && (!(head(xs) === null)))) {
    return xalSymNamesLower(tail(xs), cons(stringDowncase(al_str(head(xs))), acc));
  } else {
    return xalSymNamesLower(tail(xs), acc);
  }
}

/** Prepends all elements of `xs` onto `acc`. */
export function xalStrPrepend(xs: XalStrlist, acc: XalStrlist): XalStrlist {
  if ((xs === null)) {
    return acc;
  } else {
    return xalStrPrepend(tail(xs), cons(head(xs), acc));
  }
}

/** Scans `(import <mod> ...)` options, returning `(has-as has-only . only-syms)`. */
export function xalImportOpts(opts: readonly unknown[], hasAs: boolean, hasOnly: boolean, onlySyms: readonly unknown[]): unknown {
  if ((!pairp(opts))) {
    return cons(hasAs, cons(hasOnly, onlySyms));
  } else if ((symbolp(head(opts)) && (!(head(opts) === null)) && pairp(tail(opts)))) {
    const k = stringDowncase(al_str(head(opts)));
    if (al_equal(k, ":as")) {
      return xalImportOpts(tail(tail(opts)), true, hasOnly, onlySyms);
    } else if (al_equal(k, ":only")) {
      return xalImportOpts(tail(tail(opts)), hasAs, true, head(tail(opts)));
    } else {
      return xalImportOpts(tail(opts), hasAs, hasOnly, onlySyms);
    }
  } else {
    return xalImportOpts(tail(opts), hasAs, hasOnly, onlySyms);
  }
}

/** `(name . "imported <mod>/<name>")` of each name the unqualified `(import ...)` clauses of a module body bind. */
export function xalModImportNames(body: readonly unknown[], modExps: ReadonlyMap<string, XalStrlist>, acc: readonly unknown[]): readonly unknown[] {
  if ((!pairp(body))) {
    return acc;
  } else {
    const f = head(body);
    return xalModImportNames(tail(body), modExps, (
      (al_equal(xalFormHead(f), "import") &&
        pairp(tail(f)) &&
        symbolp(head(tail(f))) &&
        (!(head(tail(f)) === null)))
        ? (() => {
          const tname = stringDowncase(al_str(head(tail(f))));
          const op = xalImportOpts(tail(tail(f)), null, null, null);
          const names = (al_truthy(head(op)) ? null : (al_truthy(head(tail(op))) ? xalSymNamesLower(tail(tail(op)), null) : al_map_get_or(modExps, tname, null)));
          return xalImportedDescs(names, tname, acc);
        })()
        : acc
    ));
  }
}

/** Pairs each name of `names` with its `imported <mod>/<name>` description. */
export function xalImportedDescs(names: XalStrlist, tname: string, acc: readonly unknown[]): readonly unknown[] {
  if ((names === null)) {
    return acc;
  } else {
    return xalImportedDescs(tail(names), tname, cons(cons(head(names), ("imported " + tname + "/" + head(names))), acc));
  }
}

/** Enforce that every module and struct/data/type name across the manifest is defined by at most one unit. */
export function xalXifDupCheck(i: bigint, n: bigint, imap: XalIdxvecmap, paths: XalStrlist, seen: ReadonlyMap<string, unknown>): unknown {
  if ((i >= n)) {
    return xalXuCoherence(n, imap, paths);
  } else {
    const r = xalXifDupMetas(al_at((imap.get(i) ?? null), 1n), i, paths, seen);
    if (al_truthy(r[0])) {
      return r[0];
    } else {
      return xalXifDupCheck(al_wrap((i + 1n)), n, imap, paths, r[1]);
    }
  }
}

/** Index XIF1 trigger tokens to the list of unit indices that provide matching struct/data metadata. */
export function xalXifIndexTrigs(trigs: XalStrlist, idx: bigint, tmap: ReadonlyMap<string, XalIntlist>): ReadonlyMap<string, XalIntlist> {
  if ((trigs === null)) {
    return tmap;
  } else {
    return xalXifIndexTrigs(tail(trigs), idx, mapPut(tmap, head(trigs), cons(idx, al_map_get_or(tmap, head(trigs), null))));
  }
}

/** Index XIF1 typed/unique function signatures by full name and by module prefix (supporting hierarchical modules a/b/fn). */
export function xalXifIndexSigs(sigs: XalVeclist, idx: bigint, smap: XalVecmap, msmap: ReadonlyMap<string, XalStrlist>): readonly unknown[] {
  if ((sigs === null)) {
    return [smap, msmap];
  } else {
    const sg = head(sigs);
    const nm = al_at(sg, 0n);
    const sl = xalXifLastSlash(nm, 0n, al_len(nm), -1n);
    const nms = (
      (sl > 0n)
        ? mapPut(msmap, al_sub(nm, 0n, sl), cons(nm, al_map_get_or(msmap, al_sub(nm, 0n, sl), null)))
        : msmap
    );
    return xalXifIndexSigs(tail(sigs), idx, mapPut(smap, nm, [idx, al_at(sg, 1n), al_at(sg, 2n)]), nms);
  }
}

/** Build the cross-module trigger, signature, and module-prefix maps across all loaded XIF1 interfaces. */
export function xalXifIndexLoop(i: bigint, n: bigint, imap: XalIdxvecmap, tmap: ReadonlyMap<string, XalIntlist>, smap: XalVecmap, msmap: ReadonlyMap<string, XalStrlist>): readonly unknown[] {
  if ((i >= n)) {
    return [tmap, smap, msmap];
  } else {
    const rec = (imap.get(i) ?? null);
    const tm2 = xalXifIndexTrigs(al_at(rec, 0n), i, tmap);
    const sm = xalXifIndexSigs(al_at(rec, 2n), i, smap, msmap);
    return xalXifIndexLoop(al_wrap((i + 1n)), n, imap, tm2, al_at(sm, 0n), al_at(sm, 1n));
  }
}

/** Interface context vec: 0:imap 1:trig-map 2:sig-map 3:module-prefix sig-name map 4:stdlib-override set 5:pins 6:t21-info */
export function xalXifContext(imap: XalIdxvecmap, n: bigint, ovr: XalStrset): readonly unknown[] {
  const ix = xalXifIndexLoop(0n, n, imap, new Map(), new Map(), new Map());
  return [imap, al_at(ix, 0n), al_at(ix, 1n), al_at(ix, 2n), ovr, null, xalT21aBuildInfo(imap)];
}

/**
 * Lowercased user top-level definition names that shadow a stdlib export (`std` = gmap0 keys), so callers in
 * other units stop treating them as the read-only builtin borrows (`xif-ustd` items, U4).
 */
export function xalStdlibOverrides(sums: XalVeclist, std: XalIntmap, acc: XalStrset): XalStrset {
  if ((sums === null)) {
    return acc;
  } else {
    const tbin = al_at(head(sums), 4n);
    return xalStdlibOverrides(tail(sums), std, xalStdlibOverridesBin(tbin, 0n, al_len(tbin), std, acc));
  }
}

/** Add every name of one packed `top-ord` table (u32-length name + u32 arity) that is also a stdlib export. */
export function xalStdlibOverridesBin(tbin: string, pos: bigint, n: bigint, std: XalIntmap, acc: XalStrset): XalStrset {
  if ((pos >= n)) {
    return acc;
  } else {
    const [nm, p1] = xalReadStrAt(tbin, pos);
    const low = stringDowncase(nm);
    return xalStdlibOverridesBin(tbin, al_wrap((p1 + 4n)), n, std, (std.has(low) ? mapPut(acc, low, true) : acc));
  }
}

/** Arity map of generated/typed names so unqualified siblings resolve as externs */
export function xalXifSeedGmap(names: XalStrlist, smap: XalVecmap, gmap: XalIntmap): XalIntmap {
  if ((names === null)) {
    return gmap;
  } else {
    const nm = head(names);
    return xalXifSeedGmap(tail(names), smap, (gmap.has(nm) ? gmap : mapPut(gmap, nm, al_at((smap.get(nm) ?? null), 1n))));
  }
}

/** Collect the set of signature names defined by the current unit so it never imports its own XIF stubs. */
export function xalXifSelfNames(sigs: XalVeclist, acc: XalStrset): XalStrset {
  if ((sigs === null)) {
    return acc;
  } else {
    return xalXifSelfNames(tail(sigs), mapPut(acc, al_at(head(sigs), 0n), true));
  }
}

/** Record all sibling unit indices (excluding self) triggered by a referenced symbol. */
export function xalXifAddIdxs(idxs: XalIntlist, self: bigint, mods: XalIdxset): XalIdxset {
  if ((idxs === null)) {
    return mods;
  } else {
    return xalXifAddIdxs(tail(idxs), self, ((head(idxs) === self) ? mods : mapPut(mods, head(idxs), true)));
  }
}

/** Record a referenced sibling XIF1 signature name when owned by a different unit, validating its producer's t21 marker. */
export function xalXifAddSig(nm: string, self: bigint, ictx: readonly unknown[], sigs: XalStrset): XalStrset {
  const rec = ((al_at(ictx, 2n)).get(nm) ?? null);
  if ((al_truthy(rec) && (!(al_at(rec, 0n) === self)))) {
    xalT21aChkProducer(al_at(rec, 0n), ictx);
    return mapPut(sigs, nm, true);
  } else {
    return sigs;
  }
}

/** Record all sibling XIF1 signature names exported by an imported module. */
export function xalXifAddSigNames(names: XalStrlist, self: bigint, ictx: readonly unknown[], sigs: XalStrset): XalStrset {
  if ((names === null)) {
    return sigs;
  } else {
    return xalXifAddSigNames(tail(names), self, ictx, xalXifAddSig(head(names), self, ictx, sigs));
  }
}

/** Look up unit indices triggered by `tok` (also matching the base type name when `tok` carries a `!` or `&` prefix). */
export function xalXifTrigIdxs(tok: string, tmap: ReadonlyMap<string, XalIntlist>): XalIntlist {
  const hit = al_map_get_or(tmap, tok, null);
  if (((hit === null) && (al_len(tok) > 1n) && ((al_at(tok, 0n) === 33n) || (al_at(tok, 0n) === 38n)))) {
    return al_map_get_or(tmap, al_sub(tok, 1n, al_len(tok)), null);
  } else {
    return hit;
  }
}

/** Scan a unit's external candidate tokens to find which sibling XIF1 metas and typed signatures it depends on. */
export function xalXifScanCands(cbin: string, pos: bigint, n: bigint, self: bigint, ictx: readonly unknown[], mods: XalIdxset, sigs: XalStrset): readonly unknown[] {
  if ((pos >= n)) {
    return [mods, sigs];
  } else {
    const [tok, np] = xalReadStrAt(cbin, pos);
    return xalXifScanCands(cbin, np, n, self, ictx, xalXifAddIdxs(xalXifTrigIdxs(tok, al_at(ictx, 1n)), self, mods), xalXifAddSig(tok, self, ictx, sigs));
  }
}

/** Scan locally-defined symbol tokens against the XIF1 trigger map only so sibling type/struct/data metas stay visible. */
export function xalXifScanMetaTrigs(pbin: string, pos: bigint, n: bigint, self: bigint, tmap: ReadonlyMap<string, XalIntlist>, mods: XalIdxset): XalIdxset {
  if ((pos >= n)) {
    return mods;
  } else {
    const [tok, np] = xalReadStrAt(pbin, pos);
    return xalXifScanMetaTrigs(pbin, np, n, self, tmap, xalXifAddIdxs(xalXifTrigIdxs(tok, tmap), self, mods));
  }
}

/** Scan a unit's imported module names to include their 'mod:<m>' metadata triggers and exported XIF1 signatures. */
export function xalXifScanImports(ibin: string, pos: bigint, n: bigint, self: bigint, ictx: readonly unknown[], mods: XalIdxset, sigs: XalStrset): readonly unknown[] {
  if ((pos >= n)) {
    return [mods, sigs];
  } else {
    const [m, np] = xalReadStrAt(ibin, pos);
    return xalXifScanImports(ibin, np, n, self, ictx, xalXifAddIdxs(al_map_get_or(al_at(ictx, 1n), ("mod:" + m), null), self, mods), xalXifAddSigNames(al_map_get_or(al_at(ictx, 3n), m, null), self, ictx, sigs));
  }
}

/** Format all referenced sibling units' metadata S-expressions into (xif-meta ...) entries, validating each producer. */
export function xalXifMetaItems(idxs: XalIntlist, ictx: readonly unknown[], acc: XalStrlist): XalStrlist {
  if ((idxs === null)) {
    return acc;
  } else {
    xalT21aChkProducer(head(idxs), ictx);
    return xalXifMetaItems(tail(idxs), ictx, xalXifMetaItemsOne(al_at(((al_at(ictx, 0n)).get(head(idxs)) ?? null), 1n), acc));
  }
}

/**
 * Wrap each public raw metadata S-expression from one sibling unit in an '(xif-meta ...)' form, skipping linker-only private __xa_data_base
 * reservations and the Wave-T14 __xa_tgen_retry marker.
 */
export function xalXifMetaItemsOne(metas: XalStrlist, acc: XalStrlist): XalStrlist {
  if ((metas === null)) {
    return acc;
  } else if ((al_truthy(stringEqAt(head(metas), 0n, "(__xa_data_base")) ||
    al_truthy(stringEqAt(head(metas), 0n, "(__xa_tgen_retry")))) {
    return xalXifMetaItemsOne(tail(metas), acc);
  } else {
    return xalXifMetaItemsOne(tail(metas), cons(("(xif-meta " + head(metas) + ")\n"), acc));
  }
}

/** Format sorted referenced sibling signatures into '(xif-sig "<name>" <arity> <stub>)' entries with escaped string literals. */
export function xalXifSigItems(names: XalStrlist, smap: XalVecmap, acc: XalStrlist): XalStrlist {
  if ((names === null)) {
    return acc;
  } else {
    const r = (smap.get(head(names)) ?? null);
    return xalXifSigItems(tail(names), smap, cons(
      bytesConcat(["(xif-sig ", formatSexp(head(names)), " ", al_str(al_at(r, 1n)), " ", al_at(r, 2n), ")\n"]),
      acc
    ));
  }
}

/** Pair each fixnum unit index with a dummy value so xal-sort-by-car-fx can sort indices. */
export function xalXifPairs(xs: XalIntlist, acc: readonly XalIntpair[]): readonly XalIntpair[] {
  if ((xs === null)) {
    return acc;
  } else {
    return xalXifPairs(tail(xs), cons(cons(head(xs), 0n), acc));
  }
}

/** Extract the sorted fixnum unit indices back out of dummy-paired tuples. */
export function xalXifCars<A, B>(xs: readonly [A, B][], acc: readonly A[]): readonly A[] {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    return xalXifCars(tail(xs), cons(head(xs)[0], acc));
  }
}

/** Sort a list of unit indices ascending for deterministic XIF1 metadata ordering and cache keys. */
export function xalXifSortFx(xs: XalIntlist): XalIntlist {
  return xalXifCars(xalSortByCarFx(xalXifPairs(xs, null)), null);
}

/** Explicit-stack walk collecting the lowercased names of every non-nil symbol in a parsed S-expression. */
export function xalXifSymsLoop(stk: unknown, acc: XalStrlist): XalStrlist {
  if ((stk === null)) {
    return acc;
  } else {
    const x = head(stk);
    if (pairp(x)) {
      return xalXifSymsLoop(cons(head(x), cons(tail(x), tail(stk))), acc);
    } else if ((symbolp(x) && (!(x === null)))) {
      return xalXifSymsLoop(tail(stk), cons(stringDowncase(al_str(x)), acc));
    } else {
      return xalXifSymsLoop(tail(stk), acc);
    }
  }
}

/**
 * The same walk, also taking string atoms as names. A Wave-T9C trait or impl record spells its trait, its
 * target type and its methods as strings, and they are exactly the triggers of every unit that declares or
 * implements that trait, so pulling one of those records must pull all of them: a unit that sees only some
 * of the program's impls would dispatch differently depending on manifest order.
 */
export function xalXifSymsStrLoop(stk: unknown, acc: XalStrlist): XalStrlist {
  if ((stk === null)) {
    return acc;
  } else {
    const x = head(stk);
    if (pairp(x)) {
      return xalXifSymsStrLoop(cons(head(x), cons(tail(x), tail(stk))), acc);
    } else if ((symbolp(x) && (!(x === null)))) {
      return xalXifSymsStrLoop(tail(stk), cons(stringDowncase(al_str(x)), acc));
    } else if ((stringp(x) && (al_len(x) > 0n))) {
      return xalXifSymsStrLoop(tail(stk), cons(stringDowncase(x), acc));
    } else {
      return xalXifSymsStrLoop(tail(stk), acc);
    }
  }
}

/**
 * Trigger tokens of one pulled metadata or stub text: symbols everywhere, and the string-spelled names of a
 * Wave-T9C trait or impl record as well.
 */
export function xalXifMetaTrigSyms(txt: string): XalStrlist {
  const r = tryParseLisp(txt);
  if ((!(al_eq(al_at(r, 0n), sym("ok"))))) {
    return null;
  } else if ((al_truthy(stringEqAt(txt, 0n, "(__xa_trait_meta")) ||
    al_truthy(stringEqAt(txt, 0n, "(__xa_impl_meta")))) {
    return xalXifSymsStrLoop([al_at(r, 1n)], null);
  } else {
    return xalXifSymsLoop([al_at(r, 1n)], null);
  }
}

/**
 * Seed the transitive meta closure with the stub text of every pulled sibling signature and the metas of
 * every sibling unit a direct trigger already pulled.
 */
export function xalXifClosureSeed(snames: XalStrlist, smap: XalVecmap, idxs: XalIntlist, imap: XalIdxvecmap, acc: XalStrlist): XalStrlist {
  if ((!(snames === null))) {
    return xalXifClosureSeed(tail(snames), smap, idxs, imap, cons(al_at((smap.get(head(snames)) ?? null), 2n), acc));
  } else if ((!(idxs === null))) {
    return xalXifClosureSeed(null, smap, tail(idxs), imap, append(al_at((imap.get(head(idxs)) ?? null), 1n), acc));
  } else {
    return acc;
  }
}

/** Pull each not-yet-pulled sibling unit (never self) providing a trigger, queueing its metas; returns (mods . texts). */
export function xalXifClosureIdxs(idxs: XalIntlist, self: bigint, imap: XalIdxvecmap, mods: XalIdxset, texts: XalStrlist): unknown {
  if ((idxs === null)) {
    return cons(mods, texts);
  } else if (((head(idxs) === self) || mods.has(head(idxs)))) {
    return xalXifClosureIdxs(tail(idxs), self, imap, mods, texts);
  } else {
    return xalXifClosureIdxs(tail(idxs), self, imap, mapPut(mods, head(idxs), true), append(al_at((imap.get(head(idxs)) ?? null), 1n), texts));
  }
}

/** Resolve every symbol token against the trigger map, pulling the units that define them; returns (mods . texts). */
export function xalXifClosureAdd(toks: XalStrlist, self: bigint, ictx: readonly unknown[], mods: XalIdxset, texts: XalStrlist): unknown {
  if ((toks === null)) {
    return cons(mods, texts);
  } else {
    const r = xalXifClosureIdxs(xalXifTrigIdxs(head(toks), al_at(ictx, 1n)), self, al_at(ictx, 0n), mods, texts);
    return xalXifClosureAdd(tail(toks), self, ictx, head(r), tail(r));
  }
}

/**
 * Worklist closure: a type alias, struct, or data name mentioned by a pulled stub or meta pulls its defining
 * unit's metas too, so a `!T` alias defined in a third unit still expands in the caller's stubs (U7).
 */
export function xalXifMetaClosure(texts: XalStrlist, self: bigint, ictx: readonly unknown[], mods: XalIdxset): XalIdxset {
  if ((texts === null)) {
    return mods;
  } else {
    const r = xalXifClosureAdd(xalXifMetaTrigSyms(head(texts)), self, ictx, mods, tail(texts));
    return xalXifMetaClosure(tail(r), self, ictx, head(r));
  }
}

/** Collect the caller's external references that some user unit defines over a stdlib export (U4). */
export function xalXifUstdScan(cbin: string, pos: bigint, n: bigint, ovr: XalStrset, acc: XalStrset): XalStrset {
  if ((pos >= n)) {
    return acc;
  } else {
    const [tok, np] = xalReadStrAt(cbin, pos);
    return xalXifUstdScan(cbin, np, n, ovr, (ovr.has(stringDowncase(tok)) ? mapPut(acc, tok, true) : acc));
  }
}

/** Format `(xif-ustd "<name>")` items: the named stdlib function is a sibling unit's user definition. */
export function xalXifUstdItems(names: XalStrlist, acc: XalStrlist): XalStrlist {
  if ((names === null)) {
    return acc;
  } else {
    return xalXifUstdItems(tail(names), cons(bytesConcat(["(xif-ustd ", formatSexp(head(names)), ")\n"]), acc));
  }
}

/** Metadata texts of a set of pulled sibling units, in index order. */
export function xalXifModsMetas(idxs: XalIntlist, imap: XalIdxvecmap, acc: XalStrlist): XalStrlist {
  if ((idxs === null)) {
    return acc;
  } else {
    return xalXifModsMetas(tail(idxs), imap, append(al_at((imap.get(head(idxs)) ?? null), 1n), acc));
  }
}

/** Add the mangled impl-helper names of one `__xa_impl_meta` text that some sibling unit actually defines. */
export function xalXifImplNamesOf(m: string, smap: XalVecmap, acc: XalStrset): XalStrset {
  const r = tryParseLisp(m);
  if ((!(al_eq(al_at(r, 0n), sym("ok"))))) {
    return acc;
  } else {
    const fs = al_at(r, 1n);
    const f = (pairp(fs) ? head(fs) : null);
    if ((pairp(f) && (xalListLen(f) >= 4n))) {
      return xalXifImplNamesLoop(nth(3n, f), smap, acc);
    } else {
      return acc;
    }
  }
}

/** Collect each `("<method>" "<mangled>")` pair's mangled name that the manifest's signature map knows. */
export function xalXifImplNamesLoop(ps: unknown, smap: XalVecmap, acc: XalStrset): XalStrset {
  if ((!pairp(ps))) {
    return acc;
  } else {
    const p = head(ps);
    const nm = ((pairp(p) && pairp(tail(p)) && stringp(nth(1n, p))) ? nth(1n, p) : null);
    return xalXifImplNamesLoop(tail(ps), smap, ((al_truthy(nm) && smap.has(nm)) ? mapPut(acc, nm, true) : acc));
  }
}

/** Fold every `__xa_impl_meta` of the pulled sibling units into the set of mangled impl-helper names. */
export function xalXifImplNames(metas: XalStrlist, smap: XalVecmap, acc: XalStrset): XalStrset {
  if ((metas === null)) {
    return acc;
  } else {
    return xalXifImplNames(tail(metas), smap, (
      al_truthy(stringEqAt(head(metas), 0n, "(__xa_impl_meta"))
        ? xalXifImplNamesOf(head(metas), smap, acc)
        : acc
    ));
  }
}

/** Encode a sorted name list the way a unit's candidate-reference binary does (u32 length, then bytes). */
export function xalXifNamesBin(names: XalStrlist, acc: XalStrlist): string {
  if ((names === null)) {
    return bytesConcat(reverse(acc));
  } else {
    return xalXifNamesBin(tail(names), cons((bytesU32(al_len(head(names))) + head(names)), acc));
  }
}

/**
 * Sibling units whose metas module `self` pulls (direct triggers from external and locally-pruned tokens, imports, and
 * the transitive meta closure), the sorted sibling signature names it references, the mangled Wave-T9C impl-helper
 * names those units publish plus every name a pulled Wave-T14 template mentions or a pulled refinement mark calls
 * (Wave-T18D), and the externs its link lists declare: `(vec mods snames extra-ref-bin link-map)`. A unit that calls a trait method never spells an impl
 * helper, because Pass B rewrites the call to one only after the linker has fixed the unit's externs and stubs, so
 * those names are added here or the direct dispatch would reach an undeclared symbol.
 */
export function xalXifModsFor(self: bigint, cbin: string, pbin: string, ibin: string, ictx: readonly unknown[]): readonly unknown[] {
  const r1 = xalXifScanCands(cbin, 0n, al_len(cbin), self, ictx, new Map(), new Map());
  const m1 = (
    (al_len(pbin) === 0n)
      ? al_at(r1, 0n)
      : xalXifScanMetaTrigs(pbin, 0n, al_len(pbin), self, al_at(ictx, 1n), al_at(r1, 0n))
  );
  const r2 = (
    (al_len(ibin) === 0n)
      ? [m1, al_at(r1, 1n)]
      : xalXifScanImports(ibin, 0n, al_len(ibin), self, ictx, m1, al_at(r1, 1n))
  );
  const snames = xalSortStrList(mapKeys(al_at(r2, 1n)));
  const seed = xalXifClosureSeed(snames, al_at(ictx, 2n), mapKeys(al_at(r2, 0n)), al_at(ictx, 0n), null);
  const tg = xalTgenExtend(
    self,
    ictx,
    xalXifMetaClosure(seed, self, ictx, al_at(r2, 0n)),
    al_at(r2, 1n),
    new Map(),
    0n,
    xalTgenBinNames(pbin, 0n, al_len(pbin), new Map())
  );
  const mods = al_at(tg, 0n);
  const mk = xalXifMarkSigNames(xalXifModsMetas(xalXifSortFx(mapKeys(mods)), al_at(ictx, 0n), null), al_at(ictx, 2n), new Map());
  const snames2 = xalSortStrList(mapKeys(xalXifUnionKeys(mapKeys(mk), al_at(tg, 1n))));
  const impls = xalSortStrList(mapKeys(xalXifImplNames(xalXifModsMetas(xalXifSortFx(mapKeys(mods)), al_at(ictx, 0n), null), al_at(ictx, 2n), new Map())));
  const xnames = xalSortStrList(mapKeys(xalXifUnionKeys(impls, xalXifUnionKeys(mapKeys(mk), al_at(tg, 2n)))));
  return [
    mods,
    ((impls === null) ? snames2 : xalSortStrList(append(impls, snames2))),
    ((xnames === null) ? "" : xalXifNamesBin(xnames, null)),
    xalTgenLinkMap(al_at(tg, 3n), new Map())
  ];
}

/**
 * Adds to `acc` every sibling signature name (a key of `smap`) that the slot-5 refinement predicate of a pulled
 * `__xa_type_meta` calls, so a unit importing a refined alias whose predicate calls a helper of the declaring
 * unit also receives that helper's stub.
 */
export function xalXifMarkSigNames(metas: XalStrlist, smap: XalVecmap, acc: XalStrset): XalStrset {
  if ((metas === null)) {
    return acc;
  } else {
    return xalXifMarkSigNames(tail(metas), smap, (
      al_truthy(stringEqAt(head(metas), 0n, "(__xa_type_meta"))
        ? (() => {
          const r = tryParseLisp(head(metas));
          if ((al_eq(al_at(r, 0n), sym("ok")) &&
            pairp(al_at(r, 1n)) &&
            pairp(head(al_at(r, 1n))) &&
            (xalListLen(head(al_at(r, 1n))) === 6n) &&
            pairp(nth(5n, head(al_at(r, 1n)))))) {
            return xalXifMarkSyms([nth(5n, head(al_at(r, 1n)))], smap, acc, 0n);
          } else {
            return acc;
          }
        })()
        : acc
    ));
  }
}

/** Worklist worker of `xal-xif-mark-sig-names` over one mark's nodes (bounded by the mark node budget). */
// local
function xalXifMarkSyms(stk: readonly unknown[], smap: XalVecmap, acc: XalStrset, n: bigint): XalStrset {
  if (((stk === null) || (n > 4096n))) {
    return acc;
  } else if (pairp(head(stk))) {
    return xalXifMarkSyms(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), smap, acc, al_wrap((n + 1n)));
  } else if ((symbolp(head(stk)) && (!(head(stk) === null)) && smap.has(al_str(head(stk))))) {
    return xalXifMarkSyms(tail(stk), smap, mapPut(acc, al_str(head(stk)), true), al_wrap((n + 1n)));
  } else {
    return xalXifMarkSyms(tail(stk), smap, acc, al_wrap((n + 1n)));
  }
}

/** A name set holding a list's names and a set's keys. */
export function xalXifUnionKeys(xs: XalStrlist, set_2: XalStrset): XalStrset {
  if ((xs === null)) {
    return set_2;
  } else {
    return xalXifUnionKeys(tail(xs), mapPut(set_2, head(xs), true));
  }
}

/** Only the `(xif-meta ...)` items module `self`'s compile receives grouped by producer (or "" when none), the input of interface phase 2. */
export function xalXifMetaTextFor(self: bigint, cbin: string, pbin: string, ibin: string, ictx: readonly unknown[]): string {
  return xalT21aMetaTextFor(al_at(xalXifModsFor(self, cbin, pbin, ibin, ictx), 0n), ictx);
}

/**
 * Phase-2 sibling items for module `self`. While some unit's isolated interface still names a sibling newtype without
 * the t21 marker only its own phase-2 re-derivation adds (`xal-t21a-any-pending-p`), those producers' groups are
 * marked as this build's own (`xal-t21a-relax-pending`), so mutually dependent units refine in the same round; the
 * strict producer check still runs on the final interfaces every object compile reads (fail closed).
 */
export function xalXifMetaTextRefine(self: bigint, cbin: string, pbin: string, ibin: string, ictx: readonly unknown[]): string {
  return xalXifMetaTextFor(self, cbin, pbin, ibin, (al_truthy(xalT21aAnyPendingP(ictx)) ? xalT21aRelaxPending(ictx) : ictx));
}

/** Interface item text for module `self` (or "" when it references no sibling interface names) */
export function xalXifTextFor(self: bigint, cbin: string, pbin: string, ibin: string, ictx: readonly unknown[]): string {
  return xalXifTextOf(xalXifModsFor(self, cbin, pbin, ibin, ictx), cbin, ictx);
}

/** Interface item text grouped by producer with `(xif-unit ...)` boundaries, from an already computed `xal-xif-mods-for` result. */
export function xalXifTextOf(ms: readonly unknown[], cbin: string, ictx: readonly unknown[]): string {
  const mods = al_at(ms, 0n);
  const snames = al_at(ms, 1n);
  const ustd = xalXifUstdScan(cbin, 0n, al_len(cbin), al_at(ictx, 4n), new Map());
  if (((xalListLen(mapKeys(mods)) === 0n) && (snames === null) && (xalListLen(mapKeys(ustd)) === 0n))) {
    return "";
  } else {
    return xalT21aTextOf(mods, snames, ustd, ictx);
  }
}

/** Drop extern entries shadowed by a unit's own XIF1-declared generated or typed definitions. */
export function xalXifDropSelf<V>(exts: readonly [string, V][], selfNames: XalStrset, acc: readonly [string, V][]): readonly [string, V][] {
  if ((exts === null)) {
    return reverse(acc);
  } else {
    return xalXifDropSelf(tail(exts), selfNames, (selfNames.has(head(exts)[0]) ? acc : cons(head(exts), acc)));
  }
}

/** Combine per-unit structural declaration hashes into one manifest-wide hash for cache coherence. */
export function xalCollectGlobalDeclsH16(sums: XalVeclist, hasAny: boolean, acc: XalStrlist): string {
  if ((sums === null)) {
    if (al_truthy(hasAny)) {
      return xalHash16Multi(reverse(acc));
    } else {
      return "";
    }
  } else {
    const dbin = al_at(head(sums), 7n);
    return xalCollectGlobalDeclsH16(tail(sums), (al_truthy(hasAny) ? hasAny : al_bool((al_len(dbin) > 0n))), cons(dbin, acc));
  }
}

