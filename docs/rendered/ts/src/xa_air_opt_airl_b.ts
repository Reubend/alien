// [Alien pure view (ts) | 208 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
function mapPut(m: any, k: any, v: any): any { const out = new Map(m); out.set(k, v); return out; }
function cons<A, B>(a: A, b: B): [A, B] { return [a, b]; }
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
function al_map_fold(fn: any, init: any, m: any): any { // unordered fold calling fn(acc, k, v) for each entry
  if (typeof fn !== "function") throw new TypeError("map-fold: expected function");
  if (!(m instanceof Map)) throw new TypeError("map-fold: expected map");
  let acc = init;
  for (const [k, v] of m.entries()) acc = fn(acc, k, v);
  return acc;
}
function al_mod(a: any, b: any): any { // integer floored modulo: result has the sign of b
  if (typeof a !== "bigint" || typeof b !== "bigint") throw new TypeError("mod expects integer operands");
  if (b === 0n) throw new Error("division by zero");
  const m = a % b;
  return (m !== 0n && (m < 0n) !== (b < 0n)) ? m + b : m;
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/**
 * Fast-path predicate for common pure/read-only AIR-H and AIR-L ops that never act as GVN memory/GC barriers
 * when carrying no attribute overrides, dispatching by 1st and 3rd character to avoid xa-air-op-info scans.
 */
export function xaAirOptGvnNonbarrierFastP(op: unknown): unknown {
  if ((al_len(op) < 3n)) {
    return null;
  } else {
    const c0 = al_at(op, 0n);
    const c2 = al_at(op, 2n);
    if ((c0 === 104n)) {
      if ((c2 === 99n)) {
        return (al_equal(op, "h.const") || (al_equal(op, "h.car") || al_equal(op, "h.cdr")));
      } else if ((c2 === 101n)) {
        return al_equal(op, "h.eq");
      } else if ((c2 === 102n)) {
        return (
          al_equal(op, "h.fx.add") ||
          (
            al_equal(op, "h.fx.sub") ||
            (
              al_equal(op, "h.fx.mul") ||
              (
                al_equal(op, "h.fx.and") ||
                (
                  al_equal(op, "h.fx.or") ||
                  (
                    al_equal(op, "h.fx.xor") ||
                    (
                      al_equal(op, "h.fx.shl") ||
                      (
                        al_equal(op, "h.fx.shr") ||
                        (
                          al_equal(op, "h.fx.eq") ||
                          (
                            al_equal(op, "h.fx.lt") ||
                            (al_equal(op, "h.fx.gt") || (al_equal(op, "h.fx.le") || al_equal(op, "h.fx.ge")))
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
      } else if ((c2 === 105n)) {
        return al_equal(op, "h.is");
      } else if ((c2 === 110n)) {
        return al_equal(op, "h.null?");
      } else if ((c2 === 114n)) {
        return al_equal(op, "h.refine");
      } else if ((c2 === 115n)) {
        return (al_equal(op, "h.str.len") || al_equal(op, "h.str.byte"));
      } else if ((c2 === 118n)) {
        return (al_equal(op, "h.vec.len") || al_equal(op, "h.vec.ref"));
      } else {
        return null;
      }
    } else if ((!(c0 === 108n))) {
      return null;
    } else if ((c2 === 97n)) {
      return (al_equal(op, "l.add") || (al_equal(op, "l.and") || al_equal(op, "l.add.ovf")));
    } else if ((c2 === 101n)) {
      return al_equal(op, "l.eq");
    } else if ((c2 === 102n)) {
      return (
        al_equal(op, "l.fix.word") ||
        (
          al_equal(op, "l.fadd") ||
          (
            al_equal(op, "l.fsub") ||
            (
              al_equal(op, "l.fmul") ||
              (
                al_equal(op, "l.fdiv") ||
                (
                  al_equal(op, "l.fsqrt") ||
                  (
                    al_equal(op, "l.ffloor") ||
                    (
                      al_equal(op, "l.fceil") ||
                      (
                        al_equal(op, "l.ftrunc") ||
                        (
                          al_equal(op, "l.fma") ||
                          (
                            al_equal(op, "l.fmsub") ||
                            (al_equal(op, "l.fcmp") || (al_equal(op, "l.fmin") || al_equal(op, "l.fmax")))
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
    } else if ((c2 === 103n)) {
      return (al_equal(op, "l.gt") || al_equal(op, "l.ge"));
    } else if ((c2 === 108n)) {
      return (
        al_equal(op, "l.load") ||
        (
          al_equal(op, "l.loadx") ||
          (al_equal(op, "l.load.imm") || (al_equal(op, "l.lt") || al_equal(op, "l.le")))
        )
      );
    } else if ((c2 === 109n)) {
      return (al_equal(op, "l.mul") || al_equal(op, "l.mul.ovf"));
    } else if ((c2 === 110n)) {
      return (al_equal(op, "l.ne") || (al_equal(op, "l.neg") || al_equal(op, "l.not")));
    } else if ((c2 === 111n)) {
      return al_equal(op, "l.or");
    } else if ((c2 === 115n)) {
      return (
        al_equal(op, "l.sub") ||
        (
          al_equal(op, "l.sub.ovf") ||
          (
            al_equal(op, "l.shl") ||
            (
              al_equal(op, "l.shr") ||
              (al_equal(op, "l.sar") || (al_equal(op, "l.select") || al_equal(op, "l.sext")))
            )
          )
        )
      );
    } else if ((c2 === 116n)) {
      return (al_equal(op, "l.tag") || al_equal(op, "l.tc.load"));
    } else if ((c2 === 117n)) {
      return (
        al_equal(op, "l.ult") ||
        (al_equal(op, "l.ule") || (al_equal(op, "l.ugt") || al_equal(op, "l.uge")))
      );
    } else if ((c2 === 118n)) {
      return al_equal(op, "l.val.bits");
    } else if ((c2 === 120n)) {
      return al_equal(op, "l.xor");
    } else if ((c2 === 122n)) {
      return al_equal(op, "l.zext");
    } else {
      return null;
    }
  }
}

/**
 * Reuse is bounded by calls, allocation, mutation, synchronization and GC. In particular,
 * raw l.val.bits (and raw loads from heap memory) must not be kept live across a safepoint.
 */
export function xaAirOptGvnBarrierP(op: unknown, attrs: unknown): unknown {
  if (((attrs === null) && al_truthy(xaAirOptGvnNonbarrierFastP(op)))) {
    return null;
  } else {
    const info = xaAirOpInfo(op);
    return (
      (info === null)
        ? true
        : (
          (!((nth(4n, info) & 158n) === 0n))
            ? true
            : (
              (!((nth(5n, info) & 193n) === 0n))
                ? true
                : (
                  al_equal(op, "l.gc.check")
                    ? true
                    : (al_equal(op, "h.case") ? true : xaAirOptGvnSpecialAttrsP(attrs))
                )
            )
        )
    );
  }
}

/** Explicit effects, reuse, or safepoints must not be discarded or crossed by GVN. */
export function xaAirOptGvnSpecialAttrsP(attrs: unknown): unknown {
  if ((!pairp(attrs))) {
    return null;
  } else if (al_truthy(xaAirOptGvnSpecialKeyP(head(attrs)))) {
    return true;
  } else {
    return xaAirOptGvnSpecialAttrsP(tail(attrs));
  }
}

/** Tests one attribute entry (an atom, or a list headed by its key) against eff/effects/safepoint/reuse. */
export function xaAirOptGvnSpecialKeyP(it: unknown): unknown {
  const k = al_str((pairp(it) ? head(it) : it));
  return (
    al_equal(k, "eff") ||
    (al_equal(k, "effects") || (al_equal(k, "safepoint") || al_equal(k, "reuse")))
  );
}

/**
 * Tests whether an attribute or fact list has an entry keyed `key` (an atom, or a list headed by it), matching
 * xa-air-v-has-tag-p without printing list entries.
 */
export function xaAirOptTagsHasP(items: unknown, key: unknown): unknown {
  if ((!pairp(items))) {
    return null;
  } else if (al_equal(al_str((pairp(head(items)) ? head(head(items)) : head(items))), key)) {
    return true;
  } else {
    return xaAirOptTagsHasP(tail(items), key);
  }
}

/** True for AIR-H numeric comparison opcodes that are total, NaN-free, and trap-free when both operands carry fix facts. */
export function xaAirOptHFix2CmpP(op: unknown): unknown {
  if (((al_len(op) < 4n) || (!(al_at(op, 0n) === 104n)))) {
    return null;
  } else {
    const c2 = al_at(op, 2n);
    if ((c2 === 108n)) {
      return (al_equal(op, "h.lt") || al_equal(op, "h.le"));
    } else if ((c2 === 103n)) {
      return (al_equal(op, "h.gt") || al_equal(op, "h.ge"));
    } else if ((c2 === 110n)) {
      return al_equal(op, "h.num.eq");
    } else if ((c2 === 102n)) {
      return (
        al_equal(op, "h.fx.lt") ||
        (
          al_equal(op, "h.fx.le") ||
          (al_equal(op, "h.fx.gt") || (al_equal(op, "h.fx.ge") || al_equal(op, "h.fx.eq")))
        )
      );
    } else {
      return null;
    }
  }
}

/** Scans `attrs` once to confirm both `(k0 "fix")` and `(k1 "fix")` are present (`bits`: 1=k0, 2=k1). */
export function xaAirOptHBothFixAttrsLoop(attrs: unknown, bits: unknown): unknown {
  if ((bits === 3n)) {
    return true;
  } else if ((!pairp(attrs))) {
    return null;
  } else {
    const it = head(attrs);
    if ((pairp(it) && pairp(tail(it)) && al_equal(nth(1n, it), "fix"))) {
      const k = (stringp(head(it)) ? head(it) : al_str(head(it)));
      if (al_equal(k, "k0")) {
        return xaAirOptHBothFixAttrsLoop(tail(attrs), (bits | 1n));
      } else if (al_equal(k, "k1")) {
        return xaAirOptHBothFixAttrsLoop(tail(attrs), (bits | 2n));
      } else {
        return xaAirOptHBothFixAttrsLoop(tail(attrs), bits);
      }
    } else {
      return xaAirOptHBothFixAttrsLoop(tail(attrs), bits);
    }
  }
}

/** True when `attrs` carries both `(k0 "fix")` and `(k1 "fix")` from AIR-H fact narrowing. */
export function xaAirOptHBothFixAttrsP(attrs: unknown): unknown {
  return (pairp(attrs) ? xaAirOptHBothFixAttrsLoop(attrs, 0n) : null);
}

/** Returns the logical complement predicate key for AIR-H fixnum and AIR-L integer comparisons, else nil. */
export function xaAirOptGvnNegKey(key: unknown): unknown {
  if (((!stringp(key)) || (al_len(key) < 5n))) {
    return null;
  } else if (((al_at(key, 0n) === 104n) && (al_len(key) >= 11n) && (al_at(key, 2n) === 102n))) {
    const p = al_sub(key, 0n, 11n);
    if (al_equal(p, "h.fxcmp.lt:")) {
      return ("h.fxcmp.ge:" + al_sub(key, 11n, al_len(key)));
    } else if (al_equal(p, "h.fxcmp.ge:")) {
      return ("h.fxcmp.lt:" + al_sub(key, 11n, al_len(key)));
    } else if (al_equal(p, "h.fxcmp.le:")) {
      return ("h.fxcmp.gt:" + al_sub(key, 11n, al_len(key)));
    } else if (al_equal(p, "h.fxcmp.gt:")) {
      return ("h.fxcmp.le:" + al_sub(key, 11n, al_len(key)));
    } else {
      return null;
    }
  } else if (((al_at(key, 0n) === 108n) && (al_at(key, 1n) === 46n))) {
    return xaAirOptGvnNegLKey(key);
  } else {
    return null;
  }
}

/**
 * Selects only single-result expressions whose reuse never creates an effect or hoists a trap,
 * dispatching by prefix character to avoid scanning all op names on every instruction.
 */
export function xaAirOptGvnOpP(op: unknown, hi: unknown): unknown {
  if ((al_len(op) < 3n)) {
    return null;
  } else {
    const c0 = al_at(op, 0n);
    const c2 = al_at(op, 2n);
    if (al_truthy(hi)) {
      return (
        (c0 === 104n)
          ? ((c2 === 99n) ? (al_equal(op, "h.car") || al_equal(op, "h.cdr")) : ((c2 === 102n) ? (
            al_equal(op, "h.fx.lt") ||
            (
              al_equal(op, "h.fx.le") ||
              (al_equal(op, "h.fx.gt") || (al_equal(op, "h.fx.ge") || al_equal(op, "h.fx.eq")))
            )
          ) : ((c2 === 103n) ? (al_equal(op, "h.gt") || al_equal(op, "h.ge")) : ((c2 === 105n) ? al_equal(op, "h.is") : ((c2 === 108n) ? (al_equal(op, "h.lt") || al_equal(op, "h.le")) : ((c2 === 110n) ? (al_equal(op, "h.null?") || al_equal(op, "h.num.eq")) : ((c2 === 115n) ? (al_equal(op, "h.str.len") || al_equal(op, "h.str.byte")) : ((c2 === 118n) ? al_equal(op, "h.vec.len") : null))))))))
          : null
      );
    } else {
      return (
        (c0 === 108n)
          ? al_or(
            ((c2 === 97n) ? al_equal(op, "l.and") : ((c2 === 101n) ? al_equal(op, "l.eq") : ((c2 === 102n) ? al_equal(op, "l.fix.word") : ((c2 === 103n) ? (al_equal(op, "l.gt") || al_equal(op, "l.ge")) : ((c2 === 105n) ? al_equal(op, "l.i64.to.ptr") : ((c2 === 108n) ? (
              al_equal(op, "l.load.imm") ||
              (al_equal(op, "l.load") || (al_equal(op, "l.lt") || al_equal(op, "l.le")))
            ) : ((c2 === 110n) ? al_equal(op, "l.ne") : ((c2 === 117n) ? (
              al_equal(op, "l.ult") ||
              (al_equal(op, "l.ule") || (al_equal(op, "l.ugt") || al_equal(op, "l.uge")))
            ) : ((c2 === 118n) ? al_equal(op, "l.val.bits") : null))))))))),
            () => xaAirOptGvnArithOpP(op)
          )
          : null
      );
    }
  }
}

/**
 * Total, effect-free and trap-free AIR-L arithmetic, bitwise, shift, width-change, bitcast and float opcodes that
 * GVN keys by opcode and operands (xa-air-opt-gvn-arith-key): equal operands give equal results, so a dominating
 * computation can replace a recomputation (float ops included: IEEE results are deterministic for fixed operands).
 */
export function xaAirOptGvnArithOpP(op: unknown): unknown {
  const c2 = ((al_len(op) < 4n) ? 0n : al_at(op, 2n));
  if ((c2 === 97n)) {
    return (al_equal(op, "l.add") || al_equal(op, "l.and"));
  } else if ((c2 === 98n)) {
    return al_equal(op, "l.bitcast");
  } else if ((c2 === 99n)) {
    return (al_equal(op, "l.cvt.f64.i64") || al_equal(op, "l.cvt.i64.f64"));
  } else if ((c2 === 102n)) {
    return (
      al_equal(op, "l.fadd") ||
      (
        al_equal(op, "l.fmul") ||
        (
          al_equal(op, "l.fsub") ||
          (
            al_equal(op, "l.fdiv") ||
            (
              al_equal(op, "l.fsqrt") ||
              (
                al_equal(op, "l.ffloor") ||
                (
                  al_equal(op, "l.fceil") ||
                  (
                    al_equal(op, "l.ftrunc") ||
                    (
                      al_equal(op, "l.fma") ||
                      (al_equal(op, "l.fmsub") || (al_equal(op, "l.fmin") || al_equal(op, "l.fmax")))
                    )
                  )
                )
              )
            )
          )
        )
      )
    );
  } else if ((c2 === 109n)) {
    return (al_equal(op, "l.mul") || al_equal(op, "l.mulh"));
  } else if ((c2 === 110n)) {
    return (al_equal(op, "l.neg") || al_equal(op, "l.not"));
  } else if ((c2 === 111n)) {
    return al_equal(op, "l.or");
  } else if ((c2 === 115n)) {
    return (
      al_equal(op, "l.sar") ||
      (
        al_equal(op, "l.shl") ||
        (al_equal(op, "l.shr") || (al_equal(op, "l.sub") || al_equal(op, "l.sext")))
      )
    );
  } else if ((c2 === 116n)) {
    return al_equal(op, "l.trunc");
  } else if ((c2 === 117n)) {
    return al_equal(op, "l.umulh");
  } else if ((c2 === 120n)) {
    return al_equal(op, "l.xor");
  } else if ((c2 === 122n)) {
    return al_equal(op, "l.zext");
  } else {
    return null;
  }
}

/**
 * Key fragment of one operand of a GVN arithmetic op: `v<len>:<name>` for a variable, `i<n>;` for an integer,
 * `f<text>;` for a float immediate and `t<type>;` for a scalar type operand; nil for any other operand (no key).
 */
export function xaAirOptGvnArithOpndKey(a: unknown): unknown {
  const tag = xaAirVOpTag(a);
  const x = xaAirVOpArg1(a);
  if ((al_eq(tag, sym("var")) && stringp(x))) {
    return ("v" + al_str(al_len(x)) + ":" + x);
  } else if ((al_eq(tag, sym("imm-i")) && numberp(x))) {
    return ("i" + al_str(x) + ";");
  } else if ((al_eq(tag, sym("imm-f")) && stringp(x))) {
    return ("f" + x + ";");
  } else if ((al_eq(tag, sym("imm-type")) && stringp(x))) {
    return ("t" + x + ";");
  } else {
    return null;
  }
}

/**
 * GVN key of an arithmetic op (xa-air-opt-gvn-arith-op-p): `acc` (`#`, the opcode and `|`) followed by every
 * operand's self-delimiting fragment, so distinct operand lists never share a key; nil when an operand has no
 * fragment. The `#` prefix marks the entry barrier-sensitive (xa-air-opt-gvn-barrier-safe-key-p) whatever its type.
 */
export function xaAirOptGvnArithKey(args: unknown, acc: unknown): unknown {
  if ((args === null)) {
    return acc;
  } else {
    const k = xaAirOptGvnArithOpndKey(head(args));
    if ((k === null)) {
      return null;
    } else {
      return xaAirOptGvnArithKey(tail(args), (acc + k));
    }
  }
}

/** Keys a proven-fixnum AIR-H comparison under canonical `h.fxcmp.<op>:` prefixes. */
export function xaAirOptGvnFxcmpKey(op: unknown, a: unknown, b: unknown): unknown {
  const atag = xaAirVOpTag(a);
  const btag = xaAirVOpTag(b);
  const ck = ((al_equal(op, "h.lt") || al_equal(op, "h.fx.lt")) ? "h.fxcmp.lt" : ((al_equal(op, "h.ge") || al_equal(op, "h.fx.ge")) ? "h.fxcmp.ge" : ((al_equal(op, "h.le") || al_equal(op, "h.fx.le")) ? "h.fxcmp.le" : ((al_equal(op, "h.gt") || al_equal(op, "h.fx.gt")) ? "h.fxcmp.gt" : ((al_equal(op, "h.num.eq") || al_equal(op, "h.fx.eq")) ? "h.fxcmp.eq" : null)))));
  if ((ck === null)) {
    return null;
  } else if ((al_eq(atag, sym("var")) && al_eq(btag, sym("var")))) {
    const an = xaAirVOpArg1(a);
    return (ck + ":v" + al_str(al_len(an)) + ":" + an + xaAirVOpArg1(b));
  } else if ((al_eq(atag, sym("var")) && al_eq(btag, sym("imm-i")))) {
    return (ck + ":vi:" + xaAirVOpArg1(a) + ":" + al_str(xaAirVOpArg1(b)));
  } else if ((al_eq(atag, sym("imm-i")) && al_eq(btag, sym("var")))) {
    return (ck + ":iv:" + al_str(xaAirVOpArg1(a)) + ":" + xaAirVOpArg1(b));
  } else {
    return null;
  }
}

/** Keys AIR-L integer comparison tests, canonicalizing only symmetric equality/inequality (`l.eq`/`l.ne`). */
export function xaAirOptGvnTestKey(op: unknown, a: unknown, b: unknown): unknown {
  if ((al_eq(xaAirVOpTag(a), sym("var")) && al_eq(xaAirVOpTag(b), sym("imm-i")))) {
    return (op + ":i" + al_str(xaAirVOpArg1(b)) + ":" + xaAirVOpArg1(a));
  } else if ((al_eq(xaAirVOpTag(b), sym("var")) && al_eq(xaAirVOpTag(a), sym("imm-i")))) {
    return (op + ((al_equal(op, "l.eq") || al_equal(op, "l.ne")) ? ":i" : ":ri") + al_str(xaAirVOpArg1(a)) + ":" + xaAirVOpArg1(b));
  } else if ((al_eq(xaAirVOpTag(a), sym("var")) && al_eq(xaAirVOpTag(b), sym("var")))) {
    const an = xaAirVOpArg1(a);
    return (op + ":v" + al_str(al_len(an)) + ":" + an + xaAirVOpArg1(b));
  } else {
    return null;
  }
}

/**
 * Keys an eligible expression; length-prefix the arbitrary part of a two-name key. AIR-L arithmetic ops
 * (xa-air-opt-gvn-arith-op-p), single-operand ones included, always take their `#` key (xa-air-opt-gvn-arith-key).
 */
export function xaAirOptGvnKey(op: unknown, args: unknown, attrs: unknown, hi: unknown, valtbl: unknown): unknown {
  const a = head(args);
  const b = head(tail(args));
  const atag = xaAirVOpTag(a);
  const btag = xaAirVOpTag(b);
  if (((!al_truthy(hi)) && al_equal(op, "l.i64.to.ptr"))) {
    if ((pairp(args) && (tail(args) === null) && al_eq(atag, sym("var")))) {
      if ((attrs === null)) {
        return ("#l.i64.to.ptr|0|" + xaAirVOpArg1(a));
      } else if (al_equal(attrs, [["cap", "ffi"]])) {
        return ("#l.i64.to.ptr|ffi|" + xaAirVOpArg1(a));
      } else {
        return null;
      }
    } else {
      return null;
    }
  } else if ((pairp(args) &&
    (tail(args) === null) &&
    al_eq(atag, sym("var")) &&
    (al_truthy(hi) || (!al_truthy(xaAirOptGvnArithOpP(op)))))) {
    return (op + ":" + xaAirVOpArg1(a));
  } else if ((al_truthy(hi) &&
    al_equal(op, "h.is") &&
    al_eq(atag, sym("imm-kind")) &&
    al_eq(btag, sym("var")))) {
    return (op + ":" + xaAirVOpArg1(a) + ":" + xaAirVOpArg1(b));
  } else if ((al_truthy(hi) &&
    al_equal(op, "h.str.byte") &&
    al_eq(atag, sym("var")) &&
    (al_eq(btag, sym("var")) || al_eq(btag, sym("imm-i"))))) {
    const an = xaAirVOpArg1(a);
    if (al_eq(btag, sym("var"))) {
      return ("h.str.byte:v" + al_str(al_len(an)) + ":" + an + xaAirVOpArg1(b));
    } else {
      return ("h.str.byte:i" + al_str(xaAirVOpArg1(b)) + ":" + an);
    }
  } else if ((al_truthy(hi) && al_truthy(xaAirOptHFix2CmpP(op)) && al_truthy(xaAirOptHBothFixAttrsP(attrs)))) {
    return xaAirOptGvnFxcmpKey(op, a, b);
  } else if (((!al_truthy(hi)) &&
    al_equal(op, "l.and") &&
    al_eq(atag, sym("var")) &&
    al_eq(btag, sym("imm-i")))) {
    const k = xaAirVOpArg1(b);
    if (al_equal(k, 7n)) {
      return ("l.and:7:" + xaAirVOpArg1(a));
    } else if (al_equal(k, 248n)) {
      return ("l.and:248:" + xaAirVOpArg1(a));
    } else {
      return xaAirOptGvnArithKey(args, "#l.and|");
    }
  } else if (((!al_truthy(hi)) && (attrs === null) && al_truthy(xaAirOptLCmpOpP(op)))) {
    return xaAirOptGvnTestKey(op, a, b);
  } else if (((!al_truthy(hi)) &&
    (al_equal(op, "l.load.imm") || al_equal(op, "l.load")) &&
    al_eq(atag, sym("imm-type")) &&
    (al_eq(btag, sym("var")) || al_eq(btag, sym("imm-data"))) &&
    al_eq(xaAirVOpTag(nth(2n, args)), sym("imm-i")) &&
    (al_equal(op, "l.load.imm") ||
      al_eq(btag, sym("imm-data")) ||
      al_truthy(xaAirVTypeIsP(xaAirVValType(xaAirVOpArg1(b), valtbl), "val")) ||
      al_truthy(xaAirVHasFactP(xaAirVValFacts(xaAirVOpArg1(b), valtbl), "immutable"))))) {
    const ty = xaAirVOpArg1(a);
    return (op + (al_eq(btag, sym("var")) ? ":var:" : ":data:") + al_str(xaAirVOpArg1(nth(2n, args))) + ":" + (stringp(ty) ? ty : formatSexp(ty)) + ":" + xaAirVOpArg1(b));
  } else if (((!al_truthy(hi)) && al_truthy(xaAirOptGvnArithOpP(op)))) {
    return xaAirOptGvnArithKey(args, ("#" + op + "|"));
  } else {
    return null;
  }
}

/** Scans for at least two potentially reusable expressions before building predecessor maps. */
export function xaAirOptGvnCandsInsts(insts: unknown, i: unknown, n: unknown, seen: unknown, hi: unknown): unknown {
  if (((i >= n) || (seen >= 2n))) {
    return seen;
  } else {
    const op0 = xaAirInstOp(al_vec_ref(insts, i));
    const op = (stringp(op0) ? op0 : al_str(op0));
    return xaAirOptGvnCandsInsts(insts, al_wrap((i + 1n)), n, (al_truthy(xaAirOptGvnOpP(op, hi)) ? al_wrap((seen + 1n)) : seen), hi);
  }
}

/** Avoids a dataflow pass on functions too small to have a redundant expression. */
export function xaAirOptGvnCandsBlksP(blocks: unknown, b: unknown, nb: unknown, seen: unknown, hi: unknown): unknown {
  if ((seen >= 2n)) {
    return true;
  } else if ((b >= nb)) {
    return null;
  } else {
    const insts = xaAirBlkInsts(al_vec_ref(blocks, b));
    const nseen = xaAirOptGvnCandsInsts(insts, 0n, al_len(insts), seen, hi);
    return xaAirOptGvnCandsBlksP(blocks, al_wrap((b + 1n)), nb, nseen, hi);
  }
}

/**
 * Source blocks are visited once, with all of a source's edges processed together. A duplicate can only be
 * the head of the predecessor list. Do not scan the accumulated fan-in of shared traps and switch targets.
 */
// local
function xaAirOptGvnPredAdd(s: unknown, b: bigint, m: unknown): unknown {
  const prev = (m.get(s) ?? null);
  if (al_eq(prev, sym("handler"))) {
    return m;
  } else if ((pairp(prev) && (head(prev) === b))) {
    return m;
  } else {
    return mapPut(m, s, cons(b, prev));
  }
}

/** Records a source block's blk-ref and sw-arm targets during the single RPO visit to that source. */
// local
function xaAirOptLSpredArgs(args: unknown, b: bigint, blkidx: unknown, spredM: unknown): unknown {
  if ((args === null)) {
    return spredM;
  } else {
    const a = head(args);
    const tag = (pairp(a) ? head(a) : null);
    const s = (al_eq(tag, sym("blk-ref")) ? (blkidx.get(nth(1n, a)) ?? null) : (al_eq(tag, sym("sw-arm")) ? (() => {
      const bref = nth(2n, a);
      if ((pairp(bref) && al_eq(head(bref), sym("blk-ref")))) {
        return (blkidx.get(nth(1n, bref)) ?? null);
      } else {
        return null;
      }
    })() : null));
    return xaAirOptLSpredArgs(tail(args), b, blkidx, ((s === null) ? spredM : xaAirOptGvnPredAdd(s, b, spredM)));
  }
}

/** Marks body-level transfers because they do not execute the source block's normal exit. */
export function xaAirOptGvnAbnormalArgs(args: unknown, blkidx: unknown, preds: unknown): unknown {
  if ((args === null)) {
    return preds;
  } else {
    const a = head(args);
    const ref = (al_eq(xaAirVOpTag(a), sym("sw-arm")) ? nth(2n, a) : a);
    const s = (al_eq(xaAirVOpTag(ref), sym("blk-ref")) ? (blkidx.get(nth(1n, ref)) ?? null) : null);
    return xaAirOptGvnAbnormalArgs(tail(args), blkidx, ((s === null) ? preds : mapPut(preds, s, sym("handler"))));
  }
}

/**
 * Marks handler targets so they cannot inherit a source block's normal-exit state.
 * h.case is a body-level dispatch outside the optimizer's normal RPO model; skip GVN for that function.
 */
export function xaAirOptGvnBodyPreds(insts: unknown, i: unknown, n: unknown, blkidx: unknown, preds: unknown): unknown {
  if ((i >= n)) {
    return preds;
  } else {
    const ins = al_vec_ref(insts, i);
    const op = xaAirInstOp(ins);
    if ((al_equal(op, "h.case") || al_eq(op, sym("h.case")))) {
      return null;
    } else if ((al_equal(op, "h.catch.enter") || al_eq(op, sym("h.catch.enter")))) {
      return xaAirOptGvnBodyPreds(insts, al_wrap((i + 1n)), n, blkidx, xaAirOptGvnAbnormalArgs(xaAirInstArgs(ins), blkidx, preds));
    } else {
      return xaAirOptGvnBodyPreds(insts, al_wrap((i + 1n)), n, blkidx, preds);
    }
  }
}

/** Builds predecessor lists from reachable blocks, rejecting unmodelled transfers in the same scan. */
export function xaAirOptGvnPreds(rpo: unknown, blocks: unknown, blkidx: unknown, preds: unknown): unknown {
  if (((preds === null) || (rpo === null))) {
    return preds;
  } else {
    const b = head(rpo);
    const blk = al_vec_ref(blocks, b);
    const term = xaAirBlkTerm(blk);
    const p1 = ((term === null) ? preds : xaAirOptLSpredArgs(xaAirTermArgs(term), b, blkidx, preds));
    const insts = xaAirBlkInsts(blk);
    return xaAirOptGvnPreds(tail(rpo), blocks, blkidx, xaAirOptGvnBodyPreds(insts, 0n, al_len(insts), blkidx, p1));
  }
}

/** Records a value and its guaranteed facts so reuse cannot discard a stronger SSA fact. */
export function xaAirOptGvnDef(dst: unknown, facts: unknown): unknown {
  return [xaAirVDstName(dst), xaAirVDstType(dst), facts];
}

/** Copies an unchanged prefix into a reverse accumulator once GVN first edits a block. */
export function xaAirOptGvnPrefix(insts: unknown, i: unknown, end: unknown, acc: unknown): unknown {
  if ((i >= end)) {
    return acc;
  } else {
    return xaAirOptGvnPrefix(insts, al_wrap((i + 1n)), end, cons(al_vec_ref(insts, i), acc));
  }
}

/**
 * True for GVN keys that depend on a load from heap, raw memory, or TLS (`l.load`, `l.loadx`, `l.tc.load`).
 * `l.load.imm` reads an immutable static and is left pure. Predicate aliases (keys prefixed with `?`) are
 * classified by their underlying expression key so complementary branch facts stay consistent.
 */
export function xaAirOptGvnKeyMemP(key: string): unknown {
  if ((!stringp(key))) {
    return null;
  } else {
    const n = al_len(key);
    const off = (((n > 0n) && (al_at(key, 0n) === 63n)) ? 1n : 0n);
    return (
      (n >= al_wrap((off + 7n)))
        ? (
          (al_at(key, off) === 108n)
            ? (
              (al_at(key, al_wrap((off + 1n))) === 46n)
                ? al_or(
                  (
                    (al_at(key, al_wrap((off + 2n))) === 108n)
                      ? (
                        (al_at(key, al_wrap((off + 3n))) === 111n)
                          ? (
                            (al_at(key, al_wrap((off + 4n))) === 97n)
                              ? (
                                (al_at(key, al_wrap((off + 5n))) === 100n)
                                  ? (() => {
                                    const c6 = al_at(key, al_wrap((off + 6n)));
                                    return (
                                      al_bool((c6 === 58n)) ||
                                      (
                                        al_bool((c6 === 120n)) &&
                                        (al_bool((n >= al_wrap((off + 8n)))) && al_bool((al_at(key, al_wrap((off + 7n))) === 58n)))
                                      )
                                    );
                                  })()
                                  : null
                              )
                              : null
                          )
                          : null
                      )
                      : null
                  ),
                  () => (
                    al_bool((n >= al_wrap((off + 10n)))) &&
                    (
                      al_bool((al_at(key, al_wrap((off + 2n))) === 116n)) &&
                      (
                        al_bool((al_at(key, al_wrap((off + 3n))) === 99n)) &&
                        (
                          al_bool((al_at(key, al_wrap((off + 4n))) === 46n)) &&
                          (
                            al_bool((al_at(key, al_wrap((off + 5n))) === 108n)) &&
                            (
                              al_bool((al_at(key, al_wrap((off + 6n))) === 111n)) &&
                              (
                                al_bool((al_at(key, al_wrap((off + 7n))) === 97n)) &&
                                (
                                  al_bool((al_at(key, al_wrap((off + 8n))) === 100n)) &&
                                  al_bool((al_at(key, al_wrap((off + 9n))) === 58n))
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
            )
            : null
        )
        : null
    );
  }
}

/**
 * True when a stored pmap entry's dst type is safe to live across a call-level barrier without triggering
 * AIR MIR rule R1 (raw unboxed values in callee-saved GC-root registers at a call). `val`-typed entries
 * are GC-rooted; `b1`-typed predicate results are never placed in GC-root registers. Raw `i64`/`f64`/`ptr`
 * dst types are rejected: extending their SSA live range across a call would be the R1 violation itself.
 */
export function xaAirOptGvnEntrySafeAcrossCallP(ent: unknown): unknown {
  return (
    pairp(ent)
      ? (
        pairp(tail(ent))
          ? (() => {
            const ty = nth(1n, ent);
            return (al_equal(ty, "val") || al_equal(ty, "b1"));
          })()
          : null
      )
      : null
  );
}

/**
 * Iterator rebuilding a pmap on a GVN barrier, keeping only entries whose key is not memory-dependent and
 * whose stored dst type is safe to keep live across a call (`val`/`b1`). Raw `i64`/`f64`/`ptr` dst types
 * are dropped: extending their SSA live range across a safepoint would trigger AIR MIR rule R1.
 * Filters a GVN map to barrier-safe entries via unordered `map-fold` (zero `map-keys` sort).
 */
export function xaAirOptGvnFilterMap(src: unknown): unknown {
  return al_map_fold(((acc, k, ent) => {
    if (((!(ent === null)) &&
      al_truthy(xaAirOptGvnBarrierSafeKeyP(k)) &&
      al_truthy(xaAirOptGvnEntrySafeAcrossCallP(ent)))) {
      return xaAirOptPmapAdd(acc, k, ent);
    } else {
      return acc;
    }
  }), xaAirOptPmapEmpty(), src);
}

/** Replaces the full wipe on a call/safepoint GVN barrier: keeps call-safe pure `val`/`b1` keys (R1-safe). */
export function xaAirOptGvnFilterPure(pm: unknown): unknown {
  if ((al_len(al_vec_ref(pm, 0n)) === 0n)) {
    return pm;
  } else {
    return xaAirOptGvnAvOf(xaAirOptGvnAvSafe(pm));
  }
}

/**
 * GVN availability state: a persistent-LCA scalar map whose slot 3 carries the pmap of its barrier-safe entries
 * (xa-air-opt-gvn-safe-p), kept in step on every insert and join so a barrier swaps to it in O(1).
 */
export function xaAirOptGvnAvOf(spm: unknown): unknown {
  return [al_vec_ref(spm, 0n), al_vec_ref(spm, 1n), al_vec_ref(spm, 2n), spm];
}

/** The empty GVN availability state. */
export function xaAirOptGvnAvEmpty(): unknown {
  return xaAirOptGvnAvOf(xaAirOptPmapEmpty());
}

/** True when entry `ent` under `key` survives a GVN barrier (the same test as xa-air-opt-gvn-filter-keys). */
export function xaAirOptGvnSafeP(key: unknown, ent: unknown): unknown {
  return (
    (!(ent === null))
      ? (al_truthy(xaAirOptGvnBarrierSafeKeyP(key)) ? xaAirOptGvnEntrySafeAcrossCallP(ent) : null)
      : null
  );
}

/**
 * True when a GVN key may survive a barrier: not memory-dependent (xa-air-opt-gvn-key-mem-p) and not an arithmetic
 * key (`#` prefix), whose operands may be raw pointer bits that a moving GC invalidates.
 */
export function xaAirOptGvnBarrierSafeKeyP(key: unknown): unknown {
  return (
    al_bool((!al_truthy(xaAirOptGvnKeyMemP(key)))) &&
    al_bool((!al_truthy(xaAirOptGvnArithKeyP(key))))
  );
}

/** True for an arithmetic GVN key (xa-air-opt-gvn-arith-key), which its `#` prefix marks. */
export function xaAirOptGvnArithKeyP(key: unknown): unknown {
  return (stringp(key) && (al_bool((al_len(key) > 0n)) && al_bool((al_at(key, 0n) === 35n))));
}

/** Barrier-safe pmap of a GVN state (rebuilt by filtering when the state lacks slot 3). */
export function xaAirOptGvnAvSafe(av: unknown): unknown {
  const m = al_vec_ref(av, 0n);
  if ((al_len(av) > 3n)) {
    return al_vec_ref(av, 3n);
  } else if ((al_len(m) === 0n)) {
    return av;
  } else {
    return xaAirOptGvnFilterMap(m);
  }
}

/** Adds an entry the caller proved absent to a GVN state, mirroring it into the safe pmap when it survives barriers. */
export function xaAirOptGvnAvAdd(av: unknown, key: unknown, ent: unknown): unknown {
  const f = xaAirOptPmapAdd(av, key, ent);
  const s = xaAirOptGvnAvSafe(av);
  return [
    al_vec_ref(f, 0n),
    al_vec_ref(f, 1n),
    al_vec_ref(f, 2n),
    ((!(al_truthy(xaAirOptGvnSafeP(key, ent)))) ? s : (al_eq(al_vec_ref(s, 0n), al_vec_ref(av, 0n)) ? f : xaAirOptPmapAdd(s, key, ent)))
  ];
}

/** Inserts an entry into a GVN state only when its key is absent. */
export function xaAirOptGvnAvPut(av: unknown, key: unknown, ent: unknown): unknown {
  if ((al_vec_ref(av, 0n)).has(key)) {
    return av;
  } else {
    return xaAirOptGvnAvAdd(av, key, ent);
  }
}

/**
 * Joins two GVN states: the full maps intersect as before and the safe pmaps intersect alongside (reusing `f` directly
 * whenever both inputs are already barrier-safe, cutting AIR-H and pure AIR-L join work in half).
 */
export function xaAirOptGvnAvInter(a1: unknown, a2: unknown): unknown {
  const f = xaAirOptPmapInter(a1, a2);
  if (al_eq(f, a1)) {
    return a1;
  } else if (al_eq(f, a2)) {
    return a2;
  } else if ((al_vec_ref(f, 2n) === 0n)) {
    return xaAirOptGvnAvEmpty();
  } else {
    const s1 = xaAirOptGvnAvSafe(a1);
    const s2 = xaAirOptGvnAvSafe(a2);
    return [
      al_vec_ref(f, 0n),
      al_vec_ref(f, 1n),
      al_vec_ref(f, 2n),
      (
        (al_eq(al_vec_ref(s1, 0n), al_vec_ref(a1, 0n)) && al_eq(al_vec_ref(s2, 0n), al_vec_ref(a2, 0n)))
          ? f
          : xaAirOptPmapInter(s1, s2)
      )
    ];
  }
}

/**
 * Give only the unindexed, plain i64 sandbox load a canonical key. Ordinary GVN barriers
 * invalidate it (including raw stores that may alias TC), and joins require a common definition.
 */
export function xaAirOptGvnSandboxKey(args: unknown, attrs: unknown): unknown {
  const a = head(args);
  const b = head(tail(args));
  if (((attrs === null) &&
    (tail(tail(args)) === null) &&
    al_eq(xaAirVOpTag(a), sym("imm-type")) &&
    al_equal(xaAirVOpArg1(a), "i64") &&
    al_eq(xaAirVOpTag(b), sym("imm-sym")) &&
    al_equal(xaAirVOpArg1(b), "sandbox"))) {
    return "l.tc.load:sandbox";
  } else {
    return null;
  }
}

/**
 * Reuses an available definition or materializes a predicate whose outcome is known on this path. In a `cold`
 * block (`cold`) arithmetic entries (`#` keys) are neither reused nor recorded: reusing a hot-path value there would
 * stretch its live range over the hot path (often into a spill slot stored on every iteration) to save work that
 * rarely runs.
 */
// local
function xaAirOptGvnInsts(insts: readonly unknown[], i: bigint, n: bigint, av: unknown, cold: unknown, subst: unknown, tests: unknown, acc: unknown, chg: unknown, hi: unknown, valtbl: unknown, vctx: unknown, lb1: unknown): unknown {
  if ((i >= n)) {
    return [(al_truthy(chg) ? xaAirListToVec(reverse(acc)) : insts), av, subst, tests, chg, vctx, lb1];
  } else {
    const orig = al_vec_ref(insts, i);
    const ins = ((al_len(subst) === 0n) ? orig : xaAirOptSubstInst(orig, subst));
    const op0 = xaAirInstOp(ins);
    const op = (stringp(op0) ? op0 : al_str(op0));
    const sbLoad = (al_bool((!al_truthy(hi))) && al_equal(op, "l.tc.load"));
    const eligible = (al_truthy(sbLoad) ? sbLoad : xaAirOptGvnOpP(op, hi));
    const dsts = (al_truthy(eligible) ? xaAirInstDsts(ins) : null);
    const one = (pairp(dsts) && al_bool((tail(dsts) === null)));
    const vctx1 = (
      ((!(vctx === null)) &&
        al_truthy((() => {
          const n_2 = al_len(op);
          return (
            (al_bool((n_2 === 10n)) && al_bool((al_at(op, 2n) === 118n))) ||
            (
              (al_bool((n_2 === 8n)) && al_bool((al_at(op, 2n) === 114n))) ||
              (
                al_bool((n_2 === 5n)) &&
                (
                  al_bool((al_at(op, 2n) === 97n)) &&
                  (al_bool((al_at(op, 3n) === 110n)) && al_bool((al_len(nth(1n, vctx)) > 0n)))
                )
              )
            )
          );
        })()))
        ? (() => {
          const ds = (al_truthy(eligible) ? dsts : xaAirInstDsts(ins));
          if ((pairp(ds) && (tail(ds) === null))) {
            return xaAirOptGvnTrackVdef(
              op,
              xaAirInstArgs(ins),
              xaAirVDstName(head(ds)),
              xaAirInstFacts(ins),
              valtbl,
              vctx
            );
          } else {
            return vctx;
          }
        })()
        : vctx
    );
    const avM = al_vec_ref(av, 0n);
    const avNonempty = al_bool((al_len(avM) > 0n));
    const facts = (al_truthy(one) ? xaAirInstFacts(ins) : null);
    const attrs = ((al_truthy(one) || al_truthy(avNonempty)) ? xaAirInstAttrs(ins) : null);
    const iargs = (al_truthy(one) ? xaAirInstArgs(ins) : null);
    const key0 = (
      (al_truthy(one) &&
        ((facts === null) ||
          (!(al_truthy(xaAirOptTagsHasP(facts, "unique")) || al_truthy(xaAirOptTagsHasP(facts, "young"))))) &&
        (!al_truthy(xaAirOptGvnSpecialAttrsP(attrs))))
        ? (al_truthy(sbLoad) ? xaAirOptGvnSandboxKey(iargs, attrs) : (((vctx1 === null) || (al_len(nth(0n, vctx1)) === 0n)) ? xaAirOptGvnKey(op, iargs, attrs, hi, valtbl) : xaAirOptGvnKeyRef(op, iargs, attrs, hi, valtbl, nth(0n, vctx1))))
        : null
    );
    const key = ((al_truthy(cold) && al_truthy(xaAirOptGvnArithKeyP(key0))) ? null : key0);
    const subChg = (al_truthy(chg) ? chg : al_bool((!(al_eq(orig, ins)))));
    if ((key === null)) {
      const next = ((!al_truthy(avNonempty)) ? av : (al_equal(op, "h.arena.exit") ? xaAirOptGvnAvEmpty() : (((!al_truthy(hi)) && (attrs === null) && (al_equal(op, "l.store") || al_equal(op, "l.storex"))) ? xaAirOptGvnFilterStore(av, op, xaAirInstArgs(ins), valtbl) : (al_truthy(xaAirOptGvnBarrierP(op, attrs)) ? xaAirOptGvnOnBarrier(op, attrs, av, vctx1, valtbl) : av))));
      const nacc = (al_truthy(chg) ? cons(ins, acc) : (al_truthy(subChg) ? cons(ins, xaAirOptGvnPrefix(insts, 0n, i, null)) : null));
      return xaAirOptGvnInsts(insts, al_wrap((i + 1n)), n, next, cold, subst, tests, nacc, subChg, hi, valtbl, vctx1, xaAirOptGvnLb1Next(op, attrs, lb1));
    } else {
      const dst = head(dsts);
      const name = xaAirVDstName(dst);
      const hit = (al_truthy(avNonempty) ? (avM.get(key) ?? null) : null);
      const pred = (
        al_truthy(hi)
          ? (al_equal(op, "h.is") ? true : (al_equal(op, "h.null?") ? true : xaAirOptHFix2CmpP(op)))
          : xaAirOptLCmpOpP(op)
      );
      const vinfo = (
        ((!(vctx1 === null)) &&
          al_truthy(pred) &&
          (attrs === null) &&
          (al_len(op) === 4n) &&
          al_truthy((() => {
            const c2 = al_at(op, 2n);
            return (al_bool((c2 === 101n)) || al_bool((c2 === 110n)));
          })()) &&
          ((al_len(nth(1n, vctx1)) > 0n) || (al_len(nth(2n, vctx1)) > 0n)))
          ? xaAirOptGvnVpredInfo(op, iargs, attrs, vctx1)
          : null
      );
      const known0 = ((al_truthy(pred) && al_truthy(avNonempty)) ? nth(3n, (avM.get(("?" + key)) ?? null)) : null);
      const known = (
        ((known0 === null) && (!(vinfo === null)) && al_truthy(avNonempty))
          ? xaAirOptGvnVpredLookup(vinfo, avM)
          : known0
      );
      if (((!(known === null)) && (al_truthy(hi) || al_truthy(xaAirVTypeIsP(xaAirVDstType(dst), "b1"))))) {
        const src = xaAirInstSrc(ins);
        const truth = al_eq(known, sym("true"));
        const prefix = (al_truthy(chg) ? acc : xaAirOptGvnPrefix(insts, 0n, i, null));
        return xaAirOptGvnInsts(insts, al_wrap((i + 1n)), n, av, cold, subst, mapPut(tests, name, known), cons(
          (
            al_truthy(hi)
              ? xaAirOptHB1FoldInst(dsts, src, attrs, truth)
              : xaAirOptLB1FoldInst(dsts, src, attrs, truth)
          ),
          prefix
        ), true, hi, valtbl, vctx1, lb1);
      } else if ((pairp(hit) &&
        al_truthy(xaAirTypeEqP(xaAirVDstType(dst), nth(1n, hit))) &&
        (al_truthy(hi) || (!al_truthy(pred)) || lb1.has(head(hit))) &&
        ((facts === null) || al_equal(facts, nth(2n, hit))))) {
        return xaAirOptGvnInsts(insts, al_wrap((i + 1n)), n, av, cold, mapPut(subst, name, [sym("var"), head(hit)]), tests, (al_truthy(chg) ? acc : xaAirOptGvnPrefix(insts, 0n, i, null)), true, hi, valtbl, vctx1, lb1);
      } else {
        const nacc = (al_truthy(chg) ? cons(ins, acc) : (al_truthy(subChg) ? cons(ins, xaAirOptGvnPrefix(insts, 0n, i, null)) : null));
        const vctx2 = (
          (vinfo === null)
            ? vctx1
            : [nth(0n, vctx1), nth(1n, vctx1), nth(2n, vctx1), mapPut(nth(3n, vctx1), name, vinfo)]
        );
        return xaAirOptGvnInsts(insts, al_wrap((i + 1n)), n, ((hit === null) ? xaAirOptGvnAvAdd(av, key, xaAirOptGvnDef(dst, facts)) : av), cold, subst, (al_truthy(pred) ? mapPut(tests, name, key) : tests), nacc, subChg, hi, valtbl, vctx2, (((!al_truthy(hi)) && al_truthy(pred)) ? mapPut(lb1, name, true) : lb1));
      }
    }
  }
}

/** Applies branch outcome (and logical complement for proven-fixnum AIR-H comparisons) on just the corresponding edge. */
export function xaAirOptGvnInEdge(state: unknown, bname: unknown): unknown {
  const av = head(state);
  const br = tail(state);
  if (((!pairp(br)) || al_eq(head(br), sym("only")))) {
    return av;
  } else {
    const key = nth(0n, br);
    const truth = (al_equal(bname, nth(1n, br)) ? sym("true") : (al_equal(bname, nth(2n, br)) ? sym("false") : null));
    if ((truth === null)) {
      return av;
    } else {
      const def = ((al_vec_ref(av, 0n)).get(key) ?? null);
      const av1 = xaAirOptGvnAvPut(av, ("?" + key), [head(def), nth(1n, def), nth(2n, def), truth]);
      const nkey = xaAirOptGvnNegKey(key);
      const av2 = (
        (nkey === null)
          ? av1
          : (() => {
            const ndef = ((al_vec_ref(av, 0n)).get(nkey) ?? null);
            const origin = ((ndef === null) ? def : ndef);
            return xaAirOptGvnAvPut(av1, ("?" + nkey), [
              head(origin),
              nth(1n, origin),
              nth(2n, origin),
              (al_eq(truth, sym("true")) ? sym("false") : sym("true"))
            ]);
          })()
      );
      if (pairp(tail(tail(tail(br))))) {
        return xaAirOptGvnVpredEdge(av2, nth(3n, br), al_eq(truth, sym("true")));
      } else {
        return av2;
      }
    }
  }
}

/** Fast GVN join with dead-edge skipping enabled only after a branch fold (`has-dead-p`). */
// local
function xaAirOptGvnInOpt(preds: unknown, exitM: unknown, bname: unknown, hasDeadP: unknown): unknown {
  if ((!pairp(preds))) {
    return xaAirOptGvnAvEmpty();
  } else {
    const state = (exitM.get(head(preds)) ?? null);
    if ((state === null)) {
      return xaAirOptGvnAvEmpty();
    } else if ((tail(preds) === null)) {
      if ((tail(state) === null)) {
        return head(state);
      } else if ((al_truthy(hasDeadP) && al_truthy(xaAirOptGvnEdgeDeadP(state, bname)))) {
        return sym("dead");
      } else {
        return xaAirOptGvnInEdge(state, bname);
      }
    } else if (al_truthy(hasDeadP)) {
      return xaAirOptGvnInMulti(preds, exitM, bname);
    } else if (((!pairp(tail(state))) && (al_vec_ref(head(state), 2n) === 0n))) {
      return xaAirOptGvnAvEmpty();
    } else if ((!(al_truthy(xaAirOptGvnPredsOkP(tail(preds), exitM))))) {
      return xaAirOptGvnAvEmpty();
    } else {
      return xaAirOptGvnInRest(tail(preds), exitM, bname, xaAirOptGvnInEdge(state, bname));
    }
  }
}

/** Starts handler or loop-entry paths without facts not proven on each incoming edge; skips dead edges folded away in RPO. */
export function xaAirOptGvnIn(preds: unknown, exitM: unknown, bname: unknown): unknown {
  return xaAirOptGvnInOpt(preds, exitM, bname, true);
}

/** Describes a branch only if its defining test is still available after walking the block. */
export function xaAirOptGvnBranch(term: unknown, av: unknown, tests: unknown): unknown {
  if (((!(term === null)) &&
    al_equal(al_str(xaAirTermOp(term)), "br") &&
    (al_len(al_vec_ref(av, 0n)) > 0n))) {
    const args = xaAirTermArgs(term);
    const c = head(args);
    const name = (al_eq(xaAirVOpTag(c), sym("var")) ? xaAirVOpArg1(c) : null);
    const key = ((name === null) ? null : (tests.get(name) ?? null));
    const tn = xaAirVOpArg1(nth(1n, args));
    const fn = xaAirVOpArg1(nth(2n, args));
    if ((stringp(key) &&
      (!(al_equal(tn, fn))) &&
      al_equal(head(((al_vec_ref(av, 0n)).get(key) ?? null)), name))) {
      return [key, tn, fn];
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Folds a branch using its known predicate or collapses two identical edges. */
export function xaAirOptGvnTerm(term: unknown, av: unknown, tests: unknown): unknown {
  if (((!(term === null)) && al_equal(al_str(xaAirTermOp(term)), "br"))) {
    const args = xaAirTermArgs(term);
    const c = head(args);
    const name = (al_eq(xaAirVOpTag(c), sym("var")) ? xaAirVOpArg1(c) : null);
    const key = ((name === null) ? null : (tests.get(name) ?? null));
    const avM = al_vec_ref(av, 0n);
    const edge = ((stringp(key) && (al_len(avM) > 0n)) ? (avM.get(("?" + key)) ?? null) : null);
    const truth = (stringp(key) ? (al_equal(name, head(edge)) ? nth(3n, edge) : null) : key);
    const a = nth(1n, args);
    const b = nth(2n, args);
    if ((al_eq(truth, sym("true")) || al_equal(a, b))) {
      return xaAirMkTerm("jump", [a], xaAirTermSrc(term), xaAirTermAttrs(term));
    } else if (al_eq(truth, sym("false"))) {
      return xaAirMkTerm("jump", [b], xaAirTermSrc(term), xaAirTermAttrs(term));
    } else {
      return term;
    }
  } else {
    return term;
  }
}

/** True when a terminator names no successor block (`ret`, `trap`, tail calls): its block's exit state is never read. */
export function xaAirOptGvnNoSuccP(term: unknown): unknown {
  return ((term === null) ? true : xaAirOptGvnNoBlkrefP(xaAirTermArgs(term)));
}

/** True when no operand is a `blk-ref` or `sw-arm` CFG edge. */
export function xaAirOptGvnNoBlkrefP(args: unknown): unknown {
  if ((args === null)) {
    return true;
  } else if ((pairp(head(args)) &&
    (al_eq(head(head(args)), sym("blk-ref")) || al_eq(head(head(args)), sym("sw-arm"))))) {
    return null;
  } else {
    return xaAirOptGvnNoBlkrefP(tail(args));
  }
}

/**
 * Visits reachable blocks in RPO, keeping separate availability, copy, and predicate tables. An instruction-free
 * terminal (a shared trap or bare `ret`) cannot introduce a normal or exceptional successor. Rewrite any operands but
 * skip its potentially quadratic predecessor intersection, instruction walk, and unused exit-state insertion.
 */
// local
/** @unique edits: !map */
function xaAirOptGvnRpoOpt(rpo: unknown, blocks: readonly unknown[], predM: unknown, exitM: unknown, subst: unknown, tests: unknown, edits: ReadonlyMap<unknown, unknown>, cfgChg: unknown, hi: unknown, valtbl: unknown, hasHnd: unknown, vctx: unknown): unknown {
  if ((rpo === null)) {
    return [subst, edits, cfgChg, exitM, tests];
  } else {
    const b = head(rpo);
    const blk = al_vec_ref(blocks, b);
    const bname = xaAirBlkName(blk);
    const bparams = xaAirBlkParams(blk);
    const insts = xaAirBlkInsts(blk);
    const ni = al_len(insts);
    const term0 = xaAirBlkTerm(blk);
    const battrs = xaAirBlkAttrs(blk);
    if (((ni === 0n) && al_truthy(xaAirOptGvnNoSuccP(term0)))) {
      const nt = ((al_len(subst) === 0n) ? term0 : xaAirOptSubstTerm(term0, subst));
      return xaAirOptGvnRpoOpt(tail(rpo), blocks, predM, exitM, subst, tests, (al_eq(nt, term0) ? edits : mapPut(edits, b, xaAirMkBlk(b, bname, bparams, insts, nt, battrs))), cfgChg, hi, valtbl, hasHnd, vctx);
    } else {
      const preds = (
        ((b === 0n) || (al_truthy(hasHnd) && al_truthy(xaAirOptTagsHasP(battrs, "handler"))))
          ? null
          : (predM.get(b) ?? null)
      );
      const in_ = xaAirOptGvnInOpt(preds, exitM, bname, cfgChg);
      if (al_eq(in_, sym("dead"))) {
        const ni2 = ((al_len(subst) === 0n) ? insts : xaAirOptSubstInstsIfChanged(insts, 0n, ni, subst));
        const nt2 = ((al_len(subst) === 0n) ? term0 : xaAirOptSubstTerm(term0, subst));
        return xaAirOptGvnRpoOpt(tail(rpo), blocks, predM, mapPut(exitM, b, cons(xaAirOptGvnAvEmpty(), sym("dead"))), subst, tests, (
          (al_eq(ni2, insts) && al_eq(nt2, term0))
            ? edits
            : mapPut(edits, b, xaAirMkBlk(b, bname, bparams, ni2, nt2, battrs))
        ), cfgChg, hi, valtbl, hasHnd, vctx);
      } else {
        const ir = xaAirOptGvnInsts(insts, 0n, ni, in_, ((!al_truthy(hi)) ? xaAirOptTagsHasP(battrs, "cold") : null), subst, tests, null, null, hi, valtbl, vctx, new Map());
        const av = nth(1n, ir);
        const nsubst = nth(2n, ir);
        const ntests = nth(3n, ir);
        const nvctx = nth(5n, ir);
        const term = ((al_len(nsubst) === 0n) ? term0 : xaAirOptSubstTerm(term0, nsubst));
        const nterm = xaAirOptGvnTerm(term, av, ntests);
        const edP = al_or(nth(4n, ir), () => al_bool((!(al_eq(nterm, term0)))));
        const noS = xaAirOptGvnNoSuccP(nterm);
        const foldedJ = (
          al_bool((!al_truthy(noS))) &&
          (al_bool((!(al_eq(nterm, term)))) && al_equal(al_str(xaAirTermOp(nterm)), "jump"))
        );
        const br0 = (
          (al_truthy(noS) || al_truthy(foldedJ))
            ? null
            : xaAirOptGvnBranchEx(nterm, av, ntests, nth(6n, ir))
        );
        const br1 = (al_truthy(foldedJ) ? cons(sym("only"), xaAirVOpArg1(head(xaAirTermArgs(nterm)))) : (((br0 === null) || (nvctx === null) || (al_len(nth(3n, nvctx)) === 0n)) ? br0 : (() => {
          const vi = ((nth(3n, nvctx)).get(xaAirVOpArg1(head(xaAirTermArgs(nterm)))) ?? null);
          if ((vi === null)) {
            return br0;
          } else {
            return [nth(0n, br0), nth(1n, br0), nth(2n, br0), vi];
          }
        })()));
        return xaAirOptGvnRpoOpt(tail(rpo), blocks, predM, (al_truthy(noS) ? exitM : mapPut(exitM, b, cons(av, br1))), nsubst, ntests, (
          al_truthy(edP)
            ? mapPut(edits, b, xaAirMkBlk(b, bname, bparams, nth(0n, ir), nterm, battrs))
            : edits
        ), (al_truthy(cfgChg) ? cfgChg : al_bool((!(al_eq(nterm, term))))), hi, valtbl, hasHnd, nvctx);
      }
    }
  }
}

/** Compatibility wrapper running GVN RPO walk with handler checks enabled. */
export function xaAirOptGvnRpo(rpo: unknown, blocks: unknown, predM: unknown, exitM: unknown, subst: unknown, tests: unknown, edits: unknown, cfgChg: unknown, hi: unknown, valtbl: unknown): unknown {
  return xaAirOptGvnRpoOpt(rpo, blocks, predM, exitM, subst, tests, ((al_len(edits) === 0n) ? new Map() : xaAirCopyToUmap(mapKeys(edits), edits, new Map())), cfgChg, hi, valtbl, true, (al_truthy(hi) ? null : [new Map(), new Map(), new Map(), new Map()]));
}

/** In-place `!map` predecessor-edge builder for `xa-air-opt-gvn-preds-opt`; returns `nil` on `h.case`. */
// local
/** @unique preds: !map */
function xaAirOptGvnPredsU(rpo: unknown, blocks: readonly unknown[], blkidx: unknown, scanInstsP: unknown, b: bigint, targs: unknown, insts: unknown, i: bigint, ni: bigint, abArgs: unknown, preds: ReadonlyMap<unknown, unknown>): unknown {
  if (pairp(targs)) {
    const a = head(targs);
    const tag = (pairp(a) ? head(a) : null);
    const s = (al_eq(tag, sym("blk-ref")) ? (blkidx.get(nth(1n, a)) ?? null) : (al_eq(tag, sym("sw-arm")) ? (() => {
      const bref = nth(2n, a);
      if ((pairp(bref) && al_eq(head(bref), sym("blk-ref")))) {
        return (blkidx.get(nth(1n, bref)) ?? null);
      } else {
        return null;
      }
    })() : null));
    const prev = ((s === null) ? null : (preds.get(s) ?? null));
    const skip = (
      al_bool((s === null)) ||
      (al_eq(prev, sym("handler")) || (pairp(prev) && al_bool((head(prev) === b))))
    );
    return xaAirOptGvnPredsU(rpo, blocks, blkidx, scanInstsP, b, tail(targs), insts, i, ni, null, (al_truthy(skip) ? preds : mapPut(preds, s, cons(b, prev))));
  } else if (pairp(abArgs)) {
    const a = head(abArgs);
    const ref = (al_eq(xaAirVOpTag(a), sym("sw-arm")) ? nth(2n, a) : a);
    const s = (al_eq(xaAirVOpTag(ref), sym("blk-ref")) ? (blkidx.get(nth(1n, ref)) ?? null) : null);
    return xaAirOptGvnPredsU(rpo, blocks, blkidx, scanInstsP, b, null, insts, i, ni, tail(abArgs), ((s === null) ? preds : mapPut(preds, s, sym("handler"))));
  } else if ((i < ni)) {
    const ins = al_vec_ref(insts, i);
    const op = xaAirInstOp(ins);
    if ((al_equal(op, "h.case") || al_eq(op, sym("h.case")))) {
      return null;
    } else if ((al_equal(op, "h.catch.enter") || al_eq(op, sym("h.catch.enter")))) {
      return xaAirOptGvnPredsU(rpo, blocks, blkidx, scanInstsP, b, null, insts, al_wrap((i + 1n)), ni, xaAirInstArgs(ins), preds);
    } else {
      return xaAirOptGvnPredsU(rpo, blocks, blkidx, scanInstsP, b, null, insts, al_wrap((i + 1n)), ni, null, preds);
    }
  } else if ((rpo === null)) {
    return preds;
  } else {
    const nb = head(rpo);
    const blk = al_vec_ref(blocks, nb);
    const term = xaAirBlkTerm(blk);
    const is = (al_truthy(scanInstsP) ? xaAirBlkInsts(blk) : null);
    return xaAirOptGvnPredsU(tail(rpo), blocks, blkidx, scanInstsP, nb, ((term === null) ? null : xaAirTermArgs(term)), is, 0n, ((is === null) ? 0n : al_len(is)), null, preds);
  }
}

/** Builds predecessor lists from reachable blocks, skipping instruction scans when no handler/h.case is possible. */
export function xaAirOptGvnPredsOpt(rpo: unknown, blocks: unknown, blkidx: unknown, preds: unknown, scanInstsP: unknown): unknown {
  if ((preds === null)) {
    return null;
  } else {
    return xaAirOptGvnPredsU(rpo, blocks, blkidx, scanInstsP, 0n, null, null, 0n, 0n, null, ((al_len(preds) === 0n) ? new Map() : xaAirCopyToUmap(mapKeys(preds), preds, new Map())));
  }
}

/** Runs availability-driven GVN and branch folding; tracks `h.refine` / `vtag` predicates only when `vtrack-p` is true. */
// local
function xaAirOptGvnOptAuxV(blocks: unknown, blkidx: unknown, rrOpt: unknown, hi: unknown, valtbl: unknown, hasHnd: unknown, scanBodyP: unknown, vtrackP: unknown): unknown {
  const nb = al_len(blocks);
  if ((!(al_truthy(xaAirOptGvnCandsBlksP(blocks, 0n, nb, 0n, hi))))) {
    return [blocks, null, null, rrOpt, null];
  } else if (((nb === 1n) &&
    (!al_truthy(hi)) &&
    (!al_truthy(hasHnd)) &&
    (!al_truthy(scanBodyP)) &&
    al_truthy(xaAirOptGvnNoSuccP(xaAirBlkTerm(al_vec_ref(blocks, 0n)))))) {
    const blk = al_vec_ref(blocks, 0n);
    const insts = xaAirBlkInsts(blk);
    const term0 = xaAirBlkTerm(blk);
    const battrs = xaAirBlkAttrs(blk);
    const ir = xaAirOptGvnInsts(insts, 0n, al_len(insts), xaAirOptGvnAvEmpty(), xaAirOptTagsHasP(battrs, "cold"), new Map(), new Map(), null, null, null, valtbl, (al_truthy(vtrackP) ? [new Map(), new Map(), new Map(), new Map()] : null), new Map());
    const nsubst = nth(2n, ir);
    const term = ((al_len(nsubst) === 0n) ? term0 : xaAirOptSubstTerm(term0, nsubst));
    if ((al_truthy(nth(4n, ir)) || (!(al_eq(term, term0))))) {
      return [
        [xaAirMkBlk(0n, xaAirBlkName(blk), xaAirBlkParams(blk), nth(0n, ir), term, battrs)],
        true,
        null,
        rrOpt,
        null
      ];
    } else {
      return [blocks, null, null, rrOpt, null];
    }
  } else {
    const rrIn = ((rrOpt === null) ? xaAirOptBlksRpoOpt(blocks, blkidx, hasHnd) : rrOpt);
    const rpo = head(rrIn);
    const predM = xaAirOptGvnPredsOpt(rpo, blocks, blkidx, new Map(), (al_truthy(hi) ? hi : (al_truthy(hasHnd) ? hasHnd : scanBodyP)));
    if ((predM === null)) {
      return [blocks, null, null, rrIn, null];
    } else {
      const rr = xaAirOptGvnRpoOpt(rpo, blocks, predM, new Map(), new Map(), new Map(), new Map(), null, hi, valtbl, hasHnd, (al_truthy(vtrackP) ? [new Map(), new Map(), new Map(), new Map()] : null));
      const subst = nth(0n, rr);
      const edits = nth(1n, rr);
      const aux = [nth(3n, rr), nth(4n, rr), predM, rrIn, nth(2n, rr)];
      if ((al_len(edits) === 0n)) {
        return [blocks, null, null, rrIn, aux];
      } else {
        const merged = xaAirOptHMergeBlks(blocks, 0n, nb, edits, null);
        const allVis = al_bool((xaListLen(rpo) === nb));
        const cfgChg = nth(2n, rr);
        return [
          (
            ((al_len(subst) === 0n) || al_truthy(allVis))
              ? merged
              : xaAirOptApplySubstBlks(merged, 0n, nb, subst, null)
          ),
          true,
          cfgChg,
          (al_truthy(cfgChg) ? null : rrIn),
          aux
        ];
      }
    }
  }
}

/**
 * Runs availability-driven GVN and branch folding with precomputed has-hnd and scan-body-p; returns (blocks changed
 * cfg-changed rpo-pair aux), preserving any RPO rebuilt here when edges did not change.
 */
export function xaAirOptGvnOptAux(blocks: unknown, blkidx: unknown, rrOpt: unknown, hi: unknown, valtbl: unknown, hasHnd: unknown, scanBodyP: unknown): unknown {
  return xaAirOptGvnOptAuxV(blocks, blkidx, rrOpt, hi, valtbl, hasHnd, scanBodyP, al_bool((!al_truthy(hi))));
}

/**
 * Runs availability-driven GVN and branch folding with precomputed has-hnd and scan-body-p;
 * returns (blocks changed cfg-changed rpo-pair) preserving any RPO rebuilt here when edges did not change.
 */
export function xaAirOptGvnOpt(blocks: unknown, blkidx: unknown, rrOpt: unknown, hi: unknown, valtbl: unknown, hasHnd: unknown, scanBodyP: unknown): unknown {
  const r = xaAirOptGvnOptAux(blocks, blkidx, rrOpt, hi, valtbl, hasHnd, scanBodyP);
  return [nth(0n, r), nth(1n, r), nth(2n, r), nth(3n, r)];
}

/**
 * Jump threading over GVN facts (AIR-H and AIR-L)
 * A join instruction can be bypassed only when it is pure and non-trapping: zero effects, zero op flags (rejecting
 * loads, stores, volatiles, fences, calls, traps, and divs), not `l.load.imm`, not protected, no explicit effects.
 */
export function xaAirOptJtPureInstsP(insts: unknown, i: unknown, n: unknown, hi: unknown): unknown {
  if ((i >= n)) {
    return true;
  } else {
    const ins = al_vec_ref(insts, i);
    const op0 = xaAirInstOp(ins);
    const op = (stringp(op0) ? op0 : al_str(op0));
    const attrs = xaAirInstAttrs(ins);
    const info = xaAirOpInfo(op);
    if (((!(info === null)) &&
      (!(al_equal(op, "l.load.imm"))) &&
      (al_truthy(hi) || (al_equal(nth(0n, info), "l") && (xaAirInstFacts(ins) === null))) &&
      (((nth(4n, info) === 0n) && (nth(5n, info) === 0n)) ||
        (al_truthy(hi) && al_truthy(xaAirOptHFix2CmpP(op)) && al_truthy(xaAirOptHBothFixAttrsP(attrs)))) &&
      (!al_truthy(xaAirOptProtectedOpP(op))) &&
      (!al_truthy(xaAirOptGvnSpecialAttrsP(attrs))))) {
      return xaAirOptJtPureInstsP(insts, al_wrap((i + 1n)), n, hi);
    } else {
      return null;
    }
  }
}

/**
 * Returns (cond-name t-ref f-ref) when a block is a bypassable two-way join: not a handler or a loop header, at most
 * `lim` pure non-trapping instructions, and a `br` on a var between two distinct blk-refs not naming the block itself.
 */
export function xaAirOptJtCand(blk: unknown, lim: bigint, hi: unknown): unknown {
  const term = xaAirBlkTerm(blk);
  const insts = xaAirBlkInsts(blk);
  const battrs = xaAirBlkAttrs(blk);
  const bname = xaAirBlkName(blk);
  if (((!(term === null)) &&
    al_equal(al_str(xaAirTermOp(term)), "br") &&
    (al_len(insts) <= lim) &&
    (!(al_truthy(xaAirOptTagsHasP(battrs, "handler")))) &&
    (!(al_truthy(xaAirOptTagsHasP(battrs, "loop-header")))))) {
    const targs = xaAirTermArgs(term);
    const c = nth(0n, targs);
    const tr = nth(1n, targs);
    const fr = nth(2n, targs);
    if ((al_eq(xaAirVOpTag(c), sym("var")) &&
      al_eq(xaAirVOpTag(tr), sym("blk-ref")) &&
      al_eq(xaAirVOpTag(fr), sym("blk-ref")) &&
      (!(al_equal(xaAirVOpArg1(tr), xaAirVOpArg1(fr)))) &&
      (!(al_equal(xaAirVOpArg1(tr), bname))) &&
      (!(al_equal(xaAirVOpArg1(fr), bname))) &&
      al_truthy(xaAirOptJtPureInstsP(insts, 0n, al_len(insts), hi)))) {
      return [xaAirVOpArg1(c), tr, fr];
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/**
 * Lists non-entry candidate joins: up to eight pure instructions at AIR-H, or up to four pure instructions at AIR-L.
 * Reject CFG backedges even without a loop-header attr: incoming args and GVN facts can refer to a prior
 * execution of the join, but the edge evaluator keys both executions by the same SSA names.
 */
export function xaAirOptJtFindCands(blocks: unknown, b: unknown, nb: unknown, predM: unknown, rpoNum: unknown, hi: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return acc;
  } else {
    const blk = al_vec_ref(blocks, b);
    const lim = (al_truthy(hi) ? 8n : 4n);
    const ps = (((b > 0n) && (al_len(xaAirBlkInsts(blk)) <= lim)) ? (predM.get(b) ?? null) : null);
    const cand = (
      (pairp(ps) &&
        pairp(tail(ps)) &&
        (!(al_truthy(xaAirOptHHasBackedgeP(ps, xaAirOptRnGet(rpoNum, b), rpoNum)))))
        ? xaAirOptJtCand(blk, lim, hi)
        : null
    );
    return xaAirOptJtFindCands(blocks, al_wrap((b + 1n)), nb, predM, rpoNum, hi, ((cand === null) ? acc : cons(cons(b, cand), acc)));
  }
}

/** Low three bits (the tag) of an integer word, BigInt-safe so an out-of-range constant can never reach `fxand`. */
export function xaAirOptJtLow3(n: unknown): unknown {
  if (al_truthy(xaAirLFixnumFits(n))) {
    return (n & 7n);
  } else {
    const r = al_mod(n, 8n);
    if ((r < 0n)) {
      return (r + 8n);
    } else {
      return r;
    }
  }
}

/**
 * Value info used by threading evaluation: ('b . n) exact word bits (always fixnum-sized), ('t . k) known low-3-bit
 * tag, or nil. Reads an immediate as a raw i64 (`raw`, AIR-L ops) or as a tagged fixnum (AIR-H ops and h.const);
 * a fixnum outside +-2^57 has a tagged word beyond the fixnum range, so it yields only its tag 0.
 */
export function xaAirOptJtImmInfo(o: unknown, raw: unknown): unknown {
  const tg = xaAirVOpTag(o);
  if (al_eq(tg, sym("imm-i"))) {
    const n = xaAirVOpArg1(o);
    if ((!(numberp(n) && (!f64p(n)) && al_truthy(xaAirLFixnumFits(n))))) {
      return null;
    } else if (al_truthy(raw)) {
      return cons(sym("b"), n);
    } else if (((n >= -144115188075855872n) && (n <= 144115188075855871n))) {
      return cons(sym("b"), (n * 8n));
    } else {
      return cons(true, 0n);
    }
  } else if (al_eq(tg, sym("imm-nil"))) {
    return cons(sym("b"), 7n);
  } else if ((al_eq(tg, sym("imm-t")) || al_eq(tg, sym("imm-sym")))) {
    return xaAirOptJtFactsInfo([["kind", "symbol"]]);
  } else {
    return null;
  }
}

/** Derives value info from a fact list (fix, tag or kind facts); a tag-7 value is exactly nil. */
export function xaAirOptJtFactsInfo(flist: unknown): unknown {
  const tg = xaAirOptHFactsKnownTag(flist);
  if ((tg === 7n)) {
    return cons(sym("b"), 7n);
  } else if ((tg >= 0n)) {
    return cons(true, tg);
  } else {
    return null;
  }
}

/** Value info proven by a val-producing definition: constants, pointer tagging, fixnum words, or its facts. */
export function xaAirOptJtDefInfo(ins: unknown): unknown {
  const op0 = xaAirInstOp(ins);
  const op = (stringp(op0) ? op0 : al_str(op0));
  const args = xaAirInstArgs(ins);
  if ((al_equal(op, "h.const") && pairp(args))) {
    const ci = xaAirOptJtImmInfo(head(args), null);
    if ((ci === null)) {
      return xaAirOptJtFactsInfo(xaAirInstFacts(ins));
    } else {
      return ci;
    }
  } else if ((al_equal(op, "l.tag") &&
    pairp(args) &&
    pairp(tail(args)) &&
    al_eq(xaAirVOpTag(nth(1n, args)), sym("imm-i")))) {
    const tg = xaAirVOpArg1(nth(1n, args));
    if ((!(numberp(tg) && (tg >= 0n) && (tg <= 6n)))) {
      return null;
    } else {
      return cons(true, tg);
    }
  } else if (al_equal(op, "l.fix.word")) {
    return cons(true, 0n);
  } else {
    return xaAirOptJtFactsInfo(xaAirInstFacts(ins));
  }
}

/** Records value info for val block parameters carrying fix/tag/kind facts. */
export function xaAirOptJtParamInfo(params: unknown, cst: unknown): unknown {
  if ((params === null)) {
    return cst;
  } else {
    const p = head(params);
    const inf = (al_equal(al_str(xaAirVParamType(p)), "val") ? xaAirOptJtFactsInfo(xaAirVParamFacts(p)) : null);
    return xaAirOptJtParamInfo(tail(params), ((inf === null) ? cst : mapPut(cst, xaAirVParamName(p), inf)));
  }
}

/** Records value info for every single-destination val or constant i64 definition in a block's instructions. */
export function xaAirOptJtInstInfo(insts: unknown, i: unknown, n: unknown, cst: unknown): unknown {
  if ((i >= n)) {
    return cst;
  } else {
    const ins = al_vec_ref(insts, i);
    const dsts = xaAirInstDsts(ins);
    const dty = ((pairp(dsts) && (tail(dsts) === null)) ? al_str(xaAirVDstType(head(dsts))) : "");
    const inf = (al_equal(dty, "val") ? xaAirOptJtDefInfo(ins) : ((al_equal(dty, "i64") &&
      al_equal(al_str(xaAirInstOp(ins)), "l.add") &&
      pairp(xaAirInstArgs(ins)) &&
      pairp(tail(xaAirInstArgs(ins))) &&
      al_equal(nth(1n, xaAirInstArgs(ins)), [sym("imm-i"), 0n])) ? xaAirOptJtImmInfo(head(xaAirInstArgs(ins)), true) : null));
    return xaAirOptJtInstInfo(insts, al_wrap((i + 1n)), n, ((inf === null) ? cst : mapPut(cst, xaAirVDstName(head(dsts)), inf)));
  }
}

/** Records value info for one block's parameters and instructions unless the block was already scanned. */
export function xaAirOptJtScanBlk(blocks: unknown, b: unknown, cst: unknown): unknown {
  if ((!((cst.get(b) ?? null) === null))) {
    return cst;
  } else {
    const blk = al_vec_ref(blocks, b);
    const c1 = xaAirOptJtParamInfo(xaAirBlkParams(blk), mapPut(cst, b, true));
    const insts = xaAirBlkInsts(blk);
    return xaAirOptJtInstInfo(insts, 0n, al_len(insts), c1);
  }
}

/** Records value info for a list of block ids. */
export function xaAirOptJtScanBlks(blocks: unknown, bs: unknown, cst: unknown): unknown {
  if ((!pairp(bs))) {
    return cst;
  } else {
    return xaAirOptJtScanBlks(blocks, tail(bs), xaAirOptJtScanBlk(blocks, head(bs), cst));
  }
}

/**
 * Builds the name -> value-info map from candidate joins and their predecessors only (where edge constants are
 * defined), keeping the threader linear in the size of the candidate neighbourhoods for both AIR-H and AIR-L.
 */
export function xaAirOptJtConstScan(cands: unknown, blocks: unknown, predM: unknown, cst: unknown): unknown {
  if ((cands === null)) {
    return cst;
  } else {
    const b = head(head(cands));
    return xaAirOptJtConstScan(tail(cands), blocks, predM, xaAirOptJtScanBlks(blocks, (predM.get(b) ?? null), xaAirOptJtScanBlk(blocks, b, cst)));
  }
}

/**
 * Resolves an operand to value info: evaluated join results first, then scanned definitions, declared facts, and
 * immediates. `cst` is (info-map . valtbl).
 */
export function xaAirOptJtInfo(o: unknown, raw: unknown, kap: unknown, cst: unknown): unknown {
  if (al_eq(xaAirVOpTag(o), sym("var"))) {
    const nm = xaAirVOpArg1(o);
    const k = xaAirOptJtAget(kap, nm);
    if ((!(k === null))) {
      return k;
    } else {
      const c = (head(cst).get(nm) ?? null);
      if ((c === null)) {
        return xaAirOptJtValFactsInfo(nm, tail(cst));
      } else {
        return c;
      }
    }
  } else {
    return xaAirOptJtImmInfo(o, raw);
  }
}

/** Value info from the declared facts of a val-typed SSA name, or nil for any other type. */
export function xaAirOptJtValFactsInfo(nm: unknown, valtbl: unknown): unknown {
  const e = xaAirVValEntry(nm, valtbl);
  if ((pairp(e) && al_truthy(xaAirVTypeIsP(nth(1n, e), "val")))) {
    return xaAirOptJtFactsInfo(nth(2n, e));
  } else {
    return null;
  }
}

/** Wraps a boolean as exact b1 value info. */
export function xaAirOptJtB1(v: unknown): unknown {
  return cons(sym("b"), (al_truthy(v) ? 1n : 0n));
}

/** Equality (`eqp`) or inequality of two operands: same var, two exact words, or a word whose tag rules out the other. */
export function xaAirOptJtEqInfo(eqp: unknown, a0: unknown, a1: unknown, a: unknown, b: unknown): unknown {
  const same = ((al_eq(xaAirVOpTag(a0), sym("var")) &&
    al_eq(xaAirVOpTag(a1), sym("var")) &&
    al_equal(xaAirVOpArg1(a0), xaAirVOpArg1(a1))) ? sym("yes") : (((a === null) || (b === null)) ? null : ((al_eq(head(a), sym("b")) && al_eq(head(b), sym("b"))) ? ((tail(a) === tail(b)) ? sym("yes") : sym("no")) : ((al_eq(head(a), sym("b")) && al_eq(head(b), true)) ? ((xaAirOptJtLow3(tail(a)) === tail(b)) ? null : sym("no")) : ((al_eq(head(a), true) && al_eq(head(b), sym("b"))) ? ((xaAirOptJtLow3(tail(b)) === tail(a)) ? null : sym("no")) : ((!(tail(a) === tail(b))) ? sym("no") : null))))));
  if ((same === null)) {
    return null;
  } else {
    return xaAirOptJtB1((al_truthy(eqp) ? al_eq(same, sym("yes")) : al_eq(same, sym("no"))));
  }
}

/** Bitwise and of two infos: fixnum-sized exact words fold, and masking a word with 7 yields its tag. */
export function xaAirOptJtAndInfo(a: unknown, b: unknown): unknown {
  if ((al_eq(head(a), sym("b")) && al_eq(head(b), sym("b")))) {
    if ((al_truthy(xaAirLFixnumFits(tail(a))) && al_truthy(xaAirLFixnumFits(tail(b))))) {
      return cons(sym("b"), (tail(a) & tail(b)));
    } else if ((tail(b) === 7n)) {
      return cons(sym("b"), xaAirOptJtLow3(tail(a)));
    } else if ((tail(a) === 7n)) {
      return cons(sym("b"), xaAirOptJtLow3(tail(b)));
    } else {
      return null;
    }
  } else if ((al_eq(head(a), true) && al_eq(head(b), sym("b")) && (tail(b) === 7n))) {
    return cons(sym("b"), tail(a));
  } else if ((al_eq(head(a), sym("b")) && al_eq(head(b), true) && (tail(a) === 7n))) {
    return cons(sym("b"), tail(b));
  } else {
    return null;
  }
}

/** Folds `h.is kind x` from x's value info through the AIR-H fact satisfaction and disjointness rules. */
export function xaAirOptJtIsInfo(kind: unknown, x: unknown): unknown {
  if ((x === null)) {
    return null;
  } else {
    const tg = (al_eq(head(x), sym("b")) ? xaAirOptJtLow3(tail(x)) : tail(x));
    const f = ((tg === 0n) ? "fix" : ["tag", tg]);
    if (al_truthy(xaAirOptHFactSatisfyP(f, kind))) {
      return xaAirOptJtB1(true);
    } else if (al_truthy(xaAirOptHFactDisjointP(f, kind))) {
      return xaAirOptJtB1(null);
    } else {
      return null;
    }
  }
}

/**
 * Evaluates one pure join instruction (operands already parameter-substituted) to value info, or nil when unknown.
 * `dty` is the result type and `oty` the operand type of a raw AIR-L op: arithmetic, masking and ordered comparisons
 * are evaluated only at i64, since narrower integer types wrap, and exact-word equality only on i64, val or ptr words.
 * `l.fix.word` clears the low three bits (as both backends do).
 */
export function xaAirOptJtEvalOp(op: unknown, args: unknown, kap: unknown, cst: unknown, dty: unknown, oty: unknown): unknown {
  const raw = (al_bool((al_len(op) > 1n)) && al_bool((al_at(op, 0n) === 108n)));
  const a0 = (pairp(args) ? head(args) : null);
  const a1 = ((pairp(args) && pairp(tail(args))) ? nth(1n, args) : null);
  const a = ((a0 === null) ? null : xaAirOptJtInfo(a0, raw, kap, cst));
  const b = ((a1 === null) ? null : xaAirOptJtInfo(a1, raw, kap, cst));
  if (al_equal(op, "h.const")) {
    return a;
  } else if (al_equal(op, "l.val.bits")) {
    if (al_eq(xaAirVOpTag(a0), sym("var"))) {
      return a;
    } else {
      return null;
    }
  } else if (al_equal(op, "l.fix.word")) {
    if ((pairp(a) && al_eq(head(a), sym("b")))) {
      return cons(sym("b"), (tail(a) - xaAirOptJtLow3(tail(a))));
    } else {
      return cons(true, 0n);
    }
  } else if (al_equal(op, "h.null?")) {
    if ((a === null)) {
      return null;
    } else if (al_eq(head(a), sym("b"))) {
      return xaAirOptJtB1(al_bool((tail(a) === 7n)));
    } else {
      return xaAirOptJtB1(al_bool((tail(a) === 7n)));
    }
  } else if (al_equal(op, "h.is")) {
    if (al_eq(xaAirVOpTag(a0), sym("imm-kind"))) {
      return xaAirOptJtIsInfo(xaAirVOpArg1(a0), b);
    } else {
      return null;
    }
  } else if ((al_equal(op, "h.eq") || al_equal(op, "h.ne"))) {
    return xaAirOptJtEqInfo(al_equal(op, "h.eq"), a0, a1, a, b);
  } else if ((al_equal(op, "l.eq") || al_equal(op, "l.ne"))) {
    const ok = al_or(
      xaAirVTypeIsP(oty, "i64"),
      () => al_or(xaAirVTypeIsP(oty, "val"), () => xaAirVTypeIsP(oty, "ptr"))
    );
    return xaAirOptJtEqInfo(al_equal(op, "l.eq"), a0, a1, (al_truthy(ok) ? a : null), (al_truthy(ok) ? b : null));
  } else if (((a === null) || (b === null))) {
    return null;
  } else if (al_equal(op, "l.and")) {
    if (al_truthy(xaAirVTypeIsP(dty, "i64"))) {
      return xaAirOptJtAndInfo(a, b);
    } else {
      return null;
    }
  } else if ((!(al_eq(head(a), sym("b")) && al_eq(head(b), sym("b"))))) {
    return null;
  } else if (al_truthy(xaAirOptLCmpOpP(op))) {
    if (al_truthy(xaAirVTypeIsP(oty, "i64"))) {
      return xaAirOptJtB1(tail(xaAirOptLEvalCmp(op, tail(a), tail(b))));
    } else {
      return null;
    }
  } else if (al_truthy(xaAirOptLBinOpP(op))) {
    if (al_truthy(xaAirVTypeIsP(dty, "i64"))) {
      const r = xaAirOptLEvalBin(op, tail(a), tail(b));
      if (((!(r === null)) && al_truthy(xaAirLFixnumFits(tail(r))))) {
        return cons(sym("b"), tail(r));
      } else {
        return null;
      }
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Type of the first SSA var among an instruction's operands, or nil when it has none. */
export function xaAirOptJtOpndTy(args: unknown, valtbl: unknown): unknown {
  if ((args === null)) {
    return null;
  } else if (al_eq(xaAirVOpTag(head(args)), sym("var"))) {
    return xaAirVValType(xaAirVOpArg1(head(args)), valtbl);
  } else {
    return xaAirOptJtOpndTy(tail(args), valtbl);
  }
}

/** Looks up a name in a small association list of (name . value) bindings, or nil. */
export function xaAirOptJtAget(al: unknown, nm: unknown): unknown {
  if ((al === null)) {
    return null;
  } else if (al_equal(head(head(al)), nm)) {
    return tail(head(al));
  } else {
    return xaAirOptJtAget(tail(al), nm);
  }
}

/** Tests whether an operand list mentions a var bound in `sig`. */
export function xaAirOptJtArgsBoundP(args: unknown, sig: unknown): unknown {
  if ((args === null)) {
    return null;
  } else if ((al_eq(xaAirVOpTag(head(args)), sym("var")) &&
    (!(xaAirOptJtAget(sig, xaAirVOpArg1(head(args))) === null)))) {
    return true;
  } else {
    return xaAirOptJtArgsBoundP(tail(args), sig);
  }
}

/** Substitutes join parameters (and earlier reused join results) in an operand list, keeping it when none applies. */
export function xaAirOptJtSubstArgs(args: unknown, sig: unknown): unknown {
  if (((sig === null) || (!(al_truthy(xaAirOptJtArgsBoundP(args, sig)))))) {
    return args;
  } else {
    return xaAirOptJtSubstArgsLoop(args, sig, null);
  }
}

/** Rebuilds an operand list with `sig` bindings applied. */
export function xaAirOptJtSubstArgsLoop(args: unknown, sig: unknown, acc: unknown): unknown {
  if ((args === null)) {
    return reverse(acc);
  } else {
    const a = head(args);
    const r = (al_eq(xaAirVOpTag(a), sym("var")) ? xaAirOptJtAget(sig, xaAirVOpArg1(a)) : null);
    return xaAirOptJtSubstArgsLoop(tail(args), sig, cons(((r === null) ? a : r), acc));
  }
}

/** Truth of GVN predicate `key` (or its logical complement) on the edge from a predecessor with exit state `st` into `bname`. */
export function xaAirOptJtKeyTruth(st: unknown, bname: unknown, key: unknown): unknown {
  const e = ((al_vec_ref(head(st), 0n)).get(("?" + key)) ?? null);
  const tr = (pairp(e) ? nth(3n, e) : null);
  const br = tail(st);
  if ((!(tr === null))) {
    return tr;
  } else if (((!pairp(br)) || al_eq(head(br), sym("only")) || al_equal(nth(1n, br), nth(2n, br)))) {
    return null;
  } else if (al_equal(nth(0n, br), key)) {
    if (al_equal(bname, nth(1n, br))) {
      return sym("true");
    } else if (al_equal(bname, nth(2n, br))) {
      return sym("false");
    } else {
      return null;
    }
  } else {
    const nk = xaAirOptGvnNegKey(key);
    if (((!(nk === null)) && al_equal(nth(0n, br), nk))) {
      if (al_equal(bname, nth(1n, br))) {
        return sym("false");
      } else if (al_equal(bname, nth(2n, br))) {
        return sym("true");
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

/**
 * Evaluates a join block's instructions along one edge: exact infos where computable, else GVN predicate truths and
 * available equivalent values from the predecessor's exit state `st`. `sig` and `kap` are association lists.
 * Returns (sig . kap).
 */
export function xaAirOptJtEvalInsts(insts: unknown, i: unknown, n: unknown, sig: unknown, kap: unknown, st: unknown, bname: unknown, hi: unknown, valtbl: unknown, cst: unknown): unknown {
  if ((i >= n)) {
    return cons(sig, kap);
  } else {
    const ins = al_vec_ref(insts, i);
    const op0 = xaAirInstOp(ins);
    const op = (stringp(op0) ? op0 : al_str(op0));
    const dsts = xaAirInstDsts(ins);
    const d0 = ((pairp(dsts) && (tail(dsts) === null)) ? xaAirVDstName(head(dsts)) : null);
    const args0 = xaAirInstArgs(ins);
    const args = xaAirOptJtSubstArgs(args0, sig);
    const rawP = (al_bool((al_len(op) > 1n)) && al_bool((al_at(op, 0n) === 108n)));
    const info = (
      (d0 === null)
        ? null
        : xaAirOptJtEvalOp(op, args, kap, cst, (al_truthy(rawP) ? xaAirVDstType(head(dsts)) : null), (al_truthy(rawP) ? xaAirOptJtOpndTy(args0, valtbl) : null))
    );
    const key = (
      (stringp(d0) && al_truthy(xaAirOptGvnOpP(op, hi)))
        ? xaAirOptGvnKey(op, args, xaAirInstAttrs(ins), hi, valtbl)
        : null
    );
    const tr = ((key === null) ? null : xaAirOptJtKeyTruth(st, bname, key));
    const hit = ((key === null) ? null : ((al_vec_ref(head(st), 0n)).get(key) ?? null));
    return xaAirOptJtEvalInsts(insts, al_wrap((i + 1n)), n, (pairp(hit) ? cons(cons(d0, [sym("var"), head(hit)]), sig) : sig), (((!(info === null)) && pairp(hit)) ? cons(cons(d0, info), cons(cons(head(hit), info), kap)) : ((!(info === null)) ? cons(cons(d0, info), kap) : (al_eq(tr, sym("true")) ? cons(cons(d0, xaAirOptJtB1(true)), kap) : (al_eq(tr, sym("false")) ? cons(cons(d0, xaAirOptJtB1(null)), kap) : kap)))), st, bname, hi, valtbl, cst);
  }
}

/**
 * Decides a join's branch condition on one edge: exact evaluated info, else the GVN predicate truth of the
 * (substituted) condition on the edge. Returns 'true, 'false or nil.
 */
export function xaAirOptJtCondTruth(c: unknown, sig: unknown, kap: unknown, tests: unknown, st: unknown, bname: unknown, cst: unknown): unknown {
  const r = xaAirOptJtAget(sig, c);
  const cop = ((r === null) ? [sym("var"), c] : r);
  const inf = xaAirOptJtInfo(cop, true, kap, cst);
  if ((pairp(inf) && al_eq(head(inf), sym("b")) && (tail(inf) === 0n))) {
    return sym("false");
  } else if ((pairp(inf) && al_eq(head(inf), sym("b")) && (tail(inf) === 1n))) {
    return sym("true");
  } else if ((!(al_eq(xaAirVOpTag(cop), sym("var"))))) {
    return null;
  } else {
    const tk = (tests.get(xaAirVOpArg1(cop)) ?? null);
    if (stringp(tk)) {
      return xaAirOptJtKeyTruth(st, bname, tk);
    } else if ((al_eq(tk, sym("true")) || al_eq(tk, sym("false")))) {
      return tk;
    } else {
      return null;
    }
  }
}

/** Returns a predecessor terminator's single blk-ref to block `bname` (jump or br only), or nil. */
export function xaAirOptJtEdgeRef(pblk: unknown, bname: unknown): unknown {
  const term = xaAirBlkTerm(pblk);
  if ((term === null)) {
    return null;
  } else {
    const top = al_str(xaAirTermOp(term));
    if ((!(al_equal(top, "jump") || al_equal(top, "br")))) {
      return null;
    } else {
      return xaAirOptJtEdgeRefLoop(xaAirTermArgs(term), bname, null, 0n);
    }
  }
}

/** Scans terminator operands for blk-refs to `bname`, returning the ref only when there is exactly one. */
export function xaAirOptJtEdgeRefLoop(args: unknown, bname: unknown, found: unknown, cnt: bigint): unknown {
  if ((args === null)) {
    if ((cnt === 1n)) {
      return found;
    } else {
      return null;
    }
  } else if ((al_eq(xaAirVOpTag(head(args)), sym("blk-ref")) && al_equal(xaAirVOpArg1(head(args)), bname))) {
    return xaAirOptJtEdgeRefLoop(tail(args), bname, head(args), al_wrap((cnt + 1n)));
  } else {
    return xaAirOptJtEdgeRefLoop(tail(args), bname, found, cnt);
  }
}

/** Binds join parameter names to a predecessor's edge arguments as an association list. */
export function xaAirOptJtBindParams(params: unknown, args: unknown, sig: unknown): unknown {
  if (((params === null) || (args === null))) {
    return sig;
  } else {
    return xaAirOptJtBindParams(tail(params), tail(args), cons(cons(xaAirVParamName(head(params)), head(args)), sig));
  }
}

/**
 * Decides one predecessor edge into candidate `cand` = (b c t-ref f-ref): returns (p b s-ref o-name sig0) when the
 * branch outcome is known on that edge, else nil.
 */
export function xaAirOptJtDecideEdge(p: unknown, pref: unknown, cand: unknown, blk: unknown, st: unknown, tests: unknown, cst: unknown, hi: unknown, valtbl: unknown): unknown {
  const bparams = xaAirBlkParams(blk);
  const pargs = xaAirVOpArg2(pref);
  if ((!(xaListLen(bparams) === xaListLen(pargs)))) {
    return null;
  } else {
    const sig0 = xaAirOptJtBindParams(bparams, pargs, null);
    const bname = xaAirBlkName(blk);
    const insts = xaAirBlkInsts(blk);
    const ev = xaAirOptJtEvalInsts(insts, 0n, al_len(insts), sig0, null, st, bname, hi, valtbl, cst);
    const truth = xaAirOptJtCondTruth(nth(1n, cand), head(ev), tail(ev), tests, st, bname, cst);
    const tref = nth(2n, cand);
    const fref = nth(3n, cand);
    if (al_eq(truth, sym("true"))) {
      return [p, head(cand), tref, xaAirVOpArg1(fref), sig0];
    } else if (al_eq(truth, sym("false"))) {
      return [p, head(cand), fref, xaAirVOpArg1(tref), sig0];
    } else {
      return null;
    }
  }
}

/** Collects the decided predecessor edges of one candidate join. */
export function xaAirOptJtDecidePreds(preds: unknown, cand: unknown, blk: unknown, blocks: unknown, exitM: unknown, tests: unknown, cst: unknown, hi: unknown, valtbl: unknown, acc: unknown): unknown {
  if ((preds === null)) {
    return acc;
  } else {
    const p = head(preds);
    const st = (exitM.get(p) ?? null);
    const pref = (
      ((st === null) ||
        al_truthy(xaAirOptGvnEdgeDeadP(st, xaAirBlkName(blk))) ||
        ((xaAirBlkParams(blk) === null) &&
          ((!pairp(tail(st))) || al_eq(head(tail(st)), sym("only"))) &&
          (al_len(al_vec_ref(head(st), 0n)) === 0n)))
        ? null
        : xaAirOptJtEdgeRef(al_vec_ref(blocks, p), xaAirBlkName(blk))
    );
    const dec = ((pref === null) ? null : xaAirOptJtDecideEdge(p, pref, cand, blk, st, tests, cst, hi, valtbl));
    return xaAirOptJtDecidePreds(tail(preds), cand, blk, blocks, exitM, tests, cst, hi, valtbl, ((dec === null) ? acc : cons(dec, acc)));
  }
}

/** Collects decided edges across all candidate joins. */
export function xaAirOptJtDecideCands(cands: unknown, blocks: unknown, exitM: unknown, tests: unknown, predM: unknown, cst: unknown, hi: unknown, valtbl: unknown, acc: unknown): unknown {
  if ((cands === null)) {
    return acc;
  } else {
    const cand = head(cands);
    return xaAirOptJtDecideCands(tail(cands), blocks, exitM, tests, predM, cst, hi, valtbl, xaAirOptJtDecidePreds((predM.get(head(cand)) ?? null), cand, al_vec_ref(blocks, head(cand)), blocks, exitM, tests, cst, hi, valtbl, acc));
  }
}

/** Maps a block's parameter and destination names to its id. */
export function xaAirOptJtBlkDefs(insts: unknown, i: unknown, n: unknown, b: unknown, m: unknown): unknown {
  if ((i >= n)) {
    return m;
  } else {
    return xaAirOptJtBlkDefs(insts, al_wrap((i + 1n)), n, b, xaAirOptJtDstsPut(xaAirInstDsts(al_vec_ref(insts, i)), b, m));
  }
}

/** Maps each destination name to block id `b`. */
export function xaAirOptJtDstsPut(dsts: unknown, b: unknown, m: unknown): unknown {
  if ((dsts === null)) {
    return m;
  } else {
    return xaAirOptJtDstsPut(tail(dsts), b, mapPut(m, xaAirVDstName(head(dsts)), b));
  }
}

/** Maps each block parameter name to block id `b`. */
export function xaAirOptJtParamsPut(params: unknown, b: unknown, m: unknown): unknown {
  if ((params === null)) {
    return m;
  } else {
    return xaAirOptJtParamsPut(tail(params), b, mapPut(m, xaAirVParamName(head(params)), b));
  }
}

/** Maps every name defined by a decided join (parameters and instruction results) to the join's id. */
export function xaAirOptJtDefsMap(decs: unknown, blocks: unknown, m: unknown): unknown {
  if ((decs === null)) {
    return m;
  } else {
    const b = nth(1n, head(decs));
    const blk = al_vec_ref(blocks, b);
    const insts = xaAirBlkInsts(blk);
    return xaAirOptJtDefsMap(tail(decs), blocks, xaAirOptJtBlkDefs(insts, 0n, al_len(insts), b, xaAirOptJtParamsPut(xaAirBlkParams(blk), b, m)));
  }
}

/** Records block `b` as a use site of the decided join defining SSA name `nm` (other than the join itself). */
export function xaAirOptJtUseName(nm: unknown, b: unknown, defsM: unknown, acc: unknown): unknown {
  const d = (defsM.get(nm) ?? null);
  if (((d === null) || (d === b))) {
    return acc;
  } else {
    const prev = (acc.get(d) ?? null);
    if ((pairp(prev) && (head(prev) === b))) {
      return acc;
    } else {
      return mapPut(acc, d, cons(b, prev));
    }
  }
}

/** Records use sites for the SSA names among a blk-ref's edge arguments. */
export function xaAirOptJtUseArgs(args: unknown, b: unknown, defsM: unknown, acc: unknown): unknown {
  if ((args === null)) {
    return acc;
  } else if (al_eq(xaAirVOpTag(head(args)), sym("var"))) {
    return xaAirOptJtUseArgs(tail(args), b, defsM, xaAirOptJtUseName(xaAirVOpArg1(head(args)), b, defsM, acc));
  } else {
    return xaAirOptJtUseArgs(tail(args), b, defsM, acc);
  }
}

/** Records use sites for every SSA name in an operand list, including blk-ref and sw-arm edge arguments. */
export function xaAirOptJtUseOps(ops: unknown, b: unknown, defsM: unknown, acc: unknown): unknown {
  if ((ops === null)) {
    return acc;
  } else {
    const op = head(ops);
    const tag = (pairp(op) ? head(op) : null);
    return xaAirOptJtUseOps(tail(ops), b, defsM, (al_eq(tag, sym("var")) ? xaAirOptJtUseName(nth(1n, op), b, defsM, acc) : (al_eq(tag, sym("blk-ref")) ? xaAirOptJtUseArgs(nth(2n, op), b, defsM, acc) : ((al_eq(tag, sym("sw-arm")) && pairp(nth(2n, op)) && al_eq(head(nth(2n, op)), sym("blk-ref"))) ? xaAirOptJtUseArgs(nth(2n, nth(2n, op)), b, defsM, acc) : acc))));
  }
}

/** Records the use sites in one block's instructions. */
export function xaAirOptJtUseInsts(insts: unknown, i: unknown, n: unknown, b: unknown, defsM: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    return xaAirOptJtUseInsts(insts, al_wrap((i + 1n)), n, b, defsM, xaAirOptJtUseOps(xaAirInstArgs(al_vec_ref(insts, i)), b, defsM, acc));
  }
}

/** Records the use sites in one block's instructions and terminator. */
export function xaAirOptJtUseBlk(blocks: unknown, b: unknown, defsM: unknown, acc: unknown): unknown {
  const blk = al_vec_ref(blocks, b);
  const insts = xaAirBlkInsts(blk);
  const a1 = xaAirOptJtUseInsts(insts, 0n, al_len(insts), b, defsM, acc);
  const term = xaAirBlkTerm(blk);
  if ((term === null)) {
    return a1;
  } else {
    return xaAirOptJtUseOps(xaAirTermArgs(term), b, defsM, a1);
  }
}

/** Maps each decided join id to the other blocks that use one of its names, scanning every block. */
export function xaAirOptJtUseBlocks(blocks: unknown, b: unknown, nb: unknown, defsM: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return acc;
  } else {
    return xaAirOptJtUseBlocks(blocks, al_wrap((b + 1n)), nb, defsM, xaAirOptJtUseBlk(blocks, b, defsM, acc));
  }
}

/**
 * Same map, scanning only the RPO suffix after the earliest decided join: every reachable use of a join's names
 * is dominated by that join and so follows it in RPO, and unreachable blocks stay unreachable after threading.
 */
export function xaAirOptJtUseRpo(rpo: unknown, skip: bigint, blocks: unknown, defsM: unknown, acc: unknown): unknown {
  if ((rpo === null)) {
    return acc;
  } else if ((skip > 0n)) {
    return xaAirOptJtUseRpo(tail(rpo), al_wrap((skip - 1n)), blocks, defsM, acc);
  } else {
    return xaAirOptJtUseRpo(tail(rpo), 0n, blocks, defsM, xaAirOptJtUseBlk(blocks, head(rpo), defsM, acc));
  }
}

/** Smallest RPO position among the decided joins. */
export function xaAirOptJtMinRpo(decs: unknown, rpoNum: unknown, m: bigint): unknown {
  if ((decs === null)) {
    return m;
  } else {
    const r = xaAirOptRnGet(rpoNum, nth(1n, head(decs)));
    return xaAirOptJtMinRpo(tail(decs), rpoNum, (((!(r === null)) && (r < m)) ? r : m));
  }
}

/** Tests whether some decided edge bypasses a join whose names are used outside it (a dominance check is then needed). */
export function xaAirOptJtNeedDomP(decs: unknown, usesM: unknown): unknown {
  if ((decs === null)) {
    return null;
  } else if (pairp((usesM.get(nth(1n, head(decs))) ?? null))) {
    return true;
  } else {
    return xaAirOptJtNeedDomP(tail(decs), usesM);
  }
}

/**
 * Substitutes the bypassed join's parameters in the chosen successor's edge arguments; 'bad if an argument names
 * one of the join's instruction results, which the predecessor cannot supply.
 */
export function xaAirOptJtSubstSargs(args: unknown, sig0: unknown, b: unknown, defsM: unknown, acc: unknown): unknown {
  if ((args === null)) {
    return reverse(acc);
  } else {
    const a = head(args);
    const nm = (al_eq(xaAirVOpTag(a), sym("var")) ? xaAirVOpArg1(a) : null);
    const r = ((nm === null) ? null : xaAirOptJtAget(sig0, nm));
    if ((!(r === null))) {
      return xaAirOptJtSubstSargs(tail(args), sig0, b, defsM, cons(r, acc));
    } else if ((stringp(nm) && al_equal((defsM.get(nm) ?? null), b))) {
      return sym("bad");
    } else {
      return xaAirOptJtSubstSargs(tail(args), sig0, b, defsM, cons(a, acc));
    }
  }
}

/**
 * Intersects two dominator-tree paths (Cooper-Harvey-Kennedy) by RPO number; -1 stands for the virtual root that
 * joins the entry and handler roots.
 */
export function xaAirOptJtIsect(a: bigint, b: bigint, idom: unknown, rpoNum: unknown, fuel: bigint): bigint {
  if (((a < 0n) || (b < 0n) || (fuel <= 0n))) {
    return -1n;
  } else if ((a === b)) {
    return a;
  } else if ((xaAirOptRnGet(rpoNum, a) > xaAirOptRnGet(rpoNum, b))) {
    const pa = (idom.get(a) ?? null);
    if (((pa === null) || (pa === a))) {
      return -1n;
    } else {
      return xaAirOptJtIsect(pa, b, idom, rpoNum, al_wrap((fuel - 1n)));
    }
  } else {
    const pb = (idom.get(b) ?? null);
    if (((pb === null) || (pb === b))) {
      return -1n;
    } else {
      return xaAirOptJtIsect(a, pb, idom, rpoNum, al_wrap((fuel - 1n)));
    }
  }
}

/** Folds the processed predecessors of a block into its immediate-dominator candidate. */
export function xaAirOptJtIdomPreds(ps: unknown, cur: unknown, idom: unknown, rpoNum: unknown, fuel: bigint): unknown {
  if ((!pairp(ps))) {
    return cur;
  } else if (((idom.get(head(ps)) ?? null) === null)) {
    return xaAirOptJtIdomPreds(tail(ps), cur, idom, rpoNum, fuel);
  } else if ((cur === null)) {
    return xaAirOptJtIdomPreds(tail(ps), head(ps), idom, rpoNum, fuel);
  } else {
    return xaAirOptJtIdomPreds(tail(ps), xaAirOptJtIsect(head(ps), cur, idom, rpoNum, fuel), idom, rpoNum, fuel);
  }
}

/**
 * One RPO pass of the iterative dominator computation; returns (idom . changed). Roots (entry, handler targets)
 * are their own immediate dominators.
 */
export function xaAirOptJtIdomPass(rpo: unknown, predM: unknown, idom: unknown, rpoNum: unknown, fuel: bigint, chg: unknown): unknown {
  if ((rpo === null)) {
    return cons(idom, chg);
  } else {
    const b = head(rpo);
    const ps = (predM.get(b) ?? null);
    if (((b === 0n) || (!pairp(ps)))) {
      return xaAirOptJtIdomPass(tail(rpo), predM, (((idom.get(b) ?? null) === null) ? mapPut(idom, b, b) : idom), rpoNum, fuel, chg);
    } else {
      const nd = xaAirOptJtIdomPreds(ps, null, idom, rpoNum, fuel);
      if (((nd === null) || al_equal(nd, (idom.get(b) ?? null)))) {
        return xaAirOptJtIdomPass(tail(rpo), predM, idom, rpoNum, fuel, chg);
      } else {
        return xaAirOptJtIdomPass(tail(rpo), predM, mapPut(idom, b, nd), rpoNum, fuel, true);
      }
    }
  }
}

/** Computes immediate dominators over GVN's RPO and predecessor map, or nil if not stable within a few passes. */
export function xaAirOptJtIdom(rpo: unknown, predM: unknown, rpoNum: unknown, idom: unknown, rem: bigint): unknown {
  const r = xaAirOptJtIdomPass(rpo, predM, idom, rpoNum, al_wrap((xaAirOptRnCount(rpoNum) + 2n)), null);
  if ((tail(r) === null)) {
    return head(r);
  } else if ((rem <= 1n)) {
    return null;
  } else {
    return xaAirOptJtIdom(rpo, predM, rpoNum, head(r), al_wrap((rem - 1n)));
  }
}

/** Tests whether `o` dominates block `x` by walking x's immediate-dominator chain. */
export function xaAirOptJtDomP(o: bigint, x: bigint, idom: unknown, fuel: bigint): unknown {
  if ((o === x)) {
    return true;
  } else if ((fuel <= 0n)) {
    return null;
  } else {
    const p = (idom.get(x) ?? null);
    if (((p === null) || (p < 0n) || (p === x))) {
      return null;
    } else {
      return xaAirOptJtDomP(o, p, idom, al_wrap((fuel - 1n)));
    }
  }
}

/** Tests whether every block in `us` is dominated by `o`. */
export function xaAirOptJtAllDomP(us: unknown, o: unknown, idom: unknown, fuel: bigint): unknown {
  if ((us === null)) {
    return true;
  } else if (al_truthy(xaAirOptJtDomP(o, head(us), idom, fuel))) {
    return xaAirOptJtAllDomP(tail(us), o, idom, fuel);
  } else {
    return null;
  }
}

/**
 * A bypass of join `b` toward `s` keeps every outside use of b's names fresh when those uses lie in the dominator
 * subtree of the other successor `o`, `o` is entered only from `b`, and `s` is outside that subtree: any path from
 * `s` to such a use must then pass through `b`. `dm` is (idom . pred-m) over the unthreaded CFG.
 */
export function xaAirOptJtDomOkP(b: unknown, o: unknown, s: unknown, us: unknown, dm: unknown): unknown {
  const idom = head(dm);
  const ops = ((o === null) ? null : (tail(dm).get(o) ?? null));
  const fuel = al_wrap((al_len(idom) + 2n));
  return (
    (!(o === null))
      ? (
        (!(o === 0n))
          ? (
            (!(s === null))
              ? (
                pairp(ops)
                  ? (
                    (tail(ops) === null)
                      ? (
                        (head(ops) === b)
                          ? ((!(al_truthy(xaAirOptJtDomP(o, s, idom, fuel)))) ? xaAirOptJtAllDomP(us, o, idom, fuel) : null)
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

/** Maps only instruction-defined names (excluding block parameters) of decided joins to their join id. */
export function xaAirOptJtInstDefsMap(decs: unknown, blocks: unknown, m: unknown): unknown {
  if ((decs === null)) {
    return m;
  } else {
    const b = nth(1n, head(decs));
    const insts = xaAirBlkInsts(al_vec_ref(blocks, b));
    return xaAirOptJtInstDefsMap(tail(decs), blocks, xaAirOptJtBlkDefs(insts, 0n, al_len(insts), b, m));
  }
}

/**
 * Renames a join's block parameters with a fresh `__jt<bid>` suffix; returns `(renamed-params subst-map var-args)`
 * or nil if any renamed name collides with `valtbl`.
 */
export function xaAirOptJtRenameParams(params: unknown, sfx: unknown, valtbl: unknown, pacc: unknown, sm: unknown, vacc: unknown): unknown {
  if ((params === null)) {
    return [reverse(pacc), sm, reverse(vacc)];
  } else {
    const p = head(params);
    const nm = xaAirVParamName(p);
    const nnm = (nm + sfx);
    if ((!(xaAirVValEntry(nnm, valtbl) === null))) {
      return null;
    } else {
      const np = (
        (xaAirVParamFacts(p) === null)
          ? [nnm, xaAirVParamType(p)]
          : [nnm, xaAirVParamType(p), xaAirVParamFacts(p)]
      );
      return xaAirOptJtRenameParams(tail(params), sfx, valtbl, cons(np, pacc), mapPut(sm, nm, [sym("var"), nnm]), cons([sym("var"), nnm], vacc));
    }
  }
}

/** Reconstructs the predecessor's edge argument list in the exact order of `bparams` from `sig0`. */
export function xaAirOptJtSigArgs(bparams: unknown, sig0: unknown, acc: unknown): unknown {
  if ((bparams === null)) {
    return reverse(acc);
  } else {
    const v = xaAirOptJtAget(sig0, xaAirVParamName(head(bparams)));
    if ((v === null)) {
      return null;
    } else {
      return xaAirOptJtSigArgs(tail(bparams), sig0, cons(v, acc));
    }
  }
}

/**
 * Tests whether decided edge `p -> b -> s` qualifies for AIR-H single-pred parameter lifting:
 * `b` has parameters, zero instruction defs of `b` escape `b`, `s` is a non-handler/non-loop parameter-less
 * block whose sole predecessor is `b`, `s` dominates all outside uses of `b` and does not dominate `p`.
 */
export function xaAirOptJtLiftOkP(p: unknown, b: unknown, s: unknown, sref: unknown, blocks: unknown, us: unknown, instUsesM: unknown, cr: unknown, liftsM: unknown, liftTgtsM: unknown, valtbl: unknown): unknown {
  const blk = al_vec_ref(blocks, b);
  const bparams = xaAirBlkParams(blk);
  const idom = head(cr);
  const fuel = al_wrap((al_len(idom) + 2n));
  const prev = (liftsM.get(b) ?? null);
  if (((s === null) || (s === 0n) || (s === b) || (p === b) || (p === s))) {
    return null;
  } else if (((bparams === null) || pairp(xaAirVOpArg2(sref)))) {
    return null;
  } else if ((!((instUsesM.get(b) ?? null) === null))) {
    return null;
  } else if ((!(prev === null))) {
    return (al_bool((nth(0n, prev) === s)) && al_bool((!(al_truthy(xaAirOptJtDomP(s, p, idom, fuel))))));
  } else if ((liftTgtsM.has(b) || liftTgtsM.has(s) || liftsM.has(s))) {
    return null;
  } else {
    const sblk = al_vec_ref(blocks, s);
    const sattrs = xaAirBlkAttrs(sblk);
    const sps = (tail(cr).get(s) ?? null);
    return (
      (xaAirBlkParams(sblk) === null)
        ? (
          (!(al_truthy(xaAirOptTagsHasP(sattrs, "handler"))))
            ? (
              (!(al_truthy(xaAirOptTagsHasP(sattrs, "loop-header"))))
                ? (
                  pairp(sps)
                    ? (
                      (tail(sps) === null)
                        ? (
                          (head(sps) === b)
                            ? (
                              (!(al_truthy(xaAirOptJtDomP(s, p, idom, fuel))))
                                ? (
                                  al_truthy(xaAirOptJtAllDomP(us, s, idom, fuel))
                                    ? al_bool((!(xaAirOptJtRenameParams(bparams, ("__jt" + al_str(b)), valtbl, null, new Map(), null) === null)))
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
  }
}

/**
 * Validates decided edges, returning `(oks . lifts-m)` where `oks` are `(p join-name new-ref)` rewrites and
 * `lifts-m` maps lifted join ids `b -> (list s renamed-params subst-m var-args sname orig-params)`.
 */
export function xaAirOptJtValidLoop(decs: unknown, blocks: unknown, blkidx: unknown, defsM: unknown, usesM: unknown, instUsesM: unknown, cr: unknown, hi: unknown, valtbl: unknown, oks: unknown, liftsM: unknown, liftTgtsM: unknown): unknown {
  if ((decs === null)) {
    return cons(oks, liftsM);
  } else {
    const dec = head(decs);
    const p = nth(0n, dec);
    const b = nth(1n, dec);
    const sRef = nth(2n, dec);
    const sName = xaAirVOpArg1(sRef);
    const nargs = xaAirOptJtSubstSargs(xaAirVOpArg2(sRef), nth(4n, dec), b, defsM, null);
    const us = (usesM.get(b) ?? null);
    const ok = (al_eq(nargs, sym("bad")) ? null : ((us === null) ? true : ((cr === null) ? null : xaAirOptJtDomOkP(b, (blkidx.get(nth(3n, dec)) ?? null), (blkidx.get(sName) ?? null), us, cr))));
    if (al_truthy(ok)) {
      return xaAirOptJtValidLoop(tail(decs), blocks, blkidx, defsM, usesM, instUsesM, cr, hi, valtbl, cons([p, xaAirBlkName(al_vec_ref(blocks, b)), [sym("blk-ref"), sName, nargs]], oks), liftsM, liftTgtsM);
    } else {
      const s = ((al_truthy(hi) && (!(cr === null)) && (nargs === null)) ? (blkidx.get(sName) ?? null) : null);
      if (((!(s === null)) &&
        al_truthy(xaAirOptJtLiftOkP(p, b, s, sRef, blocks, us, instUsesM, cr, liftsM, liftTgtsM, valtbl)))) {
        const blk = al_vec_ref(blocks, b);
        const bparams = xaAirBlkParams(blk);
        const pargs = xaAirOptJtSigArgs(bparams, nth(4n, dec), null);
        if ((pargs === null)) {
          return xaAirOptJtValidLoop(tail(decs), blocks, blkidx, defsM, usesM, instUsesM, cr, hi, valtbl, oks, liftsM, liftTgtsM);
        } else {
          const prev = (liftsM.get(b) ?? null);
          const nlifts = (
            (!(prev === null))
              ? liftsM
              : (() => {
                const rn = xaAirOptJtRenameParams(bparams, ("__jt" + al_str(b)), valtbl, null, new Map(), null);
                return mapPut(liftsM, b, [s, nth(0n, rn), nth(1n, rn), nth(2n, rn), sName, bparams]);
              })()
          );
          const ntgts = ((!(prev === null)) ? liftTgtsM : mapPut(liftTgtsM, s, b));
          return xaAirOptJtValidLoop(tail(decs), blocks, blkidx, defsM, usesM, instUsesM, cr, hi, valtbl, cons([p, xaAirBlkName(blk), [sym("blk-ref"), sName, pargs]], oks), nlifts, ntgts);
        }
      } else {
        return xaAirOptJtValidLoop(tail(decs), blocks, blkidx, defsM, usesM, instUsesM, cr, hi, valtbl, oks, liftsM, liftTgtsM);
      }
    }
  }
}

/** Substitutes renamed parameters across all instructions of a lifted join block. */
export function xaAirOptJtSubstInstsVec(insts: unknown, i: unknown, n: unknown, sm: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return xaAirListToVec(reverse(acc));
  } else {
    return xaAirOptJtSubstInstsVec(insts, al_wrap((i + 1n)), n, sm, cons(xaAirOptSubstInst(al_vec_ref(insts, i), sm), acc));
  }
}

/** Builds `target-id -> orig-params` from `lifts-m` so `xa-air-opt-jt-apply` installs lifted parameters in O(1). */
export function xaAirOptJtLiftTgtsMap(ks: unknown, liftsM: unknown, m: unknown): unknown {
  if ((ks === null)) {
    return m;
  } else {
    const ent = (liftsM.get(head(ks)) ?? null);
    return xaAirOptJtLiftTgtsMap(tail(ks), liftsM, mapPut(m, nth(0n, ent), nth(5n, ent)));
  }
}

/** Replaces terminator blk-refs to bypassed joins (assoc list name -> new ref) in one operand list. */
export function xaAirOptJtRewriteArgs(args: unknown, reps: unknown, acc: unknown): unknown {
  if ((args === null)) {
    return reverse(acc);
  } else {
    const a = head(args);
    const hit = (al_eq(xaAirVOpTag(a), sym("blk-ref")) ? xaAirOptJtRepGet(reps, xaAirVOpArg1(a)) : null);
    return xaAirOptJtRewriteArgs(tail(args), reps, cons(((hit === null) ? a : hit), acc));
  }
}

/** Looks up the replacement blk-ref recorded for a bypassed join name in a (name . ref) list. */
export function xaAirOptJtRepGet(reps: unknown, nm: unknown): unknown {
  if ((reps === null)) {
    return null;
  } else if (al_equal(head(head(reps)), nm)) {
    return tail(head(reps));
  } else {
    return xaAirOptJtRepGet(tail(reps), nm);
  }
}

/** Groups threading rewrites by predecessor id: p -> assoc list (join-name . new-ref). */
export function xaAirOptJtGroup(oks: unknown, m: unknown): unknown {
  if ((oks === null)) {
    return m;
  } else {
    const ok = head(oks);
    const p = nth(0n, ok);
    return xaAirOptJtGroup(tail(oks), mapPut(m, p, cons(cons(nth(1n, ok), nth(2n, ok)), (m.get(p) ?? null))));
  }
}

/**
 * Applies grouped terminator rewrites and any single-pred lifted parameters to the block vector,
 * rewriting terminator blk-refs before applying `sm` so threaded edges out of a lifted join rename cleanly.
 */
export function xaAirOptJtApply(blocks: unknown, b: unknown, nb: unknown, grp: unknown, liftsM: unknown, ltgtM: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const blk = al_vec_ref(blocks, b);
    const reps = (grp.get(b) ?? null);
    const lift = ((liftsM === null) ? null : (liftsM.get(b) ?? null));
    const lpar = ((ltgtM === null) ? null : (ltgtM.get(b) ?? null));
    const nblk = (((reps === null) && (lift === null) && (lpar === null)) ? blk : ((!(lift === null)) ? (() => {
      const nparams = nth(1n, lift);
      const sm = nth(2n, lift);
      const vargs = nth(3n, lift);
      const sname = nth(4n, lift);
      const insts = xaAirBlkInsts(blk);
      const ninsts = xaAirOptJtSubstInstsVec(insts, 0n, al_len(insts), sm, null);
      const term0 = xaAirBlkTerm(blk);
      const reps1 = cons(cons(sname, [sym("blk-ref"), sname, vargs]), reps);
      const term1 = xaAirOptCollapseSameBr(
        xaAirMkTerm(
          xaAirTermOp(term0),
          xaAirOptJtRewriteArgs(xaAirTermArgs(term0), reps1, null),
          xaAirTermSrc(term0),
          xaAirTermAttrs(term0)
        )
      );
      const nterm = xaAirOptSubstTerm(term1, sm);
      return xaAirMkBlk(xaAirBlkId(blk), xaAirBlkName(blk), nparams, ninsts, nterm, xaAirBlkAttrs(blk));
    })() : (() => {
      const term = xaAirBlkTerm(blk);
      const nterm = (
        (reps === null)
          ? term
          : xaAirOptCollapseSameBr(
            xaAirMkTerm(
              xaAirTermOp(term),
              xaAirOptJtRewriteArgs(xaAirTermArgs(term), reps, null),
              xaAirTermSrc(term),
              xaAirTermAttrs(term)
            )
          )
      );
      const nparams = ((lpar === null) ? xaAirBlkParams(blk) : lpar);
      return xaAirMkBlk(
        xaAirBlkId(blk),
        xaAirBlkName(blk),
        nparams,
        xaAirBlkInsts(blk),
        nterm,
        xaAirBlkAttrs(blk)
      );
    })()));
    return xaAirOptJtApply(blocks, al_wrap((b + 1n)), nb, grp, liftsM, ltgtM, cons(nblk, acc));
  }
}

/**
 * Threads every predecessor edge whose target join's branch the GVN dataflow state decides, sending it straight to
 * the known successor; returns the rewritten blocks, or nil when nothing was threaded. Joins whose names are used
 * later are dominance-checked on GVN's unchanged CFG (and AIR-H also lifts parameters onto a single-pred target
 * when all outside uses lie under that target).
 */
export function xaAirOptJt(blocks: unknown, blkidx: unknown, aux: unknown, hi: unknown, valtbl: unknown): unknown {
  const exitM = nth(0n, aux);
  const tests = nth(1n, aux);
  const predM = nth(2n, aux);
  const rr = nth(3n, aux);
  const nb = al_len(blocks);
  const cands = xaAirOptJtFindCands(blocks, 0n, nb, predM, tail(rr), hi, null);
  if ((cands === null)) {
    return null;
  } else {
    const cst = cons(xaAirOptJtConstScan(cands, blocks, predM, new Map()), valtbl);
    const decs = xaAirOptJtDecideCands(cands, blocks, exitM, tests, predM, cst, hi, valtbl, null);
    if ((decs === null)) {
      return null;
    } else {
      const defsM = xaAirOptJtDefsMap(decs, blocks, new Map());
      const rpoOk = (al_bool((!(al_truthy(nth(4n, aux))))) && pairp(rr));
      const minRpo = (
        (al_truthy(rpoOk) && (al_len(defsM) > 0n))
          ? al_wrap((xaAirOptJtMinRpo(decs, tail(rr), nb) + 1n))
          : 0n
      );
      const usesM = ((al_len(defsM) === 0n) ? defsM : (al_truthy(rpoOk) ? xaAirOptJtUseRpo(head(rr), minRpo, blocks, defsM, new Map()) : xaAirOptJtUseBlocks(blocks, 0n, nb, defsM, new Map())));
      const needDom = (al_truthy(rpoOk) ? xaAirOptJtNeedDomP(decs, usesM) : null);
      const idom = (al_truthy(needDom) ? xaAirOptJtIdom(head(rr), predM, tail(rr), new Map(), 6n) : null);
      const cr = ((idom === null) ? null : cons(idom, predM));
      const idefsM = ((cr === null) ? new Map() : xaAirOptJtInstDefsMap(decs, blocks, new Map()));
      const iusesM = ((al_len(idefsM) === 0n) ? idefsM : (al_truthy(rpoOk) ? xaAirOptJtUseRpo(head(rr), minRpo, blocks, idefsM, new Map()) : xaAirOptJtUseBlocks(blocks, 0n, nb, idefsM, new Map())));
      const vr = xaAirOptJtValidLoop(decs, blocks, blkidx, defsM, usesM, iusesM, cr, hi, valtbl, null, new Map(), new Map());
      const oks = head(vr);
      const liftsM = tail(vr);
      if ((oks === null)) {
        return null;
      } else {
        const hasLifts = al_bool((al_len(liftsM) > 0n));
        const ltgtM = (al_truthy(hasLifts) ? xaAirOptJtLiftTgtsMap(mapKeys(liftsM), liftsM, new Map()) : null);
        return xaAirOptJtApply(blocks, 0n, nb, xaAirOptJtGroup(oks, new Map()), (al_truthy(hasLifts) ? liftsM : null), ltgtM, null);
      }
    }
  }
}

/** Pure read-only AIR-H opcodes eligible for first-instruction Partial Redundancy Elimination across a join. */
export function xaAirOptHPreOpP(op: unknown): unknown {
  return (
    al_equal(op, "h.str.byte") ||
    (
      al_equal(op, "h.str.len") ||
      (al_equal(op, "h.vec.len") || (al_equal(op, "h.car") || al_equal(op, "h.cdr")))
    )
  );
}

/**
 * Classifies every predecessor of candidate join `s` into HIT `(p . (pref . vhit))` or MISS `(p . (pref . iargs))`.
 * Returns `(hits . misses)` or nil if any predecessor cannot be safely rewritten.
 */
export function xaAirOptHPreClassify(preds: unknown, sname: unknown, sparams: unknown, npar: unknown, op: unknown, iargs0: unknown, dty: unknown, f0: unknown, attrs: unknown, blocks: unknown, exitM: unknown, valtbl: unknown, hits: unknown, misses: unknown): unknown {
  if ((preds === null)) {
    return cons(hits, misses);
  } else {
    const p = head(preds);
    const st = (exitM.get(p) ?? null);
    const pref = (
      ((st === null) || al_truthy(xaAirOptGvnEdgeDeadP(st, sname)))
        ? null
        : xaAirOptJtEdgeRef(al_vec_ref(blocks, p), sname)
    );
    if ((pref === null)) {
      return null;
    } else {
      const pargs = xaAirVOpArg2(pref);
      if ((!(xaListLen(pargs) === npar))) {
        return null;
      } else {
        const sig = xaAirOptJtBindParams(sparams, pargs, null);
        const iargs = xaAirOptJtSubstArgs(iargs0, sig);
        const key = xaAirOptGvnKey(op, iargs, attrs, true, valtbl);
        const hit = ((key === null) ? null : ((al_vec_ref(head(st), 0n)).get(key) ?? null));
        if ((pairp(hit) &&
          al_truthy(xaAirTypeEqP(dty, nth(1n, hit))) &&
          ((f0 === null) || al_equal(f0, nth(2n, hit))))) {
          return xaAirOptHPreClassify(tail(preds), sname, sparams, npar, op, iargs0, dty, f0, attrs, blocks, exitM, valtbl, cons([p, pref, head(hit)], hits), misses);
        } else {
          return xaAirOptHPreClassify(tail(preds), sname, sparams, npar, op, iargs0, dty, f0, attrs, blocks, exitM, valtbl, hits, cons([p, pref, iargs], misses));
        }
      }
    }
  }
}

/**
 * Checks that no predecessor in `preds` is the PRE split block `s` itself or was already touched by an
 * earlier insertion, which is what makes inserting into every missing predecessor safe.
 */
export function xaAirOptHPrePredsOkP(preds: unknown, s: unknown, touched: unknown): unknown {
  if ((preds === null)) {
    return true;
  } else if (((head(preds) === s) || touched.has(head(preds)))) {
    return null;
  } else {
    return xaAirOptHPrePredsOkP(tail(preds), s, touched);
  }
}

/** Marks every predecessor id in `preds` in `touched`. */
export function xaAirOptHPreMark(preds: unknown, touched: unknown): unknown {
  if ((preds === null)) {
    return touched;
  } else {
    return xaAirOptHPreMark(tail(preds), mapPut(touched, head(preds), true));
  }
}

/** Slices instructions `i..n` of `insts` into a fresh vector (dropping instruction 0 after PRE). */
export function xaAirOptHPreDrop0(insts: unknown, i: unknown, n: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return xaAirListToVec(reverse(acc));
  } else {
    return xaAirOptHPreDrop0(insts, al_wrap((i + 1n)), n, cons(al_vec_ref(insts, i), acc));
  }
}

/** Records terminator rewrites for every HIT predecessor of a PRE join (appending `(var vhit)` to the edge args). */
export function xaAirOptHPreHitReps(hits: unknown, sname: unknown, grp: unknown): unknown {
  if ((hits === null)) {
    return grp;
  } else {
    const h = head(hits);
    const ph = nth(0n, h);
    const nargs = xaAppendFast(xaAirVOpArg2(nth(1n, h)), [[sym("var"), nth(2n, h)]]);
    const nref = [sym("blk-ref"), sname, nargs];
    return xaAirOptHPreHitReps(tail(hits), sname, mapPut(grp, ph, cons(cons(sname, nref), (grp.get(ph) ?? null))));
  }
}

/** Scans joins `b..nb` for first-instruction read-only PRE candidates with >= 1 HIT pred and exactly 1 MISS pred. */
export function xaAirOptHPreScan(blocks: unknown, b: unknown, nb: unknown, blkidx: unknown, valtbl: unknown, predM: unknown, exitM: unknown, touched: unknown, grp: unknown, modS: unknown, newBlks: unknown, nextId: unknown): unknown {
  if ((b >= nb)) {
    return [grp, modS, reverse(newBlks)];
  } else {
    const blk = al_vec_ref(blocks, b);
    const sparams = xaAirBlkParams(blk);
    const insts = xaAirBlkInsts(blk);
    const sattrs = xaAirBlkAttrs(blk);
    const preds = (
      ((b > 0n) &&
        pairp(sparams) &&
        (al_len(insts) > 0n) &&
        (!touched.has(b)) &&
        (!(al_truthy(xaAirOptTagsHasP(sattrs, "handler")))) &&
        (!(al_truthy(xaAirOptTagsHasP(sattrs, "loop-header")))))
        ? (predM.get(b) ?? null)
        : null
    );
    if ((!(pairp(preds) && pairp(tail(preds)) && al_truthy(xaAirOptHPrePredsOkP(preds, b, touched))))) {
      return xaAirOptHPreScan(blocks, al_wrap((b + 1n)), nb, blkidx, valtbl, predM, exitM, touched, grp, modS, newBlks, nextId);
    } else {
      const ins0 = al_vec_ref(insts, 0n);
      const op0 = xaAirInstOp(ins0);
      const op = (stringp(op0) ? op0 : al_str(op0));
      const dsts = xaAirInstDsts(ins0);
      const f0 = xaAirInstFacts(ins0);
      const attrs = xaAirInstAttrs(ins0);
      const iargs0 = xaAirInstArgs(ins0);
      const sigChk = xaAirOptJtBindParams(sparams, sparams, null);
      if ((!(pairp(dsts) &&
        (tail(dsts) === null) &&
        al_truthy(xaAirOptHPreOpP(op)) &&
        al_truthy(xaAirOptJtArgsBoundP(iargs0, sigChk)) &&
        ((f0 === null) ||
          (!(al_truthy(xaAirOptTagsHasP(f0, "unique")) || al_truthy(xaAirOptTagsHasP(f0, "young"))))) &&
        (!al_truthy(xaAirOptGvnSpecialAttrsP(attrs)))))) {
        return xaAirOptHPreScan(blocks, al_wrap((b + 1n)), nb, blkidx, valtbl, predM, exitM, touched, grp, modS, newBlks, nextId);
      } else {
        const dst0 = head(dsts);
        const d0 = xaAirVDstName(dst0);
        const dty = xaAirVDstType(dst0);
        const sname = xaAirBlkName(blk);
        const cls = xaAirOptHPreClassify(preds, sname, sparams, xaListLen(sparams), op, iargs0, dty, f0, attrs, blocks, exitM, valtbl, null, null);
        if (((cls === null) ||
          (head(cls) === null) ||
          (tail(cls) === null) ||
          (!(tail(tail(cls)) === null)))) {
          return xaAirOptHPreScan(blocks, al_wrap((b + 1n)), nb, blkidx, valtbl, predM, exitM, touched, grp, modS, newBlks, nextId);
        } else {
          const hits = head(cls);
          const miss = head(tail(cls));
          const pm = nth(0n, miss);
          const pmRef = nth(1n, miss);
          const pmIargs = nth(2n, miss);
          const preName = ("__pre_" + al_str(b) + "_" + al_str(pm));
          const nd0 = (d0 + "__pre_" + al_str(pm));
          if ((blkidx.has(preName) || (!(xaAirVValEntry(nd0, valtbl) === null)))) {
            return xaAirOptHPreScan(blocks, al_wrap((b + 1n)), nb, blkidx, valtbl, predM, exitM, touched, grp, modS, newBlks, nextId);
          } else {
            const preIns = xaAirMkInst([[nd0, dty]], op, pmIargs, f0, xaAirInstSrc(ins0), attrs);
            const preArgs = xaAppendFast(xaAirVOpArg2(pmRef), [[sym("var"), nd0]]);
            const preTerm = xaAirMkTerm("jump", [[sym("blk-ref"), sname, preArgs]], xaAirInstSrc(ins0), null);
            const preBlk = xaAirMkBlk(nextId, preName, null, [preIns], preTerm, null);
            const newPar = ((f0 === null) ? [d0, dty] : [d0, dty, f0]);
            const sNblk = xaAirMkBlk(
              xaAirBlkId(blk),
              sname,
              xaAppendFast(sparams, [newPar]),
              xaAirOptHPreDrop0(insts, 1n, al_len(insts), null),
              xaAirBlkTerm(blk),
              sattrs
            );
            const grp1 = xaAirOptHPreHitReps(hits, sname, grp);
            const grp2 = mapPut(grp1, pm, cons(cons(sname, [sym("blk-ref"), preName, null]), (grp1.get(pm) ?? null)));
            const touched1 = xaAirOptHPreMark(preds, mapPut(touched, b, true));
            return xaAirOptHPreScan(blocks, al_wrap((b + 1n)), nb, blkidx, valtbl, predM, exitM, touched1, grp2, mapPut(modS, b, sNblk), cons(preBlk, newBlks), al_wrap((nextId + 1n)));
          }
        }
      }
    }
  }
}

/** Rebuilds the block vector with PRE terminator rewrites, updated joins, and appended edge-split blocks. */
export function xaAirOptHPreApply(blocks: unknown, b: unknown, nb: unknown, grp: unknown, modS: unknown, newBlks: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return xaAirListToVec(xaAppendFast(reverse(acc), newBlks));
  } else {
    const mblk = (modS.get(b) ?? null);
    const blk = ((mblk === null) ? al_vec_ref(blocks, b) : mblk);
    const reps = (grp.get(b) ?? null);
    const nblk = (
      (reps === null)
        ? blk
        : (() => {
          const term = xaAirBlkTerm(blk);
          return xaAirMkBlk(
            xaAirBlkId(blk),
            xaAirBlkName(blk),
            xaAirBlkParams(blk),
            xaAirBlkInsts(blk),
            xaAirMkTerm(
              xaAirTermOp(term),
              xaAirOptJtRewriteArgs(xaAirTermArgs(term), reps, null),
              xaAirTermSrc(term),
              xaAirTermAttrs(term)
            ),
            xaAirBlkAttrs(blk)
          );
        })()
    );
    return xaAirOptHPreApply(blocks, al_wrap((b + 1n)), nb, grp, modS, newBlks, cons(nblk, acc));
  }
}

/**
 * Runs a fresh GVN pass after AIR-H jump threading and hoists partially redundant first-instruction
 * immutable reads (`h.str.byte`/`h.str.len`/`h.vec.len`/`h.car`/`h.cdr`) off hot paths via single-edge splits.
 */
export function xaAirOptHPreAfterJt(blocks: unknown, blkidx: unknown, valtbl: unknown, hasHnd: unknown): unknown {
  const g = xaAirOptGvnOptAux(blocks, blkidx, null, true, valtbl, hasHnd, true);
  const gb = nth(0n, g);
  const aux = nth(4n, g);
  if ((aux === null)) {
    return cons(gb, nth(1n, g));
  } else {
    const nb = al_len(gb);
    const pr = xaAirOptHPreScan(gb, 0n, nb, blkidx, valtbl, nth(2n, aux), nth(0n, aux), new Map(), new Map(), new Map(), null, nb);
    if ((nth(2n, pr) === null)) {
      return cons(gb, nth(1n, g));
    } else {
      return cons(xaAirOptHPreApply(gb, 0n, nb, nth(0n, pr), nth(1n, pr), nth(2n, pr), null), true);
    }
  }
}

/** GVN + jump-threading with explicit `vtrack-p` control (disabled on `-O1` to keep fast-compile overhead zero). */
// local
function xaAirOptGvnJtV(blocks: unknown, blkidx: unknown, rrOpt: unknown, hi: unknown, valtbl: unknown, hasHnd: unknown, scanBodyP: unknown, vtrackP: unknown): unknown {
  const g = xaAirOptGvnOptAuxV(blocks, blkidx, rrOpt, hi, valtbl, hasHnd, scanBodyP, vtrackP);
  const gb = nth(0n, g);
  const aux = nth(4n, g);
  const jb = ((aux === null) ? null : xaAirOptJt(gb, blkidx, aux, hi, valtbl));
  if ((jb === null)) {
    return [gb, nth(1n, g), nth(2n, g), nth(3n, g)];
  } else {
    return [jb, true, true, null];
  }
}

/** GVN followed by one jump-threading pass over its dataflow facts; returns (blocks changed cfg-changed rpo-pair). */
export function xaAirOptGvnJt(blocks: unknown, blkidx: unknown, rrOpt: unknown, hi: unknown, valtbl: unknown, hasHnd: unknown, scanBodyP: unknown): unknown {
  return xaAirOptGvnJtV(blocks, blkidx, rrOpt, hi, valtbl, hasHnd, scanBodyP, al_bool((!al_truthy(hi))));
}

/** Runs availability-driven GVN and branch folding; returns (blocks changed cfg-changed rpo-pair). */
export function xaAirOptGvn(blocks: unknown, blkidx: unknown, rrOpt: unknown, hi: unknown, valtbl: unknown): unknown {
  const nb = al_len(blocks);
  return xaAirOptGvnOpt(blocks, blkidx, rrOpt, hi, valtbl, ((nb <= 1n) ? null : xaAirOptHasHandlerP(blocks, 0n, nb)), true);
}

/**
 * Records every incoming blk-ref edge count, and edge arguments only for blocks that declare block parameters.
 * Unified in-place `!map` scan of reachable blocks in RPO collecting incoming edge lists/counts and abnormal/catch info.
 */
// local
/** @unique inEdgesM: !map, inCntM: !map, abnormalM: !map, hasCeM: !map */
function xaAirOptLScScanU(rpo: unknown, blocks: readonly unknown[], blkidx: unknown, scanBodyP: unknown, b: bigint, targs: unknown, insts: unknown, i: bigint, ni: bigint, abArgs: unknown, inEdgesM: ReadonlyMap<unknown, unknown>, inCntM: ReadonlyMap<unknown, unknown>, abnormalM: ReadonlyMap<unknown, unknown>, hasCeM: ReadonlyMap<unknown, unknown>): unknown {
  if (pairp(targs)) {
    const a = head(targs);
    const tag = (pairp(a) ? head(a) : null);
    const bref = (al_eq(tag, sym("blk-ref")) ? a : ((al_eq(tag, sym("sw-arm")) && pairp(nth(2n, a)) && al_eq(head(nth(2n, a)), sym("blk-ref"))) ? nth(2n, a) : null));
    const tid = ((bref === null) ? null : (blkidx.get(nth(1n, bref)) ?? null));
    if ((tid === null)) {
      return xaAirOptLScScanU(rpo, blocks, blkidx, scanBodyP, b, tail(targs), insts, i, ni, null, inEdgesM, inCntM, abnormalM, hasCeM);
    } else {
      const prevC = (inCntM.get(tid) ?? null);
      const nc = ((prevC === null) ? 1n : al_wrap((prevC + 1n)));
      const hasP = pairp(xaAirBlkParams(al_vec_ref(blocks, tid)));
      return xaAirOptLScScanU(rpo, blocks, blkidx, scanBodyP, b, tail(targs), insts, i, ni, null, (
        al_truthy(hasP)
          ? mapPut(inEdgesM, tid, cons(nth(2n, bref), (inEdgesM.get(tid) ?? null)))
          : inEdgesM
      ), mapPut(inCntM, tid, nc), abnormalM, hasCeM);
    }
  } else if (pairp(abArgs)) {
    const a = head(abArgs);
    const ref = (al_eq(xaAirVOpTag(a), sym("sw-arm")) ? nth(2n, a) : a);
    const s = (al_eq(xaAirVOpTag(ref), sym("blk-ref")) ? (blkidx.get(nth(1n, ref)) ?? null) : null);
    return xaAirOptLScScanU(rpo, blocks, blkidx, scanBodyP, b, null, insts, i, ni, tail(abArgs), inEdgesM, inCntM, ((s === null) ? abnormalM : mapPut(abnormalM, s, true)), hasCeM);
  } else if ((i < ni)) {
    const ins = al_vec_ref(insts, i);
    const op = xaAirInstOp(ins);
    if ((al_equal(op, "h.catch.enter") || al_eq(op, sym("h.catch.enter")))) {
      return xaAirOptLScScanU(rpo, blocks, blkidx, scanBodyP, b, null, insts, al_wrap((i + 1n)), ni, xaAirInstArgs(ins), inEdgesM, inCntM, abnormalM, mapPut(hasCeM, b, true));
    } else if ((al_equal(op, "h.case") || al_eq(op, sym("h.case")))) {
      return xaAirOptLScScanU(rpo, blocks, blkidx, scanBodyP, b, null, insts, al_wrap((i + 1n)), ni, xaAirInstArgs(ins), inEdgesM, inCntM, abnormalM, hasCeM);
    } else {
      return xaAirOptLScScanU(rpo, blocks, blkidx, scanBodyP, b, null, insts, al_wrap((i + 1n)), ni, null, inEdgesM, inCntM, abnormalM, hasCeM);
    }
  } else if ((rpo === null)) {
    return [inEdgesM, inCntM, abnormalM, hasCeM];
  } else {
    const nb = head(rpo);
    const blk = al_vec_ref(blocks, nb);
    const term = xaAirBlkTerm(blk);
    const is = (al_truthy(scanBodyP) ? xaAirBlkInsts(blk) : null);
    return xaAirOptLScScanU(tail(rpo), blocks, blkidx, scanBodyP, nb, ((term === null) ? null : xaAirTermArgs(term)), is, 0n, ((is === null) ? 0n : al_len(is)), null, inEdgesM, inCntM, abnormalM, hasCeM);
  }
}

/** Scans reachable blocks in RPO to collect exact incoming edge lists/counts and abnormal/catch metadata via `!map`. */
export function xaAirOptLScScanRpo(rpo: unknown, blocks: unknown, blkidx: unknown, scanBodyP: unknown, inEdgesM: unknown, inCntM: unknown, abnormalM: unknown, hasCeM: unknown): unknown {
  return xaAirOptLScScanU(rpo, blocks, blkidx, scanBodyP, 0n, null, null, 0n, 0n, null, (
    (al_len(inEdgesM) === 0n)
      ? new Map()
      : xaAirCopyToUmap(mapKeys(inEdgesM), inEdgesM, new Map())
  ), ((al_len(inCntM) === 0n) ? new Map() : xaAirCopyToUmap(mapKeys(inCntM), inCntM, new Map())), (
    (al_len(abnormalM) === 0n)
      ? new Map()
      : xaAirCopyToUmap(mapKeys(abnormalM), abnormalM, new Map())
  ), ((al_len(hasCeM) === 0n) ? new Map() : xaAirCopyToUmap(mapKeys(hasCeM), hasCeM, new Map())));
}

/**
 * Checks whether a single fact on a block parameter is safely preserved when substituted with `rep-facts` at AIR-L:
 * `"fix"` is always safe to drop; `("kind" K)` and `("tag" T)` require the exact fact on `rep-facts` (needed by atomic
 * and offset-checked ops); all other facts (ownership, immutability, range, len-of, noescape, unknown) stay protected.
 */
export function xaAirOptLScFactCompatP(f: unknown, repFacts: unknown): unknown {
  if (al_equal(f, "fix")) {
    return true;
  } else if ((pairp(f) && (al_equal(head(f), "kind") || al_equal(head(f), "tag")))) {
    return xaAirOptListHasEqP(repFacts, f);
  } else {
    return null;
  }
}

/** Checks whether every fact in `facts` is preserved by `rep-facts` during AIR-L block-parameter elimination. */
export function xaAirOptLScFactsCompatP(facts: unknown, repFacts: unknown): unknown {
  if ((facts === null)) {
    return true;
  } else if ((!(al_truthy(xaAirOptLScFactCompatP(head(facts), repFacts))))) {
    return null;
  } else {
    return xaAirOptLScFactsCompatP(tail(facts), repFacts);
  }
}

/** Checks whether a single fact is an AIR-L candidate (safe to inspect against `rep-facts`). */
export function xaAirOptLScDroppableFactP(f: unknown): unknown {
  return (al_equal(f, "fix") || (pairp(f) && (al_equal(head(f), "kind") || al_equal(head(f), "tag"))));
}

/**
 * Checks whether a fact list carries any ownership, immutability, range, len-of, noescape, or unknown fact
 * that is not guaranteed to be preserved when replacing a block parameter at AIR-L.
 */
export function xaAirOptLScProtectedFactP(facts: unknown): unknown {
  if ((facts === null)) {
    return null;
  } else if ((!al_truthy(xaAirOptLScDroppableFactP(head(facts))))) {
    return true;
  } else {
    return xaAirOptLScProtectedFactP(tail(facts));
  }
}

/** Builds a membership set of a block's formal parameter names to prevent simultaneous-param substitution cycles. */
export function xaAirOptLScBparamSet(bparams: unknown, acc: unknown): unknown {
  if ((bparams === null)) {
    return acc;
  } else {
    return xaAirOptLScBparamSet(tail(bparams), mapPut(acc, xaAirVParamName(head(bparams)), true));
  }
}

/** Checks whether every incoming edge slot j passes either self (pname) or a single agreeing 'var name; returns rep or nil. */
export function xaAirOptLScCheckParam(edges: unknown, j: unknown, pname: unknown, rep: unknown): unknown {
  if ((edges === null)) {
    return rep;
  } else {
    const arg = nth(j, head(edges));
    if ((!(al_eq(xaAirVOpTag(arg), sym("var"))))) {
      return null;
    } else {
      const aname = xaAirVOpArg1(arg);
      if (al_equal(aname, pname)) {
        return xaAirOptLScCheckParam(tail(edges), j, pname, rep);
      } else if ((rep === null)) {
        return xaAirOptLScCheckParam(tail(edges), j, pname, aname);
      } else if (al_equal(rep, aname)) {
        return xaAirOptLScCheckParam(tail(edges), j, pname, rep);
      } else {
        return null;
      }
    }
  }
}

/**
 * Inspects one block's parameters for trivial single-pred or loop-invariant SSA definitions; returns (kept mask subst any-drop).
 * Path-compresses rep through subst so long trivial chains always resolve in 1 hop, and guards immutable/unique/young reps.
 */
export function xaAirOptLScParamsLoop(bparams: unknown, j: unknown, edges: unknown, bpSet: unknown, bRpo: unknown, rpoNum: unknown, valtbl: unknown, origBlocks: unknown, mutM: unknown, keptAcc: unknown, maskAcc: unknown, subst: unknown, anyDrop: unknown): unknown {
  if ((bparams === null)) {
    return [reverse(keptAcc), reverse(maskAcc), subst, anyDrop];
  } else {
    const p = head(bparams);
    const pname = xaAirVParamName(p);
    const pty = xaAirVParamType(p);
    const pfacts = xaAirVParamFacts(p);
    const vfacts = xaAirVValFacts(pname, valtbl);
    const rootOp = xaWordLScResolveParam(
      pname,
      pty,
      pfacts,
      vfacts,
      edges,
      j,
      bpSet,
      bRpo,
      rpoNum,
      valtbl,
      origBlocks,
      mutM,
      subst
    );
    if ((!(rootOp === null))) {
      return xaAirOptLScParamsLoop(tail(bparams), al_wrap((j + 1n)), edges, bpSet, bRpo, rpoNum, valtbl, origBlocks, mutM, keptAcc, cons(null, maskAcc), mapPut(subst, pname, rootOp), true);
    } else {
      return xaAirOptLScParamsLoop(tail(bparams), al_wrap((j + 1n)), edges, bpSet, bRpo, rpoNum, valtbl, origBlocks, mutM, cons(p, keptAcc), cons(true, maskAcc), subst, anyDrop);
    }
  }
}

/** Collects all trivial and loop-invariant block parameters across reachable non-entry, non-handler blocks. */
export function xaAirOptLScFindElim(rpo: unknown, blocks: unknown, origBlocks: unknown, inEdgesM: unknown, abnormalM: unknown, rpoNum: unknown, valtbl: unknown, mutM: unknown, dropM: unknown, newBpM: unknown, subst: unknown): unknown {
  if ((rpo === null)) {
    return [dropM, newBpM, subst];
  } else {
    const b = head(rpo);
    const blk = al_vec_ref(blocks, b);
    const bparams = xaAirBlkParams(blk);
    if (((b === 0n) ||
      (bparams === null) ||
      abnormalM.has(b) ||
      al_truthy(xaAirOptTagsHasP(xaAirBlkAttrs(blk), "handler")))) {
      return xaAirOptLScFindElim(tail(rpo), blocks, origBlocks, inEdgesM, abnormalM, rpoNum, valtbl, mutM, dropM, newBpM, subst);
    } else {
      const edges = (inEdgesM.get(b) ?? null);
      if ((edges === null)) {
        return xaAirOptLScFindElim(tail(rpo), blocks, origBlocks, inEdgesM, abnormalM, rpoNum, valtbl, mutM, dropM, newBpM, subst);
      } else {
        const bpSet = xaAirOptLScBparamSet(bparams, new Map());
        const pr = xaAirOptLScParamsLoop(bparams, 0n, edges, bpSet, xaAirOptRnGet(rpoNum, b), rpoNum, valtbl, origBlocks, mutM, null, null, subst, null);
        if ((nth(3n, pr) === null)) {
          return xaAirOptLScFindElim(tail(rpo), blocks, origBlocks, inEdgesM, abnormalM, rpoNum, valtbl, mutM, dropM, newBpM, subst);
        } else {
          return xaAirOptLScFindElim(tail(rpo), blocks, origBlocks, inEdgesM, abnormalM, rpoNum, valtbl, mutM, mapPut(dropM, xaAirBlkName(blk), nth(1n, pr)), mapPut(newBpM, b, nth(0n, pr)), nth(2n, pr));
        }
      }
    }
  }
}

/** Filters a block-reference argument list according to a boolean keep-mask. */
export function xaAirOptLScFilterMask(args: unknown, mask: unknown, acc: unknown): unknown {
  if (((args === null) || (mask === null))) {
    return reverse(acc);
  } else {
    return xaAirOptLScFilterMask(tail(args), tail(mask), (al_truthy(head(mask)) ? cons(head(args), acc) : acc));
  }
}

/** Strips eliminated parameter slots from a single 'blk-ref operand without self-recursion. */
export function xaAirOptLScStripBlkref(opnd: unknown, dropM: unknown): unknown {
  if ((pairp(opnd) && al_eq(head(opnd), sym("blk-ref")))) {
    const mask = (dropM.get(nth(1n, opnd)) ?? null);
    if ((mask === null)) {
      return opnd;
    } else {
      return [sym("blk-ref"), nth(1n, opnd), xaAirOptLScFilterMask(nth(2n, opnd), mask, null)];
    }
  } else {
    return opnd;
  }
}

/** Strips eliminated parameter slots from a single 'blk-ref or 'sw-arm operand. */
export function xaAirOptLScStripOp(opnd: unknown, dropM: unknown): unknown {
  if ((!pairp(opnd))) {
    return opnd;
  } else {
    const tag = head(opnd);
    if (al_eq(tag, sym("blk-ref"))) {
      return xaAirOptLScStripBlkref(opnd, dropM);
    } else if (al_eq(tag, sym("sw-arm"))) {
      const bref = nth(2n, opnd);
      const nbref = xaAirOptLScStripBlkref(bref, dropM);
      if (al_eq(nbref, bref)) {
        return opnd;
      } else {
        return [sym("sw-arm"), nth(1n, opnd), nbref];
      }
    } else {
      return opnd;
    }
  }
}

/** Strips eliminated parameter slots across a terminator's operand list, preserving identity when unchanged. */
export function xaAirOptLScStripOps(ops: unknown, dropM: unknown, acc: unknown, chg: unknown): unknown {
  if ((ops === null)) {
    if (al_truthy(chg)) {
      return reverse(acc);
    } else {
      return null;
    }
  } else {
    const o0 = head(ops);
    const o1 = xaAirOptLScStripOp(o0, dropM);
    return xaAirOptLScStripOps(tail(ops), dropM, cons(o1, acc), (al_truthy(chg) ? chg : al_bool((!(al_eq(o0, o1))))));
  }
}

/** Rewrites a terminator's blk-ref argument lists to match stripped target block parameters. */
export function xaAirOptLScStripTerm(term: unknown, dropM: unknown): unknown {
  if (((term === null) || (al_len(dropM) === 0n))) {
    return term;
  } else {
    const args = xaAirTermArgs(term);
    const nargs = xaAirOptLScStripOps(args, dropM, null, null);
    if ((nargs === null)) {
      return term;
    } else {
      return xaAirMkTerm(xaAirTermOp(term), nargs, xaAirTermSrc(term), xaAirTermAttrs(term));
    }
  }
}

/**
 * Applies eliminated block params, stripped edge args, and transitive substitutions (parameter `len-of` facts too)
 * across reachable blocks.
 */
export function xaAirOptLScApplyRpo(rpo: unknown, blocks: unknown, dropM: unknown, newBpM: unknown, subst: unknown, blksM: unknown): unknown {
  if ((rpo === null)) {
    return blksM;
  } else {
    const b = head(rpo);
    const blk = al_vec_ref(blocks, b);
    const bp0 = (newBpM.has(b) ? (newBpM.get(b) ?? null) : xaAirBlkParams(blk));
    const bp1 = xaAirOptSubstParams(bp0, subst);
    const hasNbp = (al_bool(newBpM.has(b)) || al_bool((!(al_eq(bp1, bp0)))));
    const insts0 = xaAirBlkInsts(blk);
    const insts1 = xaAirOptSubstInstsIfChanged(insts0, 0n, al_len(insts0), subst);
    const term0 = xaAirBlkTerm(blk);
    const term1 = xaAirOptLScStripTerm(term0, dropM);
    const term2 = xaAirOptSubstTerm(term1, subst);
    const nblksM = (
      (al_truthy(hasNbp) || (!(al_eq(insts1, insts0))) || (!(al_eq(term2, term0))))
        ? mapPut(blksM, b, xaAirMkBlk(b, xaAirBlkName(blk), bp1, insts1, term2, xaAirBlkAttrs(blk)))
        : blksM
    );
    return xaAirOptLScApplyRpo(tail(rpo), blocks, dropM, newBpM, subst, nblksM);
  }
}

/** Looks up a block's latest version from an edit overlay map or falls back to the original block vector. */
export function xaAirOptLScBlkAt(b: unknown, blocks: unknown, blksM: unknown): unknown {
  const eb = (blksM.get(b) ?? null);
  if ((eb === null)) {
    return al_vec_ref(blocks, b);
  } else {
    return eb;
  }
}

/** Checks whether target block tblk has compatible attributes for merging into a predecessor with cold flag cur-cold. */
export function xaAirOptLScMergeAttrsOkP(tattrs: unknown, curCold: unknown): unknown {
  return (
    (tattrs === null)
      ? true
      : (
        al_truthy(curCold)
          ? (pairp(tattrs) ? ((tail(tattrs) === null) ? xaAirOptTagsHasP(tattrs, "cold") : null) : null)
          : null
      )
  );
}

/** Checks whether a block's first instruction is a pinned op (such as h.refine) that must stay in the leading prefix. */
export function xaAirOptLScStartsPinnedP(insts: unknown): unknown {
  if ((al_len(insts) <= 0n)) {
    return null;
  } else {
    const op = xaAirInstOp(al_vec_ref(insts, 0n));
    const opstr = (stringp(op) ? op : al_str(op));
    const info = xaAirOpInfo(opstr);
    return (al_bool((!(info === null))) && al_bool((!((nth(5n, info) & 4n) === 0n))));
  }
}

/** Checks if a terminator is a parameterless unconditional jump and returns its target block ID, or nil. */
export function xaAirOptLScJumpTargetId(term: unknown, blkidx: unknown): unknown {
  if (((!(term === null)) && al_equal(al_str(xaAirTermOp(term)), "jump"))) {
    const targs = xaAirTermArgs(term);
    if ((pairp(targs) &&
      (tail(targs) === null) &&
      al_eq(xaAirVOpTag(head(targs)), sym("blk-ref")) &&
      (xaAirVOpArg2(head(targs)) === null))) {
      return (blkidx.get(xaAirVOpArg1(head(targs))) ?? null);
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Follows a chain of single-predecessor parameterless unconditional jumps from head block b, absorbing each target. */
export function xaAirOptLScMergeChain(b: unknown, curTerm: unknown, curCold: unknown, curHasCe: unknown, revAcc: unknown, blocks: unknown, blksM: unknown, blkidx: unknown, inCntM: unknown, abnormalM: unknown, hasCeM: unknown, absorbed: unknown, mergedAny: unknown): unknown {
  const tid = (al_truthy(curHasCe) ? null : xaAirOptLScJumpTargetId(curTerm, blkidx));
  if (((tid === null) ||
    (tid === 0n) ||
    (tid === b) ||
    absorbed.has(tid) ||
    abnormalM.has(tid) ||
    (!(al_equal((inCntM.get(tid) ?? null), 1n))))) {
    return [revAcc, curTerm, absorbed, mergedAny];
  } else {
    const tblk = xaAirOptLScBlkAt(tid, blocks, blksM);
    const tparams = xaAirBlkParams(tblk);
    const tattrs = xaAirBlkAttrs(tblk);
    const ti = xaAirBlkInsts(tblk);
    const predNonempty = (
      al_truthy(mergedAny)
        ? pairp(revAcc)
        : al_bool((al_len(xaAirBlkInsts(xaAirOptLScBlkAt(b, blocks, blksM))) > 0n))
    );
    if (((!(tparams === null)) ||
      (!(al_truthy(xaAirOptLScMergeAttrsOkP(tattrs, curCold)))) ||
      (al_truthy(predNonempty) && al_truthy(xaAirOptLScStartsPinnedP(ti))))) {
      return [revAcc, curTerm, absorbed, mergedAny];
    } else {
      const baseRev = (
        al_truthy(mergedAny)
          ? revAcc
          : (() => {
            const bi = xaAirBlkInsts(xaAirOptLScBlkAt(b, blocks, blksM));
            return xaAirOptVecToRevList(bi, 0n, al_len(bi), null);
          })()
      );
      const nrev = xaAirOptVecToRevList(ti, 0n, al_len(ti), baseRev);
      return xaAirOptLScMergeChain(b, xaAirBlkTerm(tblk), curCold, al_bool(hasCeM.has(tid)), nrev, blocks, blksM, blkidx, inCntM, abnormalM, hasCeM, mapPut(absorbed, tid, true), true);
    }
  }
}

/** Merges single-predecessor unconditional-jump blocks in forward RPO order (always starting at chain heads). */
export function xaAirOptLScMergeRpo(rpo: unknown, blocks: unknown, blksM: unknown, blkidx: unknown, inCntM: unknown, abnormalM: unknown, hasCeM: unknown, mergedM: unknown, absorbed: unknown): unknown {
  if ((rpo === null)) {
    return cons(mergedM, absorbed);
  } else {
    const b = head(rpo);
    if (absorbed.has(b)) {
      return xaAirOptLScMergeRpo(tail(rpo), blocks, blksM, blkidx, inCntM, abnormalM, hasCeM, mergedM, absorbed);
    } else {
      const blk = xaAirOptLScBlkAt(b, blocks, blksM);
      const coldP = xaAirOptTagsHasP(xaAirBlkAttrs(blk), "cold");
      const mc = xaAirOptLScMergeChain(b, xaAirBlkTerm(blk), coldP, al_bool(hasCeM.has(b)), null, blocks, blksM, blkidx, inCntM, abnormalM, hasCeM, absorbed, null);
      if ((nth(3n, mc) === null)) {
        return xaAirOptLScMergeRpo(tail(rpo), blocks, blksM, blkidx, inCntM, abnormalM, hasCeM, mergedM, absorbed);
      } else {
        const nblk = xaAirMkBlk(
          b,
          xaAirBlkName(blk),
          xaAirBlkParams(blk),
          xaAirListToVec(reverse(nth(0n, mc))),
          nth(1n, mc),
          xaAirBlkAttrs(blk)
        );
        return xaAirOptLScMergeRpo(tail(rpo), blocks, blksM, blkidx, inCntM, abnormalM, hasCeM, mapPut(mergedM, b, nblk), nth(2n, mc));
      }
    }
  }
}

/** Compacts surviving reachable, non-absorbed blocks contiguously from 0 while recording old-to-new IDs and blkidx. */
export function xaAirOptLScCompactLoop(blocks: unknown, b: unknown, nb: unknown, rpoNum: unknown, blksM: unknown, mergedM: unknown, absorbed: unknown, nextId: unknown, acc: unknown, blkidx: unknown, idMap: unknown): unknown {
  if ((b >= nb)) {
    return [xaAirListToVec(reverse(acc)), blkidx, idMap];
  } else if ((((b === 0n) || al_truthy(xaAirOptRnHas(rpoNum, b))) && (!absorbed.has(b)))) {
    const mb = (mergedM.get(b) ?? null);
    const blk0 = ((!(mb === null)) ? mb : xaAirOptLScBlkAt(b, blocks, blksM));
    const bname = xaAirBlkName(blk0);
    const nblk = (
      (xaAirBlkId(blk0) === nextId)
        ? blk0
        : xaAirMkBlk(
          nextId,
          bname,
          xaAirBlkParams(blk0),
          xaAirBlkInsts(blk0),
          xaAirBlkTerm(blk0),
          xaAirBlkAttrs(blk0)
        )
    );
    return xaAirOptLScCompactLoop(blocks, al_wrap((b + 1n)), nb, rpoNum, blksM, mergedM, absorbed, al_wrap((nextId + 1n)), cons(nblk, acc), mapPut(blkidx, bname, nextId), ((idMap === null) ? null : mapPut(idMap, b, nextId)));
  } else {
    return xaAirOptLScCompactLoop(blocks, al_wrap((b + 1n)), nb, rpoNum, blksM, mergedM, absorbed, nextId, acc, blkidx, idMap);
  }
}

/**
 * Runs AIR-L trivial/loop-invariant block-parameter elimination, single-predecessor jump block merging,
 * and unreachable-block compaction; returns (blocks blkidx changed rpo-pair).
 */
export function xaAirOptLSimpCfgCore(blocks: unknown, origBlocks: unknown, blkidx: unknown, valtbl: unknown, rrOpt: unknown, hasHnd: unknown, hasHcase: unknown): unknown {
  const nb = al_len(blocks);
  if ((nb <= 1n)) {
    return [blocks, blkidx, null, ((nb === 1n) ? cons([0n], mapPut(new Map(), 0n, 0n)) : null)];
  } else {
    const rr = ((rrOpt === null) ? xaAirOptBlksRpoOpt(blocks, blkidx, hasHnd) : rrOpt);
    const rpo = head(rr);
    const rpoNum = tail(rr);
    const sc = xaAirOptLScScanRpo(rpo, blocks, blkidx, (al_truthy(hasHnd) ? hasHnd : hasHcase), new Map(), new Map(), new Map(), new Map());
    const inEdgesM = nth(0n, sc);
    const inCntM = nth(1n, sc);
    const abnormalM = nth(2n, sc);
    const hasCeM = nth(3n, sc);
    const rw = (
      (al_truthy(hasHnd) || al_truthy(hasHcase))
        ? null
        : xaAirOptLPairFirst(blocks, blkidx, inCntM, valtbl)
    );
    const bs = ((rw === null) ? blocks : xaAirOptHMergeBlks(blocks, 0n, nb, rw, null));
    const rr1 = ((rw === null) ? rr : xaAirOptBlksRpoOpt(bs, blkidx, null));
    const rpo1 = head(rr1);
    const rn1 = tail(rr1);
    const mutM = xaAirOptLScBuildMutSet(origBlocks, inEdgesM, valtbl);
    const el = xaAirOptLScFindElim(rpo1, bs, origBlocks, inEdgesM, abnormalM, rn1, valtbl, mutM, new Map(), new Map(), new Map());
    const dropM = nth(0n, el);
    const newBpM = nth(1n, el);
    const subst = nth(2n, el);
    const blksM = (
      (al_len(dropM) === 0n)
        ? new Map()
        : xaAirOptLScApplyRpo(rpo1, bs, dropM, newBpM, subst, new Map())
    );
    const mr = xaAirOptLScMergeRpo(rpo1, bs, blksM, blkidx, inCntM, abnormalM, hasCeM, new Map(), new Map());
    const mergedM = head(mr);
    const absorbed = tail(mr);
    const hasUnreach = al_bool((xaAirOptRnCount(rn1) < nb));
    if (((al_len(dropM) === 0n) && (al_len(mergedM) === 0n) && (!al_truthy(hasUnreach)))) {
      return [bs, blkidx, al_bool((!(rw === null))), rr1];
    } else {
      const cp = xaAirOptLScCompactLoop(bs, 0n, nb, rn1, blksM, mergedM, absorbed, 0n, null, new Map(), xaAirOptIdmInit(nb));
      const nblks = nth(0n, cp);
      const nblkidx = nth(1n, cp);
      const idMap = xaAirOptIdmTable(nb, rn1, absorbed, nth(2n, cp));
      const nrpo = xaAirOptRemapRpo(rpo1, idMap, null);
      const nrpoNum = xaAirOptRpoRank(nrpo, al_len(nblks));
      return [nblks, nblkidx, true, cons(nrpo, nrpoNum)];
    }
  }
}

/** Extracts `(cond-var h-id c-id)` from a 0-arg `br` terminator between two distinct non-self blocks, else nil. */
export function xaAirOptLFdBr(blk: unknown, b: unknown, blkidx: unknown): unknown {
  const term = xaAirBlkTerm(blk);
  if (((term === null) ||
    (!(al_equal((() => {
      const o = xaAirTermOp(term);
      if (stringp(o)) {
        return o;
      } else {
        return al_str(o);
      }
    })(), "br"))))) {
    return null;
  } else {
    const targs = xaAirTermArgs(term);
    const c = nth(0n, targs);
    const tr = nth(1n, targs);
    const fr = nth(2n, targs);
    if ((al_eq(xaAirVOpTag(c), sym("var")) &&
      al_eq(xaAirVOpTag(tr), sym("blk-ref")) &&
      (xaAirVOpArg2(tr) === null) &&
      al_eq(xaAirVOpTag(fr), sym("blk-ref")) &&
      (xaAirVOpArg2(fr) === null))) {
      const hi = (blkidx.get(xaAirVOpArg1(tr)) ?? null);
      const ci = (blkidx.get(xaAirVOpArg1(fr)) ?? null);
      if (((!(hi === null)) &&
        (!(ci === null)) &&
        (!(hi === ci)) &&
        (!(hi === b)) &&
        (!(ci === b)) &&
        (hi > 0n) &&
        (ci > 0n))) {
        return [xaAirVOpArg1(c), hi, ci];
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

/** Extracts `(tgt-id . edge-args)` from an unconditional `jump` terminator, else nil. */
export function xaAirOptLFdJump(blk: unknown, blkidx: unknown): unknown {
  const term = xaAirBlkTerm(blk);
  if (((term === null) ||
    (!(al_equal((() => {
      const o = xaAirTermOp(term);
      if (stringp(o)) {
        return o;
      } else {
        return al_str(o);
      }
    })(), "jump"))))) {
    return null;
  } else {
    const r = head(xaAirTermArgs(term));
    if (al_eq(xaAirVOpTag(r), sym("blk-ref"))) {
      const tid = (blkidx.get(xaAirVOpArg1(r)) ?? null);
      if (((!(tid === null)) && (tid > 0n))) {
        return cons(tid, xaAirVOpArg2(r));
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

/**
 * Fast zero-map probe checking whether any block in `blocks` starts two consecutive diamond shapes
 * `P->(h1,c1)->j1->(h2,c2)->j2` whose join `j1` has at most 3 instructions.
 */
export function xaAirOptLFdHasCandP(blocks: unknown, b: unknown, nb: unknown, blkidx: unknown): unknown {
  if ((b >= nb)) {
    return null;
  } else {
    const br1 = xaAirOptLFdBr(al_vec_ref(blocks, b), b, blkidx);
    if ((br1 === null)) {
      return xaAirOptLFdHasCandP(blocks, al_wrap((b + 1n)), nb, blkidx);
    } else {
      const j1a = xaAirOptLFdJump(al_vec_ref(blocks, nth(1n, br1)), blkidx);
      const j1b = ((j1a === null) ? null : xaAirOptLFdJump(al_vec_ref(blocks, nth(2n, br1)), blkidx));
      if (((!(j1b === null)) && (head(j1a) === head(j1b)))) {
        const bj1 = al_vec_ref(blocks, head(j1a));
        const br2 = ((al_len(xaAirBlkInsts(bj1)) <= 3n) ? xaAirOptLFdBr(bj1, head(j1a), blkidx) : null);
        if ((br2 === null)) {
          return xaAirOptLFdHasCandP(blocks, al_wrap((b + 1n)), nb, blkidx);
        } else {
          const j2a = xaAirOptLFdJump(al_vec_ref(blocks, nth(1n, br2)), blkidx);
          const j2b = ((j2a === null) ? null : xaAirOptLFdJump(al_vec_ref(blocks, nth(2n, br2)), blkidx));
          if (((!(j2b === null)) && (head(j2a) === head(j2b)))) {
            return true;
          } else {
            return xaAirOptLFdHasCandP(blocks, al_wrap((b + 1n)), nb, blkidx);
          }
        }
      } else {
        return xaAirOptLFdHasCandP(blocks, al_wrap((b + 1n)), nb, blkidx);
      }
    }
  }
}

/**
 * Tail-recursive counting worklist: `ops` is the operand list being scanned and `rest` the stack of operand lists
 * suspended at a nested blk-ref or sw-arm, keeping the nested walk free of non-tail direct self-recursion.
 */
export function xaAirOptLFdUseOpsWl(ops: unknown, rest: unknown, want: unknown, um: unknown): unknown {
  if ((ops === null)) {
    if ((rest === null)) {
      return um;
    } else {
      return xaAirOptLFdUseOpsWl(head(rest), tail(rest), want, um);
    }
  } else {
    const o = head(ops);
    const tg = (pairp(o) ? head(o) : null);
    if (al_eq(tg, sym("var"))) {
      const nm = nth(1n, o);
      if (((!(want === null)) && (!want.has(nm)))) {
        return xaAirOptLFdUseOpsWl(tail(ops), rest, want, um);
      } else {
        const c = (um.get(nm) ?? null);
        return xaAirOptLFdUseOpsWl(tail(ops), rest, want, mapPut(um, nm, ((c === null) ? 1n : al_wrap((c + 1n)))));
      }
    } else if (al_eq(tg, sym("blk-ref"))) {
      return xaAirOptLFdUseOpsWl(nth(2n, o), cons(tail(ops), rest), want, um);
    } else if ((al_eq(tg, sym("sw-arm")) && pairp(nth(2n, o)) && al_eq(head(nth(2n, o)), sym("blk-ref")))) {
      return xaAirOptLFdUseOpsWl(nth(2n, nth(2n, o)), cons(tail(ops), rest), want, um);
    } else {
      return xaAirOptLFdUseOpsWl(tail(ops), rest, want, um);
    }
  }
}

/** Increments SSA var use counts in `um` for an operand list (only for vars in `want` when `want` is non-nil). */
export function xaAirOptLFdUseOps(ops: unknown, want: unknown, um: unknown): unknown {
  return xaAirOptLFdUseOpsWl(ops, null, want, um);
}

/** Records canonical unattributed `l.eq`/`l.ne` definitions in `eq-m` across one block's instructions. */
export function xaAirOptLFdScanEq(insts: unknown, i: unknown, n: unknown, eqM: unknown): unknown {
  if ((i >= n)) {
    return eqM;
  } else {
    const ins = al_vec_ref(insts, i);
    const op0 = xaAirInstOp(ins);
    const op = (stringp(op0) ? op0 : al_str(op0));
    const dsts = xaAirInstDsts(ins);
    const args = xaAirInstArgs(ins);
    const eq1 = (
      (pairp(dsts) &&
        (tail(dsts) === null) &&
        (xaAirInstAttrs(ins) === null) &&
        (al_equal(op, "l.eq") || al_equal(op, "l.ne")) &&
        pairp(args) &&
        pairp(tail(args)))
        ? (() => {
          const k = xaAirOptGvnTestKey(op, nth(0n, args), nth(1n, args));
          if ((k === null)) {
            return eqM;
          } else {
            return mapPut(eqM, xaAirVDstName(head(dsts)), k);
          }
        })()
        : eqM
    );
    return xaAirOptLFdScanEq(insts, al_wrap((i + 1n)), n, eq1);
  }
}

/** Adds single-dst names of `insts` to `want` so global use counting ignores unrelated SSA variables. */
export function xaAirOptLFdAddWant(insts: unknown, i: unknown, n: unknown, want: unknown): unknown {
  if ((i >= n)) {
    return want;
  } else {
    const dsts = xaAirInstDsts(al_vec_ref(insts, i));
    return xaAirOptLFdAddWant(insts, al_wrap((i + 1n)), n, ((pairp(dsts) && (tail(dsts) === null)) ? mapPut(want, xaAirVDstName(head(dsts)), true) : want));
  }
}

/** Counts incoming terminator edges into each block id. */
export function xaAirOptLFdIncntOps(ops: unknown, blkidx: unknown, ic: unknown): unknown {
  if ((ops === null)) {
    return ic;
  } else {
    const o = head(ops);
    const tg = (pairp(o) ? head(o) : null);
    const bref = (al_eq(tg, sym("blk-ref")) ? o : ((al_eq(tg, sym("sw-arm")) && pairp(nth(2n, o)) && al_eq(head(nth(2n, o)), sym("blk-ref"))) ? nth(2n, o) : null));
    const tid = ((bref === null) ? null : (blkidx.get(nth(1n, bref)) ?? null));
    return xaAirOptLFdIncntOps(tail(ops), blkidx, (
      (tid === null)
        ? ic
        : (() => {
          const c = (ic.get(tid) ?? null);
          return mapPut(ic, tid, ((c === null) ? 1n : al_wrap((c + 1n))));
        })()
    ));
  }
}

/** Pass 1: builds `in-cnt-m` and `eq-def-m` across all blocks without counting unrelated SSA variable uses. */
export function xaAirOptLFdAnalyze1(blocks: unknown, b: unknown, nb: unknown, blkidx: unknown, ic: unknown, eqM: unknown): unknown {
  if ((b >= nb)) {
    return cons(ic, eqM);
  } else {
    const blk = al_vec_ref(blocks, b);
    const insts = xaAirBlkInsts(blk);
    const term = xaAirBlkTerm(blk);
    const targs = ((term === null) ? null : xaAirTermArgs(term));
    return xaAirOptLFdAnalyze1(blocks, al_wrap((b + 1n)), nb, blkidx, xaAirOptLFdIncntOps(targs, blkidx, ic), xaAirOptLFdScanEq(insts, 0n, al_len(insts), eqM));
  }
}

/**
 * Collects dst names of candidate diamond joins `j1` whose branch condition matches their predecessor diamond's,
 * returning `(want . any-candidate)` so a 0-instruction `j1` still reports a candidate and fusion stays local.
 */
export function xaAirOptLFdCollectWant(blocks: unknown, b: unknown, nb: unknown, blkidx: unknown, ic: unknown, eqM: unknown, want: unknown, cand: unknown): unknown {
  if ((b >= nb)) {
    return cons(want, cand);
  } else {
    const br1 = xaAirOptLFdBr(al_vec_ref(blocks, b), b, blkidx);
    if ((br1 === null)) {
      return xaAirOptLFdCollectWant(blocks, al_wrap((b + 1n)), nb, blkidx, ic, eqM, want, cand);
    } else {
      const h1 = nth(1n, br1);
      const c1b = nth(2n, br1);
      const j1a = (
        (al_equal((ic.get(h1) ?? null), 1n) && al_equal((ic.get(c1b) ?? null), 1n))
          ? xaAirOptLFdJump(al_vec_ref(blocks, h1), blkidx)
          : null
      );
      const j1b = ((j1a === null) ? null : xaAirOptLFdJump(al_vec_ref(blocks, c1b), blkidx));
      if (((!(j1b === null)) && (head(j1a) === head(j1b)) && al_equal((ic.get(head(j1a)) ?? null), 2n))) {
        const j1 = head(j1a);
        const bj1 = al_vec_ref(blocks, j1);
        const j1i = xaAirBlkInsts(bj1);
        const br2 = ((al_len(j1i) <= 3n) ? xaAirOptLFdBr(bj1, j1, blkidx) : null);
        if (((!(br2 === null)) && al_truthy(xaAirOptLFdSameCondP(nth(0n, br1), nth(0n, br2), eqM)))) {
          return xaAirOptLFdCollectWant(blocks, al_wrap((b + 1n)), nb, blkidx, ic, eqM, xaAirOptLFdAddWant(j1i, 0n, al_len(j1i), want), true);
        } else {
          return xaAirOptLFdCollectWant(blocks, al_wrap((b + 1n)), nb, blkidx, ic, eqM, want, cand);
        }
      } else {
        return xaAirOptLFdCollectWant(blocks, al_wrap((b + 1n)), nb, blkidx, ic, eqM, want, cand);
      }
    }
  }
}

/**
 * Counts uses inside one block's instruction range `i..n`, restricted to the tiny `want` set of
 * candidate join-block SSA values so unrelated variables never enter the count map.
 */
export function xaAirOptLFdCountWantInsts(insts: unknown, i: unknown, n: unknown, want: unknown, um: unknown): unknown {
  if ((i >= n)) {
    return um;
  } else {
    return xaAirOptLFdCountWantInsts(insts, al_wrap((i + 1n)), n, want, xaAirOptLFdUseOps(xaAirInstArgs(al_vec_ref(insts, i)), want, um));
  }
}

/** Counts uses across all blocks restricted to `want`. */
export function xaAirOptLFdCountWant(blocks: unknown, b: unknown, nb: unknown, want: unknown, um: unknown): unknown {
  if ((b >= nb)) {
    return um;
  } else {
    const blk = al_vec_ref(blocks, b);
    const insts = xaAirBlkInsts(blk);
    const u1 = xaAirOptLFdCountWantInsts(insts, 0n, al_len(insts), want, um);
    const term = xaAirBlkTerm(blk);
    return xaAirOptLFdCountWant(blocks, al_wrap((b + 1n)), nb, want, ((term === null) ? u1 : xaAirOptLFdUseOps(xaAirTermArgs(term), want, u1)));
  }
}

/** Counts only candidate join definitions used by an arm; unrelated SSA values need no counts. */
export function xaAirOptLFdBlkUses(blk: unknown, want: unknown): unknown {
  const insts = xaAirBlkInsts(blk);
  const u1 = xaAirOptLFdCountWantInsts(insts, 0n, al_len(insts), want, new Map());
  const term = xaAirBlkTerm(blk);
  if ((term === null)) {
    return u1;
  } else {
    return xaAirOptLFdUseOps(xaAirTermArgs(term), want, u1);
  }
}

/**
 * Partitions `j1`'s instructions into `(h-insts . c-insts)` (dropping the redundant `br` condition `c2`),
 * returning nil if any instruction has effects or escapes beyond a single successor arm (`h2` or `c2b`).
 */
export function xaAirOptLFdSplitJ1(insts: unknown, i: unknown, n: unknown, c2: unknown, um: unknown, uh2: unknown, uc2: unknown, hAcc: unknown, cAcc: unknown): unknown {
  if ((i >= n)) {
    return cons(reverse(hAcc), reverse(cAcc));
  } else {
    const ins = al_vec_ref(insts, i);
    const dsts = xaAirInstDsts(ins);
    const op0 = xaAirInstOp(ins);
    const op = (stringp(op0) ? op0 : al_str(op0));
    const d0 = ((pairp(dsts) && (tail(dsts) === null)) ? xaAirVDstName(head(dsts)) : null);
    if ((d0 === null)) {
      return null;
    } else if ((al_equal(d0, c2) && al_equal((um.get(d0) ?? null), 1n))) {
      return xaAirOptLFdSplitJ1(insts, al_wrap((i + 1n)), n, c2, um, uh2, uc2, hAcc, cAcc);
    } else if ((!((xaAirInstAttrs(ins) === null) && al_truthy(xaAirOptDcePureFastP(op))))) {
      return null;
    } else {
      const tot = (um.get(d0) ?? null);
      const nh = (uh2.get(d0) ?? null);
      const nc = (uc2.get(d0) ?? null);
      if (((!(nc === null)) && (nh === null) && al_equal(tot, nc))) {
        return xaAirOptLFdSplitJ1(insts, al_wrap((i + 1n)), n, c2, um, uh2, uc2, hAcc, cons(ins, cAcc));
      } else if (((!(nh === null)) && (nc === null) && al_equal(tot, nh))) {
        return xaAirOptLFdSplitJ1(insts, al_wrap((i + 1n)), n, c2, um, uh2, uc2, cons(ins, hAcc), cAcc);
      } else {
        return null;
      }
    }
  }
}

/** Builds substitution map `param-name -> arg-op` from block parameters and edge arguments. */
export function xaAirOptLFdSubstMap(params: unknown, args: unknown, sm: unknown): unknown {
  if (((params === null) || (args === null))) {
    return sm;
  } else {
    return xaAirOptLFdSubstMap(tail(params), tail(args), mapPut(sm, xaAirVParamName(head(params)), head(args)));
  }
}

/** Appends vector `v` of instructions onto reverse accumulator `acc` (optionally substituting with `sm`). */
export function xaAirOptLFdAppendVec(v: unknown, i: unknown, n: unknown, sm: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    const ins = al_vec_ref(v, i);
    return xaAirOptLFdAppendVec(v, al_wrap((i + 1n)), n, sm, cons(((sm === null) ? ins : xaAirOptSubstInst(ins, sm)), acc));
  }
}

/** Appends list `ls` of instructions onto reverse accumulator `acc` (optionally substituting with `sm`). */
export function xaAirOptLFdAppendList(ls: unknown, sm: unknown, acc: unknown): unknown {
  if ((ls === null)) {
    return acc;
  } else {
    const ins = head(ls);
    return xaAirOptLFdAppendList(tail(ls), sm, cons(((sm === null) ? ins : xaAirOptSubstInst(ins, sm)), acc));
  }
}

/** Substitutes an operand list with `sm` (or returns `args` unchanged when `sm` is nil). */
export function xaAirOptLFdSubstOps(args: unknown, sm: unknown, acc: unknown): unknown {
  if ((sm === null)) {
    return args;
  } else if ((args === null)) {
    return reverse(acc);
  } else {
    return xaAirOptLFdSubstOps(tail(args), sm, cons(xaAirOptSubstOp(head(args), sm), acc));
  }
}

/** True when two branch condition vars `c1` and `c2` are provably identical (`eq` or same pure `l.eq`/`l.ne` key). */
export function xaAirOptLFdSameCondP(c1: unknown, c2: unknown, eqM: unknown): unknown {
  return (
    al_equal(c1, c2)
      ? true
      : (() => {
        const k1 = (eqM.get(c1) ?? null);
        return (al_bool((!(k1 === null))) && al_equal(k1, (eqM.get(c2) ?? null)));
      })()
  );
}

/** True when a block has no handler or loop-header attribute. */
export function xaAirOptLFdPlainBlkP(blk: unknown): unknown {
  const a = xaAirBlkAttrs(blk);
  return (
    al_bool((!(al_truthy(xaAirOptTagsHasP(a, "handler"))))) &&
    al_bool((!(al_truthy(xaAirOptTagsHasP(a, "loop-header")))))
  );
}

/** Looks up current version of block `id` in `blks-m` fallback `blocks`. */
export function xaAirOptLFdGetBlk(id: unknown, blocks: unknown, blksM: unknown): unknown {
  const b = (blksM.get(id) ?? null);
  if ((b === null)) {
    return al_vec_ref(blocks, id);
  } else {
    return b;
  }
}

/** True when every edge argument in `args` is a `'var` operand (preserving var-only ops and `h.refine` dominance). */
export function xaAirOptLFdAllVarsP(args: unknown): unknown {
  if ((args === null)) {
    return true;
  } else if (al_eq(xaAirVOpTag(head(args)), sym("var"))) {
    return xaAirOptLFdAllVarsP(tail(args));
  } else {
    return null;
  }
}

/**
 * Rejects a join parameter whose value cannot be carried across the second diamond's arms once fused:
 * a `ptr` param would be re-read after an intervening safepoint (Rule P1) and any non-droppable fact
 * (`unique`, `young`, arena/immutable ownership) stops holding once the incoming value outlives the join.
 */
export function xaAirOptLFdParamFusableP(p: unknown): unknown {
  return (
    al_bool((!(al_truthy(xaAirVTypeIsP(xaAirVParamType(p), "ptr"))))) &&
    al_bool((!al_truthy(xaAirOptLScProtectedFactP(xaAirVParamFacts(p)))))
  );
}

/** Gates a join's whole parameter list for fusion, symmetric with `xa-air-opt-l-sc-params-loop`'s rejections. */
export function xaAirOptLFdParamsFusableP(ps: unknown): unknown {
  if ((ps === null)) {
    return true;
  } else if (al_truthy(xaAirOptLFdParamFusableP(head(ps)))) {
    return xaAirOptLFdParamsFusableP(tail(ps));
  } else {
    return null;
  }
}

/**
 * True when an instruction ends the lifetime of a value a fused arm would carry past it: `h.arena.exit`
 * kills every val of the closing arena region and a consuming reuse op invalidates its unique operand.
 */
export function xaAirOptLFdKillsCarriedP(ins: unknown): unknown {
  const op0 = xaAirInstOp(ins);
  const opstr = (stringp(op0) ? op0 : al_str(op0));
  return (
    al_equal(opstr, "h.arena.exit")
      ? true
      : ((!((xaAirVOpFlags(xaAirOpInfo(opstr)) & 64n) === 0n)) ? true : xaAirVIsConsumingP(ins))
  );
}

/** Scans `insts[i..n)` for any instruction that would kill a join-parameter value carried into the fused terminator. */
export function xaAirOptLFdKillsCarriedInstsP(insts: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else if (al_truthy(xaAirOptLFdKillsCarriedP(al_vec_ref(insts, i)))) {
    return true;
  } else {
    return xaAirOptLFdKillsCarriedInstsP(insts, al_wrap((i + 1n)), n);
  }
}

/** True when either second-diamond arm kills a value that the join parameters would carry to the new terminator. */
export function xaAirOptLFdArmsKillP(h2i: unknown, c2i: unknown): unknown {
  return al_or(
    xaAirOptLFdKillsCarriedInstsP(h2i, 0n, al_len(h2i)),
    () => xaAirOptLFdKillsCarriedInstsP(c2i, 0n, al_len(c2i))
  );
}

/**
 * Attempts to fuse consecutive same-condition diamonds starting at header `p` (`c1`, `h1`, `c1b` -> `j1` -> ...).
 * Returns `(list blks-m dead-m fused-p)`.
 */
export function xaAirOptLFdFuseFrom(p: unknown, c1: unknown, h1: unknown, c1b: unknown, blocks: unknown, blkidx: unknown, ic: unknown, um: unknown, eqM: unknown, blksM: unknown, deadM: unknown, fused: unknown): unknown {
  const bh1 = xaAirOptLFdGetBlk(h1, blocks, blksM);
  const bc1 = xaAirOptLFdGetBlk(c1b, blocks, blksM);
  const j1a = xaAirOptLFdJump(bh1, blkidx);
  const j1b = ((j1a === null) ? null : xaAirOptLFdJump(bc1, blkidx));
  if (((j1b === null) || (!(head(j1a) === head(j1b))))) {
    return [blksM, deadM, fused];
  } else {
    const j1 = head(j1a);
    const bj1 = xaAirOptLFdGetBlk(j1, blocks, blksM);
    const j1i = xaAirBlkInsts(bj1);
    const br2 = (
      ((j1 === p) ||
        (j1 === h1) ||
        (j1 === c1b) ||
        deadM.has(j1) ||
        (al_len(j1i) > 3n) ||
        (!(al_equal((ic.get(j1) ?? null), 2n))) ||
        (!al_truthy(xaAirOptLFdPlainBlkP(bj1))))
        ? null
        : xaAirOptLFdBr(bj1, j1, blkidx)
    );
    if (((br2 === null) || (!(al_truthy(xaAirOptLFdSameCondP(c1, nth(0n, br2), eqM)))))) {
      return [blksM, deadM, fused];
    } else {
      const c2 = nth(0n, br2);
      const h2 = nth(1n, br2);
      const c2b = nth(2n, br2);
      const bh2 = xaAirOptLFdGetBlk(h2, blocks, blksM);
      const bc2 = xaAirOptLFdGetBlk(c2b, blocks, blksM);
      const j2a = (
        (deadM.has(h2) ||
          deadM.has(c2b) ||
          blksM.has(h2) ||
          blksM.has(c2b) ||
          (h2 === p) ||
          (h2 === h1) ||
          (h2 === c1b) ||
          (c2b === p) ||
          (c2b === h1) ||
          (c2b === c1b) ||
          (!(al_equal((ic.get(h2) ?? null), 1n))) ||
          (!(al_equal((ic.get(c2b) ?? null), 1n))) ||
          pairp(xaAirBlkParams(bh2)) ||
          pairp(xaAirBlkParams(bc2)) ||
          (!al_truthy(xaAirOptLFdPlainBlkP(bh2))) ||
          (!al_truthy(xaAirOptLFdPlainBlkP(bc2))))
          ? null
          : xaAirOptLFdJump(bh2, blkidx)
      );
      const j2b = ((j2a === null) ? null : xaAirOptLFdJump(bc2, blkidx));
      if (((j2b === null) || (!(head(j2a) === head(j2b))))) {
        return [blksM, deadM, fused];
      } else {
        const j2 = head(j2a);
        const bj2 = xaAirOptLFdGetBlk(j2, blocks, blksM);
        const j1p = xaAirBlkParams(bj1);
        const j2p = xaAirBlkParams(bj2);
        if ((deadM.has(j2) ||
          blksM.has(j2) ||
          (j2 === p) ||
          (j2 === h1) ||
          (j2 === c1b) ||
          (j2 === j1) ||
          (j2 === h2) ||
          (j2 === c2b) ||
          (!(al_equal((ic.get(j2) ?? null), 2n))) ||
          (!al_truthy(xaAirOptLFdPlainBlkP(bj2))) ||
          (!(xaListLen(j1p) === xaListLen(tail(j1a)))) ||
          (!(xaListLen(j1p) === xaListLen(tail(j1b)))) ||
          (!(xaListLen(j2p) === xaListLen(tail(j2a)))) ||
          (!(xaListLen(j2p) === xaListLen(tail(j2b)))) ||
          al_truthy(xaAirOptLScStartsPinnedP(xaAirBlkInsts(bh2))) ||
          al_truthy(xaAirOptLScStartsPinnedP(xaAirBlkInsts(bc2))) ||
          (pairp(j1p) &&
            ((!al_truthy(xaAirOptLFdParamsFusableP(j1p))) ||
              al_truthy(xaAirOptLFdArmsKillP(xaAirBlkInsts(bh2), xaAirBlkInsts(bc2))) ||
              (!(al_truthy(xaAirOptLFdAllVarsP(tail(j1a))) && al_truthy(xaAirOptLFdAllVarsP(tail(j1b))))))))) {
          return [blksM, deadM, fused];
        } else {
          const ni = al_len(j1i);
          const sp = (
            (ni === 0n)
              ? cons(null, null)
              : xaAirOptLFdSplitJ1(j1i, 0n, ni, c2, um, xaAirOptLFdBlkUses(bh2, um), xaAirOptLFdBlkUses(bc2, um), null, null)
          );
          if ((sp === null)) {
            return [blksM, deadM, fused];
          } else {
            const smH = ((j1p === null) ? null : xaAirOptLFdSubstMap(j1p, tail(j1a), new Map()));
            const smC = ((j1p === null) ? null : xaAirOptLFdSubstMap(j1p, tail(j1b), new Map()));
            const h1i = xaAirBlkInsts(bh1);
            const h2i = xaAirBlkInsts(bh2);
            const c1i = xaAirBlkInsts(bc1);
            const c2i = xaAirBlkInsts(bc2);
            const nh1i = xaAirListToVec(reverse(xaAirOptLFdAppendVec(h2i, 0n, al_len(h2i), smH, xaAirOptLFdAppendList(head(sp), smH, xaAirOptLFdAppendVec(h1i, 0n, al_len(h1i), null, null)))));
            const nc1i = xaAirListToVec(reverse(xaAirOptLFdAppendVec(c2i, 0n, al_len(c2i), smC, xaAirOptLFdAppendList(tail(sp), smC, xaAirOptLFdAppendVec(c1i, 0n, al_len(c1i), null, null)))));
            const j2name = xaAirBlkName(bj2);
            const nh1args = xaAppendFast(tail(j1a), xaAirOptLFdSubstOps(tail(j2a), smH, null));
            const nc1args = xaAppendFast(tail(j1b), xaAirOptLFdSubstOps(tail(j2b), smC, null));
            const nh1 = xaAirMkBlk(
              xaAirBlkId(bh1),
              xaAirBlkName(bh1),
              null,
              nh1i,
              xaAirMkTerm("jump", [[sym("blk-ref"), j2name, nh1args]], xaAirTermSrc(xaAirBlkTerm(bh1)), null),
              xaAirBlkAttrs(bh1)
            );
            const nc1 = xaAirMkBlk(
              xaAirBlkId(bc1),
              xaAirBlkName(bc1),
              null,
              nc1i,
              xaAirMkTerm("jump", [[sym("blk-ref"), j2name, nc1args]], xaAirTermSrc(xaAirBlkTerm(bc1)), null),
              xaAirBlkAttrs(bc1)
            );
            const nj2 = xaAirMkBlk(
              xaAirBlkId(bj2),
              j2name,
              xaAppendFast(j1p, j2p),
              xaAirBlkInsts(bj2),
              xaAirBlkTerm(bj2),
              xaAirBlkAttrs(bj2)
            );
            const bm1 = mapPut(mapPut(mapPut(blksM, h1, nh1), c1b, nc1), j2, nj2);
            const dm1 = mapPut(mapPut(mapPut(deadM, j1, true), h2, true), c2b, true);
            return xaAirOptLFdFuseFrom(p, c1, h1, c1b, blocks, blkidx, ic, um, eqM, bm1, dm1, true);
          }
        }
      }
    }
  }
}

/** Drives consecutive same-condition diamond fusion across all blocks `b..nb`. */
export function xaAirOptLFdLoop(blocks: unknown, b: unknown, nb: unknown, blkidx: unknown, ic: unknown, um: unknown, eqM: unknown, blksM: unknown, deadM: unknown, chg: unknown): unknown {
  if ((b >= nb)) {
    return cons(blksM, chg);
  } else if (deadM.has(b)) {
    return xaAirOptLFdLoop(blocks, al_wrap((b + 1n)), nb, blkidx, ic, um, eqM, blksM, deadM, chg);
  } else {
    const blk = xaAirOptLFdGetBlk(b, blocks, blksM);
    const br = xaAirOptLFdBr(blk, b, blkidx);
    if ((br === null)) {
      return xaAirOptLFdLoop(blocks, al_wrap((b + 1n)), nb, blkidx, ic, um, eqM, blksM, deadM, chg);
    } else {
      const h1 = nth(1n, br);
      const c1b = nth(2n, br);
      const bh1 = xaAirOptLFdGetBlk(h1, blocks, blksM);
      const bc1 = xaAirOptLFdGetBlk(c1b, blocks, blksM);
      if ((deadM.has(h1) ||
        deadM.has(c1b) ||
        (!(al_equal((ic.get(h1) ?? null), 1n))) ||
        (!(al_equal((ic.get(c1b) ?? null), 1n))) ||
        pairp(xaAirBlkParams(bh1)) ||
        pairp(xaAirBlkParams(bc1)) ||
        (!al_truthy(xaAirOptLFdPlainBlkP(bh1))) ||
        (!al_truthy(xaAirOptLFdPlainBlkP(bc1))))) {
        return xaAirOptLFdLoop(blocks, al_wrap((b + 1n)), nb, blkidx, ic, um, eqM, blksM, deadM, chg);
      } else {
        const fr = xaAirOptLFdFuseFrom(b, nth(0n, br), h1, c1b, blocks, blkidx, ic, um, eqM, blksM, deadM, null);
        return xaAirOptLFdLoop(blocks, al_wrap((b + 1n)), nb, blkidx, ic, um, eqM, nth(0n, fr), nth(1n, fr), (al_truthy(chg) ? chg : nth(2n, fr)));
      }
    }
  }
}

/** Rebuilds the block vector applying fused diamond updates from `blks-m`. */
export function xaAirOptLFdRebuild(blocks: unknown, b: unknown, nb: unknown, blksM: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const u = (blksM.get(b) ?? null);
    return xaAirOptLFdRebuild(blocks, al_wrap((b + 1n)), nb, blksM, cons(((u === null) ? al_vec_ref(blocks, b) : u), acc));
  }
}

/**
 * Fuses consecutive same-condition AIR-L diamonds (such as repeated `vec-ref` mutable-vs-immutable kind checks)
 * into a single branch with straight-line hot loads and a unified cold fallback; zero-map fast exit when absent.
 */
export function xaAirOptLFuseDiamondsCore(blocks: unknown, blkidx: unknown, hasHnd: unknown, hasHcase: unknown): unknown {
  const nb = al_len(blocks);
  if ((al_truthy(hasHnd) ||
    al_truthy(hasHcase) ||
    (nb < 7n) ||
    (!(al_truthy(xaAirOptLFdHasCandP(blocks, 0n, nb, blkidx)))))) {
    return cons(blocks, null);
  } else {
    const an = xaAirOptLFdAnalyze1(blocks, 0n, nb, blkidx, new Map(), new Map());
    const ic = head(an);
    const eqM = tail(an);
    const wr = xaAirOptLFdCollectWant(blocks, 0n, nb, blkidx, ic, eqM, new Map(), null);
    const want = head(wr);
    if ((tail(wr) === null)) {
      return cons(blocks, null);
    } else {
      const um = ((al_len(want) === 0n) ? new Map() : xaAirOptLFdCountWant(blocks, 0n, nb, want, new Map()));
      const lr = xaAirOptLFdLoop(blocks, 0n, nb, blkidx, ic, um, eqM, new Map(), new Map(), null);
      if ((tail(lr) === null)) {
        return cons(blocks, null);
      } else {
        return cons(xaAirOptLFdRebuild(blocks, 0n, nb, head(lr), null), true);
      }
    }
  }
}

/**
 * Kind-Contradicted Guard Folding
 * Defining instruction of SSA value `vname` from its valtbl block/index, or nil for params and unknown names.
 */
export function xaAirOptLKgfDef(vname: unknown, valtbl: unknown, blocks: unknown): unknown {
  const ve = xaAirVValEntry(vname, valtbl);
  if ((ve === null)) {
    return null;
  } else {
    const db = nth(3n, ve);
    const di = nth(4n, ve);
    if ((numberp(db) && numberp(di) && (db >= 0n) && (di >= 0n) && (db < al_len(blocks)))) {
      const insts = xaAirBlkInsts(al_vec_ref(blocks, db));
      if ((di < xaAirVNinsts(insts))) {
        return xaAirVInstAt(insts, di);
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

/** Mnemonic string of an instruction whose op may be a string or a symbol ("" for nil). */
export function xaAirOptLKgfOp(ins: unknown): unknown {
  if ((ins === null)) {
    return "";
  } else {
    const op = xaAirInstOp(ins);
    if (stringp(op)) {
      return op;
    } else {
      return al_str(op);
    }
  }
}

/** `(var-name . imm)` for a two-operand list holding one SSA var and one `imm-i` in either order, else nil. */
export function xaAirOptLKgfVarImm(args: unknown): unknown {
  if ((pairp(args) && pairp(tail(args)) && (tail(tail(args)) === null))) {
    const a = head(args);
    const b = nth(1n, args);
    if ((al_eq(xaAirVOpTag(a), sym("var")) && al_eq(xaAirVOpTag(b), sym("imm-i")))) {
      return cons(xaAirVOpArg1(a), xaAirVOpArg1(b));
    } else if ((al_eq(xaAirVOpTag(b), sym("var")) && al_eq(xaAirVOpTag(a), sym("imm-i")))) {
      return cons(xaAirVOpArg1(b), xaAirVOpArg1(a));
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Base SSA name of a raw tag-5 header read `(l.load (type i64) x (i -5))`, or nil for any other load. */
export function xaAirOptLKgfHdrBase(args: unknown): unknown {
  if ((pairp(args) &&
    pairp(tail(args)) &&
    pairp(tail(tail(args))) &&
    (tail(tail(tail(args))) === null) &&
    al_eq(xaAirVOpTag(head(args)), sym("imm-type")) &&
    al_equal(al_str(xaAirVOpArg1(head(args))), "i64") &&
    al_eq(xaAirVOpTag(nth(1n, args)), sym("var")) &&
    al_eq(xaAirVOpTag(nth(2n, args)), sym("imm-i")) &&
    al_equal(xaAirVOpArg1(nth(2n, args)), -5n))) {
    return xaAirVOpArg1(nth(1n, args));
  } else {
    return null;
  }
}

/** True when integer `x` is one of the subtag codes in `xs`. */
export function xaAirOptLKgfMemq(x: unknown, xs: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if (al_equal(x, head(xs))) {
    return true;
  } else {
    return xaAirOptLKgfMemq(x, tail(xs));
  }
}

/**
 * True when every value admitted by kind spec `spec` (xa-air-h2l-kind-spec, the representation test `h.is`/`h.check`
 * lower to) fails a guard comparing the masked low tag (`mask` 7) or header subtag (`mask` 248) with `want`. A family
 * kind admits each of its members: "vec" and "struct" cover subtags 104, 120 and 152 (raw structs pass `vec` checks
 * and keep their raw subtag through `vec-set`), so a raw-struct predicate on a `vec` value never folds.
 */
export function xaAirOptLKgfContraP(spec: unknown, mask: unknown, want: unknown): unknown {
  if ((!pairp(spec))) {
    return null;
  } else if (al_equal(mask, 7n)) {
    if (al_eq(head(spec), sym("tag"))) {
      return al_bool((!(al_equal(tail(spec), want))));
    } else if (al_eq(head(spec), sym("subtags"))) {
      return al_bool((!(al_equal(want, 5n))));
    } else if (al_eq(head(spec), sym("word"))) {
      return al_bool((!(al_equal((tail(spec) & 7n), want))));
    } else {
      return null;
    }
  } else {
    return (
      al_eq(head(spec), sym("subtags")) &&
      al_bool((!(al_truthy(xaAirOptLKgfMemq(want, tail(spec))))))
    );
  }
}

/**
 * Static value of branch condition `cname` when it is an H-to-L fast-path guard that the tested value's `kind`
 * fact (the verifier's h.refine chain lookup) contradicts: `(l.eq (l.and (l.val.bits x) 7) tag)` or
 * `(l.eq (l.and (l.load i64 x -5) 248) subtag)` gives 'false (`l.ne` gives 'true); nil otherwise.
 */
export function xaAirOptLKgfCond(cname: unknown, valtbl: unknown, blocks: unknown): unknown {
  const ci = xaAirOptLKgfDef(cname, valtbl, blocks);
  const cop = xaAirOptLKgfOp(ci);
  const isEq = al_equal(cop, "l.eq");
  if ((!(al_truthy(isEq) || al_equal(cop, "l.ne")))) {
    return null;
  } else {
    const vk = xaAirOptLKgfVarImm(xaAirInstArgs(ci));
    if ((vk === null)) {
      return null;
    } else {
      const mi = xaAirOptLKgfDef(head(vk), valtbl, blocks);
      const mk = (al_equal(xaAirOptLKgfOp(mi), "l.and") ? xaAirOptLKgfVarImm(xaAirInstArgs(mi)) : null);
      const mask = ((mk === null) ? null : tail(mk));
      const si = (
        (al_equal(mask, 7n) || al_equal(mask, 248n))
          ? xaAirOptLKgfDef(head(mk), valtbl, blocks)
          : null
      );
      const sop = xaAirOptLKgfOp(si);
      const sargs = ((si === null) ? null : xaAirInstArgs(si));
      const x = ((al_equal(mask, 7n) &&
        al_equal(sop, "l.val.bits") &&
        pairp(sargs) &&
        (tail(sargs) === null) &&
        al_eq(xaAirVOpTag(head(sargs)), sym("var"))) ? xaAirVOpArg1(head(sargs)) : ((al_equal(mask, 248n) && al_equal(sop, "l.load")) ? xaAirOptLKgfHdrBase(sargs) : null));
      const kf = ((x === null) ? null : xaAirVChainGetFactLoop(x, "kind", valtbl, blocks, new Map(), 0n));
      const spec = (((kf === null) || (!stringp(tail(kf)))) ? null : xaAirH2lKindSpec(tail(kf)));
      const contra = xaAirOptLKgfContraP(spec, mask, tail(vk));
      if ((!al_truthy(contra))) {
        return null;
      } else if (al_truthy(isEq)) {
        return sym("false");
      } else {
        return sym("true");
      }
    }
  }
}

/** Collects `(block-index . folded-term)` for every `br` on a kind-contradicted guard (nil when none folds). */
export function xaAirOptLKgfScan(blocks: unknown, b: unknown, nb: unknown, valtbl: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return acc;
  } else {
    const term = xaAirBlkTerm(al_vec_ref(blocks, b));
    const args = (((!(term === null)) && al_equal(al_str(xaAirTermOp(term)), "br")) ? xaAirTermArgs(term) : null);
    const cOp = (pairp(args) ? head(args) : null);
    const cv = (
      al_eq(xaAirVOpTag(cOp), sym("var"))
        ? xaAirOptLKgfCond(xaAirVOpArg1(cOp), valtbl, blocks)
        : null
    );
    return xaAirOptLKgfScan(blocks, al_wrap((b + 1n)), nb, valtbl, (
      (cv === null)
        ? acc
        : cons(cons(b, xaAirOptCfoldTerm(term, mapPut(new Map(), xaAirVOpArg1(cOp), cv))), acc)
    ));
  }
}

/** Copies the block vector, replacing the terminator of each block listed in `fm` (a block-index -> term map). */
export function xaAirOptLKgfRebuild(blocks: unknown, b: unknown, nb: unknown, fm: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const blk = al_vec_ref(blocks, b);
    const nt = (fm.get(b) ?? null);
    return xaAirOptLKgfRebuild(blocks, al_wrap((b + 1n)), nb, fm, cons(
      (
        (nt === null)
          ? blk
          : xaAirMkBlk(
            xaAirBlkId(blk),
            xaAirBlkName(blk),
            xaAirBlkParams(blk),
            xaAirBlkInsts(blk),
            nt,
            xaAirBlkAttrs(blk)
          )
      ),
      acc
    ));
  }
}

/** Converts a `(block-index . term)` list into a block-index -> term map. */
export function xaAirOptLKgfPairsMap(fl: unknown, m: unknown): unknown {
  if ((fl === null)) {
    return m;
  } else {
    return xaAirOptLKgfPairsMap(tail(fl), mapPut(m, head(head(fl)), tail(head(fl))));
  }
}

/**
 * Folds fast-path guards whose tested tag or header subtag contradicts the operand's kind fact into jumps to the
 * generic path, so statically dead inline fast paths (fixed-offset loads past the known kind's bounds, e.g. `at`
 * on a map or a symbol-key `get` with an f64 key) are pruned before the AIR verifier sees them. Only contradicted
 * guards fold, never a passing one, so every surviving path keeps its dynamic checks. A folding function is cleaned
 * (xa-air-opt-l-cfg-dce) at once, so a guard block left with only its dead test empties into a pass-through the main
 * pipeline threads away; a surviving empty block would reach the backend as an orphan label after its branch
 * threading, which the ACR post-RA CFG check must treat as a possible landing-pad root.
 */
export function xaAirOptLKindGuardFold(fn: unknown): unknown {
  const blocks = xaAirFnBlocks(fn);
  const nb = al_len(blocks);
  if ((nb <= 1n)) {
    return fn;
  } else {
    const fl = xaAirOptLKgfScan(blocks, 0n, nb, xaAirFnValtbl(fn), null);
    if ((fl === null)) {
      return fn;
    } else {
      return xaAirOptLCfgDce(
        xaAirOptRebuildFn(
          fn,
          xaAirOptLKgfRebuild(blocks, 0n, nb, xaAirOptLKgfPairsMap(fl, new Map()), null)
        )
      );
    }
  }
}

/**
 * Public AIR-L Entry Points
 * Main AIR-L pipeline: kind-contradicted guard folding, strength reduction, jump threading, sandbox/pos constant
 * folding, CFG/param simplification, availability GVN, consecutive same-condition diamond fusion, post-GVN CFG
 * merge when edges changed, pruning, DCE, and alloc coalescing, then on `-O2` (`loop-opt`) functions cold-path f64
 * box sinking (xa-air-opt-licm-sink-fn), branchless f64 min/max fusion (xa-air-opt-l-fminmax-fn), natural-loop
 * invariant code motion (xa-air-opt-licm-fn), on `loop-opt` functions the counted-loop pass (xa-air-opt-loop-fn) and
 * straight-line bounds-check window coalescing (xa-air-opt-bw-fn), writable-flag threading between chained in-place
 * FBIP updates (xa-air-opt-pwf-fn) and back-edge identity trampoline collapse (xa-air-opt-lv-id-tramp-fn, final CFG);
 * W13-C first drops stale peer facts (xa-air-wproof-peer-drop) and last revalidates (or demotes) `wproof` sites.
 */
export function xaAirOptLFnPre(fn0: unknown): unknown {
  const wasmP = xaAirVHasAttrP(xaAirFnAttrs(fn0), "tgt-wasm");
  const f0 = xaAirOptLAlgFoldFn(xaAirOptLIfconvFn(xaAirOptLFminmaxFn(xaAirOptLStrBypassFn(xaAirOptLUnswitchFn(xaAirOptLicmSinkFn(xaAirOptLBswapFn(xaAirOptLFnCore(xaAirWproofPeerDrop(fn0)))))))));
  const f1 = xaAirOptLicmFn(xaAirOptLicmVsumFn(f0));
  const caps1 = xaAirFnCaps(f1);
  const f2 = (
    ((!(al_eq(f1, f0))) &&
      numberp(caps1) &&
      (!((caps1 & 512n) === 0n)) &&
      (!(al_len(xaAirFnBlocks(f1)) === al_len(xaAirFnBlocks(f0)))))
      ? xaAirOptLFnCore(f1)
      : f1
  );
  const f3 = (
    al_truthy(xaAirVHasAttrP(xaAirFnAttrs(f2), "opt-size"))
      ? xaAirOptLO2Pre(f2)
      : xaAirOptBwFn(xaAirOptLoopFn(xaAirOptLO2Pre(xaAirOptLUnrollScanFn(f2))))
  );
  return xaAirOptLO2PostPre((al_truthy(wasmP) ? f3 : xaAirOptLCseImm64Fn(xaAirOptLHoistImm64Fn(f3))));
}

export function xaAirOptLFn(fn0: unknown): unknown {
  return xaAirOptLFnPost(xaAirOptLFnPre(fn0));
}

/**
 * The AIR-L cleanup pipeline of xa-air-opt-l-fn without loop-invariant code motion; exact f64 constant folding and
 * strength reduction (xa-air-opt-kb-f64-fn) and the known-bits pass (xa-air-opt-kb-fn) run first, so strength
 * reduction folds the branches they decide.
 */
export function xaAirOptLFnCore(fn0: unknown): unknown {
  const fn = xaWordLCseAddcFn(xaAirOptLDomPropFn(xaAirOptKdFn(xaAirOptKbFn(xaAirOptKbF64Fn(xaAirOptLKindGuardFold(xaDwsAirlUnboxLocals(fn0)))))));
  const blocks0 = xaAirFnBlocks(fn);
  const valtbl0 = xaAirFnValtbl(fn);
  const blkidx0 = xaAirFnBlkidx(fn);
  const nb = al_len(blocks0);
  const hasHnd = ((nb <= 1n) ? null : xaAirOptHasHandlerP(blocks0, 0n, nb));
  const sr = xaAirOptLSrWithRpoOpt(blocks0, valtbl0, blkidx0, hasHnd);
  const srBlks = nth(0n, sr);
  const srChg = nth(1n, sr);
  const srRr = nth(2n, sr);
  const hasHcase = nth(3n, sr);
  const tr = ((nb <= 1n) ? cons(srBlks, null) : xaAirOptLJumpThreadCoreOpt(srBlks, hasHcase));
  const rr0 = ((al_truthy(tail(tr)) || al_truthy(hasHcase)) ? null : srRr);
  const sp = (
    (nb <= 1n)
      ? cons(head(tr), null)
      : xaAirOptLSbPosCore(head(tr), blkidx0, rr0, hasHnd, hasHcase)
  );
  const spBlks = head(sp);
  const spNb = al_len(spBlks);
  const spGrown = al_bool((!(spNb === nb)));
  const blkidx1 = (al_truthy(spGrown) ? xaAirOptLBuildBlkidx(spBlks, 0n, spNb, new Map()) : blkidx0);
  const valtbl1 = (
    al_truthy(spGrown)
      ? (() => {
        const vr1 = xaAirOptRebuildVtLoop(spBlks, 0n, spNb, new Map(), null, 0n);
        if ((vr1 === null)) {
          return valtbl0;
        } else {
          return nth(0n, vr1);
        }
      })()
      : valtbl0
  );
  const sp2 = (
    al_truthy(tail(sp))
      ? xaAirOptLSbPosCore(spBlks, blkidx1, null, hasHnd, hasHcase)
      : cons(spBlks, null)
  );
  const spBlks2a = head(sp2);
  const sp2aNb = al_len(spBlks2a);
  const sp2Grown = al_bool((!(sp2aNb === spNb)));
  const blkidx2a = (al_truthy(sp2Grown) ? xaAirOptLBuildBlkidx(spBlks2a, 0n, sp2aNb, new Map()) : blkidx1);
  const sp3 = (
    al_truthy(sp2Grown)
      ? xaAirOptLSbPosCore(spBlks2a, blkidx2a, null, hasHnd, hasHcase)
      : cons(spBlks2a, null)
  );
  const spBlks2 = head(sp3);
  const sp2Nb = al_len(spBlks2);
  const sp3Grown = al_bool((!(sp2Nb === sp2aNb)));
  const blkidx2 = (al_truthy(sp3Grown) ? xaAirOptLBuildBlkidx(spBlks2, 0n, sp2Nb, new Map()) : blkidx2a);
  const valtbl2 = (
    (al_truthy(sp2Grown) || al_truthy(sp3Grown))
      ? (() => {
        const vr2 = xaAirOptRebuildVtLoop(spBlks2, 0n, sp2Nb, new Map(), null, 0n);
        if ((vr2 === null)) {
          return valtbl1;
        } else {
          return nth(0n, vr2);
        }
      })()
      : valtbl1
  );
  const tr0 = (
    (al_truthy(tail(sp)) || al_truthy(tail(sp2)) || al_truthy(tail(sp3)))
      ? xaAirOptLJumpThreadCoreOpt(spBlks2, hasHcase)
      : cons(spBlks2, null)
  );
  const rr1 = ((al_truthy(tail(sp)) || al_truthy(tail(sp2)) || al_truthy(tail(sp3))) ? null : rr0);
  const sc0 = (
    (sp2Nb <= 1n)
      ? [head(tr0), blkidx2, null, ((sp2Nb === 1n) ? cons([0n], mapPut(new Map(), 0n, 0n)) : null)]
      : xaAirOptLSimpCfgCore(head(tr0), blocks0, blkidx2, valtbl2, rr1, (al_truthy(hasHnd) ? hasHnd : hasHcase), hasHcase)
  );
  const o2P = xaAirVHasAttrP(xaAirFnAttrs(fn), "loop-opt");
  const sc = (
    (al_truthy(o2P) && al_truthy(nth(2n, sc0)) && (al_len(nth(0n, sc0)) > 1n))
      ? xaAirOptLScSrCascade(nth(0n, sc0), nth(1n, sc0), valtbl2, nth(3n, sc0), hasHnd, hasHcase, true, 6n)
      : sc0
  );
  const scBlks = nth(0n, sc);
  const scBlkidx = nth(1n, sc);
  const scChg = nth(2n, sc);
  const scRr = nth(3n, sc);
  const valtbl3 = (
    al_eq(sc, sc0)
      ? valtbl2
      : (() => {
        const vr3 = xaAirOptRebuildVtLoop(scBlks, 0n, al_len(scBlks), new Map(), null, 0n);
        if ((vr3 === null)) {
          return valtbl2;
        } else {
          return nth(0n, vr3);
        }
      })()
  );
  const gv = xaAirOptGvnJtV(scBlks, scBlkidx, scRr, null, valtbl3, hasHnd, hasHcase, o2P);
  const tr1 = (al_truthy(nth(2n, gv)) ? xaAirOptLJumpThreadCoreOpt(head(gv), hasHcase) : cons(head(gv), null));
  const fd = xaAirOptLFuseDiamondsCore(head(tr1), scBlkidx, hasHnd, hasHcase);
  const pr = xaAirOptPruneUnreachableWithRpo(
    head(fd),
    scBlkidx,
    ((al_truthy(tail(tr1)) || al_truthy(tail(fd))) ? null : nth(3n, gv))
  );
  const dr0 = xaAirOptDceAfterPrune(pr, (al_truthy(hasHnd) ? hasHnd : hasHcase));
  const tr2 = (
    (al_truthy(tail(dr0)) && (al_truthy(tail(tr)) || al_truthy(tail(tr0)) || al_truthy(tail(tr1))))
      ? xaAirOptLJumpThreadCoreOpt(head(dr0), hasHcase)
      : cons(head(dr0), null)
  );
  const pr2 = (
    al_truthy(tail(tr2))
      ? xaAirOptPruneUnreachableWithRpo(head(tr2), nth(1n, pr), null)
      : [head(dr0), nth(1n, pr), null]
  );
  const dr = cons(nth(0n, pr2), al_or(tail(dr0), () => al_or(tail(tr2), () => nth(2n, pr2))));
  const pc = (
    (al_truthy(o2P) &&
      al_truthy(nth(2n, gv)) &&
      al_truthy(tail(dr)) &&
      al_truthy(xaAirOptLCanCascadeP(head(dr), 1n, al_len(head(dr)))))
      ? xaAirOptLPostDceCascade(head(dr), nth(1n, pr2), null, hasHnd, hasHcase, 2n)
      : [head(dr), nth(1n, pr2), null]
  );
  const cr = xaAirOptLCoalesceBlks(nth(0n, pc), 0n, al_len(nth(0n, pc)), null, null);
  if ((al_truthy(srChg) ||
    al_truthy(tail(tr)) ||
    al_truthy(tail(sp)) ||
    al_truthy(tail(tr0)) ||
    al_truthy(scChg) ||
    al_truthy(nth(1n, gv)) ||
    al_truthy(tail(tr1)) ||
    al_truthy(tail(fd)) ||
    al_truthy(nth(2n, pr)) ||
    al_truthy(tail(dr)) ||
    al_truthy(nth(2n, pc)))) {
    const nfn = xaAirOptRebuildFnBi(fn, head(cr), nth(1n, pc));
    if ((al_truthy(o2P) && (al_truthy(srChg) || al_truthy(nth(2n, gv)) || al_truthy(nth(2n, pc))))) {
      const dfn = xaAirOptLDomPropFn(nfn);
      if (al_eq(dfn, nfn)) {
        return nfn;
      } else {
        return xaAirOptLCfgDce(dfn);
      }
    } else {
      return nfn;
    }
  } else if (al_truthy(tail(cr))) {
    return xaAirMkFn(
      xaAirFnName(fn),
      xaAirFnParams(fn),
      xaAirFnRets(fn),
      xaAirFnEffects(fn),
      xaAirFnCaps(fn),
      head(cr),
      valtbl0,
      xaAirFnValord(fn),
      blkidx0,
      xaAirFnAttrs(fn)
    );
  } else {
    return fn;
  }
}

/** Applies the per-function AIR-L optimization pipeline across a module's function list. */
export function xaAirOptLFnsLoop(fns: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return reverse(acc);
  } else {
    return xaAirOptLFnsLoop(tail(fns), cons(xaAirOptLFn(head(fns)), acc));
  }
}

/** Public AIR-L module optimizer entry point: optimizes all functions and recomputes effect fixpoints. */
export function xaAirOptLMod(lmod: unknown): unknown {
  if ((!(pairp(lmod) && al_eq(head(lmod), sym("air-mod"))))) {
    return xaAirErr("xa-air-opt-l-mod: expected air-mod record");
  } else {
    const fns0 = xaAirOptKdModPass(xaAirModFuncs(lmod), xaAirModData(lmod));
    const fns0b = xaAirPtwModPassSafe(xaAirOptLFnsPreLoop(fns0, null), xaAirModData(lmod));
    const fns1 = xaAirPtwPostFnsData(fns0b, xaAirModData(lmod));
    const privP = xaAirVHasAttrP(xaAirModAttrs(lmod), "privileged");
    const fns = xaAirLFixEffectsOpts(fns1, privP);
    return xaAirOk(xaAirMkMod(xaAirModName(lmod), xaAirModData(lmod), fns, xaAirModAttrs(lmod)));
  }
}

/** Computes constant byte offset `k * sc + disp` when `idx` is a constant i64 and result fits signed 32-bit. */
// local
function xaAirOptLIdxConstDisp(idxOp: unknown, scOp: unknown, dispOp: unknown, ci64M: unknown): unknown {
  const kc = xaAirOptLOpConstI64(idxOp, ci64M);
  if (((kc === null) || (!(al_eq(xaAirVOpTag(scOp), sym("imm-i")))))) {
    return null;
  } else {
    const k = tail(kc);
    const sc = xaAirVOpArg1(scOp);
    const d = ((dispOp === null) ? 0n : (al_eq(xaAirVOpTag(dispOp), sym("imm-i")) ? xaAirVOpArg1(dispOp) : null));
    if (((d === null) ||
      (!numberp(k)) ||
      (!numberp(sc)) ||
      (!numberp(d)) ||
      ((d > 0n) && (k < 0n)) ||
      (k < -2147483648n) ||
      (k > 2147483647n) ||
      (sc < 1n) ||
      (sc > 8n))) {
      return null;
    } else {
      const comb = ((k * sc) + d);
      if (((comb >= -2147483648n) && (comb <= 2147483647n))) {
        return cons(true, comb);
      } else {
        return null;
      }
    }
  }
}

/** Folds `(l.loadx (type T) base (i k) (i sc) [(i d)])` to `(l.load (type T) base (i k*sc+d))`. */
export function xaAirOptLFoldLoadxInst(dsts: unknown, args: unknown, facts: unknown, isrc: unknown, attrs: unknown, ci64M: unknown): unknown {
  const n = xaListLen(args);
  if (((n < 4n) || (n > 5n) || (!(al_eq(xaAirVOpTag(nth(0n, args)), sym("imm-type")))))) {
    return null;
  } else {
    const c = xaAirOptLIdxConstDisp(nth(2n, args), nth(3n, args), ((n === 5n) ? nth(4n, args) : null), ci64M);
    if ((c === null)) {
      return null;
    } else {
      return xaAirMkInst(
        dsts,
        "l.load",
        [nth(0n, args), nth(1n, args), [sym("imm-i"), tail(c)]],
        facts,
        isrc,
        attrs
      );
    }
  }
}

/** Folds `(l.storex (type T) base (i k) (i sc) [(i d)] val)` to `(l.store (type T) base (i k*sc+d) val)`. */
export function xaAirOptLFoldStorexInst(args: unknown, facts: unknown, isrc: unknown, attrs: unknown, ci64M: unknown): unknown {
  const n = xaListLen(args);
  if (((n < 5n) || (n > 6n) || (!(al_eq(xaAirVOpTag(nth(0n, args)), sym("imm-type")))))) {
    return null;
  } else {
    const c = xaAirOptLIdxConstDisp(nth(2n, args), nth(3n, args), ((n === 6n) ? nth(4n, args) : null), ci64M);
    const valOp = ((n === 6n) ? nth(5n, args) : nth(4n, args));
    if ((c === null)) {
      return null;
    } else {
      return xaAirMkInst(
        null,
        "l.store",
        [nth(0n, args), nth(1n, args), [sym("imm-i"), tail(c)], valOp],
        facts,
        isrc,
        attrs
      );
    }
  }
}

/** Handles void instructions in `xa-air-opt-l-sr-insts`: tracks f64 box stores, folds const-idx `l.storex` -> `l.store`. */
export function xaAirOptLSrVoidInst(insts: unknown, i: unknown, n: unknown, valtbl: unknown, blocks: unknown, tag0M: unknown, ci64M: unknown, cb1M: unknown, notB1M: unknown, defM: unknown, subst: unknown, ext: unknown, tmpId: unknown, acc: unknown, chg: unknown, iop: unknown, iargs: unknown, ifacts: unknown, isrc: unknown, iattrs: unknown, ins: unknown, subChg: unknown, fit61M: unknown, allocM: unknown, fstoreM: unknown): unknown {
  const opstr = (stringp(iop) ? iop : al_str(iop));
  const nalloc = (
    al_equal(opstr, "h.case")
      ? mapPut(((allocM === null) ? new Map() : allocM), "__hcase__", true)
      : allocM
  );
  const nfstore = (al_equal(opstr, "l.store") ? xaAirOptLUpdateFstore(iargs, valtbl, nalloc) : (((!(fstoreM === null)) && al_truthy(xaAirOptLSrKillsMemP(ins))) ? null : fstoreM));
  const next = ((al_eq(nfstore, fstoreM) && al_eq(nalloc, allocM)) ? ext : [fit61M, nalloc, nfstore]);
  const sxf0 = (
    al_equal(opstr, "l.storex")
      ? xaAirOptLFoldStorexInst(iargs, ifacts, isrc, iattrs, ci64M)
      : null
  );
  const sxf = (
    ((sxf0 === null) && al_equal(opstr, "l.storex"))
      ? xaWordLFoldStorexAdd(iargs, ifacts, isrc, iattrs, defM)
      : sxf0
  );
  const ins1 = ((sxf === null) ? ins : sxf);
  const schg1 = (al_truthy(subChg) ? subChg : al_bool((!(sxf === null))));
  return xaAirOptLSrInsts(
    insts,
    al_wrap((i + 1n)),
    n,
    valtbl,
    blocks,
    tag0M,
    ci64M,
    cb1M,
    notB1M,
    defM,
    subst,
    next,
    tmpId,
    xaAirOptLSrAcc(insts, i, ins1, acc, chg, schg1),
    (al_truthy(chg) ? chg : schg1)
  );
}

/** Returns the logical complement key for an AIR-L integer comparison predicate key (`l.eq:`..`l.ugt:`), else nil. */
// local
function xaAirOptGvnNegLKey(key: unknown): unknown {
  const n = al_len(key);
  const p5 = al_sub(key, 0n, 5n);
  const p6 = ((n >= 6n) ? al_sub(key, 0n, 6n) : "");
  if (al_equal(p5, "l.eq:")) {
    return ("l.ne:" + al_sub(key, 5n, n));
  } else if (al_equal(p5, "l.ne:")) {
    return ("l.eq:" + al_sub(key, 5n, n));
  } else if (al_equal(p5, "l.lt:")) {
    return ("l.ge:" + al_sub(key, 5n, n));
  } else if (al_equal(p5, "l.ge:")) {
    return ("l.lt:" + al_sub(key, 5n, n));
  } else if (al_equal(p5, "l.le:")) {
    return ("l.gt:" + al_sub(key, 5n, n));
  } else if (al_equal(p5, "l.gt:")) {
    return ("l.le:" + al_sub(key, 5n, n));
  } else if (al_equal(p6, "l.ult:")) {
    return ("l.uge:" + al_sub(key, 6n, n));
  } else if (al_equal(p6, "l.uge:")) {
    return ("l.ult:" + al_sub(key, 6n, n));
  } else if (al_equal(p6, "l.ule:")) {
    return ("l.ugt:" + al_sub(key, 6n, n));
  } else if (al_equal(p6, "l.ugt:")) {
    return ("l.ule:" + al_sub(key, 6n, n));
  } else {
    return null;
  }
}

