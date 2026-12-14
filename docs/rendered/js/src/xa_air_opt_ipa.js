// [Alien pure view (js) | 228 fns, 0 structs | 0 effectful]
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
function al_div(a, b) { // integers (BigInt): floored division (rounds toward -infinity); f64: true division; mixing is an error
  if (typeof a === "bigint" && typeof b === "bigint") {
    if (b === 0n) throw new Error("division by zero");
    const q = a / b; return (a % b !== 0n && (a < 0n) !== (b < 0n)) ? q - 1n : q;
  }
  if (typeof a === "number" && typeof b === "number") return a / b;
  throw new TypeError("Cannot mix integer and float operands");
}
function al_mod(a, b) { // integer floored modulo: result has the sign of b
  if (typeof a !== "bigint" || typeof b !== "bigint") throw new TypeError("mod expects integer operands");
  if (b === 0n) throw new Error("division by zero");
  const m = a % b;
  return (m !== 0n && (m < 0n) !== (b < 0n)) ? m + b : m;
}
const al_wrap = (x) => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** True when `fn` carries the `-O2` `loop-opt` attribute. */
function xaAirIpaLoopOptP(fn) {
  return xaAirOptLicmTagP(xaAirFnAttrs(fn), "loop-opt");
}

/** True when any block of `blocks` from `b` carries a `handler` attribute. */
/** @param {bigint} b @param {bigint} nb */
function xaAirIpaHasHandlerP(blocks, b, nb) {
  if ((b >= nb)) {
    return null;
  } else if (al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(al_vec_ref(blocks, b)), "handler"))) {
    return true;
  } else {
    return xaAirIpaHasHandlerP(blocks, al_wrap((b + 1n)), nb);
  }
}

/** True when `fn` is eligible as an IPA callee within `max-insts` total instructions. */
/** @param {bigint} maxInsts */
function xaAirIpaCalleeOkP(fn, maxInsts) {
  if (((fn === null) || al_truthy(xaAirOptHInlineFnForbiddenAttrP(fn)))) {
    return null;
  } else {
    const blks = xaAirFnBlocks(fn);
    const nb = al_len(blks);
    return (
      al_bool((nb > 0n)) &&
      (
        al_bool((xaListLen(xaAirBlkParams(al_vec_ref(blks, 0n))) === xaListLen(xaAirFnParams(fn)))) &&
        (
          al_bool((!(al_truthy(xaAirIpaHasHandlerP(blks, 0n, nb))))) &&
          al_bool((xaAirOptHInlineCountInstsBlks(blks, 0n, nb, 0n) <= maxInsts))
        )
      )
    );
  }
}

/** True when a `call` instruction has no attributes or facts blocking IPA specialization. */
function xaAirIpaCallOkP(ins, vt) {
  const attrs = xaAirInstAttrs(ins);
  const facts = xaAirInstFacts(ins);
  return (
    al_bool((!(al_truthy(xaAirVHasAttrP(attrs, "noinline"))))) &&
    (
      al_bool((!(al_truthy(xaAirVHasAttrP(attrs, "ret-guard"))))) &&
      (
        al_bool((!(al_truthy(xaAirVHasAttrP(attrs, "cap"))))) &&
        (
          al_bool((!(al_truthy(xaAirVHasAttrP(attrs, "caps"))))) &&
          (
            al_bool((!(al_truthy(xaAirVHasFactP(facts, "unique"))))) &&
            (
              al_bool((!(al_truthy(xaAirVHasFactP(facts, "consuming"))))) &&
              al_bool((!(al_truthy(xaAirOptHInlineDstsUniqueP(xaAirInstDsts(ins), vt)))))
            )
          )
        )
      )
    )
  );
}

/** Returns the originating source function name of `fn`, preserving any existing `ipa-owner` attribute. */
function xaAirIpaOriginName(fn) {
  const a = xaAirVGetAttr(xaAirFnAttrs(fn), "ipa-owner");
  if ((pairp(a) && stringp(tail(a)))) {
    return tail(a);
  } else {
    return xaAirFnName(fn);
  }
}

/**
 * Strips `entry`, `ffi-export`, `ipa-owner`, `raw-mv`, `raw-f64-v2`, `closed-world`, and `sv-nomv` attributes from `attrs`
 * for a specialized clone (IPA clones emit plain calls without `(attr abi ...)`).
 */
function xaAirIpaStripCloneAttrs(attrs, acc) {
  if ((attrs === null)) {
    return reverse(acc);
  } else if (al_truthy((() => {
    const a = head(attrs);
    return (
      al_equal(a, "entry")
        ? true
        : (
          al_equal(a, "ffi-export")
            ? true
            : (
              al_equal(a, "sv-nomv")
                ? true
                : (
                  al_equal(a, "sv-nomv-a64")
                    ? true
                    : (
                      al_equal(a, "raw-mv")
                        ? true
                        : (
                          al_equal(a, "raw-f64-v2")
                            ? true
                            : (
                              al_equal(a, "closed-world")
                                ? true
                                : al_or(
                                  (
                                    symbolp(a)
                                      ? (() => {
                                        const s = symbolToString(a);
                                        return (
                                          al_equal(s, "raw-mv") ||
                                          (
                                            al_equal(s, "raw-f64-v2") ||
                                            (al_equal(s, "closed-world") || (al_equal(s, "sv-nomv") || al_equal(s, "sv-nomv-a64")))
                                          )
                                        );
                                      })()
                                      : null
                                  ),
                                  () => (
                                    pairp(a)
                                      ? (() => {
                                        const k = al_str(head(a));
                                        return (
                                          al_equal(k, "entry") ||
                                          (
                                            al_equal(k, "ffi-export") ||
                                            (
                                              al_equal(k, "ipa-owner") ||
                                              (
                                                al_equal(k, "sv-nomv") ||
                                                (
                                                  al_equal(k, "sv-nomv-a64") ||
                                                  (al_equal(k, "raw-mv") || (al_equal(k, "raw-f64-v2") || al_equal(k, "closed-world")))
                                                )
                                              )
                                            )
                                          )
                                        );
                                      })()
                                      : null
                                  )
                                )
                            )
                        )
                    )
                )
            )
        )
    );
  })())) {
    return xaAirIpaStripCloneAttrs(tail(attrs), acc);
  } else {
    return xaAirIpaStripCloneAttrs(tail(attrs), cons(head(attrs), acc));
  }
}

/**
 * Attributes of a W13-C twin of a function with attributes `attrs`: the clone strip, but keeping the W13-B convention
 * flags (`raw-mv`, `raw-f64-v2`, `closed-world`), since a twin has the same parameters and reps and its redirected call
 * sites keep their `(attr abi ...)` clause.
 */
function xaAirIpaTwinAttrs(attrs) {
  const a0 = xaAirIpaStripCloneAttrs(attrs, null);
  const a1 = (al_truthy(xaAirVHasAttrP(attrs, "closed-world")) ? cons("closed-world", a0) : a0);
  const a2 = (al_truthy(xaAirVHasAttrP(attrs, "raw-mv")) ? cons("raw-mv", a1) : a1);
  if (al_truthy(xaAirVHasAttrP(attrs, "raw-f64-v2"))) {
    return cons("raw-f64-v2", a2);
  } else {
    return a2;
  }
}

/**
 * Builds clone function attributes from `attrs`, `caller-attrs`, and originating source name `own`:
 * strips `entry`/`ffi-export`, copies `loop-opt`/`no-loop-vec`/`acr-preempt` from `caller-attrs`, and attaches `ipa-owner`.
 */
function xaAirIpaCloneAttrs(attrs, callerAttrs, own) {
  const base = xaAirIpaStripCloneAttrs(attrs, null);
  const a1 = (al_truthy(xaAirOptLicmTagP(base, "loop-opt")) ? base : cons("loop-opt", base));
  const a2 = (
    (al_truthy(xaAirOptLicmTagP(callerAttrs, "no-loop-vec")) &&
      (!(al_truthy(xaAirOptLicmTagP(a1, "no-loop-vec")))))
      ? cons("no-loop-vec", a1)
      : a1
  );
  const a3 = (
    (al_truthy(xaAirOptLicmTagP(callerAttrs, "acr-preempt")) &&
      (!(al_truthy(xaAirOptLicmTagP(a2, "acr-preempt")))))
      ? cons("acr-preempt", a2)
      : a2
  );
  return cons([sym("ipa-owner"), own], a3);
}

/** Drops any `(bmask ...)` attribute from `attrs` (argument positions change when HOF calls are specialized). */
function xaAirIpaDropBmask(attrs, acc) {
  if ((attrs === null)) {
    return reverse(acc);
  } else if ((pairp(head(attrs)) && al_equal(al_str(head(head(attrs))), "bmask"))) {
    return xaAirIpaDropBmask(tail(attrs), acc);
  } else {
    return xaAirIpaDropBmask(tail(attrs), cons(head(attrs), acc));
  }
}

/** Allocates a fresh ASCII-safe module-private function name `__ipa_<pfx>_<id>` not in `fm`. */
/** @param {bigint} id */
function xaAirIpaFreshName(pfx, id, fm) {
  const cand = ("__ipa_" + (pfx + ("_" + al_str(id))));
  if (fm.has(cand)) {
    return xaAirIpaFreshName(pfx, al_wrap((id + 1n)), fm);
  } else {
    return cons(cand, al_wrap((id + 1n)));
  }
}

/** True when every operand of `ops` has type `val` in `vt` and carries neither `unique` nor `consuming`. */
function xaAirIpaValCapsOkP(ops, vt) {
  if ((ops === null)) {
    return true;
  } else if ((!(al_eq(xaAirVOpTag(head(ops)), sym("var"))))) {
    return null;
  } else {
    const nm = xaAirVOpArg1(head(ops));
    const ty = xaAirVOpType(head(ops), vt);
    const fs = xaAirVValFacts(nm, vt);
    if (((!(ty === null)) &&
      al_equal(al_str(ty), "val") &&
      (!(al_truthy(xaAirVHasFactP(fs, "unique")))) &&
      (!(al_truthy(xaAirVHasFactP(fs, "consuming")))))) {
      return xaAirIpaValCapsOkP(tail(ops), vt);
    } else {
      return null;
    }
  }
}

/** True when every operand of `ops` has type `val` in `vt`. */
function xaAirIpaOpsAllValP(ops, vt) {
  if ((ops === null)) {
    return true;
  } else {
    const ty = xaAirVOpType(head(ops), vt);
    if (((!(ty === null)) && al_equal(al_str(ty), "val"))) {
      return xaAirIpaOpsAllValP(tail(ops), vt);
    } else {
      return null;
    }
  }
}

/** True when any operand of `ops` references a variable in `vset` (recursing into blk-ref/sw-arm). */
function xaAirIpaOpsRefP(ops, vset) {
  if ((ops === null)) {
    return null;
  } else {
    const op = head(ops);
    const tag = (pairp(op) ? head(op) : null);
    if (al_eq(tag, sym("var"))) {
      if (vset.has(nth(1n, op))) {
        return true;
      } else {
        return xaAirIpaOpsRefP(tail(ops), vset);
      }
    } else if (al_eq(tag, sym("blk-ref"))) {
      return xaAirIpaOpsRefP(xaAppendFast(nth(2n, op), tail(ops)), vset);
    } else if (al_eq(tag, sym("sw-arm"))) {
      return xaAirIpaOpsRefP(cons(nth(2n, op), tail(ops)), vset);
    } else {
      return xaAirIpaOpsRefP(tail(ops), vset);
    }
  }
}

/** True when any operand of `ops` except index `skip` references a variable in `vset`. */
/** @param {bigint} i @param {bigint} skip */
function xaAirIpaOpsRefExceptP(ops, i, skip, vset) {
  if ((ops === null)) {
    return null;
  } else if ((i === skip)) {
    return xaAirIpaOpsRefExceptP(tail(ops), al_wrap((i + 1n)), skip, vset);
  } else if ((al_eq(xaAirVOpTag(head(ops)), sym("var")) && vset.has(xaAirVOpArg1(head(ops))))) {
    return true;
  } else {
    return xaAirIpaOpsRefExceptP(tail(ops), al_wrap((i + 1n)), skip, vset);
  }
}

/** Builds a list of `n` copies of `v`. */
/** @param {bigint} n */
function xaAirIpaRepeat(n, v, acc) {
  if ((n <= 0n)) {
    return acc;
  } else {
    return xaAirIpaRepeat(al_wrap((n - 1n)), v, cons(v, acc));
  }
}

/** Gets the integer count for `k` in map `m`, defaulting to 0. */
function xaAirIpaGetCnt(m, k) {
  const v = (m.get(k) ?? null);
  if ((v === null)) {
    return 0n;
  } else {
    return v;
  }
}

/** Resolves `opnd` to a known local `h.clo.new` closure `(lam-name lam-fn caps k)` in `caller`, or nil. */
function xaAirIpaCloOrigin(opnd, caller, fm) {
  if ((!(al_eq(xaAirVOpTag(opnd), sym("var"))))) {
    return null;
  } else {
    const vt = xaAirFnValtbl(caller);
    const ve = (vt.get(xaAirVOpArg1(opnd)) ?? null);
    if (((ve === null) || (!(al_equal(nth(5n, ve), "h.clo.new"))))) {
      return null;
    } else {
      const ins = al_vec_ref(xaAirBlkInsts(al_vec_ref(xaAirFnBlocks(caller), nth(3n, ve))), nth(4n, ve));
      const args = xaAirInstArgs(ins);
      const lname = (
        (pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-sym")))
          ? al_str(xaAirVOpArg1(head(args)))
          : null
      );
      const lfn = ((lname === null) ? null : (fm.get(lname) ?? null));
      const caps = (pairp(args) ? tail(args) : null);
      const nc = xaListLen(caps);
      if (((lfn === null) ||
        (nc > 4n) ||
        (!al_truthy(xaAirSroaLamOkP(lfn))) ||
        (!(al_truthy(xaAirIpaValCapsOkP(caps, vt)))))) {
        return null;
      } else {
        const lblks = xaAirFnBlocks(lfn);
        const lnb = al_len(lblks);
        const ok = (
          (nc === 0n)
            ? al_bool((al_len(xaAirSroaSelfScan(lblks, 0n, lnb, new Map())) === 0n))
            : al_bool((!(al_truthy(xaAirOptHInlineEntryHasPredP(lblks, 0n, lnb, xaAirFnBlkidx(lfn))))))
        );
        if (al_truthy(ok)) {
          return [lname, lfn, caps, nc];
        } else {
          return null;
        }
      }
    }
  }
}

/** Records incoming block-reference argument lists for each target block name into `inc`. */
function xaAirIpaAddIncOps(ops, inc) {
  if ((ops === null)) {
    return inc;
  } else {
    const op = head(ops);
    const tag = (pairp(op) ? head(op) : null);
    if (al_eq(tag, sym("blk-ref"))) {
      const bn = nth(1n, op);
      return xaAirIpaAddIncOps(tail(ops), mapPut(inc, bn, cons(nth(2n, op), (inc.get(bn) ?? null))));
    } else if (al_eq(tag, sym("sw-arm"))) {
      return xaAirIpaAddIncOps(cons(nth(2n, op), tail(ops)), inc);
    } else {
      return xaAirIpaAddIncOps(tail(ops), inc);
    }
  }
}

/** Collects all incoming edge argument lists per block name across `blocks`. */
/** @param {bigint} b @param {bigint} nb */
function xaAirIpaCollectInc(blocks, b, nb, inc) {
  if ((b >= nb)) {
    return inc;
  } else {
    const term = xaAirBlkTerm(al_vec_ref(blocks, b));
    return xaAirIpaCollectInc(blocks, al_wrap((b + 1n)), nb, ((term === null) ? inc : xaAirIpaAddIncOps(xaAirTermArgs(term), inc)));
  }
}

/** True when every incoming edge list in `edges` passes a variable in `aset` at index `pos`. */
/** @param {bigint} pos */
function xaAirIpaEdgesAllInP(edges, pos, aset) {
  if ((edges === null)) {
    return true;
  } else {
    const a = nth(pos, head(edges));
    if (((!(a === null)) && al_eq(xaAirVOpTag(a), sym("var")) && aset.has(xaAirVOpArg1(a)))) {
      return xaAirIpaEdgesAllInP(tail(edges), pos, aset);
    } else {
      return null;
    }
  }
}

/** Seeds candidate alias set with `root` and every non-entry block parameter of type `val`. */
/** @param {bigint} j */
function xaAirIpaSeedBp(params, j, bname, pinfo, aset) {
  if ((params === null)) {
    return cons(pinfo, aset);
  } else {
    const p = head(params);
    const nm = xaAirVParamName(p);
    const ty = al_str(xaAirVParamType(p));
    if (al_equal(ty, "val")) {
      return xaAirIpaSeedBp(tail(params), al_wrap((j + 1n)), bname, mapPut(pinfo, nm, cons(bname, j)), mapPut(aset, nm, true));
    } else {
      return xaAirIpaSeedBp(tail(params), al_wrap((j + 1n)), bname, pinfo, aset);
    }
  }
}

/** Seeds candidate alias block parameters across blocks `1..nb-1`. */
/** @param {bigint} b @param {bigint} nb */
function xaAirIpaSeedBlks(blocks, b, nb, pinfo, aset) {
  if ((b >= nb)) {
    return cons(pinfo, aset);
  } else {
    const blk = al_vec_ref(blocks, b);
    const r = xaAirIpaSeedBp(xaAirBlkParams(blk), 0n, xaAirBlkName(blk), pinfo, aset);
    return xaAirIpaSeedBlks(blocks, al_wrap((b + 1n)), nb, head(r), tail(r));
  }
}

/** Prunes one round of candidate block parameters whose incoming edges are not all in `aset`. */
function xaAirIpaPruneBp(ks, pinfo, inc, aset, chg) {
  if ((ks === null)) {
    return cons(aset, chg);
  } else {
    const nm = head(ks);
    const pj = (pinfo.get(nm) ?? null);
    const edges = (inc.get(head(pj)) ?? null);
    const ok = (pairp(edges) ? xaAirIpaEdgesAllInP(edges, tail(pj), aset) : null);
    if (al_truthy(ok)) {
      return xaAirIpaPruneBp(tail(ks), pinfo, inc, aset, chg);
    } else {
      return xaAirIpaPruneBp(tail(ks), pinfo, inc, mapDel(aset, nm), true);
    }
  }
}

/** Greatest-fixed-point computation of block-parameter aliases of entry parameter `root`. */
/** @param {bigint} fuel */
function xaAirIpaAliasGfp(pinfo, inc, aset, fuel) {
  if ((fuel <= 0n)) {
    return aset;
  } else {
    const r = xaAirIpaPruneBp(mapKeys(pinfo), pinfo, inc, aset, null);
    if (al_truthy(tail(r))) {
      return xaAirIpaAliasGfp(pinfo, inc, head(r), al_wrap((fuel - 1n)));
    } else {
      return head(r);
    }
  }
}

/** Computes the alias set of entry parameter `idx` in `hof`, or nil if entry back-edges break it. */
/** @param {bigint} idx */
function xaAirIpaHofAliases(hof, idx) {
  const blocks = xaAirFnBlocks(hof);
  const nb = al_len(blocks);
  const e = al_vec_ref(blocks, 0n);
  const p = nth(idx, xaAirBlkParams(e));
  if (((p === null) || (!(al_equal(al_str(xaAirVParamType(p)), "val"))))) {
    return null;
  } else {
    const root = xaAirVParamName(p);
    const inc = xaAirIpaCollectInc(blocks, 0n, nb, new Map());
    const sd = xaAirIpaSeedBlks(blocks, 1n, nb, new Map(), mapPut(new Map(), root, true));
    const aset = xaAirIpaAliasGfp(head(sd), inc, tail(sd), al_wrap((al_len(head(sd)) + 2n)));
    const eEdges = (inc.get(xaAirBlkName(e)) ?? null);
    if (((eEdges === null) || al_truthy(xaAirIpaEdgesAllInP(eEdges, idx, aset)))) {
      return aset;
    } else {
      return null;
    }
  }
}

/** Classifies one instruction's uses of `aset` inside `hof`; returns updated `sites` or nil on escape. */
/** @param {bigint} idx @param {bigint} larity */
function xaAirIpaHofClsInst(ins, key, hofName, hofParams, hofRets, idx, larity, vt, aset, sites) {
  const args = xaAirInstArgs(ins);
  if ((!(al_truthy(xaAirIpaOpsRefP(args, aset))))) {
    return sites;
  } else {
    const op = al_str(xaAirInstOp(ins));
    const dsts = xaAirInstDsts(ins);
    if ((al_equal(op, "call.clo") &&
      pairp(args) &&
      al_eq(xaAirVOpTag(head(args)), sym("var")) &&
      aset.has(xaAirVOpArg1(head(args))) &&
      (!(al_truthy(xaAirIpaOpsRefP(tail(args), aset)))) &&
      pairp(dsts) &&
      (tail(dsts) === null) &&
      al_equal(al_str(xaAirVDstType(head(dsts))), "val") &&
      al_truthy(xaAirSroaCloAttrsOk(xaAirInstAttrs(ins))) &&
      (xaListLen(tail(args)) === larity) &&
      al_truthy(xaAirIpaOpsAllValP(tail(args), vt)))) {
      return mapPut(sites, key, sym("clo"));
    } else if ((al_equal(op, "call.rt") &&
      pairp(args) &&
      pairp(tail(args)) &&
      al_equal(xaAirVCalleeName(args), "rt_b_funcall") &&
      al_eq(xaAirVOpTag(nth(1n, args)), sym("var")) &&
      aset.has(xaAirVOpArg1(nth(1n, args))) &&
      (!(al_truthy(xaAirIpaOpsRefP(tail(tail(args)), aset)))) &&
      pairp(dsts) &&
      (tail(dsts) === null) &&
      al_equal(al_str(xaAirVDstType(head(dsts))), "val") &&
      al_truthy(xaAirSroaCloAttrsOk(xaAirInstAttrs(ins))) &&
      (xaListLen(tail(tail(args))) === larity) &&
      al_truthy(xaAirIpaOpsAllValP(tail(tail(args)), vt)))) {
      return mapPut(sites, key, sym("fc"));
    } else if ((al_equal(op, "call") &&
      pairp(args) &&
      al_equal(xaAirVCalleeName(args), hofName) &&
      al_truthy(xaAirIpaCallOkP(ins, vt)) &&
      al_truthy(xaAirOptHInlineArgsMatchP(tail(args), hofParams, vt)) &&
      al_truthy(xaAirOptHInlineDstsMatchP(dsts, hofRets)) &&
      al_truthy((() => {
        const a = nth(idx, tail(args));
        return (
          al_bool((!(a === null))) &&
          (al_eq(xaAirVOpTag(a), sym("var")) && al_bool(aset.has(xaAirVOpArg1(a))))
        );
      })()) &&
      (!(al_truthy(xaAirIpaOpsRefExceptP(tail(args), 0n, idx, aset)))))) {
      return mapPut(sites, key, sym("self"));
    } else {
      return null;
    }
  }
}

/** Classifies all instructions of block `b` inside `hof`. */
/** @param {bigint} i @param {bigint} n @param {bigint} b @param {bigint} idx @param {bigint} larity */
function xaAirIpaHofClsInsts(insts, i, n, b, hofName, hofParams, hofRets, idx, larity, vt, aset, sites) {
  if ((sites === null)) {
    return null;
  } else if ((i >= n)) {
    return sites;
  } else {
    const ns = xaAirIpaHofClsInst(al_vec_ref(insts, i), xaAirSroaKey(b, i), hofName, hofParams, hofRets, idx, larity, vt, aset, sites);
    return xaAirIpaHofClsInsts(insts, al_wrap((i + 1n)), n, b, hofName, hofParams, hofRets, idx, larity, vt, aset, ns);
  }
}

/** Checks that every edge argument in `bargs` that belongs to `aset` lands on a target param in `aset`. */
function xaAirIpaHofEdgeOkP(bargs, tparams, aset) {
  if (((bargs === null) && (tparams === null))) {
    return true;
  } else if (((bargs === null) || (tparams === null))) {
    return null;
  } else {
    const a = head(bargs);
    const tp = head(tparams);
    if ((al_eq(xaAirVOpTag(a), sym("var")) &&
      aset.has(xaAirVOpArg1(a)) &&
      (!aset.has(xaAirVParamName(tp))))) {
      return null;
    } else {
      return xaAirIpaHofEdgeOkP(tail(bargs), tail(tparams), aset);
    }
  }
}

/** Checks all `blk-ref` targets of a jump/br/switch terminator for `aset` escapes. */
function xaAirIpaHofBranchOkP(ops, blocks, blkidx, aset) {
  if ((ops === null)) {
    return true;
  } else {
    const op = head(ops);
    const tag = (pairp(op) ? head(op) : null);
    if (al_eq(tag, sym("var"))) {
      if (aset.has(nth(1n, op))) {
        return null;
      } else {
        return xaAirIpaHofBranchOkP(tail(ops), blocks, blkidx, aset);
      }
    } else if (al_eq(tag, sym("blk-ref"))) {
      const bi = (blkidx.get(nth(1n, op)) ?? null);
      if (((bi === null) ||
        (!(al_truthy(xaAirIpaHofEdgeOkP(nth(2n, op), xaAirBlkParams(al_vec_ref(blocks, bi)), aset)))))) {
        return null;
      } else {
        return xaAirIpaHofBranchOkP(tail(ops), blocks, blkidx, aset);
      }
    } else if (al_eq(tag, sym("sw-arm"))) {
      return xaAirIpaHofBranchOkP(cons(nth(2n, op), tail(ops)), blocks, blkidx, aset);
    } else {
      return xaAirIpaHofBranchOkP(tail(ops), blocks, blkidx, aset);
    }
  }
}

/** Classifies one block's terminator for `aset`; returns updated `tsites` or nil on escape. */
/** @param {bigint} b @param {bigint} idx @param {bigint} larity */
function xaAirIpaHofClsTerm(term, b, blocks, blkidx, hofName, hofParams, hofRets, idx, larity, vt, aset, tsites) {
  if ((term === null)) {
    return tsites;
  } else {
    const args = xaAirTermArgs(term);
    if ((!(al_truthy(xaAirIpaOpsRefP(args, aset))))) {
      return tsites;
    } else {
      const op = al_str(xaAirTermOp(term));
      if ((al_equal(op, "jump") || al_equal(op, "br") || al_equal(op, "switch"))) {
        if (al_truthy(xaAirIpaHofBranchOkP(args, blocks, blkidx, aset))) {
          return tsites;
        } else {
          return null;
        }
      } else if ((al_equal(op, "tailcall.clo") &&
        pairp(args) &&
        al_eq(xaAirVOpTag(head(args)), sym("var")) &&
        aset.has(xaAirVOpArg1(head(args))) &&
        (!(al_truthy(xaAirIpaOpsRefP(tail(args), aset)))) &&
        al_equal(hofRets, ["val"]) &&
        al_truthy(xaAirSroaCloAttrsOk(xaAirTermAttrs(term))) &&
        (xaListLen(tail(args)) === larity) &&
        al_truthy(xaAirIpaOpsAllValP(tail(args), vt)))) {
        return mapPut(tsites, b, sym("tail-clo"));
      } else if ((al_equal(op, "tailcall") &&
        pairp(args) &&
        al_equal(xaAirVCalleeName(args), hofName) &&
        (xaAirTermAttrs(term) === null) &&
        al_truthy(xaAirOptHInlineArgsMatchP(tail(args), hofParams, vt)) &&
        al_truthy((() => {
          const a = nth(idx, tail(args));
          return (
            al_bool((!(a === null))) &&
            (al_eq(xaAirVOpTag(a), sym("var")) && al_bool(aset.has(xaAirVOpArg1(a))))
          );
        })()) &&
        (!(al_truthy(xaAirIpaOpsRefExceptP(tail(args), 0n, idx, aset)))))) {
        return mapPut(tsites, b, sym("tail-self"));
      } else {
        return null;
      }
    }
  }
}

/** True when `sites` or `tsites` contains at least one actual closure invocation (`clo`/`fc`/`tail-clo`). */
function xaAirIpaHasInvokeP(ks, m) {
  if ((ks === null)) {
    return null;
  } else if (al_truthy((() => {
    const v = (m.get(head(ks)) ?? null);
    return (al_eq(v, sym("clo")) || (al_eq(v, sym("fc")) || al_eq(v, sym("tail-clo"))));
  })())) {
    return true;
  } else {
    return xaAirIpaHasInvokeP(tail(ks), m);
  }
}

/** Walks all blocks of `hof` classifying uses of `aset`; returns `(aset sites tsites)` or nil. */
/** @param {bigint} b @param {bigint} nb @param {bigint} idx @param {bigint} larity */
function xaAirIpaHofScanBlks(blocks, b, nb, blkidx, hofName, hofParams, hofRets, idx, larity, vt, aset, sites, tsites) {
  if ((b >= nb)) {
    if ((al_truthy(xaAirIpaHasInvokeP(mapKeys(sites), sites)) ||
      al_truthy(xaAirIpaHasInvokeP(mapKeys(tsites), tsites)))) {
      return [aset, sites, tsites];
    } else {
      return null;
    }
  } else {
    const blk = al_vec_ref(blocks, b);
    const insts = xaAirBlkInsts(blk);
    const s1 = xaAirIpaHofClsInsts(insts, 0n, al_len(insts), b, hofName, hofParams, hofRets, idx, larity, vt, aset, sites);
    if ((s1 === null)) {
      return null;
    } else {
      const t1 = xaAirIpaHofClsTerm(xaAirBlkTerm(blk), b, blocks, blkidx, hofName, hofParams, hofRets, idx, larity, vt, aset, tsites);
      if ((t1 === null)) {
        return null;
      } else {
        return xaAirIpaHofScanBlks(blocks, al_wrap((b + 1n)), nb, blkidx, hofName, hofParams, hofRets, idx, larity, vt, aset, s1, t1);
      }
    }
  }
}

/** Analyzes whether `hof` can be specialized for parameter `idx` with a lambda of arity `larity`. */
/** @param {bigint} idx @param {bigint} larity */
function xaAirIpaHofAnalyze(hof, idx, larity) {
  const aset = xaAirIpaHofAliases(hof, idx);
  if ((aset === null)) {
    return null;
  } else {
    const blocks = xaAirFnBlocks(hof);
    return xaAirIpaHofScanBlks(blocks, 0n, al_len(blocks), xaAirFnBlkidx(hof), xaAirFnName(hof), xaAirFnParams(hof), xaAirFnRets(hof), idx, larity, xaAirFnValtbl(hof), aset, new Map(), new Map());
  }
}

/** Drops parameters whose names belong to `aset` from `params`. */
function xaAirIpaDropAliasParams(params, aset, acc) {
  if ((params === null)) {
    return reverse(acc);
  } else {
    const p = head(params);
    return xaAirIpaDropAliasParams(tail(params), aset, (aset.has(xaAirVParamName(p)) ? acc : cons(p, acc)));
  }
}

/** Drops edge arguments corresponding to target block parameters in `aset`. */
function xaAirIpaDropAliasArgs(bargs, tparams, aset, acc) {
  if (((bargs === null) || (tparams === null))) {
    return reverse(acc);
  } else {
    return xaAirIpaDropAliasArgs(tail(bargs), tail(tparams), aset, (aset.has(xaAirVParamName(head(tparams))) ? acc : cons(head(bargs), acc)));
  }
}

/** Rewrites one `blk-ref` operand for a cloned HOF terminator: drops alias args and prepends `cap-vars` on entry edges. */
function xaAirIpaHofRwBlkRef(op, blocks, blkidx, entryName, capVars, aset) {
  const bn = nth(1n, op);
  const bi = (blkidx.get(bn) ?? null);
  const tparams = xaAirBlkParams(al_vec_ref(blocks, bi));
  const kept = xaAirIpaDropAliasArgs(nth(2n, op), tparams, aset, null);
  const nargs = (al_equal(bn, entryName) ? xaAppendFast(capVars, kept) : kept);
  return [sym("blk-ref"), bn, nargs];
}

/** Rewrites `blk-ref` / `sw-arm` operands in a cloned HOF terminator: drops alias args and prepends `cap-vars` on entry edges. */
function xaAirIpaHofRwTermOps(ops, blocks, blkidx, entryName, capVars, aset, acc) {
  if ((ops === null)) {
    return reverse(acc);
  } else {
    const op = head(ops);
    const tag = (pairp(op) ? head(op) : null);
    if (al_eq(tag, sym("blk-ref"))) {
      return xaAirIpaHofRwTermOps(tail(ops), blocks, blkidx, entryName, capVars, aset, cons(xaAirIpaHofRwBlkRef(op, blocks, blkidx, entryName, capVars, aset), acc));
    } else if (al_eq(tag, sym("sw-arm"))) {
      const tgt = nth(2n, op);
      const nr = (
        (pairp(tgt) && al_eq(head(tgt), sym("blk-ref")))
          ? xaAirIpaHofRwBlkRef(tgt, blocks, blkidx, entryName, capVars, aset)
          : tgt
      );
      return xaAirIpaHofRwTermOps(tail(ops), blocks, blkidx, entryName, capVars, aset, cons([sym("sw-arm"), nth(1n, op), nr], acc));
    } else {
      return xaAirIpaHofRwTermOps(tail(ops), blocks, blkidx, entryName, capVars, aset, cons(op, acc));
    }
  }
}

/** Rewrites one block's instructions for a specialized HOF clone. */
/** @param {bigint} i @param {bigint} n @param {bigint} b @param {bigint} idx */
function xaAirIpaHofRwInsts(insts, i, n, b, sites, lamTgt, newName, capVars, idx, acc) {
  if ((i >= n)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const ins = al_vec_ref(insts, i);
    const s = (sites.get(xaAirSroaKey(b, i)) ?? null);
    const args = xaAirInstArgs(ins);
    const nins = (al_eq(s, sym("clo")) ? xaAirMkInst(
      xaAirInstDsts(ins),
      "call",
      cons([sym("imm-sym"), lamTgt], xaAppendFast(capVars, tail(args))),
      xaAirInstFacts(ins),
      xaAirInstSrc(ins),
      null
    ) : (al_eq(s, sym("fc")) ? xaAirMkInst(
      xaAirInstDsts(ins),
      "call",
      cons([sym("imm-sym"), lamTgt], xaAppendFast(capVars, tail(tail(args)))),
      xaAirInstFacts(ins),
      xaAirInstSrc(ins),
      null
    ) : (al_eq(s, sym("self")) ? xaAirMkInst(
      xaAirInstDsts(ins),
      "call",
      cons([sym("imm-sym"), newName], xaAppendFast(capVars, xaAirSroaDropNth(tail(args), idx, null))),
      xaAirInstFacts(ins),
      xaAirInstSrc(ins),
      xaAirIpaDropBmask(xaAirInstAttrs(ins), null)
    ) : ins)));
    return xaAirIpaHofRwInsts(insts, al_wrap((i + 1n)), n, b, sites, lamTgt, newName, capVars, idx, cons(nins, acc));
  }
}

/** Rewrites all blocks of `hof` into its specialized clone body. */
/** @param {bigint} b @param {bigint} nb @param {bigint} idx */
function xaAirIpaHofRwBlks(blocks, b, nb, blkidx, entryName, pre, capVars, idx, lamTgt, newName, aset, sites, tsites, acc) {
  if ((b >= nb)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const blk = al_vec_ref(blocks, b);
    const insts = xaAirBlkInsts(blk);
    const ninsts = xaAirIpaHofRwInsts(insts, 0n, al_len(insts), b, sites, lamTgt, newName, capVars, idx, null);
    const bparams0 = xaAirIpaDropAliasParams(xaAirBlkParams(blk), aset, null);
    const nbparams = ((b === 0n) ? xaAppendFast(pre, bparams0) : bparams0);
    const t0 = xaAirBlkTerm(blk);
    const ts = (tsites.get(b) ?? null);
    const nterm = (al_eq(ts, sym("tail-clo")) ? xaAirMkTerm(
      "tailcall",
      cons([sym("imm-sym"), lamTgt], xaAppendFast(capVars, tail(xaAirTermArgs(t0)))),
      xaAirTermSrc(t0),
      null
    ) : (al_eq(ts, sym("tail-self")) ? xaAirMkTerm(
      "tailcall",
      cons(
        [sym("imm-sym"), newName],
        xaAppendFast(capVars, xaAirSroaDropNth(tail(xaAirTermArgs(t0)), idx, null))
      ),
      xaAirTermSrc(t0),
      null
    ) : ((t0 === null) ? t0 : xaAirMkTerm(
      xaAirTermOp(t0),
      xaAirIpaHofRwTermOps(xaAirTermArgs(t0), blocks, blkidx, entryName, capVars, aset, null),
      xaAirTermSrc(t0),
      xaAirTermAttrs(t0)
    ))));
    return xaAirIpaHofRwBlks(blocks, al_wrap((b + 1n)), nb, blkidx, entryName, pre, capVars, idx, lamTgt, newName, aset, sites, tsites, cons(
      xaAirMkBlk(xaAirBlkId(blk), xaAirBlkName(blk), nbparams, ninsts, nterm, xaAirBlkAttrs(blk)),
      acc
    ));
  }
}

/** Clones `hof` specialized for parameter `idx` -> direct calls to `lam-tgt` with `ncaps` leading capture params. */
/** @param {bigint} idx @param {bigint} ncaps */
function xaAirIpaHofClone(hof, idx, newName, lamTgt, ncaps, an, callerAttrs) {
  const blocks = xaAirFnBlocks(hof);
  const nb = al_len(blocks);
  const blkidx = xaAirFnBlkidx(hof);
  const entryName = xaAirBlkName(al_vec_ref(blocks, 0n));
  const pre = xaAirSroaCapParams(ncaps, 0n, xaAirSroaDefnames(blocks, 0n, nb, new Map()), new Map(), null);
  const capVars = xaAirSroaParamVars(pre, null);
  const nblks = xaAirIpaHofRwBlks(blocks, 0n, nb, blkidx, entryName, pre, capVars, idx, lamTgt, newName, nth(0n, an), nth(1n, an), nth(2n, an), null);
  const nparams = xaAppendFast(pre, xaAirSroaDropNth(xaAirFnParams(hof), idx, null));
  const nattrs = xaAirIpaCloneAttrs(xaAirFnAttrs(hof), callerAttrs, xaAirIpaOriginName(hof));
  return xaAirOptRebuildFn(
    xaAirMkFn(
      newName,
      nparams,
      xaAirFnRets(hof),
      xaAirFnEffects(hof),
      xaAirFnCaps(hof),
      nblks,
      new Map(),
      null,
      new Map(),
      nattrs
    ),
    nblks
  );
}

/**
 * Finds the first argument index `idx` of `cargs` backed by a known local closure whose HOF parameter is specializable.
 * Returns `(idx lam-name lam-fn caps nc an)` or nil.
 */
/** @param {bigint} idx */
function xaAirIpaPickHofArg(cargs, idx, caller, hof, fm) {
  if ((cargs === null)) {
    return null;
  } else {
    const orig = xaAirIpaCloOrigin(head(cargs), caller, fm);
    if ((orig === null)) {
      return xaAirIpaPickHofArg(tail(cargs), al_wrap((idx + 1n)), caller, hof, fm);
    } else {
      const lfn = nth(1n, orig);
      const hcaps = (() => {
        const c = xaAirFnCaps(hof);
        if (numberp(c)) {
          return c;
        } else {
          return 0n;
        }
      })();
      const lcaps = (() => {
        const c = xaAirFnCaps(lfn);
        if (numberp(c)) {
          return c;
        } else {
          return 0n;
        }
      })();
      const an = (
        al_truthy(xaAirCapAllowedP(lcaps, hcaps))
          ? xaAirIpaHofAnalyze(hof, idx, xaListLen(xaAirFnParams(lfn)))
          : null
      );
      if ((!(an === null))) {
        return [idx, nth(0n, orig), lfn, nth(2n, orig), nth(3n, orig), an];
      } else {
        return xaAirIpaPickHofArg(tail(cargs), al_wrap((idx + 1n)), caller, hof, fm);
      }
    }
  }
}

/**
 * Obtains or builds the unpacked lambda target for `(lam-name lfn nc)` in HOF pass state `st`.
 * State `st` is `(fm lam-cache hof-cache per-cnt tot-cnt next-id new-fns)`. Returns `(tgt-name . st2)` or nil.
 */
/** @param {bigint} nc */
function xaAirIpaGetLamTgt(lname, lfn, nc, callerAttrs, st) {
  if ((nc === 0n)) {
    return cons(lname, st);
  } else {
    const lcache = nth(1n, st);
    const lkey = (lname + (":" + al_str(nc)));
    const hit = (lcache.get(lkey) ?? null);
    if ((!(hit === null))) {
      return cons(hit, st);
    } else {
      const fr = xaAirIpaFreshName("lam", nth(5n, st), nth(0n, st));
      const enm = head(fr);
      const nid = tail(fr);
      const ef0 = xaAirSroaEnvFn(lfn, nc, enm);
      if ((ef0 === null)) {
        return null;
      } else {
        const ef = xaAirMkFn(
          xaAirFnName(ef0),
          xaAirFnParams(ef0),
          xaAirFnRets(ef0),
          xaAirFnEffects(ef0),
          xaAirFnCaps(ef0),
          xaAirFnBlocks(ef0),
          xaAirFnValtbl(ef0),
          xaAirFnValord(ef0),
          xaAirFnBlkidx(ef0),
          xaAirIpaCloneAttrs(xaAirFnAttrs(ef0), callerAttrs, xaAirIpaOriginName(lfn))
        );
        const st2 = [
          mapPut(nth(0n, st), enm, ef),
          mapPut(lcache, lkey, enm),
          nth(2n, st),
          nth(3n, st),
          nth(4n, st),
          nid,
          cons(ef, nth(6n, st))
        ];
        return cons(enm, st2);
      }
    }
  }
}

/**
 * Obtains or builds the specialized HOF clone for `(hof idx lname lfn nc an)` within clone budgets (<=4/callee, <=24/mod).
 * Returns `(spec-name . st2)` or nil. The cache key `<idx>:<nc>:<len hname>:<hname><lname>` is injective (decimal
 * integers, length-prefixed `hname`), so no function-name text can make two specializations share one clone.
 */
/** @param {bigint} idx @param {bigint} nc */
function xaAirIpaGetHofSpec(hof, idx, lname, lfn, nc, an, callerAttrs, st) {
  const hname = xaAirFnName(hof);
  const hcache = nth(2n, st);
  const hkey = (al_str(idx) + (":" + (al_str(nc) + (":" + (al_str(al_len(hname)) + (":" + (hname + lname)))))));
  const hit = (hcache.get(hkey) ?? null);
  if ((!(hit === null))) {
    return cons(hit, st);
  } else {
    const pc = xaAirIpaGetCnt(nth(3n, st), hname);
    const tc = nth(4n, st);
    if (((pc >= 4n) || (tc >= 24n))) {
      return null;
    } else {
      const lr = xaAirIpaGetLamTgt(lname, lfn, nc, callerAttrs, st);
      if ((lr === null)) {
        return null;
      } else {
        const ltgt = head(lr);
        const st1 = tail(lr);
        const fr = xaAirIpaFreshName("hof", nth(5n, st1), nth(0n, st1));
        const snm = head(fr);
        const nid = tail(fr);
        const sfn = xaAirIpaHofClone(hof, idx, snm, ltgt, nc, an, callerAttrs);
        const st2 = [
          mapPut(nth(0n, st1), snm, sfn),
          nth(1n, st1),
          mapPut(nth(2n, st1), hkey, snm),
          mapPut(nth(3n, st1), hname, al_wrap((pc + 1n))),
          al_wrap((tc + 1n)),
          nid,
          cons(sfn, nth(6n, st1))
        ];
        return cons(snm, st2);
      }
    }
  }
}

/** Attempts to specialize one `call` instruction in `caller`; returns `(new-inst st2 changed)`. */
function xaAirIpaHofRwCall(ins, caller, callerCaps, st) {
  const op = al_str(xaAirInstOp(ins));
  const args = xaAirInstArgs(ins);
  const vt = xaAirFnValtbl(caller);
  if ((!(al_equal(op, "call") &&
    pairp(args) &&
    al_eq(xaAirVOpTag(head(args)), sym("imm-sym")) &&
    al_truthy(xaAirIpaCallOkP(ins, vt))))) {
    return [ins, st, null];
  } else {
    const hname = al_str(xaAirVOpArg1(head(args)));
    const hof = (al_equal(hname, xaAirFnName(caller)) ? null : ((nth(0n, st)).get(hname) ?? null));
    if (((hof === null) ||
      (!(al_truthy(xaAirIpaCalleeOkP(hof, 180n)))) ||
      (!(al_truthy(xaAirCapAllowedP(
        (() => {
          const c = xaAirFnCaps(hof);
          if (numberp(c)) {
            return c;
          } else {
            return 0n;
          }
        })(),
        callerCaps
      )))) ||
      (!(al_truthy(xaAirOptHInlineArgsMatchP(tail(args), xaAirFnParams(hof), vt)))) ||
      (!(al_truthy(xaAirOptHInlineDstsMatchP(xaAirInstDsts(ins), xaAirFnRets(hof))))))) {
      return [ins, st, null];
    } else {
      const pick = xaAirIpaPickHofArg(tail(args), 0n, caller, hof, nth(0n, st));
      if ((pick === null)) {
        return [ins, st, null];
      } else {
        const sr = xaAirIpaGetHofSpec(hof, nth(0n, pick), nth(1n, pick), nth(2n, pick), nth(4n, pick), nth(5n, pick), xaAirFnAttrs(caller), st);
        if ((sr === null)) {
          return [ins, st, null];
        } else {
          const snm = head(sr);
          const nargs = cons(
            [sym("imm-sym"), snm],
            xaAppendFast(nth(3n, pick), xaAirSroaDropNth(tail(args), nth(0n, pick), null))
          );
          const nins = xaAirMkInst(
            xaAirInstDsts(ins),
            "call",
            nargs,
            xaAirInstFacts(ins),
            xaAirInstSrc(ins),
            xaAirIpaDropBmask(xaAirInstAttrs(ins), null)
          );
          return [nins, tail(sr), true];
        }
      }
    }
  }
}

/** Attempts to specialize one `tailcall` terminator in `caller`; returns `(new-term st2 changed)`. */
function xaAirIpaHofRwTail(term, caller, callerCaps, st) {
  if (((term === null) ||
    (!(al_equal(al_str(xaAirTermOp(term)), "tailcall"))) ||
    (!(xaAirTermAttrs(term) === null)))) {
    return [term, st, null];
  } else {
    const args = xaAirTermArgs(term);
    const vt = xaAirFnValtbl(caller);
    if ((!(pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-sym"))))) {
      return [term, st, null];
    } else {
      const hname = al_str(xaAirVOpArg1(head(args)));
      const hof = (al_equal(hname, xaAirFnName(caller)) ? null : ((nth(0n, st)).get(hname) ?? null));
      if (((hof === null) ||
        (!(al_truthy(xaAirIpaCalleeOkP(hof, 180n)))) ||
        (!(al_truthy(xaAirCapAllowedP(
          (() => {
            const c = xaAirFnCaps(hof);
            if (numberp(c)) {
              return c;
            } else {
              return 0n;
            }
          })(),
          callerCaps
        )))) ||
        (!(al_truthy(xaAirOptHInlineArgsMatchP(tail(args), xaAirFnParams(hof), vt)))) ||
        (!(al_equal(xaAirFnRets(hof), xaAirFnRets(caller)))))) {
        return [term, st, null];
      } else {
        const pick = xaAirIpaPickHofArg(tail(args), 0n, caller, hof, nth(0n, st));
        if ((pick === null)) {
          return [term, st, null];
        } else {
          const sr = xaAirIpaGetHofSpec(hof, nth(0n, pick), nth(1n, pick), nth(2n, pick), nth(4n, pick), nth(5n, pick), xaAirFnAttrs(caller), st);
          if ((sr === null)) {
            return [term, st, null];
          } else {
            const snm = head(sr);
            const nargs = cons(
              [sym("imm-sym"), snm],
              xaAppendFast(nth(3n, pick), xaAirSroaDropNth(tail(args), nth(0n, pick), null))
            );
            const nterm = xaAirMkTerm("tailcall", nargs, xaAirTermSrc(term), null);
            return [nterm, tail(sr), true];
          }
        }
      }
    }
  }
}

/** Rewrites instructions of one caller block for HOF specialization. */
/** @param {bigint} i @param {bigint} n */
function xaAirIpaHofCallerInsts(insts, i, n, caller, callerCaps, st, acc, chg) {
  if ((i >= n)) {
    return [(al_truthy(chg) ? xaAirListToVec(reverse(acc)) : insts), st, chg];
  } else {
    const r = xaAirIpaHofRwCall(al_vec_ref(insts, i), caller, callerCaps, st);
    return xaAirIpaHofCallerInsts(insts, al_wrap((i + 1n)), n, caller, callerCaps, nth(1n, r), cons(nth(0n, r), acc), (al_truthy(chg) ? chg : nth(2n, r)));
  }
}

/** Rewrites all blocks of `caller` for HOF specialization. */
/** @param {bigint} b @param {bigint} nb */
function xaAirIpaHofCallerBlks(blocks, b, nb, caller, callerCaps, st, acc, chg) {
  if ((b >= nb)) {
    return [(al_truthy(chg) ? xaAirListToVec(reverse(acc)) : blocks), st, chg];
  } else {
    const blk = al_vec_ref(blocks, b);
    const insts = xaAirBlkInsts(blk);
    const ir = xaAirIpaHofCallerInsts(insts, 0n, al_len(insts), caller, callerCaps, st, null, null);
    const tr = xaAirIpaHofRwTail(xaAirBlkTerm(blk), caller, callerCaps, nth(1n, ir));
    const bchg = al_or(nth(2n, ir), () => nth(2n, tr));
    const nblk = (
      al_truthy(bchg)
        ? xaAirMkBlk(
          xaAirBlkId(blk),
          xaAirBlkName(blk),
          xaAirBlkParams(blk),
          nth(0n, ir),
          nth(0n, tr),
          xaAirBlkAttrs(blk)
        )
        : blk
    );
    return xaAirIpaHofCallerBlks(blocks, al_wrap((b + 1n)), nb, caller, callerCaps, nth(1n, tr), cons(nblk, acc), (al_truthy(chg) ? chg : bchg));
  }
}

/** Drops unused `h.clo.new` instructions in one block after HOF specialization. */
/** @param {bigint} i @param {bigint} n */
function xaAirIpaDropDeadCloInsts(insts, i, n, uses, acc, chg) {
  if ((i >= n)) {
    return cons((al_truthy(chg) ? xaAirListToVec(reverse(acc)) : insts), chg);
  } else {
    const ins = al_vec_ref(insts, i);
    const d0 = xaAirSroaDst1(ins);
    const dead = (
      al_bool((!(d0 === null))) &&
      (al_equal(al_str(xaAirInstOp(ins)), "h.clo.new") && al_bool((!uses.has(d0))))
    );
    return xaAirIpaDropDeadCloInsts(insts, al_wrap((i + 1n)), n, uses, (al_truthy(dead) ? acc : cons(ins, acc)), (al_truthy(chg) ? chg : dead));
  }
}

/** Drops unused `h.clo.new` instructions across all blocks of a rewritten caller. */
/** @param {bigint} b @param {bigint} nb */
function xaAirIpaDropDeadCloBlks(blocks, b, nb, uses, acc, chg) {
  if ((b >= nb)) {
    if (al_truthy(chg)) {
      return xaAirListToVec(reverse(acc));
    } else {
      return blocks;
    }
  } else {
    const blk = al_vec_ref(blocks, b);
    const insts = xaAirBlkInsts(blk);
    const r = xaAirIpaDropDeadCloInsts(insts, 0n, al_len(insts), uses, null, null);
    const nblk = (
      al_truthy(tail(r))
        ? xaAirMkBlk(
          xaAirBlkId(blk),
          xaAirBlkName(blk),
          xaAirBlkParams(blk),
          head(r),
          xaAirBlkTerm(blk),
          xaAirBlkAttrs(blk)
        )
        : blk
    );
    return xaAirIpaDropDeadCloBlks(blocks, al_wrap((b + 1n)), nb, uses, cons(nblk, acc), (al_truthy(chg) ? chg : tail(r)));
  }
}

/** True when `fn` is a synthetic one-shot top-level init function (`__air_top_init` or `__air_top_init_<N>`). */
function xaAirIpaTopInitP(fn) {
  const nm = xaAirFnName(fn);
  const n = al_len(nm);
  return (
    al_equal(nm, "__air_top_init")
      ? true
      : ((n > 15n) ? stringEqAt(nm, 0n, "__air_top_init_") : null)
  );
}

/**
 * True when a block of `blocks` from `b` makes a closure (`h.clo.new`): every HOF specialization needs a known local
 * closure argument (xa-air-ipa-clo-origin), so a caller without one is skipped before any call site is screened.
 */
/** @param {bigint} b @param {bigint} nb */
function xaAirIpaBlksCloNewP(blocks, b, nb) {
  if ((b >= nb)) {
    return null;
  } else if (al_truthy((() => {
    const insts = xaAirBlkInsts(al_vec_ref(blocks, b));
    return xaAirIpaInstsCloNewP(insts, 0n, al_len(insts));
  })())) {
    return true;
  } else {
    return xaAirIpaBlksCloNewP(blocks, al_wrap((b + 1n)), nb);
  }
}

/** True when an instruction of `insts` from `i` is an `h.clo.new`. */
/** @param {bigint} i @param {bigint} n */
function xaAirIpaInstsCloNewP(insts, i, n) {
  if ((i >= n)) {
    return null;
  } else if (al_equal(al_str(xaAirInstOp(al_vec_ref(insts, i))), "h.clo.new")) {
    return true;
  } else {
    return xaAirIpaInstsCloNewP(insts, al_wrap((i + 1n)), n);
  }
}

/** Specializes HOF call sites inside one `-O2` (`loop-opt`) caller function, skipping one-shot `__air_top_init`. */
function xaAirIpaHofCaller(fn, st) {
  if (((!al_truthy(xaAirIpaLoopOptP(fn))) ||
    al_truthy(xaAirIpaTopInitP(fn)) ||
    (!(al_truthy(xaAirIpaBlksCloNewP(xaAirFnBlocks(fn), 0n, al_len(xaAirFnBlocks(fn)))))))) {
    return cons(fn, st);
  } else {
    const blocks = xaAirFnBlocks(fn);
    const nb = al_len(blocks);
    const ccaps = (() => {
      const c = xaAirFnCaps(fn);
      if (numberp(c)) {
        return c;
      } else {
        return 0n;
      }
    })();
    const r = xaAirIpaHofCallerBlks(blocks, 0n, nb, fn, ccaps, st, null, null);
    if ((!(al_truthy(nth(2n, r))))) {
      return cons(fn, nth(1n, r));
    } else {
      const b1 = nth(0n, r);
      const uses = xaAirOptCountUsesBlks(b1, 0n, nb, new Map());
      const b2 = xaAirIpaDropDeadCloBlks(b1, 0n, nb, uses, null, null);
      return cons(xaAirOptRebuildFn(fn, b2), nth(1n, r));
    }
  }
}

/** Iterates Pass A across all module functions, returning `(funcs . final-st)`. */
function xaAirIpaSpecHofLoop(fs, orig, st, acc, chg) {
  if ((fs === null)) {
    if ((!al_truthy(chg))) {
      return cons(orig, st);
    } else {
      return cons(xaAppendFast(reverse(acc), reverse(nth(6n, st))), st);
    }
  } else {
    const fn = head(fs);
    const r = xaAirIpaHofCaller(fn, st);
    const nfn = head(r);
    return xaAirIpaSpecHofLoop(tail(fs), orig, tail(r), cons(nfn, acc), (al_truthy(chg) ? chg : al_bool((!(al_eq(nfn, fn))))));
  }
}

/** Pass A entry point: specializes HOF call sites in `-O2` (`loop-opt`) callers (up to 2 rounds, <= 24 HOF clones total). */
function xaAirIpaSpecHof(funcs, dataKinds) {
  if (((!al_truthy(xaAirOptParAnyLoopOptP(funcs))) ||
    (pairp(funcs) &&
      (al_truthy(xaAirVHasAttrP(xaAirFnAttrs(head(funcs)), "opt-size")) ||
        al_truthy(xaAirVHasAttrP(xaAirFnAttrs(head(funcs)), "wasm-compact")))))) {
    return funcs;
  } else {
    const fm = xaAirSroaFnMap(funcs, new Map());
    const st = [fm, new Map(), new Map(), new Map(), 0n, 0n, null];
    const p1 = xaAirIpaSpecHofLoop(funcs, funcs, st, null, null);
    const r1 = head(p1);
    const st1 = tail(p1);
    const out = (
      al_eq(r1, funcs)
        ? funcs
        : (() => {
          const fm2 = xaAirSroaFnMap(r1, new Map());
          const st2 = [fm2, nth(1n, st1), nth(2n, st1), nth(3n, st1), nth(4n, st1), nth(5n, st1), null];
          return head(xaAirIpaSpecHofLoop(r1, r1, st2, null, null));
        })()
    );
    return xaAirIpaMarkSvNomv(out);
  }
}

/**
 * The callee map of xa-air-opt-h-inline-build-cands over `new`, given the map `cands` it returned for the same-length,
 * same-order `old` list: a pass that keeps a function `eq` keeps its candidacy (callee-ok-p reads only the function and
 * `data-kinds`, and no pass changes a signature, so the return map is the same), so only rewritten functions are
 * screened again. Returns `cands` itself when no function changed.
 */
function xaAirOptHInlineUpdateCands(old, new_, dataKinds, retsMap, cands) {
  if (((old === null) || (new_ === null))) {
    return cands;
  } else if (al_eq(head(old), head(new_))) {
    return xaAirOptHInlineUpdateCands(tail(old), tail(new_), dataKinds, retsMap, cands);
  } else {
    const fn = head(new_);
    const nm = xaAirFnName(fn);
    const r = xaAirOptHInlineBuildCandsLoop([fn], dataKinds, retsMap, new Map());
    const nc = (r.has(nm) ? mapPut(cands, nm, (r.get(nm) ?? null)) : (cands.has(nm) ? mapDel(cands, nm) : cands));
    return xaAirOptHInlineUpdateCands(tail(old), tail(new_), dataKinds, retsMap, nc);
  }
}

/**
 * True when a block of `blocks` from `b` holds a direct `call` to a `cand-map` name other than `self`: the only sites
 * xa-air-opt-h-inline-insts can splice, so a caller without one skips the RPO walk and name seeding.
 */
/** @param {bigint} b @param {bigint} nb */
function xaAirOptHInlineHasSiteP(blocks, b, nb, candMap, self) {
  if ((b >= nb)) {
    return null;
  } else if (al_truthy((() => {
    const insts = xaAirBlkInsts(al_vec_ref(blocks, b));
    return xaAirOptHInlineInstsSiteP(insts, 0n, al_len(insts), candMap, self);
  })())) {
    return true;
  } else {
    return xaAirOptHInlineHasSiteP(blocks, al_wrap((b + 1n)), nb, candMap, self);
  }
}

/** True when an instruction of `insts` from `i` is a direct `call` to a `cand-map` name other than `self`. */
/** @param {bigint} i @param {bigint} n */
function xaAirOptHInlineInstsSiteP(insts, i, n, candMap, self) {
  if ((i >= n)) {
    return null;
  } else {
    const ins = al_vec_ref(insts, i);
    const cn = (al_equal(al_str(xaAirInstOp(ins)), "call") ? xaAirVCalleeName(xaAirInstArgs(ins)) : null);
    if ((stringp(cn) && candMap.has(cn) && (!(al_equal(cn, self))))) {
      return true;
    } else {
      return xaAirOptHInlineInstsSiteP(insts, al_wrap((i + 1n)), n, candMap, self);
    }
  }
}

/** Runtime routines that read only the `f64` payload of their `val` arguments, never their identity. */
function xaAirSroaBxRtP(rtn) {
  return (
    al_equal(rtn, "rt_b_f64_add") ||
    (
      al_equal(rtn, "rt_b_f64_sub") ||
      (
        al_equal(rtn, "rt_b_f64_mul") ||
        (
          al_equal(rtn, "rt_b_f64_div") ||
          (
            al_equal(rtn, "rt_b_f64_lt") ||
            (
              al_equal(rtn, "rt_b_f64_gt") ||
              (
                al_equal(rtn, "rt_b_f64_eq") ||
                (
                  al_equal(rtn, "rt_b_f64_sqrt") ||
                  (
                    al_equal(rtn, "rt_b_f64_floor") ||
                    (
                      al_equal(rtn, "rt_b_f64_ceil") ||
                      (
                        al_equal(rtn, "rt_b_f64_trunc") ||
                        (
                          al_equal(rtn, "rt_b_f64_to_bits") ||
                          (al_equal(rtn, "rt_b_f64_to_int") || al_equal(rtn, "rt_b_f64_to_str"))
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
 * Identity class of an instruction's variable operands: 'value when each is read only for its numeric value or kind,
 * 'alias for `h.check` / `h.refine` (whose result is the operand itself), 'load for an `f64` payload read at tagged
 * offset 3, 'lane for a packed f64/f32 setter (its lane value stored raw), or nil when an operand may escape.
 */
function xaAirSroaBxUseClass(opstr, args) {
  if ((al_equal(opstr, "h.f64.unbox") ||
    al_equal(opstr, "h.is") ||
    al_equal(opstr, "h.null?") ||
    al_equal(opstr, "h.add") ||
    al_equal(opstr, "h.sub") ||
    al_equal(opstr, "h.mul") ||
    al_equal(opstr, "h.div") ||
    al_equal(opstr, "h.lt") ||
    al_equal(opstr, "h.le") ||
    al_equal(opstr, "h.gt") ||
    al_equal(opstr, "h.ge"))) {
    return sym("value");
  } else if ((al_equal(opstr, "call.rt") &&
    pairp(args) &&
    al_eq(xaAirVOpTag(head(args)), sym("imm-sym")) &&
    al_truthy(xaAirSroaBxRtP(al_str(xaAirVOpArg1(head(args))))))) {
    return sym("value");
  } else if ((al_equal(opstr, "call.rt") &&
    (xaListLen(args) === 4n) &&
    al_eq(xaAirVOpTag(head(args)), sym("imm-sym")) &&
    al_truthy(xaAirOptFsetRtP(al_str(xaAirVOpArg1(head(args))))))) {
    return sym("lane");
  } else if ((al_equal(opstr, "h.check") || al_equal(opstr, "h.refine"))) {
    return sym("alias");
  } else if ((al_equal(opstr, "l.load") &&
    (xaListLen(args) === 3n) &&
    al_equal(xaAirSroaImmType(nth(0n, args)), "f64") &&
    al_equal(xaAirSroaImmInt(nth(2n, args)), 3n))) {
    return sym("load");
  } else {
    return null;
  }
}

/**
 * True when an instruction's single result is a proven `f64`: by its facts, by its defining operation, or as an
 * `h.const` of a datum that the module data kinds `dk` (label -> kind, or nil) declare `f64`.
 */
function xaAirSroaBxDefF64P(ins, opstr, args, dk) {
  return al_or(
    xaAirOptHFactsSatisfyP(xaAirInstFacts(ins), "f64"),
    () => al_or(
      (() => {
        const pf = xaAirOptHDefProvenFact(opstr, args);
        return ((!(pf === null)) ? xaAirOptHFactSatisfyP(pf, "f64") : null);
      })(),
      () => (
        al_equal(opstr, "h.const") &&
        (
          mapp(dk) &&
          (
            pairp(args) &&
            (
              al_eq(xaAirVOpTag(head(args)), sym("imm-data")) &&
              al_equal((dk.get(al_str(xaAirVOpArg1(head(args)))) ?? null), "f64")
            )
          )
        )
      )
    )
  );
}

/**
 * True for an op that opens or closes a catch or arena region (the pass leaves such functions alone: values live into a
 * handler or across an arena exit keep the representation the region lowering expects).
 */
function xaAirSroaBxRegionOpP(opstr) {
  return (
    al_equal(opstr, "h.catch.enter") ||
    (
      al_equal(opstr, "h.catch.exit") ||
      (al_equal(opstr, "h.arena.enter") || al_equal(opstr, "h.arena.exit"))
    )
  );
}

/** Adds the parameters whose facts prove `f64` to the set `fs`. */
function xaAirSroaBxParamF64s(ps, fs) {
  if ((ps === null)) {
    return fs;
  } else if ((pairp(tail(head(ps))) &&
    pairp(tail(tail(head(ps)))) &&
    al_truthy(xaAirOptHFactsSatisfyP(nth(2n, head(ps)), "f64")))) {
    return xaAirSroaBxParamF64s(tail(ps), mapPut(fs, nth(0n, head(ps)), true));
  } else {
    return xaAirSroaBxParamF64s(tail(ps), fs);
  }
}

/**
 * Adds every parameter of `ps` (a non-entry block's: H-to-L keeps an `f64` join or loop parameter unboxed, while a
 * boxed function argument is reloaded) to the raw-available set `ra`.
 */
function xaAirSroaBxParamNames(ps, ra) {
  if ((ps === null)) {
    return ra;
  } else {
    return xaAirSroaBxParamNames(tail(ps), mapPut(ra, nth(0n, head(ps)), true));
  }
}

/**
 * True when an instruction's result is a value whose raw payload H-to-L keeps in a register wherever it is used: an
 * `h.const`, an `h.f64.box`, or a proven `f64` result of an `f64` arithmetic or `f64` / `f32` vector read routine
 * (the box producers H-to-L may elide).
 */
function xaAirSroaBxRawDefP(opstr, args, f64P) {
  return (
    al_equal(opstr, "h.const")
      ? true
      : (
        al_equal(opstr, "h.f64.box")
          ? true
          : (
            al_truthy(f64P)
              ? (
                al_equal(opstr, "call.rt")
                  ? (
                    pairp(args)
                      ? (
                        al_eq(xaAirVOpTag(head(args)), sym("imm-sym"))
                          ? (() => {
                            const rtn = al_str(xaAirVOpArg1(head(args)));
                            return al_or(stringEqAt(rtn, 0n, "rt_b_f64"), () => stringEqAt(rtn, 0n, "rt_b_f32_vec"));
                          })()
                          : null
                      )
                      : null
                  )
                  : null
              )
              : null
          )
      )
  );
}

/**
 * Scan over one block's instructions: `h.f64.box` operands `bx` (box -> raw operand), `h.f64.unbox` operands `ub`, alias
 * sources `al` (`h.check` / `h.refine` result -> operand), proven `f64` results `fs`, whether a region op occurs, and
 * the raw-available results `ra`. Returns `(bx ub al fs region ra)`.
 */
function xaAirSroaBxScanInsts(insts, i, n, dk, st) {
  if ((i >= n)) {
    return st;
  } else {
    const ins = al_vec_ref(insts, i);
    const d0 = xaAirSroaDst1(ins);
    const opstr = al_str(xaAirInstOp(ins));
    const args = xaAirInstArgs(ins);
    const a0 = (pairp(args) ? xaAirSroaVname(head(args)) : null);
    const a1 = ((pairp(args) && pairp(tail(args))) ? xaAirSroaVname(nth(1n, args)) : null);
    const one = (al_bool((!(a0 === null))) && al_bool((tail(args) === null)));
    const rg = al_or(nth(4n, st), () => xaAirSroaBxRegionOpP(opstr));
    const f64P = ((!(d0 === null)) ? xaAirSroaBxDefF64P(ins, opstr, args, dk) : null);
    return xaAirSroaBxScanInsts(insts, al_wrap((i + 1n)), n, dk, (
      (d0 === null)
        ? [nth(0n, st), nth(1n, st), nth(2n, st), nth(3n, st), rg, nth(5n, st)]
        : [
          ((al_truthy(one) && al_equal(opstr, "h.f64.box")) ? mapPut(nth(0n, st), d0, a0) : nth(0n, st)),
          ((al_truthy(one) && al_equal(opstr, "h.f64.unbox")) ? mapPut(nth(1n, st), d0, a0) : nth(1n, st)),
          ((al_equal(opstr, "h.refine") && (!(a0 === null))) ? mapPut(nth(2n, st), d0, a0) : ((al_equal(opstr, "h.check") && (!(a1 === null))) ? mapPut(nth(2n, st), d0, a1) : nth(2n, st))),
          (al_truthy(f64P) ? mapPut(nth(3n, st), d0, true) : nth(3n, st)),
          rg,
          (al_truthy(xaAirSroaBxRawDefP(opstr, args, f64P)) ? mapPut(nth(5n, st), d0, true) : nth(5n, st))
        ]
    ));
  }
}

/**
 * Scan over all blocks (a handler block counts as a region). Returns `(bx ub al fs region bps ra)`, `bps` mapping each
 * block name to its parameter list.
 */
function xaAirSroaBxScan(blocks, b, nb, dk, st, bps) {
  if ((b >= nb)) {
    return [nth(0n, st), nth(1n, st), nth(2n, st), nth(3n, st), nth(4n, st), bps, nth(5n, st)];
  } else {
    const blk = al_vec_ref(blocks, b);
    const ps = xaAirBlkParams(blk);
    const insts = xaAirBlkInsts(blk);
    const st1 = [
      nth(0n, st),
      nth(1n, st),
      nth(2n, st),
      xaAirSroaBxParamF64s(ps, nth(3n, st)),
      al_or(nth(4n, st), () => xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler")),
      ((b === 0n) ? nth(5n, st) : xaAirSroaBxParamNames(ps, nth(5n, st)))
    ];
    return xaAirSroaBxScan(blocks, al_wrap((b + 1n)), nb, dk, xaAirSroaBxScanInsts(insts, 0n, al_len(insts), dk, st1), mapPut(bps, xaAirBlkName(blk), ps));
  }
}

/** Marks every variable of `ops` (block-reference arguments included) in the set `bad`. */
function xaAirSroaBxBadOps(ops, bad) {
  if ((ops === null)) {
    return bad;
  } else {
    const op = head(ops);
    const tag = (pairp(op) ? head(op) : null);
    if (al_eq(tag, sym("var"))) {
      return xaAirSroaBxBadOps(tail(ops), mapPut(bad, nth(1n, op), true));
    } else if (al_eq(tag, sym("blk-ref"))) {
      return xaAirSroaBxBadOps(xaAppendFast(nth(2n, op), tail(ops)), bad);
    } else if (al_eq(tag, sym("sw-arm"))) {
      return xaAirSroaBxBadOps(cons(nth(2n, op), tail(ops)), bad);
    } else {
      return xaAirSroaBxBadOps(tail(ops), bad);
    }
  }
}

/** Adds `n` to the dependents of `m` in `deps` (`n` stays value-only only while `m` does). */
function xaAirSroaBxDep(deps, m, n) {
  return mapPut(deps, m, cons(n, (deps.get(m) ?? null)));
}

/**
 * True when `facts` pin the identity of their value (`unique` or `young`): the verifier requires every edge into such a
 * parameter to pass a matching value, so neither the value nor what flows into it may be replaced.
 */
function xaAirSroaBxPinnedP(facts) {
  return al_or(xaAirVHasFactP(facts, "unique"), () => xaAirVHasFactP(facts, "young"));
}

/** Marks the parameters of `ps` with pinned facts in the set `bad`. */
function xaAirSroaBxPinnedParams(ps, bad) {
  if ((ps === null)) {
    return bad;
  } else if ((pairp(tail(head(ps))) &&
    pairp(tail(tail(head(ps)))) &&
    al_truthy(xaAirSroaBxPinnedP(nth(2n, head(ps)))))) {
    return xaAirSroaBxPinnedParams(tail(ps), mapPut(bad, nth(0n, head(ps)), true));
  } else {
    return xaAirSroaBxPinnedParams(tail(ps), bad);
  }
}

/**
 * Use scan over one block's instructions. `st` is `(bad . deps)`: `bad` holds the names some use may observe by
 * identity (and results with pinned facts), `deps` maps a name to the names that depend on it (alias sources on their
 * results).
 */
function xaAirSroaBxUseInsts(insts, i, n, st) {
  if ((i >= n)) {
    return st;
  } else {
    const ins = al_vec_ref(insts, i);
    const opstr = al_str(xaAirInstOp(ins));
    const args = xaAirInstArgs(ins);
    const cls = xaAirSroaBxUseClass(opstr, args);
    const d0 = xaAirSroaDst1(ins);
    const w = ((!(al_eq(cls, sym("alias")))) ? null : (al_equal(opstr, "h.refine") ? xaAirSroaVname(head(args)) : xaAirSroaVname(nth(1n, args))));
    const st1 = ((al_eq(cls, sym("value")) || al_eq(cls, sym("load"))) ? st : (al_eq(cls, sym("lane")) ? cons(xaAirSroaBxBadOps([nth(1n, args), nth(2n, args)], head(st)), tail(st)) : ((al_eq(cls, sym("alias")) && (!(d0 === null)) && (!(w === null))) ? cons(head(st), xaAirSroaBxDep(tail(st), d0, w)) : cons(xaAirSroaBxBadOps(args, head(st)), tail(st)))));
    return xaAirSroaBxUseInsts(insts, al_wrap((i + 1n)), n, (
      ((!(d0 === null)) && al_truthy(xaAirSroaBxPinnedP(xaAirInstFacts(ins))))
        ? cons(mapPut(head(st1), d0, true), tail(st1))
        : st1
    ));
  }
}

/**
 * One edge's arguments against its target's parameters `ps`: a variable argument depends on its parameter, and one
 * without a parameter is marked in `bad`.
 */
function xaAirSroaBxUseEdge(args, ps, st) {
  if ((args === null)) {
    return st;
  } else {
    const an = xaAirSroaVname(head(args));
    const rest = (pairp(ps) ? tail(ps) : null);
    if ((an === null)) {
      return xaAirSroaBxUseEdge(tail(args), rest, st);
    } else if ((!pairp(ps))) {
      return xaAirSroaBxUseEdge(tail(args), null, cons(mapPut(head(st), an, true), tail(st)));
    } else {
      return xaAirSroaBxUseEdge(tail(args), rest, cons(head(st), xaAirSroaBxDep(tail(st), nth(0n, head(ps)), an)));
    }
  }
}

/**
 * Use scan over a terminator's operands: edge arguments depend on the target parameters (`bps`), every other variable
 * operand (a `ret` or tail-call value, a branch condition) is marked in `bad`.
 */
function xaAirSroaBxUseTerm(ops, bps, st) {
  if ((ops === null)) {
    return st;
  } else {
    const op = head(ops);
    const tag = (pairp(op) ? head(op) : null);
    if (al_eq(tag, sym("var"))) {
      return xaAirSroaBxUseTerm(tail(ops), bps, cons(mapPut(head(st), nth(1n, op), true), tail(st)));
    } else if (al_eq(tag, sym("blk-ref"))) {
      return xaAirSroaBxUseTerm(tail(ops), bps, xaAirSroaBxUseEdge(nth(2n, op), (bps.get(nth(1n, op)) ?? null), st));
    } else if (al_eq(tag, sym("sw-arm"))) {
      return xaAirSroaBxUseTerm(cons(nth(2n, op), tail(ops)), bps, st);
    } else {
      return xaAirSroaBxUseTerm(tail(ops), bps, st);
    }
  }
}

/** Use scan over all blocks (parameters with pinned facts are bad). Returns `(bad . deps)`. */
function xaAirSroaBxUses(blocks, b, nb, bps, st) {
  if ((b >= nb)) {
    return st;
  } else {
    const blk = al_vec_ref(blocks, b);
    const insts = xaAirBlkInsts(blk);
    const st0 = cons(xaAirSroaBxPinnedParams(xaAirBlkParams(blk), head(st)), tail(st));
    const st1 = xaAirSroaBxUseInsts(insts, 0n, al_len(insts), st0);
    const term = xaAirBlkTerm(blk);
    return xaAirSroaBxUses(blocks, al_wrap((b + 1n)), nb, bps, ((term === null) ? st1 : xaAirSroaBxUseTerm(xaAirTermArgs(term), bps, st1)));
  }
}

/**
 * Closes `bad` under the dependencies: every dependent of a bad name is bad. `work` queues bad names whose dependents
 * are still to visit and `ns` holds the dependents of the name being visited. Linear in the dependency edges.
 */
function xaAirSroaBxClose(work, ns, bad, deps) {
  if (pairp(ns)) {
    if (bad.has(head(ns))) {
      return xaAirSroaBxClose(work, tail(ns), bad, deps);
    } else {
      return xaAirSroaBxClose(cons(head(ns), work), tail(ns), mapPut(bad, head(ns), true), deps);
    }
  } else if ((work === null)) {
    return bad;
  } else {
    return xaAirSroaBxClose(tail(work), (deps.get(head(work)) ?? null), bad, deps);
  }
}

/** The names among `ks` that `bad` holds (the seeds of the closure). */
function xaAirSroaBxSeeds(ks, bad, acc) {
  if ((ks === null)) {
    return acc;
  } else if (bad.has(head(ks))) {
    return xaAirSroaBxSeeds(tail(ks), bad, cons(head(ks), acc));
  } else {
    return xaAirSroaBxSeeds(tail(ks), bad, acc);
  }
}

/** Source of `w` through `h.check` / `h.refine` aliases (bounded walk). */
/** @param {bigint} fuel */
function xaAirSroaBxRoot(w, al, fuel) {
  const s = (al.get(w) ?? null);
  if (((s === null) || (fuel <= 0n))) {
    return w;
  } else {
    return xaAirSroaBxRoot(s, al, al_wrap((fuel - 1n)));
  }
}

/** True when `w` (or the source it aliases) is a proven `f64`. */
function xaAirSroaBxProvenP(w, ctx) {
  return (
    al_bool((!(w === null))) &&
    (
      al_bool((nth(3n, ctx)).has(w)) ||
      al_bool((nth(3n, ctx)).has(xaAirSroaBxRoot(w, nth(2n, ctx), 16n)))
    )
  );
}

/** True when the source of `w` is raw-available (`ra`, ctx index 6): reading it in any block costs no reload. */
function xaAirSroaBxRawP(w, ctx) {
  return (al_bool((!(w === null))) && al_bool((nth(6n, ctx)).has(xaAirSroaBxRoot(w, nth(2n, ctx), 16n))));
}

/**
 * Forwarding target of an unbox of `b`: `(raw . x)` when `b` resolves through aliases to a box of a raw value `x` that is
 * not itself an unbox result, `(op . w)` when that chain of boxes of unboxes ends at a value `w` the unbox can read
 * instead, or nil when `b` is no box. `hit` says a box was already passed.
 */
/** @param {bigint} fuel */
function xaAirSroaBxChase(b, ctx, hit, fuel) {
  const x = ((nth(0n, ctx)).get(xaAirSroaBxRoot(b, nth(2n, ctx), 16n)) ?? null);
  if ((x === null)) {
    if (al_truthy(hit)) {
      return cons(sym("op"), b);
    } else {
      return null;
    }
  } else if (((fuel <= 0n) || (!((nth(1n, ctx)).has(x))))) {
    return cons(sym("raw"), x);
  } else {
    return xaAirSroaBxChase(((nth(1n, ctx)).get(x) ?? null), ctx, true, al_wrap((fuel - 1n)));
  }
}

/**
 * Plans the unboxes `us`: one whose box chain ends at a raw value is replaced by that value (`subst`), one whose chain
 * ends at a raw-available boxed value reads that value instead (`uop`, unbox -> new operand name). Returns
 * `(subst . uop)`.
 */
function xaAirSroaBxPlanUb(us, ctx, subst, uop) {
  if ((us === null)) {
    return cons(subst, uop);
  } else {
    const f = xaAirSroaBxChase(((nth(1n, ctx)).get(head(us)) ?? null), ctx, null, 16n);
    return xaAirSroaBxPlanUb(tail(us), ctx, (
      (pairp(f) && al_eq(head(f), sym("raw")))
        ? mapPut(subst, head(us), [sym("var"), tail(f)])
        : subst
    ), (
      (pairp(f) && al_eq(head(f), sym("op")) && al_truthy(xaAirSroaBxRawP(tail(f), ctx)))
        ? mapPut(uop, head(us), tail(f))
        : uop
    ));
  }
}

/** Replaces each value-only box of `bs` that re-boxes the unbox of a proven, raw-available `f64` value by that value. */
function xaAirSroaBxPlanBx(bs, ctx, bad, subst) {
  if ((bs === null)) {
    return subst;
  } else {
    const w = ((nth(1n, ctx)).get(((nth(0n, ctx)).get(head(bs)) ?? null)) ?? null);
    return xaAirSroaBxPlanBx(tail(bs), ctx, bad, (
      ((!(w === null)) &&
        (!bad.has(head(bs))) &&
        al_truthy(xaAirSroaBxProvenP(w, ctx)) &&
        al_truthy(xaAirSroaBxRawP(w, ctx)))
        ? mapPut(subst, head(bs), [sym("var"), w])
        : subst
    ));
  }
}

/** Maps every name of `path` to the operand `op` in `out`. */
function xaAirSroaBxFlatPut(path, op, out) {
  if ((path === null)) {
    return out;
  } else {
    return xaAirSroaBxFlatPut(tail(path), op, mapPut(out, head(path), op));
  }
}

/**
 * Follows the substitution chain from name `k` (`path` holds the names walked) to its first operand that is not
 * substituted, or to a name `out` already resolved, and maps the whole path there (`fuel` bounds the walk).
 */
/** @param {bigint} fuel */
function xaAirSroaBxFlatOne(k, subst, out, path, fuel) {
  const op = (subst.get(k) ?? null);
  const nm = xaAirSroaVname(op);
  if (out.has(k)) {
    return xaAirSroaBxFlatPut(path, (out.get(k) ?? null), out);
  } else if (((nm === null) || (!subst.has(nm)) || (fuel <= 0n))) {
    return xaAirSroaBxFlatPut(cons(k, path), op, out);
  } else {
    return xaAirSroaBxFlatOne(nm, subst, out, cons(k, path), al_wrap((fuel - 1n)));
  }
}

/**
 * `subst` with every chain resolved to its final operand (SSA keeps the chains acyclic), so each rewrite and use count
 * reads one step however long a chain of re-boxes is. Linear in the substituted names.
 */
function xaAirSroaBxFlatten(ks, subst, out) {
  if ((ks === null)) {
    return out;
  } else {
    return xaAirSroaBxFlatten(tail(ks), subst, xaAirSroaBxFlatOne(head(ks), subst, out, null, al_len(subst)));
  }
}

/** Collects base variable names of `f64` payload loads (`l.load (type f64) base (i 3)`) in `insts` from `i`. */
function xaAirSroaBxLoadsInsts(insts, i, n, acc) {
  if ((i >= n)) {
    return acc;
  } else {
    const ins = al_vec_ref(insts, i);
    const args = xaAirInstArgs(ins);
    const bn = (
      al_eq(xaAirSroaBxUseClass(al_str(xaAirInstOp(ins)), args), sym("load"))
        ? xaAirSroaVname(nth(1n, args))
        : null
    );
    return xaAirSroaBxLoadsInsts(insts, al_wrap((i + 1n)), n, ((bn === null) ? acc : cons(bn, acc)));
  }
}

/** Collects base variable names of all `f64` payload loads across `blocks` from `b` to `nb`. */
function xaAirSroaBxLoads(blocks, b, nb, acc) {
  if ((b >= nb)) {
    return acc;
  } else {
    const insts = xaAirBlkInsts(al_vec_ref(blocks, b));
    return xaAirSroaBxLoads(blocks, al_wrap((b + 1n)), nb, xaAirSroaBxLoadsInsts(insts, 0n, al_len(insts), acc));
  }
}

/**
 * True when verifier kind/tag facts `(kf, tf)` permit an 8-byte `f64` payload load at tagged offset 3 on a `val` base,
 * matching `xa-air-v-offset-window` and `xa-air-v-check-const-offset`.
 */
function xaAirSroaBxWinOkP(kf, tf) {
  if ((kf === null)) {
    return true;
  } else {
    const ki = xaAirKindInfo(tail(kf));
    if ((ki === null)) {
      return true;
    } else {
      const tg = ((tf === null) ? null : tail(tf));
      return (
        (al_bool((!numberp(tg))) || al_bool((tg === nth(1n, ki)))) &&
        (
          al_bool((nth(2n, ki) <= 3n)) &&
          (al_bool((!(nth(4n, ki) === null))) || al_bool((11n <= al_wrap((nth(3n, ki) + 8n)))))
        )
      );
    }
  }
}

/**
 * Walks `cur`'s `h.refine` chain under flattened substitution `subst` (up to 64 steps, cycle-guarded), matching
 * `xa-air-v-chain-get-fact-loop` for both `"kind"` (`kf`) and `"tag"` (`tf`), and recording every substituted box name
 * crossed in `crossed` (deepest first). Returns `(kf tf crossed)`.
 */
function xaAirSroaBxWalk(cur, vt, blocks, subst, kf, tf, crossed, vis, steps) {
  if (((cur === null) || (steps >= 64n) || al_truthy(xaSbHasP(cur, vis)))) {
    return [kf, tf, crossed];
  } else {
    const vf = xaAirVValFacts(cur, vt);
    const kf1 = ((kf === null) ? xaAirVGetFact(vf, "kind") : kf);
    const tf1 = ((tf === null) ? xaAirVGetFact(vf, "tag") : tf);
    if (((!(kf1 === null)) && (!(tf1 === null)))) {
      return [kf1, tf1, crossed];
    } else {
      const ri = xaAirVRefineInfo(cur, vt, blocks);
      if ((ri === null)) {
        const ve = ((kf1 === null) ? xaAirVValEntry(cur, vt) : null);
        return [
          (((!(ve === null)) && al_equal(al_str(nth(5n, ve)), "h.f64.box")) ? cons(true, "f64") : kf1),
          tf1,
          crossed
        ];
      } else {
        const rf = tail(ri);
        const rfs = ((rf === null) ? null : [rf]);
        const kf2 = (((kf1 === null) && (!(rfs === null))) ? xaAirVGetFact(rfs, "kind") : kf1);
        const tf2 = (((tf1 === null) && (!(rfs === null))) ? xaAirVGetFact(rfs, "tag") : tf1);
        if (((!(kf2 === null)) && (!(tf2 === null)))) {
          return [kf2, tf2, crossed];
        } else {
          const p = head(ri);
          const hit = (al_bool((!(p === null))) && al_bool(subst.has(p)));
          const nxt = (al_truthy(hit) ? xaAirSroaVname((subst.get(p) ?? null)) : p);
          const cr1 = (al_truthy(hit) ? cons(p, crossed) : crossed);
          return xaAirSroaBxWalk(nxt, vt, blocks, subst, kf2, tf2, cr1, xaSbPut(cur, true, vis), al_wrap((steps + 1n)));
        }
      }
    }
  }
}

/**
 * Checks every payload load base in `lds` under flattened `subst`; drops the deepest crossed box from `subst0` for each
 * load whose rewritten offset window fails. Returns `(subst0 . changed-p)`.
 */
function xaAirSroaBxCheckLoads(lds, vt, blocks, subst, subst0, chg) {
  if ((lds === null)) {
    return cons(subst0, chg);
  } else {
    const bn = head(lds);
    const hit = al_bool(subst.has(bn));
    const cur = (al_truthy(hit) ? xaAirSroaVname((subst.get(bn) ?? null)) : bn);
    const cr0 = (al_truthy(hit) ? [bn] : null);
    const res = xaAirSroaBxWalk(cur, vt, blocks, subst, null, null, cr0, new Map(), 0n);
    const cr = nth(2n, res);
    if ((pairp(cr) && (!(al_truthy(xaAirSroaBxWinOkP(nth(0n, res), nth(1n, res))))))) {
      return xaAirSroaBxCheckLoads(tail(lds), vt, blocks, subst, mapDel(subst0, head(cr)), true);
    } else {
      return xaAirSroaBxCheckLoads(tail(lds), vt, blocks, subst, subst0, chg);
    }
  }
}

/**
 * Iteratively flattens `subst0` and drops any box forwarding whose rewritten payload-load offset window breaks
 * `xa-air-v-check-const-offset`, until every payload load verifies or no offending box substitution remains.
 */
function xaAirSroaBxPruneLoop(lds, vt, blocks, subst0) {
  const subst = xaAirSroaBxFlatten(mapKeys(subst0), subst0, new Map());
  const chk = xaAirSroaBxCheckLoads(lds, vt, blocks, subst, subst0, null);
  if (al_truthy(tail(chk))) {
    return xaAirSroaBxPruneLoop(lds, vt, blocks, head(chk));
  } else {
    return subst;
  }
}

/**
 * Flattens `subst0` and prunes box forwardings that would violate a payload load's verifier offset window (including
 * through `h.refine` chains). Functions without `f64` payload loads skip the walk and return the flattened plan directly.
 */
function xaAirSroaBxPruneLoads(blocks, nb, vt, subst0) {
  if (((al_len(subst0) === 0n) || (!mapp(vt)))) {
    return xaAirSroaBxFlatten(mapKeys(subst0), subst0, new Map());
  } else {
    const lds = xaAirSroaBxLoads(blocks, 0n, nb, null);
    if ((lds === null)) {
      return xaAirSroaBxFlatten(mapKeys(subst0), subst0, new Map());
    } else {
      return xaAirSroaBxPruneLoop(lds, vt, blocks, subst0);
    }
  }
}

/** Remaining use count of `nm` in `cnt` (0 when absent). */
function xaAirSroaBxNuse(nm, cnt) {
  const c = (cnt.get(nm) ?? null);
  if ((c === null)) {
    return 0n;
  } else {
    return c;
  }
}

/** Adds one use to `cnt` for the substituted name of each variable of `ops` (block-reference arguments included). */
function xaAirSroaBxCountOps(ops, subst, cnt) {
  if ((ops === null)) {
    return cnt;
  } else {
    const op = head(ops);
    const tag = (pairp(op) ? head(op) : null);
    if (al_eq(tag, sym("var"))) {
      const nm = xaAirSroaVname(xaAirSroaResolve(op, subst, 64n));
      return xaAirSroaBxCountOps(tail(ops), subst, ((nm === null) ? cnt : mapPut(cnt, nm, al_wrap((xaAirSroaBxNuse(nm, cnt) + 1n)))));
    } else if (al_eq(tag, sym("blk-ref"))) {
      return xaAirSroaBxCountOps(xaAppendFast(nth(2n, op), tail(ops)), subst, cnt);
    } else if (al_eq(tag, sym("sw-arm"))) {
      return xaAirSroaBxCountOps(cons(nth(2n, op), tail(ops)), subst, cnt);
    } else {
      return xaAirSroaBxCountOps(tail(ops), subst, cnt);
    }
  }
}

/**
 * Operands an instruction reads after the rewrite (before substitution): a re-targeted unbox (`uop`, ctx index 5)
 * reads its new operand.
 */
function xaAirSroaBxInstArgs(ins, d0, ctx) {
  const w = ((d0 === null) ? null : ((nth(5n, ctx)).get(d0) ?? null));
  if ((w === null)) {
    return xaAirInstArgs(ins);
  } else {
    return [[sym("var"), w]];
  }
}

/** Use counts after substitution over one block's surviving instructions (`dd` holds the deleted results). */
function xaAirSroaBxCountInsts(insts, i, n, ctx, subst, dd, cnt) {
  if ((i >= n)) {
    return cnt;
  } else {
    const ins = al_vec_ref(insts, i);
    const d0 = xaAirSroaDst1(ins);
    return xaAirSroaBxCountInsts(insts, al_wrap((i + 1n)), n, ctx, subst, dd, (
      ((!(d0 === null)) && dd.has(d0))
        ? cnt
        : xaAirSroaBxCountOps(xaAirSroaBxInstArgs(ins, d0, ctx), subst, cnt)
    ));
  }
}

/** Use counts after substitution over all blocks, terminators included. */
function xaAirSroaBxCount(blocks, b, nb, ctx, subst, dd, cnt) {
  if ((b >= nb)) {
    return cnt;
  } else {
    const blk = al_vec_ref(blocks, b);
    const insts = xaAirBlkInsts(blk);
    const c1 = xaAirSroaBxCountInsts(insts, 0n, al_len(insts), ctx, subst, dd, cnt);
    const term = xaAirBlkTerm(blk);
    return xaAirSroaBxCount(blocks, al_wrap((b + 1n)), nb, ctx, subst, dd, ((term === null) ? c1 : xaAirSroaBxCountOps(xaAirTermArgs(term), subst, c1)));
  }
}

/** Substituted operand name of a box or unbox `nm` after the rewrite. */
function xaAirSroaBxSrc(nm, ctx, subst) {
  const s = ((nth(0n, ctx)).has(nm) ? ((nth(0n, ctx)).get(nm) ?? null) : ((nth(5n, ctx)).has(nm) ? ((nth(5n, ctx)).get(nm) ?? null) : ((nth(1n, ctx)).get(nm) ?? null)));
  if ((s === null)) {
    return null;
  } else {
    return xaAirSroaVname(xaAirSroaResolve([sym("var"), s], subst, 64n));
  }
}

/** True when `nm` is a box, or an unbox of a proven `f64` value (it cannot trap), that is not yet deleted. */
function xaAirSroaBxDeletableP(nm, ctx, subst, dd) {
  return (
    (!(nm === null))
      ? (
        (!dd.has(nm))
          ? (
            (nth(0n, ctx)).has(nm)
              ? true
              : ((nth(1n, ctx)).has(nm) ? xaAirSroaBxProvenP(xaAirSroaBxSrc(nm, ctx, subst), ctx) : null)
          )
          : null
      )
      : null
  );
}

/** The names among `ks` that are deletable and have no uses left in `cnt`. */
function xaAirSroaBxDeadSeeds(ks, ctx, subst, dd, cnt, acc) {
  if ((ks === null)) {
    return acc;
  } else if (((xaAirSroaBxNuse(head(ks), cnt) === 0n) &&
    al_truthy(xaAirSroaBxDeletableP(head(ks), ctx, subst, dd)))) {
    return xaAirSroaBxDeadSeeds(tail(ks), ctx, subst, dd, cnt, cons(head(ks), acc));
  } else {
    return xaAirSroaBxDeadSeeds(tail(ks), ctx, subst, dd, cnt, acc);
  }
}

/**
 * Deletes the dead boxes and unboxes queued in `work`, releasing one use of each operand and queueing an operand that
 * is left deletable and unused. Returns the deleted set.
 */
function xaAirSroaBxDead(work, ctx, subst, dd, cnt) {
  if ((work === null)) {
    return dd;
  } else if (dd.has(head(work))) {
    return xaAirSroaBxDead(tail(work), ctx, subst, dd, cnt);
  } else {
    const nm = head(work);
    const dd1 = mapPut(dd, nm, true);
    const s = xaAirSroaBxSrc(nm, ctx, subst);
    const c1 = ((s === null) ? 0n : al_wrap((xaAirSroaBxNuse(s, cnt) - 1n)));
    return xaAirSroaBxDead((
      ((c1 === 0n) && (!(s === null)) && al_truthy(xaAirSroaBxDeletableP(s, ctx, subst, dd1)))
        ? cons(s, tail(work))
        : tail(work)
    ), ctx, subst, dd1, ((s === null) ? cnt : mapPut(cnt, s, ((c1 < 0n) ? 0n : c1))));
  }
}

/** The deleted set: every substituted name, then the boxes and unboxes left without uses. */
function xaAirSroaBxDels(blocks, nb, ctx, subst) {
  const del0 = xaAirSroaBxFlatPut(mapKeys(subst), true, new Map());
  const cnt = xaAirSroaBxCount(blocks, 0n, nb, ctx, subst, del0, new Map());
  const ks = xaAppendFast(mapKeys(nth(0n, ctx)), mapKeys(nth(1n, ctx)));
  return xaAirSroaBxDead(xaAirSroaBxDeadSeeds(ks, ctx, subst, del0, cnt, null), ctx, subst, del0, cnt);
}

/**
 * Rewrites one block's instructions: deleted results are dropped, every operand is substituted under the plan `tb`
 * (`xa-air-sroa-subst-ops`), and a re-targeted unbox reads its new operand without the `k0` attribute of the old one.
 */
function xaAirSroaBxRwInsts(insts, i, n, ctx, tb, dd, acc) {
  if ((i >= n)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const ins = al_vec_ref(insts, i);
    const d0 = xaAirSroaDst1(ins);
    const re = (al_bool((!(d0 === null))) && al_bool((nth(5n, ctx)).has(d0)));
    return xaAirSroaBxRwInsts(insts, al_wrap((i + 1n)), n, ctx, tb, dd, (
      ((!(d0 === null)) && dd.has(d0))
        ? acc
        : cons(
          xaAirMkInst(
            xaAirInstDsts(ins),
            xaAirInstOp(ins),
            xaAirSroaSubstOps(xaAirSroaBxInstArgs(ins, d0, ctx), tb, null),
            xaAirInstFacts(ins),
            xaAirInstSrc(ins),
            (al_truthy(re) ? xaAirOptAttrsDel(xaAirInstAttrs(ins), "k0") : xaAirInstAttrs(ins))
          ),
          acc
        )
    ));
  }
}

/** Rewrites every block under the plan `tb`. */
function xaAirSroaBxRwBlocks(blocks, b, nb, ctx, tb, dd, acc) {
  if ((b >= nb)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const blk = al_vec_ref(blocks, b);
    const insts = xaAirBlkInsts(blk);
    const term = xaAirBlkTerm(blk);
    const nterm = (
      (term === null)
        ? term
        : xaAirMkTerm(
          xaAirTermOp(term),
          xaAirSroaSubstOps(xaAirTermArgs(term), tb, null),
          xaAirTermSrc(term),
          xaAirTermAttrs(term)
        )
    );
    return xaAirSroaBxRwBlocks(blocks, al_wrap((b + 1n)), nb, ctx, tb, dd, cons(
      xaAirMkBlk(
        xaAirBlkId(blk),
        xaAirBlkName(blk),
        xaAirBlkParams(blk),
        xaAirSroaBxRwInsts(insts, 0n, al_len(insts), ctx, tb, dd, null),
        nterm,
        xaAirBlkAttrs(blk)
      ),
      acc
    ));
  }
}

/**
 * Plans and applies the forwarding to a function whose scan `sc` found boxes and no region; `ctx` is
 * `(bx ub al fs bps uop ra)`, `fs` also holding each reachable join or loop parameter every reachable edge feeds a
 * proven `f64` (xa-air-opt-edge-fed-params). Prunes any box forwarding whose rewritten `f64` payload load (including
 * through `h.refine` chains) would break `xa-air-v-check-const-offset`. Returns `fn` itself when nothing changes.
 */
function xaAirSroaBxApply(fn, blocks, nb, sc) {
  const us = xaAirSroaBxUses(blocks, 0n, nb, nth(5n, sc), cons(new Map(), new Map()));
  const bad = xaAirSroaBxClose(xaAirSroaBxSeeds(mapKeys(tail(us)), head(us), null), null, head(us), tail(us));
  const fs = xaAirOptEdgeFedParams(blocks, nb, nth(5n, sc), nth(3n, sc));
  const ctx0 = [nth(0n, sc), nth(1n, sc), nth(2n, sc), fs, nth(5n, sc), new Map(), nth(6n, sc)];
  const pu = xaAirSroaBxPlanUb(mapKeys(nth(1n, sc)), ctx0, new Map(), new Map());
  const ctx = [nth(0n, sc), nth(1n, sc), nth(2n, sc), fs, nth(5n, sc), tail(pu), nth(6n, sc)];
  const subst0 = xaAirSroaBxPlanBx(mapKeys(nth(0n, sc)), ctx, bad, head(pu));
  const subst = xaAirSroaBxPruneLoads(blocks, nb, xaAirFnValtbl(fn), subst0);
  const dd = xaAirSroaBxDels(blocks, nb, ctx, subst);
  if (((al_len(dd) === 0n) && (al_len(tail(pu)) === 0n))) {
    return fn;
  } else {
    return xaAirOptRebuildFn(
      fn,
      xaAirSroaBxRwBlocks(blocks, 0n, nb, ctx, [new Map(), subst, new Map(), new Map(), new Map(), null], dd, null)
    );
  }
}

/** True when an instruction of `insts` from `i` is an `h.f64.box`. */
function xaAirSroaBxHasBoxInsts(insts, i, n) {
  if ((i >= n)) {
    return null;
  } else if (al_equal(al_str(xaAirInstOp(al_vec_ref(insts, i))), "h.f64.box")) {
    return true;
  } else {
    return xaAirSroaBxHasBoxInsts(insts, al_wrap((i + 1n)), n);
  }
}

/** True when a block of `blocks` from `b` holds an `h.f64.box` (the allocation-free gate in front of the scan). */
function xaAirSroaBxHasBoxP(blocks, b, nb) {
  if ((b >= nb)) {
    return null;
  } else if (al_truthy((() => {
    const insts = xaAirBlkInsts(al_vec_ref(blocks, b));
    return xaAirSroaBxHasBoxInsts(insts, 0n, al_len(insts));
  })())) {
    return true;
  } else {
    return xaAirSroaBxHasBoxP(blocks, al_wrap((b + 1n)), nb);
  }
}

/**
 * Raw `f64` operand an instruction triple from `i` boxes with H-to-L's own inline sequence (`l.alloc (i 16) (i 4312)`,
 * the payload stored at offset 8, `l.tag` 5, as a raw-struct field read emits it) when the pointer has no other use,
 * or nil.
 */
/** @param {bigint} i @param {bigint} n */
function xaAirSroaBxRawBoxOp(insts, i, n, uses) {
  if ((al_wrap((i + 2n)) >= n)) {
    return null;
  } else {
    const a = al_vec_ref(insts, i);
    const s = al_vec_ref(insts, al_wrap((i + 1n)));
    const t2 = al_vec_ref(insts, al_wrap((i + 2n)));
    const aa = xaAirInstArgs(a);
    const sa = xaAirInstArgs(s);
    const ta = xaAirInstArgs(t2);
    const p = xaAirSroaDst1(a);
    if (((!(p === null)) &&
      al_equal(al_str(xaAirInstOp(a)), "l.alloc") &&
      al_equal(xaAirSroaImmInt(nth(0n, aa)), 16n) &&
      al_equal(xaAirSroaImmInt(nth(1n, aa)), 4312n) &&
      (xaAirIpaGetCnt(uses, p) === 2n) &&
      al_equal(al_str(xaAirInstOp(s)), "l.store") &&
      (xaListLen(sa) === 4n) &&
      al_equal(xaAirSroaImmType(nth(0n, sa)), "f64") &&
      al_equal(xaAirSroaVname(nth(1n, sa)), p) &&
      al_equal(xaAirSroaImmInt(nth(2n, sa)), 8n) &&
      al_equal(al_str(xaAirInstOp(t2)), "l.tag") &&
      (!(xaAirSroaDst1(t2) === null)) &&
      (xaListLen(ta) === 2n) &&
      al_equal(xaAirSroaVname(nth(0n, ta)), p) &&
      al_equal(xaAirSroaImmInt(nth(1n, ta)), 5n))) {
      return nth(3n, sa);
    } else {
      return null;
    }
  }
}

/**
 * Instructions of one block from `i` with every inline raw box triple folded into one `h.f64.box`. Returns
 * `(insts-rev . changed)`.
 */
/** @param {bigint} i @param {bigint} n */
function xaAirSroaBxCanonInsts(insts, i, n, uses, acc, chg) {
  if ((i >= n)) {
    return cons(acc, chg);
  } else {
    const x = xaAirSroaBxRawBoxOp(insts, i, n, uses);
    if ((x === null)) {
      return xaAirSroaBxCanonInsts(insts, al_wrap((i + 1n)), n, uses, cons(al_vec_ref(insts, i), acc), chg);
    } else {
      const t2 = al_vec_ref(insts, al_wrap((i + 2n)));
      return xaAirSroaBxCanonInsts(insts, al_wrap((i + 3n)), n, uses, cons(
        xaAirMkInst(xaAirInstDsts(t2), "h.f64.box", [x], [["kind", "f64"]], xaAirInstSrc(t2), null),
        acc
      ), true);
    }
  }
}

/** Blocks from `b` with their inline raw `f64` boxes folded (`xa-air-sroa-bx-canon-insts`), or nil when none folds. */
/** @param {bigint} b @param {bigint} nb */
function xaAirSroaBxCanonBlks(blocks, b, nb, uses, acc, chg) {
  if ((b >= nb)) {
    if (al_truthy(chg)) {
      return xaAirListToVec(reverse(acc));
    } else {
      return null;
    }
  } else {
    const blk = al_vec_ref(blocks, b);
    const insts = xaAirBlkInsts(blk);
    const r = xaAirSroaBxCanonInsts(insts, 0n, al_len(insts), uses, null, null);
    return xaAirSroaBxCanonBlks(blocks, al_wrap((b + 1n)), nb, uses, cons(
      (
        al_truthy(tail(r))
          ? xaAirMkBlk(
            xaAirBlkId(blk),
            xaAirBlkName(blk),
            xaAirBlkParams(blk),
            xaAirListToVec(reverse(head(r))),
            xaAirBlkTerm(blk),
            xaAirBlkAttrs(blk)
          )
          : blk
      ),
      acc
    ), (al_truthy(chg) ? chg : tail(r)));
  }
}

/** `fn` with the inline raw `f64` boxes of its field reads written as `h.f64.box`, so forwarding can drop them. */
function xaAirSroaBxCanon(fn) {
  const blocks = xaAirFnBlocks(fn);
  const nb = al_len(blocks);
  const r = xaAirSroaBxCanonBlks(blocks, 0n, nb, xaAirOptCountUsesBlks(blocks, 0n, nb, new Map()), null, null);
  if ((r === null)) {
    return fn;
  } else {
    return xaAirOptRebuildFn(fn, r);
  }
}

/**
 * f64 box forwarding over one function, with module data kinds `dk` (label -> kind, or nil), after folding its inline
 * raw `f64` boxes into `h.f64.box` (`xa-air-sroa-bx-canon`). Returns `fn0` itself when it has no box, has a catch or
 * arena region or a handler block, or nothing changes.
 */
function xaAirSroaBxFn(fn0, dk) {
  const fn = xaAirSroaBxCanon(fn0);
  const blocks = xaAirFnBlocks(fn);
  const nb = al_len(blocks);
  if ((!(al_truthy(xaAirSroaBxHasBoxP(blocks, 0n, nb))))) {
    return fn0;
  } else {
    const sc = xaAirSroaBxScan(blocks, 0n, nb, dk, [new Map(), new Map(), new Map(), new Map(), null, new Map()], new Map());
    if (((al_len(nth(0n, sc)) === 0n) || al_truthy(nth(4n, sc)))) {
      return fn0;
    } else {
      return xaAirSroaBxApply(fn, blocks, nb, sc);
    }
  }
}

/**
 * Self-test IR fixture part 1: looping HOF called with a capturing lambda (specialized), a zero-capture
 * function (specialized), a non-`loop-opt` caller (untouched), and a wrong-arity HOF (untouched).
 */
function xaAirIpaStSrcA() {
  const lo = "    (attrs (effects read write alloc move hp trap div) loop-opt)\n";
  const nolo = "    (attrs (effects read write alloc move hp trap div))\n";
  return ("  (func hof_loop ((f val) (n i64) (acc val)) -> (val)\n" + lo + "    (block entry ((f val) (n i64) (acc val))\n      (jump hd f (i 0) acc))\n" + "    (block hd ((fp val) (i i64) (a val))\n      (attrs loop-header)\n" + "      (= (c b1) (l.lt i n))\n      (br c bd ex))\n" + "    (block bd ()\n      (= (iv val) (l.fix.word i))\n" + "      (= (r val) (call.rt (sym rt_b_funcall) fp a iv))\n" + "      (= (i1 i64) (l.add i (i 1)))\n      (jump hd fp i1 r))\n" + "    (block ex ()\n      (ret a)))\n" + "  (func hof_bad_arity ((f val) (a val)) -> (val)\n" + lo + "    (block entry ((f val) (a val))\n      (= (r val) (call.rt (sym rt_b_funcall) f a a))\n      (ret r)))\n" + "  (func lam_cap ((a val) (x val)) -> (val)\n    (attrs (effects read trap))\n" + "    (block entry ((a val) (x val))\n      (= (s val) (l.clo.self))\n" + "      (= (k val) (l.load (type val) s (i 36)))\n      (= (m val) (h.fx.mul x k))\n" + "      (= (y val) (h.fx.add a m))\n      (ret y)))\n" + "  (func fn_add ((a val) (x val)) -> (val)\n    (attrs (effects trap))\n" + "    (block entry ((a val) (x val))\n      (= (y val) (h.fx.add a x))\n      (ret y)))\n" + "  (func fn_one ((a val)) -> (val)\n    (attrs (effects trap))\n" + "    (block entry ((a val))\n      (ret a)))\n" + "  (func call_hof_cap ((n i64) (k val)) -> (val)\n" + lo + "    (block entry ((n i64) (k val))\n      (= (c val) (h.clo.new (sym lam_cap) k))\n" + "      (= (z val) (h.const (i 0)))\n      (tailcall (sym hof_loop) c n z)))\n" + "  (func call_hof_fn ((n i64)) -> (val)\n" + lo + "    (block entry ((n i64))\n      (= (c val) (h.clo.new (sym fn_add)))\n" + "      (= (z val) (h.const (i 0)))\n      (= (r val) (call (sym hof_loop) c n z))\n      (ret r)))\n" + "  (func call_hof_noattr ((n i64)) -> (val)\n" + nolo + "    (block entry ((n i64))\n      (= (c val) (h.clo.new (sym fn_add)))\n" + "      (= (z val) (h.const (i 0)))\n      (= (r val) (call (sym hof_loop) c n z))\n      (ret r)))\n" + "  (func call_hof_arity ((a val)) -> (val)\n" + lo + "    (block entry ((a val))\n      (= (c val) (h.clo.new (sym fn_one)))\n" + "      (= (r val) (call (sym hof_bad_arity) c a))\n      (ret r)))\n");
}

/**
 * Self-test IR fixture part 2: cyclic fresh-aggregate returners (raw-i64-struct and pair), a mixed-shape
 * returner (kept), a `-O2` loop consumer (0 alloc after SROA), an escaping caller (kept), and non-`loop-opt` (kept).
 */
function xaAirIpaStSrcB() {
  const lo = "    (attrs (effects read write alloc move hp trap div) loop-opt)\n";
  const nolo = "    (attrs (effects read write alloc move hp trap div))\n";
  return ("  (func mk_pt_loop ((a i64) (b i64)) -> (val)\n" + lo + "    (block entry ((a i64) (b i64))\n      (jump lp a b (i 2)))\n" + "    (block lp ((x i64) (y i64) (k i64))\n      (attrs loop-header)\n" + "      (= (z b1) (l.eq k (i 0)))\n      (br z dn bd))\n" + "    (block bd ()\n      (= (x1 i64) (l.add x (i 1)))\n      (= (y1 i64) (l.add y (i 2)))\n" + "      (= (k1 i64) (l.sub k (i 1)))\n      (jump lp x1 y1 k1))\n" + "    (block dn ()\n      (= (s val) (h.const (sym __struct_pt)))\n" + "      (= (p ptr) (l.alloc (i 32) (i 8344)))\n      (l.store (type val) p (i 8) s)\n" + "      (l.store (type i64) p (i 16) x)\n      (l.store (type i64) p (i 24) y)\n" + "      (= (r val) (l.tag p (i 5)))\n      (ret r)))\n" + "  (func mk_pair_loop ((a val) (b val)) -> (val)\n" + lo + "    (block entry ((a val) (b val))\n      (jump lp a b (i 1)))\n" + "    (block lp ((x val) (y val) (k i64))\n      (attrs loop-header)\n" + "      (= (z b1) (l.eq k (i 0)))\n      (br z dn bd))\n" + "    (block bd ()\n      (= (k1 i64) (l.sub k (i 1)))\n      (jump lp y x k1))\n" + "    (block dn ()\n      (= (c val) (h.cons x y))\n      (ret c)))\n" + "  (func mk_mixed ((f b1) (a val) (b val)) -> (val)\n" + lo + "    (block entry ((f b1) (a val) (b val))\n      (br f t1 t2))\n" + "    (block t1 ()\n      (= (c val) (h.cons a b))\n      (ret c))\n" + "    (block t2 ()\n      (= (v val) (h.vec.new a b))\n      (ret v)))\n" + "  (func use_pt ((a i64) (b i64)) -> (val)\n" + lo + "    (block entry ((a i64) (b i64))\n      (= (r val) (call (sym mk_pt_loop) a b))\n" + "      (= (x i64) (l.load (type i64) r (i 11)))\n      (= (y i64) (l.load (type i64) r (i 19)))\n" + "      (= (z i64) (l.add x y))\n      (= (zv val) (l.fix.word z))\n      (ret zv)))\n" + "  (func use_pair ((a val) (b val)) -> (val)\n" + lo + "    (block entry ((a val) (b val))\n      (= (r val) (call (sym mk_pair_loop) a b))\n" + "      (= (x val) (h.car r))\n      (ret x)))\n" + "  (func use_pt_esc ((a i64) (b i64)) -> (val)\n" + lo + "    (block entry ((a i64) (b i64))\n      (= (r val) (call (sym mk_pt_loop) a b))\n      (ret r)))\n" + "  (func use_pt_noattr ((a i64) (b i64)) -> (val)\n" + nolo + "    (block entry ((a i64) (b i64))\n      (= (r val) (call (sym mk_pt_loop) a b))\n" + "      (= (x i64) (l.load (type i64) r (i 11)))\n      (= (xv val) (l.fix.word x))\n      (ret xv)))\n" + "  (func use_mixed ((f b1) (a val) (b val)) -> (val)\n" + lo + "    (block entry ((f b1) (a val) (b val))\n      (= (r val) (call (sym mk_mixed) f a b))\n      (ret r))))\n");
}

/**
 * Runs the IPA self-test: checks HOF specialization, return-value SROA, gating, arity safety, `ipa-owner`,
 * mode-attr propagation (`no-loop-vec`, `acr-preempt`), `bmask` stripping, and AIR verifier, then the return-slot
 * fixtures (`xa-air-ipa-ret-selftest`). Returns nil on success or a list of failing check names.
 */
function xaAirIpaSelftest() {
  const pr = xaAirParseStr(("(air-module st_ipa\n" + (xaAirIpaStSrcA() + xaAirIpaStSrcB())));
  if (al_truthy(xaAirErrP(pr))) {
    return [("ipa-parse: " + al_str(tail(pr)))];
  } else {
    const m0 = tail(pr);
    const f1 = xaAirIpaSpecHof(xaAirModFuncs(m0), new Map());
    const f2 = xaAirIpaRetSroa(f1, new Map());
    const f3 = xaAirSroaStMap(f2, null);
    const m = xaAirMkMod(xaAirModName(m0), xaAirModData(m0), f3, xaAirModAttrs(m0));
    const v0 = xaAirVerifyMod(m0);
    const v1 = xaAirVerifyMod(m);
    const h1 = xaAirOptLicmStFindFn(m, "__ipa_hof_1");
    const l0 = xaAirOptLicmStFindFn(m, "__ipa_lam_0");
    const r0 = xaAirOptLicmStFindFn(m, "__ipa_ret_0");
    const ma = xaAirIpaCloneAttrs(["entry"], ["loop-opt", "no-loop-vec", "acr-preempt"], "orig_fn");
    const bm = xaAirIpaDropBmask([["bmask", 3n], ["pure", true]], null);
    return xaAirOptLicmStFails(
      [
        xaAirOptLicmStCheck(al_bool((!(head(v0) === null))), "ipa-fixture-verify"),
        xaAirOptLicmStCheck(al_bool((!(head(v1) === null))), "ipa-out-verify"),
        xaAirOptLicmStCheck(
          al_bool((xaAirSroaStN(m, "call_hof_cap", "h.clo.new") === 0n)),
          "ipa-hof-cap-clo-gone"
        ),
        xaAirOptLicmStCheck(
          al_bool((xaAirSroaStN(m, "call_hof_fn", "h.clo.new") === 0n)),
          "ipa-hof-fn-clo-gone"
        ),
        xaAirOptLicmStCheck(
          al_bool((xaAirSroaStN(m, "__ipa_hof_1", "call.rt") === 0n)),
          "ipa-hof-spec1-direct"
        ),
        xaAirOptLicmStCheck(
          al_bool((xaAirSroaStN(m, "__ipa_hof_2", "call.rt") === 0n)),
          "ipa-hof-spec2-direct"
        ),
        xaAirOptLicmStCheck(
          al_bool((xaAirSroaStN(m, "call_hof_noattr", "h.clo.new") === 1n)),
          "ipa-hof-noattr-kept"
        ),
        xaAirOptLicmStCheck(
          al_bool((xaAirSroaStN(m, "call_hof_arity", "h.clo.new") === 1n)),
          "ipa-hof-wrong-arity-kept"
        ),
        xaAirOptLicmStCheck(
          (
            al_bool((xaAirSroaStN(m, "use_pt", "l.alloc") === 0n)) &&
            al_bool((xaAirSroaStN(m, "__ipa_ret_0", "l.alloc") === 0n))
          ),
          "ipa-ret-pt-zero-alloc"
        ),
        xaAirOptLicmStCheck(
          (
            al_bool((xaAirSroaStN(m, "use_pair", "h.cons") === 0n)) &&
            al_bool((xaAirSroaStN(m, "__ipa_ret_1", "h.cons") === 0n))
          ),
          "ipa-ret-pair-zero-alloc"
        ),
        xaAirOptLicmStCheck(
          al_bool((xaAirSroaStN(m, "use_pt_esc", "l.alloc") === 0n)),
          "ipa-ret-esc-not-rewritten"
        ),
        xaAirOptLicmStCheck(
          al_eq(xaAirOptLicmStFindFn(m, "use_pt_noattr"), xaAirOptLicmStFindFn(m0, "use_pt_noattr")),
          "ipa-ret-noattr-untouched"
        ),
        xaAirOptLicmStCheck(
          al_bool((xaAirOptLicmStFindFn(m, "__ipa_ret_2") === null)),
          "ipa-ret-mixed-not-cloned"
        ),
        xaAirOptLicmStCheck(
          (
            al_bool((!(h1 === null))) &&
            (
              al_equal(xaAirVGetAttr(xaAirFnAttrs(h1), "ipa-owner"), cons(true, "hof_loop")) &&
              (
                al_bool((!(l0 === null))) &&
                (
                  al_equal(xaAirVGetAttr(xaAirFnAttrs(l0), "ipa-owner"), cons(true, "lam_cap")) &&
                  (
                    al_bool((!(r0 === null))) &&
                    al_equal(xaAirVGetAttr(xaAirFnAttrs(r0), "ipa-owner"), cons(true, "mk_pt_loop"))
                  )
                )
              )
            )
          ),
          "ipa-owner-attrs"
        ),
        xaAirOptLicmStCheck(
          (
            al_truthy(xaAirOptLicmTagP(ma, "loop-opt"))
              ? (
                al_truthy(xaAirOptLicmTagP(ma, "no-loop-vec"))
                  ? (
                    al_truthy(xaAirOptLicmTagP(ma, "acr-preempt"))
                      ? (
                        al_bool((!(al_truthy(xaAirOptLicmTagP(ma, "entry"))))) &&
                        al_equal(xaAirVGetAttr(ma, "ipa-owner"), cons(true, "orig_fn"))
                      )
                      : null
                  )
                  : null
              )
              : null
          ),
          "ipa-clone-mode-attrs"
        ),
        xaAirOptLicmStCheck(
          (
            al_bool((xaAirVGetAttr(bm, "bmask") === null)) &&
            al_bool((!(xaAirVGetAttr(bm, "pure") === null)))
          ),
          "ipa-drop-bmask"
        )
      ],
      xaAirIpaRetSelftest()
    );
  }
}

/**
 * Blocks of `rpo` (in order) passing the cheap tests both sandbox peelings (try-split-loop / -hdr) require: non-entry,
 * `sb == nil` entry state, >= 2 non-handler preds mixing `sb` states (pred-sb-mix), <= 8 insts ending in `br`. Both
 * skip every other block, so walking only these finds the same first match without per-block name-clash scans.
 */
function xaAirOptLSbposSplitCands(rpo, blocks, preds, inM, outM, blkidx, info, acc) {
  if ((rpo === null)) {
    return reverse(acc);
  } else {
    const b = head(rpo);
    const st = (inM.get(b) ?? null);
    const ps = (preds.get(b) ?? null);
    const blk = al_vec_ref(blocks, b);
    const term = xaAirBlkTerm(blk);
    const ok = (
      al_bool((!(b === 0n))) &&
      (
        al_bool((!(st === null))) &&
        (
          al_bool((!(al_truthy(nth(0n, st))))) &&
          (
            al_bool((!(al_eq(ps, sym("handler"))))) &&
            (
              pairp(ps) &&
              (
                pairp(tail(ps)) &&
                (
                  al_bool((al_len(xaAirBlkInsts(blk)) <= 8n)) &&
                  (
                    al_bool((!(term === null))) &&
                    (
                      al_equal(al_str(xaAirTermOp(term)), "br") &&
                      al_bool((!(xaAirOptLSbposPredSbMix(ps, b, blocks, outM, blkidx, info, null, null) === null)))
                    )
                  )
                )
              )
            )
          )
        )
      )
    );
    return xaAirOptLSbposSplitCands(tail(rpo), blocks, preds, inM, outM, blkidx, info, (al_truthy(ok) ? cons(b, acc) : acc));
  }
}

/** Fast check whether any function carries `loop-opt` (avoids building whole-module maps on `-O1` modules). */
function xaAirOptParAnyLoopOptP(fns) {
  if ((fns === null)) {
    return null;
  } else if (al_truthy(xaAirIpaLoopOptP(head(fns)))) {
    return true;
  } else {
    return xaAirOptParAnyLoopOptP(tail(fns));
  }
}

/** Merge two `(idx . val)` lists sorted strictly ascending by fixnum `car`. */
// local
function xaAirOptParMergeIdx2(a, b, acc) {
  if ((a === null)) {
    return xaRevPrepend(acc, b);
  } else if ((b === null)) {
    return xaRevPrepend(acc, a);
  } else if ((head(head(a)) <= head(head(b)))) {
    return xaAirOptParMergeIdx2(tail(a), b, cons(head(a), acc));
  } else {
    return xaAirOptParMergeIdx2(a, tail(b), cons(head(b), acc));
  }
}

/** Pairwise merge pass for bottom-up `idx`-ascending merge sort and k-way merge. */
// local
function xaAirOptParPassIdx(runs, acc) {
  if ((runs === null)) {
    return reverse(acc);
  } else if ((tail(runs) === null)) {
    return reverse(cons(head(runs), acc));
  } else {
    return xaAirOptParPassIdx(tail(tail(runs)), cons(xaAirOptParMergeIdx2(head(runs), head(tail(runs)), null), acc));
  }
}

/** Reduce `idx`-ascending lists into one `idx`-ascending list in O(n log k). */
function xaAirOptParMergeRunsIdx(runs) {
  if ((runs === null)) {
    return null;
  } else if ((tail(runs) === null)) {
    return head(runs);
  } else {
    return xaAirOptParMergeRunsIdx(xaAirOptParPassIdx(runs, null));
  }
}

/** Split list into singleton runs for bottom-up `idx`-ascending merge sort. */
// local
function xaAirOptParSingletons(xs, acc) {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    return xaAirOptParSingletons(tail(xs), cons([head(xs)], acc));
  }
}

/** Stable deterministic sort of `(idx . payload)` pairs ascending by `idx`. */
// local
function xaAirOptParIsortAsc(xs) {
  if (((xs === null) || (tail(xs) === null))) {
    return xs;
  } else {
    return xaAirOptParMergeRunsIdx(xaAirOptParSingletons(xs, null));
  }
}

/** Sort each LPT bucket of `(idx . item)` pairs ascending by `idx` for O(n log k) ordered merge. */
// local
function xaAirOptParSortBuckets(buckets, acc) {
  if ((buckets === null)) {
    return reverse(acc);
  } else {
    return xaAirOptParSortBuckets(tail(buckets), cons(xaAirOptParIsortAsc(head(buckets)), acc));
  }
}

/**
 * Partition `(weight . (idx . item))` into up to `nchunks` heaviest-first LPT buckets via `xa-air-lpt-partition`,
 * with each bucket internally sorted ascending by `idx` for O(n log k) order restoration.
 */
/** @param {bigint} nchunks */
function xaAirOptParLptBuckets(witems, nchunks) {
  return xaAirOptParSortBuckets(xaAirLptPartition(witems, nchunks), null);
}

/** Collect `(chg . idx-sorted-pairs)` results from `pmap-vec` vector `res-vec` and return `(any-chg . runs)`. */
// local
/** @param {bigint} i @param {bigint} n */
function xaAirOptParCollectRes(resVec, i, n, chg, runs) {
  if ((i >= n)) {
    return cons(chg, reverse(runs));
  } else {
    const r = al_vec_ref(resVec, i);
    const ps = tail(r);
    return xaAirOptParCollectRes(resVec, al_wrap((i + 1n)), n, (al_truthy(chg) ? chg : head(r)), ((ps === null) ? runs : cons(ps, runs)));
  }
}

/** Merge `pmap-vec` results `res-vec` of `(chg . idx-sorted-pairs)` into `(any-chg . all-sorted-pairs)`. */
function xaAirOptParMergeRes(resVec) {
  const c = xaAirOptParCollectRes(resVec, 0n, al_len(resVec), null, null);
  return cons(head(c), xaAirOptParMergeRunsIdx(tail(c)));
}

/** Strip `(idx . fn)` indices from a full `0..n-1` sorted list to recover module function order. */
function xaAirOptParStripIdx(pairs, acc) {
  if ((pairs === null)) {
    return reverse(acc);
  } else {
    return xaAirOptParStripIdx(tail(pairs), cons(tail(head(pairs)), acc));
  }
}

/** Tag every function in `fns` as `(weight . (idx . fn))` using `xa-air-hfn-weight` and return `(witems count total-weight)`. */
/** @param {bigint} idx @param {bigint} tw */
function xaAirOptParTagAll(fns, idx, acc, tw) {
  if ((fns === null)) {
    return [reverse(acc), idx, tw];
  } else {
    const fn = head(fns);
    const w = xaAirHfnWeight(fn);
    return xaAirOptParTagAll(tail(fns), al_wrap((idx + 1n)), cons(cons(w, cons(idx, fn)), acc), al_wrap((tw + w)));
  }
}

/** Pack buckets with shared payload `sh` into a vector of `(bucket . sh)` tasks for `pmap-vec`. */
function xaAirOptParMkTasks(buckets, sh, acc) {
  if ((buckets === null)) {
    return xaAirListToVec(reverse(acc));
  } else {
    return xaAirOptParMkTasks(tail(buckets), sh, cons(cons(head(buckets), sh), acc));
  }
}

/** Worker inner loop running `xa-air-opt-h-fn-dk-lit` on one LPT bucket of `(idx . fn)` pairs. */
// local
function xaAirOptParHLoop(items, dk, literals, acc, chg) {
  if ((items === null)) {
    return cons(chg, reverse(acc));
  } else {
    const it = head(items);
    const fn = tail(it);
    const nfn = xaAirOptHFnDkLit(fn, dk, literals);
    return xaAirOptParHLoop(tail(items), dk, literals, cons(cons(head(it), nfn), acc), (al_truthy(chg) ? chg : al_bool((!(al_eq(nfn, fn))))));
  }
}

/** `pmap-vec` worker for per-function AIR-H optimization. */
function xaAirOptParHWorker(task) {
  const sh = tail(task);
  return xaAirOptParHLoop(head(task), head(sh), tail(sh), null, null);
}

/** Deterministic LPT parallel AIR-H function optimization with configurable threshold (`min-n`, `min-w`). */
/** @param {bigint} minN @param {bigint} minW */
function xaAirOptParHFnsOpts(fns, literals, dk, minN, minW) {
  if ((fns === null)) {
    return null;
  } else {
    const tg = xaAirOptParTagAll(fns, 0n, null, 0n);
    const n = nth(1n, tg);
    const tw = nth(2n, tg);
    if (((n < minN) || (tw < minW))) {
      return xaAirOptHFnsLoop(fns, literals, dk, null);
    } else {
      const buckets = xaAirOptParLptBuckets(nth(0n, tg), xaAirChooseNchunks(n, null));
      const tasks = xaAirOptParMkTasks(buckets, cons(dk, literals), null);
      const m = xaAirOptParMergeRes(pmapVec(xaAirOptParHWorker, tasks));
      if (al_truthy(head(m))) {
        return xaAirOptParStripIdx(tail(m), null);
      } else {
        return fns;
      }
    }
  }
}

/** Deterministic LPT parallel AIR-H per-function pass (sequential below 24 functions or 200 inst weight). */
function xaAirOptParHFns(fns, literals, dk) {
  return xaAirOptParHFnsOpts(fns, literals, dk, 24n, 200n);
}

/** Worker inner loop running `xa-air-opt-l-fn` on one LPT bucket of `(idx . fn)` pairs. */
// local
function xaAirOptParLLoop(items, acc, chg) {
  if ((items === null)) {
    return cons(chg, reverse(acc));
  } else {
    const it = head(items);
    const fn = tail(it);
    const nfn = xaAirOptLFn(fn);
    return xaAirOptParLLoop(tail(items), cons(cons(head(it), nfn), acc), (al_truthy(chg) ? chg : al_bool((!(al_eq(nfn, fn))))));
  }
}

/** `pmap-vec` worker for per-function AIR-L optimization (zero shared IPC payload). */
function xaAirOptParLWorker(bucket) {
  return xaAirOptParLLoop(bucket, null, null);
}

/** Deterministic LPT parallel AIR-L function optimization with configurable threshold (`min-n`, `min-w`). */
/** @param {bigint} minN @param {bigint} minW */
function xaAirOptParLFnsOpts(fns, minN, minW) {
  if ((fns === null)) {
    return null;
  } else {
    const tg = xaAirOptParTagAll(fns, 0n, null, 0n);
    const n = nth(1n, tg);
    const tw = nth(2n, tg);
    if (((n < minN) || (tw < minW))) {
      return xaAirOptLFnsLoop(fns, null);
    } else {
      const buckets = xaAirOptParLptBuckets(nth(0n, tg), xaAirChooseNchunks(n, null));
      const m = xaAirOptParMergeRes(pmapVec(xaAirOptParLWorker, xaAirListToVec(buckets)));
      if (al_truthy(head(m))) {
        return xaAirOptParStripIdx(tail(m), null);
      } else {
        return fns;
      }
    }
  }
}

/** Deterministic LPT parallel AIR-L per-function pass (sequential below 24 functions or 200 inst weight). */
function xaAirOptParLFns(fns) {
  return xaAirOptParLFnsOpts(fns, 24n, 200n);
}

/** Zero-alloc check whether `blocks[b..nb-1]` has any `tailcall`/`tailcall.u` into `cand-map` (excluding `self`). */
// local
/** @param {bigint} b @param {bigint} nb */
function xaAirOptParHasTcSiteP(blocks, b, nb, candMap, self) {
  if ((b >= nb)) {
    return null;
  } else {
    const term = xaAirBlkTerm(al_vec_ref(blocks, b));
    const cn = (
      ((!(term === null)) &&
        al_truthy((() => {
          const op = al_str(xaAirTermOp(term));
          return (al_equal(op, "tailcall") || al_equal(op, "tailcall.u"));
        })()))
        ? xaAirVCalleeName(xaAirTermArgs(term))
        : null
    );
    if ((stringp(cn) && (!(al_equal(cn, self))) && candMap.has(cn))) {
      return true;
    } else {
      return xaAirOptParHasTcSiteP(blocks, al_wrap((b + 1n)), nb, candMap, self);
    }
  }
}

/** Tailcall devirtualization across `fns` skipping functions with no eligible tailcall (zero alloc on misses). */
// local
function xaAirOptParTcdFastLoop(fns, orig, candMap, acc, chg) {
  if ((fns === null)) {
    if (al_truthy(chg)) {
      return reverse(acc);
    } else {
      return orig;
    }
  } else {
    const fn = head(fns);
    const blks = xaAirFnBlocks(fn);
    const nfn = (
      al_truthy(xaAirOptParHasTcSiteP(blks, 0n, al_len(blks), candMap, xaAirFnName(fn)))
        ? xaAirOptHTcDevirtFn(fn, candMap)
        : fn
    );
    return xaAirOptParTcdFastLoop(tail(fns), orig, candMap, cons(nfn, acc), (al_truthy(chg) ? chg : al_bool((!(al_eq(nfn, fn))))));
  }
}

/** Fast sparse tailcall-devirt driver preserving list identity when unchanged. */
function xaAirOptParTcDevirtFns(fns, orig, candMap) {
  return xaAirOptParTcdFastLoop(fns, orig, candMap, null, null);
}

/** Zero-alloc check whether `insts[i..n-1]` has any `call.clo` or `rt_b_funcall` site. */
// local
/** @param {bigint} i @param {bigint} n */
function xaAirOptParHasKcloInstsP(insts, i, n) {
  if ((i >= n)) {
    return null;
  } else {
    const ins = al_vec_ref(insts, i);
    const op = xaAirInstOp(ins);
    if ((al_equal(op, "call.clo") ||
      (al_equal(op, "call.rt") && al_equal(xaAirVCalleeName(xaAirInstArgs(ins)), "rt_b_funcall")))) {
      return true;
    } else {
      return xaAirOptParHasKcloInstsP(insts, al_wrap((i + 1n)), n);
    }
  }
}

/** Zero-alloc check whether `blocks[b..nb-1]` has any known-closure or guarded scalar-tail site. */
// local
/** @param {bigint} b @param {bigint} nb */
function xaAirOptParHasKcloBlksP(blocks, b, nb) {
  if ((b >= nb)) {
    return null;
  } else {
    const blk = al_vec_ref(blocks, b);
    const insts = xaAirBlkInsts(blk);
    const term = xaAirBlkTerm(blk);
    const top = ((term === null) ? "" : xaAirTermOp(term));
    if ((al_equal(top, "tailcall.clo") ||
      ((al_equal(top, "tailcall") || al_equal(top, "tailcall.u")) &&
        al_equal(xaAirTermAttrs(term), [["ret-guard", "any"]])) ||
      al_truthy(xaAirOptParHasKcloInstsP(insts, 0n, al_len(insts))))) {
      return true;
    } else {
      return xaAirOptParHasKcloBlksP(blocks, al_wrap((b + 1n)), nb);
    }
  }
}

/** Known-closure specialization across `funcs` skipping functions with no closure or guarded-tail site. */
// local
function xaAirOptParKcloFastLoop(funcs, orig, targets, acc, chg) {
  if ((funcs === null)) {
    if (al_truthy(chg)) {
      return reverse(acc);
    } else {
      return orig;
    }
  } else {
    const fn = head(funcs);
    const blks = xaAirFnBlocks(fn);
    const nfn = (
      al_truthy(xaAirOptParHasKcloBlksP(blks, 0n, al_len(blks)))
        ? xaAirOptHKnownCloFn(fn, targets)
        : fn
    );
    return xaAirOptParKcloFastLoop(tail(funcs), orig, targets, cons(nfn, acc), (al_truthy(chg) ? chg : al_bool((!(al_eq(nfn, fn))))));
  }
}

/** Fast sparse known-closure driver preserving list identity when unchanged. */
function xaAirOptParKnownCloFns(funcs, targets) {
  return xaAirOptParKcloFastLoop(funcs, funcs, targets, null, null);
}

/** Fast-skip check whether any function has both `loop-opt` and at least one `h.clo.new` instruction. */
// local
function xaAirOptParAnySroaCloP(fns) {
  if ((fns === null)) {
    return null;
  } else if (al_truthy((() => {
    const fn = head(fns);
    return (
      al_truthy(xaAirIpaLoopOptP(fn))
        ? xaAirIpaBlksCloNewP(xaAirFnBlocks(fn), 0n, al_len(xaAirFnBlocks(fn)))
        : null
    );
  })())) {
    return true;
  } else {
    return xaAirOptParAnySroaCloP(tail(fns));
  }
}

/** Closure-devirtualization module driver that skips building `fn-map` when no `loop-opt` function allocates a closure. */
function xaAirOptParSroaCloFns(fns, dk) {
  if ((!al_truthy(xaAirOptParAnySroaCloP(fns)))) {
    return fns;
  } else {
    return xaAirSroaCloFnsLoop(
      fns,
      fns,
      xaAirSroaFnMap(fns, new Map()),
      ((dk === null) ? new Map() : dk),
      null,
      null
    );
  }
}

/** Determinism self-check entry: compare sequential vs forced-parallel AIR-H, fused H->L, and AIR-L passes. */
function xaAirOptParDetCheckStr(src) {
  const pr = xaAirParseStr(src);
  if (al_truthy(xaAirErrP(pr))) {
    return ("ERR:parse:" + al_str(tail(pr)));
  } else {
    const hmod = tail(pr);
    const mname = xaAirModName(hmod);
    const mdata = xaAirModData(hmod);
    const mattrs = xaAirModAttrs(hmod);
    const dk = xaAirH2lBuildDataKinds(mdata, new Map());
    const kinds = xaAirOptHInlineBuildDataKinds(mdata, new Map());
    const lits = (kinds.get(sym("literal-vecs")) ?? null);
    const hfns = xaAirModFuncs(hmod);
    const hsS = xaAirPrintMod(xaAirMkMod(mname, mdata, xaAirOptHFnsLoop(hfns, lits, dk, null), mattrs));
    const hp = xaAirOptParHFnsOpts(hfns, lits, dk, 2n, 1n);
    const hpS = xaAirPrintMod(xaAirMkMod(mname, mdata, hp, mattrs));
    const hlsS = xaAirPrintMod(xaAirMkMod(mname, mdata, xaAirOptHlFnsOpts(hfns, dk, mdata, 999999n, 999999n), mattrs));
    const hlpS = xaAirPrintMod(xaAirMkMod(mname, mdata, xaAirOptHlFnsOpts(hfns, dk, mdata, 2n, 1n), mattrs));
    const hlr = xaAirH2lMod(xaAirMkMod(mname, mdata, hp, mattrs));
    if ((!(al_equal(hsS, hpS)))) {
      return "ERR:airh-mismatch";
    } else if ((!(al_equal(hlsS, hlpS)))) {
      return "ERR:hl-mismatch";
    } else if (al_truthy(xaAirErrP(hlr))) {
      return ("ERR:h2l:" + al_str(tail(hlr)));
    } else {
      const lmod = tail(hlr);
      const lfns = xaAirModFuncs(lmod);
      const lsS = xaAirPrintMod(
        xaAirMkMod(
          xaAirModName(lmod),
          xaAirModData(lmod),
          xaAirOptLFnsLoop(lfns, null),
          xaAirModAttrs(lmod)
        )
      );
      const lpS = xaAirPrintMod(
        xaAirMkMod(
          xaAirModName(lmod),
          xaAirModData(lmod),
          xaAirOptParLFnsOpts(lfns, 2n, 1n),
          xaAirModAttrs(lmod)
        )
      );
      if (al_equal(lsS, lpS)) {
        return "OK";
      } else {
        return "ERR:airl-mismatch";
      }
    }
  }
}

/** Resolves an SSA `val` name through `ref-m` (`h.refine` alias root map) to its underlying root name. */
function xaAirOptGvnRefRoot(v, refM) {
  const r = ((al_len(refM) === 0n) ? null : (refM.get(v) ?? null));
  if ((r === null)) {
    return v;
  } else {
    return r;
  }
}

/** Rewrites a `'var` operand through `ref-m` for GVN key lookup without altering emitted instruction operands. */
// local
function xaAirOptGvnRefOp(a, refM) {
  if ((al_eq(xaAirVOpTag(a), sym("var")) && (al_len(refM) > 0n))) {
    const r = (refM.get(xaAirVOpArg1(a)) ?? null);
    if ((r === null)) {
      return a;
    } else {
      return [sym("var"), r];
    }
  } else {
    return a;
  }
}

/** Computes the GVN key of an instruction while canonicalizing `h.refine`-aliased `val` bases in AIR-L. */
function xaAirOptGvnKeyRef(op, args, attrs, hi, valtbl, refM) {
  if ((al_truthy(hi) || (al_len(refM) === 0n))) {
    return xaAirOptGvnKey(op, args, attrs, hi, valtbl);
  } else if ((al_equal(op, "l.val.bits") && pairp(args))) {
    const a0 = head(args);
    const na0 = xaAirOptGvnRefOp(head(args), refM);
    return xaAirOptGvnKey(op, (al_eq(na0, a0) ? args : cons(na0, tail(args))), attrs, hi, valtbl);
  } else if (((al_equal(op, "l.load") || al_equal(op, "l.load.imm")) && pairp(args) && pairp(tail(args)))) {
    const b0 = head(tail(args));
    const nb0 = xaAirOptGvnRefOp(head(tail(args)), refM);
    return xaAirOptGvnKey(
      op,
      (al_eq(nb0, b0) ? args : cons(head(args), cons(nb0, tail(tail(args))))),
      attrs,
      hi,
      valtbl
    );
  } else {
    return xaAirOptGvnKey(op, args, attrs, hi, valtbl);
  }
}

/** Updates `(list ref-m vb-m vt-m vtests)` from an AIR-L instruction defining `d0` (`h.refine`, `l.val.bits`, or `l.and _ 7`). */
function xaAirOptGvnTrackVdef(op, args, d0, facts, valtbl, vstate) {
  const refM = nth(0n, vstate);
  const vbM = nth(1n, vstate);
  const vtM = nth(2n, vstate);
  const vtst = nth(3n, vstate);
  if ((al_equal(op, "h.refine") &&
    pairp(args) &&
    al_eq(xaAirVOpTag(head(args)), sym("var")) &&
    ((facts === null) ||
      ((!(al_truthy(xaAirOptTagsHasP(facts, "unique")))) &&
        (!(al_truthy(xaAirOptTagsHasP(facts, "young")))))) &&
    al_truthy(xaAirVTypeIsP(xaAirVOpType(head(args), valtbl), "val")))) {
    return [mapPut(refM, d0, xaAirOptGvnRefRoot(xaAirVOpArg1(head(args)), refM)), vbM, vtM, vtst];
  } else if ((al_equal(op, "l.val.bits") &&
    pairp(args) &&
    al_eq(xaAirVOpTag(head(args)), sym("var")) &&
    al_truthy(xaAirVTypeIsP(xaAirVOpType(head(args), valtbl), "val")))) {
    return [refM, mapPut(vbM, d0, xaAirOptGvnRefRoot(xaAirVOpArg1(head(args)), refM)), vtM, vtst];
  } else if ((al_equal(op, "l.and") && pairp(args) && pairp(tail(args)) && (al_len(vbM) > 0n))) {
    const a = head(args);
    const b = head(tail(args));
    const ta = xaAirVOpTag(a);
    const tb = xaAirVOpTag(b);
    const vn = ((al_eq(ta, sym("var")) && al_eq(tb, sym("imm-i")) && al_equal(xaAirVOpArg1(b), 7n)) ? xaAirVOpArg1(a) : ((al_eq(tb, sym("var")) && al_eq(ta, sym("imm-i")) && al_equal(xaAirVOpArg1(a), 7n)) ? xaAirVOpArg1(b) : null));
    const vr = ((vn === null) ? null : (vbM.get(vn) ?? null));
    if ((vr === null)) {
      return vstate;
    } else {
      return [refM, vbM, mapPut(vtM, d0, vr), vtst];
    }
  } else {
    return vstate;
  }
}

/** Classifies an unattributed AIR-L `l.eq`/`l.ne` on a tracked `val` tag or nil test as `(vtag v k eq-p)` or `(vnil v eq-p)`. */
function xaAirOptGvnVpredInfo(op, args, attrs, vstate) {
  if (((!(attrs === null)) ||
    (!(al_equal(op, "l.eq") || al_equal(op, "l.ne"))) ||
    (!(pairp(args) && pairp(tail(args)))))) {
    return null;
  } else {
    const vbM = nth(1n, vstate);
    const vtM = nth(2n, vstate);
    const a = head(args);
    const b = head(tail(args));
    const ta = xaAirVOpTag(a);
    const tb = xaAirVOpTag(b);
    const vn = ((al_eq(ta, sym("var")) && al_eq(tb, sym("imm-i"))) ? xaAirVOpArg1(a) : ((al_eq(tb, sym("var")) && al_eq(ta, sym("imm-i"))) ? xaAirVOpArg1(b) : null));
    const kv = ((al_eq(ta, sym("var")) && al_eq(tb, sym("imm-i"))) ? xaAirVOpArg1(b) : ((al_eq(tb, sym("var")) && al_eq(ta, sym("imm-i"))) ? xaAirVOpArg1(a) : null));
    const eqP = al_equal(op, "l.eq");
    if (((vn === null) || (!numberp(kv)) || f64p(kv))) {
      return null;
    } else {
      const tv = (((al_len(vtM) > 0n) && (kv >= 0n) && (kv <= 7n)) ? (vtM.get(vn) ?? null) : null);
      if ((!(tv === null))) {
        return [sym("vtag"), tv, kv, eqP];
      } else if (((kv === 7n) && (al_len(vbM) > 0n))) {
        const bv = (vbM.get(vn) ?? null);
        if ((bv === null)) {
          return null;
        } else {
          return [sym("vnil"), bv, eqP];
        }
      } else {
        return null;
      }
    }
  }
}

/** Resolves a `vtag`/`vnil` predicate against barrier-safe `av-m` facts, returning `'true`, `'false`, or `nil`. */
function xaAirOptGvnVpredLookup(vinfo, avM) {
  if (((vinfo === null) || (al_len(avM) === 0n))) {
    return null;
  } else {
    const kind = head(vinfo);
    const v = nth(1n, vinfo);
    if (al_eq(kind, sym("vtag"))) {
      const k = nth(2n, vinfo);
      const eqP = nth(3n, vinfo);
      const tk = (avM.get(("?vtagk:" + v)) ?? null);
      if (pairp(tk)) {
        if (al_eq(al_bool((nth(3n, tk) === k)), eqP)) {
          return sym("true");
        } else {
          return sym("false");
        }
      } else {
        const tf = (avM.get(("?vtag:" + al_str(k) + ":" + v)) ?? null);
        if ((pairp(tf) && al_eq(nth(3n, tf), sym("false")))) {
          if (al_truthy(eqP)) {
            return sym("false");
          } else {
            return sym("true");
          }
        } else {
          return null;
        }
      }
    } else {
      const eqP = nth(2n, vinfo);
      const tn = (avM.get(("?vnil:" + v)) ?? null);
      if (pairp(tn)) {
        if (al_eq(al_eq(nth(3n, tn), sym("true")), eqP)) {
          return sym("true");
        } else {
          return sym("false");
        }
      } else {
        const tk = (avM.get(("?vtagk:" + v)) ?? null);
        if ((pairp(tk) && (!(nth(3n, tk) === 7n)))) {
          if (al_truthy(eqP)) {
            return sym("false");
          } else {
            return sym("true");
          }
        } else {
          return null;
        }
      }
    }
  }
}

/** Records barrier-safe immutable `val` tag/nil edge facts into GVN state `av` for a branch edge. */
function xaAirOptGvnVpredEdge(av, vinfo, edgeTrue) {
  if ((vinfo === null)) {
    return av;
  } else {
    const kind = head(vinfo);
    const v = nth(1n, vinfo);
    if (al_eq(kind, sym("vtag"))) {
      const k = nth(2n, vinfo);
      const isK = al_eq(edgeTrue, nth(3n, vinfo));
      if (al_truthy(isK)) {
        return xaAirOptGvnAvPut(av, ("?vtagk:" + v), ["", "b1", null, k]);
      } else {
        return xaAirOptGvnAvPut(av, ("?vtag:" + al_str(k) + ":" + v), ["", "b1", null, sym("false")]);
      }
    } else {
      const isNil = al_eq(edgeTrue, nth(2n, vinfo));
      const av1 = xaAirOptGvnAvPut(
        av,
        ("?vnil:" + v),
        ["", "b1", null, (al_truthy(isNil) ? sym("true") : sym("false"))]
      );
      if (al_truthy(isNil)) {
        return xaAirOptGvnAvPut(av1, ("?vtagk:" + v), ["", "b1", null, 7n]);
      } else {
        return av1;
      }
    }
  }
}

/** True when GVN key `k` is a dominance-free immutable `val` predicate (`?vtagk:`, `?vtag:`, or `?vnil:`). */
// local
/** @param {string} k */
function xaAirOptGvnVpredKeyP(k) {
  return (
    stringp(k) &&
    (
      al_bool((al_len(k) >= 6n)) &&
      (
        al_bool((al_at(k, 0n) === 63n)) &&
        (
          al_bool((al_at(k, 1n) === 118n)) &&
          (
            (
              al_bool((al_at(k, 2n) === 116n)) &&
              (al_bool((al_at(k, 3n) === 97n)) && al_bool((al_at(k, 4n) === 103n)))
            ) ||
            (
              al_bool((al_at(k, 2n) === 110n)) &&
              (
                al_bool((al_at(k, 3n) === 105n)) &&
                (al_bool((al_at(k, 4n) === 108n)) && al_bool((al_at(k, 5n) === 58n)))
              )
            )
          )
        )
      )
    )
  );
}

/** Copies only `?vtag*:`/`?vnil:` keys from `m` into `acc` (dominance-free constant-folding facts across pruned edges). */
// local
function xaAirOptGvnKeepVpredsLoop(ks, m, acc) {
  if ((ks === null)) {
    return acc;
  } else {
    const k = head(ks);
    return xaAirOptGvnKeepVpredsLoop(tail(ks), m, (al_truthy(xaAirOptGvnVpredKeyP(k)) ? xaAirOptGvnAvPut(acc, k, (m.get(k) ?? null)) : acc));
  }
}

/** Retains only dominance-free `?vtag*:`/`?vnil:` facts from GVN state `av` (used when dead preds were skipped). */
function xaAirOptGvnOnlyVpreds(av) {
  const m = al_vec_ref(av, 0n);
  if ((al_len(m) === 0n)) {
    return av;
  } else {
    return xaAirOptGvnKeepVpredsLoop(mapKeys(m), m, xaAirOptGvnAvEmpty());
  }
}

/** True when predecessor exit state `st` represents a dead edge into block `bname`. */
function xaAirOptGvnEdgeDeadP(st, bname) {
  return (
    pairp(st) &&
    (
      al_eq(tail(st), sym("dead")) ||
      (
        pairp(tail(st)) &&
        (al_eq(head(tail(st)), sym("only")) && al_bool((!(al_equal(tail(tail(st)), bname)))))
      )
    )
  );
}

/** Partitions `preds` relative to `bname`: returns `'unknown` if any pred is unvisited, else `(live-preds . had-dead)`. */
function xaAirOptGvnLivePreds(preds, exitM, bname, live, hadDead) {
  if ((preds === null)) {
    return cons(live, hadDead);
  } else {
    const st = (exitM.get(head(preds)) ?? null);
    if ((st === null)) {
      return sym("unknown");
    } else if (al_truthy(xaAirOptGvnEdgeDeadP(st, bname))) {
      return xaAirOptGvnLivePreds(tail(preds), exitM, bname, live, true);
    } else {
      return xaAirOptGvnLivePreds(tail(preds), exitM, bname, cons(head(preds), live), hadDead);
    }
  }
}

/**
 * Intersects available definitions at a CFG join. An unvisited predecessor (including a backedge)
 * supplies no facts. Equality of the defining SSA name ensures every retained value dominates.
 */
function xaAirOptGvnInRest(preds, exitM, bname, av) {
  if (((preds === null) || (al_len(al_vec_ref(av, 0n)) === 0n))) {
    return av;
  } else {
    const state = (exitM.get(head(preds)) ?? null);
    if ((state === null)) {
      return xaAirOptGvnAvEmpty();
    } else {
      return xaAirOptGvnInRest(tail(preds), exitM, bname, xaAirOptGvnAvInter(av, xaAirOptGvnInEdge(state, bname)));
    }
  }
}

/**
 * Fast zero-alloc pre-check for multi-predecessor GVN joins: nil if any predecessor is unvisited or carries an empty
 * exit state with no branch-edge fact (in which case the join is guaranteed empty, skipping all LCA/HAMT intersections).
 */
/** @returns {boolean} */
function xaAirOptGvnPredsOkP(preds, exitM) {
  if ((preds === null)) {
    return true;
  } else {
    const st = (exitM.get(head(preds)) ?? null);
    if (((st === null) ||
      (((!pairp(tail(st))) || al_eq(head(tail(st)), sym("only"))) &&
        (al_vec_ref(head(st), 2n) === 0n)))) {
      return null;
    } else {
      return xaAirOptGvnPredsOkP(tail(preds), exitM);
    }
  }
}

/** Zero-alloc check: true if any predecessor in `preds` is folded-dead or an `'only` jump to another block. */
// local
/** @returns {boolean} */
function xaAirOptGvnAnyDeadP(preds, exitM, bname) {
  if ((preds === null)) {
    return null;
  } else {
    const st = (exitM.get(head(preds)) ?? null);
    if (((!(st === null)) && al_truthy(xaAirOptGvnEdgeDeadP(st, bname)))) {
      return true;
    } else {
      return xaAirOptGvnAnyDeadP(tail(preds), exitM, bname);
    }
  }
}

/** Resolves multi-predecessor GVN join in `xa-air-opt-gvn-in`, using zero-alloc fast path when no predecessor is folded-dead. */
function xaAirOptGvnInMulti(preds, exitM, bname) {
  if ((!(al_truthy(xaAirOptGvnAnyDeadP(preds, exitM, bname))))) {
    const s0 = (exitM.get(head(preds)) ?? null);
    if ((s0 === null)) {
      return xaAirOptGvnAvEmpty();
    } else if ((((!pairp(tail(s0))) || al_eq(head(tail(s0)), sym("only"))) &&
      (al_vec_ref(head(s0), 2n) === 0n))) {
      return xaAirOptGvnAvEmpty();
    } else if ((!(al_truthy(xaAirOptGvnPredsOkP(tail(preds), exitM))))) {
      return xaAirOptGvnAvEmpty();
    } else {
      return xaAirOptGvnInRest(tail(preds), exitM, bname, xaAirOptGvnInEdge(s0, bname));
    }
  } else {
    const lp = xaAirOptGvnLivePreds(preds, exitM, bname, null, null);
    if (al_eq(lp, sym("unknown"))) {
      return xaAirOptGvnAvEmpty();
    } else if ((head(lp) === null)) {
      return sym("dead");
    } else {
      const lps = head(lp);
      const s0 = (exitM.get(head(lps)) ?? null);
      const av0 = ((tail(lps) === null) ? xaAirOptGvnInEdge(s0, bname) : ((((!pairp(tail(s0))) || al_eq(head(tail(s0)), sym("only"))) &&
        (al_vec_ref(head(s0), 2n) === 0n)) ? xaAirOptGvnAvEmpty() : ((!(al_truthy(xaAirOptGvnPredsOkP(tail(lps), exitM)))) ? xaAirOptGvnAvEmpty() : xaAirOptGvnInRest(tail(lps), exitM, bname, xaAirOptGvnInEdge(s0, bname)))));
      if (al_truthy(tail(lp))) {
        return xaAirOptGvnOnlyVpreds(av0);
      } else {
        return av0;
      }
    }
  }
}

/** True when `facts` carries `(kind <str>)` with `<str>` matching `k` or any typed-vec/strbuf kind (`k` = nil). */
// local
function xaAirOptSrKindMatchP(facts, wantStr) {
  if ((facts === null)) {
    return null;
  } else if ((pairp(head(facts)) && al_equal(head(head(facts)), "kind") && pairp(tail(head(facts))))) {
    const k = nth(1n, head(facts));
    if (al_truthy((
      al_truthy(wantStr)
        ? al_equal(k, "string")
        : (
          al_equal(k, "i64-vec") ||
          (
            al_equal(k, "f64-vec") ||
            (
              al_equal(k, "i32-vec") ||
              (al_equal(k, "f32-vec") || (al_equal(k, "u8-vec") || al_equal(k, "strbuf")))
            )
          )
        )
    ))) {
      return true;
    } else {
      return xaAirOptSrKindMatchP(tail(facts), wantStr);
    }
  } else {
    return xaAirOptSrKindMatchP(tail(facts), wantStr);
  }
}

/** True when an `l.load` reads a `val`-typed string byte length (offset 6) or packed-vec/strbuf length (offset 3), proving fit61. */
function xaAirOptLSrLenLoadFit61P(args, valtbl) {
  return (
    pairp(args)
      ? (
        pairp(tail(args))
          ? (
            pairp(tail(tail(args)))
              ? (
                al_eq(xaAirVOpTag(nth(2n, args)), sym("imm-i"))
                  ? (() => {
                    const off = xaAirVOpArg1(nth(2n, args));
                    return (
                      (al_equal(off, 6n) || al_equal(off, 3n))
                        ? (
                          al_eq(xaAirVOpTag(head(tail(args))), sym("var"))
                            ? (
                              al_eq(xaAirVOpTag(head(args)), sym("imm-type"))
                                ? (
                                  al_truthy(xaAirVTypeIsP(xaAirVOpArg1(head(args)), "i64"))
                                    ? (() => {
                                      const ve = xaAirVValEntry(xaAirVOpArg1(head(tail(args))), valtbl);
                                      return (
                                        (!(ve === null))
                                          ? (
                                            al_truthy(xaAirVTypeIsP(nth(1n, ve), "val"))
                                              ? xaAirOptSrKindMatchP(nth(2n, ve), al_equal(off, 6n))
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
  );
}

/** True when comparison `attrs` contains only nil or `(k0/k1 ...)` hint pairs (excluding CT-taint or special attrs). */
function xaAirOptLSrCmpAttrsOkP(attrs) {
  if ((attrs === null)) {
    return true;
  } else if ((!pairp(attrs))) {
    return null;
  } else if ((pairp(head(attrs)) &&
    al_truthy((() => {
      const k = al_str(head(head(attrs)));
      return (al_equal(k, "k0") || al_equal(k, "k1"));
    })()))) {
    return xaAirOptLSrCmpAttrsOkP(tail(attrs));
  } else {
    return null;
  }
}

/** Collects single-result `(l.shl _ (i 3))` dst vars in `insts[i..n)` into `shl-m` (tests `(i 3)` before `str`). */
// local
/** @param {readonly unknown[]} insts @param {bigint} i @param {bigint} n */
function xaAirOptShl3DefsInsts(insts, i, n, shlM) {
  if ((i >= n)) {
    return shlM;
  } else {
    const ins = al_vec_ref(insts, i);
    const args = xaAirInstArgs(ins);
    return xaAirOptShl3DefsInsts(insts, al_wrap((i + 1n)), n, (
      (pairp(args) &&
        pairp(tail(args)) &&
        (tail(tail(args)) === null) &&
        al_eq(xaAirVOpTag(head(tail(args))), sym("imm-i")) &&
        (xaAirVOpArg1(head(tail(args))) === 3n) &&
        al_truthy((() => {
          const op0 = xaAirInstOp(ins);
          return al_equal((stringp(op0) ? op0 : al_str(op0)), "l.shl");
        })()) &&
        pairp(xaAirInstDsts(ins)) &&
        (tail(xaAirInstDsts(ins)) === null))
        ? (() => {
          const d = xaAirVDstName(head(xaAirInstDsts(ins)));
          return mapPut(shlM, d, d);
        })()
        : shlM
    ));
  }
}

/** Collects all `(l.shl _ (i 3))` dst vars across `blocks[b..nb)` into `shl-m` (empty map => zero further work). */
// local
/** @param {readonly unknown[]} blocks @param {bigint} b @param {bigint} nb */
function xaAirOptShl3DefsBlks(blocks, b, nb, shlM) {
  if ((b >= nb)) {
    return shlM;
  } else {
    const insts = xaAirBlkInsts(al_vec_ref(blocks, b));
    return xaAirOptShl3DefsBlks(blocks, al_wrap((b + 1n)), nb, xaAirOptShl3DefsInsts(insts, 0n, al_len(insts), shlM));
  }
}

/** Collects `(l.fix.word (var s))` dsts where `s` is in `shl-m` into `fw-m` (`fw -> s`). */
// local
/** @param {readonly unknown[]} insts @param {bigint} i @param {bigint} n */
function xaAirOptShl3FwInsts(insts, i, n, shlM, fwM) {
  if ((i >= n)) {
    return fwM;
  } else {
    const ins = al_vec_ref(insts, i);
    const args = xaAirInstArgs(ins);
    return xaAirOptShl3FwInsts(insts, al_wrap((i + 1n)), n, shlM, (
      (pairp(args) &&
        (tail(args) === null) &&
        al_eq(xaAirVOpTag(head(args)), sym("var")) &&
        shlM.has(xaAirVOpArg1(head(args))) &&
        al_truthy((() => {
          const op0 = xaAirInstOp(ins);
          return al_equal((stringp(op0) ? op0 : al_str(op0)), "l.fix.word");
        })()) &&
        pairp(xaAirInstDsts(ins)) &&
        (tail(xaAirInstDsts(ins)) === null))
        ? mapPut(fwM, xaAirVDstName(head(xaAirInstDsts(ins))), xaAirVOpArg1(head(args)))
        : fwM
    ));
  }
}

/** Walks `blocks[b..nb)` collecting `l.fix.word` wrappers of watched `l.shl _ 3` vars. */
// local
/** @param {readonly unknown[]} blocks @param {bigint} b @param {bigint} nb */
function xaAirOptShl3FwBlks(blocks, b, nb, shlM, fwM) {
  if ((b >= nb)) {
    return fwM;
  } else {
    const insts = xaAirBlkInsts(al_vec_ref(blocks, b));
    return xaAirOptShl3FwBlks(blocks, al_wrap((b + 1n)), nb, shlM, xaAirOptShl3FwInsts(insts, 0n, al_len(insts), shlM, fwM));
  }
}

/** Collects `(l.val.bits (var fw))` dsts where `fw` is in `fw-m` into `watch-m` (`vb -> shl-root`). */
// local
/** @param {readonly unknown[]} insts @param {bigint} i @param {bigint} n */
function xaAirOptShl3VbInsts(insts, i, n, fwM, watchM) {
  if ((i >= n)) {
    return watchM;
  } else {
    const ins = al_vec_ref(insts, i);
    const args = xaAirInstArgs(ins);
    return xaAirOptShl3VbInsts(insts, al_wrap((i + 1n)), n, fwM, (
      (pairp(args) &&
        (tail(args) === null) &&
        al_eq(xaAirVOpTag(head(args)), sym("var")) &&
        fwM.has(xaAirVOpArg1(head(args))) &&
        al_truthy((() => {
          const op0 = xaAirInstOp(ins);
          return al_equal((stringp(op0) ? op0 : al_str(op0)), "l.val.bits");
        })()) &&
        pairp(xaAirInstDsts(ins)) &&
        (tail(xaAirInstDsts(ins)) === null))
        ? mapPut(watchM, xaAirVDstName(head(xaAirInstDsts(ins))), (fwM.get(xaAirVOpArg1(head(args))) ?? null))
        : watchM
    ));
  }
}

/** Walks `blocks[b..nb)` adding `l.val.bits` results of `fw-m` into `watch-m`. */
// local
/** @param {readonly unknown[]} blocks @param {bigint} b @param {bigint} nb */
function xaAirOptShl3VbBlks(blocks, b, nb, fwM, watchM) {
  if ((b >= nb)) {
    return watchM;
  } else {
    const insts = xaAirBlkInsts(al_vec_ref(blocks, b));
    return xaAirOptShl3VbBlks(blocks, al_wrap((b + 1n)), nb, fwM, xaAirOptShl3VbInsts(insts, 0n, al_len(insts), fwM, watchM));
  }
}

/** Merges `ks` from `src-m` into `dst-m`. */
// local
function xaAirOptShl3MergeM(ks, srcM, dstM) {
  if ((ks === null)) {
    return dstM;
  } else {
    return xaAirOptShl3MergeM(tail(ks), srcM, mapPut(dstM, head(ks), (srcM.get(head(ks)) ?? null)));
  }
}

/** Marks `bad[watch[v]] = t` for any watched `(var v)` in flat operand list `ops`. */
// local
function xaAirOptShl3TaintFlat(ops, watchM, bad) {
  if ((ops === null)) {
    return bad;
  } else {
    const a = head(ops);
    return xaAirOptShl3TaintFlat(tail(ops), watchM, (
      al_eq(xaAirVOpTag(a), sym("var"))
        ? (() => {
          const root = (watchM.get(xaAirVOpArg1(a)) ?? null);
          if ((root === null)) {
            return bad;
          } else {
            return mapPut(bad, root, true);
          }
        })()
        : bad
    ));
  }
}

/** Marks `bad[watch[v]] = t` for any watched variable in `ops` (including `blk-ref`/`sw-arm` args). */
// local
function xaAirOptShl3TaintOps(ops, watchM, bad) {
  if ((ops === null)) {
    return bad;
  } else {
    const a = head(ops);
    const tg = xaAirVOpTag(a);
    return xaAirOptShl3TaintOps(tail(ops), watchM, (al_eq(tg, sym("var")) ? (() => {
      const root = (watchM.get(xaAirVOpArg1(a)) ?? null);
      if ((root === null)) {
        return bad;
      } else {
        return mapPut(bad, root, true);
      }
    })() : (al_eq(tg, sym("blk-ref")) ? xaAirOptShl3TaintFlat(xaAirVOpArg2(a), watchM, bad) : ((al_eq(tg, sym("sw-arm")) && pairp(xaAirVOpArg2(a))) ? xaAirOptShl3TaintFlat(xaAirVOpArg2(xaAirVOpArg2(a)), watchM, bad) : bad))));
  }
}

/** True when operand list `ops` (including nested `blk-ref`/`sw-arm` args) mentions any key of `watch-m`. */
// local
function xaAirOptShl3AnyWatchedFlatP(ops, watchM) {
  if ((ops === null)) {
    return null;
  } else if ((al_eq(xaAirVOpTag(head(ops)), sym("var")) && watchM.has(xaAirVOpArg1(head(ops))))) {
    return true;
  } else {
    return xaAirOptShl3AnyWatchedFlatP(tail(ops), watchM);
  }
}

/** Checks flat and `blk-ref`/`sw-arm` instruction operands against `watch-m`. */
// local
function xaAirOptShl3AnyWatchedP(ops, watchM) {
  if ((ops === null)) {
    return null;
  } else {
    const a = head(ops);
    const tg = xaAirVOpTag(a);
    if ((al_eq(tg, sym("var")) && watchM.has(xaAirVOpArg1(a)))) {
      return true;
    } else if ((al_eq(tg, sym("blk-ref")) && al_truthy(xaAirOptShl3AnyWatchedFlatP(xaAirVOpArg2(a), watchM)))) {
      return true;
    } else if ((al_eq(tg, sym("sw-arm")) &&
      pairp(xaAirVOpArg2(a)) &&
      al_truthy(xaAirOptShl3AnyWatchedFlatP(xaAirVOpArg2(xaAirVOpArg2(a)), watchM)))) {
      return true;
    } else {
      return xaAirOptShl3AnyWatchedP(tail(ops), watchM);
    }
  }
}

/** Taints any watched `shl3` root that has a live non-comparison use in `insts[i..n)` (fast-skips unwatched insts). */
// local
/** @param {readonly unknown[]} insts @param {bigint} i @param {bigint} n */
function xaAirOptShl3BadInsts(insts, i, n, shlM, watchM, fwM, bad) {
  if ((i >= n)) {
    return bad;
  } else {
    const ins = al_vec_ref(insts, i);
    const args = xaAirInstArgs(ins);
    if ((!(al_truthy(xaAirOptShl3AnyWatchedP(args, watchM))))) {
      return xaAirOptShl3BadInsts(insts, al_wrap((i + 1n)), n, shlM, watchM, fwM, bad);
    } else {
      const op0 = xaAirInstOp(ins);
      const op = (stringp(op0) ? op0 : al_str(op0));
      const ds = xaAirInstDsts(ins);
      if (((al_equal(op, "l.eq") ||
          al_equal(op, "l.ne") ||
          al_equal(op, "l.lt") ||
          al_equal(op, "l.le") ||
          al_equal(op, "l.gt") ||
          al_equal(op, "l.ge")) &&
        al_truthy(xaAirOptLSrCmpAttrsOkP(xaAirInstAttrs(ins))))) {
        return xaAirOptShl3BadInsts(insts, al_wrap((i + 1n)), n, shlM, watchM, fwM, ((al_len(fwM) === 0n) ? bad : xaAirOptShl3TaintFlat(args, fwM, bad)));
      } else if ((al_equal(op, "l.fix.word") &&
        pairp(ds) &&
        (tail(ds) === null) &&
        pairp(args) &&
        (tail(args) === null) &&
        al_eq(xaAirVOpTag(head(args)), sym("var")) &&
        shlM.has(xaAirVOpArg1(head(args))))) {
        return xaAirOptShl3BadInsts(insts, al_wrap((i + 1n)), n, shlM, watchM, fwM, bad);
      } else if ((al_equal(op, "l.val.bits") &&
        pairp(ds) &&
        (tail(ds) === null) &&
        pairp(args) &&
        (tail(args) === null) &&
        al_eq(xaAirVOpTag(head(args)), sym("var")) &&
        fwM.has(xaAirVOpArg1(head(args))))) {
        return xaAirOptShl3BadInsts(insts, al_wrap((i + 1n)), n, shlM, watchM, fwM, bad);
      } else {
        return xaAirOptShl3BadInsts(insts, al_wrap((i + 1n)), n, shlM, watchM, fwM, xaAirOptShl3TaintOps(args, watchM, bad));
      }
    }
  }
}

/** Walks `blocks[b..nb)` tainting watched `shl3` roots that have any non-comparison live use. */
// local
/** @param {readonly unknown[]} blocks @param {bigint} b @param {bigint} nb */
function xaAirOptShl3BadBlks(blocks, b, nb, shlM, watchM, fwM, bad) {
  if ((b >= nb)) {
    return bad;
  } else {
    const blk = al_vec_ref(blocks, b);
    const tm = xaAirBlkTerm(blk);
    const b1 = ((tm === null) ? bad : xaAirOptShl3TaintOps(xaAirTermArgs(tm), watchM, bad));
    const insts = xaAirBlkInsts(blk);
    return xaAirOptShl3BadBlks(blocks, al_wrap((b + 1n)), nb, shlM, watchM, fwM, xaAirOptShl3BadInsts(insts, 0n, al_len(insts), shlM, watchM, fwM, b1));
  }
}

/** Builds the compact O(1) `shl3` bad-use map once per function (returns `(cons t bad-m)` or nil when no `l.shl _ 3`). */
/** @param {readonly unknown[]} blocks */
function xaAirOptShl3BuildBad(blocks) {
  const nb = al_len(blocks);
  const shlM = xaAirOptShl3DefsBlks(blocks, 0n, nb, new Map());
  if ((al_len(shlM) === 0n)) {
    return null;
  } else {
    const fwM = xaAirOptShl3FwBlks(blocks, 0n, nb, shlM, new Map());
    const w0 = ((al_len(fwM) === 0n) ? shlM : xaAirOptShl3MergeM(mapKeys(fwM), fwM, shlM));
    const watchM = ((al_len(fwM) === 0n) ? w0 : xaAirOptShl3VbBlks(blocks, 0n, nb, fwM, w0));
    return cons(true, xaAirOptShl3BadBlks(blocks, 0n, nb, shlM, watchM, fwM, new Map()));
  }
}

/** O(1) check: true when `vn` has zero live non-comparison uses in `bad` (`(cons t bad-m)`). */
// local
function xaAirOptShl3OkP(bad, vn) {
  return (pairp(bad) && al_bool((!tail(bad).has(vn))));
}

/** Checks whether an operand is `(l.shl x 3)` in `def-m` (returns `(list vn x)` or nil; zero block scans). */
// local
function xaAirOptLSrShl3Cand(opnd, defM, valtbl) {
  if ((!(al_eq(xaAirVOpTag(opnd), sym("var"))))) {
    return null;
  } else {
    const vn = xaAirVOpArg1(opnd);
    const d = (defM.get(vn) ?? null);
    if ((pairp(d) &&
      al_eq(head(d), sym("shl")) &&
      (nth(2n, d) === 3n) &&
      al_truthy(xaAirVTypeIsP(xaAirVOpType(nth(1n, d), valtbl), "i64")))) {
      return [vn, nth(1n, d)];
    } else {
      return null;
    }
  }
}

/** Exact mathematical `floor(c / 8)` for any 64-bit signed integer `c`, independent of `/` truncation direction. */
// local
function xaAirOptFloorDiv8(c) {
  const q = al_div(c, 8n);
  if (((q * 8n) > c)) {
    return (q - 1n);
  } else {
    return q;
  }
}

/** Evaluates `(l.cmp (l.shl x 3) C)` or `(l.cmp (l.shl x 3) (l.shl y 3))` once `bad` is resolved. */
// local
function xaAirOptLSrCmpShl3Eval(opstr, c0, c1, ca, cb, fit61M, valtbl, bad) {
  const s0 = (
    ((!(c0 === null)) && al_truthy(xaAirOptShl3OkP(bad, head(c0))))
      ? cons(head(tail(c0)), xaAirOptLOpFit61P(head(tail(c0)), fit61M, valtbl))
      : null
  );
  const s1 = (
    ((!(c1 === null)) && al_truthy(xaAirOptShl3OkP(bad, head(c1))))
      ? cons(head(tail(c1)), xaAirOptLOpFit61P(head(tail(c1)), fit61M, valtbl))
      : null
  );
  if (((!(s0 === null)) &&
    (!(cb === null)) &&
    numberp(tail(cb)) &&
    (!f64p(tail(cb))) &&
    al_truthy(xaAirOptKbWordP(tail(cb))))) {
    const c = tail(cb);
    if ((!(al_mod(c, 8n) === 0n))) {
      const q = xaAirOptFloorDiv8(c);
      if (al_equal(opstr, "l.eq")) {
        return cons(sym("const"), null);
      } else if (al_equal(opstr, "l.ne")) {
        return cons(sym("const"), true);
      } else if ((!al_truthy(tail(s0)))) {
        return null;
      } else if ((al_equal(opstr, "l.lt") || al_equal(opstr, "l.le"))) {
        return [sym("cmp"), "l.le", head(s0), [sym("imm-i"), q]];
      } else {
        return [sym("cmp"), "l.gt", head(s0), [sym("imm-i"), q]];
      }
    } else if (al_truthy(tail(s0))) {
      return [sym("cmp"), opstr, head(s0), [sym("imm-i"), al_div(c, 8n)]];
    } else {
      return null;
    }
  } else if (((!(s1 === null)) &&
    (!(ca === null)) &&
    numberp(tail(ca)) &&
    (!f64p(tail(ca))) &&
    al_truthy(xaAirOptKbWordP(tail(ca))))) {
    const c = tail(ca);
    if ((!(al_mod(c, 8n) === 0n))) {
      const q = xaAirOptFloorDiv8(c);
      if (al_equal(opstr, "l.eq")) {
        return cons(sym("const"), null);
      } else if (al_equal(opstr, "l.ne")) {
        return cons(sym("const"), true);
      } else if ((!al_truthy(tail(s1)))) {
        return null;
      } else if ((al_equal(opstr, "l.lt") || al_equal(opstr, "l.le"))) {
        return [sym("cmp"), "l.lt", [sym("imm-i"), q], head(s1)];
      } else {
        return [sym("cmp"), "l.ge", [sym("imm-i"), q], head(s1)];
      }
    } else if (al_truthy(tail(s1))) {
      return [sym("cmp"), opstr, [sym("imm-i"), al_div(c, 8n)], head(s1)];
    } else {
      return null;
    }
  } else if (((!(s0 === null)) && al_truthy(tail(s0)) && (!(s1 === null)) && al_truthy(tail(s1)))) {
    return [sym("cmp"), opstr, head(s0), head(s1)];
  } else {
    return null;
  }
}

/**
 * Lazily builds `shl3` bad-use table ONLY when a signed/equality compare actually has an `(l.shl x 3)` operand,
 * returning `nil` (no hit, zero scans) or `(cons ndef res)` with `"!shl3!"` cached in `ndef`.
 */
function xaAirOptLSrCmpShl3(opstr, a0, a1, ca, cb, attrs, defM, fit61M, valtbl, blocks) {
  const c0 = xaAirOptLSrShl3Cand(a0, defM, valtbl);
  const c1 = xaAirOptLSrShl3Cand(a1, defM, valtbl);
  if ((((c0 === null) && (c1 === null)) ||
    ((cb === null) && (ca === null) && ((c0 === null) || (c1 === null))) ||
    (!al_truthy(xaAirOptLSrCmpAttrsOkP(attrs))) ||
    (!(al_equal(opstr, "l.eq") ||
      al_equal(opstr, "l.ne") ||
      al_equal(opstr, "l.lt") ||
      al_equal(opstr, "l.le") ||
      al_equal(opstr, "l.gt") ||
      al_equal(opstr, "l.ge"))))) {
    return null;
  } else {
    const bad0 = (defM.get("!shl3!") ?? null);
    const bad = ((bad0 === null) ? xaAirOptShl3BuildBad(blocks) : bad0);
    const ndef = (((bad0 === null) && (!(bad === null))) ? mapPut(defM, "!shl3!", bad) : defM);
    const res = ((bad === null) ? null : xaAirOptLSrCmpShl3Eval(opstr, c0, c1, ca, cb, fit61M, valtbl, bad));
    if (((res === null) && al_eq(ndef, defM))) {
      return null;
    } else {
      return cons(ndef, res);
    }
  }
}

/** Collapses a `br` terminator whose true and false `blk-ref` targets are identical into `(jump target)`. */
function xaAirOptCollapseSameBr(term) {
  if (((!(term === null)) && al_equal(al_str(xaAirTermOp(term)), "br"))) {
    const args = xaAirTermArgs(term);
    if ((pairp(args) &&
      pairp(tail(args)) &&
      pairp(tail(tail(args))) &&
      al_equal(nth(1n, args), nth(2n, args)))) {
      return xaAirMkTerm("jump", [nth(1n, args)], xaAirTermSrc(term), xaAirTermAttrs(term));
    } else {
      return term;
    }
  } else {
    return term;
  }
}

/** True when `srng` proves `i64` variable `vn` lies within signed 61-bit range `[-2^60, 2^60 - 1]`. */
function xaAirOptDpSrngFit61P(vn, srng) {
  const r = (srng.get(vn) ?? null);
  return (
    pairp(r) &&
    (
      al_bool((!(head(r) === null))) &&
      (
        al_bool((!(tail(r) === null))) &&
        (al_bool((head(r) >= -1152921504606846976n)) && al_bool((tail(r) <= 1152921504606846975n)))
      )
    )
  );
}

/** Matches `shl3` comparison rewrite inside dom-prop using `ptr-m` (`shl3:` entries), lazily building `bad` on first hit. */
function xaAirOptDpCmpShl3(op, a0, a1, attrs, ptrM, blocks) {
  if (((al_len(ptrM) === 0n) ||
    (!(al_len(op) === 4n)) ||
    (!al_truthy(xaAirOptLSrCmpAttrsOkP(attrs))) ||
    (!(al_equal(op, "l.eq") ||
      al_equal(op, "l.ne") ||
      al_equal(op, "l.lt") ||
      al_equal(op, "l.le") ||
      al_equal(op, "l.gt") ||
      al_equal(op, "l.ge"))))) {
    return null;
  } else {
    const v0 = (al_eq(xaAirVOpTag(a0), sym("var")) ? xaAirVOpArg1(a0) : null);
    const v1 = (al_eq(xaAirVOpTag(a1), sym("var")) ? xaAirVOpArg1(a1) : null);
    const x0 = ((v0 === null) ? null : (ptrM.get(("shl3:" + v0)) ?? null));
    const x1 = ((v1 === null) ? null : (ptrM.get(("shl3:" + v1)) ?? null));
    if (((x0 === null) && (x1 === null))) {
      return null;
    } else {
      const bad0 = (ptrM.get("!shl3!") ?? null);
      const bad = ((bad0 === null) ? xaAirOptShl3BuildBad(blocks) : bad0);
      if (((!(x0 === null)) &&
        al_eq(xaAirVOpTag(a1), sym("imm-i")) &&
        al_truthy((() => {
          const c = xaAirVOpArg1(a1);
          return (
            numberp(c)
              ? ((!f64p(c)) ? (al_truthy(xaAirOptKbWordP(c)) ? al_bool((al_mod(c, 8n) === 0n)) : null) : null)
              : null
          );
        })()) &&
        al_truthy(xaAirOptShl3OkP(bad, v0)))) {
        return [op, [sym("var"), x0], [sym("imm-i"), al_div(xaAirVOpArg1(a1), 8n)]];
      } else if (((!(x1 === null)) &&
        al_eq(xaAirVOpTag(a0), sym("imm-i")) &&
        al_truthy((() => {
          const c = xaAirVOpArg1(a0);
          return (
            numberp(c)
              ? ((!f64p(c)) ? (al_truthy(xaAirOptKbWordP(c)) ? al_bool((al_mod(c, 8n) === 0n)) : null) : null)
              : null
          );
        })()) &&
        al_truthy(xaAirOptShl3OkP(bad, v1)))) {
        return [op, [sym("imm-i"), al_div(xaAirVOpArg1(a0), 8n)], [sym("var"), x1]];
      } else if (((!(x0 === null)) &&
        (!(x1 === null)) &&
        al_truthy(xaAirOptShl3OkP(bad, v0)) &&
        al_truthy(xaAirOptShl3OkP(bad, v1)))) {
        return [op, [sym("var"), x0], [sym("var"), x1]];
      } else {
        return null;
      }
    }
  }
}

/** Tracks `hdr:`, `sub:`, `shl3:` keys in dom-prop `ptr-m` and `val`-typed length-load `[0, 2^60-1]` intervals in `srng`. */
function xaAirOptDpTrackI64(d0, op, args, valtbl, ptrM, srng) {
  if ((al_equal(op, "l.load") &&
    pairp(args) &&
    pairp(tail(args)) &&
    pairp(tail(tail(args))) &&
    al_eq(xaAirVOpTag(head(args)), sym("imm-type")) &&
    al_equal(al_str(xaAirVOpArg1(head(args))), "i64") &&
    al_eq(xaAirVOpTag(head(tail(args))), sym("var")) &&
    al_eq(xaAirVOpTag(nth(2n, args)), sym("imm-i")))) {
    const v = xaAirVOpArg1(head(tail(args)));
    const rv = xaAirOptDpRefGet(v, ptrM);
    const off = xaAirVOpArg1(nth(2n, args));
    if ((!(al_truthy(xaAirVTypeIsP(xaAirVValType(v, valtbl), "val"))))) {
      return null;
    } else if (al_equal(off, -5n)) {
      return cons(mapPut(ptrM, ("hdr:" + d0), rv), srng);
    } else if ((al_equal(off, 3n) &&
      (((al_len(ptrM) > 0n) && (ptrM.has(("s104:" + v)) || ptrM.has(("s104:" + rv)))) ||
        al_truthy(xaAirOptLSrLenLoadFit61P(args, valtbl))))) {
      return cons(ptrM, mapPut(srng, d0, cons(0n, 1152921504606846975n)));
    } else if ((al_equal(off, 6n) && al_truthy(xaAirOptLSrLenLoadFit61P(args, valtbl)))) {
      return cons(ptrM, mapPut(srng, d0, cons(0n, 1152921504606846975n)));
    } else {
      return null;
    }
  } else if ((al_equal(op, "l.and") && (al_len(ptrM) > 0n) && pairp(args) && pairp(tail(args)))) {
    const a = head(args);
    const b = head(tail(args));
    const ta = xaAirVOpTag(a);
    const tb = xaAirVOpTag(b);
    const hn = ((al_eq(ta, sym("var")) && al_eq(tb, sym("imm-i")) && al_equal(xaAirVOpArg1(b), 248n)) ? xaAirVOpArg1(a) : ((al_eq(tb, sym("var")) && al_eq(ta, sym("imm-i")) && al_equal(xaAirVOpArg1(a), 248n)) ? xaAirVOpArg1(b) : null));
    const v = ((hn === null) ? null : (ptrM.get(("hdr:" + hn)) ?? null));
    if ((v === null)) {
      return null;
    } else {
      return cons(mapPut(ptrM, ("sub:" + d0), v), srng);
    }
  } else if ((al_equal(op, "l.shl") &&
    pairp(args) &&
    pairp(tail(args)) &&
    al_eq(xaAirVOpTag(head(args)), sym("var")) &&
    al_eq(xaAirVOpTag(head(tail(args))), sym("imm-i")) &&
    al_equal(xaAirVOpArg1(head(tail(args))), 3n) &&
    al_truthy(xaAirOptDpSrngFit61P(xaAirVOpArg1(head(args)), srng)))) {
    return cons(mapPut(ptrM, ("shl3:" + d0), xaAirVOpArg1(head(args))), srng);
  } else {
    return null;
  }
}

/** Records `s104:<v>` in dom-prop `ptr-m` along the edge where `(hdr & 248)` equals a fixed-length vector subtag. */
function xaAirOptDpSub104Edge(cinfo, ptrM) {
  if (((al_len(ptrM) === 0n) || (!pairp(cinfo)))) {
    return ptrM;
  } else {
    const a = nth(1n, cinfo);
    const b = nth(2n, cinfo);
    const ta = xaAirVOpTag(a);
    const tb = xaAirVOpTag(b);
    const sn = ((al_eq(ta, sym("var")) &&
      al_eq(tb, sym("imm-i")) &&
      al_truthy(xaAirOptDpVecSubtagP(xaAirVOpArg1(b)))) ? xaAirVOpArg1(a) : ((al_eq(tb, sym("var")) &&
      al_eq(ta, sym("imm-i")) &&
      al_truthy(xaAirOptDpVecSubtagP(xaAirVOpArg1(a)))) ? xaAirVOpArg1(b) : null));
    const v = ((sn === null) ? null : (ptrM.get(("sub:" + sn)) ?? null));
    if ((v === null)) {
      return ptrM;
    } else {
      return mapPut(ptrM, ("s104:" + v), true);
    }
  }
}

/** True when `blks[b..nb)` has a post-DCE empty `(jump _)` passthrough or same-target `(br _ T T)` worth cascading. */
/** @param {readonly unknown[]} blks @param {bigint} b @param {bigint} nb */
function xaAirOptLCanCascadeP(blks, b, nb) {
  if ((b >= nb)) {
    return null;
  } else {
    const blk = al_vec_ref(blks, b);
    const tm = xaAirBlkTerm(blk);
    if (((!(tm === null)) &&
      al_truthy((() => {
        const top = al_str(xaAirTermOp(tm));
        return (
          ((al_len(xaAirBlkInsts(blk)) === 0n) && al_equal(top, "jump"))
            ? true
            : (
              al_equal(top, "br")
                ? (() => {
                  const as = xaAirTermArgs(tm);
                  return (
                    pairp(as) &&
                    (pairp(tail(as)) && (pairp(tail(tail(as))) && al_equal(nth(1n, as), nth(2n, as))))
                  );
                })()
                : null
            )
        );
      })()))) {
      return true;
    } else {
      return xaAirOptLCanCascadeP(blks, al_wrap((b + 1n)), nb);
    }
  }
}

/** Runs up to `rem` quick post-DCE jump-thread/prune/DCE cleanup rounds to cascade collapsed dead-branch blocks. */
/** @param {bigint} rem */
function xaAirOptLPostDceCascade(blks, blkidx, chg, hasHnd, hasHcase, rem) {
  if ((rem <= 0n)) {
    return [blks, blkidx, chg];
  } else {
    const tr = xaAirOptLJumpThreadCoreOpt(blks, hasHcase);
    if ((tail(tr) === null)) {
      return [blks, blkidx, chg];
    } else {
      const pr = xaAirOptPruneUnreachableWithRpo(head(tr), blkidx, null);
      const dr = xaAirOptDceAfterPrune(pr, (al_truthy(hasHnd) ? hasHnd : hasHcase));
      return xaAirOptLPostDceCascade(head(dr), nth(1n, pr), true, hasHnd, hasHcase, al_wrap((rem - 1n)));
    }
  }
}

/** True when `v` is an exact signed 32-bit integer immediate encodable in x86-64 `tc_store_imm` (op 150). */
// local
function xaBeX64OvfI32P(v) {
  return (
    numberp(v) &&
    (al_bool((!f64p(v))) && (al_bool((v >= -2147483648n)) && al_bool((v <= 2147483647n))))
  );
}

/** Delete any `[rbp+k]` entry in `m` whose 8-byte range overlaps `[off, off+8)`. */
// local
function xaBeX64OvfDelOverlap(keys, off, m) {
  if ((keys === null)) {
    return m;
  } else {
    const k = head(keys);
    const d = al_wrap((k - off));
    return xaBeX64OvfDelOverlap(tail(keys), off, (((d > -8n) && (d < 8n)) ? mapDel(m, k) : m));
  }
}

/** Collect all local label definitions `(0 lbl)` in `xs` into map `defs`. */
// local
function xaBeX64OvfCollectDefs(xs, defs) {
  if ((xs === null)) {
    return defs;
  } else {
    const ins = head(xs);
    return xaBeX64OvfCollectDefs(tail(xs), ((head(ins) === 0n) ? mapPut(defs, nth(1n, ins), true) : defs));
  }
}

/** True when `(7 tgt)` or `(9 tgt)` targets an external symbol that never reads `r11` as a live input. */
function xaBeX64R11ExtClobberP(tgt, defs) {
  return (
    stringp(tgt) &&
    (
      al_bool((!defs.has(tgt))) &&
      (
        al_bool((!(al_equal(tgt, "rt_tail_guard")))) &&
        (
          al_bool((!(al_equal(tgt, "rt_tail_guard_chk")))) &&
          al_bool((stringFind(tgt, "_r11", 0n) < 0n))
        )
      )
    )
  );
}

/** True when `r11` (scratch reg 11) is provably dead at the head of `xs` (overwritten or clobbered before any read). */
// local
function xaBeX64R11DeadAtP(xs, defs) {
  if ((xs === null)) {
    return null;
  } else {
    const ins = head(xs);
    const op = head(ins);
    if (((op === 2n) && (nth(1n, ins) === 11n) && (!(nth(2n, ins) === 11n)))) {
      return true;
    } else if (((op === 1n) && (nth(1n, ins) === 11n) && (!(nth(2n, ins) === 11n)))) {
      return true;
    } else if ((((op === 4n) || (op === 70n)) && (nth(1n, ins) === 11n))) {
      return true;
    } else if ((op === 21n)) {
      return true;
    } else if (((op === 9n) || (op === 7n))) {
      return xaBeX64R11ExtClobberP(nth(1n, ins), defs);
    } else if (((op === 150n) ||
      ((op === 1n) && (!(nth(2n, ins) === 11n))) ||
      ((op === 2n) && (!(nth(1n, ins) === 11n)) && (!(nth(2n, ins) === 11n))) ||
      ((op === 4n) && (!(nth(1n, ins) === 11n))) ||
      ((op === 70n) && (!(nth(1n, ins) === 11n))) ||
      ((op === 71n) && (!(nth(2n, ins) === 11n))) ||
      ((op === 3n) && (!(nth(1n, ins) === 11n)) && (!(nth(3n, ins) === 11n))) ||
      ((op === 137n) && (!(nth(1n, ins) === 11n))) ||
      ((op === 31n) && (!(nth(1n, ins) === 11n))) ||
      ((op === 10n) && (!(nth(1n, ins) === 11n))))) {
      return xaBeX64R11DeadAtP(tail(xs), defs);
    } else {
      return null;
    }
  }
}

/** Collect consecutive `(71 tc-off 11)` stores into `tc[512..]` at the head of `xs`, returning `(rev-offs . rest)`. */
// local
function xaBeX64OvfTakeR11Tcstores(xs, acc) {
  if ((pairp(xs) &&
    al_truthy((() => {
      const ins = head(xs);
      return (
        al_bool((head(ins) === 71n)) &&
        (al_bool((nth(1n, ins) >= 512n)) && al_bool((nth(2n, ins) === 11n)))
      );
    })()))) {
    return xaBeX64OvfTakeR11Tcstores(tail(xs), cons(nth(1n, head(xs)), acc));
  } else {
    return cons(acc, xs);
  }
}

/** Emit `(150 tc-off imm)` for each offset in reversed `offs`, prepending onto `acc`. */
// local
function xaBeX64OvfEmitImm150s(offs, imm, acc) {
  if ((offs === null)) {
    return acc;
  } else {
    return xaBeX64OvfEmitImm150s(tail(offs), imm, cons([150n, head(offs), imm], acc));
  }
}

/** Fail-closed check: true only when `ins` cannot modify `rbp` (reg 5), escape a frame address, or store into `[rbp-k]`. */
// local
function xaBeX64OvfSlotSafeP(op, ins) {
  const u = xaBeX64LvScRwMask(ins, 0n);
  if (((op === 2n) && (nth(2n, ins) === 5n))) {
    return al_bool((!(nth(1n, ins) === 5n)));
  } else if (((u >= 0n) && ((u & 32n) === 0n))) {
    return true;
  } else if (((op === 75n) ||
    (op === 82n) ||
    (op === 83n) ||
    (op === 85n) ||
    (op === 86n) ||
    (op === 87n) ||
    (op === 88n) ||
    (op === 89n) ||
    (op === 90n) ||
    (op === 91n) ||
    (op === 94n) ||
    (op === 99n) ||
    (op === 100n) ||
    (op === 101n) ||
    (op === 102n) ||
    (op === 116n) ||
    (op === 117n) ||
    (op === 118n) ||
    (op === 119n) ||
    (op === 152n) ||
    (op === 168n) ||
    (op === 179n) ||
    (op === 180n) ||
    (op === 181n) ||
    (op === 184n) ||
    (op === 185n) ||
    (op === 186n) ||
    (op === 191n) ||
    (op === 192n) ||
    (op === 193n) ||
    (op === 194n) ||
    (op === 195n) ||
    ((op >= 198n) && (op <= 206n)) ||
    (op === 208n) ||
    (op === 209n) ||
    ((op >= 212n) && (op <= 226n)) ||
    (op === 262n) ||
    (op === 264n) ||
    (op === 265n))) {
    return true;
  } else if (((op === 79n) || (op === 81n) || (op === 92n) || (op === 95n) || (op === 97n) || (op === 114n))) {
    return al_bool((!(nth(2n, ins) === 5n)));
  } else if (((op === 57n) ||
    (op === 58n) ||
    (op === 63n) ||
    (op === 64n) ||
    (op === 65n) ||
    (op === 66n) ||
    (op === 67n) ||
    (op === 80n) ||
    (op === 84n) ||
    (op === 93n) ||
    (op === 137n) ||
    (op === 138n) ||
    (op === 183n) ||
    (op === 207n) ||
    (op === 238n))) {
    return al_bool((!(nth(1n, ins) === 5n)));
  } else {
    return null;
  }
}

/** Straight-line scan folding caller `(2 11 5 off); (71 tc-off 11)+` directly into `(150 tc-off imm)+` when `[rbp+off]` holds `imm`. */
// local
function xaBeX64FwdImmOvfLoop(xs, safeSlotMin, defs, regM, slotM, acc, chg) {
  if ((xs === null)) {
    return cons((al_truthy(chg) ? reverse(acc) : null), chg);
  } else {
    const ins = head(xs);
    const op = head(ins);
    const r1 = tail(xs);
    if (((op === 2n) && (nth(1n, ins) === 11n) && (nth(2n, ins) === 5n) && slotM.has(nth(3n, ins)))) {
      const imm = (slotM.get(nth(3n, ins)) ?? null);
      const tk = xaBeX64OvfTakeR11Tcstores(r1, null);
      const offs = head(tk);
      const rest = tail(tk);
      if ((pairp(offs) && al_truthy(xaBeX64R11DeadAtP(rest, defs)))) {
        return xaBeX64FwdImmOvfLoop(rest, safeSlotMin, defs, mapDel(regM, 11n), slotM, xaBeX64OvfEmitImm150s(reverse(offs), imm, acc), true);
      } else {
        return xaBeX64FwdImmOvfLoop(r1, safeSlotMin, defs, mapPut(regM, 11n, imm), slotM, cons(ins, acc), chg);
      }
    } else if (((op === 142n) && (nth(1n, ins) === 5n) && (nth(2n, ins) < 0n) && (nth(2n, ins) >= safeSlotMin))) {
      const off = nth(2n, ins);
      const imm = nth(3n, ins);
      const sm0 = xaBeX64OvfDelOverlap(mapKeys(slotM), off, slotM);
      const sm1 = (al_truthy(xaBeX64OvfI32P(imm)) ? mapPut(sm0, off, imm) : sm0);
      return xaBeX64FwdImmOvfLoop(r1, safeSlotMin, defs, regM, sm1, cons(ins, acc), chg);
    } else if (((op === 3n) && (nth(1n, ins) === 5n) && (nth(2n, ins) < 0n) && (nth(2n, ins) >= safeSlotMin))) {
      const off = nth(2n, ins);
      const src = nth(3n, ins);
      const sm0 = xaBeX64OvfDelOverlap(mapKeys(slotM), off, slotM);
      const sm1 = (regM.has(src) ? mapPut(sm0, off, (regM.get(src) ?? null)) : sm0);
      return xaBeX64FwdImmOvfLoop(r1, safeSlotMin, defs, regM, sm1, cons(ins, acc), chg);
    } else if (((op === 4n) && (!(nth(1n, ins) === 4n)) && (!(nth(1n, ins) === 5n)))) {
      const r = nth(1n, ins);
      const imm = nth(2n, ins);
      const rm1 = (al_truthy(xaBeX64OvfI32P(imm)) ? mapPut(regM, r, imm) : mapDel(regM, r));
      return xaBeX64FwdImmOvfLoop(r1, safeSlotMin, defs, rm1, slotM, cons(ins, acc), chg);
    } else if (((op === 163n) &&
      (nth(1n, ins) === nth(2n, ins)) &&
      (!(nth(1n, ins) === 4n)) &&
      (!(nth(1n, ins) === 5n)))) {
      return xaBeX64FwdImmOvfLoop(r1, safeSlotMin, defs, mapPut(regM, nth(1n, ins), 0n), slotM, cons(ins, acc), chg);
    } else if (((op === 71n) || (op === 150n) || (((op === 3n) || (op === 142n)) && (!(nth(1n, ins) === 5n))))) {
      return xaBeX64FwdImmOvfLoop(r1, safeSlotMin, defs, regM, slotM, cons(ins, acc), chg);
    } else if (al_truthy(xaBeX64OvfSlotSafeP(op, ins))) {
      return xaBeX64FwdImmOvfLoop(r1, safeSlotMin, defs, new Map(), slotM, cons(ins, acc), chg);
    } else {
      return xaBeX64FwdImmOvfLoop(r1, safeSlotMin, defs, new Map(), new Map(), cons(ins, acc), chg);
    }
  }
}

/** Fold caller spilled-immediate overflow-arg loads directly into `(150 tc-off imm)` before dead-slot-stores runs. */
function xaBeX64FwdImmOvfStores(ir, safeSlotMin) {
  if (((ir === null) || (safeSlotMin >= 0n))) {
    return ir;
  } else {
    const defs = xaBeX64OvfCollectDefs(ir, new Map());
    const r = xaBeX64FwdImmOvfLoop(ir, safeSlotMin, defs, new Map(), new Map(), null, null);
    if (al_truthy(tail(r))) {
      return head(r);
    } else {
      return ir;
    }
  }
}

/** True when `lbl` is a known noreturn runtime error/trap target that never returns to clobber `tc[512..]`. */
// local
function xaBeX64TcOvfNoreturnP(lbl) {
  return (
    stringp(lbl) &&
    (
      al_bool((!(al_equal(lbl, "rt_err_i64_msg")))) &&
      (
        (al_bool((al_len(lbl) > 7n)) && al_equal(al_sub(lbl, 0n, 7n), "rt_err_")) ||
        (
          al_equal(lbl, "rt_prim_oob") ||
          (
            al_equal(lbl, "rt_prim_oob_val") ||
            (
              al_equal(lbl, "rt_div_zero") ||
              (
                al_equal(lbl, "rt_sb_cap_err") ||
                (
                  al_equal(lbl, "rt_sb_stack_err") ||
                  (
                    al_equal(lbl, "rt_sandbox_fuel_err") ||
                    (al_equal(lbl, "rt_gc_oom") || (al_equal(lbl, "rt_fatal_str") || al_equal(lbl, "rt_b_error")))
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
 * Fail-closed allowlist: returns nil only when `ins` either leaves `rbp` (reg 5) untouched or accesses it via
 * canonical prologue/epilogue (`push`/`pop`/`mov rbp,rsp`/`mov rsp,rbp`) or aligned 64-bit `[rbp-k]` load/store.
 */
// local
function xaBeX64TcOvfBadRbpOpP(op, ins) {
  const u = xaBeX64LvScRwMask(ins, 0n);
  return al_bool((!(al_truthy(((al_equal(ins, [18n, 5n]) ||
    al_equal(ins, [19n, 5n]) ||
    al_equal(ins, [1n, 5n, 4n]) ||
    al_equal(ins, [1n, 4n, 5n])) ? true : (((op === 2n) && (nth(2n, ins) === 5n)) ? (
    al_bool((!(nth(1n, ins) === 5n))) &&
    (al_bool((nth(3n, ins) < 0n)) && al_bool(((nth(3n, ins) & 7n) === 0n)))
  ) : (((op === 3n) && (nth(1n, ins) === 5n)) ? (
    al_bool((!(nth(3n, ins) === 5n))) &&
    (al_bool((nth(2n, ins) < 0n)) && al_bool(((nth(2n, ins) & 7n) === 0n)))
  ) : (((op === 142n) && (nth(1n, ins) === 5n)) ? (al_bool((nth(2n, ins) < 0n)) && al_bool(((nth(2n, ins) & 7n) === 0n))) : (((u >= 0n) && ((u & 32n) === 0n)) ? true : (((op === 0n) ||
    (op === 5n) ||
    (op === 6n) ||
    (op === 7n) ||
    (op === 8n) ||
    (op === 9n) ||
    (op === 20n) ||
    (op === 21n) ||
    (op === 51n) ||
    (op === 52n) ||
    (op === 54n) ||
    (op === 55n) ||
    (op === 68n) ||
    (op === 75n) ||
    (op === 82n) ||
    (op === 83n) ||
    (op === 85n) ||
    (op === 86n) ||
    (op === 87n) ||
    (op === 88n) ||
    (op === 89n) ||
    (op === 90n) ||
    (op === 91n) ||
    (op === 94n) ||
    (op === 99n) ||
    (op === 100n) ||
    (op === 101n) ||
    (op === 102n) ||
    (op === 116n) ||
    (op === 117n) ||
    (op === 118n) ||
    (op === 119n) ||
    (op === 152n) ||
    (op === 168n) ||
    (op === 179n) ||
    (op === 180n) ||
    (op === 181n) ||
    (op === 184n) ||
    (op === 185n) ||
    (op === 186n) ||
    (op === 191n) ||
    (op === 192n) ||
    (op === 193n) ||
    (op === 194n) ||
    (op === 195n) ||
    ((op >= 198n) && (op <= 206n)) ||
    (op === 208n) ||
    (op === 209n) ||
    ((op >= 212n) && (op <= 226n)) ||
    (op === 243n) ||
    (op === 244n) ||
    (op === 262n) ||
    (op === 264n) ||
    (op === 265n)) ? true : (((op === 18n) ||
    (op === 19n) ||
    (op === 57n) ||
    (op === 58n) ||
    (op === 63n) ||
    (op === 64n) ||
    (op === 65n) ||
    (op === 66n) ||
    (op === 67n) ||
    (op === 80n) ||
    (op === 84n) ||
    (op === 93n) ||
    (op === 96n) ||
    (op === 98n) ||
    (op === 115n) ||
    (op === 137n) ||
    (op === 138n) ||
    (op === 151n) ||
    (op === 183n) ||
    (op === 207n) ||
    (op === 238n)) ? al_bool((!(nth(1n, ins) === 5n))) : (((op === 17n) ||
    (op === 79n) ||
    (op === 81n) ||
    (op === 92n) ||
    (op === 95n) ||
    (op === 97n) ||
    (op === 114n)) ? al_bool((!(nth(2n, ins) === 5n))) : (((op === 29n) || (op === 30n) || (op === 69n) || (op === 78n) || (op === 139n) || (op === 189n)) ? (al_bool((!(nth(1n, ins) === 5n))) && al_bool((!(nth(2n, ins) === 5n)))) : null)))))))))))));
}

/** Build CFG adjacency map `lbl -> succ-lbls` for local labels in `ir` to prove true acyclicity (cold-to-epilogue jumps ok). */
// local
function xaBeX64TcOvfCfgBuild(xs, curLbl, defs, succsM) {
  if ((xs === null)) {
    return succsM;
  } else {
    const ins = head(xs);
    const op = head(ins);
    const r1 = tail(xs);
    if ((op === 0n)) {
      const nlbl = nth(1n, ins);
      const sm1 = ((curLbl === null) ? succsM : mapPut(succsM, curLbl, cons(nlbl, (succsM.get(curLbl) ?? null))));
      return xaBeX64TcOvfCfgBuild(r1, nlbl, defs, sm1);
    } else if (((op === 5n) || (op === 6n))) {
      const tgt = nth(2n, ins);
      const sm1 = (
        ((!(curLbl === null)) && defs.has(tgt))
          ? mapPut(succsM, curLbl, cons(tgt, (succsM.get(curLbl) ?? null)))
          : succsM
      );
      return xaBeX64TcOvfCfgBuild(r1, curLbl, defs, sm1);
    } else if (((op === 7n) || (op === 8n))) {
      const tgt = nth(1n, ins);
      const sm1 = (
        ((!(curLbl === null)) && defs.has(tgt))
          ? mapPut(succsM, curLbl, cons(tgt, (succsM.get(curLbl) ?? null)))
          : succsM
      );
      return xaBeX64TcOvfCfgBuild(r1, null, defs, sm1);
    } else if (((op === 21n) || (op === 9n))) {
      return xaBeX64TcOvfCfgBuild(r1, null, defs, succsM);
    } else {
      return xaBeX64TcOvfCfgBuild(r1, curLbl, defs, succsM);
    }
  }
}

/** Iterative three-color DFS (1=gray, 2=black) verifying a local IR CFG has zero cycles. */
// local
function xaBeX64TcOvfDfs(stk, color, succsM) {
  if ((stk === null)) {
    return cons(true, color);
  } else {
    const top = head(stk);
    const u = head(top);
    const rem = tail(top);
    if ((rem === null)) {
      return xaBeX64TcOvfDfs(tail(stk), mapPut(color, u, 2n), succsM);
    } else {
      const v = head(rem);
      const nstk = cons(cons(u, tail(rem)), tail(stk));
      const vc = (color.get(v) ?? null);
      if (al_equal(vc, 1n)) {
        return cons(null, color);
      } else if (al_equal(vc, 2n)) {
        return xaBeX64TcOvfDfs(nstk, color, succsM);
      } else {
        return xaBeX64TcOvfDfs(cons(cons(v, (succsM.get(v) ?? null)), nstk), mapPut(color, v, 1n), succsM);
      }
    }
  }
}

/** Run three-color cycle detection across all local labels in `ks`. */
// local
function xaBeX64TcOvfAcyclicP(ks, color, succsM) {
  if ((ks === null)) {
    return true;
  } else if ((!((color.get(head(ks)) ?? null) === null))) {
    return xaBeX64TcOvfAcyclicP(tail(ks), color, succsM);
  } else {
    const u = head(ks);
    const r = xaBeX64TcOvfDfs([cons(u, (succsM.get(u) ?? null))], mapPut(color, u, 1n), succsM);
    if ((head(r) === null)) {
      return null;
    } else {
      return xaBeX64TcOvfAcyclicP(tail(ks), tail(r), succsM);
    }
  }
}

/** Whole-function safety scan for acyclic call-free uncounted direct-TC overflow-arg reads; returns `(defs ref-lbls wr-cnt bad-slot)` or nil. */
// local
function xaBeX64TcOvfScan(xs, seenLbls, refLbls, wrCnt, badSlot, hasOvf) {
  if ((xs === null)) {
    if (al_truthy(hasOvf)) {
      return [seenLbls, refLbls, wrCnt, badSlot];
    } else {
      return null;
    }
  } else {
    const ins = head(xs);
    const op = head(ins);
    if (((op === 53n) || (op === 59n) || (op === 60n) || (op === 177n) || (op === 178n))) {
      return null;
    } else if (((op === 9n) && (!(al_truthy(xaBeX64TcOvfNoreturnP(nth(1n, ins))))))) {
      return null;
    } else if ((((op === 71n) || (op === 150n)) && (nth(1n, ins) >= 512n))) {
      return null;
    } else if (((op === 70n) && (nth(2n, ins) === 0n))) {
      return null;
    } else if (al_truthy(xaBeX64TcOvfBadRbpOpP(op, ins))) {
      return null;
    } else if ((op === 0n)) {
      return xaBeX64TcOvfScan(tail(xs), mapPut(seenLbls, nth(1n, ins), true), refLbls, wrCnt, badSlot, hasOvf);
    } else if (((op === 5n) || (op === 6n))) {
      return xaBeX64TcOvfScan(tail(xs), seenLbls, mapPut(refLbls, nth(2n, ins), true), wrCnt, badSlot, hasOvf);
    } else if (((op === 7n) || (op === 8n))) {
      return xaBeX64TcOvfScan(tail(xs), seenLbls, mapPut(refLbls, nth(1n, ins), true), wrCnt, badSlot, hasOvf);
    } else if (((op === 70n) && (nth(2n, ins) >= 512n))) {
      return xaBeX64TcOvfScan(tail(xs), seenLbls, refLbls, wrCnt, badSlot, true);
    } else if (((op === 3n) && (nth(1n, ins) === 5n) && (nth(2n, ins) < 0n))) {
      const disp = nth(2n, ins);
      if ((!((disp & 7n) === 0n))) {
        return null;
      } else {
        const prev = (wrCnt.get(disp) ?? null);
        return xaBeX64TcOvfScan(tail(xs), seenLbls, refLbls, mapPut(wrCnt, disp, ((prev === null) ? 1n : al_wrap((prev + 1n)))), badSlot, hasOvf);
      }
    } else if (((op === 2n) && (nth(2n, ins) === 5n) && (nth(3n, ins) < 0n))) {
      if ((!((nth(3n, ins) & 7n) === 0n))) {
        return null;
      } else {
        return xaBeX64TcOvfScan(tail(xs), seenLbls, refLbls, wrCnt, badSlot, hasOvf);
      }
    } else if (((op === 142n) && (nth(1n, ins) === 5n) && (nth(2n, ins) < 0n))) {
      return xaBeX64TcOvfScan(tail(xs), seenLbls, refLbls, wrCnt, mapPut(badSlot, nth(2n, ins), true), hasOvf);
    } else {
      return xaBeX64TcOvfScan(tail(xs), seenLbls, refLbls, wrCnt, badSlot, hasOvf);
    }
  }
}

/** Walk the straight-line entry dominator prefix to map single-write `[rbp+disp]` overflow-arg spill slots to `tc[off]`. */
// local
function xaBeX64TcOvfFindSlots(xs, refLbls, wrCnt, badSlot, regM, slotM) {
  if ((xs === null)) {
    return slotM;
  } else {
    const ins = head(xs);
    const op = head(ins);
    if (((op === 7n) || (op === 8n) || (op === 9n) || (op === 21n))) {
      return slotM;
    } else if (((op === 0n) && refLbls.has(nth(1n, ins)))) {
      return slotM;
    } else if (((op === 70n) && (nth(2n, ins) >= 512n))) {
      return xaBeX64TcOvfFindSlots(tail(xs), refLbls, wrCnt, badSlot, mapPut(regM, nth(1n, ins), nth(2n, ins)), slotM);
    } else if (((op === 2n) && (nth(2n, ins) === 5n) && slotM.has(nth(3n, ins)))) {
      return xaBeX64TcOvfFindSlots(tail(xs), refLbls, wrCnt, badSlot, mapPut(regM, nth(1n, ins), (slotM.get(nth(3n, ins)) ?? null)), slotM);
    } else if ((op === 1n)) {
      const dst = nth(1n, ins);
      const src = nth(2n, ins);
      const rm1 = (regM.has(src) ? mapPut(regM, dst, (regM.get(src) ?? null)) : mapDel(regM, dst));
      return xaBeX64TcOvfFindSlots(tail(xs), refLbls, wrCnt, badSlot, rm1, slotM);
    } else if (((op === 3n) && (nth(1n, ins) === 5n) && (nth(2n, ins) < 0n))) {
      const disp = nth(2n, ins);
      const src = nth(3n, ins);
      const sm1 = (
        ((!badSlot.has(disp)) && al_equal((wrCnt.get(disp) ?? null), 1n) && regM.has(src))
          ? mapPut(slotM, disp, (regM.get(src) ?? null))
          : slotM
      );
      return xaBeX64TcOvfFindSlots(tail(xs), refLbls, wrCnt, badSlot, regM, sm1);
    } else if (((op === 0n) ||
      (op === 5n) ||
      (op === 6n) ||
      (op === 10n) ||
      (op === 22n) ||
      (op === 28n) ||
      (op === 150n) ||
      (op === 71n) ||
      (op === 18n) ||
      (op === 20n) ||
      (op === 142n) ||
      (op === 3n))) {
      return xaBeX64TcOvfFindSlots(tail(xs), refLbls, wrCnt, badSlot, regM, slotM);
    } else if (((op === 2n) ||
      (op === 4n) ||
      (op === 11n) ||
      (op === 12n) ||
      (op === 16n) ||
      (op === 70n) ||
      ((op >= 23n) && (op <= 27n)) ||
      ((op >= 31n) && (op <= 36n)) ||
      (op === 137n) ||
      (op === 163n))) {
      return xaBeX64TcOvfFindSlots(tail(xs), refLbls, wrCnt, badSlot, mapDel(regM, nth(1n, ins)), slotM);
    } else {
      return xaBeX64TcOvfFindSlots(tail(xs), refLbls, wrCnt, badSlot, new Map(), slotM);
    }
  }
}

/** Drop single-write entry copies into `slot-m` and rewrite every `[rbp+disp]` read directly to `(70 dst off)`. */
// local
function xaBeX64TcOvfRewrite(xs, slotM, lblM, defs, acc) {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const ins = head(xs);
    const op = head(ins);
    const r1 = tail(xs);
    if (((op === 70n) &&
      (nth(1n, ins) === 11n) &&
      (nth(2n, ins) >= 512n) &&
      pairp(r1) &&
      al_truthy((() => {
        const n1 = head(r1);
        return (
          al_bool((head(n1) === 3n)) &&
          (
            al_bool((nth(1n, n1) === 5n)) &&
            (al_bool((nth(3n, n1) === 11n)) && al_bool(slotM.has(nth(2n, n1))))
          )
        );
      })()) &&
      (al_truthy(xaBeX64R11DeadAtP(tail(r1), defs)) ||
        al_truthy(xaBeX64R11DeadCfgP(tail(r1), lblM, defs))))) {
      return xaBeX64TcOvfRewrite(tail(r1), slotM, lblM, defs, acc);
    } else if (((op === 3n) && (nth(1n, ins) === 5n) && slotM.has(nth(2n, ins)))) {
      return xaBeX64TcOvfRewrite(r1, slotM, lblM, defs, acc);
    } else if (((op === 2n) && (nth(2n, ins) === 5n) && slotM.has(nth(3n, ins)))) {
      return xaBeX64TcOvfRewrite(r1, slotM, lblM, defs, cons([70n, nth(1n, ins), (slotM.get(nth(3n, ins)) ?? null)], acc));
    } else {
      return xaBeX64TcOvfRewrite(r1, slotM, lblM, defs, cons(ins, acc));
    }
  }
}

/** Eliminate eager `tc[512..] -> [rbp-k]` prologue/entry copies in acyclic call-free uncounted functions via direct `tc_load` (op 70). */
function xaBeX64TcOvfLeafFwd(ir) {
  if ((ir === null)) {
    return ir;
  } else {
    const sc = xaBeX64TcOvfScan(ir, new Map(), new Map(), new Map(), new Map(), null);
    if ((sc === null)) {
      return ir;
    } else {
      const defs = nth(0n, sc);
      const succsM = xaBeX64TcOvfCfgBuild(ir, null, defs, new Map());
      if ((!(al_truthy(xaBeX64TcOvfAcyclicP(mapKeys(defs), new Map(), succsM))))) {
        return ir;
      } else {
        const slotM = xaBeX64TcOvfFindSlots(ir, nth(1n, sc), nth(2n, sc), nth(3n, sc), new Map(), new Map());
        if ((al_len(slotM) === 0n)) {
          return ir;
        } else {
          return xaBeX64TcOvfRewrite(ir, slotM, xaBeX64TcOvfLblTails(ir), defs, null);
        }
      }
    }
  }
}

/** Map each entry parameter name of `params` to its 0-based index (excluding params already annotated `"fix"`). */
// local
/** @param {bigint} idx */
function xaAirIpaFixPidxMap(params, idx, acc) {
  if ((params === null)) {
    return acc;
  } else {
    const p = head(params);
    const nm = xaAirVParamName(p);
    const ty = al_str(xaAirVParamType(p));
    const pf = xaAirVParamFacts(p);
    return xaAirIpaFixPidxMap(tail(params), al_wrap((idx + 1n)), (
      (al_equal(ty, "val") && (!(al_truthy(xaAirVHasFactP(pf, "fix")))))
        ? mapPut(acc, nm, idx)
        : acc
    ));
  }
}

/** Scan entry block instructions for `(h.check (kind fix) (var p))` guards, returning map `param-idx -> t`. */
// local
/** @param {bigint} i @param {bigint} n */
function xaAirIpaFixScanEntry(insts, i, n, pidxM, acc) {
  if ((i >= n)) {
    return acc;
  } else {
    const ins = al_vec_ref(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const args = xaAirInstArgs(ins);
    const nacc = (
      (al_equal(op, "h.check") &&
        pairp(args) &&
        pairp(tail(args)) &&
        al_eq(xaAirVOpTag(head(args)), sym("imm-kind")) &&
        al_equal(xaAirVOpArg1(head(args)), "fix") &&
        al_eq(xaAirVOpTag(head(tail(args))), sym("var")))
        ? (() => {
          const idx = (pidxM.get(xaAirVOpArg1(head(tail(args)))) ?? null);
          if ((idx === null)) {
            return acc;
          } else {
            return mapPut(acc, idx, true);
          }
        })()
        : acc
    );
    return xaAirIpaFixScanEntry(insts, al_wrap((i + 1n)), n, pidxM, nacc);
  }
}

/** Collect pure single-return candidates with `>= 2` entry `h.check fix` param guards and zero entry predecessors into `fn-name -> (fn . fix-idx-m)`. */
// local
function xaAirIpaFixCands(funcs, acc) {
  if ((funcs === null)) {
    return acc;
  } else {
    const fn = head(funcs);
    const blks = xaAirFnBlocks(fn);
    const nb = al_len(blks);
    const blkidx = xaAirFnBlkidx(fn);
    const nacc = (
      (al_truthy(xaAirOptLicmTagP(xaAirFnAttrs(fn), "loop-opt")) &&
        (!(al_truthy(xaAirVHasAttrP(xaAirFnAttrs(fn), "opt-size")))) &&
        (!(al_truthy(xaAirVHasAttrP(xaAirFnAttrs(fn), "wasm-compact")))) &&
        (xaListLen(xaAirFnRets(fn)) === 1n) &&
        (nb >= 1n) &&
        (!(blkidx === null)) &&
        (!al_truthy(xaAirOptHInlineFnForbiddenAttrP(fn))) &&
        (!(al_truthy(xaAirIpaHasHandlerP(blks, 0n, nb)))) &&
        (!(al_truthy(xaAirOptHInlineEntryHasPredP(blks, 0n, nb, blkidx)))))
        ? (() => {
          const blk0 = al_vec_ref(blks, 0n);
          const pidxM = xaAirIpaFixPidxMap(xaAirBlkParams(blk0), 0n, new Map());
          const minFix = ((al_len(pidxM) > 6n) ? 1n : 2n);
          const insts = xaAirBlkInsts(blk0);
          const fm = (
            (al_len(pidxM) < minFix)
              ? new Map()
              : xaAirIpaFixScanEntry(insts, 0n, al_len(insts), pidxM, new Map())
          );
          if ((al_len(fm) >= minFix)) {
            return mapPut(acc, xaAirFnName(fn), cons(fn, fm));
          } else {
            return acc;
          }
        })()
        : acc
    );
    return xaAirIpaFixCands(tail(funcs), nacc);
  }
}

/** Check whether every incoming edge operand in `edges` at param slot `pos` satisfies `xa-air-ipa-fix-op-p`. */
// local
/** @param {bigint} pos @param {bigint} fuel */
function xaAirIpaFixEdgesOkP(edges, pos, blks, vt, incM, fuel) {
  if ((edges === null)) {
    return true;
  } else if (al_truthy((() => {
    const args = head(edges);
    return ((pos < xaListLen(args)) ? xaAirIpaFixOpP(nth(pos, args), blks, vt, incM, fuel) : null);
  })())) {
    return xaAirIpaFixEdgesOkP(tail(edges), pos, blks, vt, incM, fuel);
  } else {
    return null;
  }
}

/** Find 0-based index of `nm` in block parameter list `bparams`, or -1 if absent. */
// local
/** @param {bigint} i */
function xaAirIpaFixBpPos(bparams, nm, i) {
  if ((bparams === null)) {
    return -1n;
  } else if (al_equal(xaAirVParamName(head(bparams)), nm)) {
    return i;
  } else {
    return xaAirIpaFixBpPos(tail(bparams), nm, al_wrap((i + 1n)));
  }
}

/** True when `opnd` is provably `"fix"` in `caller` (fixnum immediate, `"fix"` fact, fix-producing op, or all-fix phi). */
// local
/** @param {bigint} fuel */
function xaAirIpaFixOpP(opnd, blks, vt, incM, fuel) {
  const tag = xaAirVOpTag(opnd);
  if (al_eq(tag, sym("imm-i"))) {
    const v = xaAirVOpArg1(opnd);
    return (numberp(v) ? ((!f64p(v)) ? xaAirLFixnumFits(v) : null) : null);
  } else if (al_eq(tag, sym("var"))) {
    const vn = xaAirVOpArg1(opnd);
    const ve = (vt.get(vn) ?? null);
    if ((ve === null)) {
      return null;
    } else if (al_truthy(xaAirVHasFactP(nth(2n, ve), "fix"))) {
      return true;
    } else if (((nth(3n, ve) >= 0n) && (nth(4n, ve) >= 0n))) {
      const ins = al_vec_ref(xaAirBlkInsts(al_vec_ref(blks, nth(3n, ve))), nth(4n, ve));
      const op = al_str(xaAirInstOp(ins));
      const args = xaAirInstArgs(ins);
      return (
        al_equal(xaAirOptHDefProvenFact(op, args), "fix") ||
        (
          al_equal(op, "h.check") &&
          (
            pairp(args) &&
            (al_eq(xaAirVOpTag(head(args)), sym("imm-kind")) && al_equal(xaAirVOpArg1(head(args)), "fix"))
          )
        )
      );
    } else if (((fuel > 0n) && (nth(3n, ve) > 0n) && (nth(4n, ve) < 0n))) {
      const blk = al_vec_ref(blks, nth(3n, ve));
      const pos = xaAirIpaFixBpPos(xaAirBlkParams(blk), vn, 0n);
      const eds = (incM.get(xaAirBlkName(blk)) ?? null);
      return (
        (!(al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler"))))
          ? (
            (pos >= 0n)
              ? (pairp(eds) ? xaAirIpaFixEdgesOkP(eds, pos, blks, vt, incM, al_wrap((fuel - 1n))) : null)
              : null
          )
          : null
      );
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** True when every argument index in `fix-idx-m` of `cargs` is provably `"fix"` in `caller`. */
/** @param {bigint} idx */
function xaAirIpaFixArgsOkP(cargs, idx, fixIdxM, blks, vt, incM) {
  if ((cargs === null)) {
    return true;
  } else if ((fixIdxM.has(idx) && (!(al_truthy(xaAirIpaFixOpP(head(cargs), blks, vt, incM, 2n)))))) {
    return null;
  } else {
    return xaAirIpaFixArgsOkP(tail(cargs), al_wrap((idx + 1n)), fixIdxM, blks, vt, incM);
  }
}

/** Annotate entry parameters whose index is in `fix-idx-m` with `"fix"` fact. */
// local
/** @param {bigint} idx */
function xaAirIpaFixAddPfacts(params, idx, fixIdxM, acc) {
  if ((params === null)) {
    return reverse(acc);
  } else {
    const p = head(params);
    const nm = xaAirVParamName(p);
    const ty = xaAirVParamType(p);
    const pf = xaAirVParamFacts(p);
    const np = (
      (fixIdxM.has(idx) && (!(al_truthy(xaAirVHasFactP(pf, "fix")))))
        ? [nm, ty, cons("fix", pf)]
        : p
    );
    return xaAirIpaFixAddPfacts(tail(params), al_wrap((idx + 1n)), fixIdxM, cons(np, acc));
  }
}

/** Allocate a readable fixnum-specialized worker name `<base>__fx` (or `<base>__fx_<id>` on collision in `fm`). */
/** @param {bigint} id */
function xaAirIpaFixFreshName(base, id, fm) {
  const cand = ((id === 0n) ? (base + "__fx") : (base + ("__fx_" + al_str(id))));
  if (fm.has(cand)) {
    return xaAirIpaFixFreshName(base, al_wrap((id + 1n)), fm);
  } else {
    return cand;
  }
}

/** Clone `fn` into a private specialized worker `new-name` with `"fix"` facts on all checked entry parameters. */
function xaAirIpaFixMakeClone(fn, fixIdxM, newName) {
  const blks = xaAirFnBlocks(fn);
  const nb = al_len(blks);
  const blk0 = al_vec_ref(blks, 0n);
  const nparams = xaAirIpaFixAddPfacts(xaAirBlkParams(blk0), 0n, fixIdxM, null);
  const nblk0 = xaAirMkBlk(
    0n,
    xaAirBlkName(blk0),
    nparams,
    xaAirBlkInsts(blk0),
    xaAirBlkTerm(blk0),
    xaAirBlkAttrs(blk0)
  );
  const nblks = xaAirOptHMergeBlks(blks, 0n, nb, mapPut(new Map(), 0n, nblk0), null);
  const nattrs = cons([sym("ipa-owner"), xaAirIpaOriginName(fn)], xaAirIpaStripCloneAttrs(xaAirFnAttrs(fn), null));
  const cfn = xaAirMkFn(
    newName,
    nparams,
    xaAirFnRets(fn),
    xaAirFnEffects(fn),
    xaAirFnCaps(fn),
    nblks,
    xaAirFnValtbl(fn),
    xaAirFnValord(fn),
    xaAirFnBlkidx(fn),
    nattrs
  );
  return xaAirOptRebuildFn(cfn, nblks);
}

/** Rewrite eligible direct `call` instructions in one block to target `"fix"`-specialized clones (cap 64 clones/module). */
// local
/** @param {bigint} i @param {bigint} n */
function xaAirIpaFixRwInsts(insts, i, n, callerNm, blks, vt, incM, cands, st, acc, chg) {
  if ((i >= n)) {
    return [(al_truthy(chg) ? xaAirListToVec(reverse(acc)) : insts), st, chg];
  } else {
    const ins = al_vec_ref(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const args = xaAirInstArgs(ins);
    const attrs = xaAirInstAttrs(ins);
    const cn = (
      (al_equal(op, "call") &&
        pairp(args) &&
        al_eq(xaAirVOpTag(head(args)), sym("imm-sym")) &&
        (!(al_truthy(xaAirVHasAttrP(attrs, "noinline")))) &&
        (!(al_truthy(xaAirVHasAttrP(attrs, "ret-guard")))) &&
        (!(al_truthy(xaAirVHasAttrP(attrs, "unique")))))
        ? al_str(xaAirVOpArg1(head(args)))
        : null
    );
    const ent = (((cn === null) || al_equal(cn, callerNm)) ? null : (cands.get(cn) ?? null));
    if (((!(ent === null)) &&
      (xaListLen(tail(args)) === xaListLen(xaAirFnParams(head(ent)))) &&
      al_truthy(xaAirIpaFixArgsOkP(tail(args), 0n, tail(ent), blks, vt, incM)))) {
      const clM = nth(0n, st);
      const fm = nth(1n, st);
      const clones = nth(2n, st);
      const cnt = nth(3n, st);
      const existing = (clM.get(cn) ?? null);
      if ((!(existing === null))) {
        const nins = xaAirMkInst(
          xaAirInstDsts(ins),
          op,
          cons([sym("imm-sym"), existing], tail(args)),
          xaAirInstFacts(ins),
          xaAirInstSrc(ins),
          attrs
        );
        return xaAirIpaFixRwInsts(insts, al_wrap((i + 1n)), n, callerNm, blks, vt, incM, cands, st, cons(nins, acc), true);
      } else if ((cnt >= 64n)) {
        return xaAirIpaFixRwInsts(insts, al_wrap((i + 1n)), n, callerNm, blks, vt, incM, cands, st, cons(ins, acc), chg);
      } else {
        const newNm = xaAirIpaFixFreshName(cn, 0n, fm);
        const cfn = xaAirIpaFixMakeClone(head(ent), tail(ent), newNm);
        const nst = [mapPut(clM, cn, newNm), mapPut(fm, newNm, cfn), cons(cfn, clones), al_wrap((cnt + 1n))];
        const nins = xaAirMkInst(
          xaAirInstDsts(ins),
          op,
          cons([sym("imm-sym"), newNm], tail(args)),
          xaAirInstFacts(ins),
          xaAirInstSrc(ins),
          attrs
        );
        return xaAirIpaFixRwInsts(insts, al_wrap((i + 1n)), n, callerNm, blks, vt, incM, cands, nst, cons(nins, acc), true);
      }
    } else {
      return xaAirIpaFixRwInsts(insts, al_wrap((i + 1n)), n, callerNm, blks, vt, incM, cands, st, cons(ins, acc), chg);
    }
  }
}

/** Rewrite all blocks of one caller function for `xa-air-ipa-spec-fixnum`. */
// local
/** @param {bigint} b @param {bigint} nb */
function xaAirIpaFixRwBlks(blks, b, nb, callerNm, vt, incM, cands, st, acc, chg) {
  if ((b >= nb)) {
    return [(al_truthy(chg) ? xaAirListToVec(reverse(acc)) : blks), st, chg];
  } else {
    const blk = al_vec_ref(blks, b);
    const insts = xaAirBlkInsts(blk);
    const r = xaAirIpaFixRwInsts(insts, 0n, al_len(insts), callerNm, blks, vt, incM, cands, st, null, null);
    const rt = xaAirIpaFixRwTerm(xaAirBlkTerm(blk), callerNm, blks, vt, incM, cands, nth(1n, r));
    const bchg = al_or(nth(2n, r), () => nth(2n, rt));
    const nblk = (
      al_truthy(bchg)
        ? xaAirMkBlk(b, xaAirBlkName(blk), xaAirBlkParams(blk), nth(0n, r), nth(0n, rt), xaAirBlkAttrs(blk))
        : blk
    );
    return xaAirIpaFixRwBlks(blks, al_wrap((b + 1n)), nb, callerNm, vt, incM, cands, nth(1n, rt), cons(nblk, acc), (al_truthy(chg) ? chg : bchg));
  }
}

/** True when `blks[b..nb)` contains any direct `call` or `tailcall` targeting a candidate in `cands`. */
// local
/** @param {bigint} b @param {bigint} nb */
function xaAirIpaFixHasSiteP(blks, b, nb, callerNm, cands) {
  if ((b >= nb)) {
    return null;
  } else if ((al_truthy(xaAirOptHInlineInstsSiteP(xaAirBlkInsts(al_vec_ref(blks, b)), 0n, al_len(xaAirBlkInsts(al_vec_ref(blks, b))), cands, callerNm)) ||
    al_truthy(xaAirIpaFixTermSiteP(xaAirBlkTerm(al_vec_ref(blks, b)), cands, callerNm)))) {
    return true;
  } else {
    return xaAirIpaFixHasSiteP(blks, al_wrap((b + 1n)), nb, callerNm, cands);
  }
}

/** Loop over all module functions rewriting provably-`"fix"` calls to specialized clones. */
// local
function xaAirIpaFixFnsLoop(fns, cands, st, acc, chg) {
  if ((fns === null)) {
    return [reverse(acc), st, chg];
  } else {
    const fn = head(fns);
    const blks = xaAirFnBlocks(fn);
    const nb = al_len(blks);
    const nm = xaAirFnName(fn);
    if ((!(al_truthy(xaAirIpaFixHasSiteP(blks, 0n, nb, nm, cands))))) {
      return xaAirIpaFixFnsLoop(tail(fns), cands, st, cons(fn, acc), chg);
    } else {
      const incM = xaAirIpaCollectInc(blks, 0n, nb, new Map());
      const r = xaAirIpaFixRwBlks(blks, 0n, nb, nm, xaAirFnValtbl(fn), incM, cands, st, null, null);
      const nfn = (al_truthy(nth(2n, r)) ? xaAirOptRebuildFn(fn, nth(0n, r)) : fn);
      return xaAirIpaFixFnsLoop(tail(fns), cands, nth(1n, r), cons(nfn, acc), (al_truthy(chg) ? chg : nth(2n, r)));
    }
  }
}

/** Count how many call-site operands in `cargs` are compile-time constants (`h.const` / imm) in `vt`. */
/** @param {bigint} acc */
function xaAirOptHInlineConstArgs(cargs, vt, acc) {
  if ((cargs === null)) {
    return acc;
  } else {
    const op = head(cargs);
    const tag = xaAirVOpTag(op);
    const isC = ((al_eq(tag, sym("imm-i")) || al_eq(tag, sym("imm-nil")) || al_eq(tag, sym("imm-t"))) ? true : (al_eq(tag, sym("var")) ? (() => {
      const ve = (vt.get(xaAirVOpArg1(op)) ?? null);
      return (al_bool((!(ve === null))) && al_equal(nth(5n, ve), "h.const"));
    })() : null));
    return xaAirOptHInlineConstArgs(tail(cargs), vt, (al_truthy(isC) ? al_wrap((acc + 1n)) : acc));
  }
}

/**
 * Whole-program `-O2` IPA specialization: clones pure functions with `>= 2` entry `h.check fix` param guards into
 * private `<orig>__fx` workers with `"fix"` param facts for direct call sites passing provably-`"fix"` arguments.
 */
function xaAirIpaSpecFixnum(funcs) {
  const cands = xaAirIpaFixCands(funcs, new Map());
  if ((al_len(cands) === 0n)) {
    return xaAirIpaMarkSvNomv(funcs);
  } else {
    const fm = xaAirSroaFnMap(funcs, new Map());
    const r = xaAirIpaFixFnsLoop(funcs, cands, [new Map(), fm, null, 0n], null, null);
    const out = ((!(al_truthy(nth(2n, r)))) ? funcs : xaAppendFast(nth(0n, r), reverse(nth(2n, nth(1n, r)))));
    return xaAirIpaMarkSvNomv(out);
  }
}

