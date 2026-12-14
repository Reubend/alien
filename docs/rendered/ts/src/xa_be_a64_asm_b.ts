// [Alien pure view (ts) | 115 fns, 0 structs | 0 effectful]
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
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Test whether static data label `lbl` names an immutable startup-initialized `.data` constant safe to read speculatively. */
// local
function xaBeA64PeepConstDataLblP(lbl: unknown): unknown {
  return (
    stringp(lbl)
      ? (
        al_equal(lbl, "rt_val_t")
          ? true
          : (
            al_equal(lbl, "rt_val_empty_str")
              ? true
              : al_or(
                (
                  (al_len(lbl) >= 5n)
                    ? (() => {
                      const p5 = al_sub(lbl, 0n, 5n);
                      return (al_equal(p5, "xsym_") || (al_equal(p5, "xstr_") || al_equal(p5, "xbig_")));
                    })()
                    : null
                ),
                () => (al_bool((al_len(lbl) >= 3n)) && al_equal(al_sub(lbl, 0n, 3n), "xq_"))
              )
          )
      )
      : null
  );
}

/** Return the destination GPR `d` (`0..28`, `d != 16`) if `ins` is a pure non-faulting non-flag-setting op reading no `x16`, else `-1`. */
// local
function xaBeA64PeepCselOpDst(ins: unknown): unknown {
  const op = head(ins);
  const d = nth(1n, ins);
  if ((!(numberp(d) && (d >= 0n) && (d <= 28n) && (!(d === 16n))))) {
    return -1n;
  } else {
    switch (op) {
      case sym("movz"):
      case sym("movn"):
      case sym("adr-lbl"):
      case sym("adr-lbl-add"):
      {
        return d;
      }
      case sym("adr-ldr-x"):
      {
        if (al_truthy(xaBeA64PeepConstDataLblP(nth(2n, ins)))) {
          return d;
        } else {
          return -1n;
        }
      }
      case sym("mov-rr"):
      case sym("neg-r"):
      case sym("mvn-r"):
      case sym("add-i"):
      case sym("sub-i"):
      case sym("add-i12"):
      case sym("sub-i12"):
      case sym("and-bm"):
      case sym("orr-bm"):
      case sym("eor-bm"):
      case sym("ubfm"):
      case sym("sbfm"):
      {
        const s = nth(2n, ins);
        if (((s >= 0n) && (s < 31n) && (!(s === 16n)))) {
          return d;
        } else {
          return -1n;
        }
      }
      case sym("add-r"):
      case sym("sub-r"):
      case sym("and-r"):
      case sym("orr-r"):
      case sym("eor-r"):
      case sym("bic-r"):
      case sym("orn-r"):
      case sym("mul"):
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
      {
        const a = nth(2n, ins);
        const b = nth(3n, ins);
        if (((a >= 0n) && (a < 31n) && (!(a === 16n)) && (b >= 0n) && (b < 31n) && (!(b === 16n)))) {
          return d;
        } else {
          return -1n;
        }
      }
      default:
      {
        return -1n;
      }
    }
  }
}

/** Classify a pure `csel` diamond arm as `'zero`, `'one`, `'neg1`, `(cons 'reg s)`, or `'op`. */
// local
function xaBeA64PeepCselKind(ins: unknown): unknown {
  const op = head(ins);
  if ((al_eq(op, sym("movz")) && (nth(3n, ins) === 0n) && (nth(2n, ins) === 0n))) {
    return sym("zero");
  } else if ((al_eq(op, sym("movz")) && (nth(3n, ins) === 0n) && (nth(2n, ins) === 1n))) {
    return sym("one");
  } else if ((al_eq(op, sym("movn")) && (nth(3n, ins) === 0n) && (nth(2n, ins) === 0n))) {
    return sym("neg1");
  } else if (al_eq(op, sym("mov-rr"))) {
    return cons(sym("reg"), nth(2n, ins));
  } else {
    return sym("op");
  }
}

/** Rewrite the destination GPR of a `csel-op-dst`-verified instruction to `nd` (`16`). */
// local
function xaBeA64PeepCselRetgt(ins: unknown, nd: unknown): unknown {
  return cons(head(ins), cons(nd, tail(tail(ins))));
}

/** Decode signed 16-bit immediate from `(movz/movn _ imm 0)`, or nil. */
// local
function xaBeA64PeepMovw0Val(ins: unknown): unknown {
  const op = head(ins);
  if ((al_eq(op, sym("movz")) && (nth(3n, ins) === 0n))) {
    return nth(2n, ins);
  } else if ((al_eq(op, sym("movn")) && (nth(3n, ins) === 0n))) {
    return al_wrap((-1n - nth(2n, ins)));
  } else {
    return null;
  }
}

/** Build a branchless `csel`/`csinc`/`csinv`/`csneg`/`cset` sequence computing `ins-t` when `cc` holds else `ins-f` into `d`, or nil. */
// local
function xaBeA64PeepCselPair(d: unknown, insT: unknown, insF: unknown, cc: unknown, x16Dead: unknown): unknown {
  const kt = xaBeA64PeepCselKind(insT);
  const kf = xaBeA64PeepCselKind(insF);
  const inv = xaBeA64InvertCc(cc);
  if ((inv === null)) {
    return null;
  } else if (al_equal(insT, insF)) {
    return [insT];
  } else if ((al_eq(kt, sym("one")) && al_eq(kf, sym("zero")))) {
    return [[sym("cset"), d, cc]];
  } else if ((al_eq(kt, sym("zero")) && al_eq(kf, sym("one")))) {
    return [[sym("cset"), d, inv]];
  } else if ((al_eq(kt, sym("neg1")) && al_eq(kf, sym("zero")))) {
    return [[sym("csinv"), d, 31n, 31n, inv]];
  } else if ((al_eq(kt, sym("zero")) && al_eq(kf, sym("neg1")))) {
    return [[sym("csinv"), d, 31n, 31n, cc]];
  } else if ((pairp(kt) && pairp(kf))) {
    return [[sym("csel"), d, tail(kt), tail(kf), cc]];
  } else if ((pairp(kt) && al_eq(kf, sym("zero")))) {
    return [[sym("csel"), d, tail(kt), 31n, cc]];
  } else if ((al_eq(kt, sym("zero")) && pairp(kf))) {
    return [[sym("csel"), d, 31n, tail(kf), cc]];
  } else if ((pairp(kt) && al_eq(kf, sym("one")))) {
    return [[sym("csinc"), d, tail(kt), 31n, cc]];
  } else if ((al_eq(kt, sym("one")) && pairp(kf))) {
    return [[sym("csinc"), d, tail(kf), 31n, inv]];
  } else if ((pairp(kt) && al_eq(kf, sym("neg1")))) {
    return [[sym("csinv"), d, tail(kt), 31n, cc]];
  } else if ((al_eq(kt, sym("neg1")) && pairp(kf))) {
    return [[sym("csinv"), d, tail(kf), 31n, inv]];
  } else if (al_eq(kf, sym("zero"))) {
    return [insT, [sym("csel"), d, d, 31n, cc]];
  } else if (al_eq(kt, sym("zero"))) {
    return [insF, [sym("csel"), d, 31n, d, cc]];
  } else if (al_eq(kf, sym("one"))) {
    return [insT, [sym("csinc"), d, d, 31n, cc]];
  } else if (al_eq(kt, sym("one"))) {
    return [insF, [sym("csinc"), d, d, 31n, inv]];
  } else if (al_eq(kf, sym("neg1"))) {
    return [insT, [sym("csinv"), d, d, 31n, cc]];
  } else if (al_eq(kt, sym("neg1"))) {
    return [insF, [sym("csinv"), d, d, 31n, inv]];
  } else if (al_truthy((() => {
    const vt = xaBeA64PeepMovw0Val(insT);
    const vf = xaBeA64PeepMovw0Val(insF);
    return (
      al_bool((!(vt === null))) &&
      (
        al_bool((!(vf === null))) &&
        (
          al_bool((vf === al_wrap((vt + 1n)))) ||
          (
            al_bool((vt === al_wrap((vf + 1n)))) ||
            (al_bool((vf === al_wrap((0n - vt)))) || al_bool((vf === al_wrap((-1n - vt)))))
          )
        )
      )
    );
  })())) {
    const vt = xaBeA64PeepMovw0Val(insT);
    const vf = xaBeA64PeepMovw0Val(insF);
    if ((vf === al_wrap((vt + 1n)))) {
      return [insT, [sym("csinc"), d, d, d, cc]];
    } else if ((vt === al_wrap((vf + 1n)))) {
      return [insF, [sym("csinc"), d, d, d, inv]];
    } else if ((vf === al_wrap((0n - vt)))) {
      return [insT, [sym("csneg"), d, d, d, cc]];
    } else {
      return [insT, [sym("csinv"), d, d, d, cc]];
    }
  } else if (pairp(kf)) {
    if ((!(tail(kf) === d))) {
      return [insT, [sym("csel"), d, d, tail(kf), cc]];
    } else if (al_truthy(x16Dead)) {
      return [xaBeA64PeepCselRetgt(insT, 16n), [sym("csel"), d, 16n, tail(kf), cc]];
    } else {
      return null;
    }
  } else if (pairp(kt)) {
    if ((!(tail(kt) === d))) {
      return [insF, [sym("csel"), d, tail(kt), d, cc]];
    } else if (al_truthy(x16Dead)) {
      return [xaBeA64PeepCselRetgt(insF, 16n), [sym("csel"), d, tail(kt), 16n, cc]];
    } else {
      return null;
    }
  } else if (al_truthy(x16Dead)) {
    return [xaBeA64PeepCselRetgt(insT, 16n), insF, [sym("csel"), d, 16n, d, cc]];
  } else {
    return null;
  }
}

/**
 * Fold zero-scratch skip-1 conditional updates and full 4/5-instruction non-faulting diamonds (`bcond`, `cbz`/`cbnz`,
 * `tbz`/`tbnz`) into branchless `csel`/`csinc`/`csinv`/`cset` sequences while strictly preserving NZCV, `x16` hygiene, and refcounts.
 */
export function xaBeA64PeepFoldSelectEx(br: unknown, r1: unknown, tgt: unknown, refM: unknown, backM: unknown, flagM: unknown, x16OkP: unknown): unknown {
  const op = head(br);
  if ((r1 === null)) {
    return null;
  } else if ((al_eq(op, sym("bcond")) && al_truthy(xaBeA64PeepLeadingLblP(tail(r1), tgt)))) {
    const sel0 = xaBeA64PeepBranchSelect(br, r1, tgt);
    if ((sel0 === null)) {
      return null;
    } else {
      return cons([sel0], tail(r1));
    }
  } else if ((al_truthy(xaBeA64PeepLocalLblP(tgt)) &&
    al_equal((refM.get(tgt) ?? null), 1n) &&
    (!backM.has(tgt)) &&
    pairp(tail(r1)) &&
    al_eq(head(head(tail(r1))), sym("b")) &&
    pairp(tail(tail(r1))) &&
    al_eq(head(head(tail(tail(r1)))), sym("lbl")) &&
    al_equal(nth(1n, head(tail(tail(r1)))), tgt) &&
    pairp(tail(tail(tail(r1)))))) {
    const insF = head(r1);
    const lj = nth(1n, head(tail(r1)));
    const r3 = tail(tail(tail(r1)));
    const insT = head(r3);
    const tail_2 = tail(r3);
    if ((al_equal(tgt, lj) || (!(al_truthy(xaBeA64PeepLeadingLblP(tail_2, lj)))))) {
      return null;
    } else {
      const d = xaBeA64PeepCselOpDst(insF);
      const tpost = xaBeA64PeepSkipLbls(tail_2);
      const skipCmpbr = (
        (d >= 0n)
          ? (
            pairp(tpost)
              ? (
                (al_eq(head(insF), sym("movz")) ||
                  al_eq(head(insF), sym("adr-ldr-x")) ||
                  al_eq(head(insT), sym("movz")) ||
                  al_eq(head(insT), sym("adr-ldr-x")))
                  ? (() => {
                    const ti = head(tpost);
                    return (
                      (
                        al_eq(head(ti), sym("cmp-i")) &&
                        (
                          al_equal(nth(1n, ti), d) &&
                          (pairp(tail(tpost)) && al_eq(head(head(tail(tpost))), sym("bcond")))
                        )
                      ) ||
                      ((al_eq(head(ti), sym("cbz")) || al_eq(head(ti), sym("cbnz"))) && al_equal(nth(1n, ti), d))
                    );
                  })()
                  : null
              )
              : null
          )
          : null
      );
      if (((d < 0n) || al_truthy(skipCmpbr) || (!(xaBeA64PeepCselOpDst(insT) === d)))) {
        return null;
      } else {
        const condOk = (al_eq(op, sym("bcond")) ? ((xaBeA64CcCode(nth(1n, br)) < 14n) ? cons(null, nth(1n, br)) : null) : ((al_eq(op, sym("cbz")) || al_eq(op, sym("cbnz"))) ? (() => {
          const r = nth(1n, br);
          if (((r >= 0n) &&
            (r <= 28n) &&
            (!(r === 16n)) &&
            al_truthy(xaBeA64PeepFlagsDeadNextP(tail_2, flagM, 16n)))) {
            return cons([sym("cmp-i"), r, 0n], (al_eq(op, sym("cbz")) ? "eq" : "ne"));
          } else {
            return null;
          }
        })() : ((al_eq(op, sym("tbz")) || al_eq(op, sym("tbnz"))) ? (() => {
          const r = nth(1n, br);
          const bit = nth(2n, br);
          if (((r >= 0n) &&
            (r <= 28n) &&
            (!(r === 16n)) &&
            (bit >= 0n) &&
            (bit <= 63n) &&
            al_truthy(xaBeA64PeepFlagsDeadNextP(tail_2, flagM, 16n)))) {
            return cons([sym("tst-bm"), r, (al_wrap((64n - bit)) & 63n), 0n], (al_eq(op, sym("tbz")) ? "eq" : "ne"));
          } else {
            return null;
          }
        })() : null)));
        if ((condOk === null)) {
          return null;
        } else {
          const preCmp = head(condOk);
          const cc = tail(condOk);
          const x16Dead = xaBeA64PeepX16DeadTailP(tail_2, x16OkP, 12n);
          const seq = xaBeA64PeepCselPair(d, insT, insF, cc, x16Dead);
          if ((seq === null)) {
            return null;
          } else {
            return cons(((preCmp === null) ? seq : cons(preCmp, seq)), tail_2);
          }
        }
      }
    }
  } else {
    return null;
  }
}

/**
 * Replace a branch over one register-only assignment with the corresponding conditional select.
 * The fallthrough assignment is not an independent entry point; the join label and NZCV stay intact.
 */
export function xaBeA64PeepBranchSelect(br: unknown, rest: unknown, tgt: unknown): unknown {
  if ((al_eq(head(br), sym("bcond")) &&
    pairp(rest) &&
    al_truthy(xaBeA64PeepLeadingLblP(tail(rest), tgt)) &&
    (xaBeA64CcCode(nth(1n, br)) < 14n))) {
    const ins = head(rest);
    const op = head(ins);
    const d = nth(1n, ins);
    const s = nth(2n, ins);
    const cc = nth(1n, br);
    switch (op) {
      case sym("mov-rr"):
      case sym("neg-r"):
      case sym("mvn-r"):
      case sym("add-i"):
      {
        if (((d < 31n) && (s < 31n) && ((!(al_eq(op, sym("add-i")))) || al_equal(nth(3n, ins), 1n)))) {
          return [
            (() => {
              switch (op) {
                case sym("mov-rr"):
                {
                  return sym("csel");
                }
                case sym("neg-r"):
                {
                  return sym("csneg");
                }
                case sym("mvn-r"):
                {
                  return sym("csinv");
                }
                default:
                {
                  return sym("csinc");
                }
              }
            })(),
            d,
            d,
            s,
            cc
          ];
        } else {
          return null;
        }
      }
      case sym("movn"):
      case sym("movz"):
      {
        if (((d < 31n) && (nth(3n, ins) === 0n) && ((s === 0n) || (al_eq(op, sym("movz")) && (s === 1n))))) {
          return [(al_eq(op, sym("movn")) ? sym("csinv") : ((s === 1n) ? sym("csinc") : sym("csel"))), d, d, 31n, cc];
        } else {
          return null;
        }
      }
      default:
      {
        return null;
      }
    }
  } else {
    return null;
  }
}

/** Exact key-value intersection of two association lists `a1` and `a2`. */
export function xaBeA64PeepAlIsect(a1: unknown, a2: unknown, acc: unknown): unknown {
  if (((a1 === null) || (a2 === null))) {
    return acc;
  } else {
    const p = head(a1);
    const hit = xaBeA64PeepAlGet(head(p), a2);
    if (((!(hit === null)) && al_equal(hit, tail(p)))) {
      return xaBeA64PeepAlIsect(tail(a1), a2, cons(p, acc));
    } else {
      return xaBeA64PeepAlIsect(tail(a1), a2, acc);
    }
  }
}

/** Intersect two constant-fact alists `(reg . int|'nz)`, preserving exact constants and joining distinct non-zero facts to `'nz`. */
export function xaBeA64PeepConstIsect(c1: unknown, c2: unknown, acc: unknown): unknown {
  if (((c1 === null) || (c2 === null))) {
    return acc;
  } else {
    const p = head(c1);
    const k = head(p);
    const v1 = tail(p);
    const v2 = xaBeA64PeepAlGet(k, c2);
    if ((v2 === null)) {
      return xaBeA64PeepConstIsect(tail(c1), c2, acc);
    } else if (al_equal(v1, v2)) {
      return xaBeA64PeepConstIsect(tail(c1), c2, cons(p, acc));
    } else if (((al_eq(v1, sym("nz")) || (numberp(v1) && (!(v1 === 0n)))) &&
      (al_eq(v2, sym("nz")) || (numberp(v2) && (!(v2 === 0n)))))) {
      return xaBeA64PeepConstIsect(tail(c1), c2, cons(cons(k, sym("nz")), acc));
    } else {
      return xaBeA64PeepConstIsect(tail(c1), c2, acc);
    }
  }
}

/** Read-only key presence check for single-key alists (`const-m`, `tag-m`). */
export function xaBeA64PeepAlHasKeyP(k: unknown, al: unknown): unknown {
  if ((al === null)) {
    return null;
  } else if ((head(head(al)) === k)) {
    return true;
  } else {
    return xaBeA64PeepAlHasKeyP(k, tail(al));
  }
}

/** Tail-recursive single-key filter for `const-m`/`tag-m`. */
export function xaBeA64PeepAlDelKeyLoop(k: unknown, al: unknown, acc: unknown): unknown {
  if ((al === null)) {
    return acc;
  } else {
    const p = head(al);
    if ((head(p) === k)) {
      return xaBeA64PeepAlDelKeyLoop(k, tail(al), acc);
    } else {
      return xaBeA64PeepAlDelKeyLoop(k, tail(al), cons(p, acc));
    }
  }
}

/** Remove key `k` from a single-key alist without allocating when `k` is absent. */
export function xaBeA64PeepAlDelKey(k: unknown, al: unknown): unknown {
  if (((al === null) || (!(al_truthy(xaBeA64PeepAlHasKeyP(k, al)))))) {
    return al;
  } else {
    return xaBeA64PeepAlDelKeyLoop(k, al, null);
  }
}

/** Kill GPR `d` from `(const-m . tag-m)` pair `kt`. */
export function xaBeA64PeepKtKill(d: unknown, kt: unknown): unknown {
  if (((d >= 31n) || ((head(kt) === null) && (tail(kt) === null)))) {
    return kt;
  } else {
    return cons(xaBeA64PeepAlDelKey(d, head(kt)), xaBeA64PeepAlDelKey(d, tail(kt)));
  }
}

/** Kill `d` and optionally bind `(d . cval)` in `const-m` and `(d . tval)` in `tag-m`. */
export function xaBeA64PeepKtSet(d: unknown, cval: unknown, tval: unknown, kt: unknown): unknown {
  if ((d >= 31n)) {
    return kt;
  } else {
    const c0 = xaBeA64PeepAlDelKey(d, head(kt));
    const t0 = xaBeA64PeepAlDelKey(d, tail(kt));
    const c1 = ((cval === null) ? c0 : cons(cons(d, cval), c0));
    const t1 = ((tval === null) ? t0 : cons(cons(d, tval), t0));
    return cons(c1, t1);
  }
}

/** Filter `tag-m` across a call (`bl`): callee-saved `x19..x25` preserve their low 3 tag bits even across copying GC. */
export function xaBeA64PeepTagKeepCs(tm: unknown, acc: unknown): unknown {
  if ((tm === null)) {
    return acc;
  } else {
    const p = head(tm);
    const r = head(p);
    if (((r >= 19n) && (r <= 25n))) {
      return xaBeA64PeepTagKeepCs(tail(tm), cons(p, acc));
    } else {
      return xaBeA64PeepTagKeepCs(tail(tm), acc);
    }
  }
}

/** Update `(const-m . tag-m)` across a `bl` call (clearing `const-m` and caller-saved `tag-m`, preserving callee-saved `tag-m`). */
export function xaBeA64PeepKtBl(kt: unknown): unknown {
  if ((tail(kt) === null)) {
    return cons(null, null);
  } else {
    return cons(null, xaBeA64PeepTagKeepCs(tail(kt), null));
  }
}

/** Single-pass check returning bitmask of whether `x16` (bit 0) and/or `x17` (bit 1) are upward-exposed after any label in `xs`. */
export function xaBeA64PeepRegs1617UeLoop(xs: unknown, in16: unknown, in17: unknown, ue: unknown): unknown {
  if (((xs === null) || (ue === 3n))) {
    return ue;
  } else {
    const ins = head(xs);
    const op = head(ins);
    if (al_eq(op, sym("lbl"))) {
      return xaBeA64PeepRegs1617UeLoop(tail(xs), al_bool(((ue & 1n) === 0n)), al_bool(((ue & 2n) === 0n)), ue);
    } else if (((!al_truthy(in16)) && (!al_truthy(in17)))) {
      return xaBeA64PeepRegs1617UeLoop(tail(xs), null, null, ue);
    } else if ((al_eq(op, sym("bl")) || al_eq(op, sym("ret")) || al_eq(op, sym("brk")))) {
      return xaBeA64PeepRegs1617UeLoop(tail(xs), null, null, ue);
    } else if ((al_eq(op, sym("b")) ||
      al_eq(op, sym("b-far")) ||
      al_eq(op, sym("bcond")) ||
      al_eq(op, sym("bcond-far")) ||
      al_eq(op, sym("stp-pre")) ||
      al_eq(op, sym("ldp-post")) ||
      al_eq(op, sym("nop")))) {
      return xaBeA64PeepRegs1617UeLoop(tail(xs), in16, in17, ue);
    } else if ((al_eq(op, sym("cbz")) ||
      al_eq(op, sym("cbnz")) ||
      al_eq(op, sym("cbz-far")) ||
      al_eq(op, sym("cbnz-far")) ||
      al_eq(op, sym("tbz")) ||
      al_eq(op, sym("tbnz")) ||
      al_eq(op, sym("tbz-far")) ||
      al_eq(op, sym("tbnz-far")))) {
      const r = head(tail(ins));
      const u16 = (al_truthy(in16) ? al_equal(r, 16n) : null);
      const u17 = (al_truthy(in17) ? al_equal(r, 17n) : null);
      const ue1 = (ue | ((al_truthy(u16) ? 1n : 0n) | (al_truthy(u17) ? 2n : 0n)));
      return xaBeA64PeepRegs1617UeLoop(tail(xs), (al_truthy(in16) ? al_bool((!al_truthy(u16))) : null), (al_truthy(in17) ? al_bool((!al_truthy(u17))) : null), ue1);
    } else {
      const n16 = ((!al_truthy(in16)) ? null : (al_truthy(xaBeA64PeepKillsGprP(ins, 16n)) ? null : (al_truthy(xaBeA64PeepNotReadsGprP(ins, 16n)) ? true : sym("ue"))));
      const n17 = ((!al_truthy(in17)) ? null : (al_truthy(xaBeA64PeepKillsGprP(ins, 17n)) ? null : (al_truthy(xaBeA64PeepNotReadsGprP(ins, 17n)) ? true : sym("ue"))));
      const ue1 = (ue | ((al_eq(n16, sym("ue")) ? 1n : 0n) | (al_eq(n17, sym("ue")) ? 2n : 0n)));
      return xaBeA64PeepRegs1617UeLoop(tail(xs), al_eq(n16, true), al_eq(n17, true), ue1);
    }
  }
}

/** Check whether GPR `reg` (`16` or `17`) is ever upward-exposed (read before written) after any label in `xs`. */
export function xaBeA64PeepRegUeP(xs: unknown, reg: unknown, inBlk: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else {
    const ins = head(xs);
    const op = head(ins);
    if (al_eq(op, sym("lbl"))) {
      return xaBeA64PeepRegUeP(tail(xs), reg, true);
    } else if ((!al_truthy(inBlk))) {
      return xaBeA64PeepRegUeP(tail(xs), reg, null);
    } else if ((al_truthy(xaBeA64PeepKillsGprP(ins, reg)) ||
      al_eq(op, sym("bl")) ||
      al_eq(op, sym("ret")) ||
      al_eq(op, sym("brk")))) {
      return xaBeA64PeepRegUeP(tail(xs), reg, null);
    } else if ((al_eq(op, sym("b")) ||
      al_eq(op, sym("b-far")) ||
      al_eq(op, sym("bcond")) ||
      al_eq(op, sym("bcond-far")) ||
      al_eq(op, sym("stp-pre")) ||
      al_eq(op, sym("ldp-post")) ||
      al_eq(op, sym("nop")))) {
      return xaBeA64PeepRegUeP(tail(xs), reg, inBlk);
    } else if ((al_eq(op, sym("cbz")) ||
      al_eq(op, sym("cbnz")) ||
      al_eq(op, sym("cbz-far")) ||
      al_eq(op, sym("cbnz-far")) ||
      al_eq(op, sym("tbz")) ||
      al_eq(op, sym("tbnz")) ||
      al_eq(op, sym("tbz-far")) ||
      al_eq(op, sym("tbnz-far")))) {
      if (al_equal(nth(1n, ins), reg)) {
        return true;
      } else {
        return xaBeA64PeepRegUeP(tail(xs), reg, inBlk);
      }
    } else if (al_truthy(xaBeA64PeepNotReadsGprP(ins, reg))) {
      return xaBeA64PeepRegUeP(tail(xs), reg, inBlk);
    } else {
      return true;
    }
  }
}

/** Check whether `x16` is ever upward-exposed (read before written) after any label in `xs`. */
export function xaBeA64PeepX16UeP(xs: unknown, inBlk: unknown): unknown {
  return xaBeA64PeepRegUeP(xs, 16n, inBlk);
}

/** Prove `x16` is dead in straight-line `tail` (assuming `x16-ok-p` proves `x16` is never upward-exposed at any label). */
export function xaBeA64PeepX16DeadTailP(xs: unknown, x16OkP: unknown, fuel: unknown): unknown {
  if ((!al_truthy(x16OkP))) {
    return null;
  } else if (((xs === null) || (fuel <= 0n))) {
    return null;
  } else {
    const ins = head(xs);
    const op = head(ins);
    if ((al_truthy(xaBeA64PeepKillsGprP(ins, 16n)) ||
      al_eq(op, sym("lbl")) ||
      al_eq(op, sym("b")) ||
      al_eq(op, sym("b-far")) ||
      al_eq(op, sym("bl")) ||
      al_eq(op, sym("ret")) ||
      al_eq(op, sym("brk")))) {
      return true;
    } else if ((al_eq(op, sym("bcond")) ||
      al_eq(op, sym("bcond-far")) ||
      al_eq(op, sym("stp-pre")) ||
      al_eq(op, sym("ldp-post")) ||
      al_eq(op, sym("nop")))) {
      return xaBeA64PeepX16DeadTailP(tail(xs), x16OkP, al_wrap((fuel - 1n)));
    } else if ((al_eq(op, sym("cbz")) ||
      al_eq(op, sym("cbnz")) ||
      al_eq(op, sym("cbz-far")) ||
      al_eq(op, sym("cbnz-far")) ||
      al_eq(op, sym("tbz")) ||
      al_eq(op, sym("tbnz")) ||
      al_eq(op, sym("tbz-far")) ||
      al_eq(op, sym("tbnz-far")))) {
      if (al_equal(nth(1n, ins), 16n)) {
        return null;
      } else {
        return xaBeA64PeepX16DeadTailP(tail(xs), x16OkP, al_wrap((fuel - 1n)));
      }
    } else if (al_truthy(xaBeA64PeepNotReadsGprP(ins, 16n))) {
      return xaBeA64PeepX16DeadTailP(tail(xs), x16OkP, al_wrap((fuel - 1n)));
    } else {
      return null;
    }
  }
}

/** Statically evaluate `cmp c, imm` (`0 <= imm <= 4095`, signed fixnum `c`) under ARMv8 condition `cc`; returns `'t`, `'f`, or `'unk`. */
export function xaBeA64PeepEvalCmpCc(cc: unknown, c: unknown, imm: unknown): unknown {
  if ((al_equal(cc, "eq") || al_equal(cc, "e"))) {
    if ((c === imm)) {
      return true;
    } else {
      return sym("f");
    }
  } else if (al_equal(cc, "ne")) {
    if ((!(c === imm))) {
      return true;
    } else {
      return sym("f");
    }
  } else if ((al_equal(cc, "lt") || al_equal(cc, "l"))) {
    if ((c < imm)) {
      return true;
    } else {
      return sym("f");
    }
  } else if (al_equal(cc, "ge")) {
    if ((c >= imm)) {
      return true;
    } else {
      return sym("f");
    }
  } else if (al_equal(cc, "le")) {
    if ((c <= imm)) {
      return true;
    } else {
      return sym("f");
    }
  } else if ((al_equal(cc, "gt") || al_equal(cc, "g"))) {
    if ((c > imm)) {
      return true;
    } else {
      return sym("f");
    }
  } else if ((al_equal(cc, "cc") || al_equal(cc, "lo") || al_equal(cc, "b"))) {
    if (((c >= 0n) && (c < imm))) {
      return true;
    } else {
      return sym("f");
    }
  } else if ((al_equal(cc, "cs") || al_equal(cc, "hs") || al_equal(cc, "ae"))) {
    if (((c < 0n) || (c >= imm))) {
      return true;
    } else {
      return sym("f");
    }
  } else if ((al_equal(cc, "ls") || al_equal(cc, "be"))) {
    if (((c >= 0n) && (c <= imm))) {
      return true;
    } else {
      return sym("f");
    }
  } else if ((al_equal(cc, "hi") || al_equal(cc, "a"))) {
    if (((c < 0n) || (c > imm))) {
      return true;
    } else {
      return sym("f");
    }
  } else {
    return sym("unk");
  }
}

/** Skip an optional `(b L_out)` before leading `(lbl L_out)` so un-inverted `b.le L_in; b L_out; L_out:` matches range fusion. */
export function xaBeA64PeepRangeSkipB(tail_2: unknown, lOut: unknown): unknown {
  if ((pairp(tail_2) &&
    al_eq(head(head(tail_2)), sym("b")) &&
    al_equal(nth(1n, head(tail_2)), lOut) &&
    al_truthy(xaBeA64PeepLeadingLblP(tail(tail_2), lOut)))) {
    return tail(tail_2);
  } else {
    return tail_2;
  }
}

/** Emit folded range-check sequence `(sub-i 16 r lo1)?; cmp-i; bcond u-cc tgt` onto `tail`, omitting `sub-i` when `lo1 == 0`. */
// local
function xaBeA64PeepEmitRange(r: unknown, lo1: unknown, hi: unknown, uCc: unknown, tgt: unknown, tail_2: unknown): unknown {
  if ((lo1 === 0n)) {
    return cons([sym("cmp-i"), r, hi], cons([sym("bcond"), uCc, tgt], tail_2));
  } else {
    return cons(
      [sym("sub-i"), 16n, r, lo1],
      cons([sym("cmp-i"), 16n, al_wrap((hi - lo1))], cons([sym("bcond"), uCc, tgt], tail_2))
    );
  }
}

/**
 * Try signed range-check fusion on `(cmp-i r lo)` + `r1` with active `copy-m` substitution on the second compare
 * (handling `b.lt`/`b.le` and un-inverted `b.ge`/`b.gt`, closed `[lo1, hi]`, and half-open `[lo1, hi)`):
 * 1) `cmp r, lo; b.lt/le L_out; cmp r, hi; b.le L_in; [b L_out]; L_out:` -> `(sub x16, r, lo1); cmp ..., hi-lo1; b.ls L_in`
 * 2) `cmp r, lo; b.lt/le L_out; cmp r, hi; b.gt L_out`                   -> `(sub x16, r, lo1); cmp ..., hi-lo1; b.hi L_out`
 * 3) `cmp r, lo; b.lt/le L_out; cmp r, hi; b.lt L_in; [b L_out]; L_out:` -> `(sub x16, r, lo1); cmp ..., hi-lo1; b.cc L_in`
 * 4) `cmp r, lo; b.lt/le L_out; cmp r, hi; b.ge L_out`                   -> `(sub x16, r, lo1); cmp ..., hi-lo1; b.cs L_out`
 * Valid for all 64-bit signed `r` when `0 <= lo1 <= hi <= 4095` (`lo1 < hi` for half-open), NZCV flags (and `x16` if `lo1 > 0`) are dead.
 */
export function xaBeA64PeepFoldRangeCm(r: unknown, lo: unknown, r1: unknown, refM: unknown, flagM: unknown, x16OkP: unknown, copyM: unknown): unknown {
  if (((r < 0n) ||
    (r > 28n) ||
    (lo < 0n) ||
    (lo > 4095n) ||
    (!(pairp(r1) && pairp(tail(r1)) && pairp(tail(tail(r1))))))) {
    return null;
  } else {
    const b1 = head(r1);
    const s1 = ((al_eq(head(b1), sym("bcond")) && (al_equal(nth(1n, b1), "lt") || al_equal(nth(1n, b1), "l"))) ? [lo, nth(2n, b1), tail(r1)] : ((al_eq(head(b1), sym("bcond")) && al_equal(nth(1n, b1), "le") && (lo < 4095n)) ? [al_wrap((lo + 1n)), nth(2n, b1), tail(r1)] : ((al_eq(head(b1), sym("bcond")) &&
      (al_equal(nth(1n, b1), "ge") || al_equal(nth(1n, b1), "gt") || al_equal(nth(1n, b1), "g")) &&
      al_eq(head(nth(1n, r1)), sym("b")) &&
      al_eq(head(nth(2n, r1)), sym("lbl")) &&
      al_equal(nth(1n, nth(2n, r1)), nth(2n, b1)) &&
      (!(refM === null)) &&
      al_equal((refM.get(nth(2n, b1)) ?? null), 1n) &&
      (al_equal(nth(1n, b1), "ge") || (lo < 4095n))) ? [
      (al_equal(nth(1n, b1), "ge") ? lo : al_wrap((lo + 1n))),
      nth(1n, nth(1n, r1)),
      tail(tail(tail(r1)))
    ] : null)));
    if (((s1 === null) || (!(pairp(nth(2n, s1)) && pairp(tail(nth(2n, s1))))))) {
      return null;
    } else {
      const lo1 = nth(0n, s1);
      const lOut = nth(1n, s1);
      const after1 = nth(2n, s1);
      const c2 = head(after1);
      const b2 = nth(1n, after1);
      const tail0 = tail(tail(after1));
      if ((((lo1 === 0n) || (al_truthy(x16OkP) && (!(r === 16n)))) &&
        al_eq(head(c2), sym("cmp-i")) &&
        (xaBeA64PeepCpReg(nth(1n, c2), copyM) === r) &&
        al_truthy((() => {
          const hi = nth(2n, c2);
          return (al_bool((hi >= lo1)) && al_bool((hi <= 4095n)));
        })()) &&
        al_eq(head(b2), sym("bcond")))) {
        const hi = nth(2n, c2);
        const cc2 = nth(1n, b2);
        const lTgt = nth(2n, b2);
        const tail1 = xaBeA64PeepRangeSkipB(tail0, lOut);
        if ((al_equal(cc2, "le") &&
          al_truthy(xaBeA64PeepLeadingLblP(tail1, lOut)) &&
          al_truthy(xaBeA64PeepFlagsDeadBothP(tail1, lTgt, flagM)) &&
          ((lo1 === 0n) || al_truthy(xaBeA64PeepX16DeadTailP(tail1, x16OkP, 12n))))) {
          return xaBeA64PeepEmitRange(r, lo1, hi, "ls", lTgt, tail1);
        } else if (((al_equal(cc2, "gt") || al_equal(cc2, "g")) &&
          al_equal(lTgt, lOut) &&
          al_truthy(xaBeA64PeepFlagsDeadBothP(tail0, lOut, flagM)) &&
          ((lo1 === 0n) || al_truthy(xaBeA64PeepX16DeadTailP(tail0, x16OkP, 12n))))) {
          return xaBeA64PeepEmitRange(r, lo1, hi, "hi", lOut, tail0);
        } else if (((hi > lo1) &&
          (al_equal(cc2, "lt") || al_equal(cc2, "l")) &&
          al_truthy(xaBeA64PeepLeadingLblP(tail1, lOut)) &&
          al_truthy(xaBeA64PeepFlagsDeadBothP(tail1, lTgt, flagM)) &&
          ((lo1 === 0n) || al_truthy(xaBeA64PeepX16DeadTailP(tail1, x16OkP, 12n))))) {
          return xaBeA64PeepEmitRange(r, lo1, hi, "cc", lTgt, tail1);
        } else if (((hi > lo1) &&
          al_equal(cc2, "ge") &&
          al_equal(lTgt, lOut) &&
          al_truthy(xaBeA64PeepFlagsDeadBothP(tail0, lOut, flagM)) &&
          ((lo1 === 0n) || al_truthy(xaBeA64PeepX16DeadTailP(tail0, x16OkP, 12n))))) {
          return xaBeA64PeepEmitRange(r, lo1, hi, "cs", lOut, tail0);
        } else {
          return null;
        }
      } else {
        return null;
      }
    }
  }
}

/**
 * Fuse sign-bit check `tbnz r, #63, L_out` (or un-inverted `tbz r, #63, L_mid; b L_out; L_mid:`) followed by
 * `cmp r, #hi; b.gt/ge/le/lt` (`0 <= hi < 2^63`) into one unsigned `cmp r, #hi; b.hi/cs/ls/cc` without clobbering `x16`.
 */
export function xaBeA64PeepFoldTbnz63Range(ins: unknown, r1: unknown, refM: unknown, flagM: unknown, copyM: unknown): unknown {
  const op = head(ins);
  if ((!((al_eq(op, sym("tbnz")) || al_eq(op, sym("tbz"))) &&
    (nth(2n, ins) === 63n) &&
    (nth(1n, ins) < 31n) &&
    pairp(r1) &&
    pairp(tail(r1))))) {
    return null;
  } else {
    const r = nth(1n, ins);
    const s1 = (al_eq(op, sym("tbnz")) ? cons(nth(3n, ins), r1) : ((pairp(tail(tail(r1))) &&
      al_eq(head(head(r1)), sym("b")) &&
      al_eq(head(nth(1n, r1)), sym("lbl")) &&
      al_equal(nth(1n, nth(1n, r1)), nth(3n, ins)) &&
      (!(refM === null)) &&
      al_equal((refM.get(nth(3n, ins)) ?? null), 1n)) ? cons(nth(1n, head(r1)), tail(tail(r1))) : null));
    if (((s1 === null) || (!(pairp(tail(s1)) && pairp(tail(tail(s1))))))) {
      return null;
    } else {
      const lOut = head(s1);
      const after1 = tail(s1);
      const c2 = head(after1);
      const b2 = nth(1n, after1);
      const tail0 = tail(tail(after1));
      const c2Ok = (
        (al_eq(head(c2), sym("cmp-i")) || al_eq(head(c2), sym("cmp-i12"))) &&
        (
          al_bool((xaBeA64PeepCpReg(nth(1n, c2), copyM) === r)) &&
          (
            al_bool((nth(2n, c2) >= 0n)) &&
            (al_bool((nth(2n, c2) <= 4095n)) && al_eq(head(b2), sym("bcond")))
          )
        )
      );
      if ((!al_truthy(c2Ok))) {
        return null;
      } else {
        const c2Out = [head(c2), r, nth(2n, c2)];
        const cc2 = nth(1n, b2);
        const lTgt = nth(2n, b2);
        const tail1 = xaBeA64PeepRangeSkipB(tail0, lOut);
        if (((al_equal(cc2, "gt") || al_equal(cc2, "g")) &&
          al_equal(lTgt, lOut) &&
          al_truthy(xaBeA64PeepFlagsDeadBothP(tail0, lOut, flagM)))) {
          return cons(c2Out, cons([sym("bcond"), "hi", lOut], tail0));
        } else if ((al_equal(cc2, "ge") &&
          al_equal(lTgt, lOut) &&
          al_truthy(xaBeA64PeepFlagsDeadBothP(tail0, lOut, flagM)))) {
          return cons(c2Out, cons([sym("bcond"), "cs", lOut], tail0));
        } else if ((al_equal(cc2, "le") &&
          al_truthy(xaBeA64PeepLeadingLblP(tail1, lOut)) &&
          al_truthy(xaBeA64PeepFlagsDeadBothP(tail1, lTgt, flagM)))) {
          return cons(c2Out, cons([sym("bcond"), "ls", lTgt], tail1));
        } else if (((al_equal(cc2, "lt") || al_equal(cc2, "l")) &&
          al_truthy(xaBeA64PeepLeadingLblP(tail1, lOut)) &&
          al_truthy(xaBeA64PeepFlagsDeadBothP(tail1, lTgt, flagM)))) {
          return cons(c2Out, cons([sym("bcond"), "cc", lTgt], tail1));
        } else {
          return null;
        }
      }
    }
  }
}

/** Skip leading `(lbl ...)` entries in `xs` to locate the first real instruction of a label block. */
// local
function xaBeA64PeepSkipLbls(xs: unknown): unknown {
  if ((pairp(xs) && al_eq(head(head(xs)), sym("lbl")))) {
    return xaBeA64PeepSkipLbls(tail(xs));
  } else {
    return xs;
  }
}

/** Optional fallthrough target immediately after a conditional branch (either a leading local label or an unconditional `b`). */
// local
function xaBeA64PeepBrFallTgt(xs: unknown): unknown {
  if ((!pairp(xs))) {
    return null;
  } else if ((al_eq(head(head(xs)), sym("lbl")) && al_truthy(xaBeA64PeepLocalLblP(nth(1n, head(xs)))))) {
    return nth(1n, head(xs));
  } else if (al_eq(head(head(xs)), sym("b"))) {
    return nth(1n, head(xs));
  } else {
    return null;
  }
}

/**
 * Build forward-only `cmpbr-m` mapping non-backedge local labels whose body begins with `cmp-i; bcond` or `cbz`/`cbnz`
 * to `(kind reg imm cc taken-tgt fall-tgt)` for static jump threading.
 */
// local
function xaBeA64PeepBuildCmpbr(xs: unknown, backM: unknown, m: unknown): unknown {
  if ((xs === null)) {
    return m;
  } else {
    const ins = head(xs);
    const r1 = tail(xs);
    if ((al_eq(head(ins), sym("lbl")) &&
      al_truthy(xaBeA64PeepLocalLblP(nth(1n, ins))) &&
      (!(backM.has(nth(1n, ins)))))) {
      const lbl = nth(1n, ins);
      const body = xaBeA64PeepSkipLbls(r1);
      const i1 = (pairp(body) ? head(body) : null);
      const r2 = (pairp(body) ? tail(body) : null);
      if ((pairp(i1) &&
        al_eq(head(i1), sym("cmp-i")) &&
        (nth(1n, i1) < 31n) &&
        pairp(r2) &&
        al_eq(head(head(r2)), sym("bcond")))) {
        const b1 = head(r2);
        return xaBeA64PeepBuildCmpbr(r1, backM, mapPut(m, lbl, [sym("cmp"), nth(1n, i1), nth(2n, i1), nth(1n, b1), nth(2n, b1), xaBeA64PeepBrFallTgt(tail(r2))]));
      } else if ((pairp(i1) &&
        (al_eq(head(i1), sym("cbz")) || al_eq(head(i1), sym("cbnz"))) &&
        (nth(1n, i1) < 31n))) {
        return xaBeA64PeepBuildCmpbr(r1, backM, mapPut(m, lbl, [head(i1), nth(1n, i1), 0n, "", nth(2n, i1), xaBeA64PeepBrFallTgt(r2)]));
      } else {
        return xaBeA64PeepBuildCmpbr(r1, backM, m);
      }
    } else {
      return xaBeA64PeepBuildCmpbr(r1, backM, m);
    }
  }
}

/**
 * Upgrade a 6-element `cfg` vector to an 8-element vector carrying `cmpbr-m` and `user-fn-p` (`xfn_*` entry) once at `peep-run-r6` entry.
 * Only `xfn_*` functions run strictly after `_start` and `xa_init_program` finish initializing `rt_val_t`/`rt_val_empty_str`/`xsym_*`/`xbig_*`.
 */
// local
function xaBeA64PeepCfgUpgrade(xs: unknown, cfg: unknown): unknown {
  const userFnP = (
    pairp(xs)
      ? (
        al_eq(head(head(xs)), sym("lbl"))
          ? (stringp(head(tail(head(xs)))) ? xaBeA64StrPfxP(head(tail(head(xs))), "xfn_") : null)
          : null
      )
      : null
  );
  return [
    al_vec_ref(cfg, 0n),
    al_vec_ref(cfg, 1n),
    al_vec_ref(cfg, 2n),
    al_vec_ref(cfg, 3n),
    al_vec_ref(cfg, 4n),
    al_vec_ref(cfg, 5n),
    xaBeA64PeepBuildCmpbr(xs, al_vec_ref(cfg, 3n), new Map()),
    userFnP
  ];
}

/** Try statically threading an unconditional `(b tgt)` through a forward `cmp-i; bcond` or `cbz`/`cbnz` label using `kt`. */
// local
function xaBeA64PeepThreadCmpbr(tgt: unknown, kt: unknown, cmpbrM: unknown, flagM: unknown): unknown {
  if (((cmpbrM === null) || (!cmpbrM.has(tgt)) || ((head(kt) === null) && (tail(kt) === null)))) {
    return null;
  } else {
    const ent = (cmpbrM.get(tgt) ?? null);
    const kind = nth(0n, ent);
    const r = nth(1n, ent);
    const imm = nth(2n, ent);
    const cc = nth(3n, ent);
    const btgt = nth(4n, ent);
    const fl = nth(5n, ent);
    const cv = ((head(kt) === null) ? null : xaBeA64PeepAlGet(r, head(kt)));
    const tv = ((tail(kt) === null) ? null : xaBeA64PeepAlGet(r, tail(kt)));
    const stat = (al_eq(kind, sym("cmp")) ? (numberp(cv) ? xaBeA64PeepEvalCmpCc(cc, cv, imm) : ((al_eq(cv, sym("nz")) && (imm === 0n) && (al_equal(cc, "eq") || al_equal(cc, "e"))) ? sym("f") : ((al_eq(cv, sym("nz")) && (imm === 0n) && al_equal(cc, "ne")) ? true : (((!(tv === null)) && (!((imm & 7n) === tv)) && (al_equal(cc, "eq") || al_equal(cc, "e"))) ? sym("f") : (((!(tv === null)) && (!((imm & 7n) === tv)) && al_equal(cc, "ne")) ? true : sym("unk")))))) : (al_equal(cv, 0n) ? (al_eq(kind, sym("cbz")) ? true : sym("f")) : (((!(cv === null)) || ((!(tv === null)) && (!(tv === 0n)))) ? (al_eq(kind, sym("cbz")) ? sym("f") : true) : sym("unk"))));
    if ((al_eq(stat, true) &&
      (!(al_equal(btgt, tgt))) &&
      ((!(al_eq(kind, sym("cmp")))) || (!al_truthy(xaBeA64PeepLocalLblP(btgt))) || flagM.has(btgt)))) {
      return btgt;
    } else if ((al_eq(stat, sym("f")) &&
      (!(fl === null)) &&
      (!(al_equal(fl, tgt))) &&
      ((!(al_eq(kind, sym("cmp")))) || (!al_truthy(xaBeA64PeepLocalLblP(fl))) || flagM.has(fl)))) {
      return fl;
    } else {
      return null;
    }
  }
}

/**
 * Update `ref-m` (saturated at 2) in 8-element `cfg` when `(b old-tgt)` threads to `(b new-tgt)`.
 * Only an exact single-ref count (`1`) drops to 0; saturated counts (`>= 2`) stay saturated so live refs are never orphaned.
 */
// local
function xaBeA64PeepCfgRetarget(cfg: unknown, oldTgt: unknown, newTgt: unknown): unknown {
  const rm0 = al_vec_ref(cfg, 0n);
  const rc = (rm0.get(oldTgt) ?? null);
  const rm1 = (al_equal(rc, 1n) ? mapDel(rm0, oldTgt) : rm0);
  const rm2 = (
    al_truthy(xaBeA64PeepLocalLblP(newTgt))
      ? mapPut(rm1, newTgt, (rm1.has(newTgt) ? 2n : 1n))
      : rm1
  );
  return [
    rm2,
    al_vec_ref(cfg, 1n),
    al_vec_ref(cfg, 2n),
    al_vec_ref(cfg, 3n),
    al_vec_ref(cfg, 4n),
    al_vec_ref(cfg, 5n),
    al_vec_ref(cfg, 6n),
    al_vec_ref(cfg, 7n)
  ];
}

/** Look up known low-3-bit tag `0..7` for GPR `r` (treating `xzr=31` as 0), or nil if unknown. */
// local
function xaBeA64PeepRegTag(r: unknown, kt: unknown): unknown {
  if ((r === 31n)) {
    return 0n;
  } else if ((tail(kt) === null)) {
    return null;
  } else {
    return xaBeA64PeepAlGet(r, tail(kt));
  }
}

/** Static tag `(0..7)` for startup-initialized immutable global value slots loaded by `adr-ldr-x`, or nil. */
// local
function xaBeA64PeepConstLblTag(lbl: unknown): unknown {
  if ((!stringp(lbl))) {
    return null;
  } else if ((al_equal(lbl, "rt_val_t") || al_truthy(xaBeA64StrPfxP(lbl, "xsym_")))) {
    return 3n;
  } else if (al_equal(lbl, "rt_val_empty_str")) {
    return 2n;
  } else if (al_truthy(xaBeA64StrPfxP(lbl, "xbig_"))) {
    return 6n;
  } else {
    return null;
  }
}

/** Compute updated `kt` `(const-m . tag-m)` after a single-GPR-def op in `peep-run-r6`, propagating tag-0 and user-fn const-data tags. */
// local
function xaBeA64PeepKtForOp(op: unknown, ins: unknown, d: unknown, kt: unknown, userFnP: unknown): unknown {
  if ((!(d < 31n))) {
    return kt;
  } else {
    switch (op) {
      case sym("adr-ldr-x"):
      {
        const tv = (al_truthy(userFnP) ? xaBeA64PeepConstLblTag(nth(2n, ins)) : null);
        if ((tv === null)) {
          return xaBeA64PeepKtKill(d, kt);
        } else {
          return xaBeA64PeepKtSet(d, sym("nz"), tv, kt);
        }
      }
      case sym("adr-lbl-add"):
      {
        const lbl = nth(2n, ins);
        const off = nth(3n, ins);
        if ((al_truthy(xaBeA64PeepAligned8LblP(lbl)) && (off >= 0n) && (off <= 7n))) {
          return xaBeA64PeepKtSet(d, sym("nz"), off, kt);
        } else {
          return xaBeA64PeepKtKill(d, kt);
        }
      }
      case sym("add-i"):
      case sym("sub-i"):
      {
        const rn = nth(2n, ins);
        const ta = (((rn < 31n) && (!(tail(kt) === null))) ? xaBeA64PeepAlGet(rn, tail(kt)) : null);
        if ((ta === null)) {
          return xaBeA64PeepKtKill(d, kt);
        } else {
          return xaBeA64PeepKtSet(d, null, ((al_eq(op, sym("sub-i")) ? al_wrap((ta - nth(3n, ins))) : al_wrap((ta + nth(3n, ins)))) & 7n), kt);
        }
      }
      case sym("add-r"):
      case sym("sub-r"):
      {
        const ta = xaBeA64PeepRegTag(nth(2n, ins), kt);
        const tb = xaBeA64PeepRegTag(nth(3n, ins), kt);
        if (((!(ta === null)) && (!(tb === null)))) {
          return xaBeA64PeepKtSet(d, null, ((al_eq(op, sym("sub-r")) ? al_wrap((ta - tb)) : al_wrap((ta + tb))) & 7n), kt);
        } else {
          return xaBeA64PeepKtKill(d, kt);
        }
      }
      case sym("add-r-lsl"):
      case sym("sub-r-lsl"):
      {
        const ta = xaBeA64PeepRegTag(nth(2n, ins), kt);
        const tb = xaBeA64PeepRegTag(nth(3n, ins), kt);
        const sh = nth(4n, ins);
        if (((!(ta === null)) && (sh >= 3n))) {
          return xaBeA64PeepKtSet(d, null, ta, kt);
        } else if (((!(ta === null)) && (!(tb === null)) && (sh >= 0n) && (sh < 3n))) {
          return xaBeA64PeepKtSet(d, null, ((
            al_eq(op, sym("sub-r-lsl"))
              ? al_wrap((ta - al_wrap((tb << (sh & 63n)))))
              : al_wrap((ta + al_wrap((tb << (sh & 63n)))))
          ) & 7n), kt);
        } else {
          return xaBeA64PeepKtKill(d, kt);
        }
      }
      case sym("mul"):
      {
        const ta = xaBeA64PeepRegTag(nth(2n, ins), kt);
        const tb = xaBeA64PeepRegTag(nth(3n, ins), kt);
        if ((al_equal(ta, 0n) || al_equal(tb, 0n))) {
          return xaBeA64PeepKtSet(d, null, 0n, kt);
        } else if (((!(ta === null)) && (!(tb === null)))) {
          return xaBeA64PeepKtSet(d, null, (al_wrap((ta * tb)) & 7n), kt);
        } else {
          return xaBeA64PeepKtKill(d, kt);
        }
      }
      case sym("madd"):
      case sym("msub"):
      {
        const ta = xaBeA64PeepRegTag(nth(2n, ins), kt);
        const tb = xaBeA64PeepRegTag(nth(3n, ins), kt);
        const tc = xaBeA64PeepRegTag(nth(4n, ins), kt);
        const pt = ((al_equal(ta, 0n) || al_equal(tb, 0n)) ? 0n : (((!(ta === null)) && (!(tb === null))) ? (al_wrap((ta * tb)) & 7n) : null));
        if (((!(pt === null)) && (!(tc === null)))) {
          return xaBeA64PeepKtSet(d, null, ((al_eq(op, sym("msub")) ? al_wrap((tc - pt)) : al_wrap((tc + pt))) & 7n), kt);
        } else {
          return xaBeA64PeepKtKill(d, kt);
        }
      }
      case sym("and-r"):
      {
        const ta = xaBeA64PeepRegTag(nth(2n, ins), kt);
        const tb = xaBeA64PeepRegTag(nth(3n, ins), kt);
        if ((al_equal(ta, 0n) || al_equal(tb, 0n))) {
          return xaBeA64PeepKtSet(d, null, 0n, kt);
        } else if (((!(ta === null)) && (!(tb === null)))) {
          return xaBeA64PeepKtSet(d, null, (ta & tb), kt);
        } else {
          return xaBeA64PeepKtKill(d, kt);
        }
      }
      case sym("orr-r"):
      case sym("eor-r"):
      {
        const ta = xaBeA64PeepRegTag(nth(2n, ins), kt);
        const tb = xaBeA64PeepRegTag(nth(3n, ins), kt);
        if (((!(ta === null)) && (!(tb === null)))) {
          return xaBeA64PeepKtSet(d, null, (al_eq(op, sym("orr-r")) ? (ta | tb) : (ta ^ tb)), kt);
        } else {
          return xaBeA64PeepKtKill(d, kt);
        }
      }
      case sym("neg-r"):
      {
        const ta = xaBeA64PeepRegTag(nth(2n, ins), kt);
        if ((!(ta === null))) {
          return xaBeA64PeepKtSet(d, null, (al_wrap((0n - ta)) & 7n), kt);
        } else {
          return xaBeA64PeepKtKill(d, kt);
        }
      }
      case sym("csel"):
      {
        const ta = xaBeA64PeepRegTag(nth(2n, ins), kt);
        const tb = xaBeA64PeepRegTag(nth(3n, ins), kt);
        if (((!(ta === null)) && (!(tb === null)) && (ta === tb))) {
          return xaBeA64PeepKtSet(d, null, ta, kt);
        } else {
          return xaBeA64PeepKtKill(d, kt);
        }
      }
      default:
      {
        return xaBeA64PeepKtKill(d, kt);
      }
    }
  }
}

/** Derive `ext-m` sign/zero-extension fact produced by a general-group op in `peep-run-r6-g7`, or nil. */
// local
function xaBeA64PeepExtForOp(op: unknown, ins: unknown, extM: unknown): unknown {
  switch (op) {
    case sym("csel"):
    {
      return xaBeA64PeepJoinExt(xaBeA64PeepRegExt(nth(2n, ins), extM), xaBeA64PeepRegExt(nth(3n, ins), extM));
    }
    case sym("csinc"):
    {
      if ((nth(3n, ins) === 31n)) {
        return xaBeA64PeepJoinExt(xaBeA64PeepRegExt(nth(2n, ins), extM), cons(sym("zext"), 0n));
      } else {
        return null;
      }
    }
    case sym("csinv"):
    {
      if ((nth(3n, ins) === 31n)) {
        return xaBeA64PeepJoinExt(xaBeA64PeepRegExt(nth(2n, ins), extM), cons(sym("sext"), 0n));
      } else {
        return null;
      }
    }
    case sym("and-r"):
    {
      const ea = xaBeA64PeepRegExt(nth(2n, ins), extM);
      const eb = xaBeA64PeepRegExt(nth(3n, ins), extM);
      if ((pairp(ea) && al_eq(head(ea), sym("zext")) && pairp(eb) && al_eq(head(eb), sym("zext")))) {
        return cons(sym("zext"), ((tail(ea) <= tail(eb)) ? tail(ea) : tail(eb)));
      } else if ((pairp(ea) && al_eq(head(ea), sym("zext")))) {
        return ea;
      } else if ((pairp(eb) && al_eq(head(eb), sym("zext")))) {
        return eb;
      } else {
        return null;
      }
    }
    case sym("orr-r"):
    case sym("eor-r"):
    {
      const ea = xaBeA64PeepRegExt(nth(2n, ins), extM);
      const eb = xaBeA64PeepRegExt(nth(3n, ins), extM);
      if ((pairp(ea) && al_eq(head(ea), sym("zext")) && pairp(eb) && al_eq(head(eb), sym("zext")))) {
        return cons(sym("zext"), ((tail(ea) >= tail(eb)) ? tail(ea) : tail(eb)));
      } else {
        return null;
      }
    }
    case sym("eor-bm"):
    {
      if (((nth(3n, ins) === 0n) &&
        (nth(4n, ins) === 0n) &&
        al_equal(xaBeA64PeepRegExt(nth(2n, ins), extM), cons(sym("zext"), 0n)))) {
        return cons(sym("zext"), 0n);
      } else {
        return null;
      }
    }
    default:
    {
      return xaBeA64PeepOpExt(op);
    }
  }
}

/** Decode `-2^w` (`1 <= w <= 62`) materialized into `x16` by `orr-bm` or `movn`; return `w` or `-1`. */
// local
function xaBeA64PeepNegPow2W(ins: unknown): unknown {
  const op = head(ins);
  if ((al_eq(op, sym("orr-bm")) &&
    al_equal(nth(1n, ins), 16n) &&
    al_equal(nth(2n, ins), 31n) &&
    al_truthy((() => {
      const immr = nth(3n, ins);
      const imms = nth(4n, ins);
      return (al_bool((immr >= 2n)) && (al_bool((immr <= 63n)) && al_bool((imms === al_wrap((immr - 1n))))));
    })()))) {
    return al_wrap((64n - nth(3n, ins)));
  } else if ((al_eq(op, sym("movn")) && al_equal(nth(1n, ins), 16n) && al_equal(nth(3n, ins), 0n))) {
    return xaBeA64ImmPow2K(al_wrap((nth(2n, ins) + 1n)));
  } else {
    return -1n;
  }
}

/** True when `ins` loads `+(2^w - 1)` into `x16` (`orr-bm` or `movz`). */
// local
function xaBeA64PeepPosMaskWP(ins: unknown, w: unknown): unknown {
  const op = head(ins);
  if ((al_eq(op, sym("orr-bm")) &&
    al_equal(nth(1n, ins), 16n) &&
    al_equal(nth(2n, ins), 31n) &&
    al_equal(nth(3n, ins), 0n) &&
    al_equal(nth(4n, ins), al_wrap((w - 1n))))) {
    return true;
  } else if ((al_eq(op, sym("movz")) && al_equal(nth(1n, ins), 16n) && al_equal(nth(3n, ins), 0n))) {
    return al_bool((xaBeA64ImmPow2K(al_wrap((nth(2n, ins) + 1n))) === w));
  } else {
    return null;
  }
}

/**
 * Fuse signed bit-width range check `r < -2^w || r > 2^w - 1` (`1 <= w <= 62`, e.g. `i32` `w=31`, fixnum `w=60`)
 * from 6 insns / 2 branches into 3 insns / 1 branch: `(sbfm 16 r 0 w); (cmp-r r 16); (bcond "ne"|"eq" tgt)`.
 */
export function xaBeA64PeepFoldSwidthRange(ins: unknown, r1: unknown, flagM: unknown, x16OkP: unknown, copyM: unknown): unknown {
  const w = (al_truthy(x16OkP) ? xaBeA64PeepNegPow2W(ins) : -1n);
  if (((w < 1n) ||
    (!(pairp(r1) && pairp(tail(r1)) && pairp(tail(tail(r1))) && pairp(tail(tail(tail(r1)))))))) {
    return null;
  } else {
    const cm1 = ((copyM === null) ? null : xaBeA64PeepAlDelCopy(16n, copyM, null));
    const c1 = nth(0n, r1);
    const b1 = nth(1n, r1);
    const r0 = (
      (al_eq(head(c1), sym("cmp-r")) &&
        al_equal(nth(2n, c1), 16n) &&
        (nth(1n, c1) < 29n) &&
        (!(nth(1n, c1) === 16n)))
        ? xaBeA64PeepCpReg(nth(1n, c1), cm1)
        : -1n
    );
    const r = (((r0 >= 0n) && (r0 < 29n) && (!(r0 === 16n))) ? r0 : -1n);
    if (((r < 0n) ||
      (!(al_eq(head(b1), sym("bcond")))) ||
      (!(al_equal(nth(1n, b1), "lt") || al_equal(nth(1n, b1), "l"))))) {
      return null;
    } else {
      const lOut = nth(2n, b1);
      const after1 = tail(tail(r1));
      const i3 = head(after1);
      const hiPair = ((pairp(tail(after1)) &&
        pairp(tail(tail(after1))) &&
        al_truthy(xaBeA64PeepPosMaskWP(i3, w)) &&
        al_eq(head(head(tail(after1))), sym("cmp-r")) &&
        al_equal(nth(2n, head(tail(after1))), 16n) &&
        (xaBeA64PeepCpReg(nth(1n, head(tail(after1))), cm1) === r) &&
        al_eq(head(head(tail(tail(after1)))), sym("bcond"))) ? cons(head(tail(tail(after1))), tail(tail(tail(after1)))) : (((w <= 12n) &&
        pairp(tail(after1)) &&
        al_eq(head(i3), sym("cmp-i")) &&
        (xaBeA64PeepCpReg(nth(1n, i3), cm1) === r) &&
        (nth(2n, i3) === al_wrap((al_wrap((1n << (w & 63n))) - 1n))) &&
        al_eq(head(head(tail(after1))), sym("bcond"))) ? cons(head(tail(after1)), tail(tail(after1))) : null));
      if ((hiPair === null)) {
        return null;
      } else {
        const b2 = head(hiPair);
        const tail0 = tail(hiPair);
        const cc2 = nth(1n, b2);
        const lTgt = nth(2n, b2);
        const tail1 = xaBeA64PeepRangeSkipB(tail0, lOut);
        if (((al_equal(cc2, "gt") || al_equal(cc2, "g")) &&
          al_equal(lTgt, lOut) &&
          al_truthy(xaBeA64PeepFlagsDeadBothP(tail0, lOut, flagM)) &&
          al_truthy(xaBeA64PeepX16DeadTailP(tail0, x16OkP, 12n)))) {
          return cons(
            [sym("sbfm"), 16n, r, 0n, w],
            cons([sym("cmp-r"), r, 16n], cons([sym("bcond"), "ne", lOut], tail0))
          );
        } else if ((al_equal(cc2, "le") &&
          al_truthy(xaBeA64PeepLeadingLblP(tail1, lOut)) &&
          al_truthy(xaBeA64PeepFlagsDeadBothP(tail1, lTgt, flagM)) &&
          al_truthy(xaBeA64PeepX16DeadTailP(tail1, x16OkP, 12n)))) {
          return cons(
            [sym("sbfm"), 16n, r, 0n, w],
            cons([sym("cmp-r"), r, 16n], cons([sym("bcond"), "eq", lTgt], tail1))
          );
        } else if ((al_equal(cc2, "le") &&
          pairp(tail0) &&
          al_eq(head(head(tail0)), sym("b")) &&
          al_equal(head(tail(head(tail0))), lOut) &&
          al_truthy(xaBeA64PeepFlagsDeadBothP(tail0, lTgt, flagM)) &&
          al_truthy(xaBeA64PeepX16DeadTailP(tail0, x16OkP, 12n)))) {
          return cons(
            [sym("sbfm"), 16n, r, 0n, w],
            cons([sym("cmp-r"), r, 16n], cons([sym("bcond"), "eq", lTgt], tail0))
          );
        } else {
          return null;
        }
      }
    }
  }
}

/** Return an NZCV 4-bit immediate (`N=8, Z=4, C=2, V=1`) that forces condition `cc` to evaluate TRUE, or nil if unsupported. */
// local
function xaBeA64PeepCcNzcvTrue(cc: unknown): unknown {
  if ((al_equal(cc, "eq") ||
    al_equal(cc, "e") ||
    al_equal(cc, "le") ||
    al_equal(cc, "ls") ||
    al_equal(cc, "be"))) {
    return 4n;
  } else if ((al_equal(cc, "ne") ||
    al_equal(cc, "ge") ||
    al_equal(cc, "gt") ||
    al_equal(cc, "g") ||
    al_equal(cc, "cc") ||
    al_equal(cc, "lo") ||
    al_equal(cc, "b") ||
    al_equal(cc, "pl"))) {
    return 0n;
  } else if ((al_equal(cc, "lt") || al_equal(cc, "l") || al_equal(cc, "mi"))) {
    return 8n;
  } else if ((al_equal(cc, "cs") ||
    al_equal(cc, "hs") ||
    al_equal(cc, "ae") ||
    al_equal(cc, "hi") ||
    al_equal(cc, "a"))) {
    return 2n;
  } else {
    return null;
  }
}

/**
 * Fuse two same-target branches `(bcond cc1 tgt) (cmp-i r2 imm5) (bcond cc2 tgt)` (`0 <= imm5 <= 31`) or
 * `(bcond cc1 tgt) (cbz/cbnz r2 tgt)` into one branchless `(ccmp-i r2 imm5 nzcv (inv cc1)) (bcond cc2 tgt)`.
 */
export function xaBeA64PeepFoldCcmp(ins: unknown, r1: unknown, flagM: unknown, copyM: unknown): unknown {
  if (((!(al_eq(head(ins), sym("bcond")))) || (flagM === null) || (!pairp(r1)))) {
    return null;
  } else {
    const cc1 = nth(1n, ins);
    const tgt = nth(2n, ins);
    const inv1 = ((xaBeA64CcCode(cc1) < 14n) ? xaBeA64InvertCc(cc1) : null);
    const i1 = head(r1);
    const op1 = head(i1);
    if ((inv1 === null)) {
      return null;
    } else if ((al_eq(op1, sym("cmp-i")) &&
      (nth(1n, i1) < 31n) &&
      (nth(2n, i1) >= 0n) &&
      (nth(2n, i1) <= 31n) &&
      pairp(tail(r1)) &&
      al_eq(head(head(tail(r1))), sym("bcond")) &&
      al_equal(nth(2n, head(tail(r1))), tgt))) {
      const b2 = head(tail(r1));
      const cc2 = nth(1n, b2);
      const nzcv = xaBeA64PeepCcNzcvTrue(cc2);
      const tail_2 = tail(tail(r1));
      const r2 = xaBeA64PeepCpReg(nth(1n, i1), copyM);
      if (((!(nzcv === null)) && (r2 < 31n) && al_truthy(xaBeA64PeepFlagsDeadBothP(tail_2, tgt, flagM)))) {
        return cons([sym("ccmp-i"), r2, nth(2n, i1), nzcv, inv1], cons(b2, tail_2));
      } else {
        return null;
      }
    } else if (((al_eq(op1, sym("cbz")) || al_eq(op1, sym("cbnz"))) &&
      (nth(1n, i1) < 31n) &&
      al_equal(nth(2n, i1), tgt))) {
      const tail_2 = tail(r1);
      const r2 = xaBeA64PeepCpReg(nth(1n, i1), copyM);
      const isZ = al_eq(op1, sym("cbz"));
      if (((r2 < 31n) && al_truthy(xaBeA64PeepFlagsDeadBothP(tail_2, tgt, flagM)))) {
        return cons(
          [sym("ccmp-i"), r2, 0n, (al_truthy(isZ) ? 4n : 0n), inv1],
          cons([sym("bcond"), (al_truthy(isZ) ? "eq" : "ne"), tgt], tail_2)
        );
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

/** Collect labels referenced by non-branch forms (`adr-lbl`/`u64-lbl`/`addr`/etc.) that must not be deduplicated. */
// local
function xaBeA64PeepTrapNonbrRefs(xs: unknown, m: unknown): unknown {
  if ((xs === null)) {
    return m;
  } else {
    const ins = head(xs);
    const op = head(ins);
    switch (op) {
      case sym("u64-lbl"):
      case sym("addr"):
      {
        return xaBeA64PeepTrapNonbrRefs(tail(xs), mapPut(m, nth(1n, ins), true));
      }
      case sym("bl"):
      {
        return xaBeA64PeepTrapNonbrRefs(tail(xs), (al_truthy(xaBeA64PeepLocalLblP(nth(1n, ins))) ? mapPut(m, nth(1n, ins), true) : m));
      }
      case sym("adr-lbl"):
      case sym("adr-lbl-add"):
      case sym("adr-ldr-x"):
      case sym("adr-ldr-w"):
      case sym("adr-ldr-h"):
      case sym("adr-ldr-b"):
      case sym("adrp-lbl"):
      case sym("adrp-add-lbl"):
      case sym("adrp-ldr-lbl"):
      {
        return xaBeA64PeepTrapNonbrRefs(tail(xs), mapPut(m, nth(2n, ins), true));
      }
      case sym("adr-str-x"):
      case sym("adr-str-w"):
      case sym("adr-str-h"):
      case sym("adr-str-b"):
      case sym("adrp-str-lbl"):
      {
        return xaBeA64PeepTrapNonbrRefs(tail(xs), mapPut(m, nth(3n, ins), true));
      }
      default:
      {
        return xaBeA64PeepTrapNonbrRefs(tail(xs), m);
      }
    }
  }
}

/** True when `lbl` is a verified noreturn trap target safe inside a deduplicated cold `(brk ...)` stub. */
// local
function xaBeA64PeepTrapBlOkP(lbl: unknown): unknown {
  return (
    stringp(lbl)
      ? (
        (!(al_equal(lbl, "rt_err_i64_msg")))
          ? al_or(
            xaBeA64PeepNoreturnTrapP(lbl),
            () => al_or(
              xaBeA64StrPfxP(lbl, "rt_err_"),
              () => (
                al_equal(lbl, "rt_b_error") ||
                (
                  al_equal(lbl, "rt_fatal_str") ||
                  (
                    al_equal(lbl, "rt_fx_ovf") ||
                    (
                      al_equal(lbl, "rt_type_err") ||
                      (
                        al_equal(lbl, "rt_bad_ret") ||
                        (al_equal(lbl, "rt_error") || al_equal(lbl, "rt_unwind_return"))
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
  );
}

/** Extract a short (`1..6` insns) branch-free noreturn trap body ending in `(brk ...)` starting at `xs`; returns `(body . after)` or nil. */
// local
function xaBeA64PeepTrapTake(xs: unknown, acc: unknown, n: unknown): unknown {
  if (((xs === null) || (n >= 6n))) {
    return null;
  } else {
    const ins = head(xs);
    const op = head(ins);
    if (al_eq(op, sym("brk"))) {
      return cons(reverse(cons(ins, acc)), tail(xs));
    } else if ((al_eq(op, sym("lbl")) ||
      al_eq(op, sym("b")) ||
      al_eq(op, sym("b-far")) ||
      al_eq(op, sym("bcond")) ||
      al_eq(op, sym("bcond-far")) ||
      al_eq(op, sym("cbz")) ||
      al_eq(op, sym("cbnz")) ||
      al_eq(op, sym("cbz-far")) ||
      al_eq(op, sym("cbnz-far")) ||
      al_eq(op, sym("tbz")) ||
      al_eq(op, sym("tbnz")) ||
      al_eq(op, sym("tbz-far")) ||
      al_eq(op, sym("tbnz-far")) ||
      al_eq(op, sym("ret")) ||
      al_eq(op, sym("br")) ||
      al_eq(op, sym("blr")) ||
      (al_eq(op, sym("bl")) && (!(al_truthy(xaBeA64PeepTrapBlOkP(nth(1n, ins)))))))) {
      return null;
    } else {
      return xaBeA64PeepTrapTake(tail(xs), cons(ins, acc), al_wrap((n + 1n)));
    }
  }
}

/** Scan `xs` for identical unreachable-by-fallthrough local-labeled `(brk ...)` cold stubs, building `dup-m` (`L_dup -> L_first`). */
// local
function xaBeA64PeepTrapScan(xs: unknown, deadFt: unknown, nonbrM: unknown, seenM: unknown, dupM: unknown): unknown {
  if ((xs === null)) {
    return dupM;
  } else {
    const ins = head(xs);
    const op = head(ins);
    const r1 = tail(xs);
    if ((al_truthy(deadFt) &&
      al_eq(op, sym("lbl")) &&
      al_truthy(xaBeA64PeepLocalLblP(nth(1n, ins))) &&
      (!(nonbrM.has(nth(1n, ins)))))) {
      const tk = xaBeA64PeepTrapTake(r1, null, 0n);
      if ((tk === null)) {
        return xaBeA64PeepTrapScan(r1, null, nonbrM, seenM, dupM);
      } else {
        const l = nth(1n, ins);
        const body = head(tk);
        const first = (seenM.get(body) ?? null);
        if ((first === null)) {
          return xaBeA64PeepTrapScan(tail(tk), true, nonbrM, mapPut(seenM, body, l), dupM);
        } else {
          return xaBeA64PeepTrapScan(tail(tk), true, nonbrM, seenM, mapPut(dupM, l, first));
        }
      }
    } else {
      const dft1 = (
        al_eq(op, sym("b")) ||
        (al_eq(op, sym("b-far")) || (al_eq(op, sym("ret")) || al_eq(op, sym("brk"))))
      );
      return xaBeA64PeepTrapScan(r1, dft1, nonbrM, seenM, dupM);
    }
  }
}

/** Rewrite branch targets through `dup-m` and drop deduplicated unreachable `(lbl L_dup) ... (brk ...)` stubs. */
// local
function xaBeA64PeepTrapRw(xs: unknown, dupM: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const ins = head(xs);
    const op = head(ins);
    const r1 = tail(xs);
    if ((al_eq(op, sym("lbl")) && dupM.has(nth(1n, ins)))) {
      const tk = xaBeA64PeepTrapTake(r1, null, 0n);
      if ((tk === null)) {
        return xaBeA64PeepTrapRw(r1, dupM, cons(ins, acc));
      } else {
        return xaBeA64PeepTrapRw(tail(tk), dupM, acc);
      }
    } else if ((al_eq(op, sym("b")) || al_eq(op, sym("b-far")))) {
      const hit = (dupM.get(nth(1n, ins)) ?? null);
      return xaBeA64PeepTrapRw(r1, dupM, cons(((hit === null) ? ins : [op, hit]), acc));
    } else if ((al_eq(op, sym("bcond")) ||
      al_eq(op, sym("bcond-far")) ||
      al_eq(op, sym("cbz")) ||
      al_eq(op, sym("cbz-far")) ||
      al_eq(op, sym("cbnz")) ||
      al_eq(op, sym("cbnz-far")))) {
      const hit = (dupM.get(nth(2n, ins)) ?? null);
      return xaBeA64PeepTrapRw(r1, dupM, cons(((hit === null) ? ins : [op, nth(1n, ins), hit]), acc));
    } else if ((al_eq(op, sym("tbz")) ||
      al_eq(op, sym("tbz-far")) ||
      al_eq(op, sym("tbnz")) ||
      al_eq(op, sym("tbnz-far")))) {
      const hit = (dupM.get(nth(3n, ins)) ?? null);
      return xaBeA64PeepTrapRw(r1, dupM, cons(((hit === null) ? ins : [op, nth(1n, ins), nth(2n, ins), hit]), acc));
    } else {
      return xaBeA64PeepTrapRw(r1, dupM, cons(ins, acc));
    }
  }
}

/** True when store `ins` writes any byte of the TC catch-record top `[x28 + 208, x28 + 216)`. */
// local
function xaBeA64PeepCtopStoreP(ins: unknown): unknown {
  const op = head(ins);
  const w = (() => {
    switch (op) {
      case sym("str-x"):
      case sym("stur-x"):
      case sym("str-d"):
      case sym("stur-d"):
      {
        return 8n;
      }
      case sym("str-w"):
      case sym("stur-w"):
      case sym("str-s"):
      case sym("stur-s"):
      {
        return 4n;
      }
      case sym("str-h"):
      case sym("stur-h"):
      {
        return 2n;
      }
      case sym("str-b"):
      case sym("stur-b"):
      {
        return 1n;
      }
      case sym("str-q"):
      case sym("stur-q"):
      case sym("stp-off"):
      case sym("stp-d-off"):
      {
        return 16n;
      }
      case sym("stp-q-off"):
      {
        return 32n;
      }
      default:
      {
        return 0n;
      }
    }
  })();
  const pp = (al_eq(op, sym("stp-off")) || (al_eq(op, sym("stp-d-off")) || al_eq(op, sym("stp-q-off"))));
  const o = ((w === 0n) ? 0n : ((!al_truthy(pp)) ? nth(3n, ins) : (al_eq(op, sym("stp-q-off")) ? al_wrap((nth(4n, ins) * 16n)) : al_wrap((nth(4n, ins) * 8n)))));
  return (
    al_bool((w > 0n)) &&
    (
      al_equal((al_truthy(pp) ? nth(3n, ins) : nth(2n, ins)), 28n) &&
      (al_bool((o < 216n)) && al_bool((al_wrap((o + w)) > 208n)))
    )
  );
}

/** True when `xs` writes the TC catch-record top `[x28 + 208]`, disabling trap deduplication across handler depths. */
// local
function xaBeA64PeepHasCatchTopP(xs: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if (al_truthy(xaBeA64PeepCtopStoreP(head(xs)))) {
    return true;
  } else {
    return xaBeA64PeepHasCatchTopP(tail(xs));
  }
}

/** Deduplicate identical local-labeled cold `(brk ...)` trap stubs inside a function (zero-alloc when <2 `brk`s or no dups). */
export function xaBeA64PeepDedupTraps(xs: unknown): unknown {
  if (((xaBeA64IrCountOpLoop(xs, sym("brk"), 0n) < 2n) || al_truthy(xaBeA64PeepHasCatchTopP(xs)))) {
    return xs;
  } else {
    const nonbrM = xaBeA64PeepTrapNonbrRefs(xs, new Map());
    const dupM = xaBeA64PeepTrapScan(xs, null, nonbrM, new Map(), new Map());
    if ((al_len(dupM) === 0n)) {
      return xs;
    } else {
      return xaBeA64PeepTrapRw(xs, dupM, null);
    }
  }
}

/** Public wrapper for signed range-check fusion with empty `copy-m`. */
export function xaBeA64PeepFoldRange(r: unknown, lo: unknown, r1: unknown, refM: unknown, flagM: unknown, x16OkP: unknown): unknown {
  return xaBeA64PeepFoldRangeCm(r, lo, r1, refM, flagM, x16OkP, null);
}

/**
 * Record/intersect forward-only incoming edge state `(copy and slot ext const tag csig mvclr)` at local label `tgt`.
 * Strip `x16`/`x17` from every register-tracked map to preserve strict intra-block scratch register discipline.
 */
export function xaBeA64PeepRecordEdge(tgt: unknown, copyM: unknown, andM: unknown, slotM: unknown, extM: unknown, kt: unknown, cmpSig: unknown, mvclrP: unknown, backM: unknown, edgeM: unknown): unknown {
  if (((!al_truthy(xaBeA64PeepLocalLblP(tgt))) || backM.has(tgt))) {
    return edgeM;
  } else {
    const cm0 = (
      (copyM === null)
        ? null
        : xaBeA64PeepAlDelCopy(17n, xaBeA64PeepAlDelCopy(16n, copyM, null), null)
    );
    const am0 = ((andM === null) ? null : xaBeA64PeepAlDelAnd(17n, xaBeA64PeepAlDelAnd(16n, andM, null), null));
    const sm0 = (
      (slotM === null)
        ? null
        : xaBeA64PeepAlDelSlotReg(17n, xaBeA64PeepAlDelSlotReg(16n, slotM, null), null)
    );
    const em0 = ((extM === null) ? null : xaBeA64PeepAlDelExt(17n, xaBeA64PeepAlDelExt(16n, extM, null), null));
    const kc0 = xaBeA64PeepAlDelKey(17n, xaBeA64PeepAlDelKey(16n, head(kt)));
    const kt0 = xaBeA64PeepAlDelKey(17n, xaBeA64PeepAlDelKey(16n, tail(kt)));
    const cs0 = xaBeA64PeepCsigKill(17n, xaBeA64PeepCsigKill(16n, cmpSig));
    if ((!edgeM.has(tgt))) {
      return mapPut(edgeM, tgt, [cm0, am0, sm0, em0, kc0, kt0, cs0, mvclrP]);
    } else {
      const prev = (edgeM.get(tgt) ?? null);
      return mapPut(edgeM, tgt, [
        xaBeA64PeepAlIsect(nth(0n, prev), cm0, null),
        xaBeA64PeepAlIsect(nth(1n, prev), am0, null),
        xaBeA64PeepAlIsect(nth(2n, prev), sm0, null),
        xaBeA64PeepAlIsect(nth(3n, prev), em0, null),
        xaBeA64PeepConstIsect(nth(4n, prev), kc0, null),
        xaBeA64PeepAlIsect(nth(5n, prev), kt0, null),
        (al_equal(nth(6n, prev), cs0) ? cs0 : null),
        (al_truthy(nth(7n, prev)) ? mvclrP : null)
      ]);
    }
  }
}

/** Derive branch-sensitive `(taken-kt . fall-kt)` for `(bcond cc tgt)` using `cmp-sig` and `and-m`. */
export function xaBeA64PeepRefineBcond(cc: unknown, cmpSig: unknown, andM: unknown, kt: unknown): unknown {
  if ((cmpSig === null)) {
    return cons(kt, kt);
  } else {
    const ci = nth(0n, cmpSig);
    const cop = head(ci);
    if ((al_eq(cop, sym("cmp-i")) && (nth(1n, ci) < 31n))) {
      const r = nth(1n, ci);
      const imm = nth(2n, ci);
      const amHit = (((imm >= 0n) && (imm <= 7n) && (!(andM === null))) ? xaBeA64PeepAlGet(r, andM) : null);
      const tagBase = (
        (pairp(amHit) &&
          al_eq(nth(1n, amHit), sym("and-bm")) &&
          al_equal(nth(2n, amHit), 0n) &&
          al_equal(nth(3n, amHit), 2n))
          ? nth(0n, amHit)
          : -1n
      );
      const eqKt0 = xaBeA64PeepKtSet(r, imm, (imm & 7n), kt);
      const eqKt = (
        (tagBase >= 0n)
          ? xaBeA64PeepKtSet(tagBase, xaBeA64PeepAlGet(tagBase, head(eqKt0)), imm, eqKt0)
          : eqKt0
      );
      const neKt = (
        ((imm === 0n) && (xaBeA64PeepAlGet(r, head(kt)) === null))
          ? xaBeA64PeepKtSet(r, sym("nz"), xaBeA64PeepAlGet(r, tail(kt)), kt)
          : kt
      );
      if ((al_equal(cc, "eq") || al_equal(cc, "e"))) {
        return cons(eqKt, neKt);
      } else if (al_equal(cc, "ne")) {
        return cons(neKt, eqKt);
      } else {
        return cons(kt, kt);
      }
    } else if ((al_eq(cop, sym("tst-bm")) &&
      (nth(1n, ci) < 31n) &&
      al_equal(nth(2n, ci), 0n) &&
      al_equal(nth(3n, ci), 2n))) {
      const r = nth(1n, ci);
      const zKt0 = xaBeA64PeepKtSet(r, xaBeA64PeepAlGet(r, head(kt)), 0n, kt);
      const ohit = ((andM === null) ? null : xaBeA64PeepAlGet(r, andM));
      const zKt = (
        (pairp(ohit) && al_eq(nth(1n, ohit), sym("orr-r")))
          ? (() => {
            const ra = nth(0n, ohit);
            const rb = nth(2n, ohit);
            const kt1 = xaBeA64PeepKtSet(ra, xaBeA64PeepAlGet(ra, head(zKt0)), 0n, zKt0);
            return xaBeA64PeepKtSet(rb, xaBeA64PeepAlGet(rb, head(kt1)), 0n, kt1);
          })()
          : zKt0
      );
      if ((al_equal(cc, "eq") || al_equal(cc, "e"))) {
        return cons(zKt, kt);
      } else if (al_equal(cc, "ne")) {
        return cons(kt, zKt);
      } else {
        return cons(kt, kt);
      }
    } else {
      return cons(kt, kt);
    }
  }
}

/** Update `kt` after an `and-bm`/`and-bm0` instruction (propagating tag-extract constants, cleared low-3-bit tag0, or preserved low tags). */
// local
function xaBeA64PeepKtAndBm(op: unknown, d: unknown, rn: unknown, immr: unknown, imms: unknown, kt: unknown): unknown {
  const rt = (((rn < 31n) && (!(tail(kt) === null))) ? xaBeA64PeepAlGet(rn, tail(kt)) : null);
  if ((al_eq(op, sym("and-bm")) && (immr === 0n) && (imms === 2n) && (!(rt === null)))) {
    return xaBeA64PeepKtSet(d, rt, rt, kt);
  } else if ((al_eq(op, sym("and-bm")) && (immr >= 1n) && (immr <= 61n) && (imms === al_wrap((immr - 1n))))) {
    return xaBeA64PeepKtSet(d, null, 0n, kt);
  } else if ((al_eq(op, sym("and-bm")) && (immr === 0n) && (imms >= 2n) && (!(rt === null)))) {
    return xaBeA64PeepKtSet(d, null, rt, kt);
  } else {
    return xaBeA64PeepKtKill(d, kt);
  }
}

/**
 * Single-pass O(n) forward AArch64 peephole optimizer with forward-edge state intersection (`edge-m`),
 * branch-sensitive `const-m`/`tag-m` propagation, static branch folding, compare-branch jump threading,
 * signed range-check fusion, `[x28+224]` clear tracking, and `fpd-env` x29-derived alias tracking.
 * `cfg` is `(vec ref-m flag-m ret1-m back-m sv-m x16-ok-p [cmpbr-m])`.
 */
export function xaBeA64PeepRunR6(xs: unknown, cfg: unknown, safeSlotMin: unknown, fpdEnv: unknown, fpd: unknown, copyM: unknown, andM: unknown, slotM0: unknown, qslotM0: unknown, extM: unknown, kt: unknown, cmpSig: unknown, mvclrP: unknown, edgeM: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else if (((acc === null) && (al_len(cfg) === 6n))) {
    return xaBeA64PeepRunR6(xs, xaBeA64PeepCfgUpgrade(xs, cfg), safeSlotMin, fpdEnv, fpd, copyM, andM, slotM0, qslotM0, extM, kt, cmpSig, mvclrP, edgeM, acc);
  } else {
    const ins0 = head(xs);
    const ins = ((copyM === null) ? ins0 : xaBeA64PeepCopyPropFpd(ins0, copyM, fpd));
    const r1 = tail(xs);
    const op = head(ins);
    const fpdHit = ((!(fpd === 0n)) ? xaBeA64PeepFpdStoreHitP(ins, fpd) : null);
    const slotM = (al_truthy(fpdHit) ? null : slotM0);
    const qslotM = (al_truthy(fpdHit) ? null : qslotM0);
    const fpd1 = ((fpdEnv === null) ? 0n : xaBeA64PeepFpdStep(ins, fpd, fpdEnv, safeSlotMin));
    switch (op) {
      case sym("lbl"):
      {
        const lbl = head(tail(ins));
        const refM = al_vec_ref(cfg, 0n);
        const backM = al_vec_ref(cfg, 3n);
        const fallP = (
          al_bool((acc === null)) ||
          al_bool((!(al_truthy((() => {
            switch (head(head(acc))) {
              case sym("b"):
              case sym("b-far"):
              case sym("ret"):
              case sym("brk"):
              case sym("br"):
              {
                return true;
              }
              default:
              {
                return null;
              }
            }
          })()))))
        );
        const acc1 = xaBeA64PeepTrimAccLbl(acc, lbl);
        if ((al_truthy(xaBeA64PeepLocalLblP(lbl)) && (!refM.has(lbl)))) {
          return xaBeA64PeepRunR6(r1, cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, qslotM, extM, kt, cmpSig, mvclrP, edgeM, acc1);
        } else if ((al_truthy(xaBeA64PeepLocalLblP(lbl)) && (!backM.has(lbl)) && edgeM.has(lbl))) {
          const ec = (edgeM.get(lbl) ?? null);
          const cmIn = (al_truthy(fallP) ? xaBeA64PeepAlIsect(copyM, nth(0n, ec), null) : nth(0n, ec));
          const amIn = (al_truthy(fallP) ? xaBeA64PeepAlIsect(andM, nth(1n, ec), null) : nth(1n, ec));
          const smIn = (al_truthy(fallP) ? xaBeA64PeepAlIsect(slotM, nth(2n, ec), null) : nth(2n, ec));
          const emIn = (al_truthy(fallP) ? xaBeA64PeepAlIsect(extM, nth(3n, ec), null) : nth(3n, ec));
          const kcIn = (al_truthy(fallP) ? xaBeA64PeepConstIsect(head(kt), nth(4n, ec), null) : nth(4n, ec));
          const ktIn = (al_truthy(fallP) ? xaBeA64PeepAlIsect(tail(kt), nth(5n, ec), null) : nth(5n, ec));
          const csIn = (al_truthy(fallP) ? (al_equal(cmpSig, nth(6n, ec)) ? cmpSig : null) : nth(6n, ec));
          const mvIn = (al_truthy(fallP) ? (al_truthy(mvclrP) ? nth(7n, ec) : null) : nth(7n, ec));
          return xaBeA64PeepRunR6(r1, cfg, safeSlotMin, fpdEnv, fpd1, cmIn, amIn, smIn, null, emIn, cons(kcIn, ktIn), csIn, mvIn, edgeM, cons(ins, acc1));
        } else {
          return xaBeA64PeepRunR6(r1, cfg, safeSlotMin, fpdEnv, fpd1, null, null, null, null, null, cons(null, null), null, null, edgeM, cons(ins, acc1));
        }
      }
      case sym("mov-rr"):
      {
        const d = head(tail(ins));
        const s = nth(2n, ins);
        const fmo = (
          ((d < 31n) && (s < 31n) && (!(d === 29n)) && (!(d === s)) && pairp(r1))
            ? (() => {
              const f0 = xaBeA64PeepFoldMovOp(d, s, head(r1));
              if ((!(f0 === null))) {
                return f0;
              } else {
                return xaBeA64PeepFoldMovMem(d, s, head(r1), tail(r1));
              }
            })()
            : null
        );
        const fmc = (
          ((fmo === null) && (d < 31n) && (s < 31n) && (!(d === 29n)) && (!(d === s)))
            ? xaBeA64PeepFoldMovCmpBr(d, s, r1, al_vec_ref(cfg, 2n))
            : null
        );
        if (al_equal(d, s)) {
          return xaBeA64PeepRunR6(r1, cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, qslotM, extM, kt, cmpSig, mvclrP, edgeM, acc);
        } else if ((!(fmo === null))) {
          return xaBeA64PeepRunR6(cons(fmo, tail(r1)), cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, qslotM, extM, kt, cmpSig, mvclrP, edgeM, acc);
        } else if ((!(fmc === null))) {
          return xaBeA64PeepRunR6(fmc, cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, qslotM, extM, kt, cmpSig, mvclrP, edgeM, acc);
        } else if (((d < 31n) && (!(d === 29n)) && pairp(r1) && al_truthy(xaBeA64PeepKillsGprP(head(r1), d)))) {
          return xaBeA64PeepRunR6(r1, cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, qslotM, extM, kt, cmpSig, mvclrP, edgeM, acc);
        } else if (((d < 31n) &&
          (s < 31n) &&
          (!(copyM === null)) &&
          al_truthy((() => {
            const c1 = xaBeA64PeepAlGet(d, copyM);
            const c2 = xaBeA64PeepAlGet(s, copyM);
            return (
              (al_bool((!(c1 === null))) && al_bool((c1 === s))) ||
              (al_bool((!(c2 === null))) && al_bool((c2 === d)))
            );
          })()))) {
          return xaBeA64PeepRunR6(r1, cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, qslotM, extM, kt, cmpSig, mvclrP, edgeM, acc);
        } else if (((d < 31n) && (s < 31n))) {
          const cm1 = cons(cons(d, s), ((copyM === null) ? null : xaBeA64PeepAlDelCopy(d, copyM, null)));
          const am1 = ((andM === null) ? null : xaBeA64PeepAlDelAnd(d, andM, null));
          const fpRef = al_bool((s === 29n));
          const sm1 = (al_truthy(fpRef) ? null : ((slotM === null) ? null : xaBeA64PeepAlDelSlotReg(d, slotM, null)));
          const qsm1 = (al_truthy(fpRef) ? null : qslotM);
          const sext = ((extM === null) ? null : xaBeA64PeepAlGet(s, extM));
          const em0 = ((extM === null) ? null : xaBeA64PeepAlDelExt(d, extM, null));
          const em1 = ((sext === null) ? em0 : cons(cons(d, sext), em0));
          const sc = ((head(kt) === null) ? null : xaBeA64PeepAlGet(s, head(kt)));
          const st = ((tail(kt) === null) ? null : xaBeA64PeepAlGet(s, tail(kt)));
          const kt1 = xaBeA64PeepKtSet(d, sc, st, kt);
          const cs1 = xaBeA64PeepCsigKill(d, cmpSig);
          return xaBeA64PeepRunR6(r1, cfg, safeSlotMin, fpdEnv, fpd1, cm1, am1, sm1, qsm1, em1, kt1, cs1, mvclrP, edgeM, cons(ins, acc));
        } else {
          return xaBeA64PeepRunR6(r1, cfg, safeSlotMin, fpdEnv, fpd1, null, null, null, null, null, cons(null, null), null, null, edgeM, cons(ins, acc));
        }
      }
      case sym("b"):
      {
        const tgt = head(tail(ins));
        const backM = al_vec_ref(cfg, 3n);
        const th = xaBeA64PeepThreadCmpbr(tgt, kt, al_vec_ref(cfg, 6n), al_vec_ref(cfg, 1n));
        if ((!(th === null))) {
          return xaBeA64PeepRunR6(cons([sym("b"), th], r1), xaBeA64PeepCfgRetarget(cfg, tgt, th), safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, qslotM, extM, kt, cmpSig, mvclrP, edgeM, acc);
        } else if (al_truthy(xaBeA64PeepLeadingLblP(r1, tgt))) {
          return xaBeA64PeepRunR6(r1, cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, qslotM, extM, kt, cmpSig, mvclrP, edgeM, acc);
        } else if ((pairp(acc) &&
          al_truthy((() => {
            const op0 = head(head(acc));
            return (
              (al_eq(op0, sym("bcond")) ||
                al_eq(op0, sym("cbz")) ||
                al_eq(op0, sym("cbnz")) ||
                al_eq(op0, sym("tbz")) ||
                al_eq(op0, sym("tbnz")))
                ? xaBeA64PeepLeadingLblP(r1, xaBeA64PeepBrTgt(head(acc)))
                : null
            );
          })()))) {
          const inv = xaBeA64PeepInvertBr(head(acc), tgt);
          const em1 = xaBeA64PeepRecordEdge(tgt, copyM, andM, slotM, extM, kt, cmpSig, mvclrP, backM, edgeM);
          if ((!(inv === null))) {
            return xaBeA64PeepRunR6(r1, cfg, safeSlotMin, fpdEnv, fpd1, null, null, null, null, null, cons(null, null), null, null, em1, cons(inv, tail(acc)));
          } else {
            return xaBeA64PeepRunR6(r1, cfg, safeSlotMin, fpdEnv, fpd1, null, null, null, null, null, cons(null, null), null, null, em1, cons(ins, acc));
          }
        } else {
          const em1 = xaBeA64PeepRecordEdge(tgt, copyM, andM, slotM, extM, kt, cmpSig, mvclrP, backM, edgeM);
          return xaBeA64PeepRunR6(r1, cfg, safeSlotMin, fpdEnv, fpd1, null, null, null, null, null, cons(null, null), null, null, em1, cons(ins, acc));
        }
      }
      default:
      {
        return xaBeA64PeepRunR6G2(cfg, safeSlotMin, fpdEnv, copyM, andM, extM, kt, cmpSig, mvclrP, edgeM, acc, ins, r1, op, slotM, qslotM, fpd1);
      }
    }
  }
}

/**
 * Dispatch group 2 of `xa-be-a64-peep-run-r6` covering the `bcond cbz cbnz tbz tbnz` arm, split out to
 * respect the function size cap; unmatched keys fall through to `xa-be-a64-peep-run-r6-g3`.
 */
// local
function xaBeA64PeepRunR6G2(cfg: unknown, safeSlotMin: unknown, fpdEnv: unknown, copyM: unknown, andM: unknown, extM: unknown, kt: unknown, cmpSig: unknown, mvclrP: unknown, edgeM: unknown, acc: unknown, ins: unknown, r1: unknown, op: unknown, slotM: unknown, qslotM: unknown, fpd1: unknown): unknown {
  switch (op) {
    case sym("bcond"):
    case sym("cbz"):
    case sym("cbnz"):
    case sym("tbz"):
    case sym("tbnz"):
    {
      const tgt = xaBeA64PeepBrTgt(ins);
      const refM = al_vec_ref(cfg, 0n);
      const flagM = al_vec_ref(cfg, 1n);
      const r1s = xaBeA64PeepSkipUnrefLbls(r1, refM);
      const backM = al_vec_ref(cfg, 3n);
      const selectEx = xaBeA64PeepFoldSelectEx(ins, r1, tgt, refM, backM, flagM, al_vec_ref(cfg, 5n));
      const tbr = ((selectEx === null) ? xaBeA64PeepFoldTbnz63Range(ins, r1, refM, flagM, copyM) : null);
      const ccmp = (
        ((selectEx === null) && (tbr === null) && al_eq(op, sym("bcond")))
          ? xaBeA64PeepFoldCcmp(ins, r1, flagM, copyM)
          : null
      );
      const td = (
        ((selectEx === null) && (tbr === null) && (ccmp === null))
          ? xaBeA64PeepFoldTailDiamond(ins, r1, tgt, refM, backM)
          : null
      );
      const stat = ((al_eq(op, sym("cbz")) || al_eq(op, sym("cbnz"))) ? (() => {
        const cv = ((head(kt) === null) ? null : xaBeA64PeepAlGet(nth(1n, ins), head(kt)));
        if ((cv === null)) {
          return sym("unk");
        } else if (al_equal(cv, 0n)) {
          if (al_eq(op, sym("cbz"))) {
            return true;
          } else {
            return sym("f");
          }
        } else {
          if (al_eq(op, sym("cbz"))) {
            return sym("f");
          } else {
            return true;
          }
        }
      })() : ((al_eq(op, sym("tbz")) || al_eq(op, sym("tbnz"))) ? (() => {
        const r = nth(1n, ins);
        const bit = nth(2n, ins);
        const cv = ((head(kt) === null) ? null : xaBeA64PeepAlGet(r, head(kt)));
        const tv = (((bit <= 2n) && (!(tail(kt) === null))) ? xaBeA64PeepAlGet(r, tail(kt)) : null);
        if ((numberp(cv) && ((bit <= 59n) || (bit === 63n)))) {
          const setP = ((bit === 63n) ? al_bool((cv < 0n)) : al_bool((!((cv & al_wrap((1n << (bit & 63n)))) === 0n))));
          if (al_eq(op, sym("tbnz"))) {
            if (al_truthy(setP)) {
              return true;
            } else {
              return sym("f");
            }
          } else if (al_truthy(setP)) {
            return sym("f");
          } else {
            return true;
          }
        } else if ((!(tv === null))) {
          const setP = al_bool((!((tv & al_wrap((1n << (bit & 63n)))) === 0n)));
          if (al_eq(op, sym("tbnz"))) {
            if (al_truthy(setP)) {
              return true;
            } else {
              return sym("f");
            }
          } else if (al_truthy(setP)) {
            return sym("f");
          } else {
            return true;
          }
        } else {
          return sym("unk");
        }
      })() : ((al_eq(op, sym("bcond")) && (!(cmpSig === null)) && al_eq(head(nth(0n, cmpSig)), sym("cmp-i"))) ? (() => {
        const ci = nth(0n, cmpSig);
        const r = nth(1n, ci);
        const imm = nth(2n, ci);
        const cc = nth(1n, ins);
        const cv = ((head(kt) === null) ? null : xaBeA64PeepAlGet(r, head(kt)));
        const tv = ((tail(kt) === null) ? null : xaBeA64PeepAlGet(r, tail(kt)));
        if (numberp(cv)) {
          return xaBeA64PeepEvalCmpCc(cc, cv, imm);
        } else if ((al_eq(cv, sym("nz")) && (imm === 0n) && (al_equal(cc, "eq") || al_equal(cc, "e")))) {
          return sym("f");
        } else if ((al_eq(cv, sym("nz")) && (imm === 0n) && al_equal(cc, "ne"))) {
          return true;
        } else if (((!(tv === null)) && (!((imm & 7n) === tv)) && (al_equal(cc, "eq") || al_equal(cc, "e")))) {
          return sym("f");
        } else if (((!(tv === null)) && (!((imm & 7n) === tv)) && al_equal(cc, "ne"))) {
          return true;
        } else {
          return sym("unk");
        }
      })() : sym("unk"))));
      if (al_eq(stat, sym("f"))) {
        return xaBeA64PeepRunR6(r1, cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, qslotM, extM, kt, cmpSig, mvclrP, edgeM, acc);
      } else if (al_eq(stat, true)) {
        return xaBeA64PeepRunR6(cons([sym("b"), tgt], r1), cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, qslotM, extM, kt, cmpSig, mvclrP, edgeM, acc);
      } else if ((!(selectEx === null))) {
        return xaBeA64PeepRunR6(xaAppendFast(head(selectEx), tail(selectEx)), cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, qslotM, extM, kt, cmpSig, mvclrP, edgeM, acc);
      } else if ((!(tbr === null))) {
        return xaBeA64PeepRunR6(tbr, cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, qslotM, extM, kt, cmpSig, mvclrP, edgeM, acc);
      } else if ((!(ccmp === null))) {
        return xaBeA64PeepRunR6(ccmp, cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, qslotM, extM, kt, null, mvclrP, edgeM, acc);
      } else if ((!(td === null))) {
        return xaBeA64PeepRunR6(td, cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, qslotM, extM, kt, cmpSig, mvclrP, edgeM, acc);
      } else if (al_truthy(xaBeA64PeepLeadingLblP(r1, tgt))) {
        return xaBeA64PeepRunR6(r1, cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, qslotM, extM, kt, cmpSig, mvclrP, edgeM, acc);
      } else if ((pairp(r1s) &&
        al_eq(head(head(r1s)), sym("b")) &&
        al_truthy(xaBeA64PeepLeadingLblP(tail(r1s), tgt)))) {
        const tgt2 = nth(1n, head(r1s));
        const inv = xaBeA64PeepInvertBr(ins, tgt2);
        if ((!(inv === null))) {
          if (al_truthy(xaBeA64PeepLeadingLblP(tail(r1s), tgt2))) {
            return xaBeA64PeepRunR6(tail(r1s), cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, qslotM, extM, kt, cmpSig, mvclrP, edgeM, acc);
          } else {
            return xaBeA64PeepRunR6(cons(inv, tail(r1s)), cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, qslotM, extM, kt, cmpSig, mvclrP, edgeM, acc);
          }
        } else {
          const em1 = xaBeA64PeepRecordEdge(tgt, copyM, andM, slotM, extM, kt, cmpSig, mvclrP, backM, edgeM);
          return xaBeA64PeepRunR6(r1, cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, qslotM, extM, kt, cmpSig, mvclrP, em1, cons(ins, acc));
        }
      } else {
        const refPr = (al_eq(op, sym("cbz")) ? (() => {
          const r = nth(1n, ins);
          return cons(
            xaBeA64PeepKtSet(r, 0n, 0n, kt),
            (
              (xaBeA64PeepAlGet(r, head(kt)) === null)
                ? xaBeA64PeepKtSet(r, sym("nz"), xaBeA64PeepAlGet(r, tail(kt)), kt)
                : kt
            )
          );
        })() : (al_eq(op, sym("cbnz")) ? (() => {
          const r = nth(1n, ins);
          return cons(
            (
              (xaBeA64PeepAlGet(r, head(kt)) === null)
                ? xaBeA64PeepKtSet(r, sym("nz"), xaBeA64PeepAlGet(r, tail(kt)), kt)
                : kt
            ),
            xaBeA64PeepKtSet(r, 0n, 0n, kt)
          );
        })() : (al_eq(op, sym("bcond")) ? xaBeA64PeepRefineBcond(nth(1n, ins), cmpSig, andM, kt) : cons(kt, kt))));
        const em1 = xaBeA64PeepRecordEdge(tgt, copyM, andM, slotM, extM, head(refPr), cmpSig, mvclrP, backM, edgeM);
        return xaBeA64PeepRunR6(r1, cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, qslotM, extM, tail(refPr), cmpSig, mvclrP, em1, cons(ins, acc));
      }
    }
    default:
    {
      return xaBeA64PeepRunR6G3(cfg, safeSlotMin, fpdEnv, copyM, andM, extM, kt, cmpSig, mvclrP, edgeM, acc, ins, r1, op, slotM, qslotM, fpd1);
    }
  }
}

/**
 * Dispatch group 3 of `xa-be-a64-peep-run-r6` covering the `cmp-i` through `cmp-r tst-r cmp-r-lsl cmp-r-lsr cmp-r...` arms, split out to
 * respect the function size cap; unmatched keys fall through to `xa-be-a64-peep-run-r6-g4`.
 */
// local
function xaBeA64PeepRunR6G3(cfg: unknown, safeSlotMin: unknown, fpdEnv: unknown, copyM: unknown, andM: unknown, extM: unknown, kt: unknown, cmpSig: unknown, mvclrP: unknown, edgeM: unknown, acc: unknown, ins: unknown, r1: unknown, op: unknown, slotM: unknown, qslotM: unknown, fpd1: unknown): unknown {
  switch (op) {
    case sym("cmp-i"):
    {
      const r = head(tail(ins));
      const imm = nth(2n, ins);
      const flagM = al_vec_ref(cfg, 1n);
      const nextBcond = (pairp(r1) && al_eq(head(head(r1)), sym("bcond")));
      const stBr = (
        (al_truthy(nextBcond) && (r < 31n) && ((!(head(kt) === null)) || (!(tail(kt) === null))))
          ? (() => {
            const cv = ((head(kt) === null) ? null : xaBeA64PeepAlGet(r, head(kt)));
            const tv = ((tail(kt) === null) ? null : xaBeA64PeepAlGet(r, tail(kt)));
            if (((!(cv === null)) || (!(tv === null)))) {
              const cc1 = nth(1n, head(r1));
              const raw = (numberp(cv) ? xaBeA64PeepEvalCmpCc(cc1, cv, imm) : ((al_eq(cv, sym("nz")) && (imm === 0n) && (al_equal(cc1, "eq") || al_equal(cc1, "e"))) ? sym("f") : ((al_eq(cv, sym("nz")) && (imm === 0n) && al_equal(cc1, "ne")) ? true : (((!(tv === null)) && (!((imm & 7n) === tv)) && (al_equal(cc1, "eq") || al_equal(cc1, "e"))) ? sym("f") : (((!(tv === null)) && (!((imm & 7n) === tv)) && al_equal(cc1, "ne")) ? true : sym("unk"))))));
              if ((al_eq(raw, sym("f")) && al_truthy(xaBeA64PeepFlagsDeadNextP(tail(r1), flagM, 16n)))) {
                return sym("f");
              } else if ((al_eq(raw, true) &&
                al_truthy((() => {
                  const btgt = nth(2n, head(r1));
                  return (al_bool((!al_truthy(xaBeA64PeepLocalLblP(btgt)))) || al_bool(flagM.has(btgt)));
                })()))) {
                return true;
              } else {
                return sym("unk");
              }
            } else {
              return sym("unk");
            }
          })()
          : sym("unk")
      );
      const rng = (
        (al_truthy(nextBcond) && al_eq(stBr, sym("unk")))
          ? xaBeA64PeepFoldRangeCm(r, imm, r1, al_vec_ref(cfg, 0n), flagM, al_vec_ref(cfg, 5n), copyM)
          : null
      );
      const c1b = (
        (al_truthy(nextBcond) && al_eq(stBr, sym("unk")) && (rng === null))
          ? xaBeA64PeepFoldCmp1bit(r, imm, r1, flagM, al_vec_ref(cfg, 5n), copyM)
          : null
      );
      if (al_eq(stBr, sym("f"))) {
        return xaBeA64PeepRunR6(tail(r1), cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, qslotM, extM, kt, cmpSig, mvclrP, edgeM, acc);
      } else if (al_eq(stBr, true)) {
        return xaBeA64PeepRunR6(cons([sym("b"), nth(2n, head(r1))], tail(r1)), cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, qslotM, extM, kt, cmpSig, mvclrP, edgeM, acc);
      } else if ((!(rng === null))) {
        return xaBeA64PeepRunR6(rng, cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, qslotM, extM, kt, cmpSig, mvclrP, edgeM, acc);
      } else if ((!(c1b === null))) {
        return xaBeA64PeepRunR6(c1b, cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, qslotM, extM, kt, cmpSig, mvclrP, edgeM, acc);
      } else if ((al_equal(imm, 0n) &&
        (r < 29n) &&
        pairp(r1) &&
        al_eq(head(head(r1)), sym("cset")) &&
        (nth(1n, head(r1)) < 29n) &&
        (al_equal(nth(2n, head(r1)), "ne") ||
          al_equal(nth(2n, head(r1)), "eq") ||
          al_equal(nth(2n, head(r1)), "e")) &&
        al_equal(xaBeA64PeepRegExt(r, extM), cons(sym("zext"), 0n)) &&
        al_truthy(xaBeA64PeepFlagsDeadNextP(tail(r1), flagM, 16n)))) {
        const cd = nth(1n, head(r1));
        const ccc = nth(2n, head(r1));
        const rw = (
          al_equal(ccc, "ne")
            ? ((cd === r) ? tail(r1) : cons([sym("mov-rr"), cd, r], tail(r1)))
            : cons([sym("eor-bm"), cd, r, 0n, 0n], tail(r1))
        );
        return xaBeA64PeepRunR6(rw, cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, qslotM, extM, kt, cmpSig, mvclrP, edgeM, acc);
      } else if ((al_equal(imm, 0n) &&
        (r < 31n) &&
        pairp(r1) &&
        al_eq(head(head(r1)), sym("bcond")) &&
        al_truthy((() => {
          const cc1 = nth(1n, head(r1));
          return (
            al_equal(cc1, "eq") ||
            (
              al_equal(cc1, "e") ||
              (
                al_equal(cc1, "ne") ||
                (
                  al_equal(cc1, "lt") ||
                  (
                    al_equal(cc1, "l") ||
                    (
                      al_equal(cc1, "ge") ||
                      (
                        al_equal(cc1, "ls") ||
                        (
                          al_equal(cc1, "be") ||
                          (
                            al_equal(cc1, "hi") ||
                            (
                              al_equal(cc1, "a") ||
                              (
                                al_equal(cc1, "cc") ||
                                (
                                  al_equal(cc1, "lo") ||
                                  (al_equal(cc1, "b") || (al_equal(cc1, "cs") || (al_equal(cc1, "hs") || al_equal(cc1, "ae"))))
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
        })()))) {
        const cc1 = nth(1n, head(r1));
        const tgt1 = nth(2n, head(r1));
        if ((al_equal(cc1, "cc") || al_equal(cc1, "lo") || al_equal(cc1, "b"))) {
          if (al_truthy(xaBeA64PeepFlagsDeadNextP(tail(r1), flagM, 16n))) {
            return xaBeA64PeepRunR6(tail(r1), cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, qslotM, extM, kt, cmpSig, mvclrP, edgeM, acc);
          } else {
            return xaBeA64PeepRunR6(r1, cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, qslotM, extM, kt, [ins, r, -1n], mvclrP, edgeM, cons(ins, acc));
          }
        } else if ((al_equal(cc1, "cs") || al_equal(cc1, "hs") || al_equal(cc1, "ae"))) {
          if (((!al_truthy(xaBeA64PeepLocalLblP(tgt1))) || flagM.has(tgt1))) {
            return xaBeA64PeepRunR6(cons([sym("b"), tgt1], tail(r1)), cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, qslotM, extM, kt, cmpSig, mvclrP, edgeM, acc);
          } else {
            return xaBeA64PeepRunR6(r1, cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, qslotM, extM, kt, [ins, r, -1n], mvclrP, edgeM, cons(ins, acc));
          }
        } else if (al_truthy(xaBeA64PeepFlagsDeadBothP(tail(r1), tgt1, flagM))) {
          const br1 = ((al_equal(cc1, "eq") || al_equal(cc1, "e") || al_equal(cc1, "ls") || al_equal(cc1, "be")) ? [sym("cbz"), r, tgt1] : ((al_equal(cc1, "ne") || al_equal(cc1, "hi") || al_equal(cc1, "a")) ? [sym("cbnz"), r, tgt1] : ((al_equal(cc1, "lt") || al_equal(cc1, "l")) ? [sym("tbnz"), r, 63n, tgt1] : [sym("tbz"), r, 63n, tgt1])));
          return xaBeA64PeepRunR6(cons(br1, tail(r1)), cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, qslotM, extM, kt, cmpSig, mvclrP, edgeM, acc);
        } else {
          return xaBeA64PeepRunR6(r1, cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, qslotM, extM, kt, [ins, r, -1n], mvclrP, edgeM, cons(ins, acc));
        }
      } else if (((!(cmpSig === null)) && al_equal(nth(0n, cmpSig), ins))) {
        return xaBeA64PeepRunR6(r1, cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, qslotM, extM, kt, cmpSig, mvclrP, edgeM, acc);
      } else {
        return xaBeA64PeepRunR6(r1, cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, qslotM, extM, kt, [ins, r, -1n], mvclrP, edgeM, cons(ins, acc));
      }
    }
    case sym("tst-bm"):
    {
      const r = head(tail(ins));
      const flagM = al_vec_ref(cfg, 1n);
      const tagSt = (
        (al_equal(nth(2n, ins), 0n) &&
          al_equal(nth(3n, ins), 2n) &&
          (r < 31n) &&
          (!(tail(kt) === null)) &&
          pairp(r1) &&
          al_eq(head(head(r1)), sym("bcond")) &&
          (al_equal(nth(1n, head(r1)), "eq") ||
            al_equal(nth(1n, head(r1)), "e") ||
            al_equal(nth(1n, head(r1)), "ne")))
          ? (() => {
            const tv = xaBeA64PeepAlGet(r, tail(kt));
            if ((tv === null)) {
              return sym("unk");
            } else {
              const taken = (al_equal(nth(1n, head(r1)), "ne") ? al_bool((!(tv === 0n))) : al_bool((tv === 0n)));
              const btgt = nth(2n, head(r1));
              if ((al_truthy(taken) && ((!al_truthy(xaBeA64PeepLocalLblP(btgt))) || flagM.has(btgt)))) {
                return true;
              } else if (((!al_truthy(taken)) && al_truthy(xaBeA64PeepFlagsDeadNextP(tail(r1), flagM, 16n)))) {
                return sym("f");
              } else {
                return sym("unk");
              }
            }
          })()
          : sym("unk")
      );
      if (al_eq(tagSt, sym("f"))) {
        return xaBeA64PeepRunR6(tail(r1), cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, qslotM, extM, kt, cmpSig, mvclrP, edgeM, acc);
      } else if (al_eq(tagSt, true)) {
        return xaBeA64PeepRunR6(cons([sym("b"), nth(2n, head(r1))], tail(r1)), cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, qslotM, extM, kt, cmpSig, mvclrP, edgeM, acc);
      } else if ((al_equal(nth(3n, ins), 0n) &&
        (r < 31n) &&
        pairp(r1) &&
        al_eq(head(head(r1)), sym("bcond")) &&
        (al_equal(nth(1n, head(r1)), "eq") || al_equal(nth(1n, head(r1)), "ne")) &&
        al_truthy(xaBeA64PeepFlagsDeadBothP(tail(r1), nth(2n, head(r1)), flagM)))) {
        const tb = [
          (al_equal(nth(1n, head(r1)), "eq") ? sym("tbz") : sym("tbnz")),
          r,
          (al_wrap((64n - nth(2n, ins))) & 63n),
          nth(2n, head(r1))
        ];
        return xaBeA64PeepRunR6(cons(tb, tail(r1)), cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, qslotM, extM, kt, cmpSig, mvclrP, edgeM, acc);
      } else if (((!(cmpSig === null)) && al_equal(nth(0n, cmpSig), ins))) {
        return xaBeA64PeepRunR6(r1, cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, qslotM, extM, kt, cmpSig, mvclrP, edgeM, acc);
      } else {
        return xaBeA64PeepRunR6(r1, cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, qslotM, extM, kt, [ins, r, -1n], mvclrP, edgeM, cons(ins, acc));
      }
    }
    case sym("cmn-i"):
    case sym("cmp-i12"):
    case sym("cmn-i12"):
    case sym("tst-bm0"):
    {
      if (((!(cmpSig === null)) && al_equal(nth(0n, cmpSig), ins))) {
        return xaBeA64PeepRunR6(r1, cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, qslotM, extM, kt, cmpSig, mvclrP, edgeM, acc);
      } else {
        return xaBeA64PeepRunR6(r1, cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, qslotM, extM, kt, [ins, nth(1n, ins), -1n], mvclrP, edgeM, cons(ins, acc));
      }
    }
    case sym("cmp-r"):
    case sym("tst-r"):
    case sym("cmp-r-lsl"):
    case sym("cmp-r-lsr"):
    case sym("cmp-r-asr"):
    case sym("tst-r-lsl"):
    case sym("tst-r-lsr"):
    case sym("tst-r-asr"):
    {
      if (((!(cmpSig === null)) && al_equal(nth(0n, cmpSig), ins))) {
        return xaBeA64PeepRunR6(r1, cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, qslotM, extM, kt, cmpSig, mvclrP, edgeM, acc);
      } else {
        return xaBeA64PeepRunR6(r1, cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, qslotM, extM, kt, [ins, nth(1n, ins), nth(2n, ins)], mvclrP, edgeM, cons(ins, acc));
      }
    }
    default:
    {
      return xaBeA64PeepRunR6G4(cfg, safeSlotMin, fpdEnv, copyM, andM, extM, kt, cmpSig, mvclrP, edgeM, acc, ins, r1, op, slotM, qslotM, fpd1);
    }
  }
}

/**
 * Dispatch group 4 of `xa-be-a64-peep-run-r6` covering the `add-i sub-i` through `ubfm sbfm` arms, split out to
 * respect the function size cap; unmatched keys fall through to `xa-be-a64-peep-run-r6-g5`.
 */
// local
function xaBeA64PeepRunR6G4(cfg: unknown, safeSlotMin: unknown, fpdEnv: unknown, copyM: unknown, andM: unknown, extM: unknown, kt: unknown, cmpSig: unknown, mvclrP: unknown, edgeM: unknown, acc: unknown, ins: unknown, r1: unknown, op: unknown, slotM: unknown, qslotM: unknown, fpd1: unknown): unknown {
  switch (op) {
    case sym("add-i"):
    case sym("sub-i"):
    {
      const retgt = xaBeA64PeepTryRetarget(ins, r1);
      if ((al_equal(nth(1n, ins), nth(2n, ins)) && al_equal(nth(3n, ins), 0n))) {
        return xaBeA64PeepRunR6(r1, cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, qslotM, extM, kt, cmpSig, mvclrP, edgeM, acc);
      } else if ((!(retgt === null))) {
        return xaBeA64PeepRunR6(cons(retgt, tail(r1)), cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, qslotM, extM, kt, cmpSig, mvclrP, edgeM, acc);
      } else {
        const aa = (pairp(r1) ? xaBeA64PeepFoldAddAdd(ins, head(r1)) : null);
        if (al_eq(aa, sym("nop"))) {
          return xaBeA64PeepRunR6(tail(r1), cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, qslotM, extM, kt, cmpSig, mvclrP, edgeM, acc);
        } else if ((!(aa === null))) {
          return xaBeA64PeepRunR6(cons(aa, tail(r1)), cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, qslotM, extM, kt, cmpSig, mvclrP, edgeM, acc);
        } else {
          const folded = (pairp(r1) ? xaBeA64PeepFoldAddLoad(ins, head(r1)) : null);
          if ((!(folded === null))) {
            return xaBeA64PeepRunR6(cons(folded, tail(r1)), cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, qslotM, extM, kt, cmpSig, mvclrP, edgeM, acc);
          } else {
            const d = nth(1n, ins);
            const rn = nth(2n, ins);
            const imm = nth(3n, ins);
            const sig = (((d < 31n) && (rn < 31n) && (!(d === rn)) && (!(rn === 29n))) ? [rn, op, imm] : null);
            const cur = (((sig === null) || (andM === null)) ? null : xaBeA64PeepAlGet(d, andM));
            if (((!(sig === null)) && al_equal(cur, sig))) {
              return xaBeA64PeepRunR6(r1, cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, qslotM, extM, kt, cmpSig, mvclrP, edgeM, acc);
            } else {
              const cm1 = (((d < 31n) && (!(copyM === null))) ? xaBeA64PeepAlDelCopy(d, copyM, null) : copyM);
              const am0 = (((d < 31n) && (!(andM === null))) ? xaBeA64PeepAlDelAnd(d, andM, null) : andM);
              const am1 = ((sig === null) ? am0 : cons(cons(d, sig), am0));
              const em1 = (((d < 31n) && (!(extM === null))) ? xaBeA64PeepAlDelExt(d, extM, null) : extM);
              const fpRef = al_equal(rn, 29n);
              const sm1 = (al_truthy(fpRef) ? null : (((d < 31n) && (!(slotM === null))) ? xaBeA64PeepAlDelSlotReg(d, slotM, null) : slotM));
              const qsm1 = (al_truthy(fpRef) ? null : qslotM);
              const kt1 = xaBeA64PeepKtForOp(op, ins, d, kt, al_vec_ref(cfg, 7n));
              const cs1 = xaBeA64PeepCsigKill(d, cmpSig);
              return xaBeA64PeepRunR6(r1, cfg, safeSlotMin, fpdEnv, fpd1, cm1, am1, sm1, qsm1, em1, kt1, cs1, mvclrP, edgeM, cons(ins, acc));
            }
          }
        }
      }
    }
    case sym("ubfm"):
    case sym("sbfm"):
    {
      const d = nth(1n, ins);
      const rn = nth(2n, ins);
      const immr = nth(3n, ins);
      const imms = nth(4n, ins);
      const isLsl = (al_eq(op, sym("ubfm")) && (al_bool((immr >= 1n)) && al_bool((imms === al_wrap((immr - 1n))))));
      const lslK = (al_truthy(isLsl) ? al_wrap((64n - immr)) : 0n);
      const retgt = xaBeA64PeepTryRetarget(ins, r1);
      const shAlu = (((retgt === null) && pairp(r1)) ? xaBeA64PeepFoldShiftAluEx(ins, head(r1), tail(r1)) : null);
      if ((!(retgt === null))) {
        return xaBeA64PeepRunR6(cons(retgt, tail(r1)), cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, qslotM, extM, kt, cmpSig, mvclrP, edgeM, acc);
      } else if (((immr === 0n) &&
        (d < 31n) &&
        (rn < 31n) &&
        (!(extM === null)) &&
        al_truthy(xaBeA64PeepExtRedundantP(xaBeA64PeepAlGet(rn, extM), al_eq(op, sym("sbfm")), imms)))) {
        if ((d === rn)) {
          return xaBeA64PeepRunR6(r1, cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, qslotM, extM, kt, cmpSig, mvclrP, edgeM, acc);
        } else {
          return xaBeA64PeepRunR6(cons([sym("mov-rr"), d, rn], r1), cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, qslotM, extM, kt, cmpSig, mvclrP, edgeM, acc);
        }
      } else if ((al_truthy(isLsl) &&
        (d < 31n) &&
        (rn < 31n) &&
        pairp(r1) &&
        al_eq(head(head(r1)), sym("and-bm")) &&
        (nth(1n, head(r1)) < 31n) &&
        al_equal(nth(2n, head(r1)), d) &&
        (nth(3n, head(r1)) >= 1n) &&
        (nth(4n, head(r1)) === al_wrap((nth(3n, head(r1)) - 1n))) &&
        (al_wrap((64n - nth(3n, head(r1)))) <= lslK))) {
        const d2 = nth(1n, head(r1));
        return xaBeA64PeepRunR6((al_equal(d2, d) ? cons(ins, tail(r1)) : cons(ins, cons([sym("mov-rr"), d2, d], tail(r1)))), cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, qslotM, extM, kt, cmpSig, mvclrP, edgeM, acc);
      } else if ((al_truthy(isLsl) &&
        (d < 31n) &&
        (rn < 31n) &&
        pairp(r1) &&
        al_eq(head(head(r1)), sym("and-bm")) &&
        al_equal(nth(1n, head(r1)), d) &&
        al_equal(nth(2n, head(r1)), d) &&
        al_truthy((() => {
          const ir1 = nth(3n, head(r1));
          const lo = ((ir1 === 0n) ? 0n : al_wrap((64n - ir1)));
          const hi = al_wrap((lo + nth(4n, head(r1))));
          return (al_bool((lo <= lslK)) && al_bool((hi < 63n)));
        })()))) {
        const ir1 = nth(3n, head(r1));
        const lo = ((ir1 === 0n) ? 0n : al_wrap((64n - ir1)));
        const hi = al_wrap((lo + nth(4n, head(r1))));
        const repl = ((hi < lslK) ? [sym("movz"), d, 0n, 0n] : [sym("ubfm"), d, rn, immr, al_wrap((hi - lslK))]);
        return xaBeA64PeepRunR6(cons(repl, tail(r1)), cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, qslotM, extM, kt, cmpSig, mvclrP, edgeM, acc);
      } else if ((al_truthy(isLsl) &&
        (d < 31n) &&
        (rn < 31n) &&
        pairp(r1) &&
        (al_eq(head(head(r1)), sym("sbfm")) || al_eq(head(head(r1)), sym("ubfm"))) &&
        al_equal(nth(1n, head(r1)), d) &&
        al_equal(nth(2n, head(r1)), d) &&
        (nth(3n, head(r1)) >= lslK) &&
        al_equal(nth(4n, head(r1)), 63n))) {
        return xaBeA64PeepRunR6(cons([head(head(r1)), d, rn, al_wrap((nth(3n, head(r1)) - lslK)), al_wrap((63n - lslK))], tail(r1)), cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, qslotM, extM, kt, cmpSig, mvclrP, edgeM, acc);
      } else if ((al_eq(op, sym("sbfm")) &&
        (imms === 63n) &&
        (d < 31n) &&
        (rn < 31n) &&
        pairp(r1) &&
        al_eq(head(head(r1)), sym("sbfm")) &&
        al_equal(nth(1n, head(r1)), d) &&
        al_equal(nth(2n, head(r1)), d) &&
        al_equal(nth(3n, head(r1)), 0n) &&
        (al_wrap((immr + nth(4n, head(r1)))) <= 63n))) {
        return xaBeA64PeepRunR6(cons([sym("sbfm"), d, rn, immr, al_wrap((immr + nth(4n, head(r1))))], tail(r1)), cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, qslotM, extM, kt, cmpSig, mvclrP, edgeM, acc);
      } else if (((al_eq(op, sym("ubfm")) || al_eq(op, sym("sbfm"))) &&
        (imms === 63n) &&
        (d < 31n) &&
        (rn < 31n) &&
        pairp(r1) &&
        al_eq(head(head(r1)), sym("and-bm")) &&
        al_equal(nth(1n, head(r1)), d) &&
        al_equal(nth(2n, head(r1)), d) &&
        al_equal(nth(3n, head(r1)), 0n) &&
        (al_wrap((immr + nth(4n, head(r1)))) <= 63n))) {
        return xaBeA64PeepRunR6(cons([sym("ubfm"), d, rn, immr, al_wrap((immr + nth(4n, head(r1))))], tail(r1)), cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, qslotM, extM, kt, cmpSig, mvclrP, edgeM, acc);
      } else if ((!(shAlu === null))) {
        return xaBeA64PeepRunR6(cons(shAlu, tail(r1)), cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, qslotM, extM, kt, cmpSig, mvclrP, edgeM, acc);
      } else {
        const cm1 = (((d < 31n) && (!(copyM === null))) ? xaBeA64PeepAlDelCopy(d, copyM, null) : copyM);
        const am1 = (((d < 31n) && (!(andM === null))) ? xaBeA64PeepAlDelAnd(d, andM, null) : andM);
        const sm1 = (((d < 31n) && (!(slotM === null))) ? xaBeA64PeepAlDelSlotReg(d, slotM, null) : slotM);
        const em0 = (((d < 31n) && (!(extM === null))) ? xaBeA64PeepAlDelExt(d, extM, null) : extM);
        const em1 = (
          ((d < 31n) && (imms >= immr))
            ? cons(
              cons(d, cons((al_eq(op, sym("sbfm")) ? sym("sext") : sym("zext")), al_wrap((imms - immr)))),
              em0
            )
            : em0
        );
        const kt1 = (
          (al_truthy(isLsl) && (lslK >= 3n))
            ? xaBeA64PeepKtSet(d, null, 0n, kt)
            : xaBeA64PeepKtKill(d, kt)
        );
        const cs1 = xaBeA64PeepCsigKill(d, cmpSig);
        return xaBeA64PeepRunR6(r1, cfg, safeSlotMin, fpdEnv, fpd1, cm1, am1, sm1, qslotM, em1, kt1, cs1, mvclrP, edgeM, cons(ins, acc));
      }
    }
    default:
    {
      return xaBeA64PeepRunR6G5(cfg, safeSlotMin, fpdEnv, copyM, andM, extM, kt, cmpSig, mvclrP, edgeM, acc, ins, r1, op, slotM, qslotM, fpd1);
    }
  }
}

/**
 * Dispatch group 5 of `xa-be-a64-peep-run-r6` covering the `and-bm and-bm0` through `cmp-sp cmp-r-asr63 ccmp-i fcmp-d fcmp-s` arms, split out to
 * respect the function size cap; unmatched keys fall through to `xa-be-a64-peep-run-r6-g6`.
 */
// local
function xaBeA64PeepRunR6G5(cfg: unknown, safeSlotMin: unknown, fpdEnv: unknown, copyM: unknown, andM: unknown, extM: unknown, kt: unknown, cmpSig: unknown, mvclrP: unknown, edgeM: unknown, acc: unknown, ins: unknown, r1: unknown, op: unknown, slotM: unknown, qslotM: unknown, fpd1: unknown): unknown {
  switch (op) {
    case sym("and-bm"):
    case sym("and-bm0"):
    {
      const d = nth(1n, ins);
      const rn = nth(2n, ins);
      const immr = nth(3n, ins);
      const imms = nth(4n, ins);
      const retgt = xaBeA64PeepTryRetarget(ins, r1);
      if ((!(retgt === null))) {
        return xaBeA64PeepRunR6(cons(retgt, tail(r1)), cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, qslotM, extM, kt, cmpSig, mvclrP, edgeM, acc);
      } else if ((al_eq(op, sym("and-bm")) &&
        (immr === 0n) &&
        (d < 31n) &&
        (rn < 31n) &&
        (!(extM === null)) &&
        al_truthy(xaBeA64PeepExtRedundantP(xaBeA64PeepAlGet(rn, extM), null, imms)))) {
        if ((d === rn)) {
          return xaBeA64PeepRunR6(r1, cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, qslotM, extM, kt, cmpSig, mvclrP, edgeM, acc);
        } else {
          return xaBeA64PeepRunR6(cons([sym("mov-rr"), d, rn], r1), cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, qslotM, extM, kt, cmpSig, mvclrP, edgeM, acc);
        }
      } else if ((al_eq(op, sym("and-bm")) &&
        (immr === 61n) &&
        (imms === 60n) &&
        (d < 31n) &&
        (rn < 31n) &&
        al_equal(xaBeA64PeepRegTag(rn, kt), 0n))) {
        if ((d === rn)) {
          return xaBeA64PeepRunR6(r1, cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, qslotM, extM, kt, cmpSig, mvclrP, edgeM, acc);
        } else {
          return xaBeA64PeepRunR6(cons([sym("mov-rr"), d, rn], r1), cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, qslotM, extM, kt, cmpSig, mvclrP, edgeM, acc);
        }
      } else if (((d < 31n) && (rn < 31n))) {
        const sig = [rn, op, immr, imms];
        const cur = ((andM === null) ? null : xaBeA64PeepAlGet(d, andM));
        if (al_equal(cur, sig)) {
          return xaBeA64PeepRunR6(r1, cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, qslotM, extM, kt, cmpSig, mvclrP, edgeM, acc);
        } else {
          const cm1 = ((copyM === null) ? null : xaBeA64PeepAlDelCopy(d, copyM, null));
          const am0 = ((andM === null) ? null : xaBeA64PeepAlDelAnd(d, andM, null));
          const am1 = ((d === rn) ? am0 : cons(cons(d, sig), am0));
          const sm1 = ((slotM === null) ? null : xaBeA64PeepAlDelSlotReg(d, slotM, null));
          const em0 = ((extM === null) ? null : xaBeA64PeepAlDelExt(d, extM, null));
          const em1 = (
            (al_eq(op, sym("and-bm")) && (immr === 0n))
              ? cons(cons(d, cons(sym("zext"), imms)), em0)
              : em0
          );
          const kt1 = xaBeA64PeepKtAndBm(op, d, rn, immr, imms, kt);
          const cs1 = xaBeA64PeepCsigKill(d, cmpSig);
          return xaBeA64PeepRunR6(r1, cfg, safeSlotMin, fpdEnv, fpd1, cm1, am1, sm1, qslotM, em1, kt1, cs1, mvclrP, edgeM, cons(ins, acc));
        }
      } else if ((d < 31n)) {
        const cm1 = ((copyM === null) ? null : xaBeA64PeepAlDelCopy(d, copyM, null));
        const am1 = ((andM === null) ? null : xaBeA64PeepAlDelAnd(d, andM, null));
        const sm1 = ((slotM === null) ? null : xaBeA64PeepAlDelSlotReg(d, slotM, null));
        const em0 = ((extM === null) ? null : xaBeA64PeepAlDelExt(d, extM, null));
        const em1 = (
          (al_eq(op, sym("and-bm")) && (immr === 0n))
            ? cons(cons(d, cons(sym("zext"), imms)), em0)
            : em0
        );
        const kt1 = xaBeA64PeepKtAndBm(op, d, rn, immr, imms, kt);
        const cs1 = xaBeA64PeepCsigKill(d, cmpSig);
        return xaBeA64PeepRunR6(r1, cfg, safeSlotMin, fpdEnv, fpd1, cm1, am1, sm1, qslotM, em1, kt1, cs1, mvclrP, edgeM, cons(ins, acc));
      } else {
        return xaBeA64PeepRunR6(r1, cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, qslotM, extM, kt, cmpSig, mvclrP, edgeM, cons(ins, acc));
      }
    }
    case sym("mul"):
    {
      const retgt = xaBeA64PeepTryRetarget(ins, r1);
      const ma = (((retgt === null) && pairp(r1)) ? xaBeA64PeepFoldMulAddEx(ins, head(r1), tail(r1)) : null);
      if ((!(retgt === null))) {
        return xaBeA64PeepRunR6(cons(retgt, tail(r1)), cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, qslotM, extM, kt, cmpSig, mvclrP, edgeM, acc);
      } else if ((!(ma === null))) {
        return xaBeA64PeepRunR6(cons(ma, tail(r1)), cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, qslotM, extM, kt, cmpSig, mvclrP, edgeM, acc);
      } else {
        const d = nth(1n, ins);
        const cm1 = (((d < 31n) && (!(copyM === null))) ? xaBeA64PeepAlDelCopy(d, copyM, null) : copyM);
        const am1 = (((d < 31n) && (!(andM === null))) ? xaBeA64PeepAlDelAnd(d, andM, null) : andM);
        const sm1 = (((d < 31n) && (!(slotM === null))) ? xaBeA64PeepAlDelSlotReg(d, slotM, null) : slotM);
        const em1 = (((d < 31n) && (!(extM === null))) ? xaBeA64PeepAlDelExt(d, extM, null) : extM);
        const kt1 = xaBeA64PeepKtForOp(op, ins, d, kt, al_vec_ref(cfg, 7n));
        const cs1 = xaBeA64PeepCsigKill(d, cmpSig);
        return xaBeA64PeepRunR6(r1, cfg, safeSlotMin, fpdEnv, fpd1, cm1, am1, sm1, qslotM, em1, kt1, cs1, mvclrP, edgeM, cons(ins, acc));
      }
    }
    case sym("ldur-x"):
    {
      const retgt = xaBeA64PeepTryRetarget(ins, r1);
      if ((!(retgt === null))) {
        return xaBeA64PeepRunR6(cons(retgt, tail(r1)), cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, qslotM, extM, kt, cmpSig, mvclrP, edgeM, acc);
      } else {
        const rt = nth(1n, ins);
        const rn = nth(2n, ins);
        const off = nth(3n, ins);
        if ((al_equal(rn, 29n) && (rt < 31n) && (off < 0n) && (off >= safeSlotMin))) {
          const cached = ((slotM === null) ? null : xaBeA64PeepAlGet(off, slotM));
          if (((!(cached === null)) && (cached === rt))) {
            return xaBeA64PeepRunR6(r1, cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, qslotM, extM, kt, cmpSig, mvclrP, edgeM, acc);
          } else if ((!(cached === null))) {
            return xaBeA64PeepRunR6(cons([sym("mov-rr"), rt, cached], r1), cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, qslotM, extM, kt, cmpSig, mvclrP, edgeM, acc);
          } else {
            const cm1 = ((copyM === null) ? null : xaBeA64PeepAlDelCopy(rt, copyM, null));
            const am1 = ((andM === null) ? null : xaBeA64PeepAlDelAnd(rt, andM, null));
            const sm0 = (
              (slotM === null)
                ? null
                : xaBeA64PeepAlDelSlotReg(rt, xaBeA64PeepAlDelSlotOff(off, slotM, null), null)
            );
            const sm1 = ((rt === 29n) ? sm0 : cons(cons(off, rt), sm0));
            const em1 = ((extM === null) ? null : xaBeA64PeepAlDelExt(rt, extM, null));
            const kt1 = xaBeA64PeepKtKill(rt, kt);
            const cs1 = xaBeA64PeepCsigKill(rt, cmpSig);
            return xaBeA64PeepRunR6(r1, cfg, safeSlotMin, fpdEnv, fpd1, cm1, am1, sm1, qslotM, em1, kt1, cs1, mvclrP, edgeM, cons(ins, acc));
          }
        } else {
          const cm1 = (((rt < 31n) && (!(copyM === null))) ? xaBeA64PeepAlDelCopy(rt, copyM, null) : copyM);
          const am1 = (((rt < 31n) && (!(andM === null))) ? xaBeA64PeepAlDelAnd(rt, andM, null) : andM);
          const sm1 = (((rt < 31n) && (!(slotM === null))) ? xaBeA64PeepAlDelSlotReg(rt, slotM, null) : slotM);
          const em1 = (((rt < 31n) && (!(extM === null))) ? xaBeA64PeepAlDelExt(rt, extM, null) : extM);
          const kt1 = xaBeA64PeepKtKill(rt, kt);
          const cs1 = xaBeA64PeepCsigKill(rt, cmpSig);
          return xaBeA64PeepRunR6(r1, cfg, safeSlotMin, fpdEnv, fpd1, cm1, am1, sm1, qslotM, em1, kt1, cs1, mvclrP, edgeM, cons(ins, acc));
        }
      }
    }
    case sym("stur-x"):
    {
      const rt = nth(1n, ins);
      const rn = nth(2n, ins);
      const off = nth(3n, ins);
      if ((!(al_equal(rn, 29n)))) {
        return xaBeA64PeepRunR6(r1, cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, qslotM, extM, kt, cmpSig, null, edgeM, cons(ins, acc));
      } else if (((off < 0n) && (off >= safeSlotMin))) {
        const cached = ((slotM === null) ? null : xaBeA64PeepAlGet(off, slotM));
        if (((rt < 31n) && (!(cached === null)) && (cached === rt))) {
          return xaBeA64PeepRunR6(r1, cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, qslotM, extM, kt, cmpSig, mvclrP, edgeM, acc);
        } else {
          const sm0 = ((slotM === null) ? null : xaBeA64PeepAlDelSlotOverlap(off, 8n, slotM, null));
          const sm1 = (((rt < 31n) && (!(rt === 29n))) ? cons(cons(off, rt), sm0) : sm0);
          return xaBeA64PeepRunR6(r1, cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, sm1, null, extM, kt, cmpSig, mvclrP, edgeM, cons(ins, acc));
        }
      } else {
        return xaBeA64PeepRunR6(r1, cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, null, null, extM, kt, cmpSig, mvclrP, edgeM, cons(ins, acc));
      }
    }
    case sym("ldur-q"):
    {
      const rt = nth(1n, ins);
      const rn = nth(2n, ins);
      const off = nth(3n, ins);
      if ((al_equal(rn, 29n) && (off < 0n) && (off >= safeSlotMin))) {
        const cached = ((qslotM === null) ? null : xaBeA64PeepAlGet(off, qslotM));
        if (((!(cached === null)) && (cached === rt))) {
          return xaBeA64PeepRunR6(r1, cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, qslotM, extM, kt, cmpSig, mvclrP, edgeM, acc);
        } else if ((!(cached === null))) {
          const qsm1 = xaBeA64PeepAlDelSlotReg(rt, qslotM, null);
          return xaBeA64PeepRunR6(r1, cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, qsm1, extM, kt, cmpSig, mvclrP, edgeM, cons([sym("v-mov"), rt, cached], acc));
        } else {
          const qsm0 = (
            (qslotM === null)
              ? null
              : xaBeA64PeepAlDelSlotReg(rt, xaBeA64PeepAlDelSlotOff(off, qslotM, null), null)
          );
          const qsm1 = cons(cons(off, rt), qsm0);
          return xaBeA64PeepRunR6(r1, cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, qsm1, extM, kt, cmpSig, mvclrP, edgeM, cons(ins, acc));
        }
      } else {
        const qsm1 = ((qslotM === null) ? null : xaBeA64PeepAlDelSlotReg(rt, qslotM, null));
        return xaBeA64PeepRunR6(r1, cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, qsm1, extM, kt, cmpSig, mvclrP, edgeM, cons(ins, acc));
      }
    }
    case sym("stur-q"):
    {
      const rt = nth(1n, ins);
      const rn = nth(2n, ins);
      const off = nth(3n, ins);
      if ((!(al_equal(rn, 29n)))) {
        return xaBeA64PeepRunR6(r1, cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, qslotM, extM, kt, cmpSig, null, edgeM, cons(ins, acc));
      } else if (((off < 0n) && (off >= safeSlotMin))) {
        const cached = ((qslotM === null) ? null : xaBeA64PeepAlGet(off, qslotM));
        if (((!(cached === null)) && (cached === rt))) {
          return xaBeA64PeepRunR6(r1, cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, qslotM, extM, kt, cmpSig, mvclrP, edgeM, acc);
        } else {
          const qsm0 = ((qslotM === null) ? null : xaBeA64PeepAlDelSlotOverlap(off, 16n, qslotM, null));
          const qsm1 = cons(cons(off, rt), qsm0);
          return xaBeA64PeepRunR6(r1, cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, null, qsm1, extM, kt, cmpSig, mvclrP, edgeM, cons(ins, acc));
        }
      } else {
        return xaBeA64PeepRunR6(r1, cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, null, null, extM, kt, cmpSig, mvclrP, edgeM, cons(ins, acc));
      }
    }
    case sym("cmp-sp"):
    case sym("cmp-r-asr63"):
    case sym("ccmp-i"):
    case sym("fcmp-d"):
    case sym("fcmp-s"):
    {
      return xaBeA64PeepRunR6(r1, cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, qslotM, extM, kt, null, mvclrP, edgeM, cons(ins, acc));
    }
    default:
    {
      return xaBeA64PeepRunR6G6(cfg, safeSlotMin, fpdEnv, copyM, andM, extM, kt, cmpSig, mvclrP, edgeM, acc, ins, r1, op, slotM, qslotM, fpd1);
    }
  }
}

/** True when `(bl "rt_alloc_clo")` follows within `k` straight-line setup instructions (before any label, branch, or other call). */
// local
function xaBeA64PeepNearAllocCloP(xs: unknown, k: unknown): unknown {
  if (((xs === null) || (k <= 0n))) {
    return null;
  } else if (al_equal(head(xs), [sym("bl"), "rt_alloc_clo"])) {
    return true;
  } else if (al_truthy(member(
    head(head(xs)),
    [
      sym("lbl"),
      sym("b"),
      sym("bcond"),
      sym("cbz"),
      sym("cbnz"),
      sym("tbz"),
      sym("tbnz"),
      sym("bl"),
      sym("blr"),
      sym("br"),
      sym("ret"),
      sym("brk")
    ]
  ))) {
    return null;
  } else {
    return xaBeA64PeepNearAllocCloP(tail(xs), al_wrap((k - 1n)));
  }
}

/**
 * Dispatch group 6 of `xa-be-a64-peep-run-r6` covering the `bcond-far cbz-far cbnz-far tbz-far tb...` through `add-r add-r-lsl` arms, split out to
 * respect the function size cap; unmatched keys fall through to `xa-be-a64-peep-run-r6-g7`.
 */
// local
function xaBeA64PeepRunR6G6(cfg: unknown, safeSlotMin: unknown, fpdEnv: unknown, copyM: unknown, andM: unknown, extM: unknown, kt: unknown, cmpSig: unknown, mvclrP: unknown, edgeM: unknown, acc: unknown, ins: unknown, r1: unknown, op: unknown, slotM: unknown, qslotM: unknown, fpd1: unknown): unknown {
  switch (op) {
    case sym("bcond-far"):
    case sym("cbz-far"):
    case sym("cbnz-far"):
    case sym("tbz-far"):
    case sym("tbnz-far"):
    {
      return xaBeA64PeepRunR6(r1, cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, qslotM, extM, kt, cmpSig, mvclrP, edgeM, cons(ins, acc));
    }
    case sym("ldr-d"):
    case sym("ldur-d"):
    case sym("ldr-s"):
    case sym("ldur-s"):
    case sym("ldr-q"):
    case sym("ldr-rd"):
    case sym("ldr-rs"):
    case sym("ldr-rq"):
    case sym("fadd-d"):
    case sym("fsub-d"):
    case sym("fmul-d"):
    case sym("fdiv-d"):
    case sym("fsqrt-d"):
    case sym("frintm-d"):
    case sym("frintp-d"):
    case sym("frintz-d"):
    case sym("fmadd-d"):
    case sym("fmsub-d"):
    case sym("fcsel-d"):
    case sym("fmov-dd"):
    case sym("fmov-dx"):
    case sym("scvtf-dx"):
    case sym("fadd-s"):
    case sym("fsub-s"):
    case sym("fmul-s"):
    case sym("fdiv-s"):
    case sym("fsqrt-s"):
    case sym("fmadd-s"):
    case sym("fmsub-s"):
    case sym("fcvt-ds"):
    case sym("fcvt-sd"):
    case sym("fmov-ss"):
    case sym("fmov-sx"):
    case sym("fcvt-sh"):
    case sym("fcvt-hs"):
    case sym("v-fcvtl-h"):
    case sym("v-fcvtl2-h"):
    case sym("v-fcvtn-h"):
    case sym("v-fcvtn2-h"):
    case sym("cnt-8b"):
    case sym("addv-8b"):
    case sym("v-mov"):
    case sym("v-fcvtl"):
    case sym("v-fcvtl2"):
    case sym("v-sxtl"):
    case sym("v-addp-d"):
    case sym("v-faddp-d"):
    case sym("v-dup-s"):
    case sym("v-dup-d"):
    case sym("v-movi0"):
    case sym("fmov-di"):
    case sym("v-rev32"):
    case sym("v-sha1c"):
    case sym("v-sha1p"):
    case sym("v-sha1m"):
    case sym("v-sha1su0"):
    case sym("v-sha1h"):
    case sym("v-sha1su1"):
    case sym("v-sha256h"):
    case sym("v-sha256h2"):
    case sym("v-sha256su0"):
    case sym("v-sha256su1"):
    case sym("v-smull-h8"):
    case sym("v-smull2-h8"):
    case sym("v-smull-s4"):
    case sym("v-smull2-s4"):
    case sym("v-addp-s4"):
    case sym("v-saddlp-s4"):
    case sym("v-sdot-s4"):
    {
      const qsm1 = ((qslotM === null) ? null : xaBeA64PeepAlDelSlotReg(nth(1n, ins), qslotM, null));
      return xaBeA64PeepRunR6(r1, cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, qsm1, extM, kt, cmpSig, mvclrP, edgeM, cons(ins, acc));
    }
    case sym("v-add"):
    case sym("v-sub"):
    case sym("v-mul"):
    case sym("v-mla"):
    case sym("v-smin"):
    case sym("v-smax"):
    case sym("v-cmeq"):
    case sym("v-cmgt"):
    case sym("v-fadd"):
    case sym("v-fsub"):
    case sym("v-fmul"):
    case sym("v-fdiv"):
    case sym("v-fsqrt"):
    case sym("v-fmla"):
    case sym("v-fmls"):
    case sym("v-fcmeq"):
    case sym("v-fcmgt"):
    case sym("v-orr"):
    case sym("v-and"):
    case sym("v-eor"):
    case sym("v-bsl"):
    case sym("v-ushr"):
    case sym("v-usra"):
    case sym("v-addv"):
    case sym("v-sminv"):
    case sym("v-smaxv"):
    case sym("v-dup-gpr"):
    case sym("v-dup-elt"):
    {
      const vd = ((al_eq(op, sym("v-eor")) && numberp(nth(1n, ins))) ? nth(1n, ins) : nth(2n, ins));
      const qsm1 = ((qslotM === null) ? null : xaBeA64PeepAlDelSlotReg(vd, qslotM, null));
      return xaBeA64PeepRunR6(r1, cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, qsm1, extM, kt, cmpSig, mvclrP, edgeM, cons(ins, acc));
    }
    case sym("ldp-d-off"):
    case sym("ldp-q-off"):
    {
      const qsm0 = ((qslotM === null) ? null : xaBeA64PeepAlDelSlotReg(nth(1n, ins), qslotM, null));
      const qsm1 = ((qsm0 === null) ? null : xaBeA64PeepAlDelSlotReg(nth(2n, ins), qsm0, null));
      return xaBeA64PeepRunR6(r1, cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, qsm1, extM, kt, cmpSig, mvclrP, edgeM, cons(ins, acc));
    }
    case sym("ldp-off"):
    {
      const r0 = nth(1n, ins);
      const r2 = nth(2n, ins);
      const cm0 = (((r0 < 31n) && (!(copyM === null))) ? xaBeA64PeepAlDelCopy(r0, copyM, null) : copyM);
      const cm1 = (((r2 < 31n) && (!(cm0 === null))) ? xaBeA64PeepAlDelCopy(r2, cm0, null) : cm0);
      const am0 = (((r0 < 31n) && (!(andM === null))) ? xaBeA64PeepAlDelAnd(r0, andM, null) : andM);
      const am1 = (((r2 < 31n) && (!(am0 === null))) ? xaBeA64PeepAlDelAnd(r2, am0, null) : am0);
      const sm0 = (((r0 < 31n) && (!(slotM === null))) ? xaBeA64PeepAlDelSlotReg(r0, slotM, null) : slotM);
      const sm1 = (((r2 < 31n) && (!(sm0 === null))) ? xaBeA64PeepAlDelSlotReg(r2, sm0, null) : sm0);
      const em0 = (((r0 < 31n) && (!(extM === null))) ? xaBeA64PeepAlDelExt(r0, extM, null) : extM);
      const em1 = (((r2 < 31n) && (!(em0 === null))) ? xaBeA64PeepAlDelExt(r2, em0, null) : em0);
      const kt1 = xaBeA64PeepKtKill(r2, xaBeA64PeepKtKill(r0, kt));
      const cs1 = xaBeA64PeepCsigKill(r2, xaBeA64PeepCsigKill(r0, cmpSig));
      return xaBeA64PeepRunR6(r1, cfg, safeSlotMin, fpdEnv, fpd1, cm1, am1, sm1, qslotM, em1, kt1, cs1, mvclrP, edgeM, cons(ins, acc));
    }
    case sym("adr-str-x"):
    {
      const d = nth(2n, ins);
      const cm1 = (((d < 31n) && (!(copyM === null))) ? xaBeA64PeepAlDelCopy(d, copyM, null) : copyM);
      const sm1 = (((d < 31n) && (!(slotM === null))) ? xaBeA64PeepAlDelSlotReg(d, slotM, null) : slotM);
      const em1 = (((d < 31n) && (!(extM === null))) ? xaBeA64PeepAlDelExt(d, extM, null) : extM);
      const kt1 = xaBeA64PeepKtKill(d, kt);
      const cs1 = xaBeA64PeepCsigKill(d, cmpSig);
      return xaBeA64PeepRunR6(r1, cfg, safeSlotMin, fpdEnv, fpd1, cm1, null, sm1, qslotM, em1, kt1, cs1, null, edgeM, cons(ins, acc));
    }
    case sym("str-x"):
    {
      const rt = nth(1n, ins);
      const rn = nth(2n, ins);
      const off = nth(3n, ins);
      if ((al_equal(rt, 31n) && al_equal(rn, 28n) && al_equal(off, 224n))) {
        if (al_truthy(mvclrP)) {
          return xaBeA64PeepRunR6(r1, cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, qslotM, extM, kt, cmpSig, true, edgeM, acc);
        } else {
          return xaBeA64PeepRunR6(r1, cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, qslotM, extM, kt, cmpSig, true, edgeM, cons(ins, acc));
        }
      } else if (al_equal(rn, 29n)) {
        return xaBeA64PeepRunR6(r1, cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, null, null, extM, kt, cmpSig, mvclrP, edgeM, cons(ins, acc));
      } else {
        return xaBeA64PeepRunR6(r1, cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, qslotM, extM, kt, cmpSig, null, edgeM, cons(ins, acc));
      }
    }
    case sym("str-w"):
    case sym("stur-w"):
    case sym("str-h"):
    case sym("stur-h"):
    case sym("str-b"):
    case sym("stur-b"):
    case sym("str-d"):
    case sym("stur-d"):
    case sym("str-s"):
    case sym("stur-s"):
    case sym("str-q"):
    {
      if ((!(al_equal(nth(2n, ins), 29n)))) {
        return xaBeA64PeepRunR6(r1, cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, qslotM, extM, kt, cmpSig, null, edgeM, cons(ins, acc));
      } else {
        return xaBeA64PeepRunR6(r1, cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, null, null, extM, kt, cmpSig, mvclrP, edgeM, cons(ins, acc));
      }
    }
    case sym("str-rx"):
    case sym("str-rw"):
    case sym("str-rh"):
    case sym("str-rb"):
    case sym("str-rd"):
    case sym("str-rs"):
    case sym("str-rq"):
    {
      if ((al_equal(nth(2n, ins), 29n) || al_equal(nth(3n, ins), 29n))) {
        return xaBeA64PeepRunR6(r1, cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, null, null, extM, kt, cmpSig, null, edgeM, cons(ins, acc));
      } else {
        return xaBeA64PeepRunR6(r1, cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, qslotM, extM, kt, cmpSig, null, edgeM, cons(ins, acc));
      }
    }
    case sym("stp-off"):
    case sym("stp-d-off"):
    case sym("stp-q-off"):
    {
      if ((!(al_equal(nth(3n, ins), 29n)))) {
        return xaBeA64PeepRunR6(r1, cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, qslotM, extM, kt, cmpSig, null, edgeM, cons(ins, acc));
      } else {
        return xaBeA64PeepRunR6(r1, cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, null, null, extM, kt, cmpSig, mvclrP, edgeM, cons(ins, acc));
      }
    }
    case sym("movz"):
    case sym("movn"):
    {
      const swr = (
        al_eq(op, sym("movn"))
          ? xaBeA64PeepFoldSwidthRange(ins, r1, al_vec_ref(cfg, 1n), al_vec_ref(cfg, 5n), copyM)
          : null
      );
      const retgt = ((swr === null) ? xaBeA64PeepTryRetarget(ins, r1) : null);
      if ((!(swr === null))) {
        return xaBeA64PeepRunR6(swr, cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, qslotM, extM, kt, cmpSig, mvclrP, edgeM, acc);
      } else if ((!(retgt === null))) {
        return xaBeA64PeepRunR6(cons(retgt, tail(r1)), cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, qslotM, extM, kt, cmpSig, mvclrP, edgeM, acc);
      } else {
        const d = nth(1n, ins);
        const imm = nth(2n, ins);
        const hw = nth(3n, ins);
        const cval = ((hw === 0n) ? (al_eq(op, sym("movz")) ? imm : al_wrap((-1n - imm))) : null);
        const hasMovk = (pairp(r1) && (al_eq(head(head(r1)), sym("movk")) && al_equal(nth(1n, head(r1)), d)));
        const curC = (
          ((!al_truthy(hasMovk)) && (!(cval === null)) && (d < 31n) && (!(head(kt) === null)))
            ? xaBeA64PeepAlGet(d, head(kt))
            : null
        );
        const sig = (((d < 31n) && (!(d === 29n))) ? [-1n, op, imm, hw] : null);
        const cur = (((sig === null) || (andM === null)) ? null : xaBeA64PeepAlGet(d, andM));
        if (((!(al_eq(op, sym("movz")) &&
            (d === 0n) &&
            pairp(r1) &&
            al_equal(head(r1), [sym("bl"), "rt_alloc"]))) &&
          (!(al_eq(op, sym("movz")) &&
            ((d === 1n) || (d === 2n)) &&
            al_truthy(xaBeA64PeepNearAllocCloP(r1, 4n)))) &&
          (((!(sig === null)) && al_equal(cur, sig)) ||
            ((!al_truthy(hasMovk)) && (!(cval === null)) && numberp(curC) && (curC === cval))))) {
          return xaBeA64PeepRunR6(r1, cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, qslotM, extM, kt, cmpSig, mvclrP, edgeM, acc);
        } else {
          const cm1 = (((d < 31n) && (!(copyM === null))) ? xaBeA64PeepAlDelCopy(d, copyM, null) : copyM);
          const am0 = (((d < 31n) && (!(andM === null))) ? xaBeA64PeepAlDelAnd(d, andM, null) : andM);
          const am1 = ((sig === null) ? am0 : cons(cons(d, sig), am0));
          const sm1 = (((d < 31n) && (!(slotM === null))) ? xaBeA64PeepAlDelSlotReg(d, slotM, null) : slotM);
          const em0 = (((d < 31n) && (!(extM === null))) ? xaBeA64PeepAlDelExt(d, extM, null) : extM);
          const mext = (
            (d < 31n)
              ? (al_eq(op, sym("movz")) ? xaBeA64PeepMovzExt(imm, hw) : xaBeA64PeepMovnExt(imm, hw))
              : null
          );
          const em1 = ((mext === null) ? em0 : cons(cons(d, mext), em0));
          const kt1 = (
            ((!al_truthy(hasMovk)) && (!(cval === null)))
              ? xaBeA64PeepKtSet(d, cval, (cval & 7n), kt)
              : xaBeA64PeepKtKill(d, kt)
          );
          const cs1 = xaBeA64PeepCsigKill(d, cmpSig);
          return xaBeA64PeepRunR6(r1, cfg, safeSlotMin, fpdEnv, fpd1, cm1, am1, sm1, qslotM, em1, kt1, cs1, mvclrP, edgeM, cons(ins, acc));
        }
      }
    }
    case sym("add-r"):
    case sym("add-r-lsl"):
    {
      const rx = (pairp(r1) ? xaBeA64PeepFoldAddrRx(ins, head(r1), tail(r1)) : null);
      if ((!(rx === null))) {
        return xaBeA64PeepRunR6(cons(rx, tail(r1)), cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, qslotM, extM, kt, cmpSig, mvclrP, edgeM, acc);
      } else {
        const retgt = xaBeA64PeepTryRetarget(ins, r1);
        if ((!(retgt === null))) {
          return xaBeA64PeepRunR6(cons(retgt, tail(r1)), cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, qslotM, extM, kt, cmpSig, mvclrP, edgeM, acc);
        } else {
          const d = nth(1n, ins);
          const cm1 = (((d < 31n) && (!(copyM === null))) ? xaBeA64PeepAlDelCopy(d, copyM, null) : copyM);
          const am1 = (((d < 31n) && (!(andM === null))) ? xaBeA64PeepAlDelAnd(d, andM, null) : andM);
          const fpRef = (al_equal(nth(2n, ins), 29n) || al_equal(nth(3n, ins), 29n));
          const sm1 = (al_truthy(fpRef) ? null : (((d < 31n) && (!(slotM === null))) ? xaBeA64PeepAlDelSlotReg(d, slotM, null) : slotM));
          const qsm1 = (al_truthy(fpRef) ? null : qslotM);
          const em1 = (((d < 31n) && (!(extM === null))) ? xaBeA64PeepAlDelExt(d, extM, null) : extM);
          const kt1 = xaBeA64PeepKtForOp(op, ins, d, kt, al_vec_ref(cfg, 7n));
          const cs1 = xaBeA64PeepCsigKill(d, cmpSig);
          return xaBeA64PeepRunR6(r1, cfg, safeSlotMin, fpdEnv, fpd1, cm1, am1, sm1, qsm1, em1, kt1, cs1, mvclrP, edgeM, cons(ins, acc));
        }
      }
    }
    default:
    {
      return xaBeA64PeepRunR6G7(cfg, safeSlotMin, fpdEnv, copyM, andM, extM, kt, cmpSig, mvclrP, edgeM, acc, ins, r1, op, slotM, qslotM, fpd1);
    }
  }
}

/**
 * Dispatch group 7 of `xa-be-a64-peep-run-r6` covering the `movk add-i12 sub-i12 adds-i subs-i ad...` through `bl` arms, split out to
 * respect the function size cap; it also holds the original fallback.
 * Find a GPR in `and-m` currently holding exact CSE signature `sig`, or -1.
 */
// local
function xaBeA64PeepAlFindSig(sig: unknown, al: unknown): unknown {
  if ((al === null)) {
    return -1n;
  } else if (al_equal(tail(head(al)), sig)) {
    return head(head(al));
  } else {
    return xaBeA64PeepAlFindSig(sig, tail(al));
  }
}

/** Dispatch group 7 of `xa-be-a64-peep-run-r6` covering `adr-ldr-x` CSE and the single-GPR-def catch-all arm. */
// local
function xaBeA64PeepRunR6G7(cfg: unknown, safeSlotMin: unknown, fpdEnv: unknown, copyM: unknown, andM: unknown, extM: unknown, kt: unknown, cmpSig: unknown, mvclrP: unknown, edgeM: unknown, acc: unknown, ins: unknown, r1: unknown, op: unknown, slotM: unknown, qslotM: unknown, fpd1: unknown): unknown {
  switch (op) {
    case sym("adr-ldr-x"):
    {
      const d = nth(1n, ins);
      const lbl = nth(2n, ins);
      const roP = (
        al_truthy(al_vec_ref(cfg, 7n))
          ? ((d < 31n) ? ((!(d === 29n)) ? xaBeA64PeepConstDataLblP(lbl) : null) : null)
          : null
      );
      const sig = (al_truthy(roP) ? [-1n, sym("adr-ldr-x"), lbl] : null);
      const prevR = ((al_truthy(roP) && (!(andM === null))) ? xaBeA64PeepAlFindSig(sig, andM) : -1n);
      const retgt = ((prevR >= 0n) ? null : xaBeA64PeepTryRetarget(ins, r1));
      if (((prevR >= 0n) && (prevR === d))) {
        return xaBeA64PeepRunR6(r1, cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, qslotM, extM, kt, cmpSig, mvclrP, edgeM, acc);
      } else if ((prevR >= 0n)) {
        return xaBeA64PeepRunR6(cons([sym("mov-rr"), d, prevR], r1), cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, qslotM, extM, kt, cmpSig, mvclrP, edgeM, acc);
      } else if ((!(retgt === null))) {
        return xaBeA64PeepRunR6(cons(retgt, tail(r1)), cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, qslotM, extM, kt, cmpSig, mvclrP, edgeM, acc);
      } else {
        const cm1 = (((d < 31n) && (!(copyM === null))) ? xaBeA64PeepAlDelCopy(d, copyM, null) : copyM);
        const am0 = (((d < 31n) && (!(andM === null))) ? xaBeA64PeepAlDelAnd(d, andM, null) : andM);
        const am1 = (al_truthy(roP) ? cons(cons(d, sig), am0) : am0);
        const sm1 = (((d < 31n) && (!(slotM === null))) ? xaBeA64PeepAlDelSlotReg(d, slotM, null) : slotM);
        const em1 = (((d < 31n) && (!(extM === null))) ? xaBeA64PeepAlDelExt(d, extM, null) : extM);
        const kt1 = xaBeA64PeepKtForOp(op, ins, d, kt, al_vec_ref(cfg, 7n));
        const cs1 = xaBeA64PeepCsigKill(d, cmpSig);
        return xaBeA64PeepRunR6(r1, cfg, safeSlotMin, fpdEnv, fpd1, cm1, am1, sm1, qslotM, em1, kt1, cs1, mvclrP, edgeM, cons(ins, acc));
      }
    }
    case sym("movk"):
    case sym("add-i12"):
    case sym("sub-i12"):
    case sym("adds-i"):
    case sym("subs-i"):
    case sym("adds-i12"):
    case sym("subs-i12"):
    case sym("sub-r"):
    case sym("adds-r"):
    case sym("subs-r"):
    case sym("add-r-lsr"):
    case sym("add-r-asr"):
    case sym("sub-r-lsl"):
    case sym("sub-r-lsr"):
    case sym("sub-r-asr"):
    case sym("and-r"):
    case sym("bic-r"):
    case sym("orr-r"):
    case sym("eor-r"):
    case sym("orn-r"):
    case sym("and-r-lsl"):
    case sym("and-r-lsr"):
    case sym("and-r-asr"):
    case sym("orr-r-lsl"):
    case sym("orr-r-lsr"):
    case sym("orr-r-asr"):
    case sym("eor-r-lsl"):
    case sym("eor-r-lsr"):
    case sym("eor-r-asr"):
    case sym("smulh"):
    case sym("umulh"):
    case sym("sdiv"):
    case sym("udiv"):
    case sym("udiv32"):
    case sym("madd"):
    case sym("msub"):
    case sym("orr-bm"):
    case sym("orr-bm0"):
    case sym("eor-bm"):
    case sym("eor-bm0"):
    case sym("lslv"):
    case sym("lsrv"):
    case sym("asrv"):
    case sym("rorv"):
    case sym("rorv32"):
    case sym("ror-i32"):
    case sym("ror-i64"):
    case sym("rbit"):
    case sym("clz"):
    case sym("rev"):
    case sym("rev32"):
    case sym("neg-r"):
    case sym("mvn-r"):
    case sym("cset"):
    case sym("csel"):
    case sym("csinc"):
    case sym("csinv"):
    case sym("csneg"):
    case sym("adr-lbl"):
    case sym("adr-lbl-add"):
    case sym("fmov-xd"):
    case sym("fmov-xs"):
    case sym("fcvtzs-xd"):
    case sym("v-umov-b"):
    case sym("v-umov-h"):
    case sym("v-umov-s"):
    case sym("v-umov-d"):
    case sym("v-smov-b"):
    case sym("v-smov-h"):
    case sym("v-smov-s"):
    case sym("ldr-x"):
    case sym("ldr-w"):
    case sym("ldur-w"):
    case sym("ldrsw-x"):
    case sym("ldursw-x"):
    case sym("ldr-h"):
    case sym("ldur-h"):
    case sym("ldrsh-x"):
    case sym("ldursh-x"):
    case sym("ldr-b"):
    case sym("ldur-b"):
    case sym("ldrsb-x"):
    case sym("ldursb-x"):
    case sym("ldr-rx"):
    case sym("ldr-rw"):
    case sym("ldrsw-rx"):
    case sym("ldr-rh"):
    case sym("ldrsh-rx"):
    case sym("ldr-rb"):
    case sym("ldrsb-rx"):
    {
      const swr = (
        al_eq(op, sym("orr-bm"))
          ? xaBeA64PeepFoldSwidthRange(ins, r1, al_vec_ref(cfg, 1n), al_vec_ref(cfg, 5n), copyM)
          : null
      );
      const csb = (
        ((swr === null) && al_eq(op, sym("cset")) && pairp(r1))
          ? xaBeA64PeepFoldCsetBitop(ins, head(r1), tail(r1), extM)
          : null
      );
      const csSame = (
        al_bool((swr === null)) &&
        (
          al_bool((csb === null)) &&
          (
            al_eq(op, sym("csel")) &&
            (al_equal(nth(2n, ins), nth(3n, ins)) && al_bool((nth(1n, ins) < 29n)))
          )
        )
      );
      const idBin = (
        al_bool((swr === null)) &&
        (
          al_bool((csb === null)) &&
          (
            al_bool((!al_truthy(csSame))) &&
            (
              (
                al_eq(op, sym("orr-r")) ||
                (al_eq(op, sym("and-r")) || (al_eq(op, sym("eor-r")) || al_eq(op, sym("sub-r"))))
              ) &&
              (
                al_equal(nth(2n, ins), nth(3n, ins)) &&
                (al_bool((nth(1n, ins) < 29n)) && al_bool((nth(2n, ins) < 31n)))
              )
            )
          )
        )
      );
      const retgt = (
        ((!(swr === null)) ||
          (!(csb === null)) ||
          al_truthy(csSame) ||
          al_truthy(idBin) ||
          al_eq(op, sym("movk")))
          ? null
          : xaBeA64PeepTryRetarget(ins, r1)
      );
      if ((!(swr === null))) {
        return xaBeA64PeepRunR6(swr, cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, qslotM, extM, kt, cmpSig, mvclrP, edgeM, acc);
      } else if ((!(csb === null))) {
        return xaBeA64PeepRunR6(cons(csb, tail(r1)), cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, qslotM, extM, kt, cmpSig, mvclrP, edgeM, acc);
      } else if (al_truthy(csSame)) {
        const d = nth(1n, ins);
        const s = nth(2n, ins);
        return xaBeA64PeepRunR6(((s === 31n) ? cons([sym("movz"), d, 0n, 0n], r1) : ((d === s) ? r1 : cons([sym("mov-rr"), d, s], r1))), cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, qslotM, extM, kt, cmpSig, mvclrP, edgeM, acc);
      } else if (al_truthy(idBin)) {
        const d = nth(1n, ins);
        const s = nth(2n, ins);
        return xaBeA64PeepRunR6(((al_eq(op, sym("eor-r")) || al_eq(op, sym("sub-r"))) ? cons([sym("movz"), d, 0n, 0n], r1) : ((d === s) ? r1 : cons([sym("mov-rr"), d, s], r1))), cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, qslotM, extM, kt, cmpSig, mvclrP, edgeM, acc);
      } else if ((!(retgt === null))) {
        return xaBeA64PeepRunR6(cons(retgt, tail(r1)), cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, qslotM, extM, kt, cmpSig, mvclrP, edgeM, acc);
      } else {
        const d = nth(1n, ins);
        const cm1 = (((d < 31n) && (!(copyM === null))) ? xaBeA64PeepAlDelCopy(d, copyM, null) : copyM);
        const am0 = (((d < 31n) && (!(andM === null))) ? xaBeA64PeepAlDelAnd(d, andM, null) : andM);
        const am1 = (
          (al_eq(op, sym("orr-r")) &&
            (d < 31n) &&
            (!(d === 29n)) &&
            (nth(2n, ins) < 31n) &&
            (nth(3n, ins) < 31n) &&
            (!(nth(2n, ins) === d)) &&
            (!(nth(3n, ins) === d)))
            ? cons(cons(d, [nth(2n, ins), sym("orr-r"), nth(3n, ins)]), am0)
            : am0
        );
        const fpRef = al_or(
          (
            al_truthy((() => {
              switch (op) {
                case sym("add-i12"):
                case sym("sub-i12"):
                case sym("adds-i"):
                case sym("subs-i"):
                case sym("adds-i12"):
                case sym("subs-i12"):
                case sym("sub-r"):
                case sym("adds-r"):
                case sym("subs-r"):
                case sym("add-r-lsr"):
                case sym("add-r-asr"):
                case sym("sub-r-lsl"):
                case sym("sub-r-lsr"):
                case sym("sub-r-asr"):
                {
                  return true;
                }
                default:
                {
                  return null;
                }
              }
            })())
              ? al_equal(nth(2n, ins), 29n)
              : null
          ),
          () => (
            al_truthy((() => {
              switch (op) {
                case sym("adds-r"):
                case sym("subs-r"):
                case sym("add-r-lsr"):
                case sym("add-r-asr"):
                case sym("sub-r-lsl"):
                case sym("sub-r-lsr"):
                case sym("sub-r-asr"):
                {
                  return true;
                }
                default:
                {
                  return null;
                }
              }
            })())
              ? al_equal(nth(3n, ins), 29n)
              : null
          )
        );
        const sm1 = (al_truthy(fpRef) ? null : (((d < 31n) && (!(slotM === null))) ? xaBeA64PeepAlDelSlotReg(d, slotM, null) : slotM));
        const qsm1 = (al_truthy(fpRef) ? null : qslotM);
        const em0 = (((d < 31n) && (!(extM === null))) ? xaBeA64PeepAlDelExt(d, extM, null) : extM);
        const oext = ((d < 31n) ? xaBeA64PeepExtForOp(op, ins, extM) : null);
        const em1 = ((oext === null) ? em0 : cons(cons(d, oext), em0));
        const kt1 = xaBeA64PeepKtForOp(op, ins, d, kt, al_vec_ref(cfg, 7n));
        const cs1 = (al_truthy(xaBeA64PeepFlagSinkP(op)) ? null : xaBeA64PeepCsigKill(d, cmpSig));
        return xaBeA64PeepRunR6(r1, cfg, safeSlotMin, fpdEnv, fpd1, cm1, am1, sm1, qsm1, em1, kt1, cs1, mvclrP, edgeM, cons(ins, acc));
      }
    }
    case sym("bl"):
    {
      const tgt = head(tail(ins));
      const svM = al_vec_ref(cfg, 4n);
      const mv1 = al_or(
        xaBeA64PeepRtSvP(tgt),
        () => (al_bool((!(svM === null))) && (al_bool((!(al_eq(svM, true)))) && al_bool(svM.has(tgt))))
      );
      return xaBeA64PeepRunR6(r1, cfg, safeSlotMin, fpdEnv, fpd1, null, null, null, null, null, xaBeA64PeepKtBl(kt), null, mv1, edgeM, cons(ins, acc));
    }
    case sym("fadd-d"):
    case sym("fsub-d"):
    case sym("fmul-d"):
    case sym("fdiv-d"):
    case sym("fsqrt-d"):
    case sym("frintm-d"):
    case sym("frintp-d"):
    case sym("frintz-d"):
    case sym("fmadd-d"):
    case sym("fmsub-d"):
    case sym("fmov-dd"):
    case sym("fadd-s"):
    case sym("fsub-s"):
    case sym("fmul-s"):
    case sym("fdiv-s"):
    case sym("fsqrt-s"):
    case sym("fmadd-s"):
    case sym("fmsub-s"):
    case sym("fmov-ss"):
    case sym("fcvt-ds"):
    case sym("fcvt-sd"):
    {
      if ((al_eq(op, sym("fmov-dd")) && al_equal(nth(1n, ins), nth(2n, ins)))) {
        return xaBeA64PeepRunR6(r1, cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, null, extM, kt, cmpSig, mvclrP, edgeM, acc);
      } else {
        const fret = xaBeA64PeepTryFpRetarget(ins, r1);
        if ((!(fret === null))) {
          return xaBeA64PeepRunR6(cons(fret, tail(r1)), cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, null, extM, kt, cmpSig, mvclrP, edgeM, acc);
        } else {
          return xaBeA64PeepRunR6(r1, cfg, safeSlotMin, fpdEnv, fpd1, copyM, andM, slotM, null, extM, kt, cmpSig, mvclrP, edgeM, cons(ins, acc));
        }
      }
    }
    default:
    {
      return xaBeA64PeepRunR6(r1, cfg, safeSlotMin, fpdEnv, fpd1, null, null, null, null, null, cons(null, null), null, null, edgeM, cons(ins, acc));
    }
  }
}

/** Single-pass O(n) local peephole optimizer core wrapper delegating to `xa-be-a64-peep-run-r6`. */
export function xaBeA64PeepRunLoop(xs: unknown, refM: unknown, flagM: unknown, ret1M: unknown, safeSlotMin: unknown, hasJtblP: unknown, fpdEnv: unknown, fpd: unknown, copyM: unknown, andM: unknown, slotM0: unknown, qslotM0: unknown, extM: unknown, cmpSig: unknown, mvclrP: unknown, acc: unknown): unknown {
  return xaBeA64PeepRunR6(xs, [
    refM,
    flagM,
    ret1M,
    new Map(),
    (al_eq(hasJtblP, true) ? null : hasJtblP),
    al_bool((!(al_truthy(xaBeA64PeepX16UeP(xs, null)))))
  ], safeSlotMin, fpdEnv, fpd, copyM, andM, slotM0, qslotM0, extM, cons(null, null), cmpSig, mvclrP, new Map(), acc);
}

/**
 * Single-pass O(n) local peephole optimizer over lowered AArch64 IR tracking copies, CSE, frame slots, Q-slots, extensions, and NZCV cmp-sig.
 * With slot forwarding on (`safe-slot-min < 0`) a pre-scan fixes which registers may hold x29-derived addresses at each label.
 */
export function xaBeA64PeepRun(xs: unknown, info: unknown, safeSlotMin: unknown, hasJtblP: unknown, copyM: unknown, andM: unknown, slotM: unknown, qslotM: unknown, extM: unknown, cmpSig: unknown, acc: unknown): unknown {
  return xaBeA64PeepRunR6(xs, [
    nth(0n, info),
    nth(1n, info),
    nth(2n, info),
    new Map(),
    null,
    al_bool((!(al_truthy(xaBeA64PeepX16UeP(xs, null)))))
  ], safeSlotMin, xaBeA64PeepFpdEnv(xs, safeSlotMin), 0n, copyM, andM, slotM, qslotM, extM, cons(null, null), cmpSig, null, new Map(), acc);
}

/** Convert GPR index `0..28` to its 29-bit fixnum liveness bitmask (returns 0 for `x29`/`x30`/`x31`). */
export function xaBeA64PeepGbit(r: bigint): bigint {
  if (((r >= 0n) && (r <= 28n))) {
    return al_wrap((1n << (r & 63n)));
  } else {
    return 0n;
  }
}

/** Check whether string `s` begins with ASCII prefix `pfx` without allocating substrings. */
export function xaBeA64StrPfxLoop(s: unknown, pfx: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return true;
  } else if ((al_at(s, i) === al_at(pfx, i))) {
    return xaBeA64StrPfxLoop(s, pfx, al_wrap((i + 1n)), n);
  } else {
    return null;
  }
}

/** Fast zero-alloc string prefix check used to identify 8-byte-aligned static data symbols. */
export function xaBeA64StrPfxP(s: unknown, pfx: unknown): unknown {
  const np = al_len(pfx);
  return ((al_len(s) >= np) ? xaBeA64StrPfxLoop(s, pfx, 0n, np) : null);
}

/**
 * Identify static `.data` labels guaranteed 8-byte aligned so `adr-lbl + ldr/str/add` can fuse safely.
 * Uses exact names for `rt_*` globals (never prefix-matching code labels like `rt_gc_run` or `rt_cli_file_arg`).
 */
export function xaBeA64PeepAligned8LblP(lbl: unknown): unknown {
  if ((!stringp(lbl))) {
    return null;
  } else {
    const n = al_len(lbl);
    if ((n < 3n)) {
      return null;
    } else {
      switch (al_at(lbl, 0n)) {
        case 120n:
        {
          switch (al_at(lbl, 1n)) {
            case 115n:
            {
              return al_or(xaBeA64StrPfxP(lbl, "xsym_"), () => xaBeA64StrPfxP(lbl, "xstr_"));
            }
            case 98n:
            {
              return al_or(xaBeA64StrPfxP(lbl, "xbig_"), () => xaBeA64StrPfxP(lbl, "xba_d"));
            }
            case 113n:
            {
              return xaBeA64StrPfxP(lbl, "xq_");
            }
            case 112n:
            {
              return xaBeA64StrPfxP(lbl, "xpc_");
            }
            case 99n:
            {
              return xaBeA64StrPfxP(lbl, "xclo_");
            }
            case 97n:
            {
              return (
                al_equal(lbl, "xa_bss_base") ||
                (al_equal(lbl, "xa_exports_table") || al_equal(lbl, "xa_prof_table"))
              );
            }
            default:
            {
              return null;
            }
          }
        }
        case 114n:
        {
          if (((n < 8n) || (!(al_at(lbl, 1n) === 116n)) || (!(al_at(lbl, 2n) === 95n)))) {
            return null;
          } else {
            switch (al_at(lbl, 3n)) {
              case 97n:
              {
                switch (n) {
                  case 13n:
                  {
                    return al_equal(lbl, "rt_actor_lock");
                  }
                  case 16n:
                  {
                    return al_equal(lbl, "rt_actor_buckets");
                  }
                  case 18n:
                  {
                    return al_equal(lbl, "rt_arena_epoch_gen");
                  }
                  default:
                  {
                    return null;
                  }
                }
              }
              case 99n:
              {
                switch (n) {
                  case 11n:
                  {
                    return (al_equal(lbl, "rt_cli_argc") || (al_equal(lbl, "rt_cli_argv") || al_equal(lbl, "rt_cli_envp")));
                  }
                  case 12n:
                  {
                    return al_equal(lbl, "rt_conn_pend");
                  }
                  case 13n:
                  {
                    return al_equal(lbl, "rt_cpend_next");
                  }
                  case 15n:
                  {
                    return al_equal(lbl, "rt_const_frozen");
                  }
                  case 16n:
                  {
                    return al_equal(lbl, "rt_cli_call_args");
                  }
                  default:
                  {
                    return null;
                  }
                }
              }
              case 100n:
              {
                return (
                  al_bool((n === 16n)) &&
                  (al_equal(lbl, "rt_dead_thr_head") || al_equal(lbl, "rt_dead_thr_lock"))
                );
              }
              case 101n:
              {
                return (
                  (al_bool((n === 18n)) && al_equal(lbl, "rt_ext_bytes_state")) ||
                  (
                    (al_bool((n === 20n)) && al_equal(lbl, "rt_ext_bytes_reg_ptr")) ||
                    (al_bool((n === 24n)) && al_equal(lbl, "rt_ext_bytes_default_reg"))
                  )
                );
              }
              case 102n:
              {
                return (
                  (al_bool((n === 17n)) && al_equal(lbl, "rt_ffi_state_root")) ||
                  (al_bool((n === 22n)) && al_equal(lbl, "rt_ffi_handle_next_gen"))
                );
              }
              case 104n:
              {
                switch (n) {
                  case 10n:
                  {
                    return al_equal(lbl, "rt_hs_next");
                  }
                  case 11n:
                  {
                    return al_equal(lbl, "rt_hs_slots");
                  }
                  case 12n:
                  {
                    return (al_equal(lbl, "rt_hash_seed") || al_equal(lbl, "rt_has_sse42"));
                  }
                  case 13n:
                  {
                    return al_equal(lbl, "rt_has_sha_ni");
                  }
                  case 15n:
                  {
                    return al_equal(lbl, "rt_has_avx2_fma");
                  }
                  default:
                  {
                    return null;
                  }
                }
              }
              case 106n:
              {
                return (al_bool((n === 13n)) && al_equal(lbl, "rt_jit_symtab"));
              }
              case 108n:
              {
                switch (n) {
                  case 12n:
                  {
                    return al_equal(lbl, "rt_listen_fd");
                  }
                  case 14n:
                  {
                    return al_equal(lbl, "rt_listen_port");
                  }
                  default:
                  {
                    return null;
                  }
                }
              }
              case 109n:
              {
                switch (n) {
                  case 11n:
                  {
                    return al_equal(lbl, "rt_mmap_tab");
                  }
                  case 14n:
                  {
                    return al_equal(lbl, "rt_mon_fl_lock");
                  }
                  case 15n:
                  {
                    return (al_equal(lbl, "rt_mon_freelist") || al_equal(lbl, "rt_msg_slab_cnt"));
                  }
                  case 16n:
                  {
                    return (
                      al_equal(lbl, "rt_msg_slab_head") ||
                      (al_equal(lbl, "rt_msg_slab_lock") || al_equal(lbl, "rt_mut_bytes_gen"))
                    );
                  }
                  case 17n:
                  {
                    return (al_equal(lbl, "rt_main_stk_limit") || al_equal(lbl, "rt_media_hw_flags"));
                  }
                  case 19n:
                  {
                    return al_equal(lbl, "rt_multicore_active");
                  }
                  default:
                  {
                    return null;
                  }
                }
              }
              case 110n:
              {
                switch (n) {
                  case 10n:
                  {
                    return al_equal(lbl, "rt_node_id");
                  }
                  case 14n:
                  {
                    return al_equal(lbl, "rt_nur_rsv_end");
                  }
                  case 15n:
                  {
                    return al_equal(lbl, "rt_nur_rsv_base");
                  }
                  case 16n:
                  {
                    return al_equal(lbl, "rt_next_local_id");
                  }
                  default:
                  {
                    return null;
                  }
                }
              }
              case 111n:
              {
                return (al_bool((n === 15n)) && al_equal(lbl, "rt_opt_sbworker"));
              }
              case 112n:
              {
                switch (n) {
                  case 11n:
                  {
                    return (al_equal(lbl, "rt_perm_end") || (al_equal(lbl, "rt_perm_ptr") || al_equal(lbl, "rt_proc_tab")));
                  }
                  case 12n:
                  {
                    return (
                      al_equal(lbl, "rt_peer_lock") ||
                      (
                        al_equal(lbl, "rt_perm_lock") ||
                        (al_equal(lbl, "rt_pool_lock") || al_equal(lbl, "rt_proc_lock"))
                      )
                    );
                  }
                  case 14n:
                  {
                    return (
                      al_equal(lbl, "rt_pool_inited") ||
                      (
                        al_equal(lbl, "rt_pool_l0_gen") ||
                        (al_equal(lbl, "rt_pool_l0_job") || al_equal(lbl, "rt_pool_l1_job"))
                      )
                    );
                  }
                  case 15n:
                  {
                    return (
                      al_equal(lbl, "rt_peer_buckets") ||
                      (
                        al_equal(lbl, "rt_pool_l0_done") ||
                        (
                          al_equal(lbl, "rt_pool_l0_lock") ||
                          (al_equal(lbl, "rt_pool_l1_done") || al_equal(lbl, "rt_pool_l1_lock"))
                        )
                      )
                    );
                  }
                  case 16n:
                  {
                    return (
                      al_equal(lbl, "rt_pool_fut_head") ||
                      (
                        al_equal(lbl, "rt_pool_fut_lock") ||
                        (
                          al_equal(lbl, "rt_pool_fut_ring") ||
                          (
                            al_equal(lbl, "rt_pool_fut_tail") ||
                            (al_equal(lbl, "rt_pool_nworkers") || al_equal(lbl, "rt_pool_wake_seq"))
                          )
                        )
                      )
                    );
                  }
                  case 18n:
                  {
                    return (
                      al_equal(lbl, "rt_pool_l0_scratch") ||
                      (al_equal(lbl, "rt_pool_l1_helpers") || al_equal(lbl, "rt_proc_generation"))
                    );
                  }
                  case 21n:
                  {
                    return (al_equal(lbl, "rt_pool_l0_inline_job") || al_equal(lbl, "rt_pool_l1_inline_job"));
                  }
                  default:
                  {
                    return null;
                  }
                }
              }
              case 114n:
              {
                switch (n) {
                  case 14n:
                  {
                    return al_equal(lbl, "rt_remote_pend");
                  }
                  case 18n:
                  {
                    return al_equal(lbl, "rt_rl_stdin_poison");
                  }
                  default:
                  {
                    return null;
                  }
                }
              }
              case 115n:
              {
                switch (n) {
                  case 10n:
                  {
                    return al_equal(lbl, "rt_shm_tab");
                  }
                  case 11n:
                  {
                    return al_equal(lbl, "rt_sym_lock");
                  }
                  case 12n:
                  {
                    return (
                      al_equal(lbl, "rt_semi_size") ||
                      (al_equal(lbl, "rt_slab_pool") || al_equal(lbl, "rt_str_empty"))
                    );
                  }
                  case 14n:
                  {
                    return al_equal(lbl, "rt_sym_buckets");
                  }
                  case 17n:
                  {
                    return al_equal(lbl, "rt_shm_generation");
                  }
                  case 19n:
                  {
                    return al_equal(lbl, "rt_static_roots_end");
                  }
                  case 21n:
                  {
                    return al_equal(lbl, "rt_static_roots_start");
                  }
                  default:
                  {
                    return null;
                  }
                }
              }
              case 116n:
              {
                return (al_bool((n === 15n)) && al_equal(lbl, "rt_tcp_conn_cnt"));
              }
              case 117n:
              {
                switch (n) {
                  case 12n:
                  {
                    return al_equal(lbl, "rt_uring_tab");
                  }
                  case 13n:
                  {
                    return al_equal(lbl, "rt_ux_fd_lock");
                  }
                  case 14n:
                  {
                    return al_equal(lbl, "rt_unix_fd_tab");
                  }
                  case 16n:
                  {
                    return al_equal(lbl, "rt_user_cli_list");
                  }
                  case 19n:
                  {
                    return al_equal(lbl, "rt_ux_fd_generation");
                  }
                  default:
                  {
                    return null;
                  }
                }
              }
              case 118n:
              {
                switch (n) {
                  case 8n:
                  {
                    return al_equal(lbl, "rt_val_t");
                  }
                  case 16n:
                  {
                    return al_equal(lbl, "rt_val_empty_str");
                  }
                  default:
                  {
                    return null;
                  }
                }
              }
              case 119n:
              {
                return (al_bool((n === 13n)) && al_equal(lbl, "rt_weak_swept"));
              }
              case 120n:
              {
                switch (n) {
                  case 13n:
                  {
                    return al_equal(lbl, "rt_xf_blk_cnt");
                  }
                  case 14n:
                  {
                    return (al_equal(lbl, "rt_xf_blk_head") || al_equal(lbl, "rt_xf_blk_lock"));
                  }
                  default:
                  {
                    return null;
                  }
                }
              }
              default:
              {
                return null;
              }
            }
          }
        }
        default:
        {
          return null;
        }
      }
    }
  }
}

/** Identify known noreturn runtime error labels (reads at most `x0`, never returns to caller). */
export function xaBeA64PeepNoreturnTrapP(lbl: unknown): unknown {
  return (
    stringp(lbl) &&
    (
      al_bool((al_len(lbl) >= 9n)) &&
      (
        al_bool((al_at(lbl, 0n) === 114n)) &&
        (
          al_bool((al_at(lbl, 1n) === 116n)) &&
          (
            al_equal(lbl, "rt_sb_stack_err") ||
            (
              al_equal(lbl, "rt_sandbox_fuel_err") ||
              (
                al_equal(lbl, "rt_err_type") ||
                (
                  al_equal(lbl, "rt_err_pair") ||
                  (
                    al_equal(lbl, "rt_err_not_num") ||
                    (
                      al_equal(lbl, "rt_err_i64_val") ||
                      (
                        al_equal(lbl, "rt_prim_oob") ||
                        (
                          al_equal(lbl, "rt_div_zero") ||
                          (
                            al_equal(lbl, "rt_err_arity") ||
                            (
                              al_equal(lbl, "rt_err_i64raw_ovf") ||
                              (
                                al_equal(lbl, "rt_sb_cap_err") ||
                                (al_equal(lbl, "rt_gc_oom") || al_equal(lbl, "rt_err_catch_depth"))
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

/** Return exact GPR argument bitmask (`0`, `1`, `3`, or `7`) for fixed-arity runtime helpers, or `-1` if unknown. */
// local
function xaBeA64PeepRtArityMask(lbl: unknown): unknown {
  if ((!(stringp(lbl) &&
    (al_len(lbl) >= 7n) &&
    (al_at(lbl, 0n) === 114n) &&
    (al_at(lbl, 1n) === 116n) &&
    (al_at(lbl, 2n) === 95n)))) {
    return -1n;
  } else if (al_equal(lbl, "rt_f64_box")) {
    return 0n;
  } else if ((al_equal(lbl, "rt_alloc") ||
    al_equal(lbl, "rt_w1d_vec_writable") ||
    al_equal(lbl, "rt_w1d_in_nursery") ||
    al_equal(lbl, "rt_f64_unbox") ||
    al_equal(lbl, "rt_f64_from_i64_u") ||
    al_equal(lbl, "rt_b_string_length") ||
    al_equal(lbl, "rt_b_vec_len") ||
    al_equal(lbl, "rt_b_i64_vec_len") ||
    al_equal(lbl, "rt_b_f64_vec_len") ||
    al_equal(lbl, "rt_b_f32_vec_len") ||
    al_equal(lbl, "rt_b_i32_vec_len") ||
    al_equal(lbl, "rt_b_u8_vec_len"))) {
    return 1n;
  } else if ((al_equal(lbl, "rt_rem_slot") ||
    al_equal(lbl, "rt_add2") ||
    al_equal(lbl, "rt_sub2") ||
    al_equal(lbl, "rt_mul2") ||
    al_equal(lbl, "rt_div2") ||
    al_equal(lbl, "rt_mod2") ||
    al_equal(lbl, "rt_equal_bool") ||
    al_equal(lbl, "rt_b_char_code_at") ||
    al_equal(lbl, "rt_str_append2") ||
    al_equal(lbl, "rt_b_string_ref") ||
    al_equal(lbl, "rt_b_vec_ref") ||
    al_equal(lbl, "rt_b_i64_vec_ref") ||
    al_equal(lbl, "rt_b_f64_vec_ref") ||
    al_equal(lbl, "rt_b_f32_vec_ref") ||
    al_equal(lbl, "rt_b_i32_vec_ref") ||
    al_equal(lbl, "rt_b_u8_vec_ref"))) {
    return 3n;
  } else if ((al_equal(lbl, "rt_b_vec_set") ||
    al_equal(lbl, "rt_b_i64_vec_set") ||
    al_equal(lbl, "rt_fbip_i64_vec_set") ||
    al_equal(lbl, "rt_b_f64_vec_set") ||
    al_equal(lbl, "rt_fbip_f64_vec_set") ||
    al_equal(lbl, "rt_b_f32_vec_set") ||
    al_equal(lbl, "rt_fbip_f32_vec_set") ||
    al_equal(lbl, "rt_b_i32_vec_set") ||
    al_equal(lbl, "rt_fbip_i32_vec_set") ||
    al_equal(lbl, "rt_b_u8_vec_set") ||
    al_equal(lbl, "rt_fbip_u8_vec_set"))) {
    return 7n;
  } else {
    return -1n;
  }
}

/**
 * Compute the 29-bit GPR use mask of `(bl lbl)`, honoring noreturn traps, `rt_tail_guard_chk` (`x0, x11`), exact
 * per-callee argument masks in `call-use-m`, and fixed-arity runtime helpers while always preserving GC roots.
 */
export function xaBeA64PeepBlUse(lbl: unknown, blUse: unknown, trapLive: unknown, callUseM: unknown): unknown {
  if (al_truthy(xaBeA64PeepNoreturnTrapP(lbl))) {
    return trapLive;
  } else if (((!(callUseM === null)) && callUseM.has(lbl))) {
    const v = (callUseM.get(lbl) ?? null);
    return ((blUse & 536346624n) | (pairp(v) ? head(v) : v));
  } else if (al_equal(lbl, "rt_tail_guard_chk")) {
    return (trapLive | 2048n);
  } else {
    const rm = xaBeA64PeepRtArityMask(lbl);
    if ((rm >= 0n)) {
      return ((blUse & 536346624n) | rm);
    } else {
      return blUse;
    }
  }
}

/** Return packed 58-bit fixnum `(use-mask | (def-mask << 29))` for one AArch64 IR instruction (zero allocation). */
export function xaBeA64PeepLiveUd(ins: unknown, blUse: unknown, trapLive: unknown, callUseM: unknown): unknown {
  const op = head(ins);
  switch (op) {
    case sym("lbl"):
    case sym("b"):
    case sym("b-far"):
    case sym("bcond"):
    case sym("bcond-far"):
    case sym("ret"):
    case sym("dmb-oshld"):
    case sym("dmb-osh"):
    case sym("dmb-ishld"):
    case sym("dmb-ish"):
    case sym("dsb-ish"):
    case sym("dsb-ishst"):
    case sym("dsb-sy"):
    case sym("isb"):
    case sym("wfi"):
    case sym("yield"):
    case sym("clrex"):
    case sym("nop"):
    case sym("align8"):
    case sym("align16"):
    case sym("align32"):
    case sym("brk"):
    case sym("fadd-d"):
    case sym("fsub-d"):
    case sym("fmul-d"):
    case sym("fdiv-d"):
    case sym("fsqrt-d"):
    case sym("frintm-d"):
    case sym("frintp-d"):
    case sym("frintz-d"):
    case sym("fmadd-d"):
    case sym("fmsub-d"):
    case sym("fcmp-d"):
    case sym("fcsel-d"):
    case sym("fmov-dd"):
    case sym("fadd-s"):
    case sym("fsub-s"):
    case sym("fmul-s"):
    case sym("fdiv-s"):
    case sym("fsqrt-s"):
    case sym("fmadd-s"):
    case sym("fmsub-s"):
    case sym("fcmp-s"):
    case sym("fmov-ss"):
    case sym("fcvt-ds"):
    case sym("fcvt-sd"):
    case sym("fcvt-sh"):
    case sym("fcvt-hs"):
    case sym("v-fcvtl-h"):
    case sym("v-fcvtl2-h"):
    case sym("v-fcvtn-h"):
    case sym("v-fcvtn2-h"):
    case sym("cnt-8b"):
    case sym("addv-8b"):
    case sym("v-mov"):
    case sym("v-fcvtl"):
    case sym("v-fcvtl2"):
    case sym("v-sxtl"):
    case sym("v-addp-d"):
    case sym("v-faddp-d"):
    case sym("v-dup-s"):
    case sym("v-dup-d"):
    case sym("v-movi0"):
    case sym("fmov-di"):
    case sym("v-add"):
    case sym("v-sub"):
    case sym("v-mul"):
    case sym("v-mla"):
    case sym("v-smin"):
    case sym("v-smax"):
    case sym("v-cmeq"):
    case sym("v-cmgt"):
    case sym("v-fadd"):
    case sym("v-fsub"):
    case sym("v-fmul"):
    case sym("v-fdiv"):
    case sym("v-fsqrt"):
    case sym("v-fmla"):
    case sym("v-fmls"):
    case sym("v-fcmeq"):
    case sym("v-fcmgt"):
    case sym("v-orr"):
    case sym("v-and"):
    case sym("v-eor"):
    case sym("v-bsl"):
    case sym("v-rev32"):
    case sym("v-sha1c"):
    case sym("v-sha1p"):
    case sym("v-sha1m"):
    case sym("v-sha1su0"):
    case sym("v-sha1h"):
    case sym("v-sha1su1"):
    case sym("v-sha256h"):
    case sym("v-sha256h2"):
    case sym("v-sha256su0"):
    case sym("v-sha256su1"):
    case sym("v-smull-h8"):
    case sym("v-smull2-h8"):
    case sym("v-smull-s4"):
    case sym("v-smull2-s4"):
    case sym("v-addp-s4"):
    case sym("v-saddlp-s4"):
    case sym("v-sdot-s4"):
    case sym("v-ushr"):
    case sym("v-usra"):
    case sym("v-addv"):
    case sym("v-sminv"):
    case sym("v-smaxv"):
    case sym("v-dup-elt"):
    {
      return 0n;
    }
    case sym("movz"):
    case sym("movn"):
    case sym("adr-lbl"):
    case sym("adr-lbl-add"):
    case sym("adr-ldr-x"):
    case sym("cset"):
    case sym("mrs-cntvct"):
    case sym("mrs-tpidr"):
    case sym("mrs-ctr-el0"):
    case sym("mrs-sysreg"):
    case sym("fmov-xd"):
    case sym("fmov-xs"):
    case sym("fcvtzs-xd"):
    case sym("v-umov-b"):
    case sym("v-umov-h"):
    case sym("v-umov-s"):
    case sym("v-umov-d"):
    case sym("v-smov-b"):
    case sym("v-smov-h"):
    case sym("v-smov-s"):
    {
      return al_wrap((xaBeA64PeepGbit(head(tail(ins))) << 29n));
    }
    case sym("movk"):
    {
      return xaBeA64PeepGbit(head(tail(ins)));
    }
    case sym("mov-rr"):
    case sym("mvn-r"):
    case sym("neg-r"):
    case sym("clz"):
    case sym("rbit"):
    case sym("rev"):
    case sym("rev32"):
    case sym("ror-i32"):
    case sym("ror-i64"):
    case sym("add-i"):
    case sym("sub-i"):
    case sym("add-i12"):
    case sym("sub-i12"):
    case sym("adds-i"):
    case sym("subs-i"):
    case sym("adds-i12"):
    case sym("subs-i12"):
    case sym("and-bm"):
    case sym("and-bm0"):
    case sym("orr-bm"):
    case sym("orr-bm0"):
    case sym("eor-bm"):
    case sym("eor-bm0"):
    case sym("ubfm"):
    case sym("sbfm"):
    case sym("ldr-x"):
    case sym("ldur-x"):
    case sym("ldr-w"):
    case sym("ldur-w"):
    case sym("ldrsw-x"):
    case sym("ldursw-x"):
    case sym("ldr-h"):
    case sym("ldur-h"):
    case sym("ldrsh-x"):
    case sym("ldursh-x"):
    case sym("ldr-b"):
    case sym("ldur-b"):
    case sym("ldrsb-x"):
    case sym("ldursb-x"):
    case sym("ldar-x"):
    case sym("ldar-w"):
    case sym("ldar-h"):
    case sym("ldar-b"):
    case sym("ldaxr-x"):
    case sym("ldaxr-w"):
    case sym("ldaxr-h"):
    case sym("ldaxr-b"):
    {
      return (xaBeA64PeepGbit(nth(2n, ins)) | al_wrap((xaBeA64PeepGbit(head(tail(ins))) << 29n)));
    }
    case sym("add-r"):
    case sym("sub-r"):
    case sym("adds-r"):
    case sym("subs-r"):
    case sym("add-ext"):
    case sym("sub-ext"):
    case sym("add-r-lsl"):
    case sym("add-r-lsr"):
    case sym("add-r-asr"):
    case sym("sub-r-lsl"):
    case sym("sub-r-lsr"):
    case sym("sub-r-asr"):
    case sym("and-r"):
    case sym("bic-r"):
    case sym("orr-r"):
    case sym("eor-r"):
    case sym("orn-r"):
    case sym("and-r-lsl"):
    case sym("and-r-lsr"):
    case sym("and-r-asr"):
    case sym("orr-r-lsl"):
    case sym("orr-r-lsr"):
    case sym("orr-r-asr"):
    case sym("eor-r-lsl"):
    case sym("eor-r-lsr"):
    case sym("eor-r-asr"):
    case sym("mul"):
    case sym("smulh"):
    case sym("umulh"):
    case sym("sdiv"):
    case sym("udiv"):
    case sym("udiv32"):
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
    case sym("ldr-rw"):
    case sym("ldrsw-rx"):
    case sym("ldr-rh"):
    case sym("ldrsh-rx"):
    case sym("ldr-rb"):
    case sym("ldrsb-rx"):
    case sym("stlxr-x"):
    case sym("stlxr-w"):
    case sym("stlxr-h"):
    case sym("stlxr-b"):
    {
      return ((xaBeA64PeepGbit(nth(2n, ins)) | xaBeA64PeepGbit(nth(3n, ins))) | al_wrap((xaBeA64PeepGbit(head(tail(ins))) << 29n)));
    }
    case sym("casal-x"):
    case sym("casal-w"):
    case sym("casal-h"):
    case sym("casal-b"):
    {
      return ((xaBeA64PeepGbit(head(tail(ins))) | (xaBeA64PeepGbit(nth(2n, ins)) | xaBeA64PeepGbit(nth(3n, ins)))) | al_wrap((xaBeA64PeepGbit(head(tail(ins))) << 29n)));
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
      return ((xaBeA64PeepGbit(head(tail(ins))) | xaBeA64PeepGbit(nth(3n, ins))) | al_wrap((xaBeA64PeepGbit(nth(2n, ins)) << 29n)));
    }
    case sym("madd"):
    case sym("msub"):
    {
      return ((xaBeA64PeepGbit(nth(2n, ins)) | (xaBeA64PeepGbit(nth(3n, ins)) | xaBeA64PeepGbit(nth(4n, ins)))) | al_wrap((xaBeA64PeepGbit(head(tail(ins))) << 29n)));
    }
    case sym("cmp-i"):
    case sym("cmn-i"):
    case sym("cmp-i12"):
    case sym("cmn-i12"):
    case sym("ccmp-i"):
    case sym("tst-bm"):
    case sym("tst-bm0"):
    case sym("cbz"):
    case sym("cbnz"):
    case sym("cbz-far"):
    case sym("cbnz-far"):
    case sym("tbz"):
    case sym("tbnz"):
    case sym("tbz-far"):
    case sym("tbnz-far"):
    case sym("dc-cvau"):
    case sym("dc-cvac"):
    case sym("dc-civac"):
    case sym("dc-ivac"):
    case sym("ic-ivau"):
    case sym("msr-tpidr"):
    case sym("msr-sysreg"):
    case sym("br"):
    {
      return xaBeA64PeepGbit(head(tail(ins)));
    }
    case sym("cmp-r"):
    case sym("cmp-r-asr63"):
    case sym("cmp-r-lsl"):
    case sym("cmp-r-lsr"):
    case sym("cmp-r-asr"):
    case sym("tst-r"):
    case sym("tst-r-lsl"):
    case sym("tst-r-lsr"):
    case sym("tst-r-asr"):
    case sym("str-x"):
    case sym("stur-x"):
    case sym("str-w"):
    case sym("stur-w"):
    case sym("str-h"):
    case sym("stur-h"):
    case sym("str-b"):
    case sym("stur-b"):
    case sym("stlr-x"):
    case sym("stlr-w"):
    case sym("stlr-h"):
    case sym("stlr-b"):
    {
      return (xaBeA64PeepGbit(head(tail(ins))) | xaBeA64PeepGbit(nth(2n, ins)));
    }
    case sym("cmp-sp"):
    case sym("fmov-dx"):
    case sym("fmov-sx"):
    case sym("scvtf-dx"):
    case sym("ldr-d"):
    case sym("ldur-d"):
    case sym("ldr-s"):
    case sym("ldur-s"):
    case sym("ldr-q"):
    case sym("ldur-q"):
    case sym("str-d"):
    case sym("stur-d"):
    case sym("str-s"):
    case sym("stur-s"):
    case sym("str-q"):
    case sym("stur-q"):
    {
      return xaBeA64PeepGbit(nth(2n, ins));
    }
    case sym("ldr-rd"):
    case sym("ldr-rs"):
    case sym("ldr-rq"):
    case sym("str-rd"):
    case sym("str-rs"):
    case sym("str-rq"):
    {
      return (xaBeA64PeepGbit(nth(2n, ins)) | xaBeA64PeepGbit(nth(3n, ins)));
    }
    case sym("str-rx"):
    case sym("str-rw"):
    case sym("str-rh"):
    case sym("str-rb"):
    {
      return (xaBeA64PeepGbit(head(tail(ins))) | (xaBeA64PeepGbit(nth(2n, ins)) | xaBeA64PeepGbit(nth(3n, ins))));
    }
    case sym("adr-str-x"):
    {
      return (xaBeA64PeepGbit(head(tail(ins))) | al_wrap((xaBeA64PeepGbit(nth(2n, ins)) << 29n)));
    }
    case sym("ldp-off"):
    {
      return (xaBeA64PeepGbit(nth(3n, ins)) | al_wrap(((xaBeA64PeepGbit(head(tail(ins))) | xaBeA64PeepGbit(nth(2n, ins))) << 29n)));
    }
    case sym("ldp-post"):
    {
      return (xaBeA64PeepGbit(nth(3n, ins)) | al_wrap(((xaBeA64PeepGbit(head(tail(ins))) | (xaBeA64PeepGbit(nth(2n, ins)) | xaBeA64PeepGbit(nth(3n, ins)))) << 29n)));
    }
    case sym("stp-off"):
    {
      return (xaBeA64PeepGbit(head(tail(ins))) | (xaBeA64PeepGbit(nth(2n, ins)) | xaBeA64PeepGbit(nth(3n, ins))));
    }
    case sym("stp-pre"):
    {
      return ((xaBeA64PeepGbit(head(tail(ins))) | (xaBeA64PeepGbit(nth(2n, ins)) | xaBeA64PeepGbit(nth(3n, ins)))) | al_wrap((xaBeA64PeepGbit(nth(3n, ins)) << 29n)));
    }
    case sym("stp-d-off"):
    case sym("ldp-d-off"):
    case sym("stp-q-off"):
    case sym("ldp-q-off"):
    case sym("v-dup-gpr"):
    {
      return xaBeA64PeepGbit(nth(3n, ins));
    }
    case sym("bl"):
    {
      const lbl = head(tail(ins));
      const v = (((!(callUseM === null)) && callUseM.has(lbl)) ? (callUseM.get(lbl) ?? null) : null);
      const dmask = (pairp(v) ? al_wrap((tail(v) << 29n)) : 140736951484416n);
      return (xaBeA64PeepBlUse(lbl, blUse, trapLive, callUseM) | dmask);
    }
    case sym("blr"):
    {
      return ((blUse | xaBeA64PeepGbit(head(tail(ins)))) | 140736951484416n);
    }
    case sym("svc"):
    {
      return 536871231n;
    }
    default:
    {
      return 536870911n;
    }
  }
}

/** Check whether `ins` is a pure single-GPR-defining instruction safe to delete when its destination `0..25` is dead. */
export function xaBeA64PeepPureDceP(ins: unknown): unknown {
  const op = head(ins);
  switch (op) {
    case sym("mov-rr"):
    case sym("movz"):
    case sym("movn"):
    case sym("movk"):
    case sym("add-i"):
    case sym("sub-i"):
    case sym("add-i12"):
    case sym("sub-i12"):
    case sym("add-r"):
    case sym("sub-r"):
    case sym("add-r-lsl"):
    case sym("add-r-lsr"):
    case sym("add-r-asr"):
    case sym("sub-r-lsl"):
    case sym("sub-r-lsr"):
    case sym("sub-r-asr"):
    case sym("and-r"):
    case sym("bic-r"):
    case sym("orr-r"):
    case sym("eor-r"):
    case sym("orn-r"):
    case sym("and-r-lsl"):
    case sym("and-r-lsr"):
    case sym("and-r-asr"):
    case sym("orr-r-lsl"):
    case sym("orr-r-lsr"):
    case sym("orr-r-asr"):
    case sym("eor-r-lsl"):
    case sym("eor-r-lsr"):
    case sym("eor-r-asr"):
    case sym("and-bm"):
    case sym("and-bm0"):
    case sym("orr-bm"):
    case sym("orr-bm0"):
    case sym("eor-bm"):
    case sym("eor-bm0"):
    case sym("mul"):
    case sym("smulh"):
    case sym("umulh"):
    case sym("madd"):
    case sym("msub"):
    case sym("lslv"):
    case sym("lsrv"):
    case sym("asrv"):
    case sym("rorv"):
    case sym("rorv32"):
    case sym("ror-i32"):
    case sym("ror-i64"):
    case sym("ubfm"):
    case sym("sbfm"):
    case sym("rbit"):
    case sym("clz"):
    case sym("rev"):
    case sym("rev32"):
    case sym("neg-r"):
    case sym("mvn-r"):
    case sym("cset"):
    case sym("csel"):
    case sym("csinc"):
    case sym("csinv"):
    case sym("csneg"):
    case sym("adr-lbl"):
    case sym("adr-lbl-add"):
    case sym("fmov-xd"):
    case sym("fmov-xs"):
    case sym("fcvtzs-xd"):
    case sym("v-umov-b"):
    case sym("v-umov-h"):
    case sym("v-umov-s"):
    case sym("v-umov-d"):
    case sym("v-smov-b"):
    case sym("v-smov-h"):
    case sym("v-smov-s"):
    {
      const d = nth(1n, ins);
      return (al_bool((d >= 0n)) && al_bool((d <= 25n)));
    }
    default:
    {
      return null;
    }
  }
}

/** Check whether `ins` can be retargeted to a new destination GPR `0..25` by replacing `(nth 1 ins)` (never `x26..x28`). */
export function xaBeA64PeepRetargetableP(ins: unknown): unknown {
  const op = head(ins);
  switch (op) {
    case sym("mov-rr"):
    case sym("movz"):
    case sym("movn"):
    case sym("add-i"):
    case sym("sub-i"):
    case sym("add-i12"):
    case sym("sub-i12"):
    case sym("adds-i"):
    case sym("subs-i"):
    case sym("adds-i12"):
    case sym("subs-i12"):
    case sym("add-r"):
    case sym("sub-r"):
    case sym("adds-r"):
    case sym("subs-r"):
    case sym("add-r-lsl"):
    case sym("add-r-lsr"):
    case sym("add-r-asr"):
    case sym("sub-r-lsl"):
    case sym("sub-r-lsr"):
    case sym("sub-r-asr"):
    case sym("and-r"):
    case sym("bic-r"):
    case sym("orr-r"):
    case sym("eor-r"):
    case sym("orn-r"):
    case sym("and-r-lsl"):
    case sym("and-r-lsr"):
    case sym("and-r-asr"):
    case sym("orr-r-lsl"):
    case sym("orr-r-lsr"):
    case sym("orr-r-asr"):
    case sym("eor-r-lsl"):
    case sym("eor-r-lsr"):
    case sym("eor-r-asr"):
    case sym("and-bm"):
    case sym("and-bm0"):
    case sym("orr-bm"):
    case sym("orr-bm0"):
    case sym("eor-bm"):
    case sym("eor-bm0"):
    case sym("mul"):
    case sym("smulh"):
    case sym("umulh"):
    case sym("sdiv"):
    case sym("udiv"):
    case sym("udiv32"):
    case sym("madd"):
    case sym("msub"):
    case sym("lslv"):
    case sym("lsrv"):
    case sym("asrv"):
    case sym("rorv"):
    case sym("rorv32"):
    case sym("ror-i32"):
    case sym("ror-i64"):
    case sym("ubfm"):
    case sym("sbfm"):
    case sym("rbit"):
    case sym("clz"):
    case sym("rev"):
    case sym("rev32"):
    case sym("neg-r"):
    case sym("mvn-r"):
    case sym("cset"):
    case sym("csel"):
    case sym("csinc"):
    case sym("csinv"):
    case sym("csneg"):
    case sym("adr-lbl"):
    case sym("adr-lbl-add"):
    case sym("adr-ldr-x"):
    case sym("fmov-xd"):
    case sym("fmov-xs"):
    case sym("fcvtzs-xd"):
    case sym("v-umov-b"):
    case sym("v-umov-h"):
    case sym("v-umov-s"):
    case sym("v-umov-d"):
    case sym("v-smov-b"):
    case sym("v-smov-h"):
    case sym("v-smov-s"):
    case sym("ldr-x"):
    case sym("ldur-x"):
    case sym("ldr-w"):
    case sym("ldur-w"):
    case sym("ldrsw-x"):
    case sym("ldursw-x"):
    case sym("ldr-h"):
    case sym("ldur-h"):
    case sym("ldrsh-x"):
    case sym("ldursh-x"):
    case sym("ldr-b"):
    case sym("ldur-b"):
    case sym("ldrsb-x"):
    case sym("ldursb-x"):
    case sym("ldr-rx"):
    case sym("ldr-rw"):
    case sym("ldrsw-rx"):
    case sym("ldr-rh"):
    case sym("ldrsh-rx"):
    case sym("ldr-rb"):
    case sym("ldrsb-rx"):
    {
      const d = nth(1n, ins);
      return (
        al_bool((d >= 0n)) &&
        (
          al_bool((d <= 25n)) &&
          al_bool((!(al_truthy(xaBeA64InListP(op, [sym("ldr-x"), sym("ldr-w"), sym("ldrsw-x"), sym("ldr-b")])) &&
            al_equal(nth(2n, ins), 29n) &&
            numberp(nth(3n, ins)) &&
            (nth(3n, ins) >= 16n))))
        )
      );
    }
    default:
    {
      return null;
    }
  }
}

/**
 * Partition `ir` into basic blocks `(bid rev-insns buse bdef succ-lbls exit-live fallthrough-p)`,
 * computing `buse`/`bdef` incrementally in one pass and tracking local `adr-lbl` (catch handlers) without a pre-scan.
 * When `raw-mv-p` is true, `(ret)` always preserves `x0..x7` (`536346879`) even if `(str-x 31 28 224)` ran earlier.
 */
export function xaBeA64PeepSplitBlksEx(xs: unknown, bid: unknown, curRev: unknown, curNonlbl: unknown, seenClr: unknown, buse: unknown, bdef: unknown, blUse: unknown, trapLive: unknown, callUseM: unknown, rawMvP: unknown, hasLadr: unknown, lblM: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    const acc1 = ((curRev === null) ? acc : cons([bid, curRev, buse, bdef, null, 536870911n, null], acc));
    return [acc1, lblM, hasLadr];
  } else {
    const ins = head(xs);
    const r1 = tail(xs);
    const op = head(ins);
    switch (op) {
      case sym("lbl"):
      {
        const l = nth(1n, ins);
        if (al_truthy(curNonlbl)) {
          const nbid = al_wrap((bid + 1n));
          return xaBeA64PeepSplitBlksEx(r1, nbid, [ins], null, null, 0n, 0n, blUse, trapLive, callUseM, rawMvP, hasLadr, mapPut(lblM, l, nbid), cons([bid, curRev, buse, bdef, null, 0n, true], acc));
        } else {
          return xaBeA64PeepSplitBlksEx(r1, bid, cons(ins, curRev), null, seenClr, buse, bdef, blUse, trapLive, callUseM, rawMvP, hasLadr, mapPut(lblM, l, bid), acc);
        }
      }
      case sym("b"):
      case sym("b-far"):
      {
        return xaBeA64PeepSplitBlksEx(r1, al_wrap((bid + 1n)), null, null, null, 0n, 0n, blUse, trapLive, callUseM, rawMvP, hasLadr, lblM, cons([bid, cons(ins, curRev), buse, bdef, [nth(1n, ins)], 0n, null], acc));
      }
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
      {
        const ud = xaBeA64PeepLiveUd(ins, blUse, trapLive, callUseM);
        const buse1 = (buse | ((ud & 536870911n) & (536870911n ^ bdef)));
        const tgt = (
          (al_eq(op, sym("tbz")) ||
            al_eq(op, sym("tbz-far")) ||
            al_eq(op, sym("tbnz")) ||
            al_eq(op, sym("tbnz-far")))
            ? nth(3n, ins)
            : nth(2n, ins)
        );
        return xaBeA64PeepSplitBlksEx(r1, al_wrap((bid + 1n)), null, null, null, 0n, 0n, blUse, trapLive, callUseM, rawMvP, hasLadr, lblM, cons([bid, cons(ins, curRev), buse1, bdef, [tgt], 0n, true], acc));
      }
      case sym("ret"):
      {
        const ex = ((al_truthy(seenClr) && (!al_truthy(rawMvP))) ? 536346625n : 536346879n);
        return xaBeA64PeepSplitBlksEx(r1, al_wrap((bid + 1n)), null, null, null, 0n, 0n, blUse, trapLive, callUseM, rawMvP, hasLadr, lblM, cons([bid, cons(ins, curRev), buse, bdef, null, ex, null], acc));
      }
      case sym("brk"):
      {
        return xaBeA64PeepSplitBlksEx(r1, al_wrap((bid + 1n)), null, null, null, 0n, 0n, blUse, trapLive, callUseM, rawMvP, hasLadr, lblM, cons([bid, cons(ins, curRev), buse, bdef, null, 0n, null], acc));
      }
      case sym("br"):
      {
        const u = xaBeA64PeepGbit(nth(1n, ins));
        const buse1 = (buse | (u & (536870911n ^ bdef)));
        return xaBeA64PeepSplitBlksEx(r1, al_wrap((bid + 1n)), null, null, null, 0n, 0n, blUse, trapLive, callUseM, rawMvP, hasLadr, lblM, cons([bid, cons(ins, curRev), buse1, bdef, null, 536870911n, null], acc));
      }
      default:
      {
        const ud = xaBeA64PeepLiveUd(ins, blUse, trapLive, callUseM);
        const u = (ud & 536870911n);
        const d = (ud >> 29n);
        const buse1 = (buse | (u & (536870911n ^ bdef)));
        const bdef1 = (bdef | d);
        const ladr1 = (
          al_truthy(hasLadr)
            ? hasLadr
            : al_or(
              (al_eq(op, sym("adr-lbl")) ? xaBeA64PeepLocalLblP(nth(2n, ins)) : null),
              () => (
                (al_eq(op, sym("bl")) || al_eq(op, sym("u64-lbl")) || al_eq(op, sym("addr")))
                  ? xaBeA64PeepLocalLblP(head(tail(ins)))
                  : null
              )
            )
        );
        const sc1 = (((al_eq(op, sym("str-x")) || al_eq(op, sym("stur-x"))) &&
          al_equal(nth(2n, ins), 28n) &&
          al_equal(nth(3n, ins), 224n)) ? al_equal(nth(1n, ins), 31n) : ((al_eq(op, sym("stp-off")) &&
          al_equal(nth(3n, ins), 28n) &&
          (al_equal(nth(4n, ins), 27n) || al_equal(nth(4n, ins), 28n))) ? null : ((al_eq(op, sym("bl")) || al_eq(op, sym("blr"))) ? null : seenClr)));
        return xaBeA64PeepSplitBlksEx(r1, bid, cons(ins, curRev), true, sc1, buse1, bdef1, blUse, trapLive, callUseM, rawMvP, ladr1, lblM, acc);
      }
    }
  }
}

/** Legacy single-ABI wrapper for `xa-be-a64-peep-split-blks-ex` (`raw-mv-p = nil`). */
export function xaBeA64PeepSplitBlks(xs: unknown, bid: unknown, curRev: unknown, curNonlbl: unknown, seenClr: unknown, buse: unknown, bdef: unknown, blUse: unknown, trapLive: unknown, callUseM: unknown, hasLadr: unknown, lblM: unknown, acc: unknown): unknown {
  return xaBeA64PeepSplitBlksEx(xs, bid, curRev, curNonlbl, seenClr, buse, bdef, blUse, trapLive, callUseM, null, hasLadr, lblM, acc);
}

/**
 * True when `op` is a narrow load (`i8`/`i16`/`i32`, zero- or sign-extending) whose value fits in `[-2^31, 2^32 - 1]`,
 * so `(val << 3)` never overflows signed 64-bit arithmetic and preserves all NZCV/sign-bit outcomes under `>> 3`.
 */
export function xaBeA64PostNarrowLdP(op: unknown): unknown {
  switch (op) {
    case sym("ldr-b"):
    case sym("ldur-b"):
    case sym("ldr-rb"):
    case sym("ldr-h"):
    case sym("ldur-h"):
    case sym("ldr-rh"):
    case sym("ldr-w"):
    case sym("ldur-w"):
    case sym("ldr-rw"):
    case sym("ldrsb-x"):
    case sym("ldursb-x"):
    case sym("ldrsb-rx"):
    case sym("ldrsh-x"):
    case sym("ldursh-x"):
    case sym("ldrsh-rx"):
    case sym("ldrsw-x"):
    case sym("ldursw-x"):
    case sym("ldrsw-rx"):
    {
      return true;
    }
    default:
    {
      return null;
    }
  }
}

/** Look up 29-bit live-in mask for branch target `tgt` (treating noreturn traps with `trap-live` and unknown labels conservatively). */
// local
function xaBeA64PostTgtLin(tgt: unknown, lblM: unknown, lin: unknown, trapLive: unknown): unknown {
  const tbid = (lblM.get(tgt) ?? null);
  if ((!(tbid === null))) {
    if (mapp(lin)) {
      const v = (lin.get(tbid) ?? null);
      if ((v === null)) {
        return 0n;
      } else {
        return v;
      }
    } else if (((tbid >= 0n) && (tbid < al_len(lin)))) {
      const v = al_vec_ref(lin, tbid);
      if ((v < 0n)) {
        return 0n;
      } else {
        return v;
      }
    } else {
      return 0n;
    }
  } else if (al_truthy(xaBeA64PeepNoreturnTrapP(tgt))) {
    return trapLive;
  } else {
    return 536870911n;
  }
}

/** Rewrite one basic block's trailing `cset; cbz/cbnz` or `and-bm(1-bit); cbz/cbnz` when the temp reg is dead in `lout`. */
// local
function xaBeA64PostRwBlkTail(revIns: unknown, lout: unknown): unknown {
  if ((!(pairp(revIns) && pairp(tail(revIns))))) {
    return cons(null, revIns);
  } else {
    const br = head(revIns);
    const bop = head(br);
    const prev = head(tail(revIns));
    const pop = head(prev);
    if ((!(al_eq(bop, sym("cbz")) || al_eq(bop, sym("cbnz"))))) {
      return cons(null, revIns);
    } else {
      const r = nth(1n, br);
      const tgt = nth(2n, br);
      const deadP = (al_bool((r >= 0n)) && (al_bool((r <= 28n)) && al_bool(((lout & xaBeA64PeepGbit(r)) === 0n))));
      if ((al_truthy(deadP) &&
        al_eq(pop, sym("cset")) &&
        al_equal(nth(1n, prev), r) &&
        (xaBeA64CcCode(nth(2n, prev)) < 14n))) {
        const cc = (al_eq(bop, sym("cbz")) ? xaBeA64InvertCc(nth(2n, prev)) : nth(2n, prev));
        return cons(true, cons([sym("bcond"), cc, tgt], tail(tail(revIns))));
      } else if ((al_truthy(deadP) &&
        al_eq(pop, sym("and-bm")) &&
        al_equal(nth(1n, prev), r) &&
        al_equal(nth(4n, prev), 0n) &&
        (nth(2n, prev) < 31n))) {
        const bit = (al_wrap((64n - nth(3n, prev))) & 63n);
        return cons(
          true,
          cons(
            [(al_eq(bop, sym("cbz")) ? sym("tbz") : sym("tbnz")), nth(2n, prev), bit, tgt],
            tail(tail(revIns))
          )
        );
      } else {
        return cons(null, revIns);
      }
    }
  }
}

/**
 * Validate and unscale one block's forward instruction list for `r` (replacing `8*k` compares/cmn/masks/bit-tests with `k`).
 * Returns `(status . new-fwd)` where `status` is `'done` (r killed/dead), `'cont` (need fallthrough), or `'fail`.
 */
// local
function xaBeA64PostUnscaleInsns(xs: unknown, r: unknown, rbit: unknown, lout: unknown, lblM: unknown, lin: unknown, trapLive: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return cons((((lout & rbit) === 0n) ? sym("done") : sym("cont")), reverse(acc));
  } else {
    const ins = head(xs);
    const rest = tail(xs);
    const op = head(ins);
    if (((al_eq(op, sym("cmp-i")) || al_eq(op, sym("cmn-i"))) &&
      al_equal(nth(1n, ins), r) &&
      ((nth(2n, ins) & 7n) === 0n))) {
      return xaBeA64PostUnscaleInsns(rest, r, rbit, lout, lblM, lin, trapLive, cons([op, r, (nth(2n, ins) >> 3n)], acc));
    } else if ((al_eq(op, sym("and-bm")) &&
      al_equal(nth(1n, ins), r) &&
      al_equal(nth(2n, ins), r) &&
      (nth(3n, ins) >= 2n) &&
      (nth(3n, ins) <= 61n) &&
      (nth(4n, ins) < al_wrap((nth(3n, ins) - 1n))))) {
      const nr = ((nth(3n, ins) === 61n) ? 0n : al_wrap((nth(3n, ins) + 3n)));
      return xaBeA64PostUnscaleInsns(rest, r, rbit, lout, lblM, lin, trapLive, cons([sym("and-bm"), r, r, nr, nth(4n, ins)], acc));
    } else if ((al_eq(op, sym("tst-bm")) &&
      al_equal(nth(1n, ins), r) &&
      (nth(2n, ins) >= 2n) &&
      (nth(2n, ins) <= 61n) &&
      (nth(3n, ins) < al_wrap((nth(2n, ins) - 1n))))) {
      const nr = ((nth(2n, ins) === 61n) ? 0n : al_wrap((nth(2n, ins) + 3n)));
      return xaBeA64PostUnscaleInsns(rest, r, rbit, lout, lblM, lin, trapLive, cons([sym("tst-bm"), r, nr, nth(3n, ins)], acc));
    } else if ((al_eq(op, sym("sub-i")) &&
      al_equal(nth(1n, ins), 16n) &&
      al_equal(nth(2n, ins), r) &&
      (!(r === 16n)) &&
      ((nth(3n, ins) & 7n) === 0n) &&
      pairp(rest) &&
      al_eq(head(head(rest)), sym("cmp-i")) &&
      al_equal(nth(1n, head(rest)), 16n) &&
      ((nth(2n, head(rest)) & 7n) === 0n) &&
      pairp(tail(rest)) &&
      al_eq(head(head(tail(rest))), sym("bcond")) &&
      (tail(tail(rest)) === null) &&
      ((lout & 65536n) === 0n) &&
      ((xaBeA64PostTgtLin(nth(2n, head(tail(rest))), lblM, lin, trapLive) & rbit) === 0n))) {
      const c2 = head(rest);
      const b2 = head(tail(rest));
      return xaBeA64PostUnscaleInsns(null, r, rbit, lout, lblM, lin, trapLive, cons(
        b2,
        cons(
          [sym("cmp-i"), 16n, (nth(2n, c2) >> 3n)],
          cons([sym("sub-i"), 16n, r, (nth(3n, ins) >> 3n)], acc)
        )
      ));
    } else if ((al_eq(op, sym("orr-bm")) &&
      al_equal(nth(1n, ins), 16n) &&
      al_equal(nth(2n, ins), r) &&
      (!(r === 16n)) &&
      (nth(3n, ins) >= 2n) &&
      (nth(3n, ins) <= 61n) &&
      (nth(4n, ins) < al_wrap((nth(3n, ins) - 1n))) &&
      pairp(rest) &&
      al_eq(head(head(rest)), sym("cmp-i")) &&
      al_equal(nth(1n, head(rest)), 16n) &&
      ((nth(2n, head(rest)) & 7n) === 0n) &&
      pairp(tail(rest)) &&
      al_eq(head(head(tail(rest))), sym("bcond")) &&
      (tail(tail(rest)) === null) &&
      ((lout & 65536n) === 0n) &&
      ((xaBeA64PostTgtLin(nth(2n, head(tail(rest))), lblM, lin, trapLive) & rbit) === 0n))) {
      const nr = ((nth(3n, ins) === 61n) ? 0n : al_wrap((nth(3n, ins) + 3n)));
      const c2 = head(rest);
      const b2 = head(tail(rest));
      return xaBeA64PostUnscaleInsns(null, r, rbit, lout, lblM, lin, trapLive, cons(
        b2,
        cons([sym("cmp-i"), 16n, (nth(2n, c2) >> 3n)], cons([sym("orr-bm"), 16n, r, nr, nth(4n, ins)], acc))
      ));
    } else if (((al_eq(op, sym("cbz")) || al_eq(op, sym("cbnz"))) && al_equal(nth(1n, ins), r))) {
      if (((xaBeA64PostTgtLin(nth(2n, ins), lblM, lin, trapLive) & rbit) === 0n)) {
        return xaBeA64PostUnscaleInsns(rest, r, rbit, lout, lblM, lin, trapLive, cons(ins, acc));
      } else {
        return cons(sym("fail"), null);
      }
    } else if (((al_eq(op, sym("tbz")) || al_eq(op, sym("tbnz"))) &&
      al_equal(nth(1n, ins), r) &&
      (nth(2n, ins) >= 3n))) {
      if (((xaBeA64PostTgtLin(nth(3n, ins), lblM, lin, trapLive) & rbit) === 0n)) {
        return xaBeA64PostUnscaleInsns(rest, r, rbit, lout, lblM, lin, trapLive, cons([op, r, al_wrap((nth(2n, ins) - 3n)), nth(3n, ins)], acc));
      } else {
        return cons(sym("fail"), null);
      }
    } else if (al_truthy(xaBeA64PeepKillsGprP(ins, r))) {
      return cons(sym("done"), xaAppendFast(reverse(acc), xs));
    } else if (((al_eq(op, sym("bcond")) ||
        al_eq(op, sym("cbz")) ||
        al_eq(op, sym("cbnz")) ||
        al_eq(op, sym("tbz")) ||
        al_eq(op, sym("tbnz"))) &&
      al_truthy((() => {
        const tgt = xaBeA64PeepBrTgt(ins);
        return (
          al_bool(((xaBeA64PostTgtLin(tgt, lblM, lin, trapLive) & rbit) === 0n)) &&
          (al_eq(op, sym("bcond")) || al_bool((!(al_equal(nth(1n, ins), r)))))
        );
      })()))) {
      return xaBeA64PostUnscaleInsns(rest, r, rbit, lout, lblM, lin, trapLive, cons(ins, acc));
    } else if (al_truthy(xaBeA64PeepNotReadsGprP(ins, r))) {
      return xaBeA64PostUnscaleInsns(rest, r, rbit, lout, lblM, lin, trapLive, cons(ins, acc));
    } else {
      return cons(sym("fail"), null);
    }
  }
}

/** True when block `fwd` has no referenced or non-local label at entry (pure fallthrough from predecessor). */
// local
function xaBeA64PostPureFtP(fwd: unknown, refM: unknown): unknown {
  if ((fwd === null)) {
    return true;
  } else if (al_eq(head(head(fwd)), sym("lbl"))) {
    const l = nth(1n, head(fwd));
    return (
      al_truthy(xaBeA64PeepLocalLblP(l))
        ? ((!refM.has(l)) ? xaBeA64PostPureFtP(tail(fwd), refM) : null)
        : null
    );
  } else {
    return true;
  }
}

/** Extend unscaled narrow-load compare validation across up to `fuel` pure-fallthrough successor blocks. */
// local
function xaBeA64PostUnscaleChain(rem: unknown, r: unknown, rbit: unknown, lblM: unknown, lin: unknown, refM: unknown, trapLive: unknown, fuel: unknown, outBlks: unknown): unknown {
  if (((rem === null) || (fuel <= 0n))) {
    return null;
  } else {
    const blk = head(rem);
    const bid = nth(0n, blk);
    const fwd = reverse(nth(1n, blk));
    const lout = xaBeA64PeepBlkLiveOut(
      nth(4n, blk),
      nth(5n, blk),
      nth(6n, blk),
      al_wrap((bid + 1n)),
      lblM,
      lin,
      trapLive,
      null
    );
    if ((!(al_truthy(xaBeA64PostPureFtP(fwd, refM))))) {
      return null;
    } else {
      const res = xaBeA64PostUnscaleInsns(fwd, r, rbit, lout, lblM, lin, trapLive, null);
      if (al_eq(head(res), sym("done"))) {
        return cons(reverse(cons(tail(res), outBlks)), tail(rem));
      } else if ((al_eq(head(res), sym("cont")) && al_truthy(nth(6n, blk)))) {
        return xaBeA64PostUnscaleChain(tail(rem), r, rbit, lblM, lin, refM, trapLive, al_wrap((fuel - 1n)), cons(tail(res), outBlks));
      } else {
        return null;
      }
    }
  }
}

/** Find `(narrow-load r ...); (ubfm r r 61 60)` inside `fwd`, returning `(pref-rev r . tail)` or nil. */
// local
function xaBeA64PostFindZldLsl3(fwd: unknown, prefRev: unknown): unknown {
  if (((fwd === null) || (tail(fwd) === null))) {
    return null;
  } else {
    const i0 = head(fwd);
    const i1 = head(tail(fwd));
    if ((al_truthy(xaBeA64PostNarrowLdP(head(i0))) &&
      al_eq(head(i1), sym("ubfm")) &&
      al_truthy((() => {
        const r = nth(1n, i0);
        return (
          al_bool((r >= 0n)) &&
          (
            al_bool((r <= 28n)) &&
            (
              al_equal(nth(1n, i1), r) &&
              (al_equal(nth(2n, i1), r) && (al_equal(nth(3n, i1), 61n) && al_equal(nth(4n, i1), 60n)))
            )
          )
        );
      })()))) {
      return cons(cons(i0, prefRev), cons(nth(1n, i0), tail(tail(fwd))));
    } else {
      return xaBeA64PostFindZldLsl3(tail(fwd), cons(i0, prefRev));
    }
  }
}

/** Flatten a list of forward instruction lists onto `acc` (reversed). */
// local
function xaBeA64PostFlatBlks(lists: unknown, acc: unknown): unknown {
  if ((lists === null)) {
    return acc;
  } else {
    return xaBeA64PostFlatBlks(tail(lists), xaRevPrepend(head(lists), acc));
  }
}

/**
 * Walk forward basic blocks, applying exact-liveness `cset + and-r/orr-r`, `cset/and-bit + cbz`,
 * `cset + tst-r + bcond -> ccmp-i`, and narrow-load `lsl #3` compare/mask unscaling.
 */
// local
function xaBeA64PostLiveWalk(blks: unknown, lblM: unknown, lin: unknown, refM: unknown, flagM: unknown, b1M: unknown, tcM: unknown, trapLive: unknown, acc: unknown, chg: unknown): unknown {
  if ((blks === null)) {
    return cons(chg, reverse(acc));
  } else {
    const blk = head(blks);
    const bid = nth(0n, blk);
    const lout = xaBeA64PeepBlkLiveOut(
      nth(4n, blk),
      nth(5n, blk),
      nth(6n, blk),
      al_wrap((bid + 1n)),
      lblM,
      lin,
      trapLive,
      null
    );
    const b1In = (
      (b1M === null)
        ? 0n
        : (() => {
          const v = (b1M.get(bid) ?? null);
          if ((v === null)) {
            return 0n;
          } else {
            return v;
          }
        })()
    );
    const nextFwd = ((al_truthy(nth(6n, blk)) && pairp(tail(blks))) ? reverse(nth(1n, head(tail(blks)))) : null);
    const tr = xaBeA64PostRwBlkTailEx(nth(1n, blk), lout, b1In, nextFwd, flagM, tcM);
    const chg1 = (al_truthy(chg) ? chg : head(tr));
    const fwd = reverse(tail(tr));
    const zf = xaBeA64PostFindZldLsl3(fwd, null);
    if ((zf === null)) {
      return xaBeA64PostLiveWalk(tail(blks), lblM, lin, refM, flagM, b1M, tcM, trapLive, xaRevPrepend(fwd, acc), chg1);
    } else {
      const prefRev = head(zf);
      const r = head(tail(zf));
      const tail_2 = tail(tail(zf));
      const rbit = xaBeA64PeepGbit(r);
      const r0 = xaBeA64PostUnscaleInsns(tail_2, r, rbit, lout, lblM, lin, trapLive, null);
      if (al_eq(head(r0), sym("done"))) {
        const nfwd = xaAppendFast(reverse(prefRev), tail(r0));
        return xaBeA64PostLiveWalk(tail(blks), lblM, lin, refM, flagM, b1M, tcM, trapLive, xaRevPrepend(nfwd, acc), true);
      } else if ((al_eq(head(r0), sym("cont")) && al_truthy(nth(6n, blk)))) {
        const ch = xaBeA64PostUnscaleChain(tail(blks), r, rbit, lblM, lin, refM, trapLive, 16n, null);
        if ((ch === null)) {
          return xaBeA64PostLiveWalk(tail(blks), lblM, lin, refM, flagM, b1M, tcM, trapLive, xaRevPrepend(fwd, acc), chg1);
        } else {
          const nfwd0 = xaAppendFast(reverse(prefRev), tail(r0));
          const acc1 = xaBeA64PostFlatBlks(head(ch), xaRevPrepend(nfwd0, acc));
          return xaBeA64PostLiveWalk(tail(ch), lblM, lin, refM, flagM, b1M, tcM, trapLive, acc1, true);
        }
      } else {
        return xaBeA64PostLiveWalk(tail(blks), lblM, lin, refM, flagM, b1M, tcM, trapLive, xaRevPrepend(fwd, acc), chg1);
      }
    }
  }
}

/** True when `op` is a reg-indexed load/store whose base register is operand 2 (`(op rt base idx ...)`). */
// local
function xaBeA64PostIdxMemP(op: unknown): unknown {
  switch (op) {
    case sym("ldr-rb"):
    case sym("ldrsb-rx"):
    case sym("ldr-rh"):
    case sym("ldrsh-rx"):
    case sym("ldr-rw"):
    case sym("ldrsw-rx"):
    case sym("ldr-rx"):
    case sym("str-rb"):
    case sym("str-rh"):
    case sym("str-rw"):
    case sym("str-rx"):
    case sym("ldr-rd"):
    case sym("ldr-rs"):
    case sym("ldr-rq"):
    case sym("str-rd"):
    case sym("str-rs"):
    case sym("str-rq"):
    {
      return true;
    }
    default:
    {
      return null;
    }
  }
}

/** True when `(add-i 16 base disp)` + `i1` is an atomic `x16` base-displacement indexed load/store pair. */
// local
function xaBeA64PostAdd16PairP(i0: unknown, i1: unknown): unknown {
  return (
    al_eq(head(i0), sym("add-i"))
      ? (
        al_equal(nth(1n, i0), 16n)
          ? (
            al_truthy((() => {
              const b = nth(2n, i0);
              const disp = nth(3n, i0);
              return (
                al_bool((b >= 0n)) &&
                (
                  al_bool((b <= 28n)) &&
                  (al_bool((!(b === 16n))) && (al_bool((disp >= 1n)) && al_bool((disp <= 4095n))))
                )
              );
            })())
              ? (
                al_truthy(xaBeA64PostIdxMemP(head(i1)))
                  ? (
                    al_equal(nth(2n, i1), 16n) &&
                    (
                      al_bool((!(al_equal(nth(3n, i1), 16n)))) &&
                      (
                        al_bool((!(al_truthy((() => {
                          switch (head(i1)) {
                            case sym("str-rb"):
                            case sym("str-rh"):
                            case sym("str-rw"):
                            case sym("str-rx"):
                            {
                              return true;
                            }
                            default:
                            {
                              return null;
                            }
                          }
                        })())))) ||
                        al_bool((!(al_equal(nth(1n, i1), 16n))))
                      )
                    )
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

/** Return the first local label at the start of a block's forward instructions `fwd`, or nil. */
// local
function xaBeA64PostBlkEntryLbl(fwd: unknown): unknown {
  if ((pairp(fwd) &&
    al_eq(head(head(fwd)), sym("lbl")) &&
    al_truthy(xaBeA64PeepLocalLblP(nth(1n, head(fwd)))))) {
    return nth(1n, head(fwd));
  } else {
    return null;
  }
}

/** Find the largest block id `>= bid-h` in `bvec[i..n)` that branches to `lh`, or -1. */
// local
function xaBeA64PostFindMaxBack(bvec: unknown, i: unknown, n: unknown, lh: unknown, best: unknown): unknown {
  if ((i >= n)) {
    return best;
  } else {
    const succs = nth(4n, al_vec_ref(bvec, i));
    const nb = ((pairp(succs) && al_equal(head(succs), lh)) ? i : best);
    return xaBeA64PostFindMaxBack(bvec, al_wrap((i + 1n)), n, lh, nb);
  }
}

/** True when no block outside `[lo .. hi]` has a branch targeting block `target-bid`. */
// local
function xaBeA64PostOnlyInRangeP(bvec: unknown, i: unknown, n: unknown, lo: unknown, hi: unknown, targetBid: unknown, lblM: unknown): unknown {
  if ((i >= n)) {
    return true;
  } else if (((i >= lo) && (i <= hi))) {
    return xaBeA64PostOnlyInRangeP(bvec, al_wrap((i + 1n)), n, lo, hi, targetBid, lblM);
  } else {
    const succs = nth(4n, al_vec_ref(bvec, i));
    const sl = (pairp(succs) ? head(succs) : null);
    const tb = ((sl === null) ? null : (lblM.get(sl) ?? null));
    if (((!(tb === null)) && (tb === targetBid))) {
      return null;
    } else {
      return xaBeA64PostOnlyInRangeP(bvec, al_wrap((i + 1n)), n, lo, hi, targetBid, lblM);
    }
  }
}

/**
 * Collect out-of-line cold loop-wrap blocks `k > hi` (no fallthrough entry, only entered from `[lo .. hi]`, e.g. negative-index
 * checks) jumping back into `[lo .. hi]`; returns `(ok . cold-bids)` or `(nil . nil)` if any true external entry exists.
 */
// local
function xaBeA64PostCheckExtEntries(bvec: unknown, i: unknown, n: unknown, lo: unknown, hi: unknown, lblM: unknown, coldAcc: unknown): unknown {
  if ((i >= n)) {
    return cons(true, coldAcc);
  } else if (((i >= lo) && (i <= hi))) {
    return xaBeA64PostCheckExtEntries(bvec, al_wrap((i + 1n)), n, lo, hi, lblM, coldAcc);
  } else {
    const succs = nth(4n, al_vec_ref(bvec, i));
    const sl = (pairp(succs) ? head(succs) : null);
    const tb = ((sl === null) ? null : (lblM.get(sl) ?? null));
    if (((!(tb === null)) && (tb >= lo) && (tb <= hi))) {
      if (((i > hi) &&
        (!(al_truthy(nth(6n, al_vec_ref(bvec, al_wrap((i - 1n))))))) &&
        al_truthy(xaBeA64PostOnlyInRangeP(bvec, 0n, n, lo, hi, i, lblM)))) {
        return xaBeA64PostCheckExtEntries(bvec, al_wrap((i + 1n)), n, lo, hi, lblM, cons(i, coldAcc));
      } else {
        return cons(null, null);
      }
    } else {
      return xaBeA64PostCheckExtEntries(bvec, al_wrap((i + 1n)), n, lo, hi, lblM, coldAcc);
    }
  }
}

/** Merge call-freedom and touch/write/exit-live masks of out-of-line cold wrap blocks `cold-bids` into loop summary `sum`. */
// local
function xaBeA64PostMergeColdWrap(bvec: unknown, coldBids: unknown, lo: unknown, hi: unknown, lblM: unknown, lin: unknown, trapLive: unknown, touch: unknown, write: unknown, exLive: unknown): unknown {
  if ((coldBids === null)) {
    return [true, touch, write, exLive];
  } else {
    const bid = head(coldBids);
    const blk = al_vec_ref(bvec, bid);
    const im = xaBeA64PostLoopInsMasks(nth(1n, blk), touch, write);
    if ((!(al_truthy(nth(0n, im))))) {
      return [null, 0n, 0n, 0n];
    } else {
      const el1 = (
        al_truthy(nth(6n, blk))
          ? (exLive | (() => {
            const nb = al_wrap((bid + 1n));
            if (mapp(lin)) {
              const v = (lin.get(nb) ?? null);
              if ((v === null)) {
                return 0n;
              } else {
                return v;
              }
            } else if (((nb >= 0n) && (nb < al_len(lin)))) {
              const v = al_vec_ref(lin, nb);
              if ((v < 0n)) {
                return 0n;
              } else {
                return v;
              }
            } else {
              return 0n;
            }
          })())
          : exLive
      );
      return xaBeA64PostMergeColdWrap(bvec, tail(coldBids), lo, hi, lblM, lin, trapLive, nth(1n, im), nth(2n, im), (el1 | nth(5n, blk)));
    }
  }
}

/** Scan instructions of one loop block for call-freedom and accumulate `(ok touch write)` masks. */
// local
function xaBeA64PostLoopInsMasks(insns: unknown, touch: unknown, write: unknown): unknown {
  if ((insns === null)) {
    return [true, touch, write];
  } else {
    const ins = head(insns);
    const op = head(ins);
    if ((al_eq(op, sym("bl")) ||
      al_eq(op, sym("blr")) ||
      al_eq(op, sym("br")) ||
      al_eq(op, sym("svc")) ||
      al_eq(op, sym("b-far")))) {
      return [null, 0n, 0n];
    } else {
      const ud = xaBeA64PeepLiveUd(ins, 477630463n, 477626369n, null);
      const u = (ud & 536870911n);
      const d = ((ud >> 29n) & 536870911n);
      return xaBeA64PostLoopInsMasks(tail(insns), (touch | (u | d)), (write | d));
    }
  }
}

/** Scan loop blocks `[i .. hi]` for call-freedom, reg touch/write masks, and exit live-in mask. */
// local
function xaBeA64PostLoopSummary(bvec: unknown, i: unknown, hi: unknown, lo: unknown, lblM: unknown, lin: unknown, trapLive: unknown, touch: unknown, write: unknown, exLive: unknown): unknown {
  if ((i > hi)) {
    return [true, touch, write, exLive];
  } else {
    const blk = al_vec_ref(bvec, i);
    const im = xaBeA64PostLoopInsMasks(nth(1n, blk), touch, write);
    if ((!(al_truthy(nth(0n, im))))) {
      return [null, 0n, 0n, 0n];
    } else {
      const succs = nth(4n, blk);
      const sl = (pairp(succs) ? head(succs) : null);
      const tb = ((sl === null) ? null : (lblM.get(sl) ?? null));
      const el1 = ((sl === null) ? exLive : (((!(tb === null)) && (tb >= lo) && (tb <= hi)) ? exLive : (exLive | xaBeA64PostTgtLin(sl, lblM, lin, trapLive))));
      const el2 = (
        ((i === hi) && al_truthy(nth(6n, blk)))
          ? (el1 | (() => {
            const nb = al_wrap((hi + 1n));
            if (mapp(lin)) {
              const v = (lin.get(nb) ?? null);
              if ((v === null)) {
                return 0n;
              } else {
                return v;
              }
            } else if (((nb >= 0n) && (nb < al_len(lin)))) {
              const v = al_vec_ref(lin, nb);
              if ((v < 0n)) {
                return 0n;
              } else {
                return v;
              }
            } else {
              return 0n;
            }
          })())
          : (el1 | nth(5n, blk))
      );
      return xaBeA64PostLoopSummary(bvec, al_wrap((i + 1n)), hi, lo, lblM, lin, trapLive, nth(1n, im), nth(2n, im), el2);
    }
  }
}

/** Build list of free caller-saved scratch registers in `{15..8}` absent from `busy`. */
// local
function xaBeA64PostFreeRegs(r: unknown, busy: unknown, acc: unknown): unknown {
  if ((r > 15n)) {
    return acc;
  } else {
    return xaBeA64PostFreeRegs(al_wrap((r + 1n)), busy, (((busy & al_wrap((1n << (r & 63n)))) === 0n) ? cons(r, acc) : acc));
  }
}

/** Prove `x16` is dead across the remainder of a basic block `tail` given exact block live-out `lout`. */
export function xaBeA64PostX16DeadBlkP(tail_2: unknown, lout: unknown): unknown {
  if ((tail_2 === null)) {
    return al_bool(((lout & 65536n) === 0n));
  } else {
    const ins = head(tail_2);
    const op = head(ins);
    if (al_truthy(xaBeA64PeepKillsGprP(ins, 16n))) {
      return true;
    } else if ((al_eq(op, sym("b")) ||
      al_eq(op, sym("bcond")) ||
      al_eq(op, sym("ret")) ||
      al_eq(op, sym("brk")))) {
      return xaBeA64PostX16DeadBlkP(tail(tail_2), lout);
    } else if ((al_eq(op, sym("cbz")) ||
      al_eq(op, sym("cbnz")) ||
      al_eq(op, sym("tbz")) ||
      al_eq(op, sym("tbnz")))) {
      if (al_equal(nth(1n, ins), 16n)) {
        return null;
      } else {
        return xaBeA64PostX16DeadBlkP(tail(tail_2), lout);
      }
    } else if (al_truthy(xaBeA64PeepNotReadsGprP(ins, 16n))) {
      return xaBeA64PostX16DeadBlkP(tail(tail_2), lout);
    } else {
      return null;
    }
  }
}

/** Collect loop-invariant `(base . disp)` pairs inside `fwd` eligible for hoisting into `free-rs`. */
// local
function xaBeA64PostCollectA16(fwd: unknown, lout: unknown, lwrite: unknown, freeRs: unknown, pm: unknown, hoists: unknown): unknown {
  if (((fwd === null) || (tail(fwd) === null) || (freeRs === null))) {
    return [pm, hoists, freeRs];
  } else {
    const i0 = head(fwd);
    const i1 = head(tail(fwd));
    const tail_2 = tail(tail(fwd));
    if ((al_truthy(xaBeA64PostAdd16PairP(i0, i1)) &&
      al_truthy((() => {
        const b = nth(2n, i0);
        return al_bool(((lwrite & al_wrap((1n << (b & 63n)))) === 0n));
      })()) &&
      al_truthy(xaBeA64PostX16DeadBlkP(tail_2, lout)))) {
      const key = cons(nth(2n, i0), nth(3n, i0));
      if (pm.has(key)) {
        return xaBeA64PostCollectA16(tail_2, lout, lwrite, freeRs, pm, hoists);
      } else {
        const rf = head(freeRs);
        return xaBeA64PostCollectA16(tail_2, lout, lwrite, tail(freeRs), mapPut(pm, key, rf), cons([sym("add-i"), rf, nth(2n, i0), nth(3n, i0)], hoists));
      }
    } else {
      return xaBeA64PostCollectA16(tail(fwd), lout, lwrite, freeRs, pm, hoists);
    }
  }
}

/** Collect hoistable `(base . disp)` pairs across loop blocks `[i .. hi]`. */
// local
function xaBeA64PostCollectLoopA16(bvec: unknown, i: unknown, hi: unknown, lblM: unknown, lin: unknown, trapLive: unknown, lwrite: unknown, freeRs: unknown, pm: unknown, hoists: unknown): unknown {
  if (((i > hi) || (freeRs === null))) {
    return cons(pm, reverse(hoists));
  } else {
    const blk = al_vec_ref(bvec, i);
    const lout = xaBeA64PeepBlkLiveOut(
      nth(4n, blk),
      nth(5n, blk),
      nth(6n, blk),
      al_wrap((i + 1n)),
      lblM,
      lin,
      trapLive,
      null
    );
    const r = xaBeA64PostCollectA16(reverse(nth(1n, blk)), lout, lwrite, freeRs, pm, hoists);
    return xaBeA64PostCollectLoopA16(bvec, al_wrap((i + 1n)), hi, lblM, lin, trapLive, lwrite, nth(2n, r), nth(0n, r), nth(1n, r));
  }
}

/**
 * Rewrite hoisted `(add-i 16 base disp); (op rt 16 idx ...)` pairs in `fwd` to `(op rt rf idx ...)`,
 * verifying `x16` is dead after each individual rewritten site so live `x16` consumers are never broken.
 */
// local
function xaBeA64PostRwA16(fwd: unknown, lout: unknown, pm: unknown, acc: unknown): unknown {
  if ((fwd === null)) {
    return reverse(acc);
  } else if ((tail(fwd) === null)) {
    return reverse(cons(head(fwd), acc));
  } else {
    const i0 = head(fwd);
    const i1 = head(tail(fwd));
    const tail_2 = tail(tail(fwd));
    if ((al_truthy(xaBeA64PostAdd16PairP(i0, i1)) && al_truthy(xaBeA64PostX16DeadBlkP(tail_2, lout)))) {
      const rf = (pm.get(cons(nth(2n, i0), nth(3n, i0))) ?? null);
      if ((rf === null)) {
        return xaBeA64PostRwA16(tail(fwd), lout, pm, cons(i0, acc));
      } else {
        const ni1 = cons(head(i1), cons(nth(1n, i1), cons(rf, tail(tail(tail(i1))))));
        return xaBeA64PostRwA16(tail_2, lout, pm, cons(ni1, acc));
      }
    } else {
      return xaBeA64PostRwA16(tail(fwd), lout, pm, cons(i0, acc));
    }
  }
}

/** Emit rewritten loop blocks `[i .. hi]` onto reversed `acc`, passing each block's exact `lout` for per-site `x16` safety. */
// local
function xaBeA64PostEmitHoistedLoop(bvec: unknown, i: unknown, hi: unknown, lblM: unknown, lin: unknown, trapLive: unknown, pm: unknown, acc: unknown): unknown {
  if ((i > hi)) {
    return acc;
  } else {
    const blk = al_vec_ref(bvec, i);
    const lout = xaBeA64PeepBlkLiveOut(
      nth(4n, blk),
      nth(5n, blk),
      nth(6n, blk),
      al_wrap((i + 1n)),
      lblM,
      lin,
      trapLive,
      null
    );
    const nfwd = xaBeA64PostRwA16(reverse(nth(1n, blk)), lout, pm, null);
    return xaBeA64PostEmitHoistedLoop(bvec, al_wrap((i + 1n)), hi, lblM, lin, trapLive, pm, xaRevPrepend(nfwd, acc));
  }
}

/**
 * Walk block vector `bvec[i..n)`, hoisting loop-invariant `(add-i 16 base disp)` out of call-free single-entry loops
 * into dead caller-saved registers `x8..x15` right before the loop header label (0 privileged AIR ops, 100% GC-safe).
 */
// local
function xaBeA64PostHoistLoopWalk(bvec: unknown, i: unknown, n: unknown, lblM: unknown, lin: unknown, trapLive: unknown, acc: unknown, chg: unknown): unknown {
  if ((i >= n)) {
    return cons(chg, reverse(acc));
  } else {
    const blk = al_vec_ref(bvec, i);
    const fwd = reverse(nth(1n, blk));
    const lh = (
      ((i > 0n) && al_truthy(nth(6n, al_vec_ref(bvec, al_wrap((i - 1n))))))
        ? xaBeA64PostBlkEntryLbl(fwd)
        : null
    );
    const hi = ((lh === null) ? -1n : xaBeA64PostFindMaxBack(bvec, i, n, lh, -1n));
    const ext = ((hi < i) ? cons(null, null) : xaBeA64PostCheckExtEntries(bvec, 0n, n, i, hi, lblM, null));
    if ((!al_truthy(head(ext)))) {
      return xaBeA64PostHoistLoopWalk(bvec, al_wrap((i + 1n)), n, lblM, lin, trapLive, xaRevPrepend(fwd, acc), chg);
    } else {
      const sum0 = xaBeA64PostLoopSummary(bvec, i, hi, i, lblM, lin, trapLive, 0n, 0n, 0n);
      const sum_2 = (
        al_truthy(nth(0n, sum0))
          ? xaBeA64PostMergeColdWrap(bvec, tail(ext), i, hi, lblM, lin, trapLive, nth(1n, sum0), nth(2n, sum0), nth(3n, sum0))
          : sum0
      );
      const freeRs = (
        al_truthy(nth(0n, sum_2))
          ? xaBeA64PostFreeRegs(8n, (nth(1n, sum_2) | nth(3n, sum_2)), null)
          : null
      );
      if ((freeRs === null)) {
        return xaBeA64PostHoistLoopWalk(bvec, al_wrap((i + 1n)), n, lblM, lin, trapLive, xaRevPrepend(fwd, acc), chg);
      } else {
        const hc = xaBeA64PostCollectLoopA16(bvec, i, hi, lblM, lin, trapLive, nth(2n, sum_2), freeRs, new Map(), null);
        const pm = head(hc);
        const hoists = tail(hc);
        if ((hoists === null)) {
          return xaBeA64PostHoistLoopWalk(bvec, al_wrap((i + 1n)), n, lblM, lin, trapLive, xaRevPrepend(fwd, acc), chg);
        } else {
          const acc1 = xaBeA64PostEmitHoistedLoop(bvec, i, hi, lblM, lin, trapLive, pm, xaRevPrepend(hoists, acc));
          return xaBeA64PostHoistLoopWalk(bvec, al_wrap((hi + 1n)), n, lblM, lin, trapLive, acc1, true);
        }
      }
    }
  }
}

/** True when `xs` contains an indirect branch (`br`) or any non-local label after function entry (e.g. jump-table targets `xjtb_*`). */
// local
function xaBeA64PostUnsafeCfgP(xs: unknown, firstP: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else {
    const ins = head(xs);
    const op = head(ins);
    if (al_eq(op, sym("br"))) {
      return true;
    } else if ((al_eq(op, sym("lbl")) &&
      (!al_truthy(firstP)) &&
      (!(al_truthy(xaBeA64PeepLocalLblP(nth(1n, ins))))))) {
      return true;
    } else {
      return xaBeA64PostUnsafeCfgP(tail(xs), null);
    }
  }
}

/** True when `xs` holds a `cbz`/`cbnz` on `r` within `fuel` steps of a preceding `cset r` or 1-bit `and-bm r`. */
// local
function xaBeA64PostNearCbzP(xs: unknown, r: unknown, fuel: unknown): unknown {
  if (((xs === null) || (fuel <= 0n))) {
    return null;
  } else if (al_truthy((() => {
    const op = head(head(xs));
    return ((al_eq(op, sym("cbz")) || al_eq(op, sym("cbnz"))) && al_equal(nth(1n, head(xs)), r));
  })())) {
    return true;
  } else if (al_eq(head(head(xs)), sym("lbl"))) {
    return null;
  } else {
    return xaBeA64PostNearCbzP(tail(xs), r, al_wrap((fuel - 1n)));
  }
}

/**
 * Zero-alloc prescan for liveness-dependent post-RA rewrites (`cset`/`and-bm(1-bit)` before `cbz`/`cbnz`/`tst-r`/`and-r`/`orr-r`,
 * narrow-ld + `lsl #3`, or `add-i 16` + indexed mem).
 */
export function xaBeA64PeepHasPostLiveP(xs: unknown): unknown {
  if (((xs === null) || (tail(xs) === null))) {
    return null;
  } else if (al_truthy((() => {
    const i0 = head(xs);
    const i1 = head(tail(xs));
    return al_or(
      (
        (al_eq(head(i0), sym("cset")) || (al_eq(head(i0), sym("and-bm")) && al_equal(nth(4n, i0), 0n)))
          ? (
            (al_eq(head(i0), sym("cset")) &&
              (al_eq(head(i1), sym("tst-r")) ||
                al_eq(head(i1), sym("and-r")) ||
                al_eq(head(i1), sym("orr-r"))))
              ? true
              : xaBeA64PostNearCbzP(tail(xs), nth(1n, i0), 5n)
          )
          : null
      ),
      () => al_or(
        (
          al_truthy(xaBeA64PostNarrowLdP(head(i0)))
            ? (
              al_eq(head(i1), sym("ubfm")) &&
              (
                al_equal(nth(1n, i0), nth(1n, i1)) &&
                (
                  al_equal(nth(1n, i1), nth(2n, i1)) &&
                  (al_equal(nth(3n, i1), 61n) && al_equal(nth(4n, i1), 60n))
                )
              )
            )
            : null
        ),
        () => al_or(
          (
            (al_eq(head(i0), sym("ubfm")) || al_eq(head(i0), sym("sbfm")))
              ? (() => {
                switch (head(i1)) {
                  case sym("add-r"):
                  case sym("sub-r"):
                  case sym("and-r"):
                  case sym("orr-r"):
                  case sym("eor-r"):
                  case sym("cmp-r"):
                  case sym("tst-r"):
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
          ),
          () => xaBeA64PostAdd16PairP(i0, i1)
        )
      )
    );
  })())) {
    return true;
  } else {
    return xaBeA64PeepHasPostLiveP(tail(xs));
  }
}

/** True when `xs` contains at least one `(cset ...)` followed by `and-r`, `orr-r`, or `tst-r` (gate for cross-block `b1` solve). */
// local
function xaBeA64PostHasCsetB1P(xs: unknown): unknown {
  if (((xs === null) || (tail(xs) === null))) {
    return null;
  } else if ((al_eq(head(head(xs)), sym("cset")) &&
    al_truthy((() => {
      const op1 = head(head(tail(xs)));
      return (al_eq(op1, sym("and-r")) || (al_eq(op1, sym("orr-r")) || al_eq(op1, sym("tst-r"))));
    })()))) {
    return true;
  } else {
    return xaBeA64PostHasCsetB1P(tail(xs));
  }
}

/** Walk block vector `bvec[i..n)`, sharing `(add-i 16 idx 11)` across multi-array indexed vector ops per block. */
// local
function xaBeA64PostShareIdx11Walk(bvec: unknown, i: unknown, n: unknown, lblM: unknown, lin: unknown, trapLive: unknown, acc: unknown, chg: unknown): unknown {
  if ((i >= n)) {
    return cons(chg, reverse(acc));
  } else {
    const blk = al_vec_ref(bvec, i);
    const lout = xaBeA64PeepBlkLiveOut(
      nth(4n, blk),
      nth(5n, blk),
      nth(6n, blk),
      al_wrap((i + 1n)),
      lblM,
      lin,
      trapLive,
      null
    );
    const r = xaBeA64PostShareIdx11Blk(reverse(nth(1n, blk)), lout, null, null);
    return xaBeA64PostShareIdx11Walk(bvec, al_wrap((i + 1n)), n, lblM, lin, trapLive, xaRevPrepend(tail(r), acc), (al_truthy(chg) ? chg : head(r)));
  }
}

/** True when `xs` holds at least one `(add-i 16 _ 11)` instruction (fast zero-alloc gate for multi-array idx11 sharing). */
// local
function xaBeA64PostHasAdd11P(xs: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if ((al_eq(head(head(xs)), sym("add-i")) &&
    al_equal(nth(1n, head(xs)), 16n) &&
    al_equal(nth(3n, head(xs)), 11n))) {
    return true;
  } else {
    return xaBeA64PostHasAdd11P(tail(xs));
  }
}

/** Collect external `xfn_*` tail-call targets in `xs` into a conservative `call-use-m` (`x0..x11` live; `x12..x15` never AArch64 ABI args). */
// local
function xaBeA64PostTcUseMap(xs: unknown, m: unknown): unknown {
  if ((xs === null)) {
    return m;
  } else {
    const ins = head(xs);
    const op = head(ins);
    if ((al_eq(op, sym("b")) &&
      stringp(nth(1n, ins)) &&
      al_truthy(xaBeA64StrPfxP(nth(1n, ins), "xfn_")))) {
      return xaBeA64PostTcUseMap(tail(xs), mapPut(m, nth(1n, ins), 4095n));
    } else {
      return xaBeA64PostTcUseMap(tail(xs), m);
    }
  }
}

/**
 * Run GC-root-safe backward-liveness post-RA pass (skips functions with local `adr-lbl`, `br`, or non-entry non-local labels such as `xjtb_*`):
 * applies `cset`/`and-bit` fusion, `cset + tst-r -> ccmp-i`, narrow-load `lsl #3` unscaling, call-free loop `(add-i 16 base disp)` hoisting,
 * and multi-array `(add-i 16 idx 11)` intra-block sharing.
 */
export function xaBeA64PeepPostLiveEx(ir: unknown, refM: unknown, flagM: unknown): unknown {
  if (al_truthy(xaBeA64PostUnsafeCfgP(ir, true))) {
    return ir;
  } else {
    const tcM0 = xaBeA64PostTcUseMap(ir, new Map());
    const tcM = ((al_len(tcM0) > 0n) ? tcM0 : null);
    const sp = xaBeA64PeepSplitBlksEx(ir, 0n, null, null, null, 0n, 0n, 477630463n, 477626369n, tcM, true, null, new Map(), null);
    const revBlks = nth(0n, sp);
    const lblM = nth(1n, sp);
    const hasLadr = nth(2n, sp);
    if (al_truthy(hasLadr)) {
      return ir;
    } else {
      const lin = xaBeA64PeepLiveSolve(revBlks, lblM, new Map(), 477626369n, tcM, 32n);
      const fwdBlks = reverse(revBlks);
      const bv0 = xaAirListToVec(fwdBlks);
      const b1M = (
        al_truthy(xaBeA64PostHasCsetB1P(ir))
          ? xaBeA64PostB1Solve(bv0, lblM, mapPut(new Map(), 0n, 0n), 32n)
          : null
      );
      const res = xaBeA64PostLiveWalk(fwdBlks, lblM, lin, refM, flagM, b1M, tcM, 477626369n, null, null);
      const ir1 = (al_truthy(head(res)) ? tail(res) : ir);
      const bvec = (
        al_truthy(head(res))
          ? (() => {
            const sp2 = xaBeA64PeepSplitBlksEx(ir1, 0n, null, null, null, 0n, 0n, 477630463n, 477626369n, tcM, true, null, new Map(), null);
            if (al_truthy(nth(2n, sp2))) {
              return null;
            } else {
              return [
                xaAirListToVec(reverse(nth(0n, sp2))),
                nth(1n, sp2),
                xaBeA64PeepLiveSolve(nth(0n, sp2), nth(1n, sp2), new Map(), 477626369n, tcM, 32n)
              ];
            }
          })()
          : [bv0, lblM, lin]
      );
      if ((bvec === null)) {
        return ir1;
      } else {
        const hr = xaBeA64PostHoistLoopWalk(nth(0n, bvec), 0n, al_len(nth(0n, bvec)), nth(1n, bvec), nth(2n, bvec), 477626369n, null, null);
        const ir2 = (al_truthy(head(hr)) ? tail(hr) : ir1);
        if ((!al_truthy(xaBeA64PostHasAdd11P(ir2)))) {
          return ir2;
        } else {
          const bv2 = (
            al_truthy(head(hr))
              ? (() => {
                const sp3 = xaBeA64PeepSplitBlksEx(ir2, 0n, null, null, null, 0n, 0n, 477630463n, 477626369n, tcM, true, null, new Map(), null);
                if (al_truthy(nth(2n, sp3))) {
                  return null;
                } else {
                  return [
                    xaAirListToVec(reverse(nth(0n, sp3))),
                    nth(1n, sp3),
                    xaBeA64PeepLiveSolve(nth(0n, sp3), nth(1n, sp3), new Map(), 477626369n, tcM, 32n)
                  ];
                }
              })()
              : bvec
          );
          if ((bv2 === null)) {
            return ir2;
          } else {
            const sr = xaBeA64PostShareIdx11Walk(nth(0n, bv2), 0n, al_len(nth(0n, bv2)), nth(1n, bv2), nth(2n, bv2), 477626369n, null, null);
            if (al_truthy(head(sr))) {
              return tail(sr);
            } else {
              return ir2;
            }
          }
        }
      }
    }
  }
}

/** Backward-compatible wrapper around `xa-be-a64-peep-post-live-ex` with empty `flag-m`. */
export function xaBeA64PeepPostLive(ir: unknown, refM: unknown): unknown {
  return xaBeA64PeepPostLiveEx(ir, refM, null);
}

/** Save the 15 reentrant TC slots into `[x9 + (st-off - 288)]` for the shared `__xa_a64_tramp_tc_save` helper. */
// local
function xaBeA64TrampSaveTcX9(specs: unknown, acc: unknown): unknown {
  if ((specs === null)) {
    return cons([sym("ret")], acc);
  } else {
    const sp = head(specs);
    const tcOff = nth(0n, sp);
    const rel = al_wrap((nth(1n, sp) - 288n));
    const resetVal = nth(2n, sp);
    const a1 = xaBeA64EmitLoadOffOnto(sym("x"), 16n, 28n, tcOff, 17n, acc);
    const a2 = xaBeA64EmitStoreOffOnto(sym("x"), 16n, 9n, rel, 17n, a1);
    const a3 = (
      (resetVal === null)
        ? a2
        : xaBeA64EmitStoreOffOnto(sym("x"), 16n, 28n, tcOff, 17n, xaBeA64EmitImm64Onto(16n, resetVal, a2))
    );
    return xaBeA64TrampSaveTcX9(tail(specs), a3);
  }
}

/** Restore the 15 reentrant TC slots from `[x9 + (st-off - 288)]` for the shared `__xa_a64_tramp_tc_rest` helper. */
// local
function xaBeA64TrampRestTcX9(specs: unknown, acc: unknown): unknown {
  if ((specs === null)) {
    return cons([sym("ret")], acc);
  } else {
    const sp = head(specs);
    const tcOff = nth(0n, sp);
    const rel = al_wrap((nth(1n, sp) - 288n));
    const __th_1 = acc;
    const __th_2 = xaBeA64EmitLoadOffOnto(sym("x"), 16n, 9n, rel, 17n, __th_1);
    const __th_3 = xaBeA64EmitStoreOffOnto(sym("x"), 16n, 28n, tcOff, 17n, __th_2);
    return xaBeA64TrampRestTcX9(tail(specs), __th_3);
  }
}

/** Emit once-per-object shared AArch64 export-c TC save/restore helpers (`x9 = sp + base + 288`). */
export function xaBeA64TrampSharedHelpers(): unknown {
  const specs = xaBeA64TrampTcSpecs();
  const __th_1 = xaBeA64TrampSaveTcX9(specs, [[sym("lbl"), "__xa_a64_tramp_tc_save"]]);
  const __th_2 = cons([sym("lbl"), "__xa_a64_tramp_tc_rest"], __th_1);
  const __th_3 = xaBeA64TrampRestTcX9(specs, __th_2);
  return reverse(__th_3);
}

/** Emit inline or outlined AArch64 15-slot TC save onto `acc`. */
export function xaBeA64TrampSaveTcOpt(tcSpecs: unknown, base: unknown, outP: unknown, acc: unknown): unknown {
  if (al_truthy(outP)) {
    return cons(
      [sym("bl"), "__xa_a64_tramp_tc_save"],
      xaBeA64EmitAddOffOnto(9n, 31n, al_wrap((base + 288n)), 17n, acc)
    );
  } else {
    return xaBeA64TrampSaveTcLoop(tcSpecs, base, acc);
  }
}

/** Emit inline or outlined AArch64 15-slot TC restore onto `acc`. */
export function xaBeA64TrampRestTcOpt(tcSpecs: unknown, base: unknown, outP: unknown, acc: unknown): unknown {
  if (al_truthy(outP)) {
    return cons(
      [sym("bl"), "__xa_a64_tramp_tc_rest"],
      xaBeA64EmitAddOffOnto(9n, 31n, al_wrap((base + 288n)), 17n, acc)
    );
  } else {
    return xaBeA64TrampRestoreTcLoop(tcSpecs, base, acc);
  }
}

