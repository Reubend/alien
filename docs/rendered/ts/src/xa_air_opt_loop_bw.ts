// [Alien pure view (ts) | 236 fns, 0 structs | 0 effectful]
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

/**
 * Function context #(blocks blkidx valtbl preds rpo idom nil rpo-num) in the layout of xa-air-opt-loop-fcx, so the
 * loop pass's definition and immediate helpers apply to it.
 */
export function xaAirOptBwCx(fn: unknown): unknown {
  const blocks = xaAirFnBlocks(fn);
  const blkidx = xaAirFnBlkidx(fn);
  const pri = xaAirOptBlksPri(blocks, blkidx);
  return [
    blocks,
    blkidx,
    xaAirFnValtbl(fn),
    nth(0n, pri),
    nth(1n, pri),
    nth(2n, pri),
    null,
    xaAirOptBuildRpoNum(nth(1n, pri), 0n, new Map())
  ];
}

/** Block record of block id `b`. */
export function xaAirOptBwBlk(b: bigint, cx: unknown): unknown {
  return al_vec_ref(al_vec_ref(cx, 0n), b);
}

/** Block id of the target of operand `r` when it is a `blk-ref`, else nil. */
export function xaAirOptBwRid(r: unknown, cx: unknown): unknown {
  if (al_truthy(xaAirOptLoopRefP(r))) {
    return ((al_vec_ref(cx, 1n)).get(nth(1n, r)) ?? null);
  } else {
    return null;
  }
}

/** True when block id `b` carries the `cold` attribute. */
export function xaAirOptBwColdP(b: unknown, cx: unknown): unknown {
  return (numberp(b) ? xaAirOptLicmTagP(xaAirBlkAttrs(xaAirOptBwBlk(b, cx)), "cold") : null);
}

/** `(root . k)` when |k| < 2^20, else nil. */
export function xaAirOptBwLk(root: unknown, k: unknown): unknown {
  if (((k < 1048576n) && (k > -1048576n))) {
    return cons(root, k);
  } else {
    return null;
  }
}

/**
 * `(root . k)` of integer operand `a` read as `root + k` (wrapping) through `l.add`/`l.sub` of constants and the
 * `l.val.bits` of a `tag0` `l.fix.word` (see the section notes), |k| < 2^20: root is an SSA name, `(bits x)` for the
 * raw word of a non-pointer value x (one root however many `l.val.bits x` compute it), or nil for a constant.
 */
export function xaAirOptBwLin(a: unknown, cx: unknown, k: unknown, d: bigint): unknown {
  const c = xaAirOptLoopImm(a);
  if ((!(c === null))) {
    return xaAirOptBwLk(null, (k + c));
  } else if ((!al_truthy(xaAirOptLicmVarP(a)))) {
    return null;
  } else if ((d > 8n)) {
    return xaAirOptBwLk(nth(1n, a), k);
  } else {
    const op = xaAirOptLoopDefOp(a, cx);
    const as = xaAirOptLoopDefArgs(a, cx);
    const n = xaListLen(as);
    const c1 = ((n === 2n) ? xaAirOptLoopImm(nth(1n, as)) : null);
    const c0 = ((n === 2n) ? xaAirOptLoopImm(nth(0n, as)) : null);
    if ((al_equal(op, "l.add") && numberp(c1) && al_truthy(xaAirOptLicmVarP(nth(0n, as))))) {
      return xaAirOptBwLin(nth(0n, as), cx, (k + c1), al_wrap((d + 1n)));
    } else if ((al_equal(op, "l.add") && numberp(c0) && al_truthy(xaAirOptLicmVarP(nth(1n, as))))) {
      return xaAirOptBwLin(nth(1n, as), cx, (k + c0), al_wrap((d + 1n)));
    } else if ((al_equal(op, "l.sub") && numberp(c1) && al_truthy(xaAirOptLicmVarP(nth(0n, as))))) {
      return xaAirOptBwLin(nth(0n, as), cx, (k - c1), al_wrap((d + 1n)));
    } else if ((al_equal(op, "l.or") && numberp(c1) && al_truthy(xaAirOptOrDisjointP(nth(0n, as), c1, cx)))) {
      return xaAirOptBwLin(nth(0n, as), cx, (k + c1), al_wrap((d + 1n)));
    } else if ((al_equal(op, "l.or") && numberp(c0) && al_truthy(xaAirOptOrDisjointP(nth(1n, as), c0, cx)))) {
      return xaAirOptBwLin(nth(1n, as), cx, (k + c0), al_wrap((d + 1n)));
    } else if ((al_equal(op, "l.val.bits") && (n === 1n) && al_truthy(xaAirOptBwTag0FwP(nth(0n, as), cx)))) {
      return xaAirOptBwLin(head(xaAirOptLoopDefArgs(nth(0n, as), cx)), cx, k, al_wrap((d + 1n)));
    } else if ((al_equal(op, "l.val.bits") &&
      (n === 1n) &&
      al_truthy(xaAirOptLicmVarP(nth(0n, as))) &&
      al_truthy(xaAirOptBwNonptrP(nth(1n, nth(0n, as)), cx)))) {
      return xaAirOptBwLk([sym("bits"), nth(1n, nth(0n, as))], k);
    } else {
      return xaAirOptBwLk(nth(1n, a), k);
    }
  }
}

/**
 * True when operand `a` is defined by an `l.fix.word` with `(attr tag0 t)`, whose input has clear low three bits,
 * so the word equals that input (without the attribute the backend emits `and -8`, which changes the low bits).
 */
export function xaAirOptBwTag0FwP(a: unknown, cx: unknown): unknown {
  const ins = (al_truthy(xaAirOptLicmVarP(a)) ? xaAirOptLoopDef(nth(1n, a), cx) : null);
  return (
    (!(ins === null))
      ? (
        al_equal(xaAirOptLicmOpstr(xaAirInstOp(ins)), "l.fix.word")
          ? ((xaListLen(xaAirInstArgs(ins)) === 1n) ? xaAirOptTagsHasP(xaAirInstAttrs(ins), "tag0") : null)
          : null
      )
      : null
  );
}

/**
 * True when `val` value `vn` is a proven non-pointer word (a fixnum or immediate fact, or an `l.fix.word` or integer
 * or nil `h.const` definition): a moving GC changes a pointer's bits, so only such a value has one `(bits x)` root.
 */
export function xaAirOptBwNonptrP(vn: unknown, cx: unknown): unknown {
  const ins = xaAirOptLoopDef(vn, cx);
  return al_or(
    xaAirOptLicmNonptrFactsP(xaAirOptLicmFactsOf(vn, al_vec_ref(cx, 2n))),
    () => (
      (!(ins === null))
        ? xaAirOptLicmNonptrDefP(xaAirOptLicmOpstr(xaAirInstOp(ins)), xaAirInstArgs(ins))
        : null
    )
  );
}

/**
 * True when the facts of SSA value `vn` prove a packed vector, whose element count at +3 never changes, or a
 * dominator of block `b` proves a packed or plain vector by a subtag test (xa-air-opt-bw-kind-dom-p). A `(kind vec)`
 * fact alone does not do: it also holds for a raw struct (subtags 120 and 152), whose word at +3 is no length.
 */
export function xaAirOptBwVecP(vn: unknown, b: bigint, cx: unknown): unknown {
  return al_or(
    xaAirOptLicmPvecKindP(xaAirOptLicmFactsOf(vn, al_vec_ref(cx, 2n))),
    () => xaAirOptBwKindDomP(xaAirOptBwUnref(vn, cx, 0n), b, cx, 64n)
  );
}

/** Root of SSA name `vn` through `h.refine` copies. */
export function xaAirOptBwUnref(vn: unknown, cx: unknown, d: bigint): unknown {
  const r = [sym("var"), vn];
  if (((d < 8n) &&
    al_equal(xaAirOptLoopDefOp(r, cx), "h.refine") &&
    al_truthy(xaAirOptLicmVarP(head(xaAirOptLoopDefArgs(r, cx)))))) {
    return xaAirOptBwUnref(nth(1n, head(xaAirOptLoopDefArgs(r, cx))), cx, al_wrap((d + 1n)));
  } else {
    return vn;
  }
}

/** True when operand `a` is the constant `k`. */
export function xaAirOptBwImmIsP(a: unknown, k: unknown): unknown {
  return al_equal(xaAirOptLoopImm(a), k);
}

/**
 * True when `b1` operand `c` tests that the value whose root is `vr` has a vector subtag:
 * `(l.eq (l.and (l.load i64 V -5) 248) K)` (either operand order) with K one of 56 88 104 136 184 248.
 */
export function xaAirOptBwSubtagTestP(c: unknown, vr: unknown, cx: unknown): unknown {
  const as = (al_equal(xaAirOptLoopDefOp(c, cx), "l.eq") ? xaAirOptLoopDefArgs(c, cx) : null);
  const k = ((!(xaListLen(as) === 2n)) ? null : (numberp(xaAirOptLoopImm(nth(1n, as))) ? xaAirOptLoopImm(nth(1n, as)) : xaAirOptLoopImm(nth(0n, as))));
  const x = (numberp(xaAirOptLoopImm(nth(1n, as))) ? nth(0n, as) : nth(1n, as));
  const ms = (al_equal(xaAirOptLoopDefOp(x, cx), "l.and") ? xaAirOptLoopDefArgs(x, cx) : null);
  const ld = ((!(xaListLen(ms) === 2n)) ? null : (al_truthy(xaAirOptBwImmIsP(nth(1n, ms), 248n)) ? nth(0n, ms) : (al_truthy(xaAirOptBwImmIsP(nth(0n, ms), 248n)) ? nth(1n, ms) : null)));
  const la = (al_equal(xaAirOptLoopDefOp(ld, cx), "l.load") ? xaAirOptLoopDefArgs(ld, cx) : null);
  return (
    al_truthy(xaAirOptLicmStrInP(al_str(k), ["56", "88", "104", "136", "184", "248"]))
      ? (
        (xaListLen(la) === 3n)
          ? (
            pairp(nth(0n, la))
              ? (
                al_equal(al_str(nth(1n, nth(0n, la))), "i64")
                  ? (
                    al_truthy(xaAirOptLicmVarP(nth(1n, la)))
                      ? (
                        al_truthy(xaAirOptBwImmIsP(nth(2n, la), -5n))
                          ? al_equal(xaAirOptBwUnref(nth(1n, nth(1n, la)), cx, 0n), vr)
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

/**
 * True when a dominator of block `b` (up to `n` steps) ends in a `br` whose true arm is the next block down the
 * dominator chain, entered from nowhere else, on a subtag test (xa-air-opt-bw-subtag-test-p) of the value rooted `vr`:
 * a value's kind never changes, so it is then a vector at `b`.
 */
export function xaAirOptBwKindDomP(vr: unknown, b: bigint, cx: unknown, n: bigint): unknown {
  const p = ((al_vec_ref(cx, 5n)).get(b) ?? null);
  const tm = (((p === null) || (p === b)) ? null : xaAirBlkTerm(xaAirOptBwBlk(p, cx)));
  const as = ((tm === null) ? null : xaAirTermArgs(tm));
  if (((tm === null) || (n <= 0n))) {
    return null;
  } else if ((al_equal(xaAirOptLicmOpstr(xaAirTermOp(tm)), "br") &&
    (xaListLen(as) === 3n) &&
    al_equal(xaAirOptBwRid(nth(1n, as), cx), b) &&
    (!(al_equal(xaAirOptBwRid(nth(2n, as), cx), b))) &&
    al_equal(((al_vec_ref(cx, 3n)).get(b) ?? null), [p]) &&
    al_truthy(xaAirOptBwSubtagTestP(nth(0n, as), vr, cx)))) {
    return true;
  } else {
    return xaAirOptBwKindDomP(vr, p, cx, al_wrap((n - 1n)));
  }
}

/**
 * True when operand `o` names the slow path of an inline packed-vector setter, `rt_fbip_<kind>_vec_set`, whose
 * result is as long as its first argument (`<kind>-vec-set` keeps the length) or which does not return.
 */
export function xaAirOptBwLsetP(o: unknown): unknown {
  return (
    pairp(o)
      ? (
        al_eq(head(o), sym("imm-sym"))
          ? xaAirOptLicmStrInP(
            al_str(nth(1n, o)),
            [
              "rt_fbip_f64_vec_set",
              "rt_fbip_i64_vec_set",
              "rt_fbip_i32_vec_set",
              "rt_fbip_f32_vec_set",
              "rt_fbip_u8_vec_set",
              "rt_fbip_u8_vec_set_u16",
              "rt_fbip_u8_vec_set_u32",
              "rt_fbip_u8_vec_set_u56"
            ]
          )
          : null
      )
      : null
  );
}

/**
 * Length root of SSA name `vn`: the value whose element count it shares, through `h.refine` copies, setter slow
 * paths (xa-air-opt-bw-lset-p) and block parameters whose incoming values all share one root; `vn` itself
 * otherwise. A parameter met again while it is being resolved (`stk`) keeps its own name, so a loop-carried vector
 * is its own root. The root of every value a parameter receives dominates each edge into it, so between the root's
 * definition and any use of the parameter the root is never redefined without the parameter being set again.
 */
export function xaAirOptBwLroot(vn: unknown, cx: unknown, d: bigint, stk: unknown): unknown {
  const p = xaAirOptBwPeel(vn, cx, 0n);
  if (((d > 6n) || al_truthy(xaAirOptLicmStrInP(p, stk)))) {
    return p;
  } else if ((xaAirOptLoopDefOp([sym("var"), p], cx) === null)) {
    return xaAirOptBwPlroot(p, cx, d, stk);
  } else {
    return p;
  }
}

/** Name `vn` past `h.refine` copies and setter slow paths (the steps of xa-air-opt-bw-lroot through instructions). */
export function xaAirOptBwPeel(vn: unknown, cx: unknown, d: bigint): unknown {
  const r = [sym("var"), vn];
  const op = ((d > 16n) ? null : xaAirOptLoopDefOp(r, cx));
  const as = ((op === null) ? null : xaAirOptLoopDefArgs(r, cx));
  if ((al_equal(op, "h.refine") && al_truthy(xaAirOptLicmVarP(head(as))))) {
    return xaAirOptBwPeel(nth(1n, head(as)), cx, al_wrap((d + 1n)));
  } else if ((al_equal(op, "call.rt") &&
    al_truthy(xaAirOptBwLsetP(head(as))) &&
    pairp(tail(as)) &&
    al_truthy(xaAirOptLicmVarP(nth(1n, as))))) {
    return xaAirOptBwPeel(nth(1n, nth(1n, as)), cx, al_wrap((d + 1n)));
  } else {
    return vn;
  }
}

/**
 * Length root of block parameter `vn` (xa-air-opt-bw-lroot): the root all its incoming values share, else `vn`. A
 * parameter of the entry block is its own root: the function's arguments reach it too, along no edge, and a self
 * tail call can make the entry block a loop header whose only edges are back edges (functions with handler blocks,
 * also entered along no edge, never reach this pass).
 */
export function xaAirOptBwPlroot(vn: unknown, cx: unknown, d: bigint, stk: unknown): unknown {
  const b = xaAirOptLoopDblk(vn, cx);
  const blk = ((numberp(b) && (!(b === 0n))) ? xaAirOptBwBlk(b, cx) : null);
  const j = ((blk === null) ? null : xaAirOptBwPidx(xaAirBlkParams(blk), vn, 0n));
  const args = (
    (j === null)
      ? null
      : xaAirOptBwInArgs(((al_vec_ref(cx, 3n)).get(b) ?? null), xaAirBlkName(blk), j, cx, null)
  );
  const ns = ((args === null) ? null : xaAirOptBwPeelAll(args, cx, null));
  const r = ((ns === null) ? null : xaAirOptBwLrootAll(ns, cx, al_wrap((d + 1n)), cons(vn, stk), null));
  if (stringp(r)) {
    return r;
  } else {
    return vn;
  }
}

/** Distinct names (xa-air-opt-bw-peel) of the operands `as`, onto `acc`; nil when one is not an SSA name. */
export function xaAirOptBwPeelAll(as: unknown, cx: unknown, acc: unknown): unknown {
  if ((as === null)) {
    return acc;
  } else if ((!al_truthy(xaAirOptLicmVarP(head(as))))) {
    return null;
  } else {
    const p = xaAirOptBwPeel(nth(1n, head(as)), cx, 0n);
    return xaAirOptBwPeelAll(tail(as), cx, (al_truthy(xaAirOptLicmStrInP(p, acc)) ? acc : cons(p, acc)));
  }
}

/** Index of parameter `vn` in the `(name type ...)` entries `ps`, counting from `j`, or nil. */
export function xaAirOptBwPidx(ps: unknown, vn: unknown, j: bigint): unknown {
  if ((ps === null)) {
    return null;
  } else if (al_equal(head(head(ps)), vn)) {
    return j;
  } else {
    return xaAirOptBwPidx(tail(ps), vn, al_wrap((j + 1n)));
  }
}

/**
 * Operands the edges from the predecessor blocks `ps` into block `bn` pass at parameter `j`, onto `acc`; nil when
 * a predecessor's terminator is not a `jump` or `br` or an edge passes no such operand.
 */
export function xaAirOptBwInArgs(ps: unknown, bn: unknown, j: bigint, cx: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return acc;
  } else {
    const tm = xaAirBlkTerm(xaAirOptBwBlk(head(ps), cx));
    const op = ((tm === null) ? "" : xaAirOptLicmOpstr(xaAirTermOp(tm)));
    const xs = (
      (al_equal(op, "jump") || al_equal(op, "br"))
        ? xaAirOptBwEdgeArgs(xaAirTermArgs(tm), bn, j, null)
        : null
    );
    if (((xs === null) || al_truthy(xaAirOptBwAnyNilP(xs)))) {
      return null;
    } else {
      return xaAirOptBwInArgs(tail(ps), bn, j, cx, xaAppendFast(xs, acc));
    }
  }
}

/** Operand `j` of every `blk-ref` operand of `os` targeting block `bn`, onto `acc` (nil for a missing operand). */
export function xaAirOptBwEdgeArgs(os: unknown, bn: unknown, j: bigint, acc: unknown): unknown {
  if ((!pairp(os))) {
    return acc;
  } else if ((al_truthy(xaAirOptLoopRefP(head(os))) && al_equal(nth(1n, head(os)), bn))) {
    return xaAirOptBwEdgeArgs(tail(os), bn, j, cons(((j < xaListLen(nth(2n, head(os)))) ? nth(j, nth(2n, head(os))) : null), acc));
  } else {
    return xaAirOptBwEdgeArgs(tail(os), bn, j, acc);
  }
}

/** True when some element of list `xs` is nil. */
export function xaAirOptBwAnyNilP(xs: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if ((head(xs) === null)) {
    return true;
  } else {
    return xaAirOptBwAnyNilP(tail(xs));
  }
}

/** Length root shared by every SSA name of `ns`, else nil. */
export function xaAirOptBwLrootAll(ns: unknown, cx: unknown, d: bigint, stk: unknown, r: unknown): unknown {
  if ((ns === null)) {
    return r;
  } else {
    const x = xaAirOptBwLroot(head(ns), cx, d, stk);
    if (((r === null) || al_equal(x, r))) {
      return xaAirOptBwLrootAll(tail(ns), cx, d, stk, x);
    } else {
      return null;
    }
  }
}

/** True when the facts of SSA value `vn` prove an immutable string, whose byte length at +6 never changes. */
export function xaAirOptBwStrP(vn: unknown, cx: unknown): unknown {
  return xaAirOptLicmStrKindP(xaAirOptLicmFactsOf(vn, al_vec_ref(cx, 2n)));
}

/**
 * Length root (xa-air-opt-bw-lroot) of S when operand `n` is `(l.load (type i64) S (i 6))` and that root is a string
 * proven by its facts (xa-air-opt-bw-str-p), so `n` is its byte length; else nil.
 */
export function xaAirOptBwStrCount(n: unknown, cx: unknown): unknown {
  const as = xaAirOptLoopDefArgs(n, cx);
  const vr = (
    (al_equal(xaAirOptLoopDefOp(n, cx), "l.load") &&
      (xaListLen(as) === 3n) &&
      pairp(nth(0n, as)) &&
      al_eq(head(nth(0n, as)), sym("imm-type")) &&
      al_equal(al_str(nth(1n, nth(0n, as))), "i64") &&
      al_truthy(xaAirOptLicmVarP(nth(1n, as))) &&
      al_equal(xaAirOptLoopImm(nth(2n, as)), 6n))
      ? xaAirOptBwLroot(nth(1n, nth(1n, as)), cx, 0n, null)
      : null
  );
  if ((stringp(vr) && al_truthy(xaAirOptBwStrP(vr, cx)))) {
    return vr;
  } else {
    return null;
  }
}

/**
 * Length root (xa-air-opt-bw-lroot) of V when operand `n` is `(l.load (type i64) V (i 3))` and that root is a vector
 * proven at block `b` (xa-air-opt-bw-vec-p), so `n` is its element count; else nil.
 */
export function xaAirOptBwCount(n: unknown, b: bigint, cx: unknown): unknown {
  const as = xaAirOptLoopDefArgs(n, cx);
  const vr = (
    (al_equal(xaAirOptLoopDefOp(n, cx), "l.load") &&
      (xaListLen(as) === 3n) &&
      pairp(nth(0n, as)) &&
      al_eq(head(nth(0n, as)), sym("imm-type")) &&
      al_equal(al_str(nth(1n, nth(0n, as))), "i64") &&
      al_truthy(xaAirOptLicmVarP(nth(1n, as))) &&
      al_equal(xaAirOptLoopImm(nth(2n, as)), 3n))
      ? xaAirOptBwLroot(nth(1n, nth(1n, as)), cx, 0n, null)
      : null
  );
  if ((stringp(vr) && al_truthy(xaAirOptBwVecP(vr, b, cx)))) {
    return vr;
  } else {
    return null;
  }
}

/**
 * `(V . lk)` of bound operand `n` of a check in block `b`: lk 'r/'rs for the raw length of a vector/string, 't/'ts for
 * that count shifted left by 3 (the bound of a tagged index). Nil for any other bound.
 */
export function xaAirOptBwBound(n: unknown, b: bigint, cx: unknown): unknown {
  const op = xaAirOptLoopDefOp(n, cx);
  const as = xaAirOptLoopDefArgs(n, cx);
  if ((al_equal(op, "l.shl") && (xaListLen(as) === 2n) && al_equal(xaAirOptLoopImm(nth(1n, as)), 3n))) {
    const v = xaAirOptBwCount(nth(0n, as), b, cx);
    if ((!(v === null))) {
      return cons(v, true);
    } else {
      const sv = xaAirOptBwStrCount(nth(0n, as), cx);
      if ((sv === null)) {
        return null;
      } else {
        return cons(sv, sym("ts"));
      }
    }
  } else if ((al_equal(op, "l.sub") && (xaListLen(as) === 2n) && al_truthy(xaAirOptLicmVarP(nth(0n, as))))) {
    const k = xaAirOptLoopImm(nth(1n, as));
    const v = xaAirOptBwCount(nth(0n, as), b, cx);
    if ((numberp(k) &&
      (k >= 1n) &&
      (k <= 15n) &&
      (!(v === null)) &&
      al_truthy(xaAirOptBwUleDomP(v, k, b, cx, 16n)))) {
      return cons(v, k);
    } else {
      return null;
    }
  } else {
    const v = xaAirOptBwCount(n, b, cx);
    if ((!(v === null))) {
      return cons(v, sym("r"));
    } else {
      const sv = xaAirOptBwStrCount(n, cx);
      if ((sv === null)) {
        return null;
      } else {
        return cons(sv, sym("rs"));
      }
    }
  }
}

/**
 * `(form root k)` of the index `a` of a check against a bound of shape `lk`: 't a tagged root + k (for 't/'ts bounds),
 * 's an untagged `(l.sar root+k 3)` (including `(l.add (l.sar W 3) d)` -> `root + (k + 8*d)` for |d| <= 131071),
 * 'p a raw root + k, 'c a constant k in [0, 2^31). Nil otherwise.
 */
export function xaAirOptBwForm(a: unknown, lk: unknown, cx: unknown): unknown {
  const l = xaAirOptBwLin(a, cx, 0n, 0n);
  if ((l === null)) {
    return null;
  } else if ((al_eq(lk, true) || al_eq(lk, sym("ts")))) {
    if ((head(l) === null)) {
      return null;
    } else {
      return [true, head(l), tail(l)];
    }
  } else if ((head(l) === null)) {
    if (((tail(l) >= 0n) && (tail(l) < 2147483648n))) {
      return [sym("c"), null, tail(l)];
    } else {
      return null;
    }
  } else {
    const r = [sym("var"), head(l)];
    const d = tail(l);
    const as = xaAirOptLoopDefArgs(r, cx);
    const w = (
      (numberp(d) &&
        (d >= -131071n) &&
        (d <= 131071n) &&
        al_equal(xaAirOptLoopDefOp(r, cx), "l.sar") &&
        (xaListLen(as) === 2n) &&
        al_equal(xaAirOptLoopImm(nth(1n, as)), 3n))
        ? xaAirOptBwLin(nth(0n, as), cx, al_wrap((d * 8n)), 0n)
        : null
    );
    if (((!(w === null)) && (!(head(w) === null)) && (tail(w) >= -1048576n) && (tail(w) <= 1048576n))) {
      return [sym("s"), head(w), tail(w)];
    } else {
      return [sym("p"), head(l), tail(l)];
    }
  }
}

/**
 * Bounds-check site of block `b`: its `br` tests `(l.ult A L)` defined in `b`, with a cold false arm and a non-cold
 * true arm, L a bound of xa-air-opt-bw-bound and A an index of xa-air-opt-bw-form. Returns
 * (b cname t-ref f-ref V lk form root k lname) or nil.
 */
export function xaAirOptBwSite(b: bigint, cx: unknown): unknown {
  const tm = xaAirBlkTerm(xaAirOptBwBlk(b, cx));
  const as = ((tm === null) ? null : xaAirTermArgs(tm));
  const ok = (
    (!(tm === null))
      ? (
        al_equal(xaAirOptLicmOpstr(xaAirTermOp(tm)), "br")
          ? (
            (xaListLen(as) === 3n)
              ? (
                al_truthy(xaAirOptLicmVarP(nth(0n, as)))
                  ? (
                    numberp(xaAirOptBwRid(nth(1n, as), cx))
                      ? (
                        al_truthy(xaAirOptBwColdP(xaAirOptBwRid(nth(2n, as), cx), cx))
                          ? (
                            al_bool((!(al_truthy(xaAirOptBwColdP(xaAirOptBwRid(nth(1n, as), cx), cx))))) &&
                            (
                              al_equal(xaAirOptLoopDblk(nth(1n, nth(0n, as)), cx), b) &&
                              al_equal(xaAirOptLoopDefOp(nth(0n, as), cx), "l.ult")
                            )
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
  const ca = (al_truthy(ok) ? xaAirOptLoopDefArgs(nth(0n, as), cx) : null);
  const bd = (
    ((xaListLen(ca) === 2n) && al_truthy(xaAirOptLicmVarP(nth(1n, ca))))
      ? xaAirOptBwBound(nth(1n, ca), b, cx)
      : null
  );
  const fm = ((bd === null) ? null : xaAirOptBwForm(nth(0n, ca), tail(bd), cx));
  if ((fm === null)) {
    return null;
  } else {
    return [
      b,
      nth(1n, nth(0n, as)),
      nth(1n, as),
      nth(2n, as),
      head(bd),
      tail(bd),
      nth(0n, fm),
      nth(1n, fm),
      nth(2n, fm),
      nth(1n, nth(1n, ca))
    ];
  }
}

/**
 * Group key of site `s`: the members of one group share the vector, the bound shape, the index form and the root.
 * Every part is length-prefixed (xa-air-opt-bw-kpart), so distinct parts never spell one key whatever the names hold.
 */
export function xaAirOptBwKey(s: unknown): unknown {
  return (xaAirOptBwKpart(nth(4n, s)) + xaAirOptBwKpart(al_str(nth(5n, s))) + xaAirOptBwKpart(al_str(nth(6n, s))) + xaAirOptBwKroot(nth(7n, s)));
}

/**
 * Sign key of site `s`: one per root over the byte offsets of a tagged root ('t, 's) or the element offsets of a raw
 * root ('p); nil for a constant index, which needs no lower bound.
 */
export function xaAirOptBwSkey(s: unknown): unknown {
  if ((al_eq(nth(6n, s), true) || al_eq(nth(6n, s), sym("s")))) {
    return ("B" + xaAirOptBwKroot(nth(7n, s)));
  } else if (al_eq(nth(6n, s), sym("p"))) {
    return ("E" + xaAirOptBwKroot(nth(7n, s)));
  } else {
    return null;
  }
}

/** String `x` as a key part: its length, a colon, then `x`, so a concatenation of parts parses back uniquely. */
export function xaAirOptBwKpart(x: unknown): unknown {
  return (numberToString(al_len(x)) + ":" + x);
}

/**
 * Index root `r` as a key part: `C` for none (a constant index), `V` and the part of an SSA name, `B` and the part of
 * the value of a `(bits x)` root.
 */
export function xaAirOptBwKroot(r: unknown): unknown {
  if ((r === null)) {
    return "C";
  } else if (stringp(r)) {
    return ("V" + xaAirOptBwKpart(r));
  } else {
    return ("B" + xaAirOptBwKpart(al_str(nth(1n, r))));
  }
}

/** True when every block of `ps` is one of the block ids `ok` or is cold. */
export function xaAirOptBwColdPredsP(ps: unknown, ok: unknown, cx: unknown): unknown {
  if ((ps === null)) {
    return true;
  } else if ((al_truthy(xaAirOptIntInListP(head(ps), ok)) || al_truthy(xaAirOptBwColdP(head(ps), cx)))) {
    return xaAirOptBwColdPredsP(tail(ps), ok, cx);
  } else {
    return null;
  }
}

/** Target block id of block `b`'s terminator when it is a plain `jump`, else nil. */
export function xaAirOptBwJumpTo(b: bigint, cx: unknown): unknown {
  const tm = xaAirBlkTerm(xaAirOptBwBlk(b, cx));
  const as = ((tm === null) ? null : xaAirTermArgs(tm));
  if (((!(tm === null)) &&
    al_equal(xaAirOptLicmOpstr(xaAirTermOp(tm)), "jump") &&
    (xaListLen(as) === 1n))) {
    return xaAirOptBwRid(nth(0n, as), cx);
  } else {
    return null;
  }
}

/** True when block `b` carries no attribute. */
export function xaAirOptBwBareP(b: bigint, cx: unknown): unknown {
  return al_bool((xaAirBlkAttrs(xaAirOptBwBlk(b, cx)) === null));
}

/**
 * Join of the two non-cold arms `x`, `y` of the branch ending block `b`: a diamond whose arms, each entered only from
 * `b`, jump to one block J, or a triangle whose arm entered only from `b` jumps to the other arm J. J is neither `b`
 * nor `h`, has no attribute and no non-cold predecessor but the diamond's. Nil otherwise.
 */
export function xaAirOptBwJoin(b: bigint, x: bigint, y: bigint, h: bigint, cx: unknown): unknown {
  const jx = xaAirOptBwJumpTo(x, cx);
  const jy = xaAirOptBwJumpTo(y, cx);
  const sx = (al_equal(((al_vec_ref(cx, 3n)).get(x) ?? null), [b]) ? xaAirOptBwBareP(x, cx) : null);
  const sy = (al_equal(((al_vec_ref(cx, 3n)).get(y) ?? null), [b]) ? xaAirOptBwBareP(y, cx) : null);
  const jp = ((al_truthy(sx) && al_truthy(sy) && numberp(jx) && al_equal(jx, jy)) ? cons(jx, [x, y]) : ((al_truthy(sx) && al_equal(jx, y)) ? cons(y, [b, x]) : ((al_truthy(sy) && al_equal(jy, x)) ? cons(x, [b, y]) : null)));
  if (((!(jp === null)) &&
    (!(head(jp) === b)) &&
    (!(head(jp) === h)) &&
    al_truthy(xaAirOptBwBareP(head(jp), cx)) &&
    al_truthy(xaAirOptBwColdPredsP(((al_vec_ref(cx, 3n)).get(head(jp)) ?? null), tail(jp), cx)))) {
    return head(jp);
  } else {
    return null;
  }
}

/**
 * Next hot-spine block after block `b` (never the head `h`): its sole non-cold successor (a jump target, or the
 * non-cold arm of a branch whose other arm is cold) when that block has no attributes and every other predecessor is
 * cold, or the join of a two-armed diamond or triangle (xa-air-opt-bw-join). Nil otherwise.
 */
export function xaAirOptBwNext(b: bigint, h: bigint, cx: unknown): unknown {
  const tm = xaAirBlkTerm(xaAirOptBwBlk(b, cx));
  const op = ((tm === null) ? "" : xaAirOptLicmOpstr(xaAirTermOp(tm)));
  const as = ((tm === null) ? null : xaAirTermArgs(tm));
  const x = ((al_equal(op, "br") && (xaListLen(as) === 3n)) ? xaAirOptBwRid(nth(1n, as), cx) : null);
  const y = ((al_equal(op, "br") && (xaListLen(as) === 3n)) ? xaAirOptBwRid(nth(2n, as), cx) : null);
  const cx1 = xaAirOptBwColdP(x, cx);
  const cy = xaAirOptBwColdP(y, cx);
  const r = ((al_equal(op, "jump") && (xaListLen(as) === 1n)) ? xaAirOptBwRid(nth(0n, as), cx) : (((x === null) || (y === null) || (x === y)) ? null : ((al_truthy(cy) && (!al_truthy(cx1))) ? x : ((al_truthy(cx1) && (!al_truthy(cy))) ? y : null))));
  if ((numberp(r) &&
    (!(r === b)) &&
    (!(r === h)) &&
    al_truthy(xaAirOptBwBareP(r, cx)) &&
    al_truthy(xaAirOptBwColdPredsP(((al_vec_ref(cx, 3n)).get(r) ?? null), [b], cx)))) {
    return r;
  } else if (((r === null) &&
    numberp(x) &&
    numberp(y) &&
    (!(x === y)) &&
    (!al_truthy(cx1)) &&
    (!al_truthy(cy)))) {
    return xaAirOptBwJoin(b, x, y, h, cx);
  } else {
    return null;
  }
}

/** Blocks of the hot spine from block `b` below head `h`, in order, within `nlim` blocks and `ilim` instructions. */
export function xaAirOptBwSpine(b: bigint, h: bigint, cx: unknown, nlim: bigint, ilim: bigint, acc: unknown): unknown {
  const nx = (((nlim <= 1n) || (ilim <= 0n)) ? null : xaAirOptBwNext(b, h, cx));
  if ((nx === null)) {
    return reverse(cons(b, acc));
  } else {
    return xaAirOptBwSpine(nx, h, cx, al_wrap((nlim - 1n)), al_wrap((ilim - al_len(xaAirBlkInsts(xaAirOptBwBlk(nx, cx))))), cons(b, acc));
  }
}

/** Sites of the spine blocks `bs`, in order. */
export function xaAirOptBwSites(bs: unknown, cx: unknown, acc: unknown): unknown {
  if ((bs === null)) {
    return reverse(acc);
  } else {
    const s = xaAirOptBwSite(head(bs), cx);
    return xaAirOptBwSites(tail(bs), cx, ((s === null) ? acc : cons(s, acc)));
  }
}

/** True when SSA value `vn` is available at the end of block `h`: defined in a block that dominates `h`. */
export function xaAirOptBwAvailP(vn: unknown, h: bigint, cx: unknown): unknown {
  const d = (stringp(vn) ? xaAirOptLoopDblk(vn, cx) : null);
  return (numberp(d) ? xaAirVDomP(d, h, al_vec_ref(cx, 5n)) : null);
}

/** True when index root `r` (an SSA name or `(bits x)`) is available at the end of block `h`. */
export function xaAirOptBwRootAvailP(r: unknown, h: bigint, cx: unknown): unknown {
  return xaAirOptBwAvailP((pairp(r) ? nth(1n, r) : r), h, cx);
}

/**
 * True when a guard at the end of head block `h` can evaluate member site `s`: its root is available there (or it
 * has none), and so is its bound, or else its vector/string, proven there too, whose count the guard then reads.
 */
export function xaAirOptBwEligP(s: unknown, h: bigint, cx: unknown): unknown {
  return (
    al_truthy(((nth(7n, s) === null) ? true : xaAirOptBwRootAvailP(nth(7n, s), h, cx)))
      ? (
        al_truthy(((!(numberp(nth(5n, s)))) ? true : xaAirOptBwUleDomP(nth(4n, s), nth(5n, s), h, cx, 16n)))
          ? al_or(
            xaAirOptBwAvailP(nth(9n, s), h, cx),
            () => (
              al_truthy(xaAirOptBwAvailP(nth(4n, s), h, cx))
                ? (
                  (al_eq(nth(5n, s), sym("rs")) || al_eq(nth(5n, s), sym("ts")))
                    ? xaAirOptBwStrP(nth(4n, s), cx)
                    : xaAirOptBwVecP(nth(4n, s), h, cx)
                )
                : null
            )
          )
          : null
      )
      : null
  );
}

/** Groups of the eligible sites `ss` as `(key . members)` in first-seen key order, members in spine order. */
export function xaAirOptBwGroups(ss: unknown, h: bigint, cx: unknown, gm: unknown, keys: unknown): unknown {
  if ((ss === null)) {
    return xaAirOptBwGroupList(reverse(keys), gm, null);
  } else if ((!((head(head(ss)) === h) || al_truthy(xaAirOptBwEligP(head(ss), h, cx))))) {
    return xaAirOptBwGroups(tail(ss), h, cx, gm, keys);
  } else {
    const k = xaAirOptBwKey(head(ss));
    const old = (gm.get(k) ?? null);
    return xaAirOptBwGroups(tail(ss), h, cx, mapPut(gm, k, cons(head(ss), ((old === null) ? null : old))), ((old === null) ? cons(k, keys) : keys));
  }
}

/** `(key . members)` pairs of the grouped sites, members back in spine order. */
export function xaAirOptBwGroupList(keys: unknown, gm: unknown, acc: unknown): unknown {
  if ((keys === null)) {
    return reverse(acc);
  } else {
    return xaAirOptBwGroupList(tail(keys), gm, cons(cons(head(keys), reverse((gm.get(head(keys)) ?? null))), acc));
  }
}

/** Member of `ss` with the greatest offset (the first such), or `best`. */
export function xaAirOptBwTop(ss: unknown, best: unknown): unknown {
  if ((ss === null)) {
    return best;
  } else if (((best === null) || (nth(8n, head(ss)) > nth(8n, best)))) {
    return xaAirOptBwTop(tail(ss), head(ss));
  } else {
    return xaAirOptBwTop(tail(ss), best);
  }
}

/** `(hi top-site)` conditions of the groups `gs`, skipping a group whose top member is the head check itself. */
export function xaAirOptBwHconds(gs: unknown, hs: unknown, acc: unknown): unknown {
  if ((gs === null)) {
    return acc;
  } else {
    const top = xaAirOptBwTop(tail(head(gs)), null);
    return xaAirOptBwHconds(tail(gs), hs, (
      ((top === null) || ((head(top) === head(hs)) && al_equal(nth(8n, top), nth(8n, hs))))
        ? acc
        : cons([sym("hi"), top], acc)
    ));
  }
}

/** Map sign key -> `(least-offset site . greatest offset)` over the members of groups `gs`, keys listed in `ord`. */
export function xaAirOptBwSmap(ss: unknown, sm: unknown, ord: unknown): unknown {
  if ((ss === null)) {
    return cons(sm, ord);
  } else {
    const s = head(ss);
    const sk = xaAirOptBwSkey(s);
    const old = ((sk === null) ? null : (sm.get(sk) ?? null));
    if ((sk === null)) {
      return xaAirOptBwSmap(tail(ss), sm, ord);
    } else if ((old === null)) {
      return xaAirOptBwSmap(tail(ss), mapPut(sm, sk, cons(s, nth(8n, s))), cons(sk, ord));
    } else {
      return xaAirOptBwSmap(tail(ss), mapPut(sm, sk, cons(
        ((nth(8n, s) < nth(8n, head(old))) ? s : head(old)),
        ((nth(8n, s) > tail(old)) ? nth(8n, s) : tail(old))
      )), ord);
    }
  }
}

/** Members of groups `gs`, concatenated. */
export function xaAirOptBwMembers(gs: unknown, acc: unknown): unknown {
  if ((gs === null)) {
    return acc;
  } else {
    return xaAirOptBwMembers(tail(gs), xaAppendFast(tail(head(gs)), acc));
  }
}

/**
 * `(sign site)` conditions for the sign keys `ks` of map `sm`, skipping a key the head check covers (same key, offset
 * no greater than the least) or the root's range facts prove non-negative over the key's offsets.
 */
export function xaAirOptBwSconds(ks: unknown, sm: unknown, hs: unknown, cx: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    const e = (sm.get(head(ks)) ?? null);
    const s = head(e);
    const hk = xaAirOptBwSkey(hs);
    const cov = (
      (al_equal(hk, head(ks)) && (nth(8n, hs) <= nth(8n, s)))
        ? true
        : xaAirOptBwNonnegP(nth(7n, s), nth(8n, s), tail(e), cx)
    );
    return xaAirOptBwSconds(tail(ks), sm, hs, cx, (al_truthy(cov) ? acc : cons([sym("sign"), s], acc)));
  }
}

/** Guard conditions of the groups `gs` under head site `hs`: one compare each on the hot path. */
export function xaAirOptBwConds(gs: unknown, hs: unknown, cx: unknown): unknown {
  const sm = xaAirOptBwSmap(xaAirOptBwMembers(gs, null), new Map(), null);
  return reverse(xaAirOptBwSconds(reverse(tail(sm)), head(sm), hs, cx, xaAirOptBwHconds(gs, hs, null)));
}

/** Hot-path compares saved by guarding the groups `gs`: their members, less the head check that stays, less the guard. */
export function xaAirOptBwGain(gs: unknown, hs: unknown, cx: unknown): unknown {
  return ((xaListLen(xaAirOptBwMembers(gs, null)) - 1n) - xaListLen(xaAirOptBwConds(gs, hs, cx)));
}

/**
 * Groups to guard: the head group, then each later group in spine order that raises the gain without a sign test of
 * another root (xa-air-opt-bw-foreign-sign-p).
 */
export function xaAirOptBwPick(gs: unknown, inc: unknown, hs: unknown, cx: unknown): unknown {
  if ((gs === null)) {
    return reverse(inc);
  } else {
    const with_ = xaAppendFast(inc, [head(gs)]);
    return xaAirOptBwPick(tail(gs), (
      ((xaAirOptBwGain(with_, hs, cx) > xaAirOptBwGain(inc, hs, cx)) &&
        (!(al_truthy(xaAirOptBwForeignSignP(xaAirOptBwConds(with_, hs, cx), xaAirOptBwSkey(hs))))))
        ? with_
        : inc
    ), hs, cx);
  }
}

/**
 * True when the conditions `cs` test the sign of a root other than the head's (sign key `hk`). Negative indices are
 * legitimate (a typed read wraps them, and code reads lane -1 of an unused slot), so such a test can fail on the hot
 * path every time, running the guard and then the whole original region; the head's own root reaches the region
 * only after its check has proven it non-negative, so only offsets below the head's can fail there.
 */
export function xaAirOptBwForeignSignP(cs: unknown, hk: unknown): unknown {
  if ((cs === null)) {
    return null;
  } else if ((al_eq(head(head(cs)), sym("sign")) && (!(al_equal(xaAirOptBwSkey(nth(1n, head(cs))), hk))))) {
    return true;
  } else {
    return xaAirOptBwForeignSignP(tail(cs), hk);
  }
}

/** `(lo . hi)` of a `(range LO HI)` fact in `fs`, or nil. */
export function xaAirOptBwRangeFact(fs: unknown): unknown {
  if ((fs === null)) {
    return null;
  } else if ((pairp(head(fs)) &&
    al_equal(al_str(head(head(fs))), "range") &&
    (xaListLen(head(fs)) === 3n) &&
    numberp(nth(1n, head(fs))) &&
    numberp(nth(2n, head(fs))))) {
    return cons(nth(1n, head(fs)), nth(2n, head(fs)));
  } else {
    return xaAirOptBwRangeFact(tail(fs));
  }
}

/** `(lo . hi)` when both lie within +-2^62, else nil. */
export function xaAirOptBwRok(lo: unknown, hi: unknown): unknown {
  if ((numberp(lo) &&
    numberp(hi) &&
    (lo <= hi) &&
    (lo >= -4611686018427387904n) &&
    (hi <= 4611686018427387904n))) {
    return cons(lo, hi);
  } else {
    return null;
  }
}

/**
 * Exact interval `(lo . hi)` of integer operand `a`: constants; the `l.val.bits` of a fixnum with a `(range LO HI)`
 * fact (eight times its range) or an `i64` with one; `l.add`, and `l.shl`/`l.mul`/`l.sar` of a non-negative interval
 * by a small constant. Nil when unbounded or beyond +-2^62.
 */
export function xaAirOptBwRng(a: unknown, cx: unknown, d: bigint): unknown {
  const c = xaAirOptLoopImm(a);
  if ((!(c === null))) {
    return xaAirOptBwRok(c, c);
  } else if (((!al_truthy(xaAirOptLicmVarP(a))) || (d > 6n))) {
    return null;
  } else {
    const op = xaAirOptLoopDefOp(a, cx);
    const as = xaAirOptLoopDefArgs(a, cx);
    const fs = xaAirOptLicmFactsOf(nth(1n, a), al_vec_ref(cx, 2n));
    if ((al_equal(op, "l.val.bits") &&
      (xaListLen(as) === 1n) &&
      al_truthy(xaAirOptLicmVarP(nth(0n, as))))) {
      return xaAirOptBwBitsRng(nth(1n, nth(0n, as)), cx);
    } else if ((!(xaAirOptBwRangeFact(fs) === null))) {
      if (al_equal(xaAirOptLicmTypeOf(nth(1n, a), al_vec_ref(cx, 2n)), "i64")) {
        const r = xaAirOptBwRangeFact(fs);
        return xaAirOptBwRok(head(r), tail(r));
      } else {
        return null;
      }
    } else if ((xaListLen(as) === 2n)) {
      return xaAirOptBwRng2(op, nth(0n, as), nth(1n, as), cx, d);
    } else {
      return null;
    }
  }
}

/** Interval of the raw word of fixnum value `x`: eight times its `(range LO HI)` fact, or nil. */
export function xaAirOptBwBitsRng(x: unknown, cx: unknown): unknown {
  const vf = xaAirOptLicmFactsOf(x, al_vec_ref(cx, 2n));
  const r = (al_truthy(xaAirOptLicmTagP(vf, "fix")) ? xaAirOptBwRangeFact(vf) : null);
  if ((r === null)) {
    return null;
  } else {
    return xaAirOptBwRok((8n * head(r)), (8n * tail(r)));
  }
}

/** Binary step of xa-air-opt-bw-rng. */
export function xaAirOptBwRng2(op: unknown, x: unknown, y: unknown, cx: unknown, d: bigint): unknown {
  const rx = xaAirOptBwRng(x, cx, al_wrap((d + 1n)));
  const c = xaAirOptLoopImm(y);
  const ry = ((rx === null) ? null : xaAirOptBwRng(y, cx, al_wrap((d + 1n))));
  if (((rx === null) || (ry === null))) {
    return null;
  } else if (al_equal(op, "l.add")) {
    return xaAirOptBwRok((head(rx) + head(ry)), (tail(rx) + tail(ry)));
  } else if (((c === null) || (head(rx) < 0n) || (c < 0n))) {
    return null;
  } else if ((al_equal(op, "l.shl") && (c <= 16n))) {
    return xaAirOptBwRok((head(rx) * xaAirOptKbPow2(c)), (tail(rx) * xaAirOptKbPow2(c)));
  } else if ((al_equal(op, "l.mul") && (c < 1048576n))) {
    return xaAirOptBwRok((head(rx) * c), (tail(rx) * c));
  } else if ((al_equal(op, "l.sar") && (c < 63n))) {
    return xaAirOptBwRok(xaAirOptKbSar(head(rx), c), xaAirOptKbSar(tail(rx), c));
  } else {
    return null;
  }
}

/** True when the range facts prove `root + kmin >= 0` with `root + kmax` below 2^62, so no offset of the key wraps. */
export function xaAirOptBwNonnegP(root: unknown, kmin: unknown, kmax: unknown, cx: unknown): unknown {
  const r = (stringp(root) ? xaAirOptBwRng([sym("var"), root], cx, 0n) : (pairp(root) ? xaAirOptBwBitsRng(nth(1n, root), cx) : null));
  return (
    al_bool((!(r === null))) &&
    (al_bool(((head(r) + kmin) >= 0n)) && al_bool(((tail(r) + kmax) < 4611686018427387904n)))
  );
}

/** Successor block ids of block `b`. */
export function xaAirOptBwSuccs(b: bigint, cx: unknown): unknown {
  return xaAirOptBlkSuccs(xaAirOptBwBlk(b, cx), al_vec_ref(cx, 1n));
}

/**
 * Blocks reached from work list `wl` without passing merge block `m`: `(rset . xset)`, rset holding the blocks with
 * successors and xset the successor-free ones. Nil when the walk meets head `h` or exceeds 320 blocks.
 */
export function xaAirOptBwWalk(wl: unknown, h: bigint, m: bigint, cx: unknown, rset: unknown, xset: unknown, n: bigint): unknown {
  if ((wl === null)) {
    return cons(rset, xset);
  } else if ((n > 320n)) {
    return null;
  } else if (((head(wl) === m) || rset.has(head(wl)) || xset.has(head(wl)))) {
    return xaAirOptBwWalk(tail(wl), h, m, cx, rset, xset, n);
  } else if ((head(wl) === h)) {
    return null;
  } else {
    const ss = xaAirOptBwSuccs(head(wl), cx);
    if ((ss === null)) {
      return xaAirOptBwWalk(tail(wl), h, m, cx, rset, mapPut(xset, head(wl), true), al_wrap((n + 1n)));
    } else {
      return xaAirOptBwWalk(xaAppendFast(ss, tail(wl)), h, m, cx, mapPut(rset, head(wl), true), xset, al_wrap((n + 1n)));
    }
  }
}

/** True when every block of `ps` is in `rset`. */
export function xaAirOptBwPredsInP(ps: unknown, rset: unknown): unknown {
  if ((ps === null)) {
    return true;
  } else if (rset.has(head(ps))) {
    return xaAirOptBwPredsInP(tail(ps), rset);
  } else {
    return null;
  }
}

/**
 * Splits the successor-free blocks `xs`: one that reads a value the region defines (`dm`) joins the region when only
 * region blocks precede it, one that reads none stays a shared exit. `(rset . shared)`, or nil when a block that
 * reads a region value has another predecessor.
 */
export function xaAirOptBwAbsorb(xs: unknown, cx: unknown, rset: unknown, dm: unknown, shared: unknown): unknown {
  if ((xs === null)) {
    return cons(rset, shared);
  } else if ((xaAirOptBwBlkUses(xaAirOptBwBlk(head(xs), cx), dm) === null)) {
    return xaAirOptBwAbsorb(tail(xs), cx, rset, dm, cons(head(xs), shared));
  } else if (al_truthy(xaAirOptBwPredsInP(((al_vec_ref(cx, 3n)).get(head(xs)) ?? null), rset))) {
    return xaAirOptBwAbsorb(tail(xs), cx, mapPut(rset, head(xs), true), dm, shared);
  } else {
    return null;
  }
}

/** True when instruction vector `insts` from `i` holds no catch, case or arena instruction. */
export function xaAirOptBwPlainInstsP(insts: readonly unknown[], i: bigint): unknown {
  if ((i >= al_len(insts))) {
    return true;
  } else {
    const op = xaAirOptLicmOpstr(xaAirInstOp(al_vec_ref(insts, i)));
    if ((al_equal(op, "h.case") ||
      al_truthy(stringEqAt(op, 0n, "h.catch")) ||
      al_truthy(stringEqAt(op, 0n, "h.arena")))) {
      return null;
    } else {
      return xaAirOptBwPlainInstsP(insts, al_wrap((i + 1n)));
    }
  }
}

/** True when attribute list `as` holds only `cold`. */
export function xaAirOptBwColdOnlyP(as: unknown): unknown {
  if ((as === null)) {
    return true;
  } else if (al_equal(al_str(head(as)), "cold")) {
    return xaAirOptBwColdOnlyP(tail(as));
  } else {
    return null;
  }
}

/**
 * True when each region block of `bs` has no attribute but `cold`, does not end in a `switch` and holds no catch,
 * case or arena instruction.
 */
export function xaAirOptBwRegionOkP(bs: unknown, cx: unknown): unknown {
  if ((bs === null)) {
    return true;
  } else {
    const blk = xaAirOptBwBlk(head(bs), cx);
    const tm = xaAirBlkTerm(blk);
    return (
      al_truthy(xaAirOptBwColdOnlyP(xaAirBlkAttrs(blk)))
        ? (
          (!((!(tm === null)) && al_equal(xaAirOptLicmOpstr(xaAirTermOp(tm)), "switch")))
            ? (
              al_truthy(xaAirOptBwPlainInstsP(xaAirBlkInsts(blk), 0n))
                ? xaAirOptBwRegionOkP(tail(bs), cx)
                : null
            )
            : null
        )
        : null
    );
  }
}

/** True when no block of `rset` dominates block `b` (walking its immediate dominators up to the entry). */
export function xaAirOptBwIdomsClearP(b: bigint, rset: unknown, idom: unknown, n: bigint): unknown {
  const p = (idom.get(b) ?? null);
  if (((n <= 0n) || (p === null) || (p === b))) {
    return al_bool((n > 0n));
  } else if (rset.has(p)) {
    return null;
  } else {
    return xaAirOptBwIdomsClearP(p, rset, idom, al_wrap((n - 1n)));
  }
}

/**
 * Blocks reachable from work list `wl` without entering head `h` or a block of `rset`, as `(seen . zset)` (maps to
 * t), zset holding the region blocks the walk reached; nil when more than `n` would have to be visited.
 */
export function xaAirOptBwAfter(wl: unknown, h: bigint, cx: unknown, rset: unknown, seen: unknown, zset: unknown, n: bigint): unknown {
  if ((wl === null)) {
    return cons(seen, zset);
  } else if ((n <= 0n)) {
    return null;
  } else if (((head(wl) === h) || seen.has(head(wl)) || zset.has(head(wl)))) {
    return xaAirOptBwAfter(tail(wl), h, cx, rset, seen, zset, n);
  } else if (rset.has(head(wl))) {
    return xaAirOptBwAfter(tail(wl), h, cx, rset, seen, mapPut(zset, head(wl), true), n);
  } else {
    return xaAirOptBwAfter(xaAppendFast(xaAirOptBwSuccs(head(wl), cx), tail(wl)), h, cx, rset, mapPut(seen, head(wl), true), zset, al_wrap((n - 1n)));
  }
}

/** Map of every SSA name the blocks `bs` define (parameters and instruction results) to t, built in-place via `!map`. */
/** @unique acc: !map, -> !map */
export function xaAirOptBwDefs(bs: unknown, cx: unknown, acc: ReadonlyMap<unknown, unknown>): ReadonlyMap<unknown, unknown> {
  if ((bs === null)) {
    return acc;
  } else {
    const blk = xaAirOptBwBlk(head(bs), cx);
    return xaAirOptBwDefs(tail(bs), cx, xaAirOptBwDefInsts(xaAirBlkInsts(blk), 0n, xaAirOptBwPutNames(xaAirBlkParams(blk), acc)));
  }
}

/** `acc` with the names of the `(name type ...)` entries `ds` mapped to t. */
/** @unique acc: !map, -> !map */
export function xaAirOptBwPutNames(ds: unknown, acc: ReadonlyMap<unknown, unknown>): ReadonlyMap<unknown, unknown> {
  if ((ds === null)) {
    return acc;
  } else {
    return xaAirOptBwPutNames(tail(ds), mapPut(acc, head(head(ds)), true));
  }
}

/** `acc` with the destinations of instructions `insts` from `i` mapped to t. */
/** @unique acc: !map, -> !map */
export function xaAirOptBwDefInsts(insts: readonly unknown[], i: bigint, acc: ReadonlyMap<unknown, unknown>): ReadonlyMap<unknown, unknown> {
  if ((i >= al_len(insts))) {
    return acc;
  } else {
    return xaAirOptBwDefInsts(insts, al_wrap((i + 1n)), xaAirOptBwPutNames(xaAirInstDsts(al_vec_ref(insts, i)), acc));
  }
}

/**
 * `acc` (a list) extended with the names of `dm` that operand `o` mentions, through block arguments, switch arms and
 * `len-of` fact operands.
 */
export function xaAirOptBwOpUses(o: unknown, dm: unknown, acc: unknown): unknown {
  if ((!pairp(o))) {
    return acc;
  } else if (al_eq(head(o), sym("var"))) {
    if (dm.has(nth(1n, o))) {
      return cons(nth(1n, o), acc);
    } else {
      return acc;
    }
  } else if (al_eq(head(o), sym("blk-ref"))) {
    return xaAirOptBwOpsUses(nth(2n, o), dm, acc);
  } else if (al_eq(head(o), sym("sw-arm"))) {
    return xaAirOptBwOpUses(nth(2n, o), dm, acc);
  } else if (al_eq(head(o), sym("imm-fact"))) {
    return xaAirOptBwFactUses(tail(o), dm, acc);
  } else {
    return acc;
  }
}

/** xa-air-opt-bw-op-uses over the operand list `os`. */
export function xaAirOptBwOpsUses(os: unknown, dm: unknown, acc: unknown): unknown {
  if ((!pairp(os))) {
    return acc;
  } else {
    return xaAirOptBwOpsUses(tail(os), dm, xaAirOptBwOpUses(head(os), dm, acc));
  }
}

/** `acc` extended with the names of `dm` that `len-of` facts in `fs` mention. */
export function xaAirOptBwFactUses(fs: unknown, dm: unknown, acc: unknown): unknown {
  if ((!pairp(fs))) {
    return acc;
  } else if ((pairp(head(fs)) &&
    al_equal(al_str(head(head(fs))), "len-of") &&
    pairp(tail(head(fs))) &&
    dm.has(nth(1n, head(fs))))) {
    return xaAirOptBwFactUses(tail(fs), dm, cons(nth(1n, head(fs)), acc));
  } else {
    return xaAirOptBwFactUses(tail(fs), dm, acc);
  }
}

/** `acc` extended with the names of `dm` that instructions `insts` from `i` read (operands and `len-of` facts). */
export function xaAirOptBwInstsUses(insts: readonly unknown[], i: bigint, dm: unknown, acc: unknown): unknown {
  if ((i >= al_len(insts))) {
    return acc;
  } else {
    const ins = al_vec_ref(insts, i);
    return xaAirOptBwInstsUses(insts, al_wrap((i + 1n)), dm, xaAirOptBwFactUses(xaAirInstFacts(ins), dm, xaAirOptBwOpsUses(xaAirInstArgs(ins), dm, acc)));
  }
}

/**
 * Names of `dm` that block `blk` reads: instruction operands, `len-of` facts of its parameters and instructions, and
 * its terminator's operands.
 */
export function xaAirOptBwBlkUses(blk: unknown, dm: unknown): unknown {
  const tm = xaAirBlkTerm(blk);
  return xaAirOptBwInstsUses(xaAirBlkInsts(blk), 0n, dm, xaAirOptBwParamUses(xaAirBlkParams(blk), dm, ((tm === null) ? null : xaAirOptBwOpsUses(xaAirTermArgs(tm), dm, null))));
}

/** `acc` extended with the names of `dm` that `len-of` facts of parameters `ps` mention. */
export function xaAirOptBwParamUses(ps: unknown, dm: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return acc;
  } else {
    return xaAirOptBwParamUses(tail(ps), dm, xaAirOptBwFactUses(xaAirVParamFacts(head(ps)), dm, acc));
  }
}

/**
 * Live-out values of the region: the names of `dm` read by the blocks `bs` (outside `rset`), in first-seen order.
 * Nil (failure) when a shared exit of `shared`, or a block merge block `m` does not dominate, reads one, or when a
 * live-out is a raw `ptr`. Only blocks reachable from `m` without passing the head, and the shared exits, can read
 * a region value (each read is dominated by its definition), so `bs` lists just those.
 */
export function xaAirOptBwLiveouts(bs: unknown, cx: unknown, rset: unknown, shared: unknown, m: bigint, dm: unknown, seen: unknown, acc: unknown): unknown {
  if ((bs === null)) {
    return cons(true, reverse(acc));
  } else if (rset.has(head(bs))) {
    return xaAirOptBwLiveouts(tail(bs), cx, rset, shared, m, dm, seen, acc);
  } else {
    const us = xaAirOptBwBlkUses(xaAirOptBwBlk(head(bs), cx), dm);
    if ((us === null)) {
      return xaAirOptBwLiveouts(tail(bs), cx, rset, shared, m, dm, seen, acc);
    } else if ((al_truthy(xaAirOptIntInListP(head(bs), shared)) ||
      (!(al_truthy(xaAirVDomP(m, head(bs), al_vec_ref(cx, 5n))))))) {
      return cons(null, null);
    } else {
      const r = xaAirOptBwAddNew(us, seen, acc, cx);
      if ((r === null)) {
        return cons(null, null);
      } else {
        return xaAirOptBwLiveouts(tail(bs), cx, rset, shared, m, dm, head(r), tail(r));
      }
    }
  }
}

/**
 * True when the live-outs `los` hold more than 6 `f64` values, or when they and the `f64` values live across the
 * region (defined in head block `h` or a dominator of it and read in `af`, the merge block and what it reaches)
 * number more than 10. Every such value stays live through both copies of the region, so where the vector registers
 * are that crowded the register allocator spills on the hot path, costing more than the saved compares.
 */
export function xaAirOptBwF64CrowdedP(los: unknown, af: unknown, h: bigint, cx: unknown): unknown {
  const nf = xaAirOptBwNf64(los, cx, 0n);
  return (
    al_bool((nf > 6n)) ||
    al_bool((al_wrap((nf + al_len(xaAirOptBwF64In(mapKeys(af), xaAirOptBwDoms(h, cx, new Map()), cx, new Map())))) > 10n))
  );
}

/** Map (to t) of block `b` and its dominators. */
export function xaAirOptBwDoms(b: bigint, cx: unknown, acc: unknown): unknown {
  const p = ((al_vec_ref(cx, 5n)).get(b) ?? null);
  if (((p === null) || (p === b) || acc.has(p))) {
    return mapPut(acc, b, true);
  } else {
    return xaAirOptBwDoms(p, cx, mapPut(acc, b, true));
  }
}

/** Map (to t) of the `f64` SSA names the blocks `bs` read that a block of `in` defines, added to `acc`. */
export function xaAirOptBwF64In(bs: unknown, in_: unknown, cx: unknown, acc: unknown): unknown {
  if ((bs === null)) {
    return acc;
  } else {
    const blk = xaAirOptBwBlk(head(bs), cx);
    const tm = xaAirBlkTerm(blk);
    return xaAirOptBwF64In(tail(bs), in_, cx, xaAirOptBwF64Insts(xaAirBlkInsts(blk), 0n, in_, cx, ((tm === null) ? acc : xaAirOptBwF64Ops(xaAirTermArgs(tm), in_, cx, acc))));
  }
}

/** xa-air-opt-bw-f64-in over the operands of instructions `insts` from `i`. */
export function xaAirOptBwF64Insts(insts: readonly unknown[], i: bigint, in_: unknown, cx: unknown, acc: unknown): unknown {
  if ((i >= al_len(insts))) {
    return acc;
  } else {
    return xaAirOptBwF64Insts(insts, al_wrap((i + 1n)), in_, cx, xaAirOptBwF64Ops(xaAirInstArgs(al_vec_ref(insts, i)), in_, cx, acc));
  }
}

/** xa-air-opt-bw-f64-in over the operand list `os`, through block arguments and switch arms. */
export function xaAirOptBwF64Ops(os: unknown, in_: unknown, cx: unknown, acc: unknown): unknown {
  if ((!pairp(os))) {
    return acc;
  } else {
    return xaAirOptBwF64Ops(tail(os), in_, cx, xaAirOptBwF64Op(head(os), in_, cx, acc));
  }
}

/** xa-air-opt-bw-f64-in of operand `o`. */
export function xaAirOptBwF64Op(o: unknown, in_: unknown, cx: unknown, acc: unknown): unknown {
  if ((!pairp(o))) {
    return acc;
  } else if (al_eq(head(o), sym("var"))) {
    const d = xaAirOptLoopDblk(nth(1n, o), cx);
    if (((!(acc.has(nth(1n, o)))) &&
      numberp(d) &&
      in_.has(d) &&
      al_equal(al_str(xaAirOptLicmTypeOf(nth(1n, o), al_vec_ref(cx, 2n))), "f64"))) {
      return mapPut(acc, nth(1n, o), true);
    } else {
      return acc;
    }
  } else if (al_eq(head(o), sym("blk-ref"))) {
    return xaAirOptBwF64Ops(nth(2n, o), in_, cx, acc);
  } else if (al_eq(head(o), sym("sw-arm"))) {
    return xaAirOptBwF64Ops(tail(tail(o)), in_, cx, acc);
  } else {
    return acc;
  }
}

/** Number of `f64` names in `los`. */
export function xaAirOptBwNf64(los: unknown, cx: unknown, acc: bigint): unknown {
  if ((los === null)) {
    return acc;
  } else if (al_equal(al_str(xaAirOptLicmTypeOf(head(los), al_vec_ref(cx, 2n))), "f64")) {
    return xaAirOptBwNf64(tail(los), cx, al_wrap((acc + 1n)));
  } else {
    return xaAirOptBwNf64(tail(los), cx, acc);
  }
}

/** `(seen . acc)` with the unseen names of `us` added to both, or nil when one is a raw `ptr`. */
export function xaAirOptBwAddNew(us: unknown, seen: unknown, acc: unknown, cx: unknown): unknown {
  if ((us === null)) {
    return cons(seen, acc);
  } else if (seen.has(head(us))) {
    return xaAirOptBwAddNew(tail(us), seen, acc, cx);
  } else if (al_equal(al_str(xaAirOptLicmTypeOf(head(us), al_vec_ref(cx, 2n))), "ptr")) {
    return null;
  } else {
    return xaAirOptBwAddNew(tail(us), mapPut(seen, head(us), true), cons(head(us), acc), cx);
  }
}

/** Last site of `ss` whose group key is one of the guarded groups `gs`, or `best`. */
export function xaAirOptBwLast(ss: unknown, gs: unknown, best: unknown): unknown {
  if ((ss === null)) {
    return best;
  } else if (al_truthy(xaAirOptBwGkeyInP(xaAirOptBwKey(head(ss)), gs))) {
    return xaAirOptBwLast(tail(ss), gs, head(ss));
  } else {
    return xaAirOptBwLast(tail(ss), gs, best);
  }
}

/** True when `k` keys one of the groups `gs`. */
export function xaAirOptBwGkeyInP(k: unknown, gs: unknown): unknown {
  if ((gs === null)) {
    return null;
  } else if (al_equal(head(head(gs)), k)) {
    return true;
  } else {
    return xaAirOptBwGkeyInP(k, tail(gs));
  }
}

/** Map of the member blocks of groups `gs` other than head `h` to t. */
export function xaAirOptBwMemSet(ss: unknown, h: bigint, acc: unknown): unknown {
  if ((ss === null)) {
    return acc;
  } else if ((head(head(ss)) === h)) {
    return xaAirOptBwMemSet(tail(ss), h, acc);
  } else {
    return xaAirOptBwMemSet(tail(ss), h, mapPut(acc, head(head(ss)), true));
  }
}

/**
 * Versioning plan of head check block `h`: #(h head-site conds merge rset shared live-outs members recheck), or nil
 * when no group selection saves a compare or no merge block among the first 4 spine blocks past the last member
 * closes a valid region. `recheck` is nil, or `(region-block-names . region-defs)` for xa-air-opt-bw-zcheck-blks.
 */
export function xaAirOptBwPlan(h: bigint, cx: unknown): unknown {
  const bs = xaAirOptBwSpine(h, h, cx, 192n, 1600n, null);
  const ss = xaAirOptBwSites(bs, cx, null);
  const hs = head(ss);
  const gs = (
    ((hs === null) || (!(head(hs) === h)) || (tail(ss) === null))
      ? null
      : xaAirOptBwGroups(ss, h, cx, new Map(), null)
  );
  const h0 = ((gs === null) ? null : xaAirOptBwHeadGroup(gs, xaAirOptBwKey(hs)));
  const inc = ((h0 === null) ? null : xaAirOptBwPick(xaAirOptBwOtherGroups(gs, head(h0), null), [h0], hs, cx));
  const last = (((inc === null) || (xaAirOptBwGain(inc, hs, cx) < 1n)) ? null : xaAirOptBwLast(ss, inc, null));
  const after = (((last === null) || (head(last) === h)) ? null : tail(xaAirOptBwFrom(bs, head(last))));
  if (((last === null) || (head(last) === h))) {
    return null;
  } else {
    return xaAirOptBwTryMs(((after === null) ? [xaAirOptBwRid(nth(2n, last), cx)] : after), 4n, h, hs, inc, xaAirOptBwMembers(inc, null), al_wrap((24n + al_wrap((24n * xaAirOptBwGain(inc, hs, cx))))), cx, null);
  }
}

/** Suffix of list `bs` starting at element `b`. */
export function xaAirOptBwFrom(bs: unknown, b: bigint): unknown {
  if ((bs === null)) {
    return null;
  } else if ((head(bs) === b)) {
    return bs;
  } else {
    return xaAirOptBwFrom(tail(bs), b);
  }
}

/**
 * First valid region plan over the merge candidates `ms` (at most `n` of them) whose region holds at most `ilim`
 * instructions (a budget the plan's gain scales, bounding the code each saved compare duplicates), preferring one
 * that needs no recheck (xa-air-opt-bw-zcheck-blks) to `alt`, the first one that does.
 */
export function xaAirOptBwTryMs(ms: unknown, n: bigint, h: bigint, hs: unknown, inc: unknown, mems: unknown, ilim: bigint, cx: unknown, alt: unknown): unknown {
  if (((ms === null) || (n <= 0n) || (!numberp(head(ms))))) {
    return alt;
  } else {
    const pl = xaAirOptBwPlanRegion(h, hs, inc, head(ms), mems, ilim, cx);
    if ((pl === null)) {
      return xaAirOptBwTryMs(tail(ms), al_wrap((n - 1n)), h, hs, inc, mems, ilim, cx, alt);
    } else if ((al_vec_ref(pl, 8n) === null)) {
      return pl;
    } else {
      return xaAirOptBwTryMs(tail(ms), al_wrap((n - 1n)), h, hs, inc, mems, ilim, cx, ((alt === null) ? pl : alt));
    }
  }
}

/** The group of `gs` keyed `k`, or nil. */
export function xaAirOptBwHeadGroup(gs: unknown, k: unknown): unknown {
  if ((gs === null)) {
    return null;
  } else if (al_equal(head(head(gs)), k)) {
    return head(gs);
  } else {
    return xaAirOptBwHeadGroup(tail(gs), k);
  }
}

/** Groups of `gs` other than the one keyed `k`, in order. */
export function xaAirOptBwOtherGroups(gs: unknown, k: unknown, acc: unknown): unknown {
  if ((gs === null)) {
    return reverse(acc);
  } else if (al_equal(head(head(gs)), k)) {
    return xaAirOptBwOtherGroups(tail(gs), k, acc);
  } else {
    return xaAirOptBwOtherGroups(tail(gs), k, cons(head(gs), acc));
  }
}

/**
 * Region half of xa-air-opt-bw-plan for head `h`, head site `hs`, groups `inc` with members `mems` and merge block
 * `m`: the region is everything reached from the head's true arm before `m`, at most `ilim` instructions. Only
 * region blocks may precede `m`, and no region block may dominate `h`, so values the original copy reads from earlier
 * region blocks are never taken from around a loop. The original copy may have other entries (a shared slow path
 * from above the head); when one is reachable from `m` without passing `h`, the plan asks the rounds to recheck the
 * versioned function (xa-air-opt-bw-zcheck-blks) before keeping it. At most 16 live-outs, and few `f64` ones where the
 * vector registers are crowded (xa-air-opt-bw-f64-crowded-p).
 */
export function xaAirOptBwPlanRegion(h: bigint, hs: unknown, inc: unknown, m: bigint, mems: unknown, ilim: bigint, cx: unknown): unknown {
  const w = xaAirOptBwWalk([xaAirOptBwRid(nth(2n, hs), cx)], h, m, cx, new Map(), new Map(), 0n);
  const wk = ((w === null) ? null : mapKeys(head(w)));
  const wOk = (al_bool((!(w === null))) && al_bool((xaAirOptBwNinsts(wk, cx, 0n) <= ilim)));
  const dm = (al_truthy(wOk) ? xaAirOptBwDefs(wk, cx, new Map()) : null);
  const ab = (al_truthy(wOk) ? xaAirOptBwAbsorb(mapKeys(tail(w)), cx, head(w), dm, null) : null);
  const rset = ((ab === null) ? null : head(ab));
  const sameRset = (al_bool((!(ab === null))) && al_bool((al_len(rset) === al_len(head(w)))));
  const rl = ((ab === null) ? null : (al_truthy(sameRset) ? wk : mapKeys(rset)));
  const ok = (
    (!(ab === null))
      ? (
        al_truthy(xaAirOptBwPredsInP(((al_vec_ref(cx, 3n)).get(m) ?? null), rset))
          ? (
            al_truthy((al_truthy(sameRset) ? sameRset : al_bool((xaAirOptBwNinsts(rl, cx, 0n) <= ilim))))
              ? (
                al_truthy(xaAirOptBwMemsInP(mems, rset, h))
                  ? (
                    al_truthy(xaAirOptBwRegionOkP(rl, cx))
                      ? xaAirOptBwIdomsClearP(h, rset, al_vec_ref(cx, 5n), al_len(al_vec_ref(cx, 0n)))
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
  const af = (
    al_truthy(ok)
      ? xaAirOptBwAfter(xaAirOptBwSuccs(m, cx), h, cx, rset, mapPut(new Map(), m, true), new Map(), al_len(al_vec_ref(cx, 0n)))
      : null
  );
  const dr = ((af === null) ? null : (al_truthy(sameRset) ? dm : xaAirOptBwDefs(rl, cx, new Map())));
  const lo = (
    (af === null)
      ? null
      : xaAirOptBwLiveouts(xaAppendFast(tail(ab), mapKeys(head(af))), cx, rset, tail(ab), m, dr, new Map(), null)
  );
  if (((lo === null) ||
    (!al_truthy(head(lo))) ||
    (xaListLen(tail(lo)) > 16n) ||
    al_truthy(xaAirOptBwF64CrowdedP(tail(lo), head(af), h, cx)))) {
    return null;
  } else {
    return [
      h,
      hs,
      xaAirOptBwConds(inc, hs, cx),
      m,
      rset,
      tail(ab),
      tail(lo),
      xaAirOptBwMemSet(mems, h, new Map()),
      ((al_len(tail(af)) === 0n) ? null : cons(xaAirOptBwBlkNamesOf(rl, cx, null), dr))
    ];
  }
}

/** Names of the block ids `bs`. */
export function xaAirOptBwBlkNamesOf(bs: unknown, cx: unknown, acc: unknown): unknown {
  if ((bs === null)) {
    return acc;
  } else {
    return xaAirOptBwBlkNamesOf(tail(bs), cx, cons(xaAirBlkName(xaAirOptBwBlk(head(bs), cx)), acc));
  }
}

/**
 * True when, in the versioned function of context `cx`, every use in the original region blocks named `rns` of a
 * value the region defines (map `dm`) is dominated by its definition. Plans whose merge block can reach region
 * blocks again (a shared slow path entering the region from above the head, run on a later loop trip) need this:
 * since no region block dominates the head, a definition that dominates a use here also ran after the last hot copy
 * before it, so no original block reads a value that only the hot copy computed.
 */
export function xaAirOptBwZcheckBlks(rns: unknown, dm: unknown, cx: unknown): unknown {
  if ((rns === null)) {
    return true;
  } else {
    const b = ((al_vec_ref(cx, 1n)).get(head(rns)) ?? null);
    const us = (numberp(b) ? xaAirOptBwBlkUses(xaAirOptBwBlk(b, cx), dm) : null);
    return (
      numberp(b)
        ? (al_truthy(xaAirOptBwZusesOk(us, b, cx)) ? xaAirOptBwZcheckBlks(tail(rns), dm, cx) : null)
        : null
    );
  }
}

/** True when the definition of each SSA name of `us` dominates block `b`. */
export function xaAirOptBwZusesOk(us: unknown, b: bigint, cx: unknown): unknown {
  if ((us === null)) {
    return true;
  } else {
    const d = xaAirOptLoopDblk(head(us), cx);
    return (
      numberp(d)
        ? (al_truthy(xaAirVDomP(d, b, al_vec_ref(cx, 5n))) ? xaAirOptBwZusesOk(tail(us), b, cx) : null)
        : null
    );
  }
}

/** Total instruction count of the blocks `bs`. */
export function xaAirOptBwNinsts(bs: unknown, cx: unknown, acc: bigint): unknown {
  if ((bs === null)) {
    return acc;
  } else {
    return xaAirOptBwNinsts(tail(bs), cx, al_wrap((acc + al_len(xaAirBlkInsts(xaAirOptBwBlk(head(bs), cx))))));
  }
}

/** True when every member site of `ss` other than the head `h` lies in `rset`. */
export function xaAirOptBwMemsInP(ss: unknown, rset: unknown, h: bigint): unknown {
  if ((ss === null)) {
    return true;
  } else if (((head(head(ss)) === h) || rset.has(head(head(ss))))) {
    return xaAirOptBwMemsInP(tail(ss), rset, h);
  } else {
    return null;
  }
}

/**
 * Next head check after the blocks of RPO list `rpo`: the first non-cold site block not listed in `failed` (block
 * names) whose plan exists. Returns `(plan . failed)`, the failed set extended with every head tried in vain.
 */
export function xaAirOptBwFind(rpo: unknown, cx: unknown, failed: unknown, budget: bigint): unknown {
  if (((rpo === null) || (budget <= 0n))) {
    return cons(null, failed);
  } else {
    const b = head(rpo);
    const nm = xaAirBlkName(xaAirOptBwBlk(b, cx));
    const try_ = (
      al_bool((!failed.has(nm))) &&
      (
        al_bool((!(al_truthy(xaAirOptBwColdP(b, cx))))) &&
        al_bool((!(xaAirOptBwSite(b, cx) === null)))
      )
    );
    const pl = (al_truthy(try_) ? xaAirOptBwPlan(b, cx) : null);
    if ((!(pl === null))) {
      return cons(pl, failed);
    } else if (al_truthy(try_)) {
      return xaAirOptBwFind(tail(rpo), cx, mapPut(failed, nm, true), al_wrap((budget - 1n)));
    } else {
      return xaAirOptBwFind(tail(rpo), cx, failed, budget);
    }
  }
}

/** True when no key in map `m` starts with `pfx` (O(|m|) unordered `map-fold`, zero `map-keys` sort). */
export function xaAirOptBwPfxFreeM(m: unknown, pfx: string): boolean {
  return al_map_fold(((ok, k, _v) => {
    if ((al_truthy(ok) && al_truthy(stringEqAt((stringp(k) ? k : al_str(k)), 0n, pfx)))) {
      return null;
    } else {
      return ok;
    }
  }), true, m);
}

/**
 * Prefix `bw<k>#` that starts no block name and no SSA name of the function, from `k` up. When `fresh` (the function
 * held no name starting `bw` before round 0, so only the rounds' own `bw<j>#` names, j < k, can start so), `bw<k>#`
 * itself without a scan.
 */
export function xaAirOptBwPickPfx(k: bigint, cx: unknown, fresh: unknown): unknown {
  const pfx = ("bw" + al_str(k) + "#");
  if ((al_truthy(fresh) ||
    (al_truthy(xaAirOptBwPfxFreeM(al_vec_ref(cx, 1n), pfx)) &&
      al_truthy(xaAirOptBwPfxFreeM(al_vec_ref(cx, 2n), pfx))))) {
    return pfx;
  } else {
    return xaAirOptBwPickPfx(al_wrap((k + 1n)), cx, null);
  }
}

/**
 * Operand `o` with SSA names renamed through `vren` (name -> operand) and block names through `bren` (name -> name),
 * through block arguments, switch arms and `len-of` fact operands.
 */
export function xaAirOptBwRenOp(o: unknown, vren: unknown, bren: unknown): unknown {
  if ((!pairp(o))) {
    return o;
  } else if (al_eq(head(o), sym("var"))) {
    const h = (vren.get(nth(1n, o)) ?? null);
    if ((h === null)) {
      return o;
    } else {
      return h;
    }
  } else if (al_eq(head(o), sym("blk-ref"))) {
    const nb = (bren.get(nth(1n, o)) ?? null);
    return [sym("blk-ref"), ((nb === null) ? nth(1n, o) : nb), xaAirOptBwRenOps(nth(2n, o), vren, bren, null)];
  } else if (al_eq(head(o), sym("sw-arm"))) {
    return cons(sym("sw-arm"), cons(nth(1n, o), xaAirOptBwRenOps(tail(tail(o)), vren, bren, null)));
  } else if (al_eq(head(o), sym("imm-fact"))) {
    return cons(sym("imm-fact"), xaAirOptBwRenFacts(tail(o), vren, null));
  } else {
    return o;
  }
}

/** xa-air-opt-bw-ren-op over the operand list `os`. */
export function xaAirOptBwRenOps(os: unknown, vren: unknown, bren: unknown, acc: unknown): unknown {
  if ((!pairp(os))) {
    return reverse(acc);
  } else {
    return xaAirOptBwRenOps(tail(os), vren, bren, cons(xaAirOptBwRenOp(head(os), vren, bren), acc));
  }
}

/** Facts `fs` with the value named by each `len-of` fact renamed through `vren`. */
export function xaAirOptBwRenFacts(fs: unknown, vren: unknown, acc: unknown): unknown {
  if ((!pairp(fs))) {
    return reverse(acc);
  } else if ((pairp(head(fs)) &&
    al_equal(al_str(head(head(fs))), "len-of") &&
    pairp(tail(head(fs))) &&
    vren.has(nth(1n, head(fs))))) {
    return xaAirOptBwRenFacts(tail(fs), vren, cons([head(head(fs)), nth(1n, (vren.get(nth(1n, head(fs))) ?? null))], acc));
  } else {
    return xaAirOptBwRenFacts(tail(fs), vren, cons(head(fs), acc));
  }
}

/** `(name type ...)` entries `ds` renamed through `vren` (their facts too). */
export function xaAirOptBwRenDefs(ds: unknown, vren: unknown, acc: unknown): unknown {
  if ((ds === null)) {
    return reverse(acc);
  } else {
    const d = head(ds);
    const h = (vren.get(head(d)) ?? null);
    const nm = ((h === null) ? head(d) : nth(1n, h));
    return xaAirOptBwRenDefs(tail(ds), vren, cons(
      (
        pairp(tail(tail(d)))
          ? [nm, nth(1n, d), xaAirOptBwRenFacts(nth(2n, d), vren, null)]
          : [nm, nth(1n, d)]
      ),
      acc
    ));
  }
}

/** Instructions `insts` from `i` with destinations, operands and `len-of` facts renamed through `vren`/`bren`. */
export function xaAirOptBwRenInsts(insts: readonly unknown[], i: bigint, vren: unknown, bren: unknown, acc: unknown): unknown {
  if ((i >= al_len(insts))) {
    return xaAirListToVec(reverse(acc));
  } else {
    const ins = al_vec_ref(insts, i);
    return xaAirOptBwRenInsts(insts, al_wrap((i + 1n)), vren, bren, cons(
      xaAirMkInst(
        xaAirOptBwRenDefs(xaAirInstDsts(ins), vren, null),
        xaAirInstOp(ins),
        xaAirOptBwRenOps(xaAirInstArgs(ins), vren, bren, null),
        xaAirOptBwRenFacts(xaAirInstFacts(ins), vren, null),
        xaAirInstSrc(ins),
        xaAirInstAttrs(ins)
      ),
      acc
    ));
  }
}

/**
 * Terminator operands `as` renamed through `vren`/`bren`, each edge to merge block `mname` given the extra arguments
 * `extra` after its own.
 */
export function xaAirOptBwRenTargs(as: unknown, vren: unknown, bren: unknown, mname: unknown, extra: unknown, acc: unknown): unknown {
  if ((!pairp(as))) {
    return reverse(acc);
  } else if ((al_truthy(xaAirOptLoopRefP(head(as))) && al_equal(nth(1n, head(as)), mname))) {
    return xaAirOptBwRenTargs(tail(as), vren, bren, mname, extra, cons(
      [sym("blk-ref"), mname, xaAppendFast(xaAirOptBwRenOps(nth(2n, head(as)), vren, bren, null), extra)],
      acc
    ));
  } else {
    return xaAirOptBwRenTargs(tail(as), vren, bren, mname, extra, cons(xaAirOptBwRenOp(head(as), vren, bren), acc));
  }
}

/** Terminator `tm` renamed through xa-air-opt-bw-ren-targs. */
export function xaAirOptBwRenTerm(tm: unknown, vren: unknown, bren: unknown, mname: unknown, extra: unknown): unknown {
  if ((tm === null)) {
    return null;
  } else {
    return xaAirMkTerm(
      xaAirTermOp(tm),
      xaAirOptBwRenTargs(xaAirTermArgs(tm), vren, bren, mname, extra, null),
      xaAirTermSrc(tm),
      xaAirTermAttrs(tm)
    );
  }
}

/**
 * `(insts . operand)` of the word `root + k` (the root itself when k is 0) emitted as `gname` (a `(bits x)` root as
 * `gname`b first), insts reversed onto `acc`.
 */
export function xaAirOptBwGAdd(root: unknown, k: unknown, gname: unknown, acc: unknown): unknown {
  const acc1 = (
    pairp(root)
      ? cons(
        xaAirMkInst([[(gname + "b"), "i64"]], "l.val.bits", [[sym("var"), nth(1n, root)]], null, null, null),
        acc
      )
      : acc
  );
  const r = (pairp(root) ? [sym("var"), (gname + "b")] : [sym("var"), root]);
  if (al_equal(k, 0n)) {
    return cons(acc1, r);
  } else {
    return cons(
      cons(xaAirMkInst([[gname, "i64"]], "l.add", [r, [sym("imm-i"), k]], null, null, null), acc1),
      [sym("var"), gname]
    );
  }
}

/**
 * `(insts . operand)` of site `s`'s bound at head `h`: its own bound when available there, else the count word of its
 * vector (+3) or string (+6) (shifted left by 3 for a 't/'ts bound) emitted as `gname` and `gname`s.
 */
export function xaAirOptBwGBound(s: unknown, h: bigint, cx: unknown, gname: unknown, acc: unknown): unknown {
  if (al_truthy(xaAirOptBwAvailP(nth(9n, s), h, cx))) {
    return cons(acc, [sym("var"), nth(9n, s)]);
  } else {
    const lk = nth(5n, s);
    const off = ((al_eq(lk, sym("rs")) || al_eq(lk, sym("ts"))) ? 6n : 3n);
    const ld = xaAirMkInst(
      [[gname, "i64"]],
      "l.load",
      [[sym("imm-type"), "i64"], [sym("var"), nth(4n, s)], [sym("imm-i"), off]],
      null,
      null,
      null
    );
    const op2 = ((al_eq(lk, true) || al_eq(lk, sym("ts"))) ? "l.shl" : (numberp(lk) ? "l.sub" : null));
    if ((op2 === null)) {
      return cons(cons(ld, acc), [sym("var"), gname]);
    } else {
      return cons(
        cons(
          xaAirMkInst(
            [[(gname + "s"), "i64"]],
            op2,
            [[sym("var"), gname], [sym("imm-i"), (numberp(lk) ? lk : 3n)]],
            null,
            null,
            null
          ),
          cons(ld, acc)
        ),
        [sym("var"), (gname + "s")]
      );
    }
  }
}

/**
 * Instructions of guard condition `cd` at head `h` with fresh names `gp`<...>, ending in the `b1` named `gp`c:
 * `(hi s)` is `A(kmax) <u L` of site s, `(sign s)` is `root + kmin >= 0`.
 */
export function xaAirOptBwGInsts(cd: unknown, h: bigint, cx: unknown, gp: unknown): unknown {
  const s = nth(1n, cd);
  const form = nth(6n, s);
  const cn = (gp + "c");
  const ix = (al_eq(form, sym("c")) ? cons(null, [sym("imm-i"), nth(8n, s)]) : (al_eq(head(cd), sym("sign")) ? xaAirOptBwGAdd(nth(7n, s), nth(8n, s), (gp + "a"), null) : (al_eq(form, sym("s")) ? (() => {
    const a = xaAirOptBwGAdd(nth(7n, s), nth(8n, s), (gp + "a"), null);
    return cons(
      cons(
        xaAirMkInst([[(gp + "x"), "i64"]], "l.sar", [tail(a), [sym("imm-i"), 3n]], null, null, null),
        head(a)
      ),
      [sym("var"), (gp + "x")]
    );
  })() : xaAirOptBwGAdd(nth(7n, s), nth(8n, s), (gp + "a"), null))));
  if (al_eq(head(cd), sym("sign"))) {
    return reverse(cons(xaAirMkInst([[cn, "b1"]], "l.ge", [tail(ix), [sym("imm-i"), 0n]], null, null, null), head(ix)));
  } else {
    const bd = xaAirOptBwGBound(s, h, cx, (gp + "n"), head(ix));
    return reverse(cons(xaAirMkInst([[cn, "b1"]], "l.ult", [tail(ix), tail(bd)], null, null, null), head(bd)));
  }
}

/**
 * Guard blocks `gpfx`<i> for conditions `cds` (numbered from `i`): each tests one condition and falls back to the
 * head's original true arm `tref`; the last enters the hot copy through `hot`. Returns the blocks in order.
 */
export function xaAirOptBwGBlocks(cds: unknown, i: bigint, h: bigint, cx: unknown, gpfx: unknown, tref: unknown, hot: unknown, acc: unknown): unknown {
  if ((cds === null)) {
    return reverse(acc);
  } else {
    const gp = (gpfx + al_str(i));
    const next = ((tail(cds) === null) ? hot : [sym("blk-ref"), (gpfx + al_str(al_wrap((i + 1n)))), null]);
    const blk = xaAirMkBlk(
      -1n,
      gp,
      null,
      xaAirListToVec(xaAirOptBwGInsts(head(cds), h, cx, gp)),
      xaAirMkTerm("br", [[sym("var"), (gp + "c")], next, tref], null, null),
      null
    );
    return xaAirOptBwGBlocks(tail(cds), al_wrap((i + 1n)), h, cx, gpfx, tref, hot, cons(blk, acc));
  }
}

/**
 * Hot copy of region block `blk`: names renamed through `vren`/`bren`, a member's check (`mem-p`) folded to a jump to
 * its true arm, edges to merge block `mname` extended with `extra` (the copies of the live-out values).
 */
export function xaAirOptBwCloneBlk(blk: unknown, memP: unknown, vren: unknown, bren: unknown, mname: unknown, extra: unknown): unknown {
  const tm = xaAirBlkTerm(blk);
  const ntm = (
    al_truthy(memP)
      ? xaAirMkTerm(
        "jump",
        xaAirOptBwRenTargs([nth(1n, xaAirTermArgs(tm))], vren, bren, mname, extra, null),
        xaAirTermSrc(tm),
        null
      )
      : xaAirOptBwRenTerm(tm, vren, bren, mname, extra)
  );
  return xaAirMkBlk(
    -1n,
    (bren.get(xaAirBlkName(blk)) ?? null),
    xaAirOptBwRenDefs(xaAirBlkParams(blk), vren, null),
    xaAirOptBwRenInsts(xaAirBlkInsts(blk), 0n, vren, bren, null),
    ntm,
    xaAirBlkAttrs(blk)
  );
}

/** Original region block `blk`, now the cold fallback: edges to merge block `mname` pass the live-out values `extra`. */
export function xaAirOptBwColdBlk(blk: unknown, mname: unknown, extra: unknown): unknown {
  const as = xaAirBlkAttrs(blk);
  return xaAirMkBlk(
    -1n,
    xaAirBlkName(blk),
    xaAirBlkParams(blk),
    xaAirBlkInsts(blk),
    xaAirOptBwRenTerm(xaAirBlkTerm(blk), new Map(), new Map(), mname, extra),
    (al_truthy(xaAirOptLicmTagP(as, "cold")) ? as : cons("cold", as))
  );
}

/** Block `blk` outside the region with live-out reads renamed through `mren` (unchanged when `mren` is empty). */
export function xaAirOptBwOutBlk(blk: unknown, mren: unknown): unknown {
  if ((al_len(mren) === 0n)) {
    return blk;
  } else {
    return xaAirMkBlk(
      -1n,
      xaAirBlkName(blk),
      xaAirOptBwRenDefs(xaAirBlkParams(blk), mren, null),
      xaAirOptBwRenInsts(xaAirBlkInsts(blk), 0n, mren, new Map(), null),
      xaAirOptBwRenTerm(xaAirBlkTerm(blk), mren, new Map(), "", null),
      xaAirBlkAttrs(blk)
    );
  }
}

/**
 * Rename maps `(vren . bren)` sending each name defined in, and each block of, the region blocks `bs` to its `cp`
 * prefixed copy.
 */
export function xaAirOptBwRenMaps(bs: unknown, cx: unknown, cp: unknown, vren: unknown, bren: unknown): unknown {
  if ((bs === null)) {
    return cons(vren, bren);
  } else {
    const blk = xaAirOptBwBlk(head(bs), cx);
    const dm = xaAirOptBwDefs([head(bs)], cx, new Map());
    return xaAirOptBwRenMaps(tail(bs), cx, cp, xaAirOptBwPfxVars(mapKeys(dm), cp, vren), mapPut(bren, xaAirBlkName(blk), (cp + xaAirBlkName(blk))));
  }
}

/** `vren` with each name of `ns` sent to `(var cp<name>)`. */
export function xaAirOptBwPfxVars(ns: unknown, cp: unknown, vren: unknown): unknown {
  if ((ns === null)) {
    return vren;
  } else {
    return xaAirOptBwPfxVars(tail(ns), cp, mapPut(vren, head(ns), [sym("var"), (cp + head(ns))]));
  }
}

/**
 * Facts `fs` of a live-out minus the allocation-site facts (`young`, `unique`, `noescape`) a merged parameter cannot
 * keep and the `len-of` facts naming a value of `dm` (the region's definitions) that `mren` does not rename.
 */
export function xaAirOptBwMergeFacts(fs: unknown, mren: unknown, dm: unknown, acc: unknown): unknown {
  if ((!pairp(fs))) {
    return reverse(acc);
  } else if (al_truthy((() => {
    const k = al_str((pairp(head(fs)) ? head(head(fs)) : head(fs)));
    return (
      al_equal(k, "young") ||
      (
        al_equal(k, "unique") ||
        (
          al_equal(k, "noescape") ||
          (
            al_equal(k, "len-of") &&
            (
              pairp(head(fs)) &&
              (
                pairp(tail(head(fs))) &&
                (al_bool(dm.has(nth(1n, head(fs)))) && al_bool((!(mren.has(nth(1n, head(fs)))))))
              )
            )
          )
        )
      )
    );
  })())) {
    return xaAirOptBwMergeFacts(tail(fs), mren, dm, acc);
  } else {
    return xaAirOptBwMergeFacts(tail(fs), mren, dm, cons(head(fs), acc));
  }
}

/**
 * Merge parameters `(mp<v> type facts)` for the live-out values `los`. A `len-of` fact naming a value the region
 * defines (`dm`) that is no live-out is dropped: that value does not dominate the merge block, and a live-out it names
 * is renamed to its own merge parameter.
 */
export function xaAirOptBwMergeParams(los: unknown, mp: unknown, cx: unknown, mren: unknown, dm: unknown, acc: unknown): unknown {
  if ((los === null)) {
    return reverse(acc);
  } else {
    const vn = head(los);
    return xaAirOptBwMergeParams(tail(los), mp, cx, mren, dm, cons(
      [
        (mp + vn),
        xaAirOptLicmTypeOf(vn, al_vec_ref(cx, 2n)),
        xaAirOptBwRenFacts(xaAirOptBwMergeFacts(xaAirOptLicmFactsOf(vn, al_vec_ref(cx, 2n)), mren, dm, null), mren, null)
      ],
      acc
    ));
  }
}

/** Operands `(var x)` for each name of `ns` renamed through `ren` (identity when absent). */
export function xaAirOptBwVarOps(ns: unknown, ren: unknown, acc: unknown): unknown {
  if ((ns === null)) {
    return reverse(acc);
  } else {
    return xaAirOptBwVarOps(tail(ns), ren, cons(
      (() => {
        const h = (ren.get(head(ns)) ?? null);
        if ((h === null)) {
          return [sym("var"), head(ns)];
        } else {
          return h;
        }
      })(),
      acc
    ));
  }
}

/**
 * Region blocks the hot copy reaches from work list `wl` (a map `acc` of block ids): every successor in `rset`, but only
 * the true arm of a member check (`mems`), whose other arm the copy folds away.
 */
export function xaAirOptBwHotSet(wl: unknown, rset: unknown, mems: unknown, cx: unknown, acc: unknown): unknown {
  if ((wl === null)) {
    return acc;
  } else if ((acc.has(head(wl)) || (!rset.has(head(wl))))) {
    return xaAirOptBwHotSet(tail(wl), rset, mems, cx, acc);
  } else if (mems.has(head(wl))) {
    const tm = xaAirBlkTerm(xaAirOptBwBlk(head(wl), cx));
    return xaAirOptBwHotSet(cons(xaAirOptBwRid(nth(1n, xaAirTermArgs(tm)), cx), tail(wl)), rset, mems, cx, mapPut(acc, head(wl), true));
  } else {
    return xaAirOptBwHotSet(xaAppendFast(xaAirOptBwSuccs(head(wl), cx), tail(wl)), rset, mems, cx, mapPut(acc, head(wl), true));
  }
}

/** Hot copies of the region blocks of `blocks` from block `b` on, in order, members (`mems`) folded. */
export function xaAirOptBwClones(blocks: readonly unknown[], b: bigint, rset: unknown, mems: unknown, vren: unknown, bren: unknown, mname: unknown, extra: unknown, acc: unknown): unknown {
  if ((b >= al_len(blocks))) {
    return reverse(acc);
  } else {
    return xaAirOptBwClones(blocks, al_wrap((b + 1n)), rset, mems, vren, bren, mname, extra, (
      rset.has(b)
        ? cons(xaAirOptBwCloneBlk(al_vec_ref(blocks, b), al_bool(mems.has(b)), vren, bren, mname, extra), acc)
        : acc
    ));
  }
}

/** `acc` with the elements of `xs` consed on in order, so that the final reverse keeps their order. */
export function xaAirOptBwRevOnto(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else {
    return xaAirOptBwRevOnto(tail(xs), cons(head(xs), acc));
  }
}

/**
 * Blocks of the versioned function from block `b` on: head `h` with terminator `hterm` followed by the guard blocks
 * and the hot copy (`after`), merge block `m` with the new parameters `mps`, every other block with its live-out reads
 * renamed through `mren`, and last the region blocks as cold fallbacks (`colds`, reversed), out of the hot code's way.
 */
export function xaAirOptBwAssemble(blocks: readonly unknown[], b: bigint, h: bigint, hterm: unknown, after: unknown, rset: unknown, m: bigint, mps: unknown, mname: unknown, extra: unknown, mren: unknown, acc: unknown, colds: unknown): unknown {
  if ((b >= al_len(blocks))) {
    return xaAirOptBwRevOnto(acc, reverse(colds));
  } else {
    const blk = al_vec_ref(blocks, b);
    if (rset.has(b)) {
      return xaAirOptBwAssemble(blocks, al_wrap((b + 1n)), h, hterm, after, rset, m, mps, mname, extra, mren, acc, cons(xaAirOptBwColdBlk(blk, mname, extra), colds));
    } else {
      return xaAirOptBwAssemble(blocks, al_wrap((b + 1n)), h, hterm, after, rset, m, mps, mname, extra, mren, ((b === h) ? xaAirOptBwRevOnto(after, cons(
        xaAirMkBlk(
          -1n,
          xaAirBlkName(blk),
          xaAirBlkParams(blk),
          xaAirBlkInsts(blk),
          hterm,
          xaAirBlkAttrs(blk)
        ),
        acc
      )) : ((b === m) ? (() => {
        const ob = xaAirOptBwOutBlk(blk, mren);
        return cons(
          xaAirMkBlk(
            -1n,
            xaAirBlkName(ob),
            xaAppendFast(xaAirBlkParams(ob), mps),
            xaAirBlkInsts(ob),
            xaAirBlkTerm(ob),
            xaAirBlkAttrs(ob)
          ),
          acc
        );
      })() : cons(xaAirOptBwOutBlk(blk, mren), acc))), colds);
    }
  }
}

/** Names of the blocks `bs`. */
export function xaAirOptBwBlkNames(bs: unknown, acc: unknown): unknown {
  if ((bs === null)) {
    return acc;
  } else {
    return xaAirOptBwBlkNames(tail(bs), cons(xaAirBlkName(head(bs)), acc));
  }
}

/**
 * Applies plan `pl` (xa-air-opt-bw-plan) of round `k` to `fn` with context `cx` (`fresh` as in
 * xa-air-opt-bw-pick-pfx). Returns `(new-fn . names)`, names being the head and guard blocks, which later rounds must
 * not take as heads again.
 */
export function xaAirOptBwApply(fn: unknown, cx: unknown, pl: unknown, k: bigint, fresh: unknown): unknown {
  const h = al_vec_ref(pl, 0n);
  const hs = al_vec_ref(pl, 1n);
  const m = al_vec_ref(pl, 3n);
  const rset = al_vec_ref(pl, 4n);
  const los = al_vec_ref(pl, 6n);
  const blocks = al_vec_ref(cx, 0n);
  const pfx = xaAirOptBwPickPfx(k, cx, fresh);
  const rm = xaAirOptBwRenMaps(mapKeys(rset), cx, (pfx + "c"), new Map(), new Map());
  const mren = xaAirOptBwPfxVars(los, (pfx + "m"), new Map());
  const mname = xaAirBlkName(al_vec_ref(blocks, m));
  const hotRef = head(xaAirOptBwRenTargs([nth(2n, hs)], head(rm), tail(rm), "", null, null));
  const gbs = xaAirOptBwGBlocks(al_vec_ref(pl, 2n), 1n, h, cx, (pfx + "g"), nth(2n, hs), hotRef, null);
  const htm = xaAirBlkTerm(al_vec_ref(blocks, h));
  const hterm = xaAirMkTerm(
    "br",
    [
      [sym("var"), nth(1n, hs)],
      ((gbs === null) ? hotRef : [sym("blk-ref"), (pfx + "g1"), null]),
      nth(3n, hs)
    ],
    xaAirTermSrc(htm),
    xaAirTermAttrs(htm)
  );
  const hot = xaAirOptBwClones(blocks, 0n, xaAirOptBwHotSet([xaAirOptBwRid(nth(2n, hs), cx)], rset, al_vec_ref(pl, 7n), cx, new Map()), al_vec_ref(pl, 7n), head(rm), tail(rm), mname, xaAirOptBwVarOps(los, head(rm), null), null);
  const all = xaAirOptBwAssemble(blocks, 0n, h, hterm, xaAppendFast(gbs, hot), rset, m, xaAirOptBwMergeParams(los, (pfx + "m"), cx, mren, head(rm), null), mname, xaAirOptBwVarOps(los, new Map(), null), mren, null, null);
  return cons(
    xaAirOptRebuildFn(fn, xaAirListToVec(all)),
    cons(xaAirBlkName(al_vec_ref(blocks, h)), xaAirOptBwBlkNames(gbs, null))
  );
}

/** `m` with each string of `xs` mapped to t. */
export function xaAirOptBwPutStrs(xs: unknown, m: unknown): unknown {
  if ((xs === null)) {
    return m;
  } else {
    return xaAirOptBwPutStrs(tail(xs), mapPut(m, head(xs), true));
  }
}

/**
 * Rounds of xa-air-opt-bw-fn from round `n` while the block count stays within `cap`: each versions the region of the
 * first head in RPO (skipping the blocks named in `failed`) whose plan saves a compare. `fresh` is nil in round 0 and
 * computed there (xa-air-opt-bw-pick-pfx); `cx0` is the context of `fn` when a recheck already computed it, else nil.
 */
export function xaAirOptBwRounds(fn: unknown, n: bigint, cap: bigint, failed: unknown, fresh: unknown, cx0: unknown): unknown {
  if (((n >= 24n) || (al_len(xaAirFnBlocks(fn)) > cap))) {
    return fn;
  } else {
    const cx = ((cx0 === null) ? xaAirOptBwCx(fn) : cx0);
    const fr = xaAirOptBwFind(al_vec_ref(cx, 4n), cx, failed, 256n);
    const fr0 = (((head(fr) === null) || (n > 0n)) ? fresh : (
      al_truthy(xaAirOptBwPfxFreeM(al_vec_ref(cx, 1n), "bw"))
        ? xaAirOptBwPfxFreeM(al_vec_ref(cx, 2n), "bw")
        : null
    ));
    if ((head(fr) === null)) {
      return fn;
    } else {
      const pl = head(fr);
      const ar = xaAirOptBwApply(fn, cx, pl, n, fr0);
      const zc = al_vec_ref(pl, 8n);
      const cx2 = ((zc === null) ? null : xaAirOptBwCx(head(ar)));
      if (((zc === null) || al_truthy(xaAirOptBwZcheckBlks(head(zc), tail(zc), cx2)))) {
        return xaAirOptBwRounds(head(ar), al_wrap((n + 1n)), cap, xaAirOptBwPutStrs(tail(ar), tail(fr)), fr0, cx2);
      } else {
        return xaAirOptBwRounds(fn, al_wrap((n + 1n)), cap, mapPut(tail(fr), xaAirBlkName(xaAirOptBwBlk(al_vec_ref(pl, 0n), cx)), true), fr0, cx);
      }
    }
  }
}

/**
 * Cleanup of a versioned function: xa-air-opt-l-fn-core without its known-bits, dominator-propagation and guard
 * positioning passes, which already ran on the code the copies came from. Strength reduction, jump threading,
 * block-parameter elimination with jump merging, GVN, diamond fusion, pruning, DCE and allocation coalescing merge
 * each hot copy's straight-line blocks and share the guard's index words with it.
 */
export function xaAirOptBwTidy(fn: unknown): unknown {
  const blocks0 = xaAirFnBlocks(fn);
  const valtbl0 = xaAirFnValtbl(fn);
  const blkidx0 = xaAirFnBlkidx(fn);
  const sr = xaAirOptLSrWithRpoOpt(blocks0, valtbl0, blkidx0, null);
  const hc = nth(3n, sr);
  const tr = xaAirOptLJumpThreadCoreOpt(nth(0n, sr), hc);
  const sc = xaAirOptLSimpCfgCore(
    head(tr),
    blocks0,
    blkidx0,
    valtbl0,
    ((al_truthy(tail(tr)) || al_truthy(hc)) ? null : nth(2n, sr)),
    hc,
    hc
  );
  const gv = xaAirOptGvnJt(nth(0n, sc), nth(1n, sc), nth(3n, sc), null, valtbl0, null, hc);
  const tr1 = (al_truthy(nth(2n, gv)) ? xaAirOptLJumpThreadCoreOpt(head(gv), hc) : cons(head(gv), null));
  const fd = xaAirOptLFuseDiamondsCore(head(tr1), nth(1n, sc), null, hc);
  const pr = xaAirOptPruneUnreachableWithRpo(
    head(fd),
    nth(1n, sc),
    ((al_truthy(tail(tr1)) || al_truthy(tail(fd))) ? null : nth(3n, gv))
  );
  const dr = xaAirOptDceAfterPrune(pr, hc);
  const cr = xaAirOptLCoalesceBlks(head(dr), 0n, al_len(head(dr)), null, null);
  return xaAirOptRebuildFnBi(fn, head(cr), nth(1n, pr));
}

/** True when instructions `insts` below index `i` define `cn` by an `l.ult`. */
export function xaAirOptBwUltDefP(insts: readonly unknown[], i: bigint, cn: unknown): unknown {
  const ds = ((i < 0n) ? null : xaAirInstDsts(al_vec_ref(insts, i)));
  if ((i < 0n)) {
    return null;
  } else if ((pairp(ds) && al_equal(head(head(ds)), cn))) {
    return al_equal(xaAirOptLicmOpstr(xaAirInstOp(al_vec_ref(insts, i))), "l.ult");
  } else {
    return xaAirOptBwUltDefP(insts, al_wrap((i - 1n)), cn);
  }
}

/**
 * True when at least `k` blocks of `blocks` from `b` on end in a `br` on an `l.ult` of their own, the shape of every
 * bounds check: a cheap filter before the pass computes any CFG facts.
 */
export function xaAirOptBwHasChecksP(blocks: readonly unknown[], b: bigint, k: bigint): unknown {
  if ((k <= 0n)) {
    return true;
  } else if ((b >= al_len(blocks))) {
    return null;
  } else {
    const blk = al_vec_ref(blocks, b);
    const tm = xaAirBlkTerm(blk);
    const as = ((tm === null) ? null : xaAirTermArgs(tm));
    const hit = (
      (!(tm === null))
        ? (
          al_equal(xaAirOptLicmOpstr(xaAirTermOp(tm)), "br")
            ? (
              pairp(as)
                ? (
                  al_truthy(xaAirOptLicmVarP(head(as)))
                    ? xaAirOptBwUltDefP(xaAirBlkInsts(blk), al_wrap((al_len(xaAirBlkInsts(blk)) - 1n)), nth(1n, head(as)))
                    : null
                )
                : null
            )
            : null
        )
        : null
    );
    return xaAirOptBwHasChecksP(blocks, al_wrap((b + 1n)), (al_truthy(hit) ? al_wrap((k - 1n)) : k));
  }
}

/**
 * Straight-line bounds-check window coalescing of one `loop-opt` AIR-L function (see the section notes). A function
 * with exception handlers, under 3 or over 3000 blocks, or fewer than two bounds-check shaped branches is returned
 * unchanged, a versioned one after xa-air-opt-bw-tidy.
 */
export function xaAirOptBwFn(fn: unknown): unknown {
  const blocks = xaAirFnBlocks(fn);
  const nb = al_len(blocks);
  if (((nb < 3n) ||
    (nb > 3000n) ||
    (!al_truthy(xaAirOptLoopEnabledP(fn))) ||
    (!(al_truthy(xaAirOptBwHasChecksP(blocks, 0n, 2n)))) ||
    al_truthy(xaAirOptHasHandlerP(blocks, 0n, nb)))) {
    return fn;
  } else {
    const r = xaAirOptBwRounds(fn, 0n, al_wrap((al_wrap((nb * 4n)) + 256n)), new Map(), null, null);
    if (al_eq(r, fn)) {
      return fn;
    } else {
      return xaAirOptBwTidy(r);
    }
  }
}

/** Rebase arm `name` of a tagged f64 read at index word `w` against count `n`, entering `ld` (or the shared trap). */
export function xaAirOptBwStRb(name: unknown, w: unknown, ld: unknown): unknown {
  return ("    (block " + name + " () (attrs cold)\n" + "      (= (" + name + "r i64) (l.sar " + w + " (i 3)))\n      (= (" + name + "s i64) (l.add " + name + "r n))\n" + "      (= (" + name + "k b1) (l.ult " + name + "s n))\n      (= (" + name + "o i64) (l.shl " + name + "s (i 3)))\n" + "      (br " + name + "k (" + ld + " " + name + "o) oob))\n");
}

/** Read of lane word `w` of `v` in block `blk`: its check `cname`, then the load block `ld` (parameter `p`) holding `x`. */
export function xaAirOptBwStRd(blk: unknown, w: unknown, cname: unknown, ld: unknown, p: unknown, x: unknown, body: unknown): unknown {
  return ("      (= (" + cname + " b1) (l.ult " + w + " l))\n      (br " + cname + " (" + ld + " " + w + ") " + blk + "rb))\n" + xaAirOptBwStRb((blk + "rb"), w, ld) + "    (block " + ld + " ((" + p + " i64))\n      (= (" + x + " f64) (l.loadx (type f64) v " + p + " (i 1) (i 11)))\n" + body);
}

/**
 * Header and entry block of window fixture `name`: f64 vector `v`, fixnum base `b`, its word `w`, the count `n` and
 * the tagged bound `l`.
 */
export function xaAirOptBwStHd(name: unknown): unknown {
  return ("  (func " + name + " ((v val ((kind f64-vec))) (b val (fix))) -> (f64)\n" + "    (attrs (effects read trap noreturn) loop-opt)\n" + "    (block entry ((v val ((kind f64-vec))) (b val (fix)))\n" + "      (= (w i64) (l.val.bits b))\n      (= (n i64) (l.load (type i64) v (i 3)))\n" + "      (= (l i64) (l.shl n (i 3)))\n");
}

/**
 * Window fixtures: `bw_xyz` reads lanes b, b+1, b+2 (versioned: two hot checks), `bw_two` lanes b, b+1 (kept: no
 * compare to save), `bw_desc` lanes b+2, b+1, b (versioned with a sign test), and `bw_join` lanes b, b+1, b+2 whose
 * middle read has a slow arm joining after the window, so the merge point must move past that join.
 */
export function xaAirOptBwStSrc(): unknown {
  const tl = "    (block oob () (attrs cold)\n      (trap (sym bounds))))\n";
  return (xaAirOptBwStHd("bw_xyz") + xaAirOptBwStRd("entry", "w", "c0", "ld0", "p0", "x0", "      (= (w1 i64) (l.add w (i 8)))\n") + xaAirOptBwStRd("ld0", "w1", "c1", "ld1", "p1", "x1", "      (= (w2 i64) (l.add w (i 16)))\n") + xaAirOptBwStRd("ld1", "w2", "c2", "ld2", "p2", "x2", "      (= (t0 f64) (l.fadd x1 x2))\n      (= (t1 f64) (l.fadd x0 t0))\n      (ret t1))\n") + tl + xaAirOptBwStHd("bw_two") + xaAirOptBwStRd("entry", "w", "c0", "ld0", "p0", "x0", "      (= (w1 i64) (l.add w (i 8)))\n") + xaAirOptBwStRd("ld0", "w1", "c1", "ld1", "p1", "x1", "      (= (t1 f64) (l.fadd x0 x1))\n      (ret t1))\n") + tl + xaAirOptBwStHd("bw_desc") + "      (= (w2 i64) (l.add w (i 16)))\n" + xaAirOptBwStRd("entry", "w2", "c2", "ld2", "p2", "x2", "      (= (w1 i64) (l.add w (i 8)))\n") + xaAirOptBwStRd("ld2", "w1", "c1", "ld1", "p1", "x1", "") + xaAirOptBwStRd("ld1", "w", "c0", "ld0", "p0", "x0", "      (= (t0 f64) (l.fadd x1 x2))\n      (= (t1 f64) (l.fadd x0 t0))\n      (ret t1))\n") + tl + xaAirOptBwStHd("bw_join") + xaAirOptBwStRd("entry", "w", "c0", "ld0", "p0", "x0", "      (= (w1 i64) (l.add w (i 8)))\n") + "      (= (c1 b1) (l.ult w1 l))\n      (br c1 (ld1 w1) sl1))\n" + "    (block sl1 () (attrs cold)\n      (= (z f64) (l.bitcast (type f64) (i 0)))\n      (jump jn z))\n" + "    (block ld1 ((p1 i64))\n      (= (x1 f64) (l.loadx (type f64) v p1 (i 1) (i 11)))\n      (= (w2 i64) (l.add w (i 16)))\n" + xaAirOptBwStRd("ld1", "w2", "c2", "ld2", "p2", "x2", "      (= (t0 f64) (l.fadd x1 x2))\n      (jump jn t0))\n") + "    (block jn ((y f64))\n      (= (t1 f64) (l.fadd x0 y))\n      (ret t1))\n" + tl);
}

/**
 * Soundness fixtures, three-lane windows: `bw_rv` over a value with only a `(kind vec)` fact (a raw struct has no
 * length at +3), `bw_ft` whose first word is the `l.val.bits` of an `l.fix.word` without `tag0` (`and -8`, so not
 * the raw word `r` the other lanes add to) and `bw_ft0` the same with `tag0`, and `bw_pb` taking the bits of a value
 * that may be a pointer through two `l.val.bits` (a moving GC may change them in between, so no shared root).
 */
export function xaAirOptBwStSrc2(): unknown {
  const tl = "    (block oob () (attrs cold)\n      (trap (sym bounds))))\n";
  const nl = "      (= (n i64) (l.load (type i64) v (i 3)))\n      (= (l i64) (l.shl n (i 3)))\n";
  return (xaAirOptBwStFhd("bw_rv", "(v val ((kind vec))) (b val (fix))") + "      (= (w i64) (l.val.bits b))\n" + nl + xaAirOptBwStLanes("w", "w") + tl + xaAirOptBwStFhd("bw_ft", "(v val ((kind f64-vec))) (r i64)") + "      (= (f val) (l.fix.word r))\n      (= (u i64) (l.val.bits f))\n" + nl + xaAirOptBwStLanes("u", "r") + tl + xaAirOptBwStFhd("bw_ft0", "(v val ((kind f64-vec))) (r i64)") + "      (= (f val) (l.fix.word r) (attr tag0 t))\n      (= (u i64) (l.val.bits f))\n" + nl + xaAirOptBwStLanes("u", "r") + tl + xaAirOptBwStFhd("bw_pb", "(v val ((kind f64-vec))) (q val)") + "      (= (u i64) (l.val.bits q))\n      (= (r i64) (l.val.bits q))\n" + nl + xaAirOptBwStLanes("u", "r") + tl);
}

/** Header and entry block line of fixture `name` with parameters `ps`. */
export function xaAirOptBwStFhd(name: unknown, ps: unknown): unknown {
  return ("  (func " + name + " (" + ps + ") -> (f64)\n    (attrs (effects read trap noreturn) loop-opt)\n    (block entry (" + ps + ")\n");
}

/**
 * Fixture `bw_ent` (Opus R113): the entry block is the header of a self-tail loop whose back edge passes `v` for `u`,
 * so `u` holds the caller's vector on the first trip. Lanes b and b+1 of `v` and lane b+2 of `u` must not form one
 * window, whose guard would test b+2 against `v`'s count and drop `u`'s own check.
 */
export function xaAirOptBwStSrc3(): unknown {
  return ("  (func bw_ent ((v val ((kind f64-vec))) (u val ((kind f64-vec))) (b val (fix))) -> (f64)\n" + "    (attrs (effects read trap div noreturn) loop-opt)\n" + "    (block entry ((v val ((kind f64-vec))) (u val ((kind f64-vec))) (b val (fix)))\n" + "      (= (w i64) (l.val.bits b))\n      (= (n i64) (l.load (type i64) v (i 3)))\n      (= (l i64) (l.shl n (i 3)))\n" + xaAirOptBwStRd("entry", "w", "c0", "ld0", "p0", "x0", "      (= (w1 i64) (l.add w (i 8)))\n") + xaAirOptBwStRd("ld0", "w1", "c1", "ld1", "p1", "x1", "      (= (w2 i64) (l.add w (i 16)))\n") + "      (= (m i64) (l.load (type i64) u (i 3)))\n      (= (k i64) (l.shl m (i 3)))\n" + "      (= (c2 b1) (l.ult w2 k))\n      (br c2 (ld2 w2) urb))\n" + "    (block urb () (attrs cold)\n      (= (urbr i64) (l.sar w2 (i 3)))\n      (= (urbs i64) (l.add urbr m))\n" + "      (= (urbk b1) (l.ult urbs m))\n      (= (urbo i64) (l.shl urbs (i 3)))\n      (br urbk (ld2 urbo) oob))\n" + "    (block ld2 ((p2 i64))\n      (= (x2 f64) (l.loadx (type f64) u p2 (i 1) (i 11)))\n" + "      (= (t0 f64) (l.fadd x1 x2))\n      (= (t1 f64) (l.fadd x0 t0))\n      (= (c3 b1) (l.lt w (i 0)))\n" + "      (br c3 back done))\n    (block back ()\n      (jump entry v v b))\n    (block done ()\n      (ret t1))\n" + "    (block oob () (attrs cold)\n      (trap (sym bounds))))\n");
}

/** Diamond string float load steps `i`..7 at constant offsets 1+8*i (cold arms join with no shared trap block). */
export function xaAirOptBwStAbsRds(i: bigint, acc: unknown): unknown {
  if ((i >= 8n)) {
    return acc;
  } else {
    const k = al_str(i);
    return xaAirOptBwStAbsRds(al_wrap((i + 1n)), (acc + "      (= (c" + k + " b1) (l.ult (i " + al_str(al_wrap((1n + al_wrap((i * 8n))))) + ") n))\n" + "      (br c" + k + " ld" + k + " sl" + k + "))\n" + "    (block ld" + k + " ()\n      (= (x" + k + " f64) (l.load (type f64) s (i " + al_str(al_wrap((15n + al_wrap((i * 8n))))) + ")))\n      (jump jn" + k + " x" + k + "))\n" + "    (block sl" + k + " () (attrs cold)\n      (= (z" + k + " f64) (l.bitcast (type f64) (i 0)))\n      (jump jn" + k + " z" + k + "))\n" + "    (block jn" + k + " ((v" + k + " f64))\n"));
  }
}

/**
 * Fixture `bw_abs`: 8 diamond string float loads with no shared trap block before a branch into an absorbed return
 * block reading 7 live-out f64 values; `m = ld7` is the recheck fallback once `jn7` and `done` fail f64 crowding, so
 * `same-rset` must keep the absorbed block in `rl` for `zcheck-blks` to reject it before `jn0` versions the tail.
 */
export function xaAirOptBwStSrc4(): unknown {
  return ("  (func bw_abs ((s val ((kind string)))) -> (f64)\n" + "    (attrs (effects read) loop-opt)\n" + "    (block entry ((s val ((kind string))))\n      (= (n i64) (l.load (type i64) s (i 6)))\n" + xaAirOptBwStAbsRds(0n, "") + "      (= (eq7 b1) (l.fcmp (sym oeq) v7 v7))\n      (br eq7 (done v7) alt))\n" + "    (block alt ()\n      (= (za f64) (l.bitcast (type f64) (i 0)))\n      (jump done za))\n" + "    (block done ((vy f64))\n" + "      (= (s0 f64) (l.fadd v0 v1))\n      (= (s1 f64) (l.fadd s0 v2))\n      (= (s2 f64) (l.fadd s1 v3))\n" + "      (= (s3 f64) (l.fadd s2 v4))\n      (= (s4 f64) (l.fadd s3 v5))\n      (= (s5 f64) (l.fadd s4 v6))\n" + "      (= (s6 f64) (l.fadd s5 vy))\n      (ret s6)))\n");
}

/** Blocks reading lane words `w0`, `w`+8 and `w`+16 of `v` from the entry block on and returning their sum. */
export function xaAirOptBwStLanes(w0: unknown, w: unknown): unknown {
  return (xaAirOptBwStRd("entry", w0, "c0", "ld0", "p0", "x0", ("      (= (w1 i64) (l.add " + w + " (i 8)))\n")) + xaAirOptBwStRd("ld0", "w1", "c1", "ld1", "p1", "x1", ("      (= (w2 i64) (l.add " + w + " (i 16)))\n")) + xaAirOptBwStRd("ld1", "w2", "c2", "ld2", "p2", "x2", "      (= (t0 f64) (l.fadd x1 x2))\n      (= (t1 f64) (l.fadd x0 t0))\n      (ret t1))\n"));
}

/**
 * Unit checks: names holding the old separator spell distinct keys, a `(bits x)` root differs from an SSA name
 * spelled as its printed form, a merge parameter drops a `len-of` fact naming a region value that is no live-out, and
 * a `len-of` fact operand (`imm-fact`) counts as a use and is renamed.
 */
export function xaAirOptBwStUnits(): unknown {
  const s1 = [0n, "c", null, null, "a|wt", sym("w"), true, "b", 0n, "l"];
  const s2 = [0n, "c", null, null, "a", sym("w"), true, "wt|b", 0n, "l"];
  const s3 = [0n, "c", null, null, "a", sym("w"), true, [sym("bits"), "x"], 0n, "l"];
  const s4 = [0n, "c", null, null, "a", sym("w"), true, al_str([sym("bits"), "x"]), 0n, "l"];
  const dm = mapPut(mapPut(new Map(), "x", true), "y", true);
  const mren = mapPut(new Map(), "y", [sym("var"), "mpy"]);
  return [
    xaAirOptLicmStCheck(
      al_bool((!(al_equal(xaAirOptBwKey(s1), xaAirOptBwKey(s2))))),
      "bw-key-injective"
    ),
    xaAirOptLicmStCheck(
      al_bool((!(al_equal(xaAirOptBwKey(s3), xaAirOptBwKey(s4))))),
      "bw-key-bits-root"
    ),
    xaAirOptLicmStCheck(
      al_bool((!(al_equal(xaAirOptBwSkey(s3), xaAirOptBwSkey(s4))))),
      "bw-skey-bits-root"
    ),
    xaAirOptLicmStCheck(
      al_equal(xaAirOptBwMergeFacts([["len-of", "x"], ["len-of", "y"], ["len-of", "z"]], mren, dm, null), [["len-of", "y"], ["len-of", "z"]]),
      "bw-merge-drops-region-len-of"
    ),
    xaAirOptLicmStCheck(
      al_equal(xaAirOptBwOpUses([sym("imm-fact"), ["len-of", "x"]], dm, null), ["x"]),
      "bw-imm-fact-use"
    ),
    xaAirOptLicmStCheck(
      al_equal(xaAirOptBwRenOp([sym("imm-fact"), ["len-of", "y"]], mren, new Map()), [sym("imm-fact"), ["len-of", "mpy"]]),
      "bw-imm-fact-ren"
    )
  ];
}

/** Count of `op` instructions in the non-cold blocks of function `fname` of module `m`, or -1 when it is missing. */
export function xaAirOptBwStHot(m: unknown, fname: unknown, op: unknown): unknown {
  const fn = xaAirOptLicmStFindFn(m, fname);
  if ((fn === null)) {
    return -1n;
  } else {
    return xaAirOptBwStHotBlks(xaAirFnBlocks(fn), 0n, op, 0n);
  }
}

/** Loop of xa-air-opt-bw-st-hot over the blocks from `b`. */
export function xaAirOptBwStHotBlks(blocks: readonly unknown[], b: bigint, op: unknown, acc: bigint): unknown {
  if ((b >= al_len(blocks))) {
    return acc;
  } else {
    const blk = al_vec_ref(blocks, b);
    return xaAirOptBwStHotBlks(blocks, al_wrap((b + 1n)), op, (
      al_truthy(xaAirOptLicmTagP(xaAirBlkAttrs(blk), "cold"))
        ? acc
        : xaAirOptLoopStNopInsts(xaAirBlkInsts(blk), 0n, al_len(xaAirBlkInsts(blk)), op, acc)
    ));
  }
}

/** Module `m` with xa-air-opt-bw-fn applied to every function. */
export function xaAirOptBwStMod(m: unknown): unknown {
  return xaAirMkMod(
    xaAirModName(m),
    xaAirModData(m),
    xaAirOptBwStFns(xaAirModFuncs(m), null),
    xaAirModAttrs(m)
  );
}

/** xa-air-opt-bw-fn over the functions `fns`. */
export function xaAirOptBwStFns(fns: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return reverse(acc);
  } else {
    return xaAirOptBwStFns(tail(fns), cons(xaAirOptBwFn(head(fns)), acc));
  }
}

/**
 * Window self-test (part of xa-air-opt-lv-selftest): the fixtures verify before and after the pass, three reads keep
 * two hot checks (the head's and one guard), two reads stay as they were, a descending window adds a sign test, a
 * window whose slow arm joins later still verifies, the soundness fixtures (xa-air-opt-bw-st-src2) keep all three
 * checks but `bw_ft0`, `bw_ent` keeps all three (xa-air-opt-bw-st-src3), `bw_abs` rejects the invalid absorbed-exit
 * fallback and versions its 7-load tail to 3 hot checks (xa-air-opt-bw-st-src4), and the unit checks hold
 * (xa-air-opt-bw-st-units). Returns the failing check names.
 */
export function xaAirOptBwSelftest(): unknown {
  const pr = xaAirParseStr(("(air-module bw_st (attrs privileged)\n" + xaAirOptBwStSrc() + xaAirOptBwStSrc2() + xaAirOptBwStSrc3() + xaAirOptBwStSrc4() + ")\n"));
  if (al_truthy(xaAirErrP(pr))) {
    return [("bw-parse: " + al_str(tail(pr)))];
  } else {
    const m = xaAirOptBwStMod(tail(pr));
    return xaAirOptLicmStFails(
      [
        xaAirOptLicmStCheck(
          al_bool((!(head(xaAirVerifyModOpts(tail(pr), true)) === null))),
          "bw-fixture-verify"
        ),
        xaAirOptLicmStCheck(al_bool((!(head(xaAirVerifyModOpts(m, true)) === null))), "bw-out-verify"),
        xaAirOptLicmStCheck(al_bool((xaAirOptBwStHot(tail(pr), "bw_xyz", "l.ult") === 3n)), "bw-xyz-before"),
        xaAirOptLicmStCheck(
          al_bool((xaAirOptBwStHot(m, "bw_xyz", "l.ult") === 2n)),
          "bw-xyz-two-hot-checks"
        ),
        xaAirOptLicmStCheck(al_bool((xaAirOptBwStHot(m, "bw_two", "l.ult") === 2n)), "bw-two-kept"),
        xaAirOptLicmStCheck(al_bool((xaAirOptLoopStN(m, "bw_two", "l.ult") === 4n)), "bw-two-unversioned"),
        xaAirOptLicmStCheck(al_bool((xaAirOptBwStHot(m, "bw_desc", "l.ult") === 1n)), "bw-desc-one-ult"),
        xaAirOptLicmStCheck(al_bool((xaAirOptBwStHot(m, "bw_desc", "l.ge") === 1n)), "bw-desc-sign"),
        xaAirOptLicmStCheck(al_bool((xaAirOptBwStHot(m, "bw_join", "l.ult") === 2n)), "bw-join-versioned"),
        xaAirOptLicmStCheck(al_bool((xaAirOptBwStHot(m, "bw_rv", "l.ult") === 3n)), "bw-rv-kind-vec-kept"),
        xaAirOptLicmStCheck(al_bool((xaAirOptBwStHot(m, "bw_ft", "l.ult") === 3n)), "bw-ft-untagged-kept"),
        xaAirOptLicmStCheck(
          al_bool((xaAirOptBwStHot(m, "bw_ft0", "l.ult") === 2n)),
          "bw-ft0-tag0-versioned"
        ),
        xaAirOptLicmStCheck(
          al_bool((xaAirOptBwStHot(m, "bw_pb", "l.ult") === 3n)),
          "bw-pb-pointer-bits-kept"
        ),
        xaAirOptLicmStCheck(
          al_bool((xaAirOptBwStHot(m, "bw_ent", "l.ult") === 3n)),
          "bw-ent-entry-param-own-root"
        ),
        xaAirOptLicmStCheck(
          al_bool((xaAirOptBwStHot(m, "bw_abs", "l.ult") === 3n)),
          "bw-abs-safe-tail-versioned"
        )
      ],
      xaAirOptLicmStFails(xaAirOptBwStUnits(), null)
    );
  }
}

/** True when `op` is a pure privileged address-computation op safe to duplicate across unroll steps (never `l.alloca` or I/O). */
// local
function xaAirOptSuPrivAddrOpP(op: unknown): unknown {
  return (
    al_equal(op, "l.ptr.add") ||
    (
      al_equal(op, "l.ptr.to.i64") ||
      (al_equal(op, "l.i64.to.ptr") || (al_equal(op, "l.sym.addr") || al_equal(op, "l.val.from.i64")))
    )
  );
}

/** True when `ins` is a pure scalar/address op or plain non-volatile/non-atomic `l.load` safe to clone across steps. */
// local
function xaAirOptSuInstOkP(ins: unknown): unknown {
  const op = al_str(xaAirInstOp(ins));
  const attrs = xaAirInstAttrs(ins);
  const facts = xaAirInstFacts(ins);
  const ds = xaAirInstDsts(ins);
  const info = xaAirOpInfo(op);
  return (
    pairp(ds)
      ? (
        (tail(ds) === null)
          ? (
            (facts === null)
              ? (
                (attrs === null)
                  ? (
                    (!(info === null))
                      ? (
                        al_equal(nth(0n, info), "l")
                          ? (
                            ((nth(4n, info) & 510n) === 0n)
                              ? (
                                ((nth(5n, info) & 1007n) === 0n)
                                  ? (
                                    al_truthy((((nth(5n, info) & 1024n) === 0n) ? true : xaAirOptSuPrivAddrOpP(op)))
                                      ? al_bool((!(al_equal(op, "l.tc.load"))))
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
}

/** Constant non-negative byte offset (`0..1048576`) of `(l.add g c)` or `(l.load ty ptr c)` for disp8 unroll sizing. */
// local
function xaAirOptSuInstOff(ins: unknown, g: unknown): unknown {
  const op = al_str(xaAirInstOp(ins));
  const as = xaAirInstArgs(ins);
  if ((al_equal(op, "l.add") && pairp(as) && pairp(tail(as)))) {
    const a = head(as);
    const b = nth(1n, as);
    if ((al_eq(xaAirVOpTag(a), sym("var")) &&
      al_equal(xaAirVOpArg1(a), g) &&
      al_eq(xaAirVOpTag(b), sym("imm-i")) &&
      numberp(xaAirVOpArg1(b)) &&
      (!f64p(xaAirVOpArg1(b))) &&
      (xaAirVOpArg1(b) >= 0n))) {
      if ((xaAirVOpArg1(b) > 1048576n)) {
        return 1048576n;
      } else {
        return xaAirVOpArg1(b);
      }
    } else if ((al_eq(xaAirVOpTag(b), sym("var")) &&
      al_equal(xaAirVOpArg1(b), g) &&
      al_eq(xaAirVOpTag(a), sym("imm-i")) &&
      numberp(xaAirVOpArg1(a)) &&
      (!f64p(xaAirVOpArg1(a))) &&
      (xaAirVOpArg1(a) >= 0n))) {
      if ((xaAirVOpArg1(a) > 1048576n)) {
        return 1048576n;
      } else {
        return xaAirVOpArg1(a);
      }
    } else {
      return 0n;
    }
  } else if ((al_equal(op, "l.load") &&
    pairp(as) &&
    pairp(tail(as)) &&
    pairp(tail(tail(as))) &&
    al_eq(xaAirVOpTag(nth(2n, as)), sym("imm-i")) &&
    numberp(xaAirVOpArg1(nth(2n, as))) &&
    (!(f64p(xaAirVOpArg1(nth(2n, as))))) &&
    (xaAirVOpArg1(nth(2n, as)) >= 0n))) {
    const k = xaAirVOpArg1(nth(2n, as));
    if ((k > 1048576n)) {
      return 1048576n;
    } else {
      return k;
    }
  } else {
    return 0n;
  }
}

/** Checks all instructions of body `B` for scan-unroll eligibility and records max constant byte offset (`>= 0`). */
// local
function xaAirOptSuBodyScan(insts: readonly unknown[], i: bigint, n: bigint, g: unknown, maxOff: bigint): unknown {
  if ((i >= n)) {
    return maxOff;
  } else {
    const ins = al_vec_ref(insts, i);
    if ((!al_truthy(xaAirOptSuInstOkP(ins)))) {
      return -1n;
    } else {
      const off = xaAirOptSuInstOff(ins, g);
      return xaAirOptSuBodyScan(insts, al_wrap((i + 1n)), n, g, ((off > maxOff) ? off : maxOff));
    }
  }
}

/** Checks a single simple operand (non-blk-ref) against `def-set` and `g`. */
// local
function xaAirOptSuSimpleOkP(op: unknown, defSet: unknown, g: unknown, allowG: unknown): unknown {
  if ((pairp(op) && al_eq(head(op), sym("var")))) {
    const vn = nth(1n, op);
    return ((!defSet.has(vn)) ? (al_truthy(allowG) ? allowG : al_bool((!(al_equal(vn, g))))) : null);
  } else {
    return true;
  }
}

/** Tail-recursively checks a flat list of simple operands against `def-set` and `g`. */
// local
function xaAirOptSuSimpleListOkP(xs: unknown, defSet: unknown, g: unknown, allowG: unknown): unknown {
  if ((!pairp(xs))) {
    return true;
  } else if ((!(al_truthy(xaAirOptSuSimpleOkP(head(xs), defSet, g, allowG))))) {
    return null;
  } else {
    return xaAirOptSuSimpleListOkP(tail(xs), defSet, g, allowG);
  }
}

/** Tail-recursively checks an instruction or terminator operand list (including `blk-ref` and `sw-arm` arg lists). */
// local
function xaAirOptSuOpsOkP(ops: unknown, defSet: unknown, g: unknown, allowG: unknown): unknown {
  if ((!pairp(ops))) {
    return true;
  } else {
    const o = head(ops);
    const ok = ((!pairp(o)) ? true : (al_eq(head(o), sym("blk-ref")) ? xaAirOptSuSimpleListOkP(nth(2n, o), defSet, g, allowG) : (al_eq(head(o), sym("sw-arm")) ? (() => {
      const br = nth(2n, o);
      if ((pairp(br) && al_eq(head(br), sym("blk-ref")))) {
        return xaAirOptSuSimpleListOkP(nth(2n, br), defSet, g, allowG);
      } else {
        return true;
      }
    })() : xaAirOptSuSimpleOkP(o, defSet, g, allowG))));
    if (al_truthy(ok)) {
      return xaAirOptSuOpsOkP(tail(ops), defSet, g, allowG);
    } else {
      return null;
    }
  }
}

/** Checks all instructions of one block for disallowed external uses of loop-local SSA names or `g`. */
// local
function xaAirOptSuBlkUsesOkP(insts: readonly unknown[], i: bigint, n: bigint, defSet: unknown, g: unknown, allowG: unknown): unknown {
  if ((i >= n)) {
    return true;
  } else if (al_truthy(xaAirOptSuOpsOkP(xaAirInstArgs(al_vec_ref(insts, i)), defSet, g, allowG))) {
    return xaAirOptSuBlkUsesOkP(insts, al_wrap((i + 1n)), n, defSet, g, allowG);
  } else {
    return null;
  }
}

/** Verifies no block outside `{h, b, l}` uses any value in `def-set`, and every external use of `g` lies in `dom(e)`. */
// local
function xaAirOptSuExtOkP(blocks: readonly unknown[], i: bigint, nb: bigint, h: unknown, b: unknown, l: unknown, e: unknown, idom: unknown, defSet: unknown, g: unknown): unknown {
  if ((i >= nb)) {
    return true;
  } else if (((i === h) || (i === b) || (i === l))) {
    return xaAirOptSuExtOkP(blocks, al_wrap((i + 1n)), nb, h, b, l, e, idom, defSet, g);
  } else {
    const blk = al_vec_ref(blocks, i);
    const insts = xaAirBlkInsts(blk);
    const tm = xaAirBlkTerm(blk);
    const allowG = xaAirVDomP(e, i, idom);
    if ((al_truthy(xaAirOptSuBlkUsesOkP(insts, 0n, al_len(insts), defSet, g, allowG)) &&
      ((tm === null) || al_truthy(xaAirOptSuOpsOkP(xaAirTermArgs(tm), defSet, g, allowG))))) {
      return xaAirOptSuExtOkP(blocks, al_wrap((i + 1n)), nb, h, b, l, e, idom, defSet, g);
    } else {
      return null;
    }
  }
}

/** Collects all single-dst SSA names defined in `insts[i..n)` into set `m`. */
// local
function xaAirOptSuAddDefs(insts: readonly unknown[], i: bigint, n: bigint, m: unknown): unknown {
  if ((i >= n)) {
    return m;
  } else {
    const ds = xaAirInstDsts(al_vec_ref(insts, i));
    return xaAirOptSuAddDefs(insts, al_wrap((i + 1n)), n, (pairp(ds) ? mapPut(m, xaAirVDstName(head(ds)), true) : m));
  }
}

/** Checks every predecessor of `h` other than `l` is not dominated by `h` (so `l` is the sole backedge). */
// local
function xaAirOptSuSoleBeP(ps: unknown, h: unknown, l: unknown, idom: unknown): unknown {
  if ((ps === null)) {
    return true;
  } else if ((head(ps) === l)) {
    return xaAirOptSuSoleBeP(tail(ps), h, l, idom);
  } else if (al_truthy(xaAirVDomP(h, head(ps), idom))) {
    return null;
  } else {
    return xaAirOptSuSoleBeP(tail(ps), h, l, idom);
  }
}

/** Recognizes a 3-block counted early-exit scan loop `(H, B, L)` at header `h`, returning a plan vector or nil. */
// local
function xaAirOptSuMatch(h: bigint, blocks: unknown, blkidx: unknown, predCnt: unknown, predsM: unknown, idom: unknown): unknown {
  const hblk = al_vec_ref(blocks, h);
  const hattrs = xaAirBlkAttrs(hblk);
  const hparams = xaAirBlkParams(hblk);
  const hinsts = xaAirBlkInsts(hblk);
  const htm = xaAirBlkTerm(hblk);
  if ((!((h > 0n) &&
    al_truthy(xaAirOptTagsHasP(hattrs, "loop-header")) &&
    (!(al_truthy(xaAirOptTagsHasP(hattrs, "cold")))) &&
    (!(al_truthy(xaAirOptTagsHasP(hattrs, "handler")))) &&
    pairp(hparams) &&
    (tail(hparams) === null) &&
    al_equal(al_str(xaAirVParamType(head(hparams))), "i64") &&
    (xaAirVParamFacts(head(hparams)) === null) &&
    (al_len(hinsts) === 1n) &&
    (!(htm === null)) &&
    al_equal(al_str(xaAirTermOp(htm)), "br")))) {
    return null;
  } else {
    const g = xaAirVParamName(head(hparams));
    const hi0 = al_vec_ref(hinsts, 0n);
    const hop = al_str(xaAirInstOp(hi0));
    const has = xaAirInstArgs(hi0);
    const hds = xaAirInstDsts(hi0);
    const htargs = xaAirTermArgs(htm);
    const invH = (al_equal(hop, "l.gt") || al_equal(hop, "l.ge"));
    const okH = (
      al_truthy((al_equal(hop, "l.le") ? true : (al_equal(hop, "l.lt") ? true : invH)))
        ? (
          (xaAirInstAttrs(hi0) === null)
            ? (
              (xaAirInstFacts(hi0) === null)
                ? (
                  pairp(hds)
                    ? (
                      (tail(hds) === null)
                        ? (
                          pairp(has)
                            ? (
                              pairp(tail(has))
                                ? (
                                  al_eq(xaAirVOpTag(head(has)), sym("var"))
                                    ? (
                                      al_equal(xaAirVOpArg1(head(has)), g)
                                        ? (
                                          al_eq(xaAirVOpTag(nth(1n, has)), sym("imm-i"))
                                            ? (
                                              al_truthy((() => {
                                                const lim = xaAirVOpArg1(nth(1n, has));
                                                return (
                                                  numberp(lim) &&
                                                  (
                                                    al_bool((!f64p(lim))) &&
                                                    (al_bool((lim >= -4611686018427387904n)) && al_bool((lim <= 4611686018427387903n)))
                                                  )
                                                );
                                              })())
                                                ? (
                                                  al_eq(xaAirVOpTag(head(htargs)), sym("var")) &&
                                                  al_equal(xaAirVOpArg1(head(htargs)), xaAirVDstName(head(hds)))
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
    const bref = (al_truthy(okH) ? (al_truthy(invH) ? nth(2n, htargs) : nth(1n, htargs)) : null);
    const bid = (
      (al_truthy(bref) && al_eq(xaAirVOpTag(bref), sym("blk-ref")) && (xaAirVOpArg2(bref) === null))
        ? (blkidx.get(xaAirVOpArg1(bref)) ?? null)
        : null
    );
    if (((bid === null) || (bid === h) || (!(al_equal((predCnt.get(bid) ?? null), 1n))))) {
      return null;
    } else {
      return xaAirOptSuMatchBody(h, bid, g, hop, xaAirVOpArg1(nth(1n, has)), invH, blocks, blkidx, predCnt, predsM, idom);
    }
  }
}

/** Completes scan-loop pattern matching on body `b`, latch `l`, and early-exit `e`. */
// local
function xaAirOptSuMatchBody(h: bigint, b: bigint, g: unknown, hop: unknown, lim: unknown, invH: unknown, blocks: unknown, blkidx: unknown, predCnt: unknown, predsM: unknown, idom: unknown): unknown {
  const bblk = al_vec_ref(blocks, b);
  const binsts = xaAirBlkInsts(bblk);
  const bn = al_len(binsts);
  const btm = xaAirBlkTerm(bblk);
  const battrs = xaAirBlkAttrs(bblk);
  const maxOff = (
    ((xaAirBlkParams(bblk) === null) &&
      (bn >= 1n) &&
      (bn <= 16n) &&
      (!(al_truthy(xaAirOptTagsHasP(battrs, "cold")))) &&
      (!(al_truthy(xaAirOptTagsHasP(battrs, "handler")))) &&
      (!(al_truthy(xaAirOptTagsHasP(battrs, "loop-header")))) &&
      (!(btm === null)) &&
      al_equal(al_str(xaAirTermOp(btm)), "br"))
      ? xaAirOptSuBodyScan(binsts, 0n, bn, g, 0n)
      : -1n
  );
  if ((maxOff < 0n)) {
    return null;
  } else {
    const btargs = xaAirTermArgs(btm);
    const t1 = nth(1n, btargs);
    const f1 = nth(2n, btargs);
    const tid1 = (
      (al_eq(xaAirVOpTag(t1), sym("blk-ref")) && (xaAirVOpArg2(t1) === null))
        ? (blkidx.get(xaAirVOpArg1(t1)) ?? null)
        : null
    );
    const fid1 = (
      (al_eq(xaAirVOpTag(f1), sym("blk-ref")) && (xaAirVOpArg2(f1) === null))
        ? (blkidx.get(xaAirVOpArg1(f1)) ?? null)
        : null
    );
    const hname = xaAirBlkName(al_vec_ref(blocks, h));
    const lT = (
      (!(tid1 === null))
        ? (
          (!(tid1 === h))
            ? (
              (!(tid1 === b))
                ? (
                  al_equal((predCnt.get(tid1) ?? null), 1n)
                    ? xaAirOptSuLatchStep(al_vec_ref(blocks, tid1), hname, g)
                    : null
                )
                : null
            )
            : null
        )
        : null
    );
    const lF = (
      (!al_truthy(lT))
        ? (
          (!(fid1 === null))
            ? (
              (!(fid1 === h))
                ? (
                  (!(fid1 === b))
                    ? (
                      al_equal((predCnt.get(fid1) ?? null), 1n)
                        ? xaAirOptSuLatchStep(al_vec_ref(blocks, fid1), hname, g)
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
    const step = (al_truthy(lT) ? lT : lF);
    const lOnT = al_bool((!(lT === null)));
    const l = (al_truthy(lOnT) ? tid1 : fid1);
    const eeref = (al_truthy(lOnT) ? f1 : t1);
    const e = (
      (al_truthy(step) && al_eq(xaAirVOpTag(eeref), sym("blk-ref")))
        ? (blkidx.get(xaAirVOpArg1(eeref)) ?? null)
        : null
    );
    if (((step === null) ||
      (e === null) ||
      (e === h) ||
      (e === b) ||
      (e === l) ||
      (!(al_equal((predCnt.get(e) ?? null), 1n))) ||
      (!(al_truthy(xaAirOptSuSoleBeP((predsM.get(h) ?? null), h, l, idom)))))) {
      return null;
    } else {
      const uf = (((bn <= 12n) && (((3n * step) + maxOff) <= 127n)) ? 4n : (((step + maxOff) <= 127n) ? 2n : 0n));
      const defs0 = xaAirOptSuAddDefs(xaAirBlkInsts(al_vec_ref(blocks, h)), 0n, 1n, new Map());
      const bdefs = xaAirOptSuAddDefs(binsts, 0n, bn, new Map());
      const defs1 = xaAirOptSuAddDefs(binsts, 0n, bn, defs0);
      const defs2 = xaAirOptSuAddDefs(xaAirBlkInsts(al_vec_ref(blocks, l)), 0n, 1n, defs1);
      const bc = head(btargs);
      const bcInB = (al_eq(xaAirVOpTag(bc), sym("var")) && al_bool(bdefs.has(xaAirVOpArg1(bc))));
      if (((uf === 0n) ||
        (!al_truthy(bcInB)) ||
        (!(al_truthy(xaAirOptSuBlkUsesOkP(binsts, 0n, bn, defs0, "", true)))) ||
        (!(al_truthy(xaAirOptSuOpsOkP(btargs, defs0, "", true)))) ||
        (!(al_truthy(xaAirOptSuOpsOkP(xaAirVOpArg2(eeref), defs1, "", true)))) ||
        (!(al_truthy(xaAirOptSuExtOkP(blocks, 0n, al_len(blocks), h, b, l, e, idom, defs2, g)))))) {
        return null;
      } else {
        return [h, b, l, e, g, hop, lim, invH, step, lOnT, eeref, uf];
      }
    }
  }
}

/** Returns positive step `S <= 64` if block `lblk` is a clean single-instruction latch `g2 = g + S; jump (hname g2)`. */
// local
function xaAirOptSuLatchStep(lblk: unknown, hname: unknown, g: unknown): unknown {
  const li = xaAirBlkInsts(lblk);
  const ltm = xaAirBlkTerm(lblk);
  const lattrs = xaAirBlkAttrs(lblk);
  if ((!((xaAirBlkParams(lblk) === null) &&
    (al_len(li) === 1n) &&
    (!(al_truthy(xaAirOptTagsHasP(lattrs, "cold")))) &&
    (!(al_truthy(xaAirOptTagsHasP(lattrs, "handler")))) &&
    (!(al_truthy(xaAirOptTagsHasP(lattrs, "loop-header")))) &&
    (!(ltm === null)) &&
    al_equal(al_str(xaAirTermOp(ltm)), "jump")))) {
    return null;
  } else {
    const ins = al_vec_ref(li, 0n);
    const ds = xaAirInstDsts(ins);
    const as = xaAirInstArgs(ins);
    const op = al_str(xaAirInstOp(ins));
    const tref = head(xaAirTermArgs(ltm));
    const ta = (al_eq(xaAirVOpTag(tref), sym("blk-ref")) ? xaAirVOpArg2(tref) : null);
    if ((al_equal(op, "l.add") &&
      (xaAirInstAttrs(ins) === null) &&
      (xaAirInstFacts(ins) === null) &&
      pairp(ds) &&
      (tail(ds) === null) &&
      pairp(as) &&
      pairp(tail(as)) &&
      al_eq(xaAirVOpTag(tref), sym("blk-ref")) &&
      al_equal(xaAirVOpArg1(tref), hname) &&
      pairp(ta) &&
      (tail(ta) === null) &&
      al_eq(xaAirVOpTag(head(ta)), sym("var")) &&
      al_equal(xaAirVOpArg1(head(ta)), xaAirVDstName(head(ds))))) {
      const a = head(as);
      const b = nth(1n, as);
      if ((al_eq(xaAirVOpTag(a), sym("var")) &&
        al_equal(xaAirVOpArg1(a), g) &&
        al_eq(xaAirVOpTag(b), sym("imm-i")) &&
        numberp(xaAirVOpArg1(b)) &&
        (!f64p(xaAirVOpArg1(b))) &&
        (xaAirVOpArg1(b) > 0n) &&
        (xaAirVOpArg1(b) <= 64n))) {
        return xaAirVOpArg1(b);
      } else if ((al_eq(xaAirVOpTag(b), sym("var")) &&
        al_equal(xaAirVOpArg1(b), g) &&
        al_eq(xaAirVOpTag(a), sym("imm-i")) &&
        numberp(xaAirVOpArg1(a)) &&
        (!f64p(xaAirVOpArg1(a))) &&
        (xaAirVOpArg1(a) > 0n) &&
        (xaAirVOpArg1(a) <= 64n))) {
        return xaAirVOpArg1(a);
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

/** Picks a fresh `su#<k>#` prefix unused by any block name in `blkidx` or SSA name in `valtbl`. */
// local
function xaAirOptSuFreshPfx(k: bigint, names: unknown): unknown {
  const pfx = ("su#" + al_str(k) + "#");
  if (al_truthy(xaAirOptSuPfxFreeP(names, pfx))) {
    return pfx;
  } else {
    return xaAirOptSuFreshPfx(al_wrap((k + 1n)), names);
  }
}

/** True when no string in `names` begins with `pfx`. */
// local
function xaAirOptSuPfxFreeP(names: unknown, pfx: unknown): unknown {
  if ((names === null)) {
    return true;
  } else if (((al_len(head(names)) >= al_len(pfx)) && al_equal(al_sub(head(names), 0n, al_len(pfx)), pfx))) {
    return null;
  } else {
    return xaAirOptSuPfxFreeP(tail(names), pfx);
  }
}

/**
 * Clones body instructions `insts[i..n)` for unroll step `j` with `delta = j * step`, folding `g + c` directly.
 * Cloned defs use `spfx ++ "v#" ++ dn` and pass temporaries use `spfx ++ "t#*"`, so names never collide.
 */
// local
function xaAirOptSuCloneInsts(insts: readonly unknown[], i: bigint, n: bigint, g: unknown, gU: unknown, delta: bigint, spfx: unknown, sm: unknown, acc: unknown, offV: unknown): unknown {
  if ((i >= n)) {
    return cons(xaAirListToVec(reverse(acc)), sm);
  } else {
    const ins = al_vec_ref(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const ds = xaAirInstDsts(ins);
    const dn = xaAirVDstName(head(ds));
    const ndn = (spfx + "v#" + dn);
    const nds = [[ndn, xaAirVDstType(head(ds)), null]];
    const as = xaAirInstArgs(ins);
    const sm1 = mapPut(sm, dn, [sym("var"), ndn]);
    if (((delta > 0n) &&
      al_equal(op, "l.add") &&
      al_equal(al_str(xaAirVDstType(head(ds))), "i64") &&
      pairp(as) &&
      pairp(tail(as)) &&
      ((al_eq(xaAirVOpTag(head(as)), sym("var")) &&
          al_equal(xaAirVOpArg1(head(as)), g) &&
          al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
          numberp(xaAirVOpArg1(nth(1n, as))) &&
          (!(f64p(xaAirVOpArg1(nth(1n, as))))) &&
          (xaAirVOpArg1(nth(1n, as)) >= -1048576n) &&
          (xaAirVOpArg1(nth(1n, as)) <= 1048576n)) ||
        (al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
          al_equal(xaAirVOpArg1(nth(1n, as)), g) &&
          al_eq(xaAirVOpTag(head(as)), sym("imm-i")) &&
          numberp(xaAirVOpArg1(head(as))) &&
          (!f64p(xaAirVOpArg1(head(as)))) &&
          (xaAirVOpArg1(head(as)) >= -1048576n) &&
          (xaAirVOpArg1(head(as)) <= 1048576n))))) {
      const c = (
        al_eq(xaAirVOpTag(head(as)), sym("imm-i"))
          ? xaAirVOpArg1(head(as))
          : xaAirVOpArg1(nth(1n, as))
      );
      const nins = xaAirMkInst(
        nds,
        "l.add",
        [[sym("var"), gU], [sym("imm-i"), (c + delta)]],
        null,
        xaAirInstSrc(ins),
        null
      );
      return xaAirOptSuCloneInsts(insts, al_wrap((i + 1n)), n, g, gU, delta, spfx, sm1, cons(nins, acc), offV);
    } else {
      const usesG = (al_bool((delta > 0n)) && al_bool((!(al_truthy(xaAirOptSuOpsOkP(as, new Map(), g, null))))));
      const needOff = (al_truthy(usesG) ? al_bool((offV === null)) : null);
      const ov = (al_truthy(needOff) ? (spfx + "t#g") : offV);
      const acc0 = (
        al_truthy(needOff)
          ? cons(
            xaAirMkInst(
              [[ov, "i64", null]],
              "l.add",
              [[sym("var"), gU], [sym("imm-i"), delta]],
              null,
              xaAirInstSrc(ins),
              null
            ),
            acc
          )
          : acc
      );
      const smCur = mapPut(sm, g, [sym("var"), ((delta > 0n) ? ov : gU)]);
      const nas = xaAirOptSubstOps(as, smCur, null);
      const nins = xaAirMkInst(nds, op, nas, null, xaAirInstSrc(ins), null);
      return xaAirOptSuCloneInsts(insts, al_wrap((i + 1n)), n, g, gU, delta, spfx, sm1, cons(nins, acc0), ov);
    }
  }
}

/** Builds unrolled step blocks `step_0..step_{U-1}` and early-exit stubs `exit_0..exit_{U-1}` in order. */
// local
function xaAirOptSuBuildSteps(j: bigint, uf: bigint, plan: unknown, pfx: unknown, gU: unknown, bblk: unknown, ename: unknown, acc: unknown): unknown {
  if ((j >= uf)) {
    return reverse(acc);
  } else {
    const g = al_at(plan, 4n);
    const step = al_at(plan, 8n);
    const lOnT = al_at(plan, 9n);
    const eeref = al_at(plan, 10n);
    const delta = al_wrap((j * step));
    const spfx = (pfx + al_str(j) + "#");
    const bname = (spfx + "b");
    const exname = (spfx + "ex");
    const nextName = ((al_wrap((j + 1n)) < uf) ? (pfx + al_str(al_wrap((j + 1n))) + "#b") : (pfx + "lat"));
    const binsts = xaAirBlkInsts(bblk);
    const cr = xaAirOptSuCloneInsts(binsts, 0n, al_len(binsts), g, gU, delta, spfx, new Map(), null, null);
    const bcond = head(xaAirTermArgs(xaAirBlkTerm(bblk)));
    const nbcond = xaAirOptSubstOp(bcond, tail(cr));
    const nref = [sym("blk-ref"), nextName, null];
    const exref = [sym("blk-ref"), exname, null];
    const bterm = xaAirMkTerm(
      "br",
      (al_truthy(lOnT) ? [nbcond, nref, exref] : [nbcond, exref, nref]),
      xaAirTermSrc(xaAirBlkTerm(bblk)),
      null
    );
    const sblk = xaAirMkBlk(0n, bname, null, head(cr), bterm, null);
    const geNm = ((delta === 0n) ? gU : (spfx + "t#ge"));
    const exInsts = (
      (delta === 0n)
        ? []
        : [
          xaAirMkInst(
            [[geNm, "i64", null]],
            "l.add",
            [[sym("var"), gU], [sym("imm-i"), delta]],
            null,
            null,
            null
          )
        ]
    );
    const eeArgs0 = xaAirOptSubstOps(xaAirVOpArg2(eeref), mapPut(new Map(), g, [sym("var"), geNm]), null);
    const exTerm = xaAirMkTerm(
      "jump",
      [[sym("blk-ref"), ename, xaAppendFast(eeArgs0, [[sym("var"), geNm]])]],
      null,
      null
    );
    const exblk = xaAirMkBlk(0n, exname, null, exInsts, exTerm, null);
    return xaAirOptSuBuildSteps(al_wrap((j + 1n)), uf, plan, pfx, gU, bblk, ename, cons(exblk, cons(sblk, acc)));
  }
}

/** Retargets `blk-ref`s naming `old-name` to `new-name` inside terminator operand list `ops`. */
// local
function xaAirOptSuRetargetOps(ops: unknown, oldName: unknown, newName: unknown, acc: unknown): unknown {
  if ((ops === null)) {
    return reverse(acc);
  } else {
    const o = head(ops);
    return xaAirOptSuRetargetOps(tail(ops), oldName, newName, cons(
      ((al_eq(xaAirVOpTag(o), sym("blk-ref")) && al_equal(xaAirVOpArg1(o), oldName)) ? [sym("blk-ref"), newName, xaAirVOpArg2(o)] : ((al_eq(xaAirVOpTag(o), sym("sw-arm")) &&
        al_eq(xaAirVOpTag(nth(2n, o)), sym("blk-ref")) &&
        al_equal(xaAirVOpArg1(nth(2n, o)), oldName)) ? [sym("sw-arm"), nth(1n, o), [sym("blk-ref"), newName, xaAirVOpArg2(nth(2n, o))]] : o)),
      acc
    ));
  }
}

/** Rewrites original blocks: entries to `h` -> `hu`, `b`'s early exit passes `g`, `e` gains param `g-ee`, `dom(e)` uses `g-ee`. */
// local
function xaAirOptSuRwBlks(blocks: readonly unknown[], i: bigint, nb: bigint, plan: unknown, idom: unknown, hname: unknown, huname: unknown, ename: unknown, gEe: unknown, acc: unknown): unknown {
  if ((i >= nb)) {
    return reverse(acc);
  } else {
    const blk = al_vec_ref(blocks, i);
    const h = al_at(plan, 0n);
    const b = al_at(plan, 1n);
    const l = al_at(plan, 2n);
    const e = al_at(plan, 3n);
    const g = al_at(plan, 4n);
    const lOnT = al_at(plan, 9n);
    const insts = xaAirBlkInsts(blk);
    const tm = xaAirBlkTerm(blk);
    const domE = xaAirVDomP(e, i, idom);
    const smE = (al_truthy(domE) ? mapPut(new Map(), g, [sym("var"), gEe]) : null);
    const insts1 = (al_truthy(domE) ? xaAirOptSubstInstsIfChanged(insts, 0n, al_len(insts), smE) : insts);
    const params1 = ((i === e) ? xaAppendFast(xaAirBlkParams(blk), [[gEe, "i64", null]]) : xaAirBlkParams(blk));
    const tm1 = ((tm === null) ? null : ((i === b) ? (() => {
      const ta = xaAirTermArgs(tm);
      const eeref = (al_truthy(lOnT) ? nth(2n, ta) : nth(1n, ta));
      const neeref = [sym("blk-ref"), ename, xaAppendFast(xaAirVOpArg2(eeref), [[sym("var"), g]])];
      const nta = (al_truthy(lOnT) ? [nth(0n, ta), nth(1n, ta), neeref] : [nth(0n, ta), neeref, nth(2n, ta)]);
      return xaAirMkTerm("br", nta, xaAirTermSrc(tm), xaAirTermAttrs(tm));
    })() : (() => {
      const t0 = (al_truthy(domE) ? xaAirOptSubstTerm(tm, smE) : tm);
      if ((i === l)) {
        return t0;
      } else {
        return xaAirMkTerm(
          xaAirTermOp(t0),
          xaAirOptSuRetargetOps(xaAirTermArgs(t0), hname, huname, null),
          xaAirTermSrc(t0),
          xaAirTermAttrs(t0)
        );
      }
    })()));
    const nblk = xaAirMkBlk(0n, xaAirBlkName(blk), params1, insts1, tm1, xaAirBlkAttrs(blk));
    return xaAirOptSuRwBlks(blocks, al_wrap((i + 1n)), nb, plan, idom, hname, huname, ename, gEe, cons(nblk, acc));
  }
}

/** Applies one scan-loop unroll plan `plan` to function `fn` and returns the rebuilt function. */
// local
function xaAirOptSuApply(fn: unknown, plan: unknown, idom: unknown): unknown {
  const blocks = xaAirFnBlocks(fn);
  const nb = al_len(blocks);
  const h = al_at(plan, 0n);
  const b = al_at(plan, 1n);
  const e = al_at(plan, 3n);
  const hop = al_at(plan, 5n);
  const lim = al_at(plan, 6n);
  const invH = al_at(plan, 7n);
  const step = al_at(plan, 8n);
  const uf = al_at(plan, 11n);
  const hblk = al_vec_ref(blocks, h);
  const bblk = al_vec_ref(blocks, b);
  const eblk = al_vec_ref(blocks, e);
  const hname = xaAirBlkName(hblk);
  const ename = xaAirBlkName(eblk);
  const names = xaAppendFast(mapKeys(xaAirFnValtbl(fn)), mapKeys(xaAirFnBlkidx(fn)));
  const pfx = xaAirOptSuFreshPfx(0n, names);
  const huname = (pfx + "hdr");
  const gU = (pfx + "gu");
  const cU = (pfx + "cu");
  const gEe = (pfx + "gee");
  const ulim = (lim - ((uf - 1n) * step));
  const hInsts = [xaAirMkInst([[cU, "b1", null]], hop, [[sym("var"), gU], [sym("imm-i"), ulim]], null, null, null)];
  const s0ref = [sym("blk-ref"), (pfx + "0#b"), null];
  const tref = [sym("blk-ref"), hname, [[sym("var"), gU]]];
  const hTerm = xaAirMkTerm(
    "br",
    (al_truthy(invH) ? [[sym("var"), cU], tref, s0ref] : [[sym("var"), cU], s0ref, tref]),
    null,
    null
  );
  const hublk = xaAirMkBlk(0n, huname, [[gU, "i64", null]], hInsts, hTerm, ["loop-header"]);
  const latG = (pfx + "gn");
  const latblk = xaAirMkBlk(
    0n,
    (pfx + "lat"),
    null,
    [
      xaAirMkInst(
        [[latG, "i64", null]],
        "l.add",
        [[sym("var"), gU], [sym("imm-i"), al_wrap((uf * step))]],
        null,
        null,
        null
      )
    ],
    xaAirMkTerm("jump", [[sym("blk-ref"), huname, [[sym("var"), latG]]]], null, null),
    null
  );
  const steps = xaAirOptSuBuildSteps(0n, uf, plan, pfx, gU, bblk, ename, null);
  const origRw = xaAirOptSuRwBlks(blocks, 0n, nb, plan, idom, hname, huname, ename, gEe, null);
  return xaAirOptRebuildFn(
    fn,
    xaAirListToVec(xaAppendFast(origRw, cons(hublk, xaAppendFast(steps, [latblk]))))
  );
}

/** Finds the first eligible counted early-exit scan loop in `blocks[i..nb)`. */
// local
function xaAirOptSuFind(i: bigint, nb: bigint, blocks: unknown, blkidx: unknown, predCnt: unknown, predsM: unknown, idom: unknown): unknown {
  if ((i >= nb)) {
    return null;
  } else {
    const p = xaAirOptSuMatch(i, blocks, blkidx, predCnt, predsM, idom);
    if ((!(p === null))) {
      return p;
    } else {
      return xaAirOptSuFind(al_wrap((i + 1n)), nb, blocks, blkidx, predCnt, predsM, idom);
    }
  }
}

/** True when no instruction in `blocks[b..nb)` is an abnormal control-flow op (`h.case` or `h.catch.enter`). */
// local
function xaAirOptSuNoAbnBlksP(blocks: readonly unknown[], b: bigint, nb: bigint): unknown {
  if ((b >= nb)) {
    return true;
  } else {
    const insts = xaAirBlkInsts(al_vec_ref(blocks, b));
    if (al_truthy(xaAirOptSuNoAbnInstsP(insts, 0n, al_len(insts)))) {
      return xaAirOptSuNoAbnBlksP(blocks, al_wrap((b + 1n)), nb);
    } else {
      return null;
    }
  }
}

/** Scans `insts[i..n)` rejecting `h.case` and `h.catch.enter`. */
// local
function xaAirOptSuNoAbnInstsP(insts: readonly unknown[], i: bigint, n: bigint): unknown {
  if ((i >= n)) {
    return true;
  } else {
    const op = al_str(xaAirInstOp(al_vec_ref(insts, i)));
    if ((al_equal(op, "h.case") || al_equal(op, "h.catch.enter"))) {
      return null;
    } else {
      return xaAirOptSuNoAbnInstsP(insts, al_wrap((i + 1n)), n);
    }
  }
}

/**
 * O(nb) zero-alloc precheck: true iff some non-entry block matches the minimal `xa-air-opt-su-match` header shape
 * (1 plain `i64` param, 1 instruction, `loop-header` attr, `br` terminator). Avoids `blks-pri` on 99% of functions.
 */
// local
function xaAirOptSuHasCandP(blocks: readonly unknown[], b: bigint, nb: bigint): unknown {
  if ((b >= nb)) {
    return null;
  } else {
    const blk = al_vec_ref(blocks, b);
    const ps = xaAirBlkParams(blk);
    if ((pairp(ps) &&
      (tail(ps) === null) &&
      (al_len(xaAirBlkInsts(blk)) === 1n) &&
      al_truthy(xaAirOptTagsHasP(xaAirBlkAttrs(blk), "loop-header")) &&
      al_truthy((() => {
        const ty = xaAirVParamType(head(ps));
        return al_equal((stringp(ty) ? ty : al_str(ty)), "i64");
      })()))) {
      return true;
    } else {
      return xaAirOptSuHasCandP(blocks, al_wrap((b + 1n)), nb);
    }
  }
}

/** Unrolls small counted early-exit scan loops (2x or 4x with exact tail) in AIR-L function `fn`. */
export function xaAirOptLUnrollScanFn(fn: unknown): unknown {
  const blocks = xaAirFnBlocks(fn);
  const nb = al_len(blocks);
  if (((nb < 5n) ||
    (!(al_truthy(xaAirOptSuHasCandP(blocks, 1n, nb)))) ||
    al_truthy(xaAirOptHasHandlerP(blocks, 0n, nb)) ||
    (!(al_truthy(xaAirOptSuNoAbnBlksP(blocks, 0n, nb)))))) {
    return fn;
  } else {
    const blkidx = xaAirFnBlkidx(fn);
    const pri = xaAirOptBlksPri(blocks, blkidx);
    const predsM = nth(0n, pri);
    const idom = nth(2n, pri);
    const predCnt = xaAirOptLDpPredCounts(blocks, 0n, nb, blkidx, new Map());
    const plan = xaAirOptSuFind(1n, nb, blocks, blkidx, predCnt, predsM, idom);
    if ((plan === null)) {
      return fn;
    } else {
      return xaAirOptSuApply(fn, plan, idom);
    }
  }
}

/** Fixtures for scan-loop unrolling soundness & edge cases (name collision `g`/`ge`, 2x fallback, inverted `l.gt`, `l.alloca` reject). */
// local
function xaAirOptSuStSrc(): unknown {
  return ("(air-module su_st (attrs privileged)\n" + "  (func su_name_clash ((b i64)) -> (i64) (attrs (effects read div) noguard no-tc)\n" + "    (block entry ((b i64)) (= (p ptr) (l.i64.to.ptr b)) (jump (hdr (i 0))))\n" + "    (block hdr ((iv i64)) (attrs loop-header) (= (c b1) (l.le iv (i 256))) (br c body (dn (i -1))))\n" + "    (block body () (= (g i64) (l.load (type i64) p iv)) (= (ge i64) (l.add g (i 1)))\n" + "      (= (z b1) (l.eq ge (i 1))) (br z lat hit))\n" + "    (block lat () (= (iv2 i64) (l.add iv (i 16))) (jump (hdr iv2)))\n" + "    (block hit () (= (r1 i64) (l.add iv (i 1))) (jump (dn r1)))\n" + "    (block dn ((r i64)) (ret r)))\n" + "  (func su_u2_fb ((b i64)) -> (i64) (attrs (effects read div) noguard no-tc)\n" + "    (block entry ((b i64)) (= (p ptr) (l.i64.to.ptr b)) (jump (hdr (i 0))))\n" + "    (block hdr ((iv i64)) (attrs loop-header) (= (c b1) (l.le iv (i 320))) (br c body (dn (i -1))))\n" + "    (block body () (= (q ptr) (l.ptr.add p iv)) (= (w i64) (l.load (type i64) q (i 24)))\n" + "      (= (z b1) (l.eq w (i 0))) (br z lat hit))\n" + "    (block lat () (= (iv2 i64) (l.add iv (i 40))) (jump (hdr iv2)))\n" + "    (block hit () (= (r1 i64) (l.add iv (i 1))) (jump (dn r1)))\n" + "    (block dn ((r i64)) (ret r)))\n" + "  (func su_inv_gt ((b i64) (init i64)) -> (i64) (attrs (effects read div) noguard no-tc)\n" + "    (block entry ((b i64) (init i64)) (= (p ptr) (l.i64.to.ptr b)) (jump (hdr init)))\n" + "    (block hdr ((iv i64)) (attrs loop-header) (= (c b1) (l.gt iv (i 256))) (br c (dn (i -1)) body))\n" + "    (block body () (= (w i64) (l.load (type i64) p iv)) (= (z b1) (l.eq w (i 0))) (br z lat hit))\n" + "    (block lat () (= (iv2 i64) (l.add iv (i 16))) (jump (hdr iv2)))\n" + "    (block hit () (= (r1 i64) (l.add iv (i 1))) (jump (dn r1)))\n" + "    (block dn ((r i64)) (ret r)))\n" + "  (func su_alloca_keep ((b i64)) -> (i64) (attrs (effects read div) noguard no-tc)\n" + "    (block entry ((b i64)) (= (p ptr) (l.i64.to.ptr b)) (jump (hdr (i 0))))\n" + "    (block hdr ((iv i64)) (attrs loop-header) (= (c b1) (l.le iv (i 256))) (br c body (dn (i -1))))\n" + "    (block body () (= (sp ptr) (l.alloca (i 8))) (= (w i64) (l.load (type i64) p iv))\n" + "      (= (pi i64) (l.ptr.to.i64 sp)) (= (o i64) (l.and w pi)) (= (z b1) (l.eq o (i 0))) (br z lat hit))\n" + "    (block lat () (= (iv2 i64) (l.add iv (i 16))) (jump (hdr iv2)))\n" + "    (block hit () (= (r1 i64) (l.add iv (i 1))) (jump (dn r1)))\n" + "    (block dn ((r i64)) (ret r))))\n");
}

/** Unit & IR checks for scan-loop unrolling (body var `g`/`ge` hygiene, 2x fallback, inverted `l.gt`, `l.alloca` reject). */
export function xaAirOptSuSelftest(): unknown {
  const pr = xaAirParseStr(xaAirOptSuStSrc());
  if (al_truthy(xaAirErrP(pr))) {
    return [("su-parse: " + al_str(tail(pr)))];
  } else {
    const m0 = tail(pr);
    const v0 = xaAirVerifyModOpts(m0, true);
    const lo = xaAirOptLMod(m0);
    const m = (al_truthy(xaAirErrP(lo)) ? null : tail(lo));
    const v1 = ((m === null) ? [null, null] : xaAirVerifyModOpts(m, true));
    const fCl = ((m === null) ? null : xaAirOptLicmStFindFn(m, "su_name_clash"));
    const fU2 = ((m === null) ? null : xaAirOptLicmStFindFn(m, "su_u2_fb"));
    const fInv = ((m === null) ? null : xaAirOptLicmStFindFn(m, "su_inv_gt"));
    const fAl = ((m === null) ? null : xaAirOptLicmStFindFn(m, "su_alloca_keep"));
    return xaAirOptLicmStFails(
      [
        xaAirOptLicmStCheck(al_bool((!(head(v0) === null))), "su-in-verify"),
        xaAirOptLicmStCheck(al_bool((!(head(v1) === null))), "su-out-verify"),
        xaAirOptLicmStCheck(
          (al_truthy(fCl) ? al_bool((xaAirOptLoopStN(m, "su_name_clash", "l.load") === 5n)) : null),
          "su-name-clash-u4"
        ),
        xaAirOptLicmStCheck(
          (al_truthy(fU2) ? al_bool((xaAirOptLoopStN(m, "su_u2_fb", "l.load") === 3n)) : null),
          "su-u2-fallback"
        ),
        xaAirOptLicmStCheck(
          (al_truthy(fInv) ? al_bool((xaAirOptLoopStN(m, "su_inv_gt", "l.load") === 5n)) : null),
          "su-inv-gt-u4"
        ),
        xaAirOptLicmStCheck(
          (al_truthy(fAl) ? al_bool((xaAirOptLoopStN(m, "su_alloca_keep", "l.load") === 1n)) : null),
          "su-alloca-kept"
        )
      ],
      null
    );
  }
}

/** Signed 64-bit interval endpoints (`MIN64` and `MAX64`). */
// local
function xaAirOptKdMin64(): unknown {
  return -9223372036854775808n;
}

// local
function xaAirOptKdMax64(): unknown {
  return 9223372036854775807n;
}

/** Construct a normalized signed 64-bit interval `(lo . hi)`, or `nil` for unknown/top. */
// local
function xaAirOptKdMk(lo: unknown, hi: unknown): unknown {
  const mn = xaAirOptKdMin64();
  const mx = xaAirOptKdMax64();
  if ((lo > hi)) {
    return null;
  } else if (((lo <= mn) && (hi >= mx))) {
    return null;
  } else {
    return cons(((lo < mn) ? mn : lo), ((hi > mx) ? mx : hi));
  }
}

/** Least upper bound (union) of two intervals. */
// local
function xaAirOptKdJoin(a: unknown, b: unknown): unknown {
  if (((a === null) || (b === null))) {
    return null;
  } else {
    return xaAirOptKdMk(((head(a) < head(b)) ? head(a) : head(b)), ((tail(a) > tail(b)) ? tail(a) : tail(b)));
  }
}

/** Greatest lower bound (intersection) of two intervals (for branch refinement). */
// local
function xaAirOptKdMeet(a: unknown, b: unknown): unknown {
  if ((a === null)) {
    return b;
  } else if ((b === null)) {
    return a;
  } else {
    const lo = ((head(a) > head(b)) ? head(a) : head(b));
    const hi = ((tail(a) < tail(b)) ? tail(a) : tail(b));
    if ((lo > hi)) {
      return null;
    } else {
      return xaAirOptKdMk(lo, hi);
    }
  }
}

/** True when interval `a` is contained in interval `b` (`a <= b` in the interval lattice). */
// local
function xaAirOptKdLeP(a: unknown, b: unknown): unknown {
  if ((b === null)) {
    return true;
  } else if ((a === null)) {
    return null;
  } else {
    return (al_bool((head(a) >= head(b))) && al_bool((tail(a) <= tail(b))));
  }
}

/** Interval of an AIR operand under `rng-m`: integer/nil immediates are point intervals, SSA vars read `rng-m`. */
// local
function xaAirOptKdOpnd(op: unknown, rngM: unknown): unknown {
  const tag = xaAirVOpTag(op);
  if (al_eq(tag, sym("var"))) {
    return (rngM.get(xaAirVOpArg1(op)) ?? null);
  } else if (al_eq(tag, sym("imm-i"))) {
    const c = xaAirVOpArg1(op);
    if ((numberp(c) && (!f64p(c)))) {
      const w = xaAirOptKbWrap(c);
      return cons(w, w);
    } else {
      return null;
    }
  } else if (al_eq(tag, sym("imm-nil"))) {
    return cons(7n, 7n);
  } else {
    return null;
  }
}

/** Fast scan checking whether any block in `blocks[b..nb)` contains an `l.sdiv`/`l.udiv`/`l.srem`/`l.urem`. */
// local
function xaAirOptKdHasDivInsts(insts: readonly unknown[], i: bigint, n: bigint): unknown {
  if ((i >= n)) {
    return null;
  } else {
    const ins = al_vec_ref(insts, i);
    const op = al_str(xaAirInstOp(ins));
    if ((al_equal(op, "l.sdiv") ||
      al_equal(op, "l.udiv") ||
      al_equal(op, "l.srem") ||
      al_equal(op, "l.urem"))) {
      return true;
    } else {
      return xaAirOptKdHasDivInsts(insts, al_wrap((i + 1n)), n);
    }
  }
}

// local
function xaAirOptKdHasDivBlks(blocks: readonly unknown[], b: bigint, nb: bigint): unknown {
  if ((b >= nb)) {
    return null;
  } else {
    const insts = xaAirBlkInsts(al_vec_ref(blocks, b));
    if (al_truthy(xaAirOptKdHasDivInsts(insts, 0n, al_len(insts)))) {
      return true;
    } else {
      return xaAirOptKdHasDivBlks(blocks, al_wrap((b + 1n)), nb);
    }
  }
}

/** Predecessor count map across all reachable blocks `rpo` (counting every `blk-ref`/`sw-arm` terminator target). */
// local
function xaAirOptKdPredArgs(args: unknown, blkidx: unknown, pm: unknown): unknown {
  if ((args === null)) {
    return pm;
  } else {
    const a = head(args);
    const tag = xaAirVOpTag(a);
    const bref = (al_eq(tag, sym("blk-ref")) ? a : (al_eq(tag, sym("sw-arm")) ? nth(2n, a) : null));
    const s = (
      (pairp(bref) && al_eq(head(bref), sym("blk-ref")))
        ? (blkidx.get(xaAirVOpArg1(bref)) ?? null)
        : null
    );
    return xaAirOptKdPredArgs(tail(args), blkidx, ((s === null) ? pm : mapPut(pm, s, al_wrap(((pm.has(s) ? (pm.get(s) ?? null) : 0n) + 1n)))));
  }
}

// local
function xaAirOptKdPreds(rpo: unknown, blocks: unknown, blkidx: unknown, pm: unknown): unknown {
  if ((rpo === null)) {
    return pm;
  } else {
    const term = xaAirBlkTerm(al_vec_ref(blocks, head(rpo)));
    return xaAirOptKdPreds(tail(rpo), blocks, blkidx, ((term === null) ? pm : xaAirOptKdPredArgs(xaAirTermArgs(term), blkidx, pm)));
  }
}

/** Apply an alist of single-predecessor branch refinements `((var . rng) ...)` onto `rng-m` (intersection). */
// local
function xaAirOptKdApplyRefs(refs: unknown, rngM: unknown): unknown {
  if ((refs === null)) {
    return rngM;
  } else {
    const e = head(refs);
    const v = head(e);
    const nr = xaAirOptKdMeet((rngM.get(v) ?? null), tail(e));
    return xaAirOptKdApplyRefs(tail(refs), ((nr === null) ? rngM : mapPut(rngM, v, nr)));
  }
}

/** Binary arithmetic/bitwise/shift interval transfer function for `xa-air-opt-kd-xfer`. */
// local
function xaAirOptKdBinop(opstr: unknown, o0: unknown, o1: unknown, rngM: unknown): unknown {
  const ra = xaAirOptKdOpnd(o0, rngM);
  const rb = xaAirOptKdOpnd(o1, rngM);
  const ca = ((pairp(ra) && (head(ra) === tail(ra))) ? head(ra) : null);
  const cb = ((pairp(rb) && (head(rb) === tail(rb))) ? head(rb) : null);
  const mn = xaAirOptKdMin64();
  const mx = xaAirOptKdMax64();
  if ((al_equal(opstr, "l.add") || al_equal(opstr, "l.sub"))) {
    if (((ra === null) || (rb === null))) {
      return null;
    } else {
      const subP = al_equal(opstr, "l.sub");
      const lo = (al_truthy(subP) ? (head(ra) - tail(rb)) : (head(ra) + head(rb)));
      const hi = (al_truthy(subP) ? (tail(ra) - head(rb)) : (tail(ra) + tail(rb)));
      if (((lo >= mn) && (hi <= mx))) {
        return xaAirOptKdMk(lo, hi);
      } else {
        return null;
      }
    }
  } else if (al_equal(opstr, "l.mul")) {
    if (((ra === null) || (rb === null))) {
      return null;
    } else {
      const p1 = (head(ra) * head(rb));
      const p2 = (head(ra) * tail(rb));
      const p3 = (tail(ra) * head(rb));
      const p4 = (tail(ra) * tail(rb));
      const lo = ((p1 < p2) ? ((p1 < p3) ? ((p1 < p4) ? p1 : p4) : ((p3 < p4) ? p3 : p4)) : ((p2 < p3) ? ((p2 < p4) ? p2 : p4) : ((p3 < p4) ? p3 : p4)));
      const hi = ((p1 > p2) ? ((p1 > p3) ? ((p1 > p4) ? p1 : p4) : ((p3 > p4) ? p3 : p4)) : ((p2 > p3) ? ((p2 > p4) ? p2 : p4) : ((p3 > p4) ? p3 : p4)));
      if (((lo >= mn) && (hi <= mx))) {
        return xaAirOptKdMk(lo, hi);
      } else {
        return null;
      }
    }
  } else if (al_equal(opstr, "l.and")) {
    if (((!(cb === null)) && (cb >= 0n))) {
      return xaAirOptKdMk(0n, ((pairp(ra) && (head(ra) >= 0n) && (tail(ra) < cb)) ? tail(ra) : cb));
    } else if (((!(ca === null)) && (ca >= 0n))) {
      return xaAirOptKdMk(0n, ((pairp(rb) && (head(rb) >= 0n) && (tail(rb) < ca)) ? tail(rb) : ca));
    } else if (((!(cb === null)) && (cb < 0n) && pairp(ra) && (head(ra) >= 0n))) {
      const lo = (head(ra) - (-1n - cb));
      return xaAirOptKdMk(((lo < 0n) ? 0n : lo), tail(ra));
    } else if (((!(ca === null)) && (ca < 0n) && pairp(rb) && (head(rb) >= 0n))) {
      const lo = (head(rb) - (-1n - ca));
      return xaAirOptKdMk(((lo < 0n) ? 0n : lo), tail(rb));
    } else if ((pairp(ra) && pairp(rb) && (head(ra) >= 0n) && (head(rb) >= 0n))) {
      return xaAirOptKdMk(0n, ((tail(ra) < tail(rb)) ? tail(ra) : tail(rb)));
    } else {
      return null;
    }
  } else if ((al_equal(opstr, "l.shl") && (!(cb === null)) && pairp(ra))) {
    const k = xaAirOptKbShcount(cb);
    const p = xaAirOptKbPow2(k);
    const lo = (head(ra) * p);
    const hi = (tail(ra) * p);
    if (((lo >= mn) && (hi <= mx))) {
      return xaAirOptKdMk(lo, hi);
    } else {
      return null;
    }
  } else if ((al_equal(opstr, "l.sar") && (!(cb === null)))) {
    const k = xaAirOptKbShcount(cb);
    const la = ((ra === null) ? mn : head(ra));
    const ha = ((ra === null) ? mx : tail(ra));
    return xaAirOptKdMk(xaAirOptKbSar(la, k), xaAirOptKbSar(ha, k));
  } else if ((al_equal(opstr, "l.shr") && (!(cb === null)))) {
    const k = xaAirOptKbShcount(cb);
    if ((k === 0n)) {
      return ra;
    } else if ((pairp(ra) && (head(ra) >= 0n))) {
      return xaAirOptKdMk(xaAirOptKbShr(head(ra), k), xaAirOptKbShr(tail(ra), k));
    } else {
      return xaAirOptKdMk(0n, xaAirOptKbShr(-1n, k));
    }
  } else if (((al_equal(opstr, "l.or") || al_equal(opstr, "l.xor")) &&
    pairp(ra) &&
    pairp(rb) &&
    (head(ra) >= 0n) &&
    (head(rb) >= 0n))) {
    const hm = ((tail(ra) > tail(rb)) ? tail(ra) : tail(rb));
    const cv = xaAirOptKbCover(hm);
    if ((cv <= mx)) {
      return xaAirOptKdMk((al_equal(opstr, "l.or") ? ((head(ra) > head(rb)) ? head(ra) : head(rb)) : 0n), cv);
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Static truth ('true, 'false, or nil) of signed comparison `ra op rb`. */
// local
function xaAirOptKdCmpEval(opstr: unknown, ra: unknown, rb: unknown): unknown {
  if (((ra === null) || (rb === null))) {
    return null;
  } else {
    const la = head(ra);
    const ha = tail(ra);
    const lb = head(rb);
    const hb = tail(rb);
    if (al_equal(opstr, "l.lt")) {
      if ((ha < lb)) {
        return sym("true");
      } else if ((la >= hb)) {
        return sym("false");
      } else {
        return null;
      }
    } else if (al_equal(opstr, "l.le")) {
      if ((ha <= lb)) {
        return sym("true");
      } else if ((la > hb)) {
        return sym("false");
      } else {
        return null;
      }
    } else if (al_equal(opstr, "l.gt")) {
      if ((la > hb)) {
        return sym("true");
      } else if ((ha <= lb)) {
        return sym("false");
      } else {
        return null;
      }
    } else if (al_equal(opstr, "l.ge")) {
      if ((la >= hb)) {
        return sym("true");
      } else if ((ha < lb)) {
        return sym("false");
      } else {
        return null;
      }
    } else if (al_equal(opstr, "l.eq")) {
      if (((la === ha) && (lb === hb) && (la === lb))) {
        return sym("true");
      } else if (((ha < lb) || (hb < la))) {
        return sym("false");
      } else {
        return null;
      }
    } else if (al_equal(opstr, "l.ne")) {
      if (((ha < lb) || (hb < la))) {
        return sym("true");
      } else if (((la === ha) && (lb === hb) && (la === lb))) {
        return sym("false");
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

/** Flip a comparison opcode when swapping operands (`k op v` -> `v flip(op) k`). */
// local
function xaAirOptKdFlipCmp(opstr: unknown): unknown {
  if (al_equal(opstr, "l.lt")) {
    return "l.gt";
  } else if (al_equal(opstr, "l.le")) {
    return "l.ge";
  } else if (al_equal(opstr, "l.gt")) {
    return "l.lt";
  } else if (al_equal(opstr, "l.ge")) {
    return "l.le";
  } else {
    return opstr;
  }
}

/** Compute `(true-rng . false-rng)` bounds on variable `v` implied by `v op k`. */
// local
function xaAirOptKdCmpBounds(opstr: unknown, k: unknown): unknown {
  const mn = xaAirOptKdMin64();
  const mx = xaAirOptKdMax64();
  if (al_equal(opstr, "l.lt")) {
    return cons(((k > mn) ? xaAirOptKdMk(mn, (k - 1n)) : null), xaAirOptKdMk(k, mx));
  } else if (al_equal(opstr, "l.le")) {
    return cons(xaAirOptKdMk(mn, k), ((k < mx) ? xaAirOptKdMk((k + 1n), mx) : null));
  } else if (al_equal(opstr, "l.gt")) {
    return cons(((k < mx) ? xaAirOptKdMk((k + 1n), mx) : null), xaAirOptKdMk(mn, k));
  } else if (al_equal(opstr, "l.ge")) {
    return cons(xaAirOptKdMk(k, mx), ((k > mn) ? xaAirOptKdMk(mn, (k - 1n)) : null));
  } else if (al_equal(opstr, "l.eq")) {
    return cons(cons(k, k), null);
  } else if (al_equal(opstr, "l.ne")) {
    return cons(null, cons(k, k));
  } else {
    return cons(null, null);
  }
}

/** Check whether `(l.sub a p)` is the exact non-negative remainder `a - trunc(a / b) * b` with `a >= 0, b >= 1`. */
// local
function xaAirOptKdRemRng(a: unknown, p: unknown, mulM: unknown, divM: unknown): unknown {
  if ((!(al_eq(xaAirVOpTag(p), sym("var"))))) {
    return null;
  } else {
    const mp = (mulM.get(xaAirVOpArg1(p)) ?? null);
    if ((mp === null)) {
      return null;
    } else {
      const x = head(mp);
      const y = tail(mp);
      const dx = (al_eq(xaAirVOpTag(x), sym("var")) ? (divM.get(xaAirVOpArg1(x)) ?? null) : null);
      const dy = (
        ((dx === null) && al_eq(xaAirVOpTag(y), sym("var")))
          ? (divM.get(xaAirVOpArg1(y)) ?? null)
          : null
      );
      const de = ((!(dx === null)) ? dx : dy);
      const bop = ((!(dx === null)) ? y : x);
      if (((!(de === null)) && al_equal(a, nth(0n, de)) && al_equal(bop, nth(1n, de)))) {
        return xaAirOptKdMk(0n, (nth(2n, de) - 1n));
      } else {
        return null;
      }
    }
  }
}

/**
 * True when the FIRST matching `key` entry in `attrs` enables boolean flag `key` (exact first-entry
 * lookup matching backend `xa-be-{x64,a64}-attr-flag-p` so `(attr tag0 nil) (attr tag0 t)` returns nil).
 */
export function xaAirOptKdAttrTrueP(attrs: unknown, key: unknown): unknown {
  if ((!pairp(attrs))) {
    return null;
  } else {
    const a = head(attrs);
    if ((pairp(a) && al_equal(al_str(head(a)), key))) {
      return (pairp(tail(a)) && al_bool((!(head(tail(a)) === null))));
    } else if (((!pairp(a)) && al_equal(al_str(a), key))) {
      return true;
    } else {
      return xaAirOptKdAttrTrueP(tail(attrs), key);
    }
  }
}

/**
 * Step one instruction in block `b`, updating state vec:
 *   0: rng-m (global def ranges)  1: loc-rng (with block refs)  2: fold-m  3: cmp-m
 *   4: vbits-m (word -> alias vars: l.val.bits src & l.fix.word tag0 dsts)  5: div-m  6: mul-m  7: div-rw-m
 */
// local
function xaAirOptKdAddAlias(m: unknown, k: unknown, v: unknown): unknown {
  return mapPut(m, k, cons(v, (m.get(k) ?? null)));
}

// local
function xaAirOptKdAddRefAliases(as: unknown, r: unknown, acc: unknown): unknown {
  if ((as === null)) {
    return acc;
  } else {
    return xaAirOptKdAddRefAliases(tail(as), r, cons(cons(head(as), r), acc));
  }
}

// local
function xaAirOptKdStepInst(ins: unknown, valtbl: unknown, st: unknown): unknown {
  const dsts = xaAirInstDsts(ins);
  const dn = ((pairp(dsts) && (tail(dsts) === null)) ? xaAirVDstName(head(dsts)) : null);
  const dty = ((dn === null) ? "" : al_str(xaAirVDstType(head(dsts))));
  const opstr = al_str(xaAirInstOp(ins));
  const args = xaAirInstArgs(ins);
  const rngM = al_vec_ref(st, 0n);
  const locRng = al_vec_ref(st, 1n);
  const foldM = al_vec_ref(st, 2n);
  const cmpM = al_vec_ref(st, 3n);
  const vbitsM = al_vec_ref(st, 4n);
  const divM = al_vec_ref(st, 5n);
  const mulM = al_vec_ref(st, 6n);
  const divRwM = al_vec_ref(st, 7n);
  if ((dn === null)) {
    return st;
  } else if ((al_equal(dty, "b1") &&
    pairp(args) &&
    pairp(tail(args)) &&
    (al_equal(opstr, "l.lt") ||
      al_equal(opstr, "l.le") ||
      al_equal(opstr, "l.gt") ||
      al_equal(opstr, "l.ge") ||
      al_equal(opstr, "l.eq") ||
      al_equal(opstr, "l.ne")) &&
    al_truthy((() => {
      const t0 = al_str(xaAirVOpType(nth(0n, args), valtbl));
      const t1 = al_str(xaAirVOpType(nth(1n, args), valtbl));
      return ((al_equal(t0, "i64") || al_equal(t0, "val")) && (al_equal(t1, "i64") || al_equal(t1, "val")));
    })()))) {
    const a0 = nth(0n, args);
    const a1 = nth(1n, args);
    const ra = xaAirOptKdOpnd(a0, locRng);
    const rb = xaAirOptKdOpnd(a1, locRng);
    const tv = xaAirOptKdCmpEval(opstr, ra, rb);
    const nf = ((tv === null) ? foldM : mapPut(foldM, dn, tv));
    const nc = mapPut(cmpM, dn, [opstr, a0, a1]);
    return [rngM, locRng, nf, nc, vbitsM, divM, mulM, divRwM];
  } else if ((al_equal(dty, "i64") &&
    (al_equal(opstr, "l.sdiv") || al_equal(opstr, "l.udiv")) &&
    pairp(args) &&
    pairp(tail(args)) &&
    al_equal(al_str(xaAirVOpType(nth(0n, args), valtbl)), "i64"))) {
    const a0 = nth(0n, args);
    const a1 = nth(1n, args);
    const ra = xaAirOptKdOpnd(a0, locRng);
    const rb = xaAirOptKdOpnd(a1, locRng);
    if ((pairp(ra) && pairp(rb) && (head(ra) >= 0n) && (head(rb) >= 1n))) {
      const qr = xaAirOptKdMk(al_div(head(ra), tail(rb)), al_div(tail(ra), head(rb)));
      const u32P = (al_bool((tail(ra) <= 4294967295n)) && al_bool((tail(rb) <= 4294967295n)));
      const nr0 = ((qr === null) ? rngM : mapPut(rngM, dn, qr));
      const nr1 = ((qr === null) ? locRng : mapPut(locRng, dn, qr));
      return [
        nr0,
        nr1,
        foldM,
        cmpM,
        vbitsM,
        mapPut(divM, dn, [a0, a1, tail(rb)]),
        mulM,
        mapPut(divRwM, dn, xaAirOptKdDrw(opstr, u32P, ra, rb, dn, valtbl))
      ];
    } else {
      return st;
    }
  } else if ((al_equal(dty, "i64") &&
    (al_equal(opstr, "l.srem") || al_equal(opstr, "l.urem")) &&
    pairp(args) &&
    pairp(tail(args)) &&
    al_equal(al_str(xaAirVOpType(nth(0n, args), valtbl)), "i64"))) {
    return xaAirOptKdRemSt(
      st,
      dn,
      opstr,
      xaAirOptKdOpnd(nth(0n, args), locRng),
      xaAirOptKdOpnd(nth(1n, args), locRng),
      valtbl
    );
  } else if ((al_equal(dty, "i64") || al_equal(dty, "val"))) {
    const remR = (
      (al_equal(opstr, "l.sub") && pairp(args) && pairp(tail(args)))
        ? xaAirOptKdRemRng(nth(0n, args), nth(1n, args), mulM, divM)
        : null
    );
    const rv = ((!(remR === null)) ? remR : ((pairp(args) && pairp(tail(args)) && al_truthy(xaAirOptLBinOpP(opstr))) ? xaAirOptKdBinop(opstr, nth(0n, args), nth(1n, args), locRng) : ((al_equal(opstr, "l.val.bits") || al_equal(opstr, "h.refine")) ? xaAirOptKdOpnd(head(args), locRng) : (al_equal(opstr, "l.fix.word") ? (() => {
      const r0 = xaAirOptKdOpnd(head(args), locRng);
      if ((r0 === null)) {
        return null;
      } else if (al_truthy(xaAirOptKdAttrTrueP(xaAirInstAttrs(ins), "tag0"))) {
        return r0;
      } else if ((head(r0) >= 0n)) {
        const lo = (head(r0) - 7n);
        return xaAirOptKdMk(((lo < 0n) ? 0n : lo), tail(r0));
      } else {
        return null;
      }
    })() : ((al_equal(opstr, "h.const") &&
      pairp(args) &&
      al_eq(xaAirVOpTag(head(args)), sym("imm-i")) &&
      al_truthy(xaAirLFixnumFits(xaAirVOpArg1(head(args))))) ? (() => {
      const w = (8n * xaAirVOpArg1(head(args)));
      return cons(w, w);
    })() : ((al_equal(opstr, "l.zext") && pairp(args) && pairp(tail(args))) ? (() => {
      const w = xaAirOptKbWidth(xaAirVOpType(nth(1n, args), valtbl));
      if ((w > 0n)) {
        return xaAirOptKdMk(0n, (xaAirOptKbPow2(w) - 1n));
      } else {
        return null;
      }
    })() : ((al_equal(opstr, "l.select") && pairp(args) && pairp(tail(args)) && pairp(tail(tail(args)))) ? (() => {
      const cv = (
        al_eq(xaAirVOpTag(head(args)), sym("var"))
          ? (foldM.get(xaAirVOpArg1(head(args))) ?? null)
          : null
      );
      if (al_eq(cv, sym("true"))) {
        return xaAirOptKdOpnd(nth(1n, args), locRng);
      } else if (al_eq(cv, sym("false"))) {
        return xaAirOptKdOpnd(nth(2n, args), locRng);
      } else {
        return xaAirOptKdJoin(xaAirOptKdOpnd(nth(1n, args), locRng), xaAirOptKdOpnd(nth(2n, args), locRng));
      }
    })() : null)))))));
    const nvb = ((al_equal(opstr, "l.val.bits") && pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("var"))) ? xaAirOptKdAddAlias(vbitsM, dn, xaAirVOpArg1(head(args))) : ((al_equal(opstr, "l.fix.word") &&
      al_truthy(xaAirOptKdAttrTrueP(xaAirInstAttrs(ins), "tag0")) &&
      pairp(args) &&
      al_eq(xaAirVOpTag(head(args)), sym("var"))) ? xaAirOptKdAddAlias(vbitsM, xaAirVOpArg1(head(args)), dn) : vbitsM));
    const nmul = (
      (al_equal(opstr, "l.mul") &&
        pairp(args) &&
        pairp(tail(args)) &&
        ((al_eq(xaAirVOpTag(nth(0n, args)), sym("var")) && divM.has(xaAirVOpArg1(nth(0n, args)))) ||
          (al_eq(xaAirVOpTag(nth(1n, args)), sym("var")) && divM.has(xaAirVOpArg1(nth(1n, args))))))
        ? mapPut(mulM, dn, cons(nth(0n, args), nth(1n, args)))
        : mulM
    );
    const nr0 = ((rv === null) ? rngM : mapPut(rngM, dn, rv));
    const nr1 = ((rv === null) ? locRng : mapPut(locRng, dn, rv));
    return [nr0, nr1, foldM, cmpM, nvb, divM, nmul, divRwM];
  } else {
    return st;
  }
}

/** Walk all instructions of one block. */
// local
function xaAirOptKdInsts(insts: readonly unknown[], i: bigint, n: bigint, valtbl: unknown, st: unknown): unknown {
  if ((i >= n)) {
    return st;
  } else {
    return xaAirOptKdInsts(insts, al_wrap((i + 1n)), n, valtbl, xaAirOptKdStepInst(al_vec_ref(insts, i), valtbl, st));
  }
}

/** Evaluate edge argument intervals under `loc-rng` (returns list of intervals, or `'top` if all nil). */
// local
function xaAirOptKdArgRngs(args: unknown, locRng: unknown, acc: unknown, any: unknown): unknown {
  if ((args === null)) {
    if (al_truthy(any)) {
      return reverse(acc);
    } else {
      return sym("top");
    }
  } else {
    const r = xaAirOptKdOpnd(head(args), locRng);
    return xaAirOptKdArgRngs(tail(args), locRng, cons(r, acc), (al_truthy(any) ? any : al_bool((!(r === null)))));
  }
}

/**
 * Record one outgoing edge `bref` from block at RPO rank `r` into `pend-m` (forward) or `bpend-m` (back),
 * and propagate single-predecessor branch refinements `srefs` into `ref-m`. Returns `(pend-m bpend-m ref-m)`.
 */
// local
function xaAirOptKdRecordEdge(bref: unknown, r: unknown, rn: unknown, blkidx: unknown, predM: unknown, backM: unknown, specM: unknown, blocks: unknown, locRng: unknown, srefs: unknown, pendM: unknown, bpendM: unknown, refM: unknown): unknown {
  const s = (
    (pairp(bref) && al_eq(head(bref), sym("blk-ref")))
      ? (blkidx.get(xaAirVOpArg1(bref)) ?? null)
      : null
  );
  if ((s === null)) {
    return [pendM, bpendM, refM];
  } else {
    const rs = xaAirOptRnGet(rn, s);
    const args = xaAirVOpArg2(bref);
    const evs = ((args === null) ? null : xaAirOptKdArgRngs(args, locRng, null, null));
    if (((rs === null) || (rs <= r))) {
      return [pendM, mapPut(bpendM, s, cons(evs, (bpendM.get(s) ?? null))), refM];
    } else {
      const sblk = al_vec_ref(blocks, s);
      const canRef = (
        al_bool(((predM.has(s) ? (predM.get(s) ?? null) : 0n) === 1n)) &&
        (
          al_bool((!backM.has(s))) &&
          (
            al_bool((!specM.has(s))) &&
            al_bool((!(al_truthy(xaAirOptTagsHasP(xaAirBlkAttrs(sblk), "handler")))))
          )
        )
      );
      const nref = ((al_truthy(canRef) && (!(srefs === null))) ? mapPut(refM, s, srefs) : refM);
      return [mapPut(pendM, s, cons(evs, (pendM.get(s) ?? null))), bpendM, nref];
    }
  }
}

/**
 * Compute `(t-refs . f-refs)` from branch condition `c` under `cmp-m`, `vbits-m`, and `loc-rng`.
 * Single orientation choice ensures `(v, k, nop)` never mixes operands when both sides have point ranges.
 */
// local
function xaAirOptKdBrRefs(c: unknown, cmpM: unknown, vbitsM: unknown, locRng: unknown, curRefs: unknown): unknown {
  const ce = (al_eq(xaAirVOpTag(c), sym("var")) ? (cmpM.get(xaAirVOpArg1(c)) ?? null) : null);
  if ((ce === null)) {
    return cons(curRefs, curRefs);
  } else {
    const op = nth(0n, ce);
    const a0 = nth(1n, ce);
    const a1 = nth(2n, ce);
    const r0 = xaAirOptKdOpnd(a0, locRng);
    const r1 = xaAirOptKdOpnd(a1, locRng);
    const c0 = ((pairp(r0) && (head(r0) === tail(r0))) ? head(r0) : null);
    const c1 = ((pairp(r1) && (head(r1) === tail(r1))) ? head(r1) : null);
    const orient = ((al_eq(xaAirVOpTag(a0), sym("var")) && (!(c1 === null))) ? [xaAirVOpArg1(a0), c1, op] : ((al_eq(xaAirVOpTag(a1), sym("var")) && (!(c0 === null))) ? [xaAirVOpArg1(a1), c0, xaAirOptKdFlipCmp(op)] : null));
    if ((orient === null)) {
      return cons(curRefs, curRefs);
    } else {
      const v = nth(0n, orient);
      const k = nth(1n, orient);
      const nop = nth(2n, orient);
      const bs = xaAirOptKdCmpBounds(nop, k);
      const tr = head(bs);
      const fr = tail(bs);
      const vb = (vbitsM.get(v) ?? null);
      const trs0 = ((tr === null) ? curRefs : cons(cons(v, tr), curRefs));
      const trs = (((!(tr === null)) && (!(vb === null))) ? xaAirOptKdAddRefAliases(vb, tr, trs0) : trs0);
      const frs0 = ((fr === null) ? curRefs : cons(cons(v, fr), curRefs));
      const frs = (((!(fr === null)) && (!(vb === null))) ? xaAirOptKdAddRefAliases(vb, fr, frs0) : frs0);
      return cons(trs, frs);
    }
  }
}

/** Record all live outgoing edges of `term`. */
// local
function xaAirOptKdEdgesAll(args: unknown, r: unknown, rn: unknown, blkidx: unknown, predM: unknown, backM: unknown, specM: unknown, blocks: unknown, locRng: unknown, curRefs: unknown, pendM: unknown, bpendM: unknown, refM: unknown): unknown {
  if ((args === null)) {
    return [pendM, bpendM, refM];
  } else {
    const a = head(args);
    const tag = xaAirVOpTag(a);
    const bref = (al_eq(tag, sym("blk-ref")) ? a : (al_eq(tag, sym("sw-arm")) ? nth(2n, a) : null));
    const er = (
      (bref === null)
        ? [pendM, bpendM, refM]
        : xaAirOptKdRecordEdge(bref, r, rn, blkidx, predM, backM, specM, blocks, locRng, curRefs, pendM, bpendM, refM)
    );
    return xaAirOptKdEdgesAll(tail(args), r, rn, blkidx, predM, backM, specM, blocks, locRng, curRefs, nth(0n, er), nth(1n, er), nth(2n, er));
  }
}

// local
function xaAirOptKdEdges(term: unknown, r: unknown, rn: unknown, blkidx: unknown, predM: unknown, backM: unknown, specM: unknown, blocks: unknown, locRng: unknown, foldM: unknown, cmpM: unknown, vbitsM: unknown, curRefs: unknown, pendM: unknown, bpendM: unknown, refM: unknown): unknown {
  if ((term === null)) {
    return [pendM, bpendM, refM];
  } else {
    const op = al_str(xaAirTermOp(term));
    const args = xaAirTermArgs(term);
    if ((al_equal(op, "br") && pairp(args) && pairp(tail(args)) && pairp(tail(tail(args))))) {
      const cv = (
        al_eq(xaAirVOpTag(head(args)), sym("var"))
          ? (foldM.get(xaAirVOpArg1(head(args))) ?? null)
          : null
      );
      if (al_eq(cv, sym("true"))) {
        return xaAirOptKdRecordEdge(nth(1n, args), r, rn, blkidx, predM, backM, specM, blocks, locRng, curRefs, pendM, bpendM, refM);
      } else if (al_eq(cv, sym("false"))) {
        return xaAirOptKdRecordEdge(nth(2n, args), r, rn, blkidx, predM, backM, specM, blocks, locRng, curRefs, pendM, bpendM, refM);
      } else {
        const brs = xaAirOptKdBrRefs(head(args), cmpM, vbitsM, locRng, curRefs);
        const tloc = xaAirOptKdApplyRefs(head(brs), locRng);
        const floc = xaAirOptKdApplyRefs(tail(brs), locRng);
        const e1 = xaAirOptKdRecordEdge(nth(1n, args), r, rn, blkidx, predM, backM, specM, blocks, tloc, head(brs), pendM, bpendM, refM);
        return xaAirOptKdRecordEdge(nth(2n, args), r, rn, blkidx, predM, backM, specM, blocks, floc, tail(brs), nth(0n, e1), nth(1n, e1), nth(2n, e1));
      }
    } else {
      return xaAirOptKdEdgesAll(args, r, rn, blkidx, predM, backM, specM, blocks, locRng, curRefs, pendM, bpendM, refM);
    }
  }
}

/** Join incoming edge argument tuples `edges` into one list of intervals per block parameter. */
// local
function xaAirOptKdJoinCol(edges: unknown, acc: unknown): unknown {
  if ((edges === null)) {
    return acc;
  } else if ((acc === null)) {
    return null;
  } else {
    return xaAirOptKdJoinCol(tail(edges), xaAirOptKdJoin(acc, head(head(edges))));
  }
}

// local
function xaAirOptKdJoinEdges(params: unknown, edges: unknown, acc: unknown): unknown {
  if ((params === null)) {
    return reverse(acc);
  } else {
    const j = ((edges === null) ? null : xaAirOptKdJoinCol(tail(edges), head(head(edges))));
    return xaAirOptKdJoinEdges(tail(params), ((edges === null) ? null : xaAirOptKbTails(edges, null)), cons(j, acc));
  }
}

/** Bind a list of parameter intervals `pvals` into `rng-m`. */
// local
function xaAirOptKdBindParams(params: unknown, pvals: unknown, rngM: unknown): unknown {
  if (((params === null) || (pvals === null))) {
    return rngM;
  } else {
    const v = head(pvals);
    return xaAirOptKdBindParams(tail(params), tail(pvals), ((v === null) ? rngM : mapPut(rngM, xaAirVParamName(head(params)), v)));
  }
}

/** Single RPO walk for `xa-air-opt-kd-fn`; returns `(rng-m fold-m div-rw-m live-m seen-hdr-m bpend-m pend-m)`. */
// local
function xaAirOptKdWalk(rpo: unknown, blocks: unknown, blkidx: unknown, rn: unknown, valtbl: unknown, predM: unknown, backM: unknown, specM: unknown, hdrInM: unknown, st: unknown, pendM: unknown, bpendM: unknown, refM: unknown, liveM: unknown, seenHdrM: unknown): unknown {
  if ((rpo === null)) {
    return [al_vec_ref(st, 0n), al_vec_ref(st, 2n), al_vec_ref(st, 7n), liveM, seenHdrM, bpendM, pendM];
  } else {
    const b = head(rpo);
    const blk = al_vec_ref(blocks, b);
    const edges = (pendM.get(b) ?? null);
    const seeded0 = (al_bool((b === 0n)) && al_bool(hdrInM.has(0n)));
    const special = (
      ((b === 0n) && (!al_truthy(seeded0)))
        ? true
        : (specM.has(b) ? true : xaAirOptTagsHasP(xaAirBlkAttrs(blk), "handler"))
    );
    const isHdr = (al_bool((!al_truthy(special))) && al_bool(backM.has(b)));
    if (((!al_truthy(special)) && (!al_truthy(seeded0)) && (edges === null) && (!al_truthy(isHdr)))) {
      return xaAirOptKdWalk(tail(rpo), blocks, blkidx, rn, valtbl, predM, backM, specM, hdrInM, st, pendM, bpendM, refM, liveM, seenHdrM);
    } else {
      const params = xaAirBlkParams(blk);
      const pvals = ((params === null) ? null : (al_truthy(special) ? null : (((al_truthy(isHdr) || al_truthy(seeded0)) && hdrInM.has(b)) ? (hdrInM.get(b) ?? null) : (((edges === null) || al_truthy(xaAirOptKbAnyTopP(edges))) ? null : xaAirOptKdJoinEdges(params, edges, null)))));
      const nseen = (al_truthy(isHdr) ? mapPut(seenHdrM, b, pvals) : seenHdrM);
      const rng1 = xaAirOptKdBindParams(params, pvals, al_vec_ref(st, 0n));
      const curRefs = (refM.get(b) ?? null);
      const loc1 = xaAirOptKdApplyRefs(curRefs, rng1);
      const st0 = [
        rng1,
        loc1,
        al_vec_ref(st, 2n),
        al_vec_ref(st, 3n),
        al_vec_ref(st, 4n),
        al_vec_ref(st, 5n),
        al_vec_ref(st, 6n),
        al_vec_ref(st, 7n)
      ];
      const insts = xaAirBlkInsts(blk);
      const st1 = xaAirOptKdInsts(insts, 0n, al_len(insts), valtbl, st0);
      const er = xaAirOptKdEdges(xaAirBlkTerm(blk), xaAirOptRnGet(rn, b), rn, blkidx, predM, backM, specM, blocks, al_vec_ref(st1, 1n), al_vec_ref(st1, 2n), al_vec_ref(st1, 3n), al_vec_ref(st1, 4n), curRefs, pendM, bpendM, refM);
      return xaAirOptKdWalk(tail(rpo), blocks, blkidx, rn, valtbl, predM, backM, specM, hdrInM, st1, nth(0n, er), nth(1n, er), nth(2n, er), mapPut(liveM, b, true), nseen);
    }
  }
}

/**
 * Widen one header parameter from `old` to `joined` at pass `step` (1..3: exact join so multi-mode FSMs wake up,
 * 4..5: widen moving ends keeping >=0, 6+: top).
 */
// local
function xaAirOptKdWidenOne(old: unknown, j: unknown, step: bigint): unknown {
  if (al_truthy(xaAirOptKdLeP(j, old))) {
    return old;
  } else if (((j === null) || (step >= 6n))) {
    return null;
  } else if (((old === null) || (step <= 3n))) {
    return j;
  } else {
    const nlo = ((head(j) >= head(old)) ? head(old) : ((head(j) >= 0n) ? 0n : xaAirOptKdMin64()));
    const nhi = ((tail(j) <= tail(old)) ? tail(old) : xaAirOptKdMax64());
    return xaAirOptKdMk(nlo, nhi);
  }
}

/** Check whether all parameters of one header converged (`joined <= seed`), building widened tuple if not. */
// local
function xaAirOptKdCheckHdrPs(params: unknown, seed: unknown, bvals: unknown, step: bigint, acc: unknown, ok: unknown): unknown {
  if ((params === null)) {
    return cons(ok, reverse(acc));
  } else {
    const s0 = (pairp(seed) ? head(seed) : null);
    const j0 = (pairp(bvals) ? xaAirOptKdJoin(s0, head(bvals)) : s0);
    const ok1 = (al_truthy(ok) ? xaAirOptKdLeP(j0, s0) : null);
    const w = xaAirOptKdWidenOne(s0, j0, step);
    return xaAirOptKdCheckHdrPs(tail(params), (pairp(seed) ? tail(seed) : null), (pairp(bvals) ? tail(bvals) : null), step, cons(w, acc), ok1);
  }
}

/**
 * Verify all loop headers in `hdrs` against ALL incoming edges (forward `pend-m`, back `bpend-m`, and
 * entry seed `entry-seed` when `h == 0`); returns `(all-ok . next-hdr-m)`.
 */
// local
function xaAirOptKdCheckHdrs(hdrs: unknown, blocks: unknown, seenHdrM: unknown, bpendM: unknown, pendM: unknown, entrySeed: unknown, step: bigint, nextM: unknown, ok: unknown): unknown {
  if ((hdrs === null)) {
    return cons(ok, nextM);
  } else {
    const h = head(hdrs);
    const blk = al_vec_ref(blocks, h);
    const params = xaAirBlkParams(blk);
    const fedges = (pendM.get(h) ?? null);
    const bedges = (bpendM.get(h) ?? null);
    const all0 = xaAppendFast(fedges, bedges);
    const allEdges = (((h === 0n) && (!(entrySeed === null))) ? cons(entrySeed, all0) : all0);
    if (((params === null) || (allEdges === null))) {
      return xaAirOptKdCheckHdrs(tail(hdrs), blocks, seenHdrM, bpendM, pendM, entrySeed, step, nextM, ok);
    } else if (al_truthy(xaAirOptKbAnyTopP(allEdges))) {
      const seed = (seenHdrM.get(h) ?? null);
      const allTop = xaAirOptKdAllNilP(seed);
      const zeros = xaAirOptKdNils(params, null);
      return xaAirOptKdCheckHdrs(tail(hdrs), blocks, seenHdrM, bpendM, pendM, entrySeed, step, mapPut(nextM, h, zeros), (al_truthy(ok) ? allTop : null));
    } else {
      const seed = (seenHdrM.get(h) ?? null);
      const aj = xaAirOptKdJoinEdges(params, allEdges, null);
      const cr = xaAirOptKdCheckHdrPs(params, seed, aj, step, null, true);
      return xaAirOptKdCheckHdrs(tail(hdrs), blocks, seenHdrM, bpendM, pendM, entrySeed, step, mapPut(nextM, h, tail(cr)), (al_truthy(ok) ? head(cr) : null));
    }
  }
}

// local
function xaAirOptKdAllNilP(xs: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else if ((!(head(xs) === null))) {
    return null;
  } else {
    return xaAirOptKdAllNilP(tail(xs));
  }
}

// local
function xaAirOptKdNils(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else {
    return xaAirOptKdNils(tail(xs), cons(null, acc));
  }
}

/**
 * Bounded fixed-point driver (up to 9 walks; returns nil conservatively if any header does not reach a
 * verified post-fixed-point across all forward, back, and entry-seed edges).
 */
// local
function xaAirOptKdFp(rpo: unknown, blocks: unknown, blkidx: unknown, rn: unknown, valtbl: unknown, predM: unknown, backM: unknown, specM: unknown, entrySeed: unknown, hdrInM: unknown, step: bigint): unknown {
  const st0 = [new Map(), new Map(), new Map(), new Map(), new Map(), new Map(), new Map(), new Map()];
  const wr = xaAirOptKdWalk(rpo, blocks, blkidx, rn, valtbl, predM, backM, specM, hdrInM, st0, new Map(), new Map(), new Map(), new Map(), new Map());
  if ((al_len(backM) === 0n)) {
    return wr;
  } else {
    const initM = ((entrySeed === null) ? new Map() : mapPut(new Map(), 0n, entrySeed));
    const cr = xaAirOptKdCheckHdrs(mapKeys(backM), blocks, nth(4n, wr), nth(5n, wr), nth(6n, wr), entrySeed, step, initM, true);
    if (al_truthy(head(cr))) {
      return wr;
    } else if ((step >= 9n)) {
      return null;
    } else {
      return xaAirOptKdFp(rpo, blocks, blkidx, rn, valtbl, predM, backM, specM, entrySeed, tail(cr), al_wrap((step + 1n)));
    }
  }
}

/** Rewrite instructions of one live block from verified `xa-air-opt-kd-fp` output. */
// local
function xaAirOptKdRwInsts(insts: readonly unknown[], i: bigint, n: bigint, rngM: unknown, foldM: unknown, divRwM: unknown, acc: unknown, chg: unknown): unknown {
  if ((i >= n)) {
    if (al_truthy(chg)) {
      return xaAirListToVec(reverse(acc));
    } else {
      return null;
    }
  } else {
    const ins = al_vec_ref(insts, i);
    const dsts = xaAirInstDsts(ins);
    const dn = ((pairp(dsts) && (tail(dsts) === null)) ? xaAirVDstName(head(dsts)) : null);
    const opstr = al_str(xaAirInstOp(ins));
    const tv = ((dn === null) ? null : (foldM.get(dn) ?? null));
    const drw = ((dn === null) ? null : (divRwM.get(dn) ?? null));
    const rv = ((dn === null) ? null : (rngM.get(dn) ?? null));
    const nins = ((dn === null) ? null : ((!(tv === null)) ? xaAirOptLB1FoldInst(dsts, xaAirInstSrc(ins), xaAirInstAttrs(ins), al_eq(tv, sym("true"))) : ((!(drw === null)) ? xaAirOptKdDivRw(ins, opstr, drw) : ((al_equal(al_str(xaAirVDstType(head(dsts))), "i64") &&
      pairp(rv) &&
      (head(rv) === tail(rv)) &&
      al_truthy(xaAirLFixnumFits(head(rv))) &&
      (al_truthy(xaAirOptKbIntOpP(opstr)) || al_equal(opstr, "l.val.bits")) &&
      (!(al_truthy(xaAirOptKbConstFormP(ins, head(rv)))))) ? xaAirMkInst(
      dsts,
      "l.add",
      [[sym("imm-i"), head(rv)], [sym("imm-i"), 0n]],
      xaAirInstFacts(ins),
      xaAirInstSrc(ins),
      null
    ) : null))));
    return xaAirOptKdRwInsts(insts, al_wrap((i + 1n)), n, rngM, foldM, divRwM, (pairp(nins) ? xaAppendFast(nins, acc) : cons(((nins === null) ? ins : nins), acc)), (al_truthy(chg) ? chg : al_bool((!(nins === null)))));
  }
}

// local
function xaAirOptKdRwBlks(rpo: unknown, blocks: unknown, liveM: unknown, rngM: unknown, foldM: unknown, divRwM: unknown, blksM: unknown, folded: unknown): unknown {
  if ((rpo === null)) {
    return cons(blksM, folded);
  } else {
    const b = head(rpo);
    if ((!liveM.has(b))) {
      return xaAirOptKdRwBlks(tail(rpo), blocks, liveM, rngM, foldM, divRwM, blksM, folded);
    } else {
      const blk = al_vec_ref(blocks, b);
      const insts = xaAirBlkInsts(blk);
      const ni = xaAirOptKdRwInsts(insts, 0n, al_len(insts), rngM, foldM, divRwM, null, null);
      const term = xaAirBlkTerm(blk);
      const nterm = xaAirOptCfoldTerm(term, foldM);
      const tchg = al_bool((!(al_eq(nterm, term))));
      return xaAirOptKdRwBlks(tail(rpo), blocks, liveM, rngM, foldM, divRwM, (
        ((ni === null) && (!al_truthy(tchg)))
          ? blksM
          : mapPut(blksM, b, xaAirMkBlk(
            xaAirBlkId(blk),
            xaAirBlkName(blk),
            xaAirBlkParams(blk),
            ((ni === null) ? insts : ni),
            nterm,
            xaAirBlkAttrs(blk)
          ))
      ), (al_truthy(folded) ? folded : tchg));
    }
  }
}

/**
 * Public entry: range-aware division narrowing + floor-div sign-adjust folding + branch-refined constant folding.
 * Optional `entry-seed` (list of initial parameter intervals for verified non-escaping `mod-local` functions) seeds block 0.
 */
export function xaAirOptKdFnSeeded(fn: unknown, entrySeed: unknown): unknown {
  const blocks = xaAirFnBlocks(fn);
  const nb = al_len(blocks);
  if (((nb === 0n) ||
    ((!(al_truthy(xaAirOptKdHasDivBlks(blocks, 0n, nb)))) &&
      ((entrySeed === null) || (!al_truthy(xaAirOptLoopEnabledP(fn))) || (nb > 128n))))) {
    return fn;
  } else {
    const valtbl = xaAirFnValtbl(fn);
    const blkidx = xaAirFnBlkidx(fn);
    const hasHnd = xaAirOptHasHandlerP(blocks, 0n, nb);
    const rr = xaAirOptBlksRpoOpt(blocks, blkidx, hasHnd);
    const rpo = head(rr);
    const rn = tail(rr);
    const backM = xaAirOptKbBack(rpo, blocks, rn, blkidx, new Map());
    const specM = xaAirOptKbSpecScan(rpo, blocks, blkidx, new Map());
    const predM = xaAirOptKdPreds(rpo, blocks, blkidx, new Map());
    const hdr0 = ((entrySeed === null) ? new Map() : mapPut(new Map(), 0n, entrySeed));
    const wr = xaAirOptKdFp(rpo, blocks, blkidx, rn, valtbl, predM, backM, specM, entrySeed, hdr0, 1n);
    if (((wr === null) ||
      ((entrySeed === null) && (al_len(nth(1n, wr)) === 0n) && (al_len(nth(2n, wr)) === 0n)))) {
      return fn;
    } else {
      const rw = xaAirOptKdRwBlks(rpo, blocks, nth(3n, wr), nth(0n, wr), nth(1n, wr), nth(2n, wr), new Map(), null);
      if ((al_len(head(rw)) === 0n)) {
        return fn;
      } else if (al_truthy(tail(rw))) {
        return xaAirOptLCfgDce(xaAirOptRebuildFnBi(fn, xaAirOptHMergeBlks(blocks, 0n, nb, head(rw), null), blkidx));
      } else {
        return xaAirOptRebuildFnBi(fn, xaAirOptHMergeBlks(blocks, 0n, nb, head(rw), null), blkidx);
      }
    }
  }
}

export function xaAirOptKdFn(fn: unknown): unknown {
  return xaAirOptKdFnSeeded(fn, null);
}

/** Match constant multipliers `2^k - 1` (`sub`), `2^k + 1` (`add`), or `(2^k - 1) * 8` (`sub8`) for `k in 2..16`. */
export function xaAirOptLMulKShape(c: unknown): unknown {
  if (((!numberp(c)) || f64p(c) || (c <= 2n) || (c > 524280n))) {
    return null;
  } else if (al_truthy((() => {
    const k = xaAirOptPow2Exp((c + 1n));
    return (al_bool((k >= 2n)) && al_bool((k <= 16n)));
  })())) {
    return [sym("sub"), xaAirOptPow2Exp((c + 1n))];
  } else if (al_truthy((() => {
    const k = xaAirOptPow2Exp((c - 1n));
    return (al_bool((k >= 2n)) && al_bool((k <= 16n)));
  })())) {
    return [sym("add"), xaAirOptPow2Exp((c - 1n))];
  } else if (((al_mod(c, 8n) === 0n) &&
    al_truthy((() => {
      const k = xaAirOptPow2Exp((al_div(c, 8n) + 1n));
      return (al_bool((k >= 2n)) && al_bool((k <= 16n)));
    })()))) {
    return [sym("sub8"), xaAirOptPow2Exp((al_div(c, 8n) + 1n))];
  } else {
    return null;
  }
}

/**
 * Match `l.mul` by `2^k +/- 1` or tagged `(l.sar tag0_y 3) * (8 * C)`:
 *   - `C = 2^k - 1`: returns `("l.sub" y k t)` (replaces sar+mul with `(y << k) - y`)
 *   - general `C` fitting signed 32-bit (`|C| > 1`): returns `("l.mul" y C t)` (drops `asr 3` + shrinks imm64 -> imm32!)
 *   - plain `2^k +/- 1`: returns `("l.sub"/"l.add" x k tag0-p)`.
 */
export function xaAirOptLMatchMulK(opstr: unknown, a0: unknown, a1: unknown, ca: unknown, cb: unknown, defM: unknown, tag0M: unknown): unknown {
  if ((!(al_equal(opstr, "l.mul")))) {
    return null;
  } else {
    const rightP = (al_bool((!(cb === null))) && al_bool((ca === null)));
    const leftP = (al_bool((!(ca === null))) && al_bool((cb === null)));
    const xOp = (al_truthy(rightP) ? a0 : (al_truthy(leftP) ? a1 : null));
    const c = (al_truthy(rightP) ? tail(cb) : (al_truthy(leftP) ? tail(ca) : 0n));
    const sh = ((xOp === null) ? null : xaAirOptLMulKShape(c));
    if (((!(sh === null)) && al_eq(head(sh), sym("sub8")))) {
      const dx = (al_eq(xaAirVOpTag(xOp), sym("var")) ? (defM.get(xaAirVOpArg1(xOp)) ?? null) : null);
      if ((pairp(dx) &&
        al_eq(head(dx), sym("sar")) &&
        (nth(2n, dx) === 3n) &&
        al_truthy(xaAirOptLOpTag0P(nth(1n, dx), tag0M)))) {
        return ["l.sub", nth(1n, dx), nth(1n, sh), true];
      } else {
        return null;
      }
    } else if ((!(sh === null))) {
      return [(al_eq(head(sh), sym("sub")) ? "l.sub" : "l.add"), xOp, nth(1n, sh), xaAirOptLOpTag0P(xOp, tag0M)];
    } else if (((!(xOp === null)) &&
      numberp(c) &&
      (!f64p(c)) &&
      (al_mod(c, 8n) === 0n) &&
      al_truthy((() => {
        const q = al_div(c, 8n);
        return ((!(q === 0n)) ? ((!(q === 1n)) ? ((!(q === -1n)) ? xaAirOptKbImm32P(q) : null) : null) : null);
      })()))) {
      const dx = (al_eq(xaAirVOpTag(xOp), sym("var")) ? (defM.get(xaAirVOpArg1(xOp)) ?? null) : null);
      if ((pairp(dx) &&
        al_eq(head(dx), sym("sar")) &&
        (nth(2n, dx) === 3n) &&
        al_truthy(xaAirOptLOpTag0P(nth(1n, dx), tag0M)))) {
        return ["l.mul", nth(1n, dx), al_div(c, 8n), true];
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

/** Emit the strength-reduced `l.mul` rewrite matched by `xa-air-opt-l-match-mul-k` and resume `xa-air-opt-l-sr-insts`. */
export function xaAirOptLSrMulK(insts: readonly unknown[], i: bigint, n: bigint, valtbl: unknown, blocks: unknown, tag0M: unknown, ci64M: unknown, cb1M: unknown, notB1M: unknown, defM: unknown, subst: unknown, ext1: unknown, tmpId: unknown, acc: unknown, chg: unknown, d0: unknown, dsts: unknown, facts: unknown, isrc: unknown, attrs: unknown, mk: unknown): unknown {
  const nt0 = (al_truthy(nth(3n, mk)) ? mapPut(tag0M, d0, true) : tag0M);
  if (al_equal(nth(0n, mk), "l.mul")) {
    const nins = xaAirMkInst(dsts, "l.mul", [nth(1n, mk), [sym("imm-i"), nth(2n, mk)]], facts, isrc, attrs);
    return xaAirOptLSrInsts(
      insts,
      al_wrap((i + 1n)),
      n,
      valtbl,
      blocks,
      nt0,
      ci64M,
      cb1M,
      notB1M,
      defM,
      subst,
      ext1,
      tmpId,
      xaAirOptLSrAcc(insts, i, nins, acc, chg, true),
      true
    );
  } else {
    const tr = xaAirOptFreshVar("_sr_mk_", tmpId, valtbl);
    const tv = head(tr);
    const i1 = xaAirMkInst([[tv, "i64"]], "l.shl", [nth(1n, mk), [sym("imm-i"), nth(2n, mk)]], null, isrc, null);
    const i2 = xaAirMkInst(dsts, nth(0n, mk), [[sym("var"), tv], nth(1n, mk)], facts, isrc, attrs);
    const acc0 = (al_truthy(chg) ? acc : xaAirOptGvnPrefix(insts, 0n, i, null));
    return xaAirOptLSrInsts(
      insts,
      al_wrap((i + 1n)),
      n,
      valtbl,
      blocks,
      nt0,
      ci64M,
      cb1M,
      notB1M,
      defM,
      subst,
      ext1,
      tail(tr),
      cons(i2, cons(i1, acc0)),
      true
    );
  }
}

/**
 * Call-free natural-loop non-imm32 constant hoisting (`xa-air-opt-l-hoist-imm64-fn`):
 * Hoists up to 2 repeated or multi-insn non-imm32 `imm-i` constants (`> 32-bit`) out of call-free loops into the
 * loop preheader (never crossing a GC safepoint).
 */
// local
function xaAirOptLhBlkSafeP(insts: readonly unknown[], i: bigint, n: bigint): unknown {
  if ((i >= n)) {
    return true;
  } else if (al_truthy(xaAirOptCi64BarrierP(al_vec_ref(insts, i)))) {
    return null;
  } else {
    return xaAirOptLhBlkSafeP(insts, al_wrap((i + 1n)), n);
  }
}

export function xaAirOptLhLoopSafeP(bids: unknown, bm: unknown): unknown {
  if ((bids === null)) {
    return true;
  } else if (al_truthy((() => {
    const iv = (bm.get(head(bids)) ?? null);
    return al_bool((!(al_truthy(xaAirOptLhBlkSafeP(iv, 0n, al_len(iv))))));
  })())) {
    return null;
  } else {
    return xaAirOptLhLoopSafeP(tail(bids), bm);
  }
}

/**
 * Hoist non-imm32 constants from 64-bit multiplies and wrapping ALU (`l.add`/`l.sub`/`l.xor`): keeps
 * 1-insn AArch64 bitmask immediates (`and-bm`) and `tag0` bitmask proofs from `l.fix.word` untouched.
 */
// local
function xaAirOptLhOpOkP(op: unknown): unknown {
  return (
    al_equal(op, "l.umulh") ||
    (
      al_equal(op, "l.mulh") ||
      (
        al_equal(op, "l.mul") ||
        (al_equal(op, "l.add") || (al_equal(op, "l.sub") || al_equal(op, "l.xor")))
      )
    )
  );
}

// local
function xaAirOptLhCountInsts(insts: readonly unknown[], i: bigint, n: bigint, cntM: unknown, ks: unknown): unknown {
  if ((i >= n)) {
    return cons(cntM, ks);
  } else {
    const ins = al_vec_ref(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const dsts = xaAirInstDsts(ins);
    const args = xaAirInstArgs(ins);
    if ((al_truthy(xaAirOptLhOpOkP(op)) &&
      pairp(dsts) &&
      al_equal(al_str(xaAirVDstType(head(dsts))), "i64") &&
      pairp(args) &&
      pairp(tail(args)) &&
      (!(al_equal(op, "l.add") && al_equal(nth(1n, args), [sym("imm-i"), 0n]))) &&
      al_eq(xaAirVOpTag(nth(1n, args)), sym("imm-i")))) {
      const c = xaAirVOpArg1(nth(1n, args));
      if ((numberp(c) && (!f64p(c)) && (!al_truthy(xaAirOptKbImm32P(c))))) {
        const w = ((al_equal(op, "l.umulh") || al_equal(op, "l.mulh") || al_equal(op, "l.mul")) ? 6n : 2n);
        const prev = (cntM.has(c) ? (cntM.get(c) ?? null) : 0n);
        const nks = ((prev === 0n) ? cons(c, ks) : ks);
        return xaAirOptLhCountInsts(insts, al_wrap((i + 1n)), n, mapPut(cntM, c, al_wrap((prev + w))), nks);
      } else {
        return xaAirOptLhCountInsts(insts, al_wrap((i + 1n)), n, cntM, ks);
      }
    } else {
      return xaAirOptLhCountInsts(insts, al_wrap((i + 1n)), n, cntM, ks);
    }
  }
}

// local
function xaAirOptLhCountBlks(bids: unknown, bm: unknown, cntM: unknown, ks: unknown): unknown {
  if ((bids === null)) {
    return cons(cntM, ks);
  } else {
    const iv = (bm.get(head(bids)) ?? null);
    const r = xaAirOptLhCountInsts(iv, 0n, al_len(iv), cntM, ks);
    return xaAirOptLhCountBlks(tail(bids), bm, head(r), tail(r));
  }
}

// local
function xaAirOptLhPickBest(ks: unknown, cntM: unknown, taken: unknown, bestK: unknown, bestW: bigint): unknown {
  if ((ks === null)) {
    return bestK;
  } else {
    const k = head(ks);
    const w = (cntM.get(k) ?? null);
    if (((!taken.has(k)) && (w > bestW))) {
      return xaAirOptLhPickBest(tail(ks), cntM, taken, k, w);
    } else {
      return xaAirOptLhPickBest(tail(ks), cntM, taken, bestK, bestW);
    }
  }
}

// local
function xaAirOptLhPickN(ks: unknown, cntM: unknown, valtbl: unknown, rem: bigint, id: bigint, km: unknown, insAcc: unknown): unknown {
  if ((rem <= 0n)) {
    return [km, reverse(insAcc), id];
  } else {
    const bk = xaAirOptLhPickBest(ks, cntM, km, null, 1n);
    if ((bk === null)) {
      return [km, reverse(insAcc), id];
    } else {
      const fr = xaAirOptFreshVar("_lhk_", id, valtbl);
      const vn = head(fr);
      const mi = xaAirMkInst([[vn, "i64"]], "l.add", [[sym("imm-i"), bk], [sym("imm-i"), 0n]], null, null, null);
      return xaAirOptLhPickN(ks, cntM, valtbl, al_wrap((rem - 1n)), tail(fr), mapPut(km, bk, vn), cons(mi, insAcc));
    }
  }
}

// local
function xaAirOptLhRwInsts(insts: readonly unknown[], i: bigint, n: bigint, km: unknown, acc: unknown, chg: unknown): unknown {
  if ((i >= n)) {
    if (al_truthy(chg)) {
      return xaAirListToVec(reverse(acc));
    } else {
      return null;
    }
  } else {
    const ins = al_vec_ref(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const dsts = xaAirInstDsts(ins);
    const args = xaAirInstArgs(ins);
    const hit = (
      al_truthy(xaAirOptLhOpOkP(op))
        ? (
          pairp(dsts) &&
          (
            al_equal(al_str(xaAirVDstType(head(dsts))), "i64") &&
            (
              pairp(args) &&
              (
                pairp(tail(args)) &&
                (
                  al_bool((!(al_equal(op, "l.add") && al_equal(nth(1n, args), [sym("imm-i"), 0n])))) &&
                  (
                    al_eq(xaAirVOpTag(nth(1n, args)), sym("imm-i")) &&
                    al_bool(km.has(xaAirVOpArg1(nth(1n, args))))
                  )
                )
              )
            )
          )
        )
        : null
    );
    if (al_truthy(hit)) {
      const vn = (km.get(xaAirVOpArg1(nth(1n, args))) ?? null);
      const nargs = cons(nth(0n, args), cons([sym("var"), vn], tail(tail(args))));
      const nins = xaAirMkInst(
        xaAirInstDsts(ins),
        xaAirInstOp(ins),
        nargs,
        xaAirInstFacts(ins),
        xaAirInstSrc(ins),
        xaAirInstAttrs(ins)
      );
      return xaAirOptLhRwInsts(insts, al_wrap((i + 1n)), n, km, cons(nins, acc), true);
    } else {
      return xaAirOptLhRwInsts(insts, al_wrap((i + 1n)), n, km, cons(ins, acc), chg);
    }
  }
}

// local
function xaAirOptLhRwBlks(bids: unknown, bm: unknown, km: unknown): unknown {
  if ((bids === null)) {
    return bm;
  } else {
    const b = head(bids);
    const iv = (bm.get(b) ?? null);
    const nv = xaAirOptLhRwInsts(iv, 0n, al_len(iv), km, null, null);
    return xaAirOptLhRwBlks(tail(bids), ((nv === null) ? bm : mapPut(bm, b, nv)), km);
  }
}

/** Zero-alloc pre-check: true when `insts` contains an `l.mul`/`l.mulh`/`l.umulh` with a non-imm32 `imm-i` operand. */
// local
function xaAirOptLhInstsCandP(insts: readonly unknown[], i: bigint, n: bigint): boolean {
  if ((i >= n)) {
    return null;
  } else {
    const ins = al_vec_ref(insts, i);
    const op0 = xaAirInstOp(ins);
    const op = (stringp(op0) ? op0 : al_str(op0));
    if ((al_truthy(xaAirOptLhOpOkP(op)) &&
      al_truthy((() => {
        const args = xaAirInstArgs(ins);
        return (
          pairp(args)
            ? (
              pairp(tail(args))
                ? (
                  al_eq(xaAirVOpTag(nth(1n, args)), sym("imm-i"))
                    ? (() => {
                      const c = xaAirVOpArg1(nth(1n, args));
                      return (numberp(c) && (al_bool((!f64p(c))) && al_bool((!al_truthy(xaAirOptKbImm32P(c))))));
                    })()
                    : null
                )
                : null
            )
            : null
        );
      })()))) {
      return true;
    } else {
      return xaAirOptLhInstsCandP(insts, al_wrap((i + 1n)), n);
    }
  }
}

/** Zero-alloc pre-check across blocks `b..nb-1` before running RPO/dominator analysis for imm64 loop hoisting. */
// local
function xaAirOptLhHasCandP(blocks: readonly unknown[], b: bigint, nb: bigint): boolean {
  if ((b >= nb)) {
    return null;
  } else if (al_truthy((() => {
    const is = xaAirBlkInsts(al_vec_ref(blocks, b));
    return xaAirOptLhInstsCandP(is, 0n, al_len(is));
  })())) {
    return true;
  } else {
    return xaAirOptLhHasCandP(blocks, al_wrap((b + 1n)), nb);
  }
}

/** Hoist up to 2 non-imm32 constants from call-free natural loops into loop preheaders. */
export function xaAirOptLHoistImm64Fn(fn: unknown): unknown {
  const blocks = xaAirFnBlocks(fn);
  const nb = (vecp(blocks) ? al_len(blocks) : 0n);
  const blkidx = xaAirFnBlkidx(fn);
  if (((nb <= 1n) ||
    (blkidx === null) ||
    (!(al_truthy(xaAirOptLhHasCandP(blocks, 0n, nb)))) ||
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
      const res = xaAirOptLhLoops(hdrs, hm, predsM, rn, rpo, blocks, blkidx, valtbl, bm0, null, 0n, null);
      if ((!(al_truthy(nth(3n, res))))) {
        return fn;
      } else {
        const blks = xaAirOptLicmBlksFromBm(blocks, 0n, nb, nth(0n, res), null);
        const blks2 = ((nth(1n, res) === null) ? blks : xaAirOptLicmEntryPre(blks, nth(1n, res), blkidx, valtbl));
        return xaAirOptRebuildFn(fn, xaAirListToVec(blks2));
      }
    }
  }
}

// local
function xaAirOptLhLoops(hdrs: unknown, hm: unknown, predsM: unknown, rn: unknown, rpo: unknown, blocks: unknown, blkidx: unknown, valtbl: unknown, bm: unknown, entryIns: unknown, id: bigint, chg: unknown): unknown {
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
      return xaAirOptLhLoops(tail(hdrs), hm, predsM, rn, rpo, blocks, blkidx, valtbl, bm, entryIns, id, chg);
    } else {
      const cr = xaAirOptLhCountBlks(bids, bm, new Map(), null);
      const pr = xaAirOptLhPickN(tail(cr), head(cr), valtbl, 4n, id, new Map(), null);
      const km = nth(0n, pr);
      const pins = nth(1n, pr);
      if ((pins === null)) {
        return xaAirOptLhLoops(tail(hdrs), hm, predsM, rn, rpo, blocks, blkidx, valtbl, bm, entryIns, nth(2n, pr), chg);
      } else {
        const bm1 = xaAirOptLhRwBlks(bids, bm, km);
        if (al_eq(pre, sym("entry"))) {
          return xaAirOptLhLoops(tail(hdrs), hm, predsM, rn, rpo, blocks, blkidx, valtbl, bm1, xaAppendFast(entryIns, pins), nth(2n, pr), true);
        } else {
          const pv = (bm1.get(pre) ?? null);
          const npv = xaAirOptLicmVecAppend(pv, 0n, al_len(pv), pins, null);
          return xaAirOptLhLoops(tail(hdrs), hm, predsM, rn, rpo, blocks, blkidx, valtbl, mapPut(bm1, pre, npv), entryIns, nth(2n, pr), true);
        }
      }
    }
  }
}

