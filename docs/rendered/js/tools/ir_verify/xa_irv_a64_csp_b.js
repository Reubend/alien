// [Alien pure view (js) | 150 fns, 0 structs | 0 effectful]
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
function al_int(x) { // int: integers unchanged, f64 truncated toward zero, strings parsed leniently (leading space/tab/CR/LF skipped; "12abc" -> 12, "abc" -> 0)
  if (typeof x === "bigint") return x;
  if (typeof x === "number") { if (!Number.isFinite(x)) throw new RangeError("int of a non-finite float"); return BigInt(Math.trunc(x)); }
  if (typeof x === "string") { const m = /^[ \t\n\r]*([+-]?[0-9]+)/.exec(x); return m ? BigInt(m[1]) : 0n; }
  throw new TypeError("int: unsupported operand");
}
const al_wrap = (x) => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Leader flags of v[i, n): index 0, every label and every instruction after a branch, return or trap. */
// local
/** @param {readonly unknown[]} v @param {bigint} i @param {bigint} n @param {boolean} prevBr @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xavA64CspLeaders(v, i, n, prevBr, acc) {
  if ((i >= n)) {
    return reverse(acc);
  } else {
    const ld = ((i === 0n) ? true : (al_truthy(prevBr) ? prevBr : al_eq(head(al_at(v, i)), sym("lbl"))));
    return xavA64CspLeaders(v, al_wrap((i + 1n)), n, xavA64CspBrP(al_at(v, i)), (al_truthy(ld) ? cons(i, acc) : acc));
  }
}

/**
 * Machine CFG of `v`: `(vec starts ends block-of-index succs preds refs)` over the basic blocks starting at the leaders
 * (successors: fallthrough, local branch targets, and for `br` the arm labels of its jump table among the entry's
 * manifests `jl`, xav-a64-csp-br-table); `refs` is the set of every atom an instruction operand or a jump table names
 * (the labels a block without predecessors may still be entered through).
 */
// local
/** @param {readonly unknown[]} v @param {unknown} jl @returns {readonly unknown[]} */
function xavA64CspCfg(v, jl) {
  const n = al_len(v);
  const sv = vec(...(xavA64CspLeaders(v, 0n, n, null, null)));
  const nb = al_len(sv);
  const ev = vec(...(xavA64CspEnds(sv, 1n, nb, n, null)));
  const bo = xavA64CspRangeVec(xavA64CspBlkRanges(sv, ev, al_wrap((nb - 1n)), null), n);
  const lm = xavA64CspLblMap(v, 0n, n, new Map());
  const su = vec(...(xavA64CspSuccList(v, sv, ev, bo, lm, jl, 0n, nb, null)));
  return [
    sv,
    ev,
    bo,
    su,
    vec(...(xavA64CspMapList(xavA64CspPreds(su, 0n, nb, new Map()), al_wrap((nb - 1n)), null, null))),
    xavA64CspAtoms(jl, xavA64CspOpAtoms(v, 0n, n, new Map()))
  ];
}

/** `m` with every atom of the operands of the non-label instructions of v[i, n). */
// local
/** @param {readonly unknown[]} v @param {bigint} i @param {bigint} n @param {ReadonlyMap<unknown, unknown>} m @returns {ReadonlyMap<unknown, unknown>} */
function xavA64CspOpAtoms(v, i, n, m) {
  if ((i >= n)) {
    return m;
  } else if (al_eq(head(al_at(v, i)), sym("lbl"))) {
    return xavA64CspOpAtoms(v, al_wrap((i + 1n)), n, m);
  } else {
    return xavA64CspOpAtoms(v, al_wrap((i + 1n)), n, xavA64CspAtoms(tail(al_at(v, i)), m));
  }
}

/** `m` with every string and fixnum atom of the tree `x`. */
// local
/** @param {ReadonlyMap<unknown, unknown>} m @returns {ReadonlyMap<unknown, unknown>} */
function xavA64CspAtoms(x, m) {
  if ((stringp(x) || al_truthy(fixnump(x)))) {
    return mapPut(m, x, true);
  } else if (pairp(x)) {
    return xavA64CspAtoms(tail(x), xavA64CspAtoms(head(x), m));
  } else {
    return m;
  }
}

/** Block end indices (exclusive): the next leader, `n` for the last block. */
// local
/** @param {readonly unknown[]} sv @param {bigint} i @param {bigint} nb @param {bigint} n @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xavA64CspEnds(sv, i, nb, n, acc) {
  if ((i > nb)) {
    return reverse(acc);
  } else {
    return xavA64CspEnds(sv, al_wrap((i + 1n)), nb, n, cons(((i < nb) ? al_at(sv, i) : n), acc));
  }
}

/** Ascending `(start end bid)` ranges of the blocks 0 .. `b`, onto `acc` (for the block-of-index vector). */
// local
/** @param {readonly unknown[]} sv @param {readonly unknown[]} ev @param {bigint} b @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xavA64CspBlkRanges(sv, ev, b, acc) {
  if ((b < 0n)) {
    return acc;
  } else {
    return xavA64CspBlkRanges(sv, ev, al_wrap((b - 1n)), cons([al_at(sv, b), al_at(ev, b), b], acc));
  }
}

/** Successor lists of blocks [b, nb). */
// local
/** @param {readonly unknown[]} v @param {readonly unknown[]} sv @param {readonly unknown[]} ev @param {readonly unknown[]} bo @param {ReadonlyMap<unknown, unknown>} lm @param {unknown} jl @param {bigint} b @param {bigint} nb @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xavA64CspSuccList(v, sv, ev, bo, lm, jl, b, nb, acc) {
  if ((b >= nb)) {
    return reverse(acc);
  } else {
    const li = al_at(v, al_wrap((al_at(ev, b) - 1n)));
    const tgt = xavA64CspBrTgt(li);
    const ti = ((tgt === null) ? -1n : al_map_get_or(lm, tgt, -1n));
    const s1 = ((al_truthy(xavA64CspUncondP(li)) || (al_wrap((b + 1n)) >= nb)) ? null : [al_wrap((b + 1n))]);
    const s2 = ((ti >= 0n) ? cons(al_at(bo, ti), s1) : s1);
    const s3 = (
      al_eq(head(li), sym("br"))
        ? xavListFold(
          ((a, l) => {
            if (lm.has(l)) {
              return cons(al_at(bo, (lm.get(l) ?? null)), a);
            } else {
              return a;
            }
          }),
          s2,
          xavA64CspBrTable(v, al_wrap((al_at(ev, b) - 2n)), al_at(sv, b), jl)
        )
        : s2
    );
    return xavA64CspSuccList(v, sv, ev, bo, lm, jl, al_wrap((b + 1n)), nb, cons(s3, acc));
  }
}

/**
 * Arm labels of the jump table a `br` dispatches through: the table named by the nearest `adr-lbl` of a jump-table
 * label in its block (v[j] back to the block start `s`), every label of every table `jl` when none is found.
 */
// local
/** @param {readonly unknown[]} v @param {bigint} j @param {bigint} s @param {unknown} jl @returns {readonly unknown[]} */
function xavA64CspBrTable(v, j, s, jl) {
  if ((j < s)) {
    return xavA64CspJtLbls(jl, null);
  } else if ((al_truthy(member(head(al_at(v, j)), [sym("adr-lbl"), sym("adr-lbl-add")])) &&
    stringp(xavI2(al_at(v, j))))) {
    const t1 = xavListFold(
      ((acc, tb) => {
        if (((acc === null) && pairp(tb) && al_equal(head(tb), xavI2(al_at(v, j))))) {
          return tb;
        } else {
          return acc;
        }
      }),
      null,
      (pairp(jl) ? jl : null)
    );
    if (pairp(t1)) {
      return xavA64CspJtLbls(tail(t1), null);
    } else {
      return xavA64CspJtLbls(jl, null);
    }
  } else {
    return xavA64CspBrTable(v, al_wrap((j - 1n)), s, jl);
  }
}

/** Predecessor lists (a `bid -> list` map) from the successor lists. */
// local
/** @param {readonly unknown[]} su @param {bigint} b @param {bigint} nb @param {ReadonlyMap<unknown, unknown>} pm @returns {ReadonlyMap<unknown, unknown>} */
function xavA64CspPreds(su, b, nb, pm) {
  if ((b >= nb)) {
    return pm;
  } else {
    return xavA64CspPreds(su, al_wrap((b + 1n)), nb, xavListFold(
      ((p, s) => {
        return mapPut(p, s, cons(b, al_map_get_or(p, s, null)));
      }),
      pm,
      al_at(su, b)
    ));
  }
}

/** Local labels named by the entry's jump-table manifests (any string inside them). */
// local
/** @param {unknown} x @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xavA64CspJtLbls(x, acc) {
  if (stringp(x)) {
    return cons(x, acc);
  } else if (pairp(x)) {
    return xavA64CspJtLbls(tail(x), xavA64CspJtLbls(head(x), acc));
  } else {
    return acc;
  }
}

/**
 * Rename alists, in application order, for the CFG edge ending at index `j - 1` (owner `o`) into the start of AIR block
 * `bid` (`ax` = `(vec af fparams-layout owners aliases hot-map machine-vector param-registers tc-params gc-names consts)`): the edge
 * arguments of the owner block's edge to `bid`
 * become the block's parameters when the owner is its terminator or the last of its instructions with code, through a
 * chain of codeless blocks when the owner block reaches `bid` only through them (their code fused away, so the machine
 * edge skips them). When the owner block reaches `bid` by no such path but has a single successor and the edge leaves the
 * owner's range (target owner `tw`), the edge goes to that successor (a pass may own its entry label by another block,
 * such as a shrink-wrapped loop header). From the prologue into the entry block the function parameters' entry
 * registers become the parameters.
 */
// local
/** @param {readonly unknown[]} ax @param {unknown} o @param {bigint} bid @returns {readonly unknown[]} */
function xavA64CspEdgeRen(ax, o, bid, tw) {
  const af = al_at(ax, 0n);
  if (((o === null) && (bid === 0n))) {
    return [al_at(ax, 1n)];
  } else if ((o === null)) {
    const ch = xavA64CspEdgePath(ax, 0n, bid, 4n);
    if (al_eq(ch, sym("none"))) {
      return null;
    } else {
      return ch;
    }
  } else if ((!(vecp(o) &&
    (!(al_truthy(al_at(o, 3n)))) &&
    al_truthy((() => {
      const ni = al_len(al_at(al_at(al_at(af, 10n), al_at(o, 0n)), 6n));
      return (
        (!(al_at(o, 0n) === bid))
          ? true
          : (
            (al_at(o, 1n) === ni)
              ? true
              : xavA64CspEmptyBetweenP(al_at(ax, 4n), al_at(o, 0n), al_wrap((al_at(o, 1n) + 1n)), al_wrap((ni + 1n)))
          )
      );
    })())))) {
    return null;
  } else {
    const ch = xavA64CspEdgePath(ax, al_at(o, 0n), bid, 4n);
    const es = al_at(al_at(af, 7n), al_at(o, 0n));
    const one = (
      al_eq(ch, sym("none")) &&
      (pairp(es) && (al_bool((tail(es) === null)) && al_bool((!(al_equal(tw, o))))))
    );
    if ((!(al_eq(ch, sym("none"))))) {
      return ch;
    } else if (al_truthy(one)) {
      const c2 = xavA64CspEdgePath(ax, al_at(o, 0n), head(head(es)), 4n);
      if (al_eq(c2, sym("none"))) {
        return null;
      } else {
        return c2;
      }
    } else {
      return xavA64CspPredEdgeRen(ax, al_at(o, 0n), bid);
    }
  }
}

/**
 * Rename alists of the AIR path from block `x` to block `bid`: the direct edge, else the shortest path through codeless
 * blocks (breadth first, each block once), or `none`.
 */
// local
/** @param {readonly unknown[]} ax @param {bigint} x @param {bigint} bid @param {bigint} fuel @returns {unknown} */
function xavA64CspEdgePath(ax, x, bid, fuel) {
  return xavA64CspEdgePaths(ax, x, bid);
}

/**
 * True when the hot ranges of block `bid` from position `i` through its terminator hold labels and unconditional
 * branches only (`ax` slot 5: the machine vector): a block whose code a pass threaded or fused away, or whose only code
 * is the jump a threaded branch skips (no data effect lies on the skipped path).
 */
// local
/** @param {readonly unknown[]} ax @param {bigint} bid @param {bigint} i @returns {boolean} */
function xavA64CspCodelessP(ax, bid, i) {
  const ni = al_len(al_at(al_at(al_at(al_at(ax, 0n), 10n), bid), 6n));
  const h = al_map_get_or(al_at(ax, 4n), xavA64CspPk(bid, i), null);
  if ((i > ni)) {
    return true;
  } else if ((pairp(h) && (!(al_truthy(xavA64CspLblsOnlyP(al_at(ax, 5n), nth(0n, h), nth(1n, h))))))) {
    return null;
  } else {
    return xavA64CspCodelessP(ax, bid, al_wrap((i + 1n)));
  }
}

/** True when v[s, e) holds labels and unconditional `b` branches only. */
// local
/** @param {readonly unknown[]} v @param {bigint} s @param {bigint} e @returns {boolean} */
function xavA64CspLblsOnlyP(v, s, e) {
  if ((s >= e)) {
    return true;
  } else if ((!(al_truthy(member(head(al_at(v, s)), [sym("lbl"), sym("b")]))))) {
    return null;
  } else {
    return xavA64CspLblsOnlyP(v, al_wrap((s + 1n)), e);
  }
}

/**
 * Rename alist of the edges `es` into block `bid`: the first edge's, plus the register-specific pairs of every further
 * edge to `bid` (a two-way branch into one block with different arguments: the register holding an argument decides, or
 * a fresh word there, the branchless select of the two, `(sel . 0)`).
 */
// local
/** @param {readonly unknown[]} ax @param {readonly unknown[]} es @param {bigint} bid @returns {readonly unknown[]} */
function xavA64CspEdgesRen(ax, es, bid) {
  const ps = al_at(al_at(al_at(al_at(ax, 0n), 10n), bid), 2n);
  const n = xavA64CspEdgesTo(es, bid, 0n);
  const al = head(xavListFold(
    ((acc, e) => {
      if ((!(head(e) === bid))) {
        return acc;
      } else if ((!al_truthy(tail(acc)))) {
        return cons(xavA64CspArgRen(tail(e), ps, head(acc), ax, al_bool((n === 1n))), true);
      } else {
        return cons(xavA64CspArgRen(tail(e), ps, head(acc), ax, null), true);
      }
    }),
    cons(null, null),
    es
  ));
  if ((n > 1n)) {
    return xavA64CspAddSelPairs(al);
  } else {
    return al;
  }
}

/** Number of the edges of `es` into block `bid`, plus `k`. */
// local
/** @param {readonly unknown[]} es @param {bigint} bid @param {bigint} k @returns {bigint} */
function xavA64CspEdgesTo(es, bid, k) {
  if ((es === null)) {
    return k;
  } else if ((head(head(es)) === bid)) {
    return xavA64CspEdgesTo(tail(es), bid, al_wrap((k + 1n)));
  } else {
    return xavA64CspEdgesTo(tail(es), bid, k);
  }
}

/** Rename chain from the search root to block `u` (parents `par`), followed by the alists `tail`. */
// local
/** @param {readonly unknown[]} ax @param {ReadonlyMap<unknown, unknown>} par @param {bigint} u @param {readonly unknown[]} tail_2 @returns {readonly unknown[]} */
function xavA64CspEdgeChain(ax, par, u, tail_2) {
  const p = al_map_get_or(par, u, cons(-1n, null));
  if ((head(p) < 0n)) {
    return tail_2;
  } else {
    return xavA64CspEdgeChain(ax, par, head(p), cons(xavA64CspEdgesRen(ax, al_at(al_at(al_at(ax, 0n), 7n), head(p)), u), tail_2));
  }
}

/** `st` renamed by each alist of `chain` in turn (xav-a64-csp-rename). */
// local
/** @param {readonly unknown[]} st @param {readonly unknown[]} chain @param {ReadonlyMap<unknown, unknown>} gcs @returns {readonly unknown[]} */
function xavA64CspRenameChain(st, chain, gcs) {
  return xavListFold(
    ((s1, pairs) => {
      return xavA64CspRename(s1, pairs, gcs);
    }),
    st,
    chain
  );
}

/**
 * `((v . arg) . (v . param))` pairs of edge arguments `as` and block parameters `ps` (variable arguments only, each
 * argument through the alias map, `ax` slot 3), as `(slot . pair)` for a parameter whose entry register the binding
 * records (`ax` slot 6, xav-a64-csp-param-locs): that register takes the parameter's name, and every other copy of the
 * argument too when the edge is the only one from its block into the target (`uniq`; of a two-way branch into one
 * block with different arguments only the register can tell which edge ran); a constant argument (`ax` slot 9) of a
 * GC-safe parameter (slot 8) also matches a register holding any GC-safe word.
 */
// local
/** @param {unknown} as @param {readonly unknown[]} ps @param {readonly unknown[]} acc @param {readonly unknown[]} ax @param {boolean} uniq @returns {readonly unknown[]} */
function xavA64CspArgRen(as, ps, acc, ax, uniq) {
  if (((!pairp(as)) || (ps === null))) {
    return acc;
  } else {
    return xavA64CspArgRen(tail(as), tail(ps), (symbolp(head(as)) ? (() => {
      const al = al_at(ax, 3n);
      const fa = xavA64CspRoot(al, al_str(head(as)), 16n);
      const tp = xavA64CspRoot(al, head(head(ps)), 16n);
      const sl = al_map_get_or(al_at(ax, 6n), head(head(ps)), -1n);
      const kw = al_map_get_or(al_at(ax, 9n), fa, null);
      const acc0 = (
        al_truthy(fixnump(kw))
          ? cons(
            (
              (!(sl === -1n))
                ? cons(sl, cons(cons(sym("k"), kw), cons(sym("w"), tp)))
                : cons(cons(sym("k"), kw), cons(sym("w"), tp))
            ),
            acc
          )
          : acc
      );
      if (((!(sl === -1n)) && (al_at(ax, 8n)).has(tp))) {
        const gt = ((al_at(ax, 8n)).get(tp) ?? null);
        const ck = (al_eq(gt, sym("tag0")) ? sym("c0") : (al_eq(gt, sym("b1")) ? sym("cf") : sym("c")));
        const a1 = cons(
          cons(sl, cons(cons(ck, al_at(ax, 8n)), cons(sym("w"), tp))),
          cons(
            cons(sl, cons(cons(sym("v"), fa), cons(sym("v"), tp))),
            cons(cons(sl, cons(cons(sym("w"), fa), cons(sym("w"), tp))), acc0)
          )
        );
        if (al_truthy(uniq)) {
          return cons(
            cons(cons(sym("v"), fa), cons(sym("v"), tp)),
            cons(cons(cons(sym("w"), fa), cons(sym("w"), tp)), a1)
          );
        } else {
          return a1;
        }
      } else if ((!(sl === -1n))) {
        const a1 = cons(
          cons(sl, cons(cons(sym("v"), fa), cons(sym("v"), tp))),
          cons(cons(sl, cons(cons(sym("w"), fa), cons(sym("w"), tp))), acc0)
        );
        if (al_truthy(uniq)) {
          return cons(
            cons(cons(sym("v"), fa), cons(sym("v"), tp)),
            cons(cons(cons(sym("w"), fa), cons(sym("w"), tp)), a1)
          );
        } else {
          return a1;
        }
      } else {
        return cons(
          cons(cons(sym("v"), fa), cons(sym("v"), tp)),
          cons(cons(cons(sym("w"), fa), cons(sym("w"), tp)), acc0)
        );
      }
    })() : ((pairp(head(as)) &&
      al_eq(head(head(as)), sym("i")) &&
      pairp(tail(head(as))) &&
      al_truthy(fixnump(head(tail(head(as)))))) ? (() => {
      const al = al_at(ax, 3n);
      const pty = tail(head(ps));
      const n = head(tail(head(as)));
      const kw = (al_equal(pty, "val") ? (() => {
        const s = al_wrap((n << 3n));
        if (((s >> 3n) === n)) {
          return s;
        } else {
          return null;
        }
      })() : (al_truthy(member(pty, ["i64", "i32", "i16", "i8", "b1"])) ? n : null));
      const tp = xavA64CspRoot(al, head(head(ps)), 16n);
      const sl = al_map_get_or(al_at(ax, 6n), head(head(ps)), -1n);
      const a0 = (
        (al_truthy(uniq) && al_truthy(fixnump(kw)))
          ? cons(cons(cons(sym("k"), kw), cons(sym("w"), tp)), acc)
          : acc
      );
      if (((!(sl === -1n)) && al_truthy(fixnump(kw)))) {
        return cons(cons(sl, cons(cons(sym("k"), kw), cons(sym("v"), tp))), a0);
      } else {
        return a0;
      }
    })() : acc)), ax, uniq);
  }
}

/**
 * Entry rename of the function parameters `fparams`: GPR-class parameters arrive in `x0..x7`, `f64`/`f32` ones in
 * `d0..d7` (0..7) and `d16..d23` (8..15, raw-f64-v2 ABI), in order (others stay unbound or on the caller stack).
 */
// local
/** @param {readonly unknown[]} ps @param {bigint} g @param {bigint} f @param {readonly unknown[]} acc @param {ReadonlyMap<unknown, unknown>} eqv @returns {readonly unknown[]} */
function xavA64CspParamRen(ps, g, f, acc, eqv) {
  if ((ps === null)) {
    return acc;
  } else {
    const ty = tail(head(ps));
    const fpP = member(ty, ["f64", "f32"]);
    const vecP = al_equal(ty, "vec");
    const slot = (al_truthy(vecP) ? -1n : (al_truthy(fpP) ? ((f < 8n) ? al_wrap((32n + f)) : ((f < 16n) ? al_wrap((40n + f)) : -1n)) : ((g < 8n) ? g : -1n)));
    return xavA64CspParamRen(tail(ps), ((al_truthy(fpP) || al_truthy(vecP)) ? g : al_wrap((g + 1n))), ((al_truthy(fpP) || al_truthy(vecP)) ? al_wrap((f + 1n)) : f), (
      (slot >= 0n)
        ? cons(cons(cons(sym("e"), slot), cons(sym("v"), xavA64CspRoot(eqv, head(head(ps)), 16n))), acc)
        : acc
    ), eqv);
  }
}

/**
 * Thread-context and Tier-2 stack words `(key . token)` of the overflow parameters `ps`: GPR parameters past the eighth
 * travel in `[x28 + 512 + 8 eidx]` (xav-a64-csp-tc-key); `f64`/`f32` parameters past the sixteenth travel on the caller
 * stack at `[x29 + 16 + 8*(f - 16)]`.
 */
// local
/** @param {readonly unknown[]} ps @param {bigint} g @param {bigint} f @param {bigint} e @param {readonly unknown[]} acc @param {ReadonlyMap<unknown, unknown>} eqv @returns {readonly unknown[]} */
function xavA64CspParamTc(ps, g, f, e, acc, eqv) {
  if ((ps === null)) {
    return acc;
  } else {
    const ty = tail(head(ps));
    const fpP = member(ty, ["f64", "f32"]);
    const vecP = al_equal(ty, "vec");
    const fpv = (al_truthy(fpP) ? fpP : vecP);
    const overTc = (al_truthy(fpP) ? null : (al_truthy(vecP) ? al_bool((f >= 8n)) : al_bool((g >= 8n))));
    const tk = cons(sym("v"), xavA64CspRoot(eqv, head(head(ps)), 16n));
    const acc1 = ((al_truthy(fpP) && (f >= 16n)) ? cons(cons(al_wrap((16n + al_wrap((8n * al_wrap((f - 16n)))))), tk), acc) : ((al_truthy(overTc) && (!al_truthy(vecP))) ? cons(cons(xavA64CspTcKey(al_wrap((512n + al_wrap((8n * e))))), tk), acc) : acc));
    return xavA64CspParamTc(tail(ps), (al_truthy(fpv) ? g : al_wrap((g + 1n))), (al_truthy(fpv) ? al_wrap((f + 1n)) : f), (al_truthy(overTc) ? al_wrap((e + (al_truthy(vecP) ? 2n : 1n))) : e), acc1, eqv);
  }
}

/**
 * The thread-context and caller incoming stack-argument words of frame map `fm` (a frame push or pop starts a new frame,
 * while the thread context and caller Tier-2 stack-argument window `[x29 + 16 ..)` stay).
 */
// local
/** @param {ReadonlyMap<unknown, unknown>} fm @returns {ReadonlyMap<unknown, unknown>} */
function xavA64CspTcWords(fm) {
  return al_map_fold(((m, k, t1) => {
    if (((k >= 1000000n) || (k >= 16n))) {
      return mapPut(m, k, t1);
    } else {
      return m;
    }
  }), new Map(), fm);
}

/**
 * Frame-map key of the thread-context word `[x28 + off]` of the extra-argument area (offsets 512 up to 8704; a call
 * clobbers them), or -1.
 */
// local
/** @param {bigint} off @returns {bigint} */
function xavA64CspTcKey(off) {
  if (((off >= 512n) && (off < 8704n) && ((off & 7n) === 0n))) {
    return al_wrap((1000000n + off));
  } else {
    return -1n;
  }
}

/**
 * In-state of machine block `b`: the join of its predecessors' out-states (each renamed on an edge into the AIR block
 * that `b` starts or lies in, xav-a64-csp-edge-ren: a pass may place a block's entry label, such as a shrink-wrapped
 * loop header, inside its range), the entry state for block 0 (its parameter registers already holding the parameters' tokens,
 * so a prologue spill of a parameter stores its token), nil while no predecessor has a state.
 */
// local
/** @param {bigint} b @param {readonly unknown[]} cfg @param {ReadonlyMap<unknown, unknown>} outs @param {readonly unknown[]} ax @param {ReadonlyMap<unknown, unknown>} bstart @param {readonly unknown[]} v @returns {unknown} */
function xavA64CspInState(b, cfg, outs, ax, bstart, v) {
  const s = al_at(al_at(cfg, 0n), b);
  const e = al_at(al_at(cfg, 1n), b);
  const ov = al_at(ax, 2n);
  const tw = al_at(ov, s);
  const bid = (bstart.has(s) ? (bstart.get(s) ?? null) : (((e === al_wrap((s + 1n))) && al_eq(head(al_at(v, s)), sym("lbl")) && bstart.has(e)) ? (bstart.get(e) ?? null) : (vecp(tw) ? al_at(tw, 0n) : -1n)));
  return xavListFold(
    ((acc, p) => {
      const o = al_map_get_or(outs, p, null);
      if ((o === null)) {
        return acc;
      } else {
        const o1 = xavA64CspEdgeRefine(o, v, cfg, p, b, ax, bid);
        const ps = al_at(al_at(cfg, 0n), p);
        const pe = al_at(al_at(cfg, 1n), p);
        const dupLbl = (
          al_bool(bstart.has(s)) &&
          (
            al_bool((!bstart.has(ps))) &&
            (
              al_bool((pe === s)) &&
              (al_bool((pe === al_wrap((ps + 1n)))) && al_eq(head(al_at(v, ps)), sym("lbl")))
            )
          )
        );
        const ch = (
          ((bid >= 0n) && (!al_truthy(dupLbl)))
            ? xavA64CspEdgeRen(ax, xavA64CspEdgeOwner(cfg, ov, p, 4n), bid, tw)
            : null
        );
        const r0 = (
          pairp(ch)
            ? xavA64CspBadSelClob(o1, xavA64CspRenameChain(o1, ch, al_at(ax, 8n)), v, cfg, p, ch, al_at(ax, 8n))
            : o1
        );
        const r = ((bid >= 0n) ? xavA64CspEdgeMovSync(r0, v, cfg, p) : r0);
        if ((acc === null)) {
          return r;
        } else {
          return xavA64CspStJoin(acc, r, al_at(ax, 8n));
        }
      }
    }),
    (
      (b === 0n)
        ? (() => {
          const s0 = xavA64CspRename(xavA64CspStEntry(), al_at(ax, 1n), al_at(ax, 8n));
          return mapPut(s0, 64n, xavListFold(
            ((m, kt) => {
              return mapPut(m, head(kt), tail(kt));
            }),
            al_at(s0, 64n),
            al_at(ax, 7n)
          ));
        })()
        : null
    ),
    al_at(al_at(cfg, 4n), b)
  );
}

/**
 * AIR owner of the edge leaving machine block `p`: the owner of its last instruction with one, else (a block of prologue
 * code only, such as a shrink-wrap bridge pushing the frame) the edge owner of its single predecessor (`k` such steps at
 * most), else nil (the prologue).
 */
// local
/** @param {readonly unknown[]} cfg @param {readonly unknown[]} ov @param {bigint} p @param {bigint} k @returns {unknown} */
function xavA64CspEdgeOwner(cfg, ov, p, k) {
  const o = xavA64CspLastOwner(ov, al_wrap((al_at(al_at(cfg, 1n), p) - 1n)), al_at(al_at(cfg, 0n), p));
  const ps = al_at(al_at(cfg, 4n), p);
  if (vecp(o)) {
    return o;
  } else if (((k > 0n) && pairp(ps) && (tail(ps) === null))) {
    return xavA64CspEdgeOwner(cfg, ov, head(ps), al_wrap((k - 1n)));
  } else {
    return null;
  }
}

/** The owner of the last instruction of ov[s, j] with an AIR owner, or nil. */
// local
/** @param {readonly unknown[]} ov @param {bigint} j @param {bigint} s @returns {unknown} */
function xavA64CspLastOwner(ov, j, s) {
  if ((j < s)) {
    return null;
  } else if (vecp(al_at(ov, j))) {
    return al_at(ov, j);
  } else {
    return xavA64CspLastOwner(ov, al_wrap((j - 1n)), s);
  }
}

/** Apply a mid-block AIR edge rename from `j - 1` into AIR block `bid` at `j`, clobbering any wrong-operand `csel`. */
// local
/** @param {readonly unknown[]} st @param {readonly unknown[]} v @param {bigint} j @param {bigint} bid @param {readonly unknown[]} ax @returns {readonly unknown[]} */
function xavA64CspMidRen(st, v, j, bid, ax) {
  const ch = xavA64CspEdgeRen(ax, al_at(al_at(ax, 2n), al_wrap((j - 1n))), bid, al_at(al_at(ax, 2n), j));
  if (pairp(ch)) {
    return xavA64CspBadSelClobIns(
      st,
      xavA64CspRenameChain(st, ch, al_at(ax, 8n)),
      al_at(v, al_wrap((j - 1n))),
      ch,
      al_at(ax, 8n)
    );
  } else {
    return st;
  }
}

/**
 * Out-state of block `b` from in-state `st` (mid-block AIR block starts renamed from the previous owner, a wrong-operand
 * `csel` before the start clobbered on both arms, including the `csneg` arm that renames after its step).
 */
// local
/** @param {readonly unknown[]} v @param {bigint} j @param {bigint} e @param {readonly unknown[]} st @param {readonly unknown[]} cx @param {readonly unknown[]} ax @param {ReadonlyMap<unknown, unknown>} bstart @param {bigint} s @returns {readonly unknown[]} */
function xavA64CspRunBlk(v, j, e, st, cx, ax, bstart, s) {
  if ((j >= e)) {
    return st;
  } else {
    const bid = ((j > s) ? al_map_get_or(bstart, j, -1n) : -1n);
    const ins = al_at(v, j);
    if (((bid >= 0n) && al_eq(head(ins), sym("csneg")))) {
      const st1 = xavA64CspStep(st, ins, j, cx);
      const ch = xavA64CspEdgeRen(ax, al_at(al_at(ax, 2n), al_wrap((j - 1n))), bid, al_at(al_at(ax, 2n), j));
      const st2 = xavA64CspRenameChain(st1, ch, al_at(ax, 8n));
      const st3 = (
        pairp(ch)
          ? xavA64CspBadSelClobIns(st1, st2, al_at(v, al_wrap((j - 1n))), ch, al_at(ax, 8n))
          : st2
      );
      return xavA64CspRunBlk(v, al_wrap((j + 1n)), e, st3, cx, ax, bstart, s);
    } else {
      const st1 = ((bid >= 0n) ? xavA64CspMidRen(st, v, j, bid, ax) : st);
      return xavA64CspRunBlk(v, al_wrap((j + 1n)), e, xavA64CspStep(st1, ins, j, cx), cx, ax, bstart, s);
    }
  }
}

/**
 * Sweep budget of the token fixpoint: far above the loop nesting depth plus the lattice height that bound the sweeps
 * of a monotone run.
 */
// local
/** @returns {bigint} */
function xavA64CspFixSweeps() {
  return 4096n;
}

/**
 * Worklist fixpoint of block in/out states: `(vec ins outs)` (vectors over the blocks), nil when it needs more than
 * `fuel` sweeps; blocks without a reaching predecessor get the unknown state (handler and address-taken entries) once
 * the worklist drains. The states live in `bid -> state` maps and the pending blocks in a set swept in block order
 * (the emission order, close to a reverse postorder), so each step costs no copy of the block table.
 */
// local
/** @param {readonly unknown[]} v @param {readonly unknown[]} cfg @param {readonly unknown[]} cx @param {readonly unknown[]} ax @param {ReadonlyMap<unknown, unknown>} bstart @param {readonly unknown[]} wl @param {ReadonlyMap<unknown, unknown>} ins @param {ReadonlyMap<unknown, unknown>} outs @param {bigint} fuel @returns {unknown} */
function xavA64CspFix(v, cfg, cx, ax, bstart, wl, ins, outs, fuel) {
  const nb = al_len(al_at(cfg, 0n));
  return xavA64CspFixRun(v, cfg, cx, ax, bstart, xavA64CspSetOf(wl), 0n, ins, outs, fuel, nb, 0n);
}

/** Set of the elements of `xs`. */
// local
/** @param {readonly unknown[]} xs @returns {ReadonlyMap<unknown, unknown>} */
function xavA64CspSetOf(xs) {
  return xavListFold(
    ((m, x) => {
      return mapPut(m, x, true);
    }),
    new Map(),
    xs
  );
}

/** First pending block of `pend` in [b, nb), or -1. */
// local
/** @param {ReadonlyMap<unknown, unknown>} pend @param {bigint} b @param {bigint} nb @returns {bigint} */
function xavA64CspNextPend(pend, b, nb) {
  if ((b >= nb)) {
    return -1n;
  } else if (pend.has(b)) {
    return b;
  } else {
    return xavA64CspNextPend(pend, al_wrap((b + 1n)), nb);
  }
}

/**
 * Sweep loop of xav-a64-csp-fix from block `c` over the pending set `pend`; `u0` is the first block that may still
 * lack an in-state, `fuel` the sweeps left.
 */
// local
/** @param {readonly unknown[]} v @param {readonly unknown[]} cfg @param {readonly unknown[]} cx @param {readonly unknown[]} ax @param {ReadonlyMap<unknown, unknown>} bstart @param {ReadonlyMap<unknown, unknown>} pend @param {bigint} c @param {ReadonlyMap<unknown, unknown>} ins @param {ReadonlyMap<unknown, unknown>} outs @param {bigint} fuel @param {bigint} nb @param {bigint} u0 @returns {unknown} */
function xavA64CspFixRun(v, cfg, cx, ax, bstart, pend, c, ins, outs, fuel, nb, u0) {
  const b = ((al_len(pend) === 0n) ? -1n : xavA64CspNextPend(pend, c, nb));
  if ((fuel <= 0n)) {
    return null;
  } else if (((b < 0n) && (al_len(pend) > 0n))) {
    return xavA64CspFixRun(v, cfg, cx, ax, bstart, pend, 0n, ins, outs, al_wrap((fuel - 1n)), nb, u0);
  } else if ((b < 0n)) {
    const u = xavA64CspFirstNull(ins, u0, nb, v, cfg);
    if ((u < 0n)) {
      return [
        vec(...(xavA64CspMapList(ins, al_wrap((nb - 1n)), null, null))),
        vec(...(xavA64CspMapList(outs, al_wrap((nb - 1n)), null, null)))
      ];
    } else {
      return xavA64CspFixRun(v, cfg, cx, ax, bstart, mapPut(new Map(), u, true), u, mapPut(ins, u, xavA64CspStUnknown()), outs, fuel, nb, al_wrap((u + 1n)));
    }
  } else {
    const rest = mapDel(pend, b);
    const in0 = (
      ((b > 0n) && (al_at(al_at(cfg, 4n), b) === null))
        ? al_map_get_or(ins, b, null)
        : xavA64CspInState(b, cfg, outs, ax, bstart, v)
    );
    if ((in0 === null)) {
      return xavA64CspFixRun(v, cfg, cx, ax, bstart, rest, b, ins, outs, fuel, nb, u0);
    } else {
      const o1 = xavA64CspRunBlk(v, al_at(al_at(cfg, 0n), b), al_at(al_at(cfg, 1n), b), in0, cx, ax, bstart, al_at(al_at(cfg, 0n), b));
      const o0 = al_map_get_or(outs, b, null);
      const o = ((o0 === null) ? o1 : xavA64CspStJoin(o0, o1, al_at(ax, 8n)));
      if (((!(o0 === null)) && al_truthy(xavA64CspStEqP(o, o0)))) {
        return xavA64CspFixRun(v, cfg, cx, ax, bstart, rest, b, mapPut(ins, b, in0), outs, fuel, nb, u0);
      } else {
        return xavA64CspFixRun(v, cfg, cx, ax, bstart, xavListFold(
          ((m, s) => {
            return mapPut(m, s, true);
          }),
          rest,
          al_at(al_at(cfg, 3n), b)
        ), b, mapPut(ins, b, in0), mapPut(outs, b, o), fuel, nb, u0);
      }
    }
  }
}

/**
 * First block in [i, nb) of `ins` without an in-state that may still be entered (it begins with a label some operand or
 * jump table names), or -1: a block nothing reaches (code a pass left behind an unconditional branch) gets no state
 * and is never checked, since it never runs.
 */
// local
/** @param {ReadonlyMap<unknown, unknown>} ins @param {bigint} i @param {bigint} nb @param {readonly unknown[]} v @param {readonly unknown[]} cfg @returns {bigint} */
function xavA64CspFirstNull(ins, i, nb, v, cfg) {
  if ((i >= nb)) {
    return -1n;
  } else if (((!ins.has(i)) &&
    (al_at(al_at(cfg, 4n), i) === null) &&
    al_truthy((() => {
      const l0 = al_at(v, al_at(al_at(cfg, 0n), i));
      return (
        al_eq(head(l0), sym("lbl")) &&
        (stringp(xavI1(l0)) && al_bool((al_at(cfg, 5n)).has(xavI1(l0))))
      );
    })()))) {
    return i;
  } else {
    return xavA64CspFirstNull(ins, al_wrap((i + 1n)), nb, v, cfg);
  }
}

/** Slot of a register location name ("x3" -> 3, "d5" -> 37), or -1. */
// local
/** @param {string} s @returns {bigint} */
function xavA64CspLocSlot(s) {
  const rg = xavA64CspReg(s);
  if ((rg === null)) {
    return -1n;
  } else if (al_equal(head(rg), "x")) {
    if ((tail(rg) < 31n)) {
      return tail(rg);
    } else {
      return -1n;
    }
  } else {
    return al_wrap((32n + tail(rg)));
  }
}

/** `(kind . num)` of a register name ("x3" -> (x . 3), "d16" -> (d . 16)), or nil. */
// local
/** @param {string} s @returns {unknown} */
function xavA64CspReg(s) {
  if ((al_len(s) < 2n)) {
    return null;
  } else {
    const k = al_sub(s, 0n, 1n);
    const ds = al_sub(s, 1n, al_len(s));
    if (((al_equal(k, "x") || al_equal(k, "d")) &&
      (al_len(ds) <= 2n) &&
      al_truthy(xavA64CspDigitsP(ds, 0n)))) {
      return cons(k, al_int(ds));
    } else {
      return null;
    }
  }
}

/** True when `s` from `i` holds only decimal digits. */
// local
/** @param {string} s @param {bigint} i @returns {boolean} */
function xavA64CspDigitsP(s, i) {
  if ((i >= al_len(s))) {
    return true;
  } else if (((al_at(s, i) >= 48n) && (al_at(s, i) <= 57n))) {
    return xavA64CspDigitsP(s, al_wrap((i + 1n)));
  } else {
    return null;
  }
}

/**
 * Diagnostic for a store outside every prologue region at `i` (frame span `fs`, count `nn`) whose bytes touch the count
 * header or the GC footprint, or nil: no store writes the header; a footprint store is an aligned 8-byte X store whose
 * every footprint word receives nil, a `val` token or a value of unknown provenance, never a raw AIR value, a frame
 * address or a clobbered register.
 */
// local
/** @param {readonly unknown[]} st @param {readonly unknown[]} ins @param {bigint} i @param {bigint} nn @param {unknown} fs @param {unknown} vt @param {ReadonlyMap<unknown, unknown>} vr @returns {(string | null)} */
function xavA64CspBodyStoreErr(st, ins, i, nn, fs, vt, vr) {
  const op = head(ins);
  if (((head(fs) < 0n) && (tail(fs) > -8n))) {
    return ("@" + al_str(i) + ": store to the count header [x29 - 8] outside the prologue");
  } else if ((!((nn > 0n) && (head(fs) < -8n) && (tail(fs) > al_wrap((-8n * al_wrap((nn + 1n)))))))) {
    return null;
  } else if ((!(al_truthy(xavA64CspXstoreP(op)) && ((al_wrap((0n - head(fs))) & 7n) === 0n)))) {
    return ("@" + al_str(i) + ": " + al_str(op) + " writes a raw, partial or misaligned word into the GC slot footprint");
  } else {
    const bad = xavListFold(
      ((acc, w) => {
        if (((!(acc === null)) || (!(al_truthy(xavA64CspInFpP(head(w), nn)))))) {
          return acc;
        } else {
          return xavA64CspGcWordBad(tail(w), vt, vr);
        }
      }),
      null,
      xavA64CspXstoreWords(st, ins, head(fs))
    );
    if ((bad === null)) {
      return null;
    } else {
      return ("@" + al_str(i) + ": " + al_str(op) + " stores " + bad + " into a GC slot");
    }
  }
}

/** `(off . token)` words an aligned X store `ins` of span start `lo` writes. */
// local
/** @param {readonly unknown[]} st @param {readonly unknown[]} ins @param {bigint} lo @returns {readonly unknown[]} */
function xavA64CspXstoreWords(st, ins, lo) {
  if (al_eq(head(ins), sym("stp-off"))) {
    return [
      cons(lo, xavA64CspGtok(st, xavI1(ins), null)),
      cons(al_wrap((lo + 8n)), xavA64CspGtok(st, xavI2(ins), null))
    ];
  } else {
    return [cons(lo, xavA64CspGtok(st, xavI1(ins), null))];
  }
}

/**
 * Description of a token no GC slot may hold, or nil. A GC slot word is nil or a fixnum constant (low 3 bits clear),
 * the token of a `val` value (strong or weak, by its identity class, xav-a64-csp-val-roots), or a `b1` value (0, or 1,
 * whose tag-1 word points into page 0, outside every heap, so the collector skips it); any other token (a raw `i64`,
 * `ptr`, `f64` or vector value, a frame address, a fresh or unknown word, an entry or clobbered register, a raw
 * constant) is rejected. An AIR-free dump (`vt` nil) has no value tokens: only constants, frame addresses and
 * clobbered registers are judged.
 */
// local
/** @param {ReadonlyMap<unknown, unknown>} vr @returns {(string | null)} */
function xavA64CspGcWordBad(x, vt, vr) {
  const ty = (
    (pairp(xavA64CspTnames(x)) && mapp(vt))
      ? al_map_get_or(vt, head(xavA64CspTnames(x)), "?")
      : ""
  );
  if (al_truthy(xavA64CspFrameTokP(x))) {
    return "a frame address";
  } else if (al_eq(x, sym("clob"))) {
    return "a clobbered register";
  } else if ((al_eq(x, sym("gcok")) ||
    al_eq(x, sym("fxk")) ||
    al_eq(x, sym("tag0")) ||
    al_eq(x, sym("eroot")))) {
    return null;
  } else if ((pairp(x) && al_eq(head(x), sym("f0")))) {
    return null;
  } else if ((pairp(x) && al_eq(head(x), sym("e")) && (tail(x) >= 19n) && (tail(x) <= 22n))) {
    return null;
  } else if ((pairp(x) && al_eq(head(x), sym("csel")))) {
    return al_or(xavA64CspGcWordBad(nth(1n, x), vt, vr), () => xavA64CspGcWordBad(nth(2n, x), vt, vr));
  } else if ((pairp(x) && al_eq(head(x), sym("k")))) {
    if (((tail(x) === 7n) || (tail(x) === 15n) || ((tail(x) & 7n) === 0n))) {
      return null;
    } else {
      return ("the raw constant " + al_str(tail(x)));
    }
  } else if ((!mapp(vt))) {
    return null;
  } else if (pairp(xavA64CspTnames(x))) {
    if (al_truthy(xavListFold(
      ((acc, nm) => {
        return (
          al_truthy(acc)
            ? acc
            : al_or(member(al_map_get_or(vt, nm, "?"), ["val", "b1"]), () => al_bool(vr.has(nm)))
        );
      }),
      null,
      xavA64CspTnames(x)
    ))) {
      return null;
    } else {
      return ("the raw " + ty + " value " + head(xavA64CspTnames(x)));
    }
  } else {
    return ("a word of unproven type " + al_str(x));
  }
}

/** True when a register of `regs` or a frame word of `st` admitted by `ok-w` holds a token naming `name`. */
// local
/** @param {readonly unknown[]} st @param {string} name @param {readonly unknown[]} regs @param {((a0: bigint) => boolean)} okW @returns {boolean} */
function xavA64CspHeldP(st, name, regs, okW) {
  return al_or(
    xavListFold(
      ((acc, r) => {
        return (al_truthy(acc) ? acc : xavA64CspTokHasP(al_at(st, r), name));
      }),
      null,
      regs
    ),
    () => al_map_fold(((acc, k, t1) => {
      return (al_truthy(acc) ? acc : (al_truthy(xavA64CspTokHasP(t1, name)) ? okW(k) : null));
    }), null, al_at(st, 64n))
  );
}

/** Register slot lists of xav-a64-csp-held-p: every slot, the root registers, the raw callee-saved ones. */
// local
/** @param {bigint} r @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xavA64CspAllSlots(r, acc) {
  if ((r < 0n)) {
    return acc;
  } else {
    return xavA64CspAllSlots(al_wrap((r - 1n)), ((r === 31n) ? acc : cons(r, acc)));
  }
}

/**
 * A-CSP-2/3: diagnostic for the values `L(c)` (`(name . type)`) at a safepoint call `j` (pre-state `st`), or nil: no
 * `ptr` or vector is live across it (P1); every `val` of `L(c)` that some location holds by name is held in a root
 * register `x19..x22` or a counted GC slot (never only in a raw callee-saved register, a raw slot or a caller-saved
 * register). The call's token semantics then make every other copy, and every GC-relevant word of unknown name outside
 * the roots (`gcok`), stale, so no later instruction may read them (xav-a64-csp-stale).
 */
// local
/** @param {readonly unknown[]} st @param {bigint} j @param {readonly unknown[]} lc @param {bigint} nn @param {ReadonlyMap<unknown, unknown>} pl @param {ReadonlyMap<unknown, unknown>} gcs @param {ReadonlyMap<unknown, unknown>} fp @returns {(string | null)} */
function xavA64CspR1Err(st, j, lc, nn, pl, gcs, fp) {
  return al_or(
    xavListFold(
      ((acc, nt) => {
        const sl = al_map_get_or(pl, head(nt), -1n);
        if ((!(acc === null))) {
          return acc;
        } else if (al_truthy(member(tail(nt), ["ptr", "vec"]))) {
          return ("@" + al_str(j) + ": " + tail(nt) + " value " + head(nt) + " is live across a cold safepoint");
        } else if ((al_equal(tail(nt), "val") &&
          (al_truthy(xavA64CspHeldP(st, head(nt), xavA64CspAllSlots(63n, null), ((k) => {
              return true;
            }))) ||
            (fp.has(head(nt)) &&
              (sl >= 19n) &&
              (sl <= 22n) &&
              (!(al_truthy(xavA64CspGcSafeP(al_at(st, sl), gcs)))))) &&
          (!(al_truthy(xavA64CspHeldP(st, head(nt), [19n, 20n, 21n, 22n], ((k) => {
            return xavA64CspInFpP(k, nn);
          }))))))) {
          return ("@" + al_str(j) + ": val " + head(nt) + " live across a cold safepoint is in no root register or GC slot");
        } else {
          return null;
        }
      }),
      null,
      lc
    ),
    () => null
  );
}

/** A-CSP-5: diagnostic for a value of `names` whose token no register or frame word holds at `j`, or nil. */
// local
/** @param {readonly unknown[]} st @param {bigint} j @param {readonly unknown[]} names @returns {(string | null)} */
function xavA64CspAvailErr(st, j, names) {
  return xavListFold(
    ((acc, nm) => {
      if ((!(acc === null))) {
        return acc;
      } else if (al_truthy(xavA64CspHeldP(st, nm, xavA64CspAllSlots(63n, null), ((k) => {
        return true;
      })))) {
        return null;
      } else {
        return ("@" + al_str(j) + ": AIR value " + nm + " used after a cold safepoint is no longer held anywhere (missing or wrong" + " reload)");
      }
    }),
    null,
    names
  );
}

/**
 * Address-index mask of a frame store `ins` (the stored registers themselves may hold anything: a store of a clobbered
 * register into the frame is caught where its word is used, the GC footprint rejecting it outright).
 */
// local
/** @param {readonly unknown[]} ins @returns {bigint} */
function xavA64CspStoreSrcMask(ins) {
  const d = xavA64DynIndex(ins);
  if ((al_truthy(fixnump(d)) && (d >= 0n) && (d < 31n))) {
    return xavBit(d);
  } else {
    return 0n;
  }
}

/**
 * Diagnostic for a read of a clobbered or stale register by `ins` at `j` (pre-state `st`), or nil: a value source of a
 * computation, compare, branch or call, an address base, or the stored register of any store outside the x29 frame
 * (only a frame store's token travels into a word the checks follow). A push through `sp` of a clobbered scratch
 * register (the Typed Alien-S `l.cas` lowering) is exempt only in an AIR-free dump (`air-p` nil).
 */
// local
/** @param {readonly unknown[]} st @param {readonly unknown[]} ins @param {bigint} j @param {boolean} airP @param {readonly unknown[]} v @returns {(string | null)} */
function xavA64CspClobReadErr(st, ins, j, airP, v) {
  const ss = xavA64CspStoreSpan(ins);
  const frameP = (
    pairp(ss) &&
    (
      pairp(xavA64CspGtok(st, head(ss), true)) &&
      al_eq(head(xavA64CspGtok(st, head(ss), true)), sym("f"))
    )
  );
  const gm0 = (xavA64CspGprReads(ins) | (al_eq(head(ins), sym("ret")) ? (xavBit(30n) | al_wrap((127n << 19n))) : 0n));
  const gm = (al_truthy(frameP) ? (xavA64CspStoreSrcMask(ins) | ((head(ss) < 31n) ? xavBit(head(ss)) : 0n)) : (((!al_truthy(airP)) && al_truthy(xavA64CspSpPushP(ins))) ? 0n : (al_truthy(xavA64CspFarX16SaveP(v, j)) ? 0n : (al_truthy(xavA64CspArenaUwPushP(v, j)) ? 0n : gm0))));
  const fm = (al_truthy(frameP) ? 0n : xavA64CspFpReads(ins));
  const g = xavA64CspFirstClob(st, gm, 0n, 31n, 0n);
  const f = xavA64CspFirstClob(st, fm, 0n, 32n, 32n);
  if ((g >= 0n)) {
    return ("@" + al_str(j) + ": x" + al_str(g) + " read after a call clobbered it (live across the call or a label)");
  } else if ((f >= 0n)) {
    return ("@" + al_str(j) + ": d" + al_str(f) + " read after a call clobbered it");
  } else if ((xavA64CspFirstStale(st, gm, 0n, 31n, 0n) >= 0n)) {
    return ("@" + al_str(j) + ": x" + al_str(xavA64CspFirstStale(st, gm, 0n, 31n, 0n)) + " read after a safepoint left it stale (a GC word outside the roots)");
  } else if ((xavA64CspFirstStale(st, fm, 0n, 32n, 32n) >= 0n)) {
    return ("@" + al_str(j) + ": d" + al_str(xavA64CspFirstStale(st, fm, 0n, 32n, 32n)) + " read after a safepoint left it stale (a GC word outside the roots)");
  } else {
    return null;
  }
}

/**
 * True when `v[j]` is one of the 5 `stp-pre` saves of the exact 13-instruction `h.catch-ret` `rt_arena_unwind_to`
 * save/restore bracket (xav-a64-arena-uw-bracket-p): `stp-pre`/`ldp-post` preserves any clobbered tokens verbatim.
 */
// local
/** @param {readonly unknown[]} v @param {bigint} j @returns {boolean} */
function xavA64CspArenaUwPushP(v, j) {
  const n = al_len(v);
  return (
    (j >= 0n)
      ? (
        (j < n)
          ? (
            al_eq(head(al_at(v, j)), sym("stp-pre"))
              ? al_or(
                xavA64ArenaUwBracketP(v, j, n),
                () => al_or(
                  ((j >= 1n) ? xavA64ArenaUwBracketP(v, al_wrap((j - 1n)), n) : null),
                  () => al_or(
                    ((j >= 2n) ? xavA64ArenaUwBracketP(v, al_wrap((j - 2n)), n) : null),
                    () => al_or(
                      ((j >= 3n) ? xavA64ArenaUwBracketP(v, al_wrap((j - 3n)), n) : null),
                      () => ((j >= 4n) ? xavA64ArenaUwBracketP(v, al_wrap((j - 4n)), n) : null)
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

/**
 * True for an X store or pair store through `sp` (a register push below the frame, as the Typed Alien-S `l.cas`
 * lowering saves its scratch registers): the pushed registers' values travel into the stack, not into a computation.
 */
// local
/** @param {readonly unknown[]} ins @returns {boolean} */
function xavA64CspSpPushP(ins) {
  switch (head(ins)) {
    case sym("stp-pre"):
    case sym("stp-off"):
    {
      return al_equal(xavI3(ins), 31n);
    }
    case sym("str-x"):
    case sym("stur-x"):
    case sym("str-pre"):
    {
      return al_equal(xavI2(ins), 31n);
    }
    default:
    {
      return null;
    }
  }
}

/**
 * First register `r < lim` of mask `m` whose slot `base + r` is stale (a GC word a safepoint left outside the roots),
 * or -1.
 */
// local
/** @param {readonly unknown[]} st @param {bigint} m @param {bigint} r @param {bigint} lim @param {bigint} base @returns {bigint} */
function xavA64CspFirstStale(st, m, r, lim, base) {
  if (((r >= lim) || (m === 0n))) {
    return -1n;
  } else if (((!((m & xavBit(r)) === 0n)) && al_eq(al_at(st, al_wrap((base + r))), sym("stale")))) {
    return r;
  } else {
    return xavA64CspFirstStale(st, m, al_wrap((r + 1n)), lim, base);
  }
}

/** First register `r < lim` of mask `m` whose slot `base + r` is clobbered, or -1. */
// local
/** @param {readonly unknown[]} st @param {bigint} m @param {bigint} r @param {bigint} lim @param {bigint} base @returns {bigint} */
function xavA64CspFirstClob(st, m, r, lim, base) {
  if (((r >= lim) || (m === 0n))) {
    return -1n;
  } else if (((!((m & xavBit(r)) === 0n)) && al_eq(al_at(st, al_wrap((base + r))), sym("clob")))) {
    return r;
  } else {
    return xavA64CspFirstClob(st, m, al_wrap((r + 1n)), lim, base);
  }
}

/**
 * Diagnostic for instruction `ins` at `j` in pre-state `st`, or nil (`k` = `(vec nn pro-map v vt watch gc-names)`, `vt`
 * nil for an AIR-free dump): clobbered reads, stores through an unknown x29-derived address, prologue and body
 * footprint stores, loads of a frame word below x29 that no path to the load wrote (GC or raw slot), and the root and
 * availability watches of the safepoint calls.
 */
// local
/** @param {readonly unknown[]} st @param {readonly unknown[]} ins @param {bigint} j @param {readonly unknown[]} k @returns {(string | null)} */
function xavA64CspInsErr(st, ins, j, k) {
  const nn = al_at(k, 0n);
  const ss = xavA64CspStoreSpan(ins);
  const bt = (pairp(ss) ? xavA64CspGtok(st, head(ss), true) : null);
  const fs = (
    (pairp(bt) && al_eq(head(bt), sym("f")))
      ? cons(al_wrap((tail(bt) + head(tail(ss)))), al_wrap((tail(bt) + tail(tail(ss)))))
      : null
  );
  const ls = (pairp(ss) ? null : xavA64CspLoadSpan(ins));
  const lt = (pairp(ls) ? xavA64CspGtok(st, head(ls), true) : null);
  const lw = ((pairp(lt) && al_eq(head(lt), sym("f"))) ? al_wrap((tail(lt) + head(tail(ls)))) : null);
  const pro = al_at(al_at(k, 1n), j);
  return al_or(
    xavA64CspClobReadErr(st, ins, j, al_bool((!(al_at(k, 3n) === null))), al_at(k, 2n)),
    () => al_or(
      xavA64CspDynAddrErr(st, ins, j),
      () => al_or(
        xavA64CspPpErr(st, ins, j, nn),
        () => al_or(
          ((al_eq(bt, sym("fpu")) && (!(al_truthy(xavA64CspFarX16SaveP(al_at(k, 2n), j))))) ? ("@" + al_str(j) + ": store through an x29-derived register of unknown offset") : ((al_eq(lt, sym("fpu")) && (!(al_truthy(xavA64CspFarX16ReloadP(al_at(k, 2n), j))))) ? ("@" + al_str(j) + ": load through an x29-derived register of unknown offset") : (al_eq(lt, sym("tcu")) ? ("@" + al_str(j) + ": load through a thread-context register of unknown offset") : ((pairp(fs) && (pro >= 0n)) ? xavA64CspProStoreErr(al_at(k, 2n), pro, j, nn, fs) : (pairp(fs) ? xavA64CspBodyStoreErr(st, ins, j, nn, fs, al_at(k, 3n), al_at(k, 5n)) : ((al_truthy(fixnump(lw)) &&
            (lw < 0n) &&
            al_eq(al_map_get_or(al_at(st, 64n), lw, al_at(st, 65n)), sym("undef"))) ? ("@" + al_str(j) + ": load of " + (al_truthy(xavA64CspInFpP(lw, nn)) ? "a GC" : "a raw") + " frame slot [x29 - " + al_str(al_wrap((0n - lw))) + "] that no store on some path to it writes") : null)))))),
          () => xavListFold(
            ((acc, w) => {
              if ((!(acc === null))) {
                return acc;
              } else if (al_eq(head(w), sym("r1"))) {
                return xavA64CspR1Err(st, j, tail(w), nn, al_at(k, 6n), al_at(k, 5n), al_at(k, 7n));
              } else {
                return xavA64CspAvailErr(st, j, tail(w));
              }
            }),
            null,
            al_map_get_or(al_at(k, 4n), j, null)
          )
        )
      )
    )
  );
}

/**
 * Check pass over blocks [b, nb) from their fixpoint in-states: the first diagnostic, or nil; records the x29 frame
 * span of every store and load on `spans` (`j -> (lo . hi)` / `j -> (lo . w)`).
 */
// local
/** @param {readonly unknown[]} v @param {readonly unknown[]} cfg @param {readonly unknown[]} insV @param {readonly unknown[]} cx @param {readonly unknown[]} ax @param {ReadonlyMap<unknown, unknown>} bstart @param {readonly unknown[]} k @param {bigint} b @param {bigint} nb @returns {(string | null)} */
function xavA64CspCheckBlks(v, cfg, insV, cx, ax, bstart, k, b, nb) {
  if ((b >= nb)) {
    return null;
  } else {
    const st = al_at(insV, b);
    if ((st === null)) {
      return xavA64CspCheckBlks(v, cfg, insV, cx, ax, bstart, k, al_wrap((b + 1n)), nb);
    } else {
      const e = xavA64CspCheckRun(v, al_at(al_at(cfg, 0n), b), al_at(al_at(cfg, 1n), b), st, cx, ax, bstart, k, al_at(al_at(cfg, 0n), b));
      if ((!(e === null))) {
        return e;
      } else {
        return xavA64CspCheckBlks(v, cfg, insV, cx, ax, bstart, k, al_wrap((b + 1n)), nb);
      }
    }
  }
}

/**
 * xav-a64-csp-check-blks over one block's instructions v[j, e) (block start `s`): each instruction's pre-state checks,
 * then the post-instruction availability watches of xav-a64-csp-watches on its post-state.
 */
// local
/** @param {readonly unknown[]} v @param {bigint} j @param {bigint} e @param {readonly unknown[]} st @param {readonly unknown[]} cx @param {readonly unknown[]} ax @param {ReadonlyMap<unknown, unknown>} bstart @param {readonly unknown[]} k @param {bigint} s @returns {(string | null)} */
function xavA64CspCheckRun(v, j, e, st, cx, ax, bstart, k, s) {
  if ((j >= e)) {
    return null;
  } else {
    const bid = ((j > s) ? al_map_get_or(bstart, j, -1n) : -1n);
    const st1 = ((bid >= 0n) ? xavA64CspMidRen(st, v, j, bid, ax) : st);
    const err = xavA64CspInsErr(st1, al_at(v, j), j, k);
    const st2 = ((err === null) ? xavA64CspStep(st1, al_at(v, j), j, cx) : st1);
    const pw = ((err === null) ? al_map_get_or(al_at(k, 4n), al_wrap((-2n - j)), null) : null);
    const err2 = (
      (pw === null)
        ? null
        : xavListFold(
          ((acc, w) => {
            if ((acc === null)) {
              return xavA64CspAvailErr(st2, j, tail(w));
            } else {
              return acc;
            }
          }),
          null,
          pw
        )
    );
    if ((!(err === null))) {
      return err;
    } else if ((!(err2 === null))) {
      return err2;
    } else {
      return xavA64CspCheckRun(v, al_wrap((j + 1n)), e, st2, cx, ax, bstart, k, s);
    }
  }
}

/**
 * Straight-line x29 span vectors of `v`: `(vec stores loads)` with `stores[j] = (lo . hi)` and `loads[j] = (lo . w)`
 * for frame accesses through x29 or an adjacent x29-derived address register (xav-a64-csp-xb-step, reset at labels).
 */
// local
/** @param {readonly unknown[]} v @param {bigint} j @param {bigint} n @param {unknown} xb @param {unknown} kb @param {readonly unknown[]} sa @param {readonly unknown[]} la @returns {readonly unknown[]} */
function xavA64CspSpans(v, j, n, xb, kb, sa, la) {
  if ((j >= n)) {
    return [vec(...reverse(sa)), vec(...reverse(la))];
  } else {
    const ins = al_at(v, j);
    const fs = xavA64CspFspan(ins, xb);
    const ls = xavA64CspLoadSpan(ins);
    const lb = (pairp(ls) ? xavA64CspFb(head(ls), xb) : null);
    const lsp = (al_truthy(fixnump(lb)) ? cons(al_wrap((lb + head(tail(ls)))), tail(tail(ls))) : null);
    const lblP = al_eq(head(ins), sym("lbl"));
    return xavA64CspSpans(v, al_wrap((j + 1n)), n, (al_truthy(lblP) ? null : xavA64CspXbStep(ins, xb, kb)), (al_truthy(lblP) ? null : xavA64CspKbStep(ins, kb)), cons((pairp(fs) ? fs : null), sa), cons(lsp, la));
  }
}

/** True for a multi-value receiver label or branch (`.Lmvsng_`, `.Lmvdon_`, `.Lmv8n_`), which a site scan walks across. */
// local
/** @param {readonly unknown[]} ins @returns {boolean} */
function xavA64CspMvCutP(ins) {
  const l = (al_eq(head(ins), sym("lbl")) ? xavI1(ins) : xavA64CspBrTgt(ins));
  return (
    stringp(l)
      ? al_or(
        xavStrStartsWithP(l, ".Lmvsng_"),
        () => al_or(xavStrStartsWithP(l, ".Lmvdon_"), () => xavStrStartsWithP(l, ".Lmv8n_"))
      )
      : null
  );
}

/**
 * True for an instruction that ends a site scan: a cut other than a multi-value receiver label or branch, or an
 * epilogue callee-saved restore `(ldp-off 20 19 29 -3)`.
 */
// local
/** @param {readonly unknown[]} ins @returns {boolean} */
function xavA64CspSiteCutP(ins) {
  return al_or(
    (al_truthy(xavA64CspCutP(ins)) ? al_bool((!al_truthy(xavA64CspMvCutP(ins)))) : null),
    () => al_equal(ins, [sym("ldp-off"), 20n, 19n, 29n, -3n])
  );
}

/** True for a caller-saved register a cold-safepoint plan may hold (`x0..x15`, `d0..d7`, `d16..d31`). */
// local
/** @param {unknown} rg @returns {boolean} */
function xavA64CspCsRegP(rg) {
  return (
    pairp(rg)
      ? (
        al_truthy(fixnump(tail(rg)))
          ? (
            (tail(rg) >= 0n)
              ? (
                al_equal(head(rg), "x")
                  ? al_bool((tail(rg) <= 15n))
                  : (al_bool((tail(rg) <= 31n)) && (al_bool((tail(rg) <= 7n)) || al_bool((tail(rg) >= 16n))))
              )
              : null
          )
          : null
      )
      : null
  );
}

/**
 * `(rg off)` entries of the 8-byte caller-saved register frame access at `j` (`ld-p`: loads, else stores), from the
 * span vectors `sp`.
 */
// local
/** @param {readonly unknown[]} v @param {readonly unknown[]} sp @param {bigint} j @param {boolean} ldP @returns {readonly unknown[]} */
function xavA64CspAccEnts(v, sp, j, ldP) {
  const ins = al_at(v, j);
  const op = head(ins);
  const s = (al_truthy(ldP) ? al_at(al_at(sp, 1n), j) : al_at(al_at(sp, 0n), j));
  const lo = (pairp(s) ? head(s) : 0n);
  const raw = ((!pairp(s)) ? null : (al_truthy(member(op, (al_truthy(ldP) ? [sym("ldur-x"), sym("ldr-x")] : [sym("stur-x"), sym("str-x")]))) ? [[cons("x", xavI1(ins)), lo]] : (al_truthy(member(op, (al_truthy(ldP) ? [sym("ldur-d"), sym("ldr-d")] : [sym("stur-d"), sym("str-d")]))) ? [[cons("d", xavI1(ins)), lo]] : (al_eq(op, (al_truthy(ldP) ? sym("ldp-off") : sym("stp-off"))) ? [[cons("x", xavI1(ins)), lo], [cons("x", xavI2(ins)), al_wrap((lo + 8n))]] : (al_eq(op, (al_truthy(ldP) ? sym("ldp-d-off") : sym("stp-d-off"))) ? [[cons("d", xavI1(ins)), lo], [cons("d", xavI2(ins)), al_wrap((lo + 8n))]] : null)))));
  return xavListFold(
    ((acc, e) => {
      if (al_truthy(xavA64CspCsRegP(nth(0n, e)))) {
        return cons(e, acc);
      } else {
        return acc;
      }
    }),
    null,
    raw
  );
}

/** First index of the run containing `k` (just after the previous site cut). */
// local
/** @param {readonly unknown[]} v @param {bigint} k @returns {bigint} */
function xavA64CspRunStart(v, k) {
  if (((k < 0n) || al_truthy(xavA64CspSiteCutP(al_at(v, k))))) {
    return al_wrap((k + 1n));
  } else {
    return xavA64CspRunStart(v, al_wrap((k - 1n)));
  }
}

/** True when the span `s` (`(lo . hi)` or `(lo . w)` when `w-p`) overlaps the word `[off, off + 8)`. */
// local
/** @param {bigint} off @param {boolean} wP @returns {boolean} */
function xavA64CspSpanHitsP(s, off, wP) {
  return (
    pairp(s) &&
    (
      al_bool((head(s) < al_wrap((off + 8n)))) &&
      al_bool(((al_truthy(wP) ? al_wrap((head(s) + tail(s))) : tail(s)) > off))
    )
  );
}

/** Index of the last store to the word `off` in v[s, j], or -1 (scanning back from `j`). */
// local
/** @param {readonly unknown[]} sp @param {bigint} j @param {bigint} s @param {bigint} off @returns {bigint} */
function xavA64CspLastStore(sp, j, s, off) {
  if ((j < s)) {
    return -1n;
  } else if (al_truthy(xavA64CspSpanHitsP(al_at(al_at(sp, 0n), j), off, null))) {
    return j;
  } else {
    return xavA64CspLastStore(sp, al_wrap((j - 1n)), s, off);
  }
}

/** True when no load in v(i, k) reads the word `off`. */
// local
/** @param {readonly unknown[]} sp @param {bigint} i @param {bigint} k @param {bigint} off @returns {boolean} */
function xavA64CspNoLoadP(sp, i, k, off) {
  if ((i >= k)) {
    return true;
  } else if (al_truthy(xavA64CspSpanHitsP(al_at(al_at(sp, 1n), i), off, true))) {
    return null;
  } else {
    return xavA64CspNoLoadP(sp, al_wrap((i + 1n)), k, off);
  }
}

/** Index of the first instruction from `j` in its site scan that loads (`any-p`) or stores the word `off`, or -1. */
// local
/** @param {readonly unknown[]} v @param {readonly unknown[]} sp @param {bigint} j @param {bigint} n @param {bigint} off @param {boolean} anyP @returns {bigint} */
function xavA64CspFirstTouch(v, sp, j, n, off, anyP) {
  if (((j >= n) || al_truthy(xavA64CspSiteCutP(al_at(v, j))))) {
    return -1n;
  } else if (((al_truthy(anyP) && al_truthy(xavA64CspSpanHitsP(al_at(al_at(sp, 1n), j), off, true))) ||
    al_truthy(xavA64CspSpanHitsP(al_at(al_at(sp, 0n), j), off, null)))) {
    return j;
  } else {
    return xavA64CspFirstTouch(v, sp, al_wrap((j + 1n)), n, off, anyP);
  }
}

/** Register stored to the frame word `off` by the X store at `j` (single or either half of a pair), or -1. */
// local
/** @param {readonly unknown[]} v @param {readonly unknown[]} sp @param {bigint} j @param {bigint} off @returns {bigint} */
function xavA64CspWordSrc(v, sp, j, off) {
  const ins = al_at(v, j);
  const s = al_at(al_at(sp, 0n), j);
  if ((!pairp(s))) {
    return -1n;
  } else if ((al_truthy(member(head(ins), [sym("stur-x"), sym("str-x")])) && (head(s) === off))) {
    return xavI1(ins);
  } else if ((al_eq(head(ins), sym("stp-off")) && (head(s) === off))) {
    return xavI1(ins);
  } else if ((al_eq(head(ins), sym("stp-off")) && (al_wrap((head(s) + 8n)) === off))) {
    return xavI2(ins);
  } else {
    return -1n;
  }
}

/**
 * True when GPR `r` holds nil at the scrub store after `lo`: scanning back from `j`, a `(movz r 7 0)` comes before any
 * instruction other than a store or a frame address computation that names `r`.
 */
// local
/** @param {readonly unknown[]} v @param {bigint} j @param {bigint} lo @param {bigint} r @returns {boolean} */
function xavA64CspNilSrcP(v, j, lo, r) {
  if ((j <= lo)) {
    return null;
  } else if (al_equal(al_at(v, j), [sym("movz"), r, 7n, 0n])) {
    return true;
  } else if (pairp(xavA64CspStoreSpan(al_at(v, j)))) {
    return xavA64CspNilSrcP(v, al_wrap((j - 1n)), lo, r);
  } else if ((!((xavA64GprWriteMask(al_at(v, j)) & xavBit(r)) === 0n))) {
    return null;
  } else {
    return xavA64CspNilSrcP(v, al_wrap((j - 1n)), lo, r);
  }
}

/**
 * Reload index of save entry `e` = `(rg off)` of the `bl` at `k` (run start `s`), or -1 when it is no save/reload pair:
 * the word's last store before the call is the save of `rg` and no load reads it before the call, and the first access
 * after the call is the reload of `rg`.
 */
// local
/** @param {readonly unknown[]} v @param {readonly unknown[]} sp @param {bigint} k @param {bigint} s @param {readonly unknown[]} e @returns {bigint} */
function xavA64CspSaveReload(v, sp, k, s, e) {
  const off = nth(1n, e);
  const si = xavA64CspLastStore(sp, al_wrap((k - 1n)), s, off);
  const ri = (
    ((si >= 0n) &&
      (!(member(e, xavA64CspAccEnts(v, sp, si, null)) === null)) &&
      al_truthy(xavA64CspNoLoadP(sp, al_wrap((si + 1n)), k, off)))
      ? xavA64CspFirstTouch(v, sp, al_wrap((k + 1n)), al_len(v), off, true)
      : -1n
  );
  if (((ri >= 0n) && (!(member(e, xavA64CspAccEnts(v, sp, ri, true)) === null)))) {
    return ri;
  } else {
    return -1n;
  }
}

/**
 * True when the GC slot `off` reloaded at `ri` is next stored with the nil scrub from `x16` / `x17` (set to nil after the
 * call at `k`).
 */
// local
/** @param {readonly unknown[]} v @param {readonly unknown[]} sp @param {bigint} ri @param {bigint} off @param {bigint} k @returns {boolean} */
function xavA64CspScrubbedP(v, sp, ri, off, k) {
  const sc = xavA64CspFirstTouch(v, sp, al_wrap((ri + 1n)), al_len(v), off, null);
  return (
    (sc >= 0n)
      ? (() => {
        const r = xavA64CspWordSrc(v, sp, sc, off);
        return (((r === 16n) || (r === 17n)) ? xavA64CspNilSrcP(v, al_wrap((sc - 1n)), k, r) : null);
      })()
      : null
  );
}

/** Class of a plan entry: `fp` for a D register, `val` for a GC slot, `raw` otherwise. */
// local
/** @param {unknown} rg @param {bigint} off @param {bigint} nn @returns {string} */
function xavA64CspClass(rg, off, nn) {
  if (al_equal(head(rg), "d")) {
    return "fp";
  } else if (al_truthy(xavA64CspInFpP(off, nn))) {
    return "val";
  } else {
    return "raw";
  }
}

/**
 * `(plan . unscrubbed)` of the `bl` at `k`: the save/reload pairs of caller-saved registers in its run (GC slots
 * only when scrubbed with nil after the reload) as `(rg class off)`, and the GC slot pairs left unscrubbed.
 */
/** @param {readonly unknown[]} v @param {readonly unknown[]} sp @param {bigint} k @param {bigint} nn @returns {unknown} */
function xavA64CspRecognize(v, sp, k, nn) {
  const s = xavA64CspRunStart(v, al_wrap((k - 1n)));
  const ss = xavListFold(
    ((acc, j) => {
      return append(xavA64CspAccEnts(v, sp, j, null), acc);
    }),
    null,
    xavA64CspRange(s, k, null)
  );
  return xavListFold(
    ((acc, e) => {
      const cls = xavA64CspClass(nth(0n, e), nth(1n, e), nn);
      const ent = [nth(0n, e), cls, nth(1n, e)];
      const ri = (al_truthy(member(ent, head(acc))) ? -1n : xavA64CspSaveReload(v, sp, k, s, e));
      if ((ri < 0n)) {
        return acc;
      } else if (((!(al_equal(cls, "val"))) || al_truthy(xavA64CspScrubbedP(v, sp, ri, nth(1n, e), k)))) {
        return cons(cons(ent, head(acc)), tail(acc));
      } else {
        return cons(head(acc), cons(ent, tail(acc)));
      }
    }),
    cons(null, null),
    ss
  );
}

/** Indices [s, e) as a list. */
// local
/** @param {bigint} s @param {bigint} e @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xavA64CspRange(s, e, acc) {
  if ((s >= e)) {
    return reverse(acc);
  } else {
    return xavA64CspRange(al_wrap((s + 1n)), e, cons(s, acc));
  }
}

/** True when the entry lists `a` and `b` hold the same members. */
// local
/** @param {readonly unknown[]} a @param {readonly unknown[]} b @returns {boolean} */
function xavA64CspSetEqP(a, b) {
  return (
    (xavListLen(a) === xavListLen(b))
      ? xavListFold(
        ((ok, x) => {
          return (al_truthy(ok) ? al_bool((!(member(x, b) === null))) : null);
        }),
        true,
        a
      )
      : null
  );
}

/** True when `ins` writes plan register `rg`. */
// local
/** @param {readonly unknown[]} ins @param {unknown} rg @returns {boolean} */
function xavA64CspWritesP(ins, rg) {
  if (al_equal(head(rg), "x")) {
    return al_bool((!((xavA64GprWriteMask(ins) & xavBit(tail(rg))) === 0n)));
  } else {
    return al_or(
      member(head(ins), [sym("bl"), sym("blr")]),
      () => al_bool((!((xavA64FpDestMask(ins) & xavBit(tail(rg))) === 0n)))
    );
  }
}

/**
 * A-CSP-5: between the call at `k` and the reload at `ri`, a saved register (an ABI result register `x0..x7` / `d0..d7`
 * included: a result is captured by reading it, never by writing the saved register) is never written, except by the
 * far-offset address `sub Xr, x29, #k` of its own `ldr Xr, [Xr]` reload.
 */
// local
/** @param {readonly unknown[]} v @param {bigint} j @param {bigint} ri @param {unknown} rg @returns {(string | null)} */
function xavA64CspReloadErr(v, j, ri, rg) {
  if ((j >= ri)) {
    return null;
  } else if ((al_equal(head(rg), "x") &&
    al_equal(xavI2(al_at(v, ri)), tail(rg)) &&
    al_truthy(xavA64CspAddrChainP(v, j, ri, tail(rg))))) {
    return null;
  } else if ((al_equal(head(rg), "x") &&
    (tail(rg) >= 1n) &&
    (tail(rg) <= 7n) &&
    al_equal(al_at(v, j), [sym("csel"), tail(rg), tail(rg), 16n, "gt"]) &&
    (j > 0n) &&
    al_eq(head(al_at(v, al_wrap((j - 1n)))), sym("ccmp-i")))) {
    return xavA64CspReloadErr(v, al_wrap((j + 1n)), ri, rg);
  } else if (al_truthy(xavA64CspWritesP(al_at(v, j), rg))) {
    return ("@" + al_str(j) + ": saved " + head(rg) + al_str(tail(rg)) + " written between the call and its reload");
  } else {
    return xavA64CspReloadErr(v, al_wrap((j + 1n)), ri, rg);
  }
}

/**
 * True when v[j, ri) is the far-offset address chain of register `r` for its reload at `ri`: immediate adds and
 * subtracts into `r`, the first from x29, the others from `r`.
 */
// local
/** @param {readonly unknown[]} v @param {bigint} j @param {bigint} ri @param {bigint} r @returns {boolean} */
function xavA64CspAddrChainP(v, j, ri, r) {
  if ((j >= ri)) {
    return true;
  } else if (al_truthy((() => {
    const ins = al_at(v, j);
    return (
      al_truthy(member(head(ins), [sym("sub-i"), sym("sub-i12"), sym("add-i"), sym("add-i12")]))
        ? (al_equal(xavI1(ins), r) && (al_equal(xavI2(ins), 29n) || al_equal(xavI2(ins), r)))
        : null
    );
  })())) {
    return xavA64CspAddrChainP(v, al_wrap((j + 1n)), ri, r);
  } else {
    return null;
  }
}

/**
 * All per-entry site rules for the plan `ents` of the `bl` at `k` (`nn` the counted slot count): the save area matches
 * the class and no saved register is overwritten before its reload.
 */
// local
/** @param {readonly unknown[]} v @param {readonly unknown[]} sp @param {bigint} k @param {readonly unknown[]} ents @param {bigint} nn @returns {(string | null)} */
function xavA64CspSiteEntsErr(v, sp, k, ents, nn) {
  if ((ents === null)) {
    return null;
  } else {
    const e = head(ents);
    const off = nth(2n, e);
    const valP = al_equal(nth(1n, e), "val");
    const s = xavA64CspRunStart(v, al_wrap((k - 1n)));
    const ri = xavA64CspSaveReload(v, sp, k, s, [nth(0n, e), off]);
    const areaOk = (
      al_truthy(valP)
        ? xavA64CspInFpP(off, nn)
        : al_bool((al_wrap((off + 8n)) <= al_wrap((-8n * al_wrap((nn + 1n))))))
    );
    const re = (
      (al_truthy(areaOk) && (ri >= 0n))
        ? xavA64CspReloadErr(v, al_wrap((k + 1n)), ri, nth(0n, e))
        : null
    );
    if ((!al_truthy(areaOk))) {
      return ("plan entry " + al_str(e) + " save slot does not match its class");
    } else if ((ri < 0n)) {
      return ("plan entry " + al_str(e) + " is not saved and reloaded around its call");
    } else if ((!(re === null))) {
      return re;
    } else {
      return xavA64CspSiteEntsErr(v, sp, k, tail(ents), nn);
    }
  }
}

/** Normalized `(rg class off)` of a parsed plan entry, or nil when its register name is invalid. */
// local
/** @param {readonly unknown[]} e @returns {unknown} */
function xavA64CspNormEnt(e) {
  const rg = xavA64CspReg(nth(0n, e));
  if ((rg === null)) {
    return null;
  } else {
    return [rg, xavA64CspAtom(nth(1n, e)), nth(2n, e)];
  }
}

/** Map `idx -> normalized plan` of the claimed sites, or a diagnostic (duplicate index, bad register name). */
// local
/** @param {unknown} sites @param {ReadonlyMap<unknown, unknown>} m @returns {unknown} */
function xavA64CspSitesMap(sites, m) {
  if ((sites === null)) {
    return m;
  } else {
    const s = head(sites);
    const pl = xavListFold(
      ((acc, e) => {
        if ((stringp(acc) || (xavA64CspNormEnt(e) === null))) {
          return "bad";
        } else {
          return cons(xavA64CspNormEnt(e), acc);
        }
      }),
      null,
      tail(nth(2n, s))
    );
    if (m.has(nth(1n, s))) {
      return ("duplicate site record at " + al_str(nth(1n, s)));
    } else if (stringp(pl)) {
      return ("site " + al_str(nth(1n, s)) + " names an invalid plan register");
    } else {
      return xavA64CspSitesMap(tail(sites), mapPut(m, nth(1n, s), ((pl === null) ? sym("empty") : pl)));
    }
  }
}

/**
 * True for a call origin whose cold path may carry a cold-safepoint save plan: an allocation slow path `(rt alloc)` or
 * an unbound origin (a hot backend call such as a write-barrier `rt_rem_slot` keeps its spilled values in GC slots,
 * which are roots, and needs no scrub).
 */
// local
/** @param {unknown} o @returns {boolean} */
function xavA64CspColdCapableP(o) {
  const h = xavA64CspHead(o);
  return (
    al_equal(h, "none") ||
    (al_equal(h, "rt") && (pairp(tail(o)) && al_equal(xavA64CspAtom(nth(1n, o)), "alloc")))
  );
}

// local
/** @param {readonly unknown[]} v @param {readonly unknown[]} sp @param {bigint} i @param {bigint} n @param {bigint} nn @param {ReadonlyMap<unknown, unknown>} sm @param {bigint} k @param {ReadonlyMap<unknown, unknown>} cm @param {ReadonlyMap<unknown, unknown>} skip @returns {(string | null)} */
function xavA64CspSitesLoop(v, sp, i, n, nn, sm, k, cm, skip) {
  if ((i >= n)) {
    if ((k === al_len(sm))) {
      return null;
    } else {
      return "site record names an instruction that is no bl";
    }
  } else if (((!(al_eq(head(al_at(v, i)), sym("bl")))) || (skip.has(i) && (!sm.has(i))))) {
    return xavA64CspSitesLoop(v, sp, al_wrap((i + 1n)), n, nn, sm, k, cm, skip);
  } else {
    const rr = xavA64CspRecognize(v, sp, i, nn);
    const rec = head(rr);
    const cl0 = al_map_get_or(sm, i, null);
    const cl = (al_eq(cl0, sym("empty")) ? null : cl0);
    if ((pairp(tail(rr)) &&
      (nth(2n, al_map_get_or(cm, i, [i, [sym("none")], 1n])) === 1n) &&
      ((!(cl0 === null)) ||
        al_truthy(xavA64CspColdCapableP(nth(1n, al_map_get_or(cm, i, [i, [sym("none")], 1n]))))))) {
      return ("@" + al_str(i) + ": GC slot saved and reloaded around the call without a nil scrub: " + al_str(tail(rr)));
    } else if (((rec === null) && (cl0 === null))) {
      return xavA64CspSitesLoop(v, sp, al_wrap((i + 1n)), n, nn, sm, k, cm, skip);
    } else if ((cl0 === null)) {
      return ("@" + al_str(i) + ": bl saves and reloads caller-saved registers but has no site record");
    } else if ((tail(xavA64CspOrigin(v, i, n)) === 0n)) {
      return ("@" + al_str(i) + ": site record on a noreturn trap call");
    } else if ((!(al_truthy(xavA64CspSetEqP(cl, rec))))) {
      return ("@" + al_str(i) + ": site plan " + al_str(cl) + " differs from the machine saves and reloads " + al_str(rec));
    } else {
      const ee = xavA64CspSiteEntsErr(v, sp, i, cl, nn);
      if (stringp(ee)) {
        return ("@" + al_str(i) + ": " + ee);
      } else {
        return xavA64CspSitesLoop(v, sp, al_wrap((i + 1n)), n, nn, sm, al_wrap((k + 1n)), cm, skip);
      }
    }
  }
}

/**
 * Set of the call indices whose record is an `(air ...)` origin of an AIR call that is no eligible cold safepoint: an
 * ordinary call, whose frame stores and loads around it are spills, not a save plan.
 */
// local
/** @param {readonly unknown[]} prep @param {ReadonlyMap<unknown, unknown>} cm @returns {ReadonlyMap<unknown, unknown>} */
function xavA64CspOrdinary(prep, af, cm) {
  if ((!vecp(af))) {
    return new Map();
  } else {
    return al_map_fold(((m, j, r) => {
      const o = nth(1n, r);
      if ((al_equal(xavA64CspHead(o), "air") &&
        (xavListLen(o) === 4n) &&
        al_truthy(fixnump(nth(1n, o))) &&
        al_truthy(fixnump(nth(2n, o))) &&
        (!(al_truthy(xavA64CspEligibleP(prep, af, nth(1n, o), nth(2n, o))))))) {
        return mapPut(m, j, true);
      } else {
        return m;
      }
    }), new Map(), cm);
  }
}

/**
 * A-CSP-1 eligibility in both directions: a site record on an AIR call is on the main-path call of an eligible one (a
 * backend call of an AIR instruction's lowering, such as an `(rt alloc)` slow path, keeps its machine-checked save
 * plan), and every eligible AIR call's machine call has a site record.
 */
// local
/** @param {readonly unknown[]} prep @param {readonly unknown[]} af @param {ReadonlyMap<unknown, unknown>} cm @param {ReadonlyMap<unknown, unknown>} sm @param {ReadonlyMap<unknown, unknown>} bound @param {readonly unknown[]} ov @returns {(string | null)} */
function xavA64CspEligErr(prep, af, cm, sm, bound, ov) {
  return al_or(
    al_map_fold(((acc, j, pl) => {
      if ((!(acc === null))) {
        return acc;
      } else {
        const rec = al_map_get_or(cm, j, null);
        const o = (pairp(rec) ? nth(1n, rec) : null);
        const ow = ((j < al_len(ov)) ? al_at(ov, j) : null);
        if ((al_equal(xavA64CspHead(o), "air") &&
          al_equal(xavA64CspPath(nth(3n, o)), "main") &&
          al_truthy(xavA64CspEligibleP(prep, af, nth(1n, o), nth(2n, o))))) {
          return null;
        } else if (al_equal(xavA64CspHead(o), "air")) {
          return ("@" + al_str(j) + ": site record on a call that is no eligible cold safepoint");
        } else if ((vecp(ow) || al_eq(ow, sym("any")))) {
          return null;
        } else {
          return ("@" + al_str(j) + ": site record on a call outside every AIR instruction");
        }
      }
    }), null, sm),
    () => al_map_fold(((acc, key, cs) => {
      if ((!(acc === null))) {
        return acc;
      } else {
        const bid = al_wrap(((key >> 16n) - 1n));
        const idx = al_wrap(((key & 65535n) - 1n));
        const m = xavA64CspAlistV("main", cs);
        if ((pairp(m) && al_truthy(xavA64CspEligibleP(prep, af, bid, idx)) && (!sm.has(head(m))))) {
          return ("@" + al_str(head(m)) + ": eligible cold safepoint call (" + al_str(bid) + " " + al_str(idx) + ") has no site record");
        } else {
          return null;
        }
      }
    }), null, bound)
  );
}

/** Map `value name -> (bid idx pos)` of every instruction destination of `af`. */
// local
/** @param {readonly unknown[]} af @returns {ReadonlyMap<unknown, unknown>} */
function xavA64CspDefSites(af) {
  return xavListFold(
    ((m, b) => {
      return head(xavListFold(
        ((acc, pi) => {
          return cons(
            head(xavListFold(
              ((a, d) => {
                return cons(mapPut(head(a), head(d), [al_at(b, 0n), tail(acc), tail(a)]), al_wrap((tail(a) + 1n)));
              }),
              cons(head(acc), 0n),
              nth(0n, pi)
            )),
            al_wrap((tail(acc) + 1n))
          );
        }),
        cons(m, 0n),
        al_at(b, 3n)
      ));
    }),
    new Map(),
    al_at(af, 1n)
  );
}

/**
 * Diagnostic for one def anchor `(path j res)` of value `nm` at `(bid idx pos)` with location `loc`, or nil: the
 * anchor lies in the instruction's range for its path, carries the value's result position, and writes the location
 * in a role of the op: an AIR call's result is written by its bound machine call (`x0`, `d0` for an `f64` / `f32`),
 * any other result by an instruction writing the register (a backend runtime call of the op's lowering: its `x0`),
 * never by the machine call of another AIR call.
 */
// local
/** @param {readonly unknown[]} af @param {readonly unknown[]} v @param {readonly unknown[]} ov @param {ReadonlyMap<unknown, unknown>} bound @param {readonly unknown[]} sp @param {string} nm @param {readonly unknown[]} ds @param {readonly unknown[]} a @param {string} loc @param {ReadonlyMap<unknown, unknown>} hm @param {ReadonlyMap<unknown, unknown>} cm @returns {(string | null)} */
function xavA64CspAnchorErr(af, v, ov, bound, sp, nm, ds, a, loc, hm, cm) {
  if (al_truthy(xavA64CspDupAnchorP(a))) {
    return xavA64CspDupAnchorErr(af, v, ov, nm, ds, a);
  } else {
    return xavA64CspMainAnchorErr(af, v, ov, bound, sp, nm, ds, a, loc, hm, cm);
  }
}

/**
 * Diagnostic for a duplicate-range anchor `(dup J POS LOC)` of value `nm` at `(bid idx pos)`, or nil: index J lies in
 * a duplicate range of the value's AIR instruction, which is no call or identity copy, result position 0, and writes
 * register LOC.
 */
// local
/** @param {readonly unknown[]} af @param {readonly unknown[]} v @param {readonly unknown[]} ov @param {string} nm @param {readonly unknown[]} ds @param {readonly unknown[]} a @returns {(string | null)} */
function xavA64CspDupAnchorErr(af, v, ov, nm, ds, a) {
  const j = nth(1n, a);
  const ow = (((j >= 0n) && (j < al_len(v))) ? al_at(ov, j) : null);
  const pi = xavA64CspAirIns(af, nth(0n, ds), nth(1n, ds));
  const slot = xavA64CspLocSlot(nth(3n, a));
  if ((!(vecp(ow) &&
    al_equal(al_at(ow, 2n), "dup") &&
    (al_at(ow, 0n) === nth(0n, ds)) &&
    (al_at(ow, 1n) === nth(1n, ds))))) {
    return ("duplicate def anchor of " + nm + " lies outside the duplicates of its AIR instruction");
  } else if (((pi === null) ||
    al_truthy(xavA64CspCallOpP(nth(1n, pi))) ||
    al_truthy(xavA64CspCopyOpP(nth(1n, pi))) ||
    (!(nth(2n, a) === 0n)) ||
    (!(nth(2n, ds) === 0n)))) {
    return ("duplicate def anchor of " + nm + " on no computed result");
  } else if ((slot < 0n)) {
    return ("def location " + nth(3n, a) + " of " + nm + " is no register");
  } else if (al_truthy((
    (slot < 32n)
      ? al_bool(((xavA64GprWriteMask(al_at(v, j)) & xavBit(slot)) === 0n))
      : al_bool(((xavA64FpDestMask(al_at(v, j)) & xavBit(al_wrap((slot - 32n)))) === 0n))
  ))) {
    return ("duplicate def anchor of " + nm + " does not write " + nth(3n, a));
  } else {
    return null;
  }
}

/** xav-a64-csp-anchor-err of a main, fast, slow or cold path anchor. */
// local
/** @param {readonly unknown[]} af @param {readonly unknown[]} v @param {readonly unknown[]} ov @param {ReadonlyMap<unknown, unknown>} bound @param {readonly unknown[]} sp @param {string} nm @param {readonly unknown[]} ds @param {readonly unknown[]} a @param {string} loc @param {ReadonlyMap<unknown, unknown>} hm @param {ReadonlyMap<unknown, unknown>} cm @returns {(string | null)} */
function xavA64CspMainAnchorErr(af, v, ov, bound, sp, nm, ds, a, loc, hm, cm) {
  const path = xavA64CspPath(nth(0n, a));
  const j = nth(1n, a);
  const pi = xavA64CspAirIns(af, nth(0n, ds), nth(1n, ds));
  const op = nth(1n, pi);
  const slot = xavA64CspLocSlot(loc);
  const ow = (((j >= 0n) && (j < al_len(v))) ? al_at(ov, j) : null);
  const ins = (vecp(ow) ? al_at(v, j) : null);
  const fpP = member(al_map_get_or(al_at(af, 3n), nm, "val"), ["f64", "f32"]);
  if (al_truthy(xavStrStartsWithP(loc, "="))) {
    return xavA64CspAliasErr(af, v, hm, nm, ds, a, al_sub(loc, 1n, al_len(loc)));
  } else if ((!(vecp(ow) &&
    (al_at(ow, 0n) === nth(0n, ds)) &&
    al_equal(al_at(ow, 2n), path) &&
    ((al_at(ow, 1n) === nth(1n, ds)) ||
      al_truthy(xavA64CspFusedIntoP(hm, v, nth(0n, ds), nth(1n, ds), al_at(ow, 1n))))))) {
    return ("def anchor of " + nm + " lies outside the " + path + " range of its AIR instruction");
  } else if ((!(nth(2n, a) === nth(2n, ds)))) {
    return ("def anchor of " + nm + " names result position " + al_str(nth(2n, a)));
  } else if ((slot < 0n)) {
    return ("def location " + loc + " of " + nm + " is no register");
  } else if ((al_truthy(xavA64CspCallOpP(op)) && (nth(2n, ds) === 0n))) {
    if ((al_equal(xavA64CspAlistV(path, al_map_get_or(bound, xavA64CspPk(nth(0n, ds), nth(1n, ds)), null)), cons(j, path)) &&
      al_equal(loc, (al_truthy(fpP) ? "d0" : "x0")))) {
      return null;
    } else {
      return ("def of call result " + nm + " is not its machine call writing " + (al_truthy(fpP) ? "d0" : "x0"));
    }
  } else if ((al_truthy(xavA64CspCallOpP(op)) &&
    al_equal(xavA64CspAlistV(path, al_map_get_or(bound, xavA64CspPk(nth(0n, ds), nth(1n, ds)), null)), cons(j, path)))) {
    if (al_equal(loc, xavA64CspAbiRes(nth(0n, pi), nth(2n, ds), 0n, 0n, 0n))) {
      return null;
    } else {
      return ("def of call result " + nm + " at its call is not its ABI result register");
    }
  } else if ((al_truthy(member(head(ins), [sym("bl"), sym("blr")])) &&
    al_equal(xavA64CspHead(nth(1n, al_map_get_or(cm, j, [j, [sym("air")], 0n]))), "air"))) {
    return ("def of " + nm + " is bound to the call of another AIR instruction");
  } else if ((al_truthy(member(head(ins), [sym("bl"), sym("blr")])) && (!(al_equal(loc, "x0"))))) {
    return ("def of " + nm + " at a backend call is not its result x0");
  } else if (al_truthy((
    (slot < 32n)
      ? al_bool(((xavA64GprWriteMask(ins) & xavBit(slot)) === 0n))
      : al_bool(((xavA64FpDestMask(ins) & xavBit(al_wrap((slot - 32n)))) === 0n))
  ))) {
    return ("def anchor of " + nm + " does not write " + loc);
  } else {
    return null;
  }
}

/**
 * ABI register of result `pos` of the destinations `ds` (`(name . type)`) of a multi-result call: `x<g>` / `d<f>` with
 * `g` / `f` the GPR and FP results before it (from position `i`), "" past the eighth of its class.
 */
// local
/** @param {readonly unknown[]} ds @param {bigint} pos @param {bigint} i @param {bigint} g @param {bigint} f @returns {string} */
function xavA64CspAbiRes(ds, pos, i, g, f) {
  const fpP = (pairp(ds) ? member(tail(head(ds)), ["f64", "f32"]) : null);
  if ((ds === null)) {
    return "";
  } else if ((i === pos)) {
    if (((al_truthy(fpP) ? f : g) >= 8n)) {
      return "";
    } else if (al_truthy(fpP)) {
      return ("d" + al_str(f));
    } else {
      return ("x" + al_str(g));
    }
  } else {
    return xavA64CspAbiRes(tail(ds), pos, al_wrap((i + 1n)), (al_truthy(fpP) ? g : al_wrap((g + 1n))), (al_truthy(fpP) ? al_wrap((f + 1n)) : f));
  }
}

/**
 * True for the one-operand AIR-L identity ops (same-width bit reinterpretations, moves and refinements), whose result
 * holds its operand's bits (a load is no identity: it reads memory at its operand).
 */
// local
/** @param {string} op @returns {boolean} */
function xavA64CspCopyOpP(op) {
  return member(op, ["l.val.bits", "l.bits.val", "l.bitcast", "l.mov", "h.refine", "l.ptr.val", "l.val.ptr"]);
}

/**
 * True when no instruction of v[s, e) writes a register other than the scratch `x16` / `x17` (stores and compares
 * only: RA glue of a copy).
 */
// local
/** @param {readonly unknown[]} v @param {bigint} s @param {bigint} e @returns {boolean} */
function xavA64CspNoRegWriteP(v, s, e) {
  if ((s >= e)) {
    return true;
  } else if (al_equal(al_at(v, s), [sym("mov-rr"), 29n, 31n])) {
    return xavA64CspNoRegWriteP(v, al_wrap((s + 1n)), e);
  } else if ((!((xavA64GprWriteMask(al_at(v, s)) & al_wrap((al_wrap((2147483647n - 65536n)) - 131072n))) === 0n))) {
    return null;
  } else if ((!(xavA64FpDestMask(al_at(v, s)) === 0n))) {
    return null;
  } else {
    return xavA64CspNoRegWriteP(v, al_wrap((s + 1n)), e);
  }
}

/**
 * Diagnostic for a copy binding `(main -1 0)` / `=SRC` of value `nm` at `(bid idx pos)`, or nil: an identity AIR
 * instruction (xav-a64-csp-copy-op-p, or `l.fix.word` of a tag-0 word) whose range writes no register and whose only
 * operand is `src` (the result shares its operand's token).
 */
// local
/** @param {readonly unknown[]} af @param {readonly unknown[]} v @param {ReadonlyMap<unknown, unknown>} hm @param {string} nm @param {readonly unknown[]} ds @param {readonly unknown[]} a @param {string} src @returns {(string | null)} */
function xavA64CspAliasErr(af, v, hm, nm, ds, a, src) {
  const pi = xavA64CspAirIns(af, nth(0n, ds), nth(1n, ds));
  const h = al_map_get_or(hm, xavA64CspPk(nth(0n, ds), nth(1n, ds)), null);
  const op = nth(1n, pi);
  if (((nth(1n, a) === -1n) &&
    (nth(2n, a) === 0n) &&
    pairp(h) &&
    al_truthy(xavA64CspNoRegWriteP(v, nth(0n, h), nth(1n, h))) &&
    al_equal(xavA64CspUses(pi, null), [src]) &&
    (al_truthy(xavA64CspCopyOpP(op)) ||
      (al_equal(op, "l.fix.word") && al_truthy(xavAirClausesHasAttrP(nth(3n, pi), "tag0")))))) {
    return null;
  } else {
    return ("copy binding of " + nm + " to " + src + " is no codeless identity instruction");
  }
}

/**
 * True when AIR instruction `(bid, idx)` has a hot range of no code (empty, or its block's label only) and `i2` is the
 * nearest instruction of its block with code after it or before it (the neighbour its lowering was merged into).
 */
// local
/** @param {ReadonlyMap<unknown, unknown>} hm @param {readonly unknown[]} v @param {bigint} bid @param {bigint} idx @param {bigint} i2 @returns {boolean} */
function xavA64CspFusedIntoP(hm, v, bid, idx, i2) {
  const h = al_map_get_or(hm, xavA64CspPk(bid, idx), null);
  return (
    pairp(h)
      ? (
        al_truthy(xavA64CspNocodeP(v, nth(0n, h), nth(1n, h)))
          ? al_or(
            ((i2 > idx) ? xavA64CspNocodeBetweenP(hm, v, bid, al_wrap((idx + 1n)), i2) : null),
            () => ((i2 < idx) ? xavA64CspNocodeBetweenP(hm, v, bid, al_wrap((i2 + 1n)), idx) : null)
          )
          : null
      )
      : null
  );
}

/** True when v[s, e) holds no instruction but labels. */
// local
/** @param {readonly unknown[]} v @param {bigint} s @param {bigint} e @returns {boolean} */
function xavA64CspNocodeP(v, s, e) {
  if ((s >= e)) {
    return true;
  } else if ((!(al_eq(head(al_at(v, s)), sym("lbl"))))) {
    return null;
  } else {
    return xavA64CspNocodeP(v, al_wrap((s + 1n)), e);
  }
}

/** True when the hot ranges of instructions [i, k) of block `bid` hold no code (xav-a64-csp-nocode-p). */
// local
/** @param {ReadonlyMap<unknown, unknown>} hm @param {readonly unknown[]} v @param {bigint} bid @param {bigint} i @param {bigint} k @returns {boolean} */
function xavA64CspNocodeBetweenP(hm, v, bid, i, k) {
  if ((i >= k)) {
    return true;
  } else if (al_truthy((() => {
    const h = al_map_get_or(hm, xavA64CspPk(bid, i), null);
    return (pairp(h) && al_bool((!(al_truthy(xavA64CspNocodeP(v, nth(0n, h), nth(1n, h)))))));
  })())) {
    return null;
  } else {
    return xavA64CspNocodeBetweenP(hm, v, bid, al_wrap((i + 1n)), k);
  }
}

/** True when the hot ranges of instructions [i, k) of block `bid` are all empty. */
// local
/** @param {ReadonlyMap<unknown, unknown>} hm @param {bigint} bid @param {bigint} i @param {bigint} k @returns {boolean} */
function xavA64CspEmptyBetweenP(hm, bid, i, k) {
  if ((i >= k)) {
    return true;
  } else if (al_truthy((() => {
    const h = al_map_get_or(hm, xavA64CspPk(bid, i), null);
    return (pairp(h) && al_bool((nth(0n, h) < nth(1n, h))));
  })())) {
    return null;
  } else {
    return xavA64CspEmptyBetweenP(hm, bid, al_wrap((i + 1n)), k);
  }
}

/**
 * A-CSP-0 def check: `(values err defmap aliases)` with `defmap` mapping each anchor index to its `(name . slot)` writes
 * (and -2 to the parameter register map of xav-a64-csp-param-locs); every record names an AIR value once, every anchor
 * checks (xav-a64-csp-anchor-err) and no two values share an anchor.
 */
// local
/** @param {readonly unknown[]} af @param {readonly unknown[]} v @param {readonly unknown[]} ov @param {ReadonlyMap<unknown, unknown>} bound @param {readonly unknown[]} sp @param {readonly unknown[]} ds0 @param {ReadonlyMap<unknown, unknown>} hm @param {ReadonlyMap<unknown, unknown>} cm @returns {[(string | null), ReadonlyMap<unknown, unknown>, ReadonlyMap<unknown, unknown>]} */
function xavA64CspDefsCheck(af, v, ov, bound, sp, ds0, hm, cm) {
  const dsites = xavA64CspDefSites(af);
  const prmP = ((d) => {
    return al_equal(nth(1n, d), [[sym("main"), -2n, 0n]]);
  });
  const ds = xavListFold(
    ((a, d) => {
      if (al_truthy(prmP(d))) {
        return a;
      } else {
        return append(a, [d]);
      }
    }),
    null,
    ds0
  );
  const pl = xavA64CspParamLocs(af, xavListFold(
    ((a, d) => {
      if (al_truthy(prmP(d))) {
        return cons(d, a);
      } else {
        return a;
      }
    }),
    null,
    ds0
  ));
  const r = (stringp(pl) ? [pl, new Map()] : xavA64CspDefsFold(af, v, ov, bound, sp, ds, dsites, hm, cm));
  return [nth(0n, r), (stringp(pl) ? nth(1n, r) : mapPut(nth(1n, r), -2n, pl)), xavListFold(
    ((m, d) => {
      if (al_truthy(xavStrStartsWithP(nth(2n, d), "="))) {
        return mapPut(m, nth(0n, d), al_sub((nth(2n, d)), 1n, al_len(nth(2n, d))));
      } else {
        return m;
      }
    }),
    new Map(),
    ds
  )];
}

/**
 * Map `parameter -> register slot` of the block-parameter records `ps` (`(NAME ((main -2 0)) LOC)`: the register a block
 * parameter takes at its block's entry), or a diagnostic (no block parameter of `af`, a duplicate, no register).
 */
// local
/** @param {readonly unknown[]} af @param {readonly unknown[]} ps @returns {unknown} */
function xavA64CspParamLocs(af, ps) {
  const all = xavListFold(
    ((m, b) => {
      return xavListFold(
        ((m2, p) => {
          return mapPut(m2, head(p), true);
        }),
        m,
        al_at(b, 2n)
      );
    }),
    new Map(),
    al_at(af, 1n)
  );
  return xavListFold(
    ((acc, d) => {
      if (stringp(acc)) {
        return acc;
      } else if ((!(all.has(nth(0n, d))))) {
        return ("parameter record names no block parameter: " + nth(0n, d));
      } else if (acc.has(nth(0n, d))) {
        return ("duplicate parameter record of " + nth(0n, d));
      } else if ((xavA64CspParamLocSlot(nth(2n, d)) === -1n)) {
        return ("parameter location " + nth(2n, d) + " of " + nth(0n, d) + " is no register");
      } else {
        return mapPut(acc, nth(0n, d), xavA64CspParamLocSlot(nth(2n, d)));
      }
    }),
    new Map(),
    ps
  );
}

/** Fold of xav-a64-csp-defs-check over the def records `ds`: `(err defmap seen)`. */
// local
/** @param {readonly unknown[]} af @param {readonly unknown[]} v @param {readonly unknown[]} ov @param {ReadonlyMap<unknown, unknown>} bound @param {readonly unknown[]} sp @param {readonly unknown[]} ds @param {ReadonlyMap<unknown, unknown>} dsites @param {ReadonlyMap<unknown, unknown>} hm @param {ReadonlyMap<unknown, unknown>} cm @returns {readonly unknown[]} */
function xavA64CspDefsFold(af, v, ov, bound, sp, ds, dsites, hm, cm) {
  return xavListFold(
    ((acc, d) => {
      const err = nth(0n, acc);
      const dm = nth(1n, acc);
      const seen = nth(2n, acc);
      if ((!(err === null))) {
        return acc;
      } else if (seen.has(nth(0n, d))) {
        return [("duplicate def record of " + nth(0n, d)), dm, seen];
      } else if ((!(dsites.has(nth(0n, d))))) {
        return [("def record names no AIR-L value: " + nth(0n, d)), dm, seen];
      } else {
        const ae = xavListFold(
          ((e, a) => {
            if ((e === null)) {
              return xavA64CspAnchorErr(af, v, ov, bound, sp, nth(0n, d), (dsites.get(nth(0n, d)) ?? null), a, nth(2n, d), hm, cm);
            } else {
              return e;
            }
          }),
          null,
          nth(1n, d)
        );
        if ((!(ae === null))) {
          return [ae, dm, seen];
        } else if (((!(al_truthy(xavStrStartsWithP(nth(2n, d), "=")))) &&
          al_truthy(xavListFold(
            ((acc2, a) => {
              return (
                al_truthy(acc2)
                  ? acc2
                  : xavListFold(
                    ((x, w) => {
                      return (al_truthy(x) ? x : al_equal(nth(1n, w), xavA64CspLocSlot(xavA64CspAnchorLoc(a, nth(2n, d)))));
                    }),
                    null,
                    al_map_get_or(dm, nth(1n, a), null)
                  )
              );
            }),
            null,
            nth(1n, d)
          )))) {
          return [("two values share the def anchor of " + nth(0n, d)), dm, seen];
        } else {
          return [
            null,
            (
              al_truthy(xavStrStartsWithP(nth(2n, d), "="))
                ? dm
                : xavListFold(
                  ((m, a) => {
                    return mapPut(m, nth(1n, a), cons(
                      [
                        nth(0n, d),
                        xavA64CspLocSlot(xavA64CspAnchorLoc(a, nth(2n, d))),
                        al_or(
                          xavA64CspDupAnchorP(a),
                          () => xavA64CspInOwnP(hm, (dsites.get(nth(0n, d)) ?? null), nth(1n, a))
                        )
                      ],
                      al_map_get_or(m, nth(1n, a), null)
                    ));
                  }),
                  dm,
                  nth(1n, d)
                )
            ),
            mapPut(seen, nth(0n, d), true)
          ];
        }
      }
    }),
    [null, new Map(), new Map()],
    ds
  );
}

/**
 * Watch map `j -> ((r1 . names) | (avail . names) ...)` of the site calls `sites` (`(j bid idx held)`, `held` the names
 * some register or frame word holds just before the call): no `ptr` or vector live across the call and every `val` of
 * `L(c)` rooted (xav-a64-csp-r1-err), and every value of `L(c)` held before the call and every result of the call still
 * available after the call, at every later instruction of the call's block that reads it and,
 * when it is live out, where the call's straight-line run ends or at the block's terminator, or after the block's last
 * instruction when the terminator has no code of its own (key `-2 - j`, checked once instruction `j` ran) (A-CSP-5: a
 * missing or wrong reload, or a reload overwriting a result before its capture, loses a token).
 */
// local
/** @param {readonly unknown[]} af @param {readonly unknown[]} li @param {ReadonlyMap<unknown, unknown>} hm @param {ReadonlyMap<unknown, unknown>} cmCold @param {readonly unknown[]} sites @param {ReadonlyMap<unknown, unknown>} w @param {ReadonlyMap<unknown, unknown>} al @param {readonly unknown[]} v @param {ReadonlyMap<unknown, unknown>} cs @param {ReadonlyMap<unknown, unknown>} gcs @returns {ReadonlyMap<unknown, unknown>} */
function xavA64CspWatches(af, li, hm, cmCold, sites, w, al, v, cs, gcs) {
  if ((sites === null)) {
    return w;
  } else {
    const s = head(sites);
    const j = nth(0n, s);
    const bid = nth(1n, s);
    const idx = nth(2n, s);
    const la = xavA64CspLiveAcross(af, li, bid, idx);
    const lc0 = xavListFold(
      ((a, nm) => {
        if (cs.has(nm)) {
          return a;
        } else {
          return cons(xavA64CspRoot(al, nm, 16n), a);
        }
      }),
      null,
      la
    );
    const lty = xavListFold(
      ((m, nm) => {
        if (cs.has(nm)) {
          return m;
        } else {
          const r = xavA64CspRoot(al, nm, 16n);
          const ty = (
            al_truthy(member(al_map_get_or(gcs, r, null), [sym("b1"), sym("tag0")]))
              ? "i64"
              : al_map_get_or(al_at(af, 3n), nm, "val")
          );
          if (al_equal(al_map_get_or(m, r, ""), "val")) {
            return m;
          } else {
            return mapPut(m, r, ty);
          }
        }
      }),
      new Map(),
      la
    );
    const lc = xavListFold(
      ((a, nm) => {
        if ((nth(3n, s)).has(nm)) {
          return cons(nm, a);
        } else {
          return a;
        }
      }),
      null,
      lc0
    );
    const pi = xavA64CspAirIns(af, bid, idx);
    const res = (
      al_truthy(xavA64CspCallOpP(nth(1n, pi)))
        ? xavListFold(
          ((a, d) => {
            return cons(xavA64CspRoot(al, head(d), 16n), a);
          }),
          null,
          nth(0n, pi)
        )
        : null
    );
    const ni = al_len(al_at(al_at(al_at(af, 10n), bid), 6n));
    const w1 = mapPut(w, j, cons(
      cons(
        sym("r1"),
        al_map_fold(((a, nm, ty) => {
          return cons(cons(nm, ty), a);
        }), null, lty)
      ),
      al_map_get_or(w, j, null)
    ));
    const tr = al_map_get_or(hm, xavA64CspPk(bid, ni), null);
    const lt = xavA64CspLiveBefore(af, li, bid, al_wrap((ni - 1n)));
    const lco = xavListFold(
      ((a, nm) => {
        if (al_truthy(xavA64CspLiveRootP(lt, al, nm))) {
          return cons(nm, a);
        } else {
          return a;
        }
      }),
      null,
      append(res, lc)
    );
    const tj0 = ((!pairp(tr)) ? -1n : ((nth(0n, tr) < nth(1n, tr)) ? nth(0n, tr) : al_wrap((xavA64CspBlkLastEnd(hm, bid, ni, -1n) - 1n))));
    const cut = xavA64CspFirstCut(v, al_wrap((j + 1n)), tj0);
    const lblCutP = (
      (al_bool((cut >= 0n)) && al_eq(head(al_at(v, cut)), sym("lbl"))) ||
      (al_bool((cut < 0n)) && (al_bool((tj0 > j)) && al_eq(head(al_at(v, tj0)), sym("lbl"))))
    );
    const tj = (((cut >= 0n) && al_eq(head(al_at(v, cut)), sym("lbl"))) ? al_wrap((cut - 1n)) : ((cut >= 0n) ? cut : (al_truthy(lblCutP) ? al_wrap((tj0 - 1n)) : tj0)));
    const postP = (
      al_truthy(lblCutP)
        ? lblCutP
        : (al_bool((cut < 0n)) && (pairp(tr) && al_bool((nth(0n, tr) >= nth(1n, tr)))))
    );
    const wk = (al_truthy(postP) ? al_wrap((-2n - tj)) : tj);
    const w2 = (
      ((tj > j) || (al_truthy(postP) && (tj === j)))
        ? mapPut(w1, wk, cons(cons(sym("avail"), lco), al_map_get_or(w1, wk, null)))
        : w1
    );
    const iv = al_at(al_at(al_at(af, 10n), bid), 6n);
    const w3 = xavA64CspColdWatch(v, cmCold, bid, idx, j, lc, res, lco, iv, ni, al, w2);
    return xavA64CspWatches(af, li, hm, cmCold, tail(sites), xavA64CspBlkWatches(
      iv,
      al_wrap((idx + 1n)),
      ni,
      hm,
      bid,
      idx,
      j,
      tj,
      al,
      xavA64CspSetOf(append(res, lc)),
      w3
    ), al, v, cs, gcs);
  }
}

/**
 * Watch point of a use at position `u` of block `bid` (hot range start `s0`) after the call at `j` (position `idx`):
 * `s0` when the use's range has code, else the start of the nearest earlier position's non-empty range after `j` (its
 * lowering merged into that code, which may read the value first), else `s0`.
 */
// local
/** @param {ReadonlyMap<unknown, unknown>} hm @param {bigint} bid @param {bigint} u @param {bigint} idx @param {bigint} j @param {bigint} s0 @returns {bigint} */
function xavA64CspUsePoint(hm, bid, u, idx, j, s0) {
  const h = al_map_get_or(hm, xavA64CspPk(bid, u), null);
  if ((pairp(h) && (nth(0n, h) < nth(1n, h)))) {
    if ((nth(0n, h) > j)) {
      return nth(0n, h);
    } else {
      return s0;
    }
  } else if ((u <= al_wrap((idx + 1n)))) {
    return s0;
  } else {
    const p = xavA64CspUsePoint(hm, bid, al_wrap((u - 1n)), idx, j, s0);
    if ((p > j)) {
      return p;
    } else {
      return s0;
    }
  }
}

/**
 * Set of the constant values of `af`: `h.const` results and the one-operand identities of no variable (a constant `f64`
 * bit pattern), whose words the collector never moves, so they need no root and the register allocator rebuilds them at
 * their uses.
 */
// local
/** @param {readonly unknown[]} af @returns {ReadonlyMap<unknown, unknown>} */
function xavA64CspConsts(af) {
  return xavListFold(
    ((m, b) => {
      return xavListFold(
        ((m2, pi) => {
          const ds = nth(0n, pi);
          if ((pairp(ds) &&
            (tail(ds) === null) &&
            pairp(head(ds)) &&
            (xavA64CspUses(pi, null) === null) &&
            (al_equal(nth(1n, pi), "h.const") || al_truthy(xavA64CspCopyOpP(nth(1n, pi)))))) {
            return mapPut(m2, head(head(ds)), xavA64CspConstWord(pi));
          } else {
            return m2;
          }
        }),
        m,
        al_at(b, 3n)
      );
    }),
    new Map(),
    al_at(af, 1n)
  );
}

/** Set of the value names state `st` holds (a register or frame word with its strong or weak token), nil: none. */
// local
/** @returns {ReadonlyMap<unknown, unknown>} */
function xavA64CspHeldNames(st) {
  if ((!vecp(st))) {
    return new Map();
  } else {
    const add = ((m, x) => {
      return xavListFold(
        ((m2, nm) => {
          return mapPut(m2, nm, true);
        }),
        m,
        xavA64CspTnames(x)
      );
    });
    return al_map_fold(((m, k, x) => {
      return add(m, x);
    }), xavListFold(
      ((m, r) => {
        return add(m, al_at(st, r));
      }),
      new Map(),
      xavA64CspAllSlots(63n, null)
    ), al_at(st, 64n));
  }
}

/**
 * Index of the first instruction of v[i, e) that ends a site scan (xav-a64-csp-site-cut-p), or -1: where the straight
 * line after a site call leaves it (code a pass duplicated after the call stays inside its owner's range).
 */
// local
/** @param {readonly unknown[]} v @param {bigint} i @param {bigint} e @returns {bigint} */
function xavA64CspFirstCut(v, i, e) {
  if ((i >= e)) {
    return -1n;
  } else if (al_truthy(xavA64CspSiteCutP(al_at(v, i)))) {
    return i;
  } else {
    return xavA64CspFirstCut(v, al_wrap((i + 1n)), e);
  }
}

/** End of the last non-empty hot range of block `bid` among its positions [0, i] (`best`: the largest so far), or -1. */
// local
/** @param {ReadonlyMap<unknown, unknown>} hm @param {bigint} bid @param {bigint} i @param {bigint} best @returns {bigint} */
function xavA64CspBlkLastEnd(hm, bid, i, best) {
  if ((i < 0n)) {
    return best;
  } else {
    const h = al_map_get_or(hm, xavA64CspPk(bid, i), null);
    return xavA64CspBlkLastEnd(hm, bid, al_wrap((i - 1n)), ((pairp(h) && (nth(0n, h) < nth(1n, h)) && (nth(1n, h) > best)) ? nth(1n, h) : best));
  }
}

/**
 * `(vec af ranges)` of the imap section `im` under prepared module `prep`: the bound AIR function (nil for an AIR-free
 * dump or an `a64-aead-hw` leaf) and the range entries, or a diagnostic string.
 */
// local
/** @param {readonly unknown[]} prep @param {unknown} im @param {unknown} ds @returns {unknown} */
function xavA64CspBindFn(prep, im, ds) {
  const fnf = (pairp(tail(im)) ? nth(1n, im) : null);
  const named = (pairp(fnf) && (al_equal(xavA64CspHead(fnf), "fn") && al_bool((xavListLen(fnf) === 2n))));
  const nm = (al_truthy(named) ? xavA64CspAtom(nth(1n, fnf)) : "");
  const af = (al_truthy(named) ? al_map_get_or(al_at(prep, 2n), nm, null) : null);
  if ((al_at(prep, 1n) === null)) {
    if (((tail(im) === null) && (ds === null))) {
      return [null, null];
    } else {
      return "imap/def bindings in a dump without AIR-L";
    }
  } else if ((!al_truthy(named))) {
    return "csp-v1 imap does not name its AIR-L function";
  } else if ((af === null)) {
    return ("csp-v1 imap names no AIR-L function of the dump: " + nm);
  } else if (al_truthy(xavAirListHasIdP(al_at(af, 5n), "a64-aead-hw"))) {
    if (((tail(tail(im)) === null) && (ds === null))) {
      return [null, null];
    } else {
      return "an a64-aead-hw leaf carries no AIR binding";
    }
  } else {
    return [af, tail(tail(im))];
  }
}

/**
 * Diagnostic for the `(ev 1 ...)` element `ev` of entry `fent` over machine vector `v` (prepared module `prep`), or nil
 * when every csp-v1 record checks.
 */
/** @param {readonly unknown[]} prep @param {readonly unknown[]} fent @param {unknown} ev @param {readonly unknown[]} v @returns {(string | null)} */
function xavA64CspCheckEv(prep, fent, ev, v) {
  const sec = (
    (pairp(ev) && (xavListLen(ev) >= 3n))
      ? xavA64CspFindSec(tail(tail(ev)), null)
      : "malformed evidence"
  );
  const okShape = (
    pairp(sec)
      ? (
        (xavListLen(sec) >= 7n)
          ? (
            al_truthy(fixnump(nth(1n, sec)))
              ? (
                al_truthy(fixnump(nth(2n, sec)))
                  ? (
                    al_bool((nth(1n, sec) >= 0n)) &&
                    (
                      al_bool((nth(2n, sec) >= -1n)) &&
                      (
                        al_equal(xavA64CspHead(nth(3n, sec)), "imap") &&
                        (
                          al_equal(xavA64CspHead(nth(4n, sec)), "def") &&
                          (al_equal(nth(5n, sec), [sym("use")]) && al_equal(xavA64CspHead(nth(6n, sec)), "calls"))
                        )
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
  if (stringp(sec)) {
    return sec;
  } else if ((!al_truthy(okShape))) {
    return "malformed (csp-v1 N PEND (imap ...) (def ...) (use) (calls ...) site ...) section";
  } else if ((!(xavA64CspCallsShapeErr(tail(nth(6n, sec))) === null))) {
    return xavA64CspCallsShapeErr(tail(nth(6n, sec)));
  } else if ((!(xavA64CspSitesShapeErr(xavA64CspDrop(sec, 7n)) === null))) {
    return xavA64CspSitesShapeErr(xavA64CspDrop(sec, 7n));
  } else if ((!(xavA64CspDefShapeErr(tail(nth(4n, sec))) === null))) {
    return xavA64CspDefShapeErr(tail(nth(4n, sec)));
  } else {
    const bf = xavA64CspBindFn(prep, nth(3n, sec), tail(nth(4n, sec)));
    if (stringp(bf)) {
      return bf;
    } else if ((!(xavA64CspImapShapeErr(al_at(bf, 1n)) === null))) {
      return xavA64CspImapShapeErr(al_at(bf, 1n));
    } else {
      return xavA64CspCheckBody(prep, fent, sec, al_at(bf, 0n), al_at(bf, 1n), v);
    }
  }
}

/** Frame, binding and call checks of a well-formed csp-v1 section `sec` bound to `af` (nil: AIR-free). */
// local
/** @param {readonly unknown[]} prep @param {readonly unknown[]} fent @param {readonly unknown[]} sec @param {readonly unknown[]} es @param {readonly unknown[]} v @returns {(string | null)} */
function xavA64CspCheckBody(prep, fent, sec, af, es, v) {
  const n = al_len(v);
  const nn = nth(1n, sec);
  const fr = xavA64CspFrame(v);
  const cm = xavA64CspCallsMap(tail(nth(6n, sec)), new Map());
  const sm = xavA64CspSitesMap(xavA64CspDrop(sec, 7n), new Map());
  if ((!((head(fr) === nn) && (tail(fr) === nth(2n, sec))))) {
    return ("csp-v1 frame (N " + al_str(nn) + ", PEND " + al_str(nth(2n, sec)) + ") differs from the prologue (N " + al_str(head(fr)) + ", PEND " + al_str(tail(fr)) + ")");
  } else if (((nn > 0n) && (!(al_equal(nth(1n, fent), nn))))) {
    return ("csp-v1 N " + al_str(nn) + " differs from the entry's counted slots " + al_str(nth(1n, fent)));
  } else if (stringp(cm)) {
    return cm;
  } else if (stringp(sm)) {
    return sm;
  } else if ((af === null)) {
    return xavA64CspCheckFull(prep, null, v, cm, sm, null, tail(nth(4n, sec)), nn, fent);
  } else {
    const [e1, b] = xavA64CspImapCheck(es, af, v);
    if ((!(e1 === null))) {
      return e1;
    } else {
      return xavA64CspCheckFull(prep, af, v, cm, sm, b, tail(nth(4n, sec)), nn, fent);
    }
  }
}

/**
 * Call inventory, eligibility, def anchors and the site and token checks of an entry (`af` nil: AIR-free). Every
 * AIR-bearing function takes the full binding (no binding-free fallback): an imap, call or def record the machine code
 * does not match is a rejection.
 */
// local
/** @param {readonly unknown[]} prep @param {readonly unknown[]} v @param {ReadonlyMap<unknown, unknown>} cm @param {ReadonlyMap<unknown, unknown>} sm @param {readonly unknown[]} ds @param {bigint} nn @param {readonly unknown[]} fent @returns {(string | null)} */
function xavA64CspCheckFull(prep, af, v, cm, sm, b, ds, nn, fent) {
  const n = al_len(v);
  const ov = (vecp(b) ? al_at(b, 0n) : vec(...(xavA64CspNils(n, null))));
  const [e2, bound] = xavA64CspCallsLoop(prep, af, v, 0n, n, cm, ov, 0n, new Map());
  const sp = xavA64CspSpans(v, 0n, n, null, null, null, null);
  const e2m = (
    ((e2 === null) && vecp(af))
      ? xavA64CspMissingCalls(prep, af, v, al_at(b, 1n), al_at(b, 2n), bound, 0n)
      : null
  );
  if ((!(e2 === null))) {
    return e2;
  } else if ((!(e2m === null))) {
    return e2m;
  } else if ((vecp(af) && al_truthy(xavA64CspEligErr(prep, af, cm, sm, bound, ov)))) {
    return xavA64CspEligErr(prep, af, cm, sm, bound, ov);
  } else if (al_truthy(xavA64CspSitesLoop(v, sp, 0n, n, nn, sm, 0n, cm, xavA64CspOrdinary(prep, af, cm)))) {
    return xavA64CspSitesLoop(v, sp, 0n, n, nn, sm, 0n, cm, xavA64CspOrdinary(prep, af, cm));
  } else if ((af === null)) {
    return xavA64CspTokens(prep, null, v, cm, sm, null, new Map(), new Map(), nn, fent, sp, new Map());
  } else {
    const [e3, dm, al] = xavA64CspDefsCheck(af, v, ov, bound, sp, ds, al_at(b, 1n), cm);
    if ((!(e3 === null))) {
      return e3;
    } else {
      return xavA64CspTokens(prep, af, v, cm, sm, b, bound, dm, nn, fent, sp, al);
    }
  }
}

/**
 * Map `j -> raw roots` over the safepoint calls of `cm` with an AIR owner in `ov`: the identity-class roots (`eqv`)
 * whose members live across the owner's instruction are all raw (an `l.val.bits` copy of a `val`, no `val` member) or
 * whose class is pointer-free anywhere (a `b1` or a fixnum, mapped to `b1` in the GC names `gcs`): the call leaves
 * their words alone (xav-a64-csp-stale).
 */
// local
/** @param {readonly unknown[]} af @param {ReadonlyMap<unknown, unknown>} cm @param {readonly unknown[]} ov @param {ReadonlyMap<unknown, unknown>} eqv @param {ReadonlyMap<unknown, unknown>} gcs @returns {ReadonlyMap<unknown, unknown>} */
function xavA64CspRawRoots(af, cm, ov, eqv, gcs) {
  const li = xavA64CspLiveIn(af);
  const pf = al_map_fold(((a, nm, ty) => {
    if (al_truthy(member(al_map_get_or(gcs, xavA64CspRoot(eqv, nm, 16n), null), [sym("b1"), sym("tag0")]))) {
      return mapPut(a, nm, true);
    } else {
      return a;
    }
  }), new Map(), al_at(af, 3n));
  return al_map_fold(((m, j, r) => {
    const ow = (((j >= 0n) && (j < al_len(ov))) ? al_at(ov, j) : null);
    if ((vecp(ow) && (nth(2n, r) === 1n))) {
      const ty = xavListFold(
        ((t1, nm) => {
          const rt = xavA64CspRoot(eqv, nm, 16n);
          if (al_equal(al_map_get_or(t1, rt, ""), "val")) {
            return t1;
          } else {
            return mapPut(t1, rt, al_map_get_or(al_at(af, 3n), nm, "val"));
          }
        }),
        new Map(),
        xavA64CspLiveAcross(af, li, al_at(ow, 0n), al_at(ow, 1n))
      );
      return mapPut(m, j, al_map_fold(((a, rt, t2) => {
        if ((al_equal(t2, "val") &&
          (!(al_truthy(member(al_map_get_or(gcs, rt, null), [sym("b1"), sym("tag0")])))))) {
          return a;
        } else {
          return mapPut(a, rt, true);
        }
      }), pf, ty));
    } else {
      return m;
    }
  }), new Map(), cm);
}

/** Spec list `((v . root) ...)` / `((k . word) ...)` for one `l.select` arm `arg`, or `'skip` for non-scalar constants. */
// local
/** @param {ReadonlyMap<unknown, unknown>} eqv @param {ReadonlyMap<unknown, unknown>} consts @returns {unknown} */
function xavA64CspLselArmSpecs(arg, eqv, consts) {
  if ((arg === null)) {
    return [cons(sym("k"), 7n)];
  } else if (al_eq(arg, true)) {
    return [cons(sym("k"), 15n)];
  } else if (symbolp(arg)) {
    const v = xavA64CspAtom(arg);
    const r = xavA64CspRoot(eqv, v, 16n);
    if (consts.has(v)) {
      const cw = (consts.get(v) ?? null);
      if (al_truthy(fixnump(cw))) {
        return [cons(sym("v"), r), cons(sym("k"), cw)];
      } else {
        return sym("skip");
      }
    } else {
      return [cons(sym("v"), r)];
    }
  } else if ((pairp(arg) && al_equal(xavA64CspHead(arg), "i") && al_truthy(fixnump(nth(1n, arg))))) {
    return [cons(sym("k"), al_wrap((nth(1n, arg) << 3n)))];
  } else {
    return sym("skip");
  }
}

/** Map `root -> arm-specs` for heap-pointer `val`-typed `l.select` instructions in `af` with trackable arm operands. */
// local
/** @param {readonly unknown[]} af @param {ReadonlyMap<unknown, unknown>} eqv @param {ReadonlyMap<unknown, unknown>} gcs @param {ReadonlyMap<unknown, unknown>} consts @returns {ReadonlyMap<unknown, unknown>} */
function xavA64CspLselMap(af, eqv, gcs, consts) {
  return xavListFold(
    ((m, b) => {
      return xavListFold(
        ((m2, pi) => {
          const ds = nth(0n, pi);
          const args = nth(2n, pi);
          if ((al_equal(nth(1n, pi), "l.select") &&
            pairp(ds) &&
            (tail(ds) === null) &&
            (xavListLen(args) === 3n))) {
            const rt = xavA64CspRoot(eqv, head(head(ds)), 16n);
            if ((!(al_truthy(member(al_map_get_or(gcs, rt, null), [true, sym("tag0")]))))) {
              return m2;
            } else {
              const s1 = xavA64CspLselArmSpecs(nth(1n, args), eqv, consts);
              const s2 = xavA64CspLselArmSpecs(nth(2n, args), eqv, consts);
              if ((al_eq(s1, sym("skip")) || al_eq(s2, sym("skip")))) {
                return m2;
              } else {
                return mapPut(m2, rt, append(s1, s2));
              }
            }
          } else {
            return m2;
          }
        }),
        m,
        al_at(b, 3n)
      );
    }),
    new Map(),
    al_at(af, 1n)
  );
}

/** Refine `r` (and unmodified inputs of a preceding `orr-r`, skipping pure stores) to tag0, honoring GPR write mask `wr`. */
// local
/** @param {readonly unknown[]} st @param {readonly unknown[]} v @param {bigint} ps @param {bigint} idx @param {bigint} r @param {bigint} wr @param {ReadonlyMap<unknown, unknown>} gcs @returns {readonly unknown[]} */
function xavA64CspRefineTag0PairWr(st, v, ps, idx, r, wr, gcs) {
  const s1 = xavA64CspRefineTag0(st, r, gcs);
  const j0 = (
    ((idx > al_wrap((ps + 1n))) &&
      al_truthy(member(head(al_at(v, al_wrap((idx - 1n)))), [sym("stur-x"), sym("str-x"), sym("stp-off")])))
      ? al_wrap((idx - 2n))
      : al_wrap((idx - 1n))
  );
  if ((j0 >= ps)) {
    const p2 = al_at(v, j0);
    if ((al_eq(head(p2), sym("orr-r")) &&
      al_equal(xavI1(p2), r) &&
      al_truthy(fixnump(xavI2(p2))) &&
      al_truthy(fixnump(xavI3(p2))))) {
      const a = xavI2(p2);
      const b = xavI3(p2);
      const s2 = (((a >= 0n) && (a < 31n) && ((wr & xavBit(a)) === 0n)) ? xavA64CspRefineTag0(s1, a, gcs) : s1);
      if (((b >= 0n) && (b < 31n) && ((wr & xavBit(b)) === 0n))) {
        return xavA64CspRefineTag0(s2, b, gcs);
      } else {
        return s2;
      }
    } else {
      return s1;
    }
  } else {
    return s1;
  }
}

/**
 * Scan backward in basic block `v[ps, idx]` for `(and-bm r src 0 2)` defining `r` before a zero-branch on `r`,
 * tracking GPRs written after the candidate in `wr` (stopping on calls or any other write to `r`); if found and
 * `src` was not overwritten in `(idx, branch)`, refine `src` (and unmodified `orr-r` inputs) to `tag0`.
 */
// local
/** @param {readonly unknown[]} st @param {readonly unknown[]} v @param {bigint} ps @param {bigint} idx @param {bigint} r @param {bigint} wr @param {ReadonlyMap<unknown, unknown>} gcs @returns {readonly unknown[]} */
function xavA64CspRefineAndBmZero(st, v, ps, idx, r, wr, gcs) {
  if (((idx < ps) || (r < 0n) || (r >= 31n))) {
    return st;
  } else {
    const ins = al_at(v, idx);
    const op = head(ins);
    if (al_truthy(member(op, [sym("bl"), sym("blr"), sym("hvc"), sym("smc"), sym("svc")]))) {
      return st;
    } else if ((al_eq(op, sym("and-bm")) &&
      al_equal(xavI1(ins), r) &&
      al_truthy(fixnump(xavI2(ins))) &&
      al_equal(xavI3(ins), 0n) &&
      al_equal(xavI4(ins), 2n))) {
      const src = xavI2(ins);
      if (((src >= 0n) && (src < 31n) && ((wr & xavBit(src)) === 0n))) {
        return xavA64CspRefineTag0PairWr(st, v, ps, idx, src, wr, gcs);
      } else {
        return st;
      }
    } else {
      const wm = xavA64GprWriteMask(ins);
      if ((!((wm & xavBit(r)) === 0n))) {
        return st;
      } else {
        return xavA64CspRefineAndBmZero(st, v, ps, al_wrap((idx - 1n)), r, (wr | wm), gcs);
      }
    }
  }
}

/** Token abstract interpretation entry point (A-CSP-2..6) for one entry. */
// local
/** @param {readonly unknown[]} prep @param {readonly unknown[]} v @param {ReadonlyMap<unknown, unknown>} cm @param {ReadonlyMap<unknown, unknown>} sm @param {ReadonlyMap<unknown, unknown>} bound @param {ReadonlyMap<unknown, unknown>} dm @param {bigint} nn @param {readonly unknown[]} fent @param {readonly unknown[]} sp @param {ReadonlyMap<unknown, unknown>} al @returns {(string | null)} */
function xavA64CspTokens(prep, af, v, cm, sm, b, bound, dm, nn, fent, sp, al) {
  const n = al_len(v);
  const ov = (vecp(b) ? al_at(b, 0n) : vec(...(xavA64CspNils(n, null))));
  const cfg = xavA64CspCfg(v, ((xavListLen(fent) >= 6n) ? nth(5n, fent) : null));
  const nb = al_len(al_at(cfg, 0n));
  const facts = al_map_fold(((m, j, r) => {
    return mapPut(m, j, xavA64CspCallFact(af, r));
  }), new Map(), cm);
  const eqv = xavA64CspEqv(af, al);
  const gcs = xavA64CspGcNames(eqv, af, al_at(prep, 7n));
  const consts = (vecp(af) ? xavA64CspConsts(af) : new Map());
  const cdm0 = xavA64CspCanonDefs((dm.has(-2n) ? mapDel(dm, -2n) : dm), eqv);
  const cdm = (vecp(af) ? xavA64CspDupValDefs(af, v, ov, eqv, cdm0, 0n, n) : cdm0);
  const smap = (vecp(af) ? xavA64CspLselMap(af, eqv, gcs, consts) : new Map());
  const cx0 = [
    cdm,
    facts,
    (vecp(af) ? al_at(af, 3n) : null),
    nn,
    new Map(),
    (vecp(af) ? xavA64CspRawRoots(af, cm, ov, eqv, gcs) : new Map()),
    gcs,
    smap
  ];
  const li = (vecp(af) ? xavA64CspLiveIn(af) : null);
  const ax = [
    af,
    (vecp(af) ? xavA64CspParamRen(al_at(af, 4n), 0n, 0n, null, eqv) : null),
    ov,
    eqv,
    (vecp(b) ? al_at(b, 1n) : new Map()),
    v,
    al_map_get_or(dm, -2n, new Map()),
    (vecp(af) ? xavA64CspParamTc(al_at(af, 4n), 0n, 0n, 0n, null, eqv) : null),
    gcs,
    consts,
    li
  ];
  const bstart = (vecp(b) ? xavA64CspDupStarts(ov, 1n, n, xavA64CspBstarts(af, al_at(b, 1n))) : new Map());
  const fx0 = xavA64CspFix(v, cfg, cx0, ax, bstart, [0n], new Map(), new Map(), xavA64CspFixSweeps());
  const sg = (vecp(fx0) ? xavA64CspMoveNames(v, cfg, al_at(fx0, 0n), cx0, ax, bstart) : new Map());
  const cx = ((al_len(sg) === 0n) ? cx0 : mapPut(cx0, 4n, sg));
  const fx_2 = (
    (al_len(sg) === 0n)
      ? fx0
      : xavA64CspFix(v, cfg, cx, ax, bstart, [0n], new Map(), new Map(), xavA64CspFixSweeps())
  );
  const sites = (
    vecp(fx_2)
      ? al_map_fold(((acc, j, r) => {
        const ow = al_at(ov, j);
        if ((vecp(ow) && (nth(2n, r) === 1n))) {
          return cons(
            [
              j,
              al_at(ow, 0n),
              al_at(ow, 1n),
              xavA64CspHeldNames(xavA64CspStateAt(v, cfg, al_at(fx_2, 0n), cx, ax, bstart, j))
            ],
            acc
          );
        } else {
          return acc;
        }
      }), null, cm)
      : null
  );
  const watch = (
    vecp(af)
      ? xavA64CspWatches(af, li, al_at(b, 1n), al_at(b, 2n), sites, new Map(), eqv, v, al_at(ax, 9n), gcs)
      : new Map()
  );
  const k = [nn, xavA64CspProMap(v, 0n, n, null, -1n, -1n), v, cx, watch];
  if ((!vecp(fx_2))) {
    return "the token fixpoint does not converge";
  } else {
    return xavA64CspCheckBlks(v, cfg, al_at(fx_2, 0n), cx, ax, bstart, [
      nn,
      al_at(k, 1n),
      v,
      al_at(cx, 2n),
      watch,
      (vecp(af) ? al_at(ax, 8n) : new Map()),
      al_at(ax, 6n),
      (
        vecp(af)
          ? xavListFold(
            ((m, p) => {
              return mapPut(m, xavA64CspRoot(eqv, head(p), 16n), true);
            }),
            new Map(),
            al_at(af, 4n)
          )
          : new Map()
      )
    ], 0n, nb);
  }
}

/**
 * Fresh-word names `J -> ((fresh . token) ...)` from the def anchors on register moves and frame reloads (first
 * fixpoint `ins`): the fresh word `(i . n)` an anchored copy copies is the anchored value's word wherever it flows (its instruction `J = n / 64`
 * computes it), so the second fixpoint names it where `J` writes it (xav-a64-csp-step).
 */
// local
/** @param {readonly unknown[]} v @param {readonly unknown[]} cfg @param {readonly unknown[]} ins @param {readonly unknown[]} cx @param {readonly unknown[]} ax @param {ReadonlyMap<unknown, unknown>} bstart @returns {ReadonlyMap<unknown, unknown>} */
function xavA64CspMoveNames(v, cfg, ins, cx, ax, bstart) {
  return al_map_fold(((m, j, ws) => {
    const op = head(al_at(v, j));
    const st = (
      al_truthy(member(
        op,
        [
          sym("mov-rr"),
          sym("fmov-dd"),
          sym("v-mov"),
          sym("fmov-xd"),
          sym("fmov-dx"),
          sym("ldur-x"),
          sym("ldr-x"),
          sym("ldur-d"),
          sym("ldr-d")
        ]
      ))
        ? xavA64CspStateAt(v, cfg, ins, cx, ax, bstart, j)
        : null
    );
    const t0 = (
      (st === null)
        ? null
        : xavA64CspCopySrc(st, al_at(v, j), (pairp(ws) ? head(tail(head(ws))) : -1n))
    );
    if ((pairp(t0) && al_eq(head(t0), sym("i")) && pairp(ws))) {
      const jj = (tail(t0) >> 6n);
      return mapPut(m, jj, cons(cons(t0, head(head(ws))), al_map_get_or(m, jj, null)));
    } else {
      return m;
    }
  }), new Map(), al_at(cx, 0n));
}

/** The state just before instruction `j` (its block's fixpoint in-state run up to `j`), or nil when unreached. */
// local
/** @param {readonly unknown[]} v @param {readonly unknown[]} cfg @param {readonly unknown[]} ins @param {readonly unknown[]} cx @param {readonly unknown[]} ax @param {ReadonlyMap<unknown, unknown>} bstart @param {bigint} j @returns {unknown} */
function xavA64CspStateAt(v, cfg, ins, cx, ax, bstart, j) {
  const b = al_at(al_at(cfg, 2n), j);
  const s0 = ((b === null) ? null : al_at(ins, b));
  if ((s0 === null)) {
    return null;
  } else {
    return xavA64CspRunBlk(v, al_at(al_at(cfg, 0n), b), j, s0, cx, ax, bstart, al_at(al_at(cfg, 0n), b));
  }
}

/** Mark `call`/`call.u`/`call.rt` destination lanes `dsts[i]` whose lane `i < 8` is proven fixnum in `air-fix` / `rt-fix` as `tag0`. */
// local
/** @param {ReadonlyMap<unknown, unknown>} eqv @param {readonly unknown[]} dsts @param {bigint} i @param {bigint} cm @param {ReadonlyMap<unknown, unknown>} m @returns {ReadonlyMap<unknown, unknown>} */
function xavA64CspCallTag0(eqv, dsts, i, cm, m) {
  if (((!pairp(dsts)) || (i >= 8n) || (cm === 0n))) {
    return m;
  } else {
    const d = head(dsts);
    const hit = (
      pairp(d) &&
      (stringp(head(d)) && (al_equal(tail(d), "val") && al_bool((!((cm & xavBit(i)) === 0n)))))
    );
    return xavA64CspCallTag0(eqv, tail(dsts), al_wrap((i + 1n)), cm, (al_truthy(hit) ? mapPut(m, xavA64CspRoot(eqv, head(d), 16n), sym("tag0")) : m));
  }
}

/**
 * GC-safe value names of xav-a64-csp-gc-safe-p: the `val` identity-class roots (xav-a64-csp-val-roots), every `b1`
 * value (0, or 1: a tag-1 word into page 0, outside every heap; mapped to `b1`) and the root of every class holding an
 * `l.fix.word` of a tag-0 word, a verified-GFP fixnum call result (`air-fix`), or a declared fixnum (xav-a64-csp-fix-names).
 */
// local
/** @param {ReadonlyMap<unknown, unknown>} eqv @param {ReadonlyMap<unknown, unknown>} airFix @returns {ReadonlyMap<unknown, unknown>} */
function xavA64CspGcNames(eqv, af, airFix) {
  if (vecp(af)) {
    return xavA64CspTag0Prop(
      af,
      eqv,
      xavA64CspEntryFixNames(
        af,
        eqv,
        0n,
        16n,
        xavListFold(
          ((m, b) => {
            return xavListFold(
              ((m2, pi) => {
                const op = nth(1n, pi);
                const dsts = nth(0n, pi);
                if ((pairp(dsts) &&
                  pairp(head(dsts)) &&
                  ((al_equal(op, "l.fix.word") && al_truthy(xavAirClausesHasAttrP(nth(3n, pi), "tag0"))) ||
                    al_truthy(xavA64CspAirTag0P(pi))))) {
                  return mapPut(m2, xavA64CspRoot(eqv, head(head(dsts)), 16n), sym("tag0"));
                } else if ((pairp(dsts) && al_truthy(member(op, ["call", "call.u"])))) {
                  const cm = al_map_get_or(airFix, xavA64CspCallee(nth(2n, pi)), 0n);
                  if ((cm > 0n)) {
                    return xavA64CspCallTag0(eqv, dsts, 0n, cm, m2);
                  } else {
                    return m2;
                  }
                } else if ((pairp(dsts) &&
                  al_equal(op, "call.rt") &&
                  al_truthy(xavA64GcRtFixRetP(xavA64CspCallee(nth(2n, pi)))))) {
                  return xavA64CspCallTag0(eqv, dsts, 0n, 1n, m2);
                } else {
                  return m2;
                }
              }),
              m,
              al_at(b, 3n)
            );
          }),
          al_map_fold(((m, nm, x) => {
            return mapPut(m, xavA64CspRoot(eqv, nm, 16n), sym("tag0"));
          }), al_map_fold(((m, nm, ty) => {
            if (al_equal(ty, "b1")) {
              return mapPut(m, nm, sym("b1"));
            } else {
              return m;
            }
          }), xavA64CspValRoots(eqv, al_at(af, 3n)), al_at(af, 3n)), al_at(af, 11n)),
          al_at(af, 1n)
        )
      ),
      3n
    );
  } else {
    return new Map();
  }
}

/**
 * Token names a GC slot may hold: the identity-class root (xav-a64-csp-eqv) of every `val`-typed value (an
 * `l.fix.word` of a tag-0 word or a re-typing copy reuses its operand's bits).
 */
// local
/** @param {ReadonlyMap<unknown, unknown>} eqv @returns {ReadonlyMap<unknown, unknown>} */
function xavA64CspValRoots(eqv, vt) {
  if (mapp(vt)) {
    return al_map_fold(((m, nm, ty) => {
      if (al_equal(ty, "val")) {
        return mapPut(m, xavA64CspRoot(eqv, nm, 16n), true);
      } else {
        return m;
      }
    }), new Map(), vt);
  } else {
    return new Map();
  }
}

/**
 * Identity classes of `af`: every destination of a one-operand identity instruction (xav-a64-csp-copy-op-p, or
 * `l.fix.word` of a tag-0 word) maps to its operand, extended with the producer's copy bindings `al`; a value's
 * class root (xav-a64-csp-root) names its token.
 */
// local
/** @param {ReadonlyMap<unknown, unknown>} al @returns {ReadonlyMap<unknown, unknown>} */
function xavA64CspEqv(af, al) {
  if ((!vecp(af))) {
    return al;
  } else {
    return xavListFold(
      ((m, b) => {
        return xavListFold(
          ((m2, pi) => {
            const vs = xavA64CspUses(pi, null);
            if ((pairp(nth(0n, pi)) &&
              (tail(nth(0n, pi)) === null) &&
              (xavListLen(vs) === 1n) &&
              (al_truthy(xavA64CspCopyOpP(nth(1n, pi))) ||
                (al_equal(nth(1n, pi), "l.fix.word") && al_truthy(xavAirClausesHasAttrP(nth(3n, pi), "tag0")))))) {
              return mapPut(m2, head(head(nth(0n, pi))), head(vs));
            } else {
              return m2;
            }
          }),
          m,
          al_at(b, 3n)
        );
      }),
      al,
      al_at(af, 1n)
    );
  }
}

/**
 * Def map `dm` (`j -> ((name slot strong-p) ...)`) as the token writes `j -> ((token slot . root-p) ...)`: `(v . ROOT)` for an
 * anchor inside its instruction's own range, the weak `(w . ROOT)` for one in a neighbour its lowering merged into (a
 * weak token proves availability but carries no type), ROOT the name's identity-class root.
 */
// local
/** @param {ReadonlyMap<unknown, unknown>} dm @param {ReadonlyMap<unknown, unknown>} eqv @returns {ReadonlyMap<unknown, unknown>} */
function xavA64CspCanonDefs(dm, eqv) {
  return al_map_fold(((m, j, ws) => {
    return mapPut(m, j, xavListFold(
      ((a, w) => {
        return cons(
          cons(
            cons((al_truthy(nth(2n, w)) ? sym("v") : sym("w")), xavA64CspRoot(eqv, nth(0n, w), 16n)),
            cons(nth(1n, w), al_equal(xavA64CspRoot(eqv, nth(0n, w), 16n), nth(0n, w)))
          ),
          a
        );
      }),
      null,
      ws
    ));
  }), new Map(), dm);
}

/**
 * True when anchor index `j` lies inside the own hot range of the AIR position `ds` = `(bid idx pos)` and the next
 * position of the block has code of its own (an empty next range means a two-instruction fusion whose code, owned by
 * this position, computes the next instruction's result: the binding is then weak).
 */
// local
/** @param {ReadonlyMap<unknown, unknown>} hm @param {readonly unknown[]} ds @param {bigint} j @returns {boolean} */
function xavA64CspInOwnP(hm, ds, j) {
  const h = al_map_get_or(hm, xavA64CspPk(nth(0n, ds), nth(1n, ds)), null);
  const h2 = al_map_get_or(hm, xavA64CspPk(nth(0n, ds), al_wrap((nth(1n, ds) + 1n))), null);
  return (
    pairp(h) &&
    (
      al_bool((j >= nth(0n, h))) &&
      (al_bool((j < nth(1n, h))) && al_bool((!(pairp(h2) && (nth(0n, h2) === nth(1n, h2))))))
    )
  );
}

/** True when some value of the live set `live` has `nm` as its alias root. */
// local
/** @param {ReadonlyMap<unknown, unknown>} live @param {ReadonlyMap<unknown, unknown>} al @param {string} nm @returns {boolean} */
function xavA64CspLiveRootP(live, al, nm) {
  return al_map_fold(((acc, k, x) => {
    return (al_truthy(acc) ? acc : al_equal(xavA64CspRoot(al, k, 16n), nm));
  }), null, live);
}

/**
 * `(g f sp-p)` call fact of call record `r`: result registers kept fresh (one GPR and one FP result for a single-result
 * AIR call, all eight of each otherwise) and whether the call is a safepoint.
 */
// local
/** @param {readonly unknown[]} r @returns {readonly unknown[]} */
function xavA64CspCallFact(af, r) {
  const o = nth(1n, r);
  if ((vecp(af) && al_equal(xavA64CspHead(o), "air"))) {
    const pi = xavA64CspAirIns(af, nth(1n, o), nth(2n, o));
    if ((pairp(pi) && (xavListLen(nth(0n, pi)) <= 1n))) {
      return [1n, 1n, al_bool((nth(2n, r) === 1n))];
    } else {
      return [8n, 8n, al_bool((nth(2n, r) === 1n))];
    }
  } else {
    return [8n, 8n, al_bool((nth(2n, r) === 1n))];
  }
}

/** Root of value name `nm` through the alias map `al` (at most 16 steps). */
// local
/** @param {ReadonlyMap<unknown, unknown>} al @param {string} nm @param {bigint} k @returns {string} */
function xavA64CspRoot(al, nm, k) {
  if (((k <= 0n) || (!al.has(nm)))) {
    return nm;
  } else {
    return xavA64CspRoot(al, (al.get(nm) ?? null), al_wrap((k - 1n)));
  }
}

/**
 * `m` with the start of every duplicate run of the owners ov[j, n) (an instruction owned by a `dup` range whose
 * predecessor is no duplicate of the same block) mapped to its block: control entering the copy enters that block (its
 * edge renames apply there, a pass placed the copy after other code without a label).
 */
// local
/** @param {readonly unknown[]} ov @param {bigint} j @param {bigint} n @param {ReadonlyMap<unknown, unknown>} m @returns {ReadonlyMap<unknown, unknown>} */
function xavA64CspDupStarts(ov, j, n, m) {
  if ((j >= n)) {
    return m;
  } else {
    const o = al_at(ov, j);
    const p = al_at(ov, al_wrap((j - 1n)));
    return xavA64CspDupStarts(ov, al_wrap((j + 1n)), n, (
      (vecp(o) &&
        al_equal(al_at(o, 2n), "dup") &&
        (!(vecp(p) && al_equal(al_at(p, 2n), "dup") && (al_at(p, 0n) === al_at(o, 0n)))) &&
        (!m.has(j)))
        ? mapPut(m, j, al_at(o, 0n))
        : m
    ));
  }
}

/** Map `index -> bid` of the start of every AIR block whose hot ranges hold code (the rename points of the token pass). */
// local
/** @param {readonly unknown[]} af @param {ReadonlyMap<unknown, unknown>} hm @returns {ReadonlyMap<unknown, unknown>} */
function xavA64CspBstarts(af, hm) {
  return xavListFold(
    ((m, b) => {
      const bid = al_at(b, 0n);
      const h0 = al_map_get_or(hm, xavA64CspPk(bid, 0n), null);
      const ht = al_map_get_or(hm, xavA64CspPk(bid, al_len(al_at(b, 6n))), null);
      if ((pairp(h0) && pairp(ht) && (nth(0n, h0) < nth(1n, ht)) && (!(m.has(nth(0n, h0)))))) {
        return mapPut(m, nth(0n, h0), bid);
      } else {
        return m;
      }
    }),
    new Map(),
    al_at(af, 1n)
  );
}

/**
 * Check one verified AArch64 MIR entry `fent` (instruction vector `imap`, liveness CFG `cfg` or nil) against the cold
 * safepoint rules under the prepared dump module `lmod` (xav-a64-csp-prep): (values ok msg). A `-v2` dump rejects an
 * entry without its 7th evidence element before this shard runs, and a `-v1` dump reaches it only with `--legacy-dump`.
 */
/** @param {readonly unknown[]} fent @returns {[boolean, string]} */
function xavA64CspCheck(fent, imap, cfg, lmod) {
  if ((!(xavListLen(fent) === 7n))) {
    return [true, "OK"];
  } else {
    const prep = (
      (vecp(lmod) && (al_len(lmod) > 1n) && al_eq(al_at(lmod, 0n), sym("csp-prep")))
        ? lmod
        : xavA64CspPrep(lmod, null, null)
    );
    const ev = nth(6n, fent);
    if ((al_truthy(al_at(prep, 4n)) &&
      pairp(ev) &&
      (xavListLen(ev) >= 3n) &&
      al_equal(xavA64CspFindSec(tail(tail(ev)), null), "evidence lacks its (csp-v1 ...) section"))) {
      return [true, "OK"];
    } else {
      const err = xavA64CspCheckEv(prep, fent, ev, (vecp(imap) ? imap : vec(...(nth(4n, fent)))));
      if ((err === null)) {
        return [true, "OK"];
      } else {
        return [null, (al_str(nth(0n, fent)) + ": [A-CSP] " + err)];
      }
    }
  }
}

/** Lexicographical `<` on two strings for canonical 2-way Tier-2 phi tokens. */
// local
/** @param {string} a @param {string} b @param {bigint} i @param {bigint} na @param {bigint} nb @returns {boolean} */
function xavT2PhiLtLoop(a, b, i, na, nb) {
  if ((i >= na)) {
    return al_bool((na < nb));
  } else if ((i >= nb)) {
    return null;
  } else {
    const ca = al_at(a, i);
    const cb = al_at(b, i);
    if ((ca < cb)) {
      return true;
    } else if ((ca > cb)) {
      return null;
    } else {
      return xavT2PhiLtLoop(a, b, al_wrap((i + 1n)), na, nb);
    }
  }
}

/** True when `tok` is a non-nested Tier-2 base token (`param:*` or `call:*`) eligible for 2-way loop-phi joining. */
/** @returns {boolean} */
function xavT2PhiBaseP(tok) {
  return (
    stringp(tok)
      ? al_or(xavStrStartsWithP(tok, "param:"), () => xavStrStartsWithP(tok, "call:"))
      : null
  );
}

/** True when canonical 2-way `"(phi A B)"` token `phi` contains exact constituent `base`. */
/** @param {string} phi @param {string} base @returns {boolean} */
function xavT2PhiHasP(phi, base) {
  const pre = ("(phi " + base + " ");
  const suf = (" " + base + ")");
  return al_or(
    xavStrStartsWithP(phi, pre),
    () => (
      (al_len(phi) >= al_len(suf))
        ? stringEqAt(phi, al_wrap((al_len(phi) - al_len(suf))), suf)
        : null
    )
  );
}

/** True when `ld1` is `"(load (phi ...) OFF)"` and `ld2` is `"(load BASE OFF)"` with the same `OFF` and `BASE` in `phi`. */
// local
/** @param {string} ld1 @param {string} ld2 @returns {boolean} */
function xavT2LoadPhiSubP(ld1, ld2) {
  if ((al_truthy(xavStrStartsWithP(ld1, "(load (phi ")) &&
    al_truthy(xavStrStartsWithP(ld2, "(load ")))) {
    const p1 = stringFind(ld1, ") ", 11n);
    const p2 = stringFind(ld2, " ", 6n);
    return (
      (p1 > 11n)
        ? (
          (p2 > 6n)
            ? (
              al_equal(al_sub(ld1, al_wrap((p1 + 2n)), al_len(ld1)), al_sub(ld2, al_wrap((p2 + 1n)), al_len(ld2)))
                ? (() => {
                  const phi = al_sub(ld1, 6n, al_wrap((p1 + 1n)));
                  const base = al_sub(ld2, 6n, p2);
                  return (al_truthy(xavT2PhiBaseP(base)) ? xavT2PhiHasP(phi, base) : null);
                })()
                : null
            )
            : null
        )
        : null
    );
  } else {
    return null;
  }
}

/**
 * Finite-height (height 3) semilattice meet of two Tier-2 tokens: equal, 2-way `"(phi A B)"` of base tokens,
 * monotone `(load BASE OFF) <= (load (phi A B) OFF)` subsumption, or nil.
 */
function xavT2PhiMeet(va, vb) {
  if (((!stringp(va)) || (!stringp(vb)))) {
    return null;
  } else if (al_equal(va, vb)) {
    return va;
  } else if ((al_truthy(xavT2PhiBaseP(va)) && al_truthy(xavT2PhiBaseP(vb)))) {
    if (al_truthy(xavT2PhiLtLoop(vb, va, 0n, al_len(vb), al_len(va)))) {
      return ("(phi " + vb + " " + va + ")");
    } else {
      return ("(phi " + va + " " + vb + ")");
    }
  } else if ((al_truthy(xavStrStartsWithP(va, "(phi ")) &&
    al_truthy(xavT2PhiBaseP(vb)) &&
    al_truthy(xavT2PhiHasP(va, vb)))) {
    return va;
  } else if ((al_truthy(xavStrStartsWithP(vb, "(phi ")) &&
    al_truthy(xavT2PhiBaseP(va)) &&
    al_truthy(xavT2PhiHasP(vb, va)))) {
    return vb;
  } else if (al_truthy(xavT2LoadPhiSubP(va, vb))) {
    return va;
  } else if (al_truthy(xavT2LoadPhiSubP(vb, va))) {
    return vb;
  } else {
    return null;
  }
}

/** True when `k` is a Tier-2 register/spill value key (`g:*`, `f:*`, `m:*`, or `tc:*`). */
/** @returns {boolean} */
function xavT2ValKeyP(k) {
  return (
    stringp(k)
      ? al_or(
        xavStrStartsWithP(k, "g:"),
        () => al_or(
          xavStrStartsWithP(k, "f:"),
          () => al_or(xavStrStartsWithP(k, "m:"), () => xavStrStartsWithP(k, "tc:"))
        )
      )
      : null
  );
}

/** True when any value slot in `m` holds token `tok`. */
// local
/** @param {string} tok @returns {boolean} */
function xavT2TmapHasTokP(ks, m, tok) {
  if ((!pairp(ks))) {
    return null;
  } else if ((al_truthy(xavT2ValKeyP(head(ks))) && al_equal((m.get(head(ks)) ?? null), tok))) {
    return true;
  } else {
    return xavT2TmapHasTokP(tail(ks), m, tok);
  }
}

/** True when neither `m1` nor `m2` already carries `phi` in a heap-dirty state (without `"pc:<phi>"`). */
/** @param {string} phi @returns {boolean} */
function xavT2PhiCanMintP(m1, m2, phi) {
  const pk = ("pc:" + phi);
  return (
    al_bool((!((!m1.has(pk)) && al_truthy(xavT2TmapHasTokP(mapKeys(m1), m1, phi))))) &&
    al_bool((!((!m2.has(pk)) && al_truthy(xavT2TmapHasTokP(mapKeys(m2), m2, phi)))))
  );
}

/** Drop any value slot in `tmap` whose token contains `sub` (invalidating prior-iteration copies of a loop call result). */
/** @param {string} sub */
function xavT2DropTokSub(ks, sub, tmap) {
  if ((!pairp(ks))) {
    return tmap;
  } else {
    const k = head(ks);
    if ((al_truthy(xavT2ValKeyP(k)) &&
      stringp((tmap.get(k) ?? null)) &&
      (stringFind((tmap.get(k) ?? null), sub, 0n) >= 0n))) {
      return xavT2DropTokSub(tail(ks), sub, mapDel(tmap, k));
    } else {
      return xavT2DropTokSub(tail(ks), sub, tmap);
    }
  }
}

/** Remove `"hclean"` and all `"pc:*"` per-phi heap-clean epoch markers from `tmap` on any heap write. */
function xavT2DropHclean(tmap) {
  return xavT2DropPcLoop(mapKeys(tmap), mapDel(tmap, "hclean"));
}

/** Tail loop dropping every `"pc:*"` key from `tmap`. */
// local
function xavT2DropPcLoop(ks, tmap) {
  if ((!pairp(ks))) {
    return tmap;
  } else {
    const k = head(ks);
    return xavT2DropPcLoop(tail(ks), ((stringp(k) && al_truthy(xavStrStartsWithP(k, "pc:"))) ? mapDel(tmap, k) : tmap));
  }
}

/** Meet two per-callee single-site sets (`nil < site-id < "!"`), returning updated map `acc`. */
function xavT2UsMeet(m1, m2) {
  const s1 = al_map_fold(((acc, k, v1) => {
    if (m2.has(k)) {
      const v2 = (m2.get(k) ?? null);
      return mapPut(acc, k, ((al_equal(v1, v2) && (!(al_equal(v1, "!")))) ? v1 : "!"));
    } else {
      return mapPut(acc, k, v1);
    }
  }), new Map(), m1);
  return al_map_fold(((acc, k, v2) => {
    if (s1.has(k)) {
      return acc;
    } else {
      return mapPut(acc, k, v2);
    }
  }), s1, m2);
}

/** True when two `us` maps have identical keys and equal values. */
// local
/** @returns {boolean} */
function xavT2UsEqP(ks, m1, m2) {
  if ((!pairp(ks))) {
    return true;
  } else if ((m2.has(head(ks)) && al_equal((m1.get(head(ks)) ?? null), (m2.get(head(ks)) ?? null)))) {
    return xavT2UsEqP(tail(ks), m1, m2);
  } else {
    return null;
  }
}

/** Step single-site call map `us` across one AIR-L block body `forms` in block `bnm` from statement index `i`. */
// local
/** @param {string} bnm @param {bigint} i */
function xavT2AirUsBody(forms, bnm, i, us) {
  if ((!pairp(forms))) {
    return us;
  } else {
    const f = head(forms);
    const isEq = (pairp(f) && (al_equal(xavAirId(head(f)), "=") && al_bool((xavListLen(f) >= 3n))));
    const rhs = (al_truthy(isEq) ? nth(2n, f) : f);
    const op = (pairp(rhs) ? xavAirId(head(rhs)) : "");
    if (((al_equal(op, "call") || al_equal(op, "call.dir") || al_equal(op, "l.call.dir")) &&
      (xavListLen(rhs) >= 2n))) {
      const c0 = nth(1n, rhs);
      const cn = ((pairp(c0) && (xavListLen(c0) >= 2n) && al_equal(xavAirId(head(c0)), "sym")) ? xavAirId(nth(1n, c0)) : ((!pairp(c0)) ? xavAirId(c0) : null));
      const sid = (bnm + ":" + al_str(i));
      const us1 = (
        (stringp(cn) && (al_len(cn) > 0n))
          ? (() => {
            const pv = al_map_get_or(us, cn, null);
            return mapPut(us, cn, ((pv === null) ? sid : (al_equal(pv, sid) ? sid : "!")));
          })()
          : us
      );
      return xavT2AirUsBody(tail(forms), bnm, al_wrap((i + 1n)), us1);
    } else {
      return xavT2AirUsBody(tail(forms), bnm, al_wrap((i + 1n)), us);
    }
  }
}

/** Compute per-AIR-block entry single-site call map (`bnm -> (map cname -> site-id | "!")`) via CFG fixpoint. */
function xavT2AirUsFix(entry, bmap, succsFn) {
  if ((entry === null)) {
    return new Map();
  } else {
    return xavT2AirUsWl(bmap, mapPut(new Map(), entry, new Map()), [entry], succsFn, al_wrap((32n * al_wrap((2n + al_len(bmap))))));
  }
}

/** Worklist loop for `xav-t2-air-us-fix`. */
// local
/** @param {bigint} steps */
function xavT2AirUsWl(bmap, inM, wl, succsFn, steps) {
  if (((!pairp(wl)) || (steps <= 0n))) {
    return inM;
  } else {
    const b = head(wl);
    const body = al_map_get_or(bmap, b, null);
    if ((!pairp(body))) {
      return xavT2AirUsWl(bmap, inM, tail(wl), succsFn, al_wrap((steps - 1n)));
    } else {
      const outUs = xavT2AirUsBody(body, b, 0n, al_map_get_or(inM, b, new Map()));
      const succs = succsFn(head(reverse(body)));
      const [in1, wl1] = xavT2AirUsSuccs(succs, outUs, inM, tail(wl));
      return xavT2AirUsWl(bmap, in1, wl1, succsFn, al_wrap((steps - 1n)));
    }
  }
}

/** Propagate `out-us` into CFG successors `succs`, returning `(values in-m wl)`. */
// local
function xavT2AirUsSuccs(succs, outUs, inM, wl) {
  if ((!pairp(succs))) {
    return [inM, wl];
  } else {
    const s = head(succs);
    if ((!inM.has(s))) {
      return xavT2AirUsSuccs(tail(succs), outUs, mapPut(inM, s, outUs), cons(s, wl));
    } else {
      const old = (inM.get(s) ?? null);
      const nv = xavT2UsMeet(old, outUs);
      if ((!((al_len(nv) === al_len(old)) && al_truthy(xavT2UsEqP(mapKeys(nv), nv, old))))) {
        return xavT2AirUsSuccs(tail(succs), outUs, mapPut(inM, s, nv), cons(s, wl));
      } else {
        return xavT2AirUsSuccs(tail(succs), outUs, inM, wl);
      }
    }
  }
}

/** True when `k` is a per-callee single-site tracker key `"us:<cname>"`. */
/** @returns {boolean} */
function xavT2UsKeyP(k) {
  return (stringp(k) ? xavStrStartsWithP(k, "us:") : null);
}

/** Copy one-sided `"us:*"` keys from `m2` into `acc` during `xav-t2-tmap-meet`. */
function xavT2TmapMeetUs2(ks, m1, m2, acc) {
  if ((!pairp(ks))) {
    return acc;
  } else {
    const k = head(ks);
    return xavT2TmapMeetUs2(tail(ks), m1, m2, ((al_truthy(xavT2UsKeyP(k)) && (!m1.has(k))) ? mapPut(acc, k, (m2.get(k) ?? null)) : acc));
  }
}

/** Build per-block seed map (`bnm -> (map phi-tok -> t)`) for blocks defining `(phi ...)` block parameters. */
// local
function xavT2AirPcSeeds(bks, bparams, airToks, acc) {
  if ((!pairp(bks))) {
    return acc;
  } else {
    const b = head(bks);
    const s = xavListFold(
      ((m, pn) => {
        const tk = al_map_get_or(airToks, pn, null);
        if ((stringp(tk) && al_truthy(xavStrStartsWithP(tk, "(phi ")))) {
          return mapPut(m, tk, true);
        } else {
          return m;
        }
      }),
      new Map(),
      (bparams.get(b) ?? null)
    );
    return xavT2AirPcSeeds(tail(bks), bparams, airToks, ((al_len(s) > 0n) ? mapPut(acc, b, s) : acc));
  }
}

/** Intersect two `phi-tok -> t` sets and union with block seed `sd`. */
// local
function xavT2PcMeetSeed(m1, m2, sd) {
  const inter = al_map_fold(((acc, k, _v) => {
    if (m2.has(k)) {
      return mapPut(acc, k, true);
    } else {
      return acc;
    }
  }), new Map(), m1);
  return al_map_fold(((acc, k, _v) => {
    return mapPut(acc, k, true);
  }), inter, sd);
}

/** Compute per-AIR-block entry clean phi-token set `bnm -> (map phi-tok -> t)` via fixed-point intersection. */
function xavT2AirPcFix(entry, bmap, bparams, airToks, writesFn, succsFn) {
  const seeds = xavT2AirPcSeeds(mapKeys(bparams), bparams, airToks, new Map());
  if (((entry === null) || (al_len(seeds) === 0n))) {
    return new Map();
  } else {
    return xavT2AirPcWl(bmap, seeds, mapPut(new Map(), entry, al_map_get_or(seeds, entry, new Map())), [entry], writesFn, succsFn, al_wrap((32n * al_wrap((2n + al_len(bmap))))));
  }
}

/** Worklist loop for `xav-t2-air-pc-fix`. */
// local
/** @param {bigint} steps */
function xavT2AirPcWl(bmap, seeds, inM, wl, writesFn, succsFn, steps) {
  if (((!pairp(wl)) || (steps <= 0n))) {
    return inM;
  } else {
    const b = head(wl);
    const body = al_map_get_or(bmap, b, null);
    if ((!pairp(body))) {
      return xavT2AirPcWl(bmap, seeds, inM, tail(wl), writesFn, succsFn, al_wrap((steps - 1n)));
    } else {
      const outPc = (al_truthy(writesFn(body)) ? new Map() : al_map_get_or(inM, b, new Map()));
      const succs = succsFn(head(reverse(body)));
      const [in1, wl1] = xavT2AirPcSuccs(succs, outPc, seeds, inM, tail(wl));
      return xavT2AirPcWl(bmap, seeds, in1, wl1, writesFn, succsFn, al_wrap((steps - 1n)));
    }
  }
}

/** Propagate `out-pc` into CFG successors `succs`, returning `(values in-m wl)`. */
// local
function xavT2AirPcSuccs(succs, outPc, seeds, inM, wl) {
  if ((!pairp(succs))) {
    return [inM, wl];
  } else {
    const s = head(succs);
    const sd = al_map_get_or(seeds, s, new Map());
    if ((!inM.has(s))) {
      const nv = al_map_fold(((acc, k, _v) => {
        return mapPut(acc, k, true);
      }), outPc, sd);
      return xavT2AirPcSuccs(tail(succs), outPc, seeds, mapPut(inM, s, nv), cons(s, wl));
    } else {
      const old = (inM.get(s) ?? null);
      const nv = xavT2PcMeetSeed(old, outPc, sd);
      if ((al_len(nv) < al_len(old))) {
        return xavT2AirPcSuccs(tail(succs), outPc, seeds, mapPut(inM, s, nv), cons(s, wl));
      } else {
        return xavT2AirPcSuccs(tail(succs), outPc, seeds, inM, wl);
      }
    }
  }
}

