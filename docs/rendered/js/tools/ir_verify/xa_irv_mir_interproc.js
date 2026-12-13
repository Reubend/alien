// [Alien pure view (js) | 226 fns, 0 structs | 0 effectful]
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
function al_map_get_or(m, k, d) { // preserves nil values when key is present
  if (!(m instanceof Map)) throw new TypeError("map-get-or: expected map");
  return m.has(k) ? m.get(k) : d;
}
function al_map_fold(fn, init, m) { // unordered fold calling fn(acc, k, v) for each entry
  if (typeof fn !== "function") throw new TypeError("map-fold: expected function");
  if (!(m instanceof Map)) throw new TypeError("map-fold: expected map");
  let acc = init;
  for (const [k, v] of m.entries()) acc = fn(acc, k, v);
  return acc;
}
const al_wrap = (x) => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** SysV GPR argument mask for a fixed arity `n` (rdi, rsi, rdx, rcx, r8, r9 in order; 6 or more means all six). */
// local
/** @param {bigint} n @returns {bigint} */
function xavAmirArityMask(n) {
  switch (n) {
    case 0n:
    {
      return 0n;
    }
    case 1n:
    {
      return 128n;
    }
    case 2n:
    {
      return 192n;
    }
    case 3n:
    {
      return 196n;
    }
    case 4n:
    {
      return 198n;
    }
    case 5n:
    {
      return 454n;
    }
    default:
    {
      return 966n;
    }
  }
}

/**
 * GPRs a direct `rt_*` call or jump reads as arguments (the registers xav-amir-call-prov-err checks), or 0 for a trap.
 * rt_tail_guard reads all nine it forwards (xav-amir-check-tg-regs): rdi..r9, the closure environment r10, the guard
 * code rax and the target address r11.
 */
// local
/** @param {string} tgt @returns {bigint} */
function xavAmirRtUseMask(tgt) {
  if (al_equal(tgt, "rt_call_clo")) {
    return 196n;
  } else if (al_truthy(xavRtVariadicNameP(tgt))) {
    return 192n;
  } else if (al_equal(tgt, "rt_unwind_return")) {
    return 128n;
  } else if (al_truthy(xavTrapLabelP(tgt))) {
    return 0n;
  } else if (al_equal(tgt, "rt_tail_guard")) {
    return 4039n;
  } else if (al_equal(tgt, "rt_tail_guard_chk")) {
    return 2049n;
  } else if (al_equal(tgt, "rt_x64_wr_slow")) {
    return 1024n;
  } else if (al_equal(tgt, "rt_alloc_clo")) {
    return 198n;
  } else {
    return xavAmirArityMask(xavAmirRtArity(tgt));
  }
}

/**
 * Locate the `lea-rip r11, lbl` target of a `rt_tail_guard` transfer within the preceding `rem` instructions of
 * the same straight-line code, or nil.
 */
// local
/** @param {XaiInstVec} imap @param {bigint} i @param {bigint} rem */
function xavAmirTgTarget(imap, i, rem) {
  if (((i < 0n) || (rem < 0n))) {
    return null;
  } else {
    const ins = al_at(imap, i);
    const op = head(ins);
    if (((op === 15n) && al_equal(xavI1(ins), 11n) && stringp(xavI2(ins)))) {
      return xavI2(ins);
    } else if (((op === 0n) || (op === 9n) || (op === 59n))) {
      return null;
    } else if ((!((xavGprWriteSuperset(ins) & 2048n) === 0n))) {
      return null;
    } else {
      return xavAmirTgTarget(imap, al_wrap((i - 1n)), al_wrap((rem - 1n)));
    }
  }
}

/**
 * Proven SysV argument mask of the dynamic closure dispatch through `treg` at `i + 1`: scanning backward within
 * straight-line code, `treg` must be last written by the code-pointer load `(2 treg clo 4)`, and `clo` (followed back
 * through plain `mov` copies, never otherwise rewritten) must have passed the exact arity guard
 * `(2 r clo 12) (10 r K) (5|6 "ne" ...)` whose fallthrough reaches the dispatch, proving `K` (0..6) arguments. The
 * guard may also test a register copied to or from `clo` before it (xav-amir-clo-chk-scan), across a label the scanned
 * path alone enters (xav-amir-lbl-pred-idx), or via the frame slot `clo` was reloaded from (xav-amir-clo-slot-scan).
 * Anything else (no guard, no branch, another register, a call, or a label another path may enter on the way) fails
 * closed to all six (966).
 */
// local
/** @param {XaiInstVec} imap @param {bigint} i @param {bigint} treg @returns {bigint} */
function xavAmirCloArityMask(imap, i, treg) {
  return xavAmirCloTgtScan(imap, i, 24n, treg);
}

/** Find the code-pointer load `(2 treg clo 4)` that last wrote `treg`, then look for `clo`'s arity guard. */
// local
/** @param {XaiInstVec} imap @param {bigint} i @param {bigint} rem @param {bigint} treg @returns {bigint} */
function xavAmirCloTgtScan(imap, i, rem, treg) {
  if (((i < 0n) || (rem < 0n))) {
    return 966n;
  } else {
    const ins = al_at(imap, i);
    const op = head(ins);
    if (((op === 0n) || (op === 9n) || (op === 59n))) {
      return 966n;
    } else if (((xavGprWriteSuperset(ins) & xavBitm(treg)) === 0n)) {
      return xavAmirCloTgtScan(imap, al_wrap((i - 1n)), al_wrap((rem - 1n)), treg);
    } else if (((op === 2n) &&
      al_equal(xavI1(ins), treg) &&
      al_equal(xavI3(ins), 4n) &&
      al_truthy(fixnump(xavI2(ins))) &&
      (!(xavI2(ins) === treg)))) {
      return xavAmirCloChkScan(imap, al_wrap((i - 1n)), al_wrap((rem - 1n)), 2n, xavI2(ins), -1n, 0n);
    } else {
      return 966n;
    }
  }
}

/**
 * The exact arity guard `(2 r x 12) (10 r K) (5|6 "ne" ...)` ending at `i`: `(x . K)`, `x` the closure register whose
 * arity field is tested and `K` its proven argument count (0..6), or nil. Callers check the loaded `r` themselves.
 */
// local
/** @param {XaiInstVec} imap @param {bigint} i */
function xavAmirCloGuardAt(imap, i) {
  const ins = al_at(imap, i);
  if (((i >= 2n) && ((head(ins) === 5n) || (head(ins) === 6n)) && al_equal(xavI1(ins), "ne"))) {
    const cmp = al_at(imap, al_wrap((i - 1n)));
    const ld = al_at(imap, al_wrap((i - 2n)));
    if (((head(cmp) === 10n) &&
      (head(ld) === 2n) &&
      al_equal(xavI1(cmp), xavI1(ld)) &&
      al_equal(xavI3(ld), 12n) &&
      al_truthy(fixnump(xavI2(ld))) &&
      al_truthy(fixnump(xavI2(cmp))) &&
      (xavI2(cmp) >= 0n) &&
      (xavI2(cmp) <= 6n))) {
      return cons(xavI2(ld), xavI2(cmp));
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/**
 * True when `ins` never continues at the next instruction: a jmp, ret, jmp-r or call of a non-returning trap (the
 * transfers xav-block-succs gives no fallthrough edge).
 */
// local
/** @param {readonly unknown[]} ins @returns {boolean} */
function xavAmirNoFallP(ins) {
  const op = head(ins);
  return (
    (op === 7n)
      ? true
      : (
        (op === 8n)
          ? true
          : ((op === 21n) ? true : ((op === 60n) ? true : ((op === 9n) ? xavTrapLabelP(xavI1(ins)) : null)))
      )
  );
}

/**
 * Number of operands in `xs` that may name the numeric label `lbl`: a number equal to it, its key string `key` (which
 * xav-lbl-key resolves to the same label), or a nested list.
 */
// local
/** @param {readonly unknown[]} xs @param {bigint} lbl @param {string} key @param {bigint} acc @returns {bigint} */
function xavAmirLblOpndRefs(xs, lbl, key, acc) {
  if ((!pairp(xs))) {
    return acc;
  } else if ((pairp(head(xs)) || (numberp(head(xs)) && (head(xs) === lbl)) || al_equal(head(xs), key))) {
    return xavAmirLblOpndRefs(tail(xs), lbl, key, al_wrap((acc + 1n)));
  } else {
    return xavAmirLblOpndRefs(tail(xs), lbl, key, acc);
  }
}

/**
 * References to the numeric label `lbl` (key `key`, defined at `def-i`) in `imap[j..n)`: `(values count branch-idx
 * jmp-r-p)`, with every operand outside the definition that may name it counted (xav-amir-lbl-opnd-refs), `branch-idx`
 * a direct jcc or jmp targeting the number itself (-1 when none), and `jmp-r-p` true once the function has an
 * indirect jump (whose jump-table metadata may name `lbl`). It stops early at a second reference or an indirect jump.
 */
// local
/** @param {XaiInstVec} imap @param {bigint} j @param {bigint} n @param {bigint} defI @param {bigint} lbl @param {string} key @param {bigint} cnt @param {bigint} bi @param {boolean} jr @returns {[bigint, bigint, boolean]} */
function xavAmirLblRefs(imap, j, n, defI, lbl, key, cnt, bi, jr) {
  if (((j >= n) || al_truthy(jr) || (cnt > 1n))) {
    return [cnt, bi, jr];
  } else {
    const ins = al_at(imap, j);
    const op = head(ins);
    const k = ((j === defI) ? 0n : xavAmirLblOpndRefs(tail(ins), lbl, key, 0n));
    const tgt = (((op === 5n) || (op === 6n)) ? xavI2(ins) : (((op === 7n) || (op === 8n)) ? xavI1(ins) : null));
    return xavAmirLblRefs(imap, al_wrap((j + 1n)), n, defI, lbl, key, al_wrap((cnt + k)), (((k === 1n) && al_equal(tgt, lbl)) ? j : bi), al_bool((op === 60n)));
  }
}

/**
 * Largest function, in MIR instructions, whose labels a closure scan may cross: each crossing rescans the whole
 * function (xav-amir-lbl-refs), so larger functions keep the fail-closed mask instead of a quadratic cost.
 */
// local
/** @returns {bigint} */
function xavAmirLblCrossMax() {
  return 4096n;
}

/**
 * Index a backward closure scan continues at from the numeric label `(0 L)` at `i`, when the scanned path is the only
 * one into it: `i - 1` when nothing names L and the previous instruction falls into it, or `p - 1` when the only
 * reference is the direct jcc or jmp at `p` (its taken edge reaches L, so a guard ending at `p` proves nothing) and the
 * previous instruction never falls through (xav-amir-no-fall-p). Any other reference (a second branch, a catch
 * handler's lea-rip, a data word), an indirect jump anywhere in the function, a string label or a function longer
 * than xav-amir-lbl-cross-max gives -1.
 */
// local
/** @param {XaiInstVec} imap @param {bigint} i @returns {bigint} */
function xavAmirLblPredIdx(imap, i) {
  const lbl = xavI1(al_at(imap, i));
  if (((i < 1n) || (!al_truthy(fixnump(lbl))) || (al_len(imap) > xavAmirLblCrossMax()))) {
    return -1n;
  } else {
    const [cnt, bi, jr] = xavAmirLblRefs(imap, 0n, al_len(imap), i, lbl, xavLblKey(lbl), 0n, -1n, null);
    const nofall = xavAmirNoFallP(al_at(imap, al_wrap((i - 1n))));
    if (al_truthy(jr)) {
      return -1n;
    } else if (((cnt === 0n) && (!al_truthy(nofall)))) {
      return al_wrap((i - 1n));
    } else if (((cnt === 1n) && (bi >= 1n) && al_truthy(nofall))) {
      return al_wrap((bi - 1n));
    } else {
      return -1n;
    }
  }
}

/**
 * Look backward for the arity guard of closure register `clo`, following plain `mov clo, src` copies to `src`; any
 * other write to `clo` or a call fails closed (966), and so does a label unless the scanned path is the only one into
 * it (xav-amir-lbl-pred-idx; at most `nx` more labels). A guard on another register `x` stays pending (`px` with
 * arity `pk`; `px` -1 when none) and proves `pk` when the nearest earlier write to `clo` or `x` is the copy
 * `mov clo, x` or `mov x, clo`, so `x` held the closure at the guard (any other write to `x` drops it). A reload
 * `(2 clo 5 off)` from a frame slot continues with that slot's guards (xav-amir-clo-slot-scan).
 */
// local
/** @param {XaiInstVec} imap @param {bigint} i @param {bigint} rem @param {bigint} nx @param {bigint} clo @param {bigint} px @param {bigint} pk @returns {bigint} */
function xavAmirCloChkScan(imap, i, rem, nx, clo, px, pk) {
  if (((i < 2n) || (rem < 0n))) {
    return 966n;
  } else {
    const ins = al_at(imap, i);
    const op = head(ins);
    const w = xavGprWriteSuperset(ins);
    const g = xavAmirCloGuardAt(imap, i);
    if ((op === 0n)) {
      const p = ((nx > 0n) ? xavAmirLblPredIdx(imap, i) : -1n);
      if ((p < 0n)) {
        return 966n;
      } else {
        return xavAmirCloChkScan(imap, p, al_wrap((rem - 1n)), al_wrap((nx - 1n)), clo, px, pk);
      }
    } else if (((op === 9n) || (op === 59n))) {
      return 966n;
    } else if (((px >= 0n) &&
      (op === 1n) &&
      ((al_equal(xavI1(ins), clo) && al_equal(xavI2(ins), px)) ||
        (al_equal(xavI1(ins), px) && al_equal(xavI2(ins), clo))))) {
      return xavAmirArityMask(pk);
    } else if ((pairp(g) &&
      al_equal(head(g), clo) &&
      (!(al_equal(xavI1(al_at(imap, al_wrap((i - 2n)))), clo))))) {
      return xavAmirArityMask(tail(g));
    } else if ((pairp(g) &&
      (!(al_equal(head(g), clo))) &&
      (!(al_equal(xavI1(al_at(imap, al_wrap((i - 2n)))), clo))))) {
      return xavAmirCloChkScan(imap, al_wrap((i - 3n)), al_wrap((rem - 3n)), nx, clo, head(g), tail(g));
    } else if (((w & xavBitm(clo)) === 0n)) {
      return xavAmirCloChkScan(imap, al_wrap((i - 1n)), al_wrap((rem - 1n)), nx, clo, (((px >= 0n) && (!((w & xavBitm(px)) === 0n))) ? -1n : px), pk);
    } else if (((op === 1n) && al_equal(xavI1(ins), clo) && al_truthy(fixnump(xavI2(ins))))) {
      return xavAmirCloChkScan(imap, al_wrap((i - 1n)), al_wrap((rem - 1n)), nx, xavI2(ins), (al_equal(xavI2(ins), px) ? -1n : px), pk);
    } else if (((op === 2n) &&
      al_equal(xavI1(ins), clo) &&
      al_equal(xavI2(ins), 5n) &&
      al_truthy(fixnump(xavI3(ins))))) {
      return xavAmirCloSlotScan(imap, al_wrap((i - 1n)), al_wrap((rem - 1n)), xavI3(ins), -1n, 0n);
    } else {
      return 966n;
    }
  }
}

/**
 * True when `ins` may write the 8-byte frame slot `[rbp + off]`: a store to an overlapping rbp offset, any store
 * through another base or a SIB address (a frame address can escape into a register), a `push r` or `push imm`
 * (xav-amir-mem-info classes neither as a store, and after a `pop` or an rsp adjustment `[rsp - 8]` may be the slot),
 * a string move or syscall, or any write to rbp, which moves the slot (MIR rejects such writes on its own). A call
 * writes its return address below rsp: it writes every GPR in xav-gpr-write-superset, rbp included.
 */
// local
/** @param {readonly unknown[]} ins @param {bigint} off @returns {boolean} */
function xavAmirMayWriteSlotP(ins, off) {
  const op = head(ins);
  return (
    (op === 18n)
      ? true
      : (
        (op === 20n)
          ? true
          : (
            (op === 53n)
              ? true
              : (
                (op === 54n)
                  ? true
                  : (
                    (op === 55n)
                      ? true
                      : (
                        (op === 243n)
                          ? true
                          : (
                            (op === 244n)
                              ? true
                              : (
                                (op === 72n)
                                  ? true
                                  : (
                                    (op === 73n)
                                      ? true
                                      : (
                                        (op === 74n)
                                          ? true
                                          : (
                                            (!((xavGprWriteSuperset(ins) & 32n) === 0n))
                                              ? true
                                              : (() => {
                                                const [mk, b, d, w] = xavAmirMemInfo(ins);
                                                return (
                                                  al_bool((mk === 7n)) ||
                                                  (
                                                    (al_bool((mk === 3n)) || (al_bool((mk === 4n)) || al_bool((mk === 5n)))) &&
                                                    (
                                                      al_bool((!(al_equal(b, 5n)))) ||
                                                      (
                                                        al_bool((!al_truthy(fixnump(d)))) ||
                                                        (
                                                          al_bool((!al_truthy(fixnump(w)))) ||
                                                          (al_bool((d < al_wrap((off + 8n)))) && al_bool((off < al_wrap((d + w)))))
                                                        )
                                                      )
                                                    )
                                                  )
                                                );
                                              })()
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
 * Look backward for the arity guard of the closure held in frame slot `[rbp + off]` while nothing between the guard
 * or save and the dispatch's reload may write the slot (xav-amir-may-write-slot-p); a call, label or non-fallthrough
 * transfer fails closed (966). Accepts a guard on a reload `(2 y 5 off)` of the same slot (directly or with
 * intervening non-clobbering instructions), a save-then-check pattern where `(3 5 off x)` saved `x` before an arity
 * guard on `x` (tracked as pending `px`/`pk`, killed on any write to `px`, and followed back through plain `mov`
 * copies), or a guard-then-save where `(3 5 off y)` is reached with no pending guard (handing off straight-line to
 * xav-amir-clo-chk-scan on `y`).
 */
// local
/** @param {XaiInstVec} imap @param {bigint} i @param {bigint} rem @param {bigint} off @param {bigint} px @param {bigint} pk @returns {bigint} */
function xavAmirCloSlotScan(imap, i, rem, off, px, pk) {
  if (((i < 0n) || (rem < 0n) || ((px < 0n) && (i < 2n)))) {
    return 966n;
  } else {
    const ins = al_at(imap, i);
    const op = head(ins);
    const w = xavGprWriteSuperset(ins);
    const g = xavAmirCloGuardAt(imap, i);
    if (((op === 0n) || (op === 9n) || (op === 59n) || al_truthy(xavAmirNoFallP(ins)))) {
      return 966n;
    } else if (((px >= 0n) &&
      (((op === 3n) &&
          al_equal(xavI1(ins), 5n) &&
          al_equal(xavI2(ins), off) &&
          al_equal(xavI3(ins), px)) ||
        ((op === 2n) &&
          al_equal(xavI1(ins), px) &&
          al_equal(xavI2(ins), 5n) &&
          al_equal(xavI3(ins), off))))) {
      return xavAmirArityMask(pk);
    } else if ((pairp(g) &&
      (!(al_equal(head(g), 5n))) &&
      (!(al_truthy(xavAmirMayWriteSlotP(al_at(imap, al_wrap((i - 2n))), off)))))) {
      if (((i >= 3n) &&
        (head(al_at(imap, al_wrap((i - 3n)))) === 2n) &&
        al_equal(xavI1(al_at(imap, al_wrap((i - 3n)))), head(g)) &&
        al_equal(xavI2(al_at(imap, al_wrap((i - 3n)))), 5n) &&
        al_equal(xavI3(al_at(imap, al_wrap((i - 3n)))), off))) {
        return xavAmirArityMask(tail(g));
      } else {
        return xavAmirCloSlotScan(imap, al_wrap((i - 3n)), al_wrap((rem - 3n)), off, head(g), tail(g));
      }
    } else if (((px < 0n) &&
      (op === 3n) &&
      al_equal(xavI1(ins), 5n) &&
      al_equal(xavI2(ins), off) &&
      al_truthy(fixnump(xavI3(ins))) &&
      (!(al_equal(xavI3(ins), 5n))))) {
      return xavAmirCloChkScan(imap, al_wrap((i - 1n)), al_wrap((rem - 1n)), 0n, xavI3(ins), -1n, 0n);
    } else if (al_truthy(xavAmirMayWriteSlotP(ins, off))) {
      return 966n;
    } else if (((px >= 0n) &&
      (op === 1n) &&
      al_equal(xavI1(ins), px) &&
      al_truthy(fixnump(xavI2(ins))) &&
      (!(al_equal(xavI2(ins), 5n))))) {
      return xavAmirCloSlotScan(imap, al_wrap((i - 1n)), al_wrap((rem - 1n)), off, xavI2(ins), pk);
    } else {
      return xavAmirCloSlotScan(imap, al_wrap((i - 1n)), al_wrap((rem - 1n)), off, (((px >= 0n) && (!((w & xavBitm(px)) === 0n))) ? -1n : px), pk);
    }
  }
}

/**
 * True when block `[idx, end)` is a trap-only leaf: it touches no memory and no stack (no load, store, lea, push,
 * pop or string move) and ends in a non-returning trap transfer, so frame spills feeding only it are dead.
 */
// local
/** @param {XaiInstVec} imap @param {bigint} idx @param {bigint} end @param {boolean} sawTrap @returns {boolean} */
function xavAmirTrapLeafBlkP(imap, idx, end, sawTrap) {
  if ((idx >= end)) {
    return sawTrap;
  } else {
    const ins = al_at(imap, idx);
    const op = head(ins);
    if ((((op === 9n) || (op === 7n) || (op === 8n)) && al_truthy(xavTrapLabelP(xavI1(ins))))) {
      return xavAmirTrapLeafBlkP(imap, al_wrap((idx + 1n)), end, true);
    } else if (((op === 9n) ||
      (op === 59n) ||
      (op === 60n) ||
      (op === 21n) ||
      (op === 5n) ||
      (op === 6n) ||
      (op === 7n) ||
      (op === 8n) ||
      (op === 14n) ||
      (op === 18n) ||
      (op === 19n) ||
      (op === 20n) ||
      (op === 53n) ||
      (op === 54n) ||
      (op === 55n) ||
      (op === 243n) ||
      (op === 244n) ||
      (op === 148n))) {
      return null;
    } else if (((op === 1n) && (al_equal(xavI2(ins), 4n) || al_equal(xavI2(ins), 5n)))) {
      return null;
    } else if (al_truthy((() => {
      const [mk, _b, _d, _w] = xavAmirMemInfo(ins);
      return al_bool((!(mk === 0n)));
    })())) {
      return null;
    } else {
      return xavAmirTrapLeafBlkP(imap, al_wrap((idx + 1n)), end, sawTrap);
    }
  }
}

/**
 * Scan backward before a `ret` at `i + 1` within straight-line code for the explicit publication `(4 11 K)
 * (71 216 11)` or `(150 216 K)` plus a `(71 224 r)` marker with no intervening call, label, branch, syscall or
 * `(150 224 0)`: the proven count 2..4, or 1 when unproven. The count must come from the gs:[216] write closest to
 * the `ret`, so any other gs:[216] or gs:[224] immediate write, a second gs:[216] write, or an r11 rewrite between
 * `(4 11 K)` and `(71 216 11)` fails closed to 1.
 */
// local
/** @param {XaiInstVec} imap @param {bigint} i @param {bigint} rem @param {boolean} has224 @param {boolean} saw216 @param {bigint} k @returns {bigint} */
function xavAmirRetMvKLoop(imap, i, rem, has224, saw216, k) {
  if (((i < 0n) || (rem < 0n) || (al_truthy(has224) && (k >= 2n)))) {
    if ((al_truthy(has224) && (k >= 2n))) {
      if ((k > 4n)) {
        return 4n;
      } else {
        return k;
      }
    } else {
      return 1n;
    }
  } else {
    const ins = al_at(imap, i);
    const op = head(ins);
    const gsOff = (((op === 71n) || (op === 150n)) ? xavI1(ins) : -1n);
    if (((op === 0n) ||
      (op === 9n) ||
      (op === 59n) ||
      (op === 53n) ||
      (op === 5n) ||
      (op === 6n) ||
      (op === 7n) ||
      (op === 8n) ||
      (op === 21n) ||
      (op === 60n))) {
      return 1n;
    } else if (((op === 71n) && al_equal(gsOff, 224n))) {
      return xavAmirRetMvKLoop(imap, al_wrap((i - 1n)), al_wrap((rem - 1n)), true, saw216, k);
    } else if ((((op === 150n) && al_equal(gsOff, 224n)) ||
      (al_equal(gsOff, 216n) && (al_truthy(saw216) || (k >= 2n))))) {
      return 1n;
    } else if (((op === 71n) && al_equal(gsOff, 216n))) {
      if (al_equal(xavI2(ins), 11n)) {
        return xavAmirRetMvKLoop(imap, al_wrap((i - 1n)), al_wrap((rem - 1n)), has224, true, k);
      } else {
        return 1n;
      }
    } else if (((op === 150n) && al_equal(gsOff, 216n))) {
      const iv = xavI2(ins);
      if ((al_truthy(fixnump(iv)) && (iv >= 2n) && (iv <= 8n))) {
        return xavAmirRetMvKLoop(imap, al_wrap((i - 1n)), al_wrap((rem - 1n)), has224, null, iv);
      } else {
        return 1n;
      }
    } else if ((al_truthy(saw216) && (op === 4n) && al_equal(xavI1(ins), 11n))) {
      const iv = xavI2(ins);
      if ((al_truthy(fixnump(iv)) && (iv >= 2n) && (iv <= 8n))) {
        return xavAmirRetMvKLoop(imap, al_wrap((i - 1n)), al_wrap((rem - 1n)), has224, null, iv);
      } else {
        return 1n;
      }
    } else if ((al_truthy(saw216) && (!((xavGprWriteSuperset(ins) & 2048n) === 0n)))) {
      return 1n;
    } else {
      return xavAmirRetMvKLoop(imap, al_wrap((i - 1n)), al_wrap((rem - 1n)), has224, saw216, k);
    }
  }
}

/**
 * Uses of a direct, conditional or indirect transfer `ins` at `idx` for xav-amir-blk-arg-sum:
 * `(values use-mask def-mask callee)`, `callee` a user target string whose live-on-entry mask also flows in, or nil.
 */
// local
/** @param {XaiInstVec} imap @param {readonly unknown[]} ins @param {bigint} idx @param {boolean} isJtbl @returns {[bigint, bigint, unknown]} */
function xavAmirXferArgUse(imap, ins, idx, isJtbl) {
  const op = head(ins);
  const tgt = (((op === 5n) || (op === 6n)) ? xavI2(ins) : xavI1(ins));
  const callP = (al_bool((op === 9n)) || al_bool((op === 59n)));
  if (((op === 59n) || (op === 60n))) {
    return [(xavBitm(tgt) | (
      ((op === 60n) && al_truthy(isJtbl))
        ? 0n
        : (1024n | xavAmirCloArityMask(imap, al_wrap((idx - 1n)), tgt))
    )), (al_truthy(callP) ? 263n : 0n), null];
  } else if (al_equal(tgt, "rt_tail_guard")) {
    const rtgt = xavAmirTgTarget(imap, al_wrap((idx - 1n)), 12n);
    if ((al_equal(rtgt, "rt_b_apply") || al_equal(rtgt, "rt_b_funcall"))) {
      return [2241n, 0n, null];
    } else if ((stringp(rtgt) && (!(al_truthy(stringEqAt(rtgt, 0n, "rt_")))))) {
      return [2049n, 0n, rtgt];
    } else {
      return [(3073n | xavAmirCloArityMask(imap, al_wrap((idx - 1n)), 11n)), 0n, null];
    }
  } else if ((stringp(tgt) && al_truthy(stringEqAt(tgt, 0n, "rt_")))) {
    return [(
      ((!al_truthy(callP)) && al_equal(tgt, "rt_x64_wr_slow"))
        ? (1024n | 263n)
        : xavAmirRtUseMask(tgt)
    ), ((!al_truthy(callP)) ? 0n : (al_equal(tgt, "rt_x64_wr_slow") ? 1024n : ((al_equal(tgt, "rt_b_funcall") || al_equal(tgt, "rt_b_apply") || al_equal(tgt, "rt_call_clo")) ? 263n : 1n))), null];
  } else if (stringp(tgt)) {
    return [0n, (al_truthy(callP) ? 263n : 0n), tgt];
  } else {
    return [966n, (al_truthy(callP) ? 263n : 0n), null];
  }
}

/** True when `imap[i..n)` is a pure x86-64 epilogue restore tail ending in `mov rsp, rbp; pop rbp; ret`. */
// local
/** @param {XaiInstVec} imap @param {bigint} i @param {bigint} n @returns {boolean} */
function xavAmirIsrEpiTailP(imap, i, n) {
  if ((i >= n)) {
    return null;
  } else {
    const ins = al_at(imap, i);
    const op = head(ins);
    if ((al_equal(ins, [1n, 4n, 5n]) &&
      (al_wrap((i + 2n)) < n) &&
      al_equal(al_at(imap, al_wrap((i + 1n))), [19n, 5n]) &&
      al_equal(al_at(imap, al_wrap((i + 2n))), [21n]))) {
      return true;
    } else if (((op === 2n) && al_equal(xavI2(ins), 5n))) {
      return xavAmirIsrEpiTailP(imap, al_wrap((i + 1n)), n);
    } else {
      return null;
    }
  }
}

/**
 * True when `imap[i..save-idx)` consists solely of contiguous prologue saves `(3 5 off r)` to negative slots distinct
 * from `slot`.
 */
// local
/** @param {XaiInstVec} imap @param {bigint} i @param {bigint} saveIdx @param {bigint} slot @returns {boolean} */
function xavAmirIsrProSavesP(imap, i, saveIdx, slot) {
  if ((i >= saveIdx)) {
    return true;
  } else {
    const ins = al_at(imap, i);
    return (
      (head(ins) === 3n)
        ? (
          al_equal(xavI1(ins), 5n)
            ? (
              al_truthy(fixnump(xavI2(ins)))
                ? (
                  (xavI2(ins) <= -16n)
                    ? ((!(xavI2(ins) === slot)) ? xavAmirIsrProSavesP(imap, al_wrap((i + 1n)), saveIdx, slot) : null)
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
 * True when `imap[0..save-idx)` matches the exact uncounted ISR prologue: entry label(s) `(0 lbl)`, `push rbp`,
 * `mov rbp, rsp`, `push tag`, `sub rsp, frame` covering `[rbp + slot]`, and contiguous prologue saves.
 */
// local
/** @param {XaiInstVec} imap @param {bigint} i @param {bigint} saveIdx @param {bigint} slot @returns {boolean} */
function xavAmirIsrProOkP(imap, i, saveIdx, slot) {
  if (((slot > -16n) || (!((slot & 7n) === 0n)))) {
    return null;
  } else if (((i < saveIdx) && (head(al_at(imap, i)) === 0n))) {
    return xavAmirIsrProOkP(imap, al_wrap((i + 1n)), saveIdx, slot);
  } else if (((i === 0n) || (al_wrap((saveIdx - i)) < 4n))) {
    return null;
  } else {
    const i0 = al_at(imap, i);
    const i1 = al_at(imap, al_wrap((i + 1n)));
    const i2 = al_at(imap, al_wrap((i + 2n)));
    const i3 = al_at(imap, al_wrap((i + 3n)));
    return (
      al_equal(i0, [18n, 5n])
        ? (
          al_equal(i1, [1n, 5n, 4n])
            ? (
              (head(i2) === 20n)
                ? (
                  al_truthy(fixnump(xavI1(i2)))
                    ? (
                      (head(i3) === 12n)
                        ? (
                          al_equal(xavI1(i3), 4n)
                            ? (
                              al_truthy(fixnump(xavI2(i3)))
                                ? (
                                  (xavI2(i3) >= al_wrap((al_wrap((0n - slot)) - 8n)))
                                    ? xavAmirIsrProSavesP(imap, al_wrap((i + 4n)), saveIdx, slot)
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

/** True when `op` is a modelled zero-GPR-mask x86-64 MIR op that touches neither `rsp`/`rbp` nor stack memory. */
// local
/** @param {bigint} op @returns {boolean} */
function xavAmirIsrZeroRwOkP(op) {
  switch (op) {
    case 0n:
    case 5n:
    case 6n:
    case 7n:
    case 8n:
    case 9n:
    case 21n:
    case 46n:
    case 47n:
    case 48n:
    case 49n:
    case 50n:
    case 51n:
    case 75n:
    case 105n:
    case 186n:
    case 191n:
    {
      return true;
    }
    default:
    {
      return null;
    }
  }
}

/**
 * True when `imap[i..n)` after an exact ISR prologue save at `save-idx` never escapes `rbp` or aliases `[rbp + slot]`
 * via `rsp`, never runs stack/TLS/string/syscall/indirect/unmodelled ops, only accesses `[rbp + slot]` via epilogue
 * reloads into `reg`, and sees at least one such epilogue reload (`seen-reload`). Only sound for the 8 caller-saved
 * GPRs (mask 4038), never `rax`.
 */
// local
/** @param {XaiInstVec} imap @param {bigint} i @param {bigint} n @param {bigint} saveIdx @param {bigint} slot @param {bigint} reg @param {boolean} seenReload @returns {boolean} */
function xavAmirIsrSlotOkP(imap, i, n, saveIdx, slot, reg, seenReload) {
  if ((i >= n)) {
    return seenReload;
  } else {
    const ins = al_at(imap, i);
    const op = head(ins);
    if (((op === 70n) ||
      (op === 71n) ||
      (op === 150n) ||
      (op === 18n) ||
      (op === 20n) ||
      (op === 53n) ||
      (op === 54n) ||
      (op === 55n) ||
      (op === 243n) ||
      (op === 244n) ||
      (op === 59n) ||
      (op === 60n) ||
      (op === 103n) ||
      (op === 104n))) {
      return null;
    } else if ((op === 19n)) {
      return (
        al_equal(ins, [19n, 5n])
          ? (
            (i > 0n)
              ? (
                al_equal(al_at(imap, al_wrap((i - 1n))), [1n, 4n, 5n])
                  ? (
                    (al_wrap((i + 1n)) < n)
                      ? (
                        al_equal(al_at(imap, al_wrap((i + 1n))), [21n])
                          ? xavAmirIsrSlotOkP(imap, al_wrap((i + 1n)), n, saveIdx, slot, reg, seenReload)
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
    } else if (al_equal(ins, [1n, 4n, 5n])) {
      return (
        (al_wrap((i + 2n)) < n)
          ? (
            al_equal(al_at(imap, al_wrap((i + 1n))), [19n, 5n])
              ? (
                al_equal(al_at(imap, al_wrap((i + 2n))), [21n])
                  ? xavAmirIsrSlotOkP(imap, al_wrap((i + 1n)), n, saveIdx, slot, reg, seenReload)
                  : null
              )
              : null
          )
          : null
      );
    } else if (((op === 2n) && al_equal(xavI2(ins), 5n) && al_truthy(fixnump(xavI3(ins))))) {
      const o = xavI3(ins);
      if (((o < al_wrap((slot + 8n))) && (al_wrap((o + 8n)) > slot))) {
        return (
          (o === slot)
            ? (
              al_equal(xavI1(ins), reg)
                ? (
                  al_truthy(xavAmirIsrEpiTailP(imap, al_wrap((i + 1n)), n))
                    ? xavAmirIsrSlotOkP(imap, al_wrap((i + 1n)), n, saveIdx, slot, reg, true)
                    : null
                )
                : null
            )
            : null
        );
      } else {
        return xavAmirIsrSlotOkP(imap, al_wrap((i + 1n)), n, saveIdx, slot, reg, seenReload);
      }
    } else if (((op === 3n) && al_equal(xavI1(ins), 5n) && al_truthy(fixnump(xavI2(ins))))) {
      const o = xavI2(ins);
      if (((o < al_wrap((slot + 8n))) && (al_wrap((o + 8n)) > slot))) {
        return null;
      } else {
        return xavAmirIsrSlotOkP(imap, al_wrap((i + 1n)), n, saveIdx, slot, reg, seenReload);
      }
    } else if (al_truthy(xavAmirIsrZeroRwOkP(op))) {
      return xavAmirIsrSlotOkP(imap, al_wrap((i + 1n)), n, saveIdx, slot, reg, seenReload);
    } else {
      const [rm, wm, xr, xw] = xavAmirRwMasks(ins);
      if (((!(((rm | wm) & 48n) === 0n)) || ((rm === 0n) && (wm === 0n) && (xr === 0n) && (xw === 0n)))) {
        return null;
      } else {
        return xavAmirIsrSlotOkP(imap, al_wrap((i + 1n)), n, saveIdx, slot, reg, seenReload);
      }
    }
  }
}

/**
 * True when `imap[i]` (not the save at `si`) cannot observe the frame slot `[rbp + off]` that the save parks register
 * `r` in: it reads no rsp/rbp, or is an exact reload `(2 r 5 off)`, an 8-byte rbp load or store missing the slot whose
 * stored value is no frame register, a frame setup before the save, the epilogue pair `mov rsp, rbp; pop rbp` directly
 * followed by an exit (xav-amir-tsv-exit-p, so no instruction of the function runs on the caller's rbp), a push of
 * another register or an immediate, `sub rsp, imm` with `imm >= 0`, or the stack-guard compare. A lea or copy of
 * rsp/rbp, an rsp-based or other rbp access, any other pop or `mov rsp, rbp` (which may read the frame or let a push
 * land on the frame header), `add rsp` and string or system ops fail closed. So no frame address escapes, rsp never
 * climbs back into the frame, and an access through any other register (SIB forms included) misses the frame.
 */
// local
/** @param {XaiInstVec} imap @param {bigint} i @param {bigint} si @param {bigint} off @param {bigint} r @param {XaiStrIntMap} lmap @returns {boolean} */
function xavAmirTsvInsOkP(imap, i, si, off, r, lmap) {
  const ins = al_at(imap, i);
  const op = head(ins);
  const n = al_len(imap);
  if (((op === 53n) ||
    (op === 54n) ||
    (op === 55n) ||
    (op === 243n) ||
    (op === 244n) ||
    (op === 72n) ||
    (op === 73n) ||
    (op === 74n))) {
    return null;
  } else if (al_equal(ins, [1n, 4n, 5n])) {
    return (
      (al_wrap((i + 2n)) < n)
        ? (
          al_equal(al_at(imap, al_wrap((i + 1n))), [19n, 5n])
            ? xavAmirTsvExitP(al_at(imap, al_wrap((i + 2n))), lmap)
            : null
        )
        : null
    );
  } else if (al_equal(ins, [19n, 5n])) {
    return (
      (i > 0n)
        ? (
          (al_wrap((i + 1n)) < n)
            ? (
              al_equal(al_at(imap, al_wrap((i - 1n))), [1n, 4n, 5n])
                ? xavAmirTsvExitP(al_at(imap, al_wrap((i + 1n))), lmap)
                : null
            )
            : null
        )
        : null
    );
  } else if ((op === 19n)) {
    return null;
  } else if ((al_equal(ins, [18n, 5n]) || al_equal(ins, [1n, 5n, 4n]))) {
    return al_bool((i < si));
  } else if ((op === 18n)) {
    return (
      al_truthy(fixnump(xavI1(ins)))
        ? (al_bool((!(xavI1(ins) === 4n))) && al_bool((!(xavI1(ins) === 5n))))
        : null
    );
  } else if ((op === 20n)) {
    return true;
  } else if (((op === 12n) && al_equal(xavI1(ins), 4n) && al_truthy(fixnump(xavI2(ins))))) {
    return al_bool((xavI2(ins) >= 0n));
  } else if (((op === 22n) &&
    al_equal(xavI1(ins), 4n) &&
    al_truthy(fixnump(xavI2(ins))) &&
    (!(xavI2(ins) === 4n)) &&
    (!(xavI2(ins) === 5n)))) {
    return true;
  } else if ((((op === 2n) || (op === 3n) || (op === 142n)) &&
    al_equal(xavAmirTsvMop(op, 2n, ins), 5n) &&
    al_truthy(fixnump(xavAmirTsvMop(op, 3n, ins))))) {
    const o = xavAmirTsvMop(op, 3n, ins);
    if (((op === 2n) && al_equal(xavI1(ins), r) && (o === off))) {
      return true;
    } else if (((o < al_wrap((off + 8n))) && (off < al_wrap((o + 8n))))) {
      return null;
    } else if ((op === 2n)) {
      return (
        al_truthy(fixnump(xavI1(ins)))
          ? (al_bool((!(xavI1(ins) === 4n))) && al_bool((!(xavI1(ins) === 5n))))
          : null
      );
    } else if ((op === 3n)) {
      return (
        al_truthy(fixnump(xavI3(ins)))
          ? (al_bool((!(xavI3(ins) === 4n))) && al_bool((!(xavI3(ins) === 5n))))
          : null
      );
    } else {
      return true;
    }
  } else {
    const [rm, wm, _xr, _xw] = xavAmirRwMasks(ins);
    return al_bool((((rm | wm) & 48n) === 0n));
  }
}

/**
 * The base (`k = 2`) or offset (`k = 3`) operand of a load `(2 dst base off)` or a store `(3 base off src)` or
 * `(142 base off imm)`.
 */
// local
/** @param {bigint} op @param {bigint} k @param {readonly unknown[]} ins */
function xavAmirTsvMop(op, k, ins) {
  if ((op === 2n)) {
    if ((k === 2n)) {
      return xavI2(ins);
    } else {
      return xavI3(ins);
    }
  } else if ((k === 2n)) {
    return xavI1(ins);
  } else {
    return xavI2(ins);
  }
}

/** True when every instruction of `imap[i..n)` but the save at `si` passes xav-amir-tsv-ins-ok-p. */
// local
/** @param {XaiInstVec} imap @param {bigint} i @param {bigint} n @param {bigint} si @param {bigint} off @param {bigint} r @param {XaiStrIntMap} lmap @returns {boolean} */
function xavAmirTsvSlotOkP(imap, i, n, si, off, r, lmap) {
  if ((i >= n)) {
    return true;
  } else if (((i === si) || al_truthy(xavAmirTsvInsOkP(imap, i, si, off, r, lmap)))) {
    return xavAmirTsvSlotOkP(imap, al_wrap((i + 1n)), n, si, off, r, lmap);
  } else {
    return null;
  }
}

/**
 * True when `ins` leaves the function at once: `ret`, or a direct jump to a label this function does not define
 * (`lmap`, xav-amir-tsv-lbl-idx): a tail call, a runtime tail transfer or a trap.
 */
// local
/** @param {readonly unknown[]} ins @param {XaiStrIntMap} lmap @returns {boolean} */
function xavAmirTsvExitP(ins, lmap) {
  return (
    al_equal(ins, [21n]) ||
    (
      al_bool((head(ins) === 7n)) &&
      (stringp(xavI1(ins)) && al_bool((!lmap.has(xavLblKey(xavI1(ins))))))
    )
  );
}

/**
 * True when transfer `ins` may continue inside this function: a direct jump, conditional jump or call to one of its
 * own labels (`lmap`; a target that is no label name fails closed too), an indirect call or jump, or a jump table.
 */
// local
/** @param {readonly unknown[]} ins @param {XaiStrIntMap} lmap @returns {boolean} */
function xavAmirTsvLocalXferP(ins, lmap) {
  const op = head(ins);
  const tgt = (((op === 5n) || (op === 6n)) ? xavI2(ins) : (((op === 7n) || (op === 8n) || (op === 9n)) ? xavI1(ins) : null));
  if (((op === 59n) || (op === 60n))) {
    return true;
  } else if ((!((op === 5n) || (op === 6n) || (op === 7n) || (op === 8n) || (op === 9n)))) {
    return null;
  } else if ((!(stringp(tgt) || al_truthy(fixnump(tgt))))) {
    return true;
  } else {
    return al_bool(lmap.has(xavLblKey(tgt)));
  }
}

/**
 * Index of the frame setup `mov rbp, rsp` that a temporary save at `si` relies on, or -1: the only `(1 5 4)` before
 * `si`, directly after `push rbp`, with no label between the entry and it and no transfer before it that may continue
 * inside the function (xav-amir-tsv-local-xfer-p). Every path then runs that setup before any later instruction, and
 * xav-amir-tsv-ins-ok-p keeps rbp fixed until an epilogue that leaves at once, so every instruction after it reads the
 * function's own frame; an exact reload counts only there (an unframed path would read the caller's frame instead).
 */
// local
/** @param {XaiInstVec} imap @param {bigint} i @param {bigint} si @param {XaiStrIntMap} lmap @param {bigint} fs @returns {bigint} */
function xavAmirTsvFrameIdx(imap, i, si, lmap, fs) {
  if ((i >= si)) {
    return fs;
  } else {
    const ins = al_at(imap, i);
    if (al_equal(ins, [1n, 5n, 4n])) {
      if (((fs < 0n) && (i >= 2n) && al_equal(al_at(imap, al_wrap((i - 1n))), [18n, 5n]))) {
        return xavAmirTsvFrameIdx(imap, al_wrap((i + 1n)), si, lmap, i);
      } else {
        return -1n;
      }
    } else if ((fs >= 0n)) {
      return xavAmirTsvFrameIdx(imap, al_wrap((i + 1n)), si, lmap, fs);
    } else if (((head(ins) === 0n) || al_truthy(xavAmirTsvLocalXferP(ins, lmap)))) {
      return -1n;
    } else {
      return xavAmirTsvFrameIdx(imap, al_wrap((i + 1n)), si, lmap, fs);
    }
  }
}

/**
 * The GC slot count a frame header value `v` (a push-i or `(142 5 -8 v)` immediate) makes a collection scan, folded into
 * `hi`: `v` itself in 1..65535 (rt_gc_run scans `[rbp - 8*(v+1), rbp - 8)`), 6 for a no-heap-regs header (its save
 * slots `[rbp - 8q]`, q 2..6, are what rt_restore_heap_regs reloads r12/r13 from), `hi` for any other value (no scan),
 * and -1 for an operand that is no fixnum.
 */
// local
/** @param {bigint} hi @returns {bigint} */
function xavAmirTsvHdrHi(v, hi) {
  if ((!al_truthy(fixnump(v)))) {
    return -1n;
  } else if (((v >> 8n) === 5921370n)) {
    if ((hi > 6n)) {
      return hi;
    } else {
      return 6n;
    }
  } else if (((v > 0n) && (v < 65536n) && (v > hi))) {
    return v;
  } else {
    return hi;
  }
}

/**
 * True when the push-i at `i` may be a frame header push: no push lies between it and the nearest earlier label or
 * `mov rbp, rsp`. A framed path has rsp <= rbp, so after any push this push-i writes at or below `[rbp-16]`: the
 * per-function check takes only a push-i made with rsp = rbp as the header, refuses a register push there, and refuses
 * any later push onto `[rbp-8, rbp)`.
 */
// local
/** @param {XaiInstVec} imap @param {bigint} i @returns {boolean} */
function xavAmirTsvHdrPosP(imap, i) {
  if ((i < 1n)) {
    return true;
  } else {
    const ins = al_at(imap, al_wrap((i - 1n)));
    const op = head(ins);
    if (((op === 0n) || al_equal(ins, [1n, 5n, 4n]))) {
      return true;
    } else if (((op === 18n) || (op === 20n))) {
      return null;
    } else {
      return xavAmirTsvHdrPosP(imap, al_wrap((i - 1n)));
    }
  }
}

/**
 * Largest GC slot count the frame header `[rbp-8]` of `imap[i..n)` may hold while a collection scans the frame, from
 * `hi` (the declared meta-ngc) up: every push-i that may be a header push (xav-amir-tsv-hdr-pos-p) and every
 * running-count store `(142 5 -8 c)` (xav-amir-tsv-hdr-hi). Any other store that may write the header bytes
 * `[rbp-8, rbp)` (a register store, a misaligned or partial count store) gives -1, so the scanned window is unbounded.
 */
// local
/** @param {XaiInstVec} imap @param {bigint} i @param {bigint} n @param {bigint} hi @returns {bigint} */
function xavAmirTsvGcHi(imap, i, n, hi) {
  if (((i >= n) || (hi < 0n))) {
    return hi;
  } else {
    const ins = al_at(imap, i);
    const op = head(ins);
    return xavAmirTsvGcHi(imap, al_wrap((i + 1n)), n, ((op === 20n) ? (al_truthy(xavAmirTsvHdrPosP(imap, i)) ? xavAmirTsvHdrHi(xavI1(ins), hi) : hi) : ((!(((op === 3n) || (op === 142n)) && al_equal(xavI1(ins), 5n))) ? hi : ((!al_truthy(fixnump(xavI2(ins)))) ? -1n : (((xavI2(ins) <= -16n) || (xavI2(ins) >= 0n)) ? hi : (((op === 142n) && (xavI2(ins) === -8n)) ? xavAmirTsvHdrHi(xavI3(ins), hi) : -1n))))));
  }
}

/**
 * True when direct `gs:` store `ins` (op 71 or 150) may write the multi-value count gs:[216] or marker gs:[224]: its
 * 8 bytes overlap gs:[216..232) or its offset is no fixnum, but the marker clear `(150 224 0)`.
 */
// local
/** @param {readonly unknown[]} ins @returns {boolean} */
function xavAmirTsvGsMvP(ins) {
  return (
    ((head(ins) === 71n) || (head(ins) === 150n))
      ? (
        (!(al_equal(ins, [150n, 224n, 0n])))
          ? (() => {
            const o = xavI1(ins);
            return (
              al_bool((!al_truthy(fixnump(o)))) ||
              (al_bool((o < 232n)) && al_bool((al_wrap((o + 8n)) > 216n)))
            );
          })()
          : null
      )
      : null
  );
}

/**
 * True when `ins` loads the thread-context base gs:[0] (op 70 at offset 0, or at an offset that is no fixnum): the only
 * source of the exact TC pointer through which unprivileged code may store into gs:[216..264) (xav-tc-writable-p).
 */
// local
/** @param {readonly unknown[]} ins @returns {boolean} */
function xavAmirTsvTcbP(ins) {
  return (
    (head(ins) === 70n)
      ? (() => {
        const o = xavI2(ins);
        return (al_bool((!al_truthy(fixnump(o)))) || al_bool((o === 0n)));
      })()
      : null
  );
}

/**
 * Multi-value exposure of `imap[i..n)` for xav-amir-tsv-dead-p, folded into `acc`: bits 0..15 the registers besides
 * rax a `ret` may return, rdx/rcx/r8 (mask 262) when the function may write the multi-value count gs:[216] or marker
 * gs:[224] (a direct `gs:` store there, xav-amir-tsv-gs-mv-p, or a load of the TC base, xav-amir-tsv-tcb-p, through
 * which any store may reach `[tcb+216]`), since the per-function check of a published return (xav-amir-ret-prov-err)
 * trusts those registers as the values its caller reads; bit 16 (65536) when the function loads the TC base.
 */
// local
/** @param {XaiInstVec} imap @param {bigint} i @param {bigint} n @param {bigint} acc @returns {bigint} */
function xavAmirTsvRetMask(imap, i, n, acc) {
  if (((i >= n) || (acc === 65798n))) {
    return acc;
  } else {
    const ins = al_at(imap, i);
    return xavAmirTsvRetMask(imap, al_wrap((i + 1n)), n, (al_truthy(xavAmirTsvTcbP(ins)) ? 65798n : (al_truthy(xavAmirTsvGsMvP(ins)) ? (acc | 262n) : acc)));
  }
}

/**
 * True when `ins` may store into the multi-value words gs:[216..232) of a function of multi-value exposure `rret`
 * (xav-amir-tsv-ret-mask): a direct `gs:` store there, or, when the function loads the TC base (bit 16), any memory
 * store whose base is not rsp or rbp (a TC pointer reaches `[tcb+216]` through a copy, an `add` or any register).
 */
// local
/** @param {readonly unknown[]} ins @param {bigint} rret @returns {boolean} */
function xavAmirTsvMvStoreP(ins, rret) {
  return al_or(
    xavAmirTsvGsMvP(ins),
    () => (
      (!((rret & 65536n) === 0n))
        ? (() => {
          const [mk, base, _disp, _w] = xavAmirMemInfo(ins);
          return (
            (
              al_bool((mk === 3n)) ||
              (al_bool((mk === 4n)) || (al_bool((mk === 5n)) || al_bool((mk === 7n))))
            ) &&
            (al_bool((!(al_equal(base, 4n)))) && al_bool((!(al_equal(base, 5n)))))
          );
        })()
        : null
    )
  );
}

/** Map of every local label key of `imap[i..n)` to its instruction index. */
// local
/** @param {XaiInstVec} imap @param {bigint} i @param {bigint} n @param {XaiStrIntMap} m @returns {XaiStrIntMap} */
function xavAmirTsvLblIdx(imap, i, n, m) {
  if ((i >= n)) {
    return m;
  } else {
    const ins = al_at(imap, i);
    return xavAmirTsvLblIdx(imap, al_wrap((i + 1n)), n, ((head(ins) === 0n) ? mapPut(m, xavLblKey(xavI1(ins)), i) : m));
  }
}

/**
 * True when GPR bit `rb` is dead on every path from `i`: each path fully rewrites it (never cmov, setcc or another
 * partial write) or ends in `ud2`, a `ret` that returns no register of `rret` (xav-amir-tsv-ret-mask), or a runtime
 * tail transfer whose xav-amir-rt-use-mask omits it, before any read. A store that may write the multi-value count or
 * marker (xav-amir-tsv-mv-store-p) reads rdx/rcx/r8, a runtime call its argument mask and leaves `rb` as it was; a user
 * call or transfer, an indirect one, a jump table, any transfer to rt_unwind_return (which hands the unwind target the
 * multi-value registers too), an unknown label or running out of `fuel` fails closed. Labels already walked (`seen`)
 * count as covered, which closes loops. Returns `(values dead seen fuel)`.
 */
// local
/** @param {XaiInstVec} imap @param {bigint} n @param {XaiStrIntMap} lmap @param {bigint} rb @param {bigint} rret @param {bigint} i @param {XaiIntSet} seen @param {bigint} fuel @returns {[boolean, XaiIntSet, bigint]} */
function xavAmirTsvDeadP(imap, n, lmap, rb, rret, i, seen, fuel) {
  if (((i >= n) || (fuel <= 0n))) {
    return [null, seen, 0n];
  } else {
    const ins = al_at(imap, i);
    const op = head(ins);
    if ((op === 0n)) {
      if (seen.has(i)) {
        return [true, seen, fuel];
      } else {
        return xavAmirTsvDeadP(imap, n, lmap, rb, rret, al_wrap((i + 1n)), mapPut(seen, i, true), al_wrap((fuel - 1n)));
      }
    } else if ((op === 21n)) {
      return [al_bool((((rret & 65535n) & rb) === 0n)), seen, fuel];
    } else if ((op === 75n)) {
      return [true, seen, fuel];
    } else if (((op === 5n) || (op === 7n) || (op === 9n))) {
      return xavAmirTsvDeadXfer(imap, n, lmap, rb, rret, i, ins, op, seen, fuel);
    } else if (((op === 6n) || (op === 8n) || (op === 59n) || (op === 60n))) {
      return [null, seen, fuel];
    } else {
      const [rm, wm, _xr, _xw] = xavAmirRwMasks(ins);
      const rm1 = (al_truthy(xavAmirTsvMvStoreP(ins, rret)) ? (rm | 262n) : rm);
      if ((!((rm1 & rb) === 0n))) {
        return [null, seen, fuel];
      } else if (((!((wm & rb) === 0n)) &&
        (!((op === 76n) || (op === 140n) || (op === 78n) || (op === 139n) || (op === 53n))))) {
        return [true, seen, fuel];
      } else {
        return xavAmirTsvDeadP(imap, n, lmap, rb, rret, al_wrap((i + 1n)), seen, al_wrap((fuel - 1n)));
      }
    }
  }
}

/** xav-amir-tsv-dead-p step for a direct call `(9 tgt)`, jump `(7 tgt)` or conditional jump `(5 cc tgt)` at `i`. */
// local
/** @param {XaiInstVec} imap @param {bigint} n @param {XaiStrIntMap} lmap @param {bigint} rb @param {bigint} rret @param {bigint} i @param {readonly unknown[]} ins @param {bigint} op @param {XaiIntSet} seen @param {bigint} fuel @returns {[boolean, XaiIntSet, bigint]} */
function xavAmirTsvDeadXfer(imap, n, lmap, rb, rret, i, ins, op, seen, fuel) {
  const tgt = ((op === 5n) ? xavI2(ins) : xavI1(ins));
  const li = (
    ((!(op === 9n)) && (stringp(tgt) || al_truthy(fixnump(tgt))))
      ? al_map_get_or(lmap, xavLblKey(tgt), -1n)
      : -1n
  );
  if (((li >= 0n) && (op === 7n))) {
    return xavAmirTsvDeadP(imap, n, lmap, rb, rret, li, seen, al_wrap((fuel - 1n)));
  } else if ((li >= 0n)) {
    const [ok, s2, f2] = xavAmirTsvDeadP(imap, n, lmap, rb, rret, li, seen, al_wrap((fuel - 1n)));
    if (al_truthy(ok)) {
      return xavAmirTsvDeadP(imap, n, lmap, rb, rret, al_wrap((i + 1n)), s2, f2);
    } else {
      return [null, s2, f2];
    }
  } else if ((!(stringp(tgt) && al_truthy(stringEqAt(tgt, 0n, "rt_"))))) {
    return [null, seen, fuel];
  } else if (al_equal(tgt, "rt_unwind_return")) {
    return [null, seen, fuel];
  } else if ((!((xavAmirRtUseMask(tgt) & rb) === 0n))) {
    return [null, seen, fuel];
  } else if (((op === 7n) && al_equal(tgt, "rt_x64_wr_slow"))) {
    return [null, seen, fuel];
  } else if ((op === 7n)) {
    return [true, seen, fuel];
  } else {
    return xavAmirTsvDeadP(imap, n, lmap, rb, rret, al_wrap((i + 1n)), seen, al_wrap((fuel - 1n)));
  }
}

/**
 * True when `imap[i..n)` has an exact reload `(2 r 5 off)` (or `seen` one already) and every one leaves `r` dead
 * (xav-amir-tsv-dead-p, `ret` returning the registers of `rret`).
 */
// local
/** @param {XaiInstVec} imap @param {bigint} i @param {bigint} n @param {bigint} off @param {bigint} r @param {XaiStrIntMap} lmap @param {bigint} rret @param {boolean} seen @returns {boolean} */
function xavAmirTsvReloadsDeadP(imap, i, n, off, r, lmap, rret, seen) {
  if ((i >= n)) {
    return seen;
  } else if (al_truthy((() => {
    const ins = al_at(imap, i);
    return (
      al_bool((head(ins) === 2n)) &&
      (al_equal(xavI1(ins), r) && (al_equal(xavI2(ins), 5n) && al_equal(xavI3(ins), off)))
    );
  })())) {
    const [ok, _s, _f] = xavAmirTsvDeadP(imap, n, lmap, xavBitm(r), rret, al_wrap((i + 1n)), new Map(), 16384n);
    return (
      al_truthy(ok)
        ? xavAmirTsvReloadsDeadP(imap, al_wrap((i + 1n)), n, off, r, lmap, rret, true)
        : null
    );
  } else {
    return xavAmirTsvReloadsDeadP(imap, al_wrap((i + 1n)), n, off, r, lmap, rret, seen);
  }
}

/**
 * True when the spill `(3 5 off r)` at `si` of caller-saved `r` only parks r for reloads that leave r dead: the slot is
 * an aligned frame word below every GC slot a collection may scan (xav-amir-tsv-gc-hi from the declared `ngc`, so the
 * parked word, which may be any caller's dead, frame or thread-context value, is never a root), nothing else can
 * observe `[rbp + off]` (xav-amir-tsv-slot-ok-p), at least one exact reload exists after the frame setup
 * (xav-amir-tsv-frame-idx, so it reads the function's own slot), and r is dead after every such reload, so the parked
 * value reaches no use and the spill reads nothing that matters, in whichever block it sits. The x86-64 RA emits such a
 * temporary save around a hoisted computation (the `lib/sat_gen.aln` `shuffle` loop preheader parks rcx in `[rbp-80]`
 * below its 5 GC slots, just after the stack-guard block), and counting it as a read made a tail caller's dead,
 * clobbered rcx an argument.
 */
// local
/** @param {XaiInstVec} imap @param {bigint} si @param {bigint} off @param {bigint} r @param {bigint} ngc @returns {boolean} */
function xavAmirTsvSaveP(imap, si, off, r, ngc) {
  const n = al_len(imap);
  const hi = xavAmirTsvGcHi(imap, 0n, n, ngc);
  return (
    (hi >= 0n)
      ? (
        ((off & 7n) === 0n)
          ? (
            (off <= al_wrap((-8n * al_wrap((hi + 2n)))))
              ? (() => {
                const lmap = xavAmirTsvLblIdx(imap, 0n, n, new Map());
                const fs = xavAmirTsvFrameIdx(imap, 1n, si, lmap, -1n);
                return (
                  (fs >= 0n)
                    ? (
                      al_truthy(xavAmirTsvSlotOkP(imap, 0n, n, si, off, r, lmap))
                        ? xavAmirTsvReloadsDeadP(imap, al_wrap((fs + 1n)), n, off, r, lmap, xavAmirTsvRetMask(imap, 0n, n, 0n), null)
                        : null
                    )
                    : null
                );
              })()
              : null
          )
          : null
      )
      : null
  );
}

/**
 * Summarize block `[idx, end)` for conservative live-on-entry GPR reads (mask 53199: every GPR but rsp/rbp/r12/r13):
 * `(values use-mask def-mask user-callees)` where each user callee is `(tgt . avail)`, `avail` the registers the
 * block has not yet defined at the transfer. Only full writes define a register (cmov, setcc, bsf/bsr, partial and
 * implicit writes never do), and so do the two pairs that never read their destination: setcc + movzx and bsf/bsr +
 * cmove (xav-amir-bsx-cmove-p); a frame spill feeding a trap-only leaf successor (`trap-succ`), a pure ISR prologue
 * callee-save restored only in epilogue tails, or a spill whose reloads all leave the register dead
 * (xav-amir-tsv-save-p) is no use. A multi-value count store `(71 216 r)` or `(150 216 K)` uses the
 * rdx/rcx/r8 registers its count returns (all three when the count is not an adjacent constant), since a caller reads
 * them as values after the call.
 */
// local
/** @param {XaiInstVec} imap @param {bigint} idx @param {bigint} end @param {XaiStrIntMap} l2b @param {boolean} isJtbl @param {boolean} trapSucc @param {boolean} entryP @param {bigint} ngc @param {bigint} used @param {bigint} defd @param {readonly unknown[]} callees */
function xavAmirBlkArgSum(imap, idx, end, l2b, isJtbl, trapSucc, entryP, ngc, used, defd, callees) {
  if ((idx >= end)) {
    return [used, defd, callees];
  } else {
    const ins = al_at(imap, idx);
    const op = head(ins);
    const avail = (53199n & (defd ^ 65535n));
    switch (op) {
      case 5n:
      case 6n:
      case 7n:
      case 8n:
      {
        if (l2b.has(xavLblKey((((op === 5n) || (op === 6n)) ? xavI2(ins) : xavI1(ins))))) {
          return xavAmirBlkArgSum(imap, al_wrap((idx + 1n)), end, l2b, isJtbl, trapSucc, entryP, ngc, used, defd, callees);
        } else {
          return xavAmirBlkArgXfer(imap, ins, idx, end, l2b, isJtbl, trapSucc, entryP, ngc, used, defd, callees, avail);
        }
      }
      case 9n:
      case 59n:
      case 60n:
      {
        return xavAmirBlkArgXfer(imap, ins, idx, end, l2b, isJtbl, trapSucc, entryP, ngc, used, defd, callees, avail);
      }
      case 21n:
      {
        return xavAmirBlkArgSum(imap, al_wrap((idx + 1n)), end, l2b, isJtbl, trapSucc, entryP, ngc, (used | (1n & avail)), defd, callees);
      }
      case 18n:
      {
        if (((al_wrap((idx + 20n)) === end) && al_truthy(xavAmirCatchArenaUnwindP(imap, idx, end)))) {
          return [(used | (512n & avail)), defd, callees];
        } else {
          return xavAmirBlkArgPlain(imap, ins, op, idx, end, l2b, isJtbl, trapSucc, entryP, ngc, used, defd, callees, avail);
        }
      }
      case 4n:
      {
        if (((al_wrap((idx + 11n)) === end) && al_truthy(xavAmirCatchRetTailP(imap, idx, end)))) {
          const k = xavI2(ins);
          const rm = ((k >= 4n) ? 902n : ((k === 3n) ? 646n : 644n));
          return [(used | (rm & avail)), defd, callees];
        } else {
          return xavAmirBlkArgPlain(imap, ins, op, idx, end, l2b, isJtbl, trapSucc, entryP, ngc, used, defd, callees, avail);
        }
      }
      case 71n:
      {
        if (al_equal(xavI1(ins), 216n)) {
          const r = xavI2(ins);
          const prv = ((idx > 0n) ? al_at(imap, al_wrap((idx - 1n))) : null);
          const k = (
            (pairp(prv) && (head(prv) === 4n) && al_equal(xavI1(prv), r) && al_truthy(fixnump(xavI2(prv))))
              ? xavI2(prv)
              : 4n
          );
          const rm = (xavBitm(r) | xavAmirMvNeedMask(k));
          return xavAmirBlkArgSum(imap, al_wrap((idx + 1n)), end, l2b, isJtbl, trapSucc, entryP, ngc, (used | (rm & avail)), defd, callees);
        } else {
          return xavAmirBlkArgPlain(imap, ins, op, idx, end, l2b, isJtbl, trapSucc, entryP, ngc, used, defd, callees, avail);
        }
      }
      case 150n:
      {
        if (al_equal(xavI1(ins), 216n)) {
          const iv = xavI2(ins);
          const rm = xavAmirMvNeedMask((al_truthy(fixnump(iv)) ? iv : 4n));
          return xavAmirBlkArgSum(imap, al_wrap((idx + 1n)), end, l2b, isJtbl, trapSucc, entryP, ngc, (used | (rm & avail)), defd, callees);
        } else {
          return xavAmirBlkArgPlain(imap, ins, op, idx, end, l2b, isJtbl, trapSucc, entryP, ngc, used, defd, callees, avail);
        }
      }
      case 140n:
      {
        if (((al_wrap((idx + 1n)) < end) &&
          al_truthy(xavAmirSetccZextP(al_at(imap, al_wrap((idx + 1n))), ins)))) {
          return xavAmirBlkArgSum(imap, al_wrap((idx + 2n)), end, l2b, isJtbl, trapSucc, entryP, ngc, used, (defd | (xavBitm(xavI2(ins)) & 53199n)), callees);
        } else {
          return xavAmirBlkArgPlain(imap, ins, op, idx, end, l2b, isJtbl, trapSucc, entryP, ngc, used, defd, callees, avail);
        }
      }
      case 78n:
      case 139n:
      {
        if (((al_wrap((idx + 1n)) < end) &&
          al_truthy(xavAmirBsxCmoveP(al_at(imap, al_wrap((idx + 1n))), ins)))) {
          const rm = (xavBitm(xavI2(ins)) | xavBitm(nth(3n, al_at(imap, al_wrap((idx + 1n))))));
          return xavAmirBlkArgSum(imap, al_wrap((idx + 2n)), end, l2b, isJtbl, trapSucc, entryP, ngc, (used | (rm & avail)), (defd | (xavBitm(xavI1(ins)) & 53199n)), callees);
        } else {
          return xavAmirBlkArgPlain(imap, ins, op, idx, end, l2b, isJtbl, trapSucc, entryP, ngc, used, defd, callees, avail);
        }
      }
      case 3n:
      {
        if ((al_equal(xavI1(ins), 5n) &&
          (al_truthy(trapSucc) ||
            (al_truthy(fixnump(xavI2(ins))) &&
              al_truthy(fixnump(xavI3(ins))) &&
              (!((xavBitm(xavI3(ins)) & 4038n) === 0n)) &&
              ((al_truthy(entryP) &&
                  al_truthy(xavAmirIsrProOkP(imap, 0n, idx, xavI2(ins))) &&
                  al_truthy(xavAmirIsrSlotOkP(imap, al_wrap((idx + 1n)), al_len(imap), idx, xavI2(ins), xavI3(ins), null))) ||
                ((!((xavBitm(xavI3(ins)) & avail) === 0n)) &&
                  al_truthy(xavAmirTsvSaveP(imap, idx, xavI2(ins), xavI3(ins), ngc)))))))) {
          return xavAmirBlkArgSum(imap, al_wrap((idx + 1n)), end, l2b, isJtbl, trapSucc, entryP, ngc, used, defd, callees);
        } else {
          return xavAmirBlkArgPlain(imap, ins, op, idx, end, l2b, isJtbl, trapSucc, entryP, ngc, used, defd, callees, avail);
        }
      }
      default:
      {
        return xavAmirBlkArgPlain(imap, ins, op, idx, end, l2b, isJtbl, trapSucc, entryP, ngc, used, defd, callees, avail);
      }
    }
  }
}

/**
 * xav-amir-blk-arg-sum step for a non-local transfer (xav-amir-xfer-arg-use): its argument uses, return-register
 * definitions and user callee edge.
 */
// local
/** @param {XaiInstVec} imap @param {readonly unknown[]} ins @param {bigint} idx @param {bigint} end @param {XaiStrIntMap} l2b @param {boolean} isJtbl @param {boolean} trapSucc @param {boolean} entryP @param {bigint} ngc @param {bigint} used @param {bigint} defd @param {readonly unknown[]} callees @param {bigint} avail */
function xavAmirBlkArgXfer(imap, ins, idx, end, l2b, isJtbl, trapSucc, entryP, ngc, used, defd, callees, avail) {
  const [rm, dm, callee] = xavAmirXferArgUse(imap, ins, idx, isJtbl);
  return xavAmirBlkArgSum(imap, al_wrap((idx + 1n)), end, l2b, isJtbl, trapSucc, entryP, ngc, (used | (rm & avail)), (defd | (dm & 53199n)), ((callee === null) ? callees : cons(cons(callee, avail), callees)));
}

/**
 * xav-amir-blk-arg-sum step for any other instruction: its GPR reads are uses, and only a full write (never cmov,
 * setcc, bsf/bsr or syscall) defines its destination.
 */
// local
/** @param {XaiInstVec} imap @param {readonly unknown[]} ins @param {bigint} op @param {bigint} idx @param {bigint} end @param {XaiStrIntMap} l2b @param {boolean} isJtbl @param {boolean} trapSucc @param {boolean} entryP @param {bigint} ngc @param {bigint} used @param {bigint} defd @param {readonly unknown[]} callees @param {bigint} avail */
function xavAmirBlkArgPlain(imap, ins, op, idx, end, l2b, isJtbl, trapSucc, entryP, ngc, used, defd, callees, avail) {
  const [rm, wm, _xr, _xw] = xavAmirRwMasks(ins);
  const fullW = al_bool((!((op === 76n) || (op === 140n) || (op === 78n) || (op === 139n) || (op === 53n))));
  return xavAmirBlkArgSum(imap, al_wrap((idx + 1n)), end, l2b, isJtbl, trapSucc, entryP, ngc, (used | (rm & avail)), (al_truthy(fullW) ? (defd | (wm & 53199n)) : defd), callees);
}

/** Summarize every block `b` in `[b, nb)` of one MIR function into `!vec` slot `b` = `(vec use-mask def-mask succs callees)`. */
// local
/** @param {bigint} b @param {bigint} nb @param {XaiBlkVec} bmap @param {XaiInstVec} imap @param {readonly unknown[]} llist @param {XaiStrIntMap} l2b @param {string} fnName @param {bigint} ngc @param {boolean} hasJtbl @param {XaiJtblMap} jtblMap @param {readonly unknown[]} acc @param {boolean} acyc @param {readonly unknown[]} cl @unique acc: (!vec any) */
function xavAmirFnArgBlks(b, nb, bmap, imap, llist, l2b, fnName, ngc, hasJtbl, jtblMap, acc, acyc, cl) {
  if ((b >= nb)) {
    return [true, acc, acyc, cl];
  } else {
    const [succs, isJtbl, err, _dt] = xavAmirBlockSuccs(b, nb, bmap, imap, llist, l2b, fnName, hasJtbl, jtblMap);
    if ((!(err === null))) {
      return xavAmirFnArgBlks(al_wrap((b + 1n)), nb, bmap, imap, llist, l2b, fnName, ngc, hasJtbl, jtblMap, mapPut(acc, b, [53199n, 0n, null, null]), acyc, cl);
    } else {
      const br = al_at(bmap, b);
      const trapSucc = (
        pairp(succs)
          ? (
            (tail(succs) === null)
              ? (() => {
                const sbr = al_at(bmap, head(succs));
                return xavAmirTrapLeafBlkP(imap, head(sbr), tail(sbr), null);
              })()
              : null
          )
          : null
      );
      const [u, d, cs] = xavAmirBlkArgSum(imap, head(br), tail(br), l2b, isJtbl, trapSucc, al_bool((b === 0n)), ngc, 0n, 0n, null);
      return xavAmirFnArgBlks(al_wrap((b + 1n)), nb, bmap, imap, llist, l2b, fnName, ngc, hasJtbl, jtblMap, mapPut(acc, b, [u, d, succs, cs]), (al_truthy(acyc) ? xavAmirSuccsAfterP(succs, b) : null), (() => {
        const cl1 = ((cs === null) ? cl : xavAmirCsTgts(cs, cl));
        if (al_truthy(xavAmirHasBlkP(succs, 0n))) {
          return cons(fnName, cl1);
        } else {
          return cl1;
        }
      })());
    }
  }
}

/** True when block id `k` is in `succs`. */
// local
/** @param {XaiIntList} succs @param {bigint} k @returns {boolean} */
function xavAmirHasBlkP(succs, k) {
  if ((succs === null)) {
    return null;
  } else if ((head(succs) === k)) {
    return true;
  } else {
    return xavAmirHasBlkP(tail(succs), k);
  }
}

/** True when every successor block id in `succs` is greater than `b` (no back edge or self loop). */
// local
/** @param {XaiIntList} succs @param {bigint} b @returns {boolean} */
function xavAmirSuccsAfterP(succs, b) {
  if ((succs === null)) {
    return true;
  } else if ((head(succs) <= b)) {
    return null;
  } else {
    return xavAmirSuccsAfterP(tail(succs), b);
  }
}

/** Live-on-entry mask of block 0 under the current callee masks using a flat `!i64-vec` (slot `nb` = changed flag). */
// local
/** @param {bigint} nb @param {readonly unknown[]} bsum @param {XaiStrIntMap} masks @param {boolean} acyc @returns {bigint} */
function xavAmirFnLiveIn(nb, bsum, masks, acyc) {
  if ((nb <= 0n)) {
    return 0n;
  } else if (al_truthy(acyc)) {
    return al_vec_ref(xavAmirFnLivenessPass(al_wrap((nb - 1n)), nb, bsum, masks, new Array(al_idx(al_wrap((nb + 1n)))).fill(0n)), 0n);
  } else {
    return xavAmirFnLivenessFix(nb, bsum, masks, new Array(al_idx(al_wrap((nb + 1n)))).fill(0n), al_wrap((24n + nb)));
  }
}

/** Union the live-in masks `lin` (borrowed `&i64-vec`) of successor blocks `succs`. */
// local
/** @param {XaiIntList} succs @param {bigint[]} lin @param {bigint} acc @returns {bigint} */
function xavAmirSuccLiveOr(succs, lin, acc) {
  if ((succs === null)) {
    return acc;
  } else {
    return xavAmirSuccLiveOr(tail(succs), lin, (acc | al_vec_ref(lin, head(succs))));
  }
}

/** Fold the current callee masks `masks` over one block's `(tgt . avail)` callee list. */
// local
/** @param {readonly unknown[]} cs @param {XaiStrIntMap} masks @param {bigint} acc @returns {bigint} */
function xavAmirArgEdgesOr(cs, masks, acc) {
  if ((cs === null)) {
    return acc;
  } else {
    const c = head(cs);
    return xavAmirArgEdgesOr(tail(cs), masks, (acc | (al_map_get_or(masks, head(c), 53199n) & tail(c))));
  }
}

/** One in-place backward liveness pass over blocks `b` down to 0 on `!i64-vec` `lin` (sets `lin[nb] = 1` on change). */
// local
/** @param {bigint} b @param {bigint} nb @param {readonly unknown[]} bsum @param {XaiStrIntMap} masks @param {bigint[]} lin @unique lin: !i64-vec, -> !i64-vec @returns {bigint[]} */
function xavAmirFnLivenessPass(b, nb, bsum, masks, lin) {
  if ((b < 0n)) {
    return lin;
  } else {
    const v = al_at(bsum, b);
    const cs = al_at(v, 3n);
    const u = ((cs === null) ? al_at(v, 0n) : xavAmirArgEdgesOr(cs, masks, al_at(v, 0n)));
    const nv = (u | (xavAmirSuccLiveOr(al_at(v, 2n), lin, 0n) & (53199n & (al_at(v, 1n) ^ 65535n))));
    const ov = al_vec_ref(lin, b);
    if ((nv === ov)) {
      return xavAmirFnLivenessPass(al_wrap((b - 1n)), nb, bsum, masks, lin);
    } else {
      return xavAmirFnLivenessPass(al_wrap((b - 1n)), nb, bsum, masks, i64VecSet(i64VecSet(lin, b, nv), nb, 1n));
    }
  }
}

/** Iterate intra-procedural liveness to its fixed point in place on `!i64-vec` and return block 0's live-in mask. */
// local
/** @param {bigint} nb @param {readonly unknown[]} bsum @param {XaiStrIntMap} masks @param {bigint[]} lin @param {bigint} steps @unique lin: !i64-vec @returns {bigint} */
function xavAmirFnLivenessFix(nb, bsum, masks, lin, steps) {
  if ((steps <= 0n)) {
    return 53199n;
  } else {
    const lin2 = xavAmirFnLivenessPass(al_wrap((nb - 1n)), nb, bsum, masks, i64VecSet(lin, nb, 0n)); // !unique
    if ((al_vec_ref(lin2, nb) === 1n)) {
      return xavAmirFnLivenessFix(nb, bsum, masks, lin2, al_wrap((steps - 1n)));
    } else {
      return al_vec_ref(lin2, 0n);
    }
  }
}

/** True when some block in `[b, nb)` has a user callee. */
// local
/** @param {bigint} b @param {bigint} nb @param {readonly unknown[]} bsum @returns {boolean} */
function xavAmirFnHasCalleesP(b, nb, bsum) {
  if ((b >= nb)) {
    return null;
  } else if ((!(al_at(al_at(bsum, b), 3n) === null))) {
    return true;
  } else {
    return xavAmirFnHasCalleesP(al_wrap((b + 1n)), nb, bsum);
  }
}

/**
 * Minimum straight-line MV count over every `ret` of a function and its non-local tail callees: (values k callees);
 * an indirect tail jump that is no verified jump-table dispatch, or a tail transfer into the runtime, proves only 1.
 */
// local
/** @param {XaiInstVec} imap @param {bigint} i @param {bigint} n @param {XaiStrIntMap} l2b @param {bigint} mink @param {readonly unknown[]} tcallees */
function xavAmirFnMvScan(imap, i, n, l2b, mink, tcallees) {
  if (((i >= n) || (mink <= 1n))) {
    return [mink, tcallees];
  } else {
    const ins = al_at(imap, i);
    const op = head(ins);
    if ((op === 21n)) {
      const k = xavAmirRetMvKLoop(imap, al_wrap((i - 1n)), 16n, null, null, 0n);
      return xavAmirFnMvScan(imap, al_wrap((i + 1n)), n, l2b, ((k < mink) ? k : mink), tcallees);
    } else if (((op === 7n) || (op === 8n) || (op === 5n) || (op === 6n))) {
      const tgt = (((op === 5n) || (op === 6n)) ? xavI2(ins) : xavI1(ins));
      if ((l2b.has(xavLblKey(tgt)) || al_truthy(xavTrapLabelP(tgt)))) {
        return xavAmirFnMvScan(imap, al_wrap((i + 1n)), n, l2b, mink, tcallees);
      } else if ((stringp(tgt) && (!(al_truthy(stringEqAt(tgt, 0n, "rt_")))))) {
        return xavAmirFnMvScan(imap, al_wrap((i + 1n)), n, l2b, mink, cons(tgt, tcallees));
      } else {
        return [1n, null];
      }
    } else if ((op === 60n)) {
      const [_jl, tlbl] = xavAmirJtblLoadSite(imap, 0n, al_wrap((i - 1n)), xavI1(ins), 3n);
      if ((tlbl === null)) {
        return [1n, null];
      } else {
        return xavAmirFnMvScan(imap, al_wrap((i + 1n)), n, l2b, mink, tcallees);
      }
    } else {
      return xavAmirFnMvScan(imap, al_wrap((i + 1n)), n, l2b, mink, tcallees);
    }
  }
}

/**
 * Targets of one block's `(tgt . avail)` callee list consed onto `acc`, a self transfer included (a function that
 * reads r10 and calls or jumps to itself is a closure-environment sink, xav-amir-env-callers).
 */
// local
/** @param {readonly unknown[]} cs @returns {readonly unknown[]} */
function xavAmirCsTgts(cs, acc) {
  if ((cs === null)) {
    return acc;
  } else {
    return xavAmirCsTgts(tail(cs), cons(head(head(cs)), acc));
  }
}

/**
 * Per-function pre-pass: index one well-formed MIR function entry (kept in `icache` for xav-amir-verify-fn) and fold
 * its argument-liveness block summaries, local live-in mask and MV-count scan into `(masks cfgs mvmap edges)`, and
 * its references to other user functions (direct transfers, lea-rip entry addresses) and static closure records into
 * `xrefs` as `(fn callees erefs crefs)` (xav-amir-env-callers, xav-env-ungrounded, xav-sclo-roots).
 */
// local
/** @param {XaiStrIntMap} masks @param {readonly unknown[]} cfgs @param {XaiStrIntMap} mvmap @param {readonly unknown[]} edges @param {ReadonlyMap<unknown, unknown>} icache @param {readonly unknown[]} xrefs */
function xavAmirInterprocFn(fe, masks, cfgs, mvmap, edges, icache, xrefs) {
  const fnName = al_str(nth(0n, fe));
  const idxRes = xavIndexFn(nth(4n, fe));
  const n = nth(0n, idxRes);
  const imap = nth(1n, idxRes);
  const bmap = nth(2n, idxRes);
  const nb = nth(3n, idxRes);
  const l2b = nth(4n, idxRes);
  const llist = nth(5n, idxRes);
  const hasJtbl = al_bool((xavListLen(fe) === 6n));
  const jmap = (
    al_truthy(hasJtbl)
      ? (() => {
        const [jok, _je, jm, _cl] = xavAmirBuildJtblMap(nth(5n, fe), l2b, fnName, new Map(), new Map());
        if (al_truthy(jok)) {
          return jm;
        } else {
          return new Map();
        }
      })()
      : new Map()
  );
  const [okS, bsum, acyc, cl] = xavAmirFnArgBlks(0n, nb, bmap, imap, llist, l2b, fnName, nth(1n, fe), hasJtbl, jmap, new Array(al_idx(nb)).fill(null), true, null);
  const [mk, tcs] = xavAmirFnMvScan(imap, 0n, n, l2b, 5n, null);
  const m0 = (al_truthy(okS) ? xavAmirFnLiveIn(nb, bsum, masks, acyc) : 53199n);
  const initK = ((mk <= 1n) ? 1n : ((mk > 4n) ? ((tcs === null) ? 1n : 4n) : mk));
  const er = nth(9n, idxRes);
  const cr = nth(10n, idxRes);
  return [mapPut(masks, fnName, m0), (
    (al_truthy(okS) && al_truthy(xavAmirFnHasCalleesP(0n, nb, bsum)))
      ? cons([fnName, nb, bsum, acyc], cfgs)
      : cfgs
  ), ((initK > 1n) ? mapPut(mvmap, fnName, initK) : mvmap), (((initK > 1n) && (!(tcs === null))) ? cons(cons(fnName, tcs), edges) : edges), mapPut(icache, fnName, idxRes), (((cl === null) && (er === null) && (cr === null)) ? xrefs : cons([fnName, cl, er, cr], xrefs))];
}

/**
 * Run the Analysis 1 bounds check (xav-amir-fn-bounds-err with the local labels of `llmaps`, rt context `bx` =
 * `(fn-entries code-lbls strict-p)`) and then xav-amir-interproc-fn over every function entry in order, so each
 * function's code is walked while it is cache-hot and the summaries only ever read operands that passed the check:
 * (values berr masks cfgs mvmap edges icache xrefs), berr the first bounds error (the walk stops there).
 */
// local
/** @param {readonly unknown[]} fents @param {readonly unknown[]} llmaps @param {readonly unknown[]} bx @param {XaiStrIntMap} masks @param {readonly unknown[]} cfgs @param {XaiStrIntMap} mvmap @param {readonly unknown[]} edges @param {ReadonlyMap<unknown, unknown>} icache @param {readonly unknown[]} xrefs */
function xavAmirInterprocInit(fents, llmaps, bx, masks, cfgs, mvmap, edges, icache, xrefs) {
  if ((fents === null)) {
    return [null, masks, cfgs, mvmap, edges, icache, xrefs];
  } else {
    const berr = xavAmirFnBoundsErr(
      head(fents),
      (pairp(llmaps) ? head(llmaps) : null),
      nth(0n, bx),
      nth(1n, bx),
      nth(2n, bx),
      ((xavListLen(bx) >= 4n) ? nth(3n, bx) : null)
    );
    if ((!(berr === null))) {
      return [berr, masks, cfgs, mvmap, edges, icache, xrefs];
    } else {
      const [m1, c1, v1, e1, i1, x1] = xavAmirInterprocFn(head(fents), masks, cfgs, mvmap, edges, icache, xrefs);
      return xavAmirInterprocInit(tail(fents), (pairp(llmaps) ? tail(llmaps) : null), bx, m1, c1, v1, e1, i1, x1);
    }
  }
}

/** One inter-procedural least-fixed-point pass of the argument masks over the summaries `cfgs`: (values masks chg). */
// local
/** @param {readonly unknown[]} cfgs @param {XaiStrIntMap} masks @param {boolean} chg */
function xavAmirArgMasksPass(cfgs, masks, chg) {
  if ((cfgs === null)) {
    return [masks, chg];
  } else {
    const e = head(cfgs);
    const fn = nth(0n, e);
    const ov = al_map_get_or(masks, fn, 0n);
    const nv = (ov | xavAmirFnLiveIn(nth(1n, e), nth(2n, e), masks, nth(3n, e)));
    if ((nv === ov)) {
      return xavAmirArgMasksPass(tail(cfgs), masks, chg);
    } else {
      return xavAmirArgMasksPass(tail(cfgs), mapPut(masks, fn, nv), true);
    }
  }
}

/** Set every function of `cfgs` to the all-GPR mask 53199 (fail closed when the fixed point is not reached). */
// local
/** @param {readonly unknown[]} cfgs @param {XaiStrIntMap} masks @returns {XaiStrIntMap} */
function xavAmirArgMasksTop(cfgs, masks) {
  if ((cfgs === null)) {
    return masks;
  } else {
    return xavAmirArgMasksTop(tail(cfgs), mapPut(masks, nth(0n, head(cfgs)), 53199n));
  }
}

/**
 * Iterate the argument masks to their least fixed point; each pass grows some mask by a bit, so 16 bits per function
 * plus one bound it, and an unconverged result fails closed to 53199 for every function with callees.
 */
// local
/** @param {readonly unknown[]} cfgs @param {XaiStrIntMap} masks @param {bigint} steps @returns {XaiStrIntMap} */
function xavAmirArgMasksFix(cfgs, masks, steps) {
  if ((steps <= 0n)) {
    return xavAmirArgMasksTop(cfgs, masks);
  } else {
    const [m2, chg] = xavAmirArgMasksPass(cfgs, masks, null);
    if (al_truthy(chg)) {
      return xavAmirArgMasksFix(cfgs, m2, al_wrap((steps - 1n)));
    } else {
      return m2;
    }
  }
}

/** Minimum MV count over the tail callees `tcs` (an unknown callee counts as 1). */
// local
/** @param {readonly unknown[]} tcs @param {XaiStrIntMap} mvmap @param {bigint} acc @returns {bigint} */
function xavAmirMvMinTcs(tcs, mvmap, acc) {
  if (((tcs === null) || (acc <= 1n))) {
    return acc;
  } else {
    const ck = al_map_get_or(mvmap, head(tcs), 1n);
    return xavAmirMvMinTcs(tail(tcs), mvmap, ((ck < acc) ? ck : acc));
  }
}

/** One greatest-fixed-point pruning pass of `fn-mv-min` over the tail-call edges: (values mvmap chg). */
// local
/** @param {readonly unknown[]} edges @param {XaiStrIntMap} mvmap @param {boolean} chg */
function xavAmirMvMinPass(edges, mvmap, chg) {
  if ((edges === null)) {
    return [mvmap, chg];
  } else {
    const e = head(edges);
    const fn = head(e);
    const ov = al_map_get_or(mvmap, fn, 1n);
    const nv = xavAmirMvMinTcs(tail(e), mvmap, ov);
    if ((nv === ov)) {
      return xavAmirMvMinPass(tail(edges), mvmap, chg);
    } else {
      return xavAmirMvMinPass(tail(edges), ((nv <= 1n) ? mapDel(mvmap, fn) : mapPut(mvmap, fn, nv)), true);
    }
  }
}

/** Iterate `fn-mv-min` pruning to convergence; an unconverged result fails closed to the empty map (every count 1). */
// local
/** @param {readonly unknown[]} edges @param {XaiStrIntMap} mvmap @param {bigint} steps @returns {XaiStrIntMap} */
function xavAmirMvMinFix(edges, mvmap, steps) {
  if ((steps <= 0n)) {
    return new Map();
  } else {
    const [m2, chg] = xavAmirMvMinPass(edges, mvmap, null);
    if (al_truthy(chg)) {
      return xavAmirMvMinFix(edges, m2, al_wrap((steps - 1n)));
    } else {
      return m2;
    }
  }
}

/**
 * Seed every function of the dump with mask 0 (the least-fixed-point bottom); callees outside the dump default to 53199.
 * It runs before the bounds check of xav-amir-interproc-init, so a malformed (non-list) entry is skipped here.
 */
// local
/** @param {readonly unknown[]} fents @param {XaiStrIntMap} masks @returns {XaiStrIntMap} */
function xavAmirArgMasksSeed(fents, masks) {
  if ((!pairp(fents))) {
    return masks;
  } else if ((!pairp(head(fents)))) {
    return xavAmirArgMasksSeed(tail(fents), masks);
  } else {
    return xavAmirArgMasksSeed(tail(fents), mapPut(masks, al_str(nth(0n, head(fents))), 0n));
  }
}

/** True when `masks` marks user function `lbl` of this dump as reading r10 on entry (live-on-entry bit 1024). */
// local
/** @param {XaiStrIntMap} masks @returns {boolean} */
function xavAmirReadsR10P(lbl, masks) {
  return (
    stringp(lbl) &&
    (al_bool(masks.has(lbl)) && al_bool((!(((masks.get(lbl) ?? null) & 1024n) === 0n))))
  );
}

/** True when some target in `ts` reads r10 on entry (xav-amir-reads-r10-p). */
// local
/** @param {readonly unknown[]} ts @param {XaiStrIntMap} masks @returns {boolean} */
function xavAmirAnyR10ReaderP(ts, masks) {
  if ((ts === null)) {
    return null;
  } else if (al_truthy(xavAmirReadsR10P(head(ts), masks))) {
    return true;
  } else {
    return xavAmirAnyR10ReaderP(tail(ts), masks);
  }
}

/**
 * Functions of the `(fn callees erefs)` references `xrefs` with a direct transfer (a self transfer included) into
 * an r10-reading closure body under the final masks: CFI sinks, so their CFI words are tracked (xav-amir-verify-fn).
 */
// local
/** @param {readonly unknown[]} xrefs @param {XaiStrIntMap} masks @param {XaiStrSet} callers @returns {XaiStrSet} */
function xavAmirEnvCallers(xrefs, masks, callers) {
  if ((xrefs === null)) {
    return callers;
  } else {
    const x = head(xrefs);
    return xavAmirEnvCallers(tail(xrefs), masks, (
      al_truthy(xavAmirAnyR10ReaderP(nth(1n, x), masks))
        ? mapPut(callers, nth(0n, x), true)
        : callers
    ));
  }
}

/**
 * Reference graph `(fn . targets)` of every function entry of `fents`, the targets its direct transfers name and the
 * entries whose exact address it takes (the `xrefs` of xav-amir-interproc-fn), for xav-env-ungrounded.
 */
// local
/** @param {readonly unknown[]} fents @param {ReadonlyMap<unknown, unknown>} xm @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xavAmirEnvAdjl(fents, xm, acc) {
  if ((!pairp(fents))) {
    return acc;
  } else {
    const fn = (pairp(head(fents)) ? al_str(nth(0n, head(fents))) : "");
    return xavAmirEnvAdjl(tail(fents), xm, cons(cons(fn, al_map_get_or(xm, fn, null)), acc));
  }
}

/** Map from each function of `xrefs` to its callee and entry-address targets. */
// local
/** @param {readonly unknown[]} xrefs @param {ReadonlyMap<unknown, unknown>} m @returns {ReadonlyMap<unknown, unknown>} */
function xavAmirXrefsMap(xrefs, m) {
  if ((xrefs === null)) {
    return m;
  } else {
    const x = head(xrefs);
    return xavAmirXrefsMap(tail(xrefs), mapPut(m, nth(0n, x), xavAppendFast(nth(1n, x), nth(2n, x))));
  }
}

/** Functions of `fents` that read r10 on entry (xav-amir-reads-r10-p), as a set. */
// local
/** @param {readonly unknown[]} fents @param {XaiStrIntMap} masks @param {XaiStrSet} acc @returns {XaiStrSet} */
function xavAmirR10Readers(fents, masks, acc) {
  if ((!pairp(fents))) {
    return acc;
  } else {
    const fn = (pairp(head(fents)) ? al_str(nth(0n, head(fents))) : "");
    return xavAmirR10Readers(tail(fents), masks, (al_truthy(xavAmirReadsR10P(fn, masks)) ? mapPut(acc, fn, true) : acc));
  }
}

/**
 * True when `lbl` names the program's synthetic top-level entry, which the runtime start code calls by name
 * (`xfn___air_top_init*`, or the XAO `xa_top_*` / `xfn_xa_top_*` init of an object module).
 */
/** @returns {boolean} */
function xavAmirTopEntryLblP(lbl) {
  return (
    stringp(lbl)
      ? (
        (stringFind(lbl, "__air_top_init", 0n) >= 0n)
          ? true
          : al_or(stringEqAt(lbl, 0n, "xa_top_"), () => stringEqAt(lbl, 0n, "xfn_xa_top_"))
      )
      : null
  );
}

/**
 * True when `lbl` names an externally callable entry (`xfn:*` bare or object-prefixed, non-lambda `<objpfx>xfn_*`,
 * or C-ABI `alien_*`) whose entry or 0-capture static closure record another unit or C caller may invoke without a
 * verified closure environment (matching the cross-unit complement of xav-sclo-same-unit-p).
 */
/** @returns {boolean} */
function xavEnvExtEntryP(lbl) {
  return (
    stringp(lbl)
      ? al_or(
        xavAmirUserNsP(lbl, "xfn:"),
        () => al_or(
          xavStrStartsWithP(lbl, "alien_"),
          () => (
            (xavAmirObjpfxLen(lbl) > 0n)
              ? (
                al_truthy(xavAmirUserNsP(lbl, "xfn_"))
                  ? al_bool((!(al_truthy(xavAmirUserNsP(lbl, "xfn_lam_")))))
                  : null
              )
              : null
          )
        )
      )
      : null
  );
}

/**
 * True when another Tier A unit may branch to, call, or take the entry address of undefined code label `lbl`:
 * an externally callable Alien entry (xav-env-ext-entry-p), never a C-ABI `alien_*` wrapper, `rt_*`, or a
 * runtime-reserved namespace. Exact caller-side dual of xav-env-ext-entry-p.
 */
/** @returns {boolean} */
function xavEnvExtCallP(lbl) {
  return (
    stringp(lbl)
      ? (
        (!(al_truthy(xavStrStartsWithP(lbl, "rt_"))))
          ? (
            (!(al_truthy(xavStrStartsWithP(lbl, "alien_"))))
              ? ((!al_truthy(xavAmirRtReservedLblP(lbl))) ? xavEnvExtEntryP(lbl) : null)
              : null
          )
          : null
      )
      : null
  );
}

/**
 * True when `lbl` may be defined as a function entry in an AArch64 MIR dump: user code namespaces (`xfn_*` / `xfn:*`,
 * bare or behind an XAO object prefix), or (only for Tier B `a64-alien-s` Layer-0 leaf modules, `s-mode-p`) non-data,
 * non-local identifiers; never `rt_*`, runtime-reserved namespaces, or C/M4b trampolines (`main`, `alien_*`).
 */
/** @param {boolean} sModeP @returns {boolean} */
function xavA64FnLblOkP(lbl, sModeP) {
  return (
    stringp(lbl)
      ? (
        (al_len(lbl) > 0n)
          ? (
            (!(al_truthy(xavStrStartsWithP(lbl, "rt_"))))
              ? (
                (!al_truthy(xavAmirRtReservedLblP(lbl)))
                  ? (
                    (!al_truthy(xavAmirRtTrampCodeLblP(lbl)))
                      ? (
                        al_truthy(sModeP)
                          ? (al_bool((!al_truthy(xavA64DataLblP(lbl)))) && al_bool((!al_truthy(xavA64LocalLblP(lbl)))))
                          : al_or(xavAmirUserNsP(lbl, "xfn_"), () => xavAmirUserNsP(lbl, "xfn:"))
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

/**
 * Reverse edges of the reference graph `adjl` (`(fn . targets)` pairs) restricted to the functions of `nset`: a map
 * from each such target to its referrers other than itself.
 */
// local
/** @param {readonly unknown[]} adjl @param {XaiStrSet} nset @param {ReadonlyMap<unknown, unknown>} rev @returns {ReadonlyMap<unknown, unknown>} */
function xavEnvRev(adjl, nset, rev) {
  if ((adjl === null)) {
    return rev;
  } else {
    return xavEnvRev(tail(adjl), nset, xavEnvRevTgts(tail(head(adjl)), head(head(adjl)), nset, rev));
  }
}

/** xav-env-rev over the targets `ts` of function `fn`. */
// local
/** @param {readonly unknown[]} ts @param {XaiStrSet} nset @param {ReadonlyMap<unknown, unknown>} rev @returns {ReadonlyMap<unknown, unknown>} */
function xavEnvRevTgts(ts, fn, nset, rev) {
  if ((!pairp(ts))) {
    return rev;
  } else if ((al_equal(head(ts), fn) || (!nset.has(head(ts))))) {
    return xavEnvRevTgts(tail(ts), fn, nset, rev);
  } else {
    return xavEnvRevTgts(tail(ts), fn, nset, mapPut(rev, head(ts), cons(fn, al_map_get_or(rev, head(ts), null))));
  }
}

/** True when every label of `ls` is in `m`. */
// local
/** @param {readonly unknown[]} ls @returns {boolean} */
function xavEnvAllInP(ls, m) {
  if ((ls === null)) {
    return true;
  } else if ((!m.has(head(ls)))) {
    return null;
  } else {
    return xavEnvAllInP(tail(ls), m);
  }
}

/**
 * One pass of the dead-lambda greatest fixed point over the lambda names `ls`: drop from `dead` every lambda with a
 * referrer outside `dead`; (values dead changed).
 */
// local
/** @param {readonly unknown[]} ls @param {ReadonlyMap<unknown, unknown>} rev @param {XaiStrSet} dead @param {boolean} chg @returns {[XaiStrSet, boolean]} */
function xavEnvDeadPass(ls, rev, dead, chg) {
  if ((ls === null)) {
    return [dead, chg];
  } else if ((dead.has(head(ls)) && (!(al_truthy(xavEnvAllInP(al_map_get_or(rev, head(ls), null), dead)))))) {
    return xavEnvDeadPass(tail(ls), rev, mapDel(dead, head(ls)), true);
  } else {
    return xavEnvDeadPass(tail(ls), rev, dead, chg);
  }
}

/** Iterate xav-env-dead-pass until no lambda leaves `dead` (at most one pass per lambda plus one). */
// local
/** @param {readonly unknown[]} ls @param {ReadonlyMap<unknown, unknown>} rev @param {XaiStrSet} dead @param {bigint} k @returns {XaiStrSet} */
function xavEnvDeadFix(ls, rev, dead, k) {
  const [d2, chg] = xavEnvDeadPass(ls, rev, dead, null);
  if ((al_truthy(chg) && (k > 0n))) {
    return xavEnvDeadFix(ls, rev, d2, al_wrap((k - 1n)));
  } else {
    return d2;
  }
}

/** Forward closure of the grounded set `g` from the worklist `wl` over the reference map `adj`. */
// local
/** @param {readonly unknown[]} wl @param {ReadonlyMap<unknown, unknown>} adj @param {XaiStrSet} g @returns {XaiStrSet} */
function xavEnvGround(wl, adj, g) {
  if ((wl === null)) {
    return g;
  } else {
    const [g2, wl2] = xavEnvGroundTgts(al_map_get_or(adj, head(wl), null), g, tail(wl));
    return xavEnvGround(wl2, adj, g2);
  }
}

/** Add the targets `ts` not yet in `g` to `g` and to the worklist `wl`: (values g wl). */
// local
/** @param {readonly unknown[]} ts @param {XaiStrSet} g @param {readonly unknown[]} wl @returns {[XaiStrSet, readonly unknown[]]} */
function xavEnvGroundTgts(ts, g, wl) {
  if ((!pairp(ts))) {
    return [g, wl];
  } else if (g.has(head(ts))) {
    return xavEnvGroundTgts(tail(ts), g, wl);
  } else {
    return xavEnvGroundTgts(tail(ts), mapPut(g, head(ts), true), cons(head(ts), wl));
  }
}

/**
 * Environment readers of the reference graph `adjl` (`(fn . targets)` for every function of the dump) with no verified
 * producer: maps each refused reader name (`readers`) to `t` when it is the named program entry
 * (xav-amir-top-entry-lbl-p), an externally callable entry (xav-env-ext-entry-p), or ungrounded (no non-reader outside
 * the dead lambdas reaches it, unless dead itself), and to `'wp-top` when it is a locally grounded bare whole-program
 * top-level function (`xfn_*` outside `xfn_lam_*`, which the host can enter via its static closure record or C/lib
 * trampoline). O(V + E) apart from the dead-lambda fixpoint.
 */
/** @param {readonly unknown[]} adjl @param {XaiStrSet} readers @returns {ReadonlyMap<unknown, unknown>} */
function xavEnvUngrounded(adjl, readers) {
  const nset = xavListFold(
    ((acc, c) => {
      return mapPut(acc, head(c), true);
    }),
    new Map(),
    adjl
  );
  const adj = xavListFold(
    ((acc, c) => {
      return mapPut(acc, head(c), tail(c));
    }),
    new Map(),
    adjl
  );
  const rev = xavEnvRev(adjl, nset, new Map());
  const lams = xavListFold(
    ((acc, c) => {
      if (al_truthy(xavAmirUserNsP(head(c), "xfn_lam_"))) {
        return cons(head(c), acc);
      } else {
        return acc;
      }
    }),
    null,
    adjl
  );
  const dead = xavEnvDeadFix(lams, rev, xavListFold(
    ((acc, l) => {
      return mapPut(acc, l, true);
    }),
    new Map(),
    lams
  ), al_wrap((xavListLen(lams) + 1n)));
  const seeds = xavListFold(
    ((acc, c) => {
      if ((readers.has(head(c)) || dead.has(head(c)))) {
        return acc;
      } else {
        return cons(head(c), acc);
      }
    }),
    null,
    adjl
  );
  const g = xavEnvGround(seeds, adj, xavListFold(
    ((acc, l) => {
      return mapPut(acc, l, true);
    }),
    new Map(),
    seeds
  ));
  return xavListFold(
    ((acc, c) => {
      const fn = head(c);
      if ((!readers.has(fn))) {
        return acc;
      } else if ((al_truthy(xavAmirTopEntryLblP(fn)) ||
        al_truthy(xavEnvExtEntryP(fn)) ||
        ((!g.has(fn)) && (!dead.has(fn))))) {
        return mapPut(acc, fn, true);
      } else if ((al_truthy(xavAmirUserNsP(fn, "xfn_")) && (!(al_truthy(xavAmirUserNsP(fn, "xfn_lam_")))))) {
        return mapPut(acc, fn, sym("wp-top"));
      } else {
        return acc;
      }
    }),
    new Map(),
    adjl
  );
}

/**
 * True when `lbl` names a static closure record of the user namespace (`xclo_*` / `xclo:*`, bare or behind an object
 * prefix, xav-amir-user-ns-p).
 */
/** @returns {boolean} */
function xavScloLblP(lbl) {
  return (stringp(lbl) ? al_or(xavAmirUserNsP(lbl, "xclo_"), () => xavAmirUserNsP(lbl, "xclo:")) : null);
}

/**
 * Index `k` of the `<digits>` that end `lbl` at `n` when its rest from `i` is `lam_t_<digits>` or
 * `lam_f<digits>_<digits>` (a lifted-lambda record), else -1.
 */
// local
/** @param {string} lbl @param {bigint} i @param {bigint} n @returns {bigint} */
function xavScloLamIdx(lbl, i, n) {
  if ((!((al_wrap((i + 5n)) < n) && al_truthy(stringEqAt(lbl, i, "lam_"))))) {
    return -1n;
  } else if (al_truthy(stringEqAt(lbl, al_wrap((i + 4n)), "t_"))) {
    const k = al_wrap((i + 6n));
    if (((k < n) && (xavAmirDigitEnd(lbl, k, n) === n))) {
      return k;
    } else {
      return -1n;
    }
  } else if (al_truthy(stringEqAt(lbl, al_wrap((i + 4n)), "f"))) {
    const e = xavAmirDigitEnd(lbl, al_wrap((i + 5n)), n);
    if (((e > al_wrap((i + 5n))) &&
      (al_wrap((e + 1n)) < n) &&
      (al_at(lbl, e) === 95n) &&
      (xavAmirDigitEnd(lbl, al_wrap((e + 1n)), n) === n))) {
      return al_wrap((e + 1n));
    } else {
      return -1n;
    }
  } else {
    return -1n;
  }
}

/**
 * Function labels static closure record `lbl` may hold under the compiler's naming (the lambda body and, for an
 * `xclo_lam_*` record, also the plain `xfn_lam_*` reading, so either spelling is checked), or nil when `lbl` is no
 * static closure record (xav-sclo-lbl-p).
 */
/** @returns {readonly unknown[]} */
function xavScloCodeLbls(lbl) {
  if ((!al_truthy(xavScloLblP(lbl)))) {
    return null;
  } else {
    const p = xavAmirObjpfxLen(lbl);
    const n = al_len(lbl);
    const pf = al_sub(lbl, 0n, p);
    const rest = al_sub(lbl, al_wrap((p + 5n)), n);
    if (al_truthy(stringEqAt(lbl, p, "xclo:"))) {
      return [(pf + "xfn:" + rest)];
    } else {
      const k = xavScloLamIdx(lbl, al_wrap((p + 5n)), n);
      const direct = (pf + "xfn_" + rest);
      if ((k < 0n)) {
        return [direct];
      } else {
        return [(pf + "xfn_lam_" + al_sub(lbl, k, n)), direct];
      }
    }
  }
}

/** First label of `ls` in `m`, or nil. */
// local
function xavScloFirstIn(ls, m) {
  if ((ls === null)) {
    return null;
  } else if (m.has(head(ls))) {
    return head(ls);
  } else {
    return xavScloFirstIn(tail(ls), m);
  }
}

/**
 * True when static closure record `lbl` must hold a function of the dump itself: any lambda record (`<pfx>xclo_lam_*`,
 * since the entire lambda namespace is private to its unit and never externally callable) or an unprefixed `xclo_*`
 * record. Exact complement of xav-env-ext-entry-p on user static closure records: only non-lambda `<pfx>xclo_*` or
 * exported `xclo:` records may name code outside the dump in Tier A.
 */
// local
/** @param {string} lbl @returns {boolean} */
function xavScloSameUnitP(lbl) {
  const p = xavAmirObjpfxLen(lbl);
  return (
    al_truthy(stringEqAt(lbl, p, "xclo_"))
      ? ((p === 0n) ? true : stringEqAt(lbl, p, "xclo_lam_"))
      : null
  );
}

/**
 * Why the dump may not materialize static closure record `lbl`, or nil: its function (xav-sclo-code-lbls) reads the
 * closure environment register `env` on entry (`readers`), or it is none of the dump's functions `fns` while the record
 * is a same-unit one (xav-sclo-same-unit-p) or Tier B (`strict-p`) is on. In Tier A a top-level record of another unit
 * names an externally callable entry (xav-env-ext-entry-p), which that unit forbids from reading the environment.
 */
/** @param {XaiStrSet} readers @param {string} env @param {boolean} strictP @returns {(string | null)} */
function xavScloErr(lbl, fns, readers, env, strictP) {
  const cs = xavScloCodeLbls(lbl);
  const rd = xavScloFirstIn(cs, readers);
  if ((cs === null)) {
    return null;
  } else if ((!(rd === null))) {
    return ("static closure record " + lbl + " materialized for " + rd + ", which reads " + env + " as its closure environment (its captured slots lie past the 0-capture static record)");
  } else if (((xavScloFirstIn(cs, fns) === null) && (al_truthy(strictP) || al_truthy(xavScloSameUnitP(lbl))))) {
    return ("static closure record " + lbl + " of a function this dump does not define");
  } else {
    return null;
  }
}

/**
 * First refusal (xav-sclo-err) among the static closure labels `ls` (a function's lea-rip `(idx . lbl)` records when
 * `pairs`, else its AArch64 transfer and `adr-lbl` targets, of which only static closure records count), or nil.
 */
// local
/** @param {readonly unknown[]} ls @param {boolean} pairs @param {XaiStrSet} readers @param {string} env @param {boolean} strictP @returns {(string | null)} */
function xavScloFirstErr(ls, pairs, fns, readers, env, strictP) {
  if ((ls === null)) {
    return null;
  } else {
    const l = (al_truthy(pairs) ? tail(head(ls)) : head(ls));
    const e = (
      (stringp(l) && (stringFind(l, "xclo", 0n) >= 0n))
        ? xavScloErr(l, fns, readers, env, strictP)
        : null
    );
    if ((e === null)) {
      return xavScloFirstErr(tail(ls), pairs, fns, readers, env, strictP);
    } else if (al_truthy(pairs)) {
      return ("@" + al_str(head(head(ls))) + ": " + e);
    } else {
      return (": " + e);
    }
  }
}

/**
 * Environment roots `roots` (xav-env-ungrounded) plus every function of `refs` (`(fn . labels)` pairs, see
 * xav-sclo-first-err) that materializes a refused static closure record, mapped to its diagnostic suffix; a function
 * already rejected as a root keeps that diagnostic (xav-amir-verify-fn, xav-a64-verify-fns-loop report both after
 * the function's own body verifies).
 */
/** @param {readonly unknown[]} refs @param {boolean} pairs @param {XaiStrSet} readers @param {string} env @param {boolean} strictP @returns {ReadonlyMap<unknown, unknown>} */
function xavScloRoots(refs, pairs, fns, readers, env, strictP, roots) {
  if ((refs === null)) {
    return roots;
  } else {
    const fn = head(head(refs));
    const e = (roots.has(fn) ? null : xavScloFirstErr(tail(head(refs)), pairs, fns, readers, env, strictP));
    return xavScloRoots(tail(refs), pairs, fns, readers, env, strictP, ((e === null) ? roots : mapPut(roots, fn, e)));
  }
}

/**
 * Module-wide Analysis 1 bounds check fused with the inter-procedural summaries of a dump whose shape and labels
 * passed (xav-amir-dump-pre; `llmaps` its local label maps, `bx` = `(fn-entries code-lbls strict-p)`): (values berr
 * fn-amasks fn-mv-min icache env-callers env-roots env-ext), berr nil or the first bounds error (then no summary is
 * used), `icache` each function's xav-index-fn result, reused by xav-amir-verify-fn instead of indexing the function
 * twice, `env-callers` (xav-amir-env-callers), `env-roots` the r10 readers with no verified producer
 * (xav-env-ungrounded, value t) plus the functions materializing a refused static closure record (xav-sclo-roots,
 * value its diagnostic), and `env-ext` each r10 reader's capture extent (xav-amir-env-extents).
 */
/** @param {readonly unknown[]} fents @param {readonly unknown[]} llmaps @param {readonly unknown[]} bx @returns {[(string | null), XaiStrIntMap, XaiStrIntMap, ReadonlyMap<unknown, unknown>, XaiStrSet, ReadonlyMap<unknown, unknown>, XaiStrIntMap]} */
function xavAmirComputeInterproc(fents, llmaps, bx) {
  const [berr, masks0, cfgs, mvmap, edges, icache, xrefs] = xavAmirInterprocInit(fents, llmaps, bx, xavAmirArgMasksSeed(fents, new Map()), null, new Map(), null, new Map(), null);
  if ((!(berr === null))) {
    return [berr, new Map(), new Map(), new Map(), new Map(), new Map(), new Map()];
  } else {
    const nf = xavListLen(fents);
    const masks = (
      (cfgs === null)
        ? masks0
        : xavAmirArgMasksFix(cfgs, masks0, al_wrap((2n + al_wrap((16n * nf)))))
    );
    const readers = xavAmirR10Readers(fents, masks, new Map());
    return [null, masks, ((edges === null) ? mvmap : xavAmirMvMinFix(edges, mvmap, al_wrap((2n + al_wrap((3n * nf)))))), icache, xavAmirEnvCallers(xrefs, masks, new Map()), xavScloRoots(xavAmirScloRefs(xrefs, null), true, masks, readers, "r10", nth(2n, bx), xavEnvUngrounded(xavAmirEnvAdjl(fents, xavAmirXrefsMap(xrefs, new Map()), null), readers)), (
      (al_len(readers) === 0n)
        ? new Map()
        : xavAmirEnvExtents(fents, readers, icache, masks, new Map())
    )];
  }
}

/** `(fn . crefs)` pairs of the functions of `xrefs` (`(fn callees erefs crefs)`) that materialize static closure records. */
// local
/** @param {readonly unknown[]} xrefs @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xavAmirScloRefs(xrefs, acc) {
  if ((xrefs === null)) {
    return acc;
  } else {
    const x = head(xrefs);
    return xavAmirScloRefs(tail(xrefs), ((nth(3n, x) === null) ? acc : cons(cons(nth(0n, x), reverse(nth(3n, x))), acc)));
  }
}

/** Capture extent no allocation satisfies (an environment read at an unknown offset, or escaping): fail closed. */
/** @returns {bigint} */
function xavEnvUnbounded() {
  return 1073741824n;
}

/** Byte offset of an environment-derived pointer whose offset is unknown (xav-env-acc-ext makes any access unbounded). */
// local
/** @returns {bigint} */
function xavEnvUnk() {
  return 1099511627776n;
}

/**
 * Extent `ext` widened by an access of `w` bytes at byte offset `a` from the tagged environment pointer: the head
 * `[env - 4, env + 36)` holds no captured slot and slot k covers `[env + 36 + 8k, env + 44 + 8k)`; an access below the
 * head or at an unknown or huge offset is unbounded.
 */
// local
/** @param {bigint} ext @param {bigint} a @param {bigint} w @returns {bigint} */
function xavEnvAccExt(ext, a, w) {
  if (((a < -4n) || (a >= 1000000000n))) {
    return xavEnvUnbounded();
  } else if ((al_wrap((a + w)) <= 36n)) {
    return ext;
  } else {
    const k = (al_wrap((al_wrap((a + w)) + -29n)) >> 3n);
    if ((k > ext)) {
      return k;
    } else {
      return ext;
    }
  }
}

/** Environment byte offset of GPR `r` in extent state `s` (`(vec mask offsets)` over x0..x30 / rax..r15), or nil. */
// local
/** @param {readonly unknown[]} s */
function xavEnvOff(s, r) {
  if ((al_truthy(fixnump(r)) && (r >= 0n) && (r < 31n) && (!((al_at(s, 0n) & xavBit(r)) === 0n)))) {
    return ((al_at(s, 1n)).get(r) ?? null);
  } else {
    return null;
  }
}

/**
 * Extent state `s` with GPR `r` holding an environment pointer at offset `o` (none when `o` is nil); `s` itself when
 * nothing changes, so a join that adds nothing is recognized by identity (xav-env-prop).
 */
// local
/** @param {readonly unknown[]} s @param {bigint} r @returns {readonly unknown[]} */
function xavEnvPut(s, r, o) {
  const b = xavBit(r);
  if ((!(o === null))) {
    if (al_equal(xavEnvOff(s, r), o)) {
      return s;
    } else {
      return [(al_at(s, 0n) | b), mapPut(al_at(s, 1n), r, o)];
    }
  } else if (((al_at(s, 0n) & b) === 0n)) {
    return s;
  } else {
    return [(al_at(s, 0n) & (b ^ -1n)), mapDel(al_at(s, 1n), r)];
  }
}

/** Extent state `s` with no environment pointer left in the GPRs of mask `k`. */
// local
/** @param {readonly unknown[]} s @param {bigint} k @returns {readonly unknown[]} */
function xavEnvKill(s, k) {
  const hit = (al_at(s, 0n) & k);
  if ((hit === 0n)) {
    return s;
  } else {
    return [(al_at(s, 0n) & (hit ^ -1n)), xavA64DelMaskLoop(al_at(s, 1n), hit, 0n)];
  }
}

/** Extent state `s` with every GPR of mask `m` (from bit `r` up) holding an environment pointer of unknown offset. */
// local
/** @param {readonly unknown[]} s @param {bigint} m @param {bigint} r @returns {readonly unknown[]} */
function xavEnvUnkMask(s, m, r) {
  if (((m === 0n) || (r >= 31n))) {
    return s;
  } else if (((m & 1n) === 0n)) {
    return xavEnvUnkMask(s, (m >> 1n), al_wrap((r + 1n)));
  } else {
    return xavEnvUnkMask(xavEnvPut(s, r, xavEnvUnk()), (m >> 1n), al_wrap((r + 1n)));
  }
}

/**
 * Environment offset `o` (nil: none) shifted by the immediate `k`: unknown once it leaves [-10^9, 10^9] (an access there
 * is unbounded anyway, xav-env-acc-ext) or `k` is no fixnum, so no chain of shifts walks an unknown offset back.
 */
// local
function xavEnvShift(o, k) {
  if ((o === null)) {
    return null;
  } else if ((!(al_truthy(fixnump(k)) && (k < 1000000000n) && (k > -1000000000n)))) {
    return xavEnvUnk();
  } else {
    const r = al_wrap((o + k));
    if (((r > 1000000000n) || (r < -1000000000n))) {
      return xavEnvUnk();
    } else {
      return r;
    }
  }
}

/**
 * Join of two environment offsets (a CFG merge or a conditional move): one side's when the other holds none, else
 * the common offset or unknown.
 */
// local
function xavEnvJoinOff(a, b) {
  if ((a === null)) {
    return b;
  } else if ((b === null)) {
    return a;
  } else if ((a === b)) {
    return a;
  } else {
    return xavEnvUnk();
  }
}

/**
 * Extent state `a` joined with `b` from GPR `r` up (xav-env-join-off per register of `b`); `a` itself when it already
 * covers `b`.
 */
// local
/** @param {readonly unknown[]} a @param {readonly unknown[]} b @param {bigint} r @returns {readonly unknown[]} */
function xavEnvJoin(a, b, r) {
  if (((r >= 31n) || ((al_at(b, 0n) >> (r & 63n)) === 0n))) {
    return a;
  } else if (((al_at(b, 0n) & xavBit(r)) === 0n)) {
    return xavEnvJoin(a, b, al_wrap((r + 1n)));
  } else {
    return xavEnvJoin(xavEnvPut(a, r, xavEnvJoinOff(xavEnvOff(a, r), xavEnvOff(b, r))), b, al_wrap((r + 1n)));
  }
}

/** Merge the post-block state `s` into the in-states `ins-m` of successors `succs`, pushing each that grew onto `wl`. */
// local
/** @param {readonly unknown[]} succs @param {readonly unknown[]} s @param {ReadonlyMap<unknown, unknown>} insM @param {readonly unknown[]} wl @returns {[ReadonlyMap<unknown, unknown>, readonly unknown[]]} */
function xavEnvProp(succs, s, insM, wl) {
  if ((succs === null)) {
    return [insM, wl];
  } else {
    const sb = head(succs);
    const old = al_map_get_or(insM, sb, null);
    const j = ((old === null) ? s : xavEnvJoin(old, s, 0n));
    if (al_eq(j, old)) {
      return xavEnvProp(tail(succs), s, insM, wl);
    } else {
      return xavEnvProp(tail(succs), s, mapPut(insM, sb, j), cons(sb, wl));
    }
  }
}

/**
 * Extent step of a call (9 call / 59 call-r at `imap[i]`) from `s` (`masks` the live-on-entry masks of the dump's
 * functions): the caller-saved GPRs lose their environment pointers, and one passed in a register the callee reads (a
 * runtime routine's arguments, xav-amir-rt-use-mask; a user function's live-on-entry mask; a closure call's arguments,
 * xav-amir-clo-arity-mask, all six unless an arity guard proves fewer; never r10, whose closure environment only the
 * reader itself reads) may come back in the result registers rax, rcx, rdx and r8 at an unknown offset. A call
 * through an environment pointer is unbounded.
 */
// local
/** @param {readonly unknown[]} ins @param {readonly unknown[]} s @param {bigint} ext @param {XaiStrIntMap} masks @param {XaiInstVec} imap @param {bigint} i @returns {[readonly unknown[], bigint]} */
function xavEnvXCall(ins, s, ext, masks, imap, i) {
  const tgt = ((head(ins) === 9n) ? xavI1(ins) : null);
  const use = ((!stringp(tgt)) ? (
    al_truthy(fixnump(xavI1(ins)))
      ? xavAmirCloArityMask(imap, al_wrap((i - 1n)), xavI1(ins))
      : 966n
  ) : (al_truthy(stringEqAt(tgt, 0n, "rt_")) ? xavAmirRtUseMask(tgt) : (al_map_get_or(masks, tgt, 3015n) & 3015n)));
  if (al_equal(tgt, "rt_x64_wr_slow")) {
    if ((!(xavEnvOff(s, 10n) === null))) {
      return [s, xavEnvUnbounded()];
    } else {
      return [xavEnvKill(s, 3072n), ext];
    }
  } else if (((head(ins) === 59n) && (!(xavEnvOff(s, xavI1(ins)) === null)))) {
    return [s, xavEnvUnbounded()];
  } else if (((al_at(s, 0n) & use) === 0n)) {
    return [xavEnvKill(s, 4039n), ext];
  } else {
    return [xavEnvUnkMask(xavEnvKill(s, 4039n), 263n, 0n), ext];
  }
}

/**
 * Environment registers written by non-memory instruction `ins` that reads one: `mov` copies the source's offset,
 * `lea d, [b + k]` and `add` / `sub d, imm` shift it, `cmov` joins both sides, and any other write (ALU, setcc,
 * partial or implicit, over the fail-closed write superset) may hold an environment-derived word of unknown offset.
 */
// local
/** @param {readonly unknown[]} ins @param {bigint} op @param {readonly unknown[]} s @returns {readonly unknown[]} */
function xavEnvXDef(ins, op, s) {
  switch (op) {
    case 1n:
    {
      return xavEnvPut(s, xavI1(ins), xavEnvOff(s, xavI2(ins)));
    }
    case 14n:
    {
      return xavEnvPut(s, xavI1(ins), xavEnvShift(xavEnvOff(s, xavI2(ins)), xavI3(ins)));
    }
    case 11n:
    {
      return xavEnvPut(s, xavI1(ins), xavEnvShift(xavEnvOff(s, xavI1(ins)), xavI2(ins)));
    }
    case 12n:
    {
      return xavEnvPut(s, xavI1(ins), xavEnvShift(xavEnvOff(s, xavI1(ins)), (al_truthy(fixnump(xavI2(ins))) ? al_wrap((0n - xavI2(ins))) : null)));
    }
    case 76n:
    {
      return xavEnvPut(s, xavI2(ins), xavEnvJoinOff(xavEnvOff(s, xavI2(ins)), xavEnvOff(s, xavI3(ins))));
    }
    default:
    {
      return xavEnvUnkMask(s, xavGprWriteSuperset(ins), 0n);
    }
  }
}

/**
 * GPR mask of the value operand x86-64 store `ins` (opcode `op`, xav-amir-mem-info kinds 3 and 4) writes to memory:
 * the source of a qword, partial, exchange or add store, rax too for cmpxchg, so a store of the base register itself
 * (`mov [r10 + 36], r10`) still stores that value.
 */
// local
/** @param {readonly unknown[]} ins @param {bigint} op @returns {bigint} */
function xavEnvXStoreSrc(ins, op) {
  const src = (al_truthy(fixnump(xavI3(ins))) ? xavBit(xavI3(ins)) : 0n);
  switch (op) {
    case 3n:
    case 39n:
    case 136n:
    case 144n:
    case 72n:
    case 73n:
    {
      return src;
    }
    case 74n:
    {
      return (1n | src);
    }
    default:
    {
      return 0n;
    }
  }
}

/**
 * xav-env-x-step for an instruction reading an environment register (GPR read mask `rm`, write mask `wm`, XMM write
 * mask `xw`): an access through one widens the extent (indexed: unbounded), an environment value stored (its own
 * base register included, xav-env-x-store-src), pushed, copied block-wise or moved into a vector register is
 * unbounded, a memory access defines its destinations with loaded words, and any other instruction derives its writes
 * (xav-env-x-def).
 */
// local
/** @param {readonly unknown[]} ins @param {bigint} op @param {readonly unknown[]} s @param {bigint} ext @param {bigint} rm @param {bigint} wm @param {bigint} xw @returns {[readonly unknown[], bigint]} */
function xavEnvXRead(ins, op, s, ext, rm, wm, xw) {
  const [mk, base, disp, w] = xavAmirMemInfo(ins);
  const bd = ((mk >= 1n) ? ((mk <= 5n) ? fixnump(base) : null) : null);
  const bo = (al_truthy(bd) ? xavEnvOff(s, base) : null);
  const vt = (al_at(s, 0n) & ((rm & ((al_truthy(bd) ? xavBit(base) : 0n) ^ -1n)) | (((mk === 3n) || (mk === 4n)) ? xavEnvXStoreSrc(ins, op) : 0n)));
  const ext1 = (((mk === 6n) || (mk === 7n)) ? xavEnvUnbounded() : ((bo === null) ? ext : xavEnvAccExt(ext, xavEnvShift(bo, disp), w)));
  if (((!(vt === 0n)) &&
    ((mk === 3n) ||
      (mk === 4n) ||
      (mk === 5n) ||
      (op === 17n) ||
      (op === 18n) ||
      (op === 71n) ||
      (op === 54n) ||
      (op === 55n) ||
      (op === 243n) ||
      (op === 244n) ||
      (!(xw === 0n))))) {
    return [s, xavEnvUnbounded()];
  } else if ((mk >= 1n)) {
    return [xavEnvKill(s, wm), ext1];
  } else {
    return [xavEnvXDef(ins, op, s), ext1];
  }
}

/** Extent step of x86-64 instruction `ins` = `imap[i]` from state `s` with extent `ext`: (values state extent). */
// local
/** @param {readonly unknown[]} ins @param {readonly unknown[]} s @param {bigint} ext @param {XaiStrIntMap} masks @param {XaiInstVec} imap @param {bigint} i @returns {[readonly unknown[], bigint]} */
function xavEnvXStep(ins, s, ext, masks, imap, i) {
  const op = head(ins);
  if (((op === 9n) || (op === 59n))) {
    return xavEnvXCall(ins, s, ext, masks, imap, i);
  } else if ((((op === 7n) || (op === 8n)) && al_equal(xavI1(ins), "rt_x64_wr_slow"))) {
    return [s, xavEnvUnbounded()];
  } else if ((op === 53n)) {
    if (((al_at(s, 0n) & 1989n) === 0n)) {
      return [xavEnvKill(s, 2051n), ext];
    } else {
      return [s, xavEnvUnbounded()];
    }
  } else {
    const [rm, wm, _xr, xw] = xavAmirRwMasks(ins);
    if (((al_at(s, 0n) & rm) === 0n)) {
      return [xavEnvKill(s, wm), ext];
    } else {
      return xavEnvXRead(ins, op, s, ext, rm, wm, xw);
    }
  }
}

/** xav-env-x-step over the instructions `imap[i..e)` of one block; a state without environment pointers stays so. */
// local
/** @param {XaiInstVec} imap @param {bigint} i @param {bigint} e @param {readonly unknown[]} s @param {bigint} ext @param {XaiStrIntMap} masks @returns {[readonly unknown[], bigint]} */
function xavEnvXBlk(imap, i, e, s, ext, masks) {
  if (((i >= e) || (al_at(s, 0n) === 0n) || (ext >= xavEnvUnbounded()))) {
    return [s, ext];
  } else {
    const [s2, e2] = xavEnvXStep(al_at(imap, i), s, ext, masks, imap, i);
    return xavEnvXBlk(imap, al_wrap((i + 1n)), e, s2, e2, masks);
  }
}

/**
 * Worklist of the x86-64 capture extent over the blocks of `cx` = `(vec imap bmap nb l2b llist fn-name has-jtbl
 * jtbl-map masks)` (in-states `ins-m`): the extent, unbounded when a reached block's successors are unresolved or `steps`
 * runs out.
 */
// local
/** @param {readonly unknown[]} wl @param {ReadonlyMap<unknown, unknown>} insM @param {bigint} ext @param {readonly unknown[]} cx @param {bigint} steps @returns {bigint} */
function xavEnvXWl(wl, insM, ext, cx, steps) {
  if ((wl === null)) {
    return ext;
  } else if (((steps <= 0n) || (ext >= xavEnvUnbounded()))) {
    return xavEnvUnbounded();
  } else {
    const b = head(wl);
    const br = al_at(al_at(cx, 1n), b);
    const [s2, e2] = xavEnvXBlk(al_at(cx, 0n), head(br), tail(br), (insM.get(b) ?? null), ext, al_at(cx, 8n));
    if ((al_at(s2, 0n) === 0n)) {
      return xavEnvXWl(tail(wl), insM, e2, cx, al_wrap((steps - 1n)));
    } else {
      const [succs, _ij, err, _dt] = xavAmirBlockSuccs(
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
      if ((!(err === null))) {
        return xavEnvUnbounded();
      } else {
        const [m2, wl2] = xavEnvProp(succs, s2, insM, tail(wl));
        return xavEnvXWl(wl2, m2, e2, cx, al_wrap((steps - 1n)));
      }
    }
  }
}

/**
 * Capture extent of the x86-64 r10 reader `fe` (its xav-index-fn result `idx-res`, `masks` the dump's live-on-entry
 * masks): r10 holds the environment at offset 0 on entry.
 */
// local
/** @param {XaiStrIntMap} masks @returns {bigint} */
function xavAmirEnvExtent(fe, idxRes, masks) {
  const fnName = al_str(nth(0n, fe));
  const nb = nth(3n, idxRes);
  const l2b = nth(4n, idxRes);
  const hasJtbl = al_bool((xavListLen(fe) === 6n));
  const jmap = (
    al_truthy(hasJtbl)
      ? (() => {
        const [jok, _je, jm, _cl] = xavAmirBuildJtblMap(nth(5n, fe), l2b, fnName, new Map(), new Map());
        if (al_truthy(jok)) {
          return jm;
        } else {
          return new Map();
        }
      })()
      : new Map()
  );
  if ((nb <= 0n)) {
    return xavEnvUnbounded();
  } else {
    return xavEnvXWl([0n], mapPut(new Map(), 0n, [xavBit(10n), mapPut(new Map(), 10n, 0n)]), 0n, [nth(1n, idxRes), nth(2n, idxRes), nb, l2b, nth(5n, idxRes), fnName, hasJtbl, jmap, masks], al_wrap((64n + al_wrap((40n * nb)))));
  }
}

/**
 * Capture extents of the r10 readers `readers` among the function entries `fents` (their xav-index-fn results in
 * `icache`, `masks` the live-on-entry masks), folded into `acc`: rt-tbls slot 12, read by xav-amir-alloc-clo-err.
 */
// local
/** @param {readonly unknown[]} fents @param {XaiStrSet} readers @param {ReadonlyMap<unknown, unknown>} icache @param {XaiStrIntMap} masks @param {XaiStrIntMap} acc @returns {XaiStrIntMap} */
function xavAmirEnvExtents(fents, readers, icache, masks, acc) {
  if ((!pairp(fents))) {
    return acc;
  } else {
    const fn = (pairp(head(fents)) ? al_str(nth(0n, head(fents))) : "");
    return xavAmirEnvExtents(tail(fents), readers, icache, masks, (
      (readers.has(fn) && icache.has(fn))
        ? mapPut(acc, fn, xavAmirEnvExtent(head(fents), (icache.get(fn) ?? null), masks))
        : acc
    ));
  }
}

/**
 * AArch64 memory operand of `ins` for the capture extent: (values base off width wb), `base` -1 when no GPR addresses
 * memory, `width` -1 for a register-offset, acquire / release, exclusive or atomic access (unbounded through an
 * environment pointer) and `wb` the base writeback of `ldp-post` / `stp-pre` (else 0).
 */
// local
/** @param {readonly unknown[]} ins @returns {[bigint, bigint, bigint, bigint]} */
function xavEnvAMem(ins) {
  const op = head(ins);
  switch (op) {
    case sym("ldr-x"):
    case sym("ldr-w"):
    case sym("ldrsw-x"):
    case sym("ldr-h"):
    case sym("ldrsh-x"):
    case sym("ldr-b"):
    case sym("ldrsb-x"):
    case sym("ldr-d"):
    case sym("ldr-s"):
    case sym("ldr-q"):
    case sym("ldur-x"):
    case sym("ldur-w"):
    case sym("ldursw-x"):
    case sym("ldur-h"):
    case sym("ldursh-x"):
    case sym("ldur-b"):
    case sym("ldursb-x"):
    case sym("ldur-d"):
    case sym("ldur-s"):
    case sym("ldur-q"):
    {
      return [xavI2(ins), xavI3(ins), xavA64LoadWidth(op), 0n];
    }
    case sym("ldp-off"):
    case sym("ldp-d-off"):
    case sym("ldp-q-off"):
    {
      return [xavI3(ins), xavA64LoadOff(ins), xavA64LoadWidth(op), 0n];
    }
    case sym("ldp-post"):
    {
      return [xavI3(ins), 0n, 16n, al_wrap((8n * xavI4(ins)))];
    }
    case sym("ldr-rx"):
    case sym("ldr-rw"):
    case sym("ldrsw-rx"):
    case sym("ldr-rh"):
    case sym("ldrsh-rx"):
    case sym("ldr-rb"):
    case sym("ldrsb-rx"):
    case sym("ldr-rd"):
    case sym("ldr-rs"):
    case sym("ldr-rq"):
    case sym("str-rx"):
    case sym("str-rw"):
    case sym("str-rh"):
    case sym("str-rb"):
    case sym("str-rd"):
    case sym("str-rs"):
    case sym("str-rq"):
    case sym("ldar-x"):
    case sym("ldar-w"):
    case sym("ldar-h"):
    case sym("ldar-b"):
    case sym("ldaxr-x"):
    case sym("ldaxr-w"):
    case sym("ldaxr-h"):
    case sym("ldaxr-b"):
    case sym("stlr-x"):
    case sym("stlr-w"):
    case sym("stlr-h"):
    case sym("stlr-b"):
    {
      return [xavI2(ins), 0n, -1n, 0n];
    }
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
      return [xavI3(ins), 0n, -1n, 0n];
    }
    default:
    {
      const [isSt, base, lo, hi] = xavA64StoreSpan(ins);
      if (al_truthy(isSt)) {
        return [base, lo, al_wrap((hi - lo)), (al_eq(op, sym("stp-pre")) ? lo : 0n)];
      } else {
        return [-1n, 0n, 0n, 0n];
      }
    }
  }
}

/**
 * AArch64 argument registers x0..x7 a direct call to `tgt` may read: the arguments of a runtime routine (its SysV
 * mask, xav-amir-rt-use-mask, mapped to x0..x5; a rax or r11 operand stands for all eight), else all eight.
 */
// local
/** @returns {bigint} */
function xavEnvAUseMask(tgt) {
  if ((!(stringp(tgt) && al_truthy(stringEqAt(tgt, 0n, "rt_"))))) {
    return 255n;
  } else if (al_equal(tgt, "rt_tail_guard_chk")) {
    return 1n;
  } else {
    const m = xavAmirRtUseMask(tgt);
    if ((!((m & 2049n) === 0n))) {
      return 255n;
    } else {
      return (((((m & 128n) === 0n) ? 0n : 1n) | (((m & 64n) === 0n) ? 0n : 2n)) | (((((m & 4n) === 0n) ? 0n : 4n) | (((m & 2n) === 0n) ? 0n : 8n)) | ((((m & 256n) === 0n) ? 0n : 16n) | (((m & 512n) === 0n) ? 0n : 32n))));
    }
  }
}

/**
 * Argument registers x0..x(K-1) of the closure call through `r` (code word phase `code`) before `imap[i + 1]`, the
 * analog of xav-amir-clo-arity-mask: `r` last written by the code-word load `ldur-x r c 4`, then `c` (followed through
 * `mov-rr` copies) past the arity guard `ldur-x t c 12; cmp-i t K; bcond ne` (K 0..8) or the zero-arity guard
 * `ldur-x t c 12; cbnz t` proves K arguments; a label, call, other write or the scan limit `rem` first leaves all
 * eight (255).
 */
/** @param {readonly unknown[]} imap @param {bigint} i @param {bigint} rem @param {bigint} r @param {boolean} code @returns {bigint} */
function xavEnvACloUse(imap, i, rem, r, code) {
  if (((i < 0n) || (rem < 0n))) {
    return 255n;
  } else {
    const ins = al_at(imap, i);
    const op = head(ins);
    if ((al_eq(op, sym("lbl")) || al_eq(op, sym("bl")) || al_eq(op, sym("blr")))) {
      return 255n;
    } else if (((!al_truthy(code)) && al_eq(op, sym("bcond")) && al_equal(xavI1(ins), "ne") && (i >= 2n))) {
      const cmp = al_at(imap, al_wrap((i - 1n)));
      const ld = al_at(imap, al_wrap((i - 2n)));
      if ((al_eq(head(cmp), sym("cmp-i")) &&
        al_eq(head(ld), sym("ldur-x")) &&
        al_equal(xavI1(cmp), xavI1(ld)) &&
        al_equal(xavI2(ld), r) &&
        al_equal(xavI3(ld), 12n) &&
        (!(al_equal(xavI1(ld), r))) &&
        al_truthy(fixnump(xavI2(cmp))) &&
        (xavI2(cmp) >= 0n) &&
        (xavI2(cmp) <= 8n))) {
        return al_wrap((xavBit(xavI2(cmp)) - 1n));
      } else {
        return xavEnvACloUse(imap, al_wrap((i - 1n)), al_wrap((rem - 1n)), r, code);
      }
    } else if (((!al_truthy(code)) &&
      al_eq(op, sym("cbnz")) &&
      (i >= 1n) &&
      al_truthy((() => {
        const ld = al_at(imap, al_wrap((i - 1n)));
        return (
          al_eq(head(ld), sym("ldur-x")) &&
          (
            al_equal(xavI1(ld), xavI1(ins)) &&
            (al_equal(xavI2(ld), r) && (al_equal(xavI3(ld), 12n) && al_bool((!(al_equal(xavI1(ld), r))))))
          )
        );
      })()))) {
      return 0n;
    } else if (((xavA64GprWriteMask(ins) & xavBit(r)) === 0n)) {
      return xavEnvACloUse(imap, al_wrap((i - 1n)), al_wrap((rem - 1n)), r, code);
    } else if ((al_truthy(code) &&
      al_eq(op, sym("ldur-x")) &&
      al_equal(xavI1(ins), r) &&
      al_equal(xavI3(ins), 4n) &&
      al_truthy(fixnump(xavI2(ins))) &&
      (xavI2(ins) < 31n) &&
      (!(al_equal(xavI2(ins), r))))) {
      return xavEnvACloUse(imap, al_wrap((i - 1n)), al_wrap((rem - 1n)), xavI2(ins), null);
    } else if (((!al_truthy(code)) &&
      al_eq(op, sym("mov-rr")) &&
      al_equal(xavI1(ins), r) &&
      al_truthy(fixnump(xavI2(ins))) &&
      (xavI2(ins) < 31n))) {
      return xavEnvACloUse(imap, al_wrap((i - 1n)), al_wrap((rem - 1n)), xavI2(ins), null);
    } else {
      return 255n;
    }
  }
}

/**
 * AArch64 analog of xav-env-x-call for `bl` / `blr` at `imap[i]`: the call clobbers its write mask, an environment
 * pointer in an argument register the callee may read (a runtime routine's arguments, a closure call's guarded arity,
 * else all eight; never x9) comes back in x0..x7 at an unknown offset, and a `blr` through one is unbounded.
 */
// local
/** @param {readonly unknown[]} ins @param {readonly unknown[]} s @param {bigint} ext @param {readonly unknown[]} imap @param {bigint} i @returns {[readonly unknown[], bigint]} */
function xavEnvACall(ins, s, ext, imap, i) {
  const use = (al_eq(head(ins), sym("bl")) ? xavEnvAUseMask(xavI1(ins)) : (al_truthy(fixnump(xavI1(ins))) ? xavEnvACloUse(imap, al_wrap((i - 1n)), 32n, xavI1(ins), true) : 255n));
  const k = xavEnvKill(s, xavA64GprWriteMask(ins));
  if ((al_eq(head(ins), sym("blr")) && (!(xavEnvOff(s, xavI1(ins)) === null)))) {
    return [s, xavEnvUnbounded()];
  } else if (((al_at(s, 0n) & use) === 0n)) {
    return [k, ext];
  } else {
    return [xavEnvUnkMask(k, 255n, 0n), ext];
  }
}

/**
 * Environment registers written by AArch64 instruction `ins` that reads one as a value and accesses no memory:
 * `mov-rr` copies, `add` / `sub` immediates shift (x31 is sp, never an environment pointer), `csel` joins both
 * sources, and any other write may hold an environment-derived word of unknown offset.
 */
// local
/** @param {readonly unknown[]} ins @param {readonly unknown[]} s @returns {readonly unknown[]} */
function xavEnvADef(ins, s) {
  const op = head(ins);
  const d = xavI1(ins);
  if ((!(al_truthy(fixnump(d)) && (d >= 0n) && (d < 31n)))) {
    return xavEnvUnkMask(s, xavA64GprWriteMask(ins), 0n);
  } else if (al_eq(op, sym("mov-rr"))) {
    return xavEnvPut(s, d, xavEnvOff(s, xavI2(ins)));
  } else if ((al_eq(op, sym("add-i")) ||
    al_eq(op, sym("sub-i")) ||
    al_eq(op, sym("add-i12")) ||
    al_eq(op, sym("sub-i12")))) {
    const k = xavI3(ins);
    const mag = (
      (al_truthy(fixnump(k)) && (al_eq(op, sym("add-i12")) || al_eq(op, sym("sub-i12"))))
        ? al_wrap((k * 4096n))
        : k
    );
    return xavEnvPut(s, d, xavEnvShift(xavEnvOff(s, xavI2(ins)), ((!al_truthy(fixnump(mag))) ? null : ((al_eq(op, sym("add-i")) || al_eq(op, sym("add-i12"))) ? mag : al_wrap((0n - mag))))));
  } else if (al_eq(op, sym("csel"))) {
    return xavEnvPut(s, d, xavEnvJoinOff(xavEnvOff(s, xavI2(ins)), xavEnvOff(s, xavI3(ins))));
  } else {
    return xavEnvUnkMask(s, xavA64GprWriteMask(ins), 0n);
  }
}

/**
 * Extent step of AArch64 instruction `ins` = `imap[i]` from state `s` (xav-env-x-step's analog): an access through an
 * environment pointer widens the extent (register-offset, ordered or atomic ones: unbounded), one stored, moved to a
 * global or into an FP/SIMD register is unbounded, a memory access defines its destinations with loaded words (a
 * writeback base keeps its pointer, shifted), and a value read defines through xav-env-a-def.
 */
// local
/** @param {readonly unknown[]} ins @param {readonly unknown[]} s @param {bigint} ext @param {readonly unknown[]} imap @param {bigint} i @returns {[readonly unknown[], bigint]} */
function xavEnvAStep(ins, s, ext, imap, i) {
  const op = head(ins);
  if ((al_eq(op, sym("bl")) || al_eq(op, sym("blr")))) {
    return xavEnvACall(ins, s, ext, imap, i);
  } else {
    const [base, off, w, wb] = xavEnvAMem(ins);
    const tv = (al_at(s, 0n) & xavA64GprValReadMask(ins));
    const bo = xavEnvOff(s, base);
    const ti = xavEnvOff(s, xavA64DynIndex(ins));
    if (((tv === 0n) && (bo === null) && (ti === null))) {
      return [xavEnvKill(s, xavA64GprWriteMask(ins)), ext];
    } else if (((w < 0n) || (!(ti === null)))) {
      return [s, xavEnvUnbounded()];
    } else if (((!(tv === 0n)) &&
      ((base >= 0n) ||
        al_eq(op, sym("adr-str-x")) ||
        al_eq(op, sym("fmov-dx")) ||
        al_eq(op, sym("fmov-sx")) ||
        al_eq(op, sym("scvtf-dx")) ||
        al_eq(op, sym("v-dup-gpr"))))) {
      return [s, xavEnvUnbounded()];
    } else if ((base >= 0n)) {
      const k = xavEnvKill(s, xavA64GprWriteMask(ins));
      return [(((wb === 0n) || (bo === null) || (base === 31n)) ? k : xavEnvPut(k, base, xavEnvShift(bo, wb))), ((bo === null) ? ext : xavEnvAccExt(ext, xavEnvShift(bo, off), w))];
    } else {
      return [xavEnvADef(ins, s), ext];
    }
  }
}

/** xav-env-a-step over `imap[i..e)` of one AArch64 block (a state without environment pointers stays so). */
// local
/** @param {readonly unknown[]} imap @param {bigint} i @param {bigint} e @param {readonly unknown[]} s @param {bigint} ext @returns {[readonly unknown[], bigint]} */
function xavEnvABlk(imap, i, e, s, ext) {
  if (((i >= e) || (al_at(s, 0n) === 0n) || (ext >= xavEnvUnbounded()))) {
    return [s, ext];
  } else {
    const [s2, e2] = xavEnvAStep(al_at(imap, i), s, ext, imap, i);
    return xavEnvABlk(imap, al_wrap((i + 1n)), e, s2, e2);
  }
}

/**
 * Worklist of the AArch64 capture extent over liveness CFG `cfg` (xav-a64-x9-cfg; its successors xav-a64-x9-succs,
 * every address-taken handler block included, so a handler sees what any block may hold).
 */
// local
/** @param {readonly unknown[]} wl @param {ReadonlyMap<unknown, unknown>} insM @param {bigint} ext @param {readonly unknown[]} cfg @param {bigint} steps @returns {bigint} */
function xavEnvAWl(wl, insM, ext, cfg, steps) {
  if ((wl === null)) {
    return ext;
  } else if (((steps <= 0n) || (ext >= xavEnvUnbounded()))) {
    return xavEnvUnbounded();
  } else {
    const b = head(wl);
    const imap = nth(0n, cfg);
    const bmap = nth(1n, cfg);
    const br = al_at(bmap, b);
    const [s2, e2] = xavEnvABlk(imap, head(br), tail(br), (insM.get(b) ?? null), ext);
    if ((al_at(s2, 0n) === 0n)) {
      return xavEnvAWl(tail(wl), insM, e2, cfg, al_wrap((steps - 1n)));
    } else {
      const [m2, wl2] = xavEnvProp(xavA64X9Succs(imap, bmap, b, nth(2n, cfg), nth(3n, cfg), nth(4n, cfg), nth(5n, cfg)), s2, insM, tail(wl));
      return xavEnvAWl(wl2, m2, e2, cfg, al_wrap((steps - 1n)));
    }
  }
}

/**
 * Capture extents of the x9 readers of `cfgs` (`(name . cfg)` pairs; `env` marks the readers, xav-a64-env-fn-p),
 * folded into `acc`: x9 holds the environment at offset 0 on entry.
 */
/** @param {readonly unknown[]} cfgs @param {XaiStrSet} env @param {XaiStrIntMap} acc @returns {XaiStrIntMap} */
function xavA64EnvExtents(cfgs, env, acc) {
  if ((cfgs === null)) {
    return acc;
  } else {
    const nm = head(head(cfgs));
    const cfg = tail(head(cfgs));
    return xavA64EnvExtents(tail(cfgs), env, (
      (pairp(cfg) && al_truthy(xavA64EnvFnP(nm, env)) && (nth(2n, cfg) > 0n))
        ? mapPut(acc, nm, xavEnvAWl([0n], mapPut(new Map(), 0n, [xavBit(9n), mapPut(new Map(), 9n, 0n)]), 0n, cfg, al_wrap((64n + al_wrap((40n * nth(2n, cfg)))))))
        : acc
    ));
  }
}

/**
 * The value the last same-block write of GPR `r` before `imap[i]` gave it (scanning back at most `rem` instructions,
 * following `mov-rr` copies): the label of an `adr-lbl` (`want-lbl`) or the constant of a `movz`, else nil (a label,
 * branch, call, any other write or the limit first).
 */
/** @param {readonly unknown[]} imap @param {bigint} i @param {bigint} r @param {bigint} rem @param {boolean} wantLbl */
function xavA64BlkRegSrc(imap, i, r, rem, wantLbl) {
  if (((i < 0n) || (rem < 0n))) {
    return null;
  } else {
    const ins = al_at(imap, i);
    const op = head(ins);
    if ((al_eq(op, sym("lbl")) ||
      al_eq(op, sym("bl")) ||
      al_eq(op, sym("blr")) ||
      al_truthy(xavA64TermOpP(op)))) {
      return null;
    } else if (((xavA64GprWriteMask(ins) & xavBit(r)) === 0n)) {
      return xavA64BlkRegSrc(imap, al_wrap((i - 1n)), r, al_wrap((rem - 1n)), wantLbl);
    } else if ((al_eq(op, sym("mov-rr")) && al_truthy(fixnump(xavI2(ins))) && (xavI2(ins) < 31n))) {
      return xavA64BlkRegSrc(imap, al_wrap((i - 1n)), xavI2(ins), al_wrap((rem - 1n)), wantLbl);
    } else if ((al_truthy(wantLbl) && al_eq(op, sym("adr-lbl")) && stringp(xavI2(ins)))) {
      return xavI2(ins);
    } else if (((!al_truthy(wantLbl)) &&
      al_eq(op, sym("movz")) &&
      al_truthy(fixnump(xavI2(ins))) &&
      al_truthy(fixnump(xavI3(ins))))) {
      return al_wrap((xavI2(ins) << (al_wrap((16n * xavI3(ins))) & 63n)));
    } else {
      return null;
    }
  }
}

/** GPR mask (x0..x30) of the registers AArch64 `ins` reads: its value operands plus its memory base and index. */
// local
/** @param {readonly unknown[]} ins @returns {bigint} */
function xavA64ArgReadMask(ins) {
  const [base, _o, _w, _wb] = xavEnvAMem(ins);
  const di = xavA64DynIndex(ins);
  return (xavA64GprValReadMask(ins) | ((((base >= 0n) && (base < 31n)) ? xavBit(base) : 0n) | (((di >= 0n) && (di < 31n)) ? xavBit(di) : 0n)));
}

/**
 * True when `imap[i..i+13)` (inside `[i, e)`) is the exact AArch64 `h.catch-ret` save/restore bracket around
 * `rt_arena_unwind_to` (`stp-pre` x0..x7 + x9/x30, `ldr-x 0 9 8; mov-rr 1 9; bl rt_arena_unwind_to`, `ldp-post` back),
 * which preserves `x0..x7` identically without consuming dead argument lanes.
 */
/** @param {readonly unknown[]} imap @param {bigint} i @param {bigint} e @returns {boolean} */
function xavA64ArenaUwBracketP(imap, i, e) {
  return (
    al_bool((al_wrap((i + 13n)) <= e)) &&
    (
      al_equal(al_at(imap, i), [sym("stp-pre"), 0n, 1n, 31n, -2n]) &&
      (
        al_equal(al_at(imap, al_wrap((i + 1n))), [sym("stp-pre"), 2n, 3n, 31n, -2n]) &&
        (
          al_equal(al_at(imap, al_wrap((i + 2n))), [sym("stp-pre"), 4n, 5n, 31n, -2n]) &&
          (
            al_equal(al_at(imap, al_wrap((i + 3n))), [sym("stp-pre"), 6n, 7n, 31n, -2n]) &&
            (
              al_equal(al_at(imap, al_wrap((i + 4n))), [sym("stp-pre"), 9n, 30n, 31n, -2n]) &&
              (
                al_equal(al_at(imap, al_wrap((i + 5n))), [sym("ldr-x"), 0n, 9n, 8n]) &&
                (
                  al_equal(al_at(imap, al_wrap((i + 6n))), [sym("mov-rr"), 1n, 9n]) &&
                  (
                    al_equal(al_at(imap, al_wrap((i + 7n))), [sym("bl"), "rt_arena_unwind_to"]) &&
                    (
                      al_equal(al_at(imap, al_wrap((i + 8n))), [sym("ldp-post"), 9n, 30n, 31n, 2n]) &&
                      (
                        al_equal(al_at(imap, al_wrap((i + 9n))), [sym("ldp-post"), 6n, 7n, 31n, 2n]) &&
                        (
                          al_equal(al_at(imap, al_wrap((i + 10n))), [sym("ldp-post"), 4n, 5n, 31n, 2n]) &&
                          (
                            al_equal(al_at(imap, al_wrap((i + 11n))), [sym("ldp-post"), 2n, 3n, 31n, 2n]) &&
                            al_equal(al_at(imap, al_wrap((i + 12n))), [sym("ldp-post"), 0n, 1n, 31n, 2n])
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

/**
 * True when `imap[s..i)` contains a multi-value count store `[x28 + 216]` (whose delivered lanes `x1..x(K-1)` were
 * already recorded by `xav-a64-arg-xfer-use`).
 */
// local
/** @param {readonly unknown[]} imap @param {bigint} s @param {bigint} i @returns {boolean} */
function xavA64BlkHasMvCntStoreP(imap, s, i) {
  if ((s >= i)) {
    return null;
  } else {
    const ins = al_at(imap, s);
    if ((pairp(ins) &&
      (al_eq(head(ins), sym("str-x")) || al_eq(head(ins), sym("stur-x"))) &&
      al_equal(xavI2(ins), 28n) &&
      al_equal(xavI3(ins), 216n))) {
      return true;
    } else {
      return xavA64BlkHasMvCntStoreP(imap, al_wrap((s + 1n)), i);
    }
  }
}

/**
 * Argument registers (x0..x7 mask) the transfer `ins` = `imap[i]` of the block starting at `s` passes beyond its value
 * operands to a non-user target: a runtime routine's arguments (rt_tail_guard: the arity guard of the code word in
 * x10), a closure call or tail its guarded arity (a verified jump-table `br` none; an inline catch unwind tail `x0`
 * once `[x28 + 216]` was stored in the block, else all eight), `ret` x0, a multi-value count store [x28 + 216] of an
 * adjacent `movz` count K x1..x(K-1) (else x1..x7); 0 for anything else.
 */
// local
/** @param {readonly unknown[]} imap @param {bigint} s @param {bigint} i @param {readonly unknown[]} ins @param {unknown} op @param {unknown} tgt @param {boolean} rt @returns {bigint} */
function xavA64ArgXferUse(imap, s, i, ins, op, tgt, rt) {
  if ((al_truthy(rt) && al_equal(tgt, "rt_tail_guard"))) {
    return xavEnvACloUse(imap, al_wrap((i - 1n)), 32n, 10n, true);
  } else if (al_truthy(rt)) {
    return xavEnvAUseMask(tgt);
  } else if (al_eq(op, sym("blr"))) {
    if (al_truthy(fixnump(xavI1(ins)))) {
      return xavEnvACloUse(imap, al_wrap((i - 1n)), 32n, xavI1(ins), true);
    } else {
      return 255n;
    }
  } else if (al_eq(op, sym("br"))) {
    const [jt, _l, _r] = xavA64MatchJtblBr(imap, s, i, xavI1(ins));
    if (al_truthy(jt)) {
      return 0n;
    } else if ((xavA64CatchUnwindLen(imap, s, al_wrap((i + 1n))) > 0n)) {
      if (al_truthy(xavA64BlkHasMvCntStoreP(imap, s, i))) {
        return 1n;
      } else {
        return 255n;
      }
    } else if (al_truthy(fixnump(xavI1(ins)))) {
      return xavEnvACloUse(imap, al_wrap((i - 1n)), 32n, xavI1(ins), true);
    } else {
      return 255n;
    }
  } else if (al_eq(op, sym("ret"))) {
    return 1n;
  } else if (((al_eq(op, sym("str-x")) || al_eq(op, sym("stur-x"))) &&
    al_equal(xavI2(ins), 28n) &&
    al_equal(xavI3(ins), 216n))) {
    const k = ((i > 0n) ? xavA64BlkRegSrc(imap, al_wrap((i - 1n)), xavI1(ins), 64n, null) : null);
    if ((al_truthy(fixnump(k)) && (k >= 1n) && (k <= 8n))) {
      return al_wrap((xavBit(k) - 2n));
    } else {
      return 254n;
    }
  } else {
    return 0n;
  }
}

/**
 * Return the bitmask of `x1..x7` saved by an ISR prologue store `ins = imap[i]` whose private frame slot is only
 * restored verbatim in pure epilogue tails (never read/aliased in the body, no `[x28 + 216]` MV count store).
 */
// local
/** @param {readonly unknown[]} imap @param {bigint} i @param {readonly unknown[]} ins @param {readonly unknown[]} bmap @param {XaiStrIntMap} l2b @returns {bigint} */
function xavA64ArgProSkip(imap, i, ins, bmap, l2b) {
  const op = head(ins);
  const n = al_len(imap);
  if (((al_eq(op, sym("stur-x")) || al_eq(op, sym("str-x"))) &&
    al_equal(xavI2(ins), 29n) &&
    al_truthy(fixnump(xavI1(ins))) &&
    al_truthy(fixnump(xavI3(ins))))) {
    const r = xavI1(ins);
    const sl = xavI3(ins);
    if (((r >= 1n) &&
      (r <= 7n) &&
      (sl >= -4096n) &&
      (sl <= -8n) &&
      al_truthy(xavA64RegSlotOkP(imap, 0n, n, i, sl, r, null, 0n, bmap, l2b)))) {
      return xavBit(r);
    } else {
      return 0n;
    }
  } else if ((al_eq(op, sym("stp-off")) &&
    al_equal(xavI3(ins), 29n) &&
    al_truthy(fixnump(xavI1(ins))) &&
    al_truthy(fixnump(xavI2(ins))) &&
    al_truthy(fixnump(xavI4(ins))) &&
    (!(al_equal(xavI1(ins), xavI2(ins)))))) {
    const r1 = xavI1(ins);
    const r2 = xavI2(ins);
    const sl = al_wrap((8n * xavI4(ins)));
    const m1 = (
      ((r1 >= 1n) &&
        (r1 <= 7n) &&
        (sl >= -4096n) &&
        (sl <= -8n) &&
        al_truthy(xavA64RegSlotOkP(imap, 0n, n, i, sl, r1, null, 0n, bmap, l2b)))
        ? xavBit(r1)
        : 0n
    );
    const m2 = (
      ((r2 >= 1n) &&
        (r2 <= 7n) &&
        (al_wrap((sl + 8n)) >= -4096n) &&
        (al_wrap((sl + 8n)) <= -8n) &&
        al_truthy(xavA64RegSlotOkP(imap, 0n, n, i, al_wrap((sl + 8n)), r2, null, 0n, bmap, l2b)))
        ? xavBit(r2)
        : 0n
    );
    return (m1 | m2);
  } else {
    return 0n;
  }
}

/**
 * Argument summary of AArch64 block `imap[i..e)` (start `s`): (values use def callees), `use` the x0..x7 it reads before
 * writing them, `def` those it writes (a call all eight) and `callees` its `(user-target . available-mask)` calls and
 * tail transfers (an `rt_tail_guard` to a same-block `adr-lbl x10` of a user function counts as one; a verified
 * `rt_arena_unwind_to` save/restore bracket is a transparent identity on `x0..x7`; pure ISR prologue saves of `x1..x7`
 * in block 0 restored only in epilogue tails do not count as argument reads).
 */
// local
/** @param {readonly unknown[]} imap @param {bigint} s @param {bigint} i @param {bigint} e @param {readonly unknown[]} bmap @param {XaiStrIntMap} l2b @param {boolean} entryP @param {bigint} use @param {bigint} def_2 @param {readonly unknown[]} cs @returns {[bigint, bigint, readonly unknown[]]} */
function xavA64ArgBlk(imap, s, i, e, bmap, l2b, entryP, use, def_2, cs) {
  if ((i >= e)) {
    return [use, def_2, cs];
  } else {
    const ins = al_at(imap, i);
    const op = head(ins);
    if ((al_eq(op, sym("stp-pre")) && al_truthy(xavA64ArenaUwBracketP(imap, i, e)))) {
      return xavA64ArgBlk(imap, s, al_wrap((i + 13n)), e, bmap, l2b, entryP, use, def_2, cs);
    } else {
      const avail = (255n & (def_2 ^ -1n));
      const tgt = (() => {
        switch (op) {
          case sym("b"):
          case sym("bl"):
          {
            return xavI1(ins);
          }
          case sym("bcond"):
          case sym("cbz"):
          case sym("cbnz"):
          {
            return xavI2(ins);
          }
          case sym("tbz"):
          case sym("tbnz"):
          {
            return xavI3(ins);
          }
          default:
          {
            return null;
          }
        }
      })();
      const far = (stringp(tgt) && al_bool((!l2b.has(xavLblKey(tgt)))));
      const rt = (al_truthy(far) ? stringEqAt(tgt, 0n, "rt_") : null);
      const tg = (
        (al_truthy(rt) && al_equal(tgt, "rt_tail_guard"))
          ? xavA64BlkRegSrc(imap, al_wrap((i - 1n)), 10n, 256n, true)
          : null
      );
      const tgu = (stringp(tg) && al_bool((!(al_truthy(stringEqAt(tg, 0n, "rt_"))))));
      const xu = (al_truthy(tgu) ? 0n : xavA64ArgXferUse(imap, s, i, ins, op, tgt, rt));
      const pskip = (al_truthy(entryP) ? xavA64ArgProSkip(imap, i, ins, bmap, l2b) : 0n);
      const rm = ((xavA64ArgReadMask(ins) & 255n) & (pskip ^ -1n));
      const u1 = (use | ((rm | xu) & avail));
      return xavA64ArgBlk(imap, s, al_wrap((i + 1n)), e, bmap, l2b, entryP, u1, (
        (al_eq(op, sym("bl")) || al_eq(op, sym("blr")))
          ? (def_2 | 255n)
          : (def_2 | (xavA64GprWriteMask(ins) & 255n))
      ), (al_truthy(tgu) ? cons(cons(tg, avail), cs) : ((al_truthy(far) && (!al_truthy(rt))) ? cons(cons(tgt, avail), cs) : cs)));
    }
  }
}

/**
 * Block summaries `(vec use def succs callees)` of liveness CFG `cfg` (xav-a64-x9-cfg) from block `b` up, consed onto
 * `acc` in reverse block order.
 */
// local
/** @param {readonly unknown[]} cfg @param {bigint} b @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xavA64ArgSums(cfg, b, acc) {
  if ((b >= nth(2n, cfg))) {
    return acc;
  } else {
    const imap = nth(0n, cfg);
    const bmap = nth(1n, cfg);
    const br = al_at(bmap, b);
    const [u, d, cs] = xavA64ArgBlk(imap, head(br), head(br), tail(br), bmap, nth(3n, cfg), al_bool((b === 0n)), 0n, 0n, null);
    return xavA64ArgSums(cfg, al_wrap((b + 1n)), cons(
      [u, d, xavA64X9Succs(imap, bmap, b, nth(2n, cfg), nth(3n, cfg), nth(4n, cfg), nth(5n, cfg)), cs],
      acc
    ));
  }
}

/**
 * Union of the argument masks of successors `succs` in `lin` (catch handlers of `addr` excluded: the unwinder enters
 * them with its own x0..x7) and of the `(callee . available)` contributions `cs` under the callee masks `masks`.
 */
// local
/** @param {readonly unknown[]} succs @param {readonly unknown[]} addr @param {ReadonlyMap<unknown, unknown>} lin @param {readonly unknown[]} cs @param {XaiStrIntMap} masks @returns {bigint} */
function xavA64ArgOut(succs, addr, lin, cs, masks) {
  return (xavListFold(
    ((acc, sb) => {
      if (al_truthy(xavAmirHasBlkP(addr, sb))) {
        return acc;
      } else {
        return (acc | al_map_get_or(lin, sb, 0n));
      }
    }),
    0n,
    succs
  ) | xavListFold(
    ((acc, c) => {
      return (acc | (al_map_get_or(masks, head(c), 255n) & tail(c)));
    }),
    0n,
    cs
  ));
}

/** One backward pass over the summaries `bs` (block `b` down to 0): (values lin changed). */
// local
/** @param {readonly unknown[]} bs @param {bigint} b @param {readonly unknown[]} addr @param {XaiStrIntMap} masks @param {ReadonlyMap<unknown, unknown>} lin @param {boolean} chg @returns {[ReadonlyMap<unknown, unknown>, boolean]} */
function xavA64ArgPass(bs, b, addr, masks, lin, chg) {
  if ((b < 0n)) {
    return [lin, chg];
  } else {
    const v = al_at(bs, b);
    const out = xavA64ArgOut(al_at(v, 2n), addr, lin, null, masks);
    const nv = (al_at(v, 0n) | (xavA64ArgOut(null, addr, lin, al_at(v, 3n), masks) | (out & (al_at(v, 1n) ^ -1n))));
    if (((nv & 255n) === al_map_get_or(lin, b, 0n))) {
      return xavA64ArgPass(bs, al_wrap((b - 1n)), addr, masks, lin, chg);
    } else {
      return xavA64ArgPass(bs, al_wrap((b - 1n)), addr, masks, mapPut(lin, b, (nv & 255n)), true);
    }
  }
}

/**
 * Entry argument mask of one function's summaries `bs` (`addr` its handler blocks) under callee masks `masks`: the
 * iterated backward passes, all eight when `k` passes do not converge.
 */
// local
/** @param {readonly unknown[]} bs @param {readonly unknown[]} addr @param {XaiStrIntMap} masks @param {ReadonlyMap<unknown, unknown>} lin @param {bigint} k @returns {bigint} */
function xavA64ArgFn(bs, addr, masks, lin, k) {
  const [l2, chg] = xavA64ArgPass(bs, al_wrap((al_len(bs) - 1n)), addr, masks, lin, null);
  if ((!al_truthy(chg))) {
    return al_map_get_or(l2, 0n, 0n);
  } else if ((k > 0n)) {
    return xavA64ArgFn(bs, addr, masks, l2, al_wrap((k - 1n)));
  } else {
    return 255n;
  }
}

/** Add unique valid in-module callees from `tgts` of caller `nm` into `callers` map and count them into `deg`. */
// local
/** @param {string} nm @param {readonly unknown[]} tgts @param {ReadonlyMap<unknown, unknown>} cfgm @param {XaiStrSet} seen @param {ReadonlyMap<unknown, unknown>} callers @param {bigint} deg @returns {[ReadonlyMap<unknown, unknown>, bigint]} */
function xavA64CgAddEdges(nm, tgts, cfgm, seen, callers, deg) {
  if ((tgts === null)) {
    return [callers, deg];
  } else {
    const t0 = head(tgts);
    if (((!stringp(t0)) || al_equal(t0, nm) || seen.has(t0) || (!cfgm.has(t0)))) {
      return xavA64CgAddEdges(nm, tail(tgts), cfgm, seen, callers, deg);
    } else {
      return xavA64CgAddEdges(nm, tail(tgts), cfgm, mapPut(seen, t0, true), mapPut(callers, t0, cons(nm, al_map_get_or(callers, t0, null))), al_wrap((deg + 1n)));
    }
  }
}

/** Build `(values callers outdeg)` across `cfgs` over in-module direct/address-taken edges (`nth 6 cfg`). */
// local
/** @param {readonly unknown[]} cfgs @param {ReadonlyMap<unknown, unknown>} cfgm @param {ReadonlyMap<unknown, unknown>} callers @param {XaiStrIntMap} outdeg @returns {[ReadonlyMap<unknown, unknown>, XaiStrIntMap]} */
function xavA64CgBuild(cfgs, cfgm, callers, outdeg) {
  if ((cfgs === null)) {
    return [callers, outdeg];
  } else {
    const c = head(cfgs);
    const nm = head(c);
    const cfg = tail(c);
    if ((!pairp(cfg))) {
      return xavA64CgBuild(tail(cfgs), cfgm, callers, outdeg);
    } else {
      const [c1, d] = xavA64CgAddEdges(nm, nth(6n, cfg), cfgm, new Map(), callers, 0n);
      return xavA64CgBuild(tail(cfgs), cfgm, c1, mapPut(outdeg, nm, d));
    }
  }
}

/** Decrement Kahn out-degrees for `cs` (callers of a finished callee), pushing newly zero-degree callers onto `qb`. */
// local
/** @param {readonly unknown[]} cs @param {XaiStrIntMap} outdeg @param {readonly unknown[]} qb @returns {[XaiStrIntMap, readonly unknown[]]} */
function xavA64CgKahnDec(cs, outdeg, qb) {
  if ((cs === null)) {
    return [outdeg, qb];
  } else {
    const c = head(cs);
    const d = al_wrap((al_map_get_or(outdeg, c, 1n) - 1n));
    return xavA64CgKahnDec(tail(cs), mapPut(outdeg, c, d), ((d === 0n) ? cons(c, qb) : qb));
  }
}

/** Kahn callee-first topological sort loop over FIFO queue `(qf, qb)`, returning `(values ord-rev done)`. */
// local
/** @param {readonly unknown[]} qf @param {readonly unknown[]} qb @param {ReadonlyMap<unknown, unknown>} callers @param {XaiStrIntMap} outdeg @param {readonly unknown[]} ordRev @param {XaiStrSet} done @returns {[readonly unknown[], XaiStrSet]} */
function xavA64CgKahnLoop(qf, qb, callers, outdeg, ordRev, done) {
  if (((qf === null) && (qb === null))) {
    return [ordRev, done];
  } else if ((qf === null)) {
    return xavA64CgKahnLoop(reverse(qb), null, callers, outdeg, ordRev, done);
  } else {
    const u = head(qf);
    if (done.has(u)) {
      return xavA64CgKahnLoop(tail(qf), qb, callers, outdeg, ordRev, done);
    } else {
      const [od1, qb1] = xavA64CgKahnDec(al_map_get_or(callers, u, null), outdeg, qb);
      return xavA64CgKahnLoop(tail(qf), qb1, callers, od1, cons(u, ordRev), mapPut(done, u, true));
    }
  }
}

/** Append any cyclic functions of `cfgs` not yet in `done` to `ord-rev` and return callee-first list. */
// local
/** @param {readonly unknown[]} cfgs @param {XaiStrSet} done @param {readonly unknown[]} ordRev @returns {readonly unknown[]} */
function xavA64CgAppendRem(cfgs, done, ordRev) {
  if ((cfgs === null)) {
    return reverse(ordRev);
  } else {
    const c = head(cfgs);
    const nm = head(c);
    return xavA64CgAppendRem(tail(cfgs), done, ((pairp(tail(c)) && (!done.has(nm))) ? cons(nm, ordRev) : ordRev));
  }
}

/**
 * Compute `(values order callers)` in O(V + E): `order` lists functions callee-before-caller via Kahn's algorithm
 * (appending cycle members last), and `callers` maps each callee name to its unique in-module callers.
 */
/** @param {readonly unknown[]} cfgs @param {ReadonlyMap<unknown, unknown>} cfgm @returns {[readonly unknown[], ReadonlyMap<unknown, unknown>]} */
function xavA64CgOrderCallers(cfgs, cfgm) {
  const [callers, outdeg] = xavA64CgBuild(cfgs, cfgm, new Map(), new Map());
  const q0 = xavListFold(
    ((acc, c) => {
      if ((pairp(tail(c)) && (al_map_get_or(outdeg, head(c), 1n) === 0n))) {
        return cons(head(c), acc);
      } else {
        return acc;
      }
    }),
    null,
    cfgs
  );
  const [ordRev, done] = xavA64CgKahnLoop(q0, null, callers, outdeg, null, new Map());
  return [xavA64CgAppendRem(cfgs, done, ordRev), callers];
}

/** Enqueue callers `cs` that exist in `smap` and are not yet in `inq` onto FIFO tail `qb`. */
// local
/** @param {readonly unknown[]} cs @param {ReadonlyMap<unknown, unknown>} smap @param {readonly unknown[]} qb @param {XaiStrSet} inq @returns {[readonly unknown[], XaiStrSet]} */
function xavA64WlPushNames(cs, smap, qb, inq) {
  if ((cs === null)) {
    return [qb, inq];
  } else {
    const c = head(cs);
    if ((inq.has(c) || (!smap.has(c)))) {
      return xavA64WlPushNames(tail(cs), smap, qb, inq);
    } else {
      return xavA64WlPushNames(tail(cs), smap, cons(c, qb), mapPut(inq, c, true));
    }
  }
}

/**
 * Amortized-O(1) FIFO worklist computing entry argument masks (x0..x7) in callee-first order; fails closed to 255 on
 * fuel exhaustion.
 */
// local
/** @param {readonly unknown[]} qf @param {readonly unknown[]} qb @param {XaiStrSet} inq @param {ReadonlyMap<unknown, unknown>} smap @param {ReadonlyMap<unknown, unknown>} callers @param {XaiStrIntMap} masks @param {readonly unknown[]} order @param {bigint} fuel @returns {XaiStrIntMap} */
function xavA64ArgWl(qf, qb, inq, smap, callers, masks, order, fuel) {
  if (((qf === null) && (qb === null))) {
    return masks;
  } else if ((fuel <= 0n)) {
    return xavListFold(
      ((acc, nm) => {
        return mapPut(acc, nm, 255n);
      }),
      masks,
      order
    );
  } else if ((qf === null)) {
    return xavA64ArgWl(reverse(qb), null, inq, smap, callers, masks, order, fuel);
  } else {
    const nm = head(qf);
    const qf1 = tail(qf);
    const inq1 = mapDel(inq, nm);
    const e = (smap.get(nm) ?? null);
    const ov = al_map_get_or(masks, nm, 0n);
    const nv = (ov | xavA64ArgFn(head(e), tail(e), masks, new Map(), al_wrap((2n + al_len(head(e))))));
    if ((nv === ov)) {
      return xavA64ArgWl(qf1, qb, inq1, smap, callers, masks, order, al_wrap((fuel - 1n)));
    } else {
      const [qb1, inq2] = xavA64WlPushNames(al_map_get_or(callers, nm, null), smap, qb, inq1);
      return xavA64ArgWl(qf1, qb1, inq2, smap, callers, mapPut(masks, nm, nv), order, al_wrap((fuel - 1n)));
    }
  }
}

/** Entry argument masks (x0..x7) of every function of the liveness CFGs `cfgs` (`(name . cfg)` pairs) in linear time. */
/** @param {readonly unknown[]} cfgs @returns {XaiStrIntMap} */
function xavA64ArgMasks(cfgs) {
  const cfgm = xavListFold(
    ((acc, c) => {
      if (pairp(tail(c))) {
        return mapPut(acc, head(c), tail(c));
      } else {
        return acc;
      }
    }),
    new Map(),
    cfgs
  );
  const smap = xavListFold(
    ((acc, c) => {
      if (pairp(tail(c))) {
        return mapPut(acc, head(c), cons(vec(...(reverse(xavA64ArgSums(tail(c), 0n, null)))), nth(4n, tail(c))));
      } else {
        return acc;
      }
    }),
    new Map(),
    cfgs
  );
  const [order, callers] = xavA64CgOrderCallers(cfgs, cfgm);
  const inq0 = xavListFold(
    ((acc, nm) => {
      return mapPut(acc, nm, true);
    }),
    new Map(),
    order
  );
  const m0 = xavListFold(
    ((acc, nm) => {
      return mapPut(acc, nm, 0n);
    }),
    new Map(),
    order
  );
  return xavA64ArgWl(order, null, inq0, smap, callers, m0, order, al_wrap((64n + al_wrap((16n * xavListLen(order))))));
}

/** Number of argument registers x0..x(K-1) up to the last one x0..x7 mask `m` holds. */
// local
/** @param {bigint} m @returns {bigint} */
function xavA64ArityNeed(m) {
  if (((m & 255n) === 0n)) {
    return 0n;
  } else {
    return al_wrap((1n + xavA64HiBit((m & 255n), 7n)));
  }
}

/** Index of the highest set bit of `m` at or below `b` (`m` non-zero). */
// local
/** @param {bigint} m @param {bigint} b @returns {bigint} */
function xavA64HiBit(m, b) {
  if (((b <= 0n) || (!((m & xavBit(b)) === 0n)))) {
    return b;
  } else {
    return xavA64HiBit(m, al_wrap((b - 1n)));
  }
}

/**
 * Why the transfer to rt_alloc_clo at `imap[i]` may not allocate its closure (xav-amir-alloc-clo-err's AArch64 analog
 * over the dump's x9 readers `env`, their extents `ext` and the entry argument masks `am`), or nil: x0 must be a
 * same-block `adr-lbl` of a function entry, x1 (arity) a same-block constant covering the argument registers its body
 * reads, and x2 (nenv) a same-block constant covering the captured slots it reads.
 */
// local
/** @param {readonly unknown[]} imap @param {bigint} i @param {XaiStrSet} env @param {XaiStrIntMap} ext @param {XaiStrIntMap} am @param {boolean} strictP @returns {(string | null)} */
function xavA64AllocCloErr(imap, i, env, ext, am, strictP) {
  const l = xavA64BlkRegSrc(imap, al_wrap((i - 1n)), 0n, 256n, true);
  const k = (stringp(l) ? al_map_get_or(ext, l, 0n) : 0n);
  const need = ((stringp(l) && am.has(l)) ? xavA64ArityNeed((am.get(l) ?? null)) : 0n);
  const arity = ((need > 0n) ? xavA64BlkRegSrc(imap, al_wrap((i - 1n)), 1n, 256n, null) : 0n);
  const nenv = ((k > 0n) ? xavA64BlkRegSrc(imap, al_wrap((i - 1n)), 2n, 256n, null) : 0n);
  if ((!stringp(l))) {
    return ("@" + al_str(i) + ": rt_alloc_clo code pointer x0 is not a same-block adr-lbl of a function entry");
  } else if (((!env.has(l)) && (al_truthy(strictP) || al_truthy(xavAmirFnSameUnitP(l))))) {
    return ("@" + al_str(i) + ": rt_alloc_clo of " + l + ", a closure body this dump does not define (its captured slots are unknown)");
  } else if (((need > 0n) && ((!al_truthy(fixnump(arity))) || (arity < need)))) {
    return ("@" + al_str(i) + ": rt_alloc_clo of " + l + " declares arity " + (al_truthy(fixnump(arity)) ? al_str(arity) : "<no same-block constant>") + " in x1, but its body reads " + al_str(need) + " argument registers");
  } else if ((k === 0n)) {
    return null;
  } else if ((k >= xavEnvUnbounded())) {
    return ("@" + al_str(i) + ": rt_alloc_clo of " + l + ", whose closure environment escapes or is read at an unknown offset");
  } else if ((!al_truthy(fixnump(nenv)))) {
    return ("@" + al_str(i) + ": rt_alloc_clo of " + l + " (its body reads " + al_str(k) + " captured slots) with no same-block constant nenv in x2");
  } else if ((nenv < k)) {
    return ("@" + al_str(i) + ": rt_alloc_clo of " + l + " allocates " + al_str(nenv) + " captured slots, but its body reads " + al_str(k));
  } else {
    return null;
  }
}

/**
 * First refusal (xav-a64-alloc-clo-err) among the rt_alloc_clo transfer sites of a function's `scl` list (the fixnum
 * instruction indexes xav-a64-addr-tgts records next to its static closure labels), or nil.
 */
// local
/** @param {readonly unknown[]} scl @param {readonly unknown[]} imap @param {XaiStrSet} env @param {XaiStrIntMap} ext @param {XaiStrIntMap} am @param {boolean} strictP @returns {(string | null)} */
function xavA64AllocFirstErr(scl, imap, env, ext, am, strictP) {
  if ((scl === null)) {
    return null;
  } else if ((!al_truthy(fixnump(head(scl))))) {
    return xavA64AllocFirstErr(tail(scl), imap, env, ext, am, strictP);
  } else {
    const e = xavA64AllocCloErr(imap, head(scl), env, ext, am, strictP);
    if ((e === null)) {
      return xavA64AllocFirstErr(tail(scl), imap, env, ext, am, strictP);
    } else {
      return e;
    }
  }
}

/** Loop of xav-a64-alloc-roots over the remaining `cfgs` with the entry argument masks `am`. */
// local
/** @param {readonly unknown[]} cfgs @param {XaiStrSet} env @param {XaiStrIntMap} ext @param {XaiStrIntMap} am @param {boolean} strictP @returns {ReadonlyMap<unknown, unknown>} */
function xavA64AllocRootsLoop(cfgs, env, ext, am, strictP, roots) {
  if ((cfgs === null)) {
    return roots;
  } else {
    const nm = head(head(cfgs));
    const cfg = tail(head(cfgs));
    const e = (
      ((!pairp(cfg)) || roots.has(nm))
        ? null
        : xavA64AllocFirstErr(nth(8n, cfg), nth(0n, cfg), env, ext, am, strictP)
    );
    return xavA64AllocRootsLoop(tail(cfgs), env, ext, am, strictP, ((e === null) ? roots : mapPut(roots, nm, e)));
  }
}

/**
 * Environment roots `roots` (xav-a64-env-roots) plus every function of `cfgs` whose rt_alloc_clo under-declares the
 * arity or the captured slots of its closure body (xav-a64-alloc-first-err), mapped to the diagnostic suffix; reported
 * like a root once the function's own body verifies (xav-a64-verify-fns-loop). Reuses precomputed argument masks `am`
 * when non-nil, else computes them only for a dump with an rt_alloc_clo site.
 */
/** @param {readonly unknown[]} cfgs @param {XaiStrSet} env @param {XaiStrIntMap} ext @param {unknown} am @param {boolean} strictP @returns {ReadonlyMap<unknown, unknown>} */
function xavA64AllocRootsWithAm(cfgs, env, ext, am, strictP, roots) {
  if ((!(al_truthy(xavListFold(
    ((acc, c) => {
      return (
        al_truthy(acc)
          ? acc
          : (
            pairp(tail(c))
              ? xavListFold(
                ((a, x) => {
                  return (al_truthy(a) ? a : fixnump(x));
                }),
                null,
                nth(8n, tail(c))
              )
              : null
          )
      );
    }),
    null,
    cfgs
  ))))) {
    return roots;
  } else {
    return xavA64AllocRootsLoop(cfgs, env, ext, ((am === null) ? xavA64ArgMasks(cfgs) : am), strictP, roots);
  }
}

/** Compatibility wrapper for `xav-a64-alloc-roots-with-am` computing argument masks lazily only when `rt_alloc_clo` is present. */
/** @param {readonly unknown[]} cfgs @param {XaiStrSet} env @param {XaiStrIntMap} ext @param {boolean} strictP @returns {ReadonlyMap<unknown, unknown>} */
function xavA64AllocRoots(cfgs, env, ext, strictP, roots) {
  return xavA64AllocRootsWithAm(cfgs, env, ext, null, strictP, roots);
}

/** Compute `(values roots am)` where `am` is the dump's entry argument-mask map when `rt_alloc_clo` is present, else nil. */
/** @param {readonly unknown[]} cfgs @param {XaiStrSet} env @param {XaiStrIntMap} ext @param {boolean} strictP @returns {[ReadonlyMap<unknown, unknown>, unknown]} */
function xavA64AllocRootsAm(cfgs, env, ext, strictP, roots) {
  if ((!(al_truthy(xavListFold(
    ((acc, c) => {
      return (
        al_truthy(acc)
          ? acc
          : (
            pairp(tail(c))
              ? xavListFold(
                ((a, x) => {
                  return (al_truthy(a) ? a : fixnump(x));
                }),
                null,
                nth(8n, tail(c))
              )
              : null
          )
      );
    }),
    null,
    cfgs
  ))))) {
    return [roots, null];
  } else {
    const am = xavA64ArgMasks(cfgs);
    return [xavA64AllocRootsLoop(cfgs, env, ext, am, strictP, roots), am];
  }
}

/** Collect the `(name . cfg)` subgraph of `cfgm` reachable from worklist `wl` via each CFG's `tgts` (slot 6). */
// local
/** @param {readonly unknown[]} wl @param {ReadonlyMap<unknown, unknown>} cfgm @param {XaiStrSet} seen @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xavA64ReachCfgs(wl, cfgm, seen, acc) {
  if ((wl === null)) {
    return acc;
  } else {
    const nm = head(wl);
    if (((!stringp(nm)) || seen.has(nm) || (!cfgm.has(nm)))) {
      return xavA64ReachCfgs(tail(wl), cfgm, seen, acc);
    } else {
      const cfg = (cfgm.get(nm) ?? null);
      if ((!pairp(cfg))) {
        return xavA64ReachCfgs(tail(wl), cfgm, mapPut(seen, nm, true), acc);
      } else {
        return xavA64ReachCfgs(append(nth(6n, cfg), tail(wl)), cfgm, mapPut(seen, nm, true), cons(cons(nm, cfg), acc));
      }
    }
  }
}

/** Exact entry `x0..x7` live-in bitmask of `tgt` on demand over the reachable subgraph of `cfgm` (255 if absent). */
/** @param {string} tgt @param {ReadonlyMap<unknown, unknown>} cfgm @returns {bigint} */
function xavA64ArgMaskFor(tgt, cfgm) {
  if ((!cfgm.has(tgt))) {
    return 255n;
  } else {
    return al_map_get_or(xavA64ArgMasks(xavA64ReachCfgs([tgt], cfgm, new Map(), null)), tgt, 255n);
  }
}

/**
 * True when function label `lbl` must name a function of the dump itself: a lifted lambda (`xfn_lam_*`, private to
 * its unit behind any object prefix) or an unprefixed `xfn_*` function; only another unit's exports may be missing.
 */
/** @param {string} lbl @returns {boolean} */
function xavAmirFnSameUnitP(lbl) {
  const p = xavAmirObjpfxLen(lbl);
  return (
    al_truthy(stringEqAt(lbl, p, "xfn_"))
      ? ((p === 0n) ? true : stringEqAt(lbl, al_wrap((p + 4n)), "lam_"))
      : null
  );
}

/**
 * True when transfer target `lbl` is a function of the dump that reads x9 on entry: fn-entries holds the key
 * newline + `lbl` (xav-a64-env-cfgs; no function label starts with a newline, and a stray key could only add checks).
 * Only a function entry of the dump can carry the mark, so other labels skip building the key.
 */
// local
/** @param {XaiStrSet} env @returns {boolean} */
function xavA64EnvFnP(lbl, env) {
  return (stringp(lbl) && (al_bool(env.has(lbl)) && al_bool(env.has(("\n" + lbl)))));
}

/** True when x9 of `st` still holds the closure this x9 reader was entered with (env-w EN, slot 30). */
// local
/** @param {readonly unknown[]} st @returns {boolean} */
function xavA64EnvEnP(st) {
  return al_bool((!((al_at(st, 30n) & 288230376151711744n) === 0n)));
}

/**
 * Why state `st` may not enter an x9 reader (xav-a64-sink-err; `self-p` a self transfer): guard, static record, then
 * identity (another closure, even a guarded one, may hold fewer captured slots than the body reads).
 */
// local
/** @param {readonly unknown[]} st @param {boolean} selfP @returns {string} */
function xavA64EnvEntryWhy(st, selfP) {
  if (((al_at(st, 11n) & 512n) === 0n)) {
    return "with an x9 that is not a guarded closure";
  } else if ((!((al_at(st, 25n) & 549755814400n) === 0n))) {
    return "with a static closure record in x9 (no captured slots)";
  } else if (al_truthy(selfP)) {
    return "again with an x9 other than its unmodified entry closure";
  } else {
    return "directly, not through the code word of its own closure (another closure may hold fewer captured slots)";
  }
}

/**
 * Marker value in `consts` of a register holding the address of the current x9 reader's own entry (xav-a64-step-consts):
 * a rt_tail_guard target only while x9 is still its unmodified entry closure (xav-a64-env-en-p).
 */
// local
/** @returns {bigint} */
function xavA64SelfEntryMark() {
  return -1152921504606846967n;
}

/**
 * True when `ins` may read GPR x9: as a value operand (xav-a64-gpr-val-read-mask), a memory base or index register, or
 * by a direct transfer to a function of `env` that reads x9 on entry.
 */
// local
/** @param {readonly unknown[]} ins @param {XaiStrSet} env @returns {boolean} */
function xavA64X9ReadP(ins, env) {
  const op = head(ins);
  return (
    (!((xavA64GprValReadMask(ins) & 512n) === 0n))
      ? true
      : (() => {
        switch (op) {
          case sym("ldr-x"):
          case sym("ldr-w"):
          case sym("ldrsw-x"):
          case sym("ldr-h"):
          case sym("ldrsh-x"):
          case sym("ldr-b"):
          case sym("ldrsb-x"):
          case sym("ldr-d"):
          case sym("ldr-s"):
          case sym("ldr-q"):
          case sym("ldur-x"):
          case sym("ldur-w"):
          case sym("ldursw-x"):
          case sym("ldur-h"):
          case sym("ldursh-x"):
          case sym("ldur-b"):
          case sym("ldursb-x"):
          case sym("ldur-d"):
          case sym("ldur-s"):
          case sym("ldur-q"):
          case sym("ldar-x"):
          case sym("ldar-w"):
          case sym("ldar-h"):
          case sym("ldar-b"):
          case sym("ldaxr-x"):
          case sym("ldaxr-w"):
          case sym("ldaxr-h"):
          case sym("ldaxr-b"):
          case sym("str-x"):
          case sym("str-w"):
          case sym("str-h"):
          case sym("str-b"):
          case sym("str-d"):
          case sym("str-s"):
          case sym("str-q"):
          case sym("stur-x"):
          case sym("stur-w"):
          case sym("stur-h"):
          case sym("stur-b"):
          case sym("stur-d"):
          case sym("stur-s"):
          case sym("stur-q"):
          case sym("stlr-x"):
          case sym("stlr-w"):
          case sym("stlr-h"):
          case sym("stlr-b"):
          {
            return al_equal(xavI2(ins), 9n);
          }
          case sym("ldr-rx"):
          case sym("ldr-rw"):
          case sym("ldrsw-rx"):
          case sym("ldr-rh"):
          case sym("ldrsh-rx"):
          case sym("ldr-rb"):
          case sym("ldrsb-rx"):
          case sym("ldr-rd"):
          case sym("ldr-rs"):
          case sym("ldr-rq"):
          case sym("str-rx"):
          case sym("str-rw"):
          case sym("str-rh"):
          case sym("str-rb"):
          case sym("str-rd"):
          case sym("str-rs"):
          case sym("str-rq"):
          {
            return (al_equal(xavI2(ins), 9n) || al_equal(xavI3(ins), 9n));
          }
          case sym("stp-pre"):
          case sym("stp-off"):
          case sym("stp-d-off"):
          case sym("stp-q-off"):
          case sym("ldp-post"):
          case sym("ldp-off"):
          case sym("ldp-d-off"):
          case sym("ldp-q-off"):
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
            return al_equal(xavI3(ins), 9n);
          }
          case sym("b"):
          case sym("bl"):
          {
            return xavA64EnvFnP(xavI1(ins), env);
          }
          case sym("bcond"):
          case sym("cbz"):
          case sym("cbnz"):
          {
            return xavA64EnvFnP(xavI2(ins), env);
          }
          case sym("tbz"):
          case sym("tbnz"):
          {
            return xavA64EnvFnP(xavI3(ins), env);
          }
          default:
          {
            return null;
          }
        }
      })()
  );
}

/**
 * Frame slot (x29-relative byte offset, at least -4096) a store `ins` spills x9 into (`stur-x 9 29 off`, or x9 in an
 * `stp-off` pair through x29), else -1000000: a spill the same block restores untouched (xav-a64-x9-restored-p) only
 * saves x9 around a call (the compiler's slow-path allocation spills) and reads no environment.
 */
// local
/** @param {readonly unknown[]} ins @returns {bigint} */
function xavA64X9SpillSlot(ins) {
  const op = head(ins);
  if (((al_eq(op, sym("stur-x")) || al_eq(op, sym("str-x"))) &&
    al_equal(xavI1(ins), 9n) &&
    al_equal(xavI2(ins), 29n) &&
    al_truthy(fixnump(xavI3(ins))))) {
    return xavI3(ins);
  } else if ((al_eq(op, sym("stp-off")) &&
    al_equal(xavI3(ins), 29n) &&
    al_truthy(fixnump(xavI4(ins))) &&
    (!(al_equal(xavI1(ins), xavI2(ins)))))) {
    if (al_equal(xavI1(ins), 9n)) {
      return al_wrap((8n * xavI4(ins)));
    } else if (al_equal(xavI2(ins), 9n)) {
      return al_wrap((al_wrap((8n * xavI4(ins))) + 8n));
    } else {
      return -1000000n;
    }
  } else {
    return -1000000n;
  }
}

/**
 * Frame byte range `(lo . hi)` accessed through x29 by a 64-bit or pair load/store `ins` (`nil` for any other op):
 * used by xav-a64-x9-restore-idx to verify that nothing between an x9 save and its reload aliases or reads `slot`.
 */
// local
/** @param {readonly unknown[]} ins */
function xavA64X29SlotRange(ins) {
  const op = head(ins);
  if (((al_eq(op, sym("ldur-x")) ||
      al_eq(op, sym("ldr-x")) ||
      al_eq(op, sym("ldur-d")) ||
      al_eq(op, sym("ldr-d")) ||
      al_eq(op, sym("stur-x")) ||
      al_eq(op, sym("str-x")) ||
      al_eq(op, sym("stur-d")) ||
      al_eq(op, sym("str-d"))) &&
    al_equal(xavI2(ins), 29n) &&
    al_truthy(fixnump(xavI3(ins))))) {
    return cons(xavI3(ins), al_wrap((xavI3(ins) + 8n)));
  } else if (((al_eq(op, sym("ldp-off")) ||
      al_eq(op, sym("ldp-d-off")) ||
      al_eq(op, sym("stp-off")) ||
      al_eq(op, sym("stp-d-off"))) &&
    al_equal(xavI3(ins), 29n) &&
    al_truthy(fixnump(xavI4(ins))))) {
    const lo = al_wrap((8n * xavI4(ins)));
    return cons(lo, al_wrap((lo + 16n)));
  } else {
    return null;
  }
}

/**
 * True when `ins` is any AArch64 memory load or store instruction (other than the safe x29 64-bit/pair forms checked
 * separately): rejecting all other memory ops inside an x9 save/reload window blocks partial-width loads/stores and
 * pre-aliased-base reads of `slot`.
 */
// local
/** @param {readonly unknown[]} ins @returns {boolean} */
function xavA64AnyMemP(ins) {
  switch (head(ins)) {
    case sym("ldr-x"):
    case sym("ldr-w"):
    case sym("ldrsw-x"):
    case sym("ldr-h"):
    case sym("ldrsh-x"):
    case sym("ldr-b"):
    case sym("ldrsb-x"):
    case sym("ldr-d"):
    case sym("ldr-s"):
    case sym("ldr-q"):
    case sym("ldur-x"):
    case sym("ldur-w"):
    case sym("ldursw-x"):
    case sym("ldur-h"):
    case sym("ldursh-x"):
    case sym("ldur-b"):
    case sym("ldursb-x"):
    case sym("ldur-d"):
    case sym("ldur-s"):
    case sym("ldur-q"):
    case sym("ldr-rx"):
    case sym("ldr-rw"):
    case sym("ldrsw-rx"):
    case sym("ldr-rh"):
    case sym("ldrsh-rx"):
    case sym("ldr-rb"):
    case sym("ldrsb-rx"):
    case sym("ldr-rd"):
    case sym("ldr-rs"):
    case sym("ldr-rq"):
    case sym("ldp-post"):
    case sym("ldp-off"):
    case sym("ldp-d-off"):
    case sym("ldp-q-off"):
    case sym("str-x"):
    case sym("str-w"):
    case sym("str-h"):
    case sym("str-b"):
    case sym("str-d"):
    case sym("str-s"):
    case sym("str-q"):
    case sym("stur-x"):
    case sym("stur-w"):
    case sym("stur-h"):
    case sym("stur-b"):
    case sym("stur-d"):
    case sym("stur-s"):
    case sym("stur-q"):
    case sym("str-rx"):
    case sym("str-rw"):
    case sym("str-rh"):
    case sym("str-rb"):
    case sym("str-rd"):
    case sym("str-rs"):
    case sym("str-rq"):
    case sym("stp-pre"):
    case sym("stp-off"):
    case sym("stp-d-off"):
    case sym("stp-q-off"):
    case sym("ldar-x"):
    case sym("ldar-w"):
    case sym("ldar-h"):
    case sym("ldar-b"):
    case sym("ldaxr-x"):
    case sym("ldaxr-w"):
    case sym("ldaxr-h"):
    case sym("ldaxr-b"):
    case sym("stlr-x"):
    case sym("stlr-w"):
    case sym("stlr-h"):
    case sym("stlr-b"):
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
      return true;
    }
    default:
    {
      return null;
    }
  }
}

/**
 * Instruction index in `imap[i..e)` of the matching reload of x9 from frame slot `slot` (x29-relative), or -1 when
 * not cleanly restored: rejects any overlapping x29 load/store, any other memory op (blocking partial-width and
 * aliased-x29 accesses to `slot`), any x9 read, any x29 write/alias, rt_tail_guard, or control-flow op in between.
 */
// local
/** @param {readonly unknown[]} imap @param {bigint} i @param {bigint} e @param {bigint} slot @param {XaiStrSet} env @returns {bigint} */
function xavA64X9RestoreIdx(imap, i, e, slot, env) {
  if ((i >= e)) {
    return -1n;
  } else {
    const ins = al_at(imap, i);
    const op = head(ins);
    const rng = xavA64X29SlotRange(ins);
    const lo = (pairp(rng) ? head(rng) : -1000000n);
    const hi = (pairp(rng) ? tail(rng) : -1000000n);
    if (((al_eq(op, sym("ldur-x")) || al_eq(op, sym("ldr-x"))) &&
      al_equal(xavI1(ins), 9n) &&
      (lo === slot))) {
      return i;
    } else if ((al_eq(op, sym("ldp-off")) &&
      al_equal(xavI1(ins), 9n) &&
      (!(al_equal(xavI2(ins), 9n))) &&
      (lo === slot))) {
      return i;
    } else if ((al_eq(op, sym("ldp-off")) &&
      al_equal(xavI2(ins), 9n) &&
      (!(al_equal(xavI1(ins), 9n))) &&
      (al_wrap((lo + 8n)) === slot))) {
      return i;
    } else if ((pairp(rng) && (lo < al_wrap((slot + 8n))) && (hi > slot))) {
      return -1n;
    } else if (((!pairp(rng)) && al_truthy(xavA64AnyMemP(ins)))) {
      return -1n;
    } else if (((!pairp(rng)) && (!((xavA64GprValReadMask(ins) & xavBit(29n)) === 0n)))) {
      return -1n;
    } else if (al_truthy(xavA64X9ReadP(ins, env))) {
      return -1n;
    } else if ((al_eq(op, sym("adr-lbl")) && al_equal(xavI1(ins), 10n))) {
      return -1n;
    } else if (((al_eq(op, sym("b")) || al_eq(op, sym("bl"))) && al_equal(xavI1(ins), "rt_tail_guard"))) {
      return -1n;
    } else if ((!((xavA64GprWriteMask(ins) & xavBit(29n)) === 0n))) {
      return -1n;
    } else if ((al_eq(op, sym("lbl")) ||
      al_eq(op, sym("b")) ||
      al_eq(op, sym("br")) ||
      al_eq(op, sym("ret")) ||
      al_eq(op, sym("bcond")) ||
      al_eq(op, sym("cbz")) ||
      al_eq(op, sym("cbnz")) ||
      al_eq(op, sym("tbz")) ||
      al_eq(op, sym("tbnz")))) {
      return -1n;
    } else {
      return xavA64X9RestoreIdx(imap, al_wrap((i + 1n)), e, slot, env);
    }
  }
}

/**
 * True when instruction `ins` may matter to the x9 liveness of xav-a64-x9-blk-eff: it names register 9 or 10 in some
 * operand (every explicit GPR read, write, spill and `adr-lbl x10` does), or it is a call (bl / blr clobber x9 and
 * x10 implicitly) or a branch whose target may read x9. Any other instruction neither reads nor writes x9 or x10.
 */
// local
/** @param {readonly unknown[]} ins @returns {boolean} */
function xavA64X9CandP(ins) {
  switch (head(ins)) {
    case sym("b"):
    case sym("bl"):
    case sym("blr"):
    case sym("br"):
    case sym("bcond"):
    case sym("cbz"):
    case sym("cbnz"):
    case sym("tbz"):
    case sym("tbnz"):
    {
      return true;
    }
    default:
    {
      return xavA64Names910P(tail(ins));
    }
  }
}

/** True when some element of operand list `xs` is the register number 9 or 10. */
// local
/** @returns {boolean} */
function xavA64Names910P(xs) {
  if ((!pairp(xs))) {
    return null;
  } else if ((al_eq(head(xs), 9n) || al_eq(head(xs), 10n))) {
    return true;
  } else {
    return xavA64Names910P(tail(xs));
  }
}

/**
 * True when `imap[i..n)` is a pure AArch64 epilogue restore tail ending in `mov sp, x29; ldp x29, x30, [sp], #16; ret`,
 * crossing shared epilogue labels `(lbl L)` and bounded local branches `(b L)` to tail-merged epilogues.
 */
// local
/** @param {readonly unknown[]} imap @param {bigint} i @param {bigint} n @param {readonly unknown[]} bmap @param {XaiStrIntMap} l2b @param {bigint} hops @returns {boolean} */
function xavA64X9EpiTailP(imap, i, n, bmap, l2b, hops) {
  if ((i >= n)) {
    return null;
  } else {
    const ins = al_at(imap, i);
    const op = head(ins);
    if ((al_eq(op, sym("mov-rr")) &&
      al_equal(xavI1(ins), 31n) &&
      al_equal(xavI2(ins), 29n) &&
      (al_wrap((i + 2n)) < n) &&
      al_equal(al_at(imap, al_wrap((i + 1n))), [sym("ldp-post"), 29n, 30n, 31n, 2n]) &&
      al_equal(al_at(imap, al_wrap((i + 2n))), [sym("ret")]))) {
      return true;
    } else if (al_eq(op, sym("lbl"))) {
      return xavA64X9EpiTailP(imap, al_wrap((i + 1n)), n, bmap, l2b, hops);
    } else if ((al_eq(op, sym("b")) && (hops > 0n) && l2b.has(xavLblKey(xavI1(ins))))) {
      const tb = (l2b.get(xavLblKey(xavI1(ins))) ?? null);
      return xavA64X9EpiTailP(imap, head(al_at(bmap, tb)), n, bmap, l2b, al_wrap((hops - 1n)));
    } else if (((al_eq(op, sym("ldp-off")) ||
        al_eq(op, sym("ldp-d-off")) ||
        al_eq(op, sym("ldur-x")) ||
        al_eq(op, sym("ldr-x")) ||
        al_eq(op, sym("ldur-d")) ||
        al_eq(op, sym("ldr-d"))) &&
      al_equal(((al_eq(op, sym("ldp-off")) || al_eq(op, sym("ldp-d-off"))) ? xavI3(ins) : xavI2(ins)), 29n))) {
      return xavA64X9EpiTailP(imap, al_wrap((i + 1n)), n, bmap, l2b, hops);
    } else {
      return null;
    }
  }
}

/** True when `ins` is a load from x29-relative `slot` exclusively into `reg` (and not aliasing `reg` with another reg). */
// local
/** @param {readonly unknown[]} ins @param {bigint} slot @param {bigint} reg @returns {boolean} */
function xavA64RegSlotReloadP(ins, slot, reg) {
  const op = head(ins);
  if (((al_eq(op, sym("ldur-x")) || al_eq(op, sym("ldr-x"))) &&
    al_equal(xavI1(ins), reg) &&
    al_equal(xavI2(ins), 29n) &&
    al_equal(xavI3(ins), slot))) {
    return true;
  } else if ((al_eq(op, sym("ldp-off")) &&
    al_equal(xavI3(ins), 29n) &&
    al_truthy(fixnump(xavI4(ins))) &&
    (!(al_equal(xavI1(ins), xavI2(ins)))))) {
    return (
      (al_equal(xavI1(ins), reg) && al_bool((al_wrap((8n * xavI4(ins))) === slot))) ||
      (al_equal(xavI2(ins), reg) && al_bool((al_wrap((al_wrap((8n * xavI4(ins))) + 8n)) === slot)))
    );
  } else {
    return null;
  }
}

/** Base GPR index for any instruction matched by `xav-a64-any-mem-p`, or -1 for non-memory ops. */
// local
/** @param {readonly unknown[]} ins @returns {bigint} */
function xavA64AnyMemBase(ins) {
  const op = head(ins);
  switch (op) {
    case sym("ldp-post"):
    case sym("ldp-off"):
    case sym("ldp-d-off"):
    case sym("ldp-q-off"):
    case sym("stp-pre"):
    case sym("stp-off"):
    case sym("stp-d-off"):
    case sym("stp-q-off"):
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
      return xavI3(ins);
    }
    case sym("ldr-x"):
    case sym("ldr-w"):
    case sym("ldrsw-x"):
    case sym("ldr-h"):
    case sym("ldrsh-x"):
    case sym("ldr-b"):
    case sym("ldrsb-x"):
    case sym("ldr-d"):
    case sym("ldr-s"):
    case sym("ldr-q"):
    case sym("ldur-x"):
    case sym("ldur-w"):
    case sym("ldursw-x"):
    case sym("ldur-h"):
    case sym("ldursh-x"):
    case sym("ldur-b"):
    case sym("ldursb-x"):
    case sym("ldur-d"):
    case sym("ldur-s"):
    case sym("ldur-q"):
    case sym("ldr-rx"):
    case sym("ldr-rw"):
    case sym("ldrsw-rx"):
    case sym("ldr-rh"):
    case sym("ldrsh-rx"):
    case sym("ldr-rb"):
    case sym("ldrsb-rx"):
    case sym("ldr-rd"):
    case sym("ldr-rs"):
    case sym("ldr-rq"):
    case sym("str-x"):
    case sym("str-w"):
    case sym("str-h"):
    case sym("str-b"):
    case sym("str-d"):
    case sym("str-s"):
    case sym("str-q"):
    case sym("stur-x"):
    case sym("stur-w"):
    case sym("stur-h"):
    case sym("stur-b"):
    case sym("stur-d"):
    case sym("stur-s"):
    case sym("stur-q"):
    case sym("str-rx"):
    case sym("str-rw"):
    case sym("str-rh"):
    case sym("str-rb"):
    case sym("str-rd"):
    case sym("str-rs"):
    case sym("str-rq"):
    case sym("ldar-x"):
    case sym("ldar-w"):
    case sym("ldar-h"):
    case sym("ldar-b"):
    case sym("ldaxr-x"):
    case sym("ldaxr-w"):
    case sym("ldaxr-h"):
    case sym("ldaxr-b"):
    case sym("stlr-x"):
    case sym("stlr-w"):
    case sym("stlr-h"):
    case sym("stlr-b"):
    {
      return xavI2(ins);
    }
    default:
    {
      return -1n;
    }
  }
}

/**
 * True when `imap[i..n)` never escapes `x29` or aliases `[x29 + slot]` via `sp`, only accesses `[x29 + slot]`
 * via epilogue reloads into `reg`, balances any scratch `(stp-pre r1 r2 31 -2)`/`(ldp-post r1 r2 31 2)` pairs below
 * `sp` (`depth` tracks push depth and must return to 0), sees at least one such epilogue reload (`seen-reload`), and
 * for `reg != 9` (ISR callee-saves of `x1..x7`) never stores a multi-value count `[x28 + 216]`.
 */
// local
/** @param {readonly unknown[]} imap @param {bigint} i @param {bigint} n @param {bigint} saveIdx @param {bigint} slot @param {bigint} reg @param {boolean} seenReload @param {bigint} depth @param {readonly unknown[]} bmap @param {XaiStrIntMap} l2b @returns {boolean} */
function xavA64RegSlotOkP(imap, i, n, saveIdx, slot, reg, seenReload, depth, bmap, l2b) {
  if ((i >= n)) {
    return (al_truthy(seenReload) ? al_bool((depth === 0n)) : null);
  } else if ((i === saveIdx)) {
    return xavA64RegSlotOkP(imap, al_wrap((i + 1n)), n, saveIdx, slot, reg, seenReload, depth, bmap, l2b);
  } else {
    const ins = al_at(imap, i);
    const op = head(ins);
    const rng = xavA64X29SlotRange(ins);
    if (((!(reg === 9n)) &&
      (al_eq(op, sym("str-x")) || al_eq(op, sym("stur-x"))) &&
      al_equal(xavI2(ins), 28n) &&
      al_equal(xavI3(ins), 216n))) {
      return null;
    } else if ((!(rng === null))) {
      if (((head(rng) < al_wrap((slot + 8n))) && (tail(rng) > slot))) {
        return (
          al_truthy(xavA64RegSlotReloadP(ins, slot, reg))
            ? (
              al_truthy(xavA64X9EpiTailP(imap, al_wrap((i + 1n)), n, bmap, l2b, 4n))
                ? xavA64RegSlotOkP(imap, al_wrap((i + 1n)), n, saveIdx, slot, reg, true, depth, bmap, l2b)
                : null
            )
            : null
        );
      } else {
        return xavA64RegSlotOkP(imap, al_wrap((i + 1n)), n, saveIdx, slot, reg, seenReload, depth, bmap, l2b);
      }
    } else if (al_eq(op, sym("lbl"))) {
      return xavA64RegSlotOkP(imap, al_wrap((i + 1n)), n, saveIdx, slot, reg, seenReload, depth, bmap, l2b);
    } else if (((i < saveIdx) &&
      (al_equal(ins, [sym("stp-pre"), 29n, 30n, 31n, -2n]) ||
        al_equal(ins, [sym("mov-rr"), 29n, 31n]) ||
        ((al_eq(op, sym("sub-i")) || al_eq(op, sym("sub-i12")) || al_eq(op, sym("sub-ext"))) &&
          al_equal(xavI1(ins), 31n) &&
          al_equal(xavI2(ins), 31n))))) {
      return xavA64RegSlotOkP(imap, al_wrap((i + 1n)), n, saveIdx, slot, reg, seenReload, depth, bmap, l2b);
    } else if (((i > saveIdx) &&
      al_equal(ins, [sym("mov-rr"), 31n, 29n]) &&
      (al_wrap((i + 2n)) < n) &&
      al_equal(al_at(imap, al_wrap((i + 1n))), [sym("ldp-post"), 29n, 30n, 31n, 2n]) &&
      al_equal(al_at(imap, al_wrap((i + 2n))), [sym("ret")]))) {
      return xavA64RegSlotOkP(imap, al_wrap((i + 1n)), n, saveIdx, slot, reg, seenReload, depth, bmap, l2b);
    } else if (((i > saveIdx) &&
      al_equal(ins, [sym("ldp-post"), 29n, 30n, 31n, 2n]) &&
      (i > 0n) &&
      al_equal(al_at(imap, al_wrap((i - 1n))), [sym("mov-rr"), 31n, 29n]) &&
      (al_wrap((i + 1n)) < n) &&
      al_equal(al_at(imap, al_wrap((i + 1n))), [sym("ret")]))) {
      return xavA64RegSlotOkP(imap, al_wrap((i + 1n)), n, saveIdx, slot, reg, seenReload, depth, bmap, l2b);
    } else if (((i > saveIdx) &&
      al_eq(op, sym("stp-pre")) &&
      al_equal(xavI3(ins), 31n) &&
      al_equal(xavI4(ins), -2n) &&
      (!(al_equal(xavI1(ins), 29n))) &&
      (!(al_equal(xavI2(ins), 29n))) &&
      (!(al_equal(xavI1(ins), 31n))) &&
      (!(al_equal(xavI2(ins), 31n))))) {
      return xavA64RegSlotOkP(imap, al_wrap((i + 1n)), n, saveIdx, slot, reg, seenReload, al_wrap((depth + 1n)), bmap, l2b);
    } else if (((i > saveIdx) &&
      (depth > 0n) &&
      al_eq(op, sym("ldp-post")) &&
      al_equal(xavI3(ins), 31n) &&
      al_equal(xavI4(ins), 2n) &&
      (!(al_equal(xavI1(ins), 29n))) &&
      (!(al_equal(xavI2(ins), 29n))) &&
      (!(al_equal(xavI1(ins), 31n))) &&
      (!(al_equal(xavI2(ins), 31n))))) {
      return xavA64RegSlotOkP(imap, al_wrap((i + 1n)), n, saveIdx, slot, reg, seenReload, al_wrap((depth - 1n)), bmap, l2b);
    } else if ((al_eq(op, sym("stp-pre")) || al_eq(op, sym("ldp-post")))) {
      return null;
    } else if (al_truthy(xavA64AnyMemP(ins))) {
      const b = xavA64AnyMemBase(ins);
      const ix = xavA64AnyMemIdxReg(ins);
      if (((b === 29n) ||
        (b === 31n) ||
        (ix === 29n) ||
        (!((xavA64GprValReadMask(ins) & (xavBit(29n) | xavBit(31n))) === 0n)) ||
        (!((xavA64GprWriteMask(ins) & xavBit(29n)) === 0n)))) {
        return null;
      } else {
        return xavA64RegSlotOkP(imap, al_wrap((i + 1n)), n, saveIdx, slot, reg, seenReload, depth, bmap, l2b);
      }
    } else if (((!((xavA64GprValReadMask(ins) & (xavBit(29n) | xavBit(31n))) === 0n)) ||
      (!((xavA64GprWriteMask(ins) & xavBit(29n)) === 0n)) ||
      (al_truthy((() => {
          switch (op) {
            case sym("mov-rr"):
            case sym("add-i"):
            case sym("add-i12"):
            case sym("sub-i"):
            case sym("sub-i12"):
            case sym("add-ext"):
            case sym("sub-ext"):
            {
              return true;
            }
            default:
            {
              return null;
            }
          }
        })()) &&
        al_equal(xavI1(ins), 31n)))) {
      return null;
    } else {
      return xavA64RegSlotOkP(imap, al_wrap((i + 1n)), n, saveIdx, slot, reg, seenReload, depth, bmap, l2b);
    }
  }
}

/** Index GPR for register-indexed AArch64 loads/stores (`ldr-r*`/`str-r*`), or -1 for all other instructions. */
// local
/** @param {readonly unknown[]} ins @returns {bigint} */
function xavA64AnyMemIdxReg(ins) {
  switch (head(ins)) {
    case sym("ldr-rx"):
    case sym("ldr-rw"):
    case sym("ldrsw-rx"):
    case sym("ldr-rh"):
    case sym("ldrsh-rx"):
    case sym("ldr-rb"):
    case sym("ldrsb-rx"):
    case sym("ldr-rd"):
    case sym("ldr-rs"):
    case sym("ldr-rq"):
    case sym("str-rx"):
    case sym("str-rw"):
    case sym("str-rh"):
    case sym("str-rb"):
    case sym("str-rd"):
    case sym("str-rs"):
    case sym("str-rq"):
    {
      return xavI3(ins);
    }
    default:
    {
      return -1n;
    }
  }
}

/**
 * x9 effect of the instructions `imap[i..e)` of a block: 1 when one may read the x9 the block was entered with
 * (xav-a64-x9-read-p, or a rt_tail_guard transfer while x10 holds a same-block `adr-lbl` of an x9 reader, `x10e`),
 * 2 when x9 is overwritten first, 0 when neither; a frame spill of x9 cleanly restored in the same block (or an ISR
 * prologue callee-save in block 0 restored only in epilogue tails) is treated as a pass-through.
 */
// local
/** @param {readonly unknown[]} imap @param {bigint} i @param {bigint} e @param {XaiStrSet} env @param {boolean} x10e @param {boolean} entryP @param {readonly unknown[]} bmap @param {XaiStrIntMap} l2b @returns {bigint} */
function xavA64X9BlkEff(imap, i, e, env, x10e, entryP, bmap, l2b) {
  if ((i >= e)) {
    return 0n;
  } else if ((!(al_truthy(xavA64X9CandP(al_at(imap, i)))))) {
    return xavA64X9BlkEff(imap, al_wrap((i + 1n)), e, env, x10e, entryP, bmap, l2b);
  } else {
    const ins = al_at(imap, i);
    const op = head(ins);
    const wm = xavA64GprWriteMask(ins);
    const sl = xavA64X9SpillSlot(ins);
    const ri = ((sl >= -4096n) ? xavA64X9RestoreIdx(imap, al_wrap((i + 1n)), e, sl, env) : -1n);
    if ((ri >= 0n)) {
      return xavA64X9BlkEff(imap, al_wrap((ri + 1n)), e, env, x10e, entryP, bmap, l2b);
    } else if ((al_truthy(entryP) &&
      (sl >= -4096n) &&
      (sl <= -8n) &&
      al_truthy(xavA64RegSlotOkP(imap, 0n, al_len(imap), i, sl, 9n, null, 0n, bmap, l2b)))) {
      return xavA64X9BlkEff(imap, al_wrap((i + 1n)), e, env, x10e, null, bmap, l2b);
    } else if ((al_truthy(xavA64X9ReadP(ins, env)) ||
      (al_truthy(x10e) &&
        (al_eq(op, sym("b")) || al_eq(op, sym("bl"))) &&
        al_equal(xavI1(ins), "rt_tail_guard")))) {
      return 1n;
    } else if ((!((wm & 512n) === 0n))) {
      return 2n;
    } else {
      return xavA64X9BlkEff(imap, al_wrap((i + 1n)), e, env, ((al_eq(op, sym("adr-lbl")) && al_equal(xavI1(ins), 10n)) ? xavA64EnvFnP(xavI2(ins), env) : ((!((wm & 1024n) === 0n)) ? null : x10e)), entryP, bmap, l2b);
    }
  }
}

/**
 * CFG successors of block `b` (of `nb`, `bmap` holding `(s . e)` ranges) for the x9 liveness pre-pass: its local branch
 * targets and fallthrough, the jump-table arms after a `br` (xav-a64-br-arms; a `br` outside a verified dispatch
 * leaves the function), and the address-taken blocks `addr` (catch handlers, entered by the unwinder from any throw point).
 */
// local
/** @param {readonly unknown[]} imap @param {readonly unknown[]} bmap @param {bigint} b @param {bigint} nb @param {XaiStrIntMap} l2b @param {readonly unknown[]} addr @param {readonly unknown[]} jt @returns {readonly unknown[]} */
function xavA64X9Succs(imap, bmap, b, nb, l2b, addr, jt) {
  const ins = al_at(imap, al_wrap((tail(al_at(bmap, b)) - 1n)));
  const op = head(ins);
  const tl = (() => {
    switch (op) {
      case sym("b"):
      {
        return xavI1(ins);
      }
      case sym("bcond"):
      case sym("cbz"):
      case sym("cbnz"):
      {
        return xavI2(ins);
      }
      case sym("tbz"):
      case sym("tbnz"):
      {
        return xavI3(ins);
      }
      default:
      {
        return null;
      }
    }
  })();
  const tb = (((!(tl === null)) && l2b.has(xavLblKey(tl))) ? [(l2b.get(xavLblKey(tl)) ?? null)] : null);
  const fall = ((al_wrap((b + 1n)) < nb) ? [al_wrap((b + 1n))] : null);
  return append(
    addr,
    (() => {
      switch (op) {
        case sym("b"):
        {
          return tb;
        }
        case sym("bcond"):
        case sym("cbz"):
        case sym("cbnz"):
        case sym("tbz"):
        case sym("tbnz"):
        {
          return append(tb, fall);
        }
        case sym("br"):
        {
          return xavA64BrArms(imap, head(al_at(bmap, b)), al_wrap((tail(al_at(bmap, b)) - 1n)), jt);
        }
        case sym("ret"):
        case sym("brk"):
        {
          return null;
        }
        default:
        {
          return fall;
        }
      }
    })()
  );
}

/**
 * Successor blocks of the `br` at `imap[i0]` (its block starts at `s`) under the arms `jt` (xav-a64-jt-blks): a
 * dispatch through table T (xav-a64-match-jtbl-br; xav-a64-verify-fn proves its index inside T's span) reaches only
 * T's own arms, and any other `br` keeps every arm of every table.
 */
// local
/** @param {readonly unknown[]} imap @param {bigint} s @param {bigint} i0 @param {readonly unknown[]} jt @returns {readonly unknown[]} */
function xavA64BrArms(imap, s, i0, jt) {
  const r = xavI1(al_at(imap, i0));
  if ((!al_truthy(fixnump(r)))) {
    return al_at(jt, 0n);
  } else {
    const [isJt, tlbl, _ir] = xavA64MatchJtblBr(imap, s, i0, r);
    if ((al_truthy(isJt) && (al_at(jt, 1n)).has(tlbl))) {
      return ((al_at(jt, 1n)).get(tlbl) ?? null);
    } else {
      return al_at(jt, 0n);
    }
  }
}

/**
 * Arm blocks of the function's jump-table metadata `jtbls` (`(xjtbl_* lbl ...)` lists) as `#(all by)`: `all` those of
 * every table and `by` each table label's own (the union over repeated metadata entries of one label).
 */
// local
/** @param {XaiStrIntMap} l2b @param {readonly unknown[]} all @returns {readonly unknown[]} */
function xavA64JtBlks(jtbls, l2b, all, by) {
  if ((!pairp(jtbls))) {
    return [all, by];
  } else {
    const tb = head(jtbls);
    const bs = (
      pairp(tb)
        ? xavListFold(
          ((a, l) => {
            if (l2b.has(xavLblKey(l))) {
              return cons((l2b.get(xavLblKey(l)) ?? null), a);
            } else {
              return a;
            }
          }),
          null,
          tail(tb)
        )
        : null
    );
    return xavA64JtBlks(tail(jtbls), l2b, append(bs, all), (
      (pairp(tb) && stringp(head(tb)))
        ? mapPut(by, head(tb), append(bs, al_map_get_or(by, head(tb), null)))
        : by
    ));
  }
}

/**
 * One backward pass of the x9 liveness of a function: the blocks from `b` down to 0 joining `live` (a set), returning
 * `(values live changed)`.
 */
// local
/** @param {readonly unknown[]} cfg @param {bigint} b @param {XaiStrSet} env @param {XaiIntSet} live @param {boolean} changed @returns {[XaiIntSet, boolean]} */
function xavA64X9Pass(cfg, b, env, live, changed) {
  if ((b < 0n)) {
    return [live, changed];
  } else {
    const imap = nth(0n, cfg);
    const bmap = nth(1n, cfg);
    const nb = nth(2n, cfg);
    const l2b = nth(3n, cfg);
    const addr = nth(4n, cfg);
    const jt = nth(5n, cfg);
    const eff = (
      live.has(b)
        ? 3n
        : xavA64X9BlkEff(imap, head(al_at(bmap, b)), tail(al_at(bmap, b)), env, null, al_bool((b === 0n)), bmap, l2b)
    );
    const on = (
      (eff === 1n)
        ? true
        : (
          (eff === 0n)
            ? xavListFold(
              ((acc, sb) => {
                return (al_truthy(acc) ? acc : al_bool(live.has(sb)));
              }),
              null,
              xavA64X9Succs(imap, bmap, b, nb, l2b, addr, jt)
            )
            : null
        )
    );
    if (((!(eff === 3n)) && al_truthy(on))) {
      return xavA64X9Pass(cfg, al_wrap((b - 1n)), env, mapPut(live, b, true), true);
    } else {
      return xavA64X9Pass(cfg, al_wrap((b - 1n)), env, live, changed);
    }
  }
}

/**
 * True when the function of `cfg` (xav-a64-x9-cfg) may read the x9 it was entered with on some path (backward passes
 * until no block changes; a pass budget `k` that runs out answers t, fail closed).
 */
// local
/** @param {readonly unknown[]} cfg @param {XaiStrSet} env @param {XaiIntSet} live @param {bigint} k @returns {boolean} */
function xavA64X9LiveInP(cfg, env, live, k) {
  const [nlive, ch] = xavA64X9Pass(cfg, al_wrap((nth(2n, cfg) - 1n)), env, live, null);
  if (nlive.has(0n)) {
    return true;
  } else if ((!al_truthy(ch))) {
    return null;
  } else if ((k > 0n)) {
    return xavA64X9LiveInP(cfg, env, nlive, al_wrap((k - 1n)));
  } else {
    return true;
  }
}

/**
 * Liveness CFG `(imap bmap nb l2b addr jt tgts llbls scl)` of the function entry `fe`, or nil when it is malformed or
 * fails the operand pre-check (xav-a64-verify-fn rejects it then); `tgts` the labels its transfers and `adr-lbl`s name
 * and `scl` the static closure records its `adr-lbl`s name (xav-a64-addr-tgts), and the whole CFG is reused by
 * xav-a64-verify-fn instead of indexing the function twice.
 */
// local
/** @param {boolean} strictP @returns {readonly unknown[]} */
function xavA64X9Cfg(fe, strictP) {
  if ((!(pairp(fe) && (xavListLen(fe) >= 5n) && stringp(nth(0n, fe)) && pairp(nth(4n, fe))))) {
    return null;
  } else {
    const insts = nth(4n, fe);
    const imap = vec(...insts);
    const n = al_len(imap);
    if ((!(al_equal(xavA64PrecheckLoop(imap, 0n, n, null, nth(0n, fe), strictP), "")))) {
      return null;
    } else {
      const ix = xavA64IndexLoop(insts, 0n, 0n, 0n, null, null, new Map(), new Map());
      const bmap = vec(...(nth(0n, ix)));
      const l2b = nth(1n, ix);
      const [addr, tgts, scl] = xavA64AddrTgts(imap, 0n, n, l2b, nth(0n, fe), null, null, null);
      return [
        imap,
        bmap,
        al_len(bmap),
        l2b,
        addr,
        xavA64JtBlks(((xavListLen(fe) >= 6n) ? nth(5n, fe) : null), l2b, null, new Map()),
        tgts,
        nth(2n, ix),
        reverse(scl)
      ];
    }
  }
}

/**
 * One walk over `imap[i..n)` (function `fn`): (values addr tgts scl), `addr` the blocks of the local labels that
 * `adr-lbl` / `adr-lbl-add` take the address of (catch handlers, xav-a64-x9-succs), `tgts` the labels other than `fn`
 * that the transfers (b, bl, b.cond, cbz/cbnz, tbz/tbnz) and `adr-lbl`s name: the functions whose x9 summary can change
 * this function's (its callees and rt_tail_guard targets), and the references that give a function a verified caller
 * (xav-a64-env-roots), and `scl` the static closure records (`xclo_*` / `xclo:*`) the `adr-lbl`s name (xav-sclo-roots)
 * and the indexes of the transfers to rt_alloc_clo (xav-a64-alloc-roots).
 */
// local
/** @param {readonly unknown[]} imap @param {bigint} i @param {bigint} n @param {XaiStrIntMap} l2b @param {string} fn @param {readonly unknown[]} addr @param {readonly unknown[]} tgts @param {readonly unknown[]} scl */
function xavA64AddrTgts(imap, i, n, l2b, fn, addr, tgts, scl) {
  if ((i >= n)) {
    return [addr, tgts, scl];
  } else {
    const ins = al_at(imap, i);
    const op = head(ins);
    const l = (() => {
      switch (op) {
        case sym("b"):
        case sym("bl"):
        {
          return xavI1(ins);
        }
        case sym("bcond"):
        case sym("cbz"):
        case sym("cbnz"):
        case sym("adr-lbl"):
        case sym("adr-lbl-add"):
        {
          return xavI2(ins);
        }
        case sym("tbz"):
        case sym("tbnz"):
        {
          return xavI3(ins);
        }
        default:
        {
          return null;
        }
      }
    })();
    const adr = (al_eq(op, sym("adr-lbl")) || al_eq(op, sym("adr-lbl-add")));
    return xavA64AddrTgts(imap, al_wrap((i + 1n)), n, l2b, fn, ((al_truthy(adr) && l2b.has(xavLblKey(l))) ? cons((l2b.get(xavLblKey(l)) ?? null), addr) : addr), ((stringp(l) && (!(al_equal(l, fn)))) ? cons(l, tgts) : tgts), ((al_truthy(adr) && stringp(l) && (stringFind(l, "xclo", 0n) >= 0n)) ? cons(l, scl) : (((!al_truthy(adr)) && al_equal(l, "rt_alloc_clo")) ? cons(i, scl) : scl)));
  }
}

/** True when some label of `ts` is in `fresh` (the functions the previous round marked). */
// local
/** @param {readonly unknown[]} ts @param {XaiStrSet} fresh @returns {boolean} */
function xavA64AnyFreshP(ts, fresh) {
  if ((ts === null)) {
    return null;
  } else if (fresh.has(head(ts))) {
    return true;
  } else {
    return xavA64AnyFreshP(tail(ts), fresh);
  }
}

/**
 * One round of the inter-procedural x9 summary: mark in `env` (xav-a64-env-fn-p) every function of `cfgs` (`(name . cfg)` pairs)
 * that reads x9 on entry, transfers to such a function included; `(values env added)`. Only the first round (`fresh`
 * nil) evaluates every function: a later one re-evaluates only a function naming one that the previous round added
 * (`fresh`), since nothing else its liveness reads has changed.
 */
// local
/** @param {readonly unknown[]} cfgs @param {XaiStrSet} env @param {unknown} fresh @param {XaiStrSet} added @returns {[XaiStrSet, XaiStrSet]} */
function xavA64EnvRound(cfgs, env, fresh, added) {
  if ((cfgs === null)) {
    return [env, added];
  } else {
    const nm = head(head(cfgs));
    const cfg = tail(head(cfgs));
    if (((cfg === null) ||
      al_truthy(xavA64EnvFnP(nm, env)) ||
      ((!(fresh === null)) && (!(al_truthy(xavA64AnyFreshP(nth(6n, cfg), fresh))))) ||
      (!(al_truthy(xavA64X9LiveInP(cfg, env, new Map(), al_wrap((nth(2n, cfg) + 2n)))))))) {
      return xavA64EnvRound(tail(cfgs), env, fresh, added);
    } else {
      return xavA64EnvRound(tail(cfgs), mapPut(env, ("\n" + nm), true), fresh, mapPut(added, nm, true));
    }
  }
}

/**
 * First round of the inter-procedural x9 summary fused with building the liveness CFGs, so each function's code is
 * walked while it is still cache-hot: (values cfgs env added), `cfgs` the `(name . cfg)` pairs (xav-a64-x9-cfg) of the
 * dump functions `fents`, `env` the function entries with every function found to read x9 on entry marked
 * (xav-a64-env-fn-p, as in xav-a64-env-round), and `added` the functions this round marked.
 */
/** @param {XaiStrSet} env @param {boolean} strictP @returns {[readonly unknown[], XaiStrSet, XaiStrSet]} */
function xavA64EnvCfgs(fents, env, strictP) {
  return xavA64EnvCfgsLoop((pairp(fents) ? fents : null), null, env, new Map(), strictP);
}

/** Loop of xav-a64-env-cfgs over the remaining entries `fents`. */
// local
/** @param {readonly unknown[]} fents @param {readonly unknown[]} cfgs @param {XaiStrSet} env @param {XaiStrSet} added @param {boolean} strictP @returns {[readonly unknown[], XaiStrSet, XaiStrSet]} */
function xavA64EnvCfgsLoop(fents, cfgs, env, added, strictP) {
  if ((!pairp(fents))) {
    return [cfgs, env, added];
  } else {
    const fe = head(fents);
    const nm = (pairp(fe) ? head(fe) : null);
    const cfg = xavA64X9Cfg(fe, strictP);
    if ((pairp(cfg) &&
      stringp(nm) &&
      (!(al_truthy(xavA64EnvFnP(nm, env)))) &&
      al_truthy(xavA64X9LiveInP(cfg, env, new Map(), al_wrap((nth(2n, cfg) + 2n)))))) {
      return xavA64EnvCfgsLoop(tail(fents), cons(cons(nm, cfg), cfgs), mapPut(env, ("\n" + nm), true), mapPut(added, nm, true), strictP);
    } else {
      return xavA64EnvCfgsLoop(tail(fents), cons(cons(nm, cfg), cfgs), env, added, strictP);
    }
  }
}

/**
 * Environment readers of an AArch64 dump with no verified producer (xav-env-ungrounded over the liveness CFGs `cfgs`,
 * whose targets are the labels each function transfers to or takes the address of; `env` the x9 readers of
 * xav-a64-env-fix-rounds), value t, plus the functions whose `adr-lbl` / `adr-lbl-add` name a refused static closure
 * record (xav-sclo-roots over each CFG's `scl`, value its diagnostic), as on x86-64.
 */
/** @param {readonly unknown[]} cfgs @param {XaiStrSet} env @param {boolean} strictP @returns {ReadonlyMap<unknown, unknown>} */
function xavA64EnvRoots(cfgs, env, strictP) {
  const adjl = xavListFold(
    ((acc, c) => {
      return cons(cons(head(c), (pairp(tail(c)) ? nth(6n, tail(c)) : null)), acc);
    }),
    null,
    cfgs
  );
  const refs = xavListFold(
    ((acc, c) => {
      if ((pairp(tail(c)) && pairp(nth(8n, tail(c))))) {
        return cons(cons(head(c), nth(8n, tail(c))), acc);
      } else {
        return acc;
      }
    }),
    null,
    cfgs
  );
  const readers = xavListFold(
    ((acc, c) => {
      if (al_truthy(xavA64EnvFnP(head(c), env))) {
        return mapPut(acc, head(c), true);
      } else {
        return acc;
      }
    }),
    new Map(),
    cfgs
  );
  return xavScloRoots(refs, null, env, readers, "x9", strictP, xavEnvUngrounded(adjl, readers));
}

/**
 * Function entries `env` marked (xav-a64-env-fn-p) for each function of `cfgs` that reads x9 (its closure
 * environment) on entry, a least fixed point over direct and tail transfers: after the first round (xav-a64-env-cfgs),
 * iterate xav-a64-env-round from the functions `fresh` the previous round added until a round adds none or `k` rounds
 * ran. A function that loads through or computes from its entry x9 is found in the first round; a summary that has not
 * converged can only miss functions that merely forward x9 to a reader, whose own forwarding transfer then fails
 * xav-a64-sink-err, so it never accepts more.
 */
/** @param {readonly unknown[]} cfgs @param {XaiStrSet} env @param {bigint} k @returns {XaiStrSet} */
function xavA64EnvFixRounds(cfgs, env, fresh, k) {
  const [env2, added] = xavA64EnvRound(cfgs, env, fresh, new Map());
  if (((al_len(added) > 0n) && (k > 0n))) {
    return xavA64EnvFixRounds(cfgs, env2, added, al_wrap((k - 1n)));
  } else {
    return env2;
  }
}

/**
 * Scan one `mir-nhr` function's instruction list for IPRA eligibility and local written caller-saved GPR mask:
 * returns `(values w0 deps)` with `w0 = -1` if disqualified.
 */
// local
/** @param {readonly unknown[]} insts @param {bigint} idx @param {bigint} blkStart @param {XaiStrIntMap} l2b @param {XaiStrIntMap} mirNhr @param {bigint} w0 @param {readonly unknown[]} deps @returns {[bigint, readonly unknown[]]} */
function xavAmirIpraScanInsts(insts, idx, blkStart, imap, l2b, mirNhr, jtbls, w0, deps) {
  if ((insts === null)) {
    return [w0, deps];
  } else if ((!pairp(head(insts)))) {
    return [-1n, null];
  } else {
    const ins = head(insts);
    const op = head(ins);
    const nextBs = (
      ((op === 0n) ||
        (op === 5n) ||
        (op === 6n) ||
        (op === 7n) ||
        (op === 8n) ||
        (op === 21n) ||
        (op === 60n))
        ? al_wrap((idx + 1n))
        : blkStart
    );
    const [_rm, _wm, xrm, xwm] = xavAmirRwMasks(ins);
    if (((op === 53n) ||
      (op === 54n) ||
      (op === 55n) ||
      (op === 243n) ||
      (op === 244n) ||
      (op === 59n) ||
      (op === 70n) ||
      (op === 71n) ||
      (op === 103n) ||
      (op === 104n) ||
      (op === 105n) ||
      (op === 150n) ||
      (op === 177n) ||
      (op === 178n) ||
      (op === 180n) ||
      (!((xrm | xwm) === 0n)))) {
      return [-1n, null];
    } else if ((op === 60n)) {
      const tlbl = (
        (pairp(jtbls) && (!(imap === null)))
          ? xavAmirJtblFindMov(imap, blkStart, al_wrap((idx - 1n)), xavI1(ins), 3n)
          : null
      );
      if (((!(tlbl === null)) && al_truthy(xavAmirJtblMetaLocalP(jtbls, tlbl, l2b)))) {
        return xavAmirIpraScanInsts(tail(insts), al_wrap((idx + 1n)), nextBs, imap, l2b, mirNhr, jtbls, w0, deps);
      } else {
        return [-1n, null];
      }
    } else if (((op === 5n) || (op === 6n) || (op === 7n) || (op === 8n) || (op === 9n))) {
      const tgt = (((op === 5n) || (op === 6n)) ? xavI2(ins) : xavI1(ins));
      if (((!(op === 9n)) && l2b.has(xavLblKey(tgt)))) {
        return xavAmirIpraScanInsts(tail(insts), al_wrap((idx + 1n)), nextBs, imap, l2b, mirNhr, jtbls, w0, deps);
      } else if ((stringp(tgt) && al_truthy(xavAmirIpraNoreturnP(tgt)))) {
        return xavAmirIpraScanInsts(tail(insts), al_wrap((idx + 1n)), nextBs, imap, l2b, mirNhr, jtbls, w0, deps);
      } else if ((stringp(tgt) && mirNhr.has(tgt))) {
        return xavAmirIpraScanInsts(tail(insts), al_wrap((idx + 1n)), nextBs, imap, l2b, mirNhr, jtbls, w0, cons(tgt, deps));
      } else {
        return [-1n, null];
      }
    } else {
      const iw = (xavGprWriteSuperset(ins) & 4039n);
      return xavAmirIpraScanInsts(tail(insts), al_wrap((idx + 1n)), nextBs, imap, l2b, mirNhr, jtbls, (w0 | iw), deps);
    }
  }
}

/** Collect optimistic IPRA candidates (`wmap`: fn -> local caller-saved write mask) and callee edges across `fents`. */
// local
/** @param {readonly unknown[]} fents @param {XaiStrIntMap} mirNhr @param {ReadonlyMap<unknown, unknown>} icache @param {XaiStrIntMap} wmap @param {readonly unknown[]} edges @returns {[XaiStrIntMap, readonly unknown[]]} */
function xavAmirIpraInit(fents, mirNhr, icache, wmap, edges) {
  if ((fents === null)) {
    return [wmap, edges];
  } else {
    const fe = head(fents);
    const flen = (pairp(fe) ? xavListLen(fe) : -1n);
    const nm = ((flen >= 5n) ? al_str(nth(0n, fe)) : null);
    if (((nm === null) || (!mirNhr.has(nm)) || (icache === null) || (!icache.has(nm)))) {
      return xavAmirIpraInit(tail(fents), mirNhr, icache, wmap, edges);
    } else {
      const ix = (icache.get(nm) ?? null);
      const imap = nth(1n, ix);
      const l2b = nth(4n, ix);
      const jtbls = ((flen === 6n) ? nth(5n, fe) : null);
      const [w0, deps] = xavAmirIpraScanInsts(nth(4n, fe), 0n, 0n, imap, l2b, mirNhr, jtbls, 0n, null);
      if ((w0 < 0n)) {
        return xavAmirIpraInit(tail(fents), mirNhr, icache, wmap, edges);
      } else {
        return xavAmirIpraInit(tail(fents), mirNhr, icache, mapPut(wmap, nm, w0), ((deps === null) ? edges : cons(cons(nm, deps), edges)));
      }
    }
  }
}

/** True when every callee target in `ds` remains in IPRA map `wmap`. */
// local
/** @param {readonly unknown[]} ds @param {XaiStrIntMap} wmap @returns {boolean} */
function xavAmirIpraDepsOkP(ds, wmap) {
  if ((ds === null)) {
    return true;
  } else if ((!wmap.has(head(ds)))) {
    return null;
  } else {
    return xavAmirIpraDepsOkP(tail(ds), wmap);
  }
}

/** One GFP eligibility pruning pass over IPRA callee edges: drops any function calling a disqualified callee. */
// local
/** @param {readonly unknown[]} edges @param {XaiStrIntMap} wmap @param {readonly unknown[]} keep @param {boolean} chg @returns {[XaiStrIntMap, readonly unknown[], boolean]} */
function xavAmirIpraPrunePass(edges, wmap, keep, chg) {
  if ((edges === null)) {
    return [wmap, keep, chg];
  } else {
    const e = head(edges);
    const nm = head(e);
    if ((!wmap.has(nm))) {
      return xavAmirIpraPrunePass(tail(edges), wmap, keep, chg);
    } else if (al_truthy(xavAmirIpraDepsOkP(tail(e), wmap))) {
      return xavAmirIpraPrunePass(tail(edges), wmap, cons(e, keep), chg);
    } else {
      return xavAmirIpraPrunePass(tail(edges), mapDel(wmap, nm), keep, true);
    }
  }
}

/** Iterate IPRA GFP pruning until all surviving functions call only surviving IPRA functions. */
// local
/** @param {readonly unknown[]} edges @param {XaiStrIntMap} wmap @returns {[XaiStrIntMap, readonly unknown[]]} */
function xavAmirIpraPruneFix(edges, wmap) {
  const [w2, k2, chg] = xavAmirIpraPrunePass(edges, wmap, null, null);
  if (al_truthy(chg)) {
    return xavAmirIpraPruneFix(k2, w2);
  } else {
    return [w2, k2];
  }
}

/** Bitwise OR of `wmap[t]` over all callee labels `ds`. */
// local
/** @param {readonly unknown[]} ds @param {XaiStrIntMap} wmap @param {bigint} acc @returns {bigint} */
function xavAmirIpraUnionDeps(ds, wmap, acc) {
  if ((ds === null)) {
    return acc;
  } else {
    return xavAmirIpraUnionDeps(tail(ds), wmap, (acc | al_map_get_or(wmap, head(ds), 4039n)));
  }
}

/** One LFP pass propagating transitive caller-saved GPR write masks across surviving IPRA edges. */
// local
/** @param {readonly unknown[]} edges @param {XaiStrIntMap} wmap @param {boolean} chg @returns {[XaiStrIntMap, boolean]} */
function xavAmirIpraLfpPass(edges, wmap, chg) {
  if ((edges === null)) {
    return [wmap, chg];
  } else {
    const e = head(edges);
    const nm = head(e);
    const ov = al_map_get_or(wmap, nm, 4039n);
    const nv = xavAmirIpraUnionDeps(tail(e), wmap, ov);
    if ((nv === ov)) {
      return xavAmirIpraLfpPass(tail(edges), wmap, chg);
    } else {
      return xavAmirIpraLfpPass(tail(edges), mapPut(wmap, nm, nv), true);
    }
  }
}

/** Iterate IPRA LFP write-mask propagation to convergence, failing closed to empty map if the step cap expires. */
// local
/** @param {readonly unknown[]} edges @param {XaiStrIntMap} wmap @param {bigint} steps @returns {XaiStrIntMap} */
function xavAmirIpraLfpFix(edges, wmap, steps) {
  if ((steps <= 0n)) {
    return new Map();
  } else {
    const [w2, chg] = xavAmirIpraLfpPass(edges, wmap, null);
    if (al_truthy(chg)) {
      return xavAmirIpraLfpFix(edges, w2, al_wrap((steps - 1n)));
    } else {
      return w2;
    }
  }
}

/**
 * Independently compute per-function conservative caller-saved GPR clobber masks (`0..4039`) for closed `no-tc`
 * integer-only `mir-nhr` functions in `fents` (rt-tbls slot 13).
 */
/** @param {readonly unknown[]} fents @param {XaiStrIntMap} mirNhr @param {ReadonlyMap<unknown, unknown>} icache @returns {XaiStrIntMap} */
function xavAmirComputeIpra(fents, mirNhr, icache) {
  if (((fents === null) || (al_len(mirNhr) === 0n))) {
    return new Map();
  } else {
    const [w0, edges0] = xavAmirIpraInit(fents, mirNhr, icache, new Map(), null);
    if ((edges0 === null)) {
      return w0;
    } else {
      const [w1, edges1] = xavAmirIpraPruneFix(edges0, w0);
      if ((edges1 === null)) {
        return w1;
      } else {
        return xavAmirIpraLfpFix(edges1, w1, al_wrap((2n + al_wrap((16n * al_len(w1))))));
      }
    }
  }
}

/**
 * True when TC byte span `[lo, hi)` overlaps any user-writable data TC slot (`extra-argc` 200, `mv-count` 216,
 * `mv-roots` [232, 264), `extra-args` [512, 8704), or FFI scratch [70016, 70064)).
 */
/** @param {bigint} lo @param {bigint} hi @returns {boolean} */
function xavA64TcWrOverlapP(lo, hi) {
  return (
    (al_bool((lo < 208n)) && al_bool((hi > 200n))) ||
    (
      (al_bool((lo < 224n)) && al_bool((hi > 216n))) ||
      (
        (al_bool((lo < 264n)) && al_bool((hi > 232n))) ||
        (
          (al_bool((lo < 8704n)) && al_bool((hi > 512n))) ||
          (al_bool((lo < 70064n)) && al_bool((hi > 70016n)))
        )
      )
    )
  );
}

/** True when TC word map `tcf` holds static-label taint in any writable TC slot (or callee sentinel `-16`). */
/** @param {XaiIntIntMap} tcf @returns {boolean} */
function xavA64TcfHasSaP(tcf) {
  return (
    (al_len(tcf) > 0n)
      ? (
        tcf.has(-16n)
          ? true
          : al_map_fold(((acc, k, v) => {
            return (al_truthy(acc) ? acc : (al_bool((k >= 0n)) && al_bool((!((v & 2n) === 0n)))));
          }), null, tcf)
      )
      : null
  );
}

/** Format diagnostic when static-label-tainted input mask `hit` (bits 0..7 GPR, bit 8 FP, bit 9 TC) enters `who`. */
/** @param {bigint} hit @param {string} who @param {string} fnName @param {bigint} idx @returns {string} */
function xavA64SaSinkMsg(hit, who, fnName, idx) {
  return (fnName + "@" + al_str(idx) + ": forbidden static code/data label address passed in " + ((!((hit & 255n) === 0n)) ? ("x" + al_str(xavA64FirstBit((hit & 255n), 0n))) : ((!((hit & 256n) === 0n)) ? "fp" : "tc")) + " to " + who + " (stores through parameter)");
}

/** Clear clean-overwrite bit 16 on every key in `tcf` when a callee sets sentinel `-16` (`tc-out`). */
/** @param {XaiIntIntMap} tcf @returns {XaiIntIntMap} */
function xavA64TcfClrOvr(tcf) {
  if ((al_len(tcf) === 0n)) {
    return tcf;
  } else {
    return al_map_fold(((m, k, v) => {
      if (((v & 16n) === 0n)) {
        return m;
      } else {
        const nv = (v & 15n);
        if ((nv === 0n)) {
          return mapDel(m, k);
        } else {
          return mapPut(m, k, nv);
        }
      }
    }), tcf, tcf);
  }
}

/** Join two packed TC-read masks `a` and `b`: bitwise OR on bits 0..50 and `max` on the 8-bit `hi-n` slot count (bits 51..58). */
/** @param {bigint} a @param {bigint} b @returns {bigint} */
function xavA64SaTrOr(a, b) {
  const ha = ((a >> 51n) & 255n);
  const hb = ((b >> 51n) & 255n);
  const hm = ((ha > hb) ? ha : hb);
  return (((a & 2251799813685247n) | (b & 2251799813685247n)) | al_wrap((hm << 51n)));
}

/** True when `tcf` has static-label taint on any high TC extra-arg slot `k` in `[k, end)` (`[512+8*k]`). */
// local
/** @param {XaiIntIntMap} tcf @param {bigint} k @param {bigint} end @returns {boolean} */
function xavA64TcfHitsHiP(tcf, k, end) {
  if ((k >= end)) {
    return null;
  } else {
    const lo = al_wrap((512n + al_wrap((k * 8n))));
    const v = al_map_get_or(tcf, lo, 0n);
    if (((!((v & 2n) === 0n)) || (tcf.has(-16n) && ((v & 16n) === 0n)))) {
      return true;
    } else {
      return xavA64TcfHitsHiP(tcf, al_wrap((k + 1n)), end);
    }
  }
}

/**
 * True when `tcf` has static-label taint on any TC slot read by mask `tcrd` (bits 0..31 = `[512+8k]`, bit 32 = wildcard,
 * bits 51..58 = high slots `32..32+hi-n-1`); respects bit 16 clean overwrites performed after a callee set sentinel `-16`.
 */
/** @param {XaiIntIntMap} tcf @param {bigint} tcrd @returns {boolean} */
function xavA64TcfHitsRdP(tcf, tcrd) {
  const hn = ((tcrd >> 51n) & 255n);
  if (((tcrd === 0n) || (al_len(tcf) === 0n))) {
    return null;
  } else if ((!((tcrd & 4294967296n) === 0n))) {
    return xavA64TcfHasSaP(tcf);
  } else if (((hn > 0n) && al_truthy(xavA64TcfHitsHiP(tcf, 32n, al_wrap((32n + hn)))))) {
    return true;
  } else {
    const lo32 = (tcrd & 4294967295n);
    if ((lo32 === 0n)) {
      return null;
    } else {
      const k = xavA64FirstBit(lo32, 0n);
      const lo = al_wrap((512n + al_wrap((k * 8n))));
      const v = al_map_get_or(tcf, lo, 0n);
      if (((!((v & 2n) === 0n)) || (tcf.has(-16n) && ((v & 16n) === 0n)))) {
        return true;
      } else {
        return xavA64TcfHitsRdP(tcf, (lo32 & al_wrap((lo32 - 1n))));
      }
    }
  }
}

/**
 * Read the 12-bit provenance mask of GPR `r` (0..29) from packed 60-bit words `p0..p5` (5 regs per word).
 * Extract 12-bit provenance of GPR `r` (0..29) from packed 60-bit words `p0..p5` (5 lanes per word) via balanced split.
 */
/** @param {bigint} r @param {bigint} p0 @param {bigint} p1 @param {bigint} p2 @param {bigint} p3 @param {bigint} p4 @param {bigint} p5 @returns {bigint} */
function xavA64PGet(r, p0, p1, p2, p3, p4, p5) {
  if ((r < 15n)) {
    if ((r < 5n)) {
      if (((r < 0n) || (p0 === 0n))) {
        return 0n;
      } else {
        return ((p0 >> (al_wrap((r * 12n)) & 63n)) & 4095n);
      }
    } else if ((r < 10n)) {
      if ((p1 === 0n)) {
        return 0n;
      } else {
        return ((p1 >> (al_wrap((al_wrap((r - 5n)) * 12n)) & 63n)) & 4095n);
      }
    } else {
      if ((p2 === 0n)) {
        return 0n;
      } else {
        return ((p2 >> (al_wrap((al_wrap((r - 10n)) * 12n)) & 63n)) & 4095n);
      }
    }
  } else if ((r < 20n)) {
    if ((p3 === 0n)) {
      return 0n;
    } else {
      return ((p3 >> (al_wrap((al_wrap((r - 15n)) * 12n)) & 63n)) & 4095n);
    }
  } else if ((r < 25n)) {
    if ((p4 === 0n)) {
      return 0n;
    } else {
      return ((p4 >> (al_wrap((al_wrap((r - 20n)) * 12n)) & 63n)) & 4095n);
    }
  } else if ((r < 30n)) {
    if ((p5 === 0n)) {
      return 0n;
    } else {
      return ((p5 >> (al_wrap((al_wrap((r - 25n)) * 12n)) & 63n)) & 4095n);
    }
  } else {
    return 0n;
  }
}

/** Replace 12-bit slot `idx` (0..4) in packed 60-bit word `w` with `v`. */
/** @param {bigint} w @param {bigint} idx @param {bigint} v @returns {bigint} */
function xavA64PPutW(w, idx, v) {
  const sh = al_wrap((idx * 12n));
  const clr = (al_wrap((4095n << (sh & 63n))) ^ 1152921504606846975n);
  return ((w & clr) | al_wrap(((v & 4095n) << (sh & 63n))));
}

/** Return updated `(p0..p5)` with GPR `r` (0..29) set to 12-bit provenance `v`. */
/** @param {bigint} r @param {bigint} v @param {bigint} p0 @param {bigint} p1 @param {bigint} p2 @param {bigint} p3 @param {bigint} p4 @param {bigint} p5 @returns {[bigint, bigint, bigint, bigint, bigint, bigint]} */
function xavA64PSet(r, v, p0, p1, p2, p3, p4, p5) {
  if (((r < 0n) || (r >= 30n))) {
    return [p0, p1, p2, p3, p4, p5];
  } else if ((r < 5n)) {
    return [xavA64PPutW(p0, r, v), p1, p2, p3, p4, p5];
  } else if ((r < 10n)) {
    return [p0, xavA64PPutW(p1, al_wrap((r - 5n)), v), p2, p3, p4, p5];
  } else if ((r < 15n)) {
    return [p0, p1, xavA64PPutW(p2, al_wrap((r - 10n)), v), p3, p4, p5];
  } else if ((r < 20n)) {
    return [p0, p1, p2, xavA64PPutW(p3, al_wrap((r - 15n)), v), p4, p5];
  } else if ((r < 25n)) {
    return [p0, p1, p2, p3, xavA64PPutW(p4, al_wrap((r - 20n)), v), p5];
  } else {
    return [p0, p1, p2, p3, p4, xavA64PPutW(p5, al_wrap((r - 25n)), v)];
  }
}

/** Union of 12-bit provenances across all GPRs set in 30-bit mask `rm`. */
/** @param {bigint} rm @param {bigint} p0 @param {bigint} p1 @param {bigint} p2 @param {bigint} p3 @param {bigint} p4 @param {bigint} p5 @param {bigint} acc @returns {bigint} */
function xavA64PReadMask(rm, p0, p1, p2, p3, p4, p5, acc) {
  if ((rm === 0n)) {
    return acc;
  } else {
    const r = xavA64FirstBit(rm, 0n);
    return xavA64PReadMask((rm & al_wrap((rm - 1n))), p0, p1, p2, p3, p4, p5, (acc | xavA64PGet(r, p0, p1, p2, p3, p4, p5)));
  }
}

/** Write 12-bit provenance `v` into every GPR set in 30-bit mask `wm`. */
/** @param {bigint} wm @param {bigint} v @param {bigint} p0 @param {bigint} p1 @param {bigint} p2 @param {bigint} p3 @param {bigint} p4 @param {bigint} p5 @returns {[bigint, bigint, bigint, bigint, bigint, bigint]} */
function xavA64PSetMask(wm, v, p0, p1, p2, p3, p4, p5) {
  if ((wm === 0n)) {
    return [p0, p1, p2, p3, p4, p5];
  } else {
    const r = xavA64FirstBit(wm, 0n);
    const [q0, q1, q2, q3, q4, q5] = xavA64PSet(r, v, p0, p1, p2, p3, p4, p5);
    return xavA64PSetMask((wm & al_wrap((wm - 1n))), v, q0, q1, q2, q3, q4, q5);
  }
}

/** Read 12-bit provenance of FP register `d` (0..31) from `(fp0, fp1, fph)`. */
/** @param {bigint} d @param {bigint} fp0 @param {bigint} fp1 @param {bigint} fph @returns {bigint} */
function xavA64FpGet(d, fp0, fp1, fph) {
  if (((d < 0n) || (d >= 32n))) {
    return 0n;
  } else if ((d < 5n)) {
    return ((fp0 >> (al_wrap((d * 12n)) & 63n)) & 4095n);
  } else if ((d < 8n)) {
    return ((fp1 >> (al_wrap((al_wrap((d - 5n)) * 12n)) & 63n)) & 4095n);
  } else if ((d < 16n)) {
    return ((fp1 >> 48n) & 4095n);
  } else {
    return ((((fph & xavBit(al_wrap((d - 16n)))) === 0n) ? 0n : ((fp1 >> 36n) & 4095n)) | (((fph & xavBit(d)) === 0n) ? 0n : 256n));
  }
}

/** Union of 12-bit provenances across all FP registers set in 32-bit mask `fm`. */
/** @param {bigint} fm @param {bigint} fp0 @param {bigint} fp1 @param {bigint} fph @param {bigint} acc @returns {bigint} */
function xavA64FpReadMask(fm, fp0, fp1, fph, acc) {
  if ((fm === 0n)) {
    return acc;
  } else {
    const d = xavA64FirstBit(fm, 0n);
    return xavA64FpReadMask((fm & al_wrap((fm - 1n))), fp0, fp1, fph, (acc | xavA64FpGet(d, fp0, fp1, fph)));
  }
}

/** Write 12-bit provenance `v` into FP register `d` (0..31) in `(fp0, fp1, fph)`. */
/** @param {bigint} d @param {bigint} v @param {bigint} fp0 @param {bigint} fp1 @param {bigint} fph @returns {[bigint, bigint, bigint]} */
function xavA64FpSet(d, v, fp0, fp1, fph) {
  if (((d < 0n) || (d >= 32n))) {
    return [fp0, fp1, fph];
  } else if ((d < 5n)) {
    return [xavA64PPutW(fp0, d, v), fp1, fph];
  } else if ((d < 8n)) {
    return [fp0, xavA64PPutW(fp1, al_wrap((d - 5n)), v), fph];
  } else if ((d < 16n)) {
    return [fp0, (fp1 | al_wrap(((v & 4095n) << 48n))), fph];
  } else {
    const gb = xavBit(al_wrap((d - 16n)));
    const ib = xavBit(d);
    const h0 = (fph & (ib ^ 4294967295n));
    if ((v === 0n)) {
      return [fp0, fp1, (h0 & (gb ^ 4294967295n))];
    } else {
      return [fp0, (fp1 | al_wrap(((v & 4095n) << 36n))), (h0 | gb)];
    }
  }
}

/** Write 12-bit provenance `v` into every FP register set in 32-bit mask `dm`. */
/** @param {bigint} dm @param {bigint} v @param {bigint} fp0 @param {bigint} fp1 @param {bigint} fph @returns {[bigint, bigint, bigint]} */
function xavA64FpSetMask(dm, v, fp0, fp1, fph) {
  if ((dm === 0n)) {
    return [fp0, fp1, fph];
  } else {
    const d = xavA64FirstBit(dm, 0n);
    const [q0, q1, qh] = xavA64FpSet(d, v, fp0, fp1, fph);
    return xavA64FpSetMask((dm & al_wrap((dm - 1n))), v, q0, q1, qh);
  }
}

/** Union of all caller-saved FP provenances (`d0..d7` and active `d16..d31`) for passing `fp-in` into a callee. */
/** @param {bigint} fp0 @param {bigint} fp1 @param {bigint} fph @returns {bigint} */
function xavA64FpCallerUnion(fp0, fp1, fph) {
  return ((fp0 & 4095n) | (((fp0 >> 12n) & 4095n) | (((fp0 >> 24n) & 4095n) | (((fp0 >> 36n) & 4095n) | (((fp0 >> 48n) & 4095n) | ((fp1 & 4095n) | (((fp1 >> 12n) & 4095n) | (((fp1 >> 24n) & 4095n) | ((((fph & 65535n) === 0n) ? 0n : ((fp1 >> 36n) & 4095n)) | (((fph >> 16n) === 0n) ? 0n : 256n))))))))));
}

/** Apply a 10-bit callee input dependency mask `dep` to caller's current `(p0, p1, afp, atc)` -> 12-bit provenance. */
/** @param {bigint} dep @param {bigint} p0 @param {bigint} p1 @param {bigint} afp @param {bigint} atc @returns {bigint} */
function xavA64SaApplyDep(dep, p0, p1, afp, atc) {
  if ((dep === 0n)) {
    return 0n;
  } else {
    return (((((dep & 1n) === 0n) ? 0n : (p0 & 4095n)) | ((((dep & 2n) === 0n) ? 0n : ((p0 >> 12n) & 4095n)) | ((((dep & 4n) === 0n) ? 0n : ((p0 >> 24n) & 4095n)) | ((((dep & 8n) === 0n) ? 0n : ((p0 >> 36n) & 4095n)) | (((dep & 16n) === 0n) ? 0n : ((p0 >> 48n) & 4095n)))))) | ((((dep & 32n) === 0n) ? 0n : (p1 & 4095n)) | ((((dep & 64n) === 0n) ? 0n : ((p1 >> 12n) & 4095n)) | ((((dep & 128n) === 0n) ? 0n : ((p1 >> 24n) & 4095n)) | ((((dep & 256n) === 0n) ? 0n : afp) | (((dep & 512n) === 0n) ? 0n : atc))))));
  }
}

/** Union of 12-bit provenances in `x29`-slot map `sp-sa` whose 8-byte word overlaps `[lo, lo + w)`, plus `sp-unk`. */
/** @param {bigint} spUnk @param {bigint} lo @param {bigint} w @returns {bigint} */
function xavA64SaStkRead(spSa, spUnk, lo, w) {
  if ((spSa === null)) {
    return spUnk;
  } else {
    const hi = al_wrap((lo + w));
    return al_map_fold(((acc, k, v) => {
      if (((k < hi) && (al_wrap((k + 8n)) > lo))) {
        return (acc | v);
      } else {
        return acc;
      }
    }), spUnk, spSa);
  }
}

/** Union of all 12-bit provenances stored anywhere in `sp-sa` plus `sp-unk` (for unknown-offset `sp`/`spm` loads). */
/** @param {bigint} spUnk @returns {bigint} */
function xavA64SaStkAll(spSa, spUnk) {
  if ((spSa === null)) {
    return spUnk;
  } else {
    return al_map_fold(((acc, _k, v) => {
      return (acc | v);
    }), spUnk, spSa);
  }
}

/** Update one exact 8-byte `x29` stack slot `lo` in `sp-sa` to 12-bit provenance `v` (dropping 0 entries). */
/** @param {bigint} lo @param {bigint} v */
function xavA64SaStkPut(spSa, lo, v) {
  if ((v === 0n)) {
    if (((!(spSa === null)) && spSa.has(lo))) {
      const m1 = mapDel(spSa, lo);
      if ((al_len(m1) === 0n)) {
        return null;
      } else {
        return m1;
      }
    } else {
      return spSa;
    }
  } else if ((spSa === null)) {
    return mapPut(new Map(), lo, v);
  } else {
    return mapPut(spSa, lo, v);
  }
}

/** Join two `x29`-slot provenance maps by pointwise bitwise OR of 12-bit masks. */
function xavA64SaStkJoin(a, b) {
  if ((a === null)) {
    return b;
  } else if ((b === null)) {
    return a;
  } else if (al_eq(a, b)) {
    return a;
  } else {
    return al_map_fold(((acc, k, v) => {
      const ov = al_map_get_or(acc, k, 0n);
      if (((ov | v) === ov)) {
        return acc;
      } else {
        return mapPut(acc, k, (ov | v));
      }
    }), a, b);
  }
}

/** Exact equality of two `x29`-slot provenance maps. */
/** @returns {boolean} */
function xavA64SaStkEqP(a, b) {
  if (al_eq(a, b)) {
    return true;
  } else if (((a === null) || (b === null))) {
    return null;
  } else if ((!(al_len(a) === al_len(b)))) {
    return null;
  } else {
    return al_map_fold(((acc, k, v) => {
      return (al_truthy(acc) ? al_bool((al_map_get_or(b, k, -1n) === v)) : null);
    }), true, a);
  }
}

/** Accumulate a single 12-bit provenance `v` for return GPR lane `r` (0..7) into `(gen, g0, g1)`. */
/** @param {bigint} r @param {bigint} v @param {bigint} gen @param {bigint} g0 @param {bigint} g1 @returns {[bigint, bigint, bigint]} */
function xavA64SaAccGpr(r, v, gen, g0, g1) {
  if ((v === 0n)) {
    return [gen, g0, g1];
  } else {
    const ng = (((v & 1024n) === 0n) ? gen : (gen | xavBit(r)));
    const d = ((v & 1023n) | (((v & 2048n) === 0n) ? 0n : 512n));
    if ((r < 4n)) {
      return [ng, (g0 | al_wrap((d << (al_wrap((r * 10n)) & 63n)))), g1];
    } else {
      return [ng, g0, (g1 | al_wrap((d << (al_wrap((al_wrap((r - 4n)) * 10n)) & 63n))))];
    }
  }
}

/** Accumulate a single 12-bit provenance `v` for return FP lane `d` (0..7) into `(gen, f0, f1)`. */
/** @param {bigint} d @param {bigint} v @param {bigint} gen @param {bigint} f0 @param {bigint} f1 @returns {[bigint, bigint, bigint]} */
function xavA64SaAccFp(d, v, gen, f0, f1) {
  if ((v === 0n)) {
    return [gen, f0, f1];
  } else {
    const ng = (((v & 1024n) === 0n) ? gen : (gen | xavBit(al_wrap((d + 8n)))));
    const dep = ((v & 1023n) | (((v & 2048n) === 0n) ? 0n : 512n));
    if ((d < 4n)) {
      return [ng, (f0 | al_wrap((dep << (al_wrap((d * 10n)) & 63n)))), f1];
    } else {
      return [ng, f0, (f1 | al_wrap((dep << (al_wrap((al_wrap((d - 4n)) * 10n)) & 63n))))];
    }
  }
}

/** Union of all 12-bit provenances written to TC slots in `tc` (`nil` or `(cons tc-map tc-unk)`). */
/** @returns {bigint} */
function xavA64SaTcOut(tc) {
  if ((tc === null)) {
    return 0n;
  } else {
    return al_map_fold(((acc, _k, v) => {
      return (acc | v);
    }), tail(tc), head(tc));
  }
}

/**
 * Convert TC read `[lo, lo + w)` to a 33-bit read mask (bits 0..31 = exact 8B slots `[512..768)`, bit 32 = any other);
 * `[216, 224)` (`mv-count`) is tracked lazily via provenance bit 11 (`2048`) and promotes to bit 32 only if it reaches
 * a store, call argument, or return.
 */
/** @param {bigint} lo @param {bigint} w @returns {bigint} */
function xavA64SaTcRdBit(lo, w) {
  if ((!(al_truthy(xavA64TcWrOverlapP(lo, al_wrap((lo + w))))))) {
    return 0n;
  } else if (((lo === 216n) && (w === 8n))) {
    return 0n;
  } else if (((w === 8n) && (lo >= 512n) && (lo < 768n) && ((lo & 7n) === 0n))) {
    return xavBit((al_wrap((lo - 512n)) >> 3n));
  } else if (((w === 8n) && (lo >= 768n) && (lo < 2808n) && ((lo & 7n) === 0n))) {
    return al_wrap((al_wrap(((al_wrap((lo - 512n)) >> 3n) - 31n)) << 51n));
  } else {
    return 4294967296n;
  }
}

/** Fold high TC extra-arg slots `k` in `[k, end)` (`lo = 512 + 8*k >= 768`) against caller TC state `tc`. */
// local
/** @param {bigint} k @param {bigint} end @param {bigint} accV @param {bigint} accR @returns {[bigint, bigint]} */
function xavA64SaTcArgHi(tc, k, end, accV, accR) {
  if ((k >= end)) {
    return [accV, accR];
  } else {
    const lo = al_wrap((512n + al_wrap((k * 8n))));
    if (((!(tc === null)) && head(tc).has(lo))) {
      return xavA64SaTcArgHi(tc, al_wrap((k + 1n)), end, (accV | ((head(tc).get(lo) ?? null) | tail(tc))), accR);
    } else {
      return xavA64SaTcArgHi(tc, al_wrap((k + 1n)), end, (accV | (512n | ((tc === null) ? 0n : tail(tc)))), xavA64SaTrOr(accR, al_wrap((al_wrap((k - 31n)) << 51n))));
    }
  }
}

/**
 * Compute `(values atc pass-tcrd)` for a callee reading TC slot mask `tcrd` under caller TC state `tc`: slots
 * overwritten in `tc` pass their stored provenance (not `tc-in`), while unwritten slots pass `512` (or exact slot bit
 * `1 << k` when `tc-probe` is set for `k < 8`) and propagate upward.
 */
/** @param {bigint} tcrd @param {bigint} accV @param {bigint} accR @param {bigint} tcProbe @returns {[bigint, bigint]} */
function xavA64SaTcArgFor(tc, tcrd, accV, accR, tcProbe) {
  const hn = ((tcrd >> 51n) & 255n);
  if ((tcrd === 0n)) {
    return [accV, accR];
  } else if ((!((tcrd & 4294967296n) === 0n))) {
    return [(accV | (512n | xavA64SaTcOut(tc))), xavA64SaTrOr(accR, 4294967296n)];
  } else if ((hn > 0n)) {
    const [av1, ar1] = xavA64SaTcArgHi(tc, 32n, al_wrap((32n + hn)), accV, accR);
    return xavA64SaTcArgFor(tc, (tcrd & 4294967295n), av1, ar1, tcProbe);
  } else {
    const k = xavA64FirstBit(tcrd, 0n);
    const lo = al_wrap((512n + al_wrap((k * 8n))));
    const rest = (tcrd & al_wrap((tcrd - 1n)));
    const ib = (((tcProbe === 1n) && (k < 8n)) ? xavBit(k) : (((tcProbe === 2n) && (k >= 8n) && (k < 16n)) ? xavBit(al_wrap((k - 8n))) : 512n));
    if (((!(tc === null)) && head(tc).has(lo))) {
      return xavA64SaTcArgFor(tc, rest, (accV | ((head(tc).get(lo) ?? null) | tail(tc))), accR, tcProbe);
    } else {
      return xavA64SaTcArgFor(tc, rest, (accV | (ib | ((tc === null) ? 0n : tail(tc)))), xavA64SaTrOr(accR, xavBit(k)), tcProbe);
    }
  }
}

/**
 * Read `(values prov rd-bit)` for TC bytes `[lo, lo + w)` under `tc`: overwritten exact slots yield their stored
 * provenance and `rd-bit = 0`, `[216, 224)` yields lazy bit 11 (`2048`), and other untouched writable slots yield `512`
 * (or exact slot bit `1 << (k - 8*(tc-probe - 1))` when `tc-probe` is `1` for `0..7` or `2` for `8..15`).
 */
/** @param {bigint} lo @param {bigint} w @param {bigint} tcProbe @returns {[bigint, bigint]} */
function xavA64SaTcReadInfo(tc, lo, w, tcProbe) {
  const isMv = (al_bool((lo === 216n)) && al_bool((w === 8n)));
  const inEa = xavA64TcWrOverlapP(lo, al_wrap((lo + w)));
  const inBit = (al_truthy(isMv) ? 2048n : (((tcProbe === 1n) && (w === 8n) && (lo >= 512n) && (lo < 576n) && ((lo & 7n) === 0n)) ? xavBit((al_wrap((lo - 512n)) >> 3n)) : (((tcProbe === 2n) && (w === 8n) && (lo >= 576n) && (lo < 640n) && ((lo & 7n) === 0n)) ? xavBit(al_wrap(((al_wrap((lo - 512n)) >> 3n) - 8n))) : (al_truthy(inEa) ? 512n : 0n))));
  if ((tc === null)) {
    if ((inBit === 0n)) {
      return [0n, 0n];
    } else {
      return [inBit, xavA64SaTcRdBit(lo, w)];
    }
  } else if (((w === 8n) && head(tc).has(lo))) {
    return [((head(tc).get(lo) ?? null) | tail(tc)), 0n];
  } else {
    return [(inBit | tail(tc)), ((inBit === 0n) ? 0n : xavA64SaTcRdBit(lo, w))];
  }
}

/** Record an exact 8-byte TC extra-arg store at `lo` with provenance `v` (preserving 0 to clear `tc-in` at `lo`). */
/** @param {bigint} lo @param {bigint} v */
function xavA64SaTcPut(tc, lo, v) {
  if ((tc === null)) {
    return cons(mapPut(new Map(), lo, v), 0n);
  } else {
    return cons(mapPut(head(tc), lo, v), tail(tc));
  }
}

/** Record an unknown-offset or callee-returned TC taint `v` into `tc`. */
/** @param {bigint} v */
function xavA64SaTcOrUnk(tc, v) {
  if ((v === 0n)) {
    return tc;
  } else if ((tc === null)) {
    return cons(new Map(), v);
  } else {
    return cons(head(tc), (tail(tc) | v));
  }
}

/** Sound join of two TC state representations `a` and `b` (an extra-arg slot overwritten on only one edge keeps `512`). */
function xavA64SaTcJoin(a, b) {
  if (al_eq(a, b)) {
    return a;
  } else if ((a === null)) {
    return cons(
      al_map_fold(((m, k, v) => {
        return mapPut(m, k, (v | 512n));
      }), new Map(), head(b)),
      tail(b)
    );
  } else if ((b === null)) {
    return cons(
      al_map_fold(((m, k, v) => {
        return mapPut(m, k, (v | 512n));
      }), new Map(), head(a)),
      tail(a)
    );
  } else {
    const ma = head(a);
    const mb = head(b);
    const m1 = al_map_fold(((m, k, va) => {
      return mapPut(m, k, (va | (mb.has(k) ? (mb.get(k) ?? null) : 512n)));
    }), new Map(), ma);
    const m2 = al_map_fold(((m, k, vb) => {
      if (m.has(k)) {
        return m;
      } else {
        return mapPut(m, k, (vb | 512n));
      }
    }), m1, mb);
    return cons(m2, (tail(a) | tail(b)));
  }
}

/** Exact equality of two TC state representations `a` and `b`. */
/** @returns {boolean} */
function xavA64SaTcEqP(a, b) {
  if (al_eq(a, b)) {
    return true;
  } else if (((a === null) || (b === null))) {
    return null;
  } else if ((!(tail(a) === tail(b)))) {
    return null;
  } else {
    return xavA64SaStkEqP(head(a), head(b));
  }
}

/**
 * Flat-lattice join for `err-k` (slot 6 of 7-vec summary): `-281474976710658` = empty (no tainted-`x1` return yet),
 * any 48-bit constant (`xav-a64-k48-p`) = single proven `x0` discriminant, `-281474976710657` = multiple/unknown.
 */
/** @param {bigint} a @param {bigint} b @returns {bigint} */
function xavA64SaErrkJoin(a, b) {
  if ((a === -281474976710658n)) {
    return b;
  } else if ((b === -281474976710658n)) {
    return a;
  } else if ((a === b)) {
    return a;
  } else {
    return -281474976710657n;
  }
}

/** Update tracked exact 48-bit `x0` constant `x0k` (`-281474976710657` = unknown) across `movz`/`movk` on `x0`. */
/** @param {string} op @param {readonly unknown[]} ins @param {bigint} x0k @returns {bigint} */
function xavA64SaStepX0k(op, ins, x0k) {
  if ((!(al_equal(xavI1(ins), 0n)))) {
    return x0k;
  } else if ((al_eq(op, sym("movz")) && (xavI3(ins) <= 2n))) {
    return al_wrap((xavI2(ins) << (al_wrap((xavI3(ins) * 16n)) & 63n)));
  } else if ((al_eq(op, sym("movk")) && al_truthy(xavA64K48P(x0k)) && (xavI3(ins) <= 2n))) {
    const hw = xavI3(ins);
    const lo = (x0k & 281474976710655n);
    const nlo = ((lo & (al_wrap((65535n << (al_wrap((hw * 16n)) & 63n))) ^ 281474976710655n)) | al_wrap((xavI2(ins) << (al_wrap((hw * 16n)) & 63n))));
    if ((x0k < 0n)) {
      return al_wrap((nlo - 281474976710656n));
    } else {
      return nlo;
    }
  } else {
    return -281474976710657n;
  }
}

