// [Alien pure view (js) | 68 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s) => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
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
function al_mod(a, b) { // integer floored modulo: result has the sign of b
  if (typeof a !== "bigint" || typeof b !== "bigint") throw new TypeError("mod expects integer operands");
  if (b === 0n) throw new Error("division by zero");
  const m = a % b;
  return (m !== 0n && (m < 0n) !== (b < 0n)) ? m + b : m;
}
const al_wrap = (x) => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Returns true if `s` is a Lean 4 keyword or core Init type/constructor name that cannot be a module or def name. */
/** @param {string} s @returns {boolean} */
function xalAsLeanKeywordP(s) {
  return al_or(
    xalLeanKeywordP(s),
    () => (
      al_equal(s, "end") ||
      (
        al_equal(s, "none") ||
        (
          al_equal(s, "some") ||
          (
            al_equal(s, "match") ||
            (
              al_equal(s, "where") ||
              (
                al_equal(s, "with") ||
                (
                  al_equal(s, "let") ||
                  (
                    al_equal(s, "def") ||
                    (
                      al_equal(s, "if") ||
                      (
                        al_equal(s, "then") ||
                        (
                          al_equal(s, "else") ||
                          (
                            al_equal(s, "in") ||
                            (
                              al_equal(s, "by") ||
                              (
                                al_equal(s, "do") ||
                                (
                                  al_equal(s, "fun") ||
                                  (
                                    al_equal(s, "forall") ||
                                    (
                                      al_equal(s, "return") ||
                                      (
                                        al_equal(s, "structure") ||
                                        (
                                          al_equal(s, "inductive") ||
                                          (
                                            al_equal(s, "theorem") ||
                                            (
                                              al_equal(s, "lemma") ||
                                              (
                                                al_equal(s, "axiom") ||
                                                (
                                                  al_equal(s, "namespace") ||
                                                  (
                                                    al_equal(s, "section") ||
                                                    (
                                                      al_equal(s, "open") ||
                                                      (
                                                        al_equal(s, "import") ||
                                                        (
                                                          al_equal(s, "true") ||
                                                          (
                                                            al_equal(s, "false") ||
                                                            (
                                                              al_equal(s, "Nat") ||
                                                              (
                                                                al_equal(s, "BitVec") ||
                                                                (
                                                                  al_equal(s, "UInt8") ||
                                                                  (
                                                                    al_equal(s, "Bool") ||
                                                                    (
                                                                      al_equal(s, "List") ||
                                                                      (
                                                                        al_equal(s, "Option") ||
                                                                        (
                                                                          al_equal(s, "Unit") ||
                                                                          (
                                                                            al_equal(s, "Int") ||
                                                                            (
                                                                              al_equal(s, "String") ||
                                                                              (
                                                                                al_equal(s, "Char") ||
                                                                                (
                                                                                  al_equal(s, "Type") ||
                                                                                  (
                                                                                    al_equal(s, "Prop") ||
                                                                                    (
                                                                                      al_equal(s, "Sort") ||
                                                                                      (al_equal(s, "PUnit") || (al_equal(s, "Empty") || al_equal(s, "Decidable")))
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

/** Returns true if `s` collides with an AlienSModel prelude declaration or reserved runtime parameter. */
/** @param {string} s @returns {boolean} */
function xalAsPreludeSymbolP(s) {
  return (
    al_equal(s, "oracle") ||
    (
      al_equal(s, "io") ||
      (
        al_equal(s, "fuel") ||
        (
          al_equal(s, "Word") ||
          (
            al_equal(s, "Slice") ||
            (
              al_equal(s, "SRes") ||
              (
                al_equal(s, "Flow") ||
                (
                  al_equal(s, "FenceKind") ||
                  (
                    al_equal(s, "IoOp") ||
                    (
                      al_equal(s, "IoReply") ||
                      (
                        al_equal(s, "IoEvent") ||
                        (
                          al_equal(s, "IoEnv") ||
                          (
                            al_equal(s, "defaultFuel") ||
                            (
                              al_equal(s, "widthMask") ||
                              (
                                al_equal(s, "normalizeReply") ||
                                (
                                  al_equal(s, "mkEvent") ||
                                  (
                                    al_equal(s, "sWord") ||
                                    (
                                      al_equal(s, "sShl") ||
                                      (
                                        al_equal(s, "sShr") ||
                                        (
                                          al_equal(s, "sSar") ||
                                          (
                                            al_equal(s, "sUmulh") ||
                                            (
                                              al_equal(s, "sMulh") ||
                                              (
                                                al_equal(s, "byteAt") ||
                                                (
                                                  al_equal(s, "sBswap64") ||
                                                  (
                                                    al_equal(s, "sCtz") ||
                                                    (
                                                      al_equal(s, "sClz") ||
                                                      (
                                                        al_equal(s, "sPopcnt") ||
                                                        (
                                                          al_equal(s, "sPopcntSwar") ||
                                                          (
                                                            al_equal(s, "sFence") ||
                                                            (
                                                              al_equal(s, "sIsaWord") ||
                                                              (
                                                                al_equal(s, "sIsaVoid") ||
                                                                (
                                                                  al_equal(s, "sIsaPair") ||
                                                                  (
                                                                    al_equal(s, "sIsaQuad") ||
                                                                    (al_equal(s, "valFits") || (al_equal(s, "checkBytes") || al_equal(s, "popcnt8Nat")))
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

/** Tail-recursively validates ASCII identifier characters in one Lean segment. */
// local
/** @param {string} s @param {bigint} i @param {bigint} n @returns {boolean} */
function xalAsValidSegCharsP(s, i, n) {
  if ((i >= n)) {
    return true;
  } else {
    const c = al_at(s, i);
    if ((((c >= 65n) && (c <= 90n)) ||
      ((c >= 97n) && (c <= 122n)) ||
      ((c >= 48n) && (c <= 57n)) ||
      (c === 95n))) {
      return xalAsValidSegCharsP(s, al_wrap((i + 1n)), n);
    } else {
      return null;
    }
  }
}

/** Validates a single non-dotted Lean 4 identifier segment, rejecting empty strings and Lean keywords. */
/** @param {string} s @returns {boolean} */
function xalAsValidLeanSegP(s) {
  const n = al_len(s);
  if ((n === 0n)) {
    return null;
  } else {
    const c0 = al_at(s, 0n);
    return (
      (((c0 >= 65n) && (c0 <= 90n)) || ((c0 >= 97n) && (c0 <= 122n)) || (c0 === 95n))
        ? (al_truthy(xalAsValidSegCharsP(s, 1n, n)) ? al_bool((!al_truthy(xalAsLeanKeywordP(s)))) : null)
        : null
    );
  }
}

/** Tail-recursively validates every dot-separated segment of a Lean module or namespace name. */
// local
/** @param {string} s @param {bigint} start @param {bigint} i @param {bigint} n @returns {boolean} */
function xalAsValidModSegsP(s, start, i, n) {
  if ((i >= n)) {
    return xalAsValidLeanSegP(al_sub(s, start, n));
  } else if ((al_at(s, i) === 46n)) {
    return (
      al_truthy(xalAsValidLeanSegP(al_sub(s, start, i)))
        ? xalAsValidModSegsP(s, al_wrap((i + 1n)), al_wrap((i + 1n)), n)
        : null
    );
  } else {
    return xalAsValidModSegsP(s, start, al_wrap((i + 1n)), n);
  }
}

/** Validates a Lean 4 module or namespace identifier (dot-separated non-keyword segments). */
/** @param {string} s @returns {boolean} */
function xalAsValidLeanModP(s) {
  if ((al_len(s) === 0n)) {
    return null;
  } else {
    return xalAsValidModSegsP(s, 0n, 0n, al_len(s));
  }
}

/** Maps an Alien-S leaf or struct name to its readable Lean def identifier (`-` -> `_`), failing on invalid chars or keywords. */
// local
/** @param {string} s @param {bigint} i @param {bigint} n @param {readonly string[]} acc @returns {XalRespair} */
function xalAsDefIdentLoop(s, i, n, acc) {
  if ((i >= n)) {
    return cons(true, bytesConcat(reverse(acc)));
  } else {
    const c = al_at(s, i);
    if ((((c >= 65n) && (c <= 90n)) ||
      ((c >= 97n) && (c <= 122n)) ||
      ((c >= 48n) && (c <= 57n)) ||
      (c === 95n))) {
      return xalAsDefIdentLoop(s, al_wrap((i + 1n)), n, cons(al_sub(s, i, al_wrap((i + 1n))), acc));
    } else if ((c === 45n)) {
      return xalAsDefIdentLoop(s, al_wrap((i + 1n)), n, cons("_", acc));
    } else {
      return cons(null, ("Alien-S: unsupported character in Lean def name " + s));
    }
  }
}

/** Validates and converts a top-level leaf or struct name into a safe, readable Lean 4 definition identifier. */
/** @param {string} raw @returns {XalRespair} */
function xalAsLeanDefIdent(raw) {
  if ((al_len(raw) === 0n)) {
    return cons(null, "Alien-S: empty definition name");
  } else {
    const c0 = al_at(raw, 0n);
    if ((!(((c0 >= 65n) && (c0 <= 90n)) || ((c0 >= 97n) && (c0 <= 122n)) || (c0 === 95n)))) {
      return cons(null, ("Alien-S: Lean def name must start with ASCII letter or underscore: " + raw));
    } else {
      return xalLetOk(
        (id(xalAsDefIdentLoop(raw, 0n, al_len(raw), null)))(),
        (al_truthy(xalAsLeanKeywordP(id)) ? cons(null, ("Alien-S: definition name collides with Lean keyword or core type: " + id)) : (al_truthy(xalAsPreludeSymbolP(id)) ? cons(null, ("Alien-S: definition name collides with AlienSModel prelude symbol: " + id)) : cons(true, id)))
      );
    }
  }
}

/** Returns true when a symbol string starts with prefix `pfx`. */
// local
/** @param {string} s @param {string} pfx @returns {boolean} */
function xalAsPfxP(s, pfx) {
  return xalStrStartsWithP(s, pfx);
}

/** Validates a Typed Alien-S identifier symbol (non-empty, not nil/t, not xa-s-*, valid UTF-8). */
/** @param {unknown} x @returns {XalRespair} */
function xalAsValidName(x) {
  if ((symbolp(x) && (!(x === null)) && (!(al_eq(x, true))))) {
    const s = symbolToString(x);
    if ((al_len(s) === 0n)) {
      return cons(null, "Alien-S: empty identifier");
    } else if ((!(al_truthy(xalUtf8ValidP(s, 0n, al_len(s)))))) {
      return cons(null, ("Alien-S: non-UTF-8 identifier " + s));
    } else if (al_truthy(xalAsPfxP(s, "xa-s-"))) {
      return cons(null, "Alien-S: names beginning with xa-s- are reserved");
    } else {
      return cons(true, s);
    }
  } else {
    return cons(null, "Alien-S: expected an identifier");
  }
}

/** Validates a module-mode leaf name, rejecting reserved runtime and assembler prefixes. */
// local
/** @param {unknown} x @param {boolean} standaloneP @returns {XalRespair} */
function xalAsCheckLeafName(x, standaloneP) {
  return xalLetOk(
    nm(xalAsValidName(x))(),
    (
      ((!al_truthy(standaloneP)) &&
        (al_truthy(xalAsPfxP(nm, "rt_")) ||
          al_truthy(xalAsPfxP(nm, "_")) ||
          al_truthy(xalAsPfxP(nm, "xa_")) ||
          al_truthy(xalAsPfxP(nm, "m4b_")) ||
          al_truthy(xalAsPfxP(nm, "acr_")) ||
          al_truthy(xalAsPfxP(nm, "xfn_")) ||
          al_truthy(xalAsPfxP(nm, "alien_")) ||
          al_equal(nm, "main")))
        ? cons(null, ("Alien-S: reserved leaf name " + nm))
        : cons(true, nm)
    )
  );
}

/** Returns the ASCII-uppercased version of string `s`. */
/** @param {string} s @returns {string} */
function xalAsAsciiUpper(s) {
  return bytesAsciiUpcase(s);
}

/** Looks up an allowlisted AArch64 system register (exact 27-sysreg table), returning `(canon . access)` or nil. */
/** @param {string} name @returns {([string, string] | null)} */
function xalAsSysregInfo(name) {
  const u = xalAsAsciiUpper(name);
  if ((al_equal(u, "CNTVCT_EL0") ||
    al_equal(u, "CNTFRQ_EL0") ||
    al_equal(u, "MPIDR_EL1") ||
    al_equal(u, "ID_AA64ISAR0_EL1") ||
    al_equal(u, "RNDR") ||
    al_equal(u, "RNDRRS") ||
    al_equal(u, "ICC_IAR0_EL1") ||
    al_equal(u, "ICC_HPPIR0_EL1") ||
    al_equal(u, "ICC_RPR_EL1") ||
    al_equal(u, "ICC_IAR1_EL1") ||
    al_equal(u, "ICC_HPPIR1_EL1"))) {
    return cons(u, "ro");
  } else if ((al_equal(u, "ICC_EOIR0_EL1") ||
    al_equal(u, "ICC_DIR_EL1") ||
    al_equal(u, "ICC_SGI1R_EL1") ||
    al_equal(u, "ICC_ASGI1R_EL1") ||
    al_equal(u, "ICC_SGI0R_EL1") ||
    al_equal(u, "ICC_EOIR1_EL1"))) {
    return cons(u, "wo");
  } else if ((al_equal(u, "CNTV_CTL_EL0") ||
    al_equal(u, "CNTV_CVAL_EL0") ||
    al_equal(u, "CNTV_TVAL_EL0") ||
    al_equal(u, "ICC_PMR_EL1") ||
    al_equal(u, "ICC_BPR0_EL1") ||
    al_equal(u, "ICC_BPR1_EL1") ||
    al_equal(u, "ICC_CTLR_EL1") ||
    al_equal(u, "ICC_SRE_EL1") ||
    al_equal(u, "ICC_IGRPEN0_EL1") ||
    al_equal(u, "ICC_IGRPEN1_EL1"))) {
    return cons(u, "rw");
  } else {
    return null;
  }
}

/** Returns `(arch kind nargs ndsts v1-excl-p)` for a Typed Alien-S ISA intrinsic symbol, or nil if not an ISA op. */
/** @param {string} op @returns {(readonly unknown[] | null)} */
function xalAsIsaInfo(op) {
  if ((al_eq(op, sym("x64-in8")) ||
    al_eq(op, sym("x64-in16")) ||
    al_eq(op, sym("x64-in32")) ||
    al_eq(op, sym("x64-rdmsr")))) {
    return ["x86-64", sym("expr"), 1n, 1n, null];
  } else if (al_eq(op, sym("x64-rdtsc"))) {
    return ["x86-64", sym("expr"), 0n, 1n, null];
  } else if ((al_eq(op, sym("x64-out8!")) ||
    al_eq(op, sym("x64-out16!")) ||
    al_eq(op, sym("x64-out32!")) ||
    al_eq(op, sym("x64-wrmsr!")))) {
    return ["x86-64", sym("stmt"), 2n, 0n, null];
  } else if (al_eq(op, sym("x64-hlt"))) {
    return ["x86-64", sym("stmt"), 0n, 0n, true];
  } else if (al_eq(op, sym("x64-cpuid"))) {
    return ["x86-64", sym("mv"), 2n, 4n, null];
  } else if ((al_eq(op, sym("x64-rdrand")) || al_eq(op, sym("x64-rdseed")))) {
    return ["x86-64", sym("mv"), 0n, 2n, null];
  } else if (al_eq(op, sym("a64-mrs"))) {
    return ["aarch64", sym("expr"), 1n, 1n, null];
  } else if (al_eq(op, sym("a64-msr!"))) {
    return ["aarch64", sym("stmt"), 2n, 0n, null];
  } else if ((al_eq(op, sym("a64-rndr")) || al_eq(op, sym("a64-rndrrs")))) {
    return ["aarch64", sym("mv"), 0n, 2n, null];
  } else if ((al_eq(op, sym("a64-hvc0")) || al_eq(op, sym("a64-smc0")))) {
    return ["aarch64", sym("mv"), 4n, 4n, true];
  } else if (al_eq(op, sym("a64-wfi"))) {
    return ["aarch64", sym("stmt"), 0n, 0n, true];
  } else if (al_eq(op, sym("a64-dc-ivac"))) {
    return ["aarch64", sym("stmt"), 1n, 0n, true];
  } else if ((al_eq(op, sym("a64-dc-cvac")) ||
    al_eq(op, sym("a64-dc-civac")) ||
    al_eq(op, sym("a64-ic-ivau")))) {
    return ["aarch64", sym("stmt"), 1n, 0n, null];
  } else if ((al_eq(op, sym("a64-dsb-sy")) ||
    al_eq(op, sym("a64-dsb-ish")) ||
    al_eq(op, sym("a64-dsb-ishst")) ||
    al_eq(op, sym("a64-isb")))) {
    return ["aarch64", sym("stmt"), 0n, 0n, null];
  } else {
    return null;
  }
}

/** Single mode-dependent predicate deciding whether op steps IoEnv and threads oracle/IoEnv into callers. */
/** @param {string} op @param {string} mmioModel @param {(string | null)} isaOracle @returns {boolean} */
function xalAsIoActiveP(op, mmioModel, isaOracle) {
  if ((al_eq(op, sym("mmio-load-u8")) ||
    al_eq(op, sym("mmio-load-u16")) ||
    al_eq(op, sym("mmio-load-u32")) ||
    al_eq(op, sym("mmio-load-u64")) ||
    al_eq(op, sym("mmio-put-u8!")) ||
    al_eq(op, sym("mmio-put-u16!")) ||
    al_eq(op, sym("mmio-put-u32!")) ||
    al_eq(op, sym("mmio-put-u64!")))) {
    return al_equal(mmioModel, "trace");
  } else if ((al_eq(op, sym("fence-acq")) || al_eq(op, sym("fence-rel")) || al_eq(op, sym("fence-seq")))) {
    return (al_equal(mmioModel, "trace") || al_bool((!(isaOracle === null))));
  } else if ((!(xalAsIsaInfo(op) === null))) {
    return al_bool((!(isaOracle === null)));
  } else {
    return null;
  }
}

/** Indexes all top-level def/def- forms in a source file into `(def-map . dup-set)`. */
// local
/** @param {readonly unknown[]} forms @param {ReadonlyMap<string, unknown>} dmap @param {ReadonlyMap<string, boolean>} dups @returns {[ReadonlyMap<string, unknown>, ReadonlyMap<string, boolean>]} */
function xalAsIndexTopDefs(forms, dmap, dups) {
  if ((forms === null)) {
    return cons(dmap, dups);
  } else {
    const f = head(forms);
    if ((pairp(f) &&
      al_truthy(xalProperListP(f)) &&
      (xalProperListLen(f) >= 3n) &&
      (al_eq(head(f), sym("def")) || al_eq(head(f), sym("def-"))) &&
      symbolp(nth(1n, f)))) {
      const nm = symbolToString(nth(1n, f));
      if (dmap.has(nm)) {
        return xalAsIndexTopDefs(tail(forms), dmap, mapPut(dups, nm, true));
      } else {
        return xalAsIndexTopDefs(tail(forms), mapPut(dmap, nm, f), dups);
      }
    } else {
      return xalAsIndexTopDefs(tail(forms), dmap, dups);
    }
  }
}

/** Expands the closed syntactic argument list of `(append (<d1>) (<d2>) ...)` with depth and total-form caps. */
// local
/** @param {readonly unknown[]} args @param {ReadonlyMap<string, unknown>} dmap @param {ReadonlyMap<string, boolean>} dups @param {boolean} standaloneP @param {bigint} depth @param {ReadonlyMap<string, boolean>} vis @param {bigint} rem @param {readonly unknown[]} acc @returns {XalRespair} */
function xalAsExpandQdefAppend(args, dmap, dups, standaloneP, depth, vis, rem, acc) {
  if ((args === null)) {
    return cons(true, cons(reverse(acc), rem));
  } else {
    const a = head(args);
    if ((!(pairp(a) && al_truthy(xalProperListP(a)) && (xalProperListLen(a) === 1n) && symbolp(head(a))))) {
      return cons(null, "quoted-def: append arguments must be 0-arg same-file quoted-def calls (<name>)");
    } else {
      return xalLetOk(
        (sub(xalAsExpandOneQdef(symbolToString(head(a)), dmap, dups, standaloneP, al_wrap((depth + 1n)), vis, rem)))(),
        xalAsExpandQdefAppend(tail(args), dmap, dups, standaloneP, depth, vis, tail(sub), xalRevAppend(reverse(head(sub)), acc))
      );
    }
  }
}

/** Expands one named 0-arg quoted-def enforcing strict depth < 16 and total expanded form budget <= 4096. */
// local
/** @param {string} qname @param {ReadonlyMap<string, unknown>} dmap @param {ReadonlyMap<string, boolean>} dups @param {boolean} standaloneP @param {bigint} depth @param {ReadonlyMap<string, boolean>} vis @param {bigint} rem @returns {XalRespair} */
function xalAsExpandOneQdef(qname, dmap, dups, standaloneP, depth, vis, rem) {
  if ((depth >= 16n)) {
    return cons(null, ("quoted-def: expansion depth reaches limit 16 at " + qname));
  } else if (vis.has(qname)) {
    return cons(null, ("quoted-def: cycle detected involving " + qname));
  } else if (dups.has(qname)) {
    return cons(null, ("quoted-def: duplicate definition in source file: " + qname));
  } else if ((!dmap.has(qname))) {
    return cons(null, ("quoted-def: definition not found: " + qname));
  } else {
    const f = (dmap.get(qname) ?? null);
    if ((!((xalProperListLen(f) === 4n) && (nth(2n, f) === null)))) {
      return cons(null, ("quoted-def: expected 0-arg (def " + qname + " () <body>)"));
    } else {
      const body = nth(3n, f);
      const vis1 = mapPut(vis, qname, true);
      if ((pairp(body) &&
        al_truthy(xalProperListP(body)) &&
        (xalProperListLen(body) === 2n) &&
        al_eq(head(body), sym("quote")) &&
        al_truthy(xalProperListP(nth(1n, body))))) {
        const xs = nth(1n, body);
        const cnt = xalProperListLen(xs);
        if ((cnt > rem)) {
          return cons(null, "quoted-def: total expanded forms exceed 4096 limit");
        } else {
          return cons(true, cons(xs, al_wrap((rem - cnt))));
        }
      } else if ((pairp(body) &&
        al_truthy(xalProperListP(body)) &&
        (xalProperListLen(body) >= 2n) &&
        al_eq(head(body), sym("append")))) {
        return xalAsExpandQdefAppend(tail(body), dmap, dups, standaloneP, depth, vis1, rem, null);
      } else if ((al_truthy(standaloneP) &&
        pairp(body) &&
        al_truthy(xalProperListP(body)) &&
        (xalProperListLen(body) === 2n) &&
        al_eq(head(body), sym("xa-air-rt-s-expand")) &&
        pairp(nth(1n, body)) &&
        al_truthy(xalProperListP(nth(1n, body))) &&
        (xalProperListLen(nth(1n, body)) === 2n) &&
        al_eq(head(nth(1n, body)), sym("quote")) &&
        pairp(nth(1n, nth(1n, body))) &&
        al_truthy(xalProperListP(nth(1n, nth(1n, body)))) &&
        al_eq(head(nth(1n, nth(1n, body))), sym("def")))) {
        if ((rem < 1n)) {
          return cons(null, "quoted-def: total expanded forms exceed 4096 limit");
        } else {
          return cons(true, cons([nth(1n, nth(1n, body))], al_wrap((rem - 1n))));
        }
      } else {
        return cons(null, ("quoted-def: unsupported dynamic or non-closed body in " + qname));
      }
    }
  }
}

/** Extracts Typed Alien-S forms in exact CLI order from named quoted-defs in one parsed file. */
/** @param {readonly unknown[]} forms @param {readonly string[]} qnames @param {boolean} standaloneP @returns {XalRespair} */
function xalAsExtractQuotedDefs(forms, qnames, standaloneP) {
  const idx = xalAsIndexTopDefs(forms, new Map(), new Map());
  const dmap = head(idx);
  const dups = tail(idx);
  return xalAsExtractQdefsLoop(qnames, dmap, dups, standaloneP, 4096n, null);
}

/** Tail-recursively extracts and concatenates each requested quoted-def name in order under a shared 4096-form cap. */
// local
/** @param {readonly string[]} qnames @param {ReadonlyMap<string, unknown>} dmap @param {ReadonlyMap<string, boolean>} dups @param {boolean} standaloneP @param {bigint} rem @param {readonly unknown[]} acc @returns {XalRespair} */
function xalAsExtractQdefsLoop(qnames, dmap, dups, standaloneP, rem, acc) {
  if ((qnames === null)) {
    return cons(true, reverse(acc));
  } else {
    return xalLetOk(
      (res(xalAsExpandOneQdef(head(qnames), dmap, dups, standaloneP, 0n, new Map(), rem)))(),
      xalAsExtractQdefsLoop(tail(qnames), dmap, dups, standaloneP, tail(res), xalRevAppend(reverse(head(res)), acc))
    );
  }
}

/** Returns byte width of a struct-layout field type or an error diagnostic. */
// local
/** @param {unknown} ty @returns {XalRespair} */
function xalAsFieldWidth(ty) {
  if (al_eq(ty, sym("u8"))) {
    return cons(true, 1n);
  } else if (al_eq(ty, sym("u16"))) {
    return cons(true, 2n);
  } else if (al_eq(ty, sym("u32"))) {
    return cons(true, 4n);
  } else if ((al_eq(ty, sym("u64")) || al_eq(ty, sym("i64")))) {
    return cons(true, 8n);
  } else {
    return cons(null, "Alien-S: struct-layout field type must be u8, u16, u32, u64, or i64");
  }
}

/** Rounds non-negative byte offset up to the next multiple of alignment `a`. */
// local
/** @param {bigint} off @param {bigint} a @returns {bigint} */
function xalAsAlignUp(off, a) {
  const r = al_mod(off, a);
  if ((r === 0n)) {
    return off;
  } else {
    return al_wrap((off + al_wrap((a - r))));
  }
}

/** Parses struct-layout fields into `(vec total-size max-align fields-list fields-map)`. */
// local
/** @param {readonly unknown[]} fs @param {boolean} packedP @param {bigint} off @param {bigint} maxa @param {readonly (readonly unknown[])[]} flist @param {ReadonlyMap<string, readonly unknown[]>} fmap @returns {XalRespair} */
function xalAsParseFields(fs, packedP, off, maxa, flist, fmap) {
  if ((fs === null)) {
    const tot = (al_truthy(packedP) ? off : xalAsAlignUp(off, maxa));
    if ((tot > 65536n)) {
      return cons(null, "Alien-S: struct-layout exceeds 65536-byte limit");
    } else {
      return cons(true, [tot, maxa, reverse(flist), fmap]);
    }
  } else {
    const f = head(fs);
    if ((!(pairp(f) && al_truthy(xalProperListP(f)) && (xalProperListLen(f) === 2n)))) {
      return cons(null, "Alien-S: expected (field type) in struct-layout");
    } else {
      return xalLetOk(
        fnm(xalAsValidName(head(f)))(w(xalAsFieldWidth(nth(1n, f)))),
        (
          fmap.has(fnm)
            ? cons(null, ("Alien-S: duplicate struct field " + fnm))
            : (() => {
              const fa = (al_truthy(packedP) ? 1n : w);
              const aoff = xalAsAlignUp(off, fa);
              const nmaxa = ((fa > maxa) ? fa : maxa);
              const frec = [fnm, aoff, w, nth(1n, f)];
              return xalAsParseFields(tail(fs), packedP, al_wrap((aoff + w)), nmaxa, cons(frec, flist), mapPut(fmap, fnm, frec));
            })()
        )
      );
    }
  }
}

/** Parses one `(struct-layout [:packed] Name (field ty) ...)` form. */
// local
/** @param {readonly unknown[]} form @param {ReadonlyMap<string, readonly unknown[]>} smap @returns {XalRespair} */
function xalAsParseStruct(form, smap) {
  const rest = tail(form);
  const packedP = (pairp(rest) && (symbolp(head(rest)) && al_equal(symbolToString(head(rest)), ":packed")));
  const after = (al_truthy(packedP) ? tail(rest) : rest);
  if ((!(pairp(after) && pairp(tail(after))))) {
    return cons(null, "Alien-S: expected (struct-layout [:packed] Name (field ty) ...)");
  } else {
    return xalLetOk(
      snm(xalAsValidName(head(after)))(),
      (
        smap.has(snm)
          ? cons(null, ("Alien-S: duplicate struct-layout " + snm))
          : xalLetOk(
            (desc(xalAsParseFields(tail(after), packedP, 0n, 1n, null, new Map())))(),
            cons(true, [snm, al_at(desc, 0n), al_at(desc, 1n), packedP, al_at(desc, 2n), al_at(desc, 3n)])
          )
      )
    );
  }
}

/** Parses a leaf parameter list, validating types, duplicates, and the module-mode 6-word ABI cap. */
// local
/** @param {readonly unknown[]} ps @param {boolean} standaloneP @param {ReadonlyMap<string, boolean>} seen @param {bigint} nwords @param {readonly (readonly unknown[])[]} acc @returns {XalRespair} */
function xalAsParseParams(ps, standaloneP, seen, nwords, acc) {
  if ((ps === null)) {
    if (((!al_truthy(standaloneP)) && (nwords > 6n))) {
      return cons(null, "Alien-S: leaf exceeds 6 flattened ABI parameter words");
    } else {
      return cons(true, reverse(acc));
    }
  } else {
    const p = head(ps);
    if ((!(pairp(p) && al_truthy(xalProperListP(p)) && (xalProperListLen(p) === 2n)))) {
      return cons(null, "Alien-S: expected (name type) parameter");
    } else {
      return xalLetOk(
        nm(xalAsValidName(head(p)))(),
        (
          seen.has(nm)
            ? cons(null, ("Alien-S: duplicate parameter " + nm))
            : (() => {
              const ty = nth(1n, p);
              if (al_eq(ty, sym("i64"))) {
                return xalAsParseParams(tail(ps), standaloneP, mapPut(seen, nm, true), al_wrap((nwords + 1n)), cons([nm, sym("i64")], acc));
              } else if (al_equal(ty, [sym("slice"), sym("u8")])) {
                return xalAsParseParams(tail(ps), standaloneP, mapPut(seen, nm, true), al_wrap((nwords + 2n)), cons([nm, sym("slice-ro")], acc));
              } else if (al_equal(ty, [sym("slice"), sym("u8"), sym("mut")])) {
                return xalAsParseParams(tail(ps), standaloneP, mapPut(seen, nm, true), al_wrap((nwords + 2n)), cons([nm, sym("slice-mut")], acc));
              } else {
                return cons(null, "Alien-S: expected i64, (slice u8), or (slice u8 mut) parameter");
              }
            })()
        )
      );
    }
  }
}

/** Validates optional `(attrs ...)` clause (only `isr` supported) immediately after `-> i64`. */
// local
/** @param {readonly unknown[]} as @param {boolean} isrP @returns {XalRespair} */
function xalAsCheckAttrs(as, isrP) {
  if ((as === null)) {
    return cons(true, isrP);
  } else if (al_eq(head(as), sym("isr"))) {
    return xalAsCheckAttrs(tail(as), true);
  } else {
    return cons(null, ("Alien-S: unsupported leaf attribute " + formatSexp(head(as))));
  }
}

/** Parses optional `(attrs isr)` and returns `(cons isr-p body-stmts)` requiring at least one statement. */
// local
/** @param {readonly unknown[]} tail_2 @returns {XalRespair} */
function xalAsParseAttrs(tail_2) {
  if ((pairp(tail_2) &&
    pairp(head(tail_2)) &&
    al_truthy(xalProperListP(head(tail_2))) &&
    al_eq(head(head(tail_2)), sym("attrs")))) {
    const body = tail(tail_2);
    if ((body === null)) {
      return cons(null, "Alien-S: missing body statements after (attrs ...)");
    } else {
      return xalLetOk((isrP(xalAsCheckAttrs(tail(head(tail_2)), null)))(), cons(true, cons(isrP, body)));
    }
  } else if ((tail_2 === null)) {
    return cons(null, "Alien-S: missing body statements in leaf");
  } else {
    return cons(true, cons(null, tail_2));
  }
}

/** Registers emitted struct constant names (`<S>_sizeof`, `<S>_off_<f>`) in `lean-seen`, failing closed on collision. */
// local
/** @param {readonly unknown[]} srec @param {ReadonlyMap<string, boolean>} leanSeen @returns {XalRespair} */
function xalAsReserveStructDefs(srec, leanSeen) {
  return xalLetOk(
    (sid(xalAsLeanDefIdent(al_at(srec, 0n))))(),
    (() => {
      const sznm = (sid + "_sizeof");
      if (leanSeen.has(sznm)) {
        return cons(null, ("Alien-S: emitted Lean definition collision on " + sznm));
      } else {
        return xalAsReserveFieldDefs(sid, al_at(srec, 4n), mapPut(leanSeen, sznm, true));
      }
    })()
  );
}

/** Registers emitted `<S>_off_<field>` constant names in `lean-seen`, failing closed on collision. */
// local
/** @param {string} sid @param {readonly (readonly unknown[])[]} flist @param {ReadonlyMap<string, boolean>} leanSeen @returns {XalRespair} */
function xalAsReserveFieldDefs(sid, flist, leanSeen) {
  if ((flist === null)) {
    return cons(true, leanSeen);
  } else {
    return xalLetOk(
      (fid(xalAsLeanDefIdent(al_at(head(flist), 0n))))(),
      (() => {
        const onm = (sid + "_off_" + fid);
        if (leanSeen.has(onm)) {
          return cons(null, ("Alien-S: emitted Lean definition collision on " + onm));
        } else {
          return xalAsReserveFieldDefs(sid, tail(flist), mapPut(leanSeen, onm, true));
        }
      })()
    );
  }
}

/** Scans module forms into `(vec structs-list structs-map raw-leaves-list raw-leaves-map)`, checking Lean def collisions. */
// local
/** @param {readonly unknown[]} forms @param {boolean} standaloneP @param {readonly (readonly unknown[])[]} slist @param {ReadonlyMap<string, readonly unknown[]>} smap @param {readonly (readonly unknown[])[]} llist @param {ReadonlyMap<string, readonly unknown[]>} lmap @param {ReadonlyMap<string, boolean>} leanSeen @returns {XalRespair} */
function xalAsScanForms(forms, standaloneP, slist, smap, llist, lmap, leanSeen) {
  if ((forms === null)) {
    return cons(true, [reverse(slist), smap, reverse(llist), lmap]);
  } else {
    const f = head(forms);
    if ((!(pairp(f) && al_truthy(xalProperListP(f)) && pairp(tail(f))))) {
      return cons(null, "Alien-S: expected (struct-layout ...) or (def ...) form");
    } else if (al_eq(head(f), sym("struct-layout"))) {
      if (al_truthy(standaloneP)) {
        return cons(null, "Alien-S: struct-layout is not allowed in --standalone-leaves mode");
      } else {
        return xalLetOk(
          (srec(xalAsParseStruct(f, smap)))(lseen1(xalAsReserveStructDefs(srec, leanSeen))),
          xalAsScanForms(tail(forms), standaloneP, cons(srec, slist), mapPut(smap, al_at(srec, 0n), srec), llist, lmap, lseen1)
        );
      }
    } else if ((al_eq(head(f), sym("def")) &&
      (xalProperListLen(f) >= 6n) &&
      al_truthy(xalProperListP(nth(2n, f))) &&
      al_eq(nth(3n, f), sym("->")) &&
      al_eq(nth(4n, f), sym("i64")))) {
      return xalLetOk(
        (nm(xalAsCheckLeafName(nth(1n, f), standaloneP)))(lid(xalAsLeanDefIdent(nm))),
        (lmap.has(nm) ? cons(null, ("Alien-S: duplicate leaf def " + nm)) : (leanSeen.has(lid) ? cons(null, ("Alien-S: emitted Lean definition collision on " + lid)) : xalLetOk(
          (params(xalAsParseParams(nth(2n, f), standaloneP, new Map(), 0n, null)))(ab(xalAsParseAttrs(tail(tail(tail(tail(tail(f)))))))),
          (() => {
            const lrec = [nm, params, head(ab), tail(ab)];
            return xalAsScanForms(tail(forms), standaloneP, slist, smap, cons(lrec, llist), mapPut(lmap, nm, lrec), mapPut(leanSeen, lid, true));
          })()
        )))
      );
    } else {
      return cons(null, "Alien-S: expected (struct-layout ...) or (def name (params...) -> i64 ...)");
    }
  }
}

/** Pushes let/let* initializer expressions onto a dependency-collection worklist. */
// local
/** @param {unknown} bs @param {readonly unknown[]} stk @returns {readonly unknown[]} */
function xalAsPushLetInits(bs, stk) {
  if ((!pairp(bs))) {
    return stk;
  } else {
    const b = head(bs);
    return xalAsPushLetInits(tail(bs), (
      (pairp(b) && al_truthy(xalProperListP(b)) && (xalProperListLen(b) === 3n))
        ? cons(nth(2n, b), stk)
        : stk
    ));
  }
}

/** Collects `(callees . structs)` referenced by a leaf body worklist for DAG sorting and --roots shaking. */
// local
/** @param {readonly unknown[]} stk @param {ReadonlyMap<string, boolean>} cset @param {readonly string[]} clist @param {ReadonlyMap<string, boolean>} sset @returns {[readonly string[], ReadonlyMap<string, boolean>]} */
function xalAsCollectRefs(stk, cset, clist, sset) {
  if ((stk === null)) {
    return cons(reverse(clist), sset);
  } else {
    const x = head(stk);
    const rest = tail(stk);
    if ((!(pairp(x) && al_truthy(xalProperListP(x))))) {
      return xalAsCollectRefs(rest, cset, clist, sset);
    } else {
      const op = head(x);
      const args = tail(x);
      if (((al_eq(op, sym("let")) || al_eq(op, sym("let*"))) && pairp(args))) {
        return xalAsCollectRefs(xalAsPushLetInits(head(args), xalAppendFast(tail(args), rest)), cset, clist, sset);
      } else if ((al_eq(op, sym("let-mv")) && pairp(args) && pairp(tail(args)))) {
        return xalAsCollectRefs(xalAppendFast(tail(args), rest), cset, clist, sset);
      } else if ((al_eq(op, sym("call-leaf")) && pairp(args) && symbolp(head(args)))) {
        const cnm = symbolToString(head(args));
        const ncset = mapPut(cset, cnm, true);
        const nclist = (cset.has(cnm) ? clist : cons(cnm, clist));
        return xalAsCollectRefs(xalAppendFast(tail(args), rest), ncset, nclist, sset);
      } else if (((al_eq(op, sym("sizeof")) ||
          al_eq(op, sym("offsetof")) ||
          al_eq(op, sym("field-get")) ||
          al_eq(op, sym("field-put!"))) &&
        pairp(args) &&
        symbolp(head(args)))) {
        const snm = symbolToString(head(args));
        return xalAsCollectRefs(xalAppendFast(tail(args), rest), cset, clist, mapPut(sset, snm, true));
      } else {
        return xalAsCollectRefs(xalAppendFast(args, rest), cset, clist, sset);
      }
    }
  }
}

/** Depth-first topological sort of the call-leaf DAG (callees before callers), rejecting cycles and unknown callees. */
// local
/** @param {readonly [string, string][]} stk @param {ReadonlyMap<string, readonly string[]>} edges @param {ReadonlyMap<string, readonly unknown[]>} lmap @param {ReadonlyMap<string, string>} marks @param {readonly string[]} order @returns {XalRespair} */
function xalAsTopoDfs(stk, edges, lmap, marks, order) {
  if ((stk === null)) {
    return cons(true, cons(marks, order));
  } else {
    const top = head(stk);
    const kind = head(top);
    const nm = tail(top);
    const mk = al_map_get_or(marks, nm, null);
    if (al_eq(kind, sym("done"))) {
      return xalAsTopoDfs(tail(stk), edges, lmap, mapPut(marks, nm, sym("black")), cons(nm, order));
    } else if (al_eq(mk, sym("gray"))) {
      return cons(null, ("Alien-S: recursive call-leaf cycle involving " + nm));
    } else if (al_eq(mk, sym("black"))) {
      return xalAsTopoDfs(tail(stk), edges, lmap, marks, order);
    } else if ((!lmap.has(nm))) {
      return cons(null, ("Alien-S: unknown call-leaf callee " + nm));
    } else {
      const cs = al_map_get_or(edges, nm, null);
      return xalAsTopoDfs(xalAsPushVisits(cs, cons(cons(sym("done"), nm), tail(stk))), edges, lmap, mapPut(marks, nm, sym("gray")), order);
    }
  }
}

/** Pushes `(cons 'visit callee)` entries in reverse so left-to-right callee order is preserved. */
// local
/** @param {readonly string[]} cs @param {readonly [string, string][]} stk @returns {readonly [string, string][]} */
function xalAsPushVisits(cs, stk) {
  if ((cs === null)) {
    return stk;
  } else {
    return xalAsPushVisits(tail(cs), cons(cons(sym("visit"), head(cs)), stk));
  }
}

/** Runs topological DFS over all requested root names (or all module leaves), returning callees-first order. */
// local
/** @param {readonly string[]} roots @param {ReadonlyMap<string, readonly string[]>} edges @param {ReadonlyMap<string, readonly unknown[]>} lmap @param {ReadonlyMap<string, string>} marks @param {readonly string[]} order @returns {XalRespair} */
function xalAsTopoOrder(roots, edges, lmap, marks, order) {
  if ((roots === null)) {
    return cons(true, reverse(order));
  } else {
    const r = head(roots);
    if ((!lmap.has(r))) {
      return cons(null, ("Alien-S: unknown --roots leaf " + r));
    } else {
      return xalLetOk(
        (res(xalAsTopoDfs([cons(sym("visit"), r)], edges, lmap, marks, order)))(),
        xalAsTopoOrder(tail(roots), edges, lmap, head(res), tail(res))
      );
    }
  }
}

/** Builds `(edges . struct-refs)` maps for all scanned raw leaves. */
// local
/** @param {readonly (readonly unknown[])[]} llist @param {ReadonlyMap<string, readonly string[]>} edges @param {ReadonlyMap<string, ReadonlyMap<string, boolean>>} srefs @returns {[ReadonlyMap<string, readonly string[]>, ReadonlyMap<string, ReadonlyMap<string, boolean>>]} */
function xalAsBuildDepMaps(llist, edges, srefs) {
  if ((llist === null)) {
    return cons(edges, srefs);
  } else {
    const l = head(llist);
    const nm = al_at(l, 0n);
    const refs = xalAsCollectRefs(al_at(l, 3n), new Map(), null, new Map());
    return xalAsBuildDepMaps(tail(llist), mapPut(edges, nm, head(refs)), mapPut(srefs, nm, tail(refs)));
  }
}

/** Collects the union of struct names referenced by the retained leaf list. */
// local
/** @param {readonly string[]} names @param {ReadonlyMap<string, ReadonlyMap<string, boolean>>} srefs @param {ReadonlyMap<string, boolean>} acc @returns {ReadonlyMap<string, boolean>} */
function xalAsUnionStructRefs(names, srefs, acc) {
  if ((names === null)) {
    return acc;
  } else {
    return xalAsUnionStructRefs(tail(names), srefs, xalAsMergeBoolMap(mapKeys(al_map_get_or(srefs, head(names), new Map())), acc));
  }
}

/** Inserts every key in `ks` into boolean set `acc`. */
// local
/** @param {readonly string[]} ks @param {ReadonlyMap<string, boolean>} acc @returns {ReadonlyMap<string, boolean>} */
function xalAsMergeBoolMap(ks, acc) {
  if ((ks === null)) {
    return acc;
  } else {
    return xalAsMergeBoolMap(tail(ks), mapPut(acc, head(ks), true));
  }
}

/** Filters struct list to only structs present in `keep-set` when `--roots` shaking is active. */
// local
/** @param {readonly (readonly unknown[])[]} slist @param {ReadonlyMap<string, boolean>} keep @param {readonly (readonly unknown[])[]} acc @returns {readonly (readonly unknown[])[]} */
function xalAsFilterStructs(slist, keep, acc) {
  if ((slist === null)) {
    return reverse(acc);
  } else {
    const s = head(slist);
    return xalAsFilterStructs(tail(slist), keep, (keep.has(al_at(s, 0n)) ? cons(s, acc) : acc));
  }
}

/** Records a slice access kind bit (`1` RAM, `2` MMIO) in analysis state `st` (`vec skinds uses-io priv unchk`). */
// local
/** @param {readonly unknown[]} st @param {string} snm @param {bigint} bit @returns {XalRespair} */
function xalAsMarkSlice(st, snm, bit) {
  const sk = al_at(st, 0n);
  const old = al_map_get_or(sk, snm, 0n);
  const nw = (old | bit);
  if ((nw === 3n)) {
    return cons(null, ("Alien-S: slice parameter " + snm + " cannot be used for both RAM and MMIO accesses"));
  } else {
    return cons(true, [mapPut(sk, snm, nw), al_at(st, 1n), al_at(st, 2n), al_at(st, 3n)]);
  }
}

/** Marks `uses-io` and/or `priv` flags on the leaf analysis state vector. */
// local
/** @param {readonly unknown[]} st @param {boolean} ioP @param {boolean} privP @returns {readonly unknown[]} */
function xalAsMarkIo(st, ioP, privP) {
  return [al_at(st, 0n), al_or(al_at(st, 1n), () => ioP), al_or(al_at(st, 2n), () => privP), al_at(st, 3n)];
}

/** Marks `uses-unchecked` on the leaf analysis state vector. */
// local
/** @param {readonly unknown[]} st @returns {readonly unknown[]} */
function xalAsMarkUnchk(st) {
  return [al_at(st, 0n), al_at(st, 1n), al_at(st, 2n), true];
}

/** Looks up a binding in leaf lexical env (`map str sym`: `'i64`, `'slice-ro`, `'slice-mut`). */
// local
/** @param {unknown} x @param {ReadonlyMap<string, string>} env @returns {XalRespair} */
function xalAsEnvGet(x, env) {
  return xalLetOk(
    nm(xalAsValidName(x))(),
    (
      env.has(nm)
        ? cons(true, cons(nm, (env.get(nm) ?? null)))
        : cons(null, ("Alien-S: unbound name " + nm))
    )
  );
}

/** Resolves a slice parameter in `env`, requiring `(slice u8 mut)` when `need-mut` is true. */
// local
/** @param {unknown} x @param {ReadonlyMap<string, string>} env @param {boolean} needMut @returns {XalRespair} */
function xalAsCheckSliceArg(x, env, needMut) {
  return xalLetOk(
    (b(xalAsEnvGet(x, env)))(),
    (() => {
      const nm = head(b);
      const k = tail(b);
      if (al_eq(k, sym("slice-mut"))) {
        return cons(true, nm);
      } else if ((al_eq(k, sym("slice-ro")) && (!al_truthy(needMut)))) {
        return cons(true, nm);
      } else if (al_truthy(needMut)) {
        return cons(null, ("Alien-S: expected (slice u8 mut) parameter, got " + nm));
      } else {
        return cons(null, ("Alien-S: expected (slice u8) parameter, got " + nm));
      }
    })()
  );
}

/** Validates an ISA intrinsic against `--isa-oracle`, architecture match, v1 exclusions, and sysreg rules. */
// local
/** @param {string} op @param {string} wantKind @param {(string | null)} isaOracle @returns {XalRespair} */
function xalAsCheckIsaOp(op, wantKind, isaOracle) {
  const info = xalAsIsaInfo(op);
  if ((info === null)) {
    return cons(null, ("Alien-S: unknown ISA intrinsic " + symbolToString(op)));
  } else if ((!(al_eq(nth(1n, info), wantKind)))) {
    return cons(null, ("Alien-S: wrong context for ISA intrinsic " + symbolToString(op)));
  } else if ((isaOracle === null)) {
    return cons(
      null,
      ("Alien-S: privileged ISA intrinsic " + symbolToString(op) + " requires --isa-oracle <x86-64|aarch64>")
    );
  } else if (al_truthy(nth(4n, info))) {
    return cons(null, ("Alien-S: ISA intrinsic " + symbolToString(op) + " is excluded in v1 --isa-oracle"));
  } else if ((!(al_equal(nth(0n, info), isaOracle)))) {
    return cons(
      null,
      ("Alien-S: ISA intrinsic " + symbolToString(op) + " does not match --isa-oracle " + isaOracle)
    );
  } else {
    return cons(true, info);
  }
}

/** Validates a sysreg symbol operand for `a64-mrs` (`"r"`) or `a64-msr!` (`"w"`). */
// local
/** @param {unknown} symArg @param {string} dir @returns {XalRespair} */
function xalAsCheckSysreg(symArg, dir) {
  if ((!(symbolp(symArg) && (!(symArg === null))))) {
    return cons(null, "Alien-S: a64-mrs/a64-msr! expects a system register symbol");
  } else {
    const nm = symbolToString(symArg);
    const info = xalAsSysregInfo(nm);
    if ((info === null)) {
      return cons(null, ("Alien-S: disallowed or unknown AArch64 sysreg " + nm));
    } else if ((al_equal(dir, "r") && al_equal(tail(info), "wo"))) {
      return cons(null, ("Alien-S: cannot read write-only AArch64 sysreg " + nm));
    } else if ((al_equal(dir, "w") && al_equal(tail(info), "ro"))) {
      return cons(null, ("Alien-S: cannot write read-only AArch64 sysreg " + nm));
    } else {
      return cons(true, head(info));
    }
  }
}

/** Validates a list of `i64` expressions left-to-right, threading analysis state `st`. */
// local
/** @param {readonly unknown[]} xs @param {ReadonlyMap<string, string>} env @param {readonly unknown[]} ctx @param {readonly unknown[]} st @returns {XalRespair} */
function xalAsCheckI64List(xs, env, ctx, st) {
  if ((xs === null)) {
    return cons(true, st);
  } else {
    return xalLetOk(
      (st1(xalAsCheckExpr(head(xs), sym("i64"), env, ctx, st)))(),
      xalAsCheckI64List(tail(xs), env, ctx, st1)
    );
  }
}

/** Validates a list of `bool` expressions left-to-right, threading analysis state `st`. */
// local
/** @param {readonly unknown[]} xs @param {ReadonlyMap<string, string>} env @param {readonly unknown[]} ctx @param {readonly unknown[]} st @returns {XalRespair} */
function xalAsCheckBoolList(xs, env, ctx, st) {
  if ((xs === null)) {
    return cons(true, st);
  } else {
    return xalLetOk(
      (st1(xalAsCheckExpr(head(xs), sym("bool"), env, ctx, st)))(),
      xalAsCheckBoolList(tail(xs), env, ctx, st1)
    );
  }
}

/** Validates `(call-leaf callee arg...)` arguments, aliasing rules, ISR rules, and propagates slice kinds & io. */
// local
/** @param {readonly unknown[]} args @param {readonly (readonly unknown[])[]} cparams @param {ReadonlyMap<string, bigint>} cskinds @param {ReadonlyMap<string, string>} env @param {readonly unknown[]} ctx @param {ReadonlyMap<string, boolean>} seen @param {readonly unknown[]} st @returns {XalRespair} */
function xalAsCheckCallArgs(args, cparams, cskinds, env, ctx, seen, st) {
  if (((args === null) && (cparams === null))) {
    return cons(true, st);
  } else if (((args === null) || (cparams === null))) {
    return cons(null, "Alien-S: call-leaf argument count mismatch");
  } else {
    const a = head(args);
    const cp = head(cparams);
    const pnm = al_at(cp, 0n);
    const pk = al_at(cp, 1n);
    if (al_eq(pk, sym("i64"))) {
      return xalLetOk(
        (st1(xalAsCheckExpr(a, sym("i64"), env, ctx, st)))(),
        xalAsCheckCallArgs(tail(args), tail(cparams), cskinds, env, ctx, seen, st1)
      );
    } else {
      const isMut = al_eq(pk, sym("slice-mut"));
      return xalLetOk(
        (snm(xalAsCheckSliceArg(a, env, isMut)))(),
        (
          (seen.has(snm) && (al_truthy(isMut) || al_truthy((seen.get(snm) ?? null))))
            ? cons(null, ("Alien-S: call-leaf passes same slice twice with mutable access: " + snm))
            : (() => {
              const ckind = al_map_get_or(cskinds, pnm, 0n);
              const seen1 = mapPut(seen, snm, (al_truthy(isMut) ? isMut : al_map_get_or(seen, snm, null)));
              return xalLetOk(
                (st1(xalAsMarkSlice(st, snm, ckind)))(),
                xalAsCheckCallArgs(tail(args), tail(cparams), cskinds, env, ctx, seen1, st1)
              );
            })()
        )
      );
    }
  }
}

/** Validates a `(call-leaf callee arg...)` expression against already-analyzed callees in `ctx`. */
// local
/** @param {readonly unknown[]} x @param {ReadonlyMap<string, string>} env @param {readonly unknown[]} ctx @param {readonly unknown[]} st @returns {XalRespair} */
function xalAsCheckCallLeaf(x, env, ctx, st) {
  const standaloneP = al_at(ctx, 0n);
  const analyzed = al_at(ctx, 4n);
  const callerIsr = al_at(ctx, 5n);
  if (al_truthy(standaloneP)) {
    return cons(null, "Alien-S: call-leaf is not allowed in --standalone-leaves mode");
  } else {
    return xalLetOk(
      (cnm(xalAsValidName(nth(1n, x))))(),
      (
        (!analyzed.has(cnm))
          ? cons(null, ("Alien-S: unknown call-leaf callee " + cnm))
          : (() => {
            const cal = (analyzed.get(cnm) ?? null);
            const cparams = al_at(cal, 1n);
            const cisr = al_at(cal, 2n);
            const cio = al_at(cal, 4n);
            const csk = al_at(cal, 5n);
            if ((al_truthy(callerIsr) && (!al_truthy(cisr)))) {
              return cons(null, ("Alien-S: ISR leaf cannot call non-ISR leaf " + cnm));
            } else {
              return xalLetOk(
                (st1(xalAsCheckCallArgs(tail(tail(x)), cparams, csk, env, ctx, new Map(), st)))(),
                cons(true, xalAsMarkIo(st1, cio, null))
              );
            }
          })()
      )
    );
  }
}

/** Validates a Typed Alien-S slice read, field-get, atomic read/rmw, or MMIO load expression. */
// local
/** @param {readonly unknown[]} x @param {string} op @param {bigint} n @param {ReadonlyMap<string, string>} env @param {readonly unknown[]} ctx @param {readonly unknown[]} st @returns {XalRespair} */
function xalAsCheckMemExpr(x, op, n, env, ctx, st) {
  const smap = al_at(ctx, 1n);
  const mmioModel = al_at(ctx, 2n);
  const isaOracle = al_at(ctx, 3n);
  const modelUnchk = al_at(ctx, 6n);
  if ((al_eq(op, sym("len")) && (n === 2n))) {
    return xalLetOk((_snm(xalAsCheckSliceArg(nth(1n, x), env, null)))(), cons(true, st));
  } else if ((al_eq(op, sym("at-unchecked")) && (n === 3n))) {
    if ((!al_truthy(modelUnchk))) {
      return cons(null, "Alien-S: at-unchecked fails closed without --model-unchecked-as-checked");
    } else {
      return xalLetOk(
        (snm(xalAsCheckSliceArg(nth(1n, x), env, null)))(
          st1(xalAsCheckExpr(nth(2n, x), sym("i64"), env, ctx, st)),
          st2(xalAsMarkSlice(st1, snm, 1n))
        ),
        cons(true, xalAsMarkUnchk(st2))
      );
    }
  } else if (((al_eq(op, sym("at")) ||
      al_eq(op, sym("load-u16")) ||
      al_eq(op, sym("load-u32")) ||
      al_eq(op, sym("load-u64")) ||
      al_eq(op, sym("atomic-load-acq-u64"))) &&
    (n === 3n))) {
    return xalLetOk(
      (snm(xalAsCheckSliceArg(nth(1n, x), env, null)))(st1(xalAsCheckExpr(nth(2n, x), sym("i64"), env, ctx, st))),
      xalAsMarkSlice(st1, snm, 1n)
    );
  } else if ((al_eq(op, sym("atomic-xadd-u64!")) && (n === 4n))) {
    return xalLetOk(
      (snm(xalAsCheckSliceArg(nth(1n, x), env, true)))(st1(xalAsCheckI64List([nth(2n, x), nth(3n, x)], env, ctx, st))),
      xalAsMarkSlice(st1, snm, 1n)
    );
  } else if ((al_eq(op, sym("atomic-cas-u64!")) && (n === 5n))) {
    return xalLetOk(
      (snm(xalAsCheckSliceArg(nth(1n, x), env, true)))(st1(xalAsCheckI64List([nth(2n, x), nth(3n, x), nth(4n, x)], env, ctx, st))),
      xalAsMarkSlice(st1, snm, 1n)
    );
  } else if (((al_eq(op, sym("mmio-load-u8")) ||
      al_eq(op, sym("mmio-load-u16")) ||
      al_eq(op, sym("mmio-load-u32")) ||
      al_eq(op, sym("mmio-load-u64"))) &&
    (n === 3n))) {
    return xalLetOk(
      (snm(xalAsCheckSliceArg(nth(1n, x), env, null)))(
        st1(xalAsCheckExpr(nth(2n, x), sym("i64"), env, ctx, st)),
        st2(xalAsMarkSlice(st1, snm, 2n))
      ),
      cons(true, xalAsMarkIo(st2, xalAsIoActiveP(op, mmioModel, isaOracle), null))
    );
  } else if ((al_eq(op, sym("field-get")) && (n === 5n))) {
    if (al_truthy(al_at(ctx, 0n))) {
      return cons(null, "Alien-S: field-get is not allowed in --standalone-leaves mode");
    } else {
      return xalLetOk(
        (snm(xalAsValidName(nth(1n, x))))(
          fnm(xalAsValidName(nth(2n, x))),
          slnm(xalAsCheckSliceArg(nth(3n, x), env, null))
        ),
        ((!smap.has(snm)) ? cons(null, ("Alien-S: unknown struct-layout " + snm)) : ((!((al_at((smap.get(snm) ?? null), 5n)).has(fnm))) ? cons(null, ("Alien-S: unknown field " + fnm + " in " + snm)) : xalLetOk(
          (st1(xalAsCheckExpr(nth(4n, x), sym("i64"), env, ctx, st)))(),
          xalAsMarkSlice(st1, slnm, 1n)
        )))
      );
    }
  } else {
    return cons(null, ("Alien-S: unsupported memory expression " + symbolToString(op)));
  }
}

/** Validates an expression against expected type `want` (`'i64` or `'bool`) and threads slice/io analysis state. */
// local
/** @param {unknown} x @param {string} want @param {ReadonlyMap<string, string>} env @param {readonly unknown[]} ctx @param {readonly unknown[]} st @returns {XalRespair} */
function xalAsCheckExpr(x, want, env, ctx, st) {
  if (f64p(x)) {
    return cons(null, "Alien-S: f64 literals are not supported");
  } else if (numberp(x)) {
    if ((!(al_eq(want, sym("i64"))))) {
      return cons(null, "Alien-S: expected bool expression, got integer literal");
    } else if (((x < -9223372036854775808n) || (x > 9223372036854775807n))) {
      return cons(null, "Alien-S: i64 literal out of range");
    } else {
      return cons(true, st);
    }
  } else if (symbolp(x)) {
    return xalLetOk(
      (b(xalAsEnvGet(x, env)))(),
      ((!(al_eq(tail(b), sym("i64")))) ? cons(null, "Alien-S: a slice is not a scalar; use len or at") : ((!(al_eq(want, sym("i64")))) ? cons(null, "Alien-S: expected bool expression, got i64") : cons(true, st)))
    );
  } else if ((!(pairp(x) && al_truthy(xalProperListP(x)) && symbolp(head(x))))) {
    return cons(null, "Alien-S: invalid expression form");
  } else {
    return xalAsCheckExprForm(x, head(x), xalProperListLen(x), want, env, ctx, st);
  }
}

/** Dispatches compound expression validation by operator head. */
// local
/** @param {readonly unknown[]} x @param {string} op @param {bigint} n @param {string} want @param {ReadonlyMap<string, string>} env @param {readonly unknown[]} ctx @param {readonly unknown[]} st @returns {XalRespair} */
function xalAsCheckExprForm(x, op, n, want, env, ctx, st) {
  if ((al_eq(op, sym("and")) || al_eq(op, sym("or")))) {
    if (((!(al_eq(want, sym("bool")))) || (n < 2n))) {
      return cons(null, "Alien-S: and/or require bool context and >= 1 operand");
    } else {
      return xalAsCheckBoolList(tail(x), env, ctx, st);
    }
  } else if (al_eq(op, sym("not"))) {
    if (((!(al_eq(want, sym("bool")))) || (!(n === 2n)))) {
      return cons(null, "Alien-S: not requires bool context and 1 operand");
    } else {
      return xalAsCheckExpr(nth(1n, x), sym("bool"), env, ctx, st);
    }
  } else if ((al_eq(op, sym("=")) ||
    al_eq(op, sym("!=")) ||
    al_eq(op, sym("<")) ||
    al_eq(op, sym("<=")) ||
    al_eq(op, sym(">")) ||
    al_eq(op, sym(">=")) ||
    al_eq(op, sym("u<")) ||
    al_eq(op, sym("u<=")) ||
    al_eq(op, sym("u>")) ||
    al_eq(op, sym("u>=")))) {
    if (((!(al_eq(want, sym("bool")))) || (!(n === 3n)))) {
      return cons(null, ("Alien-S: comparison " + symbolToString(op) + " requires bool context and 2 operands"));
    } else {
      return xalAsCheckI64List([nth(1n, x), nth(2n, x)], env, ctx, st);
    }
  } else if ((!(al_eq(want, sym("i64"))))) {
    return cons(null, ("Alien-S: expected bool expression, got i64 form " + symbolToString(op)));
  } else if ((al_eq(op, sym("+")) ||
    al_eq(op, sym("-")) ||
    al_eq(op, sym("*")) ||
    al_eq(op, sym("umulh")) ||
    al_eq(op, sym("mulh")) ||
    al_eq(op, sym("bit-and")) ||
    al_eq(op, sym("bit-or")) ||
    al_eq(op, sym("bit-xor")) ||
    al_eq(op, sym("shl")) ||
    al_eq(op, sym("shr")) ||
    al_eq(op, sym("sar")))) {
    if ((!(n === 3n))) {
      return cons(null, ("Alien-S: binary op " + symbolToString(op) + " requires 2 operands"));
    } else {
      return xalAsCheckI64List([nth(1n, x), nth(2n, x)], env, ctx, st);
    }
  } else if ((al_eq(op, sym("ctz")) ||
    al_eq(op, sym("clz")) ||
    al_eq(op, sym("popcnt")) ||
    al_eq(op, sym("popcnt-swar")) ||
    al_eq(op, sym("bswap64")) ||
    al_eq(op, sym("neg")) ||
    al_eq(op, sym("bit-not")))) {
    if ((!(n === 2n))) {
      return cons(null, ("Alien-S: unary op " + symbolToString(op) + " requires 1 operand"));
    } else if ((al_eq(op, sym("popcnt")) && al_truthy(al_at(ctx, 5n)))) {
      return cons(null, "Alien-S: popcnt is not ISR-safe; use popcnt-swar in (attrs isr) leaves");
    } else {
      return xalAsCheckExpr(nth(1n, x), sym("i64"), env, ctx, st);
    }
  } else if (al_eq(op, sym("if"))) {
    if ((!(n === 4n))) {
      return cons(null, "Alien-S: expression if requires (if cond then else)");
    } else {
      return xalLetOk(
        (st1(xalAsCheckExpr(nth(1n, x), sym("bool"), env, ctx, st)))(st2(xalAsCheckExpr(nth(2n, x), sym("i64"), env, ctx, st1))),
        xalAsCheckExpr(nth(3n, x), sym("i64"), env, ctx, st2)
      );
    }
  } else if ((al_eq(op, sym("sizeof")) && (n === 2n))) {
    if (al_truthy(al_at(ctx, 0n))) {
      return cons(null, "Alien-S: sizeof is not allowed in --standalone-leaves mode");
    } else {
      return xalLetOk(
        (snm(xalAsValidName(nth(1n, x))))(),
        (
          (al_at(ctx, 1n)).has(snm)
            ? cons(true, st)
            : cons(null, ("Alien-S: unknown struct-layout " + snm))
        )
      );
    }
  } else if ((al_eq(op, sym("offsetof")) && (n === 3n))) {
    if (al_truthy(al_at(ctx, 0n))) {
      return cons(null, "Alien-S: offsetof is not allowed in --standalone-leaves mode");
    } else {
      return xalLetOk(
        (snm(xalAsValidName(nth(1n, x))))(fnm(xalAsValidName(nth(2n, x)))),
        ((!((al_at(ctx, 1n)).has(snm))) ? cons(null, ("Alien-S: unknown struct-layout " + snm)) : ((!((al_at(((al_at(ctx, 1n)).get(snm) ?? null), 5n)).has(fnm))) ? cons(null, ("Alien-S: unknown field " + fnm + " in " + snm)) : cons(true, st)))
      );
    }
  } else if ((al_eq(op, sym("call-leaf")) && (n >= 2n))) {
    return xalAsCheckCallLeaf(x, env, ctx, st);
  } else if ((!(xalAsIsaInfo(op) === null))) {
    return xalAsCheckIsaExpr(x, op, n, env, ctx, st);
  } else {
    return xalAsCheckMemExpr(x, op, n, env, ctx, st);
  }
}

/** Validates a single-value ISA intrinsic expression (`a64-mrs`, `x64-in*`, `x64-rdmsr`, `x64-rdtsc`). */
// local
/** @param {readonly unknown[]} x @param {string} op @param {bigint} n @param {ReadonlyMap<string, string>} env @param {readonly unknown[]} ctx @param {readonly unknown[]} st @returns {XalRespair} */
function xalAsCheckIsaExpr(x, op, n, env, ctx, st) {
  return xalLetOk(
    (info(xalAsCheckIsaOp(op, sym("expr"), al_at(ctx, 3n))))(),
    (() => {
      const nargs = nth(2n, info);
      if ((!(al_wrap((n - 1n)) === nargs))) {
        return cons(null, ("Alien-S: wrong operand count for " + symbolToString(op)));
      } else if (al_eq(op, sym("a64-mrs"))) {
        return xalLetOk((_sr(xalAsCheckSysreg(nth(1n, x), "r")))(), cons(true, xalAsMarkIo(st, true, true)));
      } else {
        return xalLetOk(
          (st1(xalAsCheckI64List(tail(x), env, ctx, st)))(),
          cons(true, xalAsMarkIo(st1, true, true))
        );
      }
    })()
  );
}

/** Validates parallel `let` bindings in `outer-env` (rejecting duplicates) and returns `(cons body-env st)`. */
// local
/** @param {readonly unknown[]} bs @param {ReadonlyMap<string, string>} outer @param {ReadonlyMap<string, string>} benv @param {ReadonlyMap<string, boolean>} seen @param {readonly unknown[]} ctx @param {readonly unknown[]} st @returns {XalRespair} */
function xalAsCheckLetBinds(bs, outer, benv, seen, ctx, st) {
  if ((bs === null)) {
    return cons(true, cons(benv, st));
  } else {
    const b = head(bs);
    if ((!(pairp(b) &&
      al_truthy(xalProperListP(b)) &&
      (xalProperListLen(b) === 3n) &&
      al_eq(nth(1n, b), sym("i64"))))) {
      return cons(null, "Alien-S: expected (name i64 initializer)");
    } else {
      return xalLetOk(
        nm(xalAsValidName(head(b)))(),
        (
          seen.has(nm)
            ? cons(null, ("Alien-S: duplicate let binding " + nm))
            : xalLetOk(
              (st1(xalAsCheckExpr(nth(2n, b), sym("i64"), outer, ctx, st)))(),
              xalAsCheckLetBinds(tail(bs), outer, mapPut(benv, nm, sym("i64")), mapPut(seen, nm, true), ctx, st1)
            )
        )
      );
    }
  }
}

/** Validates sequential `let*` bindings and returns `(cons body-env st)`. */
// local
/** @param {readonly unknown[]} bs @param {ReadonlyMap<string, string>} env @param {readonly unknown[]} ctx @param {readonly unknown[]} st @returns {XalRespair} */
function xalAsCheckLetstarBinds(bs, env, ctx, st) {
  if ((bs === null)) {
    return cons(true, cons(env, st));
  } else {
    const b = head(bs);
    if ((!(pairp(b) &&
      al_truthy(xalProperListP(b)) &&
      (xalProperListLen(b) === 3n) &&
      al_eq(nth(1n, b), sym("i64"))))) {
      return cons(null, "Alien-S: expected (name i64 initializer)");
    } else {
      return xalLetOk(
        nm(xalAsValidName(head(b)))(st1(xalAsCheckExpr(nth(2n, b), sym("i64"), env, ctx, st))),
        xalAsCheckLetstarBinds(tail(bs), mapPut(env, nm, sym("i64")), ctx, st1)
      );
    }
  }
}

/** Validates `(let-mv ((nm i64) ...) <mv-isa> body...)` bindings and multi-value ISA form. */
// local
/** @param {readonly unknown[]} bs @param {ReadonlyMap<string, string>} env @param {ReadonlyMap<string, boolean>} seen @returns {XalRespair} */
function xalAsCheckMvBinds(bs, env, seen) {
  if ((bs === null)) {
    return cons(true, env);
  } else {
    const b = head(bs);
    if ((!(pairp(b) &&
      al_truthy(xalProperListP(b)) &&
      (xalProperListLen(b) === 2n) &&
      al_eq(nth(1n, b), sym("i64"))))) {
      return cons(null, "Alien-S: let-mv binding must be (name i64)");
    } else {
      return xalLetOk(
        nm(xalAsValidName(head(b)))(),
        (
          seen.has(nm)
            ? cons(null, ("Alien-S: duplicate let-mv binding " + nm))
            : xalAsCheckMvBinds(tail(bs), mapPut(env, nm, sym("i64")), mapPut(seen, nm, true))
        )
      );
    }
  }
}

/** Validates a void ISA statement (`a64-msr!`, `x64-out*!`, `x64-wrmsr!`, barriers, cache ops). */
// local
/** @param {readonly unknown[]} x @param {string} op @param {bigint} n @param {ReadonlyMap<string, string>} env @param {readonly unknown[]} ctx @param {readonly unknown[]} st @returns {XalRespair} */
function xalAsCheckIsaStmt(x, op, n, env, ctx, st) {
  return xalLetOk(
    (info(xalAsCheckIsaOp(op, sym("stmt"), al_at(ctx, 3n))))(),
    (() => {
      const nargs = nth(2n, info);
      if ((!(al_wrap((n - 1n)) === nargs))) {
        return cons(null, ("Alien-S: wrong operand count for " + symbolToString(op)));
      } else if (al_eq(op, sym("a64-msr!"))) {
        return xalLetOk(
          (_sr(xalAsCheckSysreg(nth(1n, x), "w")))(st1(xalAsCheckExpr(nth(2n, x), sym("i64"), env, ctx, st))),
          cons(true, cons(null, xalAsMarkIo(st1, true, true)))
        );
      } else {
        return xalLetOk(
          (st1(xalAsCheckI64List(tail(x), env, ctx, st)))(),
          cons(true, cons(null, xalAsMarkIo(st1, true, true)))
        );
      }
    })()
  );
}

/** Validates a statement list, returning `(cons always-returns-p st)`. */
// local
/** @param {readonly unknown[]} xs @param {ReadonlyMap<string, string>} env @param {readonly unknown[]} ctx @param {boolean} inLoop @param {boolean} retP @param {readonly unknown[]} st @returns {XalRespair} */
function xalAsCheckStmts(xs, env, ctx, inLoop, retP, st) {
  if ((xs === null)) {
    return cons(true, cons(retP, st));
  } else {
    return xalLetOk(
      (r(xalAsCheckStmt(head(xs), env, ctx, inLoop, st)))(),
      xalAsCheckStmts(tail(xs), env, ctx, inLoop, (al_truthy(retP) ? retP : head(r)), tail(r))
    );
  }
}

/** Validates a memory-write, atomic, or fence statement, returning `(cons nil st)`. */
// local
/** @param {readonly unknown[]} x @param {string} op @param {bigint} n @param {ReadonlyMap<string, string>} env @param {readonly unknown[]} ctx @param {readonly unknown[]} st @returns {XalRespair} */
function xalAsCheckMemStmt(x, op, n, env, ctx, st) {
  const smap = al_at(ctx, 1n);
  const mmioModel = al_at(ctx, 2n);
  const isaOracle = al_at(ctx, 3n);
  if (((al_eq(op, sym("put!")) ||
      al_eq(op, sym("put-u16!")) ||
      al_eq(op, sym("put-u32!")) ||
      al_eq(op, sym("put-u64!")) ||
      al_eq(op, sym("atomic-store-rel-u64!")) ||
      al_eq(op, sym("atomic-xadd-u64!"))) &&
    (n === 4n))) {
    return xalLetOk(
      (snm(xalAsCheckSliceArg(nth(1n, x), env, true)))(
        st1(xalAsCheckI64List([nth(2n, x), nth(3n, x)], env, ctx, st)),
        st2(xalAsMarkSlice(st1, snm, 1n))
      ),
      cons(true, cons(null, st2))
    );
  } else if ((al_eq(op, sym("atomic-cas-u64!")) && (n === 5n))) {
    return xalLetOk(
      (snm(xalAsCheckSliceArg(nth(1n, x), env, true)))(
        st1(xalAsCheckI64List([nth(2n, x), nth(3n, x), nth(4n, x)], env, ctx, st)),
        st2(xalAsMarkSlice(st1, snm, 1n))
      ),
      cons(true, cons(null, st2))
    );
  } else if (((al_eq(op, sym("mmio-put-u8!")) ||
      al_eq(op, sym("mmio-put-u16!")) ||
      al_eq(op, sym("mmio-put-u32!")) ||
      al_eq(op, sym("mmio-put-u64!"))) &&
    (n === 4n))) {
    return xalLetOk(
      (snm(xalAsCheckSliceArg(nth(1n, x), env, true)))(
        st1(xalAsCheckI64List([nth(2n, x), nth(3n, x)], env, ctx, st)),
        st2(xalAsMarkSlice(st1, snm, 2n))
      ),
      cons(true, cons(null, xalAsMarkIo(st2, xalAsIoActiveP(op, mmioModel, isaOracle), null)))
    );
  } else if (((al_eq(op, sym("fence-acq")) || al_eq(op, sym("fence-rel")) || al_eq(op, sym("fence-seq"))) &&
    (n === 1n))) {
    return cons(true, cons(null, xalAsMarkIo(st, xalAsIoActiveP(op, mmioModel, isaOracle), null)));
  } else if ((al_eq(op, sym("field-put!")) && (n === 6n))) {
    if (al_truthy(al_at(ctx, 0n))) {
      return cons(null, "Alien-S: field-put! is not allowed in --standalone-leaves mode");
    } else {
      return xalLetOk(
        (snm(xalAsValidName(nth(1n, x))))(
          fnm(xalAsValidName(nth(2n, x))),
          slnm(xalAsCheckSliceArg(nth(3n, x), env, true))
        ),
        ((!smap.has(snm)) ? cons(null, ("Alien-S: unknown struct-layout " + snm)) : ((!((al_at((smap.get(snm) ?? null), 5n)).has(fnm))) ? cons(null, ("Alien-S: unknown field " + fnm + " in " + snm)) : xalLetOk(
          (st1(xalAsCheckI64List([nth(4n, x), nth(5n, x)], env, ctx, st)))(st2(xalAsMarkSlice(st1, slnm, 1n))),
          cons(true, cons(null, st2))
        )))
      );
    }
  } else {
    return cons(null, ("Alien-S: unsupported statement " + symbolToString(op)));
  }
}

/** Validates one Typed Alien-S statement, returning `(cons always-returns-p st)`. */
// local
/** @param {unknown} x @param {ReadonlyMap<string, string>} env @param {readonly unknown[]} ctx @param {boolean} inLoop @param {readonly unknown[]} st @returns {XalRespair} */
function xalAsCheckStmt(x, env, ctx, inLoop, st) {
  if ((!(pairp(x) && al_truthy(xalProperListP(x)) && symbolp(head(x))))) {
    return cons(null, "Alien-S: expected a statement");
  } else {
    const op = head(x);
    const n = xalProperListLen(x);
    if ((al_eq(op, sym("return")) && (n === 2n))) {
      return xalLetOk((st1(xalAsCheckExpr(nth(1n, x), sym("i64"), env, ctx, st)))(), cons(true, cons(true, st1)));
    } else if ((al_eq(op, sym("set!")) && (n === 3n))) {
      return xalLetOk(
        (b(xalAsEnvGet(nth(1n, x), env)))(),
        (
          (!(al_eq(tail(b), sym("i64"))))
            ? cons(null, "Alien-S: slice parameters cannot be assigned")
            : xalLetOk((st1(xalAsCheckExpr(nth(2n, x), sym("i64"), env, ctx, st)))(), cons(true, cons(null, st1)))
        )
      );
    } else if ((al_eq(op, sym("break")) && (n === 1n))) {
      if (al_truthy(inLoop)) {
        return cons(true, cons(null, st));
      } else {
        return cons(null, "Alien-S: break outside while");
      }
    } else if ((al_eq(op, sym("let")) && (n >= 3n) && al_truthy(xalProperListP(nth(1n, x))))) {
      return xalLetOk(
        (br(xalAsCheckLetBinds(nth(1n, x), env, env, new Map(), ctx, st)))(),
        xalAsCheckStmts(tail(tail(x)), head(br), ctx, inLoop, null, tail(br))
      );
    } else if ((al_eq(op, sym("let*")) && (n >= 3n) && al_truthy(xalProperListP(nth(1n, x))))) {
      return xalLetOk(
        (br(xalAsCheckLetstarBinds(nth(1n, x), env, ctx, st)))(),
        xalAsCheckStmts(tail(tail(x)), head(br), ctx, inLoop, null, tail(br))
      );
    } else if ((al_eq(op, sym("let-mv")) && (n >= 4n) && al_truthy(xalProperListP(nth(1n, x))))) {
      const mve = nth(2n, x);
      if ((!(pairp(mve) && al_truthy(xalProperListP(mve)) && symbolp(head(mve))))) {
        return cons(null, "Alien-S: let-mv expects a multi-value ISA intrinsic");
      } else {
        return xalLetOk(
          (info(xalAsCheckIsaOp(head(mve), sym("mv"), al_at(ctx, 3n))))(),
          ((!(al_wrap((xalProperListLen(mve) - 1n)) === nth(2n, info))) ? cons(null, ("Alien-S: wrong operand count for " + symbolToString(head(mve)))) : ((!(xalProperListLen(nth(1n, x)) === nth(3n, info))) ? cons(null, ("Alien-S: wrong let-mv binding count for " + symbolToString(head(mve)))) : xalLetOk(
            (st1(xalAsCheckI64List(tail(mve), env, ctx, st)))(benv(xalAsCheckMvBinds(nth(1n, x), env, new Map()))),
            xalAsCheckStmts(tail(tail(tail(x))), benv, ctx, inLoop, null, xalAsMarkIo(st1, true, true))
          )))
        );
      }
    } else if ((al_eq(op, sym("if")) && ((n === 3n) || (n === 4n)))) {
      return xalLetOk(
        (st1(xalAsCheckExpr(nth(1n, x), sym("bool"), env, ctx, st)))(rt(xalAsCheckStmt(nth(2n, x), env, ctx, inLoop, st1))),
        (
          (n === 4n)
            ? xalLetOk(
              (re(xalAsCheckStmt(nth(3n, x), env, ctx, inLoop, tail(rt))))(),
              cons(true, cons((al_truthy(head(rt)) ? head(re) : null), tail(re)))
            )
            : cons(true, cons(null, tail(rt)))
        )
      );
    } else if ((al_eq(op, sym("while")) && (n >= 3n))) {
      return xalLetOk(
        (st1(xalAsCheckExpr(nth(1n, x), sym("bool"), env, ctx, st)))(rb(xalAsCheckStmts(tail(tail(x)), env, ctx, true, null, st1))),
        cons(true, cons(null, tail(rb)))
      );
    } else if (al_eq(op, sym("progn"))) {
      return xalAsCheckStmts(tail(x), env, ctx, inLoop, null, st);
    } else if ((!(xalAsIsaInfo(op) === null))) {
      return xalAsCheckIsaStmt(x, op, n, env, ctx, st);
    } else {
      return xalAsCheckMemStmt(x, op, n, env, ctx, st);
    }
  }
}

/** Seeds the initial lexical env map from a leaf's parameter vector list. */
// local
/** @param {readonly (readonly unknown[])[]} params @param {ReadonlyMap<string, string>} env @returns {ReadonlyMap<string, string>} */
function xalAsSeedEnv(params, env) {
  if ((params === null)) {
    return env;
  } else {
    return xalAsSeedEnv(tail(params), mapPut(env, al_at(head(params), 0n), al_at(head(params), 1n)));
  }
}

/** Computes the ordered MutState slot list `M(f)` for a leaf given its slice partition and `uses-io` flag. */
// local
/** @param {readonly (readonly unknown[])[]} params @param {ReadonlyMap<string, bigint>} skinds @param {string} mmioModel @param {boolean} usesIo @param {readonly [string, string][]} acc @returns {readonly [string, string][]} */
function xalAsBuildMutSlots(params, skinds, mmioModel, usesIo, acc) {
  if ((params === null)) {
    return reverse((al_truthy(usesIo) ? cons(cons("io", sym("io")), acc) : acc));
  } else {
    const p = head(params);
    const pnm = al_at(p, 0n);
    const pk = al_at(p, 1n);
    const sk = al_map_get_or(skinds, pnm, 0n);
    const inMut = (
      al_eq(pk, sym("slice-mut")) &&
      (al_bool((sk === 1n)) || (al_bool((sk === 2n)) && al_equal(mmioModel, "ram")))
    );
    return xalAsBuildMutSlots(tail(params), skinds, mmioModel, usesIo, (al_truthy(inMut) ? cons(cons(pnm, sym("slice")), acc) : acc));
  }
}

/** Analyzes all leaves in topological order (callees first), enforcing fallthrough and RAM-vs-MMIO partition. */
// local
/** @param {readonly string[]} order @param {ReadonlyMap<string, readonly unknown[]>} lmap @param {ReadonlyMap<string, readonly unknown[]>} smap @param {ReadonlyMap<string, unknown>} cfg @param {ReadonlyMap<string, readonly unknown[]>} analyzed @param {readonly (readonly unknown[])[]} acc @param {boolean} anyUnchk @returns {XalRespair} */
function xalAsAnalyzeLeaves(order, lmap, smap, cfg, analyzed, acc, anyUnchk) {
  if ((order === null)) {
    return cons(true, [reverse(acc), analyzed, anyUnchk]);
  } else {
    const nm = head(order);
    const raw = (lmap.get(nm) ?? null);
    const params = al_at(raw, 1n);
    const isrP = al_at(raw, 2n);
    const body = al_at(raw, 3n);
    const env0 = xalAsSeedEnv(params, new Map());
    const standaloneP = al_map_get_or(cfg, "standalone-leaves", null);
    const mmioModel = al_map_get_or(cfg, "mmio-model", "trace");
    const isaOracle = al_map_get_or(cfg, "isa-oracle", null);
    const modelUnchk = al_map_get_or(cfg, "model-unchecked", null);
    const ctx = [standaloneP, smap, mmioModel, isaOracle, analyzed, isrP, modelUnchk];
    const st0 = [new Map(), null, null, null];
    return xalLetOk(
      (res(xalAsCheckStmts(body, env0, ctx, null, null, st0)))(),
      (
        (!al_truthy(head(res)))
          ? cons(null, ("Alien-S: missing return in non-void leaf " + nm))
          : (() => {
            const stf = tail(res);
            const skinds = al_at(stf, 0n);
            const usesIo = al_at(stf, 1n);
            const privP = al_at(stf, 2n);
            const unchkP = al_at(stf, 3n);
            const mslots = xalAsBuildMutSlots(params, skinds, mmioModel, usesIo, null);
            const lrec = [nm, params, isrP, body, usesIo, skinds, mslots, privP, unchkP];
            return xalAsAnalyzeLeaves(tail(order), lmap, smap, cfg, mapPut(analyzed, nm, lrec), cons(lrec, acc), (al_truthy(anyUnchk) ? anyUnchk : unchkP));
          })()
      )
    );
  }
}

/** Extracts ordered leaf names from the scanned raw leaf list. */
// local
/** @param {readonly (readonly unknown[])[]} llist @param {readonly string[]} acc @returns {readonly string[]} */
function xalAsRawLeafNames(llist, acc) {
  if ((llist === null)) {
    return reverse(acc);
  } else {
    return xalAsRawLeafNames(tail(llist), cons(al_at(head(llist), 0n), acc));
  }
}

/** Collects analyzed leaf records in exact `order` from `analyzed` map and reports whether any kept leaf uses `at-unchecked`. */
// local
/** @param {readonly string[]} order @param {ReadonlyMap<string, readonly unknown[]>} analyzed @param {readonly (readonly unknown[])[]} acc @param {ReadonlyMap<string, readonly unknown[]>} kmap @param {boolean} anyU @returns {readonly unknown[]} */
function xalAsSelectLeaves(order, analyzed, acc, kmap, anyU) {
  if ((order === null)) {
    return [reverse(acc), kmap, anyU];
  } else {
    const nm = head(order);
    const lrec = (analyzed.get(nm) ?? null);
    return xalAsSelectLeaves(tail(order), analyzed, cons(lrec, acc), mapPut(kmap, nm, lrec), (al_truthy(anyU) ? anyU : al_at(lrec, 8n)));
  }
}

/** Parses, validates ALL module leaves first, then shakes (`--roots`) and returns the analyzed Typed Alien-S module. */
/** @param {readonly unknown[]} forms @param {ReadonlyMap<string, unknown>} cfg @returns {XalRespair} */
function xalAsAnalyzeModule(forms, cfg) {
  if (al_truthy(xalHasF64P(forms))) {
    return cons(null, "Alien-S: f64 literals are not supported");
  } else if (al_truthy(xalHasNonUtf8P(forms))) {
    return cons(null, "Alien-S: non-UTF-8 strings or symbols are not supported");
  } else {
    const standaloneP = al_map_get_or(cfg, "standalone-leaves", null);
    const roots = al_map_get_or(cfg, "roots", null);
    return xalLetOk(
      (sc(xalAsScanForms(forms, standaloneP, null, new Map(), null, new Map(), new Map())))(),
      (() => {
        const slist = al_at(sc, 0n);
        const smap = al_at(sc, 1n);
        const llist = al_at(sc, 2n);
        const lmap = al_at(sc, 3n);
        const deps = xalAsBuildDepMaps(llist, new Map(), new Map());
        const edges = head(deps);
        const srefs = tail(deps);
        const allNames = xalAsRawLeafNames(llist, null);
        if ((allNames === null)) {
          return cons(null, "Alien-S: module contains no leaf definitions");
        } else {
          return xalLetOk(
            (fullOrder(xalAsTopoOrder(allNames, edges, lmap, new Map(), null)))(fullAres(xalAsAnalyzeLeaves(fullOrder, lmap, smap, cfg, new Map(), null, null))),
            (
              (roots === null)
                ? cons(true, [slist, smap, al_at(fullAres, 0n), al_at(fullAres, 1n), al_at(fullAres, 2n)])
                : xalLetOk(
                  (keptOrder(xalAsTopoOrder(roots, edges, lmap, new Map(), null)))(),
                  (() => {
                    const keptSlist = xalAsFilterStructs(slist, xalAsUnionStructRefs(keptOrder, srefs, new Map()), null);
                    const keptSmap = xalAsStructsToMap(keptSlist, new Map());
                    const sel = xalAsSelectLeaves(keptOrder, al_at(fullAres, 1n), null, new Map(), null);
                    return cons(true, [keptSlist, keptSmap, al_at(sel, 0n), al_at(sel, 1n), al_at(sel, 2n)]);
                  })()
                )
            )
          );
        }
      })()
    );
  }
}

/** Indexes a list of struct records into a name-to-record map. */
// local
/** @param {readonly (readonly unknown[])[]} slist @param {ReadonlyMap<string, readonly unknown[]>} acc @returns {ReadonlyMap<string, readonly unknown[]>} */
function xalAsStructsToMap(slist, acc) {
  if ((slist === null)) {
    return acc;
  } else {
    return xalAsStructsToMap(tail(slist), mapPut(acc, al_at(head(slist), 0n), head(slist)));
  }
}

