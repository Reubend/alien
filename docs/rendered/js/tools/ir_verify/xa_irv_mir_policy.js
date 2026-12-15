// [Alien pure view (js) | 140 fns, 0 structs | 0 effectful]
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
function al_mod(a, b) { // integer floored modulo: result has the sign of b
  if (typeof a !== "bigint" || typeof b !== "bigint") throw new TypeError("mod expects integer operands");
  if (b === 0n) throw new Error("division by zero");
  const m = a % b;
  return (m !== 0n && (m < 0n) !== (b < 0n)) ? m + b : m;
}
const al_wrap = (x) => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Return true when `rt-tbls` carries the 7th-element `--strict-unpriv` policy flag (slot 5 is Wave-10 `mir-nhr`). */
/** @param {unknown} rtTbls @returns {boolean} */
function xavRtStrictUnprivP(rtTbls) {
  return al_bool((!(xavRtTbl(rtTbls, 6n, null) === null)));
}

/** Construct `rt-tbls` with optional Tier B `--strict-unpriv` capability-free policy enabled (slot 5 = placeholder mir-nhr). */
/** @param {boolean} strictUnpriv @returns {readonly unknown[]} */
function xavMakeRtTablesOpts(strictUnpriv) {
  return append(xavMakeRtTables(), [new Map(), strictUnpriv]);
}

/** Construct `rt-tbls` for linked-image `--image` mode (slot 7 = t allows byte-grounded FMA/F16C MIR ops 215/216/225/226). */
/** @returns {readonly unknown[]} */
function xavMakeRtTablesImage() {
  return append(xavMakeRtTables(), [new Map(), null, true]);
}

/** Return true when `rt-tbls` carries the linked-image byte-grounded CPU feature evidence flag (slot 7 strictly `t`). */
/** @param {unknown} rtTbls @returns {boolean} */
function xavRtImageFpxP(rtTbls) {
  return al_eq(xavRtTbl(rtTbls, 7n, null), true);
}

/** Return true when `rt-tbls` carries the `--allow-priv-isa` marker symbol for narrow Typed Alien-S `l.isa` MIR ops. */
/** @param {unknown} rtTbls @returns {boolean} */
function xavRtAllowPrivIsaP(rtTbls) {
  if (pairp(rtTbls)) {
    return xavListFold(
      ((acc, x) => {
        return (al_truthy(acc) ? acc : al_eq(x, sym("allow-priv-isa")));
      }),
      null,
      rtTbls
    );
  } else {
    return null;
  }
}

/** Return `rt-tbls` marked to permit the narrow Typed Alien-S `l.isa` MIR matrix under `--strict-unpriv`. */
/** @param {readonly unknown[]} rtTbls @returns {readonly unknown[]} */
function xavRtWithAllowPrivIsa(rtTbls) {
  return append(rtTbls, [sym("allow-priv-isa")]);
}

/** Build the `xjtbl_* -> exact .data slot span` map from a function's 6th-element jump-table slot manifests. */
/** @param {XaiStrIntMap} acc @returns {XaiStrIntMap} */
function xavAmirBuildJspanMap(jtbls, acc) {
  if ((!pairp(jtbls))) {
    return acc;
  } else {
    const jt = head(jtbls);
    if ((pairp(jt) && stringp(head(jt)))) {
      return xavAmirBuildJspanMap(tail(jtbls), mapPut(acc, head(jt), xavListLen(tail(jt))));
    } else {
      return xavAmirBuildJspanMap(tail(jtbls), acc);
    }
  }
}

/** Delete a single register `r`'s exclusive unsigned upper bound from `(ubnds, um)` in O(1). */
/** @param {XaiIntIntMap} ubnds @param {bigint} um @param {bigint} r @returns {[XaiIntIntMap, bigint]} */
function xavUbndDelReg(ubnds, um, r) {
  const bit = xavBitm(r);
  if (((um & bit) === 0n)) {
    return [ubnds, um];
  } else {
    return [mapDel(ubnds, r), (um & (bit ^ 65535n))];
  }
}

/** Delete every register whose bit is set in `kill` from `ubnds`, stopping as soon as `kill` reaches zero. */
// local
/** @param {XaiIntIntMap} ubnds @param {bigint} kill @param {bigint} r @returns {XaiIntIntMap} */
function xavUbndDelKillLoop(ubnds, kill, r) {
  if ((kill === 0n)) {
    return ubnds;
  } else if (((kill & 1n) === 0n)) {
    return xavUbndDelKillLoop(ubnds, (kill >> 1n), al_wrap((r + 1n)));
  } else {
    return xavUbndDelKillLoop(mapDel(ubnds, r), (kill >> 1n), al_wrap((r + 1n)));
  }
}

/** Clear all unsigned upper bounds in bitmask `mask` from `(ubnds, um)`, skipping in O(1) when disjoint. */
/** @param {XaiIntIntMap} ubnds @param {bigint} um @param {bigint} mask @returns {[XaiIntIntMap, bigint]} */
function xavUbndDelMask(ubnds, um, mask) {
  const kill = (um & mask);
  if ((kill === 0n)) {
    return [ubnds, um];
  } else {
    return [xavUbndDelKillLoop(ubnds, kill, 0n), (um & (kill ^ 65535n))];
  }
}

/** Tighten GPR `r`'s exclusive unsigned upper bound (`0 <= unsigned(r) < u`, `u > 0`) to `min(old, u)`. */
/** @param {XaiIntIntMap} ubnds @param {bigint} um @param {bigint} r @param {bigint} u @returns {[XaiIntIntMap, bigint]} */
function xavUbndTighten(ubnds, um, r, u) {
  if (((r < 0n) || (r >= 16n) || (u <= 0n))) {
    return [ubnds, um];
  } else {
    const bit = xavBitm(r);
    if ((!((um & bit) === 0n))) {
      const old = (ubnds.get(r) ?? null);
      if ((u < old)) {
        return [mapPut(ubnds, r, u), um];
      } else {
        return [ubnds, um];
      }
    } else {
      return [mapPut(ubnds, r, u), (um | bit)];
    }
  }
}

/** Compare active unsigned upper bounds for bitmask `m` across two maps without generic HAMT NaN scans. */
// local
/** @param {XaiIntIntMap} u1 @param {XaiIntIntMap} u2 @param {bigint} m @param {bigint} r @returns {boolean} */
function xavUbndEqLoop(u1, u2, m, r) {
  if ((m === 0n)) {
    return true;
  } else if (((m & 1n) === 0n)) {
    return xavUbndEqLoop(u1, u2, (m >> 1n), al_wrap((r + 1n)));
  } else if (((u1.get(r) ?? null) === (u2.get(r) ?? null))) {
    return xavUbndEqLoop(u1, u2, (m >> 1n), al_wrap((r + 1n)));
  } else {
    return null;
  }
}

/** Fast pointer- and bitmask-first equality for separate `(ubnds, um)` pairs. */
/** @param {XaiIntIntMap} u1 @param {bigint} m1 @param {XaiIntIntMap} u2 @param {bigint} m2 @returns {boolean} */
function xavUbndEqP(u1, m1, u2, m2) {
  if ((!(m1 === m2))) {
    return null;
  } else if (((m1 === 0n) || al_eq(u1, u2))) {
    return true;
  } else {
    return xavUbndEqLoop(u1, u2, m1, 0n);
  }
}

/** Update common keys in `acc` (started from `u1` with dropped keys removed) to `max(u1[r], u2[r])`. */
// local
/** @param {XaiIntIntMap} acc @param {XaiIntIntMap} u2 @param {bigint} common @param {bigint} r @returns {XaiIntIntMap} */
function xavUbndMergeCommon(acc, u2, common, r) {
  if ((common === 0n)) {
    return acc;
  } else if (((common & 1n) === 0n)) {
    return xavUbndMergeCommon(acc, u2, (common >> 1n), al_wrap((r + 1n)));
  } else {
    const va = (acc.get(r) ?? null);
    const vb = (u2.get(r) ?? null);
    return xavUbndMergeCommon(((vb > va) ? mapPut(acc, r, vb) : acc), u2, (common >> 1n), al_wrap((r + 1n)));
  }
}

/** Merge two `(ubnds, um)` pairs at a CFG join (`max` on common registers, drop others), keeping `u1` eq when unchanged. */
/** @param {XaiIntIntMap} u1 @param {bigint} m1 @param {XaiIntIntMap} u2 @param {bigint} m2 @returns {[XaiIntIntMap, bigint]} */
function xavUbndMerge(u1, m1, u2, m2) {
  if (((m1 === m2) && al_eq(u1, u2))) {
    return [u1, m1];
  } else {
    const common = (m1 & m2);
    if ((common === 0n)) {
      return [((m1 === 0n) ? u1 : ((m2 === 0n) ? u2 : new Map())), 0n];
    } else {
      const drop = (m1 & (common ^ 65535n));
      const u1d = ((drop === 0n) ? u1 : xavUbndDelKillLoop(u1, drop, 0n));
      return [xavUbndMergeCommon(u1d, u2, common, 0n), common];
    }
  }
}

/** Compute `1 << sh` for `sh` in `1..31` (logical right shift upper-bound width for `shr-ri`). */
// local
/** @param {bigint} sh @returns {bigint} */
function xavUbndPow2(sh) {
  return al_wrap((1n << (sh & 63n)));
}

/**
 * Advance per-GPR exclusive unsigned upper bounds `(ubnds, um)` across one MIR instruction.
 * Opcodes verified against `src/xa_ir_asm.aln`: 1=mov-rr, 4=mov-ri, 10=cmp-ri, 13=test-ri (flag-only),
 * 24=sub-rr, 27=xor-rr, 31=and-ri, 35=shr-ri (logical), 36=sar-ri (signed, clears), 141=movzx-rb,
 * 163=xor-rr32. All other GPR writes clear via fail-closed `xav-gpr-write-superset`.
 */
/** @param {readonly unknown[]} ins @param {XaiIntIntMap} ubnds @param {bigint} um @returns {[XaiIntIntMap, bigint]} */
function xavUbndStepInst(ins, ubnds, um) {
  const op = head(ins);
  switch (op) {
    case 0n:
    case 5n:
    case 6n:
    case 7n:
    case 8n:
    case 10n:
    case 13n:
    case 21n:
    case 22n:
    case 28n:
    case 263n:
    case 60n:
    {
      return [ubnds, um];
    }
    case 4n:
    {
      const d = xavI1(ins);
      const imm = xavI2(ins);
      if ((al_truthy(fixnump(imm)) && (imm >= 0n) && (imm <= 2147483646n))) {
        return [mapPut(ubnds, d, al_wrap((imm + 1n))), (um | xavBitm(d))];
      } else {
        return xavUbndDelReg(ubnds, um, d);
      }
    }
    case 24n:
    case 27n:
    case 163n:
    {
      const d = xavI1(ins);
      if (al_equal(d, xavI2(ins))) {
        return [mapPut(ubnds, d, 1n), (um | xavBitm(d))];
      } else {
        return xavUbndDelReg(ubnds, um, d);
      }
    }
    case 1n:
    {
      const d = xavI1(ins);
      const s = xavI2(ins);
      if ((!((um & xavBitm(s)) === 0n))) {
        return [mapPut(ubnds, d, (ubnds.get(s) ?? null)), (um | xavBitm(d))];
      } else {
        return xavUbndDelReg(ubnds, um, d);
      }
    }
    case 31n:
    {
      const d = xavI1(ins);
      const m = xavI2(ins);
      if ((al_truthy(fixnump(m)) && (m >= 0n) && (m <= 2147483646n))) {
        return [mapPut(ubnds, d, al_wrap((m + 1n))), (um | xavBitm(d))];
      } else {
        return xavUbndDelReg(ubnds, um, d);
      }
    }
    case 35n:
    {
      const d = xavI1(ins);
      const imm = xavI2(ins);
      const k = (al_truthy(fixnump(imm)) ? (imm & 63n) : 0n);
      if (((k >= 33n) && (k <= 63n))) {
        return [mapPut(ubnds, d, xavUbndPow2(al_wrap((64n - k)))), (um | xavBitm(d))];
      } else {
        return xavUbndDelReg(ubnds, um, d);
      }
    }
    case 140n:
    {
      const d = xavI2(ins);
      if (((!((um & xavBitm(d)) === 0n)) && ((ubnds.get(d) ?? null) <= 1n))) {
        return [mapPut(ubnds, d, 2n), (um | xavBitm(d))];
      } else {
        return xavUbndDelReg(ubnds, um, d);
      }
    }
    case 141n:
    {
      const d = xavI1(ins);
      return [mapPut(ubnds, d, 256n), (um | xavBitm(d))];
    }
    case 9n:
    case 59n:
    case 53n:
    {
      return xavUbndDelMask(ubnds, um, 4039n);
    }
    default:
    {
      if ((um === 0n)) {
        return [ubnds, 0n];
      } else {
        return xavUbndDelMask(ubnds, um, xavGprWriteSuperset(ins));
      }
    }
  }
}

/**
 * Register equal to `r` at the bound's compare through a same-block copy (`s` the block start): scanning back from
 * `i`, the nearest `mov x, r` or `mov r, x` when neither register is written between it and the compare (`wm`, the
 * registers written so far), else -1. The x86-64 peephole forwards a scrutinee spill into a `mov rax, r11` and then
 * reads the compare from r11 while the jump-table load still indexes with rax.
 */
// local
/** @param {XaiInstVec} imap @param {bigint} s @param {bigint} i @param {bigint} r @param {bigint} wm @returns {bigint} */
function xavUbndCopyPartner(imap, s, i, r, wm) {
  if ((i < s)) {
    return -1n;
  } else {
    const ins = al_at(imap, i);
    const w = xavGprWriteSuperset(ins);
    const d = xavI1(ins);
    const src = xavI2(ins);
    if (((head(ins) === 1n) &&
      al_truthy(fixnump(d)) &&
      al_truthy(fixnump(src)) &&
      (!(d === src)) &&
      ((d === r) || (src === r)))) {
      const x = ((d === r) ? src : d);
      if (((wm & (xavBitm(r) | xavBitm(x))) === 0n)) {
        return x;
      } else {
        return -1n;
      }
    } else if ((!((w & xavBitm(r)) === 0n))) {
      return -1n;
    } else {
      return xavUbndCopyPartner(imap, s, al_wrap((i - 1n)), r, (wm | w));
    }
  }
}

/**
 * Detect an adjacent `cmp-ri r, K` (`op 10`, `0 <= K < 2^31`) immediately followed by an unsigned conditional
 * jump (`op 5|6`, cc in ae/a/b/be/e) ending block `[s, e)` with distinct taken and fallthrough blocks.
 * Returns `(values target-blk reg exclusive-ubnd partner)`, the same bound also holding for `partner` (a copy of `reg`
 * at the compare, xav-ubnd-copy-partner; -1 when none), or `(values -1 -1 0 -1)` when no unsigned bound is proved.
 */
/** @param {XaiInstVec} imap @param {bigint} s @param {bigint} e @param {XaiStrIntMap} l2b @param {bigint} fallBlk */
function xavUbndBranchEdge(imap, s, e, l2b, fallBlk) {
  const [tb, r, k] = xavUbndBranchEdge0(imap, s, e, l2b, fallBlk);
  return [tb, r, k, ((tb < 0n) ? -1n : xavUbndCopyPartner(imap, s, al_wrap((e - 3n)), r, 0n))];
}

/** xav-ubnd-branch-edge without the copy partner: `(values target-blk reg exclusive-ubnd)` or `(values -1 -1 0)`. */
// local
/** @param {XaiInstVec} imap @param {bigint} s @param {bigint} e @param {XaiStrIntMap} l2b @param {bigint} fallBlk */
function xavUbndBranchEdge0(imap, s, e, l2b, fallBlk) {
  const i0 = al_wrap((e - 1n));
  if ((i0 < al_wrap((s + 1n)))) {
    return [-1n, -1n, 0n];
  } else {
    const ins0 = al_at(imap, i0);
    const ins1 = al_at(imap, al_wrap((i0 - 1n)));
    const op0 = head(ins0);
    const op1 = head(ins1);
    if ((!((op1 === 10n) &&
      ((op0 === 5n) || (op0 === 6n)) &&
      al_truthy(fixnump(xavI1(ins1))) &&
      (xavI1(ins1) >= 0n) &&
      (xavI1(ins1) < 16n) &&
      al_truthy(fixnump(xavI2(ins1))) &&
      (xavI2(ins1) >= 0n) &&
      (xavI2(ins1) <= 2147483646n)))) {
      return [-1n, -1n, 0n];
    } else {
      const r = xavI1(ins1);
      const k = xavI2(ins1);
      const cc = xavI1(ins0);
      const tk = xavLblKey(xavI2(ins0));
      const tblk = (l2b.has(tk) ? (l2b.get(tk) ?? null) : -1n);
      if (((tblk < 0n) || (tblk === fallBlk))) {
        return [-1n, -1n, 0n];
      } else if ((al_equal(cc, "ae") && (k >= 1n))) {
        return [fallBlk, r, k];
      } else if (al_equal(cc, "a")) {
        return [fallBlk, r, al_wrap((k + 1n))];
      } else if ((al_equal(cc, "b") && (k >= 1n))) {
        return [tblk, r, k];
      } else if (al_equal(cc, "be")) {
        return [tblk, r, al_wrap((k + 1n))];
      } else if (al_equal(cc, "e")) {
        return [tblk, r, al_wrap((k + 1n))];
      } else if (al_equal(cc, "ne")) {
        return [fallBlk, r, al_wrap((k + 1n))];
      } else {
        return [-1n, -1n, 0n];
      }
    }
  }
}

/** Apply an unsigned upper-bound refinement `(r < u)` to outgoing edges targeting `tgt-blk`. */
/** @param {XaiEdgeList} edges @param {bigint} tgtBlk @param {bigint} r @param {bigint} u @param {XaiEdgeList} acc @returns {XaiEdgeList} */
function xavUbndMarkEdges(edges, tgtBlk, r, u, acc) {
  if ((edges === null)) {
    return reverse(acc);
  } else {
    const ed = head(edges);
    const b = head(ed);
    const st = tail(ed);
    if ((b === tgtBlk)) {
      const [nub, num] = xavUbndTighten(al_at(st, 11n), al_at(st, 12n), r, u);
      return xavUbndMarkEdges(tail(edges), tgtBlk, r, u, cons(
        cons(
          b,
          xavAmirStCfiOf(xavAmirMkSt(
            al_at(st, 0n),
            al_at(st, 1n),
            al_at(st, 2n),
            al_at(st, 3n),
            al_at(st, 4n),
            al_at(st, 5n),
            al_at(st, 6n),
            al_at(st, 7n),
            al_at(st, 8n),
            al_at(st, 9n),
            al_at(st, 10n),
            nub,
            num,
            al_at(st, 13n)
          ), st)
        ),
        acc
      ));
    } else {
      return xavUbndMarkEdges(tail(edges), tgtBlk, r, u, cons(ed, acc));
    }
  }
}

/**
 * Locate the index of the `(44 dst base idx)` table-load instruction for a jump-table block ending at `e - 1`,
 * returning `(values load-idx tlbl)` or `(values -1 nil)`.
 */
/** @param {XaiInstVec} imap @param {bigint} s @param {bigint} cur @param {bigint} dstReg @param {bigint} rem */
function xavAmirJtblLoadSite(imap, s, cur, dstReg, rem) {
  if (((cur < s) || (rem < 0n))) {
    return [-1n, null];
  } else {
    const ins = al_at(imap, cur);
    const op = head(ins);
    if (((op === 44n) && (xavI1(ins) === dstReg))) {
      if (((cur > s) && (xavListLen(ins) === 4n))) {
        const i2 = al_at(imap, al_wrap((cur - 1n)));
        if (((head(i2) === 15n) &&
          (xavI1(i2) === xavI2(ins)) &&
          stringp(xavI2(i2)) &&
          al_truthy(xavAmirUserNsP(xavI2(i2), "xjtbl_")))) {
          return [cur, xavI2(i2)];
        } else {
          return [-1n, null];
        }
      } else {
        return [-1n, null];
      }
    } else if (((op === 9n) ||
      (op === 59n) ||
      (op === 53n) ||
      (op === 54n) ||
      (op === 55n) ||
      (op === 243n) ||
      (op === 244n))) {
      return [-1n, null];
    } else if ((!((xavGprWriteSuperset(ins) & xavBitm(dstReg)) === 0n))) {
      return [-1n, null];
    } else {
      return xavAmirJtblLoadSite(imap, s, al_wrap((cur - 1n)), dstReg, al_wrap((rem - 1n)));
    }
  }
}

/** Verify pre-step at a jump-table `(44 dst base idx)` load that `0 <= unsigned(idx) < span` holds in `st`. */
/** @param {readonly unknown[]} ins @param {XaiAmirSt} st @param {string} tlbl @param {bigint} span @param {string} fnName @param {bigint} idx @returns {string} */
function xavAmirJtblBoundsErr(ins, st, tlbl, span, fnName, idx) {
  const ireg = xavI3(ins);
  const ubnds = al_at(st, 11n);
  const um = al_at(st, 12n);
  if ((span <= 0n)) {
    return (fnName + "@" + al_str(idx) + ": jump-table dispatch " + tlbl + " has non-positive span");
  } else if (((um & xavBitm(ireg)) === 0n)) {
    return (fnName + "@" + al_str(idx) + ": jump-table dispatch " + tlbl + " index " + xavRegName(ireg) + " not proven in [0, " + al_str(span) + ")");
  } else if (((ubnds.get(ireg) ?? null) > span)) {
    return (fnName + "@" + al_str(idx) + ": jump-table dispatch " + tlbl + " index " + xavRegName(ireg) + " bound " + al_str((ubnds.get(ireg) ?? null)) + " exceeds table span " + al_str(span));
  } else {
    return "";
  }
}

/**
 * Exact SysV GPR arity (`1..4`, or `-1` if non-user-callable) for public `rt_ext_bytes_*` builtins emitted by user MIR.
 * Excludes internal helpers (`rt_ext_bytes_resolve`, `rt_ext_bytes_prescan_no_host*`) and data labels.
 */
// local
/** @param {string} nm @returns {bigint} */
function xavAmirRtArityExtBytes(nm) {
  if ((!((al_len(nm) >= 14n) && al_truthy(stringEqAt(nm, 0n, "rt_ext_bytes_"))))) {
    return -1n;
  } else if ((al_equal(nm, "rt_ext_bytes_p") ||
    al_equal(nm, "rt_ext_bytes_from_str") ||
    al_equal(nm, "rt_ext_bytes_len"))) {
    return 1n;
  } else if ((al_equal(nm, "rt_ext_bytes_u8_at") ||
    al_equal(nm, "rt_ext_bytes_u16_at") ||
    al_equal(nm, "rt_ext_bytes_u32_at") ||
    al_equal(nm, "rt_ext_bytes_i64_at") ||
    al_equal(nm, "rt_ext_bytes_u64_at") ||
    al_equal(nm, "rt_ext_bytes_eq"))) {
    return 2n;
  } else if ((al_equal(nm, "rt_ext_bytes_slice") ||
    al_equal(nm, "rt_ext_bytes_to_str") ||
    al_equal(nm, "rt_ext_bytes_eq_str_at"))) {
    return 3n;
  } else if ((al_equal(nm, "rt_ext_bytes_crc32c") ||
    al_equal(nm, "rt_ext_bytes_cmp_str_range") ||
    al_equal(nm, "rt_ext_bytes_f32_dot_at") ||
    al_equal(nm, "rt_ext_bytes_f32_l2_at") ||
    al_equal(nm, "rt_ext_bytes_f32_dot_at_u") ||
    al_equal(nm, "rt_ext_bytes_f32_l2_at_u"))) {
    return 4n;
  } else {
    return -1n;
  }
}

/**
 * Exact SysV GPR arity (`1..6`, or `-1` if non-user-callable) for public `rt_mut_bytes_*` builtins emitted by user MIR.
 * Excludes internal helpers (`rt_mut_bytes_resolve`, `rt_mut_bytes_src_resolve`, `rt_mut_bytes_vp8_fancy_strip`,
 * `rt_mut_bytes_color_strip420`, `rt_mut_bytes_wrap`) and data labels (`rt_mut_bytes_gen`).
 */
// local
/** @param {string} nm @returns {bigint} */
function xavAmirRtArityMutBytes(nm) {
  if ((!((al_len(nm) >= 14n) && al_truthy(stringEqAt(nm, 0n, "rt_mut_bytes_"))))) {
    return -1n;
  } else if ((al_equal(nm, "rt_mut_bytes_p") || al_equal(nm, "rt_mut_bytes_len"))) {
    return 1n;
  } else if ((al_equal(nm, "rt_mut_bytes_u8_at") ||
    al_equal(nm, "rt_mut_bytes_u16_at") ||
    al_equal(nm, "rt_mut_bytes_u32_at") ||
    al_equal(nm, "rt_mut_bytes_i64_at"))) {
    return 2n;
  } else if ((al_equal(nm, "rt_mut_bytes_set_u8") ||
    al_equal(nm, "rt_mut_bytes_set_u16") ||
    al_equal(nm, "rt_mut_bytes_set_u32") ||
    al_equal(nm, "rt_mut_bytes_set_i64"))) {
    return 3n;
  } else if (al_equal(nm, "rt_mut_bytes_fill")) {
    return 4n;
  } else if (al_equal(nm, "rt_mut_bytes_copy_from")) {
    return 5n;
  } else if ((al_equal(nm, "rt_mut_bytes_swizzle4") ||
    al_equal(nm, "rt_mut_bytes_color_conv") ||
    al_equal(nm, "rt_mut_bytes_png_unfilter") ||
    al_equal(nm, "rt_mut_bytes_yuv420_to_rgba"))) {
    return 6n;
  } else {
    return -1n;
  }
}

/**
 * Non-prefix runtime lowering/ABI helpers explicitly emitted by AIR/x86-64 lowering for unprivileged user MIR.
 * Dispatches on byte 3 after confirming the "rt_" prefix for O(1) lookup with zero list allocation. Excludes the
 * raw-pointer runtime-internal helpers (rt_call_clo_vec, rt_big_cmp_abs, rt_cstr_to_num, rt_crc32c_hw, rt_el_core,
 * rt_ryu_ent_mv, rt_sha256_blocks_shani, rt_sha1_blocks_shani, rt_vref_f64s, rt_vref_i64s) and rt_error, which user MIR never calls.
 */
// local
/** @param {string} lbl @returns {boolean} */
function xavAmirRtCoreAllowP(lbl) {
  if ((al_len(lbl) < 6n)) {
    return null;
  } else {
    switch (al_at(lbl, 3n)) {
      case 97n:
      {
        return (
          al_equal(lbl, "rt_alloc") ||
          (
            al_equal(lbl, "rt_alloc_slow") ||
            (
              al_equal(lbl, "rt_alloc_clo") ||
              (
                al_equal(lbl, "rt_arena_enter") ||
                (
                  al_equal(lbl, "rt_arena_exit") ||
                  (
                    al_equal(lbl, "rt_arena_exit_mv") ||
                    (
                      al_equal(lbl, "rt_arena_unwind_to") ||
                      (
                        al_equal(lbl, "rt_arena_unwind_to_depth") ||
                        (al_equal(lbl, "rt_add2") || al_equal(lbl, "rt_add2_fold"))
                      )
                    )
                  )
                )
              )
            )
          )
        );
      }
      case 98n:
      {
        return al_equal(lbl, "rt_bad_ret");
      }
      case 99n:
      {
        return (al_equal(lbl, "rt_call_clo") || (al_equal(lbl, "rt_cmp") || al_equal(lbl, "rt_cmp_i")));
      }
      case 100n:
      {
        return (al_equal(lbl, "rt_div_zero") || al_equal(lbl, "rt_div2"));
      }
      case 101n:
      {
        return (al_equal(lbl, "rt_equal_bool") || al_bool((xavAmirRtArityExtBytes(lbl) >= 0n)));
      }
      case 102n:
      {
        return (
          al_equal(lbl, "rt_fx_ovf") ||
          (
            al_equal(lbl, "rt_f64_both") ||
            (
              al_equal(lbl, "rt_f64_box") ||
              (
                al_equal(lbl, "rt_f64_box_slow") ||
                (
                  al_equal(lbl, "rt_f64_to_str_raw") ||
                  (
                    al_equal(lbl, "rt_f64_unbox") ||
                    (
                      al_equal(lbl, "rt_f64_from_i64_u") ||
                      (
                        al_equal(lbl, "rt_fma_soft_f64") ||
                        (
                          al_equal(lbl, "rt_fma_soft_f32") ||
                          (
                            al_equal(lbl, "rt_fmsub_soft_f64") ||
                            (
                              al_equal(lbl, "rt_fmsub_soft_f32") ||
                              (
                                al_equal(lbl, "rt_fma_soft_v2f64") ||
                                (
                                  al_equal(lbl, "rt_fma_soft_v4f32") ||
                                  (
                                    al_equal(lbl, "rt_f16_to_f32") ||
                                    (
                                      al_equal(lbl, "rt_f32_to_f16") ||
                                      (al_equal(lbl, "rt_f16_widen_v") || al_equal(lbl, "rt_f16_narrow_v"))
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
      case 103n:
      {
        return al_equal(lbl, "rt_gc_oom");
      }
      case 105n:
      {
        return al_equal(lbl, "rt_i64_to_val");
      }
      case 109n:
      {
        return (
          al_equal(lbl, "rt_mul2") ||
          (
            al_equal(lbl, "rt_mul2_fold") ||
            (
              al_equal(lbl, "rt_mod2") ||
              (al_equal(lbl, "rt_map_get_str_range") || al_bool((xavAmirRtArityMutBytes(lbl) >= 0n)))
            )
          )
        );
      }
      case 110n:
      {
        return al_equal(lbl, "rt_neg");
      }
      case 114n:
      {
        return al_equal(lbl, "rt_rem_slot");
      }
      case 115n:
      {
        return (
          al_equal(lbl, "rt_sandbox_fuel_err") ||
          (
            al_equal(lbl, "rt_sandbox_tick") ||
            (
              al_equal(lbl, "rt_sb_cap_err") ||
              (
                al_equal(lbl, "rt_sb_stack_err") ||
                (
                  al_equal(lbl, "rt_soft_f64_floor") ||
                  (
                    al_equal(lbl, "rt_soft_f64_ceil") ||
                    (
                      al_equal(lbl, "rt_soft_f64_trunc") ||
                      (
                        al_equal(lbl, "rt_soft_f64_round") ||
                        (
                          al_equal(lbl, "rt_sub2") ||
                          (
                            al_equal(lbl, "rt_sub2_fold") ||
                            (
                              al_equal(lbl, "rt_slice_chk") ||
                              (
                                al_equal(lbl, "rt_str_append2") ||
                                (
                                  al_equal(lbl, "rt_str_range_eq") ||
                                  (al_equal(lbl, "rt_str_range_to_str") || al_equal(lbl, "rt_str_range_to_sym"))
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
      case 116n:
      {
        return (
          al_equal(lbl, "rt_tail_guard") ||
          (al_equal(lbl, "rt_tail_guard_chk") || al_equal(lbl, "rt_type_err"))
        );
      }
      case 117n:
      {
        return (al_equal(lbl, "rt_unwind_return") || al_equal(lbl, "rt_u64_to_val"));
      }
      case 118n:
      {
        return (al_equal(lbl, "rt_val_to_i64") || al_equal(lbl, "rt_val_to_raw_i64"));
      }
      case 119n:
      {
        return (
          al_equal(lbl, "rt_w1d_in_nursery") ||
          (
            al_equal(lbl, "rt_w1d_vec_writable") ||
            (
              al_equal(lbl, "rt_w1d_strbuf_writable") ||
              (
                al_equal(lbl, "rt_w1d_hash_seed") ||
                (
                  al_equal(lbl, "rt_w1d_u64_to_val") ||
                  (al_equal(lbl, "rt_w1d_i64_to_val") || al_equal(lbl, "rt_w1d_val_to_low_u64"))
                )
              )
            )
          )
        );
      }
      case 120n:
      {
        return al_equal(lbl, "rt_x64_wr_slow");
      }
      default:
      {
        return null;
      }
    }
  }
}

/** Only names in the public ACR arity table are callable. Family prefixes are dispatch keys, not grants. */
// local
/** @param {string} lbl @returns {boolean} */
function xavAmirRtAcrAllowP(lbl) {
  return al_bool((xavAmirRtArityAcr(lbl) >= 0n));
}

/**
 * Tier A FFI allowlist: the exact `rt_ffi_*` entrypoints the compiler emits for user MIR (src/xa_comp_mac.aln,
 * src/xa_air_lower*.aln, src/xa_be_x64*.aln), dispatched in O(1) on byte 7, so a new internal FFI helper (`*_raw`,
 * `*_slow`, cleanup, trap or sandbox-cap routines) is never user-callable by accident.
 */
// local
/** @param {string} lbl @returns {boolean} */
function xavAmirRtFfiAllowP(lbl) {
  if ((al_len(lbl) < 9n)) {
    return null;
  } else {
    switch (al_at(lbl, 7n)) {
      case 97n:
      {
        return al_equal(lbl, "rt_ffi_alloc_buf");
      }
      case 98n:
      {
        return (al_equal(lbl, "rt_ffi_bool_to_val") || al_equal(lbl, "rt_ffi_box_f64"));
      }
      case 99n:
      {
        return (
          al_equal(lbl, "rt_ffi_cleanup_pop_one") ||
          (
            al_equal(lbl, "rt_ffi_cleanup_unwind") ||
            (
              al_equal(lbl, "rt_ffi_clear_last_err") ||
              (al_equal(lbl, "rt_ffi_copy_at") || al_equal(lbl, "rt_ffi_cstr_to_val"))
            )
          )
        );
      }
      case 101n:
      {
        return al_equal(lbl, "rt_ffi_ext_bytes_wrap");
      }
      case 102n:
      {
        return (
          al_equal(lbl, "rt_ffi_f64_dot_norm_ptr") ||
          (
            al_equal(lbl, "rt_ffi_f64_dot_ptr") ||
            (
              al_equal(lbl, "rt_ffi_f64_dot_ptr_u") ||
              (al_equal(lbl, "rt_ffi_find_json_special") || al_equal(lbl, "rt_ffi_free_buf"))
            )
          )
        );
      }
      case 104n:
      {
        return (
          al_equal(lbl, "rt_ffi_handle_new") ||
          (
            al_equal(lbl, "rt_ffi_handle_get") ||
            (
              al_equal(lbl, "rt_ffi_handle_set") ||
              (
                al_equal(lbl, "rt_ffi_handle_take") ||
                (
                  al_equal(lbl, "rt_ffi_handle_put") ||
                  (
                    al_equal(lbl, "rt_ffi_handle_poison") ||
                    (al_equal(lbl, "rt_ffi_handle_free") || al_equal(lbl, "rt_ffi_handle_valid_p"))
                  )
                )
              )
            )
          )
        );
      }
      case 105n:
      {
        return al_equal(lbl, "rt_ffi_i64_to_val");
      }
      case 109n:
      {
        return (
          al_equal(lbl, "rt_ffi_memcpy") ||
          (al_equal(lbl, "rt_ffi_memeq") || al_equal(lbl, "rt_ffi_memset"))
        );
      }
      case 110n:
      {
        return al_equal(lbl, "rt_ffi_null_ptr");
      }
      case 112n:
      {
        return (
          al_equal(lbl, "rt_ffi_parse_f64_to") ||
          (
            al_equal(lbl, "rt_ffi_parse_i64_to") ||
            (al_equal(lbl, "rt_ffi_ptr_add") || al_equal(lbl, "rt_ffi_ptr_null_p"))
          )
        );
      }
      case 114n:
      {
        return (
          al_equal(lbl, "rt_ffi_read_bytes") ||
          (
            al_equal(lbl, "rt_ffi_read_cstr") ||
            (
              al_equal(lbl, "rt_ffi_read_f32") ||
              (
                al_equal(lbl, "rt_ffi_read_f64") ||
                (
                  al_equal(lbl, "rt_ffi_read_f64_vec") ||
                  (
                    al_equal(lbl, "rt_ffi_read_f64_vec_into") ||
                    (
                      al_equal(lbl, "rt_ffi_read_i32") ||
                      (
                        al_equal(lbl, "rt_ffi_read_i64") ||
                        (
                          al_equal(lbl, "rt_ffi_read_i64_fx") ||
                          (
                            al_equal(lbl, "rt_ffi_read_i64_vec") ||
                            (
                              al_equal(lbl, "rt_ffi_read_leb128_to") ||
                              (
                                al_equal(lbl, "rt_ffi_read_str") ||
                                (
                                  al_equal(lbl, "rt_ffi_read_u32") ||
                                  (
                                    al_equal(lbl, "rt_ffi_read_u32_be") ||
                                    (
                                      al_equal(lbl, "rt_ffi_read_u64_be") ||
                                      (
                                        al_equal(lbl, "rt_ffi_read_u8") ||
                                        (al_equal(lbl, "rt_ffi_read_zigzag_array") || al_equal(lbl, "rt_ffi_read_zigzag_to"))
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
      case 115n:
      {
        return (
          al_equal(lbl, "rt_ffi_scan_copy_json_str") ||
          (
            al_equal(lbl, "rt_ffi_secret_alloc") ||
            (
              al_equal(lbl, "rt_ffi_set_last_err") ||
              (
                al_equal(lbl, "rt_ffi_set_last_err_val") ||
                (
                  al_equal(lbl, "rt_ffi_skip_json_ws") ||
                  (
                    al_equal(lbl, "rt_ffi_span_eq") ||
                    (al_equal(lbl, "rt_ffi_state_get") || al_equal(lbl, "rt_ffi_state_set"))
                  )
                )
              )
            )
          )
        );
      }
      case 117n:
      {
        return al_equal(lbl, "rt_ffi_u64_to_val");
      }
      case 118n:
      {
        return (
          al_equal(lbl, "rt_ffi_val_to_bool") ||
          (
            al_equal(lbl, "rt_ffi_val_to_cstr_buf") ||
            (
              al_equal(lbl, "rt_ffi_val_to_f32") ||
              (
                al_equal(lbl, "rt_ffi_val_to_f64") ||
                (
                  al_equal(lbl, "rt_ffi_val_to_i32") ||
                  (
                    al_equal(lbl, "rt_ffi_val_to_i64") ||
                    (al_equal(lbl, "rt_ffi_val_to_u32") || al_equal(lbl, "rt_ffi_val_to_u64"))
                  )
                )
              )
            )
          )
        );
      }
      case 119n:
      {
        return (
          al_equal(lbl, "rt_ffi_write_bytes") ||
          (
            al_equal(lbl, "rt_ffi_write_f32") ||
            (
              al_equal(lbl, "rt_ffi_write_f64") ||
              (
                al_equal(lbl, "rt_ffi_write_f64_vec") ||
                (
                  al_equal(lbl, "rt_ffi_write_i32") ||
                  (
                    al_equal(lbl, "rt_ffi_write_i64") ||
                    (
                      al_equal(lbl, "rt_ffi_write_i64_dec") ||
                      (
                        al_equal(lbl, "rt_ffi_write_i64_vec") ||
                        (
                          al_equal(lbl, "rt_ffi_write_leb128") ||
                          (
                            al_equal(lbl, "rt_ffi_write_u32_be") ||
                            (
                              al_equal(lbl, "rt_ffi_write_u64_be") ||
                              (
                                al_equal(lbl, "rt_ffi_write_u8") ||
                                (
                                  al_equal(lbl, "rt_ffi_write_zigzag") ||
                                  (al_equal(lbl, "rt_ffi_write_zigzag_array") || al_equal(lbl, "rt_ffi_write_zigzag_from"))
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
      case 122n:
      {
        return al_equal(lbl, "rt_ffi_zeroize");
      }
      default:
      {
        return null;
      }
    }
  }
}

/**
 * True when `lbl` is a runtime-internal argument-taking `rt_err_*` helper that compiled user MIR never calls directly
 * (user MIR only emits `rt_err_i64_val` and 0-argument error traps).
 */
// local
/** @param {string} lbl @returns {boolean} */
function xavAmirRtInternalErrP(lbl) {
  return (
    (al_len(lbl) >= 10n)
      ? (
        al_truthy(stringEqAt(lbl, 0n, "rt_err_"))
          ? (
            al_equal(lbl, "rt_err_i64_msg") ||
            (
              al_equal(lbl, "rt_err_arity_clo") ||
              (
                al_equal(lbl, "rt_err_vsz") ||
                (
                  al_equal(lbl, "rt_err_expects") ||
                  (
                    al_equal(lbl, "rt_err_len_type") ||
                    (
                      al_equal(lbl, "rt_err_not_f64") ||
                      (
                        al_equal(lbl, "rt_err_not_i64v") ||
                        (
                          al_equal(lbl, "rt_err_not_f64v") ||
                          (
                            al_equal(lbl, "rt_err_not_f32v") ||
                            (al_equal(lbl, "rt_err_not_i32v") || al_equal(lbl, "rt_err_not_u8v"))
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
  );
}

/**
 * Tier A fast path for an `rt_*` string already cleared by `internal-unwind-p` and `rt-data-lbl-p`.
 * Explicitly excludes runtime-internal argument-taking `rt_err_*` helpers and `pal_`/`lib_` sub-prefixes.
 */
// local
/** @param {string} lbl @returns {boolean} */
function xavAmirRtCallableFastP(lbl) {
  if (al_truthy(xavAmirRtInternalErrP(lbl))) {
    return null;
  } else if (al_truthy(stringEqAt(lbl, 0n, "rt_b_"))) {
    return (
      al_bool((!(al_truthy(stringEqAt(lbl, 5n, "pal_"))))) &&
      al_bool((!(al_truthy(stringEqAt(lbl, 5n, "lib_")))))
    );
  } else if (al_truthy(xavTrapLabelP(lbl))) {
    return true;
  } else if (al_truthy(stringEqAt(lbl, 0n, "rt_err_"))) {
    return true;
  } else if (al_truthy(stringEqAt(lbl, 0n, "rt_prim_"))) {
    return true;
  } else if (al_truthy(stringEqAt(lbl, 0n, "rt_fbip_"))) {
    return (
      al_bool((!(al_truthy(stringEqAt(lbl, 8n, "pal_"))))) &&
      al_bool((!(al_truthy(stringEqAt(lbl, 8n, "lib_")))))
    );
  } else if (al_truthy(stringEqAt(lbl, 0n, "rt_ffi_"))) {
    return xavAmirRtFfiAllowP(lbl);
  } else if (al_truthy(stringEqAt(lbl, 0n, "rt_acr_"))) {
    return xavAmirRtAcrAllowP(lbl);
  } else {
    return xavAmirRtCoreAllowP(lbl);
  }
}

/**
 * Tier A (default): true when `lbl` is an audited user-callable `rt_*` runtime entrypoint.
 * Rejects all `rt_pal_*`, `rt_gc_run`, `rt_old_alloc`, `rt_w1s_*`, `rt_w2s_*`, `rt_w2p_*`,
 * `rt_acr_reactor_*`, `rt_acr_slab_*`, `rt_acr_uring_*`, `rt_acr_ctx_*`, `rt_lib_*`, `rt_perm_*`,
 * `rt_clone_thread`, `rt_jit_invoke_tramp`, raw internal FFI/ACR/crypto helpers, and any uncatalogued symbol.
 */
/** @returns {boolean} */
function xavAmirRtCallableP(lbl) {
  if ((!stringp(lbl))) {
    return null;
  } else if ((!(al_truthy(stringEqAt(lbl, 0n, "rt_"))))) {
    return true;
  } else if (al_truthy(xavAmirInternalUnwindP(lbl))) {
    return null;
  } else if (al_truthy(xavAmirRtDataLblP(lbl))) {
    return null;
  } else {
    return xavAmirRtCallableFastP(lbl);
  }
}

/**
 * True when a `rt_b_*` or `rt_clo_*` suffix names an effectful builtin (IO/FS/Net/Exec/Actors/JIT/FFI).
 * Dispatches on the first byte of `suf` so pure builtins reject in 1-4 prefix checks.
 */
// local
/** @param {string} suf @returns {boolean} */
function xavAmirEffectfulBuiltinSuffixP(suf) {
  if ((al_len(suf) === 0n)) {
    return null;
  } else {
    switch (al_at(suf, 0n)) {
      case 97n:
      {
        return stringEqAt(suf, 0n, "append_file");
      }
      case 98n:
      {
        return stringEqAt(suf, 0n, "bytes_write_file");
      }
      case 99n:
      {
        return stringEqAt(suf, 0n, "cli_args");
      }
      case 100n:
      {
        return stringEqAt(suf, 0n, "demonitor");
      }
      case 101n:
      {
        return al_or(
          stringEqAt(suf, 0n, "exit_signal"),
          () => al_or(stringEqAt(suf, 0n, "eval"), () => stringEqAt(suf, 0n, "exit"))
        );
      }
      case 102n:
      {
        return al_or(
          stringEqAt(suf, 0n, "fd_"),
          () => al_or(
            stringEqAt(suf, 0n, "ffi_"),
            () => al_or(stringEqAt(suf, 0n, "future"), () => stringEqAt(suf, 0n, "force"))
          )
        );
      }
      case 103n:
      {
        return stringEqAt(suf, 0n, "getenv");
      }
      case 108n:
      {
        return al_or(
          stringEqAt(suf, 0n, "link"),
          () => al_or(stringEqAt(suf, 0n, "load"), () => stringEqAt(suf, 0n, "lib_"))
        );
      }
      case 109n:
      {
        return al_or(
          stringEqAt(suf, 0n, "mmap_"),
          () => al_or(
            stringEqAt(suf, 0n, "monitor"),
            () => al_or(stringEqAt(suf, 0n, "monotonic_"), () => stringEqAt(suf, 0n, "make_pid"))
          )
        );
      }
      case 110n:
      {
        return stringEqAt(suf, 0n, "node_");
      }
      case 112n:
      {
        return al_or(
          stringEqAt(suf, 0n, "proc_"),
          () => al_or(
            stringEqAt(suf, 0n, "print"),
            () => al_or(
              stringEqAt(suf, 0n, "pid_alive"),
              () => al_or(
                stringEqAt(suf, 0n, "par_run"),
                () => al_or(
                  stringEqAt(suf, 0n, "pmap"),
                  () => al_or(stringEqAt(suf, 0n, "pfold"), () => stringEqAt(suf, 0n, "pal_"))
                )
              )
            )
          )
        );
      }
      case 114n:
      {
        return al_or(stringEqAt(suf, 0n, "read_"), () => stringEqAt(suf, 0n, "recv"));
      }
      case 115n:
      {
        return al_or(
          stringEqAt(suf, 0n, "sys_"),
          () => al_or(
            stringEqAt(suf, 0n, "shm_"),
            () => al_or(
              stringEqAt(suf, 0n, "spawn"),
              () => al_or(
                stringEqAt(suf, 0n, "send"),
                () => al_or(
                  stringEqAt(suf, 0n, "self"),
                  () => al_or(
                    stringEqAt(suf, 0n, "sleep"),
                    () => al_or(
                      stringEqAt(suf, 0n, "secret_slot_random"),
                      () => stringEqAt(suf, 0n, "secret_slot_from_ffi")
                    )
                  )
                )
              )
            )
          )
        );
      }
      case 116n:
      {
        return al_or(
          stringEqAt(suf, 0n, "tcp_"),
          () => al_or(stringEqAt(suf, 0n, "tcp6_"), () => stringEqAt(suf, 0n, "trap_exit"))
        );
      }
      case 117n:
      {
        return al_or(
          stringEqAt(suf, 0n, "udp_"),
          () => al_or(
            stringEqAt(suf, 0n, "unix_"),
            () => al_or(stringEqAt(suf, 0n, "uring_"), () => stringEqAt(suf, 0n, "unlink"))
          )
        );
      }
      case 119n:
      {
        return al_or(stringEqAt(suf, 0n, "write_"), () => stringEqAt(suf, 0n, "wall_"));
      }
      case 120n:
      {
        return al_or(stringEqAt(suf, 0n, "xa_jit_"), () => stringEqAt(suf, 0n, "xa_try"));
      }
      default:
      {
        return null;
      }
    }
  }
}

/** Tier B fast path for an `rt_*` string already cleared by Tier A (`xav-amir-rt-callable-fast-p`). */
// local
/** @param {string} lbl @returns {boolean} */
function xavAmirRtStrictUnprivFastP(lbl) {
  if (al_truthy(stringEqAt(lbl, 0n, "rt_b_"))) {
    return al_bool((!(al_truthy(xavAmirEffectfulBuiltinSuffixP(al_sub(lbl, 5n, al_len(lbl)))))));
  } else if (al_truthy(stringEqAt(lbl, 0n, "rt_ffi_"))) {
    return null;
  } else if (al_truthy(stringEqAt(lbl, 0n, "rt_fbip_ffi_"))) {
    return null;
  } else if (al_truthy(stringEqAt(lbl, 0n, "rt_acr_"))) {
    return null;
  } else {
    return true;
  }
}

/**
 * Tier B (`--strict-unpriv`): true when `lbl` is permitted in capability-free pure unprivileged MIR.
 * Rejects all `rt_ffi_*`, `rt_fbip_ffi_*`, `rt_acr_*`, and effectful `rt_b_*` entrypoints.
 */
/** @returns {boolean} */
function xavAmirRtStrictUnprivP(lbl) {
  if ((!al_truthy(xavAmirRtCallableP(lbl)))) {
    return null;
  } else if ((!stringp(lbl))) {
    return null;
  } else if ((!(al_truthy(stringEqAt(lbl, 0n, "rt_"))))) {
    return true;
  } else {
    return xavAmirRtStrictUnprivFastP(lbl);
  }
}

/** Tier B (`--strict-unpriv`): true when static builtin closure `lbl` (`rt_clo_*`) is pure and may be materialized. */
/** @returns {boolean} */
function xavAmirCloStrictUnprivP(lbl) {
  if ((!stringp(lbl))) {
    return true;
  } else if (al_truthy(stringEqAt(lbl, 0n, "rt_acr_clo_"))) {
    return null;
  } else if ((!(al_truthy(stringEqAt(lbl, 0n, "rt_clo_"))))) {
    return true;
  } else {
    return al_bool((!(al_truthy(xavAmirEffectfulBuiltinSuffixP(al_sub(lbl, 7n, al_len(lbl)))))));
  }
}

/**
 * Tier B (`--strict-unpriv`): true when `lbl` names an unverified cross-unit symbol: a label outside `rt_*` and
 * outside this dump's function entries that carries an XAO object prefix, a cross-unit `xfn_`/`xfn:` entry, or a
 * bare exported closure `xclo:<name>` whose `xfn:<name>` this dump does not define.
 */
/** @param {XaiStrSet} fnEntries @returns {boolean} */
function xavAmirStrictCrossUnitLblP(lbl, fnEntries) {
  if ((!stringp(lbl))) {
    return null;
  } else if (al_truthy(stringEqAt(lbl, 0n, "rt_"))) {
    return null;
  } else if (fnEntries.has(lbl)) {
    return null;
  } else if ((xavAmirObjpfxLen(lbl) > 0n)) {
    return true;
  } else if ((al_truthy(stringEqAt(lbl, 0n, "xfn_")) || al_truthy(stringEqAt(lbl, 0n, "xfn:")))) {
    return true;
  } else if (al_truthy(stringEqAt(lbl, 0n, "xclo:"))) {
    return al_bool((!(fnEntries.has(("xfn:" + al_sub(lbl, 5n, al_len(lbl)))))));
  } else {
    return null;
  }
}

/** True when any 8-byte aligned frame slot in `[lo, hi)` is tagged raw, uninitialized, or a dead call-clobbered spill. */
// local
/** @param {XaiRslotsMap} rslots @param {bigint} lo @param {bigint} hi @returns {boolean} */
function xavAmirStagedSlotsBadP(rslots, lo, hi) {
  if ((lo >= hi)) {
    return null;
  } else if (al_truthy((() => {
    const v = xavRsGet(rslots, lo);
    return (
      al_bool((!(v === null))) &&
      (
        al_bool((!(al_eq(v, sym("nfx"))))) &&
        (al_bool((!(al_eq(v, sym("nfx-nil"))))) && al_bool((!(al_eq(v, sym("fx"))))))
      )
    );
  })())) {
    return true;
  } else {
    return xavAmirStagedSlotsBadP(rslots, al_wrap((lo + 8n)), hi);
  }
}

/**
 * Check staged-argument frame window for `(count-reg, base-reg)`: fails closed unless `count-reg` has a proven
 * unsigned upper bound `N = ub - 1`. When `N == 0`, `base-reg` is never dereferenced; when `N > 0`, `base-reg`
 * MUST be a tracked frame pointer at an aligned offset inside both the allocated stack `[rsp+8 .. -8)` and the
 * counted GC-slot window `[rbp - 8*(nslots+1) .. rbp - 8)` whose entire footprint `[off .. off + 8*N)` holds
 * initialized tagged values and stays strictly below `-8`.
 */
// local
/** @param {XaiAmirSt} st @param {bigint} cntReg @param {bigint} baseReg @param {string} tgt @param {string} fnName @param {bigint} idx @returns {string} */
function xavAmirStagedWindowErr(st, cntReg, baseReg, tgt, fnName, idx) {
  const fpm = al_at(st, 10n);
  const ubnds = al_at(st, 11n);
  const um = al_at(st, 12n);
  const flags = al_at(st, 2n);
  const framed = xavFlagPm(flags, 1n);
  const hasPushi = xavFlagPm(flags, 2n);
  const nslots = al_at(st, 1n);
  const be = ((al_len(fpm) === 0n) ? null : al_map_get_or(fpm, baseReg, null));
  if (((um & xavBitm(cntReg)) === 0n)) {
    return (fnName + "@" + al_str(idx) + ": staged-array count in " + xavRegName(cntReg) + " has no proven upper bound for " + tgt);
  } else {
    const maxCnt = al_wrap(((ubnds.get(cntReg) ?? null) - 1n));
    if ((maxCnt <= 0n)) {
      return "";
    } else if (((be === null) || (!al_truthy(framed)) || (!al_truthy(hasPushi)) || (!numberp(be)))) {
      return (fnName + "@" + al_str(idx) + ": staged-array base in " + xavRegName(baseReg) + " is not a counted frame pointer for " + tgt);
    } else {
      const rbpOff = al_wrap((be + 8n));
      const gcLo = al_wrap((-8n * al_wrap((nslots + 1n))));
      const endOff = al_wrap((rbpOff + al_wrap((8n * maxCnt))));
      if ((rbpOff < al_wrap((al_at(st, 0n) + 8n)))) {
        return (fnName + "@" + al_str(idx) + ": staged-array base [rbp" + al_str(rbpOff) + "] below allocated stack rsp for " + tgt);
      } else if (((rbpOff < gcLo) || (rbpOff >= -8n) || (!((rbpOff & 7n) === 0n)))) {
        return (fnName + "@" + al_str(idx) + ": staged-array base [rbp" + al_str(rbpOff) + "] outside counted GC window for " + tgt);
      } else if ((endOff > -8n)) {
        return (fnName + "@" + al_str(idx) + ": staged-array footprint [rbp" + al_str(rbpOff) + " + " + al_str(al_wrap((8n * maxCnt))) + ") overlaps protected frame header for " + tgt);
      } else if (al_truthy(xavAmirStagedSlotsBadP(al_at(st, 6n), rbpOff, endOff))) {
        return (fnName + "@" + al_str(idx) + ": staged-array footprint [rbp" + al_str(rbpOff) + ".." + al_str(endOff) + ") contains raw/uninit slot for " + tgt);
      } else {
        return "";
      }
    }
  }
}

/** Check one SysV/closure argument register `r` at a call/jmp to `tgt` (or indirect when `tgt` is nil). */
// local
/** @param {bigint} r @param {XaiFpMap} fpm @param {bigint} dm @param {bigint} allowFrameR @param {bigint} allowElblR @param {bigint} allowTcR @param {string} fnName @param {bigint} idx @returns {string} */
function xavAmirCheckArgReg(r, fpm, dm, tgt, allowFrameR, allowElblR, allowTcR, fnName, idx) {
  const bit = xavBitm(r);
  if (((!(r === allowTcR)) && fpm.has(al_wrap((r + 16n))))) {
    return (fnName + "@" + al_str(idx) + ": thread-context pointer passed in " + xavRegName(r) + " to " + ((tgt === null) ? "<indirect>" : al_str(tgt)));
  } else if ((!((al_map_get_or(fpm, 36n, 0n) & bit) === 0n))) {
    return (fnName + "@" + al_str(idx) + ": local code label passed in " + xavRegName(r) + " to " + ((tgt === null) ? "<indirect>" : al_str(tgt)));
  } else if (((!(r === allowElblR)) && (!((al_map_get_or(fpm, 37n, 0n) & bit) === 0n)))) {
    return (fnName + "@" + al_str(idx) + ": rip-relative label address passed in " + xavRegName(r) + " to " + ((tgt === null) ? "<indirect>" : al_str(tgt)));
  } else if (((!(r === allowFrameR)) && fpm.has(r))) {
    return (fnName + "@" + al_str(idx) + ": frame pointer passed in " + xavRegName(r) + " to " + ((tgt === null) ? "<indirect>" : al_str(tgt)));
  } else if (((!((dm & bit) === 0n)) && al_truthy(xavAmirClobArgCheckedP(tgt, r)))) {
    return (fnName + "@" + al_str(idx) + ": call-clobbered register passed in " + xavRegName(r) + " to " + al_str(tgt));
  } else {
    return "";
  }
}

/**
 * True when a call-clobbered dead register (state slot 13) in `r` must be rejected at a transfer to `tgt`: every
 * direct target but an indirect one (`nil`, whose arity is unknown), the published multi-value return registers
 * (checked through the slot-13 publication bad flag instead), r10 of rt_call_clo (an output there) and the
 * forwarded argument registers of rt_tail_guard (checked against the tail callee, xav-amir-tg-clob-err).
 */
// local
/** @param {bigint} r @returns {boolean} */
function xavAmirClobArgCheckedP(tgt, r) {
  if ((tgt === null)) {
    return null;
  } else if (al_equal(tgt, "<mv-return>")) {
    return null;
  } else if (al_equal(tgt, "rt_call_clo")) {
    return al_bool((!(r === 10n)));
  } else if (al_equal(tgt, "rt_tail_guard")) {
    return al_bool((r === 11n));
  } else {
    return true;
  }
}

/** Check every GPR set in `mask` (ascending register order) at a transfer to `tgt` with xav-amir-check-arg-reg. */
/** @param {bigint} mask @param {bigint} r @param {XaiFpMap} fpm @param {bigint} dm @param {bigint} allowFrameR @param {bigint} allowElblR @param {bigint} allowTcR @param {string} fnName @param {bigint} idx @returns {string} */
function xavAmirCheckMaskRegs(mask, r, fpm, dm, tgt, allowFrameR, allowElblR, allowTcR, fnName, idx) {
  if (((mask === 0n) || (r >= 16n))) {
    return "";
  } else if (((mask & 1n) === 0n)) {
    return xavAmirCheckMaskRegs((mask >> 1n), al_wrap((r + 1n)), fpm, dm, tgt, allowFrameR, allowElblR, allowTcR, fnName, idx);
  } else {
    const e = xavAmirCheckArgReg(r, fpm, dm, tgt, allowFrameR, allowElblR, allowTcR, fnName, idx);
    if ((!(al_equal(e, "")))) {
      return e;
    } else {
      return xavAmirCheckMaskRegs((mask >> 1n), al_wrap((r + 1n)), fpm, dm, tgt, allowFrameR, allowElblR, allowTcR, fnName, idx);
    }
  }
}

/** Check the first `n` SysV GPR argument registers (`rdi, rsi, rdx, rcx, r8, r9`) in exact order with zero list allocation. */
// local
/** @param {bigint} n @param {XaiFpMap} fpm @param {bigint} dm @param {bigint} allowFrameR @param {bigint} allowElblR @param {bigint} allowTcR @param {string} fnName @param {bigint} idx @returns {string} */
function xavAmirCheckSysvN(n, fpm, dm, tgt, allowFrameR, allowElblR, allowTcR, fnName, idx) {
  if ((n <= 0n)) {
    return "";
  } else {
    const e1 = xavAmirCheckArgReg(7n, fpm, dm, tgt, allowFrameR, allowElblR, allowTcR, fnName, idx);
    if (((!(al_equal(e1, ""))) || (n <= 1n))) {
      return e1;
    } else {
      const e2 = xavAmirCheckArgReg(6n, fpm, dm, tgt, allowFrameR, allowElblR, allowTcR, fnName, idx);
      if (((!(al_equal(e2, ""))) || (n <= 2n))) {
        return e2;
      } else {
        const e3 = xavAmirCheckArgReg(2n, fpm, dm, tgt, allowFrameR, allowElblR, allowTcR, fnName, idx);
        if (((!(al_equal(e3, ""))) || (n <= 3n))) {
          return e3;
        } else {
          const e4 = xavAmirCheckArgReg(1n, fpm, dm, tgt, allowFrameR, allowElblR, allowTcR, fnName, idx);
          if (((!(al_equal(e4, ""))) || (n <= 4n))) {
            return e4;
          } else {
            const e5 = xavAmirCheckArgReg(8n, fpm, dm, tgt, allowFrameR, allowElblR, allowTcR, fnName, idx);
            if (((!(al_equal(e5, ""))) || (n <= 5n))) {
              return e5;
            } else {
              return xavAmirCheckArgReg(9n, fpm, dm, tgt, allowFrameR, allowElblR, allowTcR, fnName, idx);
            }
          }
        }
      }
    }
  }
}

/** Check closure-call argument registers `(7, 6, 2, 10)` in exact order with zero list allocation. */
// local
/** @param {XaiFpMap} fpm @param {bigint} dm @param {bigint} allowFrameR @param {string} fnName @param {bigint} idx @returns {string} */
function xavAmirCheckCloRegs(fpm, dm, tgt, allowFrameR, fnName, idx) {
  const e = xavAmirCheckSysvN(3n, fpm, dm, tgt, allowFrameR, -1n, -1n, fnName, idx);
  if ((!(al_equal(e, "")))) {
    return e;
  } else {
    return xavAmirCheckArgReg(10n, fpm, dm, tgt, allowFrameR, -1n, -1n, fnName, idx);
  }
}

/** Check `rt_tail_guard` argument registers `(7, 6, 2, 1, 8, 9, 10, 0, 11)` in exact order with zero list allocation. */
// local
/** @param {XaiFpMap} fpm @param {bigint} dm @param {string} fnName @param {bigint} idx @returns {string} */
function xavAmirCheckTgRegs(fpm, dm, tgt, fnName, idx) {
  const e = xavAmirCheckSysvN(6n, fpm, dm, tgt, -1n, 11n, -1n, fnName, idx);
  if ((!(al_equal(e, "")))) {
    return e;
  } else {
    const e7 = xavAmirCheckArgReg(10n, fpm, dm, tgt, -1n, 11n, -1n, fnName, idx);
    if ((!(al_equal(e7, "")))) {
      return e7;
    } else {
      const e8 = xavAmirCheckArgReg(0n, fpm, dm, tgt, -1n, 11n, -1n, fnName, idx);
      if ((!(al_equal(e8, "")))) {
        return e8;
      } else {
        return xavAmirCheckArgReg(11n, fpm, dm, tgt, -1n, 11n, -1n, fnName, idx);
      }
    }
  }
}

/** Exact fixed arity for `rt_b_*` helpers (low char buckets 'a'..'i', mirroring `xa-be-x64-rt-fixed-arity-b-lo`). */
// local
/** @param {string} nm @param {bigint} c5 @returns {bigint} */
function xavAmirRtArityBLo(nm, c5) {
  switch (c5) {
    case 97n:
    {
      if (al_equal(nm, "rt_b_assoc")) {
        return 2n;
      } else if (al_equal(nm, "rt_b_append_file")) {
        return 2n;
      } else if (al_equal(nm, "rt_b_at")) {
        return 2n;
      } else if (al_equal(nm, "rt_b_adler32_combine")) {
        return 3n;
      } else if (al_equal(nm, "rt_b_adler32_update")) {
        return 4n;
      } else {
        return -1n;
      }
    }
    case 98n:
    {
      if ((al_equal(nm, "rt_b_bytes_byte") ||
        al_equal(nm, "rt_b_bytes_u32") ||
        al_equal(nm, "rt_b_bytes_u64") ||
        al_equal(nm, "rt_b_bytes_concat") ||
        al_equal(nm, "rt_b_bits_to_f64") ||
        al_equal(nm, "rt_b_bytes_ascii_upcase") ||
        al_equal(nm, "rt_b_bytes_ascii_downcase") ||
        al_equal(nm, "rt_b_bytes_keccak_f1600") ||
        al_equal(nm, "rt_b_bytes_sha512") ||
        al_equal(nm, "rt_b_bytes_sha384") ||
        al_equal(nm, "rt_b_bytes_sha1") ||
        al_equal(nm, "rt_b_bytes_hmac_sha256_init") ||
        al_equal(nm, "rt_b_bytes_sha256_midstate") ||
        al_equal(nm, "rt_b_bytes_keccak_f1600_4x"))) {
        return 1n;
      } else if ((al_equal(nm, "rt_b_bytes_u32_at") ||
        al_equal(nm, "rt_b_bytes_u64_at") ||
        al_equal(nm, "rt_b_bytes_i64_at") ||
        al_equal(nm, "rt_b_bytes_u16_at") ||
        al_equal(nm, "rt_b_bytes_u56_at") ||
        al_equal(nm, "rt_b_bytes_u16be_at") ||
        al_equal(nm, "rt_b_bytes_u32be_at") ||
        al_equal(nm, "rt_b_bytes_f64_at") ||
        al_equal(nm, "rt_b_bytes_f32_at") ||
        al_equal(nm, "rt_b_bytes_f64be_at") ||
        al_equal(nm, "rt_b_bytes_skip_ws") ||
        al_equal(nm, "rt_b_bytes_find_non_ascii") ||
        al_equal(nm, "rt_b_bytes_scan_atom") ||
        al_equal(nm, "rt_b_bytes_find_html_special") ||
        al_equal(nm, "rt_b_bytes_aes128_ecb_block") ||
        al_equal(nm, "rt_b_bytes_aes256_ecb_block") ||
        al_equal(nm, "rt_b_bytes_aes128_ecb_decrypt_block") ||
        al_equal(nm, "rt_b_bytes_aes256_ecb_decrypt_block") ||
        al_equal(nm, "rt_b_bytes_hmac_sha1") ||
        al_equal(nm, "rt_b_bytes_hmac_sha256_mac"))) {
        return 2n;
      } else if ((al_equal(nm, "rt_b_bytes_patch_u32") ||
        al_equal(nm, "rt_b_bytes_write_file") ||
        al_equal(nm, "rt_b_bytes_find_byte") ||
        al_equal(nm, "rt_b_bytes_find_json_special") ||
        al_equal(nm, "rt_b_bytes_skip_json_ws") ||
        al_equal(nm, "rt_b_bytes_from_tvec") ||
        al_equal(nm, "rt_b_bytes_to_i64_vec") ||
        al_equal(nm, "rt_b_bytes_to_f64_vec") ||
        al_equal(nm, "rt_b_bytes_to_i32_vec") ||
        al_equal(nm, "rt_b_bytes_to_f32_vec") ||
        al_equal(nm, "rt_b_bytes_crc32c") ||
        al_equal(nm, "rt_b_bytes_keccak_absorb") ||
        al_equal(nm, "rt_b_bytes_blake2b") ||
        al_equal(nm, "rt_b_bytes_aes128_cbc_mac") ||
        al_equal(nm, "rt_b_bytes_aes128_ctr32be") ||
        al_equal(nm, "rt_b_bytes_modexp_ct"))) {
        return 3n;
      } else if ((al_equal(nm, "rt_b_bytes_find_byte_in") ||
        al_equal(nm, "rt_b_bytes_xxh32") ||
        al_equal(nm, "rt_b_bytes_xxh64") ||
        al_equal(nm, "rt_b_bytes_xxh64_low") ||
        al_equal(nm, "rt_b_bytes_aes128_gcm_seal") ||
        al_equal(nm, "rt_b_bytes_aes128_gcm_open") ||
        al_equal(nm, "rt_b_bytes_aes256_gcm_seal") ||
        al_equal(nm, "rt_b_bytes_aes256_gcm_open") ||
        al_equal(nm, "rt_b_bytes_aes128_gcm_seal_iv") ||
        al_equal(nm, "rt_b_bytes_aes128_gcm_open_iv") ||
        al_equal(nm, "rt_b_bytes_aes256_gcm_seal_iv") ||
        al_equal(nm, "rt_b_bytes_aes256_gcm_open_iv") ||
        al_equal(nm, "rt_b_bytes_chacha20_poly1305_seal") ||
        al_equal(nm, "rt_b_bytes_chacha20_poly1305_open") ||
        al_equal(nm, "rt_b_bytes_aes256_gcm_siv_seal") ||
        al_equal(nm, "rt_b_bytes_aes256_gcm_siv_open") ||
        al_equal(nm, "rt_b_bytes_keccak_sponge") ||
        al_equal(nm, "rt_b_bytes_keccak_xof4x") ||
        al_equal(nm, "rt_b_bytes_sha256_slice"))) {
        return 4n;
      } else if ((al_equal(nm, "rt_b_bytes_blake2b_param") || al_equal(nm, "rt_b_bytes_sha256_from_midstate"))) {
        return 5n;
      } else {
        return -1n;
      }
    }
    case 99n:
    {
      if (al_equal(nm, "rt_b_cons")) {
        return 2n;
      } else if (al_equal(nm, "rt_b_char_code_at")) {
        return 2n;
      } else if (al_equal(nm, "rt_b_cli_args")) {
        return 0n;
      } else if ((al_equal(nm, "rt_b_car") ||
        al_equal(nm, "rt_b_cdr") ||
        al_equal(nm, "rt_b_cadr") ||
        al_equal(nm, "rt_b_cddr") ||
        al_equal(nm, "rt_b_caar") ||
        al_equal(nm, "rt_b_cdar") ||
        al_equal(nm, "rt_b_char_code"))) {
        return 1n;
      } else if ((al_equal(nm, "rt_b_crc32c_str") ||
        al_equal(nm, "rt_b_crc32c_u8_vec") ||
        al_equal(nm, "rt_b_crc32_ieee_str") ||
        al_equal(nm, "rt_b_crc32_ieee_u8_vec"))) {
        return 4n;
      } else {
        return -1n;
      }
    }
    case 101n:
    {
      if ((al_equal(nm, "rt_b_eq") || al_equal(nm, "rt_b_equal") || al_equal(nm, "rt_b_elt"))) {
        return 2n;
      } else if (al_equal(nm, "rt_b_ext_bytes_f32_beam_search")) {
        return 4n;
      } else if (al_equal(nm, "rt_b_ext_bytes_f32_certify_slab")) {
        return 5n;
      } else if (al_equal(nm, "rt_b_ext_bytes_f32_dot_batch")) {
        return 6n;
      } else {
        return -1n;
      }
    }
    case 102n:
    {
      if ((al_equal(nm, "rt_b_functionp") ||
        al_equal(nm, "rt_b_futurep") ||
        al_equal(nm, "rt_b_fixnump") ||
        al_equal(nm, "rt_b_f64p") ||
        al_equal(nm, "rt_b_f64_vecp") ||
        al_equal(nm, "rt_b_f32_vecp") ||
        al_equal(nm, "rt_b_f64") ||
        al_equal(nm, "rt_b_f64_i64") ||
        al_equal(nm, "rt_b_f64_to_int") ||
        al_equal(nm, "rt_b_f64_to_str") ||
        al_equal(nm, "rt_b_f64_sqrt") ||
        al_equal(nm, "rt_b_f64_floor") ||
        al_equal(nm, "rt_b_f64_ceil") ||
        al_equal(nm, "rt_b_f64_trunc") ||
        al_equal(nm, "rt_b_format_sexp") ||
        al_equal(nm, "rt_b_format_program") ||
        al_equal(nm, "rt_b_force") ||
        al_equal(nm, "rt_b_future") ||
        al_equal(nm, "rt_b_f64_vec_from_list") ||
        al_equal(nm, "rt_b_f64_vec_len") ||
        al_equal(nm, "rt_b_f64_vec_sum") ||
        al_equal(nm, "rt_b_f64_vec_sum_u") ||
        al_equal(nm, "rt_b_f32_vec_from_list") ||
        al_equal(nm, "rt_b_f32_vec_len") ||
        al_equal(nm, "rt_b_f32_vec_sum") ||
        al_equal(nm, "rt_b_f64_to_bits") ||
        al_equal(nm, "rt_b_f64_vec_scale_u") ||
        al_equal(nm, "rt_b_f16_bits_to_f32") ||
        al_equal(nm, "rt_b_f32_to_f16_bits"))) {
        return 1n;
      } else if ((al_equal(nm, "rt_b_f64_vec_axpy") ||
        al_equal(nm, "rt_b_f64_vec_set") ||
        al_equal(nm, "rt_b_f32_vec_set") ||
        al_equal(nm, "rt_b_f64_beam_sort") ||
        al_equal(nm, "rt_b_f64_vec_dot_sel") ||
        al_equal(nm, "rt_b_f64_vec_mul_add1") ||
        al_equal(nm, "rt_b_f64_fma") ||
        al_equal(nm, "rt_b_f32_fma"))) {
        return 3n;
      } else if (al_truthy(xavStrStartsWithP(nm, "rt_b_fd_"))) {
        return xavAmirRtArityFd(nm);
      } else if ((al_equal(nm, "rt_b_f64_beam_reset") || al_equal(nm, "rt_b_f64_vec_mask_dot"))) {
        return 4n;
      } else if ((al_equal(nm, "rt_b_f64_vec_filter_sel") ||
        al_equal(nm, "rt_b_f64_vec_scatter_add") ||
        al_equal(nm, "rt_b_f32_vec_dot_at"))) {
        return 5n;
      } else if ((al_equal(nm, "rt_b_f64_beam_merge") ||
        al_equal(nm, "rt_b_f64_vec_mask_filter") ||
        al_equal(nm, "rt_b_f64_vec_scatter_add2") ||
        al_equal(nm, "rt_b_f32_beam_search") ||
        al_equal(nm, "rt_b_f32_beam_step") ||
        al_equal(nm, "rt_b_f32_vec_dot_batch") ||
        al_equal(nm, "rt_b_f32_vec_dot_rows") ||
        al_equal(nm, "rt_b_f32_vec_rng_select"))) {
        return 6n;
      } else if ((al_truthy(xavStrStartsWithP(nm, "rt_b_fx")) ||
        al_truthy(xavStrStartsWithP(nm, "rt_b_f64_")) ||
        al_truthy(xavStrStartsWithP(nm, "rt_b_f32_")))) {
        return 2n;
      } else {
        return -1n;
      }
    }
    case 103n:
    {
      if ((al_equal(nm, "rt_b_gt") || al_equal(nm, "rt_b_ge") || al_equal(nm, "rt_b_get"))) {
        return 2n;
      } else {
        return -1n;
      }
    }
    case 104n:
    {
      if ((al_equal(nm, "rt_b_hmac_sha256") || al_equal(nm, "rt_b_has"))) {
        return 2n;
      } else {
        return -1n;
      }
    }
    case 105n:
    {
      if ((al_equal(nm, "rt_b_int") ||
        al_equal(nm, "rt_b_i64_vecp") ||
        al_equal(nm, "rt_b_i32_vecp") ||
        al_equal(nm, "rt_b_i64_bit_raw") ||
        al_equal(nm, "rt_b_i64_popcnt") ||
        al_equal(nm, "rt_b_i64_ctz") ||
        al_equal(nm, "rt_b_i64_clz") ||
        al_equal(nm, "rt_b_i64_vec_from_list") ||
        al_equal(nm, "rt_b_i64_vec_len") ||
        al_equal(nm, "rt_b_i64_vec_sum") ||
        al_equal(nm, "rt_b_i32_vec_from_list") ||
        al_equal(nm, "rt_b_i32_vec_len") ||
        al_equal(nm, "rt_b_i32_vec_sum"))) {
        return 1n;
      } else if ((al_equal(nm, "rt_b_i64_vec_set") || al_equal(nm, "rt_b_i32_vec_set"))) {
        return 3n;
      } else if ((al_equal(nm, "rt_b_i32_vec_filter_sel") ||
        al_equal(nm, "rt_b_i32_vec_hist") ||
        al_equal(nm, "rt_b_i64_vec_radix_part8") ||
        al_equal(nm, "rt_b_i64_vec_hash_sum") ||
        al_equal(nm, "rt_b_i64_vec_ntt") ||
        al_equal(nm, "rt_b_i64_vec_pqmul") ||
        al_equal(nm, "rt_b_i64_vec_ecc"))) {
        return 4n;
      } else if ((al_equal(nm, "rt_b_i32_vec_mask_range") || al_equal(nm, "rt_b_i32_vec_filter_range"))) {
        return 5n;
      } else if ((al_equal(nm, "rt_b_i32_vec_pack_cond") || al_equal(nm, "rt_b_i32_vec_argon2_fill_block"))) {
        return 6n;
      } else if ((al_truthy(xavStrStartsWithP(nm, "rt_b_i64_vec_")) ||
        al_truthy(xavStrStartsWithP(nm, "rt_b_i32_vec_")))) {
        return 2n;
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

/**
 * Exact SysV GPR arity (or -1) of the `rt_b_fd_*` file-descriptor and mmap helpers (`src/xa_air_rt_w1_fd.aln`,
 * `src/xa_air_rt_w1_uring.aln`), so a call reads exactly its argument registers rather than all six.
 */
// local
/** @param {string} nm @returns {bigint} */
function xavAmirRtArityFd(nm) {
  if ((al_equal(nm, "rt_b_fd_close") ||
    al_equal(nm, "rt_b_fd_size") ||
    al_equal(nm, "rt_b_fd_fdatasync") ||
    al_equal(nm, "rt_b_fd_fsync_dir") ||
    al_equal(nm, "rt_b_fd_munmap") ||
    al_equal(nm, "rt_b_fd_mmap_len"))) {
    return 1n;
  } else if ((al_equal(nm, "rt_b_fd_write_append") ||
    al_equal(nm, "rt_b_fd_ftruncate") ||
    al_equal(nm, "rt_b_fd_flock") ||
    al_equal(nm, "rt_b_fd_mmap_read_i64"))) {
    return 2n;
  } else if ((al_equal(nm, "rt_b_fd_open") ||
    al_equal(nm, "rt_b_fd_pread") ||
    al_equal(nm, "rt_b_fd_pwrite") ||
    al_equal(nm, "rt_b_fd_pread_u8") ||
    al_equal(nm, "rt_b_fd_fallocate") ||
    al_equal(nm, "rt_b_fd_fallocate_keep_size") ||
    al_equal(nm, "rt_b_fd_mmap_ro") ||
    al_equal(nm, "rt_b_fd_mmap_read_u8") ||
    al_equal(nm, "rt_b_fd_mmap_read_i64_vec") ||
    al_equal(nm, "rt_b_fd_mmap_read_f64_vec") ||
    al_equal(nm, "rt_b_fd_mmap_read_i32_vec") ||
    al_equal(nm, "rt_b_fd_mmap_read_f32_vec"))) {
    return 3n;
  } else if (al_equal(nm, "rt_b_fd_pwrite_u8")) {
    return 5n;
  } else {
    return -1n;
  }
}

/** Exact fixed arity for `rt_b_*` helpers (high char buckets 'l'..'x', mirroring `xa-be-x64-rt-fixed-arity-b-hi`). */
// local
/** @param {string} nm @param {bigint} c5 @returns {bigint} */
function xavAmirRtArityBHi(nm, c5) {
  switch (c5) {
    case 108n:
    {
      if ((al_equal(nm, "rt_b_len") || al_equal(nm, "rt_b_length") || al_equal(nm, "rt_b_list_to_vec"))) {
        return 1n;
      } else if ((al_equal(nm, "rt_b_lt") || al_equal(nm, "rt_b_le"))) {
        return 2n;
      } else {
        return -1n;
      }
    }
    case 109n:
    {
      if (al_equal(nm, "rt_b_make_map")) {
        return 0n;
      } else if (al_equal(nm, "rt_b_monotonic_ns")) {
        return 0n;
      } else if ((al_equal(nm, "rt_b_map_put") ||
        al_equal(nm, "rt_b_map_fold") ||
        al_equal(nm, "rt_b_map_get_id_sub") ||
        al_equal(nm, "rt_b_map_get_str_sub"))) {
        return 3n;
      } else if ((al_equal(nm, "rt_b_mapp") ||
        al_equal(nm, "rt_b_map_len") ||
        al_equal(nm, "rt_b_map_keys") ||
        al_equal(nm, "rt_b_map_from_pairs") ||
        al_equal(nm, "rt_b_mmap_file") ||
        al_equal(nm, "rt_b_monitor"))) {
        return 1n;
      } else if ((al_equal(nm, "rt_b_map_get") ||
        al_equal(nm, "rt_b_map_has") ||
        al_equal(nm, "rt_b_map_del") ||
        al_equal(nm, "rt_b_map_get_raw") ||
        al_equal(nm, "rt_b_map_has_raw") ||
        al_equal(nm, "rt_b_map_get_sym_raw") ||
        al_equal(nm, "rt_b_map_has_sym_raw") ||
        al_equal(nm, "rt_b_map_merge") ||
        al_equal(nm, "rt_b_member") ||
        al_equal(nm, "rt_b_make_pid"))) {
        return 2n;
      } else {
        return -1n;
      }
    }
    case 110n:
    {
      if (al_equal(nm, "rt_b_nth")) {
        return 2n;
      } else if ((al_equal(nm, "rt_b_null") ||
        al_equal(nm, "rt_b_not") ||
        al_equal(nm, "rt_b_numberp") ||
        al_equal(nm, "rt_b_number_to_string"))) {
        return 1n;
      } else if ((al_equal(nm, "rt_b_num_eq") || al_equal(nm, "rt_b_node_listen"))) {
        return 2n;
      } else if (al_equal(nm, "rt_b_node_connect")) {
        return 3n;
      } else {
        return -1n;
      }
    }
    case 112n:
    {
      if (al_equal(nm, "rt_b_pvec_new")) {
        return 0n;
      } else if (al_equal(nm, "rt_b_put")) {
        return 3n;
      } else if (al_equal(nm, "rt_b_pfold")) {
        return 4n;
      } else if ((al_equal(nm, "rt_b_pairp") ||
        al_equal(nm, "rt_b_pidp") ||
        al_equal(nm, "rt_b_parse_lisp") ||
        al_equal(nm, "rt_b_par_run") ||
        al_equal(nm, "rt_b_print_str") ||
        al_equal(nm, "rt_b_print_err_str") ||
        al_equal(nm, "rt_b_proc_spawn") ||
        al_equal(nm, "rt_b_proc_read_line") ||
        al_equal(nm, "rt_b_proc_wait") ||
        al_equal(nm, "rt_b_pvecp") ||
        al_equal(nm, "rt_b_pvec_len"))) {
        return 1n;
      } else if ((al_equal(nm, "rt_b_pmap") ||
        al_equal(nm, "rt_b_pmap_vec") ||
        al_equal(nm, "rt_b_proc_write") ||
        al_equal(nm, "rt_b_pvec_ref") ||
        al_equal(nm, "rt_b_pvec_push"))) {
        return 2n;
      } else {
        return -1n;
      }
    }
    case 114n:
    {
      if ((al_equal(nm, "rt_b_read_line") ||
        al_equal(nm, "rt_b_recv") ||
        al_equal(nm, "rt_b_recv_stash_take"))) {
        return 0n;
      } else if ((al_equal(nm, "rt_b_reverse") ||
        al_equal(nm, "rt_b_read_file") ||
        al_equal(nm, "rt_b_recv_timeout") ||
        al_equal(nm, "rt_b_recv_deadline") ||
        al_equal(nm, "rt_b_recv_mbox_raw") ||
        al_equal(nm, "rt_b_recv_stash_put"))) {
        return 1n;
      } else {
        return -1n;
      }
    }
    case 115n:
    {
      if ((al_equal(nm, "rt_b_sys_argv") ||
        al_equal(nm, "rt_b_sys_time_ns") ||
        al_equal(nm, "rt_b_sys_wall_seconds") ||
        al_equal(nm, "rt_b_sys_getcwd") ||
        al_equal(nm, "rt_b_self"))) {
        return 0n;
      } else if ((al_equal(nm, "rt_b_secret_slot_aead_seal_into") ||
        al_equal(nm, "rt_b_secret_slot_aead_open_into") ||
        al_equal(nm, "rt_b_secret_slot_quic_1rtt_seal_into") ||
        al_equal(nm, "rt_b_secret_slot_quic_1rtt_open_into"))) {
        return 6n;
      } else if ((al_equal(nm, "rt_b_secret_slot_aead_seal") ||
        al_equal(nm, "rt_b_secret_slot_aead_open") ||
        al_equal(nm, "rt_b_secret_slot_tls13_seal"))) {
        return 5n;
      } else if ((al_equal(nm, "rt_b_sys_fd_write_bytes") ||
        al_equal(nm, "rt_b_secret_slot_hkdf_expand") ||
        al_equal(nm, "rt_b_secret_slot_tls13_open"))) {
        return 4n;
      } else if (al_equal(nm, "rt_b_strbuf_push_slice")) {
        return 4n;
      } else if ((al_equal(nm, "rt_b_substring") ||
        al_equal(nm, "rt_b_string_eq_at") ||
        al_equal(nm, "rt_b_string_find") ||
        al_equal(nm, "rt_b_slice") ||
        al_equal(nm, "rt_b_shm_ring_call") ||
        al_equal(nm, "rt_b_sys_fd_read_ptr") ||
        al_equal(nm, "rt_b_sys_fd_read_exact_ptr") ||
        al_equal(nm, "rt_b_sys_fd_write_ptr") ||
        al_equal(nm, "rt_b_strbuf_push_backref") ||
        al_equal(nm, "rt_b_secret_slot_hmac_into") ||
        al_equal(nm, "rt_b_secret_slot_hkdf_iv12") ||
        al_equal(nm, "rt_b_secret_slot_slice"))) {
        return 3n;
      } else if ((al_equal(nm, "rt_b_string_ref") ||
        al_equal(nm, "rt_b_string_join") ||
        al_equal(nm, "rt_b_spawn") ||
        al_equal(nm, "rt_b_send") ||
        al_equal(nm, "rt_b_sys_rename") ||
        al_equal(nm, "rt_b_sys_exec") ||
        al_equal(nm, "rt_b_sys_fd_read_bytes") ||
        al_equal(nm, "rt_b_slice_ref") ||
        al_equal(nm, "rt_b_slice_eq") ||
        al_equal(nm, "rt_b_secret_slot_aes128_ecb") ||
        al_equal(nm, "rt_b_secret_slot_ct_eq") ||
        al_equal(nm, "rt_b_secret_slot_concat") ||
        al_equal(nm, "rt_b_secret_slot_from_ffi") ||
        al_truthy(xavStrStartsWithP(nm, "rt_b_strbuf_push_")))) {
        return 2n;
      } else if ((al_equal(nm, "rt_b_symbolp") ||
        al_equal(nm, "rt_b_stringp") ||
        al_equal(nm, "rt_b_slicep") ||
        al_equal(nm, "rt_b_strbufp") ||
        al_equal(nm, "rt_b_string_length") ||
        al_equal(nm, "rt_b_slice_len") ||
        al_equal(nm, "rt_b_str") ||
        al_equal(nm, "rt_b_sym") ||
        al_equal(nm, "rt_b_string_downcase") ||
        al_equal(nm, "rt_b_string_to_symbol") ||
        al_equal(nm, "rt_b_symbol_to_string") ||
        al_equal(nm, "rt_b_string_to_number") ||
        al_equal(nm, "rt_b_sha256") ||
        al_equal(nm, "rt_b_sys_stat") ||
        al_equal(nm, "rt_b_sys_lstat") ||
        al_equal(nm, "rt_b_sys_readlink") ||
        al_equal(nm, "rt_b_sys_mkdir") ||
        al_equal(nm, "rt_b_sys_unlink") ||
        al_equal(nm, "rt_b_sys_readdir") ||
        al_equal(nm, "rt_b_slice_to_string") ||
        al_equal(nm, "rt_b_slice_to_symbol") ||
        al_equal(nm, "rt_b_shm_ring_attach") ||
        al_equal(nm, "rt_b_shm_ring_close") ||
        al_equal(nm, "rt_b_strbuf_new") ||
        al_equal(nm, "rt_b_sys_random_bytes") ||
        al_equal(nm, "rt_b_secret_slot_from_bytes") ||
        al_equal(nm, "rt_b_secret_slot_random") ||
        al_equal(nm, "rt_b_secret_slot_len") ||
        al_equal(nm, "rt_b_secret_slot_live_p") ||
        al_equal(nm, "rt_b_secret_slot_wipe") ||
        al_equal(nm, "rt_b_strbuf_len") ||
        al_equal(nm, "rt_b_strbuf_to_str") ||
        al_equal(nm, "rt_b_strbuf_clear"))) {
        return 1n;
      } else {
        return -1n;
      }
    }
    case 117n:
    {
      if (al_equal(nm, "rt_b_uring_probe")) {
        return 0n;
      } else if ((al_equal(nm, "rt_b_u64") ||
        al_equal(nm, "rt_b_u64_to_i64") ||
        al_equal(nm, "rt_b_u64_not") ||
        al_equal(nm, "rt_b_u64_bswap"))) {
        return 1n;
      } else if ((al_equal(nm, "rt_b_u64_add") ||
        al_equal(nm, "rt_b_u64_sub") ||
        al_equal(nm, "rt_b_u64_mul") ||
        al_equal(nm, "rt_b_u64_mulhi") ||
        al_equal(nm, "rt_b_u64_div") ||
        al_equal(nm, "rt_b_u64_rem") ||
        al_equal(nm, "rt_b_u64_add_carry") ||
        al_equal(nm, "rt_b_u64_sub_borrow") ||
        al_equal(nm, "rt_b_u64_and") ||
        al_equal(nm, "rt_b_u64_or") ||
        al_equal(nm, "rt_b_u64_xor") ||
        al_equal(nm, "rt_b_u64_shl") ||
        al_equal(nm, "rt_b_u64_shr") ||
        al_equal(nm, "rt_b_u64_sar") ||
        al_equal(nm, "rt_b_u64_rotl") ||
        al_equal(nm, "rt_b_u64_rotr") ||
        al_equal(nm, "rt_b_u64_eq") ||
        al_equal(nm, "rt_b_u64_lt") ||
        al_equal(nm, "rt_b_u64_le") ||
        al_equal(nm, "rt_b_u64_gt") ||
        al_equal(nm, "rt_b_u64_ge"))) {
        return 2n;
      } else if ((al_equal(nm, "rt_b_uring_open") || al_equal(nm, "rt_b_uring_close"))) {
        return 1n;
      } else if ((al_equal(nm, "rt_b_uring_batch_pwrite_sync") ||
        al_equal(nm, "rt_b_uring_ring_pread_u8") ||
        al_equal(nm, "rt_b_u8_vec_fill"))) {
        return 4n;
      } else if ((al_equal(nm, "rt_b_uring_ring_pwrite_sync") ||
        al_equal(nm, "rt_b_u8_vec_copy_str_2d") ||
        al_equal(nm, "rt_b_u8_vec_copy") ||
        al_equal(nm, "rt_b_u8_vec_eq_range"))) {
        return 5n;
      } else if ((al_equal(nm, "rt_b_unix_read_line_bounded") ||
        al_equal(nm, "rt_b_unix_write_bounded") ||
        al_equal(nm, "rt_b_u8_vec_set") ||
        al_equal(nm, "rt_b_u8_vec_set_u16") ||
        al_equal(nm, "rt_b_u8_vec_set_u32") ||
        al_equal(nm, "rt_b_u8_vec_set_u56") ||
        al_equal(nm, "rt_b_u8_vec_find") ||
        al_equal(nm, "rt_b_u8_vec_copy_str") ||
        al_equal(nm, "rt_b_uring_batch_pread_u8"))) {
        return 3n;
      } else if ((al_equal(nm, "rt_b_unix_write") ||
        al_equal(nm, "rt_b_u8_vec_make") ||
        al_equal(nm, "rt_b_u8_vec_ref") ||
        al_equal(nm, "rt_b_u8_vec_u16_at") ||
        al_equal(nm, "rt_b_u8_vec_u32_at") ||
        al_equal(nm, "rt_b_u8_vec_u56_at"))) {
        return 2n;
      } else if ((al_equal(nm, "rt_b_unix_listen") ||
        al_equal(nm, "rt_b_unix_accept") ||
        al_equal(nm, "rt_b_unix_connect") ||
        al_equal(nm, "rt_b_unix_read_line") ||
        al_equal(nm, "rt_b_unix_close") ||
        al_equal(nm, "rt_b_u8_vecp") ||
        al_equal(nm, "rt_b_u8_vec_from_list") ||
        al_equal(nm, "rt_b_u8_vec_len") ||
        al_equal(nm, "rt_b_u8_vec_sum"))) {
        return 1n;
      } else if ((al_equal(nm, "rt_b_u8_vec_adc_rows") ||
        al_equal(nm, "rt_b_u8_vec_hamming_rows") ||
        al_equal(nm, "rt_b_u8_vec_blit_2d"))) {
        return 6n;
      } else {
        return -1n;
      }
    }
    case 118n:
    {
      if ((al_equal(nm, "rt_b_vec_ref") ||
        al_equal(nm, "rt_b_vec_make") ||
        al_equal(nm, "rt_b_vecx_append") ||
        al_equal(nm, "rt_b_vecx_push") ||
        al_equal(nm, "rt_b_vecx_take") ||
        al_equal(nm, "rt_b_vecx_drop"))) {
        return 2n;
      } else if ((al_equal(nm, "rt_b_vec_set") || al_equal(nm, "rt_b_vecx_sub"))) {
        return 3n;
      } else if ((al_equal(nm, "rt_b_vecp") || al_equal(nm, "rt_b_vec_len") || al_equal(nm, "rt_b_vecx_tail"))) {
        return 1n;
      } else {
        return -1n;
      }
    }
    case 119n:
    {
      if (al_equal(nm, "rt_b_write_stdout")) {
        return 1n;
      } else if ((al_equal(nm, "rt_b_write_file") || al_equal(nm, "rt_b_write_elf_raw"))) {
        return 2n;
      } else {
        return -1n;
      }
    }
    case 120n:
    {
      if (al_equal(nm, "rt_b_xa_try")) {
        return 1n;
      } else if (al_equal(nm, "rt_b_xa_jit_call")) {
        return 3n;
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

/**
 * Exact SysV GPR arity (`0..6`, or `-1` if unknown) for Tier A `rt_ffi_*` helpers (matches `src/xa_air_rt_pal_ffi.aln`
 * and `src/xa_comp_mac.aln`; `rt_ffi_box_f64` takes its `f64` argument in `xmm0`, so its GPR arity is 0).
 */
// local
/** @param {string} nm @returns {bigint} */
function xavAmirRtArityFfi(nm) {
  if ((al_len(nm) < 9n)) {
    return -1n;
  } else {
    switch (al_at(nm, 7n)) {
      case 97n:
      {
        if (al_equal(nm, "rt_ffi_alloc_buf")) {
          return 1n;
        } else {
          return -1n;
        }
      }
      case 98n:
      {
        if (al_equal(nm, "rt_ffi_box_f64")) {
          return 0n;
        } else if ((al_equal(nm, "rt_ffi_bool_to_val") || al_equal(nm, "rt_ffi_bmi2_probe"))) {
          return 1n;
        } else {
          return -1n;
        }
      }
      case 99n:
      {
        if ((al_equal(nm, "rt_ffi_cleanup_pop_one") || al_equal(nm, "rt_ffi_clear_last_err"))) {
          return 0n;
        } else if ((al_equal(nm, "rt_ffi_cleanup_unwind") || al_equal(nm, "rt_ffi_cstr_to_val"))) {
          return 1n;
        } else if (al_equal(nm, "rt_ffi_copy_at")) {
          return 5n;
        } else {
          return -1n;
        }
      }
      case 101n:
      {
        if (al_equal(nm, "rt_ffi_ext_bytes_wrap")) {
          return 1n;
        } else {
          return -1n;
        }
      }
      case 102n:
      {
        if (al_equal(nm, "rt_ffi_free_buf")) {
          return 2n;
        } else if ((al_equal(nm, "rt_ffi_f64_dot_norm_ptr") ||
          al_equal(nm, "rt_ffi_f64_dot_ptr") ||
          al_equal(nm, "rt_ffi_f64_dot_ptr_u") ||
          al_equal(nm, "rt_ffi_find_json_special"))) {
          return 3n;
        } else {
          return -1n;
        }
      }
      case 104n:
      {
        if ((al_equal(nm, "rt_ffi_handle_new") ||
          al_equal(nm, "rt_ffi_handle_get") ||
          al_equal(nm, "rt_ffi_handle_take") ||
          al_equal(nm, "rt_ffi_handle_poison") ||
          al_equal(nm, "rt_ffi_handle_free") ||
          al_equal(nm, "rt_ffi_handle_valid_p"))) {
          return 1n;
        } else if ((al_equal(nm, "rt_ffi_handle_set") || al_equal(nm, "rt_ffi_handle_put"))) {
          return 2n;
        } else {
          return -1n;
        }
      }
      case 105n:
      {
        if (al_equal(nm, "rt_ffi_i64_to_val")) {
          return 1n;
        } else {
          return -1n;
        }
      }
      case 108n:
      {
        if ((al_equal(nm, "rt_ffi_leb128_dec_bmi2") || al_equal(nm, "rt_ffi_leb128_enc_bmi2"))) {
          return 5n;
        } else {
          return -1n;
        }
      }
      case 109n:
      {
        if ((al_equal(nm, "rt_ffi_memcpy") || al_equal(nm, "rt_ffi_memset"))) {
          return 3n;
        } else if (al_equal(nm, "rt_ffi_memeq")) {
          return 5n;
        } else {
          return -1n;
        }
      }
      case 110n:
      {
        if (al_equal(nm, "rt_ffi_null_ptr")) {
          return 0n;
        } else {
          return -1n;
        }
      }
      case 112n:
      {
        if (al_equal(nm, "rt_ffi_ptr_null_p")) {
          return 1n;
        } else if (al_equal(nm, "rt_ffi_ptr_add")) {
          return 2n;
        } else if ((al_equal(nm, "rt_ffi_parse_f64_to") || al_equal(nm, "rt_ffi_parse_i64_to"))) {
          return 5n;
        } else {
          return -1n;
        }
      }
      case 114n:
      {
        if ((al_equal(nm, "rt_ffi_read_bytes") ||
          al_equal(nm, "rt_ffi_read_cstr") ||
          al_equal(nm, "rt_ffi_read_f32") ||
          al_equal(nm, "rt_ffi_read_f64") ||
          al_equal(nm, "rt_ffi_read_f64_vec") ||
          al_equal(nm, "rt_ffi_read_i32") ||
          al_equal(nm, "rt_ffi_read_i64") ||
          al_equal(nm, "rt_ffi_read_i64_fx") ||
          al_equal(nm, "rt_ffi_read_i64_vec") ||
          al_equal(nm, "rt_ffi_read_str") ||
          al_equal(nm, "rt_ffi_read_u32") ||
          al_equal(nm, "rt_ffi_read_u32_be") ||
          al_equal(nm, "rt_ffi_read_u64_be") ||
          al_equal(nm, "rt_ffi_read_u8"))) {
          return 2n;
        } else if (al_equal(nm, "rt_ffi_read_f64_vec_into")) {
          return 3n;
        } else if ((al_equal(nm, "rt_ffi_read_leb128_to") ||
          al_equal(nm, "rt_ffi_read_zigzag_array") ||
          al_equal(nm, "rt_ffi_read_zigzag_to"))) {
          return 5n;
        } else {
          return -1n;
        }
      }
      case 115n:
      {
        if (al_equal(nm, "rt_ffi_state_get")) {
          return 0n;
        } else if ((al_equal(nm, "rt_ffi_secret_alloc") ||
          al_equal(nm, "rt_ffi_set_last_err_val") ||
          al_equal(nm, "rt_ffi_state_set"))) {
          return 1n;
        } else if (al_equal(nm, "rt_ffi_set_last_err")) {
          return 2n;
        } else if ((al_equal(nm, "rt_ffi_skip_json_ws") || al_equal(nm, "rt_ffi_span_eq"))) {
          return 3n;
        } else if (al_equal(nm, "rt_ffi_scan_copy_json_str")) {
          return 6n;
        } else {
          return -1n;
        }
      }
      case 117n:
      {
        if (al_equal(nm, "rt_ffi_u64_to_val")) {
          return 1n;
        } else {
          return -1n;
        }
      }
      case 118n:
      {
        if ((al_equal(nm, "rt_ffi_val_to_bool") ||
          al_equal(nm, "rt_ffi_val_to_cstr_buf") ||
          al_equal(nm, "rt_ffi_val_to_f32") ||
          al_equal(nm, "rt_ffi_val_to_f64") ||
          al_equal(nm, "rt_ffi_val_to_i32") ||
          al_equal(nm, "rt_ffi_val_to_i64") ||
          al_equal(nm, "rt_ffi_val_to_u32") ||
          al_equal(nm, "rt_ffi_val_to_u64"))) {
          return 1n;
        } else {
          return -1n;
        }
      }
      case 119n:
      {
        if ((al_equal(nm, "rt_ffi_write_bytes") ||
          al_equal(nm, "rt_ffi_write_f32") ||
          al_equal(nm, "rt_ffi_write_f64") ||
          al_equal(nm, "rt_ffi_write_f64_vec") ||
          al_equal(nm, "rt_ffi_write_i32") ||
          al_equal(nm, "rt_ffi_write_i64") ||
          al_equal(nm, "rt_ffi_write_i64_vec") ||
          al_equal(nm, "rt_ffi_write_u32_be") ||
          al_equal(nm, "rt_ffi_write_u64_be") ||
          al_equal(nm, "rt_ffi_write_u8"))) {
          return 3n;
        } else if ((al_equal(nm, "rt_ffi_write_i64_dec") ||
          al_equal(nm, "rt_ffi_write_leb128") ||
          al_equal(nm, "rt_ffi_write_zigzag"))) {
          return 4n;
        } else if ((al_equal(nm, "rt_ffi_write_zigzag_array") || al_equal(nm, "rt_ffi_write_zigzag_from"))) {
          return 5n;
        } else {
          return -1n;
        }
      }
      case 122n:
      {
        if (al_equal(nm, "rt_ffi_zeroize")) {
          return 2n;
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

/**
 * Public ACR entrypoints emitted by the ACR pass and their exact SysV GPR arities (`0..6`).
 * Return -1 for everything else, including raw reactor, dirty worker, and UDP buffer helpers.
 */
// local
/** @param {string} nm @returns {bigint} */
function xavAmirRtArityAcr(nm) {
  if ((al_len(nm) < 9n)) {
    return -1n;
  } else if (al_truthy(stringEqAt(nm, 7n, "io_"))) {
    if ((al_equal(nm, "rt_acr_io_read_line") || al_equal(nm, "rt_acr_io_sys_getcwd"))) {
      return 0n;
    } else if ((al_equal(nm, "rt_acr_io_proc_read_line") ||
      al_equal(nm, "rt_acr_io_proc_spawn") ||
      al_equal(nm, "rt_acr_io_proc_wait") ||
      al_equal(nm, "rt_acr_io_read_file") ||
      al_equal(nm, "rt_acr_io_sys_lstat") ||
      al_equal(nm, "rt_acr_io_sys_mkdir") ||
      al_equal(nm, "rt_acr_io_sys_readdir") ||
      al_equal(nm, "rt_acr_io_sys_readlink") ||
      al_equal(nm, "rt_acr_io_sys_stat") ||
      al_equal(nm, "rt_acr_io_sys_unlink") ||
      al_equal(nm, "rt_acr_io_fd_fdatasync") ||
      al_equal(nm, "rt_acr_io_fd_fsync_dir"))) {
      return 1n;
    } else if ((al_equal(nm, "rt_acr_io_append_file") ||
      al_equal(nm, "rt_acr_io_proc_write") ||
      al_equal(nm, "rt_acr_io_sys_exec") ||
      al_equal(nm, "rt_acr_io_sys_rename") ||
      al_equal(nm, "rt_acr_io_write_file") ||
      al_equal(nm, "rt_acr_io_fd_flock"))) {
      return 2n;
    } else if ((al_equal(nm, "rt_acr_io_bytes_write_file") || al_equal(nm, "rt_acr_io_shm_ring_call"))) {
      return 3n;
    } else {
      return -1n;
    }
  } else if (al_truthy(stringEqAt(nm, 7n, "tcp"))) {
    if ((al_equal(nm, "rt_acr_tcp_close") ||
      al_equal(nm, "rt_acr_tcp_listen") ||
      al_equal(nm, "rt_acr_tcp_listen_reuseport") ||
      al_equal(nm, "rt_acr_tcp6_listen") ||
      al_equal(nm, "rt_acr_tcp6_listen_reuseport"))) {
      return 1n;
    } else if (al_equal(nm, "rt_acr_tcp_accept")) {
      return 2n;
    } else if ((al_equal(nm, "rt_acr_tcp_connect") ||
      al_equal(nm, "rt_acr_tcp6_connect") ||
      al_equal(nm, "rt_acr_tcp_read") ||
      al_equal(nm, "rt_acr_tcp_sendfile") ||
      al_equal(nm, "rt_acr_tcp_write"))) {
      return 3n;
    } else if (al_equal(nm, "rt_acr_tcp_owner_cas")) {
      return 4n;
    } else {
      return -1n;
    }
  } else if (al_truthy(stringEqAt(nm, 7n, "udp_"))) {
    if (al_equal(nm, "rt_acr_udp_close")) {
      return 1n;
    } else if ((al_equal(nm, "rt_acr_udp_bind") || al_equal(nm, "rt_acr_udp_set_gro"))) {
      return 2n;
    } else if ((al_equal(nm, "rt_acr_udp_recv_from") || al_equal(nm, "rt_acr_udp_recv_gro"))) {
      return 3n;
    } else if (al_equal(nm, "rt_acr_udp_recv_batch")) {
      return 4n;
    } else if ((al_equal(nm, "rt_acr_udp_send_batch") || al_equal(nm, "rt_acr_udp_send_to"))) {
      return 5n;
    } else if (al_equal(nm, "rt_acr_udp_send_gso")) {
      return 6n;
    } else {
      return -1n;
    }
  } else if (al_truthy(stringEqAt(nm, 7n, "unix_"))) {
    if ((al_equal(nm, "rt_acr_unix_accept") ||
      al_equal(nm, "rt_acr_unix_close") ||
      al_equal(nm, "rt_acr_unix_connect") ||
      al_equal(nm, "rt_acr_unix_listen") ||
      al_equal(nm, "rt_acr_unix_read_line"))) {
      return 1n;
    } else if (al_equal(nm, "rt_acr_unix_write")) {
      return 2n;
    } else if ((al_equal(nm, "rt_acr_unix_read_line_bounded") || al_equal(nm, "rt_acr_unix_write_bounded"))) {
      return 3n;
    } else {
      return -1n;
    }
  } else if ((al_equal(nm, "rt_acr_make_ref") ||
    al_equal(nm, "rt_acr_poll") ||
    al_equal(nm, "rt_acr_recv") ||
    al_equal(nm, "rt_acr_self") ||
    al_equal(nm, "rt_acr_sys_time_ns") ||
    al_equal(nm, "rt_acr_sys_wall_seconds"))) {
    return 0n;
  } else if ((al_equal(nm, "rt_acr_demonitor") ||
    al_equal(nm, "rt_acr_force") ||
    al_equal(nm, "rt_acr_future") ||
    al_equal(nm, "rt_acr_recv_deadline") ||
    al_equal(nm, "rt_acr_link") ||
    al_equal(nm, "rt_acr_monitor") ||
    al_equal(nm, "rt_acr_monotonic_ns") ||
    al_equal(nm, "rt_acr_par_run") ||
    al_equal(nm, "rt_acr_pid_alive") ||
    al_equal(nm, "rt_acr_recv_f64_vec") ||
    al_equal(nm, "rt_acr_recv_i64_vec") ||
    al_equal(nm, "rt_acr_recv_mbox_raw") ||
    al_equal(nm, "rt_acr_recv_timeout") ||
    al_equal(nm, "rt_acr_trap_exit") ||
    al_equal(nm, "rt_acr_unlink"))) {
    return 1n;
  } else if ((al_equal(nm, "rt_acr_exit_signal") ||
    al_equal(nm, "rt_acr_node_listen") ||
    al_equal(nm, "rt_acr_pmap") ||
    al_equal(nm, "rt_acr_pmap_vec") ||
    al_equal(nm, "rt_acr_send") ||
    al_equal(nm, "rt_acr_send_move") ||
    al_equal(nm, "rt_acr_spawn"))) {
    return 2n;
  } else if (al_equal(nm, "rt_acr_node_connect")) {
    return 3n;
  } else if (al_equal(nm, "rt_acr_pfold")) {
    return 4n;
  } else {
    return -1n;
  }
}

/**
 * Return the fixed SysV argument count (`0..6`) for an `rt_*` target (using exact arity tables to avoid
 * false positives on dead scratch registers left by `h.catch.enter` or prior operations).
 */
// local
/** @param {string} tgt @returns {bigint} */
function xavAmirRtArity(tgt) {
  if (al_truthy(xavTrapLabelP(tgt))) {
    return 0n;
  } else if (((al_len(tgt) >= 6n) && al_truthy(stringEqAt(tgt, 0n, "rt_b_")))) {
    const c5 = al_at(tgt, 5n);
    const ar = ((c5 < 108n) ? xavAmirRtArityBLo(tgt, c5) : xavAmirRtArityBHi(tgt, c5));
    if ((ar >= 0n)) {
      return ar;
    } else {
      return 6n;
    }
  } else if (((al_len(tgt) >= 9n) && al_truthy(stringEqAt(tgt, 0n, "rt_ffi_")))) {
    const ar = xavAmirRtArityFfi(tgt);
    if ((ar >= 0n)) {
      return ar;
    } else {
      return 6n;
    }
  } else if (((al_len(tgt) >= 9n) && al_truthy(stringEqAt(tgt, 0n, "rt_acr_")))) {
    const ar = xavAmirRtArityAcr(tgt);
    if ((ar >= 0n)) {
      return ar;
    } else {
      return 6n;
    }
  } else if (((al_len(tgt) >= 14n) && al_truthy(stringEqAt(tgt, 0n, "rt_ext_bytes_")))) {
    const ar = xavAmirRtArityExtBytes(tgt);
    if ((ar >= 0n)) {
      return ar;
    } else {
      return 6n;
    }
  } else if (((al_len(tgt) >= 14n) && al_truthy(stringEqAt(tgt, 0n, "rt_mut_bytes_")))) {
    const ar = xavAmirRtArityMutBytes(tgt);
    if ((ar >= 0n)) {
      return ar;
    } else {
      return 6n;
    }
  } else if (((al_len(tgt) >= 9n) && al_truthy(stringEqAt(tgt, 0n, "rt_fbip_")))) {
    if (((al_len(tgt) >= 13n) && al_truthy(stringEqAt(tgt, 8n, "ffi_")))) {
      const ar = xavAmirRtArityFfi(("rt_" + al_sub(tgt, 8n, al_len(tgt))));
      if ((ar >= 0n)) {
        return ar;
      } else {
        return 6n;
      }
    } else {
      const bn = ("rt_b_" + al_sub(tgt, 8n, al_len(tgt)));
      const c5 = al_at(bn, 5n);
      const ar = ((c5 < 108n) ? xavAmirRtArityBLo(bn, c5) : xavAmirRtArityBHi(bn, c5));
      if ((ar >= 0n)) {
        return ar;
      } else {
        return 6n;
      }
    }
  } else if ((al_equal(tgt, "rt_arena_enter") ||
    al_equal(tgt, "rt_arena_exit_mv") ||
    al_equal(tgt, "rt_f64_box") ||
    al_equal(tgt, "rt_f64_box_slow") ||
    al_equal(tgt, "rt_f64_to_str_raw") ||
    al_equal(tgt, "rt_sandbox_tick") ||
    al_equal(tgt, "rt_freeze_const_globals") ||
    al_equal(tgt, "rt_gc_entry") ||
    al_equal(tgt, "rt_x64_wr_slow") ||
    al_equal(tgt, "rt_prim_oob") ||
    al_equal(tgt, "rt_prim_oob_val") ||
    al_equal(tgt, "rt_fma_soft_f64") ||
    al_equal(tgt, "rt_fma_soft_f32") ||
    al_equal(tgt, "rt_fmsub_soft_f64") ||
    al_equal(tgt, "rt_fmsub_soft_f32") ||
    al_equal(tgt, "rt_soft_f64_floor") ||
    al_equal(tgt, "rt_soft_f64_ceil") ||
    al_equal(tgt, "rt_soft_f64_trunc") ||
    al_equal(tgt, "rt_f32_to_f16"))) {
    return 0n;
  } else if ((al_equal(tgt, "rt_alloc") ||
    al_equal(tgt, "rt_alloc_slow") ||
    al_equal(tgt, "rt_arena_exit") ||
    al_equal(tgt, "rt_unwind_return") ||
    al_equal(tgt, "rt_bad_ret") ||
    al_equal(tgt, "rt_fatal_str") ||
    al_equal(tgt, "rt_w1d_in_nursery") ||
    al_equal(tgt, "rt_w1d_vec_writable") ||
    al_equal(tgt, "rt_w1d_strbuf_writable") ||
    al_equal(tgt, "rt_w1d_hash_seed") ||
    al_equal(tgt, "rt_w1d_u64_to_val") ||
    al_equal(tgt, "rt_w1d_i64_to_val") ||
    al_equal(tgt, "rt_w1d_val_to_low_u64") ||
    al_equal(tgt, "rt_f64_unbox") ||
    al_equal(tgt, "rt_f64_from_i64_u") ||
    al_equal(tgt, "rt_i64_to_val") ||
    al_equal(tgt, "rt_u64_to_val") ||
    al_equal(tgt, "rt_val_to_i64") ||
    al_equal(tgt, "rt_val_to_raw_i64") ||
    al_equal(tgt, "rt_neg") ||
    al_equal(tgt, "rt_f16_to_f32") ||
    al_equal(tgt, "rt_fma_soft_v2f64") ||
    al_equal(tgt, "rt_fma_soft_v4f32") ||
    al_equal(tgt, "rt_f16_narrow_v") ||
    al_equal(tgt, "rt_fbip_reverse") ||
    al_equal(tgt, "rt_sb_longjmp") ||
    al_equal(tgt, "rt_aead_hw_probe") ||
    al_equal(tgt, "rt_aead_aes128_ecb_hw") ||
    al_equal(tgt, "rt_aead_aes_ecb_hw") ||
    al_equal(tgt, "rt_aead_aes128_cbcmac_hw") ||
    al_equal(tgt, "rt_aead_aes128_ctr_hw") ||
    al_equal(tgt, "rt_aead_aes128_gcm_hw") ||
    al_equal(tgt, "rt_aead_aes256_gcm_hw") ||
    al_equal(tgt, "rt_aead_chacha20_avx2"))) {
    return 1n;
  } else if ((al_equal(tgt, "rt_add2") ||
    al_equal(tgt, "rt_add2_fold") ||
    al_equal(tgt, "rt_sub2") ||
    al_equal(tgt, "rt_sub2_fold") ||
    al_equal(tgt, "rt_mul2") ||
    al_equal(tgt, "rt_mul2_fold") ||
    al_equal(tgt, "rt_div2") ||
    al_equal(tgt, "rt_mod2") ||
    al_equal(tgt, "rt_cmp") ||
    al_equal(tgt, "rt_cmp_i") ||
    al_equal(tgt, "rt_equal_bool") ||
    al_equal(tgt, "rt_str_append2") ||
    al_equal(tgt, "rt_rem_slot") ||
    al_equal(tgt, "rt_f64_both") ||
    al_equal(tgt, "rt_arena_unwind_to_depth") ||
    al_equal(tgt, "rt_f16_widen_v") ||
    al_equal(tgt, "rt_cstr_to_num") ||
    al_equal(tgt, "rt_vref_f64s") ||
    al_equal(tgt, "rt_vref_i64s") ||
    al_equal(tgt, "rt_fbip_f64_beam_pop"))) {
    return 2n;
  } else if ((al_equal(tgt, "rt_slice_chk") ||
    al_equal(tgt, "rt_str_range_to_str") ||
    al_equal(tgt, "rt_str_range_to_sym") ||
    al_equal(tgt, "rt_crc32c_hw") ||
    al_equal(tgt, "rt_sha256_blocks_shani") ||
    al_equal(tgt, "rt_sha1_blocks_shani"))) {
    return 3n;
  } else if ((al_equal(tgt, "rt_map_get_str_range") ||
    al_equal(tgt, "rt_str_range_eq") ||
    al_equal(tgt, "rt_clone_thread"))) {
    return 4n;
  } else {
    return 6n;
  }
}

/**
 * Check indirect `call-r` / `jmp-r` target register `treg` for frame-pointer, TC-pointer or call-clobbered dead targets
 * (local code labels in `treg` are already rejected by xav-amir-step-call / xav-amir-step-ctl).
 */
// local
/** @param {bigint} treg @param {XaiFpMap} fpm @param {bigint} dm @param {string} fnName @param {bigint} idx @returns {string} */
function xavAmirCheckIndTgt(treg, fpm, dm, fnName, idx) {
  if ((al_truthy(xavFpmBareP(fpm)) && (dm === 0n))) {
    return "";
  } else if (fpm.has(al_wrap((treg + 16n)))) {
    return (fnName + "@" + al_str(idx) + ": forbidden indirect transfer to thread-context pointer in " + xavRegName(treg));
  } else if (fpm.has(treg)) {
    return (fnName + "@" + al_str(idx) + ": forbidden indirect transfer to frame pointer in " + xavRegName(treg));
  } else if ((!((dm & xavBitm(treg)) === 0n))) {
    return (fnName + "@" + al_str(idx) + ": forbidden indirect transfer to call-clobbered register " + xavRegName(treg));
  } else {
    return "";
  }
}

/**
 * Proven `count - 1` bound of the staged-array count register `r` is positive (the base register may be read),
 * from the separate unsigned upper bounds `(ubnds, um)` of `st`.
 */
// local
/** @param {XaiAmirSt} st @param {bigint} r @returns {boolean} */
function xavAmirStagedCntPosP(st, r) {
  return (
    al_bool((!((al_at(st, 12n) & xavBitm(r)) === 0n))) &&
    al_bool((((al_at(st, 11n)).get(r) ?? null) > 1n))
  );
}

/**
 * Live-on-entry GPR mask of a direct user callee `tgt` from the inter-procedural `fn-amasks` table (rt-tbls slot 7):
 * a function of the dump has its computed mask, any other callee (another unit, never verified here) every GPR but
 * rsp/rbp/r12/r13 (53199, fail closed).
 */
// local
/** @param {unknown} rtTbls @returns {bigint} */
function xavAmirUserCalleeMask(tgt, rtTbls) {
  const amap = xavRtTbl(rtTbls, 7n, null);
  if (((!(amap === null)) && amap.has(tgt))) {
    return (amap.get(tgt) ?? null);
  } else {
    return 53199n;
  }
}

/**
 * Required stack-scratch byte span in `rdi` for the raw-pointer vector software helpers (48 for FMA, 32 for f16
 * narrow, 16 for f16 widen), or 0 for every other routine.
 */
/** @returns {bigint} */
function xavAmirVecScratchSize(tgt) {
  if ((!stringp(tgt))) {
    return 0n;
  } else if ((al_equal(tgt, "rt_fma_soft_v2f64") || al_equal(tgt, "rt_fma_soft_v4f32"))) {
    return 48n;
  } else if (al_equal(tgt, "rt_f16_narrow_v")) {
    return 32n;
  } else if (al_equal(tgt, "rt_f16_widen_v")) {
    return 16n;
  } else {
    return 0n;
  }
}

/**
 * True when every 8-byte aligned frame slot covering `[slot, hi)` is already tagged raw (`t` or `'adr`) in `rslots`,
 * preventing an in-place float/f16 read or write from touching uninitialized/tagged/`'fx`/`'nfx`/`'clob` slots.
 */
// local
/** @param {XaiRslotsMap} rslots @param {bigint} slot @param {bigint} hi @returns {boolean} */
function xavAmirVecOutRawOkP(rslots, slot, hi) {
  if ((slot >= hi)) {
    return true;
  } else if (al_truthy((() => {
    const v = xavRsGet(rslots, slot);
    return (al_eq(v, true) || al_eq(v, sym("adr")));
  })())) {
    return xavAmirVecOutRawOkP(rslots, al_wrap((slot + 8n)), hi);
  } else {
    return null;
  }
}

/**
 * True when some 8-byte aligned frame slot covering `[slot, hi)` is an R2-03 `'adr` address spill in `rslots`
 * (`all` nil), or when every such slot is one (`all` t).
 */
// local
/** @param {XaiRslotsMap} rslots @param {bigint} slot @param {bigint} hi @param {boolean} all @returns {boolean} */
function xavAmirVecAdrP(rslots, slot, hi, all) {
  if ((slot >= hi)) {
    return all;
  } else if (al_eq(al_eq(xavRsGet(rslots, slot), sym("adr")), al_bool((!al_truthy(all))))) {
    return al_bool((!al_truthy(all)));
  } else {
    return xavAmirVecAdrP(rslots, al_wrap((slot + 8n)), hi, all);
  }
}

/**
 * Verify the raw-pointer stack-scratch buffer in `rdi` (and `rsi` provenance for `rt_f16_widen_v`) before calling
 * `rt_fma_soft_v2f64`, `rt_fma_soft_v4f32`, `rt_f16_narrow_v`, or `rt_f16_widen_v`: `rdi` must be a proven
 * known-offset frame pointer with `[buf, buf+sz)` inside the allocated stack, disjoint from the protected frame
 * header, saved callee-saved slots, GC-root slots, and `'clob` spills. The helper reads all `sz` bytes and writes the
 * first 16 in place, like an XMM load and store, so every footprint word must already be raw in `rslots` (`t` or
 * `'adr`: never uninitialized, tagged or fixnum), and an `'adr` word anywhere in it needs `'adr` output words (R2-03).
 */
/** @param {XaiAmirSt} st @param {bigint} sz @param {string} tgt @param {string} fnName @param {bigint} idx @returns {string} */
function xavAmirVecScratchErr(st, sz, tgt, fnName, idx) {
  const rsp = al_at(st, 0n);
  const nslots = al_at(st, 1n);
  const flags = al_at(st, 2n);
  const rslots = al_at(st, 6n);
  const soffs = al_at(st, 7n);
  const fpm = al_at(st, 10n);
  const cd = al_at(st, 13n);
  const dm = xavCdDead(cd);
  const framed = xavFlagPm(flags, 1n);
  const hasPushi = xavFlagPm(flags, 2n);
  const rbpSaved = xavFlagPm(flags, 4n);
  const nhi = ((xavHi(flags) > nslots) ? xavHi(flags) : nslots);
  const gcHi = al_wrap((-8n * al_wrap((nhi + 1n))));
  const be = xavFpBaseEa(7n, rsp, framed, fpm);
  const e7 = xavAmirCheckArgReg(7n, fpm, dm, tgt, 7n, -1n, -1n, fnName, idx);
  const e6 = (
    al_equal(tgt, "rt_f16_widen_v")
      ? xavAmirCheckArgReg(6n, fpm, dm, tgt, -1n, -1n, -1n, fnName, idx)
      : ""
  );
  if ((!(al_equal(e7, "")))) {
    return e7;
  } else if ((!(al_equal(e6, "")))) {
    return e6;
  } else if ((!numberp(be))) {
    return (fnName + "@" + al_str(idx) + ": vector scratch buffer in rdi is not a known-offset frame pointer for " + tgt);
  } else if ((be < rsp)) {
    return (fnName + "@" + al_str(idx) + ": vector scratch buffer in rdi below allocated stack rsp for " + tgt);
  } else if ((!al_truthy(framed))) {
    const endEa = al_wrap((be + sz));
    if ((endEa > (al_truthy(rbpSaved) ? -8n : 0n))) {
      return (fnName + "@" + al_str(idx) + ": unframed vector scratch buffer overlaps saved rbp/caller frame for " + tgt);
    } else if (((!(soffs === null)) && al_truthy(xavAmirSoffsOverlapP(soffs, be, endEa)))) {
      return (fnName + "@" + al_str(idx) + ": vector scratch buffer overlaps saved callee-saved register slot for " + tgt);
    } else {
      return "";
    }
  } else {
    const rbpOff = al_wrap((be + 8n));
    const rbpEnd = al_wrap((rbpOff + sz));
    if ((rbpEnd > -8n)) {
      return (fnName + "@" + al_str(idx) + ": vector scratch buffer [rbp" + al_str(rbpOff) + ".." + al_str(rbpEnd) + ") overlaps protected frame header for " + tgt);
    } else if (al_truthy(xavAmirSoffsOverlapP(soffs, rbpOff, rbpEnd))) {
      return (fnName + "@" + al_str(idx) + ": vector scratch buffer [rbp" + al_str(rbpOff) + ".." + al_str(rbpEnd) + ") overlaps saved callee-saved register slot for " + tgt);
    } else if ((al_truthy(hasPushi) && (nhi > 0n) && (rbpOff < -8n) && (rbpEnd > gcHi))) {
      return (fnName + "@" + al_str(idx) + ": vector scratch buffer [rbp" + al_str(rbpOff) + ".." + al_str(rbpEnd) + ") overlaps GC-root slots for " + tgt);
    } else if (((!((cd & 1048576n) === 0n)) && al_truthy(xavAmirClobRangeP(rslots, rbpOff, sz)))) {
      return (fnName + "@" + al_str(idx) + ": vector scratch buffer [rbp" + al_str(rbpOff) + ".." + al_str(rbpEnd) + ") overlaps call-clobbered spill slot for " + tgt);
    } else if ((!(al_truthy(xavAmirVecOutRawOkP(rslots, (rbpOff & -8n), rbpEnd))))) {
      return (fnName + "@" + al_str(idx) + ": vector scratch footprint [rbp" + al_str(rbpOff) + ".." + al_str(rbpEnd) + ") is not pre-initialized raw scratch for " + tgt);
    } else if ((al_truthy(xavAmirVecAdrP(rslots, (rbpOff & -8n), rbpEnd, null)) &&
      (!(al_truthy(xavAmirVecAdrP(rslots, (rbpOff & -8n), al_wrap((rbpOff + 16n)), true)))))) {
      return (fnName + "@" + al_str(idx) + ": vector scratch reads an address spill into unmarked raw output for " + tgt);
    } else {
      return "";
    }
  }
}

/**
 * Count of leading SysV argument registers (`rdi`, `rsi`, `rdx`) that MUST hold tagged Alien values (never `vk == 2`
 * `'raw`, such as a forged tag-2/tag-5 immediate) for runtime routine `tgt`, or 0 when arguments may be raw.
 */
// local
/** @param {string} tgt @returns {bigint} */
function xavAmirRtValArgN(tgt) {
  if ((al_equal(tgt, "rt_err_i64_val") ||
    al_equal(tgt, "rt_w1d_val_to_low_u64") ||
    al_equal(tgt, "rt_neg") ||
    al_equal(tgt, "rt_f64_unbox") ||
    al_equal(tgt, "rt_f64_from_i64_u") ||
    al_equal(tgt, "rt_val_to_i64") ||
    al_equal(tgt, "rt_val_to_raw_i64") ||
    al_equal(tgt, "rt_fbip_reverse"))) {
    return 1n;
  } else if ((al_equal(tgt, "rt_str_append2") ||
    al_equal(tgt, "rt_add2") ||
    al_equal(tgt, "rt_add2_fold") ||
    al_equal(tgt, "rt_sub2") ||
    al_equal(tgt, "rt_sub2_fold") ||
    al_equal(tgt, "rt_mul2") ||
    al_equal(tgt, "rt_mul2_fold") ||
    al_equal(tgt, "rt_div2") ||
    al_equal(tgt, "rt_mod2") ||
    al_equal(tgt, "rt_cmp") ||
    al_equal(tgt, "rt_cmp_i") ||
    al_equal(tgt, "rt_equal_bool"))) {
    return 2n;
  } else if ((al_equal(tgt, "rt_fbip_vec_set") || al_equal(tgt, "rt_fbip_map_put"))) {
    return 3n;
  } else if ((!((al_len(tgt) >= 6n) && al_truthy(stringEqAt(tgt, 0n, "rt_b_"))))) {
    return 0n;
  } else {
    switch (al_at(tgt, 5n)) {
      case 97n:
      {
        if ((al_equal(tgt, "rt_b_at") || al_equal(tgt, "rt_b_assoc"))) {
          return 2n;
        } else {
          return 0n;
        }
      }
      case 99n:
      {
        if ((al_equal(tgt, "rt_b_car") ||
          al_equal(tgt, "rt_b_cdr") ||
          al_equal(tgt, "rt_b_cadr") ||
          al_equal(tgt, "rt_b_cddr") ||
          al_equal(tgt, "rt_b_caar") ||
          al_equal(tgt, "rt_b_cdar") ||
          al_equal(tgt, "rt_b_char_code"))) {
          return 1n;
        } else if ((al_equal(tgt, "rt_b_cons") || al_equal(tgt, "rt_b_char_code_at"))) {
          return 2n;
        } else {
          return 0n;
        }
      }
      case 101n:
      {
        if ((al_equal(tgt, "rt_b_eq") || al_equal(tgt, "rt_b_equal"))) {
          return 2n;
        } else {
          return 0n;
        }
      }
      case 102n:
      {
        if ((al_equal(tgt, "rt_b_format_sexp") ||
          al_equal(tgt, "rt_b_f64p") ||
          al_equal(tgt, "rt_b_functionp") ||
          al_equal(tgt, "rt_b_f64_to_int") ||
          al_equal(tgt, "rt_b_f64_to_str") ||
          al_equal(tgt, "rt_b_f64_vecp") ||
          al_equal(tgt, "rt_b_f64_vec_len") ||
          al_equal(tgt, "rt_b_f32_vecp") ||
          al_equal(tgt, "rt_b_f32_vec_len"))) {
          return 1n;
        } else {
          return 0n;
        }
      }
      case 103n:
      {
        if ((al_equal(tgt, "rt_b_gt") || al_equal(tgt, "rt_b_ge"))) {
          return 2n;
        } else {
          return 0n;
        }
      }
      case 105n:
      {
        if ((al_equal(tgt, "rt_b_int") ||
          al_equal(tgt, "rt_b_i64_bit_raw") ||
          al_equal(tgt, "rt_b_i64_vecp") ||
          al_equal(tgt, "rt_b_i64_vec_len") ||
          al_equal(tgt, "rt_b_i32_vecp") ||
          al_equal(tgt, "rt_b_i32_vec_len"))) {
          return 1n;
        } else {
          return 0n;
        }
      }
      case 108n:
      {
        if ((al_equal(tgt, "rt_b_len") || al_equal(tgt, "rt_b_length") || al_equal(tgt, "rt_b_list_to_vec"))) {
          return 1n;
        } else if ((al_equal(tgt, "rt_b_lt") || al_equal(tgt, "rt_b_le"))) {
          return 2n;
        } else {
          return 0n;
        }
      }
      case 109n:
      {
        if ((al_equal(tgt, "rt_b_mapp") ||
          al_equal(tgt, "rt_b_map_len") ||
          al_equal(tgt, "rt_b_map_keys") ||
          al_equal(tgt, "rt_b_map_from_pairs"))) {
          return 1n;
        } else if ((al_equal(tgt, "rt_b_map_get") ||
          al_equal(tgt, "rt_b_map_has") ||
          al_equal(tgt, "rt_b_map_get_raw") ||
          al_equal(tgt, "rt_b_map_has_raw") ||
          al_equal(tgt, "rt_b_map_get_sym_raw") ||
          al_equal(tgt, "rt_b_map_has_sym_raw") ||
          al_equal(tgt, "rt_b_map_del") ||
          al_equal(tgt, "rt_b_map_merge") ||
          al_equal(tgt, "rt_b_member"))) {
          return 2n;
        } else if (al_equal(tgt, "rt_b_map_put")) {
          return 3n;
        } else {
          return 0n;
        }
      }
      case 110n:
      {
        if ((al_equal(tgt, "rt_b_null") ||
          al_equal(tgt, "rt_b_not") ||
          al_equal(tgt, "rt_b_numberp") ||
          al_equal(tgt, "rt_b_number_to_string"))) {
          return 1n;
        } else if ((al_equal(tgt, "rt_b_nth") || al_equal(tgt, "rt_b_num_eq"))) {
          return 2n;
        } else {
          return 0n;
        }
      }
      case 112n:
      {
        if ((al_equal(tgt, "rt_b_pairp") ||
          al_equal(tgt, "rt_b_pidp") ||
          al_equal(tgt, "rt_b_pvecp") ||
          al_equal(tgt, "rt_b_pvec_len"))) {
          return 1n;
        } else if ((al_equal(tgt, "rt_b_pvec_ref") || al_equal(tgt, "rt_b_pvec_push"))) {
          return 2n;
        } else if (al_equal(tgt, "rt_b_put")) {
          return 3n;
        } else {
          return 0n;
        }
      }
      case 114n:
      {
        if (al_equal(tgt, "rt_b_reverse")) {
          return 1n;
        } else {
          return 0n;
        }
      }
      case 115n:
      {
        if ((al_equal(tgt, "rt_b_str") ||
          al_equal(tgt, "rt_b_sym") ||
          al_equal(tgt, "rt_b_symbolp") ||
          al_equal(tgt, "rt_b_stringp") ||
          al_equal(tgt, "rt_b_slicep") ||
          al_equal(tgt, "rt_b_string_length") ||
          al_equal(tgt, "rt_b_slice_len") ||
          al_equal(tgt, "rt_b_string_to_symbol") ||
          al_equal(tgt, "rt_b_symbol_to_string") ||
          al_equal(tgt, "rt_b_string_to_number") ||
          al_equal(tgt, "rt_b_slice_to_string") ||
          al_equal(tgt, "rt_b_slice_to_symbol"))) {
          return 1n;
        } else if ((al_equal(tgt, "rt_b_string_ref") ||
          al_equal(tgt, "rt_b_string_join") ||
          al_equal(tgt, "rt_b_slice_ref") ||
          al_equal(tgt, "rt_b_slice_eq"))) {
          return 2n;
        } else if ((al_equal(tgt, "rt_b_substring") ||
          al_equal(tgt, "rt_b_string_eq_at") ||
          al_equal(tgt, "rt_b_string_find") ||
          al_equal(tgt, "rt_b_slice"))) {
          return 3n;
        } else {
          return 0n;
        }
      }
      case 117n:
      {
        if ((al_equal(tgt, "rt_b_u8_vecp") ||
          al_equal(tgt, "rt_b_u8_vec_len") ||
          al_equal(tgt, "rt_b_u64") ||
          al_equal(tgt, "rt_b_u64_to_i64") ||
          al_equal(tgt, "rt_b_u64_not") ||
          al_equal(tgt, "rt_b_u64_bswap"))) {
          return 1n;
        } else if ((al_equal(tgt, "rt_b_u64_add") ||
          al_equal(tgt, "rt_b_u64_sub") ||
          al_equal(tgt, "rt_b_u64_mul") ||
          al_equal(tgt, "rt_b_u64_mulhi") ||
          al_equal(tgt, "rt_b_u64_div") ||
          al_equal(tgt, "rt_b_u64_rem") ||
          al_equal(tgt, "rt_b_u64_add_carry") ||
          al_equal(tgt, "rt_b_u64_sub_borrow") ||
          al_equal(tgt, "rt_b_u64_and") ||
          al_equal(tgt, "rt_b_u64_or") ||
          al_equal(tgt, "rt_b_u64_xor") ||
          al_equal(tgt, "rt_b_u64_shl") ||
          al_equal(tgt, "rt_b_u64_shr") ||
          al_equal(tgt, "rt_b_u64_sar") ||
          al_equal(tgt, "rt_b_u64_rotl") ||
          al_equal(tgt, "rt_b_u64_rotr") ||
          al_equal(tgt, "rt_b_u64_eq") ||
          al_equal(tgt, "rt_b_u64_lt") ||
          al_equal(tgt, "rt_b_u64_le") ||
          al_equal(tgt, "rt_b_u64_gt") ||
          al_equal(tgt, "rt_b_u64_ge"))) {
          return 2n;
        } else {
          return 0n;
        }
      }
      case 118n:
      {
        if ((al_equal(tgt, "rt_b_vecp") || al_equal(tgt, "rt_b_vec_len"))) {
          return 1n;
        } else if ((al_equal(tgt, "rt_b_vec_ref") || al_equal(tgt, "rt_b_vec_make"))) {
          return 2n;
        } else if (al_equal(tgt, "rt_b_vec_set")) {
          return 3n;
        } else {
          return 0n;
        }
      }
      default:
      {
        return 0n;
      }
    }
  }
}

/** Reject raw (`vk == 2`) values passed into guaranteed tagged-`val` SysV argument registers of runtime routine `tgt`. */
// local
/** @param {string} tgt @param {bigint} vk @param {string} fnName @param {bigint} idx @returns {string} */
function xavAmirRtValArgErr(tgt, vk, fnName, idx) {
  const n = xavAmirRtValArgN(tgt);
  if ((n <= 0n)) {
    return "";
  } else if ((xavVkGet(vk, 7n) === 2n)) {
    return (fnName + "@" + al_str(idx) + ": raw/unboxed value passed in rdi to " + tgt);
  } else if (((n >= 2n) && (xavVkGet(vk, 6n) === 2n))) {
    return (fnName + "@" + al_str(idx) + ": raw/unboxed value passed in rsi to " + tgt);
  } else if (((n >= 3n) && (xavVkGet(vk, 2n) === 2n))) {
    return (fnName + "@" + al_str(idx) + ": raw/unboxed value passed in rdx to " + tgt);
  } else {
    return "";
  }
}

/**
 * Compute non-fpm R2-03 address-provenance bitmask of `st`: fresh allocation pointers (`amask`), untagged heap
 * pointers (`aux >> 32`), and extra address-derived registers (`cd.adr`).
 */
// local
/** @param {XaiAmirSt} st @returns {bigint} */
function xavAmirTransferAdrMask(st) {
  return ((al_at(st, 3n) & 65535n) | (((al_at(st, 8n) >> 32n) & 65535n) | xavCdAdr(al_at(st, 13n))));
}

/** Lowest GPR bit index set in nonzero 16-bit bitmask `m` starting from `r`. */
// local
/** @param {bigint} m @param {bigint} r @returns {bigint} */
function xavAmirLowBitReg(m, r) {
  if ((r >= 16n)) {
    return 0n;
  } else if ((!((m & 1n) === 0n))) {
    return r;
  } else {
    return xavAmirLowBitReg((m >> 1n), al_wrap((r + 1n)));
  }
}

/** Reject any GPR in `mask` carrying R2-03 address provenance (`amask`, `aux.untag`, `cd.adr`) at a transfer to `tgt`. */
// local
/** @param {bigint} mask @param {bigint} adrM @param {string} fnName @param {bigint} idx @returns {string} */
function xavAmirAdrMaskErr(mask, adrM, tgt, fnName, idx) {
  const hit = (mask & adrM);
  if ((hit === 0n)) {
    return "";
  } else {
    return (fnName + "@" + al_str(idx) + ": address-derived or raw allocation pointer in " + xavRegName(xavAmirLowBitReg(hit, 0n)) + " passed to " + ((tgt === null) ? "<indirect>" : al_str(tgt)));
  }
}

/**
 * Intra-procedural argument provenance check for direct `rt_*` calls/jumps, direct user calls/tail-jumps (against the
 * callee's live-on-entry mask) and indirect `call-r`/`jmp-r`. Enforces TC, local-code-label, exact-label,
 * frame-pointer, call-clobbered-dead and raw-in-val-arg rules (with audited exceptions for `rt_alloc_clo`,
 * `rt_tail_guard`, `rt_call_clo`, variadic staged arrays, and stack-scratch vector soft helpers).
 */
/** @param {bigint} op @param {XaiAmirSt} st @param {unknown} rtTbls @param {string} fnName @param {bigint} idx @returns {string} */
function xavAmirCallProvErr(op, tgt, st, rtTbls, fnName, idx) {
  const fpm = al_at(st, 10n);
  const dm = xavCdDead(al_at(st, 13n));
  const clean = (al_truthy(xavFpmBareP(fpm)) ? al_bool((dm === 0n)) : null);
  if (((op === 59n) || (op === 60n))) {
    if (al_truthy(clean)) {
      return "";
    } else if ((!numberp(tgt))) {
      return xavAmirCheckSysvN(6n, fpm, dm, null, -1n, -1n, -1n, fnName, idx);
    } else {
      const te = xavAmirCheckIndTgt(tgt, fpm, dm, fnName, idx);
      if ((!(al_equal(te, "")))) {
        return te;
      } else {
        return xavAmirCheckSysvN(6n, fpm, dm, null, -1n, tgt, -1n, fnName, idx);
      }
    }
  } else if ((!stringp(tgt))) {
    return "";
  } else if ((!(al_truthy(stringEqAt(tgt, 0n, "rt_"))))) {
    if (al_truthy(clean)) {
      return "";
    } else {
      return xavAmirCheckMaskRegs(xavAmirUserCalleeMask(tgt, rtTbls), 0n, fpm, dm, tgt, -1n, -1n, -1n, fnName, idx);
    }
  } else if (al_equal(tgt, "rt_arena_unwind_to")) {
    return (fnName + "@" + al_str(idx) + ": forbidden standalone call to rt_arena_unwind_to outside verified catch-arena-unwind block");
  } else if (al_equal(tgt, "rt_call_clo")) {
    const we = xavAmirStagedWindowErr(st, 6n, 2n, tgt, fnName, idx);
    if ((!(al_equal(we, "")))) {
      return we;
    } else if (al_truthy(clean)) {
      return "";
    } else {
      return xavAmirCheckCloRegs(fpm, dm, tgt, (al_truthy(xavAmirStagedCntPosP(st, 6n)) ? 2n : -1n), fnName, idx);
    }
  } else if (al_truthy(xavRtVariadicNameP(tgt))) {
    const we = xavAmirStagedWindowErr(st, 7n, 6n, tgt, fnName, idx);
    if ((!(al_equal(we, "")))) {
      return we;
    } else if (al_truthy(clean)) {
      return "";
    } else {
      return xavAmirCheckSysvN(2n, fpm, dm, tgt, (al_truthy(xavAmirStagedCntPosP(st, 7n)) ? 6n : -1n), -1n, -1n, fnName, idx);
    }
  } else if ((xavAmirVecScratchSize(tgt) > 0n)) {
    return xavAmirVecScratchErr(st, xavAmirVecScratchSize(tgt), tgt, fnName, idx);
  } else if (al_equal(tgt, "rt_err_i64_val")) {
    const pe = (al_truthy(clean) ? "" : xavAmirCheckSysvN(1n, fpm, dm, tgt, -1n, -1n, -1n, fnName, idx));
    if ((!(al_equal(pe, "")))) {
      return pe;
    } else {
      return xavAmirRtValArgErr(tgt, al_at(st, 5n), fnName, idx);
    }
  } else if (al_truthy(xavTrapLabelP(tgt))) {
    return "";
  } else if (al_equal(tgt, "rt_alloc_clo")) {
    if (al_truthy(clean)) {
      return "";
    } else {
      return xavAmirCheckSysvN(4n, fpm, dm, tgt, -1n, 7n, -1n, fnName, idx);
    }
  } else if (al_equal(tgt, "rt_tail_guard")) {
    if (al_truthy(clean)) {
      return "";
    } else {
      return xavAmirCheckTgRegs(fpm, dm, tgt, fnName, idx);
    }
  } else if (al_equal(tgt, "rt_tail_guard_chk")) {
    if (al_truthy(clean)) {
      return "";
    } else {
      const e0 = xavAmirCheckArgReg(0n, fpm, dm, tgt, -1n, -1n, -1n, fnName, idx);
      if ((!(al_equal(e0, "")))) {
        return e0;
      } else {
        return xavAmirCheckArgReg(11n, fpm, dm, tgt, -1n, -1n, -1n, fnName, idx);
      }
    }
  } else if (al_equal(tgt, "rt_x64_wr_slow")) {
    const pe = (al_truthy(clean) ? "" : xavAmirCheckArgReg(10n, fpm, dm, tgt, -1n, -1n, -1n, fnName, idx));
    if ((!(al_equal(pe, "")))) {
      return pe;
    } else if ((xavVkGet(al_at(st, 5n), 10n) === 0n)) {
      return (fnName + "@" + al_str(idx) + ": uninitialized r10 passed to rt_x64_wr_slow");
    } else {
      return "";
    }
  } else if (al_equal(tgt, "rt_call_clo_vec")) {
    if (al_truthy(clean)) {
      return "";
    } else {
      return xavAmirCheckCloRegs(fpm, dm, tgt, -1n, fnName, idx);
    }
  } else {
    const pe = (
      al_truthy(clean)
        ? ""
        : xavAmirCheckSysvN(xavAmirRtArity(tgt), fpm, dm, tgt, -1n, -1n, -1n, fnName, idx)
    );
    if ((!(al_equal(pe, "")))) {
      return pe;
    } else {
      return xavAmirRtValArgErr(tgt, al_at(st, 5n), fnName, idx);
    }
  }
}

/**
 * Check return registers at `ret` (`op 21`) so a callee cannot launder TC, frame, code-label or dead call-clobbered
 * provenance back to its caller in `rax` (non-`$f64`) or in the multi-value registers published in state slot 13.
 */
/** @param {XaiAmirSt} st @param {string} fnName @param {bigint} idx @returns {string} */
function xavAmirRetProvErr(st, fnName, idx) {
  const fpm = al_at(st, 10n);
  const cd = al_at(st, 13n);
  const dm = xavCdDead(cd);
  if ((al_truthy(xavFpmBareP(fpm)) && (cd === 0n))) {
    return "";
  } else {
    const mvraw = xavCdMv(cd);
    const mvk = (mvraw & 7n);
    const e0 = (
      al_truthy(xavStrEndsWithP(fnName, "$f64"))
        ? ""
        : xavAmirCheckArgReg(0n, fpm, dm, "<return>", -1n, -1n, -1n, fnName, idx)
    );
    if ((!(al_equal(e0, "")))) {
      return e0;
    } else if ((!((mvraw & 8n) === 0n))) {
      return (fnName + "@" + al_str(idx) + ": call-clobbered register returned via published MV return");
    } else if ((mvk < 2n)) {
      return "";
    } else {
      return xavAmirCheckMaskRegs(xavAmirMvNeedMask(mvk), 0n, fpm, dm, "<mv-return>", -1n, -1n, -1n, fnName, idx);
    }
  }
}

/**
 * GPR mask of the extra multi-value return registers a published count `k` makes the caller read: rdx for 2, rdx/rcx
 * for 3, rdx/rcx/r8 for 4 or more (the remaining values live in the GC-scanned mv-roots).
 */
/** @param {bigint} k @returns {bigint} */
function xavAmirMvNeedMask(k) {
  if ((k >= 4n)) {
    return 262n;
  } else if ((k === 3n)) {
    return 6n;
  } else if ((k === 2n)) {
    return 4n;
  } else {
    return 0n;
  }
}

/**
 * True when `ins` is `bsf`/`bsr d, s` (78 / 139) whose source `s` is proven nonzero in `fpm[42]`, so the instruction
 * unconditionally writes all 64 bits of `d` and never observes the prior value of `d`.
 */
/** @param {readonly unknown[]} ins @param {XaiFpMap} fpm @returns {boolean} */
function xavAmirBsxNzP(ins, fpm) {
  const op = head(ins);
  return (
    (al_bool((op === 78n)) || al_bool((op === 139n))) &&
    al_bool((!((xavFpmNz(fpm) & xavBitm(xavI2(ins))) === 0n)))
  );
}

/**
 * Advance must-nonzero GPR bitmask `fpm[42]` across one non-call instruction `ins`, reading old mask from `fpm` and
 * writing onto `fpm-out` with zero map mutations when the mask is absent and unchanged.
 */
/** @param {readonly unknown[]} ins @param {bigint} op @param {bigint} wmask @param {XaiFpMap} fpm @param {XaiFpMap} fpmOut @returns {XaiFpMap} */
function xavAmirNzStep(ins, prevIns, op, wmask, fpm, fpmOut) {
  const nz0 = xavFpmNz(fpm);
  if ((nz0 === 0n)) {
    if (al_eq(fpmOut, fpm)) {
      return fpmOut;
    } else {
      return xavFpmNzPut(fpmOut, 0n);
    }
  } else if ((op === 1n)) {
    const d = xavI1(ins);
    const s = xavI2(ins);
    const db = xavBitm(d);
    const clr = (nz0 & ((db ^ 65535n) & 65535n));
    const nz1 = (((nz0 & xavBitm(s)) === 0n) ? clr : (clr | db));
    if ((al_eq(fpmOut, fpm) && (nz1 === nz0))) {
      return fpmOut;
    } else {
      return xavFpmNzPut(fpmOut, nz1);
    }
  } else if (((op === 76n) && (!(al_truthy(xavAmirBsxCmoveP(ins, prevIns)))))) {
    const d = xavI2(ins);
    const s = xavI3(ins);
    const db = xavBitm(d);
    const both = (al_bool((!((nz0 & db) === 0n))) && al_bool((!((nz0 & xavBitm(s)) === 0n))));
    const nz1 = (al_truthy(both) ? nz0 : (nz0 & ((db ^ 65535n) & 65535n)));
    if ((al_eq(fpmOut, fpm) && (nz1 === nz0))) {
      return fpmOut;
    } else {
      return xavFpmNzPut(fpmOut, nz1);
    }
  } else if ((wmask === 0n)) {
    if (al_eq(fpmOut, fpm)) {
      return fpmOut;
    } else {
      return xavFpmNzPut(fpmOut, nz0);
    }
  } else {
    const nz1 = (nz0 & ((wmask ^ 65535n) & 65535n));
    if ((al_eq(fpmOut, fpm) && (nz1 === nz0))) {
      return fpmOut;
    } else {
      return xavFpmNzPut(fpmOut, nz1);
    }
  }
}

/** Preserve only `keep-m` bits of must-nonzero GPR bitmask `fpm[42]` across a call. */
/** @param {bigint} keepM @param {XaiFpMap} fpmIn @param {XaiFpMap} fpmOut @returns {XaiFpMap} */
function xavAmirNzStepCall(keepM, fpmIn, fpmOut) {
  const nz1 = (xavFpmNz(fpmIn) & keepM);
  if ((al_eq(fpmOut, fpmIn) && (nz1 === xavFpmNz(fpmIn)))) {
    return fpmOut;
  } else {
    return xavFpmNzPut(fpmOut, nz1);
  }
}

/**
 * Identify a ZF-setting instruction before jcc `i0` in `[s, ...)` that proves register `r` nonzero on its `ZF=0` edge;
 * returns `(values r pol copies-p)` where `pol` is `"e"` or `"ne"` and `copies-p` is true when prior copies share `r != 0`.
 */
// local
/** @param {XaiInstVec} imap @param {bigint} s @param {bigint} i0 @returns {[bigint, string, boolean]} */
function xavNzGuardShape(imap, s, i0) {
  const cc0 = nth(1n, al_at(imap, i0));
  if ((!(al_equal(cc0, "e") || al_equal(cc0, "ne")))) {
    return [-1n, "", null];
  } else {
    const k = xavZeroGuardSkipXmm(imap, s, al_wrap((i0 - 1n)));
    if ((k < s)) {
      return [-1n, "", null];
    } else {
      const ins1 = al_at(imap, k);
      const op1 = head(ins1);
      if (((op1 === 28n) && al_truthy(xavRegOkP(xavI1(ins1))) && al_equal(xavI1(ins1), xavI2(ins1)))) {
        return [xavI1(ins1), cc0, true];
      } else if (((op1 === 10n) && al_truthy(xavRegOkP(xavI1(ins1))) && al_equal(xavI2(ins1), 0n))) {
        return [xavI1(ins1), cc0, true];
      } else if ((((op1 === 23n) || (op1 === 24n) || (op1 === 25n) || (op1 === 26n) || (op1 === 27n)) &&
        al_truthy(xavRegOkP(xavI1(ins1))) &&
        al_truthy(xavRegOkP(xavI2(ins1))))) {
        return [xavI1(ins1), cc0, null];
      } else if ((((op1 === 11n) || (op1 === 12n) || (op1 === 31n) || (op1 === 32n) || (op1 === 33n)) &&
        al_truthy(xavRegOkP(xavI1(ins1))) &&
        numberp(xavI2(ins1)) &&
        (!f64p(xavI2(ins1))) &&
        al_truthy(xavI32OkP(xavI2(ins1))))) {
        return [xavI1(ins1), cc0, null];
      } else if ((((op1 === 34n) || (op1 === 35n) || (op1 === 36n)) &&
        al_truthy(xavRegOkP(xavI1(ins1))) &&
        al_truthy(fixnump(xavI2(ins1))) &&
        (!((xavI2(ins1) & 63n) === 0n)))) {
        return [xavI1(ins1), cc0, null];
      } else {
        return [-1n, "", null];
      }
    }
  }
}

/**
 * Target block and GPR bitmask `(values blk mask)` proven nonzero on the `ZF=0` edge leaving block `[s, e)`, or
 * `(values -1 0)` when the block does not end in a recognized nonzero-proving `jcc`.
 */
/** @param {XaiInstVec} imap @param {bigint} s @param {bigint} e @param {XaiStrIntMap} l2b @param {bigint} fallBlk @returns {[bigint, bigint]} */
function xavNzGuardEdge(imap, s, e, l2b, fallBlk, eq0) {
  const i0 = al_wrap((e - 1n));
  if (((al_wrap((i0 - 1n)) < s) ||
    al_truthy((() => {
      const op0 = head(al_at(imap, i0));
      return al_bool((!((op0 === 5n) || (op0 === 6n))));
    })()))) {
    return [-1n, 0n];
  } else {
    const [r, pol, copiesP] = xavNzGuardShape(imap, s, i0);
    if ((r < 0n)) {
      return [-1n, 0n];
    } else {
      const tgt = nth(2n, al_at(imap, i0));
      const tk = xavLblKey(tgt);
      const blk = (al_equal(pol, "e") ? (
        (al_truthy(xavTrapLabelP(tgt)) || (l2b.has(tk) && (!((l2b.get(tk) ?? null) === fallBlk))))
          ? fallBlk
          : -1n
      ) : (al_equal(pol, "ne") ? ((l2b.has(tk) && (!((l2b.get(tk) ?? null) === fallBlk))) ? (l2b.get(tk) ?? null) : -1n) : -1n));
      if ((blk < 0n)) {
        return [-1n, 0n];
      } else {
        const mask = (
          al_truthy(copiesP)
            ? (() => {
              const k = xavZeroGuardSkipXmm(imap, s, al_wrap((i0 - 1n)));
              const vids = xavVidSimLoop(imap, s, k, xavEqToVids(eq0, 0n, new Map()), 16n);
              const vr = al_map_get_or(vids, r, r);
              return (xavVidMatchMaskLoop(vids, vr, vr, 0n, 0n) | xavBitm(r));
            })()
            : xavBitm(r)
        );
        return [blk, mask];
      }
    }
  }
}

/** Set must-nonzero GPR bits `nz-m` inside `fpm[42]` on every edge entering `nz-blk`. */
/** @param {XaiEdgeList} edges @param {bigint} nzBlk @param {bigint} nzM @param {XaiEdgeList} acc @returns {XaiEdgeList} */
function xavAmirMarkNzEdges(edges, nzBlk, nzM, acc) {
  if ((edges === null)) {
    return reverse(acc);
  } else {
    const ed = head(edges);
    const st = tail(ed);
    if ((!(head(ed) === nzBlk))) {
      return xavAmirMarkNzEdges(tail(edges), nzBlk, nzM, cons(ed, acc));
    } else {
      const fpm = al_at(st, 10n);
      const nz1 = (xavFpmNz(fpm) | nzM);
      const nfpm = xavFpmNzPut(fpm, nz1);
      const nst = xavAmirStCfiOf(xavAmirMkSt(
        al_at(st, 0n),
        al_at(st, 1n),
        al_at(st, 2n),
        al_at(st, 3n),
        al_at(st, 4n),
        al_at(st, 5n),
        al_at(st, 6n),
        al_at(st, 7n),
        al_at(st, 8n),
        al_at(st, 9n),
        nfpm,
        al_at(st, 11n),
        al_at(st, 12n),
        al_at(st, 13n)
      ), st);
      return xavAmirMarkNzEdges(tail(edges), nzBlk, nzM, cons(cons(head(ed), nst), acc));
    }
  }
}

/**
 * Call-clobbered dead-register mask (state slot 13) after one non-call instruction: overwriting a register clears its
 * bit, a computation from a dead register propagates it, and a reload from a `'clob` frame spill sets it.
 */
// local
/** @param {readonly unknown[]} ins @param {bigint} c0 @param {boolean} spill @param {bigint} rsp @param {boolean} framed @param {XaiRslotsMap} rslots @param {XaiFpMap} fpm @param {bigint} rmask @param {bigint} wmask @returns {bigint} */
function xavAmirClobDeadMask(ins, prevIns, c0, spill, rsp, framed, rslots, fpm, rmask, wmask) {
  const op = head(ins);
  const notw = ((wmask ^ 65535n) & 65535n);
  if (((op === 2n) && (!al_truthy(spill)))) {
    return (c0 & notw);
  } else if ((op === 2n)) {
    const be = (al_truthy(framed) ? xavFpBaseEa(xavI2(ins), rsp, framed, fpm) : null);
    const roff = (numberp(be) ? al_wrap((al_wrap((be + xavI3(ins))) + 8n)) : 1n);
    const clobLd = (al_bool(((roff & 7n) === 0n)) && al_eq(xavRsGet(rslots, roff), sym("clob")));
    if (al_truthy(clobLd)) {
      return ((c0 & notw) | xavBitm(xavI1(ins)));
    } else {
      return (c0 & notw);
    }
  } else if ((c0 === 0n)) {
    return 0n;
  } else if (((op === 9n) || (op === 59n) || (wmask === 0n))) {
    return c0;
  } else if (((op === 4n) ||
    (op === 15n) ||
    (op === 16n) ||
    (op === 70n) ||
    (op === 80n) ||
    (op === 93n) ||
    (op === 260n) ||
    (op === 271n) ||
    (op === 272n) ||
    al_truthy(xavAmirSetccZextP(ins, prevIns)) ||
    (((op === 24n) || (op === 27n) || (op === 163n)) && al_equal(xavI1(ins), xavI2(ins))))) {
    return (c0 & notw);
  } else if ((op === 1n)) {
    if (((c0 & xavBitm(xavI2(ins))) === 0n)) {
      return (c0 & notw);
    } else {
      return ((c0 & notw) | xavBitm(xavI1(ins)));
    }
  } else if (al_truthy(xavAmirBsxNzP(ins, fpm))) {
    if (((c0 & xavBitm(xavI2(ins))) === 0n)) {
      return (c0 & notw);
    } else {
      return ((c0 & notw) | xavBitm(xavI1(ins)));
    }
  } else if (al_truthy(xavAmirBsxCmoveP(ins, prevIns))) {
    if (((c0 & (xavBitm(xavI2(prevIns)) | xavBitm(xavI3(ins)))) === 0n)) {
      return (c0 & notw);
    } else {
      return ((c0 & notw) | xavBitm(xavI2(ins)));
    }
  } else if ((op === 76n)) {
    if (((c0 & (xavBitm(xavI2(ins)) | xavBitm(xavI3(ins)))) === 0n)) {
      return c0;
    } else {
      return (c0 | xavBitm(xavI2(ins)));
    }
  } else if ((!((rmask & c0) === 0n))) {
    return ((c0 & notw) | wmask);
  } else {
    return (c0 & notw);
  }
}

/**
 * Multi-value publication word (state slot 13, `count | 8*bad`) after one non-call instruction: `(71 216 r)` and
 * `(150 216 imm)` set the count (from r's proven bound, else 4), `(71 224 r)` with r the caller's post-return rsp
 * publishes it (bad when a needed register is dead, xav-amir-mv-need-mask), a later dead write into a needed register
 * marks it bad, and `syscall` or `(150 224 0)` withdraws it.
 */
// local
/** @param {readonly unknown[]} ins @param {bigint} mv0 @param {bigint} c1 @param {bigint} rsp @param {boolean} framed @param {XaiFpMap} fpm @param {XaiIntIntMap} ubnds @param {bigint} um @param {bigint} wmask @returns {bigint} */
function xavAmirMvPubWord(ins, mv0, c1, rsp, framed, fpm, ubnds, um, wmask) {
  const op = head(ins);
  const mv0k = (mv0 & 7n);
  const mv0bad = (mv0 & 8n);
  const pubP = (
    al_bool((op === 71n)) &&
    (al_equal(xavI1(ins), 224n) && al_equal(xavFpBaseEa(xavI2(ins), rsp, framed, fpm), 8n))
  );
  const chkK = (al_truthy(pubP) ? ((mv0k >= 2n) ? mv0k : 4n) : mv0k);
  const need = xavAmirMvNeedMask(chkK);
  const badNow = (
    ((need > 0n) &&
      ((al_truthy(pubP) && (!((c1 & need) === 0n))) ||
        ((mv0k > 1n) && (!((c1 & (wmask & need)) === 0n)))))
      ? 8n
      : 0n
  );
  if (((op === 71n) && al_equal(xavI1(ins), 216n))) {
    const r = xavI2(ins);
    const ub = (
      (al_truthy(fixnump(r)) && (r >= 0n) && (r < 16n) && (!((um & xavBitm(r)) === 0n)))
        ? (ubnds.get(r) ?? null)
        : 0n
    );
    return (((ub <= 0n) ? 4n : ((al_wrap((ub - 1n)) > 4n) ? 4n : al_wrap((ub - 1n)))) | mv0bad);
  } else if (((op === 150n) && al_equal(xavI1(ins), 216n))) {
    const iv = xavI2(ins);
    return (((!al_truthy(fixnump(iv))) ? 4n : ((iv <= 1n) ? 0n : ((iv > 4n) ? 4n : iv))) | mv0bad);
  } else if (al_truthy(pubP)) {
    return (chkK | (mv0bad | badNow));
  } else if (((op === 53n) || ((op === 150n) && al_equal(xavI1(ins), 224n) && al_equal(xavI2(ins), 0n)))) {
    return 0n;
  } else {
    return (mv0k | (mv0bad | badNow));
  }
}

/**
 * True when `ins` spills a call-clobbered dead register (mask `c0`) into an aligned frame slot at or below rbp-16,
 * the store xav-amir-update-vkind tags `'clob` in rslots (and xav-amir-clob-dead-err allows).
 */
/** @param {readonly unknown[]} ins @param {bigint} c0 @param {bigint} rsp @param {boolean} framed @param {XaiFpMap} fpm @returns {boolean} */
function xavAmirClobSpillP(ins, c0, rsp, framed, fpm) {
  return (
    (head(ins) === 3n)
      ? (
        al_truthy(framed)
          ? (
            (!(c0 === 0n))
              ? (
                (!((c0 & xavBitm(xavI3(ins))) === 0n))
                  ? (() => {
                    const be = xavFpBaseEa(xavI1(ins), rsp, framed, fpm);
                    return (
                      numberp(be)
                        ? (() => {
                          const roff = al_wrap((al_wrap((be + xavI2(ins))) + 8n));
                          return (al_bool(((roff & 7n) === 0n)) && al_bool((roff <= -16n)));
                        })()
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
  );
}

/**
 * Advance the call-clobber fields of packed slot-13 word `cd` (bits 0..15 dead GPR mask, 16..19 multi-value publication
 * word, bit 20 sticky `'clob`-spill marker) across one non-call instruction while preserving R2-03 bits 21..55 untouched.
 */
/** @param {readonly unknown[]} ins @param {bigint} rsp @param {boolean} framed @param {XaiRslotsMap} rslots @param {XaiFpMap} fpm @param {bigint} cd @param {XaiIntIntMap} ubnds @param {bigint} um @param {bigint} rmask @param {bigint} wmask @returns {bigint} */
function xavAmirClobDeadStep(ins, prevIns, rsp, framed, rslots, fpm, cd, ubnds, um, rmask, wmask) {
  const op = head(ins);
  if ((((cd & 2097151n) === 0n) && (!((op === 71n) || (op === 150n))))) {
    return cd;
  } else {
    const c0 = xavCdDead(cd);
    const spill = al_bool((!((cd & 1048576n) === 0n)));
    const c1 = (
      ((c0 === 0n) && (!(al_truthy(spill) && (op === 2n))))
        ? 0n
        : xavAmirClobDeadMask(ins, prevIns, c0, spill, rsp, framed, rslots, fpm, rmask, wmask)
    );
    const mv0 = xavCdMv(cd);
    const mv1 = (
      ((mv0 === 0n) && (!((op === 71n) || (op === 150n))))
        ? 0n
        : xavAmirMvPubWord(ins, mv0, c1, rsp, framed, fpm, ubnds, um, wmask)
    );
    const sp1 = (
      (al_truthy(spill) ||
        ((!(c0 === 0n)) && al_truthy(xavAmirClobSpillP(ins, c0, rsp, framed, fpm))))
        ? 1048576n
        : 0n
    );
    if (((c1 === c0) && (mv1 === mv0) && (sp1 === (cd & 1048576n)))) {
      return cd;
    } else {
      return xavCdPack(c1, mv1, (sp1 | (cd & 288230376149614592n)));
    }
  }
}

/** True when some 8-byte frame slot from `slot` (8-aligned) below the rbp-relative end `hi` is a `'clob` spill. */
// local
/** @param {XaiRslotsMap} rslots @param {bigint} slot @param {bigint} hi @returns {boolean} */
function xavAmirClobSlotsP(rslots, slot, hi) {
  if ((slot >= hi)) {
    return null;
  } else if (al_eq(xavRsGet(rslots, slot), sym("clob"))) {
    return true;
  } else {
    return xavAmirClobSlotsP(rslots, al_wrap((slot + 8n)), hi);
  }
}

/** True when some 8-byte frame slot overlapping the rbp-relative byte range `[roff, roff + w)` is a `'clob` spill. */
// local
/** @param {XaiRslotsMap} rslots @param {bigint} roff @param {bigint} w @returns {boolean} */
function xavAmirClobRangeP(rslots, roff, w) {
  return xavAmirClobSlotsP(rslots, (roff & -8n), al_wrap((roff + w)));
}

/**
 * While some frame slot may hold a `'clob` spill (state slot 13 bit 20), only an aligned qword `mov` or `movsd` store
 * may touch it: a reload (`2`, which marks its destination dead) or a full 8-byte overwrite (`3`, `142`, `96`). A partial,
 * vector load, wider SIMD, atomic, SIB, `pop` or `rep movs` access, or a load through a frame address of unknown offset,
 * could rebuild the dead value unmarked.
 */
/** @param {readonly unknown[]} ins @param {bigint} mkind @param {bigint} base @param {bigint} disp @param {bigint} width @param {bigint} rsp @param {boolean} framed @param {XaiFpMap} fpm @param {XaiRslotsMap} rslots @returns {string} */
function xavAmirClobSlotErr(ins, mkind, base, disp, width, rsp, framed, fpm, rslots) {
  const op = head(ins);
  if ((!al_truthy(framed))) {
    return "";
  } else if (((mkind === 6n) || (mkind === 7n))) {
    if (((xavFpBaseEa(base, rsp, framed, fpm) === null) &&
      (xavFpBaseEa(((mkind === 6n) ? xavI3(ins) : xavI2(ins)), rsp, framed, fpm) === null))) {
      return "";
    } else {
      return "SIB access through a frame address while a call-clobbered spill is live";
    }
  } else if (((op === 54n) || (op === 55n))) {
    if (((xavFpBaseEa(6n, rsp, framed, fpm) === null) && (xavFpBaseEa(7n, rsp, framed, fpm) === null))) {
      return "";
    } else {
      return "rep movs over the frame while a call-clobbered spill is live";
    }
  } else if (((op === 243n) || (op === 244n))) {
    if ((xavFpBaseEa(7n, rsp, framed, fpm) === null)) {
      return "";
    } else {
      return "rep stos over the frame while a call-clobbered spill is live";
    }
  } else if ((op === 19n)) {
    if (al_truthy(xavAmirClobRangeP(rslots, al_wrap((rsp + 8n)), 8n))) {
      return "pop of a call-clobbered spill slot";
    } else {
      return "";
    }
  } else if (((mkind >= 1n) && (mkind <= 5n))) {
    const be = xavFpBaseEa(base, rsp, framed, fpm);
    if (al_eq(be, sym("raw"))) {
      return "frame access of unknown offset while a call-clobbered spill is live";
    } else if ((!numberp(be))) {
      return "";
    } else {
      const roff = al_wrap((al_wrap((be + disp)) + 8n));
      if ((!(al_truthy(xavAmirClobRangeP(rslots, roff, width))))) {
        return "";
      } else if ((((op === 2n) || (op === 3n) || (op === 142n) || (op === 96n)) &&
        (width === 8n) &&
        ((roff & 7n) === 0n))) {
        return "";
      } else {
        return "partial, vector or atomic access to a call-clobbered spill slot";
      }
    }
  } else {
    return "";
  }
}

/**
 * Reject a dangerous use of a call-clobbered dead register (mask `c0`, state slot 13): a memory access through it, an escape
 * store (an aligned qword frame spill is allowed and tracked as `'clob`), an indirect branch, `rep movs` or `syscall`.
 */
/** @param {readonly unknown[]} ins @param {bigint} mkind @param {bigint} base @param {bigint} rsp @param {boolean} framed @param {XaiFpMap} fpm @param {bigint} c0 @returns {string} */
function xavAmirClobDeadErr(ins, mkind, base, rsp, framed, fpm, c0) {
  if ((c0 === 0n)) {
    return "";
  } else {
    const op = head(ins);
    const esc = xavAmirEscapeSrc(ins);
    const frameSpillP = (
      (op === 3n)
        ? (
          al_truthy(framed)
            ? (() => {
              const be = xavFpBaseEa(xavI1(ins), rsp, framed, fpm);
              return (
                numberp(be)
                  ? (() => {
                    const roff = al_wrap((al_wrap((be + xavI2(ins))) + 8n));
                    return (al_bool(((roff & 7n) === 0n)) && al_bool((roff <= -16n)));
                  })()
                  : null
              );
            })()
            : null
        )
        : null
    );
    if (((mkind >= 1n) && (mkind <= 5n) && (!((c0 & xavBitm(base)) === 0n)))) {
      return ("memory access through call-clobbered register " + xavRegName(base));
    } else if (((mkind === 6n) &&
      ((!((c0 & xavBitm(xavI2(ins))) === 0n)) || (!((c0 & xavBitm(xavI3(ins))) === 0n))))) {
      return "SIB load through call-clobbered register";
    } else if (((mkind === 7n) &&
      ((!((c0 & xavBitm(xavI1(ins))) === 0n)) || (!((c0 & xavBitm(xavI2(ins))) === 0n))))) {
      return "SIB store through call-clobbered register";
    } else if (((esc >= 0n) && (!al_truthy(frameSpillP)) && (!((c0 & xavBitm(esc)) === 0n)))) {
      return ("call-clobbered register " + xavRegName(esc) + " escapes register file");
    } else if ((((op === 54n) || (op === 55n)) && (!((c0 & 194n) === 0n)))) {
      return "rep movs through call-clobbered rcx/rsi/rdi";
    } else if ((((op === 243n) || (op === 244n)) && (!((c0 & 131n) === 0n)))) {
      return "rep stos through call-clobbered rax/rcx/rdi";
    } else if (((op === 53n) && (!((c0 & 1989n) === 0n)))) {
      return "call-clobbered register passed to syscall";
    } else {
      return "";
    }
  }
}

/**
 * Check a rt_tail_guard transfer at `idx` of `imap`: every register its guarded tail callee may read on entry (the
 * callee's live-on-entry mask when the same-block `lea-rip r11` names a user function, rax/rdi/rsi for the rt_b_apply
 * and rt_b_funcall dispatchers, otherwise rax/r10 plus the closure arity proven by a `(2 r clo 12) (10 r K)` check, all
 * six SysV arguments when unproven) must not be a call-clobbered dead register (r11 itself is checked as an argument).
 */
/** @param {XaiAmirSt} st @param {XaiInstVec} imap @param {unknown} rtTbls @param {string} fnName @param {bigint} idx @returns {string} */
function xavAmirTgClobErr(st, imap, rtTbls, fnName, idx) {
  const c0 = xavCdDead(al_at(st, 13n));
  if ((c0 === 0n)) {
    return "";
  } else {
    const tgLbl = xavAmirTgTarget(imap, al_wrap((idx - 1n)), 12n);
    const m = ((al_equal(tgLbl, "rt_b_apply") || al_equal(tgLbl, "rt_b_funcall")) ? 193n : ((stringp(tgLbl) && (!(al_truthy(stringEqAt(tgLbl, 0n, "rt_"))))) ? (1n | xavAmirUserCalleeMask(tgLbl, rtTbls)) : (1025n | xavAmirCloArityMask(imap, al_wrap((idx - 1n)), 11n))));
    const bad = (c0 & (m & 63487n));
    if ((bad === 0n)) {
      return "";
    } else {
      return (fnName + "@" + al_str(idx) + ": call-clobbered register " + xavRegName(xavFirstBitLoop(bad, 0n)) + " forwarded through rt_tail_guard to " + (stringp(tgLbl) ? tgLbl : "<dynamic>"));
    }
  }
}

/**
 * Reject R2-03 address-derived or raw allocation pointers (`amask`, `aux.untag`, `cd.adr`) across interprocedural
 * transfers (`ret`, direct user calls/tail-jumps, indirect `call-r`/`jmp-r`, and closure/tail-guard dispatchers).
 */
/** @param {readonly unknown[]} ins @param {bigint} op @param {XaiAmirSt} st @param {XaiInstVec} imap @param {boolean} jtl @param {unknown} rtTbls @param {string} fnName @param {bigint} idx @returns {string} */
function xavAmirTransferAdrErr(ins, op, st, imap, jtl, rtTbls, fnName, idx) {
  if ((!((op === 21n) ||
    (op === 9n) ||
    (op === 59n) ||
    ((op === 60n) && (!al_truthy(jtl))) ||
    ((op >= 5n) && (op <= 8n))))) {
    return "";
  } else {
    const adrM = xavAmirTransferAdrMask(st);
    if (((adrM & 4095n) === 0n)) {
      return "";
    } else if ((op === 21n)) {
      const mvk = (xavCdMv(al_at(st, 13n)) & 7n);
      const e0 = (
        al_truthy(xavStrEndsWithP(fnName, "$f64"))
          ? ""
          : xavAmirAdrMaskErr(1n, adrM, "<return>", fnName, idx)
      );
      if (((!(al_equal(e0, ""))) || (mvk < 2n))) {
        return e0;
      } else {
        return xavAmirAdrMaskErr(xavAmirMvNeedMask(mvk), adrM, "<mv-return>", fnName, idx);
      }
    } else if (((op === 59n) || (op === 60n))) {
      if (al_truthy(fixnump(xavI1(ins)))) {
        const treg = xavI1(ins);
        const tb = xavBitm(treg);
        const elblP = al_bool((!((al_map_get_or(al_at(st, 10n), 37n, 0n) & tb) === 0n)));
        const am = (xavAmirCloArityMask(imap, al_wrap((idx - 1n)), treg) & (tb ^ -1n));
        const m = (al_truthy(elblP) ? am : (am | tb));
        return xavAmirAdrMaskErr(m, adrM, null, fnName, idx);
      } else {
        return "";
      }
    } else {
      const tgt = (((op === 5n) || (op === 6n)) ? xavI2(ins) : xavI1(ins));
      if ((!stringp(tgt))) {
        return "";
      } else if ((!(al_truthy(stringEqAt(tgt, 0n, "rt_"))))) {
        return xavAmirAdrMaskErr(xavAmirUserCalleeMask(tgt, rtTbls), adrM, tgt, fnName, idx);
      } else if (al_equal(tgt, "rt_call_clo")) {
        return xavAmirAdrMaskErr((al_truthy(xavAmirStagedCntPosP(st, 6n)) ? 192n : 196n), adrM, tgt, fnName, idx);
      } else if (al_equal(tgt, "rt_call_clo_vec")) {
        return xavAmirAdrMaskErr(1220n, adrM, tgt, fnName, idx);
      } else if (al_equal(tgt, "rt_alloc_clo")) {
        return xavAmirAdrMaskErr(198n, adrM, tgt, fnName, idx);
      } else if (al_equal(tgt, "rt_tail_guard_chk")) {
        return xavAmirAdrMaskErr(2049n, adrM, tgt, fnName, idx);
      } else if (al_equal(tgt, "rt_tail_guard")) {
        const tgLbl = xavAmirTgTarget(imap, al_wrap((idx - 1n)), 12n);
        const m = ((al_equal(tgLbl, "rt_b_apply") || al_equal(tgLbl, "rt_b_funcall")) ? 193n : ((stringp(tgLbl) && (!(al_truthy(stringEqAt(tgLbl, 0n, "rt_"))))) ? (1n | xavAmirUserCalleeMask(tgLbl, rtTbls)) : (1025n | xavAmirCloArityMask(imap, al_wrap((idx - 1n)), 11n))));
        return xavAmirAdrMaskErr((2049n | (m & 63487n)), adrM, (stringp(tgLbl) ? tgLbl : tgt), fnName, idx);
      } else {
        return "";
      }
    }
  }
}

/** True when bit `r` of the 16-bit mask at bit offset `sh` of the packed CFI word `w` is set. */
/** @param {bigint} w @param {bigint} sh @param {bigint} r @returns {boolean} */
function xavCfiHasP(w, sh, r) {
  return (
    al_bool((r >= 0n)) &&
    (al_bool((r < 16n)) && al_bool((!(((w >> (sh & 63n)) & xavBit(r)) === 0n))))
  );
}

/** `cfa` word `a` with GPR `d` re-marked: forged `f`, static-derived `s`, exact user entry address `e`. */
/** @param {bigint} a @param {bigint} d @param {boolean} f @param {boolean} s @param {boolean} e @returns {bigint} */
function xavCfaPut(a, d, f, s, e) {
  const bt = xavBit(d);
  const clr = (a & ((bt | (al_wrap((bt << 16n)) | al_wrap((bt << 32n)))) ^ -1n));
  return (clr | ((al_truthy(f) ? bt : 0n) | ((al_truthy(s) ? al_wrap((bt << 16n)) : 0n) | (al_truthy(e) ? al_wrap((bt << 32n)) : 0n))));
}

/**
 * `cfb` word `b` with GPR `d` re-marked: guarded closure `g`, closure code word `w`, current fuel `fl`, current fuel
 * minus a positive immediate `fd` (rax..r11 only).
 */
/** @param {bigint} b @param {bigint} d @param {boolean} g @param {boolean} w @param {boolean} fl @param {boolean} fd @returns {bigint} */
function xavCfbPut(b, d, g, w, fl, fd) {
  const bt = xavBit(d);
  const bd = ((d < 12n) ? al_wrap((bt << 48n)) : 0n);
  const clr = (b & ((bt | (al_wrap((bt << 16n)) | (al_wrap((bt << 32n)) | bd))) ^ -1n));
  return (clr | ((al_truthy(g) ? bt : 0n) | ((al_truthy(w) ? al_wrap((bt << 16n)) : 0n) | ((al_truthy(fl) ? al_wrap((bt << 32n)) : 0n) | ((al_truthy(fd) && (d < 12n)) ? bd : 0n)))));
}

/** F/S bits (1 forged, 2 static-derived) of the memory word at key `k` of map `m`: 3 for the fail-closed 'all. */
/** @param {bigint} k @returns {bigint} */
function xavCfmGet(m, k) {
  if ((m === null)) {
    return 0n;
  } else if (al_eq(m, sym("all"))) {
    return 3n;
  } else {
    return al_map_get_or(m, k, 0n);
  }
}

/** Memory map `m` with the word at key `k` set to F/S bits `v`, removed when 0; 'all stays 'all. */
/** @param {bigint} k @param {bigint} v */
function xavCfmPut(m, k, v) {
  if (al_eq(m, sym("all"))) {
    return m;
  } else if ((v === 0n)) {
    if ((m === null)) {
      return m;
    } else if ((!m.has(k))) {
      return m;
    } else if ((al_len(m) === 1n)) {
      return null;
    } else {
      return mapDel(m, k);
    }
  } else if ((m === null)) {
    return mapPut(new Map(), k, v);
  } else if ((al_map_get_or(m, k, 0n) === v)) {
    return m;
  } else {
    return mapPut(m, k, v);
  }
}

/** Memory map `m` with every aligned word from key `k` (8-aligned) below `end` marked forged. */
// local
/** @param {bigint} k @param {bigint} end */
function xavCfmTaintLoop(m, k, end) {
  if ((k >= end)) {
    return m;
  } else {
    return xavCfmTaintLoop(xavCfmPut(m, k, ((xavCfmGet(m, k) & 3n) | 1n)), al_wrap((k + 8n)), end);
  }
}

/**
 * Join of two memory maps at a CFG merge: the union of their words, each with the union of its F/S bits; `a`
 * itself when it already covers `b`.
 */
function xavCfmMerge(a, b) {
  if (al_eq(a, b)) {
    return a;
  } else if ((al_eq(a, sym("all")) || al_eq(b, sym("all")))) {
    return sym("all");
  } else if ((b === null)) {
    return xavCfmDropG(a, mapKeys(a), a);
  } else if ((a === null)) {
    return xavCfmDropG(b, mapKeys(b), b);
  } else {
    const res = xavCfmMergeLoop(mapKeys(a), a, b, xavCfmMergeLoop(mapKeys(b), b, a, a));
    if ((al_len(res) === 0n)) {
      return null;
    } else {
      return res;
    }
  }
}

/**
 * Fold the words of keys `ks` of map `b` into `acc` (xav-cfm-merge against the other side `o`): F/S bits unite and
 * the guarded-closure bit 4 survives only where both sides carry it.
 */
// local
/** @param {readonly unknown[]} ks */
function xavCfmMergeLoop(ks, b, o, acc) {
  if ((ks === null)) {
    return acc;
  } else {
    const k = head(ks);
    const old = al_map_get_or(acc, k, 0n);
    const vb = (b.get(k) ?? null);
    const v = (((old | vb) & 3n) | ((vb & al_map_get_or(o, k, 0n)) & 4n));
    return xavCfmMergeLoop(tail(ks), b, o, ((v === old) ? acc : ((v === 0n) ? mapDel(acc, k) : mapPut(acc, k, v))));
  }
}

/**
 * Map `m` without the guarded-closure bit 4 on keys `ks` (a merge with a side that marks nothing), `m0` itself when
 * none carried it.
 */
// local
/** @param {readonly unknown[]} ks */
function xavCfmDropG(m0, ks, m) {
  if ((ks === null)) {
    if ((al_len(m) === 0n)) {
      return null;
    } else {
      return m;
    }
  } else {
    const v = (m.get(head(ks)) ?? null);
    return xavCfmDropG(m0, tail(ks), (((v & 4n) === 0n) ? m : ((v === 4n) ? mapDel(m, head(ks)) : mapPut(m, head(ks), (v & 3n)))));
  }
}

/** True when the memory maps `a` and `b` mark the same words with the same bits. */
/** @returns {boolean} */
function xavCfmEqP(a, b) {
  if (al_eq(a, b)) {
    return true;
  } else if (((a === null) || (b === null) || al_eq(a, sym("all")) || al_eq(b, sym("all")))) {
    return null;
  } else if ((!(al_len(a) === al_len(b)))) {
    return null;
  } else {
    return xavCfmEqLoop(mapKeys(a), a, b);
  }
}

/** True when every key of `ks` maps to the same bits in `a` and `b`. */
// local
/** @param {readonly unknown[]} ks @returns {boolean} */
function xavCfmEqLoop(ks, a, b) {
  if ((ks === null)) {
    return true;
  } else if ((!((a.get(head(ks)) ?? null) === al_map_get_or(b, head(ks), -1n)))) {
    return null;
  } else {
    return xavCfmEqLoop(tail(ks), a, b);
  }
}

/**
 * State `st` with CFI words `a`, `b`, memory map `m` and environment word `e` (slots 14..17), `st` itself when they
 * are unchanged.
 */
/** @param {XaiAmirSt} st @param {bigint} a @param {bigint} b @param {bigint} e @returns {XaiAmirSt} */
function xavAmirStCfie(st, a, b, m, e) {
  if (((al_at(st, 14n) === a) &&
    (al_at(st, 15n) === b) &&
    al_eq(al_at(st, 16n), m) &&
    (al_at(st, 17n) === e))) {
    return st;
  } else {
    return [
      al_at(st, 0n),
      al_at(st, 1n),
      al_at(st, 2n),
      al_at(st, 3n),
      al_at(st, 4n),
      al_at(st, 5n),
      al_at(st, 6n),
      al_at(st, 7n),
      al_at(st, 8n),
      al_at(st, 9n),
      al_at(st, 10n),
      al_at(st, 11n),
      al_at(st, 12n),
      al_at(st, 13n),
      a,
      b,
      m,
      e
    ];
  }
}

/**
 * State `st` with CFI words `a`, `b` and memory map `m` (slots 14..16) and its environment word kept, minus every WR
 * code word `b` no longer marks W (WR is a subset of W).
 */
/** @param {XaiAmirSt} st @param {bigint} a @param {bigint} b @returns {XaiAmirSt} */
function xavAmirStCfi(st, a, b, m) {
  return xavAmirStCfie(st, a, b, m, (al_at(st, 17n) & (4294967296n | (65535n | (b & 4294901760n)))));
}

/** True when environment word `e` (slot 17) carries EN: r10 is still the very closure the function was entered with. */
/** @param {bigint} e @returns {boolean} */
function xavCfeEnP(e) {
  return al_bool((!((e & 4294967296n) === 0n)));
}

/** State `dst` carrying the CFI slots of `src`. */
/** @param {XaiAmirSt} dst @param {XaiAmirSt} src @returns {XaiAmirSt} */
function xavAmirStCfiOf(dst, src) {
  return xavAmirStCfie(dst, al_at(src, 14n), al_at(src, 15n), al_at(src, 16n), al_at(src, 17n));
}

/**
 * CFI slots joined at a CFG merge of `old` and `new`: (values cfa cfb cfm cfe), F and S by union, the rest by
 * intersection.
 */
/** @param {XaiAmirSt} old @param {XaiAmirSt} new_ */
function xavAmirCfiJoin(old, new_) {
  const a1 = al_at(old, 14n);
  const a2 = al_at(new_, 14n);
  return [(((a1 | a2) & 4294967295n) | ((a1 & a2) & al_wrap((65535n << 32n)))), (al_at(old, 15n) & al_at(new_, 15n)), xavCfmMerge(al_at(old, 16n), al_at(new_, 16n)), (al_at(old, 17n) & al_at(new_, 17n))];
}

/**
 * True when GPR `r` of state `st` may hold a real closure if its low 3 bits are the tag 4: not forged, a value kind
 * (tagged or any), no fresh allocation and no frame, thread-context, local code label or label address provenance.
 */
/** @param {XaiAmirSt} st @param {bigint} r @returns {boolean} */
function xavAmirCfiEligP(st, r) {
  const fpm = al_at(st, 10n);
  const k = xavVkGet(al_at(st, 5n), r);
  return (
    al_bool((r >= 0n)) &&
    (
      al_bool((r < 16n)) &&
      (
        al_bool((!(r === 4n))) &&
        (
          al_bool((!(r === 5n))) &&
          (
            al_bool((!(r === 12n))) &&
            (
              al_bool((!(r === 13n))) &&
              (
                al_bool((!(al_truthy(xavCfiHasP(al_at(st, 14n), 0n, r))))) &&
                (
                  (al_bool((k === 1n)) || al_bool((k === 3n))) &&
                  (
                    al_bool(((al_at(st, 3n) & xavBit(r)) === 0n)) &&
                    (
                      al_bool((al_len(fpm) === 0n)) ||
                      (
                        al_bool((!fpm.has(r))) &&
                        (
                          al_bool((!(fpm.has(al_wrap((r + 16n)))))) &&
                          al_bool((((al_map_get_or(fpm, 36n, 0n) | al_map_get_or(fpm, 37n, 0n)) & xavBit(r)) === 0n))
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
 * Memory-map key of the word at `[base+disp]` in state `st`: its entry-rsp-relative frame address, 2^40 plus its
 * thread-context offset through the exact TC base, or nil (heap or other untracked memory, or an unknown offset).
 */
/** @param {XaiAmirSt} st @param {bigint} base */
function xavAmirCfiMemKey(st, base, disp) {
  const fpm = al_at(st, 10n);
  const be = xavFpBaseEa(base, al_at(st, 0n), xavFlagPm(al_at(st, 2n), 1n), fpm);
  const p = xavFpmTcProv(fpm, base);
  if ((!(numberp(disp) && (disp >= -1000000000n) && (disp <= 1000000000n)))) {
    return null;
  } else if (numberp(be)) {
    return al_wrap((be + disp));
  } else if ((pairp(p) && al_eq(head(p), sym("tcb")) && numberp(tail(p)))) {
    return al_wrap((1099511627776n + al_wrap((tail(p) + disp))));
  } else {
    return null;
  }
}

/**
 * F/S bits of the qword a load of `[base+disp]` reads in state `st`: an aligned frame word or a thread-context value
 * word its memory-map bits (every raw TC word, the fuel included, is forged), a frame or TC address of unknown offset
 * forged, a word read through a static-data-derived base forged (string bytes and constant pools are no values), and
 * any other heap word clean (the memory-trust boundary: words stored to the heap are not tracked).
 */
/** @param {XaiAmirSt} st @param {bigint} base @returns {bigint} */
function xavAmirCfiLoadBits(st, base, disp) {
  const fpm = al_at(st, 10n);
  const be = xavFpBaseEa(base, al_at(st, 0n), xavFlagPm(al_at(st, 2n), 1n), fpm);
  const p = xavFpmTcProv(fpm, base);
  if ((!(numberp(disp) && (disp >= -1000000000n) && (disp <= 1000000000n)))) {
    return 1n;
  } else if (numberp(be)) {
    const ea = al_wrap((be + disp));
    if (((ea & 7n) === 0n)) {
      return xavCfmGet(al_at(st, 16n), ea);
    } else {
      return 1n;
    }
  } else if ((!(be === null))) {
    return 1n;
  } else if ((!(p === null))) {
    if ((pairp(p) &&
      al_eq(head(p), sym("tcb")) &&
      numberp(tail(p)) &&
      al_truthy(xavTcValueOffP(al_wrap((tail(p) + disp)))))) {
      return xavCfmGet(al_at(st, 16n), al_wrap((1099511627776n + al_wrap((tail(p) + disp)))));
    } else {
      return 1n;
    }
  } else if (al_truthy(xavCfiHasP(al_at(st, 14n), 16n, base))) {
    return 1n;
  } else {
    return 0n;
  }
}

/**
 * True when a qword SIB load `[base + idx*k]` in state `st` may read a forged word: a frame or thread-context base or
 * index (those words are tracked only at exact offsets), or a static-data or constant-derived base (string bytes,
 * constant pools, absolute addresses); the index is an offset, so a constant index into a value stays clean.
 */
// local
/** @param {XaiAmirSt} st @param {bigint} base @param {bigint} idx @returns {boolean} */
function xavAmirCfiSibForgedP(st, base, idx) {
  const fpm = al_at(st, 10n);
  const rsp = al_at(st, 0n);
  const framed = xavFlagPm(al_at(st, 2n), 1n);
  return (
    (!(xavFpBaseEa(base, rsp, framed, fpm) === null))
      ? true
      : (
        (!(xavFpBaseEa(idx, rsp, framed, fpm) === null))
          ? true
          : (
            (!(xavFpmTcProv(fpm, base) === null))
              ? true
              : ((!(xavFpmTcProv(fpm, idx) === null)) ? true : xavCfiHasP(al_at(st, 14n), 16n, base))
          )
      )
  );
}

/** F/S bits a qword store records for source GPR `r` in `cfa` word `a`. */
// local
/** @param {bigint} a @param {bigint} r @returns {bigint} */
function xavCfiSrcBits(a, r) {
  return ((al_truthy(xavCfiHasP(a, 0n, r)) ? 1n : 0n) | (al_truthy(xavCfiHasP(a, 16n, r)) ? 2n : 0n));
}

/**
 * F/S bits a qword store records for an immediate: forged (1) when its low 3 bits are the closure tag 4, and
 * static-derived (2) when it may be an absolute mapped address (>= 64 KiB, xav-cfi-abs-imm-p).
 */
// local
/** @returns {bigint} */
function xavCfiImmBits(imm) {
  return (((numberp(imm) && (!f64p(imm)) && al_equal(al_mod(imm, 8n), 4n)) ? 1n : 0n) | (al_truthy(xavCfiAbsImmP(imm)) ? 2n : 0n));
}

/**
 * True when immediate `imm` may be an absolute address of mapped memory: at least 64 KiB (Linux never maps the pages
 * below mmap_min_addr, so nil, small fixnums and other small constants that merge with pointers stay clean).
 */
// local
/** @returns {boolean} */
function xavCfiAbsImmP(imm) {
  return (numberp(imm) && (al_bool((!f64p(imm))) && al_bool((imm >= 65536n))));
}

/**
 * Memory map `m` after a store of `w` bytes at key `k` (nil: untracked memory) whose qword F/S bits are `v` (-1 for
 * a partial, XMM or atomic store): an aligned qword records `v`, anything else marks every touched word forged.
 */
// local
/** @param {bigint} w @param {bigint} v */
function xavCfmStore(m, k, w, v) {
  if ((k === null)) {
    return m;
  } else if (((w === 8n) && (v >= 0n) && ((k & 7n) === 0n))) {
    return xavCfmPut(m, k, v);
  } else {
    return xavCfmTaintLoop(m, (k & -8n), al_wrap((k + w)));
  }
}

/**
 * Memory map after `ins` in state `st` (`a` its pre-state `cfa` word): every store into a tracked frame or
 * thread-context word (push, mov, immediate, partial, XMM, atomic, direct gs:) updates it (xav-cfm-store).
 */
/** @param {readonly unknown[]} ins @param {XaiAmirSt} st @param {bigint} a */
function xavAmirCfiStoreMap(ins, st, a) {
  const op = head(ins);
  const m = al_at(st, 16n);
  switch (op) {
    case 18n:
    {
      return xavCfmStore(m, al_wrap((al_at(st, 0n) - 8n)), 8n, xavCfiSrcBits(a, xavI1(ins)));
    }
    case 20n:
    {
      return xavCfmStore(m, al_wrap((al_at(st, 0n) - 8n)), 8n, xavCfiImmBits(xavI1(ins)));
    }
    case 3n:
    {
      const k = xavAmirCfiMemKey(st, xavI1(ins), xavI2(ins));
      const r = xavI3(ins);
      const sb = xavCfiSrcBits(a, r);
      const gbit = (
        (numberp(k) &&
          (k < 0n) &&
          (al_wrap((k + 8n)) <= -16n) &&
          al_truthy(xavFlagPm(al_at(st, 2n), 1n)) &&
          ((sb & 1n) === 0n) &&
          al_truthy(xavCfiHasP(al_at(st, 15n), 0n, r)))
          ? 4n
          : 0n
      );
      return xavCfmStore(m, k, 8n, (sb | gbit));
    }
    case 142n:
    {
      return xavCfmStore(m, xavAmirCfiMemKey(st, xavI1(ins), xavI2(ins)), 8n, xavCfiImmBits(xavI3(ins)));
    }
    case 73n:
    {
      return xavCfmStore(m, xavAmirCfiMemKey(st, xavI1(ins), xavI2(ins)), 8n, xavCfiSrcBits(a, xavI3(ins)));
    }
    case 71n:
    case 150n:
    {
      const off = xavI1(ins);
      if ((!(numberp(off) && (off >= -1000000000n) && (off <= 1000000000n)))) {
        return m;
      } else {
        return xavCfmStore(m, al_wrap((1099511627776n + off)), 8n, ((op === 71n) ? xavCfiSrcBits(a, xavI2(ins)) : xavCfiImmBits(xavI2(ins))));
      }
    }
    case 39n:
    case 136n:
    case 144n:
    case 72n:
    case 74n:
    case 96n:
    case 98n:
    case 107n:
    case 115n:
    case 122n:
    case 128n:
    case 151n:
    {
      const w = (() => {
        switch (op) {
          case 39n:
          {
            return 1n;
          }
          case 144n:
          {
            return 2n;
          }
          case 136n:
          case 115n:
          {
            return 4n;
          }
          case 72n:
          case 74n:
          case 96n:
          {
            return 8n;
          }
          case 98n:
          case 151n:
          {
            return 16n;
          }
          default:
          {
            return 32n;
          }
        }
      })();
      return xavCfmStore(m, xavAmirCfiMemKey(st, xavI1(ins), xavI2(ins)), w, -1n);
    }
    default:
    {
      return m;
    }
  }
}

/**
 * True when lea-rip label `lbl` is the exact entry of a user function (`xfn_*` / `xfn:*`, bare or behind an object
 * prefix), never a local block label of the current function (xav-amir-code-ref-p) or a runtime routine.
 */
// local
/** @param {XaiStrIntMap} l2b @returns {boolean} */
function xavAmirCfiEntryLblP(lbl, l2b) {
  return (
    stringp(lbl)
      ? (
        al_truthy(al_or(xavAmirUserNsP(lbl, "xfn_"), () => xavAmirUserNsP(lbl, "xfn:")))
          ? al_bool((!(al_truthy(xavAmirCodeRefP(lbl, l2b)))))
          : null
      )
      : null
  );
}

/**
 * `(values cfa cfb)` for GPR destination `d` of a load (or the old memory word of xadd / xchg / cmpxchg) of
 * `[base+disp]` in state `st` over defaults `a0`/`b0`: the code word `[c+4]` of a guarded closure `c` (W, forged: a
 * code address is no value), otherwise the word's F/S bits (xav-amir-cfi-load-bits) unless `fx` proves a fixnum, and a
 * guarded closure (G) from a frame word a closure guard marked (memory-map bit 4) that reloads as a value (`dvk`, the
 * destination's value kind after the step: a slot left unscanned across a GC call reloads raw).
 */
// local
/** @param {XaiAmirSt} st @param {bigint} a0 @param {bigint} b0 @param {bigint} d @param {bigint} base @param {boolean} fx_2 @param {bigint} ext @param {bigint} dvk */
function xavAmirCfiLoadDst(st, a0, b0, d, base, disp, fx_2, ext, dvk) {
  const cw = (al_equal(disp, 4n) ? ((ext < 0n) ? xavCfiHasP(al_at(st, 15n), 0n, base) : null) : null);
  const bits = (((ext < 0n) ? 0n : ext) | xavAmirCfiLoadBits(st, base, disp));
  const g = (
    al_bool((ext < 0n)) &&
    (
      al_bool((!al_truthy(cw))) &&
      (al_bool(((bits & 5n) === 4n)) && (al_bool((dvk === 1n)) || al_bool((dvk === 3n))))
    )
  );
  return [xavCfaPut(a0, d, (al_truthy(cw) ? cw : (al_bool((!al_truthy(fx_2))) && al_bool((!((bits & 1n) === 0n))))), al_bool((!((bits & 2n) === 0n))), null), xavCfbPut(b0, d, g, cw, null, null)];
}

/**
 * `(values cfa cfb)` after non-call `ins` (state `st` before it; `fxp` and `nvk` the fixnum mask and value kinds after
 * the step, `rmask`/`wmask` its GPR read and write masks): every written GPR loses its G/W/E/FL/FD marks and becomes
 * forged unless `fxp` proves it a fixnum, and static-derived when it read a static-derived GPR; copies, cmov, loads,
 * constants (static-derived when they may be an absolute address, xav-cfi-abs-imm-p), lea-sib (static-derived through
 * its base only), rip-relative value loads, static-object and allocation tags and the fuel tick refine that.
 */
/** @param {readonly unknown[]} ins @param {XaiAmirSt} st @param {bigint} fxp @param {bigint} nvk @param {bigint} rmask @param {bigint} wmask @param {XaiStrIntMap} l2b @param {XaiStrSet} codeLbls */
function xavAmirCfiRegs(ins, prevIns, st, fxp, nvk, rmask, wmask, l2b, codeLbls) {
  const op = head(ins);
  const a = al_at(st, 14n);
  const b = al_at(st, 15n);
  const wm3 = (wmask | (al_wrap((wmask << 16n)) | al_wrap((wmask << 32n))));
  const sdef = ((((a >> 16n) & rmask) === 0n) ? 0n : wmask);
  const a0 = ((a & (wm3 ^ -1n)) | ((wmask & (fxp ^ -1n)) | al_wrap((sdef << 16n))));
  const b0 = (b & ((wm3 | al_wrap(((wmask & 4095n) << 48n))) ^ -1n));
  const d = (((op === 76n) || (op === 140n)) ? xavI2(ins) : xavI1(ins));
  const dfx = (
    al_truthy(fixnump(d))
      ? (
        al_bool((d >= 0n)) &&
        (al_bool((d < 16n)) && al_bool((!((fxp & al_wrap((1n << (d & 63n)))) === 0n))))
      )
      : null
  );
  switch (op) {
    case 1n:
    {
      const s = xavI2(ins);
      return [xavCfaPut(a0, d, xavCfiHasP(a, 0n, s), xavCfiHasP(a, 16n, s), xavCfiHasP(a, 32n, s)), xavCfbPut(b0, d, xavCfiHasP(b, 0n, s), xavCfiHasP(b, 16n, s), xavCfiHasP(b, 32n, s), xavCfiHasP(b, 48n, s))];
    }
    case 76n:
    {
      const s = xavI3(ins);
      return [xavCfaPut(a0, d, al_or(xavCfiHasP(a, 0n, d), () => xavCfiHasP(a, 0n, s)), al_or(xavCfiHasP(a, 16n, d), () => xavCfiHasP(a, 16n, s)), (al_truthy(xavCfiHasP(a, 32n, d)) ? xavCfiHasP(a, 32n, s) : null)), xavCfbPut(b0, d, (al_truthy(xavCfiHasP(b, 0n, d)) ? xavCfiHasP(b, 0n, s) : null), (al_truthy(xavCfiHasP(b, 16n, d)) ? xavCfiHasP(b, 16n, s) : null), (al_truthy(xavCfiHasP(b, 32n, d)) ? xavCfiHasP(b, 32n, s) : null), (al_truthy(xavCfiHasP(b, 48n, d)) ? xavCfiHasP(b, 48n, s) : null))];
    }
    case 2n:
    {
      return xavAmirCfiLoadDst(st, a0, b0, d, xavI2(ins), xavI3(ins), dfx, -1n, xavVkGet(nvk, d));
    }
    case 44n:
    case 187n:
    {
      return [xavCfaPut(a0, d, ((!al_truthy(dfx)) ? xavAmirCfiSibForgedP(st, xavI2(ins), xavI3(ins)) : null), null, null), b0];
    }
    case 72n:
    case 73n:
    {
      return xavAmirCfiLoadDst(st, a0, b0, xavI3(ins), xavI1(ins), xavI2(ins), null, 0n, 0n);
    }
    case 74n:
    {
      return xavAmirCfiLoadDst(st, a0, b0, 0n, xavI1(ins), xavI2(ins), null, xavCfiSrcBits(a, 0n), 0n);
    }
    case 19n:
    {
      const bits = xavCfmGet(al_at(st, 16n), al_at(st, 0n));
      return [xavCfaPut(a0, d, (al_bool((!al_truthy(dfx))) && al_bool((!((bits & 1n) === 0n)))), al_bool((!((bits & 2n) === 0n))), null), b0];
    }
    case 70n:
    {
      const off = xavI2(ins);
      const bits = (
        (numberp(off) && al_truthy(xavTcValueOffP(off)))
          ? xavCfmGet(al_at(st, 16n), al_wrap((1099511627776n + off)))
          : 1n
      );
      return [xavCfaPut(a0, d, al_bool((!((bits & 1n) === 0n))), al_bool((!((bits & 2n) === 0n))), null), xavCfbPut(b0, d, null, null, al_equal(off, 328n), null)];
    }
    case 4n:
    {
      return [xavCfaPut(a0, d, al_bool((!((xavCfiImmBits(xavI2(ins)) & 1n) === 0n))), xavCfiAbsImmP(xavI2(ins)), null), b0];
    }
    case 148n:
    {
      return [xavCfaPut(a0, d, al_bool((!al_truthy(dfx))), xavCfiHasP(a, 16n, xavI2(ins)), null), b0];
    }
    case 16n:
    {
      return [xavCfaPut(a0, d, al_bool((!(al_truthy(xavAmirRripValLblP(xavI2(ins), codeLbls))))), null, null), b0];
    }
    case 15n:
    {
      return [xavCfaPut(a0, d, true, xavAmirStaticObjLblP(xavI2(ins), codeLbls), xavAmirCfiEntryLblP(xavI2(ins), l2b)), b0];
    }
    case 11n:
    case 14n:
    {
      return [xavAmirCfiTagA(ins, prevIns, st, a, a0, dfx, codeLbls), xavAmirCfiTickB(ins, b, b0)];
    }
    case 12n:
    {
      return [a0, xavAmirCfiTickB(ins, b, b0)];
    }
    case 24n:
    case 27n:
    case 163n:
    {
      return [(al_equal(d, xavI2(ins)) ? xavCfaPut(a0, d, null, null, null) : a0), b0];
    }
    case 71n:
    {
      if (al_equal(xavI1(ins), 328n)) {
        return [a0, ((b & 4294967295n) | al_wrap((xavBit(xavI2(ins)) << 32n)))];
      } else {
        return [a0, b0];
      }
    }
    default:
    {
      return [a0, b0];
    }
  }
}

/**
 * `cfa` word after `add d, imm` (11) or `lea d, [base+disp]` (14) over default `a0`: the static-object tag right
 * after its lea-rip (xav-amir-static-tag-p) is a static value (clean, static-derived), an allocation tag of a fresh
 * nursery object is a clean value unless it is the closure tag 4 (AIR never builds a closure inline), and
 * `lea d, [s+0]` copies s's F/S/E bits.
 */
// local
/** @param {readonly unknown[]} ins @param {XaiAmirSt} st @param {bigint} a @param {bigint} a0 @param {boolean} dfx @param {XaiStrSet} codeLbls @returns {bigint} */
function xavAmirCfiTagA(ins, prevIns, st, a, a0, dfx, codeLbls) {
  const op = head(ins);
  const d = xavI1(ins);
  const base = ((op === 11n) ? d : xavI2(ins));
  const k = ((op === 11n) ? xavI2(ins) : xavI3(ins));
  if ((!numberp(k))) {
    return a0;
  } else if (al_truthy(xavAmirStaticTagP(prevIns, base, k, codeLbls))) {
    return xavCfaPut(a0, d, null, true, null);
  } else if (((!((al_at(st, 3n) & xavBit(base)) === 0n)) && (k >= 1n) && (k <= 6n))) {
    return xavCfaPut(a0, d, al_bool((k === 4n)), null, null);
  } else if (((op === 14n) && al_equal(k, 0n))) {
    return xavCfaPut(a0, d, ((!al_truthy(dfx)) ? xavCfiHasP(a, 0n, base) : null), xavCfiHasP(a, 16n, base), xavCfiHasP(a, 32n, base));
  } else {
    return a0;
  }
}

/**
 * `cfb` word after `sub d, imm` (12) over default `b0`: the sandbox fuel tick makes `d` a decremented fuel copy (FD)
 * when it held the current fuel (FL, never an earlier decrement: one tick, one subtraction) and `imm` is a positive
 * i32.
 */
// local
/** @param {readonly unknown[]} ins @param {bigint} b @param {bigint} b0 @returns {bigint} */
function xavAmirCfiTickB(ins, b, b0) {
  const d = xavI1(ins);
  const k = xavI2(ins);
  if (((head(ins) === 12n) &&
    numberp(k) &&
    (!f64p(k)) &&
    (k >= 1n) &&
    (k <= 2147483647n) &&
    al_truthy(xavCfiHasP(b, 32n, d)))) {
    return xavCfbPut(b0, d, null, null, null, true);
  } else {
    return b0;
  }
}

/**
 * `(values cfa cfb)` after call `ins` (9 / 59) from state `st`: the caller-saved GPRs (rax, rcx, rdx, rsi, rdi,
 * r8..r11) lose every mark and become forged except the return registers (rax, and rdx/rcx/r8 after a user call that
 * may return several values), rt_tail_guard_chk passes rax through, and no fuel copy survives (the callee ticks it).
 */
/** @param {readonly unknown[]} ins @param {XaiAmirSt} st */
function xavAmirCfiCall(ins, st) {
  const a = al_at(st, 14n);
  const tgt = ((head(ins) === 9n) ? xavI1(ins) : null);
  const tgc = al_equal(tgt, "rt_tail_guard_chk");
  const wrs = al_equal(tgt, "rt_x64_wr_slow");
  const res = (((al_truthy(tgc) || al_truthy(wrs) || (xavAmirVecScratchSize(tgt) > 0n)) ? 0n : 1n) | (
    (al_truthy(xavMvUserCallP(tgt)) &&
      (!(al_equal(tgt, "rt_b_funcall"))) &&
      (!(stringp(tgt) && al_truthy(xavStrEndsWithP(tgt, "$f64")))))
      ? 262n
      : 0n
  ));
  const c = (al_truthy(wrs) ? 3072n : (al_truthy(tgc) ? 4038n : 4039n));
  const c3 = (c | (al_wrap((c << 16n)) | al_wrap((c << 32n))));
  return [((a & (c3 ^ -1n)) | (c & (res ^ -1n))), ((al_at(st, 15n) & 4294967295n) & ((c | al_wrap((c << 16n))) ^ -1n))];
}

/**
 * Drop bit 4 (`G`) from every `cfm` word outside the live GC-scanned root window `[ea = -8*(nslots+2), -24]` across a
 * call: unscanned frame slots are not updated by a moving GC, so a closure pointer in them may be stale after a call.
 */
// local
/** @param {boolean} framed @param {bigint} nslots */
function xavCfmCallDropG(m, framed, nslots) {
  if (((m === null) || al_eq(m, sym("all")))) {
    return m;
  } else if (((!al_truthy(framed)) || (nslots <= 0n))) {
    return xavCfmDropG(m, mapKeys(m), m);
  } else {
    const lo = al_wrap((-8n * al_wrap((nslots + 2n))));
    const res = al_map_fold(((acc, k, v) => {
      if ((((v & 4n) === 0n) || ((k >= lo) && (k <= -24n)))) {
        return acc;
      } else if ((v === 4n)) {
        return mapDel(acc, k);
      } else {
        return mapPut(acc, k, (v & 3n));
      }
    }), m, m);
    if ((al_len(res) === 0n)) {
      return null;
    } else {
      return res;
    }
  }
}

/**
 * `(values cfa cfb cfm cfe)` (slots 14..17) after `ins` stepped from `st`, folded into the step's single post-state
 * allocation (xav-amir-mk-stf): `sw` packs the GPR read (bits 0..15) and write (bits 16..31) masks of `ins`, and
 * `fxp` / `nvk` are the post-step fixnum mask and value kinds (xav-amir-cfi-regs, xav-amir-cfi-call,
 * xav-amir-cfi-store-map, xav-amir-cfi-env-step). A call clobbers r10, so no Q copy or WR code word survives it, and
 * any guarded-closure bit on an unscanned frame slot is cleared.
 */
/** @param {readonly unknown[]} ins @param {XaiAmirSt} st @param {bigint} sw @param {bigint} fxp @param {bigint} nvk @param {XaiStrIntMap} l2b @param {XaiStrSet} codeLbls */
function xavAmirCfiWords(ins, prevIns, st, sw, fxp, nvk, l2b, codeLbls) {
  const op = head(ins);
  if (((op === 9n) || (op === 59n))) {
    const [a, b] = xavAmirCfiCall(ins, st);
    const wrs = (al_bool((op === 9n)) && al_equal(xavI1(ins), "rt_x64_wr_slow"));
    const m0 = (
      al_truthy(wrs)
        ? al_at(st, 16n)
        : xavCfmCallDropG(al_at(st, 16n), xavFlagPm(al_at(st, 2n), 1n), al_at(st, 1n))
    );
    const m1 = (
      ((op === 9n) && stringp(xavI1(ins)) && (xavAmirVecScratchSize(xavI1(ins)) > 0n))
        ? (() => {
          const be = xavFpBaseEa(7n, al_at(st, 0n), xavFlagPm(al_at(st, 2n), 1n), al_at(st, 10n));
          if (numberp(be)) {
            return xavCfmStore(m0, be, 16n, -1n);
          } else {
            return sym("all");
          }
        })()
        : m0
    );
    return [a, b, m1, 0n];
  } else {
    const wmask = ((sw >> 16n) & 65535n);
    const [a, b] = (
  ((wmask === 0n) && (!al_truthy(xavAmirCfiRegsOpP(op))))
    ? [al_at(st, 14n), al_at(st, 15n)]
    : xavAmirCfiRegs(ins, prevIns, st, fxp, nvk, (sw & 65535n), wmask, l2b, codeLbls)
);
    return [a, b, xavAmirCfiStoreMap(ins, st, al_at(st, 14n)), xavAmirCfiEnvStep(ins, st, wmask, b)];
  }
}

/**
 * True when xav-amir-cfi-regs gives opcode `op` its own transfer arm; any other instruction that writes no GPR leaves
 * the `cfa` and `cfb` words unchanged, so xav-amir-cfi-words skips the call for it.
 */
// local
/** @param {bigint} op @returns {boolean} */
function xavAmirCfiRegsOpP(op) {
  switch (op) {
    case 1n:
    case 76n:
    case 2n:
    case 44n:
    case 187n:
    case 72n:
    case 73n:
    case 74n:
    case 19n:
    case 70n:
    case 4n:
    case 148n:
    case 16n:
    case 15n:
    case 11n:
    case 14n:
    case 12n:
    case 24n:
    case 27n:
    case 163n:
    case 71n:
    {
      return true;
    }
    default:
    {
      return null;
    }
  }
}

/** True when GPR `s` holds the value of r10 in environment word `e` (r10 itself or a Q copy). */
// local
/** @param {bigint} e @returns {boolean} */
function xavCfeR10P(e, s) {
  return (
    al_truthy(fixnump(s))
      ? (
        al_bool((s >= 0n)) &&
        (al_bool((s < 16n)) && (al_bool((s === 10n)) || al_bool((!((e & xavBitm(s)) === 0n)))))
      )
      : null
  );
}

/**
 * Environment word (slot 17) after non-call `ins` from `st` (`wmask` its GPR write mask, `nb` the post-step `cfb`):
 * a write that may change r10 empties Q and WR (`mov r10, s` / `lea r10, [s+0]` of a register outside Q restarts Q
 * as {s}; a copy from r10 or a Q register, or a cmov between two of them, keeps r10's value); a copy of r10 or a Q
 * register joins Q, any other write leaves it; a copy keeps the WR mark of its source, a cmov only when both sides
 * carry it, and `mov d, [c+4]` of a guarded closure `c` (a W code word, xav-amir-cfi-load-dst) is WR when `c` is
 * r10 or in Q. WR stays a subset of the post-step W marks, and EN survives only while r10 keeps its value.
 */
/** @param {readonly unknown[]} ins @param {XaiAmirSt} st @param {bigint} wmask @param {bigint} nb @returns {bigint} */
function xavAmirCfiEnvStep(ins, st, wmask, nb) {
  const ew = al_at(st, 17n);
  if ((wmask === 0n)) {
    if (((ew < 4294967296n) || ((xavGprWriteSuperset(ins) & 1024n) === 0n))) {
      return ew;
    } else {
      return (ew & 4294967295n);
    }
  } else {
    const op = head(ins);
    const en = (ew & 4294967296n);
    const e = (ew & 65535n);
    const wr = ((ew >> 16n) & 65535n);
    const cp = (al_bool((op === 1n)) || (al_bool((op === 14n)) && al_equal(xavI3(ins), 0n)));
    const d = (al_truthy(cp) ? xavI1(ins) : ((op === 76n) ? xavI2(ins) : ((op === 2n) ? xavI1(ins) : -1n)));
    const s = (al_truthy(cp) ? xavI2(ins) : ((op === 76n) ? xavI3(ins) : ((op === 2n) ? xavI2(ins) : -1n)));
    const sR10 = xavCfeR10P(e, s);
    const keep = ((wmask ^ -1n) & 65535n);
    const e1 = (e & keep);
    const wr1 = (wr & keep);
    if ((!((wmask & 1024n) === 0n))) {
      if (((al_truthy(cp) || (op === 76n)) && al_equal(d, 10n) && al_truthy(sR10))) {
        return (ew & (4294967296n | (65535n | (nb & 4294901760n))));
      } else if ((al_truthy(cp) && al_equal(d, 10n) && al_truthy(fixnump(s)) && (s >= 0n) && (s < 16n))) {
        return xavBitm(s);
      } else {
        return 0n;
      }
    } else if ((al_truthy(cp) && al_truthy(fixnump(d)) && (d >= 0n) && (d < 16n))) {
      return (en | ((al_truthy(sR10) ? (e1 | xavBitm(d)) : e1) | al_wrap((((wr1 | (
        (al_truthy(fixnump(s)) && (s >= 0n) && (s < 16n) && (!((wr & xavBitm(s)) === 0n)))
          ? xavBitm(d)
          : 0n
      )) & (nb >> 16n)) << 16n))));
    } else if (((op === 76n) && al_truthy(fixnump(d)) && (d >= 0n) && (d < 16n))) {
      return (en | (((al_truthy(sR10) && (!((e & xavBitm(d)) === 0n))) ? (e1 | xavBitm(d)) : e1) | al_wrap((((wr1 | (
        (al_truthy(fixnump(s)) &&
          (s >= 0n) &&
          (s < 16n) &&
          (!((wr & xavBitm(s)) === 0n)) &&
          (!((wr & xavBitm(d)) === 0n)))
          ? xavBitm(d)
          : 0n
      )) & (nb >> 16n)) << 16n))));
    } else if (((op === 2n) &&
      al_equal(xavI3(ins), 4n) &&
      al_truthy(sR10) &&
      al_truthy(fixnump(d)) &&
      (d >= 0n) &&
      (d < 16n))) {
      return (en | (e1 | al_wrap((((wr1 | xavBitm(d)) & (nb >> 16n)) << 16n))));
    } else {
      return (en | (e1 | al_wrap(((wr1 & (nb >> 16n)) << 16n))));
    }
  }
}

/**
 * Indirect transfer check of target GPR `tr` (`what` names the transfer) under `cfa`/`cfb`/`cfe` words `a`/`b`/`e`:
 * "" when it holds the exact address of a user function entry, or the code word of a guarded closure that is
 * bit-identical to r10 (WR: the callee reads its captured values from the closure in r10, so the environment must be
 * the very closure the code word came from, not another guarded closure) while r10 is a guarded closure; else why not.
 */
// local
/** @param {bigint} tr @param {bigint} a @param {bigint} b @param {bigint} e @param {string} what @returns {string} */
function xavAmirCfiTgtErr(tr, a, b, e, what) {
  if (al_truthy(xavCfiHasP(a, 32n, tr))) {
    return "";
  } else if ((al_truthy(xavCfiHasP(b, 16n, tr)) &&
    al_truthy(xavCfiHasP(b, 0n, 10n)) &&
    al_truthy(xavCfiHasP(e, 16n, tr)))) {
    return "";
  } else if ((al_truthy(xavCfiHasP(b, 16n, tr)) && al_truthy(xavCfiHasP(b, 0n, 10n)))) {
    return (what + " through " + xavRegName(tr) + " with the code word of a guarded closure other than the closure" + " environment r10 (mixed closure code word and environment)");
  } else if (al_truthy(xavCfiHasP(b, 16n, tr))) {
    return (what + " through " + xavRegName(tr) + " with a closure environment r10 that is not a guarded closure");
  } else {
    return ("unverified " + what + " target " + xavRegName(tr) + ": not the code word of a tag-4-guarded closure nor a function entry address");
  }
}

/**
 * rt_b_funcall / rt_b_apply check: "" unless the staged argv[0] (the closure, a counted frame word at the frame
 * pointer in rsi, verified by xav-amir-staged-window-err) may be forged.
 */
// local
/** @param {XaiAmirSt} st @param {string} tgt @returns {string} */
function xavAmirCfiArgv0Err(st, tgt) {
  const fpm = al_at(st, 10n);
  const be = ((al_len(fpm) === 0n) ? null : al_map_get_or(fpm, 6n, null));
  if ((!(al_truthy(xavAmirStagedCntPosP(st, 7n))))) {
    return "";
  } else if ((!numberp(be))) {
    return ("closure dispatcher " + tgt + " argv[0] is not a tracked frame word");
  } else if ((!((xavCfmGet(al_at(st, 16n), be) & 1n) === 0n))) {
    return ("closure dispatcher " + tgt + " called with a forged closure in argv[0]");
  } else {
    return "";
  }
}

/**
 * CFI sink kind of a direct transfer target `tgt`, one length dispatch instead of a chain of string compares: 1
 * rt_tail_guard, 2 rt_call_clo / rt_call_clo_vec, 3 rt_alloc_clo, 4 rt_b_funcall / rt_b_apply, 5 a runtime routine
 * calling the closure in rdi, 6 one calling the closures in rdi and rsi (xav-amir-rt-clo-arg-mask), 7 rt_f16_widen_v
 * (needs half selector + cfm taint), 8 rt_f16_narrow_v / rt_fma_soft_v* (needs cfm taint), 0 anything else.
 */
/** @returns {bigint} */
function xavAmirCfiRtKind(tgt) {
  if ((!(stringp(tgt) && al_truthy(stringEqAt(tgt, 0n, "rt_"))))) {
    return 0n;
  } else {
    switch (al_len(tgt)) {
      case 9n:
      {
        if (al_equal(tgt, "rt_b_pmap")) {
          return 5n;
        } else {
          return 0n;
        }
      }
      case 10n:
      {
        if (al_equal(tgt, "rt_b_apply")) {
          return 4n;
        } else if (al_equal(tgt, "rt_b_spawn")) {
          return 5n;
        } else if (al_equal(tgt, "rt_b_pfold")) {
          return 6n;
        } else {
          return 0n;
        }
      }
      case 11n:
      {
        if (al_equal(tgt, "rt_call_clo")) {
          return 2n;
        } else if (al_equal(tgt, "rt_b_xa_try")) {
          return 5n;
        } else if (al_equal(tgt, "rt_acr_pmap")) {
          return 5n;
        } else if (al_equal(tgt, "rt_b_future")) {
          return 5n;
        } else {
          return 0n;
        }
      }
      case 12n:
      {
        if (al_equal(tgt, "rt_alloc_clo")) {
          return 3n;
        } else if (al_equal(tgt, "rt_b_funcall")) {
          return 4n;
        } else if (al_equal(tgt, "rt_acr_spawn")) {
          return 5n;
        } else if (al_equal(tgt, "rt_acr_pfold")) {
          return 6n;
        } else {
          return 0n;
        }
      }
      case 13n:
      {
        if (al_equal(tgt, "rt_tail_guard")) {
          return 1n;
        } else if (al_equal(tgt, "rt_b_map_fold")) {
          return 5n;
        } else if (al_equal(tgt, "rt_b_pmap_vec")) {
          return 5n;
        } else if (al_equal(tgt, "rt_acr_future")) {
          return 5n;
        } else {
          return 0n;
        }
      }
      case 14n:
      {
        if (al_equal(tgt, "rt_f16_widen_v")) {
          return 7n;
        } else {
          return 0n;
        }
      }
      case 15n:
      {
        if (al_equal(tgt, "rt_call_clo_vec")) {
          return 2n;
        } else if (al_equal(tgt, "rt_acr_pmap_vec")) {
          return 5n;
        } else if (al_equal(tgt, "rt_f16_narrow_v")) {
          return 8n;
        } else {
          return 0n;
        }
      }
      case 17n:
      {
        if ((al_equal(tgt, "rt_fma_soft_v2f64") || al_equal(tgt, "rt_fma_soft_v4f32"))) {
          return 8n;
        } else {
          return 0n;
        }
      }
      default:
      {
        return 0n;
      }
    }
  }
}

/**
 * CFI and fuel sink check of `ins` in state `st` (before it; `jtbl-last` marks a verified jump-table dispatch): every
 * indirect call or jump (call-r, jmp-r, rt_tail_guard's r11) goes to a guarded closure's code word or a function
 * entry, the closure dispatchers get an unforged closure (rt_call_clo* in rdi, rt_b_funcall / rt_b_apply in argv[0],
 * the closure arguments of xav-amir-rt-clo-arg-mask), rt_alloc_clo gets a function entry, and gs:[328] only ever
 * receives the current fuel minus a positive immediate.
 */
/** @param {readonly unknown[]} ins @param {XaiAmirSt} st @param {boolean} jtblLast @returns {string} */
function xavAmirCfiSinkErr(ins, st, jtblLast) {
  const op = head(ins);
  const a = al_at(st, 14n);
  const b = al_at(st, 15n);
  if (((op === 59n) || (op === 60n))) {
    if (((op === 60n) && al_truthy(jtblLast))) {
      return "";
    } else {
      return xavAmirCfiTgtErr(xavI1(ins), a, b, al_at(st, 17n), ((op === 59n) ? "call-r" : "jmp-r"));
    }
  } else if (((op === 71n) && al_equal(xavI1(ins), 328n))) {
    if (al_truthy(xavCfiHasP(b, 48n, xavI2(ins)))) {
      return "";
    } else {
      return "sandbox fuel gs:[328] written with a value that is not the current fuel minus a positive immediate";
    }
  } else if ((!((op === 5n) || (op === 6n) || (op === 7n) || (op === 8n) || (op === 9n)))) {
    return "";
  } else {
    const tgt = (((op === 5n) || (op === 6n)) ? xavI2(ins) : xavI1(ins));
    const k = xavAmirCfiRtKind(tgt);
    switch (k) {
      case 0n:
      case 7n:
      case 8n:
      {
        return "";
      }
      case 1n:
      {
        return xavAmirCfiTgtErr(11n, a, b, al_at(st, 17n), "rt_tail_guard");
      }
      case 2n:
      {
        if (al_truthy(xavAmirCfiEligP(st, 7n))) {
          return "";
        } else {
          return ("closure dispatcher " + tgt + " called with a forged closure value in rdi");
        }
      }
      case 3n:
      {
        if (al_truthy(xavCfiHasP(a, 32n, 7n))) {
          return "";
        } else {
          return "rt_alloc_clo code pointer rdi is not the address of a user function entry";
        }
      }
      case 4n:
      {
        return xavAmirCfiArgv0Err(st, tgt);
      }
      default:
      {
        if ((!(al_truthy(xavAmirCfiEligP(st, 7n))))) {
          return ("runtime routine " + tgt + " called with a forged closure value in rdi");
        } else if (((k === 6n) && (!(al_truthy(xavAmirCfiEligP(st, 6n)))))) {
          return ("runtime routine " + tgt + " called with a forged closure value in rsi");
        } else {
          return "";
        }
      }
    }
  }
}

/**
 * Successor entered when the closure tag test ending block `[s, e)` (last instruction `i0`) matched (ZF=1: the
 * fallthrough of `ne`, the local target of `e`), or -1.
 */
// local
/** @param {readonly unknown[]} i0 @param {XaiStrIntMap} l2b @param {bigint} fallBlk @returns {bigint} */
function xavAmirCloMatchBlk(i0, l2b, fallBlk) {
  const tgt = xavI2(i0);
  const tk = xavLblKey(tgt);
  const tb = (l2b.has(tk) ? (l2b.get(tk) ?? null) : -1n);
  if ((!((head(i0) === 5n) || (head(i0) === 6n)))) {
    return -1n;
  } else if ((al_equal(xavI1(i0), "ne") &&
    (al_truthy(xavTrapLabelP(tgt)) || ((tb >= 0n) && (!(tb === fallBlk)))))) {
    return fallBlk;
  } else if ((al_equal(xavI1(i0), "e") && (tb >= 0n) && (!(tb === fallBlk)))) {
    return tb;
  } else {
    return -1n;
  }
}

/**
 * True when the last write to GPR `c` in `imap[s..i)` is a constant whose low 3 bits are not the closure tag 4 (so a
 * tag-4 test of it never matches), scanning back with the fail-closed write superset.
 */
// local
/** @param {XaiInstVec} imap @param {bigint} s @param {bigint} i @param {bigint} c @returns {boolean} */
function xavAmirCloConstP(imap, s, i, c) {
  if ((i < s)) {
    return null;
  } else {
    const ins = al_at(imap, i);
    if (((xavGprWriteSuperset(ins) & xavBit(c)) === 0n)) {
      return xavAmirCloConstP(imap, s, al_wrap((i - 1n)), c);
    } else if (((head(ins) === 4n) && al_equal(xavI1(ins), c) && numberp(xavI2(ins)) && (!f64p(xavI2(ins))))) {
      return al_bool((!(al_equal(al_mod(xavI2(ins), 8n), 4n))));
    } else {
      return null;
    }
  }
}

/**
 * Closure tag guard ending block `[s, e)` (`eq0` / `slots0` the copy partition and rbp-slot equalities at its entry,
 * xav-amir-copy-eq): nil, or `(blk reg mask base disp drop eq-slots)` for the successor `blk` entered when the low 3 bits
 * matched the tag 4. Register forms `(14 t c -4) (13 t 7) (5|6 cc L)` and `(1 t c) (31 t 7) (10 t 4) (5|6 cc L)` test c
 * (`reg`; `mask` the GPRs and `eq-slots` the rbp frame slots then bit-identical to it); `(2 t base disp) (31 t 7)
 * (10 t 4) (5|6 cc L)` and `(3 base disp t) (31 t 7) (10 t 4) (5|6 cc L)` test a frame word (`reg` -1); `drop` is t when
 * c is a block-local constant whose low bits are not 4, so the matching edge is never taken.
 */
/** @param {XaiInstVec} imap @param {bigint} s @param {bigint} e @param {XaiStrIntMap} l2b @param {bigint} fallBlk @param {XaiIntIntMap} slots0 */
function xavAmirCloGuardInfo(imap, s, e, l2b, fallBlk, eq0, slots0) {
  if ((al_wrap((e - s)) < 3n)) {
    return null;
  } else {
    const i0 = al_at(imap, al_wrap((e - 1n)));
    const i1 = al_at(imap, al_wrap((e - 2n)));
    const i2 = al_at(imap, al_wrap((e - 3n)));
    const i3 = ((al_wrap((e - 4n)) >= s) ? al_at(imap, al_wrap((e - 4n))) : [-1n]);
    const leaP = (
      (head(i2) === 14n)
        ? (
          al_equal(xavI3(i2), -4n)
            ? (
              (head(i1) === 13n)
                ? (
                  al_equal(xavI2(i1), 7n)
                    ? (
                      al_equal(xavI1(i1), xavI1(i2))
                        ? (al_truthy(fixnump(xavI2(i2))) ? al_bool((!(al_equal(xavI1(i2), xavI2(i2))))) : null)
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
    const andP = (
      (!al_truthy(leaP))
        ? (
          (head(i1) === 10n)
            ? (
              al_equal(xavI2(i1), 4n)
                ? (
                  (head(i2) === 31n)
                    ? (
                      al_equal(xavI2(i2), 7n)
                        ? (
                          al_equal(xavI1(i1), xavI1(i2))
                            ? (
                              ((head(i3) === 1n) || (head(i3) === 2n))
                                ? (
                                  al_equal(xavI1(i3), xavI1(i2))
                                    ? (al_truthy(fixnump(xavI2(i3))) ? al_bool((!(al_equal(xavI1(i3), xavI2(i3))))) : null)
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
    const stP = (
      (!al_truthy(leaP))
        ? (
          (!al_truthy(andP))
            ? (
              (head(i1) === 10n)
                ? (
                  al_equal(xavI2(i1), 4n)
                    ? (
                      (head(i2) === 31n)
                        ? (
                          al_equal(xavI2(i2), 7n)
                            ? (
                              al_equal(xavI1(i1), xavI1(i2))
                                ? (
                                  (head(i3) === 3n)
                                    ? (
                                      al_equal(xavI3(i3), xavI1(i2))
                                        ? (
                                          al_truthy(fixnump(xavI1(i3)))
                                            ? (
                                              (!(al_equal(xavI1(i3), xavI3(i3))))
                                                ? (() => {
                                                  const tr = xavI3(i3);
                                                  return (
                                                    al_truthy(fixnump(tr))
                                                      ? (
                                                        al_bool((tr >= 0n)) &&
                                                        (
                                                          al_bool((tr < 16n)) &&
                                                          (
                                                            al_bool((!(tr === 4n))) &&
                                                            (al_bool((!(tr === 5n))) && (al_bool((!(tr === 12n))) && al_bool((!(tr === 13n)))))
                                                          )
                                                        )
                                                      )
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
    );
    const blk = (
      (al_truthy(leaP) || al_truthy(andP) || al_truthy(stP))
        ? xavAmirCloMatchBlk(i0, l2b, fallBlk)
        : -1n
    );
    if ((blk < 0n)) {
      return null;
    } else if ((al_truthy(andP) && (head(i3) === 2n))) {
      return [blk, -1n, 0n, xavI2(i3), xavI3(i3), null, null];
    } else if (al_truthy(stP)) {
      return [blk, -1n, 0n, xavI1(i3), xavI2(i3), xavAmirCloConstP(imap, s, al_wrap((e - 5n)), xavI3(i3)), null];
    } else {
      const c = xavI2((al_truthy(leaP) ? i2 : i3));
      const lim = al_wrap((e - (al_truthy(leaP) ? 3n : 4n)));
      const [vids, slots1] = xavSlotEqSim(imap, s, al_wrap((e - 1n)), eq0, slots0);
      const v = al_map_get_or(vids, c, c);
      const gm = (xavVidMatchMaskLoop(vids, v, v, 0n, 0n) & 53199n);
      return [
        blk,
        c,
        gm,
        0n,
        0n,
        xavAmirCloConstP(imap, s, al_wrap((lim - 1n)), c),
        xavSlotEqMatchList(slots1, (gm | xavBit(c)))
      ];
    }
  }
}

/** Mark every eligible rbp frame slot in `disps` (proven bit-identical to the guarded register) with bit 4 (`G`) in `m`. */
// local
/** @param {XaiAmirSt} st @param {XaiIntList} disps */
function xavAmirMarkEqSlots(st, disps, m) {
  if ((disps === null)) {
    return m;
  } else {
    const disp = head(disps);
    if (al_truthy(xavAmirCfiSlotEligP(st, 5n, disp))) {
      const k = xavAmirCfiMemKey(st, 5n, disp);
      return xavAmirMarkEqSlots(st, tail(disps), (numberp(k) ? xavCfmPut(m, k, (xavCfmGet(m, k) | 4n)) : m));
    } else {
      return xavAmirMarkEqSlots(st, tail(disps), m);
    }
  }
}

/**
 * True when the aligned frame word at `[base+disp]` of state `st` may hold a real closure: an unforged memory-map
 * word holding a tagged value (no raw, uninitialized, allocation or call-clobbered slot tag) in a framed function.
 */
// local
/** @param {XaiAmirSt} st @param {bigint} base @returns {boolean} */
function xavAmirCfiSlotEligP(st, base, disp) {
  const framed = xavFlagPm(al_at(st, 2n), 1n);
  const be = xavFpBaseEa(base, al_at(st, 0n), framed, al_at(st, 10n));
  return (
    al_truthy(framed)
      ? (
        numberp(be)
          ? (
            numberp(disp)
              ? (
                (disp >= -1000000000n)
                  ? (
                    (disp <= 1000000000n)
                      ? (() => {
                        const ea = al_wrap((be + disp));
                        const tag = xavRsGet(al_at(st, 6n), al_wrap((ea + 8n)));
                        return (
                          al_bool(((ea & 7n) === 0n)) &&
                          (
                            al_bool((al_wrap((ea + 8n)) <= -16n)) &&
                            (
                              al_bool(((xavCfmGet(al_at(st, 16n), ea) & 5n) === 0n)) &&
                              (al_bool((tag === null)) || (al_eq(tag, sym("nfx")) || al_eq(tag, sym("nfx-nil"))))
                            )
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
      )
      : null
  );
}

/**
 * Apply closure guard `gi` (xav-amir-clo-guard-info) to `edges`: the matching edge into `(car gi)` is dropped when it is
 * never taken, otherwise a closure-eligible guarded register, its register copies, and its bit-identical eligible rbp
 * frame slots become guarded closures (G), and a guarded eligible frame word is marked guarded (memory-map bit 4).
 */
/** @param {XaiEdgeList} edges @param {XaiEdgeList} acc @returns {XaiEdgeList} */
function xavAmirMarkCloEdges(edges, gi, acc) {
  if ((edges === null)) {
    return reverse(acc);
  } else {
    const ed = head(edges);
    const st = tail(ed);
    const c = nth(1n, gi);
    if ((!(head(ed) === head(gi)))) {
      return xavAmirMarkCloEdges(tail(edges), gi, cons(ed, acc));
    } else if (al_truthy(nth(5n, gi))) {
      return xavAmirMarkCloEdges(tail(edges), gi, acc);
    } else if (((c >= 0n) && al_truthy(xavAmirCfiEligP(st, c)))) {
      const gm = (nth(2n, gi) | xavBit(c));
      const q = (((gm & 1024n) === 0n) ? 0n : (gm & (1024n ^ 65535n)));
      const m2 = xavAmirMarkEqSlots(st, nth(6n, gi), al_at(st, 16n));
      return xavAmirMarkCloEdges(tail(edges), gi, cons(
        cons(head(ed), xavAmirStCfie(st, al_at(st, 14n), (al_at(st, 15n) | gm), m2, (al_at(st, 17n) | q))),
        acc
      ));
    } else if (((c < 0n) && al_truthy(xavAmirCfiSlotEligP(st, nth(3n, gi), nth(4n, gi))))) {
      const k = xavAmirCfiMemKey(st, nth(3n, gi), nth(4n, gi));
      return xavAmirMarkCloEdges(tail(edges), gi, cons(
        cons(
          head(ed),
          xavAmirStCfi(st, al_at(st, 14n), al_at(st, 15n), xavCfmPut(al_at(st, 16n), k, (xavCfmGet(al_at(st, 16n), k) | 4n)))
        ),
        acc
      ));
    } else {
      return xavAmirMarkCloEdges(tail(edges), gi, cons(ed, acc));
    }
  }
}

/**
 * True when the user function `lbl` of this dump reads r10 on entry (its live-on-entry mask, rt-tbls slot 7, computed
 * by xav-amir-compute-interproc): a closure body that takes its captured values from the closure in r10. A function of
 * another unit is verified there, against the same rule for its own callers.
 */
// local
/** @param {unknown} rtTbls @returns {boolean} */
function xavAmirEnvReaderP(lbl, rtTbls) {
  const amap = xavRtTbl(rtTbls, 7n, null);
  return (
    stringp(lbl) &&
    (
      al_bool((!(amap === null))) &&
      (al_bool(amap.has(lbl)) && al_bool((!(((amap.get(lbl) ?? null) & 1024n) === 0n))))
    )
  );
}

/**
 * Label that the same-block `lea-rip` feeding GPR `r` at `imap[i]` (scanning back at most `rem` instructions through
 * `mov` and `lea r, [s+0]` copies) materialized, or nil when a label, call, other write or the scan limit comes first.
 */
// local
/** @param {XaiInstVec} imap @param {bigint} i @param {bigint} r @param {bigint} rem */
function xavAmirLripSrc(imap, i, r, rem) {
  if (((i < 0n) || (rem < 0n))) {
    return null;
  } else {
    const ins = al_at(imap, i);
    const op = head(ins);
    if (((op === 0n) || (op === 9n) || (op === 59n))) {
      return null;
    } else if (((xavGprWriteSuperset(ins) & xavBit(r)) === 0n)) {
      return xavAmirLripSrc(imap, al_wrap((i - 1n)), r, al_wrap((rem - 1n)));
    } else if (((op === 15n) && al_equal(xavI1(ins), r) && stringp(xavI2(ins)))) {
      return xavI2(ins);
    } else if (((op === 1n) && al_equal(xavI1(ins), r) && al_truthy(fixnump(xavI2(ins))))) {
      return xavAmirLripSrc(imap, al_wrap((i - 1n)), xavI2(ins), al_wrap((rem - 1n)));
    } else if (((op === 14n) &&
      al_equal(xavI1(ins), r) &&
      al_truthy(fixnump(xavI2(ins))) &&
      al_equal(xavI3(ins), 0n))) {
      return xavAmirLripSrc(imap, al_wrap((i - 1n)), xavI2(ins), al_wrap((rem - 1n)));
    } else {
      return null;
    }
  }
}

/**
 * Immediate last stored into GPR `r` before `imap[i]` within the same straight-line block, following plain `mov` and
 * `lea r, [s+0]` copies up to `rem` instructions back, or nil when a label, call, other write, or the limit comes first.
 */
// local
/** @param {XaiInstVec} imap @param {bigint} i @param {bigint} r @param {bigint} rem */
function xavAmirConstCopySrc(imap, i, r, rem) {
  if (((i < 0n) || (rem < 0n))) {
    return null;
  } else {
    const ins = al_at(imap, i);
    const op = head(ins);
    if (((op === 0n) || (op === 9n) || (op === 59n))) {
      return null;
    } else if (((xavGprWriteSuperset(ins) & xavBit(r)) === 0n)) {
      return xavAmirConstCopySrc(imap, al_wrap((i - 1n)), r, al_wrap((rem - 1n)));
    } else if (((op === 4n) && al_equal(xavI1(ins), r) && al_truthy(fixnump(xavI2(ins))))) {
      return xavI2(ins);
    } else if ((((op === 24n) || (op === 27n) || (op === 163n)) &&
      al_equal(xavI1(ins), r) &&
      al_equal(xavI2(ins), r))) {
      return 0n;
    } else if (((op === 1n) && al_equal(xavI1(ins), r) && al_truthy(fixnump(xavI2(ins))))) {
      return xavAmirConstCopySrc(imap, al_wrap((i - 1n)), xavI2(ins), al_wrap((rem - 1n)));
    } else if (((op === 14n) &&
      al_equal(xavI1(ins), r) &&
      al_truthy(fixnump(xavI2(ins))) &&
      al_equal(xavI3(ins), 0n))) {
      return xavAmirConstCopySrc(imap, al_wrap((i - 1n)), xavI2(ins), al_wrap((rem - 1n)));
    } else {
      return null;
    }
  }
}

/**
 * True when `rt_f16_widen_v`'s `half` selector in `rsi` (reg 6) is proven in `{0, 1}` via a same-block constant/copy
 * or an active unsigned upper bound `<= 2`, bounding `[buf + (half << 3) .. +8)` inside the 16-byte scratch buffer.
 */
// local
/** @param {XaiAmirSt} st @param {XaiInstVec} imap @param {bigint} idx @returns {boolean} */
function xavAmirHalfOkP(st, imap, idx) {
  const h = xavAmirConstCopySrc(imap, al_wrap((idx - 1n)), 6n, 64n);
  return al_or(
    (al_truthy(fixnump(h)) ? (al_bool((h === 0n)) || al_bool((h === 1n))) : null),
    () => (
      al_bool((!((al_at(st, 12n) & 64n) === 0n))) &&
      al_bool((((al_at(st, 11n)).get(6n) ?? null) <= 2n))
    )
  );
}

/**
 * Closure-environment check of transfer `ins` at `idx` of function `fn-name` in state `st`: a user function that reads
 * r10 on entry (xav-amir-env-reader-p) takes its captured values from the closure in r10, which holds them only when it
 * is the closure the body was allocated for, the one whose code word an indirect closure transfer jumps through
 * (xav-amir-cfi-tgt-err). Any other entry is refused: a direct call or jump naming the reader, and an indirect
 * transfer through an exact entry address (E, resolved to its same-block lea-rip by xav-amir-lrip-src, unresolved
 * while the dump has a reader: fail closed), except a self transfer whose r10 is still its entry closure (EN).
 * Also verifies that `rt_f16_widen_v`'s `half` selector in `rsi` is proven in `{0, 1}`.
 */
/** @param {readonly unknown[]} ins @param {XaiAmirSt} st @param {XaiInstVec} imap @param {unknown} rtTbls @param {bigint} idx @param {string} fnName @returns {string} */
function xavAmirCfiEnvErr(ins, st, imap, rtTbls, idx, fnName) {
  const op = head(ins);
  const tgt = (((op === 7n) || (op === 8n) || (op === 9n)) ? xavI1(ins) : (((op === 5n) || (op === 6n)) ? xavI2(ins) : null));
  const ireg = (((op === 59n) || (op === 60n)) ? xavI1(ins) : (al_equal(tgt, "rt_tail_guard") ? 11n : -1n));
  const lbl = ((stringp(tgt) && (!(al_truthy(stringEqAt(tgt, 0n, "rt_"))))) ? tgt : ((al_truthy(fixnump(ireg)) &&
    (ireg >= 0n) &&
    al_truthy(xavCfiHasP(al_at(st, 14n), 32n, ireg)) &&
    (al_len(xavRtTbl(rtTbls, 12n, new Map())) > 0n)) ? (() => {
    const l = xavAmirLripSrc(imap, al_wrap((idx - 1n)), ireg, 24n);
    if ((l === null)) {
      return sym("unknown");
    } else {
      return l;
    }
  })() : null));
  if (al_equal(tgt, "rt_f16_widen_v")) {
    if (al_truthy(xavAmirHalfOkP(st, imap, idx))) {
      return "";
    } else {
      return "rt_f16_widen_v half selector in rsi is not proven in {0, 1}";
    }
  } else if ((!(al_eq(lbl, sym("unknown")) || (stringp(lbl) && al_truthy(xavAmirEnvReaderP(lbl, rtTbls)))))) {
    return "";
  } else if ((al_equal(lbl, fnName) && al_truthy(xavCfeEnP(al_at(st, 17n))))) {
    return "";
  } else {
    return ("function " + (stringp(lbl) ? lbl : "<indirect entry>") + " reads r10 as its closure environment but is entered " + xavAmirEnvEntryWhy(st, al_equal(lbl, fnName)));
  }
}

/**
 * Why state `st` may not enter a function that reads r10 on entry (xav-amir-cfi-env-err; `self-p` a self transfer,
 * the edge back into its entry block included): the existing guard and static-record reasons first, then the
 * identity reason (another closure, even a guarded one, may hold fewer captured slots than the body reads).
 */
// local
/** @param {XaiAmirSt} st @param {boolean} selfP @returns {string} */
function xavAmirEnvEntryWhy(st, selfP) {
  if ((!(al_truthy(xavCfiHasP(al_at(st, 15n), 0n, 10n))))) {
    return "with an r10 that is not a guarded closure";
  } else if (al_truthy(xavCfiHasP(al_at(st, 14n), 16n, 10n))) {
    return "with a static closure record in r10 (no captured slots)";
  } else if (al_truthy(selfP)) {
    return "again with an r10 other than its unmodified entry closure";
  } else {
    return "directly, not through the code word of its own closure (another closure may hold fewer captured slots)";
  }
}

/**
 * Immediate the last same-block write of GPR `r` before `imap[i]` stored (`mov r, imm`, or a zeroing `xor` / `sub r,
 * r`; scanning back at most `rem` instructions), or nil when a label, call, any other write or the limit comes first.
 */
// local
/** @param {XaiInstVec} imap @param {bigint} i @param {bigint} r @param {bigint} rem */
function xavAmirConstSrc(imap, i, r, rem) {
  if (((i < 0n) || (rem < 0n))) {
    return null;
  } else {
    const ins = al_at(imap, i);
    const op = head(ins);
    if (((op === 0n) || (op === 9n) || (op === 59n))) {
      return null;
    } else if (((xavGprWriteSuperset(ins) & xavBit(r)) === 0n)) {
      return xavAmirConstSrc(imap, al_wrap((i - 1n)), r, al_wrap((rem - 1n)));
    } else if (((op === 4n) && al_equal(xavI1(ins), r) && al_truthy(fixnump(xavI2(ins))))) {
      return xavI2(ins);
    } else if ((((op === 24n) || (op === 27n) || (op === 163n)) &&
      al_equal(xavI1(ins), r) &&
      al_equal(xavI2(ins), r))) {
      return 0n;
    } else {
      return null;
    }
  }
}

/**
 * Number of SysV argument registers (rdi, rsi, rdx, rcx, r8, r9 in order) up to the last one GPR mask `m` holds: the
 * arity a closure body with live-on-entry mask `m` must declare.
 */
/** @param {bigint} m @returns {bigint} */
function xavAmirArityNeed(m) {
  if ((!((m & 512n) === 0n))) {
    return 6n;
  } else if ((!((m & 256n) === 0n))) {
    return 5n;
  } else if ((!((m & 2n) === 0n))) {
    return 4n;
  } else if ((!((m & 4n) === 0n))) {
    return 3n;
  } else if ((!((m & 64n) === 0n))) {
    return 2n;
  } else if ((!((m & 128n) === 0n))) {
    return 1n;
  } else {
    return 0n;
  }
}

/**
 * Capture-count and arity check of a transfer to rt_alloc_clo at `idx` of `imap` from state `st`: the closure body it
 * allocates for (the same-block lea-rip of rdi, xav-amir-lrip-src) reads `k` captured slots of its environment (rt-tbls
 * slot 12, xav-amir-env-extents; 0 when it reads none), so `nenv` in rdx must be a same-block constant of at least `k`
 * (xav-amir-const-src); and it reads the argument registers of its live-on-entry mask (rt-tbls slot 7), so the arity
 * in rsi must be a same-block constant covering them (a negative one never passes an arity guard): a guarded closure
 * call trusts the arity word for the registers it passes (xav-amir-clo-arity-mask). An rdi that is no exact entry
 * address is xav-amir-cfi-sink-err's to refuse; an unresolved one, an unbounded extent and a body the dump does not
 * define (but in Tier A another unit's export) fail closed.
 */
// local
/** @param {XaiAmirSt} st @param {XaiInstVec} imap @param {bigint} idx @param {unknown} rtTbls @returns {string} */
function xavAmirAllocCloErr(st, imap, idx, rtTbls) {
  if ((!(al_truthy(xavCfiHasP(al_at(st, 14n), 32n, 7n))))) {
    return "";
  } else {
    const lbl = xavAmirLripSrc(imap, al_wrap((idx - 1n)), 7n, 64n);
    const ext = xavRtTbl(rtTbls, 12n, new Map());
    const amap = xavRtTbl(rtTbls, 7n, new Map());
    const k = ((!stringp(lbl)) ? 0n : (ext.has(lbl) ? (ext.get(lbl) ?? null) : 0n));
    const need = ((stringp(lbl) && amap.has(lbl)) ? xavAmirArityNeed((amap.get(lbl) ?? null)) : 0n);
    const arity = ((need > 0n) ? xavAmirConstSrc(imap, al_wrap((idx - 1n)), 6n, 64n) : 0n);
    const nenv = ((k > 0n) ? xavAmirConstSrc(imap, al_wrap((idx - 1n)), 2n, 64n) : 0n);
    if ((!stringp(lbl))) {
      return "rt_alloc_clo code pointer rdi is not a same-block lea-rip of a function entry";
    } else if (((!amap.has(lbl)) &&
      (al_truthy(xavRtStrictUnprivP(rtTbls)) || al_truthy(xavAmirFnSameUnitP(lbl))))) {
      return ("rt_alloc_clo of " + lbl + ", a closure body this dump does not define (its captured slots are unknown)");
    } else if (((need > 0n) && ((!al_truthy(fixnump(arity))) || ((arity >= 0n) && (arity < need))))) {
      return ("rt_alloc_clo of " + lbl + " declares arity " + (al_truthy(fixnump(arity)) ? al_str(arity) : "<no same-block constant>") + " in rsi, but its body reads " + al_str(need) + " argument registers");
    } else if ((k === 0n)) {
      return "";
    } else if ((k >= xavEnvUnbounded())) {
      return ("rt_alloc_clo of " + lbl + ", whose closure environment escapes or is read at an unknown offset");
    } else if ((!al_truthy(fixnump(nenv)))) {
      return ("rt_alloc_clo of " + lbl + " (its body reads " + al_str(k) + " captured slots) with no same-block constant nenv in rdx");
    } else if ((nenv < k)) {
      return ("rt_alloc_clo of " + lbl + " allocates " + al_str(nenv) + " captured slots, but its body reads " + al_str(k));
    } else {
      return "";
    }
  }
}

/**
 * True when local label `lbl` of `imap` starts a block whose first instruction calls or jumps to rt_sandbox_fuel_err:
 * the cold fuel-exhaustion stub of a framed loop-header tick (xa-be-x64-emit-sb-fuel-loop).
 */
// local
/** @param {XaiInstVec} imap @param {bigint} i @param {bigint} n @returns {boolean} */
function xavAmirFuelStubP(imap, lbl, i, n) {
  if ((i >= n)) {
    return null;
  } else if (al_truthy((() => {
    const ins = al_at(imap, i);
    return (al_bool((head(ins) === 0n)) && al_equal(xavLblKey(xavI1(ins)), xavLblKey(lbl)));
  })())) {
    const j = xavAmirSkipLblIdx(imap, al_wrap((i + 1n)), n);
    return (
      (j < n)
        ? (() => {
          const nx = al_at(imap, j);
          return (
            (al_bool((head(nx) === 9n)) || al_bool((head(nx) === 7n))) &&
            al_equal(xavI1(nx), "rt_sandbox_fuel_err")
          );
        })()
        : null
    );
  } else {
    return xavAmirFuelStubP(imap, lbl, al_wrap((i + 1n)), n);
  }
}

/** First index at or after `i` (below `n`) of `imap` that is no label pseudo-instruction. */
// local
/** @param {XaiInstVec} imap @param {bigint} i @param {bigint} n @returns {bigint} */
function xavAmirSkipLblIdx(imap, i, n) {
  if (((i < n) && (head(al_at(imap, i)) === 0n))) {
    return xavAmirSkipLblIdx(imap, al_wrap((i + 1n)), n);
  } else {
    return i;
  }
}

/**
 * Fuel tick shape check of the fuel store `ins` = `(71 328 r)` at `idx`: "" when the instruction before it is the
 * `sub r, imm` that produced r (its flags reach the check) and the one after it is `jl` to rt_sandbox_fuel_err or to
 * a cold stub calling it (xav-amir-fuel-stub-p), the compiler fuel tick; else why not. Without that trap a guest could
 * keep storing smaller budgets past zero until the signed 64-bit fuel wraps around to a huge positive value.
 */
/** @param {readonly unknown[]} ins @param {XaiInstVec} imap @param {bigint} idx @returns {string} */
function xavAmirFuelTickErr(ins, imap, idx) {
  const n = al_len(imap);
  const r = xavI2(ins);
  const pv = ((idx > 0n) ? al_at(imap, al_wrap((idx - 1n))) : [-1n]);
  const nx = ((al_wrap((idx + 1n)) < n) ? al_at(imap, al_wrap((idx + 1n))) : [-1n]);
  const tgt = ((head(nx) === 5n) ? xavI2(nx) : null);
  if ((!((head(pv) === 12n) && al_equal(xavI1(pv), r)))) {
    return "sandbox fuel gs:[328] store not directly after the subtraction of its fuel tick";
  } else if ((!((head(nx) === 5n) &&
    al_equal(xavI1(nx), "l") &&
    (al_equal(tgt, "rt_sandbox_fuel_err") || al_truthy(xavAmirFuelStubP(imap, tgt, 0n, n)))))) {
    return "sandbox fuel gs:[328] store not directly followed by the jl rt_sandbox_fuel_err trap of its fuel tick";
  } else {
    return "";
  }
}

/**
 * Why some edge of `edges` into the entry block 0 of a function that reads r10 on entry may not re-enter its body
 * (`need` bit 2, xav-amir-verify-fn), or "": every such edge must still carry the unmodified entry closure in r10
 * (EN, xav-cfe-en-p), since a jump back re-enters the body with that environment (xav-amir-cfi-env-err).
 */
/** @param {XaiEdgeList} edges @returns {string} */
function xavAmirEntryEdgesErr(edges) {
  if ((edges === null)) {
    return "";
  } else if (((head(head(edges)) === 0n) && (!(al_truthy(xavCfeEnP(al_at(tail(head(edges)), 17n))))))) {
    const st = tail(head(edges));
    return ("jump back to the entry of a function that reads r10 as its closure environment with an r10 " + (
      ((!(al_truthy(xavCfiHasP(al_at(st, 15n), 0n, 10n)))) ||
        al_truthy(xavCfiHasP(al_at(st, 14n), 16n, 10n)))
        ? "that is not a guarded closure (or is a static closure record)"
        : "other than its unmodified entry closure"
    ));
  } else {
    return xavAmirEntryEdgesErr(tail(edges));
  }
}

