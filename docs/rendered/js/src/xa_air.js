// [Alien pure view (js) | 292 fns, 0 structs | 0 effectful]
// effects: pmap=3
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

/** List of AIR identifiers, names, tokens, or verifier diagnostic messages. */
/** @typedef {readonly string[]} XaAirStrList */

/** List of AIR integer block IDs or indices. */
/** @typedef {readonly bigint[]} XaAirIntList */

/** String-to-string AIR lookup map alias. */
/** @typedef {ReadonlyMap<string, string>} XaAirStrMap */

/** String-to-integer AIR index map alias (e.g., block-name to block-ID maps). */
/** @typedef {ReadonlyMap<string, bigint>} XaAirIdMap */

/** String membership set alias for AIR passes. */
/** @typedef {ReadonlyMap<string, boolean>} XaAirSet */

/** Integer membership set alias for AIR CFG and verifier passes. */
/** @typedef {ReadonlyMap<bigint, boolean>} XaAirIntSet */

/** Pair of fixnum integers for AIR bounds and counts. */
/** @typedef {[bigint, bigint]} XaAirIntPair */

/** Tagged AIR parse/verify result pair: `(t . val)` on success, `(nil . msg)` on error. */
/** @typedef {[unknown, unknown]} XaAirRes */

/** Checked unary mapping function type for AIR list transformers. */
/** @template A, B @typedef {((a0: A) => B)} XaAirMapper */

/** Wraps a successful AIR parse or verification result in a (t . value) pair. */
/** @returns {XaAirRes} */
function xaAirOk(v) {
  return cons(true, v);
}

/** Constructs a tagged AIR error result (nil . msg) for uniform failure propagation. */
/** @returns {XaAirRes} */
function xaAirErr(msg) {
  return cons(null, msg);
}

/** Tests whether an AIR result pair represents an error (car is nil). */
/** @param {XaAirRes} res @returns {boolean} */
function xaAirErrP(res) {
  return al_bool((head(res) === null));
}

/**
 * Converts a Lisp list into a fixed-length vector, handling the empty-list case. Lists of up to 16 elements build the
 * vector with one direct `vec` call: `apply` on the variadic `vec` walks the list twice and allocates twice.
 */
/** @param {readonly unknown[]} xs @returns {readonly unknown[]} */
function xaAirListToVec(xs) {
  if ((xs === null)) {
    return [];
  } else {
    const t1 = tail(xs);
    if ((t1 === null)) {
      return [head(xs)];
    } else {
      const t2 = tail(t1);
      if ((t2 === null)) {
        return [head(xs), head(t1)];
      } else {
        const t3 = tail(t2);
        if ((t3 === null)) {
          return [head(xs), head(t1), head(t2)];
        } else {
          const t4 = tail(t3);
          if ((t4 === null)) {
            return [head(xs), head(t1), head(t2), head(t3)];
          } else {
            const t5 = tail(t4);
            if ((t5 === null)) {
              return [head(xs), head(t1), head(t2), head(t3), head(t4)];
            } else {
              const t6 = tail(t5);
              if ((t6 === null)) {
                return [head(xs), head(t1), head(t2), head(t3), head(t4), head(t5)];
              } else {
                const t7 = tail(t6);
                if ((t7 === null)) {
                  return [head(xs), head(t1), head(t2), head(t3), head(t4), head(t5), head(t6)];
                } else if ((tail(t7) === null)) {
                  return [head(xs), head(t1), head(t2), head(t3), head(t4), head(t5), head(t6), head(t7)];
                } else {
                  return xaAirListToVecLong(xs, tail(t7));
                }
              }
            }
          }
        }
      }
    }
  }
}

/**
 * xa-air-list-to-vec for a list of more than 8 elements (`t8`: the cell of its ninth): one direct `vec` call up to 16
 * elements, `apply` beyond.
 */
/** @param {readonly unknown[]} xs @returns {readonly unknown[]} */
function xaAirListToVecLong(xs, t8) {
  const c1 = tail(xs);
  const c2 = tail(c1);
  const c3 = tail(c2);
  const c4 = tail(c3);
  const c5 = tail(c4);
  const c6 = tail(c5);
  const c7 = tail(c6);
  const t9 = tail(t8);
  if ((t9 === null)) {
    return [head(xs), head(c1), head(c2), head(c3), head(c4), head(c5), head(c6), head(c7), head(t8)];
  } else {
    const t10 = tail(t9);
    if ((t10 === null)) {
      return [head(xs), head(c1), head(c2), head(c3), head(c4), head(c5), head(c6), head(c7), head(t8), head(t9)];
    } else {
      const t11 = tail(t10);
      if ((t11 === null)) {
        return [
          head(xs),
          head(c1),
          head(c2),
          head(c3),
          head(c4),
          head(c5),
          head(c6),
          head(c7),
          head(t8),
          head(t9),
          head(t10)
        ];
      } else {
        const t12 = tail(t11);
        if ((t12 === null)) {
          return [
            head(xs),
            head(c1),
            head(c2),
            head(c3),
            head(c4),
            head(c5),
            head(c6),
            head(c7),
            head(t8),
            head(t9),
            head(t10),
            head(t11)
          ];
        } else {
          const t13 = tail(t12);
          if ((t13 === null)) {
            return [
              head(xs),
              head(c1),
              head(c2),
              head(c3),
              head(c4),
              head(c5),
              head(c6),
              head(c7),
              head(t8),
              head(t9),
              head(t10),
              head(t11),
              head(t12)
            ];
          } else {
            const t14 = tail(t13);
            if ((t14 === null)) {
              return [
                head(xs),
                head(c1),
                head(c2),
                head(c3),
                head(c4),
                head(c5),
                head(c6),
                head(c7),
                head(t8),
                head(t9),
                head(t10),
                head(t11),
                head(t12),
                head(t13)
              ];
            } else {
              const t15 = tail(t14);
              if ((t15 === null)) {
                return [
                  head(xs),
                  head(c1),
                  head(c2),
                  head(c3),
                  head(c4),
                  head(c5),
                  head(c6),
                  head(c7),
                  head(t8),
                  head(t9),
                  head(t10),
                  head(t11),
                  head(t12),
                  head(t13),
                  head(t14)
                ];
              } else if ((tail(t15) === null)) {
                return [
                  head(xs),
                  head(c1),
                  head(c2),
                  head(c3),
                  head(c4),
                  head(c5),
                  head(c6),
                  head(c7),
                  head(t8),
                  head(t9),
                  head(t10),
                  head(t11),
                  head(t12),
                  head(t13),
                  head(t14),
                  head(t15)
                ];
              } else {
                return vec(...xs);
              }
            }
          }
        }
      }
    }
  }
}

/** Tail-recursively maps a unary function over a list into an accumulator, preserving order. */
/** @template A, B @param {XaAirMapper<A, B>} f @param {readonly A[]} xs @param {readonly B[]} acc @returns {readonly B[]} */
function xaAirMapListLoop(f, xs, acc) {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    return xaAirMapListLoop(f, tail(xs), cons(f(head(xs)), acc));
  }
}

/** Validates that an S-expression is nil-terminated rather than an improper dotted pair. */
/** @returns {boolean} */
function xaAirProperListP(xs) {
  if ((xs === null)) {
    return true;
  } else if (pairp(xs)) {
    return xaAirProperListP(tail(xs));
  } else {
    return null;
  }
}

/** Normalizes a non-empty symbol or string into an AIR identifier string (downcasing strings). */
function xaAirIdentStr(x) {
  if (symbolp(x)) {
    const s = symbolToString(x);
    if ((al_len(s) > 0n)) {
      return s;
    } else {
      return null;
    }
  } else if (stringp(x)) {
    if ((al_len(x) > 0n)) {
      return stringDowncase(x);
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Extracts a valid SSA value identifier, rejecting empty names and the reserved boolean t. */
function xaAirValIdentStr(x) {
  const s = xaAirIdentStr(x);
  if (((s === null) || al_equal(s, "t"))) {
    return null;
  } else {
    return s;
  }
}

/** Formats a symbol name for canonical AIR printing, bar-escaping nil and t so they round-trip. */
/** @returns {string} */
function xaAirSymRepr(s) {
  if ((!stringp(s))) {
    return xaStdFormatSexp(s);
  } else {
    const low = stringDowncase(s);
    if ((al_equal(low, "nil") || al_equal(low, "t"))) {
      return xaStdSymBarEsc(s, 0n, al_len(s), ["|"]);
    } else {
      return xaStdSymRepr(s);
    }
  }
}

/** Tests whether an ASCII byte code is a valid hexadecimal digit (0-9, a-f, A-F). */
/** @param {bigint} c @returns {boolean} */
function xaAirHexCharP(c) {
  return (
    (al_bool((c >= 48n)) && al_bool((c <= 57n))) ||
    ((al_bool((c >= 97n)) && al_bool((c <= 102n))) || (al_bool((c >= 65n)) && al_bool((c <= 70n))))
  );
}

/** Tail-recursively checks that all remaining characters from the given index are hex digits. */
/** @param {string} s @param {bigint} i @param {bigint} n @returns {boolean} */
function xaAirHexDigitsLoop(s, i, n) {
  if ((i >= n)) {
    return true;
  } else if (al_truthy(xaAirHexCharP(al_at(s, i)))) {
    return xaAirHexDigitsLoop(s, al_wrap((i + 1n)), n);
  } else {
    return null;
  }
}

/** Recognizes #x... / #X... hexadecimal float bit-pattern immediates of 1 to 16 digits. */
/** @param {string} s @returns {boolean} */
function xaAirHexImmP(s) {
  const n = al_len(s);
  if (((n < 3n) || (n > 18n))) {
    return null;
  } else {
    const c0 = al_at(s, 0n);
    const c1 = al_at(s, 1n);
    if (((c0 === 35n) && ((c1 === 120n) || (c1 === 88n)))) {
      return xaAirHexDigitsLoop(s, 2n, n);
    } else {
      return null;
    }
  }
}

/** Tail-recursively accumulates string tokens separated by single spaces in reverse order. */
/** @param {XaAirStrList} xs @param {XaAirStrList} acc @returns {string} */
function xaAirJoinSpLoop(xs, acc) {
  if ((xs === null)) {
    return xaJoinRev(acc);
  } else {
    const nxt = tail(xs);
    if ((nxt === null)) {
      return xaJoinRev(cons(head(xs), acc));
    } else {
      return xaAirJoinSpLoop(nxt, cons(" ", cons(head(xs), acc)));
    }
  }
}

/** Joins a list of string tokens with single spaces for canonical AIR rendering. */
/** @param {XaAirStrList} xs @returns {string} */
function xaAirJoinSp(xs) {
  if ((xs === null)) {
    return "";
  } else {
    return xaAirJoinSpLoop(xs, null);
  }
}

/** Module: (list 'air-mod name data funcs attrs) */
function xaAirMkMod(name, data, funcs, attrs) {
  return [sym("air-mod"), name, data, funcs, attrs];
}

/** Extracts the module name string from an air-mod record. */
function xaAirModName(m) {
  return nth(1n, m);
}

/** Extracts the list of static data definitions from an air-mod record. */
function xaAirModData(m) {
  return nth(2n, m);
}

/** Extracts the list of air-fn function records from an air-mod record. */
function xaAirModFuncs(m) {
  return nth(3n, m);
}

/** Extracts the module-level attribute list from an air-mod record. */
function xaAirModAttrs(m) {
  return nth(3n, (pairp(m) ? tail(m) : null));
}

/** Function: (list 'air-fn name params rets effects caps blocks valtbl valord blkidx attrs) */
function xaAirMkFn(name, params, rets, effects, caps, blocks, valtbl, valord, blkidx, attrs) {
  return [sym("air-fn"), name, params, rets, effects, caps, blocks, valtbl, valord, blkidx, attrs];
}

/** Extracts the function symbol name from an air-fn record. */
function xaAirFnName(f) {
  return nth(1n, f);
}

/** Extracts the parameter specification list from an air-fn record. */
function xaAirFnParams(f) {
  return nth(2n, f);
}

/** Extracts the declared return type list from an air-fn record. */
function xaAirFnRets(f) {
  return nth(3n, f);
}

/** Extracts the declared effect bitmask from an air-fn record. */
function xaAirFnEffects(f) {
  return nth(3n, (pairp(f) ? tail(f) : null));
}

/** Extracts the declared capability bitmask from an air-fn record. */
function xaAirFnCaps(f) {
  const t1 = (pairp(f) ? tail(f) : null);
  const t2 = (pairp(t1) ? tail(t1) : null);
  return nth(3n, t2);
}

/** Extracts the ordered list of air-blk basic blocks from an air-fn record. */
function xaAirFnBlocks(f) {
  const t1 = (pairp(f) ? tail(f) : null);
  const t2 = (pairp(t1) ? tail(t1) : null);
  const t3 = (pairp(t2) ? tail(t2) : null);
  return nth(3n, t3);
}

/** Extracts the SSA value table mapping names to type and definition metadata. */
function xaAirFnValtbl(f) {
  const t1 = (pairp(f) ? tail(f) : null);
  const t2 = (pairp(t1) ? tail(t1) : null);
  const t3 = (pairp(t2) ? tail(t2) : null);
  const t4 = (pairp(t3) ? tail(t3) : null);
  return nth(3n, t4);
}

/** Extracts the canonical definition-order list of SSA value names in a function. */
function xaAirFnValord(f) {
  const t1 = (pairp(f) ? tail(f) : null);
  const t2 = (pairp(t1) ? tail(t1) : null);
  const t3 = (pairp(t2) ? tail(t2) : null);
  const t4 = (pairp(t3) ? tail(t3) : null);
  const t5 = (pairp(t4) ? tail(t4) : null);
  return nth(3n, t5);
}

/** Extracts the block-name-to-index map used for fast CFG target lookups. */
function xaAirFnBlkidx(f) {
  const t1 = (pairp(f) ? tail(f) : null);
  const t2 = (pairp(t1) ? tail(t1) : null);
  const t3 = (pairp(t2) ? tail(t2) : null);
  const t4 = (pairp(t3) ? tail(t3) : null);
  const t5 = (pairp(t4) ? tail(t4) : null);
  const t6 = (pairp(t5) ? tail(t5) : null);
  return nth(3n, t6);
}

/** Extracts the function-level attribute list from an air-fn record. */
function xaAirFnAttrs(f) {
  const t1 = (pairp(f) ? tail(f) : null);
  const t2 = (pairp(t1) ? tail(t1) : null);
  const t3 = (pairp(t2) ? tail(t2) : null);
  const t4 = (pairp(t3) ? tail(t3) : null);
  const t5 = (pairp(t4) ? tail(t4) : null);
  const t6 = (pairp(t5) ? tail(t5) : null);
  const t7 = (pairp(t6) ? tail(t6) : null);
  return nth(3n, t7);
}

/** Block: `#('air-blk id name params insts term attrs)`, flat 7-slot vector (1 GC object vs 7 cons cells, O(1) reads). */
function xaAirMkBlk(id, name, params, insts, term, attrs) {
  return [sym("air-blk"), id, name, params, insts, term, attrs];
}

/** Extracts the numeric block index from an air-blk record. */
function xaAirBlkId(b) {
  if (vecp(b)) {
    return al_vec_ref(b, 1n);
  } else {
    return nth(1n, b);
  }
}

/** Extracts the label string from an air-blk record. */
function xaAirBlkName(b) {
  if (vecp(b)) {
    return al_vec_ref(b, 2n);
  } else {
    return nth(2n, b);
  }
}

/** Extracts the block-argument (SSA phi) parameter list from an air-blk record. */
function xaAirBlkParams(b) {
  if (vecp(b)) {
    return al_vec_ref(b, 3n);
  } else {
    return nth(3n, b);
  }
}

/** Extracts the sequential air-inst instruction vector from an air-blk record. */
function xaAirBlkInsts(b) {
  if (vecp(b)) {
    return al_vec_ref(b, 4n);
  } else {
    return nth(3n, (pairp(b) ? tail(b) : null));
  }
}

/** Extracts the terminating air-term record that ends a basic block. */
function xaAirBlkTerm(b) {
  if (vecp(b)) {
    return al_vec_ref(b, 5n);
  } else {
    const t1 = (pairp(b) ? tail(b) : null);
    const t2 = (pairp(t1) ? tail(t1) : null);
    return nth(3n, t2);
  }
}

/** Extracts the block-level attribute list from an air-blk record. */
function xaAirBlkAttrs(b) {
  if (vecp(b)) {
    return al_vec_ref(b, 6n);
  } else {
    const t1 = (pairp(b) ? tail(b) : null);
    const t2 = (pairp(t1) ? tail(t1) : null);
    const t3 = (pairp(t2) ? tail(t2) : null);
    return nth(3n, t3);
  }
}

/** Inst: `#('air-inst dsts op args facts src attrs)`, flat 7-slot vector (1 GC object vs 4-7 cons cells, O(1) reads). */
function xaAirMkInst(dsts, op, args, facts, src, attrs) {
  return [sym("air-inst"), dsts, op, args, facts, src, attrs];
}

/** Extracts the list of (name type) SSA destinations defined by an instruction. */
function xaAirInstDsts(ins) {
  if (vecp(ins)) {
    return al_vec_ref(ins, 1n);
  } else {
    return nth(1n, ins);
  }
}

/** Extracts the operation mnemonic string from an air-inst record. */
function xaAirInstOp(ins) {
  if (vecp(ins)) {
    return al_vec_ref(ins, 2n);
  } else {
    return nth(2n, ins);
  }
}

/** Extracts the parsed operand list from an air-inst record. */
function xaAirInstArgs(ins) {
  if (vecp(ins)) {
    return al_vec_ref(ins, 3n);
  } else {
    return nth(3n, ins);
  }
}

/** Extracts the refinement facts attached to an instruction's result. */
function xaAirInstFacts(ins) {
  if (vecp(ins)) {
    return al_vec_ref(ins, 4n);
  } else {
    return nth(3n, (pairp(ins) ? tail(ins) : null));
  }
}

/** Extracts the optional source-location span tag from an air-inst record. */
function xaAirInstSrc(ins) {
  if (vecp(ins)) {
    return al_vec_ref(ins, 5n);
  } else {
    const t1 = (pairp(ins) ? tail(ins) : null);
    const t2 = (pairp(t1) ? tail(t1) : null);
    return nth(3n, t2);
  }
}

/** Extracts the trailing (key value) attribute alist from an air-inst record. */
function xaAirInstAttrs(ins) {
  if (vecp(ins)) {
    return al_vec_ref(ins, 6n);
  } else {
    const t1 = (pairp(ins) ? tail(ins) : null);
    const t2 = (pairp(t1) ? tail(t1) : null);
    const t3 = (pairp(t2) ? tail(t2) : null);
    return nth(3n, t3);
  }
}

/** Term: `#('air-term op args src attrs)`, flat 5-slot vector (1 GC object vs 3-5 cons cells, O(1) reads). */
function xaAirMkTerm(op, args, src, attrs) {
  return [sym("air-term"), op, args, src, attrs];
}

/** Extracts the terminator mnemonic string from an air-term record. */
function xaAirTermOp(tm) {
  if (vecp(tm)) {
    return al_vec_ref(tm, 1n);
  } else {
    return nth(1n, tm);
  }
}

/** Extracts the parsed operand and branch-target list from an air-term record. */
function xaAirTermArgs(tm) {
  if (vecp(tm)) {
    return al_vec_ref(tm, 2n);
  } else {
    return nth(2n, tm);
  }
}

/** Extracts the optional source-location span tag from an air-term record. */
function xaAirTermSrc(tm) {
  if (vecp(tm)) {
    return al_vec_ref(tm, 3n);
  } else {
    return nth(3n, tm);
  }
}

/** Extracts the trailing (key value) attribute alist from an air-term record. */
function xaAirTermAttrs(tm) {
  if (vecp(tm)) {
    return al_vec_ref(tm, 4n);
  } else {
    return nth(3n, (pairp(tm) ? tail(tm) : null));
  }
}

/** Maximum object byte size (32 KiB) eligible for young-generation nursery allocation. */
/** @returns {bigint} */
function xaAirYoungMax() {
  return 32768n;
}

/** Maps each AIR scalar type name to its byte width (0 for b1, -1 if unknown). */
/** @param {string} ty @returns {bigint} */
function xaAirScalarTypeBytes(ty) {
  if (al_equal(ty, "val")) {
    return 8n;
  } else if (al_equal(ty, "i64")) {
    return 8n;
  } else if (al_equal(ty, "f64")) {
    return 8n;
  } else if (al_equal(ty, "ptr")) {
    return 8n;
  } else if (al_equal(ty, "i32")) {
    return 4n;
  } else if (al_equal(ty, "f32")) {
    return 4n;
  } else if (al_equal(ty, "i16")) {
    return 2n;
  } else if (al_equal(ty, "i8")) {
    return 1n;
  } else if (al_equal(ty, "b1")) {
    return 0n;
  } else {
    return -1n;
  }
}

/** Tests whether a scalar type is a valid SIMD vector lane element (i8..i64, f32, f64). */
/** @param {string} ty @returns {boolean} */
function xaAirVecElemTypeP(ty) {
  return (
    al_equal(ty, "i64") ||
    (
      al_equal(ty, "i32") ||
      (al_equal(ty, "i16") || (al_equal(ty, "i8") || (al_equal(ty, "f64") || al_equal(ty, "f32"))))
    )
  );
}

/** Validates that an AIR type is a known scalar or a (vec elem lanes) with 1..65536 lanes. */
/** @returns {boolean} */
function xaAirTypeValidP(ty) {
  if (stringp(ty)) {
    return al_bool((xaAirScalarTypeBytes(ty) >= 0n));
  } else if ((pairp(ty) &&
    al_equal(head(ty), sym("vec")) &&
    pairp(tail(ty)) &&
    pairp(tail(tail(ty))) &&
    (tail(tail(tail(ty))) === null))) {
    const elem = nth(1n, ty);
    const lanes = nth(2n, ty);
    return (
      stringp(elem)
        ? (
          al_truthy(xaAirVecElemTypeP(elem))
            ? (numberp(lanes) && (al_bool((lanes >= 1n)) && al_bool((lanes <= 65536n))))
            : null
        )
        : null
    );
  } else {
    return null;
  }
}

/** Checks structural equality between two normalized AIR scalar or vector types. */
/** @returns {boolean} */
function xaAirTypeEqP(t1, t2) {
  if ((stringp(t1) && stringp(t2))) {
    return al_equal(t1, t2);
  } else if ((pairp(t1) && pairp(t2) && al_equal(head(t1), sym("vec")) && al_equal(head(t2), sym("vec")))) {
    return (al_equal(nth(1n, t1), nth(1n, t2)) && al_equal(nth(2n, t1), nth(2n, t2)));
  } else {
    return null;
  }
}

/** Computes the total storage size in bytes for a scalar or SIMD vector AIR type. */
/** @returns {bigint} */
function xaAirTypeBytes(ty) {
  if (stringp(ty)) {
    const b = xaAirScalarTypeBytes(ty);
    if ((b >= 0n)) {
      return b;
    } else {
      return 0n;
    }
  } else if ((pairp(ty) &&
    al_equal(head(ty), sym("vec")) &&
    pairp(tail(ty)) &&
    pairp(tail(tail(ty))) &&
    (tail(tail(tail(ty))) === null))) {
    const eb = (stringp(nth(1n, ty)) ? xaAirScalarTypeBytes(nth(1n, ty)) : -1n);
    const lanes = nth(2n, ty);
    if (((eb > 0n) && numberp(lanes) && (lanes >= 1n) && (lanes <= 65536n))) {
      return (eb * lanes);
    } else {
      return 0n;
    }
  } else {
    return 0n;
  }
}

/** Maps a canonical AIR effect name (read..noreturn) to its single-bit mask value. */
/** @param {string} name @returns {bigint} */
function xaAirEffBit(name) {
  if (al_equal(name, "read")) {
    return 1n;
  } else if (al_equal(name, "write")) {
    return 2n;
  } else if (al_equal(name, "alloc")) {
    return 4n;
  } else if (al_equal(name, "move")) {
    return 8n;
  } else if (al_equal(name, "hp")) {
    return 16n;
  } else if (al_equal(name, "trap")) {
    return 32n;
  } else if (al_equal(name, "div")) {
    return 64n;
  } else if (al_equal(name, "sync")) {
    return 128n;
  } else if (al_equal(name, "noreturn")) {
    return 256n;
  } else {
    return 0n;
  }
}

/** Decodes a 9-bit effect bitmask into its canonical ordered list of effect names. */
/** @returns {XaAirStrList} */
function xaAirEffNames(mask) {
  if (((!numberp(mask)) || (mask < 0n) || (mask > 511n))) {
    return null;
  } else {
    const e8 = ((!(al_equal((mask & 256n), 0n))) ? ["noreturn"] : null);
    const e7 = ((!(al_equal((mask & 128n), 0n))) ? cons("sync", e8) : e8);
    const e6 = ((!(al_equal((mask & 64n), 0n))) ? cons("div", e7) : e7);
    const e5 = ((!(al_equal((mask & 32n), 0n))) ? cons("trap", e6) : e6);
    const e4 = ((!(al_equal((mask & 16n), 0n))) ? cons("hp", e5) : e5);
    const e3 = ((!(al_equal((mask & 8n), 0n))) ? cons("move", e4) : e4);
    const e2 = ((!(al_equal((mask & 4n), 0n))) ? cons("alloc", e3) : e3);
    const e1 = ((!(al_equal((mask & 2n), 0n))) ? cons("write", e2) : e2);
    if ((!(al_equal((mask & 1n), 0n)))) {
      return cons("read", e1);
    } else {
      return e1;
    }
  }
}

/** Maps a capability name (io, fs-ro, fs-rw, fs, net, ..., ffi) to its bitmask value. */
/** @param {string} name @returns {bigint} */
function xaAirCapBit(name) {
  if (al_equal(name, "io")) {
    return 1n;
  } else if (al_equal(name, "fs-ro")) {
    return 2n;
  } else if (al_equal(name, "fs-rw")) {
    return 4n;
  } else if (al_equal(name, "fs")) {
    return 6n;
  } else if (al_equal(name, "net")) {
    return 8n;
  } else if (al_equal(name, "exec")) {
    return 16n;
  } else if (al_equal(name, "actors")) {
    return 32n;
  } else if (al_equal(name, "jit")) {
    return 64n;
  } else if (al_equal(name, "try")) {
    return 128n;
  } else if (al_equal(name, "dyn")) {
    return 256n;
  } else if (al_equal(name, "ffi")) {
    return 512n;
  } else if (al_equal(name, "io+ffi")) {
    return 513n;
  } else if (al_equal(name, "io+fs-ro")) {
    return 3n;
  } else if (al_equal(name, "io+fs-rw")) {
    return 5n;
  } else {
    return 0n;
  }
}

/** Decodes a 10-bit capability bitmask (0..1023) into its canonical ordered list of capability names. */
/** @returns {XaAirStrList} */
function xaAirCapNames(mask) {
  if (((!numberp(mask)) || (mask < 0n) || (mask > 1023n))) {
    return null;
  } else {
    const c9 = ((!(al_equal((mask & 512n), 0n))) ? ["ffi"] : null);
    const c8 = ((!(al_equal((mask & 256n), 0n))) ? cons("dyn", c9) : c9);
    const c7 = ((!(al_equal((mask & 128n), 0n))) ? cons("try", c8) : c8);
    const c6 = ((!(al_equal((mask & 64n), 0n))) ? cons("jit", c7) : c7);
    const c5 = ((!(al_equal((mask & 32n), 0n))) ? cons("actors", c6) : c6);
    const c4 = ((!(al_equal((mask & 16n), 0n))) ? cons("exec", c5) : c5);
    const c3 = ((!(al_equal((mask & 8n), 0n))) ? cons("net", c4) : c4);
    const c2 = ((!(al_equal((mask & 4n), 0n))) ? cons("fs-rw", c3) : c3);
    const c1 = ((!(al_equal((mask & 2n), 0n))) ? cons("fs-ro", c2) : c2);
    if ((!(al_equal((mask & 1n), 0n)))) {
      return cons("io", c1);
    } else {
      return c1;
    }
  }
}

/** Checks whether required capabilities are permitted, treating fs-rw as implying fs-ro. */
/** @returns {boolean} */
function xaAirCapAllowedP(req, allowed) {
  if (((!numberp(req)) ||
    (!numberp(allowed)) ||
    (req < 0n) ||
    (req > 1023n) ||
    (allowed < 0n) ||
    (allowed > 1023n))) {
    return null;
  } else {
    const eff = ((!(al_equal((allowed & 4n), 0n))) ? (allowed | 2n) : allowed);
    return al_equal((req & eff), req);
  }
}

/** Named target capability-deny bitmasks derived directly from canonical capability bits (io=1..ffi=512). */
/** @returns {bigint} */
function xaTgtCapDenyIos() {
  return (xaAirCapBit("exec") | xaAirCapBit("jit"));
}

/** Return the Windows x64 denied capability bitmask (!jit until W^X JIT support is added). */
/** @returns {bigint} */
function xaTgtCapDenyWin64() {
  return xaAirCapBit("jit");
}

/**
 * Return the Android NDK denied capability bitmask (!exec | !jit): app sandboxes forbid exec and W^X JIT pages, while
 * actors run on Bionic pthreads (stock OS-thread actors and the --acr epoll green-actor runtime).
 */
/** @returns {bigint} */
function xaTgtCapDenyAndroid() {
  return (xaAirCapBit("exec") | xaAirCapBit("jit"));
}

/** Reject capabilities without a runtime implementation on browser wasm32. */
/** @returns {bigint} */
function xaTgtCapDenyWasmUnknown() {
  return (xaAirCapBit("try") | (xaAirCapBit("fs-ro") | (xaAirCapBit("fs-rw") | (xaAirCapBit("net") | (xaAirCapBit("exec") | (xaAirCapBit("actors") | xaAirCapBit("jit")))))));
}

/** WASI implements stdio and clocks but not filesystem access or xa-try, so use the same deny mask. */
/** @returns {bigint} */
function xaTgtCapDenyWasmWasi() {
  return xaTgtCapDenyWasmUnknown();
}

/** Return the freestanding denied capability bitmask covering all 10 canonical capability bits (io=1..ffi=512). */
/** @returns {bigint} */
function xaTgtCapDenyFreestanding() {
  return 1023n;
}

/** Lookup canonical target descriptor (name isa os obj-fmt sym-pfx macho-plat caps-deny impl-chain) or nil. */
function xaTgtLookup(rawName) {
  if ((!stringp(rawName))) {
    return null;
  } else {
    const s = stringDowncase(rawName);
    if ((al_equal(s, "x86-64-linux") || al_equal(s, "x86_64-linux") || al_equal(s, "x86-64"))) {
      return [
        "x86-64-linux",
        "x86-64",
        "linux",
        "elf64",
        "",
        0n,
        0n,
        ["x86-64-linux", "linux-glibc", "linux", "linux-kernel", "x86-64", "portable"]
      ];
    } else if ((al_equal(s, "aarch64-linux") || al_equal(s, "arm64-linux") || al_equal(s, "aarch64"))) {
      return [
        "aarch64-linux",
        "aarch64",
        "linux",
        "elf64",
        "",
        0n,
        0n,
        ["aarch64-linux", "linux-glibc", "linux", "linux-kernel", "aarch64", "portable"]
      ];
    } else if ((al_equal(s, "aarch64-apple-darwin") ||
      al_equal(s, "arm64-apple-darwin") ||
      al_equal(s, "arm64-macos") ||
      al_equal(s, "aarch64-darwin"))) {
      return [
        "aarch64-apple-darwin",
        "aarch64",
        "darwin",
        "macho64",
        "_",
        1n,
        0n,
        ["aarch64-apple-darwin", "darwin", "apple", "aarch64", "portable"]
      ];
    } else if ((al_equal(s, "aarch64-apple-ios") || al_equal(s, "arm64-ios"))) {
      return [
        "aarch64-apple-ios",
        "aarch64",
        "ios",
        "macho64",
        "_",
        2n,
        xaTgtCapDenyIos(),
        ["aarch64-apple-ios", "ios", "apple", "aarch64", "portable"]
      ];
    } else if ((al_equal(s, "aarch64-apple-ios-sim") || al_equal(s, "arm64-ios-sim"))) {
      return [
        "aarch64-apple-ios-sim",
        "aarch64",
        "ios-sim",
        "macho64",
        "_",
        7n,
        xaTgtCapDenyIos(),
        ["aarch64-apple-ios-sim", "ios-sim", "ios", "apple", "aarch64", "portable"]
      ];
    } else if ((al_equal(s, "aarch64-linux-android") ||
      al_equal(s, "aarch64-android") ||
      al_equal(s, "arm64-android") ||
      al_equal(s, "android-arm64"))) {
      return [
        "aarch64-linux-android",
        "aarch64",
        "android",
        "elf64",
        "",
        0n,
        xaTgtCapDenyAndroid(),
        ["aarch64-linux-android", "android", "linux-kernel", "aarch64", "portable"]
      ];
    } else if ((al_equal(s, "x86-64-linux-android") ||
      al_equal(s, "x86_64-linux-android") ||
      al_equal(s, "android-x64"))) {
      return [
        "x86-64-linux-android",
        "x86-64",
        "android",
        "elf64",
        "",
        0n,
        xaTgtCapDenyAndroid(),
        ["x86-64-linux-android", "android", "linux-kernel", "x86-64", "portable"]
      ];
    } else if ((al_equal(s, "x86-64-pc-windows-msvc") ||
      al_equal(s, "x86_64-pc-windows-msvc") ||
      al_equal(s, "x86-64-windows") ||
      al_equal(s, "win64"))) {
      return [
        "x86-64-pc-windows-msvc",
        "x86-64",
        "windows",
        "coff64",
        "",
        0n,
        xaTgtCapDenyWin64(),
        ["x86-64-pc-windows-msvc", "windows", "x86-64", "portable"]
      ];
    } else if ((al_equal(s, "wasm32-unknown-unknown") || al_equal(s, "wasm32") || al_equal(s, "wasm32-web"))) {
      return [
        "wasm32-unknown-unknown",
        "wasm32",
        "wasm",
        "wasm32",
        "",
        0n,
        xaTgtCapDenyWasmUnknown(),
        ["wasm32-unknown-unknown", "wasm32", "portable"]
      ];
    } else if ((al_equal(s, "wasm32-wasi") || al_equal(s, "wasm32-wasip1"))) {
      return [
        "wasm32-wasi",
        "wasm32",
        "wasi",
        "wasm32",
        "",
        0n,
        xaTgtCapDenyWasmWasi(),
        ["wasm32-wasi", "wasi", "wasm32", "portable"]
      ];
    } else if ((al_equal(s, "x86-64-none") ||
      al_equal(s, "x86_64-none") ||
      al_equal(s, "x86_64-unknown-none") ||
      al_equal(s, "x86-64-unknown-none") ||
      al_equal(s, "x86_64-none-elf"))) {
      return [
        "x86-64-none",
        "x86-64",
        "none",
        "elf64",
        "",
        0n,
        xaTgtCapDenyFreestanding(),
        ["x86-64-none", "freestanding", "x86-64", "portable"]
      ];
    } else if ((al_equal(s, "aarch64-none") ||
      al_equal(s, "arm64-none") ||
      al_equal(s, "aarch64-unknown-none") ||
      al_equal(s, "aarch64-none-elf"))) {
      return [
        "aarch64-none",
        "aarch64",
        "none",
        "elf64",
        "",
        0n,
        xaTgtCapDenyFreestanding(),
        ["aarch64-none", "freestanding", "aarch64", "portable"]
      ];
    } else {
      return null;
    }
  }
}

/** Return the canonical triple name string of a target descriptor. */
function xaTgtName(td) {
  return nth(0n, td);
}

/** Return the ISA string ("x86-64", "aarch64", or "wasm32") of a target descriptor. */
function xaTgtIsa(td) {
  return nth(1n, td);
}

/** Return the OS string ("linux", "darwin", "ios", "ios-sim", "android", "windows", "wasm", or "wasi"). */
function xaTgtOs(td) {
  return nth(2n, td);
}

/** Return the object format string ("elf64", "macho64", "coff64", or "wasm32") of a target descriptor. */
function xaTgtObjFmt(td) {
  return nth(3n, td);
}

/** Return the C symbol prefix string ("" on Linux/Android/Win64/Wasm32, "_" on Apple). */
function xaTgtSymPfx(td) {
  return nth(4n, td);
}

/** Return the bitmask of capabilities denied at compile time on this target. */
function xaTgtCapsDeny(td) {
  return nth(6n, td);
}

/** Return the ordered (impl ...) fallback key chain for this target descriptor. */
function xaTgtImplChain(td) {
  return nth(7n, td);
}

/** Return true when target descriptor represents any Apple OS (macOS, iOS, or iOS Simulator). */
function xaTgtAppleP(td) {
  return al_equal(nth(3n, td), "macho64");
}

/** Return true when target descriptor represents macOS (aarch64-apple-darwin). */
function xaTgtDarwinP(td) {
  return al_equal(nth(2n, td), "darwin");
}

/** Return true when target descriptor represents iOS device or iOS Simulator. */
function xaTgtIosP(td) {
  return (al_equal(nth(2n, td), "ios") || al_equal(nth(2n, td), "ios-sim"));
}

/** Return true when target descriptor represents pure GNU/static Linux (x86-64 or AArch64). */
function xaTgtLinuxP(td) {
  return al_equal(nth(2n, td), "linux");
}

/** Return true when target descriptor represents Android NDK (aarch64 or x86-64). */
function xaTgtAndroidP(td) {
  return al_equal(nth(2n, td), "android");
}

/** Return true when target descriptor uses the Linux kernel ABI (Linux or Android). */
function xaTgtLinuxKernelP(td) {
  return al_or(xaTgtLinuxP(td), () => xaTgtAndroidP(td));
}

/** Return true when target descriptor represents Windows x64. */
function xaTgtWindowsP(td) {
  return al_equal(nth(2n, td), "windows");
}

/** Return true when target descriptor uses the Windows x64 ABI. */
function xaTgtWin64AbiP(td) {
  return (al_truthy(xaTgtX64P(td)) ? xaTgtWindowsP(td) : null);
}

/** Return true when target impl-chain list contains tag string. */
function xaTgtImplHasP(xs, tag) {
  if ((xs === null)) {
    return null;
  } else if (al_equal(head(xs), tag)) {
    return true;
  } else {
    return xaTgtImplHasP(tail(xs), tag);
  }
}

/** Return true when x86-64 target pins r15 as TC instead of gs: (Win64, Android x64, or Linux --lib-tc=r15). */
function xaTgtTcR15P(td) {
  return al_or(
    xaTgtWin64AbiP(td),
    () => (
      al_truthy(xaTgtX64P(td))
        ? al_or(xaTgtAndroidP(td), () => xaTgtImplHasP(nth(7n, td), "tc-r15"))
        : null
    )
  );
}

/** Return true when target descriptor uses the WebAssembly 32-bit ISA. */
function xaTgtWasmP(td) {
  return al_equal(nth(1n, td), "wasm32");
}

/** Return true when target descriptor represents WASI Preview 1 (wasm32-wasi). */
function xaTgtWasiP(td) {
  return al_equal(nth(2n, td), "wasi");
}

/** Return true when target descriptor emits PE/COFF x86-64 relocatable objects. */
function xaTgtCoffP(td) {
  return al_equal(nth(3n, td), "coff64");
}

/** Return true when target descriptor uses the x86-64 ISA. */
function xaTgtX64P(td) {
  return al_equal(nth(1n, td), "x86-64");
}

/** Return true when target descriptor uses the AArch64 ISA. */
function xaTgtA64P(td) {
  return al_equal(nth(1n, td), "aarch64");
}

/** Return true when target descriptor represents a freestanding bare-metal target (os = "none"). */
function xaTgtFreestandingP(td) {
  return al_equal(nth(2n, td), "none");
}

/** Validates that a trap reason name belongs to the fixed set of AIR runtime traps. */
/** @param {string} name @returns {boolean} */
function xaAirTrapValidP(name) {
  return (
    al_equal(name, "type") ||
    (
      al_equal(name, "pair") ||
      (
        al_equal(name, "int") ||
        (
          al_equal(name, "i64") ||
          (
            al_equal(name, "bounds") ||
            (
              al_equal(name, "div0") ||
              (
                al_equal(name, "arity") ||
                (
                  al_equal(name, "overflow") ||
                  (
                    al_equal(name, "cap") ||
                    (
                      al_equal(name, "stack") ||
                      (al_equal(name, "fuel") || (al_equal(name, "oom") || al_equal(name, "user")))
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

/** Recognizes explicit hardware I/O orderings, which are valid only on l.fence. */
/** @returns {boolean} */
function xaAirIoOrdP(name) {
  return (al_equal(name, "io-acq") || (al_equal(name, "io-rel") || al_equal(name, "io-seq")));
}

/** Recognizes the shared AIR ordering vocabulary; the verifier enforces per-op legality. */
/** @returns {boolean} */
function xaAirOrdValidP(name) {
  return (
    al_equal(name, "rlx")
      ? true
      : (
        al_equal(name, "acq")
          ? true
          : (
            al_equal(name, "rel")
              ? true
              : (al_equal(name, "acqrel") ? true : (al_equal(name, "sc") ? true : xaAirIoOrdP(name)))
          )
      )
  );
}

/** Returns (list kind-num tag min-off max-off var-size-p) or nil */
function xaAirKindInfoLo(name) {
  if (al_equal(name, "bigint")) {
    return [48n, 6n, -6n, -1n, true];
  } else if (al_equal(name, "cell")) {
    return [40n, 5n, -5n, 3n, null];
  } else if (al_equal(name, "closure")) {
    return [32n, 4n, -4n, -1n, true];
  } else if (al_equal(name, "ext-bytes")) {
    return [64n, 5n, -5n, 35n, null];
  } else if (al_equal(name, "f32-vec")) {
    return [88n, 5n, -5n, -1n, true];
  } else if (al_equal(name, "f64")) {
    return [216n, 5n, -5n, 3n, null];
  } else if (al_equal(name, "f64-vec")) {
    return [56n, 5n, -5n, -1n, true];
  } else if (al_equal(name, "future")) {
    return [176n, 5n, -5n, 11n, null];
  } else if (al_equal(name, "hnode")) {
    return [232n, 5n, -5n, -1n, true];
  } else if (al_equal(name, "i32-vec")) {
    return [184n, 5n, -5n, -1n, true];
  } else if (al_equal(name, "i64-vec")) {
    return [136n, 5n, -5n, -1n, true];
  } else if (al_equal(name, "map")) {
    return [168n, 5n, -5n, 11n, null];
  } else if (al_equal(name, "mut-bytes")) {
    return [96n, 5n, -5n, 27n, null];
  } else {
    return null;
  }
}

/** Upper lookup partition (pair..vec) mapping heap header kinds to (kind-num tag min-off max-off var-size-p). */
function xaAirKindInfoHi(name) {
  if (al_equal(name, "pair")) {
    return [8n, 1n, -1n, 15n, null];
  } else if (al_equal(name, "pid")) {
    return [72n, 5n, -5n, 3n, null];
  } else if (al_equal(name, "raw-f64-struct")) {
    return [120n, 5n, -5n, -1n, true];
  } else if (al_equal(name, "raw-i64-struct")) {
    return [152n, 5n, -5n, -1n, true];
  } else if (al_equal(name, "slice")) {
    return [200n, 5n, -5n, 19n, null];
  } else if (al_equal(name, "strbuf")) {
    return [208n, 5n, -5n, -1n, true];
  } else if (al_equal(name, "string")) {
    return [16n, 2n, -2n, -1n, true];
  } else if (al_equal(name, "symbol")) {
    return [24n, 3n, -3n, 21n, null];
  } else if (al_equal(name, "u8-vec")) {
    return [248n, 5n, -5n, -1n, true];
  } else if (al_equal(name, "vec")) {
    return [104n, 5n, -5n, -1n, true];
  } else {
    return null;
  }
}

/** Dispatches heap object header kind metadata lookup across the split alphabetical tables. */
function xaAirKindInfo(name) {
  if (((!stringp(name)) || (al_len(name) === 0n))) {
    return null;
  } else if ((al_at(name, 0n) < 112n)) {
    return xaAirKindInfoLo(name);
  } else {
    return xaAirKindInfoHi(name);
  }
}

/** Returns (list off scanned-p) or nil */
function xaAirTcSlotInfoLo(name) {
  if (al_equal(name, "arena-base")) {
    return [65488n, null];
  } else if (al_equal(name, "arena-depth")) {
    return [65496n, null];
  } else if (al_equal(name, "arena-epoch")) {
    return [70112n, null];
  } else if (al_equal(name, "arena-epoch-gen")) {
    return [70120n, null];
  } else if (al_equal(name, "arena-epochs")) {
    return [72192n, null];
  } else if (al_equal(name, "arena-stack")) {
    return [63424n, null];
  } else if (al_equal(name, "base")) {
    return [0n, null];
  } else if (al_equal(name, "caps-mask")) {
    return [496n, null];
  } else if (al_equal(name, "catch-records")) {
    return [8704n, null];
  } else if (al_equal(name, "catch-top")) {
    return [208n, null];
  } else if (al_equal(name, "efw")) {
    return [66560n, null];
  } else if (al_equal(name, "equal-depth")) {
    return [440n, null];
  } else if (al_equal(name, "errbuf")) {
    return [65536n, null];
  } else if (al_equal(name, "extra-argc")) {
    return [200n, null];
  } else if (al_equal(name, "extra-args")) {
    return [512n, true];
  } else if (al_equal(name, "ext-bytes-live-cnt")) {
    return [73752n, null];
  } else if (al_equal(name, "ext-bytes-owner-id")) {
    return [73728n, null];
  } else if (al_equal(name, "ext-bytes-tab-cap")) {
    return [73744n, null];
  } else if (al_equal(name, "ext-bytes-tab-ptr")) {
    return [73736n, null];
  } else if (al_equal(name, "ffi-cleanup-top")) {
    return [70064n, null];
  } else if (al_equal(name, "ffi-depth")) {
    return [70040n, null];
  } else if (al_equal(name, "ffi-host-gs")) {
    return [70032n, null];
  } else if (al_equal(name, "ffi-last-err")) {
    return [70048n, null];
  } else if (al_equal(name, "ffi-saved-fp")) {
    return [70056n, null];
  } else if (al_equal(name, "ffi-saved-hl")) {
    return [70024n, null];
  } else if (al_equal(name, "ffi-saved-hp")) {
    return [70016n, null];
  } else if (al_equal(name, "ffi-tramp-prev")) {
    return [70072n, null];
  } else if (al_equal(name, "fmt-depth")) {
    return [448n, null];
  } else if (al_equal(name, "gc-bytes-alloc")) {
    return [160n, null];
  } else if (al_equal(name, "gc-bytes-live")) {
    return [168n, null];
  } else if (al_equal(name, "gc-major-cnt")) {
    return [152n, null];
  } else if (al_equal(name, "gc-minor-cnt")) {
    return [144n, null];
  } else {
    return null;
  }
}

/** Middle lookup partition (is-major..old-start) mapping TC slot names to (offset scanned-p). */
function xaAirTcSlotInfoMid(name) {
  if (al_equal(name, "is-major")) {
    return [96n, null];
  } else if (al_equal(name, "jit-chain")) {
    return [400n, true];
  } else if (al_equal(name, "jit-roots")) {
    return [280n, true];
  } else if (al_equal(name, "mv-count")) {
    return [216n, null];
  } else if (al_equal(name, "mv-marker")) {
    return [224n, null];
  } else if (al_equal(name, "mv-roots")) {
    return [232n, true];
  } else if (al_equal(name, "non-main")) {
    return [272n, null];
  } else if (al_equal(name, "nursery-end")) {
    return [24n, null];
  } else if (al_equal(name, "nursery-size")) {
    return [32n, null];
  } else if (al_equal(name, "nursery-start")) {
    return [16n, null];
  } else if (al_equal(name, "old-alt-end")) {
    return [72n, null];
  } else if (al_equal(name, "old-alt-start")) {
    return [64n, null];
  } else if (al_equal(name, "old-bump")) {
    return [56n, null];
  } else if (al_equal(name, "old-end")) {
    return [48n, null];
  } else if (al_equal(name, "old-start")) {
    return [40n, null];
  } else {
    return null;
  }
}

/** Upper lookup partition (remset-buf..weak-sym-head) mapping TC slot names to (offset scanned-p). */
function xaAirTcSlotInfoHi(name) {
  if (al_equal(name, "remset-buf")) {
    return [120n, null];
  } else if (al_equal(name, "remset-cap")) {
    return [136n, null];
  } else if (al_equal(name, "remset-count")) {
    return [128n, null];
  } else if (al_equal(name, "root-stash")) {
    return [65480n, true];
  } else if (al_equal(name, "sandbox")) {
    return [320n, null];
  } else if (al_equal(name, "sb-stack-limit")) {
    return [65472n, null];
  } else if (al_equal(name, "semi-size")) {
    return [80n, null];
  } else if (al_equal(name, "stack-limit")) {
    return [504n, null];
  } else if (al_equal(name, "thread-kind")) {
    return [8n, null];
  } else if (al_equal(name, "weak-sym-dirty")) {
    return [112n, null];
  } else if (al_equal(name, "weak-sym-head")) {
    return [104n, null];
  } else {
    return null;
  }
}

/** Dispatches thread-context (TC) slot metadata lookup by first character across three partitions. */
function xaAirTcSlotInfo(name) {
  if (((!stringp(name)) || (al_len(name) === 0n))) {
    return null;
  } else {
    const c0 = al_at(name, 0n);
    if ((c0 < 105n)) {
      return xaAirTcSlotInfoLo(name);
    } else if ((c0 < 114n)) {
      return xaAirTcSlotInfoMid(name);
    } else {
      return xaAirTcSlotInfoHi(name);
    }
  }
}

/** Identifies the small set of TC slots accessible to non-privileged AIR code (extra-args and mv slots). */
function xaAirTcSlotPublicP(slot) {
  return (
    al_equal(slot, "extra-args") ||
    (
      al_equal(slot, "mv-roots") ||
      (al_equal(slot, "extra-argc") || (al_equal(slot, "mv-count") || al_equal(slot, "mv-marker")))
    )
  );
}

/** Returns the 64-bit word count of a named TC slot for bounds-checking indexed TC accesses. */
function xaAirTcSlotQwords(slot) {
  if (al_equal(slot, "mv-roots")) {
    return 4n;
  } else if (al_equal(slot, "extra-args")) {
    return 1024n;
  } else if (al_equal(slot, "jit-roots")) {
    return 2n;
  } else if (al_equal(slot, "sandbox")) {
    return 10n;
  } else if (al_equal(slot, "catch-records")) {
    return 6836n;
  } else if (al_equal(slot, "arena-stack")) {
    return 256n;
  } else if (al_equal(slot, "arena-epochs")) {
    return 64n;
  } else if (al_equal(slot, "errbuf")) {
    return 128n;
  } else if (al_equal(slot, "efw")) {
    return 8n;
  } else if ((!(xaAirTcSlotInfo(slot) === null))) {
    return 1n;
  } else {
    return 0n;
  }
}

/** Validates an atomic or structured AIR refinement fact (fix, kind, tag, range, len-of, len-is, len-class, etc.). */
function xaAirFactValidP(f) {
  if (stringp(f)) {
    return (
      al_equal(f, "fix") ||
      (
        al_equal(f, "nonzero") ||
        (
          al_equal(f, "immutable") ||
          (
            al_equal(f, "unique") ||
            (al_equal(f, "young") || (al_equal(f, "noescape") || al_equal(f, "nogc-imm")))
          )
        )
      )
    );
  } else if ((pairp(f) && al_truthy(xaAirProperListP(f)))) {
    const hd = head(f);
    const n = xaListLen(f);
    if ((al_equal(hd, "kind") && al_equal(n, 2n))) {
      return (
        stringp(nth(1n, f)) &&
        (al_equal(nth(1n, f), "list") || al_bool((!(xaAirKindInfo(nth(1n, f)) === null))))
      );
    } else if ((al_equal(hd, "tag") && al_equal(n, 2n))) {
      const tg = nth(1n, f);
      return (numberp(tg) && (al_bool((tg >= 0n)) && al_bool((tg <= 7n))));
    } else if ((al_equal(hd, "range") && al_equal(n, 3n))) {
      const lo = nth(1n, f);
      const hi = nth(2n, f);
      return (numberp(lo) && (numberp(hi) && al_bool((lo <= hi))));
    } else if ((al_equal(hd, "len-of") && al_equal(n, 2n))) {
      return (stringp(nth(1n, f)) && al_bool((al_len(nth(1n, f)) > 0n)));
    } else if ((al_equal(hd, "len-is") && al_equal(n, 2n))) {
      const k = nth(1n, f);
      return (
        numberp(k) &&
        (al_bool((f64p(k) === null)) && (al_bool((k >= 0n)) && al_bool((k <= 1048576n))))
      );
    } else if ((al_equal(hd, "len-class") && al_equal(n, 2n))) {
      return (stringp(nth(1n, f)) && al_bool((al_len(nth(1n, f)) > 0n)));
    } else if ((al_equal(hd, "len-lin") && (n >= 2n) && (n <= 6n))) {
      return xaAirFactLenLinOkP(nth(1n, f), tail(tail(f)));
    } else if ((al_equal(hd, "shape") && al_equal(n, 2n))) {
      return (stringp(nth(1n, f)) && al_bool((al_len(nth(1n, f)) > 0n)));
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** True for one `(C P)` term of a `len-lin` fact: integer coefficient `1 <= C <= 2^16` over a named peer `P`. */
function xaAirFactLenLinTermOkP(tm) {
  return (
    pairp(tm)
      ? (
        al_truthy(xaAirProperListP(tm))
          ? (
            (xaListLen(tm) === 2n)
              ? (() => {
                const c = nth(0n, tm);
                const p = nth(1n, tm);
                return (
                  numberp(c) &&
                  (
                    al_bool((f64p(c) === null)) &&
                    (al_bool((c >= 1n)) && (al_bool((c <= 65536n)) && (stringp(p) && al_bool((al_len(p) > 0n)))))
                  )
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
 * Validates the `len-lin` schema of Section 7.2: integer `K` with `|K| < 2^40` (`K >= 0` without terms) and
 * 0..4 well-formed peer terms.
 */
function xaAirFactLenLinOkP(k, terms) {
  return (
    numberp(k)
      ? (
        (f64p(k) === null)
          ? (
            (k < 1099511627776n)
              ? (
                (k > -1099511627776n)
                  ? (
                    (pairp(terms) || (k >= 0n))
                      ? ((xaListLen(terms) <= 4n) ? xaAirFactLenLinTermsOkP(terms) : null)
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

/** True when every element of a proper `len-lin` term list passes `xa-air-fact-len-lin-term-ok-p`. */
function xaAirFactLenLinTermsOkP(terms) {
  if ((terms === null)) {
    return true;
  } else if ((!pairp(terms))) {
    return null;
  } else if (al_truthy(xaAirFactLenLinTermOkP(head(terms)))) {
    return xaAirFactLenLinTermsOkP(tail(terms));
  } else {
    return null;
  }
}

/**
 * True for a valid fact that names another value of the same function (`len-of`, `len-lin` with peer terms);
 * such facts must be dropped or renamed whenever their carrier is copied out of that function.
 */
function xaAirFactPeerP(f) {
  return (
    pairp(f)
      ? (
        al_truthy(xaAirFactValidP(f))
          ? (al_equal(head(f), "len-of") || (al_equal(head(f), "len-lin") && pairp(tail(tail(f)))))
          : null
      )
      : null
  );
}

/** Tests whether a valid AIR fact is dynamically checkable at runtime vs. static ownership metadata. */
function xaAirFactDynP(f) {
  if ((!al_truthy(xaAirFactValidP(f)))) {
    return null;
  } else if (stringp(f)) {
    return (al_equal(f, "fix") || al_equal(f, "nonzero"));
  } else if ((al_equal(head(f), "len-is") || al_equal(head(f), "len-class") || al_equal(head(f), "len-lin"))) {
    return null;
  } else if (al_equal(head(f), "shape")) {
    return true;
  } else {
    return true;
  }
}

/** Operation metadata table for AIR-H fixnum arithmetic, bitwise, and comparison ops (h.fx.*). */
function xaAirOpInfoHFx(op) {
  if (al_equal(op, "h.fx.add")) {
    return ["h", "op", 2n, 2n, 32n, 0n];
  } else if (al_equal(op, "h.fx.sub")) {
    return ["h", "op", 2n, 2n, 32n, 0n];
  } else if (al_equal(op, "h.fx.mul")) {
    return ["h", "op", 2n, 2n, 32n, 0n];
  } else if (al_equal(op, "h.fx.div")) {
    return ["h", "op", 2n, 2n, 32n, 0n];
  } else if (al_equal(op, "h.fx.mod")) {
    return ["h", "op", 2n, 2n, 32n, 0n];
  } else if (al_equal(op, "h.fx.and")) {
    return ["h", "op", 2n, 2n, 32n, 0n];
  } else if (al_equal(op, "h.fx.or")) {
    return ["h", "op", 2n, 2n, 32n, 0n];
  } else if (al_equal(op, "h.fx.xor")) {
    return ["h", "op", 2n, 2n, 32n, 0n];
  } else if (al_equal(op, "h.fx.shl")) {
    return ["h", "op", 2n, 2n, 32n, 0n];
  } else if (al_equal(op, "h.fx.shr")) {
    return ["h", "op", 2n, 2n, 32n, 0n];
  } else if (al_equal(op, "h.fx.eq")) {
    return ["h", "op", 2n, 2n, 32n, 0n];
  } else if (al_equal(op, "h.fx.lt")) {
    return ["h", "op", 2n, 2n, 32n, 0n];
  } else if (al_equal(op, "h.fx.le")) {
    return ["h", "op", 2n, 2n, 32n, 0n];
  } else if (al_equal(op, "h.fx.gt")) {
    return ["h", "op", 2n, 2n, 32n, 0n];
  } else if (al_equal(op, "h.fx.ge")) {
    return ["h", "op", 2n, 2n, 32n, 0n];
  } else {
    return null;
  }
}

/** Operation metadata table for AIR-H h.c* ops (constants, checks, pairs, closures, catches, cases). */
function xaAirOpInfoHC(op) {
  if (al_equal(op, "h.const")) {
    return ["h", "op", 1n, 1n, 0n, 0n];
  } else if (al_equal(op, "h.check")) {
    return ["h", "op", 2n, 2n, 32n, 0n];
  } else if (al_equal(op, "h.cons")) {
    return ["h", "op", 2n, 2n, 28n, 17n];
  } else if (al_equal(op, "h.car")) {
    return ["h", "op", 1n, 1n, 33n, 16n];
  } else if (al_equal(op, "h.cdr")) {
    return ["h", "op", 1n, 1n, 33n, 16n];
  } else if (al_equal(op, "h.clo.new")) {
    return ["h", "op", 1n, -1n, 28n, 17n];
  } else if (al_equal(op, "h.catch.enter")) {
    return ["h", "op", 1n, 1n, 56n, 128n];
  } else if (al_equal(op, "h.catch.exit")) {
    return ["h", "op", 0n, -1n, 24n, 273n];
  } else if (al_equal(op, "h.catch-ret")) {
    return ["h", "term", 0n, -1n, 280n, 17n];
  } else if (al_equal(op, "h.case")) {
    return ["h", "op", 2n, -1n, 32n, 0n];
  } else {
    return null;
  }
}

/** Operation metadata table for AIR-H h.a*..h.m* ops (generic arithmetic, arenas, f64 box, maps, mv-call). */
function xaAirOpInfoHAm(op) {
  if (al_equal(op, "h.add")) {
    return ["h", "op", 2n, 2n, 60n, 17n];
  } else if (al_equal(op, "h.arena.enter")) {
    return ["h", "op", 0n, 0n, 48n, 32n];
  } else if (al_equal(op, "h.arena.exit")) {
    return ["h", "op", 1n, -1n, 60n, 65n];
  } else if (al_equal(op, "h.div")) {
    return ["h", "op", 2n, 2n, 60n, 17n];
  } else if (al_equal(op, "h.eq")) {
    return ["h", "op", 2n, 2n, 0n, 0n];
  } else if (al_equal(op, "h.equal")) {
    return ["h", "op", 2n, 2n, 1n, 16n];
  } else if (al_equal(op, "h.f64.box")) {
    return ["h", "op", 1n, 1n, 28n, 17n];
  } else if (al_equal(op, "h.f64.unbox")) {
    return ["h", "op", 1n, 1n, 32n, 0n];
  } else if (al_equal(op, "h.fuel")) {
    return ["h", "op", 0n, 1n, 32n, 16n];
  } else if (al_equal(op, "h.ge")) {
    return ["h", "op", 2n, 2n, 32n, 0n];
  } else if (al_equal(op, "h.gt")) {
    return ["h", "op", 2n, 2n, 32n, 0n];
  } else if (al_equal(op, "h.is")) {
    return ["h", "op", 2n, 2n, 0n, 0n];
  } else if (al_equal(op, "h.le")) {
    return ["h", "op", 2n, 2n, 32n, 0n];
  } else if (al_equal(op, "h.lt")) {
    return ["h", "op", 2n, 2n, 32n, 0n];
  } else if (al_equal(op, "h.mul")) {
    return ["h", "op", 2n, 2n, 60n, 17n];
  } else if (al_equal(op, "h.mod")) {
    return ["h", "op", 2n, 2n, 60n, 17n];
  } else if (al_equal(op, "h.map.get")) {
    return ["h", "op", 2n, 2n, 33n, 16n];
  } else if (al_equal(op, "h.map.put")) {
    return ["h", "op", 3n, 3n, 60n, 17n];
  } else if (al_equal(op, "h.map.put.reuse")) {
    return ["h", "op", 3n, 3n, 62n, 19n];
  } else if (al_equal(op, "h.mv.call")) {
    return ["h", "op", 1n, -1n, 127n, 17n];
  } else {
    return null;
  }
}

/** Operation metadata table for AIR-H h.n*..h.z* ops (predicates, refinement, strings, structs, vectors). */
function xaAirOpInfoHNz(op) {
  if (al_equal(op, "h.null?")) {
    return ["h", "op", 1n, 1n, 0n, 0n];
  } else if (al_equal(op, "h.num.eq")) {
    return ["h", "op", 2n, 2n, 32n, 0n];
  } else if (al_equal(op, "h.ne")) {
    return ["h", "op", 2n, 2n, 0n, 0n];
  } else if (al_equal(op, "h.refine")) {
    return ["h", "op", 2n, 2n, 0n, 4n];
  } else if (al_equal(op, "h.rev.reuse")) {
    return ["h", "op", 1n, 2n, 62n, 19n];
  } else if (al_equal(op, "h.sub")) {
    return ["h", "op", 2n, 2n, 60n, 17n];
  } else if (al_equal(op, "h.str.len")) {
    return ["h", "op", 1n, 1n, 32n, 0n];
  } else if (al_equal(op, "h.str.byte")) {
    return ["h", "op", 2n, 2n, 32n, 0n];
  } else if (al_equal(op, "h.str.cat")) {
    return ["h", "op", 2n, -1n, 60n, 17n];
  } else if (al_equal(op, "h.struct.new")) {
    return ["h", "op", 1n, -1n, 60n, 17n];
  } else if (al_equal(op, "h.struct.get")) {
    return ["h", "op", 2n, 3n, 32n, 0n];
  } else if (al_equal(op, "h.vec.new")) {
    return ["h", "op", 0n, -1n, 60n, 17n];
  } else if (al_equal(op, "h.vec.ref")) {
    return ["h", "op", 2n, 2n, 33n, 16n];
  } else if (al_equal(op, "h.vec.len")) {
    return ["h", "op", 1n, 1n, 32n, 0n];
  } else if (al_equal(op, "h.vec.set")) {
    return ["h", "op", 3n, 3n, 60n, 17n];
  } else if (al_equal(op, "h.vec.set.reuse")) {
    return ["h", "op", 3n, 3n, 62n, 19n];
  } else {
    return null;
  }
}

/** Dispatches AIR-H operation descriptor lookup by prefix character to keep Stage-0 cond chains shallow. */
function xaAirOpInfoH(op) {
  if (((al_len(op) < 3n) || (!(al_at(op, 1n) === 46n)))) {
    return null;
  } else {
    const c2 = al_at(op, 2n);
    if ((c2 === 99n)) {
      return xaAirOpInfoHC(op);
    } else if ((c2 === 102n)) {
      if (((al_len(op) >= 4n) && (al_at(op, 3n) === 120n))) {
        return xaAirOpInfoHFx(op);
      } else {
        return xaAirOpInfoHAm(op);
      }
    } else if ((c2 <= 109n)) {
      return xaAirOpInfoHAm(op);
    } else {
      return xaAirOpInfoHNz(op);
    }
  }
}

/** Operation metadata table for AIR-L l.a*..l.e* ops (integer arithmetic, alloc, bitcasts, CAS, casts). */
function xaAirOpInfoLAe(op) {
  if (al_equal(op, "l.add")) {
    return ["l", "op", 2n, 2n, 0n, 0n];
  } else if (al_equal(op, "l.add.ovf")) {
    return ["l", "op", 2n, 2n, 0n, 0n];
  } else if (al_equal(op, "l.add.c")) {
    return ["l", "op", 2n, 2n, 0n, 0n];
  } else if (al_equal(op, "l.and")) {
    return ["l", "op", 2n, 2n, 0n, 0n];
  } else if (al_equal(op, "l.alloc")) {
    return ["l", "op", 2n, 2n, 28n, 17n];
  } else if (al_equal(op, "l.alloc.fill")) {
    return ["l", "op", 3n, 3n, 28n, 17n];
  } else if (al_equal(op, "l.addr")) {
    return ["l", "op", 1n, 1n, 0n, 0n];
  } else if (al_equal(op, "l.alloca")) {
    return ["l", "op", 1n, 1n, 0n, 1024n];
  } else if (al_equal(op, "l.bitcast")) {
    return ["l", "op", 1n, 2n, 0n, 0n];
  } else if (al_equal(op, "l.bswap")) {
    return ["l", "op", 1n, 1n, 0n, 0n];
  } else if (al_equal(op, "l.cas")) {
    return ["l", "op", 5n, 5n, 131n, 24n];
  } else if (al_equal(op, "l.clz")) {
    return ["l", "op", 1n, 1n, 0n, 0n];
  } else if (al_equal(op, "l.ctz")) {
    return ["l", "op", 1n, 1n, 0n, 0n];
  } else if (al_equal(op, "l.cycles")) {
    return ["l", "op", 0n, 0n, 129n, 528n];
  } else if (al_equal(op, "l.clo.self")) {
    return ["l", "op", 0n, 0n, 0n, 0n];
  } else if (al_equal(op, "l.cpu.has")) {
    return ["l", "op", 1n, 1n, 0n, 0n];
  } else if (al_equal(op, "l.cvt.i64.f64")) {
    return ["l", "op", 1n, 1n, 0n, 0n];
  } else if (al_equal(op, "l.cvt.f64.i64")) {
    return ["l", "op", 1n, 1n, 0n, 0n];
  } else if (al_equal(op, "l.cvt.f32.f64")) {
    return ["l", "op", 1n, 1n, 0n, 0n];
  } else if (al_equal(op, "l.cvt.f64.f32")) {
    return ["l", "op", 1n, 1n, 0n, 0n];
  } else if (al_equal(op, "l.eq")) {
    return ["l", "op", 2n, 2n, 0n, 0n];
  } else {
    return null;
  }
}

/** Operation metadata table for AIR-L l.f*..l.l* ops (floats, fences, heap/frame pointers, loads). */
function xaAirOpInfoLFl(op) {
  if (al_equal(op, "l.fadd")) {
    return ["l", "op", 2n, 2n, 0n, 0n];
  } else if (al_equal(op, "l.fsub")) {
    return ["l", "op", 2n, 2n, 0n, 0n];
  } else if (al_equal(op, "l.fmul")) {
    return ["l", "op", 2n, 2n, 0n, 0n];
  } else if (al_equal(op, "l.fdiv")) {
    return ["l", "op", 2n, 2n, 0n, 0n];
  } else if ((al_equal(op, "l.fsqrt") ||
    al_equal(op, "l.ffloor") ||
    al_equal(op, "l.fceil") ||
    al_equal(op, "l.ftrunc"))) {
    return ["l", "op", 1n, 1n, 0n, 0n];
  } else if (al_equal(op, "l.fma")) {
    return ["l", "op", 3n, 3n, 0n, 0n];
  } else if (al_equal(op, "l.fmsub")) {
    return ["l", "op", 3n, 3n, 0n, 0n];
  } else if (al_equal(op, "l.f16.widen")) {
    return ["l", "op", 1n, 1n, 0n, 0n];
  } else if (al_equal(op, "l.f16.narrow")) {
    return ["l", "op", 1n, 1n, 0n, 0n];
  } else if (al_equal(op, "l.fcmp")) {
    return ["l", "op", 2n, 3n, 0n, 0n];
  } else if (al_equal(op, "l.fmin")) {
    return ["l", "op", 2n, 2n, 0n, 0n];
  } else if (al_equal(op, "l.fmax")) {
    return ["l", "op", 2n, 2n, 0n, 0n];
  } else if (al_equal(op, "l.fence")) {
    return ["l", "op", 0n, 1n, 128n, 24n];
  } else if (al_equal(op, "l.fp.get")) {
    return ["l", "op", 0n, 0n, 1n, 1040n];
  } else if (al_equal(op, "l.fix.word")) {
    return ["l", "op", 1n, 1n, 0n, 0n];
  } else if (al_equal(op, "l.ge")) {
    return ["l", "op", 2n, 2n, 0n, 0n];
  } else if (al_equal(op, "l.gt")) {
    return ["l", "op", 2n, 2n, 0n, 0n];
  } else if (al_equal(op, "l.hp.get")) {
    return ["l", "op", 0n, 0n, 1n, 1040n];
  } else if (al_equal(op, "l.hp.set")) {
    return ["l", "op", 1n, 1n, 16n, 1040n];
  } else if (al_equal(op, "l.hl.get")) {
    return ["l", "op", 0n, 0n, 1n, 1040n];
  } else if (al_equal(op, "l.hl.set")) {
    return ["l", "op", 1n, 1n, 16n, 1040n];
  } else if (al_equal(op, "l.i64.to.ptr")) {
    return ["l", "op", 1n, 1n, 0n, 1024n];
  } else if (al_equal(op, "l.icache.flush")) {
    return ["l", "op", 2n, 2n, 128n, 1024n];
  } else if (al_equal(op, "l.isa")) {
    return ["l", "op", 0n, 4n, 131n, 1552n];
  } else if (al_equal(op, "l.le")) {
    return ["l", "op", 2n, 2n, 0n, 0n];
  } else if (al_equal(op, "l.lt")) {
    return ["l", "op", 2n, 2n, 0n, 0n];
  } else if (al_equal(op, "l.load")) {
    return ["l", "op", 3n, 3n, 1n, 16n];
  } else if (al_equal(op, "l.load.imm")) {
    return ["l", "op", 3n, 3n, 0n, 0n];
  } else if (al_equal(op, "l.load.vol")) {
    return ["l", "op", 3n, 3n, 129n, 528n];
  } else if (al_equal(op, "l.loadx")) {
    return ["l", "op", 4n, 5n, 1n, 16n];
  } else if (al_equal(op, "l.load.acq")) {
    return ["l", "op", 3n, 3n, 129n, 24n];
  } else if (al_equal(op, "l.load.sc")) {
    return ["l", "op", 3n, 3n, 129n, 24n];
  } else {
    return null;
  }
}

/** Operation metadata table for AIR-L l.m*..l.p* ops (memcpy/memset, multiply, bitwise, raw pointer math). */
function xaAirOpInfoLMp(op) {
  if (al_equal(op, "l.memcpy")) {
    return ["l", "op", 3n, 3n, 3n, 16n];
  } else if (al_equal(op, "l.memset")) {
    return ["l", "op", 3n, 3n, 2n, 16n];
  } else if (al_equal(op, "l.mul")) {
    return ["l", "op", 2n, 2n, 0n, 0n];
  } else if (al_equal(op, "l.mul.ovf")) {
    return ["l", "op", 2n, 2n, 0n, 0n];
  } else if (al_equal(op, "l.mulh")) {
    return ["l", "op", 2n, 2n, 0n, 0n];
  } else if (al_equal(op, "l.ne")) {
    return ["l", "op", 2n, 2n, 0n, 0n];
  } else if (al_equal(op, "l.neg")) {
    return ["l", "op", 1n, 1n, 0n, 0n];
  } else if (al_equal(op, "l.not")) {
    return ["l", "op", 1n, 1n, 0n, 0n];
  } else if (al_equal(op, "l.or")) {
    return ["l", "op", 2n, 2n, 0n, 0n];
  } else if (al_equal(op, "l.popcnt")) {
    return ["l", "op", 1n, 1n, 0n, 0n];
  } else if (al_equal(op, "l.ptr.to.i64")) {
    return ["l", "op", 1n, 1n, 0n, 1024n];
  } else if (al_equal(op, "l.ptr.add")) {
    return ["l", "op", 2n, 2n, 0n, 1024n];
  } else {
    return null;
  }
}

/** Operation metadata table for AIR-L l.r*..l.s* ops (shifts, signed div/rem, select, stores, syscalls). */
function xaAirOpInfoLRs(op) {
  if (al_equal(op, "l.rotr32")) {
    return ["l", "op", 2n, 2n, 0n, 0n];
  } else if (al_equal(op, "l.sar")) {
    return ["l", "op", 2n, 2n, 0n, 0n];
  } else if (al_equal(op, "l.sdiv")) {
    return ["l", "op", 2n, 2n, 32n, 0n];
  } else if (al_equal(op, "l.select")) {
    return ["l", "op", 3n, 3n, 0n, 0n];
  } else if (al_equal(op, "l.sext")) {
    return ["l", "op", 1n, 2n, 0n, 0n];
  } else if (al_equal(op, "l.shl")) {
    return ["l", "op", 2n, 2n, 0n, 0n];
  } else if (al_equal(op, "l.shr")) {
    return ["l", "op", 2n, 2n, 0n, 0n];
  } else if (al_equal(op, "l.spin-hint")) {
    return ["l", "op", 0n, 0n, 128n, 24n];
  } else if (al_equal(op, "l.srem")) {
    return ["l", "op", 2n, 2n, 32n, 0n];
  } else if (al_equal(op, "l.store")) {
    return ["l", "op", 4n, 4n, 2n, 16n];
  } else if (al_equal(op, "l.store.vol")) {
    return ["l", "op", 4n, 4n, 130n, 528n];
  } else if (al_equal(op, "l.storex")) {
    return ["l", "op", 5n, 6n, 2n, 16n];
  } else if (al_equal(op, "l.store.wb")) {
    return ["l", "op", 3n, 4n, 2n, 16n];
  } else if (al_equal(op, "l.store.rel")) {
    return ["l", "op", 4n, 4n, 130n, 24n];
  } else if (al_equal(op, "l.store.sc")) {
    return ["l", "op", 4n, 4n, 130n, 24n];
  } else if (al_equal(op, "l.sub")) {
    return ["l", "op", 2n, 2n, 0n, 0n];
  } else if (al_equal(op, "l.sub.ovf")) {
    return ["l", "op", 2n, 2n, 0n, 0n];
  } else if (al_equal(op, "l.sub.c")) {
    return ["l", "op", 2n, 2n, 0n, 0n];
  } else if (al_equal(op, "l.sym.addr")) {
    return ["l", "op", 1n, 1n, 0n, 1024n];
  } else if (al_equal(op, "l.sys")) {
    return ["l", "op", 1n, 7n, 227n, 16n];
  } else {
    return null;
  }
}

/** Operation metadata table for AIR-L l.t*..l.z* ops (tagging, TC access, unsigned div/rem, atomics, casts). */
function xaAirOpInfoLTz(op) {
  if (al_equal(op, "l.tag")) {
    return ["l", "op", 2n, 2n, 0n, 0n];
  } else if (al_equal(op, "l.tc.load")) {
    return ["l", "op", 1n, 3n, 1n, 16n];
  } else if (al_equal(op, "l.tc.store")) {
    return ["l", "op", 2n, 4n, 2n, 16n];
  } else if (al_equal(op, "l.trunc")) {
    return ["l", "op", 1n, 2n, 0n, 0n];
  } else if (al_equal(op, "l.udiv")) {
    return ["l", "op", 2n, 2n, 32n, 0n];
  } else if (al_equal(op, "l.uge")) {
    return ["l", "op", 2n, 2n, 0n, 0n];
  } else if (al_equal(op, "l.ugt")) {
    return ["l", "op", 2n, 2n, 0n, 0n];
  } else if (al_equal(op, "l.ule")) {
    return ["l", "op", 2n, 2n, 0n, 0n];
  } else if (al_equal(op, "l.ult")) {
    return ["l", "op", 2n, 2n, 0n, 0n];
  } else if (al_equal(op, "l.umulh")) {
    return ["l", "op", 2n, 2n, 0n, 0n];
  } else if (al_equal(op, "l.urem")) {
    return ["l", "op", 2n, 2n, 32n, 0n];
  } else if (al_equal(op, "l.val.bits")) {
    return ["l", "op", 1n, 1n, 0n, 0n];
  } else if (al_equal(op, "l.val.from.i64")) {
    return ["l", "op", 1n, 1n, 0n, 1024n];
  } else if (al_equal(op, "l.xadd")) {
    return ["l", "op", 4n, 4n, 131n, 24n];
  } else if (al_equal(op, "l.xchg")) {
    return ["l", "op", 4n, 4n, 131n, 24n];
  } else if (al_equal(op, "l.xor")) {
    return ["l", "op", 2n, 2n, 0n, 0n];
  } else if (al_equal(op, "l.zext")) {
    return ["l", "op", 1n, 2n, 0n, 0n];
  } else {
    return null;
  }
}

/** Dispatches AIR-L operation descriptor lookup across the five alphabetical sub-tables. */
function xaAirOpInfoL(op) {
  if (((al_len(op) < 3n) || (!(al_at(op, 1n) === 46n)))) {
    return null;
  } else {
    const c2 = al_at(op, 2n);
    if ((c2 <= 101n)) {
      return xaAirOpInfoLAe(op);
    } else if ((c2 <= 108n)) {
      return xaAirOpInfoLFl(op);
    } else if ((c2 <= 112n)) {
      return xaAirOpInfoLMp(op);
    } else if ((c2 <= 115n)) {
      return xaAirOpInfoLRs(op);
    } else {
      return xaAirOpInfoLTz(op);
    }
  }
}

/**
 * Operation metadata table for AIR-L SIMD vector ops (v.*). `v.widen` widens the low lanes of a vector to
 * double-width lanes (f32 -> f64 exactly, i32 -> i64 sign-extended); `v.or` is the lane-wise bitwise OR; `v.extract` reads lane k (scalar type) or the k-th narrower sub-vector (vector type);
 * `v.div` / `v.sqrt` are the lane-wise IEEE-754 `(vec f64 2)` (or x86-64 `(vec f64 4)`) quotient and square root (each
 * lane exactly `l.fdiv` / `l.fsqrt`); `v.zeroupper` marks the end of a 256-bit region (x86-64 `vzeroupper`, a no-op elsewhere).
 * `v.sdot` accumulates signed i16/i8 dot products in i32 lanes; FP16 conversions have separate width and lane rules.
 */
function xaAirOpInfoV(op) {
  if (al_equal(op, "v.load")) {
    return ["l", "op", 3n, 3n, 1n, 16n];
  } else if (al_equal(op, "v.store")) {
    return ["l", "op", 4n, 4n, 2n, 16n];
  } else if (al_equal(op, "v.add")) {
    return ["l", "op", 2n, 2n, 0n, 0n];
  } else if (al_equal(op, "v.sub")) {
    return ["l", "op", 2n, 2n, 0n, 0n];
  } else if (al_equal(op, "v.mul")) {
    return ["l", "op", 2n, 2n, 0n, 0n];
  } else if (al_equal(op, "v.div")) {
    return ["l", "op", 2n, 2n, 0n, 0n];
  } else if (al_equal(op, "v.sqrt")) {
    return ["l", "op", 1n, 1n, 0n, 0n];
  } else if (al_equal(op, "v.min")) {
    return ["l", "op", 2n, 2n, 0n, 0n];
  } else if (al_equal(op, "v.max")) {
    return ["l", "op", 2n, 2n, 0n, 0n];
  } else if (al_equal(op, "v.or")) {
    return ["l", "op", 2n, 2n, 0n, 0n];
  } else if (al_equal(op, "v.and")) {
    return ["l", "op", 2n, 2n, 0n, 0n];
  } else if (al_equal(op, "v.xor")) {
    return ["l", "op", 2n, 2n, 0n, 0n];
  } else if (al_equal(op, "v.fma")) {
    return ["l", "op", 3n, 3n, 0n, 0n];
  } else if (al_equal(op, "v.sdot")) {
    return ["l", "op", 3n, 3n, 0n, 0n];
  } else if (al_equal(op, "v.f16.widen")) {
    return ["l", "op", 2n, 2n, 0n, 0n];
  } else if (al_equal(op, "v.f16.narrow")) {
    return ["l", "op", 2n, 2n, 0n, 0n];
  } else if (al_equal(op, "v.broadcast")) {
    return ["l", "op", 1n, 2n, 0n, 0n];
  } else if (al_equal(op, "v.pack")) {
    return ["l", "op", 3n, 3n, 0n, 0n];
  } else if (al_equal(op, "v.packh")) {
    return ["l", "op", 3n, 3n, 0n, 0n];
  } else if (al_equal(op, "v.cmpeq")) {
    return ["l", "op", 2n, 2n, 0n, 0n];
  } else if (al_equal(op, "v.cmpgt")) {
    return ["l", "op", 2n, 2n, 0n, 0n];
  } else if (al_equal(op, "v.movemask")) {
    return ["l", "op", 1n, 2n, 0n, 0n];
  } else if (al_equal(op, "v.reduce")) {
    return ["l", "op", 1n, 3n, 0n, 0n];
  } else if (al_equal(op, "v.widen")) {
    return ["l", "op", 1n, 2n, 0n, 0n];
  } else if (al_equal(op, "v.extract")) {
    return ["l", "op", 3n, 3n, 0n, 0n];
  } else if (al_equal(op, "v.zeroupper")) {
    return ["l", "op", 0n, 0n, 128n, 0n];
  } else {
    return null;
  }
}

/** Operation metadata table for direct, unboxed, closure, runtime, and external C call instructions. */
function xaAirOpInfoCall(op) {
  if (al_equal(op, "call")) {
    return ["both", "op", 1n, -1n, 127n, 17n];
  } else if (al_equal(op, "call.u")) {
    return ["both", "op", 1n, -1n, 127n, 17n];
  } else if (al_equal(op, "call.clo")) {
    return ["both", "op", 1n, -1n, 127n, 17n];
  } else if (al_equal(op, "call.rt")) {
    return ["both", "op", 1n, -1n, 127n, 17n];
  } else if (al_equal(op, "call.ext")) {
    return ["l", "op", 2n, -1n, 127n, 1041n];
  } else if (al_equal(op, "call.ext.raw")) {
    return ["l", "op", 2n, -1n, 35n, 1040n];
  } else {
    return null;
  }
}

/** Operation metadata table for all AIR block terminators (jump, br, switch, ret, tailcalls, trap, etc.). */
function xaAirOpInfoTerm(op) {
  if (al_equal(op, "jump")) {
    return ["both", "term", 1n, -1n, 0n, 0n];
  } else if (al_equal(op, "br")) {
    return ["both", "term", 3n, 3n, 0n, 0n];
  } else if (al_equal(op, "switch")) {
    return ["both", "term", 2n, -1n, 0n, 0n];
  } else if (al_equal(op, "ret")) {
    return ["both", "term", 0n, -1n, 0n, 0n];
  } else if (al_equal(op, "tailcall")) {
    return ["both", "term", 1n, -1n, 127n, 16n];
  } else if (al_equal(op, "tailcall.u")) {
    return ["both", "term", 1n, -1n, 127n, 16n];
  } else if (al_equal(op, "tailcall.clo")) {
    return ["both", "term", 1n, -1n, 127n, 16n];
  } else if (al_equal(op, "tailcall.rt")) {
    return ["both", "term", 1n, -1n, 127n, 16n];
  } else if (al_equal(op, "h.catch-ret")) {
    return ["h", "term", 0n, -1n, 280n, 17n];
  } else if (al_equal(op, "trap")) {
    return ["both", "term", 1n, -1n, 288n, 16n];
  } else if (al_equal(op, "unreachable")) {
    return ["both", "term", 0n, 0n, 256n, 0n];
  } else {
    return null;
  }
}

/** Top-level operation table lookup returning (level cat min-args max-args eff-mask flags) for any opcode. */
function xaAirOpInfo(op) {
  if (((!stringp(op)) || (al_len(op) === 0n))) {
    return null;
  } else {
    const c0 = al_at(op, 0n);
    if ((c0 === 104n)) {
      return xaAirOpInfoH(op);
    } else if ((c0 === 108n)) {
      return xaAirOpInfoL(op);
    } else if ((c0 === 118n)) {
      return xaAirOpInfoV(op);
    } else if ((c0 === 99n)) {
      return xaAirOpInfoCall(op);
    } else {
      return xaAirOpInfoTerm(op);
    }
  }
}

/** Formats a verifier diagnostic prefixed with [AIR verify], function name, optional block, and src span. */
/** @param {string} msg @returns {string} */
function xaAirVErrFmt(fnName, blkName, src, msg) {
  const p0 = ("[AIR verify] " + al_str(fnName));
  const p1 = ((blkName === null) ? p0 : xaCat4(p0, " (", al_str(blkName), ")"));
  const spos = (numberp(src) ? src : ((vecp(src) && (al_len(src) >= 2n) && al_eq(al_vec_ref(src, 0n), sym("inl"))) ? al_vec_ref(src, 1n) : src));
  const p2 = ((spos === null) ? p1 : xaCat4(p1, " (src ", al_str(spos), ")"));
  return xaCat3(p2, ": ", msg);
}

/** Prepends a formatted AIR verifier diagnostic message to the accumulated error list. */
/** @param {XaAirStrList} errs @param {string} msg @returns {XaAirStrList} */
function xaAirVPushErr(errs, fnName, blkName, src, msg) {
  return cons(xaAirVErrFmt(fnName, blkName, src, msg), errs);
}

/** Returns the number of basic blocks whether stored as a vector or a plain list. */
/** @returns {bigint} */
function xaAirVNblks(blocks) {
  if (vecp(blocks)) {
    return al_len(blocks);
  } else {
    return xaListLen(blocks);
  }
}

/** Indexes the i-th basic block in the compiler's vector representation or in a list fixture. */
/** @param {bigint} i */
function xaAirVBlkAt(blocks, i) {
  if (pairp(blocks)) {
    return nth(i, blocks);
  } else if ((blocks === null)) {
    return null;
  } else {
    return al_vec_ref(blocks, i);
  }
}

/** Returns the instruction count of a block whether stored as a vector or a list. */
/** @returns {bigint} */
function xaAirVNinsts(insts) {
  if (vecp(insts)) {
    return al_len(insts);
  } else {
    return xaListLen(insts);
  }
}

/** Indexes the i-th instruction in the compiler's vector representation or in a list fixture. */
/** @param {bigint} i */
function xaAirVInstAt(insts, i) {
  if (pairp(insts)) {
    return nth(i, insts);
  } else if ((insts === null)) {
    return null;
  } else {
    return al_vec_ref(insts, i);
  }
}

/** Safely extracts the SSA name from a (name type [facts]) parameter entry. */
function xaAirVParamName(p) {
  if (pairp(p)) {
    return head(p);
  } else {
    return null;
  }
}

/** Safely extracts the AIR type from a parameter entry. */
function xaAirVParamType(p) {
  if ((pairp(p) && pairp(tail(p)))) {
    return nth(1n, p);
  } else {
    return null;
  }
}

/** Safely extracts the refinement fact list from a parameter entry. */
function xaAirVParamFacts(p) {
  if ((pairp(p) && pairp(tail(p)) && pairp(tail(tail(p))))) {
    return nth(2n, p);
  } else {
    return null;
  }
}

/** Safely extracts the SSA variable name from a (name type) instruction destination. */
function xaAirVDstName(d) {
  if (pairp(d)) {
    return head(d);
  } else {
    return null;
  }
}

/** Safely extracts the leading tag symbol (var, imm-i, blk-ref, etc.) from a parsed operand. */
function xaAirVOpTag(op) {
  if (pairp(op)) {
    return head(op);
  } else {
    return null;
  }
}

/** Reads the first payload field, returning nil on a short or malformed operand (inline cadr, zero `rt_b_nth` call). */
function xaAirVOpArg1(op) {
  if (pairp(op)) {
    const d = tail(op);
    if (pairp(d)) {
      return head(d);
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Reads the second payload field, returning nil on a short or malformed operand (inline caddr, zero `rt_b_nth` call). */
function xaAirVOpArg2(op) {
  if (pairp(op)) {
    const d = tail(op);
    if (pairp(d)) {
      const d2 = tail(d);
      if (pairp(d2)) {
        return head(d2);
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

/** Linearly tests whether a value is equal to any element of a list. */
/** @template A @param {A} x @param {readonly A[]} xs @returns {boolean} */
function xaAirVInListP(x, xs) {
  if ((xs === null)) {
    return null;
  } else if (al_equal(x, head(xs))) {
    return true;
  } else {
    return xaAirVInListP(x, tail(xs));
  }
}

/** Tail-recursively deduplicates a list of integer block IDs while preserving first-seen order. */
/** @param {XaAirIntList} xs @param {XaAirIntList} acc @returns {XaAirIntList} */
function xaAirVDedupIntsLoop(xs, seen, acc) {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const x = head(xs);
    if ((!(al_truthy(xaSbHasP(x, seen))))) {
      return xaAirVDedupIntsLoop(tail(xs), xaSbPut(x, true, seen), cons(x, acc));
    } else {
      return xaAirVDedupIntsLoop(tail(xs), seen, acc);
    }
  }
}

/** Removes duplicate integer IDs from a list while preserving order. */
/** @param {XaAirIntList} xs @returns {XaAirIntList} */
function xaAirVDedupInts(xs) {
  return xaAirVDedupIntsLoop(xs, null, null);
}

/** Tests bare tags and pair heads without formatting the whole pair for a normal tag key. */
/** @param {readonly unknown[]} items @param {string} key @returns {boolean} */
function xaAirVHasTagP(items, key) {
  if ((items === null)) {
    return null;
  } else {
    const it = head(items);
    if (al_truthy((
      pairp(it)
        ? (
          al_equal(al_str(head(it)), key)
            ? true
            : (
              al_truthy(al_or(stringEqAt(key, 0n, "("), () => stringEqAt(key, 0n, "'")))
                ? al_equal(al_str(it), key)
                : null
            )
        )
        : al_equal(al_str(it), key)
    ))) {
      return true;
    } else {
      return xaAirVHasTagP(tail(items), key);
    }
  }
}

/** Looks up a (key val) pair in an attribute or fact list, returning (t . val) or nil. */
/** @param {readonly unknown[]} items @param {string} key */
function xaAirVGetTagVal(items, key) {
  if ((items === null)) {
    return null;
  } else {
    const it = head(items);
    const tail_2 = (pairp(it) ? tail(it) : null);
    if ((pairp(tail_2) && al_equal(al_str(head(it)), key))) {
      return cons(true, head(tail_2));
    } else {
      return xaAirVGetTagVal(tail(items), key);
    }
  }
}

/** Counts how many (key ...) pair entries in a list match a given tag name. */
/** @param {readonly unknown[]} items @param {string} key @param {bigint} acc @returns {bigint} */
function xaAirVCountTag(items, key, acc) {
  if ((items === null)) {
    return acc;
  } else {
    const it = head(items);
    if ((pairp(it) && al_equal(al_str(head(it)), key))) {
      return xaAirVCountTag(tail(items), key, al_wrap((acc + 1n)));
    } else {
      return xaAirVCountTag(tail(items), key, acc);
    }
  }
}

/** Tests whether an attribute list contains a given attribute key. */
/** @param {readonly unknown[]} attrs @param {string} key @returns {boolean} */
function xaAirVHasAttrP(attrs, key) {
  return xaAirVHasTagP(attrs, key);
}

/** Retrieves the value associated with a key in an attribute list as (t . val) or nil. */
/** @param {readonly unknown[]} attrs @param {string} key */
function xaAirVGetAttr(attrs, key) {
  return xaAirVGetTagVal(attrs, key);
}

/** Tests whether a refinement fact list contains a given fact name. */
/** @param {readonly unknown[]} facts @param {string} fname @returns {boolean} */
function xaAirVHasFactP(facts, fname) {
  return xaAirVHasTagP(facts, fname);
}

/** Retrieves the payload of a structured refinement fact as (t . val) or nil. */
/** @param {readonly unknown[]} facts @param {string} fname */
function xaAirVGetFact(facts, fname) {
  return xaAirVGetTagVal(facts, fname);
}

/** Removes a key from a map-backed verifier set, treating nil as the empty set. */
function xaAirVSetDel(k, m) {
  if ((m === null)) {
    return null;
  } else {
    return mapDel(m, k);
  }
}

/** Removes all block parameter SSA names from a map set (killing block-entry definitions). */
function xaAirVSetDelParams(params, m) {
  if ((params === null)) {
    return m;
  } else {
    return xaAirVSetDelParams(tail(params), xaAirVSetDel(xaAirVParamName(head(params)), m));
  }
}

/** Removes all instruction destination SSA names from a map set (killing instruction definitions). */
function xaAirVSetDelDsts(dsts, m) {
  if ((dsts === null)) {
    return m;
  } else {
    return xaAirVSetDelDsts(tail(dsts), xaAirVSetDel(xaAirVDstName(head(dsts)), m));
  }
}

/**
 * Computes the union of two map-backed verifier sets with first-map values winning: one native unsorted `map-merge`
 * (m2 overwritten by m1), avoiding a redundant pre-merge subset allocation.
 */
function xaAirVSetUnion(m1, m2, orderedKeys) {
  if (((m1 === null) || (al_len(m1) === 0n))) {
    if ((m2 === null)) {
      return new Map();
    } else {
      return m2;
    }
  } else if (((m2 === null) || (al_len(m2) === 0n) || al_eq(m1, m2))) {
    return m1;
  } else {
    return mapMerge(m2, m1);
  }
}

/** True when every key of the non-empty map `m1` is a key of the map `m2` (one native unsorted merge). */
function xaAirVSetKeysSubP(m1, m2) {
  return (al_eq(m1, m2) || al_bool((al_len(mapMerge(m2, m1)) === al_len(m2))));
}

/** Retains keys present in both maps while keeping values from the first map. */
function xaAirVSetInterLoop(keys, m1, m2, acc) {
  if ((keys === null)) {
    return acc;
  } else {
    const k = head(keys);
    const h1 = xaSbGet(k, m1);
    if (((!(h1 === null)) && al_truthy(xaSbHasP(k, m2)))) {
      return xaAirVSetInterLoop(tail(keys), m1, m2, xaSbPut(k, tail(h1), acc));
    } else {
      return xaAirVSetInterLoop(tail(keys), m1, m2, acc);
    }
  }
}

/**
 * Computes the intersection of two map-backed verifier sets (values from the first map): `m1` itself when its keys
 * all lie in `m2`, else a scan of the smaller map's keys.
 */
function xaAirVSetInter(m1, m2, orderedKeys) {
  if (((m1 === null) || (al_len(m1) === 0n))) {
    return new Map();
  } else if (((m2 === null) || (al_len(m2) === 0n))) {
    return new Map();
  } else if ((al_len(m1) <= al_len(m2))) {
    if (al_truthy(xaAirVSetKeysSubP(m1, m2))) {
      return m1;
    } else {
      return xaAirVSetInterLoop(mapKeys(m1), m1, m2, new Map());
    }
  } else {
    return xaAirVSetInterLoop(mapKeys(m2), m1, m2, new Map());
  }
}

/** Tests set equality between two map-backed sets via cardinality and key containment. */
function xaAirVSetEqP(m1, m2, orderedKeys) {
  const n1 = ((m1 === null) ? 0n : al_len(m1));
  const n2 = ((m2 === null) ? 0n : al_len(m2));
  if ((!(n1 === n2))) {
    return null;
  } else if ((n1 === 0n)) {
    return true;
  } else {
    return xaAirVSetKeysSubP(m1, m2);
  }
}

/**
 * True when `new`, the xa-air-v-set-union of the set `old` (nil for empty) with another set, has more members than
 * `old`: a union contains `old`, so equal sizes mean equal sets and no key scan is needed.
 */
function xaAirVSetGrewP(old, new_) {
  return al_bool((!(((old === null) ? 0n : al_len(old)) === ((new_ === null) ? 0n : al_len(new_)))));
}

/** Pushes a block ID onto a dataflow worklist if not already queued, updating the membership map. */
function xaAirVWlPush(b, wl, inWl) {
  if ((!(al_truthy(xaSbHasP(b, inWl))))) {
    return cons(cons(b, wl), xaSbPut(b, true, inWl));
  } else {
    return cons(wl, inWl);
  }
}

/** Enqueues a list of block IDs onto a deduplicated dataflow worklist. */
function xaAirVWlPushList(bs, wl, inWl) {
  if ((bs === null)) {
    return cons(wl, inWl);
  } else {
    const p = xaAirVWlPush(head(bs), wl, inWl);
    return xaAirVWlPushList(tail(bs), head(p), tail(p));
  }
}

/** Initializes a deduplicated dataflow worklist and membership map from an ordered block list. */
function xaAirVWlInitLoop(bs, wl, inWl) {
  if ((bs === null)) {
    return cons(reverse(wl), inWl);
  } else {
    const b = head(bs);
    if ((!(al_truthy(xaSbHasP(b, inWl))))) {
      return xaAirVWlInitLoop(tail(bs), cons(b, wl), xaSbPut(b, true, inWl));
    } else {
      return xaAirVWlInitLoop(tail(bs), wl, inWl);
    }
  }
}

/** Records unique SSA destination names of an instruction into a seen-set and ordered list. */
function xaAirVCollectAllVarsDsts(dsts, seen, acc) {
  if ((dsts === null)) {
    return cons(seen, acc);
  } else {
    const nm = xaAirVDstName(head(dsts));
    if ((!(al_truthy(xaSbHasP(nm, seen))))) {
      return xaAirVCollectAllVarsDsts(tail(dsts), xaSbPut(nm, true, seen), cons(nm, acc));
    } else {
      return xaAirVCollectAllVarsDsts(tail(dsts), seen, acc);
    }
  }
}

/** Records unique SSA parameter names into a seen-set and ordered list. */
function xaAirVCollectAllVarsParams(params, seen, acc) {
  if ((params === null)) {
    return cons(seen, acc);
  } else {
    const nm = xaAirVParamName(head(params));
    if ((!(al_truthy(xaSbHasP(nm, seen))))) {
      return xaAirVCollectAllVarsParams(tail(params), xaSbPut(nm, true, seen), cons(nm, acc));
    } else {
      return xaAirVCollectAllVarsParams(tail(params), seen, acc);
    }
  }
}

/** Collects unique SSA variable names defined across a block's instruction array. */
function xaAirVCollectAllVarsInsts(insts, i, n, seen, acc) {
  if ((i >= n)) {
    return cons(seen, acc);
  } else {
    const inst = xaAirVInstAt(insts, i);
    const res = xaAirVCollectAllVarsDsts(xaAirInstDsts(inst), seen, acc);
    return xaAirVCollectAllVarsInsts(insts, al_wrap((i + 1n)), n, head(res), tail(res));
  }
}

/** Collects all SSA variable names defined across every block when valord is not pre-populated. */
function xaAirVCollectAllVarsBlks(blocks, b, nb, seen, acc) {
  if ((b >= nb)) {
    return reverse(acc);
  } else {
    const blk = xaAirVBlkAt(blocks, b);
    const r1 = xaAirVCollectAllVarsParams(xaAirBlkParams(blk), seen, acc);
    const insts = xaAirBlkInsts(blk);
    const r2 = xaAirVCollectAllVarsInsts(insts, 0n, xaAirVNinsts(insts), head(r1), tail(r1));
    return xaAirVCollectAllVarsBlks(blocks, al_wrap((b + 1n)), nb, head(r2), tail(r2));
  }
}

/** Returns the function's canonical SSA variable order, scanning blocks if valord is absent. */
function xaAirVOrderedVars(fn) {
  const vo = xaAirFnValord(fn);
  if ((!(vo === null))) {
    return vo;
  } else {
    const blocks = xaAirFnBlocks(fn);
    return xaAirVCollectAllVarsBlks(blocks, 0n, xaAirVNblks(blocks), null, null);
  }
}

/** Looks up an SSA variable's metadata tuple (vid ty facts blk idx op) in valtbl (nil when absent or without a table). */
function xaAirVValEntry(vname, valtbl) {
  if ((valtbl === null)) {
    return null;
  } else {
    return (valtbl.get(vname) ?? null);
  }
}

/** Looks up an SSA variable's declared AIR type from valtbl; nth already handles an absent entry. */
function xaAirVValType(vname, valtbl) {
  return nth(1n, ((valtbl === null) ? null : (valtbl.get(vname) ?? null)));
}

/** Looks up an SSA variable's declared refinement facts from valtbl. */
function xaAirVValFacts(vname, valtbl) {
  return nth(2n, ((valtbl === null) ? null : (valtbl.get(vname) ?? null)));
}

/** Infers an operand's AIR type from valtbl for SSA vars or from immediate literal tags. */
function xaAirVOpType(op, valtbl) {
  const tag = xaAirVOpTag(op);
  if (al_eq(tag, sym("var"))) {
    return xaAirVValType(xaAirVOpArg1(op), valtbl);
  } else if (al_eq(tag, sym("imm-i"))) {
    return "i64";
  } else if (al_eq(tag, sym("imm-f"))) {
    return "f64";
  } else if (al_eq(tag, sym("imm-nil"))) {
    return "val";
  } else if (al_eq(tag, sym("imm-t"))) {
    return "val";
  } else if (al_eq(tag, sym("imm-sym"))) {
    return "val";
  } else if (al_eq(tag, sym("imm-str"))) {
    return "val";
  } else if (al_eq(tag, sym("imm-data"))) {
    return "val";
  } else {
    return null;
  }
}

/** Tests whether a non-nil AIR type equals a given scalar type name. */
function xaAirVTypeIsP(ty, name) {
  return (al_bool((!(ty === null))) && al_equal(al_str(ty), name));
}

/** Checks whether a static data kind represents a tagged heap `val` constant. */
function xaAirVDataKindValP(kind) {
  return (
    al_equal(kind, "string") ||
    (
      al_equal(kind, "bytes") ||
      (
        al_equal(kind, "symbol") ||
        (
          al_equal(kind, "bigint") ||
          (
            al_equal(kind, "u8-vec") ||
            (
              al_equal(kind, "i32-vec") ||
              (
                al_equal(kind, "i64-vec") ||
                (al_equal(kind, "pair") || (al_equal(kind, "vec") || al_equal(kind, "map")))
              )
            )
          )
        )
      )
    )
  );
}

/** Checks whether an operand evaluates to a tagged `val`, resolving `imm-data` via the module data-kind map. */
function xaAirVOpIsValP(op, valtbl, dataMap) {
  if (al_eq(xaAirVOpTag(op), sym("imm-data"))) {
    const kind = xaSbGetVal(xaAirVOpArg1(op), dataMap);
    return xaAirVDataKindValP(kind);
  } else {
    return xaAirVTypeIsP(xaAirVOpType(op, valtbl), "val");
  }
}

/** Tests whether a type is one of the unboxed raw integer types (i8, i16, i32, i64). */
function xaAirVRawIntTypeP(ty) {
  const s = (stringp(ty) ? ty : (symbolp(ty) ? al_str(ty) : ""));
  return (al_equal(s, "i64") || (al_equal(s, "i32") || (al_equal(s, "i16") || al_equal(s, "i8"))));
}

/** Tests whether a type is an unboxed scalar float type (f32 or f64). */
function xaAirVFloatTypeP(ty) {
  const s = (stringp(ty) ? ty : (symbolp(ty) ? al_str(ty) : ""));
  return (al_equal(s, "f64") || al_equal(s, "f32"));
}

/** Tests whether a type is a structured (vec elem lanes) SIMD vector type. */
function xaAirVVecTypeP(ty) {
  return (pairp(ty) && (al_equal(head(ty), sym("vec")) && (pairp(tail(ty)) && pairp(tail(tail(ty))))));
}

/** Identifies the signed-dot and FP16 conversion ops that use the W13-D operand shape checks. */
/** @returns {boolean} */
function xaAirVTypingW13OpP(opstr) {
  return (
    al_equal(opstr, "v.sdot") ||
    (
      al_equal(opstr, "v.f16.widen") ||
      (
        al_equal(opstr, "v.f16.narrow") ||
        (al_equal(opstr, "l.f16.widen") || al_equal(opstr, "l.f16.narrow"))
      )
    )
  );
}

/** True when `ty` is exactly the vector type `(vec EL N)`. */
/** @param {string} el @param {bigint} n @returns {boolean} */
function xaAirVVecShapeP(ty, el, n) {
  return (
    al_truthy(xaAirVVecTypeP(ty))
      ? (al_equal(al_str(nth(1n, ty)), el) && al_equal(nth(2n, ty), n))
      : null
  );
}

/**
 * Operand and result types of the W13-D ops (Section 8.1): `v.sdot` into `(vec i32 4)` from i16x8 or i8x16 pairs,
 * the f16 widen/narrow lane forms between `(vec i16 8)` and `(vec f32 4)`, and the scalar `i64` <-> `f32` forms.
 */
function xaAirVCheckInstTypingW13(inst, valtbl, fnName, blkName, errs) {
  const opstr = al_str(xaAirInstOp(inst));
  const args = xaAirInstArgs(inst);
  const dsts = xaAirInstDsts(inst);
  const src = xaAirInstSrc(inst);
  const d0ty = ((pairp(dsts) && (tail(dsts) === null)) ? xaAirVParamType(head(dsts)) : null);
  const nargs = xaListLen(args);
  const t0 = ((nargs >= 1n) ? xaAirVOpType(nth(0n, args), valtbl) : null);
  const t1 = ((nargs >= 2n) ? xaAirVOpType(nth(1n, args), valtbl) : null);
  const t2 = ((nargs >= 3n) ? xaAirVOpType(nth(2n, args), valtbl) : null);
  const ok = (al_equal(opstr, "v.sdot") ? (
    (nargs === 3n)
      ? (
        al_truthy(xaAirVVecShapeP(d0ty, "i32", 4n))
          ? (
            al_truthy(xaAirVVecShapeP(t0, "i32", 4n))
              ? al_or(
                (al_truthy(xaAirVVecShapeP(t1, "i16", 8n)) ? xaAirVVecShapeP(t2, "i16", 8n) : null),
                () => (al_truthy(xaAirVVecShapeP(t1, "i8", 16n)) ? xaAirVVecShapeP(t2, "i8", 16n) : null)
              )
              : null
          )
          : null
      )
      : null
  ) : (al_equal(opstr, "v.f16.widen") ? (() => {
    const h = nth(1n, args);
    return (
      (nargs === 2n)
        ? (
          al_truthy(xaAirVVecShapeP(d0ty, "f32", 4n))
            ? (
              al_truthy(xaAirVVecShapeP(t0, "i16", 8n))
                ? (
                  al_eq(xaAirVOpTag(h), sym("imm-i")) &&
                  (al_equal(xaAirVOpArg1(h), 0n) || al_equal(xaAirVOpArg1(h), 1n))
                )
                : null
            )
            : null
        )
        : null
    );
  })() : (al_equal(opstr, "v.f16.narrow") ? (
    (nargs === 2n)
      ? (
        al_truthy(xaAirVVecShapeP(d0ty, "i16", 8n))
          ? (al_truthy(xaAirVVecShapeP(t0, "f32", 4n)) ? xaAirVVecShapeP(t1, "f32", 4n) : null)
          : null
      )
      : null
  ) : (al_equal(opstr, "l.f16.widen") ? (
    (nargs === 1n)
      ? (al_truthy(xaAirVTypeIsP(d0ty, "f32")) ? xaAirVTypeIsP(t0, "i64") : null)
      : null
  ) : (
    (nargs === 1n)
      ? (al_truthy(xaAirVTypeIsP(d0ty, "i64")) ? xaAirVTypeIsP(t0, "f32") : null)
      : null
  )))));
  if (al_truthy(ok)) {
    return errs;
  } else {
    return xaAirVPushErr(errs, fnName, blkName, src, (opstr + " has invalid operand or result types"));
  }
}

/** Whether a `v.extract` sub-vector result is 4, 8 or 16 bytes (the part sizes both backends move as one unit). */
function xaAirVExtractPartBytesOkP(vty) {
  const ety = al_str(nth(1n, vty));
  const eb = ((al_equal(ety, "i8") || al_equal(ety, "u8")) ? 1n : (al_equal(ety, "i16") ? 2n : ((al_equal(ety, "i32") || al_equal(ety, "f32")) ? 4n : 8n)));
  const nb = (eb * nth(2n, vty));
  return (al_bool((nb === 4n)) || (al_bool((nb === 8n)) || al_bool((nb === 16n))));
}

/** Tests whether a type belongs to the FP/SIMD register class (scalar float or vector). */
function xaAirVFpTypeP(ty) {
  return al_or(xaAirVFloatTypeP(ty), () => xaAirVVecTypeP(ty));
}

/** Enforces the ABI limit of at most 8 GPR-class and 8 FP-class multi-value returns. */
function xaAirVCheckMvCounts(gcnt, fcnt, ctx, fnName, blkName, src, errs) {
  const e1 = (
    (gcnt > 8n)
      ? xaAirVPushErr(errs, fnName, blkName, src, xaCat4(ctx, " exceeds max 8 GPR-class return values (got ", al_str(gcnt), ")"))
      : errs
  );
  if ((fcnt > 8n)) {
    return xaAirVPushErr(e1, fnName, blkName, src, xaCat4(ctx, " exceeds max 8 FP-class return values (got ", al_str(fcnt), ")"));
  } else {
    return e1;
  }
}

/** Tallies GPR-class vs. FP-class return slots across a function's return type signature. */
function xaAirVCountMvTypes(tys, gcnt, fcnt) {
  if ((tys === null)) {
    return cons(gcnt, fcnt);
  } else if (al_truthy(xaAirVFpTypeP(head(tys)))) {
    return xaAirVCountMvTypes(tail(tys), gcnt, al_wrap((fcnt + 1n)));
  } else {
    return xaAirVCountMvTypes(tail(tys), al_wrap((gcnt + 1n)), fcnt);
  }
}

/** Tallies GPR-class vs. FP-class return slots across the operands of a ret terminator. */
function xaAirVCountMvOps(ops, valtbl, gcnt, fcnt) {
  if ((ops === null)) {
    return cons(gcnt, fcnt);
  } else {
    const ty = xaAirVOpType(head(ops), valtbl);
    if (al_truthy(xaAirVFpTypeP(ty))) {
      return xaAirVCountMvOps(tail(ops), valtbl, gcnt, al_wrap((fcnt + 1n)));
    } else {
      return xaAirVCountMvOps(tail(ops), valtbl, al_wrap((gcnt + 1n)), fcnt);
    }
  }
}

/** Tallies GPR-class vs. FP-class return slots across the destinations of a multi-value call. */
function xaAirVCountMvDsts(dsts, gcnt, fcnt) {
  if ((dsts === null)) {
    return cons(gcnt, fcnt);
  } else {
    const ty = xaAirVParamType(head(dsts));
    if (al_truthy(xaAirVFpTypeP(ty))) {
      return xaAirVCountMvDsts(tail(dsts), gcnt, al_wrap((fcnt + 1n)));
    } else {
      return xaAirVCountMvDsts(tail(dsts), al_wrap((gcnt + 1n)), fcnt);
    }
  }
}

/** Counts overflow qwords spilled into TC extra-args beyond 6 GPR and 8 XMM parameter registers. */
function xaAirVExtraQwordsParams(params, gidx, fidx, eidx) {
  if ((params === null)) {
    return eidx;
  } else {
    const ty = xaAirVParamType(head(params));
    if (al_truthy(xaAirVVecTypeP(ty))) {
      if ((fidx < 8n)) {
        return xaAirVExtraQwordsParams(tail(params), gidx, al_wrap((fidx + 1n)), eidx);
      } else {
        return xaAirVExtraQwordsParams(tail(params), gidx, al_wrap((fidx + 1n)), al_wrap((eidx + 2n)));
      }
    } else if (al_truthy(xaAirVFloatTypeP(ty))) {
      if ((fidx < 8n)) {
        return xaAirVExtraQwordsParams(tail(params), gidx, al_wrap((fidx + 1n)), eidx);
      } else {
        return xaAirVExtraQwordsParams(tail(params), gidx, al_wrap((fidx + 1n)), al_wrap((eidx + 1n)));
      }
    } else if ((gidx < 6n)) {
      return xaAirVExtraQwordsParams(tail(params), al_wrap((gidx + 1n)), fidx, eidx);
    } else {
      return xaAirVExtraQwordsParams(tail(params), al_wrap((gidx + 1n)), fidx, al_wrap((eidx + 1n)));
    }
  }
}

/** Counts overflow qwords needed in TC extra-args for a call site's argument operands. */
function xaAirVExtraQwordsOps(ops, valtbl, gidx, fidx, eidx) {
  if ((ops === null)) {
    return eidx;
  } else {
    const ty = xaAirVOpType(head(ops), valtbl);
    if (al_truthy(xaAirVVecTypeP(ty))) {
      if ((fidx < 8n)) {
        return xaAirVExtraQwordsOps(tail(ops), valtbl, gidx, al_wrap((fidx + 1n)), eidx);
      } else {
        return xaAirVExtraQwordsOps(tail(ops), valtbl, gidx, al_wrap((fidx + 1n)), al_wrap((eidx + 2n)));
      }
    } else if (al_truthy(xaAirVFloatTypeP(ty))) {
      if ((fidx < 8n)) {
        return xaAirVExtraQwordsOps(tail(ops), valtbl, gidx, al_wrap((fidx + 1n)), eidx);
      } else {
        return xaAirVExtraQwordsOps(tail(ops), valtbl, gidx, al_wrap((fidx + 1n)), al_wrap((eidx + 1n)));
      }
    } else if ((gidx < 6n)) {
      return xaAirVExtraQwordsOps(tail(ops), valtbl, al_wrap((gidx + 1n)), fidx, eidx);
    } else {
      return xaAirVExtraQwordsOps(tail(ops), valtbl, al_wrap((gidx + 1n)), fidx, al_wrap((eidx + 1n)));
    }
  }
}

/** Verifies that overflow call arguments fit within the 1024-qword TC extra-args buffer. */
function xaAirVCheckExtraArgs(eidx, ctx, fnName, blkName, src, errs) {
  if ((eidx > 1024n)) {
    return xaAirVPushErr(errs, fnName, blkName, src, (ctx + ": Too many call arguments (max 1030; extra-args exceeds 1024 qwords)"));
  } else {
    return errs;
  }
}

/** Extracts all referenced SSA variable names from operands, descending into blk-ref and sw-arm args. */
function xaAirVCollectVarsWl(wl, acc) {
  if ((wl === null)) {
    return reverse(acc);
  } else {
    const op = head(wl);
    const rem = tail(wl);
    const tag = xaAirVOpTag(op);
    if (al_eq(tag, sym("var"))) {
      return xaAirVCollectVarsWl(rem, cons(xaAirVOpArg1(op), acc));
    } else if (al_eq(tag, sym("blk-ref"))) {
      return xaAirVCollectVarsWl(xaAppendFast(xaAirVOpArg2(op), rem), acc);
    } else if (al_eq(tag, sym("sw-arm"))) {
      const bref = xaAirVOpArg2(op);
      if (al_eq(xaAirVOpTag(bref), sym("blk-ref"))) {
        return xaAirVCollectVarsWl(xaAppendFast(xaAirVOpArg2(bref), rem), acc);
      } else {
        return xaAirVCollectVarsWl(rem, acc);
      }
    } else {
      return xaAirVCollectVarsWl(rem, acc);
    }
  }
}

/** Returns all SSA variable names read by an instruction's operands. */
function xaAirVInstVars(inst) {
  return xaAirVCollectVarsWl(xaAirInstArgs(inst), null);
}

/** Returns all SSA variable names read by a block terminator's operands and branch arguments. */
function xaAirVTermVars(term) {
  return xaAirVCollectVarsWl(xaAirTermArgs(term), null);
}

/** Extracts the flags bitmask (field 5) from an xa-air-op-info descriptor. */
function xaAirVOpFlags(info) {
  if (pairp(info)) {
    const t5 = tail(tail(tail(tail(tail(info)))));
    if (pairp(t5)) {
      return head(t5);
    } else {
      return 0n;
    }
  } else {
    return 0n;
  }
}

/** Extracts the default effect bitmask (field 4) from an xa-air-op-info descriptor. */
function xaAirVOpEff(info) {
  if (pairp(info)) {
    const t4 = tail(tail(tail(tail(info))));
    if (pairp(t4)) {
      return head(t4);
    } else {
      return 0n;
    }
  } else {
    return 0n;
  }
}

/** Extracts an optional extra capability tag (field 6) from an op descriptor if present. */
function xaAirVOpExtraCap(info) {
  if (pairp(info)) {
    const t5 = tail(tail(tail(tail(tail(info)))));
    if ((pairp(t5) && pairp(tail(t5)))) {
      return head(tail(t5));
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Extracts the target function or runtime symbol name from the leading argument of a call op. */
function xaAirVCalleeName(args) {
  if ((args === null)) {
    return null;
  } else {
    const a0 = head(args);
    const tag = xaAirVOpTag(a0);
    if ((al_eq(tag, sym("imm-sym")) || al_eq(tag, sym("imm-str")))) {
      return al_str(xaAirVOpArg1(a0));
    } else if (stringp(a0)) {
      return a0;
    } else if (symbolp(a0)) {
      return al_str(a0);
    } else {
      return null;
    }
  }
}

/** Tests whether an opcode is a direct function call or tailcall (call, call.u, tailcall, tailcall.u). */
function xaAirVCallOpP(opstr) {
  return (
    al_equal(opstr, "call") ||
    (al_equal(opstr, "call.u") || (al_equal(opstr, "tailcall") || al_equal(opstr, "tailcall.u")))
  );
}

/**
 * Module function an op charges at its effective mask: a direct call's callee, or the module function an h.clo.new
 * packs (xa-air-v-clo-local) other than a (dyn Trait) thunk (whose packing charges nothing); nil for anything else.
 */
function xaAirVEffDep(opstr, args, fnMap) {
  const clo = al_equal(opstr, "h.clo.new");
  const cn = ((al_truthy(clo) || al_truthy(xaAirVCallOpP(opstr))) ? xaAirVCalleeName(args) : null);
  if ((stringp(cn) &&
    (!(al_truthy(clo) && al_truthy(xaAirVDynThunkP(cn)))) &&
    (!((al_truthy(clo) ? xaAirVCloLocal(cn, fnMap) : xaSbGetVal(cn, fnMap)) === null)))) {
    return cn;
  } else {
    return null;
  }
}

/**
 * True for an h.clo.new target name that never denotes a module function: a `__xa_b_*` builtin alias, which every
 * backend resolves to the builtin's closure first, or an `__acr_b_*` ACR builtin closure, which the ACR backends' label
 * map (xa-acr-all-bclo-fn-lbls) binds over any module function of that name.
 */
function xaAirVCloBuiltinNameP(name) {
  return al_or(stringEqAt(name, 0n, "__xa_b_"), () => stringEqAt(name, 0n, "__acr_b_"));
}

/**
 * Module function record an h.clo.new of `name` packs, resolved as the backends' closure labels are: nil for a builtin
 * closure name (xa-air-v-clo-builtin-name-p), even when a module function has that name.
 */
function xaAirVCloLocal(name, fnMap) {
  if ((stringp(name) && (!al_truthy(xaAirVCloBuiltinNameP(name))))) {
    return xaSbGetVal(name, fnMap);
  } else {
    return null;
  }
}

/**
 * Compiler-validated sibling signature `(arity rets caps)` an h.clo.new of `name` packs when it names neither a module
 * function nor a builtin closure, or nil.
 */
function xaAirVCloExt(name, fnMap) {
  if ((stringp(name) &&
    (!al_truthy(xaAirVCloBuiltinNameP(name))) &&
    (xaSbGetVal(name, fnMap) === null))) {
    return xaSbGetVal(name, xaSbGetVal(sym("xa-verify-extern-sigs"), fnMap));
  } else {
    return null;
  }
}

/**
 * True when `nm` is a compiler-generated `(dyn Trait)` vtable thunk (`__xat_dyn_*`): user source cannot name it,
 * and packing a dyn value does not charge the thunk's capabilities (each dyn method call charges its own effects).
 */
function xaAirVDynThunkP(nm) {
  return (stringp(nm) && (al_bool((al_len(nm) > 10n)) && al_equal(al_sub(nm, 0n, 10n), "__xat_dyn_")));
}

/** True for a capability mask, a fixnum in 0..1023. */
function xaAirVCapMaskP(m) {
  return (numberp(m) && (al_bool((m >= 0n)) && al_bool((m <= 1023n))));
}

/**
 * Declared caps of the module function an h.clo.new charges at its effective mask (xa-air-v-eff-dep): the lowering
 * copies them onto the op's (cap ...) / (caps ...) attrs, so those attrs may name them too; 0 for any other op.
 */
function xaAirVCloDeclMask(opstr, args, fnMap) {
  const dep = (al_equal(opstr, "h.clo.new") ? xaAirVEffDep(opstr, args, fnMap) : null);
  const d = ((dep === null) ? null : xaAirFnCaps(xaSbGetVal(dep, fnMap)));
  if (al_truthy(xaAirVCapMaskP(d))) {
    return d;
  } else {
    return 0n;
  }
}

/**
 * Capabilities an op's (cap ...) / (caps ...) attrs may name: the function's own, plus, once the module's effective
 * masks are attached to `fn-map`, the declared caps of the module function an h.clo.new packs (xa-air-v-clo-decl-mask).
 * Unknown names and bits beyond both still fail, and the target's effective mask is charged separately.
 */
function xaAirVAttrAllowed(opstr, args, fnCaps, fnMap) {
  if ((al_equal(opstr, "h.clo.new") &&
    al_truthy(xaAirVCapMaskP(fnCaps)) &&
    (!(xaSbGetVal(sym("xa-verify-eff-caps"), fnMap) === null)))) {
    return (fnCaps | xaAirVCloDeclMask(opstr, args, fnMap));
  } else {
    return fnCaps;
  }
}

/** Bits of the mask `req` that `allowed` does not grant (fs-rw also granting fs-ro, as xa-air-cap-allowed-p reads it). */
function xaAirVCapMinus(req, allowed) {
  return al_wrap((req - (req & (((allowed & 4n) === 0n) ? allowed : (allowed | 2n)))));
}

/**
 * The function map a module's functions are verified against, with an unprivileged module's effective capability masks
 * (xa-air-v-eff-caps-map) attached; every module-level verifier entry builds it this way, so they agree.
 */
function xaAirVAttachEffCaps(funcs, fnMap, privP) {
  if (al_truthy(privP)) {
    return fnMap;
  } else {
    return mapPut(fnMap, sym("xa-verify-eff-caps"), xaAirVEffCapsMap(funcs, fnMap));
  }
}

/** Mask a capability requirement charges (nil, a mask, a name or a list of them) OR'ed onto `acc`. */
function xaAirVReqMask(req, acc) {
  if ((req === null)) {
    return acc;
  } else if (pairp(req)) {
    return xaAirVReqMask(tail(req), (acc | xaAirVCapAtomMask(head(req))));
  } else {
    return (acc | xaAirVCapAtomMask(req));
  }
}

/**
 * Mask one capability (a mask or a name) charges; an unknown name or a nested list, which the verifier's own check
 * rejects, charges all 10 bits.
 */
function xaAirVCapAtomMask(r) {
  if (numberp(r)) {
    return r;
  } else if (pairp(r)) {
    return 1023n;
  } else {
    const b = xaAirCapBit(al_str(r));
    if ((b === 0n)) {
      return 1023n;
    } else {
      return b;
    }
  }
}

/** Mask of the (cap ...) / (caps ...) attrs of an op, as the AIR verifier checks them, OR'ed onto `acc`. */
function xaAirVAttrsReqMask(attrs, acc) {
  if ((attrs === null)) {
    return acc;
  } else {
    const a = head(attrs);
    return xaAirVAttrsReqMask(tail(attrs), ((!pairp(a)) ? acc : ((al_equal(al_str(head(a)), "cap") && pairp(tail(a))) ? xaAirVReqMask(nth(1n, a), acc) : (al_equal(al_str(head(a)), "caps") ? xaAirVReqMask(tail(a), acc) : acc))));
  }
}

/**
 * Seed map of xa-air-v-eff-fp: the name of each `(name own . deps)` summary of `ss` to its own mask (OR'ed when a
 * name repeats).
 */
function xaAirVEffSeed(ss, em) {
  if ((ss === null)) {
    return em;
  } else {
    const s = head(ss);
    return xaAirVEffSeed(tail(ss), mapPut(em, head(s), ((em.has(head(s)) ? (em.get(head(s)) ?? null) : 0n) | nth(1n, s))));
  }
}

/**
 * Least fixpoint of the capability summaries `ss` from the seed `em`: each mask grows by its dependencies' masks until a
 * sweep changes none (masks only grow, so it ends); an unknown dependency charges all 10 bits.
 */
function xaAirVEffFp(ss, em) {
  const r = xaAirVEffSweep(ss, em, null);
  if (al_truthy(tail(r))) {
    return xaAirVEffFp(ss, head(r));
  } else {
    return head(r);
  }
}

/** One sweep of xa-air-v-eff-fp over `ss`, returning `(em . changed)`. */
function xaAirVEffSweep(ss, em, chg) {
  if ((ss === null)) {
    return cons(em, chg);
  } else {
    const s = head(ss);
    const old = (em.get(head(s)) ?? null);
    const new_ = xaAirVEffDepsOr(tail(tail(s)), em, old);
    if ((new_ === old)) {
      return xaAirVEffSweep(tail(ss), em, chg);
    } else {
      return xaAirVEffSweep(tail(ss), mapPut(em, head(s), new_), true);
    }
  }
}

/** `acc` OR'ed with the masks in `em` of the names `deps`. */
function xaAirVEffDepsOr(deps, em, acc) {
  if ((deps === null)) {
    return acc;
  } else {
    return xaAirVEffDepsOr(tail(deps), em, (acc | (em.has(head(deps)) ? (em.get(head(deps)) ?? null) : 1023n)));
  }
}

/**
 * `(name own . deps)` summaries of `funcs` onto `acc`: own is the body's charges plus the declared !dyn, or the declared
 * caps alone (every bit when not a mask) for a body with a direct call out of the module.
 */
function xaAirVEffSumms(funcs, fnMap, acc) {
  if ((funcs === null)) {
    return acc;
  } else {
    const f = head(funcs);
    const d = xaAirFnCaps(f);
    const bs = xaAirFnBlocks(f);
    const s = (
      numberp(d)
        ? xaAirVEffBlks(bs, 0n, xaAirVNblks(bs), fnMap, cons((d & 256n), null))
        : sym("unk")
    );
    return xaAirVEffSumms(tail(funcs), fnMap, cons(cons(xaAirFnName(f), (al_eq(s, sym("unk")) ? [(numberp(d) ? d : 1023n)] : s)), acc));
  }
}

/**
 * Effective capability masks (name -> mask) of `funcs`, the least fixpoint the frontend's transitive inference
 * (xa-fncap-fp-loop) computes: calling or packing a function that declares more than it uses needs only what it uses.
 */
function xaAirVEffCapsMap(funcs, fnMap) {
  const ss = xaAirVEffSumms(funcs, fnMap, null);
  return xaAirVEffFp(ss, xaAirVEffSeed(ss, new Map()));
}

/**
 * Capability mask a call or closure of module function `name` (record `f`) needs: its effective mask when the module's
 * xa-air-v-eff-caps-map is attached to `fn-map`, else its declared caps.
 */
function xaAirVFnEffCaps(name, f, fnMap) {
  const em = xaSbGetVal(sym("xa-verify-eff-caps"), fnMap);
  const m = (((!(em === null)) && em.has(name)) ? (em.get(name) ?? null) : null);
  if (numberp(m)) {
    return m;
  } else {
    return xaAirFnCaps(f);
  }
}

/** Tests whether an instruction opcode is any non-tail call (call, call.u, call.clo, call.rt, call.ext, call.ext.raw, h.mv.call). */
function xaAirVAnyCallOpP(opstr) {
  return (
    al_equal(opstr, "call") ||
    (
      al_equal(opstr, "call.u") ||
      (
        al_equal(opstr, "call.clo") ||
        (
          al_equal(opstr, "call.rt") ||
          (
            al_equal(opstr, "call.ext") ||
            (al_equal(opstr, "call.ext.raw") || al_equal(opstr, "h.mv.call"))
          )
        )
      )
    )
  );
}

/** Tests whether a terminator opcode is any tailcall variant. */
function xaAirVTailcallOpP(opstr) {
  return (
    al_equal(opstr, "tailcall") ||
    (
      al_equal(opstr, "tailcall.u") ||
      (al_equal(opstr, "tailcall.clo") || al_equal(opstr, "tailcall.rt"))
    )
  );
}

/** Extracts and ORs numeric (eff ...)/(effects ...) override masks from an instruction's attributes. */
function xaAirVAttrEffMask(attrs, acc, foundP) {
  if ((attrs === null)) {
    return cons(foundP, acc);
  } else {
    const a = head(attrs);
    if ((pairp(a) &&
      (al_equal(al_str(head(a)), "eff") || al_equal(al_str(head(a)), "effects")) &&
      pairp(tail(a)))) {
      const v = nth(1n, a);
      if (numberp(v)) {
        return xaAirVAttrEffMask(tail(attrs), (acc | v), true);
      } else {
        return xaAirVAttrEffMask(tail(attrs), acc, foundP);
      }
    } else {
      return xaAirVAttrEffMask(tail(attrs), acc, foundP);
    }
  }
}

/** Shares the safepoint rules with callers that have already decoded the opcode flags. */
function xaAirVSafepointOpP(inst, opstr, flags, fnMap, privP) {
  if ((al_equal(opstr, "call") || al_equal(opstr, "call.u"))) {
    const cname = xaAirVCalleeName(xaAirInstArgs(inst));
    const callee = ((cname === null) ? null : xaSbGetVal(cname, fnMap));
    if ((callee === null)) {
      return true;
    } else {
      const ceff = xaAirFnEffects(callee);
      return (
        (!(ceff === null))
          ? ((!((ceff & 28n) === 0n)) ? true : xaAirVHasAttrP(xaAirInstAttrs(inst), "safepoint"))
          : null
      );
    }
  } else if ((al_equal(opstr, "call.clo") || al_equal(opstr, "h.mv.call"))) {
    return true;
  } else if (al_equal(opstr, "call.ext")) {
    return true;
  } else if (al_equal(opstr, "call.ext.raw")) {
    return null;
  } else if (al_equal(opstr, "call.rt")) {
    if ((privP === null)) {
      return true;
    } else {
      const attrs = xaAirInstAttrs(inst);
      const ng = xaAirVGetAttr(attrs, "nogc");
      return al_bool((!((!(ng === null)) &&
        (!(tail(ng) === null)) &&
        ((tail(xaAirVAttrEffMask(attrs, 0n, null)) & 28n) === 0n) &&
        (xaAirVHasAttrP(attrs, "safepoint") === null))));
    }
  } else if ((al_equal(opstr, "l.alloc") || al_equal(opstr, "l.alloc.fill"))) {
    return true;
  } else {
    return (al_bool((!((flags & 65n) === 0n))) || al_equal(opstr, "h.arena.exit"));
  }
}

/** Determines whether an instruction can trigger GC, honoring callee effects and privileged nogc attrs. */
function xaAirVIsSafepointP(inst, fnMap, privP) {
  const op = xaAirInstOp(inst);
  return xaAirVSafepointOpP(inst, al_str(op), xaAirVOpFlags(xaAirOpInfo(op)), fnMap, privP);
}

/** Determines whether the opcode or its attributes consume a unique operand in place. */
function xaAirVConsumingOpP(opstr, flags, attrs) {
  return (
    (!((flags & 2n) === 0n))
      ? true
      : (
        al_equal(opstr, "h.vec.set.reuse")
          ? true
          : (
            al_equal(opstr, "h.map.put.reuse")
              ? true
              : (
                al_equal(opstr, "h.rev.reuse")
                  ? true
                  : (
                    (!(attrs === null))
                      ? (() => {
                        const rattr = xaAirVGetAttr(attrs, "reuse");
                        return (
                          ((!(rattr === null)) && (!(tail(rattr) === null)))
                            ? true
                            : al_or(xaAirVInListP("reuse", attrs), () => xaAirVInListP(sym("reuse"), attrs))
                        );
                      })()
                      : null
                  )
              )
          )
      )
  );
}

/** Determines whether an instruction consumes a unique operand in place (reuse flag, op, or attr). */
function xaAirVIsConsumingP(inst) {
  const op = xaAirInstOp(inst);
  return xaAirVConsumingOpP(al_str(op), xaAirVOpFlags(xaAirOpInfo(op)), xaAirInstAttrs(inst));
}

/** For an SSA value defined by h.refine, returns (parent-var . refined-fact) for refinement-chain walks. */
function xaAirVRefineInfo(vname, valtbl, blocks) {
  const ve = xaAirVValEntry(vname, valtbl);
  if ((ve === null)) {
    return null;
  } else {
    const defOp = al_str(nth(5n, ve));
    const defBlk = nth(3n, ve);
    const defIdx = nth(4n, ve);
    if ((al_equal(defOp, "h.refine") && (defBlk >= 0n) && (defIdx >= 0n))) {
      const blk = xaAirVBlkAt(blocks, defBlk);
      const inst = xaAirVInstAt(xaAirBlkInsts(blk), defIdx);
      const args = xaAirInstArgs(inst);
      const pOp = (pairp(args) ? head(args) : null);
      const fOp = ((pairp(args) && pairp(tail(args))) ? nth(1n, args) : null);
      const pname = (al_eq(xaAirVOpTag(pOp), sym("var")) ? xaAirVOpArg1(pOp) : null);
      const rfact = (al_eq(xaAirVOpTag(fOp), sym("imm-fact")) ? xaAirVOpArg1(fOp) : null);
      return cons(pname, rfact);
    } else {
      return null;
    }
  }
}

/** Walks an SSA value's h.refine chain (up to 64 steps, cycle-guarded) to fetch a structured fact by key. */
function xaAirVChainGetFactLoop(vname, key, valtbl, blocks, visited, steps) {
  if (((vname === null) || (steps >= 64n) || al_truthy(xaSbHasP(vname, visited)))) {
    return null;
  } else {
    const vf = xaAirVValFacts(vname, valtbl);
    const h0 = xaAirVGetFact(vf, key);
    if ((!(h0 === null))) {
      return h0;
    } else {
      const ri = xaAirVRefineInfo(vname, valtbl, blocks);
      if ((ri === null)) {
        return null;
      } else {
        const rf = tail(ri);
        const h1 = ((rf === null) ? null : xaAirVGetFact([rf], key));
        if ((!(h1 === null))) {
          return h1;
        } else {
          return xaAirVChainGetFactLoop(head(ri), key, valtbl, blocks, xaSbPut(vname, true, visited), al_wrap((steps + 1n)));
        }
      }
    }
  }
}

/** Walks an SSA value's h.refine chain to test whether a named refinement fact holds on it or an ancestor. */
function xaAirVChainHasFactLoop(vname, key, valtbl, blocks, visited, steps) {
  if (((vname === null) || (steps >= 64n) || al_truthy(xaSbHasP(vname, visited)))) {
    return null;
  } else {
    const vf = xaAirVValFacts(vname, valtbl);
    if (al_truthy(xaAirVHasFactP(vf, key))) {
      return true;
    } else {
      const ri = xaAirVRefineInfo(vname, valtbl, blocks);
      if ((ri === null)) {
        return null;
      } else {
        const rf = tail(ri);
        if (((!(rf === null)) && al_truthy(xaAirVHasFactP([rf], key)))) {
          return true;
        } else {
          return xaAirVChainHasFactLoop(head(ri), key, valtbl, blocks, xaSbPut(vname, true, visited), al_wrap((steps + 1n)));
        }
      }
    }
  }
}

/** Follows h.refine parents to test whether an SSA value originates from h.const or static imm-data. */
function xaAirVValConstOriginLoop(vname, valtbl, blocks, visited, steps) {
  if (((vname === null) || (steps >= 64n) || al_truthy(xaSbHasP(vname, visited)))) {
    return null;
  } else {
    const ve = xaAirVValEntry(vname, valtbl);
    if ((ve === null)) {
      return null;
    } else {
      const defOp = al_str(nth(5n, ve));
      if ((al_equal(defOp, "h.const") || al_equal(defOp, "imm-data"))) {
        return true;
      } else if (al_equal(defOp, "h.refine")) {
        const ri = xaAirVRefineInfo(vname, valtbl, blocks);
        if ((ri === null)) {
          return null;
        } else {
          return xaAirVValConstOriginLoop(head(ri), valtbl, blocks, xaSbPut(vname, true, visited), al_wrap((steps + 1n)));
        }
      } else {
        return null;
      }
    }
  }
}

/** Checks whether an SSA value is guaranteed immutable via an immutable fact or constant/static-data origin. */
function xaAirVValImmutableP(vname, valtbl, blocks) {
  return al_or(
    xaAirVChainHasFactLoop(vname, "immutable", valtbl, blocks, new Map(), 0n),
    () => xaAirVValConstOriginLoop(vname, valtbl, blocks, new Map(), 0n)
  );
}

/** Walks h.refine links back to the underlying root SSA value for aliasing and ownership tracking. */
function xaAirVRefineRoot(vname, valtbl, blocks, visited, steps) {
  if (((vname === null) || (steps >= 64n) || al_truthy(xaSbHasP(vname, visited)))) {
    return vname;
  } else {
    const ri = xaAirVRefineInfo(vname, valtbl, blocks);
    if (((ri === null) || (head(ri) === null))) {
      return vname;
    } else {
      return xaAirVRefineRoot(head(ri), valtbl, blocks, xaSbPut(vname, true, visited), al_wrap((steps + 1n)));
    }
  }
}

/** Tests whether an instruction's operand list contains any static imm-data reference. */
function xaAirVHasImmDataArgP(args) {
  if ((args === null)) {
    return null;
  } else if (al_eq(xaAirVOpTag(head(args)), sym("imm-data"))) {
    return true;
  } else {
    return xaAirVHasImmDataArgP(tail(args));
  }
}

/**
 * `(kind x k dst)` for `dst = l.shl|l.shr x k` with an i64 var x and dst and a constant count 1..63 (kind 'shl or
 * 'shr), else nil: one half of the 64-bit rotate idiom `xa-air-rotl-match` recognizes. The count is compared with
 * generic `>=`/`<=` because an `imm-i` past the fixnum range (a BigInt such as 2^62) is a valid i64 immediate.
 */
function xaAirRotHalf(ins, valtbl) {
  const op = al_str(xaAirInstOp(ins));
  const args = xaAirInstArgs(ins);
  const ds = xaAirInstDsts(ins);
  if (((al_equal(op, "l.shl") || al_equal(op, "l.shr")) &&
    pairp(ds) &&
    (tail(ds) === null) &&
    al_truthy(xaAirTypeEqP(xaAirVParamType(head(ds)), "i64")) &&
    pairp(args) &&
    pairp(tail(args)) &&
    (tail(tail(args)) === null) &&
    al_eq(xaAirVOpTag(head(args)), sym("var")) &&
    al_truthy(xaAirTypeEqP(xaAirVOpType(head(args), valtbl), "i64")) &&
    al_eq(xaAirVOpTag(nth(1n, args)), sym("imm-i")) &&
    numberp(xaAirVOpArg1(nth(1n, args))) &&
    (xaAirVOpArg1(nth(1n, args)) >= 1n) &&
    (xaAirVOpArg1(nth(1n, args)) <= 63n))) {
    return [
      (al_equal(op, "l.shl") ? sym("shl") : sym("shr")),
      xaAirVOpArg1(head(args)),
      xaAirVOpArg1(nth(1n, args)),
      xaAirVDstName(head(ds))
    ];
  } else {
    return null;
  }
}

/**
 * Destination of `d = l.or|l.xor|l.add a b` (either operand order, i64 d), else nil. The two rotate halves have
 * disjoint bits, so all three combine ops give the same word.
 */
function xaAirRotComb(ins, a, b) {
  const op = al_str(xaAirInstOp(ins));
  const args = xaAirInstArgs(ins);
  const ds = xaAirInstDsts(ins);
  if (((al_equal(op, "l.or") || al_equal(op, "l.xor") || al_equal(op, "l.add")) &&
    pairp(ds) &&
    (tail(ds) === null) &&
    al_truthy(xaAirTypeEqP(xaAirVParamType(head(ds)), "i64")) &&
    pairp(args) &&
    pairp(tail(args)) &&
    (tail(tail(args)) === null) &&
    al_eq(xaAirVOpTag(head(args)), sym("var")) &&
    al_eq(xaAirVOpTag(nth(1n, args)), sym("var")) &&
    ((al_equal(xaAirVOpArg1(head(args)), a) && al_equal(xaAirVOpArg1(nth(1n, args)), b)) ||
      (al_equal(xaAirVOpArg1(head(args)), b) && al_equal(xaAirVOpArg1(nth(1n, args)), a))))) {
    return xaAirVDstName(head(ds));
  } else {
    return null;
  }
}

/**
 * The 64-bit rotate idiom in the three adjacent instructions at index i: `a = l.shl x k` and `b = l.shr x (64 - k)`
 * in either order, then `d = l.or|l.xor|l.add a b`. Returns `(x k d a b)` (d = rotl(x, k) = rotr(x, 64 - k)) or
 * nil; a backend may emit one rotate for the three only after proving a and b have no other use.
 */
function xaAirRotlMatch(insts, i, n, valtbl) {
  if ((al_wrap((i + 3n)) > n)) {
    return null;
  } else {
    const h0 = xaAirRotHalf(xaAirVInstAt(insts, i), valtbl);
    const h1 = ((h0 === null) ? null : xaAirRotHalf(xaAirVInstAt(insts, al_wrap((i + 1n))), valtbl));
    if (((h1 === null) ||
      al_eq(head(h0), head(h1)) ||
      (!(al_equal(nth(1n, h0), nth(1n, h1)))) ||
      (!(al_wrap((nth(2n, h0) + nth(2n, h1))) === 64n)))) {
      return null;
    } else {
      const d = xaAirRotComb(xaAirVInstAt(insts, al_wrap((i + 2n))), nth(3n, h0), nth(3n, h1));
      if ((d === null)) {
        return null;
      } else {
        return [nth(1n, h0), nth(2n, (al_eq(head(h0), sym("shl")) ? h0 : h1)), d, nth(3n, h0), nth(3n, h1)];
      }
    }
  }
}

/** Extracts outgoing CFG edges (target-bid arg-ops nil) from a terminator's blk-ref and sw-arm arguments. */
function xaAirVTermEdgesLoop(args, blkidx, acc) {
  if ((args === null)) {
    return reverse(acc);
  } else {
    const a = head(args);
    const tag = xaAirVOpTag(a);
    if (al_eq(tag, sym("blk-ref"))) {
      const bid = xaSbGetVal(xaAirVOpArg1(a), blkidx);
      if ((bid === null)) {
        return xaAirVTermEdgesLoop(tail(args), blkidx, acc);
      } else {
        return xaAirVTermEdgesLoop(tail(args), blkidx, cons([bid, xaAirVOpArg2(a), null], acc));
      }
    } else if (al_eq(tag, sym("sw-arm"))) {
      const bref = xaAirVOpArg2(a);
      if (al_eq(xaAirVOpTag(bref), sym("blk-ref"))) {
        const bid = xaSbGetVal(xaAirVOpArg1(bref), blkidx);
        if ((bid === null)) {
          return xaAirVTermEdgesLoop(tail(args), blkidx, acc);
        } else {
          return xaAirVTermEdgesLoop(tail(args), blkidx, cons([bid, xaAirVOpArg2(bref), null], acc));
        }
      } else {
        return xaAirVTermEdgesLoop(tail(args), blkidx, acc);
      }
    } else {
      return xaAirVTermEdgesLoop(tail(args), blkidx, acc);
    }
  }
}

/** Extracts exception handler CFG edges (target-bid arg-ops t) from h.catch.enter arguments. */
function xaAirVInstHandlerEdgesArgs(args, blkidx, acc) {
  if ((args === null)) {
    return acc;
  } else {
    const a = head(args);
    if (al_eq(xaAirVOpTag(a), sym("blk-ref"))) {
      const bid = xaSbGetVal(xaAirVOpArg1(a), blkidx);
      if ((bid === null)) {
        return xaAirVInstHandlerEdgesArgs(tail(args), blkidx, acc);
      } else {
        return xaAirVInstHandlerEdgesArgs(tail(args), blkidx, cons([bid, xaAirVOpArg2(a), true], acc));
      }
    } else {
      return xaAirVInstHandlerEdgesArgs(tail(args), blkidx, acc);
    }
  }
}

/** Scans for the sole catch-enter opcode, collecting handler CFG edges and target IDs. */
function xaAirVCatchEdgesInsts(insts, i, n, blkidx, acc, targetsM) {
  if ((i >= n)) {
    return cons(reverse(acc), targetsM);
  } else {
    const inst = xaAirVInstAt(insts, i);
    const op = xaAirInstOp(inst);
    if (al_equal((stringp(op) ? op : al_str(op)), "h.catch.enter")) {
      const hes = xaAirVInstHandlerEdgesArgs(xaAirInstArgs(inst), blkidx, null);
      const ntm = (pairp(hes) ? xaSbPut(head(head(hes)), true, targetsM) : targetsM);
      return xaAirVCatchEdgesInsts(insts, al_wrap((i + 1n)), n, blkidx, xaRevPrepend(hes, acc), ntm);
    } else {
      return xaAirVCatchEdgesInsts(insts, al_wrap((i + 1n)), n, blkidx, acc, targetsM);
    }
  }
}

/** Projects an edge list to unique successors in first-seen order, without a map for ordinary branches. */
function xaAirVEdgesToSuccs(edges, acc) {
  if ((edges === null)) {
    return xaAirVDedupInts(reverse(acc));
  } else if (((acc === null) && (tail(edges) === null))) {
    return [head(head(edges))];
  } else if (((acc === null) && (tail(tail(edges)) === null))) {
    const first = head(head(edges));
    const second = head(head(tail(edges)));
    if ((first === second)) {
      return [first];
    } else {
      return [first, second];
    }
  } else {
    return xaAirVEdgesToSuccs(tail(edges), cons(head(head(edges)), acc));
  }
}

/** Records a source block as a predecessor of each target block in the CFG predecessor map. */
function xaAirVAddPreds(fromB, tos, predsMap) {
  if ((tos === null)) {
    return predsMap;
  } else {
    const toB = head(tos);
    const cur = xaSbGetVal(toB, predsMap);
    return xaAirVAddPreds(fromB, tail(tos), xaSbPut(toB, cons(fromB, cur), predsMap));
  }
}

/** Records outgoing edges (from-b arg-ops handler-p) into each target block's incoming-edge list. */
function xaAirVAddInEdges(fromB, edges, inEdgesMap) {
  if ((edges === null)) {
    return inEdgesMap;
  } else {
    const ed = head(edges);
    const toB = head(ed);
    const argOps = nth(1n, ed);
    const handlerP = nth(2n, ed);
    const cur = xaSbGetVal(toB, inEdgesMap);
    return xaAirVAddInEdges(fromB, tail(edges), xaSbPut(toB, cons([fromB, argOps, handlerP], cur), inEdgesMap));
  }
}

/** Reverses accumulated predecessor or incoming-edge lists across all blocks to restore block order. */
function xaAirVRevMapLists(b, nb, m) {
  if ((b >= nb)) {
    return m;
  } else {
    const xs = xaSbGetVal(b, m);
    if (((xs === null) || (tail(xs) === null))) {
      return xaAirVRevMapLists(al_wrap((b + 1n)), nb, m);
    } else {
      return xaAirVRevMapLists(al_wrap((b + 1n)), nb, xaSbPut(b, reverse(xs), m));
    }
  }
}

/**
 * Builds the full CFG representation (edges, succs, preds, in-edges, handler-targets) across all blocks.
 * A fresh build can prepend from the last block down; incremental callers retain the original accumulation order.
 */
function xaAirVBuildCfgLoop(blocks, b, nb, blkidx, edgesM, succsM, predsM, inEdgesM, htargetsM) {
  if (((b === 0n) &&
    mapp(edgesM) &&
    mapp(succsM) &&
    mapp(predsM) &&
    mapp(inEdgesM) &&
    mapp(htargetsM) &&
    (al_len(edgesM) === 0n) &&
    (al_len(succsM) === 0n) &&
    (al_len(predsM) === 0n) &&
    (al_len(inEdgesM) === 0n) &&
    (al_len(htargetsM) === 0n))) {
    return xaAirVBuildCfgDesc(blocks, al_wrap((nb - 1n)), blkidx, edgesM, succsM, predsM, inEdgesM, htargetsM, true);
  } else {
    return xaAirVBuildCfgOpts(blocks, b, nb, blkidx, edgesM, succsM, predsM, inEdgesM, htargetsM, true);
  }
}

/**
 * Build fresh predecessor and incoming-edge tables directly in canonical order. Reverse just a source's
 * edges when it has more than one: duplicate-target switch arms and handler edges must keep their order.
 */
// local
function xaAirVBuildCfgDesc(blocks, b, blkidx, edgesM, succsM, predsM, inEdgesM, htargetsM, catchP) {
  if ((b < 0n)) {
    return [edgesM, succsM, predsM, inEdgesM, htargetsM];
  } else {
    const blk = xaAirVBlkAt(blocks, b);
    const term = xaAirBlkTerm(blk);
    const tedges = ((term === null) ? null : xaAirVTermEdgesLoop(xaAirTermArgs(term), blkidx, null));
    const cres = (
      al_truthy(catchP)
        ? (() => {
          const insts = xaAirBlkInsts(blk);
          return xaAirVCatchEdgesInsts(insts, 0n, xaAirVNinsts(insts), blkidx, null, htargetsM);
        })()
        : null
    );
    const alledges = ((cres === null) ? tedges : xaAppendFast(tedges, head(cres)));
    const succs = xaAirVEdgesToSuccs(alledges, null);
    const incoming = ((pairp(alledges) && pairp(tail(alledges))) ? reverse(alledges) : alledges);
    return xaAirVBuildCfgDesc(blocks, al_wrap((b - 1n)), blkidx, xaSbPut(b, alledges, edgesM), xaSbPut(b, succs, succsM), xaAirVAddPreds(b, succs, predsM), xaAirVAddInEdges(b, incoming, inEdgesM), ((cres === null) ? htargetsM : tail(cres)), catchP);
  }
}

/** Shares the CFG construction path while eliding the catch-edge rescan for a known catch-free function. */
function xaAirVBuildCfgOpts(blocks, b, nb, blkidx, edgesM, succsM, predsM, inEdgesM, htargetsM, catchP) {
  if ((b >= nb)) {
    return [edgesM, succsM, xaAirVRevMapLists(0n, nb, predsM), xaAirVRevMapLists(0n, nb, inEdgesM), htargetsM];
  } else {
    const blk = xaAirVBlkAt(blocks, b);
    const term = xaAirBlkTerm(blk);
    const tedges = ((term === null) ? null : xaAirVTermEdgesLoop(xaAirTermArgs(term), blkidx, null));
    const cres = (
      al_truthy(catchP)
        ? (() => {
          const insts = xaAirBlkInsts(blk);
          return xaAirVCatchEdgesInsts(insts, 0n, xaAirVNinsts(insts), blkidx, null, htargetsM);
        })()
        : null
    );
    const alledges = ((cres === null) ? tedges : xaAppendFast(tedges, head(cres)));
    const succs = xaAirVEdgesToSuccs(alledges, null);
    return xaAirVBuildCfgOpts(blocks, al_wrap((b + 1n)), nb, blkidx, xaSbPut(b, alledges, edgesM), xaSbPut(b, succs, succsM), xaAirVAddPreds(b, succs, predsM), xaAirVAddInEdges(b, alledges, inEdgesM), ((cres === null) ? htargetsM : tail(cres)), catchP);
  }
}

/** Iterative DFS computing reverse postorder (RPO) over reachable CFG blocks from the entry block. */
function xaAirVDfsRpoLoop(stk, visited, post, succsM) {
  if ((stk === null)) {
    return post;
  } else {
    const top = head(stk);
    return xaAirVDfsRpoCursor(head(top), tail(top), tail(stk), visited, post, succsM);
  }
}

/**
 * Keep the current DFS frame in arguments. Only descent saves a frame; already-visited edges
 * advance their cursor without allocating, preserving the original successor and RPO order.
 */
// local
function xaAirVDfsRpoCursor(b, remS, parents, visited, post, succsM) {
  if ((remS === null)) {
    const next = cons(b, post);
    if ((parents === null)) {
      return next;
    } else {
      const top = head(parents);
      return xaAirVDfsRpoCursor(head(top), tail(top), tail(parents), visited, next, succsM);
    }
  } else {
    const s = head(remS);
    const rest = tail(remS);
    if (al_truthy(xaSbHasP(s, visited))) {
      return xaAirVDfsRpoCursor(b, rest, parents, visited, post, succsM);
    } else {
      return xaAirVDfsRpoCursor(s, xaSbGetVal(s, succsM), cons(cons(b, rest), parents), xaSbPut(s, true, visited), post, succsM);
    }
  }
}

/** Maps each reachable block ID to its 0-based RPO index for Cooper-Harvey-Kennedy dominator computation. */
function xaAirVBuildRpoNum(rpo, idx, m) {
  if ((rpo === null)) {
    return m;
  } else {
    return xaAirVBuildRpoNum(tail(rpo), al_wrap((idx + 1n)), xaSbPut(head(rpo), idx, m));
  }
}

/** Walks a dominator-tree finger upward along idom links until its RPO index is at or before the target. */
function xaAirVChkUp(f, target, idom, rpoNum) {
  const rf = xaSbGetVal(f, rpoNum);
  const rt = xaSbGetVal(target, rpoNum);
  if ((rf > rt)) {
    return xaAirVChkUp(xaSbGetVal(f, idom), target, idom, rpoNum);
  } else {
    return f;
  }
}

/** Computes the nearest common dominator of two blocks using the Cooper-Harvey-Kennedy two-finger algorithm. */
function xaAirVChkIntersect(b1, b2, idom, rpoNum) {
  if ((b1 === b2)) {
    return b1;
  } else {
    const f1 = xaAirVChkUp(b1, b2, idom, rpoNum);
    const f2 = xaAirVChkUp(b2, f1, idom, rpoNum);
    return xaAirVChkIntersect(f1, f2, idom, rpoNum);
  }
}

/** Finds the first predecessor of a block that already has a computed idom entry. */
function xaAirVChkFirstPred(preds, idom) {
  if ((preds === null)) {
    return null;
  } else if ((!(al_truthy(xaSbHasP(head(preds), idom))))) {
    return xaAirVChkFirstPred(tail(preds), idom);
  } else {
    return cons(head(preds), tail(preds));
  }
}

/** Intersects all processed predecessors' dominator chains to compute a block's new immediate dominator. */
function xaAirVChkMergePreds(preds, curIdom, idom, rpoNum) {
  if ((preds === null)) {
    return curIdom;
  } else {
    const p = head(preds);
    if ((!(al_truthy(xaSbHasP(p, idom))))) {
      return xaAirVChkMergePreds(tail(preds), curIdom, idom, rpoNum);
    } else {
      return xaAirVChkMergePreds(tail(preds), xaAirVChkIntersect(p, curIdom, idom, rpoNum), idom, rpoNum);
    }
  }
}

/** Runs one iterative Cooper-Harvey-Kennedy pass over RPO blocks, returning updated idom map and changed flag. */
function xaAirVChkPass(rpo, predsM, idom, rpoNum, changed) {
  if ((rpo === null)) {
    return cons(idom, changed);
  } else {
    const b = head(rpo);
    if ((b === 0n)) {
      return xaAirVChkPass(tail(rpo), predsM, idom, rpoNum, changed);
    } else {
      const ps = xaSbGetVal(b, predsM);
      const fp = xaAirVChkFirstPred(ps, idom);
      if ((fp === null)) {
        return xaAirVChkPass(tail(rpo), predsM, idom, rpoNum, changed);
      } else {
        const newId = xaAirVChkMergePreds(tail(fp), head(fp), idom, rpoNum);
        const oldId = xaSbGetVal(b, idom);
        if (((oldId === null) || (!(oldId === newId)))) {
          return xaAirVChkPass(tail(rpo), predsM, xaSbPut(b, newId, idom), rpoNum, true);
        } else {
          return xaAirVChkPass(tail(rpo), predsM, idom, rpoNum, changed);
        }
      }
    }
  }
}

/** Iterates CHK dominator passes until convergence to produce the exact immediate-dominator tree. */
function xaAirVComputeIdomLoop(rpo, predsM, idom, rpoNum) {
  const res = xaAirVChkPass(rpo, predsM, idom, rpoNum, null);
  if ((tail(res) === null)) {
    return head(res);
  } else {
    return xaAirVComputeIdomLoop(rpo, predsM, head(res), rpoNum);
  }
}

/** Tests whether block a dominates block b by walking idom links toward the entry block. */
function xaAirVDomP(a, b, idom) {
  if ((a === b)) {
    return true;
  } else if ((b === 0n)) {
    return null;
  } else {
    const p = xaSbGetVal(b, idom);
    if ((p === null)) {
      return null;
    } else if ((p === b)) {
      return null;
    } else {
      return xaAirVDomP(a, p, idom);
    }
  }
}

/** Verifies that every SSA variable used at (b, idx) is strictly dominated by its defining site. */
function xaAirVCheckVarDom(vars, b, idx, reachableP, valtbl, idom, fnName, blkName, src, errs) {
  if ((vars === null)) {
    return errs;
  } else {
    const vn = head(vars);
    const ve = xaAirVValEntry(vn, valtbl);
    if ((ve === null)) {
      return xaAirVCheckVarDom(tail(vars), b, idx, reachableP, valtbl, idom, fnName, blkName, src, errs);
    } else {
      const defBlk = nth(3n, ve);
      const defIdx = nth(4n, ve);
      const defOp = al_str(nth(5n, ve));
      const ok = ((defBlk === b) ? (al_bool((defIdx < 0n)) || (al_bool((defIdx < idx)) || al_equal(defOp, "param"))) : ((reachableP === null) ? true : xaAirVDomP(defBlk, b, idom)));
      if (al_truthy(ok)) {
        return xaAirVCheckVarDom(tail(vars), b, idx, reachableP, valtbl, idom, fnName, blkName, src, errs);
      } else {
        return xaAirVCheckVarDom(tail(vars), b, idx, reachableP, valtbl, idom, fnName, blkName, src, xaAirVPushErr(errs, fnName, blkName, src, xaCat5(
          "SSA dominance violation: use of ",
          al_str(vn),
          " (defined in blk ",
          al_str(defBlk),
          xaCat3(" idx ", al_str(defIdx), ") not dominated")
        )));
      }
    }
  }
}

/** Checks SSA dominance for all operand uses across a block's instruction sequence. */
function xaAirVCheckDomInsts(insts, i, n, b, reachableP, valtbl, idom, fnName, blkName, errs) {
  if ((i >= n)) {
    return errs;
  } else {
    const inst = xaAirVInstAt(insts, i);
    const vars = xaAirVInstVars(inst);
    const e1 = xaAirVCheckVarDom(vars, b, i, reachableP, valtbl, idom, fnName, blkName, xaAirInstSrc(inst), errs);
    return xaAirVCheckDomInsts(insts, al_wrap((i + 1n)), n, b, reachableP, valtbl, idom, fnName, blkName, e1);
  }
}

/** Checks SSA dominance across all blocks and rejects orphan handler blocks untargeted by reachable h.catch.enter. */
function xaAirVCheckDomBlks(blocks, b, nb, rpoNum, valtbl, idom, htargetsM, fnName, errs) {
  if ((b >= nb)) {
    return errs;
  } else {
    const blk = xaAirVBlkAt(blocks, b);
    const bname = xaAirBlkName(blk);
    const insts = xaAirBlkInsts(blk);
    const n = xaAirVNinsts(insts);
    const reachableP = xaSbHasP(b, rpoNum);
    const isH = xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler");
    const e0 = (
      (al_truthy(isH) && ((reachableP === null) || (!(al_truthy(xaSbHasP(b, htargetsM))))))
        ? xaAirVPushErr(errs, fnName, bname, null, "Orphan handler block not targeted by any reachable h.catch.enter")
        : errs
    );
    const e1 = xaAirVCheckDomInsts(insts, 0n, n, b, reachableP, valtbl, idom, fnName, bname, e0);
    const term = xaAirBlkTerm(blk);
    const e2 = (
      (term === null)
        ? e1
        : xaAirVCheckVarDom(xaAirVTermVars(term), b, n, reachableP, valtbl, idom, fnName, bname, xaAirTermSrc(term), e1)
    );
    return xaAirVCheckDomBlks(blocks, al_wrap((b + 1n)), nb, rpoNum, valtbl, idom, htargetsM, fnName, e2);
  }
}

/** Enforces that edges into a unique block param pass a single-use, non-constant unique variable. */
function xaAirVCheckUniqueEdgeParams(argOps, bparams, idx, valtbl, blocks, usesM, fnName, blkName, errs) {
  if (((argOps === null) || (bparams === null))) {
    return errs;
  } else {
    const bp = head(bparams);
    const aop = head(argOps);
    const bfacts = xaAirVParamFacts(bp);
    const bname = xaAirVParamName(bp);
    const isU = al_or(
      xaAirVHasFactP(bfacts, "unique"),
      () => xaAirVHasFactP(xaAirVValFacts(bname, valtbl), "unique")
    );
    if ((isU === null)) {
      return xaAirVCheckUniqueEdgeParams(tail(argOps), tail(bparams), al_wrap((idx + 1n)), valtbl, blocks, usesM, fnName, blkName, errs);
    } else if ((al_eq(xaAirVOpTag(aop), sym("var")) &&
      al_truthy((() => {
        const anm = xaAirVOpArg1(aop);
        return (
          al_truthy(xaAirVHasFactP(xaAirVValFacts(anm, valtbl), "unique"))
            ? al_bool((xaAirVValConstOriginLoop(anm, valtbl, blocks, new Map(), 0n) === null))
            : null
        );
      })()))) {
      const anm = xaAirVOpArg1(aop);
      const aroot = xaAirVRefineRoot(anm, valtbl, blocks, new Map(), 0n);
      const uc = (() => {
        const u = xaSbGetVal(aroot, usesM);
        if ((u === null)) {
          return 0n;
        } else {
          return u;
        }
      })();
      const e1 = (
        (uc > 1n)
          ? xaAirVPushErr(errs, fnName, blkName, null, ("Block param " + (al_str(bname) + (" carries unique fact but edge arg " + (al_str(anm) + " has multiple uses")))))
          : errs
      );
      return xaAirVCheckUniqueEdgeParams(tail(argOps), tail(bparams), al_wrap((idx + 1n)), valtbl, blocks, usesM, fnName, blkName, e1);
    } else {
      return xaAirVCheckUniqueEdgeParams(tail(argOps), tail(bparams), al_wrap((idx + 1n)), valtbl, blocks, usesM, fnName, blkName, xaAirVPushErr(errs, fnName, blkName, null, ("Block param " + (al_str(bname) + " carries unique fact but edge passes non-unique or constant arg"))));
    }
  }
}

/** Checks all incoming CFG edges to a block against its unique block parameters. */
function xaAirVCheckUniqueEdgesLoop(inEdges, bparams, valtbl, blocks, usesM, fnName, blkName, errs) {
  if ((inEdges === null)) {
    return errs;
  } else {
    const ed = head(inEdges);
    return xaAirVCheckUniqueEdgesLoop(tail(inEdges), bparams, valtbl, blocks, usesM, fnName, blkName, xaAirVCheckUniqueEdgeParams(nth(1n, ed), bparams, 0n, valtbl, blocks, usesM, fnName, blkName, errs));
  }
}

/** Audits unique block-parameter ownership transfer across all non-entry blocks using root use counts. */
function xaAirVCheckUniqueBlksUses(blocks, b, nb, inEdgesM, valtbl, usesM, fnName, errs) {
  if ((b >= nb)) {
    return errs;
  } else {
    const blk = xaAirVBlkAt(blocks, b);
    const bname = xaAirBlkName(blk);
    const bparams = xaAirBlkParams(blk);
    const ies = xaSbGetVal(b, inEdgesM);
    const e1 = (
      ((b === 0n) || (ies === null))
        ? errs
        : xaAirVCheckUniqueEdgesLoop(ies, bparams, valtbl, blocks, usesM, fnName, bname, errs)
    );
    return xaAirVCheckUniqueBlksUses(blocks, al_wrap((b + 1n)), nb, inEdgesM, valtbl, usesM, fnName, e1);
  }
}

/**
 * Find the data label recorded for the identical source datum object `src` in bucket `ents`, scanning at most `lim`
 * recent entries to stay linear on pathological identical-content tables, or nil.
 */
function xaAirLIdentFind(ents, src, lim) {
  if (((ents === null) || (lim <= 0n))) {
    return null;
  } else if (al_eq(head(head(ents)), src)) {
    return tail(head(ents));
  } else {
    return xaAirLIdentFind(tail(ents), src, al_wrap((lim - 1n)));
  }
}

/**
 * Compute a cheap deterministic `datatbl` bucket key for source-identity lookup so distinct literals do not trigger
 * O(n^2) linear scans and large (>128-node) literals avoid megabyte formatting.
 */
function xaAirLIdentBkey(kind, payload) {
  if (al_equal(kind, "vec")) {
    if (al_truthy(xaAirLSmallSexpP(payload, null, 128n))) {
      return ("QV:" + xaStdFormatSexp(payload));
    } else {
      return ("QVL:" + numberToString(al_len(payload)));
    }
  } else if (al_truthy(xaAirLSmallSexpP(payload, null, 128n))) {
    return ("QP:" + xaStdFormatSexp(payload));
  } else if (symbolp(head(payload))) {
    return ("QPL:S:" + symbolToString(head(payload)));
  } else {
    return "QPL:";
  }
}

/**
 * Reuse the module data label recorded for the identical source datum object `src` (bucketed by `kind` and compact
 * content or coarse shape, checking the newest 256 entries), or allocate a fresh label preserving per-occurrence identity.
 */
function xaAirLIdentData(pfx, kind, src, payload, st) {
  const tbl = xaAirLStDatatbl(st);
  const bkey = xaAirLIdentBkey(kind, payload);
  const ents = (tbl.get(bkey) ?? null);
  const hit = xaAirLIdentFind(ents, src, 256n);
  if ((!(hit === null))) {
    return cons(hit, st);
  } else {
    const did = xaAirLStDataid(st);
    const lbl = (pfx + numberToString(did));
    const ntbl = mapPut(tbl, bkey, cons(cons(src, lbl), ents));
    const ndata = cons([lbl, kind, payload], xaAirLStDatarev(st));
    const st1 = xaAirLStSetData(st, ntbl, ndata, al_wrap((did + 1n)));
    return cons(lbl, st1);
  }
}

/**
 * Classify portable non-allocating FFI runtime helpers shared by x86-64, AArch64, and wasm32 call.rt sites so they
 * omit safepoint flags and avoid forcing counted GC frames.
 */
function xaAirFfiNogcP(nm) {
  return (
    al_equal(nm, "rt_ffi_find_json_special")
      ? true
      : (
        al_equal(nm, "rt_ffi_skip_json_ws")
          ? true
          : (
            al_equal(nm, "rt_ffi_span_eq")
              ? true
              : (
                al_equal(nm, "rt_ffi_memeq")
                  ? true
                  : (
                    al_equal(nm, "rt_ffi_copy_at")
                      ? true
                      : (
                        al_equal(nm, "rt_ffi_memcpy")
                          ? true
                          : (
                            al_equal(nm, "rt_ffi_memset")
                              ? true
                              : (
                                al_equal(nm, "rt_ffi_read_u8")
                                  ? true
                                  : (
                                    al_equal(nm, "rt_ffi_write_u8")
                                      ? true
                                      : (
                                        al_equal(nm, "rt_ffi_read_i64_fx")
                                          ? true
                                          : (
                                            al_equal(nm, "rt_ffi_read_i32")
                                              ? true
                                              : (
                                                al_equal(nm, "rt_ffi_read_u32")
                                                  ? true
                                                  : (
                                                    al_equal(nm, "rt_ffi_write_i32")
                                                      ? true
                                                      : (
                                                        al_equal(nm, "rt_ffi_write_i64")
                                                          ? true
                                                          : (
                                                            al_equal(nm, "rt_ffi_write_f64")
                                                              ? true
                                                              : (
                                                                al_equal(nm, "rt_ffi_write_f32")
                                                                  ? true
                                                                  : (
                                                                    al_equal(nm, "rt_ffi_read_u32_be")
                                                                      ? true
                                                                      : (
                                                                        al_equal(nm, "rt_ffi_write_u32_be")
                                                                          ? true
                                                                          : (
                                                                            al_equal(nm, "rt_ffi_write_u64_be")
                                                                              ? true
                                                                              : (
                                                                                al_equal(nm, "rt_ffi_f64_dot_ptr_u")
                                                                                  ? true
                                                                                  : (
                                                                                    al_equal(nm, "rt_ffi_scan_copy_json_str")
                                                                                      ? true
                                                                                      : (
                                                                                        al_equal(nm, "rt_ffi_parse_i64_to")
                                                                                          ? true
                                                                                          : (
                                                                                            al_equal(nm, "rt_ffi_parse_f64_to")
                                                                                              ? true
                                                                                              : (
                                                                                                al_equal(nm, "rt_ffi_read_leb128_to")
                                                                                                  ? true
                                                                                                  : (
                                                                                                    al_equal(nm, "rt_ffi_read_zigzag_to")
                                                                                                      ? true
                                                                                                      : (
                                                                                                        al_equal(nm, "rt_ffi_read_zigzag_array")
                                                                                                          ? true
                                                                                                          : (
                                                                                                            al_equal(nm, "rt_ffi_write_leb128")
                                                                                                              ? true
                                                                                                              : (
                                                                                                                al_equal(nm, "rt_ffi_write_zigzag")
                                                                                                                  ? true
                                                                                                                  : (
                                                                                                                    al_equal(nm, "rt_ffi_write_zigzag_from")
                                                                                                                      ? true
                                                                                                                      : (
                                                                                                                        al_equal(nm, "rt_ffi_write_zigzag_array")
                                                                                                                          ? true
                                                                                                                          : (
                                                                                                                            al_equal(nm, "rt_ffi_write_bytes")
                                                                                                                              ? true
                                                                                                                              : (al_equal(nm, "rt_ffi_write_i64_dec") ? true : xaWordRtZcFfiP(nm))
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

/** Returns `(arch nargs ndsts sysreg-dir)` for a known privileged `l.isa` intrinsic kind, or nil when unknown. */
function xaAirIsaInfo(kind) {
  if ((al_equal(kind, "x64-in8") ||
    al_equal(kind, "x64-in16") ||
    al_equal(kind, "x64-in32") ||
    al_equal(kind, "x64-rdmsr"))) {
    return ["x64", 1n, 1n, null];
  } else if ((al_equal(kind, "x64-out8") ||
    al_equal(kind, "x64-out16") ||
    al_equal(kind, "x64-out32") ||
    al_equal(kind, "x64-wrmsr"))) {
    return ["x64", 2n, 0n, null];
  } else if (al_equal(kind, "x64-cpuid")) {
    return ["x64", 2n, 4n, null];
  } else if (al_equal(kind, "x64-rdtsc")) {
    return ["x64", 0n, 1n, null];
  } else if ((al_equal(kind, "x64-rdrand") || al_equal(kind, "x64-rdseed"))) {
    return ["x64", 0n, 2n, null];
  } else if (al_equal(kind, "x64-hlt")) {
    return ["x64", 0n, 0n, null];
  } else if (al_equal(kind, "a64-mrs")) {
    return ["a64", 0n, 1n, "r"];
  } else if (al_equal(kind, "a64-msr")) {
    return ["a64", 1n, 0n, "w"];
  } else if ((al_equal(kind, "a64-rndr") || al_equal(kind, "a64-rndrrs"))) {
    return ["a64", 0n, 2n, null];
  } else if ((al_equal(kind, "a64-hvc0") || al_equal(kind, "a64-smc0"))) {
    return ["a64", 4n, 4n, null];
  } else if ((al_equal(kind, "a64-wfi") ||
    al_equal(kind, "a64-dsb-sy") ||
    al_equal(kind, "a64-dsb-ish") ||
    al_equal(kind, "a64-dsb-ishst") ||
    al_equal(kind, "a64-isb"))) {
    return ["a64", 0n, 0n, null];
  } else if ((al_equal(kind, "a64-dc-cvac") ||
    al_equal(kind, "a64-dc-civac") ||
    al_equal(kind, "a64-dc-ivac") ||
    al_equal(kind, "a64-ic-ivau"))) {
    return ["a64", 1n, 0n, null];
  } else {
    return null;
  }
}

/** Tail-recursively compares two strings of equal length ASCII case-insensitively. */
// local
function xaAirAsciiEqCiLoop(a, b, i, n) {
  if ((i >= n)) {
    return true;
  } else {
    const ca = al_at(a, i);
    const cb = al_at(b, i);
    const ua = (((ca >= 97n) && (ca <= 122n)) ? al_wrap((ca - 32n)) : ca);
    const ub = (((cb >= 97n) && (cb <= 122n)) ? al_wrap((cb - 32n)) : cb);
    if ((ua === ub)) {
      return xaAirAsciiEqCiLoop(a, b, al_wrap((i + 1n)), n);
    } else {
      return null;
    }
  }
}

/** True when string `a` equals ASCII uppercase string `b` case-insensitively. */
// local
function xaAirAsciiEqCi(a, b) {
  return (
    stringp(a)
      ? ((al_len(a) === al_len(b)) ? xaAirAsciiEqCiLoop(a, b, 0n, al_len(b)) : null)
      : null
  );
}

/** Returns `(enc15 access)` (`"ro"`, `"wo"`, or `"rw"`) for an allowlisted AArch64 system register, or nil. */
function xaAirA64SysregInfo(name) {
  if (al_truthy(xaAirAsciiEqCi(name, "CNTVCT_EL0"))) {
    return [24322n, "ro"];
  } else if (al_truthy(xaAirAsciiEqCi(name, "CNTFRQ_EL0"))) {
    return [24320n, "ro"];
  } else if (al_truthy(xaAirAsciiEqCi(name, "CNTV_CTL_EL0"))) {
    return [24345n, "rw"];
  } else if (al_truthy(xaAirAsciiEqCi(name, "CNTV_CVAL_EL0"))) {
    return [24346n, "rw"];
  } else if (al_truthy(xaAirAsciiEqCi(name, "CNTV_TVAL_EL0"))) {
    return [24344n, "rw"];
  } else if (al_truthy(xaAirAsciiEqCi(name, "MPIDR_EL1"))) {
    return [16389n, "ro"];
  } else if (al_truthy(xaAirAsciiEqCi(name, "ID_AA64ISAR0_EL1"))) {
    return [16432n, "ro"];
  } else if (al_truthy(xaAirAsciiEqCi(name, "RNDR"))) {
    return [22816n, "ro"];
  } else if (al_truthy(xaAirAsciiEqCi(name, "RNDRRS"))) {
    return [22817n, "ro"];
  } else if (al_truthy(xaAirAsciiEqCi(name, "ICC_PMR_EL1"))) {
    return [16944n, "rw"];
  } else if (al_truthy(xaAirAsciiEqCi(name, "ICC_IAR0_EL1"))) {
    return [17984n, "ro"];
  } else if (al_truthy(xaAirAsciiEqCi(name, "ICC_EOIR0_EL1"))) {
    return [17985n, "wo"];
  } else if (al_truthy(xaAirAsciiEqCi(name, "ICC_HPPIR0_EL1"))) {
    return [17986n, "ro"];
  } else if (al_truthy(xaAirAsciiEqCi(name, "ICC_BPR0_EL1"))) {
    return [17987n, "rw"];
  } else if (al_truthy(xaAirAsciiEqCi(name, "ICC_DIR_EL1"))) {
    return [18009n, "wo"];
  } else if (al_truthy(xaAirAsciiEqCi(name, "ICC_RPR_EL1"))) {
    return [18011n, "ro"];
  } else if (al_truthy(xaAirAsciiEqCi(name, "ICC_SGI1R_EL1"))) {
    return [18013n, "wo"];
  } else if (al_truthy(xaAirAsciiEqCi(name, "ICC_ASGI1R_EL1"))) {
    return [18014n, "wo"];
  } else if (al_truthy(xaAirAsciiEqCi(name, "ICC_SGI0R_EL1"))) {
    return [18015n, "wo"];
  } else if (al_truthy(xaAirAsciiEqCi(name, "ICC_IAR1_EL1"))) {
    return [18016n, "ro"];
  } else if (al_truthy(xaAirAsciiEqCi(name, "ICC_EOIR1_EL1"))) {
    return [18017n, "wo"];
  } else if (al_truthy(xaAirAsciiEqCi(name, "ICC_HPPIR1_EL1"))) {
    return [18018n, "ro"];
  } else if (al_truthy(xaAirAsciiEqCi(name, "ICC_BPR1_EL1"))) {
    return [18019n, "rw"];
  } else if (al_truthy(xaAirAsciiEqCi(name, "ICC_CTLR_EL1"))) {
    return [18020n, "rw"];
  } else if (al_truthy(xaAirAsciiEqCi(name, "ICC_SRE_EL1"))) {
    return [18021n, "rw"];
  } else if (al_truthy(xaAirAsciiEqCi(name, "ICC_IGRPEN0_EL1"))) {
    return [18022n, "rw"];
  } else if (al_truthy(xaAirAsciiEqCi(name, "ICC_IGRPEN1_EL1"))) {
    return [18023n, "rw"];
  } else {
    return null;
  }
}

/** Checks that every operand in `args` has type `i64` for `l.isa`. */
// local
function xaAirVCheckIsaArgs(args, valtbl, fnName, blkName, src, errs) {
  if ((args === null)) {
    return errs;
  } else {
    const ty = xaAirVOpType(head(args), valtbl);
    const e1 = (
      ((!(ty === null)) && al_truthy(xaAirVTypeIsP(ty, "i64")))
        ? errs
        : xaAirVPushErr(errs, fnName, blkName, src, "l.isa operands must have type i64")
    );
    return xaAirVCheckIsaArgs(tail(args), valtbl, fnName, blkName, src, e1);
  }
}

/** Checks that every destination in `dsts` has type `i64` for `l.isa`. */
// local
function xaAirVCheckIsaDsts(dsts, fnName, blkName, src, errs) {
  if ((dsts === null)) {
    return errs;
  } else {
    const ty = xaAirVParamType(head(dsts));
    const e1 = (
      al_truthy(xaAirVTypeIsP(ty, "i64"))
        ? errs
        : xaAirVPushErr(errs, fnName, blkName, src, "l.isa destinations must have type i64")
    );
    return xaAirVCheckIsaDsts(tail(dsts), fnName, blkName, src, e1);
  }
}

/** Fail-closed AIR verifier check for privileged `l.isa` instructions (kind, arity, i64 types, and sysreg allowlist). */
function xaAirVCheckIsaInst(inst, valtbl, fnName, blkName, errs) {
  const attrs = xaAirInstAttrs(inst);
  const args = xaAirInstArgs(inst);
  const dsts = xaAirInstDsts(inst);
  const src = xaAirInstSrc(inst);
  const ka = xaAirVGetAttr(attrs, "isa");
  const kind = (((!(ka === null)) && stringp(tail(ka))) ? tail(ka) : null);
  const info = ((kind === null) ? null : xaAirIsaInfo(kind));
  if ((info === null)) {
    return xaAirVPushErr(errs, fnName, blkName, src, "l.isa requires valid (attr isa ...) kind");
  } else {
    const nargs = nth(1n, info);
    const ndsts = nth(2n, info);
    const sdir = nth(3n, info);
    const e1 = (
      (xaListLen(args) === nargs)
        ? errs
        : xaAirVPushErr(errs, fnName, blkName, src, ("l.isa wrong arg count for " + kind))
    );
    const e2 = (
      (xaListLen(dsts) === ndsts)
        ? e1
        : xaAirVPushErr(e1, fnName, blkName, src, ("l.isa wrong dst count for " + kind))
    );
    const e3 = xaAirVCheckIsaArgs(args, valtbl, fnName, blkName, src, e2);
    const e4 = xaAirVCheckIsaDsts(dsts, fnName, blkName, src, e3);
    const sa = xaAirVGetAttr(attrs, "sysreg");
    if ((sdir === null)) {
      if ((sa === null)) {
        return e4;
      } else {
        return xaAirVPushErr(e4, fnName, blkName, src, ("l.isa unexpected sysreg attr for " + kind));
      }
    } else {
      const sname = (((!(sa === null)) && stringp(tail(sa))) ? tail(sa) : null);
      const sinfo = ((sname === null) ? null : xaAirA64SysregInfo(sname));
      if ((sinfo === null)) {
        return xaAirVPushErr(e4, fnName, blkName, src, "l.isa unknown or disallowed AArch64 sysreg");
      } else if ((al_equal(sdir, "r") && al_equal(nth(1n, sinfo), "wo"))) {
        return xaAirVPushErr(e4, fnName, blkName, src, ("l.isa cannot read write-only sysreg " + sname));
      } else if ((al_equal(sdir, "w") && al_equal(nth(1n, sinfo), "ro"))) {
        return xaAirVPushErr(e4, fnName, blkName, src, ("l.isa cannot write read-only sysreg " + sname));
      } else {
        return e4;
      }
    }
  }
}

/** True when every word of multi-word bitset `bs` is zero. */
// local
/** @param {bigint[]} bs @param {bigint} i @param {bigint} nw @returns {boolean} */
function xaAirVBsZeroLoop(bs, i, nw) {
  if ((i >= nw)) {
    return true;
  } else if ((!(al_vec_ref(bs, i) === 0n))) {
    return null;
  } else {
    return xaAirVBsZeroLoop(bs, al_wrap((i + 1n)), nw);
  }
}

/** True when bitset `bs` (single `i64` for `nw = 1`, else `i64-vec` of `nw` words) is empty. */
// local
/** @param {bigint} nw @returns {boolean} */
function xaAirVBsEmptyP(bs, nw) {
  if ((nw === 1n)) {
    return al_bool((bs === 0n));
  } else {
    return xaAirVBsZeroLoop(bs, 0n, nw);
  }
}

/** True when bit `bit` is set in bitset `bs`. */
// local
/** @param {bigint} bit @param {bigint} nw @returns {boolean} */
function xaAirVBsHasP(bs, bit, nw) {
  if ((nw === 1n)) {
    return al_bool((!((bs & al_wrap((1n << (bit & 63n)))) === 0n)));
  } else {
    return al_bool((!((al_vec_ref(bs, al_wrap(al_div(bit, 58n))) & al_wrap((1n << (al_mod(bit, 58n) & 63n)))) === 0n)));
  }
}

/** Returns bitset `bs` with `bit` set (reusing `bs` when already set). */
// local
/** @param {bigint} bit @param {bigint} nw */
function xaAirVBsSet(bs, bit, nw) {
  if ((nw === 1n)) {
    return (bs | al_wrap((1n << (bit & 63n))));
  } else {
    const w = al_wrap(al_div(bit, 58n));
    const m = al_wrap((1n << (al_mod(bit, 58n) & 63n)));
    const old = al_vec_ref(bs, w);
    if ((!((old & m) === 0n))) {
      return bs;
    } else {
      return i64VecSet(bs, w, (old | m));
    }
  }
}

/** Returns bitset `bs` with `bit` cleared (reusing `bs` when already clear). */
// local
/** @param {bigint} bit @param {bigint} nw */
function xaAirVBsDel(bs, bit, nw) {
  if ((nw === 1n)) {
    return (bs & (-1n ^ al_wrap((1n << (bit & 63n)))));
  } else {
    const w = al_wrap(al_div(bit, 58n));
    const m = al_wrap((1n << (al_mod(bit, 58n) & 63n)));
    const old = al_vec_ref(bs, w);
    if (((old & m) === 0n)) {
      return bs;
    } else {
      return i64VecSet(bs, w, (old & (-1n ^ m)));
    }
  }
}

/** True when every bit of `b` is already set in `a`. */
// local
/** @param {bigint[]} a @param {bigint[]} b @param {bigint} i @param {bigint} nw @returns {boolean} */
function xaAirVBsSubLoop(a, b, i, nw) {
  if ((i >= nw)) {
    return true;
  } else if ((!((al_vec_ref(b, i) & (-1n ^ al_vec_ref(a, i))) === 0n))) {
    return null;
  } else {
    return xaAirVBsSubLoop(a, b, al_wrap((i + 1n)), nw);
  }
}

/** Fills `!i64-vec` `dst` with word-wise OR of `a` and `b`. */
// local
/** @param {bigint[]} a @param {bigint[]} b @param {bigint} i @param {bigint} nw @param {bigint[]} dst @unique dst: !i64-vec, -> !i64-vec @returns {bigint[]} */
function xaAirVBsOrLoop(a, b, i, nw, dst) {
  if ((i >= nw)) {
    return dst;
  } else {
    return xaAirVBsOrLoop(a, b, al_wrap((i + 1n)), nw, i64VecSet(dst, i, (al_vec_ref(a, i) | al_vec_ref(b, i))));
  }
}

/** Union of bitsets `a` and `b`, returning `a` identically (zero allocation) whenever `b` is a subset of `a`. */
// local
/** @param {bigint} nw */
function xaAirVBsOr(a, b, nw) {
  if ((nw === 1n)) {
    return (a | b);
  } else if (al_eq(a, b)) {
    return a;
  } else if (al_truthy(xaAirVBsSubLoop(a, b, 0n, nw))) {
    return a;
  } else {
    return xaAirVBsOrLoop(a, b, 0n, nw, new Array(al_idx(nw)).fill(0n));
  }
}

/** Registers `ptr` fparams, all block params, and `ptr` inst dsts into `(pmap nid has-ptr)` in one `!map` tail loop. */
// local
/** @param {bigint} b @param {bigint} nb @param {boolean} b0P @param {bigint} i @param {bigint} ni @param {ReadonlyMap<unknown, unknown>} pmap @param {bigint} nid @unique pmap: !map */
function xaAirVP1ColAll(fparams, blocks, b, nb, bparams, b0P, i, insts, ni, dsts, valtbl, pmap, nid, hasPtr) {
  if (pairp(fparams)) {
    const p = head(fparams);
    const nm = xaAirVParamName(p);
    const isP = al_or(
      xaAirVTypeIsP(xaAirVParamType(p), "ptr"),
      () => xaAirVTypeIsP(xaAirVValType(nm, valtbl), "ptr")
    );
    if ((al_truthy(isP) && (!pmap.has(nm)))) {
      return xaAirVP1ColAll(tail(fparams), blocks, b, nb, bparams, b0P, i, insts, ni, dsts, valtbl, mapPut(pmap, nm, nid), al_wrap((nid + 1n)), true);
    } else {
      return xaAirVP1ColAll(tail(fparams), blocks, b, nb, bparams, b0P, i, insts, ni, dsts, valtbl, pmap, nid, (al_truthy(hasPtr) ? hasPtr : isP));
    }
  } else if (pairp(bparams)) {
    const p = head(bparams);
    const nm = xaAirVParamName(p);
    const isP = (
      al_truthy(b0P)
        ? al_or(
          xaAirVTypeIsP(xaAirVParamType(p), "ptr"),
          () => xaAirVTypeIsP(xaAirVValType(nm, valtbl), "ptr")
        )
        : null
    );
    if ((!pmap.has(nm))) {
      return xaAirVP1ColAll(null, blocks, b, nb, tail(bparams), b0P, i, insts, ni, dsts, valtbl, mapPut(pmap, nm, nid), al_wrap((nid + 1n)), (al_truthy(hasPtr) ? hasPtr : isP));
    } else {
      return xaAirVP1ColAll(null, blocks, b, nb, tail(bparams), b0P, i, insts, ni, dsts, valtbl, pmap, nid, (al_truthy(hasPtr) ? hasPtr : isP));
    }
  } else if (pairp(dsts)) {
    const d = head(dsts);
    const isP = xaAirVTypeIsP(xaAirVParamType(d), "ptr");
    const nm = (al_truthy(isP) ? xaAirVDstName(d) : null);
    if ((al_truthy(isP) && (!pmap.has(nm)))) {
      return xaAirVP1ColAll(null, blocks, b, nb, null, null, i, insts, ni, tail(dsts), valtbl, mapPut(pmap, nm, nid), al_wrap((nid + 1n)), true);
    } else {
      return xaAirVP1ColAll(null, blocks, b, nb, null, null, i, insts, ni, tail(dsts), valtbl, pmap, nid, (al_truthy(hasPtr) ? hasPtr : isP));
    }
  } else if ((i < ni)) {
    const ds = xaAirInstDsts(al_vec_ref(insts, i));
    return xaAirVP1ColAll(null, blocks, b, nb, null, null, al_wrap((i + 1n)), insts, ni, ds, valtbl, pmap, nid, hasPtr);
  } else if ((b >= nb)) {
    return [pmap, nid, hasPtr];
  } else {
    const blk = al_vec_ref(blocks, b);
    const is = xaAirBlkInsts(blk);
    return xaAirVP1ColAll(null, blocks, al_wrap((b + 1n)), nb, xaAirBlkParams(blk), al_bool((b === 0n)), 0n, is, al_len(is), null, valtbl, pmap, nid, hasPtr);
  }
}

/** Seeds entry bitset with `ptr`-typed function or entry-block parameters. */
// local
/** @param {bigint} nw */
function xaAirVP1BsSeed(params, valtbl, pmap, bs, nw) {
  if ((params === null)) {
    return bs;
  } else {
    const p = head(params);
    const nm = xaAirVParamName(p);
    const isP = al_or(
      xaAirVTypeIsP(xaAirVParamType(p), "ptr"),
      () => xaAirVTypeIsP(xaAirVValType(nm, valtbl), "ptr")
    );
    const bit = (al_truthy(isP) ? (pmap.get(nm) ?? null) : null);
    return xaAirVP1BsSeed(tail(params), valtbl, pmap, ((bit === null) ? bs : xaAirVBsSet(bs, bit, nw)), nw);
  }
}

/** Clears all names in `dsts` from bitset `bs`. */
// local
/** @param {bigint} nw */
function xaAirVP1BsDelDsts(dsts, bs, pmap, nw) {
  if ((dsts === null)) {
    return bs;
  } else {
    const bit = (pmap.get(xaAirVDstName(head(dsts))) ?? null);
    return xaAirVP1BsDelDsts(tail(dsts), ((bit === null) ? bs : xaAirVBsDel(bs, bit, nw)), pmap, nw);
  }
}

/** Clears all names in `params` from bitset `bs`. */
// local
/** @param {bigint} nw */
function xaAirVP1BsDelParams(params, bs, pmap, nw) {
  if ((params === null)) {
    return bs;
  } else {
    const bit = (pmap.get(xaAirVParamName(head(params))) ?? null);
    return xaAirVP1BsDelParams(tail(params), ((bit === null) ? bs : xaAirVBsDel(bs, bit, nw)), pmap, nw);
  }
}

/** Adds all `ptr`-typed names in `dsts` to bitset `bs`. */
// local
/** @param {bigint} nw */
function xaAirVP1BsAddPtrs(dsts, bs, pmap, nw) {
  if ((dsts === null)) {
    return bs;
  } else {
    const d = head(dsts);
    const bit = (
      al_truthy(xaAirVTypeIsP(xaAirVParamType(d), "ptr"))
        ? (pmap.get(xaAirVDstName(d)) ?? null)
        : null
    );
    return xaAirVP1BsAddPtrs(tail(dsts), ((bit === null) ? bs : xaAirVBsSet(bs, bit, nw)), pmap, nw);
  }
}

/** True when any top-level `var` operand of `args` is set in bitset `bs`. */
// local
/** @param {bigint} nw */
function xaAirVP1BsArgsAnyP(args, bs, pmap, nw) {
  if ((args === null)) {
    return null;
  } else if ((al_eq(xaAirVOpTag(head(args)), sym("var")) &&
    al_truthy((() => {
      const bit = (pmap.get(xaAirVOpArg1(head(args))) ?? null);
      return ((!(bit === null)) ? xaAirVBsHasP(bs, bit, nw) : null);
    })()))) {
    return true;
  } else {
    return xaAirVP1BsArgsAnyP(tail(args), bs, pmap, nw);
  }
}

/** True when a store or atomic writes a live SSA `ptr` (set in `defd`) into memory. */
// local
/** @param {bigint} nw */
function xaAirVP1BsStoresPtrP(opstr, args, defd, pmap, nw) {
  return (
    al_truthy(xaAirVPtrMemStoreOpP(opstr))
      ? (() => {
        const v = xaAirVLastArg(args);
        return (
          al_eq(xaAirVOpTag(v), sym("var"))
            ? (() => {
              const bit = (pmap.get(xaAirVOpArg1(v)) ?? null);
              return ((!(bit === null)) ? xaAirVBsHasP(defd, bit, nw) : null);
            })()
            : null
        );
      })()
      : null
  );
}

/** Emits Rule P1 errors for any variable in `vars` set in `poisoned`. */
// local
/** @param {bigint} nw */
function xaAirVP1BsChkVars(vars, poisoned, pmap, nw, fnName, blkName, src, errs) {
  if ((vars === null)) {
    return errs;
  } else {
    const vn = head(vars);
    const bit = (pmap.get(vn) ?? null);
    if (((!(bit === null)) && al_truthy(xaAirVBsHasP(poisoned, bit, nw)))) {
      return xaAirVP1BsChkVars(tail(vars), poisoned, pmap, nw, fnName, blkName, src, xaAirVPushErr(errs, fnName, blkName, src, ("Rule P1 violation: ptr " + (al_str(vn) + " used after a safepoint"))));
    } else {
      return xaAirVP1BsChkVars(tail(vars), poisoned, pmap, nw, fnName, blkName, src, errs);
    }
  }
}

/** Emits Rule P1 errors for any live heap `ptr` in `vars` passed to a safepointing unknown call. */
// local
/** @param {bigint} nw */
function xaAirVP1BsChkCall(vars, defd, pmap, nw, opstr, fnName, blkName, src, errs) {
  if ((vars === null)) {
    return errs;
  } else {
    const vn = head(vars);
    const bit = (pmap.get(vn) ?? null);
    if (((!(bit === null)) && al_truthy(xaAirVBsHasP(defd, bit, nw)))) {
      return xaAirVP1BsChkCall(tail(vars), defd, pmap, nw, opstr, fnName, blkName, src, xaAirVPushErr(errs, fnName, blkName, src, xaCat4("Rule P1 violation: live heap ptr ", al_str(vn), " passed to safepointing ", opstr)));
    } else {
      return xaAirVP1BsChkCall(tail(vars), defd, pmap, nw, opstr, fnName, blkName, src, errs);
    }
  }
}

/** Transfers live and poisoned `ptr` bits from edge arguments `arg-ops` to block parameters `params`. */
// local
/** @param {bigint} nw */
function xaAirVP1BsEdgeParams(argOps, params, dout, pout, dacc, pacc, pmap, nw) {
  if (((argOps === null) || (params === null))) {
    return cons(dacc, pacc);
  } else {
    const aop = head(argOps);
    if (al_eq(xaAirVOpTag(aop), sym("var"))) {
      const abit = (pmap.get(xaAirVOpArg1(aop)) ?? null);
      const pbit = (pmap.get(xaAirVParamName(head(params))) ?? null);
      if (((abit === null) || (pbit === null))) {
        return xaAirVP1BsEdgeParams(tail(argOps), tail(params), dout, pout, dacc, pacc, pmap, nw);
      } else {
        return xaAirVP1BsEdgeParams(tail(argOps), tail(params), dout, pout, (al_truthy(xaAirVBsHasP(dout, abit, nw)) ? xaAirVBsSet(dacc, pbit, nw) : dacc), (al_truthy(xaAirVBsHasP(pout, abit, nw)) ? xaAirVBsSet(pacc, pbit, nw) : pacc), pmap, nw);
      }
    } else {
      return xaAirVP1BsEdgeParams(tail(argOps), tail(params), dout, pout, dacc, pacc, pmap, nw);
    }
  }
}

/** Bitset twin of `xa-air-v-step-p1-insts`: skips `inst-vars` when `emit-p` is nil and operates on 58-bit word bitsets. */
// local
/** @param {bigint} i @param {bigint} n */
function xaAirVP1BsStep(insts, i, n, rstk, defd, poisoned, ctx, emitP, blkName, errs, hs) {
  if ((i >= n)) {
    return [rstk, defd, poisoned, errs, hs];
  } else {
    const inst = al_vec_ref(insts, i);
    const op = xaAirInstOp(inst);
    const opstr = (stringp(op) ? op : al_str(op));
    const args = xaAirInstArgs(inst);
    const dsts = xaAirInstDsts(inst);
    const pmap = al_vec_ref(ctx, 0n);
    const nw = al_vec_ref(ctx, 1n);
    const zbs = al_vec_ref(ctx, 2n);
    const fnMap = al_vec_ref(ctx, 5n);
    const privP = al_vec_ref(ctx, 6n);
    const blkidx = al_vec_ref(ctx, 4n);
    const pEmpty = xaAirVBsEmptyP(poisoned, nw);
    const dEmpty = xaAirVBsEmptyP(defd, nw);
    const ivars = (
      (al_truthy(emitP) && ((!al_truthy(pEmpty)) || (!al_truthy(dEmpty))))
        ? xaAirVInstVars(inst)
        : null
    );
    const e1 = (
      ((!al_truthy(emitP)) || al_truthy(pEmpty))
        ? errs
        : xaAirVP1BsChkVars(ivars, poisoned, pmap, nw, al_vec_ref(ctx, 8n), blkName, xaAirInstSrc(inst), errs)
    );
    const spP = xaAirVIsSafepointP(inst, fnMap, privP);
    const isCall = xaAirVAnyCallOpP(opstr);
    const calleeKnown = (
      al_truthy(spP)
        ? (
          al_truthy(isCall)
            ? (
              (al_equal(opstr, "call") || al_equal(opstr, "call.u"))
                ? (() => {
                  const cn = xaAirVCalleeName(args);
                  return ((!(cn === null)) ? xaSbHasP(cn, fnMap) : null);
                })()
                : null
            )
            : null
        )
        : null
    );
    const e2 = (
      (al_truthy(emitP) &&
        al_truthy(spP) &&
        al_truthy(isCall) &&
        (calleeKnown === null) &&
        (!al_truthy(dEmpty)))
        ? xaAirVP1BsChkCall(ivars, defd, pmap, nw, opstr, al_vec_ref(ctx, 8n), blkName, xaAirInstSrc(inst), e1)
        : e1
    );
    const p1 = ((al_truthy(spP) && (!al_truthy(dEmpty))) ? xaAirVBsOr(poisoned, defd, nw) : poisoned);
    const p2 = (
      ((dsts === null) || al_truthy(xaAirVBsEmptyP(p1, nw)))
        ? p1
        : xaAirVP1BsDelDsts(dsts, p1, pmap, nw)
    );
    const d0 = (
      (dsts === null)
        ? (al_truthy(spP) ? zbs : defd)
        : xaAirVP1BsAddPtrs(dsts, (al_truthy(spP) ? zbs : defd), pmap, nw)
    );
    const d1 = (
      ((!al_truthy(dEmpty)) && al_truthy(xaAirVP1BsStoresPtrP(opstr, args, defd, pmap, nw)))
        ? xaAirVBsSet(d0, 0n, nw)
        : d0
    );
    const p3 = (
      ((!(dsts === null)) &&
        (!al_truthy(pEmpty)) &&
        (al_truthy(xaAirVP1BsArgsAnyP(args, poisoned, pmap, nw)) ||
          (al_truthy(xaAirVPtrMemLoadOpP(opstr)) && al_truthy(xaAirVBsHasP(poisoned, 0n, nw)))))
        ? xaAirVP1BsAddPtrs(dsts, p2, pmap, nw)
        : p2
    );
    const flags = xaAirVOpFlags(xaAirOpInfo(op));
    const cf = xaAirVStackCatchFrame(rstk);
    const isCe = (al_bool((!((flags & 128n) === 0n))) || al_equal(opstr, "h.catch.enter"));
    const needHs = (
      al_truthy(isCe)
        ? isCe
        : ((!(cf === null)) ? ((!(nth(1n, cf) === null)) ? isCall : null) : null)
    );
    const p3c = ((al_truthy(needHs) && (!(al_truthy(xaAirVBsEmptyP(d1, nw))))) ? xaAirVBsOr(p3, d1, nw) : p3);
    const hs1 = (
      ((!(cf === null)) && (!(nth(1n, cf) === null)) && al_truthy(isCall))
        ? cons([[[nth(1n, cf), null, true]], d1, p3c], hs)
        : hs
    );
    if (al_truthy(isCe)) {
      const hes = xaAirVInstHandlerEdgesArgs(args, blkidx, null);
      const hid = (pairp(hes) ? head(head(hes)) : null);
      return xaAirVP1BsStep(insts, al_wrap((i + 1n)), n, cons([sym("catch"), hid, 0n, 0n], rstk), d1, p3, ctx, emitP, blkName, e2, cons([hes, d1, p3c], hs1));
    } else if (((!((flags & 256n) === 0n)) || al_equal(opstr, "h.catch.exit"))) {
      const nr = (
        (pairp(rstk) && pairp(head(rstk)) && al_eq(head(head(rstk)), sym("catch")))
          ? tail(rstk)
          : rstk
      );
      return xaAirVP1BsStep(insts, al_wrap((i + 1n)), n, nr, d1, p3, ctx, emitP, blkName, e2, hs1);
    } else if (((!((flags & 32n) === 0n)) || al_equal(opstr, "h.arena.enter"))) {
      return xaAirVP1BsStep(insts, al_wrap((i + 1n)), n, cons(sym("arena"), rstk), d1, p3, ctx, emitP, blkName, e2, hs1);
    } else if (((!((flags & 64n) === 0n)) || al_equal(opstr, "h.arena.exit"))) {
      const nr = ((pairp(rstk) && al_eq(head(rstk), sym("arena"))) ? tail(rstk) : rstk);
      return xaAirVP1BsStep(insts, al_wrap((i + 1n)), n, nr, d1, p3, ctx, emitP, blkName, e2, hs1);
    } else {
      return xaAirVP1BsStep(insts, al_wrap((i + 1n)), n, rstk, d1, p3, ctx, emitP, blkName, e2, hs1);
    }
  }
}

/** Propagates all queued `(edges dout pout)` groups into dense `!vec`/`!i64-vec` tables, then resumes `xa-air-v-p1-bs-df`. */
// local
/** @param {readonly unknown[]} din @param {readonly unknown[]} pin @param {bigint[]} seen @param {bigint[]} inWl @unique din: !vec, pin: !vec, seen: !i64-vec, inWl: !i64-vec */
function xaAirVP1BsProp(edges, dout, pout, pending, wl, ctx, din, pin, seen, inWl) {
  if (pairp(edges)) {
    const ed = head(edges);
    const tb = head(ed);
    const blocks = al_vec_ref(ctx, 3n);
    const pmap = al_vec_ref(ctx, 0n);
    const nw = al_vec_ref(ctx, 1n);
    const tparams = xaAirBlkParams(al_vec_ref(blocks, tb));
    const ep = (
      (tparams === null)
        ? cons(dout, pout)
        : xaAirVP1BsEdgeParams(nth(1n, ed), tparams, dout, pout, xaAirVP1BsDelParams(tparams, dout, pmap, nw), xaAirVP1BsDelParams(tparams, pout, pmap, nw), pmap, nw)
    );
    const edD = head(ep);
    const edP = tail(ep);
    const wasSeen = al_bool((!(al_vec_ref(seen, tb) === 0n)));
    const oldD = al_vec_ref(din, tb);
    const oldP = al_vec_ref(pin, tb);
    const newD = (al_truthy(wasSeen) ? xaAirVBsOr(oldD, edD, nw) : edD);
    const newP = (al_truthy(wasSeen) ? xaAirVBsOr(oldP, edP, nw) : edP);
    const chg = (
      (!al_truthy(wasSeen))
        ? true
        : (
          (nw === 1n)
            ? (al_bool((!(oldD === newD))) || al_bool((!(oldP === newP))))
            : (al_bool((!(al_eq(oldD, newD)))) || al_bool((!(al_eq(oldP, newP)))))
        )
    );
    const pushP = (al_truthy(chg) ? al_bool((al_vec_ref(inWl, tb) === 0n)) : null);
    return xaAirVP1BsProp(tail(edges), dout, pout, pending, (al_truthy(pushP) ? cons(tb, wl) : wl), ctx, (al_truthy(chg) ? vecSet(din, tb, newD) : din), (al_truthy(chg) ? vecSet(pin, tb, newP) : pin), (al_truthy(wasSeen) ? seen : i64VecSet(seen, tb, 1n)), (al_truthy(pushP) ? i64VecSet(inWl, tb, 1n) : inWl));
  } else if (pairp(pending)) {
    const hs = head(pending);
    const raw = head(hs);
    const hedges = (
      (pairp(raw) && pairp(head(raw)) && numberp(head(head(raw))))
        ? raw
        : xaAirVInstHandlerEdgesArgs(raw, al_vec_ref(ctx, 4n), null)
    );
    return xaAirVP1BsProp(hedges, nth(1n, hs), nth(2n, hs), tail(pending), wl, ctx, din, pin, seen, inWl);
  } else {
    return xaAirVP1BsDf(wl, ctx, din, pin, seen, inWl);
  }
}

/** Dense bitset forward fixpoint computing per-block Rule P1 live and poisoned `ptr` sets. */
// local
/** @param {readonly unknown[]} din @param {readonly unknown[]} pin @param {bigint[]} seen @param {bigint[]} inWl @unique din: !vec, pin: !vec, seen: !i64-vec, inWl: !i64-vec */
function xaAirVP1BsDf(wl, ctx, din, pin, seen, inWl) {
  if ((wl === null)) {
    return [din, pin, seen];
  } else {
    const b = head(wl);
    const blocks = al_vec_ref(ctx, 3n);
    const nw = al_vec_ref(ctx, 1n);
    const rh = xaSbGet(b, al_vec_ref(ctx, 7n));
    const rstk = ((rh === null) ? null : tail(rh));
    const blk = al_vec_ref(blocks, b);
    const insts = xaAirBlkInsts(blk);
    const sres = xaAirVP1BsStep(insts, 0n, al_len(insts), rstk, al_vec_ref(din, b), al_vec_ref(pin, b), ctx, null, null, null, null);
    const orstk = head(sres);
    const dout = nth(1n, sres);
    const pout = nth(2n, sres);
    const hs0 = nth(4n, sres);
    const term = xaAirBlkTerm(blk);
    const cf = xaAirVStackCatchFrame(orstk);
    const hs = (
      ((!(term === null)) &&
        (!(cf === null)) &&
        (!(nth(1n, cf) === null)) &&
        al_equal((() => {
          const to_2 = xaAirTermOp(term);
          if (stringp(to_2)) {
            return to_2;
          } else {
            return al_str(to_2);
          }
        })(), "h.catch-ret"))
        ? cons(
          [
            [[nth(1n, cf), null, true]],
            dout,
            (al_truthy(xaAirVBsEmptyP(dout, nw)) ? pout : xaAirVBsOr(pout, dout, nw))
          ],
          hs0
        )
        : hs0
    );
    const tedges = ((term === null) ? null : xaAirVTermEdgesLoop(xaAirTermArgs(term), al_vec_ref(ctx, 4n), null));
    return xaAirVP1BsProp(tedges, dout, pout, hs, tail(wl), ctx, din, pin, seen, i64VecSet(inWl, b, 0n));
  }
}

/** Emits final Rule P1 diagnostics over all blocks using the converged dense bitsets `din`, `pin`, and `seen`. */
// local
/** @param {bigint} b @param {bigint} nb */
function xaAirVP1BsEmit(blocks, b, nb, rpoNum, din, pin, seen, ctx, errs) {
  if ((b >= nb)) {
    return errs;
  } else {
    const blk = al_vec_ref(blocks, b);
    const bname = xaAirBlkName(blk);
    const insts = xaAirBlkInsts(blk);
    const rh = xaSbGet(b, al_vec_ref(ctx, 7n));
    const rstk = ((rh === null) ? null : tail(rh));
    const zbs = al_vec_ref(ctx, 2n);
    const ok = (al_truthy(xaSbHasP(b, rpoNum)) ? al_bool((!(al_vec_ref(seen, b) === 0n))) : null);
    const sres = xaAirVP1BsStep(insts, 0n, al_len(insts), rstk, (al_truthy(ok) ? al_vec_ref(din, b) : zbs), (al_truthy(ok) ? al_vec_ref(pin, b) : zbs), ctx, true, bname, errs, null);
    const dout = nth(1n, sres);
    const pout = nth(2n, sres);
    const e1 = nth(3n, sres);
    const term = xaAirBlkTerm(blk);
    if ((term === null)) {
      return xaAirVP1BsEmit(blocks, al_wrap((b + 1n)), nb, rpoNum, din, pin, seen, ctx, e1);
    } else {
      const pmap = al_vec_ref(ctx, 0n);
      const nw = al_vec_ref(ctx, 1n);
      const fnMap = al_vec_ref(ctx, 5n);
      const pEmpty = xaAirVBsEmptyP(pout, nw);
      const dEmpty = xaAirVBsEmptyP(dout, nw);
      const tvars = ((al_truthy(pEmpty) && al_truthy(dEmpty)) ? null : xaAirVTermVars(term));
      const e2 = (
        al_truthy(pEmpty)
          ? e1
          : xaAirVP1BsChkVars(tvars, pout, pmap, nw, al_vec_ref(ctx, 8n), bname, xaAirTermSrc(term), e1)
      );
      const to_2 = xaAirTermOp(term);
      const tcOp = (stringp(to_2) ? to_2 : al_str(to_2));
      const tcKnown = (
        (!al_truthy(dEmpty))
          ? (
            (al_equal(tcOp, "tailcall") || al_equal(tcOp, "tailcall.u"))
              ? (() => {
                const cn = xaAirVCalleeName(xaAirTermArgs(term));
                return ((!(cn === null)) ? xaSbHasP(cn, fnMap) : null);
              })()
              : null
          )
          : null
      );
      const e3 = (
        ((!al_truthy(dEmpty)) &&
          (tcKnown === null) &&
          al_truthy(xaAirVTailcallSafepointP(term, fnMap, al_vec_ref(ctx, 6n))))
          ? xaAirVP1BsChkCall(tvars, dout, pmap, nw, tcOp, al_vec_ref(ctx, 8n), bname, xaAirTermSrc(term), e2)
          : e2
      );
      return xaAirVP1BsEmit(blocks, al_wrap((b + 1n)), nb, rpoNum, din, pin, seen, ctx, e3);
    }
  }
}

/** Builds an `n`-element list repeating `v`, tail-recursively. */
// local
/** @param {bigint} n @returns {readonly unknown[]} */
function xaAirRepVal(n, v, acc) {
  if ((n <= 0n)) {
    return acc;
  } else {
    return xaAirRepVal(al_wrap((n - 1n)), v, cons(v, acc));
  }
}

/** Allocates a fresh unique `n`-element vector filled with `v` (Stage-0 safe alternative to `vec-make`). */
/** @param {bigint} n @unique -> !vec @returns {readonly unknown[]} */
function xaAirMkVecFill(n, v) {
  return vec(...(xaAirRepVal(n, v, null)));
}

